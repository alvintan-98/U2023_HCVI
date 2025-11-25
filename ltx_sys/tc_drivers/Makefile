include  /vobs/lc-comp/cosmos/environment/make/base.mk

# See SPR137269 for details as to why this is not compiled with optimization options
ifneq "$(BUILD_TYPE)" "dbg"
    OPTIMIZATION_OPTIONS :=
endif

CXXSOURCES := \
	tc_step_bus.cxx \
	tc_tm_ss.cxx \
	tc_drvr_misc.cxx \
	tc_drvr_alarms.cxx \
	extm_rpc.cxx \
	extm_wrapper_engine.cxx \
	extm.cxx \
	extm_dsp_info.cxx

CPPDEFS := \
        -DLINUX_TARGET \

CPPFLAGS += \
        -pthread \
        -fno-builtin \
        -fmessage-length=0 \

CPPINCS := \
	-I. \
	-I.. \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_sys \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_ui \
	-I/vobs/src/include \
	-I/usr/X11R6/include \
	-I/vobs/source/include \
	-I/vobs/lc-comp/core/testerbus \
	-isystem $(BOOST_DIR)/include \

TARGET := tc_drivers

WOPTIONS := -Wno-sign-compare -Wno-unknown-pragmas -Wno-unused-variable

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include  /vobs/lc-comp/cosmos/environment/make/library.mk

