include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES := \
	Basics.cpp \
	Output.cpp \
	rdbu_tms.cpp \
	String.cpp \
	OutputCode.cpp \
	RDBUParse.cpp \
	StringArray.cpp \

CPPDEFS := \
	-DLINUX \
	-DENABLE_DEBUG \
	-DLINUX_TARGET \
	-DTRIL \
	-DENVISION  \
	-DPHASE_BUILD_PREP \
	-Di686 \
	-DFORCE  \
	-DSTAND_ALONE \
	-DNARROWPROTO \
	-DXTFUNCPROTO \
	-DC_PLUSPLUS \

CPPFLAGS += \
	-fnon-call-exceptions \
	-fmessage-length=0 \

CPPINCS := \
	-I. \
	-I/vobs/src/include \
	-I/vobs/src/include/VX6 \
	-I/vobs/source/include \
	-I/vobs/bifs \
	-I/vobs/idrivers/include \
	-I/vobs/objects/include \
	-I/vobs/sys/include \
	-I/vobs/vars/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/objects/include/dev \
	-I/vobs/sys/include/dev \
	-I/vobs/vars/include/dev \
	-I/vobs/source/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/sys/include/user \
	-I/vobs/vars/include/user \
	-I/vobs/diags/include/dev \
	-I/vobs/source/include/dev \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/lc-comp/cosmos/cosmlib \
	-I/vobs/lc-comp/cosmos/cap \
	-I/vobs/lc-comp/cosmos/stdf/lib/include \
	-I/vobs/lc-comp/core/corelib \
	-I/vobs/lc-comp/core/testerbus \
	-I/vobs/lc-comp/core/instrument_generic \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_sys \
	-I/vobs/ltx_ui \
	-I/vobs/src \
	-I/usr/X11R6/include \

TARGET := rdbu_tms

LIBPATHS := \
	-L$(ARCH_DEST)/$(LIB) \
	-Wl,--enable-new-dtags \
	-Wl,-z,origin \
	-Wl,-rpath='$$ORIGIN'/../$(LIB) \

LIBS := \
	-lm \
	-lyxx \
	-lltx_com \
	/vobs/release/$(ARCH_NAME)/$(LIB)/libltx_main.a \
	-lnsl \
	-ldl \
	-lcrypt\
	-lyxx \

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/executable.mk
