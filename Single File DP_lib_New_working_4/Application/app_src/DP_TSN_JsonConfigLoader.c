#include "DP_TSN_JsonConfigLoader.h"

#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int EX_StringToMacAddress(char *macString_p, uint8_t *mac_p,
                                char *delimiter_p);

int read_file(const char *filename, char **buffer) {
  FILE *fp;
  long size;
  size_t bytesRead;

  if ((filename == NULL) || (buffer == NULL)) {
    return DP_FAILED;
  }

  *buffer = NULL;
  fp = fopen(filename, "rb");
  if (fp == NULL) {
    return DP_FAILED;
  }

  if (fseek(fp, 0, SEEK_END) != 0) {
    fclose(fp);
    return DP_FAILED;
  }
  size = ftell(fp);
  if (size < 0) {
    fclose(fp);
    return DP_FAILED;
  }
  rewind(fp);
  *buffer = malloc((size_t)size + 1U);

  if (!(*buffer)) {
    fclose(fp);
    return -1;
  }

  bytesRead = fread(*buffer, 1U, (size_t)size, fp);
  if (bytesRead != (size_t)size) {
    free(*buffer);
    *buffer = NULL;
    fclose(fp);
    return DP_FAILED;
  }
  (*buffer)[size] = '\0';
  fclose(fp);

  return 0;
}

static void parse_mac_field(cJSON *item, const char *key, uint8_t *dest) {
  cJSON *node = cJSON_GetObjectItem(item, key);
  if ((node == NULL) || (dest == NULL)) {
    return;
  }

  if (cJSON_IsString(node) && (node->valuestring != NULL)) {
    size_t len = strlen(node->valuestring);
    char *macStr = (char *)malloc(len + 1);

    if (macStr) {
      strcpy(macStr, node->valuestring);

      EX_StringToMacAddress(macStr, dest, " ,");

      free(macStr);
    }
  } else if (cJSON_IsArray(node)) {
    load_array_uint8(item, key, dest, 6);
  }
}

int load_MAC_Addr(cJSON *root, uint8_t *macAddrArr) {
  cJSON *mac = cJSON_GetObjectItem(root, "mac");
  if (!mac) {
    return -1;
  }

  /* Assuming parse_mac_field is defined elsewhere */
  parse_mac_field(mac, "primaryMac", macAddrArr);

  return 0;
}

int load_SPI_mode_config(cJSON *root,
                         DP_TSN_PortSpidevInitParams_t *spiParams) {
  cJSON *spi = cJSON_GetObjectItem(root, "spi");
  if (!spi) {
    return -1;
  }

  cJSON *device = cJSON_GetObjectItem(spi, "device");
  if (cJSON_IsString(device) && device->valuestring != NULL) {
    spiParams->pSpiDevice = strdup(device->valuestring);
  }

  cJSON *gpioPin = cJSON_GetObjectItem(spi, "gpioPin");
  if (cJSON_IsString(gpioPin) && gpioPin->valuestring != NULL) {
    spiParams->pGpioPin = strdup(gpioPin->valuestring);
  }

  cJSON *mode = cJSON_GetObjectItem(spi, "mode");
  if (cJSON_IsNumber(mode)) {
    spiParams->eSpiMode = (DP_TSN_PortSpiMode_t)mode->valueint;
  }

  cJSON *speed = cJSON_GetObjectItem(spi, "speed");
  if (cJSON_IsNumber(speed)) {
    spiParams->uiSpeed = (uint32_t)speed->valueint;
  }

  return 0;
}

int32_t load_Eth_Config(cJSON *in_pRoot,
                        DP_TSN_EthInitParams_t *out_pstEthParams) {
  cJSON *pstEth;
  cJSON *pstHostMac;

  if ((in_pRoot == NULL) || (out_pstEthParams == NULL)) {
    return (DP_FAILED);
  }

  pstEth = cJSON_GetObjectItem(in_pRoot, "eth");
  if (pstEth == NULL) {
    return (DP_FAILED);
  }

  pstHostMac = cJSON_GetObjectItem(pstEth, "hostMac");
  if (cJSON_IsString(pstHostMac) && (pstHostMac->valuestring != NULL)) {
    strncpy(out_pstEthParams->szHostMac, pstHostMac->valuestring,
            DP_TSN_MAX_STR_LEN - 1);
    out_pstEthParams->szHostMac[DP_TSN_MAX_STR_LEN - 1] = '\0';
  } else {
    return (DP_FAILED);
  }

  return (DP_SUCCESS);
}

int load_port_config(cJSON *root, DP_TSN_PortInit_t *ports, int maxPorts) {
  cJSON *portsArray;

  if ((root == NULL) || (ports == NULL) || (maxPorts <= 0)) {
    return DP_FAILED;
  }
  portsArray = cJSON_GetObjectItem(root, "ports");

  if (!cJSON_IsArray(portsArray)) {
    return -1;
  }

  int count = cJSON_GetArraySize(portsArray);

  if (count > maxPorts) {
    count = maxPorts;
  }

  for (int i = 0; i < count; i++) {
    cJSON *port = cJSON_GetArrayItem(portsArray, i);
    cJSON *enablePort = cJSON_GetObjectItem(port, "enablePort");
    cJSON *mii = cJSON_GetObjectItem(port, "mii");
    cJSON *polarity = cJSON_GetObjectItem(port, "linkStatusPolarity");
    cJSON *phyType = cJSON_GetObjectItem(port, "phyType");

    if (!cJSON_IsNumber(enablePort) || !cJSON_IsNumber(mii) ||
        !cJSON_IsNumber(polarity) || !cJSON_IsNumber(phyType)) {
      return DP_FAILED;
    }

    ports[i].uiEnablePort = (uint32_t)enablePort->valueint;
    ports[i].eMii = (DP_TSN_MiiMode_t)mii->valueint;
    ports[i].ucLinkStatusPolarity = (uint8_t)polarity->valueint;
    ports[i].ePhyType = (DP_TSN_PhyType_t)phyType->valueint;

    cJSON *clk = cJSON_GetObjectItem(port, "miiClkDelays");
    if (clk) {
      cJSON *rxDelay = cJSON_GetObjectItem(clk, "enableRxDelay");
      cJSON *txDelay = cJSON_GetObjectItem(clk, "enableTxDelay");
      cJSON *selection = cJSON_GetObjectItem(clk, "clkSelection");
      if (!cJSON_IsNumber(rxDelay) || !cJSON_IsNumber(txDelay) ||
          !cJSON_IsNumber(selection)) {
        return DP_FAILED;
      }
      ports[i].stMiiClkDelays.ucEnableRxDelay = (uint8_t)rxDelay->valueint;
      ports[i].stMiiClkDelays.ucEnableTxDelay = (uint8_t)txDelay->valueint;
      ports[i].stMiiClkDelays.ucClkSelection = (uint8_t)selection->valueint;
    }

    cJSON *phy = cJSON_GetObjectItem(port, "phyConfig");
    if (phy) {
      cJSON *pullup = cJSON_GetObjectItem(phy, "phyPullupCtrl");
      cJSON *address = cJSON_GetObjectItem(phy, "phyAddr");
      cJSON *speed = cJSON_GetObjectItem(phy, "speed");
      cJSON *duplex = cJSON_GetObjectItem(phy, "duplexMode");
      cJSON *crossover = cJSON_GetObjectItem(phy, "crossover");
      if (!cJSON_IsNumber(pullup) || !cJSON_IsNumber(address) ||
          !cJSON_IsNumber(speed) || !cJSON_IsNumber(duplex) ||
          !cJSON_IsNumber(crossover)) {
        return DP_FAILED;
      }
      ports[i].stPhyConfig.bAutoNegEnable =
          cJSON_IsTrue(cJSON_GetObjectItem(phy, "autoNegEnable"));
      ports[i].stPhyConfig.ucPhyPullupCtrl = (uint8_t)pullup->valueint;
      ports[i].stPhyConfig.usPhyAddr = (uint16_t)address->valueint;
      ports[i].stPhyConfig.eSpeed = (DP_TSN_PhySpeed_t)speed->valueint;
      ports[i].stPhyConfig.eDuplexMode =
          (DP_TSN_PhyDuplexMode_t)duplex->valueint;
      ports[i].stPhyConfig.eCrossover =
          (DP_TSN_PhyMdiMdixConfig_t)crossover->valueint;
    }
  }

  return 0;
}

