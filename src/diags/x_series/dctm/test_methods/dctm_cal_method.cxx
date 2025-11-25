//******************************************************************************
//
//  Module : dctm_cal_method.cxx
//  Purpose: Source file for dctm_cal_method    
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "dctm_cal.hxx"

#include "dctm_cal_method.hxx" 
#include "dctm_cal_method.mid" 


bool dctm_cal_method::ParamCheck( void )
{
    return(( bool )TRUE );  // default return; need to be replaced by programmer
} // dctm_cal_method::ParamCheck */

evm_ReturnValue dctm_cal_method::RTParamCheck( bool &result ) 
{
    return( 0 );  // default return; need to be replaced by programmer
} // dctm_cal_method::RTParamCheck */

const char* dctm_cal_method::CompileDate( void )
{
    return( __DATE__ " " __TIME__ );
} 
// dctm_cal_method::CompileDate */


//------------------------------------------------------------------------------
tm_rslt dctm_cal_method::Execute( void )
{
    bool rtnBool = false;          // bool for Execute return value

    dctm_cal* pdctmCalVrf  =   new dctm_cal(); 

    pdctmCalVrf->UserSelected_SlotNums                          =  UserSelected_SlotNums;
    pdctmCalVrf->UserSelected_ChannelNums                       =  UserSelected_ChannelNums;
    pdctmCalVrf->UserSelected_RangeNums                         =  UserSelected_RangeNums;
    pdctmCalVrf->UserSelected_SingleStepMode                    =  UserSelected_SingleStepMode;
    pdctmCalVrf->UserSelected_BreakInTestNum                    =  UserSelected_BreakInTestNum;
    pdctmCalVrf->BoardBaseLineNum                               =  BoardBaseLineNum;
    pdctmCalVrf->UserSelected_Enable_AllTests                   =  UserSelected_Enable_AllTests;
    pdctmCalVrf->UserSelected_Enable_All_DCTests                =  UserSelected_Enable_All_DCTests;
    pdctmCalVrf->UserSelected_Enable_All_ACTests                =  UserSelected_Enable_All_ACTests;
    pdctmCalVrf->UserSelected_Enable_DC_CMRR_DAC                =  UserSelected_Enable_DC_CMRR_DAC;
    pdctmCalVrf->UserSelected_Enable_DC_CommonMode              =  UserSelected_Enable_DC_CommonMode;
    pdctmCalVrf->UserSelected_Enable_DC_Source                  =  UserSelected_Enable_DC_Source;
    pdctmCalVrf->UserSelected_Enable_DC_SourceLinearityDNL2INL  =  UserSelected_Enable_DC_SourceLinearityDNL2INL;
    pdctmCalVrf->Enable_PWLAdjust                               =  Enable_PWLAdjust;
    pdctmCalVrf->EnableDNL2INLDebugMode                         =  EnableDNL2INLDebugMode;
    pdctmCalVrf->UserSelected_Enable_DC_SourceLinearityMC2INL   = UserSelected_Enable_DC_SourceLinearityMC2INL;
    pdctmCalVrf->UserSelected_Enable_DC_SourceLinearityDVM      =  UserSelected_Enable_DC_SourceLinearityDVM;
    pdctmCalVrf->UserSelected_Enable_DC_CommonModeOffsetCalAfterLinearityCal    =  UserSelected_Enable_DC_CommonModeOffsetCalAfterLinearityCal;
    pdctmCalVrf->UserSelected_Enable_DC_SourceOffsetCalAfterLinearityCal        =  UserSelected_Enable_DC_SourceOffsetCalAfterLinearityCal;
    pdctmCalVrf->UserSelected_Enable_DC_SourceLinearityCompare  =  UserSelected_Enable_DC_SourceLinearityCompare;
    pdctmCalVrf->UserSelected_Enable_DC_Meter                   =  UserSelected_Enable_DC_Meter;
    pdctmCalVrf->UserSelected_Enable_DC_MeterLinearity          =  UserSelected_Enable_DC_MeterLinearity;
    pdctmCalVrf->UserSelected_Enable_DC_Meter_DNL               =  UserSelected_Enable_DC_Meter_DNL;
    pdctmCalVrf->UserSelected_Enable_DC_MeterAndSource          =  UserSelected_Enable_DC_MeterAndSource;
    pdctmCalVrf->UserSelected_Enable_DC_MeterAndSourceLinearity =  UserSelected_Enable_DC_MeterAndSourceLinearity;

    pdctmCalVrf->Selected_DCSrcDiffMode                         =  Selected_DCSrcDiffMode;

    pdctmCalVrf->UserSelected_FactoryTestMode                   =  UserSelected_FactoryTestMode;
    pdctmCalVrf->UseTestTool                                    =  UseTestTool;
    pdctmCalVrf->DumpTestNameListToDataView                     =  DumpTestNameListToDataView;
    pdctmCalVrf->Plot_DC_CommonModeCMRR                         =  Plot_DC_CommonModeCMRR;
    pdctmCalVrf->Plot_DC_CommonModeMultiPointLinearity          =  Plot_DC_CommonModeMultiPointLinearity;
    pdctmCalVrf->Plot_DC_SourceLinearityNoise                   =  Plot_DC_SourceLinearityNoise;
    pdctmCalVrf->Plot_DC_SourceMultiPointLinearity              =  Plot_DC_SourceMultiPointLinearity;
    pdctmCalVrf->Plot_DC_SourceLinearityDN2INL                  =  Plot_DC_SourceLinearityDN2INL;
    pdctmCalVrf->Plot_DC_SourceLinearityMC2INL                  =  Plot_DC_SourceLinearityMC2INL;
    pdctmCalVrf->Plot_DC_SourceLinearityDVM                     =  Plot_DC_SourceLinearityDVM;
    pdctmCalVrf->Plot_DC_SourceLinearityCompare                 =  Plot_DC_SourceLinearityCompare;
    pdctmCalVrf->Plot_DC_SourceLinearityCompareMultiZoom        =  Plot_DC_SourceLinearityCompareMultiZoom;
    pdctmCalVrf->Plot_DC_SourceLinearityCompareWorstCaseZoom    =  Plot_DC_SourceLinearityCompareWorstCaseZoom;
    pdctmCalVrf->ProgramMode                                    =  ProgramMode;
    pdctmCalVrf->ConnectionMode                                 =  ConnectionMode;
    pdctmCalVrf->DC_SourceLinearityCompareFSNumPoints           =  DC_SourceLinearityCompareFSNumPoints;
    pdctmCalVrf->DC_SourceLinearityCompareNumSamples            =  DC_SourceLinearityCompareNumSamples;
    pdctmCalVrf->DC_SourceLinearityCompareNumRamps              =  DC_SourceLinearityCompareNumRamps;
    pdctmCalVrf->DC_SourceLinearityCompareZoomNumPoints         =  DC_SourceLinearityCompareZoomNumPoints;
    pdctmCalVrf->CommonModeNumRamps                             =  CommonModeNumRamps;
    pdctmCalVrf->NPLCMultiplier                                 =  NPLCMultiplier;
    pdctmCalVrf->EnableDCMeterAndSourceLinearityExtendedTests   =  EnableDCMeterAndSourceLinearityExtendedTests;
    pdctmCalVrf->Enable_ExtraDCSourceMultipointLinearity        =  Enable_ExtraDCSourceMultipointLinearity;
    pdctmCalVrf->ExtraDCSourceMultipointLinearitySegment        =  ExtraDCSourceMultipointLinearitySegment;
    pdctmCalVrf->DCSourceMultipointLinearityFSNumPoints         =  DCSourceMultipointLinearityFSNumPoints;
    pdctmCalVrf->DctmBoardSerialNumber                          =  BoardSerialNum;
    pdctmCalVrf->DCSourceNoiseSettlingSec                       =  DCSourceNoiseSettlingSec;
    pdctmCalVrf->DCSourceNoiseRangeV                            =  DCSourceNoiseRangeV;
    pdctmCalVrf->DCSourceNoiseNumReadingsPerStep                =  DCSourceNoiseNumReadingsPerStep;
    pdctmCalVrf->DCSourceNoiseNumStepsAveraged                  =  DCSourceNoiseNumStepsAveraged;
    pdctmCalVrf->TRMDServoSetPointTemperature                   =  TRMDServoSetPointTemperature;
    pdctmCalVrf->EnableTRMDServoCal                             =  EnableTRMDServoCal;
    pdctmCalVrf->Use30DayLimits                                     =  Use30DayLimits;

    pdctmCalVrf->UserSelected_Enable_ACMeter_Amplitude              =  UserSelected_Enable_ACMeter_Amplitude;
    pdctmCalVrf->UserSelected_Enable_ACNullMeter_Amplitude          =  UserSelected_Enable_ACNullMeter_Amplitude;
    pdctmCalVrf->UserSelected_Enable_ACSource_CMRR                  =  UserSelected_Enable_ACSource_CMRR;
    pdctmCalVrf->UserSelected_Enable_ACSource_ComModeDAC            =  UserSelected_Enable_ACSource_ComModeDAC;
    pdctmCalVrf->UserSelected_Enable_ACSource_DiffOffset            =  UserSelected_Enable_ACSource_DiffOffset;
    pdctmCalVrf->UserSelected_Enable_ACSource_MainDACAmplitude      =  UserSelected_Enable_ACSource_MainDACAmplitude;
    pdctmCalVrf->UserSelected_Enable_ACSource_HarmonicDACAmplitude  =  UserSelected_Enable_ACSource_HarmonicDACAmplitude;
    pdctmCalVrf->UserSelected_Enable_ACSource_NotchFilter           =  UserSelected_Enable_ACSource_NotchFilter;
    pdctmCalVrf->UserSelected_Enable_ACSource_Harmonics             =  UserSelected_Enable_ACSource_Harmonics;
    pdctmCalVrf->UserSelected_Enable_ACMeter_Spectrum               =  UserSelected_Enable_ACMeter_Spectrum;
    pdctmCalVrf->UserSelected_Enable_ACNullMeter_Spectrum           =  UserSelected_Enable_ACNullMeter_Spectrum;
    pdctmCalVrf->UserSelected_Enable_ACSource_Spectrum              =  UserSelected_Enable_ACSource_Spectrum;
    pdctmCalVrf->UserSelected_Enable_ACSource_DiffAmplitudeImbalance=  UserSelected_Enable_ACSource_DiffAmplitudeImbalance;

    pdctmCalVrf->Enable_AWeight_THD_ACSource_Spectrum               =  Enable_AWeight_THD_ACSource_Spectrum;
    pdctmCalVrf->Enable_AWeight_SNR_ACSource_Spectrum               =  Enable_AWeight_SNR_ACSource_Spectrum;
    pdctmCalVrf->Enable_AWeight_SINAD_ACSource_Spectrum             =  Enable_AWeight_SINAD_ACSource_Spectrum;
    pdctmCalVrf->Enable_Nyquist_SNR_ACSource_Spectrum               =  Enable_Nyquist_SNR_ACSource_Spectrum;
    pdctmCalVrf->Enable_Nyquist_SINAD_ACSource_Spectrum             =  Enable_Nyquist_SINAD_ACSource_Spectrum;
    pdctmCalVrf->Enable_Include_Skirt_ACSource_Spectrum             =  Enable_Include_Skirt_ACSource_Spectrum;
    pdctmCalVrf->Enable_1MHz_MsrClock_ACSource_Spectrum             =  Enable_1MHz_MsrClock_ACSource_Spectrum;
    pdctmCalVrf->Enable_FFT_Average_ACSource_Spectrum               =  Enable_FFT_Average_ACSource_Spectrum;

    pdctmCalVrf->Enable_ACInstrument                                =  Enable_ACInstrument;

    pdctmCalVrf->Selected_FreqNum                                   =  Selected_FreqNum;
    pdctmCalVrf->Selected_ConnNum                                   =  Selected_ConnNum;
    pdctmCalVrf->Selected_ConfigNum                                 =  Selected_ConfigNum;
    pdctmCalVrf->Selected_NotchNum                                  =  Selected_NotchNum;
    pdctmCalVrf->Selected_DirectionNum                              =  Selected_DirectionNum;
    pdctmCalVrf->Selected_AmplNum                                   =  Selected_AmplNum;
    pdctmCalVrf->Selected_FilterNum                                 =  Selected_FilterNum;


    pdctmCalVrf->DebugACSrcBitMask                                  =  DebugACSrcBitMask;
    pdctmCalVrf->DebugACMsrBitMask                                  =  DebugACMsrBitMask;
    pdctmCalVrf->DebugACInstrumentBitMask                           =  DebugACInstrumentBitMask;
    pdctmCalVrf->DebugDCBitMask                                     =  DebugDCBitMask;
    pdctmCalVrf->UserSelected_DUT_SlotNum                           =  UserSelected_DUT_SlotNum;
    pdctmCalVrf->UserSelected_DUT_ChanNum                           =  UserSelected_DUT_ChanNum;

    pdctmCalVrf->PlotAndReport_ACMeter_Amplitude                    =  PlotAndReport_ACMeter_Amplitude;
    pdctmCalVrf->PlotAndReport_ACNullMeter_Amplitude                =  PlotAndReport_ACNullMeter_Amplitude;
    pdctmCalVrf->PlotAndReport_ACSource_DiffAmplitudeImbalance      =  PlotAndReport_ACSource_DiffAmplitudeImbalance;
    pdctmCalVrf->PlotAndReport_ACSource_ComModeDAC                  =  PlotAndReport_ACSource_ComModeDAC;
    pdctmCalVrf->PlotAndReport_ACSource_MainDACAmplitude            =  PlotAndReport_ACSource_MainDACAmplitude;
    pdctmCalVrf->PlotAndReport_ACSource_HarmonicDACAmplitude        =  PlotAndReport_ACSource_HarmonicDACAmplitude;
    pdctmCalVrf->PlotAndReport_ACSource_DiffOffset                  =  PlotAndReport_ACSource_DiffOffset;
    pdctmCalVrf->PlotAndReport_ACSource_NotchFilter                 =  PlotAndReport_ACSource_NotchFilter;
    pdctmCalVrf->PlotAndReport_ACSource_Harmonics                   =  PlotAndReport_ACSource_Harmonics;
    pdctmCalVrf->PlotAndReport_ACMeter_Spectrum                     =  PlotAndReport_ACMeter_Spectrum;
    pdctmCalVrf->PlotAndReport_ACNullMeter_Spectrum                 =  PlotAndReport_ACNullMeter_Spectrum;
    pdctmCalVrf->PlotAndReport_ACSource_Spectrum                    =  PlotAndReport_ACSource_Spectrum;
    pdctmCalVrf->PlotAndReport_ACSource_CMRR                        =  PlotAndReport_ACSource_CMRR;
    pdctmCalVrf->PlotAndReport_Plot                                 =  PlotAndReport_Plot;
    pdctmCalVrf->PlotAndReport_Report                               =  PlotAndReport_Report;
    pdctmCalVrf->PlotAndReport_Verbose                              =  PlotAndReport_Verbose;

    rtnBool = pdctmCalVrf->Execute( );

    return(( tm_rslt )rtnBool ); 
} // dctm_cal_method::Execute */
   
  
