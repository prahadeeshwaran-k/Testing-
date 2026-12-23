/*
* Copyright (c) 2026 Clearcom All Rights Reserved.
*
* This software is proprietary and confidential to Clearcom
* and its licensors.
*/

#ifndef EX_PARSE_BOARD_SETTINGS_H
#define EX_PARSE_BOARD_SETTINGS_H

// Includes *******************************************************************

// End Includes ***************************************************************

// Global Defines *************************************************************

// End Defines ****************************************************************

// Functions ******************************************************************
/**
 * @brief Parse XML settings file and fill data structures
 *
 * @param [in] filepath_p    -- Path to XML settings file
 * @param [in] modulespath_p -- Path to folder containing yang modules related
 *                            to xml file
 * 
 * @param [out] sesMac_p              -- MAC address read from XML file
 * @param [out] portCount_p           -- Number of ports read from XML file
 * @param [out] initializePorts_p   -- Structure filled with data of XML file
 *                                     must be of type CC_portInit_t*
 *
 * @return
 *   - #CC_OK for success
 *   - #Less than 0 for Operation failed
 *
 */
int EX_GetBoardSettings(const char *filepath_p,
                        const char *modulespath_p,
                        uint8_t *sesMac_p,
                        uint8_t *portCount_p,
                        void *initializePorts_p);

// End Functions **************************************************************

#endif // __EX_PARSE_BOARD_SETTINGS_H__