int32_t DP_TSN_GetJsonRootConfig(cJSON *in_pRootJson,
                                 S_DP_TSN_Init_t *out_pstConfig) {
  cJSON *pstInterfaceType;

  if ((in_pRootJson == NULL) || (out_pstConfig == NULL)) {
    return (DP_FAILED);
  }

  memset(out_pstConfig, 0, sizeof(S_DP_TSN_Init_t));
  out_pstConfig->ucPortCount = DP_TSN_MAX_PORTS;

  if (load_MAC_Addr(in_pRootJson, out_pstConfig->arrUcPrimaryMac) !=
      DP_SUCCESS) {
    return (DP_FAILED);
  }

  pstInterfaceType = cJSON_GetObjectItem(in_pRootJson, "interfaceType");
  if (cJSON_IsNumber(pstInterfaceType)) {
    out_pstConfig->ucInterfaceFlag = (uint8_t)pstInterfaceType->valueint;
  } else {
    return (DP_FAILED);
  }

  if (out_pstConfig->ucInterfaceFlag == DP_TSN_INTF_SPI) {
    if (load_SPI_mode_config(in_pRootJson, &out_pstConfig->stSpiInitParams) !=
        DP_SUCCESS) {
      return (DP_FAILED);
    }
  } else if (out_pstConfig->ucInterfaceFlag == DP_TSN_INTF_ETH) {
    if (load_Eth_Config(in_pRootJson, &out_pstConfig->stEthInitParams) !=
        DP_SUCCESS) {
      return (DP_FAILED);
    }
  } else {
    return (DP_FAILED);
  }

  if (load_port_config(in_pRootJson, out_pstConfig->arrStInitializePorts,
                       DP_TSN_MAX_PORTS) != DP_SUCCESS) {
    return (DP_FAILED);
  }

  return (DP_SUCCESS);
}

int32_t DP_TSN_GetJsonPTPConfig(cJSON *in_psRoot,
                                S_DP_TSN_PtpConfig *out_psCfg) {
  cJSON *psPtp = NULL;
  cJSON *psInstanceType = NULL;

  if ((in_psRoot == NULL) || (out_psCfg == NULL)) {
    return -1;
  }

  psPtp = cJSON_GetObjectItem(in_psRoot, "ptp");
  if (!cJSON_IsObject(psPtp)) {
    return -1;
  }

  const cJSON *domain = cJSON_GetObjectItem(psPtp, "domainNumber");
  const cJSON *priority1 = cJSON_GetObjectItem(psPtp, "priority1");
  const cJSON *priority2 = cJSON_GetObjectItem(psPtp, "priority2");
  const cJSON *portCount = cJSON_GetObjectItem(psPtp, "numberPtpPorts");
  const cJSON *delay = cJSON_GetObjectItem(psPtp, "delayMechanism");
  if (!cJSON_IsNumber(domain) || !cJSON_IsNumber(priority1) ||
      !cJSON_IsNumber(priority2) || !cJSON_IsNumber(portCount) ||
      !cJSON_IsNumber(delay) || portCount->valuedouble != portCount->valueint ||
      portCount->valueint < 1 ||
      portCount->valueint > DP_TSN_MAX_PORTS) {
    return DP_FAILED;
  }

  out_psCfg->m_ucDomainNumber = (uint8_t)domain->valueint;
  out_psCfg->m_ucPriority1 = (uint8_t)priority1->valueint;
  out_psCfg->m_ucPriority2 = (uint8_t)priority2->valueint;
  out_psCfg->m_usNumberPtpPorts = (uint16_t)portCount->valueint;
  out_psCfg->m_iDelayMechanism = delay->valueint;

  parse_mac_field(psPtp, "switchMac", out_psCfg->m_arrucSwitchMac);

  const cJSON *linkPorts = cJSON_GetObjectItem(psPtp, "linkPortNumber");
  if (!cJSON_IsArray(linkPorts) || cJSON_GetArraySize(linkPorts) < portCount->valueint) {
    return DP_FAILED;
  }
  memset(out_psCfg->m_arrusLinkPortNumber, 0, sizeof(out_psCfg->m_arrusLinkPortNumber));
  for (int i = 0; i < portCount->valueint; ++i) {
    const cJSON *port = cJSON_GetArrayItem(linkPorts, i);
    if (!cJSON_IsNumber(port) || port->valuedouble != port->valueint ||
        port->valueint < 1 || port->valueint > DP_TSN_MAX_PORTS) {
      return DP_FAILED;
    }
    out_psCfg->m_arrusLinkPortNumber[i] = (uint16_t)port->valueint;
  }

  psInstanceType = cJSON_GetObjectItem(psPtp, "instanceType");
  if (psInstanceType != NULL) {
    out_psCfg->m_iInstanceType = psInstanceType->valueint;
  } else {
    out_psCfg->m_iInstanceType = 0;
  }

  return 0;
}

void load_array_uint8(cJSON *item, const char *key, uint8_t *arr_out,
                      int size) {
  cJSON *arr = cJSON_GetObjectItem(item, key);
  if (cJSON_IsArray(arr)) {
    for (int i = 0; i < size; i++) {
      cJSON *val = cJSON_GetArrayItem(arr, i);
      if (val)
        arr_out[i] = (uint8_t)val->valueint;
    }
  }
}


