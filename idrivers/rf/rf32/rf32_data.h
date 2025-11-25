//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// rf32_data.h
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2011-02-04 jfulco 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#ifndef RF32_DATA_H
#define RF32_DATA_H

#include "../diag/UTLRFCommon.h"
#include "rf32_common.h"

namespace UTL
{

  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // TYPE Definitions
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  typedef std::set<double, std::less<double> > DoubleSet;

  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // CONSTANTS
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // DELAYS
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // delay for connections involving coaxial relay switches
  static const double RF32_DELAY_COAXIAL_RELAY_SWITCH  = 100e-3;

  // delay for switching rf source on and off 
  static const double RF32_DELAY_RF_SOURCE_RELAY       =  20e-3;

  // delay for switching noise source on and off
  static const double RF32_DELAY_RF_NOISE_SOURCE_RELAY =   5e-3;

  // delay for any non-generator event switching event 
  static const double RF32_DELAY_NON_GENERATOR_EVENT   =   1e-3;

  // delay for any source generator switching event 
  static const double RF32_DELAY_SRC_GENERATOR_EVENT   =   0.4e-3;

  // delay for any measure generator switching event
  static const double RF32_DELAY_MSR_GENERATOR_EVENT   =   3e-3;

  // delay for pa gain control
  static const double RF32_DELAY_PA_GAIN_CONTROL       =   1e-3;

  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // SOURCE
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // # of frequencies for source path
  const unsigned int RF32_SOURCE_FREQUENCIES = 31;

  // # levels per frequency for source path
  const unsigned short RF32_SOURCE_LEVELS = 16;
  
  //Source Min Level
  static const double RF32_SOURCE_MIN_LEVEL = -173.9;
    
  //Source Max Level
  static const double RF32_SOURCE_MAX_LEVEL = 19.0;
  
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // SCALAR MEASURE
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // # of resolution bandwidths
  const unsigned short RF32_RESOLUTION_BANDWIDTHS = 8;

  // # of frequencies for scalar measure
  const unsigned short RF32_SCALAR_MEASURE_FREQUENCIES = 6;

  // # of levels for scalar measure
  const unsigned short RF32_SCALAR_MEASURE_LEVELS = 8;

  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // NOISE MEASURE
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // sample rate for noise measure
  static const double RF32_NOISE_SAMPLE_RATE = 24.576e6;

  // # of samples for noise measure
  static const unsigned int RF32_NOISE_SAMPLES = 4096;

	// noise bandwidth
	static const double RF32_NOISE_BANDWIDTH = RF32_NOISE_SAMPLE_RATE / (double)RF32_NOISE_SAMPLES;

	// first bin
	static const unsigned int RF32_NOISE_FIRST_BIN = 500;// 500;

	// last bin
	static const unsigned int RF32_NOISE_LAST_BIN = 1166;

	// LO offset for noise measure
	static const double RF32_NOISE_LO_OFFSET = 4.998e6;

	// LO offset bin
	static unsigned int RF32_NOISE_LO_OFFSET_INDEX = (static_cast<unsigned int>(static_cast<int>(RF32_NOISE_LO_OFFSET / RF32_NOISE_BANDWIDTH))) - RF32_NOISE_FIRST_BIN;

	// frequency range
	static const double RF32_NOISE_FREQUENCY_RANGE = (RF32_NOISE_LAST_BIN - RF32_NOISE_FIRST_BIN) * RF32_NOISE_BANDWIDTH;

	// # of spur bins to be removed (FIX)
	static const unsigned int RF32_NOISE_SPUR_LIMIT = 256;

  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // VECTOR MEASURE
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // # of levels for vector measure
  constexpr unsigned short RF32_VECTOR_MEASURE_LEVELS = 3;

  // port module output dsa value for vector measurements
  constexpr double RF32_VECTOR_MEASURE_OUTPUT_DSA = 4.0;

  // diplexer cutoff frequency
  constexpr double RF32_VECTOR_DIPLEXER_FREQUENCY = 7e6;

  // filter type
  constexpr RF_FILTER_TYPE RF32_VECTOR_FILTER_TYPE = RF_FILTER_BAND_PASS;

  // filter cutoff frequency
  constexpr double RF32_VECTOR_FILTER_FREQUENCY = 1e6;

  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // DIGITIZER
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // max digitizer converter rate
  constexpr double RF32_DIG_MAX_CONVERTER_RATE = 400e6;

  // frequency limit for using the thru path on the MSB
  constexpr double RF32_DIG_THRU_PATH_LIMIT = 50e6;

  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // LO GENERATOR
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // LO frequency step
  constexpr double RF32_LO_FREQUENCY_STEP = 100e6;

  // # of LO levels
  constexpr unsigned short RF32_LO_LEVELS = 81; 

  // dig pot reset code
  constexpr unsigned short RF32_LO_AMP_DIG_POT_RESET_CODE = 0x39;

  // LNA switch frequency
  constexpr double RF32_LO_AMP_SWITCH_FEQUENCY = 3.9e9;
 
  // mux 1st LNA switch frequency
  constexpr double RF32_LO_MUX_SWITCH_FREQUENCY_1 = 200e6;

  // mux 2nd LNA switch frequency
  constexpr double RF32_LO_MUX_SWITCH_FREQUENCY_2 = 3e9;
   
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// TIME DOMAIN
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// digital filter size
	const unsigned short RF32_FILTER_SAMPLES = 192;

  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // INLINES
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// msb digitizer path
  inline bool RF32_DIG_GAIN_PATH(const double filter, const double diplexer) { return (filter > RF32_DIG_THRU_PATH_LIMIT && diplexer > RF32_DIG_THRU_PATH_LIMIT); }


  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // class RF32_DATA
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  class RF32_DATA
  {
    public:
  
      // constructor
      RF32_DATA() {};

      // returns stage 2 source path based on stage 1 path
      static RF_SRC_PATH GetSourcePathStage2(const RF_SRC_PATH path);

      // returns stage 4 source path based on stage 1 path
      static RF_SRC_PATH GetSourcePathStage4(const RF_SRC_PATH path);

      // returns resolution bandwidth in Hz
      static double GetResolutionBandwidth(const unsigned short index);

      // returns measure data
      static RF32_MEASURE_DATA GetMeasureData(const unsigned short index);

      // returns scalar measure frequency
      static double GetScalarMeasureFrequency(const unsigned short index);

      // returns scalar measure levelGetSourcePathStage4
      static double GetScalarMeasureLevel(const unsigned short level_index, const unsigned short frequency_index, const bool use_detector = false, const bool hb_150 = false, const bool enhanced = false);

      // returns vector measure level
      static double GetVectorMeasureLevel(const unsigned short index, const bool useDetector = false);

      // returns LO generator frequency in Hz
      static double GetLOFrequency(const unsigned short index);

      // returns LO generator level in dB
      static double GetLOLevel(const double frequency);

      // returns the source path based on level and frequency
      static RF_SRC_PATH GetSourcePath (const double level, const double frequency, const bool linearity, const int version);

      // returns the receive path based on level and frequency
      static RF_RCV_PATH GetMeasurePath (const RF_MEASURE_MODE mode, const bool is_vector, const double level, const double frequency, const unsigned short harmonic = 1, 
                                         const RF_PERFORMANCE performance = RF_PERFORMANCE_HIGH_LINEARITY, const bool useDetector = false, const bool hb_150 = false);

      // returns all digitizer data based on resolution bandwidth
      static RF32_MEASURE_DATA GetMeasureData(const double band);

      // returns nominal factors for a specific path
      static RF32_SRC_FACTORS GetSourceFactors (const RF_SRC_PATH path);

      // returns measure factors for the given path
      static RF32_MSR_FACTORS GetMeasureFactors (const RF_RCV_PATH path);

      // returns measure maximum level based on path and frequency
      static double GetMeasureMaxLevel(const RF_RCV_PATH path, const double frequency, const bool useDetector = false);

	  // returns common swept measure data
	  static RF32_SWEPT_MEASURE_COMMON_SETTING GetSweptMeasureCommonData(void);
	  // returns swept measure data for a freq step index
	  static RF32_SWEPT_MEASURE_STEP_SETTING GetSweptMeasureStepData(const unsigned short index);

	  static unsigned long BuildSweptMeasureFrequencyPlan(const double startFreq, const double stopFreq, const double freqStep, DoubleSet& measureFreqSet);

  };

}

#endif

