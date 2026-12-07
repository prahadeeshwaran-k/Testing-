/*
 *  Copyright (c)  2019 - 2026 Analog Devices, Inc. All Rights Reserved.
 *
 *  This software is proprietary and confidential to Analog Devices, Inc.
 *  and its licensors.
 *
 */


#include <string.h>
#include <stdint.h>
#include "SMP_debug.h"
#include "SMP_stack_api.h"
#include "SMP_eth_fork.h"

#include "SES_ROUTE_library.h"

#ifdef SERVER_SIDE
#include "SES_CORE_gpio_d.h"

#ifdef SES_MAX_DEVICES
#undef SES_MAX_DEVICES
#endif
#define SES_MAX_DEVICES (0)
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
#define INFINITE_WAIT ((uint32_t) 0xFFFFFFFF)

/* length values for frame fields */
#define MAC_LENGTH              (6) /* bytes in MAC address */
#define VLAN_LENGTH             (4) /* bytes in VLAN tag */
#define ETHERTYPE_LENGTH        (2) /* bytes in ethertype */

/* maximum number of switch ports */
#define SUPPORTED_PORTS         (6)

/* attribute mask */
#define TIMESTAMP_REQUEST_MASK (SES_REQUEST_FREERUN_TIMESTAMP_ATTRIBUTE|\
                                SES_REQUEST_SYNTONIZED_TIMESTAMP_ATTRIBUTE)

typedef struct {
  int32_t forkFrameCount;
  int32_t nonForkFrameCount;
} SMP_ethForkStatistics_t;

typedef struct {
  uint8_t macAddress[6];
  uint32_t attributesRequested;
  SES_rxCallback_tp callback;
  void *cbParam_p;
} forkMacTbl_t;

typedef struct {
  uint16_t ethertype;
  uint16_t ethertypeMask;
  uint8_t matchCount;
  const SES_matchData_t *matchData_p;
  uint32_t attributesRequested;
  SES_rxCallback_tp callback;
  void *cbParam_p;
} forkEtypeTbl_t;

typedef struct {
  int32_t frameType;
  SMP_forkRecvCallback_t callback;
} forkFrameTypeTbl_t;

typedef struct {
  uint8_t valid;
  uint32_t rxPort;
  uint32_t attributesRequested;
  SES_rxCallback_tp callback;
  void *cbParam_p;
} forkPortTbl_t;


static int32_t forkInitialized_g = 0;
static int32_t forkInstalledEtypes_g[SES_MAX_DEVICES+1] = {0};
static int32_t forkInstalledMacs_g[SES_MAX_DEVICES+1] = {0};
static int32_t forkInstalledFrameTypes_g = 0;
static int32_t forkInstalledPorts_g = 0;
static void *forkExclusionSem_g;
static forkMacTbl_t forkMacTbl_g[SES_MAX_DEVICES+1][SUPPORTED_MACS] = {0};
static forkEtypeTbl_t forkEtypeTbl_g[SES_MAX_DEVICES+1][SUPPORTED_ETHERTYPES] = {0};
static forkFrameTypeTbl_t forkFrameTypeTbl_g[SUPPORTED_FRAME_TYPES] = {0};
static forkPortTbl_t forkPortTbl_g[SUPPORTED_PORTS] = {0};
static SMP_ethForkStatistics_t ethForkStatistics_g = { 0,0 };
#ifdef SERVER_SIDE
static SES_CORE_gpioHostInterface_t SMP_hostInterface_g;
static int32_t SMP_hostInterfaceEthPort_g;
#endif

static int32_t SMP_SetAttributeData(uint32_t attribsRequested,
                                    SES_frameAttributes_t *attrib_p,
                                    int32_t rxPort,
                                    SES_timeSpec_t *timestamp_p,
                                    sesID_t sesId);

/* Initialize the Ethernet fork unit */
int32_t SMP_ForkInit(void)
{
  if (forkInitialized_g)
    return SMP_FORK_ALREADY_INITIALIZED;

  forkExclusionSem_g = SES_PORT_CreateSemaphore(1, 1);
  if (forkExclusionSem_g == NULL)
    return SMP_FORK_ERROR;
#ifdef SERVER_SIDE
  SMP_hostInterface_g  = SES_CORE_GpioGetHostInterface();
  SMP_hostInterfaceEthPort_g  = SES_CORE_GpioGetHostInterfaceEthPort();
#endif

  forkInitialized_g = 1;

  return SMP_FORK_OK;
}

/* install callback to call for a given device and ethertype */
int32_t SMP_ForkRegisterEthertypeForDevice(sesID_t sesId,
                                           uint16_t ethertype,
                                           uint16_t ethertypeMask,
                                           uint8_t matchCount,
                                           const SES_matchData_t *matchData_p,
                                           uint32_t attributeRequestMask,
                                           SES_rxCallback_tp rxCallback_p,
                                           void * cbParam_p)
{
  int32_t i;
  int32_t j;

  if ((matchCount > SES_MATCH_COUNT) ||
      (rxCallback_p == NULL) ||
      (rxCallback_p == (SES_rxCallback_tp)SES_REMOTE_CALLBACK) ||
      (sesId > SES_MAX_DEVICES))
    return SMP_INVALID_PARAM;

  if (forkInstalledEtypes_g[sesId] >= SUPPORTED_ETHERTYPES)
    return SMP_FORK_NO_RESOURCES;

  SES_PORT_WaitSemaphore(forkExclusionSem_g, INFINITE_WAIT);
  /* insert the new ethertype/callback into list in sorted fashion */
  for (i = 0; i <= forkInstalledEtypes_g[sesId]; i++) {
    if (i < forkInstalledEtypes_g[sesId]) {
      if (ethertype == forkEtypeTbl_g[sesId][i].ethertype) {
        SES_PORT_SignalSemaphore(forkExclusionSem_g);
        return SMP_FORK_ALREADY_INITIALIZED;
      }
      if (ethertype < forkEtypeTbl_g[sesId][i].ethertype) {
        for (j = forkInstalledEtypes_g[sesId]; j > i; j--) {
          forkEtypeTbl_g[sesId][j].ethertype = forkEtypeTbl_g[sesId][j - 1].ethertype;
          forkEtypeTbl_g[sesId][j].ethertypeMask = forkEtypeTbl_g[sesId][j - 1].ethertypeMask;
          forkEtypeTbl_g[sesId][j].matchCount = forkEtypeTbl_g[sesId][j - 1].matchCount;
          forkEtypeTbl_g[sesId][j].matchData_p = forkEtypeTbl_g[sesId][j - 1].matchData_p;
          forkEtypeTbl_g[sesId][j].attributesRequested = forkEtypeTbl_g[sesId][j - 1].attributesRequested;
          forkEtypeTbl_g[sesId][j].callback = forkEtypeTbl_g[sesId][j - 1].callback;
          forkEtypeTbl_g[sesId][j].cbParam_p = forkEtypeTbl_g[sesId][j - 1].cbParam_p;
        }
        forkEtypeTbl_g[sesId][i].ethertype = ethertype;
        forkEtypeTbl_g[sesId][i].ethertypeMask = ethertypeMask;
        forkEtypeTbl_g[sesId][i].matchCount = matchCount;
        forkEtypeTbl_g[sesId][i].matchData_p = matchData_p;
        forkEtypeTbl_g[sesId][i].attributesRequested = attributeRequestMask;
        forkEtypeTbl_g[sesId][i].callback = rxCallback_p;
        forkEtypeTbl_g[sesId][i].cbParam_p = cbParam_p;
        break;
      }
    }
    else { /* at end of table */
      forkEtypeTbl_g[sesId][i].ethertype = ethertype;
      forkEtypeTbl_g[sesId][i].ethertypeMask = ethertypeMask;
      forkEtypeTbl_g[sesId][i].matchCount = matchCount;
      forkEtypeTbl_g[sesId][i].matchData_p = matchData_p;
      forkEtypeTbl_g[sesId][i].attributesRequested = attributeRequestMask;
      forkEtypeTbl_g[sesId][i].callback = rxCallback_p;
      forkEtypeTbl_g[sesId][i].cbParam_p = cbParam_p;
      break;
    }
  }

  forkInstalledEtypes_g[sesId]++;
  SES_PORT_SignalSemaphore(forkExclusionSem_g);

  return SMP_FORK_OK;
}

/* remove callback for a device and ethertype combination */
int32_t SMP_ForkRemoveEtypeForDevice(sesID_t sesId, uint16_t ethertype)
{
  int32_t i;
  int32_t j;
  uint8_t match = 0;

  if (sesId > SES_MAX_DEVICES)
    return SMP_INVALID_PARAM;

  if (forkInstalledEtypes_g[sesId] >= SUPPORTED_ETHERTYPES)
    return SMP_FORK_NO_RESOURCES;

  SES_PORT_WaitSemaphore(forkExclusionSem_g, INFINITE_WAIT);
  /* Remove etype/callback in sorted fashion */
  for (i = 0; i < forkInstalledEtypes_g[sesId]; i++) {
    if (ethertype == forkEtypeTbl_g[sesId][i].ethertype) {
      /* If not the last entry, overwrite with the subsequent entries
       * If last entry, only decrement the counter */
      if (i < (forkInstalledEtypes_g[sesId] - 1)) {
        for (j = i; j < (forkInstalledEtypes_g[sesId] - 1); j++) {
          forkEtypeTbl_g[sesId][j].ethertype = forkEtypeTbl_g[sesId][j + 1].ethertype;
          forkEtypeTbl_g[sesId][j].ethertypeMask = forkEtypeTbl_g[sesId][j + 1].ethertypeMask;
          forkEtypeTbl_g[sesId][j].matchCount = forkEtypeTbl_g[sesId][j + 1].matchCount;
          forkEtypeTbl_g[sesId][j].matchData_p = forkEtypeTbl_g[sesId][j + 1].matchData_p;
          forkEtypeTbl_g[sesId][j].attributesRequested =
            forkEtypeTbl_g[sesId][j + 1].attributesRequested;
          forkEtypeTbl_g[sesId][j].callback = forkEtypeTbl_g[sesId][j + 1].callback;
          forkEtypeTbl_g[sesId][j].cbParam_p = forkEtypeTbl_g[sesId][j + 1].cbParam_p;
        }
      }
      forkInstalledEtypes_g[sesId]--;
      match = 1;
      // Reset the last entry
      memset(&forkEtypeTbl_g[sesId][forkInstalledEtypes_g[sesId]],
             0,
             sizeof(forkEtypeTbl_t));
      break;
    }
  }

  SES_PORT_SignalSemaphore(forkExclusionSem_g);

  if (!match) {
    return SMP_FORK_ERROR;
  }

  return SMP_FORK_OK;
}

