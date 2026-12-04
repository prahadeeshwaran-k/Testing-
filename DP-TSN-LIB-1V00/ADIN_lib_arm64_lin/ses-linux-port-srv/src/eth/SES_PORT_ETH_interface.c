/*
 * Copyright (c) 2023 - 2025 Analog Devices, Inc. All Rights Reserved.
 *
 * This software is proprietary and confidential to Analog Devices, Inc. and
 * its licensors.
 */

// Includes *******************************************************************

#include <stdlib.h>
#include <stdbool.h>
#include <pcap.h>
#include <string.h>
#include <pthread.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <net/if.h>
#include <netpacket/packet.h>
#include <ifaddrs.h>
#include <sys/ioctl.h>
#include <netinet/ether.h>
#include <linux/if.h>

#include "SES_PORT_interface.h"
#include "SES_PORT_message_tap.h"

#include "SES_debug.h"

// End Includes ***************************************************************

// Macros, typedefs, enums ****************************************************
/* Macros go here */

#define SES_PORT_ETH_FILTER_LEN                  (256)
#define SES_PORT_ETH_FILTER_HALF                 (128)
#define SES_PORT_ETH_MAC_LEN                     (6)

#define SES_PORT_MAX_FILTER_ENTRIES              (20)
#define CHARS_PER_FILTER_ENTRY                   (32)
#define FILTER_STRING_LENGTH                     (CHARS_PER_FILTER_ENTRY * \
                                                  SES_PORT_MAX_FILTER_ENTRIES)
// ----------------------------------------------------------------------------
/* Typedefs go here */
typedef enum {
  SES_PORT_macFilterTypeSrc,
  SES_PORT_macFilterTypeDst,
} SES_PORT_macFilterType_t;

typedef struct {
  // macAddress entry
  uint8_t usedMac;
  uint8_t macAddress[SES_PORT_ETH_MAC_LEN];
  SES_PORT_macFilterType_t macType;
  // ethertype entry
  uint8_t usedEtype;
  uint16_t ethertype;
} SES_PORT_filterEntry_t;

typedef struct {
  int initialized;
  void* ethTxInProgSem;
  pcap_t* hPcap;
  pthread_t thread;
  bool stopThread;
  SES_PORT_filterEntry_t filterEntry[SES_PORT_MAX_FILTER_ENTRIES];
  uint8_t intfMac[SES_PORT_ETH_MAC_LEN];
} SES_PORT_ethLinkDescription_t;

// ----------------------------------------------------------------------------
/* Enumerations go here */
// End Macros, typedefs, enums ************************************************

// Global Variables (externs, globals, static globals) ************************
/* Externs go here */
// ----------------------------------------------------------------------------
/* Globals go here */
// ----------------------------------------------------------------------------

static SES_PORT_ethLinkDescription_t ethLinkDescription_g[SES_PORT_MAX_ETH_LINKS] = { { 0 } };

/* Data structure protection */
static void *dataTableProtectionSem_gp = NULL;
static char errBuf_g[PCAP_ERRBUF_SIZE];

// End Global Variables *******************************************************

// Static Function Prototypes *************************************************

static int GetLinkDescriptionEntry(void);
static int IsSourceMacInUse(uint8_t* srcMacAddr_p);
static int ApplyFilter(int tblIndex, char *filterStr_p);
static int GetPcapAdaptorName(uint8_t* srcMacAddr_p,
                              char *adapterName,
                              int adapterNameSize,
                              char *deviceNPFName);
static int InitEthDriver(int tblIndex);
static int SendEthMessage(int tblIndex, uint16_t length, void *data_p);
static void *RcvPacketsAsyncTask(void* data);
static int CloseEthDriver(int tblIndex);

// End Static Function Prototypes *********************************************

// Functions ******************************************************************

/**
 * Initialize the interface
 */
