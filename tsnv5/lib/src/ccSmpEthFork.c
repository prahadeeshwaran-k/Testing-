/*
 *  Copyright (c)  2019 - 2024 Clearcom All Rights Reserved.
 *
 *  This software is proprietary and confidential to Clearcom
 *  and its licensors.
 *
 */


#include <string.h>
#include <stdint.h>
#include "../h_stock/ccSmpDebug.h"
#include "../h_stock/ccSmpStackApi.h"
#include "../h_stock/ccSmpEthFork.h"

#include "../h_stock/ccRouteLibrary.h"

#ifdef SERVER_SIDE
#include "../h_stock/CC_CORE_gpio_d.h"
#endif

/* number of receive clients (etype) supported */
#define SUPPORTED_ETHERTYPES (8)

/* number of receive clients (MAC address) supported */
#define SUPPORTED_MACS (10)

/* max supported port for check */
#define MAX_PORTS (6)

/* number of frame types supported */
#define SUPPORTED_FRAME_TYPES (3)

/* maximum number of send frames in process */
#define SUPPORTED_SEND_ACTIVE (1)

/* infinite wait for exclusion semaphore */
#define INFINITE_WAIT (-1)

/* length values for frame fields */
#define MAC_LENGTH              (6) /* bytes in MAC address */
#define VLAN_LENGTH             (4) /* bytes in VLAN tag */
#define ETHERTYPE_LENGTH        (2) /* bytes in ethertype */

/* maximum number of switch ports */
#define SUPPORTED_PORTS         (6)

/* attribute mask */
#define TIMESTAMP_REQUEST_MASK (CC_REQUEST_FREERUN_TIMESTAMP_ATTRIBUTE|\
                                CC_REQUEST_SYNTONIZED_TIMESTAMP_ATTRIBUTE)

typedef struct {
  int forkFrameCount;
  int nonForkFrameCount;
} SMP_ethForkStatistics_t;

typedef struct {
  uint8_t macAddress[6];
  uint32_t attributesRequested;
  CC_rxCallback_tp callback;
} forkMacTbl_t;

typedef struct {
  uint16_t ethertype;
  uint16_t ethertypeMask;
  uint8_t matchCount;
  const CC_matchData_t *matchData_p;
  uint32_t attributesRequested;
  CC_rxCallback_tp callback;
} forkEtypeTbl_t;

typedef struct {
  int32_t frameType;
  SMP_forkRecvCallback_t callback;
} forkFrameTypeTbl_t;

typedef struct {
  uint8_t valid;
  int32_t rxPort;
  uint32_t attributesRequested;
  CC_rxCallback_tp callback;
} forkPortTbl_t;


static int forkInitialized_g = 0;
static int forkInstalledEtypes_g = 0;
static int forkInstalledMacs_g = 0;
static int forkInstalledFrameTypes_g = 0;
static int forkInstalledPorts_g = 0;
static void *forkExclusionSem_g;
static forkMacTbl_t forkMacTbl_g[SUPPORTED_MACS] = {0};
static forkEtypeTbl_t forkEtypeTbl_g[SUPPORTED_ETHERTYPES] = {0};
static forkFrameTypeTbl_t forkFrameTypeTbl_g[SUPPORTED_FRAME_TYPES] = {0};
static forkPortTbl_t forkPortTbl_g[SUPPORTED_PORTS] = {0};
static SMP_ethForkStatistics_t ethForkStatistics_g = { 0,0 };
#ifdef SERVER_SIDE
static CC_CORE_gpioHostInterface_t SMP_hostInterface_g;
static int SMP_hostInterfaceEthPort_g;
#endif
static int32_t SMP_SetAttributeData(uint32_t attribsRequested,
                                    CC_frameAttributes_t *attrib_p,
                                    int32_t rxPort,
                                    CC_timeSpec_t *timestamp_p);

/* Initialize the Ethernet fork unit */
int CCSmpForkInit(void)
{
  if (forkInitialized_g)
    return SMP_FORK_ALREADY_INITIALIZED;

  forkExclusionSem_g = CCPortCreateSemaphore(1, 1);
  if (forkExclusionSem_g == NULL)
    return SMP_FORK_ERROR;
#ifdef SERVER_SIDE
  SMP_hostInterface_g  = CC_CORE_GpioGetHostInterface();
  SMP_hostInterfaceEthPort_g  = CC_CORE_GpioGetHostInterfaceEthPort();
#endif

  forkInitialized_g = 1;

  return SMP_FORK_OK;
}

