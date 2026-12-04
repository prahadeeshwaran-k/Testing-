#include "SES_ptp_config.h"

int32_t sesConfigurePtpClock(PtpConfig_t *config)
{
    int32_t rv = 0;
    uint32_t instanceIndex;
    TSN_ptp_default_ds_t default_ds;
    TSN_ptp_port_ds_t port_ds;
    TSN_ptp_timestamp_correction_port_ds_t ds_p;
    int16_t rxDelay_p = 0;
    int16_t txDelay_p = 0;

    /* 1. Initialize PTP Stack */
    if (SES_OK != SES_PtpStart()) {
        //printf("PTP initialization failed !!\n");
        return SES_ERROR ;
    }

    /* 2. Initialize Instance parameters */
    TSN_ptp_init_instance_ds_t init_s = {
        .clock_identity = {
            config->switchMac[0], config->switchMac[1], config->switchMac[2],
            config->switchMac[3], config->switchMac[4], config->switchMac[5],
            0x00, 0x00
        },
        .clock_number = 0,
        .domain_number = config->domainNumber
    };

    /* 3. Special handling: Initialize CMLDS for Relay or P2P delay mechanism */
    if (config->instanceType == TSN_ptp_instance_type_ptp_relay || 
        config->delayMechanism == TSN_ptp_delay_mechanism_p2p) 
    {
        TSN_ptp_init_cmlds_ds_t initDs = {
            .clock_identity = {
                config->switchMac[0], config->switchMac[1], config->switchMac[2],
                config->switchMac[3], config->switchMac[4], config->switchMac[5],
                0xff, 0xff
            }
        };
        SES_PtpInitCmlds(&initDs);
    }

    /* 4. Create the PTP Instance */
    rv = SES_PtpCreatePtpInstance(config->instanceType, config->numberPtpPorts, 
                                  config->linkPortNumber, &init_s, &instanceIndex);
    if (rv != SES_OK) {
        //printf("Failed to create PTP Instance: %d\n", rv);
        return SES_ERROR;
    }

    /* 5. Initialize Default Data set */
    SES_PtpGetDefaultDs(instanceIndex, &default_ds);
    default_ds.instance_type = config->instanceType;
    default_ds.instance_enable = 1;
    
    // Apply priorities for Clocks that participate in BMCA
    if (config->instanceType != TSN_ptp_instance_type_e2e_tc) {
        default_ds.priority1 = config->priority1;
        default_ds.priority2 = config->priority2;
    }
    
    if (config->instanceType == TSN_ptp_instance_type_ptp_relay) {
        default_ds.gm_capable = 0;
    }

    SES_PtpSetDefaultDs(instanceIndex, &default_ds);

    /* 6. Configure Ports */
    for (int p = 0; p < config->numberPtpPorts; p++) {
        SES_PtpGetPortDs(instanceIndex, p, &port_ds);
        port_ds.delay_mechanism = config->delayMechanism;
        port_ds.port_enable = 1;
        SES_PtpSetPortDs(instanceIndex, p, &port_ds);

        // Apply physical PHY latency correction
        if (SES_GetPhyDelays(config->linkPortNumber[p], &rxDelay_p, &txDelay_p) == SES_OK) {
            ds_p.egress_latency = txDelay_p;
            ds_p.ingress_latency = rxDelay_p;
            SES_PtpSetTimestampCorrectionPortDs(instanceIndex, p, &ds_p);
        }
    }
    return SES_OK;
}
