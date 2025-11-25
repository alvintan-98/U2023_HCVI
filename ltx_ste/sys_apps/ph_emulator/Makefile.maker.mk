include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES := wafer_map_maker.cpp

CPPDEFS := -DLINUX_TARGET

WOPTSIONS := \
	-pthread \
	-fno-builtin \
	-fpermissive  \
	-fmessage-length=0 \

CPPINCS := \
	-I. \
	-I/vobs/ltx_libs \
	-I/vobs/src/include \
	-I/usr/X11R6/include \
	-I/vobs/lc-comp/core/testerbus \
	-I/vobs/lc-comp/csg_build/3rd_party/national_instruments/gpib/2.5.1/linux/include \
	-I./include \
	-I/vobs/ltx_libs/genutil \
	-I/vobs/ltx_drivers/ltxgpib \
	-I/vobs/lc-comp/cosmos \

LDFLAGS += \
	-pthread \

LIBS := \
	-lcrypt -lCosmLib \

TARGET := wafer_map_maker
BIN_DEST := $(ARCH_DEST)/apps_support/ph_emulator

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/copy.mk
include /vobs/lc-comp/cosmos/environment/make/executable.mk

# Override the default

LIBPATHS := \
	-L$(ARCH_DEST)/$(LIB) \
	-Wl,-rpath,'$$ORIGIN'/../../$(LIB) \