/* install callback to call for a given Ethertype */
int CCSmpForkRegisterEthertype(uint16_t ethertype,
                              uint16_t ethertypeMask,
                              uint8_t matchCount,
                              const CC_matchData_t *matchData_p,
                              uint32_t attributeRequestMask,
                              CC_rxCallback_tp rxCallback_p)
{
  int i;
  int j;

  if (forkInstalledEtypes_g >= SUPPORTED_ETHERTYPES)
    return SMP_FORK_NO_RESOURCES;

  if((matchCount > CC_MATCH_COUNT) ||
     (rxCallback_p == NULL) ||
     (rxCallback_p == (CC_rxCallback_tp)CC_REMOTE_CALLBACK))
  {
    return SMP_INVALID_PARAM;
  }
  
  CCPortWaitSemaphore(forkExclusionSem_g, INFINITE_WAIT);
  /* insert the new ethertype/callback into list in sorted fashion */
  for (i = 0; i <= forkInstalledEtypes_g; i++) {
    if (i < forkInstalledEtypes_g) {
      if (ethertype == forkEtypeTbl_g[i].ethertype) {
        CCPortSignalSemaphore(forkExclusionSem_g);
        return SMP_FORK_ALREADY_INITIALIZED;
      }
      if (ethertype < forkEtypeTbl_g[i].ethertype) {
        for (j = forkInstalledEtypes_g; j > i; j--) {
          forkEtypeTbl_g[j].ethertype = forkEtypeTbl_g[j - 1].ethertype;
          forkEtypeTbl_g[j].ethertypeMask = forkEtypeTbl_g[j - 1].ethertypeMask;
          forkEtypeTbl_g[j].matchCount = forkEtypeTbl_g[j - 1].matchCount;
          forkEtypeTbl_g[j].matchData_p = forkEtypeTbl_g[j - 1].matchData_p;
          forkEtypeTbl_g[j].attributesRequested = forkEtypeTbl_g[j - 1].attributesRequested;
          forkEtypeTbl_g[j].callback = forkEtypeTbl_g[j - 1].callback;
        }
        forkEtypeTbl_g[i].ethertype = ethertype;
        forkEtypeTbl_g[i].ethertypeMask = ethertypeMask;
        forkEtypeTbl_g[i].matchCount = matchCount;
        forkEtypeTbl_g[i].matchData_p = matchData_p;
        forkEtypeTbl_g[i].attributesRequested = attributeRequestMask;
        forkEtypeTbl_g[i].callback = rxCallback_p;
        break;
      }
    }
    else { /* at end of table */
      forkEtypeTbl_g[i].ethertype = ethertype;
      forkEtypeTbl_g[i].ethertypeMask = ethertypeMask;
      forkEtypeTbl_g[i].matchCount = matchCount;
      forkEtypeTbl_g[i].matchData_p = matchData_p;
      forkEtypeTbl_g[i].attributesRequested = attributeRequestMask;
      forkEtypeTbl_g[i].callback = rxCallback_p;
      break;
    }
  }

  forkInstalledEtypes_g++;
  CCPortSignalSemaphore(forkExclusionSem_g);

  return SMP_FORK_OK;
}

/* install callback to call for a given MAC Address */
int CCSmpForkRegisterMac(uint8_t *mac_p,
                        uint32_t attributeRequestMask,
                        CC_rxCallback_tp rxCallback_p)
{
  int i;
  int j;
  int compareVal;

  if (forkInstalledMacs_g >= SUPPORTED_MACS)
    return SMP_FORK_NO_RESOURCES;

  if ((rxCallback_p == NULL) || (rxCallback_p == (CC_rxCallback_tp)CC_REMOTE_CALLBACK))
    return SMP_INVALID_PARAM;

  CCPortWaitSemaphore(forkExclusionSem_g, INFINITE_WAIT);
  /* insert the new MAC address/callback into list in sorted fashion */
  for (i = 0; i <= forkInstalledMacs_g; i++) {
    if (i < forkInstalledMacs_g) {
      compareVal = memcmp(mac_p, forkMacTbl_g[i].macAddress, 6);
      if (compareVal == 0) {
        CCPortSignalSemaphore(forkExclusionSem_g);
        return SMP_FORK_ALREADY_INITIALIZED;
      }
      if (compareVal < 0) {
        for (j = forkInstalledMacs_g; j > i; j--) {
          memcpy(forkMacTbl_g[j].macAddress, forkMacTbl_g[j - 1].macAddress, 6);
          forkMacTbl_g[j].attributesRequested = forkMacTbl_g[j - 1].attributesRequested;
          forkMacTbl_g[j].callback = forkMacTbl_g[j - 1].callback;
        }
        memcpy(forkMacTbl_g[i].macAddress, mac_p, 6);
        forkMacTbl_g[i].attributesRequested = attributeRequestMask;
        forkMacTbl_g[i].callback = rxCallback_p;
        break;
      }
    }
    else { /* at end of table */
      memcpy(forkMacTbl_g[i].macAddress, mac_p, 6);
      forkMacTbl_g[i].attributesRequested = attributeRequestMask;
      forkMacTbl_g[i].callback = rxCallback_p;
      break;
    }
  }

  forkInstalledMacs_g++;
  CCPortSignalSemaphore(forkExclusionSem_g);

  return SMP_FORK_OK;
}

/* Remove callback to call for a given MAC Address */
int CCSmpForkRemoveMAC(uint8_t *mac_p)
{
  int i;
  int j;
  int compareVal;
  uint8_t match = 0;

  CCPortWaitSemaphore(forkExclusionSem_g, INFINITE_WAIT);
  /* remove MAC address/callback into list in sorted fashion */
  for (i = 0; i < forkInstalledMacs_g; i++) {
    compareVal = memcmp(mac_p, forkMacTbl_g[i].macAddress, 6);
    if (compareVal == 0) {
      /* if not the last entry, overwrite with the subsequent entries
       * If last entry, only decrement the counter */
      if (i < forkInstalledMacs_g-1) {
        for (j = i; j < forkInstalledMacs_g-1; j++) {
          memcpy(forkMacTbl_g[j].macAddress, forkMacTbl_g[j + 1].macAddress, 6);
          forkMacTbl_g[j].attributesRequested = forkMacTbl_g[j + 1].attributesRequested;
          forkMacTbl_g[j].callback = forkMacTbl_g[j + 1].callback;
        }
      }
      forkInstalledMacs_g--;
      match = 1;
      // Reset the last entry
      memset(&forkMacTbl_g[forkInstalledMacs_g],
             0,
             sizeof(forkMacTbl_t));
      break;
    }
  }

  CCPortSignalSemaphore(forkExclusionSem_g);

  if (!match) {
    return SMP_FORK_ERROR;
  }

  return SMP_FORK_OK;
}

/* install callback to call for a given frame type */
int CCSmpForkRegisterFrameType(int32_t frameType,
                              SMP_forkRecvCallback_t rxCallback_p)
{
  int i;
  int j;

  if (forkInstalledFrameTypes_g >= SUPPORTED_FRAME_TYPES)
    return SMP_FORK_NO_RESOURCES;

  if (rxCallback_p == NULL)
    return SMP_INVALID_PARAM;

  CCPortWaitSemaphore(forkExclusionSem_g, INFINITE_WAIT);

  /* insert the new frame type and callback into list in sorted fashion */
  for (i = 0; i <= forkInstalledFrameTypes_g; i++) {
    if (i < forkInstalledFrameTypes_g) {
      if (frameType == forkFrameTypeTbl_g[i].frameType) {
        CCPortSignalSemaphore(forkExclusionSem_g);
        return SMP_FORK_ALREADY_INITIALIZED;
      }
      if (frameType < forkFrameTypeTbl_g[i].frameType) {
        for (j = forkInstalledFrameTypes_g; j > i; j--) {
          forkFrameTypeTbl_g[j].frameType = forkFrameTypeTbl_g[j - 1].frameType;
          forkFrameTypeTbl_g[j].callback = forkFrameTypeTbl_g[j - 1].callback;
        }
        forkFrameTypeTbl_g[i].frameType = frameType;
        forkFrameTypeTbl_g[i].callback = rxCallback_p;
        break;
      }
    }
    else { /* at end of table */
      forkFrameTypeTbl_g[i].frameType = frameType;
      forkFrameTypeTbl_g[i].callback = rxCallback_p;
      break;
    }
  }

  forkInstalledFrameTypes_g++;
  CCPortSignalSemaphore(forkExclusionSem_g);

  return SMP_FORK_OK;
}

