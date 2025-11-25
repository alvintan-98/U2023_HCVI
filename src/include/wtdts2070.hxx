/* ###############################################################################################################
                   Copyright (c) 1989-2001 LTX Corporation
                            ALL RIGHTS RESERVED
    File:    wtdts2070.hxx  
    Author:  Ken Friesen, 10-14-1994.
    Purpose: Include file to supply the interface into the WTDTS: the TMU time interval
             measurement instrument. 
    History:
            1995 -Ken-  Made status a return from each method and placed TMU in front of all non-class variables.  Modified calfile structure to contain 16 elements.
                        Added code to allow driver on calibration and method to convert error number to string.
       2- 5-1996 -Ken-  Modified wavetek thresholds to 0.0V for CH1 and CH2 and -0.25V for ARM1 and ARM1.
       4-30-1996 -Ken-  Changed maximum measure time limit to 200seconds for characterization uses.
       5- 8-1996 -Ken-  Added access into WaveTek filter capability.
       9-17-1996 -Ken-  Added support for new ACMUX box with reduced direct path attenuation.
      12-03-1996 -Ken-  Added "site" as last argument on select_source method.
       1-12-1997 -Ken-  Added method to retrieve all samples from measurements.
       1-31-1997 -Ken-  Added static method and data members to identify calibration executions.
       5-30-1997 -Ken-  Added method to allow DC voltage measurements on input channels.
       6-13-1997 -Ken-  Added support for killing the 200HMZ cal signal.
       7- 1-1997 -Ken-  Added revision number and dash number to "get_wtdts2070_id" method.
       8-26-1997 -Ken-  Added strobe mode methods.
      12- 1-1997 -Ken-  Added "eye_width" function which required splitting off "process_returned_data".
      12- 4-1997 -Ken-  Speed improvements by substititing statusing for some delays.
       8- 2-2000 -Aday- Speed improvements by reworking driver 
       5-18-2001 -JFA-  Changed instrument references to TMU.
       9- 6-2002 -LDO-  Added voltage measurement support on direct path channels.  Update TMU_max_sample_size and TMU_max_strobe_samples size limits.
#################################################################################################################*/

#ifndef WTDTS2070_HXX
#define WTDTS2070_HXX

#if !defined(ACMUX_HXX)
#include <acmux.hxx>
#endif

#include <etic/EVe_CTMU.hxx>

const int16 TMU_internal_wtdts_address   =   5; // Default instrument address.
const int16 TMU_2nd_wtdts_address        =   3; // Secondary instrument address.
const int16 TMU_output_string_max_length = 256; // Maximum length of string from the instrument.
const float TMU_default_measure_time     = 3.0; // Default measure time.
const float TMU_default_timeout          = 5.0; // Default GPIB timeout.
const float TMU_direct_attenuation_ratio = 1.0; // 0db direct path wire.  Direct path cables at the same time the 10db attenuation is removed so do not have to worry whether it exists or not

//  The following are error messages that are returned in the "last_request" variable.
const int16 TMU_valid_request              =  0; // Alls well. No error.
const int16 TMU_init_error                 =  1; // Error in initialization.
const int16 TMU_gpib_timeout               =  2; // GPIB bus timeout.
const int16 TMU_gpib_error                 =  3; // GPIB error.
const int16 TMU_cal_failed                 =  4; // Instrument failed the calibration process.
const int16 TMU_voltage_out_of_range       =  5; // Illegal voltage.
const int16 TMU_invalid_sample_size        =  6; // Sample size is too small or too large.
const int16 TMU_invalid_scope_sync_2       =  7; // Scope sync 2 not supported on D50 testers.
const int16 TMU_invalid_mux_path_pin       =  8; // Illegal pin selection.
const int16 TMU_invalid_meas_type          =  9; // Illegal measurement type.
const int16 TMU_invalid_arm_source         = 10; // Illegal source for arm signal.
const int16 TMU_invalid_trigger_slope      = 11; // Illegal slope for arm signal.
const int16 TMU_invalid_trigger_input      = 12; // Illegal input for arm signal.
const int16 TMU_invalid_trigger_seq        = 13; // Illegal sequence for arm signal.
const int16 TMU_invalid_trigger_source     = 14; // Illegal source for arm signal.
const int16 TMU_invalid_channel            = 15; // Illegal channel selection.
const int16 TMU_invalid_level_percent      = 16; // Illegal level percentage requested.
const int16 TMU_invalid_timeout_range      = 17; // Illegal measure time requested.
const int16 TMU_no_trigger_happened        = 18; // Measurement did not trigger.
const int16 TMU_invalid_test_head          = 19; // Non valid test head.
const int16 TMU_invalid_path_mix           = 20; // Cannot mix mux and direct paths as yet.
const int16 TMU_invalid_filter_value       = 21; // Illegal minimum and/or maximum filter limit.
const int16 TMU_invalid_meas_response      = 22; // Illegal response to get all samples.
const int16 TMU_invalid_wtdts_rev          = 23; // Unable to read rev and dash number correctly or illegal value.
const int16 TMU_invalid_strobe_delay       = 24; // Strobe delay either too small or too large.
const int16 TMU_invalid_strobe_samples     = 25; // Number of strobe sample either too small or too large.
const int16 TMU_invalid_eye_width_response = 26; // Eye Width argument error.
const int16 TMU_object_not_valid           = 27; // acmux_object is not valid.
const int16 TMU_acmux_invalid              = 28; // acmux_object is not valid.
const int16 TMU_invalid_C3G_function       = 50; // DTS function not supported by C3G
const int16 TMU_invalid_C3G_arm            = 51; // Arm2 not supported by C3G
const int16 TMU_C3G_call_failed            = 52; // RPC to C3G failed

//  The following are limits that are used throughout the various methods:
const float TMU_max_threshold_voltage =   1.1 * TMU_direct_attenuation_ratio; // Maximum threshold voltage allowed.
const float TMU_min_threshold_voltage = - 1.1 * TMU_direct_attenuation_ratio; // Minimum threshold voltage allowed.
const float TMU_ch_threshold_voltage  =    0.00;   // Threshold voltage for CH1/2 levels.
const float TMU_arm_threshold_voltage = -  0.25;   // Threshold voltage for ARM1/2 levels.
const int32 TMU_min_sample_size       =       1;   // Minimum number of averages.
const int32 TMU_max_sample_size       =   16383;   // Maximum number of averages.
const int32 TMU_min_level_percent     =       1;   // Minimum percentage.
const int32 TMU_max_level_percent     =     100;   // Maximum percentage.
const float TMU_min_measure_time      =     0.0;   // Minimum measurement time.
const float TMU_max_measure_time      =   200.0;   // Maximum measurement time.
const float TMU_minimum_filter        =   -2.49;   // Minimum timing filter limit allowed.
const float TMU_maximum_filter        =    2.49;   // Maximum timing filter limit allowed.
const float Frq_minimum_filter_limit  =     0.0;   // Minimum frequency filter limit allowed.
const float Frq_maximum_filter_limit  =  10.0E9;   // Maximum frequency filter limit allowed.
const float TMU_min_strobe_delay      =  25.00E-9; // Minimum strobe_delay allowed.            
const float TMU_max_strobe_delay      = 100.00E-6; // Maximum strobe delay allowed.
const int32 TMU_max_strobe_samples    = 1000000;   // Maximum number of strobe samples allowed.

#define TMU_user_levels 10001

enum TMU_channel_select {
    TMU_select_ch1,
    TMU_select_ch2,
    TMU_select_both
};

enum TMU_channel_source {
    TMU_pin_card_mux   = 0,
    TMU_direct_ch_path = -1
};

enum TMU_arm_source {
    TMU_direct_arm = -1,
    TMU_channel_2,
    TMU_off,
    TMU_sync_1,
    TMU_sync_2
};

