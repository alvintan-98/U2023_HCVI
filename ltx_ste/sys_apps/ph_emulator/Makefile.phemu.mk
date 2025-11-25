include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES := \
	phemu.cpp \

CPPDEFS := -DLINUX_TARGET

WOPTSIONS := \
	-pthread \
	-fno-builtin \
	-fpermissive  \
	-fmessage-length=0 \

CPPINCS := \
	-I/vobs/src \
	-I/usr/X11R6/include \
	-I/vobs/ltx_libs/genutil \
	-I/vobs/ltx_drivers/ltxgpib \
	-I$(GPIB_DIR) \

LDFLAGS += \
	-pthread \

LIBS := \
	-lcrypt \
	-lgenutil \
	-ldl \
	-lltxgpib \
	-lGpibWrapper \
	-lusb-1.0 \

TARGET := phemu
BIN_DEST := $(ARCH_DEST)/apps_support/ph_emulator

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/executable.mk

# Override the default

LIBPATHS := \
	-L$(ARCH_DEST)/$(LIB) \
	-Wl,-rpath,'$$ORIGIN'/../../$(LIB) \

