//////////////////////////////////////////////////////////////////////////////
//
// File: SROutDiagnostics.cpp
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

#ifdef WIN32
#include <windows.h>
#define  strcasecmp  stricmp
#else
#include <unistd.h>
#endif

#include <string>
#include "CSCHDVISROutCheck.h"
#include <cmath>
#include "CSCHDVICalDataset.h"
#include "testerbus/manager/TesterBusIf.h"
#include "PhxUtils.h"

#define	WRITE(x,y)	inst()->writeReg(slot(),x,y)
#define	READ(x,y)	inst()->readReg(slot(),x,y)

//version stuff
#define __CSCHDVIVERSION "$Rev: 854 $"

extern DiagRegistry localRegistry[];

std::string CSCHDVISROutCheck::getBuildDate()
{
	return __DATE__;
}

std::string CSCHDVISROutCheck::getBuildTime()
{
	return __TIME__;
}

csc::UINT32 CSCHDVISROutCheck::getVersion()
{
	std::string strrev = __CSCHDVIVERSION;
	strrev = strrev.substr(5);
	return atol(strrev.c_str());
}

using namespace std;
using namespace CSC::DMD;
using namespace CSCHDVI;
using namespace CSCHDVI::REGDEF;

void CSCHDVISROutCheck::UpdateCharParams()
{
}

void CSCHDVISROutCheck::registerTask()
{
}

bool CSCHDVISROutCheck::test()
{
	bool Passed;
	char szbuffer[100];
	char szbuffer1[100];
	char szbuffer2[100];
	vector<double> measured_values;
	double Limit,result,Delta_Value;
	double FvRange,dblForceValue;
	int DPS_No/*,ret*/;
	int Meas_point,Read_point,Slew_Rate_Mode;
	double Min_Value,Max_Value,Step;

	const char *testName = "SR Out Checker";
	m_dlog->useRegistry(localRegistry);
	setCurrentTaskName(testName);
	m_dlog->DLogTestTitle(testName);

	Limit = 0.001;		//Limit is 5mV
	FvRange = 3.6;
	Passed = true;

	int testID;

	//Select All DPS's
	selectAllChannels();
	inst()->select(sig());
	inst()->reset(sig(), RESET_ALL);

	PhxUtils::DmdBus_waitMilliSecDly(slot(), 10);

	// set channel to vis mode
	inst()->setGroupMode(sig(),HDVI_VIS);
	// set to VFVM mode,
	inst()->setForceMode(sig(),VFVM);

	inst()->setAccuracyMode(sig(),HDVI_ACCURACY_LOW); // set accuracy to low

	// set Measure Current range.
	inst()->setVLimitHi(sig(),FvRange,FvRange);
	inst()->setVLimitLo(sig(),-FvRange,FvRange);

	// set right connection into jupiter
	waitForHdviReady();

	// gate on
	inst()->turnOn(sig());
	inst()->setVForce(sig(), FvRange, -FvRange);
	inst()->setSampleAverageCount(sig(), 1024);

	WRITE(REG_FEEDBACK_CONTROL,0x7); 		//Connect Diagnostics to Monitor Output
	WRITE(REG_FORCE_SENSE_CONN,0xC000);     //Connect DGS to GND

	for (Slew_Rate_Mode=0; Slew_Rate_Mode<3; Slew_Rate_Mode++)
	{
		selectAllChannels();
		inst()->select(sig());
		waitForHdviReady();

		inst()->writeReg(slot(),CSCHDVI_VIS_MeasBufPointer, 0x0);                   // set Start Pointer to 0

		switch(Slew_Rate_Mode)
		{
			case 0:
				WRITE(REG_SLEW_RATE,0x430);
				sprintf(szbuffer, "Linearity SR-Adj Circuit (SLOW)(SR-Adj=0x0, Con_Cext=1)");
				sprintf(szbuffer1, "Delta RT-DAC SR-Adj Circuit (SLOW)(SR-Adj=0x0, Con_Cext=1)");
				sprintf(szbuffer2, "Die Temperature RT-DAC SR-Adj Circuit (SLOW)(SR-Adj=0x0, Con_Cext=1)");
				break;
			case 1:
				WRITE(REG_SLEW_RATE,0x7F0);
				sprintf(szbuffer, "Linearity SR-Adj Circuit (NORMAL)(SR-Adj=0xF, Con_Cext=1)");
				sprintf(szbuffer1, "Delta RT-DAC SR-Adj Circuit (NORMAL)(SR-Adj=0xF, Con_Cext=1)");
				sprintf(szbuffer2, "Die Temperature RT-DAC SR-Adj Circuit (NORMAL)(SR-Adj=0xF, Con_Cext=1)");
				break;
			default:
				WRITE(REG_SLEW_RATE,0x7E0);
				sprintf(szbuffer, "Linearity SR-Adj Circuit (FAST)(SR-Adj=0xF, Con_Cext=0)");
				sprintf(szbuffer1, "Delta RT-DAC SR-Adj Circuit (FAST)(SR-Adj=0xF, Con_Cext=0)");
				sprintf(szbuffer2, "Die Temperature RT-DAC SR-Adj Circuit (FAST)(SR-Adj=0xF, Con_Cext=0)");
				break;
		}

		Meas_point = 0;
		Step = FvRange/36;
		for (dblForceValue = -FvRange;  dblForceValue <= FvRange; dblForceValue = dblForceValue + Step)
		{
			// force meter to the right level
			inst()->setVForce(sig(),FvRange,dblForceValue);
			waitForHdviReady();
			switch(Slew_Rate_Mode){
				case 0:
					PhxUtils::DmdBus_waitMilliSecDly(slot(), 100);
					break;
				case 1:
					PhxUtils::DmdBus_waitMilliSecDly(slot(), 10);
					break;
				default:
					PhxUtils::DmdBus_waitMilliSecDly(slot(), 1);
					break;
			}

			WRITE(REG_MEAS_UNIT,0x2100);		//Connect SR-Out to Diagnostics Output
			PhxUtils::DmdBus_waitMilliSecDly(slot(), 1);

			// measure the SR-Out value with ADC
			inst()->measure(sig(), result);

			WRITE(REG_MEAS_UNIT,0x2300);		//Connect RT_DAC to Diagnostics Output
			waitForHdviReady();
			PhxUtils::DmdBus_waitMilliSecDly(slot(), 1);

			// measure the RT-DAC Value with the ADC
			inst()->measure(sig(), result);
			waitForHdviReady();

			WRITE(REG_MEAS_UNIT,0x2600);		//Connect Va-Tj to Diagnostics Output
			waitForHdviReady();
			PhxUtils::DmdBus_waitMilliSecDly(slot(), 1);

			// measure the Va-Tj Value with the ADC
			inst()->measure(sig(), result);
			waitForHdviReady();

			WRITE(REG_MEAS_UNIT,0x2700);		//Connect Vb-Tj to Diagnostics Output
			waitForHdviReady();
			PhxUtils::DmdBus_waitMilliSecDly(slot(), 1);

			// measure the Vb-Tj Value with the ADC
			inst()->measure(sig(), result);
			waitForHdviReady();

			Meas_point++;
		}

		Min_Value = 0.0;
		Max_Value = 0.0;

		for (DPS_No=0; DPS_No<72; DPS_No++)
		{
			setChannel(DPS_No);
			inst()->select(sig());

			measured_values.clear();
			inst()->acquire(sig());
			inst()->getCapturedDataBySite(sig(), 0, measured_values);

			//Determine the Minimum Value and the Maximum value
			for (Read_point = 0; Read_point < Meas_point; Read_point++)
			{
			       if ( LTXC::Core::TesterBusIf().isSimMode())
				{
					Delta_Value = 0.0;
					Min_Value = Delta_Value;
					Max_Value = Delta_Value;
				}
			       else if (Read_point == 0)
				{
					Delta_Value = measured_values[0] - measured_values[1];
					Min_Value = Delta_Value;
					Max_Value = Delta_Value;
				}
				else
				{
					Delta_Value = measured_values[Read_point*4] - measured_values[(Read_point*4)+1];
					if (Delta_Value > Max_Value) Max_Value = Delta_Value;
					if (Delta_Value < Min_Value) Min_Value = Delta_Value;
				}
				testID = getTestID((Slew_Rate_Mode * 1000000) +  Read_point + 1);
				/*ret =*/ ReportMsrmntResultOSI(
						testID,
						getCurrentTaskName(),
						U_V,
						-0.2,            	//Low Limit (Actualy not important because this is calibrated away)
						Delta_Value,
						0.2,			//High Limit (Actualy not important because this is calibrated away)
						szbuffer1);

				if ( !LTXC::Core::TesterBusIf().isSimMode())
					Delta_Value = ((measured_values[Read_point*4+2] - measured_values[(Read_point*4)+3])*1637)-221.0;

				testID = getTestID(((4+ Slew_Rate_Mode) * 1000000) + TN_SUBTESTNR_OFFSET + Read_point + 1);
				/*ret =*/ ReportMsrmntResultOSI(
						testID,
						getCurrentTaskName(),
						U_NULL,
						-0.0,            	//Low Limit
						Delta_Value,
						125.0,				//High Limit
						szbuffer2);
			}
			Delta_Value = Max_Value - Min_Value;
			testID = getTestID((Slew_Rate_Mode * 1000000) + TN_SUBTESTNR_OFFSET);
			/*ret =*/ ReportMsrmntResultOSI(
						testID,
						getCurrentTaskName(),
						U_V,
						0.0,            	//Low Limit
						Delta_Value,
						Limit,				//High Limit
						szbuffer);
			if (Delta_Value > Limit)
			{
				Passed=false;
			}
		}
	}

	setResult(Passed);

	return Passed;
}
