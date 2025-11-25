include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET    := DMDcscCmdData
AR_TARGET := DMDcscCmdData

CPPSOURCES := \
	BinCatCol.cpp \
	BinCat.cpp \
	BinDef.cpp \
	BinDefsBlock.cpp \
	BinDefsCol.cpp \
	BinMapCol.cpp \
	BinMap.cpp \
	CdbDefaultCol.cpp \
	CdbInstCol.cpp \
	CdbInstDeps.cpp \
	CdbInstFwInstall.cpp \
	CdbInstFwRev.cpp \
	CdbInstHwRev.cpp \
	CdbReleaseCol.cpp \
	CdbReleaseConfigs.cpp \
	CdbSoftwareDepends.cpp \
	CdbTesterCol.cpp \
	CmdApgSteering.cpp \
	CmdApgSteeringSignal.cpp \
	CmdCharCollection.cpp \
	CmdColor.cpp \
	CmdDCLevelsCollection.cpp \
	CmdDCLevels.cpp \
	CmdDCLevelsPerSignal.cpp \
	CmdDibuCollection.cpp \
	CmdDibu.cpp \
	CmdDmdStatus.cpp \
	CmdDoubleCollection.cpp \
	CmdDPSCollection.cpp \
	CmdDPS.cpp \
	CmdDPSPerSignal.cpp \
	CmdEDAFeedbackCollection.cpp \
	CmdEDAFeedback.cpp \
	CmdGateTimerCollection.cpp \
	CmdGateTimer.cpp \
	CmdHDVICollection.cpp \
	CmdHDVI.cpp \
	CmdHDVIPerSignal.cpp \
	CmdHDVIPerSignalVal.cpp \
	CmdHDVIWaveformCollection.cpp \
	CmdHDVIWaveform.cpp \
	CmdIntCollection.cpp \
	CmdLongLongCollection.cpp \
	CmdNodeFactory.cpp \
	CmdPatternBlkCol.cpp \
	CmdPatternBlk.cpp \
	CmdPatternEntry.cpp \
	CmdPatternLabelCol.cpp \
	CmdPatternLabel.cpp \
	CmdPatternMemCol.cpp \
	CmdPatternMem.cpp \
	CmdPatternTable.cpp \
	CmdPinPMUCollection.cpp \
	CmdPinPMU.cpp \
	CmdPinPMUPerSignal.cpp \
	CmdResult.cpp \
	CmdScanChain.cpp \
	CmdScanEntry.cpp \
	CmdScanMemCol.cpp \
	CmdScanStructures.cpp \
	CmdSignalCollection.cpp \
	CmdSignal.cpp \
	CmdStopCtrl.cpp \
	CmdStringCollection.cpp \
	CmdStringStringMap.cpp \
	CmdTestHeadInfoCol.cpp \
	CmdTestHeadInfo.cpp \
	CmdTimeEvent.cpp \
	CmdTimingCollection.cpp \
	CmdTiming.cpp \
	CmdTimingPerSignal.cpp \
	CmdUintStringMap.cpp \
	CmdUpdateNotice.cpp \
	CmdValueSiteMap.cpp \
	CmdVector.cpp \
	CmdVISCollection.cpp \
	CmdVIS.cpp \
	CmdVISPerSignal.cpp \
	CmdWaveform.cpp \
	CmdWaveformTable.cpp \
	CmdWFTNameCollection.cpp \
	CmdWFTName.cpp \
	CSCMemStream.cpp \
	CSCMemStreamFlow.cpp \
	CSCMemStreamFlowNode.cpp \
	CSCMemStreamFlows.cpp \
	CSCMemStreamStrings.cpp \
	CSCMemStreamTMD.cpp \
	CSCMemStreamTMDs.cpp \
	CSCMemStreamTOD.cpp \
	CSCMemStreamTODs.cpp \
	CSCMemStreamULongs.cpp \
	CSCMemStreamDoubles.cpp \
	CSCMemStreamDCMPage.cpp \
	CSCMemStreamDCMPageMap.cpp \
	CSCMemStreamDCMPageMapCol.cpp \
	CSCMemStreamDCMConfig.cpp \
	CSCMemStreamDCMPageConfig.cpp \
	CSCMemStreamDSMPatternData.cpp \
	CSCMemStreamDSMPatternAttributes.cpp \
	CSCMemStreamBools.cpp \
	DOMTreeErrorReporter.cpp \
	FlowToolOptions.cpp \
	IteOptions.cpp \
	IteToolOptions.cpp \
	JobOptions.cpp \
	JobTestSetup.cpp \
	JobVisualizeSetting.cpp \
	PatternBurstCol.cpp \
	PatternBurst.cpp \
	CSCPatBurstPatList.cpp \
	PatternExecCol.cpp \
	PatternExec.cpp \
	PatToolOptions.cpp \
	SaveStilJobOptions.cpp \
	ShmooMeasureRange.cpp \
	ShmooMeasureRangeSetCollection.cpp \
	ShmooMeasureRangeSet.cpp \
	ShmooParamData.cpp \
	ShmooParamDpsIlimit.cpp \
	ShmooParamDpsVForce.cpp \
	ShmooParamHdvi.cpp \
	ShmooParamLevel.cpp \
	ShmooParamPeriod.cpp \
	ShmooParamPinPmu.cpp \
	ShmooParamSpec.cpp \
	ShmooParamTestMethod.cpp \
	ShmooParamTime.cpp \
	ShmooParamUserDefined.cpp \
	ShmooParamVis.cpp \
	ShmooPlotCollection.cpp \
	ShmooPlot.cpp \
	ShmooSetupCollection.cpp \
	ShmooSetup.cpp \
	ShmooSummary.cpp \
	ShmooTestMethodADCMeas.cpp \
	ShmooTestMethodData.cpp \
	ShmooTestMethodDps.cpp \
	ShmooTestMethodFunc.cpp \
	ShmooTestMethodHdvi.cpp \
	ShmooTestMethodPinPmu.cpp \
	ShmooTestMethodTestObject.cpp \
	ShmooTestMethodUserDefined.cpp \
	ShmooTestMethodVis.cpp \
	ShmooTestResultCollection.cpp \
	ShmooTestResult.cpp \
	SpecBlockCol.cpp \
	SpecBlock.cpp \
	SpecCatCol.cpp \
	SpecCat.cpp \
	SpecDependVarCol.cpp \
	SpecDependVar.cpp \
	SpecSelectorCol.cpp \
	SpecSelector.cpp \
	SpecValTypeCol.cpp \
	SpecValType.cpp \
	SpecVarCol.cpp \
	SpecVar.cpp \
	StilInfo.cpp \
	StilToolOptions.cpp \
	SysconInfo.cpp \
	TestExecState.cpp \
	TimingPatExecCol.cpp \
	VisualizeAttrCollection.cpp \
	VisualizeDpsCollection.cpp \
	VisualizeDps.cpp \
	VisualizeDpsMeasParamCollection.cpp \
	VisualizeDpsMeasParam.cpp \
	VisualizePinPmuCollection.cpp \
	VisualizePinPmu.cpp \
	VisualizePinStateCollection.cpp \
	VisualizePinState.cpp \
	VisualizeSetNotifyCollection.cpp \
	VisualizeSetNotify.cpp \
	VisualizeToolOptions.cpp \
	VisualizeVisCollection.cpp \
	VisualizeVis.cpp \
	WaveformParams.cpp \
	WaveformResult.cpp \
	WaveformToolInfo.cpp \
	WaveformToolScanInfo.cpp

CPPINCS := \
	-I. \
	-I/vobs/dmd/system/include \
	-I/vobs/dmd/system/include/CmdDataModel \
	-I/vobs/dmd/system/include/testMethods \
	-I/vobs/dmd/system/include/common \
	-I$(XERCES_DIR)/include \
	-I/vobs/dmd/system/include/cmi \
	-I/vobs/lc-comp/cosmos \


CPPDEFS := \
	-DCODEMAN \
	-DDIAMOND_LINUX \
	-DRHEL4 \
	-DLINUX \
	-D_REENTRANT \
	-pthread

ifeq "$(BUILD_TYPE)" "dbg"
    CPPDEFS += -DDEBUG_MODE
else
    CPPDEFS += -DNDEBUG -DRELEASE_MODE
endif

LIBS := \
	-lDMDcscCommon \
	-lDMDcscTestMethods \

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk

