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

/** @file
@brief Defines @ref RFAPIs "RF.*" driver API calls */
/** @defgroup RFAPIs RF

@ingroup Drivers
These commands are used for controlling all of the RF (radio frequency)
instruments.

@anchor RFsupport        
@par Supported Platforms and RF Instruments

There are RF APIs defined in the Unison language for use in the 
Diamond<sub>X</sub>, DxV and X-Series test systems. The following table gives
the supported hardware.

@starttable
  @startrow
     @header{ RF Instruments}
     @header{ @ref RF_DragonRF "DragonRF" }
     @header{ @ref RF_RF16 "XRF & RF16" }
     @header{ @ref RF_Nighthawk "Nighthawk" }
     @header{ @ref RF_Raven "Raven" }
     @header{ @ref RF_RedDragon "RedDragon" }
     @header{ @ref RF_HMM "HMM" }
  @endrow
  @startrow
   @cell{ Diamond<sub>X</sub> }
     @cell{ X }
     @emptycell
     @cell{ X }
     @cell{ X }
     @cell{ X }
     @emptycell
  @endrow
  @startrow
   @cell{ DxV }
     @emptycell
     @emptycell
     @emptycell
     @emptycell
     @emptycell
     @emptycell
  @endrow
  @startrow
  @cell{ X-Series }
     @cell{ X }
     @cell{ X }
     @emptycell
     @emptycell
     @cell{ X }
     @cell{ X }
  @endrow
@endtable
          
@par RF Programming
          
There is a series of APIs required for most usages of the RF instruments.
-# @ref UTL_RF::DefineSetup() "RF.DefineSetup()" - create a named named 
   setup and add each pin to it with the configuration for each pin. This is a one-time-only action.
-# @ref UTL_RF::ResolveSetup() "RF.ResolveSetup()" - tells the system 
   all pins have been added to the setup, so it will allocate the 
   instruments. This is a one-time-only action.
-# @ref UTL_RF::SelectSetup() "RF.SelectSetup()" - before running a test, choose the pre-defined setup to use.
-# Set up the RF source using APIs from @ref RF_SRC_SCALAR, @ref RF_SRC_NOISE, @ref RF_AWG, or @ref RF_SEQ.
-# @ref UTL_RF::DefineWaveform() "RF.DefineWaveform()" - define the source waveforms. This is a one-time-only action.
-# @ref UTL_RF::LoadWaveform() "RF.LoadWaveform()" - load source waveforms with waveform arrays. This is a one-time-only action.
-# @ref UTL_RF::SelectWaveform() "RF.SelectWaveform()" - choose the waveform to source from those source waveforms defined and loaded.          
-# Set the RF measurement type using APIs from @ref RF_MEAS_VECT, @ref RF_MEAS_HARM,
    @ref RF_MEAS_NOISE, or @ref RF_MEAS_USER (which then needs 
    @ref UTL_RF::SetDigitizer() "RF.SetDigitizer()").
-# If the measurement needs to be triggered, use
   @ref UTL_RF::ConnectTrigger() "RF.ConnectTrigger()".
-# @ref UTL_RF::Prepare() "RF.Prepare()" - set up the instruments.
-# Connect the other instruments to the SyncRef, for example, @ref UTL_DIGITAL::ConnectSyncRefTrigger() "DIGITAL.ConnectSyncRefTrigger()"
   or @ref UTL_SYSTEM::ConnectSyncRef() "SYS.ConnectSyncRef()".
-# @ref UTL_RF::StartMeasure() "RF.StartMeasure()" - start the source and start the measurement.
-# For triggered measurements, issue the trigger (one way is by using @ref UTL_SYSTEM::GenerateTrigger() "SYS.GenerateTrigger()").
-# @ref UTL_RF::Wait() "RF.Wait()" - wait for the measurement to complete.
-# Use @ref UTL_RF::ReadFrequencyDomain() "RF.ReadFrequencyDomain()", 
   @ref UTL_RF::ReadTimeDomain() "RF.ReadTimeDomain()", or 
   @ref UTL_RF::ReadPower() "RF.ReadPower()" as appropriate
    to read back the measurement.
*/
/** @defgroup RF_ENUMS RF API Support Enums
    @ingroup RFAPIs
    @defgroup RF_SETUPS RF Setups
    @ingroup RFAPIs
    @defgroup RF_TRIGGER Triggers
    @ingroup RFAPIs
    @defgroup RF_SRC RF Source
    @ingroup RFAPIs
        @defgroup RF_SRC_SCALAR RF Source Scalar
        @ingroup RF_SRC
        @defgroup RF_SRC_NOISE RF Source Noise
        @ingroup RF_SRC
        @defgroup RF_AWG RF Source Modulation
        @ingroup RF_SRC
        @defgroup RF_SEQ RF Source Modulation Sequences
        @ingroup RF_SRC
        @defgroup RF_MARKER Source Markers
        @ingroup RF_SRC
        @defgroup RF_SRC_GET RF Source Setting Retrieval
        @ingroup RF_SRC
    @defgroup RF_MEAS RF Measure
    @ingroup RFAPIs
        @defgroup RF_MEAS_SWEPT RF Measure Swept
        @ingroup RF_MEAS
        @defgroup RF_MEAS_VECT RF Measure Vector
        @ingroup RF_MEAS
        @defgroup RF_MEAS_HARM RF Measure Harmonic
        @ingroup RF_MEAS
        @defgroup RF_MEAS_NOISE RF Measure Noise
        @ingroup RF_MEAS
        @defgroup RF_MEAS_USER RF User Measure
        @ingroup RF_MEAS
        @defgroup RF_MEAS_GET RF Measure Setting Retrieval
        @ingroup RF_MEAS
    @defgroup RF_MISC RF Configuration Settings
    @ingroup RFAPIs
    @defgroup RF_CAL RF Calibration Support
    @ingroup RFAPIs
        @defgroup RF_USER_CAL RF User Calibration Support
        @ingroup RF_CAL
        @defgroup RF_S2P_USER_CAL S-Parameter User Calibration Support
        @ingroup RF_CAL
        @defgroup RF_CAL_LB RF Calibration Loadboard Support
        @ingroup RF_CAL
    */
          
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// NAMESPACE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
namespace UTL
{
/** @addtogroup RF_ENUMS
    @{
    */

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // ENUMERATIONS
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// initialize mode
	enum RF_INITIALIZE
	{
		RF_INITIALIZE_FULL,  	///< Full initialization
		RF_INITIALIZE_PARTIAL	///< Partial initialization

	};

	typedef EnumS<RF_INITIALIZE> RFInitializeS;


	// source/measure optimization
	enum RF_PERFORMANCE
	{
		RF_PERFORMANCE_HIGH_LINEARITY,  ///< High linearity, best for two tone and narrow bandwidth modulation standards. Signal chain is optimized for linearity.
		RF_PERFORMANCE_HIGH_SNR,        ///< High signal-to-noise ratio, best for wide bandwidth modulation standards. Signal chain is optimized for signal-to-noise ratio.
		RF_PERFORMANCE_ENHANCED_SNR,     ///< Enhanced signal-to-noise ratio, best for wide bandwidth modulation standards
		RF_PERFORMANCE_CONSTANT_VSWR = 4 ///< Constant VSWR mode, used to provide more consistent port output impedance over the level range of the instrument 
	};

	typedef EnumS<RF_PERFORMANCE> RFPerformanceS;


	// source/measure optimization
	enum RF_SOURCE_MODE
	{
        RF_SOURCE_NORMAL,               ///< Standard source mode, where source is allowed to blank during level/freq transitions to prevent overshoot.
		RF_SOURCE_UNINTERRUPTED         ///< Faster source mode to be used after the source is on frequency in maxLevel mode during servo for level changes only, where source is not allowed to blank during level transitions.
	};

	typedef EnumS<RF_SOURCE_MODE> RFSourceModeS;


	// capture synchronization
	enum RF_SYNC_MODE
	{
		RF_SYNC_MODE_SYNCHRONOUS,  ///< Use for coherent signals
		RF_SYNC_MODE_ASYNCHRONOUS  ///< Hanning window is applied to the capture data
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
      RF_HIGH_SIDE_LO,   ///< Use high side of LO for measurement calculations.
      RF_LOW_SIDE_LO     ///< Use low side of LO for measurement calculations.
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
    RF_AVERAGE_UTP,   ///< Average over number of UTPs
    RF_AVERAGE_POWER  ///< Average over number of samples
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
    RF_FFT,			///< Performs the equivalent of @ref UTL_MATH::FFT() "MATH.FFT()" on the data. If using down-conversion, it performs the equivalent of @ref UTL_MATH::ComplexFFT() "MATH.ComplexFFT()".
    RF_POWER_FFT,	///< Performs the equivalent of @ref UTL_MATH::PowerFFT() "MATH.PowerFFT()" on the data. If using down-conversion, it performs the equivalent of  @ref UTL_MATH::ComplexPowerFFT() "MATH.ComplexPowerFFT()".
    RF_LOG_DBC,		///< The same as #RF_LOG_DBM, but then makes all tones relative to the highest power tone, which is set to zero.
    RF_LOG_DBM		///< The same as #RF_POWER_FFT, then applies 10*MATH.Log(10*result)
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
		RF_HW_INTERPOLATION,    ///< hardware interpolation
		RF_SW_INTERPOLATION     ///< software interpolation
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
    RF_CONSTR_SOURCE_LEVEL,     ///< Source level (FloatS1D)
    RF_CONSTR_SOURCE_FREQUENCY, ///< Source frequency (FloatS1D)
    RF_CONSTR_MEASURE_LEVEL,    ///< Measure level (FloatS1D)
    RF_CONSTR_MEASURE_RESBW,    ///< Measure resolution bandwidth (FloatS1D)
    RF_CONSTR_IF_GAIN,          ///< IF signal gain range (FloatS1D)
    RF_CONSTR_LO_FREQUENCY,     ///< LO frequency (FloatS1D)
    RF_CONSTR_SAMPLES,          ///< Number of samples for the digitizer (UnsignedS1D)
    RF_CONSTR_SAMPLE_RATE,      ///< Digitizer sample rate (FloatS1D)
    RF_CONSTR_UTP_AVERAGES,     ///< Number of averages for the digitizer (UnsignedS1D)
    RF_CONSTR_TIMEOUT,          ///< Timeout value (FloatS1D)
    RFDIG_CONSTR_CARRIER,       ///< Digitizer carrier frequency (FloatS1D)
    RFDIG_CONSTR_LO_FREQUENCY,  ///< Digitizer LO frequency (FloatS1D)
    RFDIG_CONSTR_LPF_FREQUENCY, ///< Digitizer LPF frequency (FloatS1D)
    RF_CONSTR_NUM
  };

  // Modulation cal mode
  enum RF_MODULATION_CAL_MODE
  {
      RF_MODULATION_CAL_MODE_PER_FREQUENCY,   ///< Applies modulation analog gain and offset per frequency
      RF_MODULATION_CAL_MODE_STATIC           ///< Applies static modulation analog gain and offset. Digital gain applies per frequency
  };

  typedef EnumS<RF_MODULATION_CAL_MODE>  RFModulationCalModeS;
  
  //Source Level Range
  enum RF_SOURCE_LEVEL_RANGE
  {
    RF_LEVEL_RANGE_UPPER,
    RF_LEVEL_RANGE_LOWER
  };
  typedef EnumS<RF_SOURCE_LEVEL_RANGE> RFSourceLevelRangeType;

  /** @} */


  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // CLASS UTL_RF
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  /** @brief Class for @ref RFAPIs "RF.*" driver API calls */
  class UTL_RF
  {
    public:

      // setups
    /** @addtogroup RF_SETUPS
    @{
    */
      /**
      @par Synopsis

      <table border="0">
      <tr><td>void </td><td>RF.DefineSetup </td><td>(Setup, </td><td>Pins, </td><td></td><td>Mode);</td><td></td></tr>
      <tr><td>void </td><td>RF.DefineSetup </td><td>(Setup, </td><td>Pins, </td><td></td><td>Mode, </td><td>ResourceMode);</td></tr>
      <tr><td>void </td><td>RF.DefineSetup </td><td>(Setup, </td><td>Pins1, </td><td>Pins2, </td><td>Mode);</td><td></td></tr>
      <tr><td>void </td><td>RF.DefineSetup </td><td>(Setup, </td><td>Pins1, </td><td>Pins2, </td><td>Mode, </td><td>ResourceMode);</td></tr>
      </table><br>

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ StringS Setup }
           @cell{ I }
           @cell{ Setup name }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ PinML Pins1 }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ PinML Pins2 }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ @ref RFSetupModeS Mode }
           @cell{ I }
           @stackcell13{ #RF_SOURCE_CW, #RF_SOURCE_2TONE,
                         #RF_SOURCE_MOD, #RF_SOURCE_2TONE_MOD,
                         #RF_SOURCE_2TONE_CW_MOD, #RF_SOURCE_NOISE,
                         #RF_AWG_RESERVED, #RF_MEASURE, #RF_MEASURE_EXTENDED,
                         #RF_MEASURE_VECTOR, #RF_MEASURE_LOG_AMP,
                         #RF_DIG_RESERVED, #RF_MEASURE_SWEPT }
           @stackcell13{ X,X,X,X,X,X,X,X, ,X,X,X,X }
           @stackcell13{ X,X,X,X,X,X,X,X, ,X,X,X, }
           @stackcell13{ X, ,X, , , , ,X, , , , , }
           @stackcell13{ X,X,X,X,X,X,X,X, ,X,X,X,X }
           @stackcell13{ X,X,X,X,X,X,X,X, ,X,X,X,X }
           @stackcell13{ V,V,V,V,V,V,V,V,X,V,V,V,V }
        @endrow
        @startrow
           @cell{ @ref RFResourceModeS ResourceMode }
           @cell{ I }
           @stackcell9{ #RF_GEN_SPLIT, #RF_GEN_RESERVED, #RF_GEN_SPLIT_RESERVED, #RF_DIG_SAME_BOARD, #RF_GEN_SPLIT_VECTOR, #RF_DIG_DISTINCT_BOARD, #RF_EXTERNAL, #RF_GEN_SPLIT_EXTERNAL, #RF_GEN_PER_PORT / #RF_DEFAULT_MODE (default) }
           @stackcell9{ X,X,X,X,X,X, , ,X}
           @stackcell9{  ,X, ,X,X,X, , ,X}
           @stackcell9{  , , , , , , , ,X}
           @stackcell9{ X,X,X,X,X,X,X,X,X}
           @stackcell9{ X,X,X,X,X,X,X,X,X}
           @stackcell9{ V,V,V,V,V,V,V,V,V}
        @endrow
      @endtable

      @par Description

      In order to resolve the allocation of system resources like source
      generators, local oscillator, waveform generators and waveform
      digitizers, the user is required to define what it is called
      a setup. To create the setup this API should be called one or
      more times, passing the appropriate RF pins and a corresponding
      setup mode as listed above. After all pins have been defined,
      @ref ResolveSetup() should be called to complete the definition by
      resolving the allocation of resources, all based on the current
      hardware configuration. Many setups can be defined in one program
      and they should be done only once before execution. While in
      run mode, a setup should be first selected by calling @ref SelectSetup()
      before any other pin based API is called.

      If no previous definition for the same setup was made before,
      a new one will be created and the pin definition will be added
      to it. If the setup was previously resolved, it will be fully
      cleared before the pin is added. The setup mode is stored in
      a particular order to allow better resource allocation as described in ResolveSetup().
      
      @note The maximum number of RF-defined setups is 1024.

      When setup modes #RF_AWG_RESERVED and/or #RF_DIG_RESERVED
      are used, the corresponding resources, defined by their respective
      pins, will be excluded from the resolution after calling @ref ResolveSetup().
      For HMM, when not using #RF_MEASURE_EXTENDED, V indicates we go to the overlaid driver. This applies to all APIs listed below.


      All other source setups modes, except noise, will take into account
      the allocation of source generators. Modulation setup modes
      will take into account the allocation of waveform generators
      in addition to source generators. All other measure setup modes
      will take into account the allocation of waveform digitizers.
	  Vector and Swept measure setup modes will take into account the 
	  allocation of source generators in addition to waveform 
	  digitizers. 

      If #RF_GEN_SPLIT_RESERVED or #RF_GEN_RESERVED are used, the
      corresponding resources will be resolved the very same way for
      each subsequent setup with the same pin definition. In other
      words, if the same pin, with the same setup mode is defined
      in several subsequent setups, the same resource will be allocated
      for all of them, giving the notion of a resource locking.

      If #RF_GEN_SPLIT, #RF_GEN_SPLIT_RESERVED, or #RF_GEN_SPLIT_VECTOR are used, the corresponding
      generators will use what is called the split mode whenever necessary.
      The split mode allows each generator to source up to 4 ports
      at the same time. Internal digital step attenuators will be
      used to correct differences in level from port to port. Care must be 
      taken when using split mode and using different source values per site
      if sites get disabled, see @ref SplitModePerSite "Sourcing Per-Site Values in Split Mode".

      For #RF_MEASURE_VECTOR, use #RF_GEN_SPLIT_VECTOR for 2port vector measurements with one generator (per brick).
      It includes #RF_DIG_SAME_BOARD which is required for proper 2port vector measurements.

      If #RF_EXTERNAL or #RF_GEN_SPLIT_EXTERNAL are used, an external AWG will be used as a data source,
      and an external Digitizer for will be used for measurements.

      If using one RF port sourcing two sites in modulation mode, use Split mode;
      for example:
      
      @code
RF.DefineSetup ( RFSetup_Mod, SRC_RF_CH1, RF_SOURCE_MOD, RF_GEN_SPLIT );
      @endcode
            
      @note When performing noise figure measurements using Y-factor, the generators should be placed in #RF_GEN_SPLIT mode when the number
      of sites is greater than the number of source generators.
      

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Setup }
           @cell{ Setup name }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ Pin group consisting of RF pins. }
        @endrow
        @startrow
           @cell{ Mode }
           @cell{ Setup mode\, one of #RF_SETUP_MODE\, see below.}
        @endrow
        @startrow
           @cell{ ResourceMode }
           @cell{ Optional resource allocation mode:
                    - #RF_GEN_PER_PORT / #RF_DEFAULT_MODE - One generator is allocated for each RF port (default).
                    - #RF_GEN_SPLIT         - One generator is allocated up to 4 RF ports (all must be in the same brick)
                    - #RF_GEN_RESERVED      - Same as #RF_GEN_PER_PORT\, but it is the first one resolved in the setup. This is applicable when there are multiple DefineSetup() calls per setup.
                    - #RF_GEN_SPLIT_RESERVED - Same as #RF_GEN_SPLIT\, but it is the first one resolved in the setup. This is applicable when there are multiple DefineSetup() calls per setup.
                    - #RF_GEN_SPLIT_VECTOR   - For 2port vector measurements where one generator is used for all Ports (all must be on the same brick)
                    - #RF_DIG_SAME_BOARD    - When 2 digitizers are required\, they are guaranteed to be on the same Dig-HSB board and share the same clock.
                    - #RF_DIG_DISTINCT_BOARD - When 2 digitizers are required\, they are guaranteed to be on different Dig-HSB boards.
                    - #RF_EXTERNAL           - Utilize external AWG and external Digitizer for measurement.
                    - #RF_GEN_SPLIT_EXTERNAL - Utilize one RF generator and external AWG data source for upto 4 RF ports.
                  }
        @endrow
      @endtable

      The Mode setting defines whether the Setup will be a source setup
      (#RF_SETUP_SRC), a measure setup (#RF_SETUP_MSR), or both. Source
      and measure can be combined in the same Setup using multiple calls to
      DefineSetup in the same Setup name, but with different modes.
	  Modes #RF_MEASURE_VECTOR and #RF_MEASURE_SWEPT always set up 
	  both source and measure. 
                
      @starttable
        @startrow
           @header{ Mode Setting }
           @header{ Description }
           @header{ Setup Type }
        @endrow
        @startrow
           @cell{ #RF_SOURCE_CW }
           @cell{ 1 tone }
           @cell{ #RF_SETUP_SRC}
        @endrow
        @startrow
           @cell{ #RF_SOURCE_2TONE }
           @cell{ 2 tones }
           @cell{ #RF_SETUP_SRC}
        @endrow
        @startrow
           @cell{ #RF_SOURCE_MOD }
           @cell{ 1 modulated tone }
           @cell{ #RF_SETUP_SRC}
        @endrow
        @startrow
           @cell{ #RF_SOURCE_2TONE_MOD }
           @cell{ 2 modulated tones }
           @cell{ #RF_SETUP_SRC}
        @endrow
        @startrow
           @cell{ #RF_SOURCE_2TONE_CW_MOD }
           @cell{ 2 tones (1<sup>st</sup> tone is modulated) }
           @cell{ #RF_SETUP_SRC}
        @endrow
        @startrow
           @cell{ #RF_SOURCE_NOISE }
           @cell{ noise source }
           @cell{ #RF_SETUP_SRC}
        @endrow
        @startrow
           @cell{ #RF_AWG_RESERVED }
           @cell{ AWGs to be excluded }
           @cell{ Does not define a setup on its own\, must be combined 
                   with other setup definitions for the same setup name.}
        @endrow
        @startrow
           @cell{ #RF_MEASURE }
           @cell{ RF\, Wide Band\, or Noise measurement }
           @cell{ #RF_SETUP_MSR }
        @endrow
        @startrow
           @cell{ #RF_MEASURE_EXTENDED }
           @cell{ RF Extended Frequency Range}
           @cell{ #RF_SETUP_MSR }
        @endrow
        @startrow
           @cell{ #RF_MEASURE_VECTOR }
           @cell{ 1 or 2 port vector measurement }
           @cell{ #RF_SETUP_SRC and #RF_SETUP_MSR }
        @endrow
        @startrow
           @cell{ #RF_MEASURE_LOG_AMP }
           @cell{ Measure the Log Amplifier output. On DragonRF this uses 
                   the internal IR detector\, on RF16 it uses the OVI }
           @cell{ #RF_SETUP_MSR }
        @endrow
        @startrow
           @cell{ #RF_DIG_RESERVED }
           @cell{ DIGs to be excluded }
           @cell{ Does not define a setup on its own\, must be combined 
                   with other setup definitions for the same setup name. }
        @endrow
        @startrow
           @cell{ #RF_MEASURE_SWEPT }
           @cell{ 1 or 2 port swept S Parameter measurement }
           @cell{ #RF_SETUP_SRC and #RF_SETUP_MSR }
        @endrow
      @endtable

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

      - #ERR_INVALID_PARAMETER - An attempt is made to set
      a parameter to a value that is not valid for the specified pins.

      @par Examples

      @code
RF.DefineSetup ("MySetup", MySrcPins, RF_SOURCE_MOD);
RF.DefineSetup ("MySetup", MyMsrPins, RF_MEASURE);
RF.ResolveSetup("MySetup");
      @endcode

 @note When performing Vector Measurements the define statement used must include the source and measure in a single statement.
      
      @code
RF.DefineSetup ("MySetup", MySrcPins, MyMsrPins, RF_MEASURE_VECTOR);
RF.ResolveSetup("MySetup");      
      @endcode
      
      @par See Also

      - ResolveSetup() - Resolves all required resource allocations.
      - SelectSetup() - Selects the setup to be the current one.
      */
      static void DefineSetup (const StringS& Setup, const PinML& Pins1, const PinML& Pins2, const RFSetupModeS& SetupMode);

      /** See @ref DefineSetup() */
      static void DefineSetup (const StringS& Setup, const PinML& Pins1, const PinML& Pins2, const RFSetupModeS& SetupMode, const RFResourceModeS& ResourceMode);

      /** See @ref DefineSetup() */
      static void DefineSetup (const StringS& Setup, const PinML& Pins, const RFSetupModeS& SetupMode);

      /** See @ref DefineSetup() */
      static void DefineSetup (const StringS& Setup, const PinML& Pins, const RFSetupModeS& SetupMode, const RFResourceModeS& ResourceMode);
      /**
      @par Synopsis

      - RF.ResolveSetup (Setup);
      - RF.ResolveSetup (Setup, Map);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ StringS Setup }
           @cell{ I }
           @cell{ Setup name }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ StringS Map }
           @cell{ I }
           @cell{ Serialization Map }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
      @endtable

      @par Description

      Resolves the allocation of resources for all pins previously
      added to the setup using DefineSetup(). Resources to be resolved
      are source generators, local oscillator, waveform generators
      and waveform digitizers, available in several distinct configurations.
      Waveform generators and digitizers will have internal pin definitions
      corresponding to the RF pin in the setup. If the setup could
      not be resolved a fault will be generated.

      The process of resolving the setup starts by determining all
      waveform generators and waveform digitizers that the user reserved,
      therefore, cannot be used as part of the resource allocation.
      This happens when #RF_AWG_RESERVED and/or #RF_DIG_RESERVED
      setup modes are used.

      In the case of source pins, modulation setups take precedence
      over non-modulation ones, but the process is the same. In any
      configuration only up to two generators can be allocated to
      a particular port and when two generators are available, in
      any configuration, the one directly connected to the first distribution
      module on the brick, takes precedence over the other one. The
      same rule applies to two tone setups where the first tone will
      go to the generator directly connected to the first distribution module on the brick.

      In the case of measure setups, different port groups have different
      connection capabilities to the waveform digitizers. For example,
      when only one waveform digitizer board is present in the system,
      some ports can only be connected to a waveform digitizer in
      a single way (only able to connect to one of the two digitizer
      channels), while other ports can be connected in two different
      ways (able to connect to both digitizer channels). Depending
      on the port and the number of waveform digitizers we can have
      from one to six possible connections and the algorithm will
      try all possible combinations in order to resolve the setup.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Setup }
           @cell{ Setup name. }
        @endrow
        @startrow
           @cell{ Map }
           @cell{ Optional serialization map name (default is full parallel). }
        @endrow
      @endtable

      @par Context

      Only after at least one call to @ref DefineSetup().

      @par Errors

      - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid.

      @par Examples

      @code
RF.DefineSetup ("MySetup", MySrcPins, RF_SOURCE_MOD);
RF.DefineSetup ("MySetup", MyMsrPins, RF_MEASURE);
RF.ResolveSetup("MySetup");
      @endcode

      @par See Also

      - DefineSetup() - Creates new setup (if not created yet) and add the pins definition.
      - SelectSetup() - Selects the setup to be the current one.
      */
      static void ResolveSetup (const StringS& Setup);

      /** See @ref ResolveSetup() */
      static void ResolveSetup (const StringS& Setup, const StringS& Map);
      /**
      @par Synopsis

      - RF.SelectSetup (Setup);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ StringS Setup }
           @cell{ I }
           @cell{ Setup name }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
      @endtable

      @par Description

      Sets the named setup to be the current active setup. No action is taken to
      any previous settings. Subsequent calls must reference pins
      given to the setup during definition.

      A setup can be defined as a source setup, a measure setup, or 
      both. This definition comes from the setup mode passed in 
	  each call to DefineSetup(). In particular, any vector or swept 
	  setup is by definition a source and measure setup at the same 
	  time. 

      The system allows one source setup and one measure setup be 
      selected as current at any given time. When a source setup 
      is selected, the previous selection of a source setup is  
      replaced, but any previous measure setup selection is kept 
      selected as current, and vice-versa.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Setup }
           @cell{ Setup name. }
        @endrow
      @endtable

      @par Context

      Setup has to be previously defined by @ref DefineSetup() call(s) and resolved by @ref ResolveSetup().

      @par Errors

      - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid.

      @par Examples

      @code
RF.DefineSetup ("MySetup", MySrcPins, RF_SOURCE_MOD);
RF.DefineSetup ("MySetup", MyMsrPins, RF_MEASURE);
RF.ResolveSetup("MySetup");
// . . .
RF.SelectSetup ("MySetup");
      @endcode

      @par See Also

      - DefineSetup() - Creates new setup (if not created yet) and add the pins definition.
      - ResolveSetup() - Resolves all required resource allocations.
      */
      static void SelectSetup (const StringS& Setup);
      /**
      @par Synopsis

      - RF.DeleteSetup (Setup);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ StringS Setup }
           @cell{ I }
           @cell{ Setup name }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
      @endtable

      @par Description

      Deletes the given setup.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Setup }
           @cell{ Setup name. }
        @endrow
      @endtable

      @par Context

      A setup has to be previously defined with DefineSetup().

      @par Errors

      - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid.

      @par Examples

      @code
RF.DeleteSetup ("MySetup");
      @endcode

      @par See Also

      - DefineSetup() - Creates new setup (if not created yet) and add the pins definition.
      */
      static void DeleteSetup (const StringS& Setup);
      /**
      @par Synopsis

      - Mode = RF.GetSetupMode (Pins);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @header{ Return }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ @ref RFSetupModeS }
           @cell{ O }
           @stackcell12{ #RF_SOURCE_CW, #RF_SOURCE_2TONE,
                         #RF_SOURCE_MOD, #RF_SOURCE_2TONE_MOD,
                         #RF_SOURCE_2TONE_CW_MOD, #RF_SOURCE_NOISE,
                         #RF_AWG_RESERVED, #RF_MEASURE, #RF_MEASURE_EXTENDED, #RF_MEASURE_VECTOR,
                         #RF_DIG_RESERVED, #RF_MEASURE_SWEPT }
           @stackcell12{ X,X,X,X,X,X,X,X, , X,X,X }
           @stackcell12{ X,X,X,X,X,X,X,X, , X,X, }
           @stackcell12{ X, ,X, , , , ,X, , , , }
           @stackcell12{ X,X,X,X,X,X,X,X, , X,X,X }
           @stackcell12{ X,X,X,X,X,X,X,X, , X,X,X }
           @stackcell12{ V,V,V,V,V,V,V,V,X, V,V,V }
        @endrow
      @endtable

      @par Description

      Returns the setup mode for the specified pins in the current setup.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ Pin group consisting of RF pins. }
        @endrow
        @startrow
           @cell{ Return }
           @cell{ Setup mode:
                     - #RF_SOURCE_CW - 1 tone
                     - #RF_SOURCE_2TONE - 2 tones
                     - #RF_SOURCE_MOD - 1 modulated tone
                     - #RF_SOURCE_2TONE_MOD - 2 modulated tones
                     - #RF_SOURCE_2TONE_CW_MOD - 2 tones (1<sup>st</sup> tone is modulated)
                     - #RF_SOURCE_NOISE - noise source
                     - #RF_AWG_RESERVED - AWGs to be excluded
                     - #RF_MEASURE - RF\, Wide Band\, or Noise measurement
                     - #RF_MEASURE_EXTENDED - RF Extended Frequency Range
                     - #RF_MEASURE_VECTOR - 1 or 2 port vector measurement
                     - #RF_DIG_RESERVED - DIGs to be excluded
                     - #RF_MEASURE_SWEPT - 1 or 2 port swept measurement }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      @par Examples

      @code
RF.DefineSetup ("MySetup", MySrcPins, RF_SOURCE_CW);
RF.ResolveSetup("MySetup");
// . . .
RF.SelectSetup("MySetup");
RFSetupModeS SetupMode = RF.GetSetupMode(MySrcPins);
      @endcode

      @par See Also

      - DefineSetup() - Creates new setup (if not created yet) and add the pins definition.
      - SelectSetup() - Selects the setup to be the current one.
      */
      static RFSetupModeS GetSetupMode(const PinML& Pins);
      /**
      @par Synopsis

      - Mode = RF.GetResourceMode (Pins);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @header{ Return }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ @ref RFResourceModeS }
           @cell{ O }
           @stackcell6{ #RF_GEN_SPLIT, #RF_GEN_RESERVED, #RF_GEN_SPLIT_RESERVED, #RF_GEN_SPLIT_VECTOR, #RF_DIG_SAME_BOARD, #RF_DEFAULT_MODE (default) }
           @stackcell6{ X,X,X,X,X,X}
           @stackcell6{ X,X,X,X,X,X}
           @emptycell
           @stackcell6{ X,X,X,X,X,X}
           @stackcell6{ X,X,X,X,X,X}
           @stackcell6{ V,V,V,V,V,V}
        @endrow
      @endtable

      @par Description

      Returns the resource allocation mode selected in the current setup..

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ Pin group consisting of RF pins. }
        @endrow
        @startrow
           @cell{ Return }
           @cell{ Generator allocation mode:
                  - #RF_GEN_SPLIT - one generator sourcing multiple ports.
                  - #RF_GEN_RESERVED - one generator per port in locked mode.
                  - #RF_GEN_SPLIT_RESERVED - one generator sourcing multiple ports in locked mode.
                  - #RF_GEN_SPLIT_VECTOR  - one generator sourcing multiple ports for 2-port vector measurement.
                  - #RF_DIG_SAME_BOARD - force to measure on same dig board.
                  - #RF_DEFAULT_MODE - one generator per port when source setup or no dig restriction when measure setup (default). }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      @par Examples

      @code
RF.DefineSetup ("MySetup", MySrcPins, RF_SOURCE_CW);
RF.ResolveSetup("MySetup");
// . . .
RF.SelectSetup("MySetup");
RFResourceModeS ResourceMode = RF.GetResourceMode(MySrcPins);
      @endcode

      @par See Also

      - DefineSetup() - Creates new setup (if not created yet) and add the pins definition.
      - SelectSetup() - Selects the setup to be the current one.
      */
      static RFResourceModeS GetResourceMode(const PinML& Pins);
      /**
      @par Synopsis

      - Setup = RF.GetCurrentSetup (SetupType);
      - Setup = RF.GetCurrentSetup ();

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ @ref RFSetupTypeS SetupType }
           @cell{ I }
           @stackcell2{ #RF_SETUP_SRC, #RF_SETUP_MSR }
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @emptycell
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ V,X}
        @endrow
        @startrow
           @header{ Return }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ StringS }
           @cell{ O }
           @cell{ Current setup name }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
      @endtable

      @par Description

      Returns the current setup name for the specified SetupType.
                   
      If the optional SetupType is omitted, then
      - if only a measure setup is active, the measure setup name is returned
      - if only a source setup is active, the source setup name is returned
      - if both a source and measure setup are active, and they have the same name, that setup name is returned
      - if both a source and measure setup are active, and they have the different names, both setup names are returned comma-separated

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ SetupType }
           @cell{ Optional Setup type:
                  - #RF_SETUP_SRC - source setup.
                  - #RF_SETUP_MSR - measure setup.}
        @endrow
        @startrow
           @cell{ Return }
           @cell{ Current setup name }
        @endrow
      @endtable

      @par Context

      No context dependent.

      @par Errors

      None.

      @par Examples

      @code
RF.DefineSetup ("MySetup", MySrcPins, RF_SOURCE_CW);
RF.ResolveSetup("MySetup");
// . . .
RF.SelectSetup("MySetup");
StringS Setup = RF.GetCurrentSetup(RF_SETUP_SRC);
      @endcode

      @par See Also

      - DefineSetup() - Creates new setup (if not created yet) and add the pins definition.
      - SelectSetup() - Selects the setup to be the current one.
      */
			static StringS GetCurrentSetup();
      /** See @ref GetCurrentSetup() */
      static StringS GetCurrentSetup(const RFSetupTypeS& SetupType);
      /**
      @par Synopsis

      - Setup = RF.GetCurrentSetupID (SetupType);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ @ref RFSetupTypeS SetupType }
           @cell{ I }
           @stackcell2{ #RF_SETUP_SRC, #RF_SETUP_MSR }
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @emptycell
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ V,X}
        @endrow
        @startrow
           @header{ Return }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ IntS }
           @cell{ O }
           @cell{ Current setup ID number }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
      @endtable

      @par Description

      Returns the current setup ID number. This allows a user to collect
      and apply user calibration factors on a per-setup basis.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ SetupType }
           @cell{ Setup type:
                  - #RF_SETUP_SRC - source setup.
                  - #RF_SETUP_MSR - measure setup.}
        @endrow
        @startrow
           @cell{ Return }
           @cell{ Current setup ID number }
        @endrow
      @endtable

      @par Context

      No context dependent.

      @par Errors

      - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid.

      @par Examples

      @code
RF.DefineSetup ("MySetup", MySrcPins, RF_SOURCE_CW);
RF.ResolveSetup("MySetup");
// . . .
RF.SelectSetup("MySetup");
IntS SetupNum = RF.GetCurrentSetupID(RF_SETUP_SRC);
      @endcode

      @par See Also

      - DefineSetup() - Creates new setup (if not created yet) and add the pins definition.
      - SelectSetup() - Selects the setup to be the current one.
      */
      static IntS GetCurrentSetupID(const RFSetupTypeS& SetupType);
      /**
      @par Synopsis

      - Setups = RF.GetSetups ();

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @header{ Return }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ StringS1D }
           @cell{ O }
           @cell{ List of setups }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
      @endtable

      @par Description

      Returns a list with all defined setups.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Return }
           @cell{ List of all defined setups. }
        @endrow
      @endtable

      @par Context

      No context dependent.

      @par Errors

      None.

      @par Examples

      @code
RF.DefineSetup ("MySetup1", MySrcPins, RF_SOURCE_CW);
RF.ResolveSetup("MySetup1");
RF.DefineSetup ("MySetup2", MyMsrPins, RF_MEASURE);
RF.ResolveSetup("MySetup2");
// . . .
StringS1D Setups = RF.GetSetups();
      @endcode

      @par See Also

      - DefineSetup() - Creates new setup (if not created yet) and add the pins definition.
      */
      static StringS1D GetSetups();
      /** @} */

      /** @addtogroup RF_SRC_SCALAR
        @{
        */
      // source
      /**
      @par Synopsis

      - RF.SetSource (Pins, Level, Frequency, Performance = RF_PERFORMANCE_HIGH_LINEARITY);
      - RF.SetSource (Pins, Level, Frequency, Performance, MaxLevel);
      - RF.SetSource (Pins, Level1, Frequency1, Level2, Frequency2, Performance = RF_PERFORMANCE_HIGH_LINEARITY);
      - RF.SetSource (Pins, Level1, Frequency1, Level2, Frequency2, Performance, MaxLevel);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ FloatM1D Level1 }
           @cell{ I }
           @cell{ Power levels in dBm }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ FloatM1D Frequency1 }
           @cell{ I }
           @cell{ Frequencies in Hz }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ FloatM1D Level2 }
           @cell{ I }
           @cell{ Power levels in dBm }
           @cell{ X }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ FloatM1D Frequency2 }
           @cell{ I }
           @cell{ Frequencies in Hz }
           @cell{ X }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ @ref RFPerformanceS Performance }
           @cell{ I }
           @stackcell4{ #RF_PERFORMANCE_HIGH_LINEARITY, #RF_PERFORMANCE_HIGH_SNR, #RF_PERFORMANCE_ENHANCED_SNR, #RF_PERFORMANCE_CONSTANT_VSWR }
           @stackcell4{ X,X,X, }
           @stackcell4{ X,X, , }
           @stackcell4{ X,X, , }
           @stackcell4{ X,X,X,X}
           @stackcell4{ X,X, , }
           @stackcell4{ V,V, , }
        @endrow
        @startrow
           @cell{ FloatS MaxLevel }
           @cell{ I }
           @cell{ Maximum level for better linearity }
           @cell{ X }
	   @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
     @endtable

      @par Description

      Sets the power levels and frequencies of the signal generators
      allocated to the given pins. It also establishes all applicable
      connections. The noise source will be disconnected if applicable.
      The given levels will be presented to the DUT at the calibration
      plane. The second version should be used for 2 tone setting.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ Pin group consisting of RF pins. }
        @endrow
        @startrow
           @cell{ Level }
           @cell{ Power level the user wants to see at the calibration plane in dBm. }
        @endrow
        @startrow
           @cell{ Frequency }
           @cell{ Frequency setting for the generator in Hz. }
        @endrow
        @startrow
           @cell{ Performance }
           @cell{ Optional\, one of #RF_PERFORMANCE :
                    - #RF_PERFORMANCE_HIGH_LINEARITY - (default) High linearity\, best for two tone and narrow bandwidth modulation standards. Signal chain is optimized for Linearity.
                    - #RF_PERFORMANCE_HIGH_SNR - High signal-to-noise ratio\, best for wide bandwidth modulation standards. Signal chain is optimized for signal-to-noise ratio.
                    - #RF_PERFORMANCE_ENHANCED_SNR - Enhanced signal-to-noise ratio\, best for wide bandwidth modulation standards
                    - #RF_PERFORMANCE_CONSTANT_VSWR - Used to provide more consistent port output impedance over the level range of the instrument}
        @endrow
        @startrow
           @cell{ MaxLevel }
           @cell{ MaxLevel should be set to the maximum possible source power that could be used during the servo loop. 
                  MaxLevel will lock the source on a single path and generator setting, as determined by the maximum anticipated source power level during device servo testing.  
                  The intent of MaxLevel mode is to achieve the best differential linearity as the servo converges on the required input power level.  
                  MaxLevel shouldn't change during the servo loop, as the Level argument defines the actual source port power, which is achieved by adjusting internal port attenuation. 
                  Note: setting MaxLevel too high (for example 6dB above max required level to reach desired servo output power) can lead to non-optimized EVM performance.}
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to
      set a parameter to a value that is outside of the range for the specified pins.

      @anchor SplitModePerSite
      @par DragonRF Split Mode with Per-Site Values
      
      When using DefineSetup() ResourceMode #RF_GEN_SPLIT,
      #RF_GEN_SPLIT_RESERVED, or #RF_GEN_SPLIT_VECTOR care must be taken when sourcing different
      values per site. The driver uses the set of values from all sites
      to determine the setting value for the one source and the
      attenuator value for each port. If sites get disabled, the driver
      may use different settings, which may cause inconsistent or
      erroneous results from run to run. To get consistent settings, the
      multisite set of values must be defined for all loaded sites when
      passed to SetSource(). The SitesContext can be used for this
      purpose.

      For example,
      @code
//losses
FloatM pinAtDut(-20dBm), cableLossH2_F2, level;

{
    SitesContext (LOADED_SITES_TYPE);   
    cableLossH2_F2  = cableLossCorrs[idxH2][idxF2]    + DUTbrdLossANT.GetValue().GetFloatM();
    level= pinAtDut + cableLossH2_F2;
}
// . . .      

RF.SetSource (MySrcPins, level, 2.4GHz);      
      @endcode

      @par Examples

      @code
RF.DefineSetup ("MySetup", MySrcPins, RF_SOURCE_CW);
RF.ResolveSetup("MySetup");
// . . .
RF.SelectSetup("MySetup");
RF.SetSource (MySrcPins, -10.0dBm, 2.4GHz);
      @endcode

      @par See Also

      - GetSourceLevel() - Returns the source power in dBm.
      - GetSourceFrequency() - Returns the source frequency in Hz.
      */
			static void SetSource (const PinML& Pins, const FloatM& Level, const FloatM& Frequency, const RFPerformanceS& Performance = RF_PERFORMANCE_HIGH_LINEARITY);

			/** See @ref SetSource() */
			static void SetSource (const PinML& Pins, const FloatM& Level, const FloatM& Frequency, const RFPerformanceS& Performance, const FloatS& MaxLevel);
			/** See @ref SetSource() */
			static void SetSource (const PinML& Pins, const FloatM& Level, const FloatM& Frequency, const RFPerformanceS& Performance, const FloatS& MaxLevel, const RFSourceModeS& SourceLevelMode);

			/** See @ref SetSource() */
			static void SetSource (const PinML& Pins, const FloatM1D& Level, const FloatM1D& Frequency, const RFPerformanceS& Performance = RF_PERFORMANCE_HIGH_LINEARITY);

			/** See @ref SetSource() */
			static void SetSource (const PinML& Pins, const FloatM1D& Level, const FloatM1D& Frequency, const RFPerformanceS& Performance, const FloatS& MaxLevel);
			/** See @ref SetSource() */
			static void SetSource (const PinML& Pins, const FloatM1D& Level, const FloatM1D& Frequency, const RFPerformanceS& Performance, const FloatS& MaxLevel, const RFSourceModeS& SourceLevelMode);
			
			/** See @ref SetSource() */
			static void SetSource (const PinML& Pins, const FloatM1D& Level, const FloatM& Frequency, const RFPerformanceS& Performance, const FloatS& MaxLevel);
			/** See @ref SetSource() */
			static void SetSource (const PinML& Pins, const FloatM1D& Level, const FloatM& Frequency, const RFPerformanceS& Performance, const FloatS& MaxLevel, const RFSourceModeS& SourceLevelMode);

			/** See @ref SetSource() */
      static void SetSource (const PinML& Pins, const FloatM& Level1, const FloatM& Frequency1, const FloatM& Level2, const FloatM& Frequency2, const RFPerformanceS& Performance = RF_PERFORMANCE_HIGH_LINEARITY);

      /** See @ref SetSource() */
      static void SetSource (const PinML& Pins, const FloatM& Level1, const FloatM& Frequency1, const FloatM& Level2, const FloatM& Frequency2, const RFPerformanceS& Performance, const FloatS& MaxLevel);
      /** See @ref SetSource() */
      static void SetSource (const PinML& Pins, const FloatM& Level1, const FloatM& Frequency1, const FloatM& Level2, const FloatM& Frequency2, const RFPerformanceS& Performance, const FloatS& MaxLevel, const RFSourceModeS& SourceLevelMode);

      /** See @ref SetSource() */
      static void SetSource (const PinML& Pins, const FloatM1D& Level1, const FloatM1D& Frequency1, const FloatM1D& Level2, const FloatM1D& Frequency2, const RFPerformanceS& Performance = RF_PERFORMANCE_HIGH_LINEARITY);

       /** See @ref SetSource() */
      static void SetSource (const PinML& Pins, const FloatM1D& Level1, const FloatM1D& Frequency1, const FloatM1D& Level2, const FloatM1D& Frequency2, const RFPerformanceS& Performance, const FloatS& MaxLevel);
       /** See @ref SetSource() */
      static void SetSource (const PinML& Pins, const FloatM1D& Level1, const FloatM1D& Frequency1, const FloatM1D& Level2, const FloatM1D& Frequency2, const RFPerformanceS& Performance, const FloatS& MaxLevel, const RFSourceModeS& SourceLevelMode);
  


         /** @} */

      /** @addtogroup RF_SRC_SCALAR
        @{
        */
      // source
      /**
      @par Synopsis

      - RF.SetSource (Pins, Frequency, Path, DSA1, DSA2, DSA3);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @emptycell
           @emptycell
           @cell{ X }
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ FloatM1D Frequency1 }
           @cell{ I }
           @cell{ Frequencies in Hz }
           @emptycell
           @emptycell
           @cell{ X }
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ @ref RFPathS Path }
           @cell{ I }
           @stackcell3{ #RF_THRU_THRU, #RF_THRU_GAIN, #RF_GAIN_GAIN }
           @emptycell
           @emptycell
           @stackcell3{ X,X,X}
           @emptycell
           @emptycell
           @emptycell
        @endrow            
        @startrow
           @cell{ FloatM DSA1 }
           @cell{ I }
           @cell{ setting 0 - 31dB }
           @emptycell
           @emptycell
           @cell{ X }
           @emptycell
           @emptycell
           @emptycell
        @endrow    
        @startrow
           @cell{ FloatM DSA2 }
           @cell{ I }
           @cell{ setting 0 - 31dB }
           @emptycell
           @emptycell
           @cell{ X }
           @emptycell
           @emptycell
           @emptycell
        @endrow  
        @startrow
           @cell{ FloatM DSA3 }
           @cell{ I }
           @cell{ setting 0 - 31dB }
           @emptycell
           @emptycell
           @cell{ X }
           @emptycell
           @emptycell
           @emptycell
        @endrow          
     @endtable

      @par Description

      Sets the DSAs and frequencies of the source
      allocated to the given pins. It also establishes all applicable
      connections. DSA settings are calibrated on 1dB steps so we need 
      to round to the closest 1dB. 

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ Pin group consisting of RF pins. }
        @endrow
        @startrow
           @cell{ Frequency }
           @cell{ Frequency setting for the generator in Hz. }
        @endrow
        @startrow
           @cell{ Path }
           @cell{ Path:
                     - #RF_THRU_THRU - 
                     - #RF_THRU_GAIN - 
                     - #RF_GAIN_GAIN - }
        @endrow
        @startrow
           @cell{ DSA 1 Settting }
           @cell{  0 - 31 dB }
        @endrow
        @startrow
           @cell{ DSA 2 Settting }
           @cell{  0 - 31 dB }
        @endrow            
        @startrow
           @cell{ DSA 3 Settting }
           @cell{  0 - 31 dB }
        @endrow            
            
      @endtable

      @par Context

      Pins have to be part of the current setup.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to
      set a parameter to a value that is outside of the range for the specified pins.

      @par Examples

      @code
RF.DefineSetup ("MySetup", MySrcPins, RF_SOURCE_CW);
RF.ResolveSetup("MySetup");
// . . .
RF.SelectSetup("MySetup");
RF.SetSource (MySrcPins, Freq, path, dsa1, dsa2, dsa3);
      @endcode

      @par See Also

      - GetSourceLevel() - Returns the source power in dBm.
      - GetSourceFrequency() - Returns the source frequency in Hz.
      */
          
static void SetSource (const PinML& Pins, const FloatM& Frequency, const RFPathS& Path, const FloatM& DSA1, const FloatM& DSA2, const FloatM& DSA3);
 /** See @ref SetSource(const PinML& Pins, const FloatM& Frequency, const RFPathS& Path, const FloatM& DSA1, const FloatM& DSA2, const FloatM& DSA3) "Nighthawk RF.SetSource()"*/
static void SetSource (const PinML& Pins, const FloatM1D& Frequency, const RFPathS& Path, const FloatM1D& DSA1, const FloatM1D& DSA2, const FloatM1D& DSA3);

      /**
      @par Synopsis

      - RF.SetSourceLevelOffset (Pins, LevelOffset);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ FloatM1D LevelOffset }
           @cell{ I }
           @cell{ Power level offset in dB }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
      @endtable

      @par Description

      Sets the offsets that will be applied to the source power levels
      to compensate for gain variations in loadboards. Loadboard losses
      should be entered as negative offsets; the source power levels
      are increased to compensate. Loadboard gains, such as amplifiers,
      should be entered as positive offsets, which are subtracted from
      the source level. It defaults to zero.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ Pin group consisting of RF pins. }
        @endrow
        @startrow
           @cell{ LevelOffset }
           @cell{ Power level offset the user wants to add to future source levels. }
        @endrow
      @endtable

      @note
        SetSourceLevelOffset() needs to be called <b>BEFORE</b> SetSource().

      @par Context

      Pins have to be part of the current setup.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to
      set a parameter to a value that is outside of the range for the specified pins.

      @par Examples

      @code
RF.DefineSetup ("MySetup", MySrcPins, RF_SOURCE_CW);
RF.ResolveSetup("MySetup");
// . . .
RF.SelectSetup("MySetup");
RF.SetSourceLevelOffset (MySrcPins, -2.5dB); // loadboard path loss of 2.5dB
RF.SetSource (MySrcPins, -10.0dBm, 2.4GHz); // -7.5dBm at port, -10dBm at DUT
      @endcode

      @par See Also

      - GetSourceLevelOffset() - Returns the source power level offset in dB
      */
      static void SetSourceLevelOffset (const PinML& Pins, const FloatM& LevelOffset);

      /** See @ref SetSourceLevelOffset() */
      static void SetSourceLevelOffset (const PinML& Pins, const FloatM1D& LevelOffset);
      /** @} */
      /** @addtogroup RF_SRC_NOISE
      @{
      */
      /**
      @par Synopsis

      - RF.SetNoiseSource (Pins, Mode);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ @ref RFNoiseSourceS Mode}
           @cell{ I }
           @stackcell2{ #RF_NOISE_ON, #RF_NOISE_OFF }
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @emptycell
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ V,V}
        @endrow
      @endtable

      @par Description

      Turns the noise source on or off for the given pins and establish
      all applicable connections when necessary. It also disconnects the source if applicable.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ Pin group consisting of RF pins. }
        @endrow
        @startrow
           @cell{ Noise }
           @cell{ Noise source mode:
                  - #RF_NOISE_ON
                  - #RF_NOISE_OFF }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current selected setup.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      - #ERR_INVALID_PARAMETER - An attempt is made to set
      a parameter to a value that is not valid for the specified pins.

      @par Examples

      @code
RF.DefineSetup ("MySetup", MySrcPins, RF_SOURCE_NOISE);
RF.ResolveSetup("MySetup");
// . . .
RF.SelectSetup("MySetup");
RF.SetSourceNoise (MySrcPins, 1GHz);
RF.SetNoiseSource (MySrcPins, RF_NOISE_ON);
      @endcode

      @par See Also

      - GetNoiseSource() - Returns the noise source on and off state.
      - SetSourceNoise() - Sets up the port to source noise
      */
      static void SetNoiseSource (const PinML& Pins, const RFNoiseSourceS& Mode);
      /**
      @par Synopsis

      - RF.SetSourceNoise (Pins, Frequency);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ FloatM1D Frequency }
           @cell{ I }
           @cell{ Frequency in Hz }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
      @endtable

      @par Description

      Sets up the port module to source noise, and turns off the noise
      source. The noise source is turned on using SetNoiseSource().

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ Pin group consisting of RF pins. }
        @endrow
        @startrow
           @cell{ Frequency }
           @cell{ Frequency in Hz. This frequency is used to select a calibrated
                   ENR value of the noise source. }
        @endrow
      @endtable
                
      @par Context

      Pins have to be part of the current setup.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to
      set a parameter to a value that is outside of the range for the specified pins.

      @par Examples

      @code
RF.DefineSetup ("MySetup", MySrcPins, RF_SOURCE_NOISE);
RF.ResolveSetup("MySetup");
// . . .
RF.SelectSetup("MySetup");
RF.SetSourceNoise (MySrcPins, 1GHz);
RF.SetNoiseSource (MySrcPins, RF_NOISE_ON);
      @endcode

      @par See Also

      - GetSourceNoiseFrequency() - Returns the source programmed frequency
      - SetNoiseSource()  - turn the noise source on or off
      */
			static void SetSourceNoise (const PinML& Pins, const FloatM& Frequency);
            /** See @ref SetSourceNoise() */
			static void SetSourceNoise (const PinML& Pins, const FloatM1D& Frequency);


      /**
      @par Synopsis

      - RF.SetSourceDutClk (Pins, Level, Frequency);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @emptycell
           @emptycell
           @cell{ X } 
           @emptycell
           @emptycell
           @emptycell
        @endrow        
        @startrow
           @cell{ FloatM1D Level }
           @cell{ I }
           @cell{ Power level in dBm  }
           @emptycell
           @emptycell
           @cell{ X } 
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ FloatM1D Frequency }
           @cell{ I }
           @cell{ Frequency in Hz }
           @emptycell
           @emptycell
           @cell{ X } 
           @emptycell
           @emptycell
           @emptycell
        @endrow
      @endtable

      @par Description
      
      Used to program the low-jitter clock. Reference any RFNH pin and
      it will program the low-jitter clock in the associated brick. 

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ Pin group consisting of RF pins. }
        @endrow
        @startrow
           @cell{ Level }
           @cell{ The power level in dBm  }
        @endrow            
        @startrow
           @cell{ Frequency }
           @cell{ Frequency in Hz. This frequency is used to select a calibrated
                   ENR value of the noise source. }
        @endrow
      @endtable
                
      @par Context

      

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to
      set a parameter to a value that is outside of the range for the specified pins.

      @par Examples

      @code
      RF.SetSourceDutClk(MySrcPin, 1.0dBm, 50MHz);
      @endcode

      @par See Also
      
	  - DisconnectDutClk() - disconnect the low-jitter clock
      - ConnectDutClk() - Connect the low-jitter clock 
      */      
      
            
static void  SetSourceDutClk (const PinML &Pin, const FloatM &Level, const FloatM &Frequency) ;
/** See @ref SetSourceDutClk() */
static void  SetSourceDutClk (const PinML &Pins, const FloatM1D &Level, const FloatM1D &Frequency); 

      /**
      @par Synopsis

      - RF.ConnectDutClk (Pins);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @emptycell
           @emptycell
           @cell{ X }
           @emptycell
           @emptycell
           @emptycell
        @endrow        
      @endtable

      @par Description
      
      Used to connect the low-jitter clock. Reference any RFNH
      pin and it will disconnect the low-jitter clock in the
      associated brick.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ Pin group consisting of RF pins. }
        @endrow
      @endtable
                
      @par Context      

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to
      set a parameter to a value that is outside of the range for the specified pins.

      @par Examples

      @code
      RF.ConnectDutClk(MySrcPin);
      @endcode

      @par See Also

	  - DisconnectDutClk() - disconnect the low-jitter clock
	  - SetSourceDutClk() - set up and connect the low-jitter clock
      */      
      
            
//static void  ConnectDutClk (const PinM &Pins) ;
static void  ConnectDutClk (const PinML &Pins); 

     
      /**
      @par Synopsis

      - RF.DisconnectDutClk (Pins);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @emptycell
           @emptycell
           @cell{ X }
           @emptycell
           @emptycell
           @emptycell
        @endrow        
      @endtable

      @par Description
      
      Used to disconnect the low-jitter clock. Reference any RFNH pin
      and it will disconnect the low-jitter clock in the associated
      brick. 

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ Pin group consisting of RF pins. }
        @endrow
      @endtable
                
      @par Context      

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to
      set a parameter to a value that is outside of the range for the specified pins.

      @par Examples

      @code
      RF.DisconnectDutClk(MySrcPin);
      @endcode

      @par See Also

	  - SetSourceDutClk() - set up and connect the low-jitter clock
      - ConnectDutClk() - Connect the low-jitter clock 
      */      
      
            
//static void  DisconnectDutClk (const PinM &Pins) ;
static void  DisconnectDutClk (const PinML &Pins); 
       
      
      
      /**
      @par Synopsis

      - SourceNoiseFrequency = RF.GetSourceNoiseFrequency (Pins);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @header{ Return }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ FloatM1D }
           @cell{ O }
           @cell{ Source noise frequency in Hz }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
      @endtable

      @par Description

      Returns the source noise frequency settings for the given pins.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ Pin group consisting of RF16 or DragonRF pins. }
        @endrow
        @startrow
           @cell{ Return }
           @cell{ Source noise frequency the user specified in Hz. }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      @par Examples

      @code
RF.DefineSetup ("MySetup", MySrcPins, RF_SOURCE_NOISE);
RF.ResolveSetup("MySetup");
// . . .
RF.SelectSetup("MySetup");
RF.SetSourceNoise (MySrcPins, 1GHz);
FloatM1D MySourceNoiseFreq = RF.GetSourceNoiseFrequency (MySrcPins);
      @endcode

      @par See Also

      - SetSourceNoise() - Sets the source noise frequency.
      */
      static FloatM GetSourceNoiseFrequency (const PinM& Pin);

      /** See @ref GetSourceNoiseFrequency() */
      static FloatM1D GetSourceNoiseFrequency (const PinML& Pins);
      /** @} */
      /** @addtogroup RF_MEAS 
      @{
      */
      /**
      @par Synopsis

      - void RF.EnableTimeDomainCalibration (Pins);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven       
           @stackheaderRedDragon       
           @stackheaderHMM       
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @emptycell
           @cell{ X }
        @endrow
      @endtable

      @par Description

      Enables frequency response calibration to be applied to the sampled data into memory through a FIR filter.
      
      When using Reddragon with WDSP, this function must be called before RF.Prepare() in order to build and utilize the filter. The filtering is performed during the measurement, so enabling it after the capture has no effect on the returned data.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ Pin group consisting of RF pins. }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current RF measure setup.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      @par Examples

      @code
RF.DefineSetup ("MySetup", MyMsrPins, RF_MEASURE);
RF.ResolveSetup("MySetup");
RF.SetMeasure(MyMsrPins, MyLevel, MyFrequency, MyBand);
RF.EnableTimeDomainCalibration (MyMsrPins);
RF.Prepare();
RF.StartMeasure(MyMsrPins);
FloatM1D data;
RF.ReadTimeDomain(MyMsrPins, RF_DATA_RAW, data, UTL_VOID);
      @endcode

      @par See Also
      - <i>DisableTimeDomainCalibration() - </i>Disable frequency response calibration through a FIR filter.
      - <i>ReadTimeDomain() - </i>Returns the acquired time domain data.
      */
      static void EnableTimeDomainCalibration (const PinML& Pins);
      /**
      @par Synopsis

      - void RF.DisableTimeDomainCalibration (Pins);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
      @endtable

      @par Description

      Disables frequency response calibration to be applied to the sampled data into memory through a FIR filter.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ Pin group consisting of RF pins. }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup and defined to use modulation.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      @par Examples

      @code
RF.DefineSetup ("MySetup", MyMsrPins, RF_MEASURE);
RF.ResolveSetup("MySetup");
RF.SetMeasure(MyMsrPins, MyLevel, MyFrequency, MyBand);
RF.DisableTimeDomainCalibration (MyMsrPins);
RF.Prepare();
RF.StartMeasure(MyMsrPins);
FloatM1D data;
RF.ReadTimeDomain(MyMsrPins, RF_DATA_RAW, data, UTL_VOID);
      @endcode

      @par See Also
      - <i>EnableTimeDomainCalibration() - </i>Enable frequency response calibration through a FIR filter.
      - <i>ReadTimeDomain() - </i>Returns the acquired time domain data.
      */
      static void DisableTimeDomainCalibration (const PinML& Pins);
      /** @} */
      /** @addtogroup RF_AWG
      @{
      */
      /**
      @par Synopsis

      - RF.EnableModulation (Pins);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
      @endtable

      @par Description

      Enables modulation on the signal generators allocated to the given pins.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ Pin group consisting of RF pins. }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup and defined to use modulation.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      @par Examples

      @code
RF.DefineSetup ("MySetup", MySrcPins, RF_SOURCE_MOD);
RF.ResolveSetup("MySetup");
// . . .
RF.SelectSetup("MySetup");
RF.EnableModulation (MySrcPins);
      @endcode

      @par See Also

      - DisableModulation() - Disables modulation for the sources connected to the given pins.
      - GetModulationState() - Returns the state of the modulation for the given pins.
      */
      static void EnableModulation (const PinML& Pins);
      /**
      @par Synopsis

      - RF.DisableModulation (Pins);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
      @endtable

      @par Description

      Disables modulation on the signal generators allocated to the given pins.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ Pin group consisting of RF pins.. }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup and defined to use modulation.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      @par Examples

      @code
RF.DefineSetup ("MySetup", MySrcPins, RF_SOURCE_MOD);
RF.ResolveSetup("MySetup");
// . . .
RF.SelectSetup("MySetup");
RF.EnableModulation (MySrcPins);
// . . .
RF.DisableModulation (MySrcPins);
      @endcode

      @par See Also

      - EnableModulation() - Enables modulation for the sources connected to the given pins.
      - GetModulationState() - Returns the state of the modulation for the given pins.
      */
      static void DisableModulation (const PinML& Pins);
      /** @} */
      /** @addtogroup RF_SRC_SCALAR
      @{
      */
      /**
      @par Synopsis

      - void RF.SendGeneratorCommand (Pins, Command, RF_SOURCE_INTERNAL);
      - void RF.SendGeneratorCommand (Pins, Command, Tone, RF_SOURCE_INTERNAL);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ StringS Command }
           @cell{ I }
           @cell{ Command string }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ @ref RFToneS Tone }
           @cell{ I }
           @stackcell2{ #RF_TONE_1, #RF_TONE_2 }
           @stackcell2{ X,X}
           @emptycell
           @emptycell
           @stackcell2{ X, }
           @stackcell2{ X,X}
           @stackcell2{ V,V}
        @endrow
        @startrow
           @cell{ @ref RFSourceTypeS SourceType }
           @cell{ I }
           @stackcell2{ #RF_SOURCE_INTERNAL, #RF_SOURCE_EXTERNAL }
           @stackcell2{ X,X}
           @emptycell
           @emptycell
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ V,V}
        @endrow
      @endtable

      @par Description

      Sends a command string to the signal generators allocated to the given pin.
     
      @warning
      This command is not supported for any production application usage. Use of this
      command makes the RF driver out-of-sync with the state of the generator
      hardware. Do not use this command for any reason without express support
      from Cohu Semiconductor Test Group engineering.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ Pin group consisting of RF pins. }
        @endrow
        @startrow
           @cell{ Command }
           @cell{ String command }
        @endrow
        @startrow
           @cell{ Tone }
           @cell{ Optional tone selection (source pin only):
                  - #RF_TONE_1 - single tone or 1<sup>st</sup> tone
                  when multi tone (default).
                  - #RF_TONE_2 - 2<sup>nd</sup> tone when multi tone. }
        @endrow
        @startrow
           @cell{ External }
           @cell{ If RF_SOURCE_EXTERNAL, send command directly to generator 
			   	  ignoring Pins and Tone; otherwise send command to generator(s)
				  associated with Pins and Tone.
				  (default is RF_SOURCE_INTERNAL) }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      - #ERR_INVALID_PARAMETER - An attempt is made to set
      a parameter to a value that is not valid for the specified pins.

      @par Examples

      @code
RF.DefineSetup ("MySetup", MySrcPins, RF_SOURCE_CW);
RF.ResolveSetup("MySetup");
// . . .
RF.SelectSetup("MySetup");
RF.SendGeneratorCommand (MySrcPins, "COMMAND");
      @endcode

      @par See Also

      - ReadGeneratorResponse() - Reads back the response from generators.
      */
      static void SendGeneratorCommand (const PinML& Pins, const StringS& Command, const RFSourceTypeS& External = RF_SOURCE_INTERNAL );

      /** See @ref SendGeneratorCommand() */
      static void SendGeneratorCommand (const PinML& Pins, const StringS& Command, const RFToneS& Tone, const RFSourceTypeS& External = RF_SOURCE_INTERNAL);
      /**
      @par Synopsis

      - Response = RF.ReadGeneratorResponse (Pins, RF_SOURCE_INTERNAL);
      - Response = RF.ReadGeneratorResponse (Pins, Tone, RF_SOURCE_INTERNAL);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ @ref RFToneS Tone }
           @cell{ I }
           @stackcell2{ #RF_TONE_1, #RF_TONE_2 }
           @stackcell2{ X,X}
           @emptycell
           @emptycell
           @stackcell2{ X, }
           @stackcell2{ X,X}
           @stackcell2{ V,V}
        @endrow
        @startrow
           @cell{ @ref RFSourceTypeS SoourceType }
           @cell{ I }
           @stackcell2{ #RF_SOURCE_INTERNAL, #RF_SOURCE_EXTERNAL }
           @stackcell2{ X,X}
           @emptycell
           @emptycell
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ V,V}
        @endrow
        @startrow
           @header{ Return }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ StringM1D }
           @cell{ O }
           @cell{ String response }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
      @endtable

      @par Description

      Returns a response string from signal generators allocated to the given pins.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ Pin group consisting of RF pins. }
        @endrow
        @startrow
           @cell{ Tone }
           @cell{ Optional tone selection (source pin only):
                  - #RF_TONE_1 - single tone or 1<sup>st</sup> tone
                  when multi tone (default).
                  - #RF_TONE_2 - 2<sup>nd</sup> tone when multi tone. }
        @endrow
        @startrow
           @cell{ External }
           @cell{ If RF_SOURCE_EXTERNAL, send command directly to generator 
			   	  ignoring Pins and Tone; otherwise send command to generator(s)
				  associated with Pins and Tone.
				  (default is RF_SOURCE_INTERNAL) }
        @endrow
        @startrow
           @cell{ Return }
           @cell{ String response from generator. }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      - #ERR_INVALID_PARAMETER - An attempt is made to set
      a parameter to a value that is not valid for the specified pins.

      @par Examples

      @code
RF.DefineSetup ("MySetup", MySrcPins, RF_SOURCE_CW);
RF.ResolveSetup("MySetup");
// . . .
RF.SelectSetup("MySetup");
RF.SendGeneratorCommand (MySrcPins, "COMMAND");
StringM1D MyResponse = RF.ReadGeneratorResponse (MySrcPins);
      @endcode

      @par See Also

      - SendGeneratorCommand() - Sends a string based command to generators.
      */
      static StringM ReadGeneratorResponse (const PinM& Pin, const RFSourceTypeS& External = RF_SOURCE_INTERNAL);

      /** See @ref ReadGeneratorResponse() */
      static StringM1D ReadGeneratorResponse (const PinML& Pins, const RFSourceTypeS& External = RF_SOURCE_INTERNAL);

      /** See @ref ReadGeneratorResponse() */
      static StringM ReadGeneratorResponse (const PinM& Pin, const RFToneS& Tone, const RFSourceTypeS& External = RF_SOURCE_INTERNAL);

      /** See @ref ReadGeneratorResponse() */
      static StringM1D ReadGeneratorResponse (const PinML& Pins, const RFToneS& Tone, const RFSourceTypeS& External = RF_SOURCE_INTERNAL);
      /** 
      @} */
      /** @addtogroup RF_SRC_GET
      @{
      */
      /**
      @par Synopsis

      - SourceLevel = RF.GetSourceLevel (Pins);
      - SourceLevel = RF.GetSourceLevel (Pins, Tone);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ @ref RFToneS Tone }
           @cell{ I }
           @stackcell2{ #RF_TONE_1, #RF_TONE_2 }
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @emptycell
           @stackcell2{ X, }
           @stackcell2{ X,X}
           @stackcell2{ V,V}
        @endrow
        @startrow
           @header{ Return }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ FloatM1D }
           @cell{ O }
           @cell{ Power levels in dBm }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
      @endtable

      @par Description

      Returns the source level for the given pins.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ Pin group consisting of RF pins. }
        @endrow
        @startrow
           @cell{ Tone }
           @cell{ Optional tone selection:
                  - #RF_TONE_1 - single
                  tone or 1<sup>st</sup> tone when multi tone (default).
                  - #RF_TONE_2 - 2<sup>nd</sup> tone when multi tone. }
        @endrow
        @startrow
           @cell{ Return }
           @cell{ Power level the user specified in dBm. }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      - #ERR_INVALID_PARAMETER - An attempt is made to set
      a parameter to a value that is not valid for the specified pins.

      @par Examples

      @code
RF.DefineSetup ("MySetup", MySrcPins, RF_SOURCE_CW);
RF.ResolveSetup("MySetup");
// . . .
RF.SelectSetup("MySetup");
RF.SetSource (MySrcPins, -10.0dBm, 2.4GHz);
FloatM1D MySourceLevel = RF.GetSourceLevel (MySrcPins);
      @endcode

      @par See Also

      - SetSource() - Sets the power level and frequency of the signal generators.
      */
      static FloatM GetSourceLevel (const PinM& Pin);

      /** See @ref GetSourceLevel() */
      static FloatM1D GetSourceLevel (const PinML& Pins);

      /** See @ref GetSourceLevel() */
      static FloatM GetSourceLevel (const PinM& Pin, const RFToneS& Tone);

      /** See @ref GetSourceLevel() */
      static FloatM1D GetSourceLevel (const PinML& Pins, const RFToneS& Tone);
      /**
      @par Synopsis

      - SourceFrequency = RF.GetSourceFrequency (Pins);
      - SourceFrequency = RF.GetSourceFrequency (Pins, Tone);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ @ref RFToneS Tone }
           @cell{ I }
           @stackcell2{ #RF_TONE_1, #RF_TONE_2 }
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @emptycell
           @stackcell2{ X, }
           @stackcell2{ X,X}
           @stackcell2{ V,V}
        @endrow
        @startrow
           @header{ Return }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ FloatM1D }
           @cell{ O }
           @cell{ Frequency setting in Hz }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
      @endtable

      @par Description

      Returns the source frequency for the given pins.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ Pin group consisting of RF pins. }
        @endrow
        @startrow
           @cell{ Tone }
           @cell{ Optional tone selection:
                  - #RF_TONE_1 - single
                  tone or 1<sup>st</sup> tone when multi tone (default).
                  - #RF_TONE_2 - 2<sup>nd</sup> tone when multi tone. }
        @endrow
        @startrow
           @cell{ Return }
           @cell{ Frequency the user specified in Hz. }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      - #ERR_INVALID_PARAMETER - An attempt is made to set
      a parameter to a value that is not valid for the specified pins.

      @par Examples

      @code
RF.DefineSetup ("MySetup", MySrcPins, RF_SOURCE_CW);
RF.ResolveSetup("MySetup");
// . . .
RF.SelectSetup("MySetup");
RF.SetSource (MySrcPins, -10.0dBm, 2.4GHz);
FloatM1D MySourceFrequency = RF.GetSourceFrequency (MySrcPins);
      @endcode

      @par See Also

      - SetSource() - Sets the power level and frequency of the signal generators
      */
      static FloatM GetSourceFrequency (const PinM& Pin);

      /** See @ref GetSourceFrequency() */
      static FloatM1D GetSourceFrequency (const PinML& Pins);

      /** See @ref GetSourceFrequency() */
      static FloatM GetSourceFrequency (const PinM& Pin, const RFToneS& Tone);

      /** See @ref GetSourceFrequency() */
      static FloatM1D GetSourceFrequency (const PinML& Pins, const RFToneS& Tone);
      /**
      @par Synopsis

      - SourceLevelOffset = RF.GetSourceLevelOffset (Pins);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @header{ Return }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ FloatM1D }
           @cell{ O }
           @cell{ Power level offset in dB }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
      @endtable

      @par Description

      Returns the source power level offset for the given pins.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ Pin group consisting of RF pins. }
        @endrow
        @startrow
           @cell{ Return }
           @cell{ Power level offset the user specified in dB. }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      @par Examples

      @code
RF.DefineSetup ("MySetup", MySrcPins, RF_SOURCE_CW);
RF.ResolveSetup("MySetup");
// . . .
RF.SelectSetup("MySetup");
RF.SetSourceLevelOffset (MySrcPins, 0.72dB);
RF.SetSource (MySrcPins, -10.0dBm, 2.4GHz);
FloatM1D MySourceLevelOffset = RF.GetSourceLevelOffset (MySrcPins);
      @endcode

      @par See Also

      - SetSourceLevelOffset() - Sets the power level offset added to source levels.
      */
      static FloatM GetSourceLevelOffset (const PinM& Pin);

      /** See @ref GetSourceLevelOffset() */
      static FloatM1D GetSourceLevelOffset (const PinML& Pins);
      
            /**
      @par Synopsis

      - SourceLevelRangeMax = RF.GetSourceLevelRange (Pins, RF_LEVEL_RANGE_UPPER);
      - SourceLevelRangeMin = RF.GetSourceLevelRange (Pins, RF_LEVEL_RANGE_LOWER);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ RFSourceLevelRangeType type }
           @cell{ I }
           @cell{ Upper or Lower Value of Level Range }
           @cell{ X }
           @emptycell
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @emptycell
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @header{ Return }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ FloatM1D }
           @cell{ O }
           @cell{ The level limit, based on the current Source setup }
           @cell{ X }
           @emptycell
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ V }
        @endrow
      @endtable

      @par Description

      Returns the highest/lowest source power that can be used within the present test setup's source range.
      
      If called following a MaxLevel Source Setup, will return the highest and lowest level the system can achieve with optimized performance using the current MaxLevel setup.
 
      When called following normal source mode, will return the min and max source levels supported by the instrument.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ Pin group consisting of RF pins. }
        @endrow
        @startrow
           @cell{ Return }
           @cell{ Min or Max Achievable Level in the current source setup. }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      @par Examples

      @code
RF.DefineSetup ("MySetup", MySrcPins, RF_SOURCE_CW);
RF.ResolveSetup("MySetup");
// . . .
RF.SelectSetup("MySetup");
RF.SetSource (MySrcPins, MySrcLevels, MySrcFreqs, RF_PERFORMANCE_HIGH_LINEARITY, MyMaxLevel);
FloatM1D MySourceLevelMin = RF.GetSourceLevelRange (MySrcPins, RF_LEVEL_RANGE_LOWER);
      @endcode

      @par See Also

      - GetSourceLevel() - Gets the power level used in the last source setup, for the given pin.
      - SetSource() - Using SetSource with MaxLevel is when GetSourceLevelRange API is most useful
      */
      static FloatM GetSourceLevelRange (const PinM& Pin, const RFSourceLevelRangeType LevelRange);

      /** See @ref GetSourceLevelRange() */
      static FloatM1D GetSourceLevelRange (const PinML& Pins, const RFSourceLevelRangeType LevelRange);
      /**
      @par Synopsis

      - SourceFrequency = RF.GetSourceDSA1 (Pins);
      - SourceFrequency = RF.GetSourceDSA1 (Pins, Tone);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @emptycell
           @emptycell
           @cell{ X }
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ @ref RFToneS Tone }
           @cell{ I }
           @stackcell2{ #RF_TONE_1, #RF_TONE_2 }
           @emptycell
           @emptycell
           @stackcell2{ X,X}
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @header{ Return }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ FloatM1D }
           @cell{ O }
           @cell{ Dsa value}
           @emptycell
           @emptycell
           @cell{ X }
           @emptycell
           @emptycell
           @emptycell
        @endrow
      @endtable

      @par Description

      Returns the source dsa 1 value for the given pins.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ Pin group consisting of RF pins. }
        @endrow
        @startrow
           @cell{ Tone }
           @cell{ Optional tone selection:
                  - #RF_TONE_1 - single
                  tone or 1<sup>st</sup> tone when multi tone (default).
                  - #RF_TONE_2 - 2<sup>nd</sup> tone when multi tone. }
        @endrow
        @startrow
           @cell{ Return }
           @cell{ dsa value }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      - #ERR_INVALID_PARAMETER - An attempt is made to set
      a parameter to a value that is not valid for the specified pins.

      @par Examples

      @code
RF.DefineSetup ("MySetup", MySrcPins, RF_SOURCE_CW);
RF.ResolveSetup("MySetup");
// . . .
RF.SelectSetup("MySetup");
RF.SetSource (MySrcPins, -10.0dBm, 2.4GHz);
FloatM1D MySourceDSA1 = RF.GetSourceDSA1 (MySrcPins);
      @endcode

      @par See Also

      - SetSource() - Sets the power level and frequency of the signal generators
      */
      static FloatM GetSourceDSA1 (const PinM& Pin);

      /** See @ref GetSourceDSA1() */
      static FloatM1D GetSourceDSA1 (const PinML& Pins);

      /** See @ref GetSourceDSA1() */
      static FloatM GetSourceDSA1 (const PinM& Pin, const RFToneS& Tone);

      /** See @ref GetSourceDSA1() */
      static FloatM1D GetSourceDSA1 (const PinML& Pins, const RFToneS& Tone);      
      
      
      /**
      @par Synopsis

      - SourceFrequency = RF.GetSourceDSA2 (Pins);
      - SourceFrequency = RF.GetSourceDSA2 (Pins, Tone);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @emptycell
           @emptycell
           @cell{ X }
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ @ref RFToneS Tone }
           @cell{ I }
           @stackcell2{ #RF_TONE_1, #RF_TONE_2 }
           @emptycell
           @emptycell
           @stackcell2{ X,X}
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @header{ Return }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ FloatM1D }
           @cell{ O }
           @cell{ Dsa value}
           @emptycell
           @emptycell
           @cell{ X }
           @emptycell
           @emptycell
           @emptycell
        @endrow
      @endtable

      @par Description

      Returns the source dsa 2 value for the given pins.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ Pin group consisting of RF pins. }
        @endrow
        @startrow
           @cell{ Tone }
           @cell{ Optional tone selection:
                  - #RF_TONE_1 - single
                  tone or 1<sup>st</sup> tone when multi tone (default).
                  - #RF_TONE_2 - 2<sup>nd</sup> tone when multi tone. }
        @endrow
        @startrow
           @cell{ Return }
           @cell{ dsa value }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      - #ERR_INVALID_PARAMETER - An attempt is made to set
      a parameter to a value that is not valid for the specified pins.

      @par Examples

      @code
RF.DefineSetup ("MySetup", MySrcPins, RF_SOURCE_CW);
RF.ResolveSetup("MySetup");
// . . .
RF.SelectSetup("MySetup");
RF.SetSource (MySrcPins, -10.0dBm, 2.4GHz);
FloatM1D MySourceDSA2 = RF.GetSourceDSA2 (MySrcPins);
      @endcode

      @par See Also

      - SetSource() - Sets the power level and frequency of the signal generators
      */
      static FloatM GetSourceDSA2 (const PinM& Pin);

      /** See @ref GetSourceDSA2() */
      static FloatM1D GetSourceDSA2 (const PinML& Pins);

      /** See @ref GetSourceDSA2() */
      static FloatM GetSourceDSA2 (const PinM& Pin, const RFToneS& Tone);

      /** See @ref GetSourceDSA2() */
      static FloatM1D GetSourceDSA2 (const PinML& Pins, const RFToneS& Tone);      

      
            /**
      @par Synopsis

      - SourceFrequency = RF.GetSourceDSA3 (Pins);
      - SourceFrequency = RF.GetSourceDSA3 (Pins, Tone);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @emptycell
           @emptycell
           @cell{ X }
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ @ref RFToneS Tone }
           @cell{ I }
           @stackcell2{ #RF_TONE_1, #RF_TONE_2 }
           @emptycell
           @emptycell
           @stackcell2{ X,X}
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @header{ Return }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ FloatM1D }
           @cell{ O }
           @cell{ Dsa value}
           @emptycell
           @emptycell
           @cell{ X }
           @emptycell
           @emptycell
           @emptycell
        @endrow
      @endtable

      @par Description

      Returns the source dsa 3 value for the given pins.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ Pin group consisting of RF pins. }
        @endrow
        @startrow
           @cell{ Tone }
           @cell{ Optional tone selection:
                  - #RF_TONE_1 - single
                  tone or 1<sup>st</sup> tone when multi tone (default).
                  - #RF_TONE_2 - 2<sup>nd</sup> tone when multi tone. }
        @endrow
        @startrow
           @cell{ Return }
           @cell{ dsa value }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      - #ERR_INVALID_PARAMETER - An attempt is made to set
      a parameter to a value that is not valid for the specified pins.

      @par Examples

      @code
RF.DefineSetup ("MySetup", MySrcPins, RF_SOURCE_CW);
RF.ResolveSetup("MySetup");
// . . .
RF.SelectSetup("MySetup");
RF.SetSource (MySrcPins, -10.0dBm, 2.4GHz);
FloatM1D MySourceDSA3 = RF.GetSourceDSA3 (MySrcPins);
      @endcode

      @par See Also

      - SetSource() - Sets the power level and frequency of the signal generators
      */
      static FloatM GetSourceDSA3 (const PinM& Pin);

      /** See @ref GetSourceDSA3() */
      static FloatM1D GetSourceDSA3 (const PinML& Pins);

      /** See @ref GetSourceDSA3() */
      static FloatM GetSourceDSA3 (const PinM& Pin, const RFToneS& Tone);

      /** See @ref GetSourceDSA3() */
      static FloatM1D GetSourceDSA3 (const PinML& Pins, const RFToneS& Tone);      

      /** @} */
      /** @addtogroup RF_MEAS_GET
      @{
      */

      /**
      @par Synopsis

      - MeasureFrequency = RF.GetMeasureRxDSA (Pins);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @emptycell
           @emptycell
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @header{ Return }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ FloatM1D }
           @cell{ O }
           @cell{ Dsa value}
           @emptycell
           @emptycell
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ V }
        @endrow
      @endtable

      @par Description

      Returns the measure RX DSA value for the given pins.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ Pin group consisting of RF pins. }
        @endrow
        @startrow
           @cell{ Return }
           @cell{ dsa value }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      - #ERR_INVALID_PARAMETER - An attempt is made to set
      a parameter to a value that is not valid for the specified pins.

      @par Examples

      @code
RF.DefineSetup ("MySetup", MyMsrPins, RF_MEASURE);
RF.ResolveSetup("MySetup");
// . . .
RF.SelectSetup("MySetup");
RF.SetMeasure(MyMsrPins, MyLevel, MyFrequency, MyBand);
FloatM1D MyRxDSA = RF.GetMeasureRxDSA (MyMsrPins);
      @endcode

      @par See Also

      - SetMeasureUser() - Sets the parameters for a wideband measurement
      */
      static FloatM GetMeasureRxDSA (const PinM& Pin);

      /** See @ref GetMeasureRxDSA() */
      static FloatM1D GetMeasureRxDSA (const PinML& Pins);

      /**
      @par Synopsis

      - MeasureFrequency = RF.GetMeasureIfDSA (Pins);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @emptycell
           @emptycell
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @header{ Return }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ FloatM1D }
           @cell{ O }
           @cell{ Dsa value}
           @emptycell
           @emptycell
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ V }
        @endrow
      @endtable

      @par Description

      Returns the measure IF DSA value for the given pins.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ Pin group consisting of RF pins. }
        @endrow
        @startrow
           @cell{ Return }
           @cell{ dsa value }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      - #ERR_INVALID_PARAMETER - An attempt is made to set
      a parameter to a value that is not valid for the specified pins.

      @par Examples

      @code
RF.DefineSetup ("MySetup", MyMsrPins, RF_MEASURE);
RF.ResolveSetup("MySetup");
// . . .
RF.SelectSetup("MySetup");
RF.SetMeasure(MyMsrPins, MyLevel, MyFrequency, MyBand);
FloatM1D MyIfDSA = RF.GetMeasureIfDSA (MyMsrPins);
      @endcode

      @par See Also

      - SetMeasureUser() - Sets the parameters for a wideband measurement
      */
      static FloatM GetMeasureIfDSA (const PinM& Pin);

      /** See @ref GetMeasureIfDSA() */
      static FloatM1D GetMeasureIfDSA (const PinML& Pins);

      /** @} */
      /** @addtogroup RF_SRC_GET
      @{
      */

      /**
      @par Synopsis

      - Connection = RF.GetSourceConnectState (Pins);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @header{ Return }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ @ref ConnectStateM1D }
           @cell{ O }
           @stackcell2{ #CONNECT_ON, #CONNECT_OFF }
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ V,V}
        @endrow
      @endtable

      @par Description

      Returns the connection state for the given pins.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ Pin group consisting of RF pins. }
        @endrow
        @startrow
           @cell{ Return }
           @cell{ Connection state:
                  - #CONNECT_ON - connected
                  - #CONNECT_OFF - disconnected }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      @par Examples

      @code
RF.DefineSetup ("MySetup", MySrcPins, RF_SOURCE_CW);
RF.ResolveSetup("MySetup");
// . . .
RF.SelectSetup("MySetup");
RF.SetSource (MySrcPins, -10.0dBm, 2.4GHz);
ConnectStateM1D Connection = RF.GetSourceConnectState (MySrcPins);
      @endcode

      @par See Also

      - SetSource() - Sets the power level and frequency of the signal generators.
      - SetNoiseSource() - Sets the noise source on and off.
      */
      static ConnectStateM GetSourceConnectState (const PinM& Pin);

      /** See @ref GetSourceConnectState() */
      static ConnectStateM1D GetSourceConnectState (const PinML& Pins);
      /** @} */
      /** @addtogroup RF_SRC_NOISE
      @{
      */
      /**
      @par Synopsis

      - NoiseMode = RF.GetNoiseSource (Pins);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @header{ Return }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ @ref RFNoiseSourceM1D }
           @cell{ O }
           @stackcell2{ #RF_NOISE_ON, #RF_NOISE_OFF }
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @emptycell
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ V,V}
        @endrow
      @endtable

      @par Description

      Returns the noise source status for the given pins.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ Pin group consisting of RF pins. }
        @endrow
        @startrow
           @cell{ Return }
           @cell{ Noise source modes:
                  - #RF_NOISE_ON
                  - #RF_NOISE_OFF }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      @par Examples

      @code
RF.DefineSetup ("MySetup", MySrcPins, RF_SOURCE_NOISE);
RF.ResolveSetup("MySetup");
// . . .
RF.SelectSetup("MySetup");
RF.SetSourceNoise (MySrcPins, 1GHz);
RF.SetNoiseSource (MySrcPins, RF_NOISE_ON);
RFNoiseSourceM1D MyMode = RF.GetNoiseSource (MySrcPins);
      @endcode

      @par See Also

      - SetNoiseSource() - Sets the noise source on and off.
      */
      static RFNoiseSourceM GetNoiseSource (const PinM& Pin);

      /** See @ref GetNoiseSource() */
      static RFNoiseSourceM1D GetNoiseSource (const PinML& Pins);
      /**
      @par Synopsis

      - Connection = RF.GetSourceNoiseConnectState (Pins);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @header{ Return }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ @ref ConnectStateM1D }
           @cell{ O }
           @stackcell2{ #CONNECT_ON, #CONNECT_OFF }
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @emptycell
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ V,V}
        @endrow
      @endtable

      @par Description

      Returns the noise source connection state for the given pins.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ Pin group consisting of RF pins. }
        @endrow
        @startrow
           @cell{ Return }
           @cell{ Connection state:
                  - #CONNECT_ON - noise source is connected
                  - #CONNECT_OFF - noise source is disconnected }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      @par Examples

      @code
RF.DefineSetup ("MySetup", MySrcPins, RF_SOURCE_NOISE);
RF.ResolveSetup("MySetup");
// . . .
RF.SelectSetup("MySetup");
RF.SetSourceNoise (MySrcPins, 1GHz);
RF.SetNoiseSource (MySrcPins, RF_NOISE_ON);
ConnectStateM1D NConnection = RF.GetSourceNoiseConnectState (MySrcPins);
      @endcode

      @par See Also

      - SetSource() - Sets the power level and frequency of the signal generators.
      - SetNoiseSource() - Sets the noise source on and off.
      */
      static ConnectStateM GetSourceNoiseConnectState (const PinM& Pin);

      /** See @ref GetSourceNoiseConnectState() */
      static ConnectStateM1D GetSourceNoiseConnectState (const PinML& Pins);
      /** @} */
      /** @addtogroup RF_SRC_GET
      @{
      */
      /**
      @par Synopsis

      - ModState = RF.GetModulationState (Pins);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @header{ Return }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ BoolM1D }
           @cell{ O }
           @stackcell2{ true (modulation is enabled), false (modulation is disabled)}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ V,V}
        @endrow
      @endtable

      @par Description

      Returns modulation state of signal generators allocated to the given pins.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ Pin group consisting of RF pins. }
        @endrow
        @startrow
           @cell{ Return }
           @cell{ True if modulation is enabled or false if disabled. }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      @par Examples

      @code
RF.DefineSetup ("MySetup", MySrcPins, RF_SOURCE_MOD);
RF.ResolveSetup("MySetup");
// . . .
RF.SelectSetup("MySetup");
RF.EnableModulation (MySrcPins);
BoolM1D ModState = RF.GetModulationState (MySrcPins);
      @endcode

      @par See Also

      - EnableModulation() - Enables modulation for the sources connected to the given pins.
      - DisableModulation() - Disables modulation for the sources connected to the given pins.
      */
      static BoolM GetModulationState (const PinM& Pin);

      /** See @ref GetModulationState() */
      static BoolM1D GetModulationState (const PinML& Pins);

      /** @} */

      /** @addtogroup RF_AWG
        @{
        */
      // awg
      /**
      @par Synopsis

      - RF.DefineWaveform (Wave, Pins, SampleRate, FilterFrequency, ModulationMode, Tone = RF_TONE_BOTH);
      - RF.DefineWaveform (Wave, Pins, SampleRate, FilterFrequency, SamplingMode, ModulationMode, Tone = RF_TONE_BOTH);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ StringS Wave }
           @cell{ I }
           @cell{ Waveform name }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ FloatM SampleRate }
           @cell{ I }
           @cell{ Sample rate in Hz }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ FloatM FilterFrequency }
           @cell{ I }
           @cell{ Low pass filter frequency in Hz }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ @ref RFSamplingModeS SamplingMode }
           @cell{ I }
           @stackcell3{ #RF_SAMPLING_AUTO (default), #RF_MINIMUM_INTERPOLATION, #RF_ZERO_ORDER_HOLD }
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ V,V,V}
        @endrow
        @startrow
           @cell{ @ref RFModulationModeS ModulationMode }
           @cell{ I }
           @stackcell3{ #RF_MODULATION_I, #RF_MODULATION_Q, #RF_MODULATION_I_Q }
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{  , ,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ V,V,V}
        @endrow
        @startrow
           @cell{ @ref RFToneS Tone }
           @cell{ I }
           @stackcell3{ #RF_TONE_1, #RF_TONE_2, #RF_TONE_BOTH (default) }
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X, , }
           @stackcell3{ X,X,X}
           @stackcell3{ V,V,V}
        @endrow
      @endtable

      @par Description

      Defines an arbitrary waveform with max voltage of +/- 1V to be used for modulation on the
      given pins.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Wave }
           @cell{ Waveform name. }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ Pin group consisting of RF pins. }
        @endrow
        @startrow
           @cell{ SampleRate }
           @cell{ AWG sample rate in Hz. }
        @endrow
        @startrow
           @cell{ FilterFrequency }
           @cell{ Low pass filter cut off frequency in Hz. }
        @endrow
        @startrow
           @cell{ SamplingMode }
           @cell{ Optional sampling mode:
                  - #RF_SAMPLING_AUTO - (default).
                  - #RF_MINIMUM_INTERPOLATION - converter will run at lowest possible rate using minimum interpolation.
                  - #RF_ZERO_ORDER_HOLD - samples will be hold to accomplish selected sample rate. }
        @endrow
        @startrow
           @cell{ ModulationMode }
           @cell{ Optional modulation mode:
                  - #RF_MODULATION_I - apply only to I waveforms.
                  - #RF_MODULATION_Q - apply only to Q waveforms.
                  - #RF_MODULATION_I_Q - apply to both I and Q waveforms. }
        @endrow
        @startrow
           @cell{ Tone }
           @cell{ Optional tone selection:
                  - #RF_TONE_1 - single tone or 1<sup>st</sup> tone when multi-tone (default).
                  - #RF_TONE_2 - 2<sup>nd</sup> tone when multi-tone.
                  - #RF_TONE_BOTH - use in dual tone mode (default). }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup and defined to use modulation.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      - #ERR_INVALID_PARAMETER - An attempt is made to set
      a parameter to a value that is not valid for the specified pins.

      - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to
      set a parameter to a value that is outside of the range for the specified pins.

      @par Examples

      @code
RF.DefineSetup ("MySetup", MySrcPins, RF_SOURCE_MOD);
RF.ResolveSetup("MySetup");
RF.DefineWaveform ("MyWave", MySrcPins, 150MHz, 100kHz,
  RF_MODULATION_I_Q, RF_TONE_BOTH);
      @endcode

      @par See Also

      - LoadWaveform() - Loads AWG waveforms for modulation.
      */
      static void DefineWaveform (const StringS& Wave, const PinML& Pins, const FloatM& SampleRate, const FloatM& FilterFrequency, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_BOTH);

      /** See @ref DefineWaveform() */
      static void DefineWaveform (const StringS& Wave, const PinML& Pins, const FloatM& SampleRate, const FloatM& FilterFrequency, const RFSamplingModeS& SamplingMode, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_BOTH);
      /**
      @par Synopsis

      - RF.DefineComplexWaveform (Wave, Pins, SampleRate, FilterFrequency, ModulationMode, Tone);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ StringS Wave }
           @cell{ I }
           @cell{ Waveform name }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ FloatM SampleRate }
           @cell{ I }
           @cell{ Complex sample rate in Hz }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ FloatM FilterFrequency }
           @cell{ I }
           @cell{ Low pass filter frequency in Hz }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ @ref RFModulationModeS ModulationMode }
           @cell{ I }
           @stackcell3{ #RF_MODULATION_I, #RF_MODULATION_Q, #RF_MODULATION_I_Q }
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @emptycell
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ V,V,V}
        @endrow
        @startrow
           @cell{ @ref RFToneS Tone }
           @cell{ I }
           @stackcell3{ #RF_TONE_1, #RF_TONE_2, #RF_TONE_BOTH (default) }
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @emptycell
           @stackcell3{ X, , }
           @stackcell3{ X,X,X}
           @stackcell3{ V,V,V}
        @endrow
      @endtable

      @par Description

      Defines an arbitrary complex waveform with max voltage of 1V to be used for modulation
      on the given pins.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Wave }
           @cell{ Waveform name. }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ Pin group consisting of RF pins. }
        @endrow
        @startrow
           @cell{ SampleRate }
           @cell{ AWG complex sample rate in Hz. }
        @endrow
        @startrow
           @cell{ FilterFrequency }
           @cell{ Low pass filter cut off frequency in Hz. }
        @endrow
        @startrow
           @cell{ ModulationMode }
           @cell{ Optional modulation mode:
                  - #RF_MODULATION_I - apply only to I waveforms.
                  - #RF_MODULATION_Q - apply only to Q waveforms.
                  - #RF_MODULATION_I_Q - apply to both I and Q waveforms. }
        @endrow
        @startrow
           @cell{ Tone }
           @cell{ Optional tone selection (source pin only):
                  - #RF_TONE_1 - single tone or 1<sup>st</sup> tone when multi-tone.
                  - #RF_TONE_2 - 2<sup>nd</sup> tone when multi-tone.
                  - #RF_TONE_BOTH - use with dual tone (default). }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup and defined to use modulation.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      - #ERR_INVALID_PARAMETER - An attempt is made to set
      a parameter to a value that is not valid for the specified pins.

      - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to
      set a parameter to a value that is outside of the range for the specified pins.

      @par Examples

      @code
RF.DefineSetup ("MySetup", MySrcPins, RF_SOURCE_MOD);
RF.ResolveSetup("MySetup");
RF.SelectSetup ("MySetup");
RF.DefineComplexWaveform ("MyWave", MySrcPins, 150MHz, 100kHz, RF_MODULATION_I_Q);
      @endcode

      @par See Also

      - LoadWaveform() - Loads AWG waveforms for modulation.
      */
      static void DefineComplexWaveform (const StringS& Wave, const PinML& Pins, const FloatM& SampleRate, const FloatM& FilterFrequency, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_BOTH);

      /**
      @par Synopsis

      - RF.DefineSineWaveform (Wave, Pins, FilterFrequency, Frequency, Phase, ModulationMode, Tone);
      - RF.DefineSineWaveform (Wave, Pins, FilterFrequency, Frequency, Phase, SamplingMode, ModulationMode, Tone);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ StringS Wave }
           @cell{ I }
           @cell{ Waveform name }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ FloatM FilterFrequency }
           @cell{ I }
           @cell{ Low pass filter frequency in Hz }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ FloatM Frequency }
           @cell{ I }
           @cell{ Frequency of the tone in Hz }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ FloatM Phase }
           @cell{ I }
           @cell{ Phase in radians }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ @ref RFSamplingModeS SamplingMode }
           @cell{ I }
           @stackcell3{ #RF_SAMPLING_AUTO (default), #RF_MINIMUM_INTERPOLATION, #RF_ZERO_ORDER_HOLD }
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @emptycell
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ V,V,V}
        @endrow
        @startrow
           @cell{ @ref RFModulationModeS ModulationMode }
           @cell{ I }
           @stackcell3{ #RF_MODULATION_I, #RF_MODULATION_Q, #RF_MODULATION_I_Q }
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @emptycell
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ V,V,V}
        @endrow
        @startrow
           @cell{ @ref RFToneS Tone }
           @cell{ I }
           @stackcell3{ #RF_TONE_1, #RF_TONE_2, #RF_TONE_BOTH (default) }
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @emptycell
           @stackcell3{ X, , }
           @stackcell3{ X,X,X}
           @stackcell3{ V,V,V}
        @endrow
      @endtable

      @par Description

      Defines a sine waveform with an amplitude of +/- 1V to be used for modulation on the given
      pins.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Wave }
           @cell{ Waveform name. }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ Pin group consisting of RF pins. }
        @endrow
        @startrow
           @cell{ FilterFrequency }
           @cell{ Low pass filter cut off frequency in Hz. }
        @endrow
        @startrow
           @cell{ Frequency }
           @cell{ Frequency of the tone in Hz. }
        @endrow
        @startrow
           @cell{ Phase }
           @cell{ Phase in radians. }
        @endrow
        @startrow
           @cell{ SamplingMode }
           @cell{ Optional sampling mode:
                  - #RF_SAMPLING_AUTO - (default).
                  - #RF_MINIMUM_INTERPOLATION - converter will run at lowest possible rate using minimum interpolation.
                  - #RF_ZERO_ORDER_HOLD - samples will be hold to accomplish selected sample rate. }
        @endrow
        @startrow
           @cell{ ModulationMode }
           @cell{ Optional modulation mode:
                  - #RF_MODULATION_I - apply only to I waveforms.
                  - #RF_MODULATION_Q - apply only to Q waveforms.
                  - #RF_MODULATION_I_Q - apply to both I and Q waveforms. }
        @endrow
        @startrow
           @cell{ Tone }
           @cell{ Optional tone selection (source pin only):
                  - #RF_TONE_1 - single tone or 1<sup>st</sup> tone when multi-tone.
                  - #RF_TONE_2 - 2<sup>nd</sup> tone when multi-tone.
                  - #RF_TONE_BOTH - use with dual tone (default). }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup and defined to use modulation.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      - #ERR_INVALID_PARAMETER - An attempt is made to set
      a parameter to a value that is not valid for the specified pins.

      - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to
      set a parameter to a value that is outside of the range for the specified pins.

      @par Examples

      @code
RF.DefineSetup ("MySetup", MySrcPins, RF_SOURCE_MOD);
RF.ResolveSetup("MySetup");
RF.DefineSineWaveform ("MyWave", MySrcPins, 150MHz, 100kHz,
 1.2kHz, 0.0, RF_MODULATION_I_Q, RF_TONE_BOTH);
      @endcode

      @par See Also

      - LoadWaveform() - Loads AWG waveforms for modulation.
      */
      static void DefineSineWaveform (const StringS& Wave, const PinML& Pins, const FloatM& FilterFrequency, const FloatM& Frequency, const FloatM& Phase, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_BOTH);

      /** See @ref DefineSineWaveform() */
      static void DefineSineWaveform (const StringS& Wave, const PinML& Pins, const FloatM& FilterFrequency, const FloatM& Frequency, const FloatM& Phase, const RFSamplingModeS SamplingMode, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_BOTH);

      /**
      @par Synopsis

      - RF.LoadWaveform (Wave, Tone);
      - RF.LoadWaveform (Wave, Scaling, Tone);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ StringS Wave }
           @cell{ I }
           @cell{ Waveform name }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ BoolS Scaling }
           @cell{ I }
           @cell{ True or False }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ @ref RFToneS Tone }
           @cell{ I }
           @stackcell3{ #RF_TONE_1, #RF_TONE_2, #RF_TONE_BOTH }
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @emptycell
           @stackcell3{ X, , }
           @stackcell3{ X,X,X}
           @stackcell3{ V,V,V}
        @endrow
      @endtable

      @par Description

      Loads waveform data, as defined by DefineComplexWaveform() or
      DefineSineWaveform(), into the AWG memory for the pins
      already given during waveform definition. Waveform scaling is 
	  enabled by default but can be disabled if requested.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Wave }
           @cell{ Waveform name. }
        @endrow
        @startrow
           @cell{ Scaling }
           @cell{ Optional scaling (default is true) 
                   
                  The scaling option is used to enable or disable the
                  estimation of interpolation filter gain. The filter
                  gain must be known to prevent clipping at the DAC
                  output. When scaling is true\, the driver checks if
                  the waveforms will grow beyond +/- 1.0 through the
                  interpolation filter\, and scale the waveforms if this
                  growth occurs. The waveform provided to the driver by
                  the user should always be within +/- 1.0. }
        @endrow
        @startrow
           @cell{ Tone }
           @cell{ Optional tone selection (source pin only):
                  - #RF_TONE_1 - single tone or 1<sup>st</sup> tone when multi-tone.
                  - #RF_TONE_2 - 2<sup>nd</sup> tone when multi-tone.
                  - #RF_TONE_BOTH - use with dual tone. }
        @endrow
      @endtable

      @par Context

      After waveform definition with DefineSineWaveform() or DefineComplexWaveform().

      @par Errors

      - #ERR_INVALID_PARAMETER - An attempt is made to set
      a parameter to a value that is not valid for the specified pins.

      @par Examples

      @code
RF.DefineSetup ("MySetup", MySrcPins, RF_SOURCE_MOD);
RF.ResolveSetup("MySetup");
RF.DefineSineWaveform ("MyWave", MySrcPins, 150MHz, 100kHz, 0.0,
  RF_MODULATION_I_Q, RF_TONE_BOTH);
RF.LoadWaveform ("MyWave");
      @endcode

      @par See Also

      - DefineWaveform() - Defines a waveform for modulation.
      - DefineComplexWaveform() - Defines a complex waveform for modulation.
      */
      static void LoadWaveform (const StringS& Wave, const RFToneS& Tone);

      /** See @ref LoadWaveform() */
      static void LoadWaveform (const StringS& Wave, const BoolS& Scaling, const RFToneS& Tone);

      /**
      @par Synopsis

      - RF.LoadWaveform (Wave, IData, QData, Tone);
      - RF.LoadWaveform (Wave, IData, QData, Tone, ApplyIQSkew);      
      - RF.LoadWaveform (Wave, IData, QData, Scaling, Tone);
      - RF.LoadWaveform (Wave, IData, QData, Scaling, Tone, ApplyIQSkew);
      
      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ StringS Wave }
           @cell{ I }
           @cell{ Waveform name }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ FloatM2D IData }
           @cell{ I }
           @cell{ Waveform data for I }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ FloatM2D QData }
           @cell{ I }
           @cell{ Waveform data for Q }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ BoolS Scaling }
           @cell{ I }
           @cell{ True or False }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ @ref RFToneS Tone }
           @cell{ I }
           @stackcell3{ #RF_TONE_1, #RF_TONE_2, #RF_TONE_BOTH }
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X, , }
           @stackcell3{ X,X,X}
           @stackcell3{ V,V,V}
        @endrow
        @startrow
           @cell{ BoolS ApplyIQSkew }
           @cell{ I }
           @cell{ True or False }
           @emptycell
           @emptycell
           @cell{ X }
           @emptycell
           @emptycell
           @emptycell
        @endrow            
      @endtable

      @par Description

      Loads arbitrary waveform data into AWG memory for the pins
      already given during waveform definition. FloatM2D data should
      be used when loading multitone waveforms. Waveform scaling is 
	  enabled by default but can be disabled if requested.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Wave }
           @cell{ Waveform name. }
        @endrow
        @startrow
           @cell{ IData }
           @cell{ Data for I waveform. }
        @endrow
        @startrow
           @cell{ QData }
           @cell{ Data for Q waveform. }
        @endrow
        @startrow
           @cell{ Scaling }
           @cell{ Optional scaling (default is true) 
                   
                  The scaling option is used to enable or disable the
                  estimation of interpolation filter gain. The filter
                  gain must be known to prevent clipping at the DAC
                  output. When scaling is true\, the driver checks if
                  the waveforms will grow beyond +/- 1.0 through the
                  interpolation filter\, and scale the waveforms if this
                  growth occurs. The waveform provided to the driver by
                  the user should always be within +/- 1.0. }
        @endrow
        @startrow
           @cell{ Tone }
           @cell{ Optional tone selection (source pin only):
                  - #RF_TONE_1 - single tone or 1<sup>st</sup> tone
                  when multi-tone.
                  - #RF_TONE_2 - 2<sup>nd</sup> tone when multi-tone.
                  - #RF_TONE_BOTH - use with dual tone.
                  }
        @endrow
        @startrow
           @cell{ ApplyIQSkew }
           @cell{ Optional IQ Skew calfactor application (default is true).
                   
                  The ApplyIQSkew will tell the driver whether or not to apply calfactors to the waveform. }
        @endrow            
      @endtable

      @par Context

      After waveform definition with DefineWaveform() or DefineComplexWaveform().

      @par Errors

      - #ERR_INVALID_PARAMETER - An attempt is made to set
      a parameter to a value that is not valid for the specified pins.

      @par Examples

      @code
RF.DefineSetup ("MySetup", MySrcPins, RF_SOURCE_MOD);
RF.ResolveSetup("MySetup");
RF.DefineWaveform ("MyWave", MySrcPins, 150MHz, 100kHz,
  RF_MODULATION_I_Q, RF_TONE_BOTH);
FloatM1D IData, QData; // 1 set of data per site (for I and Q)
RF.LoadWaveform ("MyWave", IData, QData);
      @endcode

      @par See Also

      - DefineWaveform() - Defines a waveform for modulation.
      - DefineComplexWaveform() - Defines a complex waveform for modulation.
      */
      static void LoadWaveform (const StringS& Wave, const FloatM1D& IData, const FloatM1D& QData, const RFToneS& Tone);
      
      /** See @ref LoadWaveform() */
      static void LoadWaveform (const StringS& Wave, const FloatM1D& IData, const FloatM1D& QData, const RFToneS& Tone, const BoolS ApplyIQSkew );     
       
      /** See @ref LoadWaveform() */
      static void LoadWaveform (const StringS& Wave, const FloatM1D& IData, const FloatM1D& QData, const BoolS& Scaling, const RFToneS& Tone);
      
      /** See @ref LoadWaveform() */
      static void LoadWaveform (const StringS& Wave, const FloatM1D& IData, const FloatM1D& QData, const BoolS& Scaling, const RFToneS& Tone, const BoolS ApplyIQSkew );
      /**
      @par Synopsis

      - RF.SetWaveformSampleRate (Wave, SampleRate, ModulationMode, Tone);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ StringS Wave }
           @cell{ I }
           @cell{ Waveform name }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ FloatM SampleRate }
           @cell{ I }
           @cell{ Sample rate }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ @ref RFModulationModeS ModulationMode }
           @cell{ I }
           @stackcell3{ #RF_MODULATION_I, #RF_MODULATION_Q, #RF_MODULATION_I_Q }
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ V,V,V}
        @endrow
        @startrow
           @cell{ @ref RFToneS Tone }
           @cell{ I }
           @stackcell3{ #RF_TONE_1, #RF_TONE_2, #RF_TONE_BOTH (default) }
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X, , }
           @stackcell3{ X,X,X}
           @stackcell3{ V,V,V}
        @endrow
      @endtable

      @par Description

      Sets the waveform sample rate in Hz. A call to @ref Prepare() is needed before starting the waveform.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Wave }
           @cell{ Waveform name. }
        @endrow
        @startrow
           @cell{ SampleRate }
           @cell{ AWG sample rate in Hz. }
        @endrow
        @startrow
           @cell{ ModulationMode }
           @cell{ Optional modulation mode:
                  - #RF_MODULATION_I - apply only to I waveforms.
                  - #RF_MODULATION_Q - apply only to Q waveforms.
                  - #RF_MODULATION_I_Q - apply to both I and Q waveforms. }
        @endrow
        @startrow
           @cell{ Tone }
           @cell{ Optional tone selection (source pin only):
                  - #RF_TONE_1 - single tone or 1<sup>st</sup> tone
                  when multi-tone.
                  - #RF_TONE_2 - 2<sup>nd</sup> tone when multi-tone.
                  - #RF_TONE_BOTH - use with dual tone (default).
                  }
        @endrow
      @endtable

      @par Errors

      - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid.

      - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to set a parameter to a value that is outside of the range.

      @par Examples

      @code
RF.SelectSetup("MySetup");
RF.SetWaveformSampleRate ("MyWave", 150e6, RF_MODULATION_I_Q, RF_TONE_BOTH);
RF.SetSource (MySrcPins, -10.0dBm, 2.4GHz);
RF.Prepare ();
RF.StartAWG (MySrcPins, RF_MODULATION_I_Q, RF_TONE_BOTH);
      @endcode

      @par See Also

      - DefineWaveform() - Defines a waveform for modulation.
      - GetWaveformSampleRate() - Returns the waveform sample rate.
      */
      static void SetWaveformSampleRate (const StringS& Wave, const FloatM& SampleRate, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_BOTH);
      /**
      @par Synopsis

      - RF.SetWaveformFilterFrequency (Wave, FilterFrequency, ModulationMode, Tone);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ StringS Wave }
           @cell{ I }
           @cell{ Waveform name }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ FloatM Frequency }
           @cell{ I }
           @cell{ Filter frequency in Hz }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ @ref RFModulationModeS ModulationMode }
           @cell{ I }
           @stackcell3{ #RF_MODULATION_I, #RF_MODULATION_Q, #RF_MODULATION_I_Q }
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ V,V,V}
        @endrow
        @startrow
           @cell{ @ref RFToneS Tone }
           @cell{ I }
           @stackcell3{ #RF_TONE_1, #RF_TONE_2, #RF_TONE_BOTH (default) }
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X, , }
           @stackcell3{ X,X,X}
           @stackcell3{ V,V,V}
        @endrow
      @endtable

      @par Description

      Selects the waveform filter based on the cut off frequency in
      Hz. A call to Prepare() is needed before starting the waveform.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Wave }
           @cell{ Waveform name. }
        @endrow
        @startrow
           @cell{ Frequency }
           @cell{ Low pass filter cut off frequency in Hz. }
        @endrow
        @startrow
           @cell{ ModulationMode }
           @cell{ Optional modulation mode:
                  - #RF_MODULATION_I - apply only to I waveforms.
                  - #RF_MODULATION_Q - apply only to Q waveforms.
                  - #RF_MODULATION_I_Q - apply to both I and Q waveforms. }
        @endrow
        @startrow
           @cell{ Tone }
           @cell{ Optional tone selection (source pin only):
                  - #RF_TONE_1 - single tone or 1<sup>st</sup> tone when multi-tone.
                  - #RF_TONE_2 - 2<sup>nd</sup> tone when multi-tone.
                  - #RF_TONE_BOTH - use with dual tone (default). }
        @endrow
      @endtable

      @par Errors

      - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid.

      - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to set a parameter to a value that is outside of the range.

      @par Examples

      @code
RF.SelectSetup("MySetup");
RF.SetWaveformFilterFrequency ("MyWave", 100e3, 
    RF_MODULATION_I_Q, RF_TONE_BOTH);
RF.SetSource (MySrcPins, -10.0dBm, 2.4GHz);
RF.Prepare ();
RF.StartAWG (MySrcPins, RF_MODULATION_I_Q, RF_TONE_BOTH);
      @endcode

      @par See Also

      - DefineWaveform() - Defines a waveform for modulation.
      - GetWaveformFilter() - Returns the waveform low pass filter cut off frequency.
      */
      static void SetWaveformFilterFrequency (const StringS& Wave, const FloatM& FilterFrequency, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_BOTH);
      /**
      @par Synopsis

      - RF.SetWaveformLoopCount (Wave, LoopCount, ModulationMode, Tone);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ StringS Wave }
           @cell{ I }
           @cell{ Waveform name }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ UnsignedM LoopCount }
           @cell{ I }
           @cell{ Loop count }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ @ref RFModulationModeS ModulationMode }
           @cell{ I }
           @stackcell3{ #RF_MODULATION_I, #RF_MODULATION_Q, #RF_MODULATION_I_Q (default) }
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ V,V,V}
        @endrow
        @startrow
           @cell{ @ref RFToneS Tone }
           @cell{ I }
           @stackcell3{ #RF_TONE_1, #RF_TONE_2, #RF_TONE_BOTH (default) }
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X, , }
           @stackcell3{ X,X,X}
           @stackcell3{ V,V,V}
        @endrow
      @endtable

      @par Description

      Sets the number of waveform loops to run. A call to Prepare() is needed before starting the waveform.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Wave }
           @cell{ Waveform name. }
        @endrow
        @startrow
           @cell{ LoopCount }
           @cell{ Number of loops to run. Use zero to run forever. }
        @endrow
        @startrow
           @cell{ ModulationMode }
           @cell{ Optional modulation mode:
                  - #RF_MODULATION_I - apply only to I waveforms.
                  - #RF_MODULATION_Q - apply only to Q waveforms.
                  - #RF_MODULATION_I_Q - apply to both I and Q waveforms (default) }
        @endrow
        @startrow
           @cell{ Tone }
           @cell{ Optional tone selection (source pin only):
                  - #RF_TONE_1 - single tone or 1<sup>st</sup> tone when multi-tone.
                  - #RF_TONE_2 - 2<sup>nd</sup> tone when multi-tone.
                  - #RF_TONE_BOTH - use with dual tone (default). }
        @endrow
      @endtable

      @par Errors

      - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid.

      - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to set a parameter to a value that is outside of the range.

      @par Examples

      @code
RF.SelectSetup("MySetup");
RF.SetWaveformLoopCount ("MyWave", 4, RF_MODULATION_I, RF_TONE_1);
RF.SetSource (MySrcPins, -10.0dBm, 2.4GHz);
RF.Prepare ();
RF.StartAWG (MySrcPins, RF_MODULATION_I, RF_TONE_1);
      @endcode

      @par See Also

      - DefineWaveform() - Defines a waveform for modulation.
      - GetWaveformLoopCount() - Returns the waveform loop count.
      */
      static void SetWaveformLoopCount (const StringS& Wave, const UnsignedM& LoopCount, const RFModulationModeS& ModulationMode = RF_MODULATION_I_Q, const RFToneS& Tone = RF_TONE_BOTH);

      /**
      @par Synopsis
      - RF.SetWaveformPAPR (Wave, PaprDecibels);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ StringS Wave }
           @cell{ I }
           @cell{ Waveform name }
           @cell{ X }
           @emptycell
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ FloatM PaprDecibels }
           @cell{ I }
           @cell{ Peak to Average Power Ratio in dB. }
           @cell{ X }
           @emptycell
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ V }
        @endrow
      @endtable

      @par Description
      Sets the Peak to Average Power Ratio (PAPR) for a waveform/sequence of a modulated source. If Modulation is enabled, the PAPR will be taken into account in SetSource() to calculate the average waveform power. SetWaveformPAPR() would be called before calling Prepare() to prepare the selected waveforms for the selected pins. A call to Prepare() is needed before calling SetSource() to set the power level. A call to Prepare() is needed before starting the waveform/sequence.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Wave }
           @cell{ Waveform name. }
        @endrow
        @startrow
           @cell{ PaprDecibels }
           @cell{ Peak to Average Power Ratio in dB. }
        @endrow
      @endtable

      @par Errors
      - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid.
      - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to set a parameter to a value that is outside of the range.

      @par Examples
      @code
RF.DefineSetup ("MySetup", MySrcPins, RF_SOURCE_2TONE_MOD);
RF.ResolveSetup ("MySetup");
RF.SelectSetup ("MySetup");

RF.DefineWaveform ("MyWave1", MySrcPins, 150MHz, 100kHz, RF_MODULATION_I_Q, RF_TONE_1);
RF.DefineWaveform ("MyWave2", MySrcPins, 150MHz, 100kHz, RF_MODULATION_I_Q, RF_TONE_2);
RF.LoadWaveform ("MyWave1", SrcIData, SrcQData);
RF.LoadWaveform ("MyWave2", SrcIData, SrcQData);

RF.SetWaveformPAPR ("MyWave1", 2dB);
RF.SetWaveformPAPR ("MyWave2", 3dB);

RF.SelectWaveform ("MyWave1", MySrcPins);
RF.SelectWaveform ("MyWave2", MySrcPins);
RF.Prepare ();
RF.StartAWG (MySrcPins, RF_MODULATION_I_Q, RF_TONE_BOTH);

RF.EnableModulation(MySrcPins);
RF.SetSource (MySrcPins, -10.0dBm, 2.4GHz, -10.0dBm, 2.2GHz); // set modulated sources with waveform PAPRs
      @endcode

      @par See Also
      - Prepare() - Prepare AWG and DIG waveforms.
      - EnableModulation() - Enables modulation for the sources connected to the given pins.
      - SetSource() - Sets the power level and frequency of the signal generators.
      - GetWaveformPAPR() - Returns the waveform/sequence Peak to Average Power Ratio.
      */
      static void SetWaveformPAPR (const StringS& Wave, const FloatM& PaprDecibels);

      /**
      @par Synopsis
      - RF.SetSourceAlcMode (Pins, AlcMode, Tone);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ @ref RFAlcModeM AlcMode }
           @cell{ I }
           @stackcell4{ #RF_ALC_ON, #RF_ALC_OFF, #RF_ALC_TABLE_ON, #RF_ALC_AUTO }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @stackcell4{ X,X,X,X}
           @stackcell4{ V,V,V,V}
        @endrow
        @startrow
           @cell{ @ref RFToneS Tone }
           @cell{ I }
           @stackcell3{ #RF_TONE_1, #RF_TONE_2, #RF_TONE_BOTH (default) }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @stackcell3{ X,X,X}
           @stackcell3{ V,V,V}
        @endrow
      @endtable

      @par Description
      Sets the Source Automatic Level Control mode for the specified pins.
      If AlcMode is not RF_ALC_AUTO, AlcMode is set immediately.
      If AlcMode is RF_ALC_AUTO, RF_ALC_OFF is set at EnableModulation() and RF_ALC_TABLE_ON is set at DisableModulation().

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ RF pins }
        @endrow
        @startrow
           @cell{ AlcMode }
           @cell{ Source Automatic Level Control mode:
                  - #RF_ALC_ON - generator immediately operates continuously in closed-loop level control.
                  - #RF_ALC_OFF - generator immediately operates without closed-loop level control. Output power based is on calibration tables and internal adjustments.
                  - #RF_ALC_TABLE_ON - generator immediately operates first in open-loop using calibration tables, then in closed-loop level control.
                  - #RF_ALC_AUTO - Automatic Level Control mode is set to RF_ALC_OFF at EnableModulation() and RF_ALC_TABLE_ON at DisableModulation() (RedDragon default).}
        @endrow
        @startrow
           @cell{ Tone }
           @cell{ Optional tone selection (source pin only):
                  - #RF_TONE_1 - single tone or 1<sup>st</sup> tone when multi-tone.
                  - #RF_TONE_2 - 2<sup>nd</sup> tone when multi-tone.
                  - #RF_TONE_BOTH - use with dual tone (default). }
        @endrow
      @endtable

      @par Errors
      - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

      @par Examples
      @code
RF.DefineSetup ("MySetup", MySrcPins, RF_SOURCE_MOD);
RF.ResolveSetup ("MySetup");
RF.SelectSetup ("MySetup");

RF.SetSourceAlcMode (MySrcPins, RF_ALC_OFF); // immediately set RF_ALC_OFF
RFAlcModeM1D &MyAlcMode = RF.GetSourceAlcMode (MySrcPins, RF_TONE_1);
RF.EnableModulation (MySrcPins);
RF.SetSource (MySrcPins, -10.0dBm, 2.4GHz);
RF.DisableModulation (MySrcPins);


RF.SetSourceAlcMode (MySrcPins, RF_ALC_AUTO, RF_TONE_1);
RF.EnableModulation (MySrcPins); // Generator set to RF_ALC_OFF
RF.SetSource (MySrcPins, -10.0dBm, 2.4GHz);
RF.DisableModulation (MySrcPins); // Generator set to RF_ALC_TABLE_ON
      @endcode

      @par See Also
      - GetSourceAlcMode() - Returns the Source Automatic Level Control mode.
      - EnableModulation() - Enables modulation for the sources connected to the given pins.
      - DisableModulation() - Disables modulation for the sources connected to the given pins.
      */
      static void SetSourceAlcMode (const PinML& Pins, const RFAlcModeM& AlcMode, const RFToneS& Tone = RF_TONE_BOTH);

      /**
      @par Synopsis

      - RF.DeleteWaveform (Wave);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ StringS Wave }
           @cell{ I }
           @cell{ Waveform name }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
      @endtable

      @par Description

      Deletes a previously defined waveform.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Wave }
           @cell{ Waveform name. }
        @endrow
      @endtable

      @par Context

      After waveform definition with DefineWaveform(), DefineComplexWaveform() or DefineSineWaveform().

      @par Errors

      - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid.

      @par Examples

      @code
RF.DeleteWaveform ("MyWave");
      @endcode

      @par See Also

      - DefineWaveform() - Defines a waveform for modulation.
      - DefineComplexWaveform() - Defines a complex waveform for modulation.
      - DefineSineWaveform() - Defines a sine waveform for modulation.
      */
      static void DeleteWaveform (const StringS& Wave);
      /** @} */
      /** @addtogroup RF_SEQ
        @{
        */
      /**
      @par Synopsis

      - RF.DefineSequence (Sequence, Pins, SampleRate, FilterFrequency, ModulationMode, Tone = RF_TONE_BOTH);
      - RF.DefineSequence (Sequence, Pins, SampleRate, FilterFrequency, SamplingMode, ModulationMode, ModulationMode, Tone = RF_TONE_BOTH);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ StringS Sequence }
           @cell{ I }
           @cell{ Sequence name }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF Pins }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ FloatM SampleRate }
           @cell{ I }
           @cell{ Sample Rate }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ FloatM FilterFrequency }
           @cell{ I }
           @cell{ Filter Frequency }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ @ref RFSamplingModeS SamplingMode }
           @cell{ I }
           @stackcell3{ #RF_SAMPLING_AUTO (default), #RF_MINIMUM_INTERPOLATION, #RF_ZERO_ORDER_HOLD }
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @emptycell
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ V,V,V}
        @endrow
        @startrow
           @cell{ @ref RFModulationModeS ModulationMode }
           @cell{ I }
           @stackcell3{ #RF_MODULATION_I, #RF_MODULATION_Q, #RF_MODULATION_I_Q }
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @emptycell
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ V,V,V}
        @endrow
        @startrow
           @cell{ @ref RFToneS Tone }
           @cell{ I }
           @stackcell3{ #RF_TONE_1, #RF_TONE_2, #RF_TONE_BOTH (default) }
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @emptycell
           @stackcell3{ X, , }
           @stackcell3{ X,X,X}
           @stackcell3{ V,V,V}
        @endrow
      @endtable

      @par Description

      Defines a SWG sequence for the given RF pins.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Sequence }
           @cell{ Sequence name. }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ Pin group consisting of RF pins. }
        @endrow
        @startrow
           @cell{ SampleRate }
           @cell{ AWG modulation sample rate }
        @endrow
        @startrow
           @cell{ FilterFrequency }
           @cell{ AWG filter frequency }
        @endrow
        @startrow
           @cell{ SamplingMode }
           @cell{ Optional sampling mode:
                  - #RF_SAMPLING_AUTO - (default).
                  - #RF_MINIMUM_INTERPOLATION - converter will run at lowest possible rate using minimum interpolation.
                  - #RF_ZERO_ORDER_HOLD - samples will be hold to accomplish selected sample rate. }
        @endrow
        @startrow
           @cell{ ModulationMode }
           @cell{ Modulation mode:
                  - #RF_MODULATION_I - apply only to I waveforms.
                  - #RF_MODULATION_Q - apply only to Q waveforms.
                  - #RF_MODULATION_I_Q - apply to both I and Q waveforms. }
        @endrow
        @startrow
           @cell{ Tone }
           @cell{ Optional tone selection (source pin only):
                  - #RF_TONE_1 - single tone or 1<sup>st</sup> tone when multi-tone.
                  - #RF_TONE_2 - 2<sup>nd</sup> tone when multi-tone.
                  - #RF_TONE_BOTH - use with dual tone (default). }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup and defined to use modulation.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      @par Examples

      @code
RF.DefineSetup ("MySetup", MySrcPins, RF_SOURCE_MOD);
RF.ResolveSetup("MySetup");
RF.DefineWaveform ("MyWave1", MySrcPins, 150MHz, 100kHz,
    RF_MODULATION_I_Q, RF_TONE_BOTH);
RF.DefineWaveform ("MyWave2", MySrcPins, 90MHz, 200kHz,
    RF_MODULATION_I_Q, RF_TONE_BOTH);
RF.DefineSequence ("MySequence", MySrcPins, 150MHz, 200kHz,
    RF_MODULATION_I_Q, RF_TONE_BOTH);
DSPSequenceSetupStruct settings;
settings.WaveformName = "MyWave1";
settings.LoopCount = 2;
RF.AddSequenceWavelet ("MySequence", settings,
    RF_MODULATION_I_Q, RF_TONE_BOTH);
settings.WaveformName = "MyWave2";
settings.LoopCount = 1;
RF.AddSequenceWavelet ("MySequence", settings,
    RF_MODULATION_I_Q, RF_TONE_BOTH);
      @endcode

      @par See Also

      - AddSequenceWavelet() - Defines wavelets for sequences.
      */
      static void DefineSequence (const StringS& Sequence, const PinML& Pins, const FloatM& SampleRate, const FloatM& FilterFrequency, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_BOTH);
      /** See @ref DefineSequence() */
      static void DefineSequence (const StringS& Sequence, const PinML& Pins, const FloatM& SampleRate, const FloatM& FilterFrequency, const RFSamplingModeS& SamplingMode, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_BOTH);
      /**
      @par Synopsis

      - RF.AddSequenceWavelet (Sequence, Settings, ModulationMode, Tone);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ StringS Sequence }
           @cell{ I }
           @cell{ Sequence name }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ DSPSequenceSetupStruct Settings }
           @cell{ I }
           @cell{ Sequence settings }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ @ref RFModulationModeS ModulationMode }
           @cell{ I }
           @stackcell3{ #RF_MODULATION_I, #RF_MODULATION_Q, #RF_MODULATION_I_Q (default) }
           @stackcell3{ X,X,X }
           @stackcell3{ X,X,X }
           @emptycell
           @stackcell3{ X,X,X }
           @stackcell3{ X,X,X }
           @stackcell3{ V,V,V }
        @endrow
        @startrow
           @cell{ @ref RFToneS Tone }
           @cell{ I }
           @stackcell3{ #RF_TONE_1, #RF_TONE_2, #RF_TONE_BOTH }
           @stackcell3{ X,X,X }
           @stackcell3{ X,X,X }
           @emptycell
           @stackcell3{ X, ,  }
           @stackcell3{ X,X,X }
           @stackcell3{ V,V,V }
        @endrow
      @endtable

      @par Description

      Adds a wavelet to the given sequence using the DSPSequenceSetup data structure.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Sequence }
           @cell{ Sequence name }
        @endrow
        @startrow
           @cell{ Settings }
           @cell{ Sequence settings:
                  - WaveletName - Name of
                  waveform that comprises this wavelet. This tells
                  AddWavelet which waveform to use as the wavelet
                  in this sequence.
                  - NotInPhase - Starts wavelet
                  from the current position (otherwise it is started
                  from the beginning).
                  - JumpToWave - Name
                  of previously added wavelet to jump to after this
                  wavelet. If the string is empty the execution continues
                  normally.
                  - LoopCount - Number of times the
                  jump to the defined wavelet should be performed.
                  The jump is performed infinite times when the value
                  of this variable is 0. This value overrides any
                  loop count previously set via the SetLoopCount()
                  statement.
                  - ExtraSamples - Number of extra
                  samples to play after looping this wavelet.
                  - Flag - Sequencer flag to set after beginning
                  of the execution of this wavelet.
                  - FlagValue -
                  Value to set the internal sequencer flag to.
                  - EnableMarkers - Enable marker output.
                  - JumpMode - Controls branching upon the #DSP_TRIGGER_NEXT
                  trigger. There are two modes:
                    - #DSP_JUMP_IMMEDIATE - Jump to next wavelet as soon as trigger is detected.
                    - #DSP_JUMP_SEAMLESS - Wait for current wavelet
                  to finish before jumping to next wavelet. }
        @endrow
        @startrow
           @cell{ ModulationMode }
           @stackcell3{ #RF_MODULATION_I, #RF_MODULATION_Q, #RF_MODULATION_I_Q (default) }
        @endrow
        @startrow
           @cell{ Tone }
           @stackcell3{ #RF_TONE_1, #RF_TONE_2, #RF_TONE_BOTH }
        @endrow
      @endtable

      @par Context

      After sequence definition with DefineSequence().

      @par Errors

      - #ERR_INVALID_PARAMETER - An attempt is made to set
      a parameter to a value that is not valid for the specified pins.

      @par Examples

      @code
RF.DefineSetup ("MySetup", MySrcPins, RF_SOURCE_MOD);
RF.ResolveSetup("MySetup");
RF.DefineWaveform ("MyWave1", MySrcPins, 150MHz, 
 100kHz, RF_MODULATION_I_Q, RF_TONE_BOTH);
RF.DefineWaveform ("MyWave2", MySrcPins, 90MHz, 
 200kHz, RF_MODULATION_I_Q, RF_TONE_BOTH);
RF.DefineSequence("MySequence", MySrcPins, 150MHz, 200kHz,
    RF_MODULATION_I_Q, RF_TONE_BOTH);
DSPSequenceSetupStruct SeqSettings;
SeqSettings.WaveformName = "MyWave1";
SeqSettings.LoopCount = 2;
RF.AddSequenceWavelet ("MySequence", SeqSettings,
    RF_MODULATION_I_Q, RF_TONE_BOTH);
SeqSettings.WaveformName = "MyWave2";
SeqSettings.LoopCount = 1;
RF.AddSequenceWavelet ("MySequence", SeqSettings,
    RF_MODULATION_I_Q, RF_TONE_BOTH);
      @endcode

      @par See Also

      - DefineSequence() - Defines a SWG sequence.
      */
      static void AddSequenceWavelet (const StringS& Sequence, const DSPSequenceSetupStruct& Wavelet, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_BOTH);
      /**
      @par Synopsis

      - RF.DeleteSequence (Sequence);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ StringS Sequence }
           @cell{ I }
           @cell{ Sequence name }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
      @endtable

      @par Description

      Deletes the given sequence.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Sequence }
           @cell{ Sequence name }
        @endrow
      @endtable

      @par Context

      After sequence definition with DefineSequence().

      @par Errors

      - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid.

      @par Examples

      @code
RF.DefineSequence("MySequence", MySrcPins, 150MHz, 200kHz,
    RF_MODULATION_I_Q, RF_TONE_BOTH);
// . . .
RF.DeleteSequence ("MySequence");
      @endcode

      @par See Also

      - DefineSequence() - Defines a SWG sequence.
      */
      static void DeleteSequence (const StringS& Sequence);
      /** @} */
      /** @addtogroup RF_AWG
        @{
        */
      /**
      @par Synopsis

      - RF.SetAWGCommonModeOffset (Pins, Offset, ModulationMode, Tone);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ FloatM1D Offset }
           @cell{ I }
           @cell{ Common mode offset }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ @ref RFModulationModeS ModulationMode }
           @cell{ I }
           @stackcell3{ #RF_MODULATION_I, #RF_MODULATION_Q, #RF_MODULATION_I_Q }
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @emptycell
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ V,V,V}
        @endrow
        @startrow
           @cell{ @ref RFToneS Tone }
           @cell{ I }
           @stackcell3{ #RF_TONE_1, #RF_TONE_2, #RF_TONE_BOTH (default) }
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @emptycell
           @stackcell3{ X, , }
           @stackcell3{ X,X,X}
           @stackcell3{ V,V,V}
        @endrow
      @endtable

      @par Description

      Sets the AWG common mode offset in V on the given pins.
      
      SetAWGCommonModeOffset() and SetAWGGain() accepts user gain and DC offset values, and 
      programs the modulation AWG with the user provided values. 
      
      These APIs may be used to override the calibrated fullscale gain and DC offset values for the modulated RF source. 
      
      @note The Prepare() API sets the modulation AWG gain and DC offset to calibrated values based on the RF Carrier frequency.
      Therefore, SetAWGCommonModeOffset() and SetAWGGain() must be called after the Prepare() to override the calibrated values.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ Pin group consisting of RF pins. }
        @endrow
        @startrow
           @cell{ Offset }
           @cell{ Common mode offset in V. }
        @endrow
        @startrow
           @cell{ ModulationMode }
           @cell{ Optional modulation mode:
                  - #RF_MODULATION_I - apply only to I waveforms.
                  - #RF_MODULATION_Q - apply only to Q waveforms.
                  - #RF_MODULATION_I_Q - apply to both I and Q waveforms. }
        @endrow
        @startrow
           @cell{ Tone }
           @cell{ Optional tone selection (source pin only):
                  - #RF_TONE_1 - single tone or 1<sup>st</sup> tone when multi-tone.
                  - #RF_TONE_2 - 2<sup>nd</sup> tone when multi-tone.
                  - #RF_TONE_BOTH - use with dual tone (default). }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup and defined to use modulation.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      - #ERR_INVALID_PARAMETER - An attempt is made to set
      a parameter to a value that is not valid for the specified pins.

      - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to
      set a parameter to a value that is outside of the range for the specified pins.

      @par Examples

      @code
RF.SelectSetup("MySetup");
RF.SetSource (MySrcPins, -10.0dBm, 2.4GHz);
RF.Prepare ();
RF.StartAWG (MySrcPins, RF_MODULATION_I_Q, RF_TONE_BOTH);
// . . .
RF.SetAWGCommonModeOffset (MySrcPins, 1.2V,
    RF_MODULATION_I_Q, RF_TONE_BOTH);
      @endcode

      @par See Also

      - GetAWGCommonModeOffset() - Returns the AWG common mode offset.
      - Prepare() - Prepare AWG and DIG waveforms.
      - SetAWGGain() - Sets the AWG analog or digital gain. 
      */
      static void SetAWGCommonModeOffset (const PinML& Pins, const FloatM& Offset, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_BOTH);

      /** See @ref SetAWGCommonModeOffset() */
      static void SetAWGCommonModeOffset (const PinML& Pins, const FloatM1D& Offset, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_BOTH);
      /**
      @par Synopsis

      - RF.SetAWGGain (Pins, Gain, Type, ModulationMode, Tone);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ FloatM1D Gain }
           @cell{ I }
           @cell{ Gain }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ @ref DSPGainTypeS Type }
           @cell{ I }
           @stackcell3{ #DSP_ANALOG_GAIN, #DSP_DIGITAL_GAIN, #DSP_AUTO_GAIN }
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @emptycell
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ V,V,V}
        @endrow
        @startrow
           @cell{ @ref RFModulationModeS ModulationMode }
           @cell{ I }
           @stackcell3{ #RF_MODULATION_I, #RF_MODULATION_Q, #RF_MODULATION_I_Q }
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @emptycell
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ V,V,V}
        @endrow
        @startrow
           @cell{ @ref RFToneS Tone }
           @cell{ I }
           @stackcell3{ #RF_TONE_1, #RF_TONE_2, #RF_TONE_BOTH (default) }
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @emptycell
           @stackcell3{ X, , }
           @stackcell3{ X,X,X}
           @stackcell3{ V,V,V}
        @endrow
      @endtable

      @par Description

      Sets the AWG analog or digital gains on the given pins.
      
      SetAWGCommonModeOffset() and SetAWGGain() accepts user gain and DC offset values, and 
      programs the modulation AWG with the user provided values. 
      
      These APIs may be used to override the calibrated fullscale gain and DC offset values for the modulated RF source. 
      
      @note The Prepare() API sets the modulation AWG gain and DC offset to calibrated values based on the RF Carrier frequency.
      Therefore, SetAWGCommonModeOffset() and SetAWGGain() must be called after the Prepare() to override the calibrated values.
      
      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ Pin group consisting of RF pins. }
        @endrow
        @startrow
           @cell{ Gain }
           @cell{ Gain. }
        @endrow
        @startrow
           @cell{ Type   }
           @cell{ Gain type, see #DSP_GAIN_TYPE:
                  - #DSP_ANALOG_GAIN
                  - #DSP_DIGITAL_GAIN
                  - #DSP_AUTO_GAIN - not supported on DragonRF with Hummingbird }
        @endrow
        @startrow
           @cell{ ModulationMode }
           @cell{ Optional modulation mode:
                  - #RF_MODULATION_I - apply only to I waveforms.
                  - #RF_MODULATION_Q - apply only to Q waveforms.
                  - #RF_MODULATION_I_Q - apply to both I and Q waveforms. }
        @endrow
        @startrow
           @cell{ Tone }
           @cell{ Optional tone selection (source pin only):
                  - #RF_TONE_1 - single tone or 1<sup>st</sup> tone
                  when multi-tone.
                  - #RF_TONE_2 - 2<sup>nd</sup> tone when multi-tone.
                  - #RF_TONE_BOTH - use with dual tone (default). }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup and defined to use modulation.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      - #ERR_INVALID_PARAMETER - An attempt is made to set
      a parameter to a value that is not valid for the specified pins.

      - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to
      set a parameter to a value that is outside of the range for the specified pins.

      @par Examples

      @code
RF.SelectSetup("MySetup");
RF.SetSource (MySrcPins, -10.0dBm, 2.4GHz);
RF.Prepare ();
RF.StartAWG (MySrcPins, RF_MODULATION_I_Q, RF_TONE_BOTH);
// . . .
RF.SetAWGGain (MySrcPins, 0.85, DSP_ANALOG_GAIN,
    RF_MODULATION_I_Q, RF_TONE_BOTH);
      @endcode

      @par See Also

      - GetAWGGain() - Returns the AWG analog or digital gain.
      - Prepare() - Prepare AWG and DIG waveforms.
      - SetAWGCommonModeOffset() - Sets the AWG common mode offset.
      */
      static void SetAWGGain (const PinML& Pins, const FloatM& Gain, const DSPGainTypeS& Type, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_BOTH);

      /** See @ref SetAWGGain() */
      static void SetAWGGain (const PinML& Pins, const FloatM1D& Gain, const DSPGainTypeS& Type, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_BOTH);
      /** @} */
      /** @addtogroup RF_SEQ
      @{
      */      
      /**
      @par Synopsis

      - RF.SetAWGSequencerJump(Pins, Label, ModulationMode, Tone);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ StringM or StringM1D Label }
           @cell{ I }
           @cell{ Defined AWG sequence jump label }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ @ref RFModulationModeS ModulationMode }
           @cell{ I }
           @stackcell3{ #RF_MODULATION_I, #RF_MODULATION_Q, #RF_MODULATION_I_Q (default) }
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @emptycell
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ V,V,V}
        @endrow
        @startrow
           @cell{ @ref RFToneS Tone }
           @cell{ I }
           @stackcell3{ #RF_TONE_1, #RF_TONE_2, #RF_TONE_BOTH }
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @emptycell
           @stackcell3{ X, , }
           @stackcell3{ X,X,X}
           @stackcell3{ V,V,V}
        @endrow
      @endtable

      @par Description

    This specifies the modulation SWG WaveletName sequence label to jump to, the
    next time in the SWG sequence that a wavelet with EnableJump=true
    finishes execution.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ Pin group consisting of RF pins. }
        @endrow
        @startrow
           @cell{ Label }
           @cell{ Defined SWG sequence jump label }
        @endrow
        @startrow
           @cell{ ModulationMode }
           @cell{ Optional modulation mode:
                  - #RF_MODULATION_I - apply only to I waveforms.
                  - #RF_MODULATION_Q - apply only to Q waveforms.
                  - #RF_MODULATION_I_Q - apply to both I and Q waveforms (default) }
        @endrow
        @startrow
           @cell{ Tone }
           @cell{ Optional tone selection (source pin only):
                  - #RF_TONE_1 - single tone or 1<sup>st</sup> tone
                  when multi-tone.
                  - #RF_TONE_2 - 2<sup>nd</sup> tone when multi-tone.
                  - #RF_TONE_BOTH - use with dual tone (default). }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup and defined to use modulation.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      - #ERR_INVALID_PARAMETER - An attempt is made to set
      a parameter to a value that is not valid for the specified pins.

      - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to
      set a parameter to a value that is outside of the range for the specified pins.

      @par Examples

      @code
RF.SetAWGSequencerJump (MySrcPins, "JumpToHere", RF_MODULATION_I_Q, RF_TONE_BOTH);
      @endcode

      @par See Also

      - AddSequenceWavelet() - Defines a wavelet in the sequence, including the label.
      */
      static void SetAWGSequencerJump(const PinML& Pins, const StringM& Label, const RFModulationModeS& ModulationMode = RF_MODULATION_I_Q, const RFToneS& Tone = RF_TONE_BOTH);
      /** See @ref SetAWGSequencerJump() */
      static void SetAWGSequencerJump(const PinML& Pins, const StringM1D& Label, const RFModulationModeS& ModulationMode = RF_MODULATION_I_Q, const RFToneS& Tone = RF_TONE_BOTH);
      /** @} */
      /** @addtogroup RF_AWG
      @{
      */
      /**
      @par Synopsis

      - RF.ConnectAWG (Pins, ModulationMode, Tone);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ @ref RFModulationModeS ModulationMode }
           @cell{ I }
           @stackcell3{ #RF_MODULATION_I, #RF_MODULATION_Q, #RF_MODULATION_I_Q }
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{  , ,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ V,V,V}
        @endrow
        @startrow
           @cell{ @ref RFToneS Tone }
           @cell{ I }
           @stackcell3{ #RF_TONE_1, #RF_TONE_2, #RF_TONE_BOTH (default) }
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X, , }
           @stackcell3{ X,X,X}
           @stackcell3{ V,V,V}
        @endrow
      @endtable

      @par Description

      Establishes the AWG system coax connections to their respective generators on the given pins.


      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ Pin group consisting of RF pins. }
        @endrow
        @startrow
           @cell{ ModulationMode }
           @cell{ Modulation mode:
                  - #RF_MODULATION_I - apply only to I waveforms.
                  - #RF_MODULATION_Q - apply only to Q waveforms.
                  - #RF_MODULATION_I_Q - apply to both I and Q waveforms.}
        @endrow
        @startrow
           @cell{ Tone }
           @cell{ Optional tone selection (source pin only):
                  - #RF_TONE_1 - single tone or 1<sup>st</sup> tone
                  when multi-tone.
                  - #RF_TONE_2 - 2<sup>nd</sup> tone when multi-tone.
                  - #RF_TONE_BOTH - use with dual tone (default).}
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup and defined to use modulation.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      - #ERR_INVALID_PARAMETER - An attempt is made to set
      a parameter to a value that is not valid for the specified pins.

      @par Examples

      @code
RF.DefineSetup ("MySetup", MySrcPins, RF_SOURCE_MOD);
RF.ResolveSetup("MySetup");
// . . .
RF.SelectSetup("MySetup");
RF.ConnectAWG (MySrcPins, RF_MODULATION_I_Q, RF_TONE_BOTH);
      @endcode

      @par See Also
      - DisconnectAWG() - Disconnect AWG channels from generators.
      - DefineSetup() - Creates new setup (if not created yet) and add the pins definition.
      */
      static void ConnectAWG (const PinML& Pins, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_BOTH);
      /**
      @par Synopsis

      - RF.DisconnectAWG (Pins, ModulationMode, Tone);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ @ref RFModulationModeS ModulationMode }
           @cell{ I }
           @stackcell3{ #RF_MODULATION_I, #RF_MODULATION_Q, #RF_MODULATION_I_Q (default) }
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{  , ,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ V,V,V}
        @endrow
        @startrow
           @cell{ @ref RFToneS Tone }
           @cell{ I }
           @stackcell3{ #RF_TONE_1, #RF_TONE_2, #RF_TONE_BOTH (default) }
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X, , }
           @stackcell3{ X,X,X}
           @stackcell3{ V,V,V}
        @endrow
      @endtable

      @par Description

      Disconnects the AWG coax outputs from their respective generators on the given pins.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ Pin group consisting of RF pins. }
        @endrow
        @startrow
           @cell{ ModulationMode }
           @cell{ Optional modulation mode:
                  - #RF_MODULATION_I - apply only to I waveforms.
                  - #RF_MODULATION_Q - apply only to Q waveforms.
                  - #RF_MODULATION_I_Q - apply to both I and Q waveforms (default). }
        @endrow
        @startrow
           @cell{ Tone }
           @cell{ Optional tone selection (source pin only):
                  - #RF_TONE_1 - single tone or 1<sup>st</sup> tone
                  when multi-tone.
                  - #RF_TONE_2 - 2<sup>nd</sup> tone when multi-tone.
                  - #RF_TONE_BOTH - use with dual tone (default).}
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup and defined to use modulation.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      @par Examples

      @code
RF.DefineSetup ("MySetup", MySrcPins, RF_SOURCE_MOD);
RF.ResolveSetup("MySetup");
// . . .
RF.SelectSetup("MySetup");
RF.ConnectAWG (MySrcPins, RF_MODULATION_I_Q, RF_TONE_BOTH);
// . . .
RF.DisconnectAWG (MySrcPins);
      @endcode

      @par See Also

      - ConnectAWG() - Connects AWG channels to generators.
      */
      static void DisconnectAWG (const PinML& Pins, const RFModulationModeS& ModulationMode = RF_MODULATION_I_Q, const RFToneS& Tone = RF_TONE_BOTH);
      /** @} */
      /** @addtogroup RF_MARKER
        @{
        */
      /**
      @par Synopsis

      - RF.EnableAWGMarker (Pins, Marker, ModulationMode, Tone = RF_TONE_BOTH);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ @ref DSPMarkerS Marker }
           @cell{ I }
           @stackcell3{ #DSP_MARKER_1, #DSP_MARKER_2, #DSP_MARKER_ALL }
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ V,V,V}
        @endrow
        @startrow
           @cell{ @ref RFModulationModeS ModulationMode }
           @cell{ I }
           @stackcell3{ #RF_MODULATION_I, #RF_MODULATION_Q, #RF_MODULATION_I_Q (default) }
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ V,V,V}
        @endrow
        @startrow
           @cell{ @ref RFToneS Tone }
           @cell{ I }
           @stackcell3{ #RF_TONE_1, #RF_TONE_2, #RF_TONE_BOTH }
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X, , }
           @stackcell3{ X,X,X}
           @stackcell3{ V,V,V}
        @endrow
      @endtable

      @par Description

      Enables the AWG markers for the given pins.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ Pin group consisting of RF pins. }
        @endrow
        @startrow
           @cell{ Marker }
           @cell{ Marker:
                  - #DSP_MARKER_1
                  - #DSP_MARKER_2
                  - #DSP_MARKER_ALL }
        @endrow
        @startrow
           @cell{ ModulationMode }
           @cell{ Modulation mode:
                  - #RF_MODULATION_I - apply only to I waveforms.
                  - #RF_MODULATION_Q - apply only to Q waveforms.
                  - #RF_MODULATION_I_Q - apply to both I and Q waveforms (default) }
        @endrow
        @startrow
           @cell{ Tone }
           @cell{ Optional tone selection:
                  - #RF_TONE_1 - single tone or 1<sup>st</sup> tone when multi-tone (default).
                  - #RF_TONE_2 - 2<sup>nd</sup> tone when multi-tone.
                  - #RF_TONE_BOTH - use in dual tone mode }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup and defined to use modulation.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      - #ERR_INVALID_PARAMETER - An attempt is made to set
      a parameter to a value that is not valid for the specified pins.

      @par Examples

      @code
RF.EnableAWGMarker (MySrcPins, DSP_MARKER_1, RF_MODULATION_I_Q, RF_TONE_BOTH);
      @endcode

      @par See Also

      - DisableAWGMarker() - Disables AWG markers.
      - LoadAWGMarkers() - Load AWG markers.
      */
      static void EnableAWGMarker (const PinML& Pins, const DSPMarkerS& Marker, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_BOTH);
      /**
      @par Synopsis

      - RF.DisableAWGMarker (Pins, Marker, ModulationMode, Tone = RF_TONE_BOTH);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ @ref DSPMarkerS Marker }
           @cell{ I }
           @stackcell3{ #DSP_MARKER_1, #DSP_MARKER_2, #DSP_MARKER_ALL }
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ V,V,V}
        @endrow
        @startrow
           @cell{ @ref RFModulationModeS ModulationMode }
           @cell{ I }
           @stackcell3{ #RF_MODULATION_I, #RF_MODULATION_Q, #RF_MODULATION_I_Q (default) }
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ V,V,V}
        @endrow
        @startrow
           @cell{ @ref RFToneS Tone }
           @cell{ I }
           @stackcell3{ #RF_TONE_1, #RF_TONE_2, #RF_TONE_BOTH }
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X, , }
           @stackcell3{ X,X,X}
           @stackcell3{ V,V,V}
        @endrow
      @endtable

      @par Description

      Disables the AWG markers for the given pins.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ Pin group consisting of RF pins. }
        @endrow
        @startrow
           @cell{ Marker }
           @cell{ Marker:
                  - #DSP_MARKER_1
                  - #DSP_MARKER_2
                  - #DSP_MARKER_ALL }
        @endrow
        @startrow
           @cell{ ModulationMode }
           @cell{ Modulation mode:
                  - #RF_MODULATION_I - apply only to I waveforms.
                  - #RF_MODULATION_Q - apply only to Q waveforms.
                  - #RF_MODULATION_I_Q - apply to both I and Q waveforms (default) }
        @endrow
        @startrow
           @cell{ Tone }
           @cell{ Optional tone selection:
                  - #RF_TONE_1 - single tone or 1<sup>st</sup> tone when multi-tone (default).
                  - #RF_TONE_2 - 2<sup>nd</sup> tone when multi-tone.
                  - #RF_TONE_BOTH - use in dual tone mode }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup and defined to use modulation.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      - #ERR_INVALID_PARAMETER - An attempt is made to set
      a parameter to a value that is not valid for the specified pins.

      @par Examples

      @code
RF.DisableAWGMarker (MySrcPins, DSP_MARKER_1, RF_MODULATION_I_Q, RF_TONE_BOTH);
      @endcode

      @par See Also

      - EnableAWGMarker() - Enables AWG markers.
      - LoadAWGMarkers() - Load AWG markers.
      */
      static void DisableAWGMarker (const PinML& Pins, const DSPMarkerS& Marker, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_BOTH);
      /**
      @par Synopsis

      - RF.GetAWGMarkerState (Pins, Marker, ModulationMode, Tone = RF_TONE_BOTH);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ @ref DSPMarkerS Marker }
           @cell{ I }
           @stackcell3{ #DSP_MARKER_1, #DSP_MARKER_2, #DSP_MARKER_ALL }
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ V,V,V}
        @endrow
        @startrow
           @cell{ @ref RFModulationModeS ModulationMode }
           @cell{ I }
           @stackcell3{ #RF_MODULATION_I, #RF_MODULATION_Q, #RF_MODULATION_I_Q (default) }
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ V,V,V}
        @endrow
        @startrow
           @cell{ @ref RFToneS Tone }
           @cell{ I }
           @stackcell3{ #RF_TONE_1, #RF_TONE_2, #RF_TONE_BOTH }
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X, , }
           @stackcell3{ X,X,X}
           @stackcell3{ V,V,V}
        @endrow
        @startrow
           @header{ Return }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ BoolM1D }
           @cell{ O }
           @cell{ True if enabled; false if disabled }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
      @endtable

      @par Description

      Returns the AWG markers state for the given pins.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ Pin group consisting of RF pins. }
        @endrow
        @startrow
           @cell{ Marker }
           @cell{ Marker:
                  - #DSP_MARKER_1
                  - #DSP_MARKER_2
                  - #DSP_MARKER_ALL }
        @endrow
        @startrow
           @cell{ ModulationMode }
           @cell{ Modulation mode:
                  - #RF_MODULATION_I - apply only to I waveforms.
                  - #RF_MODULATION_Q - apply only to Q waveforms.
                  - #RF_MODULATION_I_Q - apply to both I and Q waveforms (default) }
        @endrow
        @startrow
           @cell{ Tone }
           @cell{ Optional tone selection:
                  - #RF_TONE_1 - single tone or 1<sup>st</sup> tone when multi-tone (default).
                  - #RF_TONE_2 - 2<sup>nd</sup> tone when multi-tone.
                  - #RF_TONE_BOTH - use in dual tone mode }
        @endrow
        @startrow
           @cell{ Return }
           @cell{ True if enabled; false if disabled }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup and defined to use modulation.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid for the specified pins.

      @par Examples

      @code
BoolM1D MarkersOn = RF.GetAWGMarkerState (MyPins, DSP_MARKER_1, 
                    RF_MODULATION_I_Q, RF_TONE_BOTH);
      @endcode

      @par See Also

      - EnableAWGMarker() - Enables AWG markers.
      - DisableAWGMarker() - Disables AWG markers.
      */
      static BoolM1D GetAWGMarkerState (const PinML& Pins, const DSPMarkerS& Marker, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_1);
      /**
      @par Synopsis

      - RF.LoadAWGMarkers (Wave, Pins, Data, ModulationMode, Tone = RF_TONE_BOTH);
      - RF.LoadAWGMarkers (Wave, Pins, Marker, Data, ModulationMode, Tone = RF_TONE_BOTH);
      - RF.LoadAWGMarkers (Wave, Pins, Data, SingleShot, ModulationMode, Tone = RF_TONE_BOTH);
      - RF.LoadAWGMarkers (Wave, Pins, Marker, Data, SingleShot, ModulationMode, Tone = RF_TONE_BOTH);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ StringS Wave }
           @cell{ I }
           @cell{ Waveform name }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ @ref DSPMarkerS Marker }
           @cell{ I }
           @stackcell3{ #DSP_MARKER_1, #DSP_MARKER_2, #DSP_MARKER_ALL }
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ V,V,V}
        @endrow
        @startrow
           @cell{ UnsignedM2D Data }
           @cell{ I }
           @cell{ Marker data }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ BoolS SingleShot }
           @cell{ I }
           @cell{ Once only or each time through waveform }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ @ref RFModulationModeS ModulationMode }
           @cell{ I }
           @stackcell3{ #RF_MODULATION_I, #RF_MODULATION_Q, #RF_MODULATION_I_Q (default) }
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ V,V,V}
        @endrow
        @startrow
           @cell{ @ref RFToneS Tone }
           @cell{ I }
           @stackcell3{ #RF_TONE_1, #RF_TONE_2, #RF_TONE_BOTH }
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X, , }
           @stackcell3{ X,X,X}
           @stackcell3{ V,V,V}
        @endrow
      @endtable

      @par Description

      Loads waveform marker data into the AWG memory.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Wave }
           @cell{ Waveform name. }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ Pin group consisting of RF pins. }
        @endrow
        @startrow
           @cell{ Marker }
           @cell{ Marker:
                  - #DSP_MARKER_1
                  - #DSP_MARKER_2
                  - #DSP_MARKER_ALL }
        @endrow
        @startrow
           @cell{ Data }
           @cell{ Marker data. }
        @endrow
        @startrow
           @cell{ SingleShot }
           @cell{ Source the marker only once if true. }
        @endrow
        @startrow
           @cell{ ModulationMode }
           @cell{ Modulation mode:
                  - #RF_MODULATION_I - apply only to I waveforms.
                  - #RF_MODULATION_Q - apply only to Q waveforms.
                  - #RF_MODULATION_I_Q - apply to both I and Q waveforms (default) }
        @endrow
        @startrow
           @cell{ Tone }
           @cell{ Optional tone selection:
                  - #RF_TONE_1 - single tone or 1<sup>st</sup> tone when multi-tone (default).
                  - #RF_TONE_2 - 2<sup>nd</sup> tone when multi-tone.
                  - #RF_TONE_BOTH - use in dual tone mode }
        @endrow
      @endtable

      @par Errors

      - #ERR_INVALID_PARAMETER - An attempt is made to set
      a parameter to a value that is not valid for the specified pins.

      @par Examples

      @code
UnsignedM2D MyData;
RF.LoadAWGMarkers ("MyWave", MySrcPins, DSP_MARKER_1, MyData, RF_MODULATION_I_Q, RF_TONE_BOTH);
RF.LoadAWGMarkers (MyWave, MyPins, MyData, RF_MODULATION_I_Q, RF_TONE_BOTH);
RF.LoadAWGMarkers (MyWave, MyPins, DSP_MARKER_1, MyData, RF_MODULATION_I_Q, RF_TONE_BOTH);
RF.LoadAWGMarkers (MyWave, MyPins, MyData, true, RF_MODULATION_I_Q, RF_TONE_BOTH);
RF.LoadAWGMarkers (MyWave, MyPins, DSP_MARKER_1, MyData, true, RF_MODULATION_I_Q, RF_TONE_BOTH);
      @endcode

      @par See Also

      - EnableAWGMarker() - Enables AWG markers.
      - ClearAWGMarker() - clears marker memory
      */
      static void LoadAWGMarkers (const StringS& Wave, const PinML& Pins, const UnsignedM2D& Data, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_BOTH);

      /** See @ref LoadAWGMarkers() */
      static void LoadAWGMarkers (const StringS& Wave, const PinML& Pins, const DSPMarkerS& Marker, const UnsignedM2D& Data, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_BOTH);

      /** See @ref LoadAWGMarkers() */
      static void LoadAWGMarkers (const StringS& Wave, const PinML& Pins, const UnsignedM2D& Data, const BoolS SingleShot, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_BOTH);

      /** See @ref LoadAWGMarkers() */
      static void LoadAWGMarkers (const StringS& Wave, const PinML& Pins, const DSPMarkerS& Marker, const UnsignedM2D& Data, const BoolS SingleShot, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_BOTH);
      /**
      @par Synopsis

      - RF.ClearAWGMarker (Wave, Pins, Marker, ModulationMode, Tone = RF_TONE_BOTH);
      - RF.ClearAWGMarker (Wave, Pins, ModulationMode, Tone = RF_TONE_BOTH);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ StringS Wave }
           @cell{ I }
           @cell{ Waveform name }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ @ref DSPMarkerS Marker }
           @cell{ I }
           @stackcell3{ #DSP_MARKER_1, #DSP_MARKER_2, #DSP_MARKER_ALL }
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ V,V,V}
        @endrow
        @startrow
           @cell{ @ref RFModulationModeS ModulationMode }
           @cell{ I }
           @stackcell3{ #RF_MODULATION_I, #RF_MODULATION_Q, #RF_MODULATION_I_Q (default) }
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ V,V,V}
        @endrow
        @startrow
           @cell{ @ref RFToneS Tone }
           @cell{ I }
           @stackcell3{ #RF_TONE_1, #RF_TONE_2, #RF_TONE_BOTH }
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X, , }
           @stackcell3{ X,X,X}
           @stackcell3{ V,V,V}
        @endrow
      @endtable

      @par Description

      Clear specified waveform marker data from the AWG memory.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Wave }
           @cell{ Waveform name. }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ Pin group consisting of RF pins. }
        @endrow
        @startrow
           @cell{ Marker }
           @cell{ Marker:
                  - #DSP_MARKER_1
                  - #DSP_MARKER_2
                  - #DSP_MARKER_ALL }
        @endrow
        @startrow
           @cell{ ModulationMode }
           @cell{ Modulation mode:
                  - #RF_MODULATION_I - apply only to I waveforms.
                  - #RF_MODULATION_Q - apply only to Q waveforms.
                  - #RF_MODULATION_I_Q - apply to both I and Q waveforms (default) }
        @endrow
        @startrow
           @cell{ Tone }
           @cell{ Optional tone selection:
                  - #RF_TONE_1 - single tone or 1<sup>st</sup> tone when multi-tone (default).
                  - #RF_TONE_2 - 2<sup>nd</sup> tone when multi-tone.
                  - #RF_TONE_BOTH - use in dual tone mode }
        @endrow
      @endtable

      @par Errors

      - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid for the specified pins.

      @par Examples

      @code
RF.ClearAWGMarker (MyWave, MyPins, DSP_MARKER_1, RF_MODULATION_I_Q, RF_TONE_BOTH);
RF.ClearAWGMarker (MyWave, MyPins, RF_MODULATION_I_Q, RF_TONE_BOTH);
      @endcode

      @par See Also

      - LoadAWGMarkers() -  Loads waveform marker data into the AWG memory.
      */
      static void ClearAWGMarker (const StringS& Wave, const PinML& Pins, const DSPMarkerS& Marker, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_BOTH);

      /** See @ref ClearAWGMarker() */
      static void ClearAWGMarker (const StringS& Wave, const PinML& Pins, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_BOTH);
      /** @} */
      /** @addtogroup RF_AWG
        @{
        */
      /**
      @par Synopsis

      - RF.SelectWaveform (Wave, Pins, ModulationMode, Tone);
      - RF.SelectWaveform (Wave, Pins, Offset, Samples , ModulationMode, Tone);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ StringS Wave }
           @cell{ I }
           @cell{ Waveform name }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ Pins }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ UnsignedS Offset }
           @cell{ I }
           @cell{ Offset from beginning of waveform }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ UnsignedS Samples }
           @cell{ I }
           @cell{ Number of samples }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ @ref RFModulationModeS ModulationMode }
           @cell{ I }
           @stackcell3{ #RF_MODULATION_I, #RF_MODULATION_Q, #RF_MODULATION_I_Q }
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ V,V,V}
        @endrow
        @startrow
           @cell{ @ref RFToneS Tone }
           @cell{ I }
           @stackcell3{ #RF_TONE_1, #RF_TONE_2, #RF_TONE_BOTH (default) }
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X, , }
           @stackcell3{ X,X,X}
           @stackcell3{ V,V,V}
        @endrow
      @endtable

      @par Description

      Selects any previously defined AWG waveforms. This statement must 
      be followed by Prepare().

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Wave }
           @cell{ Waveform name. }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ Waveform pins. }
        @endrow
        @startrow
           @cell{ Offset }
           @cell{ Optional offset from beginning of waveform. }
        @endrow
        @startrow
           @cell{ Samples }
           @cell{ Optional number of samples. }
        @endrow
        @startrow
           @cell{ ModulationMode }
           @cell{ Optional modulation mode:
                  - #RF_MODULATION_I - apply only to I waveforms.
                  - #RF_MODULATION_Q - apply only to Q waveforms.
                  - #RF_MODULATION_I_Q - apply to both I and Q waveforms. }
        @endrow
        @startrow
           @cell{ Tone }
           @cell{ Optional tone selection (source pin only):
                  - #RF_TONE_1 - single tone or 1<sup>st</sup> tone when multi-tone.
                  - #RF_TONE_2 - 2<sup>nd</sup> tone when multi-tone.
                  - #RF_TONE_BOTH - use with dual tone (default). }
        @endrow
      @endtable

      @par Context

      After waveform definition with @ref DefineWaveform(), @ref DefineComplexWaveform() or @ref DefineSineWaveform().

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

      @par Examples

      @code
RF.SelectSetup("MySetup");
RF.SetSource (MySrcPins, -10.0dBm, 2.4GHz);
RF.SelectWaveform("MyWave", MySrcPins, RF_MODULATION_I_Q, RF_TONE_BOTH);
RF.SetMeasure (MyMsrPins, RF_SCALAR, -10.0dBm, 2.4GHz, 10.0kHz);
RF.Prepare ();
      @endcode

      @par See Also

      - DefineWaveform() - Defines a waveform for modulation.
      - DefineComplexWaveform() - Defines a complex waveform for modulation.
      - DefineSineWaveform() - Defines a sine waveform for modulation.
      */
      static void SelectWaveform (const StringS& Wave, const PinML& Pins, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_BOTH);

      /** See @ref SelectWaveform() */
      static void SelectWaveform (const StringS& Wave, const PinML& Pins, const UnsignedS& Offset, const UnsignedS& Samples, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_BOTH);
      /**
      @par Synopsis

      - RF.StartAWG (Pins, ModulationMode, Tone);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ @ref RFModulationModeS ModulationMode }
           @cell{ I }
           @stackcell3{ #RF_MODULATION_I, #RF_MODULATION_Q, #RF_MODULATION_I_Q }
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ V,V,V}
        @endrow
        @startrow
           @cell{ @ref RFToneS Tone }
           @cell{ I }
           @stackcell3{ #RF_TONE_1, #RF_TONE_2, #RF_TONE_BOTH (default) }
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X, , }
           @stackcell3{ X,X,X}
           @stackcell3{ V,V,V}
        @endrow
      @endtable

      @par Description

      Starts playing AWG modulation waveforms on the given pins. If
      no syncref is provided the start is immediate. Waveforms have
      to be previously defined, selected and prepared.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ Pin group consisting of RF pins. }
        @endrow
        @startrow
           @cell{ ModulationMode }
           @cell{ Optional modulation mode:
                  - #RF_MODULATION_I - apply only to I waveforms.
                  - #RF_MODULATION_Q - apply only to Q waveforms.
                  - #RF_MODULATION_I_Q - apply to both I and Q waveforms. }
        @endrow
        @startrow
           @cell{ Tone }
           @cell{ Optional tone selection (source pin only):
                  - #RF_TONE_1 - single tone or 1<sup>st</sup> tone when multi-tone.
                  - #RF_TONE_2 - 2<sup>nd</sup> tone when multi-tone.
                  - #RF_TONE_BOTH - use with dual tone (default).}
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup and defined to use modulation.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      - #ERR_INVALID_PARAMETER - An attempt is made to set
      a parameter to a value that is not valid for the specified pins.

      @par Examples

      @code
RF.DefineSetup ("MySetup", MySrcPins, RF_SOURCE_MOD);
RF.DefineSetup ("MySetup", MyMsrPins, RF_MEASURE);
RF.ResolveSetup("MySetup");
RF.DefineWaveform ("MyWave", MySrcPins, 150MHz,
 100kHz, RF_MODULATION_I_Q, RF_TONE_BOTH);
FloatM1D SrcIData, SrcQData; // 1 set of data per site (for I and Q)
RF.LoadWaveform ("MyWave", SrcIData, SrcQData);
// . . .
RF.SelectSetup("MySetup");
RF.SetSource (MySrcPins, -10.0dBm, 2.4GHz);
RF.SelectWaveform("MyWave", MySrcPins, RF_MODULATION_I_Q, RF_TONE_BOTH);
RF.SetMeasure (MyMsrPins, RF_SCALAR, -10.0dBm, 2.4GHz, 10.0kHz);
RF.Prepare ();
RF.StartAWG (MySrcPins, RF_MODULATION_I_Q, RF_TONE_BOTH);
      @endcode

      @par See Also

      - Prepare() - Prepare AWG and DIG waveforms.
      - StopAWG() - Stops running waveforms.
      */
      static void StartAWG (const PinML& Pins, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_BOTH);
      /**
      @par Synopsis

      - RF.StopAWG (Pins, ModulationMode, Tone);
      - RF.StopAWG (Pins, HoldLastValue, ModulationMode, Tone);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ BoolM HoldLastValue }
           @cell{ I }
           @cell{ true or false (default) }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ @ref RFModulationModeS ModulationMode }
           @cell{ I }
           @stackcell3{ #RF_MODULATION_I, #RF_MODULATION_Q, #RF_MODULATION_I_Q }
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ V,V,V}
        @endrow
        @startrow
           @cell{ @ref RFToneS Tone }
           @cell{ I }
           @stackcell3{ #RF_TONE_1, #RF_TONE_2, #RF_TONE_BOTH (default) }
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X, , }
           @stackcell3{ X,X,X}
           @stackcell3{ V,V,V}
        @endrow
      @endtable

      @par Description

      Stops currently running AWG waveforms on the given pins.

      @note
      StartAWG() and StopAWG() shall be called within the same RF source setup otherwise the started AWG may not be stopped.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ Pin group consisting of RF pins. }
        @endrow
        @startrow
           @cell{ HoldLastValue }
           @cell{ True means the last value of the AWG is held when the AWG is stopped.
                  False means the AWG output goes to zero when stopped (default).}
        @endrow
        @startrow
           @cell{ ModulationMode }
           @cell{ Modulation mode:
                  - #RF_MODULATION_I - apply only to I waveforms.
                  - #RF_MODULATION_Q - apply only to Q waveforms.
                  - #RF_MODULATION_I_Q - apply to both I and Q waveforms }
        @endrow
        @startrow
           @cell{ Tone }
           @cell{ Optional tone selection (source pin only):
                  - #RF_TONE_1 - single tone or 1<sup>st</sup> tone
                  when multi-tone.
                  - #RF_TONE_2 - 2<sup>nd</sup> tone when multi-tone.
                  - #RF_TONE_BOTH - use with dual tone (default). }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup and defined to use modulation.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      @par Examples

      @code
RF.SelectSetup("MySetup");
RF.SelectWaveform("MyWave", MySrcPins, RF_MODULATION_I_Q, RF_TONE_BOTH);
RF.SetSource (MySrcPins, -10.0dBm, 2.4GHz);
RF.Prepare ();
RF.StartAWG (MySrcPins, RF_MODULATION_I_Q, RF_TONE_BOTH);
// . . .
RF.StopAWG (MySrcPins, RF_MODULATION_I_Q, RF_TONE_BOTH);
      @endcode

      @par See Also
      - StartAWG() - Starts AWG waveforms.
      - 
      */
      static void StopAWG (const PinML& Pins, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_BOTH);
      /** See @ref StopAWG() */
      static void StopAWG (const PinML& Pins, const BoolM& HoldLastValue, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_BOTH);

      /**
      @par Synopsis

      - RF.SetAWGStaticDCOnStop (Pins, DCValue, Mode, Tone);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ Pins }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ FloatM DCValue }
           @cell{ I }
           @cell{ static DC value }
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ V,V}
        @endrow
        @startrow
           @cell{ @ref RFModulationModeS ModulationMode }
           @cell{ I }
           @stackcell2{ #RF_MODULATION_I, #RF_MODULATION_Q }
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ V,V}
        @endrow
         @startrow
           @cell{ @ref RFToneS Tone }
           @cell{ I }
           @stackcell3{ #RF_TONE_1, #RF_TONE_2, #RF_TONE_BOTH }
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X, , }
           @stackcell3{ X,X,X}
           @stackcell3{ V,V,V}
        @endrow
      @endtable

      @par Description

      Sets Static DC value to be sourced at the end of a pattern.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ RF Pins }
        @endrow
        @startrow
           @cell{ DCValue }
           @cell{ Static DC value to output when pattern stops. }
        @endrow
        @startrow
           @cell{ ModulationMode }
           @cell{ Modulation mode:
                  - #RF_MODULATION_I - apply only to I waveforms.
                  - #RF_MODULATION_Q - apply only to Q waveforms. }
        @endrow
        @startrow
           @cell{ Tone }
           @cell{ Optional tone selection (source pin only):
                  - #RF_TONE_1 - single tone or 1<sup>st</sup> tone when multi-tone.
                  - #RF_TONE_2 - 2<sup>nd</sup> tone when multi-tone.
                  - #RF_TONE_BOTH - use with dual tone (default). }
        @endrow
      @endtable

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

      - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid.

      @par Examples

      @code
RF.DefineSetup ("MySetup", MySrcPins, RF_SOURCE_MOD);
RF.ResolveSetup("MySetup");
RF.DefineWaveform ("MyWave", MySrcPins, 150MHz, 100kHz,
        RF_MODULATION_I_Q, RF_TONE_BOTH);
// . . .
RF.SetAWGStaticDCOnStop (MySrcPins, 0.5, RF_MODULATION_I, RF_TONE_1);
      @endcode

      @par See Also

      - StopAWG() - Stops the waveform modulation.
      */
      static void SetAWGStaticDCOnStop (const PinML& Pins, const FloatM& value, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_BOTH);
      /** @} */
      /** @addtogroup RF_SRC_GET
      @{
      */

      /**
      @par Synopsis

      - SampleRate = RF.GetWaveformSampleRate (Wave, ModulationMode, Tone);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ StringS Wave }
           @cell{ I }
           @cell{ Waveform name }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ @ref RFModulationModeS ModulationMode }
           @cell{ I }
           @stackcell2{ #RF_MODULATION_I, #RF_MODULATION_Q }
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @emptycell
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ V,V}
        @endrow
         @startrow
           @cell{ @ref RFToneS Tone }
           @cell{ I }
           @stackcell2{ #RF_TONE_1, #RF_TONE_2 }
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @emptycell
           @stackcell2{ X, }
           @stackcell2{ X,X}
           @stackcell2{ V,V}
        @endrow
       @startrow
           @header{ Return }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ FloatM }
           @cell{ O }
           @cell{ Sample rate in Hz }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
      @endtable

      @par Description

      Returns the waveform sample rate in Hz.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Wave }
           @cell{ Waveform name. }
        @endrow
        @startrow
           @cell{ ModulationMode }
           @cell{ Modulation mode:
                  - #RF_MODULATION_I - apply only to I waveforms.
                  - #RF_MODULATION_Q - apply only to Q waveforms. }
        @endrow
        @startrow
           @cell{ Tone }
           @cell{ Optional tone selection (source pin only):
                  - #RF_TONE_1 - single tone or 1<sup>st</sup> tone when multi-tone (default).
                  - #RF_TONE_2 - 2<sup>nd</sup> tone when multi-tone. }
        @endrow
        @startrow
           @cell{ Return }
           @cell{ Waveform sample rate in Hz. }
        @endrow
      @endtable

      @par Errors

      - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid.

      @par Examples

      @code
RF.DefineSetup ("MySetup", MySrcPins, RF_SOURCE_MOD);
RF.ResolveSetup("MySetup");
RF.DefineWaveform ("MyWave", MySrcPins, 150MHz, 100kHz,
        RF_MODULATION_I_Q, RF_TONE_BOTH);
// . . .
FloatM Rate = RF.GetWaveformSampleRate ("MyWave", RF_MODULATION_I);
      @endcode

      @par See Also

      - DefineWaveform() - Defines a waveform for modulation.
      - SetWaveformSampleRate() - Sets the AWG sample rate.
      */
      static FloatM GetWaveformSampleRate (const StringS& Wave, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_1);
      /**
      @par Synopsis

      - Frequency = RF.GetWaveformFilterFrequency (Wave, ModulationMode, Tone);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ StringS Wave }
           @cell{ I }
           @cell{ Waveform name }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ @ref RFModulationModeS ModulationMode }
           @cell{ I }
           @stackcell2{ #RF_MODULATION_I, #RF_MODULATION_Q }
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @emptycell
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ V,V}
        @endrow
        @startrow
           @cell{ @ref RFToneS Tone }
           @cell{ I }
           @stackcell2{ #RF_TONE_1, #RF_TONE_2 }
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @emptycell
           @stackcell2{ X, }
           @stackcell2{ X,X}
           @stackcell2{ V,V}
        @endrow
        @startrow
           @header{ Return }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ FloatM }
           @cell{ O }
           @cell{ Filter cut off frequency in Hz }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
      @endtable

      @par Description

      Returns the waveform low pass filter cut off frequency in Hz.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Wave }
           @cell{ Waveform name. }
        @endrow
        @startrow
           @cell{ ModulationMode }
           @cell{ Modulation mode:
                  - #RF_MODULATION_I - apply only to I waveforms.
                  - #RF_MODULATION_Q - apply only to Q waveforms. }
        @endrow
        @startrow
           @cell{ Tone }
           @cell{ Optional tone selection (source pin only):
                  - #RF_TONE_1 - single tone or 1<sup>st</sup> tone when multi-tone (default).
                  - #RF_TONE_2 - 2<sup>nd</sup> tone when multi-tone. }
        @endrow
        @startrow
           @cell{ Return }
           @cell{ Waveform low pass filter cut off frequency in Hz. }
        @endrow
      @endtable

      @par Errors

      - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid.

      @par Examples

      @code
RF.DefineSetup ("MySetup", MySrcPins, RF_SOURCE_MOD);
RF.ResolveSetup("MySetup");
RF.DefineWaveform ("MyWave", MySrcPins, 150MHz, 100kHz,
        RF_MODULATION_I_Q, RF_TONE_BOTH);
// . . .
FloatM Frequency = RF.GetWaveformFilterFrequency ("MyWave",
 RF_MODULATION_I, RF_TONE_1);
      @endcode

      @par See Also

      - DefineWaveform() - Defines a waveform for modulation.
      - SetWaveformFilterFrequency() - Sets the waveform filter frequency.
      */
      static FloatM GetWaveformFilterFrequency (const StringS& Wave, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_1);
      /**
      @par Synopsis

      - SampleRate = RF.GetWaveformMaxVoltage (Wave, ModulationMode, Tone);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ StringS Wave }
           @cell{ I }
           @cell{ Waveform name }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ @ref RFModulationModeS ModulationMode }
           @cell{ I }
           @stackcell2{ #RF_MODULATION_I, #RF_MODULATION_Q }
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @emptycell
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ V,V}
        @endrow
        @startrow
           @cell{ @ref RFToneS Tone }
           @cell{ I }
           @stackcell2{ #RF_TONE_1, #RF_TONE_2 }
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @emptycell
           @stackcell2{ X, }
           @stackcell2{ X,X}
           @stackcell2{ V,V}
        @endrow
        @startrow
           @header{ Return }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ FloatM }
           @cell{ O }
           @cell{ Max voltage in V }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
      @endtable

      @par Description

      Returns the waveform max voltage in V.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Wave }
           @cell{ Waveform name. }
        @endrow
        @startrow
           @cell{ ModulationMode }
           @cell{ Modulation mode:
                  - #RF_MODULATION_I - apply only to I waveforms.
                  - #RF_MODULATION_Q - apply only to Q waveforms. }
        @endrow
        @startrow
           @cell{ Tone }
           @cell{ Optional tone selection (source pin only):
                  - #RF_TONE_1 - single tone or 1<sup>st</sup> tone when multi-tone (default).
                  - #RF_TONE_2 - 2<sup>nd</sup> tone when multi-tone. }
        @endrow
        @startrow
           @cell{ Return }
           @cell{ Max voltage in V. }
        @endrow
      @endtable

      @par Errors

      - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid.

      @par Examples

      @code
RF.DefineSetup ("MySetup", MySrcPins, RF_SOURCE_MOD);
RF.ResolveSetup("MySetup");
RF.DefineWaveform ("MyWave", MySrcPins, 150MHz, 100kHz,
        RF_MODULATION_I_Q, RF_TONE_BOTH);
// . . .
FloatM MyMax = RF.GetWaveformMaxVoltage ("MyWave", RF_MODULATION_I);
      @endcode

      @par See Also

      - DefineWaveform() - Defines a waveform for modulation.
      */
      static FloatM GetWaveformMaxVoltage (const StringS& Wave, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_1);
      /**
      @par Synopsis

      - Frequency = RF.GetWaveformFrequency (Wave, ModulationMode, Tone);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ StringS Wave }
           @cell{ I }
           @cell{ Waveform name }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ @ref RFModulationModeS ModulationMode }
           @cell{ I }
           @stackcell2{ #RF_MODULATION_I, #RF_MODULATION_Q }
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ V,V}
        @endrow
        @startrow
           @cell{ @ref RFToneS Tone }
           @cell{ I }
           @stackcell2{ #RF_TONE_1, #RF_TONE_2 }
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X, }
           @stackcell2{ X,X}
           @stackcell2{ V,V}
        @endrow
        @startrow
           @header{ Return }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ FloatM }
           @cell{ O }
           @cell{ Frequency in Hz }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
      @endtable

      @par Description

      Returns the sine waveform tone frequency in Hz.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Wave }
           @cell{ Waveform name. }
        @endrow
        @startrow
           @cell{ ModulationMode }
           @cell{ Modulation mode:
                  - #RF_MODULATION_I - apply only to I waveforms.
                  - #RF_MODULATION_Q - apply only to Q waveforms. }
        @endrow
        @startrow
           @cell{ Tone }
           @cell{ Optional tone selection (source pin only):
                  - #RF_TONE_1 - single tone or 1<sup>st</sup> tone when multi-tone (default).
                  - #RF_TONE_2 - 2<sup>nd</sup> tone when multi-tone. }
        @endrow
        @startrow
           @cell{ Return }
           @cell{ Waveform tone frequency in Hz. }
        @endrow
      @endtable

      @par Errors

      - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid.

      @par Examples

      @code
RF.DefineSetup ("MySetup", MySrcPins, RF_SOURCE_MOD);
RF.ResolveSetup("MySetup");
RF.DefineSineWaveform ("MyWave", MySrcPins, 150MHz, 100kHz,
 1.2kHz, 0.0, RF_MODULATION_I_Q, RF_TONE_BOTH);
// . . .
FloatM WaveFrequency = RF.GetWaveformFrequency ("MyWave",
 RF_MODULATION_I, RF_TONE_1);
      @endcode

      @par See Also

      - DefineWaveform() - Defines a waveform for modulation.
      - SetWaveformSampleRate() - Sets the AWG sample rate.
      */
      static FloatM GetWaveformFrequency (const StringS& Wave, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_1);
      /**
      @par Synopsis

      - Phase = RF.GetWaveformPhase (Wave, ModulationMode, Tone);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ StringS Wave }
           @cell{ I }
           @cell{ Waveform name }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ @ref RFModulationModeS ModulationMode }
           @cell{ I }
           @stackcell2{ #RF_MODULATION_I, #RF_MODULATION_Q }
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ V,V}
        @endrow
        @startrow
           @cell{ @ref RFToneS Tone }
           @cell{ I }
           @stackcell2{ #RF_TONE_1, #RF_TONE_2 }
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X, }
           @stackcell2{ X,X}
           @stackcell2{ V,V}
        @endrow
        @startrow
           @header{ Return }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ FloatM }
           @cell{ O }
           @cell{ Phase in radians }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
      @endtable

      @par Description

      Returns the sine waveform phase in radians.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Wave }
           @cell{ Waveform name. }
        @endrow
        @startrow
           @cell{ ModulationMode }
           @cell{ Modulation mode:
                  - #RF_MODULATION_I - apply only to I waveforms.
                  - #RF_MODULATION_Q - apply only to Q waveforms. }
        @endrow
        @startrow
           @cell{ Tone }
           @cell{ Optional tone selection (source pin only):
                  - #RF_TONE_1 - single tone or 1<sup>st</sup> tone when multi-tone (default).
                  - #RF_TONE_2 - 2<sup>nd</sup> tone when multi-tone. }
        @endrow
        @startrow
           @cell{ Return }
           @cell{ Waveform phase in radians }
        @endrow
      @endtable

      @par Errors

      - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid.

      @par Examples

      @code
RF.DefineSetup ("MySetup", MySrcPins, RF_SOURCE_MOD);
RF.ResolveSetup("MySetup");
RF.DefineSineWaveform ("MyWave", MySrcPins, 150MHz, 100kHz,
 1.2kHz, 0.0, RF_MODULATION_I_Q, RF_TONE_BOTH);
// . . .
FloatM Phase = RF.GetWaveformPhase ("MyWave", RF_MODULATION_I);
      @endcode

      @par See Also

      - DefineWaveform() - Defines a waveform for modulation.
      - SetWaveformSampleRate() - Sets the AWG sample rate.
      */
      static FloatM GetWaveformPhase (const StringS& Wave, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_1);
      /**
      @par Synopsis

      - Mode = RF.GetWaveformModulationMode (Wave, Tone);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ StringS Wave }
           @cell{ I }
           @cell{ Waveform name }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ @ref RFToneS Tone }
           @cell{ I }
           @stackcell2{ #RF_TONE_1, #RF_TONE_2 }
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X, }
           @stackcell2{ X,X}
           @stackcell2{ V,V}
        @endrow
        @startrow
           @header{ Return }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ @ref RFModulationModeM }
           @cell{ O }
           @stackcell3{ #RF_MODULATION_I, #RF_MODULATION_Q, #RF_MODULATION_I_Q }
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ V,V,V}
        @endrow
      @endtable

      @par Description

      Returns the waveform modulation mode.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Wave }
           @cell{ Waveform name. }
        @endrow
        @startrow
           @cell{ Tone }
           @cell{ Optional tone selection (source pin only):
                  - #RF_TONE_1 - single tone or 1<sup>st</sup> tone when multi-tone (default).
                  - #RF_TONE_2 - 2<sup>nd</sup> tone when multi-tone. }
        @endrow
        @startrow
           @cell{ Return }
           @cell{ Modulation mode:
                  - #RF_MODULATION_I - apply only to I waveforms.
                  - #RF_MODULATION_Q - apply only to Q waveforms.
                  - #RF_MODULATION_I_Q - apply to both I and Q waveforms. }
        @endrow
      @endtable

      @par Errors

      - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid.

      @par Examples

      @code
RF.DefineSetup ("MySetup", MySrcPins, RF_SOURCE_MOD);
RF.ResolveSetup("MySetup");
RF.DefineWaveform ("MyWave", MySrcPins, 150MHz, 100kHz,
        RF_MODULATION_I_Q, RF_TONE_BOTH);
// . . .
RFModulationModeM MyModulationMode = RF.GetWaveformModulationMode ("MyWave",
 RF_TONE_1);
      @endcode

      @par See Also

      - DefineWaveform() - Defines a waveform for modulation.
      */
      static RFModulationModeM GetWaveformModulationMode (const StringS& Wave, const RFToneS& Tone = RF_TONE_1);
      /**
      @par Synopsis

      - LoopCount = RF.GetWaveformLoopCount (Wave, ModulationMode, Tone);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ StringS Wave }
           @cell{ I }
           @cell{ Waveform name }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ @ref RFModulationModeS ModulationMode }
           @cell{ I }
           @stackcell2{ #RF_MODULATION_I, #RF_MODULATION_Q }
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ V,V}
        @endrow
        @startrow
           @cell{ @ref RFToneS Tone }
           @cell{ I }
           @stackcell2{ #RF_TONE_1, #RF_TONE_2 }
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X, }
           @stackcell2{ X,X}
           @stackcell2{ V,V}
        @endrow
        @startrow
           @header{ Return }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ UnsignedM }
           @cell{ O }
           @cell{ Waveform loop count }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
      @endtable

      @par Description

      Returns the waveform loop count.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Wave }
           @cell{ Waveform name. }
        @endrow
        @startrow
           @cell{ ModulationMode }
           @cell{ Modulation mode:
                  - #RF_MODULATION_I - apply only to I waveforms.
                  - #RF_MODULATION_Q - apply only to Q waveforms. }
        @endrow
        @startrow
           @cell{ Tone }
           @stackcell3{ #RF_TONE_1, #RF_TONE_2, #RF_TONE_BOTH }
        @endrow
        @startrow
           @cell{ Return }
           @cell{ Waveform loop count. }
        @endrow
      @endtable

      @par Errors

      - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid.

      @par Examples

      @code
RF.SelectSetup("MySetup");
RF.SetWaveformLoopCount ("MyWave", 4);
RF.SetSource (MySrcPins, -10.0dBm, 2.4GHz);
RF.Prepare ();
UnsignedM MyLoopCount = RF.GetWaveformLoopCount ("MyWave", 
        RF_MODULATION_I, RF_TONE_1);
      @endcode

      @par See Also

      - SetWaveformLoopCount() - Sets the waveform loop count.
      */

      static UnsignedM GetWaveformLoopCount (const StringS& Wave, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_1);

      /**
      @par Synopsis
      - Papr = RF.GetWaveformPAPR (Wave);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ StringS Wave }
           @cell{ I }
           @cell{ Waveform name }
           @cell{ X }
           @emptycell
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @header{ Return }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ FloatM }
           @cell{ O }
           @cell{ Peak to Average Power Ratio in dB. }
           @cell{ X }
           @emptycell
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ V }
        @endrow
      @endtable

      @par Description
      Returns the Peak to Average Power Ratio in dB.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Wave }
           @cell{ Waveform name. }
        @endrow
        @startrow
           @cell{ Return }
           @cell{ Waveform Peak to Average Power Ratio in dB. }
        @endrow
      @endtable

      @par Errors
      - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid.

      @par Examples
      @code
RF.DefineSetup ("MySetup", MySrcPins, RF_SOURCE_MOD);
RF.ResolveSetup ("MySetup");
RF.DefineWaveform ("MyWave", MySrcPins, 150MHz, 100kHz, RF_MODULATION_I_Q, RF_TONE_BOTH);
// . . .
FloatM Papr = RF.GetWaveformPAPR ("MyWave");
      @endcode

      @par See Also
      - DefineWaveform() - Defines a waveform for modulation.
      - DefineSequence() - Defines a sequence for modulation.
      - SetWaveformPAPR() - Sets the waveform/sequence Peak to Average Power Ratio.
      */
      static FloatM GetWaveformPAPR (const StringS& Wave);

      /**
      @par Synopsis
      - SourceAlcMode = RF.GetSourceAlcMode (Pins, Tone);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ @ref RFToneS Tone }
           @cell{ I }
           @stackcell2{ #RF_TONE_1, #RF_TONE_2 }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @stackcell2{ X,X }
           @stackcell2{ V,V }
        @endrow
        @startrow
           @header{ Return }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ RFAlcModeM1D }
           @cell{ O }
           @cell{ Source Automatic Level Control mode. }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ V }
        @endrow
      @endtable

      @par Description
      Returns the Source Automatic Level Control mode for the specified pins.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ RF pins }
        @endrow
        @startrow
           @cell{ Tone }
           @cell{ Optional tone selection (source pin only):
                  - #RF_TONE_1 - single tone or 1<sup>st</sup> tone when multi-tone (default).
                  - #RF_TONE_2 - 2<sup>nd</sup> tone when multi-tone. }
        @endrow
        @startrow
           @cell{ Return }
           @cell{ Source Automatic Level Control mode:
                  - #RF_ALC_ON - generator operates continuously in closed-loop level control.
                  - #RF_ALC_OFF - generator operates without closed-loop level control. Output power based is on calibration tables and internal adjustments.
                  - #RF_ALC_TABLE_ON - generator operates first in open-loop using calibration tables, then in closed-loop level control.
                  - #RF_ALC_AUTO - Automatic Level Control mode is set to RF_ALC_OFF at EnableModulation() and RF_ALC_TABLE_ON at DisableModulation().}
        @endrow
      @endtable

      @par Errors
      - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

      @par Examples
      @code
RF.DefineSetup ("MySetup", MySrcPins, RF_SOURCE_MOD);
RF.ResolveSetup ("MySetup");
RF.SelectSetup ("MySetup");

RF.SetSource (MySrcPins, -10.0dBm, 2.4GHz);
RF.SetSourceAlcMode (MySrcPins, RF_ALC_OFF, RF_TONE_BOTH);
RFAlcModeM1D &MyAlcMode = RF.GetSourceAlcMode (MySrcPins, RF_TONE_BOTH);
      @endcode

      @par See Also
      - SetSourceAlcMode() - Sets the source automatic level control mode.
      */
      static RFAlcModeM GetSourceAlcMode (const PinM& Pin, const RFToneS& Tone = RF_TONE_1);
      /** See @ref GetSourceAlcMode() */
      static RFAlcModeM1D GetSourceAlcMode (const PinML& Pins, const RFToneS& Tone = RF_TONE_1);

      /**
      @par Synopsis

      - Offset = RF.GetAWGCommonModeOffset (Pins, ModulationMode, Tone);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ @ref RFModulationModeS ModulationMode }
           @cell{ I }
           @stackcell2{ #RF_MODULATION_I, #RF_MODULATION_Q }
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ V,V}
        @endrow
        @startrow
           @cell{ @ref RFToneS Tone }
           @cell{ I }
           @stackcell2{ #RF_TONE_1, #RF_TONE_2 }
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X, }
           @stackcell2{ X,X}
           @stackcell2{ V,V}
        @endrow
        @startrow
           @header{ Return }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ FloatM1D }
           @cell{ O }
           @cell{ Common mode offset in V }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
      @endtable

      @par Description

      Returns the AWG common mode offset for the given pins.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ Pin group consisting of RF pins }
        @endrow
        @startrow
           @cell{ ModulationMode }
           @cell{ Modulation mode:
                  - #RF_MODULATION_I - apply only to I waveforms.
                  - #RF_MODULATION_Q - apply only to Q waveforms. }
        @endrow
        @startrow
           @cell{ Tone }
           @cell{ Optional tone selection (source pin only):
                  - #RF_TONE_1 - single tone or 1<sup>st</sup> tone when multi-tone (default).
                  - #RF_TONE_2 - 2<sup>nd</sup> tone when multi-tone. }
        @endrow
        @startrow
           @cell{ Return }
           @cell{ AWG Common mode offset in V }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup and defined to use modulation.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      @par Examples

      @code
RF.SelectSetup("MySetup");
RF.SetSource (MySrcPins, -10.0dBm, 2.4GHz);
RF.Prepare ();
RF.StartAWG (MySrcPins, RF_MODULATION_I_Q, RF_TONE_BOTH);
// . . .
RF.SetAWGCommonModeOffset (MySrcPins, 1.2V, RF_MODULATION_I_Q, RF_TONE_BOTH);
FloatM1D MyOffset = RF.GetAWGCommonModeOffset (MySrcPins,
 RF_MODULATION_I);
      @endcode

      @par See Also

      - SetAWGCommonModeOffset() - Sets the AWG common mode offset.
      */
      static FloatM GetAWGCommonModeOffset (const PinM& Pin, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_1);

      /** See @ref GetAWGCommonModeOffset() */
      static FloatM1D GetAWGCommonModeOffset (const PinML& Pins, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_1);
      /**
      @par Synopsis

      - Gain = RF.GetAWGGain (Pins, Type, ModulationMode, Tone);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ @ref DSPGainTypeS Type }
           @cell{ I }
           @stackcell2{ #DSP_ANALOG_GAIN, #DSP_DIGITAL_GAIN }
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ V,V}
        @endrow
        @startrow
           @cell{ @ref RFModulationModeS ModulationMode }
           @cell{ I }
           @stackcell2{ #RF_MODULATION_I, #RF_MODULATION_Q }
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ V,V}
        @endrow
        @startrow
           @cell{ @ref RFToneS Tone }
           @cell{ I }
           @stackcell2{ #RF_TONE_1, #RF_TONE_2 }
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X, }
           @stackcell2{ X,X}
           @stackcell2{ V,V}
        @endrow
        @startrow
           @header{ Return }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ FloatM1D }
           @cell{ O }
           @cell{ Gain }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
      @endtable

      @par Description

      Returns the AWG analog or digital gain for the given pins.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ Pin group consisting of RF pins. }
        @endrow
        @startrow
           @cell{ Type }
           @cell{ AWG gain type #DSP_ANALOG_GAIN or #DSP_DIGITAL_GAIN, see #DSP_GAIN_TYPE. }
        @endrow
        @startrow
           @cell{ ModulationMode }
           @cell{ Modulation mode:
                  - #RF_MODULATION_I - apply only to I waveforms.
                  - #RF_MODULATION_Q - apply only to Q waveforms. }
        @endrow
        @startrow
           @cell{ Tone }
           @cell{ Optional tone selection (source pin only):
                  - #RF_TONE_1 - single tone or 1<sup>st</sup> tone when multi-tone (default).
                  - #RF_TONE_2 - 2<sup>nd</sup> tone when multi-tone. }
        @endrow
        @startrow
           @cell{ Return }
           @cell{ AWG analog or digital gain }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup and defined to use modulation.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      - #ERR_INVALID_PARAMETER - An attempt is made to set
      a parameter to a value that is not valid for the specified pins.

      @par Examples

      @code
RF.SelectSetup("MySetup");
RF.SetSource (MySrcPins, -10.0dBm, 2.4GHz);
RF.Prepare ();
RF.StartAWG (MySrcPins, RF_MODULATION_I_Q, RF_TONE_BOTH);
// . . .
RF.SetAWGGain (MySrcPins, 0.85, DSP_ANALOG_GAIN,
     RF_MODULATION_I_Q, RF_TONE_BOTH);
FloatM1D MyGain = RF.GetAWGGain (MySrcPins, DSP_ANALOG_GAIN,
 RF_MODULATION_I);
      @endcode

      @par See Also

      - SetAWGGain() - Sets the AWG analog or digital gain.
      */
      static FloatM GetAWGGain (const PinM& Pin, const DSPGainTypeS& Type, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_1);

      /** See @ref GetAWGGain() */
      static FloatM1D GetAWGGain (const PinML& Pins, const DSPGainTypeS& Type, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_1);
      /** @} */
      /** @addtogroup RF_AWG
      @{
      */
      /**
      @par Synopsis

      - RF.SetAWGUpconversion (Pins, Carrier, QInversion, ModulationMode, Tone = RF_TONE_BOTH);
      
      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ FloatM1D Carrier }
           @cell{ I }
           @cell{ Carrier frequency in Hz }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ @ref DSPQInversionS QInversion   }
           @cell{ I }
           @stackcell2{ #DSP_Q_NORMAL, #DSP_Q_INVERTED }
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ V,V}
        @endrow
        @startrow
           @cell{ @ref RFModulationModeS ModulationMode }
           @cell{ I }
           @stackcell3{ #RF_MODULATION_I, #RF_MODULATION_Q, #RF_MODULATION_I_Q }
           @stackcell3{ X,X,X}
           @stackcell3{ X,X, }
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ V,V,V}
        @endrow
        @startrow
           @cell{ @ref RFToneS Tone }
           @cell{ I }
           @stackcell3{ #RF_TONE_1, #RF_TONE_2, #RF_TONE_BOTH (default) }
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X, , }
           @stackcell3{ X,X,X}
           @stackcell3{ V,V,V}
        @endrow
      @endtable

      @par Description

      Sets the AWG Upconversion to be used for modulation
      on the given pins. 

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ Pin group consisting of RF pins. }
        @endrow
        @startrow
           @cell{ Carrier }
           @cell{ Carrier frequency in Hz. }
        @endrow
        @startrow
           @cell{ QInversion }
           @cell{ Q signal inversion:
                  - #DSP_Q_NORMAL
                  - #DSP_Q_INVERTED }
        @endrow
        @startrow
           @cell{ ModulationMode }
           @cell{ Optional modulation mode:
                  - #RF_MODULATION_I - apply only to I waveforms.
                  - #RF_MODULATION_Q - apply only to Q waveforms.
                  - #RF_MODULATION_I_Q - apply to both I and Q waveforms. }
        @endrow
        @startrow
           @cell{ Tone }
           @cell{ Optional tone selection (source pin only):
                  - #RF_TONE_1 - single tone or 1<sup>st</sup> tone when multi-tone.
                  - #RF_TONE_2 - 2<sup>nd</sup> tone when multi-tone.
                  - #RF_TONE_BOTH - use with dual tone (default). }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup and defined to use modulation.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      - #ERR_INVALID_PARAMETER - An attempt is made to set
      a parameter to a value that is not valid for the specified pins.

      - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to
      set a parameter to a value that is outside of the range for the specified pins.

      @par Examples

      @code
RF.DefineSetup ("MySetup", MySrcPins, RF_SOURCE_MOD);
RF.ResolveSetup("MySetup");
RF.SetAWGUpconversion (MySrcPins, 100MHz, DSP_Q_NORMAL,
 RF_MODULATION_I_Q, RF_TONE_BOTH);
      @endcode

      @par See Also

      - DefineComplexWaveform() - Defines AWG waveforms for modulation.
      */
			static void SetAWGUpconversion (const PinML& Pins, const FloatM& Carrier, const DSPQInversionS& QInversion, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_BOTH);
      /** @} */
      /** @addtogroup RF_SRC_GET
      @{
      */
	  /**
      @par Synopsis

      - Carrier = RF.GetAWGCarrier (Pins, ModulationMode, Tone);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ @ref RFModulationModeS ModulationMode }
           @cell{ I }
           @stackcell2{ #RF_MODULATION_I, #RF_MODULATION_Q }
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ V,V}
        @endrow
        @startrow
           @cell{ @ref RFToneS Tone }
           @cell{ I }
           @stackcell2{ #RF_TONE_1, #RF_TONE_2 }
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X, }
           @stackcell2{ X,X}
           @stackcell2{ V,V}
        @endrow
        @startrow
           @header{ Return }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ FloatM1D\, FloatM }
           @cell{ O }
           @cell{ Carrier frequency }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
      @endtable

      @par Description

      Returns the AWG carrier frequency for the given pins.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ Pin group consisting of RF pins. }
        @endrow
        @startrow
           @cell{ ModulationMode }
           @cell{ Modulation mode:
                  - #RF_MODULATION_I - apply only to I waveforms.
                  - #RF_MODULATION_Q - apply only to Q waveforms. }
        @endrow
        @startrow
           @cell{ Tone }
           @cell{ Optional tone selection (source pin only):
                  - #RF_TONE_1 - single tone or 1<sup>st</sup> tone when multi-tone (default).
                  - #RF_TONE_2 - 2<sup>nd</sup> tone when multi-tone. }
        @endrow
        @startrow
           @cell{ Return }
           @cell{ AWG carrier frequency }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup and defined to use modulation.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      - #ERR_INVALID_PARAMETER - An attempt is made to set
      a parameter to a value that is not valid for the specified pins.

      @par Examples

      @code
RF.SelectSetup("MySetup");
RF.SetSource (MySrcPins, -10.0dBm, 2.4GHz);
RF.Prepare ();
RF.StartAWG (MySrcPins, RF_MODULATION_I_Q, RF_TONE_BOTH);
// . . .
RF.SetAWGGain (MySrcPins, 0.85, DSP_ANALOG_GAIN,
     RF_MODULATION_I_Q, RF_TONE_BOTH);
FloatM1D MyFc = RF.GetAWGCarrier (MySrcPins, RF_MODULATION_I);
      @endcode

      @par See 

      - DefineComplexWaveform() - Sets the AWG carrier frequency.
      */
      static FloatM GetAWGCarrier (const PinM& Pin, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_1);
      /** See @ref GetAWGCarrier() */
      static FloatM1D GetAWGCarrier (const PinML& Pins, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_1);
	  /**
      @par Synopsis

		  - ConverterRate = RF.GetAWGConverterRate (Pins, ModulationMode,
		  	Tone);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ @ref RFModulationModeS ModulationMode }
           @cell{ I }
           @stackcell2{ #RF_MODULATION_I, #RF_MODULATION_Q }
           @stackcell2{ X,X}
           @stackcell2{  , }
           @stackcell2{  , }
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ V,V}
        @endrow
        @startrow
           @cell{ @ref RFToneS Tone }
           @cell{ I }
           @stackcell2{ #RF_TONE_1, #RF_TONE_2 }
           @stackcell2{ X,X}
           @stackcell2{  , }
           @stackcell2{  , }
           @stackcell2{ X, }
           @stackcell2{ X,X}
           @stackcell2{ V,V}
        @endrow
        @startrow
           @header{ Return }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ FloatM1D\, FloatM }
           @cell{ O }
           @cell{ Converter rate }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
      @endtable

      @par Description

      Returns the AWG converter rate for the given pins.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ Pin group consisting of RF pins. }
        @endrow
        @startrow
           @cell{ ModulationMode }
           @cell{ Modulation mode:
                  - #RF_MODULATION_I - apply only to I waveforms.
                  - #RF_MODULATION_Q - apply only to Q waveforms. }
        @endrow
        @startrow
           @cell{ Tone }
           @cell{ Optional tone selection (source pin only):
                  - #RF_TONE_1 - single tone or 1<sup>st</sup> tone when multi-tone (default).
                  - #RF_TONE_2 - 2<sup>nd</sup> tone when multi-tone. }
        @endrow
        @startrow
           @cell{ Return }
           @cell{ AWG converter rate }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup and defined to use modulation.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      - #ERR_INVALID_PARAMETER - An attempt is made to set
      a parameter to a value that is not valid for the specified pins.

      @par Examples

      @code
RF.SelectSetup("MySetup");
RF.DefineWaveform("MyWave", MySrcPins, 37.5MHz, 100MHz, RF_MODULATION_I);
RF.Prepare ();
FloatM1D MyConverterRate = RF.GetAWGConverterRate (MySrcPins, RF_MODULATION_I);
      @endcode

      @par See 

      - <i>DefineWaveform() - </i>Defines an arbitrary modulation waveform.
      */
      static FloatM GetAWGConverterRate (const PinM& Pin, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_1);
			/** See @ref GetAWGConverterRate() */
      static FloatM1D GetAWGConverterRate (const PinML& Pins, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_1);
      /**
      @par Synopsis

      - Inversion = RF.GetAWGQInversion (Pins, ModulationMode, Tone);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ @ref RFModulationModeS ModulationMode }
           @cell{ I }
           @stackcell2{ #RF_MODULATION_I, #RF_MODULATION_Q }
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ V,V}
        @endrow
        @startrow
           @cell{ @ref RFToneS Tone }
           @cell{ I }
           @stackcell2{ #RF_TONE_1, #RF_TONE_2 }
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X, }
           @stackcell2{ X,X}
           @stackcell2{ V,V}
        @endrow
        @startrow
           @header{ Return }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ @ref DSPQInversionM1D DSPQInversionM }
           @cell{ O }
           @stackcell2{ #DSP_Q_NORMAL, #DSP_Q_INVERTED }
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ V,V}
        @endrow
      @endtable

      @par Description

      Returns the modulation AWG setup for Q inversion for the given pins.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ Pin group consisting of RF pins. }
        @endrow
        @startrow
           @cell{ ModulationMode }
           @cell{ Modulation mode:
                  - #RF_MODULATION_I - apply only to I waveforms.
                  - #RF_MODULATION_Q - apply only to Q waveforms. }
        @endrow
        @startrow
           @cell{ Tone }
           @cell{ Optional tone selection (source pin only):
                  - #RF_TONE_1 - single tone or 1<sup>st</sup> tone when multi-tone (default).
                  - #RF_TONE_2 - 2<sup>nd</sup> tone when multi-tone. }
        @endrow
        @startrow
           @cell{ Return }
           @cell{ #DSP_Q_NORMAL\, or #DSP_Q_INVERTED }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup and defined to use modulation.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      - #ERR_INVALID_PARAMETER - An attempt is made to set
      a parameter to a value that is not valid for the specified pins.

      @par Examples

      @code
RF.SelectSetup("MySetup");
RF.SetSource (MySrcPins, -10.0dBm, 2.4GHz);
RF.Prepare ();
RF.StartAWG (MySrcPins, RF_MODULATION_I_Q, RF_TONE_BOTH);
// . . .
RF.SetAWGGain (MySrcPins, 0.85, DSP_ANALOG_GAIN,
    RF_MODULATION_I_Q, RF_TONE_BOTH);
DSPQInversionM1D MyQInverted = RF.GetAWGQInversion (MySrcPins, RF_MODULATION_I, RF_TONE_1);
      @endcode

      @par See Also

      - DefineComplexWaveform() - Sets the Q Inversion.
      */
      static DSPQInversionM GetAWGQInversion (const PinM& Pin, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_1);
      /** See @ref GetAWGQInversion() */
      static DSPQInversionM1D GetAWGQInversion (const PinML& Pins, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_1);
      /**
      @par Synopsis

      - SampleMode = RF.GetAWGSamplingMode (Pins, ModulationMode, Tone);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ @ref RFModulationModeS ModulationMode }
           @cell{ I }
           @stackcell2{ #RF_MODULATION_I, #RF_MODULATION_Q }
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ V,V}
        @endrow
        @startrow
           @cell{ @ref RFToneS Tone }
           @cell{ I }
           @stackcell2{ #RF_TONE_1, #RF_TONE_2 }
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X, }
           @stackcell2{ X,X}
           @stackcell2{ V,V}
        @endrow
        @startrow
           @header{ Return }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ @ref RFSamplingModeM1D\, @ref RFSamplingModeM }
           @cell{ O }
           @stackcell3{ #RF_SAMPLING_AUTO, #RF_MINIMUM_INTERPOLATION, #RF_ZERO_ORDER_HOLD }
           @stackcell3{ X,X,X }
           @stackcell3{ X,X,X }
           @cell{ X }
           @stackcell3{ X,X,X }
           @stackcell3{ X,X,X }
           @stackcell3{ V,V,V }
        @endrow
      @endtable

      @par Description

      Returns the modulation AWG setup sampling mode for the given pins.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ Pin group consisting of RF pins. }
        @endrow
        @startrow
           @cell{ ModulationMode }
           @cell{ Modulation mode:
                  - #RF_MODULATION_I - apply only to I waveforms.
                  - #RF_MODULATION_Q - apply only to Q waveforms. }
        @endrow
        @startrow
           @cell{ Tone }
           @cell{ Optional tone selection (source pin only):
                  - #RF_TONE_1 - single tone or 1<sup>st</sup> tone when multi-tone (default).
                  - #RF_TONE_2 - 2<sup>nd</sup> tone when multi-tone. }
        @endrow
        @startrow
           @cell{ Return }
           @cell{ Sampling mode:
                  - #RF_SAMPLING_AUTO - default.
                  - #RF_MINIMUM_INTERPOLATION - converter is running at lowest possible rate using minimum interpolation.
                  - #RF_ZERO_ORDER_HOLD - samples are hold to accomplish selected sample rate. }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup and defined to use modulation.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      - #ERR_INVALID_PARAMETER - An attempt is made to set
      a parameter to a value that is not valid for the specified pins.

      @par Examples

      @code
RF.SelectSetup("MySetup");
RF.SetSource (MySrcPins, -10.0dBm, 2.4GHz);
RF.Prepare ();
RF.StartAWG (MySrcPins, RF_MODULATION_I_Q, RF_TONE_BOTH);
// . . .
RF.SetAWGGain (MySrcPins, 0.85, DSP_ANALOG_GAIN, 
    RF_MODULATION_I_Q, RF_TONE_BOTH);
RFSamplingModeM1D MySampleMode = RF.GetAWGSamplingMode (MySrcPins, RF_MODULATION_I, RF_TONE_1);
      @endcode

      @par See Also

      - DefineWaveform() - Sets the AWG sampling mode.
      */
      static RFSamplingModeM GetAWGSamplingMode (const PinM& Pin, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_1);
      /** See @ref GetAWGSamplingMode() */
      static RFSamplingModeM1D GetAWGSamplingMode (const PinML& Pins, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_1);
      /**
      @par Synopsis

      - Ratio = RF.GetAWGInterpolationRatio (Pins, ModulationMode, Tone = #RF_TONE_1);
      - Ratio = RF.GetAWGInterpolationRatio (Pins, ModulationMode, Tone, Type);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ @ref RFModulationModeS ModulationMode }
           @cell{ I }
           @stackcell2{ #RF_MODULATION_I, #RF_MODULATION_Q }
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ V,V}
        @endrow
        @startrow
           @cell{ @ref RFToneS Tone }
           @cell{ I }
           @stackcell2{ #RF_TONE_1, #RF_TONE_2 }
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X, }
           @stackcell2{ X,X}
           @stackcell2{ V,V}
        @endrow
        @startrow
           @cell{ @ref RFInterpolationTypeS Type }
           @cell{ I }
           @stackcell2{ #RF_HW_INTERPOLATION, #RF_SW_INTERPOLATION}
           @stackcell2{ X,X}
           @stackcell2{ X, }
           @stackcell2{ X, }
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ V,V}
        @endrow
        @startrow
           @header{ Return }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ UnsignedM1D }
           @cell{ O }
           @cell{ Interpolation ratio }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
      @endtable

      @par Description

      Returns the AWG overall interpolation ratio (RF_SW_INTERPOLATION * RF_HW_INTERPOLATION) for the given pins.
      If the type is specified, it returns either the AWG hardware or software interpolation ratio for the given pins.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ Pin group consisting of RF pins. }
        @endrow
        @startrow
           @cell{ ModulationMode }
           @cell{ Modulation mode:
                  - #RF_MODULATION_I - apply only to I waveforms.
                  - #RF_MODULATION_Q - apply only to Q waveforms. }
        @endrow
        @startrow
           @cell{ Tone }
           @cell{ Optional tone selection (source pin only):
                  - #RF_TONE_1 - single tone or 1<sup>st</sup> tone when multi-tone (default).
                  - #RF_TONE_2 - 2<sup>nd</sup> tone when multi-tone. }
        @endrow
        @startrow
           @cell{ Type }
           @cell{ Which AWG interpolation ratio to return, one of #RF_INTERPOLATION_TYPE:
                           - #RF_HW_INTERPOLATION - hardware interpolation
                           - #RF_SW_INTERPOLATION - software interpolation 
                   
                   If not specified, the overall interpolation is returned.}
        @endrow
        @startrow
           @cell{ Return }
           @cell{ Either the AWG hardware, software, or overall interpolation ratio. }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup and defined to use modulation.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      @par Examples

      @code
UnsignedM1D MyRatio = RF.GetAWGInterpolationRatio (MySrcPins, RF_MODULATION_I);
      @endcode

      @par See Also

      */
      static UnsignedM GetAWGInterpolationRatio (const PinM& Pin, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_1); 

      /** See @ref GetAWGInterpolationRatio() */
      static UnsignedM1D GetAWGInterpolationRatio (const PinML& Pins, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_1);

      /** See @ref GetAWGInterpolationRatio() */
      static UnsignedM GetAWGInterpolationRatio (const PinM& Pin, const RFModulationModeS& ModulationMode, const RFToneS& Tone, const RFInterpolationTypeS& Type);

      /** See @ref GetAWGInterpolationRatio() */
      static UnsignedM1D GetAWGInterpolationRatio (const PinML& Pins, const RFModulationModeS& ModulationMode, const RFToneS& Tone, const RFInterpolationTypeS& Type);

    /**
    @par Synopsis
    
    - Result = RF.GetAWGUpconversionMode (Pins, ModulationMode, Tone);
    
    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDragonRF
        @stackheaderRF16
        @stackheaderRFNH
        @stackheaderRaven
        @stackheaderRedDragon
        @stackheaderHMM
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ RF pins }
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
      @startrow
        @cell{ @ref RFModulationModeS ModulationMode }
        @cell{ I }
        @stackcell2{ #RF_MODULATION_I, #RF_MODULATION_Q }
        @stackcell2{ X,X}
        @stackcell2{ X,X}
        @emptycell
        @stackcell2{ X,X}
        @stackcell2{ X,X}
        @stackcell2{ V,V}
      @endrow
      @startrow
        @cell{ @ref RFToneS Tone }
        @cell{ I }
        @stackcell2{ #RF_TONE_1, #RF_TONE_2 }
        @stackcell2{ X,X}
        @stackcell2{ X,X}
        @emptycell
        @stackcell2{ X, }
        @stackcell2{ X,X}
        @stackcell2{ V,V}
      @endrow
      @startrow
        @header{ Return }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ BoolM1D }
        @cell{ O }
        @cell{ True if enabled\, else false }
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ V }
      @endrow
    @endtable

    @par Description

    Returns true if upconversion is enabled, otherwise returns false.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
        @startrow
           @cell{ ModulationMode }
           @cell{ Modulation mode:
                  - #RF_MODULATION_I - apply only to I waveforms.
                  - #RF_MODULATION_Q - apply only to Q waveforms. }
        @endrow
        @startrow
           @cell{ Tone }
           @cell{ Optional tone selection (source pin only):
                  - #RF_TONE_1 - single tone or 1<sup>st</sup> tone when multi-tone (default).
                  - #RF_TONE_2 - 2<sup>nd</sup> tone when multi-tone. }
        @endrow
      @startrow
        @cell{ Return }
        @cell{ Status of upconversion }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

    @par Examples
    @code
BoolM1D Result = RF.GetAWGUpconversionMode (MyPins. RF_MODULATION_I);
    @endcode

    @par See Also
    - GetAWGQInversion() returns Q inversion mode for upconversion.
    */
	static BoolM GetAWGUpconversionMode(const PinM& Pins, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_1);

      /** See @ref GetAWGUpconversionMode() */
      static BoolM1D GetAWGUpconversionMode (const PinML& Pins, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_1);

      /**
      @par Synopsis

      - Connection = RF.GetAWGConnectState (Pins, ModulationMode, Tone);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ @ref RFModulationModeS ModulationMode }
           @cell{ I }
           @stackcell2{ #RF_MODULATION_I, #RF_MODULATION_Q }
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ V,V}
        @endrow
        @startrow
           @cell{ @ref RFToneS Tone }
           @cell{ I }
           @stackcell2{ #RF_TONE_1, #RF_TONE_2 }
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X, }
           @stackcell2{ X,X}
           @stackcell2{ V,V}
        @endrow
        @startrow
           @header{ Return }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ @ref ConnectStateM1D }
           @cell{ O }
           @stackcell2{ #CONNECT_ON, #CONNECT_OFF }
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ V,V}
        @endrow
      @endtable

      @par Description

      Returns the AWG connection state for the given pins.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ Pin group consisting of RF pins. }
        @endrow
        @startrow
           @cell{ ModulationMode }
           @cell{ Modulation mode:
                  - #RF_MODULATION_I - apply only to I waveforms.
                  - #RF_MODULATION_Q - apply only to Q waveforms. }
        @endrow
        @startrow
           @cell{ Tone }
           @cell{ Optional tone selection (source pin only):
                  - #RF_TONE_1 - single tone or 1<sup>st</sup> tone when multi-tone (default).
                  - #RF_TONE_2 - 2<sup>nd</sup> tone when multi-tone. }
        @endrow
        @startrow
           @cell{ Return }
           @cell{ Connection state:
                  - #CONNECT_ON - connected
                  - #CONNECT_OFF - disconnected }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup and defined to use modulation.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      @par Examples

      @code
ConnectStateM1D AWGConnection = RF.GetAWGConnectState (MySrcPins,
 RF_MODULATION_I);
      @endcode

      @par See Also

      - SetSource() - Sets the power level and frequency of the signal generators.
      - SetNoiseSource() - Sets the noise source on and off.
      */
      static ConnectStateM GetAWGConnectState (const PinM& Pin, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_1);

      /** See @ref GetAWGConnectState() */
      static ConnectStateM1D GetAWGConnectState (const PinML& Pins, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_1);
      /**
      @par Synopsis

      - Waveforms = RF.GetWaveforms (Pins);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @header{ Return }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ StringS1D }
           @cell{ O }
           @cell{ Waveforms }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
      @endtable

      @par Description

      Returns a list of defined waveforms.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ Pins to get the list of waveforms from }
        @endrow
        @startrow
           @cell{ Return }
           @cell{ Waveform list }
        @endrow
      @endtable

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

      @par Examples

      @code
RF.DefineSetup ("MySetup", MySrcPins, RF_SOURCE_MOD);
RF.ResolveSetup("MySetup");
RF.DefineSineWaveform ("MyWave", MySrcPins, 150MHz, 100kHz,
 1.2kHz, 0.0, RF_MODULATION_I_Q, RF_TONE_BOTH);
// . . .
StringS1D Waves = RF.GetWaveforms (MySrcPins);
      @endcode

      @par See Also

      - DefineWaveform() - Defines a waveform for modulation.
      */
      static StringS1D GetWaveforms (const PinML& Pins);
      /** @} */
      /** @addtogroup RF_SEQ
        @{
        */
      /**
      @par Synopsis

      - Sequences = RF.GetSequences (Pins);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @header{ Return }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ StringS1D }
           @cell{ O }
           @cell{ Sequences }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
      @endtable

      @par Description

      Returns a list of defined sequences.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ Pins to get the list of sequences from }
        @endrow
        @startrow
           @cell{ Return }
           @cell{ Sequence list }
        @endrow
      @endtable

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

      @par Examples

      @code
RF.DefineSetup ("MySetup", MySrcPins, RF_SOURCE_MOD);
RF.ResolveSetup("MySetup");
RF.DefineSequence("MySequence", MySrcPins, 150MHz, 200kHz,
    RF_MODULATION_I_Q, RF_TONE_BOTH);
// . . .
StringS1D SrcSeqs = RF.GetSequences (MySrcPins);
      @endcode

      @par See Also

      - DefineSequence() - Defines a SWG sequence.
      */
      static StringS1D GetSequences (const PinML& Pins);
      /**
      @par Synopsis

      - WaveletCount = RF.GetSequenceWaveletCount (Sequence, ModulationMode, Tone);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ StringS Sequence }
           @cell{ I }
           @cell{ Sequence name }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ @ref RFModulationModeS ModulationMode }
           @cell{ I }
           @stackcell2{ #RF_MODULATION_I (default), #RF_MODULATION_Q }
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @emptycell
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ V,V}
        @endrow
        @startrow
           @cell{ @ref RFToneS Tone }
           @cell{ I }
           @stackcell2{ #RF_TONE_1, #RF_TONE_2 }
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @emptycell
           @stackcell2{ X, }
           @stackcell2{ X,X}
           @stackcell2{ V,V}
        @endrow
        @startrow
           @header{ Return }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ UnsignedS WaveletCount}
           @cell{ O }
           @cell{ Number of wavelets in sequence }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
      @endtable

      @par Description

      Returns the number of wavelets in the given sequence.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Sequence }
           @cell{ Sequence Name }
        @endrow
        @startrow
           @cell{ ModulationMode }
           @stackcell2{ #RF_MODULATION_I (default), #RF_MODULATION_Q }
        @endrow
        @startrow
           @cell{ Tone }
           @stackcell2{ #RF_TONE_1, #RF_TONE_2 }
        @endrow
        @startrow
           @cell{ Return }
           @cell{ Number of wavelets }
        @endrow
      @endtable

      @par Errors

      - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid.

      @par Examples

      @code
UnsignedS NumWavelets = RF.GetSequenceWaveletCount ("MySequence");
      @endcode

      @par See Also

      - AddSequenceWavelet() - Adds wavelets to the sequence.
      */
      static UnsignedS GetSequenceWaveletCount (const StringS& Sequence, const RFModulationModeS& ModulationMode = RF_MODULATION_I, const RFToneS& Tone = RF_TONE_1);
      /**
      @par Synopsis

      - Settings = RF.GetSequenceWaveletSettings (Sequence, Index, Modulation, Tone);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ StringS Sequence }
           @cell{ I }
           @cell{ Sequence name }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ UnsignedS Index }
           @cell{ I }
           @cell{ Wavelet index }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ @ref RFModulationModeS ModulationMode }
           @cell{ I }
           @stackcell2{ #RF_MODULATION_I (default), #RF_MODULATION_Q }
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @emptycell
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ V,V}
        @endrow
        @startrow
           @cell{ @ref RFToneS Tone }
           @cell{ I }
           @stackcell2{ #RF_TONE_1, #RF_TONE_2 }
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @emptycell
           @stackcell2{ X, }
           @stackcell2{ X,X}
           @stackcell2{ V,V}
        @endrow
        @startrow
           @header{ Return }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ DSPSequenceSetupStruct }
           @cell{ O }
           @cell{ Wavelet settings }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
      @endtable

      @par Description

      Returns the wavelet settings in the given sequence based on its index.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Sequence }
           @cell{ Sequence Name. }
        @endrow
        @startrow
           @cell{ Index }
           @cell{ Wavelet index. }
        @endrow
        @startrow
           @cell{ ModulationMode }
           @stackcell2{ #RF_MODULATION_I (default), #RF_MODULATION_Q }
        @endrow
        @startrow
           @cell{ Tone }
           @stackcell2{ #RF_TONE_1, #RF_TONE_2 }
        @endrow
        @startrow
           @cell{ Return }
           @cell{ DSPSequenceSetupStruct. }
        @endrow
      @endtable

      @par Errors

      - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid.

      @par Examples

      @code
DSPSequenceSetupStruct MyWavelet = RF.GetSequenceWaveletSettings ("MySequence", 3);   // RF_MODULATION_I and TONE_1 is assumed
MyWavelet = RF.GetSequenceWaveletSettings ("MySequence", 3, RF_MODULATION_I);  // Tone_1 is assumed
MyWavelet = RF.GetSequenceWaveletSettings ("MySequence", 3, RF_MODULATION_I, RF_TONE_1);

      @endcode

      @par See Also

      - AddSequenceWavelet() - Adds wavelets to the sequence.
      */
      static DSPSequenceSetupStruct GetSequenceWaveletSettings (const StringS& Sequence, const UnsignedS& Index, const RFModulationModeS& ModulationMode = RF_MODULATION_I, const RFToneS& Tone = RF_TONE_1);
      /** @} */

      /** @addtogroup RF_MEAS
        @{
        */
      // measure
      /**
      @par Synopsis

      - void RF.SetReadbackParameters (Pins, DecimationRatio, Carrier = 0.0, FrequencyType = RF_IF_FREQUENCY, Frequency = 0.0, UndersamplingFactor = 1, ResequenceModulo = 1);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @emptycell
           @cell{ X }
        @endrow
        @startrow
           @cell{ UnsignedS DecimationRatio }
           @cell{ I }
           @cell{ Decimation ratio }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @emptycell
           @cell{ V }
        @endrow
        @startrow
           @cell{ FloatS Carrier }
           @cell{ I }
           @cell{ Carrier frequency in Hz. }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @emptycell
           @cell{ V }
        @endrow
        @startrow
           @cell{ @ref RFFrequencyTypeS FrequencyType }
           @cell{ I }
           @stackcell2{ #RF_IF_FREQUENCY, #RF_LO_FREQUENCY }
           @stackcell2{ X,X}
           @emptycell
           @emptycell
           @stackcell2{ X,X}
           @emptycell
           @stackcell2{ V,V}
        @endrow
        @startrow
           @cell{ FloatS Frequency }
           @cell{ I }
           @cell{ Optional IF or LO frequency in Hz for DDC. By default DDC is disabled. }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @emptycell
           @cell{ V }
        @endrow
        @startrow
           @cell{ UnsignedS UndersamplingFactor }
           @cell{ I }
           @cell{ Optional undersampling factor. It defaults to 1. }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @emptycell
           @cell{ V }
        @endrow
        @startrow
           @cell{ UnsignedS ResequenceModulo }
           @cell{ I }
           @cell{ Optional resequencing modulo. It defaults to 0. }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @emptycell
           @cell{ V }
        @endrow
      @endtable

      @par Description

      Sets up optional DSP parameters for readback to be applied to the already sampled data. Additional 
      decimation stages will be invoked when a power of 2 ratio is passed in. Digital down conversion
      is enabled if a carrier, IF or LO frequency different than 0Hz is passed down. Data resequencing
      is performed when an undersampling factor of 3,5,7 or 11 is passed down, with appropriate modulo.
      RF.GetSampleRate() and RF.GetMeasureBin() will be affected accordingly based on the parameters set.
      Only applies to RF pins associated to Hummingbird digitizers.

      @par Arguments
                
      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ A pin group consisting of RF pins }
        @endrow
        @startrow
           @cell{ DecimationRatio }
           @cell{ Decimation ratio as a power of 2. }
        @endrow
        @startrow
           @cell{ Carrier }
           @cell{ Optional carrier frequency in Hz for DDC. By default DDC is disabled. }
        @endrow
        @startrow
           @cell{ FrequencyType }
           @cell{ IF or LO frequency type:
                  - #RF_IF_FREQUENCY
                  - #RF_LO_FREQUENCY }
        @endrow
        @startrow
           @cell{ ResBand }
           @cell{ Optional IF or LO frequency in Hz for DDC. By default DDC is disabled. }
        @endrow
        @startrow
           @cell{ UnsdersamplingFactor }
           @cell{ Optional undersampling factor. It defaults to 1. }
        @endrow
        @startrow
           @cell{ ResequenceModulo }
           @cell{ Optional resequencing modulo. It defaults to 0. }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current RF measure setup.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

      - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to
      set a parameter to a value that is outside of the range for the specified pins.

      - #ERR_INVALID_PARAMETER - An attempt is made to set
      a parameter to a value that is not valid for the specified pins.

      @par Examples

      @code
RF.DefineSetup ("MySetup", MyMsrPins, RF_MEASURE);
RF.ResolveSetup("MySetup");
RF.SetMeasure (MyMsrPins, RF_SCALAR, -10.0dBm, 2.4GHz, 10kHz, 3,
 RF_AVERAGE_POWER);
RF.Prepare();
RF.StartMeasure (MyMsrPins);
FloatM1D MeasPower, MySimMeasData;
RF.ReadPower (MyMsrPins, MeasPower, MySimMeasData);
      @endcode

      @par See Also

      - <i>StartMeasure() - </i>Causes data to be acquired.
      - <i>ReadPower() - </i>Reads backs the power in dBm.
      */
      static void SetReadbackParameters (const PinML& Pins, const UnsignedS& DecimationRatio, const FloatS& Carrier = 0.0, const RFFrequencyTypeS& FrequencyType = RF_IF_FREQUENCY, 
																				 const FloatS& Frequency = 0.0, const UnsignedS& UndersamplingFactor = 1, const UnsignedS& ResequenceModulo = 1);

      /** @} */
      /** @addtogroup RF_MEAS
        @{
        */
      // measure
      /**
      @par Synopsis

      - RF.SetMeasure (Pins, Mode, MaxLevel, Frequency, ResBand, Averages, AverageMode, SyncMode, SyncDDC, SyncUTP);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ @ref RFMeasureModeS Mode }
           @cell{ I }
           @stackcell3{ #RF_SCALAR, #RF_INCIDENT, #RF_REFLECTED }
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X, , }
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ V,V,V}
        @endrow
        @startrow
           @cell{ FloatM1D MaxLevel }
           @cell{ I }
           @cell{ Level in dBm }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ FloatM1D Frequency }
           @cell{ I }
           @cell{ Frequency in Hz }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ FloatM1D ResBand }
           @cell{ I }
           @cell{ Resolution bandwidth in Hz }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ UnsignedS Averages }
           @cell{ I }
           @cell{ Optional number of averages }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ @ref RFAverageModeS AverageMode }
           @cell{ I }
           @stackcell2{ #RF_AVERAGE_UTP, #RF_AVERAGE_POWER }
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ V,V}
        @endrow
        @startrow
           @cell{ @ref RFSyncModeS SyncMode }
           @cell{ I }
           @stackcell2{ #RF_SYNC_MODE_SYNCHRONOUS, #RF_SYNC_MODE_ASYNCHRONOUS }
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ V,V}
        @endrow
        @startrow
           @cell{ BoolS SyncDDC  }
           @cell{ I }
           @cell{ Synchronize DDC for dual channels }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ BoolS UTPSync  }
           @cell{ I }
           @cell{ Sync to UTP }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
      @endtable

      @par Description

      Sets up the tester to perform a scalar or narrow band RF measurement.
      The #RF_SCALAR option uses amplifiers and attenuators to provide
      the full dynamic range of the instrument and is the normal mode
      of operation.
      The #RF_INCIDENT option will use the forward leg of the input
      coupler and the #RF_REFLECTED option will use the reflected leg
      of the coupler. The level and the frequency will be used to
      setup the RF hardware. The resolution bandwidth will be rounded
      to the closest value presented on the tables below, and the
      LO generator frequency, the digitizer sample rate, the number
      of points and the bin number will be selected accordingly. The
      resolution bandwidth is only supported up to 3kHz when in under
      sample mode. When 0Hz is passed as the resolution bandwidth,
      a digital down converted measure to DC will be used. 
      Value set with SetMeasureLevelOffset() does not apply
      to vector measurements.

      @par Resolution bandwidths (DragonRF, Raven)

      @starttable
        @startrow
           @header{ Resolution Bandwidth }
           @header{ Sample Points }
           @header{ Sample Frequency }
           @header{ IF Frequency }
           @header{ Fourier %Bin }
           @header{ Measurement UTP }
           @header{ Under Sample }
        @endrow
        @startrow
           @cell{ 0Hz (DC measure) }
           @cell{ 16 }
           @cell{ 3.5232MHz }
           @cell{ 1.1011MHz }
           @cell{ N/A }
           @cell{ 5us }
           @cell{ NO }
        @endrow
        @startrow
           @cell{ 100Hz }
           @cell{ 32768 }
           @cell{ 3.2768MHz }
           @cell{ 1.1013MHz }
           @cell{ 11013 }
           @cell{ 10ms }
           @cell{ YES }
        @endrow
        @startrow
           @cell{ 300Hz }
           @cell{ 16384 }
           @cell{ 4.9152MHz }
           @cell{ 1.1013MHz }
           @cell{ 3671 }
           @cell{ 3.33ms }
           @cell{ YES }
        @endrow
        @startrow
           @cell{ 1kHz }
           @cell{ 4096 }
           @cell{ 4.096MHz }
           @cell{ 1.101MHz }
           @cell{ 1101 }
           @cell{ 1ms }
           @cell{ YES }
        @endrow
        @startrow
           @cell{ 3kHz }
           @cell{ 2048 }
           @cell{ 6.144MHz }
           @cell{ 1.101MHz }
           @cell{ 367 }
           @cell{ 333us }
           @cell{ YES }
        @endrow
        @startrow
           @cell{ 10kHz }
           @cell{ 512 }
           @cell{ 5.12MHz }
           @cell{ 1.11MHz }
           @cell{ 111 }
           @cell{ 100us }
           @cell{ NO }
        @endrow
        @startrow
           @cell{ 30kHz }
           @cell{ 128 }
           @cell{ 3.84MHz }
           @cell{ 1.11MHz }
           @cell{ 37 }
           @cell{ 33us }
           @cell{ NO }
        @endrow
        @startrow
           @cell{ 100kHz }
           @cell{ 32 }
           @cell{ 3.2MHz }
           @cell{ 1.1MHz }
           @cell{ 11 }
           @cell{ 10us }
           @cell{ NO }
        @endrow
      @endtable
      
      @par Resolution bandwidths (RedDragon < 600MHz)

      @starttable
        @startrow
           @header{ Resolution Bandwidth }
           @header{ Sample Points }
           @header{ Sample Frequency }
           @header{ IF Frequency }
           @header{ Measurement UTP }
        @endrow
        @startrow
           @cell{ 0Hz (DC measure) }
           @cell{ 12 }
           @cell{ 2.4000MHz }
           @cell{ 4.8000MHz }
           @cell{ 5us }
        @endrow
        @startrow
           @cell{ 100Hz }
           @cell{ 3008 }
           @cell{ 0.3000MHz }
           @cell{ 4.8000MHz }
           @cell{ 10.03ms }
        @endrow
        @startrow
           @cell{ 300Hz }
           @cell{ 1008 }
           @cell{ 0.3000MHz }
           @cell{ 4.8000MHz }
           @cell{ 3.36ms }
        @endrow
        @startrow
           @cell{ 1kHz }
           @cell{ 304 }
           @cell{ 0.3000MHz }
           @cell{ 4.8000MHz }
           @cell{ 1.01ms }
        @endrow
        @startrow
           @cell{ 3kHz }
           @cell{ 208 }
           @cell{ 0.6000MHz }
           @cell{ 4.8000MHz }
           @cell{ 346.67us }
        @endrow
        @startrow
           @cell{ 10kHz }
           @cell{ 240 }
           @cell{ 2.4000MHz }
           @cell{ 4.8000MHz }
           @cell{ 100us }
        @endrow
        @startrow
           @cell{ 30kHz }
           @cell{ 80 }
           @cell{ 2.400MHz }
           @cell{ 4.8000MHz }
           @cell{ 33.3us }
        @endrow
        @startrow
           @cell{ 100kHz }
           @cell{ 24 }
           @cell{ 2.4000MHz }
           @cell{ 4.8000MHz }
           @cell{ 10us }
        @endrow
      @endtable
      
      @par Resolution bandwidths (RedDragon >= 600MHz)

      @starttable
        @startrow
           @header{ Resolution Bandwidth }
           @header{ Sample Points }
           @header{ Sample Frequency }
           @header{ IF Frequency* }
           @header{ Measurement UTP }
        @endrow
        @startrow
           @cell{ 0Hz (DC measure) }
           @cell{ 128 }
           @cell{ 24.0000MHz }
           @cell{ 288.0000MHz }
           @cell{ 5.33us }
        @endrow
        @startrow
           @cell{ 100Hz }
           @cell{ 60000 }
           @cell{ 6.0000MHz }
           @cell{ 288.0000MHz }
           @cell{ 10ms }
        @endrow
        @startrow
           @cell{ 300Hz }
           @cell{ 20000 }
           @cell{ 6.0000MHz }
           @cell{ 288.0000MHz }
           @cell{ 3.33ms }
        @endrow
        @startrow
           @cell{ 1kHz }
           @cell{ 12000 }
           @cell{ 12.0000MHz }
           @cell{ 288.0000MHz }
           @cell{ 1ms }
        @endrow
        @startrow
           @cell{ 3kHz }
           @cell{ 4000 }
           @cell{ 12.0000MHz }
           @cell{ 288.0000MHz }
           @cell{ 333us }
        @endrow
        @startrow
           @cell{ 10kHz }
           @cell{ 2400 }
           @cell{ 24.0000MHz }
           @cell{ 288.0000MHz }
           @cell{ 100us }
        @endrow
        @startrow
           @cell{ 30kHz }
           @cell{ 800 }
           @cell{ 24.0000MHz }
           @cell{ 288.0000MHz }
           @cell{ 33.3us }
        @endrow
        @startrow
           @cell{ 100kHz }
           @cell{ 480 }
           @cell{ 48.0000MHz }
           @cell{ 288.0000MHz }
           @cell{ 10us }
        @endrow
      @endtable
      
      @par *Note 
      RedDragon LO generator offset is always negative for RF measure frequencies > 8.5GHz (unlike 600MHz-8.5GHz). 
      This is only important if the user wants to process time domain or frequency domain for bins other than measure frequency.
      
      @par Arguments
                
      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ A pin group consisting of RF pins }
        @endrow
        @startrow
           @cell{ Mode }
           @cell{ Type of measurement to be made:
                  - #RF_SCALAR
                  - #RF_INCIDENT
                  - #RF_REFLECTED }
        @endrow
        @startrow
           @cell{ MaxLevel }
           @cell{ Highest power level expected to be measured. }
        @endrow
        @startrow
           @cell{ Frequency }
           @cell{ Frequency whose level will be measured. }
        @endrow
        @startrow
           @cell{ ResBand }
           @cell{ Bandwidth of the smallest feature the user wishes to resolve }
        @endrow
        @startrow
           @cell{ Averages }
           @cell{ Optional number of averages\, default is 1. 
                   If AverageMode is set to #RF_AVERAGE_UTP\, the 
                   Averages argument specifies how many UTPs of data are
                   to be averaged over. If AverageMode is set to 
                   #RF_AVERAGE_POWER\, the Averages argument specifies 
                   the number of samples to be averaged over.}
        @endrow
        @startrow
           @cell{ AverageMode }
           @cell{ Optional averaging mode:
                  - #RF_AVERAGE_UTP - (default) Average over number of UTPs
                  - #RF_AVERAGE_POWER - Average over number of samples }
        @endrow
        @startrow
           @cell{ SyncMode }
           @cell{ Optional\, one of #RF_SYNC_MODE :
		            - #RF_SYNC_MODE_SYNCHRONOUS - (default) Use for coherent signals
		            - #RF_SYNC_MODE_ASYNCHRONOUS - Hanning window is applied to the capture data }
        @endrow
        @startrow
           @cell{ SyncDDC  }
           @cell{ Synchronize DDC for dual channel. Optional parameter
            and default is false. If true\, it makes both channels
            internal DDC phase accumulators start together from the same
            initial conditions.  This allows DDC based measurements to
            be compared mag and phase as is done for 2 port vector
            measurements. }
        @endrow
        @startrow
           @cell{ UTPSync  }
           @cell{ Sync to UTP. Optional parameter and default is false.
            If true\, it sets a counter within the Dig-HSB instrument equal
            to a capture length (N) and it wraps around modulo N.  When
            a trigger event is sent to the digitizer it will start
            capturing when the counter wraps around.  This ensures that
            you can compare two captures very separated in time with the
            exact same phase relationship to the sample clock.  You
            could even read from memory between events as long as the
            sample clock is not changed. }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

      - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to
      set a parameter to a value that is outside of the range for the specified pins.

      - #ERR_INVALID_PARAMETER - An attempt is made to set
      a parameter to a value that is not valid for the specified pins.

      @par Examples

      @code
RF.DefineSetup ("MySetup", MyMsrPins, RF_MEASURE);
RF.ResolveSetup("MySetup");
// . . .
RF.SelectSetup ("MySetup");
RF.SetMeasure (MyMsrPins, RF_SCALAR, -10.0dBm, 2.4GHz, 10kHz, 3,
 RF_AVERAGE_POWER);
RF.Prepare();
RF.StartMeasure (MyMsrPins);
FloatM1D MeasPower, MySimMeasData;
RF.ReadPower (MyMsrPins, MeasPower, MySimMeasData);
      @endcode

      @par See Also

      - StartMeasure() - Causes data to be acquired.
      - ReadPower() - Reads backs the power in dBm.
      */
      static void SetMeasure (const PinML& Pins, const RFMeasureModeS& Mode, const FloatM& MaxLevel, const FloatM& Frequency, const FloatM& ResBand, const UnsignedS& Averages = 1, const RFAverageModeS& AverageMode = RF_AVERAGE_UTP, const RFSyncModeS& SyncMode = RF_SYNC_MODE_SYNCHRONOUS, const BoolS& SyncDDC=false, const BoolS& UTPSync=false);

      /** See @ref SetMeasure() */
      static void SetMeasure (const PinML& Pins, const RFMeasureModeS& Mode, const FloatM1D& MaxLevel, const FloatM1D& Frequency, const FloatM1D& ResBand, const UnsignedS& Averages = 1, const RFAverageModeS& AverageMode = RF_AVERAGE_UTP, const RFSyncModeS& SyncMode = RF_SYNC_MODE_SYNCHRONOUS, const BoolS& SyncDDC=false, const BoolS& UTPSync=false);
      /** @} */
      /** @addtogroup RF_MEAS
      @{
      */
      /**
      @par Synopsis

      - void RF.SetMeasureEnvelopePower (Pins, Window, Hold, Ratio);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ UnsignedS Window }
           @cell{ I }
           @cell{ Window size in samples }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ UnsignedS Hold }
           @cell{ I }
           @cell{ Samples to hold }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ UnsignedS Ratio }
           @cell{ I }
           @cell{ Envelope power ratio }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
      @endtable

      @par Description

      Sets up the tester to perform an envelope power measurement.
      Only applicable for RF systems with Hummingbird or WDSP digitizers.

      @par Arguments
                
      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ A pin group consisting of RF pins }
        @endrow
        @startrow
           @cell{ Window }
           @cell{ The window size in samples. For the WDSP, window size must be a modulo 8 value. }
        @endrow
        @startrow
           @cell{ Hold }
           @cell{ Number of samples to hold before accumulation. For the WDSP, hold must be a modulo 8 value. }
        @endrow
        @startrow
           @cell{ Ratio }
           @cell{ Decimation ratio. Valid power decimation values are 1,2, or 4. The total combined decimation of the capture memory path and power meter path cannot exceed the total decimation supported by the instrument. }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current RF measure setup.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

      - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to
      set a parameter to a value that is outside of the range for the specified pins.

      - #ERR_INVALID_PARAMETER - An attempt is made to set
      a parameter to a value that is not valid for the specified pins.

      @par Examples

      @code
RF.DefineSetup ("MySetup", MyMsrPins, RF_MEASURE);
RF.ResolveSetup("MySetup");
RF.SetMeasure (MyMsrPins, RF_SCALAR, -10.0dBm, 2.4GHz, 10kHz, 3, RF_AVERAGE_POWER);
RF.SetMeasureEnvelopePower(MyMsrPins, 512, 0, 1);
RF.Prepare();
RF.StartMeasure (MyMsrPins);
FloatM1D MeasPower, MySimMeasData;
RF.ReadPower (MyMsrPins, MeasPower, MySimMeasData);
RF.ReadEnvelopePower(MyMsrPins);
      @endcode

      @par See Also

      - <i>ReadPower() - </i>Reads back the power in dBm.
      - <i>ReadEnvelopePower() - </i>Reads back the power in dBm.
      */
      static void SetMeasureEnvelopePower (const PinML& Pins, const UnsignedS& Window, const UnsignedS& Hold, const UnsignedS& Ratio);

      /** @} */
      /** @addtogroup RF_MEAS
      @{
      */
      /**
      @par Synopsis

      - void RF.SetMeasureEnvelopePowerM (Pins, Window, Hold, Ratio);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ UnsignedM1D Window }
           @cell{ I }
           @cell{ Window size in samples }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ UnsignedM1D Hold }
           @cell{ I }
           @cell{ Samples to hold }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ UnsignedM1D Ratio }
           @cell{ I }
           @cell{ Envelope power ratio }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
      @endtable

      @par Description

      Sets up the tester to perform an envelope power measurement.  
      This is the multisites version of SetMeasureEnvelopPower.
      Only applicable for RF systems with Hummingbird or WDSP digitizers.

      @par Arguments
                
      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ A pin group consisting of RF pins }
        @endrow
        @startrow
           @cell{ Window }
           @cell{ The window size in samples. For the WDSP, window size must be a modulo 8 value. }
        @endrow
        @startrow
           @cell{ Hold }
           @cell{ Number of samples to hold before accumulation. For the WDSP, hold must be a modulo 8 value. }
        @endrow
        @startrow
           @cell{ Ratio }
           @cell{ Decimation ratio. Valid power decimation values are 1,2, or 4. The total combined decimation of the capture memory path and power meter path cannot exceed the total decimation supported by the instrument. }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current RF measure setup.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

      - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to
      set a parameter to a value that is outside of the range for the specified pins.

      - #ERR_INVALID_PARAMETER - An attempt is made to set
      a parameter to a value that is not valid for the specified pins.

      @par Examples

      @code
RF.DefineSetup ("MySetup", MyMsrPins, RF_MEASURE);
RF.ResolveSetup("MySetup");
RF.SetMeasure (MyMsrPins, RF_SCALAR, -10.0dBm, 2.4GHz, 10kHz, 3, RF_AVERAGE_POWER);
RF.SetMeasureEnvelopePowerM(MyMsrPins, 512, 0, 1);
RF.Prepare();
RF.StartMeasure (MyMsrPins);
FloatM1D MeasPower, MySimMeasData;
RF.ReadPower (MyMsrPins, MeasPower, MySimMeasData);
RF.ReadEnvelopePower(MyMsrPins);
      @endcode

      @par See Also

      - <i>ReadPower() - </i>Reads back the power in dBm.
      - <i>ReadEnvelopePower() - </i>Reads back the power in dBm.
      */
      /** See @ref SetMeasureEnvelopePowerM() */
      static void SetMeasureEnvelopePowerM (const PinML& Pin, const UnsignedM& Window, const UnsignedM& Hold, const UnsignedS& Ratio);
      /** See @ref SetMeasureEnvelopePowerM() */
      static void SetMeasureEnvelopePowerM (const PinML& Pins, const UnsignedM1D& Window, const UnsignedM1D& Hold, const UnsignedS& Ratio);
      
      /** @} */
      /** @addtogroup RF_MEAS_GET
      @{
      */
      /**
      @par Synopsis

      - Mode = RF.GetMeasureMode (Pins);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @header{ Return }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ @ref RFMeasureModeM1D }
           @cell{ O }
           @stackcell3{ #RF_SCALAR, #RF_INCIDENT, #RF_REFLECTED }
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ V,V,V}
        @endrow
      @endtable

      @par Description

      Returns the measure mode for the given pins.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ A pin group consisting of RF pins }
        @endrow
        @startrow
           @cell{ Return }
           @cell{ Type of measurement made:
                  - #RF_SCALAR
                  - #RF_INCIDENT
                  - #RF_REFLECTED }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      @par Examples

      @code
RF.SetMeasure (MyMsrPins, RF_SCALAR, -10.0dBm, 2.4GHz, 10kHz, 
    3, RF_AVERAGE_POWER);
RFMeasureModeM1D Mode = RF.GetMeasureMode (MyMsrPins);
      @endcode

      @par See Also

      - SetMeasure() - Sets the parameters for a narrowband measurement
      */
      static RFMeasureModeM GetMeasureMode (const PinM& Pin);

      /** See @ref GetMeasureMode() */
      static RFMeasureModeM1D GetMeasureMode (const PinML& Pins);
      /**
      @par Synopsis

      - Level = RF.GetMeasureLevel (Pins);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @header{ Return }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ FloatM1D }
           @cell{ O }
           @cell{ Level in dBm }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
      @endtable

      @par Description

      Returns the max level to be measured for the given pins.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ A pin group consisting of RF pins }
        @endrow
        @startrow
           @cell{ Return }
           @cell{ The max level to be measured. }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      @par Examples

      @code
RF.SetMeasure (MyMsrPins, RF_SCALAR, -10.0dBm, 2.4GHz, 10kHz);
FloatM1D Level = RF.GetMeasureLevel (MyMsrPins);
      @endcode

      @par See Also

      - SetMeasure() - Sets the parameters for a narrowband measurement
      */
      static FloatM GetMeasureLevel (const PinM& Pin);

      /** See @ref GetMeasureLevel() */
      static FloatM1D GetMeasureLevel (const PinML& Pins);
      /**
      @par Synopsis

      - Frequency = RF.GetMeasureFrequency (Pins);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @header{ Return }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ FloatM1D }
           @cell{ O }
           @cell{ Frequency in Hz }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
      @endtable

      @par Description

      Returns the frequency to be measured for the given pins.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ A pin group consisting of RF pins }
        @endrow
        @startrow
           @cell{ Return }
           @cell{ The frequency to be measured. }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      @par Examples

      @code
RF.SetMeasure (MyMsrPins, RF_SCALAR, -10.0dBm, 2.4GHz, 10kHz);
FloatM1D MeasFrequency = RF.GetMeasureFrequency (MyMsrPins);
      @endcode

      @par See Also

      - SetMeasure() - Sets the parameters for a narrowband measurement
      */
      static FloatM GetMeasureFrequency (const PinM& Pin);

      /** See @ref GetMeasureFrequency() */
      static FloatM1D GetMeasureFrequency (const PinML& Pins);
	   
      /**
      @par Synopsis

      - Frequency = RF.GetSweptMeasureFrequencies ();

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @header{ Return }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ FloatS1D }
           @cell{ O }
           @cell{ Frequencies in Hz }
           @cell{ X }
           @emptycell
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ V }
        @endrow
      @endtable

      @par Description

	  Returns the list of frequencies measured during a Swept measurement sweep.
	  
	  When using Reddragon in default frequency grid mode, this list can be different from the requested user frequencies, as interpolation will be applied using measurements from the default calibrated frequencies.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Return }
           @cell{ The frequencies to be measured. }
        @endrow
      @endtable

      @par Context

      @par Errors

      @par Examples

      @code
RF.SetMeasure1PortSwept (MyMsrPins, -25.0, startFreq, stopFreq, freqStep);	   
FloatS1D MeasFrequencies = RF.GetSweptMeasureFrequencies (); 
      @endcode

      @par See Also

	  - <i>SetMeasure1PortSwept() - </i>Sets the parameters for a 
	    swept S-parameter measurement
      */
      static FloatS1D GetSweptMeasureFrequencies ();

      /**
      @par Synopsis

      - ResolutionBandwidth = RF.GetMeasureResolutionBandwidth (Pins);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @header{ Return }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ FloatM1D }
           @cell{ O }
           @cell{ Resolution bandwidth setting in Hz }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
      @endtable

      @par Description

      Returns the resolution bandwidth for the given pins.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ A pin group consisting of RF pins }
        @endrow
        @startrow
           @cell{ Return }
           @cell{ The resolution bandwidth the user specified in Hz }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      @par Examples

      @code
RF.SetMeasure (MyMsrPins, RF_SCALAR, -10.0dBm, 2.4GHz, 10kHz);
FloatM1D Bandwidth = RF.GetMeasureResolutionBandwidth (MyMsrPins);
      @endcode

      @par See Also

      - SetMeasure() - Sets the parameters for a narrowband measurement
      */
      static FloatM GetMeasureResolutionBandwidth (const PinM& Pin);

      /** See @ref GetMeasureResolutionBandwidth() */
      static FloatM1D GetMeasureResolutionBandwidth (const PinML& Pins);
      /**
      @par Synopsis

      - Averages = RF.GetMeasureAverages (Pins);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @header{ Return }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ UnsignedM1D }
           @cell{ O }
           @cell{ Number of averages }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
      @endtable

      @par Description

      Returns the number of averages performed on the given pins.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ A pin group consisting of RF pins }
        @endrow
        @startrow
           @cell{ Return }
           @cell{ The number of measure averages. }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      @par Examples

      @code
RF.SetMeasure (MyMsrPins, RF_SCALAR, -10.0dBm, 2.4GHz, 10kHz);
UnsignedM1D Averages = RF.GetMeasureAverages (MyMsrPins);
      @endcode

      @par See Also

      - SetMeasure() - Sets the parameters for a narrowband measurement
      */
      static UnsignedM GetMeasureAverages (const PinM& Pin);

      /** See @ref GetMeasureAverages() */
      static UnsignedM1D GetMeasureAverages (const PinML& Pins);
      /**
      @par Synopsis

      - Mode = RF.GetMeasureAverageMode (Pins);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @header{ Return }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ @ref RFAverageModeM1D }
           @cell{ O }
           @stackcell2{ #RF_AVERAGE_UTP, #RF_AVERAGE_POWER }
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ V,V}
        @endrow
      @endtable

      @par Description

      Returns the measure average mode for the given pins.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ A pin group consisting of RF pins }
        @endrow
        @startrow
           @cell{ Return }
           @cell{ Type average mode:
                  - #RF_AVERAGE_UTP - Average over number of UTPs
                  - #RF_AVERAGE_POWER - Average over number of samples }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      @par Examples

      @code
RF.SetMeasure (MyMsrPins, RF_SCALAR, -10.0dBm, 2.4GHz, 10kHz);
RFAverageModeM1D AvgMode = RF.GetMeasureAverageMode (MyMsrPins);
      @endcode

      @par See Also

      - SetMeasure() - Sets the parameters for a narrowband measurement
      */
      static RFAverageModeM GetMeasureAverageMode (const PinM& Pin);

      /** See @ref GetMeasureAverageMode() */
      static RFAverageModeM1D GetMeasureAverageMode (const PinML& Pins);
      /** @} */
      /** @addtogroup RF_MEAS
      @{
      */

      /**
      @par Synopsis

      - RF.ReadPower (Pins, Power, SimData);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ FloatM1D Power }
           @cell{ O }
           @cell{ Power of the acquired data in dBm }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ FloatM1D SimData }
           @cell{ I }
           @cell{ Simulated power }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
      @endtable

      @par Description

      Returns the result of a standard RF measurement. It waits for the data acquisition to be completed.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ Pin group consisting of RF pins }
        @endrow
        @startrow
           @cell{ Power }
           @cell{ Power level in dBm. }
        @endrow
        @startrow
           @cell{ SimData }
           @cell{ A simulated value. In simulator mode this value is
                  returned back as a measurement result if it's not
                  overridden by an active simulator database. If #UTL_VOID
                  is passed\, the instrument drivers will be called
                  to produce a simulated result (typically zero). }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup. To be used after a
      call to @ref SetMeasure() and @ref StartMeasure(). Not
	  applicable when measure mode is set to #RF_MEASURE_VECTOR or 
	  #RF_MEASURE_SWEPT in 
	  @ref SetMeasure(). 

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      - #ERR_INVALID_CONTEXT - An attempt is made to read measurement
      results and the last measurement for the given pins has not
      been started with <i>RF.StartMeasure</i>.

      @par Examples

      @code
RF.DefineSetup ("MySetup", MyMsrPins, RF_MEASURE);
RF.ResolveSetup("MySetup");
// . . .
RF.SelectSetup ("MySetup");
RF.SetMeasure (MyMsrPins, RF_SCALAR, -10.0dBm, 2.4GHz, 10kHz);
RF.Prepare();
RF.StartMeasure (MyMsrPins);
FloatM1D MsrPower, MySimMsrData;
RF.ReadPower (MyMsrPins, MsrPower, MySimMsrData);
      @endcode

      @par See Also

      - <i>StartMeasure() - </i>Causes data to be acquired.
      - <i>SetMeasure() - </i>Sets the parameters for a narrowband measurement.
      */
      static void ReadPower (const PinM& Pin, FloatM& Power, const FloatM& SimData);

      /** See @ref ReadPower() */
      static void ReadPower (const PinML& Pins, FloatM1D& Power, const FloatM1D& SimData);
      /** @} */
      /** @addtogroup RF_MEAS_USER
      @{
      */

      /**
      @par Synopsis

      - void RF.ReadEnvelopePower (Pins, Power, SimData);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ FloatM1D Power }
           @cell{ O }
           @cell{ Power of the acquired data in dBm }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ FloatM1D SimData }
           @cell{ I }
           @cell{ Simulated power }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
      @endtable

      @par Description

      Returns the result of a standard RF measurement. It waits for the data acquisition to be completed.
              
      @note
      An equivalent capture of real rather than complex values will
      result in a power measurement 3dB less than the power measurement based on a capture of complex values. The scaling of 
      envelope power measurements for non-sinusoidal waveforms and/or non-coherent captures are the responsibility of the user.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ Pin group consisting of RF pins }
        @endrow
        @startrow
           @cell{ Power }
           @cell{ Power level in dBm. }
        @endrow
        @startrow
           @cell{ SimData }
           @cell{ A simulated value. In simulator mode this value is
                  returned back as a measurement result if it's not
                  overridden by an active simulator database. If #UTL_VOID
                  is passed\, the instrument drivers will be called
                  to produce a simulated result (typically zero). }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup. To be used after a
      call to @ref SetMeasure() and @ref StartMeasure(). Not
      applicable when measure mode is set to #RF_MEASURE_VECTOR in @ref SetMeasure().

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      - #ERR_INVALID_CONTEXT - An attempt is made to read measurement
      results and the last measurement for the given pins has not
      been started with StartMeasure().

      @par Examples

      @code
RF.DefineSetup ("MySetup", MyMsrPins, RF_MEASURE);
RF.ResolveSetup("MySetup");
// . . .
RF.SelectSetup ("MySetup");
RF.SetMeasure (MyMsrPins, RF_SCALAR, -10.0dBm, 2.4GHz, 10kHz);
RF.Prepare();
RF.StartMeasure (MyMsrPins);
FloatM1D MsrPower, MySimMsrData;
RF.ReadEnvelopePower (MyMsrPins, MsrPower, MySimMsrData);
      @endcode

      @par See Also

      - StartMeasure() - Causes data to be acquired.
      - SetMeasure() - Sets the parameters for a narrowband measurement
      - SetMeasureEnvelopePower() - Sets up the tester to perform an envelope power measurement.
      */
      static void ReadEnvelopePower (const PinM& Pin, FloatM& Power, const FloatM& SimData);

      /** See @ref ReadPower() */
      static void ReadEnvelopePower (const PinML& Pins, FloatM1D& Power, const FloatM1D& SimData);
      /** @} */
      /** @addtogroup RF_MEAS_USER
      @{
      */

      /**
      @par Synopsis

      <table border="0">
      <tr><td>void </td><td>RF.SetMeasureUser </td><td>(Pins, </td><td>Mode, </td><td>MaxLevel, </td><td>Frequency, </td><td>LOOffset, </td><td>FilterType, </td><td>FilterFrequency,</td><td>DiplexerFrequency,<td>Performance,</td><td>SyncMode,</td><td>harmonic);</td></td></tr>
      <tr><td>void </td><td>RF.SetMeasureUser </td><td>(Pins, </td><td>Mode, </td><td>MaxLevel, </td><td>Frequency, </td><td>LOOffset, </td><td>OccupiedBandwidth,</td><td></td><td></td><td>Performance,</td><td>SyncMode,</td><td>harmonic);</td></tr>
      </table>
      @newline
      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ @ref RFMeasureModeS Mode }
           @cell{ I }
           @stackcell3{ #RF_SCALAR, #RF_INCIDENT, #RF_REFLECTED }
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
        @endrow
        @startrow
           @cell{ FloatM1D MaxLevel }
           @cell{ I }
           @cell{ Power levels in dBm }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ FloatM1D Frequency }
           @cell{ I }
           @cell{ Frequencies in Hz }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ FloatM1D LOOffset }
           @cell{ I }
           @cell{ LO frequency offset in Hz }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ @ref RFFilterTypeS FilterType }
           @cell{ I }
           @stackcell4{ #RF_FILTER_BAND_PASS, #RF_FILTER_LOW_PASS, #RF_FILTER_HIGH_PASS, #RF_FILTER_NONE }
           @stackcell4{ X,X, , }
           @stackcell4{ X,X, , }
           @stackcell4{  ,X, , }
           @stackcell4{ X,X, , }
           @stackcell4{ X,X,X,X}
           @stackcell4{ X,X,X,X}
        @endrow
        @startrow
           @cell{ FloatM1D IF_FilterFrequency }
           @cell{ I }
           @cell{ IF Filter frequency in Hz }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ FloatM1D DiplexerFrequency }
           @cell{ I }
           @cell{ Diplexer frequency in Hz }
           @cell{ X }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ FloatM1D OccupiedBandwidth }
           @cell{ I }
           @cell{ Occupied bandwidth in Hz }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ @ref RFPerformanceS Performance }
           @cell{ I }
           @stackcell2{ #RF_PERFORMANCE_HIGH_LINEARITY, #RF_PERFORMANCE_HIGH_SNR }
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
        @endrow
        @startrow
           @cell{ @ref RFSyncModeS SyncMode }
           @cell{ I }
           @stackcell2{ #RF_SYNC_MODE_SYNCHRONOUS, #RF_SYNC_MODE_ASYNCHRONOUS }
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
        @endrow
        @startrow
           @cell{ UnsignedM Harmonic }
           @cell{ I }
           @cell{ Harmonic number }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
        @endrow
      @endtable

      @par Description

      Sets up the tester to perform a wide band RF measurement. If
      an occupied bandwidth is specified, diplexers and low pass filters
      will be selected accordingly. If a band pass filter is specified,
      the filter frequency will define the center frequency of the
      filter. If a low pass filter is specified, the filter frequency
      will define the cutoff frequency of the filter. If the requested
      filter frequency is greater than the highest frequency for that
      filter type, no filtering will be performed. If a diplexer frequency
      is omitted it will be selected based on the frequency to be measured.
      
      A call to @ref SetDigitizer() is required in order to define the
      digitizer settings.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ A pin group consisting of RF pins. }
        @endrow
        @startrow
           @cell{ Mode }
           @cell{ The type of measurement to be made:
                  - #RF_SCALAR
                  - #RF_INCIDENT
                  - #RF_REFLECTED }
        @endrow
        @startrow
           @cell{ MaxLevel }
           @cell{ The highest power level expected to be measured.
                  This is used to properly set attenuation and gain stages. }
        @endrow
        @startrow
           @cell{ Frequency }
           @cell{ The frequency whose level will be measured. }
        @endrow
        @startrow
           @cell{ LOOffset }
           @cell{ The offset added to the measurement frequency to determine the frequency of the local oscillator. }
        @endrow
        @startrow
           @cell{ FilterType }
           @cell{ Optional type of filter used to reject unwanted signals:
                  - #RF_FILTER_BAND_PASS
                  - #RF_FILTER_LOW_PASS
                  - #RF_FILTER_HIGH_PASS
                  - #RF_FILTER_NONE }
        @endrow
        @startrow
           @cell{ IF_FilterFrequency }
           @cell{ Optional cutoff or center IF frequency filter used to reject unwanted signals. }
        @endrow
        @startrow
           @cell{ DiplexerFrequency }
           @cell{ Optional frequency for diplexer selection. It can be set to #UTL_VOID to disable it.}
        @endrow
        @startrow
           @cell{ OccupiedBandwidth }
           @cell{ Optional occupied bandwidth in Hz used to select diplexers and filters. }
        @endrow
        @startrow
           @cell{ Performance }
           @cell{ One of #RF_PERFORMANCE :
                - #RF_PERFORMANCE_HIGH_LINEARITY - (default) High linearity\, 
                   best for two tone and narrow bandwidth modulation standards. Signal chain is optimized for Linearity.
                - #RF_PERFORMANCE_HIGH_SNR - High signal-to-noise 
                   ratio\, best for wide bandwidth modulation standards. Signal chain is optimized for signal-to-noise ratio. }
        @endrow
        @startrow
           @cell{ SyncMode }
           @cell{ One of #RF_SYNC_MODE :
                - #RF_SYNC_MODE_SYNCHRONOUS - (default) Use for coherent signals
                - #RF_SYNC_MODE_ASYNCHRONOUS - Hanning window is applied to the capture data }
        @endrow
        @startrow
           @cell{ Harmonic }
           @cell{ Harmonic to be measured. The default is 1, to measure the primary signal.}
        @endrow
      @endtable  
      @newline
      
      @par RedDragon Supported Filters by Carrier Frequency 
      
      @starttable
        @startrow
           @header{ FC   }
           @header{ RFmin(MHz)  }
           @header{ RFmax(MHz)  }
           @header{ IFcenter(MHz)  }
           @header{ BW(MHz)  }
           @header{ Diplexer Frequency (MHz)  }
           @header{ IF Filter Frequency(MHz/Type)  }
           @header{ Digitizer Filter Frequency(MHz)  }
        @endrow
        @startrow
           @cell{ A }
           @cell{ 600 }
           @cell{ 8500 }
           @cell{ 204 }
           @cell{ 400 }
           @cell{ 400 }
           @cell{ 1000 LPF }
           @cell{ 900 LPF }
        @endrow
        @startrow
           @cell{ B }
           @cell{ 1200 }
           @cell{ 8500 }
           @cell{ 430 }
           @cell{ 840 }
           @cell{ 800 }
           @cell{ 1000 LPF }
           @cell{ 900 LPF }
        @endrow
        @startrow
           @cell{ C }
           @cell{ 4800 }
           @cell{ 8500 }
           @cell{ 1700 }
           @cell{ 1400 }
           @cell{ 3200 }
           @cell{ 1000 HPF }
           @cell{ 2400 LPF }
        @endrow
        @startrow
           @cell{ D }
           @cell{ 10 }
           @cell{ 600 }
           @cell{ 5.5 }
           @cell{ 6 }
           @cell{ 7 }
           @cell{ 50 LPF }
           @cell{ 900 LPF }
        @endrow
        @startrow
           @cell{ E }
           @cell{ 400 }
           @cell{ 600 }
           @cell{ 104 }
           @cell{ 200 }
           @cell{ 200 }
           @cell{ 200 LPF }
           @cell{ 900 LPF }
        @endrow
      @endtable


      @par Context

      Pins have to be part of the current setup.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

      - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to
      set a parameter to a value that is outside of the range for the specified pins.

      - #ERR_INVALID_PARAMETER - An attempt is made to set
      a parameter to a value that is not valid for the specified pins.

      @par Examples

      @code
RF.DefineSetup ("MySetup", MyMsrPins, RF_MEASURE);
RF.ResolveSetup("MySetup");
// . . .
RF.SelectSetup ("MySetup");
RF.SetMeasureUser (MyMsrPins, RF_SCALAR, -10.0dBm, 2.4GHz, 1.0kHz,
 RF_FILTER_LOW_PASS, 50.0kHz);
RF.SetDigitizer (MyMsrPins, 20.0MHz, 8192, 10kHz,
    RF_HIGH_PRECISION, 3, RF_AVERAGE_POWER, 1, false);
RF.Prepare();
RF.StartMeasure (MyMsrPins);
FloatM1D MyUserPower, MyUserSimData;
RF.ReadPowerUser (MyMsrPins, 2.4GHz, MyUserPower, MyUserSimData);
      @endcode

      @par See Also

      - StartMeasure() - Causes data to be acquired.
      - ReadPowerUser() - Reads back the power of the acquired data.
      */
      static void SetMeasureUser (const PinML& Pins, const RFMeasureModeS& Mode, const FloatM& MaxLevel, const FloatM& Frequency, const FloatM& LOOffset, const RFFilterTypeS& FilterType, const FloatM& IF_FilterFrequency, const FloatM& DiplexerFrequency = UTL_VOID, const RFPerformanceS& Performance = RF_PERFORMANCE_HIGH_LINEARITY, const RFSyncModeS& SyncMode = RF_SYNC_MODE_SYNCHRONOUS, const UnsignedM& Harmonic = 1);

      /** See @ref SetMeasureUser() */
      static void SetMeasureUser (const PinML& Pins, const RFMeasureModeS& Mode, const FloatM1D& MaxLevel, const FloatM1D& Frequency, const FloatM1D& LOOffset, const RFFilterTypeS& FilterType, const FloatM1D& IF_FilterFrequency, const FloatM1D& DiplexerFrequency = UTL_VOID, const RFPerformanceS& Performance = RF_PERFORMANCE_HIGH_LINEARITY, const RFSyncModeS& SyncMode = RF_SYNC_MODE_SYNCHRONOUS, const UnsignedM& Harmonic = 1);

      /** See @ref SetMeasureUser() */
      static void SetMeasureUser (const PinML& Pins, const RFMeasureModeS& Mode, const FloatM& MaxLevel, const FloatM& Frequency, const FloatM& LOOffset, const FloatM& OccupiedBandwidth, const RFPerformanceS& Performance = RF_PERFORMANCE_HIGH_LINEARITY, const RFSyncModeS& SyncMode = RF_SYNC_MODE_SYNCHRONOUS, const UnsignedM& Harmonic = 1);

      /** See @ref SetMeasureUser() */
      static void SetMeasureUser (const PinML& Pins, const RFMeasureModeS& Mode, const FloatM1D& MaxLevel, const FloatM1D& Frequency, const FloatM1D& LOOffset, const FloatM1D& OccupiedBandwidth, const RFPerformanceS& Performance = RF_PERFORMANCE_HIGH_LINEARITY, const RFSyncModeS& SyncMode = RF_SYNC_MODE_SYNCHRONOUS, const UnsignedM& Harmonic = 1);


      /**
      @par Synopsis

      <table border="0">
      <tr><td>RF.SetMeasureUser </td><td>(Pins, </td><td>Mode, </td><td>Frequency, </td><td>LOOffset, </td><td>FilterType, </td><td>IF_FilterFrequency, </td><td>Path, </td><td>RXDSA, </td><td>IFDSA, </td></td><td>DiplexerFrequency, <td>SyncMode);</td></tr>
      <tr><td>RF.SetMeasureUser </td><td>(Pins, </td><td>Mode, </td><td>Frequency, </td><td>LOOffset, </td><td>OccupiedBandwidth,</td><td>           </td><td>Path, </td><td>RXDSA, </td><td>IFDSA, </td></td><td><td>SyncMode);</td></tr>
      </table>
      @newline
      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @emptycell
           @emptycell
           @cell{ X }
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ @ref RFMeasureModeS Mode }
           @cell{ I }
           @stackcell3{ #RF_SCALAR, #RF_INCIDENT, #RF_REFLECTED }
           @emptycell
           @emptycell
           @stackcell3{ X,X,X}
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ FloatM1D Frequency }
           @cell{ I }
           @cell{ Frequencies in Hz }
           @emptycell
           @emptycell
           @cell{ X }
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ FloatM1D LOOffset }
           @cell{ I }
           @cell{ LO frequency offset in Hz }
           @emptycell
           @emptycell
           @cell{ X }
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ @ref RFFilterTypeS FilterType }
           @cell{ I }
           @stackcell4{ #RF_FILTER_BAND_PASS, #RF_FILTER_LOW_PASS, #RF_FILTER_HIGH_PASS, #RF_FILTER_NONE }
           @emptycell
           @emptycell
           @stackcell4{  ,X, , }
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ FloatM1D IF_FilterFrequency }
           @cell{ I }
           @cell{ Filter frequency in Hz }
           @emptycell
           @emptycell
           @cell{ X }
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ FloatM1D OccupiedBandwidth }
           @cell{ I }
           @cell{ Occupied bandwidth in Hz }
           @emptycell
           @emptycell
           @cell{ X }
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ @ref RFPathS Path }
           @cell{ I }
           @cell{ One of #RF_PATH }
           @emptycell
           @emptycell
           @cell{ X}
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ FloatM1D RXDSA }
           @cell{ I }
           @cell{ RXDSA setting in dB }
           @emptycell
           @emptycell
           @cell{ X }
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ FloatM1D IFDSA }
           @cell{ I }
           @cell{ IFDSA setting in dB }
           @emptycell
           @emptycell
           @cell{ X }
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ FloatM1D DiplexerFrequency }
           @cell{ I }
           @cell{ Diplexer frequency in Hz }
           @emptycell
           @emptycell
           @cell{ X }
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ @ref RFSyncModeS SyncMode }
           @cell{ I }
           @stackcell2{ #RF_SYNC_MODE_SYNCHRONOUS, #RF_SYNC_MODE_ASYNCHRONOUS }
           @emptycell
           @emptycell
           @stackcell2{ X,X}
           @emptycell
           @emptycell
           @emptycell
        @endrow
      @endtable

      @par Description
                
      This Nighthawk-specific version of SetMeasureUser allows setting the 
      Nighthawk RFDSA and IFDSA gains.

      Sets up the tester to perform a wide band RF measurement. If
      an occupied bandwidth is specified, diplexers and low pass filters
      will be selected accordingly. If a band pass filter is specified,
      the filter frequency will define the center frequency of the
      filter. If a low pass filter is specified, the filter frequency
      will define the cutoff frequency of the filter. If the requested
      filter frequency is greater than the highest frequency for that
      filter type, no filtering will be performed. If a diplexer frequency
      is omitted it will be selected based on the frequency to be measured.

      A call to @ref SetDigitizer() is required in order to define the
      digitizer settings.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ A pin group consisting of RF pins. }
        @endrow
        @startrow
           @cell{ Mode }
           @cell{ The type of measurement to be made:
                  - #RF_SCALAR
                  - #RF_INCIDENT
                  - #RF_REFLECTED }
        @endrow
        @startrow
           @cell{ Frequency }
           @cell{ The frequency whose level will be measured. }
        @endrow
        @startrow
           @cell{ LOOffset }
           @cell{ The offset added to the measurement frequency to determine the frequency of the local oscillator. }
        @endrow
        @startrow
           @cell{ FilterType }
           @cell{ Optional type of filter used to reject unwanted signals:
                  - #RF_FILTER_BAND_PASS
                  - #RF_FILTER_LOW_PASS
                  - #RF_FILTER_HIGH_PASS
                  - #RF_FILTER_NONE }
        @endrow
        @startrow
           @cell{ IF_FilterFrequency }
           @cell{ Optional cutoff or center IF frequency filter used to reject unwanted signals. }
        @endrow
        @startrow
           @cell{ OccupiedBandwidth }
           @cell{ Optional occupied bandwidth in Hz used to select diplexers and filters. }
        @endrow
        @startrow
           @cell{ RFPath }
           @cell{ One of #RF_PATH :
                   - #RF_THRU_THRU -
                   - #RF_GAIN_THRU -
                   - #RF_THRU_GAIN -
                   - #RF_GAIN_GAIN - }
        @endrow
        @startrow
           @cell{ RXDSA }
           @cell{ RXDSA setting in dB }
        @endrow
        @startrow
           @cell{ IFDSA }
           @cell{ IFDSA setting in dB }
        @endrow
        @startrow
           @cell{ DiplexerFrequency }
           @cell{ Optional frequency for diplexer selection. }
        @endrow
        @startrow
           @cell{ SyncMode }
           @cell{ One of #RF_SYNC_MODE :
		            - #RF_SYNC_MODE_SYNCHRONOUS - (default) Use for coherent signals
		            - #RF_SYNC_MODE_ASYNCHRONOUS - Hanning window is applied to the capture data }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

      - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to
      set a parameter to a value that is outside of the range for the specified pins.

      - #ERR_INVALID_PARAMETER - An attempt is made to set
      a parameter to a value that is not valid for the specified pins.

      @par Examples

      @code
RF.DefineSetup ("MySetup", MyMsrPins, RF_MEASURE);
RF.ResolveSetup("MySetup");
// . . .
RF.SelectSetup ("MySetup");
RF.SetMeasureUser (MyMsrPins, RF_SCALAR, 2.4GHz, 1.0kHz,
 RF_FILTER_LOW_PASS, 50.0kHz, RF_THRU_GAIN, 5dB, 5dB);
RF.SetDigitizer (MyMsrPins, 20.0MHz, 8192, 10kHz,
    RF_HIGH_PRECISION, 3, RF_AVERAGE_POWER, 1, false);
RF.Prepare();
RF.StartMeasure (MyMsrPins);
FloatM1D MyUserPower, MyUserSimData;
RF.ReadPowerUser (MyMsrPins, 2.4GHz, MyUserPower, MyUserSimData);
      @endcode

      @par See Also

      - StartMeasure() - Causes data to be acquired.
      - ReadPowerUser() - Reads back the power of the acquired data.
      */
      static void SetMeasureUser (const PinML& Pins, const RFMeasureModeS& Mode, const FloatM& Frequency, const FloatM& LOOffset, const RFFilterTypeS& FilterType, const FloatM& IF_FilterFrequency, const RFPathS& Path, const FloatM& RXDSA, const FloatM& IFDSA, const FloatM& DiplexerFrequency = UTL_VOID, const RFSyncModeS& SyncMode = RF_SYNC_MODE_SYNCHRONOUS);

      /** See @ref SetMeasureUser(const PinML& Pins, const RFMeasureModeS& Mode, const FloatM& Frequency, const FloatM& LOOffset, const RFFilterTypeS& FilterType, const FloatM& IF_FilterFrequency, const RFPathS& Path, const FloatM& RXDSA, const FloatM& IFDSA, const FloatM& DiplexerFrequency, const RFSyncModeS& SyncMode) "Nighthawk RF.SetMeasureUser()"*/
      static void SetMeasureUser (const PinML& Pins, const RFMeasureModeS& Mode, const FloatM1D& Frequency, const FloatM1D& LOOffset, const RFFilterTypeS& FilterType, const FloatM1D& IF_FilterFrequency, const RFPathS& Path, const FloatM1D& RXDSA, const FloatM1D& IFDSA, const FloatM1D& DiplexerFrequency = UTL_VOID, const RFSyncModeS& SyncMode = RF_SYNC_MODE_SYNCHRONOUS);

      /** See @ref SetMeasureUser(const PinML& Pins, const RFMeasureModeS& Mode, const FloatM& Frequency, const FloatM& LOOffset, const RFFilterTypeS& FilterType, const FloatM& IF_FilterFrequency, const RFPathS& Path, const FloatM& RXDSA, const FloatM& IFDSA, const FloatM& DiplexerFrequency, const RFSyncModeS& SyncMode) "Nighthawk RF.SetMeasureUser()"*/
      static void SetMeasureUser (const PinML& Pins, const RFMeasureModeS& Mode, const FloatM& Frequency, const FloatM& LOOffset, const FloatM& OccupiedBandwidth, const RFPathS& Path, const FloatM& RXDSA, const FloatM& IFDSA, const RFSyncModeS& SyncMode = RF_SYNC_MODE_SYNCHRONOUS);

      /** See @ref SetMeasureUser(const PinML& Pins, const RFMeasureModeS& Mode, const FloatM& Frequency, const FloatM& LOOffset, const RFFilterTypeS& FilterType, const FloatM& IF_FilterFrequency, const RFPathS& Path, const FloatM& RXDSA, const FloatM& IFDSA, const FloatM& DiplexerFrequency, const RFSyncModeS& SyncMode) "Nighthawk RF.SetMeasureUser()"*/
      static void SetMeasureUser (const PinML& Pins, const RFMeasureModeS& Mode, const FloatM1D& Frequency, const FloatM1D& LOOffset, const FloatM1D& OccupiedBandwidth, const RFPathS& Path, const FloatM1D& RXDSA, const FloatM1D& IFDSA, const RFSyncModeS& SyncMode = RF_SYNC_MODE_SYNCHRONOUS);
      
      
      /** @} */
      /** @addtogroup RF_MEAS_GET
      @{
      */
      /**
      @par Synopsis

      - Offset = RF.GetMeasureLOOffset (Pins);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @header{ Return }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ FloatM1D }
           @cell{ O }
           @cell{ LO offset in Hz }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
      @endtable

      @par Description

      Returns the local oscillator offset in Hz for the given pins.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ A pin group consisting of RF pins }
        @endrow
        @startrow
           @cell{ Return }
           @cell{ The LO offset in Hz. }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      @par Examples

      @code
RF.SetMeasureUser (MyMsrPins, RF_SCALAR, -10.0dBm, 2.4GHz, 1.0kHz,
 RF_FILTER_LOW_PASS, 50.0kHz);
FloatM1D Offset = RF.GetMeasureLOOffset (MyMsrPins);
      @endcode

      @par See Also

      - SetMeasure() - Sets the parameters for a narrowband measurement
      - SetMeasureUser() - Sets the parameters for a wideband measurement
      */
      static FloatM GetMeasureLOOffset (const PinM& Pin);

      /** See @ref GetMeasureLOOffset() */
      static FloatM1D GetMeasureLOOffset (const PinML& Pins);
      /**
      @par Synopsis

      - Type = RF.GetMeasureFilterType (Pins);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @header{ Return }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ @ref RFFilterTypeM1D }
           @cell{ O }
           @stackcell4{ #RF_FILTER_BAND_PASS, #RF_FILTER_LOW_PASS, #RF_FILTER_HIGH_PASS, #RF_FILTER_NONE }
           @stackcell4{ X,X, , }
           @stackcell4{ X,X, , }
           @stackcell4{ X,X, , }
           @stackcell4{ X,X, , }
           @stackcell4{ X,X,X,X}
           @stackcell4{ X,X,X,X}
        @endrow
      @endtable

      @par Description

      Returns the filter type selected for the given pins.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ A pin group consisting of RF pins }
        @endrow
        @startrow
           @cell{ Return }
           @cell{ Type of filter used to reject unwanted signals:
                  - #RF_FILTER_BAND_PASS
                  - #RF_FILTER_LOW_PASS
                  - #RF_FILTER_HIGH_PASS
                  - #RF_FILTER_NONE }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      @par Examples

      @code
RF.SetMeasureUser (MyMsrPins, RF_SCALAR, -10.0dBm, 2.4GHz, 1.0kHz,
 RF_FILTER_LOW_PASS, 50.0kHz);
RFFilterTypeM1D Type = RF.GetMeasureFilterType (MyMsrPins);
      @endcode

      @par See Also

      - SetMeasureUser() - Sets the parameters for a wideband measurement
      */
      static RFFilterTypeM GetMeasureFilterType (const PinM& Pin);

      /** See @ref GetMeasureFilterType() */
      static RFFilterTypeM1D GetMeasureFilterType (const PinML& Pins);
      /**
      @par Synopsis

      - IF_FilterFrequency = RF.GetMeasureFilterFrequency (Pins);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @header{ Return }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ FloatM1D }
           @cell{ O }
           @cell{ IF Filter frequency in Hz }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
      @endtable

      @par Description

      Returns the frequency in Hz of the selected IF filter for the given pins.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ A pin group consisting of RF pins }
        @endrow
        @startrow
           @cell{ Return }
           @cell{ The frequency in Hz of the selected IF filter. }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      @par Examples

      @code
RF.SetMeasureUser (MyMsrPins, RF_SCALAR, -10.0dBm, 2.4GHz, 1.0kHz,
 RF_FILTER_LOW_PASS, 50.0kHz);
FloatM1D IF_FilterFrequency = RF.GetMeasureFilterFrequency (MyMsrPins);
      @endcode

      @par See Also

      - SetMeasureUser() - Sets the parameters for a wideband measurement
      */
      static FloatM GetMeasureFilterFrequency (const PinM& Pin);

      /** See @ref GetMeasureFilterFrequency() */
      static FloatM1D GetMeasureFilterFrequency (const PinML& Pins);
      /**
      @par Synopsis

      - Frequency = RF.GetMeasureDiplexerFrequency (Pins);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @header{ Return }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ FloatM1D }
           @cell{ O }
           @cell{ Filter frequency in Hz }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
        @endrow
      @endtable

      @par Description

      Returns the frequency in Hz of the selected diplexer for the given pins.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ A pin group consisting of RF pins }
        @endrow
        @startrow
           @cell{ Return }
           @cell{ The frequency in Hz of the selected diplexer. }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      @par Examples

      @code
RF.SetMeasureUser (MyMsrPins, RF_SCALAR, -10.0dBm, 2.4GHz, 1.0kHz,
 RF_FILTER_LOW_PASS, 50.0kHz, 10.0kHz);
FloatM1D DiplexerFrequency = RF.GetMeasureDiplexerFrequency (MyMsrPins);
      @endcode

      @par See Also

      - SetMeasureUser() - Sets the parameters for a wideband measurement
      */
      static FloatM GetMeasureDiplexerFrequency (const PinM& Pin);

      /** See @ref GetMeasureDiplexerFrequency() */
      static FloatM1D GetMeasureDiplexerFrequency (const PinML& Pins);
      /**
      @par Synopsis

      - BW = RF.GetMeasureOccupiedBandwidth(Pins);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @header{ Return }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ FloatM1D }
           @cell{ O }
           @cell{ Occupied bandwidth in Hz }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
      @endtable

      @par Description

      Returns the frequency in Hz of the occupied bandwidth from 
      SetMeasureUser() for the given pins.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ A pin group consisting of RF pins }
        @endrow
        @startrow
           @cell{ Return }
           @cell{ The frequency in Hz of the occupied bandwidth. }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      @par Examples

      @code
RF.SetMeasureUser (MyMsrPins, RF_SCALAR, -10.0dBm, 2.4GHz, 1.0kHz,
 RF_FILTER_LOW_PASS, 50.0kHz, 10.0kHz);
FloatM1D BW = RF.GetMeasureOccupiedBandwidth(MyMsrPins);
      @endcode

      @par See Also

      - SetMeasureUser() - Sets the parameters for a wideband measurement
      */
      static FloatM GetMeasureOccupiedBandwidth (const PinM& Pin);
      /** See @ref GetMeasureOccupiedBandwidth() */
      static FloatM1D GetMeasureOccupiedBandwidth (const PinML& Pins);
      /** @} */
      /** @addtogroup RF_MEAS_USER
      @{
      */
      /**
      @par Synopsis

      - RF.SetDigitizer (Pins, SampleRate, Samples, Averages = 1, AverageMode = RF_AVERAGE_UTP);
      - RF.SetDigitizer (Pins, SampleRate, Samples, FilterFrequency, Precision, Averages, AverageMode, Loops, LowSampling, SyncDDC, UTPSync);
      - RF.SetDigitizer (Pins, SampleRate, Samples, FilterType, FilterFrequency, Precision, Averages, AverageMode, Loops, LowSampling, SyncDDC, UTPSync);
      - RF.SetDigitizer (Pins, SampleRate, Samples, FilterFrequency, Precision, Averages, AverageMode, Loops, Carrier, FrequencyType, Frequency, SyncDDC, UTPSync);
      - RF.SetDigitizer (Pins, SampleRate, Samples, FilterType, FilterFrequency, Precision, Averages, AverageMode, Loops, Carrier, FrequencyType, Frequency, SyncDDC, UTPSync);
      - RF.SetDigitizer (Pins, ConverterRate, DecimationRatio, Samples, FilterFrequency, Precision, Averages, AverageMode, Loops, LowSampling, SyncDDC, UTPSync);
      - RF.SetDigitizer (Pins, ConverterRate, DecimationRatio, Samples, FilterType, FilterFrequency, Precision, Averages, AverageMode, Loops, LowSampling, SyncDDC, UTPSync);
      - RF.SetDigitizer (Pins, ConverterRate, DecimationRatio, Samples, FilterType, FilterFrequency, Precision, Averages, AverageMode, Loops, LowSampling, SyncMode, SyncDDC, UTPSync);
      - RF.SetDigitizer (Pins, ConverterRate, DecimationRatio, Samples, FilterFrequency, Precision, Averages, AverageMode, Loops, Carrier, FrequencyType, Frequency, SyncDDC, UTPSync);
      - RF.SetDigitizer (Pins, ConverterRate, DecimationRatio, Samples, FilterType, FilterFrequency, Precision, Averages, AverageMode, Loops, Carrier, FrequencyType, Frequency, SyncDDC, UTPSync);
      - RF.SetDigitizer (Pins, ConverterRate, DecimationRatio, Samples, FilterType, FilterFrequency, Precision, Averages, AverageMode, Loops, Carrier, FrequencyType, Frequency, SyncMode, SyncDDC, UTPSync);

      @newline
      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ FloatS SampleRate }
           @cell{ I }
           @cell{ Sample rate in Hz }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ FloatS ConverterRate }
           @cell{ I }
           @cell{ Digitizer ADC sample rate in Hz }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ UnsignedS DecimationRatio }
           @cell{ I }
           @cell{ Digitizer ADC Decimation Ratio }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ UnsignedS Samples }
           @cell{ I }
           @cell{ Number of samples to be acquired by digitizer }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ @ref DSPFilterTypeS FilterType }
           @cell{ I }
           @stackcell3{ #DSP_FILTER_BYPASS, #DSP_FILTER_LOW_PASS, #DSP_FILTER_BANDPASS }
           @stackcell3{ X,X,H}
           @stackcell3{ X,X,}
           @stackcell3{ X,X,}
           @stackcell3{ X,X,H}
           @stackcell3{ X,X,}
           @stackcell3{ X,X,H}
        @endrow
        @startrow
           @cell{ FloatS FilterFrequency }
           @cell{ I }
           @cell{ Filter frequency in Hz }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ @ref RFPrecisionS Precision }
           @cell{ I }
           @stackcell2{ #RF_LOW_PRECISION, #RF_HIGH_PRECISION }
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
        @endrow
        @startrow
           @cell{ UnsignedS Averages }
           @cell{ I }
           @cell{ Number of UTP averages requested }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ @ref RFAverageModeS AverageMode }
           @cell{ I }
           @stackcell2{ #RF_AVERAGE_UTP, #RF_AVERAGE_POWER }
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X, }
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
        @endrow
        @startrow
           @cell{ UnsignedS Loops }
           @cell{ I }
           @cell{ Number of loops to be performed }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ BoolS LowSampling }
           @cell{ I }
           @cell{ Selects low sample clock mode }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ FloatS Carrier }
           @cell{ I }
           @cell{ Expected signal carrier frequency }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ @ref RFFrequencyTypeS FrequencyType  }
           @cell{ I }
           @cell{ LO or IF frequency selection }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ FloatS Frequency  }
           @cell{ I }
           @cell{ LO or IF frequency setting }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ @ref DSPSyncModeS SyncMode }
           @cell{ I }
           @stackcell2{ #DSP_SYNC_CHANNEL_ON, #DSP_SYNC_CHANNEL_OFF }
           @stackcell2{  , }
           @stackcell2{  , }
           @stackcell2{  , }
           @stackcell2{  , }
           @stackcell2{ X,X}
           @stackcell2{ X,X}
        @endrow
        @startrow
           @cell{ BoolS SyncDDC  }
           @cell{ I }
           @cell{ Synchronize DDC for dual channels }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ BoolS UTPSync  }
           @cell{ I }
           @cell{ Sync to UTP }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
      @endtable H - Hummingbird digitizer only

      @par Description

      Allows the user to directly set digitizer parameters. This
      statement is normally used with SetMeasureUser(). If the filter
      frequency is greater than the highest filter frequency available
      for the type of filter specified, no filter will be applied.
      Digital downconversion is performed if the user specifies the
      Carrier, FrequencyType, and Frequency. The software computes the
      actual ADC sample rate and decimation from the requested effective
      SampleRate, unless the user specifies the ConverterRate and
      DecimationRatio.
      
      This statement must be followed by Prepare().

      For the signature RF.SetDigitizer(Pins, SampleRate, Samples, Averages = 1, AverageMode = RF_AVERAGE_UTP),
      -  FilterFrequency = #RF_FILTER_NONE
      -  Precision = #RF_HIGH_PRECISION
      -  Averages = 1
      -  AverageMode = #RF_AVERAGE_UTP
      -  Loops = 1
      -  LowSampling = FALSE
        
      This allows the user to simply program the sample rate and number of points as follows:
      @code
RF.SetDigitizer (Pins, SampleRate, Samples);
      @endcode
              
      @note
      For DragonRF and RF16, only when the FilterFrequency is set to
      #RF_FILTER_NONE is the filter path calibrated. For any other FilterFrequency
      settings, measurements will be in error by the ripple of the digitizer
      filter at the frequency of the signal being measured. This error can be 
      calibrated out with a one-time measurement of the signal with and without the
      filter.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ Pin group consisting of RF pins. }
        @endrow
        @startrow
           @cell{ SampleRate }
           @cell{ Sample rate in Hz. 
                   
                   For the Dig-HSB, the legal sample rate range is 763Hz to 525MHz. 
                   - 763Hz to 105MHz sample clock resolution is 1/2^16Hz
                   - 105MHz to 315MHz sample clock resolution is 3Hz (see @ref RFDigUnderSample "Automatic Under-Sampling")
                   - 315MHz to 525MHz sample clock resolution is 5Hz (see @ref RFDigUnderSample "Automatic Under-Sampling")
                   
                   For the Hummingbird, the legal sample rate range is 488.28125KHz to 1200MHz.
                   - 488.28125KHz to 200MHz sample clock resolution is 1/2^18Hz
                   - 200MHz to 400MHz sample clock resolution is 1/2^17Hz
                   - 400MHz to 1200MHz sample clock resolution is 3Hz (see @ref RFDigUnderSample "Automatic Under-Sampling")
                   
                   For the Nighthawk, the legal sample rate range is 244.140625KHz to 125MHz.

                   For the RedDragon, the legal sample rate range is 781.25KHz to 400MHz.

                   For the WDSP, the legal sample rate range is 219.7265625KHz to 1.25GHz and 1.8GHz to 2.5GHz.
                   - No decimation is used for the sample rate range 1.8GHz to 2.5GHz.
                   - Decimation is used for the sample rate range 219.7265625KHz to 1.25GHz.
                   - The sample clock resolution is 1/2^14Hz
                   }
        @endrow
        @startrow
           @cell{ ConverterRate }
           @cell{ Optional digitizer ADC sample rate in Hz.

                   For the WDSP, the legal converter rate range is 1.8GHz to 2.7GHz.
                   - Decimation is not required for converter rates 1.8GHz to 2.5GHz.
                   - Converter rates above 2.5GHz require the usage of decimation.
                   }
        @endrow
        @startrow
           @cell{ DecimationRatio }
           @cell{ Optional digitizer ADC Decimation Ratio.

                  For the WDSP, the maximum decimation is 8192. When using DDC, the minimum decimation is 2.
                  For other digitizers, see @ref UTL_DSP::SetDecimationRatio() "DSP.SetDecimationRatio()".
                   }
        @endrow
        @startrow
           @cell{ Samples }
           @cell{ Number of samples to be acquired by the digitizer.
                   
                   For the Dig-HSB,
                   - In low precision mode for sample rates < 105Msps\, Samples <= 16Meg 
                   - In high precision mode for sample rates < 105Msps\, Samples <= 8Meg
                   
                   Above 105Msps (see @ref RFDigUnderSample "Automatic Under-Sampling")\, 
                   captures in high and low precision follow the above rules with these restrictions:
                   - From 105MHz to 315MHz the number of samples cannot be divisible by 3.
                   - From 315MHz to 525MHz the number of samples cannot be divisible by 5.
                   
                   For the Hummingbird, the max number of samples is 64M real or 32M complex.
                   For sample rates 400MHz to 1200MHz (see @ref RFDigUnderSample "Automatic Under-Sampling"), 
                   the number of samples cannot be divisible by 3.
                   
                   For the Nighthawk, the maximum number of samples is 16M.

                   For the WDSP, the max number of samples is 2G-1 real or 1G-1 complex. 
                   For averages greater than 1, the number of samples for real captures must be modulo 2.
                   }
        @endrow
        @startrow
            @cell{ FilterType }
            @cell{ Type of measure filter used. DragonRF and Raven support #DSP_FILTER_BANDPASS
                   only with the Hummingbird digitizer.}
        @endrow
        @startrow
           @cell{ FilterFrequency }
           @cell{ Cutoff frequency of a low pass filter or the center frequency of a band pass filter. 

           - For the Hummingbird, the band pass filter center frequencies are 150MHz and 300MHz.  Set this value to less than 150MHz to enable the bypass. 

           - For the WDSP, the low pass filter cutoff frequencies are 900MHz, 1900MHz, and 2400MHz.  A cutoff frequency higher than 2400MHz will enable the bypass. There are no bandpass filters. }
        @endrow
        @startrow
           @cell{ Precision }
           @cell{ Measure precision mode:
                  - #RF_LOW_PRECISION
                  - #RF_HIGH_PRECISION 
                   
                  Only #RF_HIGH_PRECISION is supported on the Hummingbird and WDSP.}
        @endrow
        @startrow
           @cell{ Averages }
           @cell{ Optional number of averages\, default is 1. 
                   - If AverageMode is set to #RF_AVERAGE_UTP\, the 
                   Averages argument specifies how many UTPs of data are
                   to be averaged over. The maximum number of Averages is 
                   512 for real data, or 1024 for complex.
                    <br>For the WDSP the maximum number of Averages is 65535.
                   - If AverageMode is set to 
                   #RF_AVERAGE_POWER\, the Averages argument specifies 
                   the number of samples to be averaged over.
                   The maximum number of Averages is the same and the maximum
                   number of Samples.}
        @endrow
        @startrow
           @cell{ AverageMode }
           @cell{ Averaging mode:
                  - #RF_AVERAGE_UTP - Average over number of UTPs
                  - #RF_AVERAGE_POWER - Average over number of samples }
        @endrow
        @startrow
           @cell{ Loops }
           @cell{ Number of loops to be performed. Loops require the use of SyncRef triggers.
                  For the Hummingbird Digitizer, Samples must be a multiple of 8 if Loops > 1.
                  For the WDSP, the default is 1 and the maximum number of loops is 65535.}
        @endrow
        @startrow
           @cell{ LowSampling }
           @cell{ Selects low sample clock mode if true. }
        @endrow
        @startrow
           @cell{ Carrier }
           @cell{ Expected signal carrier frequency\, for use in digital down-conversion. }
        @endrow
        @startrow
           @cell{ FrequencyType  }
           @cell{ LO or IF frequency selection\, for use in digital down-conversion.
                  - #RF_IF_FREQUENCY - selects intermodulation frequency
                  - #RF_LO_FREQUENCY - selects local oscillator frequency }
        @endrow
        @startrow
           @cell{ Frequency  }
           @cell{ LO or IF frequency setting\, depending on FrequencyType selected\,
                   for use in digital down-conversion. If the
                   LO frequency is given\, the software computes the IF frequency from the LO and the carrier.
                   If the IF is given\, the software computes the LO frequency from the IF and the carrier. }
        @endrow
        @startrow
           @cell{ SyncMode  }
           @cell{ Generic DSP and digitizer mode selections\, Used to implement specific features based on instrument.
                  - #DSP_SYNC_CHANNEL_ON
                  - #DSP_SYNC_CHANNEL_OFF

                  For WDSP, #DSP_SYNC_CHANNEL_ON synchronizes the phase between AWG channels and is the default behavior.
                  #DSP_SYNC_CHANNEL_OFF improves precision of the sync bus by reducing trigger variability. }
        @endrow
        @startrow
           @cell{ SyncDDC  }
           @cell{ Synchronize DDC for dual channel. Optional parameter
            and default is false. If true\, it makes both channels
            internal DDC phase accumulators start together from the same
            initial conditions.  This allows DDC based measurements to
            be compared mag and phase as is done for 2 port vector
            measurements. }
        @endrow
        @startrow
           @cell{ UTPSync  }
           @cell{ Sync to UTP. Optional parameter and default is false.
            If true\, it sets a counter within the Dig-HSB instrument equal
            to a capture length (N) and it wraps around modulo N.  When
            a trigger event is sent to the digitizer it will start
            capturing when the counter wraps around.  This ensures that
            you can compare two captures very separated in time with the
            exact same phase relationship to the sample clock.  You
            could even read from memory between events as long as the
            sample clock is not changed. }
        @endrow
      @endtable
                
      @anchor RFDigUnderSample
      @par Automatic Under-Sampling
      @note When the user programs a sample rate higher than that supported by the 
      digitizer, the software sets up to automatically under-sample. The 
      under-sampled measurement data is automatically re-ordered to the sample
      set that would have been captured if the sample rate had been real. This
      mode of operation is not supported in Nighthawk and WDSP.

      @par Context

      Pins have to be part of the current setup. To be used together with @ref SetMeasureUser().

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

      - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to
      set a parameter to a value that is outside of the range for the specified pins.

      - #ERR_INVALID_PARAMETER - An attempt is made to set
      a parameter to a value that is not valid for the specified pins.

      @par Examples

      @code
RF.DefineSetup ("MySetup", MyMsrPins, RF_MEASURE);
RF.ResolveSetup("MySetup");
// . . .
RF.SelectSetup ("MySetup");
RF.SetMeasureUser (MyMsrPins, RF_SCALAR, -10.0dBm, 2.4GHz, 1.0kHz,
 RF_FILTER_LOW_PASS, 50.0kHz);
RF.SetDigitizer (MyMsrPins, 20.0MHz, 8192, 10kHz, RF_HIGH_PRECISION, 3, RF_AVERAGE_UTP,
 1, false);
RF.Prepare();
RF.StartMeasure (MyMsrPins);
FloatM1D MyUsrPower, MyUsrSimData;
RF.ReadPowerUser (MyMsrPins, 2.4GHz, MyUsrPower, MyUsrSimData);
      @endcode

      @par See Also

      - SetMeasureUser() - Sets the parameters for a wideband measurement
      - Prepare() - Prepares waveforms for playing.
      - StartMeasure() - Causes data to be acquired.
      */
	  static void SetDigitizer (const PinML& Pins, const FloatS& SampleRate, const UnsignedS& Samples, const UnsignedS& Averages = 1, const RFAverageModeS& AverageMode = RF_AVERAGE_UTP);

			/** See @ref SetDigitizer() */
      static void SetDigitizer (const PinML& Pins, const FloatS& SampleRate, const UnsignedS& Samples, const FloatS& FilterFrequency, const RFPrecisionS& Precision, const UnsignedS& Averages,
                                const RFAverageModeS& AverageMode, const UnsignedS& Loops, const BoolS& LowSampling, const BoolS& SyncDDC = false, const BoolS& UTPSync = false); 

      /** See @ref SetDigitizer() */
			static void SetDigitizer (const PinML& Pins, const FloatS& SampleRate, const UnsignedS& Samples, const DSPFilterTypeS& FilterType, const FloatS& FilterFrequency, const RFPrecisionS& Precision,
																const UnsignedS& Averages, const RFAverageModeS& AverageMode, const UnsignedS& Loops, const BoolS& LowSampling, const BoolS& SyncDDC = false, 
																const BoolS& UTPSync = false); 

      /** See @ref SetDigitizer() */
      static void SetDigitizer (const PinML& Pins, const FloatS& ConverterRate, const UnsignedS& DecimationRatio, const UnsignedS& Samples, const FloatS& FilterFrequency,
                                const RFPrecisionS& Precision, const UnsignedS& Averages, const RFAverageModeS& AverageMode, const UnsignedS& Loops, const BoolS& LowSampling, 
																const BoolS& SyncDDC = false, const BoolS& UTPSync = false);

      /** See @ref SetDigitizer() */
			static void SetDigitizer (const PinML& Pins, const FloatS& ConverterRate, const UnsignedS& DecimationRatio, const UnsignedS& Samples, const DSPFilterTypeS& FilterType, 
																const FloatS& FilterFrequency, const RFPrecisionS& Precision, const UnsignedS& Averages, const RFAverageModeS& AverageMode, const UnsignedS& Loops, 
																const BoolS& LowSampling, const BoolS& SyncDDC = false, const BoolS& UTPSync = false);

      /** See @ref SetDigitizer() */
			static void SetDigitizer (const PinML& Pins, const FloatS& ConverterRate, const UnsignedS& DecimationRatio, const UnsignedS& Samples, const DSPFilterTypeS& FilterType, 
																const FloatS& FilterFrequency, const RFPrecisionS& Precision, const UnsignedS& Averages, const RFAverageModeS& AverageMode, const UnsignedS& Loops, 
																const BoolS& LowSampling, const DSPSyncModeS& SyncMode, const BoolS& SyncDDC = false, const BoolS& UTPSync = false);

      /** See @ref SetDigitizer() */
      static void SetDigitizer (const PinML& Pins, const FloatS& SampleRate, const UnsignedS& Samples, const FloatS& FilterFrequency, const RFPrecisionS& Precision, const UnsignedS& Averages,
                                const RFAverageModeS& AverageMode, const UnsignedS& Loops, const FloatM& Carrier, const RFFrequencyTypeS& FrequencyType, const FloatM& Frequency, 
																const BoolS& SyncDDC = false, const BoolS& UTPSync = false);

      /** See @ref SetDigitizer() */
			static void SetDigitizer (const PinML& Pins, const FloatS& SampleRate, const UnsignedS& Samples, const DSPFilterTypeS& FilterType, const FloatS& FilterFrequency, const RFPrecisionS& Precision, 
																const UnsignedS& Averages, const RFAverageModeS& AverageMode, const UnsignedS& Loops, const FloatM& Carrier, const RFFrequencyTypeS& FrequencyType, 
																const FloatM& Frequency, const BoolS& SyncDDC = false, const BoolS& UTPSync = false);

			/** See @ref SetDigitizer() */
      static void SetDigitizer (const PinML& Pins, const FloatS& ConverterRate, const UnsignedS& DecimationRatio, const UnsignedS& Samples, const FloatS& FilterFrequency, 
																const RFPrecisionS& Precision, const UnsignedS& Averages, const RFAverageModeS& AverageMode, const UnsignedS& Loops, const FloatM& Carrier, 
                                const RFFrequencyTypeS& FrequencyType, const FloatM& Frequency, const BoolS& SyncDDC = false, const BoolS& UTPSync = false);

			/** See @ref SetDigitizer() */
			static void SetDigitizer (const PinML& Pins, const FloatS& ConverterRate, const UnsignedS& DecimationRatio, const UnsignedS& Samples, const DSPFilterTypeS& FilterType, 
																const FloatS& FilterFrequency, const RFPrecisionS& Precision, const UnsignedS& Averages, const RFAverageModeS& AverageMode, const UnsignedS& Loops, 
																const FloatM& Carrier, const RFFrequencyTypeS& FrequencyType, const FloatM& Frequency, const BoolS& SyncDDC = false, const BoolS& UTPSync = false);

			/** See @ref SetDigitizer() */
			static void SetDigitizer (const PinML& Pins, const FloatS& ConverterRate, const UnsignedS& DecimationRatio, const UnsignedS& Samples, const DSPFilterTypeS& FilterType, 
																const FloatS& FilterFrequency, const RFPrecisionS& Precision, const UnsignedS& Averages, const RFAverageModeS& AverageMode, const UnsignedS& Loops, 
																const FloatM& Carrier, const RFFrequencyTypeS& FrequencyType, const FloatM& Frequency, const DSPSyncModeS& SyncMode,
                                                                const BoolS& SyncDDC = false, const BoolS& UTPSync = false);
      /** @} */
      /** @addtogroup RF_MEAS_GET
      @{
      */
      /**
      @par Synopsis

      - SampleRate = RF.GetMeasureSampleRate (Pins);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @header{ Return }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ FloatM1D }
           @cell{ O }
           @cell{ Sample rate setting in samples per second }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
      @endtable

      @par Description

      Returns the sample rate used for the given RF pins.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ Pin group consisting of RF pins }
        @endrow
        @startrow
           @cell{ Return }
           @cell{ Sample rate the user specified in samples per second }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      @par Examples

      @code
FloatM1D SampleRate = RF.GetMeasureSampleRate (MyMsrPins);
      @endcode

      @par See Also

      - SetMeasure() - Sets the parameters for a narrowband measurement
      */
      static FloatM GetMeasureSampleRate (const PinM& Pin);

      /** See @ref GetMeasureSampleRate() */
      static FloatM1D GetMeasureSampleRate (const PinML& Pins);
      /**
      @par Synopsis

      - NumSamples = RF.GetMeasureSamples (Pins);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @header{ Return }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ UnsignedM1D }
           @cell{ O }
           @cell{ Number of samples set by user }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
      @endtable

      @par Description

      Returns the number of samples measured for the given pins.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ A pin group consisting of RF pins }
        @endrow
        @startrow
           @cell{ Return }
           @cell{ The number of samples the user specified }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      @par Examples

      @code
UnsignedM1D NumSamples = RF.GetMeasureSamples (MyMsrPins);
      @endcode

      @par See Also

      - SetMeasure() - Sets the parameters for a narrowband measurement
      */
      static UnsignedM GetMeasureSamples (const PinM& Pin);

      /** See @ref GetMeasureSamples() */
      static UnsignedM1D GetMeasureSamples (const PinML& Pins);
      /**
      @par Synopsis

      - Frequency = RF.GetDigitizerFilterFrequency (Pins);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @header{ Return }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ FloatM1D }
           @cell{ O }
           @cell{ Filter frequency in Hz }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
      @endtable

      @par Description

      Returns the frequency in Hz of the selected digitizer filter for the given pins.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ A pin group consisting of RF pins }
        @endrow
        @startrow
           @cell{ Return }
           @cell{ The frequency in Hz of the selected digitizer filter. }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      @par Examples

      @code
RF.SetDigitizer (MyMsrPins, 20.0MHz, 8192, 10kHz, RF_HIGH_PRECISION, 3, RF_AVERAGE_POWER, 1, false);
FloatM1D FiltFrequency = RF.GetDigitizerFilterFrequency (MyMsrPins);
      @endcode

      @par See Also

      - SetDigitizer() - Sets the parameters for a wideband measurement
      */
      static FloatM GetDigitizerFilterFrequency (const PinM& Pin);

      /** See @ref GetDigitizerFilterFrequency() */
      static FloatM1D GetDigitizerFilterFrequency (const PinML& Pins);
      /**
      @par Synopsis

      - Type = RF.GetDigitizerPrecision (Pins);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @header{ Return }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ @ref RFPrecisionM1D }
           @cell{ O }
           @stackcell2{ #RF_LOW_PRECISION, #RF_HIGH_PRECISION }
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
        @endrow
      @endtable

      @par Description

      Returns the digitizer precision for the given pins.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ A pin group consisting of RF pins }
        @endrow
        @startrow
           @cell{ Return }
           @cell{ Precision mode:
                  - #RF_HIGH_PRECISION
                  - #RF_LOW_PRECISION }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      @par Examples

      @code
RF.SetMeasure (MyMsrPins, RF_SCALAR, 20.0MHz, 8192, 10kHz,
    3, RF_AVERAGE_POWER);
RFPrecisionM1D Precision = RF.GetDigitizerPrecision (MyMsrPins);
      @endcode

      @par See Also

      - SetMeasureUser() - Sets the parameters for a wideband measurement
      */
      static RFPrecisionM GetDigitizerPrecision (const PinM& Pin);

      /** See @ref GetDigitizerPrecision() */
      static RFPrecisionM1D GetDigitizerPrecision (const PinML& Pins);
      /**
      @par Synopsis

      - Frequency = RF.GetDigitizerCarrier (Pins);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @header{ Return }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ FloatM1D }
           @cell{ O }
           @cell{ Carrier frequency in Hz }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
      @endtable

      @par Description

      Returns the carrier frequency in Hz when in down conversion for the given pins.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ A pin group consisting of RF pins }
        @endrow
        @startrow
           @cell{ Return }
           @cell{ The carrier frequency in Hz. }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      @par Examples

      @code
RF.SetDigitizer (MyMsrPins, 3.6MHz, 2, 8192, 10kHz, RF_HIGH_PRECISION,
     3, RF_AVERAGE_POWER, 1, false, 1.2GHz, RF_IF_FREQUENCY, 20MHz);
FloatM1D Carrier = RF.GetDigitizerCarrier (MyMsrPins);
      @endcode

      @par See Also

      - SetDigitizer() - Sets the parameters for a measurement
      */
      static FloatM GetDigitizerCarrier (const PinM& Pin);

      /** See @ref GetDigitizerCarrier() */
      static FloatM1D GetDigitizerCarrier (const PinML& Pins);
      /**
      @par Synopsis

      - LOFrequency = RF.GetDigitizerLOFrequency (Pins);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @header{ Return }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ FloatM1D }
           @cell{ O }
           @cell{ LO setting in Hz }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
      @endtable

      @par Description

      Returns the local oscillator frequency in Hz for the given pins.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ A pin group consisting of RF pins }
        @endrow
        @startrow
           @cell{ Return }
           @cell{ The local oscillator frequency the user specified in Hz }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      @par Examples

      @code
FloatM1D LOFrequency = RF.GetDigitizerLOFrequency (MyMsrPins);
      @endcode

      @par See Also

      - SetDigitizer() - Sets the parameters for a measurement
      */
      static FloatM GetDigitizerLOFrequency (const PinM& Pin);

      /** See @ref GetDigitizerLOFrequency() */
      static FloatM1D GetDigitizerLOFrequency (const PinML& Pins);
      /**
      @par Synopsis

      - IFFrequency = RF.GetDigitizerIFFrequency (Pins);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @header{ Return }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ FloatM1D }
           @cell{ O }
           @cell{ IF frequency in Hz }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
      @endtable

      @par Description

      Returns the measure IF frequency for the given pins.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ A pin group consisting of RF pins }
        @endrow
        @startrow
           @cell{ Return }
           @cell{ The IF frequency the user specified in Hz }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      @par Examples

      @code
FloatM1D IFFrequency = RF.GetDigitizerIFFrequency (MyMsrPins);
      @endcode

      @par See Also

      - SetDigitizer() - Sets the parameters for a measurement
      */
      static FloatM GetDigitizerIFFrequency (const PinM& Pin);

      /** See @ref GetDigitizerIFFrequency() */
      static FloatM1D GetDigitizerIFFrequency (const PinML& Pins);
      /**
      @par Synopsis

      - Frequency = RF.GetDigitizerConverterRate (Pins);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @header{ Return }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ FloatM1D }
           @cell{ O }
           @cell{ Carrier frequency in Hz }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
      @endtable

      @par Description

      Returns the actual digitizer converter rate in Hz for the given pins.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ A pin group consisting of RF pins }
        @endrow
        @startrow
           @cell{ Return }
           @cell{ The digitizer converter rate in Hz. }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      @par Examples

      @code
RF.SetDigitizer (MyMsrPins, 3.6MHz, 2, 8192, 10kHz, RF_HIGH_PRECISION,
     3, RF_AVERAGE_POWER, 1, false, 1.2GHz, RF_IF_FREQUENCY, 20MHz);
FloatM1D ConvRate = RF.GetDigitizerConverterRate (MyMsrPins);
      @endcode

      @par See Also

      - SetDigitizer() - Sets the parameters for a measurement
      */
      static FloatM GetDigitizerConverterRate (const PinM& Pin);

      /** See @ref GetDigitizerConverterRate() */
      static FloatM1D GetDigitizerConverterRate (const PinML& Pins);
      /**
      @par Synopsis

      - Frequency = RF.GetDigitizerDecimationRatio (Pins);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @header{ Return }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ UnisgnedM1D }
           @cell{ O }
           @cell{ Decimation ratio }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
      @endtable

      @par Description

      Returns the digitizer decimation ratio for the given pins.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ A pin group consisting of RF pins }
        @endrow
        @startrow
           @cell{ Return }
           @cell{ The decimation ratio. }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      @par Examples

      @code
RF.SetDigitizer (MyMsrPins, 3.6MHz, 2, 8192, 10kHz, RF_HIGH_PRECISION,
     3, RF_AVERAGE_POWER, 1, false, 1.2GHz, RF_IF_FREQUENCY, 20MHz);
UnsignedM1D Ratio = RF.GetDigitizerDecimationRatio (MyMsrPins);
      @endcode

      @par See Also

      - SetDigitizer() - Sets the parameters for a measurement
      */
      static UnsignedM GetDigitizerDecimationRatio (const PinM& Pin);

      /** See @ref GetDigitizerDecimationRatio() */
      static UnsignedM1D GetDigitizerDecimationRatio (const PinML& Pins);
      /**
      @par Synopsis

      - Frequency = RF.GetDigitizerLoops (Pins);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @header{ Return }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ UnisgnedM1D }
           @cell{ O }
           @cell{ Number of loops }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
      @endtable

      @par Description

      Returns the number of loops to be captured for the given pins.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ A pin group consisting of RF pins }
        @endrow
        @startrow
           @cell{ Return }
           @cell{ The number of loops. }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      @par Examples

      @code
RF.SetDigitizer (MyMsrPins, 3.6MHz, 2, 8192, 10kHz, RF_HIGH_PRECISION,
     3, RF_AVERAGE_POWER, 1, false, 1.2GHz, RF_IF_FREQUENCY, 20MHz);
UnsignedM1D LoopCount = RF.GetDigitizerLoops (MyMsrPins);
      @endcode

      @par See Also

      - SetDigitizer() - Sets the parameters for a measurement
      */
      static UnsignedM GetDigitizerLoops (const PinM& Pin);

      /** See @ref GetDigitizerLoops() */
      static UnsignedM1D GetDigitizerLoops (const PinML& Pins);
      /** @} */
      /** @addtogroup RF_MEAS_USER
      @{
      */
      /**
      @par Synopsis

      <table border="0">
      <tr><td>void </td><td>RF.ReadPowerUser </td><td>(Pins, </td><td>Frequencies, </td><td></td><td>Power, </td><td>SimData);</td></tr>
      <tr><td>void </td><td>RF.ReadPowerUser </td><td>(Pins, </td><td>Frequencies, </td><td>FrequencyBands, </td><td>Power, </td><td>SimData);</td></tr>
      </table>
      @newline
      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ FloatS1D Frequencies }
           @cell{ I }
           @cell{ List of frequencies in Hz }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ FloatS1D FrequencyBands }
           @cell{ I }
           @cell{ List of frequency bands in Hz }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ FloatM2D Power }
           @cell{ O }
           @cell{ Power of the supplied frequencies }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ FloatM2D SimData }
           @cell{ I }
           @cell{ Simulated power }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
      @endtable

      @par Description

      Returns the power of the supplied frequencies. This statement waits for the data acquisition to be completed.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ Pin group consisting of RF pins. }
        @endrow
        @startrow
           @cell{ Frequencies }
           @cell{ List of frequencies in Hz. }
        @endrow
        @startrow
           @cell{ FrequencyBands }
           @cell{ Optional list of frequency bands in Hz. }
        @endrow
        @startrow
           @cell{ Power }
           @cell{ Power level of each frequency supplied. }
        @endrow
        @startrow
           @cell{ SimData }
           @cell{ A simulated value. In simulator mode this value is
                  returned back as a measurement result if it's not
                  overridden by an active simulator database. If #UTL_VOID
                  is passed\, the instrument drivers will be called
                  to produce a simulated result (typically zero). }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup. To be used after a
      call to @ref SetMeasureUser() and @ref StartMeasure().

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to
      set a parameter to a value that is outside of the range for the specified pins.

      - #ERR_INVALID_CONTEXT - An attempt is made to read measurement
      results and the last measurement for the given pins has not
      been started with @ref StartMeasure().

      @par Examples

      @code
RF.DefineSetup ("MySetup", MyMsrPins, RF_MEASURE);
RF.ResolveSetup("MySetup");
// . . .
RF.SelectSetup ("MySetup");
RF.SetMeasureUser (MyMsrPins, RF_SCALAR, -10.0dBm, 2.4GHz, 1.0kHz,
    RF_FILTER_LOW_PASS, 50.0kHz);
RF.Prepare();
RF.StartMeasure (MyMsrPins);
FloatS1D MyMeasFrequencies(3);
FloatM2D MyPower, MySimData;
RF.ReadPowerUser (MyMsrPins, MyMeasFrequencies, MyPower, MySimData);
      @endcode

      @par See Also

      - SetMeasureUser() - Sets the parameters for a wideband measurement
      - StartMeasure() - Causes data to be acquired.
      */
      static void ReadPowerUser (const PinM& Pin, const FloatS& Frequency, FloatM& Power, const FloatM& SimData);

      /** See @ref ReadPowerUser() */
      static void ReadPowerUser (const PinML& Pins, const FloatS& Frequency, FloatM1D& Power, const FloatM1D& SimData);

      /** See @ref ReadPowerUser() */
      static void ReadPowerUser (const PinM& Pin, const FloatS1D& Frequencies, FloatM1D& Power, const FloatM1D& SimData);

      /** See @ref ReadPowerUser() */
      static void ReadPowerUser (const PinML& Pins, const FloatS1D& Frequencies, FloatM2D& Power, const FloatM2D& SimData);

      /** See @ref ReadPowerUser() */
      static void ReadPowerUser (const PinM& Pin, const FloatS& Frequency, const FloatS& Bandwidth, FloatM& Power, const FloatM& SimData);

      /** See @ref ReadPowerUser() */
      static void ReadPowerUser (const PinML& Pins, const FloatS& Frequency, const FloatS& Bandwidth, FloatM1D& Power, const FloatM1D& SimData);

      /** See @ref ReadPowerUser() */
      static void ReadPowerUser (const PinM& Pin, const FloatS1D& Frequencies, const FloatS1D& Bandwidths, FloatM1D& Data, const FloatM1D& SimData);

      /** See @ref ReadPowerUser() */
      static void ReadPowerUser (const PinML& Pins, const FloatS1D& Frequencies, const FloatS1D& Bandwidths, FloatM2D& Data, const FloatM2D& SimData);
      /** @} */
      /** @addtogroup RF_MEAS_NOISE
      @{
      */
      /**
      @par Synopsis

      <table border="0">
      <tr><td>void </td><td>RF.SetMeasureNoiseYFactor </td><td>(Pins, </td><td>Frequency, </td><td></td><td>SrcPins, </td><td></td><td>Averages);</td></tr>
      <tr><td>void </td><td>RF.SetMeasureNoiseYFactor </td><td>(Pins, </td><td>Frequency, </td><td></td><td>SrcPins, </td><td>DUTGain, </td><td>Averages);</td></tr> 
      <tr><td>void </td><td>RF.SetMeasureNoiseYFactor </td><td>(Pins, </td><td>Frequency, </td><td></td><td>SrcPins, </td><td>DUTGain, </td><td>Averages, </td><td>LOMode);</td></tr> 
      <tr><td>void </td><td>RF.SetMeasureNoiseYFactor </td><td>(Pins, </td><td>Frequency, </td><td></td><td>SrcPins, </td><td>DUTGain, </td><td>Averages, </td><td>LOMode), </td><td>NoiseMode;</td></tr>        
      <tr><td>void </td><td>RF.SetMeasureNoiseYFactor </td><td>(Pins, </td><td>Frequency, </td><td></td><td>SrcPins, </td><td>DUTGain, </td><td>DUTSparameters, </td><td>Averages);</td></tr>
      <tr><td>void </td><td>RF.SetMeasureNoiseYFactor </td><td>(Pins, </td><td>Frequency, </td><td>SrcFrequency, </td><td>SrcPins, </td><td></td><td>Averages);</td></tr>        
      <tr><td>void </td><td>RF.SetMeasureNoiseYFactor </td><td>(Pins, </td><td>Frequency, </td><td>SrcFrequency, </td><td>SrcPins, </td><td></td><td>Averages, </td><td>LOMode);</td></tr>        
      <tr><td>void </td><td>RF.SetMeasureNoiseYFactor </td><td>(Pins, </td><td>Frequency, </td><td>SrcFrequency, </td><td>SrcPins, </td><td></td><td>Averages, </td><td>LOMode </td><td>NoiseMode);</td></tr> 
      <tr><td>void </td><td>RF.SetMeasureNoiseYFactor </td><td>(Pins, </td><td>Frequency, </td><td>SrcFrequency, </td><td>SrcPins, </td><td>DUTGain, </td><td>DUTSparameters, </td><td>Averages);</td></tr>
      </table>
      @newline
      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ FloatM1D Frequency }
           @cell{ I }
           @cell{ Frequency to be measured in Hz }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ PinML SrcPins }
           @cell{ I }
           @cell{ Source RF pins }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ FloatM1D SourceFrequency }
           @cell{ I }
           @cell{ Source frequency in Hz }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ FloatM1D DUTGain }
           @cell{ I }
           @cell{ Gain in dB }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ FloatM2D DUTSparameters }
           @cell{ I }
           @cell{ S11, S21, S12, S22 }
           @cell{  }
           @cell{  }
           @emptycell
           @cell{ X }
           @cell{  }
           @cell{  }
        @endrow
        @startrow
           @cell{ UnsignedS Averages }
           @cell{ I }
           @cell{ Number of averages }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ @ref RFLOModeS LOMode }
           @cell{ I }
           @stackcell2{ #RF_HIGH_SIDE_LO (default), #RF_LOW_SIDE_LO }
           @stackcell2{ X, }
           @stackcell2{ X, }
           @stackcell2{ X, }
           @stackcell2{ X, }
           @stackcell2{ X, X }
           @stackcell2{ V, V }
        @endrow
        @startrow
           @cell{ @ref RFNOISEModeS NoiseMode }
           @cell{ I }
           @stackcell4{ #RF_NOISE_BW_1 (default), #RF_NOISE_BW_2, #RF_NOISE_BW_3, #RF_NOISE_BW_4 }
           @stackcell4{ X,  ,  ,   }
           @stackcell4{ X,  ,  ,   }
           @stackcell4{ X,  ,  ,   }
           @stackcell4{ X,  ,  ,   }
           @stackcell4{ X, X, X, X }
           @stackcell4{ V, V, V, V }
        @endrow
      @endtable

      @par Description

      Sets up the tester to perform a noise measurement using the Y factor method.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ Pin group consisting of RF pins that indicates where the noise measurement will be taken. }
        @endrow
        @startrow
           @cell{ Frequency }
           @cell{ Frequency at which noise figure will be measured. }
        @endrow
        @startrow
           @cell{ SrcPins }
           @cell{ Pin group consisting of RF pins that indicates the source of the signal for the noise measurement. }
        @endrow
        @startrow
           @cell{ SourceFrequency }
           @cell{ Optional frequency of the noise source to be used
                  in the measurement calculation. This will differ
                  from the measurement frequency when frequency translating devices are being measured. }
        @endrow
        @startrow
           @cell{ DUTGain }
           @cell{ Gain of the device under test at the noise measure frequency.
                  If not supplied\, the DUT gain is measured and calculated using 
                  calibrated noise measurements. This argument is normally omitted so
                  that the DUT gain gets measured. }
        @endrow
        @startrow
           @cell{ DUTSparameters }
           @cell{ DUT S parameters as as intreleaved real/imaginary pairs. 
                  If UTL_VOID is passed, the DUTGain parameter will be used.}
        @endrow
        @startrow
           @cell{ Averages }
           @cell{ Number of measurements to be averaged. A value of one implies no averaging. }
        @endrow
        @startrow
           @cell{ LOMode }
           @cell{ Optional LO mode of #RF_LO_MODE:
	            - #RF_HIGH_SIDE_LO - (default) Use high side of LO for measurement calculations.
	            - #RF_LOW_SIDE_LO - Use low side of LO for measurement calculations. }
        @endrow
        @startrow
           @cell{NoiseMode}
           @cell{ Optional Noise mode of #RF_NOISE_BW:
                    - #RF_NOISE_BW_1 - 3.2 MHz(default)
                    - #RF_NOISE_BW_2 - 6.4 MHz 
                    - #RF_NOISE_BW_3 - 12.8 MHz 
                    - #RF_NOISE_BW_4 - 25.6 MHz }
        @endrow              
      @endtable

      @par Context

      Pins have to be part of the current setup.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

      - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to
      set a parameter to a value that is outside of the range for the specified pins.

      @par Examples

      @code
RF.DefineSetup ("MySetup", MySrcPins, RF_SOURCE_NOISE);
RF.DefineSetup ("MySetup", MyMsrPins, RF_MEASURE);
RF.ResolveSetup("MySetup");
// . . .
RF.SelectSetup ("MySetup");
RF.SetSourceNoise (MySrcPins, Src_frequency);
RF.SetMeasureNoiseYFactor (MyMsrPins, 2.4GHz, MySrcPins, 1);       
RF.Prepare (); 
RF.StartMeasure (MyMsrPins); RF.Wait (MyMsrPins);       
// Retrieve the noise measurement (defaults to 3 return values as defined below)
FloatM2D MyMsrNoise(MyMsrPins.GetNumPins()), MyMsrNoiseSimData(MyMsrPins.GetNumPins());
RF.ReadNoise (MyMsrPins, MyMsrNoise, MyMsrNoiseSimData);
// MyMsrNoise contains for each site and pin:
// [0] = noise factor result, as a linear ratio 
// [1] = noise figure result, in dB 
// [2] = measured DUT gain in dB, if SetMeasureNoiseYFactor DUTGain argument is not supplied

// Retrieve the Cold/Hot noise along with other noise measurement (total of 5 return values, valid for RedDragon only)
FloatM2D MyMsrNoiseAll(MyMsrPins.GetNumPins(), 5), MyMsrNoiseAllSimData(MyMsrPins.GetNumPins(), 5);
RF.ReadNoise (MyMsrPins, MyMsrNoiseAll, MyMsrNoiseAllSimData);       
// MyMsrNoiseAll contains for each site and pin:
// [0] = noise factor result, as a linear ratio 
// [1] = noise figure result, in dB 
// [2] = measured DUT gain in dB, if SetMeasureNoiseYFactor DUTGain argument is not supplied
// [3] = Cold Noise [valid for RedDragon only]       
// [4] = Hot Noise [valid for RedDragon only]
      @endcode

      @par See Also

      - StartMeasure() - Causes data to be acquired
      - ReadNoise() - Reads back the noise of the acquired data.
      - SetSourceNoise() -  Sets the port module to source noise
      */
      static void SetMeasureNoiseYFactor (const PinML& Pins, const FloatM& Frequency, const PinML& SrcPins, const UnsignedS& Averages);

      /** See @ref SetMeasureNoiseYFactor() */
      static void SetMeasureNoiseYFactor (const PinML& Pins, const FloatM1D& Frequency, const PinML& SrcPins, const UnsignedS& Averages);

      /** See @ref SetMeasureNoiseYFactor() */
      static void SetMeasureNoiseYFactor (const PinML& Pins, const FloatM& Frequency, const FloatM& SrcFrequency, const PinML& SrcPins, const UnsignedS& Averages);

      /** See @ref SetMeasureNoiseYFactor() */
      static void SetMeasureNoiseYFactor (const PinML& Pins, const FloatM1D& Frequency, const FloatM1D& SrcFrequency, const PinML& SrcPins, const UnsignedS& Averages);

      /** See @ref SetMeasureNoiseYFactor() */
      static void SetMeasureNoiseYFactor (const PinML& Pins, const FloatM& Frequency, const PinML& SrcPins, const FloatM& DUTGain, const UnsignedS& Averages);

      /** See @ref SetMeasureNoiseYFactor() */
      static void SetMeasureNoiseYFactor (const PinML& Pins, const FloatM1D& Frequency, const PinML& SrcPins, const FloatM1D& DUTGain, const UnsignedS& Averages);

      /** See @ref SetMeasureNoiseYFactor() */
      static void SetMeasureNoiseYFactor (const PinML& Pins, const FloatM& Frequency, const FloatM& SrcFrequency, const PinML& SrcPins, const FloatM& DUTGain, const UnsignedS& Averages);

      /** See @ref SetMeasureNoiseYFactor() */
      static void SetMeasureNoiseYFactor (const PinML& Pins, const FloatM1D& Frequency, const FloatM1D& SrcFrequency, const PinML& SrcPins, const FloatM1D& DUTGain, const UnsignedS& Averages);

      /** See @ref SetMeasureNoiseYFactor() LO Offset Option   */
      static void SetMeasureNoiseYFactor (const PinML& Pins, const FloatM& Frequency, const PinML& SrcPins, const UnsignedS& Averages, const RFLOModeS& LOMode);

      /** See @ref SetMeasureNoiseYFactor() */
      static void SetMeasureNoiseYFactor (const PinML& Pins, const FloatM1D& Frequency, const PinML& SrcPins, const UnsignedS& Averages, const RFLOModeS& LOMode);

      /** See @ref SetMeasureNoiseYFactor() Noise Mode Option   */
      static void SetMeasureNoiseYFactor (const PinML& Pins, const FloatM& Frequency, const PinML& SrcPins, const UnsignedS& Averages, const RFLOModeS& LOMode, const RFNOISEModeS& NoiseMode);

      /** See @ref SetMeasureNoiseYFactor() */
      static void SetMeasureNoiseYFactor (const PinML& Pins, const FloatM1D& Frequency, const PinML& SrcPins, const UnsignedS& Averages, const RFLOModeS& LOMode, const RFNOISEModeS& NoiseMode);

      /** See @ref SetMeasureNoiseYFactor() */
      static void SetMeasureNoiseYFactor (const PinML& Pins, const FloatM& Frequency, const FloatM& SrcFrequency, const PinML& SrcPins, const UnsignedS& Averages, const RFLOModeS& LOMode);

      /** See @ref SetMeasureNoiseYFactor() */
      static void SetMeasureNoiseYFactor (const PinML& Pins, const FloatM1D& Frequency, const FloatM1D& SrcFrequency, const PinML& SrcPins, const UnsignedS& Averages, const RFLOModeS& LOMode);

      /** See @ref SetMeasureNoiseYFactor() */
      static void SetMeasureNoiseYFactor (const PinML& Pins, const FloatM& Frequency, const PinML& SrcPins, const FloatM& DUTGain, const UnsignedS& Averages, const RFLOModeS& LOMode);

      /** See @ref SetMeasureNoiseYFactor() */
      static void SetMeasureNoiseYFactor (const PinML& Pins, const FloatM1D& Frequency, const PinML& SrcPins, const FloatM1D& DUTGain, const UnsignedS& Averages, const RFLOModeS& LOMode);

      /** See @ref SetMeasureNoiseYFactor() */
      static void SetMeasureNoiseYFactor (const PinML& Pins, const FloatM& Frequency, const FloatM& SrcFrequency, const PinML& SrcPins, const FloatM& DUTGain, const UnsignedS& Averages, const RFLOModeS& LOMode);

      /** See @ref SetMeasureNoiseYFactor() */
      static void SetMeasureNoiseYFactor (const PinML& Pins, const FloatM1D& Frequency, const FloatM1D& SrcFrequency, const PinML& SrcPins, const FloatM1D& DUTGain, const UnsignedS& Averages, const RFLOModeS& LOMode);

      /** See @ref SetMeasureNoiseYFactor() */
      static void SetMeasureNoiseYFactor (const PinML& Pins, const FloatM& Frequency, const FloatM& SrcFrequency, const PinML& SrcPins, const UnsignedS& Averages, const RFLOModeS& LOMode, const RFNOISEModeS& NoiseMode);

      /** See @ref SetMeasureNoiseYFactor() */
      static void SetMeasureNoiseYFactor (const PinML& Pins, const FloatM1D& Frequency, const FloatM1D& SrcFrequency, const PinML& SrcPins, const UnsignedS& Averages, const RFLOModeS& LOMode, const RFNOISEModeS& NoiseMode);

      /** See @ref SetMeasureNoiseYFactor() */
      static void SetMeasureNoiseYFactor (const PinML& Pins, const FloatM& Frequency, const PinML& SrcPins, const FloatM& DUTGain, const UnsignedS& Averages, const RFLOModeS& LOMode, const RFNOISEModeS& NoiseMode);

      /** See @ref SetMeasureNoiseYFactor() */
      static void SetMeasureNoiseYFactor (const PinML& Pins, const FloatM1D& Frequency, const PinML& SrcPins, const FloatM1D& DUTGain, const UnsignedS& Averages, const RFLOModeS& LOMode, const RFNOISEModeS& NoiseMode);

      /** See @ref SetMeasureNoiseYFactor() */
      static void SetMeasureNoiseYFactor (const PinML& Pins, const FloatM& Frequency, const FloatM& SrcFrequency, const PinML& SrcPins, const FloatM& DUTGain, const UnsignedS& Averages, const RFLOModeS& LOMode, const RFNOISEModeS& NoiseMode);

      /** See @ref SetMeasureNoiseYFactor() */
      static void SetMeasureNoiseYFactor (const PinML& Pins, const FloatM1D& Frequency, const FloatM1D& SrcFrequency, const PinML& SrcPins, const FloatM1D& DUTGain, const UnsignedS& Averages, const RFLOModeS& LOMode, const RFNOISEModeS& NoiseMode);

      /** See @ref SetMeasureNoiseYFactor() */
      static void SetMeasureNoiseYFactor (const PinML& Pins, const FloatM& Frequency, const PinML& SrcPins, const FloatM& DUTGain, const FloatM1D& DUTSparameters, const UnsignedS& Averages);

      /** See @ref SetMeasureNoiseYFactor() */
      static void SetMeasureNoiseYFactor (const PinML& Pins, const FloatM1D& Frequency, const PinML& SrcPins, const FloatM1D& DUTGain, const FloatM2D& DUTSparameters, const UnsignedS& Averages);

      /** See @ref SetMeasureNoiseYFactor() */
      static void SetMeasureNoiseYFactor (const PinML& Pins, const FloatM& Frequency, const FloatM& SrcFrequency, const PinML& SrcPins, const FloatM& DUTGain, const FloatM1D& DUTSparameters, const UnsignedS& Averages);

      /** See @ref SetMeasureNoiseYFactor() */
      static void SetMeasureNoiseYFactor (const PinML& Pins, const FloatM1D& Frequency, const FloatM1D& SrcFrequency, const PinML& SrcPins, const FloatM1D& DUTGain, const FloatM2D& DUTSparameters, const UnsignedS& Averages);
      /**
      @par Synopsis

      - Frequency = RF.GetMeasureNoiseSourceFrequency (Pins);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @header{ Return }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ FloatM1D }
           @cell{ O }
           @cell{ Source frequency in Hz }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
      @endtable

      @par Description

      Returns the noise source frequency for the given pins.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ A pin group consisting of RF pins }
        @endrow
        @startrow
           @cell{ Return }
           @cell{ The source frequency in Hz. }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      @par Examples

      @code
RF.SetMeasureNoiseYFactor (MyMsrPins, 2.4GHz, MySrcPins, 70.0, 1);
FloatM1D Gain = RF.GetMeasureNoiseSourceFrequency (MyMsrPins);
      @endcode

      @par See Also

      - SetMeasureNoiseYFactor() - Setups a noise measurement using Y factor method.
      */
      static FloatM GetMeasureNoiseSourceFrequency (const PinM& Pin);

      /** See @ref GetMeasureNoiseSourceFrequency() */
      static FloatM1D GetMeasureNoiseSourceFrequency (const PinML& Pins);
      /**
      @par Synopsis

      - Frequency = RF.GetMeasureNoiseDUTGain (Pins);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @header{ Return }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ FloatM1D }
           @cell{ O }
           @cell{ DUT gain in dB }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
      @endtable

      @par Description

      Returns the DUT gain for the given pins.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ A pin group consisting of RF pins }
        @endrow
        @startrow
           @cell{ Return }
           @cell{ The DUT gain. }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      @par Examples

      @code
RF.SetMeasureNoiseYFactor (MyMsrPins, 2.4GHz, MySrcPins, 70.0, 1);
FloatM1D DUTGain = RF.GetMeasureNoiseDUTGain (MyMsrPins);
      @endcode

      @par See Also

      - SetMeasureNoiseYFactor() - Setups a noise measurement using Y factor method.
      - SetMeasureNoiseTermination() - Setups a noise measurement using termination method.
      */
      static FloatM GetMeasureNoiseDUTGain (const PinM& Pin);

      /** See @ref GetMeasureNoiseDUTGain() */
      static FloatM1D GetMeasureNoiseDUTGain (const PinML& Pins);
      /**
      @par Synopsis

      - RF.SetMeasureNoiseTermination (Pins, Frequency, SourcePins, DUTGain, Averages);
      - RF.SetMeasureNoiseTermination (Pins, Frequency, SourcePins, DUTGain, Averages, LOMode);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ FloatM1D Frequency }
           @cell{ I }
           @cell{ Frequency to be measured in Hz }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ PinML SourcePins }
           @cell{ I }
           @cell{ RF source pins }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ FloatM1D DUTGain }
           @cell{ I }
           @cell{ Gain in dB }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ FloatM2D DUTSparameters }
           @cell{ I }
           @cell{ S11, S21, S12, S22 }
           @cell{  }
           @cell{  }
           @emptycell
           @cell{ X }
           @cell{  }
           @cell{  }
        @endrow
        @startrow
           @cell{ UnsignedM1D Averages }
           @cell{ I }
           @cell{ Number of averages }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ @ref RFLOModeS LOMode }
           @cell{ I }
           @stackcell2{ #RF_HIGH_SIDE_LO (default), #RF_LOW_SIDE_LO }
           @stackcell2{ X, }
           @stackcell2{ X, }
           @stackcell2{ X, }
           @stackcell2{ X, }
           @stackcell2{ X, X }
           @stackcell2{ V, V }
        @endrow
        @startrow
           @cell{ @ref RFNOISEModeS NoiseMode }
           @cell{ I }
           @stackcell4{ #RF_NOISE_BW_1 (default), #RF_NOISE_BW_2, #RF_NOISE_BW_3, #RF_NOISE_BW_4 }
           @stackcell4{ X,  ,  ,   }
           @stackcell4{ X,  ,  ,   }
           @stackcell4{ X,  ,  ,   }
           @stackcell4{ X,  ,  ,   }
           @stackcell4{ X, X, X, X }
           @stackcell4{ V, V, V, V }
        @endrow
      @endtable

      @par Description

      Sets up the tester to perform a noise figure measurement using the termination method.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ Pin group consisting of RF pins\, representing the ports where the measurement will be made. }
        @endrow
        @startrow
           @cell{ Frequency }
           @cell{ Frequency at which noise figure will be calculated. }
        @endrow
        @startrow
           @cell{ SourcePins }
           @cell{ Pin group consisting of RF pins\, representing the ports to be terminated. }
        @endrow
        @startrow
           @cell{ DUTGain }
           @cell{ Gain of the device under test in dB at the noise measure frequency. }
        @endrow
        @startrow
           @cell{ DUTSparameters }
           @cell{ DUT S parameters as as intreleaved real/imaginary pairs. 
                  If UTL_VOID is passed, the DUTGain parameter will be used.}
        @endrow
        @startrow
           @cell{ Averages }
           @cell{ Number of times to average the measurement. }
        @endrow
        @startrow
           @cell{ LOMode }
           @cell{ Optional LO mode of #RF_LO_MODE:
	            - #RF_HIGH_SIDE_LO - (default) Use high side of LO for measurement calculations.
	            - #RF_LOW_SIDE_LO - Use low side of LO for measurement calculations. }
        @endrow
        @startrow
           @cell{NoiseMode}
           @cell{ Optional Noise mode of #RF_NOISE_BW:
                    - #RF_NOISE_BW_1 - 3.2 MHz(default)
                    - #RF_NOISE_BW_2 - 6.4 MHz 
                    - #RF_NOISE_BW_3 - 12.8 MHz 
                    - #RF_NOISE_BW_4 - 25.6 MHz }
        @endrow        
      @endtable

      @par Context

      Pins have to be part of the current setup.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

      - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to
      set a parameter to a value that is outside of the range for the specified pins.

      @par Examples

      @code
RF.Terminate(MySrcPins);
RF.DefineSetup ("MySetup", MySrcPins, RF_SOURCE_NOISE, RF_GEN_SPLIT);       
RF.DefineSetup ("MySetup", MyMsrPins, RF_MEASURE); 
RF.ResolveSetup("MySetup"); // . . . RF.SelectSetup ("MySetup");      
RF.SetSourceNoise (MySrcPins, Src_frequency);       
RF.SetMeasureNoiseTermination (MyMsrPins, 2.4GHz, MySrcPins,MyDUTGain, 3);
// RF.SetMeasureNoiseTermination (MyMsrPins, 2.4GHz, MySrcPins,MyDUTGain, 3, RF_LOW_SIDE_LO); // API usage with LOMode
RF.Prepare();       
RF.StartMeasure(MyMsrPins); RF.Wait(MyMsrPins);       
// Retrieve the noise measurement (defaults to 3 return values as defined below)
FloatM2D MyMsrNoise(MyMsrPins.GetNumPins()), MyMsrNoiseSimData(MyMsrPins.GetNumPins());
RF.ReadNoise (MyMsrPins, MyMsrNoise, MyMsrNoiseSimData);
// MyMsrNoise contains for each site and pin:
// [0] = noise factor result, as a linear ratio 
// [1] = noise figure result, in dB 
// [2] = measured DUT gain in dB, if SetMeasureNoiseYFactor DUTGain argument is not supplied

// Retrieve the Cold/Hot noise along with other noise measurement (total of 5 return values, valid for RedDragon only)
FloatM2D MyMsrNoiseAll(MyMsrPins.GetNumPins(), 5), MyMsrNoiseAllSimData(MyMsrPins.GetNumPins(), 5);
RF.ReadNoise (MyMsrPins, MyMsrNoiseAll, MyMsrNoiseAllSimData);       
// MyMsrNoiseAll contains for each site and pin:
// [0] = noise factor result, as a linear ratio 
// [1] = noise figure result, in dB 
// [2] = measured DUT gain in dB, if SetMeasureNoiseYFactor DUTGain argument is not supplied
// [3] = Cold Noise [valid for RedDragon only]
// [4] = Hot Noise  [valid for RedDragon only]
      @endcode

      @par See Also

      - StartMeasure() - Causes data to be acquired
      - ReadNoise() - Reads back the noise of the acquired data.
      */
      static void SetMeasureNoiseTermination (const PinML& Pins, const FloatM& Frequency, const PinML& SrcPins, const FloatM& DUTGain, const UnsignedS& Averages);

      /** See @ref SetMeasureNoiseTermination() */
      static void SetMeasureNoiseTermination (const PinML& Pins, const FloatM1D& Frequency, const PinML& SrcPins, const FloatM1D& DUTGain, const UnsignedS& Averages);
      /** See @ref SetMeasureNoiseTermination() */
      static void SetMeasureNoiseTermination (const PinML& Pins, const FloatM& Frequency, const PinML& SrcPins, const FloatM& DUTGain, const UnsignedS& Averages,const RFLOModeS& LOMode);
      /** See @ref SetMeasureNoiseTermination() */
      static void SetMeasureNoiseTermination (const PinML& Pins, const FloatM1D& Frequency, const PinML& SrcPins, const FloatM1D& DUTGain, const UnsignedS& Averages,const RFLOModeS& LOMode);
      /** See @ref SetMeasureNoiseTermination() */
      static void SetMeasureNoiseTermination (const PinML& Pins, const FloatM& Frequency, const PinML& SrcPins, const FloatM& DUTGain, const UnsignedS& Averages,const RFLOModeS& LOMode, const RFNOISEModeS& NoiseMode);
      /** See @ref SetMeasureNoiseTermination() */
      static void SetMeasureNoiseTermination (const PinML& Pins, const FloatM1D& Frequency, const PinML& SrcPins, const FloatM1D& DUTGain, const UnsignedS& Averages,const RFLOModeS& LOMode, const RFNOISEModeS& NoiseMode);
      /** See @ref SetMeasureNoiseTermination() */
      static void SetMeasureNoiseTermination (const PinML& Pins, const FloatM& Frequency, const PinML& SrcPins, const FloatM& DUTGain, const FloatM1D& DUTSparameters, const UnsignedS& Averages);
      /** See @ref SetMeasureNoiseTermination() */
      static void SetMeasureNoiseTermination (const PinML& Pins, const FloatM1D& Frequency, const PinML& SrcPins, const FloatM1D& DUTGain, const FloatM2D& DUTSparameters,const UnsignedS& Averages);
      /**
      @par Synopsis

      - RF.ReadNoise (Pins, Noise, SimData);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ FloatM1D Noise }
           @cell{ O }
           @cell{ Noise }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ FloatM1D SimData }
           @cell{ I }
           @cell{ Simulated noise result }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
      @endtable

      @par Description

      Returns the noise factor, noise figure, and DUT gain from the
      last noise measurement. It waits for the data acquisition to be
      completed.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ Pin group consisting of RF pins }
        @endrow
        @startrow
           @cell{ Noise }
           @cell{ Noise factor\, noise figure\, DUT gain\, cold
                   noise and hot noise.
                   The result array contains for each site and pin:
                    - [0] = noise factor result\, as a linear ratio
                    - [1] = noise figure result\, in dB
                    - [2] = measured DUT gain result\, in dB\, if the
                            SetMeasureNoiseYFactor() DUTGain argument is not supplied\,
                            otherwise this is the value supplied for DUTGain in
                            SetMeasureNoiseYFactor() or SetMeasureNoiseTermination()
                    - [3] = cold noise\, valid for RedDragon only
                    - [4] = hot noise\, valid for RedDragon only
                   }
        @endrow
        @startrow
           @cell{ SimData }
           @cell{ A simulated value. In simulator mode this value is
                  returned back as a measurement result if it's not
                  overridden by an active simulator database. If #UTL_VOID
                  is passed\, the instrument drivers will be called
                  to produce a simulated result (typically zero). }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup. This statement is valid
      after a call to @ref SetMeasureNoiseYFactor() or 
      @ref SetMeasureNoiseTermination() and @ref StartMeasure().

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      - #ERR_INVALID_CONTEXT - An attempt is made to read measurement
      results and the last measurement for the given pins has not
      been started with @ref StartMeasure().

      @par Examples

      @code
RF.DefineSetup ("MySetup", MySrcPins, RF_SOURCE_NOISE, RF_GEN_SPLIT);
RF.DefineSetup ("MySetup", MyMsrPins, RF_MEASURE);
RF.ResolveSetup("MySetup");
// . . .
RF.SelectSetup ("MySetup");
RF.SetSourceNoise (MySrcPins, Src_frequency);
RF.SetNoiseSource (MySrcPins, RF_NOISE_ON);
RF.SetMeasureNoiseYFactor (MyMsrPins, 2.4GHz, MySrcPins, 1);
RF.Prepare ();
Time.Wait (3ms); // device settling
RF.StartMeasure (MyMsrPins);
RF.Wait (MyMsrPins);
// Retrieve the noise measurement (defaults to 3 return values as defined below)
FloatM2D MyMsrNoise(MyMsrPins.GetNumPins()), MyMsrNoiseSimData(MyMsrPins.GetNumPins());
RF.ReadNoise (MyMsrPins, MyMsrNoise, MyMsrNoiseSimData);
// MyMsrNoise contains for each site and pin:
// [0] = noise factor result, as a linear ratio 
// [1] = noise figure result, in dB 
// [2] = measured DUT gain in dB, if SetMeasureNoiseYFactor DUTGain argument is not supplied

// Retrieve the Cold/Hot noise along with other noise measurement (total of 5 return values, valid for RedDragon only)
FloatM2D MyMsrNoiseAll(MyMsrPins.GetNumPins(), 5), MyMsrNoiseAllSimData(MyMsrPins.GetNumPins(), 5);
RF.ReadNoise (MyMsrPins, MyMsrNoiseAll, MyMsrNoiseAllSimData);       
// MyMsrNoiseAll contains for each site and pin:
// [0] = noise factor result, as a linear ratio 
// [1] = noise figure result, in dB 
// [2] = measured DUT gain in dB, if SetMeasureNoiseYFactor DUTGain argument is not supplied
// [3] = Cold Noise [valid for RedDragon only]
// [4] = Hot Noise  [valid for RedDragon only]
      @endcode

      @par See Also

      - StartMeasure() - Causes data to be acquired
      - SetMeasureNoiseYFactor() - Setups a noise measurement using Y factor method.
      - SetMeasureNoiseTermination() - Setups a noise measurement using termination method.
      */
      static void ReadNoise (const PinM& Pin, FloatM1D& Noise, const FloatM1D& SimData);

      /** See @ref ReadNoise() */
      static void ReadNoise (const PinML& Pins, FloatM2D& Noise, const FloatM2D& SimData);
      /** @} */
      /** @addtogroup RF_MEAS_VECT
        @{
        */
      /**
      @par Synopsis

      - RF.SetMeasure1PortVector (Pins, Level, Frequency, ResBand, Averages, RatioAverages);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ FloatM Level }
           @cell{ I }
           @cell{ Power level in dBm }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ FloatS1D Frequency }
           @cell{ I }
           @cell{ Frequency in Hz }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ FloatS ResBand }
           @cell{ I }
           @cell{ Resolution bandwidth in Hz }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ UnsignedS Averages }
           @cell{ I }
           @cell{ Number of UTP averages }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ UnsignedS RatioAverages }
           @cell{ I }
           @cell{ Number of ratio averages }
           @emptycell
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
      @endtable

      @par Description

      Sets up the tester to perform a 1 port vector measurement. The
      level and the frequency will be used to setup the RF hardware.
      The resolution bandwidth will be rounded to the closest value
      presented on the tables in @ref SetMeasure(), and the LO generator
      frequency, the digitizer sample rate, the number of points and
      the bin number will be selected accordingly. Value set with
      @ref SetMeasureLevelOffset() does not apply to this measurement.

      @note When in Split Mode simultaneous vector measurements are not supported on DragonRF and must be serialized.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ A pin group consisting of RF pins }
        @endrow
        @startrow
           @cell{ Level }
           @cell{ Source level applied to the calibration plane, in dBm. }
        @endrow
        @startrow
           @cell{ Frequency }
           @cell{ Frequency whose level will be measured. }
        @endrow
        @startrow
           @cell{ ResBand }
           @cell{ Bandwidth of the smallest feature the user wishes to resolve }
        @endrow
        @startrow
           @cell{ Averages }
           @cell{ Number of UTP averages to perform. }
        @endrow
	@startrow
        @cell{ RatioAverages }
        @cell{ Number of ratio averages to perform. }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup. To be used with StartMeasure() to initiate the measurements.
      Not applicable when mode is not set to #RF_MEASURE_VECTOR in DefineSetup().

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

      - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to
      set a parameter to a value that is outside of the range for the specified pins.

      - #ERR_INVALID_PARAMETER - An attempt is made to set
      a parameter to a value that is not valid for the specified pins.

      @par Examples

      @code
RF.DefineSetup ("MySetup", MyMsrPins, RF_MEASURE_VECTOR);
RF.ResolveSetup("MySetup");
// . . .
RF.SelectSetup ("MySetup");
RF.SetMeasure1PortVector (MyMsrPins, -10.0dBm, 2.4GHz, 10kHz, 3);
RF.Prepare();
RF.StartMeasure (MyMsrPins);
FloatM2D MyData1PV, MySimData1PV;
RF.Read1PortVector (MyMsrPins, RF_VECTOR_POLAR, MyData1PV, MySimData1PV);
      @endcode

      @par See Also

      - StartMeasure() - Causes data to be acquired.
      - Read1PortVector() - Reads backs the S11 parameters.
      */
      static void SetMeasure1PortVector (const PinML& Pins, const FloatM& Level, const FloatS& Frequency, const FloatS& ResBand, const UnsignedS& Averages, const UnsignedS& RatioAverages = 1);

      /** See @ref SetMeasure1PortVector() */
      static void SetMeasure1PortVector (const PinML& Pins, const FloatM& Level, const FloatS1D& Frequency, const FloatS& ResBand, const UnsignedS& Averages, const UnsignedS& RatioAverages = 1);
      /** @} */
      /** @addtogroup RF_MEAS_GET
        @{
        */
      /**
      @par Synopsis

      - Type = RF.GetMeasureSequenceMode (Pins);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @header{ Return }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ @ref RFSequenceModeM1D }
           @cell{ O }
           @stackcell2{ #RF_SEQUENCE_INTERNAL, #RF_SEQUENCE_USER }
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @emptycell
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ V,V}
        @endrow
      @endtable

      @par Description

      Returns the sequence mode selected for vector measurements.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ A pin group consisting of RF pins }
        @endrow
        @startrow
           @cell{ Return }
           @cell{ Sequence mode:
                  - #RF_SEQUENCE_INTERNAL
                  - #RF_SEQUENCE_USER }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      @par Examples

      @code
RF.SetMeasure1PortVector (MyMsrPins, -10.0dBm, 2.4GHz, 10kHz, 3);
RFSequenceModeM1D SeqMode = RF.GetMeasureSequenceMode (MyMsrPins);
      @endcode

      @par See Also

      - SetMeasure1PortVector() - Sets the parameters for a 1 port vector measurement
      */
      static RFSequenceModeM GetMeasureSequenceMode (const PinM& Pin);

      /** See @ref GetMeasureSequenceMode() */
      static RFSequenceModeM1D GetMeasureSequenceMode (const PinML& Pins);
      /** @} */
      /** @addtogroup RF_MEAS_VECT
        @{
        */
      /**
      @par Synopsis

      - RF.Read1PortVector (Pins, ResultType, Result, SimData);
      - RF.Read1PortVector (Pins, ResultType, DataMode, Result, SimData);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ @ref RFVectorResultTypeS ResultType }
           @cell{ I }
           @stackcell5{ #RF_VECTOR_CARTESIAN, #RF_VECTOR_LOG_POLAR, #RF_VECTOR_POLAR, #RF_VECTOR_VSWR, #RF_VECTOR_RETURN_LOSS }
           @stackcell5{ X,X,X,X,X}
           @stackcell5{ X,X,X,X,X}
           @emptycell
           @stackcell5{ X,X,X,X,X}
           @stackcell5{ X,X,X,X,X}
           @stackcell5{ V,V,V,V,V}
        @endrow
        @startrow
           @cell{ @ref RFDataModeS DataMode }
           @cell{ I }
           @stackcell2{ #RF_DATA_CALIBRATED, #RF_DATA_RAW }
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @emptycell
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ V,V}
        @endrow
        @startrow
           @cell{ FloatM2D Result }
           @cell{ O }
           @cell{ One-port vector measurement results }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ FloatM2D SimData }
           @cell{ I }
           @cell{ Simulated one-port vector measurements }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
      @endtable

      @par Description

      Returns result of a one-port vector measurement. This statement waits for the data acquisition to be completed.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ Pin group consisting of RF pins. }
        @endrow
        @startrow
           @cell{ ResultType }
           @cell{ Result type:
                  - #RF_VECTOR_CARTESIAN
                  - #RF_VECTOR_LOG_POLAR (return loss)
                  - #RF_VECTOR_POLAR (reflection coefficient)
                  - #RF_VECTOR_VSWR (standing wave ratio)
                  - #RF_VECTOR_RETURN_LOSS (return loss)}
        @endrow
        @startrow
           @cell{ DataMode }
           @cell{ Optional calibration to be applied to the data:
                  - #RF_DATA_CALIBRATED (default)
                  - #RF_DATA_RAW }
        @endrow
        @startrow
           @cell{ Result }
           @cell{ Array containing 2 values (1 pair of complex values) for S11 parameter for each measure frequency for the following result types.
                  - CARTESIAN: [even_indices] = REAL and [odd_indices] = IMAG
                  - LOG POLAR: [even_indices] = +20 LOG<sub>10</sub> (MAGNITUDE) and [odd_indices] = PHASE
                  - POLAR: [even_indices] = MAGNITUDE and [odd_indices] = PHASE @newline

                  Array containing a single value for each measure frequency for the following result types.
                  - VSWR: [index] = ( 1 + MAGNITUDE ) / ( 1 - MAGNITUDE )
                  - RETURN LOSS: [index] = -20 LOG<sub>10</sub> (MAGNITUDE) @newline

                  where, @newline
                  MAGNITUDE:= Root sum square of REAL and IMAG @newline
                  PHASE:= The arc tangent of IMAG/REAL in radians (-PI..PI) }
        @endrow
        @startrow
           @cell{ SimData }
           @cell{ A simulated value. In simulator mode this value is
                  returned back as a measurement result if it's not
                  overridden by an active simulator database. If #UTL_VOID
                  is passed\, the instrument drivers will be called
                  to produce a simulated result (typically zero). }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup. To be used after a call to SetMeasure1PortVector() and StartMeasure().
      Not applicable when mode is not set to #RF_MEASURE_VECTOR in DefineSetup().

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      - #ERR_INVALID_PARAMETER - An attempt is made to set
      a parameter to a value that is not valid for the specified pins.

      - #ERR_INVALID_CONTEXT - An attempt is made to read measurement
      results and the last measurement for the given pins has not
      been started with StartMeasure().

      @par Examples

      @code
RF.DefineSetup ("MySetup", MyMsrPins, RF_MEASURE_VECTOR);
RF.ResolveSetup("MySetup");
// . . .
RF.SelectSetup ("MySetup");
RF.SetMeasure1PortVector (MyMsrPins, -10.0dBm, 2.4GHz, 10kHz, 3);
RF.Prepare();
RF.StartMeasure (MyMsrPins);
FloatM2D MyData1PV, MySimData1PV;
RF.Read1PortVector (MyMsrPins, RF_VECTOR_POLAR, MyData1PV, MySimData1PV);
      @endcode

      @par See Also

      - StartMeasure() - Causes data to be acquired
      - SetMeasure() - Sets the parameters for a narrowband measurement
      */
      static void Read1PortVector (const PinM& Pin, const RFVectorResultTypeS& ResultType, FloatM1D& Result, const FloatM1D& SimData);

      /** See @ref Read1PortVector() */
      static void Read1PortVector (const PinML& Pins, const RFVectorResultTypeS& ResultType, FloatM2D& Result, const FloatM2D& SimData);

      /** See @ref Read1PortVector() */
      static void Read1PortVector (const PinM& Pin, const RFVectorResultTypeS& ResultType, const RFDataModeS& DataMode, FloatM1D& Result, const FloatM1D& SimData);

      /** See @ref Read1PortVector() */
      static void Read1PortVector (const PinML& Pins, const RFVectorResultTypeS& ResultType, const RFDataModeS& DataMode, FloatM2D& Result, const FloatM2D& SimData);

      /**
      @par Synopsis

      - RF.SetMeasure2PortVector (Pins1, Pins2, Level, Frequency, ResBand, Averages);
      - RF.SetMeasure2PortVector (Pins1, Pins2, Level, Frequency, ResBand, Averages, Wait);
      - RF.SetMeasure2PortVector (Pins1, Pins2, Level, DUTGain, Frequency, ResBand, Averages);
      - RF.SetMeasure2PortVector (Pins1, Pins2, Level, DUTGain, Frequency, ResBand, Averages, Wait, RatioAverages);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins1 }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ PinML Pins2 }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ FloatM Level }
           @cell{ I }
           @cell{ Power level in dBm }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ FloatS1D Frequency }
           @cell{ I }
           @cell{ Frequency in Hz }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ FloatS DUTGain }
           @cell{ I }
           @cell{ DUT gain in dB }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ FloatS ResBand }
           @cell{ I }
           @cell{ Resolution bandwidth in Hz }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ UnsignedS Averages }
           @cell{ I }
           @cell{ Non-zero number of UTP averages }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ FloatS Wait }
           @cell{ I }
           @cell{ Time in seconds }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ UnsignedS RatioAverages }
           @cell{ I }
           @cell{ Non-zero number of ratio averages }
           @emptycell
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
      @endtable

      @par Description

      Sets up a two-port vector measurement. All port combinations are 
      supported regardless of calibration status, however, the port
      pairs listed in the table below feature full system calibration
      support.

      @note When in Split Mode simultaneous vector measurements are not supported on DragonRF and must be serialized.

      @anchor VectorRF2PortCalPairs
      @starttable 
        <caption>Calibrated RF Port Pairs</caption>
        @startrow
           @header{ Port }
           @header{ Pair With Port on DragonRF }
           @header{ Pair With Port on RF16 }
	   @header{ Pair With Port on Raven }
        @endrow
        @startrow
           @cell{ 1 }
           @cell{ 2, 3*, 4, 10, 18, 26 }
           @cell{ 2 }
           @cell{ 3 }
        @endrow
        @startrow
           @cell{ 2 }
           @cell{ 3, 4 }
           @emptycell
	   @cell{ 4 }
        @endrow
        @startrow
           @cell{ 3 }
           @cell{ 4, 12, 20, 28 }
           @cell{ 4 }
           @emptycell
        @endrow
	@startrow
           @cell{ 4 }
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ 5 }
           @cell{ 6, 7*, 8, 14, 22, 30 }
           @cell{ 6 }
           @cell{ 7 }
        @endrow
        @startrow
           @cell{ 6 }
           @cell{ 7, 8 }
           @emptycell
	   @cell{ 8 }
        @endrow
        @startrow
           @cell{ 7 }
           @cell{ 8, 16, 24, 32 }
           @cell{ 8 }
	   @emptycell
        @endrow
        @startrow
           @cell{ 9 }
           @cell{ 10, 11* }
           @cell{ 10 }
           @cell{ 11 }
        @endrow
        @startrow
           @cell{ 10 }
	   @emptycell
	   @emptycell
           @cell{ 12 }
        @startrow
           @cell{ 11 }
           @cell{ 12 }
           @cell{ 12 }
	   @emptycell
        @endrow
        @startrow
           @cell{ 13 }
           @cell{ 14, 15* }
           @cell{ 14 }
           @cell{ 15 }
        @endrow
        @startrow
           @cell{ 14 }
	   @emptycell
	   @emptycell
           @cell{ 16 }
        @endrow
        @startrow
           @cell{ 15 }
           @cell{ 16 }
           @cell{ 16 }
	   @emptycell
        @endrow
        @startrow
           @cell{ 17 }
           @cell{ 18, 19*, 20, 26 }
           @emptycell
	   @emptycell
        @endrow
        @startrow
           @cell{ 18 }
           @cell{ 20 }
           @emptycell
	   @emptycell
        @endrow
        @startrow
           @cell{ 19 }
           @cell{ 18, 20, 28 }
           @emptycell
	   @emptycell
        @endrow
        @startrow
           @cell{ 21 }
           @cell{ 22, 23*, 24, 30 }
           @emptycell
	   @emptycell
        @endrow
        @startrow
           @cell{ 22 }
           @cell{ 24 }
           @emptycell
	   @emptycell
        @endrow
        @startrow
           @cell{ 23 }
           @cell{ 22, 24, 32 }
           @emptycell
	   @emptycell
        @endrow
        @startrow
           @cell{ 25 }
           @cell{ 26, 27* }
           @emptycell
	   @emptycell
        @endrow
        @startrow
           @cell{ 27 }
           @cell{ 28 }
           @emptycell
	   @emptycell
        @endrow
        @startrow
           @cell{ 29 }
           @cell{ 30, 31* }
           @emptycell
	   @emptycell
        @endrow
        @startrow
           @cell{ 31 }
           @cell{ 32 }
           @emptycell
	   @emptycell
        @endrow
      @endtable  * - Odd-to-Odd port pairs allow 2-port measures on systems with a single DragonRF brick.              

      In systems with two bricks, the best choice is to use
      RF16-compatible pairs, not only for compatibility, but also to
      maximize (brick to brick) isolation. On test systems with a
      single brick of DragonRF (odd ports only), the available
      odd-to-odd pairs use independent port modules to provide similar
      isolation.

      Pins1 should be the one used when making subsequent calls to start the measure or read the data.
      The read and measure statements store data based on the SetMeasure2PortVector
      statement order of ports.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins1 }
           @cell{ Pin group consisting of RF pins, connected to the DUT input. }
        @endrow
        @startrow
           @cell{ Pins2 }
           @cell{ Pin group consisting of RF pins, connected to the DUT output. }
        @endrow
        @startrow
           @cell{ Level }
           @cell{ Source level applied to the calibration plane, in dBm, to both the forward and reverse ports. }
        @endrow
        @startrow
           @cell{ Frequency }
           @cell{ Frequency at which the measurement will be performed }
        @endrow
        @startrow
           @cell{ DUTGain }
           @cell{ Gain of the device under test dB. Allows for proper ranging of the receiver; defaults to zero if not specified }
        @endrow
        @startrow
           @cell{ ResBand }
           @cell{ Resolution bandwidth in Hz. }
        @endrow
        @startrow
           @cell{ Averages }
           @cell{ Number of times to average }
        @endrow
        @startrow
           @cell{ Wait }
           @cell{ Time in seconds. The wait time occurs between the 
                   forward and reverse measurements. }
        @endrow
	@startrow
           @cell{ RatioAverages }
           @cell{ Number of ratio averages to perform. }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup. To be used with StartMeasure() to initiate the measurements.
      Not applicable when mode is not set to #RF_MEASURE_VECTOR in DefineSetup().

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

      - #ERR_INVALID_PARAMETER - An attempt is made to set
      a parameter to a value that is not valid for the specified pins.

      - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to
      set a parameter to a value that is outside of the range for the specified pins.

      @par Examples

      @code
RF.DefineSetup ("MySetup", MyMsrPins1, MyMsrPins2, RF_MEASURE_VECTOR, RF_GEN_SPLIT_VECTOR);
RF.ResolveSetup("MySetup");
// . . .
RF.SelectSetup ("MySetup");
RF.SetMeasure2PortVector (MyMsrPins1, MyMsrPins2, -10.0dBm, 2.4GHz, 10.0kHz, 3);
RF.Prepare();
RF.StartMeasure (MyMsrPins1);
FloatM2D My2PortData, My2PortSimData;
RF.Read2PortVector (MyMsrPins1, MyMsrPins2, RF_VECTOR_POLAR, My2PortData, My2PortSimData);
      @endcode

      @par See Also

      - StartMeasure() - Causes data to be acquired.
      - Read2PortVector() - Reads back data array for a 2 port vector measurement
      */
      static void SetMeasure2PortVector (const PinML& Pins1, const PinML& Pins2, const FloatM& Level, const FloatS& Frequency, const FloatS& ResBand, const UnsignedS& Averages);

      /** See @ref SetMeasure2PortVector() */
      static void SetMeasure2PortVector (const PinML& Pins1, const PinML& Pins2, const FloatM& Level, const FloatS1D& Frequency, const FloatS& ResBand, const UnsignedS& Averages);

      /** See @ref SetMeasure2PortVector() */
      static void SetMeasure2PortVector (const PinML& Pins1, const PinML& Pins2, const FloatM& Level, const FloatS& Frequency, const FloatS& ResBand, const UnsignedS& Averages, const FloatS& Wait);

      /** See @ref SetMeasure2PortVector() */
      static void SetMeasure2PortVector (const PinML& Pins1, const PinML& Pins2, const FloatM& Level, const FloatS& DUTGain, const FloatS& Frequency, const FloatS& ResBand, const UnsignedS& Averages);

      /** See @ref SetMeasure2PortVector() */
      static void SetMeasure2PortVector (const PinML& Pins1, const PinML& Pins2, const FloatM& Level, const FloatS& DUTGain, const FloatS1D& Frequency, const FloatS& ResBand, const UnsignedS& Averages);

      /** See @ref SetMeasure2PortVector() */
      static void SetMeasure2PortVector (const PinML& Pins1, const PinML& Pins2, const FloatM& Level, const FloatS1D& Frequency, const FloatS& ResBand, const UnsignedS& Averages, const FloatS& Wait);

      /** See @ref SetMeasure2PortVector() */
      static void SetMeasure2PortVector (const PinML& Pins1, const PinML& Pins2, const FloatM& Level, const FloatS& DUTGain, const FloatS& Frequency, const FloatS& ResBand, const UnsignedS& Averages, const FloatS& Wait, const UnsignedS& RatioAverages = 1);

      /** See @ref SetMeasure2PortVector() */
      static void SetMeasure2PortVector (const PinML& Pins1, const PinML& Pins2, const FloatM& Level, const FloatS& DUTGain, const FloatS1D& Frequency, const FloatS& ResBand, const UnsignedS& Averages, const FloatS& Wait, const UnsignedS& RatioAverages = 1);
      /**
      @par Synopsis

      - Wait = RF.GetMeasureVectorWait (Pins);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @header{ Return }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ FloatM1D }
           @cell{ O }
           @cell{ Wait time in s. }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
      @endtable

      @par Description

      Returns the wait time between forward and reverse vector measurements for the given pins.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ A pin group consisting of RF pins }
        @endrow
        @startrow
           @cell{ Return }
           @cell{ The wait time in s. }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      @par Examples

      @code
RF.SetMeasure2PortVector (MyMsrPins1, MyMsrPins2, -10.0dBm, 2.4GHz, 10.0kHz, MsrAverages, MsrPinsWait);
FloatM1D MsrPinsWait = RF.GetMeasureVectorWait (MyMsrPins1);
      @endcode

      @par See Also

      - SetMeasure2PortVector() - Sets the parameters for a 2 port vector measurement
      - SetMeasure2PortSwept() - Sets the parameters for a 2 port swept S-Parameter measurement
      */
      static FloatM GetMeasureVectorWait (const PinM& Pin);

      /** See @ref GetMeasureVectorWait() */
      static FloatM1D GetMeasureVectorWait (const PinML& Pins);
      /**
      @par Synopsis

      - Averages = RF.GetRatioAverages (Pins);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @emptycell
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @header{ Return }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ UnsignedM1D }
           @cell{ O }
           @cell{ Number of ratio averages }
           @emptycell
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
      @endtable

      @par Description

      Returns the number of ratio averages performed on the given 
      pins. 

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ A pin group consisting of RF pins }
        @endrow
        @startrow
           @cell{ Return }
           @cell{ The number of ratio averages. }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      @par Examples

      @code
RF.SetMeasure1PortVector (MyMsrPins, -10.0dBm, 2.4GHz, 10kHz, Averages, RatioAverages);
UnsignedM1D RatioAverages = RF.GetRatioAverages (MyMsrPins);
      @endcode

      @par See Also
      - SetMeasure1PortVector() - Sets the parameters for a 1 port vector measurement
      - SetMeasure2PortVector() - Sets the parameters for a 2 port vector measurement
      */
      static UnsignedM GetRatioAverages (const PinM& Pin);
      /** See @ref GetRatioAverages() */
      static UnsignedM1D GetRatioAverages (const PinML& Pins);

      /**
      @par Synopsis

      - RF.Read2PortVector (Pins1, Pins2, ResultType, Result, SimData);
      - RF.Read2PortVector (Pins1, Pins2, ResultType, DataMode, Result, SimData);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins1 }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ PinML Pins2 }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ @ref RFVectorResultTypeS ResultType }
           @cell{ I }
           @stackcell3{ #RF_VECTOR_CARTESIAN, #RF_VECTOR_LOG_POLAR, #RF_VECTOR_POLAR }
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @emptycell
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ V,V,V}
        @endrow
        @startrow
           @cell{ @ref RFDataModeS DataMode }
           @cell{ I }
           @stackcell2{ #RF_DATA_RAW, #RF_DATA_CALIBRATED }
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @emptycell
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ V,V}
        @endrow
        @startrow
           @cell{ FloatM2D Result }
           @cell{ O }
           @cell{ Two-port vector measurement results }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ FloatM2D SimData }
           @cell{ I }
           @cell{ Simulated two-port vector measurements }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
      @endtable

      @par Description

      Returns the result of a two-port vector measurement. It waits for the data acquisition to be completed.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins1 }
           @cell{ Pin group consisting of RF pins. }
        @endrow
        @startrow
           @cell{ Pins2 }
           @cell{ Pin group consisting of RF pins. }
        @endrow
        @startrow
           @cell{ ResultType }
           @cell{ Result type:
                  - #RF_VECTOR_CARTESIAN
                  - #RF_VECTOR_LOG_POLAR
                  - #RF_VECTOR_POLAR }
        @endrow
        @startrow
           @cell{ DataMode }
           @cell{ Optional calibration to be applied to the data:
                  - #RF_DATA_RAW - use if an uncalibrated port pair is measured.
                  - #RF_DATA_CALIBRATED - (default) use if a calibrated port pair is measured. @newline
                  See @ref VectorRF2PortCalPairs "Calibrated Port Pairs". }
        @endrow
        @startrow
           @cell{ Result }
           @cell{ Array containing 8 values (4 pairs of complex values) for S11\, S21\, S12 and S22 parameters for each measure frequency for the following result types.
                  - CARTESIAN: [even_indices] = REAL and [odd_indices] = IMAG
                  - LOG POLAR: [even_indices] = +20 LOG<sub>10</sub> (MAGNITUDE) and [odd_indices] = PHASE
                  - POLAR: [even_indices] = MAGNITUDE and [odd_indices] = PHASE @newline

                  where, @newline
                  MAGNITUDE:= Root sum square of REAL and IMAG @newline
                  PHASE:= The arc tangent of IMAG/REAL in radians (-PI..PI) }
        @endrow
        @startrow
           @cell{ SimData }
           @cell{ A simulated value. In simulator mode this value is
                  returned back as a measurement result if it's not
                  overridden by an active simulator database. If #UTL_VOID
                  is passed\, the instrument drivers will be called
                  to produce a simulated result (typically zero). }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup. To be used after a call to SetMeasure2PortVector() and StartMeasure().
      Not applicable when mode is not set to #RF_MEASURE_VECTOR in DefineSetup().

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      - #ERR_INVALID_PARAMETER - An attempt is made to set
      a parameter to a value that is not valid for the specified pins.

      - #ERR_INVALID_CONTEXT - An attempt is made to read measurement
      results and the last measurement for the given pins has not
      been started with StartMeasure().

      @par Examples

      @code
RF.DefineSetup ("MySetup", MySrcPins, RF_SOURCE_NOISE);
RF.DefineSetup ("MySetup", MyMsrPins1, MyMsrPins2, RF_MEASURE_VECTOR);
RF.ResolveSetup("MySetup");
// . . .
RF.SelectSetup ("MySetup");
RF.SetMeasure2PortVector (MyMsrPins1, MyMsrPins2, -10.0dBm, 2.4GHz, 10.0kHz, 3);
RF.Prepare();
RF.StartMeasure (MyMsrPins1);
FloatM2D My2PortData, My2PortSimData;
RF.Read2PortVector (MyMsrPins1, MyMsrPins2, RF_VECTOR_POLAR, My2PortData, My2PortSimData);
      @endcode

      @par See Also

      - StartMeasure() - Causes data to be acquired
      - SetMeasure2PortVector() - Sets the parameters for a 2 port vector measurement
      */
      static void Read2PortVector (const PinM& Pin1, const PinM& Pin2, const RFVectorResultTypeS& ResultType, FloatM1D& Result, const FloatM1D& SimData);

      /** See @ref Read2PortVector() */
      static void Read2PortVector (const PinML& Pins1, const PinML& Pins2, const RFVectorResultTypeS& ResultType, FloatM2D& Result, const FloatM2D& SimData);

      /** See @ref Read2PortVector() */
      static void Read2PortVector (const PinM& Pin1, const PinM& Pin2, const RFVectorResultTypeS& ResultType, const RFDataModeS& DataMode, FloatM1D& Result, const FloatM1D& SimData);

      /** See @ref Read2PortVector() */
      static void Read2PortVector (const PinML& Pins1, const PinML& Pins2, const RFVectorResultTypeS& ResultType, const RFDataModeS& DataMode, FloatM2D& Result, const FloatM2D& SimData);

      /** @} */
	  /** @addtogroup RF_MEAS_SWEPT
        @{
        */
      /**
      @par Synopsis

	  - void RF.SetMeasure1PortSwept (Pins, Level, StartFrequency, StopFrequency, FrequencyStep);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @emptycell
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ FloatM Level }
           @cell{ I }
           @cell{ Power level in dBm }
           @cell{ X }
           @emptycell
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ FloatS StartFrequency }
           @cell{ I }
           @cell{ Frequency in Hz }
           @cell{ X }
           @emptycell
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ FloatS StopFrequency }
           @cell{ I }
           @cell{ Frequency in Hz }
           @cell{ X }
           @emptycell
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ FloatS FrequencyStep }
           @cell{ I }
           @cell{ Frequency in Hz }
           @cell{ X }
           @emptycell
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ UnsignedS Averages }
           @cell{ I }
           @cell{ Non-zero number of times to average }
           @cell{ X }
           @emptycell
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ V }
        @endrow
      @endtable

      @par Description

	  Sets up the tester to perform a 1 port swept S-Parameter 
	  measurement. The level and the frequencies will be used to setup
	  the RF hardware. The LO generator frequency, the digitizer 
	  sample rate, the number of points and the bin number will be 
	  selected accordingly. Value set with 
      @ref SetMeasureLevelOffset() does not apply to this measurement.
      
      When using Reddragon, the SetMeasure1PortSwept() API uses the default grid mode, where the entire frequency range is calibrated by default in 5MHz frequency steps, and interpolation is used for the results that do not fall on calibrated points. 
      SetMeasure1PortSweptUser(), on the other hand, requires the exact sweep to be defined in the focus frequency file for calibration, and the calfactors are used directly without interpolation for better
      performance and accuracy. 

      @note When in Split Mode simultaneous vector measurements are not supported on DragonRF and must be serialized.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ A pin group consisting of RF pins }
        @endrow
        @startrow
           @cell{ Level }
           @cell{ Source level applied to the calibration plane, in dBm. }
        @endrow
        @startrow
           @cell{ StartFrequency }
           @cell{ Start of the Frequency band for which S-Parameters will be measured. }
        @endrow
        @startrow
           @cell{ StopFrequency }
           @cell{ End of the Frequency band for which S-Parameters will be measured. }
        @endrow
        @startrow
           @cell{ FrequencyStep }
           @cell{ The interval between frequencies in the measurement band in Hz. RF32 supports 500KHz minimum and any multiple of that, while Reddragon supports 10KHz, 25KHz, 50KHz, 125KHz, and any multiple of 250KHz.}
        @endrow
        @startrow
           @cell{ Averages }
           @cell{ Number of times to average }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

      - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to
      set a parameter to a value that is outside of the range for the specified pins.

      - #ERR_INVALID_PARAMETER - An attempt is made to set
      a parameter to a value that is not valid for the specified pins.

      @par Examples

      @code
  FloatM1D MeasureSwept1Port(PinM Port1, FloatS StartFreq, FloatS StopFreq, FloatS Step)
 {
     FloatS Level      (-10);
     RF.DefineSetup("OnePortSwept", Port1, RF_MEASURE_SWEPT, RF_GEN_SPLIT_VECTOR);
     RF.ResolveSetup("OnePortSwept");
     RF.SelectSetup("OnePortSwept");
     IntS Averages(1);
 
     RF.SetMeasure1PortSwept(Port1, Level, StartFreq, StopFreq, Step, Averages);
 
     RF.Prepare();
     RF.StartMeasure(Port1);
     RF.Wait(Port1);
 
     FloatM1D Data;
     RF.Read1PortSwept(Port1, RF_VECTOR_LOG_POLAR, RF_DATA_CALIBRATED, Data, UTL_VOID);
 
     return Data;
 }
      @endcode

      @par See Also

      - <i>StartMeasure() - </i>Causes data to be acquired.
      - <i>Read1PortSwept() - </i>Reads backs the S parameters.
      */
      static void SetMeasure1PortSwept (const PinML& Pins, const FloatM& Level, const FloatS& StartFrequency, const FloatS& StopFrequency, const FloatS& FrequencyStep, const UnsignedS& Averages = 16);
      
      /** See @ref SetMeasure1PortSwept() */
      static void SetMeasure1PortSweptUser (const PinML& Pins, const FloatM& Level, const FloatS& StartFrequency, const FloatS& StopFrequency, const FloatS& FrequencyStep, const UnsignedS& Averages = 16);
      /** @} */

      /** @addtogroup RF_MEAS_SWEPT
        @{
	@par Swept S-Parameter
	
	Swept S-Parameter API statements enable testing of devices where a changing baseband frequency input is needed to either
characterize the device, or to test the device performance over a range of normal operating frequencies. This feature enables testing
of frequencies over a 200MHz* bandwidth with a single statement. The source carrier frequency remains fixed while the baseband frequency
is varied. At measure, the local oscillator frequency remains fixed.  As a result of the selection of baseband, carrier and local
oscillator frequencies means the inter-modulation products can be ignored when performing analysis. All measurement results are stored
in contiguous memory in the digitizer.
*Reddragon provides 190MHz bandwidth per sweep.

@note Swept S-Parameter measurements are a separately licensed feature of Unison software.

        */
      /**
      @par Synopsis

      - void RF.Read1PortSwept (Pins, ResultType, Result, SimData);
      - void RF.Read1PortSwept (Pins, ResultType, DataMode, Result, SimData);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @emptycell
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ @ref RFVectorResultTypeS ResultType }
           @cell{ I }
           @stackcell5{ #RF_VECTOR_CARTESIAN, #RF_VECTOR_LOG_POLAR, #RF_VECTOR_POLAR, #RF_VECTOR_VSWR, #RF_VECTOR_RETURN_LOSS }
           @stackcell5{ X,X,X,X,X}
           @emptycell
           @emptycell
           @emptycell
           @stackcell5{ X,X,X,X,X}
           @stackcell5{ V,V,V,V,V}
        @endrow
        @startrow
           @cell{ @ref RFDataModeS DataMode }
           @cell{ I }
           @stackcell2{ #RF_DATA_CALIBRATED, #RF_DATA_RAW }
           @stackcell2{ X,X}
           @emptycell
           @emptycell
           @emptycell
           @stackcell2{ X,X}
           @stackcell2{ V,V}
        @endrow
        @startrow
           @cell{ FloatM2D Result }
           @cell{ O }
           @cell{ One-port swept S-Parameter measurement results }
           @cell{ X }
           @emptycell
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ FloatM2D SimData }
           @cell{ I }
           @cell{ Simulated one-port swept S-Parameter measurements }
           @cell{ X }
           @emptycell
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ V }
        @endrow
      @endtable

      @par Description

	  Returns result of a one-port swept S-Parameter measurement. This
	  statement waits for the data acquisition to be completed. 
	  
	  
     @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ Pin group consisting of RF pins. }
        @endrow
        @startrow
           @cell{ ResultType }
           @cell{ Result type:
                  - #RF_VECTOR_CARTESIAN
                  - #RF_VECTOR_LOG_POLAR (return loss)
                  - #RF_VECTOR_POLAR (reflection coefficient)
                  - #RF_VECTOR_VSWR (standing wave ratio)
                  - #RF_VECTOR_RETURN_LOSS (return loss)}
        @endrow
        @startrow
           @cell{ DataMode }
           @cell{ Optional calibration to be applied to the data:
                  - #RF_DATA_CALIBRATED (default)
                  - #RF_DATA_RAW }
        @endrow
        @startrow
           @cell{ Result }
           @cell{ Array containing 2 values (1 pair of complex values) for S11 parameter for each measure frequency for the following result types.
                  - CARTESIAN: [even_indices] = REAL and [odd_indices] = IMAG
                  - LOG POLAR: [even_indices] = +20 LOG<sub>10</sub> (MAGNITUDE) and [odd_indices] = PHASE
                  - POLAR: [even_indices] = MAGNITUDE and [odd_indices] = PHASE @newline

                  Array containing a single value for each measure frequency for the following result types.
                  - VSWR: [index] = ( 1 + MAGNITUDE ) / ( 1 - MAGNITUDE )
                  - RETURN LOSS: [index] = -20 LOG<sub>10</sub> (MAGNITUDE) @newline

                  where, @newline
                  MAGNITUDE:= Root sum square of REAL and IMAG @newline
                  PHASE:= The arc tangent of IMAG/REAL in radians (-PI..PI) }
        @endrow
        @startrow
           @cell{ SimData }
           @cell{ A simulated value. In simulator mode this value is
                  returned back as a measurement result if it's not
                  overridden by an active simulator database. If #UTL_VOID
                  is passed\, the instrument drivers will be called
                  to produce a simulated result (typically zero). }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup. To be used after a
      call to <i>RF.SetMeasure</i> and <i>RF.StartMeasure</i>. Not
	  applicable when measure mode is not set to #RF_MEASURE_SWEPT in 
	  <i>RF.SetMeasure</i>. 

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      - #ERR_INVALID_PARAMETER - An attempt is made to set
      a parameter to a value that is not valid for the specified pins.

      - #ERR_INVALID_CONTEXT - An attempt is made to read measurement
      results and the last measurement for the given pins has not
      been started with <i>RF.StartMeasure</i>.

      @par Examples

      @code
 FloatM1D MeasureSwept1Port(PinM Port1, FloatS StartFreq, FloatS StopFreq, FloatS Step)
 {
     FloatS Level      (-10);
     RF.DefineSetup("OnePortSwept", Port1, RF_MEASURE_SWEPT, RF_GEN_SPLIT_VECTOR);
     RF.ResolveSetup("OnePortSwept");
     RF.SelectSetup("OnePortSwept");
     IntS Averages(1);
 
     RF.SetMeasure1PortSwept(Port1, Level, StartFreq, StopFreq, Step, Averages);
 
     RF.Prepare();
     RF.StartMeasure(Port1);
     RF.Wait(Port1);
 
     FloatM1D Data;
     RF.Read1PortSwept(Port1, RF_VECTOR_LOG_POLAR, RF_DATA_CALIBRATED, Data, UTL_VOID);
 
     return Data;
 } 
      @endcode

      @par See Also

      - <i>StartMeasure() - </i>Causes data to be acquired
      - <i>SetMeasure() - </i>Sets the parameters for a 1 port vector measurement.
      */
      static void Read1PortSwept (const PinM& Pin, const RFVectorResultTypeS& ResultType, FloatM1D& Result, const FloatM1D& SimData);

	  /** See @ref Read1PortSwept() */
      static void Read1PortSwept (const PinML& Pins, const RFVectorResultTypeS& ResultType, FloatM2D& Result, const FloatM2D& SimData);

	  /** See @ref Read1PortSwept() */
      static void Read1PortSwept (const PinM& Pin, const RFVectorResultTypeS& ResultType, const RFDataModeS& DataMode, FloatM1D& Result, const FloatM1D& SimData);

	  /** See @ref Read1PortSwept() */
      static void Read1PortSwept (const PinML& Pins, const RFVectorResultTypeS& ResultType, const RFDataModeS& DataMode, FloatM2D& Result, const FloatM2D& SimData);
      /**
      @par Synopsis

	  - void RF.SetMeasure2PortSwept (Pins1, Pins2, Level, DUTGain, StartFrequency, StopFrequency, FrequencyStep, Averages, Wait);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins1 }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @emptycell
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ PinML Pins2 }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @emptycell
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ FloatM Level }
           @cell{ I }
           @cell{ Power level in dBm }
           @cell{ X }
           @emptycell
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ FloatS DUTGain }
           @cell{ I }
           @cell{ DUT gain in dB }
           @cell{ X }
           @emptycell
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ FloatS StartFrequency }
           @cell{ I }
           @cell{ Start Frequency in Hz }
           @cell{ X }
           @emptycell
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ FloatS StopFrequency }
           @cell{ I }
           @cell{ Stop Frequency in Hz }
           @cell{ X }
           @emptycell
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ FloatS FrequencyStep }
           @cell{ I }
           @cell{ Frequency Step in Hz }
           @cell{ X }
           @emptycell
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ UnsignedS Averages }
           @cell{ I }
           @cell{ Non-zero number of times to average }
           @cell{ X }
           @emptycell
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ FloatS Wait }
           @cell{ I }
           @cell{ Time in seconds }
           @cell{ X }
           @emptycell
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ V }
        @endrow
      @endtable

      @par Description

	  Sets up a two-port swept S-Parameter measurement. All port 
	  combinations are supported regardless of calibration status, 
	  however, the port pairs listed in the table below feature full 
	  system calibration support.
	  
	  On Reddragon the sweptS with multiport feature provides full calibration support to the user on any of the system port pairs.
	  
      When using Reddragon, the SetMeasure2PortSwept() API uses the default grid mode, where the entire frequency range is calibrated by default in 5MHz frequency steps, and interpolation is used for the results that do not fall on calibrated points. 
      SetMeasure2PortSweptUser(), on the other hand, requires the exact sweep to be defined in the focus frequency file for calibration, and the calfactors are used directly without interpolation for better
      performance and accuracy.

	  @note When in Split Mode simultaneous vector measurements are not supported on DragonRF and must be serialized.

      @anchor SweptRF2PortCalPairs
      @starttable 
        <caption>Calibrated RF Port Pairs</caption>
        @startrow
           @header{ Port }
           @header{ Pair With Port on DragonRF }
           @header{ Pair With Port on RF16 }
        @endrow
        @startrow
           @cell{ 1 }
           @cell{ 2, 3*, 4, 10, 18, 26 }
           @cell{ 2 }
        @endrow
        @startrow
           @cell{ 2 }
           @cell{ 4 }
           @emptycell
        @endrow
        @startrow
           @cell{ 3 }
           @cell{ 2, 4, 12, 20, 28 }
           @cell{ 4 }
        @endrow
        @startrow
           @cell{ 5 }
           @cell{ 6, 7*, 8, 14, 22, 30 }
           @cell{ 6 }
        @endrow
        @startrow
           @cell{ 6 }
           @cell{ 8 }
           @emptycell
        @endrow
        @startrow
           @cell{ 7 }
           @cell{ 6, 8, 16, 24, 32 }
           @cell{ 8 }
        @endrow
        @startrow
           @cell{ 9 }
           @cell{ 10, 11* }
           @cell{ 10 }
        @endrow
        @startrow
           @cell{ 11 }
           @cell{ 12 }
           @cell{ 12 }
        @endrow
        @startrow
           @cell{ 13 }
           @cell{ 14, 15* }
           @cell{ 14 }
        @endrow
        @startrow
           @cell{ 15 }
           @cell{ 16 }
           @cell{ 16 }
        @endrow
        @startrow
           @cell{ 17 }
           @cell{ 18, 19*, 20, 26 }
           @emptycell
        @endrow
        @startrow
           @cell{ 18 }
           @cell{ 20 }
           @emptycell
        @endrow
        @startrow
           @cell{ 19 }
           @cell{ 18, 20, 28 }
           @emptycell
        @endrow
        @startrow
           @cell{ 21 }
           @cell{ 22, 23*, 24, 30 }
           @emptycell
        @endrow
        @startrow
           @cell{ 22 }
           @cell{ 24 }
           @emptycell
        @endrow
        @startrow
           @cell{ 23 }
           @cell{ 22, 24, 32 }
           @emptycell
        @endrow
        @startrow
           @cell{ 25 }
           @cell{ 26, 27* }
           @emptycell
        @endrow
        @startrow
           @cell{ 27 }
           @cell{ 28 }
           @emptycell
        @endrow
        @startrow
           @cell{ 29 }
           @cell{ 30, 31* }
           @emptycell
        @endrow
        @startrow
           @cell{ 31 }
           @cell{ 32 }
           @emptycell
        @endrow
      @endtable  * - Odd-to-Odd port pairs allow 2-port measures on systems with a single DragonRF brick.              

      In systems with two bricks, the best choice is to use
      RF16-compatible pairs, not only for compatibility, but also to
      maximize (brick to brick) isolation. On test systems with a
      single brick of DragonRF (odd ports only), the available
      odd-to-odd pairs use independent port modules to provide similar
      isolation.

      Pins1 should be the one used when making subsequent calls to start the measure or read the data.
      The read and measure statements store data based on the SetMeasure2PortVector
      statement order of ports.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins1 }
           @cell{ Pin group consisting of RF pins, connected to the DUT input. }
        @endrow
        @startrow
           @cell{ Pins2 }
           @cell{ Pin group consisting of RF pins, connected to the DUT output. }
        @endrow
        @startrow
           @cell{ Level }
           @cell{ Source level applied to the calibration plane, in dBm, to both the forward and reverse ports. }
        @endrow
        @startrow
           @cell{ DUTGain }
           @cell{ Gain of the device under test dB. Allows for proper ranging of the receiver; defaults to zero if not specified }
        @endrow
        @startrow
           @cell{ StartFrequency }
	       @cell{ Start of the frequency band for which the
	    		measurements will be performed }
        @endrow
        @startrow
           @cell{ StopFrequency }
	       @cell{ End of the frequency band for which the measurements
	    		will be performed }
        @endrow
        @startrow
           @cell{ FrequencyStep }
           @cell{ The interval between frequencies in the measurement
	    		band (in Hz). RF32 supports 500KHz minimum and any multiple of that, while Reddragon supports 10KHz, 25KHz, 50KHz, 125KHz, and any multiple of 250KHz. }
        @endrow
        @startrow
           @cell{ Averages }
           @cell{ Number of times to average }
        @endrow
        @startrow
           @cell{ Wait }
           @cell{ Time in seconds. The wait time occurs between the 
                   forward and reverse measurements. }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

      - #ERR_INVALID_PARAMETER - An attempt is made to set
      a parameter to a value that is not valid for the specified pins.

      - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to
      set a parameter to a value that is outside of the range for the specified pins.

      @par Examples

      @code
 FloatM1D MeasureSwept2Port(PinM Port1, PinM Port2, FloatS StartFreq, FloatS StopFreq, FloatS Step)
 {
     FloatS Level      (-20);
     RF.DefineSetup    ("TwoPortSwept", Port1, Port2, RF_MEASURE_SWEPT, RF_GEN_SPLIT_VECTOR);
     RF.ResolveSetup   ("TwoPortSwept");
     RF.SelectSetup    ("TwoPortSwept");
     IntS Averages     (1);
 
     RF.SetMeasure2PortSwept(Port1, Port2, Level, StartFreq, StopFreq, Step, Averages);
 
     RF.Prepare();
     RF.StartMeasure(Port1);
     RF.Wait(Port1+Port2);
 
     FloatM1D Data;
     RF.Read2PortSwept(Port1, Port2, RF_VECTOR_LOG_POLAR, RF_DATA_CALIBRATED, Data, UTL_VOID);
 
     return Data;
 }
	   
	  @endcode

      @par See Also

      - <i>StartMeasure() - </i>Causes data to be acquired.
	  - <i>Read2PortSwept() - </i>Reads back data array for a 2 port 
	    swept S-Parameter measurement
      */
      static void SetMeasure2PortSwept (const PinML& Pins1, const PinML& Pins2, const FloatM& Level, const FloatS& StartFrequency, const FloatS& StopFrequency, const FloatS& FrequencyStep, const UnsignedS& Averages = 16);

      /** See @ref SetMeasure2PortSwept() */
      static void SetMeasure2PortSwept (const PinML& Pins1, const PinML& Pins2, const FloatM& Level, const FloatS& DUTGain, const FloatS& StartFrequency, const FloatS& StopFrequency, const FloatS& FrequencyStep, const UnsignedS& Averages);

      /** See @ref SetMeasure2PortSwept() */
      static void SetMeasure2PortSwept (const PinML& Pins1, const PinML& Pins2, const FloatM& Level, const FloatS& DUTGain, const FloatS& StartFrequency, const FloatS& StopFrequency, const FloatS& FrequencyStep, const UnsignedS& Averages, const FloatS& Wait);
      
      /** See @ref SetMeasure2PortSwept() */  
      static void SetMeasure2PortSweptUser (const PinML& Pins1, const PinML& Pins2, const FloatM& Level, const FloatS& StartFrequency, const FloatS& StopFrequency, const FloatS& FrequencyStep, const UnsignedS& Averages = 16);

      /** See @ref SetMeasure2PortSwept() */
      static void SetMeasure2PortSweptUser (const PinML& Pins1, const PinML& Pins2, const FloatM& Level, const FloatS& DUTGain, const FloatS& StartFrequency, const FloatS& StopFrequency, const FloatS& FrequencyStep, const UnsignedS& Averages);

      /** See @ref SetMeasure2PortSwept() */
      static void SetMeasure2PortSweptUser (const PinML& Pins1, const PinML& Pins2, const FloatM& Level, const FloatS& DUTGain, const FloatS& StartFrequency, const FloatS& StopFrequency, const FloatS& FrequencyStep, const UnsignedS& Averages, const FloatS& Wait);
    
      
      /**
      @par Synopsis

	  - void RF.Read2PortSwept (Pins1, Pins2, ResultType, Result, SimData);
	  - void RF.Read2PortSwept (Pins1, Pins2, ResultType, DataMode, Result, SimData);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins1 }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @emptycell
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ PinML Pins2 }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @emptycell
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ @ref RFVectorResultTypeS ResultType }
           @cell{ I }
           @stackcell3{ #RF_VECTOR_CARTESIAN, #RF_VECTOR_LOG_POLAR, #RF_VECTOR_POLAR }
           @stackcell3{ X,X,X}
           @emptycell
           @emptycell
           @emptycell
           @stackcell3{ X,X,X}
           @stackcell3{ V,V,V}
        @endrow
        @startrow
           @cell{ @ref RFDataModeS DataMode }
           @cell{ I }
           @stackcell2{ #RF_DATA_RAW, #RF_DATA_CALIBRATED }
           @stackcell2{ X,X}
           @emptycell
           @emptycell
           @emptycell
           @stackcell2{ X,X}
           @stackcell2{ V,V}
        @endrow
        @startrow
           @cell{ FloatM2D Result }
           @cell{ O }
           @cell{ Two-port swept S-Parameter measurement results }
           @cell{ X }
           @emptycell
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ FloatM2D SimData }
           @cell{ I }
           @cell{ Simulated two-port swept S-Parameter measurements }
           @cell{ X }
           @emptycell
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ V }
        @endrow
      @endtable

      @par Description

	  Returns the result of a two-port swept S-Parameter measurement. 
	  It waits for the data acquisition to be completed. 

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins1 }
           @cell{ Pin group consisting of RF pins. }
        @endrow
        @startrow
           @cell{ Pins2 }
           @cell{ Pin group consisting of RF pins. }
        @endrow
        @startrow
           @cell{ ResultType }
           @cell{ Result type:
                  - #RF_VECTOR_CARTESIAN
                  - #RF_VECTOR_LOG_POLAR
                  - #RF_VECTOR_POLAR }
        @endrow
        @startrow
           @cell{ DataMode }
           @cell{ Optional calibration to be applied to the data:
                  - #RF_DATA_RAW - use if an uncalibrated port pair is measured.
                  - #RF_DATA_CALIBRATED - (default) use if a calibrated port pair is measured. @newline
                  See @ref SweptRF2PortCalPairs "Calibrated Port Pairs". }
        @endrow
        @startrow
           @cell{ Result }
           @cell{ Array containing 8 values (4 pairs of complex values) for S11\, S21\, S12 and S22 parameters for each measure frequency for the following result types.
                  - CARTESIAN: [even_indices] = REAL and [odd_indices] = IMAG
                  - LOG POLAR: [even_indices] = +20 LOG<sub>10</sub> (MAGNITUDE) and [odd_indices] = PHASE
                  - POLAR: [even_indices] = MAGNITUDE and [odd_indices] = PHASE @newline

                  where, @newline
                  MAGNITUDE:= Root sum square of REAL and IMAG @newline
                  PHASE:= The arc tangent of IMAG/REAL in radians (-PI..PI) }
        @endrow
        @startrow
           @cell{ SimData }
           @cell{ A simulated value. In simulator mode this value is
                  returned back as a measurement result if it's not
                  overridden by an active simulator database. If #UTL_VOID
                  is passed\, the instrument drivers will be called
                  to produce a simulated result (typically zero). }
        @endrow
      @endtable

      @par Context

	  Pins have to be part of the current setup. Must be after a call 
	  to @ref SetMeasure2PortSwept() and @ref StartMeasure(). 

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      - #ERR_INVALID_PARAMETER - An attempt is made to set
      a parameter to a value that is not valid for the specified pins.

      - #ERR_INVALID_CONTEXT - An attempt is made to read measurement
      results and the last measurement for the given pins has not
      been started with <i>RF.StartMeasure</i>.

      @par Examples

      @code
 FloatM1D MeasureSwept2Port(PinM Port1, PinM Port2, FloatS StartFreq, FloatS StopFreq, FloatS Step)
 {
     FloatS Level      (-20);
     RF.DefineSetup    ("TwoPortSwept", Port1, Port2, RF_MEASURE_SWEPT, RF_GEN_SPLIT_VECTOR);
     RF.ResolveSetup   ("TwoPortSwept");
     RF.SelectSetup    ("TwoPortSwept");
     IntS Averages     (1);
 
     RF.SetMeasure2PortSwept(Port1, Port2, Level, StartFreq, StopFreq, Step, Averages);
 
     RF.Prepare();
     RF.StartMeasure(Port1);
     RF.Wait(Port1+Port2);
 
     FloatM1D Data;
     RF.Read2PortSwept(Port1, Port2, RF_VECTOR_LOG_POLAR, RF_DATA_CALIBRATED, Data, UTL_VOID);
 
     return Data;
 }
      @endcode

      @par See Also

      - <i>StartMeasure() - </i>Causes data to be acquired
	  - <i>SetMeasure2PortSwept() - </i>Sets the parameters for a 2 
	    port swept S-Parameter measurement
      */
      static void Read2PortSwept (const PinM& Pin1, const PinM& Pin2, const RFVectorResultTypeS& ResultType, FloatM1D& Result, const FloatM1D& SimData);

	  /** See @ref Read2PortSwept() */
      static void Read2PortSwept (const PinML& Pins1, const PinML& Pins2, const RFVectorResultTypeS& ResultType, FloatM2D& Result, const FloatM2D& SimData);

	  /** See @ref Read2PortSwept() */
      static void Read2PortSwept (const PinM& Pin1, const PinM& Pin2, const RFVectorResultTypeS& ResultType, const RFDataModeS& DataMode, FloatM1D& Result, const FloatM1D& SimData);

	  /** See @ref Read2PortSwept() */
      static void Read2PortSwept (const PinML& Pins1, const PinML& Pins2, const RFVectorResultTypeS& ResultType, const RFDataModeS& DataMode, FloatM2D& Result, const FloatM2D& SimData);
      /** @} */
      /** @addtogroup RF_MEAS_HARM
        @{
        */
      /**
      @par Synopsis

      - RF.SetMeasureHarmonic (Pins, HarmonicLevel, Frequency, Harmonic, ResBand, Averages, mode = RF_REFLECTED);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @emptycell
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ FloatM1D HarmonicLevel }
           @cell{ I }
           @cell{ Expected Harmonic Level in dBm }
           @cell{ X }
           @emptycell
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ FloatM1D Frequency }
           @cell{ I }
           @cell{ Frequencies in Hz }
           @cell{ X }
           @emptycell
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ UnsignedS Harmonic }
           @cell{ I }
           @cell{ Harmonic # (2..) }
           @cell{ X }
           @emptycell
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ FloatM1D ResBand }
           @cell{ I }
           @cell{ Resolution bandwidth in Hz }
           @cell{ X }
           @emptycell
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ UnsignedM1D Averages }
           @cell{ I }
           @cell{ Unsigned integer }
           @cell{ X }
           @emptycell
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ @ref RFMeasureModeS mode }
           @cell{ I }
           @cell{ One of #RF_MEASURE_MODE }
           @emptycell
           @emptycell
           @cell{ X }
           @emptycell
           @emptycell
           @emptycell
        @endrow
      @endtable

      @par Description

      Sets up the tester to perform a harmonic measurement. When 
      the specified level for the harmonic is below 10dB, an 
      appropriate path is selected to provide additional gain. The resolution
      bandwidth will be rounded to one of these values: 0Hz, 100Hz,
      300Hz, 1kHz, 3kHz, 10kHz, 30kHz, 100kHz, and 300kHz.
      Use GetResolutionBandwidth() to check the actual value. In under
      sample mode only 100Hz, 300Hz, 1kHz, and 3kHz are supported.
      0Hz will perform a digital down conversion to DC for 8 sample points.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ Pin group consisting of DragonRF pins. }
        @endrow
        @startrow
           @cell{ HarmonicLevel }
           @cell{ Highest power level expected to be measured for the harmonic. }
        @endrow
        @startrow
           @cell{ Frequency }
           @cell{ Frequency of the fundamental. }
        @endrow
        @startrow
           @cell{ Harmonic }
           @cell{ Number representing the harmonic (2<sup>nd</sup>\, 3<sup>rd</sup>\, ) }
        @endrow
        @startrow
           @cell{ ResBand }
           @cell{ Bandwidth of the smallest feature the user wishes to resolve }
        @endrow
        @startrow
           @cell{ Averages }
           @cell{ Number of UTP averages to be performed. 1 implies no averaging. }
        @endrow
        @startrow
           @cell{ mode }
           @cell{ Measure mode  }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

      - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to
      set a parameter to a value that is outside of the range for the specified pins.

      - #ERR_INVALID_PARAMETER - An attempt is made to set
      a parameter to a value that is not valid for the specified pins.

      @par Examples

      @code
if firstRun {
    SitesContext loadedSites(LOADED_SITES_TYPE);
    RF.DefineSetup ("MySetup", MyMsrPins, RF_MEASURE);
    RF.ResolveSetup("MySetup");
}
// . . .
RF.SelectSetup ("MySetup");
RF.SetMeasureHarmonic (MyMsrPins, -10.0dBm, 2.4GHz, 2, 10kHz, 3);
RF.Prepare();
TIME.Wait(DUTWaitTime);
RF.StartMeasure(MyMsrPin);
RF.ReadPower(MyMsrPins, msrPowerResult, simPower);
      @endcode

      @par See Also

      - StartMeasure() - Causes data to be acquired.
      */
      static void SetMeasureHarmonic (const PinML& Pins, const FloatM& HarmonicLevel, const FloatM& Frequency, const UnsignedS& Harmonic, const FloatM& ResBand, const UnsignedS& Averages, const RFMeasureModeS& mode = RF_REFLECTED);

      /** See @ref SetMeasureHarmonic() */
      static void SetMeasureHarmonic (const PinML& Pins, const FloatM1D& HarmonicLevel, const FloatM1D& Frequency, const UnsignedS& Harmonic, const FloatM1D& ResBand, const UnsignedS& Averages, const RFMeasureModeS& mode = RF_REFLECTED);
      /**
      @par Synopsis

      - Frequency = RF.GetMeasureHarmonic (Pins);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @emptycell
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @header{ Return }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ UnsignedM1D }
           @cell{ O }
           @cell{ Harmonic number }
           @cell{ X }
           @emptycell
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
        @endrow
      @endtable

      @par Description

      Returns the measured harmonic number for the given pins.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ A pin group consisting of RF pins }
        @endrow
        @startrow
           @cell{ Return }
           @cell{ Harmonic number }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      @par Examples

      @code
RF.DefineSetup ("MySetup", MyMsrPins, RF_MEASURE);
RF.ResolveSetup("MySetup");
// . . .
RF.SelectSetup ("MySetup");
RF.SetMeasureHarmonic (MyMsrPins, -10.0dBm, 2.4GHz, 2, 10kHz, 3);
UnsignedM1D MsrHarmonic = RF.GetMeasureHarmonic (MyMsrPins);
      @endcode

      @par See Also

      - SetMeasureHarmonic() - Sets the parameters for a harmonics measurement.
      */
      static UnsignedM GetMeasureHarmonic (const PinM& Pin);

      /** See @ref GetMeasureHarmonic() */
      static UnsignedM1D GetMeasureHarmonic (const PinML& Pins);
      /** @} */
      /** @addtogroup RF_MEAS
        @{
        */
      /**
      @par Synopsis

      - RF.ReadTimeDomain(Pins, DataMode, Data, SimData);
      - RF.ReadTimeDomain(Pins, Data, SimData, ScaleFactor=0);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ @ref RFDataModeS DataMode }
           @cell{ I }
           @stackcell2{ #RF_DATA_CALIBRATED, #RF_DATA_RAW }
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
        @endrow
        @startrow
           @cell{ FloatM2D Data }
           @cell{ O }
           @cell{ Array of acquired time domain data }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ IntM2D Data }
           @cell{ O }
           @cell{ Array of raw acquired time domain data }
           @emptycell
           @emptycell
           @cell{ X }
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ FloatM2D SimData }
           @cell{ I }
           @cell{ Simulated time domain data }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ IntM2D SimData }
           @cell{ I }
           @cell{ Simulated raw time domain data }
           @emptycell
           @emptycell
           @cell{ X }
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ IntS ScaleFactor }
           @cell{ I }
           @cell{ Scale factor }
           @emptycell
           @emptycell
           @cell{ X }
           @emptycell
           @emptycell
           @emptycell
        @endrow
      @endtable

      @par Description

      Returns the acquired time domain data. This statement waits for the data acquisition to be completed.<BR>
      The actual data returned is fully dependent on the last measurement type if scalar, vector or noise as described below.

      After a scalar measurement, the captured data will be returned and its size will depend on the resolution bandwidth previously define with @ref SetMeasure().<BR>

      After a scalar user measurement, data will include a single capture or one for each loop (1..N) when specified in @ref SetDigitizer().<BR>
      The slice size will be the number of samples requested from @ref SetDigitizer().<BR>
      |__1__|__2__|_..._|__N__|

      After a noise measurement, data will include both hot (H) and cold (C) measurements, where applicable, for each average requested (1..N).<BR>
      Every slice will be of 4096 samples.<BR>
      |__C1__|__C2__|_..._|__CN__|__H1__|__H2__|_..._|__HN__|

      After a 1 port vector measure, data will include both incident (I) and reflected (R) measurements for each frequency (1..N).<BR>
      Each slice size will depend on the resolution bandwidth previously specified by @ref SetMeasure1PortVector().<BR>
      |__I1__|__I2__|_..._|__IN__|__R1__|__R2__|_..._|__RN__|

      After a 2 port vector measurement, data will include both forward (F) and reverse (R) measurements, for both incident (I) and reflected (R), for each frequency specified (1..N).<BR>
      Each slice size will depend on the resolution bandwidth previously specified by @ref SetMeasure2PortVector().<BR>
      Note that the actual contents vary from each one of the 2 pins involved on this vector measurement.<BR>
      |__FI1__|__FI2__|_..._|__FIN__|__FR1__|__FR2__|_..._|__FRN__|__RR1__|__RR2__|_..._|__RRN__|__n/a__|__n/a__|_..._|__n/a__| 1st Pin<BR>
      |__FR1__|__FR2__|_..._|__FRN__|__n/a__|__n/a__|_..._|__n/a__|__RI1__|__RI2__|_..._|__RIN__|__RR1__|__RR2__|_..._|__RRN__| 2nd Pin
      
      The Nighthawk allows the raw (uncalibrated) measure data to be read back as an IntM2D data array.
      The data width depends upon the measure precision.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ Pin group consisting of RF pins }
        @endrow
        @startrow
           @cell{ DataMode }
           @stackcell2{ #RF_DATA_CALIBRATED, #RF_DATA_RAW }
        @endrow
        @startrow
           @cell{ Data }
           @cell{ Array of acquired time domain data. If the data is read back into an IntM2D array, it is #RF_DATA_RAW. }
        @endrow
        @startrow
           @cell{ SimData }
           @cell{ A simulated value. In simulator mode this value is
                  returned back as a measurement result if it's not
                  overridden by an active simulator database. If #UTL_VOID
                  is passed\, the instrument drivers will be called
                  to produce a simulated result (typically zero). }
        @endrow
        @startrow
           @cell{ ScaleFactor }
           @cell{ When reading the data back into an IntM2D array, this 
                   scale factor is used to right-shift the data by this many bits. }
        @endrow
      @endtable

      @par Calibrated versus Raw Data
                
      When #RF_DATA_RAW raw data is selected, the digitizer data is returned with
      no modifications. 

      When #RF_DATA_CALIBRATED calibrated data is selected, the system calibrates
      the amplitude of the time domain signal by applying an FIR filter to the
      data. The FIR filter has a settling time dependent on the length of the
      filter. The software uses the last M points of the signal to pre-load the
      filter, so that when the first data point is shifted through, the output is
      already in steady state with no filter delay, for signals which are
      periodic.

      For signals which are not periodic, reading calibrated data means for 
      Hummingbird digitizers that the first 192 data points of data are in the 
      filter settling time and should be ignored. For WDSP the first 48 data 
      points of data are in the filter settling time and should be ignored.
      Users are advised in this case to either capture an additional 192 data points 
      for Hummingbird digitizers or an additional 48 data points for WDSP and 
      ignore the beginning of the data, or to read back the data raw and apply 
      amplitude calibration by some other means, if it is needed.

      @par Context

      Pins have to be part of the current setup. Can only be used after a call to @ref StartMeasure().

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      - #ERR_INVALID_CONTEXT - An attempt is made to read measurement
      results and the last measurement for the given pins has not
      been started with @ref StartMeasure().

      - #ERR_INVALID_PARAMETER - An attempt is made to set
      a parameter to a value that is not valid for the specified pins.

      @par Examples

      @code
RF.DefineSetup ("MySetup", MyMsrPins, RF_MEASURE);
RF.ResolveSetup("MySetup");
RF.SetMeasure (MyMsrPins, RF_SCALAR, -10.0dBm, 2.4GHz, 10kHz);
RF.Prepare();
RF.StartMeasure (MyMsrPins);
FloatM2D MyTimeData, MySimTimeData;
RF.ReadTimeDomain (MyMsrPins, RF_DATA_CALIBRATED, MyTimeData, MySimTimeData);
      @endcode

      @par See Also

      - StartMeasure() - Causes data to be acquired
      */
      static void ReadTimeDomain (const PinM& Pin, const RFDataModeS& DataMode, FloatM1D& Data, const FloatM1D& SimData);

      /** See @ref ReadTimeDomain() */
    static void ReadTimeDomain (const PinM& Pin,  IntM1D& Data, const IntM1D& SimData, const IntS& ScaleFactor=0);
      /** See @ref ReadTimeDomain(const PinM& Pin, const UnsignedM& Offset, const UnsignedS& Samples, const RFDataModeS& DataMode, FloatM1D& Data, const FloatM1D& SimData) */
    static void ReadTimeDomain (const PinM& Pin, const UnsignedM& Offset, const UnsignedS& Samples,  IntM1D& Data, const IntM1D& SimData, const IntS& ScaleFactor=0);
      /** See @ref ReadTimeDomain() */
    static void ReadTimeDomain (const PinML& Pin,  IntM2D& Data, const IntM2D& SimData, const IntS& ScaleFactor=0);
      /** See @ref ReadTimeDomain(const PinM& Pin, const UnsignedM& Offset, const UnsignedS& Samples, const RFDataModeS& DataMode, FloatM1D& Data, const FloatM1D& SimData) */
    static void ReadTimeDomain (const PinML& Pin, const UnsignedM& Offset, const UnsignedS& Samples,  IntM2D& Data, const IntM2D& SimData, const IntS& ScaleFactor=0);

      /** See @ref ReadTimeDomain() */
      static void ReadTimeDomain (const PinML& Pins, const RFDataModeS& DataMode, FloatM2D& Data, const FloatM2D& SimData);

      /**
      @par Synopsis

      - RF.ReadTimeDomain(Pins, Offset, Samples, DataMode, Data, SimData);
      - RF.ReadTimeDomain(Pins, Offset, Samples, DataMode, Data, SimData, ScaleFactor=0);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ UnsignedM Offset }
           @cell{ I }
           @cell{ Offset in data }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ UnsignedS Samples }
           @cell{ I }
           @cell{ Number of samples }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ @ref RFDataModeS DataMode }
           @cell{ I }
           @stackcell2{ #RF_DATA_CALIBRATED, #RF_DATA_RAW }
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
        @endrow
        @startrow
           @cell{ FloatM2D Data }
           @cell{ O }
           @cell{ Array of acquired time domain data }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ IntM2D Data }
           @cell{ O }
           @cell{ Array of raw acquired time domain data }
           @emptycell
           @emptycell
           @cell{ X }
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ FloatM2D SimData }
           @cell{ I }
           @cell{ Simulated time domain data }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ IntM2D SimData }
           @cell{ I }
           @cell{ Simulated raw time domain data }
           @emptycell
           @emptycell
           @cell{ X }
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ IntS ScaleFactor }
           @cell{ I }
           @cell{ Scale factor }
           @emptycell
           @emptycell
           @cell{ X }
           @emptycell
           @emptycell
           @emptycell
        @endrow
      @endtable

      @par Description

      Returns a slice of the acquired time domain data. This statement waits for the data acquisition to be completed.

      The Nighthawk allows the raw (uncalibrated) measure data to be read back as an IntM2D data array.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ Pin group consisting of RF pins }
        @endrow
        @startrow
           @cell{ Offset }
           @cell{ Start sample in capture data. }
        @endrow
        @startrow
           @cell{ Samples }
           @cell{ Number of samples to read back. }
        @endrow
        @startrow
           @cell{ DataMode }
           @stackcell2{ #RF_DATA_CALIBRATED, #RF_DATA_RAW }
        @endrow
        @startrow
           @cell{ Data }
           @cell{ Array of acquired time domain data. If the data is read back into an IntM2D array, it is #RF_DATA_RAW. }
        @endrow
        @startrow
           @cell{ SimData }
           @cell{ A simulated value. In simulator mode this value is
                  returned back as a measurement result if it's not
                  overridden by an active simulator database. If #UTL_VOID
                  is passed\, the instrument drivers will be called
                  to produce a simulated result (typically zero). }
        @endrow
        @startrow
           @cell{ ScaleFactor }
           @cell{ When reading the data back into an IntM2D array, this 
                   scale factor is used to right-shift the data by this many bits. }
        @endrow
      @endtable

      @par Calibrated versus Raw Data
                
      When #RF_DATA_RAW raw data is selected, the digitizer data is returned with
      no modifications. 

      When #RF_DATA_CALIBRATED calibrated data is selected, the system calibrates
      the amplitude of the time domain signal by applying an FIR filter to the
      data. The FIR filter has a settling time dependent on the length of the
      filter. The software uses the last M points of the signal to pre-load the
      filter, so that when the first data point is shifted through, the output is
      already in steady state with no filter delay, for signals which are
      periodic.

      For signals which are not periodic, reading calibrated data means for 
      Hummingbird digitizers that the first 192 data points of data are in the 
      filter settling time and should be ignored. For WDSP the first 48 data 
      points of data are in the filter settling time and should be ignored.
      Users are advised in this case to either capture an additional 192 data points 
      for Hummingbird digitizers or an additional 48 data points for WDSP and 
      ignore the beginning of the data, or to read back the data raw and apply 
      amplitude calibration by some other means, if it is needed.

      @par Context

      Pins have to be part of the current setup. Can only be used after a call to @ref StartMeasure().

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      - #ERR_INVALID_CONTEXT - An attempt is made to read measurement
      results and the last measurement for the given pins has not
      been started with @ref StartMeasure().

      - #ERR_INVALID_PARAMETER - An attempt is made to set
      a parameter to a value that is not valid for the specified pins.

      @par Examples

      @code
RF.DefineSetup ("MySetup", MyMsrPins, RF_MEASURE);
RF.ResolveSetup("MySetup");
RF.SetMeasure (MyMsrPins, RF_SCALAR, -10.0dBm, 2.4GHz, 10kHz);
RF.Prepare();
RF.StartMeasure (MyMsrPins);
FloatM2D MyTimeData, MySimTimeData;
RF.ReadTimeDomain (MyMsrPins, 1024, 256, RF_DATA_CALIBRATED, MyTimeData, MySimTimeData);
      @endcode

      @par See Also

      - StartMeasure() - Causes data to be acquired
      */
      static void ReadTimeDomain (const PinM& Pin, const UnsignedM& Offset, const UnsignedS& Samples, const RFDataModeS& DataMode, FloatM1D& Data, const FloatM1D& SimData);

      /** See @ref ReadTimeDomain(const PinM& Pin, const UnsignedM& Offset, const UnsignedS& Samples, const RFDataModeS& DataMode, FloatM1D& Data, const FloatM1D& SimData) */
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

      /**
      @par Synopsis

      - RF.ReadFrequencyDomain (Pin, Mode, DataMode, Data, SimData);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ @ref RFFrequencyDomainModeS Mode }
           @cell{ I }
           @stackcell4{ #RF_FFT, #RF_POWER_FFT, #RF_LOG_DBC, #RF_LOG_DBM }
           @stackcell4{ X,X,X,X}
           @stackcell4{ X,X,X,X}
           @emptycell
           @stackcell4{ X,X,X,X}
           @stackcell4{ X,X,X,X}
           @stackcell4{ X,X,X,X}
        @endrow
        @startrow
           @cell{ @ref RFDataModeS DataMode }
           @cell{ I }
           @stackcell2{ #RF_DATA_CALIBRATED, #RF_DATA_RAW }
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @emptycell
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
        @endrow
        @startrow
           @cell{ FloatM2D Data }
           @cell{ O }
           @cell{ Array of frequency domain data }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ FloatM2D SimData }
           @cell{ I }
           @cell{ Simulated frequency domain data }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
      @endtable

      @par Description

      Returns the calculated frequency domain data based on the specified modes. It waits for the data acquisition to be completed.<BR>
      The actual data returned is fully dependent on the last measurement type if scalar, vector or noise as described below.

      After a scalar measurement, a single fft will be returned with its size dependent on the resolution bandwidth previously define with @ref SetMeasure().<BR>

      After a scalar user measurement, data will include a single fft or one for each loop (1..N) when specified in @ref SetDigitizer().<BR>
      The fft(s) size will depend the number of samples requested from @ref SetDigitizer().<BR>
      |__1__|__2__|_..._|__N__|

      After a noise measurement, data will include a fft for both hot (H) and cold (C) measurements, where applicable, for each average requested (1..N).<BR>
      Every fft will be of 4096 elements when RF_FFT mode is requested or 2049 elements otherwise (power versions).<BR>
      |__C1__|__C2__|_..._|__CN__|__H1__|__H2__|_..._|__HN__|

      After a 1 port vector measure, data will include a fft for both incident (I) and reflected (R) measurements for each frequency (1..N).<BR>
      Each fft size will depend on the resolution bandwidth previously specified by @ref SetMeasure1PortVector().<BR>
      |__I1__|__I2__|_..._|__IN__|__R1__|__R2__|_..._|__RN__|

      After a 2 port vector measurement, data will include a fft for both forward (F) and reverse (R) measurements, for both incident (I) and reflected (R), for each frequency specified (1..N).<BR>
      Each fft size will depend on the resolution bandwidth previously specified by @ref SetMeasure2PortVector().<BR>
      Note that the actual contents vary from each one of the 2 pins involved on this vector measurement.<BR>
      |__FI1__|__FI2__|_..._|__FIN__|__FR1__|__FR2__|_..._|__FRN__|__RR1__|__RR2__|_..._|__RRN__|__n/a__|__n/a__|_..._|__n/a__| 1st Pin<BR>
      |__FR1__|__FR2__|_..._|__FRN__|__n/a__|__n/a__|_..._|__n/a__|__RI1__|__RI2__|_..._|__RIN__|__RR1__|__RR2__|_..._|__RRN__| 2nd Pin

      For 0Hz resolution bandwidth measurements (not applicable for noise), the fft size will be 2N where N is the number of samples captured, if RF_FFT mode is requested. Otherwise the size of the fft will be the N.<BR>
      For non 0Hz resolution bandwidth measurements, the fft size will be N, if RF_FFT, otherwise the size will be the N/2+1.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ Pin group consisting of RF pins }
        @endrow
        @startrow
           @cell{ Mode }
           @cell{ Operation to perform on data:
                  - #RF_FFT
                  - #RF_POWER_FFT
                  - #RF_LOG_DBC
                  - #RF_LOG_DBM }
        @endrow
        @startrow
           @cell{ DataMode }
           @cell{ Calibration to be applied to the data:<BR>
                  - #RF_DATA_CALIBRATED
                  - #RF_DATA_RAW }
        @endrow
        @startrow
           @cell{ Data }
           @cell{ Array of calculated frequency domain data. }
        @endrow
        @startrow
           @cell{ SimData }
           @cell{ A simulated value. In simulator mode this value is
                  returned back as a measurement result if it's not
                  overridden by an active simulator database. If #UTL_VOID
                  is passed\, the instrument drivers will be called
                  to produce a simulated result (typically zero). }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup. To be used after a
      call to @ref SetMeasureUser() and @ref StartMeasure().

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      - #ERR_INVALID_PARAMETER - An attempt is made to set
      a parameter to a value that is not valid for the specified pins.

      - #ERR_INVALID_CONTEXT - An attempt is made to read measurement
      results and the last measurement for the given pins has not
      been started with @ref StartMeasure().

      @par Examples

      @code
RF.DefineSetup ("MySetup", MyMsrPins, RF_MEASURE);
RF.ResolveSetup("MySetup");
// . . .
RF.SelectSetup ("MySetup");
RF.SetMeasureUser (MyMsrPins, RF_SCALAR, -10.0dBm, 2.4GHz, 1.0kHz,
 RF_FILTER_LOW_PASS, 50.0kHz);
RF.SetDigitizer (MyMsrPins, 20.0MHz, 8192, 10kHz,
    RF_HIGH_PRECISION, 3, RF_AVERAGE_POWER, 1, false);
RF.Prepare();
RF.StartMeasure (MyMsrPins);
FloatM2D MyFreqData, MySimFreqData;
RF.ReadFrequencyDomain (MyMsrPins, RF_FFT, RF_DATA_CALIBRATED,
    MyFreqData, MySimFreqData);
      @endcode

      @par See Also

      - SetMeasureUser() - Sets the parameters for a wideband measurement
      - StartMeasure() - Causes data to be acquired.
      */
      static void ReadFrequencyDomain (const PinM& Pin, const RFFrequencyDomainModeS& Mode, const RFDataModeS& DataMode, FloatM1D& Data, const FloatM1D& SimData);

      /** See @ref ReadFrequencyDomain() */
      static void ReadFrequencyDomain (const PinML& Pins, const RFFrequencyDomainModeS& Mode, const RFDataModeS& DataMode, FloatM2D& Data, const FloatM2D& SimData);
      /**
      @par Synopsis

      - RF.StartMeasure (Pins);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
      @endtable

      @par Description

      Starts the acquisition of data.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ Pin group consisting of RF pins. }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup. Only valid after any SetMeasure statement.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      @par Examples

      @code
RF.DefineSetup ("MySetup", MyMsrPins, RF_MEASURE);
RF.ResolveSetup("MySetup");
// . . .
RF.SelectSetup ("MySetup");
RF.SetMeasure (MyMsrPins, RF_SCALAR, -10.0dBm, 2.4GHz, 10kHz);
RF.Prepare();
RF.StartMeasure (MyMsrPins);
      @endcode

      @par See Also

      - ReadTimeDomain() - Returns the acquired time domain data
      */
      static void StartMeasure (const PinML& Pins);
      /**
      @par Synopsis

      - Timeout = RF.Wait (Pins);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF measure port pins }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @header{ Return }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ BoolM1D }
           @cell{ O }
           @cell{ Timeout }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
      @endtable

      @par Description

      Waits for the last measure on the given measure port pins to
      complete. The read statements use this routine prior to extracting
      results for convenience. However, if the user would like to
      quickly identify if a timeout has occurred without processing the
      measurement results, this statements provides that.

      Use @ref SetTimeout() to adjust the default timeout if necessary.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ Pin group consisting of RF measure port pins. }
        @endrow
        @startrow
           @cell{ Return }
           @cell{ Multi-site array with a timeout status value for each pin. True indicates that a timeout has occurred. }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

      @par Examples

      @code
RF.DefineSetup ("MySetup", MyMsrPins, RF_MEASURE);
RF.ResolveSetup("MySetup");
// . . .
RF.SelectSetup ("MySetup");
RF.SetMeasure (MyMsrPins, RF_SCALAR, -10.0dBm, 2.4GHz, 10kHz);
RF.Prepare();
RF.StartMeasure (MyMsrPins);
if (RF.Wait(MyMsrPins).AnyEqual(true))
 printf("Timeout");
      @endcode

      @par See Also

      - SetTimeout() - Sets the timeout.
      */
      static BoolM Wait (const PinM& Pin);

      /** See @ref Wait() */
      static BoolM1D Wait (const PinML& Pins);

      /**
      @par Synopsis

      - RF.SetTimeout (Timeout);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ FloatS Timeout }
           @cell{ I }
           @cell{ Timeout }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
      @endtable

      @par Description

      Sets the measurement timeout. This timeout value will be considered
      in statements where the driver needs to wait for the response
      of the instrument (e.g. waiting for a measurement to complete).

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Timeout }
           @cell{ A positive timeout value in seconds. Passing a zero
                  will disable the timeout\, which will result in
                  an endless loop if the instrument does not respond
                  for some reason (e.g. trigger is not received\,
                  faulty hardware). }
        @endrow
      @endtable

      @par Errors

      - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to
      set a parameter to a value that is not valid for the specified pins.

      @par Examples

      @code
RF.SetTimeout (0.5s);
      @endcode

      @par See Also

      - GetTimeout() - Retrieves the timeout.
      */
      static void SetTimeout (const FloatS& Timeout);
      /** @} */
      /** @addtogroup RF_MEAS_GET
        @{
        */
      /**
      @par Synopsis

      - Timeout = RF.GetTimeout ();

      @starttable
        @startrow
           @header{ Return }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ FloatS }
           @cell{ O }
           @cell{ Timeout }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
      @endtable

      @par Description

      Returns the measurement timeout. This timeout value will be considered
      in statements where the driver needs to wait for the response
      of the instrument (e.g. waiting for a measurement to complete).

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Return }
           @cell{ A positive timeout value in seconds. A zero indicates
                  that the timeout is disabled\, which will result
                  in an endless loop if the instrument does not respond
                  for some reason (e.g. trigger not received\, faulty hardware). }
        @endrow
      @endtable

      @par Errors

      None.

      @par Examples

      @code
FloatS timeout = RF.GetTimeout();
      @endcode

      @par See Also
      - SetTimeout()

      */
      static FloatS GetTimeout ();
      /** @} */
      /** @addtogroup RF_MEAS
        @{
        */
      /**
      @par Synopsis

      - RF.SetInvalidMeasureValue (Pins, Value);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ FloatM1D Value }
           @cell{ I }
           @cell{ Invalid measure value }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
      @endtable

      @par Description

      Defines a value to be passed back when reading results in the
      case of a timeout. It accepts up to a multi-site array of values,
      which allows each pin and site to return a different value.
      The default value is #UTL_FAIL_VALUE.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ A pin group consisting of RF pins. }
        @endrow
        @startrow
           @cell{ Value }
           @cell{ An invalid result value indicating a timeout in a measurement. }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

      @par Examples

      @code
RF.SetInvalidMeasureValue (MyMsrPins, -9999);
      @endcode

      @par See Also

      - GetInvalidMeasureValue() - Returns the value that is
      to be passed back when reading results in the case of a timeout.
      */
      static void SetInvalidMeasureValue (const PinML& Pins, const FloatM& Value);

      /** See @ref SetInvalidMeasureValue() */
      static void SetInvalidMeasureValue (const PinML& Pins, const FloatM1D& Value);
      /** @} */
      /** @addtogroup RF_MEAS_GET
        @{
        */
      /**
      @par Synopsis

      - Value = RF.GetInvalidMeasureValue (Pins);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @header{ Return }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ FloatM1D }
           @cell{ O }
           @cell{ Invalid measure value }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
      @endtable

      @par Description

      Returns the value that is to be passed back when reading results in the case of a timeout.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ A pin group consisting of RF pins. }
        @endrow
        @startrow
           @cell{ Return }
           @cell{ An invalid result value indicating a timeout in a measurement. }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

      @par Examples

      @code
FloatM1D Value = RF.GetInvalidMeasureValue (MyMsrPins);
      @endcode

      @par See Also

      - SetInvalidMeasureValue() - Sets the invalid measure value.
      */
      static FloatM GetInvalidMeasureValue (const PinM& Pin);

      /** See @ref GetInvalidMeasureValue() */
      static FloatM1D GetInvalidMeasureValue (const PinML& Pins);
      /** @} */
      /** @addtogroup RF_MEAS
        @{
        */
      /**
      @par Synopsis

      - RF.SetMeasureLOFrequency (Pins, Frequency, Offset);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ FloatM Frequency }
           @cell{ I }
           @cell{ LO Frequency in Hz }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ FloatM1D Offset }
           @cell{ I }
           @cell{ Frequency offset in Hz }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
      @endtable

      @par Description

      Sets the local oscillator frequency in Hz for the given pins. The
      Offset option allows the auxiliary generator to be programmed to a
      frequency offset from the programmed Frequency, instead of
      specifying an absolute value.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ A pin group consisting of RF pins }
        @endrow
        @startrow
           @cell{ Frequency }
           @cell{ The local oscillator frequency in Hz }
        @endrow
        @startrow
           @cell{ Offset }
           @cell{ Frequency offset from the programmed Frequency\, in Hz }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      @par Examples

      @code
RF.SetMeasureLOFrequency (MyMsrPins, LOFrequency, UTL_VOID);
      @endcode

      @par See Also

      - GetMeasureLOFrequency() - Gets the local oscillator frequency
      */
      static void SetMeasureLOFrequency (const PinML& Pins, const FloatM& Frequency, const FloatM& Offset);
      /** See @ref SetMeasureLOFrequency() */
      static void SetMeasureLOFrequency (const PinML& Pins, const FloatM1D& Frequency, const FloatM1D& Offset);
      /** @} */
      /** @addtogroup RF_MEAS_GET
        @{
        */
      /**
      @par Synopsis

      - LOFrequency = RF.GetMeasureLOFrequency (Pins);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @header{ Return }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ FloatM1D }
           @cell{ O }
           @cell{ LO setting in Hz }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
      @endtable

      @par Description

      Returns the local oscillator frequency in Hz for the given pins.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ A pin group consisting of RF pins }
        @endrow
        @startrow
           @cell{ Return }
           @cell{ The local oscillator frequency the user specified in Hz }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      @par Examples

      @code
FloatM1D MsrLOFrequency = RF.GetMeasureLOFrequency (MyMsrPins);
      @endcode

      @par See Also

      - SetMeasureLOFrequency() - Sets the local oscillator frequency
      */
      static FloatM GetMeasureLOFrequency (const PinM& Pin);

      /** See @ref GetMeasureLOFrequency() */
      static FloatM1D GetMeasureLOFrequency (const PinML& Pins);
      /**
      @par Synopsis

      - IFFrequency = RF.GetMeasureIFFrequency (Pins);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @header{ Return }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ FloatM1D }
           @cell{ O }
           @cell{ IF frequency in Hz }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
      @endtable

      @par Description

      Returns the measure intermodulation frequency for the given pins.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ A pin group consisting of RF pins }
        @endrow
        @startrow
           @cell{ Return }
           @cell{ The IF frequency the user specified in Hz }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      @par Examples

      @code
FloatM1D MsrIFFrequency = RF.GetMeasureIFFrequency (MyMsrPins);
      @endcode

      @par See Also

      - SetMeasureLOFrequency() - Sets the local oscillator frequency
      */
      static FloatM GetMeasureIFFrequency (const PinM& Pin);

      /** See @ref GetMeasureIFFrequency() */
      static FloatM1D GetMeasureIFFrequency (const PinML& Pins);
      /** @} */
      /** @addtogroup RF_MEAS
        @{
        */
      /**
      @par Synopsis

      - RF.SetMeasureLevelOffset (Pins, LevelOffset);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ FloatM1D LevelOffset }
           @cell{ I }
           @cell{ Power level offset in dB }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
      @endtable

      @par Description

      Sets power level offsets that will be added to measured power
      levels to compensate for variations in load boards. If this
      function is not called, the measure level offsets default to zero.
      
      @note DragonRF will treat the value as a positive value, RF16 will treat the value as a negative value which would result in the incorrect
      level being applied unless the sign is switched.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ A pin group consisting of RF pins }
        @endrow
        @startrow
           @cell{ LevelOffset }
           @cell{ The power level offset the user wants to add to future measurements }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to
      set a parameter to a value that is outside of the range for the specified pins.

      @par Examples

      @code
FloatS MeasOffset; 
 
 if(SYS.InventoryUnitPresent("rf16"))
 { 
 MeasOffset = -3.0; 
 } else { 
 MeasOffset = 3.0; 
 } 
RF.SetMeasureLevelOffset (msrPin, MeasOffset); 

      @endcode

      @par See Also

      - GetMeasureLevelOffset() - Gets the measure power level offset settings.
      */
      static void SetMeasureLevelOffset (const PinML& Pins, const FloatM& Level);

      /** See @ref SetMeasureLevelOffset() */
      static void SetMeasureLevelOffset (const PinML& Pins, const FloatM1D& Level);
      /** @} */
      /** @addtogroup RF_MEAS_GET
        @{
        */
      /**
      @par Synopsis

      - SourceLevelOffset = RF.GetMeasureLevelOffset (Pins);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @header{ Return }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ FloatM1D }
           @cell{ O }
           @cell{ Power level offsets in dB }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
      @endtable

      @par Description

      Returns the measure power level offset of the given pins.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ A pin group consisting of RF pins }
        @endrow
        @startrow
           @cell{ Return }
           @cell{ The power level the user specified in dBm }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      @par Examples

      @code
FloatM1D LevelOffset = RF.GetMeasureLevelOffset (MyMsrPins);
      @endcode

      @par See Also

      - SetMeasureLevelOffset() - Sets the power level offset added to measure levels.
      */
      static FloatM GetMeasureLevelOffset (const PinM& Pin);

      /** See @ref GetMeasureLevelOffset() */
      static FloatM1D GetMeasureLevelOffset (const PinML& Pins);
      /** @} */
      /** @addtogroup RF_MEAS
        @{
        */
      /**
      @par Synopsis

      - RF.SetMeasureGain (Pins, RFGain, IFGain);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @emptycell
           @cell{ X }
           @cell{ X }
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ FloatM1D RFGain }
           @cell{ I }
           @cell{ Requested RF gain level }
           @emptycell
           @cell{ X }
           @cell{ X }
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ FloatM1D IFGain }
           @cell{ I }
           @cell{ Requested IF gain level }
           @emptycell
           @cell{ X }
           @cell{ X }
           @emptycell
           @emptycell
           @emptycell
        @endrow
      @endtable

      @par Description

      Allows the user to directly set the RF gain and IF gain for the
      measurement path. Typically the user will specify the MaxLevel
      parameter and allow the system to select the proper RF gain
      and IF gain. This function is provided for the special cases
      where the user wants to override the system setting.

      @note
      Care must be taken, when programming the RF gain and the IF gain directly, to avoid over-ranging the digitizer.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ Pin group consisting of RF16 pins }
        @endrow
        @startrow
           @cell{ RFGain }
           @cell{ Gain level requested for the RF path }
        @endrow
        @startrow
           @cell{ IFGain }
           @cell{ Gain level requested for the IF path }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

      - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to
      set a parameter to a value that is outside of the range for the specified pins.

      @par Examples

      @code
RF.DefineSetup ("MySetup", MyMsrPins, RF_MEASURE);
RF.ResolveSetup("MySetup");
// . . .
RF.SelectSetup ("MySetup");
RF.SetMeasureGain (MyMsrPins, 12.0dB, 18.0dB);
      @endcode

      @par See Also

      - SetMeasure() - Sets the parameters for a narrowband measurement
      */
      static void SetMeasureGain (const PinML& Pins, const FloatM& RFGain, const FloatM& IFGain);

      /** See @ref SetMeasureGain() */
      static void SetMeasureGain (const PinML& Pins, const FloatM1D& RFGain, const FloatM1D& IFGain);
      /** @} */
      /** @addtogroup RF_MEAS_GET
        @{
        */
      /**
      @par Synopsis

      - RFGain = RF.GetMeasureRFGain (Pins);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @header{ Return }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ FloatM1D }
           @cell{ O }
           @cell{ RF gain }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
      @endtable

      @par Description

      Returns the measure RF path total gain for the given pins.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ Pin group consisting of RF pins }
        @endrow
        @startrow
           @cell{ Return }
           @cell{ RF gain in dB }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      @par Examples

      @code
FloatM1D MyRFGain = RF.GetMeasureRFGain (MyMsrPins);
      @endcode

      @par See Also

      - SetMeasureGain() - Sets the gain of the measure path.
      */
      static FloatM GetMeasureRFGain (const PinM& Pin);

      /** See @ref GetMeasureRFGain() */
      static FloatM1D GetMeasureRFGain (const PinML& Pins);
      /**
      @par Synopsis

      - IFGain = RF.GetMeasureIFGain (Pins);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @header{ Return }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ FloatM1D }
           @cell{ O }
           @cell{ IF gain }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
      @endtable

      @par Description

      Returns the measure IF path total gain for the given pin.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ Pin group consisting of RF pins }
        @endrow
        @startrow
           @cell{ Return }
           @cell{ IF gain in dB }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      @par Examples

      @code
FloatM1D MyIFGain = RF.GetMeasureIFGain (MyMsrPins);
      @endcode

      @par See Also

      - SetMeasureGain() - Sets the gain of the measure path.
      */
      static FloatM GetMeasureIFGain (const PinM& Pin);

      /** See @ref GetMeasureIFGain() */
      static FloatM1D GetMeasureIFGain (const PinML& Pins);
      /**
      @par Synopsis

      - BinNumber = RF.GetMeasureBin (Pins);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @header{ Return }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ UnsignedM1D }
           @cell{ O }
           @cell{ FFT bin }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
      @endtable

      @par Description

      Returns the FFT spectral bin number for the given pins.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ A pin group consisting of RF pins }
        @endrow
        @startrow
           @cell{ Return }
           @cell{ The spectral bin number }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      @par Examples

      @code
UnsignedM1D Bin = RF.GetMeasureBin (MyMsrPins);
      @endcode

      @par See Also

      - SetMeasure() - Sets the parameters for a narrowband measurement
      - SetMeasureUser() - Sets the parameters for a wideband measurement
      */
      static UnsignedM GetMeasureBin (const PinM& Pin);

      /** See @ref GetMeasureBin() */
      static UnsignedM1D GetMeasureBin (const PinML& Pins);
      /** @} */
      /** @addtogroup RF_MEAS
        @{
        */

      /**
      @par Synopsis

      - RF.ReadDigitizerOverrangeFlag(Pins, OverRangeFlag, SimData);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ BoolM1D OverRangeFlag }
           @cell{ O }
           @cell{ Overrange status }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ BoolM1D SimData }
           @cell{ I }
           @cell{ Simulated data }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
      @endtable

      @par Description

      Returns whether or not the last measurement resulted in an
      overrange error for the given pins.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ A pin group consisting of RF pins }
        @endrow
        @startrow
           @cell{ OverRangeFlag }
           @cell{ True if the measurement overranged\, false if it was OK }
        @endrow
        @startrow
           @cell{ SimData }
           @cell{ A simulated value. In simulator mode this value is
                  returned back as a measurement result if it's not
                  overridden by an active simulator database. If #UTL_VOID
                  is passed\, the instrument drivers will be called
                  to produce a simulated result (typically false). }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      @par Examples

      @code
      RF.ReadDigitizerOverrangeFlag(MyMsrPins, OverRangeFlag, SimData);
      @endcode

      @par See Also

      - SetMeasure() - Sets the parameters for a narrowband measurement
      - SetMeasureUser() - Sets the parameters for a wideband measurement
      */
      static void ReadDigitizerOverrangeFlag(const PinM& Pin, BoolM& OverRangeFlag, const BoolM& SimData = UTL_VOID);
      /** See @ref ReadDigitizerOverrangeFlag() */
      static void ReadDigitizerOverrangeFlag(const PinML& Pins, BoolM1D& OverRangeFlag, const BoolM1D& SimData = UTL_VOID);

      /**
      @par Synopsis

      - RF.ReadDigitizerTriggerSkew(Pins, SkewData, SimData)

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @emptycell
           @emptycell
           @cell{ X }
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ UnsignedM1D SkewData }
           @cell{ O }
           @cell{ Skew values }
           @emptycell
           @emptycell
           @cell{ X }
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ UnsignedM1D SimData }
           @cell{ I }
           @cell{ Simulated data }
           @emptycell
           @emptycell
           @cell{ X }
           @emptycell
           @emptycell
           @emptycell
        @endrow
      @endtable

      @par Description

      When the Nighthawk digitizers trigger, there are limitations to
      the permissible channel-to-channel skew. All channels on one
      Nighthawk instrument must trigger within 250 clock cycles. This
      API reads back the clock cycles from when the triggering
      occurred. The first channel to trigger returns zero, the others
      return a value for the cycle after that on which they triggered.
      Data are captured for a channel even if the trigger does not
      occur, so this is a check that the captured data are valid.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ A pin group consisting of RF pins }
        @endrow
        @startrow
           @cell{ SkewData }
           @cell{ Values in clock cycles indicating when triggering occurred. }
        @endrow
        @startrow
           @cell{ SimData }
           @cell{ A simulated value. In simulator mode this value is
                  returned back as a measurement result if it's not
                  overridden by an active simulator database. If #UTL_VOID
                  is passed\, the instrument drivers will be called
                  to produce a simulated result (typically zero). }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      @par Examples

      @code
      RF.ReadDigitizerTriggerSkew(MyMsrPins, SkewArray, UTL_VOID);
      @endcode

      @par See Also

      - SetEnvelopeTriggerLevel() - Sets the trigger level for the envelope detector
      - ConnectTrigger() - Connects the trigger
      */
      static void ReadDigitizerTriggerSkew(const PinM& Pin, UnsignedM& SkewData, const UnsignedM& SimData = UTL_VOID);
      /** See @ref ReadDigitizerTriggerSkew() */
      static void ReadDigitizerTriggerSkew(const PinML& Pins, UnsignedM1D& SkewData, const UnsignedM1D& SimData = UTL_VOID);
      /** @} */

      /** @addtogroup RF_MISC
        @{
        */
      // miscellaneous
      /**
      @par Synopsis

      - RF.Initialize (initialize);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ @ref RFInitializeS initialize}
           @cell{ I }
           @stackcell2{ #RF_INITIALIZE_FULL (default), #RF_INITIALIZE_PARTIAL }
           @stackcell2{ X,X }
           @stackcell2{ X,* }
           @stackcell2{ X,* }
           @stackcell2{ X,X }
           @stackcell2{ X,X }
           @stackcell2{ X,X }
        @endrow
      @endtable * - Not supported, but no fault is set.

      @note
      Instrument initialization may use hardware reset commands that
      effect the whole board. They may act on the specified pins only or
      the whole board. Initialize() is not intended for use in
      production programs. Initialize() statements are intended to help
      debug issues when an instrument is not responding as
      expected.                  

      @par Description

      Initializes the RF Subsystem as follows:

      -# All signal generators are disconnected.
      -# The source and measure attenuation modes will be set to #RF_PATH_NORMAL.
      -# Source and measure level offsets will be set to zero.
      -# All ports are put into the isolation state
      -# All attenuators are set to maximum attenuation
      -# All gains are set to minimum gain
      -# All noise sources are turned off
      -# All ports are set to #RF_SCALAR path
      -# The invalid measure value is set to #UTL_FAIL_VALUE
      -# The measurement timeout will be set to 1s.
      -# Quiet mode is disabled.
      -# Probe hardware modules if #RF_INITIALIZE_FULL on DragonRF. This 
         checks communications with each brick.
      -# Read DSA calfactors if #RF_INITIALIZE_FULL on DragonRF.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ initialize }
           @cell{ #RF_INITIALIZE_FULL (default) or #RF_INITIALIZE_PARTIAL }
        @endrow
      @endtable

      @par Errors

      None.

      @par Examples

      @code
RF.Initialize ();
      @endcode

      */
      static void Initialize (const RFInitializeS initialize = RF_INITIALIZE_FULL);
      /**
      @par Synopsis

      - RF.Terminate (Pins)

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
      @endtable

      @par Description

      Disconnects the given pins regardless of whether they were most
      recently used for source or measure to ensure that the device
      is looking in to a good 50 Ohm load. It also disconnects the noise source if applicable.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ Pin group consisting of RF pins. }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

      @par Examples

      @code
RF.Terminate (MyMsrPins);
      @endcode

      @par See Also

      - SetSource() - Sets up signal generators and establish connections.
      */
      static void Terminate (const PinML& Pins);
      /** @} */
      /** @addtogroup RF_MEAS
        @{
        */
      /**
      @par Synopsis

      - RF.Prepare ();

      @starttable
        @startrow
           @header{ }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ Supported: }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
      @endtable

      @par Description

      Prepares any previously defined AWG and/or DIG waveforms. It
      will setup AWG and DIG hardware resolving any clock conflicts where applicable.
      
      This statement should be used after every SetMeasure(), SetDigitizer(),
      or SelectWaveform() statement.
      
      SetAWGCommonModeOffset() and SetAWGGain() accepts user gain and DC offset values, and 
      programs the modulation AWG with the user provided values. 
      
      These APIs may be used to override the calibrated fullscale gain and DC offset values for the modulated RF source. 
      
      @note The Prepare() API sets the modulation AWG gain and DC offset to calibrated values based on the RF Carrier frequency.
      Therefore, SetAWGCommonModeOffset() and SetAWGGain() must be called after the Prepare() to override the calibrated values.
      
      @par  
      
      @note When using modulation mode with one RF port sourcing two sites, it
      is recommended that you add the line 'SitesContext cxt(LOADED_SITES_TYPE);'
      before the Prepare() statement. This addresses the situation when NOT 
      using Split Mode.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ None }
           @emptycell
        @endrow
      @endtable

      @par Errors

      None.

      @par Examples

      @code
RF.DefineSetup ("MySetup", MySrcPins, RF_SOURCE_MOD);
RF.DefineSetup ("MySetup", MyMsrPins, RF_MEASURE);
RF.ResolveSetup("MySetup");
RF.DefineWaveform ("MyWave", MySrcPins, 150MHz, 
 100kHz, RF_MODULATION_I_Q, RF_TONE_BOTH);
FloatM1D IWaveData, QWaveData; // 1 set of data per site (for I and Q)
RF.LoadWaveform ("MyWave", IWaveData, QWaveData);
// . . .
RF.SelectSetup("MySetup");
RF.SetSource (MySrcPins, -10.0dBm, 2.4GHz);
RF.SelectWaveform("MyWave", MySrcPins, RF_MODULATION_I_Q, RF_TONE_BOTH);
RF.SetMeasure (MyMsrPins, RF_SCALAR, -10.0dBm, 2.4GHz, 10.0kHz);
RF.Prepare ();
      @endcode

      @par See Also

      - SelectWaveform() - Defines a waveform for modulation.
      - SetMeasure() - Sets the parameters for a narrowband measurement
      - SetDigitizer() - Setups the digitizer for measure.
      - SetAWGGain() - Sets the AWG analog or digital gain. 
      - SetAWGCommonModeOffset() - Sets the AWG common mode offset.
      */
      static void Prepare ();
      /** @} */
      /** @addtogroup RF_MISC
        @{
        */
      /**
      @par Synopsis

      - RF.SetPathMode (Pins, Mode);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ @ref RFPathModeM1D Mode }
           @cell{ I }
           @stackcell2{ #RF_PATH_LOCKED, #RF_PATH_NORMAL (default) }
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
        @endrow
      @endtable

      @par Description

      Sets the source or measure path to remain locked, or be allowed
      to change. If the path mode is set to normal (the default),
      paths are selected based on level and frequency. If the path
      mode is set to locked, the entire path do not change from their last setting.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ Pin group consisting of RF pins.. }
        @endrow
        @startrow
           @cell{ Mode }
           @cell{ Mode used for path:
                  - #RF_PATH_LOCKED
                  - #RF_PATH_NORMAL }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      - #ERR_INVALID_PARAMETER - An attempt is made to set
      a parameter to a value that is not valid for the specified pins.

      @par Examples

      @code
RF.DefineSetup ("MySetup", MySrcPins, RF_SOURCE_CW);
RF.ResolveSetup("MySetup");
// . . .
RF.SelectSetup("MySetup");
RF.SetSource (MySrcPins, -10.0dBm, 2.4GHz);
RF.SetPathMode (MySrcPins, RF_PATH_LOCKED);
      @endcode

      @par See Also

      - GetPathMode() - Returns the path mode.
      */
      static void SetPathMode (const PinML& Pins, const RFPathModeS& Mode);
      /**
      @par Synopsis

      - RF.SetQuietMode (Mode);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ BoolS Mode }
           @cell{ I }
           @cell{ True for quiet mode\, false for not. }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
      @endtable

      @par Description

      Sets whether the RF system should be in quiet mode. When the
      RF is in the quiet mode, the 33MHz data clocks to the RF Bricks
      are turned off when not in use. The clocks will then be turned
      on to talk to the bricks and then turned off again. This mode
      should only be used if the measurement requires it, since it
      takes time to turn the clocks off and on. By default, this mode
      is turned off (i.e., false).

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Mode }
           @cell{ True for quiet mode\, false for not. }
        @endrow
      @endtable

      @par Errors

      None.

      @par Examples

      @code
RF.SetQuietMode (true);
      @endcode

      @par See Also

      - GetQuietMode() - Returns whether the system is in quiet mode.
      */
      static void SetQuietMode (const BoolS& QuietMode);
      /** @} */
      /** @addtogroup RF_TRIGGER
      @{

		@par RF Triggers
                
      For performing triggered RF measurements, the trigger set-up should be
      as follows:
        -# @ref UTL_RF::ConnectTrigger() "RF.ConnectTrigger()".
        -# @ref UTL_RF::Prepare() "RF.Prepare()" - set up the instruments.
        -# Connect the other instruments to the SyncRef, for example, @ref UTL_DIGITAL::ConnectSyncRefTrigger() "DIGITAL.ConnectSyncRefTrigger()"
           or @ref UTL_SYSTEM::ConnectSyncRef() "SYS.ConnectSyncRef()".
        -# @ref UTL_RF::StartMeasure() "RF.StartMeasure()" - start the source and start the measurement.
        -# Issue the trigger (one way is by using @ref UTL_SYSTEM::GenerateTrigger() "SYS.GenerateTrigger()").
                
                
        @par Trigger Precautions

        Never provide more triggers than are expected by the instrument. For
        example, the instrument is expecting only a single trigger event
        when a START, STOP, or GATE trigger is selected.  Multiple trigger
        events are expected when a STEP or NEXT trigger is selected.
        Providing unexpected triggers or violating the trigger bus timing
        may cause the instruments to not function properly.

        Note also that cage-to-cage delays may apply depending on the tester
        architecture.

        In the case of a pattern trigger, the trigger event may be
        recognized at a later time depending on when the following sync
        clock cycle occurs and the rate of that clock (A0). The sync clock
        can be synchronized with T0 using the I microinstruction.

        An armed instrument can see false trigger events during trigger
        disconnect or initialization statements, which may then start an
        unintended measurement; until the unintended measurement is
        complete, the instrument may not be responsive to following setup
        commands of the test, effectively getting out of sync with its
        driver.
      */
      /**
      @par Synopsis

      <table border="0">
      <tr><td>- RF.ConnectTrigger</td><td> (Pins, </td><td>TriggerType,</td><td>SyncRef, </td><td> TriggerEvent, </td><td></td><td>Tone);</td></tr>
      <tr><td>- RF.ConnectTrigger</td><td> (Pins, </td><td>TriggerType,</td><td>SyncRef, </td><td> </td><td>ModulationMode, </td><td>Tone);</td></tr>
      <tr><td>- RF.ConnectTrigger</td><td> (Pins, </td><td>TriggerType,</td><td>SyncRef, </td><td> TriggerEvent, </td><td>ModulationMode, </td><td>Tone);</td></tr>
      <tr><td>- RF.ConnectTrigger</td><td> (Pins, </td><td>TriggerType,</td><td>SyncRef, </td><td> TriggerEvent=DSP_TRIGGER_RISING);</td><td></td><td></td></tr>
      <tr><td>- RF.ConnectTrigger</td><td> (Pins, </td><td>TriggerType,</td><td></td><td> TriggerEvent=DSP_TRIGGER_RISING);</td><td></td><td></td></tr>
      </table><br>

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ Pins }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ @ref DSPTriggerTypeS TriggerType }
           @cell{ I }
           @stackcell10{ #DSP_TRIGGER_START, #DSP_TRIGGER_STEP, 
                         #DSP_TRIGGER_STOP, #DSP_TRIGGER_NEXT, 
                         #DSP_TRIGGER_MARKER_1, 
                         #DSP_TRIGGER_MARKER_2, #DSP_TRIGGER_LOOP,
                         #DSP_TRIGGER_ENVELOPE_DETECTOR, #DSP_TRIGGER_START_TOGETHER,
                         #DSP_TRIGGER_AWG_START}
           @stackcell10{ X,X,X,X,X,X, ,X, , }
           @stackcell10{ X,X,X,X,X,X, , , , }
           @stackcell10{ X, , , , , , ,X,X,X}
           @stackcell10{ X,X,X,X,X,X, , , , }
           @stackcell10{ X,X,X,X,X,X, ,X, , }
           @stackcell10{ X, , , , , , , , , }
        @endrow
        @startrow
           @cell{ StringS SyncRef }
           @cell{ I }
           @cell{ Defined SyncRef name }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ @ref DSPTriggerEventS TriggerEvent }
           @cell{ I }
           @stackcell2{ #DSP_TRIGGER_RISING, #DSP_TRIGGER_FALLING }
           @stackcell2{ X, }
           @stackcell2{ X, }
           @stackcell2{ X,X}
           @stackcell2{ X, }
           @stackcell2{ X, }
           @stackcell2{ X, }
        @endrow
        @startrow
           @cell{ @ref RFModulationModeS ModulationMode }
           @cell{ I }
           @stackcell3{ #RF_MODULATION_I, #RF_MODULATION_Q, #RF_MODULATION_I_Q }
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @emptycell
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
        @endrow
        @startrow
           @cell{ @ref RFToneS Tone }
           @cell{ I }
           @stackcell3{ #RF_TONE_1, #RF_TONE_2, #RF_TONE_BOTH}
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
           @emptycell
           @stackcell3{ X, , }
           @stackcell3{ X,X,X}
           @stackcell3{ X,X,X}
        @endrow
      @endtable

      @par Description

      This connects a trigger of specified type, using
      the SyncBus as the trigger source, for all pins specified.
      @newline
      By default, no triggering is done and start is immediate (i.e.
      an instrument will immediately capture data (or start a waveform)
      on the call to Start). When a trigger is defined, it can be
      a start trigger which causes the Start() command to wait until
      a pulse arrives on the SyncBus line associated with the start
      trigger, or a step trigger which will receive samples synchronized
      to a step trigger pulse.@newline
      The #DSP_TRIGGER_ENVELOPE_DETECTOR can be used with any RF system which supports the DIGHB
      Hummingbird digitizer.@newline
      @note To specify a source trigger, the ModulationMode and Tone must be specified.
      If these are not specified, a measure trigger is assumed.

      For Nighthawk, the signature without the SyncRef is used to connect
      the digitizer trigger. Also see ConnectDUTTrigger().

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ RF resource pins }
        @endrow
        @startrow
           @cell{TriggerType }
           @cell{ One of #DSP_TRIGGER_TYPE.
                  
                  For the WDSP the only valid #DSP_TRIGGER_TYPE are #DSP_TRIGGER_START and #DSP_TRIGGER_ENVELOPE_DETECTOR.
                  For RF Systems using DIGHB, it is legal to use type #DSP_TRIGGER_ENVELOPE_DETECTOR.  }
        @endrow
        @startrow
           @cell{ SyncRef }
           @cell{ Defined SyncRef name }
        @endrow
        @startrow
           @cell{ TriggerEvent }
           @cell{ #DSP_TRIGGER_RISING. For Nighthawk, #DSP_TRIGGER_FALLING 
               is also legal when used with type #DSP_TRIGGER_ENVELOPE_DETECTOR.
               
               For WDSP the only valid #DSP_TRIGGER_EVENT is  #DSP_TRIGGER_RISING.}
        @endrow
        @startrow
           @cell{ ModulationMode }
           @cell{ Modulation mode (source pin only):
                  - #RF_MODULATION_I - apply only to I waveforms.
                  - #RF_MODULATION_Q - apply only to Q waveforms. 
                  - #RF_MODULATION_I_Q - apply to both I and Q waveforms}
        @endrow
        @startrow
           @cell{ Tone }
           @cell{ Optional tone selection (source pin only):
                  - #RF_TONE_1 - single tone or 1<sup>st</sup> tone when multi-tone (default).
                  - #RF_TONE_2 - 2<sup>nd</sup> tone when multi-tone.
                  - #RF_TONE_BOTH - dual tone mode }
        @endrow
      @endtable

      @par Context
      Pins have to be part of the current setup.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

      @par Examples

      @code
RF.ConnectTrigger(MySrcPins, "MySyncRef", DSP_TRIGGER_START);
      @endcode

      @par See Also
      - DisconnectTrigger() - Disconnect from the SyncRef trigger.
      */
      static void ConnectTrigger (const PinML& Pins, const DSPTriggerTypeS& TriggerType, const StringS& SyncRef, const DSPTriggerEventS& TriggerEvent, const RFToneS& Tone);
      /** See @ref ConnectTrigger() */		                                         
      static void ConnectTrigger (const PinML& Pins, const DSPTriggerTypeS& TriggerType, const StringS& SyncRef, const RFModulationModeS& ModulationMode, const RFToneS& Tone);
      /** See @ref ConnectTrigger() */		                                         
      static void ConnectTrigger (const PinML& Pins, const DSPTriggerTypeS& TriggerType, const StringS& SyncRef, const DSPTriggerEventS& TriggerEvent, const RFModulationModeS& ModulationMode, const RFToneS& Tone);
      /** See @ref ConnectTrigger() */		                                         
      static void ConnectTrigger (const PinML& Pins, const DSPTriggerTypeS& TriggerType, const StringS& SyncRef, const DSPTriggerEventS& TriggerEvent = DSP_TRIGGER_RISING);
      /** See @ref ConnectTrigger() */		                                         
      static void ConnectTrigger (const PinML& Pins, const DSPTriggerTypeS& TriggerType, const DSPTriggerEventS& TriggerEvent = DSP_TRIGGER_RISING);
      /**
      @par Synopsis
      - RF.ConnectDUTTrigger (Pins, TriggerType, TriggerEvent = DSP_TRIGGER_RISING);
      - RF.ConnectDUTTrigger (Pins, TriggerType, TriggerEvent, TriggerEvent, ModulationMode, Tone);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ Pins }
           @emptycell
           @emptycell
           @cell{ X }
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ @ref DSPTriggerTypeS TriggerType }
           @cell{ I }
           @stackcell10{ #DSP_TRIGGER_START, #DSP_TRIGGER_STEP, #DSP_TRIGGER_STOP, #DSP_TRIGGER_NEXT , #DSP_TRIGGER_MARKER_1, #DSP_TRIGGER_MARKER_2, #DSP_TRIGGER_LOOP, #DSP_TRIGGER_ENVELOPE_DETECTOR, #DSP_TRIGGER_START_TOGETHER, #DSP_TRIGGER_AWG_START }
           @emptycell
           @emptycell
           @stackcell10{ X, , , , , , ,X,X,X}
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ @ref DSPTriggerEventS TriggerEvent }
           @cell{ I }
           @stackcell5{ #DSP_TRIGGER_HIGH, #DSP_TRIGGER_LOW, #DSP_TRIGGER_RISING, #DSP_TRIGGER_FALLING, #DSP_TRIGGER_ANY_EDGE }
           @emptycell
           @emptycell
           @stackcell5{ , ,X,X, }
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ @ref RFModulationModeS ModulationMode }
           @cell{ I }
           @stackcell3{ #RF_MODULATION_I, #RF_MODULATION_Q, #RF_MODULATION_I_Q }
           @emptycell
           @emptycell
           @stackcell3{ X,X,X }
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ @ref RFToneS Tone }
           @cell{ I }
           @stackcell3{ #RF_TONE_1, #RF_TONE_2, #RF_TONE_BOTH }
           @emptycell
           @emptycell
           @stackcell3{ X,X,X }
           @emptycell
           @emptycell
           @emptycell
        @endrow  
      @endtable

      @par Description

      This connects a trigger of specified type on Nighthawk RF,  for
      all pins specified. The Nighthawk does not support SyncRefs. The
      DUT trigger sources are input signals from the DUT board to  the
      Nighthawk. There is a trigger input per digitizer channel, and one
      for the Nighthawk AWG.

      @note
      To specify a source trigger, the ModulationMode and Tone must be specified.
      If these are not specified, a measure trigger is assumed.

      By default, no triggering is done and start is immediate (i.e. an
      instrument will immediately capture data (or start a waveform) on
      the call to Start). When a trigger is defined, it causes the
      Start() command to wait until a pulse arrives from the source
      associated with the start trigger.@newline

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ RF resource pins }
        @endrow
        @startrow
           @cell{ TriggerType }
           @cell{ One of #DSP_TRIGGER_TYPE. The Nighthawk supports these:
                   - #DSP_TRIGGER_ENVELOPE_DETECTOR - used in DIGNH to trigger on RSSI detector within the Nighthawk FPGA (One per channel)
                   - #DSP_TRIGGER_START_TOGETHER - used in DIGNH to trigger specified channels on single DUT signal (DUT_A)
                   - #DSP_TRIGGER_AWG_START - used in DIGNH to trigger specified channels on AWGNH Start }

        @endrow
        @startrow
           @cell{ TriggerEvent }
           @cell{ #DSP_TRIGGER_RISING or #DSP_TRIGGER_FALLING }
        @endrow
        @startrow
           @cell{ ModulationMode }
           @cell{ Modulation mode (source pin only):
                  - #RF_MODULATION_I - apply only to I waveforms.
                  - #RF_MODULATION_Q - apply only to Q waveforms. 
                  - #RF_MODULATION_I_Q - apply to both I and Q waveforms}
        @endrow
      @startrow
           @cell{ Tone }
           @cell{ Tone selection (source pin only):
                  - #RF_TONE_1 - single tone or 1<sup>st</sup> tone when multi-tone (default).
                  - #RF_TONE_2 - 2<sup>nd</sup> tone when multi-tone.
                  - #RF_TONE_BOTH - dual tone mode }
        @endrow
      @endtable  

      @par Context
      Pins have to be part of the current setup.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

      @par Examples

      @code
RF.ConnectDUTTrigger(MyMsrPins, DSP_TRIGGER_AWG_START);
RF.ConnectDUTTrigger(MySrcPins, DSP_TRIGGER_AWG_START, RF_MODULATION_I_Q, RF_TONE_1);
      @endcode

      @par See Also

      - DisconnectTrigger() - Disconnect from the trigger.
      */
      static void ConnectDUTTrigger (const PinML& Pins, const DSPTriggerTypeS& TriggerType, const DSPTriggerEventS& TriggerEvent = DSP_TRIGGER_RISING);
      static void ConnectDUTTrigger (const PinML& Pins, const DSPTriggerTypeS& TriggerType, const DSPTriggerEventS& TriggerEvent, const RFModulationModeS& ModulationMode, const RFToneS& Tone);

     /**
      @par Synopsis
      
      - RF.SetEnvelopeTriggerLevel(Pins, ThresholdLevelInDbm, EnvelopeFilterParam, Event, FilterTypeFrequency);
      
      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ Pins }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ FloatM ThresholdLevelInDbm }
           @cell{ I }
           @emptycell
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ FloatS EnvelopeFilterParam }
           @cell{ I }
           @emptycell
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ @ref DSPTriggerEventS TriggerEvent }
           @cell{ I }
           @stackcell2{ #DSP_TRIGGER_RISING, #DSP_TRIGGER_FALLING }
           @stackcell2{ X,X }
           @emptycell
           @stackcell2{ X,X }
           @stackcell2{ X,X }
           @stackcell2{ X,X }
           @stackcell2{ X,X }
        @endrow
        @startrow
           @cell{ BoolS FilterTypeFrequency }
           @cell{ I }
           @emptycell
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
      @endtable

      @par Description
                
      Sets the levels used by the envelope detection trigger.
      When the signal envelope exceeds the specified threshold level, the trigger
      fires.

      The envelope trigger feature includes a digital filter which can
      be applied to the received envelope signal. The purpose of this
      filter is to reduce variations in the signal envelope to provide
      a smooth signal for trigger generation. This feature is useful
      for signals with large peak to average power ratios where
      instantaneous power variations within the signal burst may cause
      false triggers. There are two ways to define how this filter
      operates, specified by the FilterTypeFrequency boolean argument
      along with the EnvelopeFilterParam argument:
      - If FilterTypeFrequency is set false then EnvelopeFilterParam
      allows the user to specify the width of the filter in seconds.
      The filter is essentially a moving average or sinc filter and so
      the width of the filter is simply the period of time over which
      the filter will integrate the envelope signal. Although this
      parameter is specified in seconds, it has a resolution of
      1/samplingRate.
      - If FilterTypeFrequency is set true then EnvelopeFilterParam
      allows the user to specify the bandwidth of the envelope filter
      in Hz. The value provided will set the first null in the sinc
      response of the filter, which is equivalent to 1/filterWidth. 

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ Pins }
        @endrow
        @startrow
           @cell{ ThresholdLevelInDbm }
           @cell{ Defines the level of the received RF envelope in dBm
            at which the trigger fires. The level specified is
            referenced to the signal level provided into the
            receive port. For example, if the DUT provides an output
            signal at -10dBm into the digitizer, the user may program
            this threshold value to -13dBm, a few dB lower than the
            actual signal level, to catch the rising or falling edge of
            the signal envelope. }
        @endrow
        @startrow
           @cell{ EnvelopeFilterParam }
           @cell{ Specifies the envelope trigger filter parameter as either a bandwidth or a time, as determined by 
                  the FilterTypeFrequency boolean. For the WDSP, the envelope filter will be rounded to the nearest modulo 8 number of samples. }
        @endrow
        @startrow
           @cell{TriggerEvent }
           @cell{ #DSP_TRIGGER_RISING or #DSP_TRIGGER_FALLING. A
           trigger event can be generated on the first rising edge
           which crosses the ThresholdLevelInDbm value or the first
           falling edge which crosses the ThresholdLevelInDbm value.
           This parameter allows the user to select which edge to use
           for trigger generation.  }
        @endrow
        @startrow
           @cell{ FilterTypeFrequency }
           @cell{ If true, the filter parameter is a bandwidth in Hz.
                  If false, the filter parameter is a time in seconds. }
        @endrow
      @endtable

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

      @par Examples

      @code
RF.SetEnvelopeTriggerLevel(MyMsrPins, -10dBm, 100MHz, DSP_TRIGGER_RISING, true);
      @endcode

      @par See Also

      - SetTriggerDelay() - set the trigger delay
      - ConnectDUTTrigger() - connect the Nighthawk trigger
      - DisconnectTrigger() - Disconnect from the trigger.
      */
      static void SetEnvelopeTriggerLevel(const PinML& Pins, const FloatM& ThresholdLevelInDbm, const FloatS& EnvelopeFilterParam,
                                         const DSPTriggerEventS& Event, const BoolS& FilterTypeFrequency);
     /**
      @par Synopsis
      - RF.DisconnectTrigger (Pins, TriggerType);
      - RF.DisconnectTrigger (Pins, TriggerType, ModulationMode, Tone=RF_TONE_1);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ Pins }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ @ref DSPTriggerTypeS TriggerType }
           @cell{ I }
           @stackcell10{ #DSP_TRIGGER_START, #DSP_TRIGGER_STEP, 
                         #DSP_TRIGGER_STOP, #DSP_TRIGGER_NEXT, 
                         #DSP_TRIGGER_MARKER_1, 
                         #DSP_TRIGGER_MARKER_2, #DSP_TRIGGER_LOOP,
                         #DSP_TRIGGER_ENVELOPE_DETECTOR, #DSP_TRIGGER_START_TOGETHER,
                         #DSP_TRIGGER_AWG_START}
           @stackcell10{ X,X,X,X,X,X, ,X, , }
           @stackcell10{ X,X,X,X,X,X, , , , }
           @stackcell10{ X, , , , , , ,X,X,X}
           @stackcell10{ X,X,X,X,X,X, ,X, , }
           @stackcell10{ X, , , , , , , , , }
           @stackcell10{ X,X,X,X,X,X, , , , }
        @endrow
        @startrow
           @cell{ @ref RFModulationModeS ModulationMode }
           @cell{ I }
           @stackcell3{ #RF_MODULATION_I, #RF_MODULATION_Q, #RF_MODULATION_I_Q }
           @stackcell3{ X,X,X }
           @stackcell3{ X,X,X }
           @emptycell
           @stackcell3{ X,X,X }
           @stackcell3{ X,X,X }
           @stackcell3{ V,V,V }
        @endrow
        @startrow
           @cell{ @ref RFToneS Tone }
           @cell{ I }
           @stackcell3{ #RF_TONE_1, #RF_TONE_2, #RF_TONE_BOTH }
           @stackcell3{ X,X,X }
           @stackcell3{ X,X,X }
           @emptycell
           @stackcell3{ X, ,  }
           @stackcell3{ X,X,X }
           @stackcell3{ V,V,V }
        @endrow
      @endtable

      @par Description

      This disconnects from triggers for all pins specified.
      @newline
      By default, no triggering is done and start is immediate i.e.,
      an instrument will immediately capture data (or start a waveform)
      on the call to Start.

      @note
      ConnectTrigger(), ConnectDUTTrigger() and DisconnectTrigger() shall be called within the same RF setups context.
      
      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ RF resource pins }
        @endrow
        @startrow
           @cell{ SyncRef }
           @cell{ Defined SyncRef name to disconnect from }
        @endrow
        @startrow
           @cell{ TriggerType }
           @cell{ TriggerType, one of #DSP_TRIGGER_TYPE
                   }
        @endrow
        @startrow
           @cell{ ModulationMode }
           @cell{ Modulation mode:
                  - #RF_MODULATION_I - apply only to I waveforms.
                  - #RF_MODULATION_Q - apply only to Q waveforms. 
                  - #RF_MODULATION_I_Q - apply to both I and Q waveforms}
        @endrow
        @startrow
           @cell{ Tone }
           @cell{ Optional tone selection (source pin only):
                  - #RF_TONE_1 - single tone or 1<sup>st</sup> tone when multi-tone (default).
                  - #RF_TONE_2 - 2<sup>nd</sup> tone when multi-tone.
                  - RF_TONE_BOTH - dual tone mode }
        @endrow
      @endtable

      @par Context
      Pins have to be part of the current setup.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

      @par Examples

      @code
RF.DisconnectTrigger(MySrcPins, DSP_TRIGGER_START, RF_MODULATION_I, RF_TONE_1);
      @endcode

      @par See Also

      - ConnectTrigger() - Connect to listen to the SyncRef trigger.
      */
      static void DisconnectTrigger (const PinML& Pins, const DSPTriggerTypeS& TriggerType, const RFModulationModeS& ModulationMode, const RFToneS& Tone = RF_TONE_1);
      /** See @ref DisconnectTrigger() */
      static void DisconnectTrigger (const PinML& Pins, const DSPTriggerTypeS& TriggerType);

     /**
      @par Synopsis

      - RF.SetTriggerDelay(Pins, Delay);
      - RF.SetTriggerDelay(Pins, TriggerType, Delay);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ Pins }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ @ref DSPTriggerTypeS TriggerType }
           @cell{ I }
           @stackcell4{ #DSP_TRIGGER_START, #DSP_TRIGGER_ENVELOPE_DETECTOR, #DSP_TRIGGER_START_TOGETHER, #DSP_TRIGGER_AWG_START}
           @emptycell
           @emptycell
           @stackcell4{ X,X,X,X }
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ FloatS, FloatM, FloatM1D Delay }
           @cell{ I }
           @cell{delay in seconds}
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
      @endtable

      @par Description

      This statement sets the trigger delay or pre-trigger value for a specific type of trigger, for a pin list. 

      For positive delay values, after each capture trigger condition has been satisfied
      the specified amount of time will pass before the capture actually starts for that pin. 

      For negative delay values, data will be stored for the specified interval prior to the trigger 
      condition being satisfied for that pin.

      A unique delay value can be programmed for each pin in the pin list.
      
      Only applies to measure pins of the Nighthawk, Hummingbird and WDSP Digitizer. 
      All trigger types in Nighthawk share the same timeout value for a specified pin.

      By default, a delay of zero seconds is set for each channel. For Nighthawk the range
      of legal delay values is +/-255 * sample period, the resolution is one sample period. 
      For Hummingbird, the range of legal delay values is -10us to 2.5ms.
      For WDSP, the range of legal delay values is -10us to 10ms.
      
      The trigger delays will persist for the life of the application, being reset only when the program is unloaded. While running a
      program, the delays can be changed by calling this API again with different values, or reset by using either RF.Initialize() or DSP.Initialize().

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ RF resource pins }
        @endrow
        @startrow
           @cell{ TriggerType }
           @cell{ One of #DSP_TRIGGER_TYPE:
                  - #DSP_TRIGGER_START
                  - #DSP_TRIGGER_ENVELOPE_DETECTOR 
                  - #DSP_TRIGGER_START_TOGETHER
                  - #DSP_TRIGGER_AWG_START

                  For the WDSP the only valid #DSP_TRIGGER_TYPE is #DSP_TRIGGER_START. }
        @endrow
        @startrow
           @cell{ Delay }
           @cell{ Delay time from the trigger, in seconds. }
        @endrow
     @endtable

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

      @par Examples

      @code
RF.SetTriggerDelay(MyMsrPins, DelayinSeconds);
      @endcode

      @par See Also

      - GetTriggerDelay() - Returns the delay programmed for a pin.
      */
      static void SetTriggerDelay(const PinML& Pins, const FloatS& delay);
      /** See @ref SetTriggerDelay() */		                                         
      static void SetTriggerDelay(const PinML& Pins, const DSPTriggerTypeS& TriggerType, const FloatM& delay);
      /** See @ref SetTriggerDelay() */		                                         
      static void SetTriggerDelay(const PinML& Pins, const DSPTriggerTypeS& TriggerType, const FloatM1D& delay);


     /**
      @par Synopsis

      - RF.GetTriggerDelay(Pins);
      - RF.GetTriggerDelay(Pins, TriggerType);

      @starttable
       @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ Pins }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ @ref DSPTriggerTypeS TriggerType }
           @cell{ I }
           @stackcell4{ #DSP_TRIGGER_START, #DSP_TRIGGER_ENVELOPE_DETECTOR, #DSP_TRIGGER_START_TOGETHER, #DSP_TRIGGER_AWG_START}
           @emptycell
           @emptycell
           @stackcell4{ X,X,X,X }
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @header{ Return }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ FloatM }
           @cell{ O }
           @cell{ Delay setting in seconds }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
      @endtable

      @par Description

      This gets the programmed delay value (negative value) or pre-trigger (positive value) for all pins specified.
      @newline
      By default, a delay of zero seconds is set for each channel.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ RF resource pins }
        @endrow
        @startrow
           @cell{ TriggerType }
           @cell{ One of #DSP_TRIGGER_TYPE:
                  - #DSP_TRIGGER_START
                  - #DSP_TRIGGER_ENVELOPE_DETECTOR 
                  - #DSP_TRIGGER_START_TOGETHER
                  - #DSP_TRIGGER_AWG_START}
        @endrow
        @startrow
           @cell{ Return }
           @cell{ Delay setting in positive or negative seconds. }
        @endrow
      @endtable

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

      @par Examples

      @code
RF.GetTriggerDelay(MyMsrPins, TriggerType);
      @endcode

      @par See Also

      - SetTriggerDelay() - Sets the trigger delay for a pin.
      */
      
      static FloatM   GetTriggerDelay(const PinM& Pin);
      /** See @ref GetTriggerDelay() */		                                         
      static FloatM1D GetTriggerDelay(const PinML& Pins);
      /** See @ref GetTriggerDelay() */		                                         
      static FloatM   GetTriggerDelay(const PinM& Pin, const DSPTriggerTypeS& TriggerType);
      /** See @ref GetTriggerDelay() */		                                         
      static FloatM1D GetTriggerDelay(const PinML& Pins, const DSPTriggerTypeS& TriggerType);
      /** @} */
      
 
      /** @addtogroup RF_MISC
        @{
      */
     /**
      @par Synopsis

      - RF.ReadTemperature(Pin, Location, Temperature, TemperatureSim);

      @starttable
       @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinM Pin }
           @cell{ I }
           @cell{ Pin }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @cell{ X }
           @emptycell
        @endrow
        @startrow
           @cell{ @ref IntM Location}
           @cell{ I }
           @cell{ IntM }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @cell{ X }
           @emptycell
        @endrow
        @startrow
           @cell{ FloatM Temperature }
           @cell{ O }
           @cell{ Temperature in Celsius }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @cell{ X }
           @emptycell
        @endrow
        @startrow
           @cell{ FloatM TemperatureSim }
           @cell{ I }
           @cell{ Simulated Temperature in Celsius }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @cell{ X }
           @emptycell
        @endrow
      @endtable

      @par Description

      This statement returns the Temperature for the specified RF Pin and Location.
      @newline
      If Location is invalid or unsupported, on the tester -273.15C is returned in Temperature variable.
      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pin }
           @cell{ RF pin }
        @endrow
        @startrow
           @cell{ Location }
           @cell{ RedDragon temperature detector valid locations:
                - 0 (port module src A)
                - 1 (port module src B)
                - 2 (src MUX module A)
                - 3 (src MUX module B)
                - 4 (port module LO input amp)
                - 5 (port module IF amp out)
                - 6 (RF source generator tone 1)
                - 7 (RF source generator tone 2)                    
                - 8 (RF LO generator)
                - 9 (LO MUX module) }
        @endrow
        @startrow
           @cell{ Temperature }
           @cell{ Return Degrees Celsius }
        @endrow
        @startrow
           @cell{ TemperatureSim }
           @cell{ Simulated Value (UTL_VOID would return -273.15C in sim) }
        @endrow
      @endtable

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass in Pin which is not applicable to this syntax.

      @par Examples

      @code
FloatM portTemp, simTemp(30.0);
RF.ReadTemperature(MyPin, 0, portTemp, simTemp);
      @endcode

      */
      static void   ReadTemperature(const PinM& Pin, const IntM& Location, FloatM& Temperature, const FloatM& TemperatureSim);
      /**
      @par Synopsis

      - RF.ConnectIFOutput (Pins, Output);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ @ref RFIFOutputS Output }
           @cell{ I }
           @stackcell3{ #RF_IF_TO_DIGITIZER, #RF_IF_EXTERNAL, #RF_IF_TO_ANALOG_MONITOR }
           @stackcell3{  , ,X}
           @stackcell3{ X,X,*}
           @stackcell3{ X,X,X}
           @stackcell3{  , ,X}
           @stackcell3{  , ,X}
           @stackcell3{  , ,X}
        @endrow
      @endtable

      @par Description

      Connects the specified IF output for the given pins.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ Pin group consisting of RF pins. }
        @endrow
        @startrow
           @cell{ Output }
           @cell{ IF output path:
                  - #RF_IF_TO_DIGITIZER
                  - #RF_IF_EXTERNAL
                  - #RF_IF_TO_ANALOG_MONITOR }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      - #ERR_INVALID_PARAMETER - An attempt is made to set
      a parameter to a value that is not valid for the specified pins.

      @par Examples

      @code
RF.ConnectIFOutput (MyMsrPins, RF_IF_TO_DIGITIZER);
      @endcode

      @par See Also

      - DisconnectIFOutput() - Gets the measure power level offset settings.
      */
      static void ConnectIFOutput (const PinML& Pins, const RFIFOutputS& Output);
      /**
      @par Synopsis

      - RF.DisconnectIFOutput (Pins);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
      @endtable

      @par Description

      Disconnects the IF outputs for the given pins.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ Pin group consisting of RF pins }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      - #ERR_INVALID_PARAMETER - An attempt is made to set
      a parameter to a value that is not valid for the specified pins.

      @par Examples

      @code
RF.DisconnectIFOutput (MySrcPins);
      @endcode

      @par See Also

      - ConnectIFOutput() - Connects the IF path
      */
      static void DisconnectIFOutput (const PinML& Pins);

      /**
      @par Synopsis

      - RF.ConnectLogAmp (Pins);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @emptycell
           @cell{ X }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
      @endtable

      @par Description

      Connects the specified log amp for the given pins.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ Pin group consisting of RF pins. }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      - #ERR_INVALID_PARAMETER - An attempt is made to set
      a parameter to a value that is not valid for the specified pins.

      @par Examples

      @code
RF.ConnectLogAmp (MyMsrPins);
      @endcode

      @par See Also

      - DisconnectLogAmp() - Gets the measure power level offset settings.
      */
      static void ConnectLogAmp (const PinML& Pins);
      /**
      @par Synopsis

      - RF.DisconnectLogAmp (Pins);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @emptycell
           @cell{ X }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
      @endtable

      @par Description

      Disconnects the log amp for the given pins.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ Pin group consisting of RF pins }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      - #ERR_INVALID_PARAMETER - An attempt is made to set
      a parameter to a value that is not valid for the specified pins.

      @par Examples

      @code
RF.DisconnectLogAmp (MySrcPins);
      @endcode

      @par See Also

      - ConnectLogAmp() - Connects the log amp
      */
      static void DisconnectLogAmp (const PinML& Pins);


      /**
      @par Synopsis

      - PathMode = RF.GetPathMode (Pins);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @header{ Return }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ @ref RFPathModeM1D }
           @cell{ O }
           @stackcell2{ #RF_PATH_LOCKED, #RF_PATH_NORMAL (default) }
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ V,V}
        @endrow
      @endtable

      @par Description

      Returns the path mode for the given pins.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ Pin group consisting of RF pins. }
        @endrow
        @startrow
           @cell{ Return }
           @cell{ Mode used for path:
                  - #RF_PATH_LOCKED
                  - #RF_PATH_NORMAL }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current selected setup.

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      @par Examples

      @code
RF.DefineSetup ("MySetup", MySrcPins, RF_SOURCE_CW);
RF.ResolveSetup("MySetup");
// . . .
RF.SelectSetup("MySetup");
RF.SetSource (MySrcPins, -10.0dBm, 2.4GHz);
RF.SetPathMode (MySrcPins, RF_PATH_LOCKED);
RFPathModeM1D MyPathMode = RF.GetPathMode (MySrcPins);
      @endcode

      @par See Also

      - SetPathMode() - Sets the source or measure path mode.
      */
      static RFPathModeM GetPathMode (const PinM& Pin);

      /** See @ref GetPathMode() */
      static RFPathModeM1D GetPathMode (const PinML& Pins);
      /**
      @par Synopsis

      - QuietMode = RF.GetQuietMode ();

      @starttable
        @startrow
           @header{ Return }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ BoolS }
           @cell{ O }
           @cell{ True is in quiet mode\, otherwise false }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
      @endtable

      @par Description

      Returns whether the RF system is in quiet mode. When the RF is
      in the quiet mode, the 33MHz data clocks to the RF Bricks are
      turned off when not in use. The clocks will then be turned on
      to talk to the bricks and then turned off again. This mode should
      only be used if the measurement requires it, since it takes
      time to turn the clocks off and on.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Return }
           @cell{ True if in quiet mode\, false if not. }
        @endrow
      @endtable

      @par Errors

      None.

      @par Examples

      @code
BoolS QuietMode = RF.GetQuietMode ();
      @endcode

      @par See Also

      - SetQuietMode() - Sets whether the RF system should be in quiet mode.
      */
      static BoolS GetQuietMode ();
      /**
      @par Synopsis

      - Connected = RF.GetIFOutputConnectState(Pins);

      @starttable
        @startrow
           @header{ Return }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @header{ Return }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ @ref ConnectStateM\, @ref ConnectStateM1D }
           @cell{ O }
           @cell{ #CONNECT_ON or #CONNECT_OFF }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
      @endtable

      @par Description

      Returns whether the IF Output is connected for the specified pins.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ RF pins }
        @endrow
        @startrow
           @cell{ Return }
           @cell{ #CONNECT_ON or #CONNECT_OFF }
        @endrow
      @endtable

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

      @par Examples

      @code
ConnectStateM IFConnected = RF.GetIFOutputConnectState(MyPin);
      @endcode

      @par See Also

      - ConnectIFOutput() - connects the IF Output
      - DisconnectIFOutput() - disconnects the IF Output
      */
      static ConnectStateM GetIFOutputConnectState (const PinM& Pin);
      /** See @ref GetIFOutputConnectState() */
      static ConnectStateM1D GetIFOutputConnectState (const PinML& Pins);

      /**
      @par Synopsis

      - Connected = RF.GetLogAmpConnectState(Pins);

      @starttable
        @startrow
           @header{ Return }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @header{ Return }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ @ref ConnectStateM\, @ref ConnectStateM1D }
           @cell{ O }
           @cell{ #CONNECT_ON or #CONNECT_OFF }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
      @endtable

      @par Description

      Returns whether the log amp is connected for the specified pins.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ RF pins }
        @endrow
        @startrow
           @cell{ Return }
           @cell{ #CONNECT_ON or #CONNECT_OFF }
        @endrow
      @endtable

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

      @par Examples

      @code
ConnectStateM LogAmpConnected = RF.GetLogAmpConnectState(MyPin);
      @endcode

      @par See Also

      - ConnectLogAmp() - connects the log amp
      - DisconnectLogAmp() - disconnects the log amp
      */
      static ConnectStateM GetLogAmpConnectState (const PinM& Pin);
      /** See @ref GetLogAmpConnectState() */
      static ConnectStateM1D GetLogAmpConnectState (const PinML& Pins);

      /**
      @par Synopsis

      - RF.GetDSPLoopbackPins (Pins, ModulationMode, Tone, AWGPins, DIGPins);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ @ref RFModulationModeS ModulationMode }
           @cell{ I }
           @stackcell2{ #RF_MODULATION_I, #RF_MODULATION_Q }
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @emptycell
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ V,V}
        @endrow
        @startrow
           @cell{ @ref RFToneS Tone }
           @cell{ I }
           @stackcell2{ #RF_TONE_1, #RF_TONE_2 }
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @emptycell
           @stackcell2{ X, }
           @stackcell2{ X,X}
           @stackcell2{ V,V}
        @endrow
        @startrow
           @cell{ PinML AWGPins }
           @cell{ O }
           @cell{ AWG pins }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ PinML DIGPins }
           @cell{ O }
           @cell{ DIG pins }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
      @endtable

      @par Description

	  Returns the AWG and DIG pins for the given RF pins, modulation mode (I or Q), 
	  and tone (1 or 2). The AWG pins are those associated with the RF generator
	  for the specified tone and modulation while the DIG pins correspond to the 
	  digitizer boards for which there is a cal coax path to the AWG boards. 
	  Though there are two HSB channels per board, there is only one cal coax path.
	  For this reason, the lower number of the two pins for the board is returned.

      @note
        Associations must be made in the [ RFConnectionMap ] section of the tester's unison_config file
		for this syntax to produce a result. These associations are of the form:\n
			AWGHSB\<m\>_J1 = DIGHSB\<n\>_J1\n
				or\n
			SWGHSB\<m\>_J1 = DIGHSB\<n\>_J1\n
		where \<m\> is the slot number for the AWGHSB or SWGHSB and \<n\> is the slot number for the DIGHSB.


      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ RF pins }
        @endrow
        @startrow
           @cell{ ModulationMode }
           @cell{ Modulation mode:
                  - #RF_MODULATION_I - apply only to I waveforms.
                  - #RF_MODULATION_Q - apply only to Q waveforms. }
        @endrow
        @startrow
           @cell{ Tone }
           @cell{ Tone selection:
                  - #RF_TONE_1 - single tone or 1<sup>st</sup> tone when multi-tone (default).
                  - #RF_TONE_2 - 2<sup>nd</sup> tone when multi-tone. }
        @endrow
        @startrow
           @cell{ AWGPins }
           @cell{ AWG pins }
        @endrow
        @startrow
           @cell{ DIGPins }
           @cell{ DIG RF pins }
        @endrow
      @endtable

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.


      @par Examples

      @code
RF.GetDSPLoopbackPins (MyRFPins, RF_MODULATION_I, RF_TONE_1, MyAWGPins, MyDIGPins);
      @endcode

      */
      static  void GetDSPLoopbackPins (const PinM& RFPins, const RFModulationModeS& ModulationMode, const RFToneS& Tone, PinM& AWGPins, PinM& DIGPins);
      /** See @ref GetDSPLoopbackPins() */
      static  void GetDSPLoopbackPins (const PinML& RFPins, const RFModulationModeS& ModulationMode, const RFToneS& Tone, PinML& AWGPins, PinML& DIGPins);

      /** @} */

      /** @addtogroup RF_CAL_LB
        @{
        @note Many of these APIs are not well documented. They cannot be used in 
        production device test. They are meant for use by Cohu Semiconductor Test Group 
        personnel on DragonRF auto-calibration boards only.
        */
      // autocal loadboard
      /**
      @par Synopsis

      - RFAutoCalStatusS = RF.OpenAutoCalLoadBoard (const BoolS Print);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ BoolS print }
           @cell{ I }
           @cell{ False to not show messages (true is default) }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @header{ Return }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ @ref RFAutoCalStatusS }
           @cell{ O }
           @cell{ Status of connection }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
      @endtable

      @par Description

      Establishes connection on the auto cal loadboard for the given mode.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Print }
           @cell{ Optional to not print messages. Default is to print messages. }
        @endrow
        @startrow
           @cell{ Return }
           @cell{ Status of connection }
        @endrow
      @endtable

      @par Errors

      None.

      @par Examples

      @code
RFAutoCalStatusS status = RF.OpenAutoCalLoadBoard ();
      @endcode

      @par See Also

      - CloseAutoCalLoadBoard() - Closes the auto cal loadboard.
      */
      static RFAutoCalStatusS OpenAutoCalLoadBoard (BoolS printFileInfo = true);
      /**
      @par Synopsis

      - RFAutoCalTypeS = RF.GetAutoCalLoadBoardType ();

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ None }
           @cell{ I }
           @emptycell
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @header{ Return }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ @ref RFAutoCalTypeS }
           @cell{ O }
           @stackcell2{ #RF_AUTOCAL_32, #RF_AUTOCAL_NONE}
           @stackcell2{ X,X}
           @emptycell
           @emptycell
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ V,V}
        @endrow
      @endtable

      @par Description

      Returns the autocal loadboard type detected at OpenAutoCalLoadBoard().

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Return }
           @cell{ autocal loadboard type detected\, #RF_AUTOCAL_32 or
                  #RF_AUTOCAL_NONE }
        @endrow
      @endtable

      @par Errors

      None.

      @par Examples

      @code
RFAutoCalStatusS LBstatus = RF.OpenAutoCalLoadBoard ();
if (LBstatus == RF_AUTOCAL_OK)
 RFAutoCalTypeS type = RF.GetAutoCalLoadBoardType();
      @endcode

      @par See Also

      - GetAutoCalLoadBoardSerial() - returns the autocal loadboard serial number
      */
      static RFAutoCalTypeS GetAutoCalLoadBoardType ();
      /**
      @par Synopsis

      - RF.ConnectAutoCalLoadBoard (Pin1, Mode);
      - RF.ConnectAutoCalLoadBoard (Pin1, Pin2, Mode);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pin1 }
           @cell{ I }
           @cell{ RF pin }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ PinML Pin2 }
           @cell{ I }
           @cell{ RF pin }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ @ref RFAutoCalStatusS Mode }
           @cell{ I }
           @stackcell10{ #RF_AUTOCAL_OPEN, #RF_AUTOCAL_SHORT, #RF_AUTOCAL_50OHM,
      #RF_AUTOCAL_75OHM, #RF_AUTOCAL_NOISE_SOURCE, #RF_AUTOCAL_POWER_SENSOR,
      #RF_AUTOCAL_THRU, #RF_AUTOCAL_THRU_10DB, #RF_AUTOCAL_EXTERNAL_SOURCE, #RF_AUTOCAL_EXTERNAL_SOURCE_TO_POWER_SENSOR }
           @stackcell10{ X,X,X,X,X,X,X,X,X,X}
           @emptycell
           @emptycell
           @stackcell10{ X,X,X,X,X,X,X,X,X,X}
           @stackcell10{ X,X,X,X,X,X,X,X,X,X}
           @stackcell10{ V,V,V,V,V,V,V,V,V,V}
        @endrow
      @endtable

      @par Description

      Establishes connections on the auto cal loadboard for the given pin(s) and mode.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pin1 }
           @cell{ An RF pin. }
        @endrow
        @startrow
           @cell{ Pin2 }
           @cell{ Optional RF pin, valid only for Mode #RF_AUTOCAL_THRU or #RF_AUTOCAL_THRU_10DB. }
        @endrow
        @startrow
           @cell{ Mode }
           @cell{ The mode to connect the ports:
                  - #RF_AUTOCAL_OPEN
                  - #RF_AUTOCAL_SHORT
                  - #RF_AUTOCAL_50OHM
                  - #RF_AUTOCAL_75OHM
                  - #RF_AUTOCAL_NOISE_SOURCE
                  - #RF_AUTOCAL_POWER_SENSOR
                  - #RF_AUTOCAL_THRU
                  - #RF_AUTOCAL_THRU_10DB 
                  - #RF_AUTOCAL_EXTERNAL_SOURCE
                  - #RF_AUTOCAL_EXTERNAL_SOURCE_TO_POWER_SENSOR }
        @endrow
      @endtable

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      - #ERR_INVALID_PARAMETER - An attempt is made to set
      a parameter to a value that is not valid for the specified pins.

      @par Examples

      @code
PinM DutPowerPin("SDUP5V1"); // Loadboard needs 5V DUT site supply turned on
if (DutPowerPin.Valid()) 
{ 
    if(SYS.ReadDUTPowerStatus(DutPowerPin) == SYS_POWER_OFF) 
    { 
        SYS.EnableDUTPower(DutPowerPin); 
        cout << "waiting 10 seconds for LoadBoard to power up ...." << endl; 
        TIME.Wait(10.0); 
    } 
}

FloatM MeasPwr_result;
RFAutoCalStatusS status_autocal = RF.OpenAutoCalLoadBoard();
if (status_autocal == RF_AUTOCAL_OK) {
    RF.DefineSetup("loopback_autocal_setup", RF_SEP_SRC, RF_SOURCE_CW);
    RF.DefineSetup("loopback_autocal_setup", RF_SEP_MEAS, RF_MEASURE);
    RF.ResolveSetup("loopback_autocal_setup");
    RF.SelectSetup("loopback_autocal_setup");
 
    RF.ConnectAutoCalLoadBoard(RF_SEP_SRC, RF_SEP_MEAS, RF_AUTOCAL_THRU);
    
    RF.SetSource(RF_SEP_SRC,  Level, Frequency); 
    RF.SetMeasure(RF_SEP_MEAS, RF_SCALAR, Level, Frequency, 1kHz, NUM_AVG, RF_AVERAGE_UTP);
    RF.Prepare(); 		
    RF.Wait(RF_SEP_MEAS);
    RF.StartMeasure(RF_SEP_MEAS);
    
    TIME.Wait (10ms);
    RF.ReadPower(RF_SEP_MEAS, MeasPwr_result, UTL_VOID);
}
      @endcode

      @par See Also

      - OpenAutoCalLoadBoard()
      */
      static void ConnectAutoCalLoadBoard (const PinML& Pins, const RFAutoCalConnectModeS& Mode);

      /** See @ref ConnectAutoCalLoadBoard() */
      static void ConnectAutoCalLoadBoard (const PinML& Pins1, const PinML& Pins2, const RFAutoCalConnectModeS& Mode);
      /**
      @par Synopsis

      - RF.SetAutoCalLoadBoardNoiseSource (Mode);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ @ref RFNoiseSourceS Mode }
           @cell{ I }
           @stackcell2{ #RF_NOISE_ON, #RF_NOISE_OFF }
           @stackcell2{ X,X}
           @emptycell
           @emptycell
           @stackcell2{ X,X}
           @stackcell2{ X,X}
           @stackcell2{ V,V}
        @endrow
      @endtable

      @par Description

      Turns the auto cal loadboard noise source on or off.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Mode }
           @cell{ Noise mode:
                  - #RF_NOISE_ON
                  - #RF_NOISE_OFF }
        @endrow
      @endtable

      @par Errors

      - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid.

      @par Examples

      @code
if (RF.OpenAutoCalLoadBoard() == RF_AUTOCAL_OK)
{
  RF.ConnectAutoCalLoadBoard(MySrcPin, RF_AUTOCAL_NOISE_SOURCE);
  RF.SetAutoCalLoadBoardNoiseSource(RF_NOISE_ON);
}
      @endcode

      @par See Also

      - ConnectAutoCalLoadBoard() - Connects ports to the auto cal loadboard.
      */
      static void SetAutoCalLoadBoardNoiseSource (const RFNoiseSourceS& Noise);

// added for new autocal loadboard

      /**
      @par Synopsis

      - RF.SetAutoCalLoadBoardExternalSourceOn ();

      @starttable
        @startrow
           @header{ }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ Supported: }
           @cell{ X }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
      @endtable

      @par Description

      Turns the auto cal loadboard external source on.
      
      @par Errors

      None.

      @par Examples

      @code
if (RF.OpenAutoCalLoadBoard() == RF_AUTOCAL_OK)
{
  RF.ConnectAutoCalLoadBoard(MySrcPin, RF_AUTOCAL_EXTERNAL_SOURCE);
  RF.SetAutoCalLoadBoardExternalSourceOn();
}
      @endcode

      @par See Also

      - SetAutoCalLoadBoardExternalSourceOff() - turns the auto cal external source off
      */
      static void SetAutoCalLoadBoardExternalSourceOn ();
      /**
      @par Synopsis

      - RF.SetAutoCalLoadBoardExternalSourceOff ();

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ None }
           @emptycell
           @emptycell
           @cell{ X }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
      @endtable

      @par Description

      Turns the auto cal loadboard external source off.
      
      @par Errors

      None.

      @par Examples

      @code
if (RF.OpenAutoCalLoadBoard() == RF_AUTOCAL_OK)
{
  RF.ConnectAutoCalLoadBoard(MySrcPin, RF_AUTOCAL_EXTERNAL_SOURCE);
  RF.SetAutoCalLoadBoardExternalSourceOff();
}
      @endcode

      @par See Also

      - SetAutoCalLoadBoardExternalSourceOn() - turns the auto cal external source on
      */
      static void SetAutoCalLoadBoardExternalSourceOff ();
      /**
      @par Synopsis

      - ExtSource = RF.GetAutoCalLoadBoardExternalSource();

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @header{ Return }
           @cell{ O }
           @cell{ #RFExternalSourceS }
           @cell{ X }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
      @endtable

      @par Description

      Returns the auto cal loadboard external source state.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Return }
           @cell{ One of:
                   - #RF_EXTERNAL_SOURCE_ON - source is on
                   - #RF_EXTERNAL_SOURCE_OFF - source is off }
        @endrow
      @endtable

      @par Errors

      None.

      @par Examples

      @code
if (RF.OpenAutoCalLoadBoard() == RF_AUTOCAL_OK)
{
  RFExternalSourceS ExternalSource = RF.GetAutoCalLoadBoardExternalSource();
}
      @endcode

      @par See Also

      - SetAutoCalLoadBoardExternalSourceOn() - turns the auto cal external source on
      - SetAutoCalLoadBoardExternalSourceOff() - turns the auto cal external source off
      */
      static RFExternalSourceS GetAutoCalLoadBoardExternalSource ();
      /**
      @par Synopsis

      - RF.SetAutoCalLoadBoardExternalSource(Level, Frequency);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ FloatM Level }
           @cell{ I }
           @cell{ source level in dBm }
           @cell{ X }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ FloatM Frequency }
           @cell{ I }
           @cell{ source frequency in Hz }
           @cell{ X }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
      @endtable

      @par Description

      Sets the auto cal loadboard external source frequency in Hz and level in dBm.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Level }
           @cell{ Source level }
        @endrow
        @startrow
           @cell{ Frequency }
           @cell{ Source frequency }
        @endrow
      @endtable

      @par Errors

      - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to set a parameter to a value that is outside of the range.

      @par Examples

      @code
if (RF.OpenAutoCalLoadBoard() == RF_AUTOCAL_OK)
{
  RF.ConnectAutoCalLoadBoard(MySrcPin, RF_AUTOCAL_EXTERNAL_SOURCE);
  RF.SetAutoCalLoadBoardExternalSource(-10.0dBm, 6.4GHz);
}
      @endcode

      @par See Also

      - SetAutoCalLoadBoardExternalSourceOn() - turns the auto cal external source on
      - SetAutoCalLoadBoardExternalSourceOff() - turns the auto cal external source off
      */
      static void SetAutoCalLoadBoardExternalSource(const FloatM& Level, const FloatM& Frequency);

      /** See @ref SetAutoCalLoadBoardExternalSource() */
      static void SetAutoCalLoadBoardExternalSource(const FloatM1D& Level, const FloatM1D& Frequency);

      /**
      @par Synopsis

      - RF.MeasureAutoCalLoadBoardPower (Pin, Level, Frequency, Power, SimData);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pin }
           @cell{ I }
           @cell{ RF pin }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ FloatM Level }
           @cell{ I }
           @cell{ Level in dBm }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ FloatM Frequency }
           @cell{ I }
           @cell{ Frequency in Hz }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ IntS Averages  }
           @cell{ I }
           @cell{ Number of Averages }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ FloatS Aperture  }
           @cell{ I }
           @cell{ Aperture of Power Measurement }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
        @cell{ FloatS DutyCycle  }
           @cell{ I }
           @cell{ Duty Cycle of Modulated Data }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ FloatM1D Data}
           @cell{ I }
           @cell{ Power in dBm }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ FloatM1D SimData }
           @cell{ I }
           @cell{ Simulated data }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
      @endtable

      @par Description

      Makes a measurement using the power meter connected to the auto cal loadboard for the given RF pin. Modulated measurements should use the version which accepts an Aperture argument, and this should be set to the total period of the waveform.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pin }
           @cell{ An RF pin. }
        @endrow
        @startrow
           @cell{ Level }
           @cell{ Level in dBm. }
        @endrow
        @startrow
           @cell{ Frequency }
           @cell{ Frequency in Hz. }
        @endrow
        @startrow
           @cell{ Averages }
           @cell{ Number of time periods averaged. }
        @endrow
        @startrow
           @cell{ Aperture }
           @cell{ Time period of power measurement. }
        @endrow
        @startrow
           @cell{ DutyCycle }
           @cell{ Duty Cycle of modulated data. Range is 0.01-1.0 (1% - 100%). }
        @endrow
        @startrow
           @cell{ Data }
           @cell{ Power measured in dBm. }
        @endrow
        @startrow
           @cell{ SimData }
           @cell{ A simulated value. In simulator mode this value is
                  returned back as a measurement result if it's not
                  overridden by an active simulator database. If #UTL_VOID
                  is passed\, the instrument drivers will be called
                  to produce a simulated result (typically zero). }
        @endrow
      @endtable

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to
      set a parameter to a value that is outside of the range for the specified pins.

      @par Examples

      @code
RFAutoCalStatusS LBStatus = RF.OpenAutoCalLoadBoard ();
if (LBStatus == RF_AUTOCAL_OK)
{
 RF.ConnectAutoCalLoadBoard(MySrcPin, RF_AUTOCAL_POWER_SENSOR);
 FloatM LBPower;
 RF.MeasureAutoCalLoadBoardPower (MySrcPin,
 -10.0dBm, 1.0GHz, LBPower, 0dBm);
}

//modulate usage
RFAutoCalStatusS LBStatus = RF.OpenAutoCalLoadBoard ();
if (LBStatus == RF_AUTOCAL_OK)
{
  //..
  //Modulated source setup
  //...
 RF.ConnectAutoCalLoadBoard(MySrcPin, RF_AUTOCAL_POWER_SENSOR);
 FloatM LBPower;
 FloatS averages = 4;
 FloatS period = 300us;
 FloatS powerOnFraction = 0.5; //burst is 150us
 RF.MeasureAutoCalLoadBoardPower (MySrcPin,
 -10.0dBm, 1.0GHz, averages, period, powerOnFraction, LBPower, 0dBm);
}
      @endcode

      @par See Also

      - ConnectAutoCalLoadBoard() - Connects RF ports to the auto cal loadboard.
      */
      static void MeasureAutoCalLoadBoardPower (const PinM& Pin, const FloatM& Level, const FloatM& Frequency, FloatM& Data, const FloatM& SimData);

      /** See @ref MeasureAutoCalLoadBoardPower() */
      static void MeasureAutoCalLoadBoardPower (const PinML& Pins, const FloatM1D& Level, const FloatM1D& Frequency, FloatM1D& Data, const FloatM1D& SimData);
      
      /** See @ref MeasureAutoCalLoadBoardPower() */
      static void MeasureAutoCalLoadBoardPower (const PinM& Pin, const FloatM& Level, const FloatM& Frequency, const IntS& Averages, const FloatS& Aperture, const FloatS& DutyCycle, FloatM& Data, const FloatM& SimData);

      /** See @ref MeasureAutoCalLoadBoardPower() */
      static void MeasureAutoCalLoadBoardPower (const PinML& Pins, const FloatM1D& Level, const FloatM1D& Frequency, const IntS& Averages, const FloatS& Aperture, const FloatS& DutyCycle, FloatM1D& Data, const FloatM1D& SimData);
      /**
      @par Synopsis

      - RF.ReadAutoCalLoadBoardFactors (Pin1, Mode, Frequency, Result, SimData);
      - RF.ReadAutoCalLoadBoardFactors (Pin1, Pin2 , Mode, Frequency, Result, SimData);
      - RF.ReadAutoCalLoadBoardFactors (Pin1, Pin2 , Mode, FrequencyStart, FrequencyStop, Result, SimData);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pin1 }
           @cell{ I }
           @cell{ RF pin }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ PinML Pin2 }
           @cell{ I }
           @cell{ RF pin }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ FloatM1D Frequency, FrequencyStart, FrequencyStop }
           @cell{ I }
           @cell{ RF Frequency }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ FloatM2D Result }
           @cell{ O }
           @cell{ Cal factors }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ FloatM2D SimData }
           @cell{ I }
           @cell{ Simulated cal factors }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
      @endtable

      @par Description

      Returns calfactors stored on the autocal loadboard.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pin1 }
           @cell{ An RF pin, port 1 for THRU standards. }
        @endrow
        @startrow
           @cell{ Pin2 }
           @cell{ An RF pin, port 2 for THRU standards. }
        @endrow
        @startrow
           @cell{ Mode }
           @cell{ #RFAutoCalConnectModeS }
        @endrow
        @startrow
           @cell{ Frequency, FrequencyStart, FrequencyStop }
           @cell{ Frequency to interpolate to, or Start and Stop of frequency range for data points to include. }
        @endrow
        @startrow
           @cell{ Result }
           @cell{ Cal Factors:

                  - 1-port - Single complex number (per pin/site for PinML.)

                  - 2-port - Four complex numbers: s11, s21, s12, s22 (per pin/site.)

                  - noise - 2-port path, ENR, Gamma hot, Gamma cold, and
                            2 unused complex values (per pin/site.)

                  - range - # frequencies (double), then, per frequency:
                            \{ frequency (double), <1-port or 2-port data as above> \}
                            (per pin/site.) (FrequencyStart and FrequencyStop
                            specified.  Allows caller to do own interpolation.) }
        @endrow
        @startrow
           @cell{ SimData }
           @cell{ A simulated value. In simulator mode this value is
                  returned back as a measurement result if it's not
                  overridden by an active simulator database. If #UTL_VOID
                  is passed, the instrument drivers will be called
                  to produce a simulated result (typically zero). }
        @endrow
      @endtable

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to
      set a parameter to a value that is outside of the range for the specified pins.

      @par Examples

      @code
FloatM1D CalData, SimCalData;
RF.ReadAutoCalLoadBoardFactors (MyPin, RF_AUTOCAL_SHORT, 1GHz, CalData, SimCalData);
      @endcode

      @par See Also

      - ConnectAutoCal() - Connects RF ports to the auto cal loadboard.
      */
      static void ReadAutoCalLoadBoardFactors (const PinM& Pin, const RFAutoCalConnectModeS& Mode, const FloatM& Frequency, FloatM1D& Result, const FloatM1D& SimData);

      /** See @ref ReadAutoCalLoadBoardFactors() */
      static void ReadAutoCalLoadBoardFactors (const PinML& Pins, const RFAutoCalConnectModeS& Mode, const FloatM1D& Frequency, FloatM2D& Result, const FloatM2D& SimData);

      /** See @ref ReadAutoCalLoadBoardFactors() */
      static void ReadAutoCalLoadBoardFactors (const PinM& Pin1, const PinM& Pin2, const RFAutoCalConnectModeS& Mode, const FloatM& Frequency, FloatM1D& Result, const FloatM1D& SimData);

      /** See @ref ReadAutoCalLoadBoardFactors() */
      static void ReadAutoCalLoadBoardFactors (const PinML& Pins1, const PinML& Pins2, const RFAutoCalConnectModeS& Mode, const FloatM1D& Frequency, FloatM2D& Result, const FloatM2D& SimData);
      /** See @ref ReadAutoCalLoadBoardFactors() */
      static void ReadAutoCalLoadBoardFactors (const PinM& Pins1, const RFAutoCalConnectModeS& Mode, const FloatM& FrequencyStart, const FloatM& FrequencyStop, FloatM1D& Result, const FloatM1D& SimData);
      /** See @ref ReadAutoCalLoadBoardFactors() */
      static void ReadAutoCalLoadBoardFactors (const PinML& Pins1, const RFAutoCalConnectModeS& Mode, const FloatM1D& FrequencyStart, const FloatM1D& FrequencyStop, FloatM2D& Result, const FloatM2D& SimData);
      /** See @ref ReadAutoCalLoadBoardFactors() */
      static void ReadAutoCalLoadBoardFactors (const PinM& Pins1, const PinM& Pins2, const RFAutoCalConnectModeS& Mode, const FloatM& FrequencyStart, const FloatM& FrequencyStop, FloatM1D& Result, const FloatM1D& SimData);
      /** See @ref ReadAutoCalLoadBoardFactors() */
      static void ReadAutoCalLoadBoardFactors (const PinML& Pins1, const PinML& Pins2, const RFAutoCalConnectModeS& Mode, const FloatM1D& FrequencyStart, const FloatM1D& FrequencyStop, FloatM2D& Result, const FloatM2D& SimData);
      /**
      @par Synopsis

      - ConnectMode = RF.GetAutoCalLoadBoardConnectionMode(Pins);
      - ConnectMode = RF.GetAutoCalLoadBoardConnectionMode(Pins1, Pins2);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF Pin }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ PinML Pins1 }
           @cell{ I }
           @cell{ RF Pin }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ PinML Pins2 }
           @cell{ I }
           @cell{ RF Pin }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @header{ Return }
           @cell{ O }
           @stackcell11{ #RF_AUTOCAL_DISCONNECTED, #RF_AUTOCAL_OPEN, #RF_AUTOCAL_SHORT,
                #RF_AUTOCAL_50OHM, #RF_AUTOCAL_75OHM, #RF_AUTOCAL_THRU, #RF_AUTOCAL_THRU_10DB,
                #RF_AUTOCAL_POWER_SENSOR, #RF_AUTOCAL_NOISE_SOURCE,
                #RF_AUTOCAL_EXTERNAL_SOURCE, #RF_AUTOCAL_EXTERNAL_SOURCE_TO_POWER_SENSOR }
           @stackcell11{ X,X,X,X,X,X,X,X,X,X,X }
           @emptycell
           @emptycell
           @stackcell11{ X,X,X,X,X,X,X,X,X,X,X }
           @stackcell11{ X,X,X,X,X,X,X,X,X,X,X }
           @stackcell11{ V,V,V,V,V,V,V,V,V,V,V }
        @endrow
      @endtable

      @par Description

      Returns the auto cal loadboard connection state for the given pins.      

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ RF Pin }
        @endrow
        @startrow
           @cell{ Pins1 }
           @cell{ RF Pin }
        @endrow
        @startrow
           @cell{ Pins2 }
           @cell{ RF Pin }
        @endrow
        @startrow
           @cell{ Return }
           @cell{ One of: 
                   - #RF_AUTOCAL_DISCONNECTED
                   - #RF_AUTOCAL_OPEN
                   - #RF_AUTOCAL_SHORT
                   - #RF_AUTOCAL_50OHM 
                   - #RF_AUTOCAL_75OHM 
                   - #RF_AUTOCAL_THRU
                   - #RF_AUTOCAL_THRU_10DB
                   - #RF_AUTOCAL_POWER_SENSOR
                   - #RF_AUTOCAL_NOISE_SOURCE
                   - #RF_AUTOCAL_EXTERNAL_SOURCE
                   - #RF_AUTOCAL_EXTERNAL_SOURCE_TO_POWER_SENSOR
                  }
        @endrow
      @endtable

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      @par Examples

      @code
if (RF.OpenAutoCalLoadBoard() == RF_AUTOCAL_OK)
{
  ConnectModeS ConnectMode = RF.GetAutoCalLoadBoardConnectionMode(MySrcPin);
}
      @endcode

      @par See Also

      - ConnectAutoCalLoadBoard() - connects the autocal loadboard
      */
      static RFAutoCalConnectModeM1D GetAutoCalLoadBoardConnectionMode (const PinML& Pins);
      /** See @ref GetAutoCalLoadBoardConnectionMode() */
      static RFAutoCalConnectModeM1D GetAutoCalLoadBoardConnectionMode (const PinML& Pins1, const PinML& Pins2);
      /**
      @par Synopsis

      - Serial = RF.GetAutoCalLoadBoardSerial();

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @header{ Return }
           @cell{ O }
           @cell{ StringS serial }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
      @endtable

      @par Description

      Returns the autocal loadboard alphanumeric serial number.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Return }
           @cell{ serial number }
        @endrow
      @endtable

      @par Errors

      None.

      @par Examples

      @code
if (RF.OpenAutoCalLoadBoard() == RF_AUTOCAL_OK)
{
  StringS Serial = RF.GetAutoCalLoadBoardSerial();
}
      @endcode

      @par See Also

      - GetAutoCalLoadBoardType() - returns the autocal loadboard type
      */
      static StringS GetAutoCalLoadBoardSerial ();
      /**
      @par Synopsis

      - Count = RF.GetAutoCalLoadBoardRelayTransitionCount();

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @header{ Return }
           @cell{ O }
           @cell{ UnsignedS1D count }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
      @endtable

      @par Description

      Returns the count of loadboard relay opens and closes.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Return }
           @cell{ Relay transition count }
        @endrow
      @endtable

      @par Errors

      None.

      @par Examples

      @code
RFAutoCalStatusS LBstatus = RF.OpenAutoCalLoadBoard ();
if (RF.OpenAutoCalLoadBoard () == RF_AUTOCAL_OK)
  UnsignedS1D Count = RF.GetAutoCalLoadBoardTransitionCount();
      @endcode

      */
      static UnsignedS1D GetAutoCalLoadBoardRelayTransitionCount();
      /**
      @par Synopsis

      - RFAutoCalStatusS = RF.CloseAutoCalLoadBoard ();

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @header{ Return }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ @ref RFAutoCalStatusS }
           @cell{ O }
           @cell{ status }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
      @endtable

      @par Description

      Closes communication to the auto cal loadboard.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Return }
           @cell{ Status\, one of #RF_AUTOCAL_STATUS }
        @endrow
      @endtable

      @par Errors

      None.

      @par Examples

      @code
RFAutoCalStatusS RFCalStatus = RF.OpenAutoCalLoadBoard ();
if (RFCalStatus == RF_AUTOCAL_OK)
{
// . . .
}
RFCalStatus = RF.CloseAutoCalLoadBoard ();
      @endcode

      @par See Also

      - OpenAutoCalLoadBoard() - Opens the auto cal loadboard.
      */
      static RFAutoCalStatusS CloseAutoCalLoadBoard (BoolS printFileInfo = true);

      /**
      @par Synopsis

      -  RF.ZeroAutoCalLoadBoardPowerMeters ();

      @starttable
        @startrow
           @header{ }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ Supported: }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
      @endtable

      @par Description

      Zeros out the the auto cal loadboard power meters.

      @par Errors

      None.

      @par Examples

      @code
if (RF.OpenAutoCalLoadBoard() == RF_AUTOCAL_OK)
{
  RF.ZeroAutoCalLoadBoardPowerMeters();
}
      @endcode

      @par See Also

      - MeasureAutoCalLoadBoardPower() - Measures power using the auto cal loadboard power meter.
      */
      static void ZeroAutoCalLoadBoardPowerMeters ();      
            

      /**
      @par Synopsis
      
      - RF.ReadCalFactorsRF(Pin, Result);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinM Pin }
           @cell{ I }
           @cell{ RF Pin }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ FloatM Result }
           @cell{ O }
           @cell{ Calibration factor }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
      @endtable

      @par Description
      
      Returns the RF calibration factor for the current scalar measure setup.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pin }
           @cell{ RF Pin }
        @endrow
        @startrow
           @cell{ Result }
           @cell{ RF calibration factor }
        @endrow
      @endtable
      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      @par Examples

      @code
RF.DefineSetup("MySetup", MyMsrPins, RF_MEASURE);
RF.ResolveSetup("MySetup");
RF.SetMeasure(MyMsrPins, RF_SCALAR, -10dBm, 1.2GHz, 10kHz);
RF.Prepare();
FloatM RFCalFactor;
RF.ReadCalFactorsRF(MyMsrPin, RFCalFactor);
      @endcode

      @par See Also

      - SetMeasure() - Sets the parameters for a narrowband measurement
      - SetMeasureUser() - Sets the parameters for a wideband measurement
      */
	  static void ReadCalFactorsRF (const PinM& Pin, FloatM& Result);
	  
	      /**
      @par Synopsis
      
      - RF.ReadCalFactorsRF(Pin, Frequency, Result);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinM Pin }
           @cell{ I }
           @cell{ RF Pin }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @cell{ X }
           @emptycell
        @endrow
        @startrow
           @cell{ FloatM Frequency }
           @cell{ I }
           @cell{ RF frequency }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @cell{ X }
           @emptycell
        @endrow
        @startrow
           @cell{ FloatM Result }
           @cell{ O }
           @cell{ RF frequency calibration factor }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @cell{ X }
           @emptycell
        @endrow
      @endtable

      @par Description
      
      Returns a FloatM with the RF calibration factor for the frequency requested.
      
      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pin }
           @cell{ RF Pin }
        @endrow
        @startrow
           @cell{ Frequency }
           @cell{ RF frequency }
        @endrow
        @startrow
           @cell{ Result }
           @cell{ RF calibration factor for requested frequency }
        @endrow
      @endtable
      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      @par Examples

      @code
RF.DefineSetup("MySetup", MyMsrPins, RF_MEASURE);
RF.ResolveSetup("MySetup");
RF.SetMeasure(MyMsrPins, RF_SCALAR, -10dBm, 1.2GHz, 10kHz);
RF.Prepare();
FloatM Frequency(1.3GHz); // maybe we want to look at a frequency near the carrier
FloatM RFCalFactor;
RF.ReadCalFactorsRF(MyMsrPin, Frequency, RFCalFactor);
      @endcode

      @par See Also

      - SetMeasure() - Sets the parameters for a narrowband measurement
      - SetMeasureUser() - Sets the parameters for a wideband measurement
      */
	  
	  static void ReadCalFactorsRF (const PinM& Pin, const FloatM& Frequency, FloatM& Result); 
      /**
      @par Synopsis
      
      - RF.ReadCalFactorsNoise(Pin, NoiseCalFactorType, Frequency, Result);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinM Pin }
           @cell{ I }
           @cell{ RF Pin }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ @ref RFNoiseCalFactorTypeS NoiseCalFactorType }
           @cell{ I }
           @stackcell5{ #RF_CALFACTOR_NOISE_ENR,
                      #RF_CALFACTOR_NOISE_PCOLD,
                      #RF_CALFACTOR_NOISE_GAIN_BANDWIDTH,
                      #RF_CALFACTOR_NOISE_NFSYS,
                      #RF_CALFACTOR_NOISE_PORT_DSA }
           @stackcell5{ X,X,X,X,X }
           @stackcell5{ X,X,X,X,  }
           @emptycell
           @stackcell5{ X,X,X,X,X }
           @stackcell5{ X,X,X,X,X }
           @stackcell5{ V,V,V,V,V }
        @endrow
        @startrow
           @cell{ FloatS Frequency }
           @cell{ I }
           @cell{ Frequency in Hz }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ FloatM Result }
           @cell{ O }
           @cell{ Calibration factor }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
      @endtable

      @par Description
      
      Returns the requested noise calibration factor for the current noise measurement setup as described below.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pin }
           @cell{ RF Pin }
        @endrow
        @startrow
           @cell{ NoiseCalFactorType }
           @cell{ One of #RF_NOISE_CALFACTOR_TYPE: 
                    - #RF_CALFACTOR_NOISE_ENR - ENR of the source port in dB.
                    - #RF_CALFACTOR_NOISE_PCOLD - Cold noise power in W/Hz.
                    - #RF_CALFACTOR_NOISE_GAIN_BANDWIDTH - Gain bandwidth product (kBG).
                    - #RF_CALFACTOR_NOISE_NFSYS - Receiver noise figure in dB.
                    - #RF_CALFACTOR_NOISE_PORT_DSA - Source port DSA in dB. }
        @endrow
        @startrow
           @cell{ Frequency }
           @cell{ Frequency in Hz }
        @endrow
        @startrow
           @cell{ Result }
           @cell{ Noise calibration factor }
        @endrow
      @endtable
      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to
      set a parameter to a value that is outside of the range for the specified pins.

      - #ERR_INVALID_PARAMETER - An attempt is made to set
      a parameter to a value that is not valid for the specified pins.

      @par Examples

      @code
RF.DefineSetup ("MySetup", MySrcPins, RF_SOURCE_NOISE);
RF.DefineSetup ("MySetup", MyMsrPins, RF_MEASURE);
RF.ResolveSetup("MySetup");
RF.SetSourceNoise (MySrcPins, SrcFrequency);
RF.SetNoiseSource (MySrcPins, RF_NOISE_ON);
RF.SetMeasureNoiseYFactor (MyMsrPins, 2.4GHz, MySrcPins, 1);
RF.Prepare ();
FloatM NoiseCalFactor;
RF.ReadCalFactorsNoise (MyMsrPin, RF_CALFACTOR_NOISE_ENR, 2.4GHz, NoiseCalFactor);
      @endcode

      @par See Also

      - SetMeasureNoiseYFactor() - Setups a noise measurement using Y factor method.
      - SetMeasureNoiseTermination() - Setups a noise measurement using termination method.
      */
	  static void ReadCalFactorsNoise (const PinM& Pin, const RFNoiseCalFactorTypeS& NoiseCalFactorType, const FloatS& Frequency, FloatM& Result);
      /**
      @par Synopsis
      
      - RF.ReadCalFactors1PortVector(Pin, Frequency, Result);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinM Pin }
           @cell{ I }
           @cell{ RF Pin }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ FloatS Frequency }
           @cell{ I }
           @cell{ frequency }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ FloatM1D Result }
           @cell{ O }
           @cell{ vector 1 port calfactors }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
      @endtable

      @par Description
      
      Returns a FloatM1D array with 6 values (3 complex values) of vector 1 port calfactors.
      The user level is defined by SetMeasure1PortVector().

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pin }
           @cell{ RF Pin }
        @endrow
        @startrow
           @cell{ Frequency }
           @cell{ Calibration frequency }
        @endrow
        @startrow
           @cell{ Result }
           @cell{ CalValues[0] = e00 (Directivity)\, Real @newline         
                  CalValues[1] = e00 (Directivity)\, Imaginary @newline         
                  CalValues[2] = e11 (Port Match)\, Real @newline     
                  CalValues[3] = e11 (Port Match)\, Imaginary @newline         
                  CalValues[4] = e10e01 (Reflection Tracking)\, Real @newline    
                  CalValues[5] = e10e01 (Reflection Tracking)\, Imaginary }
        @endrow
      @endtable
      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to
      set a parameter to a value that is outside of the range for the specified pins.

      @par Examples

      @code
RF.DefineSetup ("MySetup", MyMsrPins, RF_MEASURE_VECTOR);
RF.ResolveSetup("MySetup");
RF.SetMeasure1PortVector (MyMsrPins, -10.0dBm, 2.4GHz, 10kHz, 3);
RF.Prepare();
FloatM1D Vector1PortCalFactors;      
RF.ReadCalFactors1PortVector (MyMsrPin, MyFrequency, Vector1PortCalFactors);
      @endcode

      @par See Also

      - SetMeasure1PortVector() - Sets the parameters for a 1 port vector measurement
      */
	  static void ReadCalFactors1PortVector (const PinM& Pin, const FloatS& Frequency, FloatM1D& Result);


      /**
      @par Synopsis
      
      - RF.ReadCalFactors1PortSwept(Pin, Frequency, Result);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinM Pin }
           @cell{ I }
           @cell{ RF Pin }
           @cell{ X }
           @emptycell
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ FloatS Frequency }
           @cell{ I }
           @cell{ frequency }
           @cell{ X }
           @emptycell
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ FloatM1D Result }
           @cell{ O }
           @cell{ vector 1 port calfactors }
           @cell{ X }
           @emptycell
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ V }
        @endrow
      @endtable

      @par Description
      
      Returns a FloatM1D array with 6 values (3 complex values) of vector 1 port calfactors.
      Requires SetMeasure1PortSwept() to be called beforehand to establish user level and measure frequency plan.
      
      (Reddragon only) The version that takes no input frequency will return a FloatM1D with all the calfactors used in the setup, paired with their corresponding RF frequencies:
      
      Result = [startFreq, 6 calfactors for startFreq, freq2, 6 calfactors for freq2, ..., stopFreq, 6 calfactors for stopFreq]

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pin }
           @cell{ RF Pin }
        @endrow
        @startrow
           @cell{ Frequency }
           @cell{ Calibration frequency }
        @endrow
        @startrow
           @cell{ Result }
           @cell{ CalValues[0] = e00 (Directivity)\, Real@newline         
                CalValues[1] = e00 (Directivity)\, Imaginary@newline         
                CalValues[2] = e11 (Port Match)\, Real    @newline     
                CalValues[3] = e11 (Port Match)\, Imaginary@newline         
                CalValues[4] = e10e01 (Reflection Tracking)\, Real@newline    
                CalValues[5] = e10e01 (Reflection Tracking)\, Imaginary }
        @endrow
      @endtable
      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to
      set a parameter to a value that is outside of the range for the specified pins.

      @par Examples

      @code
RF.DefineSetup ("MySetup", MyMsrPins, RF_MEASURE_SWEPT);
RF.ResolveSetup("MySetup");	   
RF.SetMeasure1PortSwept (MyMsrPins, -10.0dBm, 3.2GHz, 3.5GHz, 500kHz);
RF.Prepare();	   
FloatM1D Swept1PortCalFactors;	   
RF.ReadCalFactors1PortSwept (MyMsrPin, MyFrequency, Swept1PortCalFactors); 
      @endcode

      @par See Also

	  - <i>SetMeasure1PortSwept() - </i>Sets the parameters for a 1 
	    port swept S-Parameter measurement
      */
	  static void ReadCalFactors1PortSwept (const PinM& Pin, const FloatS& Frequency, FloatM1D& Result);

    	 static void ReadCalFactors1PortSwept (const PinM& Pin, FloatM1D& Result);
      /**
      @par Synopsis
      
      - RF.ReadCalFactorsIF(Pin, Result);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinM Pin }
           @cell{ I }
           @cell{ RF Pin }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ FloatM1D Result }
           @cell{ O }
           @cell{ IF frequency calibration factors }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
      @endtable

      @par Description
      
      Returns a FloatM1D of the 128 IF frequency response calibration factors with its corresponding frequencies.
      The odd indexes will have the frequency in Hz and the even indexes will have the corresponding calfactor in dBm.
      
      So, [0]=f1, [1]=cf1, [2]=f2, [3]=cf2, ..., [254]=f128, [255]=cf128.
      
      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pin }
           @cell{ RF Pin }
        @endrow
        @startrow
           @cell{ Result }
           @cell{ 128 IF frequency calibration factors }
        @endrow
      @endtable
      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      @par Examples

      @code
RF.DefineSetup("MySetup", MyMsrPins, RF_MEASURE);
RF.ResolveSetup("MySetup");
RF.SetMeasure(MyMsrPins, RF_SCALAR, -10dBm, 1.2GHz, 10kHz);
RF.Prepare();
FloatM1D IFCalFactors;
RF.ReadCalFactorsIF(MyMsrPin, IFCalFactors);
      @endcode

      @par See Also

      - SetMeasure() - Sets the parameters for a narrowband measurement
      - SetMeasureUser() - Sets the parameters for a wideband measurement
      */

	  static void ReadCalFactorsIF (const PinM& Pin, FloatM1D& Result);
      /**
      @par Synopsis
      
      - RF.ReadCalFactorsIF(Pin, Frequency, Result);
      - RF.ReadCalFactorsIF(Pin, Frequencies, Result);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinM Pin }
           @cell{ I }
           @cell{ RF Pin }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ FloatM1D Frequencies }
           @cell{ I }
           @cell{ IF frequency list }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ FloatM1D Result }
           @cell{ O }
           @cell{ IF frequency calibration factors }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
      @endtable

      @par Description
      
      Returns a FloatM1D with the IF calibration factor for each frequency in the list.
      
      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pin }
           @cell{ RF Pin }
        @endrow
        @startrow
           @cell{ Frequencies }
           @cell{ List of IF frequencies }
        @endrow
        @startrow
           @cell{ Result }
           @cell{ IF calibration factor for each frequency }
        @endrow
      @endtable
      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      @par Examples

      @code
RF.DefineSetup("MySetup", MyMsrPins, RF_MEASURE);
RF.ResolveSetup("MySetup");
RF.SetMeasure(MyMsrPins, RF_SCALAR, -10dBm, 1.2GHz, 10kHz);
RF.Prepare();
FloatM1D Frequencies(1, 10); // to be populated by user
FloatM1D IFCalFactors;
RF.ReadCalFactorsIF(MyMsrPin, Frequencies, IFCalFactors);
      @endcode

      @par See Also

      - SetMeasure() - Sets the parameters for a narrowband measurement
      - SetMeasureUser() - Sets the parameters for a wideband measurement
      */
		static void ReadCalFactorsIF (const PinM& Pin, const FloatM& Frequency, FloatM& Result);
      /** See @ref ReadCalFactorsIF(const PinM& Pin, const FloatM& Frequency, FloatM& Result) */
		static void ReadCalFactorsIF (const PinM& Pin, const FloatM1D& Frequencies, FloatM1D& Result);

      /**
      @par Synopsis
      
      - RF.ReadCalFactorsIF(Pin, Frequency, Bandwidth, Result);
      - RF.ReadCalFactorsIF(Pin, Frequencies, Bandwidth, Result);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinM Pin }
           @cell{ I }
           @cell{ RF Pin }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ FloatM1D Frequencies }
           @cell{ I }
           @cell{ IF frequency list }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ FloatM1D Bandwidth }
           @cell{ I }
           @cell{ Resolution bandwidth list }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ FloatM1D Result }
           @cell{ O }
           @cell{ IF frequency calibration factors }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
      @endtable

      @par Description
      
      Returns a FloatM1D with the sum of the power over the bandwidth centered on the frequency for each frequency/bandwidth pair.
      
      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pin }
           @cell{ RF Pin }
        @endrow
        @startrow
           @cell{ Frequencies }
           @cell{ List of IF frequencies }
        @endrow
        @startrow
           @cell{ Bandwidth }
           @cell{ List of resolution bandwidths }
        @endrow
        @startrow
           @cell{ Result }
           @cell{ Sum of power for each frequency/bandwidth pair }
        @endrow
      @endtable
      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      @par Examples

      @code
RF.DefineSetup("MySetup", MyMsrPins, RF_MEASURE);
RF.ResolveSetup("MySetup");
RF.SetMeasure(MyMsrPins, RF_SCALAR, -10dBm, 1.2GHz, 10kHz);
RF.Prepare();
FloatM1D Frequencies(1, 10); // to be populated by user
FloatM1D Bandwidth(1, 10); // to be populated by user
FloatM1D IFCalFactors;
RF.ReadCalFactorsIF(MyMsrPin, Frequencies, Bandwidths, IFCalFactors);
      @endcode

      @par See Also

      - SetMeasure() - Sets the parameters for a narrowband measurement
      - SetMeasureUser() - Sets the parameters for a wideband measurement
      */
		static void ReadCalFactorsIF (const PinM& Pin, const FloatM& Frequency, const FloatM& Bandwidth, FloatM& Result);
      /** See @ref ReadCalFactorsIF(const PinM& Pin, const FloatM& Frequency, const FloatM& Bandwidth, FloatM& Result) */
		static void ReadCalFactorsIF (const PinM& Pin, const FloatM1D& Frequencies, const FloatM1D& Bandwidths, FloatM1D& Result);
      /**
      @par Synopsis
      
      - RF.ReadCalFactors2PortVector(Pin1, Pin2, Frequency, Result);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinM Pin1 }
           @cell{ I }
           @cell{ RF Pin }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ PinM Pin2 }
           @cell{ I }
           @cell{ RF Pin }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ FloatS Frequency }
           @cell{ I }
           @cell{ Frequency in Hz }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ FloatM1D Result }
           @cell{ O }
           @cell{ Calfactors }
           @cell{ X }
           @cell{ X }
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
      @endtable

      @par Description
      
      Returns a FloatM1D array with 24 values (12 complex values) of vector 2 port calfactors.
      The user level is defined by SetMeasure2PortVector().

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pin1 }
           @cell{ RF pin }
        @endrow
        @startrow
           @cell{ Pin2 }
           @cell{ RF Pin }
        @endrow
        @startrow
           @cell{ Frequency }
           @cell{ Calibration frequency }
        @endrow
        @startrow
           @cell{ Result }
           @cell{ CalValues[0] = e00 (Port-1 Directivity)\, Real@newline
                CalValues[1] = e00 (Port-1 Directivity)\, Imaginary@newline
                CalValues[2] = e11 (Port-1 Match)\, Real@newline
                CalValues[3] = e11 (Port-1 Match)\, Imaginary@newline
                CalValues[4] = e10e01 (Port-1 Reflection Tracking)\, Real@newline
                CalValues[5] = e10e01 (Port-1 Reflection Tracking)\, Imaginary@newline
                CalValues[6] = e33 (Port-2 Directivity)\, Real@newline
                CalValues[7] = e33 (Port-2 Directivity)\, Imaginary@newline
                CalValues[8] = e11r (Port-2 Match)\, Real@newline
                CalValues[9] = e11r (Port-2 Match)\, Imaginary@newline
                CalValues[10] = e23e32 (Port-2 Reflection Tracking)\, Real@newline
                CalValues[11] = e23e32 (Port-2 Reflection Tracking)\, Imaginary@newline
                CalValues[12] = e30 (Port-1 Leakage)\, Real@newline
                CalValues[13] = e30 (Port-1 Leakage)\, Imaginary@newline
                CalValues[14] = e03 (Port-2 Leakage)\, Real@newline
                CalValues[15] = e03 (Port-2 Leakage)\, Imaginary@newline
                CalValues[16] = e22 (Port-2 Match with respect to Port-1)\, Real@newline
                CalValues[17] = e22 (Port-2 Match with respect to Port-1)\, Imaginary@newline
                CalValues[18] = e10e32 (Transmission Tracking with respect to Port-1)\, Real@newline
                CalValues[19] = e10e32 (Transmission Tracking with respect to Port-1)\, Imaginary@newline
                CalValues[20] = e22r (Port-1 Match with respect to Port-2)\, Real@newline
                CalValues[21] = e22r (Port-1 Match with respect to Port-2)\, Imaginary@newline
                CalValues[22] = e23e01 (Transmission Tracking with respect to Port-2)\, Real@newline
                CalValues[23] = e23e01 (Transmission Tracking with respect to Port-2)\, Imaginary
                 }
        @endrow
      @endtable
      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

      - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to
      set a parameter to a value that is outside of the range for the specified pins.

      @par Examples

      @code
RF.DefineSetup ("MySetup", MyMsrPins1, MyMsrPins2, RF_MEASURE_VECTOR, RF_GEN_SPLIT_VECTOR);
RF.ResolveSetup("MySetup");
RF.SetMeasure2PortVector (MyMsrPins1, MyMsrPins2, -10.0dBm, 2.4GHz, 10.0kHz, 3);
RF.Prepare();
FloatM1D Vector2PortCalFactors;      
RF.ReadCalFactors2PortVector (MyMsrPin1, MyMsrPin2, MyFrequency, Vector2PortCalFactors);
      @endcode

      @par See Also

      - SetMeasure2PortVector() - Sets the parameters for a 2 port vector measurement
      */
	  static void ReadCalFactors2PortVector (const PinM& Pin1, const PinM& Pin2, const FloatS& Frequency, FloatM1D& Result);
	  /**
	  @par Synopsis

	  - RF.ReadCalFactors2PortSwept(Pin1, Pin2, Frequency, Result);

	  @starttable
		@startrow
		   @header{ Argument }
		   @header{ In/Out }
		   @header{ Acceptable Values }
		   @stackheaderDragonRF
		   @stackheaderRF16
		   @stackheaderRFNH
		   @stackheaderRaven
		   @stackheaderRedDragon
		   @stackheaderHMM
		@endrow
		@startrow
		   @cell{ PinM Pin1 }
		   @cell{ I }
		   @cell{ RF Pin }
		   @cell{ X }
		   @cell{ X }
		   @emptycell
		   @emptycell
		   @cell{ X }
		   @cell{ X }
		@endrow
		@startrow
		   @cell{ PinM Pin2 }
		   @cell{ I }
		   @cell{ RF Pin }
		   @cell{ X }
		   @emptycell
		   @emptycell
		   @emptycell
		   @cell{ X }
		   @cell{ X }
		@endrow
		@startrow
		   @cell{ FloatS Frequency }
		   @cell{ I }
		   @cell{ Frequency in Hz }
		   @cell{ X }
		   @emptycell
		   @emptycell
		   @emptycell
		   @cell{ X }
		   @cell{ V }
		@endrow
		@startrow
		   @cell{ FloatM1D Result }
		   @cell{ O }
		   @cell{ Calfactors }
		   @cell{ X }
		   @emptycell
		   @emptycell
		   @emptycell
		   @cell{ X }
		   @cell{ V }
		@endrow
	  @endtable

	  @par Description

	  Returns a FloatM1D array with 24 values (12 complex values) of swept S-Parameter 2 port calfactors. 
      Requires SetMeasure2PortSwept() to be called beforehand to establish user level and measure frequency plan.
      
      (Reddragon only) The version that takes no input frequency will return a FloatM1D with all the calfactors used in the setup, paired with their corresponding RF frequencies:
      
      Result = [startFreq, 24 calfactors for startFreq, freq2, 24 calfactors for freq2, ..., stopFreq, 24 calfactors for stopFreq]

	  @starttable
		@startrow
		   @header{ Argument }
		   @header{ Description }
		@endrow
		@startrow
		   @cell{ Pin1 }
		   @cell{ RF pin }
		@endrow
		@startrow
		   @cell{ Pin2 }
		   @cell{ RF Pin }
		@endrow
		@startrow
		   @cell{ Frequency }
		   @cell{ Calibration frequency }
		@endrow
		@startrow
		   @cell{ Result }
		   @cell{ CalValues[0] = e00 (Port-1 Directivity)\, Real@newline
				CalValues[1] = e00 (Port-1 Directivity)\, Imaginary@newline
				CalValues[2] = e11 (Port-1 Match)\, Real@newline
				CalValues[3] = e11 (Port-1 Match)\, Imaginary@newline
				CalValues[4] = e10e01 (Port-1 Reflection Tracking)\, Real@newline
				CalValues[5] = e10e01 (Port-1 Reflection Tracking)\, Imaginary@newline
				CalValues[6] = e33 (Port-2 Directivity)\, Real@newline
				CalValues[7] = e33 (Port-2 Directivity)\, Imaginary@newline
				CalValues[8] = e11r (Port-2 Match)\, Real@newline
				CalValues[9] = e11r (Port-2 Match)\, Imaginary@newline
				CalValues[10] = e23e32 (Port-2 Reflection Tracking)\, Real@newline
				CalValues[11] = e23e32 (Port-2 Reflection Tracking)\, Imaginary@newline
				CalValues[12] = e30 (Port-1 Leakage)\, Real@newline
				CalValues[13] = e30 (Port-1 Leakage)\, Imaginary@newline
				CalValues[14] = e03 (Port-2 Leakage)\, Real@newline
				CalValues[15] = e03 (Port-2 Leakage)\, Imaginary@newline
				CalValues[16] = e22 (Port-2 Match with respect to Port-1)\, Real@newline
				CalValues[17] = e22 (Port-2 Match with respect to Port-1)\, Imaginary@newline
				CalValues[18] = e10e32 (Transmission Tracking with respect to Port-1)\, Real@newline
				CalValues[19] = e10e32 (Transmission Tracking with respect to Port-1)\, Imaginary@newline
				CalValues[20] = e22r (Port-1 Match with respect to Port-2)\, Real@newline
				CalValues[21] = e22r (Port-1 Match with respect to Port-2)\, Imaginary@newline
				CalValues[22] = e23e01 (Transmission Tracking with respect to Port-2)\, Real@newline
				CalValues[23] = e23e01 (Transmission Tracking with respect to Port-2)\, Imaginary
				 }
		@endrow
	  @endtable
	  @par Errors

	  - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

	  - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to
	  set a parameter to a value that is outside of the range for the specified pins.

	  @par Examples

	  @code
RF.DefineSetup ("MySetup", MyMsrPins1, MyMsrPins2, RF_MEASURE_SWEPT);
RF.ResolveSetup("MySetup");
// . . .
RF.SelectSetup ("MySetup");
RF.SetMeasure2PortSwept (MyMsrPins1, MyMsrPins2, -10.0dBm, 2.4GHz, 2.5GHz, 500kHz);
RF.Prepare();	   
FloatM1D Swept2PortCalFactors;	   
RF.ReadCalFactors2PortSwept (MyMsrPin1, MyMsrPin2, MyFrequency, Swept2PortCalFactors); 
	  @endcode

	  @par See Also

	  - <i>SetMeasure2PortSwept() - </i>Sets the parameters for a 2 
	    port swept S-Parameter measurement
	  */
	  static void ReadCalFactors2PortSwept (const PinM& Pin1, const PinM& Pin2, const FloatS& Frequency, FloatM1D& Result);
	  
      static void ReadCalFactors2PortSwept (const PinM& Pin1, const PinM& Pin2, FloatM1D& Result);

	  /** 
	  @par Synopsis

	  - RF.SetPhaseNoiseOptimization(Pin, Mode);

	  @starttable
		@startrow
		   @header{ Argument }
		   @header{ In/Out }
		   @header{ Acceptable Values }
		   @stackheaderDragonRF
		   @stackheaderRF16
		   @stackheaderRFNH
		   @stackheaderRaven
		   @stackheaderRedDragon
		   @stackheaderHMM
		@endrow
		@startrow
		   @cell{ PinML Pins }
		   @cell{ I }
		   @cell{ RF Pin }
		   @emptycell
		   @emptycell
		   @cell{ X }
		   @emptycell
		   @emptycell
		   @emptycell
		@endrow
		@startrow
		   @cell{ @ref RFPhaseNoiseOptimizationModeS Mode }
		   @cell{ I }
	       @stackcell2{ #RF_PHASE_NOISE_BEST_WIDE_OFFSET,
	    			  #RF_PHASE_NOISE_BEST_CLOSE_IN }
		   @emptycell
		   @emptycell
		   @stackcell2{ X,X }
		   @emptycell
		   @emptycell
		   @emptycell
		@endrow
	  @endtable

	  @par Description

	  Sets the Phase Noise Optimization Mode. 

	  @starttable
		@startrow
		   @header{ Argument }
		   @header{ Description }
		@endrow
		@startrow
		   @cell{ Pins }
		   @cell{ Pin group consisting of RF pins. }
		@endrow
		@startrow
		   @cell{ Mode }
	       @cell{ Phase Noise Optimization Mode:
	    	- #RF_PHASE_NOISE_BEST_WIDE_OFFSET
			- #RF_PHASE_NOISE_BEST_CLOSE_IN}
		@endrow
	  @endtable
	  @par Errors

	  - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

	  - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to
	  set a parameter to a value that is outside of the range for the specified pins.

	  @par Examples

	  @code
	    RF.DefineSetup ("MySetup", MyMsrPins, RF_MEASURE);
	    RF.SetPhaseNoiseOptimization (MyMsrPins, RF_PHASE_NOISE_BEST_CLOSE_IN);
	  @endcode

	  @par See Also

	  - <i>GetPhaseNoiseOptimization() - </i>Gets the Phase Noise 
	    Optimization Mode
	  */
	  static void SetPhaseNoiseOptimization (const PinML& Pin, const RFPhaseNoiseOptimizationModeS& Mode);
	  static void SetPhaseNoiseOptimization (const PinML& Pin, const RFPhaseNoiseOptimizationModeM1D& Mode);
	  /** 
	  @par Synopsis

	  - RF.GetPhaseNoiseOptimization(Pin);

	  @starttable
		@startrow
		   @header{ Argument }
		   @header{ In/Out }
		   @header{ Acceptable Values }
		   @stackheaderDragonRF
		   @stackheaderRF16
		   @stackheaderRFNH
		   @stackheaderRaven
		   @stackheaderRedDragon
		   @stackheaderHMM
		@endrow
		@startrow
		   @cell{ PinML Pins }
		   @cell{ I }
		   @cell{ RF Pin }
		   @emptycell
		   @emptycell
		   @cell{ X }
		   @emptycell
		   @emptycell
		   @emptycell
		@endrow
	  @endtable

	  @par Description

	  Gets the Phase Noise Optimization Mode. 

	  @starttable
		@startrow
		   @header{ Argument }
		   @header{ Description }
		@endrow
		@startrow
		   @cell{ Pins }
		   @cell{ RF pin }
		@endrow
	  @endtable
	  @par Errors

	  - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.
	  @par Examples

	  @code
	    RF.DefineSetup ("MySetup", MyMsrPins, RF_MEASURE);
	    RF.SetPhaseNoiseOptimization (MyMsrPins,RF_PHASE_NOISE_BEST_CLOSE_IN);
	    RFPhaseNoiseOptimizationModeM mode;
	    mode = RF.GetPhaseNoiseOptimization (MyMsrPins);
	  @endcode

	  @par See Also

	  - <i>SetPhaseNoiseOptimization() - </i>Sets the Phase Noise 
	    Optimization Mode
	  */
	  static RFPhaseNoiseOptimizationModeM GetPhaseNoiseOptimization (const PinM& Pin);
	  static RFPhaseNoiseOptimizationModeM1D GetPhaseNoiseOptimization (const PinML& Pin);
	  /** @} */
     





      // constraints
      //static void GetConstraints (const PinML& Pins pins, RF_CONSTR constraint, IntS1D& maxConstraint, IntS1D& minConstraint);
      //static void GetConstraints (const PinML& Pins pins, RF_CONSTR constraint, UnsignedS1D& maxConstraint, UnsignedS1D& minConstraint);
      //static void GetConstraints (const PinML& Pins pins, RF_CONSTR constraint, FloatS1D& maxConstraint, FloatS1D& minConstraint);

      /** @addtogroup RF_USER_CAL
        @{
        */
      /**
      @par Synopsis

      - RF.AddCalFrequency(FileName, SetupMode, Pin1, Frequency)
      - RF.AddCalFrequency(FileName, SetupMode, Pin1, Pin2, Frequency)
      - RF.AddCalFrequency(FileName, SetupMode, Pin1, Pin2, Frequency, Level)

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
	@endrow
        @startrow
           @cell{ StringS FileName }
           @cell{ I }
           @cell{  }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ @ref RFCalSetupModeS Mode }
           @cell{ I }
           @cell{  }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ UnsignedS Port1 }
           @cell{ I }
           @cell{  }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ UnsignedS Port2 }
           @cell{ I }
           @cell{  }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ FloatS Frequency }
           @cell{ I }
           @cell{  }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
        @startrow
           @cell{ FloatS Level }
           @cell{ I }
           @cell{  }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
      @endtable

      @par Description

      This API allows the creation of a calibration configuration
      file from within program code.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ File Name }
           @cell{ Name of the focus cal file .csv }
        @endrow
        @startrow
           @cell{ RFCalSetupMode }
           @cell{ One of #RF_CAL_SETUP_MODE:
                - #RF_CAL_SETUP_MODE_SOURCE
                - #RF_CAL_SETUP_MODE_MEASURE
                - #RF_CAL_SETUP_MODE_NOISE
                - #RF_CAL_SETUP_MODE_VECTOR }
        @endrow
        @startrow
           @cell{ Port1 }
           @cell{ Applicable Port }
        @endrow
        @startrow
           @cell{ Port2 }
           @cell{ 2nd Ports argument - Required for VECTOR }
        @endrow
        @startrow
           @cell{ Frequency }
           @cell{ Frequency to calibrate. }
        @endrow
        @startrow
           @cell{ Level }
           @cell{ Level to calibrate to. }
        @endrow
      @endtable

      @par Errors

      None.

      @par Examples

      @code
RF.AddCalFrequency(StringS("FocusFrequency_Measure_100MHz.csv"), RF_CAL_SETUP_MODE_MEASURE, RF_PORT_ALL, 100e6);
for (int index=0; index<=32; index++)
{
RF.AddCalFrequency(StringS("FocusFrequency_Vector_100MHz.csv"), RF_CAL_SETUP_MODE_VECTOR, index, 100e6);
}
      @endcode

      @par See Also

      - <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=DragonRF&topic=section_RFCalSetup">RF Calibration Setup</a>.

      */
      static void AddCalFrequency(const StringS& FileName, const RFCalSetupModeS& Mode, const UnsignedS& Port1, const FloatS& Frequency );
      /** See @ref AddCalFrequency() */
      static void AddCalFrequency(const StringS& FileName, const RFCalSetupModeS& Mode, const UnsignedS& Port1, const UnsignedS& Port2, const FloatS& Frequency );
      /** See @ref AddCalFrequency() */
static void AddCalFrequency(const StringS& FileName, const RFCalSetupModeS& Mode, const UnsignedS& Port1, const UnsignedS& Port2, const FloatS& Frequency, const FloatS& Level );
 /** @cond OMIT */
static void DriverCommand(const StringS& command);
/** @endcond */

	  /** @} */

      /** @addtogroup RF_USER_CAL
        @{
        */
      /**
      @par Synopsis

     - RF.SetUserCal (RFUserCal uCalObject);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ RFUserCal object }
           @cell{ I }
           @cell{ valid RFUserCal object }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
      @endtable

      @par Description

     Sets an RFUserCal object to be used with the current *
     configuration.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
          @cell{ RFUserCal }
          @cell{ RFUserCal object to be used }
        @endrow
      @endtable

      @par Errors

      None.

      @par Examples

      @code
RFUserCal calObj(MyPins);
calObj.Load("/calFiles/");
RF.SetUserCal(calObj);
      @endcode

      @par See Also
*/

	static void SetUserCal (RFUserCal& data);
	/** @} */


/** @addtogroup RF_USER_CAL
        @{
        */
      /**
      @par Synopsis

      - RF.ClearUserCal (); 

      @starttable
        @startrow
           @header{ }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ Supported: }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
           @cell{ V }
        @endrow
      @endtable

      @par Description

     Removes the current RFUserCal object used in the configuration.

      @par Errors

      None.

      @par Examples

      @code
RFUserCal calObj(MyPins);
calObj.Load("/calFiles/");
RF.SetUserCal(calObj); //object is loaded
RF.ClearUserCal(); //and now its gone
      @endcode

      
*/
	static void ClearUserCal ();
	/** @} */

	static void SetModulationCalMode(const RFModulationCalModeS& Mode);
	
	/** @} */
      /** @addtogroup RF_MEAS_USER
      @{
      */

      /**
      @par Synopsis

      - void RF.SetDigitizerLOFrequency (Pins, Frequency);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ RF pins }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @cell{ X }
           @emptycell
        @endrow
        @startrow
           @cell{ FloatM Frequency }
           @cell{ I }
           @cell{ Downconversion frequency of the DDC }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @cell{ X }
           @emptycell
        @endrow
      @endtable

      @par Description

      Sets the LO frequency of the digital downconverter.
              
      @note
      This is intended for use as a way to quickly change measure frequency when using the ddc. This will cause relative phase 
      between digitzer channel to lose sync, and calfactors will not be adjusted based on the frequency shift.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ Pin group consisting of RF pins }
        @endrow
        @startrow
           @cell{ Frequency }
           @cell{ Frequency of the Digital Downconverter LO in Hz. }
        @endrow
      @endtable

      @par Context

      Pins have to be part of the current setup. To be used after a
      call to @ref SetDigitizer() and @ref Prepare().

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.


      @par See Also

      - SetDigitizer() - Sets the digital parameters for an rf measurement
      - GetDigitizerLOFrequency() - Gets the current ddc LO frequency
      */
	static void SetDigitizerLOFrequency(const PinML& Pin, const FloatM &Frequency);
	
	  /**
      @par Synopsis
      
      - RF.SetWidebandIQMode(mode);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ BoolS mode }
           @cell{ I }
           @cell{ true/false }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @cell{ V }
           @emptycell
        @endrow
      @endtable

      @par Description
      
      Manually set wideband IQ mode on/off, no return value. 
      
      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ BoolS }
           @cell{ A boolean value to turn wideband IQ mode on/off }
        @endrow
      @endtable
      */
	static void SetWidebandIQMode(const BoolS& mode); 
	
      /**
      @par Synopsis
      
      - RF.GetWidebandIQMode(mode);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ BoolS }
           @cell{ O }
           @cell{ true if wideband IQ mode on, otherwise false }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @cell{ V }
           @emptycell
        @endrow
      @endtable

      @par Description
      
      Gets Wideband IQ mode from generator, reads back from function in generator class.  
      
      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ BoolS }
           @cell{ A pass by reference value, gets back wideband IQ mode. }
        @endrow
      @endtable
      */
    static void GetWidebandIQMode(BoolS& mode); 



    /**
      @par Synopsis
      
      - RF.SetAttenUser(pin, attenuation);


      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderPortExp
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinM Pins }
           @cell{ I }
           @cell{ RF pins }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @cell{ X }
           @emptycell
        @endrow
        @startrow
           @cell{ FloatM Attenuation }
           @cell{ I }
           @cell{ Attenuation to program the DSA of given pin, in dB. }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @cell{ X }
           @emptycell
        @endrow
      @endtable

      @par Description
      
      (Only currently supported with Reddragon + Port Expander instruments, using ports RF33 to RF64)
      
      Sets the expected attenuation for the pin's digital step attenuator in the next source or measure call.
      
      This API must be called before SetSource() or SetMeasure(), so that the driver can account for this attenuation and still provide or expect the user level at DUT. Calling
      this API does not update the hardware- only in the next SetSource() or SetMeasure() call does the attenuator setting actually change.
      
      This DSA is defaulted to 0dB in mux-path source and scalar measure. If sourcing with the PORTEXP split path, then these user DSA values are ignored, as the driver will select 
      the necessary DSA settings to provide the specified user levels for each port at DUT.
      
      This DSA operates in 0.5dB steps, and its maximum attenuation is 31.5dB. If the value used is not a multiple of 0.5, the driver will round the user value to the closest DSA step.
      
      Whenever an RF setup is selected via RF.SelectSetup(), these cached Atten User levels for all ports are reset back to 0.0dB.
      
      This API only works with Port Expander ports RF33 to RF64, but to facilitate using Reddragon and Port Expander pins in the same setup, this API accepts 0.0dB for 
      non-Port Expander pins.
      
      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ FloatM }
           @cell{ Attenuation value in dB to program the digital step attenuator provided with the PORTEXP port. Maximum attenuation is 31.5dB.}
        @endrow
      @endtable
      
            @par Examples

      @code
      RF.DefineSetup ("MySetup", MySrcPin, RF_SOURCE_CW);
      RF.ResolveSetup("MySetup");
      RF.SelectSetup("MySetup");
      RF.SetAttenUser(MySrcPin, 5dB);
      RF.SetSource (MySrcPin, 0.0dBm, 2.4GHz); // result is still 0dBm at DUT, but 5dB attenuation applied with user DSA
      @endcode
      
      */
    static void SetAttenUser(const PinML& Pin, const FloatM& Attenuation);
    static void SetAttenUser(const PinML& Pin, const FloatM1D& Attenuation);
    
        /**
      @par Synopsis
      
      - RF.GetAttenUser(pin);


      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
           @stackheaderPortExp
           @stackheaderHMM
        @endrow
        @startrow
           @cell{ PinM Pins }
           @cell{ I }
           @cell{ RF pins }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @cell{ X }
           @emptycell
        @endrow
      @endtable

      @par Description
      
      (Only currently supported with Reddragon + Port Expander instruments, using ports RF33 to RF64)
      
      Gets back the currently cached User DSA value for given pin, as set by SetAttenUser(). 
      
      If a different RF setup is selected than the one active during the last SetAttenUser call, the next source or measure call
      will disregard the previous setup's values and reset all cached User Atten levels back to 0.0dB.
      
      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ FloatM }
           @cell{ Attenuation value in dB to program the digital step attenuator provided with the PORTEXP port. Maximum attenuation is 31.5dB.}
        @endrow
      @endtable
      
      @par Examples

      @code
      RF.DefineSetup ("MySetup", MySrcPin, RF_SOURCE_CW);
      RF.ResolveSetup("MySetup");
      RF.SelectSetup("MySetup");
      RF.SetAttenUser(MySrcPin, 5dB);
      RF.SetSource (MySrcPin, 0.0dBm, 2.4GHz); // result is still 0dBm at DUT, but 5dB attenuation applied with DSA
      FloatM myUserDSA = RF.GetAttenUser(MySrcPin); //myUserDSA = 5dB
      @endcode
      
      */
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


  extern  UTL_RF RF;        /**< Instantiated class for @ref RFAPIs "RF.*" driver API calls */ 
}

#endif // _RF_H_
