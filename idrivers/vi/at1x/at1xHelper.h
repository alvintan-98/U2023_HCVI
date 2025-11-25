#pragma once

#include "dev/UTLLevelsDriverSupport.h"  // for UTL_FAIL_VALUE
#include <math.h>       /* round, floor, ceil, trunc */
#include "XDB/Phoenix/derived/registers/PHX_AT1x.h" // for BD_SAMP_INT_VAL

namespace AT1x_HELPER {
    char const DRIVER_NAME[] = "at1x_vi";
    enum RailState {
        RAIL_UNKNOWN = 0,
        RAIL_POS = 1,
        RAIL_NEG = 2
    };

    inline unsigned int encodeDAC(double dac_value, double dac_lsb) {
        return (round(dac_value / dac_lsb));
    }

    inline double decodeADC(int adc_value, unsigned int lshift, unsigned int rshift, double adc_lsb) {
        return ((((signed int)adc_value << (32 - lshift)) >> (32 - rshift)) * adc_lsb);
    }
    const int MAX_SEQUENCE_COMMAND(4096);
    const int BDMS_COMMAND_MEMORY_SIZE  = 4 * (4 * 1024); // 4K of 4-32bits word use for commands 
    const int BDMS_NUM_WORDS_PER_COMMAND = 3;             // num of 32-bits word per command
    const int BDMS_NUM_WORDS_PER_COMMAND_IN_HW = 4;       // num of 32-bits word per command used in hw
    const double IRANGE_VALUE(12.7e-3);            //  12.7mA
    const double MAX_VOLTAGE(100.0); 
    const double MIN_VOLTAGE(-100.0);
    const double BDMS_MAX_VOLTAGE(MAX_VOLTAGE); 
    const double BDMS_MIN_VOLTAGE(MIN_VOLTAGE);
    const double TD_MAX_VOLTAGE(MAX_VOLTAGE); 
    const double TD_MIN_VOLTAGE(MIN_VOLTAGE);
    const double MAX_VFORCE(MAX_VOLTAGE); 
    const double MIN_VFORCE(MIN_VOLTAGE);
    const double MAX_VFORCE_RANGE(MAX_VFORCE); 
    const double MIN_VFORCE_RANGE(MIN_VFORCE); 
    const double MAX_MI_RANGE(IRANGE_VALUE);    // +12.7 mA
    const double MIN_MI_RANGE(-IRANGE_VALUE);   // -12.7 mA
    const double MAX_IMEAS_RANGE(MAX_MI_RANGE); 
    const double MIN_IMEAS_RANGE(MIN_MI_RANGE);
    const double DEFAULT_VOLTAGE(0.0);               // 0 V
    const double DEFAULT_CURRENT(0.0);               // 0 mA
    const double DEFAULT_VFORCE_RANGE(MAX_VFORCE_RANGE);
    const double DEFAULT_INVALID_MEASURE_VALUE(UTL_FAIL_VALUE);
    const double ITRG_CSR_DELAY_LSB = 20e-9;

    const unsigned int MAX_MEASURE_SAMPLES(1024);
    const unsigned int MIN_MEASURE_SAMPLES(1);  // min sample count
    const unsigned int MAX_MEASURE_WAVEFORMS(8192);
    const unsigned int MIN_MEASURE_WAVEFORMS(1);
    const unsigned int DEFAULT_MEASURE_SAMPLES(MIN_MEASURE_SAMPLES);
    const unsigned int DEFAULT_MEASURE_WAVEFORMS(MIN_MEASURE_WAVEFORMS);
    const unsigned int DEFAULT_MEASURE_SAMPLE_AVERAGE_COUNT(1);
    const double DEFAULT_FILTER_FREQUENCY(0.0); //not supported
    const unsigned int MIN_SAMP_INT_VAL(1);
    const unsigned int MAX_SAMP_INT_VAL(MAX_MEASURE_WAVEFORMS); // 8K of 20us // LTXC::PHX_AT1x::SEG1::CHEZ::BD_SAMP_INT_VAL);
    const unsigned int DEFAULT_SAMP_INT_VAL(MIN_SAMP_INT_VAL); // delay between raw samples 20us
    const double MIN_SAMP_INTERVAL_DVAL(MIN_SAMP_INT_VAL * LTXC::PHX_AT1x::SEG1::CHEZ::BD_SAMP_INT_VAL_LSB);
    const double MAX_SAMP_INTERVAL_DVAL(MAX_SAMP_INT_VAL * LTXC::PHX_AT1x::SEG1::CHEZ::BD_SAMP_INT_VAL_LSB);
    const double MIN_WF_INTERVAL_DVAL(MIN_MEASURE_WAVEFORMS * LTXC::PHX_AT1x::SEG1::CHEZ::BD_SAMP_INT_VAL_LSB);
    const double MAX_WF_INTERVAL_DVAL(MAX_MEASURE_WAVEFORMS * LTXC::PHX_AT1x::SEG1::CHEZ::BD_SAMP_INT_VAL_LSB);  // 8192 of 20us

    const double MIN_MEASURE_TRIGGER_DELAY(0.0);
    const double MAX_MEASURE_TRIGGER_DELAY(20e-3);
    const double DEFAULT_SAMP_INTERVAL_DVAL(MIN_SAMP_INTERVAL_DVAL);
    const double MIN_TIMEOUT(0.0);
    const double MAX_TIMEOUT(120.0);
    const double DEFAULT_TIMEOUT(1.0);
    const double maxZeroForceVSetupTime(5e-3);
    const int numChannelsPerGroup = 4;
    const int numGroupPerSegment  = 4;

    const int AT1x_US_TIMEOUT(0.5e6); // 0.5s
    
    const double at1xEpsilon = 1e-12;
};  // end namespace
