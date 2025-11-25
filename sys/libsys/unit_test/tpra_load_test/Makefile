include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/lc-comp/cosmos/environment/make/siblings.mk

COPY_SOURCES := \
    $(wildcard master_configs/*) \
    $(wildcard tpra_files/*) \
    tpra_test_program.una \

COPY_DEST := $(ARCH_NAME)_$(BUILD_BITS)

include /vobs/lc-comp/cosmos/environment/make/copy.mk
