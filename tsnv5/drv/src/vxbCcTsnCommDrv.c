/* vxbCcTsnCommDrv.c - VxBus TSN communication interfacing driver */

/*
DESCRIPTION
This file provides the  TSN driver.

*/

/*
 * modification history
 * --------------------
 * 01a,22Mar19,Moorthi  initial version.
 * 02a,08May25,Jeya Surya, changed Dynamic memory allocation to static, minor changes applied(naming and variable data type)
*/

/* includes */
#include <stdio.h>
#include <vxWorks.h>
#include <vsbConfig.h>
#include <semLib.h>
#include <stdlib.h>
#include <string.h>
#include <logLib.h>
#include <vxFdtLib.h>
#include <hwif/vxBus.h>
#include <hwif/vxbus/vxbLib.h>
#include <hwif/buslib/vxbI2cLib.h>
#include <hwif/buslib/vxbFdtI2cLib.h>
#include <hwif/buslib/vxbSpiLib.h>

#include "../h/vxbCcTsnCommLib.h"
#include "../h_stock/vxbCcTsnCommDrv.h"
#include "../h_stock/vxbCcTsnCommError.h"

/* defines */
IMPORT FUNCPTR _func_logMsg;

#undef DRV_TSN_DBG_MSG_ON
//#define DRV_TSN_DBG_MSG_ON
#ifdef  DRV_TSN_DBG_MSG_ON

#define DRV_TSN_DBG_MSG(X0, X1, X2, X3, X4, X5, X6)           \
{                                   \
    if (_func_logMsg != NULL)                       \
        _func_logMsg (X0, (long)X1, (int)X2, (int)X3,    \
         (int)X4, (int)X5, (int)X6);            \
}
#else
#define DRV_TSN_DBG_MSG(X0, X1, X2, X3, X4, X5, X6)
#endif /* DRV_TSN_DBG_MSG_ON */

#undef DRV_TSN_ERR_MSG_ON
//#define DRV_TSN_ERR_MSG_ON
#ifdef  DRV_TSN_ERR_MSG_ON

#define DRV_TSN_ERR_MSG(X0, X1, X2, X3, X4, X5, X6)           \
{                                   \
    if (_func_logMsg != NULL)                       \
        _func_logMsg (X0, (long)X1, (int)X2, (int)X3,    \
         (int)X4, (int)X5, (int)X6);            \
}
#else
#define DRV_TSN_ERR_MSG(X0, X1, X2, X3, X4, X5, X6)
#endif /* DRV_TSN_ERR_MSG */

/* Driver Control Structure */
typedef struct vxbDpTsnCtlr
{
    SEM_ID dpTsnSem;
	UINT32 uiChipSize;
	UINT32 uiAddressBitsWidth;
	SPI_HARDWARE HardWareInfo;
	VXB_TSN_FUNC SDpTsnFunc;
} DP_TSN_DRV_CNTRL;


/* locals */

/* VxBus methods */
LOCAL STATUS vxbDpTsnProbe (VXB_DEV_ID pDev);
LOCAL STATUS vxbDpTsnAttach (VXB_DEV_ID pDev);
LOCAL STATUS vxbDpTsnShutdown (VXB_DEV_ID pDev);
LOCAL STATUS vxbDpTsnDetach (VXB_DEV_ID pDev);

/* Method Declaration */
LOCAL VXB_DRV_METHOD vxbDpTsnMethods[5] =
{
	/* DEVICE API */
	{ VXB_DEVMETHOD_CALL(vxbDevProbe), vxbDpTsnProbe },
	{ VXB_DEVMETHOD_CALL(vxbDevAttach), vxbDpTsnAttach },
	{ VXB_DEVMETHOD_CALL(vxbDevShutdown), vxbDpTsnShutdown },
	{ VXB_DEVMETHOD_CALL(vxbDevDetach), vxbDpTsnDetach },
	{ 0, NULL }
};

