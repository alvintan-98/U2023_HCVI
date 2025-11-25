include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := MsdMemUtils

CPPSOURCES := \
	Board.cpp \
	PMM.cpp	\
	CMemory.cpp	\
	SNM.cpp	\
	SNMData.cpp \

CPPINCS := \
	-I. \
	-I.. \
	-I/vobs/ltx_libs \
	-I/vobs/src/include \
	-I/usr/X11R6/include \
	-I/vobs/lc-comp/core/testerbus \
	-I/vobs/ltx_drivers/msd/Core/Include \
	-I/vobs/testscape \
	-I/vobs/ltx_mtp \

CPPFLAGS += \
	-fno-builtin \
	-fpermissive \
	-fmessage-length=0 \
	-fno-builtin \
    -fnon-call-exceptions \

CPPDEFS := \
	-pthread \
	-DHOME_COMPILE \
	-DLINUX_TARGET \
	\

LDFLAGS += \
	-pthread \

WOPTIONS := -Wno-parentheses -Wno-unused-but-set-variable

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
