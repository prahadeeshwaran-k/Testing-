/*
 *  Copyright (c)  2019 - 2024 Analog Devices, Inc. All Rights Reserved.
 *
 *  This software is proprietary and confidential to Analog Devices, Inc.
 *  and its licensors.
 *
 */

#ifndef SMP_SERVICES_H
#define SMP_SERVICES_H

#define SMP_SERVICE_VERSION_MAJOR (0)
#define SMP_SERVICE_VERSION_MINOR (0)
#define SMP_MAX_SERVICE           (255)

/* -------------------------------------------------
 * Moved from ImageLoader_API.h
 * SMP Message Types (SMP_ServiceProgram "function" codes):
 */
/*      SES to HOST:   */
#define SMP_PROG_SERVICE_IMG_REQUEST       (0)
#define SMP_PROG_SERVICE_ABORT_ACK         (1)
#define SMP_PROG_SERVICE_ACK               (2)
#define SMP_PROG_SERVICE_NAK               (3)
#define SMP_PROG_SERVICE_XFER_SUCCESS      (4)

/*     HOST to SES:   */
#define SMP_PROG_SERVICE_FIRST_DATA_BLOCK  (16)
#define SMP_PROG_SERVICE_NEXT_DATA_BLOCK   (17)
#define SMP_PROG_SERVICE_XFER_COMPLETE     (18)
#define SMP_PROGRAM_SERVICE_ABORT_XFER     (19)
#define SMP_PROG_SERVICE_NAK_TO_DEVICE     (20)
#define SMP_PROG_SERVICE_EXIT_IML          (21)
/* -------------------------------------------------
 * SMP Message Types (SMP_ServiceProgrammingMode "function" codes):
 */
/*      SES to HOST:   */
#define SMP_BOOTLOADER_WAKEUP_ACK          (0)
#define SMP_FLASH_ERASE_SUCCESS            (1)
#define SMP_FLASH_ERASE_FAILED             (2)
#define SMP_SEC_HDR_VER_FAILED             (3)
#define SMP_IMG_HASH_INVALID               (4)
#define SMP_ABORT_PROG_MODE                (5)
#define SMP_SEC_HDR_VER_SUCCESS            (6)

/*     HOST to SES:   */
#define SMP_FW_PROGRAMMING_MODE            (16)
#define SMP_BOOTLOADER_LOAD_MODE_HOST      (17)
#define SMP_BOOTLOADER_LOAD_MODE_REMOTE    (18)
#define SMP_FLASH_ERASE_REQ                (19)

/* the supported services for messaging subsystem
 * must be < SMP_SUPPORTED_SERVICES
 *
 * Must Match between host and SES
 *
 * Versioning:
 *   different version_major between host and SES are incompatible
 *   a later version_minor is a superset of previous version_minor
 */
typedef enum {
  SMP_serviceEndMsgSet       = 0x00,     /* no further data */
  SMP_serviceMessaging       = 0x01,     /* the SMP stack   */
  SMP_serviceDeviceInfo      = 0x02,     /* basic device info */
  SMP_serviceApplication     = 0x03,     /* top level application */

  SMP_serviceProgram         = 0x08,     /* SES flash programming services */
  SMP_serviceEthernet        = 0x09,     /* send/receive Ethernet frames   */
  SMP_serviceProgrammingMode = 0x0A,

  SMP_serviceRemsPROFINET    = 0x10,
  SMP_serviceRemsEIP         = 0x11,
  SMP_serviceRemsEtherCAT    = 0x12,
  SMP_serviceRemsPOWERLINK   = 0x13,
  SMP_serviceRemsMODBUS      = 0x14,

  /* add new services here */
  SMP_serviceSesSWITCH       = 0x56,
  SMP_serviceSesSwitchTime   = 0x57,
  SMP_serviceSesTimeSync     = 0x58,
  SMP_serviceSesPreemption   = 0x59,
  SMP_serviceSesScheduledTraffic = 0x60,
  SMP_serviceSesVlan         = 0x61,
  SMP_serviceSesFrameApi     = 0x62,
  SMP_serviceSesEvent        = 0x63,
  SMP_serviceSesPsfp         = 0x64,
  SMP_serviceSesStream       = 0x65,
  SMP_serviceSesLogicalMac   = 0x66,
  SMP_serviceSesLldp         = 0x67,
  SMP_serviceSesPrpHsr       = 0x68,
  SMP_serviceSesSendList     = 0x69,
  SMP_serviceSesMrp          = 0x6A,
  SMP_serviceSesFrer         = 0x6B,
  SMP_serviceSesIgmp         = 0x6C,
  SMP_serviceSesMstp         = 0x6D,

  SMP_serviceTest0           = 0xf0,
  SMP_serviceTest1           = 0xf1,
  SMP_serviceTest2           = 0xf2,
  SMP_serviceTest3           = 0xf3,
  SMP_serviceTest4           = 0xf4,
  SMP_serviceTest5           = 0xf5,
  SMP_serviceTest6           = 0xf6,
  SMP_serviceTest7           = 0xf7,
  SMP_serviceTest8           = 0xf8,
  SMP_serviceTest9           = 0xf9,
  SMP_serviceTest10          = 0xfa,
  SMP_serviceTest11          = 0xfb,
  SMP_serviceTest12          = 0xfc,
  SMP_serviceTest13          = 0xfd,
  SMP_serviceTest14          = 0xfe,
  SMP_serviceTest15          = 0xff,

} SMP_service_t;

#endif /* SMP_SERVICES_H */