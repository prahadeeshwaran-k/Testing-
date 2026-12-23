/*********************************************************************
 *  CC_PORT_SPIDEV_interface.c
 *
 *  Copyright (c) 2026 Clearcom  All Rights Reserved.
 *
 *  This software is proprietary and confidential to Analog Devices,
 *  Inc. and its licensors.
 *********************************************************************/
#if 0
#define _GNU_SOURCE                     /* for O_CLOEXEC */

#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <errno.h>                     /* errno, EINTR */
#include <sys/ioctl.h>
#include <linux/spi/spidev.h>
#include <pthread.h>
#include <fcntl.h>
#include <poll.h>
#include <unistd.h>
#include <dirent.h>

#include "../h_stock/ccDebug.h"
#include "../h/ccPortApi.h"
#include "../h/ccPortInterface.h"

/*===================================================================
 *  Macro definitions � taken from the original implementation
 *===================================================================*/
#define CC_PORT_SPI_MAX_TYPE                (15)
#define CC_PORT_SPI_TFER_TYPE_MASK          (0xF)
#define CC_PORT_SEM_INFINITE_WAIT           (-1)
#define POSIX_PATH_MAX                       (256 + 3)

/* SPI commands */
#define CC_PORT_SPI_READ_CMD                (0x80)
#define CC_PORT_SPI_WRITE_CMD               (0x40)
#define CC_PORT_SPI_CMD_SZ                  (0x1)

/* SPI configuration */
#define SPI_BITS_PER_WORD                    (8)
#define SPIDEV_PATH                          "/dev/"
#define SPIDEV_PREFIX                        "spi"

/*===================================================================
 *  Type definitions � GPIO is now a simple file descriptor
 *===================================================================*/
typedef struct {
    bool      initialized;
    void*     spiProtectSem;
    bool      stopThread;
    int       spiDev;            /* /dev/spidevX.Y file */
    int       gpioFd;            /* sysfs �value� descriptor */
    uint32_t  pinNumber;         /* numeric GPIO line */
    uint32_t  mode;
    uint32_t  speed;
    pthread_t thread;
    CC_PORT_SPI_mode_t spiMode;
} CC_PORT_spiLinkDescription_t;

/*===================================================================
 *  Global data
 *===================================================================*/
static CC_PORT_spiLinkDescription_t spiLinkDescription_g[CC_PORT_MAX_SPI_LINKS] = {
    { .gpioFd = -1 }               /* sentinel � not exported */
};
static void *dataTableProtectionSem_gp = NULL;

/*===================================================================
 *  Forward declarations
 *===================================================================*/
static int  GetNextEntryAvailable(void);
static int  ReadMessage(int tblIndex);
static int  SpiRead(int tblIndex, uint16_t length, uint8_t *dataRx_p);
static void *ThreadSpiRecv(void *data);

/*===================================================================
 *  Helper � sysfs GPIO export / open
 *===================================================================*/
static int gpio_export_and_open(uint32_t gpio_number)
{
    char   path[64];
    int    fd, ret;
    char   buf[32];
    ssize_t len;

    /* Export the line � ignore EBUSY (already exported) */
    fd = open("/sys/class/gpio/export", O_WRONLY | O_CLOEXEC);
    if (fd >= 0) {
        len = snprintf(buf, sizeof(buf), "%u", gpio_number);
        write(fd, buf, len);
        close(fd);
    }

#if 1
    /* Set direction = input */
    snprintf(path, sizeof(path), "/sys/class/gpio/gpio%u/direction",
             gpio_number);
    fd = open(path, O_WRONLY | O_CLOEXEC);
    if (fd < 0) {
        perror("open gpio direction");
        return -1;
    }
    write(fd, "in", 2);
    close(fd);
#endif

    /* Open the value file (read-only) */
    snprintf(path, sizeof(path), "/sys/class/gpio/gpio%u/value",
             gpio_number);
    fd = open(path, O_RDONLY | O_CLOEXEC);
    if (fd < 0) {
        perror("open gpio value");
        return -1;
    }

#if 1
    /* Disable edge detection � we will use POLLPRI */
    snprintf(path, sizeof(path), "/sys/class/gpio/gpio%u/edge",
             gpio_number);
    ret = open(path, O_WRONLY);
    if (ret >= 0) {
        write(ret, "both", 4);
        close(ret);
    }
#endif

    return fd;
}

static void gpio_close_and_unexport(int fd, uint32_t gpio_number)
{
    if (fd >= 0)
        close(fd);

    fd = open("/sys/class/gpio/unexport", O_WRONLY | O_CLOEXEC);
    if (fd >= 0) {
        char buf[32];
        ssize_t len = snprintf(buf, sizeof(buf), "%u", gpio_number);
        write(fd, buf, len);
        close(fd);
    }
}

/*===================================================================
 *  Optional definitions for newer kernel headers
 *===================================================================*/
#ifndef SPI_TX_DUAL
#define SPI_TX_DUAL   (1 << 0)
#endif
#ifndef SPI_RX_DUAL
#define SPI_RX_DUAL   (1 << 1)
#endif
#ifndef SPI_TX_QUAD
#define SPI_TX_QUAD   (1 << 2)
#endif
#ifndef SPI_RX_QUAD
#define SPI_RX_QUAD   (1 << 3)
#endif
#ifndef SPI_IOC_WR_MODE32
#define SPI_IOC_WR_MODE32   _IOW(SPI_IOC_MAGIC, 5, __u32)
#endif

/*===================================================================
 *  Public API � initialise the interface
 *===================================================================*/
