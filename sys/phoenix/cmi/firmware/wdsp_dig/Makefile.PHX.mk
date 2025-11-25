include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

COPY_SOURCES := $(wildcard kyk_top_4*.* sail_top_4*.*)

COPY_DEST := $(ARCH_DEST)/plugins/config/optional/PHX/wdsp_dig/$(RF_REVISION)/fpga

include /vobs/lc-comp/cosmos/environment/make/copy.mk