/* forward declarations */
LOCAL STATUS vxbDpTsnShow(VXB_DEV_ID pDev);
LOCAL STATUS vxbDpTsnWrite(VXB_DEV_ID pDev, UINT32 uiHwFlag, UINT32 uiLength, UINT8 * pucBuff);
LOCAL STATUS vxbDpTsnRead(VXB_DEV_ID pDev, UINT32 uiHwFlag, UINT32 uiLength, UINT8 * pucBuff);
LOCAL STATUS vxbDpTsnXfer( VXB_DEV_ID pDev,    UINT32 uiTxLen,	UINT8 * pucTxBuff, UINT32 uiRxLen, UINT8 * pucRxBuff);

/* externs */
IMPORT void vxbUsDelay (INT32 delayTime);

/* Driver controll structure */
DP_TSN_DRV_CNTRL g_SDpTsnDrvCtrl;

LOCAL const VXB_FDT_DEV_MATCH_ENTRY DpTsnMatch[2] = //
{
    {
    	"tsn-drv",   /* compatible */
		(void *)NULL,
    },
    {} 			/* Empty terminated list */
};

/* Driver Registration Structure */
VXB_DRV vxbTsnDrv = 
{
	{NULL} ,              /* pNext */
	DP_TSN_DRV_NAME,	/* drvName */
	"TSN Driver",			/* description */
    VXB_BUSID_FDT,          /* Class (Bus ID) = FDT */
	0,						/* Flags */
	0,						/* Reference Count */
    vxbDpTsnMethods    /* pMethods */
}; 
VXB_DRV_DEF(vxbTsnDrv);	/* Registration Macro */
/*****************************************************************************
* vxbDpTsnProbe 
*
* This function will match driver with FDT device node. If return ERROR,
* there is no match in FDT.
*
* RETURNS: OK if success, else ERROR 
*
* ERRNO: N/A
*/
LOCAL STATUS vxbDpTsnProbe
    (
    VXB_DEV_ID pDev
    )
{
	STATUS iRetVal = OK;
	VXB_BUSTYPE_ID class;

	/** Get the Device Class */
	class = vxbDevClassGet (pDev);
	
	/* Check whether the class is PCI */
	if (VXB_BUSID_MATCH(class, VXB_BUSID_FDT))
	{	
		/* Match with the FDT device */
		if (vxbFdtDevMatch (pDev, DpTsnMatch, NULL) != OK)
		{
			iRetVal = ERROR;
		}
		else
		{
			iRetVal = OK;
		}
	}
	else
	{
		DRV_TSN_ERR_MSG("%s (Err) : It is not a FDT device",__func__,0,0,0,0,0);
		iRetVal = ERROR;
	}
	
	return iRetVal;
 }

/*****************************************************************************
*
* vxbDpTsnAttach
*
* performs driver initialization. Allocates resource for driver.
*
* RETURNS: OK if success, else ERROR 
*/
LOCAL STATUS vxbDpTsnAttach
	(
	VXB_DEV_ID pDev
	)
{
	STATUS iRetVal = OK;
	memset((void *)&g_SDpTsnDrvCtrl, 0, sizeof(DP_TSN_DRV_CNTRL));

	/* creating semephore */
    g_SDpTsnDrvCtrl.dpTsnSem = semMCreate (SEM_Q_PRIORITY | SEM_DELETE_SAFE | SEM_INVERSION_SAFE);
    if (g_SDpTsnDrvCtrl.dpTsnSem == NULL)
    {
        DRV_TSN_ERR_MSG("%s (Err) : semMCreate() Failed\n",__func__,0,0,0,0,0);
        iRetVal = ERROR;
    }
	else
	{
		g_SDpTsnDrvCtrl.HardWareInfo.chipSelect = 2;
		g_SDpTsnDrvCtrl.HardWareInfo.devFreq = 16000000;
		g_SDpTsnDrvCtrl.HardWareInfo.mode = SPI_MODE_0;
		g_SDpTsnDrvCtrl.HardWareInfo.bitWidth = 8;
		g_SDpTsnDrvCtrl.HardWareInfo.chipNum = 3;
		g_SDpTsnDrvCtrl.HardWareInfo.dataLines = 1;

		g_SDpTsnDrvCtrl.SDpTsnFunc.tsnXfer = vxbDpTsnXfer;
		g_SDpTsnDrvCtrl.SDpTsnFunc.tsnRead = &vxbDpTsnRead;		
		g_SDpTsnDrvCtrl.SDpTsnFunc.tsnWrite = &vxbDpTsnWrite;
		g_SDpTsnDrvCtrl.SDpTsnFunc.tsnShow = &vxbDpTsnShow;

		/* Register the Library with the Device and Driver function */
		sysCcTsnRegister (pDev, &(g_SDpTsnDrvCtrl.SDpTsnFunc));

		/* Set the Driver control structure */
		vxbDevSoftcSet(pDev, &g_SDpTsnDrvCtrl);
	}
	
	return iRetVal;
}

/*****************************************************************************
* vxbDpTsnDetach
*
* This function releases the allocated resources.
*
* RETURNS: OK if success, else ERROR 
*
* ERRNO: N/A
*/
LOCAL STATUS vxbDpTsnDetach (VXB_DEV_ID pDev)
{
	STATUS iRetVal = OK;
	DP_TSN_DRV_CNTRL *pDrvCtrl = NULL;

	/* Get handle for driver context structure */
	pDrvCtrl = vxbDevSoftcGet(pDev);
	if (pDrvCtrl == NULL)
    {
    	DRV_TSN_ERR_MSG("%s (Err) : Invalid driver structure\n",__func__,0,0,0,0,0);
        iRetVal = ERROR;
    }
	else
	{
		if (pDrvCtrl->dpTsnSem != NULL)
		{
			(void)semDelete (pDrvCtrl->dpTsnSem);
		}

		memset((void *)&(pDrvCtrl->SDpTsnFunc), 0, sizeof(VXB_TSN_FUNC));

		/* Remove the Saved Context structure */
		vxbDevSoftcSet(pDev, NULL);
	}

	return iRetVal;
}

/*****************************************************************************
*
* vxbDpTsnShutdown
*
* Turn off the hardware if required else do nothing return OK
*
* RETURNS: OK if success, else ERROR 
*
* ERRNO: N/A
*/
LOCAL STATUS vxbDpTsnShutdown (VXB_DEV_ID pDev)
{
	STATUS iRetVal = OK;
	
	/* check if the pDev pointer is valid */
	if(pDev == NULL)
	{
		DRV_TSN_ERR_MSG("%s (Err) : Invalid Instance (pDev)\n",__func__,0,0,0,0,0);
		iRetVal = DP_E_DRV_INV_PDEV_INSTANCE;
	}
	else
	{
		iRetVal = OK;
	}
	
	return iRetVal;
}

/*******************************************************************************
* vxbDpTsnWrite 
*
* This function writes the specified data to MRAM device. Once the write size
* <uiLength> beyond the page size, the internel pointer will be "roll over" to
* the page start. So computed the number of data ready to write for one write
* cycle is needed. 
*
* RETURNS: OK if success, else ERROR.
*
* ERRNO : N/A
*/
LOCAL STATUS vxbDpTsnWrite
    (
    VXB_DEV_ID pDev,
	UINT32 uiHwFlag,
	UINT32	uiLength,
    UINT8 * pucBuff
    )
{
	
    STATUS iRetVal = OK;
    SPI_TRANSFER transInfo;
	DP_TSN_DRV_CNTRL *pDrvCtrl = NULL;
	
	//printf("%s (Err) : vxbDpTsnWrite called \n",__func__);
	if(pDev == NULL)
	{
		DRV_TSN_ERR_MSG("%s (Err) : Invalid instance (pDev)\n",__func__,0,0,0,0,0);
		iRetVal = DP_E_DRV_INV_PDEV_INSTANCE;
	}
	else
	{	
		pDrvCtrl = vxbDevSoftcGet(pDev);
		if(pDrvCtrl == NULL)
		{
			DRV_TSN_ERR_MSG("%s (Err) : Invalid driver instance (pDev)\n",__func__,0,0,0,0,0);
			iRetVal = DP_E_DRV_DEV_DETAIL_NOT_FOUND;
		}
	}
	
	if(iRetVal == OK)
	{
		memset(&transInfo, 0, sizeof(SPI_TRANSFER));
		//printf("%s (Err) : vxbDpTsnWrite len : 0x%X \n",__func__, uiLength);
		//printf("%s (Err) : before semtake1\n",__func__);

		/* Mutex semaphore */
		if(semTake(pDrvCtrl->dpTsnSem, WAIT_FOREVER) != OK)
		{
			DRV_TSN_ERR_MSG("%s (Err) : SemTake() Failed\n",__func__,0,0,0,0,0);
			iRetVal = DP_E_DRV_SEMTAKE_FAIL;
		}
		else
		{
			//printf("%s (Err) : after semtake \n",__func__);
			//fflush(stdout);
			
			transInfo.txBuf = pucBuff;
			transInfo.txLen = uiLength;
			transInfo.usDelay = 0;
#if 0
				if((uiHwFlag & 0x1) == 1)
				{
					pDrvCtrl->HardWareInfo.mode &= (~SPI_CS_HOLD);
				}
				else
				{
					pDrvCtrl->HardWareInfo.mode |= SPI_CS_HOLD;
				}
#endif		
			iRetVal = vxbSpiDevXfer(pDev, &pDrvCtrl->HardWareInfo, &transInfo);
			if (iRetVal != OK)
			{
				DRV_TSN_ERR_MSG("%s (Err) : vxbSpiDevXfer() Failed\n",__func__,0,0,0,0,0);
					iRetVal = DP_E_DRV_TSN_SPI_DEVXFER_FAIL;
			}
				
			//printf("%s (Err) : after transfer \n",__func__);
			//fflush(stdout);

			if(semGive(pDrvCtrl->dpTsnSem) != OK)
			{
				DRV_TSN_ERR_MSG("%s (Err) : semGive() Failed\n",__func__,0,0,0,0,0);
				iRetVal = DP_E_DRV_SEMGIVE_FAIL;
			}
				
			//printf("%s (Err) : Exit success \n",__func__);
		}
	}
    return iRetVal;
}

/*******************************************************************************
* vxbDpTsnRead 
*
* This function reads the specified size from the MRAM. If the size more
* than the real MRAM size, the MRAM will "roll over", so the function will
* calculate the real can be read size to lower read function.
*
* RETURNS: OK if success, else ERROR.
*
* ERRNO : N/A
*/
LOCAL STATUS vxbDpTsnRead
    (
    VXB_DEV_ID pDev,
	UINT32 uiHwFlag,
    UINT32 uiLength,
	UINT8 * pucBuff
    )
{
	STATUS iRetVal = OK;
    SPI_TRANSFER transInfo;
	DP_TSN_DRV_CNTRL *pDrvCtrl = NULL;

	//printf("%s (Err) : vxbDpTsnRead called \n",__func__);
	
	if(pDev == NULL)
	{
		DRV_TSN_ERR_MSG("%s(Err) : Invalid Instance (pDev)\n",__func__,0,0,0,0,0);
		iRetVal = DP_E_DRV_INV_PDEV_INSTANCE;
	}
	else
	{
		pDrvCtrl = vxbDevSoftcGet (pDev);
		if(pDrvCtrl == NULL)
		{
			DRV_TSN_ERR_MSG("%s(Err) : Invalid driver instance (pDev)\n",__func__,0,0,0,0,0);
			iRetVal = DP_E_DRV_DEV_DETAIL_NOT_FOUND;
		}
	}

	if(iRetVal == OK)
	{
		//printf("%s (Err) : vxbDpTsnRead len : 0x%X \n",__func__, uiLength);
		/* initialize the transfer structure */
		memset(&transInfo, 0, sizeof(SPI_TRANSFER));
#if 1		
		/* Mutex semaphore */
		if(semTake(pDrvCtrl->dpTsnSem, WAIT_FOREVER) != OK)
		{
			DRV_TSN_ERR_MSG("%s (Err) : SemTake() Failed\n",__func__,0,0,0,0,0);
			iRetVal = DP_E_DRV_SEMTAKE_FAIL;
		}
		else
#endif
		{
			transInfo.txBuf = NULL;
			transInfo.txLen = 0;
			transInfo.rxBuf = pucBuff;
			transInfo.rxLen = uiLength;
			transInfo.usDelay = 0U;
#if 0
			if((uiHwFlag & 0x1) == 1)
			{
				pDrvCtrl->HardWareInfo.mode &= (~SPI_CS_HOLD);
			}
			else
			{
				pDrvCtrl->HardWareInfo.mode |= SPI_CS_HOLD;
			}
#endif
			iRetVal = vxbSpiDevXfer(pDev, &pDrvCtrl->HardWareInfo, &transInfo);
			if(iRetVal != OK)
			{
				DRV_TSN_ERR_MSG("%s (Err) : vxbSpiDevXfer() Failed\n",__func__,0,0,0,0,0);
				iRetVal = DP_E_DRV_TSN_SPI_DEVXFER_FAIL;
			}
#if 1
			/* Release semaphore */
			if(semGive(pDrvCtrl->dpTsnSem) != OK)
			{
				DRV_TSN_ERR_MSG("%s (Err) : semGive() Failed\n",__func__,0,0,0,0,0);
				iRetVal = DP_E_DRV_SEMGIVE_FAIL;
			}
#endif
			//printf("%s (Err) : after semtake \n",__func__);
			fflush(stdout);
		}
	}

    return iRetVal;
}

LOCAL STATUS vxbDpTsnXfer
    (
    VXB_DEV_ID pDev,
    UINT32 uiTxLen,
	UINT8 * pucTxBuff,
	UINT32 uiRxLen,
	UINT8 * pucRxBuff
    )
{
	STATUS iRetVal = OK;
    SPI_TRANSFER transInfo;
	DP_TSN_DRV_CNTRL *pDrvCtrl = NULL;
	
	if(pDev == NULL)
	{
		DRV_TSN_ERR_MSG("%s(Err) : Invalid Instance (pDev)\n",__func__,0,0,0,0,0);
		iRetVal = DP_E_DRV_INV_PDEV_INSTANCE;
	}
	else
	{
		pDrvCtrl = vxbDevSoftcGet (pDev);
		if(pDrvCtrl == NULL)
		{
			DRV_TSN_ERR_MSG("%s(Err) : Invalid driver instance (pDev)\n",__func__,0,0,0,0,0);
			iRetVal = DP_E_DRV_DEV_DETAIL_NOT_FOUND;
		}
	}

	if(iRetVal == OK)
	{
		//printf("%s : len : tx-0x%X, Rx-0x%X\n",__func__, uiTxLen, uiRxLen);
		/* initialize the transfer structure */
		memset(&transInfo, 0, sizeof(SPI_TRANSFER));
		
		/* Mutex semaphore */
		if(semTake(pDrvCtrl->dpTsnSem, WAIT_FOREVER) != OK)
		{
			DRV_TSN_ERR_MSG("%s (Err) : SemTake() Failed\n",__func__,0,0,0,0,0);
			iRetVal = DP_E_DRV_SEMTAKE_FAIL;
		}
		else
		{
			transInfo.txBuf = pucTxBuff;
			transInfo.txLen = uiTxLen;
			transInfo.rxBuf = pucRxBuff;
			transInfo.rxLen = uiRxLen;
			transInfo.usDelay = 0U;
#if 0
			if((uiHwFlag & 0x1) == 1)
			{
				pDrvCtrl->HardWareInfo.mode &= (~SPI_CS_HOLD);
			}
			else
			{
				pDrvCtrl->HardWareInfo.mode |= SPI_CS_HOLD;
			}
#endif
			iRetVal = vxbSpiDevXfer(pDev, &pDrvCtrl->HardWareInfo, &transInfo);
			if(iRetVal != OK)
			{
				DRV_TSN_ERR_MSG("%s (Err) : vxbSpiDevXfer() Failed\n",__func__,0,0,0,0,0);
				iRetVal = DP_E_DRV_TSN_SPI_DEVXFER_FAIL;
			}

			/* Release semaphore */
			if(semGive(pDrvCtrl->dpTsnSem) != OK)
			{
				DRV_TSN_ERR_MSG("%s (Err) : semGive() Failed\n",__func__,0,0,0,0,0);
				iRetVal = DP_E_DRV_SEMGIVE_FAIL;
			}

			//printf("%s (Err) : Exit success \n",__func__);
			fflush(stdout);
		}
	}

    return iRetVal;
}

/*******************************************************************************
* vxbDpTsnShow 
*
* This routine show the mram info by vxBusShow.
*
* RETURNS: OK if success, else ERROR.
*
* ERRNO : N/A
*/
LOCAL STATUS vxbDpTsnShow
    (
    VXB_DEV_ID pDev
    )
{
	STATUS iRetVal = OK;
	DP_TSN_DRV_CNTRL *pDrvCtrl = NULL; 
	INT8 * pcDevName = NULL;
	UINT32 uiDevUnitNum = 0; 
	UINT64 ulDevSerialNum = 0;
	VXB_DEV_ID pParent = NULL;
	
	if(pDev == NULL)
	{
		DRV_TSN_ERR_MSG("%s (Err) : Invalid Instance (pDev)\n",__func__,0,0,0,0,0);
		iRetVal = DP_E_DRV_INV_PDEV_INSTANCE;
	}
	else
	{
		pParent = vxbDevParent (pDev);
		if(pParent != NULL)
		{
			pcDevName = (INT8*)vxbDevNameGet(pParent);
			uiDevUnitNum = vxbDevUnitGet(pParent);
			ulDevSerialNum = vxbDevSerialGet(pParent);
			printf("Parent Controller Information\n");
			printf("======================\n");
			if(pcDevName != NULL)
			{
				printf("Name = %s\n", pcDevName);
			}
			else
			{
				printf("Name = \n");
			}
			printf("Unit Number = 0x%X\n", uiDevUnitNum);
			printf("Serial Number = 0x%LX\n", ulDevSerialNum);
		}
		
		pcDevName = (INT8*)vxbDevNameGet(pDev);
		uiDevUnitNum = vxbDevUnitGet(pDev);
		ulDevSerialNum = vxbDevSerialGet(pDev);
		
		printf("SPI Device Information\n");
		printf("======================\n");
		if(pcDevName != NULL)
		{
			printf("Name = %s\n", pcDevName);
		}
		else
		{
			printf("Name = \n");
		}
		printf("Unit Number = 0x%X\n", uiDevUnitNum);
		printf("Serial Number = 0x%LX\n", ulDevSerialNum);
		pDrvCtrl = vxbDevSoftcGet (pDev);
		if(pDrvCtrl != NULL)
		{
			printf("Chip Select = %d\n", pDrvCtrl->HardWareInfo.chipSelect);
			printf("Device Frequency = %d\n", pDrvCtrl->HardWareInfo.devFreq);
		}
	}
	
    return iRetVal;
}
