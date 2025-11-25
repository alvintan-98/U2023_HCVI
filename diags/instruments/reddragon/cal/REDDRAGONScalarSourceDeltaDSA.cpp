// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: Aug 16, 2016
// File: REDDRAGONCalScalarSourceDeltaDSA.cpp
// Description: REDDRAGON DCV source file
//

//#include <math.h>
#include "REDDRAGONScalarSourceDeltaDSA.h"
#include "REDDRAGONCalTestIDRegistry.h"      // for localRegistry[]
#include <map>

#include "../../common/support/RFInitializeFunctions.h"
#include "../../common/support/RFLoadboardFunctions.h"
#include "../../common/support/RFCommonFunctions.h"
#include "../../common/support/RFSourceFunctions.h"
#include "../REDDRAGONSourceFunctions.h"

//Debug syntax examples
//RFDIAG.SetDebug(RF_DEBUG_INFO);
//RFDIAG.SetDebug(RF_DEBUG_OFF);
//RFDIAG.Dump(1); // brick
//RFDIAG.DumpMux(1, 1);
//RFDIAG.DumpMux(1, 2);
//RFDIAG.DumpPort(1, 1);
//RFDIAG.DumpPort(1, 2);
//RFDIAG.DumpPort(1, 3);
//RFDIAG.DumpPort(1, 4);

using namespace DCV;
using namespace RFFunctions;
using namespace REDDRAGONFunctions;


REDDRAGONCalScalarSourceDeltaDSA::REDDRAGONCalScalarSourceDeltaDSA()
{

}

void REDDRAGONCalScalarSourceDeltaDSA::InitParams() {              // Used to initialize Task data
                                                       // characterization parameters added here.
    REDDRAGON_TRACE("REDDRAGONCalScalarSourceDeltaDSA::InitParams", "ENTER")

    // characterization parameters added here.
    AddCharParameter("SelectedFreq", "0 = All Levels, Num = LevelNum", IntS(0));
    AddCharParameter("SelectedToneMode", "0=All, 1-1Tone, 2=2Tone", IntS(0));
    AddCharParameter("SelectedGenOpt", "0=All 1=GenOpt1, 2=GenOpt2", IntS(0));
    AddCharParameter("EnableMuxModInDsa", "true=Do Cal, false=Skip Cal", BoolS(true));
    AddCharParameter("EnablePortModInDsa", "true=Do Cal, false=Skip Cal", BoolS(true));
    AddCharParameter("EnablePortModDUTDsa", "true=Do Cal, false=Skip Cal", BoolS(true));
    AddCharParameter("SrcLevel", "Output Level in dB ", FloatS(10.0));
    AddCharParameter("LevelBelowNomCal", "Level in dB below the nominal Cal level", FloatS(0.0));
    AddCharParameter("EnablePlot", "TRUE = Enable Execution and Plotting.", BoolS(false));
    AddCharParameter("UsePowerSensor", "TRUE = Make measurements with the Power Sensor for all DSAs.", BoolS(false));
    AddCharParameter("DoDDC", "TRUE = use DDC Digitizer Measurement FALSE = use Non-DDC Digitizer Measurement", BoolS(true));

    REDDRAGON_TRACE("REDDRAGONCalScalarSourceDeltaDSA::InitParams", "EXIT")
}

void REDDRAGONCalScalarSourceDeltaDSA::TaskSetup() 
{                                                                     
    REDDRAGON_TRACE("REDDRAGONCalScalarSourceDeltaDSA::TaskSetup", "ENTER")

    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    {
        REDDRAGON_TRACE("REDDRAGONCalScalarSourceDeltaDSA::TaskSetup", "EXIT");
        return;
    }

    // Populate Characterization Parameters from the UI

    GET_CHAR_PARAM_INT( SelectedFreq, 0, 0, 32)
    GET_CHAR_PARAM_INT( SelectedToneMode, 0, 0, 2)
    GET_CHAR_PARAM_INT( SelectedGenOpt, 0, 0, 2)
    GET_CHAR_PARAM_BOOL( EnableMuxModInDsa, true)
    GET_CHAR_PARAM_BOOL( EnablePortModInDsa, true)
    GET_CHAR_PARAM_BOOL( EnablePortModDUTDsa, true)
    GET_CHAR_PARAM_FLOAT( SrcLevel, 0.0, -100.0, +100.0)
    GET_CHAR_PARAM_FLOAT( LevelBelowNomCal, 0.0, -100.0, +100.0)
    GET_CHAR_PARAM_BOOL( EnablePlot, false)
    GET_CHAR_PARAM_BOOL( UsePowerSensor, false)
    GET_CHAR_PARAM_BOOL( DoDDC, false)

    REDDRAGON_TRACE("TaskPass",  TaskPass)

    REDDRAGON_TRACE("REDDRAGONCalScalarSourceDeltaDSA::TaskSetup", "EXIT")
}

