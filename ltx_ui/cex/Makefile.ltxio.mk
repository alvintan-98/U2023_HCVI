include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := ltxio

CPPSOURCES := \
    ltxio.cpp\
    ltxio_cmds.cpp\

ltxio_build_info.cpp :
	/vobs/ltx_libs/bld_tools/buildInfo.ksh ltxio > $@

CPPSOURCES += \
	ltxio_build_info.cpp \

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
    -fnon-call-exceptions \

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

BIN_DEST := $(ARCH_DEST)/com

WOPTIONS := -Wno-sign-compare -Wno-unused-variable -Wno-unused-but-set-variable

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/executable.mk
