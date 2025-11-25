// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: Aug 16, 2016
// File: RAVENBase.cpp
// Description: RAVEN DCV source file
//

#include "system/diag/SYSTEMDiag.h"
#include "support_lib/rf/rf_math.h"
#include <RunTimeData.hxx>        // to support SetupEntryObject()
#include "RAVENBase.h"
#include "include/dev/UTLRFDiagSupport.h"
#include "DiagCommonSupport.h"            // for WriteSVArray
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/InstrumentTable.h"
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/generic/InstrumentModule.h"
#define EXCLUDE_DATACORE
#include "AwgHsb/AwgHsb.h"
#include "DigHsb/DigHsb.h"
#include "InitTester.h"

#include "cosmos/cap/area/CapCommunicator.h"


using namespace LTXC;
using namespace Cosmos;
using namespace UDS;
using namespace DCV;
using namespace RAVEN;

BoolS gRAVENLimitFocusedFrequenciesTo6GHz; // used by ScalareSourceCalibration. done for expedience. should be refactored to eliminate global variable.

gFilterCombo gIFFilterArray[NUM_FILTER_COMBOS] =
{
    //    filter               minFreq   cutoffFreq  description             ResFreq loOffsetFreq digfilter   converters
    { RF_PORT_FILTER_LP_45MHZ,   100.0e3, 45.0e6,    "  45MHzLPF / BYPASS   ", 1.0e3, 1.101e6,    IF_DIG_BYPASS, IF_DIG_CONV_1    },
    { RF_PORT_FILTER_BYPASS,     100.0e3, 800.0e6,   "    BYPASS / BYPASS   ", 1.0e3, 1.101e6,    IF_DIG_BYPASS, IF_DIG_CONV_BOTH },
    { RF_PORT_FILTER_HP_180MHZ,  180.0e6, 800.0e6,   "  200MHzHPF / BYPASS  ", 1.0e3, 299.993e6,  IF_DIG_BYPASS, IF_DIG_CONV_2 },
    { RF_PORT_FILTER_BYPASS,     100.0e6, 200.0e6,   "   BYPASS / 150MHzBPF ", 1.0e3, 149.993e6,  IF_DIG_FLT_1,  IF_DIG_CONV_BOTH },  
    { RF_PORT_FILTER_HP_180MHZ,  200.0e6, 400.0e6,   " 200MHzHPF / 300MHzBPF ", 1.0e3, 299.993e6,  IF_DIG_FLT_2,  IF_DIG_CONV_2   },  
    { RF_PORT_FILTER_BYPASS,     200.0e6, 400.0e6,   "   BYPASS / 300MHzBPF ", 1.0e3, 299.993e6,  IF_DIG_FLT_2,  IF_DIG_CONV_2   }  
};

// Initiaize Static properties
RFAutoCalStatusS RAVENBase::AutoCalLbStatus = RF_AUTOCAL_NUM;  // no status
RAVEN_CAL_OBJECT* RAVENBase::pRAVENCalObj;
BoolS RAVENBase::CalObjStatus = false;
BoolS RAVENBase::FactoryMode = false;
BoolS RAVENBase::ExpandedDatalog = false;
BoolS RAVENBase::ResumeCal = false;
BoolS RAVENBase::ForceFullCal = true;
BoolS RAVENBase::DoSerialMeasure = false;
BoolS RAVENBase::AlwaysSaveCalFile = false;
BoolS RAVENBase::Enable_HIGH_SNR;
BoolS RAVENBase::RavenTrace = false;
BoolS RAVENBase::RFDumpTrace = false;
BoolS RAVENBase::TimeTrace = false;
BoolS RAVENBase::UniqueTestIDPerPort = false;
BoolS RAVENBase::TaskSetupPassed = true;             // assigned by RAVENSetupTask TRUE by default - TRUE = Task Setup passed.
BoolS RAVENBase::ContinueOnCheckSetupFail = false;   // TRUE = Continue Checker Tests on RAVENCheckSetup fail.
BoolS RAVENBase::IgnoreHSBCalibrationState = false;
BoolS RAVENBase::SWGsAreInstalled = false;

StringS RAVENBase::UserCalModeString = "FULL";
RFCalibrationScopeS RAVENBase::UserCalMode = RF_CALIBRATION_FULL_CAL;
StringS RAVENBase::EngineeringCalModeString = "PARALLEL";
RFEngineeringCalibrationModeS RAVENBase::EngineeringCalMode = RF_ENG_CAL_PARALLEL;
RFEngineeringCalibrationModeS RAVENBase::PreviousCalMode = RF_ENG_CAL_PARALLEL;


UnsignedS  RAVENBase::Override_DownConvertCaptureSize = 0;
FloatS RAVENBase::Override_DownConvertIfFreq = 0.0;
FloatS RAVENBase::Override_DownConvertSampleFreq = 0.0;
UnsignedS RAVENBase::Override_DownConvertNumUtps = 0;
UnsignedS RAVENBase::Override_DownConvertCapturesPerLoop = 0;
FloatS RAVENBase::Override_DownConvertLevelSettleTime = 0.0;
BoolS RAVENBase::DownConvertEnabled = false;

StringS RAVENBase::TesterNameString = "";
StringS RAVENBase::Brick1SnRevString = "";
StringS RAVENBase::Brick2SnRevString = "";
StringS RAVENBase::SystemIdentificationString = "";
StringS RAVENBase::SystemIdentificationStringNS = "";
StringS RAVENBase::TaskGroupStartTimeString = "";
StringS RAVENBase::SystemIdentificationWithTaskGroupStartTimeString = "";
StringS RAVENBase::SystemIdentificationWithTaskGroupStartTimeStringNS = "";

ArrayOfFloatS2D RAVENBase::ScalarSourceVerifyTolerance;
FloatS2D RAVENBase::ScalarMeasureVerifyTolerance;

BoolS RAVENBase::IsTesterSimulated = false;
BoolS RAVENBase::IsDMDx = false;
BoolS RAVENBase::IsDIGHB = false;
BoolS RAVENBase::EnableWriteTmpPlotFiles = true;
BoolS RAVENBase::EnableHBHS = false;        // Depends on IsDIGHB and EnableDIGHBStep3
BoolS RAVENBase::EnableDIGHBStep3 = true;

//TODO make these task parameters
FloatS RAVENBase::InitializeDelay = 2.0;    // After RF.Initialize()
FloatS RAVENBase::ALBNoiseOnOffDelay = 0.200; // After making ALB Noise ON/OFF connections
FloatS RAVENBase::ALBConnectDelay = 0.100;   // After making ALB port connections
FloatS RAVENBase::AdjPortDelay = 0.020;      // After making Adjacent Port change
FloatS RAVENBase::SourceDelay = 0.025; // TODO Temporary Joshua will fix in driver ...0.002;       // Measure After SetSource
FloatS RAVENBase::ReflectDelay = 0.000050;    // Measure After switching vector port reflection path
FloatS RAVENBase::DigitizerDelay = 0.030;    // Measure After Digitizer change
FloatS RAVENBase::FilterDelay = 0.010;       // Measure After IF Filter Path change

FloatS RAVENBase::NoiseDelay = 0.025;       // Measure After IF Filter Path change

FloatS RAVENBase::DetectorDelay = 0.050;     // Measure After Detector change
FloatS RAVENBase::FrequencyDelay = 0.025;    // Measure After Source frequency change
FloatS RAVENBase::DSADelay = 0.001;          // Measure After RF or IF DSA code change
FloatS RAVENBase::DigiPotDelay = 0.002;      //0.001  Changed by mcollins 20120503 due to failures on mx4  // Measure After RF PA DigiPot code change
FloatS RAVENBase::ExtSourceDelay = 0.030;    //0.030;    // Measure After External source level change
FloatS RAVENBase::ExtFrequencyDelay = 0.010; // Measure After External source frequency change
FloatS RAVENBase::ExtMeterDelay = 0.005;     // Measure After RF source level change to PowerMeter
FloatS RAVENBase::AwgDelay = 0.010;          // After Awg change
FloatS RAVENBase::MaxSourceLevel = +7.0;     // dB, Maximum Level to be sourced to avoid compression for Cal and Verify
FloatS RAVENBase::MeasureLevelBelowMax = 3.0; // DSL NOT USED FOR RAVEN, EACH CAL HAS ITS OWN    dB, Used by Scalar Measure RF, IF and IFFreq so that ScrRefTable levels are coordinated
FloatS RAVENBase::IFReferenceRFDiagnosticFrequency = 10.7e9; // RF frequency used to test IF and IFFreq

FloatS RAVENBase::DebugReadDelay = 0.0; // to be overriden by a charparam in Setup Task if used during debug ... delay added after Prepare

static double gScaSrcRefTable[REF_NUM_PORTS][REF_NUM_FREQS][REF_NUM_LEVELS]; // 32ports, 8000 freqs(1MHz increment), +23..-70dBm. Initialize in TaskGroupSetup

//min and max frequency for Raven instrument
double RAVENBase::minFrequency = 10.5e9;
double RAVENBase::maxFrequency = 15.0e9;
int RAVENBase::numFreqSteps = 4500; // (15.0-10.500)GHz/1MHz = 4500, 0=10.500GHz, 1=10.501GHz, etc, 4500=15.0GHz

FloatS RAVENBase::maxGeneratorLevel = 20.0;
FloatS RAVENBase::minGeneratorLevel = -100;
FloatS RAVENBase::offGeneratorFrequency = 10e6;
FloatS RAVENBase::offLOFrequency = 10e6;
FloatS RAVENBase::minLOLevel = -20.0;
FloatS RAVENBase::parkVaunixLevel = -39.0;
FloatS RAVENBase::parkVaunixFreq = 9.99e9;

float RAVENBase::SGSKernalVersion = 0.0;

//new Algorithm using 7Mhz diplexer 25Mhz Low pass filter etc
RF_FILTER_TYPE RAVENBase::NoiseFilterType = RF_FILTER_LOW_PASS;
FloatS RAVENBase::NoiseFiltervalue = 25e6;
FloatS RAVENBase::NoiseDiplexerValue = 7e6;
FloatS RAVENBase::NoiseDigHsbFilter = 21.0e6; //1e9;   //21.0e6;
FloatS RAVENBase::NoiseSampleRate = 24.576e6;
IntS RAVENBase::NoiseNumsamples = 4096;
FloatS RAVENBase::NoiseLOoffset = 4.998e6;
FloatS RAVENBase::NoiseStartFreq = 3e6;
FloatS RAVENBase::NoiseStopFreq = 6.996e6;


vector<int> RAVENBase::PrimeNums;




FloatM1D RAVENBase::receiveDSAValue(1, 0.0); //receive DSA value
FloatS RAVENBase::NoiseIFdsaValue = 0;       //IF DSA value
BoolS RAVENBase::NoiseGain1 = true;          //RF amplifier 1
BoolS RAVENBase::NoiseGain2 = true;          //RF amplifier 2
BoolS RAVENBase::LOLowFrequencyAmp = true;   //LO Low frequency amplifier tru < 3.4GHz


IntS RAVENBase::NoiseStartBin = MATH.Round(NoiseStartFreq / (NoiseSampleRate / NoiseNumsamples));
IntS RAVENBase::NoiseStopBin = MATH.Round(NoiseStopFreq / (NoiseSampleRate / NoiseNumsamples));
IntS RAVENBase::NoiseLObin = MATH.Round(NoiseLOoffset / (NoiseSampleRate / NoiseNumsamples));
FloatS RAVENBase::NoiseMeasureTime = 1.1 * NoiseNumsamples / NoiseSampleRate;




// Constructor
RAVENBase::RAVENBase()
{
    RAVEN_TRACE("RAVENBase::RAVENBase", "ENTER")

    pDatalogger = new UnisonDlog();
    pRAVENCalObj = (RAVEN_CAL_OBJECT*)RFDIAG.GetCalObject("RAVEN");
    RAVENDiagName = "";
    OpVarName = "";
    UseServiceFFF = false;
    UseDefaultFFF = false;
    DIGHSBsAreCalibrated = false;
    SWGsAreCalibrated = false;

    DownConvertTrigOutPins = "";
    DownConvertDigitizerPins = "";
    DownConvertSyncTableName = "";
    DownConvertSyncRef = "";
    DownConvertMsrPath = RF_RCV_PATH_UNKNOWN;
    DownConvertMsrPorts = "";
    DownConvertMsrLevel = 0.0;
    DownConvertFreq = 0.0;
    DownConvertLOOffset = 0.0;
    DownConvertIfFreq = 0.0;
    DownConvertSampleFreq = 0.0;
    DownConvertNumLoops = 0;
    DownConvertNumUtps = 0;
    DownConvertPath = RF_RCV_PATH_UNKNOWN;
    DownConvertCaptureTime = 0.0;
    DownConvertUtpTime = 0.0;
    DownConvertNumMsrPorts = 0;
    DownConvertNumCaptures = 0;
    DownConvertDigM = 0;
    DownConvertDigN = 0;

    // Mapp DCV Measure RF_MEAS_MODE enum to Driver RF Recieve Measure Path
    RavenRcvPaths[RF_MEAS_SCALAR_PATH1_LOWEST_LVL   ] = RF_RCV_PATH_1; 
    RavenRcvPaths[RF_MEAS_SCALAR_PATH2_LOW_LVL   ] = RF_RCV_PATH_2;
    RavenRcvPaths[RF_MEAS_SCALAR_PATH3_MID_LVL   ] = RF_RCV_PATH_3;
    RavenRcvPaths[RF_MEAS_SCALAR_PATH4_HIGH_LVL   ] = RF_RCV_PATH_4;
    RavenRcvPaths[RF_MEAS_SCALAR_PATH5_HIGHEST_LVL   ] = RF_RCV_PATH_5;
    RavenRcvPaths[RF_MEAS_REFLECTED_PATH1_HIGH_LVL] = RF_RCV_PATH_6;
    RavenRcvPaths[RF_MEAS_INCIDENT_PATH1_LOW_LVL ] = RF_RCV_PATH_7;
    RavenRcvPaths[RF_MEAS_INCIDENT_PATH2_MID_LVL ] = RF_RCV_PATH_8;
    RavenRcvPaths[RF_MEAS_INCIDENT_PATH3_HIGH_LVL ] = RF_RCV_PATH_9;

    RAVEN_TRACE("RAVENBase::RAVENBase", "EXIT")
}


//--------------------------------------------------------------------------------------------------------
// Destructor
RAVENBase::~RAVENBase()
{
    delete(pDatalogger);
}

//--------------------------------------------------------------------------------------------------------
BoolS RAVENBase::GetResumeCal()      // get Global Option: OpVar "ResumeCal"
{
    RAVEN_TRACE("RAVENBase::GetResumeCal ", "ENTER")

    BoolS rtnCalResume = ResumeCal; // initially defined statically as false

    if(!IsSequencerSMCPlus())
    {
        // using Optool
        StringS opvar = "ResumeCal";
        rtnCalResume = GetBoolOpVar(opvar);
    }
    else
    {
        // using SMCPlus
        try
        {
            LTXC::Cosmos::CapArea::Pointer capGuiOptionsArea(LTXC::Cosmos::CapArea::rootArea("DCV.GUIOPTIONS.INSTSPEC"));

            //Set instrument name
            string instrName("RAVEN");
            capGuiOptionsArea->setS("InstName", instrName);

            //Set parameter name
            string ParName = "ResumeCal";
            capGuiOptionsArea->setS("ParamName", ParName);

            // "ResumeCal" parameters type is 'Checkbox'(bool), so use getB()
            bool bValue;
            capGuiOptionsArea->getB("BoolVal", bValue);
            rtnCalResume = bValue;
            RAVEN_TRACE("RAVEN Instrument Specific Global Variable: ResumeCal ", rtnCalResume)
        }
        catch( Cosmos::RuntimeError& err )
        {
            cout << "RAVEN Instrument Specific Global Variable ResumeCal Error:" << endl << err.what() << endl << ", Defaulting to " << rtnCalResume << endl;
        }
        catch( ... )
        {
            cout << "RAVEN Instrument Specific Global Variable ResumeCal Error: Unknown error detected" << ", Defaulting to " << rtnCalResume << endl;
        }
    }

    RAVEN_TRACE("RAVENBase::GetResumeCal ", "EXIT")
    return( rtnCalResume );
} // GetResumeCal

//--------------------------------------------------------------------------------------------------------
BoolS RAVENBase::GetForceFullCal()   // get Global Option: OpVar "ForceFullCal"
{

    RAVEN_TRACE("RAVENBase::GetForceFullCal ", "ENTER")

    BoolS rtnForceFullCal = ForceFullCal; // initially defined statically as true

    if(!IsSequencerSMCPlus())
    {
        // using Optool
        StringS opvar = "IncrementalCal";
        rtnForceFullCal = !GetBoolOpVar(opvar);
    }
    else
    {
        // using SMCPlus
        try
        {
            LTXC::Cosmos::CapArea::Pointer capGuiOptionsArea(LTXC::Cosmos::CapArea::rootArea("DCV.GUIOPTIONS.INSTSPEC"));

            //Set instrument name
            string instrName("RAVEN");
            capGuiOptionsArea->setS("InstName", instrName);

            //Set parameter name
            string ParName = "IncrementalCal";
            capGuiOptionsArea->setS("ParamName", ParName);

            // "Incremental" parameters type is 'Checkbox'(bool), so use getB() - inverse of ForceFullCal
            bool bValue;
            capGuiOptionsArea->getB("BoolVal", bValue);
            rtnForceFullCal = !bValue;
            RAVEN_TRACE("RAVEN Instrument Specific Global Variable: ForceFullCal ", rtnForceFullCal)
        }
        catch( Cosmos::RuntimeError& err )
        {
            cout << "RAVEN Instrument Specific Global Variable ForceFullCal(!IncrementalCal) Error:" << endl << err.what() << endl << ", Defaulting to " << rtnForceFullCal << endl;
        }
        catch( ... )
        {
            cout << "RAVEN Instrument Specific Global Variable ForceFullCal(!IncrementalCal) Error: Unknown error detected" << ", Defaulting to " << rtnForceFullCal << endl;
        }
    }

    RAVEN_TRACE("RAVENBase::GetForceFullCal ", "EXIT")
    return( rtnForceFullCal );
} // GetForceFullCal

//--------------------------------------------------------------------------------------------------------
BoolS RAVENBase::GetExpandedDatalog()      // get Global Option:  "ExpandedDatalog"
{
    RAVEN_TRACE("RAVENBase::GetExpandedDatalog ", "ENTER")

    BoolS rtnExpandedDatalog = ExpandedDatalog; // initially defined statically as false

    if(!IsSequencerSMCPlus())
    {
        // using Optool
        StringS opvar = "ExpandedDatalog";
        rtnExpandedDatalog = GetBoolOpVar(opvar);
    }
    else
    {
        // using SMCPlus
        try
        {
            LTXC::Cosmos::CapArea::Pointer capGuiOptionsArea(LTXC::Cosmos::CapArea::rootArea("DCV.GUIOPTIONS.INSTSPEC"));

            //Set instrument name
            string instrName("RAVEN");
            capGuiOptionsArea->setS("InstName", instrName);

            //Set parameter name
            string ParName = "ExpandedDatalog";
            capGuiOptionsArea->setS("ParamName", ParName);

            // "ExpandedDatalog" parameters type is 'Checkbox'(bool), so use getB()
            bool bValue;
            capGuiOptionsArea->getB("BoolVal", bValue);
            rtnExpandedDatalog = bValue;
            RAVEN_TRACE("RAVEN Instrument Specific Global Variable: ExpandedDatalog ", rtnExpandedDatalog)
        }
        catch( Cosmos::RuntimeError& err )
        {
            cout << "RAVEN Instrument Specific Global Variable ExpandedDatalog Error:" << endl << err.what() << endl << ", Defaulting to " << rtnExpandedDatalog << endl;
        }
        catch( ... )
        {
            cout << "RAVEN Instrument Specific Global Variable ExpandedDatalog Error: Unknown error detected" << ", Defaulting to " << rtnExpandedDatalog << endl;
        }
    }

    RAVEN_TRACE("RAVENBase::GetExpandedDatalog ", "EXIT")
    return( rtnExpandedDatalog );
} // GetExpandedDatalog

//--------------------------------------------------------------------------------------------------------
BoolS RAVENBase::GetUseServiceFFF()      // get Global Option:  "UseServiceFFF"
{
    RAVEN_TRACE("RAVENBase::GetUseServiceFFF ", "ENTER")

    BoolS rtnUseServiceFFF = UseServiceFFF; // initially defined statically as false

    if(!IsSequencerSMCPlus())
    {
        // using Optool
        StringS opvar = "UseServiceFFF";
        rtnUseServiceFFF = GetBoolOpVar(opvar);
    }
    else
    {
        // using SMCPlus
        try
        {
            LTXC::Cosmos::CapArea::Pointer capGuiOptionsArea(LTXC::Cosmos::CapArea::rootArea("DCV.GUIOPTIONS.INSTSPEC"));

            //Set instrument name
            string instrName("RAVEN");
            capGuiOptionsArea->setS("InstName", instrName);

            //Set parameter name
            string ParName = "UseServiceFFF";
            capGuiOptionsArea->setS("ParamName", ParName);

            // "UseServiceFFF" parameters type is 'Checkbox'(bool), so use getB()
            bool bValue;
            capGuiOptionsArea->getB("BoolVal", bValue);
            rtnUseServiceFFF = bValue;
            RAVEN_TRACE("RAVEN Instrument Specific Global Variable: UseServiceFFF ", rtnUseServiceFFF)
        }
        catch( Cosmos::RuntimeError& err )
        {
            cout << "RAVEN Instrument Specific Global Variable UseServiceFFF Error:" << endl << err.what() << endl << ", Defaulting to " << rtnUseServiceFFF << endl;
        }
        catch( ... )
        {
            cout << "RAVEN Instrument Specific Global Variable UseServiceFFF Error: Unknown error detected" << ", Defaulting to " << rtnUseServiceFFF << endl;
        }
    }

    RAVEN_TRACE("RAVENBase::GetUseServiceFFF ", "EXIT")
    return( rtnUseServiceFFF );
} // GetUseServiceFFF

//--------------------------------------------------------------------------------------------------------
BoolS RAVENBase::GetUseDefaultFFF()      // get Global Option:  "UseDefaultFFF"
{
    RAVEN_TRACE("RAVENBase::GetUseDefaultFFF ", "ENTER")

    BoolS rtnUseDefaultFFF = UseDefaultFFF; // initially defined statically as false

    if(!IsSequencerSMCPlus())
    {
        // using Optool
        StringS opvar = "UseDefaultFFF";
        rtnUseDefaultFFF = GetBoolOpVar(opvar);
    }
    else
    {
        // using SMCPlus
        try
        {
            LTXC::Cosmos::CapArea::Pointer capGuiOptionsArea(LTXC::Cosmos::CapArea::rootArea("DCV.GUIOPTIONS.INSTSPEC"));

            //Set instrument name
            string instrName("RAVEN");
            capGuiOptionsArea->setS("InstName", instrName);

            //Set parameter name
            string ParName = "UseDefaultFFF";
            capGuiOptionsArea->setS("ParamName", ParName);

            // "UseDefaultFFF" parameters type is 'Checkbox'(bool), so use getB()
            bool bValue;
            capGuiOptionsArea->getB("BoolVal", bValue);
            rtnUseDefaultFFF = bValue;
            RAVEN_TRACE("RAVEN Instrument Specific Global Variable: UseDefaultFFF ", rtnUseDefaultFFF)
        }
        catch( Cosmos::RuntimeError& err )
        {
            cout << "RAVEN Instrument Specific Global Variable UseDefaultFFF Error:" << endl << err.what() << endl << ", Defaulting to " << rtnUseDefaultFFF << endl;
        }
        catch( ... )
        {
            cout << "RAVEN Instrument Specific Global Variable UseDefaultFFF Error: Unknown error detected" << ", Defaulting to " << rtnUseDefaultFFF << endl;
        }
    }

    RAVEN_TRACE("RAVENBase::GetUseDefaultFFF ", "EXIT")
    return( rtnUseDefaultFFF );
} // GetUseDefaultFFF

//--------------------------------------------------------------------------------------------------------
void RAVENBase::GetGlobalOptions()
{
    RAVEN_TRACE("RAVENBase::GetGlobalOptions ", "ENTER")

    if(using_sim)
    {
        cout << "USING SIMULATION " << endl;

        // Indicate whether the Target value will be datalogged instead of the Actual value ( Get DLogUseTargetInSim SMC+ Datalog Preferences )
        if(RavenTrace)
        {
            try
            {
                LTXC::Cosmos::CapArea::Pointer capDatalogArea(LTXC::Cosmos::CapArea::rootArea("DCV.GUIOPTIONS.PREFERENCES"));
                cout << " RAVENBase CAP created: capDatalogArea = " << capDatalogArea->getAreaName().c_str() << std::endl;
                cout << "RAVENBase CAP HELP: " << capDatalogArea->help("") << endl;

                // "Datalog target value when simulating" boolean preference
                bool dLogUseTargetInSim;
                capDatalogArea->getB("DLogUseTargetInSim", dLogUseTargetInSim);
                cout << "capDatalogArea->getB(\"DLogUseTargetInSim\", " << dLogUseTargetInSim  << ")" << endl;
            }
            catch( Cosmos::RuntimeError& err )
            {
                cout << "CAP Error: DCV.GUIOPTIONS.PREFERENCES.DLogUseTargetInSim: " << std::endl << err.what() << std::endl << std::endl;
            }
            catch( ... )
            {
                cout << "CAP Error: DCV.GUIOPTIONS.PREFERENCES.DLogUseTargetInSim: Unknown error detected." << std::endl;
            }
        }
    }

    FactoryMode  = GetFactoryMode();
    ResumeCal    = GetResumeCal();
    ForceFullCal = GetForceFullCal();
    ExpandedDatalog = GetExpandedDatalog();
    UseServiceFFF = GetUseServiceFFF();
    UseDefaultFFF = GetUseDefaultFFF();
    if(UseServiceFFF || UseDefaultFFF) ForceFullCal = false;  // must have an existing RAVENCalibration file in incremental mode
    if(RavenTrace || UseServiceFFF || UseDefaultFFF)
    {
        cout << "FactoryMode = " << FactoryMode <<  endl;
        cout << "ResumeCal = " << ResumeCal <<  endl;
        cout << "ForceFullCal = " << ForceFullCal <<  endl;
        cout << "ExpandedDatalog = " << ExpandedDatalog <<  endl;
        cout << "UseServiceFFF = " << UseServiceFFF <<  endl;
        cout << "UseDefaultFFF = " << UseDefaultFFF <<  endl;
    }

    RAVEN_TRACE("RAVENBase::GetGlobalOptions ", "EXIT")

} // GetGlobalOptions()

//--------------------------------------------------------------------------------------------------------
void RAVENBase::ClearScaSrcRefTable()
{
    for( int p = 0; p < REF_NUM_PORTS; p++ ) for( int f = 0; f < REF_NUM_FREQS; f++ ) for( int l = 0; l < REF_NUM_LEVELS; l++ ) gScaSrcRefTable[p][f][l] = 9999.0;

} // ClearScaSrcRefTable

//--------------------------------------------------------------------------------------------------------
void RAVENBase::DumpScaSrcRefTable()
{
    StringS fileName = "/tmp/ScaSrcRefTable.txt";
    DumpScaSrcRefTable(fileName);
}

//--------------------------------------------------------------------------------------------------------
void RAVENBase::DumpScaSrcRefTable(StringS& fileName)
{
    ofstream ofs;
    ofs.open(fileName.GetText());

    ofs << "portNum\tfreqNum\tlevelNum\tvalue" << endl;
    for( int p = 0; p < REF_NUM_PORTS; p++ )
    {
        for( int f = 0; f < REF_NUM_FREQS; f++ )
        {
            for( int l = 0; l < REF_NUM_LEVELS; l++ )
            {
                double v = GetScaSrcRefTable(p + 1, f + 1, -(l - 23));
                // do not print non-values
                if(v < 9000.0)
                {
                    // print the values that have been saved
                    ofs << p + 1 << "\t" << f + 1 << "\t" << -(l - 23) << "\t" << v << endl;
                }
            }
            // ofs << endl;
        }
        // ofs << endl;
    }
    ofs.close();
} // DumpScaSrcRefTable

//--------------------------------------------------------------------------------------------------------
void RAVENBase::SetScaSrcRefTable(unsigned int srcPortNum, unsigned int mHzNum, int levelNum, double refval)
{
    unsigned int srcPortIndex = srcPortNum - 1;
    unsigned int mHzIndex = mHzNum - 1;
    unsigned int lvlIndex = (unsigned int)(-(levelNum - 23));

    // protect against array out of bounds
    if(srcPortIndex < 0 || srcPortIndex > (REF_NUM_PORTS - 1)) srcPortIndex = 0;
    if(mHzIndex < 0 || mHzIndex > 4500) mHzIndex = 0;
    if(lvlIndex < 0 || lvlIndex > (REF_NUM_FREQS - 1)) lvlIndex = 0;

    gScaSrcRefTable[srcPortIndex][mHzIndex][lvlIndex] = refval;

} // SetScaSrcRefTable

//--------------------------------------------------------------------------------------------------------
double RAVENBase::GetScaSrcRefTable(unsigned int srcPortNum, unsigned int mHzNum, int levelNum)
{
    double rtnval = 0.0;

    unsigned int srcPortIndex = srcPortNum - 1;
    unsigned int mHzIndex = mHzNum - 1;
    unsigned int lvlIndex = (unsigned int)(-(levelNum - 23));

    // protect against array out of bounds
    if(srcPortIndex < 0 || srcPortIndex > (REF_NUM_PORTS - 1)) srcPortIndex = 0;
    if(mHzIndex < 0 || mHzIndex > 4500) mHzIndex = 0;
    if(lvlIndex < 0 || lvlIndex > (REF_NUM_FREQS - 1)) lvlIndex = 0;

    rtnval = gScaSrcRefTable[srcPortIndex][mHzIndex][lvlIndex];

    return( rtnval );
} // GetScaSrcRefTable

