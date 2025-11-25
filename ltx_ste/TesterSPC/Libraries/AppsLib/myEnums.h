#ifndef MYENUMS_H
#define MYENUMS_H

namespace LTXCapps
{
enum APPS_VI_FORCE_TYPE {
    VI_TYPE_NONE,
    VI_TYPE_FORCE_V,
    VI_TYPE_FORCE_I,
    VI_TYPE_MSR_V,
    VI_TYPE_MSR_I,
    VI_TYPE_TEST_V,
    VI_TYPE_TEST_I,
    VI_TYPE_FORCE_V_MSR_I,
    VI_TYPE_FORCE_I_MSR_V,
    VI_TYPE_FORCE_V_TEST_I,
    VI_TYPE_FORCE_I_TEST_V
    };
enum APPS_VI_CONNECT_MODE {  
// Aside from previous, should be a 1 to 1 match with enum UTL::VI_CONNNECT_MODE 
// Refer to Unison API documentation
    VI_CONNECT_LOCAL=VI_MODE_LOCAL, 	//Local sense
    VI_CONNECT_REMOTE=VI_MODE_REMOTE, 	//Remote sense
    VI_CONNECT_REMOTE_HIZ=VI_MODE_REMOTE_HIZ,	 //High-impedance remote sense
    VI_CONNECT_VM=VI_MODE_VM, 	//Voltmeter on the remote sense lines
    VI_CONNECT_THROUGH=VI_MODE_THROUGH,  //Close both sense and force loop relays for HDVI only 
    VI_CONNECT_PREVIOUS  //Do nothing
};
enum DSP_MODE {
    DSP_NULL,
    DSP_SOURCE_RAMP,
    DSP_SOURCE_SINE,
    DSP_CAPTURE_WAVEFORM
    };
enum REMOVE_CONNECTIONS {
    RC_NONE,              // do not disconnect any instruments during this row
    RC_PRE_TEST_ALL,      // disconnect all instruments prior to setting up this row
                         // this row's instrument is left connected and forcing after this row executes
    RC_POST_TEST_ALL,     // disconnect all instruments after this row executes
                         // (nothing will be connected at the end of this row)
    RC_LOCAL_TEST_ONLY,   // after the current row executes, disconnect the pins used in this row
                         // (all other instruments hooked up previously are left alone, unless
                         //  used in the current row, too)
    RC_PRE_POST_ALL       // disconnect all instruments prior to setting up this row
                         // and disconnect the instruments used in this row after the measurement is made
    };
enum DSP_TEST_TECHNIQUE {
    TEST_NOTHING,
    TEST_SNDR,
    TEST_SNR,
    TEST_THD,
    TEST_THD_PLUS_N,
    TEST_AMPLITUDE_PHASE_MISMATCH,
    TEST_LINEARITY, //(only for DAC's not ADC's)
    TEST_CMRR,
    TEST_PSRR,
    TEST_DC_OFFSET,
    TEST_STARTUP,
    TEST_CROSSTALK,
    TEST_NOISE_OVER_BANDWIDTH,
    TEST_GAIN,
    TEST_AMPLITUDE,
    TEST_FREQUENCY,
    };
}
#endif

