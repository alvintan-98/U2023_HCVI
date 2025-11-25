// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: Aug 16, 2016
// File: RAVENCalScalarSourceDeltaDSA.cpp
// Description: RAVEN DCV source file
//

//#include <math.h>
#include "RAVENScalarSourceDeltaDSA.h"
#include "RAVENCalTestIDRegistry.h"      // for localRegistry[]
#include <map>

#include "../../common/support/RFInitializeFunctions.h"
#include "../../common/support/RFLoadboardFunctions.h"
#include "../../common/support/RFCommonFunctions.h"
#include "../../common/support/RFSourceFunctions.h"
#include "../../common/support/RAVENSourceFunctions.h"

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


RAVENCalScalarSourceDeltaDSA::RAVENCalScalarSourceDeltaDSA()
{

}

void RAVENCalScalarSourceDeltaDSA::InitParams() {              // Used to initialize Task data
                                                       // characterization parameters added here.
    RAVEN_TRACE("RAVENCalScalarSourceDeltaDSA::InitParams", "ENTER")

    // characterization parameters added here.
    AddCharParameter("SelectedPort", "0 = All Ports, Num = PortNum", IntS(0));
    AddCharParameter("SelectedFreq", "0 = All Levels, Num = LevelNum", IntS(0));
    AddCharParameter("EnableMuxInDSA", "true=enable, false=disable", BoolS( true));
    AddCharParameter("EnablePortInDSA", "true=enable, false=disable", BoolS( true));
    AddCharParameter("EnablePortDutDSA", "true=enable, false=disable", BoolS( true));
    AddCharParameter("LevelBelowNomCal", "Level in dB below the nominal Cal level", FloatS(0.0));
    AddCharParameter("EnablePlot", "TRUE = Enable Execution and Plotting.", BoolS(false));
    AddCharParameter("DebugFreq", "Single Frequency in Hertz to replace the FFF frequencies", FloatS(0.0));
    AddCharParameter("NumDebugFreqs", "Splits Range 10.5GHz to 15.0GHz by Selected Num, -1=5 diag freqs, -2=21 freqs.", IntS(0));
    AddCharParameter("EnableCalMode", "True=CalMode, False=VerifyMode", BoolS( true));
    AddCharParameter("MeterTypeNum", "1=PowerMeter, 2=Digitizer, 3=Detector", IntS(1));

    RAVEN_TRACE("RAVENCalScalarSourceDeltaDSA::InitParams", "EXIT")
}

