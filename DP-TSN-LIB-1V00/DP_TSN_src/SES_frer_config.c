/*
 * Copyright (c) 2024 - 2026 Analog Devices, Inc. All Rights Reserved.
 *
 * This software is proprietary and confidential to Analog Devices, Inc.
 * and its licensors.
 */

#include "SES_frer_config.h"

/* Helper to normalize 0-based port index (0..5) to SES_mac_t (SES_macPort0..SES_macPort5) */
static inline SES_mac_t frer_normalize_port_mac(uint8_t port) {
    if (port <= 5) {
        return (SES_mac_t)(SES_macPort0 + port);
    }
    return (SES_mac_t)port;
}

int32_t configure_adin6310_frer_node(FrerConfig_t *config, int32_t *frerTableIndex) 
{
    if (config == NULL) {
        return SES_PARAM_ERROR;
    }

    int32_t rv = 0;
    
    TSN_ieee802Dot1cbFrer_t frerParams;
    TSN_ieee802Dot1cbStream_t streamParams;
    TSN_ieee802Dot1cbMaskAndMatch_t maskMatchParams;
    
    memset(&frerParams, 0, sizeof(TSN_ieee802Dot1cbFrer_t));
    memset(&streamParams, 0, sizeof(TSN_ieee802Dot1cbStream_t));
    memset(&maskMatchParams, 0, sizeof(TSN_ieee802Dot1cbMaskAndMatch_t));

    // 1. Configure VLAN Forwarding Mode (Learn & Forward on all ports)
    if (config->vlan > 0) {
        rv = SES_SetVlanMode(config->vlan, 0x0FFF);
        if (rv != SES_OK && rv != SES_PORT_OK) {
            printf("Warning: SES_SetVlanMode failed for VLAN %u: %d\n", config->vlan, rv);
        }
    }
    if (config->streamIdType == TSN_dmacVlan && config->vlanUp > 0) {
        rv = SES_SetVlanMode(config->vlanUp, 0x0FFF);
        if (rv != SES_OK && rv != SES_PORT_OK) {
            printf("Warning: SES_SetVlanMode failed for VLAN %u: %d\n", config->vlanUp, rv);
        }
    }
    
    // 2. Map Stream Identification Types with Little-Endian wire encoding for PPC
    TSN_vlanTagIdentificationType_t tagType = (config->tagged > 0)
        ? (TSN_vlanTagIdentificationType_t)config->tagged
        : TSN_tagged;

    streamParams.TSN_streamIdentity.identificationType = (TSN_streamIdFunction_t)htole32(config->streamIdType);
    
    switch (config->streamIdType) {
        
        case TSN_nullStream:
            streamParams.TSN_streamIdentity.TSN_parameters.TSN_nullStreamIdentification.TSN_identificationTtype.typeNumber =
                (TSN_streamIdFunction_t)htole32(TSN_nullStream);
            memcpy(streamParams.TSN_streamIdentity.TSN_parameters.TSN_nullStreamIdentification.destinationMac, config->destMac, 6);
            streamParams.TSN_streamIdentity.TSN_parameters.TSN_nullStreamIdentification.tagged =
                (TSN_vlanTagIdentificationType_t)htole32(tagType);
            streamParams.TSN_streamIdentity.TSN_parameters.TSN_nullStreamIdentification.vlan = htole16(config->vlan);
            break;

        case TSN_smacVlan:
            streamParams.TSN_streamIdentity.TSN_parameters.TSN_smacVlanStreamIdentification.TSN_identificationTtype.typeNumber =
                (TSN_streamIdFunction_t)htole32(TSN_smacVlan);
            memcpy(streamParams.TSN_streamIdentity.TSN_parameters.TSN_smacVlanStreamIdentification.sourceMac, config->sourceMac, 6);
            streamParams.TSN_streamIdentity.TSN_parameters.TSN_smacVlanStreamIdentification.tagged =
                (TSN_vlanTagIdentificationType_t)htole32(tagType);
            streamParams.TSN_streamIdentity.TSN_parameters.TSN_smacVlanStreamIdentification.vlan = htole16(config->vlan);
            break;

        case TSN_dmacVlan:
            streamParams.TSN_streamIdentity.TSN_parameters.TSN_dmacVlanStreamIdentification.TSN_identificationTtype.typeNumber =
                (TSN_streamIdFunction_t)htole32(TSN_dmacVlan);
            memcpy(streamParams.TSN_streamIdentity.TSN_parameters.TSN_dmacVlanStreamIdentification.TSN_down.destinationMac, config->activeDestMacDown, 6);
            memcpy(streamParams.TSN_streamIdentity.TSN_parameters.TSN_dmacVlanStreamIdentification.TSN_up.destinationMac, config->activeDestMacUp, 6);
            streamParams.TSN_streamIdentity.TSN_parameters.TSN_dmacVlanStreamIdentification.TSN_down.tagged =
                (TSN_vlanTagIdentificationType_t)htole32(tagType);
            streamParams.TSN_streamIdentity.TSN_parameters.TSN_dmacVlanStreamIdentification.TSN_up.tagged =
                (TSN_vlanTagIdentificationType_t)htole32(tagType);
            streamParams.TSN_streamIdentity.TSN_parameters.TSN_dmacVlanStreamIdentification.TSN_down.vlan = htole16(config->vlan);
            streamParams.TSN_streamIdentity.TSN_parameters.TSN_dmacVlanStreamIdentification.TSN_up.vlan = htole16(config->vlanUp);
            streamParams.TSN_streamIdentity.TSN_parameters.TSN_dmacVlanStreamIdentification.TSN_up.priority = 1;
            break;

        case TSN_ip:
            streamParams.TSN_streamIdentity.TSN_parameters.TSN_ipStreamIdentification.TSN_identificationTtype.typeNumber =
                (TSN_streamIdFunction_t)htole32(TSN_ip);
            memcpy(streamParams.TSN_streamIdentity.TSN_parameters.TSN_ipStreamIdentification.destinationMac, config->destMac, 6);
            streamParams.TSN_streamIdentity.TSN_parameters.TSN_ipStreamIdentification.tagged =
                (TSN_vlanTagIdentificationType_t)htole32(tagType);
            streamParams.TSN_streamIdentity.TSN_parameters.TSN_ipStreamIdentification.vlan = htole16(config->vlan);
            for (int i = 0; i < 4; i++) {
                streamParams.TSN_streamIdentity.TSN_parameters.TSN_ipStreamIdentification.ipSource.TSN_ipv4Address[i] = config->sourceIp[i];
                streamParams.TSN_streamIdentity.TSN_parameters.TSN_ipStreamIdentification.ipDestination.TSN_ipv4Address[i] = config->destIp[i];
            }
            streamParams.TSN_streamIdentity.TSN_parameters.TSN_ipStreamIdentification.dscp = 0x00;
            streamParams.TSN_streamIdentity.TSN_parameters.TSN_ipStreamIdentification.nextProtocol =
                (TSN_nextProtocol_t)htole32(config->nextProtocol);
            streamParams.TSN_streamIdentity.TSN_parameters.TSN_ipStreamIdentification.sourcePort = htole16(config->sourcePort);
            streamParams.TSN_streamIdentity.TSN_parameters.TSN_ipStreamIdentification.destinationPort = htole16(config->destPort);
            streamParams.TSN_streamIdentity.TSN_parameters.TSN_ipStreamIdentification.ipv4 = true;
            break;

        case TSN_maskAndMatch:
            streamParams.TSN_streamIdentity.TSN_parameters.TSN_maskAndMatchIdentification.TSN_identificationTtype.typeNumber =
                (TSN_streamIdFunction_t)htole32(TSN_maskAndMatch);
            memcpy(streamParams.TSN_streamIdentity.TSN_parameters.TSN_maskAndMatchIdentification.sourceMacMask, config->sourceMacMask, 6);
            memcpy(streamParams.TSN_streamIdentity.TSN_parameters.TSN_maskAndMatchIdentification.destinationMacMask, config->destMacMask, 6);
            memcpy(streamParams.TSN_streamIdentity.TSN_parameters.TSN_maskAndMatchIdentification.sourceMacMatch, config->sourceMac, 6);
            memcpy(streamParams.TSN_streamIdentity.TSN_parameters.TSN_maskAndMatchIdentification.destinationMacMatch, config->destMac, 6);
            streamParams.TSN_streamIdentity.TSN_parameters.TSN_maskAndMatchIdentification.msduMaskLength = htole16(config->msduMaskLength);
            
            for (int i = 0; i < 4; i++) {
                maskMatchParams.msduMask[i] = config->msduMask[i];
                maskMatchParams.msduMatch[i] = config->msduMatch[i];
            }
            break;
            
        default:
            return SES_PARAM_ERROR;
    }

    // 3. Hardware Egress Mapping (Common to all roles)
    streamParams.portMap = (uint8_t)config->egressPortMap;
    streamParams.TSN_HardwareTableIndices.dynTblIdx[0] = -1;
    streamParams.TSN_HardwareTableIndices.dynTblIdx[1] = -1;
    streamParams.TSN_HardwareTableIndices.exTblruleId = -1;
    streamParams.useStreamtable = false;
    streamParams.usedCnt = 0;

    // Reset Table Indices for FRER parameters
    frerParams.TSN_HardwareTableIndices.individualRecoveryTblIdx = 0xFF;
    frerParams.TSN_HardwareTableIndices.sequenceGenerationTblIdx = 0xFF;
    frerParams.TSN_HardwareTableIndices.sequenceRecoveryTblIdx = 0xFF;
    frerParams.TSN_HardwareTableIndices.txTransformTblIdx = 0xFF;

    // 4. Apply Talker, Listener, or Relay Logic
    if (config->nodeType == FRER_NODE_TALKER) 
    {
        frerParams.TSN_sequenceGeneration.reset = false;
        frerParams.TSN_sequenceRecovery.individualRecovery = false;
        frerParams.TSN_streamSplit.port = config->ingressSplitPort; // Ingress port

        rv = SES_FrerConfigureTalkerProxyForStream(&frerParams, &streamParams, &maskMatchParams);
        if ((rv == SES_PORT_OK || rv == SES_OK) && frerTableIndex != NULL) {
            *frerTableIndex = (int32_t)frerParams.TSN_HardwareTableIndices.sequenceGenerationTblIdx;
        }
    } 
    else if (config->nodeType == FRER_NODE_LISTENER) 
    {
        uint16_t histLen = config->historyLength > 0 ? config->historyLength : 5;
        uint32_t timeout = config->resetTimeout > 0 ? config->resetTimeout : 0xFFFF;

        frerParams.TSN_sequenceRecovery.algorithm = (TSN_seqRcvyAlgorithm_t)htole32(TSN_vector); 
        frerParams.TSN_sequenceRecovery.historyLength = htole32(histLen); 
        frerParams.TSN_sequenceRecovery.resetTimeout = htole32(timeout);
        frerParams.TSN_sequenceRecovery.takeNoSequence = config->takeNoSequence ? true : false;
        frerParams.TSN_sequenceRecovery.individualRecovery = false;
        frerParams.TSN_streamSplit.port = 0xFF; // Disable stream splitting for listener

        rv = SES_FrerConfigureListenerProxyForStream(&frerParams, &streamParams, &maskMatchParams);
        if ((rv == SES_PORT_OK || rv == SES_OK) && frerTableIndex != NULL) {
            *frerTableIndex = (int32_t)frerParams.TSN_HardwareTableIndices.sequenceRecoveryTblIdx;
        }
    }
    else if (config->nodeType == FRER_NODE_RELAY)
    {
        uint16_t histLen = config->historyLength > 0 ? config->historyLength : 5;
        uint32_t timeout = config->resetTimeout > 0 ? config->resetTimeout : 0xFFFF;

        frerParams.TSN_sequenceRecovery.algorithm = (TSN_seqRcvyAlgorithm_t)htole32(TSN_vector); 
        frerParams.TSN_sequenceRecovery.historyLength = htole32(histLen); 
        frerParams.TSN_sequenceRecovery.resetTimeout = htole32(timeout);
        frerParams.TSN_sequenceRecovery.takeNoSequence = config->takeNoSequence ? true : false;
        frerParams.TSN_sequenceRecovery.individualRecovery = false;
        frerParams.TSN_streamSplit.port = 0xFF; // Set to 0xFF for listener/relay operation
        frerParams.TagOperation = (TSN_relayOperation_t)htole32(TSN_relayRemoveTag);

        rv = SES_FrerConfigureRelaySystemForStream(&frerParams, &streamParams, &maskMatchParams);
        if ((rv == SES_PORT_OK || rv == SES_OK) && frerTableIndex != NULL) {
            *frerTableIndex = (int32_t)frerParams.TSN_HardwareTableIndices.sequenceRecoveryTblIdx;
        }
    }

    return rv;
}


