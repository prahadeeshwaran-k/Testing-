#include "DP_TSN_status.h"
#include "TSN.h"

void DP_TSN_PTP_StatusPrint(const S_DP_TSN_PtpStatusReport *in_psReport)
{
    int iLoopIdx = 0;
    int iMacIdx = 0;

    const char *arrpStates[10] = {
        " ", "Initializing", "Faulty", "Disabled", "Listening",
        "Pre_Master", "Time_Transmitter", "Passive", "Uncalibrated", "TimeReceiver"};

    if (in_psReport == NULL)
    {
        printf("Error: Status report pointer is NULL.\n");
        return;
    }

    printf("==================== PTP STATUS REPORT ====================\n");
    printf("Number of active ports :: %d\n", in_psReport->m_iNumPorts);
    printf("-----------------------------------------------------------\n");

    for (iLoopIdx = 0; iLoopIdx < in_psReport->m_iNumPorts; iLoopIdx++)
    {
        const S_DP_TSN_PortStatus *psPort = &in_psReport->m_arrsPorts[iLoopIdx];

        printf("Port Index        :: %d\n", psPort->m_iPortIndex);
        printf("  AS Capable      :: %s\n", psPort->m_ucAsCapable ? "true" : "false");

        if ((psPort->m_iPortState >= 0) && (psPort->m_iPortState < 10))
        {
            printf("  Port State      :: %s\n", arrpStates[psPort->m_iPortState]);
        }
        else
        {
            printf("  Port State      :: Unknown (%d)\n", psPort->m_iPortState);
        }

        printf("  Synch Status    :: %s\n", psPort->m_ucSyncLocked ? "true" : "false");
        printf("  Mean Link Delay :: %" PRId64 " ns\n", psPort->m_liMeanLinkDelayNs);

        printf("  MAC Address     :: ");
        for (iMacIdx = 0; iMacIdx < 6; iMacIdx++)
        {
            printf("%02X", psPort->m_arrucGrandmasterMac[iMacIdx]);
            if (iMacIdx < 5)
            {
                printf(":");
            }
        }
        printf("\n\n");
    }
#if 0
    printf("------------------- CMLDS PORT STATUS ---------------------\n");
    for (iLoopIdx = 0; iLoopIdx < 3; iLoopIdx++)
    {
        const S_DP_TSN_CmldsStatus *psCmlds = &in_psReport->m_arrsCmlds[iLoopIdx];

        printf("Cmlds Link Port %d :: %s\n", iLoopIdx,
               psCmlds->m_ucCmldsEnabled ? "Enabled" : "Disabled");

        if (psCmlds->m_ucCmldsEnabled)
        {
            printf("  Mean Link Delay :: %" PRId64 " ns\n", psCmlds->m_liMeanLinkDelayNs);
        }
    }
#endif
    printf("===========================================================\n");
}

// Event Callback
int32_t DP_TSN_PPS_Timer_eventCb(int8_t dpId, int32_t eventID, void *param_p) {
  static uint64_t prev_synt0 = 0;

  printf("\n================ [ INPUT CAPTURE EVENT ] ================\n");
  printf("dpId           : %d\n", dpId);
  printf("eventID        : %d (SES_inputCaptureEvent)\n", eventID);

  if (param_p != NULL) {
    DP_TSN_PPS_inputCaptureEventParam_t *captureParam =
        (DP_TSN_PPS_inputCaptureEventParam_t *)param_p;
    printf("interfaceIdx   : %d\n", captureParam->m_iInterfaceIdx);
    printf("capture        : %u\n", captureParam->m_uiCapture);
    printf("freeTimestamp  : %" PRIu64 " ns\n", captureParam->m_ullFreeTimestamp);
    printf("synt0Timestamp : %" PRIu64 " ns (%" PRIu64 " s + %" PRIu64 " ns)\n",
           captureParam->m_ullSynt0Timestamp,
           captureParam->m_ullSynt0Timestamp / 1000000000ULL,
           captureParam->m_ullSynt0Timestamp % 1000000000ULL);
    printf("synt1Timestamp : %" PRIu64 " ns\n",
           captureParam->m_ullSynt1Timestamp);

    if (prev_synt0 != 0) {
      int64_t diff = (int64_t)(captureParam->m_ullSynt0Timestamp - prev_synt0);
      printf("delta synt0    : %" PRId64 " ns (offset from 1s: %+" PRId64
             " ns)\n",
             diff, diff - 1000000000LL);
    }
    prev_synt0 = captureParam->m_ullSynt0Timestamp;
  }
  printf("=========================================================\n\n");

  return DP_SUCCESS;
}

