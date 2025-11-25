// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: May 10, 2010
// File: RF32Base.cpp
// Description: RF32 DCV source file
// 

#include "RF32Base.h"
#include "dsp/diag/DSPDiag.h"
#include "system/diag/SYSTEMDiag.h"
#include "DiagCommonSupport.h"            // for WriteSVArray
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/manager/InstrumentTable.h"
#include "core/instrument_generic/generic/Instrument.h"
#include "core/instrument_generic/generic/InstrumentModule.h"
#define EXCLUDE_DATACORE
#include "AwgHsb/AwgHsb.h"
#include "DigHsb/DigHsb.h"
#include "InitTester.h"

#include "cosmos/cap/area/CapArea.h"


using namespace LTXC;
using namespace Cosmos;
using namespace UDS;
using namespace DCV;

using namespace std;

BoolS gRF32LimitFocusedFrequenciesTo6GHz; // used by ScalareSourceCalibration. done for expedience. should be refactored to eliminate global variable.

const double minFreq1 = 800.0e3;
const double minFreq2 = 95.0e3;

gFilterCombo gFilterComboArray[NUM_FILTER_COMBOS] =
{
	//     diplexer                filter               minFreq   cutoffFreq  description           incrFreq     digfilter
	{ RF_PORT_DIPLEXER_7MHZ,   RF_PORT_FILTER_BP_1MHZ,   minFreq1, 1.3e6,    "DPLX 7MHz, LPF 1MHz  ", 1000.0, RF_DIG_BYPASS },
	{ RF_PORT_DIPLEXER_7MHZ,   RF_PORT_FILTER_LP_25MHZ,  minFreq2, 7.0e6,    "DPLX 7MHz, LPF 25MHz ", 8000.0, RF_DIG_BYPASS },
	{ RF_PORT_DIPLEXER_50MHZ,  RF_PORT_FILTER_BP_1MHZ,   minFreq1, 1.3e6,    "DPLX 50MHz, LPF 1MHz  ", 1000.0, RF_DIG_BYPASS },
	{ RF_PORT_DIPLEXER_50MHZ,  RF_PORT_FILTER_LP_25MHZ,  minFreq2, 25.0e6,   "DPLX 50MHz, LPF 25MHz ", 16000.0, RF_DIG_BYPASS },
	{ RF_PORT_DIPLEXER_50MHZ,  RF_PORT_FILTER_LP_50MHZ,  minFreq2, 50.0e6,   "DPLX 50MHz, LPF 50MHz ", 16000.0, RF_DIG_BYPASS },
	{ RF_PORT_DIPLEXER_200MHZ, RF_PORT_FILTER_BP_1MHZ,   minFreq1, 1.3e6,    "DPLX 200MHz, LPF 1MHz  ", 16000.0, RF_DIG_BYPASS },
	{ RF_PORT_DIPLEXER_200MHZ, RF_PORT_FILTER_LP_25MHZ,  minFreq2, 25.0e6,   "DPLX 200MHz, LPF 25MHz ", 16000.0, RF_DIG_BYPASS },
	{ RF_PORT_DIPLEXER_200MHZ, RF_PORT_FILTER_LP_50MHZ,  minFreq2, 50.0e6,   "DPLX 200MHz, LPF 50MHz ", 16000.0, RF_DIG_BYPASS },
	{ RF_PORT_DIPLEXER_200MHZ, RF_PORT_FILTER_LP_100MHZ, minFreq2, 100.0e6,  "DPLX 200MHz, LPF 100MHz", 16000.0, RF_DIG_BYPASS },
    { RF_PORT_DIPLEXER_200MHZ, RF_PORT_FILTER_LP_200MHZ, minFreq2, 200.0e6,  "DPLX 200MHz, LPF 200MHz", 16000.0, RF_DIG_BYPASS }, // max freq = 1.4xcutoff
    { RF_PORT_DIPLEXER_200MHZ, RF_PORT_FILTER_LP_200MHZ,  100.0e6, 194.0e6,  "DPLX 200MHz, LPF 200MHz, BPF 150MHz", 16000.0, RF_DIG_FLT_1 },  // HBIRD Rev 03 Board, minfreq=0.9xminfreq, maxfreq = 1.05xcutoff
                                                                                                                                  
    { RF_PORT_DIPLEXER_200MHZ, RF_PORT_FILTER_LP_200MHZ,  250.0e6, 350.0e6,  "DPLX 200MHz, LPF 200MHz, BPF 300MHz", 16000.0, RF_DIG_FLT_2 },  // HBIRD Rev 03 Board not calibrated at this time since RF32 IF doesn't go above 200MHz yet, but store zero in calfactors.

    { RF_PORT_DIPLEXER_7MHZ,   RF_PORT_FILTER_LP_50MHZ,   minFreq2, 7.0e6,   "DPLX 7MHz,   LPF 50MHz ", 8000.0, RF_DIG_BYPASS },   // not calibrated, but store zero in calfactors
    { RF_PORT_DIPLEXER_7MHZ,   RF_PORT_FILTER_LP_100MHZ,  minFreq2, 7.0e6,   "DPLX 7MHz,   LPF 100MHz", 8000.0, RF_DIG_BYPASS },   // not calibrated, but store zero in calfactors
    { RF_PORT_DIPLEXER_7MHZ,   RF_PORT_FILTER_LP_200MHZ,  minFreq2, 7.0e6,   "DPLX 7MHz,   LPF 200MHz", 8000.0, RF_DIG_BYPASS },   // not calibrated, but store zero in calfactors
    { RF_PORT_DIPLEXER_50MHZ,  RF_PORT_FILTER_LP_100MHZ,  minFreq2, 50.0e6,  "DPLX 50MHz,  LPF 100MHz", 16000.0, RF_DIG_BYPASS },  // not calibrated, but store zero in calfactors
    { RF_PORT_DIPLEXER_50MHZ,  RF_PORT_FILTER_LP_200MHZ,  minFreq2, 50.0e6,  "DPLX 50MHz,  LPF 200MHz", 16000.0, RF_DIG_BYPASS }   // not calibrated, but store zero in calfactors

};

// Initiaize Static properties
RFAutoCalStatusS RF32Base::AutoCalLbStatus = RF_AUTOCAL_NUM;  // no status
UTL_RF_CAL_OBJECT* RF32Base::pRF32CalObj;
BoolS RF32Base::CalObjStatus = false;
BoolS RF32Base::FactoryMode = false;              
BoolS RF32Base::ExpandedDatalog = false;
BoolS RF32Base::ResumeCal = false;              
BoolS RF32Base::ForceFullCal = true;  
BoolS RF32Base::DoSerialMeasure = false;  
BoolS RF32Base::AlwaysSaveCalFile = false;
BoolS RF32Base::Enable_HIGH_SNR;
BoolS RF32Base::TaskTrace = false;
BoolS RF32Base::RFDumpTrace = false;
BoolS RF32Base::TimeTrace = false;
BoolS RF32Base::UseOpToolOpVars = false;
BoolS RF32Base::UniqueTestIDPerPort = false;
BoolS RF32Base::TaskSetupPassed = true;             // assigned by RF32SetupTask TRUE by default - TRUE = Task Setup passed.
BoolS RF32Base::ContinueOnCheckSetupFail = false;   // TRUE = Continue Checker Tests on RF32CheckSetup fail.
BoolS RF32Base::IgnoreHSBCalibrationState = false;
BoolS RF32Base::SWGsAreInstalled = false;
BoolS RF32Base::ScaSrc_LimitFocusedFrequenciesTo6GHz = true; // assigned TaskGroupSetup for Cal. used by each Scalar Source task.

StringS RF32Base::UserCalModeString = "FULL";                      
RFCalibrationScopeS RF32Base::UserCalMode = RF_CALIBRATION_FULL_CAL;                
StringS RF32Base::EngineeringCalModeString = "PARALLEL";               
RFEngineeringCalibrationModeS RF32Base::EngineeringCalMode = RF_ENG_CAL_PARALLEL;
RFEngineeringCalibrationModeS RF32Base::PreviousCalMode = RF_ENG_CAL_PARALLEL; 


UnsignedS  RF32Base::Override_DownConvertCaptureSize = 0;
FloatS RF32Base::Override_DownConvertIfFreq = 0.0;
FloatS RF32Base::Override_DownConvertSampleFreq = 0.0;
UnsignedS RF32Base::Override_DownConvertNumUtps = 0;
UnsignedS RF32Base::Override_DownConvertCapturesPerLoop = 0;
FloatS RF32Base::Override_DownConvertLevelSettleTime = 0.0;
BoolS RF32Base::DownConvertEnabled = true;

StringS RF32Base::TesterNameString = "";
StringS RF32Base::Brick1SnRevString = "";
StringS RF32Base::Brick2SnRevString = "";
StringS RF32Base::SystemIdentificationString = "";
StringS RF32Base::SystemIdentificationStringNS = "";
StringS RF32Base::TaskGroupStartTimeString = "";
StringS RF32Base::SystemIdentificationWithTaskGroupStartTimeString = "";
StringS RF32Base::SystemIdentificationWithTaskGroupStartTimeStringNS = "";

StringS RF32Base::AutocalPN = "";                       // stores Part Number of Autocal being used
StringS RF32Base::AutocalSN = "";                       // stores Serial Number of Autocal being used




ArrayOfFloatS2D RF32Base::ScalarSourceVerifyTolerance;    
FloatS2D RF32Base::ScalarMeasureVerifyTolerance; 

BoolS RF32Base::IsDIGHB = false;
BoolS RF32Base::EnableWriteTmpPlotFiles = true;
BoolS RF32Base::EnableHBHS = false;        // Depends on IsDIGHB and EnableDIGHBStep3
BoolS RF32Base::EnableDIGHBStep3 = true;

//TODO make these task parameters
FloatS RF32Base::InitializeDelay= 2.0;    // After RF.Initialize()
FloatS RF32Base::ALBNoiseOnOffDelay= 0.200; // After making ALB Noise ON/OFF connections
FloatS RF32Base::ALBConnectDelay = 0.100;   // After making ALB port connections
FloatS RF32Base::AdjPortDelay = 0.020;      // After making Adjacent Port change
FloatS RF32Base::SourceDelay = 0.002;       // Measure After SetSource  
FloatS RF32Base::ReflectDelay = 0.00005;    // Measure After switching vector port reflection path 
FloatS RF32Base::DigitizerDelay = 0.030;    // Measure After Digitizer change
FloatS RF32Base::FilterDelay = 0.010;       // Measure After IF Filter Path change
                                            
FloatS RF32Base::NoiseDelay = 0.025;       // Measure After IF Filter Path change
                                            
FloatS RF32Base::DetectorDelay = 0.050;     // Measure After Detector change
FloatS RF32Base::FrequencyDelay = 0.001;    // Measure After Source frequency change
FloatS RF32Base::DSADelay = 0.001;          // Measure After RF or IF DSA code change
FloatS RF32Base::DigiPotDelay = 0.002;      //0.001  Changed by mcollins 20120503 due to failures on mx4  // Measure After RF PA DigiPot code change
FloatS RF32Base::ExtSourceDelay = 0.030;    //0.030;    // Measure After External source level change
FloatS RF32Base::ExtFrequencyDelay = 0.010; // Measure After External source frequency change
FloatS RF32Base::ExtMeterDelay = 0.005;     // Measure After RF source level change to PowerMeter
FloatS RF32Base::AwgDelay = 0.010;          // After Awg change
FloatS RF32Base::MaxSourceLevel = 10.0;     // dB, Maximum Level to be sourced to avoid compression for Cal and Verify
FloatS RF32Base::MeasureLevelBelowMax = 3.0;// dB, Used by Scalar Measure RF, IF and IFFreq so that ScrRefTable levels are coordinated
FloatS RF32Base::IFReferenceRFDiagnosticFrequency = 1.0e9; // RF frequency used to test IF and IFFreq 

static double gScaSrcRefTable[REF_NUM_PORTS][REF_NUM_FREQS][REF_NUM_LEVELS]; // 32ports, 8000 freqs(1MHz increment), +23..-70dBm. Initialize in TaskGroupSetup

FloatS RF32Base::maxGeneratorLevel = 20.0;
FloatS RF32Base::minGeneratorLevel= -100;
FloatS RF32Base::offGeneratorFrequency=10e6;
FloatS RF32Base::offLOFrequency = 10e6;
FloatS RF32Base::minLOLevel = -20.0;
FloatS RF32Base::parkVaunixLevel = -39.0;
FloatS RF32Base::parkVaunixFreq = 9.99e9;

float RF32Base::SGSKernalVersion = 0.0;

/*
//Noise Calibration and verify parameters orignal using BPF
RF_FILTER_TYPE RF32Base::NoiseFilterType = RF_FILTER_BAND_PASS;
FloatS RF32Base::NoiseFiltervalue = 1e6;
FloatS RF32Base::NoiseDiplexerValue = 7e6;
FloatS RF32Base::NoiseDigHsbFilter = 100.0e6;
FloatS RF32Base::NoiseSampleRate = 4.096e6;
IntS RF32Base::NoiseNumsamples = 4096;
FloatS RF32Base::NoiseLOoffset = 1.101e6;
FloatS RF32Base::NoiseStartFreq = 850e3;
FloatS RF32Base::NoiseStopFreq = 1250e3;
*/

//new Algorithm using 7Mhz diplexer 25Mhz Low pass filter etc
RF_FILTER_TYPE RF32Base::NoiseFilterType = RF_FILTER_LOW_PASS;
FloatS RF32Base::NoiseFiltervalue = 25e6;
FloatS RF32Base::NoiseDiplexerValue = 7e6;
FloatS RF32Base::NoiseDigHsbFilter = 21.0e6; //1e9;   //21.0e6;
FloatS RF32Base::NoiseSampleRate = 24.576e6;
IntS RF32Base::NoiseNumsamples = 4096;
FloatS RF32Base::NoiseLOoffset = 4.998e6;
FloatS RF32Base::NoiseStartFreq = 3e6;
FloatS RF32Base::NoiseStopFreq = 6.996e6;

FloatM1D RF32Base::receiveDSAValue(1,0.0);       //receive DSA value
FloatS RF32Base::NoiseIFdsaValue = 0;       //IF DSA value
BoolS RF32Base::NoiseGain1 = true;          //RF amplifier 1
BoolS RF32Base::NoiseGain2 = true;          //RF amplifier 2
BoolS RF32Base::LOLowFrequencyAmp= true;    //LO Low frequency amplifier tru < 3.4GHz


IntS RF32Base::NoiseStartBin = MATH.Round(NoiseStartFreq /(NoiseSampleRate/NoiseNumsamples));
IntS RF32Base::NoiseStopBin = MATH.Round(NoiseStopFreq /(NoiseSampleRate/NoiseNumsamples));
IntS RF32Base::NoiseLObin= MATH.Round(NoiseLOoffset/(NoiseSampleRate/NoiseNumsamples));
FloatS RF32Base::NoiseMeasureTime = 1.1*NoiseNumsamples/NoiseSampleRate;


// Constructor
RF32Base::RF32Base()
{
	pDatalogger = new UnisonDlog();
	pRF32CalObj = RFDIAG.GetCalObject();
	RF32DiagName = "";			
//	UserCalModeString = "FULL";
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
}


//--------------------------------------------------------------------------------------------------------
// Destructor
RF32Base::~RF32Base()
{
	delete( pDatalogger );
}

//--------------------------------------------------------------------------------------------------------
BoolS RF32Base::GetResumeCal()      // get Global Option: OpVar "ResumeCal"
{
    if( TaskTrace ) cout << "Executing -> " << "RF32Base::GetResumeCal " << endl;

    BoolS rtnCalResume = ResumeCal; // initially defined statically as false

    if( !IsSequencerSMCPlus() )
    {
        // using Optool
        StringS opvar = "ResumeCal";
        rtnCalResume = GetBoolOpVar( opvar );
    }
    else
    {
        // using SMCPlus
        try
        {
            LTXC::Cosmos::CapArea::Pointer capGuiOptionsArea (LTXC::Cosmos::CapArea::rootArea("DCV.GUIOPTIONS.INSTSPEC"));

            //Set instrument name
            string instrName("RF32");
            capGuiOptionsArea->setS("InstName", instrName);

            //Set parameter name
            string ParName ="ResumeCal";
            capGuiOptionsArea->setS("ParamName", ParName);

            // "ResumeCal" parameters type is 'Checkbox'(bool), so use getB()
            bool bValue;
            capGuiOptionsArea->getB("BoolVal", bValue);
            rtnCalResume = bValue;
            if( TaskTrace ) cout << "RF32 Instrument Specific Global Variable: ResumeCal = " << rtnCalResume  << endl;
        }
        catch( Cosmos::RuntimeError &err )
        {
            cout << "RF32 Instrument Specific Global Variable ResumeCal Error:" << endl << err.what() << endl << ", Defaulting to " << rtnCalResume << endl;
        }
        catch( ... )
        {
            cout << "RF32 Instrument Specific Global Variable ResumeCal Error: Unknown error detected" << ", Defaulting to " << rtnCalResume <<endl;
        }  
    }

    return( rtnCalResume );
} // GetResumeCal

//--------------------------------------------------------------------------------------------------------
BoolS RF32Base::GetForceFullCal()   // get Global Option: OpVar "ForceFullCal"
{
    if( TaskTrace ) cout << "Executing -> " << "RF32Base::GetForceFullCal " << endl;

    BoolS rtnForceFullCal = ForceFullCal; // initially defined statically as true

    if( !IsSequencerSMCPlus() )
    {
        // using Optool
        StringS opvar = "IncrementalCal";
        rtnForceFullCal = !GetBoolOpVar( opvar );
    }
    else
    {
        // using SMCPlus
        try
        {
            LTXC::Cosmos::CapArea::Pointer capGuiOptionsArea (LTXC::Cosmos::CapArea::rootArea("DCV.GUIOPTIONS.INSTSPEC"));

            //Set instrument name
            string instrName("RF32");
            capGuiOptionsArea->setS("InstName", instrName);

            //Set parameter name
            string ParName ="IncrementalCal";
            capGuiOptionsArea->setS("ParamName", ParName);

            // "Incremental" parameters type is 'Checkbox'(bool), so use getB() - inverse of ForceFullCal
            bool bValue;
            capGuiOptionsArea->getB("BoolVal", bValue);
            rtnForceFullCal = !bValue;
            if( TaskTrace ) cout << "RF32 Instrument Specific Global Variable: ForceFullCal = " << rtnForceFullCal  << endl;
        }
        catch( Cosmos::RuntimeError &err )
        {
            cout << "RF32 Instrument Specific Global Variable ForceFullCal(!IncrementalCal) Error:" << endl << err.what() << endl << ", Defaulting to " << rtnForceFullCal << endl;
        }
        catch( ... )
        {
            cout << "RF32 Instrument Specific Global Variable ForceFullCal(!IncrementalCal) Error: Unknown error detected" << ", Defaulting to " << rtnForceFullCal <<endl;
        }
    }

    return( rtnForceFullCal );
} // GetForceFullCal

//--------------------------------------------------------------------------------------------------------
BoolS RF32Base::GetExpandedDatalog()      // get Global Option:  "ExpandedDatalog"
{
    if( TaskTrace ) cout << "Executing -> " << "RF32Base::GetExpandedDatalog " << endl;

    BoolS rtnExpandedDatalog = ExpandedDatalog; // initially defined statically as false

    if( !IsSequencerSMCPlus() )
    {
        // using Optool
        StringS opvar = "ExpandedDatalog";
        rtnExpandedDatalog = GetBoolOpVar( opvar );
    }
    else
    {
        // using SMCPlus
        try
        {
            LTXC::Cosmos::CapArea::Pointer capGuiOptionsArea (LTXC::Cosmos::CapArea::rootArea("DCV.GUIOPTIONS.INSTSPEC"));

            //Set instrument name
            string instrName("RF32");
            capGuiOptionsArea->setS("InstName", instrName);

            //Set parameter name
            string ParName ="ExpandedDatalog";
            capGuiOptionsArea->setS("ParamName", ParName);

            // "ExpandedDatalog" parameters type is 'Checkbox'(bool), so use getB()
            bool bValue;
            capGuiOptionsArea->getB("BoolVal", bValue);
            rtnExpandedDatalog = bValue;
            if( TaskTrace ) cout << "RF32 Instrument Specific Global Variable: ExpandedDatalog = " << rtnExpandedDatalog  << endl;
        }
        catch( Cosmos::RuntimeError &err )
        {
            cout << "RF32 Instrument Specific Global Variable ExpandedDatalog Error:" << endl << err.what() << endl << ", Defaulting to " << rtnExpandedDatalog << endl;
        }
        catch( ... )
        {
            cout << "RF32 Instrument Specific Global Variable ExpandedDatalog Error: Unknown error detected" << ", Defaulting to " << rtnExpandedDatalog <<endl;
        }  
    }

    return( rtnExpandedDatalog );
} // GetExpandedDatalog

//--------------------------------------------------------------------------------------------------------
BoolS RF32Base::GetUseServiceFFF()      // get Global Option:  "UseServiceFFF"
{
    if( TaskTrace ) cout << "Executing -> " << "RF32Base::GetUseServiceFFF " << endl;

    BoolS rtnUseServiceFFF = UseServiceFFF; // initially defined statically as false

    if( !IsSequencerSMCPlus() )
    {
        // using Optool
        StringS opvar = "UseServiceFFF";
        rtnUseServiceFFF = GetBoolOpVar( opvar );
    }
    else
    {
        // using SMCPlus
        try
        {
            LTXC::Cosmos::CapArea::Pointer capGuiOptionsArea (LTXC::Cosmos::CapArea::rootArea("DCV.GUIOPTIONS.INSTSPEC"));

            //Set instrument name
            string instrName("RF32");
            capGuiOptionsArea->setS("InstName", instrName);

            //Set parameter name
            string ParName ="UseServiceFFF";
            capGuiOptionsArea->setS("ParamName", ParName);

            // "UseServiceFFF" parameters type is 'Checkbox'(bool), so use getB()
            bool bValue;
            capGuiOptionsArea->getB("BoolVal", bValue);
            rtnUseServiceFFF = bValue;
            if( TaskTrace ) cout << "RF32 Instrument Specific Global Variable: UseServiceFFF = " << rtnUseServiceFFF  << endl;
        }
        catch( Cosmos::RuntimeError &err )
        {
            cout << "RF32 Instrument Specific Global Variable UseServiceFFF Error:" << endl << err.what() << endl << ", Defaulting to " << rtnUseServiceFFF << endl;
        }
        catch( ... )
        {
            cout << "RF32 Instrument Specific Global Variable UseServiceFFF Error: Unknown error detected" << ", Defaulting to " << rtnUseServiceFFF <<endl;
        }  
    }

    return( rtnUseServiceFFF );
} // GetUseServiceFFF

//--------------------------------------------------------------------------------------------------------
BoolS RF32Base::GetUseDefaultFFF()      // get Global Option:  "UseDefaultFFF"
{
    if( TaskTrace ) cout << "Executing -> " << "RF32Base::GetUseDefaultFFF " << endl;

    BoolS rtnUseDefaultFFF = UseDefaultFFF; // initially defined statically as false

    if( !IsSequencerSMCPlus() )
    {
        // using Optool
        StringS opvar = "UseDefaultFFF";
        rtnUseDefaultFFF = GetBoolOpVar( opvar );
    }
    else
    {
        // using SMCPlus
        try
        {
            LTXC::Cosmos::CapArea::Pointer capGuiOptionsArea (LTXC::Cosmos::CapArea::rootArea("DCV.GUIOPTIONS.INSTSPEC"));

            //Set instrument name
            string instrName("RF32");
            capGuiOptionsArea->setS("InstName", instrName);

            //Set parameter name
            string ParName ="UseDefaultFFF";
            capGuiOptionsArea->setS("ParamName", ParName);

            // "UseDefaultFFF" parameters type is 'Checkbox'(bool), so use getB()
            bool bValue;
            capGuiOptionsArea->getB("BoolVal", bValue);
            rtnUseDefaultFFF = bValue;
            if( TaskTrace ) cout << "RF32 Instrument Specific Global Variable: UseDefaultFFF = " << rtnUseDefaultFFF  << endl;
        }
        catch( Cosmos::RuntimeError &err )
        {
            cout << "RF32 Instrument Specific Global Variable UseDefaultFFF Error:" << endl << err.what() << endl << ", Defaulting to " << rtnUseDefaultFFF << endl;
        }
        catch( ... )
        {
            cout << "RF32 Instrument Specific Global Variable UseDefaultFFF Error: Unknown error detected" << ", Defaulting to " << rtnUseDefaultFFF <<endl;
        }  
    }

    return( rtnUseDefaultFFF );
} // GetUseDefaultFFF