//--------------------------------------------------------------------------------------------------------
void RAVENBase::MeasureSrcRefLevels(RF_MEAS_MODE rfMeasMode, FloatS& msrLevelBelowMax, bool vrfmode, bool useDigCorrection, int SelectedMsrPort, int SelectedFreq, bool doIFRefRFDiagFreqOnly, bool usingDet)
{
    RAVEN_TRACE("RAVENBase::MeasureSrcRefLevels()", "ENTER")
    RAVEN_TRACE("rfMeasMode", rfMeasMode)
    RAVEN_TRACE("msrLevelBelowMax", msrLevelBelowMax)
    RAVEN_TRACE("useDigCorrection", useDigCorrection)

    ClearScaSrcRefTable();

    // Determine Source Ports and Frequencies from the CalObject
    RFCalPortFreqList *pCalList;

    // always measure with a buddy port
    RAVEN_TRACE("GetPortList(RF_SETUP_MEASURE, RF_AUTOCAL_THRU_10DB, RF_FREQUENCY_LIST_PER_PORT_GROUP, NULL);", "CALL")
    pCalList = pRAVENCalObj->GetPortList(RF_MEASURE, RF_AUTOCAL_THRU_10DB, RF_FREQUENCY_LIST_PER_PORT_GROUP, NULL);

    // Make sure CalList is not empty
    UnsignedS numPinSets = pCalList->size();
    RAVEN_TRACE("numPinSets", numPinSets)
    if(numPinSets < 1) throw TaskIncompleteException("MeasureSrcRefLevels Port List Has No Ports");

    // Open the AutoCalLoadBoard for use if it is not open
    RAVEN_TRACE(AutoCalLbStatus, AutoCalLbStatus)
    if(AutoCalLbStatus != RF_AUTOCAL_OK && !using_sim) 
        throw TaskIncompleteException("MeasureSrcRefLevels Auto Cal Loadboard Not Open");

    // SPR175917 // Set RF Hardware to a know default condition
    // SPR175917 ResetMuxesAndPorts();

    // Loop through list of Ports
    RAVEN_TRACE("-------------------------------Loop Through the Ports----------------------- ", "CALL")
    unsigned int portsIndex = 0;
    for( RFCalPortFreqList::iterator calListIter = pCalList->begin();
         calListIter != pCalList->end();
         calListIter++, portsIndex++ )
    {
        ////////////////////////////////////////////////////////////////////
        // Get Ports and Frequencies
        ////////////////////////////////////////////////////////////////////
        TestFreqPortStructure calStruct = (*calListIter);
        PinML msrPorts = calStruct.Ports;
        PinML srcPorts = calStruct.PairedPort;
        if( (rfMeasMode==RF_MEAS_INCIDENT_PATH3_HIGH_LVL) || (rfMeasMode==RF_MEAS_INCIDENT_PATH2_MID_LVL) || (rfMeasMode==RF_MEAS_INCIDENT_PATH1_LOW_LVL) )
        {
            msrPorts = calStruct.PairedPort;
            srcPorts = calStruct.Ports;  //CHECK
        }
        RAVEN_TRACE("msrPorts", msrPorts)
        RAVEN_TRACE("srcPorts", srcPorts)

        FloatM1D msrFreqsM1D = calStruct.FrequencyList;
        RAVEN_TRACE("msrFreqsM1D", msrFreqsM1D)

        int numFreqs = msrFreqsM1D.GetSize();
        RAVEN_TRACE("numFreqs", numFreqs)

        UnsignedS numMsrPorts = msrPorts.GetNumPins();
        RAVEN_TRACE("numMsrPorts", numMsrPorts)

        UnsignedS numSrcPorts = srcPorts.GetNumPins();
        RAVEN_TRACE("numSrcPorts", numSrcPorts)

        ////////////////////////////////////////////////////////////////////
        // When doing for IF or IFFreq, limit frequency list to just one freq.
        ////////////////////////////////////////////////////////////////////
        if(doIFRefRFDiagFreqOnly)
        {
            msrFreqsM1D.Resize(1);
            numFreqs = msrFreqsM1D.GetSize(); // 1
            msrFreqsM1D.SetValue(0, FloatM(IFReferenceRFDiagnosticFrequency));
        }

        ////////////////////////////////////////////////////////////////////
        // Allow for selecting an individual ports (skip non-selected port)
        ////////////////////////////////////////////////////////////////////
        PinM msrPort1 = msrPorts[0];
        RAVEN_TRACE("msrPort1", msrPort1)
        PinM msrPort2 = msrPorts[0];
        RAVEN_TRACE("msrPort2", msrPort2)
        if(numMsrPorts > 1) msrPort2 = msrPorts[1];
        IntS Port1NumI = IntS(GetChanFromPinM(msrPort1));
        IntS Port2NumI = IntS(GetChanFromPinM(msrPort2));
        RAVEN_TRACE("SelectedMsrPort", SelectedMsrPort)
        bool isSelectedPort = (SelectedMsrPort == GetChanFromPinM(msrPort1) || SelectedMsrPort == GetChanFromPinM(msrPort2));
        RAVEN_TRACE("isSelectedPort", isSelectedPort)

        if(SelectedMsrPort != 0  && !isSelectedPort)
        {
            cout << "Skipping Measuring Corrected ScaSrcRef for Non-Selected MsrPorts " << msrPorts << endl;
            continue;
        }

        ////////////////////////////////////////////////////////////////////
        // Define Setup
        ////////////////////////////////////////////////////////////////////
        RAVEN_TRACE("---------------- srcPorts", srcPorts)

        if( !using_sim)RF.DefineSetup("ScaSrcRefSetup", srcPorts, RF_SOURCE_CW);
        if( !using_sim)RF.DefineSetup("ScaSrcRefSetup", msrPorts, RF_MEASURE);
        if( !using_sim)RF.ResolveSetup("ScaSrcRefSetup");
        if( !using_sim && RFDIAG.GetSetupResolved()==false)      //if valid digitizer
            throw TaskIncompleteException("MeasureSrcRefLevels Setup is invalid");

        ////////////////////////////////////////////////////////////////////
        // Determine the Source Ref Level over Frequency from the Driver
        ////////////////////////////////////////////////////////////////////
        RAVEN_TRACE("*******************Determine the Source Ref Levels over Frequency from the Driver", "NEXT")

        const int numScaMsrLevels = 1;
        RAVEN_TRACE("numScaMsrLevels", numScaMsrLevels)

        MsrRefLevelsS2D.Resize(numScaMsrLevels, numFreqs, 0.0, SV_CONTENT_LOSE);
        MaxMsrRefLevelsS2D.Resize(numScaMsrLevels, numFreqs, 0.0, SV_CONTENT_LOSE);
        SrcRefLevelsS2D.Resize(numScaMsrLevels, numFreqs, 0.0, SV_CONTENT_LOSE);


        double maxSourceLevel = MaxSourceLevel; // MaxSourceLevel is a static class value = 10.0;
        double nomThruLB = -10.0; 
        if( (rfMeasMode==RF_MEAS_INCIDENT_PATH3_HIGH_LVL) || (rfMeasMode==RF_MEAS_INCIDENT_PATH2_MID_LVL) || (rfMeasMode==RF_MEAS_INCIDENT_PATH1_LOW_LVL) )
        {
           nomThruLB = 0.0;  // CHECK
        }
        double refLevel1 = -10.0; 

        RAVEN_TRACE("numFreqs", numFreqs)
        RAVEN_TRACE("msrFreqsM1D", numFreqs)
        RAVEN_TRACE("maxSourceLevel", maxSourceLevel)
        RAVEN_TRACE("nomThruLB", nomThruLB)
        RAVEN_TRACE("msrLevelBelowMax", msrLevelBelowMax)
        RAVEN_TRACE("refLevel1", refLevel1)

        RF_RCV_PATH path = RavenRcvPaths[rfMeasMode];
        RAVEN_TRACE("path", path)

        int pathIndex = 0; // TODO: remove
        RAVEN_TRACE("pathIndex", pathIndex) 

        FloatS freqS;
        for( int freqIndex = 0; freqIndex < numFreqs; freqIndex++ )
        {
            RAVEN_TRACE("freqIndex", freqIndex)

            freqS = msrFreqsM1D[SITE_1][freqIndex];
            RAVEN_TRACE("freqS", freqS)

            //RAVEN_TRACE("RFDIAG.GetMeasureMaxLevel(path, freqS);", "CALL")
            //MaxMsrRefLevelsS2D[pathIndex][freqIndex] = RFDIAG.GetMeasureMaxLevel(path, freqS, false, vrfmode); // TODO: call driver when fixed
            RAVEN_TRACE("GetMeasureMaxLevel(path, freqS, false, vrfmode);", "CALL")                              // TODO: call driver when fixed
            MaxMsrRefLevelsS2D[pathIndex][freqIndex] = GetMeasureMaxLevel(path, freqS, usingDet, vrfmode);     // TODO: call driver when fixed

            MsrRefLevelsS2D[pathIndex][freqIndex] = MaxMsrRefLevelsS2D[pathIndex][freqIndex] - msrLevelBelowMax;
            RAVEN_TRACE("MsrRefLevelsS2D[pathIndex][freqIndex]", MsrRefLevelsS2D[pathIndex][freqIndex])

            SrcRefLevelsS2D[pathIndex][freqIndex] = MsrRefLevelsS2D[pathIndex][freqIndex] - nomThruLB; // TODO: PROVE
            RAVEN_TRACE("SrcRefLevelsS2D[pathIndex][freqIndex]", SrcRefLevelsS2D[pathIndex][freqIndex])

            if(SrcRefLevelsS2D[pathIndex][freqIndex] > maxSourceLevel) SrcRefLevelsS2D[pathIndex][freqIndex] = maxSourceLevel;
            if(ExpandedDatalog) cout << "SrcRefLevelsS2D[" << pathIndex << "][" << freqIndex << "] =" << SrcRefLevelsS2D[pathIndex][freqIndex] << endl;
        }

        if(RFDumpTrace) for( UnsignedS brickNum = 1; brickNum <= RFDIAG.GetNumBricks(); ++brickNum ) RFDIAG.Dump(brickNum);

        ////////////////////////////////////////////////////////////////////
        // Make Power Sensor Readings
        ////////////////////////////////////////////////////////////////////
        RAVEN_TRACE("*******************Make Power Sensor Readings", "")
        FloatM1D srcRefLevel1M1D(numSrcPorts, refLevel1);

        ArrayOfFloatM1D psRdgArrayM1D(numFreqs);
        FloatM1D psRdgM1D(numSrcPorts);
        FloatM1D simDataM1D(numSrcPorts, refLevel1);

        if( !using_sim) RF.ConnectAutoCalLoadBoard(srcPorts, RF_AUTOCAL_POWER_SENSOR);
        TIME.Wait(ALBConnectDelay);

        FloatM1D freqM1D(numSrcPorts, RAVENBase::minFrequency);
        FloatM1D levelM1D(numSrcPorts, 0.0);
        if( useDigCorrection)
        {
            for( unsigned int fIndex = 0; fIndex < numFreqs; fIndex++ )
            {
                // allow for selecting an individual frequency (skip non-selected frequency numbers)
                bool isSelectedFreq = SelectedFreq == IntS((int)fIndex+1);
                RAVEN_TRACE("isSelectedFreq",  isSelectedFreq)
                if(SelectedFreq != 0  && !isSelectedFreq)
                {
                    RAVEN_TRACE("Skipping Freq",  fIndex+1)
                    continue;
                }

                freqM1D = msrFreqsM1D[SITE_1][fIndex];
                levelM1D = SrcRefLevelsS2D[0][fIndex]; // pathIndex=0
                
                RAVEN_TRACE("RF.SetSource(srcPorts, srcRefLevel1M1D, freqM1D);",  "CALL")
                if( !using_sim) RF.SetSource(srcPorts, srcRefLevel1M1D, freqM1D);

                TIME.Wait((fIndex == 0) ? SourceDelay : FrequencyDelay);

                RAVEN_TRACE("RF.MeasureAutoCalLoadBoardPower(srcPorts, levelM1D, freqM1D, psRdgM1D, simDataM1D);",  "CALL")
                if( !using_sim) 
                {
                    RF.MeasureAutoCalLoadBoardPower(srcPorts, levelM1D, freqM1D, psRdgM1D, simDataM1D);   //levelS is adjusted to take into account attenuator and filter in line with source
                    if( (psRdgM1D[SITE_1][0]>refLevel1+0.5) || (psRdgM1D[SITE_1][0]<refLevel1-0.5))
                    {
                        // try repeating 
                        RAVEN_TRACE("psRdgM1D outside +/-0.5dB of expected reference level",  psRdgM1D)
                        RAVEN_TRACE("RF.MeasureAutoCalLoadBoardPower(srcPorts, levelM1D, freqM1D, psRdgM1D, simDataM1D);",  "2nd CALL")
                        RF.MeasureAutoCalLoadBoardPower(srcPorts, levelM1D, freqM1D, psRdgM1D, simDataM1D);   //levelS is adjusted to take into account attenuator and filter in line with source
                        if( (psRdgM1D[SITE_1][0]>refLevel1+1.0) || (psRdgM1D[SITE_1][0]<refLevel1-1.0))
                        {   
                            cout << "WARNING: PowerSensor Accuracy Transfer Source Reference Level " << psRdgM1D[SITE_1][0] << "dBm is out of Specification " <<  refLevel1 << "dBm by more than +/- 1.0dB at " << freqM1D[SITE_1][0] << "Hz" << endl;
                        }
                    }
                }
                else
                {
                    psRdgM1D = srcRefLevel1M1D;
                }
                RAVEN_TRACE("psRdgM1D",  psRdgM1D)
                psRdgArrayM1D[fIndex] = psRdgM1D;
                if(ExpandedDatalog)  cout << " psRdgArrayM1D[" << fIndex << "] = " << psRdgArrayM1D[fIndex] << endl;
            }
        } // if( useDigCorrection)

        ////////////////////////////////////////////////////////////////////////////////
        // Make Digitizer Measurements and calculate Digitizer Offset from Power Sensor
        ////////////////////////////////////////////////////////////////////////////////
        RAVEN_TRACE("*******************Setup for Digitizer Measurements", "")
        //  FloatS samplingWaitS;
        if(useDigCorrection)
        {
            if( !using_sim) RF.ConnectAutoCalLoadBoard(srcPorts, msrPorts, RF_AUTOCAL_THRU_10DB); //RF_AUTOCAL_THRU);
            UnsignedS digNumSamplesU = 204800;
            FloatS digSampleRateS = 204.8e6;
            UnsignedS numDigAvgU = 32;

            if (SrcRefLevelsS2D[0][0] < -35) 
               numDigAvgU = 256;

            //  samplingWaitS = 1.1 * digNumSamplesU * numDigAvgU/digSampleRateS; //wait for sampling to complete
            if( !using_sim) RF.SetDigitizer(msrPorts, digSampleRateS, digNumSamplesU, 50e6, RF_HIGH_PRECISION, numDigAvgU, RF_AVERAGE_UTP, 1, false);
            if( !using_sim) RF.Prepare();

            TIME.Wait(ALBConnectDelay);
        } // if(useDigCorrection)

        RAVEN_TRACE("*******************Digitizer Correlated Readings", "NEXT")

        FloatM1D maxMsrLevelM1D(numSrcPorts, MaxMsrRefLevelsS2D[0][0]);
        FloatM1D nomLOOffsetM1D(numSrcPorts, 1.101e6);
        double nomLOOffset = 1.101e6;
        FloatM1D filterFreqM1D(numSrcPorts, 1.0e6);
        FloatM1D diplexFreqM1D(numSrcPorts, 7.0e6);
        FloatM1D simM1D(numSrcPorts, 0.0);

        RF_RCV_PATH msrPath1 = RF_RCV_PATH_4;
        RF_RCV_PATH msrPath2 =  RF_RCV_PATH_4; // not used on raven
        RF_RCV_PATH msrPath3 =  RF_RCV_PATH_4; // not used on raven

        RFMeasureModeS rfSetMeasMode =  RF_SCALAR;

        ArrayOfFloatM1D digOffsetArrayM1D(numFreqs);
        FloatM1D digPwrRdgM1D(numSrcPorts, 0.0);

        RAVEN_TRACE("SelectedFreq",  SelectedFreq)
        for( unsigned int fIndex = 0; fIndex < numFreqs; fIndex++ )
        { 
            RAVEN_TRACE("fIndex",  fIndex)

            // allow for selecting an individual frequency (skip non-selected frequency numbers)
            bool isSelectedFreq = SelectedFreq == IntS((int)fIndex+1);
            RAVEN_TRACE("isSelectedFreq",  isSelectedFreq)
            if(SelectedFreq != 0  && !isSelectedFreq)
            {
                RAVEN_TRACE("Skipping Freq",  fIndex+1)
                continue;
            }

            RAVEN_TRACE("--------------------------- fIndex", fIndex)

            FloatM1D level2Path2DigCorrectionM1D;
            FloatM1D level3Path3DigCorrectionM1D;

            freqM1D = msrFreqsM1D[SITE_1][fIndex];
            freqS = msrFreqsM1D[SITE_1][fIndex];
            RAVEN_TRACE("freqS", freqS)
            unsigned int mHzNum = static_cast<unsigned int>(static_cast<int>( (freqS - RAVENBase::minFrequency) / 1.0e6 ));
            RAVEN_TRACE("mHzNum", mHzNum)
            if(useDigCorrection)
            {

                //////////////////////////
                // Level1 Path1 Correction
                //////////////////////////
                if(ExpandedDatalog) cout << endl <<  "*******************Level1 Path1 Correction" << endl;
                RAVEN_TRACE("srcPorts", srcPorts)
                RAVEN_TRACE("srcRefLevel1M1D", srcRefLevel1M1D)
                RAVEN_TRACE("freqM1D", freqM1D)
                RAVEN_TRACE("RF.SetSource(srcPorts, srcRefLevel1M1D, freqM1D);","CALL")        //// already at level 1
                if( !using_sim) RF.SetSource(srcPorts, srcRefLevel1M1D, freqM1D);

                maxMsrLevelM1D = MaxMsrRefLevelsS2D[0][fIndex];
                RAVEN_TRACE("maxMsrLevelM1D", maxMsrLevelM1D)
                RAVEN_TRACE("freqM1D", freqM1D)
                RAVEN_TRACE("nomLOOffset", nomLOOffset)

                RAVEN_TRACE(" RFDIAG.SetMeasureUser(msrPorts, msrPath1, rfSetMeasMode, maxMsrLevelM1D, freqM1D[SITE_1][0], nomLOOffset, RF_FILTER_LOW_PASS, 45.0e6, UTL_VOID, RF_IF_PATH_GAIN);", "CALL")
                if( !using_sim) RFDIAG.SetMeasureUser(msrPorts, msrPath1, rfSetMeasMode, maxMsrLevelM1D[0], freqM1D[SITE_1][0], nomLOOffset, RF_FILTER_LOW_PASS, 45.0e6, UTL_VOID, RF_IF_PATH_GAIN);

                // Set the dsa attenuation (DSA will be always set to 0dB by SetMeasureUser)
                double dsaAtten = (double)(RF_DSA_25_00_dB - RF_DSA_0_00_dB) / 4.0;
                RF_PORT_FILTER ifFilter = RF_PORT_FILTER_LP_45MHZ;
                RF_BRICK brick = RF_BRICK_NONE;
                RF_MODULE module = RF_MODULE_NONE;
                GetBrickAndModule(msrPorts[0], brick, module);
                RAVEN_TRACE("brick",  brick)
                RAVEN_TRACE("module",  module)
                RAVEN_TRACE("dsaAtten",  dsaAtten)
                RAVEN_TRACE("ifFilter",  ifFilter)
                RAVEN_TRACE("RFDIAG.SetPortRcvIF(brick, module, UTL_VOID, dsaAtten, ifFilter);",  "CALL")
                if( !using_sim) RFDIAG.SetPortRcvIF(brick, module, UTL_VOID, dsaAtten, ifFilter);

                if(RFDumpTrace)
                {
                    int numBricks = RFDIAG.GetNumBricks();
                    cout << "@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@" << endl;
                    for( UnsignedS brickNum = 1, ravenBrick = 3 - numBricks; brickNum <= numBricks; ++brickNum, ++ravenBrick ) RFDIAG.Dump(ravenBrick);
                    cout << "@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@" << endl << endl;
                }


///////
                TIME.Wait((fIndex == 0) ? 10 * SourceDelay : SourceDelay);

                // Add Read Delay specified in Setup task, zero otherwise
                DoDebugReadDelay();

                if( !using_sim) RF.StartMeasure(msrPorts);
                // TIME.Wait(samplingWaitS);

                RAVEN_TRACE("RF.ReadPower(msrPorts, digPwrRdgM1D, simM1D);", "CALL")
                RAVEN_TRACE("digPwrRdgM1D", digPwrRdgM1D)
                RAVEN_TRACE("srcRefLevel1M1D", srcRefLevel1M1D)
                if( !using_sim) 
                {
                    RF.ReadPower(msrPorts, digPwrRdgM1D, srcRefLevel1M1D);
                }
                else
                {
                    digPwrRdgM1D = srcRefLevel1M1D;
                }
                if(ExpandedDatalog) cout << "srcRefLevel1M1D " << srcRefLevel1M1D  << ", " << msrPath1 << ", digPwrRdgM1D=" << digPwrRdgM1D  << "\t  freqM1D=" << freqM1D << "Hz" << endl;

                RAVEN_TRACE("digPwrRdgM1D", digPwrRdgM1D)
                RAVEN_TRACE("psRdgArrayM1D[fIndex]", psRdgArrayM1D[fIndex])
                if( !using_sim)
                {
                    digOffsetArrayM1D[fIndex] = digPwrRdgM1D - psRdgArrayM1D[fIndex];
                }
                else
                {
                    FloatS1D zeroS1D(numMsrPorts,0.0);
                    digOffsetArrayM1D[fIndex] = zeroS1D;
                }

                if(ExpandedDatalog) cout << "digPwrRdgM1D= " << digPwrRdgM1D << endl;
                if(ExpandedDatalog) cout << "psRdgArrayM1D[" << fIndex << "]= " << psRdgArrayM1D[fIndex] << endl;
                if(ExpandedDatalog) cout << "digOffsetArrayM1D[" << fIndex << "] = psRdgArrayM1D[" << fIndex << "]-digPwrRdgM1D = " << digOffsetArrayM1D[fIndex] << endl;

            } // if( useDigCorrection )
        } // for( unsigned int fIndex

        //////////////////////////////////////////////////////////////////////////////////
        // Measure the Source with the Digitizer + Digitizer Offset Correction
        //////////////////////////////////////////////////////////////////////////////////
        
        RAVEN_TRACE("******************* Measure Using Offset Correction", "MARKER")
        for( unsigned int fIndex = 0; fIndex < numFreqs; fIndex++ )
        { 
            RAVEN_TRACE("fIndex",  fIndex)

            // allow for selecting an individual frequency (skip non-selected frequency numbers)
            bool isSelectedFreq = SelectedFreq == IntS((int)fIndex+1);
            RAVEN_TRACE("isSelectedFreq",  isSelectedFreq)
            if(SelectedFreq != 0  && !isSelectedFreq)
            {
                RAVEN_TRACE("Skipping Freq",  fIndex+1)
                continue;
            }

            RAVEN_TRACE("--------------------------- fIndex", fIndex)

                        freqM1D = msrFreqsM1D[SITE_1][fIndex];
            freqS = msrFreqsM1D[SITE_1][fIndex];
            RAVEN_TRACE("freqS", freqS)
            unsigned int mHzNum = static_cast<unsigned int>(static_cast<int>( (freqS - RAVENBase::minFrequency) / 1.0e6 ));
            RAVEN_TRACE("mHzNum", mHzNum)
                TIME.Wait((fIndex == 0) ? SourceDelay : FrequencyDelay);
                TIME.Wait((fIndex == 0) ? SourceDelay : FrequencyDelay);

            FloatS1D vals(numMsrPorts);
            FloatM1D digOffsetM1D;
            RF_RCV_PATH msrPath;

            unsigned int lvlIndex = 0; 
            {
                if(RavenTrace) cout << "---------------------------lvlIndex" << lvlIndex << "---------------------- " << endl;

                double srcLvl = SrcRefLevelsS2D[lvlIndex][fIndex];
                if(RavenTrace) cout << " srcLvl = SrcRefLevelsS2D [" << lvlIndex << "][" << fIndex << "]= " << srcLvl << endl;
                FloatM1D srcLevelM1D(numSrcPorts, srcLvl);
                RAVEN_TRACE("srcLevelM1D",  srcLevelM1D)

                // Debug Option to allow all levels with the Power Sensor
                if(useDigCorrection)
                {
                    msrPath = RF_RCV_PATH_4;
                    digOffsetM1D = digOffsetArrayM1D[fIndex];
                    RAVEN_TRACE("msrPath",  msrPath)
                    RAVEN_TRACE("digOffsetM1D",  digOffsetM1D)
                } // if( useDigCorrection )

                if(RavenTrace) cout << "RF.SetSource( " << srcPorts << ", " << srcLevelM1D << ", " << freqM1D << ");" << endl;
                if( !using_sim) RF.SetSource(srcPorts, srcLevelM1D, freqM1D);

                // Debug Option (useDigCorrection=false) to all levels with the Power Sensor
                FloatM1D correctedRdgM1D;
                if(useDigCorrection)
                {
                    if(RavenTrace) cout << "RFDIAG.SetMeasureUser( " << msrPorts << ", " << msrPath << (rfSetMeasMode == RF_SCALAR ? ", RF_SCALAR," : ", RF_INCIDENT,") << maxMsrLevelM1D << ", " << freqM1D << ", " << nomLOOffsetM1D << ", RF_FILTER_BAND_PASS, filterFreqM1D, diplexFreqM1D);" << endl;
                    if( !using_sim) RFDIAG.SetMeasureUser(msrPorts, msrPath, rfSetMeasMode, maxMsrLevelM1D[0], freqM1D[SITE_1][0], nomLOOffset, RF_FILTER_LOW_PASS, 45.0e6, UTL_VOID, RF_IF_PATH_GAIN);

                    // Set the dsa attenuation (DSA will be always set to 0dB by SetMeasureUser)
                    double dsaAtten = (double)(RF_DSA_25_00_dB - RF_DSA_0_00_dB) / 4.0;
                    RF_PORT_FILTER ifFilter = RF_PORT_FILTER_LP_45MHZ;
                    RF_BRICK brick = RF_BRICK_NONE;
                    RF_MODULE module = RF_MODULE_NONE;
                    GetBrickAndModule(msrPorts[0], brick, module);
                    RAVEN_TRACE("brick",  brick)
                    RAVEN_TRACE("module",  module)
                    RAVEN_TRACE("dsaAtten",  dsaAtten)
                    RAVEN_TRACE("ifFilter",  ifFilter)
                    RAVEN_TRACE("RFDIAG.SetPortRcvIF(brick, module, UTL_VOID, dsaAtten, ifFilter);",  "CALL")
                    if( !using_sim) RFDIAG.SetPortRcvIF(brick, module, UTL_VOID, dsaAtten, ifFilter);

                    TIME.Wait((fIndex == 0) ? 10 * SourceDelay : SourceDelay);

                    // Add Read Delay specified in Setup task, zero otherwise
                    DoDebugReadDelay();

                    if(RavenTrace) cout << "RF.StartMeasure( " << msrPorts << " );" << endl;
                    if( !using_sim) RF.StartMeasure(msrPorts);
                    // TIME.Wait( samplingWaitS );

                    // set averaging
                    int nAvgs = 16;
                    FloatM1D sumDigPointReadingsM1D(numMsrPorts, 0.0);
                    for( int nrdg = 0; nrdg < nAvgs; nrdg++ )
                    {
                        if( !using_sim) 
                        {
                            RF.ReadPower(msrPorts, digPwrRdgM1D, srcLevelM1D);
                        }
                        else
                        {
                            digPwrRdgM1D = srcLevelM1D;
                        }
                        sumDigPointReadingsM1D += digPwrRdgM1D;
                    }
                    digPwrRdgM1D = sumDigPointReadingsM1D / (double)nAvgs;
                    if(RavenTrace) cout << "srcLevelM1D= " << srcLevelM1D  << "\tRefPath=" <<  msrPath << "\tdigPwrRdgM1D=" << digPwrRdgM1D  << "\t  freqM1D=" << freqM1D << "Hz" << " nAvgs=" << nAvgs << endl;

                    correctedRdgM1D = digPwrRdgM1D - digOffsetM1D;
                } //if(useDigCorrection)
                else
                { // use Power Sensor
                    TIME.Wait((fIndex == 0) ? 10 * SourceDelay : SourceDelay);
                    RAVEN_TRACE("MeasureAutoCalLoadBoardPower(..)", "CALL")
                    if( !using_sim) 
                    {
                        RF.MeasureAutoCalLoadBoardPower(srcPorts, srcLevelM1D, freqM1D, psRdgM1D, simDataM1D);   //levelS is adjusted to take into account attenuator and fileter in line wit source
                    }
                    else
                    {
                        psRdgM1D = simDataM1D;
                    }
                    if(RavenTrace) cout << "srcLevelM1D= " << srcLevelM1D << "\tpsRdgM1D=" << psRdgM1D  << "\t  freqM1D=" << freqM1D << "Hz" << endl;
                    correctedRdgM1D = psRdgM1D;
                }

                ////////////////////////////////////////
                // DLog and Save Corrected Source Values
                ////////////////////////////////////////

                StringS dlogComment = "";
                for( unsigned int pinIndex = 0; pinIndex < numMsrPorts; pinIndex++ )
                {
                    // Datalog each port
                    PinM dlogPort = srcPorts[pinIndex];
                    if( (rfMeasMode==RF_MEAS_INCIDENT_PATH3_HIGH_LVL) || (rfMeasMode==RF_MEAS_INCIDENT_PATH2_MID_LVL) ||(rfMeasMode==RF_MEAS_INCIDENT_PATH1_LOW_LVL)  ) 
                        dlogPort = msrPorts[pinIndex];

                    int dlogPortNum = GetChanFromPinM(dlogPort);
                    unsigned int mHzNum = static_cast<unsigned int>(static_cast<int>( (freqS - RAVENBase::minFrequency) / 1.0e6)); if(mHzNum > 4500) mHzNum = 4500;
                    unsigned int dlogTestID = GetDlogTestID(0, 0, 1, lvlIndex, 0, 0, 0, 0, mHzNum);
                    double dlogValue = correctedRdgM1D[SITE_1][pinIndex];
                    FloatS dlogValueS = dlogValue;
                    FloatS programmedLevelS = srcLevelM1D[SITE_1][pinIndex];
                    FloatS digOffsetS = 0.0;
                    FloatS digPwrRdgS = 0.0;
                    FloatS psRdgS = 0.0;
                    if(useDigCorrection)
                    {
                        digOffsetS   = digOffsetM1D[SITE_1][pinIndex];
                        digPwrRdgS   = digPwrRdgM1D[SITE_1][pinIndex];
                    }
                    else
                    {
                        psRdgS = psRdgM1D[SITE_1][pinIndex];
                    }
                    FloatS correctedRdgS  = correctedRdgM1D[SITE_1][pinIndex];
                    FloatM programmedFreqM  = freqM1D[pinIndex];
                    FloatS programmedFreqS  = programmedFreqM[SITE_1];

                    FloatS dlogTargetS = programmedLevelS;
                    FloatS dlogLoLimS = programmedLevelS - 6.0;
                    FloatS dlogHiLimS = programmedLevelS + 6.0;

                    StringS prefixString[NUM_RF_MEAS_MODES] = 
                    {
                        "MeasInputReference: ScaPth1LowestPwr ",
                        "MeasInputReference: ScaPth2LowPwr ",
                        "MeasInputReference: ScaPth3MidPwr ",
                        "MeasInputReference: ScaPth4HighPwr ",
                        "MeasInputReference: ScaPth4HighestPwr ",
                        "MeasInputReference: RefPth1HighPwr ",
                        "MeasInputReference: IncPth3HighPwr ",
                        "MeasInputReference: IncPth2MidPwr ",
                        "MeasInputReference: IncPth1LowPwr "
                    };
                    dlogComment = prefixString[(int)rfMeasMode] + programmedLevelS.GetText() + StringS("dBm at ") + (programmedFreqS / 1.0e6).GetText() + StringS("MHz");

                    bool thisPass = false;
                    TaskPass &= thisPass = pDatalogger->DLog(dlogTestID,
                                                  dlogPort,
                                                  dlogValueS,
                                                  dlogTargetS,
                                                  dlogLoLimS,
                                                  dlogHiLimS,
                                                  DLOG_SCALE_NONE,
                                                  DLOG_UNIT_DBM,
                                                  dlogComment,
                                                  3,
                                                  STDF_RATIO_LINEAR);
                    // show additional info in Factory Mode
                    if(ExpandedDatalog==true || thisPass==false)
                    {
                        IntS msrPathI = (int)(msrPath);
                        StringS dlogMessage =  StringS("                                      Programmed Level = ") + programmedLevelS.GetText() + StringS(" dBm\n");
                        if(useDigCorrection) 
                            dlogMessage     +=
                                               StringS("                                      Dig Path         = ") + msrPathI.GetText() + StringS("\n")
                                            +  StringS("                                      Dig Offset       = ") + digOffsetS.GetText() + StringS(" dB\n")
                                            +  StringS("                                      Dig Reading      = ") + digPwrRdgS.GetText() + StringS(" dBm\n");
                        else 
                            dlogMessage     += StringS("                                      Mtr Reading      = ") + psRdgS.GetText() + StringS(" dBm\n");

                        dlogMessage         += StringS("                                      Corrected Level  = ") + correctedRdgS.GetText() + StringS(" dBm\n");
                        pDatalogger->DLogTestMessage(0, dlogMessage);
                    }
                    // Save each port
                    if(RavenTrace) cout << "SetScaSrcRefTable( " << (unsigned int)dlogPortNum << ", " << mHzNum << ", " << (int)srcLvl << ", " << (double)dlogValue << ");" << endl;
                    SetScaSrcRefTable((unsigned int)dlogPortNum, mHzNum, (int)srcLvl, (double)dlogValue);

                } // for pinIndex

                if(tr_sp->reset_flag != EVs_RUN_MODE) throw std::exception();


            } // for lvlIndex
            //pDatalogger->DLogTestMessage(0, ""); // add blank line to dataviewer after each series of freqM1D

        } // for( fIndex

        // SPR175917 ResetMuxesAndPorts();
        // SPR175917 TIME.Wait(SourceDelay);

        RAVEN_TRACE("Next Ports", "")

    } // for( RFCalPortFreqList

    // Dump the RefTable for debug analysis
    StringS fileName = "/tmp/";
    switch( rfMeasMode )
    {
    case RF_MEAS_REFLECTED_PATH1_HIGH_LVL:
        if(doIFRefRFDiagFreqOnly == false) 
            fileName += "SrcRefTable_RavRefPth1HiPwr_RF.txt";
        else 
            fileName += "SrcRefTable_RavRefPth1HiPwr_IF.txt";
        break;    
    case RF_MEAS_SCALAR_PATH1_LOWEST_LVL:
        if(doIFRefRFDiagFreqOnly == false) 
            fileName += "SrcRefTable_RavScaPth1LowestPwr_RF.txt";
        else 
            fileName += "SrcRefTable_RavScaPth1LowestPwr_IF.txt";
        break;    
    case RF_MEAS_SCALAR_PATH2_LOW_LVL:
        if(doIFRefRFDiagFreqOnly == false) 
            fileName += "SrcRefTable_RavScaPth2LowHiPwr_RF.txt";
        else 
            fileName += "SrcRefTable_RavScaPth2LowHiPwr_IF.txt";
        break;    
    case RF_MEAS_SCALAR_PATH3_MID_LVL:
        if(doIFRefRFDiagFreqOnly == false) 
            fileName += "SrcRefTable_RavScaPth3MidPwr_RF.txt";
        else 
            fileName += "SrcRefTable_RavScaPth3MidPwr_IF.txt";
        break;    
    case RF_MEAS_SCALAR_PATH4_HIGH_LVL:
        if(doIFRefRFDiagFreqOnly == false) 
            fileName += "SrcRefTable_RavScaPth4HighPwr_RF.txt";
        else 
            fileName += "SrcRefTable_RavScaPth4HighPwr_IF.txt";
        break;    
    case RF_MEAS_SCALAR_PATH5_HIGHEST_LVL:
        if(doIFRefRFDiagFreqOnly == false) 
            fileName += "SrcRefTable_RavScaPth5HighestPwr_RF.txt";
        else 
            fileName += "SrcRefTable_RavScaPth5HighestPwr_IF.txt";
        break;    
    case RF_MEAS_INCIDENT_PATH3_HIGH_LVL:
        if(doIFRefRFDiagFreqOnly == false) 
            fileName += "SrcRefTable_RavIncPth3HighPwr_RF.txt";
        else 
            fileName += "SrcRefTable_RavIncPth3HighPwr_IF.txt";
        break;    
    case RF_MEAS_INCIDENT_PATH2_MID_LVL:
        if(doIFRefRFDiagFreqOnly == false) 
            fileName += "SrcRefTable_RavIncPth2MidPwr_RF.txt";
        else 
            fileName += "SrcRefTable_RavIncPth2MidPwr_IF.txt";
        break;    
    case RF_MEAS_INCIDENT_PATH1_LOW_LVL:
        if(doIFRefRFDiagFreqOnly == false) 
            fileName += "SrcRefTable_RavIncPth1LowPwr_RF.txt";
        else 
            fileName += "SrcRefTable_RavIncPth1LowPwr_IF.txt";
        break;    
    default:
        fileName += "ScrRefTable_RavDefault.txt";
        break;
    }
    DumpScaSrcRefTable(fileName);

    RAVEN_TRACE("RAVENBase::MeasureSrcRefLevels()", "EXIT")
} // MeasureSrcRefLevels