/* Remove callback to call for a given ethertype */
int CCSmpForkRemoveEtype(uint16_t ethertype)
{
  int i;
  int j;
  uint8_t match = 0;

  CCPortWaitSemaphore(forkExclusionSem_g, INFINITE_WAIT);
  /* Remove etype/callback in sorted fashion */
  for (i = 0; i < forkInstalledEtypes_g; i++) {
    if (ethertype == forkEtypeTbl_g[i].ethertype) {
      /* If not the last entry, overwrite with the subsequent entries
       * If last entry, only decrement the counter */
      if (i < (forkInstalledEtypes_g - 1)) {
        for (j = i; j < (forkInstalledEtypes_g - 1); j++) {
          forkEtypeTbl_g[j].ethertype = forkEtypeTbl_g[j + 1].ethertype;
          forkEtypeTbl_g[j].ethertypeMask = forkEtypeTbl_g[j + 1].ethertypeMask;
          forkEtypeTbl_g[j].matchCount = forkEtypeTbl_g[j + 1].matchCount;
          forkEtypeTbl_g[j].matchData_p = forkEtypeTbl_g[j + 1].matchData_p;
          forkEtypeTbl_g[j].attributesRequested =
            forkEtypeTbl_g[j + 1].attributesRequested;
          forkEtypeTbl_g[j].callback = forkEtypeTbl_g[j + 1].callback;
        }
      }
      forkInstalledEtypes_g--;
      match = 1;
      // Reset the last entry
      memset(&forkEtypeTbl_g[forkInstalledEtypes_g],
             0,
             sizeof(forkEtypeTbl_t));
      break;
    }
  }

  CCPortSignalSemaphore(forkExclusionSem_g);

  if (!match) {
    return SMP_FORK_ERROR;
  }

  return SMP_FORK_OK;
}

int CCSmpForkRegisterPort(uint32_t rxPort,
                         uint32_t attributeRequestMask,
                         CC_rxCallback_tp rxCallback_p)
{
  if((rxCallback_p == NULL) ||
     (rxCallback_p == (CC_rxCallback_tp)CC_REMOTE_CALLBACK) ||
     (rxPort >= SUPPORTED_PORTS)) 
  {
    return SMP_INVALID_PARAM;
  }

  if (forkInstalledPorts_g >= SUPPORTED_PORTS)
    return SMP_FORK_NO_RESOURCES;

  CCPortWaitSemaphore(forkExclusionSem_g, INFINITE_WAIT);

  if (forkPortTbl_g[rxPort].valid) {
    CCPortSignalSemaphore(forkExclusionSem_g);
    return SMP_FORK_ALREADY_INITIALIZED;
  }

  forkPortTbl_g[rxPort].rxPort = rxPort;
  forkPortTbl_g[rxPort].attributesRequested = attributeRequestMask;
  forkPortTbl_g[rxPort].callback = rxCallback_p;
  forkPortTbl_g[rxPort].valid = 1;

  forkInstalledPorts_g++;
  CCPortSignalSemaphore(forkExclusionSem_g);

  return SMP_FORK_OK;
}

int CCSmpForkRemovePort(uint32_t rxPort)
{
  if (rxPort >= SUPPORTED_PORTS) {
    return SMP_INVALID_PARAM;
  }

  CCPortWaitSemaphore(forkExclusionSem_g, INFINITE_WAIT);

  if (!forkPortTbl_g[rxPort].valid) {
    CCPortSignalSemaphore(forkExclusionSem_g);
    return SMP_FORK_ERROR;
  }

  forkPortTbl_g[rxPort].rxPort = 0;
  forkPortTbl_g[rxPort].attributesRequested = 0;
  forkPortTbl_g[rxPort].callback = 0;
  forkPortTbl_g[rxPort].valid = 0;

  forkInstalledPorts_g--;

  CCPortSignalSemaphore(forkExclusionSem_g);

  return SMP_FORK_OK;
}