void RAVENCalScalarSourceDeltaDSA::TaskSetup() 
{                                                                     
    RAVEN_TRACE("RAVENCalScalarSourceDeltaDSA::TaskSetup", "ENTER")

    // Populate Characterization Parameters from the UI

    GetCharParameter ("SelectedPort", SelectedPort);
    GetTaskParameter("SelectedPort", SelectedPort, SelectedPort);  // override if in xml file
    if( SelectedPort<0  ) SelectedPort = 1;
    if( SelectedPort>16 ) SelectedPort = 16;
    if( RavenTrace || SelectedPort!=0) cout << "SelectedPort = " << SelectedPort <<  endl;
    RAVEN_TRACE("SelectedPort",  SelectedPort)

    GetCharParameter("EnableMuxInDSA", EnableMuxInDSA);
    RAVEN_TRACE("EnableMuxInDSA",  EnableMuxInDSA)
    if( EnableMuxInDSA == false) cout << "EnableMuxInDSA = " << EnableMuxInDSA <<  endl;

    GetCharParameter("EnablePortInDSA", EnablePortInDSA);
    RAVEN_TRACE("EnablePortInDSA",  EnablePortInDSA)
    if( EnablePortInDSA == false) cout << "EnablePortInDSA = " << EnablePortInDSA <<  endl;

    GetCharParameter("EnablePortDutDSA", EnablePortDutDSA);
    RAVEN_TRACE("EnablePortDutDSA",  EnablePortDutDSA)
    if( EnablePortDutDSA == false) cout << "EnablePortDutDSA = " << EnablePortDutDSA <<  endl;

    GetCharParameter ("SelectedFreq", SelectedFreq);
    GetTaskParameter("SelectedFreq", SelectedFreq, SelectedFreq);  // override if in xml file
    if( SelectedFreq<0 || SelectedFreq>41 ) SelectedFreq = 0;
    if( RavenTrace || SelectedFreq!=0) cout << "SelectedFreq = " << SelectedFreq <<  endl;
    RAVEN_TRACE("SelectedFreq",  SelectedFreq)

    GetCharParameter ("LevelBelowNomCal", LevelBelowNomCal);
    GetTaskParameter("LevelBelowNomCal", LevelBelowNomCal, LevelBelowNomCal);  // override if in xml file
    if( LevelBelowNomCal!=0.0  && LevelBelowNomCal!=1.0 ) cout << "LevelBelowNomCal = " << LevelBelowNomCal <<  endl;
    RAVEN_TRACE("LevelBelowNomCal",  LevelBelowNomCal)

    GetCharParameter("EnablePlot", EnablePlot);
    GetTaskParameter("EnablePlot", EnablePlot, EnablePlot);  // override if in xml file
    if(EnablePlot==true)
    {
        cout << "EnablePlot = " << EnablePlot << endl;
    }
    RAVEN_TRACE("EnablePlot",  EnablePlot)

    GetCharParameter ("DebugFreq", DebugFreq);
    GetTaskParameter("DebugFreq", DebugFreq, DebugFreq);  // override if in xml file
    if( RavenTrace || DebugFreq!=0.0) cout << "DebugFreq = " << DebugFreq <<  endl;

    GetCharParameter("NumDebugFreqs", NumDebugFreqs);
    GetTaskParameter("NumDebugFreqs", NumDebugFreqs, NumDebugFreqs);  // override if in xml file
    if( RavenTrace || NumDebugFreqs!=0) cout << "NumDebugFreqs = " << NumDebugFreqs <<  endl;
    RAVEN_TRACE("NumDebugFreqs",  NumDebugFreqs)

    GetCharParameter("EnableCalMode", EnableCalMode);
    GetTaskParameter("EnableCalMode", EnableCalMode, EnableCalMode);  // override if in xml file
    RAVEN_TRACE("EnableCalMode",  EnableCalMode)

    GetCharParameter ("MeterTypeNum", MeterTypeNum);
    GetTaskParameter("MeterTypeNum", MeterTypeNum, MeterTypeNum);  // override if in xml file
    if( MeterTypeNum<0 || MeterTypeNum>2 ) MeterTypeNum = 0;
    if( RavenTrace || MeterTypeNum!=1) cout << "MeterTypeNum = " << MeterTypeNum <<  endl;
    RAVEN_TRACE("MeterTypeNum",  MeterTypeNum)


    // Override TaskIsInCalMode
    TaskIsInCalMode = EnableCalMode;
    RAVEN_TRACE("TaskIsInCalMode",  TaskIsInCalMode)
    RAVEN_TRACE("TaskPass",  TaskPass)

    RAVEN_TRACE("RAVENCalScalarSourceDeltaDSA::TaskSetup", "EXIT")
}

