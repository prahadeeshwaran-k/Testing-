#ifndef DP_TSN_STATUS_H
#define DP_TSN_STATUS_H

#include "DP_TSN_lib.h"

/* Status printers format data supplied by the caller. Read the corresponding
 * DP_TSN status API first and handle any read error before calling a printer.
 * VLAN and FRER reports may contain per-field or per-port read errors. */
int32_t DP_TSN_APP_StatusPrint(const S_DP_TSN_AppInfo_t *in_psInfo);
int32_t DP_TSN_Port_StatusPrint(DP_TSN_mac_t in_ePort, const S_DP_TSN_PortStatistic_t *in_psStats);
void    DP_TSN_PTP_StatusPrint(const S_DP_TSN_PtpStatusReport *in_psReport);
int32_t DP_TSN_PTP_Time_StatusPrint(const S_DP_TSN_SwitchTime_t *in_psTime);
int32_t DP_TSN_PTP_Time_StatusPrintWithIndex(uint32_t in_uiInstanceIndex, const S_DP_TSN_SwitchTime_t *in_psTime);
int32_t DP_TSN_Qbv_Time_StatusPrint(uint8_t in_ucPort, uint64_t in_ullSeconds, uint32_t in_uiNanoseconds);
int32_t DP_TSN_Qbv_StatusPrint(uint8_t in_ucPort, const S_DP_TSN_Sched_Gate_Operational_t *in_psStatus);
void    DP_TSN_Print_VlanStatus(DP_TSN_mac_t in_targetPort, uint16_t in_targetVlanId, const S_DP_TSN_Vlan_Status_t *in_psStatus);
int32_t DP_TSN_PPS_Timer_eventCb(int8_t dpId, int32_t eventID, void *param_p);
int32_t DP_TSN_FRER_StatusPrint(const S_DP_TSN_FRER_Status *in_pkDpStruct);
void    DP_TSN_Preemption_StatusPrint(DP_TSN_mac_t in_port, const S_DP_TSN_PreemptionStatus_t *in_psStatus);
int32_t DP_TSN_PSFP_StreamFilter_StatusPrint(uint8_t in_ucPort, const S_DP_TSN_PSFP_StreamFilterStatus_t *in_psStatus);
int32_t DP_TSN_Stream_StatusPrint(uint16_t in_usStreamLookupIndex, const S_DP_TSN_StreamStatus_t *in_psStatus);
uint8_t DP_TSN_FirmwareResultStatus(int32_t result);
void    DP_TSN_FirmwareStatusPrint(uint8_t status);

#endif //DP_TSN_STATUS_H
