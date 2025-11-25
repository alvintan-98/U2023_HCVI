include /vobs/lc-comp/cosmos/environment/make/base.mk

include /vobs/build/make/revisions.mk

PLUGIN_LIB_DEST:= $(ARCH_DEST)/plugins/support/helios_sv3/$(HSI1X_REVISION)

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
	-I/vobs/ltx_libs \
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
	-I/vobs/objects \
	-I/vobs/src \
	-I/vobs/vars \
	-I/vobs/lc-comp \
	-isystem $(BOOST_DIR)/include \

CPPSOURCES:= $(wildcard *.cpp */*.cpp)

TARGET:= HeliosSv3Support

LIBS:= -lTesterBus -lHsixResourceConverter \

LIBPATHS := \
	-L$(ARCH_DEST)/plugins/support/hsix/$(HSI1X_REVISION) \
	-Wl,-rpath='$$ORIGIN'/../../hsix/$(HSI1X_REVISION) \
	-Wl,-rpath='$$ORIGIN'/../../../../$(LIB) \

WOPTIONS := -Wno-unused-variable -Wno-sign-compare -Wno-format

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk

