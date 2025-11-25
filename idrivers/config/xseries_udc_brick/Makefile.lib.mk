include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

# Library section
CPPDEFS:= -DGCC -DV3 -DC_PLUSPLUS

CPPINCS:=\
	-I/vobs/idrivers \
	-I/vobs/idrivers/XDB/Xseries/derived \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/vendor \

TARGET:= LTXC_RF_UDC
PLUGIN_LIB_DEST:= $(ARCH_DEST)/plugins/config/optional/Xseries/udc/$(RF_REVISION)

LIBS:= \
	-lCosmLib \
	-lCapWorker \
	-lCoreLib \
	-lTesterBus \
	-lInstrGeneric \
	-lInfrastrucSupport \
	-lXseriesInfrastruc \
	-lRfConfig -lRfCore \
#	-lmmwCfgSupport \
#	-lExtFrontend1G \

LIBPATHS:= \
	-L$(ARCH_DEST)/plugins/support/rf/$(RF_REVISION) \
	-Wl,-rpath='$$ORIGIN'/../../../../../support/rf/$(RF_REVISION) \
	-Wl,-rpath='$$ORIGIN'/../../../../../../$(LIB)

LDFLAGS += -Wl,--no-undefined

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
