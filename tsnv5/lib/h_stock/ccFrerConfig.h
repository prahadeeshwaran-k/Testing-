
#ifndef CC_FRER_CONFIG_H
#define CC_FRER_CONFIG_H

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <inttypes.h>

#include <string.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include "../h/ccFrer.h"
#include "../h/ccPortInterface.h"
#include "../h/ccInterfaceManagement.h"
#include "../h/ccCodes.h"
#include "../h/ccSwitch.h"
#include "../h/ccPortApi.h"
#include "ccDebug.h"



#define CC_PORT_0 0
#define CC_PORT_1 1
#define CC_PORT_2 2
#define CC_PORT_3 3
#define CC_PORT_4 4
#define CC_PORT_5 5
#define CC_PORTMAP_PORT_0 1
#define CC_PORTMAP_PORT_1 2
#define CC_PORTMAP_PORT_2 4
#define CC_PORTMAP_PORT_3 8
#define CC_PORTMAP_PORT_4 16
#define CC_PORTMAP_PORT_5 32
int32_t configure_adin6310_1_talker(int32_t *frerTableIndex);
int32_t configure_adin6310_2_listener(int32_t *listenerFrerTableIndex);
#endif /* CC_FRER_CONFIG_H */