enum TMU_result_type {
    TMU_average,
    TMU_std_dev,
    TMU_min,
    TMU_max,
    TMU_jitter,
    TMU_range
};

enum TMU_meas_type {
    TMU_high_pulse, // PW+
    TMU_low_pulse,  // PW-
    TMU_rise_time,  // TT+
    TMU_fall_time,  // TT-
    TMU_period,     // PER
    TMU_frequency,  // FREQ
    TMU_TPDrr,      // TPD++
    TMU_TPDrf,      // TPD+-
    TMU_TPDfr,      // TPD-+
    TMU_TPDff,      // TPD--
    TMU_Vdc,        // DC voltage
    TMU_Vstrobe,    // Strobed voltage
    TMU_Vwindow,    // Windowed voltage
    TMU_Eye,        // not a DTS test, pseudo test
    TMU_analysis,   // not a DTS test, pseudo test
    TMU_MaxTests
};

enum TMU_trigger_source     {TMU_internal_source, TMU_external_source};
enum TMU_arm_sequence       {TMU_start, TMU_stop, TMU_startfirst, TMU_stopfirst};
enum TMU_arm_input          {TMU_arm1, TMU_arm2};
enum TMU_arm_slope          {TMU_rise, TMU_fall};
enum TMU_cal_signal_control {TMU_cal_signal_off, TMU_cal_signal_1M, TMU_cal_signal_200M};

struct DTSParamStruct{
    boolean             initialized;
    boolean             newParam;
    TMU_channel_select  channel;        //  macro param
    TMU_trigger_source  armTrgSrc;      //  arming param, macro param
    TMU_arm_sequence    armEnaSeq;      //  arming param, macro param
    TMU_arm_input       armStartInp;    //  arming param
    TMU_arm_input       armStopInp;     //  arming param
    TMU_arm_slope       arm1InpSlope;   //  arming param
    TMU_arm_slope       arm2InpSlope;   //  arming param
    float               arm1InpVref;    //  arming param
    float               arm2InpVref;    //  arming param
    int32               chanPercent;    //  macro param
    float               startChanVref;  //  macro param
    float               stopChanVref;   //  macro param
    int32               armStartCount;  //  arming param
    int32               armStopCount;   //  arming param
    int32               sampleSize;     //  :ACQ:COUNT
    float               vstrobeStart;   //  strobe start delay
    float               vstrobeStop;    //  strobe stop delay
    int32               dispUserOn;     //  :DISP:USERON, ~:DISP:USEROFF
} ;

enum EVc_CTMU_PinCalFactors {
    CVLR_CAL,
    CVLF_CAL,
    CVHR_CAL,
    CVHF_CAL,
    CVH_PW_P_CAL,
    CVH_PW_M_CAL,
    CVL_PW_P_CAL,
    CVL_PW_M_CAL,
    RISE_CAL,
    FALL_CAL,
    POGO_CAL,
    LDBD_CAL,
    EVc_MAX_CTMU_PIN_CAL_FACTOR
};

enum EVc_CTMU_MeasVals {
    CH1_PWPLUS,
    CH1_PWMINUS,
    CH2_PWPLUS,
    CH2_PWMINUS,
    RISE_MEAS,  //TPD_PP
    FALL_MEAS,  //TPD_MM
    CVHR_MEAS,
    CVLR_MEAS,
    CVHF_MEAS,
    CVLF_MEAS,
    DCL_CLOSE,
    DCL_OPEN,
    CH1_PWPLUS_RANGE, //constants 19-28 used for debug only
    CH1_PWMINUS_RANGE,
    CH2_PWPLUS_RANGE,
    CH2_PWMINUS_RANGE,
    RISE_RANGE,
    FALL_RANGE,
    CVHR_MEAS_RANGE,
    CVLR_MEAS_RANGE,
    CVHF_MEAS_RANGE,
    CVLF_MEAS_RANGE,
    DCL_CLOSE_RANGE,
    DCL_OPEN_RANGE,
    EVc_MAX_CTMU_MEAS_VALUE
};