int SES_PORT_ETH_Init(void *param_p,
                      SES_PORT_intfType_t *intfType_p,
                      uint8_t *srcMac_p)
{
  int response;
  int intfHandle;
  uint8_t *ifMac = (uint8_t *)param_p;
  int32_t rv = SES_PORT_ERROR;

  // Parameter check
  if (param_p == NULL) {
    return SES_PORT_INVALID_PARAM;
  }

#ifdef ENABLE_MESSAGE_TAP
  rv = SES_PORT_CreatePcapFile(SES_CAPTURE_FILE);
  if (rv != SES_PORT_OK) {
    DBG_ERROR("Create Pcap file failed, %d\n", rv);
    return SES_PORT_ERROR;
  }
#endif

  if (dataTableProtectionSem_gp == NULL) {
    dataTableProtectionSem_gp = SES_PORT_CreateSemaphore(1, 1);
    if (dataTableProtectionSem_gp == NULL) {
      return SES_PORT_ERROR;
     }
  }

  SES_PORT_WaitSemaphore(dataTableProtectionSem_gp,
                         SES_PORT_PROTECTION_TIMEOUT);

  // Check if source MAC is already in use
  response = IsSourceMacInUse(param_p);
  if (response != SES_PORT_OK) {
    SES_PORT_SignalSemaphore(dataTableProtectionSem_gp);
    return SES_PORT_INVALID_PARAM;
  }

  intfHandle = GetLinkDescriptionEntry();
  if (intfHandle < SES_PORT_OK) {
    SES_PORT_SignalSemaphore(dataTableProtectionSem_gp);
    return SES_PORT_ERROR;
  }

  ethLinkDescription_g[intfHandle].ethTxInProgSem = SES_PORT_CreateSemaphore(1, 1);
  if (ethLinkDescription_g[intfHandle].ethTxInProgSem == NULL) {
    SES_PORT_SignalSemaphore(dataTableProtectionSem_gp);
    return SES_PORT_ERROR;
  }

  memcpy(ethLinkDescription_g[intfHandle].intfMac,
         ifMac,
         SES_PORT_ETH_MAC_LEN);

  response = InitEthDriver(intfHandle);
  if (response != SES_PORT_OK) {
    SES_PORT_SignalSemaphore(dataTableProtectionSem_gp);
    return SES_PORT_ERROR;
  }

  ethLinkDescription_g[intfHandle].initialized = 1;
  *intfType_p = SES_PORT_ethInterface;
  memcpy(srcMac_p,
         ethLinkDescription_g[intfHandle].intfMac,
         SES_PORT_ETH_MAC_LEN);

  SES_PORT_SignalSemaphore(dataTableProtectionSem_gp);

  /* The returned intfHandle will be stored in the handle member
   * of SES_ROUTE_interfaces_g in the Routing Layer */
  return intfHandle;
}

/**
* Release the interface
*/
int SES_PORT_ETH_Release(int intfHandle)
{
  int rv = SES_PORT_OK;

  SES_PORT_WaitSemaphore(dataTableProtectionSem_gp,
                         SES_PORT_PROTECTION_TIMEOUT);

  if (!ethLinkDescription_g[intfHandle].initialized) {
    rv = SES_PORT_NOT_INITIALIZED;
  }

  if (rv == SES_PORT_OK) {
    rv = CloseEthDriver(intfHandle);
    if (rv != SES_PORT_OK) {
      return (rv);
    }
  }

  SES_PORT_SignalSemaphore(dataTableProtectionSem_gp);

  return rv;
}

/**
 * Send a message over the appropriate interface
 */
int SES_PORT_ETH_SendMessage(int intfHandle, int size, void *data_p)
{
  int result = SES_PORT_ERROR;
  int response;

  if (!ethLinkDescription_g[intfHandle].initialized) {
    result = SES_PORT_NOT_INITIALIZED;
  } else if (data_p == NULL) {
    result = SES_PORT_INVALID_PARAM;
  } else {
    SES_PORT_WaitSemaphore(ethLinkDescription_g[intfHandle].ethTxInProgSem,
                           SES_PORT_PROTECTION_TIMEOUT);

    response = SendEthMessage(intfHandle, size, data_p);
    if (response != SES_PORT_OK) {
      result = SES_PORT_SEND_ERROR;
    } else {
#ifdef ENABLE_MESSAGE_TAP
     SES_PORT_LogMessage(SES_CAPTURE_FILE, size, (uint8_t *)data_p);
#endif
      result = SES_PORT_OK;
    }

    SES_PORT_SignalSemaphore(ethLinkDescription_g[intfHandle].ethTxInProgSem);
  }

  SES_PORT_Free(data_p);

  return result;
}

/**
* Update frame filter with the desired MAC / Ethertype
*/
int SES_PORT_ETH_UpdateFilter(int intfHandle,
                              uint8_t *mac_p,
                              uint16_t ethertype,
                              SES_PORT_filterOperation_t filterOperation)
{
  int i, rv, freeEntry;
  int filterTypeExists, firstEntrySet, strIndex;
  char *strBuffer_p;
  SES_PORT_macFilterType_t macFilterType = SES_PORT_macFilterTypeSrc;

  if (((mac_p == NULL) &&
      ((filterOperation == SES_PORT_filterOperationRemoveDstMac) ||
       (filterOperation == SES_PORT_filterOperationRemoveSrcMac) ||
       (filterOperation == SES_PORT_filterOperationAddSrcMac) ||
       (filterOperation == SES_PORT_filterOperationAddSrcMac))) ||
      (ethLinkDescription_g[intfHandle].hPcap == NULL)) {
    return SES_PORT_INVALID_PARAM;
  }

  if (filterOperation == SES_PORT_filterOperationRemoveDstMac ||
      filterOperation == SES_PORT_filterOperationAddDstMac) {
    macFilterType = SES_PORT_macFilterTypeDst;
  } else if (filterOperation == SES_PORT_filterOperationRemoveSrcMac ||
             filterOperation == SES_PORT_filterOperationAddSrcMac) {
    macFilterType = SES_PORT_macFilterTypeSrc;
  }

  // pcap modification happens after filter strings are updated
  switch (filterOperation) {
  case SES_PORT_filterOperationRemoveAll:
    /* In remove all filter operation, pcap filter set for mac address and
     * ethertype will be removed */
    SES_PORT_WaitSemaphore(dataTableProtectionSem_gp,
                           SES_PORT_PROTECTION_TIMEOUT);
    memset(&ethLinkDescription_g[intfHandle].filterEntry,
           0,
           sizeof(SES_PORT_filterEntry_t) * SES_PORT_MAX_FILTER_ENTRIES);
    SES_PORT_SignalSemaphore(dataTableProtectionSem_gp);
    break;

  case SES_PORT_filterOperationRemoveDstMac:
  case SES_PORT_filterOperationRemoveSrcMac:
    for (i = 0; i < SES_PORT_MAX_FILTER_ENTRIES; i++) {
      if (ethLinkDescription_g[intfHandle].filterEntry[i].usedMac) {
        if ((memcmp(ethLinkDescription_g[intfHandle].filterEntry[i].macAddress,
                    mac_p,
                    SES_PORT_ETH_MAC_LEN) == 0) &&
            (ethLinkDescription_g[intfHandle].filterEntry[i].macType ==
             macFilterType)) {
          SES_PORT_WaitSemaphore(dataTableProtectionSem_gp,
                                 SES_PORT_PROTECTION_TIMEOUT);
          memset(&ethLinkDescription_g[intfHandle].filterEntry[i].usedMac,
                 0,
                 sizeof(uint8_t) + SES_PORT_ETH_MAC_LEN + sizeof(SES_PORT_macFilterType_t));
          SES_PORT_SignalSemaphore(dataTableProtectionSem_gp);
          break;
        }
      }
    }
    break;

  case SES_PORT_filterOperationRemoveEtype:
    for (i = 0; i < SES_PORT_MAX_FILTER_ENTRIES; i++) {
      if (ethLinkDescription_g[intfHandle].filterEntry[i].usedEtype) {
        if (ethLinkDescription_g[intfHandle].filterEntry[i].ethertype == ethertype) {
          SES_PORT_WaitSemaphore(dataTableProtectionSem_gp,
                                 SES_PORT_PROTECTION_TIMEOUT);
          memset(&ethLinkDescription_g[intfHandle].filterEntry[i].usedEtype,
                 0,
                 sizeof(uint8_t) + sizeof(ethertype));
          SES_PORT_SignalSemaphore(dataTableProtectionSem_gp);
          break;
        }
      }
    }
    break;

  case SES_PORT_filterOperationAddDstMac:
  case SES_PORT_filterOperationAddSrcMac:
    freeEntry = -1;
    filterTypeExists = 0;

    /* We'll search the filter table for used entries, the first time we come
     * across an unused entry we'll use that location for the MAC address
     * to be added. If a filter entry with that MAC address and filter type
     * already exists, we return without creating a filter string. */
    for (i = 0; i < SES_PORT_MAX_FILTER_ENTRIES; i++) {
      if (ethLinkDescription_g[intfHandle].filterEntry[i].usedMac) {
        if ((memcmp(ethLinkDescription_g[intfHandle].filterEntry[i].macAddress,
                    mac_p,
                    SES_PORT_ETH_MAC_LEN) == 0) &&
            (ethLinkDescription_g[intfHandle].filterEntry[i].macType ==
             macFilterType)) {
          filterTypeExists = 1;
          break;
        }
      } else {
        if (freeEntry == -1)
          freeEntry = i;
      }
    }

    if (filterTypeExists == 1) {
      // Nothing to do
      return SES_PORT_OK;
    }

    if (freeEntry == -1) {
      // No free entry available
      return SES_PORT_ERROR;
    }

    SES_PORT_WaitSemaphore(dataTableProtectionSem_gp,
                           SES_PORT_PROTECTION_TIMEOUT);

    memcpy(ethLinkDescription_g[intfHandle].filterEntry[freeEntry].macAddress,
           mac_p,
           SES_PORT_ETH_MAC_LEN);
    ethLinkDescription_g[intfHandle].filterEntry[freeEntry].macType = macFilterType;
    ethLinkDescription_g[intfHandle].filterEntry[freeEntry].usedMac = 1;

    SES_PORT_SignalSemaphore(dataTableProtectionSem_gp);
    break;

  case SES_PORT_filterOperationAddEtype:
    freeEntry = -1;
    filterTypeExists = 0;

    /* We'll search the filter table for used entries, the first time we come
     * across an unused entry we'll use that location for the ethertype
     * to be added. If a filter entry with that ethertype
     * already exists, we return without creating a filter string. */
    for (i = 0; i < SES_PORT_MAX_FILTER_ENTRIES; i++) {
      if (ethLinkDescription_g[intfHandle].filterEntry[i].usedEtype) {
        if (ethLinkDescription_g[intfHandle].filterEntry[i].ethertype == ethertype) {
          filterTypeExists = 1;
          break;
        }
      } else {
        if (freeEntry == -1)
          freeEntry = i;
      }
    }

    if (filterTypeExists == 1) {
      // Nothing to do
      return SES_PORT_OK;
    }

    if (freeEntry == -1) {
      // No free entry available
      return SES_PORT_ERROR;
    }

    SES_PORT_WaitSemaphore(dataTableProtectionSem_gp,
                           SES_PORT_PROTECTION_TIMEOUT);

    ethLinkDescription_g[intfHandle].filterEntry[freeEntry].ethertype = ethertype;
    ethLinkDescription_g[intfHandle].filterEntry[freeEntry].usedEtype = 1;

    SES_PORT_SignalSemaphore(dataTableProtectionSem_gp);
    break;

  default:
    return SES_PORT_INVALID_PARAM;
  }

  // Create filter string
  rv = SES_PORT_Malloc((void **)&strBuffer_p, FILTER_STRING_LENGTH);
  if (rv != SES_PORT_OK) {
    return SES_PORT_ERROR;
  }

  strIndex = 0;
  firstEntrySet = 0;
  memset(strBuffer_p, '\0', FILTER_STRING_LENGTH);
  for (i = 0; i < SES_PORT_MAX_FILTER_ENTRIES; i++) {
    if (ethLinkDescription_g[intfHandle].filterEntry[i].usedMac) {
      if (!firstEntrySet) {
        strIndex = snprintf(strBuffer_p, FILTER_STRING_LENGTH, "ether ");
        firstEntrySet = 1;
      } else {
        strIndex += snprintf(strBuffer_p + strIndex,
                             FILTER_STRING_LENGTH - strIndex,
                             " or ether ");
      }
      strIndex += snprintf(strBuffer_p + strIndex,
                           FILTER_STRING_LENGTH - strIndex,
                           (ethLinkDescription_g[intfHandle].filterEntry[i].macType ==
                            SES_PORT_macFilterTypeSrc ? "src " : "dst "));

      strIndex += snprintf(
                           strBuffer_p + strIndex,
                           FILTER_STRING_LENGTH - strIndex,
                           "%02X:%02X:%02X:%02X:%02X:%02X",
                           ethLinkDescription_g[intfHandle].filterEntry[i].macAddress[0],
                           ethLinkDescription_g[intfHandle].filterEntry[i].macAddress[1],
                           ethLinkDescription_g[intfHandle].filterEntry[i].macAddress[2],
                           ethLinkDescription_g[intfHandle].filterEntry[i].macAddress[3],
                           ethLinkDescription_g[intfHandle].filterEntry[i].macAddress[4],
                           ethLinkDescription_g[intfHandle].filterEntry[i].macAddress[5]);
    }

    if (ethLinkDescription_g[intfHandle].filterEntry[i].usedEtype) {
      if (!firstEntrySet) {
        strIndex = snprintf(strBuffer_p, FILTER_STRING_LENGTH, "ether ");
        firstEntrySet = 1;
      } else {
        strIndex += snprintf(strBuffer_p + strIndex,
                             FILTER_STRING_LENGTH - strIndex,
                             " or ether ");
      }
      strIndex += snprintf(strBuffer_p + strIndex,
                           FILTER_STRING_LENGTH - strIndex,
                           "proto ");

      strIndex += snprintf(
                           strBuffer_p + strIndex,
                           FILTER_STRING_LENGTH - strIndex,
                           "%d",
                           ethLinkDescription_g[intfHandle].filterEntry[i].ethertype);
    }
  }

  if (strlen(strBuffer_p) == 0) {
    snprintf(strBuffer_p, FILTER_STRING_LENGTH, "less 0");
  }

  rv = ApplyFilter(intfHandle, strBuffer_p);

  SES_PORT_Free(strBuffer_p);

  return rv;
}

int32_t SES_PORT_ETH_GetInterfaceInfo(char *interfaceInfo_p, uint16_t bufferSize)
{
  int strIndex = 0;
  struct if_nameindex *if_nidxs, *intf;

  if_nidxs = if_nameindex();
  if (if_nidxs == NULL) { return (SES_PORT_ERROR); };

  for (intf = if_nidxs; intf->if_index != 0 || intf->if_name != NULL; ++intf) {
    strIndex += snprintf(interfaceInfo_p + strIndex,
                         bufferSize - strIndex,
                         "%s;",
                         intf->if_name);
    if ((strIndex < 0) || (strIndex > (int)bufferSize)) { break; }
  }
  if_freenameindex(if_nidxs);

  return ((strIndex < 0) || (strIndex > (int)bufferSize)) ? (SES_PORT_BUF_ERR) : (SES_PORT_OK);
}

// End Functions **************************************************************

// Static Functions ***********************************************************

static int CloseEthDriver(int tblIndex)
{
  int rv;

  // Request the thread to stop, wake up the thread, then join
  ethLinkDescription_g[tblIndex].stopThread = true;
  pcap_breakloop(ethLinkDescription_g[tblIndex].hPcap);
  rv = pthread_join(ethLinkDescription_g[tblIndex].thread, NULL);

  if (rv != 0) {
    return SES_PORT_ERROR;
  }

  pcap_close(ethLinkDescription_g[tblIndex].hPcap);

  memset(&ethLinkDescription_g[tblIndex], 0, sizeof(SES_PORT_ethLinkDescription_t));

  return SES_PORT_OK;
}

/**
 * Apply ethernet filter for incoming/receive packets
 */
static int ApplyFilter(int tblIndex, char *filterStr_p)
{
  struct bpf_program fcode;
  bpf_u_int32 netMask = 0xffffff;  // device network IP

  if ((ethLinkDescription_g[tblIndex].hPcap == NULL) || (filterStr_p == NULL))
    return SES_PORT_INVALID_PARAM;

  if (strlen(filterStr_p) >= SES_PORT_ETH_FILTER_LEN)
    return SES_PORT_INVALID_PARAM;

  if (pcap_compile(ethLinkDescription_g[tblIndex].hPcap,
                   &fcode,
                   filterStr_p,
                   0,
                   netMask) < 0) {
    return SES_PORT_ERROR;
  }

  if (pcap_setfilter(ethLinkDescription_g[tblIndex].hPcap, &fcode) < 0) {
    return SES_PORT_ERROR;
  }

  return SES_PORT_OK;
}

/**
 * Get Pcap adaptor name
 */
static int GetPcapAdaptorName(uint8_t* srcMacAddr_p,
                              char *adapterName,
                              int adapterNameSize,
                              char *deviceNPFName)
{
  struct ifaddrs *ifAddrStruct_p = NULL;
  struct ifaddrs *ifa_p = NULL;
  int ret = getifaddrs(&ifAddrStruct_p);

  // Check errors
  if (ret != 0) {
    perror("Error getifaddrs\n");
    freeifaddrs(ifAddrStruct_p);
    return 0;
  }
  int found = 0;
  ifa_p = ifAddrStruct_p;
  while (ifa_p != NULL && !found) {
    if (!ifa_p->ifa_addr || (ifa_p->ifa_name == NULL)) {
      ifa_p = ifa_p->ifa_next;
      continue;
    }
    pcap_if_t *alldevs;
    pcap_if_t *d;
    if (ifa_p->ifa_addr->sa_family == AF_PACKET) {
      struct sockaddr_ll *s = (struct sockaddr_ll *)ifa_p->ifa_addr;
      uint8_t mac[6] = {s->sll_addr[0],
                        s->sll_addr[1],
                        s->sll_addr[2],
                        s->sll_addr[3],
                        s->sll_addr[4],
                        s->sll_addr[5]};
      if (memcmp(srcMacAddr_p, mac, 6) == 0) {
        char *x = ifa_p->ifa_name;
        uint8_t ifa_name_length = 0;
        while(*x != '\0') {
          ifa_name_length++;
          x++;
        }
        if(ifa_name_length >= adapterNameSize) {
          return 0;
        }
        strncpy(adapterName, ifa_p->ifa_name, ifa_name_length);
        strncpy(deviceNPFName, ifa_p->ifa_name, ifa_name_length);

        if (pcap_findalldevs(&alldevs, errBuf_g) == 0) {
          for (d = alldevs; d; d = d->next) {
            if (strncmp(d->name, adapterName, strlen(adapterName)) == 0) {
              found = 1;
              break;
            }
          }
        }
        pcap_freealldevs(alldevs);
      }
    }
    ifa_p = ifa_p->ifa_next;
  }
  freeifaddrs(ifAddrStruct_p);
  return found;
}

/**
 * Initialize the Ethernet driver
 *
 * adaptorDescription will be something like
 *   "Realtek USB GbE Family Controller #2"
 *
 * pcap_open_live will want a "device" parameter which will look
 * like (depending on pcap version it seems)
 *   - \Device\NPF_{4E273621-5161-46C8-895A-48D0E52A0B83}
 * or
 *   - {4E273621-5161-46C8-895A-48D0E52A0B83}
 */
static int InitEthDriver(int tblIndex)
{
  char adapterName[IFNAMSIZ + 4];
  char deviceNPFName[sizeof(adapterName)];

  memset(adapterName, 0, sizeof(adapterName));
  memset(deviceNPFName, 0, sizeof(deviceNPFName));
  if (!GetPcapAdaptorName(ethLinkDescription_g[tblIndex].intfMac,
                          adapterName,
                          sizeof(adapterName),
                          deviceNPFName)) {
    return SES_PORT_MAC_NOT_FOUND;
  }

  /* Open the adapter */
  if ((ethLinkDescription_g[tblIndex].hPcap =
       pcap_open_live(deviceNPFName,  // device name
                      65536, // snapshot len
                      17,    // PCAP_OPENFLAG_MAX_RESPONSIVENESS   16
                             // | PCAP_OPENFLAG_PROMISCUOUS   1
                             // This flag configures the adapter for maximum responsiveness and
                             // the adapter has to go in promiscuous mode
                      10,    // read timeout
                      errBuf_g)) == NULL) { // error buffer
    return SES_PORT_PCAP_ADAPTOR_OPEN_FAIL;
  }

  /* Apply a dummy filter to filter out everything */
  if (ApplyFilter(tblIndex, "less 0") != SES_PORT_OK) {
    return SES_PORT_ERROR;
  }

  int *indexParam = NULL;
  if (SES_PORT_Malloc((void **)&indexParam, sizeof(int)) != 0)
    return SES_PORT_ERROR;
  *indexParam = tblIndex;

  int err = pthread_create(&ethLinkDescription_g[tblIndex].thread,
                           NULL,
                           &RcvPacketsAsyncTask,
                           indexParam);
  if (err != 0)
  {
    pcap_close(ethLinkDescription_g[tblIndex].hPcap);
    ethLinkDescription_g[tblIndex].hPcap = NULL;
    return SES_PORT_THREAD_FAIL;
  }
  return SES_PORT_OK;
}