//--------------------------------------------------------------------------------------------------------
void RF32Base::GetGlobalOptions()
{
	if( TaskTrace ) cout << "Executing -> " << "RF32Base::GetGlobalOptions " << endl;


    if( using_sim )
    {
        cout << "USING SIMULATION " << endl;

        // Indicate whether the Target value will be datalogged instead of the Actual value ( Get DLogUseTargetInSim SMC+ Datalog Preferences )
        if( TaskTrace ) 
        {
            try
            {
                LTXC::Cosmos::CapArea::Pointer capDatalogArea( LTXC::Cosmos::CapArea::rootArea("DCV.GUIOPTIONS.PREFERENCES"));
                cout <<" RF32Base CAP created: capDatalogArea = "<< capDatalogArea->getAreaName().c_str()<<std::endl;
                cout << "RF32Base CAP HELP: "<< capDatalogArea->help("") << endl;

                // "Datalog target value when simulating" boolean preference
                bool dLogUseTargetInSim;
                capDatalogArea->getB("DLogUseTargetInSim", dLogUseTargetInSim);
                cout << "capDatalogArea->getB(\"DLogUseTargetInSim\", " << dLogUseTargetInSim  << ")" << endl;
            }
            catch( Cosmos::RuntimeError &err )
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
    if( UseServiceFFF || UseDefaultFFF )
        ForceFullCal = false;  // must have an existing RF32Calibration file in incremental mode
	if( TaskTrace || UseServiceFFF || UseDefaultFFF )
	{ 
		cout << "FactoryMode = " << FactoryMode <<  endl;
		cout << "ResumeCal = " << ResumeCal <<  endl;
		cout << "ForceFullCal = " << ForceFullCal <<  endl;
        cout << "ExpandedDatalog = " << ExpandedDatalog <<  endl;
        cout << "UseServiceFFF = " << UseServiceFFF <<  endl;
        cout << "UseDefaultFFF = " << UseDefaultFFF <<  endl;
	}
} // GetGlobalOptions()

//--------------------------------------------------------------------------------------------------------
void RF32Base::ClearScaSrcRefTable()
{
    for( int p = 0; p < REF_NUM_PORTS; p++ )
        for( int f = 0; f < REF_NUM_FREQS; f++ )
            for( int l = 0; l < REF_NUM_LEVELS; l++ )
                gScaSrcRefTable[p][f][l] = 9999.0;

} // ClearScaSrcRefTable

//--------------------------------------------------------------------------------------------------------
void RF32Base::DumpScaSrcRefTable( )
{
    StringS fileName = "/tmp/ScaSrcRefTable.txt";
    DumpScaSrcRefTable( fileName );
}

//--------------------------------------------------------------------------------------------------------
void RF32Base::DumpScaSrcRefTable( StringS& fileName )
{
    ofstream ofs;
    ofs.open( fileName.GetText() );

    ofs << "portNum\tfreqNum\tlevelNum\tvalue" << endl;
    for( int p = 0; p < REF_NUM_PORTS; p++ )
    {
        for( int f = 0; f < REF_NUM_FREQS; f++ )
        {
            for( int l = 0; l < REF_NUM_LEVELS; l++ )
            {
                double v = GetScaSrcRefTable( p+1, f+1, -(l-23) );
                // do not print non-values
                if( v <9000.0 )
                {
                    // print the values that have been saved
                    ofs << p+1 << "\t" << f+1 << "\t" << -(l-23) << "\t" << v << endl;
                }
            }
            // ofs << endl;
        }
        // ofs << endl;
    }
    ofs.close();
} // DumpScaSrcRefTable

//--------------------------------------------------------------------------------------------------------
void RF32Base::SetScaSrcRefTable( unsigned int srcPortNum, unsigned int mHzNum, int levelNum, double refval )
{
    unsigned int srcPortIndex = srcPortNum -1;
    unsigned int mHzIndex = mHzNum-1;
    unsigned int lvlIndex = (unsigned int)( -(levelNum-23) ); 

    // protect against array out of bounds
    if( srcPortIndex<0 || srcPortIndex>(REF_NUM_PORTS-1) ) srcPortIndex=0;
    if( mHzIndex<0 || mHzIndex>7999 ) mHzIndex=0;
    if( lvlIndex<0 || lvlIndex>(REF_NUM_FREQS-1) ) lvlIndex=0;

    gScaSrcRefTable[srcPortIndex][mHzIndex][lvlIndex] = refval;

} // SetScaSrcRefTable

//--------------------------------------------------------------------------------------------------------
double RF32Base::GetScaSrcRefTable( unsigned int srcPortNum, unsigned int mHzNum, int levelNum )
{
    double rtnval = 0.0;

    unsigned int srcPortIndex = srcPortNum -1;
    unsigned int mHzIndex = mHzNum-1;
    unsigned int lvlIndex = (unsigned int)( -(levelNum-23) ); 

    // protect against array out of bounds
    if( srcPortIndex<0 || srcPortIndex>(REF_NUM_PORTS-1) ) srcPortIndex=0;
    if( mHzIndex<0 || mHzIndex>7999 ) mHzIndex=0;
    if( lvlIndex<0 || lvlIndex>(REF_NUM_FREQS-1) ) lvlIndex=0;

    rtnval = gScaSrcRefTable[srcPortIndex][mHzIndex][lvlIndex];

    return( rtnval );
} // GetScaSrcRefTable

//--------------------------------------------------------------------------------------------------------
void RF32Base::MeasureSrcRefLevels( RF_SRC_REF_MODE srcRefMode, FloatS& msrLevelBelowMax, double lockLevel, double lockFreq, bool useDigCorrection, int SelectedMsrPort, bool doIFRefRFDiagFreqOnly )
{
    ClearScaSrcRefTable();

    if( TaskTrace ) cout << endl << "Executing -> " << GetInternalName() << "::MeasureSrcRefLevels()" << endl;

    // Determine Source Ports and Frequencies from the CalObject
    RFCalPortFreqList* pCalList;
    if( srcRefMode==RF_SRC_REF_MODE_INC_VRF )
    {
        // Inc RF
        if( TaskTrace ) cout << "GetPortList(RF_SETUP_MEASURE, RF_AUTOCAL_THRU_10DB, RF_FREQUENCY_LIST_PER_PORT_GROUP, &MapFFFRemoveBelow100MHzAbove6GHz);" << endl;
        pCalList = pRF32CalObj->GetPortList(RF_MEASURE, RF_AUTOCAL_THRU_10DB, RF_FREQUENCY_LIST_PER_PORT_GROUP, &MapFFFRemoveBelow100MHzAbove6GHz); 
    }
    else
    {
        if( doIFRefRFDiagFreqOnly==false )
        {
            // Sca RF
            if( TaskTrace ) cout << "GetPortList(RF_SETUP_MEASURE, RF_AUTOCAL_THRU_10DB, RF_FREQUENCY_LIST_PER_PORT_GROUP, &MapFFFRemoveAbove6GHz);" << endl;
            pCalList = pRF32CalObj->GetPortList(RF_MEASURE, RF_AUTOCAL_THRU_10DB, RF_FREQUENCY_LIST_PER_PORT_GROUP, &MapFFFRemoveAbove6GHz);
        }
        else
        {
            // Sca IF and IFFreq
            if( TaskTrace ) cout << "GetPortList(RF_SETUP_MEASURE, RF_AUTOCAL_THRU_10DB, RF_FREQUENCY_LIST, &MapFFFToOnePortPerModule);" << endl;
            pCalList = pRF32CalObj->GetPortList(RF_MEASURE, RF_AUTOCAL_THRU_10DB, RF_FREQUENCY_LIST_PER_PORT_GROUP, &MapFFFToOnePortPerModule); 
        }
    }


    UnsignedS numPinSets = pCalList->size();
    if( TaskTrace ) cout << "numPinSets = " << numPinSets <<  endl;
    if( numPinSets<1 )
        throw TaskIncompleteException( "MeasureSrcRefLevels Port List Has No Ports" );


    // Open the AutoCalLoadBoard for use if it is not open
    if( TaskTrace ) cout << "AutoCalLbStatus=" << AutoCalLbStatus << endl;
    if( AutoCalLbStatus!=RF_AUTOCAL_OK && !using_sim)
        throw TaskIncompleteException( "MeasureSrcRefLevels Auto Cal Loadboard Not Open" );

    // Set RF Hardware to a know default condition
    ResetMuxesAndPorts();

    // Loop through list of Ports
    if( TaskTrace ) cout << "-------------------------------Loop Through the Ports----------------------- " << endl;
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
        PinML srcPorts = (srcRefMode==RF_SRC_REF_MODE_INC_VRF ? calStruct.Ports : calStruct.PairedPort);
        FloatM1D msrFreqsM1D = calStruct.FrequencyList;
        int numFreqs = msrFreqsM1D.GetSize();

        UnsignedS numMsrPorts = msrPorts.GetNumPins();
        UnsignedS numSrcPorts = srcPorts.GetNumPins();

        ////////////////////////////////////////////////////////////////////
        // When doing for IF or IFFreq, limit frequency list to just one freq.
        ////////////////////////////////////////////////////////////////////
        if( doIFRefRFDiagFreqOnly )
        {
            msrFreqsM1D.Resize( 1 );
            numFreqs = msrFreqsM1D.GetSize(); // 1
            msrFreqsM1D.SetValue( 0, FloatM(IFReferenceRFDiagnosticFrequency) );
        }

        ////////////////////////////////////////////////////////////////////
        // Allow for selecting an individual path (skip non-selected paths)
        ////////////////////////////////////////////////////////////////////
        PinM msrPort1 = msrPorts[0];
        PinM msrPort2 = msrPorts[0];
        if(numMsrPorts>1) msrPort2 = msrPorts[1];
        IntS Port1NumI=IntS(GetChanFromPinM(msrPort1));
        IntS Port2NumI=IntS(GetChanFromPinM(msrPort2));
        bool isSelectedPort = ( SelectedMsrPort==GetChanFromPinM(msrPort1) || SelectedMsrPort==GetChanFromPinM(msrPort2) );
        if( TaskTrace )	cout << "isSelectedPort = " << isSelectedPort << endl;
		if( SelectedMsrPort!=0  && !isSelectedPort  )
        {
            cout << "Skipping Measureing Corrected ScaSrcRef for MsrPorts " << msrPorts << endl;
             continue;
        }

        ////////////////////////////////////////////////////////////////////
        // Define Setup
        ////////////////////////////////////////////////////////////////////
        if( TaskTrace ) cout << "---------------- srcPorts=" << srcPorts << "----------------" << "srcPorts=" << srcPorts << endl;

        RF.DefineSetup("ScaSrcRefSetup", srcPorts, RF_SOURCE_CW);
        RF.DefineSetup("ScaSrcRefSetup", msrPorts, RF_MEASURE);
        RF.ResolveSetup("ScaSrcRefSetup");
        if( RFDIAG.GetSetupResolved()==false )      //if valid digitizer
            throw TaskIncompleteException( "MeasureSrcRefLevels Setup is invalid" );

        ////////////////////////////////////////////////////////////////////
        // Determine the Source Ref Levels over Frequency from the Driver
        ////////////////////////////////////////////////////////////////////
        if( TaskTrace ) cout << endl <<  "*******************Determine the Source Ref Levels over Frequency from the Driver" << endl;
        const int numScaMsrPaths = (srcRefMode==RF_SRC_REF_MODE_INC_VRF ? 3 : 8);
        const int numScaMsrLevels = numScaMsrPaths;
        MsrRefLevelsS2D.Resize( numScaMsrLevels,numFreqs,0.0, SV_CONTENT_LOSE);
        MaxMsrRefLevelsS2D.Resize( numScaMsrLevels,numFreqs,0.0, SV_CONTENT_LOSE);
        SrcRefLevelsS2D.Resize( numScaMsrLevels,numFreqs,0.0, SV_CONTENT_LOSE);
        int levelIndex=0;

        double maxSourceLevel = MaxSourceLevel; // 4.0 was 10.0; 
        double nomThruLB = (srcRefMode==RF_SRC_REF_MODE_INC_VRF ? 0.0 : 10.0);
        double refLevel1 = 10.0;
        double refLevel2 = -10.0;
        double refLevel3 = (srcRefMode==RF_SRC_REF_MODE_INC_VRF ? -30.0 : -40.0);

        if( TaskTrace ) cout << "numFreqs = " << numFreqs << endl;
        if( TaskTrace ) cout << "msrFreqsM1D = " << msrFreqsM1D << endl;
        if( TaskTrace ) cout<<"maxSourceLevel=" << maxSourceLevel  << endl;
        if( TaskTrace ) cout<<"nomThruLB=" << nomThruLB  << endl;
        if( TaskTrace ) cout<<"msrLevelBelowMax=" << msrLevelBelowMax  << endl;
        if( TaskTrace ) cout<<"refLevel1=" << refLevel1  << endl;
        if( TaskTrace ) cout<<"numScaMsrPaths=" << numScaMsrPaths  << endl;

        RF_RCV_PATH highGainPath = (srcRefMode==RF_SRC_REF_MODE_INC_VRF ? RF_RCV_PATH_9 : RF_RCV_PATH_1);
        RF_RCV_PATH lowGainPath = (srcRefMode==RF_SRC_REF_MODE_INC_VRF ? RF_RCV_PATH_11 : RF_RCV_PATH_8);
        FloatS freqS;
        for( int freqIndex = 0; freqIndex<numFreqs; freqIndex++ )
        {
            freqS= msrFreqsM1D[SITE_1][freqIndex];
            for( RF_RCV_PATH path = highGainPath ; path <= lowGainPath; path=RF_RCV_PATH(path+1) )
            {
                levelIndex = (int)(lowGainPath) - (int)(path); // 8 - 1..8 = 7..0
                MaxMsrRefLevelsS2D[levelIndex][freqIndex] = RFDIAG.GetMeasureMaxLevel( path, freqS );
                MsrRefLevelsS2D[levelIndex][freqIndex] = MaxMsrRefLevelsS2D[levelIndex][freqIndex] - msrLevelBelowMax;
                SrcRefLevelsS2D[levelIndex][freqIndex] = MsrRefLevelsS2D[levelIndex][freqIndex] + nomThruLB;

                if( SrcRefLevelsS2D[levelIndex][freqIndex] > maxSourceLevel ) SrcRefLevelsS2D[levelIndex][freqIndex] = maxSourceLevel;
                if( ExpandedDatalog ) cout << "SrcRefLevelsS2D[" << levelIndex << "][" << freqIndex << "] =" << SrcRefLevelsS2D[levelIndex][freqIndex] << endl;
            }
        }        

        // Lock the Source
		lockFreq = (srcRefMode==RF_SRC_REF_MODE_INC_VRF ? 1000.0e6 : 10.0e6);    // choose a diagnostic frequency
		SrcRefLockLevelM1D.Resize( numSrcPorts, lockLevel, SV_CONTENT_LOSE );
		SrcRefLockFreqM1D.Resize( numSrcPorts, lockFreq, SV_CONTENT_LOSE );
		RF.SetPathMode( srcPorts, RF_PATH_NORMAL );
		RF.SetSource( srcPorts, SrcRefLockLevelM1D, SrcRefLockFreqM1D );
		RF.SetPathMode( srcPorts, RF_PATH_LOCKED );

		if( RFDumpTrace ) cout << "--------------------------- Lock the Source ----------------------- " << endl;
		if( RFDumpTrace ) 
			for( UnsignedS brickNum = 1; brickNum <= RFDIAG.GetNumBricks(); ++brickNum)
				RFDIAG.Dump( brickNum);

        ////////////////////////////////////////////////////////////////////
        // Make Power Sensor Readings
        ////////////////////////////////////////////////////////////////////
        if( TaskTrace ) cout << endl <<  "*******************Make Power Sensor Readings" << endl;
        FloatM1D srcRefLevel1M1D( numSrcPorts, refLevel1 );
        FloatM1D srcRefLevel2M1D( numSrcPorts, refLevel2 );
        FloatM1D srcRefLevel3M1D( numSrcPorts, refLevel3 );
        ArrayOfFloatM1D scrPwrSensorRdgArrayM1D( numFreqs );
        FloatM1D scrPwrSensorRdgM1D( numSrcPorts );
        FloatM1D simDataM1D( numSrcPorts, refLevel1 );

        RF.ConnectAutoCalLoadBoard( srcPorts,RF_AUTOCAL_POWER_SENSOR );
        TIME.Wait( ALBConnectDelay); 

        FloatM1D freqM1D( numSrcPorts, lockFreq );
        for( unsigned int fIndex=0 ; fIndex < numFreqs ; fIndex++ )
        {
            freqM1D = msrFreqsM1D[SITE_1][fIndex]; 
            RF.SetSource( srcPorts, srcRefLevel1M1D,freqM1D);

            TIME.Wait( SourceDelay ); 

            RF.MeasureAutoCalLoadBoardPower( srcPorts , srcRefLevel1M1D, freqM1D, scrPwrSensorRdgM1D, simDataM1D);   //levelS is adjusted to take into account attenuator and filter in line wit source
            scrPwrSensorRdgArrayM1D[fIndex] = scrPwrSensorRdgM1D;
            if( ExpandedDatalog )  cout <<" scrPwrSensorRdgArrayM1D[" << fIndex << "] = " << scrPwrSensorRdgArrayM1D[fIndex] <<endl;
        }

        ////////////////////////////////////////////////////////////////////
        // Setup for Digitizer Measurements
        ////////////////////////////////////////////////////////////////////
        if( TaskTrace ) cout << endl <<  "*******************Setup for Digitizer Measurements" << endl;
      //  FloatS samplingWaitS;
        if( useDigCorrection )
        {
            if( srcRefMode!=RF_SRC_REF_MODE_INC_VRF )  RF.ConnectAutoCalLoadBoard( srcPorts, msrPorts, RF_AUTOCAL_THRU_10DB); //RF_AUTOCAL_THRU); 
            UnsignedS digNumSamplesU = 4096;
            FloatS digSampleRateS = 4.096e6;
            UnsignedS numDigAvgU = 16;
          //  samplingWaitS = 1.1 * digNumSamplesU * numDigAvgU/digSampleRateS; //wait for sampling to complete
            RF.SetDigitizer( msrPorts, digSampleRateS, digNumSamplesU, 50e6, RF_HIGH_PRECISION, numDigAvgU, RF_AVERAGE_UTP, 1, false); 
            RF.Prepare();

            TIME.Wait( ALBConnectDelay ); 
        }

        ////////////////////////////////////////////////////////////////////
        // Digitizer Correlated Readings
        ////////////////////////////////////////////////////////////////////
        if( TaskTrace ) cout << endl <<  "*******************Digitizer Correlated Readings" << endl;
        FloatM1D maxMsrLevelM1D( numSrcPorts, MaxMsrRefLevelsS2D[0][0] );
        FloatM1D nomLOOffsetM1D( numSrcPorts, 1.101e6 );
        FloatM1D filterFreqM1D( numSrcPorts, 1.0e6 );
        FloatM1D diplexFreqM1D( numSrcPorts, 7.0e6 );        
        FloatM1D simM1D( numSrcPorts, 0.0 );
        for( unsigned int fIndex=0 ; fIndex < numFreqs ; fIndex++ )
        {
            RF_RCV_PATH msrPath1 =  (srcRefMode==RF_SRC_REF_MODE_INC_VRF ? RF_RCV_PATH_11 : RF_RCV_PATH_6);
            RF_RCV_PATH msrPath2 =  (srcRefMode==RF_SRC_REF_MODE_INC_VRF ? RF_RCV_PATH_10 : RF_RCV_PATH_4);
            RF_RCV_PATH msrPath3 =  (srcRefMode==RF_SRC_REF_MODE_INC_VRF ? RF_RCV_PATH_9 : RF_RCV_PATH_2);
            RF_MEASURE_MODE rfmode =  (srcRefMode==RF_SRC_REF_MODE_INC_VRF ? RF_INCIDENT : RF_SCALAR);

            if( TaskTrace ) cout << "---------------------------fIndex" << fIndex << "---------------------- " << endl;

            FloatM1D level1Path1DigCorrectionM1D;
            FloatM1D level2Path2DigCorrectionM1D; 
            FloatM1D level3Path3DigCorrectionM1D;
            FloatM1D digPwrRdgM1D(numSrcPorts);

            freqM1D = msrFreqsM1D[SITE_1][fIndex];
            freqS = msrFreqsM1D[SITE_1][fIndex];
            unsigned int mHzNum = static_cast<unsigned int>(static_cast<int>(freqS/1.0e6));
            if( useDigCorrection )
            {

                //////////////////////////
                // Level1 Path1 Correction
                //////////////////////////
                if( ExpandedDatalog ) cout << endl <<  "*******************Level1 Path1 Correction" << endl;
                RF.SetSource ( srcPorts, srcRefLevel1M1D,freqM1D);

                maxMsrLevelM1D = MaxMsrRefLevelsS2D[0][fIndex];
                RFDIAG.SetMeasureUser( msrPorts, msrPath1, rfmode, maxMsrLevelM1D, freqM1D, nomLOOffsetM1D, RF_FILTER_BAND_PASS, filterFreqM1D, diplexFreqM1D);
                TIME.Wait( (fIndex==0) ? 10*SourceDelay : SourceDelay );

                RF.StartMeasure(msrPorts);
               // TIME.Wait(samplingWaitS);


                RF.ReadPower( msrPorts, digPwrRdgM1D, simM1D);
                if( ExpandedDatalog ) cout<<"srcRefLevel1M1D " << srcRefLevel1M1D  <<", " << msrPath1 << ", digPwrRdgM1D="<< digPwrRdgM1D  <<"\t  freqM1D="<<freqM1D <<"Hz"<<endl;
/*
                // make sure reading is good
                if( digPwrRdgM1D[SITE_1][0]<-50.0)
                {
                    if(!using_sim) TIME.Wait(0.05);
                    RF.StartMeasure(msrPorts);
                    RF.ReadPower( msrPorts, digPwrRdgM1D, simM1D);
                    if( ExpandedDatalog ) cout<<"50mS Delay srcRefLevel1M1D " << srcRefLevel1M1D  <<", " << msrPath1 << ", digPwrRdgM1D="<< digPwrRdgM1D  <<"\t  freqM1D="<<freqM1D <<"Hz"<<endl;
                }
*/
                level1Path1DigCorrectionM1D = scrPwrSensorRdgArrayM1D[fIndex] - digPwrRdgM1D;
                if( ExpandedDatalog ) cout<<"digPwrRdgM1D= " << digPwrRdgM1D << endl;
                if( ExpandedDatalog ) cout<<"scrPwrSensorRdgArrayM1D[" << fIndex << "]= " << scrPwrSensorRdgArrayM1D[fIndex] << endl;
                if( ExpandedDatalog ) cout<<"L1P1CorrectionM1D = scrPwrSensorRdgArrayM1D-digPwrRdgM1D = " << level1Path1DigCorrectionM1D << endl;



                //////////////////////////
                // Level2 Path1 Correction   
                //////////////////////////
                if( ExpandedDatalog ) cout << endl <<  "*******************Level2 Path1 Correction" << endl;
                RF.SetSource( srcPorts, srcRefLevel2M1D,freqM1D);

                RFDIAG.SetMeasureUser( msrPorts, msrPath1, rfmode, maxMsrLevelM1D, freqM1D, nomLOOffsetM1D, RF_FILTER_BAND_PASS, filterFreqM1D, diplexFreqM1D);
                TIME.Wait( SourceDelay);

                RF.StartMeasure(msrPorts);
                //TIME.Wait( samplingWaitS);

                RF.ReadPower( msrPorts, digPwrRdgM1D, simM1D);
                if( ExpandedDatalog ) cout<<"srcRefLevel2M1D " << srcRefLevel2M1D  <<", " << msrPath1 << ", digPwrRdgM1D=" << digPwrRdgM1D  <<"\t  freqM1D="<<freqM1D <<"Hz"<<endl;

                FloatM1D level2Path1DigCorrectionM1D = digPwrRdgM1D + level1Path1DigCorrectionM1D;
                if( ExpandedDatalog ) cout<<"digPwrRdgM1D= " << digPwrRdgM1D << endl;
                if( ExpandedDatalog ) cout<<"level1Path1DigCorrectionM1D= " << level1Path1DigCorrectionM1D << endl;
                if( ExpandedDatalog ) cout<<"L2P1CorrectionM1D = digPwrRdgM1D+level1Path1DigCorrectionM1D = " << level2Path1DigCorrectionM1D << endl;

                //////////////////////////
                // Level2 Path2 Correction
                //////////////////////////
                if( ExpandedDatalog ) cout << endl <<  "*******************Level2 Path2 Correction" << endl;
                RFDIAG.SetMeasureUser(msrPorts, msrPath2, rfmode, maxMsrLevelM1D, freqM1D, nomLOOffsetM1D, RF_FILTER_BAND_PASS, filterFreqM1D, diplexFreqM1D);
                TIME.Wait( SourceDelay);

                RF.StartMeasure( msrPorts);
               // TIME.Wait( samplingWaitS );


                int nAvgs = 16;
                FloatM1D sumDigPwrRdgM1D(numSrcPorts,0.0);
                for( int nrdg=0; nrdg<nAvgs; nrdg++ )
                {
                    RF.ReadPower( msrPorts, digPwrRdgM1D, simM1D);
                    sumDigPwrRdgM1D += digPwrRdgM1D;
                }
                digPwrRdgM1D = sumDigPwrRdgM1D / (double)nAvgs;
                if( ExpandedDatalog ) cout<<"srcRefLevel2M1D " << srcRefLevel2M1D  << ", " << msrPath2 << ", digPwrRdgM1D="<< digPwrRdgM1D  <<"\t  freqM1D="<<freqM1D <<"Hz"<< " nAvgs=" << nAvgs <<endl;

                level2Path2DigCorrectionM1D = level2Path1DigCorrectionM1D - digPwrRdgM1D;
                if( ExpandedDatalog ) cout<<"digPwrRdgM1D= " << digPwrRdgM1D << endl;
                if( ExpandedDatalog ) cout<<"level2Path1DigCorrectionM1D= " << level2Path1DigCorrectionM1D << endl;
                if( ExpandedDatalog ) cout<<"L2P2CorrectionM1D = level2Path1DigCorrectionM1D-digPwrRdgM1D = " << level2Path2DigCorrectionM1D << endl;



                //////////////////////////
                // Level3 Path2 Correction   
                //////////////////////////
                if( ExpandedDatalog ) cout << endl <<  "*******************Level3 Path2 Correction" << endl;
                RF.SetSource( srcPorts, srcRefLevel3M1D,freqM1D);

                RFDIAG.SetMeasureUser( msrPorts, msrPath2, rfmode, maxMsrLevelM1D, freqM1D, nomLOOffsetM1D, RF_FILTER_BAND_PASS, filterFreqM1D, diplexFreqM1D);
                TIME.Wait( SourceDelay);

                RF.StartMeasure(msrPorts);
              //  TIME.Wait( samplingWaitS);

                RF.ReadPower( msrPorts, digPwrRdgM1D, simM1D);
                if( ExpandedDatalog ) cout<<"srcRefLevel3M1D " << srcRefLevel3M1D  <<", " << msrPath2 << ", digPwrRdgM1D="<< digPwrRdgM1D  <<"\t  freqM1D="<<freqM1D <<"Hz"<<endl;

                FloatM1D level3Path2DigCorrectionM1D = digPwrRdgM1D + level2Path2DigCorrectionM1D;
                if( ExpandedDatalog ) cout<<"digPwrRdgM1D= " << digPwrRdgM1D << endl;
                if( ExpandedDatalog ) cout<<"level2Path2DigCorrectionM1D= " << level2Path2DigCorrectionM1D << endl;
                if( ExpandedDatalog ) cout<<"L3P2CorrectionM1D = digPwrRdgM1D+level2Path2DigCorrectionM1D = " << level3Path2DigCorrectionM1D << endl;

                //////////////////////////
                // Level3 Path3 Correction
                //////////////////////////
                if( ExpandedDatalog ) cout << endl <<  "*******************Level3 Path3 Correction" << endl;
                RFDIAG.SetMeasureUser(msrPorts, msrPath3, rfmode, maxMsrLevelM1D, freqM1D, nomLOOffsetM1D, RF_FILTER_BAND_PASS, filterFreqM1D, diplexFreqM1D);
                TIME.Wait( SourceDelay);

                RF.StartMeasure( msrPorts);
               // TIME.Wait( samplingWaitS );

                nAvgs = 16;
                sumDigPwrRdgM1D = 0.0;
                for( int nrdg=0; nrdg<nAvgs; nrdg++ )
                {
                    RF.ReadPower( msrPorts, digPwrRdgM1D, simM1D); 
                    sumDigPwrRdgM1D += digPwrRdgM1D;
                }
                digPwrRdgM1D = sumDigPwrRdgM1D / (double)nAvgs;
                if( ExpandedDatalog ) cout<<"srcRefLevel3M1D " << srcRefLevel3M1D  <<", " << msrPath3 << ", digPwrRdgM1D="<< digPwrRdgM1D  <<"\t  freqM1D="<<freqM1D <<"Hz"<< " nAvgs=" << nAvgs <<endl;

                level3Path3DigCorrectionM1D = level3Path2DigCorrectionM1D - digPwrRdgM1D;
                if( ExpandedDatalog ) cout<<"digPwrRdgM1D= " << digPwrRdgM1D << endl;
                if( ExpandedDatalog ) cout<<"level3Path2DigCorrectionM1D= " << level3Path2DigCorrectionM1D << endl;
                if( ExpandedDatalog ) cout<<"L3P3CorrectionM1D = level3Path2DigCorrectionM1D-digPwrRdgM1D = " << level3Path3DigCorrectionM1D << endl;

            } // if( useDigCorrection )

            //////////////////////////
            // All Level Corrections
            //////////////////////////
            if( TaskTrace ) cout << endl <<  "*******************All Level Corrections" << endl;

            FloatS1D vals(numMsrPorts);
            FloatM1D digCorrectionM1D;
            RF_RCV_PATH msrPath;

           // int numCorrectionLevels = numScaMsrLevels;
           // if( doIFRefRFDiagFreqOnly )
           //     numCorrectionLevels = 1;
            for( unsigned int lvlIndex = 0 ; lvlIndex < numScaMsrLevels; lvlIndex++ )
            {
                if( TaskTrace ) cout << "---------------------------lvlIndex" << lvlIndex << "---------------------- " << endl;

                double srcLvl = SrcRefLevelsS2D [lvlIndex][fIndex];
                if( TaskTrace ) cout<<" srcLvl = SrcRefLevelsS2D [" << lvlIndex << "][" << fIndex << "]= " << srcLvl << endl;
                FloatM1D srcLevelM1D( numSrcPorts, srcLvl );
                if( TaskTrace ) cout<<"srcLevelM1D= " << srcLevelM1D << endl;

                // Debug Option to allow all levels with the Power Sensor
                if( useDigCorrection )
                {

                    if( srcLevelM1D[SITE_1][0] > refLevel2 ) // srcRefLevel2M1D[SITE_1][0] )
                    {
                        msrPath = msrPath1;
                        digCorrectionM1D = level1Path1DigCorrectionM1D;
                    }
                    else if( srcLevelM1D[SITE_1][0] > refLevel3 ) // srcRefLevel3M1D[SITE_1][0] )
                    {
                        msrPath = msrPath2;
                        digCorrectionM1D = level2Path2DigCorrectionM1D;
                    }
                    else
                    {
                        msrPath = msrPath3;
                        digCorrectionM1D = level3Path3DigCorrectionM1D;
                    }

                    if( TaskTrace ) cout<<"msrPath= " << msrPath << endl;
                    if( TaskTrace ) cout<<"digCorrectionM1D= " << digCorrectionM1D << endl;
                } // if( useDigCorrection )

                if( TaskTrace ) cout<<"RF.SetSource( " << srcPorts << ", " << srcLevelM1D << ", " << freqM1D << ");" << endl;
                RF.SetSource( srcPorts, srcLevelM1D, freqM1D);
                //TIME.Wait( SourceDelay );

                // Debug Option to all levels with the Power Sensor
                FloatM1D correctedLevelM1D;
                if( useDigCorrection )
                {
                    if( TaskTrace ) cout << "RFDIAG.SetMeasureUser( " << msrPorts << ", " << msrPath << (rfmode==RF_SCALAR ? ", RF_SCALAR," : ", RF_INCIDENT,") << maxMsrLevelM1D << ", " << freqM1D << ", " << nomLOOffsetM1D << ", RF_FILTER_BAND_PASS, filterFreqM1D, diplexFreqM1D);" << endl;
                    RFDIAG.SetMeasureUser(msrPorts, msrPath, rfmode, maxMsrLevelM1D, freqM1D, nomLOOffsetM1D, RF_FILTER_BAND_PASS, filterFreqM1D, diplexFreqM1D);
                    TIME.Wait( SourceDelay);


                    if( TaskTrace ) cout << "RF.StartMeasure( " << msrPorts << " );" << endl;
                    RF.StartMeasure( msrPorts );
                   // TIME.Wait( samplingWaitS );

                    // set averaging
                    int nAvgs = ( (srcRefMode==RF_SRC_REF_MODE_SCA_VRF) && (lvlIndex>=numScaMsrLevels-1)  ? 16 : 1 ) ;
                    FloatM1D sumDigPointReadingsM1D(numMsrPorts,0.0);
                    for( int nrdg=0; nrdg<nAvgs; nrdg++ )
                    {
                        RF.ReadPower( msrPorts, digPwrRdgM1D, simM1D );
                        sumDigPointReadingsM1D += digPwrRdgM1D;
                    }
                    digPwrRdgM1D = sumDigPointReadingsM1D / (double)nAvgs;
                    if( TaskTrace ) cout << "srcLevelM1D= " << srcLevelM1D  <<"\tRefPath=" <<  msrPath << "\tdigPwrRdgM1D="<< digPwrRdgM1D  <<"\t  freqM1D="<<freqM1D <<"Hz"<< " nAvgs=" << nAvgs << endl;

                    correctedLevelM1D = digPwrRdgM1D + digCorrectionM1D;
                }
                else
                {
                    TIME.Wait( SourceDelay);
                    if( TaskTrace ) cout << "MeasureAutoCalLoadBoardPower(..) " << endl;
                    RF.MeasureAutoCalLoadBoardPower( srcPorts , srcLevelM1D, freqM1D, scrPwrSensorRdgM1D, simDataM1D);   //levelS is adjusted to take into account attenuator and fileter in line wit source
                    if( TaskTrace ) cout << "srcLevelM1D= " << srcLevelM1D << "\tscrPwrSensorRdgM1D="<< scrPwrSensorRdgM1D  <<"\t  freqM1D="<<freqM1D <<"Hz"<<endl;
                    correctedLevelM1D = scrPwrSensorRdgM1D;
                }

                ////////////////////////////////////////
                // DLog and Save Corrected Source Values
                ////////////////////////////////////////

                StringS dlogComment = "";
                for( unsigned int pinIndex=0; pinIndex < numMsrPorts; pinIndex++ )
                {
                    // Datalog each port
                    PinM dlogPort = srcPorts[pinIndex];
                    int dlogPortNum = GetChanFromPinM( dlogPort ); if( dlogPortNum<1 || dlogPortNum>32 ) dlogPortNum = 0;
                    unsigned int mHzNum = static_cast<unsigned int>(static_cast<int>(freqS/1.0e6 )); if( mHzNum>7999 ) mHzNum=7999;
                    unsigned int dlogTestID = GetDlogTestID( 0, 0, 1, lvlIndex, 0, 0, 0, 0, mHzNum );
                    double dlogValue = correctedLevelM1D[SITE_1][ pinIndex ];
					FloatS dlogValueS = dlogValue;
                    FloatS programmedLevelS = srcLevelM1D[SITE_1][pinIndex];
                    FloatS digCorrectionS = 0.0;
                    FloatS digPwrRdgS = 0.0;
                    FloatS scrPwrSensorRdgS = 0.0;
                    if( useDigCorrection )
                    {
                        digCorrectionS   = digCorrectionM1D[SITE_1][pinIndex]; 
                        digPwrRdgS       = digPwrRdgM1D[SITE_1][pinIndex]; 
                    }
                    else
                    {
                        scrPwrSensorRdgS = scrPwrSensorRdgM1D[SITE_1][pinIndex]; 
                    }
                    FloatS correctedLevelS  = correctedLevelM1D[SITE_1][pinIndex]; 
                    FloatM programmedFreqM  = freqM1D[pinIndex]; 
                    FloatS programmedFreqS  = programmedFreqM[SITE_1]; 

                    FloatS dlogTargetS = programmedLevelS;
                    FloatS dlogLoLimS = programmedLevelS - 6.0;
                    FloatS dlogHiLimS = programmedLevelS + 6.0;

                    StringS prefixString[3] = {
                        "CalRFSca SrcReferenceMeasurement ",
                        "VrfRFSca SrcReferenceMeasurement ",
                        "VrfRFInc SrcReferenceMeasurement "
                    };
                    dlogComment = prefixString[(int)srcRefMode] + programmedLevelS.GetText() + StringS("dBm at") + (programmedFreqS/1.0e6).GetText() + StringS("MHz");

                    TaskPass &= pDatalogger->DLog( dlogTestID, 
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
                    if( ExpandedDatalog==true )
                    {
                        IntS msrPathI = (int)(msrPath);
                        StringS dlogMessage =       StringS("                                      Programmed Level = ") + programmedLevelS.GetText() + StringS(" dBm\n");
                        if( useDigCorrection )
                            dlogMessage     +=  
                                                StringS("                                      Dig Path         = ") + msrPathI.GetText() + StringS("\n")
                                            +   StringS("                                      Dig Correction   = ") + digCorrectionS.GetText() + StringS(" dB\n")
                                            +   StringS("                                      Dig Reading      = ") + digPwrRdgS.GetText() + StringS(" dBm\n");
                        else
                            dlogMessage     +=  StringS("                                      Mtr Reading      = ") + scrPwrSensorRdgS.GetText() + StringS(" dBm\n");

                        dlogMessage     +=          StringS("                                      Corrected Level  = ") + correctedLevelS.GetText() + StringS(" dBm\n");                    
                        pDatalogger->DLogTestMessage( 0, dlogMessage );
                    }
                    // Save each port
                    if( TaskTrace ) cout << "SetScaSrcRefTable( " << (unsigned int)dlogPortNum << ", " << mHzNum << ", " << (int)srcLvl << ", " << (double)dlogValue << ");" << endl;
                    SetScaSrcRefTable( (unsigned int)dlogPortNum, mHzNum, (int)srcLvl, (double)dlogValue );

                } // for pinIndex

                if( tr_sp->reset_flag != EVs_RUN_MODE ) throw std::exception();


            } // for lvlIndex
            pDatalogger->DLogTestMessage( 0, "" ); // add blank line to dataviewer after each series of freqM1D

        }// for( fIndex

        // Unlock the Source Path
		RF.SetPathMode( srcPorts, RF_PATH_NORMAL );
        RF.SetSource( srcPorts, SrcRefLockLevelM1D, SrcRefLockFreqM1D );
        ResetMuxesAndPorts();

        if( TaskTrace ) cout << "Next Ports " << endl;

    } // for( RFCalPortFreqList

    // Dump the RefTable for debug analysis
    StringS fileName = "/tmp/";
    switch( srcRefMode )
    {
        case RF_SRC_REF_MODE_SCA_CAL:
            fileName += "SrcRefTable_ScaCalRF.txt";
            break;
        case RF_SRC_REF_MODE_SCA_VRF:
            if( doIFRefRFDiagFreqOnly==false )
                fileName += "SrcRefTable_ScaVrfRF.txt";
            else
                fileName += "SrcRefTable_ScaVrfIF.txt";
            break;
        case RF_SRC_REF_MODE_INC_VRF:
            fileName += "SrcRefTable_IncVrfRF.txt";
            break;
        default:
            fileName += "ScrRefTable_DefaultScaSrc_.txt";
            break;
    }
    DumpScaSrcRefTable( fileName );
} // MeasureSrcRefLevels

//--------------------------------------------------------------------------------------------------------
void RF32Base::TaskGroupSetup(RF32_DIAG_TYPE diagType)                // Hardware setup for Group
{
    RFDIAG.SetRFSystem(RF_SYSTEM_DRAGON);

    FloatS2D freqLevelArrayS2D(RF_SCALAR_SOURCE_VERIFY_FREQUENCY_RANGE_LAST, RF_SCALAR_SOURCE_VERIFY_LEVEL_RANGE_LAST, 0.0);

    // Task Group Hardware setup should be done here.
    if( DCVTrace ) cout << "Executing -> " << "RF32Base::TaskGroupSetup(" << diagType << ")" << endl;
    
    if( getenv("RF32_DCV_VEC_UNIQUE_TESTID_PER_PORT") != NULL )
    {
        UniqueTestIDPerPort = true;  // enables ability to datalog a unique test ID per port when environment variable UNIQUE_TESTID_PER_PORT is defined(csh use setenv, ksh use set of typeset. Undefine in csh using unsetenv or in ksh unset.)
        cout << "UNIQUE_TESTID_PER_PORT is set, UniqueTestIDPerPort = " << UniqueTestIDPerPort  << endl;
    }
    else
    {
        UniqueTestIDPerPort = false;  // enables ability to datalog a unique test ID per port when environment variable UNIQUE_TESTID_PER_PORT is defined(csh use setenv, ksh use set of typeset. Undefine in csh using unsetenv or in ksh unset.)
        if( DCVTrace ) cout << "UNIQUE_TESTID_PER_PORT is not set, UniqueTestIDPerPort = " << UniqueTestIDPerPort  << endl;
    }

    // set RF32Base::UseOpToolOpVars to communicate to other tasks that they use OpTool operator variables. 
    if( DCVTrace ) cout << "IsSequencerSMCPlus() = " << IsSequencerSMCPlus() << endl;
    UseOpToolOpVars = !IsSequencerSMCPlus(); //false;
    if( DCVTrace ) cout << "UseOpToolOpVars set to  " << UseOpToolOpVars << endl;
    
	// set RF32Base::IgnoreHSBCalibrationState to communicate to other tasks how they should react to uncalibrated HSB(s). 
	IgnoreHSBCalibrationState = false;
	if( !GetCharParameter ("IgnoreHSBCalibrationState", IgnoreHSBCalibrationState) )
		cout << "IgnoreHSBCalibrationState CharParam Not Found: Default to  " << IgnoreHSBCalibrationState << endl;
	if( UseOpToolOpVars ) { OpVarName = "IgnoreHSBCalibrationState"; IgnoreHSBCalibrationState = GetBoolOpVar( OpVarName ); } // TODO: remove when characterization parameters are editable in the TestTool.
	if( IgnoreHSBCalibrationState ) cout << "IgnoreHSBCalibrationState = " << IgnoreHSBCalibrationState << endl;

	// set RF32Base::TraceTrace to communicate to other tasks that they should display verbose task tracing. 
	TaskTrace = false;
	if( !GetCharParameter ("TaskTrace", TaskTrace) )
		cout << "TaskTrace CharParam Not Found: Default to  " << TaskTrace << endl;
	if( UseOpToolOpVars ) { OpVarName = "RF32_TASK_TRACE"; TaskTrace = GetBoolOpVar( OpVarName ); } // TODO: remove when characterization parameters are editable in the TestTool.
	if( TaskTrace ) cout << "TaskTrace = " << TaskTrace << endl;

    // set RF32Base::RFDumpTrace to communicate to other tasks that they should display verbose RF Dump information tracing. 
    RFDumpTrace = false;
    if( !GetCharParameter ("RFDumpTrace", RFDumpTrace) )
        cout << "RFDumpTrace CharParam Not Found: Default to  " << RFDumpTrace << endl;
    if( UseOpToolOpVars ) { OpVarName = "RF32_RFDUMP_TRACE"; RFDumpTrace = GetBoolOpVar( OpVarName ); } // TODO: remove when characterization parameters are editable in the TestTool.
    if( RFDumpTrace ) cout << "RFDumpTrace = " << RFDumpTrace << endl;
    
    // set RF32Base::TimeTrace to communicate to other tasks that they should display verbose Time information tracing. 
    TimeTrace = false;
    if( !GetCharParameter ("TimeTrace", TimeTrace) )
        cout << "TimeTrace CharParam Not Found: Default to  " << TimeTrace << endl;
    if( UseOpToolOpVars ) { OpVarName = "RF32_TIME_TRACE"; TimeTrace = GetBoolOpVar( OpVarName ); } // TODO: remove when characterization parameters are editable in the TestTool.
    if( TimeTrace ) cout << "TimeTrace = " << TimeTrace << endl;

        // Char Parameter to enable Hummingbird Hardware step 3 ( using HighSpeed converter)
    RF32Base::EnableDIGHBStep3 = false;
    if( !GetCharParameter ("EnableDIGHBStep3", EnableDIGHBStep3) )
                cout << "EnableDIGHBStep3 CharParam Not Found: Default to  " << EnableDIGHBStep3 << endl;
    if( UseOpToolOpVars ) { OpVarName = "RF32_ENABLE_HB_STEP3"; EnableDIGHBStep3 = GetBoolOpVar( OpVarName ); } // TODO: remove when characterization parameters are editable in the TestTool.
    if( EnableDIGHBStep3!=false ) cout << "EnableDIGHBStep3 = " << EnableDIGHBStep3 <<  endl;

    gRF32LimitFocusedFrequenciesTo6GHz = true;  // may be overrided to allow >6GHz in fff map functions that allow it, by each Scalar Source Cal Task.
                                                //  
    // set RF32Base::ScaSrc_LimitFocusedFrequenciesTo6GHz to communicate to ALL Scalar Source Tasks that they should or shouldn't use frequencies >6GHz.
	// Set all delays to 0 for simulation
	if( using_sim )
	{
		RF32Base::InitializeDelay= 0.0;    // After RF.Initialize()
		RF32Base::ALBNoiseOnOffDelay= 0.0; // After making ALB Noise ON/OFF connections
		RF32Base::ALBConnectDelay = 0.0;   // After making ALB port connections
		RF32Base::AdjPortDelay = 0.0;      // After making Adjacent Port change
		RF32Base::SourceDelay = 0.0;       // Measure After SetSource  
		RF32Base::ReflectDelay = 0.0;      // Measure After switching vector port reflection path 
		RF32Base::DigitizerDelay = 0.0;    // Measure After Digitizer change
		RF32Base::FilterDelay = 0.0;       // Measure After IF Filter Path change

		RF32Base::NoiseDelay = 0.0;        // Measure After IF Filter Path change

		RF32Base::DetectorDelay = 0.0;     // Measure After Detector change
		RF32Base::FrequencyDelay = 0.0;    // Measure After Source frequency change
		RF32Base::DSADelay = 0.0;          // Measure After RF or IF DSA code change
		RF32Base::DigiPotDelay = 0.0;      //0.001  Changed by mcollins 20120503 due to failures on mx4  // Measure After RF PA DigiPot code change
		RF32Base::ExtSourceDelay = 0.0;    //0.030;    // Measure After External source level change
		RF32Base::ExtFrequencyDelay = 0.0; // Measure After External source frequency change
		RF32Base::ExtMeterDelay = 0.0;     // Measure After RF source level change to PowerMeter
		RF32Base::AwgDelay = 0.0;          // After Awg change

		RF32Base::NoiseMeasureTime = 0.0;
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
    if( TaskTrace ) cout << "Initializing the RF Subsystem RF_INITIALIZE_FULL" <<  endl;
    RF.Initialize();
    if (!using_sim) TIME.Wait( InitializeDelay );

		// make sure we reset the timeout back to 1s
		float tOut = 1000e-3;
		DSP.SetTimeout(tOut);

		// debug
    if(0) 
    {
        cout << "@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@ In TaskGroupSetup() after RF.Initialize() @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@" << endl;
        for (UnsignedS brick = 1; brick <= RFDIAG.GetNumBricks(); ++brick  )
            RFDIAG.Dump(brick);                
        cout << "@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@" << endl << endl;
    }

    //--------------------------------------------------------------------------------------------------------------------------------------------------
    // Test system identification strings
    //--------------------------------------------------------------------------------------------------------------------------------------------------
    TesterNameString = getenv("LTX_TESTER");
    for(UnsignedS brickNum = 1; brickNum <= RFDIAG.GetNumBricks(); ++brickNum)
    {

        IntS testerBusSlot = RFDIAG.GetBrickSlot( (RF_BRICK)((unsigned int)brickNum) );
		if ( testerBusSlot < 0 )
		{
			continue;					//	if the slot is not there, then don't try for it
		}
        if(brickNum == 1)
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

    if( TaskTrace ) cout << "SystemIdentificationWithTaskGroupStartTimeString = " << SystemIdentificationWithTaskGroupStartTimeString <<  endl;

    // Determine if using the Hummingbird Digitizer
    IsDIGHB = RFDIAG.IsHummingbird();
    if( TaskTrace ) cout << "\tIsDIGHB=" << IsDIGHB << endl;

    // Determine when to use the HBird HighSpeed converter
    if( IsDIGHB )
    {
         // For DIGHB use the HighSpeed converter when it is enabled to be used
         if( EnableDIGHBStep3 )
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
    if(  ExpandedDatalog )
    {
        cout << "\tIsDIGHB=" << IsDIGHB << endl;
        cout << "\tEnableDIGHBStep3=" << EnableDIGHBStep3 << endl;
        cout << "\tEnableHBHS=" << EnableHBHS << endl;
    }


    //dlog the RF32 inventory
    if(!using_sim)
        X_Series_Inventory();

    // Get Global Options ( sets FactoryMode, ResumeCal, ForceFullCal and ExpandedDatalog properties)
    if( TaskTrace ) cout<<"Get Global Options"<<endl;
    GetGlobalOptions();

//Turn on RF32 LoadBoard Power
    if( TaskTrace )  cout<<"Turning Dut Power On"<<endl;
    PinM DutPowerPin;
    DutPowerPin = "Slot0_P48V_1"; // required for GAB, it was "SDUP48V1";
    if (DutPowerPin.Valid())  SYS.EnableDUTPower(DutPowerPin);
    DutPowerPin = "Slot0_P15V_1"; // required for GAB, was "SDUP15V1";
    if (DutPowerPin.Valid())  SYS.EnableDUTPower(DutPowerPin); 
    DutPowerPin = "Slot0_P5V_1"; // required for GAB, was "SDUP5V1";
    if (DutPowerPin.Valid())
    {
         SYS.EnableDUTPower(DutPowerPin);
         cout << "Waiting for RF32 LoadBoard Power up(20 seconds)....."<< endl;
         if(!using_sim) TIME.Wait(20.0);
    }

/*
    cout << "Is TestHeadPowered "<< SYS.TestHeadPowered() << endl;
    cout << "Checking TestHeasd power status 48V "<< SYS.ReadDUTPowerStatus("SDUP48V1") << endl;
    cout << "Checking TestHeasd power status 15V "<< SYS.ReadDUTPowerStatus("SDUP15V1") << endl;
    cout << "Checking TestHeasd power status  5V "<< SYS.ReadDUTPowerStatus("SDUP5V1") << endl;
*/

    // Open the AutoCalLoadBoard and interact with the Operator to install
     if( TaskTrace )   cout<<"opening Autocal LB"<<endl;
     RF32Base::AutoCalLbStatus = RF.OpenAutoCalLoadBoard();
     if( TaskTrace )  cout<<"Autocal LB Status" << RF32Base::AutoCalLbStatus <<endl;


     if (RF32Base::AutoCalLbStatus==RF_AUTOCAL_OK && !using_sim)
     {
         if( TaskTrace ) cout << "SetAutoCalLoadBoardExternalSourceOff" <<  endl;
         RF.SetAutoCalLoadBoardExternalSourceOn ();  
         RF.SetAutoCalLoadBoardExternalSource (parkVaunixLevel,parkVaunixFreq);
         RF.SetAutoCalLoadBoardExternalSourceOff (); 
         RF.ZeroAutoCalLoadBoardPowerMeters();
     }
     if(!using_sim) TIME.Wait(2e-3);

    if(!using_sim)
    {
        ////////////////////////////////////////////////////////
        // Check the Autocal part number, variation, and if dual brick.
        // Abort if all are true. RF32 does not support the LB w/ dual brick config
        BoardInfoStruct eeprom = SYS.ReadDUTBoardInfo(DUT_BOARD_MAIN);
        std::stringstream ss;
        ss << std::setfill('0') << std::setw(3) << eeprom.Prefix << "-" << std::setw(4) << eeprom.PartNumber ;
        std::string pn = ss.str();    //gives part number without variation
        //store Autocal PN and SN to be added to extra records and saved with calfile   
        ss << "-" << std::setw(2) << eeprom.Variation;
        std::string partNum(ss.str());        
        std::string serialNum(eeprom.SerialNumber);  
        RF32Base::AutocalPN = StringS(partNum.c_str());
        RF32Base::AutocalSN = StringS(serialNum.c_str());

        int variation = eeprom.Variation;

        if (pn != "979-1311" && pn != "979-1365")
        {
            cout << endl;
            cout << "--------------------------------------------------------------------------" << endl;
            cout << "ERROR: AutoCal Loadboard found is not the required version for Dragon RF!" << endl << endl << endl;
            cout << "Expected: 979-1311-xx (XSeries) or 979-1365-xx (DMDx)" << endl;
            cout << "   Found: " << pn << "-" << std::setw(2) << eeprom.Variation << endl << endl << endl;
            cout << "Dragon RF DCV cannot be run with this loadboard. Skipping all tasks." << endl;
            cout << "--------------------------------------------------------------------------" << endl << endl << endl;
            TaskSetupPassed = false;
            TaskPass = false;

            throw TaskIncompleteException("Autocal being used is not the required version for Dragon RF");

        }
        else if (RFDIAG.GetNumBricks() == 2 && (variation == 20 || variation == 21))
        {
            cout << endl;
            cout << "--------------------------------------------------------------------------" << endl;
            cout << "ERROR: AutoCal Loadboard and dual RF brick config is not supported!" << endl << endl << endl;
            cout << "Expected: 979-1311-xx (XSeries) or 979-1365-xx (DMDx)" << endl;
            cout << "          With part number: -00, -01, or -10" << endl;
            cout << "   Found: " << pn << "-" << std::setw(2) << eeprom.Variation << endl << endl << endl;
            cout << "Dragon RF DCV cannot be run with this loadboard. Skipping all tasks." << endl;
            cout << "--------------------------------------------------------------------------" << endl << endl << endl;
            TaskSetupPassed = false;
            TaskPass = false;

            throw TaskIncompleteException("Autocal being used is not the required version for Dragon RF");
        }
    }

     // Disable using the driver delays. DCV programs are to specify the delays.
     // This makes the DCV programs independent of driver delay optimization that will be taking place.
     // Any DCV task that enables driver delays must call TIME.DisableSystemDelays(); in the Task's cleanup method.
     TIME.DisableSystemDelays();

    ClearScaSrcRefTable();

    // Do the Diag Specific operations
    switch( diagType)
    {
	case RF32_DIAG_TYPE_CAL:
			RF32DiagName = "RF32Cal";   // TODO: create an SPR to request ability to Get from Group Name
            RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL);
			CalPass = true; // initialize static variable &= with TaskPassed in DCVBase
		
			// set the RF32Base::DoGroupSerialMeasure to communicate to the other tasks that they all should perform serial or parallel measurements
			RF32Base::DoSerialMeasure = false;
            if( !GetCharParameter ("DoSerialMeasure", DoSerialMeasure))
				cout<<"Internal Error: Characaterization Parameter DoSerialMeasure not found, defaulting to " << DoSerialMeasure << endl;
			if( UseOpToolOpVars ) { OpVarName = "RF32_DO_SERIAL_MEASURE"; DoSerialMeasure = GetBoolOpVar( OpVarName ); } // TODO: remove when characterization parameters are editable in the TestTool.
            if( UseServiceFFF || UseDefaultFFF) DoSerialMeasure=true; // this will make it easier for manufactring and service when trouble shooting
			if( DoSerialMeasure!=false ) cout << "DoSerialMeasure = " << DoSerialMeasure <<  endl;

            RF32Base::AlwaysSaveCalFile = false;
            if( !GetCharParameter ("AlwaysSaveCalFile", AlwaysSaveCalFile))
                cout<<"Internal Error: Characaterization Parameter AlwaysSaveCalFile not found, defaulting to " << AlwaysSaveCalFile << endl;
            if( UseOpToolOpVars ) { OpVarName = "RF32_ALWAYS_SAVE_CALFILE"; AlwaysSaveCalFile = GetBoolOpVar( OpVarName ); } // TODO: remove when characterization parameters are editable in the TestTool.
            if( AlwaysSaveCalFile!=false ) cout << "AlwaysSaveCalFile = " << AlwaysSaveCalFile <<  endl;

            // set RF32Base::ScaSrc_LimitFocusedFrequenciesTo6GHz to communicate to ALL Scalar Source Tasks that they should or shouldn't use frequencies >6GHz. 
            ScaSrc_LimitFocusedFrequenciesTo6GHz = true;
            if( !GetCharParameter ("ScaSrc_LimitFocusedFrequenciesTo6GHz", ScaSrc_LimitFocusedFrequenciesTo6GHz) )
                cout << "ScaSrc_LimitFocusedFrequenciesTo6GHz CharParam Not Found: Default to  " << ScaSrc_LimitFocusedFrequenciesTo6GHz << endl;
            if( UseOpToolOpVars ) { OpVarName = "ScaSrc_LimitFocusedFrequenciesTo6GHz"; ScaSrc_LimitFocusedFrequenciesTo6GHz = GetBoolOpVar( OpVarName ); } // TODO: remove when characterization parameters are editable in the TestTool.
            if( TaskTrace ) cout << "ScaSrc_LimitFocusedFrequenciesTo6GHz = " << ScaSrc_LimitFocusedFrequenciesTo6GHz << endl;
            
			//---------------------------------------------
			// Override Down Conveter properties for debug
			//---------------------------------------------
            RF32Base::Override_DownConvertCaptureSize = 0;
            if( !GetCharParameter ("Override_DownConvertCaptureSize", Override_DownConvertCaptureSize))
                cout<<"Internal Error: Characaterization Parameter Override_DownConvertCaptureSize not found, defaulting to " << Override_DownConvertCaptureSize << endl;
            if( UseOpToolOpVars ) { OpVarName = "RF32_OVERRIDE_DDC_CAPTURESIZE"; Override_DownConvertCaptureSize = GetInt_OpVar( OpVarName ); } // TODO: remove when characterization parameters are editable in the TestTool.
            if( Override_DownConvertCaptureSize!=0 ) cout << "Override_DownConvertCaptureSize = " << Override_DownConvertCaptureSize <<  endl;

            RF32Base::Override_DownConvertIfFreq = 0.0;
			if( !GetCharParameter ("Override_DownConvertIfFreq", Override_DownConvertIfFreq))
				cout<<"Internal Error: Characaterization Parameter Override_DownConvertIfFreq not found, defaulting to " << Override_DownConvertIfFreq << endl;
			if( UseOpToolOpVars ) { OpVarName = "RF32_OVERRIDE_DDC_IFFREQ"; Override_DownConvertIfFreq = GetFloatOpVar( OpVarName ); } // TODO: remove when characterization parameters are editable in the TestTool.
			if( Override_DownConvertIfFreq!=0.0 ) cout << "Override_DownConvertIfFreq = " << Override_DownConvertIfFreq <<  endl;

			RF32Base::Override_DownConvertSampleFreq = 0.0;
			if( !GetCharParameter ("Override_DownConvertSampleFreq", Override_DownConvertSampleFreq))
				cout<<"Internal Error: Characaterization Parameter Override_DownConvertSampleFreq not found, defaulting to " << Override_DownConvertSampleFreq << endl;
			if( UseOpToolOpVars ) { OpVarName = "RF32_OVERRIDE_DDC_SAMPLEFREQ"; Override_DownConvertSampleFreq = GetFloatOpVar( OpVarName ); } // TODO: remove when characterization parameters are editable in the TestTool.
			if( Override_DownConvertSampleFreq!=0.0 ) cout << "Override_DownConvertSampleFreq = " << Override_DownConvertSampleFreq <<  endl;

			RF32Base::Override_DownConvertNumUtps = 0;
			if( !GetCharParameter ("Override_DownConvertNumUtps", Override_DownConvertNumUtps))
				cout<<"Internal Error: Characaterization Parameter Override_DownConvertNumUtps not found, defaulting to " << Override_DownConvertNumUtps << endl;
			if( UseOpToolOpVars ) { OpVarName = "RF32_OVERRIDE_DDC_NUMUTPS"; Override_DownConvertNumUtps = GetInt_OpVar( OpVarName ); } // TODO: remove when characterization parameters are editable in the TestTool.
			if( Override_DownConvertNumUtps!=0 ) cout << "Override_DownConvertNumUtps = " << Override_DownConvertNumUtps <<  endl;

			RF32Base::Override_DownConvertCapturesPerLoop = 0;
			if( !GetCharParameter ("Override_DownConvertCapturesPerLoop", Override_DownConvertCapturesPerLoop))
				cout<<"Internal Error: Characaterization Parameter Override_DownConvertCapturesPerLoop not found, defaulting to " << Override_DownConvertCapturesPerLoop << endl;
			if( UseOpToolOpVars ) { OpVarName = "RF32_OVERRIDE_DDC_CAPTURESPERLOOP"; Override_DownConvertCapturesPerLoop = GetInt_OpVar( OpVarName ); } // TODO: remove when characterization parameters are editable in the TestTool.
			if( Override_DownConvertCapturesPerLoop!=0 ) cout << "Override_DownConvertCapturesPerLoop = " << Override_DownConvertCapturesPerLoop <<  endl;

			RF32Base::Override_DownConvertLevelSettleTime = 0.0;
			if( !GetCharParameter ("Override_DownConvertLevelSettleTime", Override_DownConvertLevelSettleTime))
				cout<<"Internal Error: Characaterization Parameter Override_DownConvertLevelSettleTime not found, defaulting to " << Override_DownConvertCapturesPerLoop << endl;
			if( UseOpToolOpVars ) { OpVarName = "RF32_OVERRIDE_DDC_LEVELSETTLETIME"; Override_DownConvertLevelSettleTime = GetFloatOpVar( OpVarName ); } // TODO: remove when characterization parameters are editable in the TestTool.
			if( Override_DownConvertLevelSettleTime!=0 ) cout << "Override_DownConvertLevelSettleTime = " << Override_DownConvertLevelSettleTime <<  endl;

            RF32Base::DownConvertEnabled = true;
            if( !GetCharParameter ("DownConvertEnabled", DownConvertEnabled) )
                cout << "DownConvertEnabled CharParam Not Found: Default to  " << DownConvertEnabled << endl;
            if( UseOpToolOpVars ) { OpVarName = "RF32_DDC_ENABLED"; DownConvertEnabled = GetBoolOpVar( OpVarName ); } // TODO: remove when characterization parameters are editable in the TestTool.
            if( DownConvertEnabled!=true ) cout << "DownConvertEnabled = " << DownConvertEnabled <<  endl;

			// Configure and set UserCalMode based on ResumeCal, ForceFullCal and DoSerialMeasure properties by diagType
			CalObjStatus = ConfigureCalObject( diagType );
			if( TaskTrace ) cout << "CalObjStatus=" << CalObjStatus << endl;

            //add extra records for Autocal PN and SN to be stored in the calfile binary
            RF32Base::pRF32CalObj->addExtraRecord("Autocal PN", (std::string)RF32Base::AutocalPN);
            RF32Base::pRF32CalObj->addExtraRecord("Autocal SN", (std::string)RF32Base::AutocalSN);

            break;

	case RF32_DIAG_TYPE_CHECK:
			RF32DiagName = "RF32Check";
            RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL);

            // set RF32Base::ContinueOnCheckSetupFail to communicate to other checker tasks that they should Enable Checker Tests that do not require AutoCalLB.
            ContinueOnCheckSetupFail = false;
            if( !GetCharParameter ("ContinueOnCheckSetupFail", ContinueOnCheckSetupFail) )
              cout << "ContinueOnCheckSetupFail CharParam Not Found: Default to  " << ContinueOnCheckSetupFail << endl;
            if( UseOpToolOpVars ) { OpVarName = "CONTINUE_ON_CHECK_SETUP_FAIL"; ContinueOnCheckSetupFail = GetBoolOpVar( OpVarName ); } // TODO: remove when characterization parameters are editable in the TestTool.
            if( ContinueOnCheckSetupFail!=false ) cout << "ContinueOnCheckSetupFail = " << ContinueOnCheckSetupFail <<  endl;
            break;

	case RF32_DIAG_TYPE_VERIFY:
			RF32DiagName = "RF32Verfiy";
            RFDIAG.UseNominalCalFactor( RF_NOMINAL_CAL_FACTOR_NONE ); // turn off the use of nominal cal factors

			// set the RF32Base::DoGroupSerialMeasure to communicate to the other tasks that they all should perform serial or parallel measurements
			RF32Base::DoSerialMeasure = false;
			if( !GetCharParameter ("DoSerialMeasure", DoSerialMeasure))
				cout << "DoSerialMeasure CharParam Not Found: Default to  " << DoSerialMeasure << endl;
			if( UseOpToolOpVars ) { OpVarName = "RF32_DO_SERIAL_MEASURE"; DoSerialMeasure = GetBoolOpVar( OpVarName ); } // TODO: remove when characterization parameters are editable in the TestTool.
            if( UseServiceFFF || UseDefaultFFF ) DoSerialMeasure=true;  // this will make it easier for manufactring and service when trouble shooting
			if( DoSerialMeasure!=false ) cout << "DoSerialMeasure = " << DoSerialMeasure <<  endl;


			if( !GetCharParameter ("Enable_HIGH_SNR", Enable_HIGH_SNR))
				cout<<"Internal Error: Characaterization Parameter Enable_HIGH_SNR not found, defaulting to " << Enable_HIGH_SNR << endl;
			if(UseOpToolOpVars)
			{
				OpVarName = "ENABLE_HIGH_SNR"; 
				Enable_HIGH_SNR = GetBoolOpVar( OpVarName ); // TODO: remove when characterization parameters are editable in the TestTool.
			}
			if( Enable_HIGH_SNR!=false) cout << "Enable_HIGH_SNR = " << Enable_HIGH_SNR <<  endl;







			// Configure and set UserCalMode based on ResumeCal, ForceFullCal and DoSerialMeasure properties by diagType
			CalObjStatus = ConfigureCalObject( diagType );
			if( TaskTrace ) cout << "CalObjStatus=" << CalObjStatus << endl;

            // set the SVM limits for use in verify
            ScalarSourceVerifyTolerance.Resize(RF_SCALAR_SOURCE_VERIFY_MODE_LAST, freqLevelArrayS2D);
            // get source CW limits
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_10_7]           = GetTolerance("ScaSrcCwTol_1GHz_10dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_7_4]            = GetTolerance("ScaSrcCwTol_1GHz_7dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_4_0]            = GetTolerance("ScaSrcCwTol_1GHz_4dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_0_M10]          = GetTolerance("ScaSrcCwTol_1GHz_0dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M10_M20]        = GetTolerance("ScaSrcCwTol_1GHz_M10dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M20_M40]        = GetTolerance("ScaSrcCwTol_1GHz_M20dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M40_M60]        = GetTolerance("ScaSrcCwTol_1GHz_M40dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M60_M80]        = GetTolerance("ScaSrcCwTol_1GHz_M60dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M80_M100]       = GetTolerance("ScaSrcCwTol_1GHz_M80dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M100]           = GetTolerance("ScaSrcCwTol_1GHz_M100dBm");

            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_SOURCE_VERIFY_LEVEL_10_7]            = GetTolerance("ScaSrcCwTol_3GHz_10dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_SOURCE_VERIFY_LEVEL_7_4]             = GetTolerance("ScaSrcCwTol_3GHz_7dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_SOURCE_VERIFY_LEVEL_4_0]             = GetTolerance("ScaSrcCwTol_3GHz_4dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_SOURCE_VERIFY_LEVEL_0_M10]           = GetTolerance("ScaSrcCwTol_3GHz_0dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M10_M20]         = GetTolerance("ScaSrcCwTol_3GHz_M10dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M20_M40]         = GetTolerance("ScaSrcCwTol_3GHz_M20dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M40_M60]         = GetTolerance("ScaSrcCwTol_3GHz_M40dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M60_M80]         = GetTolerance("ScaSrcCwTol_3GHz_M60dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M80_M100]        = GetTolerance("ScaSrcCwTol_3GHz_M80dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M100]            = GetTolerance("ScaSrcCwTol_3GHz_M100dBm");

            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_3G_4200M][RF_SCALAR_SOURCE_VERIFY_LEVEL_10_7]         = GetTolerance("ScaSrcCwTol_4200MHz_10dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_3G_4200M][RF_SCALAR_SOURCE_VERIFY_LEVEL_7_4]          = GetTolerance("ScaSrcCwTol_4200MHz_7dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_3G_4200M][RF_SCALAR_SOURCE_VERIFY_LEVEL_4_0]          = GetTolerance("ScaSrcCwTol_4200MHz_4dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_3G_4200M][RF_SCALAR_SOURCE_VERIFY_LEVEL_0_M10]        = GetTolerance("ScaSrcCwTol_4200MHz_0dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_3G_4200M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M10_M20]      = GetTolerance("ScaSrcCwTol_4200MHz_M10dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_3G_4200M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M20_M40]      = GetTolerance("ScaSrcCwTol_4200MHz_M20dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_3G_4200M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M40_M60]      = GetTolerance("ScaSrcCwTol_4200MHz_M40dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_3G_4200M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M60_M80]      = GetTolerance("ScaSrcCwTol_4200MHz_M60dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_3G_4200M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M80_M100]     = GetTolerance("ScaSrcCwTol_4200MHz_M80dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_3G_4200M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M100]         = GetTolerance("ScaSrcCwTol_4200MHz_M100dBm");

            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_4200M_5500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_10_7]      = GetTolerance("ScaSrcCwTol_5500MHz_10dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_4200M_5500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_7_4]       = GetTolerance("ScaSrcCwTol_5500MHz_7dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_4200M_5500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_4_0]       = GetTolerance("ScaSrcCwTol_5500MHz_4dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_4200M_5500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_0_M10]     = GetTolerance("ScaSrcCwTol_5500MHz_0dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_4200M_5500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M10_M20]   = GetTolerance("ScaSrcCwTol_5500MHz_M10dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_4200M_5500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M20_M40]   = GetTolerance("ScaSrcCwTol_5500MHz_M20dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_4200M_5500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M40_M60]   = GetTolerance("ScaSrcCwTol_5500MHz_M40dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_4200M_5500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M60_M80]   = GetTolerance("ScaSrcCwTol_5500MHz_M60dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_4200M_5500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M80_M100]  = GetTolerance("ScaSrcCwTol_5500MHz_M80dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_4200M_5500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M100]      = GetTolerance("ScaSrcCwTol_5500MHz_M100dBm");

            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_5500M_6G][RF_SCALAR_SOURCE_VERIFY_LEVEL_10_7]         = GetTolerance("ScaSrcCwTol_6GHz_10dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_5500M_6G][RF_SCALAR_SOURCE_VERIFY_LEVEL_7_4]          = GetTolerance("ScaSrcCwTol_6GHz_7dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_5500M_6G][RF_SCALAR_SOURCE_VERIFY_LEVEL_4_0]          = GetTolerance("ScaSrcCwTol_6GHz_4dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_5500M_6G][RF_SCALAR_SOURCE_VERIFY_LEVEL_0_M10]        = GetTolerance("ScaSrcCwTol_6GHz_0dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_5500M_6G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M10_M20]      = GetTolerance("ScaSrcCwTol_6GHz_M10dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_5500M_6G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M20_M40]      = GetTolerance("ScaSrcCwTol_6GHz_M20dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_5500M_6G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M40_M60]      = GetTolerance("ScaSrcCwTol_6GHz_M40dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_5500M_6G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M60_M80]      = GetTolerance("ScaSrcCwTol_6GHz_M60dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_5500M_6G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M80_M100]     = GetTolerance("ScaSrcCwTol_6GHz_M80dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_5500M_6G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M100]         = GetTolerance("ScaSrcCwTol_6GHz_M100dBm");

            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_6G_8G][RF_SCALAR_SOURCE_VERIFY_LEVEL_10_7]            = GetTolerance("ScaSrcCwTol_8GHz_10dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_6G_8G][RF_SCALAR_SOURCE_VERIFY_LEVEL_7_4]             = GetTolerance("ScaSrcCwTol_8GHz_7dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_6G_8G][RF_SCALAR_SOURCE_VERIFY_LEVEL_4_0]             = GetTolerance("ScaSrcCwTol_8GHz_4dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_6G_8G][RF_SCALAR_SOURCE_VERIFY_LEVEL_0_M10]           = GetTolerance("ScaSrcCwTol_8GHz_0dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_6G_8G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M10_M20]         = GetTolerance("ScaSrcCwTol_8GHz_M10dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_6G_8G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M20_M40]         = GetTolerance("ScaSrcCwTol_8GHz_M20dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_6G_8G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M40_M60]         = GetTolerance("ScaSrcCwTol_8GHz_M40dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_6G_8G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M60_M80]         = GetTolerance("ScaSrcCwTol_8GHz_M60dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_6G_8G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M80_M100]        = GetTolerance("ScaSrcCwTol_8GHz_M80dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_6G_8G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M100]            = GetTolerance("ScaSrcCwTol_8GHz_M100dBm");

            // get source 2TONE limits
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_10_7]           = GetTolerance("ScaSrc2ToneTol_1GHz_10dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_7_4]            = GetTolerance("ScaSrc2ToneTol_1GHz_7dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_4_0]            = GetTolerance("ScaSrc2ToneTol_1GHz_4dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_0_M10]          = GetTolerance("ScaSrc2ToneTol_1GHz_0dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M10_M20]        = GetTolerance("ScaSrc2ToneTol_1GHz_M10dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M20_M40]        = GetTolerance("ScaSrc2ToneTol_1GHz_M20dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M40_M60]        = GetTolerance("ScaSrc2ToneTol_1GHz_M40dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M60_M80]        = GetTolerance("ScaSrc2ToneTol_1GHz_M60dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M80_M100]       = GetTolerance("ScaSrc2ToneTol_1GHz_M80dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M100]           = GetTolerance("ScaSrc2ToneTol_1GHz_M100dBm");

            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_SOURCE_VERIFY_LEVEL_10_7]            = GetTolerance("ScaSrc2ToneTol_3GHz_10dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_SOURCE_VERIFY_LEVEL_7_4]             = GetTolerance("ScaSrc2ToneTol_3GHz_7dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_SOURCE_VERIFY_LEVEL_4_0]             = GetTolerance("ScaSrc2ToneTol_3GHz_4dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_SOURCE_VERIFY_LEVEL_0_M10]           = GetTolerance("ScaSrc2ToneTol_3GHz_0dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M10_M20]         = GetTolerance("ScaSrc2ToneTol_3GHz_M10dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M20_M40]         = GetTolerance("ScaSrc2ToneTol_3GHz_M20dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M40_M60]         = GetTolerance("ScaSrc2ToneTol_3GHz_M40dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M60_M80]         = GetTolerance("ScaSrc2ToneTol_3GHz_M60dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M80_M100]        = GetTolerance("ScaSrc2ToneTol_3GHz_M80dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M100]            = GetTolerance("ScaSrc2ToneTol_3GHz_M100dBm");

            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_3G_4200M][RF_SCALAR_SOURCE_VERIFY_LEVEL_10_7]         = GetTolerance("ScaSrc2ToneTol_4200MHz_10dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_3G_4200M][RF_SCALAR_SOURCE_VERIFY_LEVEL_7_4]          = GetTolerance("ScaSrc2ToneTol_4200MHz_7dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_3G_4200M][RF_SCALAR_SOURCE_VERIFY_LEVEL_4_0]          = GetTolerance("ScaSrc2ToneTol_4200MHz_4dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_3G_4200M][RF_SCALAR_SOURCE_VERIFY_LEVEL_0_M10]        = GetTolerance("ScaSrc2ToneTol_4200MHz_0dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_3G_4200M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M10_M20]      = GetTolerance("ScaSrc2ToneTol_4200MHz_M10dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_3G_4200M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M20_M40]      = GetTolerance("ScaSrc2ToneTol_4200MHz_M20dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_3G_4200M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M40_M60]      = GetTolerance("ScaSrc2ToneTol_4200MHz_M40dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_3G_4200M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M60_M80]      = GetTolerance("ScaSrc2ToneTol_4200MHz_M60dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_3G_4200M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M80_M100]     = GetTolerance("ScaSrc2ToneTol_4200MHz_M80dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_3G_4200M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M100]         = GetTolerance("ScaSrc2ToneTol_4200MHz_M100dBm");

            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_4200M_5500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_10_7]      = GetTolerance("ScaSrc2ToneTol_5500MHz_10dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_4200M_5500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_7_4]       = GetTolerance("ScaSrc2ToneTol_5500MHz_7dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_4200M_5500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_4_0]       = GetTolerance("ScaSrc2ToneTol_5500MHz_4dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_4200M_5500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_0_M10]     = GetTolerance("ScaSrc2ToneTol_5500MHz_0dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_4200M_5500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M10_M20]   = GetTolerance("ScaSrc2ToneTol_5500MHz_M10dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_4200M_5500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M20_M40]   = GetTolerance("ScaSrc2ToneTol_5500MHz_M20dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_4200M_5500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M40_M60]   = GetTolerance("ScaSrc2ToneTol_5500MHz_M40dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_4200M_5500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M60_M80]   = GetTolerance("ScaSrc2ToneTol_5500MHz_M60dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_4200M_5500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M80_M100]  = GetTolerance("ScaSrc2ToneTol_5500MHz_M80dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_4200M_5500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M100]      = GetTolerance("ScaSrc2ToneTol_5500MHz_M100dBm");

            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_5500M_6G][RF_SCALAR_SOURCE_VERIFY_LEVEL_10_7]         = GetTolerance("ScaSrc2ToneTol_6GHz_10dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_5500M_6G][RF_SCALAR_SOURCE_VERIFY_LEVEL_7_4]          = GetTolerance("ScaSrc2ToneTol_6GHz_7dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_5500M_6G][RF_SCALAR_SOURCE_VERIFY_LEVEL_4_0]          = GetTolerance("ScaSrc2ToneTol_6GHz_4dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_5500M_6G][RF_SCALAR_SOURCE_VERIFY_LEVEL_0_M10]        = GetTolerance("ScaSrc2ToneTol_6GHz_0dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_5500M_6G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M10_M20]      = GetTolerance("ScaSrc2ToneTol_6GHz_M10dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_5500M_6G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M20_M40]      = GetTolerance("ScaSrc2ToneTol_6GHz_M20dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_5500M_6G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M40_M60]      = GetTolerance("ScaSrc2ToneTol_6GHz_M40dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_5500M_6G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M60_M80]      = GetTolerance("ScaSrc2ToneTol_6GHz_M60dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_5500M_6G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M80_M100]     = GetTolerance("ScaSrc2ToneTol_6GHz_M80dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_5500M_6G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M100]         = GetTolerance("ScaSrc2ToneTol_6GHz_M100dBm");

            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_6G_8G][RF_SCALAR_SOURCE_VERIFY_LEVEL_10_7]            = GetTolerance("ScaSrc2ToneTol_8GHz_10dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_6G_8G][RF_SCALAR_SOURCE_VERIFY_LEVEL_7_4]             = GetTolerance("ScaSrc2ToneTol_8GHz_7dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_6G_8G][RF_SCALAR_SOURCE_VERIFY_LEVEL_4_0]             = GetTolerance("ScaSrc2ToneTol_8GHz_4dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_6G_8G][RF_SCALAR_SOURCE_VERIFY_LEVEL_0_M10]           = GetTolerance("ScaSrc2ToneTol_8GHz_0dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_6G_8G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M10_M20]         = GetTolerance("ScaSrc2ToneTol_8GHz_M10dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_6G_8G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M20_M40]         = GetTolerance("ScaSrc2ToneTol_8GHz_M20dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_6G_8G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M40_M60]         = GetTolerance("ScaSrc2ToneTol_8GHz_M40dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_6G_8G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M60_M80]         = GetTolerance("ScaSrc2ToneTol_8GHz_M60dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_6G_8G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M80_M100]        = GetTolerance("ScaSrc2ToneTol_8GHz_M80dBm");
            ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_6G_8G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M100]            = GetTolerance("ScaSrc2ToneTol_8GHz_M100dBm");

            if( TaskTrace)
            {   
                for ( int m=0; m<=RF_SCALAR_SOURCE_VERIFY_MODE_2TONE; m++)
                    for ( int fi=0; fi<=RF_SCALAR_SOURCE_VERIFY_FREQUENCY_6G_8G; fi++)
                        for ( int li=0; li<=RF_SCALAR_SOURCE_VERIFY_LEVEL_M100; li++)
                            cout << "ScalarSourceVerifyTolerance[" << m << "]["  << fi << "][" << li << "] = " << ScalarSourceVerifyTolerance[m][fi][li] << endl;
            }

            ScalarMeasureVerifyTolerance.Resize(RF_SCALAR_MEASURE_VERIFY_FREQUENCY_RANGE_LAST, RF_SCALAR_MEASURE_VERIFY_LEVEL_RANGE_LAST);
            ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_10M_100M][RF_SCALAR_MEASURE_VERIFY_LEVEL_23_19]   = GetTolerance("ScaMsrTol_100MHz_23dBm"); 
            ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_10M_100M][RF_SCALAR_MEASURE_VERIFY_LEVEL_19_3]    = GetTolerance("ScaMsrTol_100MHz_19dBm"); 
            ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_10M_100M][RF_SCALAR_MEASURE_VERIFY_LEVEL_3_M12]   = GetTolerance("ScaMsrTol_100MHz_3dBm"); 
            ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_10M_100M][RF_SCALAR_MEASURE_VERIFY_LEVEL_M12_M27] = GetTolerance("ScaMsrTol_100MHz_M12dBm"); 
            ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_10M_100M][RF_SCALAR_MEASURE_VERIFY_LEVEL_M27_M42] = GetTolerance("ScaMsrTol_100MHz_M27dBm"); 
            ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_10M_100M][RF_SCALAR_MEASURE_VERIFY_LEVEL_M42_M57] = GetTolerance("ScaMsrTol_100MHz_M42dBm"); 
            ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_10M_100M][RF_SCALAR_MEASURE_VERIFY_LEVEL_M57]     = GetTolerance("ScaMsrTol_100MHz_M57dBm"); 

            ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_100M_1G][RF_SCALAR_MEASURE_VERIFY_LEVEL_23_19]   = GetTolerance("ScaMsrTol_1GHz_23dBm"); 
            ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_100M_1G][RF_SCALAR_MEASURE_VERIFY_LEVEL_19_3]    = GetTolerance("ScaMsrTol_1GHz_19dBm"); 
            ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_100M_1G][RF_SCALAR_MEASURE_VERIFY_LEVEL_3_M12]   = GetTolerance("ScaMsrTol_1GHz_3dBm"); 
            ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_100M_1G][RF_SCALAR_MEASURE_VERIFY_LEVEL_M12_M27] = GetTolerance("ScaMsrTol_1GHz_M12dBm"); 
            ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_100M_1G][RF_SCALAR_MEASURE_VERIFY_LEVEL_M27_M42] = GetTolerance("ScaMsrTol_1GHz_M27dBm"); 
            ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_100M_1G][RF_SCALAR_MEASURE_VERIFY_LEVEL_M42_M57] = GetTolerance("ScaMsrTol_1GHz_M42dBm"); 
            ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_100M_1G][RF_SCALAR_MEASURE_VERIFY_LEVEL_M57]     = GetTolerance("ScaMsrTol_1GHz_M57dBm"); 
                                                                                                                                  
            ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_MEASURE_VERIFY_LEVEL_23_19]   = GetTolerance("ScaMsrTol_3GHz_23dBm"); 
            ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_MEASURE_VERIFY_LEVEL_19_3]    = GetTolerance("ScaMsrTol_3GHz_19dBm"); 
            ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_MEASURE_VERIFY_LEVEL_3_M12]   = GetTolerance("ScaMsrTol_3GHz_3dBm"); 
            ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_MEASURE_VERIFY_LEVEL_M12_M27] = GetTolerance("ScaMsrTol_3GHz_M12dBm"); 
            ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_MEASURE_VERIFY_LEVEL_M27_M42] = GetTolerance("ScaMsrTol_3GHz_M27dBm"); 
            ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_MEASURE_VERIFY_LEVEL_M42_M57] = GetTolerance("ScaMsrTol_3GHz_M42dBm"); 
            ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_MEASURE_VERIFY_LEVEL_M57]     = GetTolerance("ScaMsrTol_3GHz_M57dBm"); 

            ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_3G_6G][RF_SCALAR_MEASURE_VERIFY_LEVEL_23_19]   = GetTolerance("ScaMsrTol_6GHz_23dBm");  
            ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_3G_6G][RF_SCALAR_MEASURE_VERIFY_LEVEL_19_3]    = GetTolerance("ScaMsrTol_6GHz_19dBm"); 
            ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_3G_6G][RF_SCALAR_MEASURE_VERIFY_LEVEL_3_M12]   = GetTolerance("ScaMsrTol_6GHz_3dBm"); 
            ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_3G_6G][RF_SCALAR_MEASURE_VERIFY_LEVEL_M12_M27] = GetTolerance("ScaMsrTol_6GHz_M12dBm"); 
            ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_3G_6G][RF_SCALAR_MEASURE_VERIFY_LEVEL_M27_M42] = GetTolerance("ScaMsrTol_6GHz_M27dBm"); 
            ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_3G_6G][RF_SCALAR_MEASURE_VERIFY_LEVEL_M42_M57] = GetTolerance("ScaMsrTol_6GHz_M42dBm"); 
            ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_3G_6G][RF_SCALAR_MEASURE_VERIFY_LEVEL_M57]     = GetTolerance("ScaMsrTol_6GHz_M57dBm"); 

            ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_6G_8G][RF_SCALAR_MEASURE_VERIFY_LEVEL_23_19]   = GetTolerance("ScaMsrTol_8GHz_23dBm");  
            ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_6G_8G][RF_SCALAR_MEASURE_VERIFY_LEVEL_19_3]    = GetTolerance("ScaMsrTol_8GHz_19dBm"); 
            ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_6G_8G][RF_SCALAR_MEASURE_VERIFY_LEVEL_3_M12]   = GetTolerance("ScaMsrTol_8GHz_3dBm"); 
            ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_6G_8G][RF_SCALAR_MEASURE_VERIFY_LEVEL_M12_M27] = GetTolerance("ScaMsrTol_8GHz_M12dBm"); 
            ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_6G_8G][RF_SCALAR_MEASURE_VERIFY_LEVEL_M27_M42] = GetTolerance("ScaMsrTol_8GHz_M27dBm"); 
            ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_6G_8G][RF_SCALAR_MEASURE_VERIFY_LEVEL_M42_M57] = GetTolerance("ScaMsrTol_8GHz_M42dBm"); 
            ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_6G_8G][RF_SCALAR_MEASURE_VERIFY_LEVEL_M57]     = GetTolerance("ScaMsrTol_8GHz_M57dBm"); 

            if( TaskTrace)
            {
                for( int fi=0; fi<=RF_SCALAR_MEASURE_VERIFY_FREQUENCY_6G_8G; fi++)
                    for( int li=0; li<=RF_SCALAR_MEASURE_VERIFY_LEVEL_M57; li++)
                        cout << "ScalarMeasureVerifyTolerance[" << fi << "][" << li << "] = " << ScalarMeasureVerifyTolerance[fi][li] << endl;
            }

            break;

	case RF32_DIAG_TYPE_DEV:
			RF32DiagName = "RF32Dev";
            break;

	default:
			RF32DiagName = "RF32Unknown";
            break;
    } // switch diagType

} // TaskGroupSetup

