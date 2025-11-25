include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET    := evxaSingle
AR_TARGET := evxaSingle

CXXSOURCES := \
	build_info.cxx \
	EVXASingle.cxx \
	ConnectionImplSingle.cxx \
	TesterConnectionSingle.cxx \
	TestheadConnectionSingle.cxx \
	ProgramControlSingle.cxx \
	StateNotificationSingle.cxx \
	EvxioStreamsClientSingle.cxx \
	ConnectionImplMiscSingle.cxx \
	EVXAInternalStatusSingle.cxx \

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
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/core/testerbus \
	-isystem $(BOOST_DIR)/include \

CPPFLAGS += \
	-pthread \
	-fno-builtin \
	-fpermissive\
	-fmessage-length=0 \
    -fnon-call-exceptions \

LIBS := \
	-lltx_mtp_sun \
	-lclasslib \
	-lltx_util \

WOPTIONS := -Wno-sign-compare -Wno-unused-but-set-variable -Wno-unused-variable

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk

build_info.cxx:
	/vobs/ltx_libs/bld_tools/buildInfo.ksh > $@

clean::
	$(RM) -f build_info.cxx
	$(RM) -f $(DIR_LINK)

