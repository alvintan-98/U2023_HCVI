include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk
ADDON:= prism

PLUGIN_LIB_DEST:= $(ARCH_DEST)/plugins/support/$(ADDON)/$(PRISM_REVISION)
TARGET:= PrismConfigSupport

CPPDEFS :=
CPPINCS := \
	-I/vobs/idrivers \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \

LIBPATHS := -Wl,-rpath='$$ORIGIN'/../../../../$(LIB)
LIBS:= -lCosmLib -lCoreLib -lTesterBus

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
