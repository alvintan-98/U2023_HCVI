include /vobs/lc-comp/cosmos/environment/make/base.mk

VERFILE_BASE := init_eeprom
VERFILE_BLT_C := $(VERFILE_BASE).blt.c
VERFILE_BLT_CPP := $(VERFILE_BASE).blt.cpp

CPPSOURCES := \
	init_eeprom.cpp \
	$(VERFILE_BLT_CPP) \

CPPDEFS := \
	-DLINUX_TARGET \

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

CPPFLAGS += \
	-pthread \
	-fno-builtin \
	-fpermissive\
	-fmessage-length=0 \
    -fnon-call-exceptions \

TARGET := init_eeprom
BIN_DEST := $(ARCH_DEST)/service

LIBS := \
	-lcrypt \
        -linterface \
        -lxclasslib \
        -lclasslib \
        -lltx_util \
        -lXm \
        -lXt \
        -lX11 \
        -lXext \
        -lXpm \

prebuild:: $(VERFILE_BLT_CPP)

$(VERFILE_BLT_CPP): 
	/vobs/ltx_libs/bld_tools/buildInfo.ksh > $(VERFILE_BLT_C)
	/bin/mv -f $(VERFILE_BLT_C) $@	

WOPTIONS := -Wno-unknown-pragmas -Wno-unused-variable

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/executable.mk

clean::
	$(RM) -f $(VERFILE_BLT_CPP) $(VERFILE_BLT_C)