int32_t DP_TSN_GetJsonVlanConfig(cJSON *root, S_DP_TSN_VlanConfig *configs, int *out_count) {
    if (root == NULL || configs == NULL || out_count == NULL) {
        return DP_FAILED;
    }

    cJSON *vlanArray = cJSON_GetObjectItem(root, "vlanConfig");
    if (!cJSON_IsArray(vlanArray)) {
        return DP_FAILED; 
    }

    int count = cJSON_GetArraySize(vlanArray);
    if (count > DP_TSN_MAX_JSON_VLANS) {
        return DP_FAILED;
    }

    for (int i = 0; i < count; i++) {
        const cJSON *item = cJSON_GetArrayItem(vlanArray, i);
        const cJSON *vId = cJSON_GetObjectItem(item, "vlanId");
        if (!cJSON_IsNumber(vId) || vId->valuedouble != vId->valueint ||
            vId->valueint < 1 || vId->valueint > 4094) {
            return DP_FAILED;
        }

        const cJSON *pMap = cJSON_GetObjectItem(item, "portMap");
        long map;
        if (cJSON_IsString(pMap)) {
            char *end;
            errno = 0;
            map = strtol(pMap->valuestring, &end, 0);
            if (errno == ERANGE || end == pMap->valuestring || *end != '\0') {
                return DP_FAILED;
            }
        } else if (cJSON_IsNumber(pMap) && pMap->valuedouble == pMap->valueint) {
            map = pMap->valueint;
        } else {
            return DP_FAILED;
        }
        if (map < 0 || map > 0x0FFF) {
            return DP_FAILED;
        }
        configs[i].m_usVlanId = (uint16_t)vId->valueint;
        configs[i].m_usPortMap = (uint16_t)map;
    }
    
    *out_count = count;
    return DP_SUCCESS;
}


static bool read_json_uint(const cJSON *object, const char *key,
                           uint32_t maximum, uint32_t *value) {
    const cJSON *item = cJSON_GetObjectItem(object, key);
    if (!cJSON_IsNumber(item) || item->valuedouble < 0 || item->valuedouble > maximum) {
        return false;
    }

    *value = (uint32_t)item->valuedouble;
    return item->valuedouble == *value;
}

static bool read_psfp_mac(const cJSON *item, uint8_t address[DP_TSN_MAC_LEN]) {
    char mac[DP_TSN_MAC_LEN * 3];
    if (!cJSON_IsString(item) || strlen(item->valuestring) != sizeof(mac) - 1) {
        return false;
    }

    for (size_t i = 0; i < sizeof(mac) - 1; ++i) {
        unsigned char ch = (unsigned char)item->valuestring[i];
        if (i % 3 == 2 ? ch != ':' : !isxdigit(ch)) {
            return false;
        }
    }
    memcpy(mac, item->valuestring, sizeof(mac));
    return EX_StringToMacAddress(mac, address, ":") == DP_SUCCESS;
}

static bool read_psfp_entry(const cJSON *entry, S_DP_TSN_PSFP_Config_t *config) {
    const cJSON *filter = cJSON_GetObjectItem(entry, "streamFilter");
    const cJSON *stream = cJSON_GetObjectItem(entry, "streamLookup");
    const cJSON *block = cJSON_GetObjectItem(filter, "blockOversizeFrame");
    uint32_t port, maxSdu, priority, gate, meter, vlan, egress;

    if (!cJSON_IsObject(filter) || !cJSON_IsObject(stream) || !cJSON_IsBool(block) ||
        !read_json_uint(filter, "ingressPort", DP_TSN_MAX_PORTS - 1, &port) ||
        !read_json_uint(filter, "priority", 7, &priority) ||
        !read_json_uint(filter, "maxSduSize", UINT32_MAX, &maxSdu) || maxSdu == 0 ||
        !read_json_uint(filter, "streamGateRef", UINT8_MAX, &gate) ||
        !read_json_uint(filter, "flowMeterRef", UINT8_MAX, &meter) ||
        !read_json_uint(stream, "vlanId", 4094, &vlan) ||
        !read_json_uint(stream, "egressPortMap", (1U << DP_TSN_MAX_PORTS) - 1U, &egress) ||
        egress == 0 ||
        !read_psfp_mac(cJSON_GetObjectItem(stream, "destinationMac"), config->stream.m_arrucMacAddress)) {
        return false;
    }

    config->filter = (S_DP_TSN_PSFP_StreamFilterConfig_t){
        .m_ucPort = (uint8_t)port,
        .m_uiPriority = priority,
        .m_uiMaxSduSize = maxSdu,
        .m_ucBlockOversizeFrame = cJSON_IsTrue(block),
        .m_ucStreamGateRef = (uint8_t)gate,
        .m_ucFlowMeterRef = (uint8_t)meter
    };
    config->stream.m_usVlanId = (uint16_t)vlan;
    config->stream.m_ucSourceEntry = 0;
    config->stream.m_ucEgressPortMap = (uint8_t)egress;
    config->stream.m_iReceiveFilterIndex = DP_TSN_STREAM_FILTER_UNUSED;
    return true;
}

int32_t DP_TSN_GetJsonPsfpConfig(const cJSON *root, S_DP_TSN_PSFP_Config_t *configs,
                                size_t *out_count) {
    if (root == NULL || configs == NULL || out_count == NULL) {
        return DP_FAILED;
    }
    *out_count = 0;
    const cJSON *section = cJSON_GetObjectItem(root, "psfp");
    if (section == NULL) {
        return DP_SUCCESS;
    }

    /* Accept the original single filter and lookup object as well as an array. */
    bool single = cJSON_IsObject(section);
    if (!single && !cJSON_IsArray(section)) {
        return DP_FAILED;
    }
    int count = single ? 1 : cJSON_GetArraySize(section);
    if (count > DP_TSN_MAX_JSON_PSFP_FILTERS) {
        return DP_FAILED;
    }

    for (int i = 0; i < count; ++i) {
        const cJSON *entry = single ? section : cJSON_GetArrayItem(section, i);
        if (!read_psfp_entry(entry, &configs[i])) {
            return DP_FAILED;
        }
        const S_DP_TSN_StreamConfig_t *stream = &configs[i].stream;
        for (int previous = 0; previous < i; ++previous) {
            const S_DP_TSN_StreamConfig_t *other = &configs[previous].stream;
            if (stream->m_usVlanId == other->m_usVlanId &&
                memcmp(stream->m_arrucMacAddress, other->m_arrucMacAddress, DP_TSN_MAC_LEN) == 0) {
                return DP_FAILED;
            }
        }
    }

    *out_count = (size_t)count;
    return DP_SUCCESS;
}

