include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

# Library section
TARGET   := LTXC_PHX_MMW_SLOT
PLUGIN_LIB_DEST := $(ARCH_DEST)/plugins/config/optional/PHX/mmwslot/$(RF_REVISION)

CPPDEFS := -DC_PLUSPLUS
CPPINCS := \
	-I/vobs/idrivers/config \
	-I/vobs/idrivers \
	-I/vobs/idrivers/XDB/Xseries/derived \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \
	-isystem $(BOOST_DIR)/include \

LIBS    := \
	-lCosmLib \
	-lCapWorker \
	-lCoreLib \
	-lTesterBus \
	-lInstrGeneric \
	-lInfrastrucSupport \
	-lPhxAdaptXInfra -lRfConfig \
	-lXseriesInfrastruc \
	-lPhxInfrastruc 

LIBPATHS:= \
	-L$(ARCH_DEST)/plugins/support/rf/$(RF_REVISION) \
	-Wl,-rpath='$$ORIGIN'/../../../../../../$(LIB)

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
include /vobs/lc-comp/cosmos/environment/make/copy_fpga.mk
