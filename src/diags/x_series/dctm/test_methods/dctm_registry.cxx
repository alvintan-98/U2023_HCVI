//******************************************************************************
//
//  Module : dctm_registry.cxx
//  Purpose: Set up the diag registry pointer (aka Dlog pointer) for FX1
//  dctm cal, verify, or checker.
//
//  Created:  2008-04-10   B. White
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "dctm_registry.hxx"
#include "dctm_registry.mid"

#include "SetDcvDlog.cpp"       // Code for setDcvDlogPntrs()

DiagRegistry localRegistry[]
= {
//////////////////////////////////////////////////////////////////////////
// Title                                                          First     Last+1
// ------------------------------------------                    --------  --------

// dctm_cal_vfy 
{ "dctm_cal_vfy: TesterConfigurationChecks",                      10000000,   15000000 },
{ "dctm_cal_vfy: BoardIdentificationChecks",                      15000000,   20000000 },
{ "dctm_cal_vfy: BoardSafetyChecks",                              20000000,   25000000 },
{ "dctm_cal_vfy: TempLog",                                        25000000,   30000000 },
{ "dctm_cal_vfy: TRMDTemperatureControl",                         30000000,   38000000 },
{ "dctm_cal_vfy: DCPresent_HP3458A",                              38000000,   39000000 },
{ "dctm_cal_vfy: DCPresent_MeterCable",                           39000000,   40000000 },
{ "dctm_cal_vfy: DCSourceLinearityCalibratible",                  40000000,   50000000 },
{ "dctm_cal_vfy: DC_Meter",                                       50000000,   60000000 },
{ "dctm_cal_vfy: DC_MeterAndSourceLinearity",                     60000000,   70000000 },
{ "dctm_cal_vfy: DC_MeterLinearity",                              70000000,   80000000 },
{ "dctm_cal_vfy: DC_MeterAndSource",                              80000000,  100000000 },
{ "dctm_cal_vfy: DC_CMRR_DAC",                                   100000000,  120000000 },
{ "dctm_cal_vfy: DC_CommonMode",                                 120000000,  140000000 },
{ "dctm_cal_vfy: DC_CommonModeOffsetCalAfterLinearityCal",       140000000,  200000000 },
{ "dctm_cal_vfy: DC_Source",                                     200000000,  300000000 },
{ "dctm_cal_vfy: DC_SourceLinearityDNL2INL",                     300000000,  400000000 },
{ "dctm_cal_vfy: DC_SourceLinearityMC2INL",                      400000000,  500000000 },
{ "dctm_cal_vfy: DC_SourceLinearityDVM",                         500000000,  600000000 },
{ "dctm_cal_vfy: DC_SourceOffsetCalAfterLinearityCal",           600000000,  700000000 },
{ "dctm_cal_vfy: DC_SourceLinearityCompare",                     700000000, 1000000000 },

// AC Cal & Vfy
{ "dctm_cal_vfy: ACMeter_Amplitude",                            1000000000, 1050000000 },
{ "dctm_cal_vfy: ACSource_MainDACAmplitude",                    1050000000, 1100000000 },
{ "dctm_cal_vfy: ACSource_HarmonicDACAmplitude",                1100000000, 1150000000 },
{ "dctm_cal_vfy: ACSource_DiffOffset",                          1150000000, 1200000000 }, 
{ "dctm_cal_vfy: ACSource_ComModeDAC",                          1200000000, 1250000000 },
{ "dctm_cal_vfy: ACSource_NotchFilter",                         1250000000, 1300000000 },
{ "dctm_cal_vfy: ACSource_Harmonics",                           1300000000, 1350000000 },
{ "dctm_cal_vfy: ACNullMeter_Amplitude",                        1350000000, 1400000000 },
{ "dctm_cal_vfy: ACSource_CMRR",                                1400000000, 1450000000 },

// AC Vfy Only
{ "dctm_cal_vfy: ACSource_DiffAmplitudeImbalance",              1600000000, 1650000000 },
{ "dctm_cal_vfy: ACSource_Spectrum",                            1650000000, 1700000000 },
{ "dctm_cal_vfy: ACMeter_Spectrum",                             1700000000, 1750000000 },
{ "dctm_cal_vfy: ACNullMeter_Spectrum",                         1750000000, 1800000000 },

// AC Development Only
{ "dctm_cal_vfy: ACInstrument",                                 2000000000, 2100000000 },


// End dctm_cal_vfy

// dctm_ck
{ "dctm_ck: Alive_BoardID",                                       1000000,  2000000 },
{ "dctm_ck: Alive_EEProm",                                        2000000,  3000000 },
{ "dctm_ck: Alive_FPGA",                                          3000000,  4000000 },
{ "dctm_ck: Alive_Temperature",                                   4000000,  5000000 },
{ "dctm_ck: Alive_Registers",                                     5000000,  6000000 },
{ "dctm_ck: Alive_Memory",                                        6000000,  7000000 },
{ "dctm_ck: Alive_InternalVoltages",                              7000000,  8000000 },
{ "dctm_ck: Alive_CratePowerVoltages",                            8000000,  9000000 },
{ "dctm_ck: Ranges_DCSourceCoarseDac",                            9000000, 10000000 },
{ "dctm_ck: Ranges_DCSourceFineDac",                             10000000, 11000000 },
{ "dctm_ck: Ranges_DCSourceCommonModeDac",                       11000000, 12000000 },
{ "dctm_ck: Ranges_DCSourcePsuedoDiffOutput",                    12000000, 13000000 },
{ "dctm_ck: Ranges_DCSourceFullDiffOutput",                      13000000, 14000000 },
{ "dctm_ck: Differential_DCSourceCMRRDac",                       14000000, 15000000 },
{ "dctm_ck: Differential_DCSourceDigitalRamp",                   15000000, 16000000 },
{ "dctm_ck: Differential_DCSourceTrigger",                       16000000, 17000000 },
{ "dctm_ck: Differential_DCSourceNoise",                         17000000, 18000000 },
{ "dctm_ck: Differential_DCSourceSlewRateSettling",              18000000, 19000000 },
{ "dctm_ck: Differential_DCSourceClamps",                        19000000, 20000000 },
{ "dctm_ck: Differential_DCSourceBuckRefDac",                    20000000, 21000000 },
{ "dctm_ck: Differential_DCMeasureCMRR",                         21000000, 22000000 },
{ "dctm_ck: Differential_DCMeasureFilters",                      22000000, 23000000 },
{ "dctm_ck: Differential_DCMeasureTrigger",                      23000000, 24000000 },
{ "dctm_ck: Differential_DCMeasureClampedInputs",                24000000, 25000000 },
{ "dctm_ck: Differential_DCMeasureLinearity",                    25000000, 26000000 },
{ "dctm_ck: Differential_DCMeasureNoise",                        26000000, 27000000 },
{ "dctm_ck: Differential_DCMeasureRanges",                       27000000, 28000000 },
{ "dctm_ck: DCPaths_BackplaneRelayConnections",                  28000000, 29000000 },
{ "dctm_ck: DCPaths_CalBusRelayConnections",                     30000000, 31000000 },
{ "dctm_ck: DCPaths_AnalogBusRelayConnections",                  31000000, 32000000 },
{ "dctm_ck: DCPaths_OnboardRelayConnections",                    32000000, 33000000 },
{ "dctm_ck: DCPaths_CrossChannelRelayConnections",               33000000, 34000000 },
{ "dctm_ck: Paths_DUTIO",                                        34000000, 35000000 },
{ "dctm_ck: DCPresent_HP3458A",                                  35000000, 36000000 },
{ "dctm_ck: DCPresent_MeterCable",                               36000000, 37000000 },
{ "dctm_ck: TesterConfigurationChecks",                          37000000, 38000000 },
{ "dctm_ck: BoardSafetyChecks",                                  38000000, 39000000 },
{ "dctm_ck: Differential_DCSourceCurrentClamps",                 39000000, 40000000 },

{ "dctm_ck: ACMeter_Ranges",                                    100000000, 102000000 },
{ "dctm_ck: ACMeter_Clamp",                                     102000000, 104000000 },
{ "dctm_ck: ACMeter_InputImpedance",                            104000000, 106000000 },
{ "dctm_ck: ACMeter_AlternateClocking",                         106000000, 108000000 },
{ "dctm_ck: ACMeter_SyncBus",                                   108000000, 110000000 },
{ "dctm_ck: ACMeter_LowPassFilter",                             110000000, 112000000 },
{ "dctm_ck: ACMeter_Spectrum",                                  112000000, 114000000 },
{ "dctm_ck: ACMeter_Null_Spectrum",                             114000000, 117000000 },
{ "dctm_ck: ACMeter_CMRR",                                      117000000, 118000000 },
{ "dctm_ck: ACMeter_InputMode",                                 118000000, 120000000 },

{ "dctm_ck: ACSource_Ranges_SineDAC",                           150000000, 152000000 },
{ "dctm_ck: ACSource_Ranges_CorrectionDAC",                     152000000, 154000000 },
{ "dctm_ck: ACSource_Ranges_ComModeDAC",                        154000000, 156000000 },
{ "dctm_ck: ACSource_Ranges_ComModeTrimDAC",                    156000000, 158000000 },
{ "dctm_ck: ACSource_HarmonicCorrection",                       158000000, 162000000 },
{ "dctm_ck: ACSource_NotchFilter",                              162000000, 164000000 },
{ "dctm_ck: ACSource_LowPassFilter",                            164000000, 165000000 },
{ "dctm_ck: ACSource_SyncBus",                                  165000000, 166000000 },
{ "dctm_ck: ACSource_OutputImpedance",                          166000000, 168000000 },
{ "dctm_ck: ACSource_ShortCircuitCurrent",                      168000000, 170000000 },

{ "dctm_ck: ACLoopBack_Ranges",                                 200000000, 202000000 },
{ "dctm_ck: ACLoopBack_Source0",                                202000000, 204000000 },
{ "dctm_ck: ACLoopBack_SamplingRates",                          204000000, 206000000 },
{ "dctm_ck: ACLoopBack_FullDiffConnect",                        206000000, 208000000 },
{ "dctm_ck: ACLoopBack_PseudoDiffConnect",                      208000000, 210000000 },
{ "dctm_ck: ACLoopBack_DirectMode",                             210000000, 212000000 },
{ "dctm_ck: ACLoopBack_NullMode",                               212000000, 214000000 },
{ "dctm_ck: ACLoopBack_ComModeSource",                          214000000, 216000000 },
{ "dctm_ck: ACLoopBack_WithLoad",                               216000000, 218000000 },
{ "dctm_ck: ACLoopBack_Spectrum",                               218000000, 220000000 },
{ "dctm_ck: ACLoopBack_NullSourceConnect",                      220000000, 222000000 },

{ "dctm_ck: ACPaths_ShuntRelayConnections",                     222000000, 224000000 },
{ "dctm_ck: ACPaths_AnalogBusRelayConnections",                 224000000, 226000000 },
{ "dctm_ck: ACPaths_NullRelayConnections",                      226000000, 228000000 },

{ "dctm_ck: ACInstrument",                                      300000000, 310000000 },

// End dctm_ck


//////////////////////////////////////////////////////////////////////////
{ "", 0, 0 } // Array terminator
};


