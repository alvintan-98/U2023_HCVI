include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

PLUGIN_LIB_DEST:= $(ARCH_DEST)/plugins/support/vi/$(IDRIVERS_REVISION)
TARGET:= supportViHcviConfig

CPPINCS:= \
	-I/vobs/idrivers \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \
	-isystem $(BOOST_DIR)/include \

LIBPATHS:= -Wl,-rpath='$$ORIGIN'/../../../../$(LIB)
LIBS:= -lCosmLib -lCoreLib -lTesterBus -lInstrGeneric

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
