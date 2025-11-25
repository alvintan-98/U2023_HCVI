include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

CPPDEFS := -DC_PLUSPLUS

CPPINCS := \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers \
	-I/vobs/idrivers/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/idrivers/include/user \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_ui \
	-I/vobs/objects/include \
	-I/vobs/objects/include/dev \
	-I/vobs/objects/include/user \
	-I/vobs/source/include \
	-I/vobs/source/include/user \
	-I/vobs/src/include \
	-I/vobs/vars/include \
	-I/vobs/vars/include/dev \
	-I/vobs/vars/include/user \
	-I/vobs/src \
	-isystem $(BOOST_DIR)/include \

TARGET:= pixelSupport

LIBPATHS := -Wl,-rpath='$$ORIGIN'/../../../../$(LIB)

LIBS:= -lTesterBus

PLUGIN_LIB_DEST:= $(ARCH_DEST)/plugins/support/pd/$(PIXEL_REVISION)

WOPTIONS := -Wno-parentheses -Wno-sign-compare -Wno-unused-variable -Wno-unused-but-set-variable -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk

