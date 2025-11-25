
/*###############################################################################################################

   File: ev_TM_tmuplus.hxx

   author: Andy Day

   purpose: Include file to supply the interface for the CTMUX / TMU+ (time interval measurement instrument).

   note:

   History: 03/28/2000  Initial release.

###############################################################################################################*/

#ifndef EV_TM_TMUP_HXX
#define EV_TM_TMUP_HXX



#include <ev_ActionPacket.hxx>
#include <Pgid.hxx>
#include <evc_Pgid.hxx>

#define 	EVt_CONNECTED_TO_TESTER 	tr_sp->hwp_to_hw

const int16 CTMUX_default_sample_size          =    1;           // Defualt sample size for acpmu measurements.
const int16 CTMUX_default_wtdts207x_address    =    5;           // Default instrument address.
const int16 CTMUX_output_string_max_length     =   60;           // Maximum length of returned string from instrument.
const int16 CTMUX_tr_min_pin                   =    0;           // Minimum legal pin.
const int16 CTMUX_tr_max_pin                   =  511;           // Maximum legal pin.
const int16 CTMUX_min_arming_counts            =    0;           // Minimum legal arming counts.
const int32 CTMUX_max_arming_counts            =  131072;        // Maximum legal arming count.
const float CTMUX_def_meas_delay               =    3.0;         // Default measure time.
const float CTMUX_default_GPIB_timeout         =    5.0;         // Default GPIB timeout.
const float CTMUX_direct_attenuation_ratio     =    3.16227766016838; // 10db direct path attenuators.

/*  The following are error messages that are returned in the "last_request_was_not_valid" variable.  */

typedef	enum 
{
	CTMUX_success                        =    0,     // Alls well. No error.
	CTMUX_initialization_error           =    1,     // Error in initialization.
	CTMUX_general_error                  =    2,     // General unexpected error.
	CTMUX_gpib_timeout                   =    3,     // GPIB bus timeout.
	CTMUX_gpib_error                     =    4,     // GPIB error.
	CTMUX_device_error                   =    5,     // Device error.
	CTMUX_execution_error                =    6,     // Execution error.
	CTMUX_command_error                  =    7,     // Command error.
	CTMUX_query_error                    =    8,     // Query error.
	CTMUX_calibration_failed             =   12,     // Instrument failed the calibration process.
	CTMUX_voltage_value_out_of_range     =   13,     // Illegal voltage.
	CTMUX_sample_size_out_of_range       =   14,     // Sample size is too small or too large.
	CTMUX_D50_scope_sync_2_not_legal     =   15,     // Scope sync 2 not supported on D50 testers.
	CTMUX_illegal_mux_path_pin           =   16,     // Illegal pin selection.
	CTMUX_illegal_measurement_type       =   17,     // Illegal measurement type.
	CTMUX_illegal_arm_source             =   18,     // Illegal source for arm signal.
	CTMUX_illegal_arming_count           =   19,     // Illegal arming count number.
	CTMUX_illegal_arming_slope           =   20,     // Illegal slope for arm signal.
	CTMUX_illegal_arming_input           =   21,     // Illegal input for arm signal.
	CTMUX_illegal_arming_sequence        =   22,     // Illegal sequence for arm signal.
	CTMUX_illegal_arming_mode            =   23,     // Illegal mode for arm signal.
	CTMUX_illegal_channel_selection      =   24,     // Illegal channel selection.
	CTMUX_illegal_level_percentage       =   25,     // Illegal level percentage requested.
	CTMUX_measure_time_out_of_range      =   26,     // Illegal measure time requested.
	CTMUX_no_trigger_happened            =   27,     // Measurement did not trigger.
	CTMUX_illegal_test_head              =   28,     // Non valid test head.
	CTMUX_calfile_not_found              =   29,     // Could not find or read expected calfile.
	CTMUX_illegal_path_mixture           =   30,     // Cannot mix mux and direct paths as yet.
	CTMUX_percentage_not_direct          =   31,     // Cannot use percentages unless all channels are in direct mode.
	CTMUX_illegal_error_number           =   32,     // Invalid error number for get_error_string.
	CTMUX_illegal_filter_limit           =   33,     // Illegal minimum and/or maximum filter limit.
	CTMUX_illegal_response_to_MEAS       =   34,     // Illegal response to get all samples.
	CTMUX_illegal_wtdts207x_rev_number   =   35,     // Unable to read rev and dash number correctly or illegal value.
	CTMUX_illegal_strobe_delay           =   36,     // Strobe delay either too small or too large.
	CTMUX_illegal_strobe_increment       =   37,     // Strobe increment either too small or too large.
	CTMUX_illegal_strobe_samples         =   38,     // Number of strobe sample either too small or too large.
	CTMUX_illegal_response_to_EYE_WIDTH  =   39,     // Eye Width argument error.

	CTMUX_object_not_valid               =   50,     // acmux_object is not valid.
	CTMUX_acmux_not_responding           =  100,     // ACMUX box is not responding to request.
	CTMUX_acmux_object_not_valid         =  101,     // acmux_object is not valid.
	CTMUX_acmux_gpib_timeout             =  102      // GPIB bus timeout. No response from ACMUX.

} CTMUX_ERR_RTN;

/*  The following are limits that are used throughout the various methods. */
const float CTMUX_max_threshold_voltage     =   1.1 * CTMUX_direct_attenuation_ratio;
                                                              // Maximum threshold voltage allowed.
const float CTMUX_min_threshold_voltage     = - 1.1 * CTMUX_direct_attenuation_ratio;
                                                              // Minimum threshold voltage allowed.
const float CTMUX_ecl_CH_threshold_voltage  =    0.00;        // Threshold voltage for CH1/2 levels.
const float CTMUX_ecl_ARM_threshold_voltage = -  0.25;        // Threshold voltage for ARM1/2 levels.

const int32 CTMUX_min_sample_size           =    1;           // Minimum number of averages.
const int32 CTMUX_max_sample_size           = 1000000;        // Maximum number of averages.
const int32 CTMUX_min_level_percentage      =    1;           // Minimum percentage.
const int32 CTMUX_max_level_percentage      =  100;           // Maximum percentage.

const float CTMUX_min_measure_time          =    0.0;         // Minimum measurement time.
const float CTMUX_max_measure_time          =  200.0;         // Maximum measurement time.

const float CTMUX_minimum_filter_limit      =   -2.49;        // Minimum filter limit allowed.
const float CTMUX_maximum_filter_limit      =    2.49;        // Maximum filter limit allowed.

const float CTMUX_minimum_strobe_delay      =    8.00E-9;     // Minimum strobe_delay allowed.
const float CTMUX_maximum_strobe_delay      =  130.00E-9;     // Maximum strobe delay allowed.
const int32 CTMUX_maximum_strobe_samples    =     2000;       // Maximum number of strobe samples allowed.

const int32 CTMUX_user_levels = 10001;

typedef enum			//	select which channel to use
{
	CTMUX_input1, 
	CTMUX_input2

} CTMUX_channel_select;

typedef enum			//	select signal path
{
	CTMUX_direct_ch_path = -1, 
	CTMUX_pin_card_mux

} CTMUX_ch_channel_source;

typedef enum			//	select source for arming
{
	CTMUX_direct_arm_path = -1, 
	CTMUX_channel_2, 
	CTMUX_off, 
	CTMUX_scope_sync_1, 
	CTMUX_scope_sync_2

} CTMUX_arm_channel_source;

typedef enum			//	select what type of results to return
{
	CTMUX_average, 
	CTMUX_std_dev, 
	CTMUX_min, 
	CTMUX_max, 
	CTMUX_jitter, 
	CTMUX_range

} CTMUX_result_type;

typedef enum			//	select type of measurement to be made
{
	CTMUX_high_pulse_width, 
	CTMUX_low_pulse_width, 
	CTMUX_rise_time, 
	CTMUX_fall_time, 
	CTMUX_period,
	CTMUX_frequency, 
	CTMUX_TPDrr, 
	CTMUX_TPDrf, 
	CTMUX_TPDfr, 
	CTMUX_TPDff, 
	CTMUX_Eye, 
	CTMUX_Analysis

} CTMUX_meas_type;

typedef enum		//	source of arming
{
	CTMUX_auto, 
	CTMUX_external

} CTMUX_arming_mode;

typedef enum		//	select the arming sequence to use
{
	CTMUX_start, 
	CTMUX_stop, 
	CTMUX_startfirst, 
	CTMUX_stopfirst

} CTMUX_arming_seq;

typedef enum		//	select the arming input to use
{
	CTMUX_arm1, 
	CTMUX_arm2

} CTMUX_arming_input;

typedef enum		//	select the arming slope direction
{
	CTMUX_rise, 
	CTMUX_fall

} CTMUX_arming_slope;

typedef enum		//	select the calibration signal
{
	CTMUX_cal_signal_off, 
	CTMUX_cal_signal_1M, 
	CTMUX_cal_signal_200M

} CTMUX_cal_signal_control;

/* ####################################################################################################*/

//	Calibration factors which may be subject to change later

//	NOTE : PROBRABLY MOVES AGAIN LATER

const int32  MAX_CTMUX_cal_factors = 1024 + 10;

struct CTMUX_offsets
{
      tr_float_t TPDpx;
      tr_float_t TPDnx;
      tr_float_t TPDxn;
      tr_float_t TPDxp;
      tr_float_t TTp;
      tr_float_t TTn;
      tr_float_t PWp;
      tr_float_t PWn;
      tr_float_t PEr;
      tr_float_t LdBd;
      tr_float_t SPARE;
};

struct CTMUX_ARM_offsets
{
      tr_float_t Arm1;
      tr_float_t Arm2;
      tr_float_t SPARE;
};

struct CTMUX_full_cal_t
{
      struct CTMUX_offsets CH1_cal;
      struct CTMUX_offsets CH2_cal;
      struct CTMUX_ARM_offsets ARM_cal;
};

struct CTMUX_DTS_cal_factor_struct {    // Cal factor struct for external calibration process.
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

struct CTMUX_cal_struct {
    CTMUX_DTS_cal_factor_struct DTS_ext_vals;
    float CVLR[MAX_CTMUX_cal_factors];
    float CVLF[MAX_CTMUX_cal_factors];
    float CVHR[MAX_CTMUX_cal_factors];
    float CVHF[MAX_CTMUX_cal_factors];
    float CVHPWP[MAX_CTMUX_cal_factors];
    float CVHPWM[MAX_CTMUX_cal_factors];
    float CVLPWP[MAX_CTMUX_cal_factors];
    float CVLPWM[MAX_CTMUX_cal_factors];
    float RISE[MAX_CTMUX_cal_factors];
    float FALL[MAX_CTMUX_cal_factors];
    float POGO[MAX_CTMUX_cal_factors];
    float LdBd[MAX_CTMUX_cal_factors];
    };

CTMUX_cal_struct  CTMUX_cal_factors;
CTMUX_cal_struct  NEW_CTMUX_CAL_FACTORS;


/* #########################################################################################################*/

enum TMU_Meas_type
{
	TPD_RISE_TO_RISE = 0,
	TPD_RISE_TO_FALL,
	TPD_FALL_TO_RISE,
	TPD_FALL_TO_FALL,
	HIGH_PULSE_WIDTH,
	LOW_PULSE_WIDTH,
	PERIOD_MEAS,
	FREQUENCY_MEAS,
	RISE_TIME,
	FALL_TIME,
	EYE_WIDTH

} ;

struct ev_TmupState 
{
    unsigned short Flags;
    unsigned short Channel;
    float IRange;
    TMU_Meas_type MeasType;

    void ClearFlags () { Flags = 0; }
    void SetFlags (unsigned short newFlags) { Flags |= newFlags; }
    void InitChannel (unsigned short channel) { Channel = channel; }
    void SetMeas  (TMU_Meas_type Type, float Range = TR_NO_FLOAT);
    void SetConnected (int connected);
    void Restore (ev_TmupState &state);
    void Print ();

  private:
    /* The following Set functions should only be used to restore a cache.
       This is only done to clean up the Restore code.  I anticipated
       having to do some other wierd things while setting the values, but
       so far I have not had to.
    */
    void SetIRange        (float val)   { IRange        = val; }
    void SetMeasType      (TMU_Meas_type iv) { MeasType      = iv; }
};

/* ############################################################################## */

//	CLASS FOR DELAING WITH THE TMU PLUS

class ev_TMUP_TM 
{
  public:

    ev_TMUP_TM ();		//	constructor
    ~ev_TMUP_TM ();		//	destructor

    /* Get_dts207x_id returns the ID of the WaveTek DTS-207x instrument. */

    CTMUX_ERR_RTN get_wtdts207x_id          // Return the ID of the WaveTek instrument..
           (char* id,                       // Argument which contains the ID string.
            int16 &revision_number,         // Return the revision (number before the ".").
            int16 &dash_number);            // Return the dash (number after the ".").

    /* Prepare the instrument for use. This method initializes the instrument and loads the stored states for
       the various measurements. It is called by the constructor but is also available for direct access. */

    CTMUX_ERR_RTN initialize (void);        // Initialize instrument.

    /*  Get error string will convert an error number into a string that provides an english description of the
        corresponding error number. The size of the return string must be at least 80 chars long.*/

    CTMUX_ERR_RTN get_error_string          // Converts error number to string for user display.
        (CTMUX_ERR_RTN error_number,        // Error number.
                 char *error_string);       // Error string that contains message.

    /* calibrate_internal and calibrate_external perform the internal and external auto calibrations respectively.
       Internal calibration takes about 300 seconds while external cal takes only about 10 seconds. load_cal_factors
       is a method used by the calibration process to load a specific set of calfactors into the WTD207x. 
	   select_cal_signal is used by diagnostics and initialization routines to control the CAL1 and CAL2 portS 
       of the Wavecrest. */

    CTMUX_ERR_RTN calibrate_internal (void);             // Calibrates all internal instrument resources.
    CTMUX_ERR_RTN calibrate_external                     // Calibrates external instrument resources.
           (CTMUX_DTS_cal_factor_struct &cal_factors);   // Cal factors returned.
    CTMUX_ERR_RTN load_cal_factors                       // Load calfactors into ACPMU box.
           (CTMUX_DTS_cal_factor_struct &cal_factors);   // Cal factors to place into the WTS instrument.
    CTMUX_ERR_RTN select_cal_signal                      // Disable or select calibration signal at cal ports.
           (const CTMUX_cal_signal_control cal_signal);  // Select  cal signal mode.

     /* 
	 ** Select_sources allows the user to select the connection path of the four inputs to the wtdts207x instrument.
     **
     ** Four inputs to the instrument are: 
	 **		Channel 1 (CH1), 
	 **		Channel 2 (CH2), 
	 **		Arm1      (ARM1) 
	 **		and Arm2  (ARM2).
     **
     ** The two main inputs, CH1 and CH2 are used for measurements while the arming signals, ARM1 and ARM2
	 ** are used to precondition and qualify the measurement process. 
     **
	 **	CH1 can be set to one of three choices;
	 **		"CTMUX_pin_card_mux" which connects the CH1 to the pin cards, 
	 **		"CTMUX_direct_ch_path" which connects CH1 directly to the loadboard 
	 **		and "TR_NO_INT" which leaves the connection at the present setting. 
	 **	If CH1 is set to "CTMUX_pin_card_mux" the high comparator output of the pin specified in "ch1_pin" is used. 
	 **	CH2 has the same three choices except if the pin card mux is selected the pin's low comparator output is used.
     **
	 **	ARM1 and ARM2 have five choices: 
	 **		"CTMUX_direct_arm_path" which connects the repective ARM signal directly to the loadboard,
	 **		"CTMUX_channel_2" which connects the ARM signal to the same connection as CH2, 
	 **		"CTMUX_scope_sync_1" which connects the ARM signal to the scope sync 1 signal,
	 **		"CTMUX_scope_sync_2" which connects the ARM signal to the scope sync 2 signal (supported on D100 only)
	 **		or "CTMUX_off" which disconnects all external arm signals. 
     **
	 **	The "chx_driver_on_cal" arguments tell the object if the user wants the calibration to be accurate when 
	 **	the driver is on. If true, the calibration is correct for a driver on condition. If false, then the driver 
	 **	off path is calibrated correctly.
     **
     ** The "site" argument is the current site for multisite testing. It defaults to site 1. 
	 */

     CTMUX_ERR_RTN select_sources                  // Select the connection path.
           (const CTMUX_ch_channel_source   ch1,  // Source selection for main channel number 1.
                  evc_Pgid &ch1_pin,              // CH1 pin number if ch1 = CTMUX_pin_card_mux_select
            const CTMUX_ch_channel_source   ch2,  // Source selection for main channel number 1.
                  evc_Pgid &ch2_pin,              // CH2 pin number if ch2 = CTMUX_pin_card_mux_select
            const CTMUX_arm_channel_source arm1,  // Source selection for arm channel number 1.
            const CTMUX_arm_channel_source arm2,  // Source selection for arm channel number 2.
        	const boolean     ch1_driver_on_cal   // Calibrate CH1 with driver on.
          								= FALSE,  // Defaults to calibration for device output.
            const boolean     ch2_driver_on_cal   // Calibrate CH2 with driver on.
										= FALSE,  // Defaults to calibration for device output.
            const int         site = 1 );         // Active site for multisite testing. Defaults to site 1.

     /* 
	 **	Direct_threshold voltages allows specifying input voltage trip points for the four instrument functions.
     **	The functions are: Start, Stop, ARM1 and ARM2. These voltage values are only applicable in the direct
	 ** connection path. The direct path is the only one that provides a non-buffered path from the users loadboard
     ** to the instrument. All other connections go through buffers which translate the signal into ECL voltage
     ** swings. When these modes are selected the software automatically sets the instrument's input trip points
     ** to the appropiate ECL levels. Legal voltage values are between -3.5 volts upto +3.5 volts. The resolution
     ** of the voltage inputs is about 0.47 millivolts. Entering a value of TR_NO_FLOAT leaves the voltage value
     ** at the last programmed value. All voltage values are set to 0.0v at the creation of the acpmu object. 
	 */

     CTMUX_ERR_RTN direct_threshold_voltages    // Specify voltage levels for direct connection mode.
           (const float start_vref,             // Source selection for ch1 start event.
            const float stop_vref,              // Source selection for ch1 stop event.
            const float arm1_vref = 0.0,        // Source selection for arm channel number 1. Default 0.0 volts.
            const float arm2_vref = 0.0 );      // Source selection for arm channel number 2. Default 0.0 volts.

     /* 
	 **	Trigger setup allows the user to specify the conditions for arming the meter. Trigger parameters
	 **	qualifies the measurement process by selecting conditions to be met before the measurement can be 
	 **	performed. Please refer to the comment behind each parameter for a description of the legal values.  
	 */

     CTMUX_ERR_RTN trigger_setup                  // Setup arming conditions.
       (const CTMUX_arming_mode  mode,   	  // Arming mode: CTMUX_auto or CTMUX_external.
        const CTMUX_arming_seq   sequence,    // CTMUX_start, CTMUX_stop, CTMUX_startfirst or CTMUX_stopfirst.
        const CTMUX_arming_input start_input, // CTMUX_arm1 or CTMUX_arm2.
        const CTMUX_arming_input stop_input,  // CTMUX_arm1 or CTMUX_arm2.
        const CTMUX_arming_slope arm1_slope,  // CTMUX_rise or CTMUX_fall.
        const CTMUX_arming_slope arm2_slope,  // CTMUX_rise or CTMUX_fall.
        const int32   start_count = 1,        // An integer between 1 and 131072 inclusive. Default is 1.
        const int32   stop_count  = 1 );      // An integer between 1 and 131072 inclusive. Default is 1.

   
     /* 
	 ** Measure provides the ability to enable a measurement. This statement places the meter in a position 
	 **	to make a measurement based upon the criteria for arming. It provides the ability to
	 **	select the type of measurement, the sample size of the measurement, which channel to use when doing 
	 **	single channel measurements and the selection of the voltage threshold sources.
	 **
     ** type is one of:
     **  	CTMUX_high_pulse_width - A single channel measurement of positive pulse width.
     **  	CTMUX_low_pulse_width  - A single channel measurement of negitive pulse width.
     **  	CTMUX_rise_time        - A single channel measurement of rise time.
     **  	CTMUX_fall_time        - A single channel measurement of fall time.
     **  	CTMUX_period           - A single channel measurement of period.
     **  	CTMUX_frequency        - A single channel measurement of frequency.
     **  	CTMUX_TPDrr            - A double channel measurement of prop delay from rising edge to rising edge.
     **  	CTMUX_TPDrf            - A double channel measurement of prop delay from rising edge to falling edge.
     **  	CTMUX_TPDfr            - A double channel measurement of prop delay from falling edge to rising edge.
     **  	CTMUX_TPDff            - A double channel measurement of prop delay from falling edge to falling edge.
	 **
     ** sample_size is an integer in the range of 1 to 1000000, or "TR_NO_INT" which leaves the value unchanged.
	 **
     ** channel is either CH1 or CH2 and selects the channel to use for all single channel measurements.
	 **
     ** level_percentage specifies type of levels to use for the measurements. Choices are CTMUX_USER_LEVELS
     ** to select the absolute values specifed by the statement "direct_threshold_voltages", or a percentage
     ** from 0 through 100 specifing the percentage of the peak to peak swing. The number specified is applied 
	 ** to the START channel while the STOP channel is set to 100 - start value. 
	 **		Ex: 10 sets the START value to 10% and the STOP value to 90%. 
	 ** Use instruction "get_results" to retrieve the data after a measurement is taken. 
	 ** Percentage only valid in direct mode.  
	 */

     CTMUX_ERR_RTN measure                     // Enables the meter to take a measurment.
           (const CTMUX_meas_type type,        // Select type of measurement to perform
            const int32 sample_size            // Select sample size: 1 to 1,000,000.
              	= CTMUX_default_sample_size,   // Defaults to a sample size of 1.
            const CTMUX_channel_select channel // Channel selection for single measurements.
			  	= CTMUX_input1,            	   // Defaults to channel 1.
			const int32 level_percentage       // Select the source of the levels.
				= CTMUX_user_levels,           // Defaults to absolute user levels.
            boolean looping_pattern = FALSE ); // If true do not add delay for measurement. Default is false.

     /* 
	 **	get_results provides the ability to retrieve statistical data after a measurement is taken. The 
	 **	type of value must be double.
	 **
	 **	data which can be retrieved includes:
     **   	CTMUX_average  - returns the average of all measurements over the sample size.
     **   	CTMUX_min      - returns the minimum of all measurements over the sample size.
     **   	CTMUX_max      - returns the maximum of all measurements over the sample size.
     **   	CTMUX_jitter   - returns the jitter of all measurements over the sample size.
     **   	CTMUX_std_dev  - returns the standard deviation over all measurements.
     **   	CTMUX_range    - returns the range of all measurements over the sample size.
	 **
     **	Please note if the sample size is one (using "measurement" statement) then average equals both
     **	min and max. The std_dev and range are both zero. 
	 **
	 **	The last argument specifies a timeout for the measurement. If a measure is requested and the
	 **	trigger event does not occur within the timeout value, an error is reported.  The range for timeout 
	 **	is 0 to 5 sec.
	 */

     CTMUX_ERR_RTN get_results              // Reads the selected parameter.
           (double &value,                  // Returns the requested parameter.
            const CTMUX_result_type type,   // Select the parameter to be returned.
			const float measure_time        // Select the measure timeout.
              = CTMUX_def_meas_delay);   	// Default value.

     /* 
	 **	The following two methods return accuracy parameters for the instrument. Each provides the worst 
	 **	case accuracy for previous measurement. get_timing_tolerance returns the timing tolerance in seconds 
	 **	of the measurement while get_voltage_tolerance returns the voltage tolerance in volts.
	 */

     CTMUX_ERR_RTN get_timing_tolerance        // Return instruments worst case timing accuracy tolerance.
           (float &tolerance);                 // Instruments timing accuracy tolerance in seconds.
     CTMUX_ERR_RTN get_voltage_tolerance       // Return instruments worst case voltage accuracy tolerance.
           (float &tolerance);                 // Instruments voltage accuracy tolerance in volts.

     /* 
	 **	The setup_filter method allows control of the filter mechanism of the Wavetek. This feature limits the
     **	values processed by the statistics. The filter may be turned off or on with the first argument. The
     **	default value is off. Minimum and maximum limits are set by the next two arguments and are only valid 
	 **	if the filter is enabled. Limits for both values are -2.5 seconds to 2.5 seconds. In addition to these 
	 **	absolute limits, the maximum limit must always be greater than the minimum limit. when using the filter,
	 **	there is a limit of 8000 samples. 
	 */

     CTMUX_ERR_RTN setup_filter                // Enable or diable filter function; set filter limit.
            (boolean enable_filter = FALSE,    // If true filter function enabled. False disables. Default off.
			float min_limit                    // Limit for minimum filter value.
				 = CTMUX_minimum_filter_limit, // Defaults to -2.5 sec.
			float max_limit                    // Limit for maximum filter value.
				 = CTMUX_maximum_filter_limit);// Defaults to 2.5 sec.

     /* 
	 **	The get_measurement_array returns all values from the most recent CTMUX measurement. It is intended
	 ** for use when more than one sample is taken. If only one sample is in a measurement, this method returns
	 ** the same as the average from get_results. The floating point values are returned in the "array" pointer
	 **	which must be a floating point array greater than or equal to the number of samples requested. The number 
	 **	of samples requested is input into the "number_of_points" argument. If the number of samples available is 
	 **	less than the number_of_points value, the array is truncated to the specified value. If the number_of_points 
	 ** argument is larger than the samples available, the argument number_of_points is modified to indicate the 
	 **	actual number of samples returned in the array. In all cases, the returned value is the number of valid 
	 **	measurements samples in the array. 
	 */

	 //	NOTE : CVHECK THE ABOVE> I THINK THE CASES ARE REVERSED !!

     CTMUX_ERR_RTN get_measurement_array       // Reads back the last data values saved.
           (int32 &number_of_points,           // Returns number of valid array values. Input the specified number.
            float* array);                     // Pointer to array of floating point data.

    /* 
	** The following methods provide support for the strobe capability of the Wavecrest. The "calibrate_strobe" 
	** method is called to null out the path length differences in the ARM channel. Before this method is called 
	** the CAL1 signal must be connected to the CH1 input and the CAL2 signal must be connected to the ARM1 input.
	** The calibration process takes about 31 seconds to complete. 
	** The "measure_strobe" method is called to setup and begin the measurement. Its input parameters are the channel 
	** to use, the strobe start point (referenced to the arm signal), the strobe stop point and the number of samples 
	** inside this range. The minimum delay is 8 ns and the maximum delay is 130 ns.
	** The final method "get_strobed_measure_array" returns the float values representing the voltages measured 
	** at each of the strobed points. 
	*/

     CTMUX_ERR_RTN calibrate_strobe (void);    // Calibrates strobe mode.
     CTMUX_ERR_RTN measure_strobe              // Setups and measures a strobe window.
           (CTMUX_channel_select channel,      // Which channel to use.
            float strobe_start,                // Start time for strobe.
            float strobe_stop,                 // Stop time for strobe.
            int32 number_of_samples);          // Number of samples to take.
     CTMUX_ERR_RTN get_strobed_measure_array   // Reads the last data values saved.
           (int32 &number_of_points,           // Returns number of valid values. Input the specified number.
            float* array);                     // Pointer to array of floating point data.

    /* 
	** The following method is used by the calibration routines to tell the CTMUX objects a calibration has been
    ** completed and a new set of calfactors are available in the appropiate disk file. The object reloads the
	** calfile when the next "select_source" method is called. 
	*/

     static void CTMUX_calibration_completed    // Sets a flag indicating calibration has been completed.
            (const int16 test_head = 1 );  		// Test head number. Default to head 1

    /* measure_DC_voltage mesaures the DC voltage on the selected input channel. */

     CTMUX_ERR_RTN measure_dc_voltage          	// Measures the dc voltage.
           (double &value,                     	// Returns the voltage.
            const CTMUX_channel_select channel 	// Channel selection.
					  = CTMUX_input1 );      	// Defaults to channel 1.

    /* 
	** The eye_width function is a mechanism to measure the jitter of a non-clocked device. The technique employed 
	** by the process is to perform a pulse width measurement followed by a period measurement.  For each of the 
	** two measurements, an array is returned with all points in the measurement.  The array is indexed by the 
	** stop event.  For the pulse width example, the user may specify the start count as 1, the low stop count as 
	** 1, and the high stop count as 20. This returns 20 measurements of incrementing pulse width effectively 
	** finding actual placement of all data '0' events.  The subsequent period measurement finds all data '1' 
	** events.  The modulo of each measurement is divided by the defined bit cell period to produce a spread 
	** equal to te jitter. This jitter value subtracted from the bit cell yields the eye width. This routine 
	** only returns the array of data.  The Test Method processes the data for the resultant eye width and 
	** jitter value.  
	*/

     CTMUX_ERR_RTN data_analysis               // Function to perform eye width measurement on clockless data stream.
           (float* data_array,                 // Array of returned data.
            CTMUX_meas_type  meas_type,
            const int32 start_count,           // Start count of wavecrest.
            const int32 low_stop_count,        // Begining stop count.
            const int32 high_stop_count,       // Ending stop count.
            const CTMUX_channel_select channel); // 207x active channel to use.

     CTMUX_ERR_RTN load_calfile_into_object    // Loads calfactors from the disk file into the objects storage.
           (boolean   initialize_to_zero);	   // Whether to clear memory before loading

                // Function packet interface methods

    boolean Send ( void );     // Send the action packet the TMU+
    boolean SyncToTM ();       // wait for TM to finish

    float *GetResults (const EV_Pgid &, int &NumResults, boolean imeas = FALSE); // read TM results (do not use)
    float GetResults (int ps_num, boolean imeas = FALSE);	// read TM results

    static void InitTmupLocations(ev_TM_Id *tm_info);
    static void RestoreCache (unsigned short *states, int sizeofstates);//sizeofstates is size of states in shorts

  private:

    ev_ActionPacket AP;                 // TMU+'s brand of Action Packet interface
    VIntArray Storage;                  // Results storage as needed for status page read
    VIntArray Addresses;                // Indexed by ps number, contains TM addresses

    unsigned int NeedsUpdate;

    //  Only one TM per crate is supported now, if multiple TMs are needed per crate 
	//	ev_ActionPacket::Send() must be updated

    static ev_TM_Id TMInfo;       		// Keep track of the TMU Crate and slot numbers

    CTMUX_ERR_RTN err_num;  					// Internal status variable

    int16         actual_test_head;             // The actual test_head that is being used.

    int16         trigger_pending;              // Indicates that a trigger was supposed to happen.
    int16         valid;                        // Indicates that the object is valid.
	int16         last_ch1_mux_pin;             // Last pin connected to ch1 mux path pin.
    int16         last_ch2_mux_pin;             // Last pin connected to ch2 mux path pin.
    int32         ch1_tc;                       // Current ch1 tester channel.
    int32         ch2_tc;                       // Current ch2 tester channel.

    float         measurement_delay;            // Allowed delay for measurements.

    int16         ch1_direct;                   // Indicates if ch1 is connected to direct path.
    int16         ch2_direct;                   // Indicates if ch2 is connected to direct path.
    int16         arm1_direct;                  // Indicates if arm1 is connected to direct path.
    int16         arm2_direct;                  // Indicates if arm2 is connected to direct path.

	CTMUX_meas_type stored_meas_type;   		// Stored measurement type from measure for drive on cal.
    boolean       stored_ch1_driver_on_cal;     // Stored flag from select sources for drive on cal.
    boolean       stored_ch2_driver_on_cal;     // Stored flag from select sources for drive on cal.

    int32         stored_last_sample_size;      // Last specified sample size.

    int16         percentage_used;              // Indicates if percentages are used instead of user voltages.

    float         last_average_value;           // Last measured average value from reg_results method.
    float         last_jitter_value;            // Last measured jitter value from reg_results method.

    int16         wtdts207x_model_number;       // Indicates model number (number after the "-") of the wtsdts207x.
    int16         wtdts207x_revision_number;    // Indicates revision number (number before the ".") of the wtsdts207x.
    int16         wtdts207x_dash_number;        // Indicates dash number(number after the ".") of the wtsdts207x.

    CTMUX_meas_type  		function;   	// Function data.
    CTMUX_channel_select  	channel;    	// Channel for single measurements data.

    CTMUX_arming_mode   arming_mode;        // Arming mode.
    CTMUX_arming_seq    arming_sequence;    // Arming sequence data.
    CTMUX_arming_input  start_arm_input;    // Start arm selection data.
    CTMUX_arming_input  stop_arm_input;     // Stop arm selection data.
    CTMUX_arming_slope  arm1_slope;         // Arm1 slope data.
    CTMUX_arming_slope  arm2_slope;         // Arm2 slope data.

    int32  sample_size;             // Sample size data.
    int32  start_count;             // Start count data.
    int32  stop_count;              // Stop count data.

    float  percentage;  			// Percentage/user data.
    float  start_vref;              // Start vref data.
    float  stop_vref;               // Stop vref data.
    float  arm1_vref;               // Arm1 vref data.
    float  arm2_vref;               // Arm2 vref data.

    float  CH_voltage_level;        // Container for CH1/2 ecl voltages.
    float  ARM_voltage_level;       // Container for ARM1/2 ecl voltages.
    float  start_direct_vref_store; // Container for start direct voltage.
    float  stop_direct_vref_store;  // Container for stop direct voltage.
    float  arm1_direct_vref_store;  // Container for arm1 direct voltage.
    float  arm2_direct_vref_store;  // Container for arm2 direct voltage.

    void send_macros (void);     // Function to send the info to the meter.

    CTMUX_full_cal_t CTMUX_cal_factors[MAX_CTMUX_cal_factors];  // CTMUX calfile structure.

    // Private function to process returned string of data from instrument.
    CTMUX_ERR_RTN process_returned_array (int number_of_points, char *output_buffer, float *array);

};

#endif 	// EV_TM_TMUP_HXX