int32_t EX_ConfigureDynamicLoopPrevention(LoopProtectionRule_t *rules, uint8_t ruleCount)
{
    int32_t rv = SES_PORT_OK;
    uint8_t portMap;
    bool sendToAe;
    bool cutThrough;
    uint8_t lookupDone;
    uint8_t txFilter;
    bool txFilterValid;
    uint8_t rxFilter;
    bool rxFilterValid;

    if (rules == NULL || ruleCount == 0) {
        return SES_PARAM_ERROR;
    }

    for (uint8_t i = 0; i < ruleCount; i++) {
        SES_mac_t currentPort = frer_normalize_port_mac(rules[i].sourcePort);
        uint8_t blockMask = rules[i].blockedPortMask;

        // Apply to Unicast miss return (9 parameters in current driver API)
        rv = SES_GetUnicastMissReturn(currentPort, &portMap, &sendToAe, &cutThrough, &lookupDone,
                                      &txFilter, &txFilterValid, &rxFilter, &rxFilterValid);
        if (rv == SES_PORT_OK || rv == SES_OK) {
            portMap = portMap & ~(blockMask); // Clear the bits for the blocked ports
            rv = SES_SetUnicastMissReturn(currentPort, portMap, sendToAe, cutThrough, lookupDone,
                                          txFilter, txFilterValid, rxFilter, rxFilterValid);
            if (rv != SES_PORT_OK && rv != SES_OK) {
                printf("Error setting Unicast miss return for port %d (rv=%d)\n", (int)currentPort, rv);
                return rv; 
            }
        } else {
            printf("Error getting Unicast miss return for port %d (rv=%d)\n", (int)currentPort, rv);
            return rv;
        }

        // Apply to Multicast miss return (9 parameters in current driver API)
        rv = SES_GetMulticastMissReturn(currentPort, &portMap, &sendToAe, &cutThrough, &lookupDone,
                                        &txFilter, &txFilterValid, &rxFilter, &rxFilterValid);
        if (rv == SES_PORT_OK || rv == SES_OK) {
            portMap = portMap & ~(blockMask); // Clear the bits for the blocked ports
            rv = SES_SetMulticastMissReturn(currentPort, portMap, sendToAe, cutThrough, lookupDone,
                                            txFilter, txFilterValid, rxFilter, rxFilterValid);
            if (rv != SES_PORT_OK && rv != SES_OK) {
                printf("Error setting Multicast miss return for port %d (rv=%d)\n", (int)currentPort, rv);
                return rv; 
            }
        } else {
            printf("Error getting Multicast miss return for port %d (rv=%d)\n", (int)currentPort, rv);
            return rv;
        }
    }

    printf("Dynamic Loop Protection Applied for %u rules.\n", (unsigned int)ruleCount);
    return SES_PORT_OK;
}