void REDDRAGONCalScalarSourceDeltaDSA::DCVTaskExecute()        // Used to execute a Task
{
    REDDRAGON_TRACE("REDDRAGONCalScalarSourceDeltaDSA::DCVTaskExecute",  "ENTER") 

    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    {
        REDDRAGON_TRACE("REDDRAGONCalScalarSourceDeltaDSA::DCVTaskExecute", "EXIT");
        TaskPass = false;
        return;
    }
    
    //-----------
    // Initialize
    //-----------
    RFFunctions::Initialize( 
                        RF_SYSTEM_REDDRAGON,        // RFSystemS  rfSysType             RF_SYSTEM_DRAGON, RF_SYSTEM_REDDRAGON, RF_SYSTEM_CARDINAL
                        RF_INITIALIZE_FULL,         // RFInitializeS initType           RF_INITIALIZE_FULL, RF_INITIALIZE_PARTIAL
                        true,                       // BoolS inCalMode                  True=CalMode, False=VerifyMode
                        RF_NOMINAL_CAL_FACTOR_ALL,  // RFNominalCalFactorS nomCalFac    RF_NOMINAL_CAL_FACTOR_NONE ...
                        1.0,                        // FloatS rfInitDelay               Delay after RFInitialize
                        5.0,                        // FloatS dspTimeOut                seconds
                        false,                      // BoolS resumeCal                  True=resume current cal, False=start new cal
                        false /* intentionally */,  // BoolS forceFullCal               True=FullCal, False=IncrementalCal
                        UseServiceFFF,              // BoolS useServiceFFF              True=Use the ServiceFFF, False=Use DefaultFFF plus customerFFFs
                        UseDefaultFFF,              // BoolS useDefaultFFF              True=Use the DefaultFFF only, False=Use DefaultFFF plus customerFFFs
                        UseIncrementalFFF,
                        DoSerialMeasure,            // BoolS doSerialMeasure            True=Get one pin at a time from the CalObject, False=multiple pins        
                        ExpandedDatalog,            // BoolS expandedDatalog            True=datalog supporting information, False=do not
                        ReddragonTrace,             // BoolS dcvTrace                   True=call trace macros, False= don't call trace macros      
                        RFDumpTrace,                // BoolS drvTrace                   True=setup driver debug tracing, False=turn off drive debug tracing
                        false                       // BoolS useAppsDlog                True=Use the Apps Datalogger, False= Use DCV Datalogger
                      );


    //---------------
    // Open Loadboard
    //---------------

    RFFunctions::LoadboardOpen( true); // BoolS openLB,  true=open, false=close


    //--------
    //Cal DSAs
    //---------
    FloatS nomTol = 10.0; 
    FloatS dummyLowLim = 0.0; // dummy limit not used
    FloatS dummyHiLim = 32.0; // dummy limit not used
    GetTaskLimits(StringS("CFPathDeltaGainExpectTol_dB"), nomTol, dummyLowLim, dummyHiLim, nomTol, dummyLowLim, dummyHiLim);  

    RFFunctionsMeterS meterType =RF_DIG_PORT_PAIR;   // RF_DIG;  //RF_DIG_PORT_PAIR;    //JPK, switched to 10dB loopback path through autocal // RF_DIG;
    if( UsePowerSensor)
        meterType = RF_LB_MTR;

    REDDRAGONFunctions::SourceCalDeltaGainDSAs(
                               EnableMuxModInDsa,  // BoolS  enabMDsaIn             enable RF_MUXMOD_DSA_IN cal
                               false,           // BoolS  enabMDsaOut            enable RF_MUXMOD_DSA_OUT cal
                               EnablePortModInDsa, // BoolS  enabPDsaIn             enable RF_PORTMOD_DSA_IN cal
                               EnablePortModDUTDsa,// BoolS  enabPDsaOut            enable RF_PORTMOD_DSA_OUT cal
                               0,               // UnsignedS lsbBit             0=2^0=1, 1=2^1=2 all DSA codes calibrated but bit 0 is disabled
                               SelectedGenOpt,     // UnsignedS genOpt              0=all, 1 to Number of generator options
                               SelectedToneMode,   // UnsignedS rfTone              0=all,  1=RF_TONE_1 or 2=RF_TONE_2
                               LevelBelowNomCal,// FloatS levelBelowNom          test level below genLevel
                               true,            // BoolS  useALB                 true=AutoCalLoadboard false=ManualCalLoadboard(srcPins[0])
                               1.0,             // FloatS lbDelay                Delay in seconds after loadboard connection
                               false,           // BoolS loop                    true skips the manual loadboard prompt to connect the power meter to srcPins[0]
                               false,           // BoolS usePushBut              true prompts using the LED and Pushbutton on the Loadboard, false prompts using the dataviewer
                               false,           // BoolS adjActive               True=Active False=Disabled
                               0.003,           // FloatS meterDelay             Before Measurement
                               meterType,       // RFFunctionsMeterS meterType   RF_LB_MTR, = PowerMeter, RF_DIG = Digitizer, RF_DET = Detector
                               1,               // Number of Digitizer or Detector readings averaged
                               SelectedFreq,    // 0=Default=F1 else Fnum from FFF
                               nomTol,          // Test Tolerance: Hilim = step size +Tol, LoLim = step size -Tol
                               EnablePlot,      // True=Plot
                               DoDDC
                               );

    TaskIncomplete = false;  // reset to false at the end of the task, when the task runs all the way through

    REDDRAGON_TRACE("REDDRAGONCalScalarSourceDeltaDSA::DCVTaskExecute",  "EXIT")

    return;
}






// The parameter is commented out to avoid compiler warnings re: unused args.
void REDDRAGONCalScalarSourceDeltaDSA::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
    REDDRAGON_TRACE("REDDRAGONCalScalarSourceDeltaDSA::TaskCleanup", "ENTER")

    // Undo your hardware cleanup here. This function will be called in case of a user reset.

    REDDRAGON_TRACE("REDDRAGONCalScalarSourceDeltaDSA::TaskCleanup", "EXIT")
}

void REDDRAGONCalScalarSourceDeltaDSA::UpdateCharParams()         // Used to update Char parameters
{
    REDDRAGON_TRACE("REDDRAGONCalScalarSourceDeltaDSA::UpdateCharParams", "ENTER")

    // This function is called when the characterization parameters are
    // modified and should be used to validate the input values for the
    // characterization parameters.

    REDDRAGON_TRACE("REDDRAGONCalScalarSourceDeltaDSA::UpdateCharParams", "EXIT")
}


UDSTASK_CLASS(REDDRAGONCalScalarSourceDeltaDSA)

