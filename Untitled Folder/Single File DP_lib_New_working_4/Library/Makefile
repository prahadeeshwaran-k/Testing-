# Master Makefile Router

include mk/parallel.mk
.PHONY: all ppc64 arm64 clean clean-ppc64 clean-arm64 help

# Default response if someone just types "make"
help:
	@echo "=========================================================="
	@echo " Please specify a target platform:"
	@echo "   make ppc64        - Build libtsn.so for PPC64"
	@echo "   make arm64        - Build libtsn.so for ARM64"
	@echo "   make all          - Build all platforms"
	@echo "   make clean        - Clean all builds"
	@echo "   make clean-ppc64  - Clean only PPC64 build"
	@echo "   make clean-arm64  - Clean only ARM64 build"
	@echo "=========================================================="

all: ppc64 arm64

ppc64:
	@$(MAKE) -f mk/ppc64.mk all

arm64:
	@$(MAKE) -f mk/arm64.mk all

clean-ppc64:
	@$(MAKE) -f mk/ppc64.mk clean

clean-arm64:
	@$(MAKE) -f mk/arm64.mk clean

clean:
	rm -rf build bin
	@echo "Cleaned all platform build and bin directories."