int CCPortSpiInit(void *param_p,
                      CC_PORT_intfType_t *intfType_p,
                      uint8_t *srcMac)
{
    int                     intfHandle = 0;
    uint32_t                tempU32   = 0;
    char                    buffer[POSIX_PATH_MAX] = {0};
    const char             *portNumber_p = NULL;

    /* Parameter validation */
    if (param_p == NULL)
        return CC_PORT_INVALID_PARAM;

    CC_PORT_SpidevInitParams_t *initParams_p = param_p;

    /* Create the global protection semaphore on first use */
    if (dataTableProtectionSem_gp == NULL) {
        dataTableProtectionSem_gp = CCPortCreateSemaphore(1, 1);
        if (dataTableProtectionSem_gp == NULL)
            return CC_PORT_ERROR;
    }

    CCPortWaitSemaphore(dataTableProtectionSem_gp,
                           CC_PORT_PROTECTION_TIMEOUT);

    intfHandle = GetNextEntryAvailable();
    if (intfHandle < CC_PORT_OK) {
        CCPortSignalSemaphore(dataTableProtectionSem_gp);
        return CC_PORT_ERROR;
    }

    /* Semaphore protecting the SPI device */
    spiLinkDescription_g[intfHandle].spiProtectSem =
        CCPortCreateSemaphore(1, 1);
    if (spiLinkDescription_g[intfHandle].spiProtectSem == NULL) {
        CCPortSignalSemaphore(dataTableProtectionSem_gp);
        return CC_PORT_ERROR;
    }

    /* -------------------------------------------------------------
     *  GPIO handling � sysfs version
     * ---------------------------------------------------------- */
    strcpy(buffer, initParams_p->gpioPin);
    strtok(buffer, ":");                    /* chip name � ignored */
    portNumber_p = strtok(NULL, ":");       /* GPIO number as string */
    if (portNumber_p == NULL) {
        printf("Invalid GPIO port number\n");
        CCPortSignalSemaphore(dataTableProtectionSem_gp);
        return CC_PORT_ERROR;
    }

    printf("Func: %s.... LINE : %d\n",__func__,  __LINE__);

    spiLinkDescription_g[intfHandle].pinNumber = (uint32_t)atoi(portNumber_p);

    spiLinkDescription_g[intfHandle].gpioFd =
        gpio_export_and_open(spiLinkDescription_g[intfHandle].pinNumber);
    if (spiLinkDescription_g[intfHandle].gpioFd < 0) {
        CCPortSignalSemaphore(dataTableProtectionSem_gp);
        return CC_PORT_ERROR;
    }

    printf("Func: %s.... LINE : %d\n",__func__,  __LINE__);
    printf("GPIO FD : %d\t Pin Number : %d\n", spiLinkDescription_g[intfHandle].gpioFd, spiLinkDescription_g[intfHandle].pinNumber);

    /* -------------------------------------------------------------
     *  SPI device handling (unchanged)
     * ---------------------------------------------------------- */
    spiLinkDescription_g[intfHandle].spiDev =
        open(initParams_p->spiDevice, O_RDWR);
    if (spiLinkDescription_g[intfHandle].spiDev < 0) {
        CCPortSignalSemaphore(dataTableProtectionSem_gp);
        return CC_PORT_ERROR;
    }

    printf("Func: %s.... LINE : %d\n",__func__,  __LINE__);

    tempU32 = SPI_MODE_0;
    spiLinkDescription_g[intfHandle].spiMode = initParams_p->spiMode;

    if (spiLinkDescription_g[intfHandle].spiMode == CC_PORT_SPI_dualMode) {
        tempU32 |= (SPI_TX_DUAL | SPI_RX_DUAL);
    } else if (spiLinkDescription_g[intfHandle].spiMode == CC_PORT_SPI_quadMode) {
        tempU32 |= (SPI_TX_QUAD | SPI_RX_QUAD);
    }

#if 0
    if (ioctl(spiLinkDescription_g[intfHandle].spiDev,
              SPI_IOC_WR_MODE32, &tempU32) < 0) {
#else
    if (ioctl(spiLinkDescription_g[intfHandle].spiDev,
              SPI_IOC_WR_MODE, &tempU32) < 0) { 
#endif
        CCPortSignalSemaphore(dataTableProtectionSem_gp);
    printf("Func: %s.... LINE : %d\n",__func__,  __LINE__);
        return CC_PORT_ERROR;
    }

    printf("Func: %s.... LINE : %d\n",__func__,  __LINE__);

    tempU32 = 0;
    if (ioctl(spiLinkDescription_g[intfHandle].spiDev,
              SPI_IOC_WR_LSB_FIRST, &tempU32) < 0) {
        CCPortSignalSemaphore(dataTableProtectionSem_gp);
        return CC_PORT_ERROR;
    }

    if (ioctl(spiLinkDescription_g[intfHandle].spiDev,
              SPI_IOC_WR_MAX_SPEED_HZ, &initParams_p->speed) < 0) {
        CCPortSignalSemaphore(dataTableProtectionSem_gp);
        return CC_PORT_ERROR;
    }
    spiLinkDescription_g[intfHandle].speed = initParams_p->speed;

    printf("Func: %s.... LINE : %d\n",__func__,  __LINE__);

    /* -------------------------------------------------------------
     *  Receiver thread � waits on GPIO edge via poll()
     * ---------------------------------------------------------- */
    CC_PORT_threadData_t *threadData = 0;
    if (CCPortMalloc((void **)&threadData,
                         sizeof(CC_PORT_threadData_t))) {
        CCPortSignalSemaphore(dataTableProtectionSem_gp);
        return CC_PORT_ERROR;
    }
    threadData->drvHdlIdx = intfHandle;

    printf("Func: %s.... LINE : %d\n",__func__,  __LINE__);

    pthread_create(&spiLinkDescription_g[intfHandle].thread,
                   NULL, ThreadSpiRecv, threadData);

    spiLinkDescription_g[intfHandle].initialized = true;
    CCPortSignalSemaphore(dataTableProtectionSem_gp);
    *intfType_p = CC_PORT_spiInterface;

    /* Unused parameter � keep compiler happy */
    (void)srcMac;

    return intfHandle;
}

/*===================================================================
 *  Public API � release the interface
 *===================================================================*/
int CCPortSpiRelease(int intfHandle)
{
    int rv = CC_PORT_OK;

    if (!spiLinkDescription_g[intfHandle].initialized)
        return CC_PORT_NOT_INITIALIZED;

    /* Ask the thread to terminate */
    spiLinkDescription_g[intfHandle].stopThread = true;
    rv = pthread_join(spiLinkDescription_g[intfHandle].thread, NULL);
    if (rv != 0)
        return CC_PORT_ERROR;

    /* Close GPIO and SPI file descriptors */
    CCPortWaitSemaphore(spiLinkDescription_g[intfHandle].spiProtectSem,
                           CC_PORT_PROTECTION_TIMEOUT);
    gpio_close_and_unexport(spiLinkDescription_g[intfHandle].gpioFd,
                            spiLinkDescription_g[intfHandle].pinNumber);
    close(spiLinkDescription_g[intfHandle].spiDev);
    CCPortSignalSemaphore(spiLinkDescription_g[intfHandle].spiProtectSem);
    rv = CCPortDeleteSemaphore(spiLinkDescription_g[intfHandle].spiProtectSem);
    if (rv != 0)
        return CC_PORT_ERROR;

    /* Clear the link-description entry */
    CCPortWaitSemaphore(dataTableProtectionSem_gp,
                           CC_PORT_PROTECTION_TIMEOUT);
    memset(&spiLinkDescription_g[intfHandle], 0,
           sizeof(CC_PORT_spiLinkDescription_t));
    spiLinkDescription_g[intfHandle].gpioFd = -1;   /* keep sentinel */
    CCPortSignalSemaphore(dataTableProtectionSem_gp);
    return CC_PORT_OK;
}

/*===================================================================
 *  Public API � send a message
 *===================================================================*/
int CCPortSpiSendMessage(int intfHandle, int size, void *data_p)
{
    int                     result   = CC_PORT_ERROR;
    int                     response = CC_PORT_ERROR;
    struct spi_ioc_transfer message  = {0};
    int                     spiFrmSz = size + 1;
    uint8_t                *tx_frame = NULL;
    uint8_t	           *tx_invert_frame = NULL;
    int iLoop = 0;

    if (!spiLinkDescription_g[intfHandle].initialized)
        return CC_PORT_NOT_INITIALIZED;
    if (spiLinkDescription_g[intfHandle].stopThread)
        return CC_PORT_NOT_INITIALIZED;
    if (data_p == NULL)
        return CC_PORT_INVALID_PARAM;

    if (CCPortMalloc((void **)&tx_frame, spiFrmSz) != CC_PORT_OK)
        return CC_PORT_ERROR;
    
    if (CCPortMalloc((void **)&tx_invert_frame, spiFrmSz) != CC_PORT_OK)
        return CC_PORT_ERROR;

    tx_frame[0] = CC_PORT_SPI_WRITE_CMD;
    memcpy(tx_frame + 1, data_p, size);

    printf("SPI Send Message :          ");
    for(iLoop = 0; iLoop <= message.len; iLoop++)
    {
	    printf("%X ", (unsigned char)tx_frame[iLoop]);
    }

    printf("\n");

    printf("SPI Inverted Send Message : ");
    for(iLoop = 0; iLoop <= message.len; iLoop++)
    {
	    tx_invert_frame[iLoop] = tx_frame[message.len - iLoop];
	    printf("%X ", (unsigned char)tx_invert_frame[iLoop]);
    }
    printf("\n");


    message.tx_buf        = (uint64_t)tx_invert_frame;
    message.rx_buf        = 0;
    message.len           = spiFrmSz;
    message.bits_per_word = SPI_BITS_PER_WORD;
    message.speed_hz      = spiLinkDescription_g[intfHandle].speed;

#ifdef HAVE_SPI_NBITS
    if (spiLinkDescription_g[intfHandle].spiMode == CC_PORT_SPI_dualMode) {
	    message.tx_nbits = 2;
    } else if (spiLinkDescription_g[intfHandle].spiMode == CC_PORT_SPI_quadMode) {
	    message.tx_nbits = 4;
    }
#endif


    CCPortWaitSemaphore(spiLinkDescription_g[intfHandle].spiProtectSem,
		    CC_PORT_SEM_INFINITE_WAIT);
    if (ioctl(spiLinkDescription_g[intfHandle].spiDev,
			    SPI_IOC_MESSAGE(1), &message) >= 0)
	    response = CC_PORT_OK;
    CCPortSignalSemaphore(spiLinkDescription_g[intfHandle].spiProtectSem);

    CCPortFree(tx_frame);
    CCPortFree(data_p);
    return response;
}

/*===================================================================
 *  Public API � enumerate spidev devices
 *===================================================================*/
int32_t CCPortSpiGetInterfaceInfo(char *interfaceInfo_p,
		uint16_t bufferSize)
{
	interfaceInfo_p[0] = '\0';
	DIR *dirp = opendir(SPIDEV_PATH);
	if (dirp == 0)
		return CC_PORT_ERROR;

	struct dirent *file_p = NULL;
	while (file_p = readdir(dirp)) != NULL) {
		if (strncmp(file_p->d_name, SPIDEV_PREFIX,
					sizeof(SPIDEV_PREFIX) - 1) == 0) {
			if (bufferSize > strlen(file_p->d_name) + sizeof(SPIDEV_PATH)) {
				strcat(interfaceInfo_p, SPIDEV_PATH);
				strcat(interfaceInfo_p, file_p->d_name);
				strcat(interfaceInfo_p, ",");
				bufferSize -= strlen(file_p->d_name) + sizeof(SPIDEV_PATH);
			}
		}
	}
	(void)closedir(dirp);
	return CC_PORT_OK;
}

