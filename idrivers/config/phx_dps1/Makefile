include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

# Library section
CPPDEFS := -DC_PLUSPLUS=1
CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/idrivers \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos/ \
	-I/vobs/lc-comp \

WOPTIONS := -Wno-unused-variable

INFRASTRUCTURE_TYPE:= PHX
INSTRUMENT := dps1
TARGET:= LTXC_PHX_DPS1x
PLUGIN_LIB_DEST:= $(ARCH_DEST)/plugins/config/optional/$(INFRASTRUCTURE_TYPE)/$(INSTRUMENT)/$(DPS1X_REVISION)
COMMON_DIR := $(LIB_DEST)/fpga

LIBS:= -lCosmLib -lCoreLib -lTesterBus -lInstrGeneric -lInfrastrucSupport -lPhxInfrastruc

LIBPATHS:= \
	-Wl,-rpath='$$ORIGIN'/../../../../../../$(LIB) \

LDFLAGS += -Wl,--enable-new-dtags -Wl,--no-undefined

include /vobs/lc-comp/cosmos/environment/make/copy_fpga.mk
include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
