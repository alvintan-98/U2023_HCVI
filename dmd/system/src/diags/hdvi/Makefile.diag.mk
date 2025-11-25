include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := DMDSmcHDVIDiags

CPPOBJECTS := \
	$(LOCAL_DEST)/dcInterface.o \
	$(LOCAL_DEST)/CSCHDVITaskBase.o \
	$(LOCAL_DEST)/CSCHDVIVerifyTaskBase.o \
	$(LOCAL_DEST)/CSCHDVICSVSupport.o \
	$(LOCAL_DEST)/HDVIDiag/initHDVIDiag.o \
	$(LOCAL_DEST)/HDVIDiag/CSCHDVIDiags.o \
	$(LOCAL_DEST)/HDVIDiag/CSCHDVIFlash.o \
	$(LOCAL_DEST)/HDVIDiag/CSCHDVIDiagCommunication.o \
	$(LOCAL_DEST)/HDVIDiag/CSCHDVIDIAGVISWaveform.o \
	$(LOCAL_DEST)/HDVIDiag/CSCHDVIDIAGPASWaveform.o \
	$(LOCAL_DEST)/HDVIDiag/CSCHDVIUse_Cal_Sets.o \
	$(LOCAL_DEST)/HDVIDiag/CSCHDVISpan_Check.o \
	$(LOCAL_DEST)/HDVIDiag/CSCHDVIGang_Check.o \
	$(LOCAL_DEST)/HDVIDiag/CSCHDVIDiagReset.o \
	$(LOCAL_DEST)/HDVIDiag/CSCHDVIDiagSRam.o \
	$(LOCAL_DEST)/HDVIDiag/CSCHDVICheck_Gang_Relay.o \
	$(LOCAL_DEST)/HDVIDiag/CSCHDVIVerifyIFVM.o \
	$(LOCAL_DEST)/HDVIDiag/CSCHDVIVerifyVFIM.o \
	$(LOCAL_DEST)/HDVIDiag/CSCHDVIVerifyIFIM.o \
	$(LOCAL_DEST)/HDVIDiag/CSCHDVIVerifyVFVM.o \
	$(LOCAL_DEST)/HDVIDiag/CSCHDVIVerifyVClamps.o \
	$(LOCAL_DEST)/HDVIDiag/CSCHDVIVerifyIClamps.o \
	$(LOCAL_DEST)/HDVIDiag/CSCHDVIVerifyPAS.o \
	$(LOCAL_DEST)/HDVIDiag/CSCHDVIDiagCalResistors.o \
	$(LOCAL_DEST)/HDVIDiag/CSCHDVIDiagVISCaptureMemory.o \
	$(LOCAL_DEST)/HDVIDiag/CSCHDVIDiagEventCheck.o \
	$(LOCAL_DEST)/HDVIDiag/CSCHDVIDiagAlarmCheck.o \
	$(LOCAL_DEST)/HDVIDiag/CSCHDVIDIAGADC.o \
	$(LOCAL_DEST)/HDVIDiag/CSCHDVIDiagRelayMatrix.o \
	$(LOCAL_DEST)/HDVIDiag/CSCHDVIDiagDacCor.o \
	$(LOCAL_DEST)/HDVIDiag/CSCHDVILeakage.o \
	$(LOCAL_DEST)/HDVIDiag/CSCHDVIDifferential.o \
	$(LOCAL_DEST)/HDVIDiag/CSCHDVIDiagShadows.o \
	$(LOCAL_DEST)/HDVIDiag/CSCHDVIVerifyVMDiff.o \
	$(LOCAL_DEST)/HDVIDiag/CSCHDVIDiagDMM3458A.o \
	$(LOCAL_DEST)/HDVIDiag/CSCHDVIPASBaseline.o \
	$(LOCAL_DEST)/HDVIDiag/CSCHDVIDiagDutIO.o \
	$(LOCAL_DEST)/HDVIDiag/CSCHDVICleanUp.o \
	$(LOCAL_DEST)/HDVIDiag/CSCHDVIVerifyResource.o \
	$(LOCAL_DEST)/HDVIDiag/CSCHDVISROutCheck.o \
	$(LOCAL_DEST)/HDVIDiag/CSCHDVIScreenDACOffset.o \
	$(LOCAL_DEST)/HDVIDiag/CSCHDVIDiagTestDIB.o \
	$(LOCAL_DEST)/HDVIDiag/CSCHDVIDiagContinuityTest.o \

LIBS := \
	-lDMDDiagCommon \
	-lDMDDmm \
	-lDMDDevice \
	-lDMDServices \
	-lpthread

LDFLAGS += \
	-Wl,--no-allow-shlib-undefined \

include /vobs/lc-comp/cosmos/environment/make/library.mk
