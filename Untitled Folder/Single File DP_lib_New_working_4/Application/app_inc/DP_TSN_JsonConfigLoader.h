#ifndef DP_TSN_JSON_CONFIG_LOADER_H
#define DP_TSN_JSON_CONFIG_LOADER_H

#include "cJSON.h"
#include "DP_TSN_lib.h"

#define DP_TSN_MAX_JSON_VLANS 4095
#define DP_TSN_MAX_JSON_PSFP_FILTERS 3

typedef struct {
    S_DP_TSN_PSFP_StreamFilterConfig_t filter;
    S_DP_TSN_StreamConfig_t stream;
} S_DP_TSN_PSFP_Config_t;

int read_file(const char *filename, char **buffer);
void load_array_uint8(cJSON *item, const char *key, uint8_t *arr_out, int size);
int load_MAC_Addr(cJSON *root, uint8_t *macAddrArr);
int load_SPI_mode_config(cJSON *root, DP_TSN_PortSpidevInitParams_t *spiParams);
int32_t load_Eth_Config(cJSON *in_pRoot, DP_TSN_EthInitParams_t *out_pstEthParams);
int load_port_config(cJSON *root, DP_TSN_PortInit_t *ports, int maxPorts);
int load_preemption_config(cJSON *root, S_DP_TSN_PreemptionConfig_t *configs, int maxPorts);
int load_sched_gate_config(cJSON *root, S_DP_TSN_Sched_Gate_Params_t *configs, int maxPorts);

int32_t DP_TSN_GetJsonRootConfig(cJSON *in_pRootJson, S_DP_TSN_Init_t *out_pstConfig);
int32_t DP_TSN_GetJsonPTPConfig(cJSON *in_psRoot, S_DP_TSN_PtpConfig *out_psCfg);
int32_t DP_TSN_GetJsonVlanConfig(cJSON *root, S_DP_TSN_VlanConfig *configs, int *out_count);
/* configs holds DP_TSN_MAX_JSON_PSFP_FILTERS entries. The PSFP section is optional. */
int32_t DP_TSN_GetJsonPsfpConfig(const cJSON *root, S_DP_TSN_PSFP_Config_t *configs, size_t *out_count);
int32_t DP_TSN_GetJsonFRERConfig(cJSON *root, S_DP_TSN_FrerConfig *frer,
                                size_t capacity, int *out_FrerCount);
int32_t DP_TSN_GetJsonUniCastMultiCastConfig(cJSON *root, S_DP_TSN_FRER_UnicastMulticast_Rule *rules, uint8_t *ruleCount);
int32_t DP_TSN_GetJsonPreemptionConfig(cJSON *root, S_DP_TSN_PreemptionConfig_t *configs, int *out_count);
int32_t DP_TSN_GetJsonSchedGateConfig(cJSON *root, S_DP_TSN_Sched_Gate_Params_t *configs, int *out_count);
/* configs holds DP_TSN_MAX_PORTS entries indexed by port. An absent section
 * succeeds with a zero mask. */
int32_t DP_TSN_LoadJsonSchedGatePorts(cJSON *root, S_DP_TSN_Sched_Gate_Params_t *configs, uint8_t *out_portMask);
int32_t DP_TSN_GetJsonSchedGateParams(cJSON *root, S_DP_TSN_Sched_Gate_Params_t *out_pstGateParams);

#endif /* DP_TSN_JSON_CONFIG_LOADER_H */


