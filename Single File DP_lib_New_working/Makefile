SHELL := /bin/bash
.ONESHELL:

TOOLCHAIN_ENV ?= /opt/fsl-qoriq/2.0/environment-setup-ppc64e6500-fsl-linux
CC = $${CC:-gcc}
BUILD_DIR := build
BIN_DIR := bin
LIB_DIR := ADIN_lib

TSN_LIB := $(BIN_DIR)/libtsn.so
SWITCH_MENU_APP := $(BIN_DIR)/switch-menu
TAS_ATP_APP := $(BIN_DIR)/tas-atp-switch

CFLAGS ?=
CFLAGS += -std=gnu99 -Wall -pedantic -fno-common -pthread -DSIGNATURE_TYPE_PRODUCTION= -DSPIDEV=1 -fPIC
LDFLAGS ?=
LDLIBS += -lpthread -lm -lrt

DEBUG ?= 0
64BIT ?= 1
ifeq ($(DEBUG),1)
CFLAGS += -ggdb -fno-omit-frame-pointer -Wextra -DDEBUG
else
CFLAGS += -O2 -fno-omit-frame-pointer
endif
ifeq ($(64BIT),0)
CFLAGS += -m32
LDFLAGS += -m32
endif

INCLUDES := -IDP_TSN_inc \
            -IADIN_lib/ses-proxy-srv/inc \
            -IADIN_lib/ses-route-srv/inc \
            -IADIN_lib/ses-tsn-api-srv/inc \
            -IADIN_lib/smp-stk/inc \
            -IADIN_lib/tsn-model-srv/inc \
            -IADIN_lib/ses-linux-port-srv/inc

TSN_SRCS := $(wildcard $(LIB_DIR)/*/src/*.c) \
            $(wildcard $(LIB_DIR)/ses-linux-port-srv/src/common/*.c) \
            $(wildcard $(LIB_DIR)/ses-linux-port-srv/src/spi/SES_PORT_SPIDEV_interface.c) \
            $(wildcard DP_TSN_src/*.c)

TSN_OBJS := $(patsubst %.c,$(BUILD_DIR)/%.o,$(TSN_SRCS))

.PHONY: all clean print-config switch-menu tas-atp
all: print-config $(TSN_LIB) $(SWITCH_MENU_APP)

switch-menu: $(SWITCH_MENU_APP)

tas-atp: $(TAS_ATP_APP)

print-config:
	@echo "Toolchain environment: $(TOOLCHAIN_ENV)"
	@echo "Object directory:      $(BUILD_DIR)/"
	@echo "Artifact directory:    $(BIN_DIR)/"

$(BUILD_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	@if [ -n "$(TOOLCHAIN_ENV)" ] && [ -f "$(TOOLCHAIN_ENV)" ]; then source "$(TOOLCHAIN_ENV)"; fi
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

$(TSN_LIB): $(TSN_OBJS) | $(BIN_DIR)
	@if [ -n "$(TOOLCHAIN_ENV)" ] && [ -f "$(TOOLCHAIN_ENV)" ]; then source "$(TOOLCHAIN_ENV)"; fi
	$(CC) -shared $(LDFLAGS) -o $@ $(TSN_OBJS) $(LDLIBS)

$(SWITCH_MENU_APP): $(BUILD_DIR)/main.o $(TSN_LIB)
	@if [ -n "$(TOOLCHAIN_ENV)" ] && [ -f "$(TOOLCHAIN_ENV)" ]; then source "$(TOOLCHAIN_ENV)"; fi
	$(CC) $(LDFLAGS) -o $@ $< -L$(BIN_DIR) -ltsn -Wl,-rpath,'$$ORIGIN' $(LDLIBS)

$(TAS_ATP_APP): app_src/DP_XMC_6003_Main_App.c app_inc/DP_XMC_6003_Tas_Atp.h app_inc/DP_XMC_6003_Tas8.h $(TSN_LIB)
	@if [ -n "$(TOOLCHAIN_ENV)" ] && [ -f "$(TOOLCHAIN_ENV)" ]; then source "$(TOOLCHAIN_ENV)"; fi
	$(CC) $(CFLAGS) $(INCLUDES) -Iapp_inc -DDP_XMC_TAS_ATP_ONLY $(LDFLAGS) \
		-o $@ $< -L$(BIN_DIR) -ltsn -Wl,-rpath,'$$ORIGIN' $(LDLIBS)

$(BIN_DIR):
	mkdir -p $@

clean:
	rm -rf $(BUILD_DIR) $(BIN_DIR)