int32_t CCSmpForkReceiveMessage(ccID_t ccId,
                               CC_PORT_intfType_t intfType,
                               int32_t size,
                               void *data_p,
                               int32_t rxPort,
                               int32_t frameType,
                               CC_timeSpec_t* timestamp_p)
{
  int32_t rv = SMP_FORK_OK;
  int32_t i, j;
  uint8_t *u8_p = data_p;
#ifdef SERVER_SIDE
  uint8_t* srcMac_p;
#else
  (void)intfType;
#endif
  uint8_t matchCount;
  uint8_t dataMatched;
  const CC_matchData_t *matchData_p;
  int8_t smpEtypeDetected = 0;
  uint16_t ethertype = 0;
  uint16_t subtype = 0;
  int32_t length;
  uint16_t offset;
  CC_frameAttributes_t attributes;
  uint8_t cmpDataMasked;
  uint16_t cmpEthertypeMasked;
  uint8_t rxDataMasked;
  uint16_t ethertypeMasked;

  if (intfType == CC_PORT_ethInterface) {
    CCPortWaitSemaphore(forkExclusionSem_g, INFINITE_WAIT);
    for (i = 0; i < forkInstalledFrameTypes_g; i++) {
      if (frameType == forkFrameTypeTbl_g[i].frameType) {
        ethForkStatistics_g.forkFrameCount++;
        rv = forkFrameTypeTbl_g[i].callback(size,
                                            data_p,
                                            rxPort,
                                            frameType,
                                            timestamp_p);
        CCPortSignalSemaphore(forkExclusionSem_g);
        return rv;
      }
    }

    /* data_p is pointing to the destination MAC address in the frame */
    for (i = 0; i < forkInstalledMacs_g; i++) {
      if (memcmp(data_p, (void*)forkMacTbl_g[i].macAddress, MAC_LENGTH) == 0) {
        ethForkStatistics_g.forkFrameCount++;
        SMP_SetAttributeData(forkMacTbl_g[i].attributesRequested,
                             &attributes,
                             rxPort,
                             timestamp_p);
        forkMacTbl_g[i].callback(size, data_p, &attributes);
        CCPortSignalSemaphore(forkExclusionSem_g);
        return SMP_OK;
      }
    }

    /* get ethertype from frame in host byte order */
    u8_p += MAC_LENGTH + MAC_LENGTH;
    ethertype = (uint16_t)((u8_p[0] << 8) | u8_p[1]);
    if (ethertype == CC_PORT_VLAN_TAG_ETYPE) {
      u8_p += VLAN_LENGTH;  /* skip 4-byte VLAN header */
      ethertype = (uint16_t)((u8_p[0] << 8) | u8_p[1]);
    }

    u8_p += ETHERTYPE_LENGTH;
    for (i = 0; i < forkInstalledEtypes_g; i++) {
      ethertypeMasked = ethertype & forkEtypeTbl_g[i].ethertypeMask;
      cmpEthertypeMasked = forkEtypeTbl_g[i].ethertype & forkEtypeTbl_g[i].ethertypeMask;

      if (ethertypeMasked != cmpEthertypeMasked)
        continue;

      dataMatched = 1;
      for (matchCount = 0, matchData_p = forkEtypeTbl_g[i].matchData_p;
           (matchCount < forkEtypeTbl_g[i].matchCount) && dataMatched; matchCount++) {
        offset = matchData_p[matchCount].offset;
        for (j = 0; (j < matchData_p[matchCount].length) && dataMatched; j++) {
          rxDataMasked = *(u8_p + offset++) & matchData_p[matchCount].mask_p[j];
          cmpDataMasked = matchData_p[matchCount].data_p[j] & matchData_p[matchCount].mask_p[j];
          dataMatched &= (rxDataMasked == cmpDataMasked);
        }
      }

      if ((forkEtypeTbl_g[i].ethertypeMask || forkEtypeTbl_g[i].matchCount) && dataMatched) {
        ethForkStatistics_g.forkFrameCount++;
        SMP_SetAttributeData(forkEtypeTbl_g[i].attributesRequested,
                             &attributes,
                             rxPort,
                             timestamp_p);
        forkEtypeTbl_g[i].callback(size, data_p, &attributes);
        CCPortSignalSemaphore(forkExclusionSem_g);
        return SMP_OK;
      }
    }

    /* get subtype from frame in host byte order */
    subtype = (uint16_t)((u8_p[0] << 8) | u8_p[1]);

    /* Check if callback for port is applied for non-SMP messages */
    for (i = 0; i < SUPPORTED_PORTS; i++) 
    {
      if((forkPortTbl_g[i].rxPort == rxPort) &&
         (forkPortTbl_g[i].valid) &&
         (ethertype != CC_PORT_ADI_ETH_TYPE) &&
         (subtype != CC_PORT_SMP_ETH_SUBTYPE)) 
      {
        ethForkStatistics_g.forkFrameCount++;
        SMP_SetAttributeData(forkPortTbl_g[i].attributesRequested,
                             &attributes,
                             rxPort,
                             timestamp_p);
        forkPortTbl_g[i].callback(size, data_p, &attributes);
        CCPortSignalSemaphore(forkExclusionSem_g);
        return SMP_OK;
      }
    }
   
    CCPortSignalSemaphore(forkExclusionSem_g);
  }

#ifdef SERVER_SIDE
  switch (SMP_hostInterface_g) {
    case HOST_IF_SPI_SINGLE:
    case HOST_IF_SPI_DUAL:
    case HOST_IF_SPI_QUAD:
      // SPI HOST
      if (intfType != CC_PORT_spiInterface) {
        // Not received over SPI
        return SMP_FORK_ERROR;
      }
      break;
    case HOST_IF_RGMII_NO_DELAY:
    case HOST_IF_RGMII_RX_DELAY:
    case HOST_IF_RGMII_TX_DELAY:
    case HOST_IF_RGMII_RX_TX_DELAY:
    case HOST_IF_RMII_CLK_INT:
    case HOST_IF_RMII_CLK_EXT:
    case HOST_IF_SGMII:
    case HOST_IF_1000BASE_KX:
    case HOST_IF_100BASE_FX:
      if (intfType != CC_PORT_ethInterface) ||
          (SMP_hostInterfaceEthPort_g != rxPort)) {
        // Not received over Ethernet or received via non host port.
        return SMP_FORK_ERROR;
      }
      break;
  default:
    // UNKNOWN Host mode
    return SMP_FORK_ERROR;
  }
#endif

  if (intfType == CC_PORT_ethInterface) {
    /* didn't find MAC address or Ethertype in tables */
    ethForkStatistics_g.nonForkFrameCount++;

#ifdef SERVER_SIDE
    /* Filter out SMP messages not destined for this device */
    if (ccId == INVALID_CC_DEVICE_ID) {
      return SMP_OK;
    }
#endif

    /* determine if frame has an SMP message */
    if((ethertype == CC_PORT_ADI_ETH_TYPE) &&
       (subtype == CC_PORT_SMP_ETH_SUBTYPE))
    {
#ifdef SERVER_SIDE
      // Copy source MAC
      srcMac_p = (uint8_t *)data_p + MAC_LENGTH;
      CCRouteSetDeviceMac(0, srcMac_p);
#endif
      // Skip the subtype and reserved fields to point at the SMP data length
      u8_p += 4;
      length = u8_p[1] << 8 | u8_p[0];

      // Point at the SMP header
      u8_p += 2;
      smpEtypeDetected = 1;
    } else if (ethertype == CC_PORT_BOOT_ETH_TYPE) {
      length = u8_p[1] << 8 | u8_p[0];
      // Point at the SMP header
      u8_p += 2;
      smpEtypeDetected = 1;
    }
  }

  if (smpEtypeDetected)
    // If the SMP ethertype is detected in the frame continue to parse the data
    return CCSmpReceiveMessage(ccId, length, u8_p);
  else {
    // SMP ethertype was not detected, check entire data buffer for SMP message via SPI
    length = size;
    return CCSmpReceiveMessage(ccId, length, data_p);
  }
}

static int32_t SMP_SetAttributeData(uint32_t attribsRequested,
                                    CC_frameAttributes_t *attrib_p,
                                    int32_t rxPort,
                                    CC_timeSpec_t *timestamp_p)
{
  if (attrib_p == NULL)
    return SMP_INVALID_PARAM;

  memset(attrib_p, 0, sizeof(CC_frameAttributes_t));
  if((attribsRequested & CC_REQUEST_PORT_ATTRIBUTE) &&
     (rxPort >= 0) && (rxPort < MAX_PORTS)) 
  {
    attrib_p->attributeMask |= CC_REQUEST_PORT_ATTRIBUTE;
    attrib_p->port = rxPort;
  }
  if ((attribsRequested & TIMESTAMP_REQUEST_MASK) && (timestamp_p != NULL)) {
    attrib_p->attributeMask |= (attribsRequested & TIMESTAMP_REQUEST_MASK);
    memcpy(&(attrib_p->timestamp), timestamp_p, sizeof(CC_timeSpec_t));
  }
  return SMP_OK;
}
