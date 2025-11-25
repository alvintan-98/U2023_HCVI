// Copyright (C) COHU 2023
//               All Rights Reserved
// Author: MK
// Date: May 11, 2023
// File: RFMUXCalScalarMeasureDeltaDSA.cpp
// Description: RFMUX DCV source file


#include <math.h>
#include "RFMUXCalScalarMeasureDeltaDSA.h"
#include "RFMUXCalTestIDRegistry.h"      // for localRegistry[]
#include <map>
 
#include "../../common/support/RFInitializeFunctions.h"
#include "../../common/support/RFLoadboardFunctions.h"

using namespace RFFunctions;
using namespace DCV;

RFMUXCalScalarMeasureDeltaDSA::RFMUXCalScalarMeasureDeltaDSA()
{
}

void RFMUXCalScalarMeasureDeltaDSA::InitParams() {              // Used to initialize Task data
                                                       // characterization parameters added here.
    RFMUX_TRACE("RFMUXCalScalarMeasureDeltaDSA::InitParams", "ENTER")

    // characterization parameters added here.
    AddCharParameter("SelectedFreq", "0 = All, Value=Freq(Hz); for example enter 7.2e9 for 7.2GHz", FloatS(0.0));
    AddCharParameter("LevelBelowNomCal", "Level in dB below the nominal RD Cal level", FloatS(0.0));
    AddCharParameter("EnablePlot", "TRUE = Enable Execution and Plotting.", BoolS(false));
    AddCharParameter("DoDDC", "TRUE = use DDC Digitizer Measurement FALSE = use Non-DDC Digitizer Measurement", BoolS(true));
    AddCharParameter("SettlingTime", "Settling Time between DSA Code changes", FloatS(0.00005));
    
    RFMUX_TRACE("RFMUXCalScalarMeasureDeltaDSA::InitParams", "EXIT")
}

void RFMUXCalScalarMeasureDeltaDSA::TaskSetup() 
{                                                                     
    RFMUX_TRACE("RFMUXCalScalarMeasureDeltaDSA::TaskSetup", "ENTER")

    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    {
        RFMUX_TRACE("RFMUXCalScalarMeasureDeltaDSA::TaskSetup", "EXIT");
        return;
    }

    // Populate Characterization Parameters from the UI
    GET_CHAR_PARAM_FLOAT( SelectedFreq, 0, 0, 8.5e9)
    GET_CHAR_PARAM_FLOAT( SettlingTime, 0.00005, 0, 5)

    GET_CHAR_PARAM_FLOAT( LevelBelowNomCal, 0.0, -100.0, +100.0)
    GET_CHAR_PARAM_BOOL( EnablePlot, false)
    GET_CHAR_PARAM_BOOL( DoDDC, false)

    RFMUX_TRACE("TaskPass",  TaskPass)

    RFMUX_TRACE("RFMUXCalScalarMeasureDeltaDSA::TaskSetup", "EXIT")
}

