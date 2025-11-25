#ifdef WIN32
#include <windows.h>
#define  strcasecmp  stricmp
#else
#include <unistd.h>
#endif

#include <string>
#include "CSCHDVIScreenDACOffset.h"
#include <cmath>
#include "PhxUtils.h"
#include "testerbus/manager/TesterBusIf.h"

#define FORCEV_VALUE    1.0
#define FORCEV_RANGE    7.0

#define WAIT_TIME       5

#define RAMP_4000 		0x4000
#define RAMP_6000		0x6000
#define RAMP_SIZE       32
#define RAMP_STEP       1

#define LIMIT_SPREAD	0.0035
#define LIMIT_GAP		0.0040

//version stuff
#define __CSCHDVIVERSION "$Rev: 948 $"
extern DiagRegistry localRegistry[];

std::string CSCHDVIScreenDACOffset::getBuildDate()
{
	return __DATE__;
}

std::string CSCHDVIScreenDACOffset::getBuildTime()
{
	return __TIME__;
}

csc::UINT32 CSCHDVIScreenDACOffset::getVersion()
{
	std::string strrev = __CSCHDVIVERSION;
	strrev = strrev.substr(5);
	return atol(strrev.c_str());
}

using namespace std;
using namespace CSC::DMD;
using namespace CSCHDVI;
using namespace CSCHDVI::REGDEF;

void CSCHDVIScreenDACOffset::UpdateCharParams()
{
}

void CSCHDVIScreenDACOffset::registerTask()
{
}

bool CSCHDVIScreenDACOffset::test()
{
	int channel;

	const char *testName = "DAC Correction Checker";
	m_dlog->useRegistry(localRegistry);
	setCurrentTaskName(testName);
	m_dlog->DLogTestTitle(testName);

	// check if a dib is present
	if(isDIBPresent()==true)
	{
		// dib is present -> abort
		LogMessage("HDVI Screen DACOffset is only possible without DIB.", keDCLOG_ALL, keLF_AddTimeStamp | keLF_AddNewLine);
		setAbort();
		return keTR_ABORTED;
	}

	if (! LTXC::Core::TesterBusIf().isSimMode())
	{
		// init calibration meter
		m_meter = getDMM();

		if(NULL == m_meter)
		{
			LogMessage("No DMM available, aborting!", keDCLOG_ALL, keLF_AddTimeStamp | keLF_AddNewLine);
			setAbort();
			return keTR_ABORTED;
		}

		// configure agilent meter for measuring voltages.
		m_meter->confVoltRng(A3458A_defaultVolt, 1);    // configure as voltage -> line now only available for reference purpose.
		m_meter->setNPLC(A3458A_Volt,1);
	}

	FOR_EACH_SEL_CH(channel)
    {
        setChannel(channel);
		if(!test_ramp(RAMP_4000))
		{
			break;
		}
		if(!test_ramp(RAMP_6000))
		{
			break;
		}
	}

	return true;
}

bool CSCHDVIScreenDACOffset::test_ramp(const unsigned int ramp)
{
	char szBuf[MaxLen];

	int index_start, index_end;
	unsigned int rampstart = ramp - (RAMP_SIZE / 2);
	double diff;

	// backup value for the offset
    csc::UINT32               backup_offset;
	double result(0.0);
	int ret;

	vector<double> measurements;

	int testID;

	inst()->reset(sig(),RESET_SETTINGS);
	inst()->reset(sig(),RESET_CONNECTIONS);

	// connect calbus to hdvi
	inst()->connectCal(sig(),(calRelayOptions)(CALRELAY_FORCE|CALRELAY_GUARD));
	inst()->connectCalLoad(sig(),(calLoadOptions)(CALLOAD_VIHiS|CALLOAD_VIHiF));      // connect when only voltage is checked.

	inst()->setGroupMode(sig(),HDVI_VIS);
	inst()->setForceMode(sig(),VFVM);
	inst()->setAccuracyMode(sig(),HDVI_ACCURACY_LOW);

	// set right connection into jupiter
	waitForHdviReady();
	inst()->writeReg(slot(), CSCHDVI_VIS_ForceSence, 0xC003);        // con EF_FB and set dgs.
	inst()->writeReg(slot(), CSCHDVI_VIS_MonitorFeedback,0x380);     // set monitor feedback to ext sense.
	inst()->writeReg(slot(), CSCHDVI_VIS_MeasurementUnit,0x7);       // set measurement unit to ext_sense
	waitForHdviReady();
	inst()->writeReg(slot(), CSCHDVI_VIS_TestCommand, 0x1004);       // forced reset of DAC Cal entrys AND load DAC cal table.

	// gate on
	inst()->turnOn(sig());

	// set force value
	inst()->setVForce(sig(),FORCEV_RANGE,FORCEV_VALUE);

	waitForHdviReady();

	// backup original offset value
	inst()->readReg(slot(), CSCHDVI_VIS_RTDACForce0Offset, backup_offset);

	measurements.clear();

	// loop over the offset bit values
	for(unsigned int bitvalue = rampstart; bitvalue < (rampstart + RAMP_SIZE); bitvalue += RAMP_STEP)
	{
		// set offset value
		inst()->writeReg(slot(), CSCHDVI_VIS_RTDACForce0Offset,bitvalue);

		waitForHdviReady();
		// wait 5ms
		PhxUtils::DmdBus_waitMilliSecDly(slot(), WAIT_TIME);

		// measure
		if (! LTXC::Core::TesterBusIf().isSimMode())
			m_meter->readMeter(result);

		measurements.push_back(result);

		sprintf(szBuf,"Measured value at %.4X", bitvalue);
		testID = getTestID(bitvalue);
		ret = ReportMsrmntResultOSI(
						testID,
						getCurrentTaskName(),
						U_V,// vf_double,
						0,
						result,
						2,
						szBuf);
	}

	diff = 0;

	// first segment compare
	index_start = 1; // skip index 0 since we cant compare it with a value
	index_end = 15; // run to value 0x*FFE (0x3FFE, 0x5FFE)
	for(int index = index_start; index < index_end; ++index)
	{
		if(fabs(measurements[index] - measurements[index-1]) > diff)
		{
			diff = fabs(measurements[index] - measurements[index-1]);
		}
	}

	// second segment compare
	index_start = 17; // start at 0x*001 (0x4001, 0x6001)
	index_end = measurements.size(); // run to the end
	for(int index = index_start; index < index_end; ++index)
	{
		if(fabs(measurements[index] - measurements[index-1]) > diff)
		{
			diff = fabs(measurements[index] - measurements[index-1]);
		}
	}

	sprintf(szBuf,"Max segment spread");
	testID = getTestID(ramp + (TN_SUBTESTNR_OFFSET * 1));
	ret = ReportMsrmntResultOSI(
					testID,
					getCurrentTaskName(),
					U_V,// vf_double,
					TR_NO_FLOAT,
					diff,
					LIMIT_SPREAD,
					szBuf);

	diff = 0;
	diff = fmax(diff, fabs(measurements[19] - measurements[12])); // 0x*FFC - 0x*003
	diff = fmax(diff, fabs(measurements[18] - measurements[13])); // 0x*FFD - 0x*002
	diff = fmax(diff, fabs(measurements[17] - measurements[14])); // 0x*FFE - 0x*001
	diff = fmax(diff, fabs(measurements[16] - measurements[15])); // 0x*FFF - 0x*000

	sprintf(szBuf,"Max gap size");
	testID = getTestID(ramp + (TN_SUBTESTNR_OFFSET * 2));
	ret = ReportMsrmntResultOSI(
					testID,
					getCurrentTaskName(),
					U_V,// vf_double,
					TR_NO_FLOAT,
					diff,
					LIMIT_GAP,
					szBuf);

	if (m_iAction == keCMD_REPEAT_MEASUREMENT)
	{
		Trace("Unable to repeating the measurement", keDCTRACE_TERSE);
	}

	if (ret == keCMD_STOP)
	{
		Trace("Aborting", keDCTRACE_TERSE);
		setAbort();
		return false;
	}

	// set ForceV back to 0V
	inst()->setVForce(sig(),FORCEV_RANGE,0.0);

	// gate off
	inst()->turnOff(sig());

	// disconnect output from calbus
	waitForHdviReady();
	// set right connection into jupiter
	inst()->writeReg(slot(), CSCHDVI_VIS_ForceSence, 0x8002); // disconnect EF_FB and dgs.
	inst()->writeReg(slot(), CSCHDVI_VIS_MonitorFeedback, 0x200);   // reset monitor feedback to ext sense.

	// restore original offset value
	inst()->writeReg(slot(), CSCHDVI_VIS_RTDACForce0Offset,backup_offset);

	// disconnect calbus
	inst()->disconnectCal(sig(),(calRelayOptions)CALRELAY_ALL);
	inst()->disconnectCalLoad(sig(),(calLoadOptions)(CALLOAD_VIHiS|CALLOAD_VIHiF));      // connect when only voltage is checked.

	// reset this channel
	inst()->reset(sig(),RESET_SETTINGS);
	inst()->reset(sig(),RESET_CONNECTIONS);

	return true;
}
