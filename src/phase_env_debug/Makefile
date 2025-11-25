include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := env_debug

CXXSOURCES := GetLibraryRevision.cxx \
	ShmLeak.cxx

CPPDEFS := \
	-fnon-call-exceptions \
	-DDEBUG_BUILD \
	-DLINUX \
	-DENABLE_DEBUG \
	-DTRIL \
	-DLINUX_TARGET \
	-DENVISION \
	-DENVISION_TC \
	-DPHASE_ENV_DEBUG \
	-Di686 \
	-DFORCE \
	-DUNIFIED_BUILD \
	-DPHASE_EV_COM \
	-DPHASE_ENV_DEBUG \
	-DENV_DEBUG \
	-DNARROWPROTO \
	-DXTFUNCPROTO \
	-DC_PLUSPLUS \

CPPINCS := \
	-I. \
	-I/vobs/src/4gl/base/shmptr/ShmDebug \
	-I/vobs/src/4gl/base/shmptr \
	-I/vobs/src/rtm \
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
	-I/vobs \
	-I/vobs/lc-comp/cosmos/cosmlib \
	-I/vobs/lc-comp/cosmos/cap \
	-I/vobs/lc-comp/cosmos/stdf/lib/include \
	-I/vobs/lc-comp/core/corelib \
	-I/vobs/lc-comp/core/testerbus \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_sys \
	-I/vobs/ltx_ui \
	-I/vobs/diags/include/dev \
	-I/vobs/source/include/dev \
	-I/usr/X11R6/include \
	-I/vobs/src \
	-isystem $(BOOST_DIR)/include \

WOPTIONS := -Wno-switch

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk

