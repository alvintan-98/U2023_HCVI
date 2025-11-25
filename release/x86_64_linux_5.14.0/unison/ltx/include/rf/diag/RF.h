#pragma once
/*************************************************************************\
* (c) Copyright 2009-2022, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
#ifndef _RF_H_
#define _RF_H_

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF.h
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#include <stdarg.h>

#include "UnisonRFCommon.h"
#include "GlobalEnums.h"
#include "../../dsp/apps/DSP.h"




          
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// NAMESPACE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
namespace UTL
{


  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // ENUMERATIONS
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// initialize mode
	enum RF_INITIALIZE
	{
		RF_INITIALIZE_FULL,  	// Full initialization
		RF_INITIALIZE_PARTIAL	// Partial initialization

	};

	typedef EnumS<RF_INITIALIZE> RFInitializeS;


	// source/measure optimization
	enum RF_PERFORMANCE
	{
		RF_PERFORMANCE_HIGH_LINEARITY,  // High linearity, best for two tone and narrow bandwidth modulation standards. Signal chain is optimized for linearity.
		RF_PERFORMANCE_HIGH_SNR,        // High signal-to-noise ratio, best for wide bandwidth modulation standards. Signal chain is optimized for signal-to-noise ratio.
		RF_PERFORMANCE_ENHANCED_SNR,     // Enhanced signal-to-noise ratio, best for wide bandwidth modulation standards
		RF_PERFORMANCE_CONSTANT_VSWR = 4 // Constant VSWR mode, used to provide more consistent port output impedance over the level range of the instrument 
	};

	typedef EnumS<RF_PERFORMANCE> RFPerformanceS;


	// source/measure optimization
	enum RF_SOURCE_MODE
	{
        RF_SOURCE_NORMAL,               // Standard source mode, where source is allowed to blank during level/freq transitions to prevent overshoot.
		RF_SOURCE_UNINTERRUPTED         // Faster source mode to be used after the source is on frequency in maxLevel mode during servo for level changes only, where source is not allowed to blank during level transitions.
	};

	typedef EnumS<RF_SOURCE_MODE> RFSourceModeS;


	// capture synchronization
	enum RF_SYNC_MODE
	{
		RF_SYNC_MODE_SYNCHRONOUS,  // Use for coherent signals
		RF_SYNC_MODE_ASYNCHRONOUS  // Hanning window is applied to the capture data
	};

	typedef EnumS<RF_SYNC_MODE> RFSyncModeS;


  // source attenuation mode
  enum RF_PATH_MODE
  {
    RF_PATH_NORMAL,
    RF_PATH_LOCKED
  };

  typedef EnumS<RF_PATH_MODE>   RFPathModeS;
  typedef EnumM<RF_PATH_MODE>   RFPathModeM;
  typedef EnumM1D<RF_PATH_MODE> RFPathModeM1D;

  enum RF_PATH
    {
      RF_THRU_THRU      = 0,
      RF_GAIN_THRU ,
      RF_THRU_GAIN ,
      RF_GAIN_GAIN ,
      RF_PATH_NUM
    };

  typedef EnumS<RF_PATH> RFPathS;

  // meausre lo mode
  enum RF_LO_MODE
    {
      RF_HIGH_SIDE_LO,   // Use high side of LO for measurement calculations.
      RF_LOW_SIDE_LO     // Use low side of LO for measurement calculations.
    };
  typedef EnumS<RF_LO_MODE> RFLOModeS;

  // measure lo mode
  enum RF_NOISE_BW
    {                                        // sample_rate, samples,      bin, if_frequency,  DplxFreq,    pm_filt_type,    pm_filt_freq,   DDC, DecRatio,   FilterType,        dsp_filt, ConvRate
      RF_NOISE_BW_1,                         // {3.2e6,       640,          0,     5e6,         50e6,       RF_FILTER_LOW_PASS,   25e6,     true,  768,     DSP_FILTER_BYPASS,  45e6,    2.4576e9},
      RF_NOISE_BW_2,                         // {6.4e6,      1280,          0,     30e6,        50e6,       RF_FILTER_LOW_PASS,   50e6,     true,  384,     DSP_FILTER_BYPASS,  45e6,    2.4576e9},
      RF_NOISE_BW_3,                         // {12.8e6,     2560,          0,     30e6,        50e6,       RF_FILTER_LOW_PASS,   50e6,     true,  192,     DSP_FILTER_BYPASS,  45e6,    2.4576e9},
      RF_NOISE_BW_4                          // {25.6e6,     5120,          0,     30e6,        50e6,       RF_FILTER_LOW_PASS,   50e6,     true,   96,     DSP_FILTER_BYPASS,  45e6,    2.4576e9}
    };
  typedef EnumS<RF_NOISE_BW> RFNOISEModeS;


  // source noise
  enum RF_NOISE_SOURCE
  {
    RF_NOISE_ON,
    RF_NOISE_OFF
  };

  typedef EnumS<RF_NOISE_SOURCE>   RFNoiseSourceS;
  typedef EnumM<RF_NOISE_SOURCE>   RFNoiseSourceM;
  typedef EnumM1D<RF_NOISE_SOURCE> RFNoiseSourceM1D;

	inline RF_NOISE_SOURCE &operator++(RF_NOISE_SOURCE& c) { return c = RF_NOISE_SOURCE(c + 1); }

  // external noise autocal lb
  enum RF_EXTERNAL_SOURCE
  {
    RF_EXTERNAL_SOURCE_ON,
    RF_EXTERNAL_SOURCE_OFF
  };

  typedef EnumS<RF_EXTERNAL_SOURCE>   RFExternalSourceS;

  // external or internal source
  enum RF_SOURCE_TYPE
  {
    RF_SOURCE_INTERNAL,
    RF_SOURCE_EXTERNAL
  };

  typedef EnumS<RF_SOURCE_TYPE>   RFSourceTypeS;

  // AWG sampling mode
  enum RF_SAMPLING_MODE
  {
    RF_SAMPLING_AUTO,
    RF_MINIMUM_INTERPOLATION,
    RF_ZERO_ORDER_HOLD
  };

  typedef EnumS<RF_SAMPLING_MODE>   RFSamplingModeS;
  typedef EnumM<RF_SAMPLING_MODE>   RFSamplingModeM;
  typedef EnumM1D<RF_SAMPLING_MODE> RFSamplingModeM1D;

  // source ALC mode
  enum RF_ALC_MODE
  {
    RF_ALC_ON,       // generator operates continuously in closed-loop level control
    RF_ALC_OFF,      // generator operates without closed-loop level control. Output power based is on calibration tables and internal adjustments
    RF_ALC_TABLE_ON, // generator operates first in open-loop using calibration tables, then in closed-loop level control
    RF_ALC_AUTO      // EnableModulation(): RF_ALC_OFF; DisableModulation(): RF_ALC_TABLE_ON  (RedDragon default)
  };
  typedef EnumM<RF_ALC_MODE>   RFAlcModeM;
  typedef EnumM1D<RF_ALC_MODE> RFAlcModeM1D;

  // measure mode
  enum RF_MEASURE_MODE
  {
    RF_SCALAR,
    RF_INCIDENT,
    RF_REFLECTED,
    RF_LOOPBACK,
  };

  typedef EnumS<RF_MEASURE_MODE>    RFMeasureModeS;
  typedef EnumM<RF_MEASURE_MODE>    RFMeasureModeM;
  typedef EnumM1D<RF_MEASURE_MODE>  RFMeasureModeM1D;


  // digitizer precision
  enum RF_PRECISION
  {
    RF_LOW_PRECISION,
    RF_HIGH_PRECISION,
  };

  typedef EnumS<RF_PRECISION>   RFPrecisionS;
  typedef EnumM<RF_PRECISION>   RFPrecisionM;
  typedef EnumM1D<RF_PRECISION> RFPrecisionM1D;


  // measure averages mode
  enum RF_AVERAGE_MODE
  {
    RF_AVERAGE_UTP,   // Average over number of UTPs
    RF_AVERAGE_POWER  // Average over number of samples
  };

  typedef EnumS<RF_AVERAGE_MODE>   RFAverageModeS;
  typedef EnumM<RF_AVERAGE_MODE>   RFAverageModeM;
  typedef EnumM1D<RF_AVERAGE_MODE> RFAverageModeM1D;


  // sequence mode
  enum RF_SEQUENCE_MODE
  {
    RF_SEQUENCE_USER,
    RF_SEQUENCE_INTERNAL
  };

  typedef EnumS<RF_SEQUENCE_MODE>   RFSequenceModeS;
  typedef EnumM<RF_SEQUENCE_MODE>   RFSequenceModeM;
  typedef EnumM1D<RF_SEQUENCE_MODE> RFSequenceModeM1D;


  // data slice
  enum RF_DATA_SLICE
  {
    RF_ALL_DATA,
    RF_NOISE_COLD,
    RF_NOISE_HOT,
    RF_2PORT_FORWARD,
    RF_2PORT_REVERSE,
  };

  typedef EnumS<RF_DATA_SLICE>   RFDataSliceS;
  typedef EnumM<RF_DATA_SLICE>   RFDataSliceM;
  typedef EnumM1D<RF_DATA_SLICE> RFDataSliceM1D;


  // frequency domain mode
  enum RF_FREQUENCY_DOMAIN_MODE
  {
    RF_FFT,			// Performs the equivalent of ::FFT() "MATH.FFT()" on the data. If using down-conversion, it performs the equivalent of ::ComplexFFT() "MATH.ComplexFFT()".
    RF_POWER_FFT,	// Performs the equivalent of ::PowerFFT() "MATH.PowerFFT()" on the data. If using down-conversion, it performs the equivalent of  ::ComplexPowerFFT() "MATH.ComplexPowerFFT()".
    RF_LOG_DBC,		// The same as #RF_LOG_DBM, but then makes all tones relative to the highest power tone, which is set to zero.
    RF_LOG_DBM		// The same as #RF_POWER_FFT, then applies 10*MATH.Log(10*result)
  };

  typedef EnumS<RF_FREQUENCY_DOMAIN_MODE>   RFFrequencyDomainModeS;
  typedef EnumM<RF_FREQUENCY_DOMAIN_MODE>   RFFrequencyDomainModeM;
  typedef EnumM1D<RF_FREQUENCY_DOMAIN_MODE> RFFrequencyDomainModeM1D;


  // data mode
  enum RF_DATA_MODE
  {
    RF_DATA_CALIBRATED,
    RF_DATA_RAW
  };

  typedef EnumS<RF_DATA_MODE>   RFDataModeS;
  typedef EnumM<RF_DATA_MODE>   RFDataModeM;
  typedef EnumM1D<RF_DATA_MODE> RFDataModeM1D;


  // frequency type
  enum RF_FREQUENCY_TYPE
  {
    RF_IF_FREQUENCY,
    RF_LO_FREQUENCY
  };

  typedef EnumS<RF_FREQUENCY_TYPE>    RFFrequencyTypeS;
  typedef EnumM<RF_FREQUENCY_TYPE>    RFFrequencyTypeM;
  typedef EnumM1D<RF_FREQUENCY_TYPE>  RFFrequencyTypeM1D;


  // noise result type
  enum RF_NOISE_RESULT_TYPE
  {
    RF_NOISE_FIGURE,
    RF_NOISE_FACTOR,
    RF_NOISE_GAIN
  };

  typedef EnumS<RF_NOISE_RESULT_TYPE>    RFNoiseResultTypeS;
  typedef EnumM<RF_NOISE_RESULT_TYPE>    RFNoiseResultTypeM;
  typedef EnumM1D<RF_NOISE_RESULT_TYPE>  RFNoiseResultTypeM1D;


  // vector result type
  enum RF_VECTOR_RESULT_TYPE
  {
    RF_VECTOR_CARTESIAN,
    RF_VECTOR_LOG_POLAR,
    RF_VECTOR_POLAR,
    RF_VECTOR_VSWR,
    RF_VECTOR_RETURN_LOSS
  };

  typedef EnumS<RF_VECTOR_RESULT_TYPE>    RFVectorResultTypeS;
  typedef EnumM<RF_VECTOR_RESULT_TYPE>    RFVectorResultTypeM;
  typedef EnumM1D<RF_VECTOR_RESULT_TYPE>  RFVectorResultTypeM1D;


  // IF output
  enum RF_IF_OUTPUT
  {
    RF_IF_TO_DIGITIZER,
    RF_IF_EXTERNAL,
    RF_IF_TO_ANALOG_MONITOR
  };

  typedef EnumS<RF_IF_OUTPUT>     RFIFOutputS;
  typedef EnumM<RF_IF_OUTPUT>     RFIFOutputM;
  typedef EnumM1D<RF_IF_OUTPUT>   RFIFOutputM1D;

	// interpolation ratio
	enum RF_INTERPOLATION_TYPE
	{
		RF_HW_INTERPOLATION,    // hardware interpolation
		RF_SW_INTERPOLATION     // software interpolation
	};

	typedef EnumS<RF_INTERPOLATION_TYPE>     RFInterpolationTypeS;
	typedef EnumM<RF_INTERPOLATION_TYPE>     RFInterpolationTypeM;
	typedef EnumM1D<RF_INTERPOLATION_TYPE>   RFInterpolationTypeM1D;

  // autocal status
  enum RF_AUTOCAL_STATUS
  {
    RF_AUTOCAL_OK,
    RF_AUTOCAL_COULD_NOT_OPEN,
    RF_AUTOCAL_COULD_NOT_CLOSE,
    RF_AUTOCAL_ERROR,
    RF_AUTOCAL_NUM
  };

  typedef EnumS<RF_AUTOCAL_STATUS>  RFAutoCalStatusS;


  // autocal type
  enum RF_AUTOCAL_TYPE
  {
    RF_AUTOCAL_16,
    RF_AUTOCAL_32, // Loadboard adheres to RFAutocal capabilities for 32 ports.
    RF_AUTOCAL_MANUAL, // Sometype of manual RFCal loadboard, use hasXXX methods to determine capability.
    RF_AUTOCAL_OTHER, // Sometype of RF autoCal loadboard, use hasXXX methods to determine capability.
    RF_AUTOCAL_NONE
  };

  typedef EnumS<RF_AUTOCAL_TYPE>  RFAutoCalTypeS;

  enum RF_CAL_SETUP_MODE {
    RF_CAL_SETUP_MODE_SOURCE,
    RF_CAL_SETUP_MODE_MEASURE,
    RF_CAL_SETUP_MODE_NOISE,
    RF_CAL_SETUP_MODE_VECTOR,
	RF_CAL_SETUP_MODE_SWEPT
  };
  typedef EnumS<RF_CAL_SETUP_MODE>  RFCalSetupModeS;


  // calfactor readback
  enum RF_NOISE_CALFACTOR_TYPE
  {
	RF_CALFACTOR_NOISE_ENR,
	RF_CALFACTOR_NOISE_PCOLD,
	RF_CALFACTOR_NOISE_GAIN_BANDWIDTH,
	RF_CALFACTOR_NOISE_NFSYS,
	RF_CALFACTOR_NOISE_PORT_DSA,
	RF_CALFACTOR_TYPE_NUM
  };

  typedef EnumS<RF_NOISE_CALFACTOR_TYPE>  RFNoiseCalFactorTypeS;

  // Phase Noise Optimization
  enum RF_PHASE_NOISE_OPTIMIZATION_MODE
  {
	RF_PHASE_NOISE_BEST_WIDE_OFFSET,
	RF_PHASE_NOISE_BEST_CLOSE_IN,
	RF_PHASE_NOISE_OPTIMIZATION_TYPE_NUM
  };

  typedef EnumS<RF_PHASE_NOISE_OPTIMIZATION_MODE>  RFPhaseNoiseOptimizationModeS;
  typedef EnumM<RF_PHASE_NOISE_OPTIMIZATION_MODE>  RFPhaseNoiseOptimizationModeM;
  typedef EnumM1D<RF_PHASE_NOISE_OPTIMIZATION_MODE>  RFPhaseNoiseOptimizationModeM1D;

  // constraints
  enum RF_CONSTR
  {
    RF_CONSTR_SOURCE_LEVEL,     // Source level (FloatS1D)
    RF_CONSTR_SOURCE_FREQUENCY, // Source frequency (FloatS1D)
    RF_CONSTR_MEASURE_LEVEL,    // Measure level (FloatS1D)
    RF_CONSTR_MEASURE_RESBW,    // Measure resolution bandwidth (FloatS1D)
    RF_CONSTR_IF_GAIN,          // IF signal gain range (FloatS1D)
    RF_CONSTR_LO_FREQUENCY,     // LO frequency (FloatS1D)
    RF_CONSTR_SAMPLES,          // Number of samples for the digitizer (UnsignedS1D)
    RF_CONSTR_SAMPLE_RATE,      // Digitizer sample rate (FloatS1D)
    RF_CONSTR_UTP_AVERAGES,     // Number of averages for the digitizer (UnsignedS1D)
    RF_CONSTR_TIMEOUT,          // Timeout value (FloatS1D)
    RFDIG_CONSTR_CARRIER,       // Digitizer carrier frequency (FloatS1D)
    RFDIG_CONSTR_LO_FREQUENCY,  // Digitizer LO frequency (FloatS1D)
    RFDIG_CONSTR_LPF_FREQUENCY, // Digitizer LPF frequency (FloatS1D)
    RF_CONSTR_NUM
  };

  // Modulation cal mode
  enum RF_MODULATION_CAL_MODE
  {
      RF_MODULATION_CAL_MODE_PER_FREQUENCY,   // Applies modulation analog gain and offset per frequency
      RF_MODULATION_CAL_MODE_STATIC           // Applies static modulation analog gain and offset. Digital gain applies per frequency
  };

  typedef EnumS<RF_MODULATION_CAL_MODE>  RFModulationCalModeS;
  
  //Source Level Range
  enum RF_SOURCE_LEVEL_RANGE
  {
    RF_LEVEL_RANGE_UPPER,
    RF_LEVEL_RANGE_LOWER
  };
  typedef EnumS<RF_SOURCE_LEVEL_RANGE> RFSourceLevelRangeType;



  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // CLASS UTL_RF
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  class UTL_RF
  {
    public:

      // setups


      static void DefineSetup (const StringS& Setup, const PinML& Pins1, const PinML& Pins2, const RFSetupModeS& SetupMode);

      static void DefineSetup (const StringS& Setup, const PinML& Pins1, const PinML& Pins2, const RFSetupModeS& SetupMode, const RFResourceModeS& ResourceMode);

      static void DefineSetup (const StringS& Setup, const PinML& Pins, const RFSetupModeS& SetupMode);

      static void DefineSetup (const StringS& Setup, const PinML& Pins, const RFSetupModeS& SetupMode, const RFResourceModeS& ResourceMode);

      static void ResolveSetup (const StringS& Setup);

      static void ResolveSetup (const StringS& Setup, const StringS& Map);

      static void SelectSetup (const StringS& Setup);

      static void DeleteSetup (const StringS& Setup);

      static RFSetupModeS GetSetupMode(const PinML& Pins);

      static RFResourceModeS GetResourceMode(const PinML& Pins);

			static StringS GetCurrentSetup();
      static StringS GetCurrentSetup(const RFSetupTypeS& SetupType);

      static IntS GetCurrentSetupID(const RFSetupTypeS& SetupType);

      static StringS1D GetSetups();


      // source

			static void SetSource (const PinML& Pins, const FloatM& Level, const FloatM& Frequency, const RFPerformanceS& Performance = RF_PERFORMANCE_HIGH_LINEARITY);

			static void SetSource (const PinML& Pins, const FloatM& Level, const FloatM& Frequency, const RFPerformanceS& Performance, const FloatS& MaxLevel);
			static void SetSource (const PinML& Pins, const FloatM& Level, const FloatM& Frequency, const RFPerformanceS& Performance, const FloatS& MaxLevel, const RFSourceModeS& SourceLevelMode);

			static void SetSource (const PinML& Pins, const FloatM1D& Level, const FloatM1D& Frequency, const RFPerformanceS& Performance = RF_PERFORMANCE_HIGH_LINEARITY);

			static void SetSource (const PinML& Pins, const FloatM1D& Level, const FloatM1D& Frequency, const RFPerformanceS& Performance, const FloatS& MaxLevel);
			static void SetSource (const PinML& Pins, const FloatM1D& Level, const FloatM1D& Frequency, const RFPerformanceS& Performance, const FloatS& MaxLevel, const RFSourceModeS& SourceLevelMode);
			
			static void SetSource (const PinML& Pins, const FloatM1D& Level, const FloatM& Frequency, const RFPerformanceS& Performance, const FloatS& MaxLevel);
			static void SetSource (const PinML& Pins, const FloatM1D& Level, const FloatM& Frequency, const RFPerformanceS& Performance, const FloatS& MaxLevel, const RFSourceModeS& SourceLevelMode);

      static void SetSource (const PinML& Pins, const FloatM& Level1, const FloatM& Frequency1, const FloatM& Level2, const FloatM& Frequency2, const RFPerformanceS& Performance = RF_PERFORMANCE_HIGH_LINEARITY);

      static void SetSource (const PinML& Pins, const FloatM& Level1, const FloatM& Frequency1, const FloatM& Level2, const FloatM& Frequency2, const RFPerformanceS& Performance, const FloatS& MaxLevel);
      static void SetSource (const PinML& Pins, const FloatM& Level1, const FloatM& Frequency1, const FloatM& Level2, const FloatM& Frequency2, const RFPerformanceS& Performance, const FloatS& MaxLevel, const RFSourceModeS& SourceLevelMode);

      static void SetSource (const PinML& Pins, const FloatM1D& Level1, const FloatM1D& Frequency1, const FloatM1D& Level2, const FloatM1D& Frequency2, const RFPerformanceS& Performance = RF_PERFORMANCE_HIGH_LINEARITY);

      static void SetSource (const PinML& Pins, const FloatM1D& Level1, const FloatM1D& Frequency1, const FloatM1D& Level2, const FloatM1D& Frequency2, const RFPerformanceS& Performance, const FloatS& MaxLevel);
      static void SetSource (const PinML& Pins, const FloatM1D& Level1, const FloatM1D& Frequency1, const FloatM1D& Level2, const FloatM1D& Frequency2, const RFPerformanceS& Performance, const FloatS& MaxLevel, const RFSourceModeS& SourceLevelMode);
  




      // source

          
static void SetSource (const PinML& Pins, const FloatM& Frequency, const RFPathS& Path, const FloatM& DSA1, const FloatM& DSA2, const FloatM& DSA3);
static void SetSource (const PinML& Pins, const FloatM1D& Frequency, const RFPathS& Path, const FloatM1D& DSA1, const FloatM1D& DSA2, const FloatM1D& DSA3);


      static void SetSourceLevelOffset (const PinML& Pins, const FloatM& LevelOffset);

      static void SetSourceLevelOffset (const PinML& Pins, const FloatM1D& LevelOffset);


      static void SetNoiseSource (const PinML& Pins, const RFNoiseSourceS& Mode);

			static void SetSourceNoise (const PinML& Pins, const FloatM& Frequency);
			static void SetSourceNoise (const PinML& Pins, const FloatM1D& Frequency);


      
      
            
static void  SetSourceDutClk (const PinML &Pin, const FloatM &Level, const FloatM &Frequency) ;
static void  SetSourceDutClk (const PinML &Pins, const FloatM1D &Level, const FloatM1D &Frequency); 

      
      
            
//static void  ConnectDutClk (const PinM &Pins) ;
static void  ConnectDutClk (const PinML &Pins); 

     
      
      
            
//static void  DisconnectDutClk (const PinM &Pins) ;
static void  DisconnectDutClk (const PinML &Pins); 
       
      
      

      static FloatM GetSourceNoiseFrequency (const PinM& Pin);

      static FloatM1D GetSourceNoiseFrequency (const PinML& Pins);


      static void EnableTimeDomainCalibration (const PinML& Pins);

      static void DisableTimeDomainCalibration (const PinML& Pins);


      static void EnableModulation (const PinML& Pins);

      static void DisableModulation (const PinML& Pins);


      static void SendGeneratorCommand (const PinML& Pins, const StringS& Command, const RFSourceTypeS& External = RF_SOURCE_INTERNAL );

      static void SendGeneratorCommand (const PinML& Pins, const StringS& Command, const RFToneS& Tone, const RFSourceTypeS& External = RF_SOURCE_INTERNAL);

      static StringM ReadGeneratorResponse (const PinM& Pin, const RFSourceTypeS& External = RF_SOURCE_INTERNAL);

      static StringM1D ReadGeneratorResponse (const PinML& Pins, const RFSourceTypeS& External = RF_SOURCE_INTERNAL);

      static StringM ReadGeneratorResponse (const PinM& Pin, const RFToneS& Tone, const RFSourceTypeS& External = RF_SOURCE_INTERNAL);

      static StringM1D ReadGeneratorResponse (const PinML& Pins, const RFToneS& Tone, const RFSourceTypeS& External = RF_SOURCE_INTERNAL);



      static FloatM GetSourceLevel (const PinM& Pin);

      static FloatM1D GetSourceLevel (const PinML& Pins);

      static FloatM GetSourceLevel (const PinM& Pin, const RFToneS& Tone);

      static FloatM1D GetSourceLevel (const PinML& Pins, const RFToneS& Tone);

      static FloatM GetSourceFrequency (const PinM& Pin);

      static FloatM1D GetSourceFrequency (const PinML& Pins);

      static FloatM GetSourceFrequency (const PinM& Pin, const RFToneS& Tone);

      static FloatM1D GetSourceFrequency (const PinML& Pins, const RFToneS& Tone);

      static FloatM GetSourceLevelOffset (const PinM& Pin);

      static FloatM1D GetSourceLevelOffset (const PinML& Pins);
      

      static FloatM GetSourceLevelRange (const PinM& Pin, const RFSourceLevelRangeType LevelRange);

      static FloatM1D GetSourceLevelRange (const PinML& Pins, const RFSourceLevelRangeType LevelRange);

      static FloatM GetSourceDSA1 (const PinM& Pin);

      static FloatM1D GetSourceDSA1 (const PinML& Pins);

      static FloatM GetSourceDSA1 (const PinM& Pin, const RFToneS& Tone);

      static FloatM1D GetSourceDSA1 (const PinML& Pins, const RFToneS& Tone);      
      
      

      static FloatM GetSourceDSA2 (const PinM& Pin);

      static FloatM1D GetSourceDSA2 (const PinML& Pins);

      static FloatM GetSourceDSA2 (const PinM& Pin, const RFToneS& Tone);

      static FloatM1D GetSourceDSA2 (const PinML& Pins, const RFToneS& Tone);      

      

      static FloatM GetSourceDSA3 (const PinM& Pin);

      static FloatM1D GetSourceDSA3 (const PinML& Pins);

      static FloatM GetSourceDSA3 (const PinM& Pin, const RFToneS& Tone);

      static FloatM1D GetSourceDSA3 (const PinML& Pins, const RFToneS& Tone);      




      static FloatM GetMeasureRxDSA (const PinM& Pin);

      static FloatM1D GetMeasureRxDSA (const PinML& Pins);


      static FloatM GetMeasureIfDSA (const PinM& Pin);

      static FloatM1D GetMeasureIfDSA (const PinML& Pins);




      static ConnectStateM GetSourceConnectState (const PinM& Pin);

      static ConnectStateM1D GetSourceConnectState (const PinML& Pins);


      static RFNoiseSourceM GetNoiseSource (const PinM& Pin);

      static RFNoiseSourceM1D GetNoiseSource (const PinML& Pins);

      static ConnectStateM GetSourceNoiseConnectState (const PinM& Pin);

      static ConnectStateM1D GetSourceNoiseConnectState (const PinML& Pins);


      static BoolM GetModulationState (const PinM& Pin);

      static BoolM1D GetModulationState (const PinML& Pins);



      // awg

      static void DefineWaveform (const StringS& Wave, const PinML& Pins, const FloatM& SampleRate, const FloatM& FilterFrequency, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_BOTH);

      static void DefineWaveform (const StringS& Wave, const PinML& Pins, const FloatM& SampleRate, const FloatM& FilterFrequency, const RFSamplingModeS& SamplingMode, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_BOTH);

      static void DefineComplexWaveform (const StringS& Wave, const PinML& Pins, const FloatM& SampleRate, const FloatM& FilterFrequency, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_BOTH);


      static void DefineSineWaveform (const StringS& Wave, const PinML& Pins, const FloatM& FilterFrequency, const FloatM& Frequency, const FloatM& Phase, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_BOTH);

      static void DefineSineWaveform (const StringS& Wave, const PinML& Pins, const FloatM& FilterFrequency, const FloatM& Frequency, const FloatM& Phase, const RFSamplingModeS SamplingMode, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_BOTH);


      static void LoadWaveform (const StringS& Wave, const RFToneS& Tone);

      static void LoadWaveform (const StringS& Wave, const BoolS& Scaling, const RFToneS& Tone);


      static void LoadWaveform (const StringS& Wave, const FloatM1D& IData, const FloatM1D& QData, const RFToneS& Tone);
      
      static void LoadWaveform (const StringS& Wave, const FloatM1D& IData, const FloatM1D& QData, const RFToneS& Tone, const BoolS ApplyIQSkew );     
       
      static void LoadWaveform (const StringS& Wave, const FloatM1D& IData, const FloatM1D& QData, const BoolS& Scaling, const RFToneS& Tone);
      
      static void LoadWaveform (const StringS& Wave, const FloatM1D& IData, const FloatM1D& QData, const BoolS& Scaling, const RFToneS& Tone, const BoolS ApplyIQSkew );

      static void SetWaveformSampleRate (const StringS& Wave, const FloatM& SampleRate, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_BOTH);

      static void SetWaveformFilterFrequency (const StringS& Wave, const FloatM& FilterFrequency, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_BOTH);

      static void SetWaveformLoopCount (const StringS& Wave, const UnsignedM& LoopCount, const RFModulationModeS& ModulationMode = RF_MODULATION_I_Q, const RFToneS& Tone = RF_TONE_BOTH);


      static void SetWaveformPAPR (const StringS& Wave, const FloatM& PaprDecibels);


      static void SetSourceAlcMode (const PinML& Pins, const RFAlcModeM& AlcMode, const RFToneS& Tone = RF_TONE_BOTH);


      static void DeleteWaveform (const StringS& Wave);


      static void DefineSequence (const StringS& Sequence, const PinML& Pins, const FloatM& SampleRate, const FloatM& FilterFrequency, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_BOTH);
      static void DefineSequence (const StringS& Sequence, const PinML& Pins, const FloatM& SampleRate, const FloatM& FilterFrequency, const RFSamplingModeS& SamplingMode, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_BOTH);

      static void AddSequenceWavelet (const StringS& Sequence, const DSPSequenceSetupStruct& Wavelet, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_BOTH);

      static void DeleteSequence (const StringS& Sequence);


      static void SetAWGCommonModeOffset (const PinML& Pins, const FloatM& Offset, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_BOTH);

      static void SetAWGCommonModeOffset (const PinML& Pins, const FloatM1D& Offset, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_BOTH);

      static void SetAWGGain (const PinML& Pins, const FloatM& Gain, const DSPGainTypeS& Type, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_BOTH);

      static void SetAWGGain (const PinML& Pins, const FloatM1D& Gain, const DSPGainTypeS& Type, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_BOTH);
      

      static void SetAWGSequencerJump(const PinML& Pins, const StringM& Label, const RFModulationModeS& ModulationMode = RF_MODULATION_I_Q, const RFToneS& Tone = RF_TONE_BOTH);
      static void SetAWGSequencerJump(const PinML& Pins, const StringM1D& Label, const RFModulationModeS& ModulationMode = RF_MODULATION_I_Q, const RFToneS& Tone = RF_TONE_BOTH);


      static void ConnectAWG (const PinML& Pins, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_BOTH);

      static void DisconnectAWG (const PinML& Pins, const RFModulationModeS& ModulationMode = RF_MODULATION_I_Q, const RFToneS& Tone = RF_TONE_BOTH);


      static void EnableAWGMarker (const PinML& Pins, const DSPMarkerS& Marker, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_BOTH);

      static void DisableAWGMarker (const PinML& Pins, const DSPMarkerS& Marker, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_BOTH);

      static BoolM1D GetAWGMarkerState (const PinML& Pins, const DSPMarkerS& Marker, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_1);

      static void LoadAWGMarkers (const StringS& Wave, const PinML& Pins, const UnsignedM2D& Data, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_BOTH);

      static void LoadAWGMarkers (const StringS& Wave, const PinML& Pins, const DSPMarkerS& Marker, const UnsignedM2D& Data, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_BOTH);

      static void LoadAWGMarkers (const StringS& Wave, const PinML& Pins, const UnsignedM2D& Data, const BoolS SingleShot, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_BOTH);

      static void LoadAWGMarkers (const StringS& Wave, const PinML& Pins, const DSPMarkerS& Marker, const UnsignedM2D& Data, const BoolS SingleShot, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_BOTH);

      static void ClearAWGMarker (const StringS& Wave, const PinML& Pins, const DSPMarkerS& Marker, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_BOTH);

      static void ClearAWGMarker (const StringS& Wave, const PinML& Pins, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_BOTH);


      static void SelectWaveform (const StringS& Wave, const PinML& Pins, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_BOTH);

      static void SelectWaveform (const StringS& Wave, const PinML& Pins, const UnsignedS& Offset, const UnsignedS& Samples, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_BOTH);

      static void StartAWG (const PinML& Pins, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_BOTH);

      static void StopAWG (const PinML& Pins, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_BOTH);
      static void StopAWG (const PinML& Pins, const BoolM& HoldLastValue, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_BOTH);


      static void SetAWGStaticDCOnStop (const PinML& Pins, const FloatM& value, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_BOTH);



      static FloatM GetWaveformSampleRate (const StringS& Wave, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_1);

      static FloatM GetWaveformFilterFrequency (const StringS& Wave, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_1);

      static FloatM GetWaveformMaxVoltage (const StringS& Wave, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_1);

      static FloatM GetWaveformFrequency (const StringS& Wave, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_1);

      static FloatM GetWaveformPhase (const StringS& Wave, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_1);

      static RFModulationModeM GetWaveformModulationMode (const StringS& Wave, const RFToneS& Tone = RF_TONE_1);


      static UnsignedM GetWaveformLoopCount (const StringS& Wave, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_1);


      static FloatM GetWaveformPAPR (const StringS& Wave);


      static RFAlcModeM GetSourceAlcMode (const PinM& Pin, const RFToneS& Tone = RF_TONE_1);
      static RFAlcModeM1D GetSourceAlcMode (const PinML& Pins, const RFToneS& Tone = RF_TONE_1);


      static FloatM GetAWGCommonModeOffset (const PinM& Pin, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_1);

      static FloatM1D GetAWGCommonModeOffset (const PinML& Pins, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_1);

      static FloatM GetAWGGain (const PinM& Pin, const DSPGainTypeS& Type, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_1);

      static FloatM1D GetAWGGain (const PinML& Pins, const DSPGainTypeS& Type, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_1);


			static void SetAWGUpconversion (const PinML& Pins, const FloatM& Carrier, const DSPQInversionS& QInversion, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_BOTH);


      static FloatM GetAWGCarrier (const PinM& Pin, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_1);
      static FloatM1D GetAWGCarrier (const PinML& Pins, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_1);

      static FloatM GetAWGConverterRate (const PinM& Pin, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_1);
      static FloatM1D GetAWGConverterRate (const PinML& Pins, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_1);

      static DSPQInversionM GetAWGQInversion (const PinM& Pin, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_1);
      static DSPQInversionM1D GetAWGQInversion (const PinML& Pins, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_1);

      static RFSamplingModeM GetAWGSamplingMode (const PinM& Pin, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_1);
      static RFSamplingModeM1D GetAWGSamplingMode (const PinML& Pins, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_1);

      static UnsignedM GetAWGInterpolationRatio (const PinM& Pin, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_1); 

      static UnsignedM1D GetAWGInterpolationRatio (const PinML& Pins, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_1);

      static UnsignedM GetAWGInterpolationRatio (const PinM& Pin, const RFModulationModeS& ModulationMode, const RFToneS& Tone, const RFInterpolationTypeS& Type);

      static UnsignedM1D GetAWGInterpolationRatio (const PinML& Pins, const RFModulationModeS& ModulationMode, const RFToneS& Tone, const RFInterpolationTypeS& Type);


	static BoolM GetAWGUpconversionMode(const PinM& Pins, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_1);

      static BoolM1D GetAWGUpconversionMode (const PinML& Pins, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_1);


      static ConnectStateM GetAWGConnectState (const PinM& Pin, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_1);

      static ConnectStateM1D GetAWGConnectState (const PinML& Pins, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_1);

      static StringS1D GetWaveforms (const PinML& Pins);


      static StringS1D GetSequences (const PinML& Pins);

      static UnsignedS GetSequenceWaveletCount (const StringS& Sequence, const RFModulationModeS& ModulationMode = RF_MODULATION_I, const RFToneS& Tone = RF_TONE_1);

      static DSPSequenceSetupStruct GetSequenceWaveletSettings (const StringS& Sequence, const UnsignedS& Index, const RFModulationModeS& ModulationMode = RF_MODULATION_I, const RFToneS& Tone = RF_TONE_1);


      // measure

      static void SetReadbackParameters (const PinML& Pins, const UnsignedS& DecimationRatio, const FloatS& Carrier = 0.0, const RFFrequencyTypeS& FrequencyType = RF_IF_FREQUENCY, 
																				 const FloatS& Frequency = 0.0, const UnsignedS& UndersamplingFactor = 1, const UnsignedS& ResequenceModulo = 1);


      // measure

      static void SetMeasure (const PinML& Pins, const RFMeasureModeS& Mode, const FloatM& MaxLevel, const FloatM& Frequency, const FloatM& ResBand, const UnsignedS& Averages = 1, const RFAverageModeS& AverageMode = RF_AVERAGE_UTP, const RFSyncModeS& SyncMode = RF_SYNC_MODE_SYNCHRONOUS, const BoolS& SyncDDC=false, const BoolS& UTPSync=false);

      static void SetMeasure (const PinML& Pins, const RFMeasureModeS& Mode, const FloatM1D& MaxLevel, const FloatM1D& Frequency, const FloatM1D& ResBand, const UnsignedS& Averages = 1, const RFAverageModeS& AverageMode = RF_AVERAGE_UTP, const RFSyncModeS& SyncMode = RF_SYNC_MODE_SYNCHRONOUS, const BoolS& SyncDDC=false, const BoolS& UTPSync=false);


      static void SetMeasureEnvelopePower (const PinML& Pins, const UnsignedS& Window, const UnsignedS& Hold, const UnsignedS& Ratio);



      static void SetMeasureEnvelopePowerM (const PinML& Pin, const UnsignedM& Window, const UnsignedM& Hold, const UnsignedS& Ratio);
      static void SetMeasureEnvelopePowerM (const PinML& Pins, const UnsignedM1D& Window, const UnsignedM1D& Hold, const UnsignedS& Ratio);
      


      static RFMeasureModeM GetMeasureMode (const PinM& Pin);

      static RFMeasureModeM1D GetMeasureMode (const PinML& Pins);

      static FloatM GetMeasureLevel (const PinM& Pin);

      static FloatM1D GetMeasureLevel (const PinML& Pins);

      static FloatM GetMeasureFrequency (const PinM& Pin);

      static FloatM1D GetMeasureFrequency (const PinML& Pins);
	   

      static FloatS1D GetSweptMeasureFrequencies ();


      static FloatM GetMeasureResolutionBandwidth (const PinM& Pin);

      static FloatM1D GetMeasureResolutionBandwidth (const PinML& Pins);

      static UnsignedM GetMeasureAverages (const PinM& Pin);

      static UnsignedM1D GetMeasureAverages (const PinML& Pins);

      static RFAverageModeM GetMeasureAverageMode (const PinM& Pin);

      static RFAverageModeM1D GetMeasureAverageMode (const PinML& Pins);



      static void ReadPower (const PinM& Pin, FloatM& Power, const FloatM& SimData);

      static void ReadPower (const PinML& Pins, FloatM1D& Power, const FloatM1D& SimData);



      static void ReadEnvelopePower (const PinM& Pin, FloatM& Power, const FloatM& SimData);

      static void ReadEnvelopePower (const PinML& Pins, FloatM1D& Power, const FloatM1D& SimData);



      static void SetMeasureUser (const PinML& Pins, const RFMeasureModeS& Mode, const FloatM& MaxLevel, const FloatM& Frequency, const FloatM& LOOffset, const RFFilterTypeS& FilterType, const FloatM& IF_FilterFrequency, const FloatM& DiplexerFrequency = UTL_VOID, const RFPerformanceS& Performance = RF_PERFORMANCE_HIGH_LINEARITY, const RFSyncModeS& SyncMode = RF_SYNC_MODE_SYNCHRONOUS, const UnsignedM& Harmonic = 1);

      static void SetMeasureUser (const PinML& Pins, const RFMeasureModeS& Mode, const FloatM1D& MaxLevel, const FloatM1D& Frequency, const FloatM1D& LOOffset, const RFFilterTypeS& FilterType, const FloatM1D& IF_FilterFrequency, const FloatM1D& DiplexerFrequency = UTL_VOID, const RFPerformanceS& Performance = RF_PERFORMANCE_HIGH_LINEARITY, const RFSyncModeS& SyncMode = RF_SYNC_MODE_SYNCHRONOUS, const UnsignedM& Harmonic = 1);

      static void SetMeasureUser (const PinML& Pins, const RFMeasureModeS& Mode, const FloatM& MaxLevel, const FloatM& Frequency, const FloatM& LOOffset, const FloatM& OccupiedBandwidth, const RFPerformanceS& Performance = RF_PERFORMANCE_HIGH_LINEARITY, const RFSyncModeS& SyncMode = RF_SYNC_MODE_SYNCHRONOUS, const UnsignedM& Harmonic = 1);

      static void SetMeasureUser (const PinML& Pins, const RFMeasureModeS& Mode, const FloatM1D& MaxLevel, const FloatM1D& Frequency, const FloatM1D& LOOffset, const FloatM1D& OccupiedBandwidth, const RFPerformanceS& Performance = RF_PERFORMANCE_HIGH_LINEARITY, const RFSyncModeS& SyncMode = RF_SYNC_MODE_SYNCHRONOUS, const UnsignedM& Harmonic = 1);



      static void SetMeasureUser (const PinML& Pins, const RFMeasureModeS& Mode, const FloatM& Frequency, const FloatM& LOOffset, const RFFilterTypeS& FilterType, const FloatM& IF_FilterFrequency, const RFPathS& Path, const FloatM& RXDSA, const FloatM& IFDSA, const FloatM& DiplexerFrequency = UTL_VOID, const RFSyncModeS& SyncMode = RF_SYNC_MODE_SYNCHRONOUS);

      static void SetMeasureUser (const PinML& Pins, const RFMeasureModeS& Mode, const FloatM1D& Frequency, const FloatM1D& LOOffset, const RFFilterTypeS& FilterType, const FloatM1D& IF_FilterFrequency, const RFPathS& Path, const FloatM1D& RXDSA, const FloatM1D& IFDSA, const FloatM1D& DiplexerFrequency = UTL_VOID, const RFSyncModeS& SyncMode = RF_SYNC_MODE_SYNCHRONOUS);

      static void SetMeasureUser (const PinML& Pins, const RFMeasureModeS& Mode, const FloatM& Frequency, const FloatM& LOOffset, const FloatM& OccupiedBandwidth, const RFPathS& Path, const FloatM& RXDSA, const FloatM& IFDSA, const RFSyncModeS& SyncMode = RF_SYNC_MODE_SYNCHRONOUS);

      static void SetMeasureUser (const PinML& Pins, const RFMeasureModeS& Mode, const FloatM1D& Frequency, const FloatM1D& LOOffset, const FloatM1D& OccupiedBandwidth, const RFPathS& Path, const FloatM1D& RXDSA, const FloatM1D& IFDSA, const RFSyncModeS& SyncMode = RF_SYNC_MODE_SYNCHRONOUS);
      
      


      static FloatM GetMeasureLOOffset (const PinM& Pin);

      static FloatM1D GetMeasureLOOffset (const PinML& Pins);

      static RFFilterTypeM GetMeasureFilterType (const PinM& Pin);

      static RFFilterTypeM1D GetMeasureFilterType (const PinML& Pins);

      static FloatM GetMeasureFilterFrequency (const PinM& Pin);

      static FloatM1D GetMeasureFilterFrequency (const PinML& Pins);

      static FloatM GetMeasureDiplexerFrequency (const PinM& Pin);

      static FloatM1D GetMeasureDiplexerFrequency (const PinML& Pins);

      static FloatM GetMeasureOccupiedBandwidth (const PinM& Pin);
      static FloatM1D GetMeasureOccupiedBandwidth (const PinML& Pins);


	  static void SetDigitizer (const PinML& Pins, const FloatS& SampleRate, const UnsignedS& Samples, const UnsignedS& Averages = 1, const RFAverageModeS& AverageMode = RF_AVERAGE_UTP);

      static void SetDigitizer (const PinML& Pins, const FloatS& SampleRate, const UnsignedS& Samples, const FloatS& FilterFrequency, const RFPrecisionS& Precision, const UnsignedS& Averages,
                                const RFAverageModeS& AverageMode, const UnsignedS& Loops, const BoolS& LowSampling, const BoolS& SyncDDC = false, const BoolS& UTPSync = false); 

			static void SetDigitizer (const PinML& Pins, const FloatS& SampleRate, const UnsignedS& Samples, const DSPFilterTypeS& FilterType, const FloatS& FilterFrequency, const RFPrecisionS& Precision,
																const UnsignedS& Averages, const RFAverageModeS& AverageMode, const UnsignedS& Loops, const BoolS& LowSampling, const BoolS& SyncDDC = false, 
																const BoolS& UTPSync = false); 

      static void SetDigitizer (const PinML& Pins, const FloatS& ConverterRate, const UnsignedS& DecimationRatio, const UnsignedS& Samples, const FloatS& FilterFrequency,
                                const RFPrecisionS& Precision, const UnsignedS& Averages, const RFAverageModeS& AverageMode, const UnsignedS& Loops, const BoolS& LowSampling, 
																const BoolS& SyncDDC = false, const BoolS& UTPSync = false);

			static void SetDigitizer (const PinML& Pins, const FloatS& ConverterRate, const UnsignedS& DecimationRatio, const UnsignedS& Samples, const DSPFilterTypeS& FilterType, 
																const FloatS& FilterFrequency, const RFPrecisionS& Precision, const UnsignedS& Averages, const RFAverageModeS& AverageMode, const UnsignedS& Loops, 
																const BoolS& LowSampling, const BoolS& SyncDDC = false, const BoolS& UTPSync = false);

			static void SetDigitizer (const PinML& Pins, const FloatS& ConverterRate, const UnsignedS& DecimationRatio, const UnsignedS& Samples, const DSPFilterTypeS& FilterType, 
																const FloatS& FilterFrequency, const RFPrecisionS& Precision, const UnsignedS& Averages, const RFAverageModeS& AverageMode, const UnsignedS& Loops, 
																const BoolS& LowSampling, const DSPSyncModeS& SyncMode, const BoolS& SyncDDC = false, const BoolS& UTPSync = false);

      static void SetDigitizer (const PinML& Pins, const FloatS& SampleRate, const UnsignedS& Samples, const FloatS& FilterFrequency, const RFPrecisionS& Precision, const UnsignedS& Averages,
                                const RFAverageModeS& AverageMode, const UnsignedS& Loops, const FloatM& Carrier, const RFFrequencyTypeS& FrequencyType, const FloatM& Frequency, 
																const BoolS& SyncDDC = false, const BoolS& UTPSync = false);

			static void SetDigitizer (const PinML& Pins, const FloatS& SampleRate, const UnsignedS& Samples, const DSPFilterTypeS& FilterType, const FloatS& FilterFrequency, const RFPrecisionS& Precision, 
																const UnsignedS& Averages, const RFAverageModeS& AverageMode, const UnsignedS& Loops, const FloatM& Carrier, const RFFrequencyTypeS& FrequencyType, 
																const FloatM& Frequency, const BoolS& SyncDDC = false, const BoolS& UTPSync = false);

      static void SetDigitizer (const PinML& Pins, const FloatS& ConverterRate, const UnsignedS& DecimationRatio, const UnsignedS& Samples, const FloatS& FilterFrequency, 
																const RFPrecisionS& Precision, const UnsignedS& Averages, const RFAverageModeS& AverageMode, const UnsignedS& Loops, const FloatM& Carrier, 
                                const RFFrequencyTypeS& FrequencyType, const FloatM& Frequency, const BoolS& SyncDDC = false, const BoolS& UTPSync = false);

			static void SetDigitizer (const PinML& Pins, const FloatS& ConverterRate, const UnsignedS& DecimationRatio, const UnsignedS& Samples, const DSPFilterTypeS& FilterType, 
																const FloatS& FilterFrequency, const RFPrecisionS& Precision, const UnsignedS& Averages, const RFAverageModeS& AverageMode, const UnsignedS& Loops, 
																const FloatM& Carrier, const RFFrequencyTypeS& FrequencyType, const FloatM& Frequency, const BoolS& SyncDDC = false, const BoolS& UTPSync = false);

			static void SetDigitizer (const PinML& Pins, const FloatS& ConverterRate, const UnsignedS& DecimationRatio, const UnsignedS& Samples, const DSPFilterTypeS& FilterType, 
																const FloatS& FilterFrequency, const RFPrecisionS& Precision, const UnsignedS& Averages, const RFAverageModeS& AverageMode, const UnsignedS& Loops, 
																const FloatM& Carrier, const RFFrequencyTypeS& FrequencyType, const FloatM& Frequency, const DSPSyncModeS& SyncMode,
                                                                const BoolS& SyncDDC = false, const BoolS& UTPSync = false);


      static FloatM GetMeasureSampleRate (const PinM& Pin);

      static FloatM1D GetMeasureSampleRate (const PinML& Pins);

      static UnsignedM GetMeasureSamples (const PinM& Pin);

      static UnsignedM1D GetMeasureSamples (const PinML& Pins);

      static FloatM GetDigitizerFilterFrequency (const PinM& Pin);

      static FloatM1D GetDigitizerFilterFrequency (const PinML& Pins);

      static RFPrecisionM GetDigitizerPrecision (const PinM& Pin);

      static RFPrecisionM1D GetDigitizerPrecision (const PinML& Pins);

      static FloatM GetDigitizerCarrier (const PinM& Pin);

      static FloatM1D GetDigitizerCarrier (const PinML& Pins);

      static FloatM GetDigitizerLOFrequency (const PinM& Pin);

      static FloatM1D GetDigitizerLOFrequency (const PinML& Pins);

      static FloatM GetDigitizerIFFrequency (const PinM& Pin);

      static FloatM1D GetDigitizerIFFrequency (const PinML& Pins);

      static FloatM GetDigitizerConverterRate (const PinM& Pin);

      static FloatM1D GetDigitizerConverterRate (const PinML& Pins);

      static UnsignedM GetDigitizerDecimationRatio (const PinM& Pin);

      static UnsignedM1D GetDigitizerDecimationRatio (const PinML& Pins);

      static UnsignedM GetDigitizerLoops (const PinM& Pin);

      static UnsignedM1D GetDigitizerLoops (const PinML& Pins);


      static void ReadPowerUser (const PinM& Pin, const FloatS& Frequency, FloatM& Power, const FloatM& SimData);

      static void ReadPowerUser (const PinML& Pins, const FloatS& Frequency, FloatM1D& Power, const FloatM1D& SimData);

      static void ReadPowerUser (const PinM& Pin, const FloatS1D& Frequencies, FloatM1D& Power, const FloatM1D& SimData);

      static void ReadPowerUser (const PinML& Pins, const FloatS1D& Frequencies, FloatM2D& Power, const FloatM2D& SimData);

      static void ReadPowerUser (const PinM& Pin, const FloatS& Frequency, const FloatS& Bandwidth, FloatM& Power, const FloatM& SimData);

      static void ReadPowerUser (const PinML& Pins, const FloatS& Frequency, const FloatS& Bandwidth, FloatM1D& Power, const FloatM1D& SimData);

      static void ReadPowerUser (const PinM& Pin, const FloatS1D& Frequencies, const FloatS1D& Bandwidths, FloatM1D& Data, const FloatM1D& SimData);

      static void ReadPowerUser (const PinML& Pins, const FloatS1D& Frequencies, const FloatS1D& Bandwidths, FloatM2D& Data, const FloatM2D& SimData);


      static void SetMeasureNoiseYFactor (const PinML& Pins, const FloatM& Frequency, const PinML& SrcPins, const UnsignedS& Averages);

      static void SetMeasureNoiseYFactor (const PinML& Pins, const FloatM1D& Frequency, const PinML& SrcPins, const UnsignedS& Averages);

      static void SetMeasureNoiseYFactor (const PinML& Pins, const FloatM& Frequency, const FloatM& SrcFrequency, const PinML& SrcPins, const UnsignedS& Averages);

      static void SetMeasureNoiseYFactor (const PinML& Pins, const FloatM1D& Frequency, const FloatM1D& SrcFrequency, const PinML& SrcPins, const UnsignedS& Averages);

      static void SetMeasureNoiseYFactor (const PinML& Pins, const FloatM& Frequency, const PinML& SrcPins, const FloatM& DUTGain, const UnsignedS& Averages);

      static void SetMeasureNoiseYFactor (const PinML& Pins, const FloatM1D& Frequency, const PinML& SrcPins, const FloatM1D& DUTGain, const UnsignedS& Averages);

      static void SetMeasureNoiseYFactor (const PinML& Pins, const FloatM& Frequency, const FloatM& SrcFrequency, const PinML& SrcPins, const FloatM& DUTGain, const UnsignedS& Averages);

      static void SetMeasureNoiseYFactor (const PinML& Pins, const FloatM1D& Frequency, const FloatM1D& SrcFrequency, const PinML& SrcPins, const FloatM1D& DUTGain, const UnsignedS& Averages);

      static void SetMeasureNoiseYFactor (const PinML& Pins, const FloatM& Frequency, const PinML& SrcPins, const UnsignedS& Averages, const RFLOModeS& LOMode);

      static void SetMeasureNoiseYFactor (const PinML& Pins, const FloatM1D& Frequency, const PinML& SrcPins, const UnsignedS& Averages, const RFLOModeS& LOMode);

      static void SetMeasureNoiseYFactor (const PinML& Pins, const FloatM& Frequency, const PinML& SrcPins, const UnsignedS& Averages, const RFLOModeS& LOMode, const RFNOISEModeS& NoiseMode);

      static void SetMeasureNoiseYFactor (const PinML& Pins, const FloatM1D& Frequency, const PinML& SrcPins, const UnsignedS& Averages, const RFLOModeS& LOMode, const RFNOISEModeS& NoiseMode);

      static void SetMeasureNoiseYFactor (const PinML& Pins, const FloatM& Frequency, const FloatM& SrcFrequency, const PinML& SrcPins, const UnsignedS& Averages, const RFLOModeS& LOMode);

      static void SetMeasureNoiseYFactor (const PinML& Pins, const FloatM1D& Frequency, const FloatM1D& SrcFrequency, const PinML& SrcPins, const UnsignedS& Averages, const RFLOModeS& LOMode);

      static void SetMeasureNoiseYFactor (const PinML& Pins, const FloatM& Frequency, const PinML& SrcPins, const FloatM& DUTGain, const UnsignedS& Averages, const RFLOModeS& LOMode);

      static void SetMeasureNoiseYFactor (const PinML& Pins, const FloatM1D& Frequency, const PinML& SrcPins, const FloatM1D& DUTGain, const UnsignedS& Averages, const RFLOModeS& LOMode);

      static void SetMeasureNoiseYFactor (const PinML& Pins, const FloatM& Frequency, const FloatM& SrcFrequency, const PinML& SrcPins, const FloatM& DUTGain, const UnsignedS& Averages, const RFLOModeS& LOMode);

      static void SetMeasureNoiseYFactor (const PinML& Pins, const FloatM1D& Frequency, const FloatM1D& SrcFrequency, const PinML& SrcPins, const FloatM1D& DUTGain, const UnsignedS& Averages, const RFLOModeS& LOMode);

      static void SetMeasureNoiseYFactor (const PinML& Pins, const FloatM& Frequency, const FloatM& SrcFrequency, const PinML& SrcPins, const UnsignedS& Averages, const RFLOModeS& LOMode, const RFNOISEModeS& NoiseMode);

      static void SetMeasureNoiseYFactor (const PinML& Pins, const FloatM1D& Frequency, const FloatM1D& SrcFrequency, const PinML& SrcPins, const UnsignedS& Averages, const RFLOModeS& LOMode, const RFNOISEModeS& NoiseMode);

      static void SetMeasureNoiseYFactor (const PinML& Pins, const FloatM& Frequency, const PinML& SrcPins, const FloatM& DUTGain, const UnsignedS& Averages, const RFLOModeS& LOMode, const RFNOISEModeS& NoiseMode);

      static void SetMeasureNoiseYFactor (const PinML& Pins, const FloatM1D& Frequency, const PinML& SrcPins, const FloatM1D& DUTGain, const UnsignedS& Averages, const RFLOModeS& LOMode, const RFNOISEModeS& NoiseMode);

      static void SetMeasureNoiseYFactor (const PinML& Pins, const FloatM& Frequency, const FloatM& SrcFrequency, const PinML& SrcPins, const FloatM& DUTGain, const UnsignedS& Averages, const RFLOModeS& LOMode, const RFNOISEModeS& NoiseMode);

      static void SetMeasureNoiseYFactor (const PinML& Pins, const FloatM1D& Frequency, const FloatM1D& SrcFrequency, const PinML& SrcPins, const FloatM1D& DUTGain, const UnsignedS& Averages, const RFLOModeS& LOMode, const RFNOISEModeS& NoiseMode);

      static void SetMeasureNoiseYFactor (const PinML& Pins, const FloatM& Frequency, const PinML& SrcPins, const FloatM& DUTGain, const FloatM1D& DUTSparameters, const UnsignedS& Averages);

      static void SetMeasureNoiseYFactor (const PinML& Pins, const FloatM1D& Frequency, const PinML& SrcPins, const FloatM1D& DUTGain, const FloatM2D& DUTSparameters, const UnsignedS& Averages);

      static void SetMeasureNoiseYFactor (const PinML& Pins, const FloatM& Frequency, const FloatM& SrcFrequency, const PinML& SrcPins, const FloatM& DUTGain, const FloatM1D& DUTSparameters, const UnsignedS& Averages);

      static void SetMeasureNoiseYFactor (const PinML& Pins, const FloatM1D& Frequency, const FloatM1D& SrcFrequency, const PinML& SrcPins, const FloatM1D& DUTGain, const FloatM2D& DUTSparameters, const UnsignedS& Averages);

      static FloatM GetMeasureNoiseSourceFrequency (const PinM& Pin);

      static FloatM1D GetMeasureNoiseSourceFrequency (const PinML& Pins);

      static FloatM GetMeasureNoiseDUTGain (const PinM& Pin);

      static FloatM1D GetMeasureNoiseDUTGain (const PinML& Pins);

      static void SetMeasureNoiseTermination (const PinML& Pins, const FloatM& Frequency, const PinML& SrcPins, const FloatM& DUTGain, const UnsignedS& Averages);

      static void SetMeasureNoiseTermination (const PinML& Pins, const FloatM1D& Frequency, const PinML& SrcPins, const FloatM1D& DUTGain, const UnsignedS& Averages);
      static void SetMeasureNoiseTermination (const PinML& Pins, const FloatM& Frequency, const PinML& SrcPins, const FloatM& DUTGain, const UnsignedS& Averages,const RFLOModeS& LOMode);
      static void SetMeasureNoiseTermination (const PinML& Pins, const FloatM1D& Frequency, const PinML& SrcPins, const FloatM1D& DUTGain, const UnsignedS& Averages,const RFLOModeS& LOMode);
      static void SetMeasureNoiseTermination (const PinML& Pins, const FloatM& Frequency, const PinML& SrcPins, const FloatM& DUTGain, const UnsignedS& Averages,const RFLOModeS& LOMode, const RFNOISEModeS& NoiseMode);
      static void SetMeasureNoiseTermination (const PinML& Pins, const FloatM1D& Frequency, const PinML& SrcPins, const FloatM1D& DUTGain, const UnsignedS& Averages,const RFLOModeS& LOMode, const RFNOISEModeS& NoiseMode);
      static void SetMeasureNoiseTermination (const PinML& Pins, const FloatM& Frequency, const PinML& SrcPins, const FloatM& DUTGain, const FloatM1D& DUTSparameters, const UnsignedS& Averages);
      static void SetMeasureNoiseTermination (const PinML& Pins, const FloatM1D& Frequency, const PinML& SrcPins, const FloatM1D& DUTGain, const FloatM2D& DUTSparameters,const UnsignedS& Averages);

      static void ReadNoise (const PinM& Pin, FloatM1D& Noise, const FloatM1D& SimData);

      static void ReadNoise (const PinML& Pins, FloatM2D& Noise, const FloatM2D& SimData);


      static void SetMeasure1PortVector (const PinML& Pins, const FloatM& Level, const FloatS& Frequency, const FloatS& ResBand, const UnsignedS& Averages, const UnsignedS& RatioAverages = 1);

      static void SetMeasure1PortVector (const PinML& Pins, const FloatM& Level, const FloatS1D& Frequency, const FloatS& ResBand, const UnsignedS& Averages, const UnsignedS& RatioAverages = 1);


      static RFSequenceModeM GetMeasureSequenceMode (const PinM& Pin);

      static RFSequenceModeM1D GetMeasureSequenceMode (const PinML& Pins);


      static void Read1PortVector (const PinM& Pin, const RFVectorResultTypeS& ResultType, FloatM1D& Result, const FloatM1D& SimData);

      static void Read1PortVector (const PinML& Pins, const RFVectorResultTypeS& ResultType, FloatM2D& Result, const FloatM2D& SimData);

      static void Read1PortVector (const PinM& Pin, const RFVectorResultTypeS& ResultType, const RFDataModeS& DataMode, FloatM1D& Result, const FloatM1D& SimData);

      static void Read1PortVector (const PinML& Pins, const RFVectorResultTypeS& ResultType, const RFDataModeS& DataMode, FloatM2D& Result, const FloatM2D& SimData);


      static void SetMeasure2PortVector (const PinML& Pins1, const PinML& Pins2, const FloatM& Level, const FloatS& Frequency, const FloatS& ResBand, const UnsignedS& Averages);

      static void SetMeasure2PortVector (const PinML& Pins1, const PinML& Pins2, const FloatM& Level, const FloatS1D& Frequency, const FloatS& ResBand, const UnsignedS& Averages);

      static void SetMeasure2PortVector (const PinML& Pins1, const PinML& Pins2, const FloatM& Level, const FloatS& Frequency, const FloatS& ResBand, const UnsignedS& Averages, const FloatS& Wait);

      static void SetMeasure2PortVector (const PinML& Pins1, const PinML& Pins2, const FloatM& Level, const FloatS& DUTGain, const FloatS& Frequency, const FloatS& ResBand, const UnsignedS& Averages);

      static void SetMeasure2PortVector (const PinML& Pins1, const PinML& Pins2, const FloatM& Level, const FloatS& DUTGain, const FloatS1D& Frequency, const FloatS& ResBand, const UnsignedS& Averages);

      static void SetMeasure2PortVector (const PinML& Pins1, const PinML& Pins2, const FloatM& Level, const FloatS1D& Frequency, const FloatS& ResBand, const UnsignedS& Averages, const FloatS& Wait);

      static void SetMeasure2PortVector (const PinML& Pins1, const PinML& Pins2, const FloatM& Level, const FloatS& DUTGain, const FloatS& Frequency, const FloatS& ResBand, const UnsignedS& Averages, const FloatS& Wait, const UnsignedS& RatioAverages = 1);

      static void SetMeasure2PortVector (const PinML& Pins1, const PinML& Pins2, const FloatM& Level, const FloatS& DUTGain, const FloatS1D& Frequency, const FloatS& ResBand, const UnsignedS& Averages, const FloatS& Wait, const UnsignedS& RatioAverages = 1);

      static FloatM GetMeasureVectorWait (const PinM& Pin);

      static FloatM1D GetMeasureVectorWait (const PinML& Pins);

      static UnsignedM GetRatioAverages (const PinM& Pin);
      static UnsignedM1D GetRatioAverages (const PinML& Pins);


      static void Read2PortVector (const PinM& Pin1, const PinM& Pin2, const RFVectorResultTypeS& ResultType, FloatM1D& Result, const FloatM1D& SimData);

      static void Read2PortVector (const PinML& Pins1, const PinML& Pins2, const RFVectorResultTypeS& ResultType, FloatM2D& Result, const FloatM2D& SimData);

      static void Read2PortVector (const PinM& Pin1, const PinM& Pin2, const RFVectorResultTypeS& ResultType, const RFDataModeS& DataMode, FloatM1D& Result, const FloatM1D& SimData);

      static void Read2PortVector (const PinML& Pins1, const PinML& Pins2, const RFVectorResultTypeS& ResultType, const RFDataModeS& DataMode, FloatM2D& Result, const FloatM2D& SimData);



      static void SetMeasure1PortSwept (const PinML& Pins, const FloatM& Level, const FloatS& StartFrequency, const FloatS& StopFrequency, const FloatS& FrequencyStep, const UnsignedS& Averages = 16);
      
      static void SetMeasure1PortSweptUser (const PinML& Pins, const FloatM& Level, const FloatS& StartFrequency, const FloatS& StopFrequency, const FloatS& FrequencyStep, const UnsignedS& Averages = 16);



      static void Read1PortSwept (const PinM& Pin, const RFVectorResultTypeS& ResultType, FloatM1D& Result, const FloatM1D& SimData);

      static void Read1PortSwept (const PinML& Pins, const RFVectorResultTypeS& ResultType, FloatM2D& Result, const FloatM2D& SimData);

      static void Read1PortSwept (const PinM& Pin, const RFVectorResultTypeS& ResultType, const RFDataModeS& DataMode, FloatM1D& Result, const FloatM1D& SimData);

      static void Read1PortSwept (const PinML& Pins, const RFVectorResultTypeS& ResultType, const RFDataModeS& DataMode, FloatM2D& Result, const FloatM2D& SimData);

      static void SetMeasure2PortSwept (const PinML& Pins1, const PinML& Pins2, const FloatM& Level, const FloatS& StartFrequency, const FloatS& StopFrequency, const FloatS& FrequencyStep, const UnsignedS& Averages = 16);

      static void SetMeasure2PortSwept (const PinML& Pins1, const PinML& Pins2, const FloatM& Level, const FloatS& DUTGain, const FloatS& StartFrequency, const FloatS& StopFrequency, const FloatS& FrequencyStep, const UnsignedS& Averages);

      static void SetMeasure2PortSwept (const PinML& Pins1, const PinML& Pins2, const FloatM& Level, const FloatS& DUTGain, const FloatS& StartFrequency, const FloatS& StopFrequency, const FloatS& FrequencyStep, const UnsignedS& Averages, const FloatS& Wait);
      
      static void SetMeasure2PortSweptUser (const PinML& Pins1, const PinML& Pins2, const FloatM& Level, const FloatS& StartFrequency, const FloatS& StopFrequency, const FloatS& FrequencyStep, const UnsignedS& Averages = 16);

      static void SetMeasure2PortSweptUser (const PinML& Pins1, const PinML& Pins2, const FloatM& Level, const FloatS& DUTGain, const FloatS& StartFrequency, const FloatS& StopFrequency, const FloatS& FrequencyStep, const UnsignedS& Averages);

      static void SetMeasure2PortSweptUser (const PinML& Pins1, const PinML& Pins2, const FloatM& Level, const FloatS& DUTGain, const FloatS& StartFrequency, const FloatS& StopFrequency, const FloatS& FrequencyStep, const UnsignedS& Averages, const FloatS& Wait);
    
      

      static void Read2PortSwept (const PinM& Pin1, const PinM& Pin2, const RFVectorResultTypeS& ResultType, FloatM1D& Result, const FloatM1D& SimData);

      static void Read2PortSwept (const PinML& Pins1, const PinML& Pins2, const RFVectorResultTypeS& ResultType, FloatM2D& Result, const FloatM2D& SimData);

      static void Read2PortSwept (const PinM& Pin1, const PinM& Pin2, const RFVectorResultTypeS& ResultType, const RFDataModeS& DataMode, FloatM1D& Result, const FloatM1D& SimData);

      static void Read2PortSwept (const PinML& Pins1, const PinML& Pins2, const RFVectorResultTypeS& ResultType, const RFDataModeS& DataMode, FloatM2D& Result, const FloatM2D& SimData);


      static void SetMeasureHarmonic (const PinML& Pins, const FloatM& HarmonicLevel, const FloatM& Frequency, const UnsignedS& Harmonic, const FloatM& ResBand, const UnsignedS& Averages, const RFMeasureModeS& mode = RF_REFLECTED);

      static void SetMeasureHarmonic (const PinML& Pins, const FloatM1D& HarmonicLevel, const FloatM1D& Frequency, const UnsignedS& Harmonic, const FloatM1D& ResBand, const UnsignedS& Averages, const RFMeasureModeS& mode = RF_REFLECTED);

      static UnsignedM GetMeasureHarmonic (const PinM& Pin);

      static UnsignedM1D GetMeasureHarmonic (const PinML& Pins);


      static void ReadTimeDomain (const PinM& Pin, const RFDataModeS& DataMode, FloatM1D& Data, const FloatM1D& SimData);

    static void ReadTimeDomain (const PinM& Pin,  IntM1D& Data, const IntM1D& SimData, const IntS& ScaleFactor=0);
    static void ReadTimeDomain (const PinM& Pin, const UnsignedM& Offset, const UnsignedS& Samples,  IntM1D& Data, const IntM1D& SimData, const IntS& ScaleFactor=0);
    static void ReadTimeDomain (const PinML& Pin,  IntM2D& Data, const IntM2D& SimData, const IntS& ScaleFactor=0);
    static void ReadTimeDomain (const PinML& Pin, const UnsignedM& Offset, const UnsignedS& Samples,  IntM2D& Data, const IntM2D& SimData, const IntS& ScaleFactor=0);

      static void ReadTimeDomain (const PinML& Pins, const RFDataModeS& DataMode, FloatM2D& Data, const FloatM2D& SimData);


      static void ReadTimeDomain (const PinM& Pin, const UnsignedM& Offset, const UnsignedS& Samples, const RFDataModeS& DataMode, FloatM1D& Data, const FloatM1D& SimData);

      static void ReadTimeDomain (const PinML& Pins, const UnsignedM& Offset, const UnsignedS& Samples, const RFDataModeS& DataMode, FloatM2D& Data, const FloatM2D& SimData);

// @cond INTERNAL
      static void ReadDataBuffTimeDomain (const PinM& Pin, const RFDataModeS& DataMode, const StringS& BuffName, const FloatM1D& SimData);
      static void ReadDataBuffTimeDomain (const PinML& Pins, const RFDataModeS& DataMode, const StringS& BuffName, const FloatM2D& SimData);
      static void ReadDataBuffTimeDomain (const PinM& Pin, const RFDataModeS& DataMode, const FloatM &multFactor, const StringS& BuffName, const FloatM1D& SimData);
      static void ReadDataBuffTimeDomain (const PinML& Pins, const RFDataModeS& DataMode, const FloatM1D &multFactor, const StringS& BuffName, const FloatM2D& SimData);
      static void ReadDataBuffTimeDomain (const PinM& Pin, const UnsignedM& Offset, const UnsignedS& Samples, const RFDataModeS& DataMode, const StringS& BuffName, const FloatM1D& SimData);
      static void ReadDataBuffTimeDomain (const PinML& Pins, const UnsignedM& Offset, const UnsignedS& Samples, const RFDataModeS& DataMode, const StringS& BuffName, const FloatM2D& SimData);
      static void ReadDataBuffTimeDomain (const PinM& Pin, const UnsignedM& Offset, const UnsignedS& Samples, const RFDataModeS& DataMode, const FloatM &multFactor, const StringS& BuffName, const FloatM1D& SimData);
      static void ReadDataBuffTimeDomain (const PinML& Pins, const UnsignedM& Offset, const UnsignedS& Samples, const RFDataModeS& DataMode, const FloatM1D &multFactor, const StringS& BuffName, const FloatM2D& SimData);
// @endcond


      static void ReadFrequencyDomain (const PinM& Pin, const RFFrequencyDomainModeS& Mode, const RFDataModeS& DataMode, FloatM1D& Data, const FloatM1D& SimData);

      static void ReadFrequencyDomain (const PinML& Pins, const RFFrequencyDomainModeS& Mode, const RFDataModeS& DataMode, FloatM2D& Data, const FloatM2D& SimData);

      static void StartMeasure (const PinML& Pins);

      static BoolM Wait (const PinM& Pin);

      static BoolM1D Wait (const PinML& Pins);


      static void SetTimeout (const FloatS& Timeout);


      static FloatS GetTimeout ();


      static void SetInvalidMeasureValue (const PinML& Pins, const FloatM& Value);

      static void SetInvalidMeasureValue (const PinML& Pins, const FloatM1D& Value);


      static FloatM GetInvalidMeasureValue (const PinM& Pin);

      static FloatM1D GetInvalidMeasureValue (const PinML& Pins);


      static void SetMeasureLOFrequency (const PinML& Pins, const FloatM& Frequency, const FloatM& Offset);
      static void SetMeasureLOFrequency (const PinML& Pins, const FloatM1D& Frequency, const FloatM1D& Offset);


      static FloatM GetMeasureLOFrequency (const PinM& Pin);

      static FloatM1D GetMeasureLOFrequency (const PinML& Pins);

      static FloatM GetMeasureIFFrequency (const PinM& Pin);

      static FloatM1D GetMeasureIFFrequency (const PinML& Pins);


      static void SetMeasureLevelOffset (const PinML& Pins, const FloatM& Level);

      static void SetMeasureLevelOffset (const PinML& Pins, const FloatM1D& Level);


      static FloatM GetMeasureLevelOffset (const PinM& Pin);

      static FloatM1D GetMeasureLevelOffset (const PinML& Pins);


      static void SetMeasureGain (const PinML& Pins, const FloatM& RFGain, const FloatM& IFGain);

      static void SetMeasureGain (const PinML& Pins, const FloatM1D& RFGain, const FloatM1D& IFGain);


      static FloatM GetMeasureRFGain (const PinM& Pin);

      static FloatM1D GetMeasureRFGain (const PinML& Pins);

      static FloatM GetMeasureIFGain (const PinM& Pin);

      static FloatM1D GetMeasureIFGain (const PinML& Pins);

      static UnsignedM GetMeasureBin (const PinM& Pin);

      static UnsignedM1D GetMeasureBin (const PinML& Pins);



      static void ReadDigitizerOverrangeFlag(const PinM& Pin, BoolM& OverRangeFlag, const BoolM& SimData = UTL_VOID);
      static void ReadDigitizerOverrangeFlag(const PinML& Pins, BoolM1D& OverRangeFlag, const BoolM1D& SimData = UTL_VOID);


      static void ReadDigitizerTriggerSkew(const PinM& Pin, UnsignedM& SkewData, const UnsignedM& SimData = UTL_VOID);
      static void ReadDigitizerTriggerSkew(const PinML& Pins, UnsignedM1D& SkewData, const UnsignedM1D& SimData = UTL_VOID);


      // miscellaneous

      static void Initialize (const RFInitializeS initialize = RF_INITIALIZE_FULL);

      static void Terminate (const PinML& Pins);


      static void Prepare ();


      static void SetPathMode (const PinML& Pins, const RFPathModeS& Mode);

      static void SetQuietMode (const BoolS& QuietMode);


      static void ConnectTrigger (const PinML& Pins, const DSPTriggerTypeS& TriggerType, const StringS& SyncRef, const DSPTriggerEventS& TriggerEvent, const RFToneS& Tone);
      static void ConnectTrigger (const PinML& Pins, const DSPTriggerTypeS& TriggerType, const StringS& SyncRef, const RFModulationModeS& ModulationMode, const RFToneS& Tone);
      static void ConnectTrigger (const PinML& Pins, const DSPTriggerTypeS& TriggerType, const StringS& SyncRef, const DSPTriggerEventS& TriggerEvent, const RFModulationModeS& ModulationMode, const RFToneS& Tone);
      static void ConnectTrigger (const PinML& Pins, const DSPTriggerTypeS& TriggerType, const StringS& SyncRef, const DSPTriggerEventS& TriggerEvent = DSP_TRIGGER_RISING);
      static void ConnectTrigger (const PinML& Pins, const DSPTriggerTypeS& TriggerType, const DSPTriggerEventS& TriggerEvent = DSP_TRIGGER_RISING);

      static void ConnectDUTTrigger (const PinML& Pins, const DSPTriggerTypeS& TriggerType, const DSPTriggerEventS& TriggerEvent = DSP_TRIGGER_RISING);
      static void ConnectDUTTrigger (const PinML& Pins, const DSPTriggerTypeS& TriggerType, const DSPTriggerEventS& TriggerEvent, const RFModulationModeS& ModulationMode, const RFToneS& Tone);


      static void SetEnvelopeTriggerLevel(const PinML& Pins, const FloatM& ThresholdLevelInDbm, const FloatS& EnvelopeFilterParam,
                                         const DSPTriggerEventS& Event, const BoolS& FilterTypeFrequency);

      static void DisconnectTrigger (const PinML& Pins, const DSPTriggerTypeS& TriggerType, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_1);
      static void DisconnectTrigger (const PinML& Pins, const DSPTriggerTypeS& TriggerType);


      static void SetTriggerDelay(const PinML& Pins, const FloatS& delay);
      static void SetTriggerDelay(const PinML& Pins, const DSPTriggerTypeS& TriggerType, const FloatM& delay);
      static void SetTriggerDelay(const PinML& Pins, const DSPTriggerTypeS& TriggerType, const FloatM1D& delay);



      
      static FloatM   GetTriggerDelay(const PinM& Pin);
      static FloatM1D GetTriggerDelay(const PinML& Pins);
      static FloatM   GetTriggerDelay(const PinM& Pin, const DSPTriggerTypeS& TriggerType);
      static FloatM1D GetTriggerDelay(const PinML& Pins, const DSPTriggerTypeS& TriggerType);
      
 


      static void   ReadTemperature(const PinM& Pin, const IntM& Location, FloatM& Temperature, const FloatM& TemperatureSim);

      static void ConnectIFOutput (const PinML& Pins, const RFIFOutputS& Output);

      static void DisconnectIFOutput (const PinML& Pins);


      static void ConnectLogAmp (const PinML& Pins);

      static void DisconnectLogAmp (const PinML& Pins);



      static RFPathModeM GetPathMode (const PinM& Pin);

      static RFPathModeM1D GetPathMode (const PinML& Pins);

      static BoolS GetQuietMode ();

      static ConnectStateM GetIFOutputConnectState (const PinM& Pin);
      static ConnectStateM1D GetIFOutputConnectState (const PinML& Pins);


      static ConnectStateM GetLogAmpConnectState (const PinM& Pin);
      static ConnectStateM1D GetLogAmpConnectState (const PinML& Pins);


      static  void GetDSPLoopbackPins (const PinM& RFPins, const RFModulationModeS& ModulationMode, const RFToneS& Tone, PinM& AWGPins, PinM& DIGPins);
      static  void GetDSPLoopbackPins (const PinML& RFPins, const RFModulationModeS& ModulationMode, const RFToneS& Tone, PinML& AWGPins, PinML& DIGPins);



      // autocal loadboard

      static RFAutoCalStatusS OpenAutoCalLoadBoard (BoolS printFileInfo = true);

      static RFAutoCalTypeS GetAutoCalLoadBoardType ();

      static void ConnectAutoCalLoadBoard (const PinML& Pins, const RFAutoCalConnectModeS& Mode);

      static void ConnectAutoCalLoadBoard (const PinML& Pins1, const PinML& Pins2, const RFAutoCalConnectModeS& Mode);

      static void SetAutoCalLoadBoardNoiseSource (const RFNoiseSourceS& Noise);

// added for new autocal loadboard


      static void SetAutoCalLoadBoardExternalSourceOn ();

      static void SetAutoCalLoadBoardExternalSourceOff ();

      static RFExternalSourceS GetAutoCalLoadBoardExternalSource ();

      static void SetAutoCalLoadBoardExternalSource(const FloatM& Level, const FloatM& Frequency);

      static void SetAutoCalLoadBoardExternalSource(const FloatM1D& Level, const FloatM1D& Frequency);


      static void MeasureAutoCalLoadBoardPower (const PinM& Pin, const FloatM& Level, const FloatM& Frequency, FloatM& Data, const FloatM& SimData);

      static void MeasureAutoCalLoadBoardPower (const PinML& Pins, const FloatM1D& Level, const FloatM1D& Frequency, FloatM1D& Data, const FloatM1D& SimData);
      
      static void MeasureAutoCalLoadBoardPower (const PinM& Pin, const FloatM& Level, const FloatM& Frequency, const IntS& Averages, const FloatS& Aperture, const FloatS& DutyCycle, FloatM& Data, const FloatM& SimData);

      static void MeasureAutoCalLoadBoardPower (const PinML& Pins, const FloatM1D& Level, const FloatM1D& Frequency, const IntS& Averages, const FloatS& Aperture, const FloatS& DutyCycle, FloatM1D& Data, const FloatM1D& SimData);

      static void ReadAutoCalLoadBoardFactors (const PinM& Pin, const RFAutoCalConnectModeS& Mode, const FloatM& Frequency, FloatM1D& Result, const FloatM1D& SimData);

      static void ReadAutoCalLoadBoardFactors (const PinML& Pins, const RFAutoCalConnectModeS& Mode, const FloatM1D& Frequency, FloatM2D& Result, const FloatM2D& SimData);

      static void ReadAutoCalLoadBoardFactors (const PinM& Pin1, const PinM& Pin2, const RFAutoCalConnectModeS& Mode, const FloatM& Frequency, FloatM1D& Result, const FloatM1D& SimData);

      static void ReadAutoCalLoadBoardFactors (const PinML& Pins1, const PinML& Pins2, const RFAutoCalConnectModeS& Mode, const FloatM1D& Frequency, FloatM2D& Result, const FloatM2D& SimData);
      static void ReadAutoCalLoadBoardFactors (const PinM& Pins1, const RFAutoCalConnectModeS& Mode, const FloatM& FrequencyStart, const FloatM& FrequencyStop, FloatM1D& Result, const FloatM1D& SimData);
      static void ReadAutoCalLoadBoardFactors (const PinML& Pins1, const RFAutoCalConnectModeS& Mode, const FloatM1D& FrequencyStart, const FloatM1D& FrequencyStop, FloatM2D& Result, const FloatM2D& SimData);
      static void ReadAutoCalLoadBoardFactors (const PinM& Pins1, const PinM& Pins2, const RFAutoCalConnectModeS& Mode, const FloatM& FrequencyStart, const FloatM& FrequencyStop, FloatM1D& Result, const FloatM1D& SimData);
      static void ReadAutoCalLoadBoardFactors (const PinML& Pins1, const PinML& Pins2, const RFAutoCalConnectModeS& Mode, const FloatM1D& FrequencyStart, const FloatM1D& FrequencyStop, FloatM2D& Result, const FloatM2D& SimData);

      static RFAutoCalConnectModeM1D GetAutoCalLoadBoardConnectionMode (const PinML& Pins);
      static RFAutoCalConnectModeM1D GetAutoCalLoadBoardConnectionMode (const PinML& Pins1, const PinML& Pins2);

      static StringS GetAutoCalLoadBoardSerial ();

      static UnsignedS1D GetAutoCalLoadBoardRelayTransitionCount();

      static RFAutoCalStatusS CloseAutoCalLoadBoard (BoolS printFileInfo = true);


      static void ZeroAutoCalLoadBoardPowerMeters ();      
            


	  static void ReadCalFactorsRF (const PinM& Pin, FloatM& Result);
	  

	  
	  static void ReadCalFactorsRF (const PinM& Pin, const FloatM& Frequency, FloatM& Result); 

	  static void ReadCalFactorsNoise (const PinM& Pin, const RFNoiseCalFactorTypeS& NoiseCalFactorType, const FloatS& Frequency, FloatM& Result);

	  static void ReadCalFactors1PortVector (const PinM& Pin, const FloatS& Frequency, FloatM1D& Result);



	  static void ReadCalFactors1PortSwept (const PinM& Pin, const FloatS& Frequency, FloatM1D& Result);

    	 static void ReadCalFactors1PortSwept (const PinM& Pin, FloatM1D& Result);


	  static void ReadCalFactorsIF (const PinM& Pin, FloatM1D& Result);

		static void ReadCalFactorsIF (const PinM& Pin, const FloatM& Frequency, FloatM& Result);
		static void ReadCalFactorsIF (const PinM& Pin, const FloatM1D& Frequencies, FloatM1D& Result);


		static void ReadCalFactorsIF (const PinM& Pin, const FloatM& Frequency, const FloatM& Bandwidth, FloatM& Result);
		static void ReadCalFactorsIF (const PinM& Pin, const FloatM1D& Frequencies, const FloatM1D& Bandwidths, FloatM1D& Result);

	  static void ReadCalFactors2PortVector (const PinM& Pin1, const PinM& Pin2, const FloatS& Frequency, FloatM1D& Result);

	  static void ReadCalFactors2PortSwept (const PinM& Pin1, const PinM& Pin2, const FloatS& Frequency, FloatM1D& Result);
	  
      static void ReadCalFactors2PortSwept (const PinM& Pin1, const PinM& Pin2, FloatM1D& Result);


	  static void SetPhaseNoiseOptimization (const PinML& Pin, const RFPhaseNoiseOptimizationModeS& Mode);
	  static void SetPhaseNoiseOptimization (const PinML& Pin, const RFPhaseNoiseOptimizationModeM1D& Mode);

	  static RFPhaseNoiseOptimizationModeM GetPhaseNoiseOptimization (const PinM& Pin);
	  static RFPhaseNoiseOptimizationModeM1D GetPhaseNoiseOptimization (const PinML& Pin);
     





      // constraints
      //static void GetConstraints (const PinML& Pins pins, RF_CONSTR constraint, IntS1D& maxConstraint, IntS1D& minConstraint);
      //static void GetConstraints (const PinML& Pins pins, RF_CONSTR constraint, UnsignedS1D& maxConstraint, UnsignedS1D& minConstraint);
      //static void GetConstraints (const PinML& Pins pins, RF_CONSTR constraint, FloatS1D& maxConstraint, FloatS1D& minConstraint);



      static void AddCalFrequency(const StringS& FileName, const RFCalSetupModeS& Mode, const UnsignedS& Port1, const FloatS& Frequency );
      static void AddCalFrequency(const StringS& FileName, const RFCalSetupModeS& Mode, const UnsignedS& Port1, const UnsignedS& Port2, const FloatS& Frequency );
static void AddCalFrequency(const StringS& FileName, const RFCalSetupModeS& Mode, const UnsignedS& Port1, const UnsignedS& Port2, const FloatS& Frequency, const FloatS& Level );
static void DriverCommand(const StringS& command);





	static void SetUserCal (RFUserCal& data);




	static void ClearUserCal ();

	static void SetModulationCalMode(const RFModulationCalModeS& Mode);
	



	static void SetDigitizerLOFrequency(const PinML& Pin, const FloatM &Frequency);
	

	static void SetWidebandIQMode(const BoolS& mode); 
	

    static void GetWidebandIQMode(BoolS& mode); 




    static void SetAttenUser(const PinML& Pin, const FloatM& Attenuation);
    static void SetAttenUser(const PinML& Pin, const FloatM1D& Attenuation);
    

    static FloatM GetAttenUser(const PinM& Pin);
    static FloatM1D GetAttenUser(const PinML& Pins);

      UTL_RF()
      {
      }

      ~UTL_RF()
      {
      }



      friend class UTL_RFDIAG;
  };


  extern  UTL_RF RF;        /* Instantiated class for "RF.*" driver API calls */ 
}

#endif // _RF_H_
