# Set PURE_SKIP to any other value or unset if you want this directory
# to be instrumented by Purify/PureCov/Quantify. base.mk must be included
# **after** PURE_SKIP if it's defined because it's used by base.mk
PURE_SKIP := yes

include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPDEFS := \
	-DLINUX \
	-DENABLE_DEBUG \
	-DTRIL \
	-DLINUX_TARGET \
	-DENVISION \
	-DPHASE_BUILD_PREP \
	-Di686 \
	-DFORCE \
	-DUNIFIED_BUILD \
	-DSTAND_ALONE \
	-DNARROWPROTO  \
	-DXTFUNCPROTO \
	-DC_PLUSPLUS \

CPPFLAGS += \
	-fnon-call-exceptions \
	-fmessage-length=0 \

CPPINCS := \
	-I. \
	-I/vobs/src/include \
	-I/vobs/src/include/DNT \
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
	-I/vobs/diags/include/dev \
	-I/vobs/source/include/dev \
	-I/vobs/source/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/sys/include/user \
	-I/vobs/vars/include/user \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/cosmos/cap \
	-I/vobs/lc-comp/cosmos/stdf/lib/include \
	-I/vobs/lc-comp/core \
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

LIBPATHS := \
		-L/vobs/release/$(ARCH_NAME)/lib64 \
		-Wl,-rpath=/vobs/release/$(ARCH_NAME)/lib64 \
		-Wl,-rpath='$$ORIGIN'/../lib64 \
		-L$(ARCH_DEST)/lib64 \
		-Wl,-rpath=$(ARCH_DEST)/lib64 \
	-L/vobs/vendor/Yacc++/Version2.4/linux/ltx/lib.lnx/gcc323 \
	-L/vobs/release/$(ARCH_NAME)/lib \
	-Wl,--enable-new-dtags \
	-Wl,-z,origin \
	-Wl,-rpath='$$ORIGIN'/../$(LIB) \
	-Wl,-rpath=/vobs/release/$(ARCH_NAME)/lib \
	-L$(ARCH_DEST)/lib \
	-Wl,-rpath=$(ARCH_DEST)/lib \

LIBS := \
	-lCosmLib \
	-lsys \
	-lm \
	-lltx_com \
	-lltx_main \
	-lyxx \
	$(LM_O_LIBS) \
	$(FLEXLM_LIBS) \
	-lnsl \
	-lrt \
	-lnsl \
	-ldl \
	-lcrypt\
	-lrt \
	-lXm \
	-lXt \
	-lX11 \
	-lXext \
	-lXpm \
	-lz \


TARGET := rdbu
BIN_DEST := /vobs/release/$(ARCH_NAME)/bin

ifneq ($(BUILD_TYPE),dbg)
OPTIMIZATION_OPTIONS := 
endif

WOPTIONS := -Wno-parentheses -Wno-sign-compare -Wno-switch -Wno-unknown-pragmas -Wno-unused-variable -Wno-unused-but-set-variable

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/executable.mk
