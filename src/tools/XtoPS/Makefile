include /vobs/lc-comp/cosmos/environment/make/base.mk

CXXSOURCES := $(wildcard *.cxx)

CPPDEFS := \
	-DENABLE_DEBUG \
	-DLINUX \
	-DLINUX_TARGET \
	-DPHASE_EV_TOOLS \
	-DENVISION_TC

CPPINCS := \
	-I. \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_sys \
	-I/vobs/ltx_ui \
	-I/vobs/src/include \

LIBS := \
	-lX11 \

LIBPATHS := \
	-L/usr/X11R6/lib \

TARGET := XtoPS

WOPTIONS := -Wno-sign-compare -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/executable.mk
