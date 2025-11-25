include /vobs/lc-comp/cosmos/environment/make/base.mk

BIN_DEST := $(ARCH_DEST)/com
TARGET   := xmsg

CPPINCS := \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_libs \

CPPDEFS  := -DLINUX_TARGET

LIBPATHS := -L/usr/X11R6/lib
LIBS     := -lcrypt -lXm -lXmu -lXt -lXext -lX11 -lXpm \
        -lxclasslib \
        -lclasslib \
        -lltx_util \

WOPTIONS := -Wno-unused-variable

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/executable.mk

# Some extra stuff.

prebuild::	xmsg_build_info.cpp $(TARGET_BASE)/common/help/xmsg/xmsg.hlp $(ARCH_DEST)/help

xmsg_build_info.cpp:
	../../../bld_tools/buildInfo.ksh xmsg > xmsg_build_info.cpp

$(TARGET_BASE)/common/help/xmsg/xmsg.hlp:	xmsg.hlp
	$(copy-file)

$(ARCH_BASE)/help: $(TARGET_BASE)/common/help
	(cd $(dir $@); $(LN) -s -f ../common/help help)

	
$(TARGET_BASE)/common/help:
	$(MKDIR) -p $@
	
	
clean::
	$(RM) -f xmsg_build_info.cpp $(TARGET_DEST)/common/help/xmsg/xmsg.hlp

