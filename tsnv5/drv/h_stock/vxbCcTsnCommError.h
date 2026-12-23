/* vxbDpError.h - DP error numbers *
 *
 * Copyright (c) 2026 Data Patterns (India) Ltd.
 *
 * modification history
 * --------------------
 * 01a, 19 Dec 25, Tanmay Jaiman initial creation.
*/
/****************************************************************************/
#ifndef __INCdperrnoh
#define __INCdperrnoh 

#ifdef __cplusplus
extern "C" {
#endif
/********************* Macro Declaration ************************************/

#define NO_ERROR							0


/** Error Bases */
#define DP_GENERAL_ERR_BASE					0x80001000
#define DP_MRAM_ERR_BASE					0x80002000
#define DP_NOR_ERR_BASE						0x80003000
#define DP_TMR_ERR_BASE						0x80004000
#define DP_TEMP_ERR_BASE					0x80005000
#define DP_VOLT_ERR_BASE					0x80006000
#define DP_WDT_ERR_BASE						0x80007000
#define DP_TSN_ERR_BASE						0x80008000



/*common error macros*/
#define DP_E_LIB_INV_DEV_INST					DP_GENERAL_ERR_BASE+1
#define DP_E_LIB_INV_FUNC_HANDLE				DP_GENERAL_ERR_BASE+2
#define DP_E_LIB_INV_INPUT 						DP_GENERAL_ERR_BASE+3
#define DP_E_DRV_INV_PDEV_INSTANCE				DP_GENERAL_ERR_BASE+4
#define DP_E_DRV_DEV_DETAIL_NOT_FOUND			DP_GENERAL_ERR_BASE+5
#define DP_E_DRV_ISR_ALREADY_CONNECTED			DP_GENERAL_ERR_BASE+6
#define DP_E_DRV_SEMTAKE_FAIL					DP_GENERAL_ERR_BASE+7
#define DP_E_DRV_SEMGIVE_FAIL					DP_GENERAL_ERR_BASE+8	
#define DP_E_DRV_ISR_DISCONNECT_FAIL			DP_GENERAL_ERR_BASE+9
#define DP_E_DRV_I2C_WRITE_FAIL					DP_GENERAL_ERR_BASE+10
#define DP_E_DRV_I2C_READ_FAIL					DP_GENERAL_ERR_BASE+11	
#define DP_E_DRV_RES_ALLC_FAIL					DP_GENERAL_ERR_BASE+12
#define DP_E_DRV_INV_BUFFER						DP_GENERAL_ERR_BASE+13


/*NOR flash error macros*/
#define DP_E_LIB_NOR_FLASH_NOT_FOUND			DP_NOR_ERR_BASE+1
#define DP_E_LIB_NOR_FLASH_INV_DEVICE			DP_NOR_ERR_BASE+2	
#define DP_E_LIB_NOR_FLASH_INIT_FAIL			DP_NOR_ERR_BASE+3	
#define DP_E_LIB_NOR_FLASH_ENABLE_FAIL			DP_NOR_ERR_BASE+4
#define DP_E_LIB_NOR_FLASH_UNLOCK_BLOCK_FAIL	DP_NOR_ERR_BASE+5
#define DP_E_LIB_NOR_FLASH_INV_ADDR				DP_NOR_ERR_BASE+6
#define DP_E_LIB_NOR_FLASH_INV_SIZE				DP_NOR_ERR_BASE+7
#define DP_E_LIB_NOR_FLASH_INV_BUFFER			DP_NOR_ERR_BASE+8
#define DP_E_LIB_NOR_FLASH_ERASE_FAIL			DP_NOR_ERR_BASE+9
#define DP_E_LIB_NOR_FLASH_PRGRM_FAIL			DP_NOR_ERR_BASE+10
#define DP_E_LIB_NOR_FLASH_OFFSET_EXCEEDS_SIZE	DP_NOR_ERR_BASE+11
#define DP_E_LIB_NOR_FLASH_WRITE_FAIL			DP_NOR_ERR_BASE+12	
#define DP_E_LIB_NOR_FLASH_READ_FAIL			DP_NOR_ERR_BASE+13
#define DP_E_LIB_NOR_FLASH_INV_FILE_NAME		DP_NOR_ERR_BASE+14	
#define DP_E_LIB_NOR_FLASH_FILE_OPEN_FAIL		DP_NOR_ERR_BASE+15
#define DP_E_LIB_NOR_FLASH_FILE_LOAD_FAIL		DP_NOR_ERR_BASE+16
#define DP_E_LIB_NOR_FLASH_FSEEK_FAIL			DP_NOR_ERR_BASE+17
#define DP_E_LIB_NOR_FLASH_ELF_HDR_READ_FAIL	DP_NOR_ERR_BASE+18
#define DP_E_LIB_NOR_FLASH_INV_ELF_FORMAT		DP_NOR_ERR_BASE+19
#define DP_E_LIB_NOR_FLASH_FILE_INCOMP_VX		DP_NOR_ERR_BASE+20
#define DP_E_LIB_NOR_FLASH_GET_ELF_INFO_FAIL	DP_NOR_ERR_BASE+21
#define DP_E_LIB_NOR_FLASH_INV_MEM_RES			DP_NOR_ERR_BASE+22
#define DP_E_LIB_NOR_FLASH_INV_COPY_LEN			DP_NOR_ERR_BASE+23
#define DP_E_LIB_NOR_FLASH_INV_DEN_SEC_SIZE		DP_NOR_ERR_BASE+24
#define DP_E_LIB_NOR_FLASH_FTELL_FAIL			DP_NOR_ERR_BASE+25

/*Timer error macros*/
#define DP_E_LIB_TMR_INSTANCE_ABSENT			DP_TMR_ERR_BASE+1
#define DP_E_LIB_TMR_VXDEVSOFTCGET_FAIL			DP_TMR_ERR_BASE+2
#define DP_E_LIB_TMR_ALLC_FAIL					DP_TMR_ERR_BASE+3
#define DP_E_LIB_TMR_INV_HANDLE					DP_TMR_ERR_BASE+4
#define DP_E_LIB_TMR_ISR_SET_FAIL				DP_TMR_ERR_BASE+5
#define DP_E_LIB_TMR_ENA_FAIL					DP_TMR_ERR_BASE+6
#define DP_E_LIB_TMR_DIS_FAIL					DP_TMR_ERR_BASE+7
#define DP_E_LIB_TMR_RELEASE_FAIL				DP_TMR_ERR_BASE+8		
#define DP_E_LIB_TMR_GET_COUNT_FAIL				DP_TMR_ERR_BASE+9
#define DP_E_LIB_TMR_GET_ROLLOVR_FAIL			DP_TMR_ERR_BASE+10
#define DP_E_LIB_TMR_INV_COUNT					DP_TMR_ERR_BASE+11
 
/*Temperature related error*/
#define DP_E_DRV_EXT_TEMP_GET_FAIL				DP_TEMP_ERR_BASE+1
#define DP_E_DRV_LCL_TEMP_GET_FAIL				DP_TEMP_ERR_BASE+2
#define DP_E_DRV_LCL_TEMP_SHOW_FAIL				DP_TEMP_ERR_BASE+3	
#define DP_E_DRV_EXT_TEMP_SHOW_FAIL				DP_TEMP_ERR_BASE+4

/**voltage related errors**/
#define DP_E_LIB_VOLT_INV_INPUT					DP_VOLT_ERR_BASE+1
#define DP_E_DRV_VOL_INV_CHNL					DP_VOLT_ERR_BASE+2	
#define DP_E_DRV_VOL_GET_FAIL					DP_VOLT_ERR_BASE+3

/* MRAM error macros */
#define DP_E_LIB_MRAM_INV_OFFSET				(DP_MRAM_ERR_BASE + 1)
#define DP_E_LIB_MRAM_INV_SIZE					(DP_MRAM_ERR_BASE + 2)
#define DP_E_LIB_MRAM_INV_BUFFER				(DP_MRAM_ERR_BASE + 3)
#define DP_E_LIB_MRAM_MEM_READ_FAIL				(DP_MRAM_ERR_BASE + 4)
#define DP_E_DRV_MRAM_SPI_DEVXFER_FAIL			(DP_MRAM_ERR_BASE + 5)
#define DP_E_DRV_MRAM_SPI_WRITE_FAIL			(DP_MRAM_ERR_BASE + 6)

/* MRAM error macros */
#define DP_E_LIB_TSN_INV_BUFFER					(DP_TSN_ERR_BASE + 1)
#define DP_E_DRV_TSN_SPI_DEVXFER_FAIL			(DP_TSN_ERR_BASE + 2)
#define DP_E_DRV_TSN_SPI_WRITE_FAIL				(DP_TSN_ERR_BASE + 3)

/*WDT related errors*/
#define DP_E_DRV_WDT_INV_MODE					(DP_WDT_ERR_BASE + 1)
#define DP_E_DRV_WDT_INV_SUB_MODE				(DP_WDT_ERR_BASE + 2)
#define DP_E_DRV_WDT_INV_TIMEOUT				(DP_WDT_ERR_BASE + 3)
#define DP_E_LIB_WDT_INV_INT_COUNT				(DP_WDT_ERR_BASE + 4)
#define DP_E_LIB_WDT_INV_INPUT					(DP_WDT_ERR_BASE + 5)


/*****************************************************************************
*
* dpGetErrorMsg - Provides the error string for the input error number 
*
* This function will return the corresponding error string for 
* the input error number <iErrorNo>.
*
* RETURNS: 
* Corresponding error string for the error number else 
* invalid error number for the unknown error number
* 
* ERRNO: N/A
*/

void dpGetErrorMsg
	(
	int iErrorNo,
	char *out_pcErrStr
	);


#endif
