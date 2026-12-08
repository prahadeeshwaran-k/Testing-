# Set the default job count once so recursive builds share GNU Make's jobserver.
# An explicit make -j option takes precedence.
ifeq ($(MAKELEVEL),0)
JOBS ?= $(shell nproc 2>/dev/null || printf '1')
MAKEFLAGS += -j$(JOBS)
endif
