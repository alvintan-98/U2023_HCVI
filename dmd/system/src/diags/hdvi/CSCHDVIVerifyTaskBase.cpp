//Linux Style EOL
/*******************************************************************************************
 **	 _    _ _______      _______  __      __       _  __ _           _   _
 **	| |  | |  __ \ \    / /_   _| \ \    / /      (_)/ _(_)         | | (_)
 **	| |__| | |  | \ \  / /  | |    \ \  / /__ _ __ _| |_ _  ___ __ _| |_ _  ___  _ __
 **	|  __  | |  | |\ \/ /   | |     \ \/ / _ \ '__| |  _| |/ __/ _` | __| |/ _ \| '_ \
 **	| |  | | |__| | \  /   _| |_     \  /  __/ |  | | | | | (_| (_| | |_| | (_) | | | |
 **	|_|  |_|_____/   \/   |_____|     \/ \___|_|  |_|_| |_|\___\__,_|\__|_|\___/|_| |_|
 **
 **	FILE:		CSHDVIVerifyTaskBase.cpp
 **	DESCRIPTION:	Implementation of HDVI Verification TaskBase.
 **	COPYRIGHTS:	(c)2012 www.salland.com
 **
 *******************************************************************************************/
/*
 * Aug  2th 2012, ADo: Creation
*/

#ifdef WIN32
#include <windows.h>
#define  strcasecmp  stricmp
#else
#include <unistd.h>
#endif

#include <string>
#include "CSCHDVIVerifyTaskBase.h"
#include <cmath>

// Using Phoenix pmu resources
#include "PhxUtils.h"
#include "DcvPmu.h"
#include "testerbus/manager/TesterBusIf.h"

using namespace LTXC;

namespace {
#if 0
  static bool isDbgRsrc(!!getenv("HDVI_DBG_RSRC"));
#endif
}

// initialize static variables
double CSCHDVIVerifyTaskBase::Resistor_values[MAX_RESISTORS][MAX_SLOTS] = {{0.0}};
bool CSCHDVIVerifyTaskBase::resistorMeasured[MAX_SLOTS] = {false};

//Constructor
CSCHDVIVerifyTaskBase::CSCHDVIVerifyTaskBase()
{
	Resistor_Connection[0]=CALLOAD_62k_Ohm;
	Resistor_Connection[1]=CALLOAD_7k5_Ohm;
	Resistor_Connection[2]=CALLOAD_1k_Ohm;
	Resistor_Connection[3]=CALLOAD_120_Ohm;
	Resistor_Connection[4]=CALLOAD_6E8_Ohm;
	Resistor_Connection[5]=CALLOAD_4_Ohm;
	Resistor_Connection[6]=(CALLOAD_7k5_Ohm | CALLOAD_1k_Ohm);
	Resistor_Connection[7]=(CALLOAD_1k_Ohm | CALLOAD_120_Ohm);
	Resistor_Connection[8]=(CALLOAD_6E8_Ohm | CALLOAD_4_Ohm);
	dblExpectedResistorValue[0] = 62e3;
	dblExpectedResistorValue[1] = 7.5e3;
	dblExpectedResistorValue[2] = 1.0e3;
	dblExpectedResistorValue[3] = 120.0;
	dblExpectedResistorValue[4] = 6.8;
	dblExpectedResistorValue[5] = 3.9;
	dblExpectedResistorValue[6] = 880;
	dblExpectedResistorValue[7] = 107;
	dblExpectedResistorValue[8] = 2.5;
	dblExpectedSwitchResistance = 0.2;
}

using namespace std;
using namespace CSC::DMD;
using namespace CSCHDVI;
using namespace CSCHDVI::REGDEF;

//NOTE: The last three 'resistor' value are the result of two resistors in parallel
//7.5K & 1K = 882.35
//1K & 120  = 107.14
//6.8 & 4.0 = 2.518
//static double dblExpectedResistorValue[9] = {62e3, 7.5e3, 1.0e3, 120.0, 6.8, 3.9, 880, 107, 2.5 };
//static double dblExpectedSwitchResistance = 0.2;

bool CSCHDVIVerifyTaskBase::MeasureResistors(void)
{
	// declarations
	double dblActualResistance;
	int iResistorCounter=0;
	bool bPassFail = keTR_PASSED;
	char szLogBuffer[MaxLen];
	double dblExpectedTotalResistance;
	double dblMaxError = 0.1;   // max error
	double dblAccuracy;
	//signed int lTestNumber;
	int ret;
	
	bool isPHX = false;
	std::string const &testerType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
	
	if (testerType == "PHX")
	{
		isPHX = true;
	}

	//m_meter.confVoltRng(A3458A_tenVolt, 1);    // configure as voltage -> line now only available for reference purpose.

	if(!m_meter)
	{
		m_meter = getDMM();
	}

	if(!m_meter)
	{
		return keTR_FAILED;
	}
	else
	{
		m_meter->confResRng(A3458A_defaultOhm, 1);    // configure for resistance measurement.
	}

	// configure hdvi
	setChannel(firstChannel());	// select 1st available channel

	// reset channel
	inst()->reset(sig(),RESET_SETTINGS);
	inst()->reset(sig(),RESET_CONNECTIONS);
	PhxUtils::DmdBus_waitMilliSecDly(slot(), 50);
	// connect calbus to hdvi -> all signals are needed!
	inst()->connectCal(sig(),CALRELAY_ALL);

	// start calibration loop
	setResistorValuesValid(slot(), false);
	for(iResistorCounter = 0; iResistorCounter <= 8; iResistorCounter++)
	{
		if(isPHX)
		{
			switch(iResistorCounter)
			{
			case 4: 
				// FALL THROUGH
			case 5: 
				// FALL THROUGH
			case 8: 
				// these values will be measured using the gpmu
				continue;
			//default:
				// just measure
			}
		}
		
		inst()->connectCalLoad(sig(),(calLoadOptions)Resistor_Connection[iResistorCounter]);

		PhxUtils::DmdBus_waitMilliSecDly(slot(), 10);
		if(m_meter)
		{
			m_meter->readMeter(dblActualResistance);  // read meter
		}

		//lTestNumber = 999000000 + iResistorCounter;

		dblExpectedTotalResistance = dblExpectedResistorValue[iResistorCounter] + dblExpectedSwitchResistance;

		dblAccuracy = dblMaxError * (dblExpectedTotalResistance);

		double limLo = dblExpectedResistorValue[iResistorCounter]
							- (dblExpectedResistorValue[iResistorCounter] * dblMaxError)
							- dblExpectedSwitchResistance;    // Low limit
		if(limLo < 0)
		{
			limLo = 0;
		}
		double limHi = dblExpectedResistorValue[iResistorCounter]
							+ (dblExpectedResistorValue[iResistorCounter] * dblMaxError)
							+ dblExpectedSwitchResistance;    // High limit

		sprintf(szLogBuffer,"Calbus Resistor %d",iResistorCounter);
		ret = ReportMsrmntResultOSI(
							getTestID( (90 + iResistorCounter) * TN_SUBTESTNR_OFFSET + 1),
							getCurrentTaskName(),
							U_Ohms,//dblExpectedResistorValue[iResistorCounter],
							-dblAccuracy,
							dblExpectedResistorValue[iResistorCounter]-dblActualResistance,
							dblAccuracy,
							szLogBuffer);

		if(ret == keTR_FAILED)
		{
			setFail();
			bPassFail = keTR_FAILED;
		}

		sprintf(szLogBuffer,"Calbus Load Resistor %d",iResistorCounter);
		ret = ReportMsrmntResultOSI(
							getTestID( (90 + iResistorCounter) * TN_SUBTESTNR_OFFSET),
							getCurrentTaskName(),
							U_Ohms,//dblExpectedResistorValue[iResistorCounter],
							limLo,
							dblActualResistance,
							limHi,
							szLogBuffer);

		if (m_iAction == keCMD_REPEAT_MEASUREMENT)
		{
			 m_dlog->DLogTestMessage(1, "Repeating the measurement");
			 --iResistorCounter;
			 continue;
		}

		bool reset_pushed = DiagSupportLib::DiagUserReset();
		if (reset_pushed)
		{
			setAbort();
			string str = static_cast<string>(DiagSupportLib::GetExternalName());
			str += " Interrupted by User";
			m_dlog->DLogTestMessage(1,  str.c_str());

			return keTR_FAILED;  //return UDS::RESET;
		}

		inst()->disconnectCalLoad(sig(),(calLoadOptions)Resistor_Connection[iResistorCounter]);
		PhxUtils::DmdBus_waitMicroSecDly(slot(), 1000);

		setResistorValue(slot(), iResistorCounter, dblActualResistance);
	}

	// disconnect calbus and reset board
	inst()->disconnectCal(sig(),CALRELAY_ALL);

	setResistorValuesValid(slot(), true); // measured resistors are valid

	if (isPHX)
	{
		int					gpmu_slot;
		double				iReading;
		double				vReading;
		CSCDMMInterface*	dvm;
		
		int					r_index;
		double				limLo;
		double				limHi;

	 	// disconnect and reset board
		LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
		int module;
		translator.systemSlot2physicalCageSlot(slot(), module);
		gpmu_slot = translator.physicalCageSlot2systemSlot(module, 30);
		dvm		 	= getDMM();

		g_pmu->init(gpmu_slot);

	 	// Start with current source reading. Use DMM to get accurate current source output
		// Close relays K2, K4, K27
		PhxUtils::controlDvmMIRelay(gpmu_slot, true);
		PhxUtils::controlK1Relay(gpmu_slot, true);

		dvm->confIRng( hundredMiliAmp, 1);	// sample size is hardcoded to 1

		// Force 20 mA (DPS16 cal switch on-resistance prevents use of 100 mA)
		g_pmu->force(gpmu_slot, 1, 6.0, 16.0, 0.02, 0.1,  DcvPmu::ForceCurrent);
		// Close K17
		g_pmu->close_relay_cal_bus(gpmu_slot, 1);
		// Open K47, K5 that are closed under close_relay_cal_bus()
		PhxUtils::controlK47K5Rlay(gpmu_slot, false);
	 	PhxUtils::DmdBus_waitSecDly(slot(), 0.001 ); // 1 milli seconds

		// Activate DAC value for the force
		g_pmu->gate_on(gpmu_slot, 1);
	 	PhxUtils::DmdBus_waitSecDly(slot(), 0.001 ); // 1 milli seconds

		dvm->readMeter(iReading);

		g_pmu->gate_off(gpmu_slot, 1);
	 	PhxUtils::DmdBus_waitSecDly(slot(), 0.001 ); // 1 milli seconds

		// Open K17
		g_pmu->open_relay_cal_bus(gpmu_slot, 1);
		// Open relays K2, K4, K27
		PhxUtils::controlDvmMIRelay(gpmu_slot, false);
	 	PhxUtils::DmdBus_waitSecDly(slot(), 0.001 ); // 1 milli seconds

		// Open all the DVM related relays that are closed in the previous statement
	 	PhxUtils::controlDVMRelays(gpmu_slot, false);
		// Close relays K27, K41 and K44
		PhxUtils::controlDvmMVRelay(gpmu_slot, true);

	 	// configure hdvi
	 	setChannel(firstChannel());	// select 1st available channel

	 	// reset channel
	 	inst()->reset(sig(),RESET_SETTINGS);
	 	inst()->reset(sig(),RESET_CONNECTIONS);
	 	PhxUtils::DmdBus_waitMilliSecDly(slot(), 50);

	 	inst()->connectCal(sig(),(calRelayOptions)CALRELAY_ALL);

		// Open all the DVM related relays that are closed in the previous statement
	 	PhxUtils::controlDVMRelays(gpmu_slot, false);
		// Close relays K27, K41 and K44
		PhxUtils::controlDvmMVRelay(gpmu_slot, true);

	 	for ( int r = 0; r <= 2; r++)
		{
			switch(r)
			{
			case 0:
				r_index = 4;
				break;
			case 1:
				r_index = 5;
				break;
			case 2:
				r_index = 8;
			 	break;
			}
			
			// connect right resistor to instrument.
			inst()->connectCalLoad(sig(),(calLoadOptions)Resistor_Connection[r_index]);
			dblExpectedTotalResistance = dblExpectedResistorValue[r_index] + dblExpectedSwitchResistance;
			limLo = dblExpectedResistorValue[r_index]
						- (dblExpectedResistorValue[r_index] * dblMaxError)
						- dblExpectedSwitchResistance;    // Low limit
			limHi = dblExpectedResistorValue[r_index]
						+ (dblExpectedResistorValue[r_index] * dblMaxError)
						+ dblExpectedSwitchResistance;    // High limit
			
			if(limLo < 0)
			{
				limLo = 0;
			}

			g_pmu->force(gpmu_slot, 1, 6.0, 16.0, 0.02, 0.1,  DcvPmu::ForceCurrent);
			// Close K17
			g_pmu->close_relay_cal_bus(gpmu_slot, 1);
		 	// Open K47, K5
			PhxUtils::controlK47K5Rlay(gpmu_slot, false);
	 		PhxUtils::DmdBus_waitSecDly(slot(), 0.001 ); // 1 milli seconds

			g_pmu->gate_on(gpmu_slot, 1);
	 		PhxUtils::DmdBus_waitSecDly(slot(), 0.001 ); // 1 milli seconds

			dvm->confVoltRng(tenVolt, 1);
			//NCO: removed for compatibility with A3458A
			//dvm->setInputImpedance(10.0e+9);
	 		PhxUtils::DmdBus_waitSecDly(slot(), 0.001 ); // 1 milli seconds

			dvm->readMeter(vReading);

			g_pmu->gate_off(gpmu_slot, 1);
	 		PhxUtils::DmdBus_waitSecDly(slot(), 0.001 ); // 1 milli seconds

			g_pmu->open_relay_cal_bus(gpmu_slot, 1);
		  	dblActualResistance = vReading / iReading;

			inst()->disconnectCalLoad(sig(),(calLoadOptions)(~CALLOAD_NONE));

			setResistorValue(slot(), r_index, dblActualResistance);
			
			dblAccuracy = dblMaxError * (dblExpectedResistorValue[r_index]);
			sprintf(szLogBuffer,"Calbus Resistor %d",r_index);
			ret = ReportMsrmntResultOSI(
							getTestID( (90 + r_index) * TN_SUBTESTNR_OFFSET + 1),
							getCurrentTaskName(),
							U_Ohms,//dblExpectedResistorValue[r_index],
							-dblAccuracy,
							dblExpectedResistorValue[r_index]-dblActualResistance,
							dblAccuracy,
							szLogBuffer);
							
			if(ret == keTR_FAILED)
			{
				setFail();
				bPassFail = keTR_FAILED;
			}
				
			sprintf(szLogBuffer,"Calbus Load Resistor %d", r_index);
			ret = ReportMsrmntResultOSI(
							getTestID( (90 + r_index) * TN_SUBTESTNR_OFFSET),
							getCurrentTaskName(),
							U_Ohms,//dblExpectedResistorValue[r_index],
							limLo,
							dblActualResistance,
							limHi,
							szLogBuffer);
		}

		g_pmu->init(gpmu_slot);

		dvm = NULL;
	}	// end if (testerType == "PHX")

	// disconnect and set meter in MV mode.
	if(m_meter)
	{
		m_meter->confVoltRng(A3458A_tenVolt, 1);    // configure back as voltage meter-> safest value
	}

	inst()->reset(sig(),RESET_SETTINGS);
	inst()->reset(sig(),RESET_CONNECTIONS);

	return bPassFail;
}

/**
  *	Measures resistor values of the board.
  *
  *	\param	void
  *
  *	\return	bool pass/fail flag
  */
bool CSCHDVIVerifyTaskBase::ReadResistorValues(void)
{
	bool bPassFail = keTR_PASSED;
	int iResistorCounter;

	for(int iBoard=0;iBoard<boardCount();iBoard++)
	{
		setBoardActive(iBoard);
		setResistorValuesValid(slot(), false);
		for(iResistorCounter = 0; iResistorCounter < MAX_RESISTORS; iResistorCounter++)
		{
			setResistorValue(slot(), iResistorCounter, 0.0);
		}

		setBoardActive(iBoard);

		for(iResistorCounter = 0; iResistorCounter < MAX_RESISTORS; iResistorCounter++)
		{
			switch(iResistorCounter)
			{
				case 0: // HDVI_CF_RES_62K
					setResistorValue(slot(), iResistorCounter, readResitorValueFormFlash(CALLOAD_62k_Ohm));
					if (Core::TesterBusIf().isSimMode())
						setResistorValue(slot(), iResistorCounter, 62007.4);
					break;
				case 1: // HDVI_CF_RES_8K
					setResistorValue(slot(), iResistorCounter, readResitorValueFormFlash(CALLOAD_7k5_Ohm));
					if (Core::TesterBusIf().isSimMode())
						setResistorValue(slot(), iResistorCounter, 7505.38);
					break;
				case 2: // HDVI_CF_RES_1K
					setResistorValue(slot(), iResistorCounter, readResitorValueFormFlash(CALLOAD_1k_Ohm));
					if (Core::TesterBusIf().isSimMode())
						setResistorValue(slot(), iResistorCounter, 1000.23);
					break;
				case 3: // HDVI_CF_RES_120E
					setResistorValue(slot(), iResistorCounter, readResitorValueFormFlash(CALLOAD_120_Ohm));
					if (Core::TesterBusIf().isSimMode())
						setResistorValue(slot(), iResistorCounter, 120.034);
					break;
				case 4: // HDVI_CF_RES_6E8
					setResistorValue(slot(), iResistorCounter, readResitorValueFormFlash(CALLOAD_6E8_Ohm));
					if (Core::TesterBusIf().isSimMode())
						setResistorValue(slot(), iResistorCounter, 6.94365);
					break;
				case 5: // HDVI_CF_RES_3E9
					setResistorValue(slot(), iResistorCounter, readResitorValueFormFlash(CALLOAD_4_Ohm));
					if (Core::TesterBusIf().isSimMode())
						setResistorValue(slot(), iResistorCounter, 4.01105);
					break;
	/*
				case 6: // HDVI_CF_RES_3E9
					setResistorValue(slot(), iResistorCounter, readResitorValueFormFlash(CALLOAD_10_Ohm_B));
					break;
				case 7: // HDVI_CF_RES_3E9
					setResistorValue(slot(), iResistorCounter, readResitorValueFormFlash(CALLOAD_10_Ohm_C));
					break;
				case 8: // HDVI_CF_RES_3E9
					setResistorValue(slot(), iResistorCounter, readResitorValueFormFlash(CALLOAD_10_Ohm_D));
					break;
	*/
				case 9: // HDVI_CF_RES_SHORT
					setResistorValue(slot(), iResistorCounter, 0.1);
					break;
				default:
					break;
			}
		}
		setResistorValuesValid(slot(), true); // measured resistors are valid
	}
	return bPassFail;
}

void CSCHDVIVerifyTaskBase::setResistorValue(int slot, unsigned int resistor, double value)
{
	if (resistor < MAX_RESISTORS)
	{
#if 0
		if (isDbgRsrc)
			std::cout << "setResistorValue: slot = " << slot << ", resistorIdx = " << resistor << ", resistorVal = " << value << std::endl;
#endif
		Resistor_values[resistor][slot] = value;
	}
}

double CSCHDVIVerifyTaskBase::getResistorValue(int slot, unsigned int resistor)
{
	if (resistor < MAX_RESISTORS && getResistorValuesValid(slot))
	{
#if 0
		if (isDbgRsrc)
			std::cout << "getResistorValue: slot = " << slot << ", resistorIdx = " << resistor << ", resistorVal = " << Resistor_values[resistor][slot] << std::endl;
#endif
		return Resistor_values[resistor][slot];
	}
	else
	{
		return 0.0;
	}
}

void CSCHDVIVerifyTaskBase::setResistorValuesValid(int slot, bool valid)
{
	resistorMeasured[slot] = valid;
}

bool CSCHDVIVerifyTaskBase::getResistorValuesValid(int slot)
{
	return resistorMeasured[slot];
}