/*===================================================================
 *  Static helper � find a free link-description slot
 *===================================================================*/
static int GetNextEntryAvailable(void)
{
	for (int i = 0; i < CC_PORT_MAX_SPI_LINKS; ++i) {
		if (!spiLinkDescription_g[i].initialized)
			return i;
	}
	return -1;
}

/*===================================================================
 *  Receiver thread � poll() on the sysfs �value� file
 *===================================================================*/
static void *ThreadSpiRecv(void *data)
{
	uint32_t               ret = CC_PORT_OK;
	CC_PORT_threadData_t  thdStruct;
	CC_PORT_threadData_t *thStruct_p = (CC_PORT_threadData_t *)data;

	memcpy(&thdStruct, thStruct_p, sizeof(CC_PORT_threadData_t));
	CCPortFree(thStruct_p);

	struct pollfd pfd;
	pfd.fd      = spiLinkDescription_g[thdStruct.drvHdlIdx].gpioFd;
	pfd.events  = POLLPRI;                 /* edge notification */
	pfd.revents = 0;

	printf("SPI Recv Thread Starts\n");
	/* Flush any stale state */
	lseek(pfd.fd, 0, SEEK_SET);
	char dummy;
	read(pfd.fd, &dummy, 1);

	while (!spiLinkDescription_g[thdStruct.drvHdlIdx].stopThread) {
#if 0
		int rc = poll(&pfd, 1, -1);        /* block forever */
		if (rc < 0) {
			if (errno == EINTR)            /* interrupted by a signal */
				continue;
			perror("poll");
			ret = CC_PORT_ERROR;
			break;
		}

		if (pfd.revents & (POLLPRI | POLLERR)) {
			lseek(pfd.fd, 0, SEEK_SET);
			char val;
			if (read(pfd.fd, &val, 1) == 1 && val == '1')
			{
				ReadMessage(thdStruct.drvHdlIdx);
				printf("SPI Read Message : %d\n", thdStruct.drvHdlIdx);
			}
		}
#endif
		lseek(pfd.fd, 0, SEEK_SET);
		char val;
		if (read(pfd.fd, &val, 1) == 1 && val == '1')
		{
			ReadMessage(thdStruct.drvHdlIdx);
			printf("SPI Read Message : %d\n", thdStruct.drvHdlIdx);
		}
		//printf("read() value : %d\n", val);
	}

	printf("Thread Recv Ends with poll FD : %d\n", pfd.fd);
	return (void *)(intptr_t)ret;
}

