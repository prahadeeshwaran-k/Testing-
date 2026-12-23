/*
*  Copyright (c) 2020 - 2023 Analog Devices, Inc. All Rights Reserved.
*
*  This software is proprietary and confidential to Analog Devices, Inc.
*  and its licensors.
*
*/

// RPC Service source file
//   contains API Set descriptor list and RPC initialization function
//
//   This file is used on the client and the server

#include <stdlib.h>
#include <string.h>

#include "SMP_services.h"
#include "SMP_stack_api.h"
#include "SMP_debug.h"

#include "RPC_data_types.h"
#include "RPC_defines.h"

#ifndef SERVER_SIDE
#include "RPC_client_process.h"
#endif
//------------------------------------------------------------------------------
// where/who data arrays, place to register data for new API Sets
extern RPC_whereData_t RPC_whereDataArray_g[RPC_MAX_TOTAL_SERVICES];
extern RPC_whoData_t RPC_whoDataArray_g[RPC_MAX_TOTAL_SERVICES] \
                                       [RPC_MAX_INTERFACES_PER_SERVICE];

//------------------------------------------------------------------------------
// register api set function prototype
int32_t RPC_RegisterApiSet(SMP_service_t serviceCode,
                           int32_t targetId,
                           const RPC_whatData_t* whatDataArray_p);

//------------------------------------------------------------------------------
// list of supported API Sets in this version of the ses-proxy-srv
extern RPC_API_setDescriptor_t* RPC_supportedApiSets_g[];

//------------------------------------------------------------------------------
// API Set initialize function
int RPC_InitApiSets()
{
#ifdef SERVER_SIDE
  int32_t i, j;
#endif

  int32_t rv = RPC_OK;
  int32_t setIdx = 0;

  RPC_API_setDescriptor_t* rpcApiDesc_p = RPC_supportedApiSets_g[setIdx++];

#ifdef SERVER_SIDE
  // init/clear the server data structs
  memset((void*)&RPC_whereDataArray_g,
         0,
         (sizeof(RPC_whereData_t)*RPC_MAX_TOTAL_SERVICES));
  for (i=0; i<RPC_MAX_TOTAL_SERVICES; i++) {
    RPC_whereDataArray_g[i].serviceCode = RPC_END_FLAG;
  }
  //
  memset((void*)&RPC_whoDataArray_g,
         0,
         (sizeof(RPC_whoData_t)*(RPC_MAX_TOTAL_SERVICES*RPC_MAX_INTERFACES_PER_SERVICE)));
  for (i=0; i<RPC_MAX_TOTAL_SERVICES; i++) {
    for (j=0; j<RPC_MAX_INTERFACES_PER_SERVICE; j++) {
      RPC_whoDataArray_g[i][j].targetId = RPC_END_FLAG;
    }
  }
#else
  rv = RPC_ClientInit();
  if (rv != RPC_OK)
    return rv;
#endif

  while (rpcApiDesc_p != NULL) {
    rv = SMP_RegisterService(rpcApiDesc_p->apiSetServiceCode,
                             rpcApiDesc_p->smpCallbackFunc);
    if (rv != SMP_OK) {
      // handle errors
      rv = RPC_ERROR;
      break;
    }

#ifdef SERVER_SIDE
    // populate where/who arrays
    for (i=0; i<RPC_MAX_INTERFACES_PER_SERVICE; i++) {
      if ((rpcApiDesc_p->targetIdList[i] == RPC_END_FLAG) ||
          (rpcApiDesc_p->whatDataArray_p[i] == NULL))
        break;
      rv = RPC_RegisterApiSet(rpcApiDesc_p->apiSetServiceCode,
                              rpcApiDesc_p->targetIdList[i],
                              rpcApiDesc_p->whatDataArray_p[i]);
      if (rv != RPC_OK)
        break;
    }
#endif

    if (rv == RPC_OK)
      rpcApiDesc_p = RPC_supportedApiSets_g[setIdx++];
    else
      rpcApiDesc_p = NULL; // forces break out of while loop
  }

  return rv;
}