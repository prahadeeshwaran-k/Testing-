#include "SES_preemption_config.h"

int32_t sesSetPreemptionConfiguration(PreemptionConfig* configs) {
    int32_t total_rv = 0;

    for (int32_t i = 0; i < 6; i++) {
        int32_t rv = 0;
        SES_mac_t mac = (SES_mac_t)configs[i].portmac;

        rv |= SES_PREEMPT_SetSupport(mac, (bool)configs[i].support);
        rv |= SES_PREEMPT_SetIgnorePeer(mac, (bool)configs[i].ignorepeer);
        rv |= SES_PREEMPT_SetMinFragmentSize(mac, configs[i].minfragmentsize);
        rv |= SES_PREEMPT_SetVerifyPeriod(mac, configs[i].verifyperiod);
        rv |= SES_PREEMPT_SetVerifyDisable(mac, (bool)configs[i].verifydisable);
        rv |= SES_PREEMPT_SetExpressQueueMask(mac, configs[i].expressqueuemask);

        total_rv |= rv;
    }

    total_rv |= SES_PREEMPT_ProcessSettings();

    return total_rv;
}


int32_t sesDisablePreemption(SES_mac_t port) {
	int32_t rv = SES_ERROR; 

	rv |= SES_PREEMPT_SetSupport(port, false); 
	rv |= SES_PREEMPT_ProcessSettings();

    return rv;
}