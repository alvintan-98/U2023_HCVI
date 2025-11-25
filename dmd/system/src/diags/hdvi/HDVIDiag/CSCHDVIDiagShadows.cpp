
#ifdef WIN32
#include <windows.h>
#define  strcasecmp  stricmp
#else
#include <unistd.h>
#endif

#include <string>
#include "CSCHDVIDiagShadows.h"
#include "PhxUtils.h"

/*
 * Jan 15th 2010, RGB: Changed for Write Enable bits (indicated by @@ )
*/

using namespace std;

#define HEXPRINT "@Address: 0x%.8X -> read: 0x%.8X"
#define HEXCHECKERROR "Error @Address: 0x%.8lX -> read: 0x%.8lX"

#define PRINTREG(reg, hexread) \
{ \
	inst()->readReg(slot(), reg, hexread); \
	sprintf(ssMessage, HEXPRINT, (csc::UINT32)reg, (csc::UINT32)hexread); \
	Trace(ssMessage, keDCTRACE_TERSE); \
}

#define VERIFYREG(reg, hexexp, hexread) \
{ \
	inst()->readReg(slot(), reg, hexread); \
	if(hexexp != hexread) \
	{\
		pass = false; \
		sprintf(ssMessage, HEXCHECKERROR, (csc::UINT32)reg, (csc::UINT32)hexexp, (csc::UINT32)hexread); \
		Trace(ssMessage, keDCTRACE_TERSE); \
	}\
	ReportMsrmntResult((hexexp == hexread) ? keTR_PASSED : keTR_FAILED);\
}

//version stuff
#define __CSCHDVIVERSION "$Rev: 854 $"
std::string HDVIDiagShadows::getBuildDate()
{
	return __DATE__;
}

std::string HDVIDiagShadows::getBuildTime()
{
	return __TIME__;
}

csc::UINT32 HDVIDiagShadows::getVersion()
{
	std::string strrev = __CSCHDVIVERSION;
	strrev = strrev.substr(5);
	return atol(strrev.c_str());
}

void HDVIDiagShadows::MeasureAndLog(double expected)
{
	double adc_meas, dmm_meas;
	double limlo, limhi;
	if(expected < 0)
	{
		limlo = expected * 1.1;
		limhi = expected * 0.9;
	}
	else
	{
		limlo = expected * 0.9;
		limhi = expected * 1.1;
	}
	getDMM()->readMeter(dmm_meas);
	ReportMsrmntResult( 0, 0, expected, limlo, dmm_meas, limhi, "Meas (Agilent)");
	inst()->measure(sig(), adc_meas);
	ReportMsrmntResult( 0, 0, expected, limlo, adc_meas, limhi, "Meas (ADC)");
	inst()->getRawADC(sig(), 0, false, 0, adc_meas);
	ReportMsrmntResult( 0, 0, expected, limlo, adc_meas, limhi, "Meas (RAW ADC)");
}

