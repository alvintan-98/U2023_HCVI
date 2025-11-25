include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

TARGET   := rfGenericCache
PLUGIN_LIB_DEST:= $(ARCH_DEST)/plugins/support/rf/$(RF_REVISION)

CPPDEFS := \
	-DC_PLUSPLUS\

CPPINCS := \
	-I/vobs/idrivers \
	-I/vobs/idrivers/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/idrivers/include/user \
	-I/vobs/vars/include \
	-I/vobs/vars/include/user \
	-I/vobs/source/include \
	-I/vobs/source/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/src/include \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/core \

LIBPATHS := \
	-Wl,-rpath='$$ORIGIN'/../../../../$(LIB) \

LIBS := -lcacheDataSupport -lTesterBus 

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk

