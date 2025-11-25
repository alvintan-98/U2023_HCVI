include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := extm
BIN_DEST := $(ARCH_DEST)/com

CPPSOURCES :=  \
	extm_syntax_compiler.cpp \

CPPDEFS := -DLINUX_TARGET

CPPFLAGS += \
	-pthread \
	-fno-builtin \
	-fpermissive \
	-fmessage-length=0 \
    -fnon-call-exceptions \

CPPINCS := \
	-I. \
	-I/vobs/ltx_libs \
	-I/vobs/src/include \
	-I/usr/X11R6/include \
	-I/vobs/lc-comp/core/testerbus \

LIBPATHS := \
	-Wl,--enable-new-dtags \
	-Wl,-z,origin \

LIBS := \
	-lcrypt \
	-lltx_mtp_sun \
	-levxa \
	-lclasslib \
	-lltx_util \
	-ldl \

WOPTIONS := -Wno-sign-compare -Wno-unused-variable

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/executable.mk
