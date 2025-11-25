#ifndef __HDVI_H__
#define __HDVI_H__

    // HDVI VIS Voltage Forcing and range
    const double HDVI_VIS_VFORCE_MIN                    = -7.0;
    const double HDVI_VIS_VFORCE_MAX                    = 7.0;
    const double HDVI_VIS_VFORCE_RANGE_1V8              = 1.8; // only valid in IFVM mode for measuring voltage
    const double HDVI_VIS_VFORCE_RANGE_3V6              = 3.6;
    const double HDVI_VIS_VFORCE_RANGE_7V               = 7.0;

    // HDVI VIS Current Forcing and range
    const double HDVI_VIS_IFORCE_MIN                    = -200.0e-3;    // -256.0e-3 is the absolute maximum, but not for all channels on a single board at the same time
    const double HDVI_VIS_IFORCE_MAX                    = 200.0e-3;     // 256.0e-3 is the absolute maximum, but not for all channels on a single board at the same time
    const double HDVI_VIS_IRANGE_15UA                   = 15.625e-6;    // only valid in VFIM mode for measuring current
    const double HDVI_VIS_IRANGE_125UA                  = 125.0e-6;     // only valid in VFIM mode for measuring current
    const double HDVI_VIS_IRANGE_1MA                    = 1.0e-3;       // only valid in VFIM mode for measuring current
    const double HDVI_VIS_IRANGE_8MA                    = 8.0e-3;
    const double HDVI_VIS_IRANGE_128MA                  = 128.0e-3;
    const double HDVI_VIS_IRANGE_256MA                  = 256.0e-3;

    // HDVI VIS max number of average samples
    const unsigned long HDVI_VIS_SAMPLES_MAX            = 1024;
    const unsigned long HDVI_VIS_SAMPLES_MAX_AVERAGE    = 32768;

    const unsigned long HDVI_VIS_WF_SAMPLES_MAX         = 4096;
    
    // HDVI PAS Voltage Forcing and range
    const double HDVI_PAS_VFORCE_MIN                    = 0.0;
    const double HDVI_PAS_VFORCE_MAX                    = 6.0;
    const double HDVI_PAS_VFORCE_RANGE_3V               = 3.0;
    const double HDVI_PAS_VFORCE_RANGE_6V               = 6.0;
    
    // HDVI VIS max number of average samples
    const unsigned long HDVI_PAS_SAMPLES_MAX            = 128000;
    
    // HDVI PAS min and max ADC measurement frequency between samples
    const unsigned long HDVI_PAS_SAMPLE_FREQ_MIN        = 1;       // 1Hz
    const unsigned long HDVI_PAS_SAMPLE_FREQ_MAX        = 100000;  // 100kHz

    // The data tolerance for double value
    const double HDVI_VIS_DATA_TOLERANCE   = 1.0e-12;

#endif //__HDVI_H__

