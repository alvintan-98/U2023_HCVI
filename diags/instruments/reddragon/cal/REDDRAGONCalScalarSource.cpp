// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: May 16 2019
// File: REDDRAGONCalScalarSource.cpp
// Description: REDDRAGON DCV source file


#include <math.h>
#include "REDDRAGONCalScalarSource.h"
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
using namespace REDDRAGONFunctions;

REDDRAGONCalScalarSource::REDDRAGONCalScalarSource()
{

}

void REDDRAGONCalScalarSource::InitParams() {              // Used to initialize Task data
                                                       // characterization parameters added here.
    REDDRAGON_TRACE("REDDRAGONCalScalarSource::InitParams", "ENTER")

    // characterization parameters added here.
    AddCharParameter("SelectedPath", "0 = All Paths, Num=Path", IntS(0));
    AddCharParameter("SelectedToneMode", "0 = All 1=1Tone, 2=2Tone", IntS(0));
    AddCharParameter("SelectedGenOpt", "0 = All 1=GenA, 2=GenB", IntS(0));
    AddCharParameter("SelectedFreq", "0 = All 1=Freq1, Num=FreqN", IntS(0));
    AddCharParameter("LevelBelowNomCal", "Level in dB below the nominal Cal level", FloatS(0.0));   
    AddCharParameter("EnablePlot", "TRUE = Enable Execution and Plotting.", BoolS(false));
    AddCharParameter("InCalMode", "True= Cal, False=VerifyMode", BoolS(true));
    AddCharParameter("SetNominalDSACalfactors", "True= Nominal Calfactors, False=Don't set DSA Calfactors", BoolS(false));

    REDDRAGON_TRACE("REDDRAGONCalScalarSource::InitParams", "EXIT")
}

void REDDRAGONCalScalarSource::TaskSetup() 
{                                                                     
    REDDRAGON_TRACE("REDDRAGONCalScalarSource::TaskSetup", "ENTER")

    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    {
        REDDRAGON_TRACE("REDDRAGONCalScalarSource::TaskSetup", "EXIT");
        return;
    }

    // Populate Task Parameters from xml file 
    GET_TASK_PARAM_BOOL( AdjacentPortsActive, false)

    // Populate Characterization Parameters from the UI
    GET_CHAR_PARAM_INT( SelectedPath, 0, 0, 4)
    GET_CHAR_PARAM_INT( SelectedToneMode, 0, 0, 2)
    GET_CHAR_PARAM_INT( SelectedGenOpt, 0, 0, 2)
    GET_CHAR_PARAM_INT( SelectedFreq, 0, 0, 100)
    GET_CHAR_PARAM_FLOAT( LevelBelowNomCal, 0.0, -100.0, +100.0)
    GET_CHAR_PARAM_BOOL( EnablePlot, false)
    GET_CHAR_PARAM_BOOL( InCalMode, true)
    GET_CHAR_PARAM_BOOL( SetNominalDSACalfactors, false)

    REDDRAGON_TRACE("TaskPass",  TaskPass)

    REDDRAGON_TRACE("REDDRAGONCalScalarSource::TaskSetup", "EXIT")
}

void REDDRAGONCalScalarSource::DCVTaskExecute()        // Used to execute a Task
{ 
    REDDRAGON_TRACE("REDDRAGONCalScalarSource::DCVTaskExecute",  "ENTER") 

    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    {
        REDDRAGON_TRACE("REDDRAGONCalScalarSource::DCVTaskExecute", "EXIT");
        TaskPass = false;
        return;
    }

    //-----------
    // Initialize
    //-----------
    REDDRAGON_TRACE( "REDDRAGONFunctions::Initialize", "CALL" )
    RFFunctions::Initialize( 
                        RF_SYSTEM_REDDRAGON,       // RFSystemS rfSysType:           RF_SYSTEM_DRAGON, RF_SYSTEM_REDDRAGON, RF_SYSTEM_CARDINAL
                        RF_INITIALIZE_FULL,        // RFInitializeS initType:        RF_INITIALIZE_FULL, RF_INITIALIZE_PARTIAL
                        InCalMode,                 // BoolS inCalMode:               True=CalMode, False=VerifyMode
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
                        ReddragonTrace,            // BoolS dcvTrace:                True=call trace macros, False= don't call trace macros      
                        RFDumpTrace,               // BoolS drvTrace:                True=setup driver debug tracing, False=turn off drive debug tracing
                        false                      // BoolS useAppsDlog:             True=Apps datalogger, False=DCV datalogger
                      );

    //---------------
    // Open Loadboard
    //---------------

    REDDRAGON_TRACE( "REDDRAGONFunctions::LoadboardOpen", "CALL" )
    RFFunctions::LoadboardOpen( true); // BoolS openLB:  true=open, false=close

    //-------------
    // Cal RF Paths
    //-------------   
 
    UnsignedS testUS = SelectedGenOpt;
    REDDRAGON_TRACE( "testUS", testUS )

    REDDRAGON_TRACE( "REDDRAGONFunctions::SourceCalGain", "CALL" )
  
    REDDRAGONFunctions::SourceCalGain(
                       SelectedGenOpt,     // UnsignedS selectedGenOpt:  In CalMode: 1 to Number of generator options, ignored in VrfMode
                       SelectedPath,       // UnsignedS selectedPath:    In CalMode: RF_SRC_PATH_1..19 , ignored in VrfMode 
                       LevelBelowNomCal,   // FloatS levelBelowNomCal:   move all CalVrf Levels down by this amount
                       true,               // BoolS useALB:              true=AutoCalLoadboard false=ManualCalLoadboard(srcPins[0])
                       1.0,                // FloatS lbDelay:            Delay in seconds after loadboard connection
                       false,              // BoolS loop:                true skips the manual loadboard prompt to connect the power meter to srcPins[0]
                       false,              // BoolS usePushBut:          true prompts using the LED and Pushbutton on the Loadboard, false prompts using the dataviewer
                       AdjacentPortsActive,// BoolS adjActive:           true=Active False=Disabled
                       SelectedToneMode,   // UnsignedS selectedToneMode:RF_SOURCE_CW, RF_SOURCE_2TONE needed for DefineSetup and GetKPortList
                       0.003,              // FloatS meterDelay:         Before Measurement
                       1,                  // UnsignedS meterType:       1=PowerMeter, 2=Digitizer, 3=Detector 
                       1,                  // UnsignedS meterAvgN:       Number of Digitizer or Detector readings averaged
                       SelectedFreq,       // UnsignedS selectedFreq:    0=All from FFF, N=selected freq number
                       16.0,               // FloatS nomTolS:            Test Tolerance: Hilim = NomGain+Tol, LoLim = NomGain-Tol
                       ExpandedDatalog,    // BoolS expandDlog:          Expand the data log
                       EnablePlot          // BoolS enablePlot:          True=Plot All levels or selected level
                       );
                       

    if( SetNominalDSACalfactors)
        REDDRAGONFunctions::ZeroDeltaCalfactors();

    TaskIncomplete = false;  // reset to false at the end of the task, when the task runs all the way through
    REDDRAGON_TRACE("TaskIncomplete",  TaskIncomplete)
    REDDRAGON_TRACE("TaskPass",  TaskPass)
    REDDRAGON_TRACE("CalPass",  CalPass)
    
    REDDRAGON_TRACE("REDDRAGONCalScalarSource::DCVTaskExecute",  "EXIT")

    return;
}




// The parameter is commented out to avoid compiler warnings re: unused args.
void REDDRAGONCalScalarSource::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
    REDDRAGON_TRACE("REDDRAGONCalScalarSource::TaskCleanup", "ENTER")

    // Undo your hardware cleanup here. This function will be called in case of a user reset.

    REDDRAGON_TRACE("REDDRAGONCalScalarSource::TaskCleanup", "EXIT")
}

void REDDRAGONCalScalarSource::UpdateCharParams()         // Used to update Char parameters
{
    REDDRAGON_TRACE("REDDRAGONCalScalarSource::UpdateCharParams", "ENTER")

    // This function is called when the characterization parameters are
    // modified and should be used to validate the input values for the
    // characterization parameters.

    REDDRAGON_TRACE("REDDRAGONCalScalarSource::UpdateCharParams", "EXIT")
}


UDSTASK_CLASS(REDDRAGONCalScalarSource)


