include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := MsdClassUtils

CPPINCS := \
	-I. \
	-I.. \
	-I/vobs/ltx_libs \
	-I/vobs/src/include \
	-I/usr/X11R6/include \
	-I/vobs/lc-comp/core/testerbus \
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_drivers/msd/Core/Include \

CPPDEFS := \
	-pthread \
	-DHOME_COMPILE \
	-DLINUX_TARGET \
	\

LDFLAGS += \
	-pthread \

WOPTIONS := -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