/* install callback to call for a given device and MAC address */
int32_t SMP_ForkRegisterMacForDevice(sesID_t sesId,
                                     uint8_t *mac_p,
                                     uint32_t attributeRequestMask,
                                     SES_rxCallback_tp rxCallback_p,
                                     void *cbParam_p)
{
  int32_t i;
  int32_t j;
  int32_t compareVal;

  if ((rxCallback_p == NULL) ||
      (rxCallback_p == (SES_rxCallback_tp)SES_REMOTE_CALLBACK) ||
      (sesId > SES_MAX_DEVICES))
    return SMP_INVALID_PARAM;

  if (forkInstalledMacs_g[sesId] >= SUPPORTED_MACS)
    return SMP_FORK_NO_RESOURCES;

  SES_PORT_WaitSemaphore(forkExclusionSem_g, INFINITE_WAIT);
  /* insert the new MAC address/callback into list in sorted fashion */
  for (i = 0; i <= forkInstalledMacs_g[sesId]; i++) {
    if (i < forkInstalledMacs_g[sesId]) {
      compareVal = memcmp(mac_p, forkMacTbl_g[sesId][i].macAddress, 6);
      if (compareVal == 0) {
        SES_PORT_SignalSemaphore(forkExclusionSem_g);
        return SMP_FORK_ALREADY_INITIALIZED;
      }
      if (compareVal < 0) {
        for (j = forkInstalledMacs_g[sesId]; j > i; j--) {
          memcpy(forkMacTbl_g[sesId][j].macAddress, forkMacTbl_g[sesId][j - 1].macAddress, 6);
          forkMacTbl_g[sesId][j].attributesRequested = forkMacTbl_g[sesId][j - 1].attributesRequested;
          forkMacTbl_g[sesId][j].callback = forkMacTbl_g[sesId][j - 1].callback;
          forkMacTbl_g[sesId][j].cbParam_p = forkMacTbl_g[sesId][j - 1].cbParam_p;
        }
        memcpy(forkMacTbl_g[sesId][i].macAddress, mac_p, 6);
        forkMacTbl_g[sesId][i].attributesRequested = attributeRequestMask;
        forkMacTbl_g[sesId][i].callback = rxCallback_p;
        forkMacTbl_g[sesId][i].cbParam_p = cbParam_p;
        break;
      }
    }
    else { /* at end of table */
      memcpy(forkMacTbl_g[sesId][i].macAddress, mac_p, 6);
      forkMacTbl_g[sesId][i].attributesRequested = attributeRequestMask;
      forkMacTbl_g[sesId][i].callback = rxCallback_p;
      forkMacTbl_g[sesId][i].cbParam_p = cbParam_p;
      break;
    }
  }

  forkInstalledMacs_g[sesId]++;
  SES_PORT_SignalSemaphore(forkExclusionSem_g);

  return SMP_FORK_OK;
}

/* Remove callback to call for a given MAC Address */
int32_t SMP_ForkRemoveMacForDevice(sesID_t sesId,
                                   uint8_t *mac_p)
{
  int32_t i;
  int32_t j;
  int32_t compareVal;
  uint8_t match = 0;

  if ((sesId > SES_MAX_DEVICES) ||
      (mac_p == NULL))
    return SMP_INVALID_PARAM;

  SES_PORT_WaitSemaphore(forkExclusionSem_g, INFINITE_WAIT);
  /* remove MAC address/callback into list in sorted fashion */
  for (i = 0; i < forkInstalledMacs_g[sesId]; i++) {
    compareVal = memcmp(mac_p, forkMacTbl_g[sesId][i].macAddress, 6);
    if (compareVal == 0) {
      /* if not the last entry, overwrite with the subsequent entries
       * If last entry, only decrement the counter */
      if (i < forkInstalledMacs_g[sesId]-1) {
        for (j = i; j < forkInstalledMacs_g[sesId]-1; j++) {
          memcpy(forkMacTbl_g[sesId][j].macAddress, forkMacTbl_g[sesId][j + 1].macAddress, 6);
          forkMacTbl_g[sesId][j].attributesRequested = forkMacTbl_g[sesId][j + 1].attributesRequested;
          forkMacTbl_g[sesId][j].callback = forkMacTbl_g[sesId][j + 1].callback;
          forkMacTbl_g[sesId][j].cbParam_p = forkMacTbl_g[sesId][j + 1].cbParam_p;
        }
      }
      forkInstalledMacs_g[sesId]--;
      match = 1;
      // Reset the last entry
      memset(&forkMacTbl_g[sesId][forkInstalledMacs_g[sesId]],
             0,
             sizeof(forkMacTbl_t));
      break;
    }
  }

  SES_PORT_SignalSemaphore(forkExclusionSem_g);

  if (!match) {
    return SMP_FORK_ERROR;
  }

  return SMP_FORK_OK;
}

/* install callback to call for a given frame type */
int32_t SMP_ForkRegisterFrameType(int32_t frameType,
                                  SMP_forkRecvCallback_t rxCallback_p)
{
  int32_t i;
  int32_t j;

  if (forkInstalledFrameTypes_g >= SUPPORTED_FRAME_TYPES)
    return SMP_FORK_NO_RESOURCES;

  if (rxCallback_p == NULL)
    return SMP_INVALID_PARAM;

  SES_PORT_WaitSemaphore(forkExclusionSem_g, INFINITE_WAIT);

  /* insert the new frame type and callback into list in sorted fashion */
  for (i = 0; i <= forkInstalledFrameTypes_g; i++) {
    if (i < forkInstalledFrameTypes_g) {
      if (frameType == forkFrameTypeTbl_g[i].frameType) {
        SES_PORT_SignalSemaphore(forkExclusionSem_g);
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
  SES_PORT_SignalSemaphore(forkExclusionSem_g);

  return SMP_FORK_OK;
}

int32_t SMP_ForkRegisterPort(uint32_t rxPort,
                             uint32_t attributeRequestMask,
                             SES_rxCallback_tp rxCallback_p,
                             void *cbParam_p)
{
  if ((rxCallback_p == NULL) ||
      (rxCallback_p == (SES_rxCallback_tp)SES_REMOTE_CALLBACK) ||
      (rxPort >= SUPPORTED_PORTS)) {
    return SMP_INVALID_PARAM;
  }

  if (forkInstalledPorts_g >= SUPPORTED_PORTS)
    return SMP_FORK_NO_RESOURCES;

  SES_PORT_WaitSemaphore(forkExclusionSem_g, INFINITE_WAIT);

  if (forkPortTbl_g[rxPort].valid) {
    SES_PORT_SignalSemaphore(forkExclusionSem_g);
    return SMP_FORK_ALREADY_INITIALIZED;
  }

  forkPortTbl_g[rxPort].rxPort = rxPort;
  forkPortTbl_g[rxPort].attributesRequested = attributeRequestMask;
  forkPortTbl_g[rxPort].callback = rxCallback_p;
  forkPortTbl_g[rxPort].cbParam_p = cbParam_p;
  forkPortTbl_g[rxPort].valid = 1;

  forkInstalledPorts_g++;
  SES_PORT_SignalSemaphore(forkExclusionSem_g);

  return SMP_FORK_OK;
}

int32_t SMP_ForkRemovePort(uint32_t rxPort)
{
  if (rxPort >= SUPPORTED_PORTS) {
    return SMP_INVALID_PARAM;
  }

  SES_PORT_WaitSemaphore(forkExclusionSem_g, INFINITE_WAIT);

  if (!forkPortTbl_g[rxPort].valid) {
    SES_PORT_SignalSemaphore(forkExclusionSem_g);
    return SMP_FORK_ERROR;
  }

  forkPortTbl_g[rxPort].rxPort = 0;
  forkPortTbl_g[rxPort].attributesRequested = 0;
  forkPortTbl_g[rxPort].callback = 0;
  forkPortTbl_g[rxPort].cbParam_p = NULL;
  forkPortTbl_g[rxPort].valid = 0;

  forkInstalledPorts_g--;

  SES_PORT_SignalSemaphore(forkExclusionSem_g);

  return SMP_FORK_OK;
}

int32_t SMP_ForkReceiveMessage(sesID_t sesId,
                               SES_PORT_intfType_t intfType,
                               int32_t size,
                               void *data_p,
                               int32_t rxPort,
                               int32_t frameType,
                               SES_timeSpec_t* timestamp_p)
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
  const SES_matchData_t *matchData_p;
  int8_t smpEtypeDetected = 0;
  uint16_t ethertype = 0;
  uint16_t subtype = 0;
  int32_t length;
  uint16_t offset;
  SES_frameAttributes_t attributes;
  uint8_t cmpDataMasked;
  uint16_t cmpEthertypeMasked;
  uint8_t rxDataMasked;
  uint16_t ethertypeMasked;

  if (intfType == SES_PORT_ethInterface) {
    SES_PORT_WaitSemaphore(forkExclusionSem_g, INFINITE_WAIT);
    for (i = 0; i < forkInstalledFrameTypes_g; i++) {
      if (frameType == forkFrameTypeTbl_g[i].frameType) {
        ethForkStatistics_g.forkFrameCount++;
        rv = forkFrameTypeTbl_g[i].callback(size,
                                            data_p,
                                            rxPort,
                                            frameType,
                                            timestamp_p);
        SES_PORT_SignalSemaphore(forkExclusionSem_g);
        return rv;
      }
    }

    /* data_p is pointing to the destination MAC address in the frame */
    for (i = 0; i < forkInstalledMacs_g[sesId]; i++) {
      if (memcmp(data_p, (void*)forkMacTbl_g[sesId][i].macAddress, MAC_LENGTH) == 0) {
        ethForkStatistics_g.forkFrameCount++;
        SMP_SetAttributeData(forkMacTbl_g[sesId][i].attributesRequested,
                             &attributes,
                             rxPort,
                             timestamp_p,
                             sesId);
        forkMacTbl_g[sesId][i].callback(forkMacTbl_g[sesId][i].cbParam_p,
                                        size,
                                        data_p,
                                        &attributes);
        SES_PORT_SignalSemaphore(forkExclusionSem_g);
        return SMP_OK;
      }
    }

    /* get ethertype from frame in host byte order */
    u8_p += MAC_LENGTH + MAC_LENGTH;
    ethertype = (uint16_t)(u8_p[0] << 8 | u8_p[1]);
    if (ethertype == SES_PORT_VLAN_TAG_ETYPE) {
      u8_p += VLAN_LENGTH;  /* skip 4-byte VLAN header */
      ethertype = (uint16_t)(u8_p[0] << 8 | u8_p[1]);
    }

    u8_p += ETHERTYPE_LENGTH;
    for (i = 0; i < forkInstalledEtypes_g[sesId]; i++) {
      ethertypeMasked = ethertype & forkEtypeTbl_g[sesId][i].ethertypeMask;
      cmpEthertypeMasked = forkEtypeTbl_g[sesId][i].ethertype & forkEtypeTbl_g[sesId][i].ethertypeMask;

      if (ethertypeMasked != cmpEthertypeMasked)
        continue;

      dataMatched = 1;
      for (matchCount = 0, matchData_p = forkEtypeTbl_g[sesId][i].matchData_p;
           (matchCount < forkEtypeTbl_g[sesId][i].matchCount) && dataMatched; matchCount++) {
        offset = matchData_p[matchCount].offset;
        for (j = 0; (j < matchData_p[matchCount].length) && dataMatched; j++) {
          rxDataMasked = *(u8_p + offset++) & matchData_p[matchCount].mask_p[j];
          cmpDataMasked = matchData_p[matchCount].data_p[j] & matchData_p[matchCount].mask_p[j];
          dataMatched &= (rxDataMasked == cmpDataMasked);
        }
      }

      if ((forkEtypeTbl_g[sesId][i].ethertypeMask || forkEtypeTbl_g[sesId][i].matchCount) && dataMatched) {
        ethForkStatistics_g.forkFrameCount++;
        SMP_SetAttributeData(forkEtypeTbl_g[sesId][i].attributesRequested,
                             &attributes,
                             rxPort,
                             timestamp_p,
                             sesId);
        forkEtypeTbl_g[sesId][i].callback(forkEtypeTbl_g[sesId][i].cbParam_p,
                                          size,
                                          data_p,
                                          &attributes);
        SES_PORT_SignalSemaphore(forkExclusionSem_g);
        return SMP_OK;
      }
    }

    /* get subtype from frame in host byte order */
    subtype = (uint16_t)(u8_p[0] << 8 | u8_p[1]);

    /* Check if callback for port is applied for non-SMP messages */
    for (i = 0; i < SUPPORTED_PORTS; i++) {
      if ((forkPortTbl_g[i].rxPort == (uint32_t)rxPort) &&
          (forkPortTbl_g[i].valid) &&
          (ethertype != SES_PORT_ADI_ETH_TYPE) &&
          (subtype != SES_PORT_SMP_ETH_SUBTYPE)) {
        ethForkStatistics_g.forkFrameCount++;
        SMP_SetAttributeData(forkPortTbl_g[i].attributesRequested,
                             &attributes,
                             rxPort,
                             timestamp_p,
                             sesId);
        forkPortTbl_g[i].callback(forkPortTbl_g[i].cbParam_p,
                                  size,
                                  data_p,
                                  &attributes);
        SES_PORT_SignalSemaphore(forkExclusionSem_g);
        return SMP_OK;
      }
    }
    SES_PORT_SignalSemaphore(forkExclusionSem_g);
  }

#ifdef SERVER_SIDE
  switch (SMP_hostInterface_g) {
    case HOST_IF_SPI_SINGLE:
    case HOST_IF_SPI_DUAL:
    case HOST_IF_SPI_QUAD:
      // SPI HOST
      if (intfType != SES_PORT_spiInterface) {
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
      if ((intfType != SES_PORT_ethInterface) ||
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

  if (intfType == SES_PORT_ethInterface) {
    /* didn't find MAC address or Ethertype in tables */
    ethForkStatistics_g.nonForkFrameCount++;

#ifdef SERVER_SIDE
    /* Filter out SMP messages not destined for this device */
    if (sesId == INVALID_SES_DEVICE_ID) {
      return SMP_OK;
    }
#endif

    /* determine if frame has an SMP message */
    if ((ethertype == SES_PORT_ADI_ETH_TYPE) &&
        (subtype == SES_PORT_SMP_ETH_SUBTYPE))
    {
#ifdef SERVER_SIDE
      // Copy source MAC
      srcMac_p = (uint8_t *)data_p + MAC_LENGTH;
      SES_ROUTE_SetDeviceMac(0, srcMac_p);
#endif
      // Skip the subtype and reserved fields to point at the SMP data length
      u8_p += 4;
      length = u8_p[1] << 8 | u8_p[0];

      // Point at the SMP header
      u8_p += 2;
      smpEtypeDetected = 1;
    } else if (ethertype == SES_PORT_BOOT_ETH_TYPE) {
      length = u8_p[1] << 8 | u8_p[0];
      // Point at the SMP header
      u8_p += 2;
      smpEtypeDetected = 1;
    }
  }

  if (smpEtypeDetected)
    // If the SMP ethertype is detected in the frame continue to parse the data
    return SMP_ReceiveMessage(sesId, length, u8_p);
  else {
    // SMP ethertype was not detected, check entire data buffer for SMP message via SPI
    length = size;
    return SMP_ReceiveMessage(sesId, length, data_p);
  }
}

static int32_t SMP_SetAttributeData(uint32_t attribsRequested,
                                    SES_frameAttributes_t *attrib_p,
                                    int32_t rxPort,
                                    SES_timeSpec_t *timestamp_p,
                                    sesID_t sesId)
{
  if (attrib_p == NULL)
    return SMP_INVALID_PARAM;

  memset(attrib_p, 0, sizeof(SES_frameAttributes_t));
  if ((attribsRequested & SES_REQUEST_PORT_ATTRIBUTE) &&
    ((rxPort >= 0) && (rxPort < MAX_PORTS))) {
    attrib_p->attributeMask |= SES_REQUEST_PORT_ATTRIBUTE;
    attrib_p->port = (uint32_t)rxPort;
  }
  if ((attribsRequested & TIMESTAMP_REQUEST_MASK) && (timestamp_p != NULL)) {
    attrib_p->attributeMask |= (attribsRequested & TIMESTAMP_REQUEST_MASK);
    memcpy(&(attrib_p->timestamp), timestamp_p, sizeof(SES_timeSpec_t));
  }
  attrib_p->sesId = sesId;
  return SMP_OK;
}