int32_t DP_TSN_GetJsonFRERConfig(cJSON *root, S_DP_TSN_FrerConfig *frer,
                                size_t capacity, int *out_FrerCount) {
  cJSON *frerArray = cJSON_GetObjectItem(root, "frer");
  if (!cJSON_IsArray(frerArray) || frer == NULL || out_FrerCount == NULL) {
    return DP_FAILED;
  }

  *out_FrerCount = 0;
  int count = cJSON_GetArraySize(frerArray);
  if (count <= 0 || (size_t)count > capacity) {
    return DP_FAILED;
  }

  for (int i = 0; i < count; i++) {
    cJSON *item = cJSON_GetArrayItem(frerArray, i);
    if (!cJSON_IsObject(item)) {
      return DP_FAILED;
    }

    cJSON *tmp;
    if ((tmp = cJSON_GetObjectItem(item, "nodeType")))
      frer[i].m_uiNodeType = (uint32_t)tmp->valueint;
    if ((tmp = cJSON_GetObjectItem(item, "streamIdType")))
      frer[i].m_uiStreamIdType = (uint32_t)tmp->valueint;
    if ((tmp = cJSON_GetObjectItem(item, "vlan")))
      frer[i].m_usVlan = (uint16_t)tmp->valueint;
    if ((tmp = cJSON_GetObjectItem(item, "vlanUp")))
      frer[i].m_usVlanUp = (uint16_t)tmp->valueint;
    if ((tmp = cJSON_GetObjectItem(item, "sourcePort")))
      frer[i].m_usSourcePort = (uint16_t)tmp->valueint;
    if ((tmp = cJSON_GetObjectItem(item, "destPort")))
      frer[i].m_usDestPort = (uint16_t)tmp->valueint;
    if ((tmp = cJSON_GetObjectItem(item, "nextProtocol")))
      frer[i].m_uiNextProtocol = (uint32_t)tmp->valueint;
    if ((tmp = cJSON_GetObjectItem(item, "msduMaskLength")))
      frer[i].m_usMsduMaskLength = (uint16_t)tmp->valueint;

    cJSON *egress = cJSON_GetObjectItem(item, "egressPortMap");
    if (egress) {
      if (cJSON_IsArray(egress)) {
        uint32_t portMap = 0;
        int numPorts = cJSON_GetArraySize(egress);
        for (int p = 0; p < numPorts; p++) {
          cJSON *portItem = cJSON_GetArrayItem(egress, p);
          if (portItem && cJSON_IsNumber(portItem)) {
            int portNum = portItem->valueint;
            if (portNum >= 0 && portNum <= 5) {
              portMap |=
                  (1 << portNum);
            }
          }
        }
        frer[i].m_uiEgressPortMap = portMap;
      } else if (cJSON_IsNumber(egress)) {
        frer[i].m_uiEgressPortMap = (uint32_t)egress->valueint;
      }
    }

    if ((tmp = cJSON_GetObjectItem(item, "ingressSplitPort")))
      frer[i].m_ucIngressSplitPort = (uint8_t)tmp->valueint;
    if ((tmp = cJSON_GetObjectItem(item, "historyLength")))
      frer[i].m_usHistoryLength = (uint16_t)tmp->valueint;
    if ((tmp = cJSON_GetObjectItem(item, "resetTimeout")))
      frer[i].m_uiResetTimeout = (uint32_t)tmp->valueint;

    cJSON *tns = cJSON_GetObjectItem(item, "takeNoSequence");
    if (tns) {
      if (cJSON_IsBool(tns)) {
        frer[i].m_ucTakeNoSequence = cJSON_IsTrue(tns) ? 1 : 0;
      } else if (cJSON_IsNumber(tns)) {
        frer[i].m_ucTakeNoSequence = (uint8_t)tns->valueint;
      }
    } else {
      frer[i].m_ucTakeNoSequence =
          1; // Default to 1 (accept unsequenced frames to prevent packet drops)
    }

    cJSON *tagObj = cJSON_GetObjectItem(item, "tagged");
    if (tagObj && cJSON_IsNumber(tagObj)) {
      frer[i].m_uiTagged = (uint32_t)tagObj->valueint;
    } else {
      frer[i].m_uiTagged = 1; // Default to tagged
    }

    // Replace `load_array_uint8` for MAC fields with the new helper
    parse_mac_field(item, "sourceMac", frer[i].m_arrucSourceMac);
    parse_mac_field(item, "destMac", frer[i].m_arrucDestMac);
    parse_mac_field(item, "activeDestMacDown",
                    frer[i].m_arrucActiveDestMacDown);
    parse_mac_field(item, "activeDestMacUp", frer[i].m_arrucActiveDestMacUp);
    parse_mac_field(item, "sourceMacMask", frer[i].m_arrucSourceMacMask);
    parse_mac_field(item, "destMacMask", frer[i].m_arrucDestMacMask);

    // IP and MSDU fields can remain using original load_array_uint8
    load_array_uint8(item, "sourceIp", frer[i].m_arrucSourceIp, 4);
    load_array_uint8(item, "destIp", frer[i].m_arrucDestIp, 4);
    load_array_uint8(item, "msduMask", frer[i].m_arrucMsduMask, 4);
    load_array_uint8(item, "msduMatch", frer[i].m_arrucMsduMatch, 4);
  }
  *out_FrerCount = count;
  return DP_SUCCESS;
}

int32_t DP_TSN_GetJsonUniCastMultiCastConfig(cJSON *root,
                                     S_DP_TSN_FRER_UnicastMulticast_Rule *rules,
                                     uint8_t *ruleCount) {
  if (root == NULL || rules == NULL || ruleCount == NULL) {
    return DP_FAILED;
  }

  // Fetch the TopologyRules array from the JSON root
  cJSON *jsonRules = cJSON_GetObjectItemCaseSensitive(root, "TopologyRules");
  if (!cJSON_IsArray(jsonRules)) {
    return DP_FAILED;
  }

  uint8_t count = 0;
  cJSON *rule = NULL;

  // Iterate through the array
  cJSON_ArrayForEach(rule, jsonRules) {
    if (count >= 6) {
      return DP_FAILED;
      break;
    }

    cJSON *sourcePort = cJSON_GetObjectItemCaseSensitive(rule, "sourcePort");
    cJSON *blockedPortMask =
        cJSON_GetObjectItemCaseSensitive(rule, "blockedPortMask");

    if (cJSON_IsNumber(sourcePort) && cJSON_IsString(blockedPortMask)) {
      uint8_t mask = (uint8_t)strtol(blockedPortMask->valuestring, NULL, 16);

      if (mask != 0x00) {
        if (sourcePort->valueint >= 0 && sourcePort->valueint <= 5) {
          rules[count].ucSourcePort = (uint8_t)sourcePort->valueint;
          rules[count].ucBlockedPortMask = mask;
          count++;
        } else {
          return DP_FAILED;
        }
      }
    } else {
      return DP_FAILED;
    }
  }

  *ruleCount = count;
  return 0;
}

