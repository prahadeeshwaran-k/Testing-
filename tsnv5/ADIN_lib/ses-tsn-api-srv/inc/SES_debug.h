/*
 *  Copyright (c) 2019 - 2024 Analog Devices, Inc. All Rights Reserved.
 *
 *  This software is proprietary and confidential to Analog Devices, Inc. and
 *  its licensors.
 */

#ifndef SES_DEBUG_H
#define SES_DEBUG_H

/* Debug prints */
#define DBG_SHOW_ERROR  1
#define DBG_SHOW_INFO   0

#ifndef DEBUG
#define DBG_PRINT(...)
#else
#include <stdio.h>

#define DBG_STRINGIFY(x)  #x
#define DBG_TO_STRING(x)  DBG_STRINGIFY(x)
#define DBG_AT            "[" __FILE__ ":" DBG_TO_STRING(__LINE__) "]"
#define DBG_PRINT(...)    printf(DBG_AT " " __VA_ARGS__)
#endif

#if DBG_SHOW_ERROR == 1
#define DBG_ERROR(...)    DBG_PRINT("ERROR: " __VA_ARGS__)
#else
#define DBG_ERROR(...)
#endif

#if DBG_SHOW_INFO == 1
#define DBG_INFO(...)     DBG_PRINT("INFO: " __VA_ARGS__)
#else
#define DBG_INFO(...)
#endif

#endif
