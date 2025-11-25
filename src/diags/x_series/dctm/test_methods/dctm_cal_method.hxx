//******************************************************************************
//
//  Module : dctm_cal_method.hxx
//  Purpose: Header file for dctm_cal_method
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_DCTM_CAL_METHOD_HXX_)
#define _DCTM_CAL_METHOD_HXX_

// IMPORT LIBRARIES ************************************************************

#include <tm_globals.hxx>
#include <TMMid.hxx>
#include <IDrivers/LTXdiags.hxx>

// CONSTANT DECLARATION ********************************************************

#if !defined(__DATE__)
#define __DATE__ "NoDate"
#endif

#if !defined(__TIME__)
#define __TIME__ "NoTime"
#endif

// CLASS DECLARATION ***********************************************************

class dctm_cal_method : public evm_BaseTestMethod
{
   public: 

      // The following functions are to be coded by the TestMethod programmer.
      virtual evm_ReturnValue ExecuteWrapper( void ) { return (Execute()); } 
      tm_rslt                 Execute( void );
      virtual bool         ParamCheck( void );
      virtual evm_ReturnValue RTParamCheck( bool &result ); 

      // The following functions are coded by the MethodTool in the mid file.
      dctm_cal_method( void );
      ~dctm_cal_method( void );
      virtual void  DebugDump( FILE* the_file = stderr, int the_indent = 0 );
      virtual void  LoadFields( Shmptr1dArray& the_lp );
      virtual void  UnLoadFields( Shmptr1dArray& the_lp );

      // The following functions are initially coded by the MethodTool in the cxx file.
      static const char* CompileDate( void );

