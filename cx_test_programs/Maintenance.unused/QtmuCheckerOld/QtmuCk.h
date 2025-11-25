//---------------------------------------------------------------------------------------------------------------------
// QtmuCk.h
//---------------------------------------------------------------------------------------------------------------------
//
// Revision history:
//
// 2006-05-10 cheil Created.
//---------------------------------------------------------------------------------------------------------------------


//---------------------------------------------------------------------------------------------------------------------
// DEFINES
//---------------------------------------------------------------------------------------------------------------------
#define STOP_ON_ERROR			"StopOnError"
#define FACTORY_TEST_MODE		"FactoryTestMode"

// Test numbers
#define QTMU_CHECKER_EEPROM_TEST_NUMBER                                100
#define QTMU_CHECKER_ID_TEST_NUMBER                                    200
#define QTMU_CHECKER_DATA_BUS_TEST_NUMBER                              300
#define QTMU_CHECKER_TEMPERATURE_TEST_NUMBER                           400
#define QTMU_CHECKER_MEMORY_TEST_NUMBER                                500
#define QTMU_CHECKER_BURST_MEMORY_TEST_NUMBER                         1000
#define QTMU_CHECKER_DIRECT_IMPEDANCE_TEST_NUMBER                    10000
#define QTMU_CHECKER_INDIRECT_IMPEDANCE_TEST_NUMBER                  11000
#define QTMU_CHECKER_BUFFERED_25V_IMPEDANCE_TEST_NUMBER              12000
#define QTMU_CHECKER_BUFFERED_100V_IMPEDANCE_TEST_NUMBER             13000
#define QTMU_CHECKER_DIRECT_OPEN_CIRCUIT_TEST_NUMBER                 20000
#define QTMU_CHECKER_INDIRECT_OPEN_CIRCUIT_TEST_NUMBER               21000
#define QTMU_CHECKER_BUFFERED_25V_OPEN_CIRCUIT_TEST_NUMBER           22000
#define QTMU_CHECKER_BUFFERED_25V_OPEN_CIRCUIT_WIPER_TEST_NUMBER     23000
#define QTMU_CHECKER_BUFFERED_100V_OPEN_CIRCUIT_TEST_NUMBER          24000
#define QTMU_CHECKER_BUFFERED_100V_OPEN_CIRCUIT_WIPER_TEST_NUMBER	 25000
#define QTMU_CHECKER_DIRECT_PROTECTION_CLAMP_TEST_NUMBER             30000
#define QTMU_CHECKER_INDIRECT_PROTECTION_CLAMP_TEST_NUMBER           31000
#define QTMU_CHECKER_DIRECT_PATH_CONNECTIVITY_TEST_NUMBER            50000
#define QTMU_CHECKER_INDIRECT_PATH_CONNECTIVITY_TEST_NUMBER          51000
#define QTMU_CHECKER_BUFFERED_PATH_25V_CONNECTIVITY_TEST_NUMBER      52000
#define QTMU_CHECKER_BUFFERED_PATH_100V_CONNECTIVITY_TEST_NUMBER     53000
#define QTMU_CHECKER_DIRECT_TRIGGER_CONNECTIVITY_TEST_NUMBER         54000
#define QTMU_CHECKER_INDIRECT_TRIGGER_CONNECTIVITY_TEST_NUMBER       55000
#define QTMU_CHECKER_BUFFERED_25V_TRIGGER_CONNECTIVITY_TEST_NUMBER   56000
#define QTMU_CHECKER_BUFFERED_100V_TRIGGER_CONNECTIVITY_TEST_NUMBER  57000
#define QTMU_CHECKER_FILTER_PERFORMANCE_TEST_NUMBER                  60000
#define QTMU_CHECKER_VERIFY_FILTER_PERFORMANCE_TEST_NUMBER           70000
#define QTMU_CHECKER_RISE_TIME_TEST_NUMBER                          100000
#define QTMU_CHECKER_FALL_TIME_TEST_NUMBER                          110000
#define QTMU_CHECKER_PULSE_WIDTH_TEST_NUMBER                        120000
#define QTMU_CHECKER_DELAY_TEST_NUMBER                              130000
#define QTMU_CHECKER_FREQUENCY_TEST_NUMBER                          140000
#define QTMU_CHECKER_PERIOD_TEST_NUMBER                             150000
#define QTMU_CHECKER_DUTY_CYCLE_TEST_NUMBER                         160000
#define QTMU_CHECKER_TED_TEST_NUMBER								170000
#define QTMU_CHECKER_FREQUENCY_MUXED_MODE_TEST_NUMBER               300000
#define QTMU_CHECKER_PERIOD_MUXED_MODE_TEST_NUMBER                  310000
#define QTMU_CHECKER_DUTY_CYCLE_MUXED_MODE_TEST_NUMBER              320000
#define QTMU_CHECKER_TED_MUXED_MODE_TEST_NUMBER                     330000
#define QTMU_CHECKER_START_ECL_DELAY_TEST_NUMBER                    400000
#define QTMU_CHECKER_STOP_ECL_DELAY_TEST_NUMBER                     410000
#define QTMU_CHECKER_BUFFERED_PATH_25V_CONNECTIVITY_LOW_VOLT_TEST_NUMBER      500000
#define QTMU_CHECKER_DUTANALOG_DIRECT_TRIGGER_CONNECTIVITY_TEST_NUMBER        510000
#define QTMU_CHECKER_BUFFERED_25V_TRIGGER_CONNECTIVITY_LOW_VOLT_TEST_NUMBER   520000
#define QTMU_CHECKER_DUT_ANALOG_INDIRECT_PATH_CONNECTIVITY_TEST_NUMBER          530000
#define QTMU_CHECKER_SYNC_BUS_NUMBER								600000
#define QTMU_CHECKER_BUS_FREQUENCY_TEST_NUMBER                      700000
#define QTMU_CHECKER_BUS_PERIOD_TEST_NUMBER							710000
#define QTMU_CHECKER_BUS_DUTY_CYCLE_TEST_NUMBER                     720000
#define QTMU_CHECKER_BUS_RISE_TIME_TEST_NUMBER                      730000
#define	QTMU_CHEKCKER_COARSE_TRIGGER_DELAY_IN_FPGA_TEST_NUMBER		800000
#define QTMU_CHECKER_LED_NUMBER										900000
#define QTMU_CHECKER_PLL_TEST_NUMBER								920000
#define QTMU_CHECKER_DUT_DIRECT_OPEN_CIRCUIT_TEST_NUMBER            1000000
#define QTMU_CHECKER_DUT_DIRECT_IMPEDANCE_TEST_NUMBER               1200000
#define QTMU_CHECKER_DUT_IMPEDANCE_TEST_NUMBER                      1300000
#define QTMU_CHECKER_DUT_OPEN_CIRCUIT_TEST_NUMBER                   1400000
#define QTMU_CHECKER_EVENTSKIP_TEST_NUMBER							1700000
#define QTMU_CHECKER_DELAYARM_TEST_NUMBER                           1800000
#define QTMU_CHECKER_AUTO_RETRIGGER_TEST_NUMBER                     1900000
#define QTMU_CHECKER_DEBUG_MEMORY_TEST_NUMBER                       2000000
#define QTMU_CHECKER_HYSTERESIS_TEST_NUMBER                         2500000
#define QTMU_CHECKER_TRIGGER_HYSTERESIS_TEST_NUMBER                 2550000
#define QTMU_CHECKER_LEVEL_SHIFTING_TEST_NUMBER                     2600000
#define QTMU_CHECKER_COMPARATOR_TEST_NUMBER                         2650000
#define QTMU_CHECKER_TRIGGER_COMPARATOR_TEST_NUMBER                 2700000
#define QTMU_CHECKER_25V_ACCOMPENSATION_TEST_NUMBER                 2800000
#define QTMU_CHECKER_100V_ACCOMPENSATION_TEST_NUMBER                2900000
// #define QTMU_CHECKER_25V_TRIGGER_ACCOMPENSATION_TEST_NUMBER			3000000
#define QTMU_CHECKER_SELFTEST_HIGHVOLT_LEAK_TEST_NUMBER				3000000
#define QTMU_CHECKER_SELFTEST_HIGHCURRENT_LEAK_TEST_NUMBER			3100000
#define QTMU_CHECKER_SELFTEST_HIGHVOLT_TEST_NUMBER					3200000
#define QTMU_CHECKER_SELFTEST_HIGHCURRENT_TEST_NUMBER				3300000
			


