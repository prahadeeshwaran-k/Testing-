/*
* Copyright (c) 2026 Clearcom All Rights Reserved.
*
* This software is proprietary and confidential to Clearcom
* and its licensors.
*/

#ifndef EX_UTIL_H
#define EX_UTIL_H

// Includes *******************************************************************

// End Includes ***************************************************************

// Global Defines *************************************************************

// End Defines ****************************************************************

// Functions ******************************************************************
/**
 * @brief Parse string to mac address
 *
 * @param [in]  macString_p    -- Input string of MAC address
 * @param [out] mac_p          -- MAC address
 * 
 * @param [in] delimiter_p     -- delimiter symbol between bytes
 *
 * @return
 *   - #CC_OK for success
 *   - #CC_PARAM_ERROR on failure to parse
 *
 */
int EX_StringToMacAddress(char *macString_p, uint8_t *mac_p, char *delimiter_P);

// End Functions **************************************************************

#endif // __EX_UTIL_H__