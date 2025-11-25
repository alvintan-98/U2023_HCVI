//Linux Style EOL
#ifdef WIN32
#include <windows.h>
#define  strcasecmp  stricmp
#else
#include <unistd.h>
#endif

#include <string>
#include "CSCHDVIDiagCalResistors.h"
#include "testerbus/manager/TesterBusIf.h"
#include "PhxUtils.h"

//version stuff
#define __CSCHDVIVERSION "$Rev: 854 $"

extern DiagRegistry localRegistry[];

std::string HDVIDiagCalResistor::getBuildDate()
{
	return __DATE__;
}

std::string HDVIDiagCalResistor::getBuildTime()
{
	return __TIME__;
}

csc::UINT32 HDVIDiagCalResistor::getVersion()
{
	std::string strrev = __CSCHDVIVERSION;
	strrev = strrev.substr(5);
	return atol(strrev.c_str());
}

using namespace std;

void HDVIDiagCalResistor::UpdateCharParams()
{
	if(! DiagSupportLib::GetCharParameter("HDVI/VERIFICATION/RESISTORS/TRACE", m_resTrace))
	{
		m_resTrace = 0.05;
	}
	if(! DiagSupportLib::GetCharParameter("HDVI/VERIFICATION/RESISTORS/RELAY", m_resRelay))
	{
		m_resRelay = 0.15;
	}
	if(! DiagSupportLib::GetCharParameter("HDVI/VERIFICATION/RESISTORS/ACCURACY", m_resAccuracy))
	{
		m_resAccuracy = 0.01;
	}
}

bool HDVIDiagCalResistor::test()
{
	bool pass = true;
	bool resPass;
	double dblActualResistance(0.0);

	const double resValues[] = {
		62000.0, 7500.0, 1000.0, 120.0, 6.8, 3.9, 0.0
	};

	const long numOfResistors = sizeof(resValues) / sizeof(double);

	const char resDesignation[numOfResistors][10] = {
		{"R1CA"},
		{"R2CA"},
		{"R3CA"},
		{"R4CA"},
		{"R5CA"},
		{"R6CA"},
		{"GND"}
	};

	// Limit low : Limit high
	double resLimits[numOfResistors][2];
	UTL::PinM  dmmPin = UTL::PinML("ALL_DMM3458A")[0];

	//SPR 133768 - Move meter check before DLogTestTitle to prevent
	//'untested' result in summary.
       	if (! LTXC::Core::TesterBusIf().isSimMode())
	{
		if(!dmmPin.Valid())
		{
			//SPR 133832 - Change to DLogMessage to prevent fails
			m_dlog->DLogTestMessage(1, "Optional Agilent 3458A not Available");
			return keTR_FAILED;
		}
	}

	const char *testName = "Check calibration hardware";
	m_dlog->useRegistry(localRegistry);
	setCurrentTaskName(testName);
	m_dlog->DLogTestTitle(testName);
	// fill limit array
	UpdateCharParams();
	for(int i = 0; i < numOfResistors; ++i)
	{
		resLimits[i][0] = resValues[i] - (resValues[i] * m_resAccuracy) - m_resTrace - m_resRelay;    // Low limit
		if(resLimits[i][0] < 0)
			resLimits[i][0] = 0;
		resLimits[i][1] = resValues[i] + (resValues[i] * m_resAccuracy) + m_resTrace + m_resRelay;    // High limit
	}

	if (! LTXC::Core::TesterBusIf().isSimMode())
		getDMM()->confResRng(A3458A_defaultOhm, 1);    // configure for resistance measurement.

	// configure hdvi
	setChannel(firstChannel());	// select 1st available channel

	// reset channel
	inst()->reset(sig(),RESET_SETTINGS);
	inst()->reset(sig(),RESET_CONNECTIONS);
	PhxUtils::DmdBus_waitMilliSecDly(slot(), 50);

	// connect calbus to hdvi
    inst()->connectCal(sig(),(calRelayOptions)CALRELAY_ALL);

	for(int resIndex = 0; resIndex < numOfResistors; ++resIndex)
	{
		// connect the resistor
		if (resIndex == 6)
		{
			//Test Short
			inst()->writeReg(slot(), CSCHDVI_IC_CALLoad, CALLOAD_SHORT);
		}
		else 
		{
			inst()->writeReg(slot(), CSCHDVI_IC_CALLoad,  (0x100 << resIndex));
		}

		// wait 50ms
		PhxUtils::DmdBus_waitMilliSecDly(slot(), 50);

		// read the resistor value
		if (! LTXC::Core::TesterBusIf().isSimMode())
			getDMM()->readMeter(dblActualResistance);  // read meter

		if((dblActualResistance < resLimits[resIndex][0]) || dblActualResistance > resLimits[resIndex][1])
		{
			resPass = false;
		}
		else
		{
			resPass = true;
		}

		ReportMsrmntResultOSI(
					getTestID( resIndex + TN_SUBTESTNR_OFFSET),
					getCurrentTaskName(),
					U_NULL,//  resValues[resIndex],
					resLimits[resIndex][0],
					dblActualResistance,
					resLimits[resIndex][1],
					resDesignation[resIndex]);

		if (m_iAction == keCMD_REPEAT_MEASUREMENT)
		{
			m_dlog->DLogTestMessage(1, "Repeating the measurement");
			--resIndex;
			continue;
		}

		bool reset_pushed = DiagSupportLib::DiagUserReset();
		if (reset_pushed) 
		{
			setAbort();
			string str = static_cast<string>(DiagSupportLib::GetExternalName());
			str += " Interrupted by User";
			m_dlog->DLogTestMessage(1,  str.c_str());

			return 0;  //return UDS::RESET;
		}

		if(!resPass)
		{
			pass = false;
		}
	}

	// disconnect and reset board
	inst()->disconnectCal(sig(),(calRelayOptions)(CALRELAY_ALL));
	
	inst()->writeReg(slot(), CSCHDVI_IC_CALLoad, 0x0); // disconnect resistor to instrument.

	if (! LTXC::Core::TesterBusIf().isSimMode())
		getDMM()->confVoltRng(A3458A_tenVolt, 1);    // configure back as voltage meter-> safest value

	inst()->reset(sig(),RESET_SETTINGS);
	inst()->reset(sig(),RESET_CONNECTIONS);

	if(!pass)
	{
		setFail();
	}

	return 0;
}