// Test names
#define QTMU_CHECKER_EEPROM_TEST_NAME                               "EEPROM test "
#define QTMU_CHECKER_ID_TEST_NAME                                   "ID test "
#define QTMU_CHECKER_DATA_BUS_TEST_NAME                             "Data bus test "
#define QTMU_CHECKER_TEMPERATURE_TEST_NAME                          "Temperature test"
#define QTMU_CHECKER_MEMORY_TEST_NAME                               "Memory test"
#define QTMU_CHECKER_BURST_MEMORY_TEST_NAME                         "Burst Memory test"
#define QTMU_CHECKER_DIRECT_IMPEDANCE_TEST_NAME                     "Direct path input impedance test"
#define QTMU_CHECKER_INDIRECT_IMPEDANCE_TEST_NAME                   "Indirect path input impedance test"
#define QTMU_CHECKER_BUFFERED_25V_IMPEDANCE_TEST_NAME               "Buffered path (-5.0V/+25.0V) input impedance test"
#define QTMU_CHECKER_BUFFERED_100V_IMPEDANCE_TEST_NAME              "Buffered path (-15.0V/+100.0V) input impedance test"
#define QTMU_CHECKER_DIRECT_OPEN_CIRCUIT_TEST_NAME                  "Direct path open circuit termination test"
#define QTMU_CHECKER_INDIRECT_OPEN_CIRCUIT_TEST_NAME                "Indirect path open circuit termination test"
#define QTMU_CHECKER_BUFFERED_25V_OPEN_CIRCUIT_TEST_NAME            "Buffered path (-5.0V/+25.0V) open circuit termination test"
#define QTMU_CHECKER_BUFFERED_25V_OPEN_CIRCUIT_WIPER_TEST_NAME      "Buffered path (-5.0V/+25.0V) open circuit Wiper termination test"
#define QTMU_CHECKER_BUFFERED_100V_OPEN_CIRCUIT_TEST_NAME           "Buffered path (-15.0V/+100.0V) open circuit termination test"
#define QTMU_CHECKER_BUFFERED_100V_OPEN_CIRCUIT_WIPER_TEST_NAME     "Buffered path (-15.0V/+100.0V) open circuit Wiper termination test"
#define QTMU_CHECKER_DIRECT_PROTECTION_CLAMP_TEST_NAME              "Direct path input protection clamp test"
#define QTMU_CHECKER_INDIRECT_PROTECTION_CLAMP_TEST_NAME            "Indirect path input protection clamp test"
#define QTMU_CHECKER_DIRECT_PATH_CONNECTIVITY_TEST_NAME             "Direct path signal input connectivity test "
#define QTMU_CHECKER_INDIRECT_PATH_CONNECTIVITY_TEST_NAME           "Indirect path signal input connectivity test "
#define QTMU_CHECKER_BUFFERED_PATH_25V_CONNECTIVITY_TEST_NAME       "Buffered path (-5.0V/+25.0V) signal input connectivity test "
#define QTMU_CHECKER_BUFFERED_PATH_100V_CONNECTIVITY_TEST_NAME      "Buffered path (-15.0V/+100.0V) signal input connectivity test "
#define QTMU_CHECKER_DIRECT_TRIGGER_CONNECTIVITY_TEST_NAME          "Direct path trigger input connectivity test "
#define QTMU_CHECKER_INDIRECT_TRIGGER_CONNECTIVITY_TEST_NAME        "Indirect path trigger connectivity test "
#define QTMU_CHECKER_BUFFERED_25V_TRIGGER_CONNECTIVITY_TEST_NAME    "Buffered path (-5.0V/+25.0V) trigger connectivity test "
#define QTMU_CHECKER_BUFFERED_100V_TRIGGER_CONNECTIVITY_TEST_NAME   "Buffered path (-15.0V/+100.0V) trigger connectivity test "
#define QTMU_CHECKER_FILTER_PERFORMANCE_TEST_NAME                   "Filter performance test"
#define QTMU_CHECKER_RISE_TIME_TEST_NAME                            "Rise time measurement test "
#define QTMU_CHECKER_FALL_TIME_TEST_NAME                            "Fall time measurement test "
#define QTMU_CHECKER_PULSE_WIDTH_TEST_NAME                          "Pulse width measurement test "
#define QTMU_CHECKER_DELAY_TEST_NAME                                "Delay measurement test "
#define QTMU_CHECKER_FREQUENCY_TEST_NAME                            "Frequency measurement test "
#define QTMU_CHECKER_PERIOD_TEST_NAME                               "Period measurement test "
#define QTMU_CHECKER_DUTY_CYCLE_TEST_NAME                           "Duty cycle measurement test "
#define QTMU_CHECKER_FREQUENCY_MUXED_MODE_TEST_NAME                 "Frequency measurement test in muxed mode "
#define QTMU_CHECKER_PERIOD_MUXED_MODE_TEST_NAME                    "Period measurement test in muxed mode "
#define QTMU_CHECKER_DUTY_CYCLE_MUXED_MODE_TEST_NAME                "Duty cycle measurement test in muxed mode "
#define QTMU_CHECKER_TED_MUXED_MODE_TEST_NAME                       "Streaming TED measurement test in muxed mode "
#define QTMU_CHECKER_START_ECL_DELAY_TEST_NAME                      "Start ECL delay test "
#define QTMU_CHECKER_STOP_ECL_DELAY_TEST_NAME                       "Stop ECL delay test "
#define QTMU_CHECKER_BUFFERED_PATH_25V_CONNECTIVITY_LOW_VOLT_TEST_NAME       "Buffered path (-5.0V/+25.0V) low signal input connectivity test "
#define QTMU_CHECKER_BUFFERED_25V_TRIGGER_CONNECTIVITY_LOW_VOLT_TEST_NAME    "Buffered path (-5.0V/+25.0V) low signal trigger connectivity test "
#define QTMU_CHECKER_DUT_ANALOG_INDIRECT_PATH_CONNECTIVITY_TEST_NAME         "DUT Analog Indirect path signal input connectivity test "
#define QTMU_CHECKER_DUTANALOG_DIRECT_TRIGGER_CONNECTIVITY_TEST_NAME "DUT Analog Trigger Test"
#define QTMU_CHECKER_SYNC_BUS_NAME                                       "Sync Bus test"
#define QTMU_CHECKER_BUS_FREQUENCY_TEST_NAME						"TMU Bus Frequency measurement test"
#define QTMU_CHECKER_BUS_PERIOD_TEST_NAME                           "TMU Bus Period measurement test "
#define QTMU_CHECKER_BUS_DUTY_CYCLE_TEST_NAME						"TMU Bus Duty cycle measurement test "
#define QTMU_CHECKER_BUS_RISE_TIME_TEST_NAME						"TMU Bus Rise time measurement test "
#define QTMU_CHECKER_TED_TEST_NAME									"Streaming TED measurement test"
#define	QTMU_CHEKCKER_COARSE_TRIGGER_DELAY_IN_FPGA_TEST_NAME        "Frequency Test Using Coarse Trigger Delay"
#define QTMU_CHECKER_LED_NAME                                       "TMU LED test"
#define QTMU_CHECKER_PLL_TEST_NAME									"TMU PLL Test"
#define QTMU_CHECKER_DUT_DIRECT_OPEN_CIRCUIT_TEST_NAME              "DUT Direct path open circuit termination test"
#define QTMU_CHECKER_DUT_DIRECT_IMPEDANCE_TEST_NAME                 "DUT Direct path input impedance test"
#define QTMU_CHECKER_DUT_IMPEDANCE_TEST_NAME						"DUT Direct path input impedance test"
#define QTMU_CHECKER_DUT_OPEN_CIRCUIT_TEST_NAME                     "DUT Direct path open circuit termination test"
#define QTMU_CHECKER_EVENTSKIP_TEST_NAME							"Event Skip"
#define QTMU_CHECKER_DELAYARM_TEST_NAME								"Delay Arm"
#define QTMU_CHECKER_AUTO_RETRIGGER_TEST_NAME						"Auto Retrigger"
#define QTMU_CHECKER_DEBUG_MEMORY_TEST_NAME                         "Debug Memory test"
#define QTMU_CHECKER_HYSTERESIS_TEST_NAME                           "Hysteresis Test"
#define QTMU_CHECKER_TRIGGER_HYSTERESIS_TEST_NAME                   "Trigger Hysteresis Test"
#define QTMU_CHECKER_LEVEL_SHIFTING_TEST_NAME                       "Level Shifting Test"
#define QTMU_CHECKER_COMPARATOR_TEST_NAME                           "Level Comparator Test"
#define QTMU_CHECKER_TRIGGER_COMPARATOR_TEST_NAME                   "Trigger Comparator Test"
#define QTMU_CHECKER_25V_ACCOMPENSATION_TEST_NAME					 "25V AC Compensation Test"
#define QTMU_CHECKER_100V_ACCOMPENSATION_TEST_NAME					 "100V AC Compensation Test"
// #define QTMU_CHECKER_25V_TRIGGER_ACCOMPENSATION_TEST_NAME			  "25V Trigger AC Compensation Test"
#define QTMU_CHECKER_SELFTEST_HIGHCURRENT_LEAK_TEST_NAME			"SelfTest High Current Leakage Test"
#define QTMU_CHECKER_SELFTEST_HIGHVOLT_LEAK_TEST_NAME				"SelfTest High Voltage Leakage Test"
#define QTMU_CHECKER_SELFTEST_HIGHVOLT_TEST_NAME					 "SelfTest High Voltage Test"
#define QTMU_CHECKER_SELFTEST_HIGHCURRENT_TEST_NAME					 "SelfTest High Current Test"

//---------------------------------------------------------------------------------------------------------------------
// Global parameters
//---------------------------------------------------------------------------------------------------------------------

#define QTMU_CHECKER_SELF_TEST_PERIOD         (12.0E-6)
#define QTMU_CHECKER_FAST_SELF_TEST_PERIOD    (60.0E-9)
#define QTMU_CHECKER_MUXED_MODE_PERIOD        (60.0E-9)                      
#define QTMU_CHECKER_SELF_TEST_FREQUENCY      (1.0/QTMU_CHECKER_SELF_TEST_PERIOD)
#define QTMU_CHECKER_FAST_SELF_TEST_FREQUENCY (1.0/QTMU_CHECKER_FAST_SELF_TEST_PERIOD)
#define QTMU_CHECKER_MUXED_MODE_FREQUENCY     (1.0/QTMU_CHECKER_MUXED_MODE_PERIOD)
//#define QTMU_CHECKER_TEST_PERIOD_TOLERANCE    (0.05) // 10%
#define QTMU_CHECKER_TEST_PERIOD_TOLERANCE    (0.05) // 10%
#define QTMU_CHECKER_MIN_TEST_PERIOD          (QTMU_CHECKER_SELF_TEST_PERIOD*(1.0-QTMU_CHECKER_TEST_PERIOD_TOLERANCE))
#define QTMU_CHECKER_MAX_TEST_PERIOD          (QTMU_CHECKER_SELF_TEST_PERIOD*(1.0+QTMU_CHECKER_TEST_PERIOD_TOLERANCE))
#define QTMU_CHECKER_MIN_FAST_TEST_PERIOD     (QTMU_CHECKER_FAST_SELF_TEST_PERIOD*(1.0-QTMU_CHECKER_TEST_PERIOD_TOLERANCE))
#define QTMU_CHECKER_MAX_FAST_TEST_PERIOD     (QTMU_CHECKER_FAST_SELF_TEST_PERIOD*(1.0+QTMU_CHECKER_TEST_PERIOD_TOLERANCE))
#define QTMU_CHECKER_MIN_MUXED_MODE_PERIOD    (QTMU_CHECKER_MUXED_MODE_PERIOD*(1.0-QTMU_CHECKER_TEST_PERIOD_TOLERANCE))
#define QTMU_CHECKER_MAX_MUXED_MODE_PERIOD    (QTMU_CHECKER_MUXED_MODE_PERIOD*(1.0+QTMU_CHECKER_TEST_PERIOD_TOLERANCE))

#define QTMU_CHECKER_DEFAULT_HYST (100.0E-3)
#define QTMU_CHECKER_VOH_HYST     QTMU_CHECKER_DEFAULT_HYST
#define QTMU_CHECKER_VOL_HYST     QTMU_CHECKER_DEFAULT_HYST
#define QTMU_CHECKER_VTRIG_HYST   QTMU_CHECKER_DEFAULT_HYST

#define QTMU_CHECKER_OVI_CHANNEL              1 // OVI channel to be used in *all* tests
#define QTMU_CHECKER_OVI_RELAY_DELAY          5 // in msec
#define QTMU_CHECKER_OVI_SET_VOLTAGE_DELAY    5 // in msec


//---------------------------------------------------------------------------------------------------------------------
// Test parameters
//---------------------------------------------------------------------------------------------------------------------

//
// Data bus test parameters
//
#define QTMU_CHECKER_DATA_BUS_TEST_ITERATIONS 10

// Memory test parameters
//
#define QTMU_CHECKER_START_MEMORY_ADDRESS  0
#define QTMU_CHECKER_MEMORY_SIZE           100

//Burst Memory Test parameters
#define FXTMU_MEM_SIZE   (1024 * 1024 * 16)    // 32 bit registers. 16777216
#define FXTMU_BURST_SIZE FXTMU_MEM_SIZE * 1   // 16 bit registers.

// Input impedance test parameters
//

// Direct path input impedance test
#define QTMU_CHECKER_DIRECT_IMPEDANCE_TEST_VOLTAGE   (2.0)
#define QTMU_CHECKER_DIRECT_IMPEDANCE_CURRENT_CLAMP  (200.0E-3)

// Indirect path input impedance test
#define QTMU_CHECKER_INDIRECT_IMPEDANCE_TEST_VOLTAGE   (2.0)
#define QTMU_CHECKER_INDIRECT_IMPEDANCE_CURRENT_CLAMP  (200.0E-3)

// Buffered path (-5.0V/+25.0V) input impedance test
#define QTMU_CHECKER_BUFFERED_25V_IMPEDANCE_TEST_VOLTAGE   (15.0)
#define QTMU_CHECKER_BUFFERED_25V_IMPEDANCE_CURRENT_CLAMP  (50.0E-6)

// Buffered path (-15.0V/+100.0V) input impedance test
#define QTMU_CHECKER_BUFFERED_100V_IMPEDANCE_TEST_VOLTAGE   (15.0)
#define QTMU_CHECKER_BUFFERED_100V_IMPEDANCE_CURRENT_CLAMP  (50.0E-6)

//
// Open circuit termination test parameters
//

// Direct path input open circuit termination test
#define QTMU_CHECKER_DIRECT_OPEN_CIRCUIT_TEST_CURRENT   (0.0)
#define QTMU_CHECKER_DIRECT_OPEN_CIRCUIT_VOLTAGE_CLAMP  (500.0E-3)

// Indirect path input open circuit termination test
#define QTMU_CHECKER_INDIRECT_OPEN_CIRCUIT_TEST_CURRENT   (0.0)
#define QTMU_CHECKER_INDIRECT_OPEN_CIRCUIT_VOLTAGE_CLAMP  (500.0E-3)

// Buffered path (-5.0V/+25.0V) input open circuit termination test
#define QTMU_CHECKER_BUFFERED_25V_OPEN_CIRCUIT_TEST_CURRENT   (0.0)
#define QTMU_CHECKER_BUFFERED_25V_OPEN_CIRCUIT_VOLTAGE_CLAMP  (4.0)

// Buffered path (-15.0V/+100.0V) input open circuit termination test
#define QTMU_CHECKER_BUFFERED_100V_OPEN_CIRCUIT_TEST_CURRENT   (0.0)
#define QTMU_CHECKER_BUFFERED_100V_OPEN_CIRCUIT_VOLTAGE_CLAMP  (4.0)

//
// Input protection clamp test parameters
//

// Direct path input protection clamp test
#define QTMU_CHECKER_DIRECT_PROTECTION_CLAMP_TEST_CURRENT      (85.0E-3) //85
#define QTMU_CHECKER_DIRECT_PROTECTION_CLAMP_VOLTAGE_CLAMP     (5.0) //4

// Indirect path input protection clamp test
#define QTMU_CHECKER_INDIRECT_PROTECTION_CLAMP_TEST_VOLTAGE      (4.2)
#define QTMU_CHECKER_INDIRECT_PROTECTION_CLAMP_VOLTAGE_CLAMP     (5.0)
//
// Filter performance  test  parameters
//
#define QTMU_CHECKER_FILTER_PERFORMANCE_VOL  (500.0E-3)  //.47
#define QTMU_CHECKER_FILTER_PERFORMANCE_VOH (1500.0E-3)  //1.9


//
// Rise time measurement test  parameters
//
#define QTMU_CHECKER_RISE_TIME_VOL          (500.0E-3)
#define QTMU_CHECKER_RISE_TIME_VOH          (1500.0E-3)
#define QTMU_CHECKER_RISE_TIME_SAMPLES      1
#define QTMU_CHECKER_RISE_TIME_ARMING_MODES 3

//
// Fall time measurement test parameters
//
#define QTMU_CHECKER_FALL_TIME_VOL                   (500.0E-3)
#define QTMU_CHECKER_FALL_TIME_VOH                  (1500.0E-3)

//
// Pulse width measurement test parameters
//
#define QTMU_CHECKER_PULSE_WIDTH_VOL                 (500.0E-3)
#define QTMU_CHECKER_PULSE_WIDTH_VOH                (1500.0E-3)
#define QTMU_CHECKER_PULSE_WIDTH_MEASUREMENT_MODES  6

//
// Delay measurement test parameters
//
#define QTMU_CHECKER_DELAY_VOL                 (750.0E-3)
#define QTMU_CHECKER_DELAY_VOH                (1250.0E-3)
#define QTMU_CHECKER_DELAY_MEASUREMENT_MODES  8
#define QTMU_CHECKER_DELAY_TOLERANCE          0.1 // 10%
//#define QTMU_CHECKER_DELAY_TOLERANCE          0.2 // 10%

//
// Frequency measurement test parameters
//
#define QTMU_CHECKER_FREQUENCY_VOL                   (500.0E-3)
#define QTMU_CHECKER_FREQUENCY_VOH                  (1500.0E-3)
#define QTMU_CHECKER_FREQUENCY_EVENTS_PER_SAMPLE    100000
#define QTMU_CHECKER_FREQUENCY_MEASUREMENT_MODES    4

//
// Period measurement test parameters
//
#define QTMU_CHECKER_PERIOD_VOL                      (500.0E-3)
#define QTMU_CHECKER_PERIOD_VOH                     (1500.0E-3)
#define QTMU_CHECKER_PERIOD_EVENTS_PER_SAMPLE       100000
#define QTMU_CHECKER_PERIOD_MEASUREMENT_MODES       4

//
// Duty cycle measurement test parameters
//
#define QTMU_CHECKER_DUTY_CYCLE_VOL                  (500.0E-3)
#define QTMU_CHECKER_DUTY_CYCLE_VOH                  (1500.0E-3)
#define QTMU_CHECKER_DUTY_CYCLE_EVENTS_PER_SAMPLE     900//4000000
#define QTMU_CHECKER_DUTY_CYCLE_MEASUREMENT_MODES   4

// Streaming TED measurement test parameters
//
#define QTMU_CHECKER_TED_VOL                   (500.0E-3)
#define QTMU_CHECKER_TED_VOH                   (1500.0E-3)
#define QTMU_CHECKER_TED_EVENTS                1000
#define QTMU_CHECKER_TED_MEASUREMENT_MODES     4

//
// Parameters for the frequency measurement test in muxed mode
//
#define QTMU_CHECKER_FREQUENCY_MUXED_MODE_VOL                   (500.0E-3)
#define QTMU_CHECKER_FREQUENCY_MUXED_MODE_VOH                  (1500.0E-3)
#define QTMU_CHECKER_FREQUENCY_MUXED_MODE_EVENTS_PER_SAMPLE    100000
#define QTMU_CHECKER_FREQUENCY_MUXED_MODE_MEASUREMENT_MODES    2

//
// Parameters for the period measurement test in muxed mode
//
#define QTMU_CHECKER_PERIOD_MUXED_MODE_VOL                   (500.0E-3)
#define QTMU_CHECKER_PERIOD_MUXED_MODE_VOH                  (1500.0E-3)
#define QTMU_CHECKER_PERIOD_MUXED_MODE_EVENTS_PER_SAMPLE    100000
#define QTMU_CHECKER_PERIOD_MUXED_MODE_MEASUREMENT_MODES    2

//
// Paramters for the duty cycle measurement test in muxed mode
//
#define QTMU_CHECKER_DUTY_CYCLE_MUXED_MODE_VOL                  (500.0E-3)
#define QTMU_CHECKER_DUTY_CYCLE_MUXED_MODE_VOH                 (1500.0E-3)
#define QTMU_CHECKER_DUTY_CYCLE_MUXED_MODE_EVENTS_PER_SAMPLE   900
#define QTMU_CHECKER_DUTY_CYCLE_MUXED_MODE_MEASUREMENT_MODES   2


//
// Parameters for the streaming TED measurement test in muxed mode
//
#define QTMU_CHECKER_TED_MUXED_MODE_VOL                   (500.0E-3)
#define QTMU_CHECKER_TED_MUXED_MODE_VOH                   (1500.0E-3)
#define QTMU_CHECKER_TED_MUXED_MODE_EVENTS                1000
#define QTMU_CHECKER_TED_MUXED_MODE_MEASUREMENT_MODES     2

//
// Start ECL delay test parameters
//
#define QTMU_CHECKER_START_ECL_DELAY_VOL        (500.0E-3)
#define QTMU_CHECKER_START_ECL_DELAY_VOH       (1500.0E-3)
#define QTMU_CHECKER_START_ECL_DELAY_TIME       10 // in ns

//
// Stop ECL delay test parameters
//
#define QTMU_CHECKER_STOP_ECL_DELAY_VOL        (500.0E-3)
#define QTMU_CHECKER_STOP_ECL_DELAY_VOH       (1500.0E-3)
#define QTMU_CHECKER_STOP_ECL_DELAY_TIME       10 // in ns

//---------------------------------------------------------------------------------------------------------------------
// Limits
//---------------------------------------------------------------------------------------------------------------------

//
// EEPROM test
//

#define QTMU_BOARD_MIN_VERSION       0
#define QTMU_BOARD_MAX_VERSION       255
#define TMU_BOARD_MIN_VERSION        0
#define TMU_BOARD_MAX_VERSION        255

//
// ID test
//
#define QTMU_FPGA_MIN_REVISION       12
#define QTMU_FPGA_MAX_REVISION       255
#define TMU_FPGA_MIN_REVISION        35
#define TMU_FPGA_MAX_REVISION        255

//
// Temperature limits
//
#define QTMU_CHECKER_MIN_TEMPERATURE (10.0)
#define QTMU_CHECKER_MAX_TEMPERATURE (80.0)
#define TMU_CHECKER_MIN_TEMPERATURE  (10.0)
#define TMU_CHECKER_MAX_TEMPERATURE  (80.0)

//
// Input impedance test
//
//Dut input
#define QTMU_CHECKER_MIN_DUT_DIRECT_IMPEDANCE  45.0 
#define QTMU_CHECKER_MAX_DUT_DIRECT_IMPEDANCE  60.0
// Direct path
#define QTMU_CHECKER_MIN_DIRECT_IMPEDANCE  49.0 
#define QTMU_CHECKER_MAX_DIRECT_IMPEDANCE  56.0
// Indirect path
#define QTMU_CHECKER_MIN_INDIRECT_IMPEDANCE  49.0 
#define QTMU_CHECKER_MAX_INDIRECT_IMPEDANCE  55.0

// Buffered path (-5.0V/+25.0V)
#define QTMU_CHECKER_MIN_BUFFERED_25V_IMPEDANCE  (920.0E3)
#define QTMU_CHECKER_MAX_BUFFERED_25V_IMPEDANCE  (1000.0E3)

// Buffered path (-15.0V/+100.0V)
#define QTMU_CHECKER_MIN_BUFFERED_100V_IMPEDANCE  (936.0E3)
#define QTMU_CHECKER_MAX_BUFFERED_100V_IMPEDANCE  (1016.0E3)
//
// Open circuit termination test
//

// Direct path
#define QTMU_CHECKER_MIN_DIRECT_OPEN_CIRCUIT_VOLTAGE (0.0)
#define QTMU_CHECKER_MAX_DIRECT_OPEN_CIRCUIT_VOLTAGE (15.0E-3) 

// Selftest leakage
#define QTMU_CHECKER_MIN_SELFTEST_LEAKAGE_CIRCUIT_VOLTAGE (-10.0E-3)
#define QTMU_CHECKER_MAX_SELFTEST_LEAKAGE_CIRCUIT_VOLTAGE (100.0E-3) 

// selftest high current voltage
#define QTMU_CHECKER_MIN_SELFTEST_HIGHCURRENT_CIRCUIT_VOLTAGE (2.3)
#define QTMU_CHECKER_MAX_SELFTEST_HIGHCURRENT_CIRCUIT_VOLTAGE (2.7) 

// selftest high current voltage
#define QTMU_CHECKER_MIN_SELFTEST_HIGHVOLT_CIRCUIT_VOLTAGE (14.5)
#define QTMU_CHECKER_MAX_SELFTEST_HIGHVOLT_CIRCUIT_VOLTAGE (15.5) 

// selftest high current voltage
#define QTMU_CHECKER_MIN_SELFTEST_LOWVOLT_CIRCUIT_VOLTAGE (4.5)
#define QTMU_CHECKER_MAX_SELFTEST_LOWVOLT_CIRCUIT_VOLTAGE (5.5) 

// Indirect path
#define QTMU_CHECKER_MIN_INDIRECT_OPEN_CIRCUIT_VOLTAGE (0.0)
#define QTMU_CHECKER_MAX_INDIRECT_OPEN_CIRCUIT_VOLTAGE (15.0E-3)

// Buffered path (-5.0V/+25.0V)
#define QTMU_CHECKER_MIN_BUFFERED_25V_OPEN_CIRCUIT_VOLTAGE (-1.70)
#define QTMU_CHECKER_MAX_BUFFERED_25V_OPEN_CIRCUIT_VOLTAGE (-1.25) 

//Add Wiper limit for 25V path test
#define QTMU_CHECKER_MIN_BUFFERED_25V_OPEN_CIRCUIT_VOLTAGE_WIPER_0 (-1.6)
#define QTMU_CHECKER_MAX_BUFFERED_25V_OPEN_CIRCUIT_VOLTAGE_WIPER_0 (-1.20) 
#define QTMU_CHECKER_MIN_BUFFERED_25V_OPEN_CIRCUIT_VOLTAGE_WIPER_255 (-2.2)
#define QTMU_CHECKER_MAX_BUFFERED_25V_OPEN_CIRCUIT_VOLTAGE_WIPER_255 (-1.8) 

