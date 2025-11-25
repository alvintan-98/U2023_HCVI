// Copyright (C) COHU 2023
//               All Rights Reserved
// Author: MK
// Date: Mar 24, 2023
// File: RFMUXBase.cpp
// Description: RFMUX DCV source file
//

#include <RunTimeData.hxx>        // to support SetupEntryObject()
#include <EVO_SyncReference.hxx>  // to support SetupEntryObject()
#include "RFMUXBase.h"
#include "DcvDlogControl.h"                                       // for DcvDlogControl::SetStdfEnable
#include "DiagCommonSupport.h"            // for WriteSVArray
#include "GNUplotSV.h"                    // for GNUPlotSV
#include "../../common/support/multiplot.h" // alternative to GNUPlotSV
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/InstrumentTable.h"
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/generic/InstrumentModule.h"
#define EXCLUDE_DATACORE
#include "AwgHsb/AwgHsb.h"
#include "AwgHsb/AwgHsbBoard.h"
#include "InitTester.h"
#include "ctype.h"
#include "testerbus/instrument/InstrumentId.h"
#include "config/infrastructures/InfrastrucSupport/loadboard/LoadBoardHandler.h"
#include "PlotTable.h"          // PlotTable, AdditionalTrace, TypedLevel, LevelList

#include "../../common/support/RFCommonFunctions.h"
#include "../../common/support/RFSourceFunctions.h"
#include "registers/THCTL.h"  // for THCTL XDB info
#include "testerbus/manager/TesterBusIf.h"


#include "cosmos/cap/area/CapCommunicator.h"


using namespace LTXC;
using namespace Cosmos;
using namespace UDS;
using namespace DCV;
using namespace REDDRAGON;
using namespace RFMUX;
using namespace RFFunctions;
using namespace Plottable;
using namespace LTXC::THCTL::SEG2::THC;  //for TH_MISC

// Initiaize Static properties
RFFunctions::RFDIAGDigitizer* RFMUXBase::pDigitizer = NULL;
RFFunctions::CSVFile* RFMUXBase::pcsvFile = NULL;
RFAutoCalStatusS RFMUXBase::AutoCalLbStatus = RF_AUTOCAL_NUM;  // no status
RFMUX_CAL_OBJECT* RFMUXBase::pRFMUXCalObj;
BoolS RFMUXBase::CalObjStatus = false;
BoolS RFMUXBase::FactoryMode = false;
BoolS RFMUXBase::ExpandedDatalog = false;
BoolS RFMUXBase::ResumeCal = false;
BoolS RFMUXBase::ForceFullCal = true;
BoolS RFMUXBase::DoSerialMeasure = false;
BoolS RFMUXBase::AlwaysSaveCalFile = false;
BoolS RFMUXBase::Enable_HIGH_SNR;
BoolS RFMUXBase::RfmuxTrace = false;
BoolS RFMUXBase::useAlb = true;
BoolS RFMUXBase::RFDumpTrace = false;
BoolS RFMUXBase::TimeTrace = false;
BoolS RFMUXBase::UniqueTestIDPerPort = false;
BoolS RFMUXBase::TaskSetupPassed = true;             // assigned by RFMUXSetupTask TRUE by default - TRUE = Task Setup passed.
BoolS RFMUXBase::ContinueOnCheckSetupFail = false;   // TRUE = Continue Checker Tests on RFMUXCheckSetup fail.
BoolS RFMUXBase::IgnoreHSBCalibrationState = false;
BoolS RFMUXBase::SWGsAreInstalled = false;
BoolS RFMUXBase::ForceExternalSourceCal = false;
BoolS RFMUXBase::PlotExternalSourceCalFactors = false;
BoolS RFMUXBase::PostProcessCalFactors = false;  //Not ready for prime time; failing good H/W

StringS RFMUXBase::UserCalModeString = "FULL";
RFCalibrationScopeS RFMUXBase::UserCalMode = RF_CALIBRATION_FULL_CAL;
StringS RFMUXBase::EngineeringCalModeString = "PARALLEL";
RFEngineeringCalibrationModeS RFMUXBase::EngineeringCalMode = RF_ENG_CAL_PARALLEL;
RFEngineeringCalibrationModeS RFMUXBase::PreviousCalMode = RF_ENG_CAL_PARALLEL;

UnsignedS  RFMUXBase::Override_DownConvertCaptureSize = 0;
FloatS RFMUXBase::Override_DownConvertIfFreq = 0.0;
FloatS RFMUXBase::Override_DownConvertSampleFreq = 0.0;
UnsignedS RFMUXBase::Override_DownConvertNumUtps = 0;
UnsignedS RFMUXBase::Override_DownConvertCapturesPerLoop = 0;
FloatS RFMUXBase::Override_DownConvertLevelSettleTime = 0.0;
BoolS RFMUXBase::DownConvertEnabled = false;

StringS RFMUXBase::TesterNameString = "";
StringS RFMUXBase::Brick1SnRevString = "";
StringS RFMUXBase::Brick2SnRevString = "";
StringS RFMUXBase::SystemIdentificationString = "";
StringS RFMUXBase::SystemIdentificationStringNS = "";
StringS RFMUXBase::TaskGroupStartTimeString = "";
StringS RFMUXBase::SystemIdentificationWithTaskGroupStartTimeString = "";
StringS RFMUXBase::SystemIdentificationWithTaskGroupStartTimeStringNS = "";
StringS RFMUXBase::AutocalPN = "";
StringS RFMUXBase::AutocalSN = "";

ArrayOfFloatS2D RFMUXBase::ScalarSourceVerifyTolerance;
FloatS2D RFMUXBase::ScalarMeasureTolerance;
FloatS2D RFMUXBase::ScalarSourceDlinStep;

BoolS RFMUXBase::IsTesterSimulated = false;
BoolS RFMUXBase::IsDMDx = false;
BoolS RFMUXBase::IsDIGHB = false;
BoolS RFMUXBase::EnableWriteTmpPlotFiles = true;

StringS RFMUXBase::WdspHwType = "WDSPDIG"; 
StringS RFMUXBase::DigHBHwType = "DIGHB"; // FIXME: Need to support "DIGHB_PHX" as well

FloatS RFMUXBase::InitializeDelay = 1.0;    // After RF.Initialize()
FloatS RFMUXBase::ALBNoiseOnOffDelay = 0.200; // After making ALB Noise ON/OFF connections
FloatS RFMUXBase::ALBConnectDelay = 0.100;   // After making ALB port connections
FloatS RFMUXBase::AdjPortDelay = 0.020;      // After making Adjacent Port change
FloatS RFMUXBase::SourceDelay = 0.002; // TODO Temporary  ...0.003;       // Measure After SetSource
FloatS RFMUXBase::ReflectDelay = 0.000050;    // Measure After switching vector port reflection path
FloatS RFMUXBase::DigitizerDelay = 0.02;    // Measure After Digitizer change
FloatS RFMUXBase::FilterDelay = 0.01;       // Measure After IF Filter Path change
FloatS RFMUXBase::NoiseDelay = 0.025;       // Measure After IF Filter Path change
FloatS RFMUXBase::DetectorDelay = 0.05;     // Measure After Detector change
FloatS RFMUXBase::FrequencyDelay = 0.001;    // Measure After Source frequency change
FloatS RFMUXBase::DSADelay = 0.001;          // Measure After RF or IF DSA code change
FloatS RFMUXBase::DigiPotDelay = 0.002;      //0.001  Changed by mcollins 20120503 due to failures on mx4  // Measure After RF PA DigiPot code change
FloatS RFMUXBase::ExtSourceDelay = 0.030;    //0.030;    // Measure After External source level change
FloatS RFMUXBase::ExtFrequencyDelay = 0.010; // Measure After External source frequency change
FloatS RFMUXBase::ExtMeterDelay = 0.005;     // Measure After RF source level change to PowerMeter
FloatS RFMUXBase::AwgDelay = 0.010;          // After Awg change
FloatS RFMUXBase::MaxSourceLevel = 10.0;  //-25.0;     // dB, Maximum Level to be sourced to avoid compression for Cal and Verify
FloatS RFMUXBase::MeasureLevelBelowMax = 3.0; // DSL NOT USED FOR REDDRAGON, EACH CAL HAS ITS OWN    dB, Used by Scalar Measure RF, IF and IFFreq so that ScrRefTable levels are coordinated
FloatS RFMUXBase::IFReferenceRFDiagnosticFrequency = 1e9; // RF frequency used to test IF and IFFreq
FloatS RFMUXBase::IFReferenceRFDiagnosticFrequencyFC10 = 1.2e9; // RF frequency used to test IF and IFFreq
FloatS RFMUXBase::IFReferenceRFDiagnosticFrequencyFC13 = 4.8e9; // RF frequency used to test IF and IFFreq
FloatS RFMUXBase::IFReferenceRFDiagnosticFrequencyFC17 = 400e6; //IF ref frequency for Filter Combo 17

FloatS RFMUXBase::DebugReadDelay = 0.0; // to be overriden by a charparam in Setup Task if used during debug ... delay added after Prepare
FloatS RFMUXBase::SrcRefDigSettleDelay = 0.0; // to be overriden by a charparam in MeasureSrcRefLevels ... 

static double gScaSrcRefTable[REF_NUM_PORTS][REF_NUM_FREQS][REF_NUM_LEVELS]; // 32ports, 10000 freqs(1MHz increment), 8 levels/paths Initialize in TaskGroupSetup
static FloatM1D gScaSrcRefTablenew[REF_NUM_PORTS][REF_NUM_FREQS][REF_NUM_LEVELS]; // 32ports, 10000 freqs(1MHz increment), 8 levels/paths Initialize in TaskGroupSetup

FloatS RFMUXBase::maxGeneratorLevel = 20.0;
FloatS RFMUXBase::minGeneratorLevel = -100;
FloatS RFMUXBase::offGeneratorFrequency = 10e6;
FloatS RFMUXBase::offLOFrequency = 10e6;
FloatS RFMUXBase::minLOLevel = -20.0;
FloatS RFMUXBase::parkVaunixLevel = -39.0;
FloatS RFMUXBase::parkVaunixFreq = 6e9;

float RFMUXBase::SGSKernalVersion = 0.0;

//new Algorithm using 7Mhz diplexer 25Mhz Low pass filter etc
RF_FILTER_TYPE RFMUXBase::NoiseFilterType = RF_FILTER_LOW_PASS;
FloatS RFMUXBase::NoiseFiltervalue = 25e6;
FloatS RFMUXBase::NoiseDiplexerValue = 7e6;
FloatS RFMUXBase::NoiseDigHsbFilter = 21.0e6; //1e9;   //21.0e6;
FloatS RFMUXBase::NoiseSampleRate = 24.576e6;
IntS RFMUXBase::NoiseNumsamples = 4096;
FloatS RFMUXBase::NoiseLOoffset = 4.998e6;
FloatS RFMUXBase::NoiseStartFreq = 3e6;
FloatS RFMUXBase::NoiseStopFreq = 6.996e6;

IntS RFMUXBase::NoiseStartBin = MATH.Round(NoiseStartFreq / (NoiseSampleRate / NoiseNumsamples));
IntS RFMUXBase::NoiseStopBin = MATH.Round(NoiseStopFreq / (NoiseSampleRate / NoiseNumsamples));
IntS RFMUXBase::NoiseLObin = MATH.Round(NoiseLOoffset / (NoiseSampleRate / NoiseNumsamples));
FloatS RFMUXBase::NoiseMeasureTime = 1.1 * NoiseNumsamples / NoiseSampleRate;

FloatM1D RFMUXBase::receiveDSAValue(1, 0.0); //receive DSA value
FloatS RFMUXBase::NoiseIFdsaValue = 0;       //IF DSA value
BoolS RFMUXBase::NoiseGain1 = true;          //RF amplifier 1
BoolS RFMUXBase::NoiseGain2 = true;          //RF amplifier 2
BoolS RFMUXBase::LOLowFrequencyAmp = true;   //LO Low frequency amplifier tru < 3.4GHz

BoolS RFMUXBase::isValidVaunixCaldata = false; // External Source (Vaunix) cal has been run
RFMUXBase::VaunixSrcMap RFMUXBase::VaunixLevelTable; // Stores the Vaunix Calfactors across differents tasks
FloatS1D RFMUXBase::VaunixCalibratedLevels; // Stores calibrated levels for the Vaunix Cal

BoolS RFMUXBase::UseServiceFFF = false;
BoolS RFMUXBase::UseDefaultFFF = false;
BoolS RFMUXBase::UseIncrementalFFF = false;
BoolS RFMUXBase::LastDefaultFFF = false;
BoolS RFMUXBase::LastServiceFFF = false;

StringS1D listOfCommentStrings;
IntS1D listOfTestID;


namespace {
  // List of filter combos to be calibrated for scalar measure - FC1 and FC8/FC9
  RFMUXBase::FilterComboList const digHbFilterCombos = { 0, 7 };  // combo - 1, for DIGHB
  RFMUXBase::FilterComboList const wsdpFilterCombos  = { 0, 8, 9, 12, 16};  // combo - 1, for WDSP
  
  //updated based on whether system is DigHB or WDSP
  RFMUXBase::FilterComboList const *currentFilterCombos(0);
  RFMUXBase::DigParams  const * currentDigParams(0);
   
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
                                          {         7,       0.0,        0,          0.0,          0,           0},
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
                                          {         7,       0.0,        0,          0.0,          0,           0},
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


RFMUXBase::DigParams RFMUXBase::digParams[] 
{
  // hwType     calibrated FCs           srcRef_DigSettings           awgMod_DigSettings          srcVrf_DigSettings                   SourceCalDeltaGain                    SourceCalDeltaDigPot        ParamsToDetermineFC                                                                                          }
  { "WDSPDIG",  wsdpFilterCombos,    srcRefLevelsDigSettings_WDSP,   awgModDigSettings_WDSP,  FCSetupSourceVrf_WDSP,  digSettings_SourceCalDeltaGain_WDSP,  digSettings_SourceCalDeltaDigPot_WDSP,  ParamsToDetermineFC_WDSP },
  { "DIGHB"  ,  digHbFilterCombos,   srcRefLevelsDigSettings_digHB,  awgModDigSettings_digHB, FCSetupSourceVrf_DigHb, digSettings_SourceCalDeltaGain_DigHB, digSettings_SourceCalDeltaDigPot_DigHB, ParamsToDetermineFC_DigHB },
};

// Constructor
RFMUXBase::RFMUXBase()
{
    RFMUX_TRACE("RFMUXBase::RFMUXBase", "ENTER")

    pDatalogger = new UnisonDlog();
    pRFMUXCalObj = (RFMUX_CAL_OBJECT*)RFDIAG.GetCalObject(RF_SYSTEM_RFMUX);
    RFMUXDiagName = "";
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

    RFMUX_TRACE("RFMUXBase::RFMUXBase", "EXIT")
}


//--------------------------------------------------------------------------------------------------------
// Destructor
RFMUXBase::~RFMUXBase()
{
    delete(pDatalogger);
}

//--------------------------------------------------------------------------------------------------------
BoolS RFMUXBase::GetResumeCal()      // get Global Option: OpVar "ResumeCal"
{
    RFMUX_TRACE("RFMUXBase::GetResumeCal ", "ENTER")

    BoolS rtnCalResume = ResumeCal; // initially defined statically as false

    if(!IsSequencerSMCPlus())
    {
        // using Optool
        StringS opvar = "ResumeCal";
        rtnCalResume = GetBoolOpVar(opvar);
    }
    else
    {
        // using SMCPlus for now use RED_DRAGON tab checkbox until PORTEXP tab becomes available in the GUI
        try
        {
            LTXC::Cosmos::CapArea::Pointer capGuiOptionsArea(LTXC::Cosmos::CapArea::rootArea("DCV.GUIOPTIONS.INSTSPEC"));

            //Set instrument name
            string instrName("PORTEXP");//"PORTEXP");
            capGuiOptionsArea->setS("InstName", instrName);

            //Set parameter name
            string ParName = "ResumeCal";
            capGuiOptionsArea->setS("ParamName", ParName);

            // "ResumeCal" parameters type is 'Checkbox'(bool), so use getB()
            bool bValue;
            capGuiOptionsArea->getB("BoolVal", bValue);
            rtnCalResume = bValue;
            RFMUX_TRACE("RFMUX Instrument Specific Global Variable: ResumeCal ", rtnCalResume)
        }
        catch( Cosmos::RuntimeError& err )
        {
            cout << "RFMUX Instrument Specific Global Variable ResumeCal Error:" << endl << err.what() << endl << ", Defaulting to " << rtnCalResume << endl;
        }
        catch( ... )
        {
            cout << "RFMUX Instrument Specific Global Variable ResumeCal Error: Unknown error detected" << ", Defaulting to " << rtnCalResume << endl;
        }
    }

    RFMUX_TRACE("RFMUXBase::GetResumeCal ", "EXIT")
    return( rtnCalResume );
} // GetResumeCal

//--------------------------------------------------------------------------------------------------------
BoolS RFMUXBase::GetForceFullCal()   // get Global Option: OpVar "ForceFullCal"
{

    RFMUX_TRACE("RFMUXBase::GetForceFullCal ", "ENTER")

    BoolS rtnForceFullCal = ForceFullCal; // initially defined statically as true

    if(!IsSequencerSMCPlus())
    {
        // using Optool
        StringS opvar = "IncrementalCal";
        rtnForceFullCal = !GetBoolOpVar(opvar);
    }
    else
    {
        // using SMCPlus for now use RED_DRAGON tab checkbox until PORTEXP tab becomes available in the GUI
        try
        {
            LTXC::Cosmos::CapArea::Pointer capGuiOptionsArea(LTXC::Cosmos::CapArea::rootArea("DCV.GUIOPTIONS.INSTSPEC"));

            //Set instrument name
            string instrName("PORTEXP");//"PORTEXP");
            capGuiOptionsArea->setS("InstName", instrName);

            //Set parameter name
            string ParName = "IncrementalCal";
            capGuiOptionsArea->setS("ParamName", ParName);

            // "Incremental" parameters type is 'Checkbox'(bool), so use getB() - inverse of ForceFullCal
            bool bValue;
            capGuiOptionsArea->getB("BoolVal", bValue);
            rtnForceFullCal = !bValue;
                        
            RFMUX_TRACE("RFMUX Instrument Specific Global Variable: ForceFullCal ", rtnForceFullCal)
        }
        catch( Cosmos::RuntimeError& err )
        {
            cout << "RFMUX Instrument Specific Global Variable ForceFullCal(!IncrementalCal) Error:" << endl << err.what() << endl << ", Defaulting to " << rtnForceFullCal << endl;
        }
        catch( ... )
        {
            cout << "RFMUX Instrument Specific Global Variable ForceFullCal(!IncrementalCal) Error: Unknown error detected" << ", Defaulting to " << rtnForceFullCal << endl;
        }
    }

    RFMUX_TRACE("RFMUXBase::GetForceFullCal ", "EXIT")
    return( rtnForceFullCal );
} // GetForceFullCal

//--------------------------------------------------------------------------------------------------------
BoolS RFMUXBase::GetExpandedDatalog()      // get Global Option:  "ExpandedDatalog"
{
    RFMUX_TRACE("RFMUXBase::GetExpandedDatalog ", "ENTER")

    BoolS rtnExpandedDatalog = ExpandedDatalog; // initially defined statically as false

    if(!IsSequencerSMCPlus())
    {
        // using Optool
        StringS opvar = "ExpandedDatalog";
        rtnExpandedDatalog = GetBoolOpVar(opvar);
    }
    else
    {
        // using SMCPlus for now use RED_DRAGON tab checkbox until PORTEXP tab becomes available in the GUI
        try
        {
            LTXC::Cosmos::CapArea::Pointer capGuiOptionsArea(LTXC::Cosmos::CapArea::rootArea("DCV.GUIOPTIONS.INSTSPEC"));

            //Set instrument name
            string instrName("PORTEXP");//"PORTEXP");
            capGuiOptionsArea->setS("InstName", instrName);

            //Set parameter name
            string ParName = "ExpandedDatalog";
            capGuiOptionsArea->setS("ParamName", ParName);

            // "ExpandedDatalog" parameters type is 'Checkbox'(bool), so use getB()
            bool bValue;
            capGuiOptionsArea->getB("BoolVal", bValue);
            rtnExpandedDatalog = bValue;
            RFMUX_TRACE("RFMUX Instrument Specific Global Variable: ExpandedDatalog ", rtnExpandedDatalog)
        }
        catch( Cosmos::RuntimeError& err )
        {
            cout << "RFMUX Instrument Specific Global Variable ExpandedDatalog Error:" << endl << err.what() << endl << ", Defaulting to " << rtnExpandedDatalog << endl;
        }
        catch( ... )
        {
            cout << "RFMUX Instrument Specific Global Variable ExpandedDatalog Error: Unknown error detected" << ", Defaulting to " << rtnExpandedDatalog << endl;
        }
    }

    RFMUX_TRACE("RFMUXBase::GetExpandedDatalog ", "EXIT")
    return( rtnExpandedDatalog );
} // GetExpandedDatalog

//--------------------------------------------------------------------------------------------------------
BoolS RFMUXBase::GetUseServiceFFF()      // get Global Option:  "UseServiceFFF"
{
    RFMUX_TRACE("RFMUXBase::GetUseServiceFFF ", "ENTER")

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
        // using SMCPlus for now use RED_DRAGON tab checkbox until PORTEXP tab becomes available in the GUI
        try
        {
            LTXC::Cosmos::CapArea::Pointer capGuiOptionsArea(LTXC::Cosmos::CapArea::rootArea("DCV.GUIOPTIONS.INSTSPEC"));

            //Set instrument name
            string instrName("PORTEXP");
            capGuiOptionsArea->setS("InstName", instrName);

            //Set parameter name
            string ParName = "UseServiceFFF";
            capGuiOptionsArea->setS("ParamName", ParName);

            // "UseServiceFFF" parameters type is 'Checkbox'(bool), so use getB()
            bool bValue;
            capGuiOptionsArea->getB("BoolVal", bValue);
            rtnUseServiceFFF = bValue;
            RFMUX_TRACE("RFMUX Instrument Specific Global Variable: UseServiceFFF ", rtnUseServiceFFF)
            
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
            cout << "RFMUX Instrument Specific Global Variable UseServiceFFF Error:" << endl << err.what() << endl << ", Defaulting to " << rtnUseServiceFFF << endl;
        }
        catch( ... )
        {
            cout << "RFMUX Instrument Specific Global Variable UseServiceFFF Error: Unknown error detected" << ", Defaulting to " << rtnUseServiceFFF << endl;
        }
    }
    

    RFMUX_TRACE("RFMUXBase::GetUseServiceFFF ", "EXIT")
    return( rtnUseServiceFFF );
} // GetUseServiceFFF

//--------------------------------------------------------------------------------------------------------
BoolS RFMUXBase::GetUseDefaultFFF()      // get Global Option:  "UseDefaultFFF"
{
    RFMUX_TRACE("RFMUXBase::GetUseDefaultFFF ", "ENTER")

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
        // using SMCPlus for now use RED_DRAGON tab checkbox until PORTEXP tab becomes available in the GUI
        try
        {
            LTXC::Cosmos::CapArea::Pointer capGuiOptionsArea(LTXC::Cosmos::CapArea::rootArea("DCV.GUIOPTIONS.INSTSPEC"));

            //Set instrument name
            string instrName("PORTEXP");//"PORTEXP");
            capGuiOptionsArea->setS("InstName", instrName);

            //Set parameter name
            string ParName = "UseDefaultFFF";
            capGuiOptionsArea->setS("ParamName", ParName);

            // "UseDefaultFFF" parameters type is 'Checkbox'(bool), so use getB()
            bool bValue;
            capGuiOptionsArea->getB("BoolVal", bValue);
            rtnUseDefaultFFF = bValue;
            RFMUX_TRACE("RFMUX Instrument Specific Global Variable: UseDefaultFFF ", rtnUseDefaultFFF)
        }
        catch( Cosmos::RuntimeError& err )
        {
            cout << "RFMUX Instrument Specific Global Variable UseDefaultFFF Error:" << endl << err.what() << endl << ", Defaulting to " << rtnUseDefaultFFF << endl;
        }
        catch( ... )
        {
            cout << "RFMUX Instrument Specific Global Variable UseDefaultFFF Error: Unknown error detected" << ", Defaulting to " << rtnUseDefaultFFF << endl;
        }
    }

    RFMUX_TRACE("RFMUXBase::GetUseDefaultFFF ", "EXIT")
    return( rtnUseDefaultFFF );
} // GetUseDefaultFFF

BoolS RFMUXBase::GetUseIncrementalFFF()      // get Global Option:  "UseServiceFFF"
{
    RFMUX_TRACE("RFMUXBase::GetUseIncrementalFFF ", "ENTER")

    BoolS rtnUseIncrementalFFF = UseIncrementalFFF; // initially defined statically as false

    if(!IsSequencerSMCPlus())
    {
        // using Optool
        StringS opvar = "UseIncrementalFFF";
        rtnUseIncrementalFFF = GetBoolOpVar(opvar);
    }
    else
    {
        // using SMCPlus for now use RED_DRAGON tab checkbox until PORTEXP tab becomes available in the GUI
        try
        {
            LTXC::Cosmos::CapArea::Pointer capGuiOptionsArea(LTXC::Cosmos::CapArea::rootArea("DCV.GUIOPTIONS.INSTSPEC"));

            //Set instrument name
            string instrName("PORTEXP");//"PORTEXP");
            capGuiOptionsArea->setS("InstName", instrName);

            //Set parameter name
            string ParName = "UseIncrementalFFF";
            capGuiOptionsArea->setS("ParamName", ParName);

            // "UseIncrementalFFF" parameters type is 'Checkbox'(bool), so use getB()
            bool bValue;
            capGuiOptionsArea->getB("BoolVal", bValue);
            rtnUseIncrementalFFF = bValue;
            RFMUX_TRACE("RFMUX Instrument Specific Global Variable: UseIncrementalFFF ", rtnUseIncrementalFFF)
            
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
            cout << "RFMUX Instrument Specific Global Variable UseIncrementalFFF Error:" << endl << err.what() << endl << ", Defaulting to " << rtnUseIncrementalFFF << endl;
        }
        catch( ... )
        {
            cout << "RFMUX Instrument Specific Global Variable UseIncrementalFFF Error: Unknown error detected" << ", Defaulting to " << rtnUseIncrementalFFF << endl;
        }
    }
    

    RFMUX_TRACE("RFMUXBase::GetUseIncrementalFFF ", "EXIT")
    return( rtnUseIncrementalFFF );
} // GetUseIncrementalFFF

//--------------------------------------------------------------------------------------------------------
LTXC::Cosmos::BitMask const &RFMUXBase::GetDigSlots(StringS const &hwType)
{
  return RFMUXFunctions::GetDigSlots(hwType);
}

//--------------------------------------------------------------------------------------------------------
RFMUXBase::FilterComboList const &RFMUXBase::GetCalibratedFilterCombos()
{
  if (!currentFilterCombos) {
    bool isFound(false);
    for (auto const &digParam : digParams) {
      if (RFMUXFunctions::GetDigSlots(digParam.hwTypeName).any()) {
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
RFMUXBase::DigParams const &RFMUXBase::GetAllDigParams()
{
  if (!currentDigParams) {
    bool isFound(false);
    for (auto const &digParam : digParams) {
      if (RFMUXFunctions::GetDigSlots(digParam.hwTypeName).any()) {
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
FCDigSettings const &RFMUXBase::GetFilterComboSetups(int filterComboIndex)
{
  int filterComboSize = (sizeof filterCombos)/ (sizeof filterCombos[0]);
  if (filterComboIndex > filterComboSize){
    throw TaskIncompleteException("RFMUXBase::GetFilterComboSetups: Error: Not a valid filter combo index\n"); 
  }
  
  LTXC::Cosmos::BitMask digHbSlots(RFMUXFunctions::GetDigSlots(DigHBHwType));
  LTXC::Cosmos::BitMask wdspSlots(RFMUXFunctions::GetDigSlots(WdspHwType));
  if (digHbSlots.any() && wdspSlots.any()) 
   throw TaskIncompleteException("RFMUXBase::GetFilterComboSetups: Only one DSP DIG instrument type is allowed"); // multiple hwtypes found

  if (digHbSlots.any()) {
    return FCSetupMeasureTasks_DigHb[filterComboIndex];
  }
  else if (wdspSlots.any()) {
    return FCSetupMeasureTasks_WDSP[filterComboIndex];
  }

  throw TaskIncompleteException("RFMUXBase::GetFilterComboSetups: No DSP DIG instrument types found"); 
}

//--------------------------------------------------------------------------------------------------------
void RFMUXBase::GetGlobalOptions()
{
    RFMUX_TRACE("RFMUXBase::GetGlobalOptions ", "ENTER")

    if(using_sim)
    {
        cout << "USING SIMULATION " << endl;

        // Indicate whether the Target value will be datalogged instead of the Actual value ( Get DLogUseTargetInSim SMC+ Datalog Preferences )
        if(RfmuxTrace)
        {
            try
            {
                LTXC::Cosmos::CapArea::Pointer capDatalogArea(LTXC::Cosmos::CapArea::rootArea("DCV.GUIOPTIONS.PREFERENCES"));
                cout << " RFMUXBase CAP created: capDatalogArea = " << capDatalogArea->getAreaName().c_str() << std::endl;
                cout << "RFMUXBase CAP HELP: " << capDatalogArea->help("") << endl;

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
     
    if(UseServiceFFF || UseDefaultFFF || UseIncrementalFFF) ForceFullCal = false;  // must have an existing RFMUXCalibration file in incremental mode
    if(RfmuxTrace || UseServiceFFF || UseDefaultFFF || UseIncrementalFFF)
    {
        cout << "FactoryMode = " << FactoryMode <<  endl;
        cout << "ResumeCal = " << ResumeCal <<  endl;
        cout << "ForceFullCal = " << ForceFullCal <<  endl;
        cout << "ExpandedDatalog = " << ExpandedDatalog <<  endl;
        cout << "UseServiceFFF = " << UseServiceFFF <<  endl;
        cout << "UseDefaultFFF = " << UseDefaultFFF <<  endl;
        cout << "UseIncrementalFFF = " << UseIncrementalFFF <<  endl;
    }

    RFMUX_TRACE("RFMUXBase::GetGlobalOptions ", "EXIT")

} // GetGlobalOptions()

//--------------------------------------------------------------------------------------------------------
void RFMUXBase::ClearScaSrcRefTable()
{
    for( int p = 0; p < REF_NUM_PORTS; p++ ) 
        for( int f = 0; f < REF_NUM_FREQS; f++ ) 
            for( int l = 0; l < REF_NUM_LEVELS; l++ ) 
                gScaSrcRefTable[p][f][l] = 9999.0;

} // ClearScaSrcRefTable

//--------------------------------------------------------------------------------------------------------
void RFMUXBase::ClearScaSrcRefTableNew()
{
    FloatM1D resetval(2, 9999.0);
    for( int p = 0; p < REF_NUM_PORTS; p++ ) 
        for( int f = 0; f < REF_NUM_FREQS; f++ ) 
            for( int l = 0; l < REF_NUM_LEVELS; l++ ) 
                gScaSrcRefTablenew[p][f][l] = resetval;

} // ClearScaSrcRefTable

//--------------------------------------------------------------------------------------------------------
void RFMUXBase::DumpScaSrcRefTable()
{
    StringS fileName = "/tmp/ScaSrcRefTable.txt";
    DumpScaSrcRefTable(fileName);
}

//--------------------------------------------------------------------------------------------------------
void RFMUXBase::DumpScaSrcRefTable(StringS& fileName)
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
void RFMUXBase::SetScaSrcRefTable(unsigned int srcPortNum, unsigned int mHzNum, int levelNum, double refval)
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
void RFMUXBase::SetScaSrcRefTableNew(unsigned int srcPortNum, unsigned int mHzNum, int levelNum, FloatM1D refvalues)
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
double RFMUXBase::GetScaSrcRefTable(unsigned int srcPortNum, unsigned int mHzNum, int levelNum)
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
FloatM1D RFMUXBase::GetScaSrcRefTableNew(unsigned int srcPortNum, unsigned int mHzNum, int levelNum)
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
    //gScaSrcRefTablenew[srcPortIndex][mHzIndex][lvlIndex].Print();
    rtnval = gScaSrcRefTablenew[srcPortIndex][mHzIndex][lvlIndex];

    return( rtnval );
} // GetScaSrcRefTableNew

//--------------------------------------------------------------------------------------------------------
void RFMUXBase::MeasureSrcRefLevels(  FloatS& msrLevelBelowMax, int fcNum, double lockLevel, double lockFreq, bool useDigCorrection, int SelectedFreq, bool doIFRefRFDiagFreqOnly, BoolS FastCal) // TODO SelectedFreq number
{
    RFMUX_TRACE("RFMUXBase::MeasureSrcRefLevels()", "ENTER")
    RFMUX_TRACE("msrLevelBelowMax", msrLevelBelowMax)
    RFMUX_TRACE("lockLevel", lockLevel)
    RFMUX_TRACE("lockFreq", lockFreq)
    RFMUX_TRACE("useDigCorrection", useDigCorrection)
    RFMUX_TRACE("SelectedFreq", SelectedFreq)
    RFMUX_TRACE("doIFRefRFDiagFreqOnly", doIFRefRFDiagFreqOnly)
    RFMUX_TRACE("fcNum", fcNum)
    RFMUX_TRACE("FastCal", FastCal)

    ClearScaSrcRefTable();

    RFMUX_TRACE_COUT << endl << "Executing -> " << GetInternalName() << "::MeasureSrcRefLevels()" << endl;

    // Determine Source Ports and Frequencies from the CalObject
    RFCalPortFreqList* pCalList;
    //RFMUX_TRACE_COUT << "GetPortList(RF_SETUP_MEASURE, RF_AUTOCAL_THRU_10DB, RF_FREQUENCY_LIST_PER_PORT_GROUP, &MapFFFRemoveAbove6GHz);" << endl;
    RFMUX_TRACE_COUT << "GetPortList(RF_SETUP_MEASURE, RF_AUTOCAL_THRU_10DB, RF_FREQUENCY_LIST_PER_PORT_GROUP, &MapFFFRemoveNonRFMUXPorts);" << endl;
    //pCalList = pRFMUXCalObj->GetPortList(RF_MEASURE, RF_AUTOCAL_THRU_10DB, RF_FREQUENCY_LIST_PER_PORT_GROUP, NULL); // TODO: &MapFFFAddBuddies); 
    //pCalList = pRFMUXCalObj->GetPortList(RF_MEASURE, RF_AUTOCAL_THRU_10DB, RF_FREQUENCY_LIST_PER_PORT_GROUP, &MapFFFAddBuddies); 
    pCalList = pRFMUXCalObj->GetPortList(RF_MEASURE, RF_AUTOCAL_THRU_10DB, RF_FREQUENCY_LIST_PER_PORT_GROUP, &RFMUXFunctions::MapFFFRemoveNonRFMUXPorts);
    
    UnsignedS numPinSets = pCalList->size();
    RFMUX_TRACE_COUT << "numPinSets = " << numPinSets <<  endl;
    if(numPinSets < 1) {
        cout << "MeasureSrcRefLevels Cal Port List Has No Ports\n";
        return;
    }

    // Open the AutoCalLoadBoard for use if it is not open
    RFMUX_TRACE_COUT << "AutoCalLbStatus=" << AutoCalLbStatus << endl;
    if( AutoCalLbStatus!=RF_AUTOCAL_OK && IS_TESTER)
        throw TaskIncompleteException( "MeasureSrcRefLevels Auto Cal Loadboard Not Open" );

    // Set RF Hardware to a know default condition
    IF_TESTER ResetMuxesAndPorts();

    //object containing rules to select a filter combo
    const FCParams * filterComboDecision = GetAllDigParams().paramsToDetermineFC;

    // Loop through list of Ports
    RFMUX_TRACE_COUT << "-------------------------------Loop Through the Ports----------------------- " << endl;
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
                RFMUX_TRACE_COUT << "freq not supported by filter combo, removing " << msrFreqsM1D[SITE_1][i] << endl; 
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
            RFMUX_TRACE_COUT << "filter combo has no supported freqs, skipping port " << msrPorts << endl;
            continue;
        }
        
        msrFreqsM1D = validFreqs;
        numFreqs = numValidFreqs;  

        ////////////////////////////////////////////////////////////////////
        // Define Setup
        ////////////////////////////////////////////////////////////////////MeasureSrc
        RFMUX_TRACE_COUT << "---------------- srcPorts=" << srcPorts << "----------------" << "msrPorts=" << msrPorts << endl;

        RF.DefineSetup("ScaSrcRefSetup", srcPorts, RF_SOURCE_CW);
        RF.DefineSetup("ScaSrcRefSetup", msrPorts, RF_MEASURE);
        RF.ResolveSetup("ScaSrcRefSetup");
        if( RFDIAG.GetSetupResolved()==false )      //if valid digitizer
            throw TaskIncompleteException( "MeasureSrcRefLevels Setup is invalid" );
        RF.SelectSetup("ScaSrcRefSetup");

        ////////////////////////////////////////////////////////////////////
        // Determine the Source Ref Levels over Frequency 
        ////////////////////////////////////////////////////////////////////
        RFMUX_TRACE_COUT << endl <<  "*******************Determine the Source Ref Levels over Frequency " << endl;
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


        RFMUX_TRACE_COUT << "numFreqs = " << numFreqs << endl;
        RFMUX_TRACE_COUT << "msrFreqsM1D = " << msrFreqsM1D << endl;
        RFMUX_TRACE_COUT<<"maxSourceLevel=" << maxSourceLevel  << endl;
        RFMUX_TRACE_COUT<<"nomThruLB=" << nomThruLB  << endl;
        RFMUX_TRACE_COUT<<"msrLevelBelowMax=" << msrLevelBelowMax  << endl;
        RFMUX_TRACE_COUT<<"refLevel1=" << refLevel1  << endl;
        RFMUX_TRACE_COUT<<"numScaMsrPaths=" << numScaMsrPaths  << endl;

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

                FloatS Point1BelowMaxMeasLevel_dB(msrLevelBelowMax);
                            if (isIncident)// || path == RF_RCV_PATH_1)
                                Point1BelowMaxMeasLevel_dB = msrLevelBelowMax + 4;
                
                MsrRefLevelsS2D[levelIndex][freqIndex] = NomMsrRefLevelsS2D[levelIndex][freqIndex] - Point1BelowMaxMeasLevel_dB;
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
        RFMUX_TRACE_COUT << endl <<  "*******************Make Power Sensor Readings" << endl;
        FloatM1D srcRefLevel1M1D( numSrcPorts, refLevel1 );
        FloatM1D srcRefLevel2M1D( numSrcPorts, refLevel2 );
        FloatM1D srcRefLevel3M1D( numSrcPorts, refLevel3 );
        ArrayOfFloatM1D scrPwrSensorRdgArrayM1D( numFreqs );
        FloatM1D scrPwrSensorRdgM1D( numSrcPorts );
        FloatM1D simDataM1D( numSrcPorts, refLevel1 );

        IF_TESTER RF.ConnectAutoCalLoadBoard( srcPorts,RF_AUTOCAL_POWER_SENSOR );
        TIME.Wait(ALBConnectDelay); 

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
                maxSourceLevel = MaxSourceLevel;   
                refLevel1 =  maxSourceLevel;
                srcRefLevel1M1D =  refLevel1 ;
                msrPath1 =  RF_RCV_PATH_5;
            }              
                     
            RF.SetSource( srcPorts, srcRefLevel1M1D,freqM1D);
            if (!fIndex) TIME.Wait(ALBConnectDelay); else TIME.Wait( SourceDelay ); // TODO shouldn't need extra delay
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
        TIME.Wait(SourceDelay);
                
        //CSV
        // At this point we have reference source level at the Power Sensor, our NIST standard
        //   From here, the path difference of the AutoCal is the only difference b/w Power Sensor and RX Buddy Port
        //     So we can get a "calibrated" source level that is going into our RX.  What we measure at DIG is then our Measure CF

        ////////////////////////////////////////////////////////////////////
        // Setup for Digitizer Measurements
        ////////////////////////////////////////////////////////////////////
        RFMUX_TRACE_COUT << endl <<  "*******************Setup for Digitizer Measurements" << endl;
        SetDigProperties(pDigitizer, msrPorts, fcNum);
        FloatS samplingWaitS;
        if( useDigCorrection )
        {
            RFMUX_TRACE_COUT << "pDigitizer->SetDigitizer();" << endl;
            pDigitizer->SetDigitizer();
            RFMUX_TRACE_COUT <<  "pDigitizer->Prepare();             pDigitizer->Path = " << pDigitizer->Path << endl;
  
            pDigitizer->Prepare(); 
            pDigitizer->Path = msrPath1;           
            pDigitizer->SetMeasureUser();

            IF_TESTER RF.ConnectAutoCalLoadBoard( srcPorts, msrPorts, RF_AUTOCAL_THRU_10DB); //RF_AUTOCAL_THRU);   
            TIME.Wait( ALBConnectDelay ); 
        }

        ////////////////////////////////////////////////////////////////////
        // Digitizer Correlated Readings
        ////////////////////////////////////////////////////////////////////
        RFMUX_TRACE_COUT << endl <<  "*******************Digitizer Correlated Readings" << endl;
        for( unsigned int fIndex=0 ; fIndex < numFreqs ; fIndex++ )
        {
            RFMUX_TRACE_COUT << "---------------------------fIndex" << fIndex << "---------------------- " << endl;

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
                maxSourceLevel = MaxSourceLevel;   
                refLevel1 =  maxSourceLevel;
                srcRefLevel1M1D =  refLevel1 ;
                msrPath1 =  RF_RCV_PATH_5;
            }



            
            unsigned int mHzNum = (unsigned int)(freqS/1.0e6);
           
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
                StringS optMessage("Level1 Path1 Dig Offset freq="+freqS.GetText());
                IF_TESTER pDigitizer->ReadOverRangeTimeDomainFreqDomain( ExpandedDatalog, ExpandedDatalog, false, optMessage);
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
                optMessage = "Level2 Path1 Dig Correction freq="+freqS.GetText();
                IF_TESTER pDigitizer->ReadOverRangeTimeDomainFreqDomain( ExpandedDatalog, ExpandedDatalog, false, optMessage);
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
                TIME.Wait(FilterDelay);
                DoDebugReadDelay();
                pDigitizer->DumpProperties( ExpandedDatalog);
                digPwrRdgM1D = pDigitizer->ReadPower( (fIndex==0) ? 10*SourceDelay : 1*SourceDelay );
                optMessage = "Level2 Path2 Dig Offset freq="+freqS.GetText();
                IF_TESTER pDigitizer->ReadOverRangeTimeDomainFreqDomain( ExpandedDatalog, ExpandedDatalog, false, optMessage);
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
                optMessage = "Level3 Path2 Dig Correction freq="+freqS.GetText();
                IF_TESTER pDigitizer->ReadOverRangeTimeDomainFreqDomain( ExpandedDatalog, ExpandedDatalog, false, optMessage);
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
                IF_TESTER TIME.Wait(FilterDelay);
                DoDebugReadDelay();
                pDigitizer->DumpProperties( ExpandedDatalog);
                digPwrRdgM1D = pDigitizer->ReadPower( (fIndex==0) ? 10*SourceDelay : 1*SourceDelay );
                optMessage = "Level3 Path3 Dig Offset freq="+freqS.GetText();
                IF_TESTER pDigitizer->ReadOverRangeTimeDomainFreqDomain( ExpandedDatalog, ExpandedDatalog, false, optMessage);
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
            RFMUX_TRACE_COUT << endl <<  "*******************All Level Corrections" << endl;

            FloatS1D vals(numMsrPorts);
            FloatM1D digOffsetM1D;
            RF_RCV_PATH msrPath;

            for( RF_RCV_PATH path = RF_RCV_PATH_1 ; path <= RF_RCV_PATH_8; path=RF_RCV_PATH(path+1) )
            {
                if(FastCal && (path!=RF_RCV_PATH_4)) 
                {
                    RFMUX_TRACE_COUT << "FastCal skipping path" << path << "---------------------- " << endl;
                    continue;
                }
                int lvlIndex =  (int)(RF_RCV_PATH_8) - (int)(path);
                RFMUX_TRACE_COUT << "---------------------------lvlIndex" << lvlIndex << "---------------------- " << endl;

                int levelNum = lvlIndex+1;
                double srcLvl = SrcRefLevelsS2D [lvlIndex][fIndex];
                RFMUX_TRACE_COUT<<" srcLvl = SrcRefLevelsS2D [" << lvlIndex << "][" << fIndex << "]= " << srcLvl << endl;
                FloatM1D srcLevelM1D( numSrcPorts, srcLvl );
                RFMUX_TRACE_COUT<<"srcLevelM1D= " << srcLevelM1D << endl;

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

                    RFMUX_TRACE_COUT<<"msrPath= " << msrPath << endl;
                    RFMUX_TRACE_COUT<<"digOffsetM1D= " << digOffsetM1D << endl;
                } // if( useDigCorrection )


                // Debug Option to all levels with the Power Sensor
                FloatM1D correctedLevelM1D;
                if( useDigCorrection )
                {
                    //RFMUX_TRACE_COUT << "RFDIAG.SetMeasureUser( " << msrPorts << ", " << msrPath << (rfmode==RF_SCALAR ? ", RF_SCALAR," : ", RF_INCIDENT,") << maxMsrLevelM1D << ", " << freqM1D << ", " << nomLOOffsetM1D << ", RF_FILTER_BAND_PASS, filterFreqM1D, diplexFreqM1D);" << endl;
                    //RFDIAG.SetMeasureUser(msrPorts, msrPath, rfmode, maxMsrLevelM1D, freqM1D, nomLOOffsetM1D, RF_FILTER_BAND_PASS, filterFreqM1D, diplexFreqM1D);
 
                    RFMUX_TRACE_COUT<<"RF.SetSource( " << srcPorts << ", " << srcLevelM1D << ", " << freqM1D << ");" << endl;
                    FloatM1D loLevel(1, (IS_SIM) ? -50 : -119.0);
                    RF.SetSource( srcPorts, loLevel, freqM1D); 
 
                    pDigitizer->Path = msrPath;
                    pDigitizer->SetMeasureUser();
                    //IF_TESTER pDigitizer->Prepare();
                    
                    RF.SetSource( srcPorts, srcLevelM1D, freqM1D);
                    
                    RFMUX_TRACE_COUT << "TIME.Wait( " << SourceDelay  << SrcRefDigSettleDelay << " );" << endl;
                    IF_TESTER TIME.Wait( SourceDelay + SrcRefDigSettleDelay );
                    
                    DoDebugReadDelay();

                    pDigitizer->DumpProperties( ExpandedDatalog);
                    digPwrRdgM1D = pDigitizer->ReadPower( (fIndex==0) ? 10*SourceDelay : 1*SourceDelay );
                    StringS optMessage(" correctedLevelM1D at freq="+freqS.GetText()+" for msrPath="+msrPath);
                    IF_TESTER pDigitizer->ReadOverRangeTimeDomainFreqDomain( ExpandedDatalog, ExpandedDatalog, false, optMessage);
                    IF_SIM digPwrRdgM1D = srcLevelM1D;
                    RFMUX_TRACE_COUT << "srcLevelM1D= " << srcLevelM1D  <<"\t RefPath=" <<  msrPath << "\t digPwrRdgM1D="<< digPwrRdgM1D  <<"\t freqM1D="<<freqM1D <<"Hz"<< " UTP Averages=" << pDigitizer->Averages << endl << endl;

                    correctedLevelM1D = digPwrRdgM1D + digOffsetM1D;
                    RFMUX_TRACE_COUT <<" correctedLevelM1D" << correctedLevelM1D << endl << endl;
                }
                else
                {
                    RFMUX_TRACE_COUT<<"RF.SetSource( " << srcPorts << ", " << srcLevelM1D << ", " << freqM1D << ");" << endl;
                    RF.SetSource( srcPorts, srcLevelM1D, freqM1D);
                    IF_TESTER TIME.Wait( SourceDelay );
                    RFMUX_TRACE_COUT << "MeasureAutoCalLoadBoardPower(..) " << endl;
                    IF_TESTER RF.MeasureAutoCalLoadBoardPower( srcPorts , srcLevelM1D, freqM1D, scrPwrSensorRdgM1D, simDataM1D);   //levelS is adjusted to take into account attenuator and fileter in line wit source
                    IF_SIM scrPwrSensorRdgM1D = srcLevelM1D;
                    RFMUX_TRACE_COUT << "srcLevelM1D= " << srcLevelM1D << "\t scrPwrSensorRdgM1D="<< scrPwrSensorRdgM1D  <<"\t freqM1D="<<freqM1D <<"Hz"<<endl << endl;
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
                    int dlogPortNum = GetChanFromPinM( dlogPort ); 
                    if( dlogPortNum<33 || dlogPortNum>64 ) dlogPortNum = 0;
                    unsigned int mHzNum = (unsigned int)(freqS/1.0e6 ); 
                    if( mHzNum>9999 ) mHzNum=9999;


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

                    StringS prefixString =  "CalRFSca SrcReferenceMeasurement ";
                    UnsignedS lvlIndexS = UnsignedS(lvlIndex);
                    UnsignedS fIndexS = UnsignedS(fIndex);

                    dlogComment = prefixString
                                + "L" + (lvlIndexS+1).GetText() + "=" + dlogTargetS.GetText() + StringS("dBm at ") 
                                + "F" + (fIndexS+1).GetText() + "=" + (programmedFreqS/1.0e6).GetText() + StringS("MHz");

                    TaskPass &= RFMUXBase::pDatalogger->DLog( dlogTestID, 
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
//                    TaskPass &= RFMUXBase::pDatalogger->DLog( dlogTestID-1, 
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
                        RFMUXBase::pDatalogger->DLogTestMessage( 0, dlogMessage );
                    }
                    // Save each port
                    //RFMUX_TRACE_COUT << "SetScaSrcRefTable( " << (unsigned int)dlogPortNum << ", " << mHzNum << ", " << (int)srcLvl << ", " << (double)dlogValue << ");" << endl;
                    //SetScaSrcRefTable( (unsigned int)dlogPortNum, mHzNum, (int)srcLvl, (double)dlogValue );
                    RFMUX_TRACE_COUT << "SetScaSrcRefTable( " << (unsigned int)dlogPortNum << ", " << mHzNum << ", " << levelNum << ", " << (double)dlogValue << ");" << endl;
                    SetScaSrcRefTable( (unsigned int)dlogPortNum, mHzNum, levelNum, (double)dlogValue );

                } // for pinIndex

                if( tr_sp->reset_flag != EVs_RUN_MODE ) throw std::exception();


            } // for ( RF_RCV_PATH path 
            
            RFMUXBase::pDatalogger->DLogTestMessage( 0, "" ); // add blank line to dataviewer after each series of freqM1D

        }// for( fIndex


        RF.Terminate( srcPorts );
        IF_TESTER ResetMuxesAndPorts();

        RFMUX_TRACE_COUT << "Next Ports " << endl;

    } // for( RFCalPortFreqList

    // Dump the RefTable for debug analysis
    StringS fileName = "/tmp/SrcRefTable.txt";

    DumpScaSrcRefTable(fileName);

    RFMUX_TRACE_COUT << "RF.DeleteSetup(ScaSrcRefSetup); " << endl;
    RF.DeleteSetup("ScaSrcRefSetup");
    RFMUX_TRACE("RFMUXBase::MeasureSrcRefLevels()", "EXIT")
} // MeasureSrcRefLevels


bool RFMUXBase::isBrickSelected(int brickNum){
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

bool RFMUXBase::isPortSelected(int port)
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
void RFMUXBase::TaskGroupSetup(RFMUX_DIAG_TYPE diagType)                // Hardware setup for Group
{
    // set RFMUXBase::RfmuxTrace to communicate to other tasks that they should display verbose task tracing.
    RfmuxTrace = false;
    if(!GetCharParameter("RfmuxTrace", RfmuxTrace)) cout << "RfmuxTrace CharParam Not Found: Default to  " << RfmuxTrace << endl;
    RFMUX_TRACE("RfmuxTrace",  RfmuxTrace)

    useAlb = true;
    if(!GetCharParameter("useAlb", useAlb)) cout << "useAlb CharParam Not Found: Default to  " << useAlb << endl;
    RFMUX_TRACE("useAlb",  useAlb)

    RFMUX_TRACE("RFMUXBase::TaskGroupSetup()", "ENTER")
    
    RFMUX_TRACE("RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);", "CALL") 
    RFDIAG.SetRFSystem (RF_SYSTEM_REDDRAGON);

    // Digitizer Class instance
    if( pDigitizer==NULL)
    {
        RFMUX_TRACE("pDigitizer = new RFFunctions::RFDIAGDigitizer;", "CALL")
        pDigitizer = new RFFunctions::RFDIAGDigitizer;
    }
    RFMUX_TRACE_VAL( pDigitizer )

    RFMUX_TRACE("RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX);", "CALL") 
    RFDIAG.SetRFSystem (RF_SYSTEM_RFMUX);
            
    // Characterization CSVFile
    if( pcsvFile==NULL)
    {
        RFMUX_TRACE("pcsvFile = new RFFunctions::CSVFile(10);", "CALL")
        pcsvFile = new RFFunctions::CSVFile(10); 
    }
        RFMUX_TRACE_VAL( pcsvFile )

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
    if(RfmuxTrace) cout << "Executing -> " << "RFMUXBase::TaskGroupSetup(" << diagType << ")" << endl;

    
    if(getenv("RFMUX_DCV_VEC_UNIQUE_TESTID_PER_PORT") != NULL)
    {
        UniqueTestIDPerPort = true;  // enables ability to datalog a unique test ID per port when environment variable UNIQUE_TESTID_PER_PORT is defined(csh use setenv, ksh use set of typeset. Undefine in csh using unsetenv or in ksh unset.)
        cout << "UNIQUE_TESTID_PER_PORT is set, UniqueTestIDPerPort = " << UniqueTestIDPerPort  << endl;
    }
    else
    {
        UniqueTestIDPerPort = false;  // enables ability to datalog a unique test ID per port when environment variable UNIQUE_TESTID_PER_PORT is defined(csh use setenv, ksh use set of typeset. Undefine in csh using unsetenv or in ksh unset.)
        if(RfmuxTrace) cout << "UNIQUE_TESTID_PER_PORT is not set, UniqueTestIDPerPort = " << UniqueTestIDPerPort  << endl;
    }

    // set RFMUXBase::IgnoreHSBCalibrationState to communicate to other tasks how they should react to uncalibrated HSB(s).
    IgnoreHSBCalibrationState = false;
    if(!GetCharParameter("IgnoreHSBCalibrationState", IgnoreHSBCalibrationState)) cout << "IgnoreHSBCalibrationState CharParam Not Found: Default to  " << IgnoreHSBCalibrationState << endl;
    if(IgnoreHSBCalibrationState) cout << "IgnoreHSBCalibrationState = " << IgnoreHSBCalibrationState << endl;
    RFMUX_TRACE("IgnoreHSBCalibrationState", IgnoreHSBCalibrationState)

    // set RFMUXBase::RFDumpTrace to communicate to other tasks that they should display verbose RF Dump information tracing.
    RFDumpTrace = false;
    if(!GetCharParameter("RFDumpTrace", RFDumpTrace)) cout << "RFDumpTrace CharParam Not Found: Default to  " << RFDumpTrace << endl;
    if(RFDumpTrace) cout << "RFDumpTrace" << RFDumpTrace << endl;
    RFMUX_TRACE("RFDumpTrace", RFDumpTrace)

    // set RFMUXBase::DebugReadDelay to communicate to other tasks that for debug purposes they should add delay before making readings
    if(!GetCharParameter("DebugReadDelay", DebugReadDelay)) cout << "DebugReadDelay CharParam Not Found: Default to  " << DebugReadDelay << endl;
    if(DebugReadDelay!=0.0) cout << "DebugReadDelay" << DebugReadDelay << endl;
    RFMUX_TRACE("DebugReadDelay", DebugReadDelay)

    // set RFMUXBase::TimeTrace to communicate to other tasks that they should display verbose Time information tracing.
    TimeTrace = false;
    if(!GetCharParameter("TimeTrace", TimeTrace)) cout << "TimeTrace CharParam Not Found: Default to  " << TimeTrace << endl;
    if(TimeTrace) cout << "TimeTrace = " << TimeTrace << endl;
    RFMUX_TRACE("TimeTrace", TimeTrace)
    
    // set RFMUXBase::ForceExternalSourceCal to run the Vaunix cal for every task that requires the Vaunix (rather than run only on first task, and then use the cached values.
    ForceExternalSourceCal = false;
    if(!GetCharParameter("ForceExternalSourceCal", ForceExternalSourceCal)) cout << "ForceExternalSourceCal CharParam Not Found: Default to  " << ForceExternalSourceCal << endl;
    if(ForceExternalSourceCal) cout << "ForceExternalSourceCal = " << ForceExternalSourceCal << endl;
    RFMUX_TRACE("ForceExternalSourceCal", ForceExternalSourceCal)

    // set RFMUXBase::PlotExternalSourceCalFactors to plot Vaunix calfactors 
    PlotExternalSourceCalFactors = false;
    if(!GetCharParameter("PlotExternalSourceCalFactors", PlotExternalSourceCalFactors)) cout << "PlotExternalSourceCalFactors CharParam Not Found: Default to  " << PlotExternalSourceCalFactors << endl;
    if(PlotExternalSourceCalFactors) cout << "PlotExternalSourceCalFactors = " << PlotExternalSourceCalFactors << endl;
    RFMUX_TRACE("PlotExternalSourceCalFactors", PlotExternalSourceCalFactors)

    // Driver trace -- need to put RFDumpTrace after GetCharParameter("RFDumpTrace"
    if(RFDumpTrace) 
        RFDIAG.SetDebug( (RF_DEBUG)(RF_DEBUG_INFO|RF_DEBUG_TRACE|RF_DEBUG_DUMP)  );

    // Set all delays to 0 for simulation
    if(IsTesterSimulated)
    {
        RFMUXBase::InitializeDelay = 0.0;    // After RF.Initialize()
        RFMUXBase::ALBNoiseOnOffDelay = 0.0; // After making ALB Noise ON/OFF connections
        RFMUXBase::ALBConnectDelay = 0.0;   // After making ALB port connections
        RFMUXBase::AdjPortDelay = 0.0;      // After making Adjacent Port change
        RFMUXBase::SourceDelay = 0.0;       // Measure After SetSource
        RFMUXBase::ReflectDelay = 0.0;      // Measure After switching vector port reflection path
        RFMUXBase::DigitizerDelay = 0.0;    // Measure After Digitizer change
        RFMUXBase::FilterDelay = 0.0;       // Measure After IF Filter Path change

        RFMUXBase::NoiseDelay = 0.0;        // Measure After IF Filter Path change

        RFMUXBase::DetectorDelay = 0.0;     // Measure After Detector change
        RFMUXBase::FrequencyDelay = 0.0;    // Measure After Source frequency change
        RFMUXBase::DSADelay = 0.0;          // Measure After RF or IF DSA code change
        RFMUXBase::DigiPotDelay = 0.0;      //0.001  Changed by mcollins 20120503 due to failures on mx4  // Measure After RF PA DigiPot code change
        RFMUXBase::ExtSourceDelay = 0.0;    //0.030;    // Measure After External source level change
        RFMUXBase::ExtFrequencyDelay = 0.0; // Measure After External source frequency change
        RFMUXBase::ExtMeterDelay = 0.0;     // Measure After RF source level change to PowerMeter
        RFMUXBase::AwgDelay = 0.0;          // After Awg change

        RFMUXBase::DebugReadDelay = 0.0;        // when debugging ... delay added after Prepare

        RFMUXBase::NoiseMeasureTime = 0.0;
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
    RFMUX_TRACE("Initializing the RF Subsystem RF_INITIALIZE_FULL", "CALL")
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

        IntS testerBusSlot = 230; //TODO RFDIAG.GetBrickSlot((RF_BRICK)((unsigned int)brickNum));
        //cout << " @@ RFDIAG.GetBrickSlot("<<brickNum<<")="<<testerBusSlot << endl << endl;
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
//        else
//        {
//            Brick2SnRevString = SYSTEMDIAG.ReadSerialNumber(testerBusSlot) + "_" + SYSTEMDIAG.ReadBoardRevision(testerBusSlot);
//            SystemIdentificationString += " " + Brick2SnRevString;
//            SystemIdentificationStringNS += "_" + Brick2SnRevString; // NS = no space
//        }
    } //for(UnsignedS brickNum

    // Current Date & Time as string using the format YYYYMMDD_HHMM  using 24-hour clock
    TaskGroupStartTimeString = GetDateTimeString();
    SystemIdentificationWithTaskGroupStartTimeString = SystemIdentificationString + " " + TaskGroupStartTimeString;
    SystemIdentificationWithTaskGroupStartTimeStringNS = SystemIdentificationStringNS + "_" + TaskGroupStartTimeString;

    RFMUX_TRACE("SystemIdentificationWithTaskGroupStartTimeString",  SystemIdentificationWithTaskGroupStartTimeString)

    // Get Global Options ( sets FactoryMode, ResumeCal, ForceFullCal and ExpandedDatalog properties)
    RFMUX_TRACE("Get Global Options", "CALL")
    GetGlobalOptions();

    // MK for now use RD to work-around some of the RF.DIAG functions missing from PORTMUX driver
    RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
    //dlog the REDDRAGON inventory (sets RFsystem back to RFMUX)
    X_Series_Inventory();

    // Determine if using the Hummingbird Digitizer
    IsDIGHB = RFMUXFunctions::GetDigSlots(DigHBHwType).any();
    RFMUX_TRACE("\tIsDIGHB",  IsDIGHB)

    //check DIGHB Board Version and produce an error if it does not meet requirements
    if (IsDIGHB)
    {
        RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);   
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
    // MK end of RD use to work-around some of the RF.DIAG functions missing from PORTMUX driver
    RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX);
    
    //Turn on REDDRAGON LoadBoard Power
    RFMUX_TRACE("Turning Dut Power On", "CALLS")
    PinM DutPowerPin;
    DutPowerPin = "Slot0_P48V_1"; // required for GAB, it was "SDUP48V1";
    if (DutPowerPin.Valid())  SYS.EnableDUTPower(DutPowerPin);
    DutPowerPin = "Slot0_P15V_1"; // required for GAB, was "SDUP15V1";
    if (DutPowerPin.Valid())  SYS.EnableDUTPower(DutPowerPin); 
    DutPowerPin = "Slot0_P5V_1"; // required for GAB, was "SDUP5V1";
    if(DutPowerPin.Valid())
    {
        SYS.EnableDUTPower(DutPowerPin);
        cout << "Waiting for Autocal LoadBoard Power up(10 seconds)....." << endl;
        if(!using_sim) TIME.Wait(10.0);
    }

    // Open the AutoCalLoadBoard and interact with the Operator to install
    RFMUX_TRACE("opening Autocal LB", "CALL")
    if( !using_sim) RFMUXBase::AutoCalLbStatus = RF.OpenAutoCalLoadBoard();
    RFMUX_TRACE("Autocal LB Status",  RFMUXBase::AutoCalLbStatus)


    if( !using_sim && RFMUXBase::AutoCalLbStatus == RF_AUTOCAL_OK )
    {
        //RFMUX_TRACE("SetAutoCalLoadBoardExternalSourceOff", "CALLS")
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
        {   // MK when real RFMUX HW is available need to check for 974-2030-21   
            if (pn != "979-1311" && pn != "979-1365" && pn != "979-2030")
            {
                cout << endl;
                cout << "--------------------------------------------------------------------------" << endl;
                cout << "ERROR: AutoCal Loadboard found is not the required version for Reddragon!" << endl << endl << endl;
                cout << "Expected: 979-1311-20 or -21 (XSeries) or 979-1365-20 or -21 (DMDx)" << endl;
                cout << "   Found: " << pn << "-" << std::setw(2) << eeprom.Variation << endl << endl << endl;
                cout << "RFMUX DCV cannot be run with this loadboard. Skipping all tasks." << endl;
                cout << "--------------------------------------------------------------------------" << endl << endl << endl;
                TaskSetupPassed = false;
                TaskPass = false;
                
                throw TaskIncompleteException("Autocal being used is not the required version for Red Dragon");
                
            }
            else
            {
                //we have the right autocal part number, check variation, RFMUX must have at least -21       
                if (variation < 20) // <21
                {
                
                    cout << endl;
                    cout << "--------------------------------------------------------------------------" << endl;
                    cout << "ERROR: AutoCal Loadboard found is not the minimum required variation for Reddragon!" << endl << endl << endl;
                    cout << "       Part Number: " << pn << "-" << std::setw(2) << eeprom.Variation << endl;
                    cout << "Expected Variation: 20 or higher" << endl;
                    cout << "   Variation Found: " << std::setw(2) << variation << endl << endl << endl;
                    cout << "RFMUX DCV cannot be run with this loadboard. Skipping all tasks." << endl;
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

    StringS scaSrc2Tone = "ScaSrc2ToneTol";

    // Do the Diag Specific operations
    switch( diagType )
    {
    case RFMUX_DIAG_TYPE_CAL:
        RFMUXDiagName = "RFMUXCal";   // TODO: create an SPR to request ability to Get from Group Name
        RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL);
        CalPass = true; // initialize static variable &= with TaskPassed in DCVBase

        ContinueOnCheckSetupFail = false;

        // set the RFMUXBase::DoGroupSerialMeasure to communicate to the other tasks that they all should perform serial or parallel measurements
        RFMUXBase::DoSerialMeasure = false;
        if(!GetCharParameter("DoSerialMeasure", DoSerialMeasure)) cout << "Internal Error: Characaterization Parameter DoSerialMeasure not found, defaulting to " << DoSerialMeasure << endl;
        if(UseServiceFFF || UseDefaultFFF || UseIncrementalFFF) DoSerialMeasure = true; // this will make it easier for manufactring and service when trouble shooting
        if(DoSerialMeasure != false) cout << "DoSerialMeasure = " << DoSerialMeasure <<  endl;

        RFMUXBase::AlwaysSaveCalFile = false;
        if(!GetCharParameter("AlwaysSaveCalFile", AlwaysSaveCalFile)) cout << "Internal Error: Characaterization Parameter AlwaysSaveCalFile not found, defaulting to " << AlwaysSaveCalFile << endl;
        if(AlwaysSaveCalFile != false) cout << "AlwaysSaveCalFile = " << AlwaysSaveCalFile <<  endl;

        //---------------------------------------------
        // Override Down Converter properties for debug
        //---------------------------------------------
        RFMUXBase::Override_DownConvertCaptureSize = 0;
        if(!GetCharParameter("Override_DownConvertCaptureSize", Override_DownConvertCaptureSize)) cout << "Internal Error: Characaterization Parameter Override_DownConvertCaptureSize not found, defaulting to " << Override_DownConvertCaptureSize << endl;
        if(Override_DownConvertCaptureSize != 0) cout << "Override_DownConvertCaptureSize = " << Override_DownConvertCaptureSize <<  endl;

        RFMUXBase::Override_DownConvertIfFreq = 0.0;
        if(!GetCharParameter("Override_DownConvertIfFreq", Override_DownConvertIfFreq)) cout << "Internal Error: Characaterization Parameter Override_DownConvertIfFreq not found, defaulting to " << Override_DownConvertIfFreq << endl;
        if(Override_DownConvertIfFreq != 0.0) cout << "Override_DownConvertIfFreq = " << Override_DownConvertIfFreq <<  endl;

        RFMUXBase::Override_DownConvertSampleFreq = 0.0;
        if(!GetCharParameter("Override_DownConvertSampleFreq", Override_DownConvertSampleFreq)) cout << "Internal Error: Characaterization Parameter Override_DownConvertSampleFreq not found, defaulting to " << Override_DownConvertSampleFreq << endl;
        if(Override_DownConvertSampleFreq != 0.0) cout << "Override_DownConvertSampleFreq = " << Override_DownConvertSampleFreq <<  endl;

        RFMUXBase::Override_DownConvertNumUtps = 0;
        if(!GetCharParameter("Override_DownConvertNumUtps", Override_DownConvertNumUtps)) cout << "Internal Error: Characaterization Parameter Override_DownConvertNumUtps not found, defaulting to " << Override_DownConvertNumUtps << endl;
        if(Override_DownConvertNumUtps != 0) cout << "Override_DownConvertNumUtps = " << Override_DownConvertNumUtps <<  endl;

        RFMUXBase::Override_DownConvertCapturesPerLoop = 0;
        if(!GetCharParameter("Override_DownConvertCapturesPerLoop", Override_DownConvertCapturesPerLoop)) cout << "Internal Error: Characaterization Parameter Override_DownConvertCapturesPerLoop not found, defaulting to " << Override_DownConvertCapturesPerLoop << endl;
        if(Override_DownConvertCapturesPerLoop != 0) cout << "Override_DownConvertCapturesPerLoop = " << Override_DownConvertCapturesPerLoop <<  endl;

        RFMUXBase::Override_DownConvertLevelSettleTime = 0.0;
        if(!GetCharParameter("Override_DownConvertLevelSettleTime", Override_DownConvertLevelSettleTime)) cout << "Internal Error: Characaterization Parameter Override_DownConvertLevelSettleTime not found, defaulting to " << Override_DownConvertCapturesPerLoop << endl;
        if(Override_DownConvertLevelSettleTime != 0) cout << "Override_DownConvertLevelSettleTime = " << Override_DownConvertLevelSettleTime <<  endl;

        RFMUXBase::DownConvertEnabled = false;
        if(!GetCharParameter("DownConvertEnabled", DownConvertEnabled)) cout << "DownConvertEnabled CharParam Not Found: Default to  " << DownConvertEnabled << endl;
        //if(DownConvertEnabled != true) 
        cout << "DownConvertEnabled = " << DownConvertEnabled <<  endl;

        //---------------------------------------------
        // Warning for incremental / smart calibration, if Installed v/s Calibration board/serial numbers does not match
        //---------------------------------------------
        if ((RFMUXBase::ForceFullCal == false) && (CompareCalBoardsToInstalledBoards() == false)) {
            UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Incremental calibration is selected for RedDragon, while mismatch is detected between the last calibrated boards and currently installed boards. Refer to DataViewer for details of mismatch detected. Beware of risks associated with incremental calibration under such conditions. Continuing with incremental calibration.");
        }

        // Configure and set UserCalMode based on ResumeCal, ForceFullCal and DoSerialMeasure properties by diagType
        CalObjStatus = ConfigureCalObject(diagType);

        //add extra records for Autocal PN and SN to be stored in the calfile binary
        pRFMUXCalObj->addExtraRecord("Autocal PN", (std::string)RFMUXBase::AutocalPN);
        pRFMUXCalObj->addExtraRecord("Autocal SN", (std::string)RFMUXBase::AutocalSN);

        //Add the inventory to the cal file.
        UpdateCalfileSNs();

        RFMUX_TRACE("CalObjStatus",  CalObjStatus)
        break;

    case RFMUX_DIAG_TYPE_CHECK:
        RFMUXDiagName = "RFMUXCheck";
        RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL);

        // set RFMUXBase::ContinueOnCheckSetupFail to communicate to other checker tasks that they should Enable Checker Tests that do not require AutoCalLB.
        ContinueOnCheckSetupFail = false;
        if(!GetCharParameter("ContinueOnCheckSetupFail", ContinueOnCheckSetupFail)) cout << "ContinueOnCheckSetupFail CharParam Not Found: Default to  " << ContinueOnCheckSetupFail << endl;
        if(ContinueOnCheckSetupFail != false) cout << "ContinueOnCheckSetupFail = " << ContinueOnCheckSetupFail <<  endl;
        break;

    case RFMUX_DIAG_TYPE_VERIFY:
        RFMUXDiagName = "RFMUXVerfiy";
        RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_NONE); // turn off the use of nominal cal factors

        ContinueOnCheckSetupFail = false;

        // set the RFMUXBase::DoGroupSerialMeasure to communicate to the other tasks that they all should perform serial or parallel measurements
        RFMUXBase::DoSerialMeasure = false;
        if(!GetCharParameter("DoSerialMeasure", DoSerialMeasure)) cout << "DoSerialMeasure CharParam Not Found: Default to  " << DoSerialMeasure << endl;
        if(UseServiceFFF || UseDefaultFFF || UseIncrementalFFF) DoSerialMeasure = true;  // this will make it easier for manufactring and service when trouble shooting
        if(DoSerialMeasure != false) cout << "DoSerialMeasure = " << DoSerialMeasure <<  endl;


        if(!GetCharParameter("Enable_HIGH_SNR", Enable_HIGH_SNR)) cout << "Internal Error: Characaterization Parameter Enable_HIGH_SNR not found, defaulting to " << Enable_HIGH_SNR << endl;
        if(Enable_HIGH_SNR != false) cout << "Enable_HIGH_SNR = " << Enable_HIGH_SNR <<  endl;







        // Configure and set UserCalMode based on ResumeCal, ForceFullCal and DoSerialMeasure properties by diagType
        CalObjStatus = ConfigureCalObject(diagType);
        RFMUX_TRACE("CalObjStatus",  CalObjStatus)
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

        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_600M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_10_7] = GetTolerance("ScaSrcCwTol_1000MHz_10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_600M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_7_4] = GetTolerance("ScaSrcCwTol_1000MHz_7dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_600M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_4_0] = GetTolerance("ScaSrcCwTol_1000MHz_4dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_600M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_0_M10] = GetTolerance("ScaSrcCwTol_1000MHz_0dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_600M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M10_M20] = GetTolerance("ScaSrcCwTol_1000MHz_M10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_600M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M20_M40] = GetTolerance("ScaSrcCwTol_1000MHz_M20dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_600M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M40_M60] = GetTolerance("ScaSrcCwTol_1000MHz_M40dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_600M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M60_M80] = GetTolerance("ScaSrcCwTol_1000MHz_M60dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_600M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M80_M100] = GetTolerance("ScaSrcCwTol_1000MHz_M80dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_600M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M100] = GetTolerance("ScaSrcCwTol_1000MHz_M100dBm");

        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_SOURCE_VERIFY_LEVEL_10_7] = GetTolerance("ScaSrcCwTol_3000MHz_10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_SOURCE_VERIFY_LEVEL_7_4] = GetTolerance("ScaSrcCwTol_3000MHz_7dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_SOURCE_VERIFY_LEVEL_4_0] = GetTolerance("ScaSrcCwTol_3000MHz_4dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_SOURCE_VERIFY_LEVEL_0_M10] = GetTolerance("ScaSrcCwTol_3000MHz_0dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M10_M20] = GetTolerance("ScaSrcCwTol_3000MHz_M10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M20_M40] = GetTolerance("ScaSrcCwTol_3000MHz_M20dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M40_M60] = GetTolerance("ScaSrcCwTol_3000MHz_M40dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M60_M80] = GetTolerance("ScaSrcCwTol_3000MHz_M60dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M80_M100] = GetTolerance("ScaSrcCwTol_3000MHz_M80dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M100] = GetTolerance("ScaSrcCwTol_3000MHz_M100dBm");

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

        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_5500M_6G][RF_SCALAR_SOURCE_VERIFY_LEVEL_10_7] = GetTolerance("ScaSrcCwTol_6000MHz_10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_5500M_6G][RF_SCALAR_SOURCE_VERIFY_LEVEL_7_4] = GetTolerance("ScaSrcCwTol_6000MHz_7dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_5500M_6G][RF_SCALAR_SOURCE_VERIFY_LEVEL_4_0] = GetTolerance("ScaSrcCwTol_6000MHz_4dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_5500M_6G][RF_SCALAR_SOURCE_VERIFY_LEVEL_0_M10] = GetTolerance("ScaSrcCwTol_6000MHz_0dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_5500M_6G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M10_M20] = GetTolerance("ScaSrcCwTol_6000MHz_M10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_5500M_6G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M20_M40] = GetTolerance("ScaSrcCwTol_6000MHz_M20dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_5500M_6G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M40_M60] = GetTolerance("ScaSrcCwTol_6000MHz_M40dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_5500M_6G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M60_M80] = GetTolerance("ScaSrcCwTol_6000MHz_M60dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_5500M_6G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M80_M100] = GetTolerance("ScaSrcCwTol_6000MHz_M80dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_5500M_6G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M100] = GetTolerance("ScaSrcCwTol_6000MHz_M100dBm");

        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_6G_8500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_10_7] = GetTolerance("ScaSrcCwTol_8500MHz_10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_6G_8500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_7_4] = GetTolerance("ScaSrcCwTol_8500MHz_7dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_6G_8500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_4_0] = GetTolerance("ScaSrcCwTol_8500MHz_4dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_6G_8500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_0_M10] = GetTolerance("ScaSrcCwTol_8500MHz_0dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_6G_8500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M10_M20] = GetTolerance("ScaSrcCwTol_8500MHz_M10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_6G_8500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M20_M40] = GetTolerance("ScaSrcCwTol_8500MHz_M20dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_6G_8500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M40_M60] = GetTolerance("ScaSrcCwTol_8500MHz_M40dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_6G_8500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M60_M80] = GetTolerance("ScaSrcCwTol_8500MHz_M60dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_6G_8500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M80_M100] = GetTolerance("ScaSrcCwTol_8500MHz_M80dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_6G_8500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M100] = GetTolerance("ScaSrcCwTol_8500MHz_M100dBm");

        // get source 2TONE limits
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_100M][RF_SCALAR_SOURCE_VERIFY_LEVEL_10_7] = GetTolerance(scaSrc2Tone + "_100MHz_10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_100M][RF_SCALAR_SOURCE_VERIFY_LEVEL_7_4] = GetTolerance(scaSrc2Tone + "_100MHz_7dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_100M][RF_SCALAR_SOURCE_VERIFY_LEVEL_4_0] = GetTolerance(scaSrc2Tone + "_100MHz_4dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_100M][RF_SCALAR_SOURCE_VERIFY_LEVEL_0_M10] = GetTolerance(scaSrc2Tone + "_100MHz_0dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_100M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M10_M20] = GetTolerance(scaSrc2Tone + "_100MHz_M10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_100M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M20_M40] = GetTolerance(scaSrc2Tone + "_100MHz_M20dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_100M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M40_M60] = GetTolerance(scaSrc2Tone + "_100MHz_M40dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_100M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M60_M80] = GetTolerance(scaSrc2Tone + "_100MHz_M60dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_100M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M80_M100] = GetTolerance(scaSrc2Tone + "_100MHz_M80dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_100M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M100] = GetTolerance(scaSrc2Tone + "_100MHz_M100dBm");
        
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_100M_300M][RF_SCALAR_SOURCE_VERIFY_LEVEL_10_7] = GetTolerance(scaSrc2Tone + "_300MHz_10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_100M_300M][RF_SCALAR_SOURCE_VERIFY_LEVEL_7_4] = GetTolerance(scaSrc2Tone + "_300MHz_7dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_100M_300M][RF_SCALAR_SOURCE_VERIFY_LEVEL_4_0] = GetTolerance(scaSrc2Tone + "_300MHz_4dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_100M_300M][RF_SCALAR_SOURCE_VERIFY_LEVEL_0_M10] = GetTolerance(scaSrc2Tone + "_300MHz_0dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_100M_300M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M10_M20] = GetTolerance(scaSrc2Tone + "_300MHz_M10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_100M_300M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M20_M40] = GetTolerance(scaSrc2Tone + "_300MHz_M20dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_100M_300M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M40_M60] = GetTolerance(scaSrc2Tone + "_300MHz_M40dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_100M_300M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M60_M80] = GetTolerance(scaSrc2Tone + "_300MHz_M60dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_100M_300M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M80_M100] = GetTolerance(scaSrc2Tone + "_300MHz_M80dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_100M_300M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M100] = GetTolerance(scaSrc2Tone + "_300MHz_M100dBm");

        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_300M_600M][RF_SCALAR_SOURCE_VERIFY_LEVEL_10_7] = GetTolerance(scaSrc2Tone + "_600MHz_10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_300M_600M][RF_SCALAR_SOURCE_VERIFY_LEVEL_7_4] = GetTolerance(scaSrc2Tone + "_600MHz_7dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_300M_600M][RF_SCALAR_SOURCE_VERIFY_LEVEL_4_0] = GetTolerance(scaSrc2Tone + "_600MHz_4dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_300M_600M][RF_SCALAR_SOURCE_VERIFY_LEVEL_0_M10] = GetTolerance(scaSrc2Tone + "_600MHz_0dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_300M_600M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M10_M20] = GetTolerance(scaSrc2Tone + "_600MHz_M10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_300M_600M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M20_M40] = GetTolerance(scaSrc2Tone + "_600MHz_M20dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_300M_600M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M40_M60] = GetTolerance(scaSrc2Tone + "_600MHz_M40dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_300M_600M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M60_M80] = GetTolerance(scaSrc2Tone + "_600MHz_M60dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_300M_600M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M80_M100] = GetTolerance(scaSrc2Tone + "_600MHz_M80dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_300M_600M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M100] = GetTolerance(scaSrc2Tone + "_600MHz_M100dBm");

        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_600M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_10_7] = GetTolerance(scaSrc2Tone + "_1GHz_10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_600M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_7_4] = GetTolerance(scaSrc2Tone + "_1GHz_7dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_600M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_4_0] = GetTolerance(scaSrc2Tone + "_1GHz_4dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_600M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_0_M10] = GetTolerance(scaSrc2Tone + "_1GHz_0dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_600M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M10_M20] = GetTolerance(scaSrc2Tone + "_1GHz_M10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_600M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M20_M40] = GetTolerance(scaSrc2Tone + "_1GHz_M20dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_600M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M40_M60] = GetTolerance(scaSrc2Tone + "_1GHz_M40dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_600M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M60_M80] = GetTolerance(scaSrc2Tone + "_1GHz_M60dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_600M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M80_M100] = GetTolerance(scaSrc2Tone + "_1GHz_M80dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_600M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M100] = GetTolerance(scaSrc2Tone + "_1GHz_M100dBm");

        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_SOURCE_VERIFY_LEVEL_10_7] = GetTolerance(scaSrc2Tone + "_3GHz_10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_SOURCE_VERIFY_LEVEL_7_4] = GetTolerance(scaSrc2Tone + "_3GHz_7dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_SOURCE_VERIFY_LEVEL_4_0] = GetTolerance(scaSrc2Tone + "_3GHz_4dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_SOURCE_VERIFY_LEVEL_0_M10] = GetTolerance(scaSrc2Tone + "_3GHz_0dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M10_M20] = GetTolerance(scaSrc2Tone + "_3GHz_M10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M20_M40] = GetTolerance(scaSrc2Tone + "_3GHz_M20dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M40_M60] = GetTolerance(scaSrc2Tone + "_3GHz_M40dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M60_M80] = GetTolerance(scaSrc2Tone + "_3GHz_M60dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M80_M100] = GetTolerance(scaSrc2Tone + "_3GHz_M80dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M100] = GetTolerance(scaSrc2Tone + "_3GHz_M100dBm");

        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_3G_4200M][RF_SCALAR_SOURCE_VERIFY_LEVEL_10_7] = GetTolerance(scaSrc2Tone + "_4200MHz_10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_3G_4200M][RF_SCALAR_SOURCE_VERIFY_LEVEL_7_4] = GetTolerance(scaSrc2Tone + "_4200MHz_7dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_3G_4200M][RF_SCALAR_SOURCE_VERIFY_LEVEL_4_0] = GetTolerance(scaSrc2Tone + "_4200MHz_4dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_3G_4200M][RF_SCALAR_SOURCE_VERIFY_LEVEL_0_M10] = GetTolerance(scaSrc2Tone + "_4200MHz_0dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_3G_4200M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M10_M20] = GetTolerance(scaSrc2Tone + "_4200MHz_M10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_3G_4200M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M20_M40] = GetTolerance(scaSrc2Tone + "_4200MHz_M20dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_3G_4200M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M40_M60] = GetTolerance(scaSrc2Tone + "_4200MHz_M40dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_3G_4200M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M60_M80] = GetTolerance(scaSrc2Tone + "_4200MHz_M60dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_3G_4200M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M80_M100] = GetTolerance(scaSrc2Tone + "_4200MHz_M80dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_3G_4200M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M100] = GetTolerance(scaSrc2Tone + "_4200MHz_M100dBm");

        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_4200M_5500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_10_7] = GetTolerance(scaSrc2Tone + "_5500MHz_10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_4200M_5500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_7_4] = GetTolerance(scaSrc2Tone + "_5500MHz_7dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_4200M_5500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_4_0] = GetTolerance(scaSrc2Tone + "_5500MHz_4dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_4200M_5500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_0_M10] = GetTolerance(scaSrc2Tone + "_5500MHz_0dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_4200M_5500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M10_M20] = GetTolerance(scaSrc2Tone + "_5500MHz_M10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_4200M_5500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M20_M40] = GetTolerance(scaSrc2Tone + "_5500MHz_M20dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_4200M_5500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M40_M60] = GetTolerance(scaSrc2Tone + "_5500MHz_M40dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_4200M_5500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M60_M80] = GetTolerance(scaSrc2Tone + "_5500MHz_M60dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_4200M_5500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M80_M100] = GetTolerance(scaSrc2Tone + "_5500MHz_M80dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_4200M_5500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M100] = GetTolerance(scaSrc2Tone + "_5500MHz_M100dBm");

        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_5500M_6G][RF_SCALAR_SOURCE_VERIFY_LEVEL_10_7] = GetTolerance(scaSrc2Tone + "_6GHz_10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_5500M_6G][RF_SCALAR_SOURCE_VERIFY_LEVEL_7_4] = GetTolerance(scaSrc2Tone + "_6GHz_7dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_5500M_6G][RF_SCALAR_SOURCE_VERIFY_LEVEL_4_0] = GetTolerance(scaSrc2Tone + "_6GHz_4dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_5500M_6G][RF_SCALAR_SOURCE_VERIFY_LEVEL_0_M10] = GetTolerance(scaSrc2Tone + "_6GHz_0dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_5500M_6G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M10_M20] = GetTolerance(scaSrc2Tone + "_6GHz_M10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_5500M_6G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M20_M40] = GetTolerance(scaSrc2Tone + "_6GHz_M20dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_5500M_6G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M40_M60] = GetTolerance(scaSrc2Tone + "_6GHz_M40dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_5500M_6G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M60_M80] = GetTolerance(scaSrc2Tone + "_6GHz_M60dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_5500M_6G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M80_M100] = GetTolerance(scaSrc2Tone + "_6GHz_M80dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_5500M_6G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M100] = GetTolerance(scaSrc2Tone + "_6GHz_M100dBm");

        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_6G_8500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_10_7] = GetTolerance(scaSrc2Tone + "_8GHz_10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_6G_8500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_7_4] = GetTolerance(scaSrc2Tone + "_8GHz_7dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_6G_8500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_4_0] = GetTolerance(scaSrc2Tone + "_8GHz_4dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_6G_8500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_0_M10] = GetTolerance(scaSrc2Tone + "_8GHz_0dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_6G_8500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M10_M20] = GetTolerance(scaSrc2Tone + "_8GHz_M10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_6G_8500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M20_M40] = GetTolerance(scaSrc2Tone + "_8GHz_M20dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_6G_8500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M40_M60] = GetTolerance(scaSrc2Tone + "_8GHz_M40dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_6G_8500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M60_M80] = GetTolerance(scaSrc2Tone + "_8GHz_M60dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_6G_8500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M80_M100] = GetTolerance(scaSrc2Tone + "_8GHz_M80dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_6G_8500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M100] = GetTolerance(scaSrc2Tone + "_8GHz_M100dBm");

        // get source CW splitmode limits
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_100M][RF_SCALAR_SOURCE_VERIFY_LEVEL_10_7] = GetTolerance("ScaSrcSplit_100MHz_10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_100M][RF_SCALAR_SOURCE_VERIFY_LEVEL_7_4] = GetTolerance("ScaSrcSplit_100MHz_7dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_100M][RF_SCALAR_SOURCE_VERIFY_LEVEL_4_0] = GetTolerance("ScaSrcSplit_100MHz_4dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_100M][RF_SCALAR_SOURCE_VERIFY_LEVEL_0_M10] = GetTolerance("ScaSrcSplit_100MHz_0dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_100M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M10_M20] = GetTolerance("ScaSrcSplit_100MHz_M10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_100M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M20_M40] = GetTolerance("ScaSrcSplit_100MHz_M20dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_100M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M40_M60] = GetTolerance("ScaSrcSplit_100MHz_M40dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_100M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M60_M80] = GetTolerance("ScaSrcSplit_100MHz_M60dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_100M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M80_M100] = GetTolerance("ScaSrcSplit_100MHz_M80dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_100M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M100] = GetTolerance("ScaSrcSplit_100MHz_M100dBm");
        
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_100M_300M][RF_SCALAR_SOURCE_VERIFY_LEVEL_10_7] = GetTolerance("ScaSrcSplit_300MHz_10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_100M_300M][RF_SCALAR_SOURCE_VERIFY_LEVEL_7_4] = GetTolerance("ScaSrcSplit_300MHz_7dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_100M_300M][RF_SCALAR_SOURCE_VERIFY_LEVEL_4_0] = GetTolerance("ScaSrcSplit_300MHz_4dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_100M_300M][RF_SCALAR_SOURCE_VERIFY_LEVEL_0_M10] = GetTolerance("ScaSrcSplit_300MHz_0dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_100M_300M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M10_M20] = GetTolerance("ScaSrcSplit_300MHz_M10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_100M_300M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M20_M40] = GetTolerance("ScaSrcSplit_300MHz_M20dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_100M_300M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M40_M60] = GetTolerance("ScaSrcSplit_300MHz_M40dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_100M_300M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M60_M80] = GetTolerance("ScaSrcSplit_300MHz_M60dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_100M_300M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M80_M100] = GetTolerance("ScaSrcSplit_300MHz_M80dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_100M_300M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M100] = GetTolerance("ScaSrcSplit_300MHz_M100dBm");

        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_300M_600M][RF_SCALAR_SOURCE_VERIFY_LEVEL_10_7] = GetTolerance("ScaSrcSplit_600MHz_10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_300M_600M][RF_SCALAR_SOURCE_VERIFY_LEVEL_7_4] = GetTolerance("ScaSrcSplit_600MHz_7dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_300M_600M][RF_SCALAR_SOURCE_VERIFY_LEVEL_4_0] = GetTolerance("ScaSrcSplit_600MHz_4dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_300M_600M][RF_SCALAR_SOURCE_VERIFY_LEVEL_0_M10] = GetTolerance("ScaSrcSplit_600MHz_0dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_300M_600M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M10_M20] = GetTolerance("ScaSrcSplit_600MHz_M10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_300M_600M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M20_M40] = GetTolerance("ScaSrcSplit_600MHz_M20dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_300M_600M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M40_M60] = GetTolerance("ScaSrcSplit_600MHz_M40dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_300M_600M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M60_M80] = GetTolerance("ScaSrcSplit_600MHz_M60dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_300M_600M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M80_M100] = GetTolerance("ScaSrcSplit_600MHz_M80dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_300M_600M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M100] = GetTolerance("ScaSrcSplit_600MHz_M100dBm");

        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_600M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_10_7] = GetTolerance("ScaSrcSplit_1000MHz_10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_600M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_7_4] = GetTolerance("ScaSrcSplit_1000MHz_7dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_600M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_4_0] = GetTolerance("ScaSrcSplit_1000MHz_4dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_600M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_0_M10] = GetTolerance("ScaSrcSplit_1000MHz_0dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_600M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M10_M20] = GetTolerance("ScaSrcSplit_1000MHz_M10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_600M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M20_M40] = GetTolerance("ScaSrcSplit_1000MHz_M20dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_600M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M40_M60] = GetTolerance("ScaSrcSplit_1000MHz_M40dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_600M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M60_M80] = GetTolerance("ScaSrcSplit_1000MHz_M60dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_600M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M80_M100] = GetTolerance("ScaSrcSplit_1000MHz_M80dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_600M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M100] = GetTolerance("ScaSrcSplit_1000MHz_M100dBm");

        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_SOURCE_VERIFY_LEVEL_10_7] = GetTolerance("ScaSrcSplit_3000MHz_10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_SOURCE_VERIFY_LEVEL_7_4] = GetTolerance("ScaSrcSplit_3000MHz_7dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_SOURCE_VERIFY_LEVEL_4_0] = GetTolerance("ScaSrcSplit_3000MHz_4dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_SOURCE_VERIFY_LEVEL_0_M10] = GetTolerance("ScaSrcSplit_3000MHz_0dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M10_M20] = GetTolerance("ScaSrcSplit_3000MHz_M10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M20_M40] = GetTolerance("ScaSrcSplit_3000MHz_M20dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M40_M60] = GetTolerance("ScaSrcSplit_3000MHz_M40dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M60_M80] = GetTolerance("ScaSrcSplit_3000MHz_M60dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M80_M100] = GetTolerance("ScaSrcSplit_3000MHz_M80dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M100] = GetTolerance("ScaSrcSplit_3000MHz_M100dBm");

        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_3G_4200M][RF_SCALAR_SOURCE_VERIFY_LEVEL_10_7] = GetTolerance("ScaSrcSplit_4200MHz_10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_3G_4200M][RF_SCALAR_SOURCE_VERIFY_LEVEL_7_4] = GetTolerance("ScaSrcSplit_4200MHz_7dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_3G_4200M][RF_SCALAR_SOURCE_VERIFY_LEVEL_4_0] = GetTolerance("ScaSrcSplit_4200MHz_4dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_3G_4200M][RF_SCALAR_SOURCE_VERIFY_LEVEL_0_M10] = GetTolerance("ScaSrcSplit_4200MHz_0dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_3G_4200M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M10_M20] = GetTolerance("ScaSrcSplit_4200MHz_M10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_3G_4200M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M20_M40] = GetTolerance("ScaSrcSplit_4200MHz_M20dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_3G_4200M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M40_M60] = GetTolerance("ScaSrcSplit_4200MHz_M40dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_3G_4200M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M60_M80] = GetTolerance("ScaSrcSplit_4200MHz_M60dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_3G_4200M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M80_M100] = GetTolerance("ScaSrcSplit_4200MHz_M80dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_3G_4200M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M100] = GetTolerance("ScaSrcSplit_4200MHz_M100dBm");

        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_4200M_5500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_10_7] = GetTolerance("ScaSrcSplit_5500MHz_10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_4200M_5500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_7_4] = GetTolerance("ScaSrcSplit_5500MHz_7dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_4200M_5500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_4_0] = GetTolerance("ScaSrcSplit_5500MHz_4dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_4200M_5500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_0_M10] = GetTolerance("ScaSrcSplit_5500MHz_0dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_4200M_5500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M10_M20] = GetTolerance("ScaSrcSplit_5500MHz_M10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_4200M_5500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M20_M40] = GetTolerance("ScaSrcSplit_5500MHz_M20dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_4200M_5500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M40_M60] = GetTolerance("ScaSrcSplit_5500MHz_M40dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_4200M_5500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M60_M80] = GetTolerance("ScaSrcSplit_5500MHz_M60dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_4200M_5500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M80_M100] = GetTolerance("ScaSrcSplit_5500MHz_M80dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_4200M_5500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M100] = GetTolerance("ScaSrcSplit_5500MHz_M100dBm");

        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_5500M_6G][RF_SCALAR_SOURCE_VERIFY_LEVEL_10_7] = GetTolerance("ScaSrcSplit_6000MHz_10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_5500M_6G][RF_SCALAR_SOURCE_VERIFY_LEVEL_7_4] = GetTolerance("ScaSrcSplit_6000MHz_7dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_5500M_6G][RF_SCALAR_SOURCE_VERIFY_LEVEL_4_0] = GetTolerance("ScaSrcSplit_6000MHz_4dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_5500M_6G][RF_SCALAR_SOURCE_VERIFY_LEVEL_0_M10] = GetTolerance("ScaSrcSplit_6000MHz_0dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_5500M_6G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M10_M20] = GetTolerance("ScaSrcSplit_6000MHz_M10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_5500M_6G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M20_M40] = GetTolerance("ScaSrcSplit_6000MHz_M20dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_5500M_6G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M40_M60] = GetTolerance("ScaSrcSplit_6000MHz_M40dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_5500M_6G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M60_M80] = GetTolerance("ScaSrcSplit_6000MHz_M60dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_5500M_6G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M80_M100] = GetTolerance("ScaSrcSplit_6000MHz_M80dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_5500M_6G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M100] = GetTolerance("ScaSrcSplit_6000MHz_M100dBm");

        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_6G_8500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_10_7] = GetTolerance("ScaSrcSplit_8500MHz_10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_6G_8500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_7_4] = GetTolerance("ScaSrcSplit_8500MHz_7dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_6G_8500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_4_0] = GetTolerance("ScaSrcSplit_8500MHz_4dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_6G_8500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_0_M10] = GetTolerance("ScaSrcSplit_8500MHz_0dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_6G_8500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M10_M20] = GetTolerance("ScaSrcSplit_8500MHz_M10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_6G_8500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M20_M40] = GetTolerance("ScaSrcSplit_8500MHz_M20dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_6G_8500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M40_M60] = GetTolerance("ScaSrcSplit_8500MHz_M40dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_6G_8500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M60_M80] = GetTolerance("ScaSrcSplit_8500MHz_M60dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_6G_8500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M80_M100] = GetTolerance("ScaSrcSplit_8500MHz_M80dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_6G_8500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M100] = GetTolerance("ScaSrcSplit_8500MHz_M100dBm");
        
        // get source 2Tone splitmode limits
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_100M][RF_SCALAR_SOURCE_VERIFY_LEVEL_10_7] = GetTolerance("ScaSrc2Tone_100MHz_10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_100M][RF_SCALAR_SOURCE_VERIFY_LEVEL_7_4] = GetTolerance("ScaSrc2Tone_100MHz_7dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_100M][RF_SCALAR_SOURCE_VERIFY_LEVEL_4_0] = GetTolerance("ScaSrc2Tone_100MHz_4dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_100M][RF_SCALAR_SOURCE_VERIFY_LEVEL_0_M10] = GetTolerance("ScaSrc2Tone_100MHz_0dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_100M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M10_M20] = GetTolerance("ScaSrc2Tone_100MHz_M10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_100M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M20_M40] = GetTolerance("ScaSrc2Tone_100MHz_M20dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_100M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M40_M60] = GetTolerance("ScaSrc2Tone_100MHz_M40dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_100M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M60_M80] = GetTolerance("ScaSrc2Tone_100MHz_M60dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_100M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M80_M100] = GetTolerance("ScaSrc2Tone_100MHz_M80dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_100M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M100] = GetTolerance("ScaSrc2Tone_100MHz_M100dBm");
        
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_100M_300M][RF_SCALAR_SOURCE_VERIFY_LEVEL_10_7] = GetTolerance("ScaSrc2Tone_300MHz_10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_100M_300M][RF_SCALAR_SOURCE_VERIFY_LEVEL_7_4] = GetTolerance("ScaSrc2Tone_300MHz_7dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_100M_300M][RF_SCALAR_SOURCE_VERIFY_LEVEL_4_0] = GetTolerance("ScaSrc2Tone_300MHz_4dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_100M_300M][RF_SCALAR_SOURCE_VERIFY_LEVEL_0_M10] = GetTolerance("ScaSrc2Tone_300MHz_0dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_100M_300M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M10_M20] = GetTolerance("ScaSrc2Tone_300MHz_M10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_100M_300M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M20_M40] = GetTolerance("ScaSrc2Tone_300MHz_M20dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_100M_300M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M40_M60] = GetTolerance("ScaSrc2Tone_300MHz_M40dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_100M_300M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M60_M80] = GetTolerance("ScaSrc2Tone_300MHz_M60dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_100M_300M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M80_M100] = GetTolerance("ScaSrc2Tone_300MHz_M80dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_100M_300M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M100] = GetTolerance("ScaSrc2Tone_300MHz_M100dBm");

        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_300M_600M][RF_SCALAR_SOURCE_VERIFY_LEVEL_10_7] = GetTolerance("ScaSrc2Tone_600MHz_10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_300M_600M][RF_SCALAR_SOURCE_VERIFY_LEVEL_7_4] = GetTolerance("ScaSrc2Tone_600MHz_7dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_300M_600M][RF_SCALAR_SOURCE_VERIFY_LEVEL_4_0] = GetTolerance("ScaSrc2Tone_600MHz_4dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_300M_600M][RF_SCALAR_SOURCE_VERIFY_LEVEL_0_M10] = GetTolerance("ScaSrc2Tone_600MHz_0dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_300M_600M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M10_M20] = GetTolerance("ScaSrc2Tone_600MHz_M10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_300M_600M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M20_M40] = GetTolerance("ScaSrc2Tone_600MHz_M20dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_300M_600M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M40_M60] = GetTolerance("ScaSrc2Tone_600MHz_M40dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_300M_600M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M60_M80] = GetTolerance("ScaSrc2Tone_600MHz_M60dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_300M_600M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M80_M100] = GetTolerance("ScaSrc2Tone_600MHz_M80dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_300M_600M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M100] = GetTolerance("ScaSrc2Tone_600MHz_M100dBm");

        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_600M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_10_7] = GetTolerance("ScaSrc2Tone_1000MHz_10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_600M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_7_4] = GetTolerance("ScaSrc2Tone_1000MHz_7dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_600M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_4_0] = GetTolerance("ScaSrc2Tone_1000MHz_4dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_600M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_0_M10] = GetTolerance("ScaSrc2Tone_1000MHz_0dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_600M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M10_M20] = GetTolerance("ScaSrc2Tone_1000MHz_M10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_600M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M20_M40] = GetTolerance("ScaSrc2Tone_1000MHz_M20dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_600M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M40_M60] = GetTolerance("ScaSrc2Tone_1000MHz_M40dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_600M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M60_M80] = GetTolerance("ScaSrc2Tone_1000MHz_M60dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_600M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M80_M100] = GetTolerance("ScaSrc2Tone_1000MHz_M80dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_600M_1G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M100] = GetTolerance("ScaSrc2Tone_1000MHz_M100dBm");

        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_SOURCE_VERIFY_LEVEL_10_7] = GetTolerance("ScaSrc2Tone_3000MHz_10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_SOURCE_VERIFY_LEVEL_7_4] = GetTolerance("ScaSrc2Tone_3000MHz_7dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_SOURCE_VERIFY_LEVEL_4_0] = GetTolerance("ScaSrc2Tone_3000MHz_4dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_SOURCE_VERIFY_LEVEL_0_M10] = GetTolerance("ScaSrc2Tone_3000MHz_0dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M10_M20] = GetTolerance("ScaSrc2Tone_3000MHz_M10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M20_M40] = GetTolerance("ScaSrc2Tone_3000MHz_M20dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M40_M60] = GetTolerance("ScaSrc2Tone_3000MHz_M40dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M60_M80] = GetTolerance("ScaSrc2Tone_3000MHz_M60dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M80_M100] = GetTolerance("ScaSrc2Tone_3000MHz_M80dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_1G_3G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M100] = GetTolerance("ScaSrc2Tone_3000MHz_M100dBm");

        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_3G_4200M][RF_SCALAR_SOURCE_VERIFY_LEVEL_10_7] = GetTolerance("ScaSrc2Tone_4200MHz_10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_3G_4200M][RF_SCALAR_SOURCE_VERIFY_LEVEL_7_4] = GetTolerance("ScaSrc2Tone_4200MHz_7dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_3G_4200M][RF_SCALAR_SOURCE_VERIFY_LEVEL_4_0] = GetTolerance("ScaSrc2Tone_4200MHz_4dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_3G_4200M][RF_SCALAR_SOURCE_VERIFY_LEVEL_0_M10] = GetTolerance("ScaSrc2Tone_4200MHz_0dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_3G_4200M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M10_M20] = GetTolerance("ScaSrc2Tone_4200MHz_M10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_3G_4200M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M20_M40] = GetTolerance("ScaSrc2Tone_4200MHz_M20dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_3G_4200M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M40_M60] = GetTolerance("ScaSrc2Tone_4200MHz_M40dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_3G_4200M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M60_M80] = GetTolerance("ScaSrc2Tone_4200MHz_M60dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_3G_4200M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M80_M100] = GetTolerance("ScaSrc2Tone_4200MHz_M80dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_3G_4200M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M100] = GetTolerance("ScaSrc2Tone_4200MHz_M100dBm");

        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_4200M_5500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_10_7] = GetTolerance("ScaSrc2Tone_5500MHz_10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_4200M_5500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_7_4] = GetTolerance("ScaSrc2Tone_5500MHz_7dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_4200M_5500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_4_0] = GetTolerance("ScaSrc2Tone_5500MHz_4dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_4200M_5500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_0_M10] = GetTolerance("ScaSrc2Tone_5500MHz_0dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_4200M_5500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M10_M20] = GetTolerance("ScaSrc2Tone_5500MHz_M10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_4200M_5500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M20_M40] = GetTolerance("ScaSrc2Tone_5500MHz_M20dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_4200M_5500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M40_M60] = GetTolerance("ScaSrc2Tone_5500MHz_M40dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_4200M_5500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M60_M80] = GetTolerance("ScaSrc2Tone_5500MHz_M60dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_4200M_5500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M80_M100] = GetTolerance("ScaSrc2Tone_5500MHz_M80dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_4200M_5500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M100] = GetTolerance("ScaSrc2Tone_5500MHz_M100dBm");

        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_5500M_6G][RF_SCALAR_SOURCE_VERIFY_LEVEL_10_7] = GetTolerance("ScaSrc2Tone_6000MHz_10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_5500M_6G][RF_SCALAR_SOURCE_VERIFY_LEVEL_7_4] = GetTolerance("ScaSrc2Tone_6000MHz_7dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_5500M_6G][RF_SCALAR_SOURCE_VERIFY_LEVEL_4_0] = GetTolerance("ScaSrc2Tone_6000MHz_4dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_5500M_6G][RF_SCALAR_SOURCE_VERIFY_LEVEL_0_M10] = GetTolerance("ScaSrc2Tone_6000MHz_0dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_5500M_6G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M10_M20] = GetTolerance("ScaSrc2Tone_6000MHz_M10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_5500M_6G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M20_M40] = GetTolerance("ScaSrc2Tone_6000MHz_M20dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_5500M_6G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M40_M60] = GetTolerance("ScaSrc2Tone_6000MHz_M40dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_5500M_6G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M60_M80] = GetTolerance("ScaSrc2Tone_6000MHz_M60dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_5500M_6G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M80_M100] = GetTolerance("ScaSrc2Tone_6000MHz_M80dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_5500M_6G][RF_SCALAR_SOURCE_VERIFY_LEVEL_M100] = GetTolerance("ScaSrc2Tone_6000MHz_M100dBm");

        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_6G_8500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_10_7] = GetTolerance("ScaSrc2Tone_8500MHz_10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_6G_8500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_7_4] = GetTolerance("ScaSrc2Tone_8500MHz_7dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_6G_8500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_4_0] = GetTolerance("ScaSrc2Tone_8500MHz_4dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_6G_8500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_0_M10] = GetTolerance("ScaSrc2Tone_8500MHz_0dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_6G_8500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M10_M20] = GetTolerance("ScaSrc2Tone_8500MHz_M10dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_6G_8500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M20_M40] = GetTolerance("ScaSrc2Tone_8500MHz_M20dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_6G_8500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M40_M60] = GetTolerance("ScaSrc2Tone_8500MHz_M40dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_6G_8500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M60_M80] = GetTolerance("ScaSrc2Tone_8500MHz_M60dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_6G_8500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M80_M100] = GetTolerance("ScaSrc2Tone_8500MHz_M80dBm");
        ScalarSourceVerifyTolerance[RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT][RF_SCALAR_SOURCE_VERIFY_FREQUENCY_6G_8500M][RF_SCALAR_SOURCE_VERIFY_LEVEL_M100] = GetTolerance("ScaSrc2Tone_8500MHz_M100dBm");
        
        if(RfmuxTrace)
        {
            for( int m = 0; m < RF_SCALAR_SOURCE_VERIFY_MODE_LAST; m++ ) for( int fi = 0; fi <= RF_SCALAR_SOURCE_VERIFY_FREQUENCY_6G_8500M; fi++ ) for( int li = 0; li <= RF_SCALAR_SOURCE_VERIFY_LEVEL_M100; li++ ) cout << "ScalarSourceVerifyTolerance[" << m << "]["  << fi << "][" << li << "] = " << ScalarSourceVerifyTolerance[m][fi][li] << endl;
        }

        // Do not read ScalarVerify limits in advance

        break;

    case RFMUX_DIAG_TYPE_DEV:
        RFMUXDiagName = "RFMUXDev";
        break;

    default:
        RFMUXDiagName = "RFMUXUnknown";
        break;
    } // switch diagType

    RFMUX_TRACE("RFMUXBase::TaskGroupSetup()", "EXIT")
} // TaskGroupSetup

//--------------------------------------------------------------------------------------------------------
void RFMUXBase::TaskGroupHardwareChecks(RFMUX_DIAG_TYPE diagType) // Cleanup hardware for Group
{
    RFMUX_TRACE("RFMUXBase::TaskGroupHardwareChecks()", "ENTER")

    TaskSetupPassed = true;

    // Use generic datalogger
//    RFMUXBase::pDatalogger->useRegistry(localRegistry);
    switch( diagType )
    {
        case RFMUX_DIAG_TYPE_CAL:
            RFMUXBase::pDatalogger->DLogTestTitle("RFMUXCalSetup");
            break;
        case RFMUX_DIAG_TYPE_CHECK:
            RFMUXBase::pDatalogger->DLogTestTitle("RFMUXCheckSetup");
            break;
        case RFMUX_DIAG_TYPE_VERIFY:
            RFMUXBase::pDatalogger->DLogTestTitle("RFMUXVerifySetup");
            break;
        case RFMUX_DIAG_TYPE_DEV:
            break;
        default:
            break;
    }
    
    int           dlogTestID = 0;
    StringS     commentString;
    
        // For Phoenix only - check that the 10MHz on the THCTL is set to external
    std::string const& systemType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
    if(systemType.compare("PHX") == 0)
    {

        StringS       instrumentName;
        int           thctl_slot;
        LTXC::Core::Resource thcRsrc("_PHX_THCTL");

        for( int bucket = 0; bucket < MAX_BUCKET; bucket++ )
        {
            if(bucket == 0) thctl_slot    = FIRST_THCTL_SLOT;
            else if(bucket == 1) thctl_slot    = SECOND_THCTL_SLOT;

            if (!thcRsrc.constructMask(false)[thctl_slot]) continue;

            //Check for CLK_SEL bit being received by THCTL
            UnsignedS readData = 0;
            UnsignedS expectedData = 0;

            expectedData = TH_MISC_CLK_SEL;
            readData = UTL_SYSTEMDIAG::ReadRegister(TH_MISC, thctl_slot, 2);
            readData &= expectedData;

            dlogTestID += 10;
            if(readData == expectedData || using_sim)
            {
                IO.Print(commentString, "THCTL TH_MISC_CLK_SEL Read: 0x%x, Expected: 0x%x, external cable 10MHz connected", readData, expectedData);
                TaskPass &= pDatalogger->DLogPassMessage((int)thctl_slot, 0, dlogTestID, commentString, "");
            }
            else
            {
                IO.Print(commentString, "THCTL TH_MISC_CLK_SEL Read: 0x%x, Expected: 0x%x, external cable 10MHz NOT connected", readData, expectedData);
                TaskPass &= pDatalogger->DLogFailMessage((int)thctl_slot, 0, dlogTestID, commentString, "");
                TaskSetupPassed = false;
            }
        } // if ( systemType.compare("PHX")

    } // for (int bucket = 0
    
     IF_TESTER RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);

    // Check if the AutoCalLoadBoard is open
    for( int brickNum = 1; brickNum <= 2; ++brickNum )
    {
        dlogTestID += 10;
        IntS slotNum = RFDIAG.GetBrickSlot((RF_BRICK)brickNum);
        if (slotNum < 0)
            continue;

        if(!isBrickSelected(brickNum))
            continue;

        if(AutoCalLbStatus == RF_AUTOCAL_OK || using_sim)
        {
            TaskPass &= pDatalogger->DLogPassMessage((int)slotNum, 0, dlogTestID, "PASSED: Auto Cal Loadboard Open", "");
        }
        else
        {
            TaskPass &= pDatalogger->DLogFailMessage((int)slotNum, 0, dlogTestID, "FAILED: Auto Cal Loadboard Open", "");
            TaskSetupPassed = false;
        }
    }
    if(RfmuxTrace) cout << endl << "AutoCalLbStatus= " << AutoCalLbStatus << endl;
    
    // Check if the SWGs are installed
    if(SWGsAreInstalled || using_sim)
    {
        // Check if the SWGs are calibrated
        for( int brickNum = 1; brickNum <= 2; ++brickNum )
        {
            dlogTestID += 10;
            IntS slotNum = RFDIAG.GetBrickSlot((RF_BRICK)brickNum);
            PinM rfPin = GetFirstPinForBrick(brickNum);
            if (slotNum < 0)
                continue;
            if(!isBrickSelected(brickNum))
                continue;

            if(SWGsAreCalibrated || using_sim)
            {
                TaskPass &= pDatalogger->DLogPassMessage((int)slotNum, 0, dlogTestID, "PASSED: SWG Calibration", "");
            }
            else
            {
                if(IgnoreHSBCalibrationState)
                {
                    TaskPass &= pDatalogger->DLogPassMessage((int)slotNum, 0, dlogTestID, "FAILED: SWG Calibration but the user has chosen to ignore the failure", "");
                }
                else
                {
                    TaskPass &= pDatalogger->DLogFailMessage((int)slotNum, 0, dlogTestID, "FAILED: SWG Calibration", "");
                    TaskSetupPassed = false;
                }
            }

            // Check the SGS Kernal Version
            TaskPass &= CheckSGSKernalVersion(rfPin);
        } //for brickNum.
    }
    
    RFMUX_TRACE("RFMUXBase::TaskGroupHardwareChecks()", "EXIT")
} // TaskGroupHardwareChecks


//--------------------------------------------------------------------------------------------------------
void RFMUXBase::TaskGroupCleanup(bool is_reset, RFMUX_DIAG_TYPE diagType) // Cleanup hardware for Group
{
    RFMUX_TRACE("RFMUXBase::TaskGroupCleanup()", "ENTER")

    // Task Group Hardware cleanup should be done here.

//    if(RFMUXBase::AutoCalLbStatus == RF_AUTOCAL_OK && !using_sim)
//    {
//        RFMUX_TRACE("SetAutoCalLoadBoardExternalSourceOff", "")
//    	if(!using_sim) RF.SetAutoCalLoadBoardExternalSourceOff();  //Always disable the Vaunix
//    }
//    if(!using_sim) TIME.Wait(2e-3);

    // Close that AutoCalLoadBoard
    RFMUX_TRACE("RF.CloseAutoCalLoadBoard();", "CALL")
    if(!using_sim  && useAlb) RFMUXBase::AutoCalLbStatus = RF.CloseAutoCalLoadBoard();
    RFMUX_TRACE("AutoCalLbStatus",  RFMUXBase::AutoCalLbStatus)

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
    RFMUX_TRACE("RF.Initialize();", "CALL")
    // The system delays were disabled as part of TaskGroupSetup() and are getting reset/restored here.
    TIME.EnableSystemDelays();
    if(!using_sim) RF.Initialize();
    if(!using_sim) TIME.Wait(InitializeDelay);
    
    // To ensure if KS is installed, its Pickering switch is connected back to internal AWG and not leaving KS AWG connected
    const BoolS value(false);
    UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager("rf")->WriteProperty(UTL_RF_PR_RF_AWG_EXTERNAL, value);

    switch( diagType )
    {

    case RFMUX_DIAG_TYPE_CAL:
        time_t saveStartTime, saveEndTime;
        if(CalPass == true || AlwaysSaveCalFile == true)
        {
            cout << endl << "Saving CalFile. Please Wait." << endl;
            time(&saveStartTime);
            pRFMUXCalObj->Save(true, CalPass, AlwaysSaveCalFile);
            time(&saveEndTime);
            double saveTime = difftime(saveEndTime, saveStartTime);
            if(CalPass == false) cout << "Calibration Failed: " << endl << "CalFile Saved Anyway. Save time = " << saveTime << " sec" << endl;
            else cout << "Calibration Passed: " << endl << "CalFile Saved. Save time = " << saveTime << " sec" << endl;
        }
        else
        {
            cout << endl << "Calibration Failed: " << endl << "CalFile Not Saved." << endl;
            pRFMUXCalObj->Save(true, CalPass, AlwaysSaveCalFile);

        }

        break;
    case RFMUX_DIAG_TYPE_CHECK:
        break;
    case RFMUX_DIAG_TYPE_VERIFY:
        break;
    case RFMUX_DIAG_TYPE_DEV:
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
    RFMUX_TRACE("Turning DUT Power Off", "CALLS")
    PinM DutPowerPin;
    DutPowerPin = "Slot0_P48V_1"; // required for GAB, it was "SDUP48V1";
    if (DutPowerPin.Valid()) 
    {
       SYS.DisableDUTPower(DutPowerPin);
       RFMUX_TRACE("P48V_1", "TURNED OFF")
    }
    DutPowerPin = "Slot0_P15V_1"; // required for GAB, was "SDUP15V1";
    if (DutPowerPin.Valid()) 
    {
       SYS.DisableDUTPower(DutPowerPin);
       RFMUX_TRACE("P15V_1", "TURNED OFF")
    }
    DutPowerPin = "Slot0_P5V_1"; // required for GAB, was "SDUP5V1";
    if(DutPowerPin.Valid())
    {
        SYS.DisableDUTPower(DutPowerPin);
        RFMUX_TRACE("P5V_1", "TURNED OFF")
    }
#endif

    RFMUX_TRACE("RFMUXBase::TaskGroupCleanup()", "EXIT")
} // TaskGroupCleanup





void RFMUXBase::CheckCalfileSNs()
{
    //Brick 1 Calfile, Part and Serial numbers
    string rfRD1PNSNCF ("Null");
    string rfRD1Mux1PNSNCF("Null");
    string rfRD1Port1PNSNCF("Null");
    string rfRD1Port2PNSNCF("Null");
    string rfRD1Mux2PNSNCF("Null");
    string rfRD1Port3PNSNCF("Null");
    string rfRD1Port4PNSNCF("Null");
    string rfRD1Mux3PNSNCF("Null");

    string rfMux1PNSNCF ("Null");
    string rfMuxMod1PNSNCF ("Null");
    string rfMuxMod2PNSNCF ("Null");

    //Brick 2 Calfile, Part and Serial numbers
    string rfRD2PNSNCF ("Null");
    string rfRD2Mux1PNSNCF("Null");
    string rfRD2Port1PNSNCF("Null");
    string rfRD2Port2PNSNCF("Null");
    string rfRD2Mux2PNSNCF("Null");
    string rfRD2Port3PNSNCF("Null");
    string rfRD2Port4PNSNCF("Null");
    string rfRD2Mux3PNSNCF("Null");

    string rfMux2PNSNCF ("Null");
    string rfMuxMod3PNSNCF ("Null");
    string rfMuxMod4PNSNCF ("Null");

    //Brick 1 Installed hardware, Part and Serial numbers
    string rfRD1PNSN("Null");
    string rfRD1Mux1PNSN("Null");
    string rfRD1Port1PNSN("Null");
    string rfRD1Port2PNSN("Null");
    string rfRD1Mux2PNSN("Null");
    string rfRD1Port3PNSN("Null");
    string rfRD1Port4PNSN("Null");
    string rfRD1Mux3PNSN("Null");

    string rfMux1PNSN("Null");
    string rfMuxMod1PNSN("Null");
    string rfMuxMod2PNSN("Null");

    //Brick 2 Installed hardware, Part and Serial numbers
    string rfRD2PNSN("Null");
    string rfRD2Mux1PNSN("Null");
    string rfRD2Port1PNSN("Null");
    string rfRD2Port2PNSN("Null");
    string rfRD2Mux2PNSN("Null");
    string rfRD2Port3PNSN("Null");
    string rfRD2Port4PNSN("Null");
    string rfRD2Mux3PNSN("Null");

    string rfMux2PNSN("Null");
    string rfMuxMod3PNSN("Null");
    string rfMuxMod4PNSN("Null");

    RFDIAG.SetRFSystem (RF_SYSTEM_REDDRAGON);
    unsigned int rfRDBrick1Slot = RFDIAG.GetBrickSlot((RF_BRICK)1);
    unsigned int rfRDBrick2Slot = rfRDBrick1Slot + 1;
    int rdNumBricks = RFDIAG.GetNumBricks();

    RFDIAG.SetRFSystem (RF_SYSTEM_RFMUX);
    unsigned int rfMuxBrick1Slot = RFDIAG.GetBrickSlot((RF_BRICK)1);
    unsigned int rfMuxBrick2Slot = rfMuxBrick1Slot+1;
    int muxNumBricks = RFDIAG.GetNumBricks();


    //Get the previous calfile Reddragon Brick serial numbers
    rfRD1PNSNCF = pRFMUXCalObj->getExtraRecord("RD8 B1 PN/SN");
    rfRD1Mux1PNSNCF  = pRFMUXCalObj->getExtraRecord("RD8 B1 Mux1 PN/SN");
    rfRD1Port1PNSNCF = pRFMUXCalObj->getExtraRecord("RD8 B1 Port1 PN/SN");
    rfRD1Port2PNSNCF = pRFMUXCalObj->getExtraRecord("RD8 B1 Port2 PN SN");
    rfRD1Mux2PNSNCF  = pRFMUXCalObj->getExtraRecord("RD8 B1 Mux2 PN/SN");
    rfRD1Port3PNSNCF = pRFMUXCalObj->getExtraRecord("RD8 B1 Port3 PN/SN");
    rfRD1Port4PNSNCF = pRFMUXCalObj->getExtraRecord("RD8 B1 Port4 PN/SN");
    rfRD1Mux3PNSNCF  = pRFMUXCalObj->getExtraRecord("RD8 B1 Mux3 PN/SN");


    if (rdNumBricks == 2)
    {
        rfRD2PNSNCF = pRFMUXCalObj->getExtraRecord("Reddragon Brick2 PN/SN");
        rfRD2Mux1PNSNCF  = pRFMUXCalObj->getExtraRecord("RD8 B2 Mux1 PN/SN");
        rfRD2Port1PNSNCF = pRFMUXCalObj->getExtraRecord("RD8 B2 Port1 PN/SN");
        rfRD2Port2PNSNCF = pRFMUXCalObj->getExtraRecord("RD8 B2 Port2 PN/SN");
        rfRD2Mux2PNSNCF  = pRFMUXCalObj->getExtraRecord("RD8 B2 Mux2 PN/SN");
        rfRD2Port3PNSNCF = pRFMUXCalObj->getExtraRecord("RD8 B2 Port3 PN/SN");
        rfRD2Port4PNSNCF = pRFMUXCalObj->getExtraRecord("RD8 B2 Port4 PN/SN");
        rfRD2Mux3PNSNCF  = pRFMUXCalObj->getExtraRecord("RD8 B2 Mux3 PN/SN");
    }


    //Get the previous calfile RFMux Brick serial numbers                                        
    rfMux1PNSNCF = pRFMUXCalObj->getExtraRecord("RFMux B1 PN/SN");
    rfMuxMod1PNSNCF = pRFMUXCalObj->getExtraRecord("RFMux Mod1 PN/SN");
    rfMuxMod2PNSNCF = pRFMUXCalObj->getExtraRecord("RFMux Mod2 PN/SN");

    //Get the current hardware RFMux Brick serial numbers
    rfMux1PNSN  = SYSTEMDIAG.ReadPartNumber( rfMuxBrick1Slot) + " " + SYSTEMDIAG.ReadSerialNumber( rfMuxBrick1Slot);                       //Mux MSB 1 Part Number
    rfMuxMod1PNSN  = SYSTEMDIAG.ReadPartNumber( rfMuxBrick1Slot, 0x11) + " " + SYSTEMDIAG.ReadSerialNumber( rfMuxBrick1Slot, 0x11);;       //Mux Module 1 Part Number
    rfMuxMod2PNSN  = SYSTEMDIAG.ReadPartNumber( rfMuxBrick1Slot, 0x12) + " " + SYSTEMDIAG.ReadSerialNumber( rfMuxBrick1Slot, 0x12);        //Mux Module 2 Part Number
    if (muxNumBricks == 2)
    {
        rfMux2PNSNCF = pRFMUXCalObj->getExtraRecord("RFMux B1 PN/SN");
        rfMuxMod3PNSNCF = pRFMUXCalObj->getExtraRecord("RFMux Mod1 PN/SN");
        rfMuxMod4PNSNCF = pRFMUXCalObj->getExtraRecord("RFMux Mod2 PN/SN");

        rfMux2PNSN  = SYSTEMDIAG.ReadPartNumber( rfMuxBrick2Slot) + " " + SYSTEMDIAG.ReadSerialNumber( rfMuxBrick2Slot) ;                     //TODO MC only 1 MSB for four modules?
        rfMuxMod3PNSN  = SYSTEMDIAG.ReadPartNumber( rfMuxBrick2Slot, 0x13)  + " " +SYSTEMDIAG.ReadSerialNumber( rfMuxBrick2Slot, 0x13);       //Mux Module 3 Part Number
        rfMuxMod4PNSN  = SYSTEMDIAG.ReadPartNumber( rfMuxBrick2Slot, 0x14) + " " + SYSTEMDIAG.ReadSerialNumber( rfMuxBrick2Slot, 0x14);       //Mux Module 4 Part Number
    }

    //Get the Current Reddragon Brick part and serial numbers
    rfRD1PNSN  = SYSTEMDIAG.ReadPartNumber(rfRDBrick1Slot) + " " + SYSTEMDIAG.ReadSerialNumber(rfRDBrick1Slot); 
    rfRD1Mux1PNSN  = SYSTEMDIAG.ReadPartNumber( rfRDBrick1Slot, 0x11)  + " " + SYSTEMDIAG.ReadSerialNumber( rfRDBrick1Slot, 0x11);         //RD Brick 1 Mux Module 1 Part Number
    rfRD1Port1PNSN = SYSTEMDIAG.ReadPartNumber( rfRDBrick1Slot, 0x12)  + " " + SYSTEMDIAG.ReadSerialNumber( rfRDBrick1Slot, 0x12);         //RD Brick 1 Port Module 1 Part Number
    rfRD1Port2PNSN = SYSTEMDIAG.ReadPartNumber( rfRDBrick1Slot, 0x13)  + " " + SYSTEMDIAG.ReadSerialNumber( rfRDBrick1Slot, 0x13);         //RD Brick 1 Port Module 2 Part Number
    rfRD1Mux2PNSN  = SYSTEMDIAG.ReadPartNumber( rfRDBrick1Slot, 0x14)  + " " + SYSTEMDIAG.ReadSerialNumber( rfRDBrick1Slot, 0x14);         //RD Brick 1 Mux Module 2 Part Number
    rfRD1Port3PNSN = SYSTEMDIAG.ReadPartNumber( rfRDBrick1Slot, 0x15)  + " " + SYSTEMDIAG.ReadSerialNumber( rfRDBrick1Slot, 0x15);         //RD Brick 1 Port Module 3 Part Number
    rfRD1Port4PNSN = SYSTEMDIAG.ReadPartNumber( rfRDBrick1Slot, 0x16)  + " " + SYSTEMDIAG.ReadSerialNumber( rfRDBrick1Slot, 0x16);         //RD Brick 1 Port Module 4 Part Number
    rfRD1Mux3PNSN  = SYSTEMDIAG.ReadPartNumber( rfRDBrick1Slot, 0x17)  + " " + SYSTEMDIAG.ReadSerialNumber( rfRDBrick1Slot, 0x17);         //RD Brick 1 Mux Module 5 Part Number
    cout <<"RD Brick1 PN SN: " <<  rfRD1PNSN    <<". Mux1: "  << rfRD1Mux1PNSN  << ". Port1: " << rfRD1Port1PNSN  <<   ". Port2: "<< rfRD1Port2PNSN << ". Mux2: " <<  rfRD1Mux2PNSN   <<". Port3: "<< rfRD1Port3PNSN << ". Port4: " << rfRD1Port4PNSN<< ". Mux3: "<< rfRD1Mux3PNSN << endl;

    if (rdNumBricks == 2)//RD Brick 2
    {
        rfRD2PNSN      = SYSTEMDIAG.ReadPartNumber(rfRDBrick2Slot) + " " + SYSTEMDIAG.ReadSerialNumber(rfRDBrick2Slot);
        rfRD2Mux1PNSN  = SYSTEMDIAG.ReadPartNumber( rfRDBrick2Slot, 0x11)  + " " + SYSTEMDIAG.ReadSerialNumber( rfRDBrick2Slot, 0x11);         //RD Brick 2 Mux Module 1 Part Number
        rfRD2Port1PNSN = SYSTEMDIAG.ReadPartNumber( rfRDBrick2Slot, 0x12)  + " " + SYSTEMDIAG.ReadSerialNumber( rfRDBrick2Slot, 0x12);         //RD Brick 2 Port Module 1 Part Number
        rfRD2Port2PNSN = SYSTEMDIAG.ReadPartNumber( rfRDBrick2Slot, 0x13)  + " " + SYSTEMDIAG.ReadSerialNumber( rfRDBrick2Slot, 0x13);         //RD Brick 2 Port Module 2 Part Number
        rfRD2Mux2PNSN  = SYSTEMDIAG.ReadPartNumber( rfRDBrick2Slot, 0x14)  + " " + SYSTEMDIAG.ReadSerialNumber( rfRDBrick2Slot, 0x14);         //RD Brick 2 Mux Module 2 Part Number
        rfRD2Port3PNSN = SYSTEMDIAG.ReadPartNumber( rfRDBrick2Slot, 0x15)  + " " + SYSTEMDIAG.ReadSerialNumber( rfRDBrick2Slot, 0x15);         //RD Brick 2 Port Module 3 Part Number
        rfRD2Port4PNSN = SYSTEMDIAG.ReadPartNumber( rfRDBrick2Slot, 0x16)  + " " + SYSTEMDIAG.ReadSerialNumber( rfRDBrick2Slot, 0x16);         //RD Brick 2 Port Module 4 Part Number
        rfRD2Mux3PNSN  = SYSTEMDIAG.ReadPartNumber( rfRDBrick2Slot, 0x17)  + " " + SYSTEMDIAG.ReadSerialNumber( rfRDBrick2Slot, 0x17);         //RD Brick 2 Mux Module 13 Part Number
        cout <<"RD Brick2 PN SN: " <<  rfRD1PNSN    <<". Mux1: "  << rfRD2Mux1PNSN  << ". Port1: " << rfRD2Port1PNSN  <<   ". Port2: "<< rfRD2Port2PNSN << ". Mux2: " <<  rfRD2Mux2PNSN   <<". Port3: "<< rfRD2Port3PNSN << ". Port4: " << rfRD2Port4PNSN<< ". Mux3: "<< rfRD2Mux3PNSN << endl;
    }



//****************************************
//         The Warning section
//****************************************
    //Check the RD file exists and is within 30 days.
    int RDCalFileStatus = CheckBaseCalfile(RFMUX_DIAG_TYPE_CAL);
    if (RDCalFileStatus == 1)
        pDatalogger->DLogFailMessage(rfMuxBrick1Slot, 1, 1000, "Base RF System Calfile 'RED_DRAGONCalibration' is older than 30 days. Consider recalibrating RED_DRAGON for more accurate PORTEXP calfactors.", "");
    if (RDCalFileStatus == 2)
       pDatalogger->DLogFailMessage(rfMuxBrick1Slot, 1, 1000, "Reddragon Brick 1 Serial Number does not match the Serial Number in the calfile. Recalibrate Reddragon for more accurate PORTEXP calfactors.", "");

    //Warning conditions/. TODO MC should we be doing this for generators, AWGs and Digs too?

    if ((rfRD1PNSNCF != rfRD1PNSN)  && ((rfRD1PNSNCF != "Null") || (rfRD1PNSNCF != "") || (rfRD1PNSN != "Null") || (rfRD1PNSN != "")))
        pDatalogger->DLogFailMessage(rfMuxBrick1Slot, 1, 1000, "Reddragon Brick 1 Serial Number does not match the Serial Number in the calfile. Recalibrate Reddragon for more accurate PORTEXP calfactors.", "");

    if ((rfRD1Mux1PNSNCF != rfRD1Mux1PNSN)  && ((rfRD1Mux1PNSNCF != "Null") || (rfRD1Mux1PNSNCF != "") || (rfRD1Mux1PNSN != "Null") || (rfRD1Mux1PNSN != "")))
        pDatalogger->DLogFailMessage(rfMuxBrick1Slot, 1, 1000, "Reddragon Brick 1 Mux module 1 does not match the Serial Number in the calfile. Recalibrate Reddragon for more accurate PORTEXP calfactors.", "");

    if ((rfRD1Port1PNSNCF != rfRD1Port1PNSN)  && ((rfRD1Port1PNSNCF != "Null") || (rfRD1Port1PNSNCF != "") || (rfRD1Port1PNSN != "Null") || (rfRD1Port1PNSN != "")))
        pDatalogger->DLogFailMessage(rfMuxBrick1Slot, 1, 1000, "Reddragon Brick 1 Port module 1 does not match the Serial Number in the calfile. Recalibrate Reddragon for more accurate PORTEXP calfactors.", "");

    if ((rfRD1Port2PNSNCF != rfRD1Port2PNSN)  && ((rfRD1Port2PNSNCF != "Null") || (rfRD1Port2PNSNCF != "") || (rfRD1Port2PNSN != "Null") || (rfRD1Port2PNSN != "")))
        pDatalogger->DLogFailMessage(rfMuxBrick1Slot, 1, 1000, "Reddragon Brick 1 Port module 2 does not match the Serial Number in the calfile. Recalibrate Reddragon for more accurate PORTEXP calfactors.", "");

    if ((rfRD1Mux2PNSNCF != rfRD1Mux2PNSN)  && ((rfRD1Mux2PNSNCF != "Null") || (rfRD1Mux2PNSNCF != "") || (rfRD1Mux2PNSN != "Null") || (rfRD1Mux2PNSN != "")))
        pDatalogger->DLogFailMessage(rfMuxBrick1Slot, 1, 1000, "Reddragon Brick 1 Mux module 2 does not match the Serial Number in the calfile. Recalibrate Reddragon for more accurate PORTEXP calfactors.", "");

    if ((rfRD1Port3PNSNCF != rfRD1Port3PNSN)  && ((rfRD1Port3PNSNCF != "Null") || (rfRD1Port3PNSNCF != "") || (rfRD1Port3PNSN != "Null") || (rfRD1Port3PNSN != "")))
        pDatalogger->DLogFailMessage(rfMuxBrick1Slot, 1, 1000, "Reddragon Brick 1 Port module 3 does not match the Serial Number in the calfile. Recalibrate Reddragon for more accurate PORTEXP calfactors.", "");

    if ((rfRD1Port4PNSNCF != rfRD1Port4PNSN)  && ((rfRD1Port4PNSNCF != "Null") || (rfRD1Port4PNSNCF != "") || (rfRD1Port4PNSN != "Null") || (rfRD1Port4PNSN != "")))
         pDatalogger->DLogFailMessage(rfMuxBrick1Slot, 1, 1000, "Reddragon Brick 1 Port module 4 does not match the Serial Number in the calfile. Recalibrate Reddragon for more accurate PORTEXP calfactors.", "");

    if ((rfRD1Mux3PNSNCF != rfRD1Mux3PNSN)  && ((rfRD1Mux3PNSNCF != "Null") || (rfRD1Mux3PNSNCF != "") || (rfRD1Mux3PNSN != "Null") || (rfRD1Mux3PNSN != "")))
         pDatalogger->DLogFailMessage(rfMuxBrick1Slot, 1, 1000, "Reddragon Brick 1 Mux module 1 does not match the Serial Number in the calfile. Recalibrate Reddragonfor more accurate PORTEXP calfactors.", "");

    if (rdNumBricks == 2)
    {
        if ((rfRD2PNSNCF != rfRD2PNSN)  && ((rfRD2PNSNCF != "Null") || (rfRD2PNSNCF != "") || (rfRD2PNSN != "Null") || (rfRD2PNSN != "")))
            TaskPass &= pDatalogger->DLogFailMessage(rfMuxBrick1Slot, 1, 1000, "Reddragon Brick 2 Serial Number does not match the Serial Number in the calfile. Recalibrate Reddragon for more accurate PORTEXP calfactors.", "");

        if ((rfRD1Mux2PNSNCF != rfRD1Mux2PNSN)  && ((rfRD1Mux2PNSNCF != "Null") || (rfRD2Mux1PNSNCF != "") || (rfRD2Mux1PNSN != "Null") || (rfRD1Mux1PNSN != "")))
            pDatalogger->DLogFailMessage(rfMuxBrick2Slot, 1, 1000, "Reddragon Brick 2 Mux module 1 does not match the Serial Number in the calfile. Recalibrate Reddragon for more accurate PORTEXP calfactors.", "");

        if ((rfRD2Port1PNSNCF != rfRD2Port1PNSN)  && ((rfRD2Port1PNSNCF != "Null") || (rfRD2Port1PNSNCF != "") || (rfRD2Port1PNSN != "Null") || (rfRD2Port1PNSN != "")))
            pDatalogger->DLogFailMessage(rfMuxBrick2Slot, 1, 1000, "Reddragon Brick 2 Port module 1 does not match the Serial Number in the calfile. Recalibrate Reddragonfor more accurate PORTEXP calfactors.", "");

        if ((rfRD2Port2PNSNCF != rfRD2Port2PNSN)  && ((rfRD2Port2PNSNCF != "Null") || (rfRD2Port2PNSNCF != "") || (rfRD2Port2PNSN != "Null") || (rfRD2Port2PNSN != "")))
            pDatalogger->DLogFailMessage(rfMuxBrick2Slot, 1, 1000, "Reddragon Brick 2 Port module 2 does not match the Serial Number in the calfile. Recalibrate Reddragon for more accurate PORTEXP calfactors.", "");

        if ((rfRD2Mux2PNSNCF != rfRD2Mux2PNSN)  && ((rfRD2Mux2PNSNCF != "Null") || (rfRD2Mux2PNSNCF != "") || (rfRD2Mux2PNSN != "Null") || (rfRD2Mux2PNSN != "")))
             pDatalogger->DLogFailMessage(rfMuxBrick2Slot, 1, 1000, "Reddragon Brick 2 Mux module 2 does not match the Serial Number in the calfile. Recalibrate Reddragon for more accurate PORTEXP calfactors.", "");

        if ((rfRD2Port3PNSNCF != rfRD2Port3PNSN)  && ((rfRD2Port3PNSNCF != "Null") || (rfRD2Port3PNSNCF != "") || (rfRD2Port3PNSN != "Null") || (rfRD2Port3PNSN != "")))
             pDatalogger->DLogFailMessage(rfMuxBrick2Slot, 1, 1000, "Reddragon Brick 2 Port module 3 does not match the Serial Number in the calfile. Recalibrate Reddragon for more accurate PORTEXP calfactors.", "");

        if ((rfRD2Port4PNSNCF != rfRD2Port4PNSN)  && ((rfRD2Port4PNSNCF != "Null") || (rfRD2Port4PNSNCF != "") || (rfRD2Port4PNSN != "Null") || (rfRD2Port4PNSN != "")))
             pDatalogger->DLogFailMessage(rfMuxBrick2Slot, 1, 1000, "Reddragon Brick 2 Port module 4 does not match the Serial Number in the calfile. Recalibrate Reddragon for more accurate PORTEXP calfactors.", "");

        if ((rfRD2Mux3PNSNCF != rfRD2Mux3PNSN)  && ((rfRD2Mux3PNSNCF != "Null") || (rfRD2Mux3PNSNCF != "") || (rfRD2Mux3PNSN != "Null") || (rfRD2Mux3PNSN != "")))
             pDatalogger->DLogFailMessage(rfMuxBrick2Slot, 1, 1000, "Reddragon Brick 2 Mux module 3 does not match the Serial Number in the calfile. Recalibrate Reddragon for more accurate PORTEXP calfactors.", "");
    }



}//CheckandUpdatCalFileSNs()






void RFMUXBase::UpdateCalfileSNs()
{

string rfMux1PNSN("Null");
string rfMuxMod1PNSN("Null");
string rfMuxMod2PNSN("Null");
string rfMux2PNSN("Null");
string rfMuxMod3PNSN("Null");
string rfMuxMod4PNSN("Null");
string rfRD1PNSN("Null");
string rfRD1Mux1PNSN("Null");  
string rfRD1Port1PNSN("Null"); 
string rfRD1Port2PNSN("Null"); 
string rfRD1Mux2PNSN("Null");  
string rfRD1Port3PNSN("Null"); 
string rfRD1Port4PNSN("Null"); 
string rfRD1Mux3PNSN("Null");
string rfRD2PNSN("Null"); 
string rfRD2Mux1PNSN("Null");  
string rfRD2Port1PNSN("Null"); 
string rfRD2Port2PNSN("Null"); 
string rfRD2Mux2PNSN("Null"); 
string rfRD2Port3PNSN("Null");
string rfRD2Port4PNSN("Null");
string rfRD2Mux3PNSN("Null");  


    RFDIAG.SetRFSystem (RF_SYSTEM_REDDRAGON);
    unsigned int rfRDBrick1Slot = RFDIAG.GetBrickSlot((RF_BRICK)1);
    unsigned int rfRDBrick2Slot = rfRDBrick1Slot + 1;
    int rdNumBricks = RFDIAG.GetNumBricks();

    RFDIAG.SetRFSystem (RF_SYSTEM_RFMUX);
    unsigned int rfMuxBrick1Slot = RFDIAG.GetBrickSlot((RF_BRICK)1);
    int muxNumBricks = RFDIAG.GetNumBricks();
  
    int muxNumModules = RFDIAG.GetNumModules(RF_BRICK_1);

     //Get the current hardware RFMux Brick serial numbers
     if (muxNumModules > 0 )
     {
        rfMux1PNSN  = SYSTEMDIAG.ReadPartNumber( rfMuxBrick1Slot) + " " + SYSTEMDIAG.ReadSerialNumber( rfMuxBrick1Slot);                       //Mux MSB 1 Part Number
        rfMuxMod1PNSN  = SYSTEMDIAG.ReadPartNumber( rfMuxBrick1Slot, 0x11) + " " + SYSTEMDIAG.ReadSerialNumber( rfMuxBrick1Slot, 0x11);       //Mux Module 1 Part Number
        rfMuxMod3PNSN  = SYSTEMDIAG.ReadPartNumber( rfMuxBrick1Slot, 0x12)  + " " + SYSTEMDIAG.ReadSerialNumber( rfMuxBrick1Slot, 0x12);       //Mux Module 3 Part Number
     }

    if (muxNumModules == 4)
    {
        rfMuxMod2PNSN  = SYSTEMDIAG.ReadPartNumber( rfMuxBrick1Slot, 0x13) + " " + SYSTEMDIAG.ReadSerialNumber( rfMuxBrick1Slot, 0x13);        //Mux Module 2 Part Number
        rfMuxMod4PNSN  = SYSTEMDIAG.ReadPartNumber( rfMuxBrick1Slot, 0x14) + " " + SYSTEMDIAG.ReadSerialNumber( rfMuxBrick1Slot, 0x14);       //Mux Module 4 Part Number
    }

    //Get the Current Reddragon Brick part and serial numbers
    rfRD1PNSN  = SYSTEMDIAG.ReadPartNumber(rfRDBrick1Slot) + " " + SYSTEMDIAG.ReadSerialNumber(rfRDBrick1Slot); 
    rfRD1Mux1PNSN  = SYSTEMDIAG.ReadPartNumber( rfRDBrick1Slot, 0x11)  + " " + SYSTEMDIAG.ReadSerialNumber( rfRDBrick1Slot, 0x11);         //RD Brick 1 Mux Module 1 Part Number
    rfRD1Port1PNSN = SYSTEMDIAG.ReadPartNumber( rfRDBrick1Slot, 0x12)  + " " + SYSTEMDIAG.ReadSerialNumber( rfRDBrick1Slot, 0x12);         //RD Brick 1 Port Module 1 Part Number
    rfRD1Port2PNSN = SYSTEMDIAG.ReadPartNumber( rfRDBrick1Slot, 0x13)  + " " + SYSTEMDIAG.ReadSerialNumber( rfRDBrick1Slot, 0x13);         //RD Brick 1 Port Module 2 Part Number
    rfRD1Mux2PNSN  = SYSTEMDIAG.ReadPartNumber( rfRDBrick1Slot, 0x14)  + " " + SYSTEMDIAG.ReadSerialNumber( rfRDBrick1Slot, 0x14);         //RD Brick 1 Mux Module 2 Part Number
    rfRD1Port3PNSN = SYSTEMDIAG.ReadPartNumber( rfRDBrick1Slot, 0x15)  + " " + SYSTEMDIAG.ReadSerialNumber( rfRDBrick1Slot, 0x15);         //RD Brick 1 Port Module 3 Part Number
    rfRD1Port4PNSN = SYSTEMDIAG.ReadPartNumber( rfRDBrick1Slot, 0x16)  + " " + SYSTEMDIAG.ReadSerialNumber( rfRDBrick1Slot, 0x16);         //RD Brick 1 Port Module 4 Part Number
    rfRD1Mux3PNSN  = SYSTEMDIAG.ReadPartNumber( rfRDBrick1Slot, 0x17)  + " " + SYSTEMDIAG.ReadSerialNumber( rfRDBrick1Slot, 0x17);         //RD Brick 1 Mux Module 5 Part Number
   // cout <<"RD Brick1 PN SN: " <<  rfRD1PNSN    <<". Mux1: "  << rfRD1Mux1PNSN  << ". Port1: " << rfRD1Port1PNSN  <<   ". Port2: "<< rfRD1Port2PNSN << ". Mux2: " <<  rfRD1Mux2PNSN   <<". Port3: "<< rfRD1Port3PNSN << ". Port4: " << rfRD1Port4PNSN<< ". Mux3: "<< rfRD1Mux3PNSN << endl;

    if (rdNumBricks == 2)//RD Brick 2
    {
        rfRD2PNSN      = SYSTEMDIAG.ReadPartNumber(rfRDBrick2Slot) + " " + SYSTEMDIAG.ReadSerialNumber(rfRDBrick2Slot);
        rfRD2Mux1PNSN  = SYSTEMDIAG.ReadPartNumber( rfRDBrick2Slot, 0x11)  + " " + SYSTEMDIAG.ReadSerialNumber( rfRDBrick1Slot + 1, 0x11);         //RD Brick 2 Mux Module 1 Part Number
        rfRD2Port1PNSN = SYSTEMDIAG.ReadPartNumber( rfRDBrick2Slot, 0x12)  + " " + SYSTEMDIAG.ReadSerialNumber( rfRDBrick1Slot + 1, 0x12);         //RD Brick 2 Port Module 1 Part Number
        rfRD2Port2PNSN = SYSTEMDIAG.ReadPartNumber( rfRDBrick2Slot, 0x13)  + " " + SYSTEMDIAG.ReadSerialNumber( rfRDBrick1Slot + 1, 0x13);         //RD Brick 2 Port Module 2 Part Number
        rfRD2Mux2PNSN  = SYSTEMDIAG.ReadPartNumber( rfRDBrick2Slot, 0x14)  + " " + SYSTEMDIAG.ReadSerialNumber( rfRDBrick1Slot + 1, 0x14);         //RD Brick 2 Mux Module 2 Part Number
        rfRD2Port3PNSN = SYSTEMDIAG.ReadPartNumber( rfRDBrick2Slot, 0x15)  + " " + SYSTEMDIAG.ReadSerialNumber( rfRDBrick1Slot + 1, 0x15);         //RD Brick 2 Port Module 3 Part Number
        rfRD2Port4PNSN = SYSTEMDIAG.ReadPartNumber( rfRDBrick2Slot, 0x16)  + " " + SYSTEMDIAG.ReadSerialNumber( rfRDBrick1Slot + 1, 0x16);         //RD Brick 2 Port Module 4 Part Number
        rfRD2Mux3PNSN  = SYSTEMDIAG.ReadPartNumber( rfRDBrick2Slot, 0x17)  + " " + SYSTEMDIAG.ReadSerialNumber( rfRDBrick1Slot + 1, 0x17);         //RD Brick 2 Mux Module 13 Part Number
       // cout <<"RD Brick2 PN SN: " <<  rfRD1PNSN    <<". Mux1: "  << rfRD1Mux1PNSN  << ". Port1: " << rfRD1Port1PNSN  <<   ". Port2: "<< rfRD1Port2PNSN << ". Mux2: " <<  rfRD1Mux2PNSN   <<". Port3: "<< rfRD1Port3PNSN << ". Port4: " << rfRD1Port4PNSN<< ". Mux3: "<< rfRD1Mux3PNSN << endl;
    }

  //  cout <<"Adding RD Brick2 PN SN: " <<  rfRD1PNSN    <<". Mux1: "  << rfRD1Mux1PNSN  << ". Port1: " << rfRD1Port1PNSN  <<   ". Port2: "<< rfRD1Port2PNSN << ". Mux2: " <<  rfRD1Mux2PNSN   <<". Port3: "<< rfRD1Port3PNSN << ". Port4: " << rfRD1Port4PNSN<< ". Mux3: "<< rfRD1Mux3PNSN << " to the Calfile." <<endl;
    pRFMUXCalObj->addExtraRecord("RD8 B1 PN SN", string(rfRD1PNSN));
    pRFMUXCalObj->addExtraRecord("RD8 B1 Mux1 PN/SN", string(rfRD1Mux1PNSN));
    pRFMUXCalObj->addExtraRecord("RD8 B1 Port1 PN/SN", string(rfRD1Port1PNSN));
    pRFMUXCalObj->addExtraRecord("RD8 B1 Port2 PN/SN", string(rfRD1Port2PNSN));
    pRFMUXCalObj->addExtraRecord("RD8 B1 Mux2 PN/SN", string(rfRD1Mux2PNSN));
    pRFMUXCalObj->addExtraRecord("RD8 B1 Port3 PN/SN", string(rfRD1Port3PNSN));
    pRFMUXCalObj->addExtraRecord("RD8 B1 Port4 PN/SN", string(rfRD1Port4PNSN));
    pRFMUXCalObj->addExtraRecord("RD8 B1 Mux3 PN/SN", string(rfRD1Mux3PNSN));

    if (rdNumBricks == 2)
    {
     //   cout <<"Adding RD Brick2 PN SN: " <<  rfRD2PNSN    <<". Mux1: "  << rfRD2Mux1PNSN  << ". Port1: " << rfRD2Port1PNSN  <<   ". Port2: "<< rfRD2Port2PNSN << ". Mux2: " <<  rfRD2Mux2PNSN   <<". Port3: "<< rfRD2Port3PNSN << ". Port4: " << rfRD2Port4PNSN<< ". Mux3: "<< rfRD2Mux3PNSN << " to the Calfile." <<endl;
        pRFMUXCalObj->addExtraRecord("RD8 B2 PN/SN", string(rfRD2PNSN));
        pRFMUXCalObj->addExtraRecord("RD8 B2 Mux1 PN/SN", string(rfRD2Mux1PNSN));
        pRFMUXCalObj->addExtraRecord("RD8 B2 Port1 PN/SN", string(rfRD2Port1PNSN));
        pRFMUXCalObj->addExtraRecord("RD8 B2 Port2 PN/SN", string(rfRD2Port2PNSN));
        pRFMUXCalObj->addExtraRecord("RD8 B2 Mux2 PN/SN", string(rfRD2Mux2PNSN));
        pRFMUXCalObj->addExtraRecord("RD8 B2 Port3 PN/SN", string(rfRD2Port3PNSN));
        pRFMUXCalObj->addExtraRecord("RD8 B2 Port4 PN/SN", string(rfRD2Port4PNSN));
        pRFMUXCalObj->addExtraRecord("RD8 B2 Mux3 PN/SN", string(rfRD2Mux3PNSN));
    }


    //RFMux brick 1
    if (muxNumModules > 0 )
    {
      //  cout<<"Adding Mux Brick 1 PN: " << rfMux1PNSN   << ". Mod 1 PN: " << rfMuxMod1PNSN  << ". Mod 2 PN SN: " << rfMuxMod2PNSN  <<   " to Calfile." << endl;
        pRFMUXCalObj->addExtraRecord("RFMux Brick1 PN/SN", string(rfMux1PNSN));
        pRFMUXCalObj->addExtraRecord("RFMux Module1 PN/SN", string(rfMuxMod1PNSN));
        pRFMUXCalObj->addExtraRecord("RFMux Module3 PN/SN", string(rfMuxMod3PNSN));
    }

    //RFMux brick 2
    if (muxNumModules == 4) 
    {
       // cout<<"Adding Module3 PN SN: " << rfMuxMod3PNSN  << ". Mod 4 PN SN: " << rfMuxMod4PNSN   << " to Calfile." << endl; 

        pRFMUXCalObj->addExtraRecord("RFMux Module2 PN/SN", string(rfMuxMod2PNSN));
        pRFMUXCalObj->addExtraRecord("RFMux Module4 PN/SN", string(rfMuxMod4PNSN));
    }
}//Update Calfile serial numbers



















// Check that the Autoloadbord 10MHz cable is connected
// Modeled after the checker PortModule task IF_RF distribution test
//--------------------------------------------------------------------------------------------------------
bool RFMUXBase::CheckAutoLB10MHzCable()
{
    RFMUX_TRACE("RFMUXBase::CheckAutoLB10MHzCable()", "ENTER")
    bool rtnBool = true;

    // Connect the Autoloadboard External Source to the port digitizer.
    // Make the resolution binwidth small so if the 10MHz cable is not connected the signal will not be in the correct bin.
    FloatS srcLevel = 0.0;
    FloatS LOOffset = 1.1010e6;
    FloatS limitTarget = -40.0;
    FloatS limitLow = -70.0;
    FloatS limitHigh = -25.0;
    IntS defaultPort = 1;
    IntS numDigits = 2;
    FloatS digSampleRate =  4.096e6;
    UnsignedS numOfsamples = 4096;
    UnsignedS sampleBin = 1101;
    PinM pinMsr = IsDMDx ? "Slot20_RF_1" : "Slot228_RF_1";
    RFMUX_TRACE("pinMsr", pinMsr)
    UnsignedS brickIndex = 1;
    UnsignedS  portModuleIndex = 1;

    RFMUX_TRACE("RF.DefineSetup(\"CheckAutoLBSetup\", pinMsr, RF_MEASURE);", "CALL")
    RF.DefineSetup("CheckAutoLBSetup", pinMsr, RF_MEASURE);

    RFMUX_TRACE("RF.ResolveSetup(\"CheckAutoLBSetup\");", "CALL")
    RF.ResolveSetup("CheckAutoLBSetup");

    RFMUX_TRACE("RF.GetSetupResolved(\"CheckAutoLBSetup\", pinMsr, RF_MEASURE);", "CALL")
    if ( RFDIAG.GetSetupResolved()==false )
      throw TaskIncompleteException( "CheckAutoLB10MHzCableSourceFactors is invalid" );

    RFMUX_TRACE("RF.SelectSetup(\"CheckAutoLBSetup\");", "CALL")
    RF.SelectSetup("CheckAutoLBSetup");

    //Setup Measure for 8GHz
    FloatS msrFreq = 6e9;
    RFMUX_TRACE("RF.SetMeasureUser(pinMsr, RF_SCALAR, 0.0, msrFreq, LOOffset, RF_FILTER_BAND_PASS, 1.0e6, 200.0e6);", "CALL")
    if(!using_sim) RF.SetMeasureUser(pinMsr, RF_SCALAR, 0.0, msrFreq, LOOffset, RF_FILTER_BAND_PASS, 1.0e6, 7.0e6);
    RF.Prepare();
    
    //Setup the Measure path
    RFMUX_TRACE("RFDIAG.SetPortRcvInput(brickIndex, portModuleIndex, 1, RF_PORT_RCV_MODE_SCALAR, 0.0, false);", "CALL")
    if(!using_sim) RFDIAG.SetPortRcvInput(brickIndex, portModuleIndex, 1, RF_PORT_RCV_MODE_SCALAR, 0.0, false);

    RFMUX_TRACE("RFDIAG.SetPortRcvIF(brickIndex, portModuleIndex, RF_PORT_DIPLEXER_7MHZ, 0.0, RF_PORT_FILTER_BP_1MHZ);", "CALL")
    if(!using_sim) RFDIAG.SetPortRcvIF(brickIndex, portModuleIndex, RF_PORT_DIPLEXER_7MHZ, 0.0, RF_PORT_FILTER_BP_1MHZ);

    TIME.Wait(1e-3); //Wait for the measure to be ranging correctly
    
    //Select the External Source to 10.7Ghz
    srcLevel = 0.0;
    RFMUX_TRACE("RF.ConnectAutoCalLoadBoard(pinMsr, RF_AUTOCAL_EXTERNAL_SOURCE);", "CALL")
    if(!using_sim) RF.ConnectAutoCalLoadBoard(pinMsr, RF_AUTOCAL_EXTERNAL_SOURCE);

    RFMUX_TRACE("RF.SetAutoCalLoadBoardExternalSource(srcLevel, msrFreq);", "CALL")
    if(!using_sim) RF.SetAutoCalLoadBoardExternalSource(srcLevel, msrFreq);

    RFMUX_TRACE("RF.SetAutoCalLoadBoardExternalSourceOn();", "CALL")
    if(!using_sim) RF.SetAutoCalLoadBoardExternalSourceOn();
    if(!using_sim) TIME.Wait(ALBConnectDelay);
    TIME.Wait(1.0);  //Vaunix is slow, wait for it to wake up    

    //Measure the External Source with Digitizer at specified bin
    RFMUX_TRACE("GetMeasure_dbM(pinMsr, digSampleRate, numOfsamples, sampleBin);", "CALL")
    double msrReading =  GetMeasure_dbM(pinMsr, digSampleRate, numOfsamples, sampleBin);
    RFMUX_TRACE("msrReading",  msrReading)


    GetTaskLimits(StringS("CHK_ALB_10MHZ_CABLE_SRC_LEVEL"), limitTarget, limitLow, limitHigh, 0.0, 0.0, 0.0);
    RFMUX_TRACE("limitTarget",  limitTarget)
    RFMUX_TRACE("limitLow",  limitLow)
    RFMUX_TRACE("limitHigh",  limitHigh)

    srcLevel = -17.0 + limitTarget - msrReading;
    if(srcLevel > maxGeneratorLevel) srcLevel = maxGeneratorLevel;
    if(srcLevel < minGeneratorLevel) srcLevel = minGeneratorLevel;
    RFMUX_TRACE("srcLevel",  srcLevel)

    // Check against the limits
    IF_TESTER if(srcLevel > limitHigh || srcLevel < limitLow)
    {
        RFMUX_TRACE("-F-    Failing Vaunix Source Ref Measurement. Check 10Mhz Reference Clock.", "")
        rtnBool = false;
    }

    RF.Terminate(pinMsr);
    RF.DeleteSetup("CheckAutoLBSetup");
    ResetMuxesAndPorts();

    // Park the External Source and turn it OFF
//    RFMUX_TRACE_COUT << "RF.SetAutoCalLoadBoardExternalSource(" << parkVaunixLevel << ",6.0e9) "  << std::endl;
//    IF_TESTER RF.SetAutoCalLoadBoardExternalSource(parkVaunixLevel, 6.0e9);    
//    RFMUX_TRACE_COUT << "RF.SetAutoCalLoadBoardExternalSourceOff "  << std::endl;
//    IF_TESTER TIME.Wait( ExtSourceDelay );
//    IF_TESTER RF.SetAutoCalLoadBoardExternalSourceOff();
//    if(!using_sim) TIME.Wait(2e-3);
//    RFMUX_TRACE("AutoCalLbStatus",  RFMUXBase::AutoCalLbStatus)

    RFMUX_TRACE("RFMUXBase::CheckAutoLB10MHzCable()", "EXIT")
    return( rtnBool );
}

//--------------------------------------------------------------------------------------------------------
FloatS RFMUXBase::GetMeasure_dbM(PinM pinMsr, FloatS digSampleRate, UnsignedS numOfsamples, UnsignedS sampleBin)
{
    RFMUX_TRACE("RFMUXBase::GetMeasure_dbM()", "ENTER")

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
    if(!using_sim) TIME.Wait(AdjPortDelay);
    if(!using_sim) RF.ReadFrequencyDomain(pinMsr, RF_LOG_DBM, RF_DATA_RAW, dataArray1, UTL_VOID/*simdata*/);

    RFMUX_TRACE("RFMUXBase::GetMeasure_dbM()", "EXIT")
    return dataArray1[SITE_1][sampleBin];
}










// Used by TaskSetup in REDDRAGONCalSetup and REDDRAGONVerifySetup
// Returns Pass/Fail
BoolS RFMUXBase::CheckTempMonitors()
{
    //################          RFMux Temperatures        #############################
    StringS1D monNames(2); 
    monNames[0] = "BRICK_ADC_Temp_Monitor";
    monNames[1] = "BRICK_Temp_Monitor";
    FloatS monVal(0);
    RFBrickMonitorS monitor;
    FloatS limitTarget(0), limitLow(0), limitHigh(0);

    RFMuxMonitorS muxMonitors[4];
    muxMonitors[0] = RF_MUX_TEMP_1;
    muxMonitors[1] = RF_MUX_TEMP_2;
    muxMonitors[2] = RF_MUX_HUMIDITY_1;
    muxMonitors[3] = RF_MUX_HUMIDITY_2;

    StringS1D muxMonitorNames(4);
    muxMonitorNames[0] = "RF_MUX_TEMP_1";
    muxMonitorNames[1] = "RF_MUX_TEMP_2";
    muxMonitorNames[2] = "RF_MUX_HUMIDITY_1";
    muxMonitorNames[3] = "RF_MUX_HUMIDITY_2";

    RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX);            
    int brickIndex = 1;    //Always 1 for PortMux 
    PinM testPin = GetFirstPinForBrick(brickIndex); 
     //Read the monitors on the MSB Board
    for (int monIndex = 0; monIndex < 2; ++monIndex)
    {
        monitor = (RFBrickMonitorS) (monIndex + 8);
        UnsignedS testID =  2000000  + monIndex;
        monVal = RFDIAG.ReadBrickMonitor(RF_BRICK(brickIndex), monitor);
        StringS commentString = "Brick" + CONV.IntToString(brickIndex)  + ". " +  monNames[monIndex];
        GetTaskLimits(monNames[monIndex], limitTarget, limitLow, limitHigh,  limitTarget, limitLow, limitHigh);
        TaskPass &= pDatalogger->DLog(testID, testPin , monVal,  limitTarget,  limitLow,  limitHigh, DLOG_SCALE_NONE,  DLOG_UNIT_DEGREE,  commentString, 3); 
    }

    int numMuxModules = RFDIAG.GetNumModules(RF_BRICK_1);
    //Module 1
    for (int monIndex = 0; monIndex < 4; ++monIndex)
    {
        monVal = RFDIAG.ReadMuxMonitor (brickIndex, 1, muxMonitors[monIndex]);
        UnsignedS testID =  2000000  + 10 + monIndex;
        DLOG_UNIT_ENUM testUnit = (monIndex > 1) ?  DLOG_UNIT_PERCENT : DLOG_UNIT_DEGREE; 
        GetTaskLimits(muxMonitorNames[monIndex], limitTarget, limitLow, limitHigh,  limitTarget, limitLow, limitHigh);
        StringS commentString = "Brick" + CONV.IntToString(brickIndex) +". Module"+CONV.IntToString(1) + ". " +  muxMonitorNames[monIndex];
        TaskPass &= pDatalogger->DLog(testID, testPin , monVal,  limitTarget,  limitLow,  limitHigh, DLOG_SCALE_NONE,  testUnit,  commentString, 3);
    }//monIndex


    //Module 3
    for (int monIndex = 0; monIndex < 4; ++monIndex)
    {
        monVal = RFDIAG.ReadMuxMonitor (brickIndex, 3, muxMonitors[monIndex]);
        UnsignedS testID =  2000000  + 20 + monIndex;
        DLOG_UNIT_ENUM testUnit = (monIndex > 1) ?  DLOG_UNIT_PERCENT : DLOG_UNIT_DEGREE; 
        GetTaskLimits(muxMonitorNames[monIndex], limitTarget, limitLow, limitHigh,  limitTarget, limitLow, limitHigh);
        StringS commentString = "Brick" + CONV.IntToString(brickIndex) +". Module"+CONV.IntToString(3) + ". " +  muxMonitorNames[monIndex];
        TaskPass &= pDatalogger->DLog(testID, testPin , monVal,  limitTarget,  limitLow,  limitHigh, DLOG_SCALE_NONE,  testUnit,  commentString, 3);
    }//monIndex


    if (numMuxModules ==4)
    {
        //Module 2
        for (int monIndex = 0; monIndex < 4; ++monIndex)
        {
            monVal = RFDIAG.ReadMuxMonitor (brickIndex, 2, muxMonitors[monIndex]);
            UnsignedS testID =  2000000  + 30 + monIndex;
            DLOG_UNIT_ENUM testUnit = (monIndex > 1) ?  DLOG_UNIT_PERCENT : DLOG_UNIT_DEGREE; 
            GetTaskLimits(muxMonitorNames[monIndex], limitTarget, limitLow, limitHigh,  limitTarget, limitLow, limitHigh);
            StringS commentString = "Brick" + CONV.IntToString(brickIndex) +". Module"+CONV.IntToString(2) + ". " +  muxMonitorNames[monIndex];
            TaskPass &= pDatalogger->DLog(testID, testPin , monVal,  limitTarget,  limitLow,  limitHigh, DLOG_SCALE_NONE,  testUnit,  commentString, 3);
        }//monIndex

        //Module 4
        for (int monIndex = 0; monIndex < 4; ++monIndex)
        {
            monVal = RFDIAG.ReadMuxMonitor (brickIndex, 4, muxMonitors[monIndex]);
            UnsignedS testID =  2000000  + 40 + monIndex;
            DLOG_UNIT_ENUM testUnit = (monIndex > 1) ?  DLOG_UNIT_PERCENT : DLOG_UNIT_DEGREE; 
            GetTaskLimits(muxMonitorNames[monIndex], limitTarget, limitLow, limitHigh,  limitTarget, limitLow, limitHigh);
            StringS commentString = "Brick" + CONV.IntToString(brickIndex) +". Module"+CONV.IntToString(4) + ". " +  muxMonitorNames[monIndex];
            TaskPass &= pDatalogger->DLog(testID, testPin , monVal,  limitTarget,  limitLow,  limitHigh, DLOG_SCALE_NONE,  testUnit,  commentString, 3);
        }//monIndex
    }



    //################          RD Temperatures        #############################
    RFMUX_TRACE("RFMUXBase::CheckRDTempMonitors", "ENTER")
    RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON); //RF_SYSTEM_RFMUX
    int             testID;
    FloatS          value;
    FloatS          expected;
    FloatS          loLimit;
    FloatS          hiLimit;
    StringS         commentString;
    int             numDigits = 3;
    PinM            rfPin;
	BoolS           LocalPass = true;

    StringS     MuxLabel[3] = { "Mux A", "Mux B", "LO Mux"};
    for( int brickNum = 1; brickNum <= 2; ++brickNum )
    {
        if (RFDIAG.GetBrickSlot((RF_BRICK)brickNum) == -1)
            continue;
            
        rfPin = GetFirstPinForRDBrick(brickNum);

        // Get Port Module Temperatures
        for( int ModuleNum = 1; ModuleNum <= 4 ;ModuleNum++ )
        {

            testID = 10000*brickNum + 1000*ModuleNum + 200;
            IF_TESTER TIME.Wait(10e-3);
            value = RFDIAG.ReadPortMonitor (brickNum, ModuleNum, RF_PORT_TEMP_4);
            GetTaskLimits ("RF_PORT_TEMP_4", expected, loLimit, hiLimit,  expected, loLimit, hiLimit);
            IO.Print(commentString, "RF_PORT_TEMP_4, PortModule%i, Brick%i", (UnsignedS)ModuleNum, (UnsignedS)brickNum );
            LocalPass &= RFMUXBase::pDatalogger->DLog( testID, 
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




























    RFMUX_TRACE("RFMUXBase::CheckRDTempMonitors", "EXIT")
    RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX);
	return LocalPass;		
		
} // RFMUXBase::CheckTempMonitors

// Check the SGS Kernal Version as read in Inventory.
// Call this from DCVTaskExecute method of the Cal/Check/Verify Setup tasks
// Returns Pass/Fail
//--------------------------------------------------------------------------------------------------------
BoolS RFMUXBase::CheckSGSKernalVersion(PinM rfPin)
{
    RFMUX_TRACE("RFMUXBase::CheckSGSKernalVersion", "ENTER")

    int             testID = 45000;
    FloatS          value = SGSKernalVersion;
    FloatS          expected = 3.0;
    FloatS          loLimit = 3.0;
    FloatS          hiLimit = 100.0;
    StringS         commentString = "SGS Kernal Version";
    int             numDigits = 3;
    BoolS           LocalPass = true;

    DcvDlogControl::SetStdfEnable(false);
    RFMUX_TRACE("RFMUXBase::CheckSGSKernalVersion()", "")
    LocalPass &= RFMUXBase::pDatalogger->DLog(testID,
                                  rfPin,
                                  using_sim ? expected : value,
                                  expected,
                                  loLimit,
                                  hiLimit,
                                  DLOG_SCALE_NONE,
                                  DLOG_UNIT_NONE,
                                  commentString,
                                  numDigits);

    RFMUX_TRACE("RFMUXBase::CheckSGSKernalVersion", "EXIT")
    DcvDlogControl::SetStdfEnable(true);

    return LocalPass;

} // RFMUXBase::CheckSGSKernalVersion()


//--------------------------------------------------------------------------------------------------------
void  RFMUXBase::StartTaskTimeTrace()
{

    time(&TaskStartTime);

} // TaskTimeStart

//--------------------------------------------------------------------------------------------------------
void  RFMUXBase::EndTaskTimeTrace()
{
    char taskName[256];
    strncpy(taskName, GetExternalName(), 255);
    time(&TaskEndTime);
    double taskTime = difftime(TaskEndTime, TaskStartTime);
    if(TimeTrace == true) RFMUXBase::pDatalogger->DLogTestMessage(1, "%s time = %f\n", taskName, taskTime);

} // TaskTimeEnd
#ifdef UNUSED_CODE
//--------------------------------------------------------------------------------------------------------
bool RFMUXBase::RFAutoLBCalFolderExists()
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

void RFMUXBase::dlog_inventory()
{
    IF_TESTER RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);

    PinM fillerPin = GetFirstPinForBrick(1);
    int listsize = listOfTestID.GetSize() - 1;
    //dlogging all
    for (int i = 0; i < listsize; i++)
    {
        RFMUXBase::pDatalogger->DLog(listOfTestID[i], fillerPin, 0.0, 0.0, 0.0, 0.0, DLOG_SCALE_NONE, DLOG_UNIT_NONE, listOfCommentStrings[i]);    
    }
    IF_TESTER RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX);

}



//--------------------------------------------------------------------------------------------------------
//Dlog the x series hardware
void RFMUXBase::X_Series_Inventory()
{
    RFMUX_TRACE("RFMUXBase::X_Series_Inventory", "ENTER")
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
    RFMUXBase::AutocalPN = StringS(partNum.c_str());
    RFMUXBase::AutocalSN = StringS(serialNum.c_str());

    // need to be in RD system mode to get AWG info
    RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);

    for (int awgSlotIndex = 1; awgSlotIndex <= maxNumAwgSlots; awgSlotIndex++)
    {
        //Skip empty slots
        RFMUX_TRACE("awgTesterBusSlot = RFDIAG.GetAWGSlot(awgSlotIndex);", "CALL")
        IntS awgTesterBusSlot = RFDIAG.GetAWGSlot(awgSlotIndex);  // REDDRAGON xseries slots {9,10,13,21};

        RFMUX_TRACE("awgSlotIndex", awgSlotIndex)
        RFMUX_TRACE("awgTesterBusSlot", awgTesterBusSlot)
        if (awgTesterBusSlot < 0)
        {
            continue;
        }

        //Only dlog header for First AWG found
        if (!foundFirstAWG)
        {
            dlogMessage = StringS("***************************          AWG          ******************************\n");
            RFMUXBase::pDatalogger->DLogTestMessage(1, dlogMessage);
            foundFirstAWG = true;
        }

        RFMUX_TRACE("Reading Part Number for awgTesterBusSlot ", awgTesterBusSlot)
        readString = SYSTEMDIAG.ReadPartNumber(awgTesterBusSlot);
        readPN = readString.Substring(0, 8);

        // filler values for dlog for P/N and S/N
        int testPNSNID = 10000 * awgSlotIndex;
        if ((readPN == "974-1157") || (readPN == "982-1157"))
        {
            //found Valid AWG
            SWGsAreInstalled = true;

            dlogMessage = StringS("Slot ") + awgTesterBusSlot + StringS("\n");
            RFMUXBase::pDatalogger->DLogTestMessage(1, dlogMessage);

            // Part Number
            RFMUX_TRACE("Reading AWGHSB Part Number", "CALL")
            dlogMessage = StringS("\tSWGHSB Part Number    ") + SYSTEMDIAG.ReadPartNumber(awgTesterBusSlot) + StringS("\n");
            RFMUXBase::pDatalogger->DLogTestMessage(1, dlogMessage);
            
            StringS dlogpn = SYSTEMDIAG.ReadPartNumber(awgTesterBusSlot);
            
            // Serial Number
            RFMUX_TRACE("Reading AWGHSB Serial Number", "")
            dlogMessage = StringS("\tSWGHSB Serial Number  ") + SYSTEMDIAG.ReadSerialNumber(awgTesterBusSlot) + StringS("\n");
            
            RFMUXBase::pDatalogger->DLogTestMessage(1, dlogMessage);

            StringS dlogsn = SYSTEMDIAG.ReadSerialNumber(awgTesterBusSlot);
            
            StringS pnsnComment = StringS("SWGHSB_PN_") + dlogpn + StringS("_SN_") + dlogsn;
            listOfCommentStrings[listSize - 1] = pnsnComment;
            listOfCommentStrings.Resize(listSize + 1);
            
            listOfTestID[listSize - 1] = testPNSNID;
            listOfTestID.Resize(++listSize);
            
            //Board Version
            RFMUX_TRACE("Reading AWGHSB Board Version", "")
            dlogMessage = StringS("\tSWGHSB Board Version  ") + SYSTEMDIAG.ReadBoardVersion(awgTesterBusSlot) + StringS("\n");
            RFMUXBase::pDatalogger->DLogTestMessage(1, dlogMessage);

            //Board Revision
            RFMUX_TRACE("Reading AWGHSB Board Revision", "")
            dlogMessage = StringS("\tSWGHSB Board Revision ") + SYSTEMDIAG.ReadBoardRevision(awgTesterBusSlot) + StringS("\n");
            RFMUXBase::pDatalogger->DLogTestMessage(1, dlogMessage);

            //FPGA Revisiom
            RFMUX_TRACE("Reading AWGHSB FPGA Revision", "")
            LTXC::Core::Instrument *awg(LTXC::Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(awgTesterBusSlot));
            unsigned int FPGA_Revision = awg->getModule("AWGHSB").getFpga("AWGHSB_BI").getDesignRev();
            RFMUXBase::pDatalogger->DLogTestMessage(1, "\tSWGHSB FPGA Revision  %d\n", FPGA_Revision);

            //Calibration State
            RFMUX_TRACE("Reading AWGHSB Calibration State", "CALLS")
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
            RFMUXBase::pDatalogger->DLogTestMessage(1, dlogMessage);
        }

        else if (readPN == "118-8431")
        {
            dlogMessage = StringS("Slot ") + awgTesterBusSlot + StringS("\n");
            RFMUXBase::pDatalogger->DLogTestMessage(1, dlogMessage);
            
            testPNSNID += 100;
            // Part Number
            RFMUX_TRACE("Reading AWGKS Part Number", "CALL")
            dlogMessage = StringS("\tAWGKS Part Number     ") + SYSTEMDIAG.ReadPartNumber(awgTesterBusSlot) + StringS("\n");
            RFMUXBase::pDatalogger->DLogTestMessage(1, dlogMessage);
            
            StringS dlogpn = SYSTEMDIAG.ReadPartNumber(awgTesterBusSlot);

            // Serial Number
            StringS serialNumber = SYSTEMDIAG.ReadSerialNumber(awgTesterBusSlot);
            if (serialNumber == "")
                serialNumber = "N/A";
            dlogMessage = StringS("\tAWGKS Serial Number   ") + serialNumber + StringS("\n");
            RFMUXBase::pDatalogger->DLogTestMessage(1, dlogMessage);
            RFMUXBase::pDatalogger->DLogTestMessage(1, "\n");
            
            StringS pnsnComment = StringS("AWGKS_PN_") + dlogpn + StringS("_SN_") + serialNumber;
            listOfCommentStrings[listSize - 1] = pnsnComment;
            listOfCommentStrings.Resize(listSize + 1);
            
            listOfTestID[listSize - 1] = testPNSNID;
            listOfTestID.Resize(++listSize);
        }
        else
        {
            RFMUX_TRACE("Reading Unknown Instrument Part Number", "CALL")
            dlogMessage = StringS("\tUnknown Instrument Part Number    ") + SYSTEMDIAG.ReadPartNumber(awgTesterBusSlot) + StringS("\n");
            RFMUXBase::pDatalogger->DLogTestMessage(1, dlogMessage);
            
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
            RFMUX_TRACE("Reading MMW_SLOT Slot Number", "CALL")
            dlogMessage = StringS("Slot ") + thIndexSlot + StringS("\n");
            RFMUXBase::pDatalogger->DLogTestMessage(1, dlogMessage);
            
            // Part Number
            RFMUX_TRACE("Reading MMW_SLOT Part Number", "CALL")
            dlogMessage = StringS("\tMMW_SLOT Part Number    ") + readString + StringS("\n");
            RFMUXBase::pDatalogger->DLogTestMessage(1, dlogMessage);
            
            // Serial Number
            StringS serialNumber = SYSTEMDIAG.GetInstrumentSerialNumber(thIndex);
            if (serialNumber == "") 
                serialNumber = "N/A";
            dlogMessage = StringS("\tMMW_SLOT Serial Number  ") + serialNumber + StringS("\n");
            RFMUXBase::pDatalogger->DLogTestMessage(1, dlogMessage);
            
            StringS pnsnComment = StringS("MMW_SLOT_PN_") + readString + StringS("_SN_") + serialNumber;
            listOfCommentStrings[listSize - 1] = pnsnComment;
            listOfCommentStrings.Resize(listSize + 1);
            
            //Board Version
            RFMUX_TRACE("Reading MMW_SLOT Board Version", "")
            dlogMessage = StringS("\tMMW_SLOT Board Version  ") + SYSTEMDIAG.ReadBoardVersion(thIndex) + StringS("\n");
            RFMUXBase::pDatalogger->DLogTestMessage(1, dlogMessage);

            //Board Revision
            RFMUX_TRACE("Reading MMW_SLOT Board Revision", "")
            dlogMessage = StringS("\tMMW_SLOT Board Revision ") + SYSTEMDIAG.ReadBoardRevision(thIndex) + StringS("\n");
            RFMUXBase::pDatalogger->DLogTestMessage(1, dlogMessage);

            //FPGA Revision
            RFMUX_TRACE("Reading MMW_SLOT FPGA Revision", "")
            LTXC::Core::Instrument *mmw(LTXC::Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(thIndex));
            unsigned int FPGA_Revision = mmw->getModule("MMW_SLOT").getFpga("MMW_SLOT_BI").getDesignRev();
            RFMUXBase::pDatalogger->DLogTestMessage(1, "\tMMW_SLOT FPGA Revision  %d\n\n", FPGA_Revision);
        }
    }


    dlogMessage = StringS("***************************          DIG          ******************************\n");
    RFMUXBase::pDatalogger->DLogTestMessage(1, dlogMessage);

    LTXC::Cosmos::BitMask wdspSlots;
    LTXC::Cosmos::BitMask dighbSlots;
    wdspSlots = RFMUXFunctions::GetDigSlots(WdspHwType);
    dighbSlots = RFMUXFunctions::GetDigSlots(DigHBHwType);
    LTXC::Cosmos::BitMask allDigSlots = wdspSlots | dighbSlots;
    if (RfmuxTrace) std::cout << "wdspSlots: " << wdspSlots << " dighbSlots: " << dighbSlots << " allDigSlots: " << allDigSlots << std::endl;

    for (Cosmos::BitMask::iterator iter(allDigSlots.begin()); iter != allDigSlots.end(); iter++)
    {
      int digSlot(*iter);

      BoolS slotValid(false);
      StringS1D htInfo = SYS.GetHardwareType(digSlot, slotValid);
      StringS digType = htInfo[0];
      //StringS digType = (currentSlot.hasIntersect(wdspSlots) ? WdspHwType : DigHBHwType);
      if (RfmuxTrace) std::cout << "Slot: " << digSlot << " digType: " << digType<< std::endl;
      
      RFMUX_TRACE("DLog Slot Number", "DETERMINE")
      dlogMessage = StringS("Slot ") + IntS(digSlot) +  StringS("\n");
      RFMUXBase::pDatalogger->DLogTestMessage(1, dlogMessage);


      // filler values for dlog for P/N and S/N
      int testPNSNID = digSlot;
      
      // Part Number
      RFMUX_TRACE("Read and DLog Dig Part Number", "DETERMINE")
      dlogMessage = StringS("\t") + digType + StringS(" Part Number     ") + SYSTEMDIAG.ReadPartNumber(digSlot) + StringS("\n");
      RFMUXBase::pDatalogger->DLogTestMessage(1, dlogMessage);

      StringS dlogpn = SYSTEMDIAG.ReadPartNumber(digSlot);

      // Serial Number
      RFMUX_TRACE("Read and DLog Dig Serial Number", "DETERMINE")
      dlogMessage = StringS("\t") + digType + StringS(" Serial Number   ") + SYSTEMDIAG.ReadSerialNumber(digSlot) + StringS("\n");
      RFMUXBase::pDatalogger->DLogTestMessage(1, dlogMessage);
      
      StringS dlogsn = SYSTEMDIAG.ReadSerialNumber(digSlot);
      StringS pnsnComment = StringS("Dig_PN_") + dlogpn + StringS("_SN_") + dlogsn;
      listOfCommentStrings[listSize - 1] = pnsnComment;
      listOfCommentStrings.Resize(listSize + 1);
    
      listOfTestID[listSize - 1] = testPNSNID;
      listOfTestID.Resize(++listSize);

      //Board Version
      RFMUX_TRACE("Read and DLog Dig Board Version", "DETERMINE")
      dlogMessage = StringS("\t") + digType + StringS(" Board Version   ") + SYSTEMDIAG.ReadBoardVersion(digSlot) + StringS("\n");
      RFMUXBase::pDatalogger->DLogTestMessage(1, dlogMessage);

      //Board Revision
      RFMUX_TRACE("Read and DLog Dig BoardRevision", "DETERMINE")
      dlogMessage = StringS("\t") + digType + StringS(" Board Revision  ") + SYSTEMDIAG.ReadBoardRevision(digSlot) + StringS("\n");
      RFMUXBase::pDatalogger->DLogTestMessage(1, dlogMessage);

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
          RFMUXBase::pDatalogger->DLogTestMessage(1, dlogMessage);

          // Check Seg2, fpga revision
          Core::InstrumentModule &digSeg2Mod = digInstr->getModule(modNameSeg2);
          Core::Fpga &digSeg2Fpga(digSeg2Mod.getFpga(fpgaName));
          int fpgaRevSeg2(digSeg2Fpga.getDesignRev());  
          IO.Print(dlogMessage, "\t%s FPGA Revision Seg 2   %hu.%hu.%hu", digType,(UnsignedS)((fpgaRevSeg2 >> 16) & 0xFF), (UnsignedS)((fpgaRevSeg2 >> 8) & 0xFF), (UnsignedS)(fpgaRevSeg2 & 0xFF));
          RFMUXBase::pDatalogger->DLogTestMessage(1, dlogMessage);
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
    RFMUX_TRACE("RFDIAG.SendGeneratorCommand(RF_GENERATOR_5, RF_GENERATOR_ID);", "CALL")
    if(!using_sim) RFDIAG.SendGeneratorCommand(RF_GENERATOR_5, RF_GENERATOR_ID);

    RFMUX_TRACE("readString = RFDIAG.ReadGeneratorResponse(RF_GENERATOR_5);", "CALL")
    if(!using_sim) readString = RFDIAG.ReadGeneratorResponse(RF_GENERATOR_5);
    RFMUX_TRACE("readString", readString)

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
    RFMUX_TRACE("optString", optString)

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

    RFMUXBase::pDatalogger->DLogTestMessage(1, "SGS Kernal Information:");

    bool removeTempFile = true;
    char sgsDescription[512] = "Error - No SGS Host Info Found\n";
    FILE *fp;
    fp = fopen("/tmp/SGSVersionInfo.txt", "r");
    if(fp)
    {
        fgets(sgsDescription, 511, fp);
        fscanf(fp, "%f", &SGSKernalVersion); // note: SGSKernalVersion value is checked in DCV setup tasks by calling RFMUXBase::CheckSGSKernalVersion()
        fclose(fp);
    }
    else
    {
        // datalog message that temporary file could not be opened.
        RFMUXBase::pDatalogger->DLogTestMessage(1, "Internal Software error: Could not find or open temporary file /tmp/SGSVersionInfo.txt");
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
    RFMUXBase::pDatalogger->DLogTestMessage(1, dlogMessage);

    //*********************************************************************************************************************************************
    //***********************************                        REDDRAGON Bricks                        ******************************************
    //*********************************************************************************************************************************************
    dlogMessage = StringS("***************************     REDDRAGON Bricks  ******************************\n");
    RFMUXBase::pDatalogger->DLogTestMessage(1, dlogMessage);
    UnsignedS CAGE = 7;         /* Default Values For Brick / Module / Cage */
    static UnsignedS Slot, Offset, Module;
    static StringS  SerialNum, PartNum, BoardVer, BoardRev;

    RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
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
        RFMUXBase::pDatalogger->DLogTestMessage(1, dlogMessage);

        // filler values for dlog for P/N and S/N
        int testPNSNID = 100 * brickIndex;

        // Part Number
        dlogMessage = StringS("\tBrick Part Number ") + SYSTEMDIAG.ReadPartNumber(brickTesterBusSlot) + StringS("\n");
        RFMUXBase::pDatalogger->DLogTestMessage(1, dlogMessage);
        
        StringS dlogpn = SYSTEMDIAG.ReadPartNumber(brickTesterBusSlot);

        // Serial Number
        dlogMessage = StringS("\tBrick Serial Number ") + SYSTEMDIAG.ReadSerialNumber(brickTesterBusSlot) + StringS("\n");
        RFMUXBase::pDatalogger->DLogTestMessage(1, dlogMessage);
        
        StringS dlogsn = SYSTEMDIAG.ReadSerialNumber(brickTesterBusSlot);
        StringS pnsnComment = StringS("Brick_PN_") + dlogpn + StringS("_SN_") + dlogsn;
        listOfCommentStrings[listSize - 1] = pnsnComment;
        listOfCommentStrings.Resize(listSize + 1);
        
        listOfTestID[listSize - 1] = testPNSNID;
        listOfTestID.Resize(++listSize);
        
        //Board Version
        dlogMessage = StringS("\tBrick Version ") + SYSTEMDIAG.ReadBoardVersion(brickTesterBusSlot) + StringS("\n");
        RFMUXBase::pDatalogger->DLogTestMessage(1, dlogMessage);

        //Board Revisiom
        dlogMessage = StringS("\tBrick Revision ") + SYSTEMDIAG.ReadBoardRevision(brickTesterBusSlot) + StringS("\n");
        RFMUXBase::pDatalogger->DLogTestMessage(1, dlogMessage);

        // FPGA Revisiom
        dlogMessage = StringS("\tModule Controller FPGA Revision ") + RFDIAG.GetFPGARevision(brickIndex) + StringS("\n\n");
        RFMUXBase::pDatalogger->DLogTestMessage(1, dlogMessage);


        //**********************************************************************************************************************************************
        //***********************************                     REDDRAGON Modules                           ******************************************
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
                RFMUXBase::pDatalogger->DLogTestMessage( 1, dlogMessage );
                
                StringS dlogsn = SYSTEMDIAG.ReadSerialNumber(brickTesterBusSlot, Offset);
                
                dlogMessage = StringS("\tPort Module ") + PortmoduleIndex +StringS(" Part Number    ") +  SYSTEMDIAG.ReadPartNumber( brickTesterBusSlot, Offset) +StringS("\n");
                RFMUXBase::pDatalogger->DLogTestMessage( 1, dlogMessage );
                
                StringS dlogpn = SYSTEMDIAG.ReadPartNumber(brickTesterBusSlot, Offset);
                StringS pnsnComment = StringS("Port Module_") + PortmoduleIndex + StringS("_PN_") + dlogpn + StringS("_SN_") + dlogsn;
                listOfCommentStrings[listSize - 1] = pnsnComment;
                listOfCommentStrings.Resize(listSize + 1);
                
                listOfTestID[listSize - 1] = testPNSNID;
                listOfTestID.Resize(++listSize);
                
                dlogMessage = StringS("\tPort Module ") + PortmoduleIndex +StringS(" Board Version  ") + SYSTEMDIAG.ReadBoardVersion( brickTesterBusSlot, Offset) +StringS("\n");
                RFMUXBase::pDatalogger->DLogTestMessage( 1, dlogMessage );
                dlogMessage = StringS("\tPort Module ") + PortmoduleIndex +StringS(" Board Revision  ") + SYSTEMDIAG.ReadBoardRevision( brickTesterBusSlot, Offset)+StringS("\n");
                RFMUXBase::pDatalogger->DLogTestMessage( 1, dlogMessage );
                dlogMessage = StringS("\tPort Module ") + PortmoduleIndex +StringS(" CPLD Revision  ") + RFDIAG.GetPortCPLDRevision( brickIndex,PortmoduleIndex)+StringS("\n\n");
                RFMUXBase::pDatalogger->DLogTestMessage( 1, dlogMessage );
                ++PortmoduleIndex;
            }
            else  //mux module
            {
                Offset = 0x10 + moduleIndex;
                dlogMessage = StringS("\tMux Module ") + MuxmoduleIndex +StringS(" Serial Number  ") + SYSTEMDIAG.ReadSerialNumber( brickTesterBusSlot, Offset) +StringS("\n");
                RFMUXBase::pDatalogger->DLogTestMessage( 1, dlogMessage );
                
                StringS dlogsn = SYSTEMDIAG.ReadSerialNumber(brickTesterBusSlot, Offset);
                
                dlogMessage = StringS("\tMux Module ") + MuxmoduleIndex +StringS(" Part Number    ") +  SYSTEMDIAG.ReadPartNumber( brickTesterBusSlot, Offset) +StringS("\n");
                RFMUXBase::pDatalogger->DLogTestMessage( 1, dlogMessage );
                
                StringS dlogpn = SYSTEMDIAG.ReadPartNumber(brickTesterBusSlot, Offset);
                StringS pnsnComment = StringS("Mux Module_") + MuxmoduleIndex + StringS("_PN_") + dlogpn + StringS("_SN_") + dlogsn;
                listOfCommentStrings[listSize - 1] = pnsnComment;
                listOfCommentStrings.Resize(listSize + 1);
                
                listOfTestID[listSize - 1] = testPNSNID;
                listOfTestID.Resize(++listSize);
                
                dlogMessage = StringS("\tMux Module ") + MuxmoduleIndex +StringS(" Board Version  ") + SYSTEMDIAG.ReadBoardVersion( brickTesterBusSlot, Offset) +StringS("\n");
                RFMUXBase::pDatalogger->DLogTestMessage( 1, dlogMessage );
                dlogMessage = StringS("\tMux Module ") + MuxmoduleIndex +StringS(" Board Revision ") + SYSTEMDIAG.ReadBoardRevision( brickTesterBusSlot, Offset)+StringS("\n");
                RFMUXBase::pDatalogger->DLogTestMessage( 1, dlogMessage );
                dlogMessage = StringS("\tMux Module ") + MuxmoduleIndex +StringS(" CPLD Revision  ") + RFDIAG.GetMuxCPLDRevision( brickIndex,MuxmoduleIndex)+StringS("\n\n");
                RFMUXBase::pDatalogger->DLogTestMessage( 1, dlogMessage );
                ++MuxmoduleIndex;
            }
        } // for( UnsignedS moduleIndex
    } //For Brick


    //*********************************************************************************************************************************************
    //***********************************                          PortExp Modules                       ******************************************
    //*********************************************************************************************************************************************

    RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX);
    int numMuxModules = RFDIAG.GetNumModules(RF_BRICK_1);
    if(numMuxModules > 0)
    {
        dlogMessage = StringS("***************************     PORTEXP Modules  ******************************\n");
        RFMUXBase::pDatalogger->DLogTestMessage(1, dlogMessage);

        unsigned int rfMuxBrick1Slot = 230; 
        RFMUXBase::pDatalogger->DLogTestMessage(1, "\n");

        dlogMessage  = "\tBrick 1. Part Number: " + SYSTEMDIAG.ReadPartNumber( rfMuxBrick1Slot);
        RFMUXBase::pDatalogger->DLogTestMessage(1, dlogMessage);

        dlogMessage  = "\tBrick 1. Serial Number " +  SYSTEMDIAG.ReadSerialNumber( rfMuxBrick1Slot);
        RFMUXBase::pDatalogger->DLogTestMessage(1, dlogMessage);

        dlogMessage  = "\tBrick 1. Board Version "  + SYSTEMDIAG.ReadBoardVersion( rfMuxBrick1Slot);
        RFMUXBase::pDatalogger->DLogTestMessage(1, dlogMessage);

        dlogMessage  = "\tBrick 1. Board Revision "  + SYSTEMDIAG.ReadBoardRevision( rfMuxBrick1Slot);
        RFMUXBase::pDatalogger->DLogTestMessage(1, dlogMessage);

        dlogMessage  = "\tBrick 1. FPGA Revision "  + RFDIAG.GetFPGARevision(1);
        RFMUXBase::pDatalogger->DLogTestMessage(1, dlogMessage);
        RFMUXBase::pDatalogger->DLogTestMessage(1, "\n");

 
        dlogMessage  = "\tModule 1 Part Number " + SYSTEMDIAG.ReadPartNumber( rfMuxBrick1Slot, 0x11);
        RFMUXBase::pDatalogger->DLogTestMessage(1, dlogMessage);

        dlogMessage  = "\tModule 1 Serial Number " + SYSTEMDIAG.ReadSerialNumber( rfMuxBrick1Slot, 0x11);       
        RFMUXBase::pDatalogger->DLogTestMessage(1, dlogMessage);

        dlogMessage  = "\tModule 1 Version Number " + SYSTEMDIAG.ReadBoardVersion( rfMuxBrick1Slot, 0x11);       
        RFMUXBase::pDatalogger->DLogTestMessage(1, dlogMessage);

        dlogMessage  = "\tModule 1 Revision Number " + SYSTEMDIAG.ReadBoardRevision( rfMuxBrick1Slot, 0x11);
        RFMUXBase::pDatalogger->DLogTestMessage(1, dlogMessage);

        dlogMessage  = "\tModule 1 CPLD Revision " + RFDIAG.GetMuxCPLDRevision( 1, 1);       
        RFMUXBase::pDatalogger->DLogTestMessage(1, dlogMessage);
        RFMUXBase::pDatalogger->DLogTestMessage(1, "\n");

        dlogMessage  = "\tModule 3 Part Number " + SYSTEMDIAG.ReadPartNumber( rfMuxBrick1Slot, 0x12);
        RFMUXBase::pDatalogger->DLogTestMessage(1, dlogMessage);

        dlogMessage  = "\tModule 3 Serial Number " + SYSTEMDIAG.ReadSerialNumber( rfMuxBrick1Slot, 0x12);       
        RFMUXBase::pDatalogger->DLogTestMessage(1, dlogMessage);

        dlogMessage  = "\tModule 3 Version Number " + SYSTEMDIAG.ReadBoardVersion( rfMuxBrick1Slot, 0x12);       
        RFMUXBase::pDatalogger->DLogTestMessage(1, dlogMessage);

        dlogMessage  = "\tModule 3 Revision Number " + SYSTEMDIAG.ReadBoardRevision( rfMuxBrick1Slot, 0x12);       
        RFMUXBase::pDatalogger->DLogTestMessage(1, dlogMessage);

        dlogMessage  = "\tModule 3 CPLD Revision " + RFDIAG.GetMuxCPLDRevision( 1, 3);       
        RFMUXBase::pDatalogger->DLogTestMessage(1, dlogMessage);
        RFMUXBase::pDatalogger->DLogTestMessage(1, "\n");


        if (numMuxModules > 2)
        {
            dlogMessage  = "\tModule 2 Part Number " + SYSTEMDIAG.ReadPartNumber( rfMuxBrick1Slot, 0x13);
            RFMUXBase::pDatalogger->DLogTestMessage(1, dlogMessage);

            dlogMessage  = "\tModule 2 Serial Number " + SYSTEMDIAG.ReadSerialNumber( rfMuxBrick1Slot, 0x13);       
            RFMUXBase::pDatalogger->DLogTestMessage(1, dlogMessage);

            dlogMessage  = "\tModule 2 Version Number " + SYSTEMDIAG.ReadBoardVersion( rfMuxBrick1Slot, 0x13);       
            RFMUXBase::pDatalogger->DLogTestMessage(1, dlogMessage);

            dlogMessage  = "\tModule 2 Revision Number " + SYSTEMDIAG.ReadBoardRevision( rfMuxBrick1Slot, 0x13);       
            RFMUXBase::pDatalogger->DLogTestMessage(1, dlogMessage);

            dlogMessage  = "\tModule 2 CPLD Revision " + RFDIAG.GetMuxCPLDRevision( 1, 2);       
            RFMUXBase::pDatalogger->DLogTestMessage(1, dlogMessage);
            RFMUXBase::pDatalogger->DLogTestMessage(1, "\n");

            dlogMessage  = "\tModule 4 Part Number " + SYSTEMDIAG.ReadPartNumber( rfMuxBrick1Slot, 0x14);
            RFMUXBase::pDatalogger->DLogTestMessage(1, dlogMessage);

            dlogMessage  = "\tModule 4 Serial Number " + SYSTEMDIAG.ReadSerialNumber( rfMuxBrick1Slot, 0x14);       
            RFMUXBase::pDatalogger->DLogTestMessage(1, dlogMessage);

            dlogMessage  = "\tModule 4 Version Number " + SYSTEMDIAG.ReadBoardVersion( rfMuxBrick1Slot, 0x14);       
            RFMUXBase::pDatalogger->DLogTestMessage(1, dlogMessage);

            dlogMessage  = "\tModule 4 Revision Number " + SYSTEMDIAG.ReadBoardRevision( rfMuxBrick1Slot, 0x14);       
            RFMUXBase::pDatalogger->DLogTestMessage(1, dlogMessage);

            dlogMessage  = "\tModule 4 CPLD Revision " + RFDIAG.GetMuxCPLDRevision( 1, 4);       
            RFMUXBase::pDatalogger->DLogTestMessage(1, dlogMessage);

            RFMUXBase::pDatalogger->DLogTestMessage(1, "\n");
        }
    }

    dlogMessage = StringS("********************************************************************************\n\n");
    RFMUXBase::pDatalogger->DLogTestMessage(1, dlogMessage);

    RFMUX_TRACE("RFMUXBase::X_Series_Inventory", "Exit")
} //end of X_Series_Inventory

//--------------------------------------------------------------------------------------------------------
void RFMUXBase::ResetMuxesAndPorts()
{
    RFMUX_TRACE("RFMUXBase::ResetMuxesAndPorts", "ENTER")
    // reset RD
    RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
    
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
    // back to rfmux
    RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX);
    //RF.Initialize(RF_INITIALIZE_FULL);
    if(!using_sim) TIME.Wait(2e-3);

    RFMUX_TRACE("RFMUXBase::ResetMuxesAndPorts", "EXIT")
} // ResetMuxesAndPorts()

//--------------------------------------------------------------------------------------------------------
bool RFMUXBase::ConfigureCalObject(RFMUX_DIAG_TYPE diagType)
{
    RFMUX_TRACE("RFMUXBase::ConfigureCalObject", "ENTER")

    bool configStatus = false;
    bool resumeStatus = false;

    // Configure the Cal Object based on UserCalMode and EngineeringCalMode
    RFMUX_TRACE("taskConfigIPinML = GetTaskConfiguredPins", "CALL")
    const utl_IPinML taskConfigIPinML = GetTaskConfiguredPins(); // Get all pins that match the Hardware Type Attribute in Task Description
    PinML taskConfigPinML;
    GetPinMLFromIPinML(taskConfigIPinML, taskConfigPinML);
    RFMUX_TRACE("taskConfigPinML",   taskConfigPinML)

    // TODO: Remove SetupCalObject feature. In SMC+ on phoenix, taskConfigPinML=UTL_VOID and SetupCalObject crashes - as of 9/14/2011
    if(taskConfigPinML == UTL_VOID) throw TaskIncompleteException("GetPinMLFromIPinML(taskConfigIPinML, taskConfigPinML ) returned taskConfigPinML = UTL_VOID");

    RFMUX_TRACE("resumeIsAvailable = pRFMUXCalObj->IsResumeAvailable();", "CALL")
    BoolS resumeIsAvailable = pRFMUXCalObj->IsResumeAvailable(); // false until implemented
    RFMUX_TRACE("resumeIsAvailable",   resumeIsAvailable)

    // Determine UserCalMode based on ForceFullCal and ResumeCal Global Options
    RFMUX_TRACE("diagType",  diagType)
    if(diagType == RFMUX_DIAG_TYPE_CAL)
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
    RFMUX_TRACE("UserCalMode",  UserCalMode)
    RFMUX_TRACE("UserCalModeString",  UserCalModeString)

    RFMUX_TRACE("UseServiceFFF",  UseServiceFFF)
    RFMUX_TRACE("UseDefaultFFF",  UseDefaultFFF)
    RFMUX_TRACE("UseIncrementalFFF",  UseIncrementalFFF)

    RFMUX_TRACE("SetupCalObject", "CALL")
    resumeStatus = pRFMUXCalObj->SetupCalObject(UserCalMode, taskConfigPinML, UseServiceFFF, UseDefaultFFF, UseIncrementalFFF);
    RFMUX_TRACE("resumeStatus",  resumeStatus)
    // TODO: UserCalMode, taskConfigPinML, calFactorType Arguments not handled yet by calobject.
    // TODO: ResumeCal not handled yet by calobject

    if(UserCalMode == RF_CALIBRATION_RESUME_CAL && resumeStatus == false) 
        throw TaskIncompleteException("Setup Cal Object can not Resume.");

    RFMUX_TRACE("configStatus = taskConfigPinML.ValidGroup();", "CALL")
    configStatus = taskConfigPinML.ValidGroup();
    RFMUX_TRACE("configStatus",  configStatus)

    if(configStatus == false) 
    {
        throw TaskIncompleteException("Setup Cal Object returned an Invalid Port Group");
    }

    // Determine EngineeringCalMode based on DoSerialMeasure characterization parameter
    RFMUX_TRACE("DoSerialMeasure",  DoSerialMeasure)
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
    RFMUX_TRACE("EngineeringCalMode",  EngineeringCalMode)
    RFMUX_TRACE("EngineeringCalModeString",  EngineeringCalModeString)

    RFMUX_TRACE("LoadEngineeringCalMode", "CALL")
    pRFMUXCalObj->LoadEngineeringCalMode(EngineeringCalMode);  // SERIAL or PARALLEL

    RFMUX_TRACE("RFMUXBase::ConfigureCalObject", "EXIT")
    return( configStatus );
} // ConfigureCalObject()


//-------------------------------------------------------------------------------------------------
FloatS RFMUXBase::GetMsrPathNomGain( RF_RCV_PATH rcvPath, RF_PORT_DISCRIMINATOR discriminator, FloatS freqS, int fcNum)
{
    RFMUX_TRACE("RFMUXBase::GetMsrPathNomGain", "ENTER")
    RFMUX_TRACE_COUT << "RFMUXBase::GetMsrPathNomGain( " << freqS << ");" << endl;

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
// (should be re-visited if/when the frequencies are extended beyond 8.5GHz)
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
// (should be re-visited if/when the frequencies are extended beyond 8.5GHz)
     double pathGains[4][10][15] =
     {
        {//Disc 0 3.2Ghz
           { 0.009999e9, 1.0e9,   1.2e9, 1.4e9,  1.6e9, 1.8e9, 2.0e9,  3.0e9,  4.0e9,  5.0e9,  6.0e9, 7.0e9,  8.0e9,  9.0e9,  10.0e9  }, // freq                                                                                                  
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
           { 0.009999e9, 1.0e9,   1.2e9, 1.4e9,  1.6e9,  1.8e9,  2.0e9,  3.0e9,  4.0e9,  5.0e9,  6.0e9, 7.0e9,   8.0e9,  9.0e9,   10.0e9 }, // freq                                                                                                  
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
           { 0.009999e9, 1.0e9,   1.2e9, 1.4e9,  1.6e9, 1.8e9, 2.0e9,  3.0e9,  4.0e9,  5.0e9,  6.0e9, 7.0e9,  8.0e9,  9.0e9,  10.0e9  }, // freq                                                                                                  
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
           { 0.009999e9, 1.0e9,   1.2e9, 1.4e9,  1.6e9, 1.8e9, 2.0e9,  3.0e9,  4.0e9,  5.0e9,  6.0e9, 7.0e9,  8.0e9,  9.0e9,  10.0e9  }, // freq                                                                                                  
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
        RFMUXBase::pDatalogger->DLogTestMessage(1, "WARNING: getMsrPathNomGain frequency is out of range");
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
            
    RFMUX_TRACE("RFMUXBase::GetMsrPathNomGain", "EXIT")
    return nomGainS;
} // GetMsrPathNomGain

//-------------------------------------------------------------------------------------------------
FloatS RFMUXBase::GetMsrPathNomLevelIn( RF_RCV_PATH rcvPath, FloatS freqS, RFPrecisionS precision, int fcNum)
{
    RFMUX_TRACE("RFMUXBase::GetMsrPathNomLevelIn", "ENTER")

    FloatS NomLevelInS = 0.0;

    // calculate the input level based on the nominal path gain and precision desired
    FloatS nomGainS = GetMsrPathNomGain( rcvPath,RF_PORT_DISCRIMINATOR_BYPASS,freqS, fcNum);
    FloatS digNomLevelS = precision==RF_HIGH_PRECISION ? 4.0 : 9.0;

    NomLevelInS = digNomLevelS - nomGainS - 4.0; //-4.0 for headroom
    
    RFMUX_TRACE("RFMUXBase::GetMsrPathNomLevelIn", "EXIT")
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
    if(mapFFFTrace) cout << "Executing -> " << "RFMUXBase::MapFFFAddBuddies " << endl;
    
    if (REDDRAGON_SUPPORT::isRD6()) 
        origMap = RFMUXFunctions::MapFFFRemoveNonRD6Ports(origMap);
    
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



fffMap RFMUXFunctions::MapFFFRemoveVectorFreqs(fffMap origMap)
{
    bool mapFFFTrace = false;
    if( mapFFFTrace ) cout << "Executing -> " << "MapFFFRemoveVectorFreqs " << endl;

//    if (REDDRAGON_SUPPORT::isRD6()) 
//        origMap = RFMUXFunctions::MapFFFRemoveNonRD6Ports(origMap);

    doubleSet* pOrigFreqList;
    fffMapIter mapIter;
    RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
    FloatS maxFreq = RFDIAG.GetMaxSourceFrequency();
    RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX);

    if(maxFreq > 8.5e9) maxFreq = 8.5e9;

    for (mapIter = origMap.begin(); mapIter != origMap.end();mapIter++)
    {
        unsigned short portNum = (*mapIter).first.first; //the first element is the port number
        unsigned short portNum2 = (*mapIter).first.second;
       
        //cout << " RFMUXFunctions::MapFFFRemoveVectorFreqs() portNum= " << portNum << ", portNum2 "<< portNum2<< endl;
                
        pOrigFreqList = &(*mapIter).second; //the second element is the port Frequency List
        doubleSet::iterator myFreqIter;
        for (myFreqIter = pOrigFreqList->begin(); myFreqIter != pOrigFreqList->end();myFreqIter++)

        if ((*myFreqIter < REDDRAGON::REDDRAGON_MIN_VECTOR_FREQ) || (*myFreqIter > maxFreq))
            pOrigFreqList->erase(*myFreqIter);

    }//mapiter

    return origMap;
}

namespace RFMUXFunctions
{
    //-------------------------------------------------------------------------------------------------
    // Set in DigitizerIncidentSetup() or DigitizerLoopbackSetup()used in DigitizerIncidentReadPower in RFFunctions name space
    FloatS          gLoOffset; 
    RFFilterTypeS   gFilterType;  
    FloatS          gIfFltF;  
    FloatS          gDiplxF; 
    BoolS           gDoDDC; 
    UnsignedS       gDeciRatio; 
    UnsignedS       gDeciNs;
    FloatS          gDigFs;
    UnsignedS       gDigNs; 
    FloatS          gDigFF;
    IntS            gToneBin;
    FloatS          gDigFltF;
    UnsignedS       gPowAvg;


//-------------------------------------------------------------------------------------------------
void DigitizerIncidentSetup(  PinML srcPins, FloatS msrLevel, FloatS srcFreq, FloatS VecDSAAtten, FloatS ifDSAAtten, int code, FloatS loOffset, RFFilterTypeS filterType,  FloatS ifFltF, FloatS diplxF, FloatS digFs, UnsignedS digNs, FloatS digFltF, BoolS doDDC, UnsignedS deciRatio, UnsignedS deciNs, UnsignedS powAvg )
{
    // Save Settings for use in ReadPower
    RFMUXFunctions::gLoOffset = loOffset; 
    RFMUXFunctions::gFilterType = filterType;  
    RFMUXFunctions::gIfFltF = ifFltF;  
    RFMUXFunctions::gDiplxF = diplxF; 
    RFMUXFunctions::gDoDDC = doDDC; 
    RFMUXFunctions::gDeciRatio = deciRatio; 
    RFMUXFunctions::gDeciNs = deciNs;
    RFMUXFunctions::gDigFs = digFs;
    RFMUXFunctions::gDigNs = digNs; 
    RFMUXFunctions::gDigFltF = digFltF;
    RFMUXFunctions::gPowAvg = powAvg;


    PinM srcPin = srcPins[0];
    PinM msrPin = srcPins[0];

    // Measure  
   RFMUX_TRACE_COUT << "RFDIAG.SetMeasureUser( " << srcPin << ", RF_RCV_PATH_7, RF_REFLECTED, " << msrLevel << ", " << srcFreq << ", " << loOffset << ", " << filterType << ", " << ifFltF << ", " << diplxF << ");" << endl;     
    RFDIAG.SetMeasureUser(srcPin, RF_RCV_PATH_7, RF_REFLECTED, msrLevel, srcFreq, loOffset, filterType, ifFltF, diplxF);
 
    // Digitizer   
    FloatS DigFF = 0.0;
    IntS toneBin = 0;
    if( doDDC)
    {
        DigFF = digFs/deciNs;
        toneBin = 0;
    }
    else
    {
        DigFF = digFs/digNs;
        toneBin =   BinNumberReal(MATH.Abs(loOffset), digFs, digNs); //(double) MATH.Round(MATH.Abs(loOffset)/DigFF);
    }        
    RFMUXFunctions::gDigFF = DigFF;    
    RFMUXFunctions::gToneBin = toneBin;

    FloatS digFilt = digFltF;
    int averages = floor(pow(10.0, ((double)code*0.25)/10.0)/2);
    if(averages>512)averages = 512;
    if(averages<1)averages = 1;
    RFMUX_TRACE_VAL( averages)


    if( doDDC)
    {
        // DDC
        FloatM CarrierM = loOffset;
        FloatM FrequencyM = loOffset;
       RFMUX_TRACE_COUT << srcPins << ", " << digFs << ", " << deciRatio << ", " << deciNs*powAvg << ",  DSP_FILTER_BYPASS" << ", DSP_CONVERTER_HIGH_SPEED" << ",  RF_HIGH_PRECISION" << ", " << averages << ", RF_AVERAGE_UTP " << ", " << 1 << ", " << CarrierM << ", RF_LO_FREQUENCY " << ", " << FrequencyM << ", false,  false)" << endl;
        RF.SetDigitizer(
                    srcPins,
                    digFs,
                    deciRatio,
                    deciNs*powAvg,
                    DSP_FILTER_BYPASS, //hbFilterType,
                    DSP_CONVERTER_HIGH_SPEED, //hbFilterFreq, 
                    RF_HIGH_PRECISION,
                    averages,
                    RF_AVERAGE_UTP,
                    1,
                    CarrierM,
                    RF_LO_FREQUENCY,
                    FrequencyM,
                    false,
                    false
                    );
    }
    else
    {
        // NonDDC
       RFMUX_TRACE_COUT << "RF.SetDigitizer( " << srcPin << ", " << digFs << ", " << digNs*powAvg << ", " << digFltF << ", RF_HIGH_PRECISION, " << averages << ", RF_AVERAGE_UTP, 1, false);" << endl;
        RF.SetDigitizer(srcPin, digFs, digNs*powAvg, digFltF, RF_HIGH_PRECISION, averages, RF_AVERAGE_UTP, 1, false);
/*
        FloatM CarrierM = 0.0;
        FloatM FrequencyM = loOffset;
       RFMUX_TRACE_COUT << srcPins << ", " << digFs << ", " << 1 << ", " << digNs*powAvg << ",  DSP_FILTER_BYPASS" << ", DSP_CONVERTER_HIGH_SPEED" << ",  RF_HIGH_PRECISION" << ", " << averages << ", RF_AVERAGE_UTP " << ", " << 1 << ", " << 0.0 << ", RF_LO_FREQUENCY " << ", " << FrequencyM << ", false,  false)" << endl;
        RF.SetDigitizer(
                    srcPins,
                    digFs,
                    1, //deciRatio,
                    digNs*powAvg,
                    DSP_FILTER_BYPASS, //hbFilterType,
                    DSP_CONVERTER_HIGH_SPEED, //hbFilterFreq, 
                    RF_HIGH_PRECISION,
                    averages,
                    RF_AVERAGE_UTP,
                    1,
                    CarrierM,
                    RF_LO_FREQUENCY,
                    FrequencyM,
                    false,
                    false
                    );
*/
    }
    
    // Prepare                      
    RF.Prepare();
    
    RF_BRICK brickNum = RF_BRICK_1;
    brickNum = RFDIAG.GetBrick(srcPin);
    RF_MODULE portModuleNum = RF_MODULE_1;
    portModuleNum = RFDIAG.GetPortModule(srcPin);

    PinML srcPinML = srcPin;
    utl_IPinML pins = UTL_GetInternalPinML(srcPinML);
    utl_IPinMLIter i_pin = pins.Begin();
    RF_PORT rfPortInstance = (RF_PORT)((*i_pin).GetBoardChannel());
    RF_MODULE muxModuleNum = RFDIAG.GetMuxModule(srcPin);

    RF_PORT rfportNum = RFDIAG.GetPortModuleOutPort(srcPin);
    UnsignedS portModulePortNum = (UnsignedS)rfportNum;

    RF_PORT_FILTER ifFilter = RF_RD_FILTER_LP_1000MHZ;  // RF_PORT_FILTER_LP_200MHZ;
    double dsaAtten = ifDSAAtten; // 4.0;  //(double)(RF_DSA_31_50_dB) / 4.0;
 
    // IF DSA    
    RFDIAG.SetPortRcvIF(brickNum, portModuleNum, RF_PORT_DIPLEXER_400MHZ, dsaAtten, ifFilter);
    
    // Vec DSA    
    FloatM1D dsaValue(1, (double)VecDSAAtten);
    RFDIAG.SetPortVectorDSA(srcPin, dsaValue);    
    RFMUX_TRACE_VAL( dsaValue)    

} // DigitizerIncidentSetup

} //namespace RFMUXFunctions 

//--------------------------------------------------------------------------------------------------------
fffMap RFMUXFunctions::MapFFFToOnePortPerModule(fffMap origMap)
{

    bool mapFFFTrace = false;
    if(mapFFFTrace) cout << "Executing -> " << "RFMUXFunctions::MapFFFToOnePortPerModule " << endl;
    

    if (REDDRAGON_SUPPORT::isRD6()) 
        origMap = RFMUXFunctions::MapFFFRemoveNonRD6Ports(origMap);
    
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
    if(mapFFFTrace) cout << "Executing -> " << "RFMUXBase::MapFFFToOnePortPerModuleRemoveEqualBelow6GHzAbove8GHz " << endl;
    

    if (REDDRAGON_SUPPORT::isRD6()) 
        origMap = RFMUXFunctions::MapFFFRemoveNonRD6Ports(origMap);
    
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
    if(mapFFFTrace) cout << "Executing -> " << "RFMUXBase::MapFFFToOnePortPerModule6GHzTo8GHz " << endl;
    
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
        origMap = RFMUXFunctions::MapFFFRemoveNonRD6Ports(origMap);
    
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
        origMap = RFMUXFunctions::MapFFFRemoveNonRD6Ports(origMap);
    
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
    bool mapFFFTrace = false;
    if( mapFFFTrace ) cout << "Executing -> " << "MapFFFRemoveSweptBelow600MHzAbove8500MHz " << endl;

    sweepSet* pOrigFreqList;
    fffSweptMapIter mapIter;
    RFDIAG.SetRFSystem (RF_SYSTEM_REDDRAGON);
    FloatS maxFreq = RFDIAG.GetMaxSourceFrequency();
    if(maxFreq > 8.5e9) maxFreq = 8.5e9;
    RFDIAG.SetRFSystem (RF_SYSTEM_RFMUX);
 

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
bool RFMUXBase::DownConvert_Connect(PinML& trigOutPins)
{

    RFMUX_TRACE("RFMUXBase::DownConvert_Connect", "ENTER")
    RFMUX_TRACE("trigOutPins", trigOutPins)

    DownConvertTrigOutPins = trigOutPins;

    RFDIAG.ConnectTrigger(DownConvertTrigOutPins);
    RFMUX_TRACE("\tDownConvertTrigOutPins",  DownConvertTrigOutPins)

    RFMUX_TRACE("RFMUXBase::DownConvert_Connect", "EXIT")
    return( true );
} // DownConvert_Connect


//--------------------------------------------------------------------------------------------------------
bool RFMUXBase::DownConvert_SetupForLooping(RF_RCV_PATH msrPath, PinML& msrPorts, UnsignedS& numLoops, UnsignedS capturesPerLoop, FloatS& ifFreq, FloatS& sampleFreq, UnsignedS& numUtps, unsigned int ddcCaptureSize, BoolS syncDDC, BoolS utpSync, BoolS isSwept, int comboIndex)
{
    RFMUX_TRACE("RFMUXBase::DownConvert_SetupForLooping", "ENTER")
    RFMUX_TRACE("msrPath", msrPath)
    RFMUX_TRACE("msrPorts", msrPorts)
    RFMUX_TRACE("numLoops", numLoops)
    RFMUX_TRACE("capturesPerLoop", capturesPerLoop)
    RFMUX_TRACE("ifFreq", ifFreq)
    RFMUX_TRACE("sampleFreq", sampleFreq)
    RFMUX_TRACE("numUtps", numUtps)
    RFMUX_TRACE("ddcCaptureSize", ddcCaptureSize)
    RFMUX_TRACE("syncDDC", syncDDC)
    RFMUX_TRACE("utpSync", utpSync)
    RFMUX_TRACE("isSwept", isSwept)
    RFMUX_TRACE("comboIndex", comboIndex)

    //---------------------------------------------------------------------------------------------------------------
    // Get combo filter settings
    //---------------------------------------------------------------------------------------------------------------
    IFFilterCombo filterCombo = filterCombos[comboIndex];
    RFMUX_TRACE("filterCombo",  filterCombo.description)

    RF_FILTER_TYPE ifFilterType;
    FloatS ifFilterFreq;
    GetPortFilterValues(filterCombo.portFilter, ifFilterType, ifFilterFreq);
    RFMUX_TRACE("ifFilterType",  ifFilterType)
    RFMUX_TRACE("ifFilterFreq",  ifFilterFreq)

    RF_FILTER_TYPE msbFilterType;
    FloatS msbFilterFreq;
    GetMSBFilterValues(filterCombo.msbFilter, msbFilterType, msbFilterFreq);
    RFMUX_TRACE("msbFilterType",  msbFilterType)
    RFMUX_TRACE("msbFilterFreq",  msbFilterFreq)

    FloatS diplexerFreq = GetDiplexerFrequency(filterCombo.diplexer);
    RFMUX_TRACE("diplexerFreq",  diplexerFreq)

    DSP_FILTER_TYPE hbFilterType = filterCombo.dspFilterType;
    FloatS hbFilterFreq = filterCombo.dspFilterFrequency;

    RFMUX_TRACE("hbFilterType",  hbFilterType)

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
    if(RfmuxTrace)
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
            if(RfmuxTrace) cout << "\tDummy RFDIAG.SetMeasureUser( " << DownConvertMsrPorts << "," << DownConvertMsrPath << ", RF_INCIDENT," << 0.0 << "," << 600e6 << "," << DownConvertIfFreq << ", ifFilterType, ifFilterFreq, diplexerFreq);" << endl;
            RFDIAG.SetMeasureUser(DownConvertMsrPorts, DownConvertMsrPath, RF_INCIDENT, -20.0, 600e6, DownConvertIfFreq, ifFilterType, ifFilterFreq, diplexerFreq);
        }
    }
    else  // scalar
    {
        if(RfmuxTrace) cout << "\tDummy RFDIAG.SetMeasureUser( " << DownConvertMsrPorts << "," << DownConvertMsrPath << ", RF_SCALAR," << 0.0 << "," << 600e6 << "," << DownConvertIfFreq << ", ifFilterType, ifFilterFreq, diplexerFreq);" << endl;
        RFDIAG.SetMeasureUser(DownConvertMsrPorts, DownConvertMsrPath, RF_SCALAR, -20.0, 600e6, DownConvertIfFreq, ifFilterType, ifFilterFreq, diplexerFreq);
    }

    //
    // setup digitizer
    //
    if(isSwept)
    {
        if(RfmuxTrace) cout << "\tRF.SetDigitizer( " << DownConvertMsrPorts << ", " << digitizerSampleRate << ", UTL_VOID, " << downConvertCaptureSize << ",DSP_FILTER_BYPASS, 100e6, RF_HIGH_PRECISION, " << DownConvertNumUtps << ", RF_AVERAGE_UTP, " << DownConvertNumCaptures << ", " << digitizerIfFreq << ", RF_IF_FREQUENCY, 0.0," << syncDDC << ", " << utpSync << " );" << endl;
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

        if(RfmuxTrace) cout << "\tRFDIAG.SetDigitizer( " << DownConvertMsrPorts << ", " << digitizerSampleRate << ", " << DecimationRatio << ", " << downConvertCaptureSize << ", " << hbFilterFreq << ", RF_HIGH_PRECISION, " << DownConvertNumCaptures << ", " << DownConvertNumUtps << ", RF_AVERAGE_UTP, LowSampling=false, " << digitizerIfFreq << ", RF_IF_FREQUENCY, 0.0," << syncDDC << ", " << utpSync << " );" << endl;
        if(!using_sim) RFDIAG.SetDigitizer(DownConvertMsrPorts, ConverterRate, DecimationRatio, downConvertCaptureSize, hbFilterFreq, RF_HIGH_PRECISION, DownConvertNumCaptures, DownConvertNumUtps, RF_AVERAGE_UTP, false, digitizerIfFreq, RF_IF_FREQUENCY, 0.0, syncDDC, utpSync, DSP_CONVERTER_HIGH_SPEED); // ok for scalar false,false); // need for vector true, true);
        //RF.SetDigitizer (DownConvertMsrPorts, ConverterRate, DecimationRatio, downConvertCaptureSize, hbFilterType, hbFilterFreq, RF_HIGH_PRECISION, DownConvertNumUtps, RF_AVERAGE_UTP, DownConvertNumCaptures, digitizerIfFreq, RF_IF_FREQUENCY, 0.0, syncDDC, utpSync);
        //if(RfmuxTrace) cout << "\tRFDIAG.SetDigitizer( " << DownConvertMsrPorts << ", " << digitizerSampleRate << ", UTL_VOID, " << downConvertCaptureSize << ", hbFilterFreq, RF_HIGH_PRECISION, " << DownConvertNumCaptures << ", " << DownConvertNumUtps << ", RF_AVERAGE_UTP, LowSampling=false, " << digitizerIfFreq << ", RF_IF_FREQUENCY, 0.0," << syncDDC << ", " << utpSync << " );" << endl;
        //if(!using_sim) RFDIAG.SetDigitizer(DownConvertMsrPorts, digitizerSampleRate, UTL_VOID, downConvertCaptureSize, hbFilterFreq, RF_HIGH_PRECISION, DownConvertNumCaptures, DownConvertNumUtps, RF_AVERAGE_UTP, false, digitizerIfFreq, RF_IF_FREQUENCY, 0.0, syncDDC, utpSync, DSP_CONVERTER_AUTO); // ok for scalar false,false); // need for vector true, true);
    }

    RFMUX_TRACE("\tRF.Prepare();", "")
    if(!using_sim) RF.Prepare();
    if(!using_sim) TIME.Wait(20e-3);

    // Add Read Delay specified in Setup task, zero otherwise
    DoDebugReadDelay();

    if(isSwept)
    {
        // RF.StartMeasure is in frequency loop
        if(RfmuxTrace) cout << "\tRF.StartMeasure(" << DownConvertMsrPorts << ");"  << endl;
        if(!using_sim) RF.StartMeasure(DownConvertMsrPorts);
    }
    else
    {
        if(RfmuxTrace) cout << "\tRF.StartMeasure(" << DownConvertMsrPorts << ");"  << endl;
        if(!using_sim) RF.StartMeasure(DownConvertMsrPorts);
    }

    RFMUX_TRACE("RFMUXBase::DownConvert_SetupForLooping", "EXIT")
    return( true );
} // DownConvertSetupForFreqLoop

#ifdef UNUSED_CODE
//--------------------------------------------------------------------------------------------------------
bool RFMUXBase::DownConvert_ScalarTrigger(FloatS& msrLevel, FloatS& levelSettleTime, FloatS& frequency, const RFRcvPathS& rfPath)
{
    RFMUX_TRACE("RFMUXBase::DownConvert_ScalarTrigger", "ENTER")
    RFMUX_TRACE("msrLevel", msrLevel)
    RFMUX_TRACE("levelSettleTime", levelSettleTime)
    RFMUX_TRACE("frequency", frequency)
    RFMUX_TRACE("rfPath", rfPath)

    DownConvertMsrLevel = msrLevel;
    DownConvertFreq = frequency;
    DownConvertLOOffset = DownConvertIfFreq; // IfFreq is always positive...LOOffset has a sign...for scalar measurements LOOffset is always positive.

    // if default arguments are not used
    if(rfPath != RF_RCV_PATH_UNKNOWN) DownConvertMsrPath = rfPath;

    if(RfmuxTrace) cout << "\tRFDIAG.SetMeasureUser( " << DownConvertMsrPorts << "," << DownConvertMsrPath << ", RF_SCALAR," << msrLevel << "," << DownConvertFreq << "," << DownConvertIfFreq << ", RF_FILTER_BAND_PASS, 1.0e6, 7.0e6, RF_IF_PATH_THRU);" << endl;
    RFDIAG.SetMeasureUser(DownConvertMsrPorts, DownConvertMsrPath, RF_SCALAR, msrLevel, DownConvertFreq, DownConvertLOOffset, RF_FILTER_BAND_PASS, 1.0e6, 7.0e6, RF_IF_PATH_GAIN);

    if(Override_DownConvertLevelSettleTime > 0.0)
    {
        if(RfmuxTrace) cout << "\tTIME.Wait( Override_DownConvertLevelSettleTime=" << Override_DownConvertLevelSettleTime << ");" << endl;
        TIME.Wait(Override_DownConvertLevelSettleTime);
    }
    else
    {
        if(levelSettleTime > 0.0)
        {
            if(RfmuxTrace) cout << "\tTIME.Wait( levelSettleTime=" << levelSettleTime << ");" << endl;
            TIME.Wait(levelSettleTime);
        }
        else
        {
            UTL_DELAY_MANAGER::GetDelayManager()->WaitForSystem();
        }
    }


    if(RfmuxTrace) cout << "\tRFDIAG.GenerateTrigger( " << DownConvertTrigOutPins << ");" << endl;

    RFDIAG.GenerateTrigger(DownConvertTrigOutPins);
    ForceTrigger(DownConvertTrigOutPins);   //Force the trigger to happen now by reading a test registerin the DigHsb

    if(RfmuxTrace) cout << "\tTIME.Wait( " << DownConvertCaptureTime + 2 * DownConvertUtpTime << " )"  << endl;
    TIME.Wait(DownConvertCaptureTime + 2 * DownConvertUtpTime);  // trigger resolution is 1utp // TODO: remove extra debug time delay

    RFMUX_TRACE("RFMUXBase::DownConvert_ScalarTrigger", "EXIT")
    return( true );
} // DownConvert_ScalarTrigger

//--------------------------------------------------------------------------------------------------------
bool RFMUXBase::DownConvert_ScalarLevelFreq(FloatS& msrLevel, FloatS& frequency)
{
    RFMUX_TRACE("RFMUXBase::DownConvert_ScalarLevelFreq", "ENTER")
    RFMUX_TRACE("msrLevel", msrLevel)
    RFMUX_TRACE("frequency", frequency)

    DownConvertMsrLevel = msrLevel;
    DownConvertFreq = frequency;
    DownConvertLOOffset = DownConvertIfFreq; // IfFreq is always positive...LOOffset has a sign...for scalar measurements LOOffset is always positive.

    if(RfmuxTrace) cout << "\tRFDIAG.SetMeasureUser( " << DownConvertMsrPorts << "," << DownConvertMsrPath << ", RF_SCALAR," << msrLevel << "," << DownConvertFreq << "," << DownConvertIfFreq << ", RF_FILTER_BAND_PASS, 1.0e6, 7.0e6, RF_IF_PATH_THRU);" << endl;
    RFDIAG.SetMeasureUser(DownConvertMsrPorts, DownConvertMsrPath, RF_SCALAR, msrLevel, DownConvertFreq, DownConvertLOOffset, RF_FILTER_BAND_PASS, 1.0e6, 7.0e6, RF_IF_PATH_GAIN);

    RFMUX_TRACE("RFMUXBase::DownConvert_ScalarLevelFreq", "EXIT")
    return( true );
} // DownConvert_ScalarLevelFreq

//--------------------------------------------------------------------------------------------------------
bool RFMUXBase::DownConvert_ScalarTrigger(FloatS& levelSettleTime)
{
    RFMUX_TRACE("RFMUXBase::DownConvert_ScalarTrigger", "ENTER")
    RFMUX_TRACE("levelSettleTime", levelSettleTime)

    if(Override_DownConvertLevelSettleTime > 0.0)
    {
        if(RfmuxTrace) cout << "\tTIME.Wait( Override_DownConvertLevelSettleTime=" << Override_DownConvertLevelSettleTime << ");" << endl;
        TIME.Wait(Override_DownConvertLevelSettleTime);
    }
    else
    {
        if(levelSettleTime > 0.0)
        {
            if(RfmuxTrace) cout << "\tTIME.Wait( levelSettleTime=" << levelSettleTime << ");" << endl;
            TIME.Wait(levelSettleTime);
        }
        else
        {
            UTL_DELAY_MANAGER::GetDelayManager()->WaitForSystem();
        }
    }

    if(RfmuxTrace) cout << "\tRFDIAG.GenerateTrigger( " << DownConvertTrigOutPins << ");" << endl;
    RFDIAG.GenerateTrigger(DownConvertTrigOutPins);
    ForceTrigger(DownConvertTrigOutPins);   //Force the trigger to happen now by reading a test registerin the DigHsb

    if(RfmuxTrace) cout << "\tTIME.Wait( DownConvertCaptureTime=" << DownConvertCaptureTime + 2 * DownConvertUtpTime << " )"  << endl;
    TIME.Wait(DownConvertCaptureTime + 2 * DownConvertUtpTime);  // trigger resolution is 1utp // TODO: remove extra debug time delay

    RFMUX_TRACE("RFMUXBase::DownConvert_ScalarTrigger", "EXIT")
    return( true );
} // DownConvert_ScalarTrigger


//--------------------------------------------------------------------------------------------------------
bool RFMUXBase::DownConvert_ScalarGetReadingsArray(ArrayOfFloatM1D& digitizerReadingsArray)
{
    RFMUX_TRACE("RFMUXBase::DownConvert_ScalarGetReadingsArray", "ENTER")
    RFMUX_TRACE("digitizerReadingsArray", digitizerReadingsArray)

    BoolM1D waitStatus;
    waitStatus = if(!using_sim) RF.Wait(DownConvertMsrPorts);
    BoolM1D downConvertNotTimedOut(DownConvertMsrPorts.GetNumPins(), false);

    if(RfmuxTrace) cout << "\tdigitizerReadingsArray.GetSize()=" << digitizerReadingsArray.GetSize() << endl;
    if(RfmuxTrace) cout << "\tdigitizerReadingsArray.GetSize()*32=" << digitizerReadingsArray.GetSize() * 32 << endl;
    if(RfmuxTrace) cout << "\tDownConvertNumCaptures*DownConvertDigN=" << DownConvertNumCaptures * DownConvertDigN  << endl;

    FloatM2D waveFormReadings; //( DownConvertNumMsrPorts,DownConvertDigN*DownConvertNumCaptures, 0.0);
    FloatM2D waveSimData(DownConvertNumMsrPorts, DownConvertDigN * DownConvertNumCaptures, 0.0);
    if(waitStatus == downConvertNotTimedOut)
    {
        if(RfmuxTrace)
        {
            cout << "\tExecuting: RF.ReadTimeDomain( " <<  DownConvertMsrPorts << ", waveFormReadings, waveSimData);" << endl;
            if(!using_sim) RF.ReadTimeDomain(DownConvertMsrPorts, RF_DATA_RAW, waveFormReadings, UTL_VOID);
        }

        // check that the size of the timedomain waveform is the expected size
        int waveFormSize = waveFormReadings.GetSize();
        if(RfmuxTrace)
        {
            cout << "\twaveFormSize = " <<  waveFormSize << endl;
            cout << "\twaveFormReadings = " << waveFormReadings << endl;
            for( int d = 0; d < DownConvertNumMsrPorts; d++ )
            {
                cout << "\tDigitizer" << d << endl;
                for( int i = 0; i < DownConvertDigN * DownConvertNumCaptures; i++ )
                {
// verbose debug print					if( RfmuxTrace )	cout << "\twaveFormReadings[" << d << "][" << i << "] = " << waveFormReadings[d][i] << endl;
                }
            }
        }
    }
    else
    {
        RFMUX_TRACE("\tTimedOut: Digitizer Not Read!", "")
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
            RFMUX_TRACE("\tdigitizerDataOverFreq",  digitizerDataOverFreq)
            RFMUX_TRACE("\trealMeanS",  realMeanS)
            RFMUX_TRACE("\timagMeanS",  imagMeanS)
            FloatS pwrRatioSq = realMeanS * realMeanS + imagMeanS * imagMeanS  + 1e-21; // scaled to watts/milliwatt in 50 ohm system

            //realMean = Mean(startDex,stopDex,stepDex,digitizerDataOverFreq); // real
            //imagMean = highSide*Mean(startDex+1,stopDex+1,2,digitizerDataOverFreq); // imaginary
            RFMUX_TRACE("realMean",  realMean)
            //if( RfmuxTrace ) cout << "imagMean = " << imagMean << endl;
            //FloatS pwrRatioSq = realMean*realMean + imagMean*imagMean  + 1e-21; // scaled to watts/milliwatt in 50 ohm system

            FloatM dBmValM = 10.0 * MATH.Log(10.0 * pwrRatioSq);
            digitizerReadings.SetValue(d, dBmValM);
            if(RfmuxTrace) cout << "\tdigitizerReadings[" << d << "] = " << digitizerReadings[d] << endl;
        }
        digitizerReadingsArray[f] = digitizerReadings;
        if(RfmuxTrace) cout << "\tdigitizerReadingsArray[" << f << "] = " << digitizerReadingsArray[f] << endl;
    }
    RFMUX_TRACE("\tdigitizerReadingsArray",  digitizerReadingsArray)

    RFMUX_TRACE("RFMUXBase::DownConvert_ScalarGetReadingsArray", "EXIT")
    return( true );
} // DownConvert_ScalarGetReadingsArray
#endif //UNUSED_CODE

//--------------------------------------------------------------------------------------------------------
bool RFMUXBase::DownConvert_Disconnect()
{

    RFMUX_TRACE("RFMUXBase::DownConvert_Disconnect( ) ",  DownConvertTrigOutPins)

    BoolS validPins = DownConvertTrigOutPins.ValidGroup();
    if(RfmuxTrace) cout << ", DownConvertTrigOutPins.ValidGroup() = " << DownConvertTrigOutPins.ValidGroup() << endl
           << ", DownConvertTrigOutPins = " << DownConvertTrigOutPins << endl;

    if(validPins) DSP.DisconnectTrigger(RFDIAG.GetDIGPins(DownConvertTrigOutPins), DSP_TRIGGER_START);

    return( true );
} // DownConvert_Disconnect



    
//--------------------------------------------------------------------------------------------------------
void RFMUXBase::DiscrCrossOver_PreFreqLoop()
{
    UseCrossOverDiscriminator = false;
    CrossOverDiscriminator = RF_PORT_DISCRIMINATOR_BYPASS; // dummy value
    RFMUX_TRACE_COUT <<  "UseCrossOverDiscriminator=" << UseCrossOverDiscriminator << endl;
}


//--------------------------------------------------------------------------------------------------------
RF_PORT_DISCRIMINATOR RFMUXBase::DiscrCrossOver_StartFreqLoop(FloatS freqS)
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
        RFMUX_TRACE_COUT <<  "freqS=" << freqS << " UseCrossOverDiscriminator=" << UseCrossOverDiscriminator << endl;
     }
    RFMUX_TRACE_COUT <<  "discriminator=" << discriminator << endl; 
    return discriminator;
}


//--------------------------------------------------------------------------------------------------------
void RFMUXBase::DiscrCrossOver_AfterPrepare( PinML msrPorts)
{
    if( UseCrossOverDiscriminator)
    {
        RFMUX_TRACE_COUT <<  "RFDIAG.SetPortRcvRFDiscriminator( " << msrPorts << ", " << CrossOverDiscriminator << ");" << endl;
        RFDIAG.SetPortRcvRFDiscriminator( msrPorts,  CrossOverDiscriminator);
    }
}


//--------------------------------------------------------------------------------------------------------
void RFMUXBase::DiscrCrossOver_EndFreqLoop( int *pFreqLoopIndex)
{
    // Repeat the same frequency when at the cross over frequency
    if( UseCrossOverDiscriminator)
    {
        pFreqLoopIndex[0] = *pFreqLoopIndex - 1; // repeat the cross over frequency
        RFMUX_TRACE_COUT << "Repeat Cross Over Frequency  pFreqLoopIndex was " << *pFreqLoopIndex << " decremented to " << pFreqLoopIndex[0] << endl;
    }

}


//--------------------------------------------------------------------------------------------------------
FloatS1D RFMUXBase::GetDiscCalFrequencies(RF_PORT_DISCRIMINATOR discriminator,FloatS1D freqs, bool isVaunix)
{

FloatS1D newFreqList(1000000);
   double startFreq = 10e6;
   double stopFreq =  8.5e9;
   double bestStartFreq = 10e6;
   double bestStopFreq = 8.5e9;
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
          stopFreq =  8.5e9;  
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

//-------------------------------------------------------------------------------------------------
double RFMUXBase::GetRDSrcPathGainCalfactor(int pmePort, RFSrcPathS srcPath, UnsignedS toneMode, UnsignedS genOpt, FloatS freq)
{   // return RD ref port path gain calfactor behind PMEport w/o interpolation
        RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON); 
        UTL_CAL_OBJECT*  RDCalObject = NULL; 
        RDCalObject = RFDIAG.GetCalObject(RF_SYSTEM_REDDRAGON);  
        
        if (RDCalObject==NULL)
            cout << " RD calObj not found!" << endl;
              
        // grab RD ref port behind PME port  
        int rdPort = MapPMEportToRDrefPort(pmePort);

        double calFactor = 0.0;
        RFFactorTypeS factorTypeS = (RF_CALIBRATION_COEFFICIENT_TYPE)REDDRAGON_SCALAR_SOURCE_PRIMARY_REFERENCE_PATH_GAIN;
        double* cf = RDCalObject->Get( factorTypeS, rdPort, srcPath, toneMode, genOpt, 1, 0, 0, 0, freq, false);
        if( cf!=NULL) 
            calFactor = cf[0]; 

        RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX); 
        return calFactor;
} // GetRDSrcPathGainCalfactor

//-------------------------------------------------------------------------------------------------
double RFMUXBase::GetRDawgModulationCalfactorGainI(UnsignedS genID, int awgFilterKey, int awgType, FloatS freq)
{   // return RD ref port path gain calfactor behind PMEport with interpolation

        RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON); 
        UTL_CAL_OBJECT*  RDCalObject = NULL; 
        RDCalObject = RFDIAG.GetCalObject(RF_SYSTEM_REDDRAGON);  
        
        if (RDCalObject==NULL)
            cout << " RD calObj not found!" << endl;
              
        // grab RD ref port behind PME port  
        int rdPort = 1;//MapPMEportToRDrefPort(pmePort);

        double calFactor = 0.0;
        RFFactorTypeS factorTypeS = (RF_CALIBRATION_COEFFICIENT_TYPE)REDDRAGON_AWG_MODULATION;
        double* cf = RDCalObject->Get( factorTypeS, rdPort, genID, awgFilterKey, awgType, 0, 0, 0, 0, freq, true);
        if( cf!=NULL) 
            calFactor = cf[3]; 

        RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX); 
        return calFactor;
} // GetRDawgModulationCalfactorGainI

//-------------------------------------------------------------------------------------------------
double RFMUXBase::GetRDawgModulationCalfactorGainQ(UnsignedS genID, int awgFilterKey, int awgType, FloatS freq)
{   // return RD ref port path gain calfactor behind PMEport with interpolation

        RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON); 
        UTL_CAL_OBJECT*  RDCalObject = NULL; 
        RDCalObject = RFDIAG.GetCalObject(RF_SYSTEM_REDDRAGON);  
        
        if (RDCalObject==NULL)
            cout << " RD calObj not found!" << endl;
              
        // grab RD ref port behind PME port  
        int rdPort = 1;//MapPMEportToRDrefPort(pmePort);

        double calFactor = 0.0;
        RFFactorTypeS factorTypeS = (RF_CALIBRATION_COEFFICIENT_TYPE)REDDRAGON_AWG_MODULATION;
        double* cf = RDCalObject->Get( factorTypeS, rdPort, genID, awgFilterKey, awgType, 0, 0, 0, 0, freq, true);
        if( cf!=NULL) 
            calFactor = cf[4]; 

        RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX); 
        return calFactor;
} // GetRDawgModulationCalfactorGainQ

//-------------------------------------------------------------------------------------------------
double RFMUXBase::GetRDtemperature(PinM PMEpin, IntS location)
{   // return RD ref port temperature degC
   
        // grab RD ref pin behind PME pin  
        PinM RDrefPin = MapPMEpinToRDrefPinXseries(PMEpin);
        FloatM portTemp, simTemp(30);
        RF.ReadTemperature(RDrefPin, location, portTemp, simTemp);

        return portTemp[SITE_1];
} // GetRDtemperature

//-------------------------------------------------------------------------------------------------
double RFMUXBase::GetPMEtemperature(PinM PMEpin)
{   // return PME temperature degC
  
        // grab PME port# behind PME pin  
        int pmePortNum = GetChanFromPinM(PMEpin);
        int module = RFMUX_MODULE_NUM_FROM_PIN(pmePortNum);
        int section = RFMUX_MODULE_SECTION_FROM_PIN (pmePortNum); 

        RFMuxMonitorS muxMonitors[2];
        muxMonitors[0] = RF_MUX_TEMP_1;
        muxMonitors[1] = RF_MUX_TEMP_2;
        
        FloatS portTemp = RFDIAG.ReadMuxMonitor (RF_BRICK_1, module, muxMonitors[section - 1]);
            
        return portTemp;
} // GetPMEtemperature

//-------------------------------------------------------------------------------------------------
double  RFMUXBase::GetRDMsrPathGainCalfactor( int pmePort, int msrPath, int discriminatorKey, int diplexerKey, int portMsrFilterKey, int msbFilterKey, int digFilterKey, int digConvKey, double freq)
{   // return RD ref port path gain calfactor behind PMEport w/o interpolation
        RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON); 
        UTL_CAL_OBJECT*  RDCalObject = NULL; 
        RDCalObject = RFDIAG.GetCalObject(RF_SYSTEM_REDDRAGON);  
        
        if (RDCalObject==NULL)
            cout << " RD calObj not found!" << endl;
              
        // grab RD ref port behind PME port  
        int rdPort = MapPMEportToRDrefPort(pmePort);

        double calFactor = 0.0;
        RFFactorTypeS factorTypeS = (RF_CALIBRATION_COEFFICIENT_TYPE)REDDRAGON_SCALAR_MEASURE_PATH_ABS_GAIN;
        double* cf = RDCalObject->Get( factorTypeS, rdPort, msrPath, discriminatorKey,  diplexerKey, portMsrFilterKey, msbFilterKey, digFilterKey, digConvKey, freq, false);
        if( cf!=NULL) 
            calFactor = cf[0]; 

        RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX); 
        return calFactor;
} // GetRDMsrPathGainCalfactor

//-------------------------------------------------------------------------------------------------
PinM RFMUXBase::MapPMEpinToRDrefPinXseries(PinM PMEpin)
{   // this function returns RD ref pin (for example "Slot230_RF_25") behind PME rf pin (for example "Slot230_RF_33")
//                               // refRDpin                   PMEchans
//    StringS1D RF25(2); RF25[0] = "Slot228_RF_25"; RF25[1] = "RF_33 RF_41 RF_49 RF_57";
//    StringS1D RF26(2); RF26[0] = "Slot229_RF_26"; RF26[1] = "RF_34 RF_42 RF_50 RF_58"; 
//    StringS1D RF27(2); RF27[0] = "Slot228_RF_27"; RF27[1] = "RF_35 RF_43 RF_51 RF_59"; 
//    StringS1D RF28(2); RF28[0] = "Slot229_RF_28"; RF28[1] = "RF_36 RF_44 RF_52 RF_60"; 
//    StringS1D RF29(2); RF29[0] = "Slot228_RF_29"; RF29[1] = "RF_37 RF_45 RF_53 RF_61"; 
//    StringS1D RF30(2); RF30[0] = "Slot229_RF_30"; RF30[1] = "RF_38 RF_46 RF_54 RF_62"; 
//    StringS1D RF31(2); RF31[0] = "Slot228_RF_31"; RF31[1] = "RF_39 RF_47 RF_55 RF_63"; 
//    StringS1D RF32(2); RF32[0] = "Slot229_RF_32"; RF32[1] = "RF_40 RF_48 RF_56 RF_64"; 
    IntS PMEport = GetChanFromPinM( PMEpin);
    IntS RDrefPort = MapPMEportToRDrefPort(PMEport);
    if ((RDrefPort%2) == 1)
        return "Slot228_RF_"+RDrefPort.GetText();
    else
        return "Slot229_RF_"+RDrefPort.GetText();        
}

//-------------------------------------------------------------------------------------------------
int RFMUXBase::MapPMEportToRDrefPort(int PMEport)
{   // this function returns RD ref port# (for example 25) behind PME rf port (for example 33)
//                               // refRDpin                   PMEchans
//    StringS1D RF25(2); RF25[0] = "Slot228_RF_25"; RF25[1] = "RF_33 RF_41 RF_49 RF_57";
//    StringS1D RF26(2); RF26[0] = "Slot229_RF_26"; RF26[1] = "RF_34 RF_42 RF_50 RF_58"; 
//    StringS1D RF27(2); RF27[0] = "Slot228_RF_27"; RF27[1] = "RF_35 RF_43 RF_51 RF_59"; 
//    StringS1D RF28(2); RF28[0] = "Slot229_RF_28"; RF28[1] = "RF_36 RF_44 RF_52 RF_60"; 
//    StringS1D RF29(2); RF29[0] = "Slot228_RF_29"; RF29[1] = "RF_37 RF_45 RF_53 RF_61"; 
//    StringS1D RF30(2); RF30[0] = "Slot229_RF_30"; RF30[1] = "RF_38 RF_46 RF_54 RF_62"; 
//    StringS1D RF31(2); RF31[0] = "Slot228_RF_31"; RF31[1] = "RF_39 RF_47 RF_55 RF_63"; 
//    StringS1D RF32(2); RF32[0] = "Slot229_RF_32"; RF32[1] = "RF_40 RF_48 RF_56 RF_64"; 
    
    // look for the right RD ref chan    
    if (PMEport==33 || PMEport==41 || PMEport==49 || PMEport==57)
        return 25;
    else if (PMEport==34 || PMEport==42 || PMEport==50 || PMEport==58)
        return 26;
    else if (PMEport==35 || PMEport==43 || PMEport==51 || PMEport==59)
        return 27;
    else if (PMEport==36 || PMEport==44 || PMEport==52 || PMEport==60)
        return 28;
    else if (PMEport==37 || PMEport==45 || PMEport==53 || PMEport==61)
        return 29;
    else if (PMEport==38 || PMEport==46 || PMEport==54 || PMEport==62)
        return 30;
    else if (PMEport==39 || PMEport==47 || PMEport==55 || PMEport==63)
        return 31;
    else if (PMEport==40 || PMEport==48 || PMEport==56 || PMEport==64)
        return 32;
    else    
        return PMEport;
}

//--------------------------------------------------------------------------------------------------------
bool RFMUXBase::GetBrickAndModule(PinML msrPort, RF_BRICK& brick, RF_MODULE& module)
{
    RFMUX_TRACE("RFMUXBase::GetBrickAndModule", "ENTER")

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
    if( RfmuxTrace) cout << "msrPort=" << msrPort << ", brick=" << brick << ", module=" << module << ", rtnVal=" << rtnVal << endl;
    
    RFMUX_TRACE("RFMUXBase::GetBrickAndModule", "EXIT")
    return( rtnVal );
}


//--------------------------------------------------------------------------------------------------------
FloatS RFMUXBase::GetDiplexerFrequency(RF_PORT_DIPLEXER diplexer)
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
            freq = 7.0e6;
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
RF_PORT_DISCRIMINATOR RFMUXBase::GetDiscriminator(FloatS freq)
{
    return REDDRAGON_SUPPORT::GetRcvPortDiscriminator(freq,1);
}

//--------------------------------------------------------------------------------------------------------
void RFMUXBase::GetPortFilterValues(RF_PORT_FILTER filter, RF_FILTER_TYPE& filterType, FloatS& filterFreq)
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
            cout << "Internal Error: Unknown RF_PORT_FILTER value " << filter << " passed to RFMUXBase::GetPortFilterValues()" << endl;
            filterType = RF_FILTER_NONE;
            filterFreq = 0.0;
            break;
    }
}

//--------------------------------------------------------------------------------------------------------
void RFMUXBase::GetMSBFilterValues(RF_MSB_FILTER filter, RF_FILTER_TYPE& filterType, FloatS& filterFreq)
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
            cout << "Internal Error: Unknown RF_MSB_FILTER value " << filter << " passed to RFMUXBase::GetMSBFilterValues()" << endl;
            filterType = RF_FILTER_NONE;
            filterFreq = 0.0;
            break;
    }
}

//--------------------------------------------------------------------------------------------------------
FloatM1D RFMUXBase::GetAutoCalLbS12Mag(const PinML& srcPorts, const PinML& msrPorts, const RFAutoCalConnectModeS connectMode, const FloatM1D& frequencies)
{
    RFMUX_TRACE("RFMUXBase::GetAutoCalLbS12Mag", "ENTER")

    // get autocal loadboard cal factors 
    RFMUX_TRACE(  "msrPorts.GetNumPins();" , "CALL" )
    UnsignedS numPorts = msrPorts.GetNumPins();
    RFMUX_TRACE(  "numPorts" ,  numPorts  )

    FloatM2D lb_factors(numPorts,8); // [0]s11real, [1]s11imag, [2]s12real, [3]s12imag, 4] s21real [5]s21imag, [6]s22real [7]s22imag
    lb_factors = 0.0; //dB
    FloatM2D sim_data(numPorts,8); 
    sim_data = 0.0;	//dB

    if( RfmuxTrace )	
        cout << "RF.ReadAutoCalLoadBoardFactors(" << srcPorts << ", " << msrPorts << ", " << connectMode << ", " << frequencies << ", " << lb_factors << ", " << sim_data << "); "  << endl;
    if( !using_sim)
    {
        RF.ReadAutoCalLoadBoardFactors(srcPorts, msrPorts, connectMode, frequencies, lb_factors, sim_data );	
    }
    else
    {
        lb_factors = sim_data; // TODO: driver needes fixing
    }
    RFMUX_TRACE(  "lb_factors" ,  lb_factors  )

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
        if( RfmuxTrace )
        {
            cout << "RealImagArgs[0] = " << RealImagArgs[0] << endl;
            cout << "RealImagArgs[1] = " << RealImagArgs[1] << endl;
        }
        if( RealImagArgs[0]!=0.0 || RealImagArgs[1]!=0.0 ) // protect against all zero factors
            lb_s12Mags.SetValue(i, 10.0*MATH.Log( MATH.SumOfSquares( RealImagArgs)  )  );
    }   
RFMUX_TRACE(  "lb_s12Mags" ,  lb_s12Mags  )

    RFMUX_TRACE("RFMUXBase::GetAutoCalLbS12Mag", "EXIT")
    return( lb_s12Mags );
}



//--------------------------------------------------------------------------------------------------------
//TODO REMOVE
void RFMUXBase::ReadTimeAndFreqDomainAndPlot(bool enable, const PinML& msrPorts, StringS& conditionsString)
{
    RFMUX_TRACE("RFMUXBase::ReadTimeAndFreqDomainAndPlot", "ENTER")

    if( enable==true)
    {                  
         RFMUX_TRACE("Enable", "True")
                          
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
        RFMUX_TRACE("Enable", "False")
    }
    
    RFMUX_TRACE("RFMUXBase::ReadTimeAndFreqDomainAndPlot", "EXIT")
    return;
} // end ReadTimeAndFreqDomainAndPlot()



#ifdef UNUSED_CODE
//--------------------------------------------------------------------------------------------------------
FloatS RFMUXBase::ReadDetector(const PinML& msrPorts, const int detAvgNum, double detSettleDelay)
{
    RFMUX_TRACE("RFMUXBase::ReadDetector", "ENTER")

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
        if(RfmuxTrace) cout << "detV[" << a << "]=" << detV << endl;
        detectorVoltage += detV;
    }
    detectorVoltage /= (double)detAvgNum;
    RFMUX_TRACE("detectorVoltage",  detectorVoltage)

    RFMUX_TRACE("RFMUXBase::ReadDetector", "EXIT")
    return detectorVoltage;
}
#endif //UNUSED_CODE
// Measure the detector power reading to digitizer power reading slopes of two segments on the curve and return the difference
// The ideal value of the slope is 1 and the difference between slopes should be zero.
//--------------------------------------------------------------------------------------------------------
double RFMUXBase::CheckDetVsDigDeltaSlope(RF_RCV_PATH& path, PinML& srcPorts, PinML& msrPorts, double srcLevel1, double srcLevel2, double srcLevel3, bool enablePlot)
{
    RFMUX_TRACE("RFMUXBase::CheckDetVsDigDeltaSlope", "ENTER")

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
    if(RfmuxTrace)	cout << "Lock the source path:  RF.SetSource(" << srcPorts << ", " << srcPathLockLevelsM1D << ", " << lockFreqM1D << ");" << endl;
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
        if(RfmuxTrace) cout << "RF.SetSource(" << srcPorts << ", " << srcLevel << ", " << freqM1D << ");" << endl;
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
        RFMUX_TRACE("digRdgM1D",  digRdgM1D)

        // Read IF detector
        FloatS detVoltageS;
        GetBrickAndModule(msrPorts, brick, module);
        if(RfmuxTrace) cout << "RFDIAG.ReadPortMonitor( " << brick << ", " << module << ", RF_PORT_DETECTOR_5); " <<  endl;
        if(!using_sim) 
            detVoltageS = RFDIAG.ReadPortMonitor(brick, module, RF_PORT_DETECTOR_5, 0.100); // const FloatS& DetectorWait = 50e-3);
        else
            detVoltageS = 0.0;
        RFMUX_TRACE("detVoltageS",  detVoltageS)
        FloatS detRdgS = (detVoltageS - 0.6) / (-0.025);
        RFMUX_TRACE("detRdgS",  detRdgS)

        // Get autocal loadboard thru magnitude factors
        FloatM1D lb_s12MagsM1D = GetAutoCalLbS12Mag(srcPorts, msrPorts, RF_AUTOCAL_THRU_10DB, freqM1D);
        RFMUX_TRACE("lb_s12MagsM1D",  lb_s12MagsM1D)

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

    RFMUX_TRACE("RFMUXBase::CheckDetVsDigDeltaSlope", "EXIT")
    return deltaSlope;
} // CheckDetVsDigDeltaSlope


//--------------------------------------------------------------------------------------------------------
//TODO remove
void RFMUXBase::FillCalIFFreqArray(double *ifFreqs, int numIfFreqs, double nomLOOffsetFreq, double incFreq, int filterCombo, double DebugIFFreq, double cutoffFreq, double minFreq)
{
    RFMUX_TRACE("RFMUXBase::FillCalIFFreqArray( );", "ENTER")

    // reference frequency for all other measurements
    ifFreqs[0] = (double)((int)((nomLOOffsetFreq) / incFreq)) * incFreq;

    double ifFreqStart = 0.90 * minFreq;
    double ifFreqStop = 1.10 * cutoffFreq;
    double ifFreqRange = ifFreqStop - ifFreqStart;
    double ifFreqStep = ifFreqRange/(numIfFreqs-1);
    RFMUX_TRACE("ifFreqStart", ifFreqStart)
    RFMUX_TRACE("ifFreqStop", ifFreqStop)
    RFMUX_TRACE("ifFreqRange", ifFreqRange)
    RFMUX_TRACE("ifFreqStep", ifFreqStep)

        // frequencies over the FilterCombo range
    for( int f = 1; f <= numIfFreqs; f++ )
        {
            if(DebugIFFreq == 0.0)
            {
                RFMUX_TRACE("f ", f )
                ifFreqs[f] = ifFreqStart + ((f-1)*ifFreqStep);
                RFMUX_TRACE("ifFreqs[f] ",ifFreqs[f])
                    ifFreqs[f] = (double)((int)(ifFreqs[f] / incFreq)) * incFreq;
                RFMUX_TRACE("ifFreqs[f] ",ifFreqs[f])
            }
            else
            {
                // same frequency for repeatability analysis
                ifFreqs[f] = (double)((int)(DebugIFFreq / incFreq)) * incFreq;
            }
            if(RfmuxTrace) cout << "\tifFreqs[" << f << "] = " << ifFreqs[f] << endl;
        }

    RFMUX_TRACE("RFMUXBase::FillCalIFFreqArray( );", "EXIT")
} // FillCalIFFreqArray


#ifdef UNUSED_CODE
// Diagnostic Frequency Functionality
//--------------------------------------------------------------------------------------------------------
doubleSet RFMUXBase::GetDiagnoticFrequencyList(const char *DiagFreqFilename, const char *rfSetupModeString)
{
    RFMUX_TRACE("RFMUXBase::GetDiagnoticFrequencyList", "ENTER")
    RFMUX_TRACE("DiagFreqFilename", DiagFreqFilename)
    RFMUX_TRACE("rfSetupModeString", rfSetupModeString)

    doubleSet diagFreqList;

    string requestMode = rfSetupModeString;

    // create Default name of Diagnostic Frequency File
    string DiagFile = "";
    DiagFile = getenv("CUSTOMER_DIR");
    DiagFile += "/unison/dcv/tasks/reddragon/";

    // Use DiagFreqFilename if not NULL
    if(DiagFreqFilename != NULL) DiagFile += DiagFreqFilename;
    else DiagFile += "RFMUXCalibration_RFCALCFG.csv";
    RFMUX_TRACE("DiagFile",  DiagFile)

    // Read the Diagnostic Frequencies into the UTLFocusFrequencySupport class
       int numFF = 0;
    numFF = UTLFocusFrequencySupport::ReadFocusFreqFiles(SORTED_BY_MODE, "DEFAULT_RFCALCFG.csv", true, DiagFile.c_str());
    RFMUX_TRACE("numFF",  numFF)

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
                RFMUX_TRACE("dataFreq",  dataFreq)
            }
        }
    }
    RFMUX_TRACE("insertCount",  insertCount)

    RFMUX_TRACE("RFMUXBase::GetDiagnoticFrequencyList", "EXIT")
    return diagFreqList;
}

//--------------------------------------------------------------------------------------------------------
bool RFMUXBase::IsDiagnosticFrequency(double freq, doubleSet& diagFreqList)
{
    RFMUX_TRACE("RFMUXBase::IsDiagnosticFrequency", "ENTER")

       bool rtnBool = false;

    doubleSet::iterator iterlist;
    iterlist = find(diagFreqList.begin(), diagFreqList.end(), freq);
    if(iterlist != diagFreqList.end()) rtnBool = true;
    else rtnBool = false;
    RFMUX_TRACE("rtnBool", rtnBool)

    RFMUX_TRACE("RFMUXBase::IsDiagnosticFrequency", "EXIT")
    return rtnBool;
}
#endif //UNUSED_CODE
//--------------------------------------------------------------------------------------------------------
float RFMUXBase::RFMUXSourceVerifyGetTolerance(bool IsModeCW, float frequency, float level, bool splitMode)
{
    //RFMUX_TRACE("RFMUXBase::RFMUXSourceVerifyGetTolerance", "ENTER")

    RF_SCALAR_SOURCE_VERIFY_MODE SrcMode;
    if(splitMode)
        SrcMode = IsModeCW ? RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT : RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT;
    else
        SrcMode = IsModeCW ? RF_SCALAR_SOURCE_VERIFY_MODE_CW : RF_SCALAR_SOURCE_VERIFY_MODE_2TONE;
    RF_SCALAR_SOURCE_VERIFY_FREQUENCY_RANGE FrequencyRange;
    RF_SCALAR_SOURCE_VERIFY_LEVEL_RANGE LevelRange;
    float Tolerance = 0.1;

    if(frequency >= 6.0e9)
    {
        FrequencyRange = RF_SCALAR_SOURCE_VERIFY_FREQUENCY_6G_8500M;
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

    //RFMUX_TRACE("RFMUXBase::RFMUXSourceVerifyGetTolerance", "EXIT")
    return Tolerance;
} // RFMUXSourceVerifyGetTolerance


int RFMUXBase::ScalarVerifyGetLevelRange(double frequency, double level)
{
    int LevelRange;
    if(level > +19.0)
        LevelRange = 0;
    else if(level > +3.0)
        LevelRange = 1;
    else if(level > -12.0)
        LevelRange = 2;
    else if(level > -27.0)
        LevelRange = 3;
    else if(level > -42.0)
        LevelRange = 4;
    else if(level > -57.0)
        LevelRange = 5;
    else
        LevelRange = 6;
    return LevelRange;
}


// Human readable names for plots
const char* RFMUXBase::ScalarVerifyGetLevelRangeName(double frequency, double level)
{
    const char* LevelRange(nullptr);
    if(level > +19.0)
    {
        LevelRange = "+23";
    }
    else if(level > +3.0)
    {
        LevelRange = "+19";
    }
    else if(level > -12.0)
    {
        LevelRange = " +3";
    }
    else if(level > -27.0)
    {
        LevelRange = "-12";
    }
    else if(level > -42.0)
    {
        LevelRange = "-27";
    }
    else if(level > -57.0)
    {
        LevelRange = "-42";
    }
    else
    {
        LevelRange = "-57";
    }
    return LevelRange;
}

double RFMUXBase::ScalarVerifyGetFreqBand(double frequency, bool isSrc)
{
    double FrequencyRange;

    if (isSrc) {
        if(frequency >= 6.0e9)
            FrequencyRange = 8.5e9;
        else if(frequency >= 5.5e9)
            FrequencyRange = 6e9;
        else if(frequency >= 4.2e9)
            FrequencyRange = 5.5e9;
        else if(frequency >= 3e9)
            FrequencyRange = 4.2e9;
        else if(frequency >= 1.0e9)
            FrequencyRange = 3e9;
        else if(frequency >= 600.0e6)
            FrequencyRange = 1e9;
        else if(frequency >= 300.0e6)
            FrequencyRange = 600e6;
        else if(frequency > 100.0e6) //Force 100MHz to use the 10MHz-100MHz limits
            FrequencyRange = 300e6;
        else
            FrequencyRange = 100e6;
    } else {
        if(frequency >= 6.0e9)
            FrequencyRange = 8.5e9;
        else if(frequency >= 3.0e9)
            FrequencyRange = 6e9;
        else if(frequency >= 1.0e9)
            FrequencyRange = 3e9;
        else if(frequency >= 600.0e6)
            FrequencyRange = 1e9;
        else if(frequency >= 300.0e6)
            FrequencyRange = 600e6;
        else if(frequency >= 100.0e6)
            FrequencyRange = 300e6;
        else
            FrequencyRange = 100e6;
    }

    return FrequencyRange;
}

//--------------------------------------------------------------------------------------------------------
RFMUXBase::Limit_struct RFMUXBase::ScalarVerifyGetTolerance(double frequency, double level)
{
    //RFMUX_TRACE("RFMUXBase::ScalarVerifyGetTolerance", "ENTER")
    // Build strings for looking up limits in rfmux_vrf.xml e.g. "ScaMsrTol_10GHz_M57dBm"

    const char* FrequencyRange(nullptr);
    if(frequency >= 6.0e9)
    {
        FrequencyRange = "8500MHz";
    }
    else if(frequency >= 3.0e9)
    {
        FrequencyRange = "6GHz";
    }
    else if(frequency >= 1.0e9)
    {
        FrequencyRange = "3GHz";
    }
    else if(frequency >= 600.0e6)
    {
        FrequencyRange = "1GHz";
    }
    else if(frequency >= 300.0e6)
    {
        FrequencyRange = "600MHz";
    }
    else if(frequency > 100.0e6) //Force 100MHz to use the 10MHz-100MHz limits
    {
        FrequencyRange = "300MHz";
    }
    else
    {
        FrequencyRange = "100MHz";
    }


    const char* LevelRange(nullptr);
    if(level > +19.0)
    {
        LevelRange = "23";
    }
    else if(level > +3.0)
    {
        LevelRange = "19";
    }
    else if(level > -12.0)
    {
        LevelRange = "3";
    }
    else if(level > -27.0)
    {
        LevelRange = "M12";
    }
    else if(level > -42.0)
    {
        LevelRange = "M27";
    }
    else if(level > -57.0)
    {
        LevelRange = "M42";
    }
    else
    {
        LevelRange = "M57";
    }

    const int buffLen = 32;
    char buff[buffLen];
    snprintf(buff, buffLen, "ScaMsrTol_%s_%sdBm", FrequencyRange , LevelRange);
    StringS limitName(buff);

    Limit_struct lims = RFMUXBase::GetLimits(limitName);

    return lims;
} // ScalarVerifyGetTolerance


void RFMUXBase::ScalarVerifyGetFreqErrLimitLines(Plottable::AdditionalTraces& traces, double maxLevel, double minLevel, double maxFreq, double minFreq, bool isSrc, double LimitScale, bool portExpSplit)
{
    // There are 7 spec lines in the SVM, but only 5 are unique.
    double msrUniqueLevels[] = { +23, +3, -12, -27, -42, -120 };
    int numMsrUniqueLevels = sizeof(msrUniqueLevels)/sizeof(msrUniqueLevels[0]) - 1/*omit -120*/;
    // There are 10 spec lines in the SVM, but only 6 are unique and applicable (7-10dBm range)
    double srcUniqueLevels[] = { +7, +4, 0, -10, -40, -60, -120 };
    int numSrcUniqueLevels = sizeof(srcUniqueLevels)/sizeof(srcUniqueLevels[0]) - 1/*omit -120*/;
    int numUniqueLevels(isSrc ? numSrcUniqueLevels : numMsrUniqueLevels);
    double* uniqueLevels(isSrc ? srcUniqueLevels : msrUniqueLevels);
    traces.resize(numUniqueLevels);
    char buff[100];
    for (int lll = 0; lll < numUniqueLevels; ++lll) {
        double level = uniqueLevels[lll];
        if (level > maxLevel) {
            if (lll+1 < numUniqueLevels && uniqueLevels[lll+1] >= maxLevel)
                continue;
            level = maxLevel;   // Prevent limits from going higher than data
        }
        snprintf(buff, sizeof(buff), "Limits %.2f to %.2fdBm", level, uniqueLevels[lll+1]);
        traces[lll].traceName = buff;
        traces[lll].pinIdx = -1;    // Not specific to a pin
        // Put upper + lower limit in same trace so they get one name and the same color
        for (int lower = 0; lower <= 1; ++lower) {
            double freq = minFreq;
            do {
                RFMUXBase::Limit_struct lims;
                if (isSrc) {
                    double tol = RFMUXSourceVerifyGetTolerance(true, freq, level, portExpSplit/*PortEXP splitMode*/);
                    lims.dlogLoLimS = -tol*LimitScale;
                    lims.dlogHiLimS =  tol*LimitScale;
                    lims.dlogTargetS = 0.0;
                } else {
                    lims = ScalarVerifyGetTolerance(freq, level);
                    lims.dlogLoLimS *= LimitScale;
                    lims.dlogHiLimS *= LimitScale;
                }
                double lim(level + (lower ? lims.dlogLoLimS : lims.dlogHiLimS));
                traces[lll].trace.emplace_back(freq, level, lim);
                freq = ScalarVerifyGetFreqBand(freq + 1/*handle < vs <=*/, isSrc);
                if (freq > maxFreq)
                    freq = maxFreq;
                traces[lll].trace.emplace_back(freq, level, lim);
            } while (freq < maxFreq);
            // Separate upper trace from lower trace
            traces[lll].trace.emplace_back(    freq, level, NAN);
        }
    }
}


void RFMUXBase::ScalarVerifyGetLinearityErrLimitLines(Plottable::AdditionalTraces& traces, double maxLevel, double minLevel, double maxFreq, double minFreq, bool isSrc, double LimitScale)
{
    // TODO: uniqueLevels here is a duplicate of fn above and there are hard coded values in other limits code as well.  Extract limits related values into a class which maintains a table of limit values and the arrays of frequencies and levels (and the operation for comparison (< vs <=) since it is not consistent.)  Read frequencies and levels from XML file?  Optimize out rows/columns in spec table which are the same as their neighbors to minimize the number of Limit lines we need to draw?  Pull limits class out of RFMUXBase.h so only code which needs it takes the compile time hit.  Ditto for plotting functions.
    // There are 7 spec lines in the SVM, but only 5 are unique.
    double msrUniqueLevels[] = { +23, +3, -12, -27, -42, -120 };
    int numMsrUniqueLevels = sizeof(msrUniqueLevels)/sizeof(msrUniqueLevels[0]) - 1/*omit -120*/;
    // There are 10 spec lines in the SVM, but only 6 are unique and applicable (7-10dBm range)
    double srcUniqueLevels[] = { +7, +4, 0, -10, -40, -60, -120 };
    int numSrcUniqueLevels = sizeof(srcUniqueLevels)/sizeof(srcUniqueLevels[0]) - 1/*omit -120*/;
    int numUniqueLevels(isSrc ? numSrcUniqueLevels : numMsrUniqueLevels);
    double* uniqueLevels(isSrc ? srcUniqueLevels : msrUniqueLevels);
    // There are 7 frequencies in the measure SVM, 9 in the Source
    traces.resize(isSrc ? 9 : 7);
    char buff[100];
    int freqIdx(0);
    double freq(minFreq);
    do {
        // Put upper + lower limit in same trace so they get one name and the same color
        for (int lower = 0; lower <= 1; ++lower) {
            double level = uniqueLevels[0];
            for (int lll = 0; lll < numUniqueLevels; ) {
                if (level > maxLevel) {
                    if (lll+1 < numUniqueLevels && uniqueLevels[lll+1] >= maxLevel) {
                        ++lll;
                        continue;
                    }
                    level = maxLevel;   // Prevent limits from going higher than data
                }
                RFMUXBase::Limit_struct lims;
                if (isSrc) {
                    double tol = RFMUXSourceVerifyGetTolerance(true, freq, level, false/*PortEXP splitMode*/);
                    lims.dlogLoLimS = -tol*LimitScale;
                    lims.dlogHiLimS =  tol*LimitScale;
                    lims.dlogTargetS = 0.0;
                } else {
                    lims = ScalarVerifyGetTolerance(freq, level);
                    lims.dlogLoLimS *= LimitScale;
                    lims.dlogHiLimS *= LimitScale;
                }
                double lim(level + (lower ? lims.dlogLoLimS : lims.dlogHiLimS));
                traces[freqIdx].trace.emplace_back(freq, level, lim);
                ++lll;
                level = uniqueLevels[lll];
                if (level < minLevel)
                    level = minLevel;
                lim = level + (lower ? lims.dlogLoLimS : lims.dlogHiLimS);
                traces[freqIdx].trace.emplace_back(freq, level, lim);
                if (level == minLevel)
                    break;
            }
            // Separate upper trace from lower trace
            traces[freqIdx].trace.emplace_back(    freq, level, NAN);
        }
        double prevFreq = freq;
        freq = ScalarVerifyGetFreqBand(freq + 1e6/*handle < vs <=*/, isSrc);
        snprintf(buff, sizeof(buff), "Limits %.0f to %.0f MHz", prevFreq*1e-6, freq*1e-6);
        traces[freqIdx].traceName = buff;
        traces[freqIdx].pinIdx = -1;    // Not specific to a pin
        ++freqIdx;
    } while (freq < maxFreq);
}



float RFMUXBase::REDDRAGONSourceDlinGetTolerance(float frequency, float level) {//Dlin to DLin for everything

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

    //RFMUX_TRACE("RFMUXBase::REDDRAGONSourceDlinGetTolerance", "EXIT")
    return Tolerance;
} // REDDRAGONSourceDlinGetTolerance

//--------------------------------------------------------------------------------------------------------
float RFMUXBase::GetTolerance(const StringS& limitName)
{
    //RFMUX_TRACE("RFMUXBase::GetTolerance", "ENTER")
    float tolerance = 0;
    FloatS dlogTargetS = 0;
    FloatS dlogLoLimS = -100;
    FloatS dlogHiLimS = 100;
    
    GetTaskLimits(limitName, dlogTargetS, dlogLoLimS, dlogHiLimS, dlogTargetS, dlogLoLimS, dlogHiLimS);
    tolerance = dlogHiLimS;

    //RFMUX_TRACE("RFMUXBase::GetTolerance", "EXIT")
    return( tolerance );
}

//--------------------------------------------------------------------------------------------------------
RFMUXBase::Limit_struct RFMUXBase::GetLimits(const StringS& limitName)
{
    //RFMUX_TRACE("RFMUXBase::GetTolerance", "ENTER")

    Limit_struct tol = {0.0, 0.0, 0.0, 0.0};
    GetTaskLimits(limitName, tol.dlogConditionS, tol.dlogTargetS, tol.dlogLoLimS, tol.dlogHiLimS, tol.dlogConditionS, tol.dlogTargetS, tol.dlogLoLimS, tol.dlogHiLimS);

    //RFMUX_TRACE("RFMUXBase::GetTolerance", "EXIT")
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
   void RFMUXBase::ForceTrigger(PinML msrPins)
{
    RFMUX_TRACE("RFMUXBase::ForceTrigger", "ENTER")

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

   RFMUX_TRACE("RFMUXBase::ForceTrigger", "EXIT")
}


//--------------------------------------------------------------------------------------------------------
void RFMUXBase::PlotFloatS2DArray(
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
    RFMUX_TRACE("RFMUXBase::PlotFloatS2DArray", "ENTER")
    RFMUX_TRACE("inArray", inArray)
    RFMUX_TRACE("width", width)
    RFMUX_TRACE("length", length)
    RFMUX_TRACE("emptyVal", emptyVal)
    RFMUX_TRACE("plotFileName", plotFileName)
    RFMUX_TRACE("plotTitle", plotTitle)
    RFMUX_TRACE("plotXLabel", plotXLabel)
    RFMUX_TRACE("plotYLabel", plotYLabel)
    RFMUX_TRACE("plotDescription", plotDescription)
    RFMUX_TRACE("plotSeriesPrefix", plotSeriesPrefix)
    RFMUX_TRACE("plotShowGrid", plotShowGrid)
    RFMUX_TRACE("plotLinesPointsStyle", plotLinesPointsStyle)
    RFMUX_TRACE("plotSeriesSuffixArray", plotSeriesSuffixArray)
    RFMUX_TRACE("enablePlot", enablePlot)

    // Create a new array without the empty rows and plot it

    // count the rows that are not empty
    int rowCount = 0;
    for( int i_row = 0; i_row < length; i_row++ )
    {
        if(inArray[0][i_row] != emptyVal)
        {
            rowCount++;
            // RFMUX_TRACE("count i_row", i_row)
        }
        // Check for reset until generic datalogger or system throws an exception
        if(tr_sp->reset_flag != EVs_RUN_MODE)	throw std::exception();
    }
    RFMUX_TRACE("rowCount", rowCount)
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
        RFMUX_TRACE(" Skipping Plot since Array has less than 2 rows of data.", "ISSUE")
    }

    RFMUX_TRACE("RFMUXBase::PlotFloatS2DArray", "EXIT")
 } // PlotFloatS2DArray()
 
//--------------------------------------------------------------------------------------------------------
void RFMUXBase::StatisticsOfFloatS2DArray(
   const UTL::FloatS2D& inArray,          // S2D inArray[width][length]
   const UTL::IntS width,                 // dim1, Columns, 1 xaxis + N yaxis + 2 limits
   const UTL::IntS length,                // dim2, Rows, length of the Array
   const UTL::FloatS emptyVal             // initial value to be used to identify empty rows
   )
{
    RFMUX_TRACE("RFMUXBase::StatisticsOfFloatS2DArray", "ENTER")
    RFMUX_TRACE("inArray", inArray)
    RFMUX_TRACE("width", width)
    RFMUX_TRACE("length", length)
    RFMUX_TRACE("emptyVal", emptyVal)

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

    RFMUX_TRACE("RFMUXBase::StatisticsOfFloatS2DArray", "EXIT")
} // StatisticsOfFloatS2DArray






//TODO should be replaced everywhere by BinNumberReal MC20190925. Order of parameters is different
//--------------------------------------------------------------------------------------------------------
int RFMUXBase::CalculateBin(int    N,       // (in)    number of samples
                            double Fs,      // (in)    sampling frequency
                            double Ftone)   // (in)    desired tone frequency
{
    RFMUX_TRACE("RFMUXBase::CalculateBin", "ENTER")
    RFMUX_TRACE( "N", N)
    RFMUX_TRACE( "Fs", Fs)
    RFMUX_TRACE( "Ftone", Ftone)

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
    RFMUX_TRACE( "M", M)

    RFMUX_TRACE("RFMUXBase::CalculateBin", "EXIT")
    return M;
} // RFMUXBase::CalculateBin


PinML RFMUXBase::GetCheckerPinList()
{
    RFDIAG.SetRFSystem (RF_SYSTEM_RFMUX);
    int muxNumModules = RFDIAG.GetNumModules(RF_BRICK_1);
    PinML srcPinListBrick1, srcPinListBrick2;
    if (muxNumModules > 0)
        srcPinListBrick1 = "Slot230_RF_33 + Slot230_RF_35  + Slot230_RF_37 + Slot230_RF_39 + Slot230_RF_41 + Slot230_RF_43 + Slot230_RF_45 + Slot230_RF_47 + Slot230_RF_49 + Slot230_RF_51 + Slot230_RF_53 + Slot230_RF_55  + Slot230_RF_57 + Slot230_RF_59 + Slot230_RF_61 + Slot230_RF_63"; 
        
    
    if (muxNumModules == 4)
    {
        srcPinListBrick2 = "Slot230_RF_34 + Slot230_RF_36  + Slot230_RF_38 + Slot230_RF_40 + Slot230_RF_42 + Slot230_RF_44 + Slot230_RF_46 + Slot230_RF_48 + Slot230_RF_50 + Slot230_RF_52 + Slot230_RF_54 + Slot230_RF_56  + Slot230_RF_58 + Slot230_RF_60 + Slot230_RF_62 + Slot230_RF_64"; 
        return (srcPinListBrick1 + srcPinListBrick2);
    }
    return(srcPinListBrick1);
}



PinML RFMUXBase::GetCheckerBuddyPinList()
{
    RFDIAG.SetRFSystem (RF_SYSTEM_RFMUX);
    int muxNumModules = RFDIAG.GetNumModules(RF_BRICK_1);
    PinML msrPinListBrick1;

    if (muxNumModules > 0)
        msrPinListBrick1 = "Slot230_RF_35 + Slot230_RF_33 +  Slot230_RF_39 + Slot230_RF_37 + Slot230_RF_43 + Slot230_RF_41 + Slot230_RF_47 + Slot230_RF_45 + Slot230_RF_51 + Slot230_RF_49 + Slot230_RF_55 + Slot230_RF_53  + Slot230_RF_59 + Slot230_RF_57 + Slot230_RF_63 + Slot230_RF_61";
    
    // 4 modules = both odd and even pins (dual RD brick)
    if (muxNumModules == 4)
    {
        PinML msrPinListBrick2 = "Slot230_RF_36 + Slot230_RF_34 +  Slot230_RF_40 + Slot230_RF_38 + Slot230_RF_44 + Slot230_RF_42 + Slot230_RF_48 + Slot230_RF_46 + Slot230_RF_52 + Slot230_RF_50 + Slot230_RF_56 + Slot230_RF_54  + Slot230_RF_60 + Slot230_RF_58 + Slot230_RF_64 + Slot230_RF_62";
        return (msrPinListBrick1 + msrPinListBrick2);
    }
    return(msrPinListBrick1);
}





//--------------------------------------------------------------------------------------------------------
PinM RFMUXBase::GetFirstPinForBrick(int brickNum)
{
    PinML rfmuxPins("ALL_PORTEXP");
    PinM rfPin;

    rfPin = rfmuxPins[0];

    return rfPin;
}

//--------------------------------------------------------------------------------------------------------
PinM RFMUXBase::GetFirstPinForRDBrick(int brickNum)
{
    PinML reddragonPins("ALL_RED_DRAGON");
    PinM rfPin;
    
    //RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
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
    //RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX);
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

double RFMUXBase::GetMeasureMaxLevel(const RF_RCV_PATH path, const double frequency, const bool useDetector)
{
    RFMUX_TRACE("RFMUXBase::GetMeasureMaxLevel", "ENTER")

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

    RFMUX_TRACE("RFMUXBase::GetMeasureMaxLevel", "EXIT")
  return max_meas_level_f;
}


//--------------------------------------------------------------------------------------------------------
void RFMUXBase::DoDebugReadDelay()
{
    if(DebugReadDelay!=0.0)
    {
        TIME.Wait(DebugReadDelay);
    }
}
#ifdef UNUSED_CODE
void RFMUXBase::SetupAndStartSWGForVector(PinML rfPins, const StringS& Wave)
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
        //if( RfmuxTrace ) cout <<" AwgGetDigitalGain I  : " << RF.GetAWGGain (rfPins, DSP_DIGITAL_GAIN, RF_MODULATION_I, RF_TONE_1) << endl;
        //if( RfmuxTrace ) cout <<" AwgGetAnalogGain I  : " << RF.GetAWGGain (rfPins, DSP_ANALOG_GAIN, RF_MODULATION_I, RF_TONE_1) << endl;
    }
}
#endif //UNUSED_CODE

void RFMUXBase::DlogGeneratorInfo()
{
    StringS dlogMessage = StringS("\n***************************       RF Generators      ***************************\n");
    RFMUXBase::pDatalogger->DLogTestMessage(1, dlogMessage);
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
    
    RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);

    for( int BrickNum = 1; BrickNum <= 2; BrickNum++ )
    {
        if (RFDIAG.GetBrickSlot((RF_BRICK)BrickNum) == -1)
            continue;       
        
        rfPin = GetFirstPinForRDBrick(BrickNum);

        StringS rfPinS = rfPin.GetName();

        for( UnsignedS generatorOption = 1; generatorOption <= RFDIAG.GetNumGeneratorOptions(); ++generatorOption )
        {
            RFMUX_TRACE("generatorOption",  generatorOption)

            // Define Setups
            if(rfPin.Valid())
            {
                RFMUX_TRACE("rfPin.Valid()", "VALID")
                RFDIAG.DefineSetup("Setup", rfPin, RF_SOURCE_CW, RF_GEN_PER_PORT, generatorOption);
                RFDIAG.ResolveSetup("Setup");
            }
            else
            {
                RFMUX_TRACE("rfPin.Valid()", "NOT VALID")
                cout << "Setup is not valid" << endl;
            }

            if(RFDIAG.GetSetupResolved())
            {
                RFMUX_TRACE("RFDIAG.GetSetupResolved()", "RESOLVED")
                RFMUX_TRACE("rfPin", rfPin)
                RFGeneratorM1D generatorID = RFDIAG.GetGeneratorID(rfPin);
                RFMUX_TRACE("generatorID", generatorID)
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
                RFMUX_TRACE("RFDIAG.SendGeneratorCommand(generatorID[SITE_1][0], RF_GENERATOR_ID);", "CALL")
                RFDIAG.SendGeneratorCommand(generatorID[SITE_1][0], RF_GENERATOR_ID);
                RFMUX_TRACE("readString = RFDIAG.ReadGeneratorResponse(generatorID[SITE_1][0]);", "CALL")
                StringS readString = RFDIAG.ReadGeneratorResponse(generatorID[SITE_1][0]);
                RFMUX_TRACE("readString", readString)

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
                rfPin = GetFirstPinForRDBrick(BrickNum);

                if(!using_sim) RF.DefineSetup("TestSetup", rfPin, RF_MEASURE);
                if(!using_sim) RF.ResolveSetup("TestSetup");

                RFMUX_TRACE("RFDIAG.SendGeneratorCommand(generatorID[SITE_1][0], RF_GENERATOR_OPTIONS_ID);", "CALL")
                if(!using_sim) RFDIAG.SendGeneratorCommand(generatorID[SITE_1][0], RF_GENERATOR_OPTIONS_ID);
                StringS optString ;
                if(!using_sim) optString = RFDIAG.ReadGeneratorResponse(generatorID[SITE_1][0]);
                RFMUX_TRACE("optString", optString)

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
                RFMUX_TRACE("RFDIAG.GetSetupResolved()", "NOT RESOLVED")
            }
        } //for generator option
    } //for Brick
    RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX);
} // void RFMUXBase::DlogGeneratorInfo()



// Function to convert RFMUX port number into the Generic Adapter Board pin that is auto-generated
PinM RFMUXBase::GetGabPin(IntS port)
{
    StringS newPinName("Slot");

    std::string const &systemType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
    if( systemType.compare("PHX") == 0 )
    {
        newPinName += "22_";
    }
    else
    {
        newPinName += "230_";
    }
    StringS pinNameSuffix = "RF_" + port.GetText();
    newPinName += pinNameSuffix;
    PinM gabPin(newPinName);
    return (gabPin);
}


void RFMUXBase::DumpModCalParameters()
   {
       RFMUX_TRACE("RFMUXBase::DumpModCalParameters", "ENTER")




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

      RFMUX_TRACE("RFMUXBase::DumpModCalParameters", "EXIT")

} //DumpModCalParameters




//-------------------------------------------------------------------------------------------------
void RFMUXBase::GetSrcMsrParameters(FloatS freqS)
{
    FloatS nomPSatS = 0;
    FloatS nomLevelOutS = 0;
    int freqIndex = 0;
    
    RFMUX_TRACE("RFMUXBase::GetSrcMsrParameters", "ENTER")
    RFMUX_TRACE_COUT << "RFMUXBase::GetSrcMsrParameters( " << freqS << ");" << endl;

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
        double nomPSats[5][11] =
    {
// Lowest frequency extended to 10MHz to support Ops 
        //       { 0.1e9, 1.0e9,  2.0e9,  3.0e9,  4.0e9,  5.0e9,  6.0e9,  7.0e9,  8.0e9,  9.0e9,  10.0e9  }, // freq
        { 0.009999e9, 1.0e9,  2.0e9,  3.0e9,  4.0e9,  5.0e9,  6.0e9,  7.0e9,  8.0e9,  9.0e9,  10.0e9  }, // freq
        { -40,   -40,     -35,    -33,    -30,    -25,   -20,     -15,   -22,    -15,     -10    }, // path1
        { -50,   -40,     -35,    -30,    -25,    -20,   -15,       3,    10,     15,      15    }, // path2
        { -15,   -12,      -9,     -6,     -3,      0,     3,       6,     9,     12,      15    }, // path3
        {  0,      3,       6,      9,     12,     15,    18,      21,    24,     27,      30    }, // path4
    };

   // find freqIndex that is greater than the freq of interest
   bool found = false;
   for (freqIndex = 1; freqIndex < 11; freqIndex++)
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




void RFMUXBase::plotResults(plotStruct plotInfo, FloatS2D plotArray, StringS1D plotLables)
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


// See also PinML version below, this can be cleaned up because size of pinM = 1
BoolS RFMUXBase::CheckOverRange(PinM msrPort)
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
BoolS RFMUXBase::CheckOverRange(PinML msrPort)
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

void RFMUXBase::Get_6GhzTo8GhzSourceFactors(bool forceCal, double startLevel,  double stopLevel,  double stepLevel, unsigned numOfPowerSensorAverages, bool plotCalFactors)
{
  if (isValidVaunixCaldata && !forceCal){
    RFMUX_TRACE_COUT << "Valid external source (Vaunix) caldata exists. Enable 'ForceExternalSourceCal' to override" << endl;
    return;
  }

  FloatM simDataFloatM =0.0;
  FloatM loadBoardPowerReading;
  FloatS loadBoardPowerReadingAverage = 0;

  // Use generic datalogger 
  //RFMUXBase::pDatalogger->useRegistry(localRegistry);
  //RFMUXBase::pDatalogger->DLogTestTitle( "RFMUXCalExternalSource" );
  cout << "Executing the External Source Cal" << endl;

  //Set to Serial measurement mode
  PreviousCalMode = EngineeringCalMode;  // LoadEngineeringCalMode(previousCalMode) in TaskCleanup
  pRFMUXCalObj->LoadEngineeringCalMode(RF_ENG_CAL_SERIAL);  //one pin at a time
  RFFactorTypeS factorTypeS = (RF_CALIBRATION_COEFFICIENT_TYPE)REDDRAGON_EXTERNAL_SOURCE;
  double CalFactorArray[1];

  // Open ALB if not already open
  if( AutoCalLbStatus!=RF_AUTOCAL_OK)
  {
    RFMUX_TRACE_COUT << "OpenAutoCalLoadBoard" << endl;
    IF_TESTER AutoCalLbStatus = RF.OpenAutoCalLoadBoard();    
    RFMUX_TRACE_COUT << endl << "AutoCalLbStatus=" << AutoCalLbStatus << endl;
  }

  IF_TESTER if( AutoCalLbStatus!=RF_AUTOCAL_OK )
    throw TaskIncompleteException( "Auto Cal Loadboard Not Open" );

  // Remove Freqs below 6GHz and above 8GHz
  RFCalPortFreqList* pCalList;  
  pCalList = pRFMUXCalObj->GetPortList(RF_MEASURE, RF_AUTOCAL_EXTERNAL_SOURCE, RF_FREQUENCY_LIST_PER_PORT_GROUP, &MapFFFRemoveEqualBelow6GHzAbove8GHz);

  RFMUX_TRACE_COUT << "-------------------------------Loop Through the CalList----------------------- " << endl;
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
    RFMUX_TRACE_COUT << "msrPin: " << msrPin << endl;    
    RFMUX_TRACE_COUT << "numFreqs = " << numFreqs << endl;
    RFMUX_TRACE_COUT << "msrFreqsM1D = " << msrFreqsM1D << endl;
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
      throw TaskIncompleteException( "RFMUXBase::Get_6GhzTo8GhzSourceFactors setup is invalid" );
    RF.SelectSetup("EXTSource");

    // Connect Vaunix to power sensor
    // Toggling the source off/on required
    IF_TESTER RF.ConnectAutoCalLoadBoard(msrPin,RF_AUTOCAL_EXTERNAL_SOURCE_TO_POWER_SENSOR);
    IF_TESTER TIME.Wait(ALBConnectDelay);
    IF_TESTER RF.SetAutoCalLoadBoardExternalSourceOff();    
    IF_TESTER TIME.Wait(ExtSourceDelay);
    IF_TESTER RF.SetAutoCalLoadBoardExternalSourceOn();         
    IF_TESTER RF.SetAutoCalLoadBoardExternalSource (RFMUXBase::parkVaunixLevel,6.0e9);        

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
            RFMUX_TRACE_COUT << "LBPower1 "<< loadBoardPowerReading  <<endl;
            IF_TESTER RF.MeasureAutoCalLoadBoardPower (msrPin, programLevel, frequency, loadBoardPowerReading, simDataFloatM);
            RFMUX_TRACE_COUT << "LBPower2 "<< loadBoardPowerReading  <<endl;
            IF_TESTER RF.MeasureAutoCalLoadBoardPower (msrPin, programLevel, frequency, loadBoardPowerReading, simDataFloatM);
            RFMUX_TRACE_COUT << "LBPower3 "<< loadBoardPowerReading  <<endl;
          }
        }

        loadBoardPowerReadingAverage = loadBoardPowerReadingAverage/numOfPowerSensorAverages;
        RFMUX_TRACE_COUT << "Programmed Level: " << programLevel 
          << " Frequency: " << frequency
          << " Measured: " << loadBoardPowerReadingAverage
          << std::endl;

        // Calfactor stored as Desired - Measured value
        calFactor = programLevel - loadBoardPowerReadingAverage;
        VaunixLevelTable[frequency][loadBoardPowerReadingAverage] = programLevel;

        // Store the Calfactor
        CalFactorArray[0] = calFactor;
        pRFMUXCalObj->Set(factorTypeS, levelIndex, 0, 0, 0, 0, 0, 0, 0, frequency, CalFactorArray);        

        // Update plot data
        PlotFreqData[freqIndex][levelIndex] = calFactor;
        if(levelIndex == 0)
          plotLabels[freqIndex+1] = frequency + "Hz";

        unsigned int dlogTestID = levelIndex*1e4 + frequency/1e6;
        std::stringstream commentString;
        commentString << "Power Sensor Reference Measurement. Level " << programLevel << "dBm, Freq: " << frequency/1e9 << "GHz";
        TaskPass &= RFMUXBase::pDatalogger->DLog(  dlogTestID, msrPin,  loadBoardPowerReadingAverage, programLevel,  -100,   100,   DLOG_SCALE_NONE,  DLOG_UNIT_DBM,  commentString.str().c_str(),   1);
      }// for frequency

      // Save freq caldata array to the map with the level as the key
      PlotLvls[levelIndex] = programLevel;      
    } // for level

    // Plot results
    if(plotCalFactors || PlotExternalSourceCalFactors) {
      PlotArray[0] = PlotLvls;
      for(int i(0); i < numFreqs; ++i)
        PlotArray[i+1] = PlotFreqData[i];
      RFMUXBase::plotStruct plotInfo;
      plotInfo.name = "Vaunix Source Cal";
      plotInfo.xLabel = "Programmed Level(dBm)";
      plotInfo.yLabel = "Error(dBm):Programmed Level - Measured Level";
      RFMUXBase::plotResults(plotInfo, PlotArray, plotLabels);
    }
  } // for port list

  // Turn down and turn off source
  IF_TESTER RF.SetAutoCalLoadBoardExternalSource (parkVaunixLevel,6.0e9);    
  IF_TESTER RF.SetAutoCalLoadBoardExternalSourceOff();
  if (TaskPass){
    RFMUX_TRACE_COUT << "isValidVaunixCaldata = true;" << endl;
    isValidVaunixCaldata = true;
  }

  pRFMUXCalObj->LoadEngineeringCalMode(PreviousCalMode);  // restore

}// end Get_6GhzTo8GhzSourceFactors

/*bool RFMUXBase::GetVaunixCalFactor(double desiredLevel, double freq, double& calibratedLevel, double& calFactor)
{
  RFFactorTypeS factorTypeS = (RF_CALIBRATION_COEFFICIENT_TYPE)REDDRAGON_EXTERNAL_SOURCE;
  std::map<double,double> levelMap;  
  // If freq entry not found in table, get from caldata  
  if (VaunixLevelTable.count(freq) == 0)
  {
    int numLevels(VaunixCalibratedLevels.GetSize());
    if(numLevels == 0) {
      RFMUXBase::pDatalogger->DLogTestMessage(1, "Warning: Vaild External Source Caldata Not Found" );
      return false;
    }
    
    for(int lvlIdx(0); lvlIdx < numLevels; ++lvlIdx) {
      double *vaunixCF = pRFMUXCalObj->Get(factorTypeS, lvlIdx, 0, 0, 0, 0, 0, 0, 0, freq);
      if(vaunixCF){
        double Programmedlevel = VaunixCalibratedLevels[lvlIdx];
        double Measuredlevel(Programmedlevel + vaunixCF[0]);
        levelMap[Measuredlevel] = Programmedlevel;
        RFMUX_TRACE_COUT << "Reading Vaunix Calfactors from calfile" << endl; 
        RFMUX_TRACE_COUT << "\tProgrammedlevel: " << Programmedlevel << " vaunixCF[0]: " << vaunixCF[0] << " Measuredlevel: " << Measuredlevel  << endl; 
      }
      else {
        RFMUXBase::pDatalogger->DLogTestMessage(1, "Warning: Missing External Source CalFactor." );
        return false;
      }
    }
    // Also, store in map cache
    VaunixLevelTable[freq] = levelMap;  
  }
  else {
    levelMap = VaunixLevelTable.at(freq);
    RFMUX_TRACE_COUT << "Vaunix Caldata found in cache" << endl;
  }

  // Find closest level, and return calfactor for the diff  
  double actualLevel(0);
  auto lower = levelMap.lower_bound(desiredLevel) == levelMap.begin() ? levelMap.begin() : --( levelMap.lower_bound(desiredLevel)) ;  
  calibratedLevel = lower->second;
  actualLevel = lower->first;    

  // calFactor to apply to measure
  calFactor = desiredLevel - actualLevel;
  RFMUX_TRACE_COUT << "Requested: " <<  desiredLevel << " CalibratedLevel: " << calibratedLevel  << " ActualLevel: " << actualLevel << " CalFactor: " << calFactor << endl;  
  return true;
}*/

void RFMUXBase::SetDigProperties(RFFunctions::RFDIAGDigitizer*& pDigitizer, PinML msrPorts, int fcNum, int ddcBin)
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
  bool isWdsp = RFMUXBase::GetDigSlots(WdspHwType).any();
  if (RFMUXFunctions::GetDigSlots("WDSPDIG").any() || RFMUXFunctions::GetDigSlots("WDSP").any()) 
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
  if ((ddcBin != 0) && digSettings.ddcOn)
  {
    FloatS rbw =  (converterRate/decimationRatio) / samples;
    FloatS ddcFreq = rbw * ddcBin;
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
        loOffset, //FloatS Carrier,

        RF_IF_FREQUENCY, // RFFrequencyTypeS FrequencyType,
        FloatS(ddcFreq), //FloatS Frequency,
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
  }
  else                                 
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
void RFMUXBase::Updatefiltercombo_Mod(FloatS srcfreq)
{
  
  UnsignedS select_filtercombo;
  UnsignedS select_digsetting;
  const FCParams* fcP;
  if (RFMUXFunctions::GetDigSlots("WDSPDIG").any() || RFMUXFunctions::GetDigSlots("WDSP").any()) 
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
   
} //RFMUXBase::Updatefiltercombo

void RFMUXBase::CalibrateRx_SourceLevels(int fCNum, BoolS FastCal)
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
    //RFCalPortFreqList* pCalList = pRFMUXCalObj->GetPortList(RF_MEASURE, RF_AUTOCAL_THRU_10DB, RF_FREQUENCY_LIST_PER_PORT_GROUP, &MapFFFRemoveAboveMaxSourceFreq);
    RFCalPortFreqList* pCalList = pRFMUXCalObj->GetPortList(RF_MEASURE, RF_AUTOCAL_THRU_10DB, RF_FREQUENCY_LIST_PER_PORT_GROUP, &(RFMUXFunctions::MapFFFRemoveNonRFMUXPorts)); 

    for( RFCalPortFreqList::iterator calListIter = pCalList->begin();  calListIter != pCalList->end(); calListIter++)
    {
        TestFreqPortStructure calStruct = (*calListIter);
        PinML msrPorts = calStruct.Ports;
        PinML srcPorts = calStruct.PairedPort;
        FloatM1D msrFreqsM1D = calStruct.FrequencyList;
        PinM msrPin = msrPorts[0];
        PinM msrPinRD = MapPMEpinToRDrefPinXseries(msrPin);       
        PinM srcPin = srcPorts[0];
        PinM srcPinRD = MapPMEpinToRDrefPinXseries(srcPin);       
        
        int msrPortNum = GetChanFromPinM( msrPorts[0] );
        int srcPortNum = GetChanFromPinM( srcPorts[0] );

        if(!RFMUXBase::isPortSelected(msrPortNum))
            continue;
        
        
        GetBrickAndModule(srcPinRD, brick, module);

        RF.ConnectAutoCalLoadBoard( srcPin, RF_AUTOCAL_POWER_SENSOR );
        TIME.Wait(ALBConnectDelay);

        RF.DefineSetup  ( "SetupSource", srcPin, RF_SOURCE_CW ); 
        RF.ResolveSetup ( "SetupSource" );
        RF.SelectSetup  ( "SetupSource" );
        
        for(IntS freqIndex=0; freqIndex < msrFreqsM1D.GetSize(); ++freqIndex)
        {
           srcFreq = msrFreqsM1D[SITE_1][freqIndex];
           unsigned int mHzNum = (unsigned int)(srcFreq/1.0e6);

           if (!REDDRAGON_SUPPORT::DoesFCSupportThisFreq(fCNum, srcFreq, filterComboDecision))  continue;

           for( RF_RCV_PATH path = RF_RCV_PATH_1 ; path <= RF_RCV_PATH_8; path=RF_RCV_PATH(path+1) )  
           {
               if (path == RF_RCV_PATH_6 || path == RF_RCV_PATH_7 ) continue;  //Incident path, src and measure same pin

               // incident is handled below and msr path 3 is never used, so skip
               //if (path == RF_RCV_PATH_6 || path == RF_RCV_PATH_7 || path == RF_RCV_PATH_3) continue;  //Incident path, src and measure same pin; skip msr path3 cal as it's never used by RD driver
               // FastCal is done on msr path 4 only, so skip
               if (FastCal && path!=RF_RCV_PATH_4) continue;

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
               RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
               RFDIAG.SetPortSrcOutputDSA(brick, module, RFDIAG.GetPortModuleOutPort(srcPinRD), srcdsa);
               RFMUX_TRACE_COUT << "SetPortSrcOutputDSA: "<< "brick: " << brick << "module: " << module << "port: " << RFDIAG.GetPortModuleOutPort(srcPinRD)<< " srcDsa:" << srcdsa << endl;
               RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX);
               TIME.Wait(SourceDelay); 
               RF.MeasureAutoCalLoadBoardPower (srcPin, srcout, srcFreq, measPower, simPower); 
               //Save the  refValue
               int pathIndex = (int)(RF_RCV_PATH_8) - (int)(path) + 1; 
               refvalues[SITE_1][ACTUAL_SRC_INDEX] = measPower[SITE_1];
               refvalues[SITE_1][LEVEL_INDEX] = srcLevel[SITE_1]; 
               refvalues[SITE_1][PATH_INDEX] = selectedpath;  
               refvalues[SITE_1][DSA_INDEX] = srcdsa;  
               SetScaSrcRefTableNew(srcPortNum, mHzNum, pathIndex, refvalues);
               RFMUX_TRACE_COUT << "SetScaSrcRefTableNew: " <<  "srcPortNum: " << srcPortNum << "freq: " << mHzNum << "pathIndex: " << pathIndex << "refvalues: " << refvalues<< endl;    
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
               RFMUXBase::pDatalogger->DLog( dlogTestID, srcPin, measPower[SITE_1], srcout,  lowerLimit,  upperLimit,DLOG_SCALE_NONE, DLOG_UNIT_DBM, dlogComment, 3, STDF_RATIO_LINEAR);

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
      GetBrickAndModule(msrPinRD, brick, module);
      for(IntS freqIndex=0; freqIndex < msrFreqsM1D.GetSize(); ++freqIndex)
      {
          srcFreq = msrFreqsM1D[SITE_1][freqIndex];
          unsigned int mHzNum = (unsigned int)(msrFreqsM1D[SITE_1][freqIndex]/1.0e6);

          if (!REDDRAGON_SUPPORT::DoesFCSupportThisFreq(fCNum, srcFreq, filterComboDecision))  continue;

          for( RF_RCV_PATH path = RF_RCV_PATH_6; path <= RF_RCV_PATH_7; path=RF_RCV_PATH(path+1) )  
          {   
              if (FastCal) continue;
              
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
              RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
              RFDIAG.SetPortSrcOutputDSA(brick, module, RFDIAG.GetPortModuleOutPort(msrPinRD), srcdsa);
              RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX);
              TIME.Wait(1e-3);        
              RF.MeasureAutoCalLoadBoardPower (msrPin, srcout, FloatM(srcFreq), measPower, simPower);        
              //TIME.Wait(1e-3); 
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
              RFMUXBase::pDatalogger->DLog( dlogTestID, msrPin, measPower[SITE_1], srcout,   lowerLimit,  upperLimit ,DLOG_SCALE_NONE, DLOG_UNIT_DBM, dlogComment, 3, STDF_RATIO_LINEAR);

              //cout <<"Path: " << path  << "\tFreq: "  << srcFreq  << "\tFilterCombo: " <<  17 <<"\tsrcLevel: " << srcLevel << "\tmeasPower: "<< measPower <<endl;
          }// For Path        
      }//For freqs  
      RFDIAG.SetSource(msrPin, selectedpath, -119.0, srcFreq);
      RF.Terminate( msrPin );     
      RF.DeleteSetup("Incident");
    }//for Port List iterator
}//CalibrateRx_SourceLevels


//double CheckPowerSensorNoiseFloor(double level, double freq, (RF_SRC_PATH)path, bool linearity)

FloatM1D RFMUXBase::CheckPowerSensorNoiseFloor(double level, double freq)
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
  
  srcgain = RFMUXFunctions::getSrcPathNomGain((RF_SRC_PATH)srcpath, freq, RF_SOURCE_CW, 1);// TODO: Add 2tone and genopt>1 to here.
  nomlevelout = RFMUXFunctions::getSrcPathNomLevelOut((RF_SRC_PATH)srcpath, freq); //P1dB
  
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
  RFMUX_TRACE_COUT << "desired level: " << level << "srcgenerator: " <<  srcgenerator << " suggested level: " << suggestedlevel << " srcgain: " << srcgain << " p1db: "<< nomlevelout << endl; 
  return LevelPathDsa;

}// CheckPowerSensorNoiseFloor

//-------------------------------------------------------------------------------------------------
// Prerequisites:
// 1) Initialize
// 2) LoadboardOpen
// 3) SourceConnect
// 4) SourceDefineSetup
FloatS1D RFMUXBase::SourceMeasureGain(
   PinML        srcPins,           // Slot228_RF_<N> or Slot229_RF_<N>, or Slot228_RF_<N>+Slot228_RF_<M> ex: Slot228_RF2+Slot228_RF_4
   RFToneS      rfTone,            // RF_TONE_1 or RF_TONE_2, RF_TONE_BOTH
   RFSrcPathS   srcPath,           // RF_SRC_PATH_1..19
   FloatS       srcLevel,          // dBm: Source Output Level
   FloatS       srcFreq,           // Hertz
   IntS         MDsaInCode,        // Mux DSA Input Code: 0..N, -1 Not Applicable
   BoolS        MGnEn,             // Mux Gain: True=Thru, False=Gain
   IntS         RFMUXdsaCode,      // PORTEXP DSA Code: 0..N, -1 Not Applicable
   IntS         PDsaInCode,        // Port DSA Input Code: 0..N, -1 Not Applicable
   BoolS        PGnEn,             // Mux Gain: True=Thru, False=Gain
   IntS         PPADigPotCode,     // Port PA Code: 127..255 0=NoChange
   IntS         PDsaOutCode,       // Port DSA Output Code:  0..N
   FloatS       meterDelay,        // Before Measurement
   RFFunctionsMeterS    meterType, // RF_LB_MTR, = PowerMeter, RF_DIG = digitizer, RF_DET = Detector
   UnsignedS    meterAvgN,         // Number of Digitizer or Detector readings averaged
   RFNominalCalFactorS nomCalFac,  // RF_NOMINAL_CAL_FACTOR_NONE ...
   FloatS       expGain,            // Nominal or measured Gain Frequency at another level
   IntS        genOpt,
   PinML        msrPins,             //Only required for meter type 3  RF_DIG_PORT_PAIR (loopback to partner port
   BoolS       doDDC
   )
{
    if(Trace) cout << "\nSourceGainMeasure( " << "srcPins = " << srcPins << ", " << "rfTone = " << rfTone << ", " << "srcPath = " << srcPath << ", " << "srcLevel = " << srcLevel << ", " << "srcFreq = " << srcFreq << ", " << "MDsaInCode = " << MDsaInCode
       << MGnEn << ", " << "RFMUXdsaCode = " << RFMUXdsaCode << ", " << "PDsaInCode = " << PDsaInCode << ", " << PGnEn << ", " << "PPADigPotCode = " << PPADigPotCode << ", " << "PDsaOutCode = " << PDsaOutCode
       << "meterDelay = " << meterDelay << ", " << "meterType = " << meterType << ", " << "meterAvgN = " << meterAvgN << ", " << "nomCalFac = " << nomCalFac << ", " << "expGain = " << expGain << " ) ENTER" << endl;

    FloatS1D gainS1D(srcPins.GetNumPins(), 0.0);
    FloatS1D powerS1D(srcPins.GetNumPins(), 0.0);

    FloatS genLevel = srcLevel;
    if((nomCalFac | 0x00FF) & RF_NOMINAL_CAL_FACTOR_ALL_SRC) // use nominals for any of the source calfactors
    {
        genLevel = srcLevel - expGain;
    }
    RFMUX_TRACE_VAL(genLevel)
    FloatS1D genLevelS1D(srcPins.GetNumPins(), genLevel);

    pcsvFile->SetNextHeadingData( "genLevel", genLevel); 

    powerS1D = RFMUXBase::SourceMeasure(
       srcPins,       // Slot228_RF_<N> or Slot229_RF_<N>, or Slot228_RF_<N>+Slot228_RF_<M> ex: Slot228_RF2+Slot228_RF_4
       rfTone,        // RF_TONE_1 or RF_TONE_2, RF_TONE_BOTH
       srcPath,       // RF_SRC_PATH_1..19
       genLevel,      // dBm: CalMode is the Generator Level, VrfMode is the Source Output Level[calfactors applied]
       srcFreq,       // Hertz
       MDsaInCode,    // Mux DSA Input Code: 0..N, -1 Not Applicable
       MGnEn,         // Mux Gain: True=Thru, False=Gain
       RFMUXdsaCode,  // PME DSA  Code: 0..N, -1 Not Applicable
       PDsaInCode,    // Port DSA Input Code: 0..N, -1 Not Applicable
       PGnEn,         // Mux Gain: True=Thru, False=Gain
       PPADigPotCode, // Port PA Code: 127..255 0=NoChange
       PDsaOutCode,   // Port DSA Output Code:  0..N
       meterDelay,    // Before Measurement
       meterType,     // RF_LB_MTR, = PowerMeter, RF_DIG = Digitizer, RF_DET = Detector
       meterAvgN,      // Number of Digitizer or Detector readings averaged
       genOpt, 
       msrPins,
       doDDC
       );
       
    pcsvFile->SetNextHeadingData( "powerS1D[0]", powerS1D[0]); 
       
    gainS1D = powerS1D - genLevelS1D;
    RFMUX_TRACE_VAL(gainS1D)

    if(Trace) cout << "SourceGainMeasure(...) END " << endl;
    return gainS1D;
} // SourceGainMeasure

//-------------------------------------------------------------------------------------------------
// Prerequisites:
// 1) Initialize
// 2) LoadboardOpen
// 3) SourceConnect
// 4) SourceDefineSetup
// 5) RFDIAGDigitizerSetProperties ... if using Digitizer
// 6) RFDIAGDigitizerSetup ... if using Digitizer
FloatS1D RFMUXBase::SourceMeasure(
   PinML        srcPins,        // Slot228_RF_<N> or Slot229_RF_<N>, or Slot228_RF_<N>+Slot228_RF_<M> ex: Slot228_RF2+Slot228_RF_4
   RFToneS      rfTone,         // RF_TONE_1 or RF_TONE_2, RF_TONE_BOTH
   RFSrcPathS   srcPath,        // RF_SRC_PATH_1..19
   FloatS       genLevel,       // dBm: CalMode is the Generator Level, VrfMode is the Source Output Level[calfactors applied]
                                //   A level <=-150.0 will not call RFDIAG.SetSource() and only touch the DSAs/PAs
   FloatS       genFreq,        // Hertz
   IntS         MDsaInCode,     // Mux DSA Input Code: 0..N, -1 Not Applicable
   BoolS        MGnEn,          // Mux Gain: True=Thru, False=Gain
   IntS         RFMUXdsaCode,   // PORTEXP DSA Code: 0..N, -1 Not Applicable
   IntS         PDsaInCode,     // Port DSA Input Code: 0..N, -1 Not Applicable
   BoolS        PGnEn,          // Mux Gain: True=Thru, False=Gain
   IntS         PPADigPotCode,  // Port PA Code: 127..255 0=NoChange
   IntS         PDsaOutCode,    // Port DSA Output Code:  0..N
   FloatS       meterDelay,     // Before Measurement
   RFFunctionsMeterS meterType, // RF_LB_MTR, = PowerMeter, RF_DIG = Digitizer, RF_DET = Detector
   UnsignedS    meterAvgN,       // Number of Digitizer or Detector readings averaged
   IntS        genOpt,
   PinML        msrPins,    //Only required for meter type 3  RF_DIG_PORT_PAIR (loopback to partner port
   BoolS        doDDC
   )
{ 
    if(Trace) cout << "\nSourceMeasure( " << "srcPins = " << srcPins << ", " << "rfTone = " << rfTone << ", " << "srcPath = " << srcPath << ", " << "genLevel = " << genLevel << ", " << "genFreq = " << genFreq << ", " << "MDsaInCode = " << MDsaInCode
       <<  ", " << MGnEn << ", " << "RFMUXdsaCode = " << RFMUXdsaCode << ", " << "PDsaInCode = " << PDsaInCode << ", " << PGnEn << ", " << "PPADigPotCode = " << PPADigPotCode << ", " << "PDsaOutCode = " << PDsaOutCode << ", "
       << "meterDelay = " << meterDelay << ", " << "meterType = " << meterType << ", " << "meterAvgN = " << meterAvgN << "DoDDC = " << doDDC <<  " ) ENTER " << endl;

    FloatS simWait(1e-9);

    //-------------
    // Set Source
    //-------------
    if (genLevel > -150.0)  //Call from outside to not touch the source generator
    {
        if (rfTone == RF_TONE_1)
        {   // Tone 1
            RFMUX_TRACE_COUT << "RFDIAG.SetSource(" << srcPins << ", " << srcPath << ", " << genLevel << ", " << genFreq << ", " << -119.0 << ", " << genFreq << "); " << endl;
            RFDIAG.SetSource(srcPins, srcPath, genLevel, genFreq, -119.0, genFreq);  //set source path
        }
        else
        {   // Tone 2
            RFMUX_TRACE_COUT << "RFDIAG.SetSource(" << srcPins << ", " << srcPath << ", " << -119.0 << ", " << genFreq << ", " << genLevel << ", " << genFreq << ");" << endl;
            RFDIAG.SetSource(srcPins, srcPath, -119.0, genFreq, genLevel, genFreq);  //set source path
        }
    }
    else
    {
        RFMUX_TRACE_COUT << "\tNot calling SetSource !\n";
    }

    //----------------
    // Set Module DSAs
    //----------------

    IntS numPins = srcPins.GetNumPins();
    for( int pinIndex=0; pinIndex<numPins; pinIndex++)
    {
        PinM srcPin = srcPins[pinIndex];
        
        RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
        
        RF_BRICK brickNum = RF_BRICK_1;
        brickNum = RFDIAG.GetBrick( srcPin);
        RF_MODULE portModuleNum = RF_MODULE_1;
        portModuleNum = RFDIAG.GetPortModule( srcPin);

        PinML srcPinML = srcPin;
        utl_IPinML pins = UTL_GetInternalPinML( srcPinML );
        utl_IPinMLIter i_pin = pins.Begin();
        // DSL not used     RF_PORT rfPortInstance = (RF_PORT)((*i_pin).GetBoardChannel());
        RF_MODULE muxModuleNum = RF_MODULE_1;
        muxModuleNum = RFDIAG.GetMuxModule( srcPin);
        
        if(genOpt!=UTL_VOID) // UTL_VOID for reven
        {
            // reddragon
            if( genOpt==2 && rfTone == RF_TONE_1)
                muxModuleNum = RF_MODULE_2;
            else
                muxModuleNum = RF_MODULE_1;
            RFMUX_TRACE_VAL(muxModuleNum)
        } 

        RF_PORT rfportNum = RF_PORT_1;
        rfportNum = RFDIAG.GetPortModuleOutPort( MapPMEpinToRDrefPinXseries(srcPin));
        UnsignedS portModulePortNum = (UnsignedS)rfportNum;
                

        // Mux Module Input DSA
        if(MDsaInCode >= 0)
        {
            // Set Mux Input DSA
            if(rfTone == RF_TONE_1)
            {
                RFMUX_TRACE_COUT << "RFDIAG.SetMuxInputDSA( " << brickNum << ", " << muxModuleNum << ", RF_MUX_INPUT_A, " << MDsaInCode*0.25 << ");" << endl;
                RFDIAG.SetMuxInputDSA( brickNum, muxModuleNum, RF_MUX_INPUT_A, MDsaInCode*0.25);
            }
            else
            {
                RFMUX_TRACE_COUT << "RFDIAG.SetMuxInputDSA( " << brickNum << ", " << muxModuleNum << ", RF_MUX_INPUT_B, " << MDsaInCode*0.25 << ");" << endl;
                RFDIAG.SetMuxInputDSA( brickNum, muxModuleNum, RF_MUX_INPUT_B, MDsaInCode*0.25);
            }

        }

        // Port Module Input DSA
        if(PDsaInCode >= 0)
        {
            // Port Module Source Input Mode 
            RFPortSrcModeS portSrcMode = RF_PORT_SRC_MODE_A;
            if( muxModuleNum==2)
            {
                portSrcMode = RF_PORT_SRC_MODE_B;
            }

            // Set Port Input DSA
            RFMUX_TRACE_COUT << "RFDIAG.SetPortSrcInputDSA ( " << brickNum << ", " << portModuleNum << ", "  << portSrcMode << ", " << PDsaInCode*0.25 << " ); " << endl;
            RFDIAG.SetPortSrcInputDSA (brickNum, portModuleNum, portSrcMode, PDsaInCode*0.25); //inputPort=RF_PORT_SRC_MODE_A or RF_PORT_SRC_MODE_B
        }

        // Port Module Output DSA
        if(PDsaOutCode >= 0)
        {
            // Set Port Output DSA
            RFMUX_TRACE_COUT << "RFDIAG.SetPortSrcOutputDSA ( " << brickNum << ", " << portModuleNum << ", " << portModulePortNum << ", " << PDsaOutCode*0.25 << "); " << endl;
            RFDIAG.SetPortSrcOutputDSA (brickNum, portModuleNum, portModulePortNum, PDsaOutCode*0.25); 
        }

        // Port Module PA Code
        if(PPADigPotCode >= 0)  //CSV added the = to allow for DigiPot code to be able to set to 0
        {
            // Set Port Module Output PA 
            RFPortDigPotS portDigPotNum = (RF_PORT_DIG_POT)((int)portModulePortNum);
            RFMUX_TRACE_COUT << "RFDIAG.SetPortDigPot ( " << brickNum << ", " << portModuleNum << ", " << portDigPotNum << ", " << PPADigPotCode << "); " << endl;
            RFDIAG.SetPortDigPot(brickNum, portModuleNum, portDigPotNum, PPADigPotCode);            

        }
        
        RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX);
        // RFMUX Module DSA (PME)
        if(RFMUXdsaCode >= 0)
        {
            // Set Mux Output DSA
            int rfport = GetChanFromPinM(srcPin);
            RFMUX_TRACE_COUT << "RFDIAG.SetMuxOutputDSA( " << brickNum << ", " << rfport << ", rfport, " << RFMUXdsaCode*0.5 << ");" << endl;
            RFDIAG.SetMuxOutputDSA( brickNum, muxModuleNum, rfport, RFMUXdsaCode*0.5);
        }        

    } // for( int pinIndex)
      
    
    //--------------------
    // Dump Brick Switches
    //--------------------
    if( RFFunctions::Trace) RFDIAG.Dump( 1 );

    //-----------
    // Read Power
    //-----------
    FloatM1D srcLevelM1D(srcPins.GetNumPins(), double(genLevel)); // vrf mode
    FloatM1D srcFreqM1D(srcPins.GetNumPins(), double(genFreq));
    FloatM1D powerM1D(srcPins.GetNumPins(), -99.9);
    FloatM1D powerSumM1D(srcPins.GetNumPins(), 0.0);
    FloatM1D simM1D = srcLevelM1D;
    switch( meterType )
    {
    case 0:
        // Read the Power Meter for Absolute measurements
        {
            TIME.Wait(IS_TESTER ? FloatS(DetectorDelay) : simWait); //Add back delay due to regression when removed.  See SPR 178750
            RFMUX_TRACE_COUT << "TIME.Wait( " << meterDelay << ");" << endl;
            // Read multiple times and average
            for( int a = 0; a < meterAvgN; a++ )
            {   

                TIME.Wait(IS_TESTER ? meterDelay : simWait);
                
                //DEBUG
                /*
                char* strPSDelay = getenv("RD_DEBUG_PS_DELAY");
                if( strPSDelay)
                { 
                    double psDelay = strtod( strPSDelay, NULL);
                    RFMUX_TRACE_COUT << "TIME.Wait( " << psDelay << ");" << endl;
                    TIME.Wait(IS_TESTER ?  FloatS(psDelay) : simWait) );
                }
                */

                RFMUX_TRACE_COUT << "RFDIAG.MeasureAutoCalLoadBoardPower( " << srcPins << ", " << srcLevelM1D << ", " << srcFreqM1D << ", " << powerM1D << ", " << simM1D << ");" << endl;
                RFDIAG.MeasureAutoCalLoadBoardPower(srcPins, srcLevelM1D, srcFreqM1D, powerM1D, simM1D); //use autocal power meter  
                powerSumM1D += powerM1D;
            }
            powerM1D = powerSumM1D / (double)meterAvgN;   
        }
        if(IS_SIM)
        {
            powerM1D = simM1D;
        }
        break;
    case 1:
        // Read the Digitizers on Incident Path - use for delta measurements - must be in DefineSetup
        {  
            RFMUX_TRACE_COUT << "TIME.Wait( " << meterDelay << ");" << endl; 
            TIME.Wait(IS_TESTER ? meterDelay : simWait);

            RFMUX_TRACE_COUT << "RFFunctions::DigitizerIncidentReadPower( " << srcPins << ");" << endl;
            powerM1D = RFFunctions::DigitizerIncidentReadPower( srcPins);
            
            bool plot = false;
            bool enableTD = false;
            bool enableFD = false;
          //  pRFDiagDig->ReadOverRangeTimeDomainFreqDomain( enableTD, enableFD, plot);

        }
        if(IS_SIM)
        {
            powerM1D = simM1D;
        }
        break;
    case 2:
        // Read the Detectors on Incident Path - use for delta measurements - must be in DefineSetup
        {
            RFMUX_TRACE_COUT << "RF.Prepare();" << endl;
            RF.Prepare();

            RFMUX_TRACE_COUT << "TIME.Wait( " << meterDelay << ");" << endl;
            TIME.Wait(IS_TESTER ? meterDelay : simWait);

            RFMUX_TRACE_COUT << "RF.StartMeasure( " << srcPins << ");" << endl;
            RF.StartMeasure(srcPins);

            RFMUX_TRACE_COUT << "RF.ReadPower( " << srcPins << ",  powerM1D, " << simM1D << ");" << "meterAvgN = " << meterAvgN << endl;
            for( int a = 0; a < meterAvgN; a++ )
            {
                RF.ReadPower(srcPins, powerM1D, simM1D);
                powerSumM1D += powerM1D;
            }
            powerM1D = powerSumM1D / (double)meterAvgN;
        }
        if(IS_SIM)
        {
            powerM1D = simM1D;
        }
        break;
        
    case 3:
    
        {  
            RFMUX_TRACE_COUT << "TIME.Wait( " << meterDelay << ");" << endl;
            TIME.Wait(IS_TESTER ? meterDelay : simWait);

            if( doDDC)
            {
                RFMUX_TRACE_COUT << "RFMUXFunctions::DigitizerIncidentReadPowerDDC( " << msrPins << ");" << endl;
                powerM1D = RFMUXFunctions::DigitizerIncidentReadPowerDDC( msrPins);
            }
            else
            {
                RFMUX_TRACE_COUT << "RFMUXFunctions::DigitizerIncidentReadPower( " << msrPins << ");" << endl;
            powerM1D = RFMUXFunctions::DigitizerIncidentReadPower( msrPins);
            }
            
            if(0) //PPADigPotCode == 255)
            {
                FloatM1D debugTimeDomain;
                RF.ReadTimeDomain( msrPins[0], RF_DATA_RAW, debugTimeDomain, UTL_VOID);   
 
                FloatM1D spec = 10.0*MATH.Log(MATH.PowerFFT(debugTimeDomain)+1e-20);
                TIME.Wait(0.0); //trap
            }

            bool plot = false;
            bool enableTD = false;
            bool enableFD = false;
          //  pRFDiagDig->ReadOverRangeTimeDomainFreqDomain( enableTD, enableFD, plot);

        }
        if(IS_SIM)
        {
            powerM1D = simM1D;
        }
    

        break;
    default:
        // Read the Power Meter for Absolute measurements
        {
            RFMUX_TRACE_COUT << "TIME.Wait( " << meterDelay << ");" << endl;
            TIME.Wait(IS_TESTER ? meterDelay : simWait);

            // Read multiple times and average
            for( int a = 0; a < meterAvgN; a++ )
            {
                RFMUX_TRACE_COUT << "RFDIAG.MeasureAutoCalLoadBoardPower( " << srcPins << ", " << srcLevelM1D << ", " << srcFreqM1D << ", " << powerM1D << ", " << simM1D << ");" << endl;
                RFDIAG.MeasureAutoCalLoadBoardPower(srcPins, srcLevelM1D, srcFreqM1D, powerM1D, simM1D); //use autocal power meter  
                powerSumM1D += powerM1D;
            }
            powerM1D = powerSumM1D / (double)meterAvgN;   
        }
        if(IS_SIM)
        {
            powerM1D = simM1D;
        }
        break;
    } // switch( meterType )
    RFMUX_TRACE_VAL( powerM1D);
    
//    //Trap
//    if(genFreq==8.0e9) //PPADigPotCode==192 && 
//    {
//        TIME.Wait(0.0);
//    }

    // convert MultiSite to SingelSite
    FloatS1D powerS1D(srcPins.GetNumPins(), -99.9);
    for( int i = 0; i < srcPins.GetNumPins(); i++ )
    {
        powerS1D[i] = powerM1D[SITE_1][i];
    }
    RFMUX_TRACE_VAL( powerS1D)
    
    //set generators to minimum level for next setup
    // RFDIAG.SetSource(srcPins, srcPath, -119.0, genFreq, -119.0, genFreq);

    if(Trace) cout << "SourceMeasure(...) END " << endl;
    return powerS1D;
} // SourceMeasure


// TODO: do we need these in rfmux?
namespace {

    typedef std::map<StringS, Cosmos::BitMask> SlotsMap; // map<hwtype, BitMask of slots>
    SlotsMap digSlots; // Call GetDigSlots() to access this map
    
}
Cosmos::BitMask const &RFMUXFunctions::GetDigSlots(StringS const &hwType)
{
    bool isTrace(false);
    if (digSlots.empty()) {
        RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
        for (int sdx(0), sLen(RFDIAG.GetNumDIGs()); sdx < sLen; ++sdx) {
            IntS const &digSlot(RFDIAG.GetDIGSlot(sdx));
            BoolS slotValid(false);
            StringS1D const &htInfo(SYS.GetHardwareType(digSlot, slotValid));
            if (slotValid) {
                // Iterate and add all hwtypes of each slot if applicable
                for (RStringS1DIter htr(htInfo.Begin()); !htr.End(); ++htr)
                    digSlots[*htr] += digSlot;
            }
        }
        if (digSlots.empty()) // no hwtypes found
            ERR.ReportError(ERR_INTERNAL, "At least one DSP DIG instrument type is required", UTL_VOID, NO_SITES, UTL_VOID);
        else if (isTrace)
            for (auto const &entry : digSlots)
                std::cout << "digSlots[\"" << entry.first << "\"] = " << entry.second << std::endl;
    }

    SlotsMap::const_iterator str(digSlots.find(hwType));
    if (str == digSlots.end())
        return Cosmos::BitMask::emptyMask(); // If no slot data found, return empty BitMask
    return str->second;
}
//--------------------------------------------------------------------------------------------------------
fffMap RFMUXFunctions::MapFFFToFirst16Ports(fffMap origMap)
{
    bool mapFFFTrace = false;
    if(mapFFFTrace) std::cout << "Executing -> " << "RFMUXBase::MapFFFToFirst16Ports " << std::endl;

    //if RD6, remove non RD6 ports
    UnsignedS RDversion = RFDIAG.GetRFSystemVersion();
    if (RDversion == 6) 
        origMap = MapFFFRemoveNonRD6Ports(origMap);

    //get max gen freq
    FloatS maxFreq = RFDIAG.GetMaxSourceFrequency();
    
    doubleSet origFreqList, newFreqList;
    fffMapIter mapIter;
    doubleSet portFreqSets[16];  //used to filter out duplicate frequencies
    for( mapIter = origMap.begin(); mapIter != origMap.end(); mapIter++ )
    {

        unsigned short portNum = (*mapIter).first.first; //the first element is the port number
        origFreqList = (*mapIter).second; //the second element is the port Frequency List
        if(mapFFFTrace)	std::cout << " portNum= " << (*mapIter).first.first << ", mapIter.second " << std::endl;

        //keep track of the frequencies for the port associated with this module
        doubleSet::iterator origFreqListIter;
        //iterate through the map and populate the sets corresponding to each port module.  Sets do not allow duplicates
        switch( portNum )
        {
        case 1:
        case 17:
            {    //loop through all the frequencies for this port and add it to the set
                for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ )
                {
                    if(mapFFFTrace)	std::cout << "Adding " <<  *origFreqListIter << "to set 0" << std::endl;
                    if(*origFreqListIter <= maxFreq)
                        portFreqSets[0].insert(*origFreqListIter);
                }
                break;
            }
        case 2:
        case 18:
            {    //loop through all the frequencies for this port and add it to the set
                for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ )
                {
                    if(mapFFFTrace)	std::cout << "Adding " <<  *origFreqListIter << "to set 1" << std::endl;
                    if(*origFreqListIter <= maxFreq)
                        portFreqSets[1].insert(*origFreqListIter);
                }
                break;
            }
        case 3:
        case 19:
            {   //loop through all the frequencies for this port and add it to the set
                for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ )
                {
                    if(mapFFFTrace)	std::cout << "Adding " <<  *origFreqListIter << "to set 2" << std::endl;
                    if(*origFreqListIter <= maxFreq)
                        portFreqSets[2].insert(*origFreqListIter);
                }
                break;
            }
        case 4:
        case 20:
            {   //loop through all the frequencies for this port and add it to the set
                for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ )
                {
                    if(mapFFFTrace)	std::cout << "Adding " <<  *origFreqListIter << "to set 3" << std::endl;
                    if(*origFreqListIter <= maxFreq)
                        portFreqSets[3].insert(*origFreqListIter);
                }
                break;
            }
        case 5:
        case 21:
            {   //loop through all the frequencies for this port and add it to the set
                for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ )
                {
                    if(mapFFFTrace)	std::cout << "Adding " <<  *origFreqListIter << "to set 4" << std::endl;
                    if(*origFreqListIter <= maxFreq)
                        portFreqSets[4].insert(*origFreqListIter);
                }
                break;
            }
        case 6:
        case 22:
            {   //loop through all the frequencies for this port and add it to the set
                for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ )
                {
                    if(mapFFFTrace)	std::cout << "Adding " <<  *origFreqListIter << "to set 5" << std::endl;
                    if(*origFreqListIter <= maxFreq)
                        portFreqSets[5].insert(*origFreqListIter);
                }
                break;
            }
        case 7:
        case 23:
            {   //loop through all the frequencies for this port and add it to the set
                for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ )
                {
                    if(mapFFFTrace)	std::cout << "Adding " <<  *origFreqListIter << "to set 6" << std::endl;
                    if(*origFreqListIter <= maxFreq)
                        portFreqSets[6].insert(*origFreqListIter);
                }
                break;
            }
        case 8:
        case 24:
            {   //loop through all the frequencies for this port and add it to the set
                for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ )
                {
                    if(mapFFFTrace)	std::cout << "Adding " <<  *origFreqListIter << "to set 7" << std::endl;
                    if(*origFreqListIter <= maxFreq)
                        portFreqSets[7].insert(*origFreqListIter);
                }
                break;
            }
        case 9:
        case 25:
            {    //loop through all the frequencies for this port and add it to the set
                for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ )
                {
                    if(mapFFFTrace)	std::cout << "Adding " <<  *origFreqListIter << "to set 0" << std::endl;
                    if(*origFreqListIter <= maxFreq)
                        portFreqSets[8].insert(*origFreqListIter);
                }
                break;
            }
        case 10:
        case 26:
            {    //loop through all the frequencies for this port and add it to the set
                for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ )
                {
                    if(mapFFFTrace)	std::cout << "Adding " <<  *origFreqListIter << "to set 1" << std::endl;
                    if(*origFreqListIter <= maxFreq)
                        portFreqSets[9].insert(*origFreqListIter);
                }
                break;
            }
        case 11:
        case 27:
            {   //loop through all the frequencies for this port and add it to the set
                for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ )
                {
                    if(mapFFFTrace)	std::cout << "Adding " <<  *origFreqListIter << "to set 2" << std::endl;
                    if(*origFreqListIter <= maxFreq)
                        portFreqSets[10].insert(*origFreqListIter);
                }
                break;
            }
        case 12:
        case 28:
            {   //loop through all the frequencies for this port and add it to the set
                for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ )
                {
                    if(mapFFFTrace)	std::cout << "Adding " <<  *origFreqListIter << "to set 3" << std::endl;
                    if(*origFreqListIter <= maxFreq)
                        portFreqSets[11].insert(*origFreqListIter);
                }
                break;
            }
        case 13:
        case 29:
            {   //loop through all the frequencies for this port and add it to the set
                for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ )
                {
                    if(mapFFFTrace)	std::cout << "Adding " <<  *origFreqListIter << "to set 4" << std::endl;
                    if(*origFreqListIter <= maxFreq)
                        portFreqSets[12].insert(*origFreqListIter);
                }
                break;
            }
        case 14:
        case 30:
            {   //loop through all the frequencies for this port and add it to the set
                for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ )
                {
                    if(mapFFFTrace)	std::cout << "Adding " <<  *origFreqListIter << "to set 5" << std::endl;
                    if(*origFreqListIter <= maxFreq)
                        portFreqSets[13].insert(*origFreqListIter);
                }
                break;
            }
        case 15:
        case 31:
            {   //loop through all the frequencies for this port and add it to the set
                for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ )
                {
                    if(mapFFFTrace)	std::cout << "Adding " <<  *origFreqListIter << "to set 6" << std::endl;
                    if(*origFreqListIter <= maxFreq)
                        portFreqSets[14].insert(*origFreqListIter);
                }
                break;
            }
        case 16:
        case 32:
            {   //loop through all the frequencies for this port and add it to the set
                for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ )
                {
                    if(mapFFFTrace)	std::cout << "Adding " <<  *origFreqListIter << "to set 7" << std::endl;
                    if(*origFreqListIter <= maxFreq)
                        portFreqSets[15].insert(*origFreqListIter);
                }
                break;
            } 
        default:
            if(mapFFFTrace)	std::cout << " failure" << std::endl;
            // do nothing
        } //switch
    } //mapiter
    
    // now all the sets are loaded with the frequencies we can create an fffmap to pass back to the calObj
    fffMap newMap;
    for( int i = 1; i <= 16; i++ )
    {
        doubleSet::iterator portFreqSetIter;
        newFreqList.clear();
        for( portFreqSetIter = portFreqSets[i - 1].begin(); portFreqSetIter != portFreqSets[i - 1].end(); portFreqSetIter++ ) newFreqList.insert(*portFreqSetIter);
        if(!newFreqList.empty()) newMap[std::pair<int, int>(i, 0)] = newFreqList; //ports 1-8 correspond to the first port on each of the port modules
    }

    return newMap;
} // end MapFFFToFirst16Ports


//--------------------------------------------------------------------------------------------------------
fffMap RFMUXFunctions::MapFFFToOnePortPerBrick(fffMap origMap)
{

    bool mapFFFTrace = false;
    if(mapFFFTrace) std::cout << "Executing -> " << "RFMUXBase::MapFFFToOnePortPerBrick " << std::endl;
     
    //if RD6, remove non RD6 ports
    UnsignedS RDversion = RFDIAG.GetRFSystemVersion();
    if (RDversion == 6) 
        origMap = MapFFFRemoveNonRD6Ports(origMap);
    
    //get max gen freq
    FloatS maxFreq = RFDIAG.GetMaxSourceFrequency();

    doubleSet origFreqList, newFreqList;
    fffMapIter mapIter;
    doubleSet portFreqSets[8];  //used to filter out duplicate frequencies
    for( mapIter = origMap.begin(); mapIter != origMap.end(); mapIter++ )
    {

        unsigned short portNum = (*mapIter).first.first; //the first element is the port number
        origFreqList = (*mapIter).second; //the second element is the port Frequency List
        if(mapFFFTrace)	std::cout << " portNum= " << (*mapIter).first.first << ", mapIter.second " << std::endl;

        //keep track of the frequencies for the port associated with this brick
        doubleSet::iterator origFreqListIter;
        //iterate through the map and populate the sets corresponding to each brick.  Sets do not allow duplicates
        switch( portNum )
        {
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
            {    //loop through all the frequencies for this port and add it to the set in brick1(ODD ports)
                for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ )
                {
                    if(mapFFFTrace)	std::cout << "Adding " <<  *origFreqListIter << "to set 0" << std::endl;
                    if(*origFreqListIter <= maxFreq)
                        portFreqSets[0].insert(*origFreqListIter);
                }
                break;
            }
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
            {    //loop through all the frequencies for this port and add it to the set in brick2(EVEN ports)
                for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ )
                {
                    if(mapFFFTrace)	std::cout << "Adding " <<  *origFreqListIter << "to set 1" << std::endl;
                    if(*origFreqListIter <= maxFreq)
                        portFreqSets[1].insert(*origFreqListIter);
                }
                break;
            }
        default:
            if(mapFFFTrace)	std::cout << " failure" << std::endl;
            // do nothing
        } //switch
    } //mapiter
      // now all the sets are loaded with the frequencies we can create an fffmap to pass back to the calObj
    fffMap newMap;

    for( int i = 1; i <= 2; i++ )
    {
        doubleSet::iterator portFreqSetIter;
        newFreqList.clear();
        for( portFreqSetIter = portFreqSets[i - 1].begin(); portFreqSetIter != portFreqSets[i - 1].end(); portFreqSetIter++ ) newFreqList.insert(*portFreqSetIter);
        if(!newFreqList.empty()) newMap[std::pair<int, int>(i, 0)] = newFreqList; //ports 1-2 correspond to the first port on each brick
    }

    return newMap;
} // end MapFFFToOnePortPerBrick


//--------------------------------------------------------------------------------------------------------
fffMap RFMUXFunctions::MapFFFToOnePortPerBrickRemoveBelow600MHzAbove8500MHz(fffMap origMap)
{

    bool mapFFFTrace = false;
    if(mapFFFTrace) std::cout << "Executing -> " << "RFMUXBase::MapFFFToOnePortPerBrickRemoveBelow600MHzAbove8500MHz " << std::endl;
    
    //get max gen freq, fix to 8.5GHz if not 6GHz 
    FloatS maxFreq = RFDIAG.GetMaxSourceFrequency();
    if(maxFreq > 8.5e9) maxFreq = 8.5e9;
    
    doubleSet origFreqList, newFreqList;
    fffMapIter mapIter;
    doubleSet portFreqSets[8];  //used to filter out duplicate frequencies
    for( mapIter = origMap.begin(); mapIter != origMap.end(); mapIter++ )
    {

        unsigned short portNum = (*mapIter).first.first; //the first element is the port number
        origFreqList = (*mapIter).second; //the second element is the port Frequency List
        if(mapFFFTrace)	std::cout << " portNum= " << (*mapIter).first.first << ", mapIter.second " << std::endl;

        //keep track of the frequencies for the port associated with this brick
        doubleSet::iterator origFreqListIter;
        //iterate through the map and populate the sets corresponding to each brick.  Sets do not allow duplicates
        switch( portNum )
        {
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
            {    //loop through all the frequencies for this port and add it to the set in brick1(ODD ports)
                for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ )
                {
                    if(mapFFFTrace)	std::cout << "Adding " <<  *origFreqListIter << "to set 0" << std::endl;

                    // skip frequencies <10MHz and >8.5GHz
                    if ((*origFreqListIter >= 10e6) && (*origFreqListIter <= maxFreq))
                        portFreqSets[0].insert(*origFreqListIter);
                }
                break;
            }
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
            {    //loop through all the frequencies for this port and add it to the set in brick2(EVEN ports)
                for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ )
                {
                    if(mapFFFTrace)	std::cout << "Adding " <<  *origFreqListIter << "to set 1" << std::endl;

                    // skip frequencies <10MHz and >8.5GHz
                    if ((*origFreqListIter >= 10e6) && (*origFreqListIter <= maxFreq))
                        portFreqSets[1].insert(*origFreqListIter);
                }
                break;
            }
        default:
            if(mapFFFTrace)	std::cout << " failure" << std::endl;
            // do nothing
        } //switch
    } //mapiter
      // now all the sets are loaded with the frequencies we can create an fffmap to pass back to the calObj
    fffMap newMap;

    for( int i = 1; i <= 2; i++ )
    {
        doubleSet::iterator portFreqSetIter;
        newFreqList.clear();
        for( portFreqSetIter = portFreqSets[i - 1].begin(); portFreqSetIter != portFreqSets[i - 1].end(); portFreqSetIter++ ) newFreqList.insert(*portFreqSetIter);
        if(!newFreqList.empty()) newMap[std::pair<int, int>(i, 0)] = newFreqList; //ports 1-2 correspond to the first port on each brick
    }

    return newMap;
} // end MapFFFToOnePortPerBrickRemoveBelow600MHzAbove8500MHz



//--------------------------------------------------------------------------------------------------------
fffMap RFMUXFunctions::MapFFFToOnePortPerSystemRemoveBelow600MHzAbove8500MHz(fffMap origMap)
{

    bool mapFFFTrace = false;
    if(mapFFFTrace) std::cout << "Executing -> " << "RFMUXBase::MapFFFToOnePortPerSystemRemoveBelow600MHzAbove8500MHz " << std::endl;
       
    //if RD6, remove non RD6 ports
    UnsignedS RDversion = RFDIAG.GetRFSystemVersion();
    if (RDversion == 6) 
        origMap = MapFFFRemoveNonRD6Ports(origMap);

    bool foundPort1 = false;
    
    //get max gen freq, fix to 8.5GHz if not 6GHz 
    FloatS maxFreq = RFDIAG.GetMaxSourceFrequency();
    if(maxFreq > 8.5e9) maxFreq = 8.5e9;

    doubleSet origFreqList;
    fffMapIter mapIter;
    doubleSet portFreqSet;  //used to filter out duplicate frequencies
    for( mapIter = origMap.begin(); mapIter != origMap.end(); mapIter++ )
    {
        //the first element is the port number
        unsigned short portNum = (*mapIter).first.first; 

        //the second element is the port Frequency List
        origFreqList = (*mapIter).second; 
        if(mapFFFTrace)	std::cout << " portNum= " << (*mapIter).first.first << ", mapIter.second " << std::endl;

        // determine if port 1 is in the list
        if( portNum==1)
            foundPort1 = true;

        //keep track of the frequencies for the port
        doubleSet::iterator origFreqListIter;

        //iterate through the map and populate the sets corresponding the system.  Sets do not allow duplicates.
        //loop through all the frequencies for this port and add it to the set
        for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ )
        {
            if(mapFFFTrace)	std::cout << "Adding " <<  *origFreqListIter << "to set 0" << std::endl;

            // skip frequencies <10MHz and >8.5GHz
            if ((*origFreqListIter >= 10e6) && (*origFreqListIter <= maxFreq))
                portFreqSet.insert(*origFreqListIter);
        }
    } //mapiter
      
    // make a new frequency list
    doubleSet newFreqList;
    newFreqList.clear();
    doubleSet::iterator portFreqSetIter;
    for( portFreqSetIter = portFreqSet.begin(); portFreqSetIter != portFreqSet.end(); portFreqSetIter++ ) 
        newFreqList.insert(*portFreqSetIter);

    // first port in the system
    int firstPort = 0;
    if(foundPort1)
    {
        firstPort=1;
    }
    else
    {
        firstPort=2;
    }

    // create an fffmap to pass back to the calObj
    fffMap newMap;
    if(!newFreqList.empty()) 
        newMap[std::pair<int, int>(firstPort, 0)] = newFreqList; // firstPort in the system ( 1-2 correspond to the first port in the system)


    return newMap;
} // end MapFFFToOnePortPerSystemRemoveBelow600MHzAbove8500MHz


//--------------------------------------------------------------------------------------------------------
fffMap RFMUXFunctions::MapFFFToOnePortPerRfmuxModule(fffMap origMap)
{

    bool mapFFFTrace = false;
    if(mapFFFTrace) cout << "Executing -> " << "RFMUXFunctions::MapFFFToOnePortPerRfmuxModule " << endl;
    
    RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
//    if (REDDRAGON_SUPPORT::isRD6()) 
//        origMap = RFMUXFunctions::MapFFFRemoveNonRD6Ports(origMap);
    
    //get max gen freq, fix to 8.5GHz if not 6GHz    
    FloatS maxFreq = RFDIAG.GetMaxSourceFrequency();
    RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX);

    if(mapFFFTrace) cout << " Max RF freq = " << maxFreq << endl;
    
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
        case 33:
        case 41:
        case 49:
        case 57:
            {    //loop through all the frequencies for this port and add it to the set
                for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ )
                {
                    if(mapFFFTrace)	cout << "Adding " <<  *origFreqListIter << "to set 0" << endl;
                    if(*origFreqListIter <= maxFreq)
                        portFreqSets[0].insert(*origFreqListIter);
                }
                break;
            }
        case 34:
        case 42:
        case 50:
        case 58:
            {    //loop through all the frequencies for this port and add it to the set
                for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ )
                {
                    if(mapFFFTrace)	cout << "Adding " <<  *origFreqListIter << "to set 1" << endl;
                    if(*origFreqListIter <= maxFreq)
                        portFreqSets[1].insert(*origFreqListIter);
                }
                break;
            }
        case 35:
        case 43:
        case 51:
        case 59:
            {   //loop through all the frequencies for this port and add it to the set
                for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ )
                {
                    if(mapFFFTrace)	cout << "Adding " <<  *origFreqListIter << "to set 2" << endl;
                    if(*origFreqListIter <= maxFreq)
                        portFreqSets[2].insert(*origFreqListIter);
                }
                break;
            }
        case 36:
        case 44:
        case 52:
        case 60:
            {   //loop through all the frequencies for this port and add it to the set
                for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ )
                {
                    if(mapFFFTrace)	cout << "Adding " <<  *origFreqListIter << "to set 3" << endl;
                    if(*origFreqListIter <= maxFreq)
                        portFreqSets[3].insert(*origFreqListIter);
                }
                break;
            }
        case 37:
        case 45:
        case 53:
        case 61:
            {   //loop through all the frequencies for this port and add it to the set
                for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ )
                {
                    if(mapFFFTrace)	cout << "Adding " <<  *origFreqListIter << "to set 4" << endl;
                    if(*origFreqListIter <= maxFreq)
                        portFreqSets[4].insert(*origFreqListIter);
                }
                break;
            }
        case 38:
        case 46:
        case 54:
        case 62:
            {   //loop through all the frequencies for this port and add it to the set
                for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ )
                {
                    if(mapFFFTrace)	cout << "Adding " <<  *origFreqListIter << "to set 5" << endl;
                    if(*origFreqListIter <= maxFreq)
                        portFreqSets[5].insert(*origFreqListIter);
                }
                break;
            }
        case 39:
        case 47:
        case 55:
        case 63:
            {   //loop through all the frequencies for this port and add it to the set
                for( origFreqListIter = origFreqList.begin(); origFreqListIter != origFreqList.end(); origFreqListIter++ )
                {
                    if(mapFFFTrace)	cout << "Adding " <<  *origFreqListIter << "to set 6" << endl;
                    if(*origFreqListIter <= maxFreq)
                        portFreqSets[6].insert(*origFreqListIter);
                }
                break;
            }
        case 40:
        case 48:
        case 56:
        case 64:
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
            if(mapFFFTrace)	cout << " do nothing port="<<portNum << endl;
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
        if(!newFreqList.empty()) newMap[pair<int, int>(i+32, 0)] = newFreqList; //ports 33-40 correspond to the first port on each of the port modules
    }
    
    return newMap;
} // end MapFFFToOnePortPerRfmuxModule







fffSweptMap RFMUXFunctions::MapFFFRemoveSweptNonRFMUXPortsBelow600MHzAbove8500MHz(fffSweptMap origMap)
{
    bool mapFFFTrace = false;
    if( mapFFFTrace ) cout << "Executing -> " << "MapFFFRemoveSweptBelow600MHzAbove8500MHz " << endl;

    sweepSet* pOrigFreqList;
    fffSweptMapIter mapIter;

    RFDIAG.SetRFSystem (RF_SYSTEM_REDDRAGON);
    FloatS maxFreq = RFDIAG.GetMaxSourceFrequency();
    if(maxFreq > 8.5e9) maxFreq = 8.5e9;
    RFDIAG.SetRFSystem (RF_SYSTEM_RFMUX);

    fffSweptMap tempMap = MapFFFRemoveSweptNonRFMUXPorts(origMap);
    origMap = tempMap;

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
} // end MapFFFRemoveSweptNonRFMUXPortsBelow600MHzAbove8500MHz




fffSweptMap RFMUXFunctions::MapFFFRemoveSweptNonRFMUXPorts(fffSweptMap origMap)
{
    bool mapFFFTrace = false;
    if( mapFFFTrace ) std::cout << "Executing -> " << "MapFFFRemoveSweptNonRFMUXPorts" << std::endl;

    fffSweptMapIter mapIter;
        
    for (mapIter = origMap.begin(); mapIter != origMap.end();mapIter++)
    {
        const std::pair<int, int>* ports = &(*mapIter).first; //the first element is the port pair
        if( mapFFFTrace ) cout<<"MapFFFRemoveSweptNonRFMUXPorts. ports->first=" << ports->first << ", ports->second=" <<ports->second <<endl;
        
        if ((ports->first < 33) || (ports->first > 64))
        {
            origMap.erase(mapIter);
            if( mapFFFTrace ) cout<<"MapFFFRemoveSweptNonRFMUXPorts. Removing ports->first=" << ports->first << ", ports->second=" <<ports->second <<endl;
        }
    }//mapiter
    return origMap;
}














fffMap RFMUXFunctions::MapFFFRemoveNonRFMUXPortsOnePortPerRDportModuleRemoveBelow600MHzAbove8500MHz(fffMap origMap)
{
   std::cout << "Executing -> " << "MapFFFRemoveNonRFMUXPortsOnePortPerRDportModuleRemoveBelow600MHzAbove8500MHz" << std::endl;

   fffMap tempMap = MapFFFRemoveNonRFMUXPorts(origMap);
   return (MapFFFToOnePortPerSystemRemoveBelow600MHzAbove8500MHz(tempMap));
} // end MapFFFRemoveNonRFMUXPortsOnePortPerRDportModuleRemoveBelow600MHzAbove8500MHz


fffMap RFMUXFunctions::MapFFFRemoveAboveMaxSourceFreq(fffMap origMap)
{
    bool mapFFFTrace = false;
    if( mapFFFTrace ) std::cout << "Executing -> " << "MapFFFRemoveAboveMaxSourceFreq " << std::endl;

    //if RD6, remove non RD6 ports
    RFDIAG.SetRFSystem (RF_SYSTEM_REDDRAGON);
    UnsignedS RDversion = RFDIAG.GetRFSystemVersion();
    if (RDversion == 6) 
        origMap = MapFFFRemoveNonRD6Ports(origMap);
    
    doubleSet* pOrigFreqList;
    fffMapIter mapIter;

    FloatS maxFreq = RFDIAG.GetMaxSourceFrequency();
    RFDIAG.SetRFSystem (RF_SYSTEM_RFMUX);

    for (mapIter = origMap.begin(); mapIter != origMap.end();mapIter++)
    {
        pOrigFreqList = &(*mapIter).second; //the second element is the port Frequency List
        doubleSet::iterator myFreqIter;
        for (myFreqIter = pOrigFreqList->begin(); myFreqIter != pOrigFreqList->end();myFreqIter++)
        {
            if ((*myFreqIter > maxFreq))
            {
                pOrigFreqList->erase(*myFreqIter);   
            }
        }
    }//mapiter

    return origMap;
}


fffMap RFMUXFunctions::MapFFFRemoveNonRD6Ports(fffMap origMap)
{
    std::cout << "Executing -> " << "MapFFFRemoveNonRD6Ports " << std::endl;

    fffMapIter mapIter;
    
     int numPorts = RF_PORT_NUM - 1;
    
    for (mapIter = origMap.begin(); mapIter != origMap.end();mapIter++)
    {
        const std::pair<int, int>* ports = &(*mapIter).first; //the first element is the port pair
        
        //otherwise only half the ports are available
        bool isValidRD6Port = (ports->first <= numPorts/2 && ports->second <= numPorts/2);
        
        if (!isValidRD6Port)
            origMap.erase(mapIter);
        
    }//mapiter

    return origMap;
}


fffMap RFMUXFunctions::MapFFFRemoveNonRFMUXPorts(fffMap origMap)
{
    std::cout << "Executing -> " << "MapFFFRemoveNonRFMUXPorts" << std::endl;

    fffMapIter mapIter;
        
    for (mapIter = origMap.begin(); mapIter != origMap.end();mapIter++)
    {
        const std::pair<int, int>* ports = &(*mapIter).first; //the first element is the port pair
        
        if ((ports->first < 33) || (ports->first > 64))
            origMap.erase(mapIter);
//        else
//            std::cout << "ports->first=" << ports->first << ", ports->second=" <<ports->second << std::endl;

        
    }//mapiter

    return origMap;
}

// might not use any of these:
//namespace RFMUXFunctions
//{


// Delta PA Path Gain Plots
static int gplotDeltaPAWidth = 35;       // 0=Xaxis, 1..32=Ports, 33=LoLimit, 34=HiLimits
static int gplotDeltaPALength = 257;     // 256
static double gplotDeltaPAEmptyVal = 0.1;
static FloatS2D gplotDeltaPAS2D(gplotDeltaPAWidth, gplotDeltaPALength, gplotDeltaPAEmptyVal);
static StringS1D gplotDeltaPASuffixS1D(gplotDeltaPAWidth, "");


// Delta DSA Path Gain Plots
static int gplotDeltaDSAWidth = 35;       // 0=Xaxis, 1..32=Ports, 33=LoLimit, 34=HiLimits
static int gplotDeltaDSALength = 129;     // 128/DSA x4  =513 + 64
static double gplotDeltaDSAEmptyVal = 0.1;
static FloatS2D gplotDeltaDSAS2D(gplotDeltaDSAWidth, gplotDeltaDSALength, gplotDeltaDSAEmptyVal);
static StringS1D gplotDeltaDSASuffixS1D(gplotDeltaDSAWidth, "+32");

// Path Gain Plots
static int gplotGainWidth = 35;         // 0=Xaxis, 1..32=Ports, 33=LoLimit, 34=HiLimits
static int gplotGainLength = 10001;     // 10GH = 10,000 MHz
static double gplotGainEmptyVal = 0.1;
static FloatS2D gplotGainS2D(gplotGainWidth, gplotGainLength, gplotGainEmptyVal);
static StringS1D gplotGainSuffixS1D(gplotGainWidth, "+32");

// Path Gain Plots
static int gplotGenGainWidth = MAX_GEN_LEVEL-MIN_GEN_LEVEL+3; //18--120+4=142  0=Xaxis, 1..NumGenLevels=139, 140=LoLimit, 141=HiLimits
static int gplotGenGainLength = 10001;     // 10GH = 10,000 MHz
static double gplotGenGainEmptyVal = 0.1;
static FloatS2D gplotGenGainS2D(gplotGenGainWidth, gplotGenGainLength, gplotGenGainEmptyVal);
static StringS1D gplotGenGainSuffixS1D(gplotGenGainWidth, "");

// Delta Gen Level Path Gain Plots
static int gplotDeltaGenWidth = 10001 ; // FreqNum ( frequency number = frequencies index +1) max is determined from calobject for port that is tested (numPlotFreqsS)    
static int gplotDeltaGenLength = 142;   // 0=Xaxis(Gen Level Value), Level(-120..+18) Index 1..139, 140=LoLimit, 141=HiLimits
static double gplotDeltaGenEmptyVal = 0.001; // will be able to see missed cal values
static FloatS2D  gplotDeltaGenPath1S2D(gplotDeltaGenWidth, gplotDeltaGenLength, gplotDeltaGenEmptyVal);
static FloatS2D  gplotDeltaGenPath2S2D(gplotDeltaGenWidth, gplotDeltaGenLength, gplotDeltaGenEmptyVal);
static FloatS2D  gplotDeltaGenPath3S2D(gplotDeltaGenWidth, gplotDeltaGenLength, gplotDeltaGenEmptyVal);
static FloatS2D  gplotDeltaGenPath4S2D(gplotDeltaGenWidth, gplotDeltaGenLength, gplotDeltaGenEmptyVal);
static StringS1D gplotDeltaGenSuffixS1D(gplotDeltaGenWidth, "");
static ArrayOfFloatS2D ArrayOfDeltaGenS2D(4);


//-------------------------------------------------------------------------------------------------
// Prerequisites:
// 1) Initialize
// 2) LoadboardOpen
void RFMUXBase::SourceCalGain(
   // UnsignedS           selectedGenOpt,     // In CalMode: 1 to Number of generator options, ignored in VrfMode
   UnsignedS           selectedRFMUXpath,  // 1..2 : 1=mux 2=split
   UnsignedS           selectedPath,       // In CalMode: 0=all 1..4 = RF_SRC_PATH_1..4 , ignored in VrfMode
   FloatS              levelBelowNom,      // move all CalVrf Levels down by this amount
   BoolS               useALB,             // true=AutoCalLoadboard false=ManualCalLoadboard(srcPins[0])
   FloatS              lbDelay,            // Delay in seconds after loadboard connection
   BoolS               loop,               // true skips the manual loadboard prompt to connect the power meter to srcPins[0]
   BoolS               usePushBut,         // true prompts using the LED and Pushbutton on the Loadboard, false prompts using the dataviewer
   BoolS               adjActive,          // True=Active False=Disabled
   UnsignedS           selectedToneMode,    // RF_SOURCE_CW, RF_SOURCE_2TONE needed for DefineSetup and GetPortList
   FloatS              meterDelay,         // Before Measurement
   UnsignedS           selectedMeterType,  // 1 = PowerMeter, 2 = Digitizer, 3 = Detector
   UnsignedS           meterAvgN,          // Number of Digitizer or Detector readings averaged
   FloatS              selectedFreq,       // 0=All from FFF
   FloatS              nomTolS,            // Test Tolerance: Hilim = NomGain+Tol, LoLim = NomGain-Tol
   BoolS               expandDlog,         // Expand the data log
   BoolS               enablePlot,         // True=Plot levels or selected level
   BoolS               DoDDC               // True = for Digitizer measurements use DDC vs NonDDC (False) 
   )
{
    if(RFMUXBase::RfmuxTrace) cout  << "\nSourceCalGain( " << selectedRFMUXpath << ", " << selectedPath << ", "  << levelBelowNom << ", "  << useALB << ", "
           << lbDelay << ", "  << loop << ", "  << usePushBut << ", "  << adjActive << ", "  << selectedToneMode << ", "  << meterDelay << ", "  << selectedMeterType << ", "  << meterAvgN << ", "
           << ", "  << selectedFreq << ", "  << ", "  << nomTolS << ", "  << expandDlog << ", "  << enablePlot << ") ENTER " << endl;

    RFFunctionsMeterS   meterType;
    switch( selectedMeterType )
    {
    case 1:
        meterType = RF_LB_MTR;
        break;
    case 2:
        meterType = RF_DIG;
        break;
    case 3:
        meterType = RF_DET;
        break;
    default:
        meterType = RF_LB_MTR;
        break;
    }
    RFSetupModeS RFSetup;
    StringS commentString;
    int pinIndex;
    PinML srcPins;
    PinML adjPins;
    PinML srcPlusAdjPins;
    IntS numPins;
    int freqIndex;
    double freq;
    int testID = 0;
    double pathNomGain;
    RFCalPortFreqList *pCalList;
    StringS PlotFileName;
    StringS PlotTitle;
    StringS YLabel;
    BoolS parallel_measure = true;

    // Setup and Open a CSV characterization file
    RFMUXBase::RFMUXBase::pcsvFile->Open( "/tmp/RFMUX_Cal_PathGN_Characterization_Data.csv"); 
    RFMUXBase::pcsvFile->Clear();


    // Use DCV datalogger Base TestIDs

    // Turn off the 6-8 GHz source in the RAVENAutoLoadBoard
    //IF_TESTER RF.SetAutoCalLoadBoardExternalSourceOff();

    // Test title
    if(RFFunctions::InCalMode)
    {
        RFMUXBase::pDatalogger->useRegistry(RFMUXCalRegistry);
        if(!adjActive)
        {
            DLOG_TITLE("RFMUXCalScalarSource_Path_SinglePort");
        }
        else
        {
            DLOG_TITLE("RFMUXCalScalarSource_Path_MultiPort");
        }
    }
    else
    {
        RFMUXBase::pDatalogger->useRegistry(RFMUXVerifyRegistry);
        if(!adjActive)
        {
            DLOG_TITLE("RFMUXVrfScalarSource_MultiPort");
        }
        else
        {
            DLOG_TITLE("RFMUXVrfScalarSource_SinglePort");
        }
    }
    DLOG_MESSAGE(1, "Non-DDC");

    RFSetup = RF_SOURCE_CW;
    StringS SetupModeString = "CW   ";

    UnsignedS plotPathS = 0;
    UnsignedS plotToneModeS = 0;
    UnsignedS plotGenOptS = 0;

    //-----------------
    // GET PORT LIST
    //-----------------
    pCalList = pCalObject->GetPortList(RFSetup, RF_AUTOCAL_POWER_SENSOR, FREQUENCIES_ONLY, &(RFMUXFunctions::MapFFFRemoveNonRFMUXPorts)); //MapFFFRemoveAboveMaxSourceFreq
    UnsignedS numPinSets = pCalList->size();
    if(numPinSets < 1) cout << "CalScalarSource Cal Port List Has No Ports" << endl;
    FloatS1D srcgain(RF_PORT_NUM - 1, 0);
    
    RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);              
    UnsignedS numGenOpt = RFDIAG.GetNumGeneratorOptions();
    RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX);            

    //-----------------
    // LOOP PORTLIST
    //-----------------
   RFMUX_TRACE_COUT << "BEFORE PORTLIST LOOP numGenOpt=" << numGenOpt << endl;
    for( RFCalPortFreqList::iterator calListIter = pCalList->begin();
         calListIter != pCalList->end();
         ++calListIter )
    {
        TestFreqPortStructure calStruct = (*calListIter);
        RFMUX_TRACE_COUT << "calStruct.Ports=" << calStruct.Ports << "; calStruct.PairedPort=" <<calStruct.PairedPort  << endl;
        srcPins = calStruct.Ports + calStruct.PairedPort;
        numPins = srcPins.GetNumPins();
        adjPins = calStruct.AdjacentPorts;
                      
        IntS PortNum = GetChanFromPinM(srcPins[0]);
        
        RFMUX_TRACE_COUT << "FirstPinPortNum=" << PortNum << endl;
        
        if (srcgain[PortNum - 1] != 0) 
        {
            RFMUX_TRACE_COUT << "WARNING: Skipping tested port. " << PortNum << endl;
            continue;
        }
        
        if (adjActive)
            srcPlusAdjPins = srcPins + adjPins;  //With Adj Port Active, we need to exercise adjPins in same manner as srcPins
        else
            srcPlusAdjPins = srcPins;

        PinM srcPin1 = srcPins[0];
        PinM srcPin2 = srcPins[0];
        if(numPins > 1) srcPin2 = srcPins[1];
        IntS Port1NumI = IntS(GetChanFromPinM(srcPin1));
        IntS Port2NumI = IntS(GetChanFromPinM(srcPin2));
        
        //TODO: fix for parallel vs serial calibration
        if(!RFMUXBase::isPortSelected(Port1NumI) && !RFMUXBase::isPortSelected(Port2NumI)){
            cout << "Source port" << Port1NumI << " not selected and paired source port" << Port2NumI << " not selected, skipping." << endl;
            continue;
        }
        
        if(parallel_measure) numPins = srcPlusAdjPins.GetNumPins();

        //------------------------
        // Connect to Source Pins
        //------------------------
        BoolS  isCon = SourceConnect(
           srcPlusAdjPins,  //srcPins
           useALB,    // true=AutoCalLoadboard false=ManualCalLoadboard(srcPins[0])
           lbDelay,   // Delay in seconds after loadboard connection
           loop,      // true skips the manual loadboard prompt to connect the power meter to srcPins[0]
           usePushBut, // true prompts using the LED and Pushbutton on the Loadboard, false prompts using the dataviewer
           meterType // RF_LB_MTR, = PowerMeter, RF_DIG = Digitizer, RF_DET = Detector
           );

        //----------
        // LOOP RD src Path
        //----------
        RFSrcPathS maxSrcPath = RF_SRC_PATH_4;
        for( RFSrcPathS srcPath = RF_SRC_PATH_1; srcPath <= maxSrcPath; srcPath = (RFSrcPathS)((int)(srcPath) + 1) ) //RF_SRC_PATH_UNKNOWN=All, RF_SRC_PATH_1..19
        {
            // Skip non-selected Paths
            UnsignedS srcPathS = (UnsignedS)((unsigned)srcPath);
            BoolS isSelectedPath = (srcPathS == selectedPath);
            if((selectedPath != 0) && !isSelectedPath)
            {
                continue;
            }

            //---------------
            // LOOP Tone Mode
            //---------------
            RFSetupModeS toneModesS[2];
            toneModesS[0] = RF_SOURCE_CW;
            toneModesS[1] = RF_SOURCE_2TONE;
            StringS toneModeStrings[2];
            toneModeStrings[0] = "1Tone";
            toneModeStrings[1] = "2Tone";
            for( UnsignedS toneModeIndex = 0; toneModeIndex < 2; ++toneModeIndex )
            {
                int toneModeNum = toneModeIndex + 1;
                RFSetupModeS toneModeS =  toneModesS[toneModeIndex];
                BoolS isSelectedToneMode = (selectedToneMode == (toneModeIndex + 1));
                if((selectedToneMode != 0) && !isSelectedToneMode)
                {
                    //cout << "WARNING: Skipping non-selected ToneMode " << toneModeS << endl;
                    continue;
                }

                //----------------
                // LOOP GenOptions
                //----------------
                //for( UnsignedS genOptS = 1; genOptS <= numGenOpt; ++genOptS )
                
                 //----------------
                // LOOP pmeMuxMode  1=muxMode, 2=split
                //----------------                              
                for( UnsignedS muxMode = 1; muxMode <= 2; ++muxMode )
                {
                    bool splitMode = muxMode - 1;
                    RFResourceModeS RFMUXsrcMode = splitMode ? RF_PORTEXP_GEN_SPLIT : RF_GEN_SPLIT ;
                    BoolS isSelectedMuxMode = (selectedRFMUXpath == muxMode);
                    if((selectedRFMUXpath != 0) && !isSelectedMuxMode)
                    {
                        cout << "WARNING: Skipping non-selected muxMode " << RFMUXsrcMode.GetText() << endl;
                        continue;
                    }

                    UnsignedS genOptS = 1;
                    unsigned int genOptIndex = genOptS - 1;                    
                    
                    //key Tone=2, GenOpt=1 is currently needed for the driver
                    //skip this if only 1 generator in the system
                    if( (numGenOpt == 1) && (toneModeS==RF_SOURCE_2TONE) && (genOptS==1) )
                    {
                        RFMUX_TRACE_COUT << "Skipping Invalid Cal Condition: (toneModeS==RF_SOURCE_2TONE) && (genOptS==1) " << endl;
                        continue;
                    }

//                    BoolS isSelectedGenOpt = (selectedGenOpt == genOptS);
//                    if((selectedGenOpt != 0) && !isSelectedGenOpt)
//                    {
//                        cout << "WARNING: Skipping non-selected genOptS " << genOptS << endl;
//                        continue;
//                    }

                    //------------------------
                    // Define the Source Setup
                    //------------------------
                    BoolS isDef = SourceDefineSetup(
                       srcPins,   // Slot228_RF_<N> or Slot229_RF_<N>, or Slot228_RF_<N>+Slot228_RF_<M> ex: Slot228_RF2+Slot228_RF_4
                       adjPins,   // Slot228_RF_<N> or Slot229_RF_<N>, or Slot228_RF_<N>+Slot228_RF_<M> ex: Slot228_RF2+Slot228_RF_4
                       adjActive, // True=Active False=Disabled
                       toneModeS,  // RF_SOURCE_CW, RF_SOURCE_2TONE needed for DefineSetup and GetPortList
                       genOptS,    // 1 to RFDIAG.GetNumGeneratorOptions() RFGeneratorS genID=RFDIAG.GetGeneratorID(srcPort, RF_TONE_1/2)
                       meterType  // RF_LB_MTR, = PowerMeter, RF_DIG = Digitizer, RF_DET = Detector
                       );
                       
                        // MK: setup for RFMUX (PME mux mode vs split mode  while RD is always in split mode during RFMUX src path cal)                        
                        PinML srcModePins = adjActive ? srcPins + adjPins : srcPins;    //not using adj, only 2 src ports at a time                 
                        if( meterType==RF_LB_MTR )
                        {
                            RFDIAG.DefineSetup("PMSrcSetup", srcModePins, toneModeS, RFMUXsrcMode, genOptS); // The driver ignores m_GeneratorOption in the split case
                            RF.SelectSetup("PMSrcSetup");
                            RFDIAG.ResolveSetup("PMSrcSetup");
                        }    
                        if(RFDIAG.GetSetupResolved() == false) cout << "Setup for Measuring the Source could not be Resolved" << endl;

                        RFMUX_TRACE_COUT<< "SourceRedefineRFMUXSetup(...) END" << endl;       
        
        
                        //-----------------
                        // LOOP FREQUENCIES
                        //-----------------

                        int numFreqs = calStruct.FrequencyList.GetSize();
                        
                        //FloatS2D calData(2, numFreqs, 0);

                        FloatS1D actualSrcPathGainS1D(numFreqs);
                        for( freqIndex = 0; freqIndex < numFreqs; freqIndex++ )
                        {
                            UnsignedS freqNum = freqIndex + 1;
                            FloatM freqM = calStruct.FrequencyList[freqIndex];
                            FloatS freqS = freqM[SITE_1];
                            FloatS srcFreq = freqS;
    
                            // Skip Frequencies non-selected frequencies
                            if((selectedFreq > 0.1) && (selectedFreq != freqS))
                            {
                                cout << "WARNING: Skipping non-selected Freq " << freqS << endl;
                                continue;
                            }

                            //----------------------
                            // SrcLevel and GenLevel
                            //----------------------
                            // Get the Level to Calibrate for Path and Frequency
                            FloatS nomPathLevelOutS = RFMUXFunctions::getSrcPathNomLevelOut( srcPath, freqS);
                            RFMUX_TRACE_VAL(nomPathLevelOutS)

                            // Adjust level based on levelBelowNom
                            FloatS srcLevelS = nomPathLevelOutS - levelBelowNom;
                            RFMUX_TRACE_VAL(levelBelowNom)
                            RFMUX_TRACE_VAL(srcLevelS)

                            // Adjust the Source Level in CalMode to keep the generator level below +15dBm
                            FloatS expGenLevel = srcLevelS; //vrf mode
                            FloatS expGainS;
                            if(InCalMode)
                            {
                                // Make sure Generator doesn't go over +15dBm to acheive the source level
                                
                                // determine expGainS, expGenLevel, srcLevelS
                                RFMUX_TRACE_COUT << "getCalSrcPathInOutLevels( in args " << srcPath << ", " << freqS << ", " << toneModeS << ", " << genOptS << ", " << levelBelowNom << ", return args expGainS, expGenLevel, srcLevelS);" <<endl;
                                RFMUXFunctions::getCalSrcPathInOutLevels( /*in args*/ srcPath, freqS, toneModeS,  genOptS, levelBelowNom, /*return args*/ expGainS, expGenLevel, srcLevelS);

                                //expGenLevel = srcLevelS -RFMUXFunctions::getSrcPathNomGain(srcPath, freqS, toneModeS, genOptS);
                                //if(expGenLevel > +14.9)
                                //{
                                //    // reduce the source level by the amount the generator would be over +15dBm
                                //    srcLevelS -= (expGenLevel - 14.9);
                                    RFMUX_TRACE_COUT << "Expected Gen Level is " << expGenLevel << " so changed source output level to " << srcLevelS << " Expected Gain is " <<RFMUXFunctions::getSrcPathNomGain(srcPath, freqS, toneModeS, genOptS) << endl;
                                //}
                            }
                            else
                            {
                                srcLevelS = nomPathLevelOutS - levelBelowNom;
                            }
                            RFMUX_TRACE_VAL(expGainS)
                            RFMUX_TRACE_VAL(expGenLevel)
                            RFMUX_TRACE_VAL(srcLevelS)

                            IntS freqMHzNumS = (unsigned int)(freqS / 1.0e6);
                            if(freqMHzNumS<1)
                            {
                                freqMHzNumS=1;
                            }
                            unsigned int freqMHzIndex = (unsigned int)(freqS / 1.0e6) - 1;

                            // Expected Path Gain
                            //FloatS nomSrcPathGainS =RFMUXFunctions::getSrcPathNomGain(srcPath, freqS, toneModeS, genOptS);
                            //FloatS expGainS = nomSrcPathGainS;
                            //RFMUX_TRACE_VAL(expGainS)
                            FloatS nomSrcPathGainS = expGainS;

                            // determine if nominal calfactors are to be used
                            RFNominalCalFactorS nomCalFac = RFFunctions::InCalMode ? RF_NOMINAL_CAL_FACTOR_ALL : RF_NOMINAL_CAL_FACTOR_NONE;

                            //-------------------------
                            // Measure Source Path Gain
                            //-------------------------

                            // In CW mode tone is 1 always.
                            RFToneS rfTone = RF_TONE_1;
                            // In 2Tone Mode Generator 2 is tone 2
                            if(toneModeS == RF_SOURCE_2TONE  && genOptS == 2) 
                                rfTone = RF_TONE_2;
                            RFMUX_TRACE_VAL(toneModeS)
                            RFMUX_TRACE_VAL(genOptS)
                            RFMUX_TRACE_VAL(rfTone)

                            //Add averaging based on expected sig level to power sensor
                            UnsignedS meterAvgs = meterAvgN;

                            /*
                              if  ( meterAvgs < 64 )		
	                            {		
	                                if ( srcLevelS > 10.0 )		
	                                    meterAvgs = ( meterAvgN > UnsignedS(2) ? meterAvgN : UnsignedS(2) );		
	                                else if ( srcLevelS > 3.0 )		
	                                    meterAvgs = ( meterAvgN > UnsignedS(2) ? meterAvgN : UnsignedS(2) );		
	                                else if ( srcLevelS > -3.0 )		
	                                    meterAvgs = ( meterAvgN > UnsignedS(4) ? meterAvgN : UnsignedS(4) );		
	                                else if ( srcLevelS > -10.0 )		
	                                    meterAvgs = ( meterAvgN > UnsignedS(8) ? meterAvgN : UnsignedS(8) );		
	                                else		
	                                    meterAvgs = ( meterAvgN > UnsignedS(16) ? meterAvgN : UnsignedS(16) );		
	                            } 
                            */

                            FloatS1D srcGainS1D;
                            {
                                srcGainS1D = SourceMeasureGain(
                                   srcPlusAdjPins,     // Slot228_RF_<N> or Slot229_RF_<N>, or Slot228_RF_<N>+Slot228_RF_<M> ex: Slot228_RF2+Slot228_RF_4
                                   rfTone,      // RF_TONE_1 or RF_TONE_2
                                   srcPath,     // RF_SRC_PATH_1..19
                                   srcLevelS,   // dBm: Source Output Level
                                   srcFreq,     // Hertz
                                   -1,           //MDsaInCode,     // Mux DSA Input Code: 0..N, -1 Not Applicable
                                   false,       //MGnEn,          // Mux Gain: True=Thru, False=Gain
                                   -1,           //MDsaOutCode,    // Mux DSA Output Code: 0..N, -1 Not Applicable
                                   -1,           //PDsaInCode,     // Port DSA Input Code: 0..N, -1 Not Applicable
                                   false,       //PGnEn,          // Mux Gain: True=Thru, False=Gain
                                   -1,           //PPADigPotCode,  // Port PA Code: 127..255 0=NoChange
                                   -1,           //PDsaOutCode,    // Port DSA Output Code:  0..N
                                   meterDelay,  // Before Measurement
                                   meterType,   // RF_LB_MTR, = PowerMeter, RF_DIG = digitizer, RF_DET = Detector
                                   meterAvgs,   // Number of Digitizer or Detector readings averaged
                                   nomCalFac,   // RF_NOMINAL_CAL_FACTOR_NONE ...
                                   expGainS,     // Nominal or measured Gain Frequency at another level
                                   genOptS
                                   );
                                    //set generators to minimum level for next setup
                                    RFDIAG.SetSource(srcPlusAdjPins, srcPath, -100.0, srcFreq, -100.0, srcFreq);//-119.0,
                            }
                            if(IS_SIM)
                            {
                                srcGainS1D.Resize(numPins,RFMUXFunctions::getSrcPathNomGain(srcPath, freqS, toneModeS, genOptS));
                                /*for( int pinIndex; pinIndex < numPins; pinIndex++ )
                                {
                                    srcGainS1D[pinIndex] = srcLevelS;
                                }*/
                            }

                            // Remember the PathGain of one Pin at this frequency - save for use at next higher levels by all pins
                            actualSrcPathGainS1D[freqIndex] = srcGainS1D[0]; // TODO - do level 1 twice to get actual gain
                            if((numPins > 1) && (parallel_measure))
                            {
                                int paired_port = GetChanFromPinM(srcPlusAdjPins[1]);
                                srcgain[PortNum - 1] = srcGainS1D[0];
                                srcgain[paired_port - 1] = srcGainS1D[1];
                            }

                            //-----------------
                            // GET LIMITS
                            //-----------------

                            FloatS dlogTargetS = 0.0;
                            if(RFFunctions::InCalMode) // Cal
                            {
                                dlogTargetS = RFMUXFunctions::getSrcPathNomGain(srcPath, freqS, toneModeS, genOptS);
                            }
                            else // Vrf
                            {
                                dlogTargetS = 0.0;
                            }

                            FloatS dlogLoLimS  = dlogTargetS - nomTolS;
                            FloatS dlogHiLimS  = dlogTargetS + nomTolS;
                            FloatS dlogExS = 0.0;

                            // widen lower limit below 600MHz
                            if( freqS < 600e6)
                            {
                                dlogLoLimS  = dlogTargetS - 2.5*nomTolS;
                            }

                            //-----------------
                            // DATALOG
                            //-----------------

                            // comment string
                            if(RFFunctions::InCalMode) // Cal
                            {
                                commentString = "Calfactor: ScalarSrcGain RF Path";
                            }
                            else // Vrf
                            {
                                commentString = "Vrf Accuracy: ScalarSrc RF Path";
                            }
                            commentString += srcPath.GetText()
                               + (adjActive ? StringS(" MultiPortMode ") : StringS(" SinglePortMode "))
                               //+ " LvlOut[" + IntS(levelIndex + 1).GetText() + "]=" + srcLevelS.GetText() + StringS("dBm ")
                               + " LvlOut=" + srcLevelS.GetText() + StringS("dBm ")
                               + toneModeStrings[toneModeIndex].GetText()
                               + " muxMode=" + RFMUXsrcMode.GetText()
                               + " F" + IntS(freqIndex + 1) + StringS("=") + freqMHzNumS.GetText() + StringS("MHz");

                            // Test ID
                            testID = freqMHzIndex + splitMode*1e4 + toneModeNum*1e5 + srcPathS*1e6; 

                            // datalog and save calfactors
                            for( pinIndex = 0; pinIndex < numPins; pinIndex++ )
                            {
                                // pin values
                                PinM dlogPort = srcPlusAdjPins[pinIndex];
                                int dlogPortNum = GetChanFromPinM(dlogPort); if(dlogPortNum < 33 || dlogPortNum > 64) dlogPortNum = 0;
                                double dlogValue = srcGainS1D[pinIndex];
                                if(IS_SIM)
                                {
                                    dlogValue = dlogTargetS;
                                }
                                // datalog
                                bool thisPass = false;
                                DLOG_VAL(testID,
                                         srcPlusAdjPins[pinIndex],
                                         dlogValue,
                                         dlogTargetS,
                                         dlogLoLimS,
                                         dlogHiLimS,
                                         DLOG_SCALE_NONE,
                                         DLOG_UNIT_DB,
                                         commentString,
                                         3,
                                         STDF_RATIO_LINEAR);

                                // save calfactor
                                int path = srcPath;
                                int genOpt = genOptS;
                                int adj = adjActive ? 1 : 0;
                                int levelNum = 1;
                                
                                if(RFFunctions::InCalMode)
                                {
                                    //full path gain
                                    RFFactorTypeS factorTypeS = (RF_CALIBRATION_COEFFICIENT_TYPE)RFMUX_SCALAR_SOURCE_PATH_GAIN;
                                    pCalObject->Set(factorTypeS, dlogPortNum, muxMode, path, toneModeNum, levelNum, adj, genOpt, 0, freqS, &dlogValue);
                                    //delta gain from RD ref port (PME only)
                                    double calfactorRD = GetRDSrcPathGainCalfactor(dlogPortNum, srcPath, toneModeNum, genOpt, freqS);
                                    double PMEgain = dlogValue - calfactorRD; 
                                    //for Joao store genOption 2 calfactors based on PME deltaGain
                                    if (numGenOpt > 1)
                                    {
                                        double calfactorRDgen2 = GetRDSrcPathGainCalfactor(dlogPortNum, srcPath, toneModeNum, genOpt+1, freqS);
                                        double dlogValueGen2 = calfactorRDgen2 + PMEgain;
                                        pCalObject->Set(factorTypeS, dlogPortNum, muxMode, path, toneModeNum, levelNum, adj, genOpt+1, 0, freqS, &dlogValueGen2);                                        
                                    }
                                    //store PME delta gain (not used by the driver)                                   
                                    factorTypeS = (RF_CALIBRATION_COEFFICIENT_TYPE)RFMUX_SCALAR_SOURCE_PATH_DELTA_GAIN;
                                    pCalObject->Set(factorTypeS, dlogPortNum, muxMode, path, toneModeNum, levelNum, adj, genOpt, 0, freqS, &PMEgain);
                                    
                                    //take RD and PME temperature every 1Ghz
                                    if (freqS == 10.0e6 || freqS == 1.0e9 || freqS == 2.0e9 || freqS == 3.0e9 || freqS == 4.0e9 || freqS == 5.0e9 || freqS == 6.0e9 || freqS == 7.0e9 || freqS == 8.0e9 || freqS == 8.5e9)
                                    {
                                        double temperature[2]; //[RD_temp, PME_temp]
                                        temperature[0] = GetRDtemperature(dlogPort);
                                        temperature[1] = GetPMEtemperature(dlogPort);                                   
                                        factorTypeS = (RF_CALIBRATION_COEFFICIENT_TYPE)RFMUX_SCALAR_SOURCE_PATH_TEMPERATURE;
                                        pCalObject->Set(factorTypeS, dlogPortNum, muxMode, path, toneModeNum, levelNum, adj, genOpt, 0, freqS, temperature);
                                        RFMUX_TRACE_COUT << "RD temperature = " << temperature[0] << "degC. PME temperature = " << temperature[1] << endl;
                                        //add temperature to datalog in factoryMode only in engMode only:
                                        DiagRoles currRole = GetUserRole();
                                        if (FactoryMode && (currRole == UDS::ENG_DEV))
                                        {
                                            IntS refPortRD = MapPMEportToRDrefPort(dlogPortNum);
                                            int tempTestID = testID + 1001;
                                            FloatS tempTarget = 30.0;
                                            FloatS tempLL = 0.0;
                                            FloatS tempHL = 80.0;
                                            StringS dlogComment(commentString + " RDrefPort"+refPortRD.GetText()+"temperatureDegC");

                                            double dlogTempRD = temperature[0];
                                            IF_SIM dlogTempRD = tempTarget;
                                            DLOG_VAL(tempTestID,
                                                 srcPlusAdjPins[pinIndex],
                                                 dlogTempRD,
                                                 tempTarget,
                                                 tempLL,
                                                 tempHL,
                                                 DLOG_SCALE_NONE,
                                                 DLOG_UNIT_DEGREE,
                                                 dlogComment,
                                                 3,
                                                 STDF_RATIO_LINEAR);

                                            double dlogTempPME = temperature[1];
                                            IF_SIM dlogTempPME = tempTarget;
                                            tempTestID++;
                                            dlogComment = commentString + " PMEtemperatureDegC";
                                            DLOG_VAL(tempTestID,
                                                 srcPlusAdjPins[pinIndex],
                                                 dlogTempPME,
                                                 tempTarget,
                                                 tempLL,
                                                 tempHL,
                                                 DLOG_SCALE_NONE,
                                                 DLOG_UNIT_DEGREE,
                                                 dlogComment,
                                                 3,
                                                 STDF_RATIO_LINEAR);                                                 
                                        } //if (dlogTemp)         
                                    } //if (freqS == 10.0e6 || freqS == 1.0e9 || freqS ==
                                } //if(RFFunctions::InCalMode)

                                // show additional info in Factory Mode
                                if(expandDlog == true || thisPass == false)
                                {
                                    StringS dlogMessage =
                                       StringS("                                      Src Out Level      = ") + srcLevelS.GetText() + StringS(" dBm\n")
                                       + StringS("                                      Nom Path Gain      = ") + nomSrcPathGainS.GetText() + StringS(" dB\n")
                                       + StringS("                                      Exp Path Gain      = ") + expGainS.GetText() + StringS(" dB\n")
                                       + StringS("                                      Meas Path Gain     = ") + FloatS(srcGainS1D[pinIndex]).GetText() + StringS(" dBm");
                                    DLOG_MESSAGE(0, dlogMessage);
                                }

                                // collect the plot data 
                                if(    ( (selectedPath==0 && path==1) || isSelectedPath ) 
                                    && ( (selectedToneMode==0 && toneModeNum==1) || isSelectedToneMode ) 
                                    && ( (selectedRFMUXpath==0 && muxMode==1) || isSelectedMuxMode)
                                  ) 
                                {
                                    plotPathS = path;
                                    plotToneModeS = toneModeNum;//UnsignedS(toneModeS);
                                    plotGenOptS = muxMode;  //use PME muxMode instead of genOpt: genOpt isn't used in RD split mode

                                    int plotMHzNum = freqMHzNumS; if(plotMHzNum < 0) plotMHzNum = 0;

                                    // The array has 10000 possible plotMHzNum's so there will be a place for each possible frequency
                                    gplotGainS2D[0][plotMHzNum] = double(freqS);      // x-axis frequency
                                    gplotGainS2D[dlogPortNum-32][plotMHzNum] = dlogValue;           // y-axis Path Gain factor
                                    gplotGainS2D[gplotGainWidth - 2][plotMHzNum] = double(dlogLoLimS);  // y-axis Lo Limit
                                    gplotGainS2D[gplotGainWidth - 1][plotMHzNum] = double(dlogHiLimS);  // y-axis hi limit
                                }
                                
                                //----------------------
                                // Characterization Data
                                //----------------------
                                
                                // Set the Characterization Data
                                // Note: There are calls to RFMUXBase::pcsvFile->SetNextHeadingData in SourceMeasureGain to get the Generator and Raw Power readings
                                RFMUXBase::pcsvFile->SetNextHeadingData( "dlogPortNum ", dlogPortNum); 
                                RFMUXBase::pcsvFile->SetNextHeadingData( "path ", path); 
                                RFMUXBase::pcsvFile->SetNextHeadingData( "toneModeNum ", toneModeNum); 
                                RFMUXBase::pcsvFile->SetNextHeadingData( "muxMode(1=mux;2=split) ", muxMode); 
                                RFMUXBase::pcsvFile->SetNextHeadingData( "levelNum ", levelNum); 
                                RFMUXBase::pcsvFile->SetNextHeadingData( "freqNum ", freqNum);                                                                 
                                RFMUXBase::pcsvFile->SetNextHeadingData( "freqS ", freqS); 
                                RFMUXBase::pcsvFile->SetNextHeadingData( "nomPathLevelOutS ", nomPathLevelOutS); 
                                RFMUXBase::pcsvFile->SetNextHeadingData( "levelBelowNom ", levelBelowNom); 
                                RFMUXBase::pcsvFile->SetNextHeadingData( "expGenLevel ", expGenLevel );                                                                   
                                RFMUXBase::pcsvFile->SetNextHeadingData( "srcLevelS ", srcLevelS);                                                                                            
                                RFMUXBase::pcsvFile->SetNextHeadingData( "adj ", adj); 
                                RFMUXBase::pcsvFile->SetNextHeadingData( "Calfactor", dlogValue);   
                                RFMUXBase::pcsvFile->SetNextHeadingData( "dlogTargetS", dlogTargetS);                                 
                                RFMUXBase::pcsvFile->SetNextHeadingData( "dlogLoLimS", dlogLoLimS);                                 
                                RFMUXBase::pcsvFile->SetNextHeadingData( "dlogHiLimS", dlogHiLimS); 
                                RFMUXBase::pcsvFile->SetNextHeadingData( "testID", testID); 
    
                                // Write One row of Characterization Data to CSV file, Headings get written once
                                RFMUXBase::pcsvFile->WriteHeadings();
                                RFMUXBase::pcsvFile->WriteRowData();
    

                            } // for( pinIndex

                        } // end for (freqIndex
                            
                        RFMUXBase::pcsvFile->ofs << endl;
                        DLOG_MESSAGE(0, "\n");

                } // GenOpt

            } // toneModeIndex 

        } // srcPath
        RF.Terminate(srcPlusAdjPins);

    } // end for (calListIter


    //-----------------
    // PLOT
    //-----------------
        // plot shows last tested path only (RD src path + RFMUX path)
        if(RFFunctions::InCalMode)
        {
            PlotFileName = "RFCalScaSrc_P"
               + plotPathS.GetText()
               + (adjActive ? StringS("_MultiPortMode") : StringS("_SinglePortMode"))
               + "_T" + plotToneModeS.GetText()
               + "_M" + plotGenOptS.GetText();

            PlotTitle = "RFMUX Cal Sca Src Path"
               + plotPathS.GetText()
               + (adjActive ? StringS(" MultiPortMode") : StringS(" SinglePortMode"))
               + " " + plotToneModeS.GetText() + "Tone "
               + " muxMode=" + plotGenOptS.GetText();
            YLabel = "RFGain Cal Factors (dB)";
        }
        else
        {
            PlotFileName = "RFVrfScaSrc_P"
               + plotPathS.GetText()
               + (adjActive ? StringS("_MultiPortMode") : StringS("_SinglePortMode"))
               + "_T" + plotToneModeS.GetText()
               + "_M" + plotGenOptS.GetText();

            PlotTitle = "RF Vrf Sca Src Path"
               + plotPathS.GetText()
               + (adjActive ? StringS(" MultiPortMode") : StringS(" SinglePortMode"))
               + " " + plotToneModeS.GetText() + "Tone "
               + " muxMode=" + plotGenOptS.GetText();
            YLabel = "Gain Errors (dB)";
        }
        
        StringS TesterNameS = getenv("LTX_TESTER");
        plotFloatS2DArray(gplotGainS2D, gplotGainWidth, gplotGainLength, gplotGainEmptyVal,
                          PlotFileName,                             // plotFileName,
                          PlotTitle,                                // plotTitle,
                          StringS("Frequency(Hz)"),                 // XLabel,
                          YLabel,                                   // YLabel,
                          TesterNameS,                              // Series Description
                          StringS("RF_"),                           // SeriesPrefix,
                          true, 0, gplotGainSuffixS1D, enablePlot); // ShowGrid, LinesPointsStyle , SuffixArray, EnablePlot

        // Clear the plot array for the next path
        for( int iw = 0; iw < gplotGainWidth; iw++ )
        {
            for( int il = 0; il < gplotGainLength; il++ )
            {
                gplotGainS2D[iw][il] = gplotGainEmptyVal;
            }
        }


    //-------------
    // Save Calfile
    //-------------
    RFMUX_TRACE_COUT << "pCalObject->Save();" << endl;
    pCalObject->Save(false);
    
    // Close the CSV Characterization file
    RFMUXBase::pcsvFile->Close();        

    RFMUX_TRACE_COUT << "SourceCalGain(...) END " << endl;
    
    return;
} // SourceCalGain



//-------------------------------------------------------------------------------------------------
int RFMUXBase::CheckBaseCalfile(RFMUX_DIAG_TYPE type)
{
    std::stringstream baseRFpath;
    //base instrument hard coded to Reddragon for now
    std::string baseInstr = "RED_DRAGON";

    baseRFpath  << "/opt/ltx/testers/" << SYS.GetTesterName() << "/calfiles/" << baseInstr << "Calibration";

    struct stat result;

    if(stat(baseRFpath.str().c_str(), &result) != -1)
    {
        struct timespec mod_time = result.st_mtim;
        
        struct timespec cur_time;
        clock_gettime(CLOCK_REALTIME, &cur_time);
        const int secondsIn30Days = 2592000;// 60 sec * 60 min * 24 hours * 30 days

        // if Base Cal File is over a month old and running cal, alert the user with a warning
        if (type == RFMUX_DIAG_TYPE_CAL && mod_time.tv_sec < (cur_time.tv_sec - secondsIn30Days))
        {
            std::stringstream warningMsg;
            warningMsg << "Base RF System Calfile '" << baseInstr << "Calibration' is older than 30 days. Consider recalibrating " <<
            baseInstr << " for more accurate PORTEXP calfactors.";
            //UTL_ReportError(UTL_ERR_GENERIC_WARNING, warningMsg.str().c_str());
            return (1);
        }
    }
    else // base RF system calfile not found
    {
        TaskSetupPassed = false; // set setup task to fail before critical error below stops program
        std::stringstream errorMsg;
        errorMsg << "Base RF System calfile '" << baseInstr << "Calibration' not found. This calfile is required to calibrate or verify PORTEXP. "
        << "Please calibrate " << baseInstr << " first, or copy a valid calfile to the /calfiles directory and restart SMC+ to load it.";
        //UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errorMsg.str().c_str());
        return (2);
    }
    return (0);
}


FloatS2D RFMUXBase::SourceMeasureGainLoopDSAs(
    PinML        srcPins,  // Slot228_RF_<N> or Slot229_RF_<N>, or Slot228_RF_<N>+Slot228_RF_<M> ex: Slot228_RF2+Slot228_RF_4
    PinML        msrPins,
    RFToneS      rfTone,   // RF_TONE_1 or RF_TONE_2, RF_TONE_BOTH
    RFSrcPathS   srcPath,  // RF_SRC_PATH_1..19
    FloatS       srcLevel, // dBm: Source Output Level
    FloatS       srcFreq,  // Hertz
    FloatS       meterDelay,  // Before Measurement
    RFFunctions::RFFunctionsMeterS    meterType,  // RF_LB_MTR, = PowerMeter, RF_DIG = digitizer, RF_DET = Detector
    UnsignedS    meterAvgN,    // Number of Digitizer or Detector readings averaged
    RFNominalCalFactorS nomCalFac,  // RF_NOMINAL_CAL_FACTOR_NONE ...
    FloatS       expGain,   // Nominal or measured Gain Frequency at another level
    FloatS       settlingTime,
    IntS         dsa,
    FloatS       digFs, 
    UnsignedS    deciRatio,
    UnsignedS    deciNs,
    UnsignedS    powAvg,
    FloatS msrLevel, 
    FloatS DUTDSAAtten, 
    FloatS IFDSAAtten,
    FloatS VecDSAAtten,
    FloatS loOffset,
    RFFilterTypeS filterType,
    FloatS ifFltF,
    FloatS diplxF,
    UnsignedS digNs,
    FloatS digFltF,
    IntS        genOpt,
    BoolS       doDDC,
    BoolS       msrDSAcal
    )
{
    if(Trace) cout << "RFMUXBase::SourceMeasureGainLoopDSAs( srcPins = " << srcPins << "msrPins = " << msrPins <<", rfTone = " << rfTone << ", srcPath = " << srcPath 
        << ", srcLevel = " << srcLevel << ", srcFreq = " << srcFreq << ", meterDelay = " << meterDelay << ", meterType = " << meterType << ", meterAvgN = " << meterAvgN 
        << ", nomCalFac = " << nomCalFac << ", expGain = " << expGain << ", settlingTime = " << settlingTime << ", dsa = " << dsa << ", digFs = " << digFs 
        << ", deciRatio = " << deciRatio << ", deciNs = " << deciNs << ", powAvg = " << powAvg  << ", msrLevel = " << msrLevel  << ", DUTDSAAtten = " << DUTDSAAtten
        << ", IFDSAAtten = " << IFDSAAtten << ", VecDSAAtten = " << VecDSAAtten  << ", loOffset = " << loOffset  << ", filterType = " << filterType 
        << ", ifFltF = " << ifFltF  << ", diplxF = " << diplxF  << ", digNs = " << digNs  << ", digFltF = " << digFltF  << ", genOpt = " << genOpt 
        << ", doDDC = " << doDDC <<  " ) ENTER" << endl;

    int numCodes = (dsa == RF_PORTEXP_DSA) ? 64:128;
    double stepsize = (dsa == RF_PORTEXP_DSA) ? 0.5:0.25;
    FloatS2D dsaCals(srcPins.GetNumPins(), numCodes, 0.0);
    BoolM1D res;
    FloatS simWait(1e-9);
    FloatM pwrdB;
    double captureTimePerTrigger = 0;
    int loops = 1; 
    int averages = 1;
    FloatS corrFactor;
    FloatM genLevel = srcLevel;
    FloatM genFreq = srcFreq;
    if((nomCalFac | 0x00FF) & RF_NOMINAL_CAL_FACTOR_ALL_SRC) // use nominals for any of the source calfactors
    {
        genLevel = srcLevel - expGain;
    }
    RFMUX_TRACE_VAL(genLevel)
    pcsvFile->SetNextHeadingData( "genLevel", genLevel[SITE_1]);
    
    
    for (int pinIndex = 0; pinIndex < srcPins.GetNumPins(); ++pinIndex)
    {
        //Source Pin info
        PinM srcPin = srcPins[pinIndex];
        PinM msrPin; 
        if (meterType==RF_DIG || meterType==RF_LB_MTR)//Incident or pwrSensor
            msrPin = srcPin;
        else
            msrPin = msrPins[pinIndex];
            
        PinM RDRefPin = MapPMEpinToRDrefPinXseries(srcPin);
        PinM RDMsrPin = MapPMEpinToRDrefPinXseries(msrPin);
       
        RFMUX_TRACE_VAL(srcPin)
        RFMUX_TRACE_VAL(msrPin)
        RFMUX_TRACE_VAL(RDRefPin)
        
        if (meterType==RF_LB_MTR)
        {
            //-------------
            // Set Source
            //-------------
            if (rfTone == RF_TONE_1)
            {   // Tone 1
                RFMUX_TRACE_COUT << "RFDIAG.SetSource(" << srcPin << ", " << srcPath << ", " << genLevel << ", " << genFreq << ", " << -119.0 << ", " << genFreq << "); " << endl;
                RFDIAG.SetSource(srcPin, srcPath, genLevel, genFreq, -119.0, genFreq);  //set source path
            }
            else
            {   // Tone 2
                RFMUX_TRACE_COUT << "RFDIAG.SetSource(" << srcPin << ", " << srcPath << ", " << -119.0 << ", " << genFreq << ", " << genLevel << ", " << genFreq << ");" << endl;
                RFDIAG.SetSource(srcPin, srcPath, -119.0, genFreq, genLevel, genFreq);  //set source path
            }
            
            IntS startCode = 0;
            IntS endCode = 63;
            if (dsa != RF_PORTEXP_DSA)
                endCode = 127;
            
            //---------------
            //  Read Power
            //---------------
            //Loops codes and returns the Cal data 
            dsaCals[pinIndex] = RFMUXFunctions::LoopDSAsReadPowerMeter(srcPin, srcFreq, srcLevel, rfTone, startCode, endCode, dsa, meterType, meterDelay, meterAvgN, genOpt, settlingTime, RDRefPin);
            RFDIAG.SetSource(srcPin, srcPath, -119.0, genFreq, -119.0, genFreq);  //set source low
        }
        else if (meterType==RF_DIG || meterType == RF_DIG_PORT_PAIR) 
        {
            if (dsa == RF_MUXMOD_DSA_IN) // skip all but codes 0,1, 126 and 127
            {
                //-------------
                // Set Digitizer
                //-------------
                loops = 4;
                averages = 120;           
                if (meterType==RF_DIG_PORT_PAIR) 
                {
                    RFMUXFunctions::DigitizerLoopbackSetup(srcPin, msrPin, msrLevel, srcFreq, DUTDSAAtten, IFDSAAtten, 0, loOffset, filterType, 
                                                        ifFltF, diplxF, digFs, digNs, digFltF, doDDC, deciRatio, deciNs, powAvg, loops, averages, RDMsrPin);
                } else { //Incident
                    RFMUXFunctions::DigitizerIncidentSetup(srcPin, msrLevel, srcFreq, VecDSAAtten, IFDSAAtten, 0, loOffset, filterType,
                                                        ifFltF, diplxF, digFs, digNs, digFltF, doDDC, deciRatio, deciNs, powAvg);//, loops, averages);
                }
                RFMUX_TRACE_COUT << "RFDIAG.GetMaxCaptureTimePerTrigger(" << msrPin << ", " << doDDC << ", true, " << deciNs*powAvg << ", " << averages << ", " << digFs/deciRatio << ");" << endl;
                captureTimePerTrigger = RFDIAG.GetMaxCaptureTimePerTrigger(msrPin, doDDC, true, deciNs*powAvg, averages, digFs/deciRatio);
                RFMUX_TRACE_VAL(captureTimePerTrigger); 
                
                //-------------
                // Set Source
                //-------------
                if (rfTone == RF_TONE_1)
                {   // Tone 1
                    RFMUX_TRACE_COUT << "RFDIAG.SetSource(" << srcPin << ", " << srcPath << ", " << genLevel << ", " << genFreq << ", " << -119.0 << ", " << genFreq << "); " << endl;
                    RFDIAG.SetSource(srcPin, srcPath, genLevel, genFreq, -119.0, genFreq);  //set source path
                }
                else
                {   // Tone 2
                    RFMUX_TRACE_COUT << "RFDIAG.SetSource(" << srcPin << ", " << srcPath << ", " << -119.0 << ", " << genFreq << ", " << genLevel << ", " << genFreq << ");" << endl;
                    RFDIAG.SetSource(srcPin, srcPath, -119.0, genFreq, genLevel, genFreq);  //set source path
                }
            
                //-------------
                // Read Power
                //-------------
                corrFactor = 0;
                dsaCals[pinIndex] = RFMUXFunctions::LoopDSAsReadPowerDigitizer( srcPin, msrPin, srcLevel, msrLevel, rfTone, 0, 63, dsa, loops, meterType, genOpt, settlingTime, captureTimePerTrigger, corrFactor, false);
            
            } else { //RF_PORTMOD_DSA_IN, RF_PORTMOD_DSA_OUT, RF_PORTEXP_DSA
                FloatS1D partialDsaCal1(numCodes,0);
                FloatS1D partialDsaCal2(numCodes,0);
                FloatS1D partialDsaCal3(numCodes,0);
                //Codes 0-32
                loops = 33;
                averages = 4; //Low averaging for lower codes
                
                //due to some PME ports still overranging at low freqs during DSA cal , incr DSA atten on the pair port:
                if (srcFreq < 50_MHz)
                    DUTDSAAtten+=3;
                //-------------
                // Set Digitizer
                //-------------
                if (meterType==RF_DIG_PORT_PAIR) 
                {
                    RFMUXFunctions::DigitizerLoopbackSetup(srcPin, msrPin, msrLevel, srcFreq, DUTDSAAtten, IFDSAAtten, 0, loOffset, filterType, 
                                                        ifFltF, diplxF, digFs, digNs, digFltF, doDDC, deciRatio, deciNs, powAvg, loops, averages, RDMsrPin);
                } else { //Incident
                    RFMUXFunctions::DigitizerIncidentSetup(srcPin, msrLevel, srcFreq, VecDSAAtten, IFDSAAtten, 0, loOffset, filterType,
                                                        ifFltF, diplxF, digFs, digNs, digFltF, doDDC, deciRatio, deciNs, powAvg);//, loops, averages);
                }
                RFMUX_TRACE_COUT << "RFDIAG.GetMaxCaptureTimePerTrigger(" << msrPin << ", " << doDDC << ", true, " << deciNs*powAvg << ", " << averages << ", " << digFs/deciRatio << ");" << endl;
                captureTimePerTrigger = RFDIAG.GetMaxCaptureTimePerTrigger(msrPin, doDDC, true, deciNs*powAvg, averages, digFs/deciRatio);
                RFMUX_TRACE_VAL(captureTimePerTrigger); 
           
                //-------------
                // Set Source
                //-------------
                if (rfTone == RF_TONE_1)
                {   // Tone 1
                   RFMUX_TRACE_COUT << "RFDIAG.SetSource(" << srcPin << ", " << srcPath << ", " << genLevel << ", " << genFreq << ", " << -119.0 << ", " << genFreq << "); " << endl;
                    RFDIAG.SetSource(srcPin, srcPath, genLevel, genFreq, -119.0, genFreq);  //set source path
                }
                else
                {   // Tone 2
                   RFMUX_TRACE_COUT << "RFDIAG.SetSource(" << srcPin << ", " << srcPath << ", " << -119.0 << ", " << genFreq << ", " << genLevel << ", " << genFreq << ");" << endl;
                    RFDIAG.SetSource(srcPin, srcPath, -119.0, genFreq, genLevel, genFreq);  //set source path
                }
                
                //-------------
                // Read Power
                //-------------
                corrFactor = 0;
                partialDsaCal1 = RFMUXFunctions::LoopDSAsReadPowerDigitizer( srcPin, msrPin, srcLevel, msrLevel, rfTone, 0, 32, dsa, loops, meterType, genOpt, settlingTime, captureTimePerTrigger, corrFactor, msrDSAcal, RDRefPin);
                
                RFDIAG.SetSource(srcPin, srcPath, -119.0, genFreq, -119.0, genFreq);  //set source low
                
                if(dsa != RF_PORTMOD_DSA_IN)
                {
                    
                    //Codes 32-48
                    loops = 17;
                    averages = 16; //slightly increased averaging for codes between 65-96
                    msrLevel = srcLevel - (32 * stepsize);
                    
                    //-------------
                    // Set Digitizer
                    //-------------
                    if (meterType==RF_DIG_PORT_PAIR) 
                    {
                        RFMUXFunctions::DigitizerLoopbackSetup(srcPin, msrPin, msrLevel, srcFreq, DUTDSAAtten, IFDSAAtten, 0, loOffset, filterType, 
                                                            ifFltF, diplxF, digFs, digNs, digFltF, doDDC, deciRatio, deciNs, powAvg, loops, averages, RDMsrPin);
                    } else { //Incident
                        RFMUXFunctions::DigitizerIncidentSetup(srcPin, msrLevel, srcFreq, VecDSAAtten, IFDSAAtten, 0, loOffset, filterType,
                                                            ifFltF, diplxF, digFs, digNs, digFltF, doDDC, deciRatio, deciNs, powAvg);//, loops, averages);
                    }
                    RFMUX_TRACE_COUT << "RFDIAG.GetMaxCaptureTimePerTrigger(" << msrPin << ", " << doDDC << ", true, " << deciNs*powAvg << ", " << averages << ", " << digFs/deciRatio << ");" << endl;
                    captureTimePerTrigger = RFDIAG.GetMaxCaptureTimePerTrigger(msrPin, doDDC, true, deciNs*powAvg, averages, digFs/deciRatio);
                    RFMUX_TRACE_VAL(captureTimePerTrigger); 
               
                    //-------------
                    // Set Source
                    //-------------
                    if (rfTone == RF_TONE_1)
                    {   // Tone 1
                       RFMUX_TRACE_COUT << "RFDIAG.SetSource(" << srcPin << ", " << srcPath << ", " << genLevel << ", " << genFreq << ", " << -119.0 << ", " << genFreq << "); " << endl;
                        RFDIAG.SetSource(srcPin, srcPath, genLevel, genFreq, -119.0, genFreq);  //set source path
                    }
                    else
                    {   // Tone 2
                       RFMUX_TRACE_COUT << "RFDIAG.SetSource(" << srcPin << ", " << srcPath << ", " << -119.0 << ", " << genFreq << ", " << genLevel << ", " << genFreq << ");" << endl;
                        RFDIAG.SetSource(srcPin, srcPath, -119.0, genFreq, genLevel, genFreq);  //set source path
                    }
                    
                    //-------------
                    // Read Power
                    //-------------
                    corrFactor = partialDsaCal1[32];
                    
                    partialDsaCal2 = RFMUXFunctions::LoopDSAsReadPowerDigitizer( srcPin, msrPin, srcLevel, msrLevel, rfTone, 32, 48, dsa, loops, meterType, genOpt, settlingTime, captureTimePerTrigger, corrFactor, msrDSAcal, RDRefPin);
                    RFDIAG.SetSource(srcPin, srcPath, -119.0, genFreq, -119.0, genFreq);  //set source low
                    
                    //Codes 48-63
//                    loops = 16;
                    loops = numCodes-48;
                    averages = 120; //High averaging for codes 96-127 for best results
                    msrLevel = srcLevel - (48 * stepsize);

                    //-------------
                    // Set Digitizer
                    //-------------                    
                    if (meterType==RF_DIG_PORT_PAIR) 
                    {
                        RFMUXFunctions::DigitizerLoopbackSetup(srcPin, msrPin, msrLevel, srcFreq, DUTDSAAtten, IFDSAAtten, 0, loOffset, filterType, 
                                                            ifFltF, diplxF, digFs, digNs, digFltF, doDDC, deciRatio, deciNs, powAvg, loops, averages, RDMsrPin);
                    } else { //Incident
                        RFMUXFunctions::DigitizerIncidentSetup(srcPin, msrLevel, srcFreq, VecDSAAtten, IFDSAAtten, 0, loOffset, filterType,
                                                            ifFltF, diplxF, digFs, digNs, digFltF, doDDC, deciRatio, deciNs, powAvg);//, loops, averages);
                    }
                    RFMUX_TRACE_COUT << "RFDIAG.GetMaxCaptureTimePerTrigger(" << msrPin << ", " << doDDC << ", true, " << deciNs*powAvg << ", " << averages << ", " << digFs/deciRatio << ");" << endl;
                    captureTimePerTrigger = RFDIAG.GetMaxCaptureTimePerTrigger(msrPin, doDDC, true, deciNs*powAvg, averages, digFs/deciRatio);
                    RFMUX_TRACE_VAL(captureTimePerTrigger);
               
                    //-------------
                    // Set Source
                    //-------------
                    if (rfTone == RF_TONE_1)
                    {   // Tone 1
                        RFMUX_TRACE_COUT << "RFDIAG.SetSource(" << srcPin << ", " << srcPath << ", " << genLevel << ", " << genFreq << ", " << -119.0 << ", " << genFreq << "); " << endl;
                        RFDIAG.SetSource(srcPin, srcPath, genLevel, genFreq, -119.0, genFreq);  //set source path
                    }
                    else
                    {   // Tone 2
                        RFMUX_TRACE_COUT << "RFDIAG.SetSource(" << srcPin << ", " << srcPath << ", " << -119.0 << ", " << genFreq << ", " << genLevel << ", " << genFreq << ");" << endl;
                        RFDIAG.SetSource(srcPin, srcPath, -119.0, genFreq, genLevel, genFreq);  //set source path
                    }
                    
                    //-------------
                    // Read Power
                    //-------------
                    corrFactor = partialDsaCal2[48];
                    partialDsaCal3 = RFMUXFunctions::LoopDSAsReadPowerDigitizer( srcPin, msrPin, srcLevel, msrLevel, rfTone, 48, numCodes-1, dsa, loops, meterType, genOpt, settlingTime, captureTimePerTrigger, corrFactor, msrDSAcal, RDRefPin);
                }
                
                RFDIAG.SetSource(srcPin, srcPath, -119.0, genFreq, -119.0, genFreq);  //set source low
                for( int code = 0; code < numCodes; ++code)
                {
                    if( code <= 32)
                        dsaCals[pinIndex][code] = partialDsaCal1[code];
                    else if ( code > 32 && code <= 48)
                        dsaCals[pinIndex][code] = partialDsaCal2[code];
                    else
                        dsaCals[pinIndex][code] = partialDsaCal3[code];
                }
            }
        } 
        else
        {
            std::cout << "ERROR Invalid meter type: File " << __FILE__ << " Line " << __LINE__ << std::endl;
            return dsaCals; 
        }
    }//PinIndex       
    RFMUX_TRACE_COUT << "SourceMeasureGainLoopDSAs(...) END " << endl;
    return dsaCals;
}//SourceMeasureGainLoopDSAs


//-------------------------------------------------------------------------------------------------
FloatS RFMUXFunctions::getSrcPathNomGain(RFSrcPathS srcPath, FloatS freqS, RFSetupModeS rfToneSetup,  UnsignedS genOptS)
{
    FloatS nomGainS = 0;
    int pathIndex = (int)srcPath;
    int freqIndex = 0;

    if(RFMUXBase::RfmuxTrace) cout  << "getSrcPathNomGain( " << srcPath << ", " << freqS << ");" << endl;

    const int numFreqs = 13;

    // array of gains, row 0 is freqs, row 1 to 4 are path gains
    double pathGains[5][numFreqs] =
    {
        // Lowest frequency extended to 10MHz to support Ops 
  
  { 0.009999e9,0.1e9, 1.0e9,  2.0e9,  3.0e9,  4.0e9,  5.0e9,  6.0e9,  7.0e9,   8.0e9,   8.5e9,   9.0e9,  10.0e9 }, // freq
        // Updated gain tables from new bricks, 9&10GHz are unknowns, so hold with known 8.5GHz vals
        { 30.0, 41.7,  39.1,   35.6,   33.2,   29.3,   25.0,   22.6,   19.2,    14.5,     6.2,     6.2,   6.2  }, // path1
        { 18.0, 25.5,  21.3,   18.1,   16.3,   12.0,    7.9,    5.5,    3.0,    -1.2,    -8.2,    -8.2,  -8.2  }, // path2
        { 18.0, 24.5,  21.3,   18.4,   16.2,   12.7,    7.8,    5.4,    2.0,    -1.0,    -8.6,    -8.6,  -8.6  }, // path3
        { 5.0,  6.8,   3.4,    0.9,    -1.5,   -4.8,   -9.0,  -11.3,  -14.2,   -19.5,   -23.0,   -23.0,  -23.0 }, // path4
                                                                                        
/*
        // Emperical Gains from first articles
        { 30.0, 41.7,  39.1,   35.6,   33.2,   29.3,   25.0,   22.6,   17.6,   11.2,   1.2,    -10.4  }, // path1
        { 18.0, 25.5,  21.3,   18.1,   16.3,   12.0,   7.9,    5.5,    1.5,    -4.0,   -12.0,  -20.3  }, // path2
        { 18.0, 24.5,  21.3,   18.4,   16.2,  12.7,   7.8,    5.4,    1.5,    -5.0,   -13.6,  -21.9  }, // path3
        { 5.0,  6.8,   3.4,    0.9,    -1.5,   -4.8,   -9.51,  -11.3,  -14.6,  -20.4,  -28.1,  -31.7  }, // path4
*/
/* Design Gains from Functional Spec
        {          38.79, 35.00,  30.78,  26.56,  22.35,  18.13,  13.92,  9.70,   5.48,   1.27,   -2.95  }, // path1
        {          23.39, 19.93,  16.09,  12.25,  8.41,   4.56,   0.72,   -3.12,  -6.97,  -10.81, -14.65 }, // path2
        {          22.19, 18.70,  14.81,  10.93,  7.05,   3.16,   -0.72,  -4.60,  -8.48,  -12.37, -16.25 }, // path3
        {          6.79,  3.63,   -0.12,  -3.39,  -6.90,  -10.41, -13.91, -17.42, -20.93, -24.44, -27.95 }, // path4
*/
    };

    // find freqIndex that is greater than the freq of interest
    bool found = false;
    for( freqIndex = 1; freqIndex < numFreqs; freqIndex++ )
    {
        if(freqS > pathGains[0][freqIndex - 1] && freqS <= pathGains[0][freqIndex])
        {
            found = true;
            break;
        }
    }

    // Warn if freq is out of range
    if(!found)
    {
        DLOG_MESSAGE(1, "WARNING:RFMUXFunctions::getSrcPathNomGain frequency is out of range")
    }

    // calculate the gain between freqIndex and FreqIndex-1 for path
    double loFreq = pathGains[0][freqIndex - 1];
    double hiFreq = pathGains[0][freqIndex];
    double loGain = pathGains[pathIndex][freqIndex - 1];
    double hiGain = pathGains[pathIndex][freqIndex];
    double nomGain = ((freqS - loFreq) / (hiFreq - loFreq) * (hiGain - loGain)) + loGain;
    nomGain = floor(nomGain); // DLIA ACC IMPROVE - round down gain to the next integer value
    nomGainS = nomGain;

    // Nominal Gain is 5dB less for 2Tone Mode and GenOption 2 SPR179230
    if( rfToneSetup==RF_SOURCE_2TONE && genOptS > 1)
    {
        nomGainS -= 5.0;
    }

    return nomGainS;
} //getSrcPathNomGain


//-------------------------------------------------------------------------------------------------
FloatS RFMUXFunctions::getSrcPathNomLevelOut( RFSrcPathS srcPath, FloatS freqS)
{
    FloatS nomPSatS = 0;
    FloatS nomLevelOutS = 0;
    int pathIndex = (int)srcPath;
    int freqIndex = 0;

    if(RFMUXBase::RfmuxTrace) cout  << "getSrcPathNomLevelOut( " << srcPath << ", " << freqS << ");" << endl;

    // array of gains, row 0 is freqs, row 1 to 4 are path gains
    double nomPSats[5][12] =
    {
// Lowest frequency extended to 10MHz to support Ops 
//        { 0.009999e9, 1.0e9,  2.0e9,  3.0e9,  4.0e9,  5.0e9,  6.0e9,  7.0e9,  8.0e9,  9.0e9,  10.0e9 }, // freq
//        // Design PSat from Functional Spec
//        { 20.68, 19.99, 19.23, 18.47, 17.14, 16.95, 16.19, 15.43, 14.57, 13.91, 13.15 }, // path1
//        { 20.68, 19.99, 19.23, 18.47, 17.14, 16.95, 16.19, 15.12, 11.97,  8.81,  5.65 }, // path2
//        { 20.68, 19.99, 19.23, 18.47, 17.14, 16.95, 16.19, 13.65, 10.45,  7.25,  4.05 }, // path3
//        { 20.32, 17.78, 14.95, 12.13,  9.30,  6.48,  3.65,  0.83, -2.00, -4.83, -7.65 }, // path4
        { 0.009999e9, 0.1e9, 1.0e9,  2.0e9,  3.0e9,  4.0e9,  5.0e9,  6.0e9,  7.0e9,  8.0e9,  9.0e9,  10.0e9 }, // freq
        // TBD portmux PSat : for now back off 10dB at 10MHz due to poor src vrf perf at very low freqs spr190401
        { 10.68, 20.68, 19.99, 19.23, 18.47, 17.14, 16.95, 16.19, 15.43, 14.57, 13.91, 13.15 }, // path1
        { 10.68, 20.68, 19.99, 19.23, 18.47, 17.14, 16.95, 16.19, 15.12, 11.97,  8.81,  5.65 }, // path2
        { 10.68, 20.68, 19.99, 19.23, 18.47, 17.14, 16.95, 16.19, 13.65, 10.45,  7.25,  4.05 }, // path3
        { 10.32, 20.32, 17.78, 14.95, 12.13,  9.30,  6.48,  3.65,  0.83, -2.00, -4.83, -7.65 }, // path4

    };

    // find freqIndex that is greater than the freq of interest
    bool found = false;
    for( freqIndex = 1; freqIndex < 12; freqIndex++ )
    {
        if(freqS > nomPSats[0][freqIndex - 1] && freqS <= nomPSats[0][freqIndex])
        {
            found = true;
            break;
        }
    }

    // Warn if freq is out of range
    if(!found)
    {
        DLOG_MESSAGE(1, "WARNING: getSrcPathNomLevelOut frequency is out of range")
    }

    // calculate the gain between freqIndex and FreqIndex-1 for path
    double loFreq = nomPSats[0][freqIndex - 1];
    double hiFreq = nomPSats[0][freqIndex];
    double loPSat = nomPSats[pathIndex][freqIndex - 1];
    double hiPSat = nomPSats[pathIndex][freqIndex];
    double nomPSat = ((freqS - loFreq) / (hiFreq - loFreq) * (hiPSat - loPSat)) + loPSat;
    nomPSat = floor( nomPSat); // DLIA ACC IMPROVE - round down to integer
    nomPSatS = nomPSat;

    nomLevelOutS =  nomPSatS - 10.0; // 10dB lower than PSat - Cal Path Gain Absolute at this level

    if (freqS<600e6)
        nomLevelOutS -= 5.0;  //Backoff lower freqs, Psat or gains are wrong

    return nomLevelOutS;
} // getSrcPathNomLevelOut


//-------------------------------------------------------------------------------------------------
void RFMUXFunctions::getCalSrcPathInOutLevels( /*in args*/ RFSrcPathS calPathS, FloatS freqS, RFSetupModeS toneModeS,  UnsignedS genOptS, FloatS levelBelowNomS,
                           /*return args*/ FloatS& calPathExpGainS, FloatS& calPathGenLevelInS, FloatS& calPathSrcLevelOutS)
{
    // determine gen level and output used to calibrate Path Gain

    // Psat - 10dBm level
    FloatS nomPathLevelOutS = getSrcPathNomLevelOut(calPathS, freqS); // Psat-10dBm 
    RFMUX_TRACE_VAL(nomPathLevelOutS)

    // Cal Out level based on levelBelowNom
    calPathSrcLevelOutS = nomPathLevelOutS - levelBelowNomS;
    RFMUX_TRACE_VAL(levelBelowNomS)
    RFMUX_TRACE_VAL(calPathSrcLevelOutS)

    calPathExpGainS =RFMUXFunctions::getSrcPathNomGain(calPathS, freqS, toneModeS, genOptS); 
    RFMUX_TRACE_VAL(calPathExpGainS)

    // Cal Gen Level
    calPathGenLevelInS = calPathSrcLevelOutS - calPathExpGainS;
    RFMUX_TRACE_VAL(calPathGenLevelInS)

    // Keep Cal Gen Level to +15dBm or less
    if( calPathGenLevelInS > MAX_GEN_LEVEL-3.0) // 18.0 -3.0 = +15.0
    {
        // reduce the source level by the amount the generator would be over +15dBm
        calPathGenLevelInS = +15.0;
        calPathSrcLevelOutS = calPathGenLevelInS + calPathExpGainS;
    }
    RFMUX_TRACE_VAL(calPathSrcLevelOutS)
    RFMUX_TRACE_VAL(calPathGenLevelInS)

    return;

} // getSrcPathGenLevel


//-------------------------------------------------------------------------------------------------
RFSrcPathS RFMUXFunctions::getDSASrcPath( int dsa)
{
    RFSrcPathS srcPath = RF_SRC_PATH_1;
    switch( dsa) // RF_MUXMOD_DSA_IN, RF_MUXMOD_DSA_OUT, RF_PORTMOD_DSA_IN or RF_PORTMOD_DSA_OUT
    {
    case RF_MUXMOD_DSA_IN:
        srcPath = RF_SRC_PATH_1;
        break;
    case RF_MUXMOD_DSA_OUT:
        srcPath = RF_SRC_PATH_3;
        break;
    case RF_PORTMOD_DSA_IN:
        srcPath = RF_SRC_PATH_2; //CV: was PATH_4 using DIG_PORT_PAIR; JPK: was PATH_1
        break;
    case RF_PORTMOD_DSA_OUT:
        srcPath = RF_SRC_PATH_1;
        break;
    case RF_PORTEXP_DSA:
        srcPath = RF_SRC_PATH_1;
        break;
    default:
        srcPath = RF_SRC_PATH_1;
        break;
    }
    return srcPath;
} // getDSASrcPath

//-------------------------------------------------------------------------------------------------
FloatS RFMUXFunctions::getMsrIncidentPathNomGain( RFRcvPathS msrPath, FloatS freqS)
{
    FloatS incNomGainS = 0.0;
    int pathIndex = (int)( msrPath - RF_RCV_PATH_6) + 1;
    int freqIndex = 0;

    // array of gains, row 0 is freqs, row 1 and 2 are incident recieve path gains
    // #define _PATH_6_ RF_RCV_PATH_6 /* INCIDENT, Port LNA = TERM, RF LNA =  ON, Reflect Path Gain   */
    // #define _PATH_7_ RF_RCV_PATH_7 /* INCIDENT, Port LNA = TERM, RF LNA = OFF, Reflect Path Bypass */
    double pathGains[5][11] =
    {
// Lowest frequency extended to 10MHz to support Ops 
//        { 0.1e9, 1.0e9, 2.0e9,  3.0e9,  4.0e9,  5.0e9,  6.0e9,  7.0e9,  8.0e9,  9.0e9,  10.0e9 }, // freq
        { 0.009999e9, 1.0e9, 2.0e9,  3.0e9,  4.0e9,  5.0e9,  6.0e9,  7.0e9,  8.0e9,  9.0e9,  10.0e9 }, // freq
        // Functional Spec Gains 
        { 34.0,  32.0,  30.4,   28.7,   27.0,   25.4,   23.7,   22.1,   20.4,   18.8,   17.1   }, // ReflectPathGain
        { 17.0,  15.7,  14.4,   13.1,   11.7,   10.4,    9.1,    7.8,    6.5,    5.1,    3.8   }, // ReflectPathBypass 
    };

    // find freqIndex that is greater than the freq of interest
    bool found = false;
    for( freqIndex = 1; freqIndex < 11; freqIndex++ )
    {
        if(freqS > pathGains[0][freqIndex - 1] && freqS <= pathGains[0][freqIndex])
        {
            found = true;
            break;
        }
    }

    // Warn if freq is out of range
    if(!found)
    {
        DLOG_MESSAGE(1, "WARNING: getMsrIncidentPathNomGain frequency is out of range")
    }

    // calculate the gain between freqIndex and FreqIndex-1 for path
    double loFreq = pathGains[0][freqIndex - 1];
    double hiFreq = pathGains[0][freqIndex];
    double loGain = pathGains[pathIndex][freqIndex - 1];
    double hiGain = pathGains[pathIndex][freqIndex];
    incNomGainS = ((freqS - loFreq) / (hiFreq - loFreq) * (hiGain - loGain)) + loGain;
    
    return incNomGainS;
} // getMsrPathIncidentNomGain

FloatS RFMUXFunctions::getMsrPathNomGain( RFRcvPathS msrPath, FloatS freqS)
{
    FloatS incNomGainS = 0.0;
    int pathIndex = (int)( msrPath) ;
    int freqIndex = 0;
    const int numPaths = 4;
 
    const int numFreqs = 18;
 
    if(pathIndex > numPaths)
    {
        std::cout<<"getMsrPathNomGain::ERROR->Invalid measure path!"<<std::endl;
        return(0.0);
    }
    
    double pathGains[numPaths+1][numFreqs] =
    {

//OBSERVED DATA                                                                                                 
        { 0.009999e9, 0.025e9, 0.05e9, 0.1e9, 0.2e9, 0.4e9, 0.5999e9, 0.60e9, 1.0e9,  2.0e9,  3.0e9,  4.0e9,  5.0e9,  6.0e9,  7.0e9, 8.0e9, 9.0e9,  10.0e9  }, // freq 
                                                                                                                                                                                                      
//        {       30.0,   44.0,     43.5,   56.7,  53.8,   50.9,   50.5,   48.1,   45.8,   45.4,   41.5,  39.3,  37.3,    35.5  }, // path1 Scalar1
        {       37.4,   44.9,   47.9,   49.8,  50.3,  49.5,   48.9,   56.7,   53.8,   50.9,   50.5,   48.1,   45.8,   45.4,   41.5,  39.3,  37.3,    35.5  }, // path1 Scalar1
        {       25.2,   31.6,   32.6,   33.2,  32.7,  31.3,   31.2,   39.0,   37.0,   34.0,   33.0,   31.0,   29.5,   28.5,   25.5,  23.5,  21.5,    19.5  }, // path2 Scalar2
        {       24.8,   30.4,   31.8,   33.1,  33.6,  31.5,   31.0,   40.0,   38.0,   35.0,   34.0,   32.0,   30.5,   29.5,   26.5,  24.5,  22.5,    20.5  }, // path3 Scalar3
        {       13.0,   18.2,   17.7,   16.6,  14.7,  13.5,   13.6,   21.5,   18.8,   16.7,   15.8,   14.5,   12.8,   11.5,    9.2,   8.6,   7.4,     6.5  }, // path4 Scalar4
//        {       17.5,   28.0,     26.5,   39.0,  37.0,   34.0,   33.0,   31.0,   29.5,   28.5,   25.5,  23.5,  21.5,    19.5  }, // path2 Scalar2
//        {       17.5,   28.8,     26.0,   40.0,  38.0,   35.0,   34.0,   32.0,   30.5,   29.5,   26.5,  24.5,  22.5,    20.5  }, // path3 Scalar3
//      {       27.0,   27.0,     27.0,   27.0,  25.0,   23.0,   22.0,   20.0,   19.0,   18.0,   16.0,  15.0,  13.0,    12.0  } // path4 Scalar4
//        {        6.0,   11.0,      8.5,   21.5,  18.8,   16.7,   15.8,   14.5,   12.8,   11.5,    9.2,   8.6,   7.4,     6.5  }, // path4 Scalar4

        //{ 59.0,  57.0,  55.0,   53.0,   51.0,   49.0,    47.0,   45.0,   43.0,   41.0,   39.0  },
        //{ 43.0,  41.0,  39.0,   37.0,   36.0,   34.0,    32.0,   31.0,   29.0,   27.0,   25.0  },  
        //{ 43.0,  41.0,  39.0,   37.0,   36.0,   34.0,    32.0,   31.0,   29.0,   27.0,   25.0  },  
        //{ 27.0,  25.0,  23.0,   22.0,   20.0,   19.0,    18.0,   16.0,   15.0,   13.0,   12.0  } 
    };

    // find freqIndex that is greater than the freq of interest
    bool found = false;
    for( freqIndex = 1; freqIndex < numFreqs; freqIndex++ )
    {
        if(freqS > pathGains[0][freqIndex - 1] && freqS <= pathGains[0][freqIndex])
        {
            found = true;
            break;
        }
    }

    // Warn if freq is out of range
    if(!found)
    {
        DLOG_MESSAGE(1, "WARNING: getMsrPathNomGain frequency is out of range")
    }

    // calculate the gain between freqIndex and FreqIndex-1 for path
    double loFreq = pathGains[0][freqIndex - 1];
    double hiFreq = pathGains[0][freqIndex];
    double loGain = pathGains[pathIndex][freqIndex - 1];
    double hiGain = pathGains[pathIndex][freqIndex];
    incNomGainS = ((freqS - loFreq) / (hiFreq - loFreq) * (hiGain - loGain)) + loGain;
    
    incNomGainS += 4.0; //+4.0 due to hotter than nominal bricks
    
    return incNomGainS;
} // getMsrPathNomGain




//-------------------------------------------------------------------------------------------------
// Note: There are no callers to this function
FloatS1D RFMUXFunctions::getSrcPathLevels(RFSrcPathS srcPath)
{
    FloatS1D nomLevelsS;
    int pathIndex = ((int)srcPath) - 1;

    // path levels
    FloatS1D path1Levels(1, 10.0);
    FloatS1D path2Levels(1,  5.0);
    FloatS1D path3Levels(1,  4.0);
    FloatS1D path4Levels(1, -7.0);

    // array of path levels
    FloatS1D  levels[4];
    levels[0] = path1Levels;
    levels[1] = path2Levels;
    levels[2] = path3Levels;
    levels[3] = path4Levels;

    nomLevelsS = levels[pathIndex];

    return nomLevelsS;
} // getSrcPathLevels

// MK TBD: is this one needed for RFMUX?
//-------------------------------------------------------------------------------------------------
BoolS  RFMUXFunctions::ZeroDSADeltaCalfactors()
{
    cout << "RFMUXFunctions::ZeroDeltaCalfactors() --- ENTER" << endl;

    RFFactorTypeS factorTypeS = (RF_CALIBRATION_COEFFICIENT_TYPE)RFMUX_SCALAR_SOURCE_DELTA_RF_DSA_GAIN;
    double dsaCalFactors[64];

    for( int port = 33; port <= 64; port++ ) 
    {
                int maxsize = 64;
                for( int code = 0; code < maxsize; code++ )
                {
                        dsaCalFactors[code] = -0.5 * code;                    
                }
                pCalObject->Set(factorTypeS, port, 1, 0, 0, 0, 0, 0, 0, 600e6, dsaCalFactors); //PME muxMode
                pCalObject->Set(factorTypeS, port, 2, 0, 0, 0, 0, 0, 0, 600e6, dsaCalFactors); //PME splitMode                    
    }
    pCalObject->Save(false);

    if(RFMUXBase::RfmuxTrace) cout << "RFMUXFunctions::ZeroDeltaCalfactors() --- END" << endl;

    return true;
} // ZeroDeltaCalfactors

FloatS1D RFMUXFunctions::LoopDSAsReadPowerMeter( PinM srcPin, FloatS srcFreq,FloatS srcLevel, RFToneS rfTone, IntS startCode, IntS endCode, UnsignedS dsa, RFFunctionsMeterS meterType, FloatS meterDelay, UnsignedS meterAvgN, IntS genOpt, FloatS settlingTime, PinM RDRefPin)
{
    FloatS1D dsaCals(64, -99);
    FloatS dsaStep = 0.5;
    if (dsa != RF_PORTEXP_DSA)
    {
        dsaStep = 0.25;
        dsaCals.Resize(128, -99);
    }
    FloatS refPower; 
    if (meterType != RF_LB_MTR){
        std::cout << "ERROR Invalid meter type: File " << __FILE__ << " Line " << __LINE__ << std::endl;
        return dsaCals;        
    }      
    for( int code = startCode; code <= endCode; code++ )
    {
       RFMUX_TRACE_COUT << "code=" << code << endl;
        if (dsa == RF_MUXMOD_DSA_IN && code != 0 && code != 1 && code != 126 && code != 127) // skip all but codes 0,1, 126 and 127
        {
               RFMUX_TRACE_COUT << "Skipping Mux In DSA code " << code << endl;
                continue;
        }
        if (dsa == RF_PORTMOD_DSA_IN && code >= 66) // only calibrate codes 0-65
        {
               RFMUX_TRACE_COUT << "Skipping Port In DSA code " << code << endl;
                continue;
        }
        RFMUXFunctions::SetModuleDSAs(srcPin, code, dsa, rfTone, genOpt, RDRefPin);
  
        TIME.Wait(settlingTime); //For DSas to settle
    
        //-----------
        // Read Power
        //-----------
        FloatM powerM(-99.9);
        FloatM powerSumM(0.0);
        FloatM simM (srcLevel - code*dsaStep);
        if(!IS_SIM) 
        {
            // Read multiple times and average
            for( int a = 0; a < meterAvgN; a++ )
            {   
               RFMUX_TRACE_COUT << "TIME.Wait( " << meterDelay << ");" << endl;
                TIME.Wait(meterDelay);
                FloatM msrLvlM(srcLevel - code*dsaStep);
               RFMUX_TRACE_COUT << "RFDIAG.MeasureAutoCalLoadBoardPower( " << srcPin << ", " << msrLvlM << ", " << srcFreq << ", " << powerM << ", " << simM << ");" << endl;
                RFDIAG.MeasureAutoCalLoadBoardPower(srcPin, msrLvlM, srcFreq, powerM, simM); //use autocal power meter  
                powerSumM += powerM;                    
            }
            if (code == startCode)
                refPower = powerSumM[SITE_1] / (double)meterAvgN;
            
            dsaCals[code] = (powerSumM[SITE_1] / (double)meterAvgN) - refPower;   
        } else {
            dsaCals[code] = simM[SITE_1];
        } //if else SIM
    }
    return dsaCals;
}


//-------------------------------------------------------------------------------------------------
void RFMUXFunctions::DigitizerLoopbackSetup(   PinML srcPins, PinML msrPins, FloatS msrLevel, FloatS srcFreq, FloatS DUTDSAAtten, FloatS IFDSAAtten, int code, FloatS loOffset, RFFilterTypeS filterType ,  FloatS ifFltF,  FloatS diplxF, FloatS digFs, UnsignedS digNs, FloatS digFltF, BoolS doDDC, UnsignedS deciRatio, UnsignedS deciNs, UnsignedS powAvg, IntS loops, IntS averages, PinM msrPinRD)
{
    // Save Settings for use in ReadPower
    RFMUXFunctions::gLoOffset = loOffset; 
    RFMUXFunctions::gFilterType = filterType;  
    RFMUXFunctions::gIfFltF = ifFltF;  
    RFMUXFunctions::gDiplxF = diplxF; 
    RFMUXFunctions::gDoDDC = doDDC; 
    RFMUXFunctions::gDeciRatio = deciRatio; 
    RFMUXFunctions::gDeciNs = deciNs;
    RFMUXFunctions::gDigFs = digFs;
    RFMUXFunctions::gDigNs = digNs; 
    RFMUXFunctions::gDigFltF = digFltF;
    RFMUXFunctions::gPowAvg = powAvg;
    
    PinM msrPin = msrPins[0];

    // Measure    
    RFMUX_TRACE_COUT << "RFDIAG.SetMeasureUser( " << msrPin << ", RF_RCV_PATH_4" ", RF_SCALAR" ", " << msrLevel << "," <<  srcFreq << ", " << loOffset << ", " << filterType << ", " << ifFltF << ", " << diplxF << ")" << endl;       
    RFDIAG.SetMeasureUser(msrPin, RF_RCV_PATH_4, RF_SCALAR, msrLevel, srcFreq, loOffset, filterType, ifFltF, diplxF);
 
    // Digitizer   
    FloatS DigFF = 0.0;
    IntS toneBin = 0;
    if( doDDC)
    {
        DigFF = (digFs/deciRatio)/(deciNs*powAvg);
        // DigFF.Print();powAvg.Print();
        toneBin = 0;
    }
    else
    {
        DigFF = digFs/digNs;
        toneBin = RFMUXFunctions::BinNumberReal(MATH.Abs(loOffset), digFs, digNs); //(double) MATH.Round(MATH.Abs(loOffset)/DigFF);
    }

    if(averages == 0)
    {
        averages = floor(pow(10.0, ((double)code*0.5)/10.0)/8);
        if(averages>512)averages = 512;
        if(averages<1)averages = 1;
    }

    RFMUX_TRACE_COUT << "DigitizerLoopbackSetup UTP averages = " << averages << " at level = " << msrLevel << " at " << srcFreq << "Hz" ;
    
    if( doDDC)
    {
        // DDC
        FloatM CarrierM = loOffset;
        FloatM FrequencyM = loOffset;
        RFMUX_TRACE_COUT << "RF.SetDigitizer( " << msrPin << ", " << digFs << ", " << deciRatio << ", " << deciNs*powAvg << ",  DSP_FILTER_BYPASS, DSP_CONVERTER_HIGH_SPEED, RF_HIGH_PRECISION" ", " << averages << ", RF_AVERAGE_UTP, " << loops << ", " << CarrierM << ", RF_LO_FREQUENCY, " << FrequencyM << ", false,  false)" << endl;
        RF.SetDigitizer( msrPin, 
                         digFs, 
                         deciRatio, 
                         deciNs*powAvg, 
                         DSP_FILTER_BYPASS, 
                         DSP_CONVERTER_HIGH_SPEED, 
                         RF_HIGH_PRECISION, 
                         averages, 
                         RF_AVERAGE_UTP, 
                         loops,
                         CarrierM, 
                         RF_IF_FREQUENCY, 
                         0.0,
                         false,
                         false );

    }
    else
    {
        // Non-DDC        
        RFMUX_TRACE_COUT << "RF.SetDigitizer( " << msrPin << ", " << digFs << ", " << digNs*powAvg << ", " << digFltF << ", RF_HIGH_PRECISION, " << averages << ", RF_AVERAGE_UTP, " << loops << ", false);" << endl;
        RF.SetDigitizer(msrPin, digFs, digNs*powAvg, digFltF, RF_HIGH_PRECISION, averages, RF_AVERAGE_UTP, loops, false);
    }
    
    // Prepare 
    RFMUX_TRACE_COUT << "RF.Prepare();" << endl;
    RF.Prepare();
    
    RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
    RF_BRICK brickNum = RFDIAG.GetBrick(msrPin);
    RF_MODULE portModuleNum = RFDIAG.GetPortModule(msrPin);

    RF_PORT_FILTER ifFilter = RF_RD_FILTER_LP_1000MHZ;  
   
    RFMUX_TRACE_COUT << "RFDIAG.SetPortRcvIF( " << brickNum << ", " << portModuleNum << ", RF_PORT_DIPLEXER_400MHZ, " << IFDSAAtten << ", " << ifFilter << ");" << endl;          
    RFDIAG.SetPortRcvIF(brickNum, portModuleNum, RF_PORT_DIPLEXER_400MHZ, IFDSAAtten, ifFilter);
    
    // Measure RF DSA - DUT DSA  
    FloatM1D dsaValue(1, (double)DUTDSAAtten); 
    RFMUX_TRACE_COUT << "RFDIAG.SetPortOutputDSA( " << msrPin << ", " << dsaValue << ");" << endl;
    if (msrPinRD!=UTL_VOID)
        RFDIAG.SetPortOutputDSA( msrPinRD, dsaValue);
        
    RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX);

} // DigitizerLoopbackSetup


FloatS1D RFMUXFunctions::LoopDSAsReadPowerDigitizer( PinM srcPin, PinM msrPin, FloatS srcLevel,FloatS msrLevel,RFToneS rfTone, IntS startCode,IntS endCode, UnsignedS dsa, IntS loops, RFFunctionsMeterS meterType, IntS genOpt, FloatS settlingTime, FloatS captureTimePerTrigger, FloatS corrFactor, BoolS msrDSAcal, PinM RDRefPin)
{
    FloatS1D dsaCals(128, -99); //Will return a FloatS1D with default 128 size and value of -99. Only codes which are calibrated are modified.
    unsigned numTriggersExp(1); 
    unsigned numTriggersSent(0);
    BoolM1D res;
    FloatS pwrdB;
    if (meterType != RF_DIG && meterType != RF_DIG_PORT_PAIR){
        std::cout << "ERROR Invalid meter type: File " << __FILE__ << " Line " << __LINE__ << std::endl;
        return dsaCals;        
    }   
        
    for( int code = startCode; code <= endCode; code++ )
    {
        RFMUX_TRACE_COUT << "code=" << code << endl;
        if (dsa == RF_MUXMOD_DSA_IN && code != 0 && code != 1 && code != 126 && code != 127) // skip all but codes 0,1, 126 and 127
        {
                RFMUX_TRACE_COUT << "Skipping Mux In DSA code " << code << endl;
                continue;
        }
        if (dsa == RF_PORTMOD_DSA_IN && code >= 66) // only calibrate codes 0-65
        {
                RFMUX_TRACE_COUT << "Skipping Port In DSA code " << code << endl;
                continue;
        }
        
        PinM DSApin = srcPin;
//        PinM RDRefPin = MapPMEpinToRDrefPinXseries(DSApin);
//        PinM RDRefPin = "Slot228_RF_25";
        if(msrDSAcal)
            DSApin = msrPin;
        RFMUXFunctions::SetModuleDSAs(DSApin, code, dsa, rfTone, genOpt, RDRefPin);
        
        
        TIME.Wait(settlingTime); //For DSas to settle
    
        //-----------
        // Read Power
        //-----------
        FloatS sim (srcLevel - code*0.5);
        if(!IS_SIM)
        {
            //StartMeasure sends 1st trigger. Subsequent triggers by RFDIAG.GenerateTrigger
            if (code == startCode) {
                RFMUX_TRACE_COUT << "RF.StartMeasure(" << msrPin << "); " << endl;
                RF.StartMeasure( msrPin);
            } else {
                RFMUX_TRACE_COUT << "\tRFDIAG.GenerateTrigger( " << msrPin << ");" << endl;
                RFDIAG.GenerateTrigger(msrPin);
            }
            ++numTriggersSent;
            RFMUX_TRACE_COUT << "\tRFDIAG.CaptureStatus( " << msrPin << ", "<< numTriggersSent << ", "<<numTriggersExp << ", "<< captureTimePerTrigger << ");" << endl;
            res = RFDIAG.CaptureStatus(msrPin, numTriggersSent, numTriggersExp, captureTimePerTrigger);
            if(res.AnyEqual(false)) 
            {
               cout << " Error! RFMUXFunctions::LoopDSAsReadPowerDigitizer(): Capture not started or not done yet for trigger number " << numTriggersSent <<endl;
            }
            else
            {
                //check overrange flag
                BoolM overRangeFlag;
                RF.ReadDigitizerOverrangeFlag( msrPin, overRangeFlag);
                if (overRangeFlag[SITE_1])
                {            
                    std::cout << "RFMUXFunctions::LoopDSAsReadPowerDigitizer():**OVERRANGE Detected: File " << __FILE__ << " Line " << __LINE__ << std::endl;
        
                    /* TODO : put back in once RedDragon <600MHz issues resolved
                    std::cout << "**OVERRANGE Detected: File " << __FILE__ << " Line " << __LINE__ << std::endl;
                    FloatM1D junk (1, 0.0);
                    return(junk);
                    */
                }                
            }
        } else {
            dsaCals[code] = sim;
        } //if else SIM
    }//code 0-endCode
    
    RFMUX_TRACE_COUT << "RF.ReadTimeDomain( " << msrPin << ", RF_DATA_RAW, timeDomain, UTL_VOID);" << endl;
    FloatM1D timeDomain;
    RF.ReadTimeDomain( msrPin, RF_DATA_RAW, timeDomain, UTL_VOID);
    int numSamples = timeDomain.GetSize()/loops;
    RFMUX_TRACE_VAL(timeDomain);
    RFMUX_TRACE_VAL(numSamples);
    pwrdB = 0;
    FloatS pwrdB0 = 0;
    
    //Loops and the codes calibrated should be the same. Loops may not equal number of codes swept due to skipping codes for certain DSAs.
    for( int code = startCode, iter = 0; code <= endCode, iter < loops; code++ ) 
    {
        if (dsa == RF_MUXMOD_DSA_IN) // skip all but codes 0,1, 126 and 127
        {
            if( code != 0 && code != 1 && code != 126 && code != 127)
            {
                continue;
            }
        }
        if (dsa == RF_PORTMOD_DSA_IN) // only calibrate codes 0-65
        {
            if( code > 65)
            {
                continue;
            }
        }
        
        FloatM1D cpfft = MATH.ComplexPowerFFT(timeDomain.Slice(iter*numSamples,((iter+1)*numSamples)-1));      
        FloatM1D spectrum = 10.0*MATH.Log(cpfft*10 + 1.0e-15);
        int bin = 0;    
        pwrdB = spectrum[SITE_1][bin];

        if (code == startCode) { pwrdB0 = pwrdB - corrFactor;}
        //std::cout << "corrFactor: " << corrFactor << "\tpwrdB0: " << pwrdB0 << std::endl;
        dsaCals[code] =  pwrdB - pwrdB0;
        RFMUX_TRACE_COUT << "Code: " << code << "  Initial Src Lvl = " << srcLevel << "  Expected level = " << srcLevel - (code*0.25)<< "  pwrdB =  " << pwrdB << "  Error = " << pwrdB - (srcLevel - (code*0.25)) << endl;
        ++iter;
    }
    return dsaCals;
}

//--------------------------------------------------------------------------------------------------------
void RFMUXFunctions::SetModuleDSAs(PinM srcPin, IntS code, IntS dsa, RFToneS rfTone, IntS genOpt, PinM RDRefPin)
{
    RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
    
//    UnsignedS portModulePortNum = (UnsignedS) RFDIAG.GetPortModuleOutPort(srcPin);
//    UnsignedS portModulePortNum = RFDIAG.GetPortModuleOutPort( "Slot228_RF_25");
    RF_BRICK brickNum = RFDIAG.GetBrick( srcPin);
    RF_MODULE portModuleNum = RFDIAG.GetPortModule( srcPin);
    RF_MODULE muxModuleNum = RFDIAG.GetMuxModule( srcPin);
    
    RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX);
    
    int rfport = GetChanFromPinM(srcPin);
    RFMUX_TRACE_VAL(brickNum)
    RFMUX_TRACE_VAL(portModuleNum)
    if(genOpt!=UTL_VOID) // UTL_VOID for raven
    {
        // reddragon
        if( genOpt==2 && rfTone == RF_TONE_1)
            muxModuleNum = RF_MODULE_2;
        else
            muxModuleNum = RF_MODULE_1;
        RFMUX_TRACE_VAL(muxModuleNum)
    } 
    
    RFPortSrcModeS portSrcMode = RF_PORT_SRC_MODE_A;
    switch( dsa )
        {
            case RF_PORTEXP_DSA:
                // Set Mux Output DSA
                RFMUX_TRACE_COUT << "RFDIAG.SetMuxOutputDSA ( " << brickNum << ", " << muxModuleNum << ", " << rfport << ", " << code*0.5 << "); " << endl;
                RFDIAG.SetMuxOutputDSA( brickNum, muxModuleNum, rfport, code*0.5);            
                break;
            case RF_MUXMOD_DSA_IN:
                // Set Mux Input DSA
                if(rfTone == RF_TONE_1)
                {
                   RFMUX_TRACE_COUT << "RFDIAG.SetMuxInputDSA( " << brickNum << ", " << muxModuleNum << ", RF_MUX_INPUT_A, " << code*0.25 << ");" << endl;
                    RFDIAG.SetMuxInputDSA( brickNum, muxModuleNum, RF_MUX_INPUT_A, code*0.25);
                }
                else
                {
                   RFMUX_TRACE_COUT << "RFDIAG.SetMuxInputDSA( " << brickNum << ", " << muxModuleNum << ", RF_MUX_INPUT_B, " << code*0.25 << ");" << endl;
                    RFDIAG.SetMuxInputDSA( brickNum, muxModuleNum, RF_MUX_INPUT_B, code*0.25);
                }               
                break;
            case RF_MUXMOD_DSA_OUT:
                 // Set Mux Output DSA
                RFMUX_TRACE_COUT << "RFDIAG.SetMuxOutputDSA( " << brickNum << ", " << muxModuleNum << ", RF_MUX_INPUT_A, " << code*0.25 << ");" << endl;
                RFDIAG.SetMuxOutputDSA( brickNum, muxModuleNum, RF_MUX_INPUT_A, code*0.25);
                break;
            case RF_PORTMOD_DSA_IN:
                // Port Module Source Input Mode 
                if( muxModuleNum==2)
                    portSrcMode = RF_PORT_SRC_MODE_B;    
                // Set Port Input DSA
                RFMUX_TRACE_COUT << "RFDIAG.SetPortSrcInputDSA ( " << brickNum << ", " << portModuleNum << ", "  << portSrcMode << ", " << code*0.25 << " ); " << endl;
                RFDIAG.SetPortSrcInputDSA (brickNum, portModuleNum, portSrcMode, code*0.25); //inputPort=RF_PORT_SRC_MODE_A or RF_PORT_SRC_MODE_B
                break;
            case RF_PORTMOD_DSA_OUT:
                // Set Port Output DSA
                RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
//                RFMUX_TRACE_COUT << "RFDIAG.SetPortSrcOutputDSA ( " << brickNum << ", " << portModuleNum << ", " << portModulePortNum << ", " << code*0.25 << "); " << endl;
//                RFDIAG.SetPortSrcOutputDSA (brickNum, portModuleNum, portModulePortNum, code*0.25); 
                if(RDRefPin != UTL_VOID)
                    RFDIAG.SetPortOutputDSA(RDRefPin, UnsignedM1D(1, code));
                break;
            default:
                break;
        }
    RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX);
}

//--------------------------------------------------------------------------------------------------------
IntS RFMUXFunctions::BinNumberReal(const FloatS& signal_freq, const FloatS& sample_rate, const UnsignedS& num_samples)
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

//--------------------------------------------------------------------------------------------------------
int RFMUXFunctions::GetChanFromPinM( const PinM  &pinm )
{
    int chan = 0;

    // determine channel
    const utl_IPinML &ipins =UTL_GetInternalPinML( pinm );
    utl_IPinMLIter ipinsIter = ipins.Begin();
    if( !ipinsIter.End() )
    {
        chan = (*ipinsIter).GetBoardChannel();
    }

    return( chan );
} // GetChanFromPinM

//-------------------------------------------------------------------------------------------------
// Prerequisites:
// 1) Initialize
// 2) LoadboardOpen
// Calibrates Delta DSA from code 0
// NOTE: Calfactor keys must be the same as specified in the rfmux CalObject
void RFMUXBase::SourceCalDeltaGainLoopDSAs(
   BoolS               enabMDsaIn,         // enable RF_MUXMOD_DSA_IN cal
   BoolS               enabRFMUXdsa,       // enable RF_PORTEXP_DSA cal
   BoolS               enabPDsaIn,         // enable RF_PORTMOD_DSA_IN cal
   BoolS               enabPDsaOut,        // enable RF_PORTMOD_DSA_OUT cal
   UnsignedS           lsbBit,             // 0=2^0=1, 1=2^1=2 all DSA codes calibrated but bit 0 is disabled
   UnsignedS           selectedRFMUXpath,  // 1..2 : 1=mux 2=split
   //UnsignedS           selectedGenOpt,     // In CalMode: 1 to Number of generator options, ignored in VrfMode
   UnsignedS           selectedToneMode,   // 1=CW 1Tone or 2=2TONE
   FloatS              levelBelowNom,      // test level below cal level
   BoolS               useALB,             // true=AutoCalLoadboard false=ManualCalLoadboard(srcPins[0])
   FloatS              lbDelay,            // Delay in seconds after loadboard connection
   BoolS               loop,               // true skips the manual loadboard prompt to connect the power meter to srcPins[0]
   BoolS               usePushBut,         // true prompts using the LED and Pushbutton on the Loadboard, false prompts using the dataviewer
   BoolS               adjActive,          // True=Active False=Disabled
   FloatS              meterDelay,         // Before Measurement
   RFFunctions::RFFunctionsMeterS   meterType,          // RF_LB_MTR, = PowerMeter, RF_DIG = Digitizer, RF_DET = Detector
   UnsignedS           meterAvgN,          // Number of Digitizer or Detector readings averaged
   FloatS              settlingTime,       // Delay between DSA code changes
   FloatS              selectedFreq,       // 0=Default=F1 else Fnum, from FFF
   FloatS              nomTol,             // Test Tolerance: Hilim = code * 0.5 + Tol, LoLim = code * 0.5 - Tol
   BoolS               enablePlot,         // True=Plot
   BoolS               DoDDC               // True = for Digitizer measurements use DDC vs NonDDC (False) 
   )
{
    RFMUX_TRACE_COUT << "\nSourceCalDeltaGainLoopDSAs( enabMDsaIn=" << enabMDsaIn << ", enabRFMUXdsa=" << enabRFMUXdsa << ", enabPDsaIn=" << enabPDsaIn << ", enabPDsaOut=" << enabPDsaOut << ", selectedRFMUXpath=" << selectedRFMUXpath  
       << ", selectedToneMode="<< selectedToneMode << ", levelBelowNom=" << levelBelowNom << ", useALB=" << useALB << ", lbDelay=" << lbDelay << ", loop" << loop << ", usePushBut" << usePushBut 
       << ", adjActive="<< adjActive << ", meterDelay=" << meterDelay << ", meterType=" << meterType << ", meterAvgN=" << meterAvgN << ", selectedFreq=" << selectedFreq << ", nomTol=" << nomTol 
       << ", enablePlot=" << enablePlot << ", DoDDC=" << DoDDC << ") ENTER" << endl;

    RFFunctionsMeterS origMeterType = meterType;
    RFFunctionsMeterS lastMeterType = meterType;

    BoolS  inCalMode = true; // There is no Verify Mode.... True=CalMode False=VerifyMode
    RFSetupModeS toneMode = RF_SOURCE_CW; // RF_SOURCE_2TONE needed for DefineSetup and GetPortList
    RFSetupModeS RFSetup;
    StringS commentString;
    PinML srcPins;
    PinML adjPins;
    PinML pairPins;
    IntS numPins;
    int freqIndex;
    double freq;
    int testID = 0;
    double pathNomGain;
    RFCalPortFreqList *pCalList;
    StringS PlotFileName;
    StringS PlotTitle;
    StringS YLabel;
    double SaveStartTime = 0.0, SaveStopTime = 0.0, SaveDeltaTime = 0.0;
    RFSrcPathS srcPath = RF_SRC_PATH_1;  // RF_SRC_PATH_1..19 
    
    // don't waste cal time unless plotting
    bool collectCSVdata = enablePlot;
    // Setup and Open a CSV characterization file
    if (collectCSVdata)
    {
        RFMUXBase::pcsvFile->Open( "/tmp/RFMUX_Cal_dDSA_Characterization_Data.csv"); 
        RFMUXBase::pcsvFile->Clear();
    }
    // Use DCV datalogger Base TestIDs
    RFMUXBase::pDatalogger->useRegistry(RFMUXCalRegistry);

    // Turn off the 6-8 GHz source in the REDDRAGON AutoLoadBoard
    // TODO: call when driver is fixed         RF.SetAutoCalLoadBoardExternalSourceOff();

    // Test title
    DLOG_TITLE("RFMUXCalScalarSource_DSAs");
    
    RFSetup = RF_SOURCE_CW;
    StringS SetupModeString = "CW   ";

//    UTL_CAL_OBJECT*  pCalObjectRD = NULL; 
//    pCalObjectRD = RFDIAG.GetCalObject(RF_SYSTEM_REDDRAGON);  

    // Clear Plots data
    for( int iw = 0; iw < gplotDeltaDSAWidth; iw++ )
    {
        for( int il = 0; il < gplotDeltaDSALength; il++ )
        {
            gplotDeltaDSAS2D[iw][il] = gplotDeltaDSAEmptyVal;
        }
    }

    // if more than 2 PORTEXP modules installed, then it's a dual base brick config
    UnsignedS numBaseBricks = RFDIAG.GetNumModules(RF_BRICK_1) > 2? 2 : 1;              

        //-----------------
        // GET PORT LIST
        //-----------------

        fffMap (*pFFFMap)(fffMap myFFFMap) = NULL; //&(RFMUXFunctions::MapFFFToOnePortPerModule);
        pFFFMap = &(RFMUXFunctions::MapFFFRemoveAboveMaxSourceFreq);
        pRFMUXCalObj->LoadEngineeringCalMode(RF_ENG_CAL_SERIAL);  //one pin at a time
      
        pCalList = pCalObject->GetPortList( RFSetup, RF_AUTOCAL_POWER_SENSOR, RF_FREQUENCY_LIST_WITH_DIAGNOSTIC, pFFFMap); //&(RFMUXFunctions::MapFFFToOnePortPerModule) );
        UnsignedS numPinSets = pCalList->size();
        if(numPinSets < 1) cout << "CalScalarSourceDSA Cal Port List Has No Ports" << endl;


     //----------------- 
     // LOOP PORTLIST
     //-----------------

     for( RFCalPortFreqList::iterator calListIter = pCalList->begin();
         calListIter != pCalList->end();
         ++calListIter )
      {
        TestFreqPortStructure calStruct = (*calListIter);
        // for single brick config RF_DIG_PORT_PAIR:
        srcPins = calStruct.Ports;
        adjPins = calStruct.AdjacentPorts;
        pairPins = calStruct.PairedPort;
        
        if (meterType == RF_LB_MTR)
            srcPins += pairPins;  //2 ports measured in || w. pwr sensors
        else if ((meterType == RF_DIG_PORT_PAIR) && (numBaseBricks == 2) && !DoSerialMeasure)    
        {   //2 loopback measurements in || on 2 brick system; single loopback on single brick system
            StringS msrPin("Slot230_RF_");
            PinM msrPin1, msrPin2;
            srcPins += pairPins; //src ports 33+35
            IntS chanA = GetChanFromPinM(srcPins[0]);
            IntS chanB = GetChanFromPinM(srcPins[1]);
            if (chanA%2 == 0)
            {
                msrPin1 = msrPin + (chanA-1).GetText();
                msrPin2 = msrPin + (chanB-1).GetText();
            }
            else
            {
                msrPin1 = msrPin + (chanA+1).GetText();
                msrPin2 = msrPin + (chanB+1).GetText();
            }                 
            pairPins =  msrPin1 + msrPin2; //msr ports 34+36            
        }    

            
        numPins = srcPins.GetNumPins();    
        RFMUX_TRACE_VAL(srcPins)
        RFMUX_TRACE_VAL(numPins)
        RFMUX_TRACE_VAL(adjPins)
        RFMUX_TRACE_VAL(pairPins)
        RFMUX_TRACE_VAL(numBaseBricks)


        if(pairPins.GetNumPins() == 0)
        {
            std::cout<< "WARNING: Unable to retrieve pair pins for measurement "<<std::endl;
            continue;
        }           
        
        // protect against port number out of range
        int portNum1 = GetChanFromPinM(srcPins[0]); if(portNum1 < 33 || portNum1 > 64) portNum1 = 33;

        if(!RFMUXBase::isPortSelected(portNum1))
        {
        
            cout << "Port " << portNum1 << " not selected, skipping." << endl;
            continue;
         }

        // Busy Indicator when in Fails Only mode
        cout << " PIN:" << srcPins;
        DLOG_MESSAGE(0,"")


        RFMUX_TRACE_VAL(meterType)                           

        bool albPathConnected = false;
        //------------------------
        // Connect to Source Pins
        //------------------------
        if (!albPathConnected)
        {
                        lastMeterType = meterType;
                        BoolS  isCon(false);
                        if(meterType!=RF_DIG_PORT_PAIR)
                        {
                            RFMUX_TRACE_COUT << "SourceConnect(..Incident ...)" << endl;
                            isCon = SourceConnect(
                                srcPins,
                                useALB,    // true=AutoCalLoadboard false=ManualCalLoadboard(srcPins[0])
                                lbDelay,   // Delay in seconds after loadboard connection
                                loop,      // true skips the manual loadboard prompt to connect the power meter to srcPins[0]
                                usePushBut, // true prompts using the LED and Pushbutton on the Loadboard, false prompts using the dataviewer
                                meterType // RF_LB_MTR, = PowerMeter, RF_DIG = Digitizer, RF_DET = Detector
                            );
                        }
                        else
                        {
                            RFMUX_TRACE_COUT << "SourceConnectWPortPair(..LoopBack ...)" << endl;
                            isCon = SourceConnectWPortPair(
                                srcPins,
                                pairPins,
                                useALB,    // true=AutoCalLoadboard false=ManualCalLoadboard(srcPins[0])
                                lbDelay,   // Delay in seconds after loadboard connection
                                loop,      // true skips the manual loadboard prompt to connect the power meter to srcPins[0]
                                usePushBut, // true prompts using the LED and Pushbutton on the Loadboard, false prompts using the dataviewer
                                meterType // RF_LB_MTR, = PowerMeter, RF_DIG = Digitizer, RF_DET = Detector
                            );
                        }
                        albPathConnected = isCon;                                              
        }//albPathConnected

        //----------
        // LOOP DSAs
        //----------
        //double srcGainCode0 = 0.0;
        for( int dsa = RF_MUXMOD_DSA_IN; dsa <= RF_PORTEXP_DSA; dsa++ ) // RF_MUXMOD_DSA_IN, RF_MUXMOD_DSA_OUT, RF_PORTMOD_DSA_IN, RF_PORTMOD_DSA_OUT or RF_PORTEXP_DSA
        {
            RFMUX_TRACE_VAL( dsa)
            //int dsaNum = dsa+1;
    
            //-----------------------
            // Skip Non-Selected DSAs
            //-----------------------
    
            if( (dsa==RF_MUXMOD_DSA_OUT) || (dsa==RF_MUXMOD_DSA_IN && !enabMDsaIn)  || (dsa==RF_PORTMOD_DSA_IN && !enabPDsaIn)  || (dsa==RF_PORTMOD_DSA_OUT && !enabPDsaOut) || (dsa==RF_PORTEXP_DSA && !enabRFMUXdsa))
            {
                //cout << "WARNING: Skipping non-selected DSA" << dsa << " Cal" << endl;
                    continue;
            }




        //---------------
        // LOOP Tone Mode
        //---------------
        RFSetupModeS toneModesS[2];
        toneModesS[0] = RF_SOURCE_CW;
        toneModesS[1] = RF_SOURCE_2TONE;
        StringS toneModeStrings[2];
        toneModeStrings[0] = "1Tone";
        toneModeStrings[1] = "2Tone";
        for( UnsignedS toneModeIndex = 0; toneModeIndex < 2; ++toneModeIndex )
        {
            int toneModeNum = toneModeIndex + 1;
            RFSetupModeS toneMode =  toneModesS[toneModeIndex];
            BoolS isSelectedToneMode = (selectedToneMode == (toneModeIndex + 1));
            if((selectedToneMode != 0) && !isSelectedToneMode)
            {
                //cout << "WARNING: Skipping non-selected ToneMode " << toneMode << endl;
                continue;
            }

            RFToneS rfTone = (toneModeIndex==0) ? RF_TONE_1 : RF_TONE_2;
            RFMUX_TRACE_VAL(rfTone)

            //----------------
            // LOOP GenOptions
            //----------------

            //UnsignedS numGenOpt = RFDIAG.GetNumGeneratorOptions();
            for( UnsignedS muxMode = 1; muxMode <= 2; ++muxMode )
            {   // muxMode = 1 (PME mux mode); muxMode = 2 (PME split mode) 
                bool splitMode = muxMode - 1;
                BoolS isSelectedRFMUXpath = (selectedRFMUXpath == muxMode);
                if((selectedRFMUXpath != 0) && !isSelectedRFMUXpath)
                {
                    //cout << "WARNING: Skipping non-selected muxMode " << muxMode << endl;
                    continue;
                }
                RFMUX_TRACE_VAL(muxMode)

                        //------------------------
                        // Define the Source Setup
                        //------------------------
                        RFResourceModeS RFMUXsrcMode = splitMode ? RF_PORTEXP_GEN_SPLIT : RF_GEN_SPLIT ;
                        StringS rfSetup("DSAcalSetup");
                        PinML srcModePins = adjActive ? srcPins + adjPins : srcPins;    //not using adj, only 2 src ports at a time                 
                        if(meterType!=RF_DIG_PORT_PAIR)
                        {
                            RFMUX_TRACE_COUT << "SourceDefineSetup()" << endl;
                            if( meterType==RF_LB_MTR )
                            {
                                RFDIAG.DefineSetup(rfSetup, srcModePins, toneMode, RFMUXsrcMode, 1); // The driver ignores m_GeneratorOption in the split case
                                RF.SelectSetup(rfSetup);
                                RFDIAG.ResolveSetup(rfSetup);
                            }                                
                               
                        }
                        else
                        {
                            RFMUX_TRACE_COUT << "SourceDefineSetupWPortPair()" << endl;
                            RFDIAG.DefineSetup(rfSetup, srcModePins, toneMode, RFMUXsrcMode, 1); // The driver ignores m_GeneratorOption in the split case
                            RF.DefineSetup(rfSetup, pairPins, RF_MEASURE);
                            RF.SelectSetup(rfSetup);
                            RF.ResolveSetup(rfSetup);
                        }
                        
                        if(RFDIAG.GetSetupResolved() == false) cout << " Error! Setup for Measuring the Source DSA could not be Resolved" << endl;
                    

                //----------------
                // Loop Frequency
                //----------------

                DLOG_MESSAGE(0,"")               
                                  
                int numFreqs = calStruct.FrequencyList.GetSize();

                for( freqIndex = 0; freqIndex < numFreqs; freqIndex++ )
                {
                    int freqNum = freqIndex + 1;
                    RFMUX_TRACE_VAL( freqNum)
                    

                    FloatM freqM = calStruct.FrequencyList[freqIndex];
                    FloatS freqS = freqM[SITE_1];
    
                    FloatS genFreqS = freqS;
                    freq = freqS;
                    
                    // Skip Frequencies non-selected frequencies
                    if((selectedFreq > 0.1) && (selectedFreq != freqS))
                    {
                        cout << "WARNING: Skipping non-selected Freq " << freqS << endl;
                        continue;
                    }                    
                    
                                        
                    IntS freqMHzNumS = (unsigned int)(freq / 1.0e6);
                    if(freqMHzNumS<1)
                    {
                        freqMHzNumS=1;
                    }
                    unsigned int freqMHzIndex = (unsigned int)(freq / 1.0e6) - 1;

                    //RFDIAG.SetDebug(RF_DEBUG_INFO);

                    // default DSA codes
                    IntS      MDsaInCode = -1;
                    IntS      RFMUXdsaCode = -1;
                    IntS      PDsaInCode = -1;
                    IntS      PDsaOutCode = -1;

                    if(enabMDsaIn) MDsaInCode = 0;
                    if(enabRFMUXdsa) RFMUXdsaCode = 0;
                    if(enabPDsaIn) PDsaInCode = 0;
                    if(enabPDsaOut) PDsaOutCode = 0;
                    
                    //-----------------------
                    // Determine Source Level
                    //-----------------------
                    // Get the source path to use based on the dsa being calibrated
                    srcPath = RFMUXFunctions::getDSASrcPath( dsa);
                    RFMUX_TRACE_VAL( srcPath)

                    // Get the Level to Calibrate for Path and Frequency
                    FloatS nomPathLevelOutS = RFMUXFunctions::getSrcPathNomLevelOut( srcPath, freqS);
                    FloatS srcLevelS = nomPathLevelOutS - levelBelowNom  ;
                        
                    RFMUX_TRACE_VAL( nomPathLevelOutS)
                    RFMUX_TRACE_VAL( srcLevelS)

                    // Calculate the Generator level to acheive the source level
                    FloatS expGain =RFMUXFunctions::getSrcPathNomGain(srcPath, freqS, toneMode, 1);
                    FloatS expGenLevel = srcLevelS - expGain;
                    RFMUX_TRACE_VAL( expGain)
                    RFMUX_TRACE_VAL( expGenLevel)

                    // Make sure Generator doesn't go over +15dBm to acheive the source level
                    if(expGenLevel > +14.9)
                    {
                        // reduce the source level by the amount the generator would be over +15dBm
                        srcLevelS -= (expGenLevel - 14.9);
                        RFMUX_TRACE_COUT << "Expected Gen Level is " << expGenLevel << " so changed source output level to " << srcLevelS << " Expected Gain is " <<RFMUXFunctions::getSrcPathNomGain(srcPath, freqS, toneMode, 1) << endl;
                    }
                    RFMUX_TRACE_VAL( srcLevelS)            
    
                    //-------------------------
                    // Determine Calfactor Keys 
                    //-------------------------
                    int input = dsa; // RF_MUXMOD_DSA_IN, RF_MUXMOD_DSA_OUT, RF_PORTMOD_DSA_IN or RF_PORTMOD_DSA_OUT
                    int portorModule = 0;
                    int portNum = GetChanFromPinM(srcPins[0]);
                    int msrPortNum = GetChanFromPinM(pairPins[0]);


                    FloatS albLossS = 10.0;
                    int prev_code = -1;
                    
                    //Wait Time Fun
                    //double code0Delay  = 0.1;
                    //double codeNDelay  = meterDelay; //meterDelay = 0.003

                    // clear calfactors
                    int numPorts = srcPins.GetNumPins();
                    int maxNumCodes; 
                    if(dsa == RF_PORTEXP_DSA)
                        maxNumCodes = 64;
                    else
                        maxNumCodes= 128;
                    FloatS2D dsaCalFactors(numPorts, maxNumCodes, 0.0);


                            //-----------------------
                            // Get AutoLoadboard Loss
                            //-----------------------

                                IF_TESTER
                                {
                                    FloatM1D rfCfAlbAry(8,0.0);
                                    RF.ReadAutoCalLoadBoardFactors(srcPins[0], pairPins[0], RF_AUTOCAL_THRU_10DB, genFreqS, rfCfAlbAry, UTL_VOID);

                                    FloatM rfCfAlb = -20.0 * MATH.Log(MATH.Sqrt(rfCfAlbAry[2]*rfCfAlbAry[2] + rfCfAlbAry[3]*rfCfAlbAry[3])); //C2P
                                    albLossS = rfCfAlb[SITE_1];
                                }
                                RFMUX_TRACE_VAL(albLossS)
                            
                                FloatS IFDSAAtten = 0.0;  // for Incident path use
                                FloatS VecDSAAtten = 0.0; // for Incident path use
                                FloatS DUTDSAAtten = 0.0; // for Loopback Scalar path use
                                FloatS PathGnS(0.0);
                                     
                                FloatS msrLevel = 15.0;
    
                                //use FCParams to determine which filter combo to pick
                                const FCParams* fcParams;
                                const FCDigSettings * digSettingsArray;

                                if (RFMUXFunctions::GetDigSlots("WDSPDIG").any() || RFMUXFunctions::GetDigSlots("WDSP").any()) 
                                {
                                    fcParams = ParamsToDetermineFC_WDSP;
                                    digSettingsArray = RFMUXBase::GetAllDigParams().SourceCalDeltaGain;
                                }
                                else
                                {
                                    fcParams = ParamsToDetermineFC_DigHB;
                                    digSettingsArray = RFMUXBase::GetAllDigParams().SourceCalDeltaGain;
                                }
                                
                                int FilterCombo = REDDRAGON::REDDRAGON_SUPPORT::GetFilterComboFromParams(genFreqS, fcParams, true);
                                IFFilterCombo selectedCombo = filterCombos[FilterCombo - 1];
                                
                                //get dig settings for the chosen FilterCombo
                                const FCDigSettings * digSettings;
                                {
                                for (int i = 0; i < REDDRAGON::REDDRAGON_TOTAL_FILTER_COMBOS; i++)
                                    if (digSettingsArray[i].FilterComboNumber == FilterCombo)
                                    {
                                        digSettings = &digSettingsArray[i];
                                        break;
                                    }
                                }
                                
                                RF_FILTER_TYPE filterType;
                                double filterFrequencyIF; 
                                double diplexerFreq;
                                
                                //populate IF params based on filter combo used
                                REDDRAGON::REDDRAGON_SUPPORT::GetIFParamsFromFC(FilterCombo, filterFrequencyIF, filterType, diplexerFreq);
                                
                                
                                FloatS ifFltF = 200e6;
                                if (meterType==RF_DIG_PORT_PAIR)
                                {
                                    ifFltF = filterFrequencyIF;
                                }
                                
                                UnsignedS digNs = digSettings->Samples; // TODO FCSettingsDigHb[FC1, FC8] = 38400
                                FloatS digFltF = selectedCombo.dspFilterFrequency; // TODO FCSettingsDigHb[FC8] = BP_300MHZ
                                UnsignedS deciNs = digSettings->DeciSamples; // TODO FCSettingsDigHb[FC1, FC8] = 150
                                UnsignedS pwrAvg = 4;
                                UnsignedS deciRatio = digSettings->DecimationRatio; //6144;//8192; //digSettings->DecimationRatio
                                FloatS digFs = digSettings->ConverterRate; //2.4576e9; //digSettings->ConverterRate
                                FloatS carrierFreq = digSettings->LOOffset; // 1.875e6; // digSettings->LOOffset
                                                       
                                RFMUX_TRACE_VAL(digNs)
                                RFMUX_TRACE_VAL(digFltF)
                                RFMUX_TRACE_VAL(deciNs)
                                RFMUX_TRACE_VAL(pwrAvg)
                                                          
                                if (meterType==RF_DIG || meterType == RF_DIG_PORT_PAIR)
                                {
                                         
                                     if (meterType!=RF_DIG_PORT_PAIR)
                                      {
                                         // Incident Path use of VecDSA

                                         PathGnS = RFMUXFunctions::getMsrIncidentPathNomGain(  RF_RCV_PATH_7, genFreqS); // Incident Receive Path  Gain[RF_RCV_PATH_7:Incident Baypass] that will be set in DigitizerIncidentSetup
                                         RFMUX_TRACE_VAL( PathGnS)
                                         RFMUX_TRACE_VAL( srcLevelS)

                                         VecDSAAtten = -( -12 - srcLevelS - (PathGnS - (15) ) );
                                         if( VecDSAAtten > 31.75 )
                                         {
                                            VecDSAAtten = 31.75;
                                            RFMUX_TRACE_COUT << "VecDSAAtten limited < 31.75 at level = " << srcLevelS << " at " << genFreqS << "Hz"  << endl;
                                         }
                                         if( VecDSAAtten < 0 )
                                         {
                                            VecDSAAtten = 0;
                                            RFMUX_TRACE_COUT << "VecDSAAtten limited to > 0 at level = " << srcLevelS << " at " << genFreqS << "Hz"  << endl;
                                         }
                                         RFMUX_TRACE_VAL( VecDSAAtten)
                                     }
                                     else
                                     {
                                         // Loopback Scalar Path use of DUTDSA

                                         PathGnS = RFMUXFunctions::getMsrPathNomGain(RF_RCV_PATH_4, genFreqS);
                                         RFMUX_TRACE_VAL( PathGnS)
                                         RFMUX_TRACE_VAL( srcLevelS)

                                         //FloatS albLossS = 10.0;
                                         FloatS digSweetSpotS = 4.0; //-15.0;
//                                         if (genFreqS<600e6)
//                                            digSweetSpotS = -20.0; //There is some kind of compression happening in IF chain
                                         if(FilterCombo == 17)
                                         {
                                             digSweetSpotS -= 12.0; // Underrange 10dB with filter combo 17 to avoid compression
                                         }
                                         else if(FilterCombo == 1)
                                         {
                                             digSweetSpotS = -20.0;
                                         }
                                         DUTDSAAtten = srcLevelS - albLossS + PathGnS - digSweetSpotS; // -( -12 - srcLevelS - (PathGnS - (15) ) ); 
                                         VecDSAAtten = -( -12 - srcLevelS - (PathGnS - (15) ) ); // for debug reference to the way it used to work


                                         if( DUTDSAAtten > 31.75 )
                                         {
                                            DUTDSAAtten = 31.75;
                                            RFMUX_TRACE_COUT << "DUTDSAAtten limited < 31.75 at level = " << srcLevelS << " at " << genFreqS << "Hz"  << endl;
                                         }
                                         if( DUTDSAAtten < 0 )
                                         {
                                            DUTDSAAtten = 0;
                                            RFMUX_TRACE_COUT << "DUTDSAAtten limited to > 0 at level = " << srcLevelS << " at " << genFreqS << "Hz"  << endl;
                                         }
                                         RFMUX_TRACE_VAL( DUTDSAAtten)
                                     }
                                    
                                }
                                
                                FloatS2D dsaCals(srcPins.GetNumPins(), maxNumCodes, 0.0);
                                dsaCals = RFMUXBase::SourceMeasureGainLoopDSAs(
                                                           srcPins,       // Slot228_RF_<N> or Slot229_RF_<N>, or Slot228_RF_<N>+Slot228_RF_<M> ex: Slot228_RF2+Slot228_RF_4
                                                           pairPins,
                                                           rfTone,        // RF_TONE_1 or RF_TONE_2
                                                           srcPath,       // RF_SRC_PATH_1..19
                                                           srcLevelS,     //Set the source once, afterwards ignore
                                                           genFreqS,      // Hertz
                                                           meterDelay,    // Before Measurement
                                                           meterType,     // RF_LB_MTR, = PowerMeter, RF_DIG = digitizer, RF_DET = Detector
                                                           meterAvgN,     // Number of Digitizer or Detector readings averaged
                                                           RF_NOMINAL_CAL_FACTOR_ALL_SRC,     // RF_NOMINAL_CAL_FACTOR_NONE ...
                                                           expGain,        // Nominal or measured Gain Frequency at another level
                                                           settlingTime,
                                                           dsa,
                                                           digFs,
                                                           deciRatio,
                                                           deciNs,
                                                           pwrAvg,
                                                           srcLevelS,
                                                           DUTDSAAtten,
                                                           IFDSAAtten,
                                                           VecDSAAtten,
                                                           carrierFreq,
                                                           filterType,
                                                           ifFltF,
                                                           diplexerFreq,
                                                           digNs, 
                                                           digFltF,
                                                           1, 
                                                           DoDDC
                                                           );
                                                   

                            for( int code = 0; code < maxNumCodes; code++ )
                            {
                                RFMUX_TRACE_COUT << "Code=" << code << endl;

                                //-----------------
                                // GET LIMITS
                                //-----------------
                                FloatS dlogTargetS;
                                if(dsa == RF_PORTEXP_DSA)
                                    dlogTargetS = -0.5 * ((code / MATH.Pow(2, lsbBit)) * MATH.Pow(2, lsbBit));   // tolerance for step is step size +/- 0.5dB
                                else
                                    dlogTargetS = -0.25 * ((code / MATH.Pow(2, lsbBit)) * MATH.Pow(2, lsbBit)); // tolerance for step is step size +/- 0.5dB
                                FloatS dlogLoLimS  = dlogTargetS - nomTol;
                                FloatS dlogHiLimS  = dlogTargetS + nomTol;
                                FloatS dlogExS = 0.0;

                                //-----------------
                                // DATALOG
                                //-----------------

                                // comment string
                                commentString = "Calfactor: ScalarSrcDeltaDSAGain " + toneModeStrings[toneModeIndex] +  StringS(" MuxMode" ) + muxMode.GetText() 
                                + StringS(" DSA") + (IntS(dsa + 1)).GetText() + " SrcLvl=" + srcLevelS.GetText() 
                                + StringS("dBm Freq") + IntS(freqIndex + 1) + StringS("=") + freqMHzNumS.GetText() + StringS("MHz Code = ") 
                                + UnsignedS(code).GetText();

                              // Test ID
                              //testID =  code + freqMHzIndex*1e3 + (splitMode)*1e7 + toneModeIndex*1e8;
                              testID =  code + freqMHzIndex*1e3 + dsa*1e7 + toneModeIndex*1e8;
                              // Pin loop added to dlog 2 ports 
                              for (int pinIdx = 0; pinIdx < numPorts; pinIdx++)
                              {
                                PinM srcPin = srcPins[pinIdx];
                                portNum = GetChanFromPinM(srcPin);
                                if (meterType == RF_LB_MTR || meterType == RF_DIG)
                                    msrPortNum = portNum;
                                else
                                    msrPortNum = GetChanFromPinM(pairPins[pinIdx]);
                                
                                if ((dsa == RF_PORTEXP_DSA)  || (dsa == RF_PORTMOD_DSA_OUT))
                                    portorModule = portNum;
    
                                // calfactor
                                dsaCalFactors[pinIdx][code] = dsaCals[pinIdx][code];                               

                                // DLog Value
                                double dlogValue = dsaCalFactors[pinIdx][code];
                                if(IS_SIM)
                                {
                                    dlogValue = code * -0.5;
                                    dsaCalFactors[pinIdx][code] = dlogValue;
                                }

                                RFMUX_TRACE_COUT << "Code = " << code << " DeltaDSA = " << dlogValue << " dB" << endl;

                                // DLog
                                bool thisPass = false;
                                DLOG_VAL(testID,
                                         srcPin,
                                         dlogValue,
                                         dlogTargetS,
                                         dlogLoLimS,
                                         dlogHiLimS,
                                         DLOG_SCALE_NONE,
                                         DLOG_UNIT_DB,
                                         commentString,
                                         3,
                                         STDF_RATIO_LINEAR);

                                //--------------------------------------------
                                // CONDITIONAL DATALOG DIFFERENTIAL DSA CODES
                                //--------------------------------------------
                                FloatS delta = dsaCalFactors[pinIdx][code];
                                if( code>0 && (code-prev_code == 1))
                                {
                                    delta -= dsaCalFactors[pinIdx][code-1]; //DLin code

                                    FloatS dlogTargetS = -0.5;
                                    FloatS dlogLoLimS  = dlogTargetS - 1.2;  //Glitch has to be larger than non-monotonic DSA steps, use 1.2dB as threshhold
                                    FloatS dlogHiLimS  = dlogTargetS + 1.2;

                                    if ( delta > dlogHiLimS || delta < dlogLoLimS )  // code pop, we want to fail this cal
                                    {
                                        //Debug hooks to dump the info for glitches
                                        FloatM2D timeDPrior_pwrAvgs = getTdAryPrior_pwrAvgs();
                                        FloatM2D timeDLast_pwrAvgs  = getTdAryLast_pwrAvgs();

                                        //Validate that the size of the TD arrays is correct before printing them
                                        BoolS contDbg = true;
                                                                                
                                        if (timeDPrior_pwrAvgs.GetSize(2) == 0)
                                            contDbg = false;
                                        if (timeDLast_pwrAvgs.GetSize(2) == 0)
                                            contDbg = false;                                    
                                        
                                        if (contDbg)
                                        {
                                            //Write TD and Spec arrays for debug analysis
                                            for (int p=0; p<pwrAvg; ++p)
                                            {
                                                IntS    codeInt  = code;
                                                StringS codeStr = codeInt.GetText();
                                                
                                                IntS    pwrInt  = p;
                                                StringS pAvgStr = pwrInt.GetText();
    
                                                StringS myFname = "/tmp/srcDsaGlitch_code_" + codeStr + "_pAvg_" + pAvgStr;
                                                
                                                StringS  fNameTdPrior = myFname + "_tdPrior.txt";
                                                FloatS1D tdPriors1d   = timeDPrior_pwrAvgs[SITE_1][p];
                                                WriteSVArray(tdPriors1d, fNameTdPrior, false, 0, 4); //binary? debug? precision
    
                                                StringS  fNameTdLast = myFname + "_tdLast.txt";
                                                FloatS1D tdLasts1d   = timeDLast_pwrAvgs[SITE_1][p];
                                                WriteSVArray(tdLasts1d, fNameTdLast, false, 0, 4); //binary? debug? precision
    
                                                FloatS1D specPriors1d = MATH.ComplexPowerFFT(tdPriors1d);
                                                FloatS1D specPriordBm = CONV.VoltsTodBm(MATH.Sqrt(specPriors1d/2.0), 50.0);
    
                                                StringS  fNamespecPrior = myFname + "_specPrior.txt";
                                                WriteSVArray(specPriordBm, fNamespecPrior, false, 0, 4); //binary? debug? precision
    
                                                FloatS1D specLasts1d = MATH.ComplexPowerFFT(tdLasts1d);
                                                FloatS1D specLastdBm = CONV.VoltsTodBm(MATH.Sqrt(specLasts1d/2.0), 50.0);
    
                                                StringS  fNameSpecLast = myFname + "_specLast.txt";
                                                WriteSVArray(specLastdBm, fNameSpecLast, false, 0, 4); //binary? debug? precision
                                                
                                            }
                                        }

                                        commentString = "DiffDSA: ScalarSrcDeltaDSAGain " + toneModeStrings[toneModeIndex] +  StringS(" muxMode" ) + muxMode.GetText()
                                        + StringS(" DSA") + (IntS(dsa + 1)).GetText() + " SrcLvl=" + srcLevelS.GetText()
                                        + StringS("dBm Freq") + IntS(freqIndex + 1) + StringS("=") + freqMHzNumS.GetText() + StringS("MHz Code = ")
                                        + UnsignedS(code).GetText();

                                        DLOG_VAL(testID,
                                                 srcPin,
                                                 delta,
                                                 dlogTargetS,
                                                 dlogLoLimS,
                                                 dlogHiLimS,
                                                 DLOG_SCALE_NONE,
                                                 DLOG_UNIT_DB,
                                                 commentString,
                                                 3,
                                                 STDF_RATIO_LINEAR);
                                    }
                                }

                                //-----------------
                                // EXPANDED DATALOG
                                //-----------------

                                if(RFFunctions::ExpandedDatalog == true || thisPass == false)
                                {
                                    StringS dlogMessage =
                                       StringS("                                      Src Level      = ") + srcLevelS.GetText() + StringS(" dBm\n")
                                       + StringS("                                      Delta Code     = ") + IntS(code).GetText() + StringS("\n")
                                       + StringS("                                      Meas Delta DSA = ") + FloatS(dlogValue).GetText() + StringS(" dB\n");
                                    DLOG_MESSAGE(0, dlogMessage);
                                }

                                //-------------
                                // PLOT DATALOG
                                //-------------

                                if(selectedFreq != 0 || (selectedFreq == genFreqS))
                                {
                                    // The array has 64 possible codes
                                    gplotDeltaDSAS2D[0][code] = double(code);    // x-axis code
                                    gplotDeltaDSAS2D[portNum-32][code] = dlogValue;           // y-axis Path Gain factor
                                    gplotDeltaDSAS2D[gplotDeltaDSAWidth - 2][code] = double(dlogLoLimS);  // y-axis Lo Limit
                                    gplotDeltaDSAS2D[gplotDeltaDSAWidth - 1][code] = double(dlogHiLimS);  // y-axis hi limit

                                }
                                
                                //----------------------
                                // Characterization Data
                                //----------------------
                                if (collectCSVdata)
                                {
                                    // Set the Characterization Data
                                    // Note: There are calls to RFMUXBase::pcsvFile->SetNextHeadingData in SourceMeasureGain to get the Generator and Raw Power readings
                                    RFMUXBase::pcsvFile->SetNextHeadingData( "portNum ", portNum); 
                                    RFMUXBase::pcsvFile->SetNextHeadingData( "toneModeNum ", toneModeNum); 
                                    RFMUXBase::pcsvFile->SetNextHeadingData( "muxMode ", muxMode); 
                                    RFMUXBase::pcsvFile->SetNextHeadingData( "portorModule ", portorModule);                                 
                                    RFMUXBase::pcsvFile->SetNextHeadingData( "dsa ", dsa); 
                                    RFMUXBase::pcsvFile->SetNextHeadingData( "dsa+1 ", dsa+1);                                 
//                                    RFMUXBase::pcsvFile->SetNextHeadingData( "input ", input);                                 
                                    RFMUXBase::pcsvFile->SetNextHeadingData( "freqNum ", freqNum); 
                                    RFMUXBase::pcsvFile->SetNextHeadingData( "freqS ", freqS); 
                                    RFMUXBase::pcsvFile->SetNextHeadingData( "nomPathLevelOutS ", nomPathLevelOutS);                                                                 
                                    RFMUXBase::pcsvFile->SetNextHeadingData( "levelBelowNom ", levelBelowNom);                                                                 
                                    RFMUXBase::pcsvFile->SetNextHeadingData( "srcPath ", (int)srcPath);                                                                
                                    RFMUXBase::pcsvFile->SetNextHeadingData( "expSrcGain ", expGain);                                 
                                    RFMUXBase::pcsvFile->SetNextHeadingData( "expGenLevel ", expGenLevel);                                                                 
                                    RFMUXBase::pcsvFile->SetNextHeadingData( "srcLevelS ", srcLevelS); 
                                    RFMUXBase::pcsvFile->SetNextHeadingData( "albLossS ", albLossS); 
    
                                    RFMUXBase::pcsvFile->SetNextHeadingData( "msrPortNum ", msrPortNum);
                                    RFMUXBase::pcsvFile->SetNextHeadingData( "DUTDSAAtten ", DUTDSAAtten); 
                                    RFMUXBase::pcsvFile->SetNextHeadingData( "VecDSAAtten ", VecDSAAtten); 
                                    RFMUXBase::pcsvFile->SetNextHeadingData( "expMsrPathGnS ", PathGnS);
                                    RFMUXBase::pcsvFile->SetNextHeadingData( "IFDSAAtten ", IFDSAAtten);  
                                    RFMUXBase::pcsvFile->SetNextHeadingData( "loOffset ", digSettings->LOOffset);
                                    RFMUXBase::pcsvFile->SetNextHeadingData( "filterType ", (unsigned int)filterType );  
                                    RFMUXBase::pcsvFile->SetNextHeadingData( "ifFltF ", ifFltF);  
                                    RFMUXBase::pcsvFile->SetNextHeadingData( "diplxF ", diplexerFreq);
                                    RFMUXBase::pcsvFile->SetNextHeadingData( "digFs ", digSettings->ConverterRate);
                                    RFMUXBase::pcsvFile->SetNextHeadingData( "digNs ", digNs);  
                                    RFMUXBase::pcsvFile->SetNextHeadingData( "digFltF ", digFltF);  
                                    RFMUXBase::pcsvFile->SetNextHeadingData( "DoDDC ", (bool)DoDDC);  
                                    RFMUXBase::pcsvFile->SetNextHeadingData( "deciRatio ", digSettings->DecimationRatio);
                                    RFMUXBase::pcsvFile->SetNextHeadingData( "deciNs ", deciNs);  
                                    RFMUXBase::pcsvFile->SetNextHeadingData( "pwrAvg ", pwrAvg);  
    
                                    RFMUXBase::pcsvFile->SetNextHeadingData( "code ", code);    
                                    RFMUXBase::pcsvFile->SetNextHeadingData( "dsaCalFactor ", dsaCalFactors[pinIdx][code]);                                 
                                    RFMUXBase::pcsvFile->SetNextHeadingData( "TargetS", dlogTargetS);                                 
                                    RFMUXBase::pcsvFile->SetNextHeadingData( "LoLimS", dlogLoLimS);                                 
                                    RFMUXBase::pcsvFile->SetNextHeadingData( "HiLimS", dlogHiLimS); 
                                    RFMUXBase::pcsvFile->SetNextHeadingData( "testID", testID); 
        
                                    // Write One row of Characterization Data to CSV file, Headings get written once
                                    RFMUXBase::pcsvFile->WriteHeadings();
                                    RFMUXBase::pcsvFile->WriteRowData();
                                }
                              } //for (pinIdx =0 ; 
                              prev_code = code;
                            } //for( int code=0;
                        
                        if (collectCSVdata) RFMUXBase::pcsvFile->ofs << endl;
                        // add pinLoop to process and store dsaCalfactors
                        for (int pinIdx=0; pinIdx<numPorts; pinIdx++)
                        {
                            portNum = GetChanFromPinM(srcPins[pinIdx]);
                            if ((dsa == RF_PORTEXP_DSA) || (dsa == RF_PORTMOD_DSA_OUT)) 
                                portorModule = portNum;                           
                            if (RFMUXBase::PostProcessCalFactors && dsa != RF_MUXMOD_DSA_IN)
                            {
                                int len = sizeof(dsaCalFactors[pinIdx])/sizeof(dsaCalFactors[pinIdx][0]);
                                FloatS2D calData(2, len, 0);
                                for (int i = 0; i < len; i++)
                                {
                                    calData[0][i] = i;
                                    calData[1][i] = dsaCalFactors[pinIdx][i];
                                }
                                
                                FloatS2D badCalPoints = RFFunctions::GetOutlierPoints(calData, 4, 0.5, false, StringS("Source Cal DSA"));  
        
                                if (badCalPoints.GetSize() != 0)
                                {
                                    UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, "SourceCalDeltaGainLoopDSAs: Outliers in Calfactors", NO_SITES, badCalPoints, __FILE__, __LINE__);
                                }   
                            }
                            // Busy Indicator when in Fails Only mode
                            cout << "."; 
                            DLOG_MESSAGE(0, "");
                            double calfactors[maxNumCodes];  //only 64 states in rfmux dsa - is it an issue?
                            for (int i=0; i<maxNumCodes; i++) calfactors[i] = dsaCalFactors[pinIdx][i];
                            
                            // save calfactors - Note - Keys must be the same as specified in the rfmux CalObject
                            RFFactorTypeS factorTypeS = (RF_CALIBRATION_COEFFICIENT_TYPE)RFMUX_SCALAR_SOURCE_DELTA_RF_DSA_GAIN; 
                            pCalObject->Set(factorTypeS, portorModule, muxMode, dsa + 1, 0, 0, 0, 0, 0, freqS, calfactors);
                        } //for (int pinIdx=0;

                } // for( freqIndex = 0; freqIndex<numFreqs; freqIndex++)

            } // for( muxMode

          } // for( toneModeIndex

          RF.Terminate(srcPins);

        } // for( dsa

        // Busy Indicator when in Fails Only mode
        cout << "\n"; //Start new line of Busy Indicator when in Fails Only mode

      } // end for port (calListIter

        //------
        // PLOT
        //------
        
        PlotFileName = "RFMUX RF_CalScaSrc_Delta_Port_DSA_Out_" + selectedToneMode.GetText() + "T_M" + selectedRFMUXpath.GetText() + "_F" + selectedFreq.GetText() ;
        PlotTitle = "RFMUX RF Cal Sca Src Delta DSA at Level1, " + selectedToneMode.GetText() + "T, M" + selectedRFMUXpath.GetText() + ", F" + selectedFreq.GetText();

        StringS TesterNameS = getenv("LTX_TESTER");
        plotFloatS2DArray(gplotDeltaDSAS2D, gplotDeltaDSAWidth, gplotDeltaDSALength, gplotDeltaDSAEmptyVal,
                          PlotFileName,                            // plotFileName,
                          PlotTitle,                               // plotTitle,
                          StringS("DSA Code"),                     // XLabel,
                          StringS("Delta DSA Cal Factor (dB)"),    // YLabel,
                          TesterNameS,                             // Series Description
                          StringS("RF_"),                          // SeriesPrefix,
                          true, 0, gplotDeltaDSASuffixS1D, enablePlot); // ShowGrid, LinesPointsStyle , SuffixArray, EnablePlot

    // Save Calfactors
    pCalObject->Save(false);
//    pCalObjectRD->Save(true, true, true);

    // Close the CSV Characterization file
    if (collectCSVdata) RFMUXBase::pcsvFile->Close();    

    RFMUX_TRACE_COUT << "SourceCalDeltaGainLoopDSAs(...) END" << endl;
    return;
} // SourceCalDeltaGainLoopDSAs

//-------------------------------------------------------------------------------------------------
// Prerequisites:
// 1) Initialize
// 2) LoadboardOpen
// Calibrates Delta DSA from code 0
// NOTE: Calfactor keys must be the same as specified in the rfmux CalObject
void RFMUXBase::MeasureCalDeltaGainLoopDSAs(
   UnsignedS           lsbBit,             // 0=2^0=1, 1=2^1=2 all DSA codes calibrated but bit 0 is disabled
   FloatS              levelBelowNom,      // test level below cal level
   BoolS               useALB,             // true=AutoCalLoadboard false=ManualCalLoadboard(srcPins[0])
   FloatS              lbDelay,            // Delay in seconds after loadboard connection
   FloatS              meterDelay,         // Before Measurement
   RFFunctions::RFFunctionsMeterS   meterType,          // RF_LB_MTR, = PowerMeter, RF_DIG = Digitizer, RF_DET = Detector
   UnsignedS           meterAvgN,          // Number of Digitizer or Detector readings averaged
   FloatS              settlingTime,       // Delay between DSA code changes
   FloatS              selectedFreq,       // 0=Default=F1 else Fnum, from FFF
   FloatS              nomTol,             // Test Tolerance: Hilim = code * 0.5 + Tol, LoLim = code * 0.5 - Tol
   BoolS               enablePlot,         // True=Plot
   BoolS               DoDDC               // True = for Digitizer measurements use DDC vs NonDDC (False) 
   )
{
    RFMUX_TRACE_COUT << "\nMeasureCalDeltaGainLoopDSAs( levelBelowNom=" << levelBelowNom << ", useALB=" << useALB << ", lbDelay=" << lbDelay
       << ", meterDelay=" << meterDelay << ", meterType=" << meterType << ", meterAvgN=" << meterAvgN << ", selectedFreq=" << selectedFreq << ", nomTol=" << nomTol 
       << ", enablePlot=" << enablePlot << ", DoDDC=" << DoDDC << ") ENTER" << endl;

    RFFunctionsMeterS origMeterType = meterType;
    RFFunctionsMeterS lastMeterType = meterType;

    BoolS  inCalMode = true; // There is no Verify Mode.... True=CalMode False=VerifyMode
    RFSetupModeS toneMode = RF_SOURCE_CW; // RF_SOURCE_2TONE needed for DefineSetup and GetPortList
    RFSetupModeS RFSetup;
    StringS commentString;
    PinML srcPins;
    PinML adjPins;
    PinML pairPins;
    IntS numPins;
    int freqIndex;
    double freq;
    int testID = 0;
    double pathNomGain;
    RFCalPortFreqList *pCalList;
    StringS PlotFileName;
    StringS PlotTitle;
    StringS YLabel;
    double SaveStartTime = 0.0, SaveStopTime = 0.0, SaveDeltaTime = 0.0;
    RFSrcPathS srcPath = RF_SRC_PATH_1;  // RF_SRC_PATH_1..19 
    
    // don't waste cal time unless plotting
    bool collectCSVdata = enablePlot;
    // Setup and Open a CSV characterization file
    if (collectCSVdata)
    {
        RFMUXBase::pcsvFile->Open( "/tmp/RFMUX_Cal_dDSA_Characterization_Data.csv"); 
        RFMUXBase::pcsvFile->Clear();
    }
    // Use DCV datalogger Base TestIDs
    RFMUXBase::pDatalogger->useRegistry(RFMUXCalRegistry);
    // Test title
    DLOG_TITLE("RFMUXCalScalarMeasure_userDSA");
    
    RFSetup = RF_SOURCE_CW;
    StringS SetupModeString = "CW   ";


    // Clear Plots data
    for( int iw = 0; iw < gplotDeltaDSAWidth; iw++ )
    {
        for( int il = 0; il < gplotDeltaDSALength; il++ )
        {
            gplotDeltaDSAS2D[iw][il] = gplotDeltaDSAEmptyVal;
        }
    }

    // if more than 2 PORTEXP modules installed, then it's a dual base brick config
    UnsignedS numBaseBricks = RFDIAG.GetNumModules(RF_BRICK_1) > 2? 2 : 1;         

    //----------
    // LOOP DSAs
    //----------

    double srcGainCode0 = 0.0;
    for( int dsa = RF_PORTEXP_DSA; dsa <= RF_PORTEXP_DSA; dsa++ ) // RF_MUXMOD_DSA_IN, RF_MUXMOD_DSA_OUT, RF_PORTMOD_DSA_IN, RF_PORTMOD_DSA_OUT or RF_PORTEXP_DSA
    {
        RFMUX_TRACE_VAL( dsa)

        //-----------------------
        // Skip Non-Selected DSAs
        //-----------------------

        if (dsa!=RF_PORTEXP_DSA)
        {
            //cout << "WARNING: Skipping non-selected DSA" << dsa << " Cal" << endl;
            continue;
        }

        //-----------------
        // GET PORT LIST
        //-----------------

        fffMap (*pFFFMap)(fffMap myFFFMap) = NULL; //&(RFMUXFunctions::MapFFFToOnePortPerModule);
        if( dsa==RF_MUXMOD_DSA_IN)
        {
            pFFFMap = &(RFMUXFunctions::MapFFFToOnePortPerBrick);
        }
        else if(dsa==RF_PORTEXP_DSA)
        {
            pFFFMap = &(RFMUXFunctions::MapFFFRemoveNonRFMUXPorts);
        }
        else if(dsa==RF_PORTMOD_DSA_IN)
        {
            pFFFMap = &(RFMUXFunctions::MapFFFToOnePortPerModule);
        }
        else
        {
            pFFFMap = &(RFMUXFunctions::MapFFFRemoveAboveMaxSourceFreq);
        }

        pCalObject->LoadEngineeringCalMode(RF_ENG_CAL_SERIAL);  //one pin at a time

        pCalList = pCalObject->GetPortList( RFSetup, RF_AUTOCAL_POWER_SENSOR, RF_FREQUENCY_LIST_WITH_DIAGNOSTIC, pFFFMap); //&(RFMUXFunctions::MapFFFToOnePortPerModule) );
        UnsignedS numPinSets = pCalList->size();
        if(numPinSets < 1) cout << "CalScalarMeasure Cal Port List Has No Ports" << endl;


     //----------------- 
     // LOOP PORTLIST
     //-----------------

     for( RFCalPortFreqList::iterator calListIter = pCalList->begin();
         calListIter != pCalList->end();
         ++calListIter )
      {
        TestFreqPortStructure calStruct = (*calListIter);
        // for single brick config RF_DIG_PORT_PAIR:
        srcPins = calStruct.Ports;
        adjPins = calStruct.AdjacentPorts;
        pairPins = calStruct.PairedPort;
        
        if (meterType == RF_LB_MTR)
            srcPins += pairPins;  //2 ports measured in || w. pwr sensors
        else if ((meterType == RF_DIG_PORT_PAIR) && (numBaseBricks == 2) && !DoSerialMeasure )    
        {   //2 loopback measurements in || on 2 brick system; single loopback on single brick system
            StringS msrPin("Slot230_RF_");
            PinM msrPin1, msrPin2;
            srcPins += pairPins; //src ports 33+35
            IntS chanA = GetChanFromPinM(srcPins[0]);
            IntS chanB = GetChanFromPinM(srcPins[1]);
            if (chanA%2 == 0)
            {
                msrPin1 = msrPin + (chanA-1).GetText();
                msrPin2 = msrPin + (chanB-1).GetText();
            }
            else
            {
                msrPin1 = msrPin + (chanA+1).GetText();
                msrPin2 = msrPin + (chanB+1).GetText();
            }                 
            pairPins =  msrPin1 + msrPin2; //msr ports 34+36            
        }    
//        else
//            std::cout<< "INFO: Single loopback enabled"<<std::endl;
            
        numPins = srcPins.GetNumPins();    
        RFMUX_TRACE_VAL(srcPins)
        RFMUX_TRACE_VAL(numPins)
        RFMUX_TRACE_VAL(adjPins)
        RFMUX_TRACE_VAL(pairPins)


        if(pairPins.GetNumPins() == 0)
        {
            std::cout<< "WARNING: Unable to retrieve pair pins for measurement "<<std::endl;
            continue;
        }           
        
        // protect against port number out of range
        int portNum1 = GetChanFromPinM(pairPins[0]); if(portNum1 < 33 || portNum1 > 64) portNum1 = 33;

        if(!RFMUXBase::isPortSelected(portNum1))
        {
        
            cout << "Port " << portNum1 << " not selected, skipping." << endl;
            continue;
        }

        // Busy Indicator when in Fails Only mode
        cout << " PIN:" << pairPins;
        DLOG_MESSAGE(0,"")

                RFMUX_TRACE_VAL(meterType)                           

                bool albPathConnected = false;
                    //------------------------
                    // Connect to Source Pins
                    //------------------------
                    if (!albPathConnected)
                    {
                        lastMeterType = meterType;
                        BoolS  isCon(false);
                        if(meterType!=RF_DIG_PORT_PAIR)
                        {
                            RFMUX_TRACE_COUT << "SourceConnect(..Incident ...)" << endl;
                            isCon = SourceConnect(
                                srcPins,
                                useALB,    // true=AutoCalLoadboard false=ManualCalLoadboard(srcPins[0])
                                lbDelay,   // Delay in seconds after loadboard connection
                                false,      // true skips the manual loadboard prompt to connect the power meter to srcPins[0]
                                false, // true prompts using the LED and Pushbutton on the Loadboard, false prompts using the dataviewer
                                meterType // RF_LB_MTR, = PowerMeter, RF_DIG = Digitizer, RF_DET = Detector
                            );
                        }
                        else
                        {
                            RFMUX_TRACE_COUT << "SourceConnectWPortPair(..LoopBack ...)" << endl;
                            isCon = SourceConnectWPortPair(
                                srcPins,
                                pairPins,
                                useALB,    // true=AutoCalLoadboard false=ManualCalLoadboard(srcPins[0])
                                lbDelay,   // Delay in seconds after loadboard connection
                                false,      // true skips the manual loadboard prompt to connect the power meter to srcPins[0]
                                false, // true prompts using the LED and Pushbutton on the Loadboard, false prompts using the dataviewer
                                meterType // RF_LB_MTR, = PowerMeter, RF_DIG = Digitizer, RF_DET = Detector
                            );
                        }
                        albPathConnected = isCon;                                              
                    }//albPathConnected

        //---------------
        // LOOP Tone Mode
        //---------------
        RFSetupModeS toneModesS[2];
        toneModesS[0] = RF_SOURCE_CW;
        toneModesS[1] = RF_SOURCE_2TONE;
        StringS toneModeStrings[2];
        toneModeStrings[0] = "1Tone";
        toneModeStrings[1] = "2Tone";
        for( UnsignedS toneModeIndex = 0; toneModeIndex < 1; ++toneModeIndex )
        {
            int toneModeNum = toneModeIndex + 1;
            RFSetupModeS toneMode =  toneModesS[toneModeIndex];

            RFToneS rfTone = (toneModeIndex==0) ? RF_TONE_1 : RF_TONE_2;
            RFMUX_TRACE_VAL(rfTone)

            //----------------
            // LOOP GenOptions
            //----------------

            //UnsignedS numGenOpt = RFDIAG.GetNumGeneratorOptions();
            for( UnsignedS muxMode = 1; muxMode <= 1; ++muxMode )
            {   // muxMode = 1 (PME mux mode); muxMode = 2 (PME split mode) 
                bool splitMode = muxMode - 1;  // always in mux mode during msr

                        //------------------------
                        // Define the Source Setup
                        //------------------------
                        RFResourceModeS RFMUXsrcMode = splitMode ? RF_PORTEXP_GEN_SPLIT : RF_GEN_SPLIT ;
                        StringS rfSetup("DSAcalSetup");
                        PinML srcModePins = srcPins;    //not using adj, only 2 src ports at a time                 
                        if(meterType!=RF_DIG_PORT_PAIR)
                        {
                            RFMUX_TRACE_COUT << "SourceDefineSetup()" << endl;
                            if( meterType==RF_LB_MTR )
                            {
                                RFDIAG.DefineSetup(rfSetup, srcModePins, toneMode, RFMUXsrcMode, 1); // The driver ignores m_GeneratorOption in the split case
                                RF.SelectSetup(rfSetup);
                                RFDIAG.ResolveSetup(rfSetup);
                            }                                
                               
                        }
                        else
                        {
                            RFMUX_TRACE_COUT << "SourceDefineSetupWPortPair()" << endl;
                            RFDIAG.DefineSetup(rfSetup, srcModePins, toneMode, RFMUXsrcMode, 1); // The driver ignores m_GeneratorOption in the split case
                            RF.DefineSetup(rfSetup, pairPins, RF_MEASURE);
                            RF.SelectSetup(rfSetup);
                            RF.ResolveSetup(rfSetup);
                        }
                        
                        if(RFDIAG.GetSetupResolved() == false) cout << " Error! Setup for Measuring the Source DSA could not be Resolved" << endl;
                    

                //----------------
                // Loop Frequency
                //----------------

                DLOG_MESSAGE(0,"")               
                                  
                int numFreqs = calStruct.FrequencyList.GetSize();

                for( freqIndex = 0; freqIndex < numFreqs; freqIndex++ )
                {
                    int freqNum = freqIndex + 1;
                    RFMUX_TRACE_VAL( freqNum)
                    

                    FloatM freqM = calStruct.FrequencyList[freqIndex];
                    FloatS freqS = freqM[SITE_1];
    
                    FloatS genFreqS = freqS;
                    freq = freqS;
                    
                    // Skip Frequencies non-selected frequencies
                    if((selectedFreq > 0.1) && (selectedFreq != freqS))
                    {
                        cout << "WARNING: Skipping non-selected Freq " << freqS << endl;
                        continue;
                    }                    
                    
                                        
                    IntS freqMHzNumS = (unsigned int)(freq / 1.0e6);
                    if(freqMHzNumS<1)
                    {
                        freqMHzNumS=1;
                    }
                    unsigned int freqMHzIndex = (unsigned int)(freq / 1.0e6) - 1;

                    //RFDIAG.SetDebug(RF_DEBUG_INFO);

                    // default DSA codes
                    IntS      MDsaInCode = -1;
                    IntS      RFMUXdsaCode = -1;
                    IntS      PDsaInCode = -1;
                    IntS      PDsaOutCode = -1;

                    RFMUXdsaCode = 0;
                    
                    //-----------------------
                    // Determine Source Level
                    //-----------------------
                    // Get the source path to use based on the dsa being calibrated
                    srcPath = RFMUXFunctions::getDSASrcPath( dsa);
                    RFMUX_TRACE_VAL( srcPath)

                    // Get the Level to Calibrate for Path and Frequency
                    FloatS nomPathLevelOutS = RFMUXFunctions::getSrcPathNomLevelOut( srcPath, freqS);
                    FloatS srcLevelS = nomPathLevelOutS - levelBelowNom  ;
                        
                    RFMUX_TRACE_VAL( nomPathLevelOutS)
                    RFMUX_TRACE_VAL( srcLevelS)

                    // Calculate the Generator level to acheive the source level
                    FloatS expGain =RFMUXFunctions::getSrcPathNomGain(srcPath, freqS, toneMode, 1);
                    FloatS expGenLevel = srcLevelS - expGain;
                    RFMUX_TRACE_VAL( expGain)
                    RFMUX_TRACE_VAL( expGenLevel)

                    // Make sure Generator doesn't go over +15dBm to acheive the source level
                    if(expGenLevel > +14.9)
                    {
                        // reduce the source level by the amount the generator would be over +15dBm
                        srcLevelS -= (expGenLevel - 14.9);
                        RFMUX_TRACE_COUT << "Expected Gen Level is " << expGenLevel << " so changed source output level to " << srcLevelS << " Expected Gain is " <<RFMUXFunctions::getSrcPathNomGain(srcPath, freqS, toneMode, 1) << endl;
                    }
                    RFMUX_TRACE_VAL( srcLevelS)            
    
                    //-------------------------
                    // Determine Calfactor Keys 
                    //-------------------------
                    int input = 0; // RF_MUXMOD_DSA_IN, RF_MUXMOD_DSA_OUT, RF_PORTMOD_DSA_IN or RF_PORTMOD_DSA_OUT
                    int portorModule = 0;
                    int portNum = GetChanFromPinM(srcPins[0]);
                    int msrPortNum = GetChanFromPinM(pairPins[0]);


                    FloatS albLossS = 10.0;
                    int prev_code = -1;
                    
                    //Wait Time Fun
                    //double code0Delay  = 0.1;
                    //double codeNDelay  = meterDelay; //meterDelay = 0.003

                    // clear calfactors
                    int numPorts = pairPins.GetNumPins();
                    int maxNumCodes = 64;
                    FloatS2D dsaCalFactors(numPorts, maxNumCodes, 0.0);


                            //-----------------------
                            // Get AutoLoadboard Loss
                            //-----------------------

                                IF_TESTER
                                {
                                    FloatM1D rfCfAlbAry(8,0.0);
                                    RF.ReadAutoCalLoadBoardFactors(srcPins[0], pairPins[0], RF_AUTOCAL_THRU_10DB, genFreqS, rfCfAlbAry, UTL_VOID);

                                    FloatM rfCfAlb = -20.0 * MATH.Log(MATH.Sqrt(rfCfAlbAry[2]*rfCfAlbAry[2] + rfCfAlbAry[3]*rfCfAlbAry[3])); //C2P
                                    albLossS = rfCfAlb[SITE_1];
                                }
                                RFMUX_TRACE_VAL(albLossS)
                            
                                FloatS IFDSAAtten = 0.0;  // for Incident path use
                                FloatS VecDSAAtten = 0.0; // for Incident path use
                                FloatS DUTDSAAtten = 0.0; // for Loopback Scalar path use
                                FloatS PathGnS(0.0);
                                     
                                FloatS msrLevel = 15.0;
    
                                //use FCParams to determine which filter combo to pick
                                const FCParams* fcParams;
                                const FCDigSettings * digSettingsArray;

                                if (RFMUXFunctions::GetDigSlots("WDSPDIG").any() || RFMUXFunctions::GetDigSlots("WDSP").any()) 
                                {
                                    fcParams = ParamsToDetermineFC_WDSP;
                                    digSettingsArray = RFMUXBase::GetAllDigParams().SourceCalDeltaGain;
                                }
                                else
                                {
                                    fcParams = ParamsToDetermineFC_DigHB;
                                    digSettingsArray = RFMUXBase::GetAllDigParams().SourceCalDeltaGain;
                                }
                                
                                int FilterCombo = REDDRAGON::REDDRAGON_SUPPORT::GetFilterComboFromParams(genFreqS, fcParams, true);
                                IFFilterCombo selectedCombo = filterCombos[FilterCombo - 1];
                                
                                //get dig settings for the chosen FilterCombo
                                const FCDigSettings * digSettings;
                                {
                                for (int i = 0; i < REDDRAGON::REDDRAGON_TOTAL_FILTER_COMBOS; i++)
                                    if (digSettingsArray[i].FilterComboNumber == FilterCombo)
                                    {
                                        digSettings = &digSettingsArray[i];
                                        break;
                                    }
                                }
                                
                                RF_FILTER_TYPE filterType;
                                double filterFrequencyIF; 
                                double diplexerFreq;
                                
                                //populate IF params based on filter combo used
                                REDDRAGON::REDDRAGON_SUPPORT::GetIFParamsFromFC(FilterCombo, filterFrequencyIF, filterType, diplexerFreq);
                                
                                
                                FloatS ifFltF = 200e6;
                                if (meterType==RF_DIG_PORT_PAIR)
                                {
                                    ifFltF = filterFrequencyIF;
                                }
                                
                                UnsignedS digNs = digSettings->Samples; // TODO FCSettingsDigHb[FC1, FC8] = 38400
                                FloatS digFltF = selectedCombo.dspFilterFrequency; // TODO FCSettingsDigHb[FC8] = BP_300MHZ
                                UnsignedS deciNs = digSettings->DeciSamples; // TODO FCSettingsDigHb[FC1, FC8] = 150
                                UnsignedS pwrAvg = 4;
                                UnsignedS deciRatio = digSettings->DecimationRatio; //6144;//8192; //digSettings->DecimationRatio
                                FloatS digFs = digSettings->ConverterRate; //2.4576e9; //digSettings->ConverterRate
                                FloatS carrierFreq = digSettings->LOOffset; // 1.875e6; // digSettings->LOOffset
                                                       
                                RFMUX_TRACE_VAL(digNs)
                                RFMUX_TRACE_VAL(digFltF)
                                RFMUX_TRACE_VAL(deciNs)
                                RFMUX_TRACE_VAL(pwrAvg)
                                                          
                                if (meterType==RF_DIG || meterType == RF_DIG_PORT_PAIR)
                                {
                                         
                                     if (meterType!=RF_DIG_PORT_PAIR)
                                      {
                                         // Incident Path use of VecDSA

                                         PathGnS = RFMUXFunctions::getMsrIncidentPathNomGain(  RF_RCV_PATH_7, genFreqS); // Incident Receive Path  Gain[RF_RCV_PATH_7:Incident Baypass] that will be set in DigitizerIncidentSetup
                                         RFMUX_TRACE_VAL( PathGnS)
                                         RFMUX_TRACE_VAL( srcLevelS)

                                         VecDSAAtten = -( -12 - srcLevelS - (PathGnS - (15) ) );
                                         if( VecDSAAtten > 31.75 )
                                         {
                                            VecDSAAtten = 31.75;
                                            RFMUX_TRACE_COUT << "VecDSAAtten limited < 31.75 at level = " << srcLevelS << " at " << genFreqS << "Hz"  << endl;
                                         }
                                         if( VecDSAAtten < 0 )
                                         {
                                            VecDSAAtten = 0;
                                            RFMUX_TRACE_COUT << "VecDSAAtten limited to > 0 at level = " << srcLevelS << " at " << genFreqS << "Hz"  << endl;
                                         }
                                         RFMUX_TRACE_VAL( VecDSAAtten)
                                     }
                                     else
                                     {
                                         // Loopback Scalar Path use of DUTDSA

                                         PathGnS = RFMUXFunctions::getMsrPathNomGain(RF_RCV_PATH_4, genFreqS);
                                         RFMUX_TRACE_VAL( PathGnS)
                                         RFMUX_TRACE_VAL( srcLevelS)

                                         //FloatS albLossS = 10.0;
                                         FloatS digSweetSpotS = 4.0; //-15.0;
//                                         if (genFreqS<600e6)
//                                            digSweetSpotS = -20.0; //There is some kind of compression happening in IF chain
                                         if(FilterCombo == 17)
                                         {
                                             digSweetSpotS -= 12.0; // Underrange 10dB with filter combo 17 to avoid compression
                                         }
                                         else if(FilterCombo == 1)
                                         {
                                             digSweetSpotS = -20.0;
                                         }
                                         DUTDSAAtten = srcLevelS - albLossS + PathGnS - digSweetSpotS; // -( -12 - srcLevelS - (PathGnS - (15) ) ); 
                                         VecDSAAtten = -( -12 - srcLevelS - (PathGnS - (15) ) ); // for debug reference to the way it used to work


                                         if( DUTDSAAtten > 31.75 )
                                         {
                                            DUTDSAAtten = 31.75;
                                            RFMUX_TRACE_COUT << "DUTDSAAtten limited < 31.75 at level = " << srcLevelS << " at " << genFreqS << "Hz"  << endl;
                                         }
                                         if( DUTDSAAtten < 0 )
                                         {
                                            DUTDSAAtten = 0;
                                            RFMUX_TRACE_COUT << "DUTDSAAtten limited to > 0 at level = " << srcLevelS << " at " << genFreqS << "Hz"  << endl;
                                         }
                                         RFMUX_TRACE_VAL( DUTDSAAtten)
                                     }
                                    
                                }
                                
                                FloatS2D dsaCals(srcPins.GetNumPins(), maxNumCodes, 0.0);
                                dsaCals = RFMUXBase::SourceMeasureGainLoopDSAs(
                                                           srcPins,       // Slot228_RF_<N> or Slot229_RF_<N>, or Slot228_RF_<N>+Slot228_RF_<M> ex: Slot228_RF2+Slot228_RF_4
                                                           pairPins,
                                                           rfTone,        // RF_TONE_1 or RF_TONE_2
                                                           srcPath,       // RF_SRC_PATH_1..19
                                                           srcLevelS,     //Set the source once, afterwards ignore
                                                           genFreqS,      // Hertz
                                                           meterDelay,    // Before Measurement
                                                           meterType,     // RF_LB_MTR, = PowerMeter, RF_DIG = digitizer, RF_DET = Detector
                                                           meterAvgN,     // Number of Digitizer or Detector readings averaged
                                                           RF_NOMINAL_CAL_FACTOR_ALL_SRC,     // RF_NOMINAL_CAL_FACTOR_NONE ...
                                                           expGain,        // Nominal or measured Gain Frequency at another level
                                                           settlingTime,
                                                           dsa,
                                                           digFs,
                                                           deciRatio,
                                                           deciNs,
                                                           pwrAvg,
                                                           srcLevelS,
                                                           DUTDSAAtten,
                                                           IFDSAAtten,
                                                           VecDSAAtten,
                                                           carrierFreq,
                                                           filterType,
                                                           ifFltF,
                                                           diplexerFreq,
                                                           digNs, 
                                                           digFltF,
                                                           1, 
                                                           DoDDC,
                                                           true //msrDSAcal
                                                           );
                                                   

                            for( int code = 0; code < maxNumCodes; code++ )
                            {
                                RFMUX_TRACE_COUT << "Code=" << code << endl;

                                //-----------------
                                // GET LIMITS
                                //-----------------
                                FloatS dlogTargetS = -0.5 * ((code / MATH.Pow(2, lsbBit)) * MATH.Pow(2, lsbBit));   // tolerance for step is step size +/- 0.5dB
                                FloatS dlogLoLimS  = dlogTargetS - nomTol;
                                FloatS dlogHiLimS  = dlogTargetS + nomTol;
                                FloatS dlogExS = 0.0;

                                //-----------------
                                // DATALOG
                                //-----------------

                                // comment string
                                commentString = "Calfactor: ScalarMsrDeltaDSAGain " + toneModeStrings[toneModeIndex] +  StringS(" MuxMode" ) + muxMode.GetText() 
                                + StringS(" DSA") + (IntS(dsa + 1)).GetText() + " SrcLvl=" + srcLevelS.GetText() 
                                + StringS("dBm Freq") + IntS(freqIndex + 1) + StringS("=") + freqMHzNumS.GetText() + StringS("MHz Code = ") 
                                + UnsignedS(code).GetText();

                              // Test ID
                              testID =  code + freqMHzIndex*1e3 + (splitMode)*1e7 + toneModeIndex*1e8;
                              // Pin loop added to dlog 2 ports 
                              for (int pinIdx = 0; pinIdx < numPorts; pinIdx++)
                              {
                                PinM dlogPin = pairPins[pinIdx];
                                portNum = GetChanFromPinM(dlogPin);
                                msrPortNum = portNum;

                                if (dsa==RF_PORTEXP_DSA)portorModule = portNum;
    
                                // calfactor
                                dsaCalFactors[pinIdx][code] = dsaCals[pinIdx][code];                               

                                // DLog Value
                                double dlogValue = dsaCalFactors[pinIdx][code];
                                if(IS_SIM)
                                {
                                    dlogValue = code * -0.5;
                                    dsaCalFactors[pinIdx][code] = dlogValue;
                                }

                                RFMUX_TRACE_COUT << "Code = " << code << " DeltaDSA = " << dlogValue << " dB" << endl;

                                // DLog
                                bool thisPass = false;
                                DLOG_VAL(testID,
                                         dlogPin,
                                         dlogValue,
                                         dlogTargetS,
                                         dlogLoLimS,
                                         dlogHiLimS,
                                         DLOG_SCALE_NONE,
                                         DLOG_UNIT_DB,
                                         commentString,
                                         3,
                                         STDF_RATIO_LINEAR);

                                //--------------------------------------------
                                // CONDITIONAL DATALOG DIFFERENTIAL DSA CODES
                                //--------------------------------------------
                                FloatS delta = dsaCalFactors[pinIdx][code];
                                if( code>0 && (code-prev_code == 1))
                                {
                                    delta -= dsaCalFactors[pinIdx][code-1]; //DLin code

                                    FloatS dlogTargetS = -0.5;
                                    FloatS dlogLoLimS  = dlogTargetS - 1.2;  //Glitch has to be larger than non-monotonic DSA steps, use 1.2dB as threshhold
                                    FloatS dlogHiLimS  = dlogTargetS + 1.2;

                                    if ( delta > dlogHiLimS || delta < dlogLoLimS )  // code pop, we want to fail this cal
                                    {
                                        //Debug hooks to dump the info for glitches
                                        FloatM2D timeDPrior_pwrAvgs = getTdAryPrior_pwrAvgs();
                                        FloatM2D timeDLast_pwrAvgs  = getTdAryLast_pwrAvgs();

                                        //Validate that the size of the TD arrays is correct before printing them
                                        BoolS contDbg = true;
                                                                                
                                        if (timeDPrior_pwrAvgs.GetSize(2) == 0)
                                            contDbg = false;
                                        if (timeDLast_pwrAvgs.GetSize(2) == 0)
                                            contDbg = false;                                    
                                        
                                        if (contDbg)
                                        {
                                            //Write TD and Spec arrays for debug analysis
                                            for (int p=0; p<pwrAvg; ++p)
                                            {
                                                IntS    codeInt  = code;
                                                StringS codeStr = codeInt.GetText();
                                                
                                                IntS    pwrInt  = p;
                                                StringS pAvgStr = pwrInt.GetText();
    
                                                StringS myFname = "/tmp/msrDsaGlitch_code_" + codeStr + "_pAvg_" + pAvgStr;
                                                
                                                StringS  fNameTdPrior = myFname + "_tdPrior.txt";
                                                FloatS1D tdPriors1d   = timeDPrior_pwrAvgs[SITE_1][p];
                                                WriteSVArray(tdPriors1d, fNameTdPrior, false, 0, 4); //binary? debug? precision
    
                                                StringS  fNameTdLast = myFname + "_tdLast.txt";
                                                FloatS1D tdLasts1d   = timeDLast_pwrAvgs[SITE_1][p];
                                                WriteSVArray(tdLasts1d, fNameTdLast, false, 0, 4); //binary? debug? precision
    
                                                FloatS1D specPriors1d = MATH.ComplexPowerFFT(tdPriors1d);
                                                FloatS1D specPriordBm = CONV.VoltsTodBm(MATH.Sqrt(specPriors1d/2.0), 50.0);
    
                                                StringS  fNamespecPrior = myFname + "_specPrior.txt";
                                                WriteSVArray(specPriordBm, fNamespecPrior, false, 0, 4); //binary? debug? precision
    
                                                FloatS1D specLasts1d = MATH.ComplexPowerFFT(tdLasts1d);
                                                FloatS1D specLastdBm = CONV.VoltsTodBm(MATH.Sqrt(specLasts1d/2.0), 50.0);
    
                                                StringS  fNameSpecLast = myFname + "_specLast.txt";
                                                WriteSVArray(specLastdBm, fNameSpecLast, false, 0, 4); //binary? debug? precision
                                                
                                            }
                                        }

                                        commentString = "DiffDSA: ScalarMsrDeltaDSAGain " + toneModeStrings[toneModeIndex] +  StringS(" muxMode" ) + muxMode.GetText()
                                        + StringS(" DSA") + (IntS(dsa + 1)).GetText() + " SrcLvl=" + srcLevelS.GetText()
                                        + StringS("dBm Freq") + IntS(freqIndex + 1) + StringS("=") + freqMHzNumS.GetText() + StringS("MHz Code = ")
                                        + UnsignedS(code).GetText();

                                        DLOG_VAL(testID,
                                                 dlogPin,
                                                 delta,
                                                 dlogTargetS,
                                                 dlogLoLimS,
                                                 dlogHiLimS,
                                                 DLOG_SCALE_NONE,
                                                 DLOG_UNIT_DB,
                                                 commentString,
                                                 3,
                                                 STDF_RATIO_LINEAR);
                                    }
                                }

                                //-----------------
                                // EXPANDED DATALOG
                                //-----------------

                                if(RFFunctions::ExpandedDatalog == true || thisPass == false)
                                {
                                    StringS dlogMessage =
                                       StringS("                                      Src Level      = ") + srcLevelS.GetText() + StringS(" dBm\n")
                                       + StringS("                                      Delta Code     = ") + IntS(code).GetText() + StringS("\n")
                                       + StringS("                                      Meas Delta DSA = ") + FloatS(dlogValue).GetText() + StringS(" dB\n");
                                    DLOG_MESSAGE(0, dlogMessage);
                                }

                                //-------------
                                // PLOT DATALOG
                                //-------------

                                if(selectedFreq != 0 || (selectedFreq == genFreqS))
                                {
                                    // The array has 64 possible codes
                                    gplotDeltaDSAS2D[0][code] = double(code);    // x-axis code
                                    gplotDeltaDSAS2D[portNum-32][code] = dlogValue;           // y-axis Path Gain factor
                                    gplotDeltaDSAS2D[gplotDeltaDSAWidth - 2][code] = double(dlogLoLimS);  // y-axis Lo Limit
                                    gplotDeltaDSAS2D[gplotDeltaDSAWidth - 1][code] = double(dlogHiLimS);  // y-axis hi limit

                                }
                                
                                //----------------------
                                // Characterization Data
                                //----------------------
                                if (collectCSVdata)
                                {
                                    // Set the Characterization Data
                                    // Note: There are calls to RFMUXBase::pcsvFile->SetNextHeadingData in SourceMeasureGain to get the Generator and Raw Power readings
                                    RFMUXBase::pcsvFile->SetNextHeadingData( "portNum ", portNum); 
                                    RFMUXBase::pcsvFile->SetNextHeadingData( "toneModeNum ", toneModeNum); 
                                    RFMUXBase::pcsvFile->SetNextHeadingData( "muxMode ", muxMode); 
                                    RFMUXBase::pcsvFile->SetNextHeadingData( "portorModule ", portorModule);                                 
                                    RFMUXBase::pcsvFile->SetNextHeadingData( "dsa ", dsa); 
                                    RFMUXBase::pcsvFile->SetNextHeadingData( "dsa+1 ", dsa+1);                                 
                                    RFMUXBase::pcsvFile->SetNextHeadingData( "input ", input);                                 
                                    RFMUXBase::pcsvFile->SetNextHeadingData( "freqNum ", freqNum); 
                                    RFMUXBase::pcsvFile->SetNextHeadingData( "freqS ", freqS); 
                                    RFMUXBase::pcsvFile->SetNextHeadingData( "nomPathLevelOutS ", nomPathLevelOutS);                                                                 
                                    RFMUXBase::pcsvFile->SetNextHeadingData( "levelBelowNom ", levelBelowNom);                                                                 
                                    RFMUXBase::pcsvFile->SetNextHeadingData( "srcPath ", (int)srcPath);                                                                
                                    RFMUXBase::pcsvFile->SetNextHeadingData( "expSrcGain ", expGain);                                 
                                    RFMUXBase::pcsvFile->SetNextHeadingData( "expGenLevel ", expGenLevel);                                                                 
                                    RFMUXBase::pcsvFile->SetNextHeadingData( "srcLevelS ", srcLevelS); 
                                    RFMUXBase::pcsvFile->SetNextHeadingData( "albLossS ", albLossS); 
    
                                    RFMUXBase::pcsvFile->SetNextHeadingData( "msrPortNum ", msrPortNum);
                                    RFMUXBase::pcsvFile->SetNextHeadingData( "DUTDSAAtten ", DUTDSAAtten); 
                                    RFMUXBase::pcsvFile->SetNextHeadingData( "VecDSAAtten ", VecDSAAtten); 
                                    RFMUXBase::pcsvFile->SetNextHeadingData( "expMsrPathGnS ", PathGnS);
                                    RFMUXBase::pcsvFile->SetNextHeadingData( "IFDSAAtten ", IFDSAAtten);  
                                    RFMUXBase::pcsvFile->SetNextHeadingData( "loOffset ", digSettings->LOOffset);
                                    RFMUXBase::pcsvFile->SetNextHeadingData( "filterType ", (unsigned int)filterType );  
                                    RFMUXBase::pcsvFile->SetNextHeadingData( "ifFltF ", ifFltF);  
                                    RFMUXBase::pcsvFile->SetNextHeadingData( "diplxF ", diplexerFreq);
                                    RFMUXBase::pcsvFile->SetNextHeadingData( "digFs ", digSettings->ConverterRate);
                                    RFMUXBase::pcsvFile->SetNextHeadingData( "digNs ", digNs);  
                                    RFMUXBase::pcsvFile->SetNextHeadingData( "digFltF ", digFltF);  
                                    RFMUXBase::pcsvFile->SetNextHeadingData( "DoDDC ", (bool)DoDDC);  
                                    RFMUXBase::pcsvFile->SetNextHeadingData( "deciRatio ", digSettings->DecimationRatio);
                                    RFMUXBase::pcsvFile->SetNextHeadingData( "deciNs ", deciNs);  
                                    RFMUXBase::pcsvFile->SetNextHeadingData( "pwrAvg ", pwrAvg);  
    
                                    RFMUXBase::pcsvFile->SetNextHeadingData( "code ", code);    
                                    RFMUXBase::pcsvFile->SetNextHeadingData( "dsaCalFactor ", dsaCalFactors[pinIdx][code]);                                 
                                    RFMUXBase::pcsvFile->SetNextHeadingData( "TargetS", dlogTargetS);                                 
                                    RFMUXBase::pcsvFile->SetNextHeadingData( "LoLimS", dlogLoLimS);                                 
                                    RFMUXBase::pcsvFile->SetNextHeadingData( "HiLimS", dlogHiLimS); 
                                    RFMUXBase::pcsvFile->SetNextHeadingData( "testID", testID); 
        
                                    // Write One row of Characterization Data to CSV file, Headings get written once
                                    RFMUXBase::pcsvFile->WriteHeadings();
                                    RFMUXBase::pcsvFile->WriteRowData();
                                }
                              } //for (pinIdx =0 ; 
                              prev_code = code;
                            } //for( int code=0;
                        
                        if (collectCSVdata) RFMUXBase::pcsvFile->ofs << endl;
                        // add pinLoop to process and store dsaCalfactors
                        for (int pinIdx=0; pinIdx<numPorts; pinIdx++)
                        {
                            portNum = GetChanFromPinM(srcPins[pinIdx]);
                            if (dsa==RF_PORTEXP_DSA) portorModule = portNum;                            
                            if (RFMUXBase::PostProcessCalFactors && dsa != RF_MUXMOD_DSA_IN)
                            {
                                int len = sizeof(dsaCalFactors[pinIdx])/sizeof(dsaCalFactors[pinIdx][0]);
                                FloatS2D calData(2, len, 0);
                                for (int i = 0; i < len; i++)
                                {
                                    calData[0][i] = i;
                                    calData[1][i] = dsaCalFactors[pinIdx][i];
                                }
                                
                                FloatS2D badCalPoints = RFFunctions::GetOutlierPoints(calData, 4, 0.5, false, StringS("Measure Cal DSA"));  
        
                                if (badCalPoints.GetSize() != 0)
                                {
                                    UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, "MeasureCalDeltaGainLoopDSAs: Outliers in Calfactors", NO_SITES, badCalPoints, __FILE__, __LINE__);
                                }   
                            }
                            // Busy Indicator when in Fails Only mode
                            cout << "."; 
                            DLOG_MESSAGE(0, "");
                            double calfactors[maxNumCodes];  //only 64 states in rfmux dsa - is it an issue?
                            for (int i=0; i<maxNumCodes; i++) calfactors[i] = dsaCalFactors[pinIdx][i];
                            // save calfactors - Note - Keys must be the same as specified in the rfmux CalObject
                            RFFactorTypeS factorTypeS = (RF_CALIBRATION_COEFFICIENT_TYPE)RFMUX_SCALAR_MEASURE_RF_DSA_DELTA_GAIN;
                            pCalObject->Set(factorTypeS, portorModule, muxMode, input, 0, 0, 0, 0, 0, freqS, calfactors);
                        } //for (int pinIdx=0;

                } // for( freqIndex = 0; freqIndex<numFreqs; freqIndex++)

            } // for( UnsignedS muxMode

        } // for( UnsignedS toneModeIndex

        RF.Terminate(srcPins);

      } // end for (calListIter

      // Busy Indicator when in Fails Only mode
      cout << "\n"; //Start new line of Busy Indicator when in Fails Only mode

    } // for(dsa = RF_PORTEXP_DSA;

        //------
        // PLOT
        //------
        
        PlotFileName = "RFMUX RF_CalScaMsr_Delta_Port_DSA @"+ selectedFreq.GetText() +"Hz";
        PlotTitle = "RFMUX RF Cal Sca Msr Delta DSA at Level1 @"+ selectedFreq.GetText() +"Hz";

        StringS TesterNameS = getenv("LTX_TESTER");
        plotFloatS2DArray(gplotDeltaDSAS2D, gplotDeltaDSAWidth, gplotDeltaDSALength, gplotDeltaDSAEmptyVal,
                          PlotFileName,                            // plotFileName,
                          PlotTitle,                               // plotTitle,
                          StringS("DSA Code"),                     // XLabel,
                          StringS("Delta DSA Cal Factor (dB)"),    // YLabel,
                          TesterNameS,                             // Series Description
                          StringS("RF_"),                          // SeriesPrefix,
                          true, 0, gplotDeltaDSASuffixS1D, enablePlot); // ShowGrid, LinesPointsStyle , SuffixArray, EnablePlot

    // Save Calfactors
    pCalObject->Save(false);

    // Close the CSV Characterization file
    if (collectCSVdata) RFMUXBase::pcsvFile->Close();    

    RFMUX_TRACE_COUT << "MeasureCalDeltaGainLoopDSAs(...) END" << endl;
    return;
} // MeasureCalDeltaGainLoopDSAs


//-------------------------------------------------------------------------------------------------
// Prerequisites:
// 1) Initialize - Serial Mode
// 2) LoadboardOpen
void RFMUXBase::SourceCalDeltaDigPot(
                       UnsignedS           startDigPotCode,       
                       UnsignedS           endDigPotCode,  
                       UnsignedS           refDigPotCode,                                   
                       UnsignedS           selectedGenOpt,     // In CalMode: 1 to Number of generator options, ignored in VrfMode
                       RFSrcPathS          srcPath,            // In CalMode: RF_SRC_PATH_1..19 , ignored in VrfMode
                       UnsignedS           selectedToneMode,   // 1=CW 1Tone or 2=2TONE
                       UnsignedS           selectedLevel,      // Source Level Number to perform DeltaPA
                       FloatS              levelBelowNom,      // test level below genLevel
                       BoolS               useALB,             // true=AutoCalLoadboard false=ManualCalLoadboard(srcPins[0])
                       FloatS              lbDelay,            // Delay in seconds after loadboard connection
                       BoolS               loop,               // true skips the manual loadboard prompt to connect the power meter to srcPins[0]
                       BoolS               usePushBut,         // true prompts using the LED and Pushbutton on the Loadboard, false prompts using the dataviewer
                       BoolS               adjActive,          // True=Active False=Disabled
                       FloatS              meterDelay,         // Before Measurement
                       RFFunctions::RFFunctionsMeterS   meterType, // RF_LB_MTR, = PowerMeter, RF_DIG = Digitizer, RF_DET = Detector
                       UnsignedS           meterAvgN,          // Number of Digitizer or Detector readings averaged
                       UnsignedS           selectedFreq,       // 0=Default=F1 else Fnum, from FFF
                       FloatS              nomTol,             // Test Tolerance: Hilim = Nom[code]+Tol, LoLim = Nom[code]-Tol
                       BoolS               enablePlot,         // True=Plot
                       BoolS               DoDDC               // True = for Digitizer measurements use DDC vs NonDDC (False)              
                      )
{
    RFMUX_TRACE_COUT << "\nSourceCalDeltaDigPot (  " << "startDigPotCode=" << startDigPotCode << ", endDigPotCode=" << endDigPotCode << ", refDigPotCode=" << refDigPotCode << ", selectedGenOpt=" << selectedGenOpt << ", srcPath=" << srcPath 
       << ", selectedToneMode="<< selectedToneMode << ", selectedLevel" << selectedLevel << ", levelBelowNom=" << levelBelowNom << ", useALB=" << useALB << ", lbDelay=" << lbDelay << ", loop" << loop << ", usePushBut" << usePushBut 
       << ", adjActive="<< adjActive << ", meterDelay=" << meterDelay << ", meterType=" << meterType << ", meterAvgN=" << meterAvgN << ", selectedFreq=" << selectedFreq << ", nomTol=" << nomTol 
       << ", enablePlot=" << enablePlot << ") ENTER" << endl;

    BoolS  inCalMode = true; // There is no Verify Mode.... True=CalMode False=VerifyMode
    RFSetupModeS toneMode = RF_SOURCE_CW; // RF_SOURCE_2TONE needed for DefineSetup and GetPortList
    RFSetupModeS RFSetup;
    StringS commentString;
    PinML srcPins;
    PinML adjPins;
    PinML pairPins;
    IntS numPins;
    int freqIndex;
    double freq;
    int testID = 0;
    double pathNomGain;
    RFCalPortFreqList *pCalList;
    StringS PlotFileName;
    StringS PlotTitle;
    StringS YLabel;
    double SaveStartTime = 0.0, SaveStopTime = 0.0, SaveDeltaTime = 0.0;

    bool calAllPorts = false;

    // Setup and Open a CSV characterization file
    pcsvFile->Open( "/tmp/RD_Cal_dPA_Characterization_Data.csv"); 
    pcsvFile->Clear();
   
    // Use DCV datalogger Base TestIDs
    pDatalogger->useRegistry(RFMUXCalRegistry);

    // Turn off the 6-8 GHz source in the REDDRAGON AutoLoadBoard
    // TODO: call when driver is fixed         RF.SetAutoCalLoadBoardExternalSourceOff();

    // Test title
    DLOG_TITLE("RFMUXCalScalarSource_dPA");
    
    if( DoDDC)
    {
        DLOG_MESSAGE(1, "DDC");
    }
    else
    {
        DLOG_MESSAGE(1, "Non-DDC");
    }


    RFSetup = RF_SOURCE_CW;
    StringS SetupModeString = "CW   ";


    // Clear Plots data
    for( int iw = 0; iw < gplotDeltaPAWidth; iw++ )
    {
        for( int il = 0; il < gplotDeltaPALength; il++ )
        {
            gplotDeltaPAS2D[iw][il] = gplotDeltaPAEmptyVal;
        }
    }

    // for now as an experiment change RD ref ports 25..32 calfactors (not PME)
    RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON); 
    UnsignedS numGenOpt = RFDIAG.GetNumGeneratorOptions();
    UTL_CAL_OBJECT*  pCalObjectRD = NULL; 
    pCalObjectRD = RFDIAG.GetCalObject(RF_SYSTEM_REDDRAGON);  
    RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX);   
        if (pCalObjectRD==NULL)
        {
            cout << " RD calObj not found!" << endl;
            return;   
        }
        
    //-----------------
    // GET PORT LIST
    //-----------------
        if (pCalObject==NULL)
        {
            cout << " PME calObj not found!" << endl;
            return;   
        }    
    if (!calAllPorts)
        pCalList = pCalObject->GetPortList(RFSetup, RF_AUTOCAL_POWER_SENSOR, RF_FREQUENCY_LIST_WITH_DIAGNOSTIC, &(RFMUXFunctions::MapFFFToOnePortPerRfmuxModule) );
    else
        pCalList = pCalObject->GetPortList(RFSetup, RF_AUTOCAL_POWER_SENSOR, RF_FREQUENCY_LIST_WITH_DIAGNOSTIC, &(RFMUXFunctions::MapFFFRemoveAboveMaxSourceFreq));
    UnsignedS numPinSets = pCalList->size();
    if(numPinSets < 1) cout << "CalScalarSource Cal Port List Has No Ports" << endl;
    PinM msrPinRD(UTL_VOID);                
     
    //-----------------
    // LOOP PORTLIST
    //-----------------

    for( RFCalPortFreqList::iterator calListIter = pCalList->begin();
         calListIter != pCalList->end();
         ++calListIter )
    {
        TestFreqPortStructure calStruct = (*calListIter);

        srcPins = calStruct.Ports;
        numPins = srcPins.GetNumPins();
        adjPins = calStruct.AdjacentPorts;
        pairPins = calStruct.PairedPort;  //CSV Added

        //---------------------------
        // Serial Test - one pin only
        //---------------------------
        PinM srcPin = srcPins[0];
        int portNum = GetChanFromPinM(srcPin);
        
        PinM msrPin = pairPins[0];
        int msrPortNum = GetChanFromPinM(msrPin);
        
        // Busy Indicator when in Fails Only mode
        cout << " PIN:" << portNum;
        DLOG_MESSAGE(0,"")

        
        //CSV we need to cal each leg of PA, so 2 per port module and just copy factors over to tie to port    
        // Skip ports that are not the A or B port in each module.  C&D CFs are just copied over at the bottom of the run.
        // As part of DLIN improvement there are certain levels/ freqs that merit all ports be cal'd.  Logic follow in the cal loops to determine.
        /*
        if( portNum>16 && !calAllPorts)
        {
            continue; 
        }
        */
         
        // Skip non-select module
        if(!RFMUXBase::isPortSelected(portNum)){
            cout << "Source port " << portNum << " not selected, skipping." << endl;
            continue;
        }
       
        //------------------------
        // Connect to Source Pins
        //------------------------
        BoolS  isCon(false);
                
        if(meterType!=RF_DIG_PORT_PAIR)
        {
            isCon = SourceConnect(
                srcPins,
                useALB,    // true=AutoCalLoadboard false=ManualCalLoadboard(srcPins[0])
                lbDelay,   // Delay in seconds after loadboard connection
                loop,      // true skips the manual loadboard prompt to connect the power meter to srcPins[0]
                usePushBut, // true prompts using the LED and Pushbutton on the Loadboard, false prompts using the dataviewer
                meterType // RF_LB_MTR, = PowerMeter, RF_DIG = Digitizer, RF_DET = Detector
            );
        }
        else
        {
            isCon = SourceConnectWPortPair(
                srcPins,
                pairPins,
                useALB,    // true=AutoCalLoadboard false=ManualCalLoadboard(srcPins[0])
                lbDelay,   // Delay in seconds after loadboard connection
                loop,      // true skips the manual loadboard prompt to connect the power meter to srcPins[0]
                usePushBut, // true prompts using the LED and Pushbutton on the Loadboard, false prompts using the dataviewer
                meterType // RF_LB_MTR, = PowerMeter, RF_DIG = Digitizer, RF_DET = Detector
            );
            msrPinRD = MapPMEpinToRDrefPinXseries(pairPins[0]);
        }
                        
        //---------------
        // LOOP Tone Mode
        //---------------
        RFSetupModeS toneModesS[2];
        toneModesS[0] = RF_SOURCE_CW;
        toneModesS[1] = RF_SOURCE_2TONE;
        StringS toneModeStrings[2];
        toneModeStrings[0] = "1Tone";
        toneModeStrings[1] = "2Tone";
        for( UnsignedS toneModeIndex = 0; toneModeIndex < 2; ++toneModeIndex )
        {
            int toneModeNum = toneModeIndex + 1;
            RFSetupModeS toneMode =  toneModesS[toneModeIndex];
            
            // Skip non-selected Tone Modes
            BoolS isSelectedToneMode = (selectedToneMode == (toneModeIndex + 1));
            if((selectedToneMode != 0) && !isSelectedToneMode)
            {
                RFMUX_TRACE_COUT << "WARNING: Skipping non-selected ToneMode " << toneMode << endl;
                continue;
            }

            RFToneS rfTone = (toneModeIndex==0) ? RF_TONE_1 : RF_TONE_2;

            //----------------
            // LOOP GenOptions
            //----------------
            for( UnsignedS genOpt = 1; genOpt <= numGenOpt; ++genOpt )
            {
                unsigned int genOptIndex = genOpt -1;

                // Skip non-selected Generator Option
                BoolS isSelectedGenOpt = (selectedGenOpt == genOpt);
                if((selectedGenOpt != 0) && !isSelectedGenOpt)
                {
                    RFMUX_TRACE_COUT << "WARNING: Skipping non-selected genOpt " << genOpt << endl;
                    continue;
                }

                //------------------------
                // Define the Source Setup
                //------------------------
                BoolS isDef(false);
                if(meterType!=RF_DIG_PORT_PAIR)
                {
                     isDef = SourceDefineSetup(
                       srcPins,   // Slot228_RF_<N> or Slot229_RF_<N>, or Slot228_RF_<N>+Slot228_RF_<M> ex: Slot228_RF2+Slot228_RF_4
                       adjPins,   // Slot228_RF_<N> or Slot229_RF_<N>, or Slot228_RF_<N>+Slot228_RF_<M> ex: Slot228_RF2+Slot228_RF_4
                       adjActive, // True=Active False=Disabled
                       toneMode,  // RF_SOURCE_CW, RF_SOURCE_2TONE needed for DefineSetup and GetKPortList
                       genOpt,   // 1 to RFDIAG.GetNumGeneratorOptions() RFGeneratorS genID=RFDIAG.GetGeneratorID(srcPort, RF_TONE_1/2)
                       meterType   // RF_LB_MTR, = PowerMeter, RF_DIG = Digitizer, RF_DET = Detector
                       );
                }
                else
                {
                     isDef = SourceDefineSetupWPortPair(
                       srcPins,   // Slot228_RF_<N> or Slot229_RF_<N>, or Slot228_RF_<N>+Slot228_RF_<M> ex: Slot228_RF2+Slot228_RF_4
                       adjPins,   // Slot228_RF_<N> or Slot229_RF_<N>, or Slot228_RF_<N>+Slot228_RF_<M> ex: Slot228_RF2+Slot228_RF_4
                       adjActive, // True=Active False=Disabled
                       pairPins,
                       toneMode,  // RF_SOURCE_CW, RF_SOURCE_2TONE needed for DefineSetup and GetKPortList
                       genOpt,   // 1 to RFDIAG.GetNumGeneratorOptions() RFGeneratorS genID=RFDIAG.GetGeneratorID(srcPort, RF_TONE_1/2)
                       meterType   // RF_LB_MTR, = PowerMeter, RF_DIG = Digitizer, RF_DET = Detector
                       );
                }

                // Sync Cal Levels to the Driver 
                int num_levels = SRC_PA_LVL_SZ;
                double Levels[SRC_PA_LVL_SZ];
                for (int lvl=0; lvl < num_levels; ++lvl)
                    Levels[lvl] = SRC_PA_CAL_LVLS[lvl];

                //----------------
                // Loop Levels
                //----------------
                for (int levelIndex = 0; levelIndex < num_levels; levelIndex++) 
                {
                    int levelNum = levelIndex+1;
                    FloatS levelS = Levels[levelIndex];

                    // Adjust levelS based on levelBelowNom
                    FloatS srcLevelS = levelS - levelBelowNom;

                    // Skip all but selected Level
                    bool isSelectedLevel = (selectedLevel==levelNum);
                    if( (selectedLevel!=0) && (selectedLevel!=levelNum) )
                    {
                        cout << "Skipping Non-Selected Level Number = " << levelNum << endl;
                        continue;
                    }
 
                    // Busy Indicator when in Fails Only mode
                    cout << " LEVEL:" << levelNum;
                    DLOG_MESSAGE(0,"")
 
                    //----------------
                    // Loop Frequency
                    //----------------
                    int numFreqs = calStruct.FrequencyList.GetSize();
                    for( freqIndex = 0; freqIndex < numFreqs; freqIndex++ )
                    {
                        int freqNum = freqIndex + 1;

                        // Skip all but selected frequency number
                        bool isSelectedFreq = (selectedFreq==freqNum);
                        if((selectedFreq != 0) && (selectedFreq!=freqNum) )
                        {
                            cout << "Skipping Non-Selected Frequency Number = " << freqIndex + 1 << endl;
                            continue;
                        }
                                              
                        FloatM freqM = calStruct.FrequencyList[freqIndex];
                        FloatS freqS = freqM[SITE_1];
                        
//                        //PME ref ports 25-32 need new calfactors when PME is installed
//                        if (!portExpInstalled || portNum < 25)
//                        {
//                            //180518 improves DLIN by calibrating all ports for Freqs>=4e9 at higher levels
//                            if (freqS<4.0e9)
//                            {
//                                calAllPorts = false;
//                                if(portNum>16)
//                                    continue;
//                            }
//                            else if (levelNum<5)
//                            {
//                                calAllPorts = false;
//                                if(portNum>16)
//                                    continue;
//                            }
//                            else
//                                calAllPorts = true;
//                        } // end if (!portExpInstalled || portNum < 25)  
                       
                        FloatS genFreqS = freqS;
                        FloatM1D genFreqM1D( numPins, freqM);
                        freq = freqS;
                        IntS freqMHzNumS = (unsigned int)(freq / 1.0e6);
                        if(freqMHzNumS<1)
                        {
                            freqMHzNumS=1;
                        }
                        unsigned int freqMHzIndex = (unsigned int)(freq / 1.0e6) - 1;

                        //-----------------------
                        // Get AutoLoadboard Loss
                        //-----------------------
                         FloatS albLoss = 10.0;
                         IF_TESTER
                         {
                             FloatM1D rfCfAlbAry(8,0.0);
                             RF.ReadAutoCalLoadBoardFactors( srcPins[0], pairPins[0], RF_AUTOCAL_THRU_10DB, genFreqS, rfCfAlbAry, UTL_VOID);

                             FloatM rfCfAlb = -20.0 * MATH.Log( MATH.Sqrt(rfCfAlbAry[2]*rfCfAlbAry[2] + rfCfAlbAry[3]*rfCfAlbAry[3]) );  //C2P
                             albLoss = rfCfAlb[SITE_1];
                         }
                        RFMUX_TRACE_VAL( albLoss) 
                                 
                        // clear PA Calfactors
                        double paCalFactors[256] {0.0};
                        //for( int i = 0; i < 256; i++ )
                        //{
                        //    paCalFactors[i] = 0.0;
                        //}

                        FloatS srcGainCodeRef = 0;
                        FloatM1D SrcGainRefS1D;
                        
                        //unsigned short startCode = REDDRAGON_DATA::SRC_PA_MIN_CODE;

                        //-----------
                        // LOOP CODES
                        //-----------
                        FloatS IFDSAAtten(0.0);
                        FloatS PathGnS(0.0);
                        FloatS VecDSAAtten(0.0);
                        int dbDownCode = 0;
                        for( int codeIndex = 0; codeIndex <= 255; ++codeIndex )
                        {
                            int code = codeIndex;
                            RFMUX_TRACE_COUT << "Testing DigiPot Code... " << code << endl;
                            
                            // only measure code 0 and from startDigPotCode to endDigPotCode 
                            if( (code!=refDigPotCode) && ((code<startDigPotCode)||(code>endDigPotCode)) )  //CV changed logic... (code!=0) && 
                            {
                                //printf( "Code outside of range to cal ");
                                continue;
                            }

                            //-------------------------
                            // Measure Source Path Output with PA=0
                            //-------------------------
                            FloatS1D srcGainS1D(1, 0.0);

                            //-----------------------------------------------
                            // Get the expected gain for this path at this frequency
                            //-----------------------------------------------

                            FloatS expGain; // = getSrcPathNomGain(srcPath, genFreqS, toenMode, genOptS);
//                            FloatM1D expGainM1D =  getSrcPathGainCalfactors(  srcPins, srcPath, toneModeNum, genOpt,levelNum, freqS);                                 
 
                            expGain = GetRDSrcPathGainCalfactor(portNum, srcPath, toneModeNum, genOpt, freqS); //expGainM1D[SITE_1][0];

                            // Make sure Generator doesn't go over +15dBm to acheive the source level
                            // in nominal mode need to reduce srcLevel by nominalLoss (since driver will incr level by nominal loss)
                            FloatS nomGain = RFMUX::GetNominalPathLoss(freqS, false);
                            RFMUX_TRACE_VAL(nomGain);
                            
                            FloatS expGenLevel = srcLevelS - expGain;
                            if(expGenLevel > +14.9)
                            {
                                // reduce the source level by the amount the generator would be over +15dBm
                                srcLevelS -= (expGenLevel - 14.9);
                                RFMUX_TRACE_COUT << "Expected Gen Level is " << expGenLevel << " so changed source output level to " << srcLevelS << " Expected Gain is " << expGain << endl;
                            }
                                
                            float execTimeSetup, execTimeMeasure;
                            
                            //CSV additions 9/6/2019; we need to add the proper defines for measure when using RF DIG
                            if (meterType==RF_DIG || meterType == RF_DIG_PORT_PAIR)
                            {

                                 PathGnS = RFMUXFunctions::getMsrPathNomGain(RF_RCV_PATH_4, genFreqS);
                                 RFMUX_TRACE_COUT << "Receive PATH Gain = " << PathGnS << endl; 
                                 
                                 //use FCParams to determine which filter combo to pick
                                 const FCParams* fcParams;
                                 const FCDigSettings * digSettingsArray;
                                 if (RFMUXFunctions::GetDigSlots("WDSPDIG").any() || RFMUXFunctions::GetDigSlots("WDSP").any())
                                 {
                                     fcParams = ParamsToDetermineFC_WDSP;
                                     digSettingsArray = RFMUXBase::GetAllDigParams().SourceCalDeltaDigPot;;
                                 }
                                 else
                                 {
                                     fcParams = ParamsToDetermineFC_DigHB;
                                     digSettingsArray = RFMUXBase::GetAllDigParams().SourceCalDeltaDigPot;;
                                 }
                                 
                                 int FilterCombo = REDDRAGON::REDDRAGON_SUPPORT::GetFilterComboFromParams(genFreqS, fcParams, true);
                                 IFFilterCombo selectedCombo = filterCombos[FilterCombo - 1];                                   
                                 
                                 //FloatS VecDSAAtten = -( -12 - srcLevelS - (PathGnS - (15)) + 10.0  );  //CV added 10.0 to account for ALB 10dB pad
//                               VecDSAAtten = ( srcLevelS - albLoss ) + PathGnS - 11.0;  //CV -10.0 to account for ALB 10dB pad; +11.0dBm is the DIG full scale target
                                 FloatS digSweetSpotS = 4.0; //-15.0;
//                                 if (genFreqS<600e6)
//                                    digSweetSpotS = -20.0; //There is some kind of compression happening in IF chain
                                 if(FilterCombo == 17)
                                 {
                                     digSweetSpotS -= 16.0; // Underrange 10dB with filter combo 17 to avoid compression
                                 }
                                 else if(FilterCombo == 1)
                                 {
                                     digSweetSpotS = -20.0;
                                 }
                                 VecDSAAtten = ( srcLevelS - albLoss ) + PathGnS - digSweetSpotS;  //CV -10.0 to account for ALB 10dB pad; +11.0dBm is the DIG full scale target
                                 RFMUX_TRACE_COUT << "Desired Vector DSA= " << VecDSAAtten << endl;
                                    
                                    //Add in some more UTP averaging based on how far out the path gain is
                                dbDownCode = 0;  //Baseline averages (64 = 4 avgs)
                                /* TODO not necessary unless if investigation requires
                                    if (VecDSAAtten < -32.0 )
                                    dbDownCode = 121;  
                                    else if (VecDSAAtten < -18.0 )
                                    dbDownCode = 109;  
                                else if (VecDSAAtten < -12.0 )
                                    dbDownCode = 97;  
                                else if (VecDSAAtten < -6.0 )
                                     dbDownCode = 72;  
                                    else
                                         dbDownCode = dbDownCode;                                    
                                */
                                         
                                 // limit VecDSAAtten 
                                 if( VecDSAAtten > 31.75 )
                                 {
                                    VecDSAAtten = 31.75;
                                    RFMUX_TRACE_COUT << "VecDSAAtten limited 31.75 for code " << code << "at level = " << srcLevelS << " at " << genFreqS << "Hz"  << endl;
                                 }
                                 if( VecDSAAtten < 0 )
                                 {
                                    IFDSAAtten = 0.0;
                                    VecDSAAtten = 0;
                                    RFMUX_TRACE_COUT << "VecDSAAtten limited to 0 for code " << code << "at level = " << srcLevelS << " at " << genFreqS << "Hz"  << endl;
                                 }
                                 RFMUX_TRACE_COUT << "IFDSAAtten=" << IFDSAAtten << ", VecDSAAtten=" << VecDSAAtten << ", UtpAvgs=" << dbDownCode << endl;
                                 
                                 execTimeSetup = 0.0;
                                 TIME.StartTimer();
                                 if(meterType!=RF_DIG_PORT_PAIR)    
                                 {
                                    RFMUX_TRACE_COUT << "RFFunctions::DigitizerIncidentSetup(  srcPins, srcLevelS, genFreqS, VecDSAAtten, IFDSAAtten, dbDownCode );" << endl;
                                    RFMUXFunctions::DigitizerIncidentSetup(  srcPins, srcLevelS, genFreqS, VecDSAAtten, IFDSAAtten, dbDownCode );
                                 }
                                 else
                                 {
                                    UnsignedS powAvg = 8;
                                                              
                                    //get digSettings for the selected FilterCombo
                                    const FCDigSettings * digSettings;
                                    
                                    for (int i = 0; i < REDDRAGON::REDDRAGON_TOTAL_FILTER_COMBOS; i++)
                                    {
                                        if (digSettingsArray[i].FilterComboNumber == FilterCombo)
                                        {
                                            digSettings = &digSettingsArray[i];
                                            break;
                                        }
                                    } 
                                                                                               
                                    RF_FILTER_TYPE filterType;
                                    double filterFrequencyIF;
                                    double diplexerFreq;
                                    
                                    //populate IF params based on filter combo used
                                    REDDRAGON::REDDRAGON_SUPPORT::GetIFParamsFromFC(FilterCombo, filterFrequencyIF, filterType, diplexerFreq);
                                    
                                    RFMUX_TRACE_COUT << "RFFunctions::DigitizerLoopbackSetup(  srcPins,pairPins, srcLevelS, genFreqS, VecDSAAtten, IFDSAAtten, dbDownCode,loOffset, filterType, ifFltF, diplxF, digFs, digNs, digFltF, doDDC, deciRatio, deciNs, powAvg);" << endl;
//                                    RFFunctions::DigitizerLoopbackSetup(srcPins, pairPins, srcLevelS, genFreqS, VecDSAAtten, IFDSAAtten, dbDownCode,
//                                                                        digSettings->LOOffset, filterType, filterFrequencyIF, diplexerFreq,
//                                                                        digSettings->ConverterRate, digSettings->Samples, selectedCombo.dspFilterFrequency, DoDDC, digSettings->DecimationRatio, digSettings->DeciSamples, powAvg);
                                    
                                    RFMUXFunctions::DigitizerLoopbackSetup(srcPins, pairPins, srcLevelS-albLoss+2*nomGain, genFreqS, VecDSAAtten, IFDSAAtten, dbDownCode,
                                                                        digSettings->LOOffset, filterType, filterFrequencyIF, diplexerFreq,
                                                                        digSettings->ConverterRate, digSettings->Samples, selectedCombo.dspFilterFrequency, DoDDC, digSettings->DecimationRatio, digSettings->DeciSamples, powAvg, 1, 0, msrPinRD);

                                 }
                                 execTimeSetup = TIME.StopTimer();
                                 RFMUX_TRACE_COUT << "SetupExecTime=" << execTimeSetup << endl;
                            } 
                            
                            double codeMinDelay  = 0.1;
                            if (meterType != RF_LB_MTR )
                                codeMinDelay = meterDelay;

                            /*
                            char* strDsaCodeMinDelay = getenv("RD_DEBUG_DSA_CODE_MIN_DELAY");
                            if( strDsaCodeMinDelay)
                            {
                                codeMinDelay  = strtod( strDsaCodeMinDelay, NULL);
                            }
                            */

                            // Measure the gain for this path and frequency
                            execTimeMeasure = 0.0;
                            TIME.StartTimer();
//                            srcGainS1D = RFFunctions::SourceMeasureGain(
                            srcGainS1D = RFMUXBase::SourceMeasureGain(
                               srcPins,       // Slot228_RF_<N> or Slot229_RF_<N>, or Slot228_RF_<N>+Slot228_RF_<M> ex: Slot228_RF2+Slot228_RF_4
                               rfTone,        // RF_TONE_1 or RF_TONE_2
                               srcPath,       // RF_SRC_PATH_1..19
                               (code==startDigPotCode ? srcLevelS : FloatS(-999.9)), // Set the source once, afterwards ignore
                               genFreqS,      // Hertz
                               -1,            // Mux DSA Input Code: 0..N, -1 Not Applicable
                               false,         // Mux Gain: True=Thru, False=Gain
                               -1,            // Mux DSA Output Code: 0..N, -1 Not Applicable
                               -1,            // Port DSA Input Code: 0..N, -1 Not Applicable
                               false,         // Mux Gain: True=Thru, False=Gain
                               code,          // Port PA Code: 1..255 -1=NoChange
                               -1,            // Port DSA Output Code:  0..N
                               (code==startDigPotCode ? FloatS(codeMinDelay) : FloatS(0.001)), // Before Measurement
                               meterType,     // RF_LB_MTR, = PowerMeter, RF_DIG = digitizer, RF_DET = Detector
                               meterAvgN,     // Number of Digitizer or Detector readings averaged
                               RF_NOMINAL_CAL_FACTOR_ALL_SRC,     // RF_NOMINAL_CAL_FACTOR_NONE ...
                               expGain,       // Nominal or measured Gain Frequency at another level
                               genOpt, 
                               pairPins,
                               DoDDC
                               );
                            execTimeMeasure = TIME.StopTimer(); 
                            RFMUX_TRACE_COUT << "MeasureExecTime=" << execTimeMeasure << endl;

                            if (code>startDigPotCode)
                                srcGainS1D += (-srcLevelS - 999.9);

                            double srcGainCode = srcGainS1D[0];
                            paCalFactors[code] = srcGainCode;

                            //-----------------
                            // GET LIMITS
                            //-----------------
                            FloatS dlogTargetS = (code<190) ? -0.0003*(190-code)*(190-code) : 0.0; //0;   // tolerance for step is step size +/- 0.5dB
                            FloatS dlogLoLimS  = dlogTargetS - nomTol;
                            FloatS dlogHiLimS  = dlogTargetS + nomTol;

                            //----------------------
                            // Characterization Data
                            //----------------------
                            // Set the Characterization Data
                            // Note: There are calls to pcsvFile->SetNextHeadingData in SourceMeasureGain to get the Generator and Raw Power readings
                            pcsvFile->SetNextHeadingData( "portNum ", portNum); 
                            pcsvFile->SetNextHeadingData( "toneModeNum ", toneModeNum); 
                            pcsvFile->SetNextHeadingData( "genOpt ", genOpt); 
                            pcsvFile->SetNextHeadingData( "levelNum ", levelNum); 
                            pcsvFile->SetNextHeadingData( "levelS ", levelS); 
                            pcsvFile->SetNextHeadingData( "levelBelowNom ", levelBelowNom);  
                            pcsvFile->SetNextHeadingData( "expGain ", expGain);                                 
                            pcsvFile->SetNextHeadingData( "expGenLevel ", expGenLevel);                                 
                            pcsvFile->SetNextHeadingData( "srcLevelS ", srcLevelS);                                 
                            pcsvFile->SetNextHeadingData( "albLoss ", albLoss); 

                            pcsvFile->SetNextHeadingData( "msrPortNum ", msrPortNum);
                            pcsvFile->SetNextHeadingData( "expMsrPathGnS ", PathGnS);
                            pcsvFile->SetNextHeadingData( "VecDSAAtten ", VecDSAAtten);
                            pcsvFile->SetNextHeadingData( "IFDSAAtten ", IFDSAAtten);
                            pcsvFile->SetNextHeadingData( "dbDownCode ", dbDownCode);
                                                            
                            pcsvFile->SetNextHeadingData( "srcGainCode ", srcGainCode);                                 
                            pcsvFile->SetNextHeadingData( "srcGainCodeRef ", srcGainCodeRef);                                 
                            pcsvFile->SetNextHeadingData( "freqNum ", freqNum); 
                            pcsvFile->SetNextHeadingData( "freqS ", freqS); 
                            pcsvFile->SetNextHeadingData( "code ", code);                                 
                            pcsvFile->SetNextHeadingData( "paCalFactors[code] ", paCalFactors[code]);                                 
                            pcsvFile->SetNextHeadingData( "dlogTargetS", dlogTargetS);                                 
                            pcsvFile->SetNextHeadingData( "dlogLoLimS", dlogLoLimS);                                 
                            pcsvFile->SetNextHeadingData( "dlogHiLimS", dlogHiLimS); 
                            pcsvFile->SetNextHeadingData( "testID", testID); 
                            pcsvFile->SetNextHeadingData( "execTimeSetup", execTimeSetup); 
                            pcsvFile->SetNextHeadingData( "execTimeMeasure", execTimeMeasure); 

                            // Write One row of Characterization Data to CSV file, Headings get written once
                            pcsvFile->WriteHeadings();
                            pcsvFile->WriteRowData();
                                
                        } //for( int code=0;
                                
                        //---------------------
                        //Post-Process the Data
                        //---------------------
                        
                        // SMOOTH Data out
                        double raw_gainCfs[256];  //For Dlog purposes store the raw power value
                        
                        int SMOOTH_SZ = 2;
                        int shiftBy = SMOOTH_SZ/2;
                        srcGainCodeRef = paCalFactors[refDigPotCode];  //Store the reference power
                        for( int codeIndex = 0; codeIndex <= 255; ++codeIndex )
                        {
                            int code = codeIndex;
                            raw_gainCfs[code] = paCalFactors[code];
                            
                            //Convert to true CF as previously was raw power
                            if( (code!=refDigPotCode) && ((code<startDigPotCode)||(code>endDigPotCode)) )
                                paCalFactors[code] = 0.0;
                            else
                                paCalFactors[code] -= srcGainCodeRef;
                        } //End For... CF calc wrt Ref Code                         

                        /*
                        double smoothed_paCfs[256];  //these are the smoothed calfactors
                        for( int codeIndex = shiftBy; codeIndex <= 255-SMOOTH_SZ; codeIndex++ )
                        {
                            float smooth_sum = 0.0;
                            
                            for (int idx = codeIndex-shiftBy; idx < codeIndex-shiftBy+SMOOTH_SZ; ++idx)
                            {
                                smooth_sum += paCalFactors[idx];
                            }                            
                            
                            smoothed_paCfs[codeIndex-shiftBy] = smooth_sum/SMOOTH_SZ;
                        } //End For... CF calc wrt Ref Code   
                        
                        for( int codeIndex = 255-SMOOTH_SZ-shiftBy; codeIndex <= 255; codeIndex++ )  //Stuff last SMOOTH_SZ elements
                        {
                            smoothed_paCfs[codeIndex] = paCalFactors[codeIndex]; 
                        } 
                        */

                        //-----------------
                        // DATALOG
                        //-----------------

                        // Datalog over codes
                        srcGainCodeRef = raw_gainCfs[refDigPotCode];  //Store the reference power
                        for( int codeIndex = 0; codeIndex <= 255; ++codeIndex )
                        {
                            int code = codeIndex;
                            // only dlog reference code and from startDigPotCode to endDigPotCode 
                            if( (code!=refDigPotCode) && ((code<startDigPotCode)||(code>endDigPotCode)) )
                            {
                                //printf( "Code outside of range to cal ");
                                continue;
                            }
                            double srcGainCode = raw_gainCfs[code];
                            
                            //-----------------
                            // GET LIMITS
                            //-----------------

                            FloatS dlogTargetS = (code<190) ? -0.0003*(190-code)*(190-code) : 0.0; //0;   // tolerance for step is step size +/- 0.5dB
                            FloatS dlogLoLimS  = dlogTargetS - nomTol;
                            FloatS dlogHiLimS  = dlogTargetS + nomTol;
                            
                            //Convert to true CF as previously was raw power
                            //paCalFactors[code] -= srcGainCodeRef;  //Did this above with smoother

                            // comment string
                            commentString = "Calfactor Src Sca PA Delta " + toneModeStrings[toneModeIndex].GetText() +"Tone GenOpt" + genOpt.GetText()  + " SrcLvl=" + srcLevelS.GetText() + StringS("dBm Freq") + IntS(freqIndex + 1) + StringS("=") + freqMHzNumS.GetText() + StringS("MHz Code = ") + UnsignedS(code).GetText();

                            // Test ID
                            testID = code + freqMHzIndex*1e3 + levelIndex*1e7 + genOptIndex*1e8 + toneModeIndex*1e9;

                            // DLog Value
                            double dlogValue = paCalFactors[code]; //srcGainCode - srcGainCodeRef
                            if(IS_SIM)
                            {
                                dlogValue = (code/255.0) * -0.1;
                            }

                            RFMUX_TRACE_COUT << "Code = " << code << " DeltaPA = " << dlogValue << " dB" << endl;

                            // DLog
                            bool thisPass = false;
                            DLOG_VAL(testID,
                                     srcPin,
                                     dlogValue,
                                     dlogTargetS,
                                     dlogLoLimS,
                                     dlogHiLimS,
                                     DLOG_SCALE_NONE,
                                     DLOG_UNIT_DB,
                                     commentString,
                                     3,
                                     STDF_RATIO_LINEAR);

                            //-----------------
                            // EXPANDED DATALOG
                            //------------------
                            if(RFFunctions::ExpandedDatalog == true || thisPass == false)
                            {
                                StringS dlogMessage =
                                     StringS("                                      Src Level      = ") + srcLevelS.GetText() + StringS(" dBm\n")
                                   + StringS("                                      Meas Ref Gain  = ") + FloatS(srcGainCodeRef).GetText() + StringS(" dB\n")
                                   + StringS("                                      Meas Out Gain  = ") + FloatS(srcGainCode).GetText() + StringS(" dBm\n")
                                   + StringS("                                      Code           = ") + IntS(code).GetText() + StringS("\n")
                                   + StringS("                                      Meas Delta PA  = ") + FloatS(dlogValue).GetText() + StringS(" dB\n");
                                DLOG_MESSAGE(0, dlogMessage);
                            }

                            //-------------
                            // PLOT DATALOG
                            //-------------
                            
                            // Default: freqNun1,levelNum1 else selectedFreq and/or selectedLevel
                            bool isDefaultFreqAndLevel         = ( (selectedFreq==0) && (selectedLevel==0) && (freqNum==1) && (levelNum==1) );
                            bool isDefaultFreqAndSelectedLevel = ( (selectedFreq==0)       && (selectedLevel==levelNum) );
                            bool isSelectedFreqAndDefaultLevel = ( (selectedFreq==freqNum) && (selectedLevel==0) );
                            bool isSelectedFreqAndLevel        = ( (selectedFreq==freqNum) && (selectedLevel==levelNum) );
                            if( isDefaultFreqAndLevel || isDefaultFreqAndSelectedLevel || isSelectedFreqAndDefaultLevel || isSelectedFreqAndLevel 
                              )
                            {
                                // The array has 256 possible code
                                gplotDeltaPAS2D[0][code] = double(code );    // x-axis code
                                gplotDeltaPAS2D[portNum-8][code ] = dlogValue;           // y-axis Path Gain factor
                                gplotDeltaPAS2D[gplotDeltaPAWidth - 2][code ] = double(dlogLoLimS);  // y-axis Lo Limit
                                gplotDeltaPAS2D[gplotDeltaPAWidth - 1][code ] = double(dlogHiLimS);  // y-axis hi limit
                            }
                        } // for( int codeIndex = 0 ... Datalog section
 
                        // data separator
                        pcsvFile->ofs << endl;

                        // Busy Indicator when in Fails Only mode
                        cout << "."; 
                        DLOG_MESSAGE(0, "");
                        
                        if (true)
                        {
                            // for now as an experiment save calfactors for RD ref ports (25..32)
                            // save calfactor - Note - Keys must be the same as specified in the reddragon CalObject
                            RFFactorTypeS factorTypeS = (RF_CALIBRATION_COEFFICIENT_TYPE)REDDRAGON_SCALAR_SOURCE_DELTA_RF_PA_GAIN;
                            pCalObjectRD->Set(factorTypeS, portNum-8, levelNum, 0, 0, 0, 0, 0, 0, freqS, paCalFactors);
                            
//                            UnsignedS RDversion = RFDIAG.GetRFSystemVersion();
//                            
//                            if (RDversion != 6 && !calAllPorts)
//                            {
//                                pCalObject->Set(factorTypeS, portNum+8, levelNum, 0, 0, 0, 0, 0, 0, freqS, paCalFactors);  //Duplicate CFs for other leg of switch
//                                if(Trace) cout << "* Calfactors duplicated for ports " << portNum << " " << portNum+8 << " level " << levelNum << "and Freq " << freqS << "\n";
//                                pCalObject->Set(factorTypeS, portNum+16, levelNum, 0, 0, 0, 0, 0, 0, freqS, paCalFactors);  //Duplicate CFs for other leg of switch
//                                pCalObject->Set(factorTypeS, portNum+24, levelNum, 0, 0, 0, 0, 0, 0, freqS, paCalFactors);  //Duplicate CFs for other leg of switch
//                            }
                        } 
                    } // for( freqIndex = 0; ...
                  
                } // for( levelIndex ...

            } // for( UnsignedS genOpt ...

        } // for( UnsignedS toneModeIndex ...
        
        // Busy Indicator when in Fails Only mode
        cout << "\n"; //Start new line of Busy Indicator when in Fails Only mode
        RF.Terminate(srcPins);
    } // end for (calListIter
    
    //------
    // PLOT
    //------
    PlotFileName = "REDDRAGON_Port_RF_CalScaSrc_Delta_PA_Out_L" + selectedLevel.GetText() + "_F" + selectedFreq.GetText() ;
    PlotFileName += "_P";

    PlotTitle = "REDDRAGON Port RF Cal Sca Src Delta PA Level" 
        + ( selectedLevel==0 ? IntS(1).GetText() : selectedLevel.GetText() ) 
        + " Freq" 
        + ( selectedFreq==0 ? IntS(1).GetText() : selectedFreq.GetText() ) ;

    StringS TesterNameS = getenv("LTX_TESTER");
    plotFloatS2DArray(gplotDeltaPAS2D, gplotDeltaPAWidth, gplotDeltaPALength, gplotDeltaPAEmptyVal,
                      PlotFileName,                            // plotFileName,
                      PlotTitle,                               // plotTitle,
                      StringS("PA Code"),                     // XLabel,
                      StringS("Delta PA Cal Factor (dB)"),    // YLabel,
                      TesterNameS,                             // Series Description
                      StringS("RF_"),                          // SeriesPrefix,
                      true, 0, gplotDeltaPASuffixS1D, enablePlot); // ShowGrid, LinesPointsStyle , SuffixArray, EnablePlot

    // Save Calfactors
    pCalObject->Save(false);
    pCalObjectRD->Save(1,1,1);
    // Close the CSV Characterization file
    pcsvFile->Close();

    if(Trace) cout  << "SourceCalDeltaDigPot(...) END" << endl;
    return;
} // SourceCalDeltaDigPot


// Prerequisites
// DigitizerIncidentSetup() or DigitizerLoopbackSetup()
//-------------------------------------------------------------------------------------------------
FloatM1D RFMUXFunctions::DigitizerIncidentReadPower( PinML srcPins)
{  

    // Get Settings from DigitizerIncidentSetup() or DigitizerLoopbackSetup()
    FloatS loOffset = RFMUXFunctions::gLoOffset;               RFMUX_TRACE_VAL(loOffset)
    RFFilterTypeS filterType = RFMUXFunctions::gFilterType;    RFMUX_TRACE_VAL(filterType)  
    FloatS ifFltF = RFMUXFunctions::gIfFltF;                   RFMUX_TRACE_VAL(ifFltF)
    FloatS diplxF = RFMUXFunctions::gDiplxF;                   RFMUX_TRACE_VAL(diplxF)
    BoolS doDDC = RFMUXFunctions::gDoDDC;                      RFMUX_TRACE_VAL(doDDC)
    UnsignedS deciRatio = RFMUXFunctions::gDeciRatio;          RFMUX_TRACE_VAL(deciRatio) 
    UnsignedS deciNs = RFMUXFunctions::gDeciNs;                RFMUX_TRACE_VAL(deciNs)
    FloatS digFs = RFMUXFunctions::gDigFs;                     RFMUX_TRACE_VAL(digFs)
    UnsignedS digNs = RFMUXFunctions::gDigNs;                  RFMUX_TRACE_VAL(digNs)
    FloatS DigFF = RFMUXFunctions::gDigFF;                     RFMUX_TRACE_VAL(DigFF)
    IntS toneBin = RFMUXFunctions::gToneBin;                   RFMUX_TRACE_VAL(toneBin)
    FloatS digFltF = RFMUXFunctions::gDigFltF;                 RFMUX_TRACE_VAL(digFltF)
    UnsignedS powAvg = RFMUXFunctions::gPowAvg;                RFMUX_TRACE_VAL(powAvg)

    int numPins = srcPins.GetNumPins();
    FloatM1D powerM1D( numPins, -999.0);

    // NON-DDC Only 
    if( doDDC)
    {
        std::cout << "ERROR DigitizerIncidentReadPower call in DDC mode: File " << __FILE__ << " Line " << __LINE__ << std::endl;
        FloatM1D junk (1, 0.0);
        return(junk);
    }

    for (int pinIdx = 0; pinIdx < numPins; pinIdx++)
    {
        // Note: in loopback the measure pins are passed in as srcPins
        PinM msrPin = srcPins[pinIdx]; 
        
        clock_t s_t, r_t, e_t;
        s_t =  clock();
    
        // Measure 
       RFMUX_TRACE_COUT << "RF.StartMeasure( " << msrPin << ");" << endl;    
        RF.StartMeasure( msrPin);
    
        RF.SetTimeout(5.0);
     
        //IntS toneBin = BinNumberReal(MATH.Abs(loOffset), digFs, digNs);   //MATH.Round(MATH.Abs(loOffset)/DigFF);
        //toneBin = BinNumberReal(MATH.Abs(loOffset), digFs, digNs);   //MATH.Round(MATH.Abs(loOffset)/DigFF);
        //RFMUX_TRACE_VAL(toneBin)
        
        r_t =  clock();
        FloatM1D timeDomain;
       RFMUX_TRACE_COUT << "RF.ReadTimeDomain( " << msrPin << ", RF_DATA_RAW, timeDomain, UTL_VOID);" << endl;
        RF.ReadTimeDomain( msrPin, RF_DATA_RAW, timeDomain, UTL_VOID); 
        RFMUX_TRACE_VAL( timeDomain)  
        
        e_t =  clock();
       RFMUX_TRACE_COUT << "DigitizerIncidentReadPowerDDC convert time = " << (double)((r_t-s_t))/CLOCKS_PER_SEC 
                                    << " read time =" << (double)((e_t-r_t))/CLOCKS_PER_SEC 
                                    << " total time =" << (double)((e_t-s_t))/CLOCKS_PER_SEC  << "  ";
    
        if(timeDomain.GetSize()!=digNs*powAvg)
        {
            std::cout<<"ERROR invaid number of samples"<<std::endl;
            FloatM1D junk (1, 0.0);
            return(junk);
        }
        
        FloatM1D pfft(digNs/2+1,0.0);
        for(int i = 0;i<powAvg;++i)
        {
            pfft+=MATH.PowerFFT(timeDomain.Slice((int)(i*digNs), (int)(i*digNs + digNs -1)));
        }
        pfft/=(double)powAvg;
        RFMUX_TRACE_VAL(pfft)
       
        FloatM1D fd = CONV.VoltsTodBm(MATH.Sqrt(pfft/2.0), 50.0);
        RFMUX_TRACE_VAL(fd)
        FloatM tonePower = fd[toneBin];
        RFMUX_TRACE_VAL(tonePower)
        
        FloatM totPower = MATH.Sum(pfft.Slice(1, pfft.GetSize()-1));
        FloatM nPower = totPower-pfft[toneBin];
        FloatM tPowerPerBin = nPower/(pfft.GetSize()-2);
        FloatM snr = pfft[toneBin]/nPower;
        FloatM snrdB = 10.0*MATH.Log(snr + 1e-19);
        
        if(Trace)
        { 
            printf("SigPower = ");CONV.VoltsTodBm(MATH.Sqrt(pfft[toneBin]/2.0), 50.0).Print();
            printf("N Power Per Bin = ");CONV.VoltsTodBm(MATH.Sqrt(tPowerPerBin/2.0), 50.0).Print();
        }  
        powerM1D.SetValue(pinIdx, tonePower);
    } //for (int pinIdx = 0; pinIdx < numPins;
    
    RFMUX_TRACE_VAL( powerM1D )        
     
    return powerM1D;
    
} // DigitizerIncidentReadPower

// Prerequisites
// DigitizerIncidentSetup() or DigitizerLoopbackSetup()
//-------------------------------------------------------------------------------------------------
FloatM1D RFMUXFunctions::DigitizerIncidentReadPowerDDC( PinML srcPins)
{ 
    // Get Settings from DigitizerIncidentSetup() or DigitizerLoopbackSetup()
    FloatS loOffset = RFMUXFunctions::gLoOffset;               RFMUX_TRACE_VAL(loOffset) 
    RFFilterTypeS filterType = RFMUXFunctions::gFilterType;    RFMUX_TRACE_VAL(filterType)
    FloatS ifFltF = RFMUXFunctions::gIfFltF;                   RFMUX_TRACE_VAL(ifFltF)  
    FloatS diplxF = RFMUXFunctions::gDiplxF;                   RFMUX_TRACE_VAL(diplxF)  
    BoolS doDDC = RFMUXFunctions::gDoDDC;                      RFMUX_TRACE_VAL(doDDC)  
    UnsignedS deciRatio = RFMUXFunctions::gDeciRatio;          RFMUX_TRACE_VAL(deciRatio)  
    UnsignedS deciNs = RFMUXFunctions::gDeciNs;                RFMUX_TRACE_VAL(deciNs)  
    FloatS digFs = RFMUXFunctions::gDigFs;                     RFMUX_TRACE_VAL(digFs)  
    UnsignedS digNs = RFMUXFunctions::gDigNs;                  RFMUX_TRACE_VAL(digNs)  
    FloatS DigFF = RFMUXFunctions::gDigFF;                     RFMUX_TRACE_VAL(DigFF)  
    IntS toneBin = RFMUXFunctions::gToneBin;                   RFMUX_TRACE_VAL(toneBin)  
    FloatS digFltF = RFMUXFunctions::gDigFltF;                 RFMUX_TRACE_VAL(digFltF)  
    UnsignedS powAvg = RFMUXFunctions::gPowAvg;                RFMUX_TRACE_VAL(powAvg)    

    int numPins = srcPins.GetNumPins();
    FloatM1D powerM1D( numPins, -999.0);

    // DDC Only 
    if( !doDDC  )
    {
        std::cout << "ERROR DigitizerIncidentReadPowerDDC call in NON-DDC mode: File " << __FILE__ << " Line " << __LINE__ << std::endl;
        FloatM1D junk (1, 0.0);
        return(junk);
    }
    if( (toneBin!=0) )
    {
        std::cout << "ERROR DigitizerIncidentReadPowerDDC toneBin is not 0: File " << __FILE__ << " Line " << __LINE__ << std::endl;
        FloatM1D junk (1, 0.0);
        return(junk);
    }
    
    for (int pinIdx = 0; pinIdx < numPins; pinIdx++)
    {
        // Note: in loopback the measure pins are passed in as srcPins
        PinM msrPin = srcPins[pinIdx]; 
        
        clock_t s_t, r_t, e_t;
        s_t =  clock();
    
        // Measure 
       RFMUX_TRACE_COUT << "RF.StartMeasure( " << msrPin << ");" << endl;     
        RF.StartMeasure( msrPin);
        RF.SetTimeout(5.0);
        
        r_t =  clock();
        FloatM1D timeDomain, timeDomainSim(UTL_VOID);
        if(IS_SIM)
          timeDomainSim.Resize(deciNs*powAvg*2, 0.1);
       RFMUX_TRACE_COUT << "RF.ReadTimeDomain( " << msrPin << ", RF_DATA_RAW, timeDomain, timeDomainSim);" << endl;
        RF.ReadTimeDomain( msrPin, RF_DATA_RAW, timeDomain, timeDomainSim);
        RFMUX_TRACE_VAL(timeDomain)   
        
        BoolM overRangeFlag;
        RF.ReadDigitizerOverrangeFlag( msrPin, overRangeFlag);
        if (overRangeFlag[SITE_1])
        {            
            std::cout << "RFMUXFunctions::DigitizerIncidentReadPowerDDC:**OVERRANGE Detected: File " << __FILE__ << " Line " << __LINE__ << std::endl;

            /* TODO : put back in once RedDragon <600MHz issues resolved
            std::cout << "**OVERRANGE Detected: File " << __FILE__ << " Line " << __LINE__ << std::endl;
            FloatM1D junk (1, 0.0);
            return(junk);
            */
        }
        
        e_t =  clock();
       RFMUX_TRACE_COUT << "DigitizerIncidentReadPowerDDC convert time = " << (double)((r_t-s_t))/CLOCKS_PER_SEC 
                                    << " read time =" << (double)((e_t-r_t))/CLOCKS_PER_SEC 
                                    << " total time =" << (double)((e_t-s_t))/CLOCKS_PER_SEC << "  ";
    
        UnsignedS tdSize = timeDomain.GetSize();
        if( tdSize != deciNs*powAvg*2)
        {
            std::cout << "ERROR invaid number of samples: File " << __FILE__ << " Line " << __LINE__ << std::endl;
            FloatM1D junk (1, 0.0);
            return(junk);
        }
        
        //*******************************************
        //Debug storage of new captures, last capture
        if (tdAryPrior_pwrAvgs.GetSize(1) != powAvg || tdAryPrior_pwrAvgs.GetSize(2) != 2*deciNs)
            tdAryPrior_pwrAvgs.Resize(powAvg, 2*deciNs, 0.0);
        if (tdAryLast_pwrAvgs.GetSize(1) != powAvg || tdAryLast_pwrAvgs.GetSize(2) != 2*deciNs)
            tdAryLast_pwrAvgs.Resize(powAvg, 2*deciNs, 0.0);
    
        //Store the "Last" capture as prior
        tdAryPrior_pwrAvgs    = tdAryLast_pwrAvgs;
        //*********************************************
        
        // Power Average
        FloatM1D pfft(deciNs,IS_SIM ? 1.0 : 0.0);
        RFMUX_TRACE_VAL(pfft) 
    
        for(int i = 0;i<powAvg;++i)
        {
            //RFMUX_TRACE_VAL(i)
            int beginN = (int)(i*deciNs*2);
            //RFMUX_TRACE_VAL(beginN)
            int endN   = (int)(i*deciNs*2 + deciNs*2 - 1);
            //RFMUX_TRACE_VAL(endN)
    
            FloatM1D tdSlice = timeDomain.Slice(beginN, endN);
    
            if (false)
            {
                FloatM maxVoltsDig = MATH.Max(tdSlice);
                printf("\t\t****DigVoltsPeak = "); maxVoltsDig.Print();
                //RFMUX_TRACE_VAL(tdSlice)
            }
    
            FloatM1D powerSlice = MATH.ComplexPowerFFT(tdSlice);
            pfft+=powerSlice;
            
            //Debug vars
            tdAryLast_pwrAvgs.SetValue(i, tdSlice);
    
        }
        pfft/=(double)powAvg;
        RFMUX_TRACE_VAL(pfft) 
       
       
        FloatM1D fd = CONV.VoltsTodBm(MATH.Sqrt(pfft/2.0), 50.0);
        RFMUX_TRACE_VAL(fd)
    
        FloatM tonePwr = fd[toneBin]; // toneBin=0
        RFMUX_TRACE_VAL(tonePwr)
    
        if(Trace)
        {
            FloatM totPower = MATH.Sum(pfft.Slice(0, pfft.GetSize()-1));
            FloatM nPower = totPower-pfft[toneBin];
            FloatM tPowerPerBin = nPower/(pfft.GetSize()-2);
            FloatM snr = pfft[toneBin]/nPower;
            //FloatM snrdB = 10.0*MATH.Log(snr + 1e-19);
    
            printf("totPower = "); totPower.Print();
            printf("nPower = "); nPower.Print();
            printf("totPower PerBin= "); tPowerPerBin.Print();
            printf("SigPower = ");CONV.VoltsTodBm(MATH.Sqrt(pfft[toneBin]/2.0), 50.0).Print();
            printf("N Power Per Bin = ");CONV.VoltsTodBm(MATH.Sqrt(tPowerPerBin/2.0), 50.0).Print();
        }
    
    /*
        // Tone Power
        FloatM tonePwr = CONV.VoltsTodBm(MATH.Sqrt( pfft[0]/2.0), 50.0 ); 
        RFMUX_TRACE_VAL(tonePwr)
        
    */        
        powerM1D.SetValue(pinIdx, tonePwr);
    } //for (int pinIdx = 0; pinIdx < numPins;
    
    RFMUX_TRACE_VAL( powerM1D )
    return powerM1D;
    
} // DigitizerIncidentReadPowerDDC


