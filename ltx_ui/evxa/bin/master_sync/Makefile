include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := master_sync

CPPDEFS := -DLINUX_TARGET

CPPFLAGS += \
	-pthread \
	-fno-builtin \
	-fpermissive \
	-fmessage-length=0 \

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
	-I/vobs/ltx_ui/mtplib \
	-I/vobs/sys/include

LIBPATHS := \
	-L/usr/X11R6/lib \

LIBS := \
	-levxa \
	-linterface \
	-lxclasslib \
	-lclasslib \
	-lltx_util \
	-lltx_mtp_sun \
	-lcrypt \
	-lXm \
	-lXmu \
	-lXt \
	-lXext \
	-lX11	\
	-lXpm \

LDFLAGS += \
	-pthread \

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/executable.mk