/**
* Send a frame over the Ethernet Interface
*/
static int SendEthMessage(int tblIndex, uint16_t length, void *data_p)
{
  int result;

  result = pcap_sendpacket(ethLinkDescription_g[tblIndex].hPcap,  // Adapter
                           data_p,                                // buffer with the packet
                           length);                               // size
  if (result != 0) {
    // Print error
    DBG_ERROR("%s", pcap_geterr(ethLinkDescription_g[tblIndex].hPcap));
    return SES_PORT_PCAP_SEND_PACKET_FAIL;
  }

  return SES_PORT_OK;
}

/**
* RcvPacketsAsyncTask
*/
static void *RcvPacketsAsyncTask(void* data)
{
  int rv;
  struct pcap_pkthdr* header_p = NULL;
  const u_char* pktData_p = NULL;
  int tableIdx = *(int *)data;
  SES_PORT_Free(data);

  /* Read the packets */
  while (ethLinkDescription_g[tableIdx].stopThread == false) {
    rv = pcap_next_ex(ethLinkDescription_g[tableIdx].hPcap,
                      &header_p,
                      &pktData_p);
    if (rv != 1) {
      /* Timeout elapsed with no packet received (or error)
       * -- just keep trying */
      continue;
    }

    if ((header_p == NULL) || (pktData_p == NULL)) {
      continue;
    }

    SES_ReceiveMessage(tableIdx,
                       SES_PORT_ethInterface,
                       header_p->caplen,
                       (void*)pktData_p,
                       (-1),
                       (0),
                       NULL);

  }

  return (void*)(int64_t)SES_PORT_OK;
}

/**
* Get link description entry
*/
static int GetLinkDescriptionEntry(void)
{
  int i;
  int freeEntry = -1;

  for (i = 0; i < SES_PORT_MAX_ETH_LINKS; i++) {
    if (ethLinkDescription_g[i].initialized == 0) {
      freeEntry = i;
      break;
    }
  }

  return freeEntry;
}

static int IsSourceMacInUse(uint8_t* srcMacAddr_p)
{
  int i;
  int srcMacNotUsed = SES_PORT_OK;

  for (i = 0; i < SES_PORT_MAX_ETH_LINKS; i++) {
    if ((ethLinkDescription_g[i].initialized)) {
      if (!memcmp(srcMacAddr_p,
                  ethLinkDescription_g[i].intfMac,
                  SES_PORT_ETH_MAC_LEN)) {
        srcMacNotUsed = SES_PORT_ERROR;
        break;
      }
    }
  }

  return srcMacNotUsed;
}

// End Static Functions *******************************************************
