// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: Aug 16, 2016
// File: REDDRAGONCalScalarSourceDeltaPA.cpp
// Description: REDDRAGON DCV source file
//

//#include <math.h>
#include "REDDRAGONScalarSourceDeltaPA.h"
#include "REDDRAGONCalTestIDRegistry.h"      // for localRegistry[]
#include "REDDRAGONSourceFunctions.h"
#include <map>

#include "../../common/support/RFInitializeFunctions.h"
#include "../../common/support/RFLoadboardFunctions.h"
#include "../../common/support/RFCommonFunctions.h"
#include "../../common/support/RFSourceFunctions.h"
#include "../../../../idrivers/support_lib/reddragon_support/idriver/RedDragonSupport.h"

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
using namespace REDDRAGON;


REDDRAGONCalScalarSourceDeltaPA::REDDRAGONCalScalarSourceDeltaPA()
{

}

void REDDRAGONCalScalarSourceDeltaPA::InitParams() 
{              // Used to initialize Task data
                                                       // characterization parameters added here.
    REDDRAGON_TRACE("REDDRAGONCalScalarSourceDeltaPA::InitParams", "ENTER")

    // characterization parameters added here.
    AddCharParameter("SelectedFreq", "0 = All Frqs, Num = Freq index within FFF", IntS(0));
    AddCharParameter("SelectedLevel", "0 = All Frqs, Level Num = 1..8", IntS(0));
    AddCharParameter("ToneMode", "1-1Tone (default), 2=2Tone", IntS(1));
    AddCharParameter("GenOpt", "1=GenOpt1 (default), 2=GenOpt2", IntS(1));
    AddCharParameter("StartDigipotCode", "Range: 0 to 254", IntS(SRC_PA_MIN_CODE));
    AddCharParameter("StopDigipotCode", "Range: 1 to 255", IntS(SRC_PA_REF_CODE));
    AddCharParameter("LevelBelowNomCal", "Level in dB below the nominal Cal level", FloatS(0.0));
    AddCharParameter("EnablePlot", "TRUE = Enable Execution and Plotting.", BoolS(false));
    AddCharParameter("DebugFreq", "Single Frequency in Hertz to replace the FFF frequencies", FloatS(0.0));
    AddCharParameter("EnableCalMode", "True=CalMode, False=VerifyMode", BoolS( true));
    AddCharParameter("DoDDC", "True=DDC , False=Non-DDC", BoolS( true));
    AddCharParameter("MeterDelay", "Units in Seconds", FloatS(0.003));

    REDDRAGON_TRACE("REDDRAGONCalScalarSourceDeltaPA::InitParams", "EXIT")
}

void REDDRAGONCalScalarSourceDeltaPA::TaskSetup() 
{                                                                     
    REDDRAGON_TRACE("REDDRAGONCalScalarSourceDeltaPA::TaskSetup", "ENTER")

    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    {
        REDDRAGON_TRACE("REDDRAGONCalScalarSourceDeltaPA::TaskSetup", "EXIT");
        return;
    }
    
    // Populate Task Parameters from xml
    GET_TASK_PARAM_BOOL( AdjacentPortsActive, false)

    // Populate Characterization Parameters from the UI
    GET_CHAR_PARAM_INT( SelectedFreq, 0, 0, 999)
    GET_CHAR_PARAM_INT( SelectedLevel, 0, 0, SRC_PA_LVL_SZ)
    GET_CHAR_PARAM_INT( ToneMode, 1, 1, 2)  
    GET_CHAR_PARAM_INT( GenOpt, 1, 1, 2)  
    GET_CHAR_PARAM_FLOAT( LevelBelowNomCal, 0.0, -100.0, +100.0)
    GET_CHAR_PARAM_BOOL( EnablePlot, false)
    GET_CHAR_PARAM_INT( StartDigipotCode, IntS(SRC_PA_MIN_CODE), 0, IntS(SRC_PA_MAX_CODE))
    GET_CHAR_PARAM_INT( StopDigipotCode, IntS(SRC_PA_REF_CODE), 0, IntS(SRC_PA_MAX_CODE))
    GET_CHAR_PARAM_BOOL( EnableCalMode, true)
    GET_CHAR_PARAM_BOOL( DoDDC, true)
    GET_CHAR_PARAM_FLOAT( MeterDelay, 0.003, 0.0, +100.0)
    
    TaskIsInCalMode = EnableCalMode;

    REDDRAGON_TRACE("TaskPass",  TaskPass)

    REDDRAGON_TRACE("REDDRAGONCalScalarSourceDeltaPA::TaskSetup", "EXIT")
}

