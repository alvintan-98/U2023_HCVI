include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk
ADDON:= thor

PLUGIN_LIB_DEST:= $(ARCH_DEST)/plugins/support/$(ADDON)/$(THOR_REVISION)
TARGET:= ThorConfigSupport

CPPDEFS :=
CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/idrivers \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \

LIBPATHS := -Wl,-rpath='$$ORIGIN'/../../../../$(LIB)
LIBS:= -lCosmLib -lCoreLib -lTesterBus

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
