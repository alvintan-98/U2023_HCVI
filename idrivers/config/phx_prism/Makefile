include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk
ADDON:= prism

INFRASTRUCTURE_TYPE:= PHX
TARGET   := LTXC_PHX_PRISM
PLUGIN_LIB_DEST:=$(ARCH_DEST)/plugins/config/optional/$(INFRASTRUCTURE_TYPE)/$(ADDON)/$(PRISM_REVISION)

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
	-lPrismConfigSupport \

LIBPATHS:= \
    -Wl,-rpath='$$ORIGIN'/../../../../../../$(LIB) \
    -L$(ARCH_DEST)/plugins/support/$(ADDON)/$(PRISM_REVISION) \
    -Wl,-rpath='$$ORIGIN'/../../../../../../plugins/support/$(ADDON)/$(PRISM_REVISION) \

LDFLAGS += -Wl,--no-undefined

include /vobs/lc-comp/cosmos/environment/make/copy_fpga.mk
include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
include /vobs/lc-comp/cosmos/environment/make/copy.mk
