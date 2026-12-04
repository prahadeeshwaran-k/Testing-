SHELL := /bin/bash
.ONESHELL:

PLATFORM      := arm64
TOOLCHAIN_ENV ?= /opt/ti-processor-sdk-linux-am62pxx-evm-11.01.05.03/linux-devkit/environment-setup-aarch64-oe-linux
CC            ?= aarch64-oe-linux-gcc

# Isolated directories for ARM64
BUILD_DIR     := build/$(PLATFORM)
BIN_DIR       := bin/$(PLATFORM)
LIB_DIR       := ADIN_lib_arm64_lin

TSN_LIB       := $(BIN_DIR)/libtsn.so

# Includes ARM64 specific flags (-DENABLE_MESSAGE_TAP) + -fPIC for shared library (.so)
CFLAGS        ?=
CFLAGS        += -std=gnu99 -Wall -pedantic -fno-common -pthread -DSIGNATURE_TYPE_PRODUCTION -DSPIDEV=1 -DENABLE_MESSAGE_TAP -fPIC
LDFLAGS       ?=
LDLIBS        += -lpcap -lgpiod -lpthread -lm

DEBUG ?= 0
64BIT ?= 1
ifeq ($(DEBUG), 1)
    CFLAGS += -ggdb -fno-omit-frame-pointer -Wextra -DDEBUG
else
    CFLAGS += -O2 -fno-omit-frame-pointer
endif

ifeq ($(64BIT), 0)
    CFLAGS  += -m32
    LDFLAGS += -m32
endif

# Dynamic LIB_DIR + Common DP_TSN_inc
INCLUDES := -IDP_TSN_inc \
            -I$(LIB_DIR)/ses-proxy-srv/inc \
            -I$(LIB_DIR)/ses-route-srv/inc \
            -I$(LIB_DIR)/ses-tsn-api-srv/inc \
            -I$(LIB_DIR)/smp-stk/inc \
            -I$(LIB_DIR)/tsn-model-srv/inc \
            -I$(LIB_DIR)/ses-linux-port-srv/inc

# Platform ADIN_lib sources (including eth) + Common DP_TSN_src
TSN_SRCS := $(wildcard $(LIB_DIR)/*/src/*.c) \
            $(wildcard $(LIB_DIR)/ses-linux-port-srv/src/common/*.c) \
            $(wildcard $(LIB_DIR)/ses-linux-port-srv/src/eth/*.c) \
            $(wildcard $(LIB_DIR)/ses-linux-port-srv/src/spi/SES_PORT_SPIDEV_interface.c) \
            $(wildcard DP_TSN_src/*.c)

TSN_OBJS := $(patsubst %.c,$(BUILD_DIR)/%.o,$(TSN_SRCS))

.PHONY: all clean print-config
all: print-config $(TSN_LIB)

print-config:
	@echo "========================================="
	@echo " Building Platform : $(PLATFORM)"
	@echo " Source Library    : $(LIB_DIR)"
	@echo " Compiler          : $(CC)"
	@echo " Output Artifact   : $(TSN_LIB)"
	@echo "========================================="

$(BUILD_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	@if [ -n "$(TOOLCHAIN_ENV)" ] && [ -f "$(TOOLCHAIN_ENV)" ]; then source "$(TOOLCHAIN_ENV)"; fi
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

$(TSN_LIB): $(TSN_OBJS) | $(BIN_DIR)
	@if [ -n "$(TOOLCHAIN_ENV)" ] && [ -f "$(TOOLCHAIN_ENV)" ]; then source "$(TOOLCHAIN_ENV)"; fi
	$(CC) -shared $(LDFLAGS) -o $@ $(TSN_OBJS) $(LDLIBS)

$(BIN_DIR):
	mkdir -p $@

clean:
	rm -rf $(BUILD_DIR) $(BIN_DIR)