// Copyright (C) LTX-Credence Corporation 2010-2020
//               All Rights Reserved
// Author: Dennis Lia
// Date: Aug 16, 2016
// File: REDDRAGONBase.cpp
// Description: REDDRAGON DCV source file
//

#include <RunTimeData.hxx>        // to support SetupEntryObject()
#include <EVO_SyncReference.hxx>  // to support SetupEntryObject()
#include <algorithm>
#include <vector>
#include "REDDRAGONBase.h"
#include "DcvDlogControl.h"                                       // for DcvDlogControl::SetStdfEnable
#include "DiagCommonSupport.h"            // for WriteSVArray
#include "GNUplotSV.h"                    // for GNUPlotSV
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/InstrumentTable.h"
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/generic/InstrumentModule.h"
#define EXCLUDE_DATACORE
#include "AwgHsb/AwgHsb.h"
#include "AwgHsb/AwgHsbBoard.h"
#include "InitTester.h"
#include "reddragon_config.h"
#include "ctype.h"
#include "testerbus/instrument/InstrumentId.h"
#include "config/infrastructures/InfrastrucSupport/loadboard/LoadBoardHandler.h"
#include "XDB/Phoenix/derived/registers/WDSP_DIG.h"
#include <sys/stat.h>
#include <sys/param.h>


#include "../../common/support/RFCommonFunctions.h"
#include "REDDRAGONCommonFunctions.h"

#include "cosmos/cap/area/CapCommunicator.h"

#include "REDDRAGONSourceFunctions.h"

#define RAPIDJSON_HAS_STDSTRING 1
#include "rapidjson/stringbuffer.h"
#include <rapidjson/document.h>
#include <rapidjson/istreamwrapper.h>
#include <rapidjson/ostreamwrapper.h>
#include <rapidjson/writer.h>
#include "rapidjson/prettywriter.h"
#include "rapidjson/error/en.h"
#include <time.h>

using namespace LTXC;
using namespace Cosmos;
using namespace UDS;
using namespace DCV;
using namespace REDDRAGON;
using namespace LTXC::WDSP_DIG;
using namespace LTXC::WDSP_DIG::SEG1::SAIL;

// Initiaize Static properties
RFFunctions::RFDIAGDigitizer* REDDRAGONBase::pDigitizer = NULL;
RFFunctions::CSVFile* REDDRAGONBase::pcsvFile = NULL;
RFAutoCalStatusS REDDRAGONBase::AutoCalLbStatus = RF_AUTOCAL_NUM;  // no status
REDDRAGON_CAL_OBJECT* REDDRAGONBase::pREDDRAGONCalObj;
BoolS REDDRAGONBase::CalObjStatus = false;
BoolS REDDRAGONBase::FactoryMode = false;
BoolS REDDRAGONBase::ExpandedDatalog = false;
BoolS REDDRAGONBase::ResumeCal = false;
BoolS REDDRAGONBase::ForceFullCal = true;
BoolS REDDRAGONBase::DoSerialMeasure = false;
BoolS REDDRAGONBase::AlwaysSaveCalFile = false;
BoolS REDDRAGONBase::Enable_HIGH_SNR;
BoolS REDDRAGONBase::ReddragonTrace = false;
BoolS REDDRAGONBase::useAlb = true;
BoolS REDDRAGONBase::RFDumpTrace = false;
BoolS REDDRAGONBase::TimeTrace = false;
BoolS REDDRAGONBase::UniqueTestIDPerPort = false;
BoolS REDDRAGONBase::TaskSetupPassed = true;             // assigned by REDDRAGONSetupTask TRUE by default - TRUE = Task Setup passed.
BoolS REDDRAGONBase::ContinueOnCheckSetupFail = false;   // TRUE = Continue Checker Tests on REDDRAGONCheckSetup fail.
BoolS REDDRAGONBase::IgnoreHSBCalibrationState = false;
BoolS REDDRAGONBase::SWGsAreInstalled = false;
BoolS REDDRAGONBase::ForceExternalSourceCal = false;
BoolS REDDRAGONBase::PlotExternalSourceCalFactors = false;
BoolS REDDRAGONBase::PostProcessCalFactors = false;  //Not ready for prime time; failing good H/W

StringS REDDRAGONBase::UserCalModeString = "FULL";
RFCalibrationScopeS REDDRAGONBase::UserCalMode = RF_CALIBRATION_FULL_CAL;
StringS REDDRAGONBase::EngineeringCalModeString = "PARALLEL";
RFEngineeringCalibrationModeS REDDRAGONBase::EngineeringCalMode = RF_ENG_CAL_PARALLEL;
RFEngineeringCalibrationModeS REDDRAGONBase::PreviousCalMode = RF_ENG_CAL_PARALLEL;

UnsignedS  REDDRAGONBase::Override_DownConvertCaptureSize = 0;
FloatS REDDRAGONBase::Override_DownConvertIfFreq = 0.0;
FloatS REDDRAGONBase::Override_DownConvertSampleFreq = 0.0;
UnsignedS REDDRAGONBase::Override_DownConvertNumUtps = 0;
UnsignedS REDDRAGONBase::Override_DownConvertCapturesPerLoop = 0;
FloatS REDDRAGONBase::Override_DownConvertLevelSettleTime = 0.0;
BoolS REDDRAGONBase::DownConvertEnabled = false;

StringS REDDRAGONBase::TesterNameString = "";
StringS REDDRAGONBase::Brick1SnRevString = "";
StringS REDDRAGONBase::Brick2SnRevString = "";
StringS REDDRAGONBase::SystemIdentificationString = "";
StringS REDDRAGONBase::SystemIdentificationStringNS = "";
StringS REDDRAGONBase::TaskGroupStartTimeString = "";
StringS REDDRAGONBase::SystemIdentificationWithTaskGroupStartTimeString = "";
StringS REDDRAGONBase::SystemIdentificationWithTaskGroupStartTimeStringNS = "";
StringS REDDRAGONBase::AutocalPN = "";
StringS REDDRAGONBase::AutocalSN = "";

ArrayOfFloatS2D REDDRAGONBase::ScalarSourceVerifyTolerance;
FloatS2D REDDRAGONBase::ScalarMeasureVerifyTolerance;
FloatS2D REDDRAGONBase::ScalarSourceDlinStep;

BoolS REDDRAGONBase::IsTesterSimulated = false;
BoolS REDDRAGONBase::IsDMDx = false;
BoolS REDDRAGONBase::IsDIGHB = false;
BoolS REDDRAGONBase::EnableWriteTmpPlotFiles = true;

StringS REDDRAGONBase::WdspHwType = "WDSPDIG"; 
StringS REDDRAGONBase::DigHBHwType = "DIGHB"; // FIXME: Need to support "DIGHB_PHX" as well

FloatS REDDRAGONBase::InitializeDelay = 2.0;    // After RF.Initialize()
FloatS REDDRAGONBase::ALBNoiseOnOffDelay = 0.200; // After making ALB Noise ON/OFF connections
FloatS REDDRAGONBase::ALBConnectDelay = 0.100;   // After making ALB port connections
FloatS REDDRAGONBase::AdjPortDelay = 0.020;      // After making Adjacent Port change
FloatS REDDRAGONBase::SourceDelay = 0.003; // TODO Temporary  ...0.002;       // Measure After SetSource
FloatS REDDRAGONBase::ReflectDelay = 0.000050;    // Measure After switching vector port reflection path
FloatS REDDRAGONBase::DigitizerDelay = 0.030;    // Measure After Digitizer change
FloatS REDDRAGONBase::FilterDelay = 0.010;       // Measure After IF Filter Path change
FloatS REDDRAGONBase::NoiseDelay = 0.025;       // Measure After IF Filter Path change
FloatS REDDRAGONBase::DetectorDelay = 0.050;     // Measure After Detector change
FloatS REDDRAGONBase::FrequencyDelay = 0.001;    // Measure After Source frequency change
FloatS REDDRAGONBase::DSADelay = 0.001;          // Measure After RF or IF DSA code change
FloatS REDDRAGONBase::DigiPotDelay = 0.002;      //0.001  Changed by mcollins 20120503 due to failures on mx4  // Measure After RF PA DigiPot code change
FloatS REDDRAGONBase::ExtSourceDelay = 0.030;    //0.030;    // Measure After External source level change
FloatS REDDRAGONBase::ExtFrequencyDelay = 0.010; // Measure After External source frequency change
FloatS REDDRAGONBase::ExtMeterDelay = 0.005;     // Measure After RF source level change to PowerMeter
FloatS REDDRAGONBase::AwgDelay = 0.010;          // After Awg change
FloatS REDDRAGONBase::MaxSourceLevel = 10.0;  //-25.0;     // dB, Maximum Level to be sourced to avoid compression for Cal and Verify
FloatS REDDRAGONBase::MeasureLevelBelowMax = 3.0; // DSL NOT USED FOR REDDRAGON, EACH CAL HAS ITS OWN    dB, Used by Scalar Measure RF, IF and IFFreq so that ScrRefTable levels are coordinated
FloatS REDDRAGONBase::IFReferenceRFDiagnosticFrequency = 1e9; // RF frequency used to test IF and IFFreq
FloatS REDDRAGONBase::IFReferenceRFDiagnosticFrequencyFC7  = 400e6; // RF frequency used to test IF and IFFreq
FloatS REDDRAGONBase::IFReferenceRFDiagnosticFrequencyFC10 = 1.2e9; // RF frequency used to test IF and IFFreq
FloatS REDDRAGONBase::IFReferenceRFDiagnosticFrequencyFC13 = 4.8e9; // RF frequency used to test IF and IFFreq
FloatS REDDRAGONBase::IFReferenceRFDiagnosticFrequencyFC17 = 400e6; //IF ref frequency for Filter Combo 17

FloatS REDDRAGONBase::DebugReadDelay = 0.0; // to be overriden by a charparam in Setup Task if used during debug ... delay added after Prepare
FloatS REDDRAGONBase::SrcRefDigSettleDelay = 0.0; // to be overriden by a charparam in MeasureSrcRefLevels ... 

static double gScaSrcRefTable[REF_NUM_PORTS][REF_NUM_FREQS][REF_NUM_LEVELS]; // 32ports, 10000 freqs(1MHz increment), 8 levels/paths Initialize in TaskGroupSetup
static FloatM1D gScaSrcRefTablenew[REF_NUM_PORTS][REF_NUM_FREQS][REF_NUM_LEVELS]; // 32ports, 10000 freqs(1MHz increment), 8 levels/paths Initialize in TaskGroupSetup

FloatS REDDRAGONBase::maxGeneratorLevel = 20.0;
FloatS REDDRAGONBase::minGeneratorLevel = -100;
FloatS REDDRAGONBase::offGeneratorFrequency = 10e6;
FloatS REDDRAGONBase::offLOFrequency = 10e6;
FloatS REDDRAGONBase::minLOLevel = -20.0;
FloatS REDDRAGONBase::parkVaunixLevel = -39.0;
FloatS REDDRAGONBase::parkVaunixFreq = 6e9;

float REDDRAGONBase::SGSKernalVersion = 0.0;

//new Algorithm using 7Mhz diplexer 25Mhz Low pass filter etc
RF_FILTER_TYPE REDDRAGONBase::NoiseFilterType = RF_FILTER_LOW_PASS;
FloatS REDDRAGONBase::NoiseFiltervalue = 25e6;
FloatS REDDRAGONBase::NoiseDiplexerValue = 7e6;
FloatS REDDRAGONBase::NoiseDigHsbFilter = 21.0e6; //1e9;   //21.0e6;
FloatS REDDRAGONBase::NoiseSampleRate = 24.576e6;
IntS REDDRAGONBase::NoiseNumsamples = 4096;
FloatS REDDRAGONBase::NoiseLOoffset = 4.998e6;
FloatS REDDRAGONBase::NoiseStartFreq = 3e6;
FloatS REDDRAGONBase::NoiseStopFreq = 6.996e6;

IntS REDDRAGONBase::NoiseStartBin = MATH.Round(NoiseStartFreq / (NoiseSampleRate / NoiseNumsamples));
IntS REDDRAGONBase::NoiseStopBin = MATH.Round(NoiseStopFreq / (NoiseSampleRate / NoiseNumsamples));
IntS REDDRAGONBase::NoiseLObin = MATH.Round(NoiseLOoffset / (NoiseSampleRate / NoiseNumsamples));
FloatS REDDRAGONBase::NoiseMeasureTime = 1.1 * NoiseNumsamples / NoiseSampleRate;

FloatM1D REDDRAGONBase::receiveDSAValue(1, 0.0); //receive DSA value
FloatS REDDRAGONBase::NoiseIFdsaValue = 0;       //IF DSA value
BoolS REDDRAGONBase::NoiseGain1 = true;          //RF amplifier 1
BoolS REDDRAGONBase::NoiseGain2 = true;          //RF amplifier 2
BoolS REDDRAGONBase::LOLowFrequencyAmp = true;   //LO Low frequency amplifier tru < 3.4GHz

BoolS REDDRAGONBase::isValidVaunixCaldata = false; // External Source (Vaunix) cal has been run
REDDRAGONBase::VaunixSrcMap REDDRAGONBase::VaunixLevelTable; // Stores the Vaunix Calfactors across differents tasks
FloatS1D REDDRAGONBase::VaunixCalibratedLevels; // Stores calibrated levels for the Vaunix Cal

BoolS REDDRAGONBase::UseServiceFFF = false;
BoolS REDDRAGONBase::UseDefaultFFF = false;
BoolS REDDRAGONBase::UseIncrementalFFF = false;
BoolS REDDRAGONBase::LastDefaultFFF = false;
BoolS REDDRAGONBase::LastServiceFFF = false;

StringS1D listOfCommentStrings;
IntS1D listOfTestID;

namespace {
  // List of filter combos to be calibrated for scalar measure - FC1 and FC8/FC9
  REDDRAGONBase::FilterComboList const digHbFilterCombos = { 0, 7 };  // combo - 1, for DIGHB
  REDDRAGONBase::FilterComboList const wsdpFilterCombos  = { 0, 6, 8, 9, 12, 16};  // combo - 1, for WDSP
  
  //updated based on whether system is DigHB or WDSP
  REDDRAGONBase::FilterComboList const *currentFilterCombos(0);
  REDDRAGONBase::DigParams  const * currentDigParams(0);
   
   //Combinations to calibrate in Measure tasks
   //                                     FilterCombo  LO Offset   Samples ConverterRate  Decimation  DeciSamples(samples ddc on)       UTP      RBW
   FCDigSettings const FCSetupMeasureTasks_DigHb[] = 
                                        { {         1,   1.125e6,    38400,      384.0e6,        256,         150}, 
                                          {         2,       0.0,        0,          0.0,          0,           0},
                                          {         3,       0.0,        0,          0.0,          0,           0},
                                          {         4,       0.0,        0,          0.0,          0,           0},
                                          {         5,       0.0,        0,          0.0,          0,           0},
                                          {         6,       0.0,        0,          0.0,          0,           0},
                                          {         7,       0.0,        0,          0.0,          0,           0},
                                          {         8,   288.0e6,    38400,      384.0e6,        256,         150}, // 100uS    100hz
                                          {         9,       0.0,        0,          0.0,          0,           0},
                                          {        10,       0.0,        0,          0.0,          0,           0},
                                          {        11,       0.0,        0,          0.0,          0,           0},
                                          {        12,       0.0,        0,          0.0,          0,           0},
                                          {        13,       0.0,        0,          0.0,          0,           0},
                                          {        14,       0.0,        0,          0.0,          0,           0},
                                          {        15,       0.0,        0,          0.0,          0,           0},
                                          {        16,       0.0,        0,          0.0,          0,           0},
                                          {        17,       0.0,        0,          0.0,          0,           0},
                                        };

   //                                     FilterCombo  LO Offset   Samples ConverterRate  Decimation  DeciSamples
   FCDigSettings const FCSetupMeasureTasks_WDSP [] = 
                                        { {         1,   900.0e3,   184320,     1.8432e9,        256,         720},  // 10KHz RBW
                                          {         2,       0.0,        0,          0.0,          0,           0},
                                          {         3,       0.0,        0,          0.0,          0,           0},
                                          {         4,       0.0,        0,          0.0,          0,           0},
                                          {         5,       0.0,        0,          0.0,          0,           0},
                                          {         6,       0.0,        0,          0.0,          0,           0},
                                          {         7,     135e6,   245760,     2.4576e9,        128,        1920},
                                          {         8,       0.0,        0,          0.0,          0,           0},
                                          {         9,   288.0e6,   230400,      2.304e9,         96,        2400},
                                          {        10,   570.0e6,   245760,     2.4576e9,        256,        3840},
                                          {        11,       0.0,        0,          0.0,          0,           0},
                                          {        12,       0.0,        0,          0.0,          0,           0},
                                          {        13,  1843.2e6,   245760,     2.4576e9,          2,      122880},
                                          {        14,       0.0,        0,          0.0,          0,           0},
                                          {        15,       0.0,        0,          0.0,          0,           0},
                                          {        16,       0.0,        0,          0.0,          0,           0},
                                          {        17,     4.8e6,   245760,     2.4576e9,        256,         960},
                                        };


   //Params to use in Verify Source Task

   FCDigSettings const FCSetupSourceVrf_DigHb[] = 
   //                                     FilterCombo  LO Offset   Samples  ConverterRate  Decimation  DeciSamples
                                        { {         1,   1.125e6,   399360,     399.36e6,          1,         150}, 
                                          {         2,       0.0,        0,          0.0,          0,           0},
                                          {         3,       0.0,        0,          0.0,          0,           0},
                                          {         4,       0.0,        0,          0.0,          0,           0},
                                          {         5,       0.0,        0,          0.0,          0,           0},
                                          {         6,       0.0,        0,          0.0,          0,           0},
                                          {         7,       0.0,        0,          0.0,          0,           0},
                                          {         8,   351.0e6,   399360,     399.36e6,          1,         150},
                                          {         9,       0.0,        0,          0.0,          0,           0},
                                          {        10,       0.0,        0,          0.0,          0,           0},
                                          {        11,       0.0,        0,          0.0,          0,           0},
                                          {        12,       0.0,        0,          0.0,          0,           0},
                                          {        13,       0.0,        0,          0.0,          0,           0},
                                          {        14,       0.0,        0,          0.0,          0,           0},
                                          {        15,       0.0,        0,          0.0,          0,           0},
                                          {        16,       0.0,        0,          0.0,          0,           0},
                                          {        17,       0.0,        0,          0.0,          0,           0},
                                        };

   //                                     FilterCombo  LO Offset   Samples  ConverterRate  Decimation  DeciSamples
   FCDigSettings const FCSetupSourceVrf_WDSP [] = 
                                        { {         1,   1.125e6,   798720,    2.39616e9,          3,         300},  // 10KHz RBW
                                          {         2,       0.0,        0,          0.0,          0,           0},
                                          {         3,       0.0,        0,          0.0,          0,           0},
                                          {         4,       0.0,        0,          0.0,          0,           0},
                                          {         5,       0.0,        0,          0.0,          0,           0},
                                          {         6,       0.0,        0,          0.0,          0,           0},
                                          {         7,       0.0,        0,          0.0,          0,           0},
                                          {         8,       0.0,        0,          0.0,          0,           0},
                                          {         9,   351.0e6,   798720,    2.39616e9,          3,         300},
                                          {        10,       0.0,        0,          0.0,          0,           0},
                                          {        11,       0.0,        0,          0.0,          0,           0},
                                          {        12,       0.0,        0,          0.0,          0,           0},
                                          {        13,       0.0,        0,          0.0,          0,           0},
                                          {        14,       0.0,        0,          0.0,          0,           0},
                                          {        15,       0.0,        0,          0.0,          0,           0},
                                          {        16,       0.0,        0,          0.0,          0,           0},
                                          {        17,     4.8e6,    16384,     2.4576e9,        128,         128},
                                        };
   
   //Digitizer settings for the Src Reference Measurement
   //                                     FilterCombo  LO Offset   Samples  ConverterRate  Decimation  DeciSamples/ddcon
   FCDigSettings const srcRefLevelsDigSettings_digHB [] =  
                                        { {         1,   1.125e6,    38400,      384.0e6,        256,         150}, 
                                          {         2,       0.0,        0,          0.0,          0,           0},
                                          {         3,       0.0,        0,          0.0,          0,           0},
                                          {         4,       0.0,        0,          0.0,          0,           0},
                                          {         5,       0.0,        0,          0.0,          0,           0},
                                          {         6,       0.0,        0,          0.0,          0,           0},
                                          {         7,       0.0,        0,          0.0,          0,           0},
                                          {         8,   288.0e6,    38400,      384.0e6,        256,         150},
                                          {         9,       0.0,        0,          0.0,          0,           0},
                                          {        10,       0.0,        0,          0.0,          0,           0},
                                          {        11,       0.0,        0,          0.0,          0,           0},
                                          {        12,       0.0,        0,          0.0,          0,           0},
                                          {        13,       0.0,        0,          0.0,          0,           0},
                                          {        14,       0.0,        0,          0.0,          0,           0},
                                          {        15,       0.0,        0,          0.0,          0,           0},
                                          {        16,       0.0,        0,          0.0,          0,           0},
                                          {        17,       0.0,        0,          0.0,          0,           0},
                                        };
   FCDigSettings const srcRefLevelsDigSettings_WDSP [] =   
                                      //{ {         1,   900.0e3,   184320,     1.8432e9,        256,         720},  // RTM setup, only ops
                                        { {         1,   900.0e3,    24576,     2.4576e9,         64,       false},  // 10KHz RBW, Real is much better sigma than DDC
                                          {         2,       0.0,        0,          0.0,          0,           0},
                                          {         3,       0.0,        0,          0.0,          0,           0},
                                          {         4,       0.0,        0,          0.0,          0,           0},
                                          {         5,       0.0,        0,          0.0,          0,           0},
                                          {         6,       0.0,        0,          0.0,          0,           0},
                                          {         7,     135e6,   245760,     2.4576e9,        128,        true},
                                          {         8,       0.0,        0,          0.0,          0,           0},
                                          {         9,   288.0e6,   230400,      2.304e9,         96,        true},  //RTM setup
                                          {        10,   570.0e6,   245760,     2.4576e9,        256,        true},
                                          {        11,       0.0,        0,          0.0,          0,           0},
                                          {        12,       0.0,        0,          0.0,          0,           0},
                                          {        13,  1843.2e6,   245760,     2.4576e9,          2,        true},
                                          {        14,       0.0,        0,          0.0,          0,           0},
                                          {        15,       0.0,        0,          0.0,          0,           0},
                                          {        16,       0.0,        0,          0.0,          0,           0},
                                          {        17,     4.8e6,    24576,     2.4576e9,         64,       false},  // Real is much better sigma than DDC
                                        };
   
   //Digitizer settings for AWG Modulation
   //                                     FilterCombo  LO Offset   Samples  ConverterRate Decimation  DeciSamples/ddcon
   FCDigSettings const awgModDigSettings_digHB [] =        
                                        { {         1,       0.0,        0,          0.0,          0,           0}, 
                                          {         2,       0.0,        0,          0.0,          0,           0},
                                          {         3,       0.0,        0,          0.0,          0,           0},
                                          {         4,       0.0,        0,          0.0,          0,           0},
                                          {         5,       0.0,        0,          0.0,          0,           0},
                                          {         6,       0.0,        0,          0.0,          0,           0},
                                          {         7,       0.0,        0,          0.0,          0,           0},
                                          {         8,   302.0e6,   393216,    393.216e6,          1,      393216},
                                          {         9,       0.0,        0,          0.0,          0,           0},
                                          {        10,       0.0,        0,          0.0,          0,           0},
                                          {        11,       0.0,        0,          0.0,          0,           0},
                                          {        12,       0.0,        0,          0.0,          0,           0},
                                          {        13,       0.0,        0,          0.0,          0,           0},
                                          {        14,       0.0,        0,          0.0,          0,           0},
                                          {        15,       0.0,        0,          0.0,          0,           0},
                                          {        16,       0.0,        0,          0.0,          0,           0},
                                          {        17,       0.0,        0,          0.0,          0,           0},
                                        };
   FCDigSettings const awgModDigSettings_WDSP [] =   
                                        { {         1,       0.0,        0,          0.0,          0,           0},  // 10KHz RBW
                                          {         2,       0.0,        0,          0.0,          0,           0},
                                          {         3,       0.0,        0,          0.0,          0,           0},
                                          {         4,       0.0,        0,          0.0,          0,           0},
                                          {         5,       0.0,        0,          0.0,          0,           0},
                                          {         6,       0.0,        0,          0.0,          0,           0},
                                          {         7,       0.0,        0,          0.0,          0,           0},
                                          {         8,       0.0,        0,          0.0,          0,           0},
                                          {         9,   302.0e6,  2359296,   2359.296e6,          3,      786432}, 
                                          {        10,       0.0,        0,          0.0,          0,           0},
                                          {        11,       0.0,        0,          0.0,          0,           0},
                                          {        12,       0.0,        0,          0.0,          0,           0},
                                          {        13,       0.0,        0,          0.0,          0,           0},
                                          {        14,       0.0,        0,          0.0,          0,           0},
                                          {        15,       0.0,        0,          0.0,          0,           0},
                                          {        16,       0.0,        0,          0.0,          0,           0},
                                          {        17,     5.0e6,  2359296,   2359.296e6,        128,       18432},
                                        };   
                                        
                                        
   //Digitizer settings for SourceCalDeltaGain
   //                                                                FilterCombo  LO Offset   Samples   ConverterRate  Decimation  DeciSamples
   FCDigSettings const digSettings_SourceCalDeltaGain_DigHB[] =     
                                        { {         1,   1.125e6,    12800,      384.0e6,        256,          50}, 
                                          {         2,       0.0,        0,          0.0,          0,           0},
                                          {         3,       0.0,        0,          0.0,          0,           0},
                                          {         4,       0.0,        0,          0.0,          0,           0},
                                          {         5,       0.0,        0,          0.0,          0,           0},
                                          {         6,       0.0,        0,          0.0,          0,           0},
                                          {         7,       0.0,        0,          0.0,          0,           0},
                                          {         8, 291.375e6,    12800,      384.0e6,        256,          50},
                                          {         9,       0.0,        0,          0.0,          0,           0},
                                          {        10,       0.0,        0,          0.0,          0,           0},
                                          {        11,       0.0,        0,          0.0,          0,           0},
                                          {        12,       0.0,        0,          0.0,          0,           0},
                                          {        13,       0.0,        0,          0.0,          0,           0},
                                          {        14,       0.0,        0,          0.0,          0,           0},
                                          {        15,       0.0,        0,          0.0,          0,           0},
                                          {        16,       0.0,        0,          0.0,          0,           0},
                                          {        17,       0.0,        0,          0.0,          0,           0},
                                        };                   
           
   FCDigSettings const digSettings_SourceCalDeltaGain_WDSP[] =    
                                        { {         1,   900.0e3,   184320,     1.8432e9,        256,         720},  // 10KHz RBW
                                          {         2,       0.0,        0,          0.0,          0,           0},
                                          {         3,       0.0,        0,          0.0,          0,           0},
                                          {         4,       0.0,        0,          0.0,          0,           0},
                                          {         5,       0.0,        0,          0.0,          0,           0},
                                          {         6,       0.0,        0,          0.0,          0,           0},
                                          {         7,       0.0,        0,          0.0,          0,           0},
                                          {         8,       0.0,        0,          0.0,          0,           0},
                                          {         9, 291.375e6,    12800,      2.304e9,        768,          50}, 
                                          {        10,       0.0,        0,          0.0,          0,           0},
                                          {        11,       0.0,        0,          0.0,          0,           0},
                                          {        12,       0.0,        0,          0.0,          0,           0},
                                          {        13,       0.0,        0,          0.0,          0,           0},
                                          {        14,       0.0,        0,          0.0,          0,           0},
                                          {        15,       0.0,        0,          0.0,          0,           0},
                                          {        16,       0.0,        0,          0.0,          0,           0},
                                          {        17,     4.8e6,   245760,     2.4576e9,        256,         960},
                                        };
                                                                 
                                        
   
   //Digitizer settings for SourceCalDeltaDigPot
   //                                                                FilterCombo  LO Offset    Samples   ConverterRate  Decimation  DeciSamples
   FCDigSettings const digSettings_SourceCalDeltaDigPot_DigHB[] =  
                                        { {         1,   1.125e6,    38400,      384.0e6,        256,         150}, 
                                          {         2,       0.0,        0,          0.0,          0,           0},
                                          {         3,       0.0,        0,          0.0,          0,           0},
                                          {         4,       0.0,        0,          0.0,          0,           0},
                                          {         5,       0.0,        0,          0.0,          0,           0},
                                          {         6,       0.0,        0,          0.0,          0,           0},
                                          {         7,       0.0,        0,          0.0,          0,           0},
                                          {         8, 291.375e6,    38400,      384.0e6,        256,         150},
                                          {         9,       0.0,        0,          0.0,          0,           0},
                                          {        10,       0.0,        0,          0.0,          0,           0},
                                          {        11,       0.0,        0,          0.0,          0,           0},
                                          {        12,       0.0,        0,          0.0,          0,           0},
                                          {        13,       0.0,        0,          0.0,          0,           0},
                                          {        14,       0.0,        0,          0.0,          0,           0},
                                          {        15,       0.0,        0,          0.0,          0,           0},
                                          {        16,       0.0,        0,          0.0,          0,           0},
                                          {        17,       0.0,        0,          0.0,          0,           0},
                                        };                    
           
   FCDigSettings const digSettings_SourceCalDeltaDigPot_WDSP[] =   
                                        { {         1,   900.0e3,   184320,     1.8432e9,        256,         720},  // 10KHz RBW
                                          {         2,       0.0,        0,          0.0,          0,           0},
                                          {         3,       0.0,        0,          0.0,          0,           0},
                                          {         4,       0.0,        0,          0.0,          0,           0},
                                          {         5,       0.0,        0,          0.0,          0,           0},
                                          {         6,       0.0,        0,          0.0,          0,           0},
                                          {         7,       0.0,        0,          0.0,          0,           0},
                                          {         8,       0.0,        0,          0.0,          0,           0},
                                          {         9, 291.375e6,   230400,      2.304e9,        768,         300}, 
                                          {        10,       0.0,        0,          0.0,          0,           0},
                                          {        11,       0.0,        0,          0.0,          0,           0},
                                          {        12,       0.0,        0,          0.0,          0,           0},
                                          {        13,       0.0,        0,          0.0,          0,           0},
                                          {        14,       0.0,        0,          0.0,          0,           0},
                                          {        15,       0.0,        0,          0.0,          0,           0},
                                          {        16,       0.0,        0,          0.0,          0,           0},
                                          {        17,     4.8e6,   245760,     2.4576e9,        256,         960},
                                        };                              
      



} // namespace


REDDRAGONBase::DigParams REDDRAGONBase::digParams[] 
{
  // hwType     calibrated FCs           srcRef_DigSettings           awgMod_DigSettings          srcVrf_DigSettings                   SourceCalDeltaGain                    SourceCalDeltaDigPot        ParamsToDetermineFC                                                                                          }
  { "WDSPDIG",  wsdpFilterCombos,    srcRefLevelsDigSettings_WDSP,   awgModDigSettings_WDSP,  FCSetupSourceVrf_WDSP,  digSettings_SourceCalDeltaGain_WDSP,  digSettings_SourceCalDeltaDigPot_WDSP,  ParamsToDetermineFC_WDSP },
  { "DIGHB"  ,  digHbFilterCombos,   srcRefLevelsDigSettings_digHB,  awgModDigSettings_digHB, FCSetupSourceVrf_DigHb, digSettings_SourceCalDeltaGain_DigHB, digSettings_SourceCalDeltaDigPot_DigHB, ParamsToDetermineFC_DigHB },
};

// Constructor
REDDRAGONBase::REDDRAGONBase()
{
    REDDRAGON_TRACE("REDDRAGONBase::REDDRAGONBase", "ENTER")

    pDatalogger = new UnisonDlog();
    pREDDRAGONCalObj = (REDDRAGON_CAL_OBJECT*)RFDIAG.GetCalObject("RED_DRAGON");
    REDDRAGONDiagName = "";
    OpVarName = "";
    SWGsAreCalibrated = false;

    DownConvertTrigOutPins = "";
    DownConvertDigitizerPins = "";
    DownConvertSyncTableName = "";
    DownConvertSyncRef = "";
    DownConvertMsrPath = RF_RCV_PATH_UNKNOWN;
    DownConvertMsrPorts = "";
    DownConvertMsrLevel = 0.0;
    DownConvertFreq = 0.0;
    DownConvertLOOffset;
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

    REDDRAGON_TRACE("REDDRAGONBase::REDDRAGONBase", "EXIT")
}


//--------------------------------------------------------------------------------------------------------
// Destructor
REDDRAGONBase::~REDDRAGONBase()
{
    delete(pDatalogger);
}

//--------------------------------------------------------------------------------------------------------
BoolS REDDRAGONBase::GetResumeCal()      // get Global Option: OpVar "ResumeCal"
{
    REDDRAGON_TRACE("REDDRAGONBase::GetResumeCal ", "ENTER")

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
            string instrName("RED_DRAGON");
            capGuiOptionsArea->setS("InstName", instrName);

            //Set parameter name
            string ParName = "ResumeCal";
            capGuiOptionsArea->setS("ParamName", ParName);

            // "ResumeCal" parameters type is 'Checkbox'(bool), so use getB()
            bool bValue;
            capGuiOptionsArea->getB("BoolVal", bValue);
            rtnCalResume = bValue;
            REDDRAGON_TRACE("RED_DRAGON Instrument Specific Global Variable: ResumeCal ", rtnCalResume)
        }
        catch( Cosmos::RuntimeError& err )
        {
            cout << "RED_DRAGON Instrument Specific Global Variable ResumeCal Error:" << endl << err.what() << endl << ", Defaulting to " << rtnCalResume << endl;
        }
        catch( ... )
        {
            cout << "RED_DRAGON Instrument Specific Global Variable ResumeCal Error: Unknown error detected" << ", Defaulting to " << rtnCalResume << endl;
        }
    }

    REDDRAGON_TRACE("REDDRAGONBase::GetResumeCal ", "EXIT")
    return( rtnCalResume );
} // GetResumeCal

//--------------------------------------------------------------------------------------------------------
BoolS REDDRAGONBase::GetForceFullCal()   // get Global Option: OpVar "ForceFullCal"
{

    REDDRAGON_TRACE("REDDRAGONBase::GetForceFullCal ", "ENTER")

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
            string instrName("RED_DRAGON");
            capGuiOptionsArea->setS("InstName", instrName);

            //Set parameter name
            string ParName = "IncrementalCal";
            capGuiOptionsArea->setS("ParamName", ParName);

            // "Incremental" parameters type is 'Checkbox'(bool), so use getB() - inverse of ForceFullCal
            bool bValue;
            capGuiOptionsArea->getB("BoolVal", bValue);
            rtnForceFullCal = !bValue;
                        
            REDDRAGON_TRACE("RED_DRAGON Instrument Specific Global Variable: ForceFullCal ", rtnForceFullCal)
        }
        catch( Cosmos::RuntimeError& err )
        {
            cout << "RED_DRAGON Instrument Specific Global Variable ForceFullCal(!IncrementalCal) Error:" << endl << err.what() << endl << ", Defaulting to " << rtnForceFullCal << endl;
        }
        catch( ... )
        {
            cout << "RED_DRAGON Instrument Specific Global Variable ForceFullCal(!IncrementalCal) Error: Unknown error detected" << ", Defaulting to " << rtnForceFullCal << endl;
        }
    }

    REDDRAGON_TRACE("REDDRAGONBase::GetForceFullCal ", "EXIT")
    return( rtnForceFullCal );
} // GetForceFullCal

//--------------------------------------------------------------------------------------------------------
BoolS REDDRAGONBase::GetExpandedDatalog()      // get Global Option:  "ExpandedDatalog"
{
    REDDRAGON_TRACE("REDDRAGONBase::GetExpandedDatalog ", "ENTER")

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
            string instrName("RED_DRAGON");
            capGuiOptionsArea->setS("InstName", instrName);

            //Set parameter name
            string ParName = "ExpandedDatalog";
            capGuiOptionsArea->setS("ParamName", ParName);

            // "ExpandedDatalog" parameters type is 'Checkbox'(bool), so use getB()
            bool bValue;
            capGuiOptionsArea->getB("BoolVal", bValue);
            rtnExpandedDatalog = bValue;
            REDDRAGON_TRACE("RED_DRAGON Instrument Specific Global Variable: ExpandedDatalog ", rtnExpandedDatalog)
        }
        catch( Cosmos::RuntimeError& err )
        {
            cout << "RED_DRAGON Instrument Specific Global Variable ExpandedDatalog Error:" << endl << err.what() << endl << ", Defaulting to " << rtnExpandedDatalog << endl;
        }
        catch( ... )
        {
            cout << "RED_DRAGON Instrument Specific Global Variable ExpandedDatalog Error: Unknown error detected" << ", Defaulting to " << rtnExpandedDatalog << endl;
        }
    }

    REDDRAGON_TRACE("REDDRAGONBase::GetExpandedDatalog ", "EXIT")
    return( rtnExpandedDatalog );
} // GetExpandedDatalog

//--------------------------------------------------------------------------------------------------------
BoolS REDDRAGONBase::GetUseServiceFFF()      // get Global Option:  "UseServiceFFF"
{
    REDDRAGON_TRACE("REDDRAGONBase::GetUseServiceFFF ", "ENTER")

    LastServiceFFF = UseServiceFFF;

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
            string instrName("RED_DRAGON");
            capGuiOptionsArea->setS("InstName", instrName);

            //Set parameter name
            string ParName = "UseServiceFFF";
            capGuiOptionsArea->setS("ParamName", ParName);

            // "UseServiceFFF" parameters type is 'Checkbox'(bool), so use getB()
            bool bValue;
            capGuiOptionsArea->getB("BoolVal", bValue);
            rtnUseServiceFFF = bValue;
            REDDRAGON_TRACE("RED_DRAGON Instrument Specific Global Variable: UseServiceFFF ", rtnUseServiceFFF)
            
            if(LastDefaultFFF && rtnUseServiceFFF){
                UseDefaultFFF = false;
                string ParName = "UseDefaultFFF";
                capGuiOptionsArea->setS("ParamName", ParName);
                capGuiOptionsArea->setB("BoolVal", UseDefaultFFF);
            }
            if(!LastDefaultFFF && UseDefaultFFF){
                rtnUseServiceFFF = false;
                string ParName = "UseServiceFFF";
                capGuiOptionsArea->setS("ParamName", ParName);
                capGuiOptionsArea->setB("BoolVal", rtnUseServiceFFF);
            }
        }
        catch( Cosmos::RuntimeError& err )
        {
            cout << "RED_DRAGON Instrument Specific Global Variable UseServiceFFF Error:" << endl << err.what() << endl << ", Defaulting to " << rtnUseServiceFFF << endl;
        }
        catch( ... )
        {
            cout << "RED_DRAGON Instrument Specific Global Variable UseServiceFFF Error: Unknown error detected" << ", Defaulting to " << rtnUseServiceFFF << endl;
        }
    }
    

    REDDRAGON_TRACE("REDDRAGONBase::GetUseServiceFFF ", "EXIT")
    return( rtnUseServiceFFF );
} // GetUseServiceFFF

//--------------------------------------------------------------------------------------------------------
BoolS REDDRAGONBase::GetUseDefaultFFF()      // get Global Option:  "UseDefaultFFF"
{
    REDDRAGON_TRACE("REDDRAGONBase::GetUseDefaultFFF ", "ENTER")

    LastDefaultFFF = UseDefaultFFF;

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
            string instrName("RED_DRAGON");
            capGuiOptionsArea->setS("InstName", instrName);

            //Set parameter name
            string ParName = "UseDefaultFFF";
            capGuiOptionsArea->setS("ParamName", ParName);

            // "UseDefaultFFF" parameters type is 'Checkbox'(bool), so use getB()
            bool bValue;
            capGuiOptionsArea->getB("BoolVal", bValue);
            rtnUseDefaultFFF = bValue;
            REDDRAGON_TRACE("RED_DRAGON Instrument Specific Global Variable: UseDefaultFFF ", rtnUseDefaultFFF)
        }
        catch( Cosmos::RuntimeError& err )
        {
            cout << "RED_DRAGON Instrument Specific Global Variable UseDefaultFFF Error:" << endl << err.what() << endl << ", Defaulting to " << rtnUseDefaultFFF << endl;
        }
        catch( ... )
        {
            cout << "RED_DRAGON Instrument Specific Global Variable UseDefaultFFF Error: Unknown error detected" << ", Defaulting to " << rtnUseDefaultFFF << endl;
        }
    }

    REDDRAGON_TRACE("REDDRAGONBase::GetUseDefaultFFF ", "EXIT")
    return( rtnUseDefaultFFF );
} // GetUseDefaultFFF

BoolS REDDRAGONBase::GetUseIncrementalFFF()      // get Global Option:  "UseServiceFFF"
{
    REDDRAGON_TRACE("REDDRAGONBase::GetUseIncrementalFFF ", "ENTER")

    BoolS rtnUseIncrementalFFF = UseIncrementalFFF; // initially defined statically as false

    if(!IsSequencerSMCPlus())
    {
        // using Optool
        StringS opvar = "UseIncrementalFFF";
        rtnUseIncrementalFFF = GetBoolOpVar(opvar);
    }
    else
    {
        // using SMCPlus
        try
        {
            LTXC::Cosmos::CapArea::Pointer capGuiOptionsArea(LTXC::Cosmos::CapArea::rootArea("DCV.GUIOPTIONS.INSTSPEC"));

            //Set instrument name
            string instrName("RED_DRAGON");
            capGuiOptionsArea->setS("InstName", instrName);

            //Set parameter name
            string ParName = "UseIncrementalFFF";
            capGuiOptionsArea->setS("ParamName", ParName);

            // "UseIncrementalFFF" parameters type is 'Checkbox'(bool), so use getB()
            bool bValue;
            capGuiOptionsArea->getB("BoolVal", bValue);
            rtnUseIncrementalFFF = bValue;
            REDDRAGON_TRACE("RED_DRAGON Instrument Specific Global Variable: UseIncrementalFFF ", rtnUseIncrementalFFF)
            
            if(LastDefaultFFF && rtnUseIncrementalFFF){
                UseDefaultFFF = false;
                string ParName = "UseDefaultFFF";
                capGuiOptionsArea->setS("ParamName", ParName);
                capGuiOptionsArea->setB("BoolVal", UseDefaultFFF);
            }
            if(LastServiceFFF && rtnUseIncrementalFFF){
                UseServiceFFF = false;
                string ParName = "UseServiceFFF";
                capGuiOptionsArea->setS("ParamName", ParName);
                capGuiOptionsArea->setB("BoolVal", UseServiceFFF);
            }
            if((!LastDefaultFFF && UseDefaultFFF) || (!LastServiceFFF && UseServiceFFF)){
                rtnUseIncrementalFFF = false;
                string ParName = "UseIncrementalFFF";
                capGuiOptionsArea->setS("ParamName", ParName);
                capGuiOptionsArea->setB("BoolVal", rtnUseIncrementalFFF);
            }
        }
        catch( Cosmos::RuntimeError& err )
        {
            cout << "RED_DRAGON Instrument Specific Global Variable UseIncrementalFFF Error:" << endl << err.what() << endl << ", Defaulting to " << rtnUseIncrementalFFF << endl;
        }
        catch( ... )
        {
            cout << "RED_DRAGON Instrument Specific Global Variable UseIncrementalFFF Error: Unknown error detected" << ", Defaulting to " << rtnUseIncrementalFFF << endl;
        }
    }
    

    REDDRAGON_TRACE("REDDRAGONBase::GetUseIncrementalFFF ", "EXIT")
    return( rtnUseIncrementalFFF );
} // GetUseIncrementalFFF

//--------------------------------------------------------------------------------------------------------
bool REDDRAGONBase::IsPortExpanderInstalled()
{
    BoolS valid;
    BoardInfoStruct info = SYS.TesterBoardInfo(TESTHEAD_CRATE, 230 /*PortExp slot, only available in PAx currently*/, valid);
    
    return (valid && info.PartName == "PORTEXP");
}

// ports RF25 to RF32 with Port Expander installed have extra loss of the PortExp bypass path
FloatS REDDRAGONBase::GetNominalExtraLossRefPortWithPortExp(FloatS frequency)
{
    static std::map<double, double> RefPortsNominalTable = {{10e6, -0.7}, {1e9, -1.4}, {3e9, -1.6}, {6e9, -2.0}, {9e9, -3.3}, {11e9, -8.0}};  

    double freq = (double)frequency;
    double freq_before;
    double freq_after;
    double val_before;
    double val_after;

    // do linear interpolation if its not the exact freq point.
    std::map<double, double>::iterator it = RefPortsNominalTable.lower_bound(freq);
    if (it == RefPortsNominalTable.begin() || it->first == freq)
    {           
        return (it->second); 
    }
    if (it == RefPortsNominalTable.end())
    {
        --it;
        return (it->second);
    }

    freq_after = it->first;
    val_after = it->second;
    --it;
    freq_before = it->first;
    val_before = it->second;

    double interpolated_val = freq_before == freq_after ? val_before : val_before + (freq - freq_before) * ((val_after - val_before) / ((freq_after - freq_before)));
    return (interpolated_val);
}

//--------------------------------------------------------------------------------------------------------
LTXC::Cosmos::BitMask const &REDDRAGONBase::GetDigSlots(StringS const &hwType)
{
  return REDDRAGONFunctions::GetDigSlots(hwType);
}

//--------------------------------------------------------------------------------------------------------
REDDRAGONBase::FilterComboList const &REDDRAGONBase::GetCalibratedFilterCombos()
{
  if (!currentFilterCombos) {
    bool isFound(false);
    for (auto const &digParam : digParams) {
      if (REDDRAGONFunctions::GetDigSlots(digParam.hwTypeName).any()) {
        if (isFound)
          throw TaskIncompleteException("Only one DSP DIG instrument type is allowed"); // multiple hwtypes found
        else {
          isFound = true;
          currentFilterCombos = &digParam.calibratedFilterCombos;
        }
      }
    }
    if (!isFound)
      throw TaskIncompleteException("Atleast one DSP DIG instrument type is required"); // no hwtypes found
  }
  return *currentFilterCombos; 
}

//Get all Dig Params based on whether config is WDSP or DigHB
REDDRAGONBase::DigParams const &REDDRAGONBase::GetAllDigParams()
{
  if (!currentDigParams) {
    bool isFound(false);
    for (auto const &digParam : digParams) {
      if (REDDRAGONFunctions::GetDigSlots(digParam.hwTypeName).any()) {
        if (isFound)
          throw TaskIncompleteException("Only one DSP DIG instrument type is allowed"); // multiple hwtypes found
        else {
          isFound = true;
          currentDigParams = &digParam;
        }
      }
    }
    if (!isFound)
      throw TaskIncompleteException("Atleast one DSP DIG instrument type is required"); // no hwtypes found
  }
  return *currentDigParams; 
}



//--------------------------------------------------------------------------------------------------------
FCDigSettings const &REDDRAGONBase::GetFilterComboSetups(int filterComboIndex)
{
  int filterComboSize = (sizeof filterCombos)/ (sizeof filterCombos[0]);
  if (filterComboIndex > filterComboSize){
    throw TaskIncompleteException("REDDRAGONBase::GetFilterComboSetups: Error: Not a valid filter combo index\n"); 
  }
  
  LTXC::Cosmos::BitMask digHbSlots(REDDRAGONFunctions::GetDigSlots(DigHBHwType));
  LTXC::Cosmos::BitMask wdspSlots(REDDRAGONFunctions::GetDigSlots(WdspHwType));
  if (digHbSlots.any() && wdspSlots.any()) 
   throw TaskIncompleteException("REDDRAGONBase::GetFilterComboSetups: Only one DSP DIG instrument type is allowed"); // multiple hwtypes found

  if (digHbSlots.any()) {
    return FCSetupMeasureTasks_DigHb[filterComboIndex];
  }
  else if (wdspSlots.any()) {
    return FCSetupMeasureTasks_WDSP[filterComboIndex];
  }

  throw TaskIncompleteException("REDDRAGONBase::GetFilterComboSetups: No DSP DIG instrument types found"); 
}

//--------------------------------------------------------------------------------------------------------
void REDDRAGONBase::GetGlobalOptions()
{
    REDDRAGON_TRACE("REDDRAGONBase::GetGlobalOptions ", "ENTER")

    if(using_sim)
    {
        cout << "USING SIMULATION " << endl;

        // Indicate whether the Target value will be datalogged instead of the Actual value ( Get DLogUseTargetInSim SMC+ Datalog Preferences )
        if(ReddragonTrace)
        {
            try
            {
                LTXC::Cosmos::CapArea::Pointer capDatalogArea(LTXC::Cosmos::CapArea::rootArea("DCV.GUIOPTIONS.PREFERENCES"));
                cout << " REDDRAGONBase CAP created: capDatalogArea = " << capDatalogArea->getAreaName().c_str() << std::endl;
                cout << "REDDRAGONBase CAP HELP: " << capDatalogArea->help("") << endl;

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
  
    DiagRoles currRole = GetUserRole();
    FactoryMode  = GetFactoryMode();
    
    //If not SMC+, we want to be in ENG_DEV mode
    if(!IsSequencerSMCPlus())
        currRole = UDS::ENG_DEV;
    
    if (currRole == UDS::BOARD_USER || currRole == UDS::ENG_DEV) 
    {
        ResumeCal    = GetResumeCal();
        ForceFullCal = GetForceFullCal();
        ExpandedDatalog = GetExpandedDatalog();
        UseDefaultFFF = GetUseDefaultFFF(); 
        UseServiceFFF = GetUseServiceFFF();
        UseIncrementalFFF = GetUseIncrementalFFF();
    }
    else
    {
        ResumeCal    = false;
        ForceFullCal = true;
        ExpandedDatalog = false;
        UseServiceFFF = false;
        UseDefaultFFF = false;
        UseIncrementalFFF = false;
    }
     
    if(UseServiceFFF || UseDefaultFFF || UseIncrementalFFF) ForceFullCal = false;  // must have an existing REDDRAGONCalibration file in incremental mode
    if(ReddragonTrace || UseServiceFFF || UseDefaultFFF || UseIncrementalFFF)
    {
        cout << "FactoryMode = " << FactoryMode <<  endl;
        cout << "ResumeCal = " << ResumeCal <<  endl;
        cout << "ForceFullCal = " << ForceFullCal <<  endl;
        cout << "ExpandedDatalog = " << ExpandedDatalog <<  endl;
        cout << "UseServiceFFF = " << UseServiceFFF <<  endl;
        cout << "UseDefaultFFF = " << UseDefaultFFF <<  endl;
        cout << "UseIncrementalFFF = " << UseIncrementalFFF <<  endl;
    }

    REDDRAGON_TRACE("REDDRAGONBase::GetGlobalOptions ", "EXIT")

} // GetGlobalOptions()

//--------------------------------------------------------------------------------------------------------
void REDDRAGONBase::ClearScaSrcRefTable()
{
    for( int p = 0; p < REF_NUM_PORTS; p++ ) 
        for( int f = 0; f < REF_NUM_FREQS; f++ ) 
            for( int l = 0; l < REF_NUM_LEVELS; l++ ) 
                gScaSrcRefTable[p][f][l] = 9999.0;

} // ClearScaSrcRefTable

//--------------------------------------------------------------------------------------------------------
void REDDRAGONBase::ClearScaSrcRefTableNew()
{
    FloatM1D resetval(2, 9999.0);
    for( int p = 0; p < REF_NUM_PORTS; p++ ) 
        for( int f = 0; f < REF_NUM_FREQS; f++ ) 
            for( int l = 0; l < REF_NUM_LEVELS; l++ ) 
                gScaSrcRefTablenew[p][f][l] = resetval;

} // ClearScaSrcRefTable

//--------------------------------------------------------------------------------------------------------
void REDDRAGONBase::DumpScaSrcRefTable()
{
    StringS fileName = "/tmp/ScaSrcRefTable.txt";
    DumpScaSrcRefTable(fileName);
}

//--------------------------------------------------------------------------------------------------------
void REDDRAGONBase::DumpScaSrcRefTable(StringS& fileName)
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
                double v = GetScaSrcRefTable(p + 1, f + 1, l + 1/*-(l - 23)*/);
                // do not print non-values
                if(v < 9000.0)
                {
                    // print the values that have been saved
                    ofs << p + 1 << "\t" << f + 1 << "\t" << l + 1 /*-(l - 23)*/ << "\t" << v << endl;
                }
            }
            // ofs << endl;
        }
        // ofs << endl;
    }
    ofs.close();
} // DumpScaSrcRefTable

//--------------------------------------------------------------------------------------------------------
void REDDRAGONBase::SetScaSrcRefTable(unsigned int srcPortNum, unsigned int mHzNum, int levelNum, double refval)
{
    unsigned int srcPortIndex = srcPortNum - 1;
    unsigned int mHzIndex = mHzNum - 1;
    unsigned int lvlIndex = (unsigned int)(levelNum-1); //-(levelNum - 23));

    // protect against array out of bounds
    if(srcPortIndex < 0 || srcPortIndex > (REF_NUM_PORTS - 1))
    {
        cout << "WARNING: SetScaSrcRefTable: srcPortIndex " << srcPortIndex << " is < 0 or > " << REF_NUM_PORTS-1 << " File: " << __FILE__ << " Line " << __LINE__ << endl;
        srcPortIndex = 0;
        cout << "WARNING: SetScaSrcRefTable: srcPortIndex changed to  " << srcPortIndex << endl;
    }
    if(mHzIndex < 0 || mHzIndex > (REF_NUM_FREQS-1) )
    {
        cout << "WARNING: SetScaSrcRefTable: mHzIndex " << mHzIndex << " is < 0 or > " << REF_NUM_FREQS-1 << " File: " << __FILE__ << " Line " << __LINE__ << endl;
        mHzIndex = 0;
        cout << "WARNING: SetScaSrcRefTable: mHzIndex changed to  " << mHzIndex << endl;
    }
    if(lvlIndex < 0 || lvlIndex > (REF_NUM_LEVELS - 1))
    {
        cout << "WARNING: SetScaSrcRefTable: lvlIndex " << lvlIndex << " is <0 or > " << REF_NUM_LEVELS-1 << " File: " << __FILE__ << " Line " << __LINE__ << endl;
        lvlIndex = 0;
        cout << "WARNING: SetScaSrcRefTable: lvlIndex changed to  " << lvlIndex << endl;
    }

    gScaSrcRefTable[srcPortIndex][mHzIndex][lvlIndex] = refval;

} // SetScaSrcRefTable

//--------------------------------------------------------------------------------------------------------
void REDDRAGONBase::SetScaSrcRefTableNew(unsigned int srcPortNum, unsigned int mHzNum, int levelNum, FloatM1D refvalues)
{
    unsigned int srcPortIndex = srcPortNum - 1;
    unsigned int mHzIndex = mHzNum - 1;
    unsigned int lvlIndex = (unsigned int)(levelNum-1); //-(levelNum - 23));

    // protect against array out of bounds
    if(srcPortIndex < 0 || srcPortIndex > (REF_NUM_PORTS - 1))
    {
        cout << "WARNING: SetScaSrcRefTable: srcPortIndex " << srcPortIndex << " is < 0 or > " << REF_NUM_PORTS-1 << " File: " << __FILE__ << " Line " << __LINE__ << endl;
        srcPortIndex = 0;
        cout << "WARNING: SetScaSrcRefTable: srcPortIndex changed to  " << srcPortIndex << endl;
    }
    if(mHzIndex < 0 || mHzIndex > (REF_NUM_FREQS-1) )
    {
        cout << "WARNING: SetScaSrcRefTable: mHzIndex " << mHzIndex << " is < 0 or > " << REF_NUM_FREQS-1 << " File: " << __FILE__ << " Line " << __LINE__ << endl;
        mHzIndex = 0;
        cout << "WARNING: SetScaSrcRefTable: mHzIndex changed to  " << mHzIndex << endl;
    }
    if(lvlIndex < 0 || lvlIndex > (REF_NUM_LEVELS - 1))
    {
        cout << "WARNING: SetScaSrcRefTable: lvlIndex " << lvlIndex << " is <0 or > " << REF_NUM_LEVELS-1 << " File: " << __FILE__ << " Line " << __LINE__ << endl;
        lvlIndex = 0;
        cout << "WARNING: SetScaSrcRefTable: lvlIndex changed to  " << lvlIndex << endl;
    }

    gScaSrcRefTablenew[srcPortIndex][mHzIndex][lvlIndex] = refvalues;

} // SetScaSrcRefTable

//--------------------------------------------------------------------------------------------------------
double REDDRAGONBase::GetScaSrcRefTable(unsigned int srcPortNum, unsigned int mHzNum, int levelNum)
{
    double rtnval = 0.0;

    unsigned int srcPortIndex = srcPortNum - 1;
    unsigned int mHzIndex = mHzNum - 1;
    unsigned int lvlIndex = (unsigned int)(levelNum-1); //(-(levelNum - 23));

    // protect against array out of bounds
    if(srcPortIndex < 0 || srcPortIndex > (REF_NUM_PORTS - 1)) 
    {
        cout << "WARNING: GetScaSrcRefTable: srcPortIndex " << srcPortIndex << " is < 0 or > " << REF_NUM_PORTS-1 << " File: " << __FILE__ << " Line " << __LINE__ << endl;
        srcPortIndex = 0;
        cout << "WARNING: GetScaSrcRefTable: srcPortIndex changed to  " << srcPortIndex << endl;
    }
    if(mHzIndex < 0 || mHzIndex > (REF_NUM_FREQS-1) ) 
    {
        cout << "WARNING: GetScaSrcRefTable: mHzIndex " << mHzIndex << " is < 0 or > " << REF_NUM_FREQS-1 << " File: " << __FILE__ << " Line " << __LINE__ << endl;
        mHzIndex = 0;
        cout << "WARNING: GetScaSrcRefTable: mHzIndex changed to  " << mHzIndex << endl;
    }
    if(lvlIndex < 0 || lvlIndex > (REF_NUM_LEVELS - 1)) 
    {
        cout << "WARNING: GetScaSrcRefTable: lvlIndex " << lvlIndex << " is <0 or > " << REF_NUM_LEVELS-1 << " File: " << __FILE__ << " Line " << __LINE__ << endl;
        lvlIndex = 0;
        cout << "WARNING: GetScaSrcRefTable: lvlIndex changed to  " << lvlIndex << endl;
    }
    rtnval = gScaSrcRefTable[srcPortIndex][mHzIndex][lvlIndex];

    return( rtnval );
} // GetScaSrcRefTable

//--------------------------------------------------------------------------------------------------------
FloatM1D REDDRAGONBase::GetScaSrcRefTableNew(unsigned int srcPortNum, unsigned int mHzNum, int levelNum)
{
    FloatM1D rtnval (REF_ARRAY_SIZE, 0.0);

    unsigned int srcPortIndex = srcPortNum - 1;
    unsigned int mHzIndex = mHzNum - 1;
    unsigned int lvlIndex = (unsigned int)(levelNum-1); //(-(levelNum - 23));

    // protect against array out of bounds
    if(srcPortIndex < 0 || srcPortIndex > (REF_NUM_PORTS - 1)) 
    {
        cout << "WARNING: GetScaSrcRefTable: srcPortIndex " << srcPortIndex << " is < 0 or > " << REF_NUM_PORTS-1 << " File: " << __FILE__ << " Line " << __LINE__ << endl;
        srcPortIndex = 0;
        cout << "WARNING: GetScaSrcRefTable: srcPortIndex changed to  " << srcPortIndex << endl;
    }
    if(mHzIndex < 0 || mHzIndex > (REF_NUM_FREQS-1) ) 
    {
        cout << "WARNING: GetScaSrcRefTable: mHzIndex " << mHzIndex << " is < 0 or > " << REF_NUM_FREQS-1 << " File: " << __FILE__ << " Line " << __LINE__ << endl;
        mHzIndex = 0;
        cout << "WARNING: GetScaSrcRefTable: mHzIndex changed to  " << mHzIndex << endl;
    }
    if(lvlIndex < 0 || lvlIndex > (REF_NUM_LEVELS - 1)) 
    {
        cout << "WARNING: GetScaSrcRefTable: lvlIndex " << lvlIndex << " is <0 or > " << REF_NUM_LEVELS-1 << " File: " << __FILE__ << " Line " << __LINE__ << endl;
        lvlIndex = 0;
        cout << "WARNING: GetScaSrcRefTable: lvlIndex changed to  " << lvlIndex << endl;
    }
    rtnval = gScaSrcRefTablenew[srcPortIndex][mHzIndex][lvlIndex];

    return( rtnval );
} // GetScaSrcRefTableNew

//--------------------------------------------------------------------------------------------------------
void REDDRAGONBase::MeasureSrcRefLevels(  FloatS& msrLevelBelowMax, int fcNum, double lockLevel, double lockFreq, bool useDigCorrection, int SelectedFreq, bool doIFRefRFDiagFreqOnly) // TODO SelectedFreq number
{
    REDDRAGON_TRACE("REDDRAGONBase::MeasureSrcRefLevels()", "ENTER")
    REDDRAGON_TRACE("msrLevelBelowMax", msrLevelBelowMax)
    REDDRAGON_TRACE("lockLevel", lockLevel)
    REDDRAGON_TRACE("lockFreq", lockFreq)
    REDDRAGON_TRACE("useDigCorrection", useDigCorrection)
    REDDRAGON_TRACE("SelectedFreq", SelectedFreq)
    REDDRAGON_TRACE("doIFRefRFDiagFreqOnly", doIFRefRFDiagFreqOnly)

    ClearScaSrcRefTable();

    REDDRAGON_TRACE_COUT << endl << "Executing -> " << GetInternalName() << "::MeasureSrcRefLevels()" << endl;

    // Determine Source Ports and Frequencies from the CalObject
    RFCalPortFreqList* pCalList;
    //REDDRAGON_TRACE_COUT << "GetPortList(RF_SETUP_MEASURE, RF_AUTOCAL_THRU_10DB, RF_FREQUENCY_LIST_PER_PORT_GROUP, &MapFFFRemoveAbove6GHz);" << endl;
    REDDRAGON_TRACE_COUT << "GetPortList(RF_SETUP_MEASURE, RF_AUTOCAL_THRU_10DB, RF_FREQUENCY_LIST_PER_PORT_GROUP, NULL);" << endl;
    //pCalList = pREDDRAGONCalObj->GetPortList(RF_MEASURE, RF_AUTOCAL_THRU_10DB, RF_FREQUENCY_LIST_PER_PORT_GROUP, NULL); // TODO: &MapFFFAddBuddies); 
    pCalList = pREDDRAGONCalObj->GetPortList(RF_MEASURE, RF_AUTOCAL_THRU_10DB, RF_FREQUENCY_LIST_PER_PORT_GROUP, &MapFFFAddBuddies); 
    
    UnsignedS numPinSets = pCalList->size();
    REDDRAGON_TRACE_COUT << "numPinSets = " << numPinSets <<  endl;
    if(numPinSets < 1) {
        cout << "MeasureSrcRefLevels Cal Port List Has No Ports\n";
        return;
    }

    // Open the AutoCalLoadBoard for use if it is not open
    REDDRAGON_TRACE_COUT << "AutoCalLbStatus=" << AutoCalLbStatus << endl;
    if( AutoCalLbStatus!=RF_AUTOCAL_OK && IS_TESTER)
        throw TaskIncompleteException( "MeasureSrcRefLevels Auto Cal Loadboard Not Open" );

    // Set RF Hardware to a know default condition
    IF_TESTER ResetMuxesAndPorts();

    //object containing rules to select a filter combo
    const FCParams * filterComboDecision = GetAllDigParams().paramsToDetermineFC;

    // Loop through list of Ports
    REDDRAGON_TRACE_COUT << "-------------------------------Loop Through the Ports----------------------- " << endl;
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
        // Allow for selecting an individual port (skip non-selected port)
        ////////////////////////////////////////////////////////////////////
        PinM msrPort1 = msrPorts[0];
        PinM msrPort2 = msrPorts[0];
        PinM srcPort = srcPorts[0];
        if(numMsrPorts>1) msrPort2 = msrPorts[1];
        IntS Port1NumI=IntS(GetChanFromPinM(msrPort1));
        IntS Port2NumI=IntS(GetChanFromPinM(msrPort2));
        IntS SrcPortNum = IntS(GetChanFromPinM(srcPort));

        if (!isPortSelected(Port1NumI) && !isPortSelected(SrcPortNum)) continue;
        if (!isPortSelected(Port2NumI) && !isPortSelected(SrcPortNum)) continue;

        FloatM1D validFreqs;
        int numValidFreqs = 0;
        
        //check if frequency is supported by filter combo currently being looped, if not, skip and remove from freq list
        for(int i = 0; i < numFreqs; ++i)
        { 
            if (!REDDRAGON_SUPPORT::DoesFCSupportThisFreq(fcNum, msrFreqsM1D[SITE_1][i], filterComboDecision))
            {   
                REDDRAGON_TRACE_COUT << "freq not supported by filter combo, removing " << msrFreqsM1D[SITE_1][i] << endl; 
                continue;
            }
            else
            {
                validFreqs.Resize(numValidFreqs + 1);
                validFreqs[SITE_1][numValidFreqs] = msrFreqsM1D[SITE_1][i];
                ++numValidFreqs;
            }
        }
        
        if(numValidFreqs == 0)
        {
            REDDRAGON_TRACE_COUT << "filter combo has no supported freqs, skipping port " << msrPorts << endl;
            continue;
        }
        
        msrFreqsM1D = validFreqs;
        numFreqs = numValidFreqs;  

        ////////////////////////////////////////////////////////////////////
        // Define Setup
        ////////////////////////////////////////////////////////////////////MeasureSrc
        REDDRAGON_TRACE_COUT << "---------------- srcPorts=" << srcPorts << "----------------" << "msrPorts=" << msrPorts << endl;

        RF.DefineSetup("ScaSrcRefSetup", srcPorts, RF_SOURCE_CW);
        RF.DefineSetup("ScaSrcRefSetup", msrPorts, RF_MEASURE);
        RF.ResolveSetup("ScaSrcRefSetup");
        if( RFDIAG.GetSetupResolved()==false )      //if valid digitizer
            throw TaskIncompleteException( "MeasureSrcRefLevels Setup is invalid" );
        RF.SelectSetup("ScaSrcRefSetup");

        ////////////////////////////////////////////////////////////////////
        // Determine the Source Ref Levels over Frequency 
        ////////////////////////////////////////////////////////////////////
        REDDRAGON_TRACE_COUT << endl <<  "*******************Determine the Source Ref Levels over Frequency " << endl;
        const int numScaMsrPaths = 8;
        const int numScaMsrLevels = numScaMsrPaths;
        MsrRefLevelsS2D.Resize( numScaMsrLevels,numFreqs,0.0, SV_CONTENT_LOSE);
        //MaxMsrRefLevelsS2D.Resize( numScaMsrLevels,numFreqs,0.0, SV_CONTENT_LOSE);
        NomMsrRefLevelsS2D.Resize( numScaMsrLevels,numFreqs,0.0, SV_CONTENT_LOSE);
        SrcRefLevelsS2D.Resize( numScaMsrLevels,numFreqs,0.0, SV_CONTENT_LOSE);
        int levelIndex=0;

        double maxSourceLevel = MaxSourceLevel; // 4.0 was 10.0; 
        double nomThruLB = 10.0;
        double refLevel1 = 10.0; // path5 ALB -10dB      -2;  // -12.0; // path 5 through 10dB pad
        double refLevel2 = -5.0; // path 4 ALB -10dB     -26; //-36.0; // path 2 through 10dB pad
        double refLevel3 = -23;  // path 2 ALB -10dB     -43; //-53.0; // path 1 through 10dB pad
        RF_RCV_PATH msrPath1 =  RF_RCV_PATH_5;
        RF_RCV_PATH msrPath2 =  RF_RCV_PATH_4;
        RF_RCV_PATH msrPath3 =  RF_RCV_PATH_2;
        RF_MEASURE_MODE rfmode =  RF_SCALAR;




        REDDRAGON_TRACE_COUT << "numFreqs = " << numFreqs << endl;
        REDDRAGON_TRACE_COUT << "msrFreqsM1D = " << msrFreqsM1D << endl;
        REDDRAGON_TRACE_COUT<<"maxSourceLevel=" << maxSourceLevel  << endl;
        REDDRAGON_TRACE_COUT<<"nomThruLB=" << nomThruLB  << endl;
        REDDRAGON_TRACE_COUT<<"msrLevelBelowMax=" << msrLevelBelowMax  << endl;
        REDDRAGON_TRACE_COUT<<"refLevel1=" << refLevel1  << endl;
        REDDRAGON_TRACE_COUT<<"numScaMsrPaths=" << numScaMsrPaths  << endl;

        //RF_RCV_PATH highGainPath = RF_RCV_PATH_1;
        //RF_RCV_PATH lowGainPath = RF_RCV_PATH_5;
        FloatS freqS;
        for( int freqIndex = 0; freqIndex<numFreqs; freqIndex++ )
        {

            
            freqS= msrFreqsM1D[SITE_1][freqIndex];
            double maxSourceLevel = MaxSourceLevel;                    

            if (fcNum ==1)
            {  
               if (freqS < 25e6) 
                   maxSourceLevel = 4;
               else if  (freqS <= 100e6) 
                   maxSourceLevel = -2;

               refLevel1 =  maxSourceLevel;
               msrPath1 =  RF_RCV_PATH_4;
            }
            else
            {
                if (freqS > REDDRAGON_MAX_FREQUENCY_SPEC)
                    maxSourceLevel = -10_dBm;             
                else      
                    maxSourceLevel = MaxSourceLevel; 
                                      
                refLevel1 =  maxSourceLevel;
                msrPath1 =  RF_RCV_PATH_5;
            }

            //for( RF_RCV_PATH path = highGainPath ; path <= lowGainPath; path=RF_RCV_PATH(path+1) )
            for( RF_RCV_PATH path = RF_RCV_PATH_1 ; path <= RF_RCV_PATH_8; path=RF_RCV_PATH(path+1) )
            {
                bool isIncident = ( (path==RF_RCV_PATH_6) || (path==RF_RCV_PATH_7));
                
                levelIndex = (int)(RF_RCV_PATH_8) - (int)(path); // rcv_path 8 - 1.. levelIndex 0..7, 1 and 2 are incident, 0, 3,4,5,6,7 are scalar
                //MaxMsrRefLevelsS2D[levelIndex][freqIndex] = RFDIAG.GetMeasureMaxLevel( path, freqS );
               
                NomMsrRefLevelsS2D[levelIndex][freqIndex] = GetMsrPathNomLevelIn( path, freqS, RF_HIGH_PRECISION, fcNum);
                
                if (NomMsrRefLevelsS2D[levelIndex][freqIndex] > 23.0)  //For extreme level request, lock to max allowable
                    NomMsrRefLevelsS2D[levelIndex][freqIndex] = 23.0;
                
                MsrRefLevelsS2D[levelIndex][freqIndex] = NomMsrRefLevelsS2D[levelIndex][freqIndex] - msrLevelBelowMax;
                if( isIncident)
                    SrcRefLevelsS2D[levelIndex][freqIndex] = MsrRefLevelsS2D[levelIndex][freqIndex];
                else
                    SrcRefLevelsS2D[levelIndex][freqIndex] = MsrRefLevelsS2D[levelIndex][freqIndex] + nomThruLB;

                if( SrcRefLevelsS2D[levelIndex][freqIndex] > maxSourceLevel ) SrcRefLevelsS2D[levelIndex][freqIndex] = maxSourceLevel;
                if( ExpandedDatalog ) cout << "SrcRefLevelsS2D[" << levelIndex << "][" << freqIndex << "] =" << SrcRefLevelsS2D[levelIndex][freqIndex] << endl;
            }
        }
        
        // Lock the Source
		lockFreq = 600.0e6;    // choose a diagnostic frequency
//        lockFreq = 10.0e6;
		//SrcRefLockLevelM1D.Resize( numSrcPorts, lockLevel, SV_CONTENT_LOSE );
		//SrcRefLockFreqM1D.Resize( numSrcPorts, lockFreq, SV_CONTENT_LOSE );
		//IF_TESTER RF.SetPathMode( srcPorts, RF_PATH_NORMAL );
		//IF_TESTER RF.SetSource( srcPorts, SrcRefLockLevelM1D, SrcRefLockFreqM1D );
		//DoDebugReadDelay();
		//RF.SetPathMode( srcPorts, RF_PATH_LOCKED );

		if( RFDumpTrace ) cout << "--------------------------- Lock the Source ----------------------- " << endl;
		if( RFDumpTrace ) 
			for( unsigned brickNum = 1; brickNum <= 2; ++brickNum)
				if (RFDIAG.GetBrickSlot((RF_BRICK)brickNum) != -1)
                    RFDIAG.Dump(brickNum);

        ////////////////////////////////////////////////////////////////////
        // Make Power Sensor Readings
        ////////////////////////////////////////////////////////////////////
        REDDRAGON_TRACE_COUT << endl <<  "*******************Make Power Sensor Readings" << endl;
        FloatM1D srcRefLevel1M1D( numSrcPorts, refLevel1 );
        FloatM1D srcRefLevel2M1D( numSrcPorts, refLevel2 );
        FloatM1D srcRefLevel3M1D( numSrcPorts, refLevel3 );
        ArrayOfFloatM1D scrPwrSensorRdgArrayM1D( numFreqs );
        FloatM1D scrPwrSensorRdgM1D( numSrcPorts );
        FloatM1D simDataM1D( numSrcPorts, refLevel1 );

        IF_TESTER RF.ConnectAutoCalLoadBoard( srcPorts,RF_AUTOCAL_POWER_SENSOR );
        TIME.Wait(1.0); //ALBConnectDelay); 

        FloatM1D freqM1D( numSrcPorts, lockFreq );
        for( unsigned int fIndex=0 ; fIndex < numFreqs ; fIndex++ )
        {
            freqS = msrFreqsM1D[SITE_1][fIndex];   
            freqM1D = msrFreqsM1D[SITE_1][fIndex]; 
            
            if (fcNum ==1)
            {  
               if (freqS < 25e6) 
                   maxSourceLevel = 4;
               else if  (freqS <= 100e6) 
                   maxSourceLevel = -2;

               refLevel1 =  maxSourceLevel;
               srcRefLevel1M1D =  refLevel1 ;
               msrPath1 =  RF_RCV_PATH_4;
            }
            else
            {
                if (freqS > REDDRAGON_MAX_FREQUENCY_SPEC)
                {
                    maxSourceLevel = -10_dBm;
                }
                else
                {      
                    maxSourceLevel = MaxSourceLevel;
                }       
                refLevel1 =  maxSourceLevel;
                srcRefLevel1M1D =  refLevel1 ;
                msrPath1 =  RF_RCV_PATH_5;              
            }
            

                     
            RF.SetSource( srcPorts, srcRefLevel1M1D,freqM1D);
            if (!fIndex) TIME.Wait(0.1); else TIME.Wait( SourceDelay ); // TODO shouldn't need extra delay
            DoDebugReadDelay();

            IF_TESTER 
            {
                RF.MeasureAutoCalLoadBoardPower( srcPorts , srcRefLevel1M1D, freqM1D, scrPwrSensorRdgM1D, simDataM1D);   //levelS is adjusted to take into account attenuator and filter in line wit source 
                scrPwrSensorRdgArrayM1D[fIndex] = scrPwrSensorRdgM1D;
            }
            else
            {
                // sim
                scrPwrSensorRdgArrayM1D[fIndex] = srcRefLevel1M1D;
            }
            
            if( ExpandedDatalog )  
               cout <<" scrPwrSensorRdgArrayM1D[" << fIndex << "] = " << scrPwrSensorRdgArrayM1D[fIndex] <<endl;
        }
        RF.SetSource( srcPorts, FloatM1D(numSrcPorts,-119.0),freqM1D);
        TIME.Wait(0.1);
                
        //CSV
        // At this point we have reference source level at the Power Sensor, our NIST standard
        //   From here, the path difference of the AutoCal is the only difference b/w Power Sensor and RX Buddy Port
        //     So we can get a "calibrated" source level that is going into our RX.  What we measure at DIG is then our Measure CF

        ////////////////////////////////////////////////////////////////////
        // Setup for Digitizer Measurements
        ////////////////////////////////////////////////////////////////////
        REDDRAGON_TRACE_COUT << endl <<  "*******************Setup for Digitizer Measurements" << endl;
        SetDigProperties(pDigitizer, msrPorts, fcNum);
        FloatS samplingWaitS;
        if( useDigCorrection )
        {
            REDDRAGON_TRACE_COUT << "pDigitizer->SetDigitizer();" << endl;
            pDigitizer->SetDigitizer();
            REDDRAGON_TRACE_COUT <<  "pDigitizer->Prepare(); " << endl;
            pDigitizer->Prepare(); 
            pDigitizer->Path = msrPath1;           
            pDigitizer->SetMeasureUser();
            TIME.Wait(0.1);

            IF_TESTER RF.ConnectAutoCalLoadBoard( srcPorts, msrPorts, RF_AUTOCAL_THRU_10DB); //RF_AUTOCAL_THRU);   
            TIME.Wait( ALBConnectDelay ); 
        }

        ////////////////////////////////////////////////////////////////////
        // Digitizer Correlated Readings
        ////////////////////////////////////////////////////////////////////
        REDDRAGON_TRACE_COUT << endl <<  "*******************Digitizer Correlated Readings" << endl;
        for( unsigned int fIndex=0 ; fIndex < numFreqs ; fIndex++ )
        {
            REDDRAGON_TRACE_COUT << "---------------------------fIndex" << fIndex << "---------------------- " << endl;

            FloatM1D level1Path1DigOffsetM1D;  //This is our DIG Path 1 calfactor, it removes the correct source power and is relative gain
            FloatM1D level2Path2DigOffsetM1D; 
            FloatM1D level3Path3DigOffsetM1D;
            FloatM1D digPwrRdgM1D(numSrcPorts);

            freqM1D = msrFreqsM1D[SITE_1][fIndex];
            freqS = msrFreqsM1D[SITE_1][fIndex];

            if (fcNum ==1)
            {  
               if (freqS < 25e6) 
                   maxSourceLevel = 4;
               else if  (freqS <= 100e6) 
                   maxSourceLevel = -2;

               refLevel1 =  maxSourceLevel;
               srcRefLevel1M1D =  refLevel1 ;
               msrPath1 =  RF_RCV_PATH_4;
            }
            else
            {      
                if (freqS > REDDRAGON_MAX_FREQUENCY_SPEC)
                {
                    maxSourceLevel = -10_dBm; 
                    refLevel2 = -20;
                    srcRefLevel2M1D =  refLevel2;           
                    refLevel3 = -30;
                    srcRefLevel3M1D = refLevel3;
                }                                    
                else
                {      
                    maxSourceLevel = MaxSourceLevel; 
                    refLevel2 = -5;
                    srcRefLevel2M1D =  refLevel2;           
                    refLevel3 = -23;
                    srcRefLevel3M1D = refLevel3;
                }   
                refLevel1 =  maxSourceLevel;
                srcRefLevel1M1D =  refLevel1 ;
                msrPath1 =  RF_RCV_PATH_5;
            }


            
            unsigned int mHzNum = static_cast<unsigned int>(static_cast<int>(freqS/1.0e6));
           
            SetDigProperties(pDigitizer, msrPorts, fcNum);            

            if( useDigCorrection )
            {
                //////////////////////////
                // Level1 Path1 Dig Offset
                //////////////////////////
                if( ExpandedDatalog ) cout << endl <<  "*******************Level1 Path1 Dig Offset" << endl;
                RF.SetSource ( srcPorts, srcRefLevel1M1D,freqM1D);  //Be sure to apply the same source Level as the Power Sensor Measurement               
                pDigitizer->SetDigitizer();
                pDigitizer->Prepare(); 
                pDigitizer->RFFrequency = freqM1D;
                pDigitizer->Level = NomMsrRefLevelsS2D[0][fIndex];
                pDigitizer->Path = msrPath1;
                pDigitizer->SetMeasureUser();
                TIME.Wait( (fIndex==0) ? 10*SourceDelay : SourceDelay );
                DoDebugReadDelay();
                pDigitizer->DumpProperties( ExpandedDatalog);
                digPwrRdgM1D = pDigitizer->ReadPower( (fIndex==0) ? 10*SourceDelay : 1*SourceDelay );
                IF_TESTER pDigitizer->ReadOverRangeTimeDomainFreqDomain( ExpandedDatalog, ExpandedDatalog, false);
                IF_SIM digPwrRdgM1D = srcRefLevel1M1D;

                if( ExpandedDatalog ) 
                   cout<<"srcRefLevel1M1D " << srcRefLevel1M1D  <<", " << msrPath1 << ", digPwrRdgM1D="<< digPwrRdgM1D  <<"\t  freqM1D="<<freqM1D <<"Hz"<<endl;

                level1Path1DigOffsetM1D = scrPwrSensorRdgArrayM1D[fIndex] - digPwrRdgM1D;  //DIG to corrected source = GAIN Path 1
                if( ExpandedDatalog ) cout<<"digPwrRdgM1D= " << digPwrRdgM1D << endl;
                if( ExpandedDatalog ) cout<<"scrPwrSensorRdgArrayM1D[" << fIndex << "]= " << scrPwrSensorRdgArrayM1D[fIndex] << endl;
                if( ExpandedDatalog ) cout<<"level1DigOffsetM1D = scrPwrSensorRdgArrayM1D-digPwrRdgM1D = " << level1Path1DigOffsetM1D << endl<< endl;




                ///////////////////////////////
                // Level2 Path1 Corrected Level   
                ///////////////////////////////
                if( ExpandedDatalog ) cout << endl <<  "*******************Level2 Path1 Dig Correction" << endl;
                RF.SetSource( srcPorts, srcRefLevel2M1D,freqM1D);
                //pDigitizer->SetMeasureUser();
                IF_TESTER TIME.Wait( SourceDelay);
                DoDebugReadDelay();
                pDigitizer->DumpProperties( ExpandedDatalog);
                digPwrRdgM1D = pDigitizer->ReadPower( (fIndex==0) ? 10*SourceDelay : 1*SourceDelay );
                IF_TESTER pDigitizer->ReadOverRangeTimeDomainFreqDomain( ExpandedDatalog, ExpandedDatalog, false);
                IF_SIM digPwrRdgM1D = srcRefLevel2M1D;

                if( ExpandedDatalog ) 
                   cout<<"srcRefLevel2M1D " << srcRefLevel2M1D  <<", " << msrPath1 << ", digPwrRdgM1D=" << digPwrRdgM1D  <<"\t  freqM1D="<<freqM1D <<"Hz"<<endl;

                FloatM1D level2Path1DigCorrectedLevelM1D = digPwrRdgM1D + level1Path1DigOffsetM1D;  //This is the calibrated source level as it applies the gain correction
                if( ExpandedDatalog ) cout<<"digPwrRdgM1D= " << digPwrRdgM1D << endl;
                if( ExpandedDatalog ) cout<<"level1Path1DigOffsetM1D= " << level1Path1DigOffsetM1D << endl;
                if( ExpandedDatalog ) cout<<"L2P1CorrectionM1D = digPwrRdgM1D+level1Path1DigOffsetM1D = " << level2Path1DigCorrectedLevelM1D << endl;




                //////////////////////////
                // Level2 Path2 Dig Offset
                //////////////////////////
                if( ExpandedDatalog ) cout << endl <<  "*******************Level2 Path2 Dig Offset" << endl;
                pDigitizer->Path = msrPath2;
                pDigitizer->SetMeasureUser();
                TIME.Wait( 0.03);
                DoDebugReadDelay();
                pDigitizer->DumpProperties( ExpandedDatalog);
                digPwrRdgM1D = pDigitizer->ReadPower( (fIndex==0) ? 10*SourceDelay : 1*SourceDelay );
                IF_TESTER pDigitizer->ReadOverRangeTimeDomainFreqDomain( ExpandedDatalog, ExpandedDatalog, false);
                IF_SIM digPwrRdgM1D = srcRefLevel2M1D;
                if( ExpandedDatalog ) 
                   cout<<"srcRefLevel2M1D " << srcRefLevel2M1D  << ", " << msrPath2 << ", digPwrRdgM1D="<< digPwrRdgM1D  <<"\t  freqM1D="<<freqM1D <<"Hz"<< " Averages=" << pDigitizer->Averages <<endl;

                level2Path2DigOffsetM1D = level2Path1DigCorrectedLevelM1D - digPwrRdgM1D;  //This is the gain for the Path
                if( ExpandedDatalog ) cout<<"digPwrRdgM1D= " << digPwrRdgM1D << endl;
                if( ExpandedDatalog ) cout<<"level2Path1DigCorrectedLevelM1D= " << level2Path1DigCorrectedLevelM1D << endl;
                if( ExpandedDatalog ) cout<<"level2DigOffsetM1D = level2Path1DigCorrectedLevelM1D-digPwrRdgM1D = " << level2Path2DigOffsetM1D << endl << endl;





                ///////////////////////////////
                // Level3 Path2 Corrected Level   
                ///////////////////////////////
                if( ExpandedDatalog ) cout << endl <<  "*******************Level3 Path2 Dig Correction" << endl;
                RF.SetSource( srcPorts, srcRefLevel3M1D,freqM1D);  //Lower the level and calibrate the source again
                IF_TESTER TIME.Wait( SourceDelay);
                DoDebugReadDelay();
                pDigitizer->DumpProperties( ExpandedDatalog);
                digPwrRdgM1D = pDigitizer->ReadPower( (fIndex==0) ? 10*SourceDelay : 1*SourceDelay );
                IF_TESTER pDigitizer->ReadOverRangeTimeDomainFreqDomain( ExpandedDatalog, ExpandedDatalog, false);
                IF_SIM digPwrRdgM1D = srcRefLevel3M1D;
                if( ExpandedDatalog ) 
                   cout<<"srcRefLevel3M1D " << srcRefLevel3M1D  <<", " << msrPath2 << ", digPwrRdgM1D="<< digPwrRdgM1D  <<"\t  freqM1D="<<freqM1D <<"Hz"<<endl;

                FloatM1D level3Path2DigCorrectedLevelM1D = digPwrRdgM1D + level2Path2DigOffsetM1D;  //Corrected source level
                if( ExpandedDatalog ) cout<<"digPwrRdgM1D= " << digPwrRdgM1D << endl;
                if( ExpandedDatalog ) cout<<"level2Path2DigOffsetM1D= " << level2Path2DigOffsetM1D << endl;
                if( ExpandedDatalog ) cout<<"L3P2CorrectionM1D = digPwrRdgM1D+level2Path2DigOffsetM1D = " << level3Path2DigCorrectedLevelM1D << endl;




                //////////////////////////
                // Level3 Path3 Dig Offset
                //////////////////////////
                if( ExpandedDatalog ) cout << endl <<  "*******************Level3 Path3 Dig Offset" << endl;
                pDigitizer->Path = msrPath3;
                pDigitizer->SetMeasureUser();
                IF_TESTER TIME.Wait( 0.03);
                DoDebugReadDelay();
                pDigitizer->DumpProperties( ExpandedDatalog);
                digPwrRdgM1D = pDigitizer->ReadPower( (fIndex==0) ? 10*SourceDelay : 1*SourceDelay );
                IF_TESTER pDigitizer->ReadOverRangeTimeDomainFreqDomain( ExpandedDatalog, ExpandedDatalog, false);
                IF_SIM digPwrRdgM1D = srcRefLevel3M1D;
                if( ExpandedDatalog ) 
                   cout<<"srcRefLevel3M1D " << srcRefLevel3M1D  <<", " << msrPath3 << ", digPwrRdgM1D="<< digPwrRdgM1D  <<"\t  freqM1D="<<freqM1D <<"Hz"<< " Averages=" << pDigitizer->Averages <<endl;

                level3Path3DigOffsetM1D = level3Path2DigCorrectedLevelM1D - digPwrRdgM1D;  //This is the gain for Path 3
                if( ExpandedDatalog ) cout<<"digPwrRdgM1D= " << digPwrRdgM1D << endl;
                if( ExpandedDatalog ) cout<<"level3Path2DigCorrectedLevelM1D= " << level3Path2DigCorrectedLevelM1D << endl;
                if( ExpandedDatalog ) cout<<"level3DigOffsetM1D = level3Path2DigCorrectedLevelM1D-digPwrRdgM1D = " << level3Path3DigOffsetM1D << endl << endl;

            } // if( useDigCorrection )

            FloatM1D loLevel(1, (IS_SIM) ? -50 : -119.0);
            RF.SetSource( srcPorts, loLevel, freqM1D); 

            //////////////////////////
            // All Level Corrections
            //////////////////////////
            REDDRAGON_TRACE_COUT << endl <<  "*******************All Level Corrections" << endl;

            FloatS1D vals(numMsrPorts);
            FloatM1D digOffsetM1D;
            RF_RCV_PATH msrPath;

            for( unsigned int lvlIndex = 0 ; lvlIndex < numScaMsrLevels; lvlIndex++ )
            {
                REDDRAGON_TRACE_COUT << "---------------------------lvlIndex" << lvlIndex << "---------------------- " << endl;

                int levelNum = lvlIndex+1;
                double srcLvl = SrcRefLevelsS2D [lvlIndex][fIndex];
                REDDRAGON_TRACE_COUT<<" srcLvl = SrcRefLevelsS2D [" << lvlIndex << "][" << fIndex << "]= " << srcLvl << endl;
                FloatM1D srcLevelM1D( numSrcPorts, srcLvl );
                REDDRAGON_TRACE_COUT<<"srcLevelM1D= " << srcLevelM1D << endl;

                // Debug Option to allow all levels with the Power Sensor
                if( useDigCorrection )
                {

                    if( srcLevelM1D[SITE_1][0] > refLevel2 ) // srcRefLevel2M1D[SITE_1][0] )
                    {
                        msrPath = msrPath1;
                        digOffsetM1D = level1Path1DigOffsetM1D;
                    }
                    else if( srcLevelM1D[SITE_1][0] > refLevel3 ) // srcRefLevel3M1D[SITE_1][0] )
                    {
                        msrPath = msrPath2;
                        digOffsetM1D = level2Path2DigOffsetM1D;
                    }
                    else
                    {
                        msrPath = msrPath3;
                        digOffsetM1D = level3Path3DigOffsetM1D;
                    }

                    REDDRAGON_TRACE_COUT<<"msrPath= " << msrPath << endl;
                    REDDRAGON_TRACE_COUT<<"digOffsetM1D= " << digOffsetM1D << endl;
                } // if( useDigCorrection )

               // REDDRAGON_TRACE_COUT<<"RF.SetSource( " << srcPorts << ", " << srcLevelM1D << ", " << freqM1D << ");" << endl;
                //IF_TESTER RF.SetSource( srcPorts, srcLevelM1D, freqM1D);
                //IF_TESTER TIME.Wait( 10*SourceDelay );

                // Debug Option to all levels with the Power Sensor
                FloatM1D correctedLevelM1D;
                if( useDigCorrection )
                {
                    //REDDRAGON_TRACE_COUT << "RFDIAG.SetMeasureUser( " << msrPorts << ", " << msrPath << (rfmode==RF_SCALAR ? ", RF_SCALAR," : ", RF_INCIDENT,") << maxMsrLevelM1D << ", " << freqM1D << ", " << nomLOOffsetM1D << ", RF_FILTER_BAND_PASS, filterFreqM1D, diplexFreqM1D);" << endl;
                    //RFDIAG.SetMeasureUser(msrPorts, msrPath, rfmode, maxMsrLevelM1D, freqM1D, nomLOOffsetM1D, RF_FILTER_BAND_PASS, filterFreqM1D, diplexFreqM1D);
 
                    REDDRAGON_TRACE_COUT<<"RF.SetSource( " << srcPorts << ", " << srcLevelM1D << ", " << freqM1D << ");" << endl;
                    FloatM1D loLevel(1, (IS_SIM) ? -50 : -119.0);
                    RF.SetSource( srcPorts, loLevel, freqM1D); 
 
                    pDigitizer->Path = msrPath;
                    pDigitizer->SetMeasureUser();
                    //IF_TESTER pDigitizer->Prepare();
                    
                    RF.SetSource( srcPorts, srcLevelM1D, freqM1D);
                    
                    REDDRAGON_TRACE_COUT << "TIME.Wait( " << SourceDelay  << SrcRefDigSettleDelay << " );" << endl;
                    IF_TESTER TIME.Wait( SourceDelay + SrcRefDigSettleDelay );
                    
                    DoDebugReadDelay();

                   // REDDRAGON_TRACE_COUT << "RF.StartMeasure( " << msrPorts << " );" << endl;
                   // RF.StartMeasure( msrPorts );
                   //TIME.Wait( samplingWaitS );

                    // set averaging
                    //int nAvgs = 16; // ( (lvlIndex>=numScaMsrLevels-1)  ? 16 : 1 ) ;
                    //FloatM1D sumDigPointReadingsM1D(numMsrPorts,0.0);
                    //for( int nrdg=0; nrdg<nAvgs; nrdg++ )
                    //{
                    //    RF.ReadPower( msrPorts, digPwrRdgM1D, simM1D );
                    //    sumDigPointReadingsM1D += digPwrRdgM1D;
                    //}
                    //digPwrRdgM1D = sumDigPointReadingsM1D / (double)nAvgs;
                    pDigitizer->DumpProperties( ExpandedDatalog);
                    digPwrRdgM1D = pDigitizer->ReadPower( (fIndex==0) ? 10*SourceDelay : 1*SourceDelay );
                    IF_TESTER pDigitizer->ReadOverRangeTimeDomainFreqDomain( ExpandedDatalog, ExpandedDatalog, false);
                    IF_SIM digPwrRdgM1D = srcLevelM1D;
                    REDDRAGON_TRACE_COUT << "srcLevelM1D= " << srcLevelM1D  <<"\t RefPath=" <<  msrPath << "\t digPwrRdgM1D="<< digPwrRdgM1D  <<"\t freqM1D="<<freqM1D <<"Hz"<< " UTP Averages=" << pDigitizer->Averages << endl << endl;

                    correctedLevelM1D = digPwrRdgM1D + digOffsetM1D;
                    REDDRAGON_TRACE_COUT <<" correctedLevelM1D" << correctedLevelM1D << endl << endl;
                }
                else
                {
                    REDDRAGON_TRACE_COUT<<"RF.SetSource( " << srcPorts << ", " << srcLevelM1D << ", " << freqM1D << ");" << endl;
                    RF.SetSource( srcPorts, srcLevelM1D, freqM1D);
                    IF_TESTER TIME.Wait( SourceDelay + 0.6);
                    REDDRAGON_TRACE_COUT << "MeasureAutoCalLoadBoardPower(..) " << endl;
                    IF_TESTER RF.MeasureAutoCalLoadBoardPower( srcPorts , srcLevelM1D, freqM1D, scrPwrSensorRdgM1D, simDataM1D);   //levelS is adjusted to take into account attenuator and fileter in line wit source
                    IF_SIM scrPwrSensorRdgM1D = srcLevelM1D;
                    REDDRAGON_TRACE_COUT << "srcLevelM1D= " << srcLevelM1D << "\t scrPwrSensorRdgM1D="<< scrPwrSensorRdgM1D  <<"\t freqM1D="<<freqM1D <<"Hz"<<endl << endl;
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
                    unsigned int mHzNum = static_cast<unsigned int>(static_cast<int>(freqS/1.0e6 )); 
                    if( mHzNum>10600 ) mHzNum=10600;


                    unsigned int dlogTestID;
                    if (fcNum == 1) 
                       dlogTestID = GetDlogTestID( 0, 0, 1, lvlIndex, 0, 0, 0, 0, mHzNum );
                    else if (fcNum == 9) 
                       dlogTestID = GetDlogTestID( 0, 0, 2, lvlIndex, 0, 0, 0, 0, mHzNum );
                    else
                       dlogTestID = GetDlogTestID( 0, 0, 3, lvlIndex, 0, 0, 0, 0, mHzNum );

                    double dlogValue = correctedLevelM1D[SITE_1][ pinIndex ];
					FloatS dlogValueS = dlogValue;
                    FloatS programmedLevelS = srcLevelM1D[SITE_1][pinIndex];
                    FloatS digCorrectionS = 0.0;
                    FloatS digPwrRdgS = 0.0;
                    FloatS scrPwrSensorRdgS = 0.0;
                    if( useDigCorrection )
                    {
                        digCorrectionS   = digOffsetM1D[SITE_1][pinIndex]; 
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
                    FloatS dlogLoLimS = dlogTargetS - 6;
                    FloatS dlogHiLimS = dlogTargetS + 6;
                    // spr194092 - limits wide open for freq > 8.5GHz
                    if (programmedFreqS > REDDRAGON_MAX_FREQUENCY_SPEC)
                    {
                        dlogTargetS = TR_NO_FLOAT;
                        dlogLoLimS = TR_NO_FLOAT;
                        dlogHiLimS = TR_NO_FLOAT;
                    } 

                    StringS prefixString =  "CalRFSca SrcReferenceMeasurement ";
                    UnsignedS lvlIndexS = UnsignedS(lvlIndex);
                    UnsignedS fIndexS = UnsignedS(fIndex);

                    dlogComment = prefixString
                                + "L" + (lvlIndexS+1).GetText() + "=" + dlogTargetS.GetText() + StringS("dBm at ") 
                                + "F" + (fIndexS+1).GetText() + "=" + (programmedFreqS/1.0e6).GetText() + StringS("MHz");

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

//                    //CRAIG DLog the Offset, see who is moving
//                    dlogValueS = digCorrectionS;
//                    dlogLoLimS = -99.0;
//                    dlogHiLimS = 99.0;
//                    dlogComment += "_DigCorrectionVal";
//                    TaskPass &= pDatalogger->DLog( dlogTestID-1, 
//                                                    dlogPort, 
//                                                    dlogValueS,
//                                                    dlogTargetS, 
//                                                    dlogLoLimS, 
//                                                    dlogHiLimS, 
//                                                    DLOG_SCALE_NONE, 
//                                                    DLOG_UNIT_DBM, 
//                                                    dlogComment, 
//                                                    3, 
//                                                    STDF_RATIO_LINEAR);
                    // show additional info in Factory Mode
                    if( ExpandedDatalog==true )
                    {
                        IntS msrPathI = (int)(msrPath);
                        StringS dlogMessage =       StringS("                                      Programmed Level = ") + dlogTargetS.GetText() + StringS(" dBm\n");
                        if( useDigCorrection )
                            dlogMessage     +=  
                                                StringS("                                      Dig Path         = ") + msrPathI.GetText() + StringS("\n")
                                            +   StringS("                                      Dig Correction   = ") + digCorrectionS.GetText() + StringS(" dB\n")
                                            +   StringS("                                      Dig Reading      = ") + digPwrRdgS.GetText() + StringS(" dBm\n");
                        else
                            dlogMessage     +=  StringS("                                      Mtr Reading      = ") + scrPwrSensorRdgS.GetText() + StringS(" dBm\n");

                        dlogMessage     +=          StringS("                                      Corrected Level  = ") + correctedLevelS.GetText() + StringS(" dBm\n");                    
                        dlogMessage     +=          StringS("                                      Error Corrected  = ") + (correctedLevelS-dlogTargetS).GetText() + StringS(" dB\n\n");                    
                        pDatalogger->DLogTestMessage( 0, dlogMessage );
                    }
                    // Save each port
                    //REDDRAGON_TRACE_COUT << "SetScaSrcRefTable( " << (unsigned int)dlogPortNum << ", " << mHzNum << ", " << (int)srcLvl << ", " << (double)dlogValue << ");" << endl;
                    //SetScaSrcRefTable( (unsigned int)dlogPortNum, mHzNum, (int)srcLvl, (double)dlogValue );
                    REDDRAGON_TRACE_COUT << "SetScaSrcRefTable( " << (unsigned int)dlogPortNum << ", " << mHzNum << ", " << levelNum << ", " << (double)dlogValue << ");" << endl;
                    SetScaSrcRefTable( (unsigned int)dlogPortNum, mHzNum, levelNum, (double)dlogValue );

                } // for pinIndex

                if( tr_sp->reset_flag != EVs_RUN_MODE ) throw std::exception();


            } // for lvlIndex
            
            pDatalogger->DLogTestMessage( 0, "" ); // add blank line to dataviewer after each series of freqM1D

        }// for( fIndex

        // Unlock the Source Path
		//IF_TESTER RF.SetPathMode( srcPorts, RF_PATH_NORMAL );
        //IF_TESTER RF.SetSource( srcPorts, SrcRefLockLevelM1D, SrcRefLockFreqM1D );
        RF.Terminate( srcPorts );
        IF_TESTER ResetMuxesAndPorts();

        REDDRAGON_TRACE_COUT << "Next Ports " << endl;

    } // for( RFCalPortFreqList

    // Dump the RefTable for debug analysis
    StringS fileName = "/tmp/SrcRefTable.txt";

    DumpScaSrcRefTable(fileName);

    REDDRAGON_TRACE_COUT << "RF.DeleteSetup(ScaSrcRefSetup); " << endl;
    RF.DeleteSetup("ScaSrcRefSetup");
    REDDRAGON_TRACE("REDDRAGONBase::MeasureSrcRefLevels()", "EXIT")
} // MeasureSrcRefLevels


bool REDDRAGONBase::isBrickSelected(int brickNum){
    //brick 1 is odd, brick 2 is even
    utl_IPinML iPins = GetTaskConfiguredPins();
    bool isOddBrick = brickNum % 2 != 0;
    for(utl_IPinMLIter iter = iPins.Begin(); !iter.End(); ++iter){
        int const port = (*iter).GetBoardChannel();
        if( (port % 2 != 0) == isOddBrick)
            return true;
    }
    
    return false;
    
}

bool REDDRAGONBase::isPortSelected(int port)
{
    std::set<int> selectedPins;
    utl_IPinML iPins = GetTaskConfiguredPins();
    for (utl_IPinMLIter itr = iPins.Begin(); !itr.End(); ++itr)
    {
        int const port = (*itr).GetBoardChannel();
        selectedPins.emplace(port); 
    }

    if (selectedPins.find(port) == selectedPins.end())
        return false;
    return true;
}

//--------------------------------------------------------------------------------------------------------
void REDDRAGONBase::TaskGroupSetup(REDDRAGON_DIAG_TYPE diagType)                // Hardware setup for Group
{
    // set REDDRAGONBase::ReddragonTrace to communicate to other tasks that they should display verbose task tracing.
    ReddragonTrace = false;
    if(!GetCharParameter("ReddragonTrace", ReddragonTrace)) cout << "ReddragonTrace CharParam Not Found: Default to  " << ReddragonTrace << endl;
    REDDRAGON_TRACE("ReddragonTrace",  ReddragonTrace)

    useAlb = true;
    if(!GetCharParameter("useAlb", useAlb)) cout << "useAlb CharParam Not Found: Default to  " << useAlb << endl;
    REDDRAGON_TRACE("useAlb",  useAlb)

    REDDRAGON_TRACE("REDDRAGONBase::TaskGroupSetup()", "ENTER")
    
    REDDRAGON_TRACE("RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);", "CALL") 
    RFDIAG.SetRFSystem (RF_SYSTEM_REDDRAGON);

    // Digitizer Class instance
    if( pDigitizer==NULL)
    {
        REDDRAGON_TRACE("pDigitizer = new RFFunctions::RFDIAGDigitizer;", "CALL")
        pDigitizer = new RFFunctions::RFDIAGDigitizer;
    }
    REDDRAGON_TRACE_VAL( pDigitizer )
            
    // Characterization CSVFile
    if( pcsvFile==NULL)
    {
        REDDRAGON_TRACE("pcsvFile = new RFFunctions::CSVFile(10);", "CALL")
        pcsvFile = new RFFunctions::CSVFile(10); 
    }
        REDDRAGON_TRACE_VAL( pcsvFile )

    // Characterization CSVFile                                                 
    if( pcsvFile==NULL)
        pcsvFile = new RFFunctions::CSVFile(10);

    // Determine tester mode (using tester or using simulator)
    IsTesterSimulated = SYS.TesterSimulated();

    // Determine if tester type is DMDx or Xseries
    std::string const& systemType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
    IsDMDx = systemType.compare("PHX") == 0;

    FloatS2D freqLevelArrayS2D(RF_SCALAR_SOURCE_VERIFY_FREQUENCY_RANGE_LAST, RF_SCALAR_SOURCE_VERIFY_LEVEL_RANGE_LAST, 0.0);

    // Task Group Hardware setup should be done here.
    if(ReddragonTrace) cout << "Executing -> " << "REDDRAGONBase::TaskGroupSetup(" << diagType << ")" << endl;

    
    if(getenv("REDDRAGON_DCV_VEC_UNIQUE_TESTID_PER_PORT") != NULL)
    {
        UniqueTestIDPerPort = true;  // enables ability to datalog a unique test ID per port when environment variable UNIQUE_TESTID_PER_PORT is defined(csh use setenv, ksh use set of typeset. Undefine in csh using unsetenv or in ksh unset.)
        cout << "UNIQUE_TESTID_PER_PORT is set, UniqueTestIDPerPort = " << UniqueTestIDPerPort  << endl;
    }
    else
    {
        UniqueTestIDPerPort = false;  // enables ability to datalog a unique test ID per port when environment variable UNIQUE_TESTID_PER_PORT is defined(csh use setenv, ksh use set of typeset. Undefine in csh using unsetenv or in ksh unset.)
        if(ReddragonTrace) cout << "UNIQUE_TESTID_PER_PORT is not set, UniqueTestIDPerPort = " << UniqueTestIDPerPort  << endl;
    }

    // set REDDRAGONBase::IgnoreHSBCalibrationState to communicate to other tasks how they should react to uncalibrated HSB(s).
    IgnoreHSBCalibrationState = false;
    if(!GetCharParameter("IgnoreHSBCalibrationState", IgnoreHSBCalibrationState)) cout << "IgnoreHSBCalibrationState CharParam Not Found: Default to  " << IgnoreHSBCalibrationState << endl;
    if(IgnoreHSBCalibrationState) cout << "IgnoreHSBCalibrationState = " << IgnoreHSBCalibrationState << endl;
    REDDRAGON_TRACE("IgnoreHSBCalibrationState", IgnoreHSBCalibrationState)

    // set REDDRAGONBase::RFDumpTrace to communicate to other tasks that they should display verbose RF Dump information tracing.
    RFDumpTrace = false;
    if(!GetCharParameter("RFDumpTrace", RFDumpTrace)) cout << "RFDumpTrace CharParam Not Found: Default to  " << RFDumpTrace << endl;
    if(RFDumpTrace) cout << "RFDumpTrace" << RFDumpTrace << endl;
    REDDRAGON_TRACE("RFDumpTrace", RFDumpTrace)

    // set REDDRAGONBase::DebugReadDelay to communicate to other tasks that for debug purposes they should add delay before making readings
    if(!GetCharParameter("DebugReadDelay", DebugReadDelay)) cout << "DebugReadDelay CharParam Not Found: Default to  " << DebugReadDelay << endl;
    if(DebugReadDelay!=0.0) cout << "DebugReadDelay" << DebugReadDelay << endl;
    REDDRAGON_TRACE("DebugReadDelay", DebugReadDelay)

    // set REDDRAGONBase::TimeTrace to communicate to other tasks that they should display verbose Time information tracing.
    TimeTrace = false;
    if(!GetCharParameter("TimeTrace", TimeTrace)) cout << "TimeTrace CharParam Not Found: Default to  " << TimeTrace << endl;
    if(TimeTrace) cout << "TimeTrace = " << TimeTrace << endl;
    REDDRAGON_TRACE("TimeTrace", TimeTrace)
    
    // set REDDRAGONBase::ForceExternalSourceCal to run the Vaunix cal for every task that requires the Vaunix (rather than run only on first task, and then use the cached values.
    ForceExternalSourceCal = false;
    if(!GetCharParameter("ForceExternalSourceCal", ForceExternalSourceCal)) cout << "ForceExternalSourceCal CharParam Not Found: Default to  " << ForceExternalSourceCal << endl;
    if(ForceExternalSourceCal) cout << "ForceExternalSourceCal = " << ForceExternalSourceCal << endl;
    REDDRAGON_TRACE("ForceExternalSourceCal", ForceExternalSourceCal)

    // set REDDRAGONBase::PlotExternalSourceCalFactors to plot Vaunix calfactors 
    PlotExternalSourceCalFactors = false;
    if(!GetCharParameter("PlotExternalSourceCalFactors", PlotExternalSourceCalFactors)) cout << "PlotExternalSourceCalFactors CharParam Not Found: Default to  " << PlotExternalSourceCalFactors << endl;
    if(PlotExternalSourceCalFactors) cout << "PlotExternalSourceCalFactors = " << PlotExternalSourceCalFactors << endl;
    REDDRAGON_TRACE("PlotExternalSourceCalFactors", PlotExternalSourceCalFactors)

    // Driver trace -- need to put RFDumpTrace after GetCharParameter("RFDumpTrace"
    if(RFDumpTrace) 
        RFDIAG.SetDebug( (RF_DEBUG)(RF_DEBUG_INFO|RF_DEBUG_TRACE|RF_DEBUG_DUMP)  );

    // Set all delays to 0 for simulation
    if(IsTesterSimulated)
    {
        REDDRAGONBase::InitializeDelay = 0.0;    // After RF.Initialize()
        REDDRAGONBase::ALBNoiseOnOffDelay = 0.0; // After making ALB Noise ON/OFF connections
        REDDRAGONBase::ALBConnectDelay = 0.0;   // After making ALB port connections
        REDDRAGONBase::AdjPortDelay = 0.0;      // After making Adjacent Port change
        REDDRAGONBase::SourceDelay = 0.0;       // Measure After SetSource
        REDDRAGONBase::ReflectDelay = 0.0;      // Measure After switching vector port reflection path
        REDDRAGONBase::DigitizerDelay = 0.0;    // Measure After Digitizer change
        REDDRAGONBase::FilterDelay = 0.0;       // Measure After IF Filter Path change

        REDDRAGONBase::NoiseDelay = 0.0;        // Measure After IF Filter Path change

        REDDRAGONBase::DetectorDelay = 0.0;     // Measure After Detector change
        REDDRAGONBase::FrequencyDelay = 0.0;    // Measure After Source frequency change
        REDDRAGONBase::DSADelay = 0.0;          // Measure After RF or IF DSA code change
        REDDRAGONBase::DigiPotDelay = 0.0;      //0.001  Changed by mcollins 20120503 due to failures on mx4  // Measure After RF PA DigiPot code change
        REDDRAGONBase::ExtSourceDelay = 0.0;    //0.030;    // Measure After External source level change
        REDDRAGONBase::ExtFrequencyDelay = 0.0; // Measure After External source frequency change
        REDDRAGONBase::ExtMeterDelay = 0.0;     // Measure After RF source level change to PowerMeter
        REDDRAGONBase::AwgDelay = 0.0;          // After Awg change

        REDDRAGONBase::DebugReadDelay = 0.0;        // when debugging ... delay added after Prepare

        REDDRAGONBase::NoiseMeasureTime = 0.0;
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
    REDDRAGON_TRACE("Initializing the RF Subsystem RF_INITIALIZE_FULL", "CALL")
    if(!using_sim) RF.Initialize();
    if(!using_sim) TIME.Wait(InitializeDelay);

    // make sure we reset the timeout back to 1s
    float tOut = 1000e-3;
    DSP.SetTimeout(tOut);

    // debug
    if(0)
    {
        cout << "@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@ In TaskGroupSetup() after RF.Initialize() @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@" << endl;
        for( unsigned brickNum = 1; brickNum <= 2; ++brickNum ) 
            if (RFDIAG.GetBrickSlot((RF_BRICK)brickNum) != -1)
                RFDIAG.Dump(brickNum);
        cout << "@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@" << endl << endl;
    }

    //--------------------------------------------------------------------------------------------------------------------------------------------------
    // Test system identification strings
    //--------------------------------------------------------------------------------------------------------------------------------------------------
    TesterNameString = getenv("LTX_TESTER");
    for( UnsignedS brickNum = 1; brickNum <= 2; ++brickNum )
    {

        IntS testerBusSlot = RFDIAG.GetBrickSlot((RF_BRICK)((unsigned int)brickNum));
        if(testerBusSlot < 0)
        {
            continue;                   //	if the slot is not there, then don't try for it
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

    REDDRAGON_TRACE("SystemIdentificationWithTaskGroupStartTimeString",  SystemIdentificationWithTaskGroupStartTimeString)

    // Get Global Options ( sets FactoryMode, ResumeCal, ForceFullCal and ExpandedDatalog properties)
    REDDRAGON_TRACE("Get Global Options", "CALL")
    GetGlobalOptions();

    //dlog the REDDRAGON inventory
    X_Series_Inventory();

    // Determine if using the Hummingbird Digitizer
    IsDIGHB = REDDRAGONFunctions::GetDigSlots(DigHBHwType).any();
    REDDRAGON_TRACE("\tIsDIGHB",  IsDIGHB)

    //check DIGHB Board Version and produce an error if it does not meet requirements
    if (IsDIGHB)
    {
        const int maxNumDigSlots = RFDIAG.GetNumDIGs();
        for (int digSlotIndex = 0; digSlotIndex < maxNumDigSlots; digSlotIndex++)
        {
            IntS digTesterBusSlot = RFDIAG.GetDIGSlot(digSlotIndex);

            if (digTesterBusSlot < 0)
            {
                continue;
            }

            std::string boardVersion(SYSTEMDIAG.ReadBoardVersion(digTesterBusSlot));
            int boardVariant = stoi(boardVersion);

            if (IsDMDx)
            {
                if (boardVariant < 1 && !using_sim)
                {
                    TaskSetupPassed = false;
                    TaskPass = false;
                    cout << "--------------------------------------------------------------------------" << endl;
                    cout << "ERROR: Reddragon DCV cannot be run with DIGHB Board Version "<< boardVersion << ". "<<endl;
                    cout << "Version 01 or higher is required." << endl;
                    cout << "Skipping all tasks." << endl;
                    cout << "--------------------------------------------------------------------------" << endl << endl << endl;
                    throw TaskIncompleteException("DIGHB's board being used is not the required version for Red Dragon");
                }
            }
            else
            {
                if (boardVariant < 4  && !using_sim)
                {
                    TaskSetupPassed = false;
                    TaskPass = false;
                    cout << "--------------------------------------------------------------------------" << endl;
                    cout << "ERROR: Reddragon DCV cannot be run with DIGHB Board Version " << boardVersion << ". " << endl;
                    cout << "Version 04 or higher is required." << endl;
                    cout << "Skipping all tasks." << endl;
                    cout << "--------------------------------------------------------------------------" << endl << endl << endl;
                    throw TaskIncompleteException("DIGHB's board being used is not the required version for Red Dragon");
                }
            }
        }
    }

    //Turn on REDDRAGON LoadBoard Power
    REDDRAGON_TRACE("Turning Dut Power On", "CALLS")
    PinM DutPowerPin;
    DutPowerPin = "Slot0_P48V_1"; // required for GAB, it was "SDUP48V1";
    if (DutPowerPin.Valid())  SYS.EnableDUTPower(DutPowerPin);
    DutPowerPin = "Slot0_P15V_1"; // required for GAB, was "SDUP15V1";
    if (DutPowerPin.Valid())  SYS.EnableDUTPower(DutPowerPin); 
    DutPowerPin = "Slot0_P5V_1"; // required for GAB, was "SDUP5V1";
    if(DutPowerPin.Valid())
    {
        SYS.EnableDUTPower(DutPowerPin);
        cout << "Waiting for REDDRAGON LoadBoard Power up(10 seconds)....." << endl;
        if(!using_sim) TIME.Wait(10.0);
    }

    // RF Product Selector Tool: Print out currently active products in this DCV run
    std::vector<std::string> rfProducts = GetRFProductSelectorActiveProducts(); 
    if (rfProducts.size() > 0)
    {
        cout << "RF Calfile Manager Products Selected: ";
        
        for (int i = 0; i < rfProducts.size(); i++)
        {
            cout << rfProducts[i];
            
            if (i != rfProducts.size() - 1) // add , if not last element
                cout << ", ";
        }
        cout << endl << endl;
    }

    // Open the AutoCalLoadBoard and interact with the Operator to install
    REDDRAGON_TRACE("opening Autocal LB", "CALL")
    if( !using_sim) REDDRAGONBase::AutoCalLbStatus = RF.OpenAutoCalLoadBoard();
    REDDRAGON_TRACE("Autocal LB Status",  REDDRAGONBase::AutoCalLbStatus)


    if( !using_sim && REDDRAGONBase::AutoCalLbStatus == RF_AUTOCAL_OK )
    {
        REDDRAGON_TRACE("SetAutoCalLoadBoardExternalSourceOff", "CALLS")
        //TODO: replace when usb error are fixed      RF.SetAutoCalLoadBoardExternalSourceOn();
        //TODO: replace when usb error are fixed      RF.SetAutoCalLoadBoardExternalSource(parkVaunixLevel, parkVaunixFreq);
        //TODO: replace when usb error are fixed      RF.SetAutoCalLoadBoardExternalSourceOff();
        RF.ZeroAutoCalLoadBoardPowerMeters();
    }
    if(!using_sim) TIME.Wait(2e-3);
    
    if(!using_sim)
    {
        ////////////////////////////////////////////////////////
        //Check the Autocal Part number, and then variation, abort if not variation -20 or higher
        BoardInfoStruct eeprom = SYS.ReadDUTBoardInfo(DUT_BOARD_MAIN);
        std::stringstream ss;
        ss << std::setfill('0') << std::setw(3) << eeprom.Prefix << "-" << std::setw(4) << eeprom.PartNumber;
        
        //gives part number without variation
        std::string pn = ss.str();
        
        int variation = eeprom.Variation;
        
        if(useAlb)
        {        
            if (pn != "979-1311" && pn != "979-1365")
            {
                cout << endl;
                cout << "--------------------------------------------------------------------------" << endl;
                cout << "ERROR: AutoCal Loadboard found is not the required version for Reddragon!" << endl << endl << endl;
                cout << "Expected: 979-1311-20 or -21 (XSeries) or 979-1365-20 or -21 (DMDx)" << endl;
                cout << "   Found: " << pn << "-" << std::setw(2) << eeprom.Variation << endl << endl << endl;
                cout << "Reddragon DCV cannot be run with this loadboard. Skipping all tasks." << endl;
                cout << "--------------------------------------------------------------------------" << endl << endl << endl;
                TaskSetupPassed = false;
                TaskPass = false;
                
                throw TaskIncompleteException("Autocal being used is not the required version for Red Dragon");
                
            }
            else
            {
                //we have the right autocal part number, check variation, Reddragon must have at least -20       
                if (variation < 20)
                {
                
                    cout << endl;
                    cout << "--------------------------------------------------------------------------" << endl;
                    cout << "ERROR: AutoCal Loadboard found is not the minimum required variation for Reddragon!" << endl << endl << endl;
                    cout << "       Part Number: " << pn << "-" << std::setw(2) << eeprom.Variation << endl;
                    cout << "Expected Variation: 20 or higher" << endl;
                    cout << "   Variation Found: " << std::setw(2) << variation << endl << endl << endl;
                    cout << "Reddragon DCV cannot be run with this loadboard. Skipping all tasks." << endl;
                    cout << "--------------------------------------------------------------------------" << endl << endl << endl;
                    TaskSetupPassed = false;
                    TaskPass = false;
                    
                    throw TaskIncompleteException("Autocal being used is not the required variation for Red Dragon");
                
                }
          
            }
        }    

    }

    //////////////////////////////////////////////////////////////

    // Disable using the driver delays. DCV programs are to specify the delays.
    // This makes the DCV programs independent of driver delay optimization that will be taking place.
    // Any DCV task that enables driver delays must call TIME.DisableSystemDelays(); in the Task's cleanup method.
    // The system delays are restored/re-enabled as part of TaskGroupCleanup().
    TIME.DisableSystemDelays();

    ClearScaSrcRefTable();
    ClearScaSrcRefTableNew();

    // Do the Diag Specific operations
    switch( diagType )
    {
    case REDDRAGON_DIAG_TYPE_CAL:
        REDDRAGONDiagName = "REDDRAGONCal";   // TODO: create an SPR to request ability to Get from Group Name
        RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL);
        CalPass = true; // initialize static variable &= with TaskPassed in DCVBase

        ContinueOnCheckSetupFail = false;

        // set the REDDRAGONBase::DoGroupSerialMeasure to communicate to the other tasks that they all should perform serial or parallel measurements
        REDDRAGONBase::DoSerialMeasure = false;
        if(!GetCharParameter("DoSerialMeasure", DoSerialMeasure)) cout << "Internal Error: Characaterization Parameter DoSerialMeasure not found, defaulting to " << DoSerialMeasure << endl;
        if(UseServiceFFF || UseDefaultFFF || UseIncrementalFFF) DoSerialMeasure = true; // this will make it easier for manufactring and service when trouble shooting
        if(DoSerialMeasure != false) cout << "DoSerialMeasure = " << DoSerialMeasure <<  endl;

        REDDRAGONBase::AlwaysSaveCalFile = false;
        if(!GetCharParameter("AlwaysSaveCalFile", AlwaysSaveCalFile)) cout << "Internal Error: Characaterization Parameter AlwaysSaveCalFile not found, defaulting to " << AlwaysSaveCalFile << endl;
        if(AlwaysSaveCalFile != false) cout << "AlwaysSaveCalFile = " << AlwaysSaveCalFile <<  endl;

        //---------------------------------------------
        // Override Down Converter properties for debug
        //---------------------------------------------
        REDDRAGONBase::Override_DownConvertCaptureSize = 0;
        if(!GetCharParameter("Override_DownConvertCaptureSize", Override_DownConvertCaptureSize)) cout << "Internal Error: Characaterization Parameter Override_DownConvertCaptureSize not found, defaulting to " << Override_DownConvertCaptureSize << endl;
        if(Override_DownConvertCaptureSize != 0) cout << "Override_DownConvertCaptureSize = " << Override_DownConvertCaptureSize <<  endl;

        REDDRAGONBase::Override_DownConvertIfFreq = 0.0;
        if(!GetCharParameter("Override_DownConvertIfFreq", Override_DownConvertIfFreq)) cout << "Internal Error: Characaterization Parameter Override_DownConvertIfFreq not found, defaulting to " << Override_DownConvertIfFreq << endl;
        if(Override_DownConvertIfFreq != 0.0) cout << "Override_DownConvertIfFreq = " << Override_DownConvertIfFreq <<  endl;

        REDDRAGONBase::Override_DownConvertSampleFreq = 0.0;
        if(!GetCharParameter("Override_DownConvertSampleFreq", Override_DownConvertSampleFreq)) cout << "Internal Error: Characaterization Parameter Override_DownConvertSampleFreq not found, defaulting to " << Override_DownConvertSampleFreq << endl;
        if(Override_DownConvertSampleFreq != 0.0) cout << "Override_DownConvertSampleFreq = " << Override_DownConvertSampleFreq <<  endl;

        REDDRAGONBase::Override_DownConvertNumUtps = 0;
        if(!GetCharParameter("Override_DownConvertNumUtps", Override_DownConvertNumUtps)) cout << "Internal Error: Characaterization Parameter Override_DownConvertNumUtps not found, defaulting to " << Override_DownConvertNumUtps << endl;
        if(Override_DownConvertNumUtps != 0) cout << "Override_DownConvertNumUtps = " << Override_DownConvertNumUtps <<  endl;

        REDDRAGONBase::Override_DownConvertCapturesPerLoop = 0;
        if(!GetCharParameter("Override_DownConvertCapturesPerLoop", Override_DownConvertCapturesPerLoop)) cout << "Internal Error: Characaterization Parameter Override_DownConvertCapturesPerLoop not found, defaulting to " << Override_DownConvertCapturesPerLoop << endl;
        if(Override_DownConvertCapturesPerLoop != 0) cout << "Override_DownConvertCapturesPerLoop = " << Override_DownConvertCapturesPerLoop <<  endl;

        REDDRAGONBase::Override_DownConvertLevelSettleTime = 0.0;
        if(!GetCharParameter("Override_DownConvertLevelSettleTime", Override_DownConvertLevelSettleTime)) cout << "Internal Error: Characaterization Parameter Override_DownConvertLevelSettleTime not found, defaulting to " << Override_DownConvertCapturesPerLoop << endl;
        if(Override_DownConvertLevelSettleTime != 0) cout << "Override_DownConvertLevelSettleTime = " << Override_DownConvertLevelSettleTime <<  endl;

        REDDRAGONBase::DownConvertEnabled = false;
        if(!GetCharParameter("DownConvertEnabled", DownConvertEnabled)) cout << "DownConvertEnabled CharParam Not Found: Default to  " << DownConvertEnabled << endl;
        //if(DownConvertEnabled != true) 
        cout << "DownConvertEnabled = " << DownConvertEnabled <<  endl;

        //---------------------------------------------
        // Warning for incremental / smart calibration, if Installed v/s Calibration board/serial numbers does not match
        //---------------------------------------------
        if ((REDDRAGONBase::ForceFullCal == false) && (CompareCalBoardsToInstalledBoards() == false)) {
            UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Incremental calibration is selected for RedDragon, while mismatch is detected between the last calibrated boards and currently installed boards. Refer to DataViewer for details of mismatch detected. Beware of risks associated with incremental calibration under such conditions. Continuing with incremental calibration.");
        }

        // Configure and set UserCalMode based on ResumeCal, ForceFullCal and DoSerialMeasure properties by diagType
        CalObjStatus = ConfigureCalObject(diagType);

        //add extra records for Autocal PN and SN to be stored in the calfile binary
        pREDDRAGONCalObj->addExtraRecord("Autocal PN", (std::string)REDDRAGONBase::AutocalPN);
        pREDDRAGONCalObj->addExtraRecord("Autocal SN", (std::string)REDDRAGONBase::AutocalSN);

        REDDRAGON_TRACE("CalObjStatus",  CalObjStatus)
        break;

    case REDDRAGON_DIAG_TYPE_CHECK:
        REDDRAGONDiagName = "REDDRAGONCheck";
        RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL);

        // set REDDRAGONBase::ContinueOnCheckSetupFail to communicate to other checker tasks that they should Enable Checker Tests that do not require AutoCalLB.
        ContinueOnCheckSetupFail = false;
        if(!GetCharParameter("ContinueOnCheckSetupFail", ContinueOnCheckSetupFail)) cout << "ContinueOnCheckSetupFail CharParam Not Found: Default to  " << ContinueOnCheckSetupFail << endl;
        if(ContinueOnCheckSetupFail != false) cout << "ContinueOnCheckSetupFail = " << ContinueOnCheckSetupFail <<  endl;
        break;

    case REDDRAGON_DIAG_TYPE_VERIFY:
        REDDRAGONDiagName = "REDDRAGONVerfiy";
        RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_NONE); // turn off the use of nominal cal factors

        ContinueOnCheckSetupFail = false;

        // set the REDDRAGONBase::DoGroupSerialMeasure to communicate to the other tasks that they all should perform serial or parallel measurements
        REDDRAGONBase::DoSerialMeasure = false;
        if(!GetCharParameter("DoSerialMeasure", DoSerialMeasure)) cout << "DoSerialMeasure CharParam Not Found: Default to  " << DoSerialMeasure << endl;
        if(UseServiceFFF || UseDefaultFFF || UseIncrementalFFF) DoSerialMeasure = true;  // this will make it easier for manufactring and service when trouble shooting
        if(DoSerialMeasure != false) cout << "DoSerialMeasure = " << DoSerialMeasure <<  endl;


        if(!GetCharParameter("Enable_HIGH_SNR", Enable_HIGH_SNR)) cout << "Internal Error: Characaterization Parameter Enable_HIGH_SNR not found, defaulting to " << Enable_HIGH_SNR << endl;
        if(Enable_HIGH_SNR != false) cout << "Enable_HIGH_SNR = " << Enable_HIGH_SNR <<  endl;







        // Configure and set UserCalMode based on ResumeCal, ForceFullCal and DoSerialMeasure properties by diagType
        CalObjStatus = ConfigureCalObject(diagType);
        REDDRAGON_TRACE("CalObjStatus",  CalObjStatus)
        // set the Dlin limits for use in Dlin Coverage
        ScalarSourceDlinStep.Resize(RF_SCALAR_SOURCE_Dlin_FREQUENCY_RANGE_LAST, RF_SCALAR_SOURCE_Dlin_LEVEL_RANGE_LAST);
        // get source CW Dlin Coverage limits
        ScalarSourceDlinStep[RF_SCALAR_SOURCE_Dlin_FREQUENCY_10M_300M][RF_SCALAR_SOURCE_Dlin_LEVEL_10_7]  = GetLimits("ScaSrcPaStep_300MHz_10dBm").dlogTargetS;
        ScalarSourceDlinStep[RF_SCALAR_SOURCE_Dlin_FREQUENCY_10M_300M][RF_SCALAR_SOURCE_Dlin_LEVEL_7_4]   = GetLimits("ScaSrcPaStep_300MHz_7dBm").dlogTargetS;
        ScalarSourceDlinStep[RF_SCALAR_SOURCE_Dlin_FREQUENCY_10M_300M][RF_SCALAR_SOURCE_Dlin_LEVEL_4_0]   = GetLimits("ScaSrcPaStep_300MHz_4dBm").dlogTargetS;
        ScalarSourceDlinStep[RF_SCALAR_SOURCE_Dlin_FREQUENCY_10M_300M][RF_SCALAR_SOURCE_Dlin_LEVEL_0_M11] = GetLimits("ScaSrcPaStep_300MHz_0dBm").dlogTargetS;
        
        ScalarSourceDlinStep[RF_SCALAR_SOURCE_Dlin_FREQUENCY_300M_600M][RF_SCALAR_SOURCE_Dlin_LEVEL_10_7]  = GetLimits("ScaSrcPaStep_600MHz_10dBm").dlogTargetS;
        ScalarSourceDlinStep[RF_SCALAR_SOURCE_Dlin_FREQUENCY_300M_600M][RF_SCALAR_SOURCE_Dlin_LEVEL_7_4]   = GetLimits("ScaSrcPaStep_600MHz_7dBm").dlogTargetS;
        ScalarSourceDlinStep[RF_SCALAR_SOURCE_Dlin_FREQUENCY_300M_600M][RF_SCALAR_SOURCE_Dlin_LEVEL_4_0]   = GetLimits("ScaSrcPaStep_600MHz_4dBm").dlogTargetS;
        ScalarSourceDlinStep[RF_SCALAR_SOURCE_Dlin_FREQUENCY_300M_600M][RF_SCALAR_SOURCE_Dlin_LEVEL_0_M11] = GetLimits("ScaSrcPaStep_600MHz_0dBm").dlogTargetS;
                                                                                                                                                   
        ScalarSourceDlinStep[RF_SCALAR_SOURCE_Dlin_FREQUENCY_600M_1000M][RF_SCALAR_SOURCE_Dlin_LEVEL_10_7]  = GetLimits("ScaSrcPaStep_1000MHz_10dBm").dlogTargetS;
        ScalarSourceDlinStep[RF_SCALAR_SOURCE_Dlin_FREQUENCY_600M_1000M][RF_SCALAR_SOURCE_Dlin_LEVEL_7_4]   = GetLimits("ScaSrcPaStep_1000MHz_7dBm").dlogTargetS;
        ScalarSourceDlinStep[RF_SCALAR_SOURCE_Dlin_FREQUENCY_600M_1000M][RF_SCALAR_SOURCE_Dlin_LEVEL_4_0]   = GetLimits("ScaSrcPaStep_1000MHz_4dBm").dlogTargetS;
        ScalarSourceDlinStep[RF_SCALAR_SOURCE_Dlin_FREQUENCY_600M_1000M][RF_SCALAR_SOURCE_Dlin_LEVEL_0_M11] = GetLimits("ScaSrcPaStep_1000MHz_0dBm").dlogTargetS;
                                                                                                                                                     
        ScalarSourceDlinStep[RF_SCALAR_SOURCE_Dlin_FREQUENCY_1000M_3000M][RF_SCALAR_SOURCE_Dlin_LEVEL_10_7]  = GetLimits("ScaSrcPaStep_3000MHz_10dBm").dlogTargetS;
        ScalarSourceDlinStep[RF_SCALAR_SOURCE_Dlin_FREQUENCY_1000M_3000M][RF_SCALAR_SOURCE_Dlin_LEVEL_7_4]   = GetLimits("ScaSrcPaStep_3000MHz_7dBm").dlogTargetS;
        ScalarSourceDlinStep[RF_SCALAR_SOURCE_Dlin_FREQUENCY_1000M_3000M][RF_SCALAR_SOURCE_Dlin_LEVEL_4_0]   = GetLimits("ScaSrcPaStep_3000MHz_4dBm").dlogTargetS;
        ScalarSourceDlinStep[RF_SCALAR_SOURCE_Dlin_FREQUENCY_1000M_3000M][RF_SCALAR_SOURCE_Dlin_LEVEL_0_M11] = GetLimits("ScaSrcPaStep_3000MHz_0dBm").dlogTargetS;
                                                                                                               
        ScalarSourceDlinStep[RF_SCALAR_SOURCE_Dlin_FREQUENCY_3000M_4200M][RF_SCALAR_SOURCE_Dlin_LEVEL_10_7]  = GetLimits("ScaSrcPaStep_4200MHz_10dBm").dlogTargetS;
        ScalarSourceDlinStep[RF_SCALAR_SOURCE_Dlin_FREQUENCY_3000M_4200M][RF_SCALAR_SOURCE_Dlin_LEVEL_7_4]   = GetLimits("ScaSrcPaStep_4200MHz_7dBm").dlogTargetS;
        ScalarSourceDlinStep[RF_SCALAR_SOURCE_Dlin_FREQUENCY_3000M_4200M][RF_SCALAR_SOURCE_Dlin_LEVEL_4_0]   = GetLimits("ScaSrcPaStep_4200MHz_4dBm").dlogTargetS;
        ScalarSourceDlinStep[RF_SCALAR_SOURCE_Dlin_FREQUENCY_3000M_4200M][RF_SCALAR_SOURCE_Dlin_LEVEL_0_M11] = GetLimits("ScaSrcPaStep_4200MHz_0dBm").dlogTargetS;
                                                                                                               
        ScalarSourceDlinStep[RF_SCALAR_SOURCE_Dlin_FREQUENCY_4200M_5500M][RF_SCALAR_SOURCE_Dlin_LEVEL_10_7]  = GetLimits("ScaSrcPaStep_5500MHz_10dBm").dlogTargetS;
        ScalarSourceDlinStep[RF_SCALAR_SOURCE_Dlin_FREQUENCY_4200M_5500M][RF_SCALAR_SOURCE_Dlin_LEVEL_7_4]   = GetLimits("ScaSrcPaStep_5500MHz_7dBm").dlogTargetS;
        ScalarSourceDlinStep[RF_SCALAR_SOURCE_Dlin_FREQUENCY_4200M_5500M][RF_SCALAR_SOURCE_Dlin_LEVEL_4_0]   = GetLimits("ScaSrcPaStep_5500MHz_4dBm").dlogTargetS;
        ScalarSourceDlinStep[RF_SCALAR_SOURCE_Dlin_FREQUENCY_4200M_5500M][RF_SCALAR_SOURCE_Dlin_LEVEL_0_M11] = GetLimits("ScaSrcPaStep_5500MHz_0dBm").dlogTargetS;
                                                                                                               
        ScalarSourceDlinStep[RF_SCALAR_SOURCE_Dlin_FREQUENCY_5500M_6000M][RF_SCALAR_SOURCE_Dlin_LEVEL_10_7]  = GetLimits("ScaSrcPaStep_6000MHz_10dBm").dlogTargetS;
        ScalarSourceDlinStep[RF_SCALAR_SOURCE_Dlin_FREQUENCY_5500M_6000M][RF_SCALAR_SOURCE_Dlin_LEVEL_7_4]   = GetLimits("ScaSrcPaStep_6000MHz_7dBm").dlogTargetS;
        ScalarSourceDlinStep[RF_SCALAR_SOURCE_Dlin_FREQUENCY_5500M_6000M][RF_SCALAR_SOURCE_Dlin_LEVEL_4_0]   = GetLimits("ScaSrcPaStep_6000MHz_4dBm").dlogTargetS;
        ScalarSourceDlinStep[RF_SCALAR_SOURCE_Dlin_FREQUENCY_5500M_6000M][RF_SCALAR_SOURCE_Dlin_LEVEL_0_M11] = GetLimits("ScaSrcPaStep_6000MHz_0dBm").dlogTargetS;
                                                                                                               
        ScalarSourceDlinStep[RF_SCALAR_SOURCE_Dlin_FREQUENCY_6000M_8500M][RF_SCALAR_SOURCE_Dlin_LEVEL_10_7]  = GetLimits("ScaSrcPaStep_8500MHz_10dBm").dlogTargetS;
        ScalarSourceDlinStep[RF_SCALAR_SOURCE_Dlin_FREQUENCY_6000M_8500M][RF_SCALAR_SOURCE_Dlin_LEVEL_7_4]   = GetLimits("ScaSrcPaStep_8500MHz_7dBm").dlogTargetS;
        ScalarSourceDlinStep[RF_SCALAR_SOURCE_Dlin_FREQUENCY_6000M_8500M][RF_SCALAR_SOURCE_Dlin_LEVEL_4_0]   = GetLimits("ScaSrcPaStep_8500MHz_4dBm").dlogTargetS;
        ScalarSourceDlinStep[RF_SCALAR_SOURCE_Dlin_FREQUENCY_6000M_8500M][RF_SCALAR_SOURCE_Dlin_LEVEL_0_M11] = GetLimits("ScaSrcPaStep_8500MHz_0dBm").dlogTargetS;
        
        ScalarSourceDlinStep[RF_SCALAR_SOURCE_Dlin_FREQUENCY_8500M_10000M][RF_SCALAR_SOURCE_Dlin_LEVEL_10_7]  = GetLimits("ScaSrcPaStep_10000MHz_10dBm").dlogTargetS;
        ScalarSourceDlinStep[RF_SCALAR_SOURCE_Dlin_FREQUENCY_8500M_10000M][RF_SCALAR_SOURCE_Dlin_LEVEL_7_4]   = GetLimits("ScaSrcPaStep_10000MHz_7dBm").dlogTargetS;
        ScalarSourceDlinStep[RF_SCALAR_SOURCE_Dlin_FREQUENCY_8500M_10000M][RF_SCALAR_SOURCE_Dlin_LEVEL_4_0]   = GetLimits("ScaSrcPaStep_10000MHz_4dBm").dlogTargetS;
        ScalarSourceDlinStep[RF_SCALAR_SOURCE_Dlin_FREQUENCY_8500M_10000M][RF_SCALAR_SOURCE_Dlin_LEVEL_0_M11] = GetLimits("ScaSrcPaStep_10000MHz_0dBm").dlogTargetS;
                                                                                                               
        // set the Dlin limits for use in verify
        ScalarSourceVerifyTolerance.Resize(RF_SCALAR_SOURCE_VERIFY_MODE_LAST, freqLevelArrayS2D);
        // get source CW limits
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_100M][RF_SCALAR_SOURCE_VERIFY_LEVEL_10_7] = GetTolerance("ScaSrcCwTol_100MHz_10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_100M][RF_SCALAR_SOURCE_VERIFY_LEVEL_7_4] = GetTolerance("ScaSrcCwTol_100MHz_7dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_100M][RF_SCALAR_SOURCE_VERIFY_LEVEL_4_0] = GetTolerance("ScaSrcCwTol_100MHz_4dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_100M][RF_SCALAR_SOURCE_VERIFY_LEVEL_0_M10] = GetTolerance("ScaSrcCwTol_100MHz_0dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_100M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M10_M20] = GetTolerance("ScaSrcCwTol_100MHz_M10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_100M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M20_M40] = GetTolerance("ScaSrcCwTol_100MHz_M20dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_100M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M40_M60] = GetTolerance("ScaSrcCwTol_100MHz_M40dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_100M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M60_M80] = GetTolerance("ScaSrcCwTol_100MHz_M60dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_100M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M80_M100] = GetTolerance("ScaSrcCwTol_100MHz_M80dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_100M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M100] = GetTolerance("ScaSrcCwTol_100MHz_M100dBm");
        
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_100M_300M][RF_SCALAR_SOURCE_VERIFY_LEVEL_10_7] = GetTolerance("ScaSrcCwTol_300MHz_10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_100M_300M][RF_SCALAR_SOURCE_VERIFY_LEVEL_7_4] = GetTolerance("ScaSrcCwTol_300MHz_7dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_100M_300M][RF_SCALAR_SOURCE_VERIFY_LEVEL_4_0] = GetTolerance("ScaSrcCwTol_300MHz_4dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_100M_300M][RF_SCALAR_SOURCE_VERIFY_LEVEL_0_M10] = GetTolerance("ScaSrcCwTol_300MHz_0dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_100M_300M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M10_M20] = GetTolerance("ScaSrcCwTol_300MHz_M10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_100M_300M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M20_M40] = GetTolerance("ScaSrcCwTol_300MHz_M20dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_100M_300M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M40_M60] = GetTolerance("ScaSrcCwTol_300MHz_M40dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_100M_300M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M60_M80] = GetTolerance("ScaSrcCwTol_300MHz_M60dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_100M_300M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M80_M100] = GetTolerance("ScaSrcCwTol_300MHz_M80dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_100M_300M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M100] = GetTolerance("ScaSrcCwTol_300MHz_M100dBm");

        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_300M_600M][RF_SCALAR_SOURCE_VERIFY_LEVEL_10_7] = GetTolerance("ScaSrcCwTol_600MHz_10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_300M_600M][RF_SCALAR_SOURCE_VERIFY_LEVEL_7_4] = GetTolerance("ScaSrcCwTol_600MHz_7dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_300M_600M][RF_SCALAR_SOURCE_VERIFY_LEVEL_4_0] = GetTolerance("ScaSrcCwTol_600MHz_4dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_300M_600M][RF_SCALAR_SOURCE_VERIFY_LEVEL_0_M10] = GetTolerance("ScaSrcCwTol_600MHz_0dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_300M_600M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M10_M20] = GetTolerance("ScaSrcCwTol_600MHz_M10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_300M_600M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M20_M40] = GetTolerance("ScaSrcCwTol_600MHz_M20dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_300M_600M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M40_M60] = GetTolerance("ScaSrcCwTol_600MHz_M40dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_300M_600M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M60_M80] = GetTolerance("ScaSrcCwTol_600MHz_M60dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_300M_600M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M80_M100] = GetTolerance("ScaSrcCwTol_600MHz_M80dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_300M_600M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M100] = GetTolerance("ScaSrcCwTol_600MHz_M100dBm");

        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_600M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_10_7] = GetTolerance("ScaSrcCwTol_1GHz_10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_600M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_7_4] = GetTolerance("ScaSrcCwTol_1GHz_7dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_600M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_4_0] = GetTolerance("ScaSrcCwTol_1GHz_4dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_600M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_0_M10] = GetTolerance("ScaSrcCwTol_1GHz_0dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_600M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M10_M20] = GetTolerance("ScaSrcCwTol_1GHz_M10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_600M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M20_M40] = GetTolerance("ScaSrcCwTol_1GHz_M20dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_600M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M40_M60] = GetTolerance("ScaSrcCwTol_1GHz_M40dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_600M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M60_M80] = GetTolerance("ScaSrcCwTol_1GHz_M60dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_600M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M80_M100] = GetTolerance("ScaSrcCwTol_1GHz_M80dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_600M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M100] = GetTolerance("ScaSrcCwTol_1GHz_M100dBm");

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
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_100M][RF_SCALAR_SOURCE_VERIFY_LEVEL_10_7] = GetTolerance("ScaSrc2ToneTol_100MHz_10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_100M][RF_SCALAR_SOURCE_VERIFY_LEVEL_7_4] = GetTolerance("ScaSrc2ToneTol_100MHz_7dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_100M][RF_SCALAR_SOURCE_VERIFY_LEVEL_4_0] = GetTolerance("ScaSrc2ToneTol_100MHz_4dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_100M][RF_SCALAR_SOURCE_VERIFY_LEVEL_0_M10] = GetTolerance("ScaSrc2ToneTol_100MHz_0dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_100M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M10_M20] = GetTolerance("ScaSrc2ToneTol_100MHz_M10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_100M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M20_M40] = GetTolerance("ScaSrc2ToneTol_100MHz_M20dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_100M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M40_M60] = GetTolerance("ScaSrc2ToneTol_100MHz_M40dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_100M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M60_M80] = GetTolerance("ScaSrc2ToneTol_100MHz_M60dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_100M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M80_M100] = GetTolerance("ScaSrc2ToneTol_100MHz_M80dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_100M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M100] = GetTolerance("ScaSrc2ToneTol_100MHz_M100dBm");
        
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_100M_300M][RF_SCALAR_SOURCE_VERIFY_LEVEL_10_7] = GetTolerance("ScaSrc2ToneTol_300MHz_10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_100M_300M][RF_SCALAR_SOURCE_VERIFY_LEVEL_7_4] = GetTolerance("ScaSrc2ToneTol_300MHz_7dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_100M_300M][RF_SCALAR_SOURCE_VERIFY_LEVEL_4_0] = GetTolerance("ScaSrc2ToneTol_300MHz_4dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_100M_300M][RF_SCALAR_SOURCE_VERIFY_LEVEL_0_M10] = GetTolerance("ScaSrc2ToneTol_300MHz_0dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_100M_300M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M10_M20] = GetTolerance("ScaSrc2ToneTol_300MHz_M10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_100M_300M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M20_M40] = GetTolerance("ScaSrc2ToneTol_300MHz_M20dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_100M_300M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M40_M60] = GetTolerance("ScaSrc2ToneTol_300MHz_M40dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_100M_300M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M60_M80] = GetTolerance("ScaSrc2ToneTol_300MHz_M60dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_100M_300M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M80_M100] = GetTolerance("ScaSrc2ToneTol_300MHz_M80dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_100M_300M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M100] = GetTolerance("ScaSrc2ToneTol_300MHz_M100dBm");

        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_300M_600M][RF_SCALAR_SOURCE_VERIFY_LEVEL_10_7] = GetTolerance("ScaSrc2ToneTol_600MHz_10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_300M_600M][RF_SCALAR_SOURCE_VERIFY_LEVEL_7_4] = GetTolerance("ScaSrc2ToneTol_600MHz_7dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_300M_600M][RF_SCALAR_SOURCE_VERIFY_LEVEL_4_0] = GetTolerance("ScaSrc2ToneTol_600MHz_4dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_300M_600M][RF_SCALAR_SOURCE_VERIFY_LEVEL_0_M10] = GetTolerance("ScaSrc2ToneTol_600MHz_0dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_300M_600M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M10_M20] = GetTolerance("ScaSrc2ToneTol_600MHz_M10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_300M_600M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M20_M40] = GetTolerance("ScaSrc2ToneTol_600MHz_M20dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_300M_600M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M40_M60] = GetTolerance("ScaSrc2ToneTol_600MHz_M40dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_300M_600M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M60_M80] = GetTolerance("ScaSrc2ToneTol_600MHz_M60dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_300M_600M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M80_M100] = GetTolerance("ScaSrc2ToneTol_600MHz_M80dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_300M_600M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M100] = GetTolerance("ScaSrc2ToneTol_600MHz_M100dBm");

        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_600M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_10_7] = GetTolerance("ScaSrc2ToneTol_1GHz_10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_600M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_7_4] = GetTolerance("ScaSrc2ToneTol_1GHz_7dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_600M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_4_0] = GetTolerance("ScaSrc2ToneTol_1GHz_4dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_600M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_0_M10] = GetTolerance("ScaSrc2ToneTol_1GHz_0dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_600M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M10_M20] = GetTolerance("ScaSrc2ToneTol_1GHz_M10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_600M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M20_M40] = GetTolerance("ScaSrc2ToneTol_1GHz_M20dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_600M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M40_M60] = GetTolerance("ScaSrc2ToneTol_1GHz_M40dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_600M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M60_M80] = GetTolerance("ScaSrc2ToneTol_1GHz_M60dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_600M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M80_M100] = GetTolerance("ScaSrc2ToneTol_1GHz_M80dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_600M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M100] = GetTolerance("ScaSrc2ToneTol_1GHz_M100dBm");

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

        if(ReddragonTrace)
        {
            for( int m = 0; m <= RF_SCALAR_SOURCE_VERIFY_MODE_2TONE; m++ ) for( int fi = 0; fi <= RF_SCALAR_SOURCE_VERIFY_FREQUENCY_6G_8G; fi++ ) for( int li = 0; li <= RF_SCALAR_SOURCE_VERIFY_LEVEL_M100; li++ ) cout << "ScalarSourceVerifyTolerance[" << m << "]["  << fi << "][" << li << "] = " << ScalarSourceVerifyTolerance[m][fi][li] << endl;
        }

        ScalarMeasureVerifyTolerance.Resize(RF_SCALAR_MEASURE_VERIFY_FREQUENCY_RANGE_LAST, RF_SCALAR_MEASURE_VERIFY_LEVEL_RANGE_LAST);
        ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_10M_100M][RF_SCALAR_MEASURE_VERIFY_LEVEL_23_19]   = GetTolerance("ScaMsrTol_100MHz_23dBm");
        ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_10M_100M][RF_SCALAR_MEASURE_VERIFY_LEVEL_19_3]    = GetTolerance("ScaMsrTol_100MHz_19dBm");
        ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_10M_100M][RF_SCALAR_MEASURE_VERIFY_LEVEL_3_M12]   = GetTolerance("ScaMsrTol_100MHz_3dBm");
        ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_10M_100M][RF_SCALAR_MEASURE_VERIFY_LEVEL_M12_M27] = GetTolerance("ScaMsrTol_100MHz_M12dBm");
        ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_10M_100M][RF_SCALAR_MEASURE_VERIFY_LEVEL_M27_M42] = GetTolerance("ScaMsrTol_100MHz_M27dBm");
        ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_10M_100M][RF_SCALAR_MEASURE_VERIFY_LEVEL_M42_M57] = GetTolerance("ScaMsrTol_100MHz_M42dBm");
        ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_10M_100M][RF_SCALAR_MEASURE_VERIFY_LEVEL_M57]     = GetTolerance("ScaMsrTol_100MHz_M57dBm");

        ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_100M_300M][RF_SCALAR_MEASURE_VERIFY_LEVEL_23_19]   = GetTolerance("ScaMsrTol_300MHz_23dBm");
        ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_100M_300M][RF_SCALAR_MEASURE_VERIFY_LEVEL_19_3]    = GetTolerance("ScaMsrTol_300MHz_19dBm");
        ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_100M_300M][RF_SCALAR_MEASURE_VERIFY_LEVEL_3_M12]   = GetTolerance("ScaMsrTol_300MHz_3dBm");
        ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_100M_300M][RF_SCALAR_MEASURE_VERIFY_LEVEL_M12_M27] = GetTolerance("ScaMsrTol_300MHz_M12dBm");
        ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_100M_300M][RF_SCALAR_MEASURE_VERIFY_LEVEL_M27_M42] = GetTolerance("ScaMsrTol_300MHz_M27dBm");
        ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_100M_300M][RF_SCALAR_MEASURE_VERIFY_LEVEL_M42_M57] = GetTolerance("ScaMsrTol_300MHz_M42dBm");
        ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_100M_300M][RF_SCALAR_MEASURE_VERIFY_LEVEL_M57]     = GetTolerance("ScaMsrTol_300MHz_M57dBm");

        ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_300M_600M][RF_SCALAR_MEASURE_VERIFY_LEVEL_23_19]   = GetTolerance("ScaMsrTol_600MHz_23dBm");
        ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_300M_600M][RF_SCALAR_MEASURE_VERIFY_LEVEL_19_3]    = GetTolerance("ScaMsrTol_600MHz_19dBm");
        ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_300M_600M][RF_SCALAR_MEASURE_VERIFY_LEVEL_3_M12]   = GetTolerance("ScaMsrTol_600MHz_3dBm");
        ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_300M_600M][RF_SCALAR_MEASURE_VERIFY_LEVEL_M12_M27] = GetTolerance("ScaMsrTol_600MHz_M12dBm");
        ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_300M_600M][RF_SCALAR_MEASURE_VERIFY_LEVEL_M27_M42] = GetTolerance("ScaMsrTol_600MHz_M27dBm");
        ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_300M_600M][RF_SCALAR_MEASURE_VERIFY_LEVEL_M42_M57] = GetTolerance("ScaMsrTol_600MHz_M42dBm");
        ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_300M_600M][RF_SCALAR_MEASURE_VERIFY_LEVEL_M57]     = GetTolerance("ScaMsrTol_600MHz_M57dBm");

        ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_600M_1G][RF_SCALAR_MEASURE_VERIFY_LEVEL_23_19]   = GetTolerance("ScaMsrTol_1GHz_23dBm");
        ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_600M_1G][RF_SCALAR_MEASURE_VERIFY_LEVEL_19_3]    = GetTolerance("ScaMsrTol_1GHz_19dBm");
        ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_600M_1G][RF_SCALAR_MEASURE_VERIFY_LEVEL_3_M12]   = GetTolerance("ScaMsrTol_1GHz_3dBm");
        ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_600M_1G][RF_SCALAR_MEASURE_VERIFY_LEVEL_M12_M27] = GetTolerance("ScaMsrTol_1GHz_M12dBm");
        ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_600M_1G][RF_SCALAR_MEASURE_VERIFY_LEVEL_M27_M42] = GetTolerance("ScaMsrTol_1GHz_M27dBm");
        ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_600M_1G][RF_SCALAR_MEASURE_VERIFY_LEVEL_M42_M57] = GetTolerance("ScaMsrTol_1GHz_M42dBm");
        ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_600M_1G][RF_SCALAR_MEASURE_VERIFY_LEVEL_M57]     = GetTolerance("ScaMsrTol_1GHz_M57dBm");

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

        ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_6G_8500M][RF_SCALAR_MEASURE_VERIFY_LEVEL_23_19]   = GetTolerance("ScaMsrTol_8500MHz_23dBm");
        ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_6G_8500M][RF_SCALAR_MEASURE_VERIFY_LEVEL_19_3]    = GetTolerance("ScaMsrTol_8500MHz_19dBm");
        ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_6G_8500M][RF_SCALAR_MEASURE_VERIFY_LEVEL_3_M12]   = GetTolerance("ScaMsrTol_8500MHz_3dBm");
        ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_6G_8500M][RF_SCALAR_MEASURE_VERIFY_LEVEL_M12_M27] = GetTolerance("ScaMsrTol_8500MHz_M12dBm");
        ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_6G_8500M][RF_SCALAR_MEASURE_VERIFY_LEVEL_M27_M42] = GetTolerance("ScaMsrTol_8500MHz_M27dBm");
        ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_6G_8500M][RF_SCALAR_MEASURE_VERIFY_LEVEL_M42_M57] = GetTolerance("ScaMsrTol_8500MHz_M42dBm");
        ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_6G_8500M][RF_SCALAR_MEASURE_VERIFY_LEVEL_M57]     = GetTolerance("ScaMsrTol_8500MHz_M57dBm");

        ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_8500M_10G][RF_SCALAR_MEASURE_VERIFY_LEVEL_23_19]   = GetTolerance("ScaMsrTol_10GHz_23dBm");
        ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_8500M_10G][RF_SCALAR_MEASURE_VERIFY_LEVEL_19_3]    = GetTolerance("ScaMsrTol_10GHz_19dBm");
        ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_8500M_10G][RF_SCALAR_MEASURE_VERIFY_LEVEL_3_M12]   = GetTolerance("ScaMsrTol_10GHz_3dBm");
        ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_8500M_10G][RF_SCALAR_MEASURE_VERIFY_LEVEL_M12_M27] = GetTolerance("ScaMsrTol_10GHz_M12dBm");
        ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_8500M_10G][RF_SCALAR_MEASURE_VERIFY_LEVEL_M27_M42] = GetTolerance("ScaMsrTol_10GHz_M27dBm");
        ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_8500M_10G][RF_SCALAR_MEASURE_VERIFY_LEVEL_M42_M57] = GetTolerance("ScaMsrTol_10GHz_M42dBm");
        ScalarMeasureVerifyTolerance[RF_SCALAR_MEASURE_VERIFY_FREQUENCY_8500M_10G][RF_SCALAR_MEASURE_VERIFY_LEVEL_M57]     = GetTolerance("ScaMsrTol_10GHz_M57dBm");


        if(ReddragonTrace)
        {
            for( int fi = 0; fi < RF_SCALAR_MEASURE_VERIFY_FREQUENCY_RANGE_LAST; fi++ ) 
                for( int li = 0; li < RF_SCALAR_MEASURE_VERIFY_LEVEL_RANGE_LAST; li++ ) 
                    cout << "ScalarMeasureVerifyTolerance[" << fi << "][" << li << "] = " << ScalarMeasureVerifyTolerance[fi][li] << endl;
        }

        break;

    case REDDRAGON_DIAG_TYPE_DEV:
        REDDRAGONDiagName = "REDDRAGONDev";
        break;

    default:
        REDDRAGONDiagName = "REDDRAGONUnknown";
        break;
    } // switch diagType

    REDDRAGON_TRACE("REDDRAGONBase::TaskGroupSetup()", "EXIT")
} // TaskGroupSetup

//--------------------------------------------------------------------------------------------------------
void REDDRAGONBase::TaskGroupCleanup(bool is_reset, REDDRAGON_DIAG_TYPE diagType) // Cleanup hardware for Group
{
    REDDRAGON_TRACE("REDDRAGONBase::TaskGroupCleanup()", "ENTER")

    // Task Group Hardware cleanup should be done here.

    if(REDDRAGONBase::AutoCalLbStatus == RF_AUTOCAL_OK && !using_sim)
    {
        REDDRAGON_TRACE("SetAutoCalLoadBoardExternalSourceOff", "")
    	if(!using_sim) RF.SetAutoCalLoadBoardExternalSourceOff();  //Always disable the Vaunix
    }
    if(!using_sim) TIME.Wait(2e-3);

    // Close that AutoCalLoadBoard
    REDDRAGON_TRACE("RF.CloseAutoCalLoadBoard();", "CALL")
    if(!using_sim  && useAlb) REDDRAGONBase::AutoCalLbStatus = RF.CloseAutoCalLoadBoard();
    REDDRAGON_TRACE("AutoCalLbStatus",  REDDRAGONBase::AutoCalLbStatus)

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
    REDDRAGON_TRACE("RF.Initialize();", "CALL")
    // The system delays were disabled as part of TaskGroupSetup() and are getting reset/restored here.
    TIME.EnableSystemDelays();
    if(!using_sim) RF.Initialize();
    if(!using_sim) TIME.Wait(InitializeDelay);
    
    // To ensure if KS is installed, its Pickering switch is connected back to internal AWG and not leaving KS AWG connected
    const BoolS value(false);
    UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager("rf")->WriteProperty(UTL_RF_PR_RF_AWG_EXTERNAL, value);

    switch( diagType )
    {

    case REDDRAGON_DIAG_TYPE_CAL:
        time_t saveStartTime, saveEndTime;
        if(CalPass == true || AlwaysSaveCalFile == true)
        {
            cout << endl << "Saving CalFile. Please Wait." << endl;
            time(&saveStartTime);
            pREDDRAGONCalObj->Save(true, CalPass, AlwaysSaveCalFile);
            time(&saveEndTime);
            double saveTime = difftime(saveEndTime, saveStartTime);
            if(CalPass == false) cout << "Calibration Failed: " << endl << "CalFile Saved Anyway. Save time = " << saveTime << " sec" << endl;
            else cout << "Calibration Passed: " << endl << "CalFile Saved. Save time = " << saveTime << " sec" << endl;
            
            // when cal passes, update RF Cal Selector Active File with cal date and RD Brick S/Ns used
            UpdateRFProductSelectorFile();
            
        }
        else
        {
            cout << endl << "Calibration Failed: " << endl << "CalFile Not Saved." << endl;
            pREDDRAGONCalObj->Save(true, CalPass, AlwaysSaveCalFile);

        }

        break;
    case REDDRAGON_DIAG_TYPE_CHECK:
        break;
    case REDDRAGON_DIAG_TYPE_VERIFY:
        break;
    case REDDRAGON_DIAG_TYPE_DEV:
        break;
    default:
        break;
    }
    
    // Digitizer Class delete
    //if( pDigitizer!=NULL)
    //        delete pDigitizer;

    // Digitizer Class delete
    //if( pcsvFile!=NULL)
    //        delete pcsvFile;

    // Driver Trace OFF
    if(RFDumpTrace) RFDIAG.SetDebug(RF_DEBUG_OFF);

#if 0
    // DO ***NOT*** enable this code unless you are going to resolve
    // the problems it causes, such as failures in 2nd and subsequent
    // runs when looping on DMDx systems.  (SPR 179209)
    // This code was commented out in RF32:
    //      "not doing this until we find a solid solution"
    // (no indication of what the problem was)
    // Get approval from Dick McCarthy and Tim Hallock before putting back.

    //Turn off REDDRAGON LoadBoard Power
    REDDRAGON_TRACE("Turning DUT Power Off", "CALLS")
    PinM DutPowerPin;
    DutPowerPin = "Slot0_P48V_1"; // required for GAB, it was "SDUP48V1";
    if (DutPowerPin.Valid()) 
    {
       SYS.DisableDUTPower(DutPowerPin);
       REDDRAGON_TRACE("P48V_1", "TURNED OFF")
    }
    DutPowerPin = "Slot0_P15V_1"; // required for GAB, was "SDUP15V1";
    if (DutPowerPin.Valid()) 
    {
       SYS.DisableDUTPower(DutPowerPin);
       REDDRAGON_TRACE("P15V_1", "TURNED OFF")
    }
    DutPowerPin = "Slot0_P5V_1"; // required for GAB, was "SDUP5V1";
    if(DutPowerPin.Valid())
    {
        SYS.DisableDUTPower(DutPowerPin);
        REDDRAGON_TRACE("P5V_1", "TURNED OFF")
    }
#endif

    REDDRAGON_TRACE("REDDRAGONBase::TaskGroupCleanup()", "EXIT")
} // TaskGroupCleanup

// Check that the Autoloadbord 10MHz cable is connected
// Modeled after the checker PortModule task IF_RF distribution test
//--------------------------------------------------------------------------------------------------------
bool REDDRAGONBase::CheckAutoLB10MHzCable()
{
    REDDRAGON_TRACE("REDDRAGONBase::CheckAutoLB10MHzCable()", "ENTER")
    bool rtnBool = true;

    // Connect the Autoloadboard External Source to the port digitizer.
    // Make the resolution binwidth small so if the 10MHz cable is not connected the signal will not be in the correct bin.
    FloatS srcLevel = 0.0;
    FloatS LOOffset = 1.1010e6;
    FloatS limitTarget = -40.0;
    FloatS limitLow = -70.0;
    FloatS limitHigh = -25.0;
    REDDRAGON_TRACE("RFDIAG.GetNumBricks();", "CALL")
    IntS defaultPort = 1;
    IntS numDigits = 2;
    FloatS digSampleRate =  4.096e6;
    UnsignedS numOfsamples = 4096;
    UnsignedS sampleBin = 1101;
    PinM pinMsr = IsDMDx ? "Slot20_RF_1" : "Slot228_RF_1";
    REDDRAGON_TRACE("pinMsr", pinMsr)
    UnsignedS brickIndex = 1;
    UnsignedS  portModuleIndex = 1;

    REDDRAGON_TRACE("RF.DefineSetup(\"CheckAutoLBSetup\", pinMsr, RF_MEASURE);", "CALL")
    RF.DefineSetup("CheckAutoLBSetup", pinMsr, RF_MEASURE);

    REDDRAGON_TRACE("RF.ResolveSetup(\"CheckAutoLBSetup\");", "CALL")
    RF.ResolveSetup("CheckAutoLBSetup");

    REDDRAGON_TRACE("RF.GetSetupResolved(\"CheckAutoLBSetup\", pinMsr, RF_MEASURE);", "CALL")
    if ( RFDIAG.GetSetupResolved()==false )
      throw TaskIncompleteException( "CheckAutoLB10MHzCableSourceFactors is invalid" );

    REDDRAGON_TRACE("RF.SelectSetup(\"CheckAutoLBSetup\");", "CALL")
    RF.SelectSetup("CheckAutoLBSetup");

    //Setup Measure for 8GHz
    FloatS msrFreq = 6e9;
    REDDRAGON_TRACE("RF.SetMeasureUser(pinMsr, RF_SCALAR, 0.0, msrFreq, LOOffset, RF_FILTER_BAND_PASS, 1.0e6, 200.0e6);", "CALL")
    if(!using_sim) RF.SetMeasureUser(pinMsr, RF_SCALAR, 0.0, msrFreq, LOOffset, RF_FILTER_BAND_PASS, 1.0e6, 7.0e6);
    RF.Prepare();
    
    //Setup the Measure path
    REDDRAGON_TRACE("RFDIAG.SetPortRcvInput(brickIndex, portModuleIndex, 1, RF_PORT_RCV_MODE_SCALAR, 0.0, false);", "CALL")
    if(!using_sim) RFDIAG.SetPortRcvInput(brickIndex, portModuleIndex, 1, RF_PORT_RCV_MODE_SCALAR, 0.0, false);

    REDDRAGON_TRACE("RFDIAG.SetPortRcvIF(brickIndex, portModuleIndex, RF_PORT_DIPLEXER_7MHZ, 0.0, RF_PORT_FILTER_BP_1MHZ);", "CALL")
    if(!using_sim) RFDIAG.SetPortRcvIF(brickIndex, portModuleIndex, RF_PORT_DIPLEXER_7MHZ, 0.0, RF_PORT_FILTER_BP_1MHZ);

    TIME.Wait(1e-3); //Wait for the measure to be ranging correctly
    
    //Select the External Source to 10.7Ghz
    srcLevel = 0.0;
    REDDRAGON_TRACE("RF.ConnectAutoCalLoadBoard(pinMsr, RF_AUTOCAL_EXTERNAL_SOURCE);", "CALL")
    if(!using_sim) RF.ConnectAutoCalLoadBoard(pinMsr, RF_AUTOCAL_EXTERNAL_SOURCE);

    REDDRAGON_TRACE("RF.SetAutoCalLoadBoardExternalSource(srcLevel, msrFreq);", "CALL")
    if(!using_sim) RF.SetAutoCalLoadBoardExternalSource(srcLevel, msrFreq);

    REDDRAGON_TRACE("RF.SetAutoCalLoadBoardExternalSourceOn();", "CALL")
    if(!using_sim) RF.SetAutoCalLoadBoardExternalSourceOn();
    if(!using_sim) TIME.Wait(ALBConnectDelay);
    TIME.Wait(1.0);  //Vaunix is slow, wait for it to wake up    

    //Measure the External Source with Digitizer at specified bin
    REDDRAGON_TRACE("GetMeasure_dbM(pinMsr, digSampleRate, numOfsamples, sampleBin);", "CALL")
    double msrReading =  GetMeasure_dbM(pinMsr, digSampleRate, numOfsamples, sampleBin);
    REDDRAGON_TRACE("msrReading",  msrReading)


    GetTaskLimits(StringS("CHK_ALB_10MHZ_CABLE_SRC_LEVEL"), limitTarget, limitLow, limitHigh, 0.0, 0.0, 0.0);
    REDDRAGON_TRACE("limitTarget",  limitTarget)
    REDDRAGON_TRACE("limitLow",  limitLow)
    REDDRAGON_TRACE("limitHigh",  limitHigh)

    srcLevel = -17.0 + limitTarget - msrReading;
    if(srcLevel > maxGeneratorLevel) srcLevel = maxGeneratorLevel;
    if(srcLevel < minGeneratorLevel) srcLevel = minGeneratorLevel;
    REDDRAGON_TRACE("srcLevel",  srcLevel)

    // Check against the limits
    IF_TESTER if(srcLevel > limitHigh || srcLevel < limitLow)
    {
        REDDRAGON_TRACE("-F-    Failing Vaunix Source Ref Measurement. Check 10Mhz Reference Clock.", "")
        rtnBool = false;
    }

    RF.Terminate(pinMsr);
    RF.DeleteSetup("CheckAutoLBSetup");
    ResetMuxesAndPorts();

    // Park the External Source and turn it OFF
    REDDRAGON_TRACE_COUT << "RF.SetAutoCalLoadBoardExternalSource(" << parkVaunixLevel << ",6.0e9) "  << std::endl;
    IF_TESTER RF.SetAutoCalLoadBoardExternalSource(parkVaunixLevel, 6.0e9);    
    REDDRAGON_TRACE_COUT << "RF.SetAutoCalLoadBoardExternalSourceOff "  << std::endl;
    IF_TESTER TIME.Wait( ExtSourceDelay );
    IF_TESTER RF.SetAutoCalLoadBoardExternalSourceOff();
    if(!using_sim) TIME.Wait(2e-3);
    REDDRAGON_TRACE("AutoCalLbStatus",  REDDRAGONBase::AutoCalLbStatus)

    REDDRAGON_TRACE("REDDRAGONBase::CheckAutoLB10MHzCable()", "EXIT")
    return( rtnBool );
}

//--------------------------------------------------------------------------------------------------------
FloatS REDDRAGONBase::GetMeasure_dbM(PinM pinMsr, FloatS digSampleRate, UnsignedS numOfsamples, UnsignedS sampleBin)
{
    REDDRAGON_TRACE("REDDRAGONBase::GetMeasure_dbM()", "ENTER")

    FloatM1D dataArray1(numOfsamples / 2 + 1);
    //FloatM1D simdata(numOfsamples);

//RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL);
//    cout<<"DCV Debug:Get Measure dbM.\tpinMsr =" <<pinMsr  <<"\tdigSampleRate =" << digSampleRate << "\tnumOfsamples "<< numOfsamples << "\tsampleBin " << sampleBin <<endl;

//RFDIAG.DumpPort(1,1);

    if(!using_sim) RF.SetDigitizer(pinMsr, digSampleRate, numOfsamples, 200.0e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, true);
    if(!using_sim) RF.Prepare();
    if(!using_sim) TIME.Wait(SourceDelay + DigitizerDelay);
    // Add Read Delay specified in Setup task, zero otherwise
    DoDebugReadDelay();
    
    if(!using_sim) RF.StartMeasure(pinMsr);
    if(!using_sim) TIME.Wait(0.020);
    if(!using_sim) RF.ReadFrequencyDomain(pinMsr, RF_LOG_DBM, RF_DATA_RAW, dataArray1, UTL_VOID/*simdata*/);

    REDDRAGON_TRACE("REDDRAGONBase::GetMeasure_dbM()", "EXIT")
    return dataArray1[SITE_1][sampleBin];
}










// Used by TaskSetup in REDDRAGONCalSetup and REDDRAGONVerifySetup
// Returns Pass/Fail
BoolS REDDRAGONBase::CheckTempMonitors()
{
    REDDRAGON_TRACE("REDDRAGONBase::CheckTempMonitors", "ENTER")

    int             testID;
    FloatS          value;
    FloatS          expected;
    FloatS          loLimit;
    FloatS          hiLimit;
    StringS         commentString;
    int             numDigits = 3;
    PinM            rfPin;
	BoolS           LocalPass = true;

    // TODO: RFDIAG.ProcessAsReddragon( true); // New api to tell RFDIAG to process as Reddragon

    // Mux Info
    StringS     MuxLabel[3] = { "Mux A", "Mux B", "LO Mux"};


    for( int brickNum = 1; brickNum <= 2; ++brickNum )
    {
        if (RFDIAG.GetBrickSlot((RF_BRICK)brickNum) == -1)
            continue;
            
        rfPin = GetFirstPinForBrick(brickNum);

#if 0 // TODO: Need to fix in driver
        // Get Mux Module Temperatures
        for( int ModuleNum = 1; ModuleNum <= 2; ModuleNum++ ) // Module 1 is Src Mux (Reddragon), Module 2 is LO Mux (REDDRAGON)
        {
            //RFDIAG.SetMuxType((ModuleNum==1 ? RF_MUX_TYPE_QUAD_15G : RF_MUX_TYPE_QUAD));

            testID = 10000 * brickNum + 1000 * ModuleNum + 100;
            value = RFDIAG.ReadMuxMonitor(brickNum, 1, RF_MUX_TEMP_1);
            GetTaskLimits("RF_MUX_TEMP_1", expected, loLimit, hiLimit,  expected, loLimit, hiLimit);
            IO.Print(commentString, "RF_MUX_TEMP_1, %s, Brick%i", MuxLabel[ModuleNum - 1], (UnsignedS)brickNum);
            LocalPass &= pDatalogger->DLog(testID,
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

        // Get Port Module Temperatures
        for( int ModuleNum = 1; ModuleNum <= 4; ModuleNum++ )
        {

            testID = 10000 * brickNum + 1000 * ModuleNum + 200;
            value = RFDIAG.ReadPortMonitor(brickNum, ModuleNum, RF_PORT_TEMP_4); // RF_PORT_TEMP_1 does not exist in ReddragonHVM replaced with RF_PORT_TEMP_4
            GetTaskLimits("RF_PORT_TEMP_4", expected, loLimit, hiLimit,  expected, loLimit, hiLimit);
            IO.Print(commentString, "RF_PORT_TEMP_4, PortModule%i, Brick%i", (UnsignedS)ModuleNum, (UnsignedS)brickNum);
            LocalPass &= pDatalogger->DLog(testID,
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
#endif



/*

        // Get Mux Module Temperatures
        for( int ModuleNum = 1; ModuleNum <= 3 ;ModuleNum++ )
        {
            value = RFDIAG.ReadMuxMonitor (brickNum, ModuleNum, RF_MUX_P3_3V_B3);
            testID = 10000*brickNum + 1000*ModuleNum + 100;
            value = RFDIAG.ReadMuxMonitor (brickNum, ModuleNum, RF_MUX_TEMP_1);
            GetTaskLimits ("RF_MUX_TEMP_1", expected, loLimit, hiLimit,  expected, loLimit, hiLimit);
            IO.Print(commentString, "RF_MUX_TEMP_1, %s, Brick%i", MuxLabel[ModuleNum-1], (UnsignedS)brickNum );
            LocalPass &= pDatalogger->DLog( testID, 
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


*/ 




        // Get Port Module Temperatures
        for( int ModuleNum = 1; ModuleNum <= 4 ;ModuleNum++ )
        {

            testID = 10000*brickNum + 1000*ModuleNum + 200;
            IF_TESTER TIME.Wait(10e-3);
            value = RFDIAG.ReadPortMonitor (brickNum, ModuleNum, RF_PORT_TEMP_4);
            GetTaskLimits ("RF_PORT_TEMP_4", expected, loLimit, hiLimit,  expected, loLimit, hiLimit);
            IO.Print(commentString, "RF_PORT_TEMP_4, PortModule%i, Brick%i", (UnsignedS)ModuleNum, (UnsignedS)brickNum );
            LocalPass &= pDatalogger->DLog( testID, 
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
    } // for brick

    REDDRAGON_TRACE("REDDRAGONBase::CheckTempMonitors", "EXIT")

	return LocalPass;		
		
} // REDDRAGONBase::CheckTempMonitors

// Check the SGS Kernal Version as read in Inventory.
// Call this from DCVTaskExecute method of the Cal/Check/Verify Setup tasks
// Returns Pass/Fail
//--------------------------------------------------------------------------------------------------------
BoolS REDDRAGONBase::CheckSGSKernalVersion(PinM rfPin)
{
    REDDRAGON_TRACE("REDDRAGONBase::CheckSGSKernalVersion", "ENTER")

    int             testID = 45000;
    FloatS          value = SGSKernalVersion;
    FloatS          expected = 3.0;
    FloatS          loLimit = 3.0;
    FloatS          hiLimit = 100.0;
    StringS         commentString = "SGS Kernal Version";
    int             numDigits = 3;
    BoolS           LocalPass = true;

    DcvDlogControl::SetStdfEnable(false);
    REDDRAGON_TRACE("REDDRAGONBase::CheckSGSKernalVersion()", "")
    LocalPass &= pDatalogger->DLog(testID,
                                  rfPin,
                                  using_sim ? expected : value,
                                  expected,
                                  loLimit,
                                  hiLimit,
                                  DLOG_SCALE_NONE,
                                  DLOG_UNIT_NONE,
                                  commentString,
                                  numDigits);

    REDDRAGON_TRACE("REDDRAGONBase::CheckSGSKernalVersion", "EXIT")
    DcvDlogControl::SetStdfEnable(true);

    return LocalPass;

} // REDDRAGONBase::CheckSGSKernalVersion()


//--------------------------------------------------------------------------------------------------------
void  REDDRAGONBase::StartTaskTimeTrace()
{

    time(&TaskStartTime);

} // TaskTimeStart

//--------------------------------------------------------------------------------------------------------
void  REDDRAGONBase::EndTaskTimeTrace()
{
    char taskName[256];
    strncpy(taskName, GetExternalName(), 255);
    time(&TaskEndTime);
    double taskTime = difftime(TaskEndTime, TaskStartTime);
    if(TimeTrace == true) pDatalogger->DLogTestMessage(1, "%s time = %f\n", taskName, taskTime);

} // TaskTimeEnd
#ifdef UNUSED_CODE
//--------------------------------------------------------------------------------------------------------
bool REDDRAGONBase::RFAutoLBCalFolderExists()
{
    //check that calfolder is present
    struct stat stREDDRAGONAutoLBDir;
    bool rtnBool = false;

    if(using_sim == true)
    {
        rtnBool = true;
    }
    else
    {
        bool REDDRAGONAutoLBFolderExists = (stat("/media/REDDRAGONAUTOLB", &stREDDRAGONAutoLBDir) == 0);
        rtnBool = (REDDRAGONAutoLBFolderExists);
    }

    return( rtnBool );
} // RFAutoLBCalFolderExists
#endif //UNUSED_CODE

void REDDRAGONBase::dlog_inventory()
{
    PinM fillerPin = GetFirstPinForBrick(1);
    int listsize = listOfTestID.GetSize() - 1;
    //dlogging all
    for (int i = 0; i < listsize; i++)
    {
        pDatalogger->DLog(listOfTestID[i], fillerPin, 0.0, 0.0, 0.0, 0.0, DLOG_SCALE_NONE, DLOG_UNIT_NONE, listOfCommentStrings[i]);    
    }
}

//--------------------------------------------------------------------------------------------------------
//Dlog the x series hardware
void REDDRAGONBase::X_Series_Inventory()
{
    REDDRAGON_TRACE("REDDRAGONBase::X_Series_Inventory", "ENTER")

    cout << endl << 
    endl << "********************************************************************************" << endl;
    cout << "*************************    REDDRAGON System Inventory    *********************" << endl;
    cout << "********************************************************************************" << endl << endl;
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
    listOfCommentStrings = StringS1D(1, "");
    listOfTestID = IntS1D(1, 0);
    int listSize = 1;
    
    const int maxNumAwgSlots = 8;
    SWGsAreCalibrated = true;
    bool foundFirstAWG = false;

    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Resource lbrdHandlers("LoadBoardHandler");
    Core::HWContext::ResourcePusher pusher(hwc, lbrdHandlers);
    { // Get a separate LoadBoard to update ID. If loadboard changed, it is no longer valid
        CommonSys::LoadBoard &loadBoard = static_cast<CommonSys::LoadBoard &>(lbrdHandlers.getFirstResourceItem().getInstrument());
        CommonSys::LoadBoardHandler &lbh = static_cast<CommonSys::LoadBoardHandler &>(loadBoard.getHwInterface().getHandler());
        lbh.initialize(hwc); // Reads the eeprom
    }
    // Get loadboard after possible changes
    CommonSys::LoadBoard &loadBoard = static_cast<CommonSys::LoadBoard &>(lbrdHandlers.getFirstResourceItem().getInstrument());
    LTXC::Core::InstrumentId lbrdId = loadBoard.getId(); // Save the id.
    
    std::string partNum(lbrdId.partNum());        
    partNum += "-";
    partNum += lbrdId.variationId();
    std::string serialNum(lbrdId.serialNum());  
    
    int testLBPNSNID = 10;
    StringS pnsnComment = StringS("AutoCal_PN_") + partNum.c_str() + StringS("_SN_") + serialNum.c_str();
    listOfCommentStrings[listSize - 1] = pnsnComment;
    listOfCommentStrings.Resize(listSize + 1);
    
    listOfTestID[listSize - 1] = testLBPNSNID;
    listOfTestID.Resize(++listSize);
    
    //store Autocal PN and SN to be added to extra records and saved with calfile   
    REDDRAGONBase::AutocalPN = StringS(partNum.c_str());
    REDDRAGONBase::AutocalSN = StringS(serialNum.c_str());

    for (int awgSlotIndex = 1; awgSlotIndex <= maxNumAwgSlots; awgSlotIndex++)
    {
        //Skip empty slots
        REDDRAGON_TRACE("awgTesterBusSlot = RFDIAG.GetAWGSlot(awgSlotIndex);", "CALL")
        IntS awgTesterBusSlot = RFDIAG.GetAWGSlot(awgSlotIndex);  // REDDRAGON xseries slots {9,10,13,21};

        REDDRAGON_TRACE("awgSlotIndex", awgSlotIndex)
        REDDRAGON_TRACE("awgTesterBusSlot", awgTesterBusSlot)
        if (awgTesterBusSlot < 0)
        {
            continue;
        }

        //Only dlog header for First AWG found
        if (!foundFirstAWG)
        {
            dlogMessage = StringS("***************************          AWG          ******************************\n");
            pDatalogger->DLogTestMessage(1, dlogMessage);
            foundFirstAWG = true;
        }

        REDDRAGON_TRACE("Reading Part Number for awgTesterBusSlot ", awgTesterBusSlot)
        readString = SYSTEMDIAG.ReadPartNumber(awgTesterBusSlot);
        readPN = readString.Substring(0, 8);

        // filler values for dlog for P/N and S/N
        int testPNSNID = 10000 * awgSlotIndex;
        if ((readPN == "974-1157") || (readPN == "982-1157"))
        {
            //found Valid AWG
            SWGsAreInstalled = true;

            dlogMessage = StringS("Slot ") + awgTesterBusSlot + StringS("\n");
            pDatalogger->DLogTestMessage(1, dlogMessage);

            // Part Number
            REDDRAGON_TRACE("Reading AWGHSB Part Number", "CALL")
            dlogMessage = StringS("\tSWGHSB Part Number    ") + SYSTEMDIAG.ReadPartNumber(awgTesterBusSlot) + StringS("\n");
            pDatalogger->DLogTestMessage(1, dlogMessage);
            
            StringS dlogpn = SYSTEMDIAG.ReadPartNumber(awgTesterBusSlot);
            
            // Serial Number
            REDDRAGON_TRACE("Reading AWGHSB Serial Number", "")
            dlogMessage = StringS("\tSWGHSB Serial Number  ") + SYSTEMDIAG.ReadSerialNumber(awgTesterBusSlot) + StringS("\n");
            
            pDatalogger->DLogTestMessage(1, dlogMessage);

            StringS dlogsn = SYSTEMDIAG.ReadSerialNumber(awgTesterBusSlot);
            
            StringS pnsnComment = StringS("SWGHSB_PN_") + dlogpn + StringS("_SN_") + dlogsn;
            listOfCommentStrings[listSize - 1] = pnsnComment;
            listOfCommentStrings.Resize(listSize + 1);
            
            listOfTestID[listSize - 1] = testPNSNID;
            listOfTestID.Resize(++listSize);
            
            //Board Version
            REDDRAGON_TRACE("Reading AWGHSB Board Version", "")
            dlogMessage = StringS("\tSWGHSB Board Version  ") + SYSTEMDIAG.ReadBoardVersion(awgTesterBusSlot) + StringS("\n");
            pDatalogger->DLogTestMessage(1, dlogMessage);

            //Board Revision
            REDDRAGON_TRACE("Reading AWGHSB Board Revision", "")
            dlogMessage = StringS("\tSWGHSB Board Revision ") + SYSTEMDIAG.ReadBoardRevision(awgTesterBusSlot) + StringS("\n");
            pDatalogger->DLogTestMessage(1, dlogMessage);

            //FPGA Revisiom
            REDDRAGON_TRACE("Reading AWGHSB FPGA Revision", "")
            LTXC::Core::Instrument *awg(LTXC::Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(awgTesterBusSlot));
            unsigned int FPGA_Revision = awg->getModule("AWGHSB").getFpga("AWGHSB_BI").getDesignRev();
            pDatalogger->DLogTestMessage(1, "\tSWGHSB FPGA Revision  %d\n", FPGA_Revision);

            //Calibration State
            REDDRAGON_TRACE("Reading AWGHSB Calibration State", "CALLS")
            StiAwgHsb *awghsbDriver = (StiAwgHsb *) GetIDriverPointer(TH_SLOT_AWGHSB);
            StiAwgHsbBoard *awghsbboard = awghsbDriver->GetBoard(awgTesterBusSlot);
            CCV_STATE SWGCalStatus = awghsbboard->GetCalibrated();
            if (SWGCalStatus == CCV_PASSED)
            {
                dlogMessage = StringS("\tSWGHSB Cal State      CALIBRATED") + StringS("\n\n");
            }
            else
            {
                dlogMessage = StringS("\tSWGHSB Cal State      NOT Calibrated") + StringS("\n\n");
                SWGsAreCalibrated = false;
            }
            pDatalogger->DLogTestMessage(1, dlogMessage);
        }

        else if (readPN == "118-8431")
        {
            dlogMessage = StringS("Slot ") + awgTesterBusSlot + StringS("\n");
            pDatalogger->DLogTestMessage(1, dlogMessage);
            
            testPNSNID += 100;
            // Part Number
            REDDRAGON_TRACE("Reading AWGKS Part Number", "CALL")
            dlogMessage = StringS("\tAWGKS Part Number     ") + SYSTEMDIAG.ReadPartNumber(awgTesterBusSlot) + StringS("\n");
            pDatalogger->DLogTestMessage(1, dlogMessage);
            
            StringS dlogpn = SYSTEMDIAG.ReadPartNumber(awgTesterBusSlot);

            // Serial Number
            StringS serialNumber = SYSTEMDIAG.ReadSerialNumber(awgTesterBusSlot);
            if (serialNumber == "")
                serialNumber = "N/A";
            dlogMessage = StringS("\tAWGKS Serial Number   ") + serialNumber + StringS("\n");
            pDatalogger->DLogTestMessage(1, dlogMessage);
            pDatalogger->DLogTestMessage(1, "\n");
            
            StringS pnsnComment = StringS("AWGKS_PN_") + dlogpn + StringS("_SN_") + serialNumber;
            listOfCommentStrings[listSize - 1] = pnsnComment;
            listOfCommentStrings.Resize(listSize + 1);
            
            listOfTestID[listSize - 1] = testPNSNID;
            listOfTestID.Resize(++listSize);
        }
        else
        {
            REDDRAGON_TRACE("Reading Unknown Instrument Part Number", "CALL")
            dlogMessage = StringS("\tUnknown Instrument Part Number    ") + SYSTEMDIAG.ReadPartNumber(awgTesterBusSlot) + StringS("\n");
            pDatalogger->DLogTestMessage(1, dlogMessage);
            
            testPNSNID += 200;
            StringS pnsnComment = StringS("UnknownInstrument_PN_") + SYSTEMDIAG.ReadPartNumber(awgTesterBusSlot);
            listOfCommentStrings[listSize - 1] = pnsnComment;
            listOfCommentStrings.Resize(listSize + 1);
            
            listOfTestID[listSize - 1] = testPNSNID;
            listOfTestID.Resize(++listSize);
        }

    } // for slotIndex

    // Look for instances of MMW_SLOT in testhead inventory and place under the AWG section.
    int maxInventorySlots = 20;
    for(int thIndex = 2; thIndex <= maxInventorySlots; thIndex++) {
        IntS thIndexSlot = thIndex;
        readString = SYSTEMDIAG.GetInstrumentPartNumber(thIndex);
        if(readString == "974-1844" || readString == "982-1844") { // MMW_SLOT on PAx or DMDx, respectively
            // Slot Number
            REDDRAGON_TRACE("Reading MMW_SLOT Slot Number", "CALL")
            dlogMessage = StringS("Slot ") + thIndexSlot + StringS("\n");
            pDatalogger->DLogTestMessage(1, dlogMessage);
            
            // Part Number
            REDDRAGON_TRACE("Reading MMW_SLOT Part Number", "CALL")
            dlogMessage = StringS("\tMMW_SLOT Part Number    ") + readString + StringS("\n");
            pDatalogger->DLogTestMessage(1, dlogMessage);
            
            // Serial Number
            StringS serialNumber = SYSTEMDIAG.GetInstrumentSerialNumber(thIndex);
            if (serialNumber == "") 
                serialNumber = "N/A";
            dlogMessage = StringS("\tMMW_SLOT Serial Number  ") + serialNumber + StringS("\n");
            pDatalogger->DLogTestMessage(1, dlogMessage);
            
            StringS pnsnComment = StringS("MMW_SLOT_PN_") + readString + StringS("_SN_") + serialNumber;
            listOfCommentStrings[listSize - 1] = pnsnComment;
            listOfCommentStrings.Resize(listSize + 1);
            
            //Board Version
            REDDRAGON_TRACE("Reading MMW_SLOT Board Version", "")
            dlogMessage = StringS("\tMMW_SLOT Board Version  ") + SYSTEMDIAG.ReadBoardVersion(thIndex) + StringS("\n");
            pDatalogger->DLogTestMessage(1, dlogMessage);

            //Board Revision
            REDDRAGON_TRACE("Reading MMW_SLOT Board Revision", "")
            dlogMessage = StringS("\tMMW_SLOT Board Revision ") + SYSTEMDIAG.ReadBoardRevision(thIndex) + StringS("\n");
            pDatalogger->DLogTestMessage(1, dlogMessage);

            //FPGA Revision
            REDDRAGON_TRACE("Reading MMW_SLOT FPGA Revision", "")
            LTXC::Core::Instrument *mmw(LTXC::Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(thIndex));
            unsigned int FPGA_Revision = mmw->getModule("MMW_SLOT").getFpga("MMW_SLOT_BI").getDesignRev();
            pDatalogger->DLogTestMessage(1, "\tMMW_SLOT FPGA Revision  %d\n\n", FPGA_Revision);
        }
    }

    dlogMessage = StringS("***************************          DIG          ******************************\n");
    pDatalogger->DLogTestMessage(1, dlogMessage);

    LTXC::Cosmos::BitMask wdspSlots;
    LTXC::Cosmos::BitMask dighbSlots;
    wdspSlots = REDDRAGONFunctions::GetDigSlots(WdspHwType);
    dighbSlots = REDDRAGONFunctions::GetDigSlots(DigHBHwType);
    LTXC::Cosmos::BitMask allDigSlots = wdspSlots | dighbSlots;
    if (ReddragonTrace) std::cout << "wdspSlots: " << wdspSlots << " dighbSlots: " << dighbSlots << " allDigSlots: " << allDigSlots << std::endl;

    for (Cosmos::BitMask::iterator iter(allDigSlots.begin()); iter != allDigSlots.end(); iter++)
    {
      int digSlot(*iter);

      BoolS slotValid(false);
      StringS1D htInfo = SYS.GetHardwareType(digSlot, slotValid);
      StringS digType = htInfo[0];
      //StringS digType = (currentSlot.hasIntersect(wdspSlots) ? WdspHwType : DigHBHwType);
      if (ReddragonTrace) std::cout << "Slot: " << digSlot << " digType: " << digType<< std::endl;
      
      REDDRAGON_TRACE("DLog Slot Number", "DETERMINE")
      dlogMessage = StringS("Slot ") + IntS(digSlot) +  StringS("\n");
      pDatalogger->DLogTestMessage(1, dlogMessage);


      // filler values for dlog for P/N and S/N
      int testPNSNID = digSlot;
      
      // Part Number
      REDDRAGON_TRACE("Read and DLog Dig Part Number", "DETERMINE")
      dlogMessage = StringS("\t") + digType + StringS(" Part Number     ") + SYSTEMDIAG.ReadPartNumber(digSlot) + StringS("\n");
      pDatalogger->DLogTestMessage(1, dlogMessage);

      StringS dlogpn = SYSTEMDIAG.ReadPartNumber(digSlot);

      // Serial Number
      REDDRAGON_TRACE("Read and DLog Dig Serial Number", "DETERMINE")
      dlogMessage = StringS("\t") + digType + StringS(" Serial Number   ") + SYSTEMDIAG.ReadSerialNumber(digSlot) + StringS("\n");
      pDatalogger->DLogTestMessage(1, dlogMessage);
      
      StringS dlogsn = SYSTEMDIAG.ReadSerialNumber(digSlot);
      StringS pnsnComment = StringS("Dig_PN_") + dlogpn + StringS("_SN_") + dlogsn;
      listOfCommentStrings[listSize - 1] = pnsnComment;
      listOfCommentStrings.Resize(listSize + 1);
    
      listOfTestID[listSize - 1] = testPNSNID;
      listOfTestID.Resize(++listSize);

      //Board Version
      REDDRAGON_TRACE("Read and DLog Dig Board Version", "DETERMINE")
      dlogMessage = StringS("\t") + digType + StringS(" Board Version   ") + SYSTEMDIAG.ReadBoardVersion(digSlot) + StringS("\n");
      pDatalogger->DLogTestMessage(1, dlogMessage);

      //Board Revision
      REDDRAGON_TRACE("Read and DLog Dig BoardRevision", "DETERMINE")
      dlogMessage = StringS("\t") + digType + StringS(" Board Revision  ") + SYSTEMDIAG.ReadBoardRevision(digSlot) + StringS("\n");
      pDatalogger->DLogTestMessage(1, dlogMessage);

      std::string modNameSeg1;
      std::string modNameSeg2;
      std::string fpgaName;
      bool validDig(false);
      if (digType.Find(WdspHwType) >= 0) 
        {
          modNameSeg1 = "WDSP_DIGSeg1";
          modNameSeg2 = "WDSP_DIGSeg2";
          fpgaName = "Sailboat";
          validDig = true;
        }
        else if (digType.Find(DigHBHwType) >= 0) 
        {
          modNameSeg1 = "SEG1";
          modNameSeg2 = "SEG2";
          fpgaName = "DIGHB";
          validDig = true;
        }
        if (validDig)
        {
          LTXC::Core::Instrument *digInstr = LTXC::Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(digSlot);
          // Check Seg1, fpga revision
          Core::InstrumentModule &digSeg1Mod = digInstr->getModule(modNameSeg1);
          Core::Fpga &digSeg1Fpga(digSeg1Mod.getFpga(fpgaName));
          int fpgaRevSeg1(digSeg1Fpga.getDesignRev());      
          IO.Print(dlogMessage, "\t%s FPGA Revision Seg 1   %hu.%hu.%hu", digType,(UnsignedS)((fpgaRevSeg1 >> 16) & 0xFF), (UnsignedS)((fpgaRevSeg1 >> 8) & 0xFF), (UnsignedS)(fpgaRevSeg1 & 0xFF));
          pDatalogger->DLogTestMessage(1, dlogMessage);

          // Check Seg2, fpga revision
          Core::InstrumentModule &digSeg2Mod = digInstr->getModule(modNameSeg2);
          Core::Fpga &digSeg2Fpga(digSeg2Mod.getFpga(fpgaName));
          int fpgaRevSeg2(digSeg2Fpga.getDesignRev());  
          IO.Print(dlogMessage, "\t%s FPGA Revision Seg 2   %hu.%hu.%hu", digType,(UnsignedS)((fpgaRevSeg2 >> 16) & 0xFF), (UnsignedS)((fpgaRevSeg2 >> 8) & 0xFF), (UnsignedS)(fpgaRevSeg2 & 0xFF));
          pDatalogger->DLogTestMessage(1, dlogMessage);
        }
    }

    //********************************************************************************************************************************************
    //***********************************                        RF Generators                          ******************************************
    //********************************************************************************************************************************************
    DlogGeneratorInfo();

    //********************************************************************************************************************************************
    //***********************************                        LO Generator                           ******************************************
    //********************************************************************************************************************************************

    //Generator options
    REDDRAGON_TRACE("RFDIAG.SendGeneratorCommand(RF_GENERATOR_5, RF_GENERATOR_ID);", "CALL")
    if(!using_sim) RFDIAG.SendGeneratorCommand(RF_GENERATOR_5, RF_GENERATOR_ID);

    REDDRAGON_TRACE("readString = RFDIAG.ReadGeneratorResponse(RF_GENERATOR_5);", "CALL")
    if(!using_sim) readString = RFDIAG.ReadGeneratorResponse(RF_GENERATOR_5);
    REDDRAGON_TRACE("readString", readString)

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
    REDDRAGON_TRACE("optString", optString)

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
        fscanf(fp, "%f", &SGSKernalVersion); // note: SGSKernalVersion value is checked in DCV setup tasks by calling REDDRAGONBase::CheckSGSKernalVersion()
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
    //***********************************                        REDDRAGON Bricks                             ******************************************
    //*********************************************************************************************************************************************
    dlogMessage = StringS("***************************     REDDRAGON Bricks  ******************************\n");
    pDatalogger->DLogTestMessage(1, dlogMessage);
    UnsignedS CAGE = 7;         /* Default Values For Brick / Module / Cage */
    static UnsignedS Slot, Offset, Module;
    static StringS  SerialNum, PartNum, BoardVer, BoardRev;


    for( UnsignedS brickIndex = 1; brickIndex <= 2; ++brickIndex )
    {

        IntS brickTesterBusSlot = RFDIAG.GetBrickSlot((RF_BRICK)((int)brickIndex));
        if(brickTesterBusSlot < 0)
        {
            continue;                   //	if the slot is not there, then don't try for it
        }

        UnsignedS PortmoduleIndex = 1;
        UnsignedS MuxmoduleIndex = 1;

        //*********************************************************************************************************************************************
        //***********************************                   Module Support Board                         ******************************************
        //*********************************************************************************************************************************************

        dlogMessage = StringS("REDDRAGON Brick Number ") + brickIndex;
        pDatalogger->DLogTestMessage(1, dlogMessage);

        // filler values for dlog for P/N and S/N
        int testPNSNID = 100 * brickIndex;

        // Part Number
        dlogMessage = StringS("\tBrick Part Number ") + SYSTEMDIAG.ReadPartNumber(brickTesterBusSlot) + StringS("\n");
        pDatalogger->DLogTestMessage(1, dlogMessage);
        
        StringS dlogpn = SYSTEMDIAG.ReadPartNumber(brickTesterBusSlot);

        // Serial Number
        dlogMessage = StringS("\tBrick Serial Number ") + SYSTEMDIAG.ReadSerialNumber(brickTesterBusSlot) + StringS("\n");
        pDatalogger->DLogTestMessage(1, dlogMessage);
        
        StringS dlogsn = SYSTEMDIAG.ReadSerialNumber(brickTesterBusSlot);
        StringS pnsnComment = StringS("Brick_PN_") + dlogpn + StringS("_SN_") + dlogsn;
        listOfCommentStrings[listSize - 1] = pnsnComment;
        listOfCommentStrings.Resize(listSize + 1);
        
        listOfTestID[listSize - 1] = testPNSNID;
        listOfTestID.Resize(++listSize);
        
        //Board Version
        dlogMessage = StringS("\tBrick Version ") + SYSTEMDIAG.ReadBoardVersion(brickTesterBusSlot) + StringS("\n");
        pDatalogger->DLogTestMessage(1, dlogMessage);

        //Board Revisiom
        dlogMessage = StringS("\tBrick Revision ") + SYSTEMDIAG.ReadBoardRevision(brickTesterBusSlot) + StringS("\n");
        pDatalogger->DLogTestMessage(1, dlogMessage);

        // FPGA Revisiom
        dlogMessage = StringS("\tModule Controller FPGA Revision ") + RFDIAG.GetFPGARevision(brickIndex) + StringS("\n\n");
        pDatalogger->DLogTestMessage(1, dlogMessage);


        //**********************************************************************************************************************************************
        //***********************************                        Modules                              **********************************************
        //**********************************************************************************************************************************************

        for( UnsignedS moduleIndex = 1; moduleIndex <= 7; ++moduleIndex )
        {
            // filler values for dlog for P/N and S/N
            testPNSNID += 100 * moduleIndex;
            
            IntS brickTesterBusSlot = RFDIAG.GetBrickSlot( (RF_BRICK)((int)brickIndex) );

            if (moduleIndex == 2 || moduleIndex == 3 || moduleIndex == 5 || moduleIndex == 6 )  //port module
            {

                Offset = 0x10 + moduleIndex;
                dlogMessage = StringS("\tPort Module ") + PortmoduleIndex +StringS(" Serial Number  ") + SYSTEMDIAG.ReadSerialNumber( brickTesterBusSlot, Offset) +StringS("\n");
                pDatalogger->DLogTestMessage( 1, dlogMessage );
                
                StringS dlogsn = SYSTEMDIAG.ReadSerialNumber(brickTesterBusSlot, Offset);
                
                dlogMessage = StringS("\tPort Module ") + PortmoduleIndex +StringS(" Part Number    ") +  SYSTEMDIAG.ReadPartNumber( brickTesterBusSlot, Offset) +StringS("\n");
                pDatalogger->DLogTestMessage( 1, dlogMessage );
                
                StringS dlogpn = SYSTEMDIAG.ReadPartNumber(brickTesterBusSlot, Offset);
                StringS pnsnComment = StringS("Port Module_") + PortmoduleIndex + StringS("_PN_") + dlogpn + StringS("_SN_") + dlogsn;
                listOfCommentStrings[listSize - 1] = pnsnComment;
                listOfCommentStrings.Resize(listSize + 1);
                
                listOfTestID[listSize - 1] = testPNSNID;
                listOfTestID.Resize(++listSize);
                
                dlogMessage = StringS("\tPort Module ") + PortmoduleIndex +StringS(" Board Version  ") + SYSTEMDIAG.ReadBoardVersion( brickTesterBusSlot, Offset) +StringS("\n");
                pDatalogger->DLogTestMessage( 1, dlogMessage );
                dlogMessage = StringS("\tPort Module ") + PortmoduleIndex +StringS(" Board Revision  ") + SYSTEMDIAG.ReadBoardRevision( brickTesterBusSlot, Offset)+StringS("\n");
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
                
                StringS dlogsn = SYSTEMDIAG.ReadSerialNumber(brickTesterBusSlot, Offset);
                
                dlogMessage = StringS("\tMux Module ") + MuxmoduleIndex +StringS(" Part Number    ") +  SYSTEMDIAG.ReadPartNumber( brickTesterBusSlot, Offset) +StringS("\n");
                pDatalogger->DLogTestMessage( 1, dlogMessage );
                
                StringS dlogpn = SYSTEMDIAG.ReadPartNumber(brickTesterBusSlot, Offset);
                StringS pnsnComment = StringS("Mux Module_") + MuxmoduleIndex + StringS("_PN_") + dlogpn + StringS("_SN_") + dlogsn;
                listOfCommentStrings[listSize - 1] = pnsnComment;
                listOfCommentStrings.Resize(listSize + 1);
                
                listOfTestID[listSize - 1] = testPNSNID;
                listOfTestID.Resize(++listSize);
                
                dlogMessage = StringS("\tMux Module ") + MuxmoduleIndex +StringS(" Board Version  ") + SYSTEMDIAG.ReadBoardVersion( brickTesterBusSlot, Offset) +StringS("\n");
                pDatalogger->DLogTestMessage( 1, dlogMessage );
                dlogMessage = StringS("\tMux Module ") + MuxmoduleIndex +StringS(" Board Revision ") + SYSTEMDIAG.ReadBoardRevision( brickTesterBusSlot, Offset)+StringS("\n");
                pDatalogger->DLogTestMessage( 1, dlogMessage );
                dlogMessage = StringS("\tMux Module ") + MuxmoduleIndex +StringS(" CPLD Revision  ") + RFDIAG.GetMuxCPLDRevision( brickIndex,MuxmoduleIndex)+StringS("\n\n");
                pDatalogger->DLogTestMessage( 1, dlogMessage );
                ++MuxmoduleIndex;
            }
        } // for( UnsignedS moduleIndex
    } //For Brick
    
    //*********************************************************************************************************************************************
    //***********************************                          PortExp Modules                       ******************************************
    //*********************************************************************************************************************************************
    BoolS portExpInstalled = IsPortExpanderInstalled();
    if (portExpInstalled)
    {

        RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX);
        int numMuxModules = RFDIAG.GetNumModules(RF_BRICK_1);
        if(numMuxModules > 0)
        {
            dlogMessage = StringS("***************************     PORTEXP Modules  ******************************\n");
            pDatalogger->DLogTestMessage(1, dlogMessage);
    
            unsigned int rfMuxBrick1Slot = 230; 
            pDatalogger->DLogTestMessage(1, "\n");
    
            dlogMessage  = "\tBrick 1. Part Number: " + SYSTEMDIAG.ReadPartNumber( rfMuxBrick1Slot);
            pDatalogger->DLogTestMessage(1, dlogMessage);
    
            dlogMessage  = "\tBrick 1. Serial Number " +  SYSTEMDIAG.ReadSerialNumber( rfMuxBrick1Slot);
            pDatalogger->DLogTestMessage(1, dlogMessage);
    
            dlogMessage  = "\tBrick 1. Board Version "  + SYSTEMDIAG.ReadBoardVersion( rfMuxBrick1Slot);
            pDatalogger->DLogTestMessage(1, dlogMessage);
    
            dlogMessage  = "\tBrick 1. Board Revision "  + SYSTEMDIAG.ReadBoardRevision( rfMuxBrick1Slot);
            pDatalogger->DLogTestMessage(1, dlogMessage);
    
            dlogMessage  = "\tBrick 1. FPGA Revision "  + RFDIAG.GetFPGARevision(1);
            pDatalogger->DLogTestMessage(1, dlogMessage);
            pDatalogger->DLogTestMessage(1, "\n");
    
     
            dlogMessage  = "\tModule 1 Part Number " + SYSTEMDIAG.ReadPartNumber( rfMuxBrick1Slot, 0x11);
            pDatalogger->DLogTestMessage(1, dlogMessage);
    
            dlogMessage  = "\tModule 1 Serial Number " + SYSTEMDIAG.ReadSerialNumber( rfMuxBrick1Slot, 0x11);       
            pDatalogger->DLogTestMessage(1, dlogMessage);
    
            dlogMessage  = "\tModule 1 Version Number " + SYSTEMDIAG.ReadBoardVersion( rfMuxBrick1Slot, 0x11);       
            pDatalogger->DLogTestMessage(1, dlogMessage);
    
            dlogMessage  = "\tModule 1 Revision Number " + SYSTEMDIAG.ReadBoardRevision( rfMuxBrick1Slot, 0x11);
            pDatalogger->DLogTestMessage(1, dlogMessage);
    
            dlogMessage  = "\tModule 1 CPLD Revision " + RFDIAG.GetMuxCPLDRevision( 1, 1);       
            pDatalogger->DLogTestMessage(1, dlogMessage);
            pDatalogger->DLogTestMessage(1, "\n");
    
            dlogMessage  = "\tModule 3 Part Number " + SYSTEMDIAG.ReadPartNumber( rfMuxBrick1Slot, 0x12);
            pDatalogger->DLogTestMessage(1, dlogMessage);
    
            dlogMessage  = "\tModule 3 Serial Number " + SYSTEMDIAG.ReadSerialNumber( rfMuxBrick1Slot, 0x12);       
            pDatalogger->DLogTestMessage(1, dlogMessage);
    
            dlogMessage  = "\tModule 3 Version Number " + SYSTEMDIAG.ReadBoardVersion( rfMuxBrick1Slot, 0x12);       
            pDatalogger->DLogTestMessage(1, dlogMessage);
    
            dlogMessage  = "\tModule 3 Revision Number " + SYSTEMDIAG.ReadBoardRevision( rfMuxBrick1Slot, 0x12);       
            pDatalogger->DLogTestMessage(1, dlogMessage);
    
            dlogMessage  = "\tModule 3 CPLD Revision " + RFDIAG.GetMuxCPLDRevision( 1, 3);       
            pDatalogger->DLogTestMessage(1, dlogMessage);
            pDatalogger->DLogTestMessage(1, "\n");
    
    
            if (numMuxModules > 2)
            {
                dlogMessage  = "\tModule 2 Part Number " + SYSTEMDIAG.ReadPartNumber( rfMuxBrick1Slot, 0x13);
                pDatalogger->DLogTestMessage(1, dlogMessage);
    
                dlogMessage  = "\tModule 2 Serial Number " + SYSTEMDIAG.ReadSerialNumber( rfMuxBrick1Slot, 0x13);       
                pDatalogger->DLogTestMessage(1, dlogMessage);
    
                dlogMessage  = "\tModule 2 Version Number " + SYSTEMDIAG.ReadBoardVersion( rfMuxBrick1Slot, 0x13);       
                pDatalogger->DLogTestMessage(1, dlogMessage);
    
                dlogMessage  = "\tModule 2 Revision Number " + SYSTEMDIAG.ReadBoardRevision( rfMuxBrick1Slot, 0x13);       
                pDatalogger->DLogTestMessage(1, dlogMessage);
    
                dlogMessage  = "\tModule 2 CPLD Revision " + RFDIAG.GetMuxCPLDRevision( 1, 2);       
                pDatalogger->DLogTestMessage(1, dlogMessage);
                pDatalogger->DLogTestMessage(1, "\n");
    
                dlogMessage  = "\tModule 4 Part Number " + SYSTEMDIAG.ReadPartNumber( rfMuxBrick1Slot, 0x14);
                pDatalogger->DLogTestMessage(1, dlogMessage);
    
                dlogMessage  = "\tModule 4 Serial Number " + SYSTEMDIAG.ReadSerialNumber( rfMuxBrick1Slot, 0x14);       
                pDatalogger->DLogTestMessage(1, dlogMessage);
    
                dlogMessage  = "\tModule 4 Version Number " + SYSTEMDIAG.ReadBoardVersion( rfMuxBrick1Slot, 0x14);       
                pDatalogger->DLogTestMessage(1, dlogMessage);
    
                dlogMessage  = "\tModule 4 Revision Number " + SYSTEMDIAG.ReadBoardRevision( rfMuxBrick1Slot, 0x14);       
                pDatalogger->DLogTestMessage(1, dlogMessage);
    
                dlogMessage  = "\tModule 4 CPLD Revision " + RFDIAG.GetMuxCPLDRevision( 1, 4);       
                pDatalogger->DLogTestMessage(1, dlogMessage);
    
                pDatalogger->DLogTestMessage(1, "\n");
            }
        }
        RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
    }//portExpInstalled

    dlogMessage = StringS("********************************************************************************\n\n");
    pDatalogger->DLogTestMessage(1, dlogMessage);

    

    REDDRAGON_TRACE("REDDRAGONBase::X_Series_Inventory", "Exit")
} //end of X_Series_Inventory

//--------------------------------------------------------------------------------------------------------
void REDDRAGONBase::ResetMuxesAndPorts()
{
    REDDRAGON_TRACE("REDDRAGONBase::ResetMuxesAndPorts", "ENTER")

    for( unsigned brickNum = 1; brickNum <= 2; ++brickNum )
    {
        if (RFDIAG.GetBrickSlot((RF_BRICK)brickNum) == -1)
            continue;

        // ResetMuxMod - Resets the entire mux. Input is set to isolation. All dsas are set to 31.75dBm. All ports are terminated. A full FPGA reset is issued and the 10V power supplyu is enabled.
        //RFDIAG.SetMuxType(RF_MUX_TYPE_QUAD);
        RFDIAG.ResetMux(brickNum, 1);
        RFDIAG.ResetMux(brickNum, 2);
        RFDIAG.ResetMux(brickNum, 3);
        // Mux Isolation - tpham suggests this - not sure this is necessary since it should be done in ResetMux
        BoolS1D termMux(4, true);
        RFDIAG.SetMuxOutputTerminated(brickNum, 1, termMux);  // terminate the source mux on all ports to avoid isolation problems
        RFDIAG.SetMuxOutputTerminated(brickNum, 2, termMux);  // terminate the source mux on all ports to avoid isolation problems
        RFDIAG.SetMuxOutputTerminated(brickNum, 3, termMux);  // terminate the LO mux on all ports to avoid isolation problems
                                                              // Reset PortMod - Sets up the port to a known state (port terminated, bypass amplifiers, discriminators, diplexers and filters)
        RFDIAG.ResetPort(brickNum, 1);
        RFDIAG.ResetPort(brickNum, 2);
        RFDIAG.ResetPort(brickNum, 3);
        RFDIAG.ResetPort(brickNum, 4);
        // Reset MSB - Disconnects all the output ports of the IF matrix by mux output # (1-4)
        //RFDIAG.DisconnectIFMatrixOutput(brickNum, 1);  API is not supported by Red Dragon
        //RFDIAG.DisconnectIFMatrixOutput(brickNum, 2);  API is not supported by Red Dragon
        //RFDIAG.DisconnectIFMatrixOutput(brickNum, 3);  API is not supported by Red Dragon
        //RFDIAG.DisconnectIFMatrixOutput(brickNum, 4);  API is not supported by Red Dragon
    }
    if(!using_sim) TIME.Wait(2e-3);

    REDDRAGON_TRACE("REDDRAGONBase::ResetMuxesAndPorts", "EXIT")
} // ResetMuxesAndPorts()

//--------------------------------------------------------------------------------------------------------
bool REDDRAGONBase::ConfigureCalObject(REDDRAGON_DIAG_TYPE diagType)
{
    REDDRAGON_TRACE("REDDRAGONBase::ConfigureCalObject", "ENTER")

    bool configStatus = false;
    bool resumeStatus = false;

    // Configure the Cal Object based on UserCalMode and EngineeringCalMode
    REDDRAGON_TRACE("taskConfigIPinML = GetTaskConfiguredPins", "CALL")
    const utl_IPinML taskConfigIPinML = GetTaskConfiguredPins(); // Get all pins that match the Hardware Type Attribute in Task Description
    PinML taskConfigPinML;
    GetPinMLFromIPinML(taskConfigIPinML, taskConfigPinML);
    REDDRAGON_TRACE("taskConfigPinML",   taskConfigPinML)

    // TODO: Remove SetupCalObject feature. In SMC+ on phoenix, taskConfigPinML=UTL_VOID and SetupCalObject crashes - as of 9/14/2011
    if(taskConfigPinML == UTL_VOID) throw TaskIncompleteException("GetPinMLFromIPinML(taskConfigIPinML, taskConfigPinML ) returned taskConfigPinML = UTL_VOID");

    REDDRAGON_TRACE("resumeIsAvailable = pREDDRAGONCalObj->IsResumeAvailable();", "CALL")
    BoolS resumeIsAvailable = pREDDRAGONCalObj->IsResumeAvailable(); // false until implemented
    REDDRAGON_TRACE("resumeIsAvailable",   resumeIsAvailable)
    
    // if any RF Products selected in RF Cal Selector tool, then force incremental cal and incremental FFF mode to use
    // INCREMENTAL_REDDRAGONCALCFG.csv
    int numActiveRFProducts = GetRFProductSelectorActiveProducts().size();
    
    if (numActiveRFProducts > 0)
        UseIncrementalFFF = true;

    // Determine UserCalMode based on ForceFullCal and ResumeCal Global Options
    REDDRAGON_TRACE("diagType",  diagType)
    if(diagType == REDDRAGON_DIAG_TYPE_CAL)
    {
        if(ResumeCal == true && resumeIsAvailable == true)
        {
            UserCalMode = RF_CALIBRATION_RESUME_CAL;
            UserCalModeString = "RESUME";
        }
        else
        {
            if(ForceFullCal == true && numActiveRFProducts == 0)
            {
                UserCalMode = RF_CALIBRATION_FULL_CAL;
                UserCalModeString = "FULL";
            }
            else
            {
                //SMART_CAL = incremental cal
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
    REDDRAGON_TRACE("UserCalMode",  UserCalMode)
    REDDRAGON_TRACE("UserCalModeString",  UserCalModeString)

    REDDRAGON_TRACE("UseServiceFFF",  UseServiceFFF)
    REDDRAGON_TRACE("UseDefaultFFF",  UseDefaultFFF)
    REDDRAGON_TRACE("UseIncrementalFFF",  UseIncrementalFFF)

    REDDRAGON_TRACE("SetupCalObject", "CALL")
    resumeStatus = pREDDRAGONCalObj->SetupCalObject(UserCalMode, taskConfigPinML, UseServiceFFF, UseDefaultFFF, UseIncrementalFFF);
    REDDRAGON_TRACE("resumeStatus",  resumeStatus)
    // TODO: UserCalMode, taskConfigPinML, calFactorType Arguments not handled yet by calobject.
    // TODO: ResumeCal not handled yet by calobject

    if(UserCalMode == RF_CALIBRATION_RESUME_CAL && resumeStatus == false) 
        throw TaskIncompleteException("Setup Cal Object can not Resume.");

    REDDRAGON_TRACE("configStatus = taskConfigPinML.ValidGroup();", "CALL")
    configStatus = taskConfigPinML.ValidGroup();
    REDDRAGON_TRACE("configStatus",  configStatus)

    if(configStatus == false) 
    {
        throw TaskIncompleteException("Setup Cal Object returned an Invalid Port Group");
    }

    // Determine EngineeringCalMode based on DoSerialMeasure characterization parameter
    REDDRAGON_TRACE("DoSerialMeasure",  DoSerialMeasure)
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
    REDDRAGON_TRACE("EngineeringCalMode",  EngineeringCalMode)
    REDDRAGON_TRACE("EngineeringCalModeString",  EngineeringCalModeString)

    REDDRAGON_TRACE("LoadEngineeringCalMode", "CALL")
    pREDDRAGONCalObj->LoadEngineeringCalMode(EngineeringCalMode);  // SERIAL or PARALLEL

    REDDRAGON_TRACE("REDDRAGONBase::ConfigureCalObject", "EXIT")
    return( configStatus );
} // ConfigureCalObject()


//-------------------------------------------------------------------------------------------------
FloatS REDDRAGONBase::GetMsrPathNomGain( RF_RCV_PATH rcvPath, RF_PORT_DISCRIMINATOR discriminator, FloatS freqS, int fcNum)
{
    REDDRAGON_TRACE("REDDRAGONBase::GetMsrPathNomGain", "ENTER")
    REDDRAGON_TRACE_COUT << "REDDRAGONBase::GetMsrPathNomGain( " << freqS << ");" << endl;

    FloatS nomGainS = 0.0;
    int pathIndex = (int)rcvPath;
    int freqIndex = 0;

    // array of gains, row 0 is freqs, row 1 to 4 are path gains

/* FUNCTIONAL SPEC
        { 0.1e9, 1.0e9,  2.0e9,  3.0e9,  4.0e9,  5.0e9,  6.0e9, 7.0e9, 8.0e9, 9.0e9,  10.0e9  }, // freq                                                                                                  
        { 59.1,  57.1,   55.1,   53.0,   51.0,   48.9,   46.8,   44.8,  42.7,  40.7,    38.6  }, // path1 Scalar1
        { 42.5,  40.8,   39.1,   37.4,   35.7,   33.9,   32.2,   30.5,  28.8,  27.0,    25.3  }, // path2 Scalar2
        { 42.5,  40.8,   39.1,   37.4,   35.7,   33.9,   32.2,   30.5,  28.8,  27.0,    25.3  }, // path3 Scalar3
        { 25.9,   24.5,   23.1,   21.8,   20.4,   19.0,   17.6,   16.2,  14.8,  13.4,    12.0 }, // path4 Scalar4

        { 17.0,   15.7,   14.4,   13.0,   11.7,   10.4,    9.1,    7.8,   6.5,   5.1,     3.8 }, // path5 HiPower(Reflect Bypass)
        { 34.0,   32.0,   30.4,   28.7,   27.0,   25.4,   23.7,   22.1,  20.4,  18.8,    17.1 }, // path6 Incident Gain
        { 17.0,   15.7,   14.4,   13.0,   11.7,   10.4,    9.1,    7.8,   6.5,   5.1,     3.8 }, // path7 Incident Bypass
        { 34.0,   32.0,   30.4,   28.7,   27.0,   25.4,   23.7,   22.1,  20.4,  18.8,    17.1 }, // path8 Reflect Gain
        { 17.0,   15.7,   14.4,   13.0,   11.7,   10.4,    9.1,    7.8,   6.5,   5.1,     3.8 }, // path9 Reflect Bypass
*/
/*
//OBSERVED DATA
// Lowest frequency extended to 10MHz to support Ops 
// 9GHz and 10GHz expected values are interpolated from the other frequecies
// (should be re-visited if/when the frequencies are extended beyond REDDRAGON_MAX_FREQUENCY_SPEC
//      { 0.1e9, 1.0e9,  2.0e9,  3.0e9,  4.0e9,  5.0e9,  6.0e9, 7.0e9, 8.0e9, 9.0e9,  10.0e9  }, // freq                                                                                                  
        { 0.009999e9, 1.0e9,  2.0e9,  3.0e9,  4.0e9,  5.0e9,  6.0e9, 7.0e9, 8.0e9, 9.0e9,  10.0e9  }, // freq                                                                                                  
        { 56.7,  53.8,   50.9,   50.5,   48.1,   45.8,   45.4,   41.5,  41.5,  29.1,    21.0  }, // path1 Scalar1
        { 39.0,  37.0,   34.0,   33.0,   31.0,   29.5,   29.5,   26.5,  26.2,  19.4,    12.0  }, // path2 Scalar2
        { 40.0,  38.0,   35.0,   34.0,   32.0,   30.5,   29.5,   25.0,  26.3,  15.4,     8.0  }, // path3 Scalar3
        { 21.5,   18.8,   16.7,   15.8,   14.5,   12.8,   13.1,   9.9,  10.9,  5.1,     -1.0  }, // path4 Scalar4

        { -8.6,   -3.7,   -3.1,   -5.4,   -7.7,   -7.5,   -7.9,  -11.9, -11.0, -13.6,  -16.5  }, // path5 HiPower(Reflect Bypass)
        { 11.0,   15.0,   15.8,   14.0,   11.2,   11.0,   11.0,    5.0,   6.5,  0.5,    -6.0  }, // path6 Incident Gain
        { -8.1,   -3.0,   -1.7,   -3.5,   -5.8,   -5.8,   -3.6,   -10.0, -8.6, -10.6,  -14.5  }, // path7 Incident Bypass
        { 12.0,   16.0,   17.0,   15.0,   12.0,   12.0,   10.3,    3.2,   4.2,  -2.0,   -9.0  }, // path8 Reflect Gain
        { -8.6,   -3.7,   -3.1,   -5.4,   -7.7,   -7.5,   -7.9,  -12.5, -13.3, -14.9,  -18.0  }, // path9 Reflect Bypass
    };
*/

  
//OBSERVED DATA MC modified for discriminators
// Lowest frequency extended to 10MHz to support Ops 
// 9GHz and 10GHz expected values are interpolated from the other frequecies
// (should be re-visited if/when the frequencies are extended beyond REDDRAGON_MAX_FREQUENCY_SPEC

    // MK: extend to 10.6GHz
     double pathGains[4][10][15] =
     {
        {//Disc 0 3.2Ghz
           { 0.009999e9, 1.0e9,   1.2e9, 1.4e9,  1.6e9, 1.8e9, 2.0e9,  3.0e9,  4.0e9,  5.0e9,  6.0e9, 7.0e9,  8.0e9,  9.0e9,  10.6e9  }, // freq                                                                                                  
           { 56.7,        53.8,   50.9,   50.9,   50.9,  50.9,  50.9,   50.5,   48.1,   45.8,   45.4,   41.5,  41.5,   29.1,    21.0  }, // path1 Scalar1
           { 39.0,        37.0,   34.0,   34.0,   34.0,  34.0,  34.0,   33.0,   31.0,   29.5,   29.5,   26.5,  26.2,   19.4,    12.0  }, // path2 Scalar2
           { 40.0,        38.0,   35.0,   35.0,   35.0,  35.0,  35.0,   34.0,   32.0,   30.5,   29.5,   25.0,  26.3,   15.4,     8.0  }, // path3 Scalar3
           { 21.5,        18.8,   16.7,   16.7,   16.7,  16.7,  16.7,   15.8,   14.5,   12.8,   13.1,    9.9,  10.9,   5.1,    -1.0   }, // path4 Scalar4

           { -8.6,        -3.7,   -3.1,   -3.1,   -3.1,  -3.1,  -3.1,   -5.4,   -7.7,   -7.5,   -7.9,   -11.9,  -11.0, -13.6,  -16.5  }, // path5 HiPower(Reflect Bypass)
           { 11.0,        15.0,   15.8,   15.8,   15.8,  15.8,  15.8,   14.0,   11.2,   11.0,   11.0,    5.0,   6.5,   0.5,    -6.0   }, // path6 Incident Gain
           { -8.1,        -3.0,   -1.7,   -1.7,   -1.7,  -1.7,  -1.7,   -3.5,   -5.8,   -5.8,   -3.6,   -10.0,  -8.6,  -10.6,  -14.5  }, // path7 Incident Bypass
           { 12.0,        16.0,   17.0,   17.0,   17.0,  17.0,  17.0,   15.0,   12.0,   12.0,   10.3,    3.2,   4.2,   -2.0,   -9.0   }, // path8 Reflect Gain
           { -8.6,        -3.7,   -3.1,   -3.1,   -3.1,  -3.1,  -3.1,   -5.4,   -7.7,   -7.5,   -7.9,   -12.5,  -13.3, -14.9,  -18.0  }, // path9 Reflect Bypass
        },
        {//Disc 1 1.6Ghz
           { 0.009999e9, 1.0e9,   1.2e9, 1.4e9,  1.6e9,  1.8e9,  2.0e9,  3.0e9,  4.0e9,  5.0e9,  6.0e9, 7.0e9,   8.0e9,  9.0e9,   10.6e9 }, // freq                                                                                                  
           { 23.0,       23.0,    23.0,  44.0,    55.0,   55.0,   50.9,   50.5,   48.1,   45.8,   45.4,  41.5,    41.5,   29.1,    21.0  }, // path1 Scalar1
           { 6.0,        6.0,     8.0,   28.0,    37.0,   37.0,   37.0,   33.0,   31.0,   29.5,   29.5,  26.5,    26.2,   19.4,    12.0  }, // path2 Scalar2
           { 6.0,        6.0,     8.0,   27.0,    37.0,   37.0,   37.0,   34.0,   32.0,   30.5,   29.5,  25.0,    26.3,   15.4,    8.0   }, // path3 Scalar3
           { -11.0,     -11.0,    -9.0,  10.0,    20.0,   20.0,   20.0,   15.8,   14.5,   12.8,   13.1,  9.9,     10.9,   5.1,    -1.0   }, // path4 Scalar4
           { -32.0,     -32.0,    -30,   -10.0,   -3.1,   -3.1,   -3.1,   -5.4,   -7.7,   -7.5,   -7.9,  -11.9,   -11.0,  -13.6,  -16.5 }, // path5 HiPower(Reflect Bypass)
           { -15.0,     -15.0,    -13.0,  7.0,    15.8,   15.8,   15.8,   14.0,   11.2,   11.0,   11.0,  5.0,     6.5,    0.5,    -6.0   }, // path6 Incident Gain
           { -30.0,     -30.0,    -30.0, -10.0,   -1.7,   -1.7,   -1.7,   -3.5,   -5.8,   -5.8,   -3.6,  -10.0,   -8.6,   -10.6,  -14.5  }, // path7 Incident Bypass
           { -15.0,     -15.0,    -13.0,  6.0,    10.0,   10.0,   10.0,   15.0,   12.0,   12.0,   10.3,  3.2,     4.2,    -2.0,   -9.0   }, // path8 Reflect Gain
           { -8.6,      -3.7,     -3.1,  -3.1,    -3.1,   -3.1,   -3.1,   -5.4,   -7.7,   -7.5,   -7.9,  -12.5,   -13.3,  -14.9,  -18.0  }, // path9 Reflect Bypass

        },
        {//Disc 2 Bypass
           { 0.009999e9, 1.0e9,   1.2e9, 1.4e9,  1.6e9, 1.8e9, 2.0e9,  3.0e9,  4.0e9,  5.0e9,  6.0e9, 7.0e9,  8.0e9,  9.0e9,  10.6e9  }, // freq                                                                                                  
           { 56.7,        53.8,   50.9,   50.9,   50.9,  50.9,  50.9,   50.5,   48.1,   45.8,   45.4,   41.5,  41.5,   29.1,    21.0  }, // path1 Scalar1
           { 39.0,        37.0,   34.0,   34.0,   34.0,  34.0,  34.0,   33.0,   31.0,   29.5,   29.5,   26.5,  26.2,   19.4,    12.0  }, // path2 Scalar2
           { 40.0,        38.0,   35.0,   35.0,   35.0,  35.0,  35.0,   34.0,   32.0,   30.5,   29.5,   25.0,  26.3,   15.4,     8.0  }, // path3 Scalar3
           { 21.5,        18.8,   16.7,   16.7,   16.7,  16.7,  16.7,   15.8,   14.5,   12.8,   13.1,    9.9,  10.9,   5.1,    -1.0   }, // path4 Scalar4

           { -8.6,        -3.7,   -3.1,   -3.1,   -3.1,  -3.1,  -3.1,   -5.4,   -7.7,   -7.5,   -7.9,   -11.9,  -11.0, -13.6,  -16.5  }, // path5 HiPower(Reflect Bypass)
           { 11.0,        15.0,   15.8,   15.8,   15.8,  15.8,  15.8,   14.0,   11.2,   11.0,   11.0,    5.0,   6.5,   0.5,    -6.0   }, // path6 Incident Gain
           { -8.1,        -3.0,   -1.7,   -1.7,   -1.7,  -1.7,  -1.7,   -3.5,   -5.8,   -5.8,   -3.6,   -10.0,  -8.6,  -10.6,  -14.5  }, // path7 Incident Bypass
           { 12.0,        16.0,   17.0,   17.0,   17.0,  17.0,  17.0,   15.0,   12.0,   12.0,   10.3,    3.2,   4.2,   -2.0,   -9.0   }, // path8 Reflect Gain
           { -8.6,        -3.7,   -3.1,   -3.1,   -3.1,  -3.1,  -3.1,   -5.4,   -7.7,   -7.5,   -7.9,   -12.5,  -13.3, -14.9,  -18.0  }, // path9 Reflect Bypass
        },
        {//Disc 4 5Ghz
           { 0.009999e9, 1.0e9,   1.2e9, 1.4e9,  1.6e9, 1.8e9, 2.0e9,  3.0e9,  4.0e9,  5.0e9,  6.0e9, 7.0e9,  8.0e9,  9.0e9,  10.6e9  }, // freq                                                                                                  
           { 56.7,        53.8,   50.9,   50.9,   50.9,  50.9,  50.9,   50.5,   48.1,   45.8,   45.4,   41.5,  41.5,   29.1,    21.0  }, // path1 Scalar1
           { 39.0,        37.0,   34.0,   34.0,   34.0,  34.0,  34.0,   33.0,   31.0,   29.5,   29.5,   26.5,  26.2,   19.4,    12.0  }, // path2 Scalar2
           { 40.0,        38.0,   35.0,   35.0,   35.0,  35.0,  35.0,   34.0,   32.0,   30.5,   29.5,   25.0,  26.3,   15.4,     8.0  }, // path3 Scalar3
           { 21.5,        18.8,   16.7,   16.7,   16.7,  16.7,  16.7,   15.8,   14.5,   12.8,   13.1,    9.9,  10.9,   5.1,    -1.0  }, // path4 Scalar4

           { -8.6,        -3.7,   -3.1,   -3.1,   -3.1,  -3.1,  -3.1,   -5.4,   -7.7,   -7.5,   -7.9,   -11.9,  -11.0, -13.6,  -16.5  }, // path5 HiPower(Reflect Bypass)
           { 11.0,        15.0,   15.8,   15.8,   15.8,  15.8,  15.8,   14.0,   11.2,   11.0,   11.0,    5.0,   6.5,   0.5,    -6.0  }, // path6 Incident Gain
           { -8.1,        -3.0,   -1.7,   -1.7,   -1.7,  -1.7,  -1.7,   -3.5,   -5.8,   -5.8,   -3.6,   -10.0,  -8.6,  -10.6,  -14.5  }, // path7 Incident Bypass
           { 12.0,        16.0,   17.0,   17.0,   17.0,  17.0,  17.0,   15.0,   12.0,   12.0,   10.3,    3.2,   4.2,   -2.0,   -9.0  }, // path8 Reflect Gain
           { -8.6,        -3.7,   -3.1,   -3.1,   -3.1,  -3.1,  -3.1,   -5.4,   -7.7,   -7.5,   -7.9,   -12.5,  -13.3, -14.9,  -18.0  }, // path9 Reflect Bypass
        },
     };

    //temporary gain tables for lower freqs supported by FC 1 and 17
    double lowFreqGains[10][4] =
    {
        {9.999e6, 25e6, 100e6, 600e6}, 
        {36,      44,   49.5,  48.8},
        {24,      31.5, 33.1,  31.5},
        {24,      30.1, 33.1,  31.1},
        {11.5,    17.5, 16.5,  13.5},
        
        {-50,     -36,  -25,  -13},
        {-38,     -24,  -9.1,  5.1},
        {-50,     -36,  -25,  -12.5},
        {-38,     -24,  -9.1,  4.5},
        {-50,     -36,  -25,  -13}
    };

    // find freqIndex that is greater than the freq of interest
    bool found = false;
    //if no fcNum passed in, use the regular table
    if(fcNum != 1 && fcNum != 17)
    for( freqIndex = 1; freqIndex < 15; freqIndex++ )
    {
        if(freqS > pathGains[int(discriminator)][0][freqIndex - 1] && freqS <= pathGains[int(discriminator)][0][freqIndex])
        {
            found = true;
            break;
        }
    }
    else  
        for( freqIndex = 1; freqIndex < 4; freqIndex++ )
        {
            if(freqS > lowFreqGains[0][freqIndex - 1] && freqS <= lowFreqGains[0][freqIndex])
            {
                found = true;
                break;
            }
        }
    

    // Warn if freq is out of range
    if(!found)
    {
        pDatalogger->DLogTestMessage(1, "WARNING: getMsrPathNomGain frequency is out of range");
    }

    // calculate the gain between freqIndex and FreqIndex-1 for path
    if(fcNum != 1 && fcNum != 17)
    {
    double loFreq = pathGains[int(discriminator)][0][freqIndex - 1];
    double hiFreq = pathGains[int(discriminator)][0][freqIndex];
    double loGain = pathGains[int(discriminator)][pathIndex][freqIndex - 1];
    double hiGain = pathGains[int(discriminator)][pathIndex][freqIndex];
    nomGainS = ((freqS - loFreq) / (hiFreq - loFreq) * (hiGain - loGain)) + loGain;
    }
    else
    {
        double loFreq = lowFreqGains[0][freqIndex - 1];
        double hiFreq = lowFreqGains[0][freqIndex];
        double loGain = lowFreqGains[pathIndex][freqIndex - 1];
        double hiGain = lowFreqGains[pathIndex][freqIndex];
        nomGainS = ((freqS - loFreq) / (hiFreq - loFreq) * (hiGain - loGain)) + loGain;
    }
            
    REDDRAGON_TRACE("REDDRAGONBase::GetMsrPathNomGain", "EXIT")
    return nomGainS;
} // GetMsrPathNomGain

//-------------------------------------------------------------------------------------------------
FloatS REDDRAGONBase::GetMsrPathNomLevelIn( RF_RCV_PATH rcvPath, FloatS freqS, RFPrecisionS precision, int fcNum)
{
    REDDRAGON_TRACE("REDDRAGONBase::GetMsrPathNomLevelIn", "ENTER")

    FloatS NomLevelInS = 0.0;

    // calculate the input level based on the nominal path gain and precision desired
    FloatS nomGainS = GetMsrPathNomGain( rcvPath,RF_PORT_DISCRIMINATOR_BYPASS,freqS, fcNum);
    FloatS digNomLevelS = precision==RF_HIGH_PRECISION ? 4.0 : 9.0;

    NomLevelInS = digNomLevelS - nomGainS - 4.0; //-4.0 for headroom
    
    REDDRAGON_TRACE("REDDRAGONBase::GetMsrPathNomLevelIn", "EXIT")
    return NomLevelInS;
}

//--------------------------------------------------------------------------------------------------------
// Add Discriminator Cross Over Frequencies 
fffMap MapFFFAddDiscriminatorCrossOverFreqs(fffMap origMap)
{

    bool mapFFFTrace = false;
    if(mapFFFTrace) cout << "Executing -> " << "MapFFFAddDiscriminatorCrossOverFreqs " << endl;

    doubleSet *pOrigFreqList;
    fffMapIter mapIter;

    for( mapIter = origMap.begin(); mapIter != origMap.end(); mapIter++ )
    {
        unsigned short portNum = (*mapIter).first.first; //the first element is the port number
        pOrigFreqList = &(*mapIter).second; //the second element is the port Frequency List
        
        if(mapFFFTrace) cout << "portNum = " << portNum << ", Add Frequencies 2.0e8, 4.0e8 & 6.0e8 "; 
            pOrigFreqList->insert(2.0e9); // could iterate through frequencies and insert if there are frequencies below 4.0HGz
            pOrigFreqList->insert(4.0e9); // could iterate through frequencies and insert if there are frequencies between 2.0HGz and 6.0GHz
            pOrigFreqList->insert(6.0e9); // could iterate through frequencies and insert if there are frequencies between 4.0HGz and 10.0GHz
    } //mapiter

    return origMap;
} // end MapFFFAddDiscriminatorCrossOverFreqs

//--------------------------------------------------------------------------------------------------------
fffMap MapFFFAddBuddies(fffMap origMap)
{

    bool mapFFFTrace = false;
    if(mapFFFTrace) cout << "Executing -> " << "REDDRAGONBase::MapFFFToOnePortPerModule " << endl;
    
    if (REDDRAGON_SUPPORT::isRD6()) 
        origMap = REDDRAGONFunctions::MapFFFRemoveNonRD6Ports(origMap);
    
    FloatS maxFreq = RFDIAG.GetMaxSourceFrequency();

    doubleSet origFreqList, newFreqList;
    fffMapIter mapIter;
    doubleSet portFreqSets[32];  //used to filter out duplicate frequencies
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
        case 3:
            {    //loop through all the frequencies for this port and add it to the set
                for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ )
                {
                    if(mapFFFTrace)	cout << "Adding " <<  *origFreqListIter << "to set 0 and buddy 2" << endl;
                    if(*origFreqListIter <= maxFreq)
                    {
                        portFreqSets[0].insert(*origFreqListIter);
                        portFreqSets[2].insert(*origFreqListIter);
                    }
                }
                break;
            }
        case 2:
        case 4:
            {    //loop through all the frequencies for this port and add it to the set
                for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ )
                {
                    if(mapFFFTrace)	cout << "Adding " <<  *origFreqListIter << "to set 1 and buddy 3" << endl;
                    if(*origFreqListIter <= maxFreq)
                    {
                        portFreqSets[1].insert(*origFreqListIter);
                        portFreqSets[3].insert(*origFreqListIter);
                    }
                }
                break;
            }

            
        case 5:
        case 7:
            {    //loop through all the frequencies for this port and add it to the set
                for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ )
                {
                    if(mapFFFTrace)	cout << "Adding " <<  *origFreqListIter << "to set 4 and buddy 6" << endl;
                    if(*origFreqListIter <= maxFreq)
                    {
                        portFreqSets[4].insert(*origFreqListIter);
                        portFreqSets[6].insert(*origFreqListIter);
                    }
                }
                break;
            }
            
        case 6:
        case 8:
            {    //loop through all the frequencies for this port and add it to the set
                for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ )
                {
                    if(mapFFFTrace)	cout << "Adding " <<  *origFreqListIter << "to set 5 and buddy 7" << endl;
                    if(*origFreqListIter <= maxFreq)
                    {
                        portFreqSets[5].insert(*origFreqListIter);
                        portFreqSets[7].insert(*origFreqListIter);
                    }
                }
                break;
            }
           
        case 9:
        case 11:
            {    //loop through all the frequencies for this port and add it to the set
                for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ )
                {
                    if(mapFFFTrace)	cout << "Adding " <<  *origFreqListIter << "to set 8 and buddy 10" << endl;
                    if(*origFreqListIter <= maxFreq)
                    {
                        portFreqSets[8].insert(*origFreqListIter);
                        portFreqSets[10].insert(*origFreqListIter);
                    }
                }
                break;
            }
           
        case 10:
        case 12:
            {    //loop through all the frequencies for this port and add it to the set
                for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ )
                {
                    if(mapFFFTrace)	cout << "Adding " <<  *origFreqListIter << "to set 9 and buddy 11" << endl;
                    if(*origFreqListIter <= maxFreq)
                    {
                        portFreqSets[9].insert(*origFreqListIter);
                        portFreqSets[11].insert(*origFreqListIter);
                    }
                }
                break;
            }
                  
        case 13:
        case 15:
            {    //loop through all the frequencies for this port and add it to the set
                for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ )
                {
                    if(mapFFFTrace)	cout << "Adding " <<  *origFreqListIter << "to set 12 and buddy 14" << endl;
                    if(*origFreqListIter <= maxFreq)
                    {
                        portFreqSets[12].insert(*origFreqListIter);
                        portFreqSets[14].insert(*origFreqListIter);
                    }
                }
                break;
            }
                  
        case 14:
        case 16:
            {    //loop through all the frequencies for this port and add it to the set
                for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ )
                {
                    if(mapFFFTrace)	cout << "Adding " <<  *origFreqListIter << "to set 13 and buddy 15" << endl;
                    if(*origFreqListIter <= maxFreq)
                    {
                        portFreqSets[13].insert(*origFreqListIter);
                        portFreqSets[15].insert(*origFreqListIter);
                    }
                }
                break;
            }
                  
 
        case 17:
        case 19:
            {    //loop through all the frequencies for this port and add it to the set
                for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ )
                {
                    if(mapFFFTrace)	cout << "Adding " <<  *origFreqListIter << "to set 16 and buddy 18" << endl;
                    if(*origFreqListIter <= maxFreq)
                    {
                        portFreqSets[16].insert(*origFreqListIter);
                        portFreqSets[18].insert(*origFreqListIter);
                    }
                }
                break;
            }
        case 18:
        case 20:
            {    //loop through all the frequencies for this port and add it to the set
                for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ )
                {
                    if(mapFFFTrace)	cout << "Adding " <<  *origFreqListIter << "to set 17 and buddy 19" << endl;
                    if(*origFreqListIter <= maxFreq)
                    {
                        portFreqSets[17].insert(*origFreqListIter);
                        portFreqSets[19].insert(*origFreqListIter);
                    }
                }
                break;
            }

            
        case 21:
        case 23:
            {    //loop through all the frequencies for this port and add it to the set
                for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ )
                {
                    if(mapFFFTrace)	cout << "Adding " <<  *origFreqListIter << "to set 20 and buddy 22" << endl;
                    if(*origFreqListIter <= maxFreq)
                    {
                        portFreqSets[20].insert(*origFreqListIter);
                        portFreqSets[22].insert(*origFreqListIter);
                    }
                }
                break;
            }
            
        case 22:
        case 24:
            {    //loop through all the frequencies for this port and add it to the set
                for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ )
                {
                    if(mapFFFTrace)	cout << "Adding " <<  *origFreqListIter << "to set 21 and buddy 23" << endl;
                    if(*origFreqListIter <= maxFreq)
                    {
                        portFreqSets[21].insert(*origFreqListIter);
                        portFreqSets[23].insert(*origFreqListIter);
                    }
                }
                break;
            }
           
        case 25:
        case 27:
            {    //loop through all the frequencies for this port and add it to the set
                for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ )
                {
                    if(mapFFFTrace)	cout << "Adding " <<  *origFreqListIter << "to set 24 and buddy 26" << endl;
                    if(*origFreqListIter <= maxFreq)
                    {
                        portFreqSets[24].insert(*origFreqListIter);
                        portFreqSets[26].insert(*origFreqListIter);
                    }
                }
                break;
            }
           
        case 26:
        case 28:
            {    //loop through all the frequencies for this port and add it to the set
                for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ )
                {
                    if(mapFFFTrace)	cout << "Adding " <<  *origFreqListIter << "to set 25 and buddy 27" << endl;
                    if(*origFreqListIter <= maxFreq)
                    {
                        portFreqSets[25].insert(*origFreqListIter);
                        portFreqSets[27].insert(*origFreqListIter);
                    }
                }
                break;
            }
                  
        case 29:
        case 31:
            {    //loop through all the frequencies for this port and add it to the set
                for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ )
                {
                    if(mapFFFTrace)	cout << "Adding " <<  *origFreqListIter << "to set 28 and buddy 30" << endl;
                    if(*origFreqListIter <= maxFreq)
                    {
                        portFreqSets[28].insert(*origFreqListIter);
                        portFreqSets[30].insert(*origFreqListIter);
                    }
                }
                break;
            }
                  
        case 30:
        case 32:
            {    //loop through all the frequencies for this port and add it to the set
                for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ )
                {
                    if(mapFFFTrace)	cout << "Adding " <<  *origFreqListIter << "to set 29 and buddy 31" << endl;
                    if(*origFreqListIter <= maxFreq)
                    {
                        portFreqSets[29].insert(*origFreqListIter);
                        portFreqSets[31].insert(*origFreqListIter);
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

    for( int i = 1; i <= 32; i++ )
    {
        doubleSet::iterator portFreqSetIter;
        newFreqList.clear();
        for( portFreqSetIter = portFreqSets[i - 1].begin(); portFreqSetIter != portFreqSets[i - 1].end(); portFreqSetIter++ ) 
            newFreqList.insert(*portFreqSetIter);
        if(!newFreqList.empty()) newMap[pair<int, int>(i, 0)] = newFreqList; 
    }
    
    //fffMap newMap2 = MapFFFAddDiscriminatorCrossOverFreqs(  newMap);

    return newMap;
} // end MapFFFAddBuddies








//--------------------------------------------------------------------------------------------------------
fffMap MapFFFToOnePortPerModule(fffMap origMap)
{

    bool mapFFFTrace = false;
    if(mapFFFTrace) cout << "Executing -> " << "REDDRAGONBase::MapFFFToOnePortPerModule " << endl;
    

    if (REDDRAGON_SUPPORT::isRD6()) 
        origMap = REDDRAGONFunctions::MapFFFRemoveNonRD6Ports(origMap);
    
    //get max gen freq, fix to 8.5GHz if not 6GHz 
    FloatS maxFreq = RFDIAG.GetMaxSourceFrequency();
    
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
                    if(*origFreqListIter <= maxFreq)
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
                    if(*origFreqListIter <= maxFreq)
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
                    if(*origFreqListIter <= maxFreq)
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
                    if(*origFreqListIter <= maxFreq)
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
                    if(*origFreqListIter <= maxFreq)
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
                    if(*origFreqListIter <= maxFreq)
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
                    if(*origFreqListIter <= maxFreq)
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
                    if(*origFreqListIter <= maxFreq)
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
//Remove all frequencies less than or equal to 6.0GHz
//Remove all frequencies greater than 8.0GHz
fffMap MapFFFToOnePortPerModuleRemoveEqualBelow6GHzAbove8GHz(fffMap origMap)
{

    bool mapFFFTrace = false;
    if(mapFFFTrace) cout << "Executing -> " << "REDDRAGONBase::MapFFFToOnePortPerModuleRemoveEqualBelow6GHzAbove8GHz " << endl;
    

    if (REDDRAGON_SUPPORT::isRD6()) 
        origMap = REDDRAGONFunctions::MapFFFRemoveNonRD6Ports(origMap);
    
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
                    if((*origFreqListIter > 6.0e9) && (*origFreqListIter <= 8.0e9))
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
                    if((*origFreqListIter > 6.0e9) && (*origFreqListIter <= 8.0e9))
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
                    if((*origFreqListIter > 6.0e9) && (*origFreqListIter <= 8.0e9))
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
                    if((*origFreqListIter > 6.0e9) && (*origFreqListIter <= 8.0e9))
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
                    if((*origFreqListIter > 6.0e9) && (*origFreqListIter <= 8.0e9))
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
                    if((*origFreqListIter > 6.0e9) && (*origFreqListIter <= 8.0e9))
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
                    if((*origFreqListIter > 6.0e9) && (*origFreqListIter <= 8.0e9))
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
                    if((*origFreqListIter > 6.0e9) && (*origFreqListIter <= 8.0e9))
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
} // end MapFFFToOnePortPerModuleRemoveEqualBelow6GHzAbove8GHz

//--------------------------------------------------------------------------------------------------------
fffMap MapFFFToOnePortPerModule6GHzTo8GHz(fffMap origMap)
{

    bool mapFFFTrace = false;
    if(mapFFFTrace) cout << "Executing -> " << "REDDRAGONBase::MapFFFToOnePortPerModule6GHzTo8GHz " << endl;
    
    FloatS minFreq = 6.0e9;
    FloatS maxFreq = 8.0e9;
    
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
                    if((*origFreqListIter <= maxFreq) && (*origFreqListIter >= minFreq))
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
                    if((*origFreqListIter <= maxFreq) && (*origFreqListIter >= minFreq))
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
                    if((*origFreqListIter <= maxFreq) && (*origFreqListIter >= minFreq))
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
                    if((*origFreqListIter <= maxFreq) && (*origFreqListIter >= minFreq))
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
                    if((*origFreqListIter <= maxFreq) && (*origFreqListIter >= minFreq))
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
                    if((*origFreqListIter <= maxFreq) && (*origFreqListIter >= minFreq))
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
                    if((*origFreqListIter <= maxFreq) && (*origFreqListIter >= minFreq))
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
                    if((*origFreqListIter <= maxFreq) && (*origFreqListIter >= minFreq))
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
} // end MapFFFToOnePortPerModule6GHzTo8GHz

//--------------------------------------------------------------------------------------------------------
//Remove all frequencies less than 10MHz
//Remove all frequencies greater than 8.5GHz
fffMap MapFFFRemoveBelow600MHzAbove8500MHz(fffMap origMap)
{

    bool mapFFFTrace = true;
    if( mapFFFTrace ) cout << "Executing -> " << "MapFFFRemoveBelow10MHzAbove8500MHz " << endl;


    if (REDDRAGON_SUPPORT::isRD6()) 
        origMap = REDDRAGONFunctions::MapFFFRemoveNonRD6Ports(origMap);
    
    doubleSet* pOrigFreqList;
    fffMapIter mapIter;
    FloatS maxFreq = RFDIAG.GetMaxSourceFrequency();
    if(maxFreq > 8.5e9) maxFreq = 8.5e9;

    for (mapIter = origMap.begin(); mapIter != origMap.end();mapIter++)
    {
        unsigned short portNum = (*mapIter).first.first; //the first element is the port number
        unsigned short portNum2 = (*mapIter).first.second;
        
        //TODO: this excludes portmodule 1-4 pairs, may need to be changed for multiport support
        /*
        if(portNum2 != 0 && ((((portNum - 1) / 2 % 4) + 1) == 1 && (((portNum2 - 1) / 2 % 4) + 1) == 4
        || (((portNum2 - 1) / 2 % 4) + 1) == 1 && (((portNum - 1) / 2 % 4) + 1) == 4))
        {
            std::cout << "erased pair: " << portNum << ", " << portNum2 << std::endl;
            origMap.erase(mapIter);           
            continue;
        }
        */
                
        pOrigFreqList = &(*mapIter).second; //the second element is the port Frequency List
        doubleSet::iterator myFreqIter;
        for (myFreqIter = pOrigFreqList->begin(); myFreqIter != pOrigFreqList->end();myFreqIter++)

          if ((*myFreqIter < 10e6) || (*myFreqIter > maxFreq))
                pOrigFreqList->erase(*myFreqIter);

    }//mapiter

    return origMap;
} // end MapFFFRemoveBelow10MHzAbove8500MHz


fffMap MapFFFRemoveVectorFreqs(fffMap origMap)
{
    bool mapFFFTrace = false;
    if( mapFFFTrace ) cout << "Executing -> " << "MapFFFRemoveVectorFreqs " << endl;

    if (REDDRAGON_SUPPORT::isRD6()) 
        origMap = REDDRAGONFunctions::MapFFFRemoveNonRD6Ports(origMap);
    
    doubleSet* pOrigFreqList;
    fffMapIter mapIter;
    FloatS maxFreq = RFDIAG.GetMaxSourceFrequency();
    if(maxFreq > 8.5e9) maxFreq = 8.5e9;

    for (mapIter = origMap.begin(); mapIter != origMap.end();mapIter++)
    {
        unsigned short portNum = (*mapIter).first.first; //the first element is the port number
        unsigned short portNum2 = (*mapIter).first.second;
                
        pOrigFreqList = &(*mapIter).second; //the second element is the port Frequency List
        doubleSet::iterator myFreqIter;
        for (myFreqIter = pOrigFreqList->begin(); myFreqIter != pOrigFreqList->end();myFreqIter++)

        if ((*myFreqIter < REDDRAGON::REDDRAGON_MIN_VECTOR_FREQ) || (*myFreqIter > maxFreq))
            pOrigFreqList->erase(*myFreqIter);

    }//mapiter

    return origMap;
}


//--------------------------------------------------------------------------------------------------------
//Remove all frequencies less than or equal to 6GHz
//Remove all frequencies greater than 8.0GHz
fffMap MapFFFRemoveEqualBelow6GHzAbove8GHz(fffMap origMap)
{

    bool mapFFFTrace = false;
    if( mapFFFTrace ) cout << "Executing -> " << "MapFFFRemoveBelow10MHzAbove6GHz " << endl;

    
    doubleSet* pOrigFreqList;
    fffMapIter mapIter; 

    for (mapIter = origMap.begin(); mapIter != origMap.end();mapIter++)
    {
        unsigned short portNum = (*mapIter).first.first; //the first element is the port number
        unsigned short portNum2 = (*mapIter).first.second;
        
        //TODO: this excludes portmodule 1-4 pairs, may need to be changed for multiport support
        if(portNum2 != 0 && ((((portNum - 1) / 2 % 4) + 1) == 1 && (((portNum2 - 1) / 2 % 4) + 1) == 4
        || (((portNum2 - 1) / 2 % 4) + 1) == 1 && (((portNum - 1) / 2 % 4) + 1) == 4))
        {
            //std::cout << "erased pair: " << portNum << ", " << portNum2 << std::endl;
            origMap.erase(mapIter);           
            continue;
        }
        
        //std::cout << "included pair: " << portNum << ", " << portNum2 << std::endl;
                
        pOrigFreqList = &(*mapIter).second; //the second element is the port Frequency List
        doubleSet::iterator myFreqIter;
        for (myFreqIter = pOrigFreqList->begin(); myFreqIter != pOrigFreqList->end();myFreqIter++)

          if ((*myFreqIter <= 6.0e9) || (*myFreqIter > 8.0e9))
          {
                pOrigFreqList->erase(*myFreqIter);
                //cout << "WARNING : Focus Frequency " << *myFreqIter << "Hz removed (outside of >6GHz to 8GHz)" << endl;

          }

    }//mapiter

    return origMap;
} // end MapFFFRemoveEqualBelow6GHzAbove8GHz

fffMap MapFFFRemoveAboveMaxSourceFreq(fffMap origMap)
{
    bool mapFFFTrace = false;
    if( mapFFFTrace ) cout << "Executing -> " << "MapFFFRemoveAboveMaxSourceFreq " << endl;


    if (REDDRAGON_SUPPORT::isRD6()) 
        origMap = REDDRAGONFunctions::MapFFFRemoveNonRD6Ports(origMap);
    
    doubleSet* pOrigFreqList;
    fffMapIter mapIter;
    FloatS maxFreq = RFDIAG.GetMaxSourceFrequency();

    for (mapIter = origMap.begin(); mapIter != origMap.end();mapIter++)
    {
        pOrigFreqList = &(*mapIter).second; //the second element is the port Frequency List
        doubleSet::iterator myFreqIter;
        for (myFreqIter = pOrigFreqList->begin(); myFreqIter != pOrigFreqList->end();myFreqIter++)
        {
            if ((*myFreqIter > maxFreq))  
            {
                pOrigFreqList->erase(*myFreqIter);
                //cout << "WARNING : Focus Frequency " << *myFreqIter << "Hz Removed (greater than maxFreq " << maxFreq << "Hz)" << endl;

            }
        }
    }//mapiter

    return origMap;
} // MapFFFRemoveAboveMaxSourceFreq


fffMap MapFFFRemoveBelow6GHzAbove8GHz(fffMap origMap)
{
    bool mapFFFTrace = false;
    if( mapFFFTrace ) cout << "Executing -> " << "MapFFFRemoveAboveMaxSourceFreq " << endl;

    doubleSet* pOrigFreqList;
    fffMapIter mapIter;

    for (mapIter = origMap.begin(); mapIter != origMap.end();mapIter++)
    {
        pOrigFreqList = &(*mapIter).second; //the second element is the port Frequency List
        doubleSet::iterator myFreqIter;
        for (myFreqIter = pOrigFreqList->begin(); myFreqIter != pOrigFreqList->end();myFreqIter++)
        {
          if ((*myFreqIter < 6000e6) || (*myFreqIter > 8000e6))
          {
                pOrigFreqList->erase(*myFreqIter);
                if (*myFreqIter > 8000e6) 
                {
                    //cout << "WARNING : Focus Frequency " << *myFreqIter << "Hz Removed (greater than 8GHz)" << endl;
                }
          }
        }
    }//mapiter

    return origMap;
}

fffSweptMap MapFFFRemoveSweptBelow600MHzAbove8500MHz(fffSweptMap origMap)
{

    bool mapFFFTrace = true;
    if( mapFFFTrace ) cout << "Executing -> " << "MapFFFRemoveSweptBelow600MHzAbove8500MHz " << endl;

    sweepSet* pOrigFreqList;
    fffSweptMapIter mapIter;
    FloatS maxFreq = RFDIAG.GetMaxSourceFrequency();
    if(maxFreq > 8.5e9) maxFreq = 8.5e9;

    for (mapIter = origMap.begin(); mapIter != origMap.end();mapIter++)
    {        
        pOrigFreqList = &(*mapIter).second; //the second element is the port Frequency List
        sweepIter myFreqIter;
        for (myFreqIter = pOrigFreqList->begin(); myFreqIter != pOrigFreqList->end();myFreqIter++)
        {
            double startFreq = std::get<0>(*myFreqIter);
            double stopFreq = std::get<1>(*myFreqIter);
            double stepFreq = std::get<2>(*myFreqIter);
            
            if((startFreq >= maxFreq) || (startFreq + stepFreq > maxFreq) || (stopFreq > maxFreq && fmod(maxFreq - startFreq, stepFreq) != 0)
                || (startFreq < 600e6 && fmod(stopFreq - 600e6, stepFreq) != 0) || fmod(stopFreq - startFreq, stepFreq) != 0)
            {
                int port1 = (&(*mapIter).first)->first;
                int port2 = (&(*mapIter).first)->second;
                
                string message = "Swept FFF entry arguments are either out of bounds or do not meet the modulus requirement, entry will be removed from calibration/verification\nPort1: "
                 + to_string(port1) + ", Port2: " + to_string(port2) + ", Start frequency: "
                 + to_string(startFreq) + ", Stop frequency: " + to_string(stopFreq) + ", Frequency step: " + to_string(stepFreq);
                
                UTL_ReportWarning(message.c_str());
                pOrigFreqList->erase(*myFreqIter);
            }
            //if the startFreq is less than the minimum freq allowed, remove the sweep and replace with a sweep with the min freq (do same with stopFreq and maxFreq)
            else if(startFreq < 600e6 || stopFreq > maxFreq)
            {
                pOrigFreqList->erase(*myFreqIter);
                
                if(startFreq < 600e6)
                    startFreq = 600e6;
                if(stopFreq > maxFreq)
                    stopFreq = maxFreq;
                
                std::tuple<double, double, double> newSweep(startFreq, stopFreq, stepFreq);
                pOrigFreqList->insert(newSweep);
            }
                
        }

    }//mapiter

    return origMap;
} // end MapFFFRemoveBelow600MHzAbove8500MHz


//--------------------------------------------------------------------------------------------------------
bool REDDRAGONBase::DownConvert_Connect(PinML& trigOutPins)
{

    REDDRAGON_TRACE("REDDRAGONBase::DownConvert_Connect", "ENTER")
    REDDRAGON_TRACE("trigOutPins", trigOutPins)

    DownConvertTrigOutPins = trigOutPins;

    RFDIAG.ConnectTrigger(DownConvertTrigOutPins);
    REDDRAGON_TRACE("\tDownConvertTrigOutPins",  DownConvertTrigOutPins)

    REDDRAGON_TRACE("REDDRAGONBase::DownConvert_Connect", "EXIT")
    return( true );
} // DownConvert_Connect


//--------------------------------------------------------------------------------------------------------
bool REDDRAGONBase::DownConvert_SetupForLooping(RF_RCV_PATH msrPath, PinML& msrPorts, UnsignedS& numLoops, UnsignedS capturesPerLoop, FloatS& ifFreq, FloatS& sampleFreq, UnsignedS& numUtps, unsigned int ddcCaptureSize, BoolS syncDDC, BoolS utpSync, BoolS isSwept, int comboIndex)
{
    REDDRAGON_TRACE("REDDRAGONBase::DownConvert_SetupForLooping", "ENTER")
    REDDRAGON_TRACE("msrPath", msrPath)
    REDDRAGON_TRACE("msrPorts", msrPorts)
    REDDRAGON_TRACE("numLoops", numLoops)
    REDDRAGON_TRACE("capturesPerLoop", capturesPerLoop)
    REDDRAGON_TRACE("ifFreq", ifFreq)
    REDDRAGON_TRACE("sampleFreq", sampleFreq)
    REDDRAGON_TRACE("numUtps", numUtps)
    REDDRAGON_TRACE("ddcCaptureSize", ddcCaptureSize)
    REDDRAGON_TRACE("syncDDC", syncDDC)
    REDDRAGON_TRACE("utpSync", utpSync)
    REDDRAGON_TRACE("isSwept", isSwept)
    REDDRAGON_TRACE("comboIndex", comboIndex)

    //---------------------------------------------------------------------------------------------------------------
    // Get combo filter settings
    //---------------------------------------------------------------------------------------------------------------
    IFFilterCombo filterCombo = filterCombos[comboIndex];
    REDDRAGON_TRACE("filterCombo",  filterCombo.description)

    RF_FILTER_TYPE ifFilterType;
    FloatS ifFilterFreq;
    GetPortFilterValues(filterCombo.portFilter, ifFilterType, ifFilterFreq);
    REDDRAGON_TRACE("ifFilterType",  ifFilterType)
    REDDRAGON_TRACE("ifFilterFreq",  ifFilterFreq)

    RF_FILTER_TYPE msbFilterType;
    FloatS msbFilterFreq;
    GetMSBFilterValues(filterCombo.msbFilter, msbFilterType, msbFilterFreq);
    REDDRAGON_TRACE("msbFilterType",  msbFilterType)
    REDDRAGON_TRACE("msbFilterFreq",  msbFilterFreq)

    FloatS diplexerFreq = GetDiplexerFrequency(filterCombo.diplexer);
    REDDRAGON_TRACE("diplexerFreq",  diplexerFreq)

    DSP_FILTER_TYPE hbFilterType = filterCombo.dspFilterType;
    FloatS hbFilterFreq = filterCombo.dspFilterFrequency;

    REDDRAGON_TRACE("hbFilterType",  hbFilterType)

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
    UnsignedS downConvertCaptureSize = ddcCaptureSize; // default is 32;
    UnsignedS complexDataMultiplier = 2;
    DownConvertCaptureTime = ((double)(downConvertCaptureSize * DownConvertNumUtps) / DownConvertSampleFreq); // Acquisition time of numUtps times
    DownConvertUtpTime = ((double)(downConvertCaptureSize) / DownConvertSampleFreq);  // Acquistion time of one UTP
    DownConvertNumCaptures = DownConvertCapturesPerLoop * DownConvertNumLoops; // number of digitizer loops required.  loop counter for digitizer
    DownConvertDigM = (int)(downConvertCaptureSize * DownConvertIfFreq / digitizerSampleRate); // num cycles per UTP
    DownConvertDigN = downConvertCaptureSize * complexDataMultiplier; // number of physical samples in memory to read back for one UTP
    DownConvertNumMsrPorts =  msrPorts.GetNumPins();
    FloatS digitizerIfFreq = DownConvertIfFreq;
    if(ReddragonTrace)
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
            if(ReddragonTrace) cout << "\tDummy RFDIAG.SetMeasureUser( " << DownConvertMsrPorts << "," << DownConvertMsrPath << ", RF_INCIDENT," << 0.0 << "," << 600e6 << "," << DownConvertIfFreq << ", ifFilterType, ifFilterFreq, diplexerFreq);" << endl;
            RFDIAG.SetMeasureUser(DownConvertMsrPorts, DownConvertMsrPath, RF_INCIDENT, -20.0, 600e6, DownConvertIfFreq, ifFilterType, ifFilterFreq, diplexerFreq);
        }
    }
    else  // scalar
    {
        if(ReddragonTrace) cout << "\tDummy RFDIAG.SetMeasureUser( " << DownConvertMsrPorts << "," << DownConvertMsrPath << ", RF_SCALAR," << 0.0 << "," << 600e6 << "," << DownConvertIfFreq << ", ifFilterType, ifFilterFreq, diplexerFreq);" << endl;
        RFDIAG.SetMeasureUser(DownConvertMsrPorts, DownConvertMsrPath, RF_SCALAR, -20.0, 600e6, DownConvertIfFreq, ifFilterType, ifFilterFreq, diplexerFreq);
    }

    //
    // setup digitizer
    //
    if(isSwept)
    {
        if(ReddragonTrace) cout << "\tRF.SetDigitizer( " << DownConvertMsrPorts << ", " << digitizerSampleRate << ", UTL_VOID, " << downConvertCaptureSize << ",DSP_FILTER_BYPASS, 100e6, RF_HIGH_PRECISION, " << DownConvertNumUtps << ", RF_AVERAGE_UTP, " << DownConvertNumCaptures << ", " << digitizerIfFreq << ", RF_IF_FREQUENCY, 0.0," << syncDDC << ", " << utpSync << " );" << endl;
        if(!using_sim) RFDIAG.SetDigitizer(DownConvertMsrPorts, 204.8e6, 128, downConvertCaptureSize, 999.0e6, RF_HIGH_PRECISION, DownConvertNumCaptures, DownConvertNumUtps, RF_AVERAGE_UTP, false, digitizerIfFreq, RF_IF_FREQUENCY, 0.0, syncDDC, utpSync, DSP_CONVERTER_AUTO); // ok for scalar false,false); // need for vector true, true);
    }
    else
    {
        //    sample_rate, samples,      bin, if_frequency,   DDC, DecRatio,  ConvRate     // Resolution BW
        //    -----------, -------, --------, ------------, -----, --------, ---------     // -------------
        // {    3.52320e6,      32,        0,     1.1010e6,  true,       64, 225484800 }, // 0Hz (uses down conversion)  - Combo 1
        // {    1.53600e6,      32,     8192,   294.9120e6,  true,      256, 393216000 },  // 0Hz (uses down conversion) - Combo 8

        FloatS ConverterRate = 393.216e6; // 225.4848e6; // 393.216e6; 
        UnsignedS DecimationRatio = 256; // 64; // 256; 

        if(ReddragonTrace) cout << "\tRFDIAG.SetDigitizer( " << DownConvertMsrPorts << ", " << digitizerSampleRate << ", " << DecimationRatio << ", " << downConvertCaptureSize << ", " << hbFilterFreq << ", RF_HIGH_PRECISION, " << DownConvertNumCaptures << ", " << DownConvertNumUtps << ", RF_AVERAGE_UTP, LowSampling=false, " << digitizerIfFreq << ", RF_IF_FREQUENCY, 0.0," << syncDDC << ", " << utpSync << " );" << endl;
        if(!using_sim) RFDIAG.SetDigitizer(DownConvertMsrPorts, ConverterRate, DecimationRatio, downConvertCaptureSize, hbFilterFreq, RF_HIGH_PRECISION, DownConvertNumCaptures, DownConvertNumUtps, RF_AVERAGE_UTP, false, digitizerIfFreq, RF_IF_FREQUENCY, 0.0, syncDDC, utpSync, DSP_CONVERTER_HIGH_SPEED); // ok for scalar false,false); // need for vector true, true);
        //RF.SetDigitizer (DownConvertMsrPorts, ConverterRate, DecimationRatio, downConvertCaptureSize, hbFilterType, hbFilterFreq, RF_HIGH_PRECISION, DownConvertNumUtps, RF_AVERAGE_UTP, DownConvertNumCaptures, digitizerIfFreq, RF_IF_FREQUENCY, 0.0, syncDDC, utpSync);
        //if(ReddragonTrace) cout << "\tRFDIAG.SetDigitizer( " << DownConvertMsrPorts << ", " << digitizerSampleRate << ", UTL_VOID, " << downConvertCaptureSize << ", hbFilterFreq, RF_HIGH_PRECISION, " << DownConvertNumCaptures << ", " << DownConvertNumUtps << ", RF_AVERAGE_UTP, LowSampling=false, " << digitizerIfFreq << ", RF_IF_FREQUENCY, 0.0," << syncDDC << ", " << utpSync << " );" << endl;
        //if(!using_sim) RFDIAG.SetDigitizer(DownConvertMsrPorts, digitizerSampleRate, UTL_VOID, downConvertCaptureSize, hbFilterFreq, RF_HIGH_PRECISION, DownConvertNumCaptures, DownConvertNumUtps, RF_AVERAGE_UTP, false, digitizerIfFreq, RF_IF_FREQUENCY, 0.0, syncDDC, utpSync, DSP_CONVERTER_AUTO); // ok for scalar false,false); // need for vector true, true);
    }

    REDDRAGON_TRACE("\tRF.Prepare();", "")
    if(!using_sim) RF.Prepare();
    if(!using_sim) TIME.Wait(20e-3);

    // Add Read Delay specified in Setup task, zero otherwise
    DoDebugReadDelay();

    if(isSwept)
    {
        // RF.StartMeasure is in frequency loop
        if(ReddragonTrace) cout << "\tRF.StartMeasure(" << DownConvertMsrPorts << ");"  << endl;
        if(!using_sim) RF.StartMeasure(DownConvertMsrPorts);
    }
    else
    {
        if(ReddragonTrace) cout << "\tRF.StartMeasure(" << DownConvertMsrPorts << ");"  << endl;
        if(!using_sim) RF.StartMeasure(DownConvertMsrPorts);
    }

    REDDRAGON_TRACE("REDDRAGONBase::DownConvert_SetupForLooping", "EXIT")
    return( true );
} // DownConvertSetupForFreqLoop

#ifdef UNUSED_CODE
//--------------------------------------------------------------------------------------------------------
bool REDDRAGONBase::DownConvert_ScalarTrigger(FloatS& msrLevel, FloatS& levelSettleTime, FloatS& frequency, const RFRcvPathS& rfPath)
{
    REDDRAGON_TRACE("REDDRAGONBase::DownConvert_ScalarTrigger", "ENTER")
    REDDRAGON_TRACE("msrLevel", msrLevel)
    REDDRAGON_TRACE("levelSettleTime", levelSettleTime)
    REDDRAGON_TRACE("frequency", frequency)
    REDDRAGON_TRACE("rfPath", rfPath)

    DownConvertMsrLevel = msrLevel;
    DownConvertFreq = frequency;
    DownConvertLOOffset = DownConvertIfFreq; // IfFreq is always positive...LOOffset has a sign...for scalar measurements LOOffset is always positive.

    // if default arguments are not used
    if(rfPath != RF_RCV_PATH_UNKNOWN) DownConvertMsrPath = rfPath;

    if(ReddragonTrace) cout << "\tRFDIAG.SetMeasureUser( " << DownConvertMsrPorts << "," << DownConvertMsrPath << ", RF_SCALAR," << msrLevel << "," << DownConvertFreq << "," << DownConvertIfFreq << ", RF_FILTER_BAND_PASS, 1.0e6, 7.0e6, RF_IF_PATH_THRU);" << endl;
    RFDIAG.SetMeasureUser(DownConvertMsrPorts, DownConvertMsrPath, RF_SCALAR, msrLevel, DownConvertFreq, DownConvertLOOffset, RF_FILTER_BAND_PASS, 1.0e6, 7.0e6, RF_IF_PATH_GAIN);

    if(Override_DownConvertLevelSettleTime > 0.0)
    {
        if(ReddragonTrace) cout << "\tTIME.Wait( Override_DownConvertLevelSettleTime=" << Override_DownConvertLevelSettleTime << ");" << endl;
        TIME.Wait(Override_DownConvertLevelSettleTime);
    }
    else
    {
        if(levelSettleTime > 0.0)
        {
            if(ReddragonTrace) cout << "\tTIME.Wait( levelSettleTime=" << levelSettleTime << ");" << endl;
            TIME.Wait(levelSettleTime);
        }
        else
        {
            UTL_DELAY_MANAGER::GetDelayManager()->WaitForSystem();
        }
    }


    if(ReddragonTrace) cout << "\tRFDIAG.GenerateTrigger( " << DownConvertTrigOutPins << ");" << endl;

    RFDIAG.GenerateTrigger(DownConvertTrigOutPins);
    ForceTrigger(DownConvertTrigOutPins);   //Force the trigger to happen now by reading a test registerin the DigHsb

    if(ReddragonTrace) cout << "\tTIME.Wait( " << DownConvertCaptureTime + 2 * DownConvertUtpTime << " )"  << endl;
    TIME.Wait(DownConvertCaptureTime + 2 * DownConvertUtpTime);  // trigger resolution is 1utp // TODO: remove extra debug time delay

    REDDRAGON_TRACE("REDDRAGONBase::DownConvert_ScalarTrigger", "EXIT")
    return( true );
} // DownConvert_ScalarTrigger

//--------------------------------------------------------------------------------------------------------
bool REDDRAGONBase::DownConvert_ScalarLevelFreq(FloatS& msrLevel, FloatS& frequency)
{
    REDDRAGON_TRACE("REDDRAGONBase::DownConvert_ScalarLevelFreq", "ENTER")
    REDDRAGON_TRACE("msrLevel", msrLevel)
    REDDRAGON_TRACE("frequency", frequency)

    DownConvertMsrLevel = msrLevel;
    DownConvertFreq = frequency;
    DownConvertLOOffset = DownConvertIfFreq; // IfFreq is always positive...LOOffset has a sign...for scalar measurements LOOffset is always positive.

    if(ReddragonTrace) cout << "\tRFDIAG.SetMeasureUser( " << DownConvertMsrPorts << "," << DownConvertMsrPath << ", RF_SCALAR," << msrLevel << "," << DownConvertFreq << "," << DownConvertIfFreq << ", RF_FILTER_BAND_PASS, 1.0e6, 7.0e6, RF_IF_PATH_THRU);" << endl;
    RFDIAG.SetMeasureUser(DownConvertMsrPorts, DownConvertMsrPath, RF_SCALAR, msrLevel, DownConvertFreq, DownConvertLOOffset, RF_FILTER_BAND_PASS, 1.0e6, 7.0e6, RF_IF_PATH_GAIN);

    REDDRAGON_TRACE("REDDRAGONBase::DownConvert_ScalarLevelFreq", "EXIT")
    return( true );
} // DownConvert_ScalarLevelFreq

//--------------------------------------------------------------------------------------------------------
bool REDDRAGONBase::DownConvert_ScalarTrigger(FloatS& levelSettleTime)
{
    REDDRAGON_TRACE("REDDRAGONBase::DownConvert_ScalarTrigger", "ENTER")
    REDDRAGON_TRACE("levelSettleTime", levelSettleTime)

    if(Override_DownConvertLevelSettleTime > 0.0)
    {
        if(ReddragonTrace) cout << "\tTIME.Wait( Override_DownConvertLevelSettleTime=" << Override_DownConvertLevelSettleTime << ");" << endl;
        TIME.Wait(Override_DownConvertLevelSettleTime);
    }
    else
    {
        if(levelSettleTime > 0.0)
        {
            if(ReddragonTrace) cout << "\tTIME.Wait( levelSettleTime=" << levelSettleTime << ");" << endl;
            TIME.Wait(levelSettleTime);
        }
        else
        {
            UTL_DELAY_MANAGER::GetDelayManager()->WaitForSystem();
        }
    }

    if(ReddragonTrace) cout << "\tRFDIAG.GenerateTrigger( " << DownConvertTrigOutPins << ");" << endl;
    RFDIAG.GenerateTrigger(DownConvertTrigOutPins);
    ForceTrigger(DownConvertTrigOutPins);   //Force the trigger to happen now by reading a test registerin the DigHsb

    if(ReddragonTrace) cout << "\tTIME.Wait( DownConvertCaptureTime=" << DownConvertCaptureTime + 2 * DownConvertUtpTime << " )"  << endl;
    TIME.Wait(DownConvertCaptureTime + 2 * DownConvertUtpTime);  // trigger resolution is 1utp // TODO: remove extra debug time delay

    REDDRAGON_TRACE("REDDRAGONBase::DownConvert_ScalarTrigger", "EXIT")
    return( true );
} // DownConvert_ScalarTrigger


//--------------------------------------------------------------------------------------------------------
bool REDDRAGONBase::DownConvert_ScalarGetReadingsArray(ArrayOfFloatM1D& digitizerReadingsArray)
{
    REDDRAGON_TRACE("REDDRAGONBase::DownConvert_ScalarGetReadingsArray", "ENTER")
    REDDRAGON_TRACE("digitizerReadingsArray", digitizerReadingsArray)

    BoolM1D waitStatus;
    waitStatus = if(!using_sim) RF.Wait(DownConvertMsrPorts);
    BoolM1D downConvertNotTimedOut(DownConvertMsrPorts.GetNumPins(), false);

    if(ReddragonTrace) cout << "\tdigitizerReadingsArray.GetSize()=" << digitizerReadingsArray.GetSize() << endl;
    if(ReddragonTrace) cout << "\tdigitizerReadingsArray.GetSize()*32=" << digitizerReadingsArray.GetSize() * 32 << endl;
    if(ReddragonTrace) cout << "\tDownConvertNumCaptures*DownConvertDigN=" << DownConvertNumCaptures * DownConvertDigN  << endl;

    FloatM2D waveFormReadings; //( DownConvertNumMsrPorts,DownConvertDigN*DownConvertNumCaptures, 0.0);
    FloatM2D waveSimData(DownConvertNumMsrPorts, DownConvertDigN * DownConvertNumCaptures, 0.0);
    if(waitStatus == downConvertNotTimedOut)
    {
        if(ReddragonTrace)
        {
            cout << "\tExecuting: RF.ReadTimeDomain( " <<  DownConvertMsrPorts << ", waveFormReadings, waveSimData);" << endl;
            if(!using_sim) RF.ReadTimeDomain(DownConvertMsrPorts, RF_DATA_RAW, waveFormReadings, UTL_VOID);
        }

        // check that the size of the timedomain waveform is the expected size
        int waveFormSize = waveFormReadings.GetSize();
        if(ReddragonTrace)
        {
            cout << "\twaveFormSize = " <<  waveFormSize << endl;
            cout << "\twaveFormReadings = " << waveFormReadings << endl;
            for( int d = 0; d < DownConvertNumMsrPorts; d++ )
            {
                cout << "\tDigitizer" << d << endl;
                for( int i = 0; i < DownConvertDigN * DownConvertNumCaptures; i++ )
                {
// verbose debug print					if( ReddragonTrace )	cout << "\twaveFormReadings[" << d << "][" << i << "] = " << waveFormReadings[d][i] << endl;
                }
            }
        }
    }
    else
    {
        REDDRAGON_TRACE("\tTimedOut: Digitizer Not Read!", "")
    }

    // convert I&Q to Mag
    IntS startDex = 0, stopDex = 0, stepDex = 2;
    FloatS highSide = +1.0; // highSide refers to the RF freq being above the LO Freq ( +1 if RF>LO and -1 if RF<LO)
    if(DownConvertLOOffset > 0.0) // TODO: check this out because in previous tests this was commented out!!
        highSide = -1.0;
    FloatS1D complexArray1(2 * DownConvertNumCaptures);
    FloatS1D digitizerDataOverFreq(DownConvertDigN * DownConvertNumCaptures, 0.0);
    FloatS realMean = 0.0, imagMean = 0.0;
    FloatS realMeanS = 0.0, imagMeanS = 0.0;
    for( int f = 0; f < DownConvertNumCaptures; f++ )
    {
        FloatM1D digitizerReadings(DownConvertNumMsrPorts);
        FloatS1D realCaptureSlice(DownConvertDigN, 0.0);
        FloatS1D imagCaptureSlice(DownConvertDigN, 0.0);
        for( int d = 0; d < DownConvertNumMsrPorts; d++ )
        {
            startDex = DownConvertDigN * f;
            stopDex =  startDex + DownConvertDigN - 2;
            digitizerDataOverFreq = waveFormReadings[SITE_1][d];
            FloatS1D realCaptureSlice = digitizerDataOverFreq.Slice(startDex, stopDex);
            FloatS1D imagCaptureSlice = digitizerDataOverFreq.Slice(startDex + 1, stopDex + 1);
            realMeanS = VP.Sum(realCaptureSlice, 2, DownConvertDigN / 2) / (DownConvertDigN / 2); // TODO: prove out
            imagMeanS = highSide * VP.Sum(imagCaptureSlice, 2, DownConvertDigN / 2) / (DownConvertDigN / 2); // TODO: prove out
            REDDRAGON_TRACE("\tdigitizerDataOverFreq",  digitizerDataOverFreq)
            REDDRAGON_TRACE("\trealMeanS",  realMeanS)
            REDDRAGON_TRACE("\timagMeanS",  imagMeanS)
            FloatS pwrRatioSq = realMeanS * realMeanS + imagMeanS * imagMeanS  + 1e-21; // scaled to watts/milliwatt in 50 ohm system

            //realMean = Mean(startDex,stopDex,stepDex,digitizerDataOverFreq); // real
            //imagMean = highSide*Mean(startDex+1,stopDex+1,2,digitizerDataOverFreq); // imaginary
            REDDRAGON_TRACE("realMean",  realMean)
            //if( ReddragonTrace ) cout << "imagMean = " << imagMean << endl;
            //FloatS pwrRatioSq = realMean*realMean + imagMean*imagMean  + 1e-21; // scaled to watts/milliwatt in 50 ohm system

            FloatM dBmValM = 10.0 * MATH.Log(10.0 * pwrRatioSq);
            digitizerReadings.SetValue(d, dBmValM);
            if(ReddragonTrace) cout << "\tdigitizerReadings[" << d << "] = " << digitizerReadings[d] << endl;
        }
        digitizerReadingsArray[f] = digitizerReadings;
        if(ReddragonTrace) cout << "\tdigitizerReadingsArray[" << f << "] = " << digitizerReadingsArray[f] << endl;
    }
    REDDRAGON_TRACE("\tdigitizerReadingsArray",  digitizerReadingsArray)

    REDDRAGON_TRACE("REDDRAGONBase::DownConvert_ScalarGetReadingsArray", "EXIT")
    return( true );
} // DownConvert_ScalarGetReadingsArray
#endif //UNUSED_CODE

//--------------------------------------------------------------------------------------------------------
bool REDDRAGONBase::DownConvert_Disconnect()
{

    REDDRAGON_TRACE("REDDRAGONBase::DownConvert_Disconnect( ) ",  DownConvertTrigOutPins)

    BoolS validPins = DownConvertTrigOutPins.ValidGroup();
    if(ReddragonTrace) cout << ", DownConvertTrigOutPins.ValidGroup() = " << DownConvertTrigOutPins.ValidGroup() << endl
           << ", DownConvertTrigOutPins = " << DownConvertTrigOutPins << endl;

    if(validPins) DSP.DisconnectTrigger(RFDIAG.GetDIGPins(DownConvertTrigOutPins), DSP_TRIGGER_START);

    return( true );
} // DownConvert_Disconnect



    
//--------------------------------------------------------------------------------------------------------
void REDDRAGONBase::DiscrCrossOver_PreFreqLoop()
{
    UseCrossOverDiscriminator = false;
    CrossOverDiscriminator = RF_PORT_DISCRIMINATOR_BYPASS; // dummy value
    REDDRAGON_TRACE_COUT <<  "UseCrossOverDiscriminator=" << UseCrossOverDiscriminator << endl;
}


//--------------------------------------------------------------------------------------------------------
RF_PORT_DISCRIMINATOR REDDRAGONBase::DiscrCrossOver_StartFreqLoop(FloatS freqS)
{

    // Non- Crossover
    RF_PORT_DISCRIMINATOR discriminator = RF_PORT_DISCRIMINATOR_NUM; // = GetDiscriminator( freqS);
                    
    // Crossover
    if( UseCrossOverDiscriminator) // true if used on last time
    {
        // Use Non-Crossover discriminator
        discriminator = GetDiscriminator( freqS);
        UseCrossOverDiscriminator = false; //toggle
    }
    else                    
    {
        // Use Crossover discriminator
        if( freqS==2.0e9)
        {
            discriminator=RF_PORT_DISCRIMINATOR_BYPASS;
            CrossOverDiscriminator = discriminator;
            UseCrossOverDiscriminator = true; // toggle
        }
        else if( freqS==4.0e9)
        {
             discriminator=RF_PORT_DISCRIMINATOR_1_6GHZ;
             CrossOverDiscriminator = discriminator;
             UseCrossOverDiscriminator = true; // toggle
        }
        else if( freqS==6.0e9)
        {
             discriminator=RF_PORT_DISCRIMINATOR_3_2GHZ;
             CrossOverDiscriminator = discriminator;
             UseCrossOverDiscriminator = true; // toggle
        }
        else
        {
            discriminator = GetDiscriminator( freqS);
        }
        REDDRAGON_TRACE_COUT <<  "freqS=" << freqS << " UseCrossOverDiscriminator=" << UseCrossOverDiscriminator << endl;
     }
    REDDRAGON_TRACE_COUT <<  "discriminator=" << discriminator << endl; 
    return discriminator;
}


//--------------------------------------------------------------------------------------------------------
void REDDRAGONBase::DiscrCrossOver_AfterPrepare( PinML msrPorts)
{
    if( UseCrossOverDiscriminator)
    {
        REDDRAGON_TRACE_COUT <<  "RFDIAG.SetPortRcvRFDiscriminator( " << msrPorts << ", " << CrossOverDiscriminator << ");" << endl;
        RFDIAG.SetPortRcvRFDiscriminator( msrPorts,  CrossOverDiscriminator);
    }
}


//--------------------------------------------------------------------------------------------------------
void REDDRAGONBase::DiscrCrossOver_EndFreqLoop( int *pFreqLoopIndex)
{
    // Repeat the same frequency when at the cross over frequency
    if( UseCrossOverDiscriminator)
    {
        pFreqLoopIndex[0] = *pFreqLoopIndex - 1; // repeat the cross over frequency
        REDDRAGON_TRACE_COUT << "Repeat Cross Over Frequency  pFreqLoopIndex was " << *pFreqLoopIndex << " decremented to " << pFreqLoopIndex[0] << endl;
    }

}


//--------------------------------------------------------------------------------------------------------
FloatS1D REDDRAGONBase::GetDiscCalFrequencies(RF_PORT_DISCRIMINATOR discriminator,FloatS1D freqs, bool isVaunix)
{

FloatS1D newFreqList(1000000);
   double startFreq = 10e6;
   double stopFreq =  REDDRAGON_FREQUENCY_MAX;
   double bestStartFreq = 10e6;
   double bestStopFreq = REDDRAGON_FREQUENCY_MAX;
/* 
 
   switch(discriminator) 
   {
       case RF_PORT_DISCRIMINATOR_3_2GHZ :
           startFreq = 3.2e9;
           stopFreq =  6e9;   
           break; //optional
       case RF_PORT_DISCRIMINATOR_1_6GHZ :
          startFreq = 1.2e9;
          stopFreq =  4.8e9;   
          break; //optional  
       case RF_PORT_DISCRIMINATOR_BYPASS :
           startFreq = 600e6;
           stopFreq =  8.5e9;  
           break; 
       case RF_PORT_DISCRIMINATOR_5GHZ :
          startFreq = 5e9;
          stopFreq =  8.5e9;  
          break; 
       default : 
          return freqs;
   }
*/
   switch(discriminator) 
   {
       case RF_PORT_DISCRIMINATOR_3_2GHZ :
           startFreq = 3.2e9;
           stopFreq =  6e9;   
           break; //optional
       case RF_PORT_DISCRIMINATOR_1_6GHZ :
          startFreq = 1.2e9;
          stopFreq =  4e9;   
          break; //optional  
       case RF_PORT_DISCRIMINATOR_BYPASS :
           startFreq = 10e6;
           stopFreq =  2e9;  
           break; 
       case RF_PORT_DISCRIMINATOR_5GHZ :
          startFreq = 5.4e9;
          stopFreq =  REDDRAGON_FREQUENCY_MAX;  
          break; 
       default : 
          return freqs;
   }








   for (int freqIndex = 0; freqIndex < freqs.GetSize(); ++freqIndex ) 
   {
      if ((freqs[freqIndex] <= startFreq) &&  (freqs[freqIndex] >= bestStartFreq))
         bestStartFreq = freqs[freqIndex];

      if ((freqs[freqIndex] >= stopFreq) &&  (freqs[freqIndex] <= bestStopFreq))
         bestStopFreq = freqs[freqIndex]; 
      
      //cout <<"Discriminator: "  << discriminator <<"\tBest Start Freq: " <<  bestStartFreq  << "\tBest Stop Freq: "  <<  bestStopFreq  <<endl;                    
   }
   // Check if best frequencies go beyond discriminator edge.
   if (bestStartFreq < startFreq) 
   {
      bestStartFreq = startFreq;
   }
   if (bestStopFreq > stopFreq) 
   {
      bestStopFreq = stopFreq;
   }

   int newListIndex =0;
   for (int freqIndex = 0; freqIndex < freqs.GetSize(); ++freqIndex ) 
   {
      if ((freqs[freqIndex] >= bestStartFreq) &&  (freqs[freqIndex] <= bestStopFreq))
      {  //dont add freqs <= 6Ghz for Vaunix
         if ((isVaunix) && (freqs[freqIndex] <= 6e9)) continue;
         newFreqList[newListIndex] = freqs[freqIndex];
         ++newListIndex;
         //cout <<"Discriminator: "  << discriminator <<"\tAdding Frequency: " <<  freqs[freqIndex]  <<endl;                    
      }
   }
   newFreqList.Resize(newListIndex);
   return newFreqList;
}//GetDiscCalFrequencies
//--------------------------------------------------------------------------------------------------------



//--------------------------------------------------------------------------------------------------------
bool REDDRAGONBase::GetBrickAndModule(PinML msrPort, RF_BRICK& brick, RF_MODULE& module)
{
    REDDRAGON_TRACE("REDDRAGONBase::GetBrickAndModule", "ENTER")

    bool rtnVal = false;
    	
    utl_IPinML ipins = UTL_GetInternalPinML(msrPort);
    utl_IPinMLIter iter_ipins = ipins.Begin(); 
    if( !iter_ipins.End()  )
    {
        RF_PORT portInst = (RF_PORT)((*iter_ipins).GetBoardChannel());
        brick      = REDDRAGON_BRICK_PORT(portInst);   
        module     = REDDRAGON_PORT_MOD(portInst);
        rtnVal=true;
    }
    else
    {
        rtnVal=false;
    }
    if( ReddragonTrace) cout << "msrPort=" << msrPort << ", brick=" << brick << ", module=" << module << ", rtnVal=" << rtnVal << endl;
    
    REDDRAGON_TRACE("REDDRAGONBase::GetBrickAndModule", "EXIT")
    return( rtnVal );
}


//--------------------------------------------------------------------------------------------------------
FloatS REDDRAGONBase::GetDiplexerFrequency(RF_PORT_DIPLEXER diplexer)
{
    FloatS freq;
    switch (diplexer) {
        case RF_PORT_DIPLEXER_7MHZ:
            freq = 7.0e6;
            break;
        case RF_PORT_DIPLEXER_50MHZ:
            freq = 50.0e6;
            break;
        case RF_PORT_DIPLEXER_200MHZ:
            freq = 200.0e6;
            break;
        case RF_PORT_DIPLEXER_BYPASS:
            freq = UTL_VOID;
            break;
        case RF_PORT_DIPLEXER_400MHZ:
            freq = 400.0e6;
            break;
        case RF_PORT_DIPLEXER_800MHZ:
            freq = 800.0e6;
            break;
        case RF_PORT_DIPLEXER_3200MHZ:
            freq = 3200.0e6;
            break;
        default:
            freq = UTL_VOID;
            break;
    }
    return freq;
}

//--------------------------------------------------------------------------------------------------------
RF_PORT_DISCRIMINATOR REDDRAGONBase::GetDiscriminator(FloatS freq)
{
    return REDDRAGON_SUPPORT::GetRcvPortDiscriminator(freq,1);
}

//--------------------------------------------------------------------------------------------------------
void REDDRAGONBase::GetPortFilterValues(RF_PORT_FILTER filter, RF_FILTER_TYPE& filterType, FloatS& filterFreq)
{
    switch (filter) {
        case RF_RD_FILTER_BP_1MHZ:
            filterType = RF_FILTER_BAND_PASS;
            filterFreq = 1.0e6;
            break;
        case RF_RD_FILTER_HP_1000MHZ:
            filterType = RF_FILTER_HIGH_PASS;
            filterFreq = 1.0e9;
            break;
        case RF_RD_FILTER_LP_50MHZ:
            filterType = RF_FILTER_LOW_PASS;
            filterFreq = 50.0e6;
            break;
        case RF_RD_FILTER_LP_1000MHZ:
            filterType = RF_FILTER_LOW_PASS;
            filterFreq = 1.0e9;
            break;
        case RF_RD_FILTER_BYPASS:
            filterType = RF_FILTER_NONE; // for some reason
            filterFreq = 0.0;
            break;
        case RF_RD_FILTER_LP_100MHZ:
            filterType = RF_FILTER_LOW_PASS;
            filterFreq = 100.0e6;
            break;
        case RF_RD_FILTER_LP_200MHZ:
            filterType = RF_FILTER_LOW_PASS;
            filterFreq = 200.0e6;
            break;
        case RF_RD_FILTER_LP_25MHZ:
            filterType = RF_FILTER_LOW_PASS;
            filterFreq = 25.0e6;
            break;
        default:
            cout << "Internal Error: Unknown RF_PORT_FILTER value " << filter << " passed to REDDRAGONBase::GetPortFilterValues()" << endl;
            filterType = RF_FILTER_NONE;
            filterFreq = 0.0;
            break;
    }
}

//--------------------------------------------------------------------------------------------------------
void REDDRAGONBase::GetMSBFilterValues(RF_MSB_FILTER filter, RF_FILTER_TYPE& filterType, FloatS& filterFreq)
{
    switch (filter) {
        case RF_MSB_FILTER_LP_900MHZ:
            filterType = RF_FILTER_LOW_PASS;
            filterFreq = 900.0e6;
            break;
        case RF_MSB_FILTER_LP_1900MHZ:
            filterType = RF_FILTER_LOW_PASS;
            filterFreq = 1900.0e6;
            break;
        case RF_MSB_FILTER_LP_2400MHZ:
            filterType = RF_FILTER_LOW_PASS;
            filterFreq = 2400.0e6;
            break;
        case RF_MSB_FILTER_BYPASS:
            filterType = RF_FILTER_NONE; // for some reason
            filterFreq = 0.0;
            break;
        default:
            cout << "Internal Error: Unknown RF_MSB_FILTER value " << filter << " passed to REDDRAGONBase::GetMSBFilterValues()" << endl;
            filterType = RF_FILTER_NONE;
            filterFreq = 0.0;
            break;
    }
}

//--------------------------------------------------------------------------------------------------------
FloatM1D REDDRAGONBase::GetAutoCalLbS12Mag(const PinML& srcPorts, const PinML& msrPorts, const RFAutoCalConnectModeS connectMode, const FloatM1D& frequencies)
{
    REDDRAGON_TRACE("REDDRAGONBase::GetAutoCalLbS12Mag", "ENTER")

    // get autocal loadboard cal factors 
    REDDRAGON_TRACE(  "msrPorts.GetNumPins();" , "CALL" )
    UnsignedS numPorts = msrPorts.GetNumPins();
    REDDRAGON_TRACE(  "numPorts" ,  numPorts  )

    FloatM2D lb_factors(numPorts,8); // [0]s11real, [1]s11imag, [2]s12real, [3]s12imag, 4] s21real [5]s21imag, [6]s22real [7]s22imag
    lb_factors = 0.0; //dB
    FloatM2D sim_data(numPorts,8); 
    sim_data = 0.0;	//dB

    if( ReddragonTrace )	
        cout << "RF.ReadAutoCalLoadBoardFactors(" << srcPorts << ", " << msrPorts << ", " << connectMode << ", " << frequencies << ", " << lb_factors << ", " << sim_data << "); "  << endl;
    if( !using_sim)
    {
        RF.ReadAutoCalLoadBoardFactors(srcPorts, msrPorts, connectMode, frequencies, lb_factors, sim_data );	
    }
    else
    {
        lb_factors = sim_data; // TODO: driver needes fixing
    }
    REDDRAGON_TRACE(  "lb_factors" ,  lb_factors  )

    // check to make sure that the calfactors are not all zero
    bool zero = true;
    for(int i = 0; i < numPorts; ++i)
    {
        for(int j = 0; j < 8; j++) 
            if( lb_factors[SITE_1][i][j] != 0 && !using_sim)
                zero = false;
        
        if( zero && !using_sim)
            cout << endl << endl << "Error:  Reading AutoCalLoadBoard Calfactors - All values are zero." << endl << endl << endl;
    
        zero = true;
    }    
    // calcuate the loadboard s12 mag in dB from loadboard s12real and s12imaginary factors
    //FloatM2D lb_s12s(numSrcPorts,2); lb_s12s = lb_factors.Slice(2,3);
    FloatM1D lb_s12Mags(numPorts);
    FloatS1D RealImagArgs(2);
    for( int i=0; i<numPorts; i++)  
    {
        RealImagArgs[0] = lb_factors[SITE_1][i][2]; 
        RealImagArgs[1] = lb_factors[SITE_1][i][3]; 
        if( ReddragonTrace )
        {
            cout << "RealImagArgs[0] = " << RealImagArgs[0] << endl;
            cout << "RealImagArgs[1] = " << RealImagArgs[1] << endl;
        }
        if( RealImagArgs[0]!=0.0 || RealImagArgs[1]!=0.0 ) // protect against all zero factors
            lb_s12Mags.SetValue(i, 10.0*MATH.Log( MATH.SumOfSquares( RealImagArgs)  )  );
    }   
REDDRAGON_TRACE(  "lb_s12Mags" ,  lb_s12Mags  )

    REDDRAGON_TRACE("REDDRAGONBase::GetAutoCalLbS12Mag", "EXIT")
    return( lb_s12Mags );
}



//--------------------------------------------------------------------------------------------------------
//TODO REMOVE
void REDDRAGONBase::ReadTimeAndFreqDomainAndPlot(bool enable, const PinML& msrPorts, StringS& conditionsString)
{
    REDDRAGON_TRACE("REDDRAGONBase::ReadTimeAndFreqDomainAndPlot", "ENTER")

    if( enable==true)
    {                  
         REDDRAGON_TRACE("Enable", "True")
                          
        // measure time domain
        UnsignedS numPorts = msrPorts.GetNumPins();
        FloatM2D time_domain; 
        if(!using_sim) RF.ReadTimeDomain (msrPorts, RF_DATA_RAW, time_domain, UTL_VOID);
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
        if(!using_sim) RF.ReadFrequencyDomain (msrPorts, RF_LOG_DBM, RF_DATA_RAW, frequency_domain, UTL_VOID);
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
    else
    {
        REDDRAGON_TRACE("Enable", "False")
    }
    
    REDDRAGON_TRACE("REDDRAGONBase::ReadTimeAndFreqDomainAndPlot", "EXIT")
    return;
} // end ReadTimeAndFreqDomainAndPlot()



#ifdef UNUSED_CODE
//--------------------------------------------------------------------------------------------------------
FloatS REDDRAGONBase::ReadDetector(const PinML& msrPorts, const int detAvgNum, double detSettleDelay)
{
    REDDRAGON_TRACE("REDDRAGONBase::ReadDetector", "ENTER")

    // determine the brick and module
    RF_BRICK brick = RF_BRICK_NONE;
    RF_MODULE module = RF_MODULE_NONE;
    GetBrickAndModule(msrPorts, brick, module);

    // average detector readings
    FloatS detectorVoltage = 0.0;
    FloatS loopDelay = detSettleDelay;
    for( int a = 0; a < detAvgNum; a++ )
    {
        if(a > 0) loopDelay = 0.0e-3;
        FloatS detV = 0;
        if( !using_sim) 
        {
            RFDIAG.ReadPortMonitor(brick, module, RF_PORT_DETECTOR_5, loopDelay);
        }
        else
        {
            detV = 0;
        }
        if(ReddragonTrace) cout << "detV[" << a << "]=" << detV << endl;
        detectorVoltage += detV;
    }
    detectorVoltage /= (double)detAvgNum;
    REDDRAGON_TRACE("detectorVoltage",  detectorVoltage)

    REDDRAGON_TRACE("REDDRAGONBase::ReadDetector", "EXIT")
    return detectorVoltage;
}
#endif //UNUSED_CODE
// Measure the detector power reading to digitizer power reading slopes of two segments on the curve and return the difference
// The ideal value of the slope is 1 and the difference between slopes should be zero.
//--------------------------------------------------------------------------------------------------------
double REDDRAGONBase::CheckDetVsDigDeltaSlope(RF_RCV_PATH& path, PinML& srcPorts, PinML& msrPorts, double srcLevel1, double srcLevel2, double srcLevel3, bool enablePlot)
{
    REDDRAGON_TRACE("REDDRAGONBase::CheckDetVsDigDeltaSlope", "ENTER")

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
    FloatS freqS = IFReferenceRFDiagnosticFrequency; // 10.7e9;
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
    if(ReddragonTrace)	cout << "Lock the source path:  RF.SetSource(" << srcPorts << ", " << srcPathLockLevelsM1D << ", " << lockFreqM1D << ");" << endl;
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
        if(ReddragonTrace) cout << "RF.SetSource(" << srcPorts << ", " << srcLevel << ", " << freqM1D << ");" << endl;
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
        REDDRAGON_TRACE("digRdgM1D",  digRdgM1D)

        // Read IF detector
        FloatS detVoltageS;
        GetBrickAndModule(msrPorts, brick, module);
        if(ReddragonTrace) cout << "RFDIAG.ReadPortMonitor( " << brick << ", " << module << ", RF_PORT_DETECTOR_5); " <<  endl;
        if(!using_sim) 
            detVoltageS = RFDIAG.ReadPortMonitor(brick, module, RF_PORT_DETECTOR_5, 0.100); // const FloatS& DetectorWait = 50e-3);
        else
            detVoltageS = 0.0;
        REDDRAGON_TRACE("detVoltageS",  detVoltageS)
        FloatS detRdgS = (detVoltageS - 0.6) / (-0.025);
        REDDRAGON_TRACE("detRdgS",  detRdgS)

        // Get autocal loadboard thru magnitude factors
        FloatM1D lb_s12MagsM1D = GetAutoCalLbS12Mag(srcPorts, msrPorts, RF_AUTOCAL_THRU_10DB, freqM1D);
        REDDRAGON_TRACE("lb_s12MagsM1D",  lb_s12MagsM1D)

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

    REDDRAGON_TRACE("REDDRAGONBase::CheckDetVsDigDeltaSlope", "EXIT")
    return deltaSlope;
} // CheckDetVsDigDeltaSlope


//--------------------------------------------------------------------------------------------------------
//TODO remove
void REDDRAGONBase::FillCalIFFreqArray(double *ifFreqs, int numIfFreqs, double nomLOOffsetFreq, double incFreq, int filterCombo, double DebugIFFreq, double cutoffFreq, double minFreq)
{
    REDDRAGON_TRACE("REDDRAGONBase::FillCalIFFreqArray( );", "ENTER")

    // reference frequency for all other measurements
    ifFreqs[0] = (double)((int)((nomLOOffsetFreq) / incFreq)) * incFreq;

    double ifFreqStart = 0.90 * minFreq;
    double ifFreqStop = 1.10 * cutoffFreq;
    double ifFreqRange = ifFreqStop - ifFreqStart;
    double ifFreqStep = ifFreqRange/(numIfFreqs-1);
    REDDRAGON_TRACE("ifFreqStart", ifFreqStart)
    REDDRAGON_TRACE("ifFreqStop", ifFreqStop)
    REDDRAGON_TRACE("ifFreqRange", ifFreqRange)
    REDDRAGON_TRACE("ifFreqStep", ifFreqStep)

        // frequencies over the FilterCombo range
    for( int f = 1; f <= numIfFreqs; f++ )
        {
            if(DebugIFFreq == 0.0)
            {
                REDDRAGON_TRACE("f ", f )
                ifFreqs[f] = ifFreqStart + ((f-1)*ifFreqStep);
                REDDRAGON_TRACE("ifFreqs[f] ",ifFreqs[f])
                    ifFreqs[f] = (double)((int)(ifFreqs[f] / incFreq)) * incFreq;
                REDDRAGON_TRACE("ifFreqs[f] ",ifFreqs[f])
            }
            else
            {
                // same frequency for repeatability analysis
                ifFreqs[f] = (double)((int)(DebugIFFreq / incFreq)) * incFreq;
            }
            if(ReddragonTrace) cout << "\tifFreqs[" << f << "] = " << ifFreqs[f] << endl;
        }

    REDDRAGON_TRACE("REDDRAGONBase::FillCalIFFreqArray( );", "EXIT")
} // FillCalIFFreqArray


#ifdef UNUSED_CODE
// Diagnostic Frequency Functionality
//--------------------------------------------------------------------------------------------------------
doubleSet REDDRAGONBase::GetDiagnoticFrequencyList(const char *DiagFreqFilename, const char *rfSetupModeString)
{
    REDDRAGON_TRACE("REDDRAGONBase::GetDiagnoticFrequencyList", "ENTER")
    REDDRAGON_TRACE("DiagFreqFilename", DiagFreqFilename)
    REDDRAGON_TRACE("rfSetupModeString", rfSetupModeString)

    doubleSet diagFreqList;

    string requestMode = rfSetupModeString;

    // create Default name of Diagnostic Frequency File
    string DiagFile = "";
    DiagFile = getenv("CUSTOMER_DIR");
    DiagFile += "/unison/dcv/tasks/reddragon/";

    // Use DiagFreqFilename if not NULL
    if(DiagFreqFilename != NULL) DiagFile += DiagFreqFilename;
    else DiagFile += "REDDRAGONCalibration_RFCALCFG.csv";
    REDDRAGON_TRACE("DiagFile",  DiagFile)

    // Read the Diagnostic Frequencies into the UTLFocusFrequencySupport class
       int numFF = 0;
    numFF = UTLFocusFrequencySupport::ReadFocusFreqFiles(SORTED_BY_MODE, "DEFAULT_RFCALCFG.csv", true, DiagFile.c_str());
    REDDRAGON_TRACE("numFF",  numFF)

    // Get the Diagnostic Frequencies from the UTLFocusFrequencySupport class
    int insertCount = 0;
    for( int arryIdx = 0; arryIdx < numFF; arryIdx++ )
    {
        UTLFocusFrequencySupport::UTLFocusFrequencyStruct *dataStruct = UTLFocusFrequencySupport::GetFocusFreqData(arryIdx);
        double dataFreq = dataStruct->frequency;
        string dataMode = dataStruct->mode;

        // decide which frequencies to insert into the returned List
        if(requestMode == dataMode)
        {
            bool doInsert = false;
            doInsert = ((dataFreq >= 10.700e9) && (dataFreq <= 14.750e9));  // we only support frequencies betweeen 10.700GHz and 14.750GHz

            if(doInsert == true)
            {
                diagFreqList.insert(dataFreq);
                insertCount++;
                REDDRAGON_TRACE("dataFreq",  dataFreq)
            }
        }
    }
    REDDRAGON_TRACE("insertCount",  insertCount)

    REDDRAGON_TRACE("REDDRAGONBase::GetDiagnoticFrequencyList", "EXIT")
    return diagFreqList;
}

//--------------------------------------------------------------------------------------------------------
bool REDDRAGONBase::IsDiagnosticFrequency(double freq, doubleSet& diagFreqList)
{
    REDDRAGON_TRACE("REDDRAGONBase::IsDiagnosticFrequency", "ENTER")

       bool rtnBool = false;

    doubleSet::iterator iterlist;
    iterlist = find(diagFreqList.begin(), diagFreqList.end(), freq);
    if(iterlist != diagFreqList.end()) rtnBool = true;
    else rtnBool = false;
    REDDRAGON_TRACE("rtnBool", rtnBool)

    REDDRAGON_TRACE("REDDRAGONBase::IsDiagnosticFrequency", "EXIT")
    return rtnBool;
}
#endif //UNUSED_CODE
//--------------------------------------------------------------------------------------------------------
float REDDRAGONBase::REDDRAGONSourceVerifyGetTolerance(bool IsModeCW, float frequency, float level, RF_ADJACENT_PORT_MODULE adjacentPortModuleState)
{
    //REDDRAGON_TRACE("REDDRAGONBase::REDDRAGONSourceVerifyGetTolerance", "ENTER")

    RF_SCALAR_SOURCE_VERIFY_MODE SrcMode = IsModeCW ? RF_SCALAR_SOURCE_VERIFY_MODE_CW : RF_SCALAR_SOURCE_VERIFY_MODE_2TONE;
    RF_SCALAR_SOURCE_VERIFY_FREQUENCY_RANGE FrequencyRange;
    RF_SCALAR_SOURCE_VERIFY_LEVEL_RANGE LevelRange;
    float Tolerance = 0.1;

    if(frequency >= 6.0e9)
    {
        FrequencyRange = RF_SCALAR_SOURCE_VERIFY_FREQUENCY_6G_8G;
    }
    else if(frequency >= 5.5e9)
    {
        FrequencyRange = RF_SCALAR_SOURCE_VERIFY_FREQUENCY_5500M_6G;
    }
    else if(frequency >= 4.2e9)
    {
        FrequencyRange = RF_SCALAR_SOURCE_VERIFY_FREQUENCY_4200M_5500M;
    }
    else if(frequency >= 3.0e9)
    {
        FrequencyRange = RF_SCALAR_SOURCE_VERIFY_FREQUENCY_3G_4200M;
    }
    else if(frequency >= 1.0e9)
    {
        FrequencyRange = RF_SCALAR_SOURCE_VERIFY_FREQUENCY_1G_3G;
    }
    else if(frequency >= 600.0e6)
    {
        FrequencyRange = RF_SCALAR_SOURCE_VERIFY_FREQUENCY_600M_1G;
    }
    else if(frequency >= 300.0e6)
    {
        FrequencyRange = RF_SCALAR_SOURCE_VERIFY_FREQUENCY_300M_600M;
    }
    else if(frequency >= 100.0e6)
    {
        FrequencyRange = RF_SCALAR_SOURCE_VERIFY_FREQUENCY_100M_300M;
    }
    else
    {
        FrequencyRange = RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_100M;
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

    //REDDRAGON_TRACE("REDDRAGONBase::REDDRAGONSourceVerifyGetTolerance", "EXIT")
    return Tolerance;
} // REDDRAGONSourceVerifyGetTolerance

//--------------------------------------------------------------------------------------------------------
float REDDRAGONBase::REDDRAGONMeasureVerifyGetTolerance(float frequency, float level)
{
    //REDDRAGON_TRACE("REDDRAGONBase::REDDRAGONMeasureVerifyGetTolerance", "ENTER")

    RF_SCALAR_MEASURE_VERIFY_FREQUENCY_RANGE FrequencyRange;
    RF_SCALAR_MEASURE_VERIFY_LEVEL_RANGE LevelRange;
    float Tolerance;

    if(frequency >= 8.5e9)
    {
        FrequencyRange = RF_SCALAR_MEASURE_VERIFY_FREQUENCY_8500M_10G;
    }
    else if(frequency >= 6.0e9)
    {
        FrequencyRange = RF_SCALAR_MEASURE_VERIFY_FREQUENCY_6G_8500M;
    }
    else if(frequency >= 3.0e9)
    {
        FrequencyRange = RF_SCALAR_MEASURE_VERIFY_FREQUENCY_3G_6G;
    }
    else if(frequency >= 1.0e9)
    {
        FrequencyRange = RF_SCALAR_MEASURE_VERIFY_FREQUENCY_1G_3G;
    }
    else if(frequency >= 600.0e6)
    {
        FrequencyRange = RF_SCALAR_MEASURE_VERIFY_FREQUENCY_600M_1G;
    }
    else if(frequency >= 300.0e6)
    {
        FrequencyRange = RF_SCALAR_MEASURE_VERIFY_FREQUENCY_300M_600M;
    }
    else if(frequency > 100.0e6) //Force 100MHz to use the 10MHz-100MHz limits
    {
        FrequencyRange = RF_SCALAR_MEASURE_VERIFY_FREQUENCY_100M_300M;
    }
    else
    {
        FrequencyRange = RF_SCALAR_MEASURE_VERIFY_FREQUENCY_10M_100M;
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

    //REDDRAGON_TRACE("REDDRAGONBase::REDDRAGONMeasureVerifyGetTolerance", "EXIT")
    return Tolerance;
} // REDDRAGONMeasureVerifyGetTolerance

float REDDRAGONBase::REDDRAGONSourceDlinGetTolerance(float frequency, float level) {//Dlin to DLin for everything

    RF_SCALAR_SOURCE_Dlin_FREQUENCY_RANGE FrequencyRange;
    RF_SCALAR_SOURCE_Dlin_LEVEL_RANGE LevelRange;
    float Tolerance;

    if (frequency >= 8.5e9) {
        FrequencyRange = RF_SCALAR_SOURCE_Dlin_FREQUENCY_8500M_10000M;
    }
    else if(frequency >= 6.0e9)
    {
        FrequencyRange = RF_SCALAR_SOURCE_Dlin_FREQUENCY_6000M_8500M;
    }
    else if(frequency >= 5.5e9)
    {
        FrequencyRange = RF_SCALAR_SOURCE_Dlin_FREQUENCY_5500M_6000M;
    }
    else if(frequency >= 4.2e9)
    {
        FrequencyRange = RF_SCALAR_SOURCE_Dlin_FREQUENCY_4200M_5500M;
    }
    else if(frequency >= 3.0e9)
    {
        FrequencyRange = RF_SCALAR_SOURCE_Dlin_FREQUENCY_3000M_4200M;
    }
    else if(frequency >= 1.0e9)
    {
        FrequencyRange = RF_SCALAR_SOURCE_Dlin_FREQUENCY_1000M_3000M;
    }
    else if(frequency >= 600.0e6)
    {
        FrequencyRange = RF_SCALAR_SOURCE_Dlin_FREQUENCY_600M_1000M;
    }
    else if(frequency >= 300.0e6)
    {
        FrequencyRange = RF_SCALAR_SOURCE_Dlin_FREQUENCY_300M_600M;
    }
    else
    {
        FrequencyRange = RF_SCALAR_SOURCE_Dlin_FREQUENCY_10M_300M;
    }

    if(level > +7.0)
    {
        LevelRange = RF_SCALAR_SOURCE_Dlin_LEVEL_10_7;
    }
    else if(level > +4.0)
    {
        LevelRange = RF_SCALAR_SOURCE_Dlin_LEVEL_7_4;
    }
    else if(level > +0.0)
    {
        LevelRange = RF_SCALAR_SOURCE_Dlin_LEVEL_4_0;
    }
    else
    {
        LevelRange = RF_SCALAR_SOURCE_Dlin_LEVEL_0_M11;
    }
    Tolerance = ScalarSourceDlinStep[FrequencyRange][LevelRange];

    //REDDRAGON_TRACE("REDDRAGONBase::REDDRAGONMeasureVerifyGetTolerance", "EXIT")
    return Tolerance;
} // REDDRAGONSourceDlinGetTolerance

//--------------------------------------------------------------------------------------------------------
float REDDRAGONBase::GetTolerance(const StringS& limitName)
{
    //REDDRAGON_TRACE("REDDRAGONBase::GetTolerance", "ENTER")
    float tolerance = 0;
    FloatS dlogTargetS = 0;
    FloatS dlogLoLimS = -100;
    FloatS dlogHiLimS = 100;
    
    GetTaskLimits(limitName, dlogTargetS, dlogLoLimS, dlogHiLimS, dlogTargetS, dlogLoLimS, dlogHiLimS);
    tolerance = dlogHiLimS;

    //REDDRAGON_TRACE("REDDRAGONBase::GetTolerance", "EXIT")
    return( tolerance );
}

//--------------------------------------------------------------------------------------------------------
REDDRAGONBase::Limit_struct REDDRAGONBase::GetLimits(const StringS& limitName)
{
    //REDDRAGON_TRACE("REDDRAGONBase::GetTolerance", "ENTER")

    Limit_struct tol = {0.0, 0.0, 0.0};
    GetTaskLimits(limitName, tol.dlogTargetS, tol.dlogLoLimS, tol.dlogHiLimS, tol.dlogTargetS, tol.dlogLoLimS, tol.dlogHiLimS);

    //REDDRAGON_TRACE("REDDRAGONBase::GetTolerance", "EXIT")
    return( tol );
}




// if(RFDumpTrace) RFDIAG.SetDebug( RF_DEBUG_INFO );
// if(RFDumpTrace)
//    for( unsigned brickNum = 1; brickNum <= 2; ++brickNum ) 
//        if (RFDIAG.GetBrickSlot((RF_BRICK)brickNum) != -1)
//            RFDIAG.Dump(brickNum);
// if(RFDumpTrace) RFDIAG.SetDebug( RF_DEBUG_OFF);


//This function is called after RFDiag.GenerateTrigger() to
//force the trigger to happen before the capture wait is started
//this will prevent "digitizer not idle" errors due to bus latency stacking the  triggers
//--------------------------------------------------------------------------------------------------------
   void REDDRAGONBase::ForceTrigger(PinML msrPins)
{
    REDDRAGON_TRACE("REDDRAGONBase::ForceTrigger", "ENTER")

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

   REDDRAGON_TRACE("REDDRAGONBase::ForceTrigger", "EXIT")
}


//--------------------------------------------------------------------------------------------------------
void REDDRAGONBase::PlotFloatS2DArray(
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
    REDDRAGON_TRACE("REDDRAGONBase::PlotFloatS2DArray", "ENTER")
    REDDRAGON_TRACE("inArray", inArray)
    REDDRAGON_TRACE("width", width)
    REDDRAGON_TRACE("length", length)
    REDDRAGON_TRACE("emptyVal", emptyVal)
    REDDRAGON_TRACE("plotFileName", plotFileName)
    REDDRAGON_TRACE("plotTitle", plotTitle)
    REDDRAGON_TRACE("plotXLabel", plotXLabel)
    REDDRAGON_TRACE("plotYLabel", plotYLabel)
    REDDRAGON_TRACE("plotDescription", plotDescription)
    REDDRAGON_TRACE("plotSeriesPrefix", plotSeriesPrefix)
    REDDRAGON_TRACE("plotShowGrid", plotShowGrid)
    REDDRAGON_TRACE("plotLinesPointsStyle", plotLinesPointsStyle)
    REDDRAGON_TRACE("plotSeriesSuffixArray", plotSeriesSuffixArray)
    REDDRAGON_TRACE("enablePlot", enablePlot)

    // Create a new array without the empty rows and plot it

    // count the rows that are not empty
    int rowCount = 0;
    for( int i_row = 0; i_row < length; i_row++ )
    {
        if(inArray[0][i_row] != emptyVal)
        {
            rowCount++;
            // REDDRAGON_TRACE("count i_row", i_row)
        }
        // Check for reset until generic datalogger or system throws an exception
        if(tr_sp->reset_flag != EVs_RUN_MODE)	throw std::exception();
    }
    REDDRAGON_TRACE("rowCount", rowCount)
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
        REDDRAGON_TRACE(" Skipping Plot since Array has less than 2 rows of data.", "ISSUE")
    }

    REDDRAGON_TRACE("REDDRAGONBase::PlotFloatS2DArray", "EXIT")
 } // PlotFloatS2DArray()


//--------------------------------------------------------------------------------------------------------
void REDDRAGONBase::StatisticsOfFloatS2DArray(
   const UTL::FloatS2D& inArray,          // S2D inArray[width][length]
   const UTL::IntS width,                 // dim1, Columns, 1 xaxis + N yaxis + 2 limits
   const UTL::IntS length,                // dim2, Rows, length of the Array
   const UTL::FloatS emptyVal             // initial value to be used to identify empty rows
   )
{
    REDDRAGON_TRACE("REDDRAGONBase::StatisticsOfFloatS2DArray", "ENTER")
    REDDRAGON_TRACE("inArray", inArray)
    REDDRAGON_TRACE("width", width)
    REDDRAGON_TRACE("length", length)
    REDDRAGON_TRACE("emptyVal", emptyVal)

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

    REDDRAGON_TRACE("REDDRAGONBase::StatisticsOfFloatS2DArray", "EXIT")
} // StatisticsOfFloatS2DArray






//TODO should be replaced everywhere by BinNumberReal MC20190925. Order of parameters is different
//--------------------------------------------------------------------------------------------------------
int REDDRAGONBase::CalculateBin(int    N,       // (in)    number of samples
                            double Fs,      // (in)    sampling frequency
                            double Ftone)   // (in)    desired tone frequency
{
    REDDRAGON_TRACE("REDDRAGONBase::CalculateBin", "ENTER")
    REDDRAGON_TRACE( "N", N)
    REDDRAGON_TRACE( "Fs", Fs)
    REDDRAGON_TRACE( "Ftone", Ftone)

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
    REDDRAGON_TRACE( "M", M)

    REDDRAGON_TRACE("REDDRAGONBase::CalculateBin", "EXIT")
    return M;
} // REDDRAGONBase::CalculateBin

//--------------------------------------------------------------------------------------------------------
PinM REDDRAGONBase::GetFirstPinForBrick(int brickNum)
{
    PinML reddragonPins("ALL_RED_DRAGON");
    PinM rfPin;


    if(RFDIAG.GetNumBricks() == 2)
    {
        // for 2 bricks brickNum 1 is odd - first pin at index 0, even first pin at index 1
        rfPin = reddragonPins[brickNum -1]; 
    }
    else 
    {
        // if single brick, the pin group will start with the valid pin for it (odd or even)
        rfPin = reddragonPins[0];
    }

    return rfPin;
}

//--------------------------------------------------------------------------------------------------------
// Assumption:Gain from Port to DigHsB with +10dBm
//          ReddragonHVM-EAEquiv
//            Design Scalar    = +49dB, empirical CF = ~49dB at 10.7GHz, Max Input = +7dBm(at ADC) - 49dB = -42dBm 
//            Design Scalar    = +55dB, empirical CF = ~55dB at 10.7GHz, Max Input = +7dBm(at ADC) - 55dB = -48dBm 
//            Design Incident  = +45dB, empirical CF = ~45dB at 10.7GHz, Max Input = +7dBm(at ADC) - 45dB = -38dBm, empirically -42 to avoid overranging
//            Design Reflected = +40dB, empirical CF = ~40dB at 10.7GHz, Max Input = +7dBm(at ADC) - 40dB = -33dBm 
//            Design Reflected = +22dB, empirical CF = ~22dB at 10.7GHz, Max Input = +7dBm(at ADC) - 22dB = -15dBm 

// Note: +7dBm is assumed to be the max level for calibration...DCV operates at 3dB below this
// Note: nominal path gains are from the ReddragonHVM functional spec

double REDDRAGONBase::GetMeasureMaxLevel(const RF_RCV_PATH path, const double frequency, const bool useDetector)
{
    REDDRAGON_TRACE("REDDRAGONBase::GetMeasureMaxLevel", "ENTER")

    // define level
    double f1 = 10.7e9;
    double f2 = 14.75e9;
    double nom_path_gain_f1 = 50.0;
    double nom_path_gain_f2 = 50.0;
    double max_dig_level = 7.0;

    if (path==RF_RCV_PATH_12) // Scalar Hi Level 
    {
        nom_path_gain_f1 = 35.0; 
        nom_path_gain_f2 = 32.0; 
    }
    else if( path==RF_RCV_PATH_1 ) // Scalar Mid Level 
    { 
        nom_path_gain_f1 = 52.0; 
        nom_path_gain_f2 = 52.0; 
    }
    else if(path==RF_RCV_PATH_13) // Scalar Lo Level 
    {
        nom_path_gain_f1 = 72.0; // changed from functional spec value 67.0; 
        nom_path_gain_f2 = 72.0; // changed from functional spec value 65.0; 
    }
    else if(path==RF_RCV_PATH_14) // Incident Hi Level
    {
        nom_path_gain_f1 = 11.0; 
        nom_path_gain_f2 = 10.0; 
    }    
    else if(path==RF_RCV_PATH_3) // Incident Lo Level 
    {
        nom_path_gain_f1 = 45.0; 
        nom_path_gain_f2 = 44.0; 
    }
    else if(path==RF_RCV_PATH_2) // Reflected Hi Level 
    {
        nom_path_gain_f1 = +6;
        nom_path_gain_f2 = +6;
    }

    // linear interpulate gain between f1 and f2 
    double nom_path_gain_f = nom_path_gain_f1 + (frequency-f1)/(f2-f1)*(nom_path_gain_f2-nom_path_gain_f1);
    double max_meas_level_f = max_dig_level - nom_path_gain_f;

    REDDRAGON_TRACE("REDDRAGONBase::GetMeasureMaxLevel", "EXIT")
  return max_meas_level_f;
}


//--------------------------------------------------------------------------------------------------------
void REDDRAGONBase::DoDebugReadDelay()
{
    if(DebugReadDelay!=0.0)
    {
        TIME.Wait(DebugReadDelay);
    }
}
#ifdef UNUSED_CODE
void REDDRAGONBase::SetupAndStartSWGForVector(PinML rfPins, const StringS& Wave)
{
    UnsignedS samples = 5120;
    FloatS1D  Iarray (samples); // c(t)
    FloatS1D  Qarray (samples);  // q(t)
    FloatS filter = 50e6; // 100 MHz low pass filter
    FloatS FDDS = 225.4848e6; //112.7424e6; // only complex wave SR is multiplied by 2 in AwgHsbIDiver.cpp
    RFModulationModeS mode = RF_MODULATION_I_Q;

    for(int t = 1; t <= samples;  ++t)
    {
        FloatS angle = 2*MLIB_PI*(833)*(double)(t-1)/(double)5120;
        Iarray[t-1] = MATH.Cos(angle);
        Qarray[t-1] = MATH.Sin(angle);
    }

    if(!using_sim) 
    {
        RF.StopAWG(rfPins,mode);
        //RF.DefineWaveform(Wave, rfPins, filter, FDDS, 0.0, mode);
        //RF.LoadWaveform(Wave, RF_TONE_1);
        RF.DefineWaveform(Wave, rfPins, FDDS, filter, mode);
        RF.LoadWaveform  (Wave, Iarray, Qarray, RF_TONE_1);
        RF.DisconnectAWG(rfPins);
        RF.ConnectAWG(rfPins, mode); //RF_MODULATION_I_Q);
        PinML awgPins = RFDIAG.GetAWGPins(rfPins, mode, RF_TONE_1);
        RF.EnableModulation(rfPins);
        RF.SelectWaveform(Wave, rfPins, mode);
        RF.Prepare();
        TIME.Wait(10e-3);
        RF.StartAWG(rfPins, mode);
        //RF.SetAWGGain(rfPins, 0.5, DSP_DIGITAL_GAIN, RF_MODULATION_I, RF_TONE_1); // set dsp gain for first freq step center frequency
        //if( ReddragonTrace ) cout <<" AwgGetDigitalGain I  : " << RF.GetAWGGain (rfPins, DSP_DIGITAL_GAIN, RF_MODULATION_I, RF_TONE_1) << endl;
        //if( ReddragonTrace ) cout <<" AwgGetAnalogGain I  : " << RF.GetAWGGain (rfPins, DSP_ANALOG_GAIN, RF_MODULATION_I, RF_TONE_1) << endl;
    }
}
#endif //UNUSED_CODE

void REDDRAGONBase::DlogGeneratorInfo()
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

    for( int BrickNum = 1; BrickNum <= 2; BrickNum++ )
    {
        if (RFDIAG.GetBrickSlot((RF_BRICK)BrickNum) == -1)
            continue;
            
        rfPin = GetFirstPinForBrick(BrickNum);

        StringS rfPinS = rfPin.GetName();

        for( UnsignedS generatorOption = 1; generatorOption <= RFDIAG.GetNumGeneratorOptions(); ++generatorOption )
        {
            REDDRAGON_TRACE("generatorOption",  generatorOption)

            // Define Setups
            if(rfPin.Valid())
            {
                REDDRAGON_TRACE("rfPin.Valid()", "VALID")
                RFDIAG.DefineSetup("Setup", rfPin, RF_SOURCE_CW, RF_GEN_PER_PORT, generatorOption);
                RFDIAG.ResolveSetup("Setup");
            }
            else
            {
                REDDRAGON_TRACE("rfPin.Valid()", "NOT VALID")
                cout << "Setup is not valid" << endl;
            }

            if(RFDIAG.GetSetupResolved())
            {
                REDDRAGON_TRACE("RFDIAG.GetSetupResolved()", "RESOLVED")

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
                REDDRAGON_TRACE("RFDIAG.SendGeneratorCommand(generatorID[SITE_1][0], RF_GENERATOR_ID);", "CALL")
                RFDIAG.SendGeneratorCommand(generatorID[SITE_1][0], RF_GENERATOR_ID);
                REDDRAGON_TRACE("readString = RFDIAG.ReadGeneratorResponse(generatorID[SITE_1][0]);", "CALL")
                StringS readString = RFDIAG.ReadGeneratorResponse(generatorID[SITE_1][0]);
                REDDRAGON_TRACE("readString", readString)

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

                REDDRAGON_TRACE("RFDIAG.SendGeneratorCommand(generatorID[SITE_1][0], RF_GENERATOR_OPTIONS_ID);", "CALL")
                if(!using_sim) RFDIAG.SendGeneratorCommand(generatorID[SITE_1][0], RF_GENERATOR_OPTIONS_ID);
                StringS optString ;
                if(!using_sim) optString = RFDIAG.ReadGeneratorResponse(generatorID[SITE_1][0]);
                REDDRAGON_TRACE("optString", optString)

                cout << "Generator ID " << generatorID[SITE_1][0] << endl;
                cout << "\tManuFacture               " << ManuFactureString << endl;
                cout << "\tGenerator Type            " << GeneratorTypeString << endl;
                //cout<< "\tGeneratorIDString       " <<GeneratorIDString <<endl;
                cout << "\tGenerator FirmWare        " << GeneratorFirmWare << endl;
                cout << "\tGenerator Serial Number   " << GeneratorSerialNumber << endl;
                cout << "\tGenerator Options         " << optString << endl;

                // Get Generator relay switch counts and errors
//                FloatS1D relayS1D(2);
//                StringS relayCountStr;
//                for (int relayNum = 1; relayNum <= 5; ++relayNum)
//                {
//                  relayS1D[0] = relayNum;
//                  RFDIAG.SendGeneratorCommand(generatorID[SITE_1][0], RF_GENERATOR_EVENT_COUNTER, relayS1D);
//                  relayCountStr = RFDIAG.ReadGeneratorResponse(generatorID[SITE_1][0]);
//                  if (relayNum > 0)
//                  {
//                    std::cout << "\tRelay" << relayNum-0 << " switch count : " << relayCountStr << std::endl;
//                  }
//                }

                if(!using_sim) RFDIAG.SendGeneratorCommand(generatorID[SITE_1][0], RF_GENERATOR_SYSTEM_ERROR_ALL);
                StringS errorStr;
                if(!using_sim) errorStr = RFDIAG.ReadGeneratorResponse(generatorID[SITE_1][0]);
                std::cout << "\tGenerator Errors          " << errorStr << std::endl;

            } //if resolved
            else
            {
                REDDRAGON_TRACE("RFDIAG.GetSetupResolved()", "NOT RESOLVED")
            }
        } //for generator option
    } //for Brick
} // void REDDRAGONBase::DlogGeneratorInfo()



// Function to convert RF32 port number into the Generic Adapter Board pin that is auto-generated
PinM REDDRAGONBase::GetGabPin(IntS port)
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


void REDDRAGONBase::DumpModCalParameters()
   {
       REDDRAGON_TRACE("REDDRAGONBase::DumpModCalParameters", "ENTER")




   cout << "srcPort: " << calParameters.srcPin << endl;
   cout << "msrPort: " << calParameters.msrPin << endl;

   cout << "sourcePat: " << calParameters.sourcePath << endl;
   cout << "msrPath: " << calParameters.msrPath << endl;

   cout << "generatorOption: " << calParameters.generatorOption << endl;

   cout << "sourceLevel: " << calParameters.sourceLevel << endl;
   cout << "msrLevel: " << calParameters.msrLevel << endl;

   cout << "awgTone: " << calParameters.awgTone << endl;
   cout << "awgSampleRate: " << calParameters.awgSampleRate << endl;
   cout << "awgNumSamples: " << calParameters.awgNumSamples << endl;
   cout << "awgFilter " << calParameters.awgFilter << endl;

   cout << "loOffset: " << calParameters.loOffset << endl;
   cout << "diplexer: " << calParameters.diplexerS << endl;

   cout << "portFilterTypeS: " << calParameters.portFilterTypeS << endl;
   cout << "portFilterType: " << calParameters.portFilterType << endl;
   cout << "portFilterFreq: " << calParameters.portFilterFreq << endl;

   cout << "digSampleRate: " << calParameters.digSampleRate << endl;
   cout << "digNumSamples: " << calParameters.digNumSamples << endl;
   cout << "digNumAverages: " << calParameters.digNumAverages << endl;
   cout << "digDecimationRatio: " << calParameters.digDecimationRatio << endl;

   cout << "hbFilterType " << calParameters.hbFilterType << endl;
   cout << "hbFilterFreq: " << calParameters.hbFilterFreq << endl;

      REDDRAGON_TRACE("REDDRAGONBase::DumpModCalParameters", "EXIT")

} //DumpModCalParameters




//-------------------------------------------------------------------------------------------------
void REDDRAGONBase::GetSrcMsrParameters(FloatS freqS)
{
    FloatS nomPSatS = 0;
    FloatS nomLevelOutS = 0;
    int freqIndex = 0;
    
    REDDRAGON_TRACE("REDDRAGONBase::GetSrcMsrParameters", "ENTER")
    REDDRAGON_TRACE_COUT << "REDDRAGONBase::GetSrcMsrParameters( " << freqS << ");" << endl;

            if (freqS < 5e9)
            {
               calParameters.sourcePath = RF_SRC_PATH_2;
               calParameters.msrPath = RF_RCV_PATH_4;
               calParameters.msrLevel = 0;
   } else if   (freqS < 7e9)
            {
               calParameters.sourcePath = RF_SRC_PATH_2;
               calParameters.msrPath = RF_RCV_PATH_4;
               calParameters.msrLevel = 0;
   } else
            {
               calParameters.sourcePath = RF_SRC_PATH_1; 
               calParameters.msrPath = RF_RCV_PATH_4;
               calParameters.msrLevel = 0;
            }


 int pathIndex = (int)calParameters.sourcePath;
        double nomPSats[5][12] =
    {
// Lowest frequency extended to 10MHz to support Ops 
        { 0.009999e9, 1.0e9,  2.0e9,  3.0e9,  4.0e9,  5.0e9,  6.0e9,  7.0e9,  8.0e9,  9.0e9,  10.0e9, 10.6e9  }, // freq
        { -40,   -40,     -35,    -33,    -30,    -25,   -20,     -15,   -22,    -15,     -10,  -15    }, // path1
        { -50,   -40,     -35,    -30,    -25,    -20,   -15,       3,    10,     15,      15,   10    }, // path2
        { -15,   -12,      -9,     -6,     -3,      0,     3,       6,     9,     12,      15,   10    }, // path3
        {  0,      3,       6,      9,     12,     15,    18,      21,    24,     27,      30,   25    }, // path4
    };

   // find freqIndex that is greater than the freq of interest
   bool found = false;
   for (freqIndex = 1; freqIndex < 12; freqIndex++)
   {
      if (freqS > nomPSats[0][freqIndex - 1] && freqS <= nomPSats[0][freqIndex])
      {
         found = true;
         break;
      }
   }

   // Warn if freq is out of range
   if (!found)
   {
       cout << "WARNING: GetSrcMsrParameters frequency is out of range" << endl;
    }

    // calculate the gain between freqIndex and FreqIndex-1 for path
    double loFreq = nomPSats[0][freqIndex - 1];
    double hiFreq = nomPSats[0][freqIndex];
    double loPSat = nomPSats[pathIndex][freqIndex - 1];
    double hiPSat = nomPSats[pathIndex][freqIndex];
    nomPSatS = ((freqS - loFreq) / (hiFreq - loFreq) * (hiPSat - loPSat)) + loPSat;

    nomLevelOutS =  nomPSatS; // 10dB lower than PSat
    calParameters.sourceLevel =  nomLevelOutS;
} // GetSrcMsrParameters




void REDDRAGONBase::plotResults(plotStruct plotInfo, FloatS2D plotArray, StringS1D plotLables)
{
         GNUPlotSV   plotSV(plotInfo.name);
         plotSV.SetBinaryDataFileMode(false);
         plotSV.SetPersist(true);
         plotSV.SetLinesPointsStyle(0);
         plotSV.SetXLabel(plotInfo.xLabel);
         plotSV.SetYLabel(plotInfo.yLabel);
         plotSV.SetTitle(plotInfo.name);
         plotSV.WriteToPipe(plotInfo.plotLimitString);
         plotSV.PlotXY(plotArray, plotLables);
         WriteSVArray(plotArray, plotLables, "/tmp/" + plotInfo.name + ".txt", ",");
         plotSV.Close();
}


IntS REDDRAGONBase::BinNumberReal(const FloatS& signal_freq, const FloatS& sample_rate, const UnsignedS& num_samples)
{
    double Nyquist = sample_rate/2.0;
    double Fourier = sample_rate/FloatS((double)num_samples);
    double aliasfreq;
    int NyquistBand =  ((int)(fabs(signal_freq)/Nyquist));
    if((NyquistBand % 2) == 0)
        aliasfreq = fabs(signal_freq.GetScalarValue())-(((double)NyquistBand)*Nyquist);
    else
        aliasfreq = ( ((double)NyquistBand +1)*Nyquist)-fabs(signal_freq.GetScalarValue());

    return(MATH.Round(FloatS(aliasfreq/Fourier)));
}


// See also PinML version below, this can be cleaned up because size of pinM = 1
BoolS REDDRAGONBase::CheckOverRange(PinM msrPort)
{
   BoolS overRange = false;
   IF_TESTER
   {
       BoolM1D overrangeM1D;
       RF.ReadDigitizerOverrangeFlag(msrPort, overrangeM1D, UTL_VOID);
       if (overrangeM1D.AnyEqual(true))
       {
          int overRangeCount = 0;
          for (int i = 0; i < overrangeM1D.GetSize(); ++i)
          {
             if (overrangeM1D[i] == true) ++overRangeCount;
          }
          overRange = true;
          std::cout << "WARNING : ReadDigitizerOverrangeFlag returned TRUE, OverRangeCount : " << overRangeCount << std::endl;

       } //if OverRange
   }
   return(overRange);
} //REDDRAGONCalModulationAwg::CheckOverRange(PinM msrPort)


//PinML version of above
BoolS REDDRAGONBase::CheckOverRange(PinML msrPort)
{
   BoolS overRange = false;
   IF_TESTER
   {
       BoolM1D overrangeM1D;
       RF.ReadDigitizerOverrangeFlag(msrPort, overrangeM1D, UTL_VOID);
       if (overrangeM1D.AnyEqual(true))
       {
          int overRangeCount = 0;
          for (int i = 0; i < overrangeM1D.GetSize(); ++i)
          {
             if (overrangeM1D[i] == true) ++overRangeCount;
          }
          overRange = true;
          std::cout << "WARNING : ReadDigitizerOverrangeFlag returned TRUE, OverRangeCount : " << overRangeCount << std::endl;

       } //if OverRange   
   }
   return(overRange);
} //REDDRAGONCalModulationAwg::CheckOverRange(PinM msrPort)

void REDDRAGONBase::Get_6GhzTo8GhzSourceFactors(bool forceCal, double startLevel,  double stopLevel,  double stepLevel, unsigned numOfPowerSensorAverages, bool plotCalFactors)
{
  if (isValidVaunixCaldata && !forceCal){
    REDDRAGON_TRACE_COUT << "Valid external source (Vaunix) caldata exists. Enable 'ForceExternalSourceCal' to override" << endl;
    return;
  }

  FloatM simDataFloatM =0.0;
  FloatM loadBoardPowerReading;
  FloatS loadBoardPowerReadingAverage = 0;

  // Use generic datalogger 
  //pDatalogger->useRegistry(localRegistry);
  //pDatalogger->DLogTestTitle( "REDDRAGONCalExternalSource" );
  cout << "Executing the External Source Cal" << endl;

  //Set to Serial measurement mode
  PreviousCalMode = EngineeringCalMode;  // LoadEngineeringCalMode(previousCalMode) in TaskCleanup
  pREDDRAGONCalObj->LoadEngineeringCalMode(RF_ENG_CAL_SERIAL);  //one pin at a time
  RFFactorTypeS factorTypeS = (RF_CALIBRATION_COEFFICIENT_TYPE)REDDRAGON_EXTERNAL_SOURCE;
  double CalFactorArray[1];

  // Open ALB if not already open
  if( AutoCalLbStatus!=RF_AUTOCAL_OK)
  {
    REDDRAGON_TRACE_COUT << "OpenAutoCalLoadBoard" << endl;
    IF_TESTER AutoCalLbStatus = RF.OpenAutoCalLoadBoard();    
    REDDRAGON_TRACE_COUT << endl << "AutoCalLbStatus=" << AutoCalLbStatus << endl;
  }

  IF_TESTER if( AutoCalLbStatus!=RF_AUTOCAL_OK )
    throw TaskIncompleteException( "Auto Cal Loadboard Not Open" );

  // Remove Freqs below 6GHz and above 8GHz
  RFCalPortFreqList* pCalList;  
  pCalList = pREDDRAGONCalObj->GetPortList(RF_MEASURE, RF_AUTOCAL_EXTERNAL_SOURCE, RF_FREQUENCY_LIST_PER_PORT_GROUP, &MapFFFRemoveEqualBelow6GHzAbove8GHz);

  REDDRAGON_TRACE_COUT << "-------------------------------Loop Through the CalList----------------------- " << endl;
  unsigned int portsIndex = 0;
  for( RFCalPortFreqList::iterator calListIter = pCalList->begin(); calListIter != pCalList->end(); calListIter++, portsIndex++)
  { 
    // Only cal one pin
    if (portsIndex > 0) continue;

    TestFreqPortStructure calStruct = (*calListIter);
    PinML msrPorts = calStruct.Ports;
    PinM msrPin = msrPorts[0];
    FloatM1D msrFreqsM1D = calStruct.FrequencyList;
    int numFreqs = msrFreqsM1D.GetSize();
    int numLevels(((stopLevel-startLevel)/stepLevel)+1); 
    REDDRAGON_TRACE_COUT << "msrPin: " << msrPin << endl;    
    REDDRAGON_TRACE_COUT << "numFreqs = " << numFreqs << endl;
    REDDRAGON_TRACE_COUT << "msrFreqsM1D = " << msrFreqsM1D << endl;
    FloatS refVxLevel = 0.0;

    // Plot Arrays
    int plotArrayDim1(1 + numFreqs); // 1 x-axis, numFreqs y-axis
    int plotArrayDim2(numLevels); 
    FloatS2D PlotArray(plotArrayDim1,plotArrayDim2,0);
    FloatS1D PlotLvls(plotArrayDim2);
    StringS1D plotLabels(plotArrayDim1);    
    plotLabels[0] = "Programmed Level(dBm)"; // x-axis label
    FloatS2D PlotFreqData(numFreqs,numLevels,0);

    RF.DefineSetup("EXTSource", msrPin,RF_MEASURE);
    RF.ResolveSetup("EXTSource");
    if ( RFDIAG.GetSetupResolved()==false )
      throw TaskIncompleteException( "REDDRAGONBase::Get_6GhzTo8GhzSourceFactors setup is invalid" );
    RF.SelectSetup("EXTSource");

    // Connect Vaunix to power sensor
    // Toggling the source off/on required
    IF_TESTER RF.ConnectAutoCalLoadBoard(msrPin,RF_AUTOCAL_EXTERNAL_SOURCE_TO_POWER_SENSOR);
    IF_TESTER TIME.Wait(ALBConnectDelay);
    IF_TESTER RF.SetAutoCalLoadBoardExternalSourceOff();    
    IF_TESTER TIME.Wait(ExtSourceDelay);
    IF_TESTER RF.SetAutoCalLoadBoardExternalSourceOn();         
    IF_TESTER RF.SetAutoCalLoadBoardExternalSource (REDDRAGONBase::parkVaunixLevel,6.0e9);        

    VaunixCalibratedLevels.Resize(numLevels, SV_CONTENT_LOSE);
    for (int levelIndex(0); levelIndex < numLevels; ++levelIndex)
    {
      double programLevel(startLevel + (levelIndex*stepLevel));
      VaunixCalibratedLevels[levelIndex] = programLevel;
      double calFactor(0);

      for ( unsigned int freqIndex(0); freqIndex < numFreqs; ++freqIndex)
      {
        FloatS frequency = msrFreqsM1D[SITE_1][freqIndex];
        loadBoardPowerReadingAverage = 0;
        IF_TESTER RF.SetAutoCalLoadBoardExternalSource(programLevel,frequency);
        IF_TESTER TIME.Wait(ExtSourceDelay); 

        // TODO: Large delay added in Dragon for first measurement after level change 
        // using Vaunix, is this still required?
        if (freqIndex ==0)
          TIME.Wait( ExtSourceDelay*20 );

        for (int n(0); n < numOfPowerSensorAverages; ++n)
        {
          IF_TESTER RF.MeasureAutoCalLoadBoardPower (msrPin, programLevel, frequency, loadBoardPowerReading, simDataFloatM);   //level is adjusted to take into account attenuator and fileter in line wit source
          loadBoardPowerReadingAverage += loadBoardPowerReading[SITE_1];
          if(0)  
          {
            // Enable this to see consistency of power sensor measurements
            REDDRAGON_TRACE_COUT << "LBPower1 "<< loadBoardPowerReading  <<endl;
            IF_TESTER RF.MeasureAutoCalLoadBoardPower (msrPin, programLevel, frequency, loadBoardPowerReading, simDataFloatM);
            REDDRAGON_TRACE_COUT << "LBPower2 "<< loadBoardPowerReading  <<endl;
            IF_TESTER RF.MeasureAutoCalLoadBoardPower (msrPin, programLevel, frequency, loadBoardPowerReading, simDataFloatM);
            REDDRAGON_TRACE_COUT << "LBPower3 "<< loadBoardPowerReading  <<endl;
          }
        }

        loadBoardPowerReadingAverage = loadBoardPowerReadingAverage/numOfPowerSensorAverages;
        REDDRAGON_TRACE_COUT << "Programmed Level: " << programLevel 
          << " Frequency: " << frequency
          << " Measured: " << loadBoardPowerReadingAverage
          << std::endl;

        // Calfactor stored as Desired - Measured value
        calFactor = programLevel - loadBoardPowerReadingAverage;
        VaunixLevelTable[frequency][loadBoardPowerReadingAverage] = programLevel;

        // Store the Calfactor
        CalFactorArray[0] = calFactor;
        pREDDRAGONCalObj->Set(factorTypeS, levelIndex, 0, 0, 0, 0, 0, 0, 0, frequency, CalFactorArray);        

        // Update plot data
        PlotFreqData[freqIndex][levelIndex] = calFactor;
        if(levelIndex == 0)
          plotLabels[freqIndex+1] = frequency + "Hz";

        unsigned int dlogTestID = static_cast<unsigned int>(static_cast<int>(levelIndex*1e4 + frequency/1e6));
        std::stringstream commentString;
        commentString << "Power Sensor Reference Measurement. Level " << programLevel << "dBm, Freq: " << frequency/1e9 << "GHz";
        TaskPass &= pDatalogger->DLog(  dlogTestID, msrPin,  loadBoardPowerReadingAverage, programLevel,  -100,   100,   DLOG_SCALE_NONE,  DLOG_UNIT_DBM,  commentString.str().c_str(),   1);
      }// for frequency

      // Save freq caldata array to the map with the level as the key
      PlotLvls[levelIndex] = programLevel;      
    } // for level

    // Plot results
    if(plotCalFactors || PlotExternalSourceCalFactors) {
      PlotArray[0] = PlotLvls;
      for(int i(0); i < numFreqs; ++i)
        PlotArray[i+1] = PlotFreqData[i];
      REDDRAGONBase::plotStruct plotInfo;
      plotInfo.name = "Vaunix Source Cal";
      plotInfo.xLabel = "Programmed Level(dBm)";
      plotInfo.yLabel = "Error(dBm):Programmed Level - Measured Level";
      REDDRAGONBase::plotResults(plotInfo, PlotArray, plotLabels);
    }
  } // for port list

  // Turn down and turn off source
  IF_TESTER RF.SetAutoCalLoadBoardExternalSource (parkVaunixLevel,6.0e9);    
  IF_TESTER RF.SetAutoCalLoadBoardExternalSourceOff();
  if (TaskPass){
    REDDRAGON_TRACE_COUT << "isValidVaunixCaldata = true;" << endl;
    isValidVaunixCaldata = true;
  }

  pREDDRAGONCalObj->LoadEngineeringCalMode(PreviousCalMode);  // restore

}// end Get_6GhzTo8GhzSourceFactors

bool REDDRAGONBase::GetVaunixCalFactor(double desiredLevel, double freq, double& calibratedLevel, double& calFactor)
{
  RFFactorTypeS factorTypeS = (RF_CALIBRATION_COEFFICIENT_TYPE)REDDRAGON_EXTERNAL_SOURCE;
  std::map<double,double> levelMap;  
  // If freq entry not found in table, get from caldata  
  if (VaunixLevelTable.count(freq) == 0)
  {
    int numLevels(VaunixCalibratedLevels.GetSize());
    if(numLevels == 0) {
      pDatalogger->DLogTestMessage(1, "Warning: Vaild External Source Caldata Not Found" );
      return false;
    }
    
    for(int lvlIdx(0); lvlIdx < numLevels; ++lvlIdx) {
      double *vaunixCF = pREDDRAGONCalObj->Get(factorTypeS, lvlIdx, 0, 0, 0, 0, 0, 0, 0, freq);
      if(vaunixCF){
        double Programmedlevel = VaunixCalibratedLevels[lvlIdx];
        double Measuredlevel(Programmedlevel + vaunixCF[0]);
        levelMap[Measuredlevel] = Programmedlevel;
        REDDRAGON_TRACE_COUT << "Reading Vaunix Calfactors from calfile" << endl; 
        REDDRAGON_TRACE_COUT << "\tProgrammedlevel: " << Programmedlevel << " vaunixCF[0]: " << vaunixCF[0] << " Measuredlevel: " << Measuredlevel  << endl; 
      }
      else {
        pDatalogger->DLogTestMessage(1, "Warning: Missing External Source CalFactor." );
        return false;
      }
    }
    // Also, store in map cache
    VaunixLevelTable[freq] = levelMap;  
  }
  else {
    levelMap = VaunixLevelTable.at(freq);
    REDDRAGON_TRACE_COUT << "Vaunix Caldata found in cache" << endl;
  }

  // Find closest level, and return calfactor for the diff  
  double actualLevel(0);
  auto lower = levelMap.lower_bound(desiredLevel) == levelMap.begin() ? levelMap.begin() : --( levelMap.lower_bound(desiredLevel)) ;  
  calibratedLevel = lower->second;
  actualLevel = lower->first;    

  // calFactor to apply to measure
  calFactor = desiredLevel - actualLevel;
  REDDRAGON_TRACE_COUT << "Requested: " <<  desiredLevel << " CalibratedLevel: " << calibratedLevel  << " ActualLevel: " << actualLevel << " CalFactor: " << calFactor << endl;  
  return true;
}
void REDDRAGONBase::SetDigProperties(RFFunctions::RFDIAGDigitizer*& pDigitizer, PinML msrPorts, int fcNum)
{
  //-------------------------
  // Set Digitizer Properties
  //-------------------------
           
  UnsignedS fCIndex;
  UnsignedS select_filtercombo;
  FloatS converterRate; 
  UnsignedS decimationRatio;
  UnsignedS samples;
  UnsignedS utpAverages;
  FloatS loOffset;
  UnsignedS numMsrPorts = msrPorts.GetNumPins(); 
  UnsignedS select_digsetting;
  const FCParams* fcP;
  bool isWdsp = REDDRAGONBase::GetDigSlots(WdspHwType).any();
  if (REDDRAGONFunctions::GetDigSlots("WDSPDIG").any() || REDDRAGONFunctions::GetDigSlots("WDSP").any()) 
  {
      fcP = ParamsToDetermineFC_WDSP;
  }
  else
  {
      fcP = ParamsToDetermineFC_DigHB;
  }
  fCIndex = fcNum - 1;

  FCDigSettings digSettings = GetAllDigParams().srcRef_DigSettings[fCIndex];  //fCIndex = digSettings.FilterComboNumber - 1;
  
  converterRate = digSettings.ConverterRate;
  decimationRatio = digSettings.DecimationRatio;
  samples = (digSettings.Samples / decimationRatio);
  utpAverages = 64;
  loOffset = digSettings.LOOffset;
      
  IFFilterCombo filterCombo = filterCombos[fCIndex]; // fCIndex 7/8 is Filter Combo number 8/9 only
  RF_FILTER_TYPE pm_filterType;
  RF_FILTER_TYPE msbFilterType;
  FloatS msbFilterFreq;

  GetMSBFilterValues(filterCombo.msbFilter, msbFilterType, msbFilterFreq);
  // SetDigitizer
  DSP_FILTER_TYPE hb_filterType = isWdsp ? DSP_FILTER_LOW_PASS : filterCombo.dspFilterType;
  FloatS hb_filterFreqS = isWdsp ? msbFilterFreq : (FloatS)filterCombo.dspFilterFrequency;
  
  // SetMeasureUser
  FloatS pm_filterFreqS;
  GetPortFilterValues( filterCombo.portFilter, pm_filterType, pm_filterFreqS);
  FloatM1D pm_filterFreqM1D( numMsrPorts, double(pm_filterFreqS));
  
  FloatS pm_diplexerFreqS = GetDiplexerFrequency( filterCombo.diplexer);
  FloatM1D  pm_diplexerFreqM1D( numMsrPorts, double(pm_diplexerFreqS));
  
  FloatM1D loOffsetM1D( numMsrPorts, double(loOffset));                                
  pDigitizer->SetProperties( 
        msrPorts, //PinML Pins,
        
        //RF.SetDigitizer
        converterRate,  //ConverterRate,
        decimationRatio,  //DecimationRatio,
        samples, //Samples,
        FloatS(hb_filterFreqS), //FloatS FilterFrequency,
        hb_filterType,
        RF_HIGH_PRECISION, // RFPrecisionS Precision,
        UnsignedS(1), // Loops,
        utpAverages, // Averages,
        RF_AVERAGE_UTP, //RFAverageModeS AverageMode,
        BoolS(false), // LowSampling,
        (digSettings.ddcOn) ? loOffset : (FloatS)UTL_VOID, //FloatS Carrier,

        RF_LO_FREQUENCY, // RFFrequencyTypeS FrequencyType,
        FloatS(loOffset), //FloatS Frequency,
        BoolS(false), // SyncDDC,
        BoolS(true), // UTPSync,
        DSP_CONVERTER_AUTO, //DSPConverterSelectionS ConverterSelection,

        // RFDIAG.SetMeasureUser
        //PinML Pins;
        RF_RCV_PATH_1, //RFRcvPathS Path,
        RF_SCALAR, //RFMeasureModeS Mode,
        FloatM1D( numMsrPorts, 10.0), // dummy Level, replace i the frequency loop
        FloatM1D( numMsrPorts, 1.0e9), // dummy RFFrequency, replace in the frequency loop
        loOffsetM1D, //FloatM1D(loOffset), // LOOffset,
        pm_filterType, // RFFilterTypeS FilterType,
        pm_filterFreqM1D, // FloatM1D IFFilterFrequency,
        pm_diplexerFreqM1D, //FloatM1D DiplexerFrequency,
        RF_IF_PATH_AUTO, //RFIFPathS if_path, // default = RF_IF_PATH_AUTO,
        UnsignedS(1) // Harmonic // default = 1
        ); 
        
  return;
}

// Updatefiltercombo: Update filter combo selected and digsettings based on frequency.
void REDDRAGONBase::Updatefiltercombo_Mod(FloatS srcfreq)
{
  
  UnsignedS select_filtercombo;
  UnsignedS select_digsetting;
  const FCParams* fcP;
  if (REDDRAGONFunctions::GetDigSlots("WDSPDIG").any() || REDDRAGONFunctions::GetDigSlots("WDSP").any()) 
  {
      fcP = ParamsToDetermineFC_WDSP;
  }
  else
  {
      fcP = ParamsToDetermineFC_DigHB;
  }
  
  select_filtercombo = REDDRAGON::REDDRAGON_SUPPORT::GetFilterComboFromParams(srcfreq, fcP, true);

  FCDigSettings digSettings = GetAllDigParams().awgMod_DigSettings[select_filtercombo - 1];

  DSP_FILTER_TYPE filterType = filterCombos[digSettings.FilterComboNumber - 1].dspFilterType;
  calParameters.hbFilterType = filterType;
  calParameters.hbFilterFreq = filterCombos[digSettings.FilterComboNumber - 1].dspFilterFrequency;
   
  if (filterType == DSP_FILTER_LOW_PASS)
      calParameters.hbFilterTypeS = "LOWPASS";
  else if (filterType == DSP_FILTER_BANDPASS)
      calParameters.hbFilterTypeS = "BANDPASS";
  else
      calParameters.hbFilterTypeS = "BYPASS";
      
  calParameters.loOffset = digSettings.LOOffset;
  calParameters.digDecimationRatio = digSettings.DecimationRatio;
  
  calParameters.diplexer = filterCombos[digSettings.FilterComboNumber - 1].diplexer;
  calParameters.diplexerFreq = GetDiplexerFrequency(calParameters.diplexer);
  switch(select_filtercombo)
  {
    case 1:  calParameters.diplexerS = StringS("7MHZ");    break;
    case 8:  calParameters.diplexerS = StringS("400MHZ");  break;
    case 9:  calParameters.diplexerS = StringS("400MHZ");  break;
    case 17: calParameters.diplexerS = StringS("7MHZ");    break;
    default: calParameters.diplexerS = StringS("400MHZ");  break;
  }
  
  calParameters.portFilter = filterCombos[digSettings.FilterComboNumber - 1].portFilter;
  GetPortFilterValues(calParameters.portFilter, calParameters.portFilterType, calParameters.portFilterFreq);
  
  calParameters.digSampleRate = digSettings.ConverterRate;
  calParameters.digNumSamples = digSettings.DeciSamples;
   
} //REDDRAGONBase::Updatefiltercombo

void REDDRAGONBase::CalibrateRx_SourceLevels(int fCNum)
{
    ClearScaSrcRefTableNew();
    FloatM measPower(0.0);
    FloatM simPower (0.0);
    FloatM srcLevel (0.0);
    FloatM1D refvalues(REF_ARRAY_SIZE, 0.0);
    FloatM1D LevelPathDsa(REF_ARRAY_SIZE, 0);
    RF_SRC_PATH selectedpath = RF_SRC_PATH_UNKNOWN;
    double maxSourceLevel = 15.0;
    double nom10dBThru = 10.0;
    double srcdsa, srcFreq, srcgain, srcout; 
    RF_BRICK brick = RF_BRICK_NONE;
    RF_MODULE module = RF_MODULE_NONE;

    const FCParams * filterComboDecision = GetAllDigParams().paramsToDetermineFC;
    RFCalPortFreqList* pCalList = pREDDRAGONCalObj->GetPortList(RF_MEASURE, RF_AUTOCAL_THRU_10DB, RF_FREQUENCY_LIST_PER_PORT_GROUP, &MapFFFRemoveAboveMaxSourceFreq); 

    for( RFCalPortFreqList::iterator calListIter = pCalList->begin();  calListIter != pCalList->end(); calListIter++)
    {
        TestFreqPortStructure calStruct = (*calListIter);
        PinML msrPorts = calStruct.Ports;
        PinML srcPorts = calStruct.PairedPort;
        FloatM1D msrFreqsM1D = calStruct.FrequencyList;
        PinM msrPin = msrPorts[0];
        PinM srcPin = srcPorts[0];
        int msrPortNum = GetChanFromPinM( msrPorts[0] );
        int srcPortNum = GetChanFromPinM( srcPorts[0] );

        if(!REDDRAGONBase::isPortSelected(msrPortNum) ){
            continue;
        }
        
        GetBrickAndModule(srcPin, brick, module);

        RF.ConnectAutoCalLoadBoard( srcPin, RF_AUTOCAL_POWER_SENSOR );
        TIME.Wait(ALBConnectDelay);

        RF.DefineSetup  ( "SetupSource", srcPin, RF_SOURCE_CW ); 
        RF.ResolveSetup ( "SetupSource" );
        RF.SelectSetup  ( "SetupSource" );
        
        for(IntS freqIndex=0; freqIndex < msrFreqsM1D.GetSize(); ++freqIndex)
        {
           srcFreq = msrFreqsM1D[SITE_1][freqIndex];
           unsigned int mHzNum = static_cast<unsigned int>(static_cast<int>(srcFreq/1.0e6));

           if (!REDDRAGON_SUPPORT::DoesFCSupportThisFreq(fCNum, srcFreq, filterComboDecision))  continue;

           for( RF_RCV_PATH path = RF_RCV_PATH_1 ; path <= RF_RCV_PATH_8; path=RF_RCV_PATH(path+1) )  
           {
               if (path == RF_RCV_PATH_6 || path == RF_RCV_PATH_7 ) continue;  //Incident path, src and measure same pin

               srcLevel = GetMsrPathNomLevelIn( path, srcFreq, RF_HIGH_PRECISION, fCNum); //desired source level
               srcLevel = srcLevel + nom10dBThru; //Compensate for LB 10 pad
               
               LevelPathDsa = CheckPowerSensorNoiseFloor((double)srcLevel[SITE_1], (double)srcFreq); // by default RF.SetSource uses high linearity mode
               srcgain = LevelPathDsa[SITE_1][GAIN_INDEX];
               srcLevel = LevelPathDsa[SITE_1][LEVEL_INDEX];
               selectedpath = (RF_SRC_PATH)LevelPathDsa[SITE_1][PATH_INDEX];
               srcdsa = LevelPathDsa[SITE_1][DSA_INDEX];
               
               if(srcLevel > maxSourceLevel)
               {
                 srcLevel = maxSourceLevel;
               }
               srcout = srcLevel[SITE_1] + srcgain - srcdsa;
               RF.Prepare();
               RFDIAG.SetSource( srcPin, selectedpath, srcLevel, srcFreq);
               RFDIAG.SetPortSrcOutputDSA(brick, module, RFDIAG.GetPortModuleOutPort(srcPin), srcdsa);
               REDDRAGON_TRACE_COUT << "SetPortSrcOutputDSA: "<< "brick: " << brick << "module: " << module << "port: " << RFDIAG.GetPortModuleOutPort(srcPin) << endl;
               TIME.Wait(1e-3); 
               RF.MeasureAutoCalLoadBoardPower (srcPin, srcout, srcFreq, measPower, simPower); 
               TIME.Wait(1e-3); 
               //Save the  refValue
               int pathIndex = (int)(RF_RCV_PATH_8) - (int)(path) + 1; 
               refvalues[SITE_1][ACTUAL_SRC_INDEX] = measPower[SITE_1];
               refvalues[SITE_1][LEVEL_INDEX] = srcLevel[SITE_1]; 
               refvalues[SITE_1][PATH_INDEX] = selectedpath;  
               refvalues[SITE_1][DSA_INDEX] = srcdsa;  
               SetScaSrcRefTableNew(srcPortNum, mHzNum, pathIndex, refvalues);
               REDDRAGON_TRACE_COUT << "SetScaSrcRefTableNew: " <<  "srcPortNum: " << srcPortNum << "freq: " << mHzNum << "pathIndex: " << pathIndex << "refvalues: " << refvalues<< endl;    
               //DLog
               unsigned int dlogTestID;           
               dlogTestID = GetDlogTestID( 0, 0, fCNum, int(path), 0, 0, 0, 0, mHzNum );
               StringS dlogComment = StringS("CalRFSca SrcReferenceMeasurement. RF_RCV_PATH_") + IntS(path).GetText() + StringS(". Freq ") + CONV.IntToString(mHzNum) + StringS("MHz");
               double tol = 10; 
               double target = srcout; 
               if(mHzNum >= 8500 && (path == RF_RCV_PATH_4 || path == RF_RCV_PATH_5 || path == RF_RCV_PATH_8)){
                   tol += 0.5; 
                   target += 0.5;  
               }
               double upperLimit = target + tol;
               double lowerLimit = target - tol; 
               // spr194092 - limits wide open for freq > 8.5GHz
               if (srcFreq > REDDRAGON_MAX_FREQUENCY_SPEC)
               {
                    target = TR_NO_FLOAT;
                    lowerLimit = TR_NO_FLOAT;
                    upperLimit = TR_NO_FLOAT;
               }                  
               
               pDatalogger->DLog( dlogTestID, srcPin, measPower[SITE_1], target,  lowerLimit,  upperLimit, DLOG_SCALE_NONE, DLOG_UNIT_DBM, dlogComment, 3, STDF_RATIO_LINEAR);

               //cout <<"Path: " << path  << "\tFreq: "  << srcFreq  << "\tFilterCombo: " <<  17 <<"\tsrcLevel: " << srcLevel << "\tmeasPower: "<< measPower <<endl;
          }//For path
      }//For freqIndex

      //Shut down the Source
      RFDIAG.SetSource(srcPin, selectedpath, -119.0, srcFreq);
      RF.Terminate( srcPin );   
      RF.DeleteSetup("SetupSource");

      //Paths 5 and 6
      RF.ConnectAutoCalLoadBoard( msrPin, RF_AUTOCAL_POWER_SENSOR );   //SrcPin and msrPin are the same for incident.
      TIME.Wait(ALBConnectDelay);    
      RF.DefineSetup  ( "Incident", msrPin, RF_SOURCE_CW ); 
      RF.DefineSetup  ( "Incident", msrPin, RF_MEASURE ); 
      RF.ResolveSetup ( "Incident" );
      RF.SelectSetup  ( "Incident" );
      GetBrickAndModule(msrPin, brick, module);
      for(IntS freqIndex=0; freqIndex < msrFreqsM1D.GetSize(); ++freqIndex)
      {
          srcFreq = msrFreqsM1D[SITE_1][freqIndex];
          unsigned int mHzNum = static_cast<unsigned int>(static_cast<int>(msrFreqsM1D[SITE_1][freqIndex]/1.0e6));

          if (!REDDRAGON_SUPPORT::DoesFCSupportThisFreq(fCNum, srcFreq, filterComboDecision))  continue;

          for( RF_RCV_PATH path = RF_RCV_PATH_6; path <= RF_RCV_PATH_7; path=RF_RCV_PATH(path+1) )  
          {        
              srcLevel = GetMsrPathNomLevelIn( path, srcFreq, RF_HIGH_PRECISION, fCNum); 
              LevelPathDsa = CheckPowerSensorNoiseFloor((double)srcLevel[SITE_1], (double)srcFreq); // by default RF.SetSource uses high linearity mode
              srcgain = LevelPathDsa[SITE_1][GAIN_INDEX];
              srcLevel = LevelPathDsa[SITE_1][LEVEL_INDEX];
              selectedpath = (RF_SRC_PATH)LevelPathDsa[SITE_1][PATH_INDEX];
              srcdsa = LevelPathDsa[SITE_1][DSA_INDEX];

              if(srcLevel > maxSourceLevel)
              {
                srcLevel = maxSourceLevel;
              }
              srcout = srcLevel[SITE_1] + srcgain - srcdsa;
              RF.Prepare();  
              RFDIAG.SetSource( msrPin, selectedpath, srcLevel, srcFreq);
              RFDIAG.SetPortSrcOutputDSA(brick, module, RFDIAG.GetPortModuleOutPort(msrPin), srcdsa);   
              TIME.Wait(1e-3);        
              RF.MeasureAutoCalLoadBoardPower (msrPin, srcout, FloatM(srcFreq), measPower, simPower);        
              TIME.Wait(1e-3); 
              //Save the  refValue
              int pathIndex = (int)(RF_RCV_PATH_8) - (int)(path) + 1;
              refvalues[SITE_1][ACTUAL_SRC_INDEX] = measPower[SITE_1];
              refvalues[SITE_1][LEVEL_INDEX] = srcLevel[SITE_1]; 
              refvalues[SITE_1][PATH_INDEX] = selectedpath;  
              refvalues[SITE_1][DSA_INDEX] = srcdsa; 
              SetScaSrcRefTableNew(msrPortNum, mHzNum, pathIndex, refvalues);
              //DLog
              unsigned int dlogTestID;          
              dlogTestID = GetDlogTestID( 0, 0, fCNum, int(path), 0, 0, 0, 0, mHzNum );
              StringS dlogComment = StringS("CalRFSca SrcReferenceMeasurement. RF_RCV_PATH_") + IntS(path).GetText() + StringS(". Freq ") + CONV.IntToString(mHzNum) + StringS("MHz");

              double tol = 10; 
              double target = srcout; 

              if(mHzNum >= 8500 && path == RF_RCV_PATH_7){
                  tol += 0.5;
                  target += 0.5;
              }

              double upperLimit = target + tol;
              double lowerLimit = target - tol; 
              if (srcFreq > REDDRAGON_MAX_FREQUENCY_SPEC)
              {
                    target = TR_NO_FLOAT;
                    lowerLimit = TR_NO_FLOAT;
                    upperLimit = TR_NO_FLOAT;
              }               
              pDatalogger->DLog( dlogTestID, msrPin, measPower[SITE_1], target, lowerLimit, upperLimit, DLOG_SCALE_NONE, DLOG_UNIT_DBM, dlogComment, 3, STDF_RATIO_LINEAR);

              //cout <<"Path: " << path  << "\tFreq: "  << srcFreq  << "\tFilterCombo: " <<  17 <<"\tsrcLevel: " << srcLevel << "\tmeasPower: "<< measPower <<endl;
          }// For Path        
      }//For freqs  
      RFDIAG.SetSource(msrPin, selectedpath, -119.0, srcFreq);
      RF.Terminate( msrPin );     
      RF.DeleteSetup("Incident");
     }//for Port List iterator
}//CalibrateRx_SourceLevels


//double CheckPowerSensorNoiseFloor(double level, double freq, (RF_SRC_PATH)path, bool linearity)

FloatM1D REDDRAGONBase::CheckPowerSensorNoiseFloor(double level, double freq)
{
  double suggestedlevel = 0;
  double noisepower = 0;
  const int numsourcepath = 4;
  FloatM1D LevelPathDsa(REF_ARRAY_SIZE, 0);
  int srcpath;
  double srcgenerator, srcgain, srcdsa, targetoffset;
  
  FloatS nomlevelout;
  double PowerSensorLevels[3][numsourcepath] =
  {{    1,     2,     3,     4}, // srcpath
   {-21.9, -36.1, -39.4, -52.4}, // noise floor
   { -1.9, -16.1, -19.4, -32.4}  // suggested level
  };

  if(level >= PowerSensorLevels[2][0])
  {
    srcpath = 1;
  }
  else if(level < PowerSensorLevels[2][3])
  {
    srcpath = 4;
  }
  else 
  {
    for( int pathindex = 1; pathindex < numsourcepath; pathindex++ )
    {
      if(level >= PowerSensorLevels[2][pathindex] && level < PowerSensorLevels[2][pathindex - 1])
      {
        srcpath = PowerSensorLevels[0][pathindex];
      }
    }
  }
  noisepower = PowerSensorLevels[1][srcpath - 1];
  suggestedlevel = PowerSensorLevels[2][srcpath - 1];
  
  srcgain = REDDRAGONFunctions::getSrcPathNomGain((RF_SRC_PATH)srcpath, freq, RF_SOURCE_CW, 1);// TODO: Add 2tone and genopt>1 to here.
  nomlevelout = REDDRAGONFunctions::getSrcPathNomLevelOut((RF_SRC_PATH)srcpath, freq); //P1dB
  
  if(level > nomlevelout) level = nomlevelout; // Check level against p1dB
  if(suggestedlevel > nomlevelout) suggestedlevel = nomlevelout;
  if(level > suggestedlevel)
  {
    srcgenerator = level - srcgain;
    srcdsa = 0;
  }
  else 
  {
    srcgenerator = suggestedlevel - srcgain;
    srcdsa = suggestedlevel - level;
    if(srcdsa > 31.75) srcdsa = 31.75;
  }
  LevelPathDsa[SITE_1][GAIN_INDEX] = srcgain;
  LevelPathDsa[SITE_1][LEVEL_INDEX] = srcgenerator;
  LevelPathDsa[SITE_1][PATH_INDEX] = srcpath;
  LevelPathDsa[SITE_1][DSA_INDEX] = srcdsa;
  REDDRAGON_TRACE_COUT << "desired level: " << level << "srcgenerator: " <<  srcgenerator << " suggested level: " << suggestedlevel << " srcgain: " << srcgain << " p1db: "<< nomlevelout << endl; 
  return LevelPathDsa;

}// CheckPowerSensorNoiseFloor

u_int64_t REDDRAGONBase::ComputeCaptureSize(bool isComplex, u_int64_t samples) const
{
    // FW values and limits
    unsigned long  COMPLEX_SAMPLES_MODULUS = 1;
    unsigned long  REAL_SAMPLES_MODULUS = 2;
    const unsigned long  MIN_SAMPLES = 128;

    // DIG_CAPTURE_SZ must be mod 2(real) or mod 1 (complex) with a minimum of 128
    unsigned MOD_VAL(isComplex ? COMPLEX_SAMPLES_MODULUS : REAL_SAMPLES_MODULUS);
    u_int64_t val(MOD_VAL*(1+(samples-1)/MOD_VAL));
    return (val < MIN_SAMPLES) ? MIN_SAMPLES : val;
} // ComputeCaptureSize

u_int64_t REDDRAGONBase::GetModPaddedValue(bool ddc, u_int64_t captureSize) const
{
    u_int64_t ret(captureSize);
    if(ddc) {
        if(captureSize & 0x0f)
        ret = (captureSize & ~0x0f) + 0x10; // complex mod 16
    }
    else {
        if(captureSize & 0x1f)
        ret = (captureSize & ~0x1f) + 0x20; // real mod 32
    }
    return ret;
} // GetModPaddedValue

const u_int64_t REDDRAGONBase::GetWdspMaxSampleSize() const
{
    return 2*(SEG1::SAIL::DIG_MEMDAT_P_ADR + 1); // 2G (0x80000000) 16-bit Samples per digitizer channel
}

// Gets List of products selected in the RF Cal Selector Tool
std::vector<std::string> REDDRAGONBase::GetRFProductSelectorActiveProducts()
{
    using namespace rapidjson;
    std::vector<std::string> activeProducts;
    std::string filePath = "/opt/ltx_nic/calfiles/RF_CAL_PRODUCTS/CalProducts.json";

    std::ifstream f(filePath);
    if (f.fail())
    {
        return activeProducts;
    }

    IStreamWrapper isw(f);
    Document d;
    d.ParseStream(isw);

    // Check if the document is valid 
    if (d.HasParseError()) 
    { 
        std::cout << "Error: Found CalProducts file but failed to parse JSON, Error = "
                  << GetParseError_En(d.GetParseError()) << std::endl; 
        return activeProducts;
    } 

    if (d.HasMember("active") and d["active"].IsArray())
    {
        for (int i = 0; i < d["active"].Size(); i++)
        {
            activeProducts.push_back(d["active"][i].GetString());
        }
    }
    else
    {
        std::cout << "Error: CalProducts file must have a list of active products"
                  << std::endl; 
        return activeProducts;
    }

    return activeProducts;
}

// Create RF_CAL_PRODUCTS dir and calProducts.json to support RF Cal Selector tool
void REDDRAGONBase::CreateRFProductSelectorFile()
{
    struct stat info;
    if( stat( "/opt/ltx_nic/calfiles/RF_CAL_PRODUCTS", &info ) != 0 )
    {
        // Create the new dir
        if (mkdir("/opt/ltx_nic/calfiles/RF_CAL_PRODUCTS", 0777) == -1)
        {
            cout << "Error creating RF_CAL_PRODUCTS directory:  " << strerror(errno) << endl;
            return;    
        } 
    }

    try
    {
        std::ofstream ofs("/opt/ltx_nic/calfiles/RF_CAL_PRODUCTS/CalProducts.json", std::ofstream::out);
        
        ofs << "{\"active\": [], \"products\": {}, \"default\" : { \"Default RF Calibration\" : { \"date\" : 18000, \"odd brick\" : \"0\", \"even brick\":\"0\"}}}";
        
        ofs.close();
    }
    catch (const std::exception &ex)
    {
        std::cout << "Error: Failed to create CalProducts.json in RF_CAL_PRODUCTS dir for RF Calfile Selector." << std::endl;
        std::cout << "Exception: " << ex.what() << std::endl << std::endl;
    }
}

// updates last calibrated date and Reddragon Brick S/Ns for the active products
void REDDRAGONBase::UpdateRFProductSelectorFile()
{
    using namespace rapidjson;
    std::string brickSN[2];
    std::string filePath = "/opt/ltx_nic/calfiles/RF_CAL_PRODUCTS/CalProducts.json";

    std::ifstream f(filePath);
    if (f.fail())
    {
        //if no RF_CAL_PRODUCTS dir found and/or no json found, create one
        CreateRFProductSelectorFile();
        f.open(filePath);
    }

    try
    {
        IStreamWrapper isw(f);
        Document d;
        d.ParseStream(isw);
    
        // Check if the document is valid 
        if (d.HasParseError()) { 
            std::cout << "Error: Found CalProducts file but failed to parse JSON, Error = "
                      << GetParseError_En(d.GetParseError()) << std::endl; 
            return; 
        } 

        // Get Reddragon Brick S/Ns
        for( UnsignedS brickIndex = 1; brickIndex <= 2; ++brickIndex )
        {
            IntS brickTesterBusSlot = RFDIAG.GetBrickSlot((RF_BRICK)((int)brickIndex));
            
            // get brick SN (or -1 if no brick found)
            if(brickTesterBusSlot < 0)
                brickSN[brickIndex - 1] = "";
            else
            {
                StringS snFound = SYSTEMDIAG.ReadSerialNumber(brickTesterBusSlot);
                brickSN[brickIndex - 1] = snFound;
             }
        }

        // Read active products file and parse JSON into object
        std::vector<std::string> activeProducts;

        if (d.HasMember("active") and d["active"].IsArray())
        {
            for (int i = 0; i < d["active"].Size(); i++)
            {
                activeProducts.push_back(d["active"][i].GetString());
            }
        }
        else
        {
            std::cout << "Error: CalProducts file must have a list of active products"
                      << std::endl; 
            return; 
        }

        std::string productListType = "products";

        // if no selected products and no customer CSVs present in /RFCALCFG, then
        // we're cal'ing default RF freq file. save the default FFF last cal date and brick S/Ns
        std::vector<std::string> customerCSVs = GetCustomerCSVsInRFCALCFG();

        if (activeProducts.size() == 0 && customerCSVs.size() == 0)
        {
            productListType = "default";
            activeProducts.push_back("Default RF Calibration");
        }

        // Update JSON object with Brick S/Ns and last modified date
        for (std::string product : activeProducts)
        {     
            unsigned long secSinceEpoch = static_cast<unsigned long> (time(NULL));

            if (d.HasMember(productListType) && d[productListType].HasMember(product))
            {
                Value& lastUpdatedDate = d[productListType][product]["date"];
                
                if (lastUpdatedDate.IsUint64())
                {
                    lastUpdatedDate.SetUint64(secSinceEpoch);
                }
                else
                {
                    d[productListType][product].RemoveMember("date");
                    d[productListType][product].AddMember("date", secSinceEpoch, d.GetAllocator());
                }

                Value& oddBrick = d[productListType][product]["odd brick"];
                if (oddBrick.IsString())
                {
                    oddBrick.SetString(brickSN[0], d.GetAllocator());
                }
                else
                {
                    d[productListType][product].RemoveMember("odd brick");
                    d[productListType][product].AddMember("odd brick", brickSN[0], d.GetAllocator());
                }

                Value& evenBrick = d[productListType][product]["even brick"];
                if (evenBrick.IsString())
                {
                    evenBrick.SetString(brickSN[1], d.GetAllocator());
                }
                else
                {
                    d[productListType][product].RemoveMember("even brick");
                    d[productListType][product].AddMember("even brick", brickSN[1], d.GetAllocator());
                }
            }
        }

        // Save updated active products file
        ofstream ofs(filePath);
        OStreamWrapper osw(ofs);

        PrettyWriter<OStreamWrapper> writer(osw);
        d.Accept(writer);
    }
    catch (const std::exception & ex)
    {
        std::cout << "Something went wrong with parsing the Active RF Products File." << std::endl;
        std::cout << ex.what() << std::endl;
    }
}

// finds all CSVs that end with 'RFCALCFG.csv' in given directory and adds them to resultList
// This function is used recursively to find any RFCALCFG.csv files within nested directories as well
// This is the same logic used in the Unison FFF parser when fetching user FFF files
void REDDRAGONBase::GetRFCALCFGCSVList(const char * path, std::vector<std::string> & resultList)
{
    bool status = true;

    if (path && path[0] != '\0')
    {
        DIR *dir = opendir (path);
        if (dir != NULL) {    
            errno = 0;
            struct dirent *dent = NULL;
            while (status == true)
            {
                TEMP_FAILURE_RETRY(dent = readdir(dir));
                if (dent == NULL) 
                    break;
                if (errno == EINTR) 
                {                
                    errno = 0;
                    continue;
                }
                else if (errno != 0)
                    break;

                std::string fullPath = path;
                const char *fileName = dent->d_name;
                if (fileName != NULL) {
                    int RFCALCFG_CSV_extensionOffset = strlen(fileName)-12;
                    if ((strcmp (fileName, ".") == 0) ||
                        (strcmp (fileName, "..") == 0)) 
                        continue;
                    else if (strncmp (fileName+RFCALCFG_CSV_extensionOffset, "RFCALCFG.csv", 12))
                    {
                        // Stat the entry to find out more about it 
                        // (is it a file or a directory) 
                        struct stat stat_struct;
                        char source_entry[MAXPATHLEN+1];
                        sprintf (source_entry, "%s/%s", path, fileName);
                        int result = lstat (source_entry, &stat_struct);

                        if (S_ISDIR (stat_struct.st_mode)) {	// Is a directory 
                            // recursively call this routine on its sub-directory 
                            GetRFCALCFGCSVList(source_entry, resultList);
                        } else
                            continue;
                    }
                    else
                    {
                        fullPath += "/";
                        fullPath += fileName;
                        resultList.push_back(fullPath);
                    }
                }
            }
            closedir(dir);
        }
    } 
    return;
}

// get list of customer CSVs present in /opt/ltx_nic/RFCALCFG that will be parsed and used by Unison
std::vector<std::string> REDDRAGONBase::GetCustomerCSVsInRFCALCFG()
{
    std::vector<std::string> customerCSVs;
    
    GetRFCALCFGCSVList("/opt/ltx_nic/RFCALCFG", customerCSVs);
    
    return customerCSVs;
}