int load_preemption_config(cJSON *root, S_DP_TSN_PreemptionConfig_t *configs,
                           int maxPorts) {
  if (root == NULL || configs == NULL || maxPorts <= 0) {
    return DP_FAILED;
  }

  cJSON *preemptArray = cJSON_GetObjectItem(root, "preemption");
  if (!preemptArray) {
    preemptArray = cJSON_GetObjectItem(root, "Preemption");
  }
  if (!cJSON_IsArray(preemptArray)) {
    return DP_FAILED;
  }

  /* Initialize defaults for all ports up to maxPorts */
  for (int i = 0; i < maxPorts; i++) {
    configs[i].m_iPortMac = DP_TSN_macPort0 + i;
    configs[i].m_ucSupport = 0;
    configs[i].m_ucIgnorePeer = 0;
    configs[i].m_ucVerifyPeriod = 10;
    configs[i].m_ucVerifyDisable = 0;
    configs[i].m_ucExpressQueueMask = 0xFF;
    configs[i].m_iMinFragmentSize = 0;
  }

  int count = cJSON_GetArraySize(preemptArray);
  for (int i = 0; i < count; i++) {
    cJSON *item = cJSON_GetArrayItem(preemptArray, i);
    if (!item)
      continue;

    int targetPortIdx = i;
    int portMac = -1;

    cJSON *pNode = cJSON_GetObjectItem(item, "port");
    if (!pNode)
      pNode = cJSON_GetObjectItem(item, "portIndex");

    if (pNode && cJSON_IsNumber(pNode)) {
      int pVal = pNode->valueint;
      if (pVal >= 0 && pVal < maxPorts) {
        targetPortIdx = pVal;
        portMac = DP_TSN_macPort0 + pVal;
      }
    } else {
      cJSON *macNode = cJSON_GetObjectItem(item, "portMac");
      if (!macNode)
        macNode = cJSON_GetObjectItem(item, "m_iPortMac");

      if (macNode && cJSON_IsNumber(macNode)) {
        int mVal = macNode->valueint;
        if (mVal >= DP_TSN_macPort0 && mVal < DP_TSN_macPort0 + maxPorts) {
          targetPortIdx = mVal - DP_TSN_macPort0;
          portMac = mVal;
        } else if (mVal >= 0 && mVal < maxPorts) {
          targetPortIdx = mVal;
          portMac = DP_TSN_macPort0 + mVal;
        }
      } else {
        if (targetPortIdx < maxPorts) {
          portMac = DP_TSN_macPort0 + targetPortIdx;
        }
      }
    }

    if (targetPortIdx < 0 || targetPortIdx >= maxPorts) {
      continue;
    }

    configs[targetPortIdx].m_iPortMac = portMac;

    cJSON *suppNode = cJSON_GetObjectItem(item, "support");
    if (!suppNode)
      suppNode = cJSON_GetObjectItem(item, "m_ucSupport");
    if (suppNode) {
      if (cJSON_IsBool(suppNode)) {
        configs[targetPortIdx].m_ucSupport = cJSON_IsTrue(suppNode) ? 1 : 0;
      } else if (cJSON_IsNumber(suppNode)) {
        configs[targetPortIdx].m_ucSupport = (uint8_t)suppNode->valueint;
      }
    }

    cJSON *ignNode = cJSON_GetObjectItem(item, "ignorePeer");
    if (!ignNode)
      ignNode = cJSON_GetObjectItem(item, "m_ucIgnorePeer");
    if (ignNode) {
      if (cJSON_IsBool(ignNode)) {
        configs[targetPortIdx].m_ucIgnorePeer = cJSON_IsTrue(ignNode) ? 1 : 0;
      } else if (cJSON_IsNumber(ignNode)) {
        configs[targetPortIdx].m_ucIgnorePeer = (uint8_t)ignNode->valueint;
      }
    }

    cJSON *vpNode = cJSON_GetObjectItem(item, "verifyPeriod");
    if (!vpNode)
      vpNode = cJSON_GetObjectItem(item, "m_ucVerifyPeriod");
    if (vpNode && cJSON_IsNumber(vpNode)) {
      configs[targetPortIdx].m_ucVerifyPeriod = (uint8_t)vpNode->valueint;
    }

    cJSON *vdNode = cJSON_GetObjectItem(item, "verifyDisable");
    if (!vdNode)
      vdNode = cJSON_GetObjectItem(item, "m_ucVerifyDisable");
    if (vdNode) {
      if (cJSON_IsBool(vdNode)) {
        configs[targetPortIdx].m_ucVerifyDisable =
            cJSON_IsTrue(vdNode) ? 1 : 0;
      } else if (cJSON_IsNumber(vdNode)) {
        configs[targetPortIdx].m_ucVerifyDisable = (uint8_t)vdNode->valueint;
      }
    }

    cJSON *eqmNode = cJSON_GetObjectItem(item, "expressQueueMask");
    if (!eqmNode)
      eqmNode = cJSON_GetObjectItem(item, "m_ucExpressQueueMask");
    if (eqmNode) {
      if (cJSON_IsString(eqmNode)) {
        configs[targetPortIdx].m_ucExpressQueueMask =
            (uint8_t)strtol(eqmNode->valuestring, NULL, 0);
      } else if (cJSON_IsNumber(eqmNode)) {
        configs[targetPortIdx].m_ucExpressQueueMask =
            (uint8_t)eqmNode->valueint;
      }
    }

    cJSON *mfsNode = cJSON_GetObjectItem(item, "minFragmentSize");
    if (!mfsNode)
      mfsNode = cJSON_GetObjectItem(item, "m_iMinFragmentSize");
    if (mfsNode && cJSON_IsNumber(mfsNode)) {
      int val = mfsNode->valueint;
      if (val == 64)
        val = 0;
      else if (val == 128)
        val = 1;
      else if (val == 192)
        val = 2;
      else if (val == 256)
        val = 3;
      configs[targetPortIdx].m_iMinFragmentSize = val;
    }
  }

  return DP_SUCCESS;
}

int32_t DP_TSN_GetJsonPreemptionConfig(cJSON *root,
                                      S_DP_TSN_PreemptionConfig_t *configs,
                                      int *out_count) {
  if (root == NULL || configs == NULL) {
    return DP_FAILED;
  }

  cJSON *preemptArray = cJSON_GetObjectItem(root, "preemption");
  if (!preemptArray) {
    preemptArray = cJSON_GetObjectItem(root, "Preemption");
  }
  if (!cJSON_IsArray(preemptArray)) {
    return DP_FAILED;
  }

  int ret = load_preemption_config(root, configs, DP_TSN_MAX_PORTS);
  if (ret != DP_SUCCESS) {
    return ret;
  }

  if (out_count != NULL) {
    *out_count = cJSON_GetArraySize(preemptArray);
  }

  return DP_SUCCESS;
}

static int parse_single_sched_gate_entry(cJSON *item,
                                         S_DP_TSN_Sched_Gate_Params_t *config,
                                         int defaultPortIdx, int maxPorts) {
  if (!item || !config) {
    return DP_FAILED;
  }

  int targetPort = defaultPortIdx;
  cJSON *pNode = cJSON_GetObjectItem(item, "port");
  if (!pNode) pNode = cJSON_GetObjectItem(item, "portIndex");
  if (!pNode) pNode = cJSON_GetObjectItem(item, "m_ucPort");
  if (pNode && cJSON_IsNumber(pNode)) {
    int pVal = pNode->valueint;
    if (pVal >= 0 && pVal < maxPorts) {
      targetPort = pVal;
    }
  } else {
    cJSON *macNode = cJSON_GetObjectItem(item, "portMac");
    if (macNode && cJSON_IsNumber(macNode)) {
      int mVal = macNode->valueint;
      if (mVal >= DP_TSN_macPort0 && mVal < DP_TSN_macPort0 + maxPorts) {
        targetPort = mVal - DP_TSN_macPort0;
      }
    }
  }
  config->m_ucPort = (uint8_t)targetPort;

  cJSON *geNode = cJSON_GetObjectItem(item, "gateEnabled");
  if (!geNode) geNode = cJSON_GetObjectItem(item, "gate_enabled");
  if (!geNode) geNode = cJSON_GetObjectItem(item, "m_ucGateEnabled");
  if (geNode) {
    if (cJSON_IsBool(geNode)) {
      config->m_ucGateEnabled = cJSON_IsTrue(geNode) ? 1 : 0;
    } else if (cJSON_IsNumber(geNode)) {
      config->m_ucGateEnabled = (uint8_t)geNode->valueint;
    }
  }

  cJSON *ccNode = cJSON_GetObjectItem(item, "configChange");
  if (!ccNode) ccNode = cJSON_GetObjectItem(item, "config_change");
  if (!ccNode) ccNode = cJSON_GetObjectItem(item, "m_ucConfigChange");
  if (ccNode) {
    if (cJSON_IsBool(ccNode)) {
      config->m_ucConfigChange = cJSON_IsTrue(ccNode) ? 1 : 0;
    } else if (cJSON_IsNumber(ccNode)) {
      config->m_ucConfigChange = (uint8_t)ccNode->valueint;
    }
  }

  cJSON *gbgeNode = cJSON_GetObjectItem(item, "guardBandGateEvent");
  if (!gbgeNode) gbgeNode = cJSON_GetObjectItem(item, "guard_band_gate_event");
  if (!gbgeNode) gbgeNode = cJSON_GetObjectItem(item, "m_ucGuardBandGateEvent");
  if (gbgeNode) {
    if (cJSON_IsBool(gbgeNode)) {
      config->m_ucGuardBandGateEvent = cJSON_IsTrue(gbgeNode) ? 1 : 0;
    } else if (cJSON_IsNumber(gbgeNode)) {
      config->m_ucGuardBandGateEvent = (uint8_t)gbgeNode->valueint;
    }
  }

  cJSON *gbheNode = cJSON_GetObjectItem(item, "guardBandHoldEvent");
  if (!gbheNode) gbheNode = cJSON_GetObjectItem(item, "guard_band_hold_event");
  if (!gbheNode) gbheNode = cJSON_GetObjectItem(item, "m_ucGuardBandHoldEvent");
  if (gbheNode) {
    if (cJSON_IsBool(gbheNode)) {
      config->m_ucGuardBandHoldEvent = cJSON_IsTrue(gbheNode) ? 1 : 0;
    } else if (cJSON_IsNumber(gbheNode)) {
      config->m_ucGuardBandHoldEvent = (uint8_t)gbheNode->valueint;
    }
  }

  cJSON *agsNode = cJSON_GetObjectItem(item, "adminGateStates");
  if (!agsNode) agsNode = cJSON_GetObjectItem(item, "admin_gate_states");
  if (!agsNode) agsNode = cJSON_GetObjectItem(item, "m_ucAdminGateStates");
  if (agsNode) {
    if (cJSON_IsNumber(agsNode)) {
      config->m_ucAdminGateStates = (uint8_t)agsNode->valueint;
    } else if (cJSON_IsString(agsNode) && agsNode->valuestring) {
      config->m_ucAdminGateStates = (uint8_t)strtoul(agsNode->valuestring, NULL, 0);
    }
  }

  /* Cycle Time: can be grouped object or flat fields */
  cJSON *actObj = cJSON_GetObjectItem(item, "adminCycleTime");
  if (!actObj) actObj = cJSON_GetObjectItem(item, "admin_cycle_time");
  if (actObj && cJSON_IsObject(actObj)) {
    cJSON *num = cJSON_GetObjectItem(actObj, "numerator");
    if (num && cJSON_IsNumber(num)) config->m_uiAdminCycleTimeNumerator = (uint32_t)num->valueint;
    cJSON *den = cJSON_GetObjectItem(actObj, "denominator");
    if (den && cJSON_IsNumber(den)) config->m_uiAdminCycleTimeDenominator = (uint32_t)den->valueint;
  }
  cJSON *numNode = cJSON_GetObjectItem(item, "adminCycleTimeNumerator");
  if (!numNode) numNode = cJSON_GetObjectItem(item, "admin_cycle_time_numerator");
  if (!numNode) numNode = cJSON_GetObjectItem(item, "m_uiAdminCycleTimeNumerator");
  if (numNode && cJSON_IsNumber(numNode)) {
    config->m_uiAdminCycleTimeNumerator = (uint32_t)numNode->valueint;
  }

  cJSON *denNode = cJSON_GetObjectItem(item, "adminCycleTimeDenominator");
  if (!denNode) denNode = cJSON_GetObjectItem(item, "admin_cycle_time_denominator");
  if (!denNode) denNode = cJSON_GetObjectItem(item, "m_uiAdminCycleTimeDenominator");
  if (denNode && cJSON_IsNumber(denNode)) {
    config->m_uiAdminCycleTimeDenominator = (uint32_t)denNode->valueint;
  }

  cJSON *extNode = cJSON_GetObjectItem(item, "adminCycleTimeExtension");
  if (!extNode) extNode = cJSON_GetObjectItem(item, "admin_cycle_time_extension");
  if (!extNode) extNode = cJSON_GetObjectItem(item, "m_uiAdminCycleTimeExtension");
  if (extNode && cJSON_IsNumber(extNode)) {
    config->m_uiAdminCycleTimeExtension = (uint32_t)extNode->valueint;
  }

  /* Base Time: can be grouped object or flat fields */
  cJSON *abtObj = cJSON_GetObjectItem(item, "adminBaseTime");
  if (!abtObj) abtObj = cJSON_GetObjectItem(item, "admin_base_time");
  if (abtObj && cJSON_IsObject(abtObj)) {
    cJSON *sec = cJSON_GetObjectItem(abtObj, "seconds");
    if (sec) {
      if (cJSON_IsNumber(sec)) config->m_ullAdminBaseTimeSeconds = (uint64_t)sec->valuedouble;
      else if (cJSON_IsString(sec) && sec->valuestring) config->m_ullAdminBaseTimeSeconds = strtoull(sec->valuestring, NULL, 0);
    }
    cJSON *nsec = cJSON_GetObjectItem(abtObj, "nanoseconds");
    if (nsec && cJSON_IsNumber(nsec)) config->m_uiAdminBaseTimeNanoseconds = (uint32_t)nsec->valueint;
  }
  cJSON *btsNode = cJSON_GetObjectItem(item, "adminBaseTimeSeconds");
  if (!btsNode) btsNode = cJSON_GetObjectItem(item, "admin_base_time_seconds");
  if (!btsNode) btsNode = cJSON_GetObjectItem(item, "m_ullAdminBaseTimeSeconds");
  if (btsNode) {
    if (cJSON_IsNumber(btsNode)) {
      config->m_ullAdminBaseTimeSeconds = (uint64_t)btsNode->valuedouble;
    } else if (cJSON_IsString(btsNode) && btsNode->valuestring) {
      config->m_ullAdminBaseTimeSeconds = strtoull(btsNode->valuestring, NULL, 0);
    }
  }

  cJSON *btnNode = cJSON_GetObjectItem(item, "adminBaseTimeNanoseconds");
  if (!btnNode) btnNode = cJSON_GetObjectItem(item, "admin_base_time_nanoseconds");
  if (!btnNode) btnNode = cJSON_GetObjectItem(item, "m_uiAdminBaseTimeNanoseconds");
  if (btnNode && cJSON_IsNumber(btnNode)) {
    config->m_uiAdminBaseTimeNanoseconds = (uint32_t)btnNode->valueint;
  }

  /* Control List */
  cJSON *clArray = cJSON_GetObjectItem(item, "controlList");
  if (!clArray) clArray = cJSON_GetObjectItem(item, "adminControlList");
  if (!clArray) clArray = cJSON_GetObjectItem(item, "control_list");
  if (!clArray) clArray = cJSON_GetObjectItem(item, "admin_control_list");
  if (!clArray) clArray = cJSON_GetObjectItem(item, "m_arrControlList");
  if (clArray && cJSON_IsArray(clArray)) {
    int clSize = cJSON_GetArraySize(clArray);
    if (clSize > DP_TSN_SCHED_MAX_GATE_CONTROL_ENTRIES) {
      clSize = DP_TSN_SCHED_MAX_GATE_CONTROL_ENTRIES;
    }
    config->m_ucControlListLength = (uint8_t)clSize;

    for (int j = 0; j < clSize; j++) {
      cJSON *entry = cJSON_GetArrayItem(clArray, j);
      if (!entry) continue;

      cJSON *opNode = cJSON_GetObjectItem(entry, "operationName");
      if (!opNode) opNode = cJSON_GetObjectItem(entry, "operation_name");
      if (!opNode) opNode = cJSON_GetObjectItem(entry, "m_eOperationName");
      if (!opNode) opNode = cJSON_GetObjectItem(entry, "operation");
      if (opNode) {
        if (cJSON_IsNumber(opNode)) {
          config->m_arrControlList[j].m_eOperationName = (DP_TSN_Sched_Op_Name_t)opNode->valueint;
        } else if (cJSON_IsString(opNode) && opNode->valuestring) {
          if (strstr(opNode->valuestring, "RELEASE") != NULL) {
            config->m_arrControlList[j].m_eOperationName = DP_TSN_SCHED_SET_AND_RELEASE_MAC;
          } else if (strstr(opNode->valuestring, "HOLD") != NULL) {
            config->m_arrControlList[j].m_eOperationName = DP_TSN_SCHED_SET_AND_HOLD_MAC;
          } else {
            config->m_arrControlList[j].m_eOperationName = DP_TSN_SCHED_SET_GATE_STATES;
          }
        }
      } else {
        config->m_arrControlList[j].m_eOperationName = DP_TSN_SCHED_SET_GATE_STATES;
      }

      cJSON *tiNode = cJSON_GetObjectItem(entry, "timeIntervalValue");
      if (!tiNode) tiNode = cJSON_GetObjectItem(entry, "time_interval_value");
      if (!tiNode) tiNode = cJSON_GetObjectItem(entry, "m_uiTimeIntervalValue");
      if (!tiNode) tiNode = cJSON_GetObjectItem(entry, "timeInterval");
      if (!tiNode) tiNode = cJSON_GetObjectItem(entry, "interval");
      if (tiNode && cJSON_IsNumber(tiNode)) {
        config->m_arrControlList[j].m_uiTimeIntervalValue = (uint32_t)tiNode->valueint;
      }

      cJSON *gsNode = cJSON_GetObjectItem(entry, "gateStateValue");
      if (!gsNode) gsNode = cJSON_GetObjectItem(entry, "gate_state_value");
      if (!gsNode) gsNode = cJSON_GetObjectItem(entry, "m_ucGateStateValue");
      if (!gsNode) gsNode = cJSON_GetObjectItem(entry, "gateState");
      if (!gsNode) gsNode = cJSON_GetObjectItem(entry, "gateStates");
      if (gsNode) {
        if (cJSON_IsNumber(gsNode)) {
          config->m_arrControlList[j].m_ucGateStateValue = (uint8_t)gsNode->valueint;
        } else if (cJSON_IsString(gsNode) && gsNode->valuestring) {
          config->m_arrControlList[j].m_ucGateStateValue = (uint8_t)strtoul(gsNode->valuestring, NULL, 0);
        }
      }
    }
  }

  return DP_SUCCESS;
}