//--------------------------------------------------------------------------------------------------------
void RF32Base::TaskGroupCleanup(bool is_reset, RF32_DIAG_TYPE diagType) // Cleanup hardware for Group
{
    // Task Group Hardware cleanup should be done here.
    if( DCVTrace ) cout << "Executing -> " << "RF32Base::TaskGroupCleanup(" << is_reset << ", " << diagType << ")" << endl;

    if (RF32Base::AutoCalLbStatus==RF_AUTOCAL_OK && !using_sim)
    {
        if( TaskTrace ) cout << "SetAutoCalLoadBoardExternalSourceOff" <<  endl;
        RF.SetAutoCalLoadBoardExternalSourceOn ();  
        RF.SetAutoCalLoadBoardExternalSource (parkVaunixLevel,parkVaunixFreq);
        RF.SetAutoCalLoadBoardExternalSourceOff (); 
    }
    if(!using_sim) TIME.Wait(2e-3);

	// Close that AutoCalLoadBoard
  if( DCVTrace ) cout<<"Closing Autocal LB"<<endl; 
	RF32Base::AutoCalLbStatus = RF.CloseAutoCalLoadBoard();
  if( TaskTrace )  cout<<"Aotocal LB Status" << RF32Base::AutoCalLbStatus <<endl;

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
    if( TaskTrace ) cout << "Initializing the RF Subsystem RF_INITIALIZE_FULL" <<  endl;
    RF.Initialize();
    if (!using_sim) TIME.Wait(InitializeDelay);

    switch( diagType)
    {
 
        case RF32_DIAG_TYPE_CAL:
            time_t saveStartTime, saveEndTime;
			if( CalPass==true || AlwaysSaveCalFile==true)
			{
                cout << endl << "Saving CalFile. Please Wait." << endl;
                time( &saveStartTime);
                pRF32CalObj->Save(true, CalPass, AlwaysSaveCalFile); 
                time( &saveEndTime);
                double saveTime = difftime( saveEndTime, saveStartTime);
                if( CalPass==false)
                    cout << "Calibration Failed: " << endl << "CalFile Saved Anyway. Save time = " << saveTime << " sec" << endl;
                else
                    cout << "Calibration Passed: " << endl << "CalFile Saved. Save time = " << saveTime << " sec" << endl;
			}
			else
			{
                cout << endl << "Calibration Failed: " << endl << "CalFile Not Saved." << endl;
                pRF32CalObj->Save(true, CalPass, AlwaysSaveCalFile); 

			}

            break;
        case RF32_DIAG_TYPE_CHECK:
            break;
        case RF32_DIAG_TYPE_VERIFY:
            break;
        case RF32_DIAG_TYPE_DEV:
            break;
        default:
            break;
    }

    // not doing this until we find a solid solution
    ////Turn off RF32 LoadBoard Power
    //if( TaskTrace )  cout<<"Turning DUT Power Off"<<endl;
    //PinM DutPowerPin;
    //DutPowerPin = "Slot0_P48V_1"; // required for GAB, it was "SDUP48V1";
    //if (DutPowerPin.Valid()) {
    //   SYS.DisableDUTPower(DutPowerPin);
    //   if( TaskTrace ) cout<<"\tDisable P48V_1"<<endl;
    //}
    //DutPowerPin = "Slot0_P15V_1"; // required for GAB, was "SDUP15V1";
    //if (DutPowerPin.Valid()) {
    //   SYS.DisableDUTPower(DutPowerPin);
    //   if( TaskTrace ) cout<<"\tDisable P15V_1"<<endl;
    //}
    //DutPowerPin = "Slot0_P5V_1"; // required for GAB, was "SDUP5V1";
    //if (DutPowerPin.Valid())
    //{
    //     SYS.DisableDUTPower(DutPowerPin);
    //     if( TaskTrace ) cout<<"\tDisable P5V_1"<<endl;
    //}

} // TaskGroupCleanup

