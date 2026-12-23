/*
 * Copyright (c) 2026 Clearcom All Rights Reserved.
 *
 * This software is proprietary and confidential to Clearcom
 * and its licensors.
 */

#include "../h_stock/ccFrerConfig.h"
#include "../h/ccVlan.h"
#include "../h/ccMstp.h"

/**
 * @brief  Configures ADIN6310_1 to act as a Talker Proxy for FRER.
 * * This function identifies an incoming data stream on Port 1, tags it 
 * with a sequence number, and replicates it across redundant links 
 * (Ports 4 and 5). It also initializes MSTP and excludes the 
 * operational VLAN to prevent spanning tree loop blocking.
 *
 * @param  frerTableIndex Pointer to store the hardware table index 
 * assigned by the switch for sequence generation.
 * @return int32_t        CC_PORT_OK (0) on success, or a negative error code.
 */
int32_t configure_adin6310_1_talker(int32_t *frerTableIndex) {
    int32_t rv = 0;
    
    // Target MAC address of the receiver (am62p_2)
    uint8_t destinationMAC[6] = { 0xC0, 0xD6, 0x0A, 0xF9, 0x6A, 0xD8 };

    TSN_ieee802Dot1cbFrer_t frerParameters;
    TSN_ieee802Dot1cbStream_t streamParameters;
    TSN_ieee802Dot1cbMaskAndMatch_t maskAndMatchParameters;

    // Clear all configuration structures to zero
    memset(&frerParameters, 0, sizeof(TSN_ieee802Dot1cbFrer_t));
    memset(&streamParameters, 0, sizeof(TSN_ieee802Dot1cbStream_t));
    memset(&maskAndMatchParameters, 0, sizeof(TSN_ieee802Dot1cbMaskAndMatch_t));

    /* --- VLAN & MSTP Configuration --- */
    rv = CCSetVlanMode(100, 0xFFF);
    if (rv < CC_PORT_OK) {
        printf("CC_SetVlanMode Error :: %d\n", rv);
    }

    // Initialize the Multiple Spanning Tree Protocol (MSTP) stack
    rv = CCMstpStart();
    if (rv == CC_PORT_OK) {
        // Prevent MSTP from blocking our active FRER redundant ports
        rv = CCMstpExcludeVlanFromSpanningTree(100);
        printf("MSTP Started and VLAN 100 Excluded :: %d\n", rv);
    } else {
        printf("CC_MstpStart Error :: %d\n", rv);
    }

    /* 1. Identify the Stream */
    streamParameters.TSN_streamIdentity.identificationType = TSN_nullStream;
    for (int i = 0; i < 6; i++) {
        streamParameters.TSN_streamIdentity.TSN_parameters.TSN_nullStreamIdentification.destinationMac[i] = destinationMAC[i];
    }
    streamParameters.TSN_streamIdentity.TSN_parameters.TSN_nullStreamIdentification.vlan = 100;

    /* 2. Configure Egress replication */
    // Split the stream out to Ports 4 and 5 for redundancy
    streamParameters.portMap = CC_PORTMAP_PORT_4 | CC_PORTMAP_PORT_5; 
    streamParameters.TSN_HardwareTableIndices.dynTblIdx[0] = -1;
    streamParameters.TSN_HardwareTableIndices.dynTblIdx[1] = -1;
    streamParameters.TSN_HardwareTableIndices.exTblruleId = -1;
    streamParameters.useStreamtable = false;
    streamParameters.usedCnt = 0;

    /* 3. Configure FRER Talker/Split */
    frerParameters.TSN_sequenceGeneration.reset = false;
    frerParameters.TSN_sequenceRecovery.individualRecovery = false;
    
    // Set Ingress port where the single stream enters from the processor
    frerParameters.TSN_streamSplit.port = CC_PORT_1; 

    // Leave indices as -1 so the switch auto-assigns hardware table slots
    frerParameters.TSN_HardwareTableIndices.individualRecoveryTblIdx = -1;
    frerParameters.TSN_HardwareTableIndices.sequenceGenerationTblIdx = -1;
    frerParameters.TSN_HardwareTableIndices.sequenceRecoveryTblIdx = -1;
    frerParameters.TSN_HardwareTableIndices.txTransformTblIdx = -1;

    // Apply the configuration to the hardware
    rv = CCFrerConfigureTalkerProxyForStream(&frerParameters, &streamParameters, &maskAndMatchParameters);
    printf("ADIN6310_1 Talker Proxy Configured :: %d\n\r", rv);
    
    // Save the assigned table index for runtime monitoring
    if (rv == CC_PORT_OK) {
        *frerTableIndex = frerParameters.TSN_HardwareTableIndices.sequenceGenerationTblIdx;
    }
    
    return rv;
}

/**
 * @brief  Configures ADIN6310_2 to act as a Listener Proxy for FRER.
 * * This function identifies redundant FRER streams arriving on 
 * multiple ports, recovers the sequence numbers to eliminate 
 * duplicate frames, and forwards a single continuous stream to Port 1.
 *
 * @param  listenerFrerTableIndex Pointer to store the hardware table index 
 * assigned by the switch for sequence recovery.
 * @return int32_t                CC_PORT_OK (0) on success, or a negative error code.
 */
int32_t configure_adin6310_2_listener(int32_t *listenerFrerTableIndex) {
    int32_t rv = 0;

    // Target MAC address of the receiver (am62p_2)
    uint8_t destinationMAC[6] = { 0xC0, 0xD6, 0x0A, 0xF9, 0x6A, 0xD8 };
    
    TSN_ieee802Dot1cbFrer_t frerParameters;
    TSN_ieee802Dot1cbStream_t streamParameters;
    TSN_ieee802Dot1cbMaskAndMatch_t maskAndMatchParameters;

    // Clear all configuration structures to zero
    memset(&frerParameters, 0, sizeof(TSN_ieee802Dot1cbFrer_t));
    memset(&streamParameters, 0, sizeof(TSN_ieee802Dot1cbStream_t));
    memset(&maskAndMatchParameters, 0, sizeof(TSN_ieee802Dot1cbMaskAndMatch_t));

    /* --- VLAN & MSTP Configuration --- */
    rv = CCSetVlanMode(100, 0xFFF);
    if (rv < CC_PORT_OK) {
        printf("CC_SetVlanMode Error :: %d\n", rv);
    }

    // Initialize the Multiple Spanning Tree Protocol (MSTP) stack
    rv = CCMstpStart();
    if (rv == CC_PORT_OK) {
        // Prevent MSTP from blocking our active FRER redundant ports
        rv = CCMstpExcludeVlanFromSpanningTree(100);
        printf("MSTP Started and VLAN 100 Excluded :: %d\n", rv);
    } else {
        printf("CC_MstpStart Error :: %d\n", rv);
    }
    
    /* 1. Identify the Stream */
    streamParameters.TSN_streamIdentity.identificationType = TSN_nullStream;
    for (int i = 0; i < 6; i++) {
        streamParameters.TSN_streamIdentity.TSN_parameters.TSN_nullStreamIdentification.destinationMac[i] = destinationMAC[i];
    }
    streamParameters.TSN_streamIdentity.TSN_parameters.TSN_nullStreamIdentification.vlan = 100;

    /* 2. Configure Egress */
    // Send the recovered, single stream down to the processor on Port 1
    streamParameters.portMap = CC_PORTMAP_PORT_1; 
    streamParameters.TSN_HardwareTableIndices.dynTblIdx[0] = -1;
    streamParameters.TSN_HardwareTableIndices.dynTblIdx[1] = -1;
    streamParameters.TSN_HardwareTableIndices.exTblruleId = -1;
    streamParameters.useStreamtable = false;

    /* 3. Configure FRER Sequence Recovery */
    frerParameters.TSN_sequenceRecovery.algorithm = TSN_vector;
    frerParameters.TSN_sequenceRecovery.historyLength = 5; 
    frerParameters.TSN_sequenceRecovery.resetTimeout = 0xffff;
    frerParameters.TSN_sequenceRecovery.takeNoSequence = false;
    frerParameters.TSN_sequenceRecovery.individualRecovery = false;

    // Leave indices as -1 so the switch auto-assigns hardware table slots
    frerParameters.TSN_HardwareTableIndices.individualRecoveryTblIdx = -1;
    frerParameters.TSN_HardwareTableIndices.sequenceGenerationTblIdx = -1;
    frerParameters.TSN_HardwareTableIndices.sequenceRecoveryTblIdx = -1;
    frerParameters.TSN_HardwareTableIndices.txTransformTblIdx = -1;

    // Apply the configuration to the hardware
    rv = CCFrerConfigureListenerProxyForStream(&frerParameters, &streamParameters, &maskAndMatchParameters);
    printf("ADIN6310_2 Listener Proxy Configured :: %d\n\r", rv);
    
    // Save the assigned table index for runtime monitoring
    if (rv == CC_PORT_OK) {
        *listenerFrerTableIndex = frerParameters.TSN_HardwareTableIndices.sequenceRecoveryTblIdx;
    }
    
    return rv;
}

/*
In the IEEE 802.1CB standard for Frame Replication and Elimination for Reliability (FRER), there are several defined methods to identify a stream. Your ADIN6310/ADIN3310 switch firmware supports these standard types.

Here is the complete list of stream identification methods, along with the packet header fields they use to recognize the stream:
1. Null Stream Identification (TSN_nullStream)

    How it works: Identifies a stream passively without modifying the frame.

    Matching Parameters: * Destination MAC Address: Exact match required.

        VLAN ID: Exact match required.

    Note: This is the most common approach and the one you used in your Talker/Listener code.

2. Source MAC and VLAN Stream Identification (TSN_smacVlan)

    How it works: Similar to Null Stream, but uses the source instead of the destination.

    Matching Parameters:

        Source MAC Address: Exact match required.

        VLAN ID: Exact match required.

3. Active Destination MAC and VLAN Stream Identification (TSN_activeMacVlan)

    How it works: This is an "active" identification method. When a packet enters the Talker switch, the switch actively replaces the original Destination MAC and/or VLAN ID with a newly specified multicast MAC/VLAN for the redundant network. The Listener switch then translates it back.

    Matching Parameters (for translation):

        Original Destination MAC & VLAN ID.

        Active (Replacement) Destination MAC & VLAN ID.

4. IP Stream Identification (TSN_ip)

    How it works: Looks deeper into the packet past the Layer 2 Ethernet headers to identify streams based on Layer 3 (Network) and Layer 4 (Transport) parameters.

    Matching Parameters:

        Source IP Address (IPv4 or IPv6)

        Destination IP Address (IPv4 or IPv6)

        DSCP (Differentiated Services Code Point)

        Protocol (e.g., UDP or TCP)

        Source / Destination Ports

5. Mask-and-Match Stream Identification (TSN_maskAndMatch)

    How it works: The most flexible, low-level identification method. It allows you to specify exact byte offsets within the raw Ethernet frame payload and apply a bitmask to match highly specific, custom parameters.

    Matching Parameters:

        Byte offset index.

        Bitmask applied to those bytes.

        Expected matched value.

    Note: In your previous code, you passed a TSN_ieee802Dot1cbMaskAndMatch_t struct with a null/cleared configuration, which effectively disabled this since you were using TSN_nullStream.
*/