static cJSON *find_sched_gate_config(cJSON *root) {
  cJSON *node = cJSON_GetObjectItem(root, "scheduledTraffic");
  if (!node) node = cJSON_GetObjectItem(root, "scheduled_traffic");
  if (!node) node = cJSON_GetObjectItem(root, "schedGateParams");
  if (!node) node = cJSON_GetObjectItem(root, "sched");
  if (!node) node = cJSON_GetObjectItem(root, "qbv");
  if (!node && (cJSON_GetObjectItem(root, "controlList") ||
                cJSON_GetObjectItem(root, "adminControlList") ||
                cJSON_GetObjectItem(root, "gateEnabled"))) {
    node = root;
  }
  return node;
}

static int load_sched_gate_ports(cJSON *schedNode,
                                 S_DP_TSN_Sched_Gate_Params_t *configs,
                                 int maxPorts, uint8_t *portMask) {
  if (configs == NULL || maxPorts <= 0) {
    return DP_FAILED;
  }

  /* Initialize defaults for all ports up to maxPorts */
  for (int i = 0; i < maxPorts; i++) {
    memset(&configs[i], 0, sizeof(S_DP_TSN_Sched_Gate_Params_t));
    configs[i].m_ucPort = (uint8_t)i;
    configs[i].m_ucGateEnabled = 1;
    configs[i].m_ucConfigChange = 1;
    configs[i].m_ucAdminGateStates = 255;
    configs[i].m_uiAdminCycleTimeNumerator = 1;
    configs[i].m_uiAdminCycleTimeDenominator = 2000;
  }

  if (cJSON_IsArray(schedNode)) {
    int count = cJSON_GetArraySize(schedNode);
    for (int i = 0; i < count; i++) {
      cJSON *item = cJSON_GetArrayItem(schedNode, i);
      if (!item) continue;

      int targetPortIdx = i;
      cJSON *pNode = cJSON_GetObjectItem(item, "port");
      if (!pNode) pNode = cJSON_GetObjectItem(item, "portIndex");
      if (!pNode) pNode = cJSON_GetObjectItem(item, "m_ucPort");
      if (pNode && cJSON_IsNumber(pNode)) {
        int pVal = pNode->valueint;
        if (pVal >= 0 && pVal < maxPorts) {
          targetPortIdx = pVal;
        }
      } else {
        cJSON *macNode = cJSON_GetObjectItem(item, "portMac");
        if (macNode && cJSON_IsNumber(macNode)) {
          int mVal = macNode->valueint;
          if (mVal >= DP_TSN_macPort0 && mVal < DP_TSN_macPort0 + maxPorts) {
            targetPortIdx = mVal - DP_TSN_macPort0;
          }
        }
      }

      if (targetPortIdx >= 0 && targetPortIdx < maxPorts) {
        parse_single_sched_gate_entry(item, &configs[targetPortIdx], targetPortIdx, maxPorts);
        if (portMask != NULL)
          *portMask |= (uint8_t)(1U << targetPortIdx);
      }
    }
    return DP_SUCCESS;
  } else if (cJSON_IsObject(schedNode)) {
    int result = parse_single_sched_gate_entry(schedNode, &configs[0], 0, maxPorts);
    if (result == DP_SUCCESS && portMask != NULL) {
      uint8_t port = configs[0].m_ucPort;
      configs[port] = configs[0];
      *portMask = (uint8_t)(1U << port);
    }
    return result;
  }

  return DP_FAILED;
}

