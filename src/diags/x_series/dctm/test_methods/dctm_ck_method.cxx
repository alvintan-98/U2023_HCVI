
//******************************************************************************
//
//  Module : dctm_ck_method.cxx
//  Purpose: Source file for dctm_ck_method
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "dctm_ck.h"

#include "dctm_ck_method.h" 
//#include "dctm_ck_method.mid" 




bool dctm_ck_method::ParamCheck( void )
{
    return(( bool )TRUE );  // default return; need to be replaced by programmer
} // dctm_ck_method::ParamCheck */
evm_ReturnValue dctm_ck_method::RTParamCheck( bool &result ) 
{
    return( 0 );  // default return; need to be replaced by programmer
} // dctm_ck_method::RTParamCheck */
const char* dctm_ck_method::CompileDate( void )
{
    return( __DATE__ " " __TIME__ );
} // dctm_ck_method::CompileDate */
 
//------------------------------------------------------------------------------
tm_rslt dctm_ck_method::Execute( void )
{
    bool rtnBool   =   false;                  
  
    dctm_ck* pdctmChecker   =   new dctm_ck(); 
 
    pdctmChecker->UserSelected_SlotNums                                     =  UserSelected_SlotNums;
    pdctmChecker->UserSelected_ChannelNums                                  =  UserSelected_ChannelNums;
    pdctmChecker->UserSelected_RangeNums                                    =  UserSelected_RangeNums;
    pdctmChecker->UserSelected_SingleStepMode                               =  UserSelected_SingleStepMode;
    pdctmChecker->UserSelected_BreakInTestNum                               =  UserSelected_BreakInTestNum;
    pdctmChecker->BoardBaseLineNum                                          =  BoardBaseLineNum;

    pdctmChecker->UserSelected_Enable_AllTests                              =  UserSelected_Enable_AllTests;
    pdctmChecker->UserSelected_Enable_All_DCTests                           =  UserSelected_Enable_All_DCTests;
    pdctmChecker->UserSelected_Enable_All_ACTests                           =  UserSelected_Enable_All_ACTests;
    pdctmChecker->UserSelected_Enable_Alive_Temperature                     =  UserSelected_Enable_Alive_Temperature;
    pdctmChecker->UserSelected_Enable_Alive_Registers                       =  UserSelected_Enable_Alive_Registers;
    pdctmChecker->UserSelected_Enable_Alive_Memory                          =  UserSelected_Enable_Alive_Memory;
    pdctmChecker->UserSelected_Enable_Alive_InternalVoltages                =  UserSelected_Enable_Alive_InternalVoltages;
    pdctmChecker->UserSelected_Enable_Alive_CratePowerVoltages              =  UserSelected_Enable_Alive_CratePowerVoltages;
    pdctmChecker->UserSelected_Enable_Ranges_DCSourceCoarseDac              =  UserSelected_Enable_Ranges_DCSourceCoarseDac;
    pdctmChecker->UserSelected_Enable_Ranges_DCSourceFineDac                =  UserSelected_Enable_Ranges_DCSourceFineDac;
    pdctmChecker->UserSelected_Enable_Ranges_DCSourceCommonModeDac          =  UserSelected_Enable_Ranges_DCSourceCommonModeDac;
    pdctmChecker->UserSelected_Enable_Ranges_DCSourcePsuedoDiffOutput       =  UserSelected_Enable_Ranges_DCSourcePsuedoDiffOutput;
    pdctmChecker->UserSelected_Enable_Ranges_DCSourceFullDiffOutput         =  UserSelected_Enable_Ranges_DCSourceFullDiffOutput;
    pdctmChecker->UserSelected_Enable_Differential_DCSourceCMRRDac          =  UserSelected_Enable_Differential_DCSourceCMRRDac;
    pdctmChecker->UserSelected_Enable_Differential_DCSourceDigitalRamp      =  UserSelected_Enable_Differential_DCSourceDigitalRamp;
    pdctmChecker->UserSelected_Enable_Differential_DCSourceTrigger          =  UserSelected_Enable_Differential_DCSourceTrigger;
    pdctmChecker->UserSelected_Enable_Differential_DCSourceNoise            =  UserSelected_Enable_Differential_DCSourceNoise;
    pdctmChecker->UserSelected_Enable_Differential_DCSourceSlewRateSettling =  UserSelected_Enable_Differential_DCSourceSlewRateSettling;
    pdctmChecker->UserSelected_Enable_Differential_DCSourceBuckRefDac         =  UserSelected_Enable_Differential_DCSourceBuckRefDac;
    pdctmChecker->UserSelected_Enable_Differential_DCSourceCurrentClamps    =  UserSelected_Enable_Differential_DCSourceCurrentClamps;
    pdctmChecker->UserSelected_Enable_Differential_DCMeasureCMRR            =  UserSelected_Enable_Differential_DCMeasureCMRR;
    pdctmChecker->UserSelected_Enable_Differential_DCMeasureFilters         =  UserSelected_Enable_Differential_DCMeasureFilters;
    pdctmChecker->UserSelected_Enable_Differential_DCMeasureTrigger         =  UserSelected_Enable_Differential_DCMeasureTrigger;
    pdctmChecker->UserSelected_Enable_Differential_DCMeasureClampedInputs   =  UserSelected_Enable_Differential_DCMeasureClampedInputs;
    pdctmChecker->UserSelected_Enable_Differential_DCMeasureLinearity       =  UserSelected_Enable_Differential_DCMeasureLinearity;
    pdctmChecker->UserSelected_Enable_Differential_DCMeasureNoise           =  UserSelected_Enable_Differential_DCMeasureNoise;
    pdctmChecker->UserSelected_Enable_Differential_DCMeasureRanges          =  UserSelected_Enable_Differential_DCMeasureRanges;
    pdctmChecker->UserSelected_Enable_DCPaths_BackplaneRelayConnections     =  UserSelected_Enable_DCPaths_BackplaneRelayConnections;
    pdctmChecker->UserSelected_Enable_DCPaths_CalBusRelayConnections        =  UserSelected_Enable_DCPaths_CalBusRelayConnections;
    pdctmChecker->UserSelected_Enable_DCPaths_AnalogBusRelayConnections     =  UserSelected_Enable_DCPaths_AnalogBusRelayConnections;
    pdctmChecker->UserSelected_Enable_DCPaths_OnboardRelayConnections       =  UserSelected_Enable_DCPaths_OnboardRelayConnections;
    pdctmChecker->UserSelected_Enable_DCPaths_CrossChannelRelayConnections  =  UserSelected_Enable_DCPaths_CrossChannelRelayConnections;
    pdctmChecker->UserSelected_Enable_Paths_DUTIO                           =  UserSelected_Enable_Paths_DUTIO;
    pdctmChecker->UserSelected_Enable_DCPresent_HP3458A                     =  UserSelected_Enable_DCPresent_HP3458A;
    pdctmChecker->UserSelected_Enable_DCPresent_MeterCable                  =  UserSelected_Enable_DCPresent_MeterCable;

    pdctmChecker->UserSelected_FactoryTestMode                              =  UserSelected_FactoryTestMode;
    pdctmChecker->UseTestTool                                               =  UseTestTool;
    pdctmChecker->EnableLowFrequencyNoiseTest                               =  EnableLowFrequencyNoiseTest;
    pdctmChecker->EnableNoisePlots                                          =  EnableNoisePlots;
    pdctmChecker->Plot_AC_Meter_Ranges                                      =  Plot_AC_Meter_Ranges;
    pdctmChecker->Plot_AC_Meter_AlternateClocking                           =  Plot_AC_Meter_AlternateClocking;
    pdctmChecker->Plot_AC_Meter_SyncBus                                     =  Plot_AC_Meter_SyncBus;
    pdctmChecker->Plot_AC_Meter_LowPassFilter                               =  Plot_AC_Meter_LowPassFilter;
    pdctmChecker->Plot_AC_Meter_Spectrum                                    =  Plot_AC_Meter_Spectrum;
    pdctmChecker->Plot_AC_Meter_InputMode                                   =  Plot_AC_Meter_InputMode;
    pdctmChecker->Plot_AC_SourceRangesSineDAC                               =  Plot_AC_SourceRangesSineDAC;
    pdctmChecker->Plot_AC_SourceRangesCorrectionDAC                         =  Plot_AC_SourceRangesCorrectionDAC;
    pdctmChecker->Plot_AC_SourceHarmonicCorrection                          =  Plot_AC_SourceHarmonicCorrection;
    pdctmChecker->Plot_AC_SourceNotchFilterFFT                              =  Plot_AC_SourceNotchFilterFFT;
    pdctmChecker->Plot_AC_SourceNotchFilterFreqResponse                     =  Plot_AC_SourceNotchFilterFreqResponse;
    pdctmChecker->Plot_AC_LoopBack_NullMode                                 =  Plot_AC_LoopBack_NullMode;
    pdctmChecker->Plot_AC_LoopBack_Spectrum                                 =  Plot_AC_LoopBack_Spectrum;
    pdctmChecker->Plot_AC_Source_LowPassFilterFreqResponse                  =  Plot_AC_Source_LowPassFilterFreqResponse;
    pdctmChecker->Parameter_SimDataAvailable                                =  Parameter_SimDataAvailable;
    pdctmChecker->DumpTestNameListToDataView                                =  DumpTestNameListToDataView;

    pdctmChecker->UserSelected_Enable_ACMeter_Ranges                        =  UserSelected_Enable_ACMeter_Ranges;
    pdctmChecker->UserSelected_Enable_ACMeter_InputImpedance                =  UserSelected_Enable_ACMeter_InputImpedance;
    pdctmChecker->UserSelected_Enable_ACMeter_AlternateClocking             =  UserSelected_Enable_ACMeter_AlternateClocking;
    pdctmChecker->UserSelected_Enable_ACMeter_SyncBus                       =  UserSelected_Enable_ACMeter_SyncBus;
    pdctmChecker->UserSelected_Enable_ACMeter_LowPassFilter                 =  UserSelected_Enable_ACMeter_LowPassFilter;
    pdctmChecker->UserSelected_Enable_ACMeter_Spectrum                      =  UserSelected_Enable_ACMeter_Spectrum;
    pdctmChecker->UserSelected_Enable_ACMeter_Null_Spectrum                 =  UserSelected_Enable_ACMeter_Null_Spectrum;
    pdctmChecker->UserSelected_Enable_ACMeter_CMRR                          =  UserSelected_Enable_ACMeter_CMRR;
    pdctmChecker->UserSelected_Enable_ACMeter_InputMode                     =  UserSelected_Enable_ACMeter_InputMode;
    pdctmChecker->UserSelected_Enable_ACSource_Ranges_SineDAC               =  UserSelected_Enable_ACSource_Ranges_SineDAC;
    pdctmChecker->UserSelected_Enable_ACSource_Ranges_CorrectionDAC         =  UserSelected_Enable_ACSource_Ranges_CorrectionDAC;
    pdctmChecker->UserSelected_Enable_ACSource_Ranges_ComModeDAC            =  UserSelected_Enable_ACSource_Ranges_ComModeDAC;
    pdctmChecker->UserSelected_Enable_ACSource_Ranges_ComModeTrimDAC        =  UserSelected_Enable_ACSource_Ranges_ComModeTrimDAC;
    pdctmChecker->UserSelected_Enable_ACSource_HarmonicCorrection           =  UserSelected_Enable_ACSource_HarmonicCorrection;
    pdctmChecker->UserSelected_Enable_ACSource_NotchFilter                  =  UserSelected_Enable_ACSource_NotchFilter;
    pdctmChecker->UserSelected_Enable_ACSource_LowPassFilter                =  UserSelected_Enable_ACSource_LowPassFilter;
    pdctmChecker->UserSelected_Enable_ACSource_SyncBus                      =  UserSelected_Enable_ACSource_SyncBus;
    pdctmChecker->UserSelected_Enable_ACSource_OutputImpedance              =  UserSelected_Enable_ACSource_OutputImpedance;
    pdctmChecker->UserSelected_Enable_ACSource_ShortCircuitCurrent          =  UserSelected_Enable_ACSource_ShortCircuitCurrent;
    pdctmChecker->UserSelected_Enable_ACPaths_ShuntRelayConnections         =  UserSelected_Enable_ACPaths_ShuntRelayConnections;
    pdctmChecker->UserSelected_Enable_ACPaths_AnalogBusRelayConnections     =  UserSelected_Enable_ACPaths_AnalogBusRelayConnections;
    pdctmChecker->UserSelected_Enable_ACPaths_NullRelayConnections          =  UserSelected_Enable_ACPaths_NullRelayConnections;
    pdctmChecker->UserSelected_Enable_ACLoopBack_SamplingRates              =  UserSelected_Enable_ACLoopBack_SamplingRates;
    pdctmChecker->UserSelected_Enable_ACLoopBack_NullMode                   =  UserSelected_Enable_ACLoopBack_NullMode;
    pdctmChecker->UserSelected_Enable_ACLoopBack_ComModeSource              =  UserSelected_Enable_ACLoopBack_ComModeSource;
    pdctmChecker->UserSelected_Enable_ACLoopBack_Spectrum                   =  UserSelected_Enable_ACLoopBack_Spectrum;
    pdctmChecker->Extend_ACSource_NotchFilter                               =  Extend_ACSource_NotchFilter;
    pdctmChecker->Extend_ACLoopBack_Spectrum                                =  Extend_ACLoopBack_Spectrum;
    pdctmChecker->Enable_ACInstrument                                       =  Enable_ACInstrument;
    pdctmChecker->DebugACSrcBitMask                                         =  DebugACSrcBitMask;
    pdctmChecker->DebugACMsrBitMask                                         =  DebugACMsrBitMask;
    pdctmChecker->DebugACLoopBackMask                                       =  DebugACLoopBackMask;
    pdctmChecker->DebugDCBitMask                                            =  DebugDCBitMask;


    pdctmChecker->ConnectionMode = ConnectionMode;

    rtnBool = pdctmChecker->Execute( );

    return(( tm_rslt )rtnBool ); 
} // dctm_ck_method::Execute */
