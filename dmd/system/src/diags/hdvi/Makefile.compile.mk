include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES := \
	dcInterface.cpp \
	CSCHDVITaskBase.cpp \
	CSCHDVIVerifyTaskBase.cpp \
	CSCHDVICSVSupport.cpp \
	CSCHDVICalibrationTaskBase.cpp \
    HDVICal/initHDVICal.cpp \
    HDVICal/CSCHDVICalDataset.cpp \
    HDVICal/CSCHDVICalUtilities.cpp \
    HDVICal/CSCHDVICalibration.cpp \
    HDVICal/CSCHDVIPASCalibration.cpp \
    HDVICal/CSCHDVICalInfo.cpp \
	HDVIDiag/initHDVIDiag.cpp \
	HDVIDiag/CSCHDVIDummyDiag.cpp \
	HDVIDiag/CSCHDVIDiags.cpp \
	HDVIDiag/CSCHDVIFlash.cpp \
	HDVIDiag/CSCHDVIDiagCommunication.cpp \
	HDVIDiag/CSCHDVIDIAGVISWaveform.cpp \
	HDVIDiag/CSCHDVIDIAGPASWaveform.cpp \
	HDVIDiag/CSCHDVIUse_Cal_Sets.cpp \
	HDVIDiag/CSCHDVISpan_Check.cpp \
	HDVIDiag/CSCHDVIGang_Check.cpp \
	HDVIDiag/CSCHDVIDiagReset.cpp \
	HDVIDiag/CSCHDVIDiagSRam.cpp \
	HDVIDiag/CSCHDVICheck_Gang_Relay.cpp \
	HDVIDiag/CSCHDVIVerifyIFVM.cpp \
	HDVIDiag/CSCHDVIVerifyVFIM.cpp \
	HDVIDiag/CSCHDVIVerifyIFIM.cpp \
	HDVIDiag/CSCHDVIVerifyVFVM.cpp \
	HDVIDiag/CSCHDVIVerifyVClamps.cpp \
	HDVIDiag/CSCHDVIVerifyIClamps.cpp \
	HDVIDiag/CSCHDVIVerifyPAS.cpp \
	HDVIDiag/CSCHDVIDiagCalResistors.cpp \
	HDVIDiag/CSCHDVIDiagVISCaptureMemory.cpp \
	HDVIDiag/CSCHDVIDiagEventCheck.cpp \
	HDVIDiag/CSCHDVIDiagAlarmCheck.cpp \
	HDVIDiag/CSCHDVIDIAGADC.cpp \
	HDVIDiag/CSCHDVIDiagRelayMatrix.cpp \
	HDVIDiag/CSCHDVIDiagDacCor.cpp \
	HDVIDiag/CSCHDVILeakage.cpp \
	HDVIDiag/CSCHDVIDifferential.cpp \
	HDVIDiag/CSCHDVIDiagShadows.cpp \
	HDVIDiag/CSCHDVIVerifyVMDiff.cpp \
	HDVIDiag/CSCHDVIDiagDMM3458A.cpp \
	HDVIDiag/CSCHDVIPASBaseline.cpp \
	HDVIDiag/CSCHDVIDiagDutIO.cpp \
	HDVIDiag/CSCHDVICleanUp.cpp \
	HDVIDiag/CSCHDVIVerifyResource.cpp \
	HDVIDiag/CSCHDVISROutCheck.cpp \
	HDVIDiag/CSCHDVIScreenDACOffset.cpp \
	HDVIDiag/CSCHDVIDiagTestDIB.cpp \
	HDVIDiag/CSCHDVIDiagContinuityTest.cpp \

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I$(XERCES_DIR)/include \
	-I/vobs/diags/include \
	-I/vobs/diags/common/DcvPmu \
	-I/vobs/diags/libdiags/thctl_DcvPmu \
	-I/vobs/dmd \
	-I/vobs/dmd/distribution/nigpib/0.8.6 \
	-I/vobs/dmd/system/include \
	-I/vobs/dmd/system/include/common \
	-I/vobs/dmd/system/include/dc \
	-I/vobs/dmd/system/include/device \
	-I/vobs/dmd/system/include/diags \
	-I/vobs/dmd/system/include/diags/common \
	-I/vobs/dmd/system/include/diags/hdvi \
	-I/vobs/dmd/system/include/hpmeter \
	-I/vobs/dmd/system/include/rtlib \
	-I/vobs/dmd/system/include/services \
	-I/vobs/dmd/system/include/services/CalManager \
	-I/vobs/dmd/system/include/services/DPIN96 \
	-I/vobs/dmd/system/include/services/EEPROM \
	-I/vobs/dmd/system/src/diags/hdvi \
	-I/vobs/idrivers \
	-I/vobs/idrivers/include \
	-I/vobs/src/include \
	-I/vobs/idrivers/include/user \
	-I/vobs/idrivers/XDB/Phoenix/derived \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/core/instrument_generic \
	-I/vobs/lc-comp/core/testerbus \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_sys \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_ui \
	-I/vobs/objects/include \
	-I/vobs/objects/include/user \
	-I/vobs/testscape/Source/Core/StiUtil \
	-I/vobs/vars/include \
	-I/vobs/vars/include/user \
	-I/vobs/source/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/lc-comp/cosmos/cosmlib/time \

CPPDEFS := \
	-DDIAMOND_LINUX \
	-DLINUX \
	-DADC_9_TO_10_5_CHANGE

CPPFLAGS += -Werror -Wno-int-in-bool-context

ifeq "$(BUILD_TYPE)" "dbg"
    CPPDEFS += -DDEBUG_MODE
else
    CPPDEFS += -DNDEBUG -DRELEASE_MODE
endif

WOPTIONS := -Wno-parentheses -Wno-sign-compare -Wno-unused-variable -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/compile.mk

library:: $(CPPOBJECTS)

