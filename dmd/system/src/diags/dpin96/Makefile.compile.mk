include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES := \
	CACWideSkew.cpp \
	CSCRegWriteStress.cpp \
	CAdcMeasureDiag.cpp \
	CBaseRegistersDataDiag.cpp \
	CDCAdcCal.cpp \
	CDCCalCommon.cpp \
	CDCCalUtil.cpp \
	CDCDacCmpLevelCalParallel.cpp \
	CDCDmmLevelChar.cpp \
	CDCDriverLeakageTest.cpp \
	CDCDrvLevelCal.cpp \
	CDCDrvLevelCalParallel.cpp \
	CDCExtCal.cpp \
	CDCGndLevelCal.cpp \
	CDCLevelFV16Cal.cpp \
	CDCPpmuCalFI.cpp \
	CDCPpmuCalMI_Comp.cpp \
	CDCPpmuCalMI_Comp_ls.cpp \
	CDCPpmuCalMI.cpp \
	CDCPpmuCalMI_ls.cpp \
	CDCPpmuCalMV.cpp \
	CDcRefCompareDiag.cpp \
	CDcRefDriverDiag.cpp \
	CDCResCal.cpp \
	CDCVrefCal.cpp \
	CDiagDisplayUtil2.cpp \
	CDiagUtil2.cpp \
	CDiagUtil3.cpp \
	CDiagUtil.cpp \
	CDMMChecker.cpp \
	CDP96DiagUtil.cpp \
	CDPIN96PipelineCal.cpp \
	CDriverDisableDiag.cpp \
	cd_rnd_trip.cpp \
	cd_tg.cpp \
	CDumpDP96BoardVersions.cpp \
	CHiSpeedCmpSwitchDiag.cpp \
	chk_pg_utility.cpp \
	chk_regm.cpp \
	chk_regm_save_rstr.cpp \
	CICVPRAMexMemDataDiag.cpp \
	CParams.cpp \
	CPateRegDataDiag.cpp \
	CPEdieTest.cpp \
	CPeTemperatureDiag.cpp \
	CPmuBusLeakageTest.cpp \
	CPmuClampDiag.cpp \
	CPmuForceMeasureCurrentDiag.cpp \
	CPmuForceMeasureVoltageDiag.cpp \
	CPmuRelayLeakageTest.cpp \
	CPmuHVLeakageTest.cpp \
	CPmuVForceMeasureDiag.cpp \
	CrashSMC.cpp \
	CRedirect_cout.cpp \
	CSCAcCalDefault2Eeprom.cpp \
	CSCACChar.cpp \
	CSCACDiag.cpp \
	CSCADCControllerDiag.cpp \
	CSCCaldiagInit.cpp \
	CSCCheckBI.cpp \
	CSCCompareLevel.cpp \
	CSCCompareModeDeskew.cpp \
	CSCCompareSideWideSkew.cpp \
	CSCCompPulseACCal.cpp \
	CSCCreateDeskewFile.cpp \
	CSCDacCal.cpp \
	CSCDcmApgConcurrent.cpp \
	CSCDcmDeserDiag.cpp \
	CSCDcmFpgaMemTest.cpp \
	CSCDeskewValidation.cpp \
	CSCDmaLoadingDiag.cpp \
	CSCDpin96ConCurrCounter.cpp \
	CSCDpin96DCMXferDiag.cpp \
	CSCDpin96DiagBpDMA64.cpp \
	CSCDpin96Exceptions.cpp \
	CSCDpin96FpgaMemTestBaseClass.cpp \
	CSCDPIN96LoggingTdrEngine.cpp \
	CSCDrvCmpThruEvenOddLB.cpp \
	CSCDTSCompareDeSkew.cpp \
	CSCDts.cpp \
	CSCDTSDriveDeSkew.cpp \
	CSCDTSDrvCmpDeskew.cpp \
	CSCDtsMeasureC2CSkew.cpp \
	CSCDtsTdrTrial.cpp \
	CSCDtsVernierCal.cpp \
	CSCDtsVernierCalVerify.cpp \
	CSCDtsVernierLinearityError.cpp \
	CSCDutIoTest.cpp \
	CSCDynamicFormatLogic.cpp \
	CSCFixtureCal.cpp \
	CSCIncidentEdgeCal.cpp \
	CSCK2420Meter.cpp \
	CSCLimitCheckingLogger.cpp \
	CSCLogCalRam.cpp \
	CSCMCDcmDiagNew.cpp \
	CSCMCDramDiag2.cpp \
	CSCMCDramDiag.cpp \
	CSCMCDramDiagNew.cpp \
	CSCMeasurePETemperature.cpp \
	CSCOmniDiag.cpp \
	CSCOmniPmuVerCal.cpp \
	CSCPathResistanceCal.cpp \
	CSCRelayBoard.cpp \
	CSCScanDiag.cpp \
	CSCScanReflectedWave.cpp \
	CSCScramblerFuncTest.cpp \
	CSCSlot2SlotTimingCal.cpp \
	CSCTempBaseline.cpp \
	CSCVaryEOWidth.cpp \
	CSCVerifyTriggerFromDibu.cpp \
	CSCVersionDcCal.cpp \
	CSCVersionDiags.cpp \
	CSCVmcVecInsertDelete.cpp \
	dcInterface.cpp \
	Dpin96BiFifoTest.cpp \
	Dpin96TimingTestBaseClass.cpp \
	DPRegDef.cpp \
	dts2070.cpp \
	initDpin96Cal.cpp \
	initDpin96Diag.cpp \
	RegDef.cpp \
	Regmem.cpp \
	RelativeLimiter.cpp\
	smc_chk_pg_brac_scf.cpp \
	smc_chk_pg_brac_sf.cpp \
	smc_chk_regm.cpp \
	smc_chk_regm_mc.cpp \
	smc_chk_regm_omni.cpp \
	smc_chk_trg.cpp \
	taskDpin96Cal.cpp \
	taskDpin96Diag.cpp \
	temp_datalog2.cpp \
	temp_datalog.cpp \

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/dmd \
	-I/vobs/dmd/system/include \
	-I/vobs/dmd/system/src/multiWaveEight/type \
	-I/vobs/dmd/system/src/multiWaveEight/card \
	-I/vobs/dmd/system/src/multiWaveEight/independent \
	-I/vobs/dmd/system/include/common \
	-I/vobs/dmd/system/include/device \
	-I/vobs/dmd/system/include/device/regsim \
	-I/vobs/dmd/system/include/services/DPIN96 \
	-I/vobs/dmd/system/include/services/EEPROM \
	-I/vobs/dmd/system/include/services \
	-I/vobs/dmd/system/include/diags \
	-I/vobs/dmd/system/include/diags/common \
	-I/vobs/dmd/system/include/diags/dibu \
	-I/vobs/dmd/system/include/diags/ldis \
	-I/vobs/dmd/system/include/diags/dps16 \
	-I/vobs/dmd/system/include/diags/dpin96 \
	-I/vobs/dmd/system/include/hpmeter \
	-I/vobs/dmd/system/include/rtlib \
	-I$(XERCES_DIR)/include \
	-I/vobs/dmd/system/include/services/CalManager \
	-I/vobs/dmd/system/include/dc \
	-I/vobs/vars/include \
	-I/vobs/vars/include/user \
	-I/vobs/source/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/objects/include \
	-I/vobs/objects/include/dev \
	-I/vobs/objects/include/user \
	-I/vobs/idrivers \
	-I/vobs/idrivers/include \
	-I/vobs/idrivers/include/user \
	-I/vobs/diags/include \
	-I/vobs/src \
	-I/vobs/src/include \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_sys \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_ui \
	-I/vobs/testscape/Source/Core/StiUtil \
	-I/vobs/idrivers/XDB/DMD/derived \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/core/instrument_generic \
	-I/vobs/lc-comp/core/testerbus \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/cosmos/cosmlib/time \
	-I$(GPIB_DIR) \

CPPDEFS := \
	-DDIAMOND_LINUX \
	-DRHEL4 \
	-DLINUX \
	-DADC_9_TO_10_5_CHANGE

LIBS := \
	-lGpibWrapper \

ifeq "$(BUILD_TYPE)" "dbg"
    CPPDEFS += -DDEBUG_MODE
else
    CPPDEFS += -DNDEBUG -DRELEASE_MODE
endif

WOPTIONS := -Wno-parentheses -Wno-sign-compare -Wno-switch -Wno-unused-variable -Wno-array-bounds

include /vobs/lc-comp/cosmos/environment/make/compile.mk

library:: $(CPPOBJECTS)

