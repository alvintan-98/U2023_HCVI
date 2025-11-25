include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk
ADDON:= vi100

PLUGIN_LIB_DEST:= $(ARCH_DEST)/plugins/support/$(ADDON)/$(VI100_REVISION)
TARGET:= Vi100SharkfinSupport

CPPDEFS :=
CPPINCS := \
	-I/vobs/idrivers \
	-I/vobs/idrivers/include/ \
	-I/vobs/idrivers/include/dev \
	-I/vobs/idrivers/include/user \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/vars/include \
	-I/vobs/vars/include/user \
	-I/vobs/source/include \
	-I/vobs/source/include/user \
	-I/vobs/objects/include \
	-I/vobs/objects/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/src/include \


LIBPATHS := -Wl,-rpath='$$ORIGIN'/../../../../$(LIB)
LIBS:= -lCosmLib -lCoreLib -lTesterBus -lInstrGeneric

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
