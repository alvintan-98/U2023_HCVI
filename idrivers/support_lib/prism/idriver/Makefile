include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk
ADDON:= prism

PLUGIN_LIB_DEST:= $(ARCH_DEST)/plugins/support/$(ADDON)/$(PRISM_REVISION)
TARGET:= PrismSupport

CPPDEFS :=
CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers \
	-I/vobs/idrivers/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/idrivers/include/user \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_ui \
	-I/vobs/ltx_libs \
	-I/vobs/objects/include \
	-I/vobs/objects/include/dev \
	-I/vobs/objects/include/user \
	-I/vobs/source/include \
	-I/vobs/source/include/user \
	-I/vobs/src/include \
	-I/vobs/vars/include \
	-I/vobs/vars/include/dev \
	-I/vobs/vars/include/user \
	-I/vobs/objects \
	-I/vobs/src \
	-I/vobs/vars \

WOPTIONS := -Wno-maybe-uninitialized

LIBPATHS := -Wl,-rpath='$$ORIGIN'/../../../../$(LIB)
LIBS:= -lTesterBus -lUTLSupport

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
