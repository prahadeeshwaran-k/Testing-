SHELL := /bin/bash

include mk/parallel.mk
.ONESHELL:

PLATFORM      := arm64
TOOLCHAIN_ENV ?= /home/prahadees/Ti/linux-devkit/environment-setup-aarch64-oe-linux

# The plain driver does not have the target sysroot by default (the SDK's
# environment CC adds it explicitly). Derive it from the SDK location,
# and pass it to both the compile and link steps.
SDK_DIR       := $(dir $(TOOLCHAIN_ENV))
SYSROOT       := $(SDK_DIR)sysroots/aarch64-oe-linux

# Plain '=' (not '?='): an exported shell CC (e.g. CC=cc, the host
# compiler) must never win over this.
CC            = aarch64-oe-linux-gcc

# Isolated directories for ARM64
BUILD_DIR     := build/$(PLATFORM)
BIN_DIR       := bin/$(PLATFORM)
LIB_DIR       := ADIN_lib_arm64_lin

TSN_LIB       := $(BIN_DIR)/libtsn.so

# Includes ARM64-specific flags (-DENABLE_MESSAGE_TAP) and -fPIC for shared library (.so)
CFLAGS        ?=
CFLAGS        += -std=gnu11 -Wall -pedantic -fno-common -pthread -DSPIDEV=1 -DENABLE_MESSAGE_TAP -fPIC
CFLAGS        += -mbranch-protection=standard --sysroot=$(SYSROOT)
LDFLAGS       ?=
LDFLAGS       += --sysroot=$(SYSROOT)
LDLIBS        += -lpcap -lgpiod -lpthread -lm

DEBUG ?= 0
64BIT ?= 1
ifeq ($(DEBUG), 1)
    CFLAGS += -ggdb -fno-omit-frame-pointer -Wextra
else
    CFLAGS += -O2 -fno-omit-frame-pointer
endif

ifeq ($(64BIT), 0)
    CFLAGS  += -m32
    LDFLAGS += -m32
endif

# Keep warnings enabled for project headers and treat the vendor SDK headers as system headers.
INCLUDES := -IDP_TSN_inc \
            -isystem $(LIB_DIR)/ses-proxy-srv/inc \
            -isystem $(LIB_DIR)/ses-route-srv/inc \
            -isystem $(LIB_DIR)/ses-tsn-api-srv/inc \
            -isystem $(LIB_DIR)/smp-stk/inc \
            -isystem $(LIB_DIR)/tsn-model-srv/inc \
            -isystem $(LIB_DIR)/ses-linux-port-srv/inc

# Platform ADIN_lib sources (including eth) + common DP_TSN_src
TSN_SRCS := $(wildcard $(LIB_DIR)/*/src/*.c) \
            $(wildcard $(LIB_DIR)/ses-linux-port-srv/src/common/*.c) \
            $(wildcard $(LIB_DIR)/ses-linux-port-srv/src/eth/*.c) \
            $(wildcard $(LIB_DIR)/ses-linux-port-srv/src/spi/SES_PORT_SPIDEV_interface.c) \
            $(wildcard DP_TSN_src/*.c)

TSN_OBJS := $(patsubst %.c,$(BUILD_DIR)/%.o,$(TSN_SRCS))

.PHONY: all clean print-config
all: print-config $(TSN_LIB)
	@echo "Build completed successfully. Output: $(TSN_LIB)"

print-config:
	@echo "========================================="
	@echo " Building Platform : $(PLATFORM)"
	@echo " Source Library    : $(LIB_DIR)"
	@echo " Compiler          : $(CC)"
	@echo " Target sysroot    : $(SYSROOT)"
	@echo " Output Artifact   : $(TSN_LIB)"
	@echo "========================================="

$(BUILD_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	@source "$(TOOLCHAIN_ENV)" && \
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

$(TSN_LIB): $(TSN_OBJS) | $(BIN_DIR)
	@source "$(TOOLCHAIN_ENV)" && \
	$(CC) -shared $(LDFLAGS) -o $@ $(TSN_OBJS) $(LDLIBS)

$(BIN_DIR):
	mkdir -p $@

clean:
	rm -rf $(BUILD_DIR) $(BIN_DIR)
