include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := DMDSmcDpin96Diags

CPPINCS := \
	-I$(GPIB_DIR) \


CPPSOURCES := \
	$(LOCAL_DEST)/initDpin96Diag.o \
	$(LOCAL_DEST)/dcInterface.o \
	$(LOCAL_DEST)/taskDpin96Diag.o \
	$(LOCAL_DEST)/CDiagUtil3.o \
	$(LOCAL_DEST)/CDcRefDriverDiag.o \
	$(LOCAL_DEST)/CDcRefCompareDiag.o \
	$(LOCAL_DEST)/CDumpDP96BoardVersions.o \
	$(LOCAL_DEST)/CAdcMeasureDiag.o \
	$(LOCAL_DEST)/CPmuForceMeasureCurrentDiag.o \
	$(LOCAL_DEST)/CPmuForceMeasureVoltageDiag.o \
	$(LOCAL_DEST)/CPmuVForceMeasureDiag.o \
	$(LOCAL_DEST)/CSCCheckBI.o \
	$(LOCAL_DEST)/temp_datalog2.o \
	$(LOCAL_DEST)/CDP96DiagUtil.o \
	$(LOCAL_DEST)/CPeTemperatureDiag.o \
	$(LOCAL_DEST)/CDriverDisableDiag.o \
	$(LOCAL_DEST)/CPmuClampDiag.o \
	$(LOCAL_DEST)/CHiSpeedCmpSwitchDiag.o \
	$(LOCAL_DEST)/CSCMCDramDiag.o \
	$(LOCAL_DEST)/CDMMChecker.o \
	$(LOCAL_DEST)/CDCCalUtil.o \
	$(LOCAL_DEST)/CSCACDiag.o \
	$(LOCAL_DEST)/CSCACChar.o \
	$(LOCAL_DEST)/CSCMCDramDiag2.o \
	$(LOCAL_DEST)/CDiagDisplayUtil2.o \
	$(LOCAL_DEST)/CBaseRegistersDataDiag.o \
	$(LOCAL_DEST)/CPateRegDataDiag.o \
	$(LOCAL_DEST)/CPmuRelayLeakageTest.o \
	$(LOCAL_DEST)/CPmuHVLeakageTest.o \
	$(LOCAL_DEST)/CICVPRAMexMemDataDiag.o \
	$(LOCAL_DEST)/CPEdieTest.o \
	$(LOCAL_DEST)/CSCDynamicFormatLogic.o \
	$(LOCAL_DEST)/CSCMeasurePETemperature.o \
	$(LOCAL_DEST)/CSCOmniDiag.o \
	$(LOCAL_DEST)/CSCOmniPmuVerCal.o \
	$(LOCAL_DEST)/chk_regm.o \
	$(LOCAL_DEST)/smc_chk_regm.o \
	$(LOCAL_DEST)/smc_chk_regm_omni.o \
	$(LOCAL_DEST)/smc_chk_regm_mc.o \
	$(LOCAL_DEST)/smc_chk_trg.o \
	$(LOCAL_DEST)/smc_chk_pg_brac_scf.o \
	$(LOCAL_DEST)/smc_chk_pg_brac_sf.o \
	$(LOCAL_DEST)/CSCScanDiag.o \
	$(LOCAL_DEST)/CDCDriverLeakageTest.o \
	$(LOCAL_DEST)/CSCDmaLoadingDiag.o \
	$(LOCAL_DEST)/CSCDpin96FpgaMemTestBaseClass.o \
	$(LOCAL_DEST)/CSCVmcVecInsertDelete.o \
	$(LOCAL_DEST)/CSCDcmFpgaMemTest.o \
	$(LOCAL_DEST)/CSCVerifyTriggerFromDibu.o \
	$(LOCAL_DEST)/CPmuBusLeakageTest.o \
	$(LOCAL_DEST)/dts2070.o \
	$(LOCAL_DEST)/CSCDts.o \
	$(LOCAL_DEST)/CSCDtsVernierCalVerify.o \
	$(LOCAL_DEST)/CSCDtsVernierCal.o \
	$(LOCAL_DEST)/CSCDtsMeasureC2CSkew.o \
	$(LOCAL_DEST)/CSCCompPulseACCal.o \
	$(LOCAL_DEST)/CSCScanReflectedWave.o \
	$(LOCAL_DEST)/CSCDrvCmpThruEvenOddLB.o \
	$(LOCAL_DEST)/CSCDtsVernierLinearityError.o \
	$(LOCAL_DEST)/Dpin96BiFifoTest.o \
	$(LOCAL_DEST)/Dpin96TimingTestBaseClass.o \
	$(LOCAL_DEST)/CSCMCDramDiagNew.o \
	$(LOCAL_DEST)/CSCMCDcmDiagNew.o \
	$(LOCAL_DEST)/CACWideSkew.o \
	$(LOCAL_DEST)/CSCCompareSideWideSkew.o \
	$(LOCAL_DEST)/CSCSlot2SlotTimingCal.o \
	$(LOCAL_DEST)/CSCDpin96DiagBpDMA64.o \
	$(LOCAL_DEST)/CSCScramblerFuncTest.o \
	$(LOCAL_DEST)/CSCDpin96DCMXferDiag.o \
	$(LOCAL_DEST)/CSCAcCalDefault2Eeprom.o \
	$(LOCAL_DEST)/CSCDpin96ConCurrCounter.o \
	$(LOCAL_DEST)/CSCVaryEOWidth.o \
	$(LOCAL_DEST)/CSCDTSCompareDeSkew.o \
	$(LOCAL_DEST)/CSCCompareModeDeskew.o \
	$(LOCAL_DEST)/CSCADCControllerDiag.o \
	$(LOCAL_DEST)/CSCRelayBoard.o \
	$(LOCAL_DEST)/CrashSMC.o \
	$(LOCAL_DEST)/CSCDcmApgConcurrent.o \
	$(LOCAL_DEST)/CSCDTSDriveDeSkew.o \
	$(LOCAL_DEST)/CSCCompareLevel.o \
	$(LOCAL_DEST)/CSCLimitCheckingLogger.o \
	$(LOCAL_DEST)/CSCDPIN96LoggingTdrEngine.o \
	$(LOCAL_DEST)/CSCDtsTdrTrial.o \
	$(LOCAL_DEST)/CSCTempBaseline.o \
	$(LOCAL_DEST)/CSCFixtureCal.o \
	$(LOCAL_DEST)/CSCDTSDrvCmpDeskew.o \
	$(LOCAL_DEST)/CSCDcmDeserDiag.o \
	$(LOCAL_DEST)/CSCDeskewValidation.o \
	$(LOCAL_DEST)/CSCCreateDeskewFile.o \
	$(LOCAL_DEST)/CSCLogCalRam.o \
	$(LOCAL_DEST)/CSCDpin96Exceptions.o \
	$(LOCAL_DEST)/CSCDutIoTest.o \
	$(LOCAL_DEST)/CSCIncidentEdgeCal.o \
	$(LOCAL_DEST)/CSCRegWriteStress.o \
	$(LOCAL_DEST)/RelativeLimiter.o \

LIBS := \
	-lDMDacCalManager \
	-lDMDDmm \
	-lDMDDevice \
	-lDMDEEPROM \
	-lDMDServices \
	-lDMDDiags \
	-lDcCal \
	-lDMDDiagCommon \
	-lDMDcscCommon \
	-lexec \
	-lvars \
	-lidrivers \
	-lTesterBus \
	$(ANTLR_DIR)/lib/libantlr.a \
	-lCosmLib \
	-lpthread \
	-lGpibWrapper \

LDFLAGS += \
	-Wl,--no-allow-shlib-undefined \

include /vobs/lc-comp/cosmos/environment/make/library.mk
