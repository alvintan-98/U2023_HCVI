//Linux Style EOL


//////////////////////////////////////////////////////////////////////////////
//
// File: taskXXX.cpp
//
// Copy this file with another name (by replacing XXX with short task name)
// to add a new task to task (.so) library.
// Replace also all "XXX" below in this file.
// Do the same tith taskXXX.h.
// Change sample implenetation of RegisterTask() and RunTask() functions
// according to new task needs.
// Add this file to appropriate task library makefile.
// Do not forget to add AddTask(new taskYouTask); call to OnLoadLibrary()
// function in initYourLibrary.cpp file.
//
//////////////////////////////////////////////////////////////////////////////
/*
 * Jan 15th 2010, RGB: Changed for Write Enable bits (indicated by @@ )
*/

#ifdef WIN32
#include <windows.h>
#define  strcasecmp  stricmp
#else
#include <unistd.h>
#endif

#include <string>
#include "CSCHDVIDiagReset.h"
#include "PhxUtils.h"

#define VERIFYREG(reg, hexexp, hexread, comment) \
{	\
	inst()->readReg(slot(), reg, hexread); \
	teTaskResult teResult = (teTaskResult)ReportMsrmntResultOSI( \
					getTestID(iSubTestNumber++), \
					getCurrentTaskName(), \
					U_HEX32, \
					(csc::UINT32)hexexp, 	\
					(csc::UINT32)hexread,	\
					(csc::UINT32)hexexp, 	\
					comment); \
	if(teResult == keTR_FAILED) \
		pass = false; \
	ReportMsrmntResult(teResult);\
}

#define VERIFYREG_HL(reg, hexexpL, hexread, hexexpH, comment) \
{	\
	inst()->readReg(slot(), reg, hexread); \
	teTaskResult teResult = (teTaskResult)ReportMsrmntResultOSI( \
					getTestID(iSubTestNumber++), \
					getCurrentTaskName(), \
					U_HEX32, \
					(csc::UINT32)hexexpL, 	\
					(csc::UINT32)hexread,	\
					(csc::UINT32)hexexpH, 	\
					comment); \
	if(teResult == keTR_FAILED) \
		pass = false; \
	ReportMsrmntResult(teResult);\
}

#define VERIFYREG_CH(reg, hexexp, hexread, comment) \
{	\
	inst()->readReg(slot(), reg, hexread); \
	teTaskResult teResult = (teTaskResult)ReportMsrmntResultOSI( \
					getTestID(iSubTestNumber), \
					getCurrentTaskName(), \
					U_HEX32, \
					(csc::UINT32)hexexp, 	\
					(csc::UINT32)hexread,	\
					(csc::UINT32)hexexp, 	\
					comment); \
	if(teResult == keTR_FAILED) \
		pass = false; \
	ReportMsrmntResult(teResult);\
}

//version stuff
#define __CSCHDVIVERSION "$Rev: 999 $"

extern DiagRegistry localRegistry[];

std::string HDVIDiagPowerupReset::getBuildDate()
{
	return __DATE__;
}

std::string HDVIDiagPowerupReset::getBuildTime()
{
	return __TIME__;
}

csc::UINT32 HDVIDiagPowerupReset::getVersion()
{
	std::string strrev = __CSCHDVIVERSION;
	strrev = strrev.substr(5);
	return atol(strrev.c_str());
}

std::string HDVIDiagSoftwareReset::getBuildDate()
{
	return __DATE__;
}

std::string HDVIDiagSoftwareReset::getBuildTime()
{
	return __TIME__;
}

csc::UINT32 HDVIDiagSoftwareReset::getVersion()
{
	std::string strrev = __CSCHDVIVERSION;
	strrev = strrev.substr(5);
	return atol(strrev.c_str());
}

using namespace std;

void HDVIDiagPowerupReset::UpdateCharParams()
{
}

bool HDVIDiagPowerupReset::test()
{
	bool pass = true;
	csc::UINT32 hexread;
	//int iTestNumber=HDVI_TN_DIAG_POWERUP_RESET;
	int iSubTestNumber=0;

	const char *testName = "Check powerup reset";
	m_dlog->useRegistry(localRegistry);
	setCurrentTaskName(testName);
	m_dlog->DLogTestTitle(testName);

	// give the BI a reset
	inst()->writeReg(slot(), CSCHDVI_BI_Reset, 0x800);
	wait(1); // give the hartdware the time to reset...

	// check BI registers
	VERIFYREG(CSCHDVI_BI_TAlarmValue            , 0x0C240000, hexread,		"check BI registers: BI_TAlarmValue");
	VERIFYREG(CSCHDVI_BI_LBUSClk                , 0x00000000, hexread,		"check BI registers: BI_LBUSClk");
	VERIFYREG(CSCHDVI_BI_alarmlatch             , 0x00000000, hexread,		"check BI registers: BI_alarmlatch");
	VERIFYREG(CSCHDVI_BI_mmhostbaseaddr         , 0x00000000, hexread,		"check BI registers: BI_mmhostbaseaddr");
	VERIFYREG(CSCHDVI_BI_mmhostmsgbse           , 0x00000000, hexread,		"check BI registers: BI_mmhostmsgbse");
	VERIFYREG(CSCHDVI_BI_rTrig0                 , 0x00000000, hexread,		"check BI registers: BI_rTrig0");
	VERIFYREG(CSCHDVI_BI_rTrig1                 , 0x00000000, hexread,		"check BI registers: BI_rTrig1");
	VERIFYREG(CSCHDVI_BI_rTrig2                 , 0x00000000, hexread,		"check BI registers: BI_rTrig2");
	VERIFYREG(CSCHDVI_BI_rTrig3                 , 0x00000000, hexread,		"check BI registers: BI_rTrig3");
	VERIFYREG(CSCHDVI_BI_rTrig4                 , 0x00000000, hexread,		"check BI registers: BI_rTrig4");
	VERIFYREG(CSCHDVI_BI_rTrig5                 , 0x00000000, hexread,		"check BI registers: BI_rTrig5");
	VERIFYREG(CSCHDVI_BI_rTrig6                 , 0x00000000, hexread,		"check BI registers: BI_rTrig6");
	VERIFYREG(CSCHDVI_BI_rTrig7                 , 0x00000000, hexread,		"check BI registers: BI_rTrig7");
	VERIFYREG(CSCHDVI_BI_trgwrdly               , 0x00000010, hexread,		"check BI registers: BI_trgwrdly");
	VERIFYREG(CSCHDVI_BI_trgrddly               , 0x00000010, hexread,		"check BI registers: BI_trgrddly");
	VERIFYREG(CSCHDVI_BI_trigdly                , 0x00000020, hexread,		"check BI registers: BI_trigdly");
	VERIFYREG(CSCHDVI_BI_fifodepth              , 0x00000000, hexread,		"check BI registers: BI_fifodepth");
	VERIFYREG(CSCHDVI_BI_calbusrly              , 0x00000000, hexread,		"check BI registers: BI_calbusrly");
	VERIFYREG(CSCHDVI_BI_scopemuxa              , 0x00000000, hexread,		"check BI registers: BI_scopemuxa");
	VERIFYREG(CSCHDVI_BI_scopemuxb              , 0x00000000, hexread,		"check BI registers: BI_scopemuxb");
	VERIFYREG(CSCHDVI_BI_trigoutselgen          , 0x00000000, hexread,		"check BI registers: BI_trigoutselgen");
	VERIFYREG(CSCHDVI_BI_xxxxxxxx               , 0x00000100, hexread,		"check BI registers: BI_xxxxxxxx");
	VERIFYREG(CSCHDVI_BI_dpin96id               , 0x00000000, hexread,		"check BI registers: BI_dpin96id");
	VERIFYREG(CSCHDVI_BI_masterphysaddr         , 0x00000000, hexread,		"check BI registers: BI_masterphysaddr");
	VERIFYREG(CSCHDVI_BI_mastercurraddr         , 0x00000000, hexread,		"check BI registers: BI_mastercurraddr");
	VERIFYREG(CSCHDVI_BI_mastermodecsr0         , 0x00000000, hexread,		"check BI registers: BI_mastermodecsr0");
	VERIFYREG(CSCHDVI_BI_mastermodecrc32        , 0xFFFFFFFF, hexread,		"check BI registers: BI_mastermodecrc32");
	VERIFYREG(CSCHDVI_BI_jtagcsr                , 0x00000100, hexread,		"check BI registers: BI_jtagcsr");
	VERIFYREG(CSCHDVI_BI_ic2biint               , 0x00000000, hexread,		"check BI registers: BI_ic2biint");
	VERIFYREG(CSCHDVI_BI_bistat                 , 0x00000003, hexread,		"check BI registers: BI_bistat");
	VERIFYREG(CSCHDVI_BI_dmacount               , 0x00000000, hexread,		"check BI registers: BI_dmacount");

	// check IC registers
	VERIFYREG(CSCHDVI_IC_CALRelays              , 0x00000000, hexread,		"check IC registers: IC_CALRelays");
	VERIFYREG(CSCHDVI_IC_CALLoad                , 0x00000000, hexread,		"check IC registers: IC_CALLoad");

	// Check VIS registers
	VERIFYREG(CSCHDVI_VIS_VoltageClamps         , 0x00000000, hexread,		"check VIS registers: VIS_VoltageClamps");
	VERIFYREG(CSCHDVI_VIS_MeasurementUnit       , 0x00000000, hexread,		"check VIS registers: VIS_MeasurementUnit");
	VERIFYREG(CSCHDVI_VIS_CMRRAdjust            , 0x00000000, hexread,		"check VIS registers: VIS_CMRRAdjust");
	VERIFYREG(CSCHDVI_VIS_ForceVoltage          , 0x00000000, hexread,		"check VIS registers: VIS_ForceVoltage");
	VERIFYREG(CSCHDVI_VIS_MonitorFeedback       , 0x00000000, hexread,		"check VIS registers: VIS_MonitorFeedback");

	VERIFYREG(CSCHDVI_VIS_Mode                  , 0x00000000, hexread,		"check VIS registers: VIS_Mode");
	VERIFYREG(CSCHDVI_VIS_ForceSence            , 0x00000000, hexread,		"check VIS registers: VIS_ForceSence");
	VERIFYREG(CSCHDVI_VIS_SlewRateOptions       , 0x00000000, hexread,		"check VIS registers: VIS_SlewRateOptions");
	VERIFYREG(CSCHDVI_VIS_DACCalUpperBits       , 0x00000000, hexread,		"check VIS registers: VIS_DACCalUpperBits");
	VERIFYREG(CSCHDVI_VIS_DACCalMiddleBits      , 0x00000000, hexread,		"check VIS registers: VIS_DACCalMiddleBits");

	VERIFYREG(CSCHDVI_VIS_KelvinClampAlarms     , 0x00000000, hexread,		"check VIS registers: VIS_KelvinClampAlarms");
	VERIFYREG(CSCHDVI_VIS_TemperatureAlarm      , 0x00000000, hexread,		"check VIS registers: VIS_TemperatureAlarm");
	VERIFYREG(CSCHDVI_VIS_AlarmControl          , 0x00000000, hexread,		"check VIS registers: VIS_AlarmControl");

	VERIFYREG(CSCHDVI_VIS_LU_ADCOffset          , 0x00000000, hexread,		"check VIS registers: VIS_LU_ADCOffset");
	VERIFYREG(CSCHDVI_VIS_LU_ADCGain            , 0x00000000, hexread,		"check VIS registers: VIS_LU_ADCGain");

	VERIFYREG(CSCHDVI_VIS_RTDACRangeSel         , 0x00000000, hexread,		"check VIS registers: VIS_RTDACRangeSel");
	VERIFYREG(CSCHDVI_VIS_ADDERStartAddr        , 0x00000000, hexread,		"check VIS registers: VIS_ADDERStartAddr");
	VERIFYREG(CSCHDVI_VIS_ADDERIncAddr          , 0x00000000, hexread,		"check VIS registers: VIS_ADDERIncAddr");
	VERIFYREG(CSCHDVI_VIS_RTDACControl          , 0x00000000, hexread,		"check VIS registers: VIS_RTDACControl");
	VERIFYREG(CSCHDVI_VIS_RTDACLevel            , 0x00000000, hexread,		"check VIS registers: VIS_RTDACLevel");

	VERIFYREG(CSCHDVI_VIS_RTDelta               , 0x00000000, hexread,		"check VIS registers: VIS_RTDelta");
	VERIFYREG(CSCHDVI_VIS_RTDACForce0Value      , 0x00000000, hexread,		"check VIS registers: VIS_RTDACForce0Value");
	VERIFYREG(CSCHDVI_VIS_RTDACForce1Value      , 0x00000000, hexread,		"check VIS registers: VIS_RTDACForce1Value");
	VERIFYREG(CSCHDVI_VIS_ICLSource             , 0x00004000, hexread,		"check VIS registers: VIS_ICLSource");
	VERIFYREG(CSCHDVI_VIS_ICLSink               , 0x00000000, hexread,		"check VIS registers: VIS_ICLSink");

	VERIFYREG(CSCHDVI_VIS_VCLSource             , 0x00000000, hexread,		"check VIS registers: VIS_VCLSource");
	VERIFYREG(CSCHDVI_VIS_VCLSink               , 0x00000000, hexread,		"check VIS registers: VIS_VCLSink");
	VERIFYREG(CSCHDVI_VIS_RTDACCALUpperBits     , 0x00000000, hexread,		"check VIS registers: VIS_RTDACCALUpperBits");
	VERIFYREG(CSCHDVI_VIS_RTDACCALMiddleBits    , 0x00000000, hexread,		"check VIS registers: VIS_RTDACCALMiddleBits");
	VERIFYREG(CSCHDVI_VIS_VMid                  , 0x00000000, hexread,		"check VIS registers: VIS_VMid");

	VERIFYREG(CSCHDVI_VIS_DieID                 , 0x00000000, hexread,		"check VIS registers: VIS_DieID");
	VERIFYREG(CSCHDVI_VIS_RTDACForce0Offset     , 0x00000000, hexread,		"check VIS registers: VIS_RTDACForce0Offset");
	VERIFYREG(CSCHDVI_VIS_RTDACForce1Offset     , 0x00000000, hexread,		"check VIS registers: VIS_RTDACForce1Offset");
	VERIFYREG(CSCHDVI_VIS_RTDACForce0Gain       , 0x00000000, hexread,		"check VIS registers: VIS_RTDACForce0Gain");
	VERIFYREG(CSCHDVI_VIS_RTDACForce1Gain       , 0x00000000, hexread,		"check VIS registers: VIS_RTDACForce1Gain");

	VERIFYREG(CSCHDVI_VIS_ICLSourceOffset       , 0x00000000, hexread,		"check VIS registers: VIS_ICLSourceOffset");
	VERIFYREG(CSCHDVI_VIS_ICLSourceGain         , 0x00000000, hexread,		"check VIS registers: VIS_ICLSourceGain");
	VERIFYREG(CSCHDVI_VIS_ICLSinkOffset         , 0x00000000, hexread,		"check VIS registers: VIS_ICLSinkOffset");
	VERIFYREG(CSCHDVI_VIS_ICLSinkGain           , 0x00000000, hexread,		"check VIS registers: VIS_ICLSinkGain");
	VERIFYREG(CSCHDVI_VIS_VCLSourceOffset       , 0x00000000, hexread,		"check VIS registers: VIS_VCLSourceOffset");

	VERIFYREG(CSCHDVI_VIS_VCLSourceGain         , 0x00000000, hexread,		"check VIS registers: VIS_VCLSourceGain");
	VERIFYREG(CSCHDVI_VIS_VCLSinkOffset         , 0x00000000, hexread,		"check VIS registers: VIS_VCLSinkOffset");
	VERIFYREG(CSCHDVI_VIS_VCLSinkGain           , 0x00000000, hexread,		"check VIS registers: VIS_VCLSinkGain");

	VERIFYREG(CSCHDVI_VIS_StartMeasurement      , 0x00000000, hexread,		"check VIS registers: VIS_StartMeasurement");
	VERIFYREG(CSCHDVI_VIS_TestCommand           , 0x00000000, hexread,		"check VIS registers: VIS_TestCommand");
	VERIFYREG(CSCHDVI_VIS_MeasuredValueLow      , 0x00000000, hexread,		"check VIS registers: VIS_MeasuredValueLow");
	VERIFYREG(CSCHDVI_VIS_MeasuredValueHigh     , 0x00000000, hexread,		"check VIS registers: VIS_MeasuredValueHigh");
	VERIFYREG(CSCHDVI_VIS_Relays                , 0x00000000, hexread,		"check VIS registers: VIS_Relays");

	VERIFYREG(CSCHDVI_VIS_MeasBufPointer        , 0x00000000, hexread,		"check VIS registers: VIS_MeasBufPointer");
	VERIFYREG(CSCHDVI_VIS_WaveBufPointer        , 0x00000000, hexread,		"check VIS registers: VIS_WaveBufPointer");
	VERIFYREG(CSCHDVI_VIS_WaveBufStart          , 0x00000000, hexread,		"check VIS registers: VIS_WaveBufStart");
	VERIFYREG(CSCHDVI_VIS_WaveBufEnd            , 0x00000000, hexread,		"check VIS registers: VIS_WaveBufEnd");
	VERIFYREG(CSCHDVI_VIS_Events                , 0x00000E0D, hexread,		"check VIS registers: VIS_Events");

	VERIFYREG(CSCHDVI_IC_GROUP_VISSelect0_RO    , 0x00000001, hexread,		"check VIS registers: IC_GROUP_VISSelect0_RO");
	VERIFYREG(CSCHDVI_IC_GROUP_VISSelect32_RO   , 0x00000000, hexread,		"check VIS registers: IC_GROUP_VISSelect32_RO");
	VERIFYREG(CSCHDVI_IC_GROUP_VISSelect64_RO   , 0x00000000, hexread,		"check VIS registers: IC_GROUP_VISSelect64_RO");

	VERIFYREG(CSCHDVI_VIS_EventStatus           , 0x00000000, hexread,		"check VIS registers: VIS_EventStatus");
	VERIFYREG(CSCHDVI_VIS_ICLSource             , 0x00004000, hexread,		"check VIS registers: VIS_ICLSource");
	VERIFYREG(CSCHDVI_VIS_Events                , 0x00000E0D, hexread,		"check VIS registers: Events");     // @@
	VERIFYREG(CSCHDVI_VIS_MeasBufControl        , 0x0000000F, hexread,		"check VIS registers: VIS_MeasBufControl");     // @@
	VERIFYREG(CSCHDVI_VIS_Measurement_Config    , 0x00000000, hexread,		"check VIS registers: VIS_Measurement_Config");     // @@
	VERIFYREG(CSCHDVI_Temp_Alarm_Control        , 0x00000000, hexread,		"check VIS registers: Temp_Alarm_Control");     // @@

	// Check PAS registers
	VERIFYREG(CSCHDVI_PAS_MMODE                 , 0x00000000, hexread,		"check PAS registers: PAS_MMODE");
	VERIFYREG(CSCHDVI_PAS_SWTrigger             , 0x00000000, hexread,		"check PAS registers: PAS_SWTrigger");
	VERIFYREG(CSCHDVI_PAS_TestLED               , 0x00000000, hexread,		"check PAS registers: PAS_TestLED");

	// PAS A
	VERIFYREG(CSCHDVI_PAS_StartAddress          , 0x00000000, hexread,		"check PAS A registers: PAS_StartAddress");
	VERIFYREG(CSCHDVI_PAS_EndAddress            , 0x0001FFFF, hexread,		"check PAS A registers: PAS_EndAddress");
	VERIFYREG(CSCHDVI_PAS_TriggerClockSelect    , 0x00000000, hexread,		"check PAS A registers: PAS_TriggerClockSelect");
	VERIFYREG(CSCHDVI_PAS_DAC                   , 0x00000000, hexread,		"check PAS A registers: PAS_DAC");
	VERIFYREG(CSCHDVI_PAS_Range                 , 0x00000000, hexread,		"check PAS A registers: PAS_Range");
	VERIFYREG(CSCHDVI_PAS_LoopMode              , 0x00000000, hexread,		"check PAS A registers: PAS_LoopMode");
	VERIFYREG(CSCHDVI_PAS_IdleStatusControl     , 0x00000000, hexread,		"check PAS A registers: PAS_IdleStatusControl");
	VERIFYREG(CSCHDVI_PAS_ManualDDS             , 0x00000000, hexread,		"check PAS A registers: PAS_ManualDDS");
	VERIFYREG(CSCHDVI_PAS_DDSControl            , 0x00000000, hexread,		"check PAS A registers: PAS_DDSControl");
	VERIFYREG(CSCHDVI_PAS_ResetAddressCounter   , 0x00000000, hexread,		"check PAS A registers: PAS_ResetAddressCounter");
	VERIFYREG(CSCHDVI_PAS_ReTriggerMode         , 0x00000000, hexread,		"check PAS A registers: PAS_ReTriggerMode");
	VERIFYREG(CSCHDVI_PAS_DDSRegisterBase       , 0x00000000, hexread,		"check PAS A registers: PAS_DDSRegisterBase");

	VERIFYREG(CSCHDVI_PAS_SampleClockDevider    , 0x00000064, hexread,		"check PAS A registers: PAS_SampleClockDevider");
	VERIFYREG(CSCHDVI_PAS_TriggerMux            , 0x00000010, hexread,		"check PAS A registers: PAS_TriggerMux");

	//PAS B
	VERIFYREG(CSCHDVI_PAS_StartAddress          | CSCHDVI_PAS_CHANNEL_B_OFFSET , 0x00000000, hexread,		"check PAS B registers: PAS_StartAddress");
	VERIFYREG(CSCHDVI_PAS_EndAddress            | CSCHDVI_PAS_CHANNEL_B_OFFSET , 0x0001FFFF, hexread,		"check PAS B registers: PAS_EndAddress");
	VERIFYREG(CSCHDVI_PAS_TriggerClockSelect    | CSCHDVI_PAS_CHANNEL_B_OFFSET , 0x00000000, hexread,		"check PAS B registers: PAS_TriggerClockSelect");
	VERIFYREG(CSCHDVI_PAS_DAC                   | CSCHDVI_PAS_CHANNEL_B_OFFSET , 0x00000000, hexread,		"check PAS B registers: PAS_DAC");
	VERIFYREG(CSCHDVI_PAS_Range                 | CSCHDVI_PAS_CHANNEL_B_OFFSET , 0x00000000, hexread,		"check PAS B registers: PAS_Range");
	VERIFYREG(CSCHDVI_PAS_LoopMode              | CSCHDVI_PAS_CHANNEL_B_OFFSET , 0x00000000, hexread,		"check PAS B registers: PAS_LoopMode");
	VERIFYREG(CSCHDVI_PAS_IdleStatusControl     | CSCHDVI_PAS_CHANNEL_B_OFFSET , 0x00000000, hexread,		"check PAS B registers: PAS_IdleStatusControl");
	VERIFYREG(CSCHDVI_PAS_ManualDDS             | CSCHDVI_PAS_CHANNEL_B_OFFSET , 0x00000000, hexread,		"check PAS B registers: PAS_ManualDDS");
	VERIFYREG(CSCHDVI_PAS_DDSControl            | CSCHDVI_PAS_CHANNEL_B_OFFSET , 0x00000000, hexread,		"check PAS B registers: PAS_DDSControl");
	VERIFYREG(CSCHDVI_PAS_ResetAddressCounter   | CSCHDVI_PAS_CHANNEL_B_OFFSET , 0x00000000, hexread,		"check PAS B registers: PAS_ResetAddressCounter");
	VERIFYREG(CSCHDVI_PAS_ReTriggerMode         | CSCHDVI_PAS_CHANNEL_B_OFFSET , 0x00000000, hexread,		"check PAS B registers: PAS_ReTriggerMode");
	VERIFYREG(CSCHDVI_PAS_DDSRegisterBase       | CSCHDVI_PAS_CHANNEL_B_OFFSET , 0x00000000, hexread,		"check PAS B registers: PAS_DDSRegisterBase");

	VERIFYREG(CSCHDVI_PAS_SampleClockDevider    | CSCHDVI_PAS_CHANNEL_B_OFFSET , 0x00000064, hexread,		"check PAS B registers: PAS_SampleClockDevider");
	VERIFYREG(CSCHDVI_PAS_TriggerMux            | CSCHDVI_PAS_CHANNEL_B_OFFSET , 0x00000010, hexread,		"check PAS B registers: PAS_TriggerMux");

	if(!pass)
	{
		setFail();
	}

	return pass;
}

void HDVIDiagSoftwareReset::UpdateCharParams()
{
}

bool HDVIDiagSoftwareReset::test()
{
	bool pass = true;
	csc::UINT32 hexread;
	unsigned int nChannel;
	int iSubTestNumber=0;

	char *testName = (char *) "Check software reset";
	m_dlog->useRegistry(localRegistry);
	setCurrentTaskName(testName);
	m_dlog->DLogTestTitle(testName);

	// check IC registers
	setChannel(0);
	inst()->select(sig());

	inst()->reset(sig(), RESET_ALL);

	PhxUtils::DmdBus_waitMilliSecDly(slot(), 100);


	VERIFYREG(CSCHDVI_IC_MemoryBankSelect       , 0x00000080, hexread,		"check IC registers: IC_MemoryBankSelect");
	VERIFYREG(CSCHDVI_IC_ICStatus2              , 0x005A0000, hexread,		"check IC registers: IC_ICStatus2");
	VERIFYREG(CSCHDVI_IC_CALRelays              , 0x00000000, hexread,		"check IC registers: IC_CALRelays");
	VERIFYREG(CSCHDVI_IC_CALLoad                , 0x00000000, hexread,		"check IC registers: IC_CALLoad");

	for (nChannel=0; nChannel<72; nChannel++)
	{    
		setChannel(nChannel);
		inst()->select(sig());

		VERIFYREG_CH(0x801030      , 0x00000000, hexread, "check register 0x801030");
		iSubTestNumber++;
		VERIFYREG_CH(0x801100      , 0x00000000, hexread, "check register 0x801100");
		iSubTestNumber--;
	}
	iSubTestNumber+=2;

	setChannel(0);
	inst()->select(sig());

	// Check VIS registers
	VERIFYREG(CSCHDVI_VIS_VoltageClamps         , 0x00000002, hexread,		"check VIS registers: VIS_VoltageClamps");
	VERIFYREG(CSCHDVI_VIS_MeasurementUnit       , 0x00000002, hexread,		"check VIS registers: VIS_MeasurementUnit");

	VERIFYREG(CSCHDVI_VIS_ForceVoltage          , 0x00000003, hexread,		"check VIS registers: VIS_ForceVoltage");
	VERIFYREG(CSCHDVI_VIS_MonitorFeedback       , 0x00000501, hexread,		"check VIS registers: VIS_MonitorFeedback");

	VERIFYREG(CSCHDVI_VIS_Mode                  , 0x00001504, hexread,		"check VIS registers: VIS_Mode");
	VERIFYREG(CSCHDVI_VIS_ForceSence            , 0x00000010, hexread,		"check VIS registers: VIS_ForceSence");
	VERIFYREG(CSCHDVI_VIS_SlewRateOptions       , 0x000003D0, hexread,		"check VIS registers: VIS_SlewRateOptions");

	VERIFYREG(CSCHDVI_VIS_KelvinClampAlarms     , 0x0000046F, hexread,		"check VIS registers: VIS_KelvinClampAlarms");
	VERIFYREG(CSCHDVI_VIS_TemperatureAlarm      , 0x00000000, hexread,		"check VIS registers: VIS_TemperatureAlarm");
	VERIFYREG(CSCHDVI_VIS_AlarmControl          , 0x00000000, hexread,		"check VIS registers: VIS_AlarmControl");

	VERIFYREG(CSCHDVI_VIS_RTDACRangeSel         , 0x00000002, hexread,		"check VIS registers: VIS_RTDACRangeSel");
	VERIFYREG(CSCHDVI_VIS_ADDERStartAddr        , 0x00000000, hexread,		"check VIS registers: VIS_ADDERStartAddr");
	VERIFYREG(CSCHDVI_VIS_ADDERIncAddr          , 0x00000000, hexread,		"check VIS registers: VIS_ADDERIncAddr");
	VERIFYREG(CSCHDVI_VIS_RTDACControl          , 0x00000100, hexread,		"check VIS registers: VIS_RTDACControl");
	VERIFYREG(CSCHDVI_VIS_RTDACLevel            , 0x00000000, hexread,		"check VIS registers: VIS_RTDACLevel");

	VERIFYREG(CSCHDVI_VIS_RTDelta               , 0x00000000, hexread,		"check VIS registers: VIS_RTDelta");
	// SPR 134559:  unsure about the merge of the following 2 lines:
	//VERIFYREG(CSCHDVI_VIS_RTDACForce0Value      , 0x00007800, hexread);
	//VERIFYREG(CSCHDVI_VIS_RTDACForce1Value      , 0x00008000, hexread);
	VERIFYREG_HL(CSCHDVI_VIS_RTDACForce1Value     , 0x00007fff, hexread , 0x00008000,		"check VIS registers: VIS_RTDACForce1Value");
	VERIFYREG(CSCHDVI_VIS_ICLSource             , 0x00003200, hexread,		"check VIS registers: VIS_ICLSource");
	VERIFYREG(CSCHDVI_VIS_ICLSink               , 0x00003200, hexread,		"check VIS registers: VIS_ICLSink");

	VERIFYREG(CSCHDVI_VIS_VCLSource             , 0x0000EFFF, hexread,		"check VIS registers: VIS_VCLSource");
	VERIFYREG(CSCHDVI_VIS_VCLSink               , 0x00000000, hexread,		"check VIS registers: VIS_VCLSink");
	VERIFYREG(CSCHDVI_VIS_VMid                  , 0x00000000, hexread,		"check VIS registers: VIS_VMid");

	VERIFYREG(CSCHDVI_VIS_TestCommand           , 0x00000000, hexread,		"check VIS registers: VIS_TestCommand");
	VERIFYREG(CSCHDVI_VIS_Relays                , 0x00000000, hexread,		"check VIS registers: VIS_Relays");

	VERIFYREG(CSCHDVI_VIS_DACCorrection         , 0x00000000, hexread,		"check VIS registers: VIS_DACCorrection");

	VERIFYREG(CSCHDVI_VIS_MeasBufPointer        , 0x00000000, hexread,		"check VIS registers: VIS_MeasBufPointer");
	VERIFYREG(CSCHDVI_VIS_WaveBufPointer        , 0x00000000, hexread,		"check VIS registers: VIS_WaveBufPointer");
	VERIFYREG(CSCHDVI_VIS_WaveBufStart          , 0x00000000, hexread,		"check VIS registers: VIS_WaveBufStart");
	VERIFYREG(CSCHDVI_VIS_WaveBufEnd            , 0x00000000, hexread,		"check VIS registers: VIS_WaveBufEnd");
	VERIFYREG(CSCHDVI_VIS_Events                , 0x00000E0D, hexread,		"check VIS registers: VIS_Events");

	VERIFYREG(CSCHDVI_IC_GROUP_VISSelect0_RO    , 0x00000001, hexread,		"check IC_GROUP registers: IC_GROUP_VISSelect0_RO");
	VERIFYREG(CSCHDVI_IC_GROUP_VISSelect32_RO   , 0x00000000, hexread,		"check IC_GROUP registers: IC_GROUP_VISSelect32_RO");
	VERIFYREG(CSCHDVI_IC_GROUP_VISSelect64_RO   , 0x00000000, hexread,		"check IC_GROUP registers: IC_GROUP_VISSelect64_RO");

	VERIFYREG(CSCHDVI_VIS_EventStatus           , 0x00000000, hexread,		"check VIS registers: VIS_EventStatus");

	VERIFYREG(CSCHDVI_VIS_Events                , 0x00000E0D, hexread,		"check VIS registers: VIS_EventStatus");
	VERIFYREG(CSCHDVI_VIS_MeasBufControl        , 0x0000000F, hexread,		"check VIS registers: VIS_MeasBufControl");
	VERIFYREG(CSCHDVI_VIS_Measurement_Config    , 0x00001023, hexread,		"check VIS registers: VIS_Measurement_Config");
	VERIFYREG(CSCHDVI_Temp_Alarm_Control        , 0x00000000, hexread,		"check VIS registers: Temp_Alarm_Control");

	// Check PAS registers
	VERIFYREG(CSCHDVI_PAS_MMODE                 , 0x00000000, hexread,		"check PAS registers: PAS_MMODE");
	VERIFYREG(CSCHDVI_PAS_SWTrigger             , 0x00000000, hexread,		"check PAS registers: PAS_SWTrigger");
	VERIFYREG(CSCHDVI_PAS_TestLED               , 0x00000000, hexread,		"check PAS registers: PAS_TestLED");

	// PAS A
	VERIFYREG(CSCHDVI_PAS_StartAddress          , 0x00000000, hexread,		"check PAS A registers: PAS_StartAddress");
	VERIFYREG(CSCHDVI_PAS_EndAddress            , 0x00000000, hexread,		"check PAS A registers: PAS_EndAddress");
	VERIFYREG(CSCHDVI_PAS_TriggerClockSelect    , 0x00000009, hexread,		"check PAS A registers: PAS_TriggerClockSelect");
	VERIFYREG(CSCHDVI_PAS_DAC                   , 0x000000DA, hexread,		"check PAS A registers: PAS_DAC");
	VERIFYREG(CSCHDVI_PAS_Range                 , 0x00000001, hexread,		"check PAS A registers: PAS_Range");
	VERIFYREG(CSCHDVI_PAS_LoopMode              , 0x00000000, hexread,		"check PAS A registers: PAS_LoopMode");
	VERIFYREG(CSCHDVI_PAS_IdleStatusControl     , 0x00000000, hexread,		"check PAS A registers: PAS_IdleStatusControl");
	VERIFYREG(CSCHDVI_PAS_ManualDDS             , 0x00000000, hexread,		"check PAS A registers: PAS_ManualDDS");
	VERIFYREG(CSCHDVI_PAS_DDSControl            , 0x00000000, hexread,		"check PAS A registers: PAS_DDSControl");
	VERIFYREG(CSCHDVI_PAS_ResetAddressCounter   , 0x00000000, hexread,		"check PAS A registers: PAS_ResetAddressCounter");
	VERIFYREG(CSCHDVI_PAS_ReTriggerMode         , 0x00000000, hexread,		"check PAS A registers: PAS_ReTriggerMode");
	VERIFYREG(CSCHDVI_PAS_DDSRegisterBase       , 0x00000000, hexread,		"check PAS A registers: PAS_DDSRegisterBase");

	VERIFYREG(CSCHDVI_PAS_SampleClockDevider    , 0x000001F4, hexread,		"check PAS A registers: PAS_SampleClockDevider");
	VERIFYREG(CSCHDVI_PAS_TriggerMux            , 0x00000009, hexread,		"check PAS A registers: PAS_TriggerMux");

	//PAS B
	VERIFYREG(CSCHDVI_PAS_StartAddress          | CSCHDVI_PAS_CHANNEL_B_OFFSET , 0x00000000, hexread,		"check PAS B registers: PAS_StartAddress");
	VERIFYREG(CSCHDVI_PAS_EndAddress            | CSCHDVI_PAS_CHANNEL_B_OFFSET , 0x00000000, hexread,		"check PAS A registers: PAS_EndAddress");
	VERIFYREG(CSCHDVI_PAS_TriggerClockSelect    | CSCHDVI_PAS_CHANNEL_B_OFFSET , 0x00000009, hexread,		"check PAS A registers: PAS_TriggerClockSelect");
	VERIFYREG(CSCHDVI_PAS_DAC                   | CSCHDVI_PAS_CHANNEL_B_OFFSET , 0x000000DA, hexread,		"check PAS A registers: PAS_DAC");
	VERIFYREG(CSCHDVI_PAS_Range                 | CSCHDVI_PAS_CHANNEL_B_OFFSET , 0x00000001, hexread,		"check PAS A registers: PAS_Range");
	VERIFYREG(CSCHDVI_PAS_LoopMode              | CSCHDVI_PAS_CHANNEL_B_OFFSET , 0x00000000, hexread,		"check PAS A registers: PAS_LoopMode");
	VERIFYREG(CSCHDVI_PAS_IdleStatusControl     | CSCHDVI_PAS_CHANNEL_B_OFFSET , 0x00000000, hexread,		"check PAS A registers: PAS_IdleStatusControl");
	VERIFYREG(CSCHDVI_PAS_ManualDDS             | CSCHDVI_PAS_CHANNEL_B_OFFSET , 0x00000000, hexread,		"check PAS A registers: PAS_ManualDDS");
	VERIFYREG(CSCHDVI_PAS_DDSControl            | CSCHDVI_PAS_CHANNEL_B_OFFSET , 0x00000000, hexread,		"check PAS A registers: PAS_DDSControl");
	VERIFYREG(CSCHDVI_PAS_ResetAddressCounter   | CSCHDVI_PAS_CHANNEL_B_OFFSET , 0x00000000, hexread,		"check PAS A registers: PAS_ResetAddressCounter");
	VERIFYREG(CSCHDVI_PAS_ReTriggerMode         | CSCHDVI_PAS_CHANNEL_B_OFFSET , 0x00000000, hexread,		"check PAS A registers: PAS_ReTriggerMode");
	VERIFYREG(CSCHDVI_PAS_DDSRegisterBase       | CSCHDVI_PAS_CHANNEL_B_OFFSET , 0x00000000, hexread,		"check PAS A registers: PAS_DDSRegisterBase");

	VERIFYREG(CSCHDVI_PAS_SampleClockDevider    | CSCHDVI_PAS_CHANNEL_B_OFFSET , 0x000001F4, hexread,		"check PAS A registers: PAS_SampleClockDevider");
	VERIFYREG(CSCHDVI_PAS_TriggerMux            | CSCHDVI_PAS_CHANNEL_B_OFFSET , 0x0000000A, hexread,		"check PAS A registers: PAS_TriggerMux");

	if(!pass)
	{
		setFail();
	}

	return pass;
}