/*===================================================================
 *  Static functions � message handling (unchanged apart from macros)
 *===================================================================*/
static int ReadMessage(int tblIndex)
{
	int                     response = CC_PORT_OK;
	uint8_t                 transferType;
	int16_t                 txLength;
	int16_t                 pad_to_block;
	uint32_t                header = 0;
	int                     rxLength;
	uint8_t                *rx_frame = NULL;

	response = SpiRead(tblIndex, sizeof(header), (void *)&header);
	if (response != CC_PORT_OK)
		return response;

	/* Extract length (12�bits) and validate */
	rxLength = (uint16_t)(header & CC_PORT_SPI_LENGTH_MASK);
	if (rxLength != (~header >> CC_PORT_SPI_INVERTED_LENGTH_SHIFT) &
				CC_PORT_SPI_LENGTH_MASK))
		return CC_PORT_ERROR;

	/* Extract transfer type (4�bits) and validate */
	transferType = (header >> CC_PORT_SPI_TYPE_SHIFT) &
		CC_PORT_SPI_TFER_TYPE_MASK;
	if (transferType != (~header >> CC_PORT_SPI_INVERTED_TYPE_SHIFT) &
				CC_PORT_SPI_TFER_TYPE_MASK))
		return CC_PORT_ERROR;

	/* Round-up to block size and allocate a buffer for the payload */
	txLength = rxLength + CC_PORT_SPI_BLOCK_LENGTH - 1;
	txLength &= ~(CC_PORT_SPI_BLOCK_LENGTH - 1);
	pad_to_block = txLength - rxLength;

	response = CCPortMalloc((void **)&rx_frame,
			rxLength + pad_to_block);
	if (response != CC_PORT_OK)
		return CC_PORT_ERROR;

	response = SpiRead(tblIndex,
			(uint16_t)(rxLength + pad_to_block),
			(void *)rx_frame);
	if (response != CC_PORT_OK) {
		(void)CCPortFree(rx_frame);
		return response;
	}

	response = CCReceiveMessage(tblIndex,
			CC_PORT_spiInterface,
			rxLength,
			(void *)rx_frame,
			-1,
			0,
			NULL);
	CCPortFree(rx_frame);
	return response;
}

/*-------------------------------------------------------------
 *  SpiRead � round-up to block boundary, issue a full-duplex
 *  transfer and copy the payload to the caller.
 *----------------------------------------------------------*/
static int SpiRead(int tblIndex, uint16_t length, uint8_t *dataRx_p)
{
	int                     response = CC_PORT_OK;
	int16_t                 txLength;
	int16_t                 pad_to_block;
	uint8_t                *tx_frame = NULL;
	uint8_t                *rx_frame = NULL;
	int                     spiFrmSz;
	struct spi_ioc_transfer message = {0};

	/* Round requested length up to the SPI block size */
	txLength = length + CC_PORT_SPI_BLOCK_LENGTH - 1;
	txLength &= ~(CC_PORT_SPI_BLOCK_LENGTH - 1);
	pad_to_block = txLength - length;
	spiFrmSz = CC_PORT_SPI_CMD_SZ + length + pad_to_block;

	if (CCPortMalloc((void **)&tx_frame, spiFrmSz) != CC_PORT_OK)
		return CC_PORT_ERROR;
	if (CCPortMalloc((void **)&rx_frame, spiFrmSz) != CC_PORT_OK) {
		CCPortFree(tx_frame);
		return CC_PORT_ERROR;
	}

	tx_frame[0] = CC_PORT_SPI_READ_CMD;
	memset(tx_frame + CC_PORT_SPI_CMD_SZ, 0,
			spiFrmSz - CC_PORT_SPI_CMD_SZ);

	message.tx_buf        = (uint64_t)tx_frame;
	message.rx_buf        = (uint64_t)rx_frame;
	message.len           = spiFrmSz;
	message.bits_per_word = SPI_BITS_PER_WORD;
	message.speed_hz      = spiLinkDescription_g[tblIndex].speed;

#ifdef HAVE_SPI_NBITS
	if (spiLinkDescription_g[tblIndex].spiMode == CC_PORT_SPI_dualMode) {
		message.tx_nbits = 2;
		message.rx_nbits = 2;
	} else if (spiLinkDescription_g[tblIndex].spiMode == CC_PORT_SPI_quadMode) {
		message.tx_nbits = 4;
		message.rx_nbits = 4;
	}
#endif

	CCPortWaitSemaphore(spiLinkDescription_g[tblIndex].spiProtectSem,
			CC_PORT_SEM_INFINITE_WAIT);
	if (ioctl(spiLinkDescription_g[tblIndex].spiDev,
				SPI_IOC_MESSAGE(1), &message) >= 0)
		response = CC_PORT_OK;
	CCPortSignalSemaphore(spiLinkDescription_g[tblIndex].spiProtectSem);

	if (CCPortFree(tx_frame) != CC_PORT_OK) {
		CCPortFree(rx_frame);
		return CC_PORT_ERROR;
	}

	memcpy(dataRx_p,
			rx_frame + CC_PORT_SPI_CMD_SZ,
			length);
	if (CCPortFree(rx_frame) != CC_PORT_OK)
		return CC_PORT_ERROR;

	return response;
}

/*===================================================================
 *  End of file
 *===================================================================*/
#endif
/*
 * Copyright (c) 2026 Clearcom All Rights Reserved.
 *
 * This software is proprietary and confidential to Clearcom
 * and its licensors.
 */

// Includes *******************************************************************

#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/ioctl.h>
#include <pthread.h>
#include <fcntl.h>
#include <unistd.h> 
#include <dirent.h>
#include <subsys/gpio/vxbGpioLib.h>
#include <subsys/timer/vxbTimerLib.h>
#include <logLib.h>

#include "../h/ccPortApi.h"
#include "../h/ccPortInterface.h"


#include "../h_stock/ccDebug.h"

//#undef TSN_ERR_MSG_ON
#define TSN_ERR_MSG_ON
#ifdef TSN_ERR_MSG_ON
#define TSN_ERR_MSG(fmt,a,b,c,d,e,f) NOWAIT_LOG6(fmt,a,b,c,d,e,f)
#else
#define TSN_ERR_MSG(fmt,a,b,c,d,e,f)
#endif

/* General Defines */
#define CC_PORT_SPI_MAX_TYPE                (15)
#define CC_PORT_SPI_TFER_TYPE_MASK          (0xF)
#define CC_PORT_SEM_INFINITE_WAIT           (-1)
#define POSIX_PATH_MAX                       (256+3)

/* SPI Commands */
#define CC_PORT_SPI_READ_CMD                (0x80)
#define CC_PORT_SPI_WRITE_CMD               (0x40)
#define CC_PORT_SPI_CMD_SZ                  (0x1)

#define TSN_TASK_PRIORITY			120

/* SPI CONFIG */
#define SPI_BITS_PER_WORD 8
#define TSN_INT_GPIO_PIN_NO					36

typedef struct {
  bool initialized;
  bool stopThread;
  TASK_ID iTsnIntTaskId;
  SEM_ID TsnSpiReadSem;
} CC_PORT_spiLinkDescription_t;

static CC_PORT_spiLinkDescription_t g_spiLinkDescription = { 0 };

// Static Function Prototypes *************************************************
static int ReadMessage(int intfHandle);
static void ThreadSpiRecv();
static int SpiRead(int tblIndex, uint16_t length, uint8_t *dataRx_p);

STATUS sysCcTsnRead
    (
    UINT32 uiHwFlag,
    UINT32 uiLength,
    UINT8 *pucBuffer	
    );

STATUS sysCcTsnWrite
    (
    UINT32 uiHwFlag,
    UINT32 uiLength,	
    UINT8 *pucBuffer	
    );

STATUS sysCcTsnXfer
	(
	UINT32 uiTxLen,
	UINT8 * pucTxBuf,
	UINT32 uiRxLen,
	UINT8 * pucRxBuf
	);

unsigned long long g_ullTempIsr = 0;

void vxbTsnIntUsrIsr()
{
	g_ullTempIsr++;
	semGive(g_spiLinkDescription.TsnSpiReadSem);
}

