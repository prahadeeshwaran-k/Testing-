#include "../h_stock/ccPtpConfig.h"

/* Configure Transparent Clock using a Configuration Struct */
void CCTransparentClock1588E2E(CC_ptpConfig_t *config)
{

    int32_t rv = 0;
    uint32_t instanceIndex;
    TSN_ptp_default_ds_t default_ds;
    TSN_ptp_port_ds_t port_ds;
    TSN_ptp_timestamp_correction_port_ds_t ds_p;
    int16_t rxDelay_p = 0;
    int16_t txDelay_p = 0;

    /* Initialize PTP Stack */
    if (CC_OK != CCPtpStart())
    {
        printf("PTP initialization failed !!\n");
        return;
    }

    /* Initialize PTP Instance and its parameters */
    TSN_ptp_init_instance_ds_t init_s = {
        .clock_identity = {
            config->switchMac[0], config->switchMac[1], config->switchMac[2],
            config->switchMac[3], config->switchMac[4], config->switchMac[5],
            0x00, 0x00},
        .clock_number = 0,
        .domain_number = config->domainNumber};

    // Create the E2E Transparent Clock Instance
    rv = CCPtpCreatePtpInstance(TSN_ptp_instance_type_e2e_tc, config->numberPtpPorts, config->linkPortNumber, &init_s, &instanceIndex);
    if (rv != CC_OK)
    {
        printf("Failed to create PTP Instance: %d\n", rv);
        return;
    }

    /* Initialize Default Data set */
    rv = CCPtpGetDefaultDs(instanceIndex, &default_ds);
    default_ds.instance_type = TSN_ptp_instance_type_e2e_tc;
    default_ds.instance_enable = 1;
    rv = CCPtpSetDefaultDs(instanceIndex, &default_ds);
    printf("CC_PtpSetDefaultDs - %d\n", rv);

    /* Per port PTP instance configuration */
    // Loop dynamically based on the number of ports passed in the struct
    for (uint16_t p = 0; p < config->numberPtpPorts; p++)
    {

        rv = CCPtpGetPortDs(instanceIndex, p, &port_ds);
        port_ds.delay_mechanism = config->delayMechanism;
        port_ds.port_enable = 1;

        printf("CC_PtpSetPortDs for Physical Port %d :: %d\n", config->linkPortNumber[p], CCPtpSetPortDs(instanceIndex, p, &port_ds));

        /* To configure the ingress and egress latency (PHY delay values). Read from the specific linkPortNumber */
        printf("Reading Phy Delays for Port %d :: %d\n", config->linkPortNumber[p], CCGetPhyDelays(config->linkPortNumber[p], &rxDelay_p, &txDelay_p));

        ds_p.egress_latency = txDelay_p;
        ds_p.ingress_latency = rxDelay_p;

        printf("Set PTP time stamp correction :: %d\n", CCPtpSetTimestampCorrectionPortDs(instanceIndex, p, &ds_p));

        // Reset delays for the next iteration
        rxDelay_p = 0;
        txDelay_p = 0;
    }
}

/* Configure Ordinary clock */
void CCOrdinaryClock1588GM(CC_ptpConfig_t *config)
{

    int32_t rv = 0;
    uint32_t instanceIndex;
    TSN_ptp_default_ds_t default_ds;
    TSN_ptp_timestamp_correction_port_ds_t ds_p;
    int16_t rxDelay_p = 0;
    int16_t txDelay_p = 0;

    /* Initialize PTP Stack */
    if (CC_OK != CCPtpStart())
    {
        printf("PTP initialization failed !!\n");
        return;
    }

    /* Initialize Instance and its parameters */
    TSN_ptp_init_instance_ds_t init_s = {
        .clock_identity = {
            config->switchMac[0], config->switchMac[1], config->switchMac[2],
            config->switchMac[3], config->switchMac[4], config->switchMac[5],
            0x00, 0x00},
        .clock_number = 0,
        .domain_number = config->domainNumber};

    rv = CCPtpCreatePtpInstance(TSN_ptp_instance_type_oc, config->numberPtpPorts, config->linkPortNumber, &init_s, &instanceIndex);

    /* Initialize Default Data set */
    rv = CCPtpGetDefaultDs(instanceIndex, &default_ds);
    default_ds.instance_type = TSN_ptp_instance_type_oc;
    default_ds.instance_enable = 1;

    /* Utilize Priority to make SES as GM, Lower value, higher priority */
    default_ds.priority1 = config->priority1;
    default_ds.priority2 = config->priority2;
    rv = CCPtpSetDefaultDs(instanceIndex, &default_ds);
    printf("CC_PtpSetDefaultDs - %d\n", rv);

    /* PTP port data set Configuration */
    TSN_ptp_port_ds_t port_ds;

    for (uint16_t p = 0; p < config->numberPtpPorts; p++)
    {
        rv = CCPtpGetPortDs(instanceIndex, p, &port_ds);
        port_ds.delay_mechanism = config->delayMechanism;
        port_ds.port_enable = 1;

        printf("CC_PtpSetPortDs for Port %d :: %d\n", p, CCPtpSetPortDs(instanceIndex, p, &port_ds));

        printf("Reading Phy Delays for Link Port %d :: %d\n", config->linkPortNumber[p], CCGetPhyDelays(config->linkPortNumber[p], &rxDelay_p, &txDelay_p));

        ds_p.egress_latency = txDelay_p;
        ds_p.ingress_latency = rxDelay_p;
        printf("Set PTP time stamp correction :: %d\n", CCPtpSetTimestampCorrectionPortDs(instanceIndex, p, &ds_p));

        rxDelay_p = 0;
        txDelay_p = 0;
    }
}

/* Configure Boundary clock */
void CCBoundaryClock1588(CC_ptpConfig_t *config)
{

    int32_t rv = 0;
    uint32_t instanceIndex;
    TSN_ptp_default_ds_t default_ds;
    TSN_ptp_timestamp_correction_port_ds_t ds_p;
    int16_t rxDelay_p = 0;
    int16_t txDelay_p = 0;

    /* Initialize PTP Stack */
    if (CC_OK != CCPtpStart())
    {
        printf("PTP initialization failed !!\n");
        return;
    }

    /* Initialize Instance and its parameters */
    TSN_ptp_init_instance_ds_t init_s = {
        .clock_identity = {
            config->switchMac[0], config->switchMac[1], config->switchMac[2],
            config->switchMac[3], config->switchMac[4], config->switchMac[5],
            0x00, 0x00},
        .clock_number = 0,
        .domain_number = config->domainNumber};

    rv = CCPtpCreatePtpInstance(TSN_ptp_instance_type_bc, config->numberPtpPorts, config->linkPortNumber, &init_s, &instanceIndex);

    /* Initialize Default Data set */
    rv = CCPtpGetDefaultDs(instanceIndex, &default_ds);
    default_ds.instance_type = TSN_ptp_instance_type_bc;
    default_ds.instance_enable = 1;
    default_ds.priority1 = config->priority1;
    default_ds.priority2 = config->priority2;
    rv = CCPtpSetDefaultDs(instanceIndex, &default_ds);
    printf("CC_PtpSetDefaultDs - %d\n", rv);

    /* PTP port data set Configuration */
    TSN_ptp_port_ds_t port_ds;

    /* Per port PTP instance configuration */
    for (uint16_t p = 0; p < config->numberPtpPorts; p++)
    {
        rv = CCPtpGetPortDs(instanceIndex, p, &port_ds);
        port_ds.delay_mechanism = config->delayMechanism;
        port_ds.port_enable = 1;

        printf("CC_PtpSetPortDs for Port :: %d and rv :: %d\n", p, CCPtpSetPortDs(instanceIndex, p, &port_ds));

        /* To configure the ingress and egress latency(PHY delay values). This must also be called once per port. */
        printf("Reading Phy Delays for Link Port %d :: %d\n", config->linkPortNumber[p], CCGetPhyDelays(config->linkPortNumber[p], &rxDelay_p, &txDelay_p));

        ds_p.egress_latency = txDelay_p;
        ds_p.ingress_latency = rxDelay_p;

        printf("Set PTP time stamp correction :: %d\n", CCPtpSetTimestampCorrectionPortDs(instanceIndex, p, &ds_p));

        rxDelay_p = 0;
        txDelay_p = 0;
    }
}

/* Configure IEEE 802.1AS (gPTP) Time-Aware System / PTP Relay */
void CCPtpInstance802_1AS(CC_ptpConfig_t *config)
{
    if (CC_OK == CCPtpStart())
    {

        /* Configure CMLDS, Clock identity */
        TSN_ptp_init_cmlds_ds_t initDs = {
            .clock_identity = {
                config->switchMac[0], config->switchMac[1], config->switchMac[2], 
                config->switchMac[3], config->switchMac[4], config->switchMac[5], 
                0xff, 0xff
            }
        };
        printf("CC_PtpInitCmlds :: %d\n", CCPtpInitCmlds(&initDs));

        /* Create instance with provided ports */
        TSN_ptp_instance_type_t instanceType = TSN_ptp_instance_type_ptp_relay;
        //TSN_ptp_instance_type_t instanceType = TSN_ptp_instance_type_bc;
        
        /* initDs_p parameters:: clock_identity, clock_number, domain_number */
        TSN_ptp_init_instance_ds_t initDs_p = {
            .clock_identity = {
                config->switchMac[0], config->switchMac[1], config->switchMac[2], 
                config->switchMac[3], config->switchMac[4], config->switchMac[5], 
                0x00, 0x00
            }, 
            .clock_number = 0, 
            .domain_number = config->domainNumber
        };
        
        uint32_t instanceIndex; // Capture the actual created instance index
        
        printf("Create PTP instance ADIN6310 status :: %d\n", CCPtpCreatePtpInstance(instanceType,
                                        config->numberPtpPorts, config->linkPortNumber, &initDs_p, &instanceIndex));

        /* Initialize default_ds */
        TSN_ptp_default_ds_t default_ds;
        TSN_ptp_port_ds_t port_ds;
        TSN_ptp_timestamp_correction_port_ds_t ts_corr;
        int16_t rxDelay, txDelay;

        printf("CC_PtpGetDefaultDs - %d\n", CCPtpGetDefaultDs(instanceIndex, &default_ds));
        default_ds.instance_enable = 1;
        default_ds.gm_capable = 0; // Typically 0 for a standard Relay, unless acting as GM
        default_ds.priority1 = config->priority1;
        default_ds.priority2 = config->priority2;
        printf("CC_PtpSetDefaultDs - %d\n", CCPtpSetDefaultDs(instanceIndex, &default_ds));

        /* Enable Instance PTP Ports with delay mechanism */
        printf("Configuring %d PTP Ports...\n", config->numberPtpPorts);
        for (uint16_t p = 0; p < config->numberPtpPorts; p++)
        {
            printf("CC_PtpGetPortDs for Port %d :: %d\n", p, CCPtpGetPortDs(instanceIndex, p, &port_ds));
            
            port_ds.delay_mechanism = config->delayMechanism; 
            port_ds.port_enable = 1;
            
            printf("Set Port DS for Port :: %d :: %d\n", p, CCPtpSetPortDs(instanceIndex, p, &port_ds));
#if 1
            /* Fetch physical delays for timestamp correction (Critical for 802.1AS precision) */
            if (CCGetPhyDelays(config->linkPortNumber[p], &rxDelay, &txDelay) == CC_OK) {
                ts_corr.ingress_latency = rxDelay;
                ts_corr.egress_latency = txDelay;
                CCPtpSetTimestampCorrectionPortDs(instanceIndex, p, &ts_corr);
            }
#endif
        }
    }
}
