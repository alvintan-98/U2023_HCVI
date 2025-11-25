// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: July 21, 2014
// File: HMMCkPowerMonitors.cpp
// Description: HMM DCV source file
// 

#include "HMMCk.h"
#include "HMMCkTestIDRegistry.h"      // for localRegistry[]

using namespace DCV;

// This method is where parameters are initialized.
void HMMCkPowerMonitors::InitParams()               
{
    HMM_TRACE_BEGIN("InitParams")

    // Add characterization parameters here.

    HMM_TRACE_END("InitParams")
}

// This method is where Hardware setup is done.
void HMMCkPowerMonitors::TaskSetup()               
{
    HMM_TRACE_BEGIN("TaskSetup")

    RFDIAG.SetRFSystem(RF_SYSTEM_HMM);

    // Get TaskParameters, CharParameters and Opvars here

    HMM_TRACE_END("TaskSetup")
}

// This method is where the task is performed.
void HMMCkPowerMonitors::DCVTaskExecute()       
{
    HMM_TRACE_BEGIN("DCVTaskExecute")
    if( TaskSetupPass==false ) return;


    // Use generic datalogger
    pDatalogger->useRegistry(localRegistry);
    pDatalogger->DLogTestTitle( "HMMCkPowerMonitors" );
    TaskPass = true; // and with DLog return value to keep track of Pass/Fail status

    // Perform the task here

	const int HmmBrick = 3;
	PinML	hmmPins("ALL_HMM"); // All pins from adapter board. 
	FloatS  expected = 0.0;        
	FloatS  loTol;         
	FloatS  hiTol;         
	FloatS  loLimit;         
	FloatS  hiLimit;         
	StringS commentString = "";
	int     numDigits = 3;
	int     testID;
	FloatS	level;
	FloatS	srcFreq;
	FloatS	LOOffset = 1.101e6;

	struct monitors
	{
		RFHmmMonitorS 	monitorEnum;    
		StringS			nameStr;
		StringS			limitStr;
		DLOG_UNIT_ENUM	dlogUnits;
	}
	monitors [] =
	{
		{ RF_HMM_7_0V_CH1_PWR, "7_0V_CH1_PWR", "HMMCkPowerMonitors_P7V0_MON"  , DLOG_UNIT_AMP  },
		{ RF_HMM_7_0V_CH2_PWR, "7_0V_CH2_PWR", "HMMCkPowerMonitors_P7V0_MON"  , DLOG_UNIT_AMP  },
		{ RF_HMM_5_0V_PWR    , "5_0V_PWR    ", "HMMCkPowerMonitors_P5V0_MON"  , DLOG_UNIT_VOLT },
		{ RF_HMM_3_3V_CH1_PWR, "3_3V_CH1_PWR", "HMMCkPowerMonitors_P3V3_MON"  , DLOG_UNIT_VOLT },
		{ RF_HMM_3_0V_CH1_PWR, "3_0V_CH1_PWR", "HMMCkPowerMonitors_P3V0_MON"  , DLOG_UNIT_VOLT },
		{ RF_HMM_2_7V_CH2_PWR, "2_7V_CH2_PWR", "HMMCkPowerMonitors_P2V7_MON"  , DLOG_UNIT_VOLT },
		{ RF_HMM_LO_MON_CH1  , "LO_MON_CH1  ", "HMMCkPowerMonitors_LO_MON"    , DLOG_UNIT_AMP  },
		{ RF_HMM_LO_MON_CH2  , "LO_MON_CH2  ", "HMMCkPowerMonitors_LO_MON"    , DLOG_UNIT_AMP  },
	};

	//std::cout << hmmPins << std::endl;

	int numModules = hmmPins.GetNumPins() / 2;
	for (int moduleNum = 1; moduleNum <= numModules; ++moduleNum )
	{
		PinM hmmPin = hmmPins[(moduleNum - 1) * 2];

		IF_TESTER RF.DefineSetup("SetupRF", hmmPin, RF_MEASURE);
		IF_TESTER RF.SelectSetup("SetupRF");
		IF_TESTER RF.ResolveSetup("SetupRF");
		IF_TESTER RF.SetMeasure( hmmPin, RF_REFLECTED, 10, 8e9, 1e3, 16);
		IF_TESTER RF.Prepare();

		//--------------------------------------------------------------------------------------------------------
		// Read each power monitor to see that it is within expected levels.
		//--------------------------------------------------------------------------------------------------------
		for (int idx = 0; idx < sizeof(monitors)/sizeof(monitors[0]); ++idx)
		{
			FloatS monV = RFDIAG.ReadHmmMonitor( HmmBrick, moduleNum, monitors[idx].monitorEnum);

			// Dlog
			testID = HmmBrick*10000 + idx*100;
			if (monitors[idx].monitorEnum == RF_HMM_LO_MON_CH1 || monitors[idx].monitorEnum == RF_HMM_LO_MON_CH2)
                testID = HmmBrick*10000 + 800;
			GetTaskLimits(monitors[idx].limitStr, expected, loTol, hiTol, expected, loTol, hiTol);
			if (IS_SIM) monV = expected;
			loLimit = expected + loTol;         
			hiLimit = expected + hiTol;         
			IO.Print(commentString, "%s, Module%i, Brick%i", monitors[idx].nameStr, (UnsignedS)moduleNum, (UnsignedS)HmmBrick );
			TaskPass &= pDatalogger->DLog( testID, hmmPin, monV, expected, loLimit, hiLimit, DLOG_SCALE_NONE, monitors[idx].dlogUnits, commentString, numDigits );
		}

		IF_TESTER RF.DeleteSetup("SetupRF");

	}

    HMM_TRACE_END("DCVTaskExecute")
}

// This method is where Hardware cleanup is done (also called when user presses reset).
void HMMCkPowerMonitors::TaskCleanup(bool is_reset) 
{
    HMM_TRACE_BEGIN("TaskCleanup")
    HMM_TRACE("is_reset",is_reset)

    // Undo your hardware here. 
    if( is_reset )
    {
    }
    else
    {
    }

    HMM_TRACE_END("TaskCleanup")
}

// This method is called when the characterization parameters are modified and should be used to validate 
// the input values for the characterization parameters.
void HMMCkPowerMonitors::UpdateCharParams()         
{
    HMM_TRACE_BEGIN("UpdateCharParams")

    // Validate and respond to Characterization Parameter updates

    HMM_TRACE_END("UpdateCharParams")
}



UDSTASK_CLASS(HMMCkPowerMonitors)
