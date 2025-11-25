include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES := print_io_msg.cpp

CPPDEFS := \
	-DLINUX_TARGET \

CPPINCS := \
	-I. \
	-I.. \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_sys \
	-I/vobs/ltx_ui \
	-I/vobs/src/include \
	-I/usr/X11R6/include \
	-I/vobs/lc-comp/core/testerbus \

CPPFLAGS += \
	-pthread \
	-fno-builtin \
	-fpermissive\
	-fmessage-length=0 \
    -fnon-call-exceptions \

TARGET := print_io_msg

BIN_DEST := $(ARCH_DEST)/com

LIBS := \
	-lcrypt \
        -linterface \
        -lxclasslib \
        -lclasslib \
        -lltx_util \
        -lXm \
        -lXt \
        -lX11 \
        -lXext \
        -lXpm \

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/executable.mk
