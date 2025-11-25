#ifndef __DPS16_H__
#define __DPS16_H__

    // Max and min Voltage Forcing and range
    constexpr double DPS16_VFORCE_MIN = 0.0;
    constexpr double DPS16_VFORCE_MAX = 6.0;
    constexpr double DPS16_VFORCE_RANGE = 6.0;
    constexpr double DPS16_VFORCE_RES = 0.000733;  // 6.0 / 2^13

    // DPS current range definitions
    constexpr double DPS16_IRANGE_2MA        = 2.0e-3;
    constexpr double DPS16_IRANGE_200UA      = 200.0e-6;
    constexpr double DPS16_IRANGE_200MA      = 200.0e-3;
    constexpr double DPS16_IRANGE_2A         = 2.0;

    // Max and min current clamp and clamp range
    constexpr double DPS16_ICLAMP_MAX        = 2.0;      // per DPS element
    constexpr double DPS16_ICLAMP_MIN        = 0.010;    // 10 ma
    constexpr double DPS16_ICLAMP_RANGE      = 2.0;      // per DPS element
    constexpr double DPS16_ICLAMP_RES        = 0.000366; // 3 / 2^13 

    // Filter time constant definitions
    constexpr double DPS16_NO_FILTER       = 0.0;
    constexpr double DPS16_FAST_FILTER     = 15.0e-6;  // 15us
    constexpr double DPS16_MED_FILTER      = 80.0e-6;  // 80us
    constexpr double DPS16_SLOW_FILTER     = 270.0e-6; // 270us

    // The min and max ADC timing parameter set up
    constexpr int DPS16_MEAS_PARAM_IDX_MIN = 0;
    constexpr int DPS16_MEAS_PARAM_IDX_MAX = 7;

    // The min and max ADC delay and resolution
    constexpr double DPS16_DELAY_MIN        = 10e-6;     // 10 us
    constexpr double DPS16_DELAY_MAX        = 100.0e-3;  // 100 ms
    constexpr double DPS16_DELAY_RES        = 0.000010;  // 10us

    // The min and max number of samples
    constexpr int DPS16_SAMPLES_MIN = 1;
    constexpr int DPS16_SAMPLES_MAX = 4095;

    // The min and max ADC sample interval and resolution
    constexpr double DPS16_SAMPLE_INTERVAL_MIN        = 10.0e-6;   // 10 us
    constexpr double DPS16_SAMPLE_INTERVAL_MAX        = 100.0e-6;  // 100 us
    constexpr double DPS16_SAMPLE_INTERVAL_RES        = 0.000010;  // 10us

    // The data tolerance for double value
    constexpr double DPS16_DATA_TOLERANCE   = 1.0e-12;


    // The measure voltage range
    constexpr double DPS16_MEAS_8V_RANGE = 8.0;
    constexpr double DPS16_MEAS_4V_RANGE = 4.0;

#endif //__DPS16_H__

