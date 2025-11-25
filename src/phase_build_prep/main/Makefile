include /vobs/lc-comp/cosmos/environment/make/base.mk

CXXSOURCES := \
	LicenseMgr/main.cxx \

CPPDEFS := \
	-DLINUX \
	-DENABLE_DEBUG \
	\
	\
	-DTRIL \
	-DLINUX_TARGET \
	-DENVISION \
	-DPHASE_BUILD_PREP \
	-Di686 \
	-DFORCE \
	-DUNIFIED_BUILD \
	-DFLEXLM_VERSION_6 \
	-DNARROWPROTO \
	-DXTFUNCPROTO \
	-DC_PLUSPLUS \
 
CPPFLAGS += \
	-fnon-call-exceptions \
	-fmessage-length=0 \

CPPINCS := \
	-I. \
	-I/vobs/stage0/flexlm/v10.8.0.1/machind \
	-I/vobs/stage0/DevArea \
	-I/vobs/ltx_mtp/mtplib \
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

include /vobs/lc-comp/cosmos/environment/make/compile.mk

AR_TARGET := ltx_main

include /vobs/lc-comp/cosmos/environment/make/library.mk











