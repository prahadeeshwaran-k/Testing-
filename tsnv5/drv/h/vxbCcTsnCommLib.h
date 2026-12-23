/* vxbCcTsnCommLib.h - TSN switch communication interface library  */

/*
 *  Copyright (c) 2026 Clearcom  All Rights Reserved.
 */

/**********************************************************************/

#ifndef INC_VXB_CC_TSN_LIB_H
#define INC_VXB_CC_TSN_LIB_H

#ifdef __cplusplus 
extern "C" { 
#endif /* __cplusplus */ 

#include <vxWorks.h>
#include <hwif/vxBus.h>

/**********************Macro Declaration*********************************/
#define CC_TSN_LIB_VAR_INIT 	0U

/**********************Structure Declaration*********************************/

typedef struct vxbCcTsnFunctionality
    {
	STATUS (*tsnXfer)(VXB_DEV_ID pInst, UINT32 uiTxLen, UINT8 * pucTxBuf, UINT32 uiRxLen, UINT8 * pucRxBuf);
    STATUS (*tsnRead)(VXB_DEV_ID pInst, UINT32 uiHwFlag, UINT32 uiLength, UINT8 * pucBuf);
    STATUS (*tsnWrite)(VXB_DEV_ID pInst, UINT32 uiHwFlag, UINT32 uiLength, UINT8 * pucBuf);
    STATUS (*tsnShow)(VXB_DEV_ID pInst);
    } VXB_TSN_FUNC;

struct vxbCcTsnHandle
    {
    struct vxbCcTsnFunctionality *pCcTsnFunc;
    VXB_DEV_ID                  pInst;
    };
/**********************Function Declaration*********************************/

void sysCcTsnRegister
    (
    VXB_DEV_ID pDev,
	VXB_TSN_FUNC * pCcTsnFunc
    );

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

STATUS sysCcMramShow
	(
	void
	);

/*********************************************************************************/
#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* INC_VXB_CC_TSN_LIB_H */
/*******************************************************************************/
