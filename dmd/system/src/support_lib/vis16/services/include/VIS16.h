#ifndef __VIS16_H__
#define __VIS16_H__

    // Max and min Voltage Forcing and range
    const double VIS16_VFORCE_MIN = -60.0;
    const double VIS16_VFORCE_MAX = 60.0;
    const double VIS16_VFORCE_RANGE_2V = 2.0;
    const double VIS16_VFORCE_RANGE_6V = 6.0;
    const double VIS16_VFORCE_RANGE_20V = 20.0;
    const double VIS16_VFORCE_RANGE_60V = 60.0;

    // Differential voltage range
    const double VIS16_DIFF_VFORCE_RANGE_20MV  = 20.0e-3;
    const double VIS16_DIFF_VFORCE_RANGE_200MV = 200.0e-3;
    const double VIS16_DIFF_VFORCE_RANGE_2V    = 2.0;
    const double VIS16_DIFF_VFORCE_RANGE_10V   = 10.0; // not support now
    const double VIS16_DIFF_VFORCE_RANGE_5V    = 5.0;

    // VIS current range definitions
    const double VIS16_IRANGE_300NA        = 300.0e-9;
    const double VIS16_IRANGE_3UA          = 3.0e-6;
    const double VIS16_IRANGE_300UA        = 300.0e-6;
    const double VIS16_IRANGE_3MA          = 3.0e-3;
    const double VIS16_IRANGE_30MA         = 30.0e-3;
    const double VIS16_IRANGE_300MA        = 300.0e-3;
    const double VIS16_IRANGE_100MA        = 100.0e-3;

    // Filter time constant definitions
    const double VIS16_NO_FILTER       = 0.0;
    const double VIS16_FAST_FILTER     = 25000;  // 25kHz
    const double VIS16_SLOW_FILTER     = 12500;  // 12.5kHz

    // The min and max ADC measurement periodic
    const unsigned long VIS16_PERIODIC_MIN        = 1;   
    const unsigned long VIS16_PERIODIC_MAX        = 26;  

    // The min and max number of samples
    const unsigned long VIS16_SAMPLES_MIN = 1;
    const unsigned long VIS16_SAMPLES_MAX_CAPTURE = 4096;  // if sample mode is capturing individual samples
    const unsigned long VIS16_SAMPLES_MAX_AVERAGE = 65536; // if sample mode is averaging the samples

    // The min and max ADC measurement frequency between samples
    const unsigned long VIS16_SAMPLE_FREQ_MIN        = 1;       // 1Hz
    const unsigned long VIS16_SAMPLE_FREQ_MAX        = 250000;  //  250kHz
    const unsigned long VIS16_SAMPLE_FREQ_RES        = 50000000;  // resolution 50MHz

    
    // The data tolerance for double value
    const double VIS16_DATA_TOLERANCE   = 1.0e-12;



#endif //__VIS16_H__