//--------------------------------------------------------------------------------------------------------
void RAVENBase::TaskGroupSetup(RAVEN_DIAG_TYPE diagType)                // Hardware setup for Group
{
    // set RAVENBase::RavenTrace to communicate to other tasks that they should display verbose task tracing.
    RavenTrace = false;
    if(!GetCharParameter("RavenTrace", RavenTrace)) cout << "RavenTrace CharParam Not Found: Default to  " << RavenTrace << endl;
    RAVEN_TRACE("RavenTrace",  RavenTrace)


    RAVEN_TRACE("RAVENBase::TaskGroupSetup()", "ENTER")


    // Determine tester mode (using tester or using simulator)
    IsTesterSimulated = SYS.TesterSimulated();

    // Determine if tester type is DMDx or Xseries
    std::string const& systemType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
    IsDMDx = systemType.compare("PHX") == 0;

    FloatS2D freqLevelArrayS2D(RF_SCALAR_SOURCE_VERIFY_FREQUENCY_RANGE_LAST, RF_SCALAR_SOURCE_VERIFY_LEVEL_RANGE_LAST, 0.0);

    // Task Group Hardware setup should be done here.
    if(RavenTrace) cout << "Executing -> " << "RAVENBase::TaskGroupSetup(" << diagType << ")" << endl;

    RAVEN_TRACE("RFDIAG.SetRFSystem(RF_SYSTEM_RAVEN);", "CALL")
    RFDIAG.SetRFSystem(RF_SYSTEM_RAVEN);

    if(getenv("RAVEN_DCV_VEC_UNIQUE_TESTID_PER_PORT") != NULL)
    {
        UniqueTestIDPerPort = true;  // enables ability to datalog a unique test ID per port when environment variable UNIQUE_TESTID_PER_PORT is defined(csh use setenv, ksh use set of typeset. Undefine in csh using unsetenv or in ksh unset.)
        cout << "UNIQUE_TESTID_PER_PORT is set, UniqueTestIDPerPort = " << UniqueTestIDPerPort  << endl;
    }
    else
    {
        UniqueTestIDPerPort = false;  // enables ability to datalog a unique test ID per port when environment variable UNIQUE_TESTID_PER_PORT is defined(csh use setenv, ksh use set of typeset. Undefine in csh using unsetenv or in ksh unset.)
        if(RavenTrace) cout << "UNIQUE_TESTID_PER_PORT is not set, UniqueTestIDPerPort = " << UniqueTestIDPerPort  << endl;
    }

    // set RAVENBase::IgnoreHSBCalibrationState to communicate to other tasks how they should react to uncalibrated HSB(s).
    IgnoreHSBCalibrationState = false;
    if(!GetCharParameter("IgnoreHSBCalibrationState", IgnoreHSBCalibrationState)) cout << "IgnoreHSBCalibrationState CharParam Not Found: Default to  " << IgnoreHSBCalibrationState << endl;
    if(IgnoreHSBCalibrationState) cout << "IgnoreHSBCalibrationState = " << IgnoreHSBCalibrationState << endl;
    RAVEN_TRACE("IgnoreHSBCalibrationState", IgnoreHSBCalibrationState)

    // set RAVENBase::RFDumpTrace to communicate to other tasks that they should display verbose RF Dump information tracing.
    RFDumpTrace = false;
    if(!GetCharParameter("RFDumpTrace", RFDumpTrace)) cout << "RFDumpTrace CharParam Not Found: Default to  " << RFDumpTrace << endl;
    if(RFDumpTrace) cout << "RFDumpTrace" << RFDumpTrace << endl;
    RAVEN_TRACE("RFDumpTrace", RFDumpTrace)

    // set RAVENBase::DebugReadDelay to communicate to other tasks that for debug purposes they should add delay before making readings
    if(!GetCharParameter("DebugReadDelay", DebugReadDelay)) cout << "DebugReadDelay CharParam Not Found: Default to  " << DebugReadDelay << endl;
    if(DebugReadDelay!=0.0) cout << "DebugReadDelay" << DebugReadDelay << endl;
    RAVEN_TRACE("DebugReadDelay", DebugReadDelay)

    // set RAVENBase::TimeTrace to communicate to other tasks that they should display verbose Time information tracing.
    TimeTrace = false;
    if(!GetCharParameter("TimeTrace", TimeTrace)) cout << "TimeTrace CharParam Not Found: Default to  " << TimeTrace << endl;
    if(TimeTrace) cout << "TimeTrace = " << TimeTrace << endl;
    RAVEN_TRACE("TimeTrace", TimeTrace)

    // Char Parameter to enable Hummingbird Hardware step 3 ( using HighSpeed converter)
    RAVENBase::EnableDIGHBStep3 = false;
    if(!GetCharParameter("EnableDIGHBStep3", EnableDIGHBStep3)) cout << "EnableDIGHBStep3 CharParam Not Found: Default to  " << EnableDIGHBStep3 << endl;
    if(EnableDIGHBStep3 != false) cout << "EnableDIGHBStep3 = " << EnableDIGHBStep3 <<  endl;
    RAVEN_TRACE("EnableDIGHBStep3", EnableDIGHBStep3)

    gRAVENLimitFocusedFrequenciesTo6GHz = true;  // may be overrided to allow >6GHz in fff map functions that allow it, by each Scalar Source Cal Task.

    // Driver trace -- need to put RFDumpTrace after GetCharParameter("RFDumpTrace"
    if(RFDumpTrace) 
        RFDIAG.SetDebug( (RF_DEBUG)(RF_DEBUG_INFO|RF_DEBUG_TRACE|RF_DEBUG_DUMP|RF_DEBUG_HARDWARE|RF_DEBUG_MODULE)  );
    //else
    //    RFDIAG.SetDebug( RF_DEBUG_OFF); <- this turns off driver debug when using driver debug environment variables and it's not needed because RF_DEBUG_OFF is set in the cleanup -- Joshua complained about this before

    // Set all delays to 0 for simulation
    if(IsTesterSimulated)
    {
        RAVENBase::InitializeDelay = 0.0;    // After RF.Initialize()
        RAVENBase::ALBNoiseOnOffDelay = 0.0; // After making ALB Noise ON/OFF connections
        RAVENBase::ALBConnectDelay = 0.0;   // After making ALB port connections
        RAVENBase::AdjPortDelay = 0.0;      // After making Adjacent Port change
        RAVENBase::SourceDelay = 0.0;       // Measure After SetSource
        RAVENBase::ReflectDelay = 0.0;      // Measure After switching vector port reflection path
        RAVENBase::DigitizerDelay = 0.0;    // Measure After Digitizer change
        RAVENBase::FilterDelay = 0.0;       // Measure After IF Filter Path change

        RAVENBase::NoiseDelay = 0.0;        // Measure After IF Filter Path change

        RAVENBase::DetectorDelay = 0.0;     // Measure After Detector change
        RAVENBase::FrequencyDelay = 0.0;    // Measure After Source frequency change
        RAVENBase::DSADelay = 0.0;          // Measure After RF or IF DSA code change
        RAVENBase::DigiPotDelay = 0.0;      //0.001  Changed by mcollins 20120503 due to failures on mx4  // Measure After RF PA DigiPot code change
        RAVENBase::ExtSourceDelay = 0.0;    //0.030;    // Measure After External source level change
        RAVENBase::ExtFrequencyDelay = 0.0; // Measure After External source frequency change
        RAVENBase::ExtMeterDelay = 0.0;     // Measure After RF source level change to PowerMeter
        RAVENBase::AwgDelay = 0.0;          // After Awg change

        RAVENBase::DebugReadDelay = 0.0;        // when debugging ... delay added after Prepare

        RAVENBase::NoiseMeasureTime = 0.0;
        cout << "SIMULATION DELAYS = 0.0 " << endl;
    }

    //--------------------------------------------------------------------------------------------------------------------------------------------------
    // Initializes the RF Subsystem as follows:
    //      - All signal generators are disconnected.
    //      - All signal generators are reset with their respective initialization strings. This will typically change power levels and frequencies to default values,
    //          turn off the RF output, disable modulation, etc.
    //          However, the specific actions are dependent on the initialization string for the specific model of signal generator.
    //      - The source and measure attenuation modes will be set to RF_ATTEN_NORMAL.
    //      - Source and measure level offsets will be set to zero.
    //      - All ports are put into the isolation state
    //      - All attenuators are set to maximum attenuation
    //      - All gains are set to minimum gain
    //      - All noise sources are turned off
    //      - All ports are set to #RF_SCALAR path
    //      - The invalid measure value will be set to 2<sup>33</sup>
    //      - The measurement timeout will be set to 1s.
    //      - Quiet mode is disabled.
    //--------------------------------------------------------------------------------------------------------------------------------------------------
    RAVEN_TRACE("Initializing the RF Subsystem RF_INITIALIZE_FULL", "CALL")
    if(!using_sim) RF.Initialize();
    if(!using_sim) TIME.Wait(InitializeDelay);

    // make sure we reset the timeout back to 1s
    float tOut = 1000e-3;
    DSP.SetTimeout(tOut);

    // debug
    if(0)
    {
        cout << "@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@ In TaskGroupSetup() after RF.Initialize() @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@" << endl;
        for( UnsignedS brick = 1; brick <= RFDIAG.GetNumBricks(); ++brick  ) RFDIAG.Dump(brick);
        cout << "@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@" << endl << endl;
    }

    //--------------------------------------------------------------------------------------------------------------------------------------------------
    // Test system identification strings
    //--------------------------------------------------------------------------------------------------------------------------------------------------
    TesterNameString = getenv("LTX_TESTER");
    for( int brickNum = 1, ravenBrick = 3-RFDIAG.GetNumBricks(); brickNum <= RFDIAG.GetNumBricks(); ++brickNum, ++ravenBrick )
    {

        IntS testerBusSlot = RFDIAG.GetBrickSlot((RF_BRICK)ravenBrick);
        if(testerBusSlot < 0)
        {
            continue;                   //	if the slot is not there, then don't try for it
        }
        if(ravenBrick == 1)
        {
            Brick1SnRevString = SYSTEMDIAG.ReadSerialNumber(testerBusSlot) + "_" + SYSTEMDIAG.ReadBoardRevision(testerBusSlot);
            SystemIdentificationString = TesterNameString + " " + Brick1SnRevString;
            SystemIdentificationStringNS = TesterNameString + "_" + Brick1SnRevString; // NS = no space
        }
        else
        {
            Brick2SnRevString = SYSTEMDIAG.ReadSerialNumber(testerBusSlot) + "_" + SYSTEMDIAG.ReadBoardRevision(testerBusSlot);
            SystemIdentificationString += " " + Brick2SnRevString;
            SystemIdentificationStringNS += "_" + Brick2SnRevString; // NS = no space
        }
    } //for(UnsignedS brickNum

    // Current Date & Time as string using the format YYYYMMDD_HHMM  using 24-hour clock
    TaskGroupStartTimeString = GetDateTimeString();
    SystemIdentificationWithTaskGroupStartTimeString = SystemIdentificationString + " " + TaskGroupStartTimeString;
    SystemIdentificationWithTaskGroupStartTimeStringNS = SystemIdentificationStringNS + "_" + TaskGroupStartTimeString;

    RAVEN_TRACE("SystemIdentificationWithTaskGroupStartTimeString",  SystemIdentificationWithTaskGroupStartTimeString)

    // Determine if using the Hummingbird Digitizer
    IsDIGHB = RFDIAG.IsHummingbird();
    if(using_sim ) IsDIGHB = true;
    RAVEN_TRACE("\tIsDIGHB",  IsDIGHB)

    // Determine when to use the HBird HighSpeed converter
    if(IsDIGHB)
    {
        // For DIGHB use the HighSpeed converter when it is enabled to be used
        if(EnableDIGHBStep3)
        {
            EnableHBHS = true;
        }
        else
        {
            EnableHBHS = false;
        }
    }
    else
    {
        // For DIGHSB don't try to use DIGHB HighSpeed converter
        EnableHBHS = false;
    }
    if(ExpandedDatalog)
    {
        cout << "\tIsDIGHB=" << IsDIGHB << endl;
        cout << "\tEnableDIGHBStep3=" << EnableDIGHBStep3 << endl;
        cout << "\tEnableHBHS=" << EnableHBHS << endl;
    }


    //dlog the RAVEN inventory
    if(!using_sim) X_Series_Inventory();

    // Get Global Options ( sets FactoryMode, ResumeCal, ForceFullCal and ExpandedDatalog properties)
    RAVEN_TRACE("Get Global Options", "CALL")
    GetGlobalOptions();

    //Turn on RAVEN LoadBoard Power
    RAVEN_TRACE("Turning Dut Power On", "CALLS")
    PinM DutPowerPin;
    DutPowerPin = "Slot0_P48V_1"; // required for GAB, it was "SDUP48V1";
    if (DutPowerPin.Valid())  SYS.EnableDUTPower(DutPowerPin);
    DutPowerPin = "Slot0_P15V_1"; // required for GAB, was "SDUP15V1";
    if (DutPowerPin.Valid())  SYS.EnableDUTPower(DutPowerPin); 
    DutPowerPin = "Slot0_P5V_1"; // required for GAB, was "SDUP5V1";
    if(DutPowerPin.Valid())
    {
        SYS.EnableDUTPower(DutPowerPin);
        cout << "Waiting for RAVEN LoadBoard Power up(10 seconds)....." << endl;
        if(!using_sim) TIME.Wait(10.0);
    }



    // Open the AutoCalLoadBoard and interact with the Operator to install
    RAVEN_TRACE("opening Autocal LB", "CALL")
    if( !using_sim) RAVENBase::AutoCalLbStatus = RF.OpenAutoCalLoadBoard();
    RAVEN_TRACE("Autocal LB Status",  RAVENBase::AutoCalLbStatus)


    if( !using_sim && RAVENBase::AutoCalLbStatus == RF_AUTOCAL_OK )
    {
        RAVEN_TRACE("SetAutoCalLoadBoardExternalSourceOff", "CALLS")
        //TODO: replace when usb error are fixed      RF.SetAutoCalLoadBoardExternalSourceOn();
        //TODO: replace when usb error are fixed      RF.SetAutoCalLoadBoardExternalSource(parkVaunixLevel, parkVaunixFreq);
        //TODO: replace when usb error are fixed      RF.SetAutoCalLoadBoardExternalSourceOff();
        RF.ZeroAutoCalLoadBoardPowerMeters();
    }
    if(!using_sim) TIME.Wait(2e-3);

    // Disable using the driver delays. DCV programs are to specify the delays.
    // This makes the DCV programs independent of driver delay optimization that will be taking place.
    // Any DCV task that enables driver delays must call TIME.DisableSystemDelays(); in the Task's cleanup method.
    TIME.DisableSystemDelays();

    ClearScaSrcRefTable();

    // Do the Diag Specific operations
    switch( diagType )
    {
    case RAVEN_DIAG_TYPE_CAL:
        RAVENDiagName = "RAVENCal";   // TODO: create an SPR to request ability to Get from Group Name
        RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL);
        CalPass = true; // initialize static variable &= with TaskPassed in DCVBase

        // set the RAVENBase::DoGroupSerialMeasure to communicate to the other tasks that they all should perform serial or parallel measurements
        RAVENBase::DoSerialMeasure = false;
        if(!GetCharParameter("DoSerialMeasure", DoSerialMeasure)) cout << "Internal Error: Characaterization Parameter DoSerialMeasure not found, defaulting to " << DoSerialMeasure << endl;
        if(UseServiceFFF || UseDefaultFFF) DoSerialMeasure = true; // this will make it easier for manufactring and service when trouble shooting
        if(DoSerialMeasure != false) cout << "DoSerialMeasure = " << DoSerialMeasure <<  endl;

        RAVENBase::AlwaysSaveCalFile = false;
        if(!GetCharParameter("AlwaysSaveCalFile", AlwaysSaveCalFile)) cout << "Internal Error: Characaterization Parameter AlwaysSaveCalFile not found, defaulting to " << AlwaysSaveCalFile << endl;
        if(AlwaysSaveCalFile != false) cout << "AlwaysSaveCalFile = " << AlwaysSaveCalFile <<  endl;

        //---------------------------------------------
        // Override Down Conveter properties for debug
        //---------------------------------------------
        RAVENBase::Override_DownConvertCaptureSize = 0;
        if(!GetCharParameter("Override_DownConvertCaptureSize", Override_DownConvertCaptureSize)) cout << "Internal Error: Characaterization Parameter Override_DownConvertCaptureSize not found, defaulting to " << Override_DownConvertCaptureSize << endl;
        if(Override_DownConvertCaptureSize != 0) cout << "Override_DownConvertCaptureSize = " << Override_DownConvertCaptureSize <<  endl;

        RAVENBase::Override_DownConvertIfFreq = 0.0;
        if(!GetCharParameter("Override_DownConvertIfFreq", Override_DownConvertIfFreq)) cout << "Internal Error: Characaterization Parameter Override_DownConvertIfFreq not found, defaulting to " << Override_DownConvertIfFreq << endl;
        if(Override_DownConvertIfFreq != 0.0) cout << "Override_DownConvertIfFreq = " << Override_DownConvertIfFreq <<  endl;

        RAVENBase::Override_DownConvertSampleFreq = 0.0;
        if(!GetCharParameter("Override_DownConvertSampleFreq", Override_DownConvertSampleFreq)) cout << "Internal Error: Characaterization Parameter Override_DownConvertSampleFreq not found, defaulting to " << Override_DownConvertSampleFreq << endl;
        if(Override_DownConvertSampleFreq != 0.0) cout << "Override_DownConvertSampleFreq = " << Override_DownConvertSampleFreq <<  endl;

        RAVENBase::Override_DownConvertNumUtps = 0;
        if(!GetCharParameter("Override_DownConvertNumUtps", Override_DownConvertNumUtps)) cout << "Internal Error: Characaterization Parameter Override_DownConvertNumUtps not found, defaulting to " << Override_DownConvertNumUtps << endl;
        if(Override_DownConvertNumUtps != 0) cout << "Override_DownConvertNumUtps = " << Override_DownConvertNumUtps <<  endl;

        RAVENBase::Override_DownConvertCapturesPerLoop = 0;
        if(!GetCharParameter("Override_DownConvertCapturesPerLoop", Override_DownConvertCapturesPerLoop)) cout << "Internal Error: Characaterization Parameter Override_DownConvertCapturesPerLoop not found, defaulting to " << Override_DownConvertCapturesPerLoop << endl;
        if(Override_DownConvertCapturesPerLoop != 0) cout << "Override_DownConvertCapturesPerLoop = " << Override_DownConvertCapturesPerLoop <<  endl;

        RAVENBase::Override_DownConvertLevelSettleTime = 0.0;
        if(!GetCharParameter("Override_DownConvertLevelSettleTime", Override_DownConvertLevelSettleTime)) cout << "Internal Error: Characaterization Parameter Override_DownConvertLevelSettleTime not found, defaulting to " << Override_DownConvertCapturesPerLoop << endl;
        if(Override_DownConvertLevelSettleTime != 0) cout << "Override_DownConvertLevelSettleTime = " << Override_DownConvertLevelSettleTime <<  endl;

        RAVENBase::DownConvertEnabled = false;
        if(!GetCharParameter("DownConvertEnabled", DownConvertEnabled)) cout << "DownConvertEnabled CharParam Not Found: Default to  " << DownConvertEnabled << endl;
        //if(DownConvertEnabled != true) 
        cout << "DownConvertEnabled = " << DownConvertEnabled <<  endl;

        // Configure and set UserCalMode based on ResumeCal, ForceFullCal and DoSerialMeasure properties by diagType
        CalObjStatus = ConfigureCalObject(diagType);
        RAVEN_TRACE("CalObjStatus",  CalObjStatus)
        break;

    case RAVEN_DIAG_TYPE_CHECK:
        RAVENDiagName = "RAVENCheck";
        RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL);

        // set RAVENBase::ContinueOnCheckSetupFail to communicate to other checker tasks that they should Enable Checker Tests that do not require AutoCalLB.
        ContinueOnCheckSetupFail = false;
        if(!GetCharParameter("ContinueOnCheckSetupFail", ContinueOnCheckSetupFail)) cout << "ContinueOnCheckSetupFail CharParam Not Found: Default to  " << ContinueOnCheckSetupFail << endl;
        if(ContinueOnCheckSetupFail != false) cout << "ContinueOnCheckSetupFail = " << ContinueOnCheckSetupFail <<  endl;

        // Configure and set UserCalMode based on ResumeCal, ForceFullCal and DoSerialMeasure properties by diagType
        // This is done for the checker in order to access calObject port list
        CalObjStatus = ConfigureCalObject(diagType);
        RAVEN_TRACE("CalObjStatus",  CalObjStatus)
        break;

    case RAVEN_DIAG_TYPE_VERIFY:
        RAVENDiagName = "RAVENVerfiy";
        RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_NONE); // turn off the use of nominal cal factors

        // set the RAVENBase::DoGroupSerialMeasure to communicate to the other tasks that they all should perform serial or parallel measurements
        RAVENBase::DoSerialMeasure = false;
        if(!GetCharParameter("DoSerialMeasure", DoSerialMeasure)) cout << "DoSerialMeasure CharParam Not Found: Default to  " << DoSerialMeasure << endl;
        if(UseServiceFFF || UseDefaultFFF) DoSerialMeasure = true;  // this will make it easier for manufactring and service when trouble shooting
        if(DoSerialMeasure != false) cout << "DoSerialMeasure = " << DoSerialMeasure <<  endl;


        if(!GetCharParameter("Enable_HIGH_SNR", Enable_HIGH_SNR)) cout << "Internal Error: Characaterization Parameter Enable_HIGH_SNR not found, defaulting to " << Enable_HIGH_SNR << endl;
        if(Enable_HIGH_SNR != false) cout << "Enable_HIGH_SNR = " << Enable_HIGH_SNR <<  endl;







        // Configure and set UserCalMode based on ResumeCal, ForceFullCal and DoSerialMeasure properties by diagType
        CalObjStatus = ConfigureCalObject(diagType);
        RAVEN_TRACE("CalObjStatus",  CalObjStatus)

        // set the SVM limits for use in verify
        ScalarSourceVerifyTolerance.Resize(RF_SCALAR_SOURCE_VERIFY_MODE_LAST, freqLevelArrayS2D);
        // get source CW limits
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_10_7] = GetTolerance("ScaSrcCwTol_1GHz_10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_7_4] = GetTolerance("ScaSrcCwTol_1GHz_7dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_4_0] = GetTolerance("ScaSrcCwTol_1GHz_4dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_0_M10] = GetTolerance("ScaSrcCwTol_1GHz_0dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M10_M20] = GetTolerance("ScaSrcCwTol_1GHz_M10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M20_M40] = GetTolerance("ScaSrcCwTol_1GHz_M20dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M40_M60] = GetTolerance("ScaSrcCwTol_1GHz_M40dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M60_M80] = GetTolerance("ScaSrcCwTol_1GHz_M60dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M80_M100] = GetTolerance("ScaSrcCwTol_1GHz_M80dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M100] = GetTolerance("ScaSrcCwTol_1GHz_M100dBm");

        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_SOURCE_VERIFY_LEVEL_10_7] = GetTolerance("ScaSrcCwTol_3GHz_10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_SOURCE_VERIFY_LEVEL_7_4] = GetTolerance("ScaSrcCwTol_3GHz_7dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_SOURCE_VERIFY_LEVEL_4_0] = GetTolerance("ScaSrcCwTol_3GHz_4dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_SOURCE_VERIFY_LEVEL_0_M10] = GetTolerance("ScaSrcCwTol_3GHz_0dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M10_M20] = GetTolerance("ScaSrcCwTol_3GHz_M10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M20_M40] = GetTolerance("ScaSrcCwTol_3GHz_M20dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M40_M60] = GetTolerance("ScaSrcCwTol_3GHz_M40dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M60_M80] = GetTolerance("ScaSrcCwTol_3GHz_M60dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M80_M100] = GetTolerance("ScaSrcCwTol_3GHz_M80dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M100] = GetTolerance("ScaSrcCwTol_3GHz_M100dBm");

        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_3G_4200M][RF_SCALAR_SOURCE_VERIFY_LEVEL_10_7] = GetTolerance("ScaSrcCwTol_4200MHz_10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_3G_4200M][RF_SCALAR_SOURCE_VERIFY_LEVEL_7_4] = GetTolerance("ScaSrcCwTol_4200MHz_7dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_3G_4200M][RF_SCALAR_SOURCE_VERIFY_LEVEL_4_0] = GetTolerance("ScaSrcCwTol_4200MHz_4dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_3G_4200M][RF_SCALAR_SOURCE_VERIFY_LEVEL_0_M10] = GetTolerance("ScaSrcCwTol_4200MHz_0dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_3G_4200M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M10_M20] = GetTolerance("ScaSrcCwTol_4200MHz_M10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_3G_4200M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M20_M40] = GetTolerance("ScaSrcCwTol_4200MHz_M20dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_3G_4200M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M40_M60] = GetTolerance("ScaSrcCwTol_4200MHz_M40dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_3G_4200M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M60_M80] = GetTolerance("ScaSrcCwTol_4200MHz_M60dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_3G_4200M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M80_M100] = GetTolerance("ScaSrcCwTol_4200MHz_M80dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_3G_4200M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M100] = GetTolerance("ScaSrcCwTol_4200MHz_M100dBm");

        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_4200M_5500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_10_7] = GetTolerance("ScaSrcCwTol_5500MHz_10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_4200M_5500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_7_4] = GetTolerance("ScaSrcCwTol_5500MHz_7dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_4200M_5500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_4_0] = GetTolerance("ScaSrcCwTol_5500MHz_4dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_4200M_5500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_0_M10] = GetTolerance("ScaSrcCwTol_5500MHz_0dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_4200M_5500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M10_M20] = GetTolerance("ScaSrcCwTol_5500MHz_M10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_4200M_5500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M20_M40] = GetTolerance("ScaSrcCwTol_5500MHz_M20dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_4200M_5500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M40_M60] = GetTolerance("ScaSrcCwTol_5500MHz_M40dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_4200M_5500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M60_M80] = GetTolerance("ScaSrcCwTol_5500MHz_M60dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_4200M_5500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M80_M100] = GetTolerance("ScaSrcCwTol_5500MHz_M80dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_4200M_5500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M100] = GetTolerance("ScaSrcCwTol_5500MHz_M100dBm");

        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_5500M_6G][RF_SCALAR_SOURCE_VERIFY_LEVEL_10_7] = GetTolerance("ScaSrcCwTol_6GHz_10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_5500M_6G][RF_SCALAR_SOURCE_VERIFY_LEVEL_7_4] = GetTolerance("ScaSrcCwTol_6GHz_7dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_5500M_6G][RF_SCALAR_SOURCE_VERIFY_LEVEL_4_0] = GetTolerance("ScaSrcCwTol_6GHz_4dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_5500M_6G][RF_SCALAR_SOURCE_VERIFY_LEVEL_0_M10] = GetTolerance("ScaSrcCwTol_6GHz_0dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_5500M_6G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M10_M20] = GetTolerance("ScaSrcCwTol_6GHz_M10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_5500M_6G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M20_M40] = GetTolerance("ScaSrcCwTol_6GHz_M20dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_5500M_6G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M40_M60] = GetTolerance("ScaSrcCwTol_6GHz_M40dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_5500M_6G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M60_M80] = GetTolerance("ScaSrcCwTol_6GHz_M60dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_5500M_6G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M80_M100] = GetTolerance("ScaSrcCwTol_6GHz_M80dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_5500M_6G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M100] = GetTolerance("ScaSrcCwTol_6GHz_M100dBm");

        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_6G_8G][RF_SCALAR_SOURCE_VERIFY_LEVEL_10_7] = GetTolerance("ScaSrcCwTol_8GHz_10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_6G_8G][RF_SCALAR_SOURCE_VERIFY_LEVEL_7_4] = GetTolerance("ScaSrcCwTol_8GHz_7dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_6G_8G][RF_SCALAR_SOURCE_VERIFY_LEVEL_4_0] = GetTolerance("ScaSrcCwTol_8GHz_4dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_6G_8G][RF_SCALAR_SOURCE_VERIFY_LEVEL_0_M10] = GetTolerance("ScaSrcCwTol_8GHz_0dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_6G_8G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M10_M20] = GetTolerance("ScaSrcCwTol_8GHz_M10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_6G_8G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M20_M40] = GetTolerance("ScaSrcCwTol_8GHz_M20dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_6G_8G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M40_M60] = GetTolerance("ScaSrcCwTol_8GHz_M40dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_6G_8G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M60_M80] = GetTolerance("ScaSrcCwTol_8GHz_M60dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_6G_8G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M80_M100] = GetTolerance("ScaSrcCwTol_8GHz_M80dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_6G_8G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M100] = GetTolerance("ScaSrcCwTol_8GHz_M100dBm");

        // get source 2TONE limits
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_10_7] = GetTolerance("ScaSrc2ToneTol_1GHz_10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_7_4] = GetTolerance("ScaSrc2ToneTol_1GHz_7dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_4_0] = GetTolerance("ScaSrc2ToneTol_1GHz_4dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_0_M10] = GetTolerance("ScaSrc2ToneTol_1GHz_0dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M10_M20] = GetTolerance("ScaSrc2ToneTol_1GHz_M10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M20_M40] = GetTolerance("ScaSrc2ToneTol_1GHz_M20dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M40_M60] = GetTolerance("ScaSrc2ToneTol_1GHz_M40dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M60_M80] = GetTolerance("ScaSrc2ToneTol_1GHz_M60dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M80_M100] = GetTolerance("ScaSrc2ToneTol_1GHz_M80dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M100] = GetTolerance("ScaSrc2ToneTol_1GHz_M100dBm");

        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_SOURCE_VERIFY_LEVEL_10_7] = GetTolerance("ScaSrc2ToneTol_3GHz_10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_SOURCE_VERIFY_LEVEL_7_4] = GetTolerance("ScaSrc2ToneTol_3GHz_7dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_SOURCE_VERIFY_LEVEL_4_0] = GetTolerance("ScaSrc2ToneTol_3GHz_4dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_SOURCE_VERIFY_LEVEL_0_M10] = GetTolerance("ScaSrc2ToneTol_3GHz_0dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M10_M20] = GetTolerance("ScaSrc2ToneTol_3GHz_M10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M20_M40] = GetTolerance("ScaSrc2ToneTol_3GHz_M20dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M40_M60] = GetTolerance("ScaSrc2ToneTol_3GHz_M40dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M60_M80] = GetTolerance("ScaSrc2ToneTol_3GHz_M60dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M80_M100] = GetTolerance("ScaSrc2ToneTol_3GHz_M80dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M100] = GetTolerance("ScaSrc2ToneTol_3GHz_M100dBm");

        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_3G_4200M][RF_SCALAR_SOURCE_VERIFY_LEVEL_10_7] = GetTolerance("ScaSrc2ToneTol_4200MHz_10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_3G_4200M][RF_SCALAR_SOURCE_VERIFY_LEVEL_7_4] = GetTolerance("ScaSrc2ToneTol_4200MHz_7dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_3G_4200M][RF_SCALAR_SOURCE_VERIFY_LEVEL_4_0] = GetTolerance("ScaSrc2ToneTol_4200MHz_4dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_3G_4200M][RF_SCALAR_SOURCE_VERIFY_LEVEL_0_M10] = GetTolerance("ScaSrc2ToneTol_4200MHz_0dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_3G_4200M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M10_M20] = GetTolerance("ScaSrc2ToneTol_4200MHz_M10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_3G_4200M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M20_M40] = GetTolerance("ScaSrc2ToneTol_4200MHz_M20dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_3G_4200M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M40_M60] = GetTolerance("ScaSrc2ToneTol_4200MHz_M40dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_3G_4200M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M60_M80] = GetTolerance("ScaSrc2ToneTol_4200MHz_M60dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_3G_4200M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M80_M100] = GetTolerance("ScaSrc2ToneTol_4200MHz_M80dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_3G_4200M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M100] = GetTolerance("ScaSrc2ToneTol_4200MHz_M100dBm");

        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_4200M_5500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_10_7] = GetTolerance("ScaSrc2ToneTol_5500MHz_10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_4200M_5500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_7_4] = GetTolerance("ScaSrc2ToneTol_5500MHz_7dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_4200M_5500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_4_0] = GetTolerance("ScaSrc2ToneTol_5500MHz_4dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_4200M_5500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_0_M10] = GetTolerance("ScaSrc2ToneTol_5500MHz_0dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_4200M_5500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M10_M20] = GetTolerance("ScaSrc2ToneTol_5500MHz_M10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_4200M_5500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M20_M40] = GetTolerance("ScaSrc2ToneTol_5500MHz_M20dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_4200M_5500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M40_M60] = GetTolerance("ScaSrc2ToneTol_5500MHz_M40dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_4200M_5500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M60_M80] = GetTolerance("ScaSrc2ToneTol_5500MHz_M60dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_4200M_5500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M80_M100] = GetTolerance("ScaSrc2ToneTol_5500MHz_M80dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_4200M_5500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M100] = GetTolerance("ScaSrc2ToneTol_5500MHz_M100dBm");

        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_5500M_6G][RF_SCALAR_SOURCE_VERIFY_LEVEL_10_7] = GetTolerance("ScaSrc2ToneTol_6GHz_10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_5500M_6G][RF_SCALAR_SOURCE_VERIFY_LEVEL_7_4] = GetTolerance("ScaSrc2ToneTol_6GHz_7dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_5500M_6G][RF_SCALAR_SOURCE_VERIFY_LEVEL_4_0] = GetTolerance("ScaSrc2ToneTol_6GHz_4dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_5500M_6G][RF_SCALAR_SOURCE_VERIFY_LEVEL_0_M10] = GetTolerance("ScaSrc2ToneTol_6GHz_0dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_5500M_6G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M10_M20] = GetTolerance("ScaSrc2ToneTol_6GHz_M10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_5500M_6G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M20_M40] = GetTolerance("ScaSrc2ToneTol_6GHz_M20dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_5500M_6G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M40_M60] = GetTolerance("ScaSrc2ToneTol_6GHz_M40dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_5500M_6G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M60_M80] = GetTolerance("ScaSrc2ToneTol_6GHz_M60dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_5500M_6G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M80_M100] = GetTolerance("ScaSrc2ToneTol_6GHz_M80dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_5500M_6G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M100] = GetTolerance("ScaSrc2ToneTol_6GHz_M100dBm");

        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_6G_8G][RF_SCALAR_SOURCE_VERIFY_LEVEL_10_7] = GetTolerance("ScaSrc2ToneTol_8GHz_10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_6G_8G][RF_SCALAR_SOURCE_VERIFY_LEVEL_7_4] = GetTolerance("ScaSrc2ToneTol_8GHz_7dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_6G_8G][RF_SCALAR_SOURCE_VERIFY_LEVEL_4_0] = GetTolerance("ScaSrc2ToneTol_8GHz_4dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_6G_8G][RF_SCALAR_SOURCE_VERIFY_LEVEL_0_M10] = GetTolerance("ScaSrc2ToneTol_8GHz_0dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_6G_8G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M10_M20] = GetTolerance("ScaSrc2ToneTol_8GHz_M10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_6G_8G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M20_M40] = GetTolerance("ScaSrc2ToneTol_8GHz_M20dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_6G_8G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M40_M60] = GetTolerance("ScaSrc2ToneTol_8GHz_M40dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_6G_8G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M60_M80] = GetTolerance("ScaSrc2ToneTol_8GHz_M60dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_6G_8G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M80_M100] = GetTolerance("ScaSrc2ToneTol_8GHz_M80dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_6G_8G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M100] = GetTolerance("ScaSrc2ToneTol_8GHz_M100dBm");

        if(RavenTrace)
        {
            for( int m = 0; m <= RF_SCALAR_SOURCE_VERIFY_MODE_2TONE; m++ ) for( int fi = 0; fi <= RF_SCALAR_SOURCE_VERIFY_FREQUENCY_6G_8G; fi++ ) for( int li = 0; li <= RF_SCALAR_SOURCE_VERIFY_LEVEL_M100; li++ ) cout << "ScalarSourceVerifyTolerance[" << m << "]["  << fi << "][" << li << "] = " << ScalarSourceVerifyTolerance[m][fi][li] << endl;
        }

        ScalarMeasureVerifyTolerance.Resize(RF_SCALAR_MEASURE_VERIFY_FREQUENCY_RANGE_LAST, RF_SCALAR_MEASURE_VERIFY_LEVEL_RANGE_LAST);
        ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_10M_100M][RF_SCALAR_MEASURE_VERIFY_LEVEL_23_19] = GetTolerance("ScaMsrTol_100MHz_23dBm");
        ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_10M_100M][RF_SCALAR_MEASURE_VERIFY_LEVEL_19_3] = GetTolerance("ScaMsrTol_100MHz_19dBm");
        ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_10M_100M][RF_SCALAR_MEASURE_VERIFY_LEVEL_3_M12] = GetTolerance("ScaMsrTol_100MHz_3dBm");
        ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_10M_100M][RF_SCALAR_MEASURE_VERIFY_LEVEL_M12_M27] = GetTolerance("ScaMsrTol_100MHz_M12dBm");
        ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_10M_100M][RF_SCALAR_MEASURE_VERIFY_LEVEL_M27_M42] = GetTolerance("ScaMsrTol_100MHz_M27dBm");
        ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_10M_100M][RF_SCALAR_MEASURE_VERIFY_LEVEL_M42_M57] = GetTolerance("ScaMsrTol_100MHz_M42dBm");
        ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_10M_100M][RF_SCALAR_MEASURE_VERIFY_LEVEL_M57] = GetTolerance("ScaMsrTol_100MHz_M57dBm");

        ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_100M_1G][RF_SCALAR_MEASURE_VERIFY_LEVEL_23_19] = GetTolerance("ScaMsrTol_1GHz_23dBm");
        ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_100M_1G][RF_SCALAR_MEASURE_VERIFY_LEVEL_19_3] = GetTolerance("ScaMsrTol_1GHz_19dBm");
        ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_100M_1G][RF_SCALAR_MEASURE_VERIFY_LEVEL_3_M12] = GetTolerance("ScaMsrTol_1GHz_3dBm");
        ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_100M_1G][RF_SCALAR_MEASURE_VERIFY_LEVEL_M12_M27] = GetTolerance("ScaMsrTol_1GHz_M12dBm");
        ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_100M_1G][RF_SCALAR_MEASURE_VERIFY_LEVEL_M27_M42] = GetTolerance("ScaMsrTol_1GHz_M27dBm");
        ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_100M_1G][RF_SCALAR_MEASURE_VERIFY_LEVEL_M42_M57] = GetTolerance("ScaMsrTol_1GHz_M42dBm");
        ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_100M_1G][RF_SCALAR_MEASURE_VERIFY_LEVEL_M57] = GetTolerance("ScaMsrTol_1GHz_M57dBm");

        ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_MEASURE_VERIFY_LEVEL_23_19] = GetTolerance("ScaMsrTol_3GHz_23dBm");
        ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_MEASURE_VERIFY_LEVEL_19_3] = GetTolerance("ScaMsrTol_3GHz_19dBm");
        ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_MEASURE_VERIFY_LEVEL_3_M12] = GetTolerance("ScaMsrTol_3GHz_3dBm");
        ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_MEASURE_VERIFY_LEVEL_M12_M27] = GetTolerance("ScaMsrTol_3GHz_M12dBm");
        ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_MEASURE_VERIFY_LEVEL_M27_M42] = GetTolerance("ScaMsrTol_3GHz_M27dBm");
        ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_MEASURE_VERIFY_LEVEL_M42_M57] = GetTolerance("ScaMsrTol_3GHz_M42dBm");
        ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_MEASURE_VERIFY_LEVEL_M57] = GetTolerance("ScaMsrTol_3GHz_M57dBm");

        ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_3G_6G][RF_SCALAR_MEASURE_VERIFY_LEVEL_23_19] = GetTolerance("ScaMsrTol_6GHz_23dBm");
        ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_3G_6G][RF_SCALAR_MEASURE_VERIFY_LEVEL_19_3] = GetTolerance("ScaMsrTol_6GHz_19dBm");
        ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_3G_6G][RF_SCALAR_MEASURE_VERIFY_LEVEL_3_M12] = GetTolerance("ScaMsrTol_6GHz_3dBm");
        ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_3G_6G][RF_SCALAR_MEASURE_VERIFY_LEVEL_M12_M27] = GetTolerance("ScaMsrTol_6GHz_M12dBm");
        ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_3G_6G][RF_SCALAR_MEASURE_VERIFY_LEVEL_M27_M42] = GetTolerance("ScaMsrTol_6GHz_M27dBm");
        ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_3G_6G][RF_SCALAR_MEASURE_VERIFY_LEVEL_M42_M57] = GetTolerance("ScaMsrTol_6GHz_M42dBm");
        ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_3G_6G][RF_SCALAR_MEASURE_VERIFY_LEVEL_M57] = GetTolerance("ScaMsrTol_6GHz_M57dBm");

        ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_6G_8G][RF_SCALAR_MEASURE_VERIFY_LEVEL_23_19] = GetTolerance("ScaMsrTol_8GHz_23dBm");
        ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_6G_8G][RF_SCALAR_MEASURE_VERIFY_LEVEL_19_3] = GetTolerance("ScaMsrTol_8GHz_19dBm");
        ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_6G_8G][RF_SCALAR_MEASURE_VERIFY_LEVEL_3_M12] = GetTolerance("ScaMsrTol_8GHz_3dBm");
        ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_6G_8G][RF_SCALAR_MEASURE_VERIFY_LEVEL_M12_M27] = GetTolerance("ScaMsrTol_8GHz_M12dBm");
        ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_6G_8G][RF_SCALAR_MEASURE_VERIFY_LEVEL_M27_M42] = GetTolerance("ScaMsrTol_8GHz_M27dBm");
        ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_6G_8G][RF_SCALAR_MEASURE_VERIFY_LEVEL_M42_M57] = GetTolerance("ScaMsrTol_8GHz_M42dBm");
        ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_6G_8G][RF_SCALAR_MEASURE_VERIFY_LEVEL_M57] = GetTolerance("ScaMsrTol_8GHz_M57dBm");

        if(RavenTrace)
        {
            for( int fi = 0; fi <= RF_SCALAR_MEASURE_VERIFY_FREQUENCY_6G_8G; fi++ ) for( int li = 0; li <= RF_SCALAR_MEASURE_VERIFY_LEVEL_M57; li++ ) cout << "ScalarMeasureVerifyTolerance[" << fi << "][" << li << "] = " << ScalarMeasureVerifyTolerance[fi][li] << endl;
        }

        break;

    case RAVEN_DIAG_TYPE_DEV:
        RAVENDiagName = "RAVENDev";
        break;

    default:
        RAVENDiagName = "RAVENUnknown";
        break;
    } // switch diagType

    RAVEN_TRACE("RAVENBase::TaskGroupSetup()", "EXIT")
} // TaskGroupSetup

