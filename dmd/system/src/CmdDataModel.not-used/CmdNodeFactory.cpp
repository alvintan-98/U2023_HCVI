#include <iostream>
#include "CmdNodeFactory.h"
#include "CmdApgSteering.h"
#include "CmdStringCollection.h"
#include "CmdIntCollection.h"
#include "CmdDoubleCollection.h"
#include "CmdSignal.h"
#include "CmdDCLevels.h"
#include "CmdDCLevelsCollection.h"
#include "CmdPinPMUCollection.h"
#include "CmdDPSCollection.h"
#include "CmdVISCollection.h"
#include "CmdTestHeadInfoCol.h"
#include "CmdTimingCollection.h"
#include "CmdScanEntry.h"
#include "CmdScanMemCol.h"
#include "CmdScanChain.h"
#include "CmdScanStructures.h"
#include "CmdPatternBlk.h"
#include "CmdPatternBlkCol.h"
#include "CmdPatternLabel.h"
#include "CmdPatternLabelCol.h"
#include "CmdPatternMem.h"
#include "CmdPatternMemCol.h"
#include "CmdPatternTable.h"
#include "CmdUpdateNotice.h"
#include "CmdVector.h"
#include "ShmooMeasureRange.h"
#include "ShmooMeasureRangeSet.h"
#include "ShmooMeasureRangeSetCollection.h"
#include "ShmooParamDpsVForce.h"
#include "ShmooParamDpsIlimit.h"
#include "ShmooParamVis.h"
#include "ShmooParamLevel.h"
#include "ShmooParamMeasureGraph.h"
#include "ShmooParamPeriod.h"
#include "ShmooParamTime.h"
#include "ShmooParamPinPmu.h"
#include "ShmooParamHdvi.h"
#include "ShmooPlot.h"
#include "ShmooPlotCollection.h"
#include "ShmooSetup.h"
#include "ShmooParamSpec.h"
#include "ShmooTestResult.h"
#include "ShmooTestResultCollection.h"
#include "ShmooSetupCollection.h"
#include "ShmooParamUserDefined.h"
#include "ShmooTestMethodFunc.h"
#include "ShmooTestMethodDps.h"
#include "ShmooTestMethodVis.h"
#include "ShmooTestMethodPinPmu.h"
#include "ShmooTestMethodADCMeas.h"
#include "ShmooTestMethodUserDefined.h"
#include "ShmooTestMethodHdvi.h"
#include "ShmooSummary.h"
#include "SysconInfo.h"
#include "CmdSignalCollection.h"
#include "CmdGateTimer.h"
#include "CmdGateTimerCollection.h"
#include "CmdLongLongCollection.h"
#include "CmdEDAFeedback.h"
#include "CmdEDAFeedbackCollection.h"
#include "CmdWFTName.h"
#include "CmdWFTNameCollection.h"
#include "CmdDmdStatus.h"
#include "CmdUintStringMap.h"
#include "CmdStringStringMap.h"
#include "CmdValueSiteMap.h"
#include "SpecBlockCol.h"
#include "SpecBlock.h"
#include "SpecCatCol.h"
#include "SpecCat.h"
#include "SpecVarCol.h"
#include "SpecVar.h"
#include "SpecSelectorCol.h"
#include "SpecDependVar.h"
#include "SpecDependVarCol.h"
#include "PatternExecCol.h"
#include "TimingPatExecCol.h"
#include "PatternExec.h"
#include "PatternBurst.h"
#include "CdbInstCol.h"
#include "CdbInstDeps.h"
#include "CdbInstHwRev.h"
#include "CdbInstFwRev.h"
#include "CdbInstFwInstall.h"
#include "CdbReleaseCol.h"
#include "CdbReleaseConfigs.h"
#include "CdbSoftwareDepends.h"
#include "CdbTesterCol.h"
#include "CdbDefaultCol.h"
#include "IteOptions.h"
#include "JobOptions.h"
#include "PatToolOptions.h"
#include "IteToolOptions.h"
#include "StilToolOptions.h"
#include "VisualizeToolOptions.h"
#include "VisualizePinState.h"
#include "VisualizePinStateCollection.h"
#include "VisualizePinPmu.h"
#include "VisualizePinPmuCollection.h"
#include "VisualizeDps.h"
#include "VisualizeDpsCollection.h"
#include "VisualizeVis.h"
#include "VisualizeVisCollection.h"
#include "VisualizeDpsMeasParam.h"
#include "VisualizeDpsMeasParamCollection.h"
#include "VisualizeSetNotify.h"
#include "VisualizeSetNotifyCollection.h"
#include "WaveformResult.h"
#include "WaveformParams.h"
#include "WaveformToolInfo.h"
#include "BinDefsBlock.h"
#include "BinMapCol.h"
#include "CmdDibu.h"
#include "CmdDibuCollection.h"
#include "PatternBurstCol.h"
#include "StilInfo.h"
#include "SaveStilJobOptions.h"
#include "TestExecState.h"
#include "ShmooTestMethodTestObject.h"
#include "ShmooParamTestMethod.h"
#include "CmdHDVIPerSignal.h"
#include "CmdHDVIPerSignalVal.h"
#include "CmdHDVI.h"
#include "CmdHDVICollection.h"
#include "WaveformToolScanInfo.h"

// MemStream Class
#include "CSCMemStreamStrings.h"
#include "CSCMemStreamULongs.h"
#include "CSCMemStreamBools.h"
#include "CSCMemStreamDoubles.h"
#include "CSCMemStreamFlows.h"
#include "CSCMemStreamFlow.h"
#include "CSCMemStreamFlowNode.h"
#include "CSCMemStreamTODs.h"
#include "CSCMemStreamTOD.h"
#include "CSCMemStreamTMDs.h"
#include "CSCMemStreamTMD.h"
#include "CSCMemStreamDCMPage.h"
#include "CSCMemStreamDCMPageMap.h"
#include "CSCMemStreamDCMPageMapCol.h"
#include "CSCMemStreamDCMConfig.h"
#include "CSCMemStreamDCMPageConfig.h"
#include "CSCMemStreamDSMPatternData.h"
#include "CSCMemStreamDSMPatternAttributes.h"

using namespace std;
using namespace cscCmdData;
using namespace CSC::DMD;

CSCCmdNodeFactory * CSCCmdNodeFactory::m_instance = 0;

CSCCmdNodeFactory::CSCCmdNodeFactory()
{
    m_cmdResultObjs["CmdApgSteering"] = CmdApgSteering;
    m_cmdResultObjs["CmdApgSteeringSignal"] = CmdApgSteeringSignal;
    m_cmdResultObjs["CmdStringCollection"] = CmdStringCollection;
    m_cmdResultObjs["CmdIntCollection"] = CmdIntCollection;
    m_cmdResultObjs["CmdLongLongCollection"] = CmdLongLongCollection;
    m_cmdResultObjs["CmdEDAFeedback"] = CmdEDAFeedback;
    m_cmdResultObjs["CmdEDAFeedbackCollection"] = CmdEDAFeedbackCollection;    
    m_cmdResultObjs["CmdWFTName" ] = CmdWFTName;
    m_cmdResultObjs["CmdWFTNameCollection" ] = CmdWFTNameCollection;
    m_cmdResultObjs["CmdDoubleCollection"] =CmdDoubleCollection;
    m_cmdResultObjs["CmdSignal"] = CmdSignal;
    m_cmdResultObjs["CmdSignalCollection"] = CmdSignalCollection;
    m_cmdResultObjs["CmdDCLevels"] = CmdDCLevels;
    m_cmdResultObjs["CmdDCLevelsCollection"] = CmdDCLevelsCollection;
    m_cmdResultObjs["CmdDCLevelsPerSignal"] = CmdDCLevelsPerSignal;
    m_cmdResultObjs["CmdPinPMU"] = CmdPinPMU;
    m_cmdResultObjs["CmdPinPMUPerSignal"] = CmdPinPMUPerSignal;
    m_cmdResultObjs["CmdPinPMUCollection"] = CmdPinPMUCollection;
    m_cmdResultObjs["CmdDPS"] = CmdDPS;
    m_cmdResultObjs["CmdDPSPerSignal"] = CmdDPSPerSignal;
    m_cmdResultObjs["CmdDPSCollection"] = CmdDPSCollection;
    m_cmdResultObjs["CmdVISCollection"] = CmdVISCollection;
    m_cmdResultObjs["CmdVIS"] = CmdVIS;
    m_cmdResultObjs["CmdVISPerSignal"] = CmdVISPerSignal;
    m_cmdResultObjs["CmdTimingCollection"] = CmdTimingCollection;
    m_cmdResultObjs["CmdTimingPerSignal"] = CmdTimingPerSignal;
    m_cmdResultObjs["CmdTiming"] = CmdTiming;
    m_cmdResultObjs["CmdTestHeadInfo"] = CmdTestHeadInfo;
    m_cmdResultObjs["CmdTestHeadInfoCol"] = CmdTestHeadInfoCol;
    m_cmdResultObjs["SysconInfo"] = SysconInfo;
    m_cmdResultObjs["CmdWaveformTable"] = CmdWaveformTable;
    m_cmdResultObjs["CmdWaveform"] = CmdWaveform;
    m_cmdResultObjs["CmdTimeEvent"] = CmdTimeEvent;
    m_cmdResultObjs["CmdVector"] = CmdVector;
    m_cmdResultObjs["CmdPatternTable"] = CmdPatternTable;
    m_cmdResultObjs["CmdPatternEntry"] = CmdPatternEntry;
    m_cmdResultObjs["CmdPatternBlk" ]  = CmdPatternBlk;
    m_cmdResultObjs["CmdPatternBlkCol"]= CmdPatternBlkCol;
    m_cmdResultObjs["CmdPatternMem"]   = CmdPatternMem;
    m_cmdResultObjs["CmdPatternMemCol"]= CmdPatternMemCol;
    m_cmdResultObjs["CmdScanEntry" ]   = CmdScanEntry;
    m_cmdResultObjs["CmdScanMemCol" ]  = CmdScanMemCol;
    m_cmdResultObjs["CmdScanChain" ]  = CmdScanChain;
    m_cmdResultObjs["CmdScanStructures" ]  = CmdScanStructures;
    m_cmdResultObjs["CmdPatternLabel"] = CmdPatternLabel;
    m_cmdResultObjs["CmdPatternLabelCol"] = CmdPatternLabelCol;
    m_cmdResultObjs["CmdUpdateNotice"] = CmdUpdateNotice;
    m_cmdResultObjs["CmdDmdStatus"] = CmdDmdStatus;
    m_cmdResultObjs["CmdUintStringMap"] = CmdUintStringMap;
    m_cmdResultObjs["CmdStringStringMap"] = CmdStringStringMap;
    m_cmdResultObjs["MeasureGraph"] = MeasureGraph;
    m_cmdResultObjs["Period"] = Period;
    m_cmdResultObjs["Time"] = Time;
    m_cmdResultObjs["Vih"] =Vih;
    m_cmdResultObjs["Vil"] = Vil;
    m_cmdResultObjs["Vihh"] = Vihh;
    m_cmdResultObjs["Vol"] = Vol;
    m_cmdResultObjs["Voh"] = Voh;
    m_cmdResultObjs["VClampHi"] = VclampHi;
    m_cmdResultObjs["VClampLo"] = VclampLo;
    m_cmdResultObjs["DpsVForce"] = DpsVForce;
    m_cmdResultObjs["DpsIlimitHi"] = DpsIlimitHi;
    m_cmdResultObjs["DpsIlimitLo"] = DpsIlimitLo;
    m_cmdResultObjs["VisVForce"] = VisVForce;
    m_cmdResultObjs["VisIForce"] = VisIForce;
    m_cmdResultObjs["VisLimitHi"] = VisLimitHi;
    m_cmdResultObjs["VisLimitLo"] = VisLimitLo;
    m_cmdResultObjs["VisDelay"] = VisDelay;
    m_cmdResultObjs["VisSamples"] = VisSamples;
    m_cmdResultObjs["PPmuVLimitHi"] = PPmuVLimitHi;
    m_cmdResultObjs["PPmuVLimitLo"] = PPmuVLimitLo;
    m_cmdResultObjs["PPmuILimitHi"] = PPmuILimitHi;
    m_cmdResultObjs["PPmuILimitLo"] = PPmuILimitLo;
    m_cmdResultObjs["PPmuVForce"] = PPmuVForce;
    m_cmdResultObjs["PPmuIForce"] = PPmuIForce;
    m_cmdResultObjs["PPmuVClampHi"] = PPmuVClampHi;
    m_cmdResultObjs["PPmuVClampLo"] = PPmuVClampLo;
	m_cmdResultObjs["HdviVisVForce"] = HdviVisVForce;
	m_cmdResultObjs["HdviVisIForce"] = HdviVisIForce;
	m_cmdResultObjs["HdviVisVLimitHi"] = HdviVisVLimitHi;
	m_cmdResultObjs["HdviVisVLimitLo"] = HdviVisVLimitLo;
	m_cmdResultObjs["HdviVisILimitHi"] = HdviVisILimitHi;
	m_cmdResultObjs["HdviVisILimitLo"] = HdviVisILimitLo;
	m_cmdResultObjs["HdviVisVClampHi"] = HdviVisVClampHi;
	m_cmdResultObjs["HdviVisVClampLo"] = HdviVisVClampLo;
	m_cmdResultObjs["HdviVisIClampSrc"] = HdviVisIClampSrc;
	m_cmdResultObjs["HdviVisIClampSink"] = HdviVisIClampSink;
	m_cmdResultObjs["HdviVisFrequency"] = HdviVisFrequency;
	m_cmdResultObjs["HdviPasVForce"] = HdviPasVForce;
	m_cmdResultObjs["HdviPasFrequency"] = HdviPasFrequency;
    m_cmdResultObjs["ShmooLevel"] = ShmooLevel;
    m_cmdResultObjs["ShmooSpec"] = ShmooSpec;
    m_cmdResultObjs["ShmooMeasureRange"] = ShmooMeasureRange;
    m_cmdResultObjs["ShmooMeasureRangeSet"] = ShmooMeasureRangeSet;
    m_cmdResultObjs["ShmooMeasureRangeSetCollection"] = ShmooMeasureRangeSetCol;
    m_cmdResultObjs["ShmooTestResults"] = ShmooTestResults;
    m_cmdResultObjs["ShmooData"] = ShmooData;
    m_cmdResultObjs["ShmooSetup"] = ShmooSetup;
    m_cmdResultObjs["ShmooPlot"] = ShmooPlot;
	m_cmdResultObjs["ShmooPlotCollection"] = ShmooPlotCol;
    m_cmdResultObjs["ShmooSetupCollection"] = ShmooSetupCol;
    m_cmdResultObjs["ShmooTestMethodData"] = ShmooTestMethodData;
	m_cmdResultObjs["ShmooSummary"] = ShmooSummary;
    m_cmdResultObjs["FuncTest"] = FuncTest;
    m_cmdResultObjs["DPSTest"] = DPSTest;
	m_cmdResultObjs["DPSMeas"] = DPSMeas;
    m_cmdResultObjs["VISTest"] = VISTest;
	m_cmdResultObjs["VISMeas"] = VISMeas;
	m_cmdResultObjs["PinPMUTest"] = PinPMUTest;
	m_cmdResultObjs["ADCMeas"] = ADCMeas;
    m_cmdResultObjs["UserParam"] = UserParam;
    m_cmdResultObjs["UserTest"] = UserTest;
	m_cmdResultObjs["UserMeas"] = UserMeas;
	m_cmdResultObjs["HDVIVisTest"] = HDVIVisTest;
	m_cmdResultObjs["HDVIVisMeas"] = HDVIVisMeas;
	m_cmdResultObjs["HDVIPasTest"] = HDVIPasTest;
	m_cmdResultObjs["HDVIPasMeas"] = HDVIPasMeas;
    m_cmdResultObjs["CmdGateTimer"] = CmdGateTimer;
    m_cmdResultObjs["CmdGateTimerCollection"] = CmdGateTimerCollection;
    m_cmdResultObjs["CdbInstrumentCollection"] = CdbInstrumentCollection;
    m_cmdResultObjs["CdbInstrumentDepends"] = CdbInstrumentDepends;
    m_cmdResultObjs["CdbInstrumentHwRev"] = CdbInstrumentHwRev;
    m_cmdResultObjs["CdbInstrumentFwRev"] = CdbInstrumentFwRev;
    m_cmdResultObjs["CdbInstrumentFwInstall"] = CdbInstrumentFwInstall;
    m_cmdResultObjs["CdbReleaseCollection"] = CdbReleaseCollection;
    m_cmdResultObjs["CdbReleaseConfigs"] = CdbReleaseConfigs;
    m_cmdResultObjs["CdbSoftwareDepends"] = CdbSoftwareDepends;
    m_cmdResultObjs["CdbTesterCollection"] = CdbTesterCollection;
    m_cmdResultObjs["CdbDefaultCollection"] = CdbDefaultCollection;
    m_cmdResultObjs["SpecBlockCollection"] = SpecBlockCol;
    m_cmdResultObjs["SpecBlock"] = SpecBlock;
    m_cmdResultObjs["SpecCatCollection"] = SpecCatCol;
    m_cmdResultObjs["SpecCat"] = SpecCat;
    m_cmdResultObjs["SpecVarCollection"] = SpecVarCol;
    m_cmdResultObjs["SpecVar"] = SpecVar;
    m_cmdResultObjs["SpecSelectorCollection"] = SpecSelectorCol;
    m_cmdResultObjs["SpecSelector"] = SpecSelector;
    m_cmdResultObjs["SpecValTypeCollection"] = SpecValTypeCol;
    m_cmdResultObjs["SpecValType"] = SpecValType;
    m_cmdResultObjs["SpecDependVar"] = SpecDependVar;
    m_cmdResultObjs["SpecDependVarCol"] = SpecDependVarCol;
    m_cmdResultObjs["PatternExecCol"] = PatternExecCol;
    m_cmdResultObjs["TimingPatternExecCol"] = TimingPatternExecCol;
    m_cmdResultObjs["PatternExec"] = PatternExec;
    m_cmdResultObjs["PatternBurst"] = PatternBurst;
	m_cmdResultObjs["PatternBurstCol"] = PatternBurstCol;
    m_cmdResultObjs["IteOptions"] = IteOptions;
    m_cmdResultObjs["PatToolOptions"] = PatToolOptions;
    m_cmdResultObjs["IteToolOptions"] = IteToolOptions;
    m_cmdResultObjs["StilToolOptions"] = StilToolOptions;
    m_cmdResultObjs["VisualizeToolOptions"] = VisualizeToolOptions;
    m_cmdResultObjs["JobOptions"] = JobOptions;
    m_cmdResultObjs["PatToolJobOptions"] = PatToolJobOptions;
    m_cmdResultObjs["IteJobOptions"] = IteJobOptions;
    m_cmdResultObjs["StilToolJobOptions"] = StilToolJobOptions;
    m_cmdResultObjs["VisualizeJobOptions"] = VisualizeJobOptions;
	m_cmdResultObjs["VisualizePinState"] = VisualizePinState;
	m_cmdResultObjs["VisualizePinStateCollection"] = VisualizePinStateCollection;
	m_cmdResultObjs["VisualizePinPmu"] = VisualizePinPmu;
	m_cmdResultObjs["VisualizePinPmuCollection"] = VisualizePinPmuCollection;
	m_cmdResultObjs["VisualizeDps"] = VisualizeDps;
	m_cmdResultObjs["VisualizeDpsCollection"] = VisualizeDpsCollection;
	m_cmdResultObjs["VisualizeVis"] = VisualizeVis;
	m_cmdResultObjs["VisualizeVisCollection"] = VisualizeVisCollection;
	m_cmdResultObjs["VisualizeDpsMeasParam"] = VisualizeDpsMeasParam;
	m_cmdResultObjs["VisualizeDpsMeasParamCollection"] = VisualizeDpsMeasParamCollection;
	m_cmdResultObjs["VisualizeSetNotify"] = VisualizeSetNotify;
	m_cmdResultObjs["VisualizeSetNotifyCollection"] = VisualizeSetNotifyCollection;
    m_cmdResultObjs["BinDefsBlock"] = BinDefsBlock;
    m_cmdResultObjs["BinDefsCol"] = BinDefsCol;
    m_cmdResultObjs["BinCatCol"] = BinCatCol;
    m_cmdResultObjs["BinDef"] = BinDef;
    m_cmdResultObjs["BinCat"] = BinCat;
    m_cmdResultObjs["BinMapCol"] = BinMapCol;
    m_cmdResultObjs["BinMap"] = BinMap;
    m_cmdResultObjs["CmdValueSiteMap"] = CmdValueSiteMap;
    m_cmdResultObjs["WaveformResult"] = WaveformResult;
    m_cmdResultObjs["WaveformParams"] = WaveformParams;
	m_cmdResultObjs["CmdDibu"] = CmdDibu;
	m_cmdResultObjs["CmdDibuCollection"] = CmdDibuCollection;
    m_cmdResultObjs["WaveformToolInfo"] = WaveformToolInfo;
	m_cmdResultObjs["StilInfo"] = StilInfo;
	m_cmdResultObjs["TestExecState"] = TestExecState;
	m_cmdResultObjs["ShmooTestMethodTestObject"] = ShmooTestMethodTestObject;
	m_cmdResultObjs["ShmooTestMethodTestObjectMeasure"] =
	  ShmooTestMethodTestObjectMeasure;
	m_cmdResultObjs["ShmooParamTestMethod"] = ShmooParamTestMethod;
	m_cmdResultObjs["WaveformToolScanInfo"] = WaveformToolScanInfo;
    m_cmdResultObjs["CmdHDVIPerSignal"] = CmdHDVIPerSignal;
	m_cmdResultObjs["CmdHDVIPerSignalVal"] = CmdHDVIPerSignalVal;
	m_cmdResultObjs["CmdHDVI"] = CmdHDVI;
	m_cmdResultObjs["CmdHDVICollection"] = CmdHDVICollection;

	// MemStream Classes
	m_cmdResultObjs["CSCMemStreamStrings"] = MemStreamStrings;
	m_cmdResultObjs["CSCMemStreamULongs"] = MemStreamULongs;
	m_cmdResultObjs["CSCMemStreamBools"] = MemStreamBools;
	m_cmdResultObjs["CSCMemStreamDoubles"] = MemStreamDoubles;

	m_cmdResultObjs["CSCMemStreamDCMPage"] = MemStreamDCMPage;
	m_cmdResultObjs["CSCMemStreamDCMPageMap"] = MemStreamDCMPageMap;
	m_cmdResultObjs["CSCMemStreamDCMPageMapCol"] = MemStreamDCMPageMapCol;
	m_cmdResultObjs["CSCMemStreamDCMConfig"] = MemStreamDCMConfig;
	m_cmdResultObjs["CSCMemStreamDCMPageConfig"] = MemStreamDCMPageConfig;

	m_cmdResultObjs["CSCMemStreamFlows"] = MemStreamFlows;
	m_cmdResultObjs["CSCMemStreamFlow"] = MemStreamFlow;
	m_cmdResultObjs["CSCMemStreamFlowNode"] = MemStreamFlowNode;
	m_cmdResultObjs["CSCMemStreamTODs"] = MemStreamTODs;
	m_cmdResultObjs["CSCMemStreamTOD"] = MemStreamTOD;
	m_cmdResultObjs["CSCMemStreamTMDs"] = MemStreamTMDs;
	m_cmdResultObjs["CSCMemStreamTMD"] = MemStreamTMD;

	m_cmdResultObjs["CSCMemStreamDSMPatternData"] = MemStreamDSMPatternData;
	m_cmdResultObjs["CSCMemStreamDSMPatternAttributes"] = MemStreamDSMPatternAttributes;
}

CSCCmdNodeFactory::~CSCCmdNodeFactory()
{
    m_cmdResultObjs.clear();
}


// this is the factory class to new each result object, it automaticlly to unmarshal sub child.
CSCCmdResult * CSCCmdNodeFactory::getObject(const string &name) 
{
    CSCCmdResult *retObj;
    cscCmdData::eXMLObjectType objType;
    map <std::string, cscCmdData::eXMLObjectType>::iterator pos;
    if ((pos = m_cmdResultObjs.find(name)) != m_cmdResultObjs.end()){
        objType = pos->second;
        switch (objType) {
        case CmdApgSteering:
            retObj = new CSCCmdApgSteering;
            break;
        case CmdApgSteeringSignal:
            retObj = new CSCCmdApgSteeringSignal;
            break;
        case CmdStringCollection:
            retObj = new CSCCmdStringCollection;
            break;
        case CmdIntCollection:
            retObj = new CSCCmdIntCollection;
            break;
        case CmdLongLongCollection:
            retObj = new CSCCmdLongLongCollection;
            break;
        case CmdEDAFeedback:
            retObj = new CSCCmdEDAFeedback;
            break;
        case CmdEDAFeedbackCollection:
            retObj = new CSCCmdEDAFeedbackCollection;
            break; 
        case CmdWFTName:
	        retObj = new CSCCmdWFTName;
	        break;
	    case CmdWFTNameCollection:
	        retObj = new CSCCmdWFTNameCollection;
            break;
        case CmdDoubleCollection:
            retObj = new CSCCmdDoubleCollection;
            break;
        case CmdSignal:
            retObj = new CSCCmdSignal;
            break;
		case CmdSignalCollection:
	    	retObj = new CSCCmdSignalCollection;
	    	break;
        case CmdGateTimer:
            retObj = new CSCCmdGateTimer;
            break;
		case CmdGateTimerCollection:
	    	retObj = new CSCCmdGateTimerCollection;
	    	break;
        case CmdDCLevels:
            retObj = new CSCCmdDCLevels;
            break;
        case CmdDCLevelsCollection:
            retObj = new CSCCmdDCLevelsCollection;
            break;
        case CmdDCLevelsPerSignal:
            retObj = new CSCCmdDCLevelsPerSignal;
            break;
        case CmdPinPMU:
            retObj = new CSCCmdPinPMU;
            break;
        case CmdPinPMUCollection:
            retObj = new CSCCmdPinPMUCollection;
            break;
        case CmdPinPMUPerSignal:
            retObj = new CSCCmdPinPMUPerSignal;
            break;
        case CmdDPS:
            retObj = new CSCCmdDPS;
            break;
        case CmdDPSCollection:
            retObj = new CSCCmdDPSCollection;
            break;
        case CmdDPSPerSignal:
            retObj = new CSCCmdDPSPerSignal;
            break;
        case CmdVIS:
            retObj = new CSCCmdVIS;
            break;
        case CmdVISCollection:
            retObj = new CSCCmdVISCollection;
            break;
        case CmdVISPerSignal:
            retObj = new CSCCmdVISPerSignal;
            break;
        case CmdTimingCollection:
            retObj = new CSCCmdTimingCollection;
            break;
        case CmdTiming:
            retObj = new CSCCmdTiming;
            break;
        case CmdTimingPerSignal:
            retObj = new CSCCmdTimingPerSignal;
            break;
        case CmdWaveformTable:
            retObj = new CSCCmdWaveformTable;
            break;
        case CmdWaveform:
            retObj = new CSCCmdWaveform;
            break;
        case CmdTimeEvent:
            retObj = new CSCCmdTimeEvent;
            break;
        case CmdVector:
            retObj = new CSCCmdVector;
            break;
        case CmdPatternTable:
            retObj = new CSCCmdPatternTable;
            break;
        case CmdPatternEntry:
            retObj = new CSCCmdPatternEntry;
            break;
	case CmdPatternBlk:
	    retObj = new CSCCmdPatternBlk;
	    break;
	case CmdPatternBlkCol:
	    retObj = new CSCCmdPatternBlkCol;
	    break;
        case CmdPatternMem:
	    retObj = new CSCCmdPatternMem;
	    break;
	case CmdPatternMemCol:
	    retObj = new CSCCmdPatternMemCol;
	    break;
        case CmdScanEntry:
            retObj = new CSCCmdScanEntry;
            break;
	case CmdScanMemCol:
	    retObj = new CSCCmdScanMemCol;
	    break;
	case CmdScanChain:
		retObj = new CSCCmdScanChain;
		break;
	case CmdScanStructures:
		retObj = new CSCCmdScanStructures;
		break;
	case CmdPatternLabel:
	    retObj = new CSCCmdPatternLabel;
	    break;
	case CmdPatternLabelCol:
            retObj = new CSCCmdPatternLabelCol;
	    break;	
        case CmdUpdateNotice:
            retObj = new CSCCmdUpdateNotice;
            break;
	case CmdDmdStatus:
		retObj = new CSCCmdDmdStatus;
		break;
	case CmdUintStringMap:
		retObj = new CSCCmdUintStringMap;
		break;
	case CmdStringStringMap:
		retObj = new CSCCmdStringStringMap;
		break;
        case MeasureGraph:
        	retObj = new CSCShmooParamMeasureGraph;
        	break;
        case Period:
        	retObj = new CSCShmooParamPeriod;
        	break;
    	case Time:
        	retObj = new CSCShmooParamTime;
        	break;
        case Vih:
        case Vil:
        case Vihh:
        case Vol:
        case Voh:
        case VclampHi:
        case VclampLo:
        case ShmooLevel:
            retObj = new CSCShmooParamLevel;
             break;
        case ShmooSpec:
            retObj = new CSCShmooParamSpec;
            break;
        case DpsVForce:
            retObj = new CSCShmooParamDpsVForce;
            break;
        case DpsIlimitHi:
        case DpsIlimitLo:
    		retObj = new CSCShmooParamDpsIlimit;
    		break;
        case VisVForce:
        case VisIForce:
        case VisLimitHi:
        case VisLimitLo:
        case VisDelay:
        case VisSamples:
            retObj = new CSCShmooParamVis;
            break;
        case PPmuVLimitHi:
        case PPmuVLimitLo:
        case PPmuILimitHi:
        case PPmuILimitLo:
        case PPmuVForce:
        case PPmuIForce:
        case PPmuVClampHi:
        case PPmuVClampLo:
            retObj = new CSCShmooParamPinPmu;
            break;
    	case HdviVisVForce:
    	case HdviVisIForce:
    	case HdviVisVLimitHi:
    	case HdviVisVLimitLo:
    	case HdviVisILimitHi:
    	case HdviVisILimitLo:
    	case HdviVisVClampHi:
    	case HdviVisVClampLo:
    	case HdviVisIClampSrc:
    	case HdviVisIClampSink:
    	case HdviVisFrequency:
    	case HdviPasVForce:
    	case HdviPasFrequency:
           retObj = new CSCShmooParamHdvi;
            break;
        case ShmooMeasureRange:
    		retObj = new CSCShmooMeasureRange;
    		break;
        case ShmooMeasureRangeSet:
    		retObj = new CSCShmooMeasureRangeSet;
    		break;
        case ShmooMeasureRangeSetCol:
    		retObj = new CSCShmooMeasureRangeSetCollection;
    		break;
        case ShmooSetup:
    		retObj = new CSCShmooSetup;
    		break;
        case ShmooPlot:
    		retObj = new CSCShmooPlot;
    	break;
    	case ShmooPlotCol:
    		retObj = new CSCShmooPlotCollection;
    		break;
        case ShmooTestResults:
    		retObj = new CSCShmooTestResultCollection;
    		break;
        case ShmooData:
    		retObj = new CSCShmooTestResult;
    		break;
        case ShmooSetupCol:
    		retObj = new CSCShmooSetupCollection;
    		break;
        case UserParam:
    		retObj = new CSCShmooParamUserDefined;
    		break;
        case FuncTest:
    		retObj = new CSCShmooTestMethodFunc;
    		break;
        case DPSTest:
		case DPSMeas:
    		retObj = new CSCShmooTestMethodDps;
    		break;
        case VISTest:
		case VISMeas:
    		retObj = new CSCShmooTestMethodVis;
    		break;
		case PinPMUTest:
			retObj = new CSCShmooTestMethodPinPmu;
			break;
		case ADCMeas:
			retObj = new CSCShmooTestMethodADCMeas;
			break;
        case UserTest:
		case UserMeas:
    		retObj = new CSCShmooTestMethodUserDefined;
    		break;
    	case ShmooSummary:
    		retObj = new CSCShmooSummary;
    		break;
    	case HDVIVisTest:
    	case HDVIVisMeas:
    	case HDVIPasTest:
        case HDVIPasMeas:
			retObj = new CSCShmooTestMethodHdvi;
			break;
        case CdbInstrumentCollection:
            retObj = new CSCCdbInstCol;
            break;
        case CdbInstrumentDepends:
            retObj = new CSCCdbInstDeps;
            break;
        case CdbInstrumentHwRev:
            retObj = new CSCCdbInstHwRev;
            break;
        case CdbInstrumentFwRev:
            retObj = new CSCCdbInstFwRev;
            break;
        case CdbInstrumentFwInstall:
            retObj = new CSCCdbInstFwInstall;
            break;
        case CdbReleaseCollection:
            retObj = new CSCCdbReleaseCol;
            break;
        case CdbReleaseConfigs:
            retObj = new CSCCdbReleaseConfigs;
            break;
        case CdbSoftwareDepends:
            retObj = new CSCCdbSoftwareDepends;
            break;
        case CdbTesterCollection:
            retObj = new CSCCdbTesterCol;
            break;
        case CdbDefaultCollection:
            retObj = new CSCCdbDefaultCol;
            break;
	case SpecBlockCol:
            retObj = new CSCSpecBlockCol;
            break;
        case SpecBlock:
            retObj = new CSCSpecBlock;
            break;
        case SpecCatCol:
            retObj = new CSCSpecCatCol;
            break;
        case SpecCat:
            retObj = new CSCSpecCat;
            break;
        case SpecVarCol:
            retObj = new CSCSpecVarCol;
            break;
        case SpecVar:
            retObj = new CSCSpecVar;
            break;
        case SpecSelectorCol:
            retObj = new CSCSpecSelectorCol;
            break;
        case SpecSelector:
            retObj = new CSCSpecSelector;
            break;
        case SpecValTypeCol:
            retObj = new CSCSpecValTypeCol;
            break;
        case SpecValType:
            retObj = new CSCSpecValType;
            break;
        case SpecDependVar:
            retObj = new CSCSpecDependVar;
            break;
        case SpecDependVarCol:
            retObj = new CSCSpecDependVarCol;
            break;
        case PatternExecCol:
            retObj = new CSCPatternExecCol;
            break;
        case TimingPatternExecCol:
            retObj = new CSCTimingPatternExecCol;
            break;
        case PatternExec:
            retObj = new CSCPatternExec;
            break;
        case PatternBurst:
            retObj = new CSCPatternBurst;
            break;
        case PatternBurstCol:
            retObj = new CSCPatternBurstCol;
            break;
        case IteOptions:
            retObj = new CSCIteOptions;
            break;
        case PatToolOptions:
            retObj = new CSCPatToolOptions;
            break;
        case IteToolOptions:
            retObj = new CSCIteToolOptions;
            break;
        case StilToolOptions:
            retObj = new CSCStilToolOptions;
            break;
        case VisualizeToolOptions:
            retObj = new CSCVisualizeToolOptions;
            break;
        case JobOptions:
            retObj = new CSCJobOptions;
            break;
        case PatToolJobOptions:
            retObj = new CSCPatToolJobOptions;
            break;
        case IteJobOptions:
            retObj = new CSCIteJobOptions;
            break;
        case StilToolJobOptions:
            retObj = new CSCStilToolJobOptions;
            break;
        case VisualizeJobOptions:
            retObj = new CSCVisualizeJobOptions;
            break;
       case VisualizePinState:
            retObj = new CSCVisualizePinState;
            break;
       case VisualizePinStateCollection:
            retObj = new CSCVisualizePinStateCollection;
            break;
       case VisualizePinPmu:
            retObj = new CSCVisualizePinPmu;
            break;
       case VisualizePinPmuCollection:
            retObj = new CSCVisualizePinPmuCollection;
            break;
       case VisualizeDps:
            retObj = new CSCVisualizeDps;
            break;
       case VisualizeDpsCollection:
            retObj = new CSCVisualizeDpsCollection;
            break;
       case VisualizeVis:
            retObj = new CSCVisualizeVis;
            break;
       case VisualizeVisCollection:
            retObj = new CSCVisualizeVisCollection;
            break;
       case VisualizeDpsMeasParam:
            retObj = new CSCVisualizeDpsMeasParam;
            break;
       case VisualizeDpsMeasParamCollection:
            retObj = new CSCVisualizeDpsMeasParamCollection;
            break;
       case CmdTestHeadInfo:
            retObj = new CSCCmdTestHeadInfo;
            break;
       case CmdTestHeadInfoCol:
            retObj = new CSCCmdTestHeadInfoCol;
            break;
       case SysconInfo:
            retObj = new CSCSysconInfo;
            break;
     case VisualizeSetNotify:
            retObj = new CSCVisualizeSetNotify;
            break;
       case VisualizeSetNotifyCollection:
            retObj = new CSCVisualizeSetNotifyCollection;
            break;
       case BinDefsBlock:
            retObj = new CSCBinDefsBlock;
            break;
       case BinDefsCol:
                retObj = new CSCBinDefsCol;
                break;
       case BinCatCol:
                retObj = new CSCBinCatCol;
                break;
       case BinDef:
                retObj = new CSCBinDef;
                break;
       case BinCat:
                retObj = new CSCBinCat;
                break;
       case BinMapCol:
                retObj = new CSCBinMapCol;
                break;
       case BinMap:
                retObj = new CSCBinMap;
                break;
       case CmdValueSiteMap:
                retObj = new CSCCmdValueSiteMap;
                break;
       case WaveformResult:
                retObj = new CSCCmdWaveformResult;
                break;
       case WaveformParams:
                retObj = new CSCCmdWaveformParams;
                break;
      case CmdDibu:
                retObj = new CSCCmdDibu;
                break;
      case CmdDibuCollection:
                retObj = new CSCCmdDibuCollection;
                break;
	  case WaveformToolInfo:                
				retObj = new CSCCmdWaveformToolInfo;               
				break;  
	  case StilInfo:                
				retObj = new CSCStilInfo;               
				break;
	  case SaveStilJobOptions:                
				retObj = new CSCSaveStilJobOptions;               
				break;   
	  case TestExecState:                
		retObj = new CSCTestExecState;               
		break;   
	  case ShmooTestMethodTestObject:                
	  case ShmooTestMethodTestObjectMeasure:
		retObj = new CSCShmooTestMethodTestObject;               
		break;   
	  case ShmooParamTestMethod:                
		retObj = new CSCShmooParamTestMethod;               
		break;   
	  case WaveformToolScanInfo:                
				retObj = new CSCCmdWaveformToolScanInfo;               
				break;  
      case CmdHDVIPerSignal:
        retObj = new CSCCmdHDVIPerSignal;
        break;
	  case CmdHDVIPerSignalVal:                
				retObj = new CSCCmdHDVIPerSignalVal;               
				break;   
	  case CmdHDVI:                
				retObj = new CSCCmdHDVI;               
				break; 
	  case CmdHDVICollection:                
				retObj = new CSCCmdHDVICollection;               
				break;
	  // MemStream Classes
	  case MemStreamStrings:
		retObj = new CSCMemStreamStrings;
		break;
	  case MemStreamULongs:
		retObj = new CSCMemStreamULongs;
		break;
	  case MemStreamBools:
		retObj = new CSCMemStreamBools;
		break;
	  case MemStreamDoubles:
		retObj = new CSCMemStreamDoubles;
		break;

	  case MemStreamDCMPage:
		retObj = new CSCMemStreamDCMPage;
		break;
	  case MemStreamDCMPageMap:
		retObj = new CSCMemStreamDCMPageMap;
		break;
	  case MemStreamDCMPageMapCol:
		retObj = new CSCMemStreamDCMPageMapCol;
		break;
	  case MemStreamDCMConfig:
		retObj = new CSCMemStreamDCMConfig;
		break;
	  case MemStreamDCMPageConfig:
		retObj = new CSCMemStreamDCMPageConfig;
		break;

	  case MemStreamFlows:
		retObj = new CSCMemStreamFlows;
		break;
	  case MemStreamFlow:
		retObj = new CSCMemStreamFlow;
		break;
	  case MemStreamFlowNode:
		retObj = new CSCMemStreamFlowNode;
		break;
	  case MemStreamTODs:
		retObj = new CSCMemStreamTODs;
		break;
	  case MemStreamTOD:
		retObj = new CSCMemStreamTOD;
		break;
	  case MemStreamTMDs:
		retObj = new CSCMemStreamTMDs;
		break;
	  case MemStreamTMD:
		retObj = new CSCMemStreamTMD;
		break;

	  case MemStreamDSMPatternData:
		retObj = new CSCMemStreamDSMPatternData;
		break;
	  case MemStreamDSMPatternAttributes:
		retObj = new CSCMemStreamDSMPatternAttributes;
		break;
      default:
            return 0;
        }
	return retObj;
    }
    return 0;
}
// this is for multiple param share same class.
// Like Vih, Vil... all use ShmooLevel.
cscCmdData::eXMLObjectType CSCCmdNodeFactory::getObjTypeByName(const std::string &name)
{
    map <std::string, cscCmdData::eXMLObjectType>::iterator pos;
    if ((pos = m_cmdResultObjs.find(name)) != m_cmdResultObjs.end()){
        return ( pos->second );
    }
    return XML_UNKNOWN;
}
std::string CSCCmdNodeFactory::getObjName(cscCmdData::eXMLObjectType type) const
{
    switch (type) {
    case CmdApgSteering:
        return ("CmdApgSteering");
    case CmdApgSteeringSignal:
        return ("CmdApgSteeringSignal");
    case CmdStringCollection:
        return ("CmdStringCollection");
    case CmdIntCollection:
        return ("CmdIntCollection");
    case CmdLongLongCollection:
        return ("CmdLongLongCollection");
    case CmdEDAFeedback:
        return ("CmdEDAFeedback");
    case CmdEDAFeedbackCollection:
        return ("CmdEDAFeedbackCollection");
    case CmdWFTName:
	return ("CmdWFTName" );
    case CmdWFTNameCollection:
        return ("CmdWFTNameCollection" );
    case CmdDoubleCollection:
        return ("CmdDoubleCollection");
    case CmdSignal:
        return ("CmdSignal");
    case CmdSignalCollection:
        return ("CmdSignalCollection");
    case CmdGateTimer:
        return ("CmdGateTimer");
    case CmdGateTimerCollection:
        return ("CmdGateTimerCollection");
    case CmdDCLevels:
        return ("CmdDCLevels");
    case CmdDCLevelsCollection:
        return ("CmdDCLevelsCollection");
    case CmdDCLevelsPerSignal:
        return ("CmdDCLevelsPerSignal");
    case CmdPinPMU:
        return ("CmdPinPMU");
    case CmdPinPMUCollection:
        return ("CmdPinPMUCollection");
    case CmdPinPMUPerSignal:
        return ("CmdPinPMUPerSignal");
    case CmdDPS:
        return ("CmdDPS");
    case CmdDPSCollection:
        return ("CmdDPSCollection");
    case CmdDPSPerSignal:
        return ("CmdDPSPerSignal");
    case CmdVIS:
        return ("CmdVIS");
    case CmdVISCollection:
        return ("CmdVISCollection");
    case CmdVISPerSignal:
        return ("CmdVISPerSignal");
    case CmdTimingCollection:
        return ("CmdTimingCollection");
    case CmdTiming:
        return ("CmdTiming");
    case CmdTimingPerSignal:
        return ("CmdTimingPerSignal");
    case CmdWaveformTable:
        return ("CmdWaveformTable");
    case CmdWaveform:
        return ("CmdWaveform");
    case CmdTimeEvent:
        return ("CmdTimeEvent");
    case CmdVector:
        return ("CmdVector");
    case CmdPatternTable:
        return ("CmdPatternTable");
    case CmdPatternEntry:
        return ("CmdPatternEntry");
    case CmdPatternBlk:
	    return ("CmdPatternBlk");
    case CmdPatternBlkCol:
	    return ("CmdPatternBlkCol"); 
    case CmdPatternMem:
	    return ("CmdPatternMem");
    case CmdPatternMemCol:
	    return ("CmdPatternMemCol");
    case CmdScanEntry:
        return ("CmdScanEntry");
	case CmdScanMemCol:
		return ("CmdScanMemCol");
	case CmdScanChain:
		return ("CmdScanChain");
	case CmdScanStructures:
		return ("CmdScanStructures");
    case CmdPatternLabel:
	    return ("CmdPatternLabel");
    case CmdPatternLabelCol:
	    return ("CmdPatternLabelCol");
    case CmdUpdateNotice:
        return ("CmdUpdateNotice");
    case CmdDmdStatus:
        return "CmdDmdStatus";
    case CmdUintStringMap:
        return "CmdUintStringMap";
    case CmdStringStringMap:
        return "CmdStringStringMap";
    case MeasureGraph:
        return ("MeasureGraph");
    case Period:
        return ("Period");
    case Time:
        return ("Time");
    case Vih:
        return ("Vih");
    case Vil:
        return ("Vil");
    case Vihh:
        return ("Vihh");
    case Vol:
        return ("Vol");
    case Voh:
        return ("Voh");
    case VclampHi:
        return ("VClampHi");
    case VclampLo:
        return ("VClampLo");
    case ShmooLevel:
        return ("ShmooLevel");
    case ShmooSpec:
        return ("ShmooSpec");
    case DpsVForce:
        return ("DpsVForce");
    case DpsIlimitHi:
        return ("DpsIlimitHi");
    case DpsIlimitLo:
        return ("DpsIlimitLo");
    case VisVForce:
        return ("VisVForce");
    case VisIForce:
        return ("VisIForce");
    case VisLimitHi:
        return ("VisLimitHi");
    case VisLimitLo:
        return ("VisLimitLo");
    case VisDelay:
        return ("VisDelay");
    case VisSamples:
        return ("VisSamples");
    case PPmuVLimitHi:
        return ("PPmuVLimitHi");
    case PPmuVLimitLo:
        return ("PPmuVLimitLo");
    case PPmuILimitHi:
        return ("PPmuILimitHi");
    case PPmuILimitLo:
        return ("PPmuILimitLo");
    case PPmuVForce:
        return ("PPmuVForce");
    case PPmuIForce:
        return ("PPmuIForce");
    case PPmuVClampHi:
        return ("PPmuVClampHi");
    case PPmuVClampLo:
        return ("PPmuVClampLo");
    case HdviVisVForce:
        return ("HdviVisVForce");
    case HdviVisIForce:
        return ("HdviVisIForce");
    case HdviVisVLimitHi:
        return ("HdviVisVLimitHi");
    case HdviVisVLimitLo:
        return ("HdviVisVLimitLo");
    case HdviVisILimitHi:
        return ("HdviVisILimitHi");
    case HdviVisILimitLo:
        return ("HdviVisILimitLo");
    case HdviVisVClampHi:
        return ("HdviVisVClampHi");
    case HdviVisVClampLo:
        return ("HdviVisVClampLo");
    case HdviVisIClampSrc:
        return ("HdviVisIClampSrc");
    case HdviVisIClampSink:
        return ("HdviVisIClampSink");
    case HdviVisFrequency:
        return ("HdviVisFrequency");
    case HdviPasVForce:
        return ("HdviPasVForce");
    case HdviPasFrequency:
        return ("HdviPasFrequency");
    case CdbInstrumentCollection:
        return ("CdbInstrumentCollection");
    case CdbInstrumentDepends:
        return ("CdbInstrumentDepends");
    case CdbInstrumentHwRev:
        return ("CdbInstrumentHwRev");
    case CdbInstrumentFwRev:
        return ("CdbInstrumentFwRev");
    case CdbInstrumentFwInstall:
        return ("CdbInstrumentFwInstall");
    case CdbReleaseCollection:
        return ("CdbReleaseCollection");
    case CdbReleaseConfigs:
        return ("CdbReleaseConfigs");
    case CdbSoftwareDepends:
        return ("CdbSoftwareDepends");
    case CdbTesterCollection:
        return ("CdbTesterCollection");
    case CdbDefaultCollection:
        return ("CdbDefaultCollection");
    case ShmooMeasureRange:
        return ("ShmooMeasureRange");
    case ShmooMeasureRangeSet:
        return ("ShmooMeasureRangeSet");
    case ShmooMeasureRangeSetCol:
        return ("ShmooMeasureRangeSetCollection");
    case ShmooSetup:
        return ("ShmooSetup");
    case ShmooPlot:
        return ("ShmooPlot");
    case ShmooPlotCol:
        return ("ShmooPlotCollection");
    case ShmooTestResults:
        return ("ShmooTestResults");
    case ShmooData:
        return ("ShmooData");
    case ShmooSetupCol:
        return ("ShmooSetupCollection");
    case UserParam:
        return ("UserParam");
    case FuncTest:
        return ("FuncTest");
    case DPSTest:
        return ("DPSTest");
	case DPSMeas:
		return ("DPSMeas");
    case VISTest:
        return ("VISTest");
	case VISMeas:
		return ("VISMeas");
	case PinPMUTest:
		return ("PinPMUTest");
	case ADCMeas:
		return ("ADCMeas");
    case UserTest:
		return ("UserTest");
	case UserMeas:
        return ("UserMeas");
	case HDVIVisTest:
        return ("HDVIVisTest");
	case HDVIVisMeas:
        return ("HDVIVisMeas");
	case HDVIPasTest:
        return ("HDVIPasTest");
	case HDVIPasMeas:
        return ("HDVIPasMeas");
	case ShmooSummary:
		return ("ShmooSummary");
	case SpecBlockCol:
        return ("SpecBlockCollection");
    case SpecBlock:
        return ("SpecBlock");
    case SpecCatCol:
        return ("SpecCatCollection");
    case SpecCat:
        return ("SpecCat");
    case SpecVarCol:
        return ("SpecVarCollection");
    case SpecVar:
        return ("SpecVar");
    case SpecSelectorCol:
        return ("SpecSelectorCollection");
    case SpecSelector:
        return ("SpecSelector");
    case SpecValTypeCol:
        return ("SpecValTypeCollection");
    case SpecValType:
        return ("SpecValType");
    case SpecDependVar:
        return ("SpecDependVar");
    case SpecDependVarCol:
        return ("SpecDependVarCol");
    case PatternExecCol:
        return ("PatternExecCol");
    case TimingPatternExecCol:
        return ("TimingPatternExecCol");
    case PatternExec:
        return ("PatternExec");
    case PatternBurst:
        return ("PatternBurst");
    case PatternBurstCol:
        return ("PatternBurstCol");
    case IteOptions:
        return ("IteOptions");
    case PatToolOptions:
        return ("PatToolOptions");
    case IteToolOptions:
        return ("IteToolOptions");
    case StilToolOptions:
        return ("StilToolOptions");
    case VisualizeToolOptions:
        return ("VisualizeToolOptions");
    case JobOptions:
        return ("JobOptions");
    case PatToolJobOptions:
        return ("PatToolJobOptions");
    case IteJobOptions:
        return ("IteJobOptions");
    case StilToolJobOptions:
        return ("StilToolJobOptions");
    case VisualizeJobOptions:
        return ("VisualizeJobOptions");
    case VisualizePinState:
        return ("VisualizePinState");
    case VisualizePinStateCollection:
        return ("VisualizePinStateCollection");
    case VisualizePinPmu:
        return ("VisualizePinPmu");
    case VisualizePinPmuCollection:
        return ("VisualizePinPmuCollection");
    case VisualizeDps:
        return ("VisualizeDps");
    case VisualizeDpsCollection:
        return ("VisualizeDpsCollection");
    case VisualizeVis:
        return ("VisualizeVis");
    case VisualizeVisCollection:
        return ("VisualizeVisCollection");
    case VisualizeDpsMeasParam:
        return ("VisualizeDpsMeasParam");
    case VisualizeDpsMeasParamCollection:
        return ("VisualizeDpsMeasParamCollection");
    case CmdTestHeadInfo:
        return ("CmdTestHeadInfo");
    case CmdTestHeadInfoCol:
        return ("CmdTestHeadInfoCol");
    case SysconInfo:
        return ("SysconInfo");
    case VisualizeSetNotify:
		return ("VisualizeSetNotify");
    case VisualizeSetNotifyCollection:
		return ("VisualizeSetNotifyCollection");
    case BinDefsBlock:
        return ("BinDefsBlock");
    case BinDefsCol:
        return ("BinDefsCol");
    case BinCatCol:
        return ("BinCatCol");
    case BinDef:
        return ("BinDef");
    case BinCat:
        return ("BinCat");
    case BinMapCol:
        return ("BinMapCol");
    case BinMap:
        return ("BinMap");
    case CmdValueSiteMap:
        return ("CmdValueSiteMap");
    case WaveformResult:
        return ("WaveformResult");
    case WaveformParams:
        return ("WaveformParams");
    case CmdDibu:
        return ("CmdDibu");
    case CmdDibuCollection:
        return ("CmdDibuCollection");
    case WaveformToolInfo:        
		return ("WaveformToolInfo");   
    case StilInfo:        
		return ("StilInfo"); 
    case SaveStilJobOptions:        
		return ("SaveStilJobOptions"); 
    case TestExecState:        
		return "TestExecState"; 
    case ShmooTestMethodTestObject:        
		return "ShmooTestMethodTestObject"; 
    case ShmooTestMethodTestObjectMeasure:        
		return "ShmooTestMethodTestObjectMeasure"; 
    case ShmooParamTestMethod:        
		return "ShmooParamTestMethod"; 
    case WaveformToolScanInfo:        
		return ("WaveformToolScanInfo");   
    case CmdHDVIPerSignal:
        return "CmdHDVIPerSignal";
    case CmdHDVIPerSignalVal:        
		return "CmdHDVIPerSignalVal";
    case CmdHDVI:        
		return "CmdHDVI";
    case CmdHDVICollection:        
		return "CmdHDVICollection";

	// MemStream Class
	case MemStreamStrings:
		return "CSCMemStreamStrings";
	case MemStreamULongs:
		return "CSCMemStreamULongs";
	case MemStreamBools:
		return "CSCMemStreamBools";
	case MemStreamDoubles:
		return "CSCMemStreamDoubles";

	case MemStreamDCMPage:
		return "CSCMemStreamDCMPage";
	case MemStreamDCMPageMap:
		return "CSCMemStreamDCMPageMap";
	case MemStreamDCMPageMapCol:
		return "CSCMemStreamDCMPageMapCol";
	case MemStreamDCMConfig:
		return "CSCMemStreamDCMConfig";
	case MemStreamDCMPageConfig:
		return "CSCMemStreamDCMPageConfig";

	case MemStreamFlows:
		return "CSCMemStreamFlows";
	case MemStreamFlow:
		return "CSCMemStreamFlow";
	case MemStreamFlowNode:
		return "CSCMemStreamFlowNode";
	case MemStreamTODs:
		return "CSCMemStreamTODs";
	case MemStreamTOD:
		return "CSCMemStreamTOD";
	case MemStreamTMDs:
		return "CSCMemStreamTMDs";
	case MemStreamTMD:
		return "CSCMemStreamTMD";

	case MemStreamDSMPatternData:
		return "CSCMemStreamDSMPatternData";
	case MemStreamDSMPatternAttributes:
		return "CSCMemStreamDSMPatternAttributes";
    default:
        return "";
    }
}

// return the test method type used in user level. 
// The type defined in CscDmdApi.h
CSCShmooTestMethods CSCCmdNodeFactory::getTestMethodType(cscCmdData::eXMLObjectType type) const
{
	CSCShmooTestMethods methodType = FUNC_TEST;
	switch (type) {
	case DPSTest:
		methodType = DPS_TEST;
		break;
	case DPSMeas:
		methodType = DPS_MEAS;
		break;
	case VISTest:
		methodType = VIS_TEST;
		break;
	case VISMeas:
		methodType = VIS_MEAS;
		break;
	case ADCMeas:
		methodType = ADC_MEAS;
		break;
	case PinPMUTest:
		methodType = PINPMU_TEST;
		break;
	case FuncTest:
		methodType = FUNC_TEST;
		break;
	case UserTest:
		methodType = USER_TEST;
		break;
	case UserMeas:
		methodType = USER_MEAS;
		break;
    case HDVIVisTest:
		methodType = HDVI_VIS_TEST;
		break;
	case HDVIVisMeas:
		methodType = HDVI_VIS_MEAS;
		break;
	case HDVIPasTest:
		methodType = HDVI_PAS_TEST;
		break;
	case HDVIPasMeas:
		methodType = HDVI_PAS_MEAS;
		break;
	case ShmooTestMethodTestObject:
		methodType = TEST_OBJECT_TEST;
		break;
    case ShmooTestMethodTestObjectMeasure:
		methodType = TEST_OBJECT_MEAS;
		break;

	default:
		break;
	}
	return methodType;
}
CSCCmdNodeFactory * CSCCmdNodeFactory::getInstance()
{
	if ( m_instance == 0 ) {
		m_instance = new CSCCmdNodeFactory;
	}
	return m_instance;
}