int32_t DP_TSN_APP_StatusPrint(S_DP_TSN_AppInfo_t *sStatus)
{

    int rv = 0;
    if (sStatus == NULL)
    {
        return DP_FAILED;
    }

    printf("---------------------FIRMWARE DETAILS----------------------\n");
    printf("appInfoVersion   :: %d\n", sStatus->uiAppInfoVersion);
    printf("buildNumber      :: %d\n", sStatus->uiBuildNumber);
    printf("name             :: %s\n", sStatus->szName);
    printf("part Number      :: %s\n", sStatus->szPartNum);
    printf("Version          :: %s\n", sStatus->szVersion);
    printf("-----------------------------------------------------------\n\n");

    return DP_SUCCESS;
}

int32_t DP_TSN_Port_StatusPrint(uint8_t in_PortStatus)
{
    S_DP_TSN_PortStatistic_t portStats;

    printf("\n--- Port Statistics ---\n");
    printf("%-4s | %-10s | %-10s | %-8s | %-8s | %-8s | %-8s | %-8s | %-8s | %-5s | %-5s\n",
           "Port", "RxBytes", "TxBytes", "RxUni", "TxUni", "RxBcast", "TxBcast", "RxMulti", "TxMulti", "RxErr", "TxErr");
    printf("-----------------------------------------------------------------------------------------------------------------------\n");

    // Loop through the ports up to in_PortStatus (acting as portCount)
    for (uint8_t i = 0; i < in_PortStatus; i++)
    {
        // Fetch the statistics for the current port
        if (DP_TSN_GetPortStatus(i, &portStats) != DP_SUCCESS)
        {
            continue;
        }

        // Calculate total errors using the new S_DP_TSN_PortStatistic_t member names
        uint32_t rxErrors = portStats.uiRxAlignError + portStats.uiRxFcsError +
                            portStats.uiRxLargeError + portStats.uiRxMacError;

        uint32_t txErrors = portStats.uiTxSingleColl + portStats.uiTxMultiColl +
                            portStats.uiTxExcessColl + portStats.uiTxLateColl +
                            portStats.uiTxDeferred + portStats.uiTxMacError;

        // Print the formatted row
        printf(" %-3d | %-10u | %-10u | %-8u | %-8u | %-8u | %-8u | %-8u | %-8u | %-5u | %-5u\n",
               i,
               portStats.uiRxByte,
               portStats.uiTxByte,
               portStats.uiRxUnicast,
               portStats.uiTxUnicast,
               portStats.uiRxBroadcast,
               portStats.uiTxBroadcast,
               portStats.uiRxMulticast,
               portStats.uiTxMulticast,
               rxErrors,
               txErrors);
    }

    printf("-----------------------------------------------------------------------------------------------------------------------\n");

    return DP_SUCCESS;
}


void DP_TSN_Print_VlanStatus(DP_TSN_mac_t in_targetPort, int16_t in_targetVlanId) 
{
    S_DP_TSN_Vlan_Status_t sStatus = {0};
    int displayPort = (in_targetPort >= DP_TSN_macPort0 && in_targetPort <= DP_TSN_macPort5)
                          ? (in_targetPort - DP_TSN_macPort0)
                          : in_targetPort;

    printf("--- Fetching VLAN Status for Port %d, VLAN ID: %d ---\n", displayPort, in_targetVlanId);

    /* Fetch the status using your DP API */
    DP_TSN_GetVlanStatus(in_targetPort, in_targetVlanId, &sStatus);

    /* 1. Evaluate VLAN Mode */
    if (sStatus.mode_rv == 0) /* Assuming 0 is SES_OK / DP_SUCCESS */
    { 
        printf("  VLAN Mode : ");
        switch (sStatus.mode & 0x03) 
        {
            case 0: /* SES_vlanNoLearn_NoForward */ 
                printf("No Learn, No Forward (Blocked)\n"); 
                break;
            case 1: /* SES_vlanNoLearn_Forward */   
                printf("No Learn, Forward\n"); 
                break;
            case 2: /* SES_vlanLearn_NoForward */   
                printf("Learn, No Forward\n"); 
                break;
            case 3: /* SES_vlanLearn_Forward */     
                printf("Learn, Forward (Active)\n"); 
                break;
            default:                                
                printf("Unknown Mode (%d)\n", sStatus.mode); 
                break;
        }
    } 
    else 
    {
        printf("  [ERROR] Failed to read VLAN Mode. Return Code: %d\n", sStatus.mode_rv);
    }

    /* 2. Evaluate Port Type */
    if (sStatus.type_rv == 0) 
    {
        printf("  Port Type : ");
        switch (sStatus.type) 
        {
            case 0: /* SES_vlanNotMember */ 
                printf("Not a Member\n"); 
                break;
            case 1: /* SES_vlanAccess */    
                printf("Access Port (Untagged)\n"); 
                break;
            case 2: /* SES_vlanTrunk */     
                printf("Trunk Port (Tagged)\n"); 
                break;
            default:                        
                printf("Unknown Type (%d)\n", sStatus.type); 
                break;
        }
    } 
    else 
    {
        printf("  [ERROR] Failed to read VLAN Port Type. Return Code: %d\n", sStatus.type_rv);
    }
    
    printf("------------------------------------------------------\n");
}



int32_t DP_TSN_FRER_StatusPrint(const S_DP_TSN_FRER_Status *in_pkDpStruct)
{
    int32_t iIndex;

    if (in_pkDpStruct == NULL) 
    {
        return DP_FAILED; 
    }

    printf("\n--- FRER Listener Stats ---\n");
    
    // Print Table Header
    printf("%-5s | %-7s | %-11s | %-14s | %-18s | %-9s | %-12s | %-6s | %-20s\n",
           "Port", "Streams", "Passed-pkts", "Discarded-pkts", "OutOfOrder-pkts", "Lost-pkts", "Tagless-pkts", "Resets", "Encoder-err-pkts");
    printf("---------------------------------------------------------------------------------------------------------------------------------------\n");

    // Loop iteration using compound statements (braces) [cite: 528]
    for (iIndex = 0; iIndex < in_pkDpStruct->ucNumPortsPopulated; iIndex++) 
    {
        if (in_pkDpStruct->arrPortStats[iIndex].iReadStatus == SES_PORT_OK) 
        {
            printf(" %-4d | %-7d | %-11lu | %-14lu | %-18lu | %-9lu | %-12lu | %-6lu | %-20lu\n", 
                   in_pkDpStruct->arrPortStats[iIndex].ucPort, 
                   in_pkDpStruct->arrPortStats[iIndex].uiStreams,
                   in_pkDpStruct->arrPortStats[iIndex].ullPassedPkts,
                   in_pkDpStruct->arrPortStats[iIndex].ullDiscardedPkts,
                   in_pkDpStruct->arrPortStats[iIndex].ullOutOfOrderPkts,
                   in_pkDpStruct->arrPortStats[iIndex].ullLostPkts,
                   in_pkDpStruct->arrPortStats[iIndex].ullTaglessPkts,
                   in_pkDpStruct->arrPortStats[iIndex].ullResets,
                   in_pkDpStruct->arrPortStats[iIndex].ullEncoderErrPkts);
        } 
        else 
        {
            // All if/else if constructs terminated with an else clause [cite: 541]
            printf(" %-4d | Failed to read stats. Error code: %-93d\n", 
                   in_pkDpStruct->arrPortStats[iIndex].ucPort, 
                   in_pkDpStruct->arrPortStats[iIndex].iReadStatus);
        }
    }
    printf("---------------------------------------------------------------------------------------------------------------------------------------\n");

    return 0; // Indicates successful print execution
}


void DP_TSN_Preemption_StatusPrint(DP_TSN_mac_t in_port) 
{
    int32_t iRv = 0;
    S_DP_TSN_PreemptionStatus_t sStatus = {0};

    printf("--- Fetching Preemption Status for Port %d ---\n", in_port);

    /* Fetch the status using your API */
    iRv = DP_TSN_Get_PreemptionStatus(in_port, &sStatus);

    if (iRv == DP_SUCCESS) 
    {
        /* %u is used for uint32_t, %d is used for int32_t */
        printf("  Preemption Supported       : %u\n", sStatus.m_uiSupported);
        printf("  Verify Status              : %d\n", sStatus.m_eVerifyStatus);
        printf("  TX Enabled                 : %u\n", sStatus.m_uiEnableTx);
        printf("  Verify Disable TX          : %u\n", sStatus.m_uiVerifyDisableTx);
        printf("  Status TX                  : %u\n", sStatus.m_uiStatusTx);
        printf("  Verify Time (ms)           : %u\n", sStatus.m_uiVerifyTimeMs);
        printf("  Add Fragment Size          : %u\n", sStatus.m_uiAddFragSize);
        printf("  Frame Assembly Error Count : %u\n", sStatus.m_uiFrameAssemblyErrorCount);
        printf("  Frame SMD Error Count      : %u\n", sStatus.m_uiFrameSmdErrorCount);
        printf("  Frame Assembly OK Count    : %u\n", sStatus.m_uiFrameAssemblyOkCount);
        printf("  Fragment Count RX          : %u\n", sStatus.m_uiFragCountRx);
        printf("  Fragment Count TX          : %u\n", sStatus.m_uiFragCountTx);
        printf("  Hold Count                 : %u\n", sStatus.m_uiHoldCount);
    } 
    else 
    {
        printf("  [ERROR] Failed to read statistics. Return Code: %d\n", iRv);
    }
    
    printf("----------------------------------------------\n");
}
