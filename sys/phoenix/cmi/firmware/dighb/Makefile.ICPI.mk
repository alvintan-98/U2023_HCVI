include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

COPY_SOURCES := $(wildcard *.svf *.mcs)

COPY_DEST := $(ARCH_DEST)/plugins/config/optional/ICPI/dighb/$(RF_REVISION)/fpga

include /vobs/lc-comp/cosmos/environment/make/copy.mk
