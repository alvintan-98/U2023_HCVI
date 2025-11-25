include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/lc-comp/cosmos/environment/make/subdirs.mk

UTSO := fxtmu_DCV.so

#CPPSOURCES := \
#	$(wildcard *.cpp cal/*.cpp check/*.cpp verify/*.cpp common/*.cpp) \

# For purposes of incremental development, the cpp files are listed by name.
# Before the project is complete, the list should use the wildcards shown
# above.
CPPSOURCES := \
  $(wildcard *.cpp) \
  check/tmuck_init.cpp \
  check/fxtmu_check_wrappers.cpp \
  check/VcoPreCal.cpp \
  check/Fxtmu_period.cpp \
  check/Fxtmu_util.cpp \
  check/Tmbdfx_Eeprom.cpp \
  check/Tmbdfx_IDTest.cpp \
  check/Tmbdfx_Temp.cpp \
  check/Tmbdfx_DataBus.cpp \
  check/Tmbdfx_Register.cpp \
  check/TmbdTmuClkCheck.cpp \
  check/tmuckImpedanceTest.cpp \
  check/TmbdPulseWidth.cpp \
  check/TmbdScopeStartMux.cpp \
  check/TmbdScopeStopMux.cpp \
  check/TmbdScopeSyncBus.cpp \
  check/TmbdScopePecStartMux.cpp \
  check/TmbdScopePecStopMux.cpp \
  check/TmbdScopePecTriggerMux.cpp \
  check/Fxtmu_idtest.cpp \
  check/Fxtmu_pw_sshot.cpp \
  check/Fxtmu_delay_sshot.cpp \
  check/Fxtmu_multi_tmu.cpp \
  check/Fxtmu_freq.cpp \
  check/Fxtmu_duty.cpp \
  check/tmuDatalog.cpp \
  check/TmbdScopeTriggerMux.cpp \
  check/TmbdScopeControl.cpp \
  check/TmbdOpenCircuitTest.cpp \
  check/TmbdProtectionClamp.cpp \
  check/TmbdRiseFallTime.cpp \
  check/TmpHysteresis.cpp \
  check/TmbdBurstRead.cpp \
  check/TmbdStreamingData.cpp \
  check/TmpAutoRetrig.cpp \
  check/TmpEventSkip.cpp \
  check/Tmbdfx_SyncBus.cpp \
  check/TmbdGlobalClk.cpp \
  check/TmbdScopeControl.cpp \
  check/TmbdConnectivity.cpp \
  check/TmbdTrigConnectivity.cpp \
  check/TmbdFrequency.cpp \
  check/TmbdPeriod.cpp \
  check/TmbdDutyCycle.cpp \
  check/tmuckDutIO.cpp \
  cal/fxtmu_cal_wrappers.cpp \
  cal/StdTimeCalVX6.cpp \
  verify/fxtmu_vrf_wrappers.cpp \

CPPINCS := \
  -I/vobs/bifs/include/user  \
  -I/vobs/diags/include  \
  -I/vobs/diags/instruments/fx_tmu/check  \
  -I/vobs/diags/instruments/fx_tmu/cal  \
  -I/vobs/diags/instruments/fx_tmu/verify  \
  -I/vobs/diags/instruments/fx_tmu/common  \
  -I/vobs/idrivers/config  \
  -I/vobs/idrivers/include  \
  -I/vobs/idrivers/include/dev  \
  -I/vobs/idrivers/include/user  \
  -I/vobs/lc-comp/core  \
  -I/vobs/lc-comp/cosmos  \
  -I/vobs/ltx_drivers  \
  -I/vobs/ltx_drivers/msd/etic  \
  -I/vobs/ltx_libs  \
  -I/vobs/ltx_mtp  \
  -I/vobs/ltx_ui  \
  -I/vobs/objects/include  \
  -I/vobs/objects/include/dev  \
  -I/vobs/objects/include/user  \
  -I/vobs/source/include  \
  -I/vobs/source/include/dev  \
  -I/vobs/source/include/user  \
  -I/vobs/src/include  \
  -I/vobs/src/include/IDrivers  \
  -I/vobs/src/include/VX6  \
  -I/vobs/src/diags/test_methods/DCV/connect_ck  \
  -I/vobs/testscape  \
  -I/vobs/testscape/Source  \
  -I/vobs/testscape/Source/Core  \
  -I/vobs/testscape/Source/Core/SolarisPort  \
  -I/vobs/testscape/Source/Core/StepDll   \
  -I/vobs/testscape/Source/Core/StiUtil  \
  -I/vobs/testscape/Source/IDrivers  \
  -I/vobs/testscape/Source/IDrivers/Inventory  \
  -I/vobs/vars/include/dev  \
  -I/vobs/vars/include/user  \
  -I/vobs/cx_test_programs/Maintenance/DutSiteCommon/dcv_loadboard  \
  -I/vobs/src/diags/x_series/fx_digital/digital_cal/test_methods \
  -I/vobs/idrivers/support_lib/include \
	-I/vobs/objects \
	-I/vobs/src \
	-I/vobs/vars \
  
# These CPP flags were present in the Envision build logs.  Only those that
# actually influence the compilation were kept for Unison.  In other words,
# flags that are not required for a clean compile were discarded.
CPPDEFS += \
	-DLINUX  \
	-DLINUX_TARGET  \
	-DEXCLUDE_DATACORE \
	-DPHASE_EXEC_TOOLS=1  \
	-DFX1  \

LIBPATHS := \
	-L/vobs/release/$(ARCH_NAME)/plugins/hw/optional/PHX \

LIBS := \
	-lDiagCommonSupport \
	-lpthread \
	-lTesterBus \
	-lInstrGeneric \
	-lDCVDatalog \
	-lxs_diags \
	-lxs_exec \
	-ltpa \
	-ltpa_hw \
	-lmsdETIC_hw \
	-lMsdPattern \
	-lMsdClassUtils \
	-lMsdMemUtils \
	-loem_g \
	-lovi_g \
	-lxs_digital_support \
	-lutl_digital \
	-lxs_pattern_translator \
	-lidrivers \
	-lobjects \
	-lev_com \
	-lltx_com \
	-lltx_mtp_exec \
	-lexec_hw \
	-lexec \

LDFLAGS += \
	-Wl,--no-allow-shlib-undefined \

WOPTIONS := -Wno-parentheses -Wno-sign-compare -Wno-switch -Wno-unknown-pragmas -Wno-unused-variable -Wno-maybe-uninitialized

#Block generation of .una files
NO_UNA_GEN := 1

include /vobs/lc-comp/cosmos/environment/make/diag_common.mk

