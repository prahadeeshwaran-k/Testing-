#ifndef __DP_TSN_STATUS__
#define __DP_TSN_STATUS__

#include "DP_TSN_lib.h"

int32_t DP_TSN_APP_StatusPrint(S_DP_TSN_AppInfo_t *sStatus);
int32_t DP_TSN_Port_StatusPrint(uint8_t in_PortStatus);
void    DP_TSN_PTP_StatusPrint(const S_DP_TSN_PtpStatusReport *in_psReport);
void    DP_TSN_Print_VlanStatus(DP_TSN_mac_t in_targetPort, int16_t in_targetVlanId);
int32_t DP_TSN_PPS_Timer_eventCb(int8_t dpId, int32_t eventID, void *param_p);
int32_t DP_TSN_FRER_StatusPrint(const S_DP_TSN_FRER_Status *in_pkDpStruct);
void DP_TSN_Preemption_StatusPrint(DP_TSN_mac_t in_port);

#endif //__DP_TSN_STATUS__