// Check that the Autoloadbord 10MHz cable is connected
// Modeled after the checker PortModule task IF_RF distribution test
//--------------------------------------------------------------------------------------------------------
bool RF32Base::CheckAutoLB10MHzCable()
{
    if( TaskTrace ) cout << "RF32Base::CheckAutoLB10MHzCable()" << endl;
    bool rtnBool = true;

    // Connect the Autoloadboard External Source to the port digitizer.
    // Make the resolution binwidth small so if the 10MHz cable is not connected the signal will not be in the correct bin.
    FloatS srcLevel = 0.0;
    FloatS LOOffset = 1.1010e6;
    FloatS limitTarget = -40.0;
    FloatS limitLow = -50.0;
    FloatS limitHigh = -25.0;
    UnsignedS MaxBricks  = RFDIAG.GetNumBricks();
    IntS defaultPort = 1;
    IntS numDigits = 2;
    FloatS digSampleRate =  4.096e6;
    UnsignedS numOfsamples = 4096;
    UnsignedS sampleBin = 1101;
    PinM pinMsr = GetGabPin(1);
    PinM pinSrc = GetGabPin(3);
    RF_PORT_DISCRIMINATOR discriminator = RF_PORT_DISCRIMINATOR_BYPASS;
    UnsignedS brickIndex = 1;
    UnsignedS  portModuleIndex = 1;
    int srcPortModule =2;

    RF.DefineSetup("CheckAutoLBSetup", pinSrc, RF_SOURCE_CW);
    RF.DefineSetup("CheckAutoLBSetup", pinMsr, RF_MEASURE);
    RF.ResolveSetup("CheckAutoLBSetup");

    //Silence the other port in the portpair
    FloatS    testRefFrequency = 1e9;
    RFDIAG.SetSourcePort(brickIndex, srcPortModule, testRefFrequency, -80.0, RF_PORT_SRC_MODE_B);

    //Setup Measure for 8GHz
    FloatS disReffFreq = 8e9;
    RF.SetMeasureUser(pinMsr, RF_SCALAR, 0.0, disReffFreq, LOOffset, RF_FILTER_BAND_PASS, 1.0e6, 200.0e6);

    //Select the External Source to 8Ghz
    srcLevel = 0.0;            
    RF.ConnectAutoCalLoadBoard (pinMsr,RF_AUTOCAL_EXTERNAL_SOURCE);
    RF.SetAutoCalLoadBoardExternalSource(srcLevel,disReffFreq);
    RF.SetAutoCalLoadBoardExternalSourceOn();
    TIME.Wait(ALBConnectDelay);

    //Setup the Measure path
    RFDIAG.SetPortRcvInput(brickIndex, portModuleIndex, 1, RF_PORT_RCV_MODE_SCALAR, 0.0, false);
    RFDIAG.SetPortRcvRF(brickIndex, portModuleIndex, false, discriminator, false);
    RFDIAG.SetPortRcvIF(brickIndex, portModuleIndex, RF_PORT_DIPLEXER_7MHZ, 0.0, RF_PORT_FILTER_BP_1MHZ);

    //Measure the External Source with Digitizer at specified bin
    double msrReading =  GetMeasure_dbM(pinMsr, digSampleRate, numOfsamples, sampleBin);
    if( TaskTrace )  cout << "msrReading=" << msrReading << endl;

    GetTaskLimits (StringS("CHK_ALB_10MHZ_CABLE_SRC_LEVEL"), limitTarget, limitLow, limitHigh, 0.0, 0.0, 0.0);
    if( TaskTrace )  cout << "limitTarget=" << limitTarget << endl;
    if( TaskTrace )  cout << "limitHigh=" << limitHigh << endl;
    if( TaskTrace )  cout << "limitLow=" << limitLow << endl;

    srcLevel = -17.0 + limitTarget - msrReading;
    if( TaskTrace )  cout << "msrOffset=-17.0" << endl;
    if( TaskTrace )  cout << "srcLevel = -17.0 + limitTarget - msrReading" << srcLevel << endl;

    if( TaskTrace )  cout << "maxGeneratorLevel" << maxGeneratorLevel << endl;
    if( TaskTrace )  cout << "minGeneratorLevel" << minGeneratorLevel << endl;
    if( srcLevel > maxGeneratorLevel ) srcLevel = maxGeneratorLevel;
    if( srcLevel < minGeneratorLevel ) srcLevel = minGeneratorLevel;
    if( TaskTrace )  cout << "srcLevel must be <max and >min" << srcLevel << endl;


    // Check against the limits
    if( srcLevel > limitHigh || srcLevel < limitLow )
    {
        if(TaskTrace) cout << "-F-    Failing Vaunix Source Ref Measurement. Check 10Mhz Reference Clock." << endl;
        rtnBool = false;
    }

    // Park the External Source and turn it OFF
    if( TaskTrace ) cout << "SetAutoCalLoadBoardExternalSourceOff" <<  endl;
    RF.SetAutoCalLoadBoardExternalSourceOn();
    RF.SetAutoCalLoadBoardExternalSource(parkVaunixLevel, parkVaunixFreq);
    RF.SetAutoCalLoadBoardExternalSourceOff();
    RF.ZeroAutoCalLoadBoardPowerMeters();
    TIME.Wait(2e-3);

    return( rtnBool );
}

