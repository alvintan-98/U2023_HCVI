// Copyright (C) COHU 2023
// All Rights Reserved
// Author: MC
// Date: June 14, 2023
// File: RFMUXCheckSourcePath.cpp
// Description: RFMUX DCV source file

#include "RFMUXCheckMSB.h"
#include "RFMUXCheckTestIDRegistry.h"     // for localRegistry[]
#include "GNUplotSV.h"                  // for GNUPlotSV
#include "DcvDlogControl.h"
#include "DiagCommonSupport.h"      //For WriteSVArray
#include "support_lib/rf/rf_math.h"
#include "dev/PinGroupFilter.h"

using namespace DCV;
using namespace RFMUX;
using namespace REDDRAGON;


namespace
{
    const FloatS maxFreq(8.5e9);
    const FloatS minFreq(10e6);

    FloatS1D freqArray;
    FloatS1D dsaArray;
    FloatS2D plotArray;
    StringS1D plotLables;
    FloatS2D plotArray1;
    StringS1D plotLables1;

    //Char Parameters
    BoolS  plotEnabled;
    FloatS freqStart;
    FloatS freqStop;
    FloatS freqStep;

    FloatS limitTarget,  limitLow,  limitHigh;
    StringS commentString;
    BoolS  DlogBool;

}


void RFMUXCheckMSB::InitParams()
{

}

void RFMUXCheckMSB::TaskSetup()
{
    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    {
        TaskPass = false;
        return;
    }
}


void RFMUXCheckMSB::DCVTaskExecute()
{
    // Use generic datalogger
    StringS rfTitle = "RFMUXCheckMSB";
    pDatalogger->useRegistry(RFMUXCheckRegistry);
    pDatalogger->DLogTestTitle(rfTitle);
    CheckMSB();
}


// The parameter is commented out to avoid compiler warnings re: unused args.
void RFMUXCheckMSB::TaskCleanup(bool /*is_reset*/)
{
    RF.Initialize();
    TIME.Wait(InitializeDelay);
}




//-------------------------------------------------------------------------------------------------------------------------------------------------------
void RFMUXCheckMSB::UpdateCharParams()
{
}


//-------------------------------------------------------------------------------------------------------------------------------------------------------
//                  Source -> Power Sensor
//-------------------------------------------------------------------------------------------------------------------------------------------------------

void RFMUXCheckMSB::CheckMSB()
{

StringS1D monNames(10);   
monNames[0] = "BRICK_P3.3V_Monitor"; 
monNames[1] = "BRICK_P2.5V_Monitor";
monNames[2] = "BRICK_P1.2V_Monitor";
monNames[3] = "BRICK_P6V_Monitor";
monNames[4] = "BRICK_N7.5V_M1_Monitor";
monNames[5] = "BRICK_N7.5V_M2_Monitor";
monNames[6] = "BRICK_N7.5V_M3_Monitor";
monNames[7] = "BRICK_N7.5V_M4_Monitor";
monNames[8] = "BRICK_ADC_Temp_Monitor";
monNames[9] = "BRICK_Temp_Monitor";


FloatS monVal(0);
RFBrickMonitorS monitor;
FloatS limitTarget(0), limitLow(0), limitHigh(0);

    RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX);            
    int brickIndex = 1;
    
    PinM testPin = GetFirstPinForBrick(brickIndex);
     //Read the monitors on the MSB Board
    for (int monIndex = 0; monIndex < 10; ++monIndex)
    {
        monitor = (RFBrickMonitorS) monIndex;
        UnsignedS testID =  1000000  + monIndex;
        monVal = RFDIAG.ReadBrickMonitor(RF_BRICK(brickIndex), monitor);
        DLOG_UNIT_ENUM testUnit = (monIndex > 7) ? DLOG_UNIT_DEGREE : DLOG_UNIT_VOLT; 
        StringS commentString = "Brick" + CONV.IntToString(brickIndex)  + ". " +  monNames[monIndex];
        GetTaskLimits(monNames[monIndex], limitTarget, limitLow, limitHigh,  limitTarget, limitLow, limitHigh);
        TaskPass &= pDatalogger->DLog(testID, testPin , monVal,  limitTarget,  limitLow,  limitHigh, DLOG_SCALE_NONE,  testUnit,  commentString, 3);
    }
} //CheckMSB

UDSTASK_CLASS(RFMUXCheckMSB)