//Add Wiper limit for 100V path test
#define QTMU_CHECKER_MIN_BUFFERED_100V_OPEN_CIRCUIT_VOLTAGE_WIPER_0 (-1.7)
#define QTMU_CHECKER_MAX_BUFFERED_100V_OPEN_CIRCUIT_VOLTAGE_WIPER_0 (-1.25) 
#define QTMU_CHECKER_MIN_BUFFERED_100V_OPEN_CIRCUIT_VOLTAGE_WIPER_255 (-2.44)
#define QTMU_CHECKER_MAX_BUFFERED_100V_OPEN_CIRCUIT_VOLTAGE_WIPER_255 (-2.0)


// Buffered path (-15.0V/+100.0V)
#define QTMU_CHECKER_MIN_BUFFERED_100V_OPEN_CIRCUIT_VOLTAGE (-1.70)
#define QTMU_CHECKER_MAX_BUFFERED_100V_OPEN_CIRCUIT_VOLTAGE (-1.20)
//
// Input protection clamp test
//

// Direct path

#define QTMU_CHECKER_MIN_DIRECT_PROTECTION_CLAMP_VOLTAGE (3.0)
#define QTMU_CHECKER_MAX_DIRECT_PROTECTION_CLAMP_VOLTAGE (4.20) 
 
#define QTMU_CHECKER_MIN_DIRECT_PROTECTION_CLAMP_VOLTAGE_NEG (-4.0)
#define QTMU_CHECKER_MAX_DIRECT_PROTECTION_CLAMP_VOLTAGE_NEG (-3.0)
// Indirect path
#define QTMU_CHECKER_MIN_INDIRECT_PROTECTION_CLAMP_CURRENT (2.0E-3)
#define QTMU_CHECKER_MAX_INDIRECT_PROTECTION_CLAMP_CURRENT (6.0E-3) 
#define QTMU_CHECKER_MIN_INDIRECT_PROTECTION_CLAMP_CURRENT_NEG (-6.0E-3)
#define QTMU_CHECKER_MAX_INDIRECT_PROTECTION_CLAMP_CURRENT_NEG (-2.0E-3)


//
// Filter performance limits

// Indirect path

 #define QTMU_CHECKER_MIN_FILTER_PERFORMANCE_100KHZ      (1200.0E-9)
 #define QTMU_CHECKER_MAX_FILTER_PERFORMANCE_100KHZ      (1750.0E-9)
 #define QTMU_CHECKER_MIN_FILTER_PERFORMANCE_1MHZ         (125.0E-9)
 #define QTMU_CHECKER_MAX_FILTER_PERFORMANCE_1MHZ         (175.0E-9)
 #define QTMU_CHECKER_MIN_FILTER_PERFORMANCE_10MHZ         (7.50E-9)
 #define QTMU_CHECKER_MAX_FILTER_PERFORMANCE_10MHZ         (25.0E-9)

// Rise time measurement limits
//  TMU BUS
#define QTMU_CHECKER_MIN_RISE_TIME_DIRECT_BUS                  (1.0E-9)
#define QTMU_CHECKER_MAX_RISE_TIME_DIRECT_BUS                  (8.0E-9)

// Direct path
#define QTMU_CHECKER_MIN_RISE_TIME_DIRECT                  (0.0)
#define QTMU_CHECKER_MAX_RISE_TIME_DIRECT                  (6.0E-9)



// Indirect path

#define QTMU_CHECKER_MIN_RISE_TIME_INDIRECT_100KHZ      (1200.0E-9)
#define QTMU_CHECKER_MAX_RISE_TIME_INDIRECT_100KHZ      (1750.0E-9)
#define QTMU_CHECKER_MIN_RISE_TIME_INDIRECT_1MHZ         (125.0E-9)
#define QTMU_CHECKER_MAX_RISE_TIME_INDIRECT_1MHZ         (175.0E-9)
#define QTMU_CHECKER_MIN_RISE_TIME_INDIRECT_10MHZ         (7.50E-9)
#define QTMU_CHECKER_MAX_RISE_TIME_INDIRECT_10MHZ         (25.0E-9)

#define QTMU_CHECKER_MIN_RISE_TIME_BUFFERED_25V_100KHZ   (1740.0E-9)
#define QTMU_CHECKER_MAX_RISE_TIME_BUFFERED_25V_100KHZ   (3240.0E-9)
#define QTMU_CHECKER_MIN_RISE_TIME_BUFFERED_25V_1MHZ     (330.0E-9) 
#define QTMU_CHECKER_MAX_RISE_TIME_BUFFERED_25V_1MHZ     (6250.0E-9)
#define QTMU_CHECKER_MIN_RISE_TIME_BUFFERED_25V_10MHZ    (290.0E-9)
#define QTMU_CHECKER_MAX_RISE_TIME_BUFFERED_25V_10MHZ    (540.0E-9)

#define QTMU_CHECKER_MIN_RISE_TIME_BUFFERED_100V_100KHZ  (800.0E-9) 
#define QTMU_CHECKER_MAX_RISE_TIME_BUFFERED_100V_100KHZ  (1490.0E-9)
#define QTMU_CHECKER_MIN_RISE_TIME_BUFFERED_100V_1MHZ    (180.0E-9) 
#define QTMU_CHECKER_MAX_RISE_TIME_BUFFERED_100V_1MHZ    (330.0E-9)
#define QTMU_CHECKER_MIN_RISE_TIME_BUFFERED_100V_10MHZ   (160.0E-9) 
#define QTMU_CHECKER_MAX_RISE_TIME_BUFFERED_100V_10MHZ   (280.0E-9)



#define QTMU_CHECKER_MIN_ACCOM_TIME_BUFFERED_25V_1MHZ     (330.0E-9) 
#define QTMU_CHECKER_MAX_ACCOM_TIME_BUFFERED_25V_1MHZ     (6250.0E-9)

#define QTMU_CHECKER_MIN_ACCOM_TIME_BUFFERED_100V_1MHZ     (5.0E-6) 
#define QTMU_CHECKER_MAX_ACCOM_TIME_BUFFERED_100V_1MHZ     (60.0E-6)
//
// Fall time measurement limits
//
#define QTMU_CHECKER_MIN_FALL_TIME                         (1.5E-9)
#define QTMU_CHECKER_MAX_FALL_TIME                         (5.0E-9)



//
// Pulse width measurement limits
//

#define QTMU_CHECKER_MIN_POSITIVE_PULSE_WIDTH            (3.5E-6)
#define QTMU_CHECKER_MAX_POSITIVE_PULSE_WIDTH            (4.5E-6)

#define QTMU_CHECKER_MIN_NEGATIVE_PULSE_WIDTH            (7.0E-6)
#define QTMU_CHECKER_MAX_NEGATIVE_PULSE_WIDTH            (9.0E-6)

//
// Auto ReTrigger measurement limits
//

#define QTMU_CHECKER_MIN_POSITIVE_PULSE_WIDTH_RETRIGGER  (140.0E-9)
#define QTMU_CHECKER_MAX_POSITIVE_PULSE_WIDTH_RETRIGGER  (160.0E-9)

#define QTMU_CHECKER_MIN_NEGATIVE_PULSE_WIDTH_RETRIGGER  (140.0E-9)
#define QTMU_CHECKER_MAX_NEGATIVE_PULSE_WIDTH_RETRIGGER  (160.0E-9)
//
// Frequency measurement limits
//

#define QTMU_CHECKER_MIN_FREQUENCY     (1.0/QTMU_CHECKER_MAX_FAST_TEST_PERIOD)
#define QTMU_CHECKER_MAX_FREQUENCY     (1.0/QTMU_CHECKER_MIN_FAST_TEST_PERIOD)

//
// Period measurement limits
//

#define QTMU_CHECKER_MIN_PERIOD        (QTMU_CHECKER_MIN_FAST_TEST_PERIOD)
#define QTMU_CHECKER_MAX_PERIOD        (QTMU_CHECKER_MAX_FAST_TEST_PERIOD)

//
// Duty cycle measurement limits

#define QTMU_CHECKER_MIN_POSITIVE_DUTY_CYCLE           (0.3133)
#define QTMU_CHECKER_MAX_POSITIVE_DUTY_CYCLE           (0.3533)
#define QTMU_CHECKER_MIN_NEGATIVE_DUTY_CYCLE           (0.6367)
#define QTMU_CHECKER_MAX_NEGATIVE_DUTY_CYCLE           (0.6967)

//Delay Arm Duty Cycle measurement limits
#define QTMU_CHECKER_MIN_POSITIVE_DUTY_CYCLE_DELAY     (0.47)
#define QTMU_CHECKER_MAX_POSITIVE_DUTY_CYCLE_DELAY     (0.53)
#define QTMU_CHECKER_MIN_NEGATIVE_DUTY_CYCLE_DELAY     (0.47)
#define QTMU_CHECKER_MAX_NEGATIVE_DUTY_CYCLE_DELAY     (0.53)

// Bus Duty cycle measurement limits
#define QTMU_CHECKER_MIN_POSITIVE_DUTY_CYCLE_BUS           (0.45)
#define QTMU_CHECKER_MAX_POSITIVE_DUTY_CYCLE_BUS           (0.60)
#define QTMU_CHECKER_MIN_NEGATIVE_DUTY_CYCLE_BUS          (0.45)
#define QTMU_CHECKER_MAX_NEGATIVE_DUTY_CYCLE_BUS           (0.60)

// Streaming TED measurement limits
//

#define QTMU_CHECKER_MIN_TED_TIME     (QTMU_CHECKER_MIN_TEST_PERIOD/2.0)
#define QTMU_CHECKER_MAX_TED_TIME     (QTMU_CHECKER_MAX_TEST_PERIOD/2.0)

//
// Limits for the frequency measurement test in muxed mode
//

#define QTMU_CHECKER_MIN_FREQUENCY_MUXED_MODE    (1.0/QTMU_CHECKER_MAX_MUXED_MODE_PERIOD)
#define QTMU_CHECKER_MAX_FREQUENCY_MUXED_MODE    (1.0/QTMU_CHECKER_MIN_MUXED_MODE_PERIOD)

//
// Limits fot the period measurement test in muxed mode
//

#define QTMU_CHECKER_MIN_PERIOD_MUXED_MODE    QTMU_CHECKER_MIN_MUXED_MODE_PERIOD
#define QTMU_CHECKER_MAX_PERIOD_MUXED_MODE    QTMU_CHECKER_MAX_MUXED_MODE_PERIOD


//
// Limits for the duty cycle measurement test

#define QTMU_CHECKER_MIN_POSITIVE_DUTY_CYCLE_MUXED_MODE  (0.3133)  //.29
#define QTMU_CHECKER_MAX_POSITIVE_DUTY_CYCLE_MUXED_MODE  (0.3533) //.36

#define QTMU_CHECKER_MIN_NEGATIVE_DUTY_CYCLE_MUXED_MODE  (0.6367)
#define QTMU_CHECKER_MAX_NEGATIVE_DUTY_CYCLE_MUXED_MODE  (0.6967)
// Limits for the streaming TED measurement in muxed mode
//

#define QTMU_CHECKER_MIN_TED_MUXED_MODE_TIME     (QTMU_CHECKER_MIN_TEST_PERIOD/2.0)
#define QTMU_CHECKER_MAX_TED_MUXED_MODE_TIME     (QTMU_CHECKER_MAX_TEST_PERIOD/2.0)


//
// Start ECL delay limits
//

#define QTMU_CHECKER_START_ECL_DELAY_TOLERANCE 0.25 // 25%
#define QTMU_CHECKER_MIN_START_ECL_DELAY         (QTMU_CHECKER_START_ECL_DELAY_TIME*1.0E-9*(1.0-QTMU_CHECKER_START_ECL_DELAY_TOLERANCE))
#define QTMU_CHECKER_MAX_START_ECL_DELAY         (QTMU_CHECKER_START_ECL_DELAY_TIME*1.0E-9*(1.0+QTMU_CHECKER_START_ECL_DELAY_TOLERANCE)+ 2.5E-9)

//
// Stop ECL delay limits
//

#define QTMU_CHECKER_STOP_ECL_DELAY_TOLERANCE 0.25 // 25%
#define QTMU_CHECKER_MIN_STOP_ECL_DELAY         (QTMU_CHECKER_STOP_ECL_DELAY_TIME*1.0E-9*(1.0-QTMU_CHECKER_STOP_ECL_DELAY_TOLERANCE))
#define QTMU_CHECKER_MAX_STOP_ECL_DELAY         (QTMU_CHECKER_STOP_ECL_DELAY_TIME*1.0E-9*(1.0+QTMU_CHECKER_STOP_ECL_DELAY_TOLERANCE) + 2.5E-9)


//
// Limits for ACCompensation
 #define QTMU_CHECKER_MIN_ACCOMPENSATION_100_VOH (7.0E-6) 
 #define QTMU_CHECKER_MAX_ACCOMPENSATION_100_VOH (40.0E-6)

#define QTMU_CHECKER_MIN_ACCOMPENSATION_VOH (2.0E-6) 
#define QTMU_CHECKER_MAX_ACCOMPENSATION_VOH (9.0E-6)

//---------------------------------------------------------------------------------------------------------------------
// EXTERNAL REFERENCE
//---------------------------------------------------------------------------------------------------------------------
extern void ShowTraceMessage ( char *message, TRACE_MESSAGE_TYPE TypeID );

//---------------------------------------------------------------------------------------------------------------------
// PROTOTYPES
//---------------------------------------------------------------------------------------------------------------------
extern bool QtmuCk (UINT slot);
extern bool QtmuForceAllTests();
extern bool QtmuEEPROMTest(UINT slot);
extern bool QtmuIDTest(UINT slot);
extern bool QtmuDataBusTest(UINT slot);
extern bool QtmuTemperatureTest(UINT slot);
extern bool QtmuDirectPathInputImpedanceTest(UINT slot);
extern bool QtmuIndirectPathInputImpedanceTest(UINT slot);
extern bool QtmuBufferedPath25VInputImpedanceTest(UINT slot);
extern bool QtmuBufferedPath100VInputImpedanceTest(UINT slot);
extern bool QtmuDirectPathOpenCircuitTest(UINT slot);
extern bool QtmuIndirectPathOpenCircuitTest(UINT slot);
extern bool QtmuIndirectPathOpenCircuitTest(UINT slot);
extern bool QtmuBufferedPath25VOpenCircuitTest(UINT slot);
extern bool QtmuBufferedPath100VOpenCircuitTest(UINT slot);
extern bool QtmuDirectPathProtectionClampTest(UINT slot);
extern bool QtmuIndirectPathProtectionClampTest(UINT slot);
extern bool QtmuDirectPathConnectivityTest(UINT slot);
extern bool QtmuDirectTriggerConnectivityTest(UINT slot);
extern bool QtmuIndirectPathConnectivityTest(UINT slot);
extern bool QtmuIndirectTriggerConnectivityTest(UINT slot);
extern bool QtmuBufferedPath25VConnectivityTest(UINT slot);
extern bool QtmuBuffered25VTriggerConnectivityTest(UINT slot);
extern bool QtmuBufferedPath100VConnectivityTest(UINT slot);
extern bool QtmuBuffered100VTriggerConnectivityTest(UINT slot);
extern bool QtmuBufferedPath25VConnectivityLowVoltTest(UINT slot);
extern bool QtmuBuffered25VTriggerConnectivityLowVoltTest(UINT slot);
extern bool QtmuDUTANALOGIndirectPathConnectivityTest(UINT slot);
extern bool QtmuDUTANALOGDirectTriggerConnectivityTest(UINT slot);
extern bool QtmuBufferedPath25VOpenCircuitWiperTest(UINT slot);
extern bool QtmuBufferedPath100VOpenCircuitWiperTest(UINT slot);
extern bool QtmuFilterPerformanceTest(UINT slot);
extern bool QtmuRiseTimeTest(UINT slot);
extern bool QtmuFallTimeTest(UINT slot);
extern bool QtmuPulseWidthTest(UINT slot);
extern bool QtmuDelayTest(UINT slot);
extern bool QtmuFrequencyTest(UINT slot);
extern bool QtmuPeriodTest(UINT slot);
extern bool QtmuDutyCycleTest(UINT slot);
extern bool QtmuFrequencyMuxedModeTest(UINT slot);
extern bool QtmuPeriodMuxedModeTest(UINT slot);
extern bool QtmuDutyCycleMuxedModeTest(UINT slot);
extern bool QtmuStreamingTEDMuxedModeTest(UINT slot);
extern bool QtmuStartECLDelayTest(UINT slot);
extern bool QtmuStopECLDelayTest(UINT slot);
extern bool QtmuMemoryTest(UINT slot);
extern bool QtmuMemoryDebugTest(UINT slot);
extern bool QtmuBurstMemoryTest(UINT slot);
extern bool QtmuBusFrequencyTest(UINT slot);
extern bool QtmuBusPeriodTest(UINT slot);
extern bool QtmuBusDutyCycleTest(UINT slot);
extern bool QtmuBusRiseTimeTest(UINT slot);
extern bool QtmuSyncBusTest(UINT slot);
extern bool QtmuStreamingTEDTest(UINT slot);
extern bool QtmuEventSkipTest(UINT slot);
extern bool QtmuFrequencyCoarseTriggerDelayInFPGATest (UINT slot);
extern bool QtmuLEDTest(UINT slot); 
extern bool QtmuPLLTest(UINT slot); 
extern bool QtmuDutDirectPathOpenCircuitTest(UINT slot);
extern bool QtmuDUTDirectPathInputImpedanceTest(UINT slot);
extern bool QtmuDutImpedanceTest(UINT slot);
extern bool QtmuDutPathOpenCircuitTest(UINT slot);
extern bool QtmuDelayArmTest(UINT slot);
extern bool QtmuAutoReTriggerTest(UINT slot);
extern bool QtmuVerifyFilterPerformanceTest(UINT slot);
extern bool QtmuHysteresisTest(UINT slot);
extern bool QtmuTriggerHysteresisTest(UINT slot);
extern bool QtmuLevelShiftingTest(UINT slot);
extern bool QtmuComparatorTest(UINT slot);
extern bool QtmuTriggerComparatorTest(UINT slot);
extern bool Qtmu25VACCompensationTest (UINT slot);
extern bool Qtmu100VACCompensationTest (UINT slot);
// extern bool Qtmu25VTriggerACCompensationTest (UINT slot);
extern bool QtmuSelfTestHighVoltCircuitTest (UINT slot);
extern bool QtmuSelfTestHighCurrentCircuitTest (UINT slot);
extern bool QtmuSelfTestHighVoltLeakageCircuitTest (UINT slot);
extern bool QtmuSelfTestHighCurrentLeakageCircuitTest(UINT slot);


void DisqualifyTMU(unsigned int tmu);
bool ConnectAvailableChannels(unsigned int slot, eQtmuPath path, eQtmuFilter filter);
bool FindSignalInputForTrigger(unsigned int trigger, unsigned int *signal, eQtmuPath *path, eQtmuFilter *filter);
void StartSelfTestWaveform(UINT slot, double Period);
void StartSelfTestWaveform(UINT slot, double Period, double PulseWidth, unsigned int NumberOfPulses = 0);
void StopSelfTestWaveform(UINT slot);
void SelfTestPeriodMeasurement(UINT slot, UINT channel, bool *done, 
                               unsigned int *num_measurements, double **measured_value,
                               unsigned int trigger = 0, double vtrig = 0.0);
void StartSelfTestWaveformHighVolt(UINT slot, double Period);
void StartSelfTestWaveformHighVolt(UINT slot, double Period, double PulseWidth, unsigned int NumberOfPulses = 0);
void SelfTestPeriodMeasurement100Volt(UINT slot, UINT channel, bool *done, 
                               unsigned int *num_measurements, double **measured_value,
                               unsigned int trigger = 0, double vtrig = 0.0);

void StartSelfTestWaveformLowVolt(UINT slot, double Period);
void StartSelfTestWaveformLowVolt(UINT slot, double Period, double PulseWidth, unsigned int NumberOfPulses = 0);
void SelfTestPeriodMeasurementLowVolt(UINT slot, UINT channel, bool *done, 
                               unsigned int *num_measurements, double **measured_value,
                               unsigned int trigger = 0, double vtrig = 0.0);
void SelfTestPeriodMeasurement25Volt(UINT slot, UINT channel, bool *done, 
                               unsigned int *num_measurements, double **measured_value,
                               unsigned int trigger = 0, double vtrig = 0.0);

void DutSelfTestPeriodMeasurement(UINT slot, UINT channel, bool *done, 
                               unsigned int *num_measurements, double **measured_value,
                               unsigned int trigger = 0, double vtrig = 0.0);
void StartBusSelfTestWaveform(UINT slot, double Period, double PulseWidth, unsigned int NumberOfPulses);
void StartBusSelfTestWaveform(UINT slot, double Period);
void StartBusSelfTestWaveform(UINT slot, double Period, double PulseWidth, unsigned int NumberOfPulses = 0);
void BusSelfTestWaveformSelect(UINT slot, UINT channel);
void BusSelfTestWaveformSwitchSelect(UINT slot, UINT channel);
void SelfStaticCheck(UINT slot, UINT channel, bool *done, unsigned int *num_measurements, double **measured_value, unsigned int trigger, double vtrig);
 
// Not used
// static BOOL ValidateDataHead (STEPREG* blockData, STEPREG startValue, int length);


