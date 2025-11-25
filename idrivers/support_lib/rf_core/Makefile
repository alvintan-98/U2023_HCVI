include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

# RF-Core Library section for IDriver and Config support
# Lives in RF component.
#==Cannot have Unison include or lib dependencies==
CPPSOURCES := $(wildcard */*.cpp)
CPPDEFS := -DC_PLUSPLUS
CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/idrivers \
	-I/vobs/vendor \
	-I/vobs/idrivers/XDB/Xseries/derived \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \
	-I$(RSSGS_DIR)/InstrumentDriver \

TARGET := RfCore
PLUGIN_LIB_DEST:= $(ARCH_DEST)/plugins/support/rf/$(RF_REVISION)
LIBPATHS := \
	-Wl,-rpath='$$ORIGIN'/../../../../$(LIB) \

LIBS:= -lInstrGeneric -lTesterBus -lCoreLib -lCosmLib -lXseriesInfrastruc -lRssgs

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
