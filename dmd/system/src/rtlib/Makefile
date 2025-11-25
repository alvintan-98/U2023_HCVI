include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := DMDcscRT

CPPSOURCES := \
	rt_cal.cpp \
	rt_convert.cpp \
	rt_globals.cpp \
	rt_i960.cpp \
	rt_kalos_init.cpp \
	rt_pg_asm.cpp \
	rt_pg_cg.cpp \
	rt_pg_chan_mux.cpp \
	rt_pg_comm_ram.cpp \
	rt_pg_ctrl.cpp \
	rt_pg_dg.cpp \
	rt_pg_emu.cpp \
	rt_pg_flg.cpp \
	rt_pg_hist.cpp \
	rt_pg_mdut.cpp \
	rt_pg_misc_ctr.cpp \
	rt_pg_init.cpp \
	rt_pg_internal.cpp \
	rt_pg_ir.cpp \
	rt_pg_scram.cpp \
	rt_pg_topo.cpp \
	rt_tg.cpp \
	rt_uram.cpp \
	rt_utility.cpp \
	dmdInterface.cpp \
	rt_vp.cpp \
	rt_search.cpp \
	cstring.cpp \
	binconv.cpp \
	rt_mc.cpp \
	CSCKalosRT.cpp \
	OmniUramImage.cpp

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/dmd \
	-I/vobs/dmd/system/src/rtlib \
	-I/vobs/dmd/system/include \
	-I/vobs/dmd/system/include/common \
	-I/vobs/dmd/system/include/device \
	-I/vobs/dmd/system/include/rtlib \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \


CPPDEFS := \
	-DDIAMOND_LINUX \
	-DRHEL4 \
	-DKalos_Tester \
	-DLINUX \
	-DDSIM \
	-DDPIN96_REV_C

LIBS := \
	-lDMDcscCommon \
	-lInstrGeneric \
	-lTesterBus \
	-lCosmLib \

ifeq "$(BUILD_TYPE)" "dbg"
	CPPDEFS += -DDEBUG_MODE
else
	CPPDEFS += -DRELEASE_MODE
endif

WOPTIONS := -Wno-sign-compare -Wno-unused-but-set-variable -Wno-unused-variable

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