/**
* Initialize the interface
*/
int CCPortSpiInit(void *param_p,
                      CC_PORT_intfType_t *intfType_p,
                      uint8_t *srcMac)
{
	int iRetVal = 0;
	int iRetFlag = OK;
	
	/* creating semaphore */
	g_spiLinkDescription.TsnSpiReadSem = semBCreate (SEM_Q_FIFO, SEM_EMPTY);
	if (g_spiLinkDescription.TsnSpiReadSem == NULL)
	{
		TSN_ERR_MSG("%s (Err) : semMCreate() Failed\n",__func__,0,0,0,0,0);
	    iRetVal = ERROR;
	}
	
	if(vxbGpioIsFree(TSN_INT_GPIO_PIN_NO) == TRUE)
	{
		//TSN_ERR_MSG("%s (Dbg) : GPIO PIN is free\n",__func__,0,0,0,0,0);
		/* Allocate the TSN interrupt GPIO Pin */
		iRetVal = vxbGpioAlloc(TSN_INT_GPIO_PIN_NO);
		if(iRetVal == ERROR)
		{
			TSN_ERR_MSG("%s (Err) : Error in allocation TSN interrupt GPIO pin\n",__func__,0,0,0,0,0);
			iRetFlag = ERROR;
		}
	}
	
	if(iRetFlag != ERROR)
	{	
		/* Set the GPIO direction as input */
		iRetVal = vxbGpioSetDir(TSN_INT_GPIO_PIN_NO, GPIO_DIR_INPUT);
		if(iRetVal == ERROR)
		{
			TSN_ERR_MSG("%s (Err) : Error in setting the GPIO direction\n",__func__,0,0,0,0,0);
			iRetFlag = ERROR;
		}
	}
	
	if(iRetFlag != ERROR)
	{	
		iRetVal = vxbGpioIntConfig(TSN_INT_GPIO_PIN_NO, INTR_TRIGGER_EDGE, INTR_POLARITY_BOTH);
		if(iRetVal == ERROR)
		{
			TSN_ERR_MSG("%s (Err) : Error in configuring the interrupt mode\n",__func__,0,0,0,0,0);
			iRetFlag = ERROR;
		}
	}
	
	if(iRetFlag != ERROR)
	{	
		iRetVal = vxbGpioIntConnect(TSN_INT_GPIO_PIN_NO, vxbTsnIntUsrIsr, NULL);
		if(iRetVal == ERROR)
		{
			TSN_ERR_MSG("%s (Err) : Error in configuring the user ISR\n",__func__,0,0,0,0,0);
			iRetFlag = ERROR;
		}
	}
	
	if(iRetFlag != ERROR)
	{	
		iRetVal = vxbGpioIntEnable(TSN_INT_GPIO_PIN_NO, vxbTsnIntUsrIsr, NULL);
		if(iRetVal == ERROR)
		{
			TSN_ERR_MSG("%s (Err) : Error in enabling the interrupt\n",__func__,0,0,0,0,0);
			iRetFlag = ERROR;
		}
	}
	
	/* Create a thread for host and target communication in command and response basis */
	g_spiLinkDescription.iTsnIntTaskId = taskSpawn("tTsnIntThread", TSN_TASK_PRIORITY, VX_FP_TASK, 0x4000000, (FUNCPTR) ThreadSpiRecv, 0, 0, 0, 0, 0, 0, 0, 0, 0,0);
	if (g_spiLinkDescription.iTsnIntTaskId == TASK_ID_ERROR) 
	{
		printf("\n\t%s (ErrApp) : Error in creating the TSN interrupt task\n",__func__);
		iRetFlag = ERROR;
	}
	else
	{
#ifdef DEBUG
		printf("\tTSN interrupt task initiated\n");
#endif
	}
	
	*intfType_p = CC_PORT_spiInterface;
	
	g_spiLinkDescription.initialized = TRUE;
	g_spiLinkDescription.stopThread = FALSE;
	
	return iRetFlag;
}

/**
* Release the interface
*/
int CCPortSpiRelease(int intfHandle)
{
	int iRetVal = 0;
	int iRetFlag = OK;
	unsigned int uiRetry = 0;
	
	g_spiLinkDescription.stopThread = TRUE;
	
	iRetVal = vxbGpioIntDisable(TSN_INT_GPIO_PIN_NO, vxbTsnIntUsrIsr, NULL);
	if(iRetVal == ERROR)
	{
		TSN_ERR_MSG("%s (Err) : Error in disabling the interrupt\n",__func__,0,0,0,0,0);
		iRetFlag = ERROR;
	}

	if(iRetFlag != ERROR)
	{	
		iRetVal = vxbGpioIntDisconnect(TSN_INT_GPIO_PIN_NO, vxbTsnIntUsrIsr, NULL);
		if(iRetVal == ERROR)
		{
			TSN_ERR_MSG("%s (Err) : Error in disconnecting user ISR\n",__func__,0,0,0,0,0);
			iRetFlag = ERROR;
		}
	}
	
	if(iRetFlag != ERROR)
	{	
		do
		{	
			iRetVal = vxbGpioFree(TSN_INT_GPIO_PIN_NO);
			if(iRetVal == ERROR)
			{
				TSN_ERR_MSG("%s (Err) : Error in freeing the GPIO pin\n",__func__,0,0,0,0,0);
				iRetFlag = ERROR;
			}
			vxbUsDelay(1000);
		}while((vxbGpioIsFree(TSN_INT_GPIO_PIN_NO) == FALSE) || (uiRetry++ < 4));
	}
	
	printf("\n\t Retry count : %d",uiRetry);
	
	/* Delete the Real Time Task */
	if (taskIdVerify(g_spiLinkDescription.iTsnIntTaskId) == OK) 
	{
		taskDeleteForce(g_spiLinkDescription.iTsnIntTaskId);
	}
	
	return iRetFlag;
}

/**
 * Send a message over the appropriate interface
 */
int CCPortSpiSendMessage(int iHandle, int iSize, void *pucData)
{
	UINT8 *txFrame;
	int frameSize;
	int status;

	(void)iHandle;
	if (!g_spiLinkDescription.initialized || g_spiLinkDescription.stopThread)
		return CC_PORT_NOT_INITIALIZED;

	if (pucData == NULL || iSize <= 0 ||
	    iSize > CC_PORT_SPI_HEADER_LENGTH + CC_PORT_SPI_MAX_XFER_LENGTH)
		return CC_PORT_INVALID_PARAM;

	frameSize = CC_PORT_SPI_CMD_SZ + iSize;
	status = CCPortMalloc((void **)&txFrame, frameSize);
	if (status != CC_PORT_OK)
		return status;

	txFrame[0] = CC_PORT_SPI_WRITE_CMD;
	memcpy(txFrame + CC_PORT_SPI_CMD_SZ, pucData, iSize);
	status = sysCcTsnXfer(frameSize, txFrame, 0, NULL);
	CCPortFree(txFrame);

	if (status != OK) {
		printf("TSN write failed (%d bytes, driver status 0x%08x)\n",
		       frameSize, (unsigned int)status);
		return CC_PORT_SEND_ERROR;
	}
	return CC_PORT_OK;
}