void RAVENCalScalarSourceDeltaDSA::DCVTaskExecute()        // Used to execute a Task
{
    RAVEN_TRACE("RAVENCalScalarSourceDeltaDSA::DCVTaskExecute",  "ENTER") 


    //-----------
    // Initialize
    //-----------
    RFSystemS           rfSysType        = RF_SYSTEM_RAVEN;            // RF_SYSTEM_DRAGON, RF_SYSTEM_RAVEN, RF_SYSTEM_CARDINAL
    RFInitializeS       initType         = RF_INITIALIZE_FULL;         // RF_INITIALIZE_FULL, RF_INITIALIZE_PARTIAL
    BoolS               inCalMode        = true;                       // True=CalMode, False=VerifyMode
    RFNominalCalFactorS nomCalFac        = (RF_NOMINAL_CAL_FACTOR)( RF_SRC_OUT_DSA_REL_GAIN | RF_NOMINAL_CAL_FACTOR_ALL_MSR );    // RF_SRC_OUT_DSA_REL_GAIN to not use DSA cal factors 
    FloatS              rfInitDelay      = 1.0;                        // Delay after RFInitialize
    FloatS              dspTimeOut       = 5.0;                        // 0.001 sec
    BoolS               resumeCal        = ResumeCal;                  // True=resume current cal, False=start new cal
    BoolS               forceFullCal     = ForceFullCal;               // True=FullCal, False=IncrementalCal
    BoolS               useServiceFFF    = UseServiceFFF;              // True=Use the ServiceFFF, False=Use DefaultFFF plus customerFFFs
    BoolS               useDefaultFFF    = UseDefaultFFF;              // True=Use the DefaultFFF only, False=Use DefaultFFF plus customerFFFs
    BoolS               doSerialMeasure  = DoSerialMeasure;            // True=Get one pin at a time from the CalObject, False=multiple pins        
    BoolS               expandedDatalog  = ExpandedDatalog;            // True=datalog supporting information, False=do not
    BoolS               dcvTrace         = RavenTrace;                 // True=call trace macros, False= don't call trace macros      
    BoolS               drvTrace         = RFDumpTrace;                // True=setup driver debug tracing, False=turn off drive debug tracing
    BoolS               useAppsDlog      = false;                      // True=Use the Apps Datalogger, False= Use DCV Datalogger

    RFFunctions::Initialize( 
                        rfSysType,      // RF_SYSTEM_DRAGON, RF_SYSTEM_RAVEN, RF_SYSTEM_CARDINAL
                        initType,       // RF_INITIALIZE_FULL, RF_INITIALIZE_PARTIAL
                        inCalMode,      // True=CalMode, False=VerifyMode
                        nomCalFac,      // RF_SRC_OUT_DSA_REL_GAIN 
                        rfInitDelay,    // Delay after RFInitialize
                        dspTimeOut,     // 0.001 sec
                        resumeCal,      // True=resume current cal, False=start new cal
                        forceFullCal,   // True=FullCal, False=IncrementalCal
                        useServiceFFF,  // True=Use the ServiceFFF, False=Use DefaultFFF plus customerFFFs
                        useDefaultFFF,  // True=Use the DefaultFFF only, False=Use DefaultFFF plus customerFFFs
                        doSerialMeasure, // True=Get one pin at a time from the CalObject, False=multiple pins        
                        expandedDatalog,// True=datalog supporting information, False=do not
                        dcvTrace,        // True=call trace macros, False= don't call trace macros      
                        drvTrace,       // True=setup driver debug tracing, False=turn off drive debug tracing
                        useAppsDlog
                      );


    //---------------
    // Open Loadboard
    //---------------

    //BoolS openLB = true;
    //RFFunctions::LoadboardOpen( openLB);
    // Open the AutoCalLoadBoard for use if it is not open
    RAVEN_TRACE("AutoCalLbStatus=",  AutoCalLbStatus)
    if(AutoCalLbStatus != RF_AUTOCAL_OK)
    {
        RAVEN_TRACE("OpenAutoCalLoadBoard", "")
        if( !using_sim) AutoCalLbStatus = RF.OpenAutoCalLoadBoard();
        RAVEN_TRACE("AutoCalLbStatus", AutoCalLbStatus)       
    }
    if( (AutoCalLbStatus != RF_AUTOCAL_OK) && !using_sim ) 
        throw TaskIncompleteException("CalScaMsrIF Auto Cal Loadboard Not Open");


    //--------
    //Cal DSAs
    //---------
    FloatS nomTol = 10.0;  // default tolerance when not in xml file
    FloatS dummyLowLim = 0.0; // dummy limit not used
    FloatS dummyHiLim = 32.0; // dummy limit not used
    if( TaskIsInCalMode)
    { // Cal
        GetTaskLimits(StringS("CFPathDeltaGainExpectTol_dB"), nomTol, dummyLowLim, dummyHiLim, nomTol, dummyLowLim, dummyHiLim);  
    }
    else
    { // Vrf
        nomTol = 1.0; // just here for completeness - DSA will be verified as part of Source Verify
    }

    // Arguments
    BoolS  enabMDsaIn           = EnableMuxInDSA;
    BoolS  enabMDsaOut          = false; 
    BoolS  enabPDsaIn           = EnablePortInDSA; 
    BoolS  enabPDsaOut          = EnablePortDutDSA;
    UnsignedS numBits           = 8;   
    UnsignedS lsbBit            = 1;   
    UnsignedS genOpt            = 1;
    RFSrcPathS  srcPath         = RF_SRC_PATH_1;
    RFToneS rfTone              = RF_TONE_1;
    FloatS  genLevel            = +5.0;
    FloatS levelBelowNom        = 0.0;
    BoolS  useALB               = true; 
    FloatS lbDelay              = 1.0;  
    BoolS loop                  = false;  
    BoolS usePushBut            = false;         
    BoolS adjActive             = false;        
    FloatS meterDelay           = 0.003;        
    RFFunctionsMeterS meterType = ( (MeterTypeNum==1) ? RF_LB_MTR :(MeterTypeNum==2) ? RF_DIG : (MeterTypeNum==3) ? RF_DET : RF_LB_MTR  ); // TODO RF_DIG     
    UnsignedS meterAvgN         = 1;             

    RAVENFunctions::SourceCalDeltaDSAs(
                               enabMDsaIn,         // enable RF_MUXMOD_DSA_IN cal
                               enabMDsaOut,        // enable RF_MUXMOD_DSA_OUT cal
                               enabPDsaIn,         // enable RF_PORTMOD_DSA_IN cal
                               enabPDsaOut,        // enable RF_PORTMOD_DSA_OUT cal
                               lsbBit,             // 0=2^0=1, 1=2^1=2 all DSA codes calibrated but bit 0 is disabled
                               genOpt,             // 1 to Number of generator options
                               srcPath,            // RF_SRC_PATH_1..19 
                               rfTone,             // RF_TONE_1 or RF_TONE_2, but not RF_TONE_BOTH
                               genLevel,           // Source Level to perform DeltaDSA
                               levelBelowNom,      // test level below genLevel
                               useALB,             // true=AutoCalLoadboard false=ManualCalLoadboard(srcPins[0])
                               lbDelay,            // Delay in seconds after loadboard connection
                               loop,               // true skips the manual loadboard prompt to connect the power meter to srcPins[0]
                               usePushBut,         // true prompts using the LED and Pushbutton on the Loadboard, false prompts using the dataviewer
                               adjActive,          // True=Active False=Disabled
                               meterDelay,         // Before Measurement
                               meterType,          // RF_LB_MTR, = PowerMeter, RF_DIG = Digitizer, RF_DET = Detector
                               meterAvgN,          // Number of Digitizer or Detector readings averaged
                               SelectedPort,       // 0=All Pins from FFF
                               SelectedFreq,       // 0=Default=F1 else Fnum from FFF
                               nomTol,             // Test Tolerance: Hilim = step size +Tol, LoLim = step size -Tol
                               EnablePlot          // True=Plot
                               );

    TaskIncomplete = false;  // reset to false at the end of the task, when the task runs all the way through

    RAVEN_TRACE("RAVENCalScalarSourceDeltaDSA::DCVTaskExecute",  "EXIT")

    return;
}