//--------------------------------------------------------------------------------------------------------
FloatS RF32Base::GetMeasure_dbM(PinM pinMsr,FloatS digSampleRate,UnsignedS numOfsamples,UnsignedS sampleBin)
{
    FloatM1D dataArray1(numOfsamples/2+1);
    //FloatM1D simdata(numOfsamples);

//RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL);
 //    cout<<"DCV Debug:Get Measure dbM.\tpinMsr =" <<pinMsr  <<"\tdigSampleRate =" << digSampleRate << "\tnumOfsamples "<< numOfsamples << "\tsampleBin " << sampleBin <<endl;

//RFDIAG.DumpPort(1,1);

    RF.SetDigitizer(pinMsr,digSampleRate, numOfsamples, 200.0e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, true);
    RF.Prepare();
    TIME.Wait( SourceDelay + DigitizerDelay );
    RF.StartMeasure(pinMsr);
    TIME.Wait( 0.0020 ); // capture 4096 samples at 4.096MHz
    RF.ReadFrequencyDomain (pinMsr, RF_LOG_DBM, RF_DATA_RAW,dataArray1, UTL_VOID/*simdata*/);
    return dataArray1[SITE_1][sampleBin]; 

}
// Used by TaskSetup in RF32CalSetup and RF32VerifySetup
void RF32Base::CheckTempMonitors() 
{
    int             testID;             
    FloatS          value;          
    FloatS          expected;        
    FloatS          loLimit;         
    FloatS          hiLimit;         
    StringS         commentString;           
    int             numDigits = 3;
    PinM            rfPin;

    int numBricks = RFDIAG.GetNumBricks();

    // Mux Info
    StringS     MuxLabel[3] = { "Mux A", "Mux B", "LO Mux"};


    for( int BrickNum = 1; BrickNum <= numBricks; BrickNum++ )
    {
        BrickNum == 1 ? rfPin = GetGabPin(1) : rfPin = GetGabPin(2);

        // Get Mux Module Temperatures
        for( int ModuleNum = 1; ModuleNum <= 3 ;ModuleNum++ )
        {

            testID = 10000*BrickNum + 1000*ModuleNum + 100;
            value = RFDIAG.ReadMuxMonitor (BrickNum, ModuleNum, RF_MUX_TEMP_1);
            GetTaskLimits ("RF_MUX_TEMP_1", expected, loLimit, hiLimit,  expected, loLimit, hiLimit);
            IO.Print(commentString, "RF_MUX_TEMP_1, %s, Brick%i", MuxLabel[ModuleNum-1], (UnsignedS)BrickNum );
            TaskPass &= pDatalogger->DLog( testID, 
										   rfPin, 
										   using_sim?expected:value, 
										   expected, 
										   loLimit, 
										   hiLimit, 
										   DLOG_SCALE_NONE, 
										   DLOG_UNIT_DEGREE, 
										   commentString, 
										   numDigits );
        }// for mux

        // Get Port Module Temperatures
        for( int ModuleNum = 1; ModuleNum <= 4 ;ModuleNum++ )
        {

            testID = 10000*BrickNum + 1000*ModuleNum + 200;
            value = RFDIAG.ReadPortMonitor (BrickNum, ModuleNum, RF_PORT_TEMP_1);
            GetTaskLimits ("RF_PORT_TEMP_1", expected, loLimit, hiLimit,  expected, loLimit, hiLimit);
            IO.Print(commentString, "RF_PORT_TEMP_1, PortModule%i, Brick%i", (UnsignedS)ModuleNum, (UnsignedS)BrickNum );
            TaskPass &= pDatalogger->DLog( testID, 
										   rfPin, 
										   using_sim?expected:value, 
										   expected, 
										   loLimit, 
										   hiLimit, 
										   DLOG_SCALE_NONE, 
										   DLOG_UNIT_DEGREE, 
										   commentString, 
										   numDigits );
        }// for port module
    }// for brick
    if( !TaskPass )
    {
        TaskSetupPassed = false;
    }
} // RF32Base::CheckTempMonitors

// Check the SGS Kernal Version as read in Inventory.
// Call this from DCVTaskExecute method of the Cal/Check/Verify Setup tasks
//--------------------------------------------------------------------------------------------------------
void RF32Base::CheckSGSKernalVersion()
{
    int             testID = 45000;             
    FloatS          value = SGSKernalVersion;          
    FloatS          expected = 3.0;        
    FloatS          loLimit = 3.0;         
    FloatS          hiLimit = 100.0;         
    StringS         commentString = "SGS Kernal Version";           
    int             numDigits = 3;
    PinM            rfPin = GetGabPin(1);

    if( TaskTrace ) cout << "RF32Base::CheckSGSKernalVersion()" << endl;
    TaskPass &= pDatalogger->DLog( testID, 
                                   rfPin, 
                                   using_sim?expected:value, 
                                   expected, 
                                   loLimit, 
                                   hiLimit, 
                                   DLOG_SCALE_NONE, 
                                   DLOG_UNIT_NONE, 
                                   commentString, 
                                   numDigits );
    if( !TaskPass )
    {
        TaskSetupPassed = false;
    }
} // RF32Base::CheckSGSKernalVersion()


//--------------------------------------------------------------------------------------------------------
void  RF32Base::StartTaskTimeTrace()
{
    if( DCVTrace ) cout << "Executing -> " << "RF32Base::StartTaskTimeTrace()" << endl;

    time( &TaskStartTime);

} // TaskTimeStart

//--------------------------------------------------------------------------------------------------------
void  RF32Base::EndTaskTimeTrace()
{
    if( DCVTrace ) cout << "Executing -> " << "RF32Base::EndTaskTimeTrace()" << endl;

    char taskName[256];
    strncpy( taskName, GetExternalName(), 255 );
    time( &TaskEndTime);
    double taskTime = difftime( TaskEndTime, TaskStartTime);
    if(TimeTrace==true)
        pDatalogger->DLogTestMessage( 1, "%s time = %f\n", taskName, taskTime );

} // TaskTimeEnd
//--------------------------------------------------------------------------------------------------------
//Dlog the x series hardware
void RF32Base::X_Series_Inventory()
{

    cout<< endl<<endl<<"********************************************************************************"<<endl;
    cout<<             "*************************    RF32 System Inventory    **************************"<<endl;
    cout<<             "********************************************************************************"<<endl<<endl;
    StringS dlogMessage;
    StringS ManuFactureString;
    StringS GeneratorTypeString;
    StringS GeneratorIDString;
    StringS GeneratorFirmWare;
    StringS GeneratorSerialNumber;
    StringS readString;
    StringS readPN;
    int commaCount,lastComma;
    int crPos;

        const int maxNumAwgSlots = 4;
		SWGsAreCalibrated = true;
        bool foundFirstAWG = false;
        
        for (int awgSlotIndex = 0; awgSlotIndex<maxNumAwgSlots; awgSlotIndex++)
        {   
            //Skip empty slots
			IntS  awgTesterBusSlot = RFDIAG.GetAWGSlot( awgSlotIndex );  // xseries slots {9,10,13,21};

            if(TaskTrace) cout << "Got AWG Slot for slotIndex = " <<awgSlotIndex    <<": "<<awgTesterBusSlot << endl;

            if ( awgTesterBusSlot < 0 )
			{
				continue;
			}
            //found Valid AWG 
            //m_RF32Base_SWGsInstalled = true;
            SWGsAreInstalled = true;  
            //Only dlog header for First AWG found
            if (!foundFirstAWG)
            {
                dlogMessage = StringS("***************************          SWGHSB          ***************************\n");
                pDatalogger->DLogTestMessage( 1,dlogMessage);
                foundFirstAWG = true;

            }

            if(TaskTrace) cout << "Reading AWGHSB Part Number for awgTesterBusSlot " << awgTesterBusSlot <<endl;
            readString = SYSTEMDIAG.ReadPartNumber( awgTesterBusSlot );
            readPN   = readString.Substring(0, 8);  
            if(TaskTrace) cout << "Part Number from Slot Should Be 974-1157 and is: " << readPN <<endl;
        
            dlogMessage = StringS("Slot ") + awgTesterBusSlot + StringS("\n");
            pDatalogger->DLogTestMessage( 1, dlogMessage );
    
            // Part Number
            if(TaskTrace) cout << "Reading AWGHSB Part Number"<<endl;
            dlogMessage = StringS("\tSWGHSB Part Number    ") + SYSTEMDIAG.ReadPartNumber(awgTesterBusSlot) +StringS("\n");
            pDatalogger->DLogTestMessage( 1, dlogMessage );
    
            // Serial Number
            if(TaskTrace) cout << "Reading AWGHSB Serial Number"<<endl;
            dlogMessage = StringS("\tSWGHSB Serial Number  ") + SYSTEMDIAG.ReadSerialNumber(awgTesterBusSlot) +StringS("\n");
            pDatalogger->DLogTestMessage( 1, dlogMessage );
    
            //Board Version
            if(TaskTrace) cout << "Reading AWGHSB Board Version"<<endl;
            dlogMessage = StringS("\tSWGHSB Board Version  ") + SYSTEMDIAG.ReadBoardVersion(awgTesterBusSlot) +StringS("\n");
            pDatalogger->DLogTestMessage( 1, dlogMessage );
    
            //Board Revision
            if(TaskTrace) cout << "Reading AWGHSB Board Revision"<<endl;
            dlogMessage = StringS("\tSWGHSB Board Revision ") + SYSTEMDIAG.ReadBoardRevision(awgTesterBusSlot) +StringS("\n");
            pDatalogger->DLogTestMessage( 1, dlogMessage );

			//FPGA Revisiom
			if( TaskTrace ) cout << "Reading AWGHSB FPGA Revision"<<endl;
			LTXC::Core::Instrument *awg(LTXC::Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(awgTesterBusSlot));
			unsigned int FPGA_Revision = awg->getModule("AWGHSB").getFpga("AWGHSB_BI").getDesignRev();
			pDatalogger->DLogTestMessage( 1, "\tSWGHSB FPGA Revision  %d\n", FPGA_Revision);

			//Calibration State
			if(TaskTrace) cout << "Reading AWGHSB Calibration State"<<endl;

			StiAwgHsb*          awghsbDriver = (StiAwgHsb*)GetIDriverPointer(TH_SLOT_AWGHSB);
			StiAwgHsbBoard*     awghsbboard  = awghsbDriver->GetBoard(awgTesterBusSlot); 
			CCV_STATE  SWGCalStatus = awghsbboard->GetCalibrated();
			if( SWGCalStatus == CCV_PASSED )
			{
				dlogMessage = StringS("\tSWGHSB Cal State      CALIBRATED") +StringS("\n\n");
			}
			else
			{
				dlogMessage = StringS("\tSWGHSB Cal State      NOT Calibrated") +StringS("\n\n");
				SWGsAreCalibrated = false;
			}
			pDatalogger->DLogTestMessage( 1, dlogMessage );
        } // for awgSlotIndex

        dlogMessage = StringS("***************************          DIG HSB or HB          ***************************\n");
        pDatalogger->DLogTestMessage( 1,dlogMessage);

		StringS digType = "";
		StringS digPN = "";
		if( IsDIGHB )
		{
			digType = "DIGHB";
			digPN = "974-XXXX";
		}
		else
		{
			digType = "DIGHSB";
			digPN = "974-1004";
			DIGHSBsAreCalibrated = true;
		}

		const int maxNumDigSlots = RFDIAG.GetNumDIGs();  // DIGHSB<=4(2 per slot) DIGHB<=2(4 per slot)
        for( int digSlotIndex = 0; digSlotIndex<maxNumDigSlots; digSlotIndex++)
        {   
            // Skip empty slots
            if(TaskTrace) cout << "\tRFDIAG.GetDIGSlot(" << digSlotIndex << ")" <<endl;
			IntS  digTesterBusSlot = RFDIAG.GetDIGSlot( digSlotIndex ); // x-series DIGHSB slots {12,11,21,13};
            if(TaskTrace) cout << "\tdigTesterBusSlot = " << digTesterBusSlot << endl;
			if ( digTesterBusSlot < 0 )
			{
				continue;
			}

            // Identify slots with wrong instrumets
            if(TaskTrace) cout << "SYSTEMDIAG.ReadPartNumber(" << digTesterBusSlot << ")" <<endl;
            readString = SYSTEMDIAG.ReadPartNumber( digTesterBusSlot );
            readPN   = readString.Substring(0, 8); 
            if(TaskTrace) cout << digType << " Part Number from Slot Should Be " << digPN << "and is: " << readPN <<endl;

            dlogMessage = StringS("Slot ") + digTesterBusSlot +  StringS("\n");
            pDatalogger->DLogTestMessage( 1, dlogMessage );
    
            // Part Number
            if(TaskTrace) cout << "Reading DigHsb Part Number"<<endl;
            dlogMessage = StringS("\t") + digType + StringS(" Part Number     ") + SYSTEMDIAG.ReadPartNumber(digTesterBusSlot) + StringS("\n");
            pDatalogger->DLogTestMessage( 1, dlogMessage );
    
            // Serial Number
            if(TaskTrace) cout << "Reading DigHsb Serial Number"<<endl;
            dlogMessage = StringS("\t") + digType + StringS(" Serial Number   ") + SYSTEMDIAG.ReadSerialNumber(digTesterBusSlot) +StringS("\n");
            pDatalogger->DLogTestMessage( 1, dlogMessage );
    
            //Board Version
            if(TaskTrace) cout << "Reading DigHsb Board Version"<<endl;
            dlogMessage = StringS("\t") + digType + StringS(" Board Version   ") + SYSTEMDIAG.ReadBoardVersion(digTesterBusSlot) +StringS("\n");
            pDatalogger->DLogTestMessage( 1, dlogMessage );
    
            //Board Revisiom
            if(TaskTrace) cout << "Reading DigHsb BoardRevision"<<endl;
            dlogMessage = StringS("\t") + digType + StringS(" Board Revision  ") + SYSTEMDIAG.ReadBoardRevision(digTesterBusSlot) +StringS("\n");
            pDatalogger->DLogTestMessage( 1, dlogMessage );

            //FPGA Revisiom
			if( TaskTrace ) cout << "Reading DigHsb FPGA Revision"<<endl;
			LTXC::Core::Instrument *dig = LTXC::Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(digTesterBusSlot);
			if(  IsDIGHB )
			{
				// DIGHB revision format is MM.NN.BB (MAJ_REV.MIN_REV.BLD_REV)
				unsigned int FPGA_Revision = dig->getModule("SEG1").getFpga("DIGHB").getDesignRev();
				IO.Print(dlogMessage, "\tDIGHB FPGA Revision   %hu.%hu.%hu", (UnsignedS)((FPGA_Revision >> 16) & 0xFF), (UnsignedS)((FPGA_Revision >> 8) & 0xFF), (UnsignedS)(FPGA_Revision & 0xFF));
				pDatalogger->DLogTestMessage( 1, dlogMessage );
			}
			else
			{
			unsigned int FPGA_Revision = dig->getModule("DIGHSB").getFpga("DIGHSB_BI").getDesignRev();
			pDatalogger->DLogTestMessage( 1, "\tDIGHSB FPGA Revision   %d\n", FPGA_Revision);
			}

			//Digitizer Calibration State
			if(  IsDIGHB )
			{
				// DIGHB does not require Calibration
			}
			else
			{
				// DIGHSB must be calibrated
			if(TaskTrace) cout << "Reading DIGHSB Calibration State"<<endl;
			StiDigHsb*          dighsbDriver = (StiDigHsb*)GetIDriverPointer(TH_SLOT_DIGHSB);
			StiDigHsbBoard*     dighsbboard  = dighsbDriver->GetBoard(digTesterBusSlot); 
			CCV_STATE  DIGHSBCalStatus = dighsbboard->GetCalibrated();
			if (DIGHSBCalStatus == CCV_PASSED)
			{
				dlogMessage = StringS("\tDIGHSB Cal State       CALIBRATED") +StringS("\n\n");
			}
			else
			{
					dlogMessage = StringS("\tDIGHSB Cal State       NOT CALIBRATED") +StringS("\n\n");
					DIGHSBsAreCalibrated = false;
			}
			pDatalogger->DLogTestMessage( 1, dlogMessage );
        }
        } // for digSlotIndex

    dlogMessage = StringS("***************************       RF Generators      ***************************\n");
    pDatalogger->DLogTestMessage( 1,dlogMessage);
    PinM rfPin;

    bool generator1 = false;
    bool generator2 = false;
    bool generator3 = false;
    bool generator4 = false;  

    for(int BrickNum = 1; BrickNum <= RFDIAG.GetNumBricks(); BrickNum++ )
    {
        BrickNum == 1 ? rfPin = GetGabPin(1) : rfPin = GetGabPin(2);
        StringS rfPinS = rfPin.GetName();

        for( UnsignedS generatorOption = 1; generatorOption <= RFDIAG.GetNumGeneratorOptions(); ++generatorOption )
        {
            if(TaskTrace) cout << "generatorOption = " << generatorOption << endl;

            // Define Setups
            if (rfPin.Valid())
            {
                RFDIAG.DefineSetup("Setup", rfPin, RF_SOURCE_CW, RF_GEN_PER_PORT, generatorOption);
                RFDIAG.ResolveSetup("Setup");
            }
            else
            {
                cout <<"Setup is not valid" <<endl;        
            }


            if( RFDIAG.GetSetupResolved())
            {
            
                RFGeneratorM1D generatorID = RFDIAG.GetGeneratorID(rfPin);
                //skip generators that were already done
                if ((generatorID[SITE_1][0] == RF_GENERATOR_1 && generator1) || (generatorID[SITE_1][0] == RF_GENERATOR_2 && generator2) || (generatorID[SITE_1][0] == RF_GENERATOR_3 && generator3)  || (generatorID[SITE_1][0] == RF_GENERATOR_4 && generator4))
                    continue;
    
                switch(generatorID[SITE_1][0] )
                {   
                    case RF_GENERATOR_1: generator1 = true;break;
                    case RF_GENERATOR_2: generator2 = true;break;
                    case RF_GENERATOR_3: generator3 = true;break;
                    case RF_GENERATOR_4: generator4 = true;break;  
                }//Switch
                
                // get generator name and model number
                RFDIAG.SendGeneratorCommand(generatorID[SITE_1][0], RF_GENERATOR_ID);
                readString = RFDIAG.ReadGeneratorResponse(generatorID[SITE_1][0]);
    
                for( commaCount = 0, crPos = 0; crPos < readString.Length() && commaCount<3; crPos++)
                {
                    if( readString[crPos] == ',') 
                    {
                        commaCount++;
                        switch( commaCount )
                        {   
                            case 1: ManuFactureString   = readString.Substring(0, crPos);  lastComma = crPos; break;
                            case 2: GeneratorTypeString = readString.Substring(lastComma+1, crPos-lastComma-1); lastComma = crPos; break;
                            case 3: GeneratorIDString   = readString.Substring(lastComma+1, crPos-lastComma-1);         
                                    GeneratorFirmWare   = readString.Substring(crPos+1, readString.Length()); break;  
                        }//Switch
                    }//if = ","
                }//if ReadString =","
        
        
                //Strip out the serial number
                for (int charcount =0; charcount < GeneratorIDString.Length(); charcount++)
                {
                    if( GeneratorIDString[charcount] == '/')
                        GeneratorSerialNumber = GeneratorIDString.Substring(charcount+1, GeneratorIDString.Length());
                }
    
                BrickNum == 1 ? rfPin = GetGabPin(1) : rfPin = GetGabPin(2);
                RF.DefineSetup("TestSetup",rfPin, RF_MEASURE);
                RF.ResolveSetup("TestSetup");  
                RFDIAG.SendGeneratorCommand(generatorID[SITE_1][0],RF_GENERATOR_OPTIONS_ID);
                StringS optString = RFDIAG.ReadGeneratorResponse (generatorID[SITE_1][0]);
    
    
                cout<< "Generator ID "<< generatorID[SITE_1][0]<< endl;
                cout<< "\tManuFacture               " <<ManuFactureString <<endl;
                cout<< "\tGenerator Type            " <<GeneratorTypeString <<endl;
                //cout<< "\tGeneratorIDString       " <<GeneratorIDString <<endl;
                cout<< "\tGenerator FirmWare        " <<GeneratorFirmWare <<endl;
                cout<< "\tGenerator Serial Number   " <<GeneratorSerialNumber <<endl;
                cout<< "\tGenerator Options         " << optString <<endl<<endl; 
            } //if resolved
        }//for generator option
    }//for Brick
        //********************************************************************************************************************************************
        //***********************************                        LO Generator                           ******************************************
        //********************************************************************************************************************************************

        //Generator options
        RFDIAG.SendGeneratorCommand(RF_GENERATOR_5, RF_GENERATOR_ID);
        readString = RFDIAG.ReadGeneratorResponse(RF_GENERATOR_5);

        //Parse the generator string
        for( commaCount = 0, crPos = 0; crPos < readString.Length() && commaCount<3; crPos++)
        {
            if( readString[crPos] == ',') 
            {
                commaCount++;
                switch( commaCount )
                {   
                    case 1: ManuFactureString   = readString.Substring(0, crPos);  lastComma = crPos; break;
                    case 2: GeneratorTypeString = readString.Substring(lastComma+1, crPos-lastComma-1); lastComma = crPos; break;
                    case 3: GeneratorIDString   = readString.Substring(lastComma+1, crPos-lastComma-1);         
                            GeneratorFirmWare   = readString.Substring(crPos+1, readString.Length()); break;  
                }//Switch
            }//if = ","
        }//for commaCount


        //parse the serial number
        for (int charcount =0; charcount < GeneratorIDString.Length(); charcount++)
        {
            if( GeneratorIDString[charcount] == '/')
                GeneratorSerialNumber = GeneratorIDString.Substring(charcount+1, GeneratorIDString.Length());
        }

        //Generator options
        rfPin = GetGabPin(1);
        RF.DefineSetup("TestSetup",rfPin, RF_MEASURE);
        RF.ResolveSetup("TestSetup");  
        RFDIAG.SendGeneratorCommand(RF_GENERATOR_5,RF_GENERATOR_OPTIONS_ID);
        StringS optString = RFDIAG.ReadGeneratorResponse (RF_GENERATOR_5);
        cout<< "Generator ID 5"<< endl;
        cout<< "\tManufacture               " <<ManuFactureString <<endl;
        cout<< "\tGenerator Type            " <<GeneratorTypeString <<endl;
        //cout<< "\tGeneratorIDString       " <<GeneratorIDString <<endl;
        cout<< "\tGenerator FirmWare        " <<GeneratorFirmWare <<endl;
        cout<< "\tGenerator Serial Number   " <<GeneratorSerialNumber <<endl;
        cout<< "\tGenerator Options         "<< optString <<endl<< endl; 


        //****************************************************************************************************************************************
        //***********************************                    SGS Kernal Version                           ************************************
        //****************************************************************************************************************************************
        // Collect the SGS Kernal information in a file and read it
        // Line1: Description string
        // Line2: Version number
        system("modinfo sgshost | grep description | sed 's/description: *//' > /tmp/SGSVersionInfo.txt");
        system("modinfo sgshost | grep description | sed 's/.*v//' >> /tmp/SGSVersionInfo.txt");

        pDatalogger->DLogTestMessage( 1, "SGS Kernal Information:" );

        bool removeTempFile = true;
        char sgsDescription[512] = "Error - No SGS Host Info Found\n";
        FILE *fp;
        fp = fopen( "/tmp/SGSVersionInfo.txt", "r");
        if( fp )
        {
            fgets( sgsDescription, 511, fp);
            fscanf( fp, "%f", &SGSKernalVersion ); // note: SGSKernalVersion value is checked in DCV setup tasks by calling RF32Base::CheckSGSKernalVersion()
            fclose(fp);
        }
        else
        {
            // datalog message that temporary file could not be opened.
            pDatalogger->DLogTestMessage( 1, "Internal Software error: Could not find or open temporary file /tmp/SGSVersionInfo.txt" );
            removeTempFile = false;
        }
        if( SGSKernalVersion<3.0 )
        {
            removeTempFile = false;
        }
        if( removeTempFile )
        {
            system("rm -f /tmp/SGSVersionInfo.txt");
        }

        dlogMessage = StringS("\t") + StringS( sgsDescription) + StringS("\n") ;
        pDatalogger->DLogTestMessage( 1, dlogMessage );

    //*********************************************************************************************************************************************
    //***********************************                        RF32 Bricks                             ******************************************
    //*********************************************************************************************************************************************
    dlogMessage = StringS("**************************           RF32 Bricks          **********************\n");
    pDatalogger->DLogTestMessage( 1,dlogMessage);
    UnsignedS CAGE = 7;         /* Default Values For Brick / Module / Cage */
    static UnsignedS Slot,Offset,Module;
    static StringS  SerialNum,PartNum,BoardVer,BoardRev ;
    

    for(UnsignedS brickIndex = 1; brickIndex <= RFDIAG.GetNumBricks(); ++brickIndex)
    {

		IntS brickTesterBusSlot = RFDIAG.GetBrickSlot( (RF_BRICK)((int)brickIndex) );
		if ( brickTesterBusSlot < 0 )
		{
			continue;					//	if the slot is not there, then don't try for it
		}

        UnsignedS PortmoduleIndex =1;
        UnsignedS MuxmoduleIndex =1;

        //*********************************************************************************************************************************************
        //***********************************                   Module Support Board                         ******************************************
        //*********************************************************************************************************************************************

        dlogMessage = StringS("RF32 Brick Number ") + brickIndex;
        pDatalogger->DLogTestMessage( 1, dlogMessage );

        // Part Number
        dlogMessage = StringS("\tBrick Part Number ") + SYSTEMDIAG.ReadPartNumber(brickTesterBusSlot) +StringS("\n");
        pDatalogger->DLogTestMessage( 1, dlogMessage );

        // Serial Number
        dlogMessage = StringS("\tBrick Serial Number ") + SYSTEMDIAG.ReadSerialNumber(brickTesterBusSlot) +StringS("\n");
        pDatalogger->DLogTestMessage( 1, dlogMessage );

        //Board Version
        dlogMessage = StringS("\tBrick Version ") + SYSTEMDIAG.ReadBoardVersion(brickTesterBusSlot) +StringS("\n");
        pDatalogger->DLogTestMessage( 1, dlogMessage );

        //Board Revisiom
        dlogMessage = StringS("\tBrick Revision ") + SYSTEMDIAG.ReadBoardRevision(brickTesterBusSlot) +StringS("\n");
        pDatalogger->DLogTestMessage( 1, dlogMessage );

        // FPGA Revisiom
        dlogMessage = StringS("\tModule Controller FPGA Revision ") + RFDIAG.GetFPGARevision(brickIndex) +StringS("\n\n");
        pDatalogger->DLogTestMessage( 1, dlogMessage );


        //**********************************************************************************************************************************************
        //***********************************                        Modules                              **********************************************
        //**********************************************************************************************************************************************

        for(UnsignedS moduleIndex = 1; moduleIndex <= 7 ;++moduleIndex)
        {  

			IntS brickTesterBusSlot = RFDIAG.GetBrickSlot( (RF_BRICK)((int)brickIndex) );

            if (moduleIndex == 2 || moduleIndex == 3 || moduleIndex == 5 || moduleIndex == 6 )  //port module
            {

                Offset = 0x10 + moduleIndex;
                dlogMessage = StringS("\tPort Module ") + PortmoduleIndex +StringS(" Serial Number  ") + SYSTEMDIAG.ReadSerialNumber( brickTesterBusSlot, Offset) +StringS("\n");
                pDatalogger->DLogTestMessage( 1, dlogMessage );
                dlogMessage = StringS("\tPort Module ") + PortmoduleIndex +StringS(" Part Number    ") +  SYSTEMDIAG.ReadPartNumber( brickTesterBusSlot, Offset) +StringS("\n");
                pDatalogger->DLogTestMessage( 1, dlogMessage );
                dlogMessage = StringS("\tPort Module ") + PortmoduleIndex +StringS(" Board Version  ") + SYSTEMDIAG.ReadBoardVersion( brickTesterBusSlot, Offset) +StringS("\n");
                pDatalogger->DLogTestMessage( 1, dlogMessage );
                dlogMessage = StringS("\tPort Module ") + PortmoduleIndex +StringS(" Board Revsion  ") + SYSTEMDIAG.ReadBoardRevision( brickTesterBusSlot, Offset)+StringS("\n");
                pDatalogger->DLogTestMessage( 1, dlogMessage );
                dlogMessage = StringS("\tPort Module ") + PortmoduleIndex +StringS(" CPLD Revision  ") + RFDIAG.GetPortCPLDRevision( brickIndex,PortmoduleIndex)+StringS("\n\n");
                pDatalogger->DLogTestMessage( 1, dlogMessage );
                ++PortmoduleIndex;
            }
            else  //mux module
            {
                Offset = 0x10 + moduleIndex;
                dlogMessage = StringS("\tMux Module ") + MuxmoduleIndex +StringS(" Serial Number  ") + SYSTEMDIAG.ReadSerialNumber( brickTesterBusSlot, Offset) +StringS("\n");
                pDatalogger->DLogTestMessage( 1, dlogMessage );
                dlogMessage = StringS("\tMux Module ") + MuxmoduleIndex +StringS(" Part Number    ") +  SYSTEMDIAG.ReadPartNumber( brickTesterBusSlot, Offset) +StringS("\n");
                pDatalogger->DLogTestMessage( 1, dlogMessage );
                dlogMessage = StringS("\tMux Module ") + MuxmoduleIndex +StringS(" Board Version  ") + SYSTEMDIAG.ReadBoardVersion( brickTesterBusSlot, Offset) +StringS("\n");
                pDatalogger->DLogTestMessage( 1, dlogMessage );
                dlogMessage = StringS("\tMux Module ") + MuxmoduleIndex +StringS(" Board Revision ") + SYSTEMDIAG.ReadBoardRevision( brickTesterBusSlot, Offset)+StringS("\n");
                pDatalogger->DLogTestMessage( 1, dlogMessage );
                dlogMessage = StringS("\tMux Module ") + MuxmoduleIndex +StringS(" CPLD Revision  ") + RFDIAG.GetMuxCPLDRevision( brickIndex,MuxmoduleIndex)+StringS("\n\n");
                pDatalogger->DLogTestMessage( 1, dlogMessage );
                ++MuxmoduleIndex;
            }
        }
    }//For Brick

    dlogMessage = StringS("********************************************************************************\n\n");
    pDatalogger->DLogTestMessage( 1,dlogMessage);


}//end of X_Series_Inventory

//--------------------------------------------------------------------------------------------------------
void RF32Base::ResetMuxesAndPorts()
{
	if( TaskTrace ) cout << "Executing -> " << "RF32Base::ResetMuxesAndPorts " << endl;

    for( UnsignedS brickNum = 1; brickNum <= RFDIAG.GetNumBricks(); ++brickNum)
    {
        // ResetMuxMod - Resets the entire mux. Input is set to isolation. All dsas are set to 31.75dBm. All ports are terminated. A full FPGA reset is issued and the 10V power supplyu is enabled.
        RFDIAG.ResetMux( brickNum,1);
        RFDIAG.ResetMux( brickNum,2);
        RFDIAG.ResetMux( brickNum,3);
        // Mux Isolation - tpham suggests this - not sure this is necessary since it should be done in ResetMux
        BoolS1D termMux(4,true);
        RFDIAG.SetMuxOutputTerminated( brickNum, 1, termMux);  // terminate the source mux on all ports to avoid isolation problems
        RFDIAG.SetMuxOutputTerminated( brickNum, 2, termMux);  // terminate the source mux on all ports to avoid isolation problems
        RFDIAG.SetMuxOutputTerminated( brickNum, 3, termMux);  // terminate the LO mux on all ports to avoid isolation problems        
        // Reset PortMod - Sets up the port to a known state (port terminated, bypass amplifiers, discriminators, diplexers and filters)
        RFDIAG.ResetPort( brickNum,1);
        RFDIAG.ResetPort( brickNum,2);
        RFDIAG.ResetPort( brickNum,3);
        RFDIAG.ResetPort( brickNum,4);
        // Reset MSB - Disconnects all the output ports of the IF matrix by mux output # (1-4)
        RFDIAG.DisconnectIFMatrixOutput( brickNum,1);
        RFDIAG.DisconnectIFMatrixOutput( brickNum,2);
        RFDIAG.DisconnectIFMatrixOutput( brickNum,3);
        RFDIAG.DisconnectIFMatrixOutput( brickNum,4);
    }
    if(!using_sim) TIME.Wait(2e-3);
} // ResetMuxesAndPorts()

