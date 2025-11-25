//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// raven_data.h
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2016-08-10 jfulco
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#pragma once

#include "raven_common.h"

namespace RAVEN
{
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// CONSTANTS
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// DELAYS
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// delay for any non-generator event switching event
	static const double RAVEN_DELAY_NON_GENERATOR_EVENT = 1e-3;

	// delay for pa gain control
	static const double RAVEN_DELAY_PA_GAIN_CONTROL = 1e-3;

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// SCALAR MEASURE
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// # of resolution bandwidths
	const unsigned short RAVEN_RESOLUTION_BANDWIDTHS = 8;

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// NOISE MEASURE
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// sample rate for noise measure
	static const double RAVEN_NOISE_SAMPLE_RATE = 102.4e6;

	// # of samples for noise measure
	static const unsigned long RAVEN_NOISE_SAMPLES = 25600; //102400;

	// noise bandwidth
	static const double RAVEN_NOISE_BANDWIDTH = RAVEN_NOISE_SAMPLE_RATE / (double)RAVEN_NOISE_SAMPLES;

	// first bin
	static const unsigned long RAVEN_NOISE_FIRST_BIN = 1;

	// last bin
	static const unsigned long RAVEN_NOISE_LAST_BIN = (unsigned long)(RAVEN_NOISE_SAMPLES/2 -2);

	// LO offset for noise measure
	static const double RAVEN_NOISE_LO_OFFSET = 22.5e6;;

	// LO offset bin
	static unsigned long RAVEN_NOISE_LO_OFFSET_INDEX = (unsigned long)(RAVEN_NOISE_LO_OFFSET / RAVEN_NOISE_BANDWIDTH) - RAVEN_NOISE_FIRST_BIN;

	// # of spur bins to be removed
	static const unsigned long RAVEN_NOISE_SPUR_LIMIT = 0;

    //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // SOURCE
    //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // # of frequencies for source path
    const unsigned int RAVEN_SOURCE_FREQUENCIES = 31;
  
    // # levels per frequency for source path
    const unsigned short RAVEN_SOURCE_LEVELS = 16;
      
    const double RAVEN_VECTOR_MEASURE_OUTPUT_DSA = 4.0;

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// DIGITIZER
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// frequency limit for using the thru path on the MSB
	const double RAVEN_DIG_THRU_PATH_LIMIT = 45e6;

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// LO GENERATOR
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// LO frequency step = 100MHz
	const double RAVEN_LO_STEP = 100e6;

	// LO frequency start = 9.7GHz
	const double RAVEN_LO_START = 9.7e9;

	// LO frequency stop
	const double RAVEN_LO_END = 15.75e9;
	
	// LO Level Across all Frequencies
	const double RAVEN_LO_LEVEL = 15;

	// dig pot reset code
	const unsigned short RAVEN_LO_AMP_DIG_POT_RESET_CODE = 0xBE;

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// TIME DOMAIN
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// digital filter size
	const unsigned short RAVEN_FILTER_SAMPLES = 192;

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// INLINES
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// msb digitizer path
	inline bool RAVEN_DIG_GAIN_PATH(const double filter, const double diplexer) {return (filter > RAVEN_DIG_THRU_PATH_LIMIT && diplexer > RAVEN_DIG_THRU_PATH_LIMIT); }

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// class RAVEN_DATA
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class RAVEN_DATA
	{
		public:

			// constructor
			RAVEN_DATA() {};

            //returns source path values
            static UTL::RF_SRC_PATH GetSourcePath (const double level, const double frequency, const bool linearity, const int version);

            // returns nominal factors for a specific path
            static RAVEN_SRC_FACTORS GetSourceFactors (const UTL::RF_SRC_PATH path);

			// returns measure data
			static RAVEN_MEASURE_DATA GetMeasureData(const unsigned short index);

			// returns scalar measure levelGetSourcePathStage4
			static double GetScalarMeasureLevel(const unsigned short level_index, const unsigned short frequency_index, const bool use_detector = false, const bool hb_150 = false);

			// returns LO generator level in dB
			static double GetLOLevel(const double frequency);

			// returns the receive path based on level and frequency
            static UTL::RF_RCV_PATH GetMeasurePath(const UTL::RF_MEASURE_MODE mode, const bool is_vector, const double level, const bool use_detector = false, const bool highLinearity = true);

			// returns all digitizer data based on resolution bandwidth
			static RAVEN_MEASURE_DATA GetMeasureData(const double band);

			// returns measure factors for the given path
            static RAVEN_MSR_FACTORS GetMeasureFactors(const UTL::RF_RCV_PATH path);

			// returns measure maximum level based on path and frequency
            static double GetMeasureMaxLevel(const UTL::RF_RCV_PATH path, const double frequency, const bool useDetector = false, const bool highLinearity = true);

			// returns min/max frequencies for filter/diplexer combination
			//static void GetFilterFrequencyLimits(const UTL::RF_PORT_FILTER filter, double& min_frequency, double& max_frequency);

			// returns filter mode based on frequency
        static UTL::RF_PORT_FILTER GetRcvFilter(const double frequency);

      // msb digitizer path
      static int IFDIGPath(const double filter, const double diplexer);
	};

}
