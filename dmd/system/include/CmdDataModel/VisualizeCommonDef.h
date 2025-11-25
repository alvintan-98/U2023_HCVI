//-----------------------------------------------------------------------------
//
//   Copyright(c) Credence Systems Inc., 2005
//
//   Version:        1.0
//
//   Date:           03/25/05
//
//   Author:         Hong Lin
//
//   Description:    visualize common def
//
//-----------------------------------------------------------------------------

#ifndef _CMDDATAMODEL_VISUALIZE_COMMONDEF_H
#define _CMDDATAMODEL_VISUALIZE_COMMONDEF_H

namespace Visualize {

enum SignalParameters {
	SignalName,
	SignalID,
	Module,
	Slot,
	Channel,
	Type,
	
	SigMaxParam,
};

enum PinStateParameters {
   	
	InitMode = 6,
	VForceMode,

	DriveMode,
	DriveState,
	DriveRange,
	DriveVIH,
	DriveVIL,
	DriveVIHH,
	
	ComparetorState,
	ComparetorRange,
	ComparetorVOH,
	ComparetorVOL,

	PinStateMaxParam,
};

enum PinPmuParam {
   	
	ForceMode = 6,
	PinPmuConnect,
	PinPmuStatus,
	
	ForceV,
	ILimitHi,
	ILimitLo,
	IRange,
	
	ForceI,
	VLimitHi,
	VLimitLo,
	VRange,

	ClampState,
	ClampRange,
	VClampHI,
	VClampLO,

	TestResult,
	ADCConnectStatus,
	ADCDelay,
	ADCMResult,

	PinPmuMaxParam,
};

enum DpsParam {
   	
	DpsIndex = 6,
	DpsConnect,
	
	DpsForceV,
	DpsForceVRange,
	
	DpsMeasMode,	
	DpsMeasFilter,
	
	DpsILimitHi,
	DpsILimitLo,
	DpsIRange,
	DpsVRange,

	DpsDelay,
	DpsSampleNum,
	DpsSampleInterval,
	
	DpsIClamp,
	DpsIClampRange,

	DpsMeasResult,
	DpsPassFail,

	DpsMaxParam,
};

enum VisParam {
   	
	VisVGate = 6,
	VisIGate,
	VisOGateHi,
	VisOGateLo,
	
	VisKelvinLink,
	VisKelvinClamp,

	VisPowerAmp,
	VisForceV,
	VisVRange,
	
	VisClampPos,
	VisClampNeg,
	VisClampRange,

	VisMeasMode,
	VisMeasDiffVRange,
	VisMeasFilter,
	VisMeasSampleMode,
	VisMeasSample,
	VisMeasFrequency,
	VisMeasPeriodic,
	VisMeasDelay,
	VisSlewRate,
	VisCompensation,
	VisLimitHi,
	VisLimitLo,
	VisResult,
	VisPassFail,

	VisMaxParam,

};

enum TimingParam {
   	
	TimingName,
	TimingWFT,
	TimingPeriod,
	TimingSignal,
	TimingWFC,
	TimingEvt0Val,
	TimingEvt0,
	TimingEvt1Val,
	TimingEvt1,
	TimingEvt2Val,
	TimingEvt2,
	TimingEvt3Val,
	TimingEvt3,
	TimingVectorBits,
	TimingDrvEnableTime,
	TimingEdge0Time,
	TimingEdge0Format,
	TimingEdge1Time,
	TimingEdge1Format,
	TimingEdge2Time,
	TimingEdge2Format,
	TimingEdge3Time,
	TimingEdge3Format,
	TimingMaxParam,
};

enum DibuParam{

	DibuChannelType = 6,
	DibuStatus,
	DibuConnectStatus,
	DibuSupplyStatus,
	DibuSupplyMode,
	DibuCBitsVal,
	DibuCBitsReadVal,

	DibuMaxParam,
};

enum HdviParam{

	HdviMode = 6,
	HdviOnOffStatus,

	HdviConForceLoop,
	HdviConSense,

	HdviForceMode,

	HdviVForce,
	HdviVForceRange,

	HdviIForce,
	HdviIForceRange,

	HdviVClamp,
	HdviVClampHi,
	HdviVClampHiRange,
	HdviVClampLo,
	HdviVClampLoRange,

	HdviIClamp,
	HdviIClampSrc,
	HdviIClampSrcRange,
	HdviIClampSink,
	HdviIClampSinkRange,
	
	HdviVLimitHi,
	HdviVLimitHiRange,
	HdviVLimitLo,
	HdviVLimitLoRange,
	HdviILimitHi,
	HdviILimitHiRange,
	HdviILimitLo,
	HdviILimitLoRange,

	HdviSlewRate,
	HdviCaptureSampleCount,
	HdviLoopMode,
	HdviStartAddress,
	HdviStopAddress,
	HdviClockFrequency,
	HdviRunMode,
	HdviIsBusy,

	HdviAlarm,
	HdviWaveformNum,

    HdviMeasResult,

	HdviMaxParam,

	HdviAvaVRanges,
	HdviAvaIRanges,
};

enum HdviAlarm{

	HdviAlarmSigName,
	
	HdviAlarmKelvin,
	HdviAlarmVoltage,
	HdviAlarmCurrent,
	HdviAlarmTemperature,

	HdviRealtimeAlarmKelvin,
	HdviRealtimeAlarmVoltage,
	HdviRealtimeAlarmCurrent,
	HdviRealtimeAlarmTemperature,

	HdviLatchedAlarmKelvin,
	HdviLatchedAlarmVoltage,
	HdviLatchedAlarmCurrent,
	HdviLatchedAlarmTemperature,
	
	HdviAlarmKelvinLimit,
	HdviAlarmTemperatureLimit,

	HdviAlarmMaxParam,
};

enum HdviWaveform{

	HdviWaveformSigName,
	HdviWaveformName,
	HdviWaveformAddress,
	HdviWaveformSize,

	HdviWaveformMaxParam,
};

};  // end namespace visualize

#endif //_CMDDATAMODEL_VISUALIZE_COMMONDEF_H