//--------------------------------------------------------------------------------------------------------
void RAVENBase::TaskGroupCleanup(bool is_reset, RAVEN_DIAG_TYPE diagType) // Cleanup hardware for Group
{
    RAVEN_TRACE("RAVENBase::TaskGroupCleanup()", "ENTER")

    // Task Group Hardware cleanup should be done here.

    if(RAVENBase::AutoCalLbStatus == RF_AUTOCAL_OK && !using_sim)
    {
        RAVEN_TRACE("SetAutoCalLoadBoardExternalSourceOff", "")
        //TODO: replace when usb error are fixed      RF.SetAutoCalLoadBoardExternalSourceOn();
        //TODO: replace when usb error are fixed      RF.SetAutoCalLoadBoardExternalSource(parkVaunixLevel, parkVaunixFreq);
        //TODO: replace when usb error are fixed      RF.SetAutoCalLoadBoardExternalSourceOff();
    }
    if(!using_sim) TIME.Wait(2e-3);

    // Close that AutoCalLoadBoard
    RAVEN_TRACE("RF.CloseAutoCalLoadBoard();", "CALL")
    if(!using_sim) RAVENBase::AutoCalLbStatus = RF.CloseAutoCalLoadBoard();
    RAVEN_TRACE("AutoCalLbStatus",  RAVENBase::AutoCalLbStatus)

    DlogGeneratorInfo();

    //---------------------------------------------------------
    // Initializes the RF Subsystem as follows:
    // -# All signal generators are disconnected.
    // -# All signal generators are reset with their respective
    // initialization strings. This will typically change power levels
    // and frequencies to default values, turn off the RF output, disable
    // modulation, etc. However, the specific actions are dependent
    // on the initialization string for the specific model of signal generator.
    // -# The source and measure attenuation modes will be set to #RF_ATTEN_NORMAL.
    // -# Source and measure level offsets will be set to zero.
    // -# All ports are put into the isolation state
    // -# All attenuators are set to maximum attenuation
    // -# All gains are set to minimum gain
    // -# All noise sources are turned off
    // -# All ports are set to #RF_SCALAR path
    // -# The invalid measure value will be set to 2<sup>33</sup>
    // -# The measurement timeout will be set to 1s.
    // -# Quiet mode is disabled.
    //----------------------------------------------------------
    RAVEN_TRACE("RF.Initialize();", "CALL")
    if(!using_sim) RF.Initialize();
    if(!using_sim) TIME.Wait(InitializeDelay);

    switch( diagType )
    {

    case RAVEN_DIAG_TYPE_CAL:
        time_t saveStartTime, saveEndTime;
        if(CalPass == true || AlwaysSaveCalFile == true)
        {
            cout << endl << "Saving CalFile. Please Wait." << endl;
            time(&saveStartTime);
            pRAVENCalObj->Save(true, CalPass, AlwaysSaveCalFile);
            time(&saveEndTime);
            double saveTime = difftime(saveEndTime, saveStartTime);
            if(CalPass == false) cout << "Calibration Failed: " << endl << "CalFile Saved Anyway. Save time = " << saveTime << " sec" << endl;
            else cout << "Calibration Passed: " << endl << "CalFile Saved. Save time = " << saveTime << " sec" << endl;
        }
        else
        {
            cout << endl << "Calibration Failed: " << endl << "CalFile Not Saved." << endl;
            pRAVENCalObj->Save(true, CalPass, AlwaysSaveCalFile);

        }

        break;
    case RAVEN_DIAG_TYPE_CHECK:
        break;
    case RAVEN_DIAG_TYPE_VERIFY:
        break;
    case RAVEN_DIAG_TYPE_DEV:
        break;
    default:
        break;
    }

    // Driver Trace OFF
    if(RFDumpTrace) RFDIAG.SetDebug(RF_DEBUG_OFF);
/*
    //Turn off RAVEN LoadBoard Power
    RAVEN_TRACE("Turning DUT Power Off", "CALLS")
    PinM DutPowerPin;
    DutPowerPin = "Slot0_P48V_1"; // required for GAB, it was "SDUP48V1";
    if (DutPowerPin.Valid()) 
    {
       SYS.DisableDUTPower(DutPowerPin);
       RAVEN_TRACE("P48V_1", "TURNED OFF")
    }
    DutPowerPin = "Slot0_P15V_1"; // required for GAB, was "SDUP15V1";
    if (DutPowerPin.Valid()) 
    {
       SYS.DisableDUTPower(DutPowerPin);
       RAVEN_TRACE("P15V_1", "TURNED OFF")
    }
    DutPowerPin = "Slot0_P5V_1"; // required for GAB, was "SDUP5V1";
    if(DutPowerPin.Valid())
    {
        SYS.DisableDUTPower(DutPowerPin);
        RAVEN_TRACE("P5V_1", "TURNED OFF")
    }
*/
    RAVEN_TRACE("RAVENBase::TaskGroupCleanup()", "EXIT")
} // TaskGroupCleanup

// Used by TaskSetup in RAVENCalSetup and RAVENVerifySetup
void RAVENBase::CheckTempMonitors()
{
    RAVEN_TRACE("RAVENBase::CheckTempMonitors", "ENTER")

    int             testID;
    FloatS          value;
    FloatS          expected;
    FloatS          loLimit;
    FloatS          hiLimit;
    StringS         commentString;
    int             numDigits = 3;
    PinM            rfPin;

    // TODO: RFDIAG.ProcessAsRaven( true); // New api to tell RFDIAG to process as Raven
    int numBricks = RFDIAG.GetNumBricks();

    // Mux Info
    StringS     MuxLabel[2] = { "Src Mux", "LO Mux" };


    for( int brickNum = 1, ravenBrick = 3-numBricks; brickNum <= numBricks; ++brickNum, ++ravenBrick )
    {
        rfPin = GetFirstPinForBrick(ravenBrick);

#if 0 // TODO: Need to fix in driver
        // Get Mux Module Temperatures
        for( int ModuleNum = 1; ModuleNum <= 2; ModuleNum++ ) // Module 1 is Src Mux (Raven), Module 2 is LO Mux (RF32)
        {
            RFDIAG.SetMuxType((ModuleNum==1 ? RF_MUX_TYPE_QUAD_15G : RF_MUX_TYPE_QUAD));

            testID = 10000 * ravenBrick + 1000 * ModuleNum + 100;
            value = RFDIAG.ReadMuxMonitor(ravenBrick, 1, RF_MUX_TEMP_1);
            GetTaskLimits("RF_MUX_TEMP_1", expected, loLimit, hiLimit,  expected, loLimit, hiLimit);
            IO.Print(commentString, "RF_MUX_TEMP_1, %s, Brick%i", MuxLabel[ModuleNum - 1], (UnsignedS)ravenBrick);
            TaskPass &= pDatalogger->DLog(testID,
                                          rfPin,
                                          using_sim ? expected : value,
                                          expected,
                                          loLimit,
                                          hiLimit,
                                          DLOG_SCALE_NONE,
                                          DLOG_UNIT_DEGREE,
                                          commentString,
                                          numDigits);
        } // for mux
#endif

        // Get Port Module Temperatures
        for( int ModuleNum = 1; ModuleNum <= 4; ModuleNum++ )
        {

            testID = 10000 * ravenBrick + 1000 * ModuleNum + 200;
            value = RFDIAG.ReadPortMonitor(ravenBrick, ModuleNum, RF_PORT_TEMP_4); // RF_PORT_TEMP_1 does not exist in RavenHVM replaced with RF_PORT_TEMP_4
            GetTaskLimits("RF_PORT_TEMP_4", expected, loLimit, hiLimit,  expected, loLimit, hiLimit);
            IO.Print(commentString, "RF_PORT_TEMP_4, PortModule%i, Brick%i", (UnsignedS)ModuleNum, (UnsignedS)ravenBrick);
            TaskPass &= pDatalogger->DLog(testID,
                                          rfPin,
                                          using_sim ? expected : value,
                                          expected,
                                          loLimit,
                                          hiLimit,
                                          DLOG_SCALE_NONE,
                                          DLOG_UNIT_DEGREE,
                                          commentString,
                                          numDigits);
        } // for port module
    } // for brick
    if(!TaskPass)
    {
        TaskSetupPassed = false;
    }

    RAVEN_TRACE("RAVENBase::CheckTempMonitors", "EXIT")
} // RAVENBase::CheckTempMonitors

// Check the SGS Kernal Version as read in Inventory.
// Call this from DCVTaskExecute method of the Cal/Check/Verify Setup tasks
//--------------------------------------------------------------------------------------------------------
void RAVENBase::CheckSGSKernalVersion()
{
    RAVEN_TRACE("RAVENBase::CheckSGSKernalVersion", "ENTER")

    int             testID = 45000;
    FloatS          value = SGSKernalVersion;
    FloatS          expected = 3.0;
    FloatS          loLimit = 3.0;
    FloatS          hiLimit = 100.0;
    StringS         commentString = "SGS Kernal Version";
    int             numDigits = 3;
    PinM            rfPin = IsDMDx ? "Slot21_RF_2" : "Slot229_RF_2";

    RAVEN_TRACE("RAVENBase::CheckSGSKernalVersion()", "")
    TaskPass &= pDatalogger->DLog(testID,
                                  rfPin,
                                  using_sim ? expected : value,
                                  expected,
                                  loLimit,
                                  hiLimit,
                                  DLOG_SCALE_NONE,
                                  DLOG_UNIT_NONE,
                                  commentString,
                                  numDigits);
    if(!TaskPass)
    {
        TaskSetupPassed = false;
    }

    RAVEN_TRACE("RAVENBase::CheckSGSKernalVersion", "EXIT")
} // RAVENBase::CheckSGSKernalVersion()


//--------------------------------------------------------------------------------------------------------
void  RAVENBase::StartTaskTimeTrace()
{

    time(&TaskStartTime);

} // TaskTimeStart

//--------------------------------------------------------------------------------------------------------
void  RAVENBase::EndTaskTimeTrace()
{
    char taskName[256];
    strncpy(taskName, GetExternalName(), 255);
    time(&TaskEndTime);
    double taskTime = difftime(TaskEndTime, TaskStartTime);
    if(TimeTrace == true) pDatalogger->DLogTestMessage(1, "%s time = %f\n", taskName, taskTime);

} // TaskTimeEnd

namespace {
	std::string formatFpgaRev(unsigned int rev) {
		int major = (rev & 0xfff0000) >> 16;
		int minor = (rev & 0x000ff00) >>  8;
		int bug   = (rev & 0x00000ff) >>  0;
		return std::to_string(major)+'.'+std::to_string(minor)+'.'+std::to_string(bug);
	}
}

//--------------------------------------------------------------------------------------------------------
//Dlog the x series hardware
void RAVENBase::X_Series_Inventory()
{
    RAVEN_TRACE("RAVENBase::X_Series_Inventory", "ENTER")

    cout << endl << 
    endl << "********************************************************************************" << endl;
    cout <<             "*************************    RAVEN System Inventory    **************************" << endl;
    cout <<             "********************************************************************************" << endl << endl;
    StringS dlogMessage;
    StringS ManuFactureString;
    StringS GeneratorTypeString;
    StringS GeneratorIDString;
    StringS GeneratorFirmWare;
    StringS GeneratorSerialNumber;
    StringS readString;
    StringS readPN;
    int commaCount, lastComma;
    int crPos;

    const int maxNumAwgSlots = 2; // One Source, not including the LO
    SWGsAreCalibrated = true;
    bool foundFirstAWG = false;

    for( int awgSlotIndex = 1; awgSlotIndex <=maxNumAwgSlots; awgSlotIndex++ )
    {
        //Skip empty slots
        RAVEN_TRACE("awgTesterBusSlot = RFDIAG.GetAWGSlot(awgSlotIndex);",  "CALL")
        IntS  awgTesterBusSlot = RFDIAG.GetAWGSlot(awgSlotIndex);  // RF32 xseries slots {9,10,13,21};
        LTXC::Core::Instrument *awg(LTXC::Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(awgTesterBusSlot));

        RAVEN_TRACE("awgSlotIndex", awgSlotIndex)
        RAVEN_TRACE("awgTesterBusSlot", awgTesterBusSlot)
	    if (!awg) 
		{
            continue;
		}
		const Core::InstrumentId &instId(awg->getId());
		{
			std::stringstream sstr;
			sstr <<awgTesterBusSlot<<" AWG instrId: "<<instId;
			RAVEN_TRACE("Reading slot", sstr.str().c_str());
		}

        //found Valid AWG
        SWGsAreInstalled = true;

        //Only dlog header for First AWG found
        if(!foundFirstAWG)
        {
            dlogMessage = StringS("***************************          AWG          ***************************\n");
            pDatalogger->DLogTestMessage(1, dlogMessage);
            foundFirstAWG = true;
        }

        RAVEN_TRACE("Part Number from Slot Should Be 974-1157 and is: ", StringS(instId.partNum().c_str()));

        dlogMessage = StringS("Slot ") + awgTesterBusSlot + StringS("\n");
        pDatalogger->DLogTestMessage(1, dlogMessage);

        // Part Number
		dlogMessage = StringS(("\t"+instId.partName()+" Part Number    "+instId.partNum()+"\n").c_str());
        pDatalogger->DLogTestMessage(1, dlogMessage);

        // Serial Number
		dlogMessage = StringS(("\t"+instId.partName()+" Serial Number  "+instId.serialNum()+"\n").c_str());
        pDatalogger->DLogTestMessage(1, dlogMessage);

        //Board Version
		dlogMessage = StringS(("\t"+instId.partName()+" Board Version  "+instId.variationId()+"\n").c_str());
        pDatalogger->DLogTestMessage(1, dlogMessage);

        //Board Revision
		dlogMessage = StringS(("\t"+instId.partName()+" Board Revision "+instId.revisionId()+"\n").c_str());
        pDatalogger->DLogTestMessage(1, dlogMessage);

        RAVEN_TRACE("Reading AWG Module and FPGA info", "");
		const Core::Instrument::InstrModList &mods(awg->getModules());
		for(int j(0); j < mods.size(); ++j) {
			const Core::InstrumentId &modId(mods[j]->getId());
			if (&modId != &instId) { // If a unique ID, display it.
				std::stringstream sstr;
				sstr<<"\t"<<instId.partName()<<" "<<mods[j]->getName()<<" ID "<<modId<<"\n";
				dlogMessage = StringS(sstr.str().c_str());
				pDatalogger->DLogTestMessage(1, dlogMessage);
			}
			const Core::FpgaList &fpgas(mods[j]->getFpgaList());
			for(int k(0); k < fpgas.size(); ++k) {
				std::stringstream sstr;
				sstr<<"\t"<<instId.partName()<<" FPGA "<<mods[j]->getName();
				if (mods[j]->getName() != fpgas[k]->getName()) sstr<<"-"<<fpgas[k]->getName();
				sstr<<" Revision "<<formatFpgaRev(fpgas[k]->getDesignRev())<<"\n";
				dlogMessage = StringS(sstr.str().c_str());
				pDatalogger->DLogTestMessage(1, dlogMessage);
			}
		}

        //Calibration State
        RAVEN_TRACE("Reading AWGHSB Calibration State", "CALLS")
        StiAwgHsb *awghsbDriver = (StiAwgHsb *)GetIDriverPointer(TH_SLOT_AWGHSB);
        StiAwgHsbBoard *awghsbboard  = awghsbDriver->GetBoard(awgTesterBusSlot);
        CCV_STATE  SWGCalStatus = awghsbboard->GetCalibrated();
        if(SWGCalStatus == CCV_PASSED)
        {
            dlogMessage = StringS("\tSWGHSB Cal State      CALIBRATED") + StringS("\n\n");
        }
        else
        {
            dlogMessage = StringS("\tSWGHSB Cal State      NOT Calibrated") + StringS("\n\n");
            SWGsAreCalibrated = false;
        }
        pDatalogger->DLogTestMessage(1, dlogMessage);
    } // for awgSlotIndex

	dlogMessage = StringS("***************************          DIG          ***************************\n");
    pDatalogger->DLogTestMessage(1, dlogMessage);

    const int maxNumDigSlots = RFDIAG.GetNumDIGs();  // DIGHSB<=4(2 per slot) DIGHB<=2(4 per slot)
    for( int digSlotIndex = 0; digSlotIndex < maxNumDigSlots; digSlotIndex++ )
    {
        // Skip empty slots
        if(RavenTrace) cout << "\tRFDIAG.GetDIGSlot(" << digSlotIndex << ")" << endl;
        IntS  digTesterBusSlot = RFDIAG.GetDIGSlot(digSlotIndex); // x-series DIGHSB slots {12,11,21,13};
        LTXC::Core::Instrument *dig(LTXC::Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(digTesterBusSlot));

        RAVEN_TRACE("digSlotIndex", digSlotIndex)
        RAVEN_TRACE("digTesterBusSlot", digTesterBusSlot)
	    if (!dig) 
		{
            continue;
		}
		const Core::InstrumentId &instId(dig->getId());
		{
			std::stringstream sstr;
			sstr <<digTesterBusSlot<<" DIG instrId: "<<instId;
			RAVEN_TRACE("Reading slot", sstr.str().c_str());
		}

        dlogMessage = StringS("Slot ") + digTesterBusSlot +  StringS("\n");
        pDatalogger->DLogTestMessage(1, dlogMessage);

        // Part Number
		dlogMessage = StringS(("\t"+instId.partName()+" Part Number    "+instId.partNum()+"\n").c_str());
        pDatalogger->DLogTestMessage(1, dlogMessage);

        // Serial Number
		dlogMessage = StringS(("\t"+instId.partName()+" Serial Number  "+instId.serialNum()+"\n").c_str());
        pDatalogger->DLogTestMessage(1, dlogMessage);

        //Board Version
		dlogMessage = StringS(("\t"+instId.partName()+" Board Version  "+instId.variationId()+"\n").c_str());
        pDatalogger->DLogTestMessage(1, dlogMessage);

        //Board Revision
		dlogMessage = StringS(("\t"+instId.partName()+" Board Revision "+instId.revisionId()+"\n").c_str());
        pDatalogger->DLogTestMessage(1, dlogMessage);

        RAVEN_TRACE("Reading DIG Module and FPGA info", "");
		const Core::Instrument::InstrModList &mods(dig->getModules());
		for(int j(0); j < mods.size(); ++j) {
			const Core::InstrumentId &modId(mods[j]->getId());
			if (&modId != &instId) { // If a unique ID, display it.
				std::stringstream sstr;
				sstr<<"\t"<<instId.partName()<<" "<<mods[j]->getName()<<" ID "<<modId<<"\n";
				dlogMessage = StringS(sstr.str().c_str());
				pDatalogger->DLogTestMessage(1, dlogMessage);
			}
			const Core::FpgaList &fpgas(mods[j]->getFpgaList());
			for(int k(0); k < fpgas.size(); ++k) {
				std::stringstream sstr;
				sstr<<"\t"<<instId.partName()<<" FPGA "<<mods[j]->getName();
				if (mods[j]->getName() != fpgas[k]->getName()) sstr<<"-"<<fpgas[k]->getName();
				sstr<<" Revision "<<formatFpgaRev(fpgas[k]->getDesignRev())<<"\n";
				dlogMessage = StringS(sstr.str().c_str());
				pDatalogger->DLogTestMessage(1, dlogMessage);
			}
		}

        //Digitizer Calibration State
        if(IsDIGHB)
        {
            // DIGHB does not require Calibration
        }
        else
        {
            // DIGHSB must be calibrated
            RAVEN_TRACE("Reading DIGHSB Calibration State", "")
            StiDigHsb *dighsbDriver = (StiDigHsb *)GetIDriverPointer(TH_SLOT_DIGHSB);
            StiDigHsbBoard *dighsbboard  = dighsbDriver->GetBoard(digTesterBusSlot);
            CCV_STATE  DIGHSBCalStatus = dighsbboard->GetCalibrated();
            if(DIGHSBCalStatus == CCV_PASSED)
            {
                dlogMessage = StringS("\tDIGHSB Cal State       CALIBRATED") + StringS("\n\n");
            }
            else
            {
                dlogMessage = StringS("\tDIGHSB Cal State       NOT CALIBRATED") + StringS("\n\n");
                DIGHSBsAreCalibrated = false;
            }
            pDatalogger->DLogTestMessage(1, dlogMessage);
        }
    } // for digSlotIndex

    //********************************************************************************************************************************************
    //***********************************                        RF Generators                          ******************************************
    //********************************************************************************************************************************************
    DlogGeneratorInfo();

    //********************************************************************************************************************************************
    //***********************************                        LO Generator                           ******************************************
    //********************************************************************************************************************************************

    //Generator options
    RAVEN_TRACE("RFDIAG.SendGeneratorCommand(RF_GENERATOR_5, RF_GENERATOR_ID);", "CALL")
    if(!using_sim) RFDIAG.SendGeneratorCommand(RF_GENERATOR_5, RF_GENERATOR_ID);

    RAVEN_TRACE("readString = RFDIAG.ReadGeneratorResponse(RF_GENERATOR_5);", "CALL")
    if(!using_sim) readString = RFDIAG.ReadGeneratorResponse(RF_GENERATOR_5);
    RAVEN_TRACE("readString", readString)

    //Parse the generator string
    for( commaCount = 0, crPos = 0; crPos < readString.Length() && commaCount < 3; crPos++ )
    {
        if(readString[crPos] == ',')
        {
            commaCount++;
            switch( commaCount )
            {
            case 1:
                ManuFactureString   = readString.Substring(0, crPos);  lastComma = crPos; break;
            case 2:
                GeneratorTypeString = readString.Substring(lastComma + 1, crPos - lastComma - 1); lastComma = crPos; break;
            case 3:
                GeneratorIDString   = readString.Substring(lastComma + 1, crPos - lastComma - 1);
                GeneratorFirmWare   = readString.Substring(crPos + 1, readString.Length()); break;
            } //Switch
        } //if = ","
    } //for commaCount

    //parse the serial number
    for( int charcount = 0; charcount < GeneratorIDString.Length(); charcount++ )
    {
        if(GeneratorIDString[charcount] == '/') GeneratorSerialNumber = GeneratorIDString.Substring(charcount + 1, GeneratorIDString.Length());
    }

    //Generator options
    PinM rfPin = IsDMDx ? "Slot21_RF_2" : "Slot229_RF_2";
    if(!using_sim) RF.DefineSetup("TestSetup", rfPin, RF_MEASURE);
    if(!using_sim) RF.ResolveSetup("TestSetup");

    if(!using_sim) RFDIAG.SendGeneratorCommand(RF_GENERATOR_5, RF_GENERATOR_OPTIONS_ID);
    StringS optString = "Sim GenOptions";
    if(!using_sim) optString = RFDIAG.ReadGeneratorResponse(RF_GENERATOR_5);
    RAVEN_TRACE("optString", optString)

    cout << "Generator ID 5" << endl;
    cout << "\tManufacture               " << ManuFactureString << endl;
    cout << "\tGenerator Type            " << GeneratorTypeString << endl;
    //cout<< "\tGeneratorIDString       " <<GeneratorIDString <<endl;
    cout << "\tGenerator FirmWare        " << GeneratorFirmWare << endl;
    cout << "\tGenerator Serial Number   " << GeneratorSerialNumber << endl;
    cout << "\tGenerator Options         " << optString << endl << endl;


    //****************************************************************************************************************************************
    //***********************************                    SGS Kernal Version                           ************************************
    //****************************************************************************************************************************************
    // Collect the SGS Kernal information in a file and read it
    // Line1: Description string
    // Line2: Version number
    system("modinfo sgshost | grep description | sed 's/description: *TODORemoveThis//' > /tmp/SGSVersionInfo.txt");
    system("modinfo sgshost | grep description | sed 's/.*v//' >> /tmp/SGSVersionInfo.txt");

    pDatalogger->DLogTestMessage(1, "SGS Kernal Information:");

    bool removeTempFile = true;
    char sgsDescription[512] = "Error - No SGS Host Info Found\n";
    FILE *fp;
    fp = fopen("/tmp/SGSVersionInfo.txt", "r");
    if(fp)
    {
        fgets(sgsDescription, 511, fp);
        fscanf(fp, "%f", &SGSKernalVersion); // note: SGSKernalVersion value is checked in DCV setup tasks by calling RAVENBase::CheckSGSKernalVersion()
        fclose(fp);
    }
    else
    {
        // datalog message that temporary file could not be opened.
        pDatalogger->DLogTestMessage(1, "Internal Software error: Could not find or open temporary file /tmp/SGSVersionInfo.txt");
        removeTempFile = false;
    }
    if(SGSKernalVersion < 3.0)
    {
        removeTempFile = false;
    }
    if(removeTempFile)
    {
        system("rm -f /tmp/SGSVersionInfo.txt");
    }

    dlogMessage = StringS("\t") + StringS(sgsDescription) + StringS("\n");
    pDatalogger->DLogTestMessage(1, dlogMessage);

    //*********************************************************************************************************************************************
    //***********************************                        RAVEN Bricks                             ******************************************
    //*********************************************************************************************************************************************
    dlogMessage = StringS("**************************           RAVEN Bricks          **********************\n");
    pDatalogger->DLogTestMessage(1, dlogMessage);
    UnsignedS CAGE = 7;         /* Default Values For Brick / Module / Cage */
    static UnsignedS Slot, Offset, Module;
    static StringS  SerialNum, PartNum, BoardVer, BoardRev;


    UnsignedS numBricks = RFDIAG.GetNumBricks();

    for( UnsignedS brickNum = 1, ravenBrick = 3-numBricks; brickNum <= numBricks; ++brickNum, ++ravenBrick )
    {

        IntS brickTesterBusSlot = RFDIAG.GetBrickSlot((RF_BRICK)((int)ravenBrick));
        if(brickTesterBusSlot < 0)
        {
            continue;                   //	if the slot is not there, then don't try for it
        }

        UnsignedS PortmoduleIndex = 1;
        UnsignedS MuxmoduleIndex = 1;

        //*********************************************************************************************************************************************
        //***********************************                   Module Support Board                         ******************************************
        //*********************************************************************************************************************************************

        dlogMessage = StringS("RAVEN Brick Number ") + ravenBrick;
        pDatalogger->DLogTestMessage(1, dlogMessage);

        // Part Number
        dlogMessage = StringS("\tBrick Part Number ") + SYSTEMDIAG.ReadPartNumber(brickTesterBusSlot) + StringS("\n");
        pDatalogger->DLogTestMessage(1, dlogMessage);

        // Serial Number
        dlogMessage = StringS("\tBrick Serial Number ") + SYSTEMDIAG.ReadSerialNumber(brickTesterBusSlot) + StringS("\n");
        pDatalogger->DLogTestMessage(1, dlogMessage);

        //Board Version
        dlogMessage = StringS("\tBrick Version ") + SYSTEMDIAG.ReadBoardVersion(brickTesterBusSlot) + StringS("\n");
        pDatalogger->DLogTestMessage(1, dlogMessage);

        //Board Revisiom
        dlogMessage = StringS("\tBrick Revision ") + SYSTEMDIAG.ReadBoardRevision(brickTesterBusSlot) + StringS("\n");
        pDatalogger->DLogTestMessage(1, dlogMessage);

        // FPGA Revisiom
        dlogMessage = StringS("\tModule Controller FPGA Revision ") + RFDIAG.GetFPGARevision(ravenBrick) + StringS("\n\n");
        pDatalogger->DLogTestMessage(1, dlogMessage);


        //**********************************************************************************************************************************************
        //***********************************                        Modules                              **********************************************
        //**********************************************************************************************************************************************

        for( UnsignedS moduleIndex = 1; moduleIndex <= 6; ++moduleIndex )
        {

            IntS brickTesterBusSlot = RFDIAG.GetBrickSlot( (RF_BRICK)((int)ravenBrick) );

            if(moduleIndex == 1 || moduleIndex == 2 || moduleIndex == 4 || moduleIndex == 5)  //port module
            {

                Offset = 0x10 + moduleIndex;
                dlogMessage = StringS("\tPort Module ") + PortmoduleIndex + StringS(" Serial Number  ") + SYSTEMDIAG.ReadSerialNumber(brickTesterBusSlot, Offset) + StringS("\n");
                pDatalogger->DLogTestMessage(1, dlogMessage);
                dlogMessage = StringS("\tPort Module ") + PortmoduleIndex + StringS(" Part Number    ") +  SYSTEMDIAG.ReadPartNumber(brickTesterBusSlot, Offset) + StringS("\n");
                pDatalogger->DLogTestMessage(1, dlogMessage);
                dlogMessage = StringS("\tPort Module ") + PortmoduleIndex + StringS(" Board Version  ") + SYSTEMDIAG.ReadBoardVersion(brickTesterBusSlot, Offset) + StringS("\n");
                pDatalogger->DLogTestMessage(1, dlogMessage);
                dlogMessage = StringS("\tPort Module ") + PortmoduleIndex + StringS(" Board Revsion  ") + SYSTEMDIAG.ReadBoardRevision(brickTesterBusSlot, Offset) + StringS("\n");
                pDatalogger->DLogTestMessage(1, dlogMessage);
                dlogMessage = StringS("\tPort Module ") + PortmoduleIndex + StringS(" CPLD Revision  ") + RFDIAG.GetPortCPLDRevision(ravenBrick, PortmoduleIndex) + StringS("\n\n");
                pDatalogger->DLogTestMessage(1, dlogMessage);
                ++PortmoduleIndex;
            }
            else if(moduleIndex == 3)
            {
                Offset = 0x10 + moduleIndex;
                dlogMessage = StringS("\tLO Mux Module ") + StringS(" Serial Number  ") + SYSTEMDIAG.ReadSerialNumber(brickTesterBusSlot, Offset) + StringS("\n");
                pDatalogger->DLogTestMessage(1, dlogMessage);
                dlogMessage = StringS("\tLO Mux Module ") + StringS(" Part Number    ") +  SYSTEMDIAG.ReadPartNumber(brickTesterBusSlot, Offset) + StringS("\n");
                pDatalogger->DLogTestMessage(1, dlogMessage);
                dlogMessage = StringS("\tLO Mux Module ") + StringS(" Board Version  ") + SYSTEMDIAG.ReadBoardVersion(brickTesterBusSlot, Offset) + StringS("\n");
                pDatalogger->DLogTestMessage(1, dlogMessage);
                dlogMessage = StringS("\tLO Mux Module ") + StringS(" Board Revision ") + SYSTEMDIAG.ReadBoardRevision(brickTesterBusSlot, Offset) + StringS("\n");
                pDatalogger->DLogTestMessage(1, dlogMessage);
                dlogMessage = StringS("\tLO Mux Module ") + StringS(" CPLD Revision  ") + RFDIAG.GetMuxCPLDRevision(ravenBrick, MuxmoduleIndex) + StringS("\n\n");
                pDatalogger->DLogTestMessage(1, dlogMessage);
                ++MuxmoduleIndex;
            }
            else  //mux module
            {
                Offset = 0x10 + moduleIndex;
                dlogMessage = StringS("\tSrc Mux Module ") + StringS(" Serial Number  ") + SYSTEMDIAG.ReadSerialNumber(brickTesterBusSlot, Offset) + StringS("\n");
                pDatalogger->DLogTestMessage(1, dlogMessage);
                dlogMessage = StringS("\tSrc Mux Module ") + StringS(" Part Number    ") +  SYSTEMDIAG.ReadPartNumber(brickTesterBusSlot, Offset) + StringS("\n");
                pDatalogger->DLogTestMessage(1, dlogMessage);
                dlogMessage = StringS("\tSrc Mux Module ") + StringS(" Board Version  ") + SYSTEMDIAG.ReadBoardVersion(brickTesterBusSlot, Offset) + StringS("\n");
                pDatalogger->DLogTestMessage(1, dlogMessage);
                dlogMessage = StringS("\tSrc Mux Module ") + StringS(" Board Revision ") + SYSTEMDIAG.ReadBoardRevision(brickTesterBusSlot, Offset) + StringS("\n");
                pDatalogger->DLogTestMessage(1, dlogMessage);
                dlogMessage = StringS("\tSrc Mux Module ") + StringS(" CPLD Revision  ") + RFDIAG.GetMuxCPLDRevision(ravenBrick, MuxmoduleIndex) + StringS("\n\n");
                pDatalogger->DLogTestMessage(1, dlogMessage);
                ++MuxmoduleIndex;
            }
        }
    } //For Brick

    dlogMessage = StringS("********************************************************************************\n\n");
    pDatalogger->DLogTestMessage(1, dlogMessage);


    RAVEN_TRACE("RAVENBase::X_Series_Inventory", "Exit")
} //end of X_Series_Inventory

//--------------------------------------------------------------------------------------------------------

/*void RAVENBase::ResetMuxesAndPorts()
{
    RAVEN_TRACE("RAVENBase::ResetMuxesAndPorts", "ENTER")

    int numBricks = RFDIAG.GetNumBricks();

    for( int brickNum = 1, ravenBrick = 3-numBricks; brickNum <= numBricks; ++brickNum, ++ravenBrick )
    {
        // ResetMuxMod - Resets the entire mux. Input is set to isolation. All dsas are set to 31.75dBm. All ports are terminated. A full FPGA reset is issued and the 10V power supplyu is enabled.
        RFDIAG.SetMuxType(RF_MUX_TYPE_QUAD_15G);
        RFDIAG.ResetMux(ravenBrick, 1);
        //RFDIAG.ResetMux(ravenBrick, 2);
        //RFDIAG.ResetMux(ravenBrick, 3);
        // Mux Isolation - tpham suggests this - not sure this is necessary since it should be done in ResetMux
        RFDIAG.SetMuxType(RF_MUX_TYPE_QUAD);
        BoolS1D termMux(4, true);
        //RFDIAG.SetMuxOutputTerminated(ravenBrick, 1, termMux);  // terminate the source mux on all ports to avoid isolation problems
        //RFDIAG.SetMuxOutputTerminated(ravenBrick, 2, termMux);  // terminate the source mux on all ports to avoid isolation problems
        RFDIAG.SetMuxOutputTerminated(ravenBrick, 1, termMux);  // terminate the LO mux on all ports to avoid isolation problems
                                                              // Reset PortMod - Sets up the port to a known state (port terminated, bypass amplifiers, discriminators, diplexers and filters)
        RFDIAG.ResetPort(ravenBrick, 1);
        RFDIAG.ResetPort(ravenBrick, 2);
        RFDIAG.ResetPort(ravenBrick, 3);
        RFDIAG.ResetPort(ravenBrick, 4);
        // Reset MSB - Disconnects all the output ports of the IF matrix by mux output # (1-4)
        RFDIAG.DisconnectIFMatrixOutput(ravenBrick, 1);
        RFDIAG.DisconnectIFMatrixOutput(ravenBrick, 2);
        RFDIAG.DisconnectIFMatrixOutput(ravenBrick, 3);
        RFDIAG.DisconnectIFMatrixOutput(ravenBrick, 4);
    }
    if(!using_sim) TIME.Wait(2e-3);

    RAVEN_TRACE("RAVENBase::ResetMuxesAndPorts", "EXIT")
} // ResetMuxesAndPorts() */

//--------------------------------------------------------------------------------------------------------
bool RAVENBase::ConfigureCalObject(RAVEN_DIAG_TYPE diagType)
{
    RAVEN_TRACE("RAVENBase::ConfigureCalObject", "ENTER")

       bool configStatus = false;
    bool resumeStatus = false;

    // Configure the Cal Object based on UserCalMode and EngineeringCalMode
    RAVEN_TRACE("taskConfigIPinML = GetTaskConfiguredPins", "CALL")
    const utl_IPinML taskConfigIPinML = GetTaskConfiguredPins(); // Get all pins that match the Hardware Type Attribute in Task Description
    PinML taskConfigPinML;
    GetPinMLFromIPinML(taskConfigIPinML, taskConfigPinML);
    RAVEN_TRACE("taskConfigPinML",   taskConfigPinML)

    // TODO: Remove SetupCalObject feature. In SMC+ on phoenix, taskConfigPinML=UTL_VOID and SetupCalObject crashes - as of 9/14/2011
    if(taskConfigPinML == UTL_VOID) throw TaskIncompleteException("GetPinMLFromIPinML(taskConfigIPinML, taskConfigPinML ) returned taskConfigPinML = UTL_VOID");

    RAVEN_TRACE("resumeIsAvailable = pRAVENCalObj->IsResumeAvailable();", "CALL")
    BoolS resumeIsAvailable = pRAVENCalObj->IsResumeAvailable(); // false until implemented
    RAVEN_TRACE("resumeIsAvailable",   resumeIsAvailable)

    // Determine UserCalMode based on ForceFullCal and ResumeCal Global Options
    RAVEN_TRACE("diagType",  diagType)
    if(diagType == RAVEN_DIAG_TYPE_CAL)
    {
        if(ResumeCal == true && resumeIsAvailable == true)
        {
            UserCalMode = RF_CALIBRATION_RESUME_CAL;
            UserCalModeString = "RESUME";
        }
        else
        {
            if(ForceFullCal == true)
            {
                UserCalMode = RF_CALIBRATION_FULL_CAL;
                UserCalModeString = "FULL";
            }
            else
            {
                UserCalMode = RF_CALIBRATION_SMART_CAL;
                UserCalModeString = "SMART";
            }
        }
    }
    else
    {
        UserCalMode = RF_CALIBRATION_VERIFY;
        UserCalModeString = "FULL";
    }
    RAVEN_TRACE("UserCalMode",  UserCalMode)
    RAVEN_TRACE("UserCalModeString",  UserCalModeString)

    RAVEN_TRACE("UseServiceFFF",  UseServiceFFF)
    RAVEN_TRACE("UseDefaultFFF",  UseDefaultFFF)

    RAVEN_TRACE("SetupCalObject", "CALL")
    resumeStatus = pRAVENCalObj->SetupCalObject(UserCalMode, taskConfigPinML, UseServiceFFF, UseDefaultFFF);
    RAVEN_TRACE("resumeStatus",  resumeStatus)
    // TODO: UserCalMode, taskConfigPinML, calFactorType Arguments not handled yet by calobject.
    // TODO: ResumeCal not handled yet by calobject

    if(UserCalMode == RF_CALIBRATION_RESUME_CAL && resumeStatus == false) 
        throw TaskIncompleteException("Setup Cal Object can not Resume.");

    RAVEN_TRACE("configStatus = taskConfigPinML.ValidGroup();", "CALL")
    configStatus = taskConfigPinML.ValidGroup();
    RAVEN_TRACE("configStatus",  configStatus)

    if(configStatus == false) 
    {
        throw TaskIncompleteException("Setup Cal Object returned an Invalid Port Group");
    }

    // Determine EngineeringCalMode based on DoSerialMeasure characterization parameter
    RAVEN_TRACE("DoSerialMeasure",  DoSerialMeasure)
    if(DoSerialMeasure == true)
    {
        EngineeringCalMode = RF_ENG_CAL_SERIAL;
        EngineeringCalModeString = "SERIAL";
    }
    else
    {
        EngineeringCalMode = RF_ENG_CAL_PARALLEL;
        EngineeringCalModeString = "PARALLEL";
    }
    RAVEN_TRACE("EngineeringCalMode",  EngineeringCalMode)
    RAVEN_TRACE("EngineeringCalModeString",  EngineeringCalModeString)

    RAVEN_TRACE("LoadEngineeringCalMode", "CALL")
    pRAVENCalObj->LoadEngineeringCalMode(EngineeringCalMode);  // SERIAL or PARALLEL

    RAVEN_TRACE("RAVENBase::ConfigureCalObject", "EXIT")
    return( configStatus );
} // ConfigureCalObject()

//--------------------------------------------------------------------------------------------------------
fffMap MapFFFToOnePortPerModule(fffMap origMap)
{

    bool mapFFFTrace = false;
    if(mapFFFTrace) cout << "Executing -> " << "RAVENBase::MapFFFToOnePortPerModule " << endl;

    doubleSet origFreqList, newFreqList;
    fffMapIter mapIter;
    doubleSet portFreqSets[8];  //used to filter out duplicate frequencies
    for( mapIter = origMap.begin(); mapIter != origMap.end(); mapIter++ )
    {

        unsigned short portNum = (*mapIter).first.first; //the first element is the port number
        origFreqList = (*mapIter).second; //the second element is the port Frequency List
        if(mapFFFTrace)	cout << " portNum= " << (*mapIter).first.first << ", mapIter.second " << endl;

        //keep track of the frequencies for the port associated with this module
        doubleSet::iterator origFreqListIter;
        //iterate through the map and populate the sets corresponding to each port module.  Sets do not allow duplicates
        switch( portNum )
        {
        case 1:
        case 9:
        case 17:
        case 25:
            {    //loop through all the frequencies for this port and add it to the set
                for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ )
                {
                    if(mapFFFTrace)	cout << "Adding " <<  *origFreqListIter << "to set 0" << endl;
                    portFreqSets[0].insert(*origFreqListIter);
                }
                break;
            }
        case 2:
        case 10:
        case 18:
        case 26:
            {    //loop through all the frequencies for this port and add it to the set
                for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ )
                {
                    if(mapFFFTrace)	cout << "Adding " <<  *origFreqListIter << "to set 1" << endl;
                    portFreqSets[1].insert(*origFreqListIter);
                }
                break;
            }
        case 3:
        case 11:
        case 19:
        case 27:
            {   //loop through all the frequencies for this port and add it to the set
                for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ )
                {
                    if(mapFFFTrace)	cout << "Adding " <<  *origFreqListIter << "to set 2" << endl;
                    portFreqSets[2].insert(*origFreqListIter);
                }
                break;
            }
        case 4:
        case 12:
        case 20:
        case 28:
            {   //loop through all the frequencies for this port and add it to the set
                for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ )
                {
                    if(mapFFFTrace)	cout << "Adding " <<  *origFreqListIter << "to set 3" << endl;
                    portFreqSets[3].insert(*origFreqListIter);
                }
                break;
            }
        case 5:
        case 13:
        case 21:
        case 29:
            {   //loop through all the frequencies for this port and add it to the set
                for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ )
                {
                    if(mapFFFTrace)	cout << "Adding " <<  *origFreqListIter << "to set 4" << endl;
                    portFreqSets[4].insert(*origFreqListIter);
                }
                break;
            }
        case 6:
        case 14:
        case 22:
        case 30:
            {   //loop through all the frequencies for this port and add it to the set
                for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ )
                {
                    if(mapFFFTrace)	cout << "Adding " <<  *origFreqListIter << "to set 5" << endl;
                    portFreqSets[5].insert(*origFreqListIter);
                }
                break;
            }
        case 7:
        case 15:
        case 23:
        case 31:
            {   //loop through all the frequencies for this port and add it to the set
                for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ )
                {
                    if(mapFFFTrace)	cout << "Adding " <<  *origFreqListIter << "to set 6" << endl;
                    portFreqSets[6].insert(*origFreqListIter);
                }
                break;
            }
        case 8:
        case 16:
        case 24:
        case 32:
            {   //loop through all the frequencies for this port and add it to the set
                for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ )
                {
                    if(mapFFFTrace)	cout << "Adding " <<  *origFreqListIter << "to set 7" << endl;
                    portFreqSets[7].insert(*origFreqListIter);
                }
                break;
            }
        default:
            if(mapFFFTrace)	cout << " failure" << endl;
            // do nothing
        } //switch
    } //mapiter
      // now all the sets are loaded with the frequencies we can create an fffmap to pass back to the calObj
    fffMap newMap;

    for( int i = 1; i <= 8; i++ )
    {
        doubleSet::iterator portFreqSetIter;
        newFreqList.clear();
        for( portFreqSetIter = portFreqSets[i - 1].begin(); portFreqSetIter != portFreqSets[i - 1].end(); portFreqSetIter++ ) newFreqList.insert(*portFreqSetIter);
        if(!newFreqList.empty()) newMap[pair<int, int>(i, 0)] = newFreqList; //ports 1-8 correspond to the first port on each of the port modules
    }

    return newMap;
} // end MapFFFToOnePortPerModule
//--------------------------------------------------------------------------------------------------------
fffMap MapFFFToOnePortPerModuleLessThan100MHz(fffMap origMap)
{

    bool mapFFFTrace = false;
    if(mapFFFTrace) cout << "Executing -> " << "RAVENBase::MapFFFToOnePortPerModuleLessThan100MHz " << endl;

    fffMap newMap = MapFFFToOnePortPerModuleWithRestrictionsBelow6GHz(origMap, RF_CAL_FREQUENCY_LESS_THAN_100MHZ);

    return newMap;
} // end MapFFFToOnePortPerModuleLessThan100MHz

//--------------------------------------------------------------------------------------------------------
fffMap MapFFFToOnePortPerModuleGreaterThanOrEqual100MHzBelow6GHz(fffMap origMap)
{

    bool mapFFFTrace = false;
    if(mapFFFTrace) cout << "Executing -> " << "RAVENBase::MapFFFToOnePortPerModuleGreaterThanOrEqual100MHzBelow6GHz " << endl;

    fffMap newMap = MapFFFToOnePortPerModuleWithRestrictionsBelow6GHz(origMap, RF_CAL_FREQUENCY_GREATER_THAN_OR_EQUAL_100MHZ);

    return newMap;
} // end MapFFFToOnePortPerModuleGreaterThanOrEqual100MHzBelow6GHz


