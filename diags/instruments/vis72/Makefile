include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/lc-comp/cosmos/environment/make/subdirs.mk
include /vobs/build/make/revisions.mk

TARGET := pmvix_dcv

UTSO := pmvix_DCV.so

#REGTEST_HEADERS := PHX_MP1_RegTest.h

CPPSOURCES := \
	$(wildcard *.cpp */*.cpp) \

CPPINCS := \
	-I/vobs/diags/instruments/vis72 \
	-I/vobs/diags/instruments/vis72/vis72_vi_dv \
	-I/vobs/diags/instruments/vis72/shared \
	-I/vobs/idrivers/support_lib/include/vis72 \
        -I/vobs/idrivers \
	-I/vobs/idrivers/config/phx_vis72 \
	-I/vobs/idrivers/cbit/pmvix_cbit \
	-I/vobs/idrivers/tmu/pmvix_tmu_lb \
	-I/vobs/idrivers/XDB/Phoenix/derived/registers \
	-I/vobs/idrivers/config \
	-I/vobs/idrivers/config/systems \
	-I/vobs/idrivers/config/systems/phx_system \
	-I/vobs/idrivers/config/infrastructures/PhxInfrastruc/globals \
	-I/vobs/idrivers/dmm/diag \
	-I/vobs/diags/libdiags/DcvUtils \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/core/testerbus \
	-I/vobs/diags \
	-I/vobs/diags/include \
	-I$(GSL_DIR)/include \

LIBPATHS := \
	-L$(ARCH_DEST)/plugins/config/optional/PHX/vis72/$(IDRIVERS_REVISION) \
	-Wl,-rpath='$$ORIGIN'/../../../../config/optional/PHX/vis72/$(IDRIVERS_REVISION) \
	-L$(ARCH_DEST)/plugins/idrivers/required/vi/diag/$(IDRIVERS_REVISION) \
	-Wl,-rpath='$$ORIGIN'/../../../../idrivers/required/vi/diag/$(IDRIVERS_REVISION) \
	-L/vobs/release/$(ARCH_NAME)/$(LIB) \
	-Wl,-rpath='$$ORIGIN'/../../../../../$(LIB) \
	-L$(ARCH_DEST)/plugins/support/vi/$(IDRIVERS_REVISION) \
	-Wl,-rpath='$$ORIGIN'/../../../../support/vi/$(IDRIVERS_REVISION)/ \

LIBS := \
	-lDiagCommonSupport \
	-lpthread \
	-ldiags \
	-lTesterBus \
	-lInstrGeneric \
	-lDCVDatalog \
	-lLTXC_PHX_PMVIx \
	-lgsl \
	-lgslcblas \
	-lDcvApi \
	-lidrivers \
	-lobjects \
	-lvi \
	-lCosmLib \
	-lCoreLib \
	-lev_com \
	-lxs_diags \
	-lltx_com \
	-lltx_mtp_exec \
	-lexec \
	-lsupportViPmviIdriver \

LDFLAGS += \
	-Wl,--no-allow-shlib-undefined \

WOPTIONS := -Wno-sign-compare -Wno-switch -Wno-unused-variable -Wno-maybe-uninitialized

UNAFILES := vis72_brd_chk.una  vis72_vi_cal.una  vis72_vi_dv.una  vis72_vi_vrf.una

include /vobs/lc-comp/cosmos/environment/make/diag_common.mk

$(LOCAL_DEST)/check/MP1_RegisterTest.o: $(REGTEST_HEADERS)


