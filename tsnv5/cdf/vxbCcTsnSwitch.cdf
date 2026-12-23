/* vxbCcTsnSwitch.cdf - TSN Switch control and configuration driver */

/*
 *  Copyright (c) Copyright (c) 2026 Clearcom.
 */

Component 			DRV_CC_TSNSWITCH {
    NAME        	CC TSN Switch driver
    SYNOPSIS    	Driver and library support for Clearcom TSN Switch.
    MODULES     	ccSwitch.o
    LINK_SYMS		CCInit arrCCTsnLayerLink
    REQUIRES    	INCLUDE_VXBUS \
					DRV_COMM_TSN_SWITCH \
					DRV_GPIO_FDT_FSL_QORIQ
	_CHILDREN   	FOLDER_DRIVERS
}