//--------------------------------------------------------------------------------------------------------
fffMap MapFFFToOnePortPerModuleWithRestrictionsBelow6GHz(fffMap origMap, RF_CAL_FREQUENCY_RESTRICTION restriction)
{

    bool mapFFFTrace = false;
    if(mapFFFTrace) cout << "Executing -> " << "RAVENBase::OnePortPerModuleWithRestriction " << endl;

    doubleSet origFreqList, newFreqList;
    fffMapIter mapIter;
    doubleSet portFreqSets[8];  //used to filter out duplicate frequencies
    for( mapIter = origMap.begin(); mapIter != origMap.end(); mapIter++ )
    {

        unsigned short portNum = (*mapIter).first.first; //the first element is the port number
        origFreqList = (*mapIter).second; //the second element is the port Frequency List
        if(mapFFFTrace)	cout << " portNum= " << (*mapIter).first.first << ", mapIter.second " << endl;

        //keep track of the frequencies for the port associated with this module
        doubleSet::iterator origFreqListIter;

        if(restriction == RF_CAL_FREQUENCY_LESS_THAN_100MHZ)
        {
            // remove greater than or equal to 100MHz
            for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ ) if(*origFreqListIter >= 100e6) origFreqList.erase(*origFreqListIter);
        }
        else if(restriction == RF_CAL_FREQUENCY_GREATER_THAN_OR_EQUAL_100MHZ)
        {
            // remove above 100MHz
            for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ ) if(*origFreqListIter < 100e6  || *origFreqListIter > 6e9) origFreqList.erase(*origFreqListIter);
        }
        else // ( restriction==RF_CAL_FREQUENCY_RESTRICTION_LAST  )
        {
            // remove above 6GHz
            for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ ) if((*origFreqListIter > 6e9) && (gRAVENLimitFocusedFrequenciesTo6GHz == true)) origFreqList.erase(*origFreqListIter);
        }

        //iterate through the map and populate the sets corresponding to each port module.  Sets do not allow duplicates
        switch( portNum )
        {
        case 1:
        case 9:
        case 17:
        case 25:
            {    //loop through all the frequencies for this port and add it to the set
                for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ )
                {
                    if(mapFFFTrace)   cout << "Adding " <<  *origFreqListIter << "to set 0" << endl;
                    portFreqSets[0].insert(*origFreqListIter);
                }
                break;
            }
        case 2:
        case 10:
        case 18:
        case 26:
            {    //loop through all the frequencies for this port and add it to the set
                for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ )
                {
                    if(mapFFFTrace)	cout << "Adding " <<  *origFreqListIter << "to set 1" << endl;
                    portFreqSets[1].insert(*origFreqListIter);
                }
                break;
            }
        case 3:
        case 11:
        case 19:
        case 27:
            {   //loop through all the frequencies for this port and add it to the set
                for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ )
                {
                    if(mapFFFTrace)	cout << "Adding " <<  *origFreqListIter << "to set 2" << endl;
                    portFreqSets[2].insert(*origFreqListIter);
                }
                break;
            }
        case 4:
        case 12:
        case 20:
        case 28:
            {   //loop through all the frequencies for this port and add it to the set
                for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ )
                {
                    if(mapFFFTrace)	cout << "Adding " <<  *origFreqListIter << "to set 3" << endl;
                    portFreqSets[3].insert(*origFreqListIter);
                }
                break;
            }
        case 5:
        case 13:
        case 21:
        case 29:
            {   //loop through all the frequencies for this port and add it to the set
                for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ )
                {
                    if(mapFFFTrace)	cout << "Adding " <<  *origFreqListIter << "to set 4" << endl;
                    portFreqSets[4].insert(*origFreqListIter);
                }
                break;
            }
        case 6:
        case 14:
        case 22:
        case 30:
            {   //loop through all the frequencies for this port and add it to the set
                for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ )
                {
                    if(mapFFFTrace)	cout << "Adding " <<  *origFreqListIter << "to set 5" << endl;
                    portFreqSets[5].insert(*origFreqListIter);
                }
                break;
            }
        case 7:
        case 15:
        case 23:
        case 31:
            {   //loop through all the frequencies for this port and add it to the set
                for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ )
                {
                    if(mapFFFTrace)	cout << "Adding " <<  *origFreqListIter << "to set 6" << endl;
                    portFreqSets[6].insert(*origFreqListIter);
                }
                break;
            }
        case 8:
        case 16:
        case 24:
        case 32:
            {   //loop through all the frequencies for this port and add it to the set
                for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ )
                {
                    if(mapFFFTrace)	cout << "Adding " <<  *origFreqListIter << "to set 7" << endl;
                    portFreqSets[7].insert(*origFreqListIter);
                }
                break;
            }
        default:
            if(mapFFFTrace)	cout << " failure" << endl;
            // do nothing
        } //switch
    } //mapiter
      // now all the sets are loaded with the frequencies we can create an fffmap to pass back to the calObj
    fffMap newMap;

    for( int i = 1; i <= 8; i++ )
    {
        doubleSet::iterator portFreqSetIter;
        newFreqList.clear();
        for( portFreqSetIter = portFreqSets[i - 1].begin(); portFreqSetIter != portFreqSets[i - 1].end(); portFreqSetIter++ ) newFreqList.insert(*portFreqSetIter);
        if(!newFreqList.empty()) newMap[pair<int, int>(i, 0)] = newFreqList; //ports 1-8 correspond to the first port on each of the port modules
    }

    return newMap;
} // end OnePortPerModuleWithRestriction


//--------------------------------------------------------------------------------------------------------
fffMap MapFFFForScaSrcStage0(fffMap origMap) // Map all the odd Brick's freqs to Port1,  all the even Brick's freqs to Port2
{

    //bool mapFFFTrace = false;
    bool mapFFFTrace = false;
    if(mapFFFTrace) cout << "Executing -> " << "RAVENBase::PlotFloatS2DArray " << endl;
    if(mapFFFTrace) cout << "gRAVENLimitFocusedFrequenciesTo6GHz = " << gRAVENLimitFocusedFrequenciesTo6GHz << endl;

    doubleSet portFreqList, newFreqList;
    fffMapIter mapIter;
    doubleSet portFreqSets[2];  //used to filter out duplicate frequencies
    for( mapIter = origMap.begin(); mapIter != origMap.end(); mapIter++ )
    {

        unsigned short portNum = (*mapIter).first.first; //the first element is the port number
        portFreqList = (*mapIter).second; //the second element is the port Frequency List
        if(mapFFFTrace)	cout << " portNum= " << (*mapIter).first.first << ", mapIter.second " << endl;

        //keep track of the frequencies for the port associated with this module
        doubleSet::iterator portFreqListIter;

        //iterate through the map and populate the sets corresponding to each port module.  Sets do not allow duplicates
        switch( portNum )
        {
        case 2:
        case 4:
        case 6:
        case 8:
        case 10:
        case 12:
        case 14:
        case 16:
        case 18:
        case 20:
        case 22:
        case 24:
        case 26:
        case 28:
        case 30:
        case 32:
            {    //loop through all the frequencies for this port and add it to the set
                for( portFreqListIter = portFreqList.begin(); portFreqListIter != portFreqList.end(); portFreqListIter++ )
                {
                    // insert frequencies less than or equal to 6GHz
                    if(*portFreqListIter <= 6.0e9  || gRAVENLimitFocusedFrequenciesTo6GHz == false)
                    {
                        if(mapFFFTrace)	cout << "Adding " <<  *portFreqListIter << "to set 0" << endl;
                        portFreqSets[0].insert(*portFreqListIter);
                    }
                }
                break;
            }
        case 1:
        case 3:
        case 5:
        case 7:
        case 9:
        case 11:
        case 13:
        case 15:
        case 17:
        case 19:
        case 21:
        case 23:
        case 25:
        case 27:
        case 29:
        case 31:
            {    //loop through all the frequencies for this port and add it to the set
                for( portFreqListIter = portFreqList.begin(); portFreqListIter != portFreqList.end(); portFreqListIter++ )
                {
                    // insert frequencies less than or equal to 6GHz
                    if(*portFreqListIter <= 6.0e9 || gRAVENLimitFocusedFrequenciesTo6GHz == false)
                    {
                        if(mapFFFTrace)	cout << "Adding " <<  *portFreqListIter << "to set 1" << endl;
                        portFreqSets[1].insert(*portFreqListIter);
                    }
                }
                break;
            }
        default:
            if(mapFFFTrace)	cout << " failure" << endl;
            // do nothing
        } //switch
    } //mapiter
      // now all the sets are loaded with the frequencies we can create an fffmap to pass back to the calObj
    fffMap newMap;

    for( int i = 1; i <= 2; i++ )
    {
        doubleSet::iterator portFreqSetIter;
        newFreqList.clear();
        for( portFreqSetIter = portFreqSets[i % 2].begin(); portFreqSetIter != portFreqSets[i % 2].end(); portFreqSetIter++ ) newFreqList.insert(*portFreqSetIter);
        if(!newFreqList.empty()) newMap[pair<int, int>(i, 0)] = newFreqList;
    }

    return newMap;
} // end MapFFFToOnePortPerModule



//--------------------------------------------------------------------------------------------------------
//Remove all frequencies greater than 6GMhz
fffMap MapFFFRemoveAbove6GHz(fffMap origMap)
{

    bool mapFFFTrace = false;
    if(mapFFFTrace) cout << "Executing -> " << "MapFFFRemoveAbove6GHz " << endl;

    doubleSet *pOrigFreqList;
    fffMapIter mapIter;

    for( mapIter = origMap.begin(); mapIter != origMap.end(); mapIter++ )
    {
        unsigned short portNum = (*mapIter).first.first; //the first element is the port number
        pOrigFreqList = &(*mapIter).second; //the second element is the port Frequency List
        doubleSet::iterator myFreqIter;
        for( myFreqIter = pOrigFreqList->begin(); myFreqIter != pOrigFreqList->end(); myFreqIter++ )
        {

            if(mapFFFTrace) cout << "Frequency iterator Freq" "<< *myFreqIter " << endl;
            if((*myFreqIter > 6e9) && (gRAVENLimitFocusedFrequenciesTo6GHz == true))
            {

                if(mapFFFTrace) cout << "Removing Frequency " << *myFreqIter << endl;
                pOrigFreqList->erase(*myFreqIter);
            }
        }
    } //mapiter

    return origMap;
} // end MapFFFRemoveAbove6GHz


//--------------------------------------------------------------------------------------------------------
//Remove all frequencies less than  6Ghz
//Remove all frequencies greater thanm 8Ghz
fffMap MapFFFRemoveBelow6GHz_CombineAllFreqsSinglePin(fffMap origMap)  // TODO: This looks the same as MapFFFRemoveBelow6GHzAbove8Ghz()
{

    bool mapFFFTrace = false;
    if(mapFFFTrace) cout << "Executing -> " << "MapFFFRemoveBelow6GHz_CombineAllFreqsSinglePin " << endl;

    doubleSet *pOrigFreqList;
    fffMapIter mapIter;

    for( mapIter = origMap.begin(); mapIter != origMap.end(); mapIter++ )
    {
        unsigned short portNum = (*mapIter).first.first; //the first element is the port number
        pOrigFreqList = &(*mapIter).second; //the second element is the port Frequency List

        doubleSet::iterator myFreqIter;
        for( myFreqIter = pOrigFreqList->begin(); myFreqIter != pOrigFreqList->end(); myFreqIter++ ) if(*myFreqIter <= 6e9 || *myFreqIter > 8e9) pOrigFreqList->erase(*myFreqIter);
    } //mapiter

    return origMap;
} // end MapFFFRemoveBelow6GHz_CombineAllFreqsSinglePin


//--------------------------------------------------------------------------------------------------------
//Remove all frequencies less than 100MHzGhz
//Remove all frequencies greater than 6Ghz
fffMap MapFFFRemoveBelow100MHzAbove6GHz(fffMap origMap)
{

    bool mapFFFTrace = false;
    if(mapFFFTrace) cout << "Executing -> " << "MapFFFRemoveBelow10MHzAbove6GHz " << endl;

    doubleSet *pOrigFreqList;
    fffMapIter mapIter;


    for( mapIter = origMap.begin(); mapIter != origMap.end(); mapIter++ )
    {
        unsigned short portNum = (*mapIter).first.first; //the first element is the port number
        pOrigFreqList = &(*mapIter).second; //the second element is the port Frequency List
        doubleSet::iterator myFreqIter;
        for( myFreqIter = pOrigFreqList->begin(); myFreqIter != pOrigFreqList->end(); myFreqIter++ ) if((*myFreqIter < 100e6) || ((*myFreqIter > 6e9) && (gRAVENLimitFocusedFrequenciesTo6GHz == true))) pOrigFreqList->erase(*myFreqIter);
    } //mapiter

    return origMap;
} // end MapFFFRemoveBelow100MHzAbove6GHz


//--------------------------------------------------------------------------------------------------------
//Remove all frequencies less than 300MHzGhz
//Remove all frequencies greater than 6Ghz
fffMap MapFFFRemoveBelow300MHzAbove6GHz(fffMap origMap)
{

    bool mapFFFTrace = false;
    if(mapFFFTrace) cout << "Executing -> " << "MapFFFRemoveBelow10MHzAbove6GHz " << endl;

    doubleSet *pOrigFreqList;
    fffMapIter mapIter;


    for( mapIter = origMap.begin(); mapIter != origMap.end(); mapIter++ )
    {
        unsigned short portNum = (*mapIter).first.first; //the first element is the port number
        pOrigFreqList = &(*mapIter).second; //the second element is the port Frequency List
        doubleSet::iterator myFreqIter;
        for( myFreqIter = pOrigFreqList->begin(); myFreqIter != pOrigFreqList->end(); myFreqIter++ ) if((*myFreqIter < 300e6) || ((*myFreqIter > 6e9) && (gRAVENLimitFocusedFrequenciesTo6GHz == true))) pOrigFreqList->erase(*myFreqIter);
    } //mapiter

    return origMap;
} // end MapFFFRemoveBelow100MHzAbove6GHz


//--------------------------------------------------------------------------------------------------------
//Remove all frequencies greater than or equal to  100Mhz
fffMap MapFFFRemoveAbove100MHz(fffMap origMap)
{

    bool mapFFFTrace = false;
    if(mapFFFTrace) cout << "Executing -> " << "MapFFFRemoveAbove100MHz " << endl;

    doubleSet *pOrigFreqList;
    fffMapIter mapIter;

    for( mapIter = origMap.begin(); mapIter != origMap.end(); mapIter++ )
    {
        unsigned short portNum = (*mapIter).first.first; //the first element is the port number
        pOrigFreqList = &(*mapIter).second; //the second element is the port Frequency List
        if(mapFFFTrace) cout << "portNum = " << portNum << ", Frequencies = ";
        doubleSet::iterator myFreqIter;
        for( myFreqIter = pOrigFreqList->begin(); myFreqIter != pOrigFreqList->end(); myFreqIter++ )
        {
            if(mapFFFTrace) cout << *myFreqIter;
            if(*myFreqIter >= 100e6)
            {
                if(mapFFFTrace) cout << "Erase";
                pOrigFreqList->erase(*myFreqIter);
            }
            if(mapFFFTrace) cout <<  ", ";
        }
        if(mapFFFTrace) cout << endl;
    } //mapiter

    return origMap;
} // end MapFFFRemoveAbove100MHz


//--------------------------------------------------------------------------------------------------------
bool RAVENBase::DownConvert_Connect(PinML& trigOutPins)
{

    RAVEN_TRACE("RAVENBase::DownConvert_Connect", "ENTER")
    RAVEN_TRACE("trigOutPins", trigOutPins)

    DownConvertTrigOutPins = trigOutPins;

    RFDIAG.ConnectTrigger(DownConvertTrigOutPins);
    RAVEN_TRACE("\tDownConvertTrigOutPins",  DownConvertTrigOutPins)

    RAVEN_TRACE("RAVENBase::DownConvert_Connect", "EXIT")
    return( true );
} // DownConvert_Connect


//--------------------------------------------------------------------------------------------------------
bool RAVENBase::DownConvert_SetupForLooping(RF_RCV_PATH msrPath, PinML& msrPorts, UnsignedS& numLoops, UnsignedS capturesPerLoop, FloatS& ifFreq, FloatS& sampleFreq, UnsignedS& numUtps, unsigned int ddcCaptureSize, BoolS syncDDC, BoolS utpSync, BoolS isSwept)
{
    RAVEN_TRACE("RAVENBase::DownConvert_SetupForLooping", "ENTER")
    RAVEN_TRACE("msrPath", msrPath)
    RAVEN_TRACE("msrPorts", msrPorts)
    RAVEN_TRACE("numLoops", numLoops)
    RAVEN_TRACE("capturesPerLoop", capturesPerLoop)
    RAVEN_TRACE("ifFreq", ifFreq)
    RAVEN_TRACE("sampleFreq", sampleFreq)
    RAVEN_TRACE("numUtps", numUtps)
    RAVEN_TRACE("ddcCaptureSize", ddcCaptureSize)
    RAVEN_TRACE("syncDDC", syncDDC)
    RAVEN_TRACE("utpSync", utpSync)
    RAVEN_TRACE("isSwept", isSwept)

    DownConvertMsrPath = msrPath;
    DownConvertMsrPorts = msrPorts;
    DownConvertNumLoops = numLoops;

    // Override values using values that are not 0
    if(Override_DownConvertIfFreq > 0.0) DownConvertIfFreq = Override_DownConvertIfFreq;
    else DownConvertIfFreq = ifFreq;

    if(Override_DownConvertSampleFreq > 0.0) DownConvertSampleFreq = Override_DownConvertSampleFreq;
    else DownConvertSampleFreq = sampleFreq;

    if(Override_DownConvertNumUtps > 0) DownConvertNumUtps = Override_DownConvertNumUtps;
    else DownConvertNumUtps = numUtps;

    if(Override_DownConvertCapturesPerLoop > 0) DownConvertCapturesPerLoop = Override_DownConvertCapturesPerLoop;
    else DownConvertCapturesPerLoop = capturesPerLoop;

    if(Override_DownConvertCaptureSize > 0) ddcCaptureSize = Override_DownConvertCaptureSize;

    if(ExpandedDatalog)
    {
        cout << "\tddcCaptureSize = " << ddcCaptureSize << endl;
        cout << "\tDownConvertIfFreq = " << DownConvertIfFreq << endl;
        cout << "\tDownConvertSampleFreq = " << DownConvertSampleFreq << endl;
        cout << "\tDownConvertNumUtps = " << DownConvertNumUtps << endl;
        cout << "\tDownConvertNumLoops = " << DownConvertNumLoops << endl;
        cout << "\tDownConvertCapturesPerLoop = " << DownConvertCapturesPerLoop << endl;
    }

    // Calculate DownConvert Settings
    FloatS digitizerSampleRate = DownConvertSampleFreq;
    UnsignedS downConvertCaptureSize = ddcCaptureSize; // default is 16;
    UnsignedS complexDataMultiplier = 2;
    DownConvertCaptureTime = ((double)(downConvertCaptureSize * DownConvertNumUtps) / DownConvertSampleFreq); // Acquisition time of numUtps times
    DownConvertUtpTime = ((double)(downConvertCaptureSize) / DownConvertSampleFreq);  // Acquistion time of one UTP
    DownConvertNumCaptures = DownConvertCapturesPerLoop * DownConvertNumLoops; // number of digitizer loops required.  loop counter for digitizer
    DownConvertDigM = (int)(downConvertCaptureSize * DownConvertIfFreq / digitizerSampleRate); // num cycles per UTP
    DownConvertDigN = downConvertCaptureSize * complexDataMultiplier; // number of physical samples in memory to read back for one UTP
    DownConvertNumMsrPorts =  msrPorts.GetNumPins();
    FloatS digitizerIfFreq = DownConvertIfFreq;
    if(RavenTrace)
    {
        cout << "\tdownConvertCaptureSize = " << downConvertCaptureSize << endl;
        cout << "\tcomplexDataMultiplier = " << complexDataMultiplier << endl;
        cout << "\tDownConvertCaptureTime = " << DownConvertCaptureTime << endl;
        cout << "\tDownConvertUtpTime = " << DownConvertUtpTime << endl;
        cout << "\tDownConvertNumCaptures = " << DownConvertNumCaptures << endl;
        cout << "\tDownConvertDigM(num cycles/UTP) = " << DownConvertDigM << endl;
        cout << "\tDownConvertDigN(num samples/UTP) = " << DownConvertDigN << endl;
    }

    //
    // setup dummy measure
    //
    if(utpSync)   // vector or swept
    {
        if(!isSwept)
        {
            if(RavenTrace) cout << "\tDummy RFDIAG.SetMeasureUser( " << DownConvertMsrPorts << "," << DownConvertMsrPath << ", RF_INCIDENT," << 0.0 << "," << 100e6 << "," << DownConvertIfFreq << ", RF_FILTER_LOW_PASS, 45.0e6, UTL_VOID);" << endl;
            RFDIAG.SetMeasureUser(DownConvertMsrPorts, DownConvertMsrPath, RF_INCIDENT, 0.0, RAVENBase::minFrequency, -DownConvertIfFreq, RF_FILTER_LOW_PASS, 40.0e6, UTL_VOID);
        }
    }
    else  // scalar
    {
        if(RavenTrace) cout << "\tDummy RFDIAG.SetMeasureUser( " << DownConvertMsrPorts << "," << DownConvertMsrPath << ", RF_SCALAR," << 0.0 << "," << 10e6 << "," << DownConvertIfFreq << ", RF_FILTER_LOW_PASS, 45.0e6, UTL_VOID, RF_IF_PATH_THRU);" << endl;
        RFDIAG.SetMeasureUser(DownConvertMsrPorts, DownConvertMsrPath, RF_SCALAR, 0.0, RAVENBase::minFrequency, DownConvertLOOffset, RF_FILTER_LOW_PASS, 45.0e6, UTL_VOID, RF_IF_PATH_GAIN);
    }

    //
    // setup digitizer
    //
    if(isSwept)
    {
        if(RavenTrace) cout << "\tRF.SetDigitizer( " << DownConvertMsrPorts << ", " << digitizerSampleRate << ", UTL_VOID, " << downConvertCaptureSize << ",DSP_FILTER_BYPASS, 100e6, RF_HIGH_PRECISION, " << DownConvertNumUtps << ", RF_AVERAGE_UTP, " << DownConvertNumCaptures << ", " << digitizerIfFreq << ", RF_IF_FREQUENCY, 0.0," << syncDDC << ", " << utpSync << " );" << endl;
        //RF.SetDigitizer (DownConvertMsrPorts, 204.8e6, 64, downConvertCaptureSize, DSP_FILTER_BYPASS, 999.0e6, RF_HIGH_PRECISION, DownConvertNumUtps, RF_AVERAGE_UTP, DownConvertNumCaptures, digitizerIfFreq, RF_IF_FREQUENCY, 0.0, syncDDC, utpSync);
        if(!using_sim) RFDIAG.SetDigitizer(DownConvertMsrPorts, 204.8e6, 128, downConvertCaptureSize, 999.0e6, RF_HIGH_PRECISION, DownConvertNumCaptures, DownConvertNumUtps, RF_AVERAGE_UTP, false, digitizerIfFreq, RF_IF_FREQUENCY, 0.0, syncDDC, utpSync, DSP_CONVERTER_AUTO); // ok for scalar false,false); // need for vector true, true);
    }
    else
    {
        if(RavenTrace) cout << "\tRFDIAG.SetDigitizer( " << DownConvertMsrPorts << ", " << digitizerSampleRate << ", UTL_VOID, " << downConvertCaptureSize << ", 50e6, RF_HIGH_PRECISION, " << DownConvertNumCaptures << ", " << DownConvertNumUtps << ", RF_AVERAGE_UTP, LowSampling=false, " << digitizerIfFreq << ", RF_IF_FREQUENCY, 0.0," << syncDDC << ", " << utpSync << " );" << endl;
        if(!using_sim) RFDIAG.SetDigitizer(DownConvertMsrPorts, digitizerSampleRate, UTL_VOID, downConvertCaptureSize, 50.0e6, RF_HIGH_PRECISION, DownConvertNumCaptures, DownConvertNumUtps, RF_AVERAGE_UTP, false, digitizerIfFreq, RF_IF_FREQUENCY, 0.0, syncDDC, utpSync, DSP_CONVERTER_AUTO); // ok for scalar false,false); // need for vector true, true);
                                                                                                                                                                                                                                                                //RF.SetDigitizer(DownConvertMsrPorts, digitizerSampleRate, UTL_VOID, downConvertCaptureSize, DSP_FILTER_BYPASS, 999.0e6, RF_HIGH_PRECISION, DownConvertNumUtps, RF_AVERAGE_UTP, DownConvertNumCaptures, digitizerIfFreq, RF_IF_FREQUENCY, 0.0, syncDDC, utpSync ); // ok for scalar false,false); // need for vector true, true);
    }

    RAVEN_TRACE("\tRF.Prepare();", "")
    if(!using_sim) RF.Prepare();
    if(!using_sim) TIME.Wait(20e-3);

    // Add Read Delay specified in Setup task, zero otherwise
    DoDebugReadDelay();

    if(isSwept)
    {
        // RF.StartMeasure is in frequency loop
        if(RavenTrace) cout << "\tRF.StartMeasure(" << DownConvertMsrPorts << ");"  << endl;
        if(!using_sim) RF.StartMeasure(DownConvertMsrPorts);
    }
    else
    {
        if(RavenTrace) cout << "\tRF.StartMeasure(" << DownConvertMsrPorts << ");"  << endl;
        if(!using_sim) RF.StartMeasure(DownConvertMsrPorts);
    }

    RAVEN_TRACE("RAVENBase::DownConvert_SetupForLooping", "EXIT")
    return( true );
} // DownConvertSetupForFreqLoop


//--------------------------------------------------------------------------------------------------------
bool RAVENBase::DownConvert_Disconnect()
{

    RAVEN_TRACE("RAVENBase::DownConvert_Disconnect( ) ",  DownConvertTrigOutPins)

    BoolS validPins = DownConvertTrigOutPins.ValidGroup();
    if(RavenTrace) cout << ", DownConvertTrigOutPins.ValidGroup() = " << DownConvertTrigOutPins.ValidGroup() << endl
           << ", DownConvertTrigOutPins = " << DownConvertTrigOutPins << endl;

    if(validPins) DSP.DisconnectTrigger(RFDIAG.GetDIGPins(DownConvertTrigOutPins), DSP_TRIGGER_START);

    return( true );
} // DownConvert_Disconnect


//--------------------------------------------------------------------------------------------------------
bool RAVENBase::GetBrickAndModule(PinML msrPort, RF_BRICK& brick, RF_MODULE& module)
{
    RAVEN_TRACE("RAVENBase::GetBrickAndModule", "ENTER")

    bool rtnVal = false;
    	
    utl_IPinML ipins = UTL_GetInternalPinML(msrPort);
    utl_IPinMLIter iter_ipins = ipins.Begin(); 
    if( !iter_ipins.End()  )
    {
        RF_PORT portInst = (RF_PORT)((*iter_ipins).GetBoardChannel());
        brick      = RAVEN_BRICK_PORT(portInst);   
        module     = RAVEN_PORT_MOD(portInst);
        rtnVal=true;
    }
    else
    {
        rtnVal=false;
    }
    if( RavenTrace) cout << "msrPort=" << msrPort << ", brick=" << brick << ", module=" << module << ", rtnVal=" << rtnVal << endl;
    
    RAVEN_TRACE("RAVENBase::GetBrickAndModule", "EXIT")
    return( rtnVal );
}


//--------------------------------------------------------------------------------------------------------
FloatM1D RAVENBase::GetAutoCalLbS12Mag(const PinML& srcPorts, const PinML& msrPorts, const RFAutoCalConnectModeS connectMode, const FloatM1D& frequencies)
{
    RAVEN_TRACE("RAVENBase::GetAutoCalLbS12Mag", "ENTER")

    // get autocal loadboard cal factors 
    RAVEN_TRACE(  "msrPorts.GetNumPins();" , "CALL" )
    UnsignedS numPorts = msrPorts.GetNumPins();
    RAVEN_TRACE(  "numPorts" ,  numPorts  )

    FloatM2D lb_factors(numPorts,8); // [0]s11real, [1]s11imag, [2]s12real, [3]s12imag, 4] s21real [5]s21imag, [6]s22real [7]s22imag
    lb_factors = 0.0; //dB
    FloatM2D sim_data(numPorts,8); 
    sim_data = 0.0;	//dB

    if( RavenTrace )	
        cout << "RF.ReadAutoCalLoadBoardFactors(" << srcPorts << ", " << msrPorts << ", " << connectMode << ", " << frequencies << ", " << lb_factors << ", " << sim_data << "); "  << endl;
    if( !using_sim)
    {
        RF.ReadAutoCalLoadBoardFactors(srcPorts, msrPorts, connectMode, frequencies, lb_factors, sim_data );	
    }
    else
    {
        lb_factors = sim_data; // TODO: driver needes fixing
    }
    RAVEN_TRACE(  "lb_factors" ,  lb_factors  )

    // Temporary check to make sure that the calfactors are not all zero
    double sumlbFactors = 0.0;
    for( int z=0; z<8; z++ )
        sumlbFactors = lb_factors[SITE_1][0][2];
    if( sumlbFactors==0.0 && !using_sim)
        cout << endl << endl << "Error:  Reading AutoCalLoadBoard Calfactors - All Values are Zero." << endl << endl << endl;

    // calcuate the loadboard s12 mag in dB from loadboard s12real and s12imaginary factors
    //FloatM2D lb_s12s(numSrcPorts,2); lb_s12s = lb_factors.Slice(2,3);
    FloatM1D lb_s12Mags(numPorts);
    FloatS1D RealImagArgs(2);
    for( int i=0; i<numPorts; i++)  
    {
        RealImagArgs[0] = lb_factors[SITE_1][0][2]; 
        RealImagArgs[1] = lb_factors[SITE_1][0][3]; 
        if( RavenTrace )
        {
            cout << "RealImagArgs[0] = " << RealImagArgs[0] << endl;
            cout << "RealImagArgs[1] = " << RealImagArgs[1] << endl;
        }
        if( RealImagArgs[0]!=0.0 || RealImagArgs[1]!=0.0 ) // protect against all zero factors
            lb_s12Mags.SetValue(i, 10.0*MATH.Log( MATH.SumOfSquares( RealImagArgs)  )  );
    }   
RAVEN_TRACE(  "lb_s12Mags" ,  lb_s12Mags  )

    RAVEN_TRACE("RAVENBase::GetAutoCalLbS12Mag", "EXIT")
    return( lb_s12Mags );
}


//--------------------------------------------------------------------------------------------------------
void RAVENBase::ReadTimeAndFreqDomainAndPlot(bool enable, const PinML& msrPorts, StringS& conditionsString)
{
    RAVEN_TRACE("RAVENBase::ReadTimeAndFreqDomainAndPlot", "ENTER")

    if( enable==true)
    {                  
         RAVEN_TRACE("Enable", "True")
                          
        // measure time domain
        UnsignedS numPorts = msrPorts.GetNumPins();
        FloatM2D time_domain; 
        if(!using_sim) RF.ReadTimeDomain (msrPorts, RF_DATA_RAW, time_domain, UTL_VOID);
       // cout << "time_domain = " << time_domain << endl;

        // plot time domain
        PinM msrPort1 = msrPorts[0];
        IntS Port1Num=IntS(GetChanFromPinM(msrPort1));
        StringS plotTitle = StringS("Time Domain: Port") +  Port1Num.GetText() + StringS(" ") + conditionsString;
        GNUPlotSV  timePlotSV( "time_domain_plot_name");
        timePlotSV.SetTitle( plotTitle );
        timePlotSV.SetBinaryDataFileMode(false);
        timePlotSV.SetPersist(true);
        timePlotSV.PlotYSeries( 0, time_domain[SITE_1][0] ); // FloatS X_Increment = 1, StringS SeriesName = "", StringS FileName = "", BoolS PlotNow = true
        timePlotSV.Close();

        if(numPorts>1) // if there are multiple ports there will only be two
        { 
            PinM msrPort2 = msrPorts[1];
            IntS Port2Num=IntS(GetChanFromPinM(msrPort2));
            StringS plotTitle = StringS("Time Domain: Port") +  msrPort2.GetText() + StringS(" ") + conditionsString ;
            GNUPlotSV  timePlotSV( "time_domain_plot_name");
            timePlotSV.SetTitle( plotTitle );
            timePlotSV.SetBinaryDataFileMode(false);
            timePlotSV.SetPersist(true);
            timePlotSV.PlotYSeries( 0, time_domain[SITE_1][1] ); // FloatS X_Increment = 1, StringS SeriesName = "", StringS FileName = "", BoolS PlotNow = true
            timePlotSV.Close();
        }

        // measure frequency domain
        FloatM2D frequency_domain;
        if(!using_sim) RF.ReadFrequencyDomain (msrPorts, RF_LOG_DBM, RF_DATA_RAW, frequency_domain, UTL_VOID);
        //cout << "frequency_domain = " << frequency_domain << endl;
    
        // plot frequency domain
        plotTitle  = StringS("Frequency Domain: Port") +  Port1Num.GetText() +StringS(" ") + conditionsString;
        GNUPlotSV freqPlotSV( "plofreq_domain_plot_name" );
        freqPlotSV.SetTitle( plotTitle);
        freqPlotSV.SetBinaryDataFileMode(false);
        freqPlotSV.SetPersist(true);
        freqPlotSV.PlotYSeries( 0, frequency_domain[SITE_1][0] );
        freqPlotSV.Close();
    
        if(numPorts>1) // if there are multiple ports there will only be two
        { 
            PinM msrPort2 = msrPorts[1];
            IntS Port2Num=IntS(GetChanFromPinM(msrPort2));
            plotTitle  = StringS("Frequency Domain: Port") +  msrPort2.GetText() +StringS(" ") + conditionsString;
            GNUPlotSV freqPlotSV( "plofreq_domain_plot_name" );
            freqPlotSV.SetTitle(plotTitle);
            freqPlotSV.SetBinaryDataFileMode(false);
            freqPlotSV.SetPersist(true);
            freqPlotSV.PlotYSeries( 0, frequency_domain[SITE_1][1] );
            freqPlotSV.Close();
        }
    }
    else
    {
        RAVEN_TRACE("Enable", "False")
    }
    
    RAVEN_TRACE("RAVENBase::ReadTimeAndFreqDomainAndPlot", "EXIT")
    return;
} // end ReadTimeAndFreqDomainAndPlot()


//--------------------------------------------------------------------------------------------------------
void RAVENBase::SetSourceAndReadDigitizerAndDetector(const PinML& srcPorts, const FloatM1D& srcLevels, const FloatM1D& frequencies, double ts_PrepareDetectSeconds,
                                                     const PinML& msrPorts, const FloatM1D& msrLevels, const RF_RCV_PATH& path, FloatS& digitizerReadingDB, FloatS& detectorVoltage,
                                                     const FloatM& loOffsetFreq, const IntS& filterComboIndexS, const int detAvgNum, const double dsaAtten, const double digSettleDelay, const double detSettleDelay)
{
    RAVEN_TRACE("RAVENBase::SetSourceAndReadDigitizerAndDetector", "ENTER")

    // Setup source and measure
    UnsignedS digOption = 1;
    if(!using_sim) RF.DefineSetup("SetupDig", srcPorts, RF_SOURCE_CW);
    if(!using_sim) RFDIAG.DefineSetup("SetupDig", msrPorts, RF_MEASURE, RF_DEFAULT_MODE, digOption);
    if(!using_sim) RFDIAG.ResolveSetup("SetupDig");
    if( !using_sim && !RFDIAG.GetSetupResolved())        //if valid digOption
        throw TaskIncompleteException("CalScaMsrIF Delta Path Gain Invalid Digitizer");

    // determine the brick and module
    RF_BRICK brick = RF_BRICK_NONE;
    RF_MODULE module = RF_MODULE_NONE;
    GetBrickAndModule(msrPorts, brick, module);

    // Set the Sources to srcLevels
    if(RavenTrace) cout << "RF.SetSource(" << srcPorts << ", " << srcLevels << ", " << frequencies << ");" << endl;
    if(!using_sim) RF.SetSource(srcPorts, srcLevels, frequencies);
    if(!using_sim) TIME.Wait(SourceDelay);

    // Set the Digitizers to measure msrLevels
    double incFreq            = gIFFilterArray[filterComboIndexS].incFreq;
    RAVEN_TRACE("incFreq",  incFreq)
    RF_PORT_FILTER filter     = gIFFilterArray[filterComboIndexS].filter;
    RFFilterTypeS filterType = RF_FILTER_NONE;
    double filterFreq = 0.0;
    FloatM converterRateLoOffsetFreq = (MATH.Round(loOffsetFreq[SITE_1] / incFreq)) * incFreq;
    switch( filter )
    {
    case RF_PORT_FILTER_BYPASS:
        filterType = RF_FILTER_NONE;
        filterFreq = 800.0e6;
        break;
    case RF_PORT_FILTER_HP_180MHZ:
        filterType = RF_FILTER_HIGH_PASS;
        filterFreq = 180.0e6;
       converterRateLoOffsetFreq = 249.92e6;
        break;
    case RF_PORT_FILTER_LP_45MHZ:
        filterType = RF_FILTER_LOW_PASS;
        filterFreq = 45.0e6;
        break;
    default:
        filterType = RF_FILTER_LOW_PASS;
        filterFreq = 45.0e6;
        break;
    }
    RAVEN_TRACE("filterType",  filterType)
    RAVEN_TRACE("filterFreq",  filterFreq)
    RAVEN_TRACE("msrLevels[0]",  msrLevels[0])
    RAVEN_TRACE("frequencies[SITE_1][0]",  frequencies[SITE_1][0])
    RAVEN_TRACE("loOffsetFreq",  loOffsetFreq)
    RAVEN_TRACE("converterRateLoOffsetFreq",  converterRateLoOffsetFreq)

    if(RavenTrace) cout << "RFDIAG.SetMeasureUser(" << msrPorts << ", " << path << " , RF_SCALAR, " << msrLevels[0] << ", " << frequencies[SITE_1][0] << ", " << converterRateLoOffsetFreq << ", " <<  filterType << ", " << filterFreq << ", UTL_VOID, RF_IF_PATH_GAIN);" << endl;
    if(!using_sim) RFDIAG.SetMeasureUser(msrPorts, path, RF_SCALAR, msrLevels[0], frequencies[SITE_1][0], converterRateLoOffsetFreq, filterType, filterFreq, UTL_VOID, RF_IF_PATH_GAIN/*ampOption2*/);

    // DSA will be always set to 0dB
    if(RavenTrace) cout << "RFDIAG.SetPortRcvIF( " << brick << ", " << module << ", " << dsaAtten << ", " << filter << ");" << endl;
    if(!using_sim) RFDIAG.SetPortRcvIF(brick, module, UTL_VOID, dsaAtten, filter);

    if(RavenTrace) cout << "RF.SetDigitizer(" << msrPorts << ", " << ", 204.8e6, 204800, 50e6, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP, 1, false);" << endl;
    if(!using_sim) RF.SetDigitizer(msrPorts, 204.8e6, 204800, 50e6, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP, 1, false);

    if(!using_sim) RF.Prepare();
    TIME.Wait(digSettleDelay); //DigitizerDelay );

    if(RFDumpTrace)
    {
        int numBricks = RFDIAG.GetNumBricks();
        cout << "@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@" << endl;
        for( UnsignedS brickNum = 1, ravenBrick = 3 - numBricks; brickNum <= numBricks; ++brickNum, ++ravenBrick ) RFDIAG.Dump(ravenBrick);
        cout << "@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@" << endl << endl;
    }

    // Add Read Delay specified in Setup task, zero otherwise
    DoDebugReadDelay();

    // Trigger Digitizers
    if(!using_sim) RF.StartMeasure(msrPorts);

    // Read IF Digitizers
    UnsignedS numMsrPorts =  msrPorts.GetNumPins();
    FloatM1D digitizerReadings(numMsrPorts, 0.0);
    FloatM1D sims(numMsrPorts); 
    sims = msrLevels;
    if(!using_sim) 
    {
        RF.ReadPower(msrPorts, digitizerReadings, sims);
    }
    else
    {
        digitizerReadings = sims;
    }
    digitizerReadingDB = digitizerReadings[SITE_1][0];
    RAVEN_TRACE("digitizerReadingDB",  digitizerReadingDB)

    // check overrangeM1D
    BoolM1D overrangeM1D;
    if( !using_sim) RF.ReadDigitizerOverrangeFlag(msrPorts, overrangeM1D, UTL_VOID);
    if( !using_sim && overrangeM1D.AnyEqual(true))
    {
        int overRangeCount = 0;
        for(int i=0; i < overrangeM1D.GetSize(); ++i)
        {              
            if (overrangeM1D[i] == true )
                ++overRangeCount;
        }
        //throw TaskIncompleteException( "ReadDigitizerOverrangeFlag returned TRUE" );
        cout << "WARNING : ReadDigitizerOverrangeFlag returned TRUE, OverRangeCount : " << overRangeCount << endl;
    } 

    // Disconnect the Digitizer - Reset the IF Matrix
    UnsignedS output[] = { 4, 4, 3, 2 };
    UnsignedS input[] = { 4, 4, 1, 2 };
    for( UnsignedS modNum = 1; modNum <= 4; ++modNum )
    {
        if( !using_sim) RFDIAG.SetIFMatrixInput(brick, modNum, output[modNum - 1]);
        if( !using_sim) RFDIAG.SetIFMatrixOutput(brick, input[modNum - 1], modNum);
        if( !using_sim) RFDIAG.SetIFMatrixOutputGain(brick, modNum, false);
        if( !using_sim) RFDIAG.DisconnectIFMatrixOutput(brick, modNum);
    }

    if(RFDumpTrace)
    {
        int numBricks = RFDIAG.GetNumBricks();
        cout << "@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@" << endl;
        for( UnsignedS brickNum = 1, ravenBrick = 3 - numBricks; brickNum <= numBricks; ++brickNum, ++ravenBrick ) RFDIAG.Dump(ravenBrick);
        cout << "@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@" << endl << endl;
    }

    // Read IF Detectors
    if(RavenTrace) cout << "RFDIAG.ReadPortMonitor( " << brick << ", " << module << ", RF_PORT_DETECTOR_5); " <<  endl;
    detectorVoltage = 0.0;
    FloatS loopDelay = detSettleDelay;
    for( int a = 0; a < detAvgNum; a++ )
    {
        if(a > 0) loopDelay = 0.0e-3;
        FloatS detV = 0;
        if( !using_sim) 
        {
            detV = RFDIAG.ReadPortMonitor(brick, module, RF_PORT_DETECTOR_5, loopDelay);
        }
        else
        {
            detV = msrLevels[SITE_1][0] * (-0.025) + .6;
        }
        if(RavenTrace) cout << "detV[" << a << "]=" << detV << endl;
        detectorVoltage += detV;
    }
    detectorVoltage /= (double)detAvgNum;
    RAVEN_TRACE("detectorVoltage",  detectorVoltage)

    RAVEN_TRACE("RAVENBase::SetSourceAndReadDigitizerAndDetector", "EXIT")
} // SetSourceAndReadDigitizerAndDetetor
// Measure the detector power reading to digitizer power reading slopes of two segments on the curve and return the difference
// The ideal value of the slope is 1 and the difference between slopes should be zero.
//--------------------------------------------------------------------------------------------------------
double RAVENBase::CheckDetVsDigDeltaSlope(RF_RCV_PATH& path, PinML& srcPorts, PinML& msrPorts, double srcLevel1, double srcLevel2, double srcLevel3, bool enablePlot)
{
    RAVEN_TRACE("RAVENBase::CheckDetVsDigDeltaSlope", "ENTER")

    RF_BRICK brick = RF_BRICK_NONE;
    RF_MODULE module = RF_MODULE_NONE;
    PinM msrMod = msrPorts[0];
    IntS moduleNum = IntS(GetChanFromPinM(msrMod));
    //cout << "Collecting Digitize and Detector data for Module" << moduleNum << endl;

    // Setup source and measure
    UnsignedS digOption = 1;
    UnsignedS ampOption = 1;
    if(!using_sim) RF.DefineSetup("TestSetup", srcPorts, RF_SOURCE_CW);
    if(!using_sim) RFDIAG.DefineSetup("TestSetup", msrPorts, RF_MEASURE, RF_DEFAULT_MODE, digOption);
    if(!using_sim) RFDIAG.ResolveSetup("TestSetup");
    if( !using_sim && !RFDIAG.GetSetupResolved())        //if valid digOption
        throw TaskIncompleteException("CalScaMsrIF Delta Path Gain Invalid Digitizer");

    UnsignedS numMsrPorts =  msrPorts.GetNumPins();
    FloatS freqS = IFReferenceRFDiagnosticFrequency; // 10.5e9;
    FloatM1D freqM1D(numMsrPorts);
    freqM1D = double(freqS);

    // define the source levels to measure
    // cover a wider than usable range for plotting purposes
    double plotArrayEmptyVal = 0.0;
    int digVsDetPlotWidth = 6;       // 0=SrcLevel using path1, 1=digitizerLevel, 2=10*detectorVoltage 3=detectorLevel, 4 and 5 limits
    int digVsDetPlotLength = 29;     // number of levels levels ( -60 to +10dB)
    FloatS2D digVsDetArray(digVsDetPlotWidth, digVsDetPlotLength, plotArrayEmptyVal);
    double startSrcLevel = -60;
    double endSrcLevel = +10.0;
    double incSrcLevel = (endSrcLevel - startSrcLevel) / (digVsDetPlotLength - 1);

    // Lock Source
    double lockFreq = 1.0e9;
    double lockLevel = 0.0;
    FloatM1D lockFreqM1D(numMsrPorts, lockFreq);
    FloatM1D srcPathLockLevelsM1D(numMsrPorts, lockLevel);
    if(RavenTrace)	cout << "Lock the source path:  RF.SetSource(" << srcPorts << ", " << srcPathLockLevelsM1D << ", " << lockFreqM1D << ");" << endl;
    //RF.SetPathMode(srcPorts, RF_PATH_NORMAL);
    if( !using_sim) RF.SetSource(srcPorts, srcPathLockLevelsM1D, lockFreqM1D);
    //RF.SetPathMode(srcPorts, RF_PATH_LOCKED);

    // setup digitizer
    if( !using_sim) RF.SetDigitizer(msrPorts, 4.096e6, 4096, 50e6, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP, 1, false);
    if( !using_sim) RF.Prepare();
    if( !using_sim) TIME.Wait(DigitizerDelay);

    // clear the data arrays
    for( int i = 0; i < digVsDetPlotLength; i++ )
    {
        digVsDetArray[0][i] = plotArrayEmptyVal;
        digVsDetArray[1][i] = plotArrayEmptyVal;
        digVsDetArray[2][i] = plotArrayEmptyVal;
        digVsDetArray[3][i] = plotArrayEmptyVal;
        digVsDetArray[4][i] = plotArrayEmptyVal;
        digVsDetArray[5][i] = plotArrayEmptyVal;
    }

    // 0=SrcLevel using path1, 1=digitizerLevel, 2=detectorLevel
    for( int i = 0; i < digVsDetPlotLength; i++ )
    {
        double srcLevel = startSrcLevel + i * incSrcLevel;

        FloatM1D srcLevelM1D(numMsrPorts, srcLevel);
        if(RavenTrace) cout << "RF.SetSource(" << srcPorts << ", " << srcLevel << ", " << freqM1D << ");" << endl;
        if( !using_sim) RF.SetSource(srcPorts, srcLevelM1D, freqM1D);

        FloatM loOffsetFreq = 1.101e6;
        if( !using_sim) RFDIAG.SetMeasureUser(msrPorts, path, RF_SCALAR, srcLevelM1D[0], freqS, loOffsetFreq, RF_FILTER_BAND_PASS, 1.0e6, 7.0e6, RF_IF_PATH_GAIN);
        // DSA will be always set to 0dB
        TIME.Wait(DigitizerDelay);
        if( !using_sim) RF.Prepare();

        // Add Read Delay specified in Setup task, zero otherwise
        DoDebugReadDelay();

        // Trigger Point1 digitizer for each path
        if( !using_sim) RF.StartMeasure(msrPorts);

        // Read IF digitizer
        FloatM1D digRdgM1D(numMsrPorts, 0.0);
        FloatM1D simsM1D(numMsrPorts);
        simsM1D = digRdgM1D;
        if(!using_sim) 
        {
            RF.ReadPower(msrPorts, digRdgM1D, simsM1D);
        }
        else
        {
            digRdgM1D = simsM1D;
        }
        RAVEN_TRACE("digRdgM1D",  digRdgM1D)

        // Read IF detector
        FloatS detVoltageS;
        GetBrickAndModule(msrPorts, brick, module);
        if(RavenTrace) cout << "RFDIAG.ReadPortMonitor( " << brick << ", " << module << ", RF_PORT_DETECTOR_5); " <<  endl;
        if(!using_sim) 
            detVoltageS = RFDIAG.ReadPortMonitor(brick, module, RF_PORT_DETECTOR_5, 0.100); // const FloatS& DetectorWait = 50e-3);
        else
            detVoltageS = 0.0;
        RAVEN_TRACE("detVoltageS",  detVoltageS)
        FloatS detRdgS = (detVoltageS - 0.6) / (-0.025);
        RAVEN_TRACE("detRdgS",  detRdgS)

        // Get autocal loadboard thru magnitude factors
        FloatM1D lb_s12MagsM1D = GetAutoCalLbS12Mag(srcPorts, msrPorts, RF_AUTOCAL_THRU_10DB, freqM1D);
        RAVEN_TRACE("lb_s12MagsM1D",  lb_s12MagsM1D)

        digVsDetArray[0][i] = srcLevel + lb_s12MagsM1D[SITE_1][0];
        digVsDetArray[1][i] = digRdgM1D[SITE_1][0];
        digVsDetArray[2][i] = 10.0 * detVoltageS;
        digVsDetArray[3][i] = detRdgS;

    }
    if(!using_sim) RF.SetPathMode(srcPorts, RF_PATH_NORMAL);

    // plot
    if(enablePlot) PlotFloatS2DArray(digVsDetArray, digVsDetPlotWidth, digVsDetPlotLength, plotArrayEmptyVal,
                                     StringS("TestDigVsDetPlot"),                                   // plotFileName,
                                     GetExternalName() + StringS(" Module") + moduleNum.GetText() + StringS(": Digitizer Vs Detector, (X=SrcdBm, 1=DigdBm, 2=10*DetV, 3=DetdBm) Module"),    // plotTitle,
                                     StringS("Measure Input Level( Source + AutoLB Atten) applied to Port using Path") + ((IntS)path).GetText(),                                                      // XLabel,
                                     StringS("Digitizer and Detector Measure Levels"),             // YLabel,
                                     SystemIdentificationString,                                   // Series Description
                                     StringS(""),                                                  // SeriesPrefix,
                                     true, 0);                                                    // ShowGrid, LinesPointsStyle


    // slope12 between level1 and level2 (-55 and -45 for check, for verify -40 and -30)
    int index1 = (int)((srcLevel1 - startSrcLevel) / incSrcLevel) + (int)(12.0 / incSrcLevel);
    int index2 = (int)((srcLevel2 - startSrcLevel) / incSrcLevel) + (int)(12.0 / incSrcLevel);
    double dig1 = digVsDetArray[1][index1];
    double dig2 = digVsDetArray[1][index2];
    double det1 = digVsDetArray[3][index1];
    double det2 = digVsDetArray[3][index2];
    double slope12 = (dig1 - dig2) / (det1 - det2);
    double level1 = digVsDetArray[0][index1];
    double level2 = digVsDetArray[0][index2];
    if(ExpandedDatalog) cout << endl << "slope12=" << slope12 << " (level1=" << level1 << " level2=" << level2 << " dig1=" << dig1 << " dig2=" << dig2 << " det1=" << det1 << " det2=" << det2 << " )" << endl;

    // slope23 between level2 and level3 ( -45 and -35 for check,  -30 and -20 for verify)
    int index3 = (int)((srcLevel3 - startSrcLevel) / incSrcLevel) + (int)(12.0 / incSrcLevel);
    double dig3 = digVsDetArray[1][index3];
    double det3 = digVsDetArray[3][index3];
    double slope23 = (dig2 - dig3) / (det2 - det3);
    double level3 = digVsDetArray[0][index2];
    double level4 = digVsDetArray[0][index3];
    if(ExpandedDatalog) cout << "slope23=" << slope23 << " (level2=" << level2 << " level3=" << level3 << " dig2=" << dig2 << " dig3=" << dig3 << " det2=" << det2 << " det3=" << det3 << " )" << endl;

    // Determine the delta slope
    double deltaSlope = slope12 - slope23;

    RAVEN_TRACE("RAVENBase::CheckDetVsDigDeltaSlope", "EXIT")
    return deltaSlope;
} // CheckDetVsDigDeltaSlope


//--------------------------------------------------------------------------------------------------------
void RAVENBase::FillCalIFFreqArray(double *ifFreqs, int numIfFreqs, double nomLOOffsetFreq, double incFreq, int filterCombo, double DebugIFFreq, double cutoffFreq, double minFreq)
{
    RAVEN_TRACE("RAVENBase::FillCalIFFreqArray( );", "ENTER")

    // reference frequency for all other measurements
    ifFreqs[0] = (double)((int)((nomLOOffsetFreq) / 1.0e3)) * 1.0e3;

    double ifFreqStart = 0.90 * minFreq;
    double ifFreqStop = 1.10 * cutoffFreq;
    double ifFreqRange = ifFreqStop - ifFreqStart;
    double ifFreqStep = ifFreqRange/(numIfFreqs-1);
    RAVEN_TRACE("ifFreqStart", ifFreqStart)
    RAVEN_TRACE("ifFreqStop", ifFreqStop)
    RAVEN_TRACE("ifFreqRange", ifFreqRange)
    RAVEN_TRACE("ifFreqStep", ifFreqStep)

    // Create table of Prime Numbers
    CreatePrimes();

    // frequencies over the FilterCombo range
    for( int f = 1; f <= numIfFreqs; f++ )
        {
            RAVEN_TRACE("f ", f )
            if(DebugIFFreq == 0.0)
            {
                double ifFreq = ifFreqStart + ((f-1)*ifFreqStep);
                RAVEN_TRACE("ifFreq ",ifFreq)

                int NCycles = int(ifFreq / 1.0e3); // 1KHz resolution bandwidth sampling plan 

                int NearestPrimeCycles = FindClosesPrimeToNum( NCycles);

                ifFreqs[f] = 1.0e3 * NearestPrimeCycles;

                if(RavenTrace) cout << f << ", ifFreq = " << ifFreq << ", NCycles = " << NCycles << ", PrimeCycles = " << NearestPrimeCycles << ", PrimeifFreq = " << ifFreqs[f] << endl;

                RAVEN_TRACE("Prime ifFreqs[f] ",ifFreqs[f])
            }
            else
            {
                // same frequency for repeatability analysis
                ifFreqs[f] = (double)((int)(DebugIFFreq / 1.0)) * 1.0;
            }
            if(RavenTrace) cout << "\tifFreqs[" << f << "] = " << ifFreqs[f] << endl;
        }

    RAVEN_TRACE("RAVENBase::FillCalIFFreqArray( );", "EXIT")
} // FillCalIFFreqArray


//--------------------------------------------------------------------------------------------------------
float RAVENBase::RAVENSourceVerifyGetTolerance(bool IsModeCW, float frequency, float level, RF_ADJACENT_PORT_MODULE adjacentPortModuleState)
{
    RAVEN_TRACE("RAVENBase::RAVENSourceVerifyGetTolerance", "ENTER")

    RF_SCALAR_SOURCE_VERIFY_MODE SrcMode = IsModeCW ? RF_SCALAR_SOURCE_VERIFY_MODE_CW : RF_SCALAR_SOURCE_VERIFY_MODE_2TONE;
    RF_SCALAR_SOURCE_VERIFY_FREQUENCY_RANGE FrequencyRange;
    RF_SCALAR_SOURCE_VERIFY_LEVEL_RANGE LevelRange;
    float Tolerance = 0.1;
    float levelResolution = 0.1;

    if(frequency > 6.0e9)
    {
        FrequencyRange = RF_SCALAR_SOURCE_VERIFY_FREQUENCY_6G_8G;
    }

    if(level > 7.0)
    {
        LevelRange = RF_SCALAR_SOURCE_VERIFY_LEVEL_10_7;
    }
    else if(level > 4.0)
    {
        LevelRange = RF_SCALAR_SOURCE_VERIFY_LEVEL_7_4;
    }
    else if(level > 0.0)
    {
        LevelRange = RF_SCALAR_SOURCE_VERIFY_LEVEL_4_0;
    }
    else if(level > -10.0)
    {
        LevelRange = RF_SCALAR_SOURCE_VERIFY_LEVEL_0_M10;
    }
    else if(level > -20.0)
    {
        LevelRange = RF_SCALAR_SOURCE_VERIFY_LEVEL_M10_M20;
    }
    else if(level > -40.0)
    {
        LevelRange = RF_SCALAR_SOURCE_VERIFY_LEVEL_M20_M40;
    }
    else if(level > -60.0)
    {
        LevelRange = RF_SCALAR_SOURCE_VERIFY_LEVEL_M40_M60;
    }
    else if(level > -80.0)
    {
        LevelRange = RF_SCALAR_SOURCE_VERIFY_LEVEL_M60_M80;
    }
    else if(level > -100.0)
    {
        LevelRange = RF_SCALAR_SOURCE_VERIFY_LEVEL_M80_M100;
    }
    else
    {
        LevelRange = RF_SCALAR_SOURCE_VERIFY_LEVEL_M100;
    }

    Tolerance = ScalarSourceVerifyTolerance[SrcMode][FrequencyRange][LevelRange];
    Tolerance = Tolerance + levelResolution;

    RAVEN_TRACE("RAVENBase::RAVENSourceVerifyGetTolerance", "EXIT")
    return Tolerance;
} // RAVENSourceVerifyGetTolerance

//--------------------------------------------------------------------------------------------------------
float RAVENBase::RAVENMeasureVerifyGetTolerance(float frequency, float level)
{
    RAVEN_TRACE("RAVENBase::RAVENMeasureVerifyGetTolerance", "ENTER")

    RF_SCALAR_MEASURE_VERIFY_FREQUENCY_RANGE FrequencyRange;
    RF_SCALAR_MEASURE_VERIFY_LEVEL_RANGE LevelRange;
    float Tolerance;

    if(frequency >= 6.0e9)
    {
        FrequencyRange = RF_SCALAR_MEASURE_VERIFY_FREQUENCY_6G_8G;
    }


    if(level > +19.0)
    {
        LevelRange = RF_SCALAR_MEASURE_VERIFY_LEVEL_23_19;
    }
    else if(level > +3.0)
    {
        LevelRange = RF_SCALAR_MEASURE_VERIFY_LEVEL_19_3;
    }
    else if(level > -12.0)
    {
        LevelRange = RF_SCALAR_MEASURE_VERIFY_LEVEL_3_M12;
    }
    else if(level > -27.0)
    {
        LevelRange = RF_SCALAR_MEASURE_VERIFY_LEVEL_M12_M27;
    }
    else if(level > -42.0)
    {
        LevelRange = RF_SCALAR_MEASURE_VERIFY_LEVEL_M27_M42;
    }
    else if(level > -57.0)
    {
        LevelRange = RF_SCALAR_MEASURE_VERIFY_LEVEL_M42_M57;
    }
    else
    {
        LevelRange = RF_SCALAR_MEASURE_VERIFY_LEVEL_M57;
    }

    Tolerance = ScalarMeasureVerifyTolerance[FrequencyRange][LevelRange];

    RAVEN_TRACE("RAVENBase::RAVENMeasureVerifyGetTolerance", "EXIT")
    return Tolerance;
} // RAVENMeasureVerifyGetTolerance

//--------------------------------------------------------------------------------------------------------
float RAVENBase::GetTolerance(const StringS& limitName)
{
    RAVEN_TRACE("RAVENBase::GetTolerance", "ENTER")

    float tolerance = 0;
    FloatS dlogTargetS = 0.0;
    FloatS dlogLoLimS = -100.0;
    FloatS dlogHiLimS = +100.0;

    GetTaskLimits(limitName, dlogTargetS, dlogLoLimS, dlogHiLimS, dlogTargetS, dlogLoLimS, dlogHiLimS);
    tolerance = dlogHiLimS;

    RAVEN_TRACE("RAVENBase::GetTolerance", "EXIT")
    return( tolerance );
}
//--------------------------------------------------------------------------------------------------------
void RAVENBase::GetDigitizerSamplingArguments( IF_DIG_FILTER digFilter, double(& sampleRates)[2], int(& numSampless)[2], double(& aliasFilterFreqs)[2])
{
    RAVEN_TRACE("RAVENBase::GetDigitizerSamplingArguments", "ENTER")

    // Converter Option 1  Tp=1ms, Fres=1KHz
    if( digFilter==IF_DIG_BYPASS )
    {
        sampleRates[0]      = 204.8e6;
        numSampless[0]      = 204800;
        aliasFilterFreqs[0] = 50.0e6;

        sampleRates[1]      = 393.216e6; 
        numSampless[1]      = 393216;    
        aliasFilterFreqs[1] = 200.0e6;
    }
    else if( digFilter==IF_DIG_FLT_1) // 150MHzBPF 
    {
       sampleRates[0]      = 393.216e6; // will cause Converter 2 to be used
       numSampless[0]      = 393216;
       aliasFilterFreqs[0] = 200.0e6;

       sampleRates[1]      = 393.216e6; 
       numSampless[1]      = 393216;    
       aliasFilterFreqs[1] = 200.0e6;
    }
    else // IF_DIG_FLT_2, 300MHzBPF, Need sampling rate > 700MHz
    {
        sampleRates[0]      = 393.216e6;
        numSampless[0]      = 393216;
        aliasFilterFreqs[0] = 350.0e6;

        sampleRates[1]      = 393.216e6; 
        numSampless[1]      = 393216;    
        aliasFilterFreqs[1] = 350.0e6;
    }

    RAVEN_TRACE("\tsampleRates[0]",  sampleRates[0])
    RAVEN_TRACE("\tnumSampless[0]",  numSampless[0])
    RAVEN_TRACE("\taliasFilterFreqs[0]",  aliasFilterFreqs[0])
    RAVEN_TRACE("\tsampleRates[1]",  sampleRates[1])
    RAVEN_TRACE("\tnumSampless[1]",  numSampless[1])
    RAVEN_TRACE("\taliasFilterFreqs[1]",  aliasFilterFreqs[1])

    RAVEN_TRACE("RAVENBase::GetDigitizerSamplingArguments", "EXIT")
        
}




// if(RFDumpTrace) RFDIAG.SetDebug( RF_DEBUG_INFO );
// if(RFDumpTrace)
//    for (UnsignedS brick = 1; brick <= RFDIAG.GetNumBricks(); brick++  )
//        RFDIAG.Dump(brick);
// if(RFDumpTrace) RFDIAG.SetDebug( RF_DEBUG_OFF);


//This function is called after RFDiag.GenerateTrigger() to
//force the trigger to happen before the capture wait is started
//this will prevent "digitizer not idle" errors due to bus latency stacking the  triggers
//--------------------------------------------------------------------------------------------------------
   void RAVENBase::ForceTrigger(PinML msrPins)
{
    RAVEN_TRACE("RAVENBase::ForceTrigger", "ENTER")

//  FloatS  startTime = TIME.GetTimer();

PinML digPin = RFDIAG.GetDIGPins(msrPins);
utl_IPinML internal_pin = UTL_GetInternalPinML(digPin);
utl_IPinMLIter pinIter;
   for (pinIter = internal_pin.Begin(); !pinIter.End(); pinIter++)
   {
         UnsignedS slot = (*pinIter).GetBoardSlot();
//         cout<<"Reading status register on slot " << slot <<endl;
         UTL_SYSTEMDIAG::ReadRegister(0x0000, slot, 0 );   //force the generate trigger to happen by reading a register on the board
   }

//cout<<"Force Trigger Time "<< TIME.GetTimer() - startTime  << endl;

   RAVEN_TRACE("RAVENBase::ForceTrigger", "EXIT")
}


//--------------------------------------------------------------------------------------------------------
void RAVENBase::PlotFloatS2DArray(
   const UTL::FloatS2D& inArray,          // the S2D inArray
   const UTL::IntS width,                 // dim1, Columns, 1 xaxis + N yaxis + 2 limits
   const UTL::IntS length,                // dim2, Rows, length of inArray
   const UTL::FloatS emptyVal,            // initial value to be used to identify empty rows
   const UTL::StringS plotFileName,       // plotFileName,
   const UTL::StringS plotTitle,          // plotTitle,
   const UTL::StringS plotXLabel,         // XLabel,
   const UTL::StringS plotYLabel,         // YLabel,
   const UTL::StringS plotDescription,    // Series 0 description
   const UTL::StringS plotSeriesPrefix,   // SeriesPrefix,
   const UTL::BoolS plotShowGrid,         // Show Grid
   const UTL::IntS plotLinesPointsStyle,  // LinesPointsStyle
   const UTL::StringS1D& plotSeriesSuffixArray,
   const UTL::BoolS enablePlot
   )
{
    RAVEN_TRACE("RAVENBase::PlotFloatS2DArray", "ENTER")
    RAVEN_TRACE("inArray", inArray)
    RAVEN_TRACE("width", width)
    RAVEN_TRACE("length", length)
    RAVEN_TRACE("emptyVal", emptyVal)
    RAVEN_TRACE("plotFileName", plotFileName)
    RAVEN_TRACE("plotTitle", plotTitle)
    RAVEN_TRACE("plotXLabel", plotXLabel)
    RAVEN_TRACE("plotYLabel", plotYLabel)
    RAVEN_TRACE("plotDescription", plotDescription)
    RAVEN_TRACE("plotSeriesPrefix", plotSeriesPrefix)
    RAVEN_TRACE("plotShowGrid", plotShowGrid)
    RAVEN_TRACE("plotLinesPointsStyle", plotLinesPointsStyle)
    RAVEN_TRACE("plotSeriesSuffixArray", plotSeriesSuffixArray)
    RAVEN_TRACE("enablePlot", enablePlot)

    // Create a new array without the empty rows and plot it

    // count the rows that are not empty
    int rowCount = 0;
    for( int i_row = 0; i_row < length; i_row++ )
    {
        if(inArray[0][i_row] != emptyVal)
        {
            rowCount++;
            // RAVEN_TRACE("count i_row", i_row)
        }
        // Check for reset until generic datalogger or system throws an exception
        if(tr_sp->reset_flag != EVs_RUN_MODE)	throw std::exception();
    }
    RAVEN_TRACE("rowCount", rowCount)
    // don't try to plot unless there at least 2 non-empty rows
    if(rowCount >= 2)
    {
        // create and fill the new array
        FloatS2D plotArray(width, rowCount);
        int i_plot_row = 0;
        for( int i_row = 0; i_row < length; i_row++ )
        {

            if(inArray[0][i_row] != emptyVal)
            {
                for( int i_col = 0; i_col < width; i_col++ )
                {
                    if(i_plot_row < rowCount) plotArray[i_col][i_plot_row] =  inArray[i_col][i_row];
                    //cout << "plotArray[" << i_col << "][" << i_plot_row << " = " << inArray[i_col][i_row] << endl;
                }
                i_plot_row++;
            }
            // Check for reset until generic datalogger or system throws an exception
            if(tr_sp->reset_flag != EVs_RUN_MODE)	throw std::exception();
        }
        // Plot the new array
        StringS TesterNameString = getenv("LTX_TESTER");
        GNUPlotSV  plotSV(plotFileName + StringS("_") + TesterNameString);
        plotSV.SetTitle(plotTitle);
        plotSV.SetBinaryDataFileMode(false);  // Hardware engineers have scripts to analyze the text files that are generated
        plotSV.SetPersist(true);
        plotSV.SetXLabel(plotXLabel  + StringS(" (") + TesterNameString + StringS(")"));
        plotSV.SetYLabel(plotYLabel);
        StringS1D seriesLabels(width);
        seriesLabels[0] = plotDescription;
        if(plotSeriesSuffixArray.Valid())
        {
            for( IntS i = 1; i < (width - 2); ++i ) seriesLabels[i] = plotSeriesPrefix + i.GetText() + plotSeriesSuffixArray[i];
        }
        else
        {
            for( IntS i = 1; i < (width - 2); ++i ) seriesLabels[i] = plotSeriesPrefix + i.GetText();
        }
        seriesLabels[width - 2] = "LoLimit";
        seriesLabels[width - 1] = "HiLimit";
        plotSV.SetGrid(plotShowGrid);
        plotSV.SetLinesPointsStyle(plotLinesPointsStyle); // 0=line, 1=point, 2=linepoint
        if(enablePlot) plotSV.PlotXY(plotArray, seriesLabels, "", "", true, false);
        if(EnableWritePlotFiles) WriteSVArray(plotArray, seriesLabels, StringS("/tmp/") + plotFileName + StringS("_") + TesterNameString  + ".txt");
//		plotSV.DoPlot(StringS("/tmp/") + plotFileName + ".png"); // running this line causes the on-screen plot to be frozen
//		plotSV.PlotXY( plotArray, seriesLabels, "", StringS("/tmp/") + plotFileName + ".png");
        plotSV.Close();
    } // if( rowCount>2 )
    else
    {
        RAVEN_TRACE(" Skipping Plot since Array has less than 2 rows of data.", "ISSUE")
    }

    RAVEN_TRACE("RAVENBase::PlotFloatS2DArray", "EXIT")
 } // PlotFloatS2DArray()


//--------------------------------------------------------------------------------------------------------
void RAVENBase::StatisticsOfFloatS2DArray(
   const UTL::FloatS2D& inArray,          // S2D inArray[width][length]
   const UTL::IntS width,                 // dim1, Columns, 1 xaxis + N yaxis + 2 limits
   const UTL::IntS length,                // dim2, Rows, length of the Array
   const UTL::FloatS emptyVal             // initial value to be used to identify empty rows
   )
{
    RAVEN_TRACE("RAVENBase::StatisticsOfFloatS2DArray", "ENTER")
    RAVEN_TRACE("inArray", inArray)
    RAVEN_TRACE("width", width)
    RAVEN_TRACE("length", length)
    RAVEN_TRACE("emptyVal", emptyVal)

    // Calculate Statistics on the new array Don't count values = emptyVal
    // Calculate Mean
    for( int icol = 1; icol < width; icol++ )
    {
        // display the Column being processed
        cout << "Port = " << icol << endl;

        // Calculate Mean
        double sum = 0.0;
        double varsumsqr = 0.0;
        unsigned int count = 0;
        double mean = 0.0;
        double std = 0.0;
        for( int irow = 0; irow < length; irow++ )
        {
            if(inArray[icol][irow] != emptyVal)
            {
                // debugprint    cout << "inArray[" << icol << "][" << irow << "]" << inArray[icol][irow] << endl;
                sum += inArray[icol][irow];
                count++;
            }
        }
        if(count > 0) mean = sum / count;
        else mean = 99999.9;
        cout << "  Count          = " << count << endl;
        cout << "  Mean           = " << mean << endl;

        // Calculate Std
        sum = 0.0;
        count = 0;
        varsumsqr = 0.0;
        std = 0.0;
        for( int irow = 0; irow < length; irow++ )
        {
            if(inArray[icol][irow] != emptyVal)
            {
                varsumsqr += (inArray[icol][irow] - mean) * (inArray[icol][irow] - mean);
                count++;
            }
        }
        if(count > 0) std = sqrt(varsumsqr / count);
        else std = 99999.9;
        cout << "  Sigma          = " << std << endl;

        // Calculate +6Sigma
        cout << "  + 6Signma = " << +6 * std << endl;

        // Calculate -6Sigma
        cout << "  - 6Signma = " << -6 * std << endl << endl;

    } // for icol

    RAVEN_TRACE("RAVENBase::StatisticsOfFloatS2DArray", "EXIT")
} // StatisticsOfFloatS2DArray


//--------------------------------------------------------------------------------------------------------
int RAVENBase::CalculateBin(int    N,       // (in)    number of samples
                            double Fs,      // (in)    sampling frequency
                            double Ftone)   // (in)    desired tone frequency
{
    RAVEN_TRACE("RAVENBase::CalculateBin", "ENTER")
    RAVEN_TRACE( "N", N)
    RAVEN_TRACE( "Fs", Fs)
    RAVEN_TRACE( "Ftone", Ftone)

    double Mtemp     = 0.0;
    double M_local   = 0.0;
    int    M         = 0;   // (out)   bin number
    int    NyqRegion = 1;   //  0< Region1 <F2/2 ,  Fs/2<Region2<1Fs;
                            // Fs< Region3 <3F2/2, 3Fs/2<Region4<2Fs;
                            //2Fs< Region5 <5F2/2, 5Fs/2<Region6<3Fs;
                            //3Fs< Region7 <7F2/2, 7Fs/2<Region8<4Fs;
    M_local =  (Ftone * (double)(N)) / Fs;         // calculate fractional M:
    M  =  (int)(M_local + 0.5);                 // round to get an integer value for M:
    Mtemp = M;

    while( Mtemp > (N / 2) )
    {
        Mtemp = N - Mtemp;
        NyqRegion = NyqRegion + 1;
        if(Mtemp < 0)
        {
            Mtemp = (Mtemp * (-1));
        }
    }
    M = (int)Mtemp;
    RAVEN_TRACE( "M", M)

    RAVEN_TRACE("RAVENBase::CalculateBin", "EXIT")
    return M;
} // RAVENBase::CalculateBin

//
// These routines are used for the sweptS 1-port and 2-port cal
//--------------------------------------------------------------------------------------------------------
PinM RAVENBase::GetFirstPinForBrick(int brickNum)
{
    PinML ravenPins("ALL_RAVEN");
    PinM rfPin = ravenPins[0];

    if(2 == RFDIAG.GetNumBricks())
    {
        brickNum == 1 ? rfPin = ravenPins[0] : rfPin = ravenPins[1]; // for 2 bricks brickNum 1 is odd pin2 at index 0, even pin 2 at index 1
    }
    else 
    {
        rfPin = ravenPins[0]; // even pins only - first even pin 2 at index 0
    }

    return rfPin;
}

//--------------------------------------------------------------------------------------------------------
// Assumption:
// Note: +7dBm is assumed to be the max level for calibration...DCV operates at 3dB below this
// Note: nominal path gains are from the RavenHVM functional spec ... changed by empirical observation

double RAVENBase::GetMeasureMaxLevel(const RF_RCV_PATH path, const double frequency, const bool useDetector, const bool vrfmode)
{
    RAVEN_TRACE("RAVENBase::GetMeasureMaxLevel", "ENTER")

    // define level
    double f1 = RAVENBase::minFrequency;
    double f2 = 12.039;
    double f3 = RAVENBase::maxFrequency;
    double nom_path_gain_f1 = 50.0;
    double nom_path_gain_f2 = 50.0;
    double nom_path_gain_f3 = 50.0;
    double max_dig_level = 7.0;

    // Typical Path Gains
    if (path==RF_RCV_PATH_5) // Scalar 1 Highest Level 
    {
        nom_path_gain_f1 = +5.0; 
        nom_path_gain_f2 = +7.5; 
        nom_path_gain_f3 = -4.0; 
    }
    else if( path==RF_RCV_PATH_4 ) // Scalar 2 High Level 
    { 
        nom_path_gain_f1 = +20.0; 
        nom_path_gain_f2 = +22.0; 
        nom_path_gain_f3 = +18.0; 
    }
    else if(path==RF_RCV_PATH_3) // Scalar 3 Mid Level 
    {
        nom_path_gain_f1 = +36.0;  
        nom_path_gain_f2 = +38.0;  
        nom_path_gain_f3 = +35.0; 
    }
    else if(path==RF_RCV_PATH_2) // Salar 4 Low Level
    {
        nom_path_gain_f1 = +54.0; 
        nom_path_gain_f2 = +57.0; 
        nom_path_gain_f3 = +54.0; 
    }    
    else if(path==RF_RCV_PATH_1) // Scalar 5 Lowest Level 
    {
        nom_path_gain_f1 = +73.0; 
        nom_path_gain_f2 = +76.0; 
        nom_path_gain_f3 = +73.0; 
    }
    else if(path==RF_RCV_PATH_6) // Reflected High Level 
    {
        nom_path_gain_f1 = -6.0;
        nom_path_gain_f2 = -3.0;
        nom_path_gain_f3 = -6.0;
    }    
    else if(path==RF_RCV_PATH_7) // Incident 1 Low Level 
    {
        nom_path_gain_f1 = +46.0;
        nom_path_gain_f2 = +51.0;
        nom_path_gain_f3 = +48.0;
    }
    else if(path==RF_RCV_PATH_8) // Incident 2 Mid Level 
    {
        nom_path_gain_f1 = +31.0;
        nom_path_gain_f2 = +35.0;
        nom_path_gain_f3 = +32.0;
    }
    else if(path==RF_RCV_PATH_9) // Incident 3 High Level 
    {
        nom_path_gain_f1 = +12.0;
        nom_path_gain_f2 = +16.0;
        nom_path_gain_f3 = +13.0;
    }

    // linear interpulate gain at frequency between f1 and f3 
    double nom_path_gain_f;
    if(frequency <= f2)
         nom_path_gain_f= nom_path_gain_f1 + (frequency-f1)/(f2-f1)*(nom_path_gain_f2-nom_path_gain_f1);
    else
        nom_path_gain_f= nom_path_gain_f2 + (frequency-f2)/(f3-f2)*(nom_path_gain_f3-nom_path_gain_f2);


    // calculat max measure level at frequency
    double max_meas_level_f = max_dig_level - nom_path_gain_f;

    // add 26db when in verify mode due to the use of the IF DSA attenuation ( typical max ar 26dB)
    if( vrfmode)
    {
        max_meas_level_f += 26.0;
    }

    // minus 4dB when using the detector
    if(useDetector)
    {
        max_meas_level_f -= 4.0;
    }

    // limit to +23dBm
    if( max_meas_level_f > 23.0)
    {
        max_meas_level_f = 23.0;
    }

    RAVEN_TRACE("RAVENBase::GetMeasureMaxLevel", "EXIT")
  return max_meas_level_f;
}


//--------------------------------------------------------------------------------------------------------
void RAVENBase::DoDebugReadDelay()
{
    if(DebugReadDelay!=0.0)
    {
        TIME.Wait(DebugReadDelay);
    }
}

void RAVENBase::DlogGeneratorInfo()
{
    StringS dlogMessage = StringS("\n***************************       RF Generators      ***************************\n");
    pDatalogger->DLogTestMessage(1, dlogMessage);
    PinM rfPin;
    StringS ManuFactureString;
    StringS GeneratorTypeString;
    StringS GeneratorIDString;
    StringS GeneratorFirmWare;
    StringS GeneratorSerialNumber;

    bool generator1 = false;
    bool generator2 = false;
    bool generator3 = false;
    bool generator4 = false;

    int numBricks = RFDIAG.GetNumBricks();

    for( int BrickNum = 2; BrickNum <= 2; BrickNum++ )
    {
        rfPin = GetFirstPinForBrick(BrickNum);

        StringS rfPinS = rfPin.GetName();

        for( UnsignedS generatorOption = 1; generatorOption <= RFDIAG.GetNumGeneratorOptions(); ++generatorOption )
        {
            RAVEN_TRACE("generatorOption",  generatorOption)

            // Define Setups
            if(rfPin.Valid())
            {
                RAVEN_TRACE("rfPin.Valid()", "VALID")
                RFDIAG.DefineSetup("Setup", rfPin, RF_SOURCE_CW, RF_GEN_PER_PORT, generatorOption);
                RFDIAG.ResolveSetup("Setup");
            }
            else
            {
                RAVEN_TRACE("rfPin.Valid()", "NOT VALID")
                cout << "Setup is not valid" << endl;
            }

            if(RFDIAG.GetSetupResolved())
            {
                RAVEN_TRACE("RFDIAG.GetSetupResolved()", "RESOLVED")

                RFGeneratorM1D generatorID = RFDIAG.GetGeneratorID(rfPin);
                //skip generators that were already done
                if((generatorID[SITE_1][0] == RF_GENERATOR_1 && generator1) || (generatorID[SITE_1][0] == RF_GENERATOR_2 && generator2) || (generatorID[SITE_1][0] == RF_GENERATOR_3 && generator3) || (generatorID[SITE_1][0] == RF_GENERATOR_4 && generator4)) continue;

                switch( generatorID[SITE_1][0] )
                {
                case RF_GENERATOR_1:
                    generator1 = true; break;
                case RF_GENERATOR_2:
                    generator2 = true; break;
                case RF_GENERATOR_3:
                    generator3 = true; break;
                case RF_GENERATOR_4:
                    generator4 = true; break;
                } //Switch

                // get generator name and model number
                RAVEN_TRACE("RFDIAG.SendGeneratorCommand(generatorID[SITE_1][0], RF_GENERATOR_ID);", "CALL")
                RFDIAG.SendGeneratorCommand(generatorID[SITE_1][0], RF_GENERATOR_ID);
                RAVEN_TRACE("readString = RFDIAG.ReadGeneratorResponse(generatorID[SITE_1][0]);", "CALL")
                StringS readString = RFDIAG.ReadGeneratorResponse(generatorID[SITE_1][0]);
                RAVEN_TRACE("readString", readString)

                // parse the generator string
                for( int commaCount = 0, lastComma = 0, crPos = 0; crPos < readString.Length() && commaCount < 3; crPos++ )
                {
                    if(readString[crPos] == ',')
                    {
                        commaCount++;
                        switch( commaCount )
                        {
                        case 1:
                            ManuFactureString   = readString.Substring(0, crPos);  lastComma = crPos; break;
                        case 2:
                            GeneratorTypeString = readString.Substring(lastComma + 1, crPos - lastComma - 1); lastComma = crPos; break;
                        case 3:
                            GeneratorIDString   = readString.Substring(lastComma + 1, crPos - lastComma - 1);
                            GeneratorFirmWare   = readString.Substring(crPos + 1, readString.Length()); break;
                        } //Switch
                    } //if = ","
                } //if ReadString =","

                //Strip out the serial number
                for( int charcount = 0; charcount < GeneratorIDString.Length(); charcount++ )
                {
                    if(GeneratorIDString[charcount] == '/') GeneratorSerialNumber = GeneratorIDString.Substring(charcount + 1, GeneratorIDString.Length());
                }

                // get the generator option 
                rfPin = GetFirstPinForBrick(BrickNum);

                if(!using_sim) RF.DefineSetup("TestSetup", rfPin, RF_MEASURE);
                if(!using_sim) RF.ResolveSetup("TestSetup");

                RAVEN_TRACE("RFDIAG.SendGeneratorCommand(generatorID[SITE_1][0], RF_GENERATOR_OPTIONS_ID);", "CALL")
                if(!using_sim) RFDIAG.SendGeneratorCommand(generatorID[SITE_1][0], RF_GENERATOR_OPTIONS_ID);
                StringS optString ;
                if(!using_sim) optString = RFDIAG.ReadGeneratorResponse(generatorID[SITE_1][0]);
                RAVEN_TRACE("optString", optString)

                cout << "Generator ID " << generatorID[SITE_1][0] << endl;
                cout << "\tManuFacture               " << ManuFactureString << endl;
                cout << "\tGenerator Type            " << GeneratorTypeString << endl;
                //cout<< "\tGeneratorIDString       " <<GeneratorIDString <<endl;
                cout << "\tGenerator FirmWare        " << GeneratorFirmWare << endl;
                cout << "\tGenerator Serial Number   " << GeneratorSerialNumber << endl;
                cout << "\tGenerator Options         " << optString << endl;

                // Get Generator relay switch counts and errors
                FloatS1D relayS1D(2);
                StringS relayCountStr;
                for (int relayNum = 1; relayNum <= 5; ++relayNum)
                {
                  relayS1D[0] = relayNum;
                  RFDIAG.SendGeneratorCommand(generatorID[SITE_1][0], RF_GENERATOR_EVENT_COUNTER, relayS1D);
                  relayCountStr = RFDIAG.ReadGeneratorResponse(generatorID[SITE_1][0]);
                  if (relayNum > 0)
                  {
                    std::cout << "\tRelay" << relayNum-0 << " switch count : " << relayCountStr << std::endl;
                  }
                }

                RFDIAG.SendGeneratorCommand(generatorID[SITE_1][0], RF_GENERATOR_SYSTEM_ERROR_ALL);
                StringS errorStr = RFDIAG.ReadGeneratorResponse(generatorID[SITE_1][0]);
                std::cout << "\tGenerator Errors          " << errorStr << std::endl;

                RFDIAG.SendGeneratorCommand(generatorID[SITE_1][0], RF_GENERATOR_SYSTEM_ERROR_ALL);
                errorStr = RFDIAG.ReadGeneratorResponse(generatorID[SITE_1][0]);
                std::cout << "\tGenerator Errors 2nd read " << errorStr << std::endl << std::endl;

            } //if resolved
            else
            {
                RAVEN_TRACE("RFDIAG.GetSetupResolved()", "NOT RESOLVED")
            }
        } //for generator option
    } //for Brick
} // void RAVENBase::DlogGeneratorInfo()



FloatS RAVENBase::MeasureNoise(NoiseMsrStruct msrNoiseParams)
{
   FloatM1D dataArray(msrNoiseParams.digNumSamples * msrNoiseParams.numofAverages);
   FloatS samplingWaitTime = 2 * msrNoiseParams.digNumSamples / msrNoiseParams.digSampleRate;
  
   RAVEN_TRACE("MeasureNoise Connect Trigger", "")
   RFDIAG.ConnectTrigger(msrNoiseParams.msrPin);

   RAVEN_TRACE(" Set Digitizer", "")
   RF.SetDigitizer(   msrNoiseParams.msrPin, msrNoiseParams.digSampleRate, msrNoiseParams.digNumSamples, msrNoiseParams.digFilter, UTL_VOID, 1, RF_AVERAGE_POWER, msrNoiseParams.numofAverages, true);

   if (RavenTrace) cout << "MeasureNoise Set Measure User. Frequency " << msrNoiseParams.frequency << "noiseFilterType " << msrNoiseParams.msrFilterType << "\tfilterValue: " << msrNoiseParams.msrFilter << endl;
   RFDIAG.SetMeasureUser(msrNoiseParams.msrPin, msrNoiseParams.receivePath, RFMeasureModeS(RF_SCALAR), msrNoiseParams.receiveLevel, msrNoiseParams.frequency, msrNoiseParams.LoOffset, msrNoiseParams.msrFilterType, msrNoiseParams.msrFilter,7e6,RF_IF_PATH_GAIN,1);

RF_BRICK brickNum;
RF_MODULE portModuleNum;
UnsignedS  portNum = 1;
GetBrickAndModule(msrNoiseParams.msrPin[0], brickNum, portModuleNum);                                                                                            
//RFDIAG.SetPortRcvInput(brickNum, portModuleNum, portNum, RF_PORT_RCV_MODE_SCALAR, 4.0, true, 0);
//RFDIAG.Dump(brickNum);


  RFDIAG.ConnectTrigger(msrNoiseParams.msrPin);

   RAVEN_TRACE("MeasureNoise Prepare()", "")
   RF.Prepare();

   RAVEN_TRACE("MeasureNoise Start Digitizer", "")
   RF.StartMeasure(msrNoiseParams.msrPin);

   RAVEN_TRACE("MeasureNoise SetQuietMode (true);", "")
   RF.SetQuietMode (true);

   TIME.Wait(0.05);
   RAVEN_TRACE("MeasureNoise ForceTrigger;", "")
   for (int n = 0; n < msrNoiseParams.numofAverages; n++)
   {
      RFDIAG.GenerateTrigger(   msrNoiseParams.msrPin);
      ForceTrigger(msrNoiseParams.msrPin);   //Force the trigger to happen now by reading a test register in the DigHsb
      TIME.Wait(samplingWaitTime);
   }

   RAVEN_TRACE("MeasureNoise SetQuietMode (false);", "")
   RF.SetQuietMode (false);

   TIME.Wait(0.05);

   if (RavenTrace) cout << " MeasureNoise ReadTimeDomain."<< endl;
   RF.ReadTimeDomain(msrNoiseParams.msrPin[0], RF_DATA_RAW, dataArray, UTL_VOID);

   BoolS plotEnabled = false;
   if (plotEnabled)
   {

      if (RavenTrace) cout << " MeasureNoise Plot Enabled." << endl;
      FloatS freqStep = msrNoiseParams.digSampleRate / msrNoiseParams.digNumSamples;
      FloatM1D fft = (MATH.PowerFFT(dataArray.Slice(0, msrNoiseParams.digNumSamples - 1)) * 10);     //Watts/mWatts

      fft = 10 * MATH.Log(fft);

      if (RavenTrace) cout << "FFT Size: " << fft.GetSize() << endl;

      StringS1D headers(2, "");
      FloatS2D plotData(fft.GetSize(), 2);

      BoolS Persist_Mode = true;
      GNUPlotSV  freqResponsePlot(msrNoiseParams.plotName, msrNoiseParams.plotName);
      freqResponsePlot.SetBinaryDataFileMode(false);
      freqResponsePlot.SetPersist(true);
      freqResponsePlot.WriteToPipe("set autoscale y;");

      freqResponsePlot.SetXLabel("Frequency");
      freqResponsePlot.SetYLabel("W");

      headers[0] = "Freq MHz";
      headers[1] = msrNoiseParams.plotName;

      if (RavenTrace) cout << " PlotData Setup the Plot Parameters.collect plotdata" << endl;
      for (int n = 0; n < fft.GetSize(); n++)
      {
         plotData[n][0] = n * freqStep;;
         plotData[n][1] = fft[SITE_1][n];
      }

      if (RavenTrace) cout << " PlotData Setup the Plot Parameters. send it to the plotter" << endl;
      freqResponsePlot.PlotXY(plotData, headers);
      freqResponsePlot.Close();

      WriteSVArray(plotData, headers, "/tmp/" + msrNoiseParams.plotName + ".txt");


   }

   if (RavenTrace) cout << " MeasureNoise Process Data."<< endl;
   FloatM noiseMeasurement = RFS::MATH::PowerAverage(UTL::FloatM1D(dataArray), int(msrNoiseParams.numofAverages),int(msrNoiseParams.processHotCold),int(msrNoiseParams.digNumSamples),int(msrNoiseParams.startBin),int(msrNoiseParams.stopBin),int(msrNoiseParams.numSpursToRemove),double(msrNoiseParams.LoOffsetIndex), double(  msrNoiseParams.digSampleRate/msrNoiseParams.digNumSamples));
   if (RavenTrace) cout << " MeasureNoise return (noiseMeasurment) =  "<< noiseMeasurement[SITE_1]  << endl;


   if (RavenTrace)
   {
      int start=0;
      FloatS1D  dataSlice;  
      for (int n =0; n < msrNoiseParams.numofAverages; ++n)
      {
         dataSlice = dataArray[SITE_1].Slice(start, start + msrNoiseParams.digNumSamples - 1);
         cout<<"dataArray Slice: " <<  n     <<"\t Max: " << MATH.Max(dataSlice) <<  "\tMin: " <<  MATH.Min(dataSlice)  <<endl;
         start += msrNoiseParams.digNumSamples;
      }
    }
   return (noiseMeasurement[SITE_1]);
} // MeasureNoise


///////////////////////////////////////////////////// CLOSEST PRIME NUMBER /////////////////////////////////////////////////////////////
  
void RAVENBase::CreatePrimes() 
{ 
    int n = MAX_PRIME_NUMS; 
  
    // In general Sieve of Sundaram, produces PrimeNums 
    // smaller than (2*x + 2) for a number given 
    // number x 
    int nNew = sqrt(n); 
  
    // This array is used to separate numbers of the 
    // form i+j+2ij from others where  1 <= i <= j 
    int marked[n/2+500]; // = {0};
    for(int i=0; i<(n/2+500); i++)
    {
        marked[i]=0;
    }
  
    // eliminate indexes which does not produce PrimeNums 
    for (int i=1; i<=(nNew-1)/2; i++) 
        for (int j=(i*(i+1))<<1; j<=n/2; j=j+2*i+1) 
            marked[j] = 1; 
  
    // Since 2 is a prime number 
    PrimeNums.push_back(2); 
  
    // Remaining PrimeNums are of the form 2*i + 1 such 
    // that marked[i] is false. 
    for (int i=1; i<=n/2; i++) 
        if (marked[i] == 0) 
            PrimeNums.push_back(2*i + 1); 

} 
  
// modified binary search to find nearest prime less than N 
int RAVENBase::BinarySearch(int left,int right,int n) 
{ 
    if (left<=right) 
    { 
        int mid = (left + right)/2; 
  
        // base condition is, if we are reaching at left 
        // corner or right corner of PrimeNums[] array then 
        // return that corner element because before or 
        // after that we don't have any prime number in 
        // PrimeNums array 
        if (mid == 0 || mid == PrimeNums.size()-1) 
            return PrimeNums[mid]; 
  
        // now if n is itself a prime so it will be present 
        // in PrimeNums array and here we have to find nearest 
        // prime less than n so we will return PrimeNums[mid-1] 
        if (PrimeNums[mid] == n) 
            return PrimeNums[mid-1]; 
  
        // now if PrimeNums[mid]<n and PrimeNums[mid+1]>n that 
        // mean we reached at nearest prime 
        if (PrimeNums[mid] < n && PrimeNums[mid+1] > n) 
            return PrimeNums[mid]; 
        if (n < PrimeNums[mid]) 
            return BinarySearch(left, mid-1, n); 
        else
            return BinarySearch(mid+1, right, n); 
    } 
    return 0; 
} 
  
// Driver program to run the case 
int RAVENBase::FindClosesPrimeToNum( int n) 
{ 
    // CreatePrimes(); 

    int closest_prime = BinarySearch(0, PrimeNums.size()-1, n);

    if(RavenTrace) cout << "closest_prime to " << n << " = " <<  closest_prime << endl;    
    return closest_prime; 
} 

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void RAVENBase::DatalogPassFailForRFBrick(bool taskPass)
{
    //std::cout << "taskPass = " << taskPass << std::endl;

    for( int brickNum = 1, ravenBrick = 3-RFDIAG.GetNumBricks(); brickNum <= RFDIAG.GetNumBricks(); ++brickNum, ++ravenBrick )
    {
        IntS slotNum = RFDIAG.GetBrickSlot( (RF_BRICK)ravenBrick );
        if (taskPass)
        {
            pDatalogger->DLogPassMessage((int)slotNum, 0, 0, "", "");
        }
        else
        {
            pDatalogger->DLogFailMessage((int)slotNum, 0, 0, "", "");
        }
    }
}


