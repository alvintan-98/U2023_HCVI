// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: July 21, 2014
// File: HMMCkTemperature.cpp
// Description: HMM DCV source file
// 

#include "HMMCk.h"
#include "HMMCkTestIDRegistry.h"      // for localRegistry[]

using namespace DCV;

// This method is where parameters are initialized.
void HMMCkTemperature::InitParams()               
{
    HMM_TRACE_BEGIN("InitParams")

    // Add characterization parameters here.

    HMM_TRACE_END("InitParams")
}

// This method is where Hardware setup is done.
void HMMCkTemperature::TaskSetup()               
{
    HMM_TRACE_BEGIN("TaskSetup")

    RFDIAG.SetRFSystem(RF_SYSTEM_HMM);

    // Get TaskParameters, CharParameters and Opvars here

    HMM_TRACE_END("TaskSetup")
}

// This method is where the task is performed.
void HMMCkTemperature::DCVTaskExecute()       
{
    HMM_TRACE_BEGIN("DCVTaskExecute")
    if( TaskSetupPass==false ) return;


    // Use generic datalogger
    pDatalogger->useRegistry(localRegistry);
    pDatalogger->DLogTestTitle( "HMMCkTemperature" );
    TaskPass = true; // and with DLog return value to keep track of Pass/Fail status

    // Perform the task here

	const int HmmBrick = 3;
	PinML	hmmPins("ALL_HMM"); // All pins from adapter board.
	PinM 	hmmPin;
	FloatS  expected = 0.0;        
	FloatS  loTol;         
	FloatS  hiTol;         
	FloatS  loLimit;         
	FloatS  hiLimit;         
	StringS commentString = "";
	int     numDigits = 3;
	int     testID;
	FloatS 	temp;

	struct monitors
	{
		RFHmmMonitorS 	monitorEnum;    
		StringS			nameStr;
		StringS			limitStr;
	}
	monitors [] =
	{
		{ RF_HMM_CH1_TEMP, "CH1_TEMP", "HMMCkTemperature_Channel" },
		{ RF_HMM_CH2_TEMP, "CH2_TEMP", "HMMCkTemperature_Channel" },
		{ RF_HMM_LNA_TEMP, "LNA_TEMP", "HMMCkTemperature_LNA"     },
	};

	//std::cout << hmmPins << std::endl;

	//--------------------------------------------------------------------------------------------------------
	// Read module control board temperature sensor to see that it is within expected levels.
	//--------------------------------------------------------------------------------------------------------
#if 0	// i2c monitor does not appear to be working
	hmmPin = hmmPins[0];
	UnsignedS slot = RFDIAG.GetBrickSlot((RF_BRICK)HmmBrick);
	//std::cout << "Slot : " << slot << std::endl;

	temp = UTL_SYSTEMDIAG::GetTempSensor(slot, 0, 35.0);
	//std::cout << "Temp : " << temp << std::endl;

	// Dlog
	testID = HmmBrick*10000;
	GetTaskLimits("HMMCkTemperature_Board", expected, loTol, hiTol, expected, loTol, hiTol);
	if (IS_SIM) temp = expected;
	loLimit = expected + loTol;         
	hiLimit = expected + hiTol;         
	IO.Print(commentString, "TEMP SENSOR, Module Control Board, Brick%i", (UnsignedS)HmmBrick );
	TaskPass &= pDatalogger->DLog( testID, hmmPin, temp, expected, loLimit, hiLimit, DLOG_SCALE_NONE, DLOG_UNIT_DEGREE, commentString, numDigits );
#endif
	//--------------------------------------------------------------------------------------------------------
	// Read each temperature monitor to see that it is within expected levels.
	//--------------------------------------------------------------------------------------------------------
	for (int pinIdx = 0; pinIdx < hmmPins.GetNumPins(); ++pinIdx )
	{
		RF_BRICK HmmBrick;
		RF_MODULE HmmModule;
		RF_HMM_MONITOR LOdetector; // RF_HMM_RF_VOUT_CH2 : RF_HMM_RF_VOUT_CH1;
		PinM hmmPin = hmmPins[pinIdx];
		GetBrickModuleMonitor(hmmPin, HmmBrick, HmmModule,  LOdetector);

		for (int idx = 0; idx < sizeof(monitors)/sizeof(monitors[0]); ++idx)
		{
			temp = RFDIAG.ReadHmmMonitor( HmmBrick, HmmModule, monitors[idx].monitorEnum);

			// Dlog
			testID = HmmBrick*10000 + (idx + 1)*100;
			GetTaskLimits(monitors[idx].limitStr, expected, loTol, hiTol, expected, loTol, hiTol);
			if (IS_SIM) temp = expected;
			loLimit = expected + loTol;         
			hiLimit = expected + hiTol;         
			IO.Print(commentString, "%s, Module%i, Brick%i", monitors[idx].nameStr, (UnsignedS)HmmModule, (UnsignedS)HmmBrick );
			TaskPass &= pDatalogger->DLog( testID, hmmPin, temp, expected, loLimit, hiLimit, DLOG_SCALE_NONE, DLOG_UNIT_DEGREE, commentString, numDigits );
		}

	}

    HMM_TRACE_END("DCVTaskExecute")
}

// This method is where Hardware cleanup is done (also called when user presses reset).
void HMMCkTemperature::TaskCleanup(bool is_reset) 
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
void HMMCkTemperature::UpdateCharParams()         
{
    HMM_TRACE_BEGIN("UpdateCharParams")

    // Validate and respond to Characterization Parameter updates

    HMM_TRACE_END("UpdateCharParams")
}



UDSTASK_CLASS(HMMCkTemperature)