struct TMU_DTS_cal_factor_struct {    // Cal factor struct for external calibration process.
    float TPDpp;
    float TPDnn;
    float TPDpn;
    float TPDnp;
    float TTp_ch1;
    float TTn_ch1;
    float PWp_ch1;
    float PWn_ch1;
    float PER_ch1;
    float FRQ_ch1;
    float TTp_ch2;
    float TTn_ch2;
    float PWp_ch2;
    float PWn_ch2;
    float PER_ch2;
    float FRQ_ch2;
};

const int32  MAX_TMU_cal_factors = 1024;

struct TMU_cal_struct {
    TMU_DTS_cal_factor_struct DTS_ext_vals;
    float CVLR[MAX_TMU_cal_factors];  //CVL TPD rising cal factor
    float CVLF[MAX_TMU_cal_factors];  //CVL TPD falling cal factor
    float CVHR[MAX_TMU_cal_factors];  //CVH TPD rising cal factor
    float CVHF[MAX_TMU_cal_factors];  //CVH TPD falling cal factor
    float CVHPWP[MAX_TMU_cal_factors];  //CVH Pulse width high cal factor
    float CVHPWM[MAX_TMU_cal_factors];  //CVH Pulse width low cal factor
    float CVLPWP[MAX_TMU_cal_factors];  //CVL Pulse width high cal factor
    float CVLPWM[MAX_TMU_cal_factors];  //CVL Pulse width low cal factor
    float RISE[MAX_TMU_cal_factors];  //Rise time cal factor
    float FALL[MAX_TMU_cal_factors];  //Fall time cal factor
    float POGO[MAX_TMU_cal_factors];  //DCL to pogo pin path length
    float LdBd[MAX_TMU_cal_factors];  //Users loadboard trace length
};

#if defined(THIS_IS_FOR_THE_NEW_CAL_FACTOR_STUCTURE)
class eVt_CTMU_CalFactors {
private:
    float extern_cal_factors[EVc_MAX_CTMU_EXT_CAL_FACTOR];
    float pin_cal_factors[EVc_MAX_CTMU_PIN_CAL_FACTOR][PINS_PER_TPA];
public:
    void InitCalFacts();
    eVt_CTMU_CalFactors() { InitCalFacts(); }
    ~eVt_CTMU_CalFactors() { };
};
#endif

extern TMU_cal_struct TMU_cal_factors;

class eVt_wtdts {
// All methods return a status value. If this value is zero then the method was executed correctly. Any non-zero
// value refeclts an error. The error values above can be used to further qualify the type of error that has occured. 
public:
    ~eVt_wtdts(void); // Destructor to close instrument.
    static eVt_wtdts* allocateTmu(boolean extDTS = FALSE); // Create an object if it does not exist
    void  get_wtdts_id();  // Returns the ID of the WaveTek DTS instrument.
    int16 get_rev_number(void) { return wtdts_rev_number; }
    int32 initialize(void);  // Initialize gets the instrument ready for use. This method initializes the instrument and loads the stored states for the various measurements. It is automatically called by the constructor but is also made available for direct access.
    int32 load_cal_factors(TMU_DTS_cal_factor_struct &cal_factors); // Cal factors to place into the WTS instrument.
    int32 select_cal_signal(const TMU_cal_signal_control cal_signal);  // Select  cal signal mode.
/*
    Select_sources allows the user to select the connection path of the four inputs to the wtdts instrument.
    The four inputs to the instrument are; Channel 1 (CH1), Channel 2 (CH2), Arm1 (ARM1) and Arm2 (ARM2).
    The two main inputs, CH1 and CH2 are used to make the measurements while the arming signals, ARM1 and ARM2
    are used to precondition and qualify the measurement process. CH1 can be set to one of three choices;
    the identifier "TMU_pin_card_mux" which connects the CH1 through the pin cards, the identifier
    "TMU_direct_ch_path" which connects CH1 directly to the loadboard and the identifier "TR_NO_INT" which does
    not change the connection. If ch1 is set to "TMU_pin_card_mux" the high comparator output of the pin
    specified in "ch1_pin" is used. CH2 has the same three choices except that if the pin card mux is selected
    that pin's low comparator output is used. ARM1 and ARM2 have five choices; "TMU_direct_arm" which
    connects the repective ARM signal directly to the loadboard, "TMU_channel_2" which connects the ARM signal
    to the same connection as CH2, "TMU_sync_1" which connects the ARM signal to the scope sync 1 signal,
    "TMU_sync_2" which connects the ARM signal to the scope sync 2 signal (scope_sync_2 is supported on
    D100 only) or "TMU_off" which disconnects all external arm signals. The "drive on cal" arguments tell the
    object if the user wants the calibration to be accurate when the driver is on. If true the calibration
    will correct for a drive on condition. If false, then the driver off path will be calibrated correctly.
    The "site" argument is the current site for multisite testing. It defaults to site 1
*/
    int32 select_sources(const TMU_channel_source ch1, const evc_Pgid& ch1_pin,
                const TMU_channel_source ch2, const evc_Pgid& ch2_pin,
                const TMU_arm_source arm1, const TMU_arm_source arm2,
                const boolean ch1_driver_on_cal = FALSE, const boolean ch2_driver_on_cal = FALSE,
                const int site = 1);
    boolean SelectMuxPath(eVt_acmux::eVt_acmux_connect conn);  // Select a path through the ACMUX
    void SetDirectPath(void);     // set the direct path for ch1 and ch2
    void SetPinMuxPath(void);     // set the pin mux path for ch1 and ch2
    int32 SetArm1Path(TMU_arm_source mode); // set desired arm1 mode
    int32 SetArm2Path(TMU_arm_source mode); // set desired arm2 mode
    int32 SelectDigitalPin(TMU_channel_select chan, evc_Pgid pin, const int site_number = 1, boolean driver_on = FALSE);  // Select a digital pin
/*
    Direct_threshold voltages allows the user to specify the input voltage trip points for the four instrument
    functions. The functions are; Start, Stop, ARM1 and ARM2. These voltage value are only applicable in the direct
    connection path. The direct path is the only one that provides a non-buffered path from the users loadboard
    to the instrument. All other path connections go through buffers which translate the signal into ECL voltage
    swings. When these modes are selected the software will automatically set the instruments input trip points
    to the appropiate ECL levels. Legal voltage values are between -3.5 volts upto +3.5 volts. The resolution
    of the voltage inputs are about 0.47 millvolts. Entering a value of TR_NO_FLOAT will leave the voltage
    value at the last programmed value. All voltage values are set to 0.0v at the creation of the TMU object.
*/
    int32 direct_threshold_voltages(const float start_vref, const float stop_vref, const float arm1_vref = 0.0, const float arm2_vref = 0.0);
/*
    Trigger setup allows the user to specify the conditions for triggering the meter. Trigger parameters allow the
    user to qualify the measurement process by selecting conditions which must be met before the measurement
    can be performed. Please refer to the comment behind each parameter for a description of the legal values.
*/
    int32 trigger_setup(const TMU_meas_type type, const TMU_trigger_source source,
                const TMU_arm_sequence sequence, const TMU_arm_input start_input,
                const TMU_arm_input stop_input, const TMU_arm_slope arm1_slope,
                const TMU_arm_slope arm2_slope, const int32 start_count = 1,
                const int32 stop_count = 1, const int32 sample_size = TR_NO_INT,
                const TMU_channel_select channel = TMU_select_ch1, const int32 level_percent = TR_NO_INT);
    int32 SetFunctionParams(TMU_meas_type func, DTSParamStruct paramVals);  // Collect together the function parameters and update DTS
    void  GetDTSSetup(void);  // Return the Wavecrest parameters for the currently selected function
/*
    Measure provides the user with the ability to enable a measurement. This statement places the meter in a
    position to make a measurement based upon the criteria for arming and triggering. It also provides the
    ability to select the type of measurement, the sample size of the measurement process, which channel to
    use when doing single channel measurements and the selection of the voltage threshold sources.
    The measurement type is one of 
      TMU_high_pulse       - A single channel measurement of positive pulse width.
      TMU_low_pulse        - A single channel measurement of negitive pulse width.
      TMU_rise_time        - A single channel measurement of rise time.
      TMU_fall_time        - A single channel measurement of fall time.
      TMU_period           - A single channel measurement of period. 
      TMU_frequency        - A single channel measurement of frequency. 
      TMU_TPDrr            - A double channel measurement of prop delay from rising edge to rising edge.
      TMU_TPDrf            - A double channel measurement of prop delay from rising edge to falling edge.
      TMU_TPDfr            - A double channel measurement of prop delay from falling edge to rising edge.
      TMU_TPDff            - A double channel measurement of prop delay from falling edge to falling edge. 
        Sample size is an integer in the range of 1 to 1000000 or "TR_NO_INT" which will not alter the value.
        Channel is either ch1 or ch2 and selects the channel to use for all single channel measurements.
    Level percentage specifies what type of levels to use for the measurements. The choices are TMU_user_levels
    which select the absolute values specifed in the statement "direct_threshold_voltages" or a percentage
    from 0 through 100 specifing a percentage of the peak to peak swing. The number specified will be 
    applied to the START channel while the STOP channel will be set to 100-start value. Ex: 10 will set
    the START value to 10% and the STOP value to 90%. Use the instruction "get_results" to retrieve the
    data after a measurement has taken place. Percentage is only valid in direct mode.
*/
    int32 measure(const TMU_meas_type type, const int32 sample_size = 1, const TMU_channel_select channel = TMU_select_ch1, const int32 level_percentage = TMU_user_levels);
/*
    Get_results provides the user with the ability to retrieve some statistical data after a measurement
    has taken place. The data which can be retrieved includes:
       TMU_average  - returns the average of all measurements over the sample size. 
       TMU_min      - returns the minimum of all measurements over the sample size. 
       TMU_max      - returns the maximum of all measurements over the sample size. 
       TMU_jitter   - returns the jitter of all measurements over the sample size. 
       TMU_std_dev  - returns the standard deviation over all measurements. 
       TMU_range    - returns the range of all measurements over the sample size. 
    Please note that if the sample size is one (set in "measurement" statement) then average will equal
    both min and max and std_dev and range will both be zero. The last argument is used to allow the user
    to specify the maximum time allowed for a measurement.If a measure is requested and the trigger
    event has not occured by the time the measure time value expires then an error will be reported.
    The range of measure time allowed is from 0 to 5sec. The type for "value" must be a double.
*/
    int32 get_results(double &value, const TMU_result_type type, const float measure_time = TMU_default_measure_time, float sim_value = 0.0);
/*
    The following two methods return the accuracy parameters of the instrument. They will provide the user
    with the worst case accurace tolerance for the conditions under which the last measurement was
    taken. Get_timing_tolerance returns the timing tolerance in seconds of the measurement while
    Get_voltage_tolerance returns the voltage tolerance in volts.
*/
    int32 get_timing_tolerance(float &tolerance);
    int32 get_voltage_tolerance(float &tolerance);
/*
    The setup filter method allows control of the filter mechanism of the Wavetek. This features limits the
    values that are processed by the statistics. The filter may be turned off or on by using the first argument.
    The default value is off. The minimum and maximum limits are set by the next two arguments and are only         
    valid if the filter features is enabled. The limits for both values are -2.5Seconds to 2.5Seconds. In
    addition to these absolute limits the maximum limit must always be greater than the minimum limit.When
    using the filter feature there is a limit of 8000 samples.
*/
    int32 setup_filter(boolean enable_filter = FALSE, float min_limit = TMU_minimum_filter, float max_limit = TMU_maximum_filter);
/*
    The get_measurement_array returns each and every value from the most recent TMU measurement. It is intended
    to be used when more than one sample is used. If only one sample is used to make a measurement then this method
    will return the same as the average from get_results. The floating point values are returned in the "array" pointer.
    This array must be a floating point array greater than or equal to the number of samples requested. The number of 
    samples requested is input into the "number_of_points" argument. If the number of samples available is less than
    the number_of_points value then the array will be truncated to the specified value. If the number_of_points argument
    is larger than the samples available then the argument number_of_points will be modified to indicate the actual
    number of samples returned in the array. In all cases, the returned value is the number of valid measurements samples
    in the array.
*/
/*
    The following methods provide support for the strobe capability of the Wavetek. The "calibrate_strobe" method is
    called to null out the path length differences in the ARM channel. Before this method is called the CAL1 signal
    must be connected to the CH1 input and the CAL2 signal must be connected to the ARM1 input. The calibration 
    process takes about 31seconds to complete. The "measure_strobe" method is called to setup and begin the measurement.
    Its input parameters are which channel to use, the strobe start point (referenced to the arm signal), the strobe
    stop point and the number of samples inside this range. The minimum delay is 8ns and the maximum delay is 130ns.
    The final method "get_strobed_measurement_array" returns the float values representing the voltages measured at 
    each of the strobed points.
*/
    int32 measure_strobe(TMU_channel_select channel, float strobe_start, float strobe_stop, int32 number_of_samples);
    int32 get_strobed_measurement_array(int32 &number_of_points, float* array);
    int32 measure_dc_voltage(double &value, const TMU_channel_select channel = TMU_select_ch1);  // The measure_DC_voltage mesaures the DC voltage on the selected input channel.
/*
    The eye_width function is a mechanism to measure the jitter of a non-clocked device. The technique employed for
    process is to perform a pulse width measurement followed by a period measurement.  For each of the two measurements,
    an array is returned with all points in the measurement.  The array is indexed by the stop event.  For the pulse
    width example, the user may specify the start count as 1, the low stop count as 1, and the high stop count as 20.
    This will return 20 measurements of incrementing pulse width effectively finding actual placement of all data '0'
    events.  The subsequent period measurement finds all data '1' events.  The modulo of each measurement is divided
    by the defined bit cell period will produce a spread equal to te jitter.  This jitter value subtracted from the 
    bit cell yields the eye width. This routine only returns the array of data.  The Test Method processes the data
    for the resultant eye width and jitter value.
*/
    int32 data_analysis(float* data_array, TMU_meas_type meas_type, const int32 start_count,
            const int32 low_stop_count, const int32 high_stop_count, const TMU_channel_select channel);
    int32 load_calfile_into_object(boolean initialize_to_zero);  // Loads the calfactors from the disk file into the objects storage.
protected:
/* 
    The constructor is called to acquire an wtdts instrument object on which to make measurements. Since
    there must be exactly one instance of eVt_wtdts class for the internal DTS (CTMU) and one for the external,
    the constructor is protected and member function allocateTmu() is provided.
*/
    eVt_wtdts(int32 &status, const int16 test_head = 1,
              const int16 device_address = TMU_internal_wtdts_address, const int16 make_acmux_object = TRUE);
private:
    boolean         C3GInstalled;            // C3G installed flag
    boolean         C3GExtArmUpdateNeeded;   // C3G ext. arm update flag
    CTMU_parameters C3GParameters[CTMU_DIRECT_CHANNEL_NUMBER];// C3G measurement parameters
    unsigned short  C3GChan[CTMU_DIRECT_CHANNEL_NUMBER]; // C3G test-channels numbers
    unsigned short  C3GRefChan;              // C3G reference-channel number