int32_t CCPortSpiGetInterfaceInfo(char* interfaceInfo_p, uint16_t bufferSize)
{
#if 0 /* MS */
  interfaceInfo_p[0] = '\0';
  struct dirent* file_p = 0;
  DIR *dirp = opendir(SPIDEV_PATH);
  if(dirp == 0)
    return CC_PORT_ERROR;
    
  while (file_p = readdir(dirp)) != NULL){
    if(strncmp(file_p->d_name, SPIDEV_PREFIX, sizeof(SPIDEV_PREFIX)-1) == 0){
      if(bufferSize > strlen(file_p->d_name) + sizeof(SPIDEV_PATH)){
        strcat(interfaceInfo_p, SPIDEV_PATH);
        strcat(interfaceInfo_p, file_p->d_name);
        strcat(interfaceInfo_p, ",");
        bufferSize -= strlen(file_p->d_name) + sizeof(SPIDEV_PATH);
      }
    }
  }
  (void)closedir(dirp);
#endif
  return (CC_PORT_OK);
}

// End Functions **************************************************************

// Static Functions ***********************************************************

/* Handle SPI message received from the host interface */
static int ReadMessage(int intfHandle)
{
	int iRetVal = 0;
	int iRetFlag = OK;
	UINT8 ucTransferType = 0;
	INT16 sTxLength = 0;
	INT16 sPadToBlock = 0;
	UINT32 uiHeader = 0;
	INT16 sRxLength = 0;
	UINT8 * pucRxFrame = NULL;
	
	uiHeader = 0x0;
	//iRetVal = sysCcTsnRead(sizeof(uiHeader), (void *)&uiHeader);
	iRetVal = SpiRead(intfHandle, sizeof(uiHeader), (void *)&uiHeader);
	if (iRetVal != OK) 
	{
		TSN_ERR_MSG("%s (Err) : Error in reading data from TSN switch\n",__func__,0,0,0,0,0);
		iRetFlag = ERROR;
	}
	
	if(iRetFlag != ERROR)
	{
		/* The switch sends the length/type word and its inverse little-endian. */
		uiHeader = _SWAP32(uiHeader);
		sRxLength = (uint16_t)(uiHeader & CC_PORT_SPI_LENGTH_MASK);
		//printf("\n\tReadMessage, Header:0x%X", uiHeader);
		/* Check whether the received length is valid */
		if (sRxLength == 0 || sRxLength > CC_PORT_SPI_MAX_XFER_LENGTH ||
		    (uint32_t)sRxLength != ((~uiHeader >> CC_PORT_SPI_INVERTED_LENGTH_SHIFT) & CC_PORT_SPI_LENGTH_MASK))
		{
			TSN_ERR_MSG("%s (Err) : Error in received header length\n",__func__,0,0,0,0,0);
			iRetFlag = ERROR;
		}
	}
	
	if(iRetFlag != ERROR)
	{
		/* Get the transfer type from the header (4 bits) */
		ucTransferType = (uiHeader >> CC_PORT_SPI_TYPE_SHIFT) & CC_PORT_SPI_TFER_TYPE_MASK;

		/* Check whether the transfer type is valid */
		if (ucTransferType != ((~uiHeader >> CC_PORT_SPI_INVERTED_TYPE_SHIFT) & CC_PORT_SPI_TFER_TYPE_MASK)) 
		{
			TSN_ERR_MSG("%s (Err) : Error in received transfer type\n",__func__,0,0,0,0,0);
			iRetFlag = ERROR;
		}
	}

	if(iRetFlag != ERROR)
	{
		sTxLength = sRxLength + CC_PORT_SPI_BLOCK_LENGTH - 1;
		sTxLength &= ~(CC_PORT_SPI_BLOCK_LENGTH - 1);
		sPadToBlock = sTxLength - sRxLength;
		
		iRetVal = CCPortMalloc((void **)&pucRxFrame, sRxLength + sPadToBlock);
		if (iRetVal != CC_PORT_OK) 
		{
			TSN_ERR_MSG("%s (Err) : Error in allocating the buffer\n",__func__,0,0,0,0,0);
			iRetFlag = ERROR;
		}
	}
	
	if(iRetFlag != ERROR)
	{
		//iRetVal = sysCcTsnRead(sRxLength + sPadToBlock), (void *)pucRxFrame);
		iRetVal = SpiRead(intfHandle, (sRxLength + sPadToBlock), (void *)pucRxFrame);
		if (iRetVal != OK) 
		{
			TSN_ERR_MSG("%s (Err) : Error in reading data from TSN switch\n",__func__,0,0,0,0,0);
			(void)CCPortFree(pucRxFrame);
			iRetFlag = ERROR;
		}
	}

	if(iRetFlag != ERROR)
	{
		/* buffer is returned by callback */
		iRetVal = CCReceiveMessage(0, CC_PORT_spiInterface, sRxLength, (void*)pucRxFrame, (-1), (0), NULL);
		if(iRetVal != OK)
		{
			TSN_ERR_MSG("%s (Err) : Error in CCReceiveMessage\n",__func__,0,0,0,0,0);
			iRetFlag = ERROR;
		}
		CCPortFree(pucRxFrame);
	}

  return iRetFlag;
}

#if 1
/*-------------------------------------------------------------
 *  SpiRead – round-up to block boundary, issue a full-duplex
 *  transfer and copy the payload to the caller.
 *----------------------------------------------------------*/