bool HDVIDiagShadows::test()
{
	csc::UINT32 hexval;
	int iCurrentChannel;
	char ssMessage[1000];
	double range;

	if(isVMAvailable(Agilent3458A))
	{
		getDMM()->confVoltRng(A3458A_tenVolt, 1);
		getDMM()->setNPLC(A3458A_Volt,0);
	}
	else
	{
		setAbort();
		return false;
	}

	FOR_EACH_SEL_CH(iCurrentChannel)
	{
		setChannel(iCurrentChannel);
		inst()->select(sig());

		inst()->reset(sig(), RESET_SETTINGS);
		inst()->reset(sig(), RESET_CONNECTIONS);

		inst()->setGroupMode(sig(), CSC::DMD::HDVI_VIS);

		sprintf(ssMessage, "Checking Channel %d", iCurrentChannel);
		Trace(ssMessage, keDCTRACE_TERSE);

		inst()->setForceMode(sig(), CSC::DMD::VFVM);

		inst()->connectCal(sig(),(calRelayOptions)(CALRELAY_FORCE|CALRELAY_GUARD));
		inst()->connectCalLoad(sig(),(calLoadOptions)(CALLOAD_VIHiS|CALLOAD_VIHiF));

		// connect Jupiter to the calbus
		inst()->writeReg(slot(), CSCHDVI_VIS_ForceSence, 0xC003);
		inst()->writeReg(slot(), CSCHDVI_VIS_MonitorFeedback,0x380);

		// set MV to ext sense
		inst()->writeReg(slot(), CSCHDVI_VIS_MeasurementUnit,0x0007);

		inst()->turnOn(sig());

		range = 1.8;
		inst()->setVForce(sig(), range, -range   );

		// check the diags output
		inst()->writeReg(slot(), CSCHDVI_VIS_MeasurementUnit,0x2200);
		inst()->writeReg(slot(), CSCHDVI_VIS_MonitorFeedback,0x0007);
		PhxUtils::DmdBus_waitMilliSecDly(slot(), 10);
		inst()->writeReg(slot(), CSCHDVI_VIS_TestCommand, 0x1000);    // @@
		inst()->writeReg(slot(), CSCHDVI_VIS_DACCorrection, 0x20);
		PhxUtils::DmdBus_waitMilliSecDly(slot(), 10);
		inst()->readReg(slot(), CSCHDVI_VIS_RTDACForce0Value, hexval);
		inst()->writeReg(slot(), CSCHDVI_VIS_RTDACForce0Value, hexval);

		MeasureAndLog(-range);

		inst()->setVForce(sig(), range, -range/2 ); MeasureAndLog(-range/2);
		inst()->setVForce(sig(), range,  0.0     ); MeasureAndLog(0);
		inst()->setVForce(sig(), range,  range/2 ); MeasureAndLog(range/2);
		inst()->setVForce(sig(), range,  range   ); MeasureAndLog(range);

		range = 3.6;
		inst()->setVForce(sig(), range, -range   ); MeasureAndLog(-range);
		inst()->setVForce(sig(), range, -range/2 ); MeasureAndLog(-range/2);
		inst()->setVForce(sig(), range,  0.0     ); MeasureAndLog(0);
		inst()->setVForce(sig(), range,  range/2 ); MeasureAndLog(range/2);
		inst()->setVForce(sig(), range,  range   ); MeasureAndLog(range);

		range = 7.0;
		inst()->setVForce(sig(), range, -range   ); MeasureAndLog(-range);
		inst()->setVForce(sig(), range, -range/2 ); MeasureAndLog(-range/2);
		inst()->setVForce(sig(), range,  0.0     ); MeasureAndLog(0);
		inst()->setVForce(sig(), range,  range/2 ); MeasureAndLog(range/2);
		inst()->setVForce(sig(), range,  range   ); MeasureAndLog(range);

		inst()->writeReg(slot(), CSCHDVI_VIS_ForceSence, 0x8002);
		inst()->writeReg(slot(), CSCHDVI_VIS_MonitorFeedback,0x200);
		inst()->writeReg(slot(), CSCHDVI_VIS_MeasurementUnit,0x0006);

		inst()->disconnectCal(sig(),(calRelayOptions)(CALRELAY_FORCE|CALRELAY_GUARD));
		inst()->disconnectCalLoad(sig(),(calLoadOptions)(CALLOAD_VIHiS|CALLOAD_VIHiF));
	}

	return true;
}

