include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

TARGET := VIS16services

PLUGIN_LIB_DEST:= $(ARCH_DEST)/plugins/support/vi1_vis16/$(VI1_VIS16_REVISION)

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/dmd \
	-I/vobs/dmd/system/src/support_lib/vis16/services/include \
	-I/vobs/dmd/system/include \
	-I/vobs/dmd/system/include/common \
	-I/vobs/dmd/system/include/device \
	-I/vobs/dmd/system/include/services/DPIN96 \
	-I/vobs/dmd/system/include/services \
	-I/vobs/bldtools/opensource/xerces-c/rhel4/2_7_0/include \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp \

CPPDEFS := \
	-D__WXGTK__ \
	-DDIAMOND_LINUX \
	-DLINUX \
	-DVISDEBUG=1 \
	-DCS_OS_LINUX \
	-DRHEL4

LIBPATHS := -Wl,-rpath='$$ORIGIN'/../../../../$(LIB)
LIBS:= -lDMDawt_dsp \
	-lDMDawt_dsp_cpp \


ifeq "$(BUILD_TYPE)" "dbg"
    CPPDEFS += -DDEBUG_MODE
else
    CPPDEFS += -DNDEBUG -DRELEASE_MODE
endif

WOPTIONS := -Wno-sign-compare -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
