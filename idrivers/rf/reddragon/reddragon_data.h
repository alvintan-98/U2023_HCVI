#pragma once
/*************************************************************************\
* (c) Copyright 2019-2020, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// reddragon_data.h
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

#include "UnisonVars.h"  
#include "UnisonRFCommon.h" 
#include "reddragon_module.h"            // RF_DSA_IGNORE
#include "dev/UTLRFCommon.h"             // RF_PORT_RCV_MODE, RF_PORT_GAIN
#include "support_lib/rf/rf_generator.h" // RFS::GENERATOR
namespace REDDRAGON
{
    //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // CONSTANTS
    //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

    //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // DELAYS
    //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // delay for any non-generator event switching event
    static const double REDDRAGON_DELAY_NON_GENERATOR_EVENT = 1e-3;

    // delay for pa gain control
    static const double REDDRAGON_DELAY_PA_GAIN_CONTROL = 1e-3;
    
    // delay for switching of coupler
    static const double REDDRAGON_DELAY_COUPLER = 30e-6;

    //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // SOURCE
    //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
     
    //highest level supported by generator in this instrument
    static const double REDDRAGON_HIGH_LEVEL_THRESHOLD = 18;
    
    //maximum difference between user levels in split mode
    static const double REDDRAGON_SPLIT_MAX_DIFF_BETWEEN_PORTS = 6.0;
        
    //threshold of compleft beyond which lower level is not accurate
    static const double REDDRAGON_COMPLEFT_THRESHOLD = 2.0;
    
    //Source Min Level
    static const double REDDRAGON_SOURCE_MIN_LEVEL = -174.0;
    
    //Source Max Level
    static const double REDDRAGON_SOURCE_MAX_LEVEL = 19.0;

    //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // SCALAR MEASURE
    //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // # of resolution bandwidths
    const unsigned short REDDRAGON_RESOLUTION_BANDWIDTHS = 8;
    
    // Max Frequency Spec (not the same as max allowed freq)
    static const double REDDRAGON_MAX_FREQUENCY_SPEC = 8.5e9;

    //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // NOISE MEASURE
    //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    static const double REDDRAGON_NOISE_MEASURE_LEVEL =  -100;
    const unsigned short REDDRAGON_NOISE_SETUPS =  4;

    //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // DIGITIZER
    //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // frequency limit for using the thru path on the MSB
    const double REDDRAGON_DIG_THRU_PATH_LIMIT = 45e6;
    
    //For WDSP, if violating the MIN SAMPLES Requested, use the MIN SAMPLES requested, but readback the desired samples only
    const int WDSP_MIN_SAMPLES = 128;  
    
    const unsigned int WDSP_MAX_SAMPLES =  0x80000000; //2G
    const unsigned int DIGHB_MAX_SAMPLES = 0x4000000;  //64M

    //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // LO GENERATOR
    //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // LO frequency step = 100MHz
    const double REDDRAGON_LO_STEP = 100e6;

    // LO frequency start = 9.7GHz
    const double REDDRAGON_LO_START = 400e6;

    // LO frequency stop
    const double REDDRAGON_LO_END = 12.75e9;
        
    // LO Level Across all Frequencies
    const double REDDRAGON_LO_LEVEL = 15;

    // dig pot reset code
    const unsigned short REDDRAGON_LO_AMP_DIG_POT_RESET_CODE = 0xBE;

    //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // SWEPT DEFAULTS
    //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    //freq step for default grid
    const double DEFAULT_FREQ_STEP = 5e6;
    
    //default multiple to snap sweeps to
    const double DEFAULT_FREQ_GRID = 190e6;
    
    const unsigned long SWEPT_FREQ_STEP_SIZE = 250000ul;
    
    //limit of doubles in sweptS result, as determined by limitation in Unison FloatM1D size (SPR182762)
    const int MAX_DOUBLES_IN_SWEPTS_RESULT = 2097150;
    
    enum SWEPT_BAND_POSITION
    {
        SWEPT_BAND_LEFT,
        SWEPT_BAND_RIGHT,
        SWEPT_BAND_DUAL 
    };

    //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // INLINES
    //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // msb digitizer path
    inline bool REDDRAGON_DIG_GAIN_PATH(const double filter, const double diplexer) {return (filter > REDDRAGON_DIG_THRU_PATH_LIMIT && diplexer > REDDRAGON_DIG_THRU_PATH_LIMIT); }

    //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // STRUCTURES
    //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // measure factors
    struct REDDRAGON_SRC_FACTORS
    {
        double  mux_dsa_in;
        bool    mux_gain;
        double  port_dsa_in;
        double  port_dsa_out;
        bool    port_gain;
    };
        
    struct REDDRAGON_MSR_FACTORS
    {
        UTL::RF_PORT_RCV_MODE mode; // Receiver measure mode
        UTL::RF_PORT_GAIN port_gain;// Receiver port gain enable/disable control
        UTL::RF_PORT_GAIN rcv_gain; // Receiver rf gain enable/disable control
        double dsa_port;          // Port   DSA value (-1, if no change required)
        double dsa_vector;        // Vector DSA value (-1, if no change required)
        double dsa_if;            // IF     DSA value (-1, if no change required)
    };

    // current measure info
    struct REDDRAGON_MEASURE_DATA
    {
        double sample_rate;
        unsigned long samples;
        unsigned int  bin;
        double if_frequency;
        double diplexer_frequency;
        UTL::RF_FILTER_TYPE pm_filter_type; // port module filter
        double pm_filter_frequency; // port module filter
        // Dig specific parameters
        bool   Dig_DDC;
        int    Dig_DecRatio;
        UTL::DSP_FILTER_TYPE Dig_FilterType;
        double Dig_FilterFrequency;
        double Dig_ConverterRate;
    };

    typedef std::set<double, std::less<double> > DoubleSet;

    // 0-95MHz in 250KHz increments
    constexpr double REDDRAGON_SWEPT_MEASURE_DDC_FREQUENCY_MAX = 95.0e6;
    constexpr double REDDRAGON_SWEPT_MEASURE_DDC_FREQUENCY_INTERVAL = 250.0e3;
    constexpr unsigned short REDDRAGON_SWEPT_MEASURE_SWEEP_FREQUENCIES =
        (REDDRAGON_SWEPT_MEASURE_DDC_FREQUENCY_MAX /
         REDDRAGON_SWEPT_MEASURE_DDC_FREQUENCY_INTERVAL) + 1;
    constexpr double REDDRAGON_SWEPT_MEASURE_MIN_CAL_RES = 10e3;
    constexpr double REDDRAGON_SWEPT_MEASURE_MAX_BW =
        REDDRAGON_SWEPT_MEASURE_DDC_FREQUENCY_MAX * 2;
 
    // swept S-Parameter measurement info for each freq step
    struct REDDRAGON_SWEPT_MEASURE_STEP_SETTING
    {
        unsigned long long swgTuningWord;
        unsigned long long ddcTuningWord;
        double swgDigitalGain;
    };

    struct REDDRAGON_LO_DATA {
        double if_frequency;
        double offset;
        double frequency;
        double level;
    };
    
    //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // class REDDRAGON_DATA
    //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    class REDDRAGON_DATA
    {
    public:

        // constructor
        REDDRAGON_DATA() {}

        //populates a REDDRAGON_MEASURE_DATA obj with given filter combo's parameters
        static void PopulateMeasureDataFromFC ( REDDRAGON_MEASURE_DATA &data, int FilterCombo);

        //get DSP Converter Setting based on type of Digitizer Used
        static UTL::DSPConverterSelectionS const GetDSPConverter();

        // returns scalar measure levelGetSourcePathStage4
        static double GetScalarMeasureLevel(const unsigned short level_index, const unsigned short frequency_index, const bool use_detector = false, const bool hb_150 = false);

        // returns LO Mux Setup given frequency
        static double GetLOSetup(const double lo_frequency, bool& lo_mux_gain, double& lo_mux_dsa_in, double& low_mux_dsa_out);
                        
        static REDDRAGON_SRC_FACTORS GetSourceFactors (const UTL::RF_SRC_PATH path);

        // returns the receive path based on level and frequency
        static UTL::RF_RCV_PATH GetMeasurePath(const UTL::RF_MEASURE_MODE mode, const double frequency, const bool is_vector, const double level, const bool use_detector = false, const UTL::RF_PERFORMANCE performance = UTL::RF_PERFORMANCE_HIGH_LINEARITY, const bool is_harm = false);

        // returns measure factors for the given path
        static REDDRAGON_MSR_FACTORS GetMeasureFactors(const UTL::RF_RCV_PATH path, const double portDSA, const double ifDSA, const double vectorDSA = REDDRAGON_MODULE::RF_DSA_IGNORE, const bool is_vector = true);

        // returns measure maximum level based on path and frequency
        static double GetMeasureMaxLevel(const UTL::RF_RCV_PATH path, const double frequency, const bool useDetector = false);

        // return port diplexer based on frequency
        static UTL::RF_PORT_DIPLEXER GetRcvPortDiplexer(const double diplexer_frequency, double& hw_diplexer_frequency);

        // return port filter based on frequency and filter type
        static UTL::RF_PORT_FILTER GetRcvPortFilter(const UTL::RF_FILTER_TYPE filter_type, const double filter_frequency, double& actual_hw_filter_frequency);

        // return msb filter based on frequency and filter type
        static UTL::RF_MSB_FILTER GetRcvMSBFilter(const UTL::RF_FILTER_TYPE filter_type, const double filter_frequency);

        // msb digitizer path
        static int IFDIGPath(const double filter, const double diplexer);

        // scalar measure calibration computation service
        static void ApplyScalarMeasureCalibration(/* input  params */ int port, int rcv_rf_discriminator, int if_diplexer, int if_filter, int msb_filter, int dig_filter, int dig_converter, int rcv_path, bool high_linearity, double msr_level, double msr_rf_frequency, double msr_if_frequency,
                                                  /* output params */ double& rf_gain, double& if_gain, double& if_response, double& if_dsa_gain_cache, int& port_dsa_code_to_program, double& port_dsa_attn_value, int& if_dsa_code_to_program, double& if_dsa_attn_value, int& msb_dsa_code_to_program, double& msb_dsa_attn_value, int overlay_resource_num = -1, BoolS& CheckForInterpolation = UTL_VOID);

        static void RetrieveScalarMeasureCalibration(/* input  params */ int port, int rcv_rf_discriminator, int if_diplexer, int if_filter, int msb_filter, int dig_filter, int dig_converter, int rcv_path, bool linearity, double msr_level, double msr_rf_frequency,
                                                   /* output params */ double& rf_gain, double& if_gain, int port_dsa_code_to_program, int if_dsa_code_to_program, int msb_dsa_code_to_program);
                                                   
        // noise measure calibration computation service
        static void ApplyNoiseMeasureCalibration(/* input  params */ int port, int rcv_rf_discriminator, int if_diplexer, int if_filter, int msb_filter, int dig_filter, int dig_converter, int rcv_path, bool high_linearity, double msr_level, double msr_rf_frequency, double msr_if_frequency,
                                                 /* output params */ double& rf_gain, double& if_gain, double& if_response, double& if_dsa_gain_cache, int& port_dsa_code_to_program, double& port_dsa_attn_value, int& if_dsa_code_to_program, double& if_dsa_attn_value, int& msb_dsa_code_to_program, double& msb_dsa_attn_value);

        //------------
        // functions to populate MEASURE_DATA with FCDigSettings defined
        
        // returns measure data when using SetMeasure() based on resolution bandwidth
        static void GetMeasureData(REDDRAGON_MEASURE_DATA &data, double centerFreq, unsigned short resolution_bw_index);
        static void GetMeasureData(REDDRAGON_MEASURE_DATA &data, double centerFreq, double band);
        
        // returns common vector measure data
        static void GetVectorMeasureCommonData(REDDRAGON_MEASURE_DATA &data, FloatS1D frequencies, double band);
        
        // returns common swept measure data
        static void GetSweptMeasureCommonData(REDDRAGON_MEASURE_DATA &data);
        
        // returns common noise measure data
        static void GetNoiseMeasureCommonData(REDDRAGON_MEASURE_DATA &data, RF_NOISE_BW NoiseMode);
        
        // returns swept measure data for a freq step index
        static REDDRAGON_SWEPT_MEASURE_STEP_SETTING GetSweptMeasureStepData(unsigned short index);
        
        //describe path/level args 
        static unsigned long BuildSweptMeasureFrequencyPlan(const UTL::PinML pin, const UTL::RF_RCV_PATH path, const UTL::FloatM level, double startFreq, double stopFreq, double freqStep, DoubleSet& measureFreqSet, const UTL::RFSweptFreqGridModeS GridMode);
        static unsigned long BuildSweptMeasureFrequencyPlan(const UTL::PinML pin1, const UTL::PinML pin2, const UTL::RF_RCV_PATH path1, const UTL::RF_RCV_PATH path2, const UTL::FloatM level1, const UTL::FloatM level2, double startFreq, double stopFreq, double freqStep, DoubleSet& measureFreqSet, const UTL::RFSweptFreqGridModeS GridMode);
        
        static void BuildSweptMeasureTables ();
        static void BuildSweptDigitizerTables ();
        static void InterpolateSweptMeasurement(const UTL::FloatS1D measuredFreqs, const UTL::FloatS1D measuredResults, const double startFreq, const double stopFreq, const double freqStep, UTL::FloatS1D& interpolatedResults);
        static const REDDRAGON_LO_DATA CalculateLOData(RFS::GENERATOR *loGen, double offset, double frequency, bool update_lo_level);        
    private:
        
        static void SnapToFrequencyGrid(double& startFreq, double& stopFreq, double& freqStep);
        static void HasSweptCalibration(const UTL::PinML pin1, const UTL::PinML pin2, const UTL::FloatM level1, const UTL::FloatM level2);    
    };

}
