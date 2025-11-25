include /vobs/lc-comp/cosmos/environment/make/base.mk

BIN_DEST := $(ARCH_DEST)/com
TARGET   := rcl_cmd

CPPINCS := \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_libs \

CPPDEFS  := -DLINUX_TARGET

LIBPATHS := -L/usr/X11R6/lib
LIBS     := -lcrypt -lXm -lXmu -lXt -lXext -lX11 -lXpm \
        -lxclasslib \
        -lclasslib \
        -lltx_util \


include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/executable.mk