static int SpiRead(int tblIndex, uint16_t length, uint8_t *dataRx_p)
{
	int                     response = CC_PORT_OK;
	int16_t                 txLength;
	int16_t                 pad_to_block;
	uint8_t                *tx_frame = NULL;
	uint8_t                *rx_frame = NULL;
	int                     spiFrmSz;
	//struct spi_ioc_transfer message = {0};

	/* Round requested length up to the SPI block size */
	txLength = length + CC_PORT_SPI_BLOCK_LENGTH - 1;
	txLength &= ~(CC_PORT_SPI_BLOCK_LENGTH - 1);
	pad_to_block = (int16_t)(txLength - length);
	//spiFrmSz = CC_PORT_SPI_CMD_SZ + length + pad_to_block;
	spiFrmSz = length + pad_to_block;
	// spiFrmSz = length;
	//spiFrmSz = 4;

	//printf("func: %s, Line: %d\n", __func__, __LINE__);

	if (CCPortMalloc((void **)&tx_frame, spiFrmSz) != CC_PORT_OK)
		return CC_PORT_ERROR;
	if (CCPortMalloc((void **)&rx_frame, spiFrmSz) != CC_PORT_OK) {
		CCPortFree(tx_frame);
		return CC_PORT_ERROR;
	}

	tx_frame[0] = CC_PORT_SPI_READ_CMD;
	memset(tx_frame + CC_PORT_SPI_CMD_SZ, 0,
			spiFrmSz - CC_PORT_SPI_CMD_SZ);

#ifdef HAVE_SPI_NBITS
	if (spiLinkDescription_g[tblIndex].spiMode == CC_PORT_SPI_dualMode) {
		message.tx_nbits = 2;
		message.rx_nbits = 2;
	} else if (spiLinkDescription_g[tblIndex].spiMode == CC_PORT_SPI_quadMode) {
		message.tx_nbits = 4;
		message.rx_nbits = 4;
	}
#endif

	/* DP implementation */
	//struct spi_ioc_transfer dpmessage[2] = {0};

	//dpmessage[0].tx_buf = (uint64_t)tx_frame;
	//dpmessage[0].rx_buf = NULL;
	//dpmessage[0].len = 1;
	//dpmessage[0].bits_per_word = SPI_BITS_PER_WORD;
	//dpmessage[0].speed_hz      = spiLinkDescription_g[tblIndex].speed;
	//dpmessage[0].delay_usecs = 100;
	//dpmessage[0].cs_change = 0;

	//dpmessage[1].tx_buf = (uint64_t)0;
	//dpmessage[1].rx_buf = (uint64_t)rx_frame;
	//dpmessage[1].len = spiFrmSz;
	//dpmessage[1].bits_per_word = SPI_BITS_PER_WORD;
	//dpmessage[1].speed_hz      = spiLinkDescription_g[tblIndex].speed;
	//dpmessage[1].delay_usecs = 100;
	//dpmessage[1].cs_change = 1;

	//CCPortWaitSemaphore(spiLinkDescription_g[tblIndex].spiProtectSem,
	//		CC_PORT_SEM_INFINITE_WAIT);
#if 0
		if(sysCcTsnWrite(0, 1, tx_frame) == OK)
		{
			if(sysCcTsnRead(1, spiFrmSz, rx_frame) != OK)
			{
				response = CC_PORT_ERROR;
			}
		}
#endif
		//printf("\n\tSpiRead : TxLen : 0x%X, RxLen : 0x%X", 1, spiFrmSz);
		if(sysCcTsnXfer( 1, tx_frame, spiFrmSz, rx_frame) == OK)
		{
			response = CC_PORT_OK;
		}
		else
		{
			response = CC_PORT_ERROR;
		}
#if 0
		if (ioctl(spiLinkDescription_g[tblIndex].spiDev,
					SPI_IOC_MESSAGE(2), dpmessage) >= 0)
		{
			response = CC_PORT_OK;
		}
		else
		{
			response = CC_PORT_ERROR;
		}
#endif
	//printf("func: %s, Line: %d\n", __func__, __LINE__);
	//printf("spiFrmSz: %d\n",spiFrmSz);
	//printf("response: %d\n", response);

	//CCPortSignalSemaphore(spiLinkDescription_g[tblIndex].spiProtectSem);

#if 0
	for(int i = 0; i < spiFrmSz; i++)
	{
		printf("Read Cmd Data[%d]: %hhx, Rx Data[%d]: %hhx\n",(uint8_t)rx_frame[i]);
		if(((i + 1) % 16) == 0)
			printf("\n")
	}
#endif



	if (CCPortFree(tx_frame) != CC_PORT_OK) {
		CCPortFree(rx_frame);

		//	printf("func: %s, Line: %d\n", __func__, __LINE__);
		return CC_PORT_ERROR;
	}

#if 0
	memcpy(dataRx_p,
			rx_frame + CC_PORT_SPI_CMD_SZ,
			length);
#else
	memcpy(dataRx_p,
			rx_frame,
			length);
#endif

	//printf("func: %s, Line: %d\n", __func__, __LINE__);
	if (CCPortFree(rx_frame) != CC_PORT_OK)
		return CC_PORT_ERROR;

	return response;
}
#endif

/*
 * Thread waiting for the interrupt and to handle the received message
 */
static void ThreadSpiRecv()
{
	STATUS iGpioState = 0;
	while (!g_spiLinkDescription.stopThread)
	{
		if(semTake(g_spiLinkDescription.TsnSpiReadSem, WAIT_FOREVER) != OK)
		{	
			TSN_ERR_MSG("%s (Err) : SemTake() Failed\n",__func__,0,0,0,0,0);
			break;
		}

		iGpioState = vxbGpioGetValue(TSN_INT_GPIO_PIN_NO);
		if(iGpioState == GPIO_VALUE_HIGH)
		{
			ReadMessage(1);
		}
	}
}

