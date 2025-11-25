//******************************************************************************
//
//  Module : dctm_ck_method.hxx
//  Purpose: Header file for dctm_ck_method
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_DCTM_CK_METHOD_HXX_)
#define _DCTM_CK_METHOD_HXX_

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

class dctm_ck_method : public evm_BaseTestMethod
{
   public: 

      // The following functions are to be coded by the TestMethod programmer.
      virtual evm_ReturnValue ExecuteWrapper( void ) { return (Execute()); } 
      tm_rslt                 Execute( void );
      virtual bool         ParamCheck( void );
      virtual evm_ReturnValue RTParamCheck( bool &result );

      // The following functions are coded by the MethodTool in the mid file.
      dctm_ck_method( void );
      ~dctm_ck_method( void );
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
      bool                             UserSelected_Enable_Alive_Temperature;
      bool                             UserSelected_Enable_Alive_Registers;
      bool                             UserSelected_Enable_Alive_Memory;
      bool                             UserSelected_Enable_Alive_InternalVoltages;
      bool                             UserSelected_Enable_Alive_CratePowerVoltages;
      bool                             UserSelected_Enable_Ranges_DCSourceCoarseDac;
      bool                             UserSelected_Enable_Ranges_DCSourceFineDac;
      bool                             UserSelected_Enable_Ranges_DCSourceCommonModeDac;
      bool                             UserSelected_Enable_Ranges_DCSourcePsuedoDiffOutput;
      bool                             UserSelected_Enable_Ranges_DCSourceFullDiffOutput;
      bool                             UserSelected_Enable_Differential_DCSourceCMRRDac;
      bool                             UserSelected_Enable_Differential_DCSourceDigitalRamp;
      bool                             UserSelected_Enable_Differential_DCSourceTrigger;
      bool                             UserSelected_Enable_Differential_DCSourceNoise;
      bool                             UserSelected_Enable_Differential_DCSourceSlewRateSettling;
      bool                             UserSelected_Enable_Differential_DCSourceBuckRefDac;
      bool                             UserSelected_Enable_Differential_DCSourceCurrentClamps;
      bool                             UserSelected_Enable_Differential_DCMeasureCMRR;
      bool                             UserSelected_Enable_Differential_DCMeasureFilters;
      bool                             UserSelected_Enable_Differential_DCMeasureTrigger;
      bool                             UserSelected_Enable_Differential_DCMeasureClampedInputs;
      bool                             UserSelected_Enable_Differential_DCMeasureLinearity;
      bool                             UserSelected_Enable_Differential_DCMeasureNoise;
      bool                             UserSelected_Enable_Differential_DCMeasureRanges;
      bool                             UserSelected_Enable_DCPaths_BackplaneRelayConnections;
      bool                             UserSelected_Enable_DCPaths_CalBusRelayConnections;
      bool                             UserSelected_Enable_DCPaths_AnalogBusRelayConnections;
      bool                             UserSelected_Enable_DCPaths_OnboardRelayConnections;
      bool                             UserSelected_Enable_DCPaths_CrossChannelRelayConnections;
      bool                             UserSelected_Enable_Paths_DUTIO;
      bool                             UserSelected_Enable_DCPresent_HP3458A;
      bool                             UserSelected_Enable_DCPresent_MeterCable;
      bool                             UserSelected_FactoryTestMode;
      bool                             EnableLowFrequencyNoiseTest;
      bool                             EnableNoisePlots;
      bool                             Parameter_SimDataAvailable;
      bool                             DumpTestNameListToDataView;
      arg_switch                          AnalysisSwitch;
      arg_switch                          CharacterizationSwitch;
      bool                             UserSelected_Enable_ACPaths_ShuntRelayConnections;
      bool                             UserSelected_Enable_ACPaths_AnalogBusRelayConnections;
      bool                             UserSelected_Enable_ACPaths_NullRelayConnections;
      bool                             UserSelected_Enable_ACMeter_Ranges;
      bool                             UserSelected_Enable_ACMeter_InputImpedance;
      bool                             UserSelected_Enable_ACMeter_AlternateClocking;
      bool                             UserSelected_Enable_ACMeter_SyncBus;
      bool                             UserSelected_Enable_ACMeter_LowPassFilter;
      bool                             UserSelected_Enable_ACMeter_Spectrum;
      bool                             UserSelected_Enable_ACMeter_Null_Spectrum;
      bool                             UserSelected_Enable_ACMeter_CMRR;
      bool                             UserSelected_Enable_ACMeter_InputMode;
      bool                             UserSelected_Enable_ACSource_Ranges_SineDAC;
      bool                             UserSelected_Enable_ACSource_Ranges_CorrectionDAC;
      bool                             UserSelected_Enable_ACSource_Ranges_ComModeDAC;
      bool                             UserSelected_Enable_ACSource_Ranges_ComModeTrimDAC;
      bool                             UserSelected_Enable_ACSource_HarmonicCorrection;
      bool                             UserSelected_Enable_ACSource_NotchFilter;
      bool                             UserSelected_Enable_ACSource_LowPassFilter;
      bool                             UserSelected_Enable_ACSource_SyncBus;
      bool                             UserSelected_Enable_ACSource_OutputImpedance;
      bool                             UserSelected_Enable_ACSource_ShortCircuitCurrent;
      bool                             UserSelected_Enable_ACLoopBack_SamplingRates;
      bool                             UserSelected_Enable_ACLoopBack_NullMode;
      bool                             UserSelected_Enable_ACLoopBack_ComModeSource;
      bool                             UserSelected_Enable_ACLoopBack_Spectrum;
      bool                             Extend_ACSource_NotchFilter;
      bool                             Extend_ACLoopBack_Spectrum;
      bool                             Enable_ACInstrument;
      bool                             Plot_AC_Meter_Ranges;
      bool                             Plot_AC_Meter_AlternateClocking;
      bool                             Plot_AC_Meter_SyncBus;
      bool                             Plot_AC_Meter_LowPassFilter;
      bool                             Plot_AC_Meter_Spectrum;
      bool                             Plot_AC_Meter_InputMode;
      bool                             Plot_AC_SourceRangesSineDAC;
      bool                             Plot_AC_SourceRangesCorrectionDAC;
      bool                             Plot_AC_SourceHarmonicCorrection;
      bool                             Plot_AC_SourceNotchFilterFFT;
      bool                             Plot_AC_SourceNotchFilterFreqResponse;
      bool                             Plot_AC_LoopBack_NullMode;
      bool                             Plot_AC_LoopBack_Spectrum;
      bool                             Plot_AC_Source_LowPassFilterFreqResponse;
      int                                 ConnectionMode;
      int                                 DebugACSrcBitMask;
      int                                 DebugACMsrBitMask;
      int                                 DebugACLoopBackMask;
      int                                 DebugDCBitMask;
}; // class dctm_ck_method */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define dctm_ck_method_ARGUMENT_ARRAYS \

#endif // _DCTM_CK_METHOD_HXX_
