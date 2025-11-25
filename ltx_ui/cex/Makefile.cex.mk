include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := cex

CPPSOURCES := \
	cex.cpp \
	cex_routines.cpp \
	StateCallback.cpp \

cex_build_info.cpp :
	/vobs/ltx_libs/bld_tools/buildInfo.ksh cex > $@

CPPSOURCES += \
	cex_build_info.cpp \

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I. \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_sys \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_ui \
	-I/vobs/src/include \
	-I/usr/X11R6/include \
	-I/vobs/release/include \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/core/testerbus \
	-I/vobs/sys/include \

CPPFLAGS += \
	-pthread \

CPPFLAGS += \
	-fno-builtin \
	-fpermissive \
	-fmessage-length=0 \

CPPDEFS := \
	-DLINUX_TARGET \

LIBPATHS := \
	-L/vobs/release/$(ARCH_NAME)/$(LIB)/ \
	-L$(ARCH_DEST)/$(LIB) \
	-Wl,-rpath='$$ORIGIN'/../$(LIB) \
	-L/usr/X11R6/lib \

LIBS := \
	-lltx_util \
	-lstgcore_uipc \
	-lstgcore_uxi \
	-lstgcore_comm_utils

BIN_DEST := $(ARCH_DEST)/com
CEX_HELP := $(TARGET_BASE)/common/help/cex/cex.hlp
postbuild :: $(CEX_HELP)

$(CEX_HELP) :
	LD_LIBRARY_PATH=/vobs/release/$(ARCH_NAME)/lib \
	/vobs/release/$(ARCH_NAME)/com/cex -help > $@

WOPTIONS := -Wno-sign-compare -Wno-unknown-pragmas -Wno-unused-variable -Wno-sign-compare -Wno-unused-but-set-variable -Wno-unused-variable -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/executable.mk
