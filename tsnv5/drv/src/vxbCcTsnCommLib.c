/* vxbCcTsnCommLib.c - VxBus TSN communication interfacing library */

/*
DESCRIPTION
Library source for the TSN.

*/
/* includes */

#include <vxWorks.h>
#include <hwif/vxBus.h>
#include <vsbConfig.h>
#include <stdlib.h>

#include <string.h>
#include <dosFsLib.h>
#include <logLib.h>

#include "../h/vxbCcTsnCommLib.h"
#include "../h_stock/vxbCcTsnCommDrv.h"
#include "../h_stock/vxbCcTsnCommError.h"

#undef LIB_TSN_ERR_MSG_ON
//#define LIB_TSN_ERR_MSG_ON
#ifdef LIB_TSN_ERR_MSG_ON

#define LIB_TSN_ERR_MSG(X0, X1, X2, X3, X4, X5, X6)         \
  do { \
      if (_func_logMsg != NULL) \
          { \
          _func_logMsg (X0, (long)X1, (int)X2, (int)X3, (int)X4, (int)X5, (int)X6); \
          } \
    } while (0)

#else
#define LIB_TSN_ERR_MSG(fmt,a,b,c,d,e,f)
#endif  /* LIB_TSN_ERR_MSG_ON */


LOCAL struct vxbCcTsnHandle tsnHandle;

/*****************************************************************************
*
* sysDpTsnRegister
*
* This function register MRAM set/get set/get routine to global structure.
*
* RETURNS: N/A
*/

void sysCcTsnRegister
    (
    VXB_DEV_ID pDev,
	VXB_TSN_FUNC * pCcTsnFunc
    )
{
	tsnHandle.pInst = pDev;
	tsnHandle.pCcTsnFunc = pCcTsnFunc;
}

/*******************************************************************************
* sysCcTsnXfer
*
* This routine copies a specified string into non-volatile RAM.
*
* RETURNS: OK, or ERROR if access is outside the non-volatile RAM range.
*
*/
STATUS sysCcTsnXfer
    (
    UINT32 uiTxLen,		
    UINT8 *pucTxBuf,
    UINT32 uiRxLen,		
	UINT8 *pucRxBuf		
    )
{
	STATUS iRetVal = OK;

	if(tsnHandle.pInst == NULL) 
	{
		LIB_TSN_ERR_MSG("%s (Err) : Device instance is NULL, driver not attached\n",__func__,0,0,0,0,0);
		iRetVal = DP_E_LIB_INV_DEV_INST;
	}
	else if ((tsnHandle.pCcTsnFunc == NULL) || (tsnHandle.pCcTsnFunc->tsnXfer == NULL))
	{
		LIB_TSN_ERR_MSG("%s (Err) : Invalid Function Handle\n",__func__,0,0,0,0,0);
		iRetVal = DP_E_LIB_INV_FUNC_HANDLE;		
	}
	else
	{
		iRetVal = tsnHandle.pCcTsnFunc->tsnXfer(tsnHandle.pInst, uiTxLen, pucTxBuf, uiRxLen, pucRxBuf);
		if(iRetVal != OK)
		{
			LIB_TSN_ERR_MSG("%s (Err) : tsnXfer() Failed\n",__func__,0,0,0,0,0);
		}
	} 

	return iRetVal;
}


/******************************************************************************
* sysCcTsnRead
*
* This routine copies the contents of non-volatile memory into a specified
* string.  The string is terminated with an EOS.
*
* RETURNS: OK, or ERROR if access is outside the non-volatile RAM range.
*
*/
STATUS sysCcTsnRead
    (
    UINT32 uiHwFlag,
    UINT32 uiLength,	/* maximum number of bytes to copy   */
    UINT8 *pucBuffer	/* Data Buffer     */
    )
{
	INT32 iRetVal = CC_TSN_LIB_VAR_INIT; 

	if(tsnHandle.pInst == NULL)
	{
		LIB_TSN_ERR_MSG("%s (Err) : Device instance is NULL, driver not attached\n",__func__,0,0,0,0,0);
		iRetVal = DP_E_LIB_INV_DEV_INST;
	}
	else if( (tsnHandle.pCcTsnFunc == NULL) || (tsnHandle.pCcTsnFunc->tsnRead == NULL))
	{
		LIB_TSN_ERR_MSG("%s (Err) : Invalid Function Handle\n",__func__,0,0,0,0,0);
		iRetVal = DP_E_LIB_INV_FUNC_HANDLE;
	}
	else
	{
		iRetVal = tsnHandle.pCcTsnFunc->tsnRead(tsnHandle.pInst, uiHwFlag, uiLength, pucBuffer);
		if(iRetVal != OK)
		{
			LIB_TSN_ERR_MSG("%s (Err) : mramMemRead() Failed\n",__func__,0,0,0,0,0);
		}
	}
	
	return iRetVal;
}

/*******************************************************************************
* sysCcTsnWrite
*
* This routine copies a specified string into non-volatile RAM.
*
* RETURNS: OK, or ERROR if access is outside the non-volatile RAM range.
*
*/
STATUS sysCcTsnWrite
    (
    UINT32 uiHwFlag,
    UINT32 uiLength,		
	UINT8 *pucBuffer		
    )
{
	STATUS iRetVal = OK;

	if(tsnHandle.pInst == NULL) 
	{
		LIB_TSN_ERR_MSG("%s (Err) : Device instance is NULL, driver not attached\n",__func__,0,0,0,0,0);
		iRetVal = DP_E_LIB_INV_DEV_INST;
	}
	else if ((tsnHandle.pCcTsnFunc == NULL) || (tsnHandle.pCcTsnFunc->tsnWrite == NULL))
	{
		LIB_TSN_ERR_MSG("%s (Err) : Invalid Function Handle\n",__func__,0,0,0,0,0);
		iRetVal = DP_E_LIB_INV_FUNC_HANDLE;		
	}
	else
	{
		iRetVal = tsnHandle.pCcTsnFunc->tsnWrite(tsnHandle.pInst, uiHwFlag, uiLength, pucBuffer);
		if(iRetVal != OK)
		{
			LIB_TSN_ERR_MSG("%s (Err) : tsnWrite() Failed\n",__func__,0,0,0,0,0);
		}
	} 

	return iRetVal;
}

/*******************************************************************************
*
* sysCcTsnShow
*
* This will dispaly the SPI controller and SPI device information. 
*
* RETURNS: OK, or ERROR.
*/
STATUS sysCcTsnShow(void)
{
	STATUS iRetVal = OK;

	if(tsnHandle.pInst == NULL)  
	{
		LIB_TSN_ERR_MSG("%s (Err) : Device instance is NULL, driver not attached\n",__func__,0,0,0,0,0);
		iRetVal = DP_E_LIB_INV_DEV_INST;
	}
	else if((tsnHandle.pCcTsnFunc == NULL) || (tsnHandle.pCcTsnFunc->tsnShow == NULL))
	{
		LIB_TSN_ERR_MSG("%s (Err) : Invalid Function Handle\n",__func__,0,0,0,0,0);
		iRetVal = DP_E_LIB_INV_FUNC_HANDLE;
	}
	else
	{
		iRetVal = tsnHandle.pCcTsnFunc->tsnShow(tsnHandle.pInst);
	}

	return iRetVal;
}
