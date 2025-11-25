include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := showpath

CPPSOURCES := \
	showpath.cpp\

CPPINCS := \
	-I. \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_sys \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_ui \
	-I/vobs/src/include \
	-I/usr/X11R6/include \
	-I.. \
	-I/vobs/lc-comp/core/testerbus \
	-I./include \
	-I./linux \

CPPFLAGS += \
	-pthread \

CPPFLAGS += \
	-fno-builtin \
	-fpermissive \
	-fmessage-length=0 \

CPPDEFS := \
	-DLINUX_TARGET \

LIBPATHS := \
	-L/vobs/release/$(ARCH_NAME)/lib/ \
	-L/usr/X11R6/lib \

LIBS := \
	-lltx_mtp_sun \
    	-lclasslib \
    	-lltx_util \
	-lXm \
	-lXmu \
	-lXt \
	-lXext \
	-lX11 \

BIN_DEST := $(ARCH_DEST)/service
include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/executable.mk
