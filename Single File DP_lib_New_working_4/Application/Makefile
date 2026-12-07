SHELL := /bin/bash

include ../Library/mk/parallel.mk
.ONESHELL:

PLATFORM      := arm64
TOOLCHAIN_ENV ?= /home/prahadees/Ti/linux-devkit/environment-setup-aarch64-oe-linux

SDK_DIR       := $(dir $(TOOLCHAIN_ENV))
SYSROOT       := $(SDK_DIR)sysroots/aarch64-oe-linux

# Plain '=' (not '?='): an exported shell CC (e.g. CC=cc) must never win over this.
CC            = aarch64-oe-linux-gcc
BUILD_DIR := build
BIN_DIR := bin

TARGET := $(BIN_DIR)/dptsnapp
TARGET_MAIN2 := $(BIN_DIR)/dptsnapp2
TSN_LIB := $(BIN_DIR)/libtsn.so
CONFIG_FILE := $(BIN_DIR)/config.json

# libtsn.so is always copied from the Library build output (../Library/bin/<platform>).
LIBRARY_BIN_DIR := ../Library/bin/$(PLATFORM)
TSN_LIB_SOURCE := $(LIBRARY_BIN_DIR)/libtsn.so
TSN_HEADER_SOURCE := ../Library/DP_TSN_inc/DP_TSN_lib.h
TSN_HEADER := app_inc/DP_TSN_lib.h

# Includes ARM64-specific flags (-DENABLE_MESSAGE_TAP) and -fPIC for shared library (.so)
CFLAGS        ?=
CFLAGS        += -std=gnu99 -Wall -pedantic -fno-common -pthread -DSIGNATURE_TYPE_PRODUCTION -DSPIDEV=1 -DENABLE_MESSAGE_TAP -fPIC
CFLAGS        += -mbranch-protection=standard --sysroot=$(SYSROOT)
LDFLAGS       ?=
LDFLAGS       += --sysroot=$(SYSROOT)
LDLIBS        += -lpcap -lgpiod -lpthread -lm

DEBUG ?= 0
ifeq ($(DEBUG),1)
CFLAGS += -ggdb -fno-omit-frame-pointer -Wextra -DDEBUG
else
CFLAGS += -O2 -fno-omit-frame-pointer
endif

INCLUDES := -Iapp_inc

# For now, only compile the application sources
APP_SRCS := $(filter-out app_src/main2.c,$(wildcard app_src/*.c))
APP_OBJS := $(patsubst %.c,$(BUILD_DIR)/%.o,$(APP_SRCS))
APP_MAIN2_OBJS := $(addprefix $(BUILD_DIR)/app_src/,main2.o DP_TSN_status.o)

.PHONY: all main2 clean print-config sync-libtsn check-tsn-header
all: print-config $(CONFIG_FILE) $(TARGET)
	@echo "Build completed successfully. Output: $(TARGET)"

main2: $(TARGET_MAIN2)

print-config:
	@echo "Toolchain environment: $(TOOLCHAIN_ENV)"
	@echo "Target sysroot:      $(SYSROOT)"
	@echo "Object directory:     $(BUILD_DIR)/"
	@echo "Artifact directory:   $(BIN_DIR)/"
	@echo "Prebuilt libs dir:    $(LIBRARY_BIN_DIR)/"

# Compare contents even when the local header is newer. Identical copies keep
# their timestamps so an unchanged header does not trigger recompilation.
$(TSN_HEADER): $(TSN_HEADER_SOURCE) check-tsn-header
	@if ! cmp -s "$<" "$@"; then cp "$<" "$@"; fi

check-tsn-header:

$(BUILD_DIR)/%.o: %.c $(TSN_HEADER)
	@mkdir -p $(dir $@)
	@source "$(TOOLCHAIN_ENV)" && \
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

# Always sync bin/libtsn.so from ../Library/bin/$(PLATFORM).
# Content-based (cmp): an old .so (e.g. leftover from another platform)
# is replaced, and an identical file is left as-is.
sync-libtsn: | $(BIN_DIR)
	@if [ ! -f $(TSN_LIB_SOURCE) ]; then \
		echo "Error: $(TSN_LIB_SOURCE) not found. Build it first:  cd ../Library && make $(PLATFORM)" >&2; \
		exit 1; \
	fi
	@if cmp -s $(TSN_LIB_SOURCE) $(TSN_LIB) 2>/dev/null; then :; else cp $(TSN_LIB_SOURCE) $(TSN_LIB); fi

$(CONFIG_FILE): config.json | $(BIN_DIR)
	cp $< $@

# The phony sync-libtsn guarantees that bin/libtsn.so matches the Library's
# output before every link, so that an old .so can never remain after a
# platform switch.
$(TARGET): sync-libtsn $(APP_OBJS) | $(BIN_DIR)
	@source "$(TOOLCHAIN_ENV)" && \
	$(CC) $(LDFLAGS) -o $@ $(APP_OBJS) -L$(BIN_DIR) -ltsn -Wl,-rpath,'$$ORIGIN' $(LDLIBS)

$(BUILD_DIR)/app_src/main2.o: app_inc/config.h

$(TARGET_MAIN2): sync-libtsn $(APP_MAIN2_OBJS) | $(BIN_DIR)
	@source "$(TOOLCHAIN_ENV)" && \
	$(CC) $(LDFLAGS) -o $@ $(APP_MAIN2_OBJS) -L$(BIN_DIR) -ltsn -Wl,-rpath,'$$ORIGIN' $(LDLIBS)

$(BIN_DIR):
	mkdir -p $@

clean:
	rm -rf $(BUILD_DIR) $(BIN_DIR)