//------------------------------------------------------------------------------
tm_rslt dctm_registry::Execute( void )
{
   tm_rslt result = PASS;

   setDcvDlogPntrs(localRegistry);

   return result;
} // dctm_registry::Execute */

//------------------------------------------------------------------------------
void dctm_registry::MakeReady( EVt_MethodStages  )
{
} // dctm_registry::MakeReady */

//------------------------------------------------------------------------------
void dctm_registry::StartUp( void )
{
} // dctm_registry::StartUp */

//------------------------------------------------------------------------------
boolean dctm_registry::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // dctm_registry::ParamCheck */

//------------------------------------------------------------------------------
evm_ReturnValue dctm_registry::RTParamCheck( boolean &result )
{
   result = (( boolean )TRUE );  // default result; need to be replaced by programmer
   return ( 0 );  // default return; need to be replaced by programmer
} // dctm_registry::RTParamCheck */

//------------------------------------------------------------------------------
void dctm_registry::Reset( void )
{
} // dctm_registry::Reset */

//------------------------------------------------------------------------------
void dctm_registry::Release( void )
{
} // dctm_registry::Release */

//------------------------------------------------------------------------------
void dctm_registry::Help( void )
{
} // dctm_registry::Help */

//------------------------------------------------------------------------------
void dctm_registry::ProgramLoad( void )
{
} // dctm_registry::ProgramLoad */

//------------------------------------------------------------------------------
void dctm_registry::ProgramUnLoad( void )
{
} // dctm_registry::ProgramUnLoad */

//------------------------------------------------------------------------------
void dctm_registry::ProcessStart( void )
{
} // dctm_registry::ProcessStart */

//------------------------------------------------------------------------------
void dctm_registry::ProcessEnd( void )
{
} // dctm_registry::ProcessEnd */

//------------------------------------------------------------------------------
void dctm_registry::ResetRecover( void )
{
} // dctm_registry::ResetRecover */

//------------------------------------------------------------------------------
const char* dctm_registry::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // dctm_registry::CompileDate */


