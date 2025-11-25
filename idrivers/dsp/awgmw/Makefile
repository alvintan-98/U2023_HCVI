include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

PLUGIN_LIB_DEST := $(ARCH_DEST)/plugins/idrivers/required/dsp/awgmw/$(IDRIVERS_REVISION)

CPPDEFS:= -DC_PLUSPLUS -DDIAMOND_LINUX

CPPINCS := \
	-I/vobs/dmd \
	-I/vobs/dmd/system/include \
	-I/vobs/dmd/system/include/utl_support \
	-I/vobs/dmd/system/include/common \
	-I/vobs/dmd/system/include/device \
	-I/vobs/dmd/system/include/services \
	-I/vobs/dmd/system/src/multiWaveEight/independent \
	-I/vobs/dmd/system/src/multiWaveEight/type \
	-I/vobs/idrivers/support_lib/include/d96 \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/idrivers \
	-I/vobs/idrivers/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/vars \
	-I/vobs/vars/include/user \
	-I/vobs/source/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include \
	-I/vobs/objects/include \
	-I/vobs/vars/include \
	-I/vobs/source/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/vars/include/dev \
	-I/vobs/src/include \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_ui \
	-I/vobs/src \
	-isystem $(BOOST_DIR)/include \

LIBS := \
	-ldmdmw_support \
	-lDMDServicesMultiWave \
	-lDMDIndependentMultiWave \
	-lDMDawt_dsp_cpp \
	-lTesterBus \

WOPTIONS := -Wno-unused-variable -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/idriver.mk
include /vobs/lc-comp/cosmos/environment/make/subdirs.mk
