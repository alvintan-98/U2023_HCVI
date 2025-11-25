include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

# Library section
CPPDEFS:= -DC_PLUSPLUS
CPPINCS:=\
	-isystem $(BOOST_DIR)/include \
	-I/vobs/idrivers \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \

INFRASTRUCTURE_TYPE:= Xseries
TARGET:= LTXC_PADPS1
PLUGIN_LIB_DEST:= $(ARCH_DEST)/plugins/config/optional/$(INFRASTRUCTURE_TYPE)/padps1/$(PADPS1_REVISION)

LDFLAGS += -Wl,--no-undefined
LIBS:= -lCosmLib -lCoreLib -lTesterBus -lInstrGeneric -lInfrastrucSupport -lXseriesInfrastruc -lXseriesInit -lpadps1Support

LIBPATHS:= \
	-L$(ARCH_DEST)/plugins/support/padps1/$(PADPS1_REVISION) \
	-Wl,-rpath='$$ORIGIN'/../../../../../support/padps1/$(PADPS1_REVISION) \
	-Wl,-rpath='$$ORIGIN'/../../../../../../$(LIB) \

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
