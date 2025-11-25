include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := terminator
BIN_DEST := $(ARCH_DEST)/com

CPPSOURCES := \

CXXSOURCES := terminator.cxx

CPPINCS := \
	-I. \
	-I.. \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_sys \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_ui \
	-I/vobs/src/include \
	-I/usr/X11R6/include \
	-I/vobs/lc-comp/core/testerbus \
	-I/vobs/lc-comp/cosmos/ \
	-I/vobs/lc-comp/cosmos/cap/area \
	-I/vobs/sys/include

CPPDEFS := -DLINUX_TARGET

LIBS := \
	-lltx_mtp_sun \
	-levxa \
	-lclasslib \
	-lltx_util \
	-lcrypt \
	-lXm \
	-lXmu \
	-lXt \
	-lXext \
	-lX11	\
	-lCosmLib \
	-lpthread \

WOPTIONS := -Wno-char-subscripts -Wno-sign-compare -Wno-unknown-pragmas -Wno-unused-variable

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/executable.mk
