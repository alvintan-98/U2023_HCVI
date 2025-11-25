include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES := check_printer_config.cpp

CPPDEFS := \
	-DLINUX_TARGET \

CPPINCS := \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_sys \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_ui \

CPPFLAGS += \
	-fno-builtin \
	-fpermissive\
	-fmessage-length=0 \
    -fnon-call-exceptions \

TARGET := check_printer_config

BIN_DEST := $(ARCH_DEST)/service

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
