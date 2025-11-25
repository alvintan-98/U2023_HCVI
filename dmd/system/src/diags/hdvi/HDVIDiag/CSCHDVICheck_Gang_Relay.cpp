//Linux Style EOL
//////////////////////////////////////////////////////////////////////////////
//
// File: CSCHDVICheck_Gang_Relay.cpp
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
#include "CSCHDVICheck_Gang_Relay.h"

#include "../TestIDRegistryHdvi.h"
#include "PhxUtils.h"

//version stuff
#define __CSCHDVIVERSION "$Rev: 903 $"
std::string Check_Gang_Relay::getBuildDate()
{
	return __DATE__;
}

std::string Check_Gang_Relay::getBuildTime()
{
	return __TIME__;
}

csc::UINT32 Check_Gang_Relay::getVersion()
{
	std::string strrev = __CSCHDVIVERSION;
	strrev = strrev.substr(5);
	return atol(strrev.c_str());
}

using namespace std;
using namespace CSC::DMD;

void Check_Gang_Relay::UpdateCharParams()
{
}

void Check_Gang_Relay::registerTask()
{
}

//*****************************************************************************************
//Testsequence
//1. Close Gang Relay
//2. Force a Current with DPS4 into one of the Reference resistors.
//3. Set MI-S on the Gang2 line
//4. Set Sel-Gang op DPS+1 on 2  (Connect Gang_2 to V-Gang)
//5. Measure the VGang using the Diagnostics Monitor output Sel-Diag=5
//6. Do this measurement with a high current and with a low current
//7. Repeat this measurement for all 9 groups of 8
//*****************************************************************************************
bool Check_Gang_Relay::test()
{
	bool result;
	double measuredCurrentLow, measuredCurrentHigh, measuredCurrentDiff;
	double currentRange=0.008; //8 mA range
	char errmsg[500];
	csc::UINT32 offset_old, gain_old;
	csc::UINT32 offset_new_high, gain_new_high;
	csc::UINT32 offset_new_low, gain_new_low;
	int /*ret,*/relaymode;

	const char *testName = "Ganging relays Diagnostics";
	m_dlog->useRegistry(localRegistry);
	setCurrentTaskName(testName);
	m_dlog->DLogTestTitle(testName);

	result = true;
	//Fill Measurement Cal-Memory with unique offset data and Gain=0
	inst()->writeReg(slot(),0x800008,0x88);

	for (int Grp_No=0; Grp_No<9; Grp_No++)
	{
		for(relaymode=0;relaymode<=1;relaymode++)
		{
			if(relaymode)
			{
				inst()->writeReg(slot(),0x800028,(0x1<<Grp_No));	//Close Gang Relay
			}
			else
			{
				inst()->writeReg(slot(),0x800028,0x0);             //Open Gang Relay
			}

			//Connect 120 Ohm load to the Ext-Force
			//Connect calbus to the DMM
			inst()->writeReg(slot(),0x800020,0x5);
			//Connect to the calbus
			inst()->writeReg(slot(),0x800024,0x803);

			//Select the Force DPS. The MI is relayed out to the Gang circuit.
			setChannel(3+(8*Grp_No));
			inst()->select(sig());
			inst()->setAccuracyMode(sig(),HDVI_ACCURACY_LOW); //Set accuracy to low

			inst()->setGroupMode(sig(), CSC::DMD::HDVI_VIS);
			inst()->setForceMode(sig(), CSC::DMD::VFIM);

			//Force 1 V
			inst()->setVForce(sig(),3.6,1.0);

			inst()->setILimitHi(sig(),0.002,currentRange);
			inst()->setILimitLo(sig(),-0.002,currentRange);

			//Set MI-S on the Gang1 line
			inst()->writeReg(slot(),0x80100C,0x900);	//Close Con-Gang<1>
			inst()->writeReg(slot(),0x801010,0x387);	//Sel-Mon <= 3; CPU-Sel-FB<=3
			inst()->writeReg(slot(),0x801018,0xC033);	//Co-EF-FB <= 1

			inst()->turnOn(sig());

			//Select the Measure DPS
			setChannel(4+(8*Grp_No));
			inst()->select(sig());

			if(relaymode)
			{
				inst()->setGroupMode(sig(), CSC::DMD::HDVI_VIS);
				//inst()->setForceMode(sig(), CSC::DMD::VFIM);
				inst()->setForceMode(sig(),IFIM);                   //Set to FI mode
				inst()->setIForce(sig(),currentRange,0.0);          //Force 0mA
			}

			inst()->writeReg(slot(),0x80100C,0x900);   //Close Con-Gang<1>

			//Connect V-Gang to Diagnostics
			inst()->writeReg(slot(),0x801004,0x2000);
			inst()->writeReg(slot(),0x80100C,0x58/*0x50*/);    //Use VGang to force

			//Read Cal Values from flash
			inst()->writeReg(slot(),0x800008,0x00);
			inst()->readReg(slot(),(0xA002D8+(4+(8*Grp_No))*0x400),offset_old);
			inst()->readReg(slot(),(0xA002DC+(4+(8*Grp_No))*0x400),gain_old);
			inst()->readReg(slot(),(0xA00260+(4+(8*Grp_No))*0x400),offset_new_high);
			inst()->readReg(slot(),(0xA00264+(4+(8*Grp_No))*0x400),gain_new_high);
			inst()->readReg(slot(),(0xA002A0+(4+(8*Grp_No))*0x400),offset_new_low);
			inst()->readReg(slot(),(0xA002A4+(4+(8*Grp_No))*0x400),gain_new_low);

			//Write the correct cal values into memory (high side)
			inst()->writeReg(slot(),0x800008,0x88);
			inst()->writeReg(slot(),(0xA002D8+(4+(8*Grp_No))*0x400),offset_new_high);
			inst()->writeReg(slot(),(0xA002DC+(4+(8*Grp_No))*0x400),gain_new_high);

			//Set GND on the Diagnostics
			inst()->writeReg(slot(),0x801010,0xC07);

			//Set Diagnostics on the Monitor
			inst()->writeReg(slot(),0x801004,0x2500);
			PhxUtils::DmdBus_waitMilliSecDly(slot(), 1);
			//Measure the current
			inst()->doIM(sig(),0,currentRange,measuredCurrentHigh);

			//Select the Force DPS and set Negative voltage (= negative current)
			setChannel(3+(8*Grp_No));
			inst()->select(sig());

			//Write the correct cal values into memory (low side)
			inst()->writeReg(slot(),(0xA002D8+(4+(8*Grp_No))*0x400),offset_new_low);
			inst()->writeReg(slot(),(0xA002DC+(4+(8*Grp_No))*0x400),gain_new_low);

			//Force -1 V
			inst()->setVForce(sig(),3.6,-1.0);

			//Go to Measure DPS
			setChannel(4+(8*Grp_No));
			inst()->select(sig());
			PhxUtils::DmdBus_waitMilliSecDly(slot(), 1);

			inst()->doIM(sig(),0,currentRange,measuredCurrentLow);
			measuredCurrentDiff = measuredCurrentHigh - measuredCurrentLow;    //The delta is approximatly 16.6mA

			//Select the Force DPS. The MI is relayed out to the Gang circuit.
			setChannel(3+(8*Grp_No));
			inst()->select(sig());

			inst()->setVForce(sig(),3.6,0.0);

			setChannel(4+(8*Grp_No));
			inst()->select(sig());
			if(relaymode)
			{
				sprintf(errmsg,"Gang relay check - Group %d (relay closed)", Grp_No);
				/*ret =*/ ReportMsrmntResultOSI(
							getTestID( (Grp_No*100)),
							getCurrentTaskName(),
							U_NULL,// 8,
							0,
							measuredCurrentDiff * 1000,
							16,
							errmsg);
							
				if((4.8 <= (measuredCurrentDiff * 1000)) && (11.2 >= (measuredCurrentDiff * 1000)))
				{
					m_dlog->DLogPassMessage(slot(), 4+(8*Grp_No), getTestID( (Grp_No*100) + 10), getCurrentTaskName(), errmsg);
				}
				else
				{
					m_dlog->DLogFailMessage(slot(), 4+(8*Grp_No), getTestID( (Grp_No*100) + 10), getCurrentTaskName(), errmsg);
				}
			}
			else
			{
				sprintf(errmsg,"Gang relay check - Group %d (relay open)", Grp_No);
				/*ret =*/ ReportMsrmntResultOSI(
							getTestID( (Grp_No*100)+1),
							getCurrentTaskName(),
							U_NULL,//0.0,
							-8.0,
							measuredCurrentDiff * 1000,
							+8.0,
							errmsg);

				if((-3.0 <= (measuredCurrentDiff * 1000)) && (3.0 >= (measuredCurrentDiff * 1000)))
				{
					m_dlog->DLogPassMessage(slot(), 4+(8*Grp_No), getTestID( (Grp_No*100)+11), getCurrentTaskName(), errmsg);
				}
				else
				{
					m_dlog->DLogFailMessage(slot(), 4+(8*Grp_No), getTestID( (Grp_No*100)+11), getCurrentTaskName(), errmsg);
				}
			}

			if (m_iAction == keCMD_REPEAT_MEASUREMENT)
			{
				m_dlog->DLogTestMessage(1, "Repeating the measurement");
				--Grp_No;
				continue;
			}
			if (m_iAction == keCMD_STOP)
			{
				m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "Aborting");
				setAbort();
				return keTR_FAILED;
			}

			//Negative current
			setChannel(3+(8*Grp_No));
			inst()->select(sig());
			inst()->turnOff(sig());
			inst()->writeReg(slot(),0x801010,0x204);
			inst()->writeReg(slot(),0x801018,0x802A);	//Co-EF-FB <= 0

			//Restore Cal Values
			inst()->writeReg(slot(),0x800008,0x88);
			inst()->writeReg(slot(),(0xA002D8+(4+(8*Grp_No))*0x400),offset_old);
			inst()->writeReg(slot(),(0xA002DC+(4+(8*Grp_No))*0x400),gain_old);

			inst()->writeReg(slot(),0x800028,(0x0));	//Open Gang Relay
		}
	}

	//All measurements have been done
	//Decide what to return Pass or Fail and...

	return result;
}