//--------------------------------------------------------------------------------------------------------
bool RF32Base::ConfigureCalObject( RF32_DIAG_TYPE diagType) 
{
// TODO: UPATED LOGIC WITH LATEST USE CASE !!!

	if( TaskTrace ) cout << "Executing -> " << "RF32Base::ConfigureCalObject " << endl;

	bool configStatus = false;
	bool resumeStatus = false;


	// Configure the Cal Object based on UserCalMode and EngineeringCalMode
	if( TaskTrace ) cout << "GetTaskConfiguredPins" << endl;
	const utl_IPinML taskConfigIPinML = GetTaskConfiguredPins();// Get all pins that match the Hardware Type Attribute in Task Description
	PinML taskConfigPinML; 
	GetPinMLFromIPinML(taskConfigIPinML, taskConfigPinML );
	if( TaskTrace )cout << "taskConfigPinML = " <<  taskConfigPinML << endl;

  // TODO: Remove SetupCalObject feature. In SMC+ on phoenix, taskConfigPinML=UTL_VOID and SetupCalObject crashes - as of 9/14/2011
  if( taskConfigPinML == UTL_VOID )
    throw TaskIncompleteException( "GetPinMLFromIPinML(taskConfigIPinML, taskConfigPinML ) returned taskConfigPinML = UTL_VOID" ); 

	BoolS resumeIsAvailable = pRF32CalObj->IsResumeAvailable(); // false until implemented

	// Determine UserCalMode based on ForceFullCal and ResumeCal Global Options
    if( diagType==RF32_DIAG_TYPE_CAL )
    {
        if( ResumeCal==true && resumeIsAvailable==true )
        {
            UserCalMode = RF_CALIBRATION_RESUME_CAL;
            UserCalModeString = "RESUME";
        }
        else
        {
            if( ForceFullCal == true )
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
	if( TaskTrace ) cout << "UserCalMode = " << UserCalModeString <<  endl;

	if( TaskTrace ) cout << "SetupCalObject" << endl;
	resumeStatus = pRF32CalObj->SetupCalObject( UserCalMode, taskConfigPinML, UseServiceFFF, UseDefaultFFF);  
    if( TaskTrace ) cout << "resumeStatus = " << resumeStatus <<  endl;
	// TODO: UserCalMode, taskConfigPinML, calFactorType Arguments not handled yet by calobject.
	// TODO: ResumeCal not handled yet by calobject

	if( UserCalMode==RF_CALIBRATION_RESUME_CAL && resumeStatus==false)
		throw TaskIncompleteException( "Setup Cal Object can not Resume." ); 

	configStatus = taskConfigPinML.ValidGroup(); 
	if( TaskTrace ) cout << ", taskConfigPinML.ValidGroup() = " << taskConfigPinML.ValidGroup()<< endl
						 << ", taskConfigPinML = " << taskConfigPinML << endl;
	if( configStatus==false )
		throw TaskIncompleteException( "Setup Cal Object returned an Invalid Port Group" ); 


	// Determine EngineeringCalMode based on DoSerialMeasure characterization parameter
	if( DoSerialMeasure == true )	
	{
		EngineeringCalMode = RF_ENG_CAL_SERIAL;
		EngineeringCalModeString = "SERIAL";
	}
	else
	{
		EngineeringCalMode = RF_ENG_CAL_PARALLEL;
		EngineeringCalModeString = "PARALLEL";
	}
	if( TaskTrace ) cout << "EngineeringCalMode = " << EngineeringCalModeString <<  endl;

	if( TaskTrace ) cout << "LoadEngineeringCalMode" << endl;
	pRF32CalObj->LoadEngineeringCalMode( EngineeringCalMode );	 // SERIAL or PARALLEL

	return( configStatus );
} // ConfigureCalObject()

//--------------------------------------------------------------------------------------------------------
fffMap MapFFFToOnePortPerModule(fffMap origMap)
{
	bool mapFFFTrace = false;
	if( mapFFFTrace ) cout << "Executing -> " << "RF32Base::MapFFFToOnePortPerModule " << endl;

    doubleSet origFreqList, newFreqList;
    fffMapIter mapIter;
    doubleSet portFreqSets[8] ;  //used to filter out duplicate frequencies
    for (mapIter = origMap.begin(); mapIter != origMap.end();mapIter++){

		unsigned short portNum = (*mapIter).first.first; //the first element is the port number
        origFreqList = (*mapIter).second; //the second element is the port Frequency List
		if( mapFFFTrace )	cout<<" portNum= " << (*mapIter).first.first << ", mapIter.second " << endl ;

        //keep track of the frequencies for the port associated with this module
        doubleSet::iterator origFreqListIter;            
        //iterate through the map and populate the sets corresponding to each port module.  Sets do not allow duplicates
		switch( portNum )
		{  
		case 1:
		case 9:
		case 17:           
		case 25:
			{	 //loop through all the frequencies for this port and add it to the set
				for(origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++)
				{
					if( mapFFFTrace )	cout << "Adding " <<  *origFreqListIter << "to set 0" << endl ;          
					portFreqSets[0].insert(*origFreqListIter);
				}
				break;
			}
		case 2:
		case 10:
		case 18:           
		case 26:
			{	 //loop through all the frequencies for this port and add it to the set
				for(origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++)
				{
					if( mapFFFTrace )	cout << "Adding " <<  *origFreqListIter << "to set 1" << endl ;          
					portFreqSets[1].insert(*origFreqListIter);
				}
				break;
			}
		case 3:          
		case 11:            
		case 19:           
		case 27:
			{	//loop through all the frequencies for this port and add it to the set
				for(origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++)
				{
					if( mapFFFTrace )	cout << "Adding " <<  *origFreqListIter << "to set 2" << endl ;            
					portFreqSets[2].insert(*origFreqListIter);
				}
				break;
			}  
		case 4:          
		case 12:            
		case 20:           
		case 28:
			{	//loop through all the frequencies for this port and add it to the set
				for(origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++)
				{
					if( mapFFFTrace )	cout << "Adding " <<  *origFreqListIter << "to set 3" << endl ;            
					portFreqSets[3].insert(*origFreqListIter);
				}
				break;
			}  
		case 5: 
		case 13:            
		case 21:            
		case 29: 
			{	//loop through all the frequencies for this port and add it to the set
				for(origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++)
				{
					if( mapFFFTrace )	cout << "Adding " <<  *origFreqListIter << "to set 4" << endl ;              
					portFreqSets[4].insert(*origFreqListIter);
				}
				break;
			}            
		case 6: 
		case 14:            
		case 22:            
		case 30: 
			{	//loop through all the frequencies for this port and add it to the set
				for(origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++)
				{
					if( mapFFFTrace )	cout << "Adding " <<  *origFreqListIter << "to set 5" << endl ;              
					portFreqSets[5].insert(*origFreqListIter);
				}
				break;
			}            
		case 7:            
		case 15:            
		case 23: 
		case 31:
			{	//loop through all the frequencies for this port and add it to the set
				for(origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++)
				{
					if( mapFFFTrace )	cout << "Adding " <<  *origFreqListIter << "to set 6" << endl ;            
					portFreqSets[6].insert(*origFreqListIter); 
				}
				break;
			}    
		case 8:            
		case 16:            
		case 24: 
		case 32:
			{	//loop through all the frequencies for this port and add it to the set
				for(origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++)
				{
					if( mapFFFTrace )	cout << "Adding " <<  *origFreqListIter << "to set 7" << endl ;            
					portFreqSets[7].insert(*origFreqListIter); 
				}
				break;
			}    
		default:
			if( mapFFFTrace )	cout << " failure" << endl;
			// do nothing
		}//switch
    }//mapiter
    // now all the sets are loaded with the frequencies we can create an fffmap to pass back to the calObj
    fffMap newMap;
    
    for( int i = 1; i <= 8; i++)
    {
        doubleSet::iterator portFreqSetIter;
        newFreqList.clear();
        for( portFreqSetIter=portFreqSets[i-1].begin(); portFreqSetIter!=portFreqSets[i-1].end(); portFreqSetIter++)
            newFreqList.insert(*portFreqSetIter);
        if(!newFreqList.empty())
            newMap[pair<int,int>(i,0)] = newFreqList;//ports 1-8 correspond to the first port on each of the port modules
    }
    return newMap;
} // end MapFFFToOnePortPerModule
//--------------------------------------------------------------------------------------------------------
fffMap MapFFFToOnePortPerModuleLessThan100MHz(fffMap origMap)
{
     bool mapFFFTrace = false;
	if( mapFFFTrace ) cout << "Executing -> " << "RF32Base::MapFFFToOnePortPerModuleLessThan100MHz " << endl;

    fffMap newMap = MapFFFToOnePortPerModuleWithRestrictionsBelow6GHz( origMap, RF_CAL_FREQUENCY_LESS_THAN_100MHZ );

    return newMap;
} // end MapFFFToOnePortPerModuleLessThan100MHz

//--------------------------------------------------------------------------------------------------------
fffMap MapFFFToOnePortPerModuleGreaterThanOrEqual100MHzBelow6GHz(fffMap origMap)
{
  bool mapFFFTrace = false;
	if( mapFFFTrace ) cout << "Executing -> " << "RF32Base::MapFFFToOnePortPerModuleGreaterThanOrEqual100MHzBelow6GHz " << endl;

    fffMap newMap = MapFFFToOnePortPerModuleWithRestrictionsBelow6GHz( origMap, RF_CAL_FREQUENCY_GREATER_THAN_OR_EQUAL_100MHZ );
    return newMap;
} // end MapFFFToOnePortPerModuleGreaterThanOrEqual100MHzBelow6GHz


//--------------------------------------------------------------------------------------------------------
fffMap MapFFFToOnePortPerModuleWithRestrictionsBelow6GHz(fffMap origMap, RF_CAL_FREQUENCY_RESTRICTION restriction)
{
	bool mapFFFTrace = false;
	if( mapFFFTrace ) cout << "Executing -> " << "RF32Base::OnePortPerModuleWithRestriction " << endl;

    doubleSet origFreqList, newFreqList;
    fffMapIter mapIter;
    doubleSet portFreqSets[8] ;  //used to filter out duplicate frequencies
    for (mapIter = origMap.begin(); mapIter != origMap.end();mapIter++){

		unsigned short portNum = (*mapIter).first.first; //the first element is the port number
        origFreqList = (*mapIter).second; //the second element is the port Frequency List
		if( mapFFFTrace )	cout<<" portNum= " << (*mapIter).first.first << ", mapIter.second " << endl ;

        //keep track of the frequencies for the port associated with this module
        doubleSet::iterator origFreqListIter; 

        if( restriction==RF_CAL_FREQUENCY_LESS_THAN_100MHZ)
        {
            // remove greater than or equal to 100MHz 
            for (origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end();origFreqListIter++)
              if ( *origFreqListIter >= 100e6   )
                origFreqList.erase(*origFreqListIter);
        }
        else if( restriction==RF_CAL_FREQUENCY_GREATER_THAN_OR_EQUAL_100MHZ  )
        {
            // remove above 100MHz
            for (origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end();origFreqListIter++)
              if ( *origFreqListIter < 100e6  || *origFreqListIter > 6e9)
                origFreqList.erase(*origFreqListIter);
        }
        else // ( restriction==RF_CAL_FREQUENCY_RESTRICTION_LAST  )
        {
            // remove above 6GHz
            for (origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end();origFreqListIter++)
              if ( (*origFreqListIter > 6e9)  && (gRF32LimitFocusedFrequenciesTo6GHz==true)  )
                origFreqList.erase(*origFreqListIter);
        }

        //iterate through the map and populate the sets corresponding to each port module.  Sets do not allow duplicates
		switch( portNum )
		{  
		case 1:
		case 9:
		case 17:           
		case 25:
			{	 //loop through all the frequencies for this port and add it to the set
				for(origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++)
				{
                    if( mapFFFTrace )   cout << "Adding " <<  *origFreqListIter << "to set 0" << endl ;
                        portFreqSets[0].insert(*origFreqListIter);
				}
				break;
			}
		case 2:
		case 10:
		case 18:           
		case 26:
			{	 //loop through all the frequencies for this port and add it to the set
				for(origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++)
				{
                    if( mapFFFTrace )	cout << "Adding " <<  *origFreqListIter << "to set 1" << endl ;          
                    portFreqSets[1].insert(*origFreqListIter);
            }
				break;
			}
		case 3:          
		case 11:            
		case 19:           
		case 27:
			{	//loop through all the frequencies for this port and add it to the set
				for(origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++)
				{
                    if( mapFFFTrace )	cout << "Adding " <<  *origFreqListIter << "to set 2" << endl ;            
                    portFreqSets[2].insert(*origFreqListIter);
				}
				break;
			}  
		case 4:          
		case 12:            
		case 20:           
		case 28:
			{	//loop through all the frequencies for this port and add it to the set
				for(origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++)
				{
                    if( mapFFFTrace )	cout << "Adding " <<  *origFreqListIter << "to set 3" << endl ;            
                    portFreqSets[3].insert(*origFreqListIter);
				}
				break;
			}  
		case 5: 
		case 13:            
		case 21:            
		case 29: 
			{	//loop through all the frequencies for this port and add it to the set
				for(origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++)
				{
                    if( mapFFFTrace )	cout << "Adding " <<  *origFreqListIter << "to set 4" << endl ;              
                    portFreqSets[4].insert(*origFreqListIter);
				}
				break;
			}            
		case 6: 
		case 14:            
		case 22:            
		case 30: 
			{	//loop through all the frequencies for this port and add it to the set
				for(origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++)
				{
                    if( mapFFFTrace )	cout << "Adding " <<  *origFreqListIter << "to set 5" << endl ;              
                    portFreqSets[5].insert(*origFreqListIter);
				}
				break;
			}            
		case 7:            
		case 15:            
		case 23: 
		case 31:
			{	//loop through all the frequencies for this port and add it to the set
				for(origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++)
				{
    					if( mapFFFTrace )	cout << "Adding " <<  *origFreqListIter << "to set 6" << endl ;            
    					portFreqSets[6].insert(*origFreqListIter); 
				}
				break;
			}    
		case 8:            
		case 16:            
		case 24: 
		case 32:
			{	//loop through all the frequencies for this port and add it to the set
				for(origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++)
				{
                    if( mapFFFTrace )	cout << "Adding " <<  *origFreqListIter << "to set 7" << endl ;            
                    portFreqSets[7].insert(*origFreqListIter); 
				}
				break;
			}    
		default:
			if( mapFFFTrace )	cout << " failure" << endl;
			// do nothing
		}//switch
    }//mapiter
    // now all the sets are loaded with the frequencies we can create an fffmap to pass back to the calObj
    fffMap newMap;
    
    for( int i = 1; i <= 8; i++)
    {
        doubleSet::iterator portFreqSetIter;
        newFreqList.clear();
        for( portFreqSetIter=portFreqSets[i-1].begin(); portFreqSetIter!=portFreqSets[i-1].end(); portFreqSetIter++)
            newFreqList.insert(*portFreqSetIter);
        if(!newFreqList.empty())
            newMap[pair<int,int>(i,0)] = newFreqList;//ports 1-8 correspond to the first port on each of the port modules
    }
    return newMap;
} // end OnePortPerModuleWithRestriction


//--------------------------------------------------------------------------------------------------------
fffMap MapFFFForScaSrcStage0(fffMap origMap) // Map all the odd Brick's freqs to Port1,  all the even Brick's freqs to Port2
{
    //bool mapFFFTrace = false;
    bool mapFFFTrace = false;
    if( mapFFFTrace ) cout << "Executing -> " << "RF32Base::PlotFloatS2DArray " << endl;
    if( mapFFFTrace ) cout << "gRF32LimitFocusedFrequenciesTo6GHz = " << gRF32LimitFocusedFrequenciesTo6GHz << endl;

    doubleSet portFreqList, newFreqList;
    fffMapIter mapIter;
    doubleSet portFreqSets[2] ;  //used to filter out duplicate frequencies
    for (mapIter = origMap.begin(); mapIter != origMap.end();mapIter++){

		unsigned short portNum = (*mapIter).first.first; //the first element is the port number
        portFreqList = (*mapIter).second; //the second element is the port Frequency List
		if( mapFFFTrace )	cout<<" portNum= " << (*mapIter).first.first << ", mapIter.second " << endl ;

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
			{	 //loop through all the frequencies for this port and add it to the set
				for(portFreqListIter = portFreqList.begin(); portFreqListIter != portFreqList.end(); portFreqListIter++)
				{
                    // insert frequencies less than or equal to 6GHz
                    if ( *portFreqListIter <= 6.0e9  || gRF32LimitFocusedFrequenciesTo6GHz==false )
    				{
    					if( mapFFFTrace )	cout << "Adding " <<  *portFreqListIter << "to set 0" << endl ;          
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
			{	 //loop through all the frequencies for this port and add it to the set
				for(portFreqListIter = portFreqList.begin(); portFreqListIter != portFreqList.end(); portFreqListIter++)
				{
                    // insert frequencies less than or equal to 6GHz
                    if ( *portFreqListIter <= 6.0e9 || gRF32LimitFocusedFrequenciesTo6GHz==false )
				{
					if( mapFFFTrace )	cout << "Adding " <<  *portFreqListIter << "to set 1" << endl ;          
					portFreqSets[1].insert(*portFreqListIter);
				}
				}
				break;
			}
		default:
			if( mapFFFTrace )	cout << " failure" << endl;
			// do nothing
		}//switch
    }//mapiter
    // now all the sets are loaded with the frequencies we can create an fffmap to pass back to the calObj
    fffMap newMap;
    
    for( int i = 1; i <= 2; i++)
    {
        doubleSet::iterator portFreqSetIter;
        newFreqList.clear();
        for( portFreqSetIter=portFreqSets[i % 2].begin(); portFreqSetIter!=portFreqSets[i % 2].end(); portFreqSetIter++)
            newFreqList.insert(*portFreqSetIter);
        if(!newFreqList.empty())
            newMap[pair<int,int>(i,0)] = newFreqList;
    }
    return newMap;
} // end MapFFFToOnePortPerModule



//--------------------------------------------------------------------------------------------------------
//Remove all frequencies greater than 6GMhz
fffMap MapFFFRemoveAbove6GHz(fffMap origMap)
{
    bool mapFFFTrace = false;
    if( mapFFFTrace ) cout << "Executing -> " << "MapFFFRemoveAbove6GHz " << endl;

    doubleSet* pOrigFreqList;
    fffMapIter mapIter;

    for (mapIter = origMap.begin(); mapIter != origMap.end();mapIter++)
    {
        unsigned short portNum = (*mapIter).first.first; //the first element is the port number
        pOrigFreqList = &(*mapIter).second; //the second element is the port Frequency List
        doubleSet::iterator myFreqIter;
        for (myFreqIter = pOrigFreqList->begin(); myFreqIter != pOrigFreqList->end();myFreqIter++)
        {
        
          if( mapFFFTrace ) cout << "Frequency iterator Freq" "<< *myFreqIter "<<endl;
          if( (*myFreqIter>6e9) && (gRF32LimitFocusedFrequenciesTo6GHz==true) )
          {
              
            if( mapFFFTrace )cout << "Removing Frequency "<< *myFreqIter <<endl;
            pOrigFreqList->erase(*myFreqIter);
          }
        }
    }//mapiter

    return origMap;
} // end MapFFFRemoveAbove6GHz


//--------------------------------------------------------------------------------------------------------
//Remove all frequencies less than  6Ghz
//Remove all frequencies greater thanm 8Ghz
fffMap MapFFFRemoveBelow6GHz_CombineAllFreqsSinglePin(fffMap origMap)  // TODO: This looks the same as MapFFFRemoveBelow6GHzAbove8Ghz()
{
    bool mapFFFTrace = false;
    if( mapFFFTrace ) cout << "Executing -> " << "MapFFFRemoveBelow6GHz_CombineAllFreqsSinglePin " << endl;

    doubleSet* pOrigFreqList;
    fffMapIter mapIter;

    for (mapIter = origMap.begin(); mapIter != origMap.end();mapIter++)
    {
        unsigned short portNum = (*mapIter).first.first; //the first element is the port number
        pOrigFreqList = &(*mapIter).second; //the second element is the port Frequency List

        doubleSet::iterator myFreqIter;
        for (myFreqIter = pOrigFreqList->begin(); myFreqIter != pOrigFreqList->end();myFreqIter++)
          if (*myFreqIter <= 6e9 || *myFreqIter > 8e9)
            pOrigFreqList->erase(*myFreqIter);
    }//mapiter

    return origMap;
} // end MapFFFRemoveBelow6GHz_CombineAllFreqsSinglePin


//--------------------------------------------------------------------------------------------------------
//Remove all frequencies less than 100MHzGhz
//Remove all frequencies greater than 6Ghz
fffMap MapFFFRemoveBelow100MHzAbove6GHz(fffMap origMap)
{

    bool mapFFFTrace = false;
    if( mapFFFTrace ) cout << "Executing -> " << "MapFFFRemoveBelow10MHzAbove6GHz " << endl;

    doubleSet* pOrigFreqList;
    fffMapIter mapIter;


    for (mapIter = origMap.begin(); mapIter != origMap.end();mapIter++)
    {
        unsigned short portNum = (*mapIter).first.first; //the first element is the port number
        pOrigFreqList = &(*mapIter).second; //the second element is the port Frequency List
        doubleSet::iterator myFreqIter;
        for (myFreqIter = pOrigFreqList->begin(); myFreqIter != pOrigFreqList->end();myFreqIter++)

          if ( (*myFreqIter < 100e6) || ( (*myFreqIter>6e9) && (gRF32LimitFocusedFrequenciesTo6GHz==true) ) )
            pOrigFreqList->erase(*myFreqIter);
    }//mapiter

    return origMap;
} // end MapFFFRemoveBelow100MHzAbove6GHz


//--------------------------------------------------------------------------------------------------------
//Remove all frequencies less than 300MHzGhz
//Remove all frequencies greater than 6Ghz
fffMap MapFFFRemoveBelow300MHzAbove6GHz(fffMap origMap)
{

    bool mapFFFTrace = false;
    if( mapFFFTrace ) cout << "Executing -> " << "MapFFFRemoveBelow10MHzAbove6GHz " << endl;

    doubleSet* pOrigFreqList;
    fffMapIter mapIter;


    for (mapIter = origMap.begin(); mapIter != origMap.end();mapIter++)
    {
        unsigned short portNum = (*mapIter).first.first; //the first element is the port number
        pOrigFreqList = &(*mapIter).second; //the second element is the port Frequency List
        doubleSet::iterator myFreqIter;
        for (myFreqIter = pOrigFreqList->begin(); myFreqIter != pOrigFreqList->end();myFreqIter++)

          if ( (*myFreqIter < 300e6) || ( (*myFreqIter>6e9) && (gRF32LimitFocusedFrequenciesTo6GHz==true) ) )
            pOrigFreqList->erase(*myFreqIter);
    }//mapiter

    return origMap;
} // end MapFFFRemoveBelow100MHzAbove6GHz


//--------------------------------------------------------------------------------------------------------
//Remove all frequencies greater than or equal to  100Mhz
fffMap MapFFFRemoveAbove100MHz(fffMap origMap)
{

    bool mapFFFTrace = false;
    if( mapFFFTrace ) cout << "Executing -> " << "MapFFFRemoveAbove100MHz " << endl;

    doubleSet* pOrigFreqList;
    fffMapIter mapIter;

    for (mapIter = origMap.begin(); mapIter != origMap.end();mapIter++)
    {
        unsigned short portNum = (*mapIter).first.first; //the first element is the port number
        pOrigFreqList = &(*mapIter).second; //the second element is the port Frequency List
        if( mapFFFTrace ) cout << "portNum = " << portNum << ", Frequencies = " ; 
        doubleSet::iterator myFreqIter;
        for (myFreqIter = pOrigFreqList->begin(); myFreqIter != pOrigFreqList->end();myFreqIter++)
        {
            if( mapFFFTrace ) cout << *myFreqIter;
            if ( *myFreqIter >= 100e6 )
            {
                if( mapFFFTrace ) cout << "Erase";
                pOrigFreqList->erase(*myFreqIter);
            }
            if( mapFFFTrace ) cout <<  ", ";
        }
        if( mapFFFTrace ) cout << endl;
    }//mapiter

    return origMap;
} // end MapFFFRemoveAbove100MHz

//--------------------------------------------------------------------------------------------------------
bool RF32Base::DownConvert_Connect( PinML& trigOutPins)
{
	if( TaskTrace ) cout << "RF32Base::DownConvert_Connect( " << trigOutPins << " );" << endl;

	DownConvertTrigOutPins = trigOutPins;

    RFDIAG.ConnectTrigger( DownConvertTrigOutPins);
	if( TaskTrace ) cout << "\tDownConvertTrigOutPins = " << DownConvertTrigOutPins << endl;

	return( true );
} // DownConvert_Connect


//--------------------------------------------------------------------------------------------------------
bool RF32Base::DownConvert_SetupForLooping( RF_RCV_PATH msrPath, PinML& msrPorts, UnsignedS& numLoops, UnsignedS capturesPerLoop, FloatS& ifFreq, FloatS& sampleFreq, UnsignedS& numUtps, unsigned int ddcCaptureSize, BoolS syncDDC, BoolS utpSync, BoolS isSwept )
{
	if( TaskTrace ) cout << "RF32Base::DownConvert_SetupForLooping( " << msrPath << ", " << msrPorts << ", " << numLoops << ", " << capturesPerLoop << ", " << ifFreq << ", " << sampleFreq << ","  << numUtps <<" );" << endl;

	DownConvertMsrPath = msrPath;
	DownConvertMsrPorts = msrPorts;
	DownConvertNumLoops = numLoops;

	// Override values using values that are not 0
	if( Override_DownConvertIfFreq>0.0 )
		DownConvertIfFreq=Override_DownConvertIfFreq;
	else
	DownConvertIfFreq = ifFreq;

	if( Override_DownConvertSampleFreq>0.0)
		DownConvertSampleFreq=Override_DownConvertSampleFreq;
	else
	DownConvertSampleFreq = sampleFreq;

	if( Override_DownConvertNumUtps>0)
		DownConvertNumUtps=Override_DownConvertNumUtps;
	else
	DownConvertNumUtps = numUtps; 

	if( Override_DownConvertCapturesPerLoop>0)
		DownConvertCapturesPerLoop=Override_DownConvertCapturesPerLoop;
	else
		DownConvertCapturesPerLoop=capturesPerLoop;

    if( Override_DownConvertCaptureSize>0)
        ddcCaptureSize=Override_DownConvertCaptureSize;

	if( ExpandedDatalog ) 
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
	DownConvertCaptureTime = ((double)(downConvertCaptureSize*DownConvertNumUtps)/DownConvertSampleFreq); // Acquisition time of numUtps times
	DownConvertUtpTime = ((double)(downConvertCaptureSize)/DownConvertSampleFreq);  // Acquistion time of one UTP
	DownConvertNumCaptures = DownConvertCapturesPerLoop*DownConvertNumLoops; // number of digitizer loops required.  loop counter for digitizer
	DownConvertDigM = (int)(downConvertCaptureSize*DownConvertIfFreq/digitizerSampleRate); // num cycles per UTP
	DownConvertDigN = downConvertCaptureSize*complexDataMultiplier; // number of physical samples in memory to read back for one UTP
	DownConvertNumMsrPorts =  msrPorts.GetNumPins();
	FloatS digitizerIfFreq=DownConvertIfFreq;
	if( TaskTrace ) 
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
      if( isSwept )
      {
          // Dummy RFDIAG.SetMeasureUser not needed for swept
      }
      else
  {
      if( TaskTrace ) cout << "\tDummy RFDIAG.SetMeasureUser( " << DownConvertMsrPorts << "," << DownConvertMsrPath << ", RF_INCIDENT," << 0.0 << "," << 100e6 << "," << DownConvertIfFreq << ", RF_FILTER_BAND_PASS, 1.0e6, 1.0e6);" << endl;
          RFDIAG.SetMeasureUser(DownConvertMsrPorts, DownConvertMsrPath, RF_INCIDENT, 0.0, 100e6, -DownConvertIfFreq, RF_FILTER_BAND_PASS, 1.0e6, 1.0e6);
      }
  }
  else  // scalar
  {
      if( TaskTrace ) cout << "\tDummy RFDIAG.SetMeasureUser( " << DownConvertMsrPorts << "," << DownConvertMsrPath << ", RF_SCALAR," << 0.0 << "," << 10e6 << "," << DownConvertIfFreq << ", RF_FILTER_BAND_PASS, 1.0e6, 7.0e6, RF_IF_PATH_THRU);" << endl;
      RFDIAG.SetMeasureUser(DownConvertMsrPorts, DownConvertMsrPath, RF_SCALAR, 0.0, 10e6, DownConvertLOOffset, RF_FILTER_BAND_PASS, 1.0e6, 7.0e6, RF_IF_PATH_THRU);
  }

  // 
  // setup digitizer
  //
  if( isSwept )
  {
      if( TaskTrace )cout << "\tRFDIAG.SetDigitizer( " << DownConvertMsrPorts<< ", 327.68e6, 128, " << downConvertCaptureSize << ",999.0e6, RF_HIGH_PRECISION, " << DownConvertNumUtps << ", RF_AVERAGE_UTP, " << DownConvertNumCaptures << ", false, " << digitizerIfFreq << ", RF_IF_FREQUENCY, 0.0," << syncDDC << ", " << utpSync << " );" << endl;
      //RFDIAG.SetDigitizer(DownConvertMsrPorts, /*204.8e6*//*256e6*/327.68e6, /*64*/128, downConvertCaptureSize, 999.0e6, RF_HIGH_PRECISION, DownConvertNumCaptures, DownConvertNumUtps, RF_AVERAGE_UTP, false, digitizerIfFreq, RF_IF_FREQUENCY, 0.0, syncDDC, utpSync ); // ok for scalar false,false); // need for vector true, true);
      RFDIAG.SetDigitizer(DownConvertMsrPorts, 204.8e6, 64, downConvertCaptureSize, 999.0e6, RF_HIGH_PRECISION, DownConvertNumCaptures, DownConvertNumUtps, RF_AVERAGE_UTP, false, digitizerIfFreq, RF_IF_FREQUENCY, 0.0, syncDDC, utpSync, DSP_CONVERTER_HIGH_SPEED ); // ok for scalar false,false); // need for vector true, true);
  }
  else
  {
  if( TaskTrace )cout << "\tRFDIAG.SetDigitizer( " << DownConvertMsrPorts<< ", " << digitizerSampleRate << ", UTL_VOID, " << downConvertCaptureSize << ", 50e6, RF_HIGH_PRECISION, " << DownConvertNumCaptures << ", " << DownConvertNumUtps << ", RF_AVERAGE_UTP, LowSampling=false, " << digitizerIfFreq << ", RF_IF_FREQUENCY, 0.0," << syncDDC << ", " << utpSync << " );" << endl;
      RFDIAG.SetDigitizer(DownConvertMsrPorts, digitizerSampleRate, UTL_VOID, downConvertCaptureSize, 50.0e6, RF_HIGH_PRECISION, DownConvertNumCaptures, DownConvertNumUtps, RF_AVERAGE_UTP, false, digitizerIfFreq, RF_IF_FREQUENCY, 0.0, syncDDC, utpSync, DSP_CONVERTER_AUTO ); // ok for scalar false,false); // need for vector true, true);
  }

	if( TaskTrace ) cout << "\tRF.Prepare();"  << endl;
	RF.Prepare();
  if(!using_sim) TIME.Wait(20e-3);

  if( isSwept )
  {
      // RF.StartMeasure is in frequency loop
      if( TaskTrace ) cout << "\tRF.StartMeasure("<< DownConvertMsrPorts << ");"  << endl;
          RF.StartMeasure(DownConvertMsrPorts);
  }
  else
  {
  if( TaskTrace ) cout << "\tRF.StartMeasure("<< DownConvertMsrPorts << ");"  << endl;
      RF.StartMeasure(DownConvertMsrPorts);
  }

	return( true );
} // DownConvertSetupForFreqLoop


//--------------------------------------------------------------------------------------------------------
bool RF32Base::DownConvert_ScalarTrigger( FloatS& msrLevel, FloatS& levelSettleTime, FloatS& frequency, const RFRcvPathS& rfPath  )
{
	if( TaskTrace ) cout << "RF32Base::DownConvert_ScalarTrigger( " << msrLevel << ", " << levelSettleTime << ", " << frequency << ");" << endl;

	DownConvertMsrLevel = msrLevel;
	DownConvertFreq = frequency;
	DownConvertLOOffset = DownConvertIfFreq; // IfFreq is always positive...LOOffset has a sign...for scalar measurements LOOffset is always positive.

    // if default arguments are not used
    if( rfPath != RF_RCV_PATH_UNKNOWN)
        DownConvertMsrPath = rfPath;
 
	if( TaskTrace ) cout << "\tRFDIAG.SetMeasureUser( " << DownConvertMsrPorts << "," << DownConvertMsrPath << ", RF_SCALAR," << msrLevel << "," << DownConvertFreq << "," << DownConvertIfFreq << ", RF_FILTER_BAND_PASS, 1.0e6, 7.0e6, RF_IF_PATH_THRU);" << endl;
	RFDIAG.SetMeasureUser(DownConvertMsrPorts, DownConvertMsrPath, RF_SCALAR, msrLevel, DownConvertFreq, DownConvertLOOffset, RF_FILTER_BAND_PASS, 1.0e6, 7.0e6, RF_IF_PATH_THRU);

	if( Override_DownConvertLevelSettleTime>0.0 )
    {
        if( TaskTrace ) cout << "\tTIME.Wait( Override_DownConvertLevelSettleTime=" << Override_DownConvertLevelSettleTime << ");" << endl;
        TIME.Wait( Override_DownConvertLevelSettleTime );
    }
	else
    {
        if( levelSettleTime>0.0)
        {
            if( TaskTrace ) cout << "\tTIME.Wait( levelSettleTime=" << levelSettleTime << ");" << endl;
            TIME.Wait( levelSettleTime );
        }
        else
        {
            UTL_DELAY_MANAGER::GetDelayManager()->WaitForSystem();
        }
    }


  if( TaskTrace ) cout << "\tRFDIAG.GenerateTrigger( "<< DownConvertTrigOutPins <<");" << endl;
	
    RFDIAG.GenerateTrigger(DownConvertTrigOutPins);
    ForceTrigger(DownConvertTrigOutPins);   //Force the trigger to happen now by reading a test registerin the DigHsb

	if( TaskTrace ) cout << "\tTIME.Wait( " << DownConvertCaptureTime + 2*DownConvertUtpTime << " )"  << endl;
	TIME.Wait( DownConvertCaptureTime + 2*DownConvertUtpTime );  // trigger resolution is 1utp // TODO: remove extra debug time delay

	return( true );
} // DownConvert_ScalarTrigger

//--------------------------------------------------------------------------------------------------------
bool RF32Base::DownConvert_ScalarLevelFreq( FloatS& msrLevel, FloatS& frequency )
{
	if( TaskTrace ) cout << "RF32Base::DownConvert_ScalarLevelFreq( " << msrLevel << ", " << frequency << ");" << endl;

	DownConvertMsrLevel = msrLevel;
	DownConvertFreq = frequency;
	DownConvertLOOffset = DownConvertIfFreq; // IfFreq is always positive...LOOffset has a sign...for scalar measurements LOOffset is always positive.

	if( TaskTrace ) cout << "\tRFDIAG.SetMeasureUser( " << DownConvertMsrPorts << "," << DownConvertMsrPath << ", RF_SCALAR," << msrLevel << "," << DownConvertFreq << "," << DownConvertIfFreq << ", RF_FILTER_BAND_PASS, 1.0e6, 7.0e6, RF_IF_PATH_THRU);" << endl;
	RFDIAG.SetMeasureUser(DownConvertMsrPorts, DownConvertMsrPath, RF_SCALAR, msrLevel, DownConvertFreq, DownConvertLOOffset, RF_FILTER_BAND_PASS, 1.0e6, 7.0e6, RF_IF_PATH_THRU);

	return( true );
} // DownConvert_ScalarLevelFreq

//--------------------------------------------------------------------------------------------------------
bool RF32Base::DownConvert_ScalarTrigger( FloatS& levelSettleTime )
{
	if( TaskTrace ) cout << "RF32Base::DownConvert_ScalarTrigger( " << levelSettleTime << " );" << endl;

	if( Override_DownConvertLevelSettleTime>0.0 )
    {
        if( TaskTrace ) cout << "\tTIME.Wait( Override_DownConvertLevelSettleTime=" << Override_DownConvertLevelSettleTime << ");" << endl;
        TIME.Wait( Override_DownConvertLevelSettleTime );
    }
	else
    {
        if( levelSettleTime>0.0)
        {
        if( TaskTrace ) cout << "\tTIME.Wait( levelSettleTime=" << levelSettleTime << ");" << endl;
        TIME.Wait( levelSettleTime );
        }
        else
        {
            UTL_DELAY_MANAGER::GetDelayManager()->WaitForSystem();
        }
    }

	if( TaskTrace ) cout << "\tRFDIAG.GenerateTrigger( "<< DownConvertTrigOutPins <<");" << endl;	
    RFDIAG.GenerateTrigger(DownConvertTrigOutPins);
    ForceTrigger(DownConvertTrigOutPins);   //Force the trigger to happen now by reading a test registerin the DigHsb

	if( TaskTrace ) cout << "\tTIME.Wait( DownConvertCaptureTime=" << DownConvertCaptureTime + 2*DownConvertUtpTime << " )"  << endl;
	TIME.Wait( DownConvertCaptureTime + 2*DownConvertUtpTime );  // trigger resolution is 1utp // TODO: remove extra debug time delay

	return( true );
} // DownConvert_ScalarTrigger


//--------------------------------------------------------------------------------------------------------
bool RF32Base::DownConvert_ScalarGetReadingsArray( ArrayOfFloatM1D& digitizerReadingsArray )
{
	if( TaskTrace ) cout << "RF32Base::DownConvert_ScalarGetReadingsArray( digitizerReadingsArray);" << endl;

	BoolM1D waitStatus;
	waitStatus = RF.Wait( DownConvertMsrPorts);
	BoolM1D downConvertNotTimedOut( DownConvertMsrPorts.GetNumPins(), false);

    if( TaskTrace ) cout << "\tdigitizerReadingsArray.GetSize()="<< digitizerReadingsArray.GetSize()  << endl;	
    if( TaskTrace ) cout << "\tdigitizerReadingsArray.GetSize()*32="<< digitizerReadingsArray.GetSize()*32 << endl;	
    if( TaskTrace ) cout << "\tDownConvertNumCaptures*DownConvertDigN="<< DownConvertNumCaptures*DownConvertDigN  << endl;	

	FloatM2D waveFormReadings; //( DownConvertNumMsrPorts,DownConvertDigN*DownConvertNumCaptures, 0.0);
	FloatM2D waveSimData( DownConvertNumMsrPorts, DownConvertDigN*DownConvertNumCaptures, 0.0);
	if (waitStatus == downConvertNotTimedOut)
	{
		if( TaskTrace )	cout << "\tExecuting: RF.ReadTimeDomain( " <<  DownConvertMsrPorts << ", waveFormReadings, waveSimData);" << endl;
		RF.ReadTimeDomain( DownConvertMsrPorts, RF_DATA_RAW, waveFormReadings, UTL_VOID);

        // check that the size of the timedomain waveform is the expected size
        int waveFormSize = waveFormReadings.GetSize();
		if( TaskTrace )
		{
            cout << "\twaveFormSize = " <<  waveFormSize << endl;
			cout << "\twaveFormReadings = " << waveFormReadings << endl;
			for( int d=0; d<DownConvertNumMsrPorts; d++)
			{
				cout << "\tDigitizer" << d << endl;
				for( int i=0; i<DownConvertDigN*DownConvertNumCaptures; i++)
				{
// verbose debug print					if( TaskTrace )	cout << "\twaveFormReadings[" << d << "][" << i << "] = " << waveFormReadings[d][i] << endl;
				}
			}
		}
	}
	else
	{
		if( TaskTrace ) cout << "\tTimedOut: Digitizer Not Read!" << endl;
	}

	// convert I&Q to Mag
	IntS startDex=0,stopDex=0,stepDex=2;
	FloatS highSide = +1.0; // highSide refers to the RF freq being above the LO Freq ( +1 if RF>LO and -1 if RF<LO)
	if( DownConvertLOOffset > 0.0 ) // TODO: check this out because in previous tests this was commented out!!
		highSide = -1.0;
	FloatS1D complexArray1( 2*DownConvertNumCaptures );
	FloatS1D digitizerDataOverFreq( DownConvertDigN*DownConvertNumCaptures, 0.0);
	FloatS realMean=0.0, imagMean=0.0;
	FloatS realMeanS=0.0, imagMeanS=0.0;
	for (int f = 0; f<DownConvertNumCaptures; f++)
	{
		FloatM1D digitizerReadings(DownConvertNumMsrPorts);
		FloatS1D realCaptureSlice( DownConvertDigN,0.0);
		FloatS1D imagCaptureSlice( DownConvertDigN,0.0);
		for( int d=0; d<DownConvertNumMsrPorts; d++)
		{
			startDex = DownConvertDigN*f;
			stopDex =  startDex+DownConvertDigN-2;
			digitizerDataOverFreq = waveFormReadings[SITE_1][d];
			FloatS1D realCaptureSlice = digitizerDataOverFreq.Slice(startDex, stopDex);
			FloatS1D imagCaptureSlice = digitizerDataOverFreq.Slice(startDex+1, stopDex+1);
			realMeanS = VP.Sum( realCaptureSlice, 2, DownConvertDigN/2 )/(DownConvertDigN/2); // TODO: prove out
			imagMeanS = highSide*VP.Sum( imagCaptureSlice, 2, DownConvertDigN/2 )/(DownConvertDigN/2); // TODO: prove out
			//if( TaskTrace ) cout << "\tdigitizerDataOverFreq = " << digitizerDataOverFreq << endl;
			if( TaskTrace ) cout << "\trealMeanS = " << realMeanS << endl;
			if( TaskTrace ) cout << "\timagMeanS = " << imagMeanS << endl;
			FloatS pwrRatioSq = realMeanS*realMeanS + imagMeanS*imagMeanS  + 1e-21; // scaled to watts/milliwatt in 50 ohm system

			//realMean = Mean(startDex,stopDex,stepDex,digitizerDataOverFreq); // real 
			//imagMean = highSide*Mean(startDex+1,stopDex+1,2,digitizerDataOverFreq); // imaginary  
			//if( TaskTrace ) cout << "realMean = " << realMean << endl;
			//if( TaskTrace ) cout << "imagMean = " << imagMean << endl;	
			//FloatS pwrRatioSq = realMean*realMean + imagMean*imagMean  + 1e-21; // scaled to watts/milliwatt in 50 ohm system

			FloatM dBmValM = 10.0 * MATH.Log( 10.0 * pwrRatioSq );
			digitizerReadings.SetValue( d, dBmValM ); 
			if( TaskTrace ) cout << "\tdigitizerReadings[" << d << "] = " << digitizerReadings[d] << endl;
		}
		digitizerReadingsArray[f] = digitizerReadings;   
		if( TaskTrace ) cout << "\tdigitizerReadingsArray[" << f << "] = " << digitizerReadingsArray[f] << endl;
	}
	if( TaskTrace ) cout << "\tdigitizerReadingsArray = " << digitizerReadingsArray << endl;

	return( true );
} // DownConvert_ScalarGetReadingsArray


//--------------------------------------------------------------------------------------------------------
bool RF32Base::DownConvert_Disconnect( )
{

	if( TaskTrace ) cout << "RF32Base::DownConvert_Disconnect( ) " << DownConvertTrigOutPins << endl;

  BoolS validPins = DownConvertTrigOutPins.ValidGroup(); 
  if( TaskTrace ) cout << ", DownConvertTrigOutPins.ValidGroup() = " << DownConvertTrigOutPins.ValidGroup()<< endl
             << ", DownConvertTrigOutPins = " << DownConvertTrigOutPins << endl;

  if( validPins)
    DSP.DisconnectTrigger( RFDIAG.GetDIGPins(DownConvertTrigOutPins), DSP_TRIGGER_START); 

	return( true );
} // DownConvert_Disconnect


//--------------------------------------------------------------------------------------------------------
bool RF32Base::GetBrickAndModule( PinML msrPort, RF_BRICK& brick, RF_MODULE& module )
{
	if( TaskTrace ) cout << "RF32Base::GetBrickAndModule( );" << endl;

	bool rtnVal=false;
	utl_IPinML ipins = UTL_GetInternalPinML(msrPort);
	utl_IPinMLIter iter_ipins = ipins.Begin(); 
	if( !iter_ipins.End()  )
	{
		RF_PORT portNum = (RF_PORT)((*iter_ipins).GetBoardChannel());


		brick      = RF32_BRICK_PORT(portNum);    
		module     = RF32_PORT_MOD_PORT(portNum);
		rtnVal=true;
	}
	else
	{
		rtnVal=false;
	}
    if( TaskTrace) cout << "msrPort=" << msrPort << ", brick=" << brick << ", module=" << module << ", rtnVal=" << rtnVal << endl;
	return( rtnVal );
}


//--------------------------------------------------------------------------------------------------------
FloatM1D RF32Base::GetAutoCalLbS12Mag( const PinML& srcPorts, const PinML& msrPorts, const RFAutoCalConnectModeS connectMode, const FloatM1D& frequencies )
{
	if( TaskTrace ) cout << "RF32Base::GetAutoCalLbS12Mag( );" << endl;

	// get autocal loadboard cal factors 
    if( TaskTrace )	cout << "msrPorts.GetNumPins();" << endl;
	UnsignedS numPorts = msrPorts.GetNumPins();
    if( TaskTrace )	cout << "numPorts = " << numPorts << endl;

    FloatM2D lb_factors(numPorts,8); // [0]s11real, [1]s11imag, [2]s12real, [3]s12imag, 4] s21real [5]s21imag, [6]s22real [7]s22imag
	lb_factors = 0.0; //dB
	FloatM2D sim_data(numPorts,8); 
	sim_data = 0.0;	//dB

    if( TaskTrace )	cout << "RF.ReadAutoCalLoadBoardFactors(" << srcPorts << ", " << msrPorts << ", " << connectMode << ", " << frequencies << ", " << lb_factors << ", " << sim_data << "); "  << endl;
	RF.ReadAutoCalLoadBoardFactors(srcPorts, msrPorts, connectMode, frequencies, lb_factors, sim_data );	
	if( TaskTrace )	cout << "lb_factors = " << lb_factors << endl;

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
		if( TaskTrace )
		{
			cout << "RealImagArgs[0] = " << RealImagArgs[0] << endl;
			cout << "RealImagArgs[1] = " << RealImagArgs[1] << endl;
		}
		if( RealImagArgs[0]!=0.0 || RealImagArgs[1]!=0.0 ) // protect against all zero factors
			lb_s12Mags.SetValue(i, 10.0*MATH.Log( MATH.SumOfSquares( RealImagArgs)  )  );
	}   
	if( TaskTrace )	cout << "lb_s12Mags = " << lb_s12Mags << endl;
	return( lb_s12Mags );
}


//--------------------------------------------------------------------------------------------------------
void RF32Base::ReadTimeAndFreqDomainAndPlot( bool enable, const PinML& msrPorts, StringS& conditionsString )
{
    if( TaskTrace ) cout << "RF32Base::ReadTimeAndFreqDomainAndPlot( );" << endl;

    if( enable==true)
    {                  
        // measure time domain
        UnsignedS numPorts = msrPorts.GetNumPins();
        FloatM2D time_domain; 
        RF.ReadTimeDomain (msrPorts, RF_DATA_RAW, time_domain, UTL_VOID);
        cout << "time_domain = " << time_domain << endl;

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
        RF.ReadFrequencyDomain (msrPorts, RF_LOG_DBM, RF_DATA_RAW, frequency_domain, UTL_VOID);
        cout << "frequency_domain = " << frequency_domain << endl;
    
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
    return;
} // end ReadTimeAndFreqDomainAndPlot()


//--------------------------------------------------------------------------------------------------------
void RF32Base::SetSourceAndReadDigitizerAndDetector( const PinML& srcPorts, const FloatM1D& srcLevels, const FloatM1D& frequencies, double ts_PrepareDetectSeconds, 
                                               const PinML& msrPorts, const FloatM1D& msrLevels, const RF_RCV_PATH& path, FloatS& digitizerReadingDB, FloatS& detectorVoltage, 
                                                     const FloatM& loOffsetFreq, const IntS& filterCombo, const int detAvgNum, const double dsaAtten, const double digSettleDelay, const double detSettleDelay )
{
    if( TaskTrace ) cout << "RF32Base::SetSourceAndReadDigitizerAndDetector( );" << endl;

    // Setup source and measure
    UnsignedS digOption = 1;
    RF.DefineSetup("SetupDig", srcPorts, RF_SOURCE_CW);
    RFDIAG.DefineSetup("SetupDig", msrPorts, RF_MEASURE, RF_DEFAULT_MODE, digOption);
    RFDIAG.ResolveSetup("SetupDig");
    if( !RFDIAG.GetSetupResolved() )        //if valid digOption
        throw TaskIncompleteException( "CalScaMsrIF Delta Path Gain Invalid Digitizer" );

    // determine the brick and module
    RF_BRICK brick = RF_BRICK_NONE; 
    RF_MODULE module = RF_MODULE_NONE;
    GetBrickAndModule( msrPorts, brick, module  );

    // Set the Sources to srcLevels  
    if( TaskTrace ) cout << "RF.SetSource(" << srcPorts << ", " << srcLevels << ", " << frequencies << ");" << endl;
    RF.SetSource(srcPorts, srcLevels, frequencies);

    // Set the Digitizers to measure msrLevels
    double incFreq            = gFilterComboArray[filterCombo].incFreq;
    RF_PORT_DIPLEXER diplexer = gFilterComboArray[filterCombo].diplexer;
    RF_PORT_FILTER filter     = gFilterComboArray[filterCombo].filter;
    FloatM converterRateLoOffsetFreq = (MATH.Round(loOffsetFreq[SITE_1]/incFreq))*incFreq; 

    if( TaskTrace ) cout << "RFDIAG.SetMeasureUser(" << msrPorts << ", " << path << " , RF_SCALAR, " << msrLevels[0] << ", " << frequencies[SITE_1][0] << ", " << converterRateLoOffsetFreq << ", RF_FILTER_BAND_PASS, 1e6, 7e6, RF_IF_PATH_THRU);" << endl;
    RFDIAG.SetMeasureUser(msrPorts, path, RF_SCALAR, msrLevels[0], frequencies[SITE_1][0], converterRateLoOffsetFreq, RF_FILTER_BAND_PASS, 1e6, 7e6, RF_IF_PATH_THRU/*ampOption1*/);

    // DSA will be always set to 0dB
    if( TaskTrace ) cout << "RFDIAG.SetPortRcvIF( " << brick << ", " << module << ", " << diplexer << ", " << dsaAtten << ", " << filter << ");" << endl;
    RFDIAG.SetPortRcvIF( brick, module, diplexer, dsaAtten, filter);
    double samplingRate = 4.096e6;
    if( incFreq==1000)
        samplingRate = 4.096e6;
    else if( incFreq==8000 )
        samplingRate = 32.768e6;
    else
        samplingRate = 65.536e6;                       

    if( TaskTrace ) cout << "RF.SetDigitizer(" << msrPorts << ", " << samplingRate << ", 4096, 50e6, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP, 1, false);" << endl;
    RF.SetDigitizer( msrPorts, samplingRate, 4096, 50e6, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP, 1, false);
    RF.Prepare();
    TIME.Wait( digSettleDelay); //DigitizerDelay );

if(RFDumpTrace) 
    for (UnsignedS brick = 1; brick <= RFDIAG.GetNumBricks(); ++brick  )
     RFDIAG.Dump(brick);

    // Trigger Digitizers 
    RF.StartMeasure(msrPorts);

    // Read IF Digitizers
    UnsignedS numMsrPorts =  msrPorts.GetNumPins();
    FloatM1D digitizerReadings(numMsrPorts, 0.0);
    FloatM1D sims(numMsrPorts); //   TODO: want ideal data in simulation mode
    sims = digitizerReadings;
    RF.ReadPower( msrPorts, digitizerReadings, sims); 
    digitizerReadingDB = digitizerReadings[SITE_1][0];
    if( TaskTrace ) cout << "digitizerReadingDB = " << digitizerReadingDB << endl;

    // Disconnect the Digitizer - Reset the IF Matrix
    UnsignedS output[] = { 4, 4, 3, 2 };
    UnsignedS input[]  = { 4, 4, 1, 2 };
    for (UnsignedS module=1 ; module<=4 ; ++module)
    {
        RFDIAG.SetIFMatrixInput(brick, module, output[module-1] ) ;   
        RFDIAG.SetIFMatrixOutput(brick, input[module-1], module );   
        RFDIAG.SetIFMatrixOutputGain(brick, module, false);
        RFDIAG.DisconnectIFMatrixOutput(brick, module);
    }

if(RFDumpTrace) 
    for (UnsignedS brick = 1; brick <= RFDIAG.GetNumBricks(); ++brick  )
     RFDIAG.Dump(brick);

    // Read IF Detectors   
    if( TaskTrace ) cout << "RFDIAG.ReadPortMonitor( "<< brick << ", " << module << ", RF_PORT_DETECTOR_5); " <<  endl;
    detectorVoltage = 0.0;
    FloatS loopDelay = detSettleDelay;
    for( int a=0; a<detAvgNum; a++)
    {
        if( a>0 ) loopDelay = 0.0e-3;
        FloatS detV = RFDIAG.ReadPortMonitor( brick, module, RF_PORT_DETECTOR_5, loopDelay); 
        if( TaskTrace ) cout << "detV[" << a << "]=" << detV << endl;
        detectorVoltage += detV;
    }
    detectorVoltage /= (double)detAvgNum;
    if( TaskTrace ) cout << "detectorVoltage = " << detectorVoltage << endl;

} // SetSourceAndReadDigitizerAndDetetor
// Measure the detector power reading to digitizer power reading slopes of two segments on the curve and return the difference
// The ideal value of the slope is 1 and the difference between slopes should be zero. 
//--------------------------------------------------------------------------------------------------------
double RF32Base::CheckDetVsDigDeltaSlope( RF_RCV_PATH& path, PinML& srcPorts, PinML& msrPorts, double srcLevel1, double srcLevel2, double srcLevel3, bool enablePlot)
{

		RF_BRICK brick = RF_BRICK_NONE; 
    RF_MODULE module = RF_MODULE_NONE;
    PinM msrMod = msrPorts[0];
    IntS moduleNum = GetChanFromPinM(msrMod); 
    //cout << "Collecting Digitize and Detector data for Module" << moduleNum << endl;

    // Setup source and measure
    UnsignedS digOption = 1;
    UnsignedS ampOption = 1;
    RF.DefineSetup("TestSetup", srcPorts, RF_SOURCE_CW);
    RFDIAG.DefineSetup("TestSetup", msrPorts, RF_MEASURE, RF_DEFAULT_MODE, digOption);
    RFDIAG.ResolveSetup("TestSetup");
    if( !RFDIAG.GetSetupResolved() )        //if valid digOption
        throw TaskIncompleteException( "CalScaMsrIF Delta Path Gain Invalid Digitizer" );
	
    UnsignedS numMsrPorts =  msrPorts.GetNumPins();
    FloatS freqS = IFReferenceRFDiagnosticFrequency; // 1.0e9; 
    FloatM1D freqM1D(numMsrPorts) ;
    freqM1D = double(freqS); 

		// define the source levels to measure
		// cover a wider than usable range for plotting purposes
		double plotArrayEmptyVal = 0.0;
		int digVsDetPlotWidth = 6;       // 0=SrcLevel using path1, 1=digitizerLevel, 2=10*detectorVoltage 3=detectorLevel, 4 and 5 limits
		int digVsDetPlotLength = 29;     // number of levels levels ( -60 to +10dB)
		FloatS2D digVsDetArray(digVsDetPlotWidth, digVsDetPlotLength, plotArrayEmptyVal);
    double startSrcLevel = -60; 
    double endSrcLevel = +10.0; 
    double incSrcLevel = (endSrcLevel - startSrcLevel) / (digVsDetPlotLength-1);

		// Lock Source
    double lockFreq = 1.0e9;
    double lockLevel = 0.0;
		FloatM1D lockFreqM1D( numMsrPorts, lockFreq );
		FloatM1D srcPathLockLevelsM1D( numMsrPorts, lockLevel );
		if( TaskTrace )	cout << "Lock the source path:  RF.SetSource(" << srcPorts << ", " << srcPathLockLevelsM1D << ", " << lockFreqM1D << ");" << endl;
		RF.SetPathMode( srcPorts, RF_PATH_NORMAL );
		RF.SetSource( srcPorts, srcPathLockLevelsM1D, lockFreqM1D);
		RF.SetPathMode(srcPorts, RF_PATH_LOCKED);

		// setup digitizer
    RF.SetDigitizer( msrPorts, 4.096e6, 4096, 50e6, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP, 1, false);
    RF.Prepare();
    TIME.Wait(DigitizerDelay ); 

    // clear the data arrays
    for( int i=0; i<digVsDetPlotLength; i++ )
    {
        digVsDetArray[0][i] = plotArrayEmptyVal ;
        digVsDetArray[1][i] = plotArrayEmptyVal;
        digVsDetArray[2][i] = plotArrayEmptyVal;
				digVsDetArray[3][i] = plotArrayEmptyVal;
				digVsDetArray[4][i] = plotArrayEmptyVal;
				digVsDetArray[5][i] = plotArrayEmptyVal;
    }

    // 0=SrcLevel using path1, 1=digitizerLevel, 2=detectorLevel 
    for( int i=0; i<digVsDetPlotLength; i++ )
    {
        double srcLevel = startSrcLevel + i*incSrcLevel;

        FloatM1D srcLevelM1D( numMsrPorts, srcLevel);
        if( TaskTrace ) cout << "RF.SetSource(" << srcPorts << ", " << srcLevel << ", " << freqM1D << ");" << endl;
        RF.SetSource(srcPorts, srcLevelM1D, freqM1D);

        FloatM loOffsetFreq = 1.101e6;
        RFDIAG.SetMeasureUser(msrPorts, path, RF_SCALAR, srcLevelM1D[0], freqS, loOffsetFreq, RF_FILTER_BAND_PASS, 1.0e6, 7.0e6, RF_IF_PATH_THRU);
        // DSA will be always set to 0dB
        TIME.Wait( DigitizerDelay ); 
				RF.Prepare();

        // Trigger Point1 digitizer for each path
        RF.StartMeasure(msrPorts);

        // Read IF digitizer
        FloatM1D digRdgM1D(numMsrPorts, 0.0);
        FloatM1D simsM1D(numMsrPorts); 
        simsM1D = digRdgM1D;
        RF.ReadPower( msrPorts, digRdgM1D, simsM1D); 
        if( TaskTrace ) cout << "digRdgM1D = " << digRdgM1D << endl;

        // Read IF detector   
        FloatS detVoltageS;
        GetBrickAndModule( msrPorts, brick, module  );
        if( TaskTrace ) cout << "RFDIAG.ReadPortMonitor( "<< brick << ", " << module << ", RF_PORT_DETECTOR_5); " <<  endl;
        detVoltageS = RFDIAG.ReadPortMonitor( brick, module, RF_PORT_DETECTOR_5, 0.100 ); // const FloatS& DetectorWait = 50e-3);
        if( TaskTrace ) cout << "detVoltageS = " << detVoltageS << endl;
        FloatS detRdgS = (detVoltageS - 0.6)/(-0.025);
        if( TaskTrace ) cout << "detRdgS = " << detRdgS << endl;

        // Get autocal loadboard thru magnitude factors 
        FloatM1D lb_s12MagsM1D = GetAutoCalLbS12Mag( srcPorts, msrPorts, RF_AUTOCAL_THRU_10DB, freqM1D );       
        if( TaskTrace ) cout << "lb_s12MagsM1D = " << lb_s12MagsM1D << endl;

        digVsDetArray[0][i] = srcLevel + lb_s12MagsM1D[SITE_1][0] ;
        digVsDetArray[1][i] = digRdgM1D[SITE_1][0];
        digVsDetArray[2][i] = 10.0*detVoltageS;
        digVsDetArray[3][i] = detRdgS;

    }
		RF.SetPathMode( srcPorts, RF_PATH_NORMAL );

		// plot
    if( enablePlot)
			PlotFloatS2DArray( digVsDetArray, digVsDetPlotWidth, digVsDetPlotLength, plotArrayEmptyVal,  
                       StringS("TestDigVsDetPlot"),                                   // plotFileName,
                       GetExternalName() + StringS(" Module") + moduleNum.GetText() + StringS(": Digitizer Vs Detector, (X=SrcdBm, 1=DigdBm, 2=10*DetV, 3=DetdBm) Module" ) ,    // plotTitle,
                       StringS("Measure Input Level( Source + AutoLB Atten) applied to Port using Path") + ((IntS)path).GetText() ,                                                      // XLabel,
                       StringS("Digitizer and Detector Measure Levels"),             // YLabel,
                       SystemIdentificationString,                                   // Series Description
                       StringS(""),                                                  // SeriesPrefix,
                       true, 0 );                                                    // ShowGrid, LinesPointsStyle 

	
		// slope12 between level1 and level2 (-55 and -45 for check, for verify -40 and -30)
		int index1 = (int)((srcLevel1-startSrcLevel)/incSrcLevel) + (int)(12.0/incSrcLevel);
		int index2 = (int)((srcLevel2-startSrcLevel)/incSrcLevel) + (int)(12.0/incSrcLevel);
		double dig1 = digVsDetArray[1][index1];
		double dig2 = digVsDetArray[1][index2];
		double det1 = digVsDetArray[3][index1];
		double det2 = digVsDetArray[3][index2];
		double slope12 = (dig1-dig2) / (det1-det2);
		double level1 = digVsDetArray[0][index1];
		double level2 = digVsDetArray[0][index2];
		if( ExpandedDatalog) 
			cout << endl << "slope12=" << slope12 << " (level1=" << level1 << " level2=" << level2 <<" dig1=" << dig1 << " dig2=" << dig2 << " det1=" << det1 << " det2=" << det2 << " )" << endl;

		// slope23 between level2 and level3 ( -45 and -35 for check,  -30 and -20 for verify)
		int index3 = (int)((srcLevel3-startSrcLevel)/incSrcLevel) + (int)(12.0/incSrcLevel);
		double dig3 = digVsDetArray[1][index3];
		double det3 = digVsDetArray[3][index3];
		double slope23 = (dig2-dig3) / (det2-det3);
		double level3 = digVsDetArray[0][index2];
		double level4 = digVsDetArray[0][index3];
		if( ExpandedDatalog) 
			cout << "slope23=" << slope23 << " (level2=" << level2 << " level3=" << level3 <<" dig2=" << dig2 << " dig3=" << dig3 << " det2=" << det2 << " det3=" << det3 << " )" << endl;

		// Determine the delta slope 
		double deltaSlope = slope12 - slope23;

		return( deltaSlope );
		 
} // CheckDetVsDigDeltaSlope

//--------------------------------------------------------------------------------------------------------
// For demonstration purposes
IntS RF32Base::S_RF32BaseVal = 46;

IntS RF32Base::PrintArg( IntS& i )
{
    cout << "\t#### Arg=" << i << endl;
    return( i );
}

//--------------------------------------------------------------------------------------------------------
void RF32Base::FillCalIFFreqArray(double *ifFreqs, int numIfFreqs, double nomLOOffsetFreq, double incFreq, int filterCombo, double DebugIFFreq, double cutoffFreq, double minFreq)
{
    if(TaskTrace) cout << "RF32Base::FillCalIFFreqArray( );" << endl;

    double freq2 = 100.0e3;
    double freq3 = 200.0e3;
    if( filterCombo==0 || filterCombo==2 || filterCombo==5 ) { freq2 = 25.0e3; freq3 = 50.0e3; }

    // reference frequency for all other measurements
    ifFreqs[0] = (double)((int)((nomLOOffsetFreq) / incFreq)) * incFreq;
    double ifFreqRange = 0.0;
    if(filterCombo < 10)
    {
        // need a three point cal to interpolate the IF high pass response near DC
        ifFreqs[1] = (double)((int)((minFreq) / incFreq) + 1) * incFreq;
        ifFreqs[2] = (double)((int)((minFreq + freq2) / incFreq)) * incFreq;
        ifFreqs[3] = (double)((int)((minFreq + freq3) / incFreq)) * incFreq;
        if(DebugIFFreq > 0.0)
        {
            // same frequency for repeatability analysis
            ifFreqs[0] = (double)((int)(DebugIFFreq / incFreq)) * incFreq;
            ifFreqs[1] = (double)((int)(DebugIFFreq / incFreq)) * incFreq;
            ifFreqs[2] = (double)((int)(DebugIFFreq / incFreq)) * incFreq;
            ifFreqs[3] = (double)((int)(DebugIFFreq / incFreq)) * incFreq;
        }
        if(TaskTrace) cout << "\tifFreqs[" << 0 << "] = " << ifFreqs[0] << endl;
        if(TaskTrace) cout << "\tifFreqs[" << 1 << "] = " << ifFreqs[1] << endl;
        if(TaskTrace) cout << "\tifFreqs[" << 2 << "] = " << ifFreqs[2] << endl;
        if(TaskTrace) cout << "\tifFreqs[" << 3 << "] = " << ifFreqs[3] << endl;

        ifFreqRange = 1.1 * cutoffFreq - ifFreqs[3];
        // frequencies over the FilterCombo range
        for( int f = 4; f <= numIfFreqs; f++ )
        {
            if(DebugIFFreq == 0.0)
            {
                ifFreqs[f] =  ifFreqs[3] + (f - 3) * (ifFreqRange / (numIfFreqs - 3));
                ifFreqs[f] = (double)((int)(ifFreqs[f] / incFreq)) * incFreq;
            }  else
            {
                // same frequency for repeatability analysis
                ifFreqs[f] = (double)((int)(DebugIFFreq / incFreq)) * incFreq;
            }
            if(TaskTrace) cout << "\tifFreqs[" << f << "] = " << ifFreqs[f] << endl;
        }
    } else // filterCombo>=10
    {
        // Digitizer Bandpass filters need cal from .9xMinFreq to 1.1xCutoffFreq
        ifFreqRange = 1.05 * cutoffFreq - 0.9 * minFreq;

        // ifFreqs[0] will be ignored by the frequency loop for filterCombo10
        ifFreqs[1] = (double)((int)((0.9 * minFreq) / incFreq) + 1) * incFreq;
        if(DebugIFFreq > 0.0)
        {
            // same frequency for repeatability analysis
            ifFreqs[1] = (double)((int)(DebugIFFreq / incFreq)) * incFreq;
        }

        // frequencies over the Filter Combo range
        for( int f = 2; f <= numIfFreqs; f++ )
        {
            if(DebugIFFreq == 0.0)
            {
                ifFreqs[f] =  0.9 * minFreq + (f - 1) * (ifFreqRange / (numIfFreqs - 1));
                ifFreqs[f] =  ((int)(ifFreqs[f] / incFreq)) * incFreq;
            }  else
            {
                // same frequency for repeatability analysis
                ifFreqs[f] = (double)((int)(DebugIFFreq / incFreq)) * incFreq;
            }
            if(TaskTrace) cout << "\tifFreqs[" << f << "] = " << ifFreqs[f] << endl;
        } // for
    } // else

} // FillCalIFFreqArray



// Diagnostic Frequency Functionality
//--------------------------------------------------------------------------------------------------------
doubleSet RF32Base::GetDiagnoticFrequencyList( const char* DiagFreqFilename, const char* rfSetupModeString, bool above6GHz)
{
    if( TaskTrace ) printf( "RF32Base::GetDiagnoticFrequencyList( " ); 
    if( TaskTrace ) printf( "DiagFreqFilename=%s, ", DiagFreqFilename );
    if( TaskTrace ) printf( "rfSetupModeString=%s, ", rfSetupModeString );
    if( TaskTrace ) printf( "above6GHz=%i )\n", above6GHz );

    doubleSet/*set<double>*/ diagFreqList;
    string requestMode = rfSetupModeString;

    // create Default name of Diagnostic Frequency File
    string DiagFile = "";
	DiagFile = getenv("CUSTOMER_DIR");
	DiagFile += "/unison/dcv/tasks/rf32/";

    // Use DiagFreqFilename if not NULL
    if( DiagFreqFilename!=NULL )
        DiagFile += DiagFreqFilename;
    else
        DiagFile += "RF32Calibration_RFCALCFG.csv";
    if( TaskTrace ) cout << "DiagFile=" << DiagFile << endl;
    if( TaskTrace ) printf( "DiagFile=%s\n", DiagFile.c_str() );

    // Read the Diagnostic Frequencies into the UTLFocusFrequencySupport class
    int numFF = 0;
    numFF = UTLFocusFrequencySupport::ReadFocusFreqFiles(SORTED_BY_MODE, "DEFAULT_RFCALCFG.csv", true, DiagFile.c_str()); // TODO: 8/17/2012 dlia - this doen't look like it is working now. numFF=917. not correct!
    if( TaskTrace ) cout << "numFF=" << numFF << endl;

    // Get the Diagnostic Frequencies from the UTLFocusFrequencySupport class
    for ( int arryIdx = 0 ; arryIdx < numFF; arryIdx++ )
    {
      UTLFocusFrequencySupport::UTLFocusFrequencyStruct *dataStruct = UTLFocusFrequencySupport::GetFocusFreqData(arryIdx);
      double dataFreq = dataStruct->frequency;
      string dataMode = dataStruct->mode;

      // decide which frequencies to insert into the returned List
      if( requestMode==dataMode)
      {
          bool doInsert = false;
          if( above6GHz==false )
            doInsert = ( (dataFreq>=10.0e6) && (dataFreq<=6.0e9) );  // we only support frequencies betweeen 10MHz and 8GHz
          else
            doInsert = ( (dataFreq>6.0e9) && (dataFreq<=8e9) );  // we only support frequencies betweeen 10MHz and 8GHz
          if( doInsert==true)
          {
              diagFreqList.insert( dataFreq );
              if( TaskTrace ) cout << "dataFreq=" << dataFreq << endl;
          }
      }
    }

    return diagFreqList;
}

//--------------------------------------------------------------------------------------------------------
bool RF32Base::IsDiagnosticFrequency( double freq, doubleSet &diagFreqList )
{
    bool rtnBool = false;
    doubleSet::iterator iterlist;
    iterlist = find( diagFreqList.begin(), diagFreqList.end(), freq );
    if( iterlist!=diagFreqList.end())
        rtnBool=true;
    else
        rtnBool=false;
    return rtnBool;
}

//--------------------------------------------------------------------------------------------------------
float RF32Base::RF32SourceVerifyGetTolerance( bool IsModeCW, float frequency, float level, RF_ADJACENT_PORT_MODULE adjacentPortModuleState)
{
    if( TaskTrace ) cout << "RF32Base::RF32SourceVerifyGetTolerance( );" << endl;

	RF_SCALAR_SOURCE_VERIFY_MODE SrcMode = IsModeCW ? RF_SCALAR_SOURCE_VERIFY_MODE_CW : RF_SCALAR_SOURCE_VERIFY_MODE_2TONE;
    RF_SCALAR_SOURCE_VERIFY_FREQUENCY_RANGE FrequencyRange;
	RF_SCALAR_SOURCE_VERIFY_LEVEL_RANGE LevelRange;
	float Tolerance = 0.0;
	float levelResolution = 0.1;

    if (frequency > 6.0e9) {
        FrequencyRange = RF_SCALAR_SOURCE_VERIFY_FREQUENCY_6G_8G;
    }
	else if (frequency >= 5.5e9) {
		FrequencyRange = RF_SCALAR_SOURCE_VERIFY_FREQUENCY_5500M_6G;
	}
    else if (frequency >= 4.2e9) {
        FrequencyRange = RF_SCALAR_SOURCE_VERIFY_FREQUENCY_4200M_5500M;
    }
    else if (frequency >= 3.0e9) {
        FrequencyRange = RF_SCALAR_SOURCE_VERIFY_FREQUENCY_3G_4200M;
    }
	else if (frequency >= 1.0e9) {
		FrequencyRange = RF_SCALAR_SOURCE_VERIFY_FREQUENCY_1G_3G;
	}
	else {
		FrequencyRange = RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_1G;
	}

	if (level > 7.0) {
		LevelRange = RF_SCALAR_SOURCE_VERIFY_LEVEL_10_7;
	}
    else if (level > 4.0) {
        LevelRange = RF_SCALAR_SOURCE_VERIFY_LEVEL_7_4;
    }
    else if (level > 0.0) {
        LevelRange = RF_SCALAR_SOURCE_VERIFY_LEVEL_4_0;
    }
    else if (level > -10.0) {
        LevelRange = RF_SCALAR_SOURCE_VERIFY_LEVEL_0_M10;
    }
	else if (level > -20.0) {
		LevelRange = RF_SCALAR_SOURCE_VERIFY_LEVEL_M10_M20;
	}
	else if (level > -40.0) {
		LevelRange = RF_SCALAR_SOURCE_VERIFY_LEVEL_M20_M40;
	}
	else if (level > -60.0) {
		LevelRange = RF_SCALAR_SOURCE_VERIFY_LEVEL_M40_M60;
	}
	else if (level > -80.0) {
		LevelRange = RF_SCALAR_SOURCE_VERIFY_LEVEL_M60_M80;
	}
	else if (level > -100.0) {
		LevelRange = RF_SCALAR_SOURCE_VERIFY_LEVEL_M80_M100;
	}
	else {
		LevelRange = RF_SCALAR_SOURCE_VERIFY_LEVEL_M100;
	}

	Tolerance = ScalarSourceVerifyTolerance[SrcMode][FrequencyRange][LevelRange];
	Tolerance = Tolerance + levelResolution;
	return Tolerance;
} // RF32SourceVerifyGetTolerance

//--------------------------------------------------------------------------------------------------------
float RF32Base::RF32MeasureVerifyGetTolerance( float frequency, float level )
{
    if( TaskTrace ) cout << "RF32Base::RF32MeasureVerifyGetTolerance( );" << endl;

	RF_SCALAR_MEASURE_VERIFY_FREQUENCY_RANGE FrequencyRange;
	RF_SCALAR_MEASURE_VERIFY_LEVEL_RANGE LevelRange;
	float Tolerance;

    if (frequency >= 6.0e9) {
        FrequencyRange = RF_SCALAR_MEASURE_VERIFY_FREQUENCY_6G_8G;
    }
	else if (frequency >= 3.0e9) {
		FrequencyRange = RF_SCALAR_MEASURE_VERIFY_FREQUENCY_3G_6G;
	}
	else if (frequency >= 1.0e9) {
		FrequencyRange = RF_SCALAR_MEASURE_VERIFY_FREQUENCY_1G_3G;
	}
	else if (frequency >= 100.0e6) {
		FrequencyRange = RF_SCALAR_MEASURE_VERIFY_FREQUENCY_100M_1G;
	}
	else {
		FrequencyRange = RF_SCALAR_MEASURE_VERIFY_FREQUENCY_10M_100M;
	}

	if (level > +19.0) {
		LevelRange = RF_SCALAR_MEASURE_VERIFY_LEVEL_23_19;
	}
	else if (level > +3.0) {
		LevelRange = RF_SCALAR_MEASURE_VERIFY_LEVEL_19_3;
	}
	else if (level > -12.0) {
		LevelRange = RF_SCALAR_MEASURE_VERIFY_LEVEL_3_M12;
	}
	else if (level > -27.0) {
		LevelRange = RF_SCALAR_MEASURE_VERIFY_LEVEL_M12_M27;
	}
	else if (level > -42.0) {
		LevelRange = RF_SCALAR_MEASURE_VERIFY_LEVEL_M27_M42;
	}
	else if (level > -57.0) {
		LevelRange = RF_SCALAR_MEASURE_VERIFY_LEVEL_M42_M57;
	}
	else {
		LevelRange = RF_SCALAR_MEASURE_VERIFY_LEVEL_M57;
	}

	Tolerance = ScalarMeasureVerifyTolerance[FrequencyRange][LevelRange];

	return Tolerance;
} // RF32MeasureVerifyGetTolerance

//--------------------------------------------------------------------------------------------------------
float RF32Base::GetTolerance( const StringS& limitName )
{
    float tolerance = 0;
    FloatS dlogTargetS=0.0;
    FloatS dlogLoLimS=-100.0;
    FloatS dlogHiLimS=+100.0;

    GetTaskLimits( limitName, dlogTargetS, dlogLoLimS, dlogHiLimS, dlogTargetS, dlogLoLimS, dlogHiLimS );
    tolerance = dlogHiLimS;

    return( tolerance );
}
//--------------------------------------------------------------------------------------------------------
void RF32Base::GetDigitizerSamplingArguments( double (&sampleRates)[2], int (&numSampless)[2], double (&aliasFilterFreqs)[2] )
{
    // Converter Option 1  Tp=1ms, Fres=1KHz
    sampleRates[0]      = 4.096e6; 
    numSampless[0]      = 4096;
    aliasFilterFreqs[0] = 50.0e6;
    if( TaskTrace ) cout << "\tsampleRates[0] = " << sampleRates[0] << endl;
    if( TaskTrace ) cout << "\tnumSampless[0] = " << numSampless[0] << endl;
    if( TaskTrace ) cout << "\taliasFilterFreqs[0] = " << aliasFilterFreqs[0] << endl;

    // Converter Option 2 Tp=1/3ms, Fres=3KHz
    sampleRates[1]      = 399.36e6; 
    numSampless[1]      = 133120;
    aliasFilterFreqs[1] = 200.0e6;
    if( TaskTrace ) cout << "\tsampleRates[1] = " << sampleRates[1] << endl;
    if( TaskTrace ) cout << "\tnumSampless[1] = " << numSampless[1] << endl;
    if( TaskTrace ) cout << "\taliasFilterFreqs[1] = " << aliasFilterFreqs[1] << endl;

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
void RF32Base::ForceTrigger(PinML msrPins)
{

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


}


//--------------------------------------------------------------------------------------------------------
void RF32Base::PlotFloatS2DArray(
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
	DCV_TRACE_BEGIN("PlotFloatS2DArray")
	DCV_TRACE_STR(plotTitle)
	DCV_TRACE_VAR("inArray",inArray)

	// Create a new array without the empty rows and plot it

	// count the rows that are not empty
	int rowCount = 0;
	for( int i_row=0; i_row<length; i_row++ )
	{
		if( inArray[0][i_row] != emptyVal )
		{
			rowCount++;
			//if( DCVTrace )	cout << "count i_row=" << i_row << endl;
		}
        // Check for reset until generic datalogger or system throws an exception
        if( tr_sp->reset_flag != EVs_RUN_MODE )	throw std::exception();
	}
	DCV_TRACE_VAR("rowCount",rowCount)
	// don't try to plot unless there at least 2 non-empty rows
	if( rowCount>=2 )
	{
		// create and fill the new array
		FloatS2D plotArray(width,rowCount);
		int i_plot_row = 0;
		for( int i_row=0; i_row<length; i_row++ )
		{

			if( inArray[0][i_row] != emptyVal )
			{
				for( int i_col=0; i_col<width; i_col++)
				{
					if( i_plot_row<rowCount)
						plotArray[i_col][i_plot_row] =  inArray[i_col][i_row] ;
				}
				i_plot_row++;
			}
             // Check for reset until generic datalogger or system throws an exception
            if( tr_sp->reset_flag != EVs_RUN_MODE )	throw std::exception();
		}
		// Plot the new array
        StringS TesterNameString = getenv("LTX_TESTER");
		GNUPlotSV  plotSV( plotFileName + StringS("_") + TesterNameString  );
		plotSV.SetTitle( plotTitle );
		plotSV.SetBinaryDataFileMode(false);  // Hardware engineers have scripts to analyze the text files that are generated
		plotSV.SetPersist(true);
		plotSV.SetXLabel(plotXLabel  + StringS(" (") + TesterNameString + StringS(")") );
		plotSV.SetYLabel(plotYLabel);
		StringS1D seriesLabels(width);
		seriesLabels[0] = plotDescription;
		if (plotSeriesSuffixArray.Valid()) {
			for(IntS i=1; i<(width-2); ++i)
				seriesLabels[i] = plotSeriesPrefix + i.GetText() + plotSeriesSuffixArray[i];
		}
		else {
			for(IntS i=1; i<(width-2); ++i)
				seriesLabels[i] = plotSeriesPrefix + i.GetText();
		}
		seriesLabels[width-2] = "LoLimit";
		seriesLabels[width-1] = "HiLimit";
		plotSV.SetGrid( plotShowGrid);
		plotSV.SetLinesPointsStyle(plotLinesPointsStyle); // 0=line, 1=point, 2=linepoint
		if( enablePlot ) plotSV.PlotXY( plotArray, seriesLabels);
		if(EnableWritePlotFiles) WriteSVArray(plotArray, seriesLabels, StringS("/tmp/") + plotFileName + StringS("_") + TesterNameString  + ".txt");
//		plotSV.DoPlot(StringS("/tmp/") + plotFileName + ".png"); // running this line causes the on-screen plot to be frozen
//		plotSV.PlotXY( plotArray, seriesLabels, "", StringS("/tmp/") + plotFileName + ".png");
		plotSV.Close();
	} // if( rowCount>2 )
    else
    {
        DCV_TRACE_STR(" Skipping Plot since Array has less than 2 rows of data.")
    }

	DCV_TRACE_END("PlotFloatS2DArray")
} // PlotFloatS2DArray()


//--------------------------------------------------------------------------------------------------------
void RF32Base::StatisticsOfFloatS2DArray(
							const UTL::FloatS2D& inArray,          // S2D inArray[width][length]
							const UTL::IntS width,                 // dim1, Columns, 1 xaxis + N yaxis + 2 limits
							const UTL::IntS length,                // dim2, Rows, length of the Array
							const UTL::FloatS emptyVal             // initial value to be used to identify empty rows
							)
{
		DCV_TRACE_BEGIN("StatisticsOfFloatS2DArray")
		DCV_TRACE_VAR("inArray",inArray)

		// Calculate Statistics on the new array Don't count values = emptyVal
		// Calculate Mean
		for( int icol=1; icol<width; icol++)
		{
			// display the Column being processed
			cout << "Port = " << icol << endl;

			// Calculate Mean
			double sum = 0.0;
			double varsumsqr = 0.0;
			unsigned int count = 0;
			double mean = 0.0;
			double std = 0.0;
			for( int irow=0; irow<length; irow++)
			{
				if( inArray[icol][irow]!= emptyVal )
				{
                    // debugprint    cout << "inArray[" << icol << "][" << irow << "]" << inArray[icol][irow] << endl;
					sum += inArray[icol][irow];
					count++;
				}
			}
			if( count>0) mean = sum/count; else mean = 99999.9;
			cout << "  Count          = " << count << endl;
			cout << "  Mean           = " << mean << endl;

			// Calculate Std
			sum = 0.0;
			count = 0;
			varsumsqr = 0.0;
			std = 0.0;
			for( int irow=0; irow<length; irow++)
			{
				if( inArray[icol][irow]!= emptyVal )
				{
					varsumsqr += (inArray[icol][irow] - mean) * (inArray[icol][irow] - mean);
					count++;
				}
			}
			if( count>0 ) std = sqrt( varsumsqr/count); else std = 99999.9;
			cout << "  Sigma          = " << std << endl;

			// Calculate +6Sigma
			cout << "  + 6Signma = " << +6*std << endl;

			// Calculate -6Sigma
			cout << "  - 6Signma = " << -6*std << endl << endl;

		} // for icol

		DCV_TRACE_END("StatisticsOfFloatS2DArray")
} // StatisticsOfFloatS2DArray


//=================================Calculate Bin===================================================
int RF32Base::CalculateBin(int    N,       // (in)    number of samples
						  double Fs,      // (in)    sampling frequency 
						  double Ftone)   // (in)    desired tone frequency 
{
    double Mtemp     = 0.0;
    double M_local   = 0.0;
    int    M         = 0;   // (out)   bin number
    int    NyqRegion = 1;   //  0< Region1 <F2/2 ,  Fs/2<Region2<1Fs;
                            // Fs< Region3 <3F2/2, 3Fs/2<Region4<2Fs;
                            //2Fs< Region5 <5F2/2, 5Fs/2<Region6<3Fs; 
                            //3Fs< Region7 <7F2/2, 7Fs/2<Region8<4Fs;
    M_local =  (Ftone *(double)(N))/Fs;         // calculate fractional M: 
    M  =  (int)(M_local + 0.5);                 // round to get an integer value for M:
    Mtemp = M;

    while( Mtemp > (N/2) )
    {
        Mtemp = N - Mtemp;
        NyqRegion = NyqRegion + 1;
        if( Mtemp<0 )
        {
            Mtemp = (Mtemp * (-1));
        }
    }           
    M = (int)Mtemp;
    return M;
} // RF32Base::CalculateBin

//
// These routines are used for the sweptS 1-port and 2-port cal
//
void RF32Base::SetupAndStartSWG(PinML rfPins, const StringS& Wave)
{
    FloatS filter = 100e6; // 100 MHz low pass filter
    FloatS FDDS = 104.8576e6; //102.4e6; //300e3; // 300 KHz sine wave to start
    RFModulationModeS mode = RF_MODULATION_I;

    RF.StopAWG(rfPins,mode);
    RF.DefineSineWaveform(Wave, rfPins, filter, FDDS, 0.0, mode);
    RF.LoadWaveform(Wave, RF_TONE_1);
    RF.DisconnectAWG(rfPins);
    RF.ConnectAWG(rfPins, mode); //RF_MODULATION_I_Q);
    PinML awgPins = RFDIAG.GetAWGPins(rfPins, RF_MODULATION_Q, RF_TONE_1);
    RF.EnableModulation(rfPins);
    RF.SelectWaveform(Wave, rfPins, mode);
    RF.Prepare();
    TIME.Wait(10e-3);
    RF.StartAWG(rfPins, mode);
    RF.SetAWGGain(rfPins, 0.670, DSP_DIGITAL_GAIN, RF_MODULATION_I, RF_TONE_1); // set dsp gain for first freq step center frequency
    if( TaskTrace ) cout <<" AwgGetDigitalGain I  : " << RF.GetAWGGain (rfPins, DSP_DIGITAL_GAIN, RF_MODULATION_I, RF_TONE_1) << endl;
    if( TaskTrace ) cout <<" AwgGetAnalogGain I  : " << RF.GetAWGGain (rfPins, DSP_ANALOG_GAIN, RF_MODULATION_I, RF_TONE_1) << endl;
}

void RF32Base::SetTuningWords(const UnsignedS& freqStep, const PinML& awgPins, const PinML& digPins)
{
    // Get and Set the DDC and SWG tuning words for a single frequency in the swept S-Parameter Freq Plan
    unsigned long long SWGTuningWord;
    unsigned long long DDCTuningWord;
    RFDIAG.GetSweptMeasureTuningWords(freqStep, SWGTuningWord, DDCTuningWord);
    if( TaskTrace) cout << "SetTuningWords \tfreqStep : " << freqStep << "\tSWGTuningWord : " << SWGTuningWord << "\tDDCTuningWord : " << DDCTuningWord << endl;
    for( int pinDex = 0; pinDex < awgPins.GetNumPins(); ++pinDex )
    {
        DSPDIAG.WriteTuningWord(awgPins[pinDex], SWGTuningWord);
    }
    for(int pinDex = 0; pinDex < digPins.GetNumPins(); ++pinDex)
    {
        DSPDIAG.WriteTuningWord(digPins[pinDex], DDCTuningWord); 
    }
}

// Returns a vector of contiguous frequency bands' start and stop frequencies
// when passed a list of center frequencies
//
FreqBands RF32Base::GetSweptFreqBands(FloatS1D centerFreqList)
{
    int numFreqs = centerFreqList.GetSize();
    FreqBands sweptFreqBands;
    SweptFreqBandStruct band;

    // if there is only one center frequency
    if( numFreqs == 1 )
    {
        band.start = centerFreqList[0] - 100e6;
        band.stop = centerFreqList[0] + 100e6;
        sweptFreqBands.push_back(band);
    }
    else
    {
        for(int fdex = 0; fdex < numFreqs; ++fdex)
        {
            if( fdex == 0 )     
            {
                band.start = centerFreqList[fdex] - 100e6;  // save start freq of first band
                if( fdex == (numFreqs-1) ) // if it is the last frequency in band, save the stop frequency
                {
                    band.stop = centerFreqList[fdex] + 100e6;
                    sweptFreqBands.push_back(band);
                }
            }
            else
            {
                if( (centerFreqList[fdex] - centerFreqList[fdex-1]) == 200e6 )
                {
                    if( fdex == (numFreqs-1) ) // if it is the last frequency in band, save the stop frequency
                    {
                        band.stop = centerFreqList[fdex] + 100e6;   // save the stop frequency
                        sweptFreqBands.push_back(band);
                    }
                    else
                    {
                        continue;                               // band is contiguous continue;
                    }
                }
                else
                {
                    band.stop = centerFreqList[fdex-1] + 100e6; // save the stop frequency of the previous band
                    sweptFreqBands.push_back(band);             // save the contiguous band
                    band.start = centerFreqList[fdex] - 100e6;  // save start freq of next band
                    if( fdex == (numFreqs-1) ) // if it is the last frequency in band, save the stop frequency
                    {
                        band.stop = centerFreqList[fdex] + 100e6;
                        sweptFreqBands.push_back(band);
                    }
                }
            }
        } // for(int fdex = 0
    }
    return sweptFreqBands;
} //RF32Base::GetSweptFreqBands


// Function to convert RF32 port number into the Generic Adapter Board pin that is auto-generated
PinM RF32Base::GetGabPin(IntS port)
{
    StringS newPinName("Slot");
    bool isOdd = port%2 == 1 ? true : false;

    std::string const &systemType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
    if( systemType.compare("PHX") == 0 )
    {
        newPinName += isOdd ? "20_" : "21_";
    }
    else
    {
        newPinName += isOdd ? "228_" : "229_";
    }
    StringS pinNameSuffix = "RF_" + port.GetText();
    newPinName += pinNameSuffix;
    PinM gabPin(newPinName);
    return (gabPin);
}

void RF32Base::DatalogPassFailForRFBrick(bool taskPass)
{
    //std::cout << "taskPass = " << taskPass << std::endl;

    for(int BrickNum = 1; BrickNum <= RFDIAG.GetNumBricks(); BrickNum++ )
    {
        IntS slotNum = RFDIAG.GetBrickSlot( (RF_BRICK)BrickNum );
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

