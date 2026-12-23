/* vxbCcTsnComm.cdf - TSN Switch interface driver */
/*
 *  Copyright (c) 2026 Clearcom  All Rights Reserved.
 */

Component 			DRV_COMM_TSN_SWITCH {
    NAME        	TSN Switch Driver
    SYNOPSIS    	TSN Switch communication interface driver
    MODULES     	vxbCcTsnCommDrv.o vxbCcTsnCommLib.o
    LINK_SYMS		vxbTsnDrv
    REQUIRES    	INCLUDE_VXBUS   \
					DRV_FSL_ESPI \
					INCLUDE_SPI_BUS
    _CHILDREN   	FOLDER_NOT_VISIBLE
    INVISIBLE		TRUE
}
