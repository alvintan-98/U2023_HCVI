include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET   := stlist
BIN_DEST := $(ARCH_DEST)/com

CPPSOURCES := \
    slData.cpp \
    slMain.cpp \
    STDFV4_formatter_classes.cpp \

CPPFLAGS += \
	-fno-builtin \
	-fpermissive \
	-fmessage-length=0 \

CPPFLAGS += \
    -fnon-call-exceptions \

CPPDEFS := \
	-DLINUX_TARGET \
	-D_LARGEFILE64_SOURCE \
	-D_FILE_OFFSET_BITS=64 \

CPPINCS := \
	-I. \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_sys \
	-I/vobs/ltx_ui \
	-I/vobs/src/include \
	-I/usr/X11R6/include \
	-I/vobs/lc-comp/core/testerbus \
	-I/vobs/lc-comp/cosmos/stdf/lib/include \
	-I/vobs/lc-comp/cosmos/stdf/unit_test/include \
	-I./include \
	-I./linux \
	-I/vobs/vendor/expat/include \
	-I/usr/X11R6/include/X11 \
	-isystem $(BOOST_DIR)/include \

LIBPATHS := \
	-L/vobs/vendor/expat/linux/lib \
	-Wl,--enable-new-dtags \
	-Wl,-z,origin \
	-L/usr/X11R6/lib \
	-L../evxa/linux/ \

LIBS := \
	-pthread \
	-lcrypt \
	-lltxcstdf \
	-lm \

WOPTIONS := -Wno-sign-compare -Wno-unused-variable -Wno-sign-compare -Wno-unused-but-set-variable -Wno-unused-variable -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/executable.mk