   private: 
      // Here are the 'parameters' to the TestMethod.  The TestMethod
      // programmer should use these.
      bool                             UseTestTool;
      int                                 UserSelected_SlotNums;
      int                                 UserSelected_ChannelNums;
      int                                 UserSelected_RangeNums;
      bool                             UserSelected_SingleStepMode;
      int                                 UserSelected_BreakInTestNum;
      int                                 BoardBaseLineNum;
      bool                             UserSelected_Enable_AllTests;
      bool                             UserSelected_Enable_All_DCTests;
      bool                             UserSelected_Enable_All_ACTests;
      bool                             UserSelected_Enable_DC_CMRR_DAC;
      bool                             UserSelected_Enable_DC_CommonMode;
      bool                             UserSelected_Enable_DC_Source;
      bool                             UserSelected_Enable_DC_SourceLinearityDVM;
      bool                             UserSelected_Enable_DC_CommonModeOffsetCalAfterLinearityCal;
      bool                             UserSelected_Enable_DC_SourceOffsetCalAfterLinearityCal;
      bool                             UserSelected_Enable_DC_SourceLinearityCompare;
      bool                             UserSelected_Enable_DC_Meter;
      bool                             UserSelected_Enable_DC_MeterLinearity;
      bool                             UserSelected_Enable_DC_Meter_DNL;
      bool                             UserSelected_Enable_DC_MeterAndSource;
      bool                             UserSelected_Enable_DC_MeterAndSourceLinearity;
      bool                             EnableDCMeterAndSourceLinearityExtendedTests;
      int                                 Selected_DCSrcDiffMode;
      bool                             UserSelected_FactoryTestMode;
      bool                             DumpTestNameListToDataView;
      bool                             Plot_DC_CommonModeCMRR;
      bool                             Plot_DC_CommonModeMultiPointLinearity;
      bool                             Plot_DC_SourceLinearityNoise;
      bool                             Plot_DC_SourceMultiPointLinearity;
      bool                             Plot_DC_SourceLinearityDVM;
      bool                             Plot_DC_SourceLinearityCompare;
      bool                             Plot_DC_SourceLinearityCompareMultiZoom;
      bool                             Plot_DC_SourceLinearityCompareWorstCaseZoom;
      int                                 ProgramMode;
      int                                 ConnectionMode;
      int                                 DC_SourceLinearityCompareFSNumPoints;
      int                                 DC_SourceLinearityCompareNumSamples;
      int                                 DC_SourceLinearityCompareNumRamps;
      int                                 DC_SourceLinearityCompareZoomNumPoints;
      int                                 CommonModeNumRamps;
      EV_Float                            NPLCMultiplier;
      bool                             Enable_ExtraDCSourceMultipointLinearity;
      int                                 ExtraDCSourceMultipointLinearitySegment;
      int                                 DCSourceMultipointLinearityFSNumPoints;
      int                                 BoardSerialNum;
      EV_Float                            DCSourceNoiseSettlingSec;
      EV_Float                            DCSourceNoiseRangeV;
      int                                 DCSourceNoiseNumReadingsPerStep;
      int                                 DCSourceNoiseNumStepsAveraged;
      EV_Float                            TRMDServoSetPointTemperature;
      bool                             EnableTRMDServoCal;
      arg_switch                          AnalysisSwitch;
      arg_switch                          CharacterizationSwitch;
      bool                             UserSelected_Enable_ACMeter_Amplitude;
      bool                             UserSelected_Enable_ACNullMeter_Amplitude;
      bool                             UserSelected_Enable_ACSource_DiffAmplitudeImbalance;
      bool                             UserSelected_Enable_ACSource_ComModeDAC;
      bool                             UserSelected_Enable_ACSource_MainDACAmplitude;
      bool                             UserSelected_Enable_ACSource_DiffOffset;
      bool                             UserSelected_Enable_ACSource_Spectrum;
      bool                             UserSelected_Enable_ACSource_CMRR;
      bool                             Enable_ACInstrument;
      bool                             Enable_AWeight_THD_ACSource_Spectrum;
      bool                             Enable_AWeight_SNR_ACSource_Spectrum;
      bool                             Enable_AWeight_SINAD_ACSource_Spectrum;
      bool                             Enable_Nyquist_SNR_ACSource_Spectrum;
      bool                             Enable_Nyquist_SINAD_ACSource_Spectrum;
      bool                             Enable_Include_Skirt_ACSource_Spectrum;
      bool                             Enable_1MHz_MsrClock_ACSource_Spectrum;
      bool                             Enable_FFT_Average_ACSource_Spectrum;
      int                                 Selected_FreqNum;
      int                                 Selected_ConnNum;
      int                                 Selected_ConfigNum;
      int                                 Selected_NotchNum;
      int                                 Selected_DirectionNum;
      int                                 Selected_AmplNum;
      int                                 Selected_FilterNum;
      int                                 DebugACMsrBitMask;
      int                                 DebugACSrcBitMask;
      int                                 DebugACInstrumentBitMask;
      int                                 DebugDCBitMask;
      int                                 UserSelected_DUT_SlotNum;
      int                                 UserSelected_DUT_ChanNum;
      bool                             PlotAndReport_ACMeter_Amplitude;
      bool                             PlotAndReport_ACNullMeter_Amplitude;
      bool                             PlotAndReport_ACSource_DiffAmplitudeImbalance;
      bool                             PlotAndReport_ACSource_ComModeDAC;
      bool                             PlotAndReport_ACSource_MainDACAmplitude;
      bool                             PlotAndReport_ACSource_DiffOffset;
      bool                             PlotAndReport_ACSource_Spectrum;
      bool                             PlotAndReport_ACSource_CMRR;
      bool                             PlotAndReport_Plot;
      bool                             PlotAndReport_Report;
      bool                             PlotAndReport_Verbose;
      int                                 DO_NOT_USE_BELOW_HERE_AC;
      bool                             UserSelected_Enable_ACSource_HarmonicDACAmplitude;
      bool                             PlotAndReport_ACSource_HarmonicDACAmplitude;
      bool                             UserSelected_Enable_ACSource_NotchFilter;
      bool                             PlotAndReport_ACSource_NotchFilter;
      bool                             UserSelected_Enable_ACSource_Harmonics;
      bool                             PlotAndReport_ACSource_Harmonics;
      bool                             UserSelected_Enable_ACMeter_Spectrum;
      bool                             PlotAndReport_ACMeter_Spectrum;
      bool                             UserSelected_Enable_ACNullMeter_Spectrum;
      bool                             PlotAndReport_ACNullMeter_Spectrum;
      bool                             Use30DayLimits;
      int                                 DO_NOT_USE_BELOW_HERE_DC;
      bool                             UserSelected_Enable_DC_SourceLinearityDNL2INL;
      bool                             Enable_PWLAdjust;
      bool                             EnableDNL2INLDebugMode;
      bool                             Plot_DC_SourceLinearityDN2INL;
      bool                             UserSelected_Enable_DC_SourceLinearityMC2INL;
      bool                             Plot_DC_SourceLinearityMC2INL;
}; // class dctm_cal_method */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define dctm_cal_method_ARGUMENT_ARRAYS \
const char*                         NPLCMultiplier_unit  = NPLCMultiplier.GetUnit(); \
const char*                         DCSourceNoiseSettlingSec_unit = DCSourceNoiseSettlingSec.GetUnit(); \
const char*                         DCSourceNoiseRangeV_unit = DCSourceNoiseRangeV.GetUnit(); \

#endif // _DCTM_CAL_METHOD_HXX_
