include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

INFRASTRUCTURE_TYPE:= PHX
TARGET   := LTXC_PHX_AT1x
PLUGIN_LIB_DEST:=$(ARCH_DEST)/plugins/config/optional/$(INFRASTRUCTURE_TYPE)/at1x/$(AT1X_REVISION)

CPPDEFS := -DC_PLUSPLUS
CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/idrivers \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \

LIBS:= \
	-lCosmLib \
	-lCoreLib \
	-lTesterBus \
	-lInstrGeneric \
	-lInfrastrucSupport \
	-lPhxInfrastruc \
	-lAT1xConfigSupport \
	

LIBPATHS:= \
    -L$(ARCH_DEST)/plugins/support/at1x/$(AT1X_REVISION) \
    -Wl,-rpath='$$ORIGIN'/../../../../../../plugins/support/at1x/$(AT1X_REVISION) \
    -Wl,-rpath='$$ORIGIN'/../../../../../../$(LIB) \

LDFLAGS += -Wl,--no-undefined

WOPTIONS := -Wno-unused-variable

include /vobs/lc-comp/cosmos/environment/make/copy_fpga.mk
include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
include /vobs/lc-comp/cosmos/environment/make/copy.mk
