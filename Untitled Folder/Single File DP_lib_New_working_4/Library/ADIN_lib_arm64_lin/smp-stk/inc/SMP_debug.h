/*
 *  Copyright (c) 2021 - 2023 Analog Devices, Inc. All Rights Reserved.
 *
 *  This software is proprietary and confidential to Analog Devices, Inc. and
 *  its licensors.
 */

#ifndef SMP_DEBUG_H
#define SMP_DEBUG_H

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

#define SMP_OK                         (0)
#define SMP_ERROR                      (-1)
#define SMP_INVALID_PARAM              (-2)
#define SMP_MEMORY_ERROR               (-3)
#define SMP_VERSION_ERROR              (-4)
#define SMP_TIMEOUT                    (-5)
#define SMP_UNKNOWN                    (-6)
#define SMP_NOT_INITIALIZED            (-7)
#define SMP_ALREADY_INITIALIZED        (-8)

#define SMP_SEND_ERROR                 (-100)
#define SMP_ERR_BAD_PARAM              (-101)
#define SMP_ERR_INVALID_SERVICE        (-102)
#define SMP_ERR_ALREADY_REGISTERED     (-103)
#define SMP_FUNCTION_ERROR             (-104)