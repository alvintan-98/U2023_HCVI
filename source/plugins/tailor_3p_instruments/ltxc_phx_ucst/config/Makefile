include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

# Library section
CPPDEFS :=
CPPINCS := \
    -isystem $(BOOST_DIR)/include \
    -I/vobs/idrivers \
    -I/vobs/lc-comp/core \
    -I/vobs/lc-comp/cosmos/ \
    -I/vobs/source \


INFRASTRUCTURE_TYPE:= PHX
#INSTRUMENT := ucst
TARGET := LTXC_PHX_UCST
PLUGIN_LIB_DEST:= $(ARCH_DEST)/plugins/config/optional/$(INFRASTRUCTURE_TYPE)/ucst/$(UCST_REVISION)
COMMON_DIR := $(LIB_DEST)/fpga

LIBS := \
    -lCosmLib  -lCoreLib  -lInstrGeneric  -lTesterBus \
    -lPhxInfrastruc  -lPhxTailorInfra \

LIBPATHS:= \
    -Wl,-rpath='$$ORIGIN'/../../../../../../$(LIB) \

LDFLAGS += \
    -Wl,--no-undefined \

WOPTIONS := -Wno-unused-variable

include /vobs/lc-comp/cosmos/environment/make/copy_fpga.mk
include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