void RFMUXCalScalarMeasureDeltaDSA::DCVTaskExecute()        // Used to execute a Task
{ 
    RFMUX_TRACE("RFMUXCalScalarMeasureDeltaDSA::DCVTaskExecute",  "ENTER") 

    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    {
        RFMUX_TRACE("RFMUXCalScalarMeasureDeltaDSA::DCVTaskExecute", "EXIT");
        TaskPass = false;
        return;
    }

    //-----------
    // Initialize
    //-----------
    RFMUX_TRACE( "RFFunctions::Initialize", "CALL" )

        //-------------------
        // RD Init & Nominal RD Calfactors
        //-------------------
        IF_TESTER RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
        IF_TESTER RF.Initialize(RF_INITIALIZE_FULL);
        IF_TESTER RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL);        
        //-------------------------------
        // RFDIAGDigitizer Class instantiation doesn't work in RF_SYSTEM_RFMUX, so do it here
        //-------------------------------
        if( RFFunctions::pRFDiagDig==NULL)
            RFFunctions::pRFDiagDig = new RFFunctions::RFDIAGDigitizer;
            
    RFFunctions::Initialize( 
                        RF_SYSTEM_RFMUX,           // RFSystemS rfSysType:           RF_SYSTEM_DRAGON, RF_SYSTEM_REDDRAGON, RF_SYSTEM_CARDINAL
                        RF_INITIALIZE_FULL,        // RFInitializeS initType:        RF_INITIALIZE_FULL, RF_INITIALIZE_PARTIAL
                        true,                      // BoolS inCalMode:               True=CalMode, False=VerifyMode
                        RF_NOMINAL_CAL_FACTOR_ALL, // RFNominalCalFactorS nomCalFac: RF_NOMINAL_CAL_FACTOR_NONE ...
                        1.0,                       // FloatS rfInitDelay:            Delay after RFInitialize
                        5.0,                       // FloatS dspTimeOut:             Delay in seconds
                        false,                     // BoolS resumeCal:               True=resume current cal, False=start new cal
                        false /* intentionally */, // BoolS forceFullCal:            True=FullCal, False=IncrementalCal
                        UseServiceFFF,             // BoolS useServiceFFF:           True=Use the ServiceFFF, False=Use DefaultFFF plus customerFFFs
                        UseDefaultFFF,             // BoolS useDefaultFFF:           True=Use the DefaultFFF only, False=Use DefaultFFF plus customerFFFs
                        UseIncrementalFFF,
                        DoSerialMeasure,           // BoolS doSerialMeasure:         True=Get one pin at a time from the CalObject, False=multiple pins        
                        ExpandedDatalog,           // BoolS expandedDatalog:         True=datalog supporting information, False=do not
                        RfmuxTrace,                // BoolS dcvTrace:                True=call trace macros, False= don't call trace macros      
                        RFDumpTrace,               // BoolS drvTrace:                True=setup driver debug tracing, False=turn off drive debug tracing
                        false                      // BoolS useAppsDlog:             True=Apps datalogger, False=DCV datalogger
                      );

    //---------------
    // Open Loadboard
    //---------------

    RFMUX_TRACE( "RFMUXFunctions::LoadboardOpen", "CALL" );
    BoolS isSuccess(true);
    if (AutoCalLbStatus!=RF_AUTOCAL_OK)
    {
        RFMUX_TRACE_COUT << "OpenAutoCalLoadBoard" << endl;
        IF_TESTER isSuccess = RFFunctions::LoadboardOpen( true); // BoolS openLB: true=open, false=close
        RFMUX_TRACE_COUT << endl << "AutoCalLbStatus=" << AutoCalLbStatus << endl;
    }
    IF_TESTER if (!isSuccess)
        COSMOS_USER_THROW(LTXC::Cosmos::RuntimeError, "Could not open Autocal Load Board", "");


    //--------
    //Cal DSAs
    //---------
    FloatS nomTol = 10.0;     // wide open in the cal +/-10dB
    FloatS dummyLowLim = 0.0; // dummy limit not used
    FloatS dummyHiLim = 32.0; // dummy limit not used
    GetTaskLimits(StringS("CFPathDeltaGainExpectTol_dB"), nomTol, dummyLowLim, dummyHiLim, nomTol, dummyLowLim, dummyHiLim);  

    RFMUXBase::MeasureCalDeltaGainLoopDSAs(
                                   0,               // UnsignedS lsbBit             0=2^0=1, 1=2^1=2 all DSA codes calibrated but bit 0 is disabled
                                   LevelBelowNomCal,// FloatS levelBelowNom          test level below genLevel
                                   true,            // BoolS  useALB                 true=AutoCalLoadboard false=ManualCalLoadboard(srcPins[0])
                                   0.1,             // FloatS lbDelay                Delay in seconds after loadboard connection
                                   0.001,           // FloatS meterDelay             Before Measurement
                                   RF_DIG_PORT_PAIR,       // RFFunctionsMeterS meterType   RF_LB_MTR, = PowerMeter, RF_DIG = Digitizer, RF_DET = Detector
                                   1,               // Number of Digitizer or Detector readings averaged
                                   SettlingTime,    // Delay between DSA code changes  //TODO: Remove after System Delay is delivered
                                   SelectedFreq,    // 0=Default=F1 else Fnum from FFF
                                   nomTol,          // Test Tolerance: Hilim = step size +Tol, LoLim = step size -Tol
                                   EnablePlot,      // True=Plot
                                   DoDDC
                                   );

    TaskIncomplete = false;  // reset to false at the end of the task, when the task runs all the way through

    RFMUX_TRACE("RFMUXCalScalarMeasureDeltaDSA::DCVTaskExecute",  "EXIT")

    return;
}




// The parameter is commented out to avoid compiler warnings re: unused args.
void RFMUXCalScalarMeasureDeltaDSA::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
    RFMUX_TRACE("RFMUXCalScalarMeasureDeltaDSA::TaskCleanup", "ENTER")

    // Undo your hardware cleanup here. This function will be called in case of a user reset.

    RFMUX_TRACE("RFMUXCalScalarMeasureDeltaDSA::TaskCleanup", "EXIT")
}

void RFMUXCalScalarMeasureDeltaDSA::UpdateCharParams()         // Used to update Char parameters
{
    RFMUX_TRACE("RFMUXCalScalarMeasureDeltaDSA::UpdateCharParams", "ENTER")

    // This function is called when the characterization parameters are
    // modified and should be used to validate the input values for the
    // characterization parameters.

    RFMUX_TRACE("RFMUXCalScalarMeasureDeltaDSA::UpdateCharParams", "EXIT")
}


UDSTASK_CLASS(RFMUXCalScalarMeasureDeltaDSA)
