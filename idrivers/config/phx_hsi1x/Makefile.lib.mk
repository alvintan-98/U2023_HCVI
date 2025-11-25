include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

TARGET   := LTXC_PHX_HSI1x
PLUGIN_LIB_DEST := $(ARCH_DEST)/plugins/config/optional/PHX/hsi1x/$(HSI1X_REVISION)

CPPDEFS := -DC_PLUSPLUS
CPPINCS := \
	-I/vobs/idrivers \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos/ \
	-isystem $(BOOST_DIR)/include \

LIBS:= \
	-lCosmLib \
	-lCoreLib \
	-lTesterBus \
	-lInstrGeneric \
	-lInfrastrucSupport \
	-lPhxInfrastruc \
	-lPhxTailorInfra \
	-lHsixCalData \

LIBPATHS:= \
	-L$(ARCH_DEST)/plugins/support/hsix/$(HSI1X_REVISION) \
	-Wl,-rpath='$$ORIGIN'/../../../../../support/hsix/$(HSI1X_REVISION) \
	-Wl,-rpath='$$ORIGIN'/../../../../../../$(LIB) \

LDFLAGS += -Wl,--no-undefined

include /vobs/lc-comp/cosmos/environment/make/copy_fpga.mk
include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
include /vobs/lc-comp/cosmos/environment/make/copy.mk