// The parameter is commented out to avoid compiler warnings re: unused args.
void RAVENCalScalarSourceDeltaDSA::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
    RAVEN_TRACE("RAVENCalScalarSourceDeltaDSA::TaskCleanup", "ENTER")

    // Undo your hardware cleanup here. This function will be called in case of a user reset.

    RAVEN_TRACE("RAVENCalScalarSourceDeltaDSA::TaskCleanup", "EXIT")
}

void RAVENCalScalarSourceDeltaDSA::UpdateCharParams()         // Used to update Char parameters
{
    RAVEN_TRACE("RAVENCalScalarSourceDeltaDSA::UpdateCharParams", "ENTER")

    // This function is called when the characterization parameters are
    // modified and should be used to validate the input values for the
    // characterization parameters.

    RAVEN_TRACE("RAVENCalScalarSourceDeltaDSA::UpdateCharParams", "EXIT")
}


UDSTASK_CLASS(RAVENCalScalarSourceDeltaDSA)


void RAVENCalScalarSourceDeltaDSA_VrfMode::InitParams()              // Used to initialize Task data
{
    RAVEN_TRACE("RAVENCalScalarSource_VrfMode::InitParams", "ENTER")

    AddCharParameter("SelectedPort", "0 = All Ports, Num = PortNum", IntS(0));
    AddCharParameter("SelectedFreq", "0 = All Levels, Num = LevelNum", IntS(0));
    AddCharParameter("EnablePlot", "TRUE = Enable Execution and Plotting.", BoolS(false));
    AddCharParameter("LevelBelowNomCal", "Level in dB below the nominal Cal level", FloatS(1.0));
    AddCharParameter("DebugFreq", "Single Frequency in Hertz to replace the FFF frequencies", FloatS(0));
    AddCharParameter("NumDebugFreqs", "Splits Range 10.5GHz to 15.0GHz by Selected Num, -1=5 diag freqs, -2=21 freqs.", IntS(0));

    RAVEN_TRACE("RAVENCalScalarSource_VrfMode::InitParams", "EXIT")
}

UDSTASK_CLASS(RAVENCalScalarSourceDeltaDSA_VrfMode)