int load_sched_gate_config(cJSON *root, S_DP_TSN_Sched_Gate_Params_t *configs,
                           int maxPorts) {
  if (root == NULL) {
    return DP_FAILED;
  }
  return load_sched_gate_ports(find_sched_gate_config(root), configs, maxPorts, NULL);
}

int32_t DP_TSN_LoadJsonSchedGatePorts(cJSON *root,
                                     S_DP_TSN_Sched_Gate_Params_t *configs,
                                     uint8_t *out_portMask) {
  if (root == NULL || configs == NULL || out_portMask == NULL) {
    return DP_FAILED;
  }

  *out_portMask = 0;
  cJSON *node = find_sched_gate_config(root);
  if (node == NULL) {
    return DP_SUCCESS;
  }
  return load_sched_gate_ports(node, configs, DP_TSN_MAX_PORTS, out_portMask);
}

int32_t DP_TSN_GetJsonSchedGateConfig(cJSON *root,
                                      S_DP_TSN_Sched_Gate_Params_t *configs,
                                      int *out_count) {
  if (root == NULL || configs == NULL) {
    return DP_FAILED;
  }

  cJSON *schedNode = cJSON_GetObjectItem(root, "scheduledTraffic");
  if (!schedNode) schedNode = cJSON_GetObjectItem(root, "scheduled_traffic");
  if (!schedNode) schedNode = cJSON_GetObjectItem(root, "schedGateParams");
  if (!schedNode) schedNode = cJSON_GetObjectItem(root, "sched");
  if (!schedNode) schedNode = cJSON_GetObjectItem(root, "qbv");

  if (!schedNode && !(cJSON_GetObjectItem(root, "controlList") ||
                      cJSON_GetObjectItem(root, "adminControlList") ||
                      cJSON_GetObjectItem(root, "gateEnabled"))) {
    return DP_FAILED;
  }

  int ret = load_sched_gate_config(root, configs, DP_TSN_MAX_PORTS);
  if (ret != DP_SUCCESS) {
    return ret;
  }

  if (out_count != NULL) {
    if (schedNode && cJSON_IsArray(schedNode)) {
      *out_count = cJSON_GetArraySize(schedNode);
    } else {
      *out_count = 1;
    }
  }

  return DP_SUCCESS;
}

int32_t DP_TSN_GetJsonSchedGateParams(cJSON *root,
                                      S_DP_TSN_Sched_Gate_Params_t *out_pstGateParams) {
  if (root == NULL || out_pstGateParams == NULL) {
    return DP_FAILED;
  }

  cJSON *schedNode = cJSON_GetObjectItem(root, "scheduledTraffic");
  if (!schedNode) schedNode = cJSON_GetObjectItem(root, "scheduled_traffic");
  if (!schedNode) schedNode = cJSON_GetObjectItem(root, "schedGateParams");
  if (!schedNode) schedNode = cJSON_GetObjectItem(root, "sched");
  if (!schedNode) schedNode = cJSON_GetObjectItem(root, "qbv");

  cJSON *target = schedNode ? schedNode : root;
  if (cJSON_IsArray(target)) {
    target = cJSON_GetArrayItem(target, 0);
  }

  if (!target) {
    return DP_FAILED;
  }

  memset(out_pstGateParams, 0, sizeof(S_DP_TSN_Sched_Gate_Params_t));
  out_pstGateParams->m_ucGateEnabled = 1;
  out_pstGateParams->m_ucConfigChange = 1;
  out_pstGateParams->m_ucAdminGateStates = 255;
  out_pstGateParams->m_uiAdminCycleTimeNumerator = 1;
  out_pstGateParams->m_uiAdminCycleTimeDenominator = 2000;

  return parse_single_sched_gate_entry(target, out_pstGateParams, 0, DP_TSN_MAX_PORTS);
}

static int EX_StringToMacAddress(char *macString_p, uint8_t *mac_p,
                                char *delimiter_p)
{
  int i, errno;
  char *token, *endPtr;
  token = strtok(macString_p, delimiter_p);

  for (i = 0; i < DP_TSN_MAC_LEN; ++i) {
    errno = 0;
    endPtr = NULL;
    if (token == NULL) {
      return (DP_TSN_PARAM_ERROR);
    }
    mac_p[i] = strtol(token, &endPtr, 16);

    if ((token == endPtr) || (errno != 0)) {
      return (DP_TSN_PARAM_ERROR);
    }

    token = strtok(NULL, delimiter_p);
  }

  return (DP_TSN_OK);
}