void REDDRAGONCalScalarSourceDeltaPA::DCVTaskExecute()        // Used to execute a Task
{
    REDDRAGON_TRACE("REDDRAGONCalScalarSourceDeltaPA::DCVTaskExecute",  "ENTER") 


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
    RFSystemS           rfSysType         = RF_SYSTEM_REDDRAGON;            // RF_SYSTEM_DRAGON, RF_SYSTEM_REDDRAGON, RF_SYSTEM_CARDINAL
    RFInitializeS       initType          = RF_INITIALIZE_FULL;         // RF_INITIALIZE_FULL, RF_INITIALIZE_PARTIAL
    BoolS               inCalMode         = true;                       // True=CalMode, False=VerifyMode
    RFNominalCalFactorS nomCalFac         = RF_NOMINAL_CAL_FACTOR_ALL;  // RF_NOMINAL_CAL_FACTOR_NONE ...
    FloatS              rfInitDelay       = 1.0;                        // Delay after RFInitialize
    FloatS              dspTimeOut        = 5.0;                        // 0.001 sec
    BoolS               resumeCal         = false;                      // True=resume current cal, False=start new cal
    BoolS               forceFullCal       = false  /* intentionally */; // True=FullCal, False=IncrementalCal
    BoolS               useServiceFFF     = UseServiceFFF;              // True=Use the ServiceFFF, False=Use DefaultFFF plus customerFFFs
    BoolS               useDefaultFFF     = UseDefaultFFF;              // True=Use the DefaultFFF only, False=Use DefaultFFF plus customerFFFs
    BoolS               useIncrementalFFF = UseIncrementalFFF;
    BoolS               doSerialMeasure   = DoSerialMeasure;            // True=Get one pin at a time from the CalObject, False=multiple pins        
    BoolS               expandedDatalog   = ExpandedDatalog;            // True=datalog supporting information, False=do not
    BoolS               dcvTrace          = ReddragonTrace;             // True=call trace macros, False= don't call trace macros      
    BoolS               drvTrace          = RFDumpTrace;                // True=setup driver debug tracing, False=turn off drive debug tracing
    BoolS               useAppsDlog       = UseAppsDlog;                // True=Use the Apps Datalogger, False= Use DCV Datalogger

    RFFunctions::Initialize( 
                        rfSysType,      // RF_SYSTEM_DRAGON, RF_SYSTEM_REDDRAGON, RF_SYSTEM_CARDINAL
                        initType,       // RF_INITIALIZE_FULL, RF_INITIALIZE_PARTIAL
                        inCalMode,      // True=CalMode, False=VerifyMode
                        nomCalFac,      // RF_NOMINAL_CAL_FACTOR_NONE ...
                        rfInitDelay,    // Delay after RFInitialize
                        dspTimeOut,     // 0.001 sec
                        resumeCal,      // True=resume current cal, False=start new cal
                        forceFullCal,   // True=FullCal, False=IncrementalCal
                        useServiceFFF,  // True=Use the ServiceFFF, False=Use DefaultFFF plus customerFFFs
                        useDefaultFFF,  // True=Use the DefaultFFF only, False=Use DefaultFFF plus customerFFFs
                        useIncrementalFFF,
                        doSerialMeasure, // True=Get one pin at a time from the CalObject, False=multiple pins        
                        expandedDatalog,// True=datalog supporting information, False=do not
                        dcvTrace,        // True=call trace macros, False= don't call trace macros      
                        drvTrace,       // True=setup driver debug tracing, False=turn off drive debug tracing
                        useAppsDlog
                      );

    //---------------
    // Open Loadboard
    //---------------

    BoolS openLB = true;
    RFFunctions::LoadboardOpen( openLB);


    //--------
    //Cal DSAs
    //---------
    FloatS nomTol = 10.0;  // default tolerance when not in xml file
    FloatS dummyLowLim = -99.0; // dummy limit not used
    FloatS dummyHiLim = +99.0; // dummy limit not used
    if( TaskIsInCalMode)
    { // Cal
        GetTaskLimits(StringS("CFPADeltaGainExpectTol_dB"), nomTol, dummyLowLim, dummyHiLim, nomTol, dummyLowLim, dummyHiLim);  
    }
    else
    { // Vrf
        nomTol = 1.0; // just here for completeness - DSA will be verified as part of Source Verify
    }

    // Arguments            
    UnsignedS startCode = StartDigipotCode;
    UnsignedS stopCode = StopDigipotCode;
    REDDRAGONFunctions::SourceCalDeltaDigPot(
                       startCode,           //Start Digipot code      
                       stopCode,            //Stop Digipot code
                       SRC_PA_REF_CODE,     //Reference code
                       GenOpt,              // In CalMode: 1 to Number of generator options, ignored in VrfMode
                       RF_SRC_PATH_1,       // In CalMode: RF_SRC_PATH_1..19 , ignored in VrfMode
                       ToneMode,            // 1=CW 1Tone or 2=2TONE
                       SelectedLevel,       // Source Level Number to perform DeltaPA
                       LevelBelowNomCal,    // test level below genLevel
                       true,                // true=AutoCalLoadboard false=ManualCalLoadboard(srcPins[0])
                       1.0,                 // Delay in seconds after loadboard connection
                       false,               // true skips the manual loadboard prompt to connect the power meter to srcPins[0]
                       false,               // true prompts using the LED and Pushbutton on the Loadboard, false prompts using the dataviewer
                       AdjacentPortsActive, // True=Active False=Disabled
                       MeterDelay,          //  Before Measurement
                       RF_DIG_PORT_PAIR,    // RF_LB_MTR, = PowerMeter, RF_DIG = Digitizer, RF_DET = Detector
                       1,                   // Number of Digitizer or Detector readings averaged
                       SelectedFreq,        // 0=Default=F1 else Fnum, from FFF
                       nomTol,              // Test Tolerance: Hilim = nomCodeVal + Tol, LoLim = nomCodeVal - Tol
                       EnablePlot,          // True=Plot
                       DoDDC
                       );

    TaskIncomplete = false;  // reset to false at the end of the task, when the task runs all the way through

    REDDRAGON_TRACE("REDDRAGONCalScalarSourceDeltaPA::DCVTaskExecute",  "EXIT")

    return;
}






// The parameter is commented out to avoid compiler warnings re: unused args.
void REDDRAGONCalScalarSourceDeltaPA::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
    REDDRAGON_TRACE("REDDRAGONCalScalarSourceDeltaPA::TaskCleanup", "ENTER")

    // Undo your hardware cleanup here. This function will be called in case of a user reset.

    REDDRAGON_TRACE("REDDRAGONCalScalarSourceDeltaPA::TaskCleanup", "EXIT")
}

void REDDRAGONCalScalarSourceDeltaPA::UpdateCharParams()         // Used to update Char parameters
{
    REDDRAGON_TRACE("REDDRAGONCalScalarSourceDeltaPA::UpdateCharParams", "ENTER")

    // This function is called when the characterization parameters are
    // modified and should be used to validate the input values for the
    // characterization parameters.
    // Populate Task Parameters from xml
    GET_TASK_PARAM_BOOL( AdjacentPortsActive, false)

    // Populate Characterization Parameters from the UI
    GET_CHAR_PARAM_INT( SelectedFreq, 0, 0, 999)
    GET_CHAR_PARAM_INT( SelectedLevel, 0, 0, SRC_PA_LVL_SZ)
    GET_CHAR_PARAM_INT( ToneMode, 1, 1, 2)  
    GET_CHAR_PARAM_INT( GenOpt, 1, 1, 2)  
    GET_CHAR_PARAM_FLOAT( LevelBelowNomCal, 0.0, -100.0, +100.0)
    GET_CHAR_PARAM_BOOL( EnablePlot, false)
    GET_CHAR_PARAM_INT( StartDigipotCode, IntS(SRC_PA_MIN_CODE), 0, IntS(SRC_PA_MAX_CODE))
    GET_CHAR_PARAM_INT( StopDigipotCode, IntS(SRC_PA_REF_CODE), 0, IntS(SRC_PA_MAX_CODE))
    GET_CHAR_PARAM_BOOL( EnableCalMode, true)
    GET_CHAR_PARAM_BOOL( DoDDC, true)
    GET_CHAR_PARAM_FLOAT( MeterDelay, 0.003, 0.0, +100.0)
    
    TaskIsInCalMode = EnableCalMode;
    
    REDDRAGON_TRACE("REDDRAGONCalScalarSourceDeltaPA::UpdateCharParams", "EXIT")
}


UDSTASK_CLASS(REDDRAGONCalScalarSourceDeltaPA)


/*
void REDDRAGONCalScalarSourceDeltaPA_VrfMode::InitParams()              // Used to initialize Task data
{
    REDDRAGON_TRACE("REDDRAGONCalScalarSource_VrfMode::InitParams", "ENTER")

    AddCharParameter("SelectedPort", "0 = All Ports, Num = PortNum", IntS(0));
    AddCharParameter("SelectedFreq", "0 = All Levels, Num = LevelNum", IntS(0));
    AddCharParameter("EnablePlot", "TRUE = Enable Execution and Plotting.", BoolS(false));
    AddCharParameter("LevelBelowNomCal", "Level in dB below the nominal Cal level", FloatS(1.0));
    AddCharParameter("DebugFreq", "Single Frequency in Hertz to replace the FFF frequencies", FloatS(0));
    AddCharParameter("NumDebugFreqs", "Num=10MHz + N between 10.75GHz to 14.75GHz, -1=5 diag freqs, -2=20 freqs.", IntS(0));

    REDDRAGON_TRACE("REDDRAGONCalScalarSource_VrfMode::InitParams", "EXIT")
}

UDSTASK_CLASS(REDDRAGONCalScalarSourceDeltaPA_VrfMode)
*/