    static eVt_wtdts* DTS;       // unique instance of eVt_wtdts class for system DTS
    static eVt_wtdts* XDTS;      // unique instance of eVt_wtdts class for external DTS
    void     ClearDTS(int32 timeout = 1000);                           // issue clear to DTS, return FALSE on timeout
    boolean  WaitForStatusBit(char status, int32 timeout = 1000);      // wait for given status, FALSE on timeout
    boolean  Wait_for_status_time(int16 status, int32 timeout);
    boolean  Wait_for_status_count(int16 status, int32 timeout = 1000);
    int32    check_meter_status();  // Check meter for any errors and set LRWNV variable.
// Define the current state of the arming and provide one set per function type though some are not primitive DTS functions
    DTSParamStruct testParams[TMU_MaxTests];
//---- Define a structure with default values in case test method gets confused
    DTSParamStruct  initVals;
    TMU_channel_select   currMsrChan;
    TMU_meas_type currFunc;
    int32         last_request;              // Internal status variable
    int16         actual_test_head;          // The actual test_head that is being used.
    int16         acmux_object_active;       // Signifies that the ACMUX object is supossed to be valid.
    eVt_gpib*     wtdts_ptr;                 // Pointer interface into the TMU instrument object.
    eVt_acmux*    acmux_ptr;                 // Pointer to ACMUX object.
    boolean       trigger_pending;           // Indicates that a trigger was supposed to happen.
    boolean       obj_valid;                 // Indicates that the object is valid.
    int16         last_ch1_mux_pin;          // Last pin connected to ch1 mux path pin.           
    int16         last_ch2_mux_pin;          // Last pin connected to ch2 mux path pin.           
    int32         ch1_tc;                    // Current ch1 tester channel.
    int32         ch2_tc;                    // Current ch2 tester channel.
    float         measurement_delay;         // Allowed delay for measurements. 
    int16         ch1_direct;                // Indicates if ch1 is connected to direct path.
    float         start_direct_vref;         // direct setting for channel 1 (start) reference voltage
    float         start_pinmux_vref;         // pinmux setting for channel 1 (start) reference voltage
    int16         ch2_direct;                // Indicates if ch2 is connected to direct path.
    float         stop_direct_vref;          // direct setting for channel 2 (stop) reference voltage
    float         stop_pinmux_vref;          // pinmux setting for channel 2 (stop) reference voltage
    int16         arm1_direct;               // Indicates if arm1 is connected to direct path.
    float         arm1_direct_vref;          // direct setting for arm1 reference voltage
    float         arm1_pinmux_vref;          // pinmux setting for arm1 reference voltage
    int16         arm2_direct;               // Indicates if arm2 is connected to direct path.
    float         arm2_direct_vref;          // direct setting for arm2 reference voltage
    float         arm2_pinmux_vref;          // pinmux setting for arm2 reference voltage
    float         v_start_strobe;            // direct setting voltage strobe start delay
    float         v_stop_strobe;             // direct setting voltage strobe stop delay
    TMU_meas_type stored_measurement_type;   // Stored measurement type from measure for drive on cal.
    boolean       stored_ch1_driver_on_cal;  // Stored flag from select sources for drive on cal.
    boolean       stored_ch2_driver_on_cal;  // Stored flag from select sources for drive on cal.
    int32         stored_last_sample_size;   // Last specified sample size. 
    boolean       ARM_buffer_with_zero_ref;  // Identifies ACMUX box with ARM buffer that centers around 0V.
    boolean       percentage_used;           // Indicates if percentages are used instead of user voltages.
    float         last_average_value;        // Last measured average value
    float         last_stddev_value;         // Last measured stddev value
    float         last_min_value;            // Last measured min value
    float         last_max_value;            // Last measured max value
    int16         wtdts_model_number;        // Indicates wtsdts model number (number after the "-")
    int16         wtdts_rev_number;          // Indicates wtsdts revision number (number before the ".")
    int16         wtdts_dash_number;         // Indicates wtsdts dash number(number after the ".")
    double        CH1_RTD_value, CH2_RTD_value;
}; // eVt_wtdts

// Global declarations which are defined in tm_analysis.cxx but placed here to provide 
// access for the customer compiles
extern eVt_wtdts* EVt_TMU_pointer;
extern boolean    EVt_external_TMU_enabled;
#endif  //#ifndef WTDTS2070_HXX
