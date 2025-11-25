include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES := \
	profiler_metrics.cpp \

CPPDEFS := \
	-DLINUX  \
	-DENABLE_DEBUG \
	-DTRIL \
	-DLINUX_TARGET \
	-DENVISION \
	-DSTAND_ALONE \
	-DPHASE_SA_TOOLS \
	-Di686 \
	-DFORCE \
	-DUNIFIED_BUILD  \
	-DNARROWPROTO \
	-DXTFUNCPROTO \
	-DC_PLUSPLUS \

CPPINCS := \
	-I. \
	-I/vobs/src \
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
	-I/usr/X11R6/include \
	-I/vobs/release/include \

CPPFLAGS += \
	-fnon-call-exceptions \
	-fmessage-length=0 \

LIBPATHS := \
	-L$(ARCH_DEST)/$(LIB) \
	-Wl,--enable-new-dtags \
	-Wl,-z,origin \
	-L/usr/X11R6/lib \

LIBS := \
	-lltx_com \
	-lm \
	-lXm\
	-lXt \
	-lX11 \
	-lXext \
	-lXpm \
	-lnsl \
	-ldl \
	-lcrypt \
	-lyxx \
	$(LICENSING_LIBRARY_ARGS) \

TARGET := profiler_metrics

WOPTIONS := -Wno-sign-compare

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/executable.mk

