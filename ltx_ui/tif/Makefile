include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET 		:= tio

CXXSOURCES :=

CPPSOURCES := \
	tio.cpp \

CPPFLAGS += \
	-fno-builtin \
	-fpermissive \
	-fmessage-length=0 \
    -fnon-call-exceptions \

CPPDEFS := \
	-DLINUX_TARGET \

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
	-I./include \
	-I./linux \
	-I/vobs/vendor/expat/include \
	-I/usr/X11R6/include/X11 \

LIBPATHS := \
	-L/vobs/vendor/expat/linux/lib \
	-Wl,--enable-new-dtags \
	-Wl,-z,origin \
	-L/usr/X11R6/lib \
	-L../evxa/linux/ \

LIBS := \
	-pthread \
   	-lcrypt \
	-lclasslib \
   	-lltx_util \
	-lCosmLib \

BIN_DEST := $(ARCH_DEST)/com
include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/executable.mk
