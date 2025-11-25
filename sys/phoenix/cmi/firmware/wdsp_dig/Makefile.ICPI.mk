include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

COPY_SOURCES := $(wildcard kyk_top_2*.* sail_top_2*.* sail_top_3*.*)

COPY_DEST := $(ARCH_DEST)/plugins/config/optional/ICPI/wdsp_dig/$(RF_REVISION)/fpga

include /vobs/lc-comp/cosmos/environment/make/copy.mk