void HDVIDiagShadows::DumpRegs()
{
	csc::UINT32 hexread;
	char ssMessage[1000];

	PRINTREG(CSCHDVI_IC_FPGARevision			, hexread);
	PRINTREG(CSCHDVI_IC_FPGABuildDate			, hexread);
	PRINTREG(CSCHDVI_IC_MemoryBankSelect		, hexread);
	PRINTREG(CSCHDVI_IC_ICStatus				, hexread);
	PRINTREG(CSCHDVI_IC_ICStatus2				, hexread);
	PRINTREG(CSCHDVI_IC_CALRelays				, hexread);
	PRINTREG(CSCHDVI_IC_CALLoad					, hexread);
	PRINTREG(CSCHDVI_IC_GangRelays				, hexread);

	PRINTREG(CSCHDVI_VIS_VoltageClamps			, hexread);
	PRINTREG(CSCHDVI_VIS_MeasurementUnit		, hexread);
	PRINTREG(CSCHDVI_VIS_CMRRAdjust				, hexread);
	PRINTREG(CSCHDVI_VIS_ForceVoltage			, hexread);
	PRINTREG(CSCHDVI_VIS_MonitorFeedback		, hexread);
	PRINTREG(CSCHDVI_VIS_Mode					, hexread);
	PRINTREG(CSCHDVI_VIS_ForceSence				, hexread);
	PRINTREG(CSCHDVI_VIS_SlewRateOptions		, hexread);
	PRINTREG(CSCHDVI_VIS_DACCalUpperBits		, hexread);
	PRINTREG(CSCHDVI_VIS_DACCalMiddleBits		, hexread);
	PRINTREG(CSCHDVI_VIS_KelvinClampAlarms		, hexread);
	PRINTREG(CSCHDVI_VIS_TemperatureAlarm		, hexread);
	PRINTREG(CSCHDVI_VIS_AlarmControl			, hexread);
	PRINTREG(CSCHDVI_VIS_ExtDacGain				, hexread);
	PRINTREG(CSCHDVI_VIS_LU_ADCOffset			, hexread);
	PRINTREG(CSCHDVI_VIS_LU_ADCGain				, hexread);
	PRINTREG(CSCHDVI_VIS_RTDACRangeSel			, hexread);
	PRINTREG(CSCHDVI_VIS_ADDERStartAddr			, hexread);
	PRINTREG(CSCHDVI_VIS_ADDERIncAddr			, hexread);
	PRINTREG(CSCHDVI_VIS_RTDACControl			, hexread);
	PRINTREG(CSCHDVI_VIS_RTDACLevel				, hexread);
	PRINTREG(CSCHDVI_VIS_RTDelta				, hexread);
	PRINTREG(CSCHDVI_VIS_RTDACForce0Value		, hexread);
	PRINTREG(CSCHDVI_VIS_RTDACForce1Value		, hexread);
	PRINTREG(CSCHDVI_VIS_ICLSource				, hexread);
	PRINTREG(CSCHDVI_VIS_ICLSink				, hexread);
	PRINTREG(CSCHDVI_VIS_VCLSource				, hexread);
	PRINTREG(CSCHDVI_VIS_VCLSink				, hexread);
	PRINTREG(CSCHDVI_VIS_RTDACCALUpperBits		, hexread);
	PRINTREG(CSCHDVI_VIS_RTDACCALMiddleBits		, hexread);
	PRINTREG(CSCHDVI_VIS_VMid					, hexread);
	PRINTREG(CSCHDVI_VIS_DieID					, hexread);
	PRINTREG(CSCHDVI_VIS_RTDACForce0Offset		, hexread);
	PRINTREG(CSCHDVI_VIS_RTDACForce1Offset		, hexread);
	PRINTREG(CSCHDVI_VIS_RTDACForce0Gain		, hexread);
	PRINTREG(CSCHDVI_VIS_RTDACForce1Gain		, hexread);
	PRINTREG(CSCHDVI_VIS_ICLSourceOffset		, hexread);
	PRINTREG(CSCHDVI_VIS_ICLSourceGain			, hexread);
	PRINTREG(CSCHDVI_VIS_ICLSinkOffset			, hexread);
	PRINTREG(CSCHDVI_VIS_ICLSinkGain			, hexread);
	PRINTREG(CSCHDVI_VIS_VCLSourceOffset		, hexread);
	PRINTREG(CSCHDVI_VIS_VCLSourceGain			, hexread);
	PRINTREG(CSCHDVI_VIS_VCLSinkOffset			, hexread);
	PRINTREG(CSCHDVI_VIS_VCLSinkGain			, hexread);
	PRINTREG(CSCHDVI_VIS_LU_PASOffset			, hexread);
	PRINTREG(CSCHDVI_VIS_LU_PASGain				, hexread);
	PRINTREG(CSCHDVI_VIS_StartMeasurement		, hexread);
	PRINTREG(CSCHDVI_VIS_TestCommand			, hexread);
	PRINTREG(CSCHDVI_VIS_Measurement_Config		, hexread);
	PRINTREG(CSCHDVI_Temp_Alarm_Control			, hexread);
	PRINTREG(CSCHDVI_VIS_MeasBufControl			, hexread);
	PRINTREG(CSCHDVI_VIS_MeasuredValueLow		, hexread);
	PRINTREG(CSCHDVI_VIS_MeasuredValueHigh		, hexread);
	PRINTREG(CSCHDVI_VIS_Relays					, hexread);
	PRINTREG(CSCHDVI_VIS_MeasBufPointer			, hexread);
	PRINTREG(CSCHDVI_VIS_WaveBufPointer			, hexread);
	PRINTREG(CSCHDVI_VIS_WaveBufStart			, hexread);
	PRINTREG(CSCHDVI_VIS_WaveBufEnd				, hexread);
	PRINTREG(CSCHDVI_VIS_Events					, hexread);
	PRINTREG(CSCHDVI_IC_GROUP_VISSelect0_RO		, hexread);
	PRINTREG(CSCHDVI_IC_GROUP_VISSelect32_RO	, hexread);
	PRINTREG(CSCHDVI_IC_GROUP_VISSelect64_RO	, hexread);
	PRINTREG(CSCHDVI_VIS_EventStatus			, hexread);
	PRINTREG(CSCHDVI_VIS_AlarmStatus			, hexread);
	PRINTREG(CSCHDVI_VIS_LM_Temperature			, hexread);
	PRINTREG(CSCHDVI_VIS_DACCorrection			, hexread);
}


