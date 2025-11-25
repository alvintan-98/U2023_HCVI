//---------------------------------------------------------------------------------------------------------------------
// QtmuCk.h
//---------------------------------------------------------------------------------------------------------------------
//
// Revision history:
//
// 2011-05-16 vkurkchi SPR 135014 - test_method to testscape conversion
// 2011-04-13 armkhach Spr 133560 -Converted from DiagCriteria to tester->DLog().
// 2007-02-06 lmullen Spr 112409 - Risetime low limit too tight
// 2006-11-22 lmullen Update from Hoai Vo and initial release.
// 2006-05-10 cheil Created.
//---------------------------------------------------------------------------------------------------------------------


#include "TestExecApi.h"                 // tester->

#include "qtmu_ck_externs.h"

//---------------------------------------------------------------------------------------------------------------------
// DEFINES
//---------------------------------------------------------------------------------------------------------------------
#define STOP_ON_ERROR                   "StopOnError"
#define FACTORY_TEST_MODE               "FactoryTestMode"

// TODO; replace this by reset state checking.
// #define RESET_PUSHED        (tr_sp->reset_flag != EVs_RUN_MODE)
#ifndef RESET_PUSHED
#define RESET_PUSHED false
#endif

//#define EVt_CONNECTED_TO_TESTER tr_sp->hwp_to_hw
#ifndef EVt_CONNECTED_TO_TESTER
#define EVt_CONNECTED_TO_TESTER (!tester->IsEmulating())
#endif

// Test names
// not currently used
//replaced by hardcoded strings (each name is used exactly once).
// Retained for future Testbed conversion from Testscape to Test Methods
#define QTMU_CHECKER_EEPROM_TEST_NAME                               "EEPROM test "
#define QTMU_CHECKER_ID_TEST_NAME                                   "ID test "
#define QTMU_CHECKER_DATA_BUS_TEST_NAME                             "Data bus test "
#define QTMU_CHECKER_TEMPERATURE_TEST_NAME                          "Temperature test"
#define QTMU_CHECKER_MEMORY_TEST_NAME                               "Memory test"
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
#define QTMU_CHECKER_BUS_FREQUENCY_TEST_NAME                        "TMU Bus Frequency measurement test"
#define QTMU_CHECKER_BUS_PERIOD_TEST_NAME                           "TMU Bus Period measurement test "
#define QTMU_CHECKER_BUS_DUTY_CYCLE_TEST_NAME                       "TMU Bus Duty cycle measurement test "
#define QTMU_CHECKER_BUS_RISE_TIME_TEST_NAME                        "TMU Bus Rise time measurement test "
#define QTMU_CHECKER_TED_TEST_NAME                                  "Streaming TED measurement test"
#define QTMU_CHEKCKER_COARSE_TRIGGER_DELAY_IN_FPGA_TEST_NAME        "Frequency Test Using Coarse Trigger Delay"

//---------------------------------------------------------------------------------------------------------------------
// Global parameters
//---------------------------------------------------------------------------------------------------------------------

#define QTMU_CHECKER_SELF_TEST_PERIOD         (12.0E-6)
#define QTMU_CHECKER_FAST_SELF_TEST_PERIOD    (60.0E-9)
#define QTMU_CHECKER_MUXED_MODE_PERIOD        (60.0E-9)                      
#define QTMU_CHECKER_HYSTERESIS_PERIOD        (1.0E-3)                      
#define QTMU_CHECKER_SELF_TEST_FREQUENCY      (1.0/QTMU_CHECKER_SELF_TEST_PERIOD)
#define QTMU_CHECKER_FAST_SELF_TEST_FREQUENCY (1.0/QTMU_CHECKER_FAST_SELF_TEST_PERIOD)
#define QTMU_CHECKER_MUXED_MODE_FREQUENCY     (1.0/QTMU_CHECKER_MUXED_MODE_PERIOD)
#define QTMU_CHECKER_TEST_PERIOD_TOLERANCE    (0.05) // As a fraction of the period value
#define QTMU_CHECKER_MIN_TEST_PERIOD          (QTMU_CHECKER_SELF_TEST_PERIOD*(1.0-QTMU_CHECKER_TEST_PERIOD_TOLERANCE))
#define QTMU_CHECKER_MAX_TEST_PERIOD          (QTMU_CHECKER_SELF_TEST_PERIOD*(1.0+QTMU_CHECKER_TEST_PERIOD_TOLERANCE))
#define QTMU_CHECKER_MIN_FAST_TEST_PERIOD     (QTMU_CHECKER_FAST_SELF_TEST_PERIOD*(1.0-QTMU_CHECKER_TEST_PERIOD_TOLERANCE))
#define QTMU_CHECKER_MAX_FAST_TEST_PERIOD     (QTMU_CHECKER_FAST_SELF_TEST_PERIOD*(1.0+QTMU_CHECKER_TEST_PERIOD_TOLERANCE))
#define QTMU_CHECKER_MIN_MUXED_MODE_PERIOD    (QTMU_CHECKER_MUXED_MODE_PERIOD*(1.0-QTMU_CHECKER_TEST_PERIOD_TOLERANCE))
#define QTMU_CHECKER_MAX_MUXED_MODE_PERIOD    (QTMU_CHECKER_MUXED_MODE_PERIOD*(1.0+QTMU_CHECKER_TEST_PERIOD_TOLERANCE))

// Number of samples to use, for computing average OVI measurements
#define QTMUCK_OVISAMPLES                     10

//
// Selftest circuit (nominal 0-15V and 0-2.5V)
//
#define QTMU_CHECKER_TGT_SELFTEST_15VOLT_VOL  (0.35)
#define QTMU_CHECKER_MIN_SELFTEST_15VOLT_VOL (-0.65)
#define QTMU_CHECKER_MAX_SELFTEST_15VOLT_VOL  (1.35)

#define QTMU_CHECKER_TGT_SELFTEST_15VOLT_VOH (15.75)
#define QTMU_CHECKER_MIN_SELFTEST_15VOLT_VOH (14.0)
#define QTMU_CHECKER_MAX_SELFTEST_15VOLT_VOH (17.5)

#define QTMU_CHECKER_TGT_SELFTEST_LOWVOLT_VOL  (0.0)
#define QTMU_CHECKER_MIN_SELFTEST_LOWVOLT_VOL (-0.3)
#define QTMU_CHECKER_MAX_SELFTEST_LOWVOLT_VOL  (0.3)

#define QTMU_CHECKER_TGT_SELFTEST_LOWVOLT_VOH  (2.45)
#define QTMU_CHECKER_MIN_SELFTEST_LOWVOLT_VOH  (2.2)
#define QTMU_CHECKER_MAX_SELFTEST_LOWVOLT_VOH  (2.8)

#define QTMU_CHECKER_SELFTEST_15VOLT_MID    \
  ((QTMU_CHECKER_TGT_SELFTEST_15VOLT_VOH   \
   +QTMU_CHECKER_TGT_SELFTEST_15VOLT_VOL)/2.0)

#define QTMU_CHECKER_SELFTEST_LOWVOLT_MID    \
  ((QTMU_CHECKER_TGT_SELFTEST_LOWVOLT_VOH    \
   +QTMU_CHECKER_TGT_SELFTEST_LOWVOLT_VOL)/2.0)


#define QTMU_CHECKER_DIRECT_HYST        (100.0E-3)
#define QTMU_CHECKER_INDIRECT_HYST      (100.0E-3)
#define QTMU_CHECKER_BUFFERED_25V_HYST  (200.0E-3)
#define QTMU_CHECKER_BUFFERED_100V_HYST (500.0E-3)

#define QTMU_CHECKER_DIRECT_SEARCH_VOL        (QTMU_CHECKER_MIN_SELFTEST_LOWVOLT_VOL - QTMU_CHECKER_DIRECT_HYST)
#define QTMU_CHECKER_INDIRECT_SEARCH_VOL      (QTMU_CHECKER_MIN_SELFTEST_LOWVOLT_VOL - QTMU_CHECKER_INDIRECT_HYST)
#define QTMU_CHECKER_BUFFERED_25V_SEARCH_VOL  (QTMU_CHECKER_MIN_SELFTEST_15VOLT_VOL  - QTMU_CHECKER_BUFFERED_25V_HYST)
#define QTMU_CHECKER_BUFFERED_100V_SEARCH_VOL (QTMU_CHECKER_MIN_SELFTEST_15VOLT_VOL  - QTMU_CHECKER_BUFFERED_100V_HYST)

#define QTMU_CHECKER_DIRECT_SEARCH_VOH        (QTMU_CHECKER_MAX_SELFTEST_LOWVOLT_VOH + QTMU_CHECKER_DIRECT_HYST)
#define QTMU_CHECKER_INDIRECT_SEARCH_VOH      (QTMU_CHECKER_MAX_SELFTEST_LOWVOLT_VOH + QTMU_CHECKER_INDIRECT_HYST)
#define QTMU_CHECKER_BUFFERED_25V_SEARCH_VOH  (QTMU_CHECKER_MAX_SELFTEST_15VOLT_VOH  + QTMU_CHECKER_BUFFERED_25V_HYST)
#define QTMU_CHECKER_BUFFERED_100V_SEARCH_VOH (QTMU_CHECKER_MAX_SELFTEST_15VOLT_VOH  + QTMU_CHECKER_BUFFERED_100V_HYST)

//--------------------------------------------------------------------
//
// Selftest circuit tests
//

#define QTMU_SELFTEST_LEAKAGE_VOLTAGE               (16.0)
#define QTMU_SELFTEST_LEAKAGE_ICLAMP                (50.0E-3)
#define QTMU_SELFTEST_BUFFER_LEAKAGE_MAX            ( 4.0E-3)
#define QTMU_SELFTEST_BUFFER_LEAKAGE_MIN            (-4.0E-3)
#define QTMU_SELFTEST_BUFFER_LEAKAGE_TGT            ( 0.0)

#define QTMU_SELFTEST_LOWV_BUFFER_CURRENT           (10.0E-3)
#define QTMU_SELFTEST_LOWV_BUFFER_VCLAMP_HI         (16.0)
#define QTMU_SELFTEST_LOWV_BUFFER_VCLAMP_LO         ( 0.0)

#define QTMU_SELFTEST_LOWV_BUFFER_VOL_TGT           ( 0.55)
#define QTMU_SELFTEST_LOWV_BUFFER_VOL_MIN           ( 0.15)
#define QTMU_SELFTEST_LOWV_BUFFER_VOL_MAX           ( 1.15)

#define QTMU_SELFTEST_LOWV_BUFFER_VOH_TGT           ( 4.5)
#define QTMU_SELFTEST_LOWV_BUFFER_VOH_MIN           ( 4.0)
#define QTMU_SELFTEST_LOWV_BUFFER_VOH_MAX           ( 5.1)

#define QTMU_SELFTEST_HIGHV_BUFFER_CURRENT          (10.0E-3)
#define QTMU_SELFTEST_HIGHV_BUFFER_VCLAMP_HI        (16.0)
#define QTMU_SELFTEST_HIGHV_BUFFER_VCLAMP_LO        ( 0.0)

#define QTMU_SELFTEST_HIGHV_BUFFER_VOL_TGT          ( 0.55)
#define QTMU_SELFTEST_HIGHV_BUFFER_VOL_MIN          ( 0.15)
#define QTMU_SELFTEST_HIGHV_BUFFER_VOL_MAX          ( 1.15)

#define QTMU_SELFTEST_HIGHV_BUFFER_VOH_TGT          (14.5)
#define QTMU_SELFTEST_HIGHV_BUFFER_VOH_MIN          (12.0)
#define QTMU_SELFTEST_HIGHV_BUFFER_VOH_MAX          (17.5)

#define QTMU_SELFTEST_HIGHI_BUFFER_CURRENT          (50.0E-3)
#define QTMU_SELFTEST_HIGHI_BUFFER_VCLAMP_HI        ( 3.0)
#define QTMU_SELFTEST_HIGHI_BUFFER_VCLAMP_LO        ( 0.0)

#define QTMU_SELFTEST_HIGHI_BUFFER_VOL_TGT          ( 0.15)
#define QTMU_SELFTEST_HIGHI_BUFFER_VOL_MIN          (-0.25)
#define QTMU_SELFTEST_HIGHI_BUFFER_VOL_MAX          ( 0.55)

#define QTMU_SELFTEST_HIGHI_BUFFER_VOH_TGT          ( 2.40)
#define QTMU_SELFTEST_HIGHI_BUFFER_VOH_MIN          ( 2.15)
#define QTMU_SELFTEST_HIGHI_BUFFER_VOH_MAX          ( 2.65)

//--------------------------------------------------------------------

#define QTMU_CHECKER_OVI_CHANNEL              2 // OVI channel used in DC tests

#define QTMU_CHECKER_RELAY_DELAY              0.005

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
#define QTMU_CHECKER_MEMORY_SIZE           (16*1024*1024) // In bytes

// Input impedance test parameters
//

// Direct path input impedance test
#define QTMU_CHECKER_DIRECT_IMPEDANCE_TEST_VOLTAGE   (2.0)
#define QTMU_CHECKER_DIRECT_IMPEDANCE_CURRENT_CLAMP  (200.0E-3)
#ifndef   WIN32
// fine QTMU_CHECKER_DIRECT_IMPEDANCE_CURRENT_CLAMP_RANGE  (1.0)
#define QTMU_CHECKER_DIRECT_IMPEDANCE_CURRENT_CLAMP_RANGE  (200.0E-3)
#else  /* WIN32 */
#define QTMU_CHECKER_DIRECT_IMPEDANCE_CURRENT_CLAMP_RANGE  (200.0E-3)
#endif /* WIN32 */

// Indirect path input impedance test
#define QTMU_CHECKER_INDIRECT_IMPEDANCE_TEST_VOLTAGE   (2.0)
#define QTMU_CHECKER_INDIRECT_IMPEDANCE_CURRENT_CLAMP  (200.0E-3)
#ifndef   WIN32
// fine QTMU_CHECKER_INDIRECT_IMPEDANCE_CURRENT_CLAMP_RANGE	(1.0)
#define QTMU_CHECKER_INDIRECT_IMPEDANCE_CURRENT_CLAMP_RANGE (200.0E-3)
#else  /* WIN32 */
#define QTMU_CHECKER_INDIRECT_IMPEDANCE_CURRENT_CLAMP_RANGE (200.0E-3)
#endif /* WIN32 */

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
#ifndef   WIN32
// fine QTMU_CHECKER_BUFFERED_25V_OPEN_CIRCUIT_TEST_CURRENT   (0.0)
#define QTMU_CHECKER_BUFFERED_25V_OPEN_CIRCUIT_TEST_CURRENT   (0.01E-6)
#else  /* WIN32 */
#define QTMU_CHECKER_BUFFERED_25V_OPEN_CIRCUIT_TEST_CURRENT   (0.01E-6)
#endif /* WIN32 */
#define QTMU_CHECKER_BUFFERED_25V_OPEN_CIRCUIT_VOLTAGE_CLAMP  (4.0)

// Buffered path (-15.0V/+100.0V) input open circuit termination test
#ifndef   WIN32
// fine QTMU_CHECKER_BUFFERED_100V_OPEN_CIRCUIT_TEST_CURRENT   (0.0)
#define QTMU_CHECKER_BUFFERED_100V_OPEN_CIRCUIT_TEST_CURRENT   (0.01E-6)
#else  /* WIN32 */
#define QTMU_CHECKER_BUFFERED_100V_OPEN_CIRCUIT_TEST_CURRENT   (0.01E-6)
#endif /* WIN32 */
#define QTMU_CHECKER_BUFFERED_100V_OPEN_CIRCUIT_VOLTAGE_CLAMP  (4.0)

//
// Input protection clamp test parameters
//

// Direct path input protection clamp test
#define QTMU_CHECKER_DIRECT_PROTECTION_CLAMP_TEST_CURRENT		(85.0E-3)
#ifndef   WIN32
// fine QTMU_CHECKER_DIRECT_PROTECTION_CLAMP_TEST_CURRENT_RANGE	(1.0)
#define QTMU_CHECKER_DIRECT_PROTECTION_CLAMP_TEST_CURRENT_RANGE	(200.0E-3)
#else  /* WIN32 */
#define QTMU_CHECKER_DIRECT_PROTECTION_CLAMP_TEST_CURRENT_RANGE	(200.0E-3)
#endif /* WIN32 */
#define QTMU_CHECKER_DIRECT_PROTECTION_CLAMP_VOLTAGE_CLAMP		(4.4)

// Indirect path input protection clamp test
#define QTMU_CHECKER_INDIRECT_PROTECTION_CLAMP_TEST_CURRENT      (85.0E-3)
#define QTMU_CHECKER_INDIRECT_PROTECTION_CLAMP_VOLTAGE_CLAMP     (4.25)
#define QTMU_CHECKER_INDIRECT_PROTECTION_CLAMP_R50_CURRENT       (40.0E-3)

//
// Filter performance  test  parameters
//
#define QTMU_CHECKER_FILTER_PERFORMANCE_VOL  (500.0E-3)  //.47
#define QTMU_CHECKER_FILTER_PERFORMANCE_VOH (1500.0E-3)  //1.9


//
// Rise time measurement test parameters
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
#define QTMU_CHECKER_DELAY_TOLERANCE          0.2 // 10%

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
#define QTMU_CHECKER_DUTY_CYCLE_VOH                 (1500.0E-3)
#define QTMU_CHECKER_DUTY_CYCLE_EVENTS_PER_SAMPLE   900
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
#define QTMU_CHECKER_FREQUENCY_MUXED_MODE_EVENTS_PER_SAMPLE    9998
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
#define QTMU_CHECKER_TED_MUXED_MODE_EVENTS                15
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

// Event Skip test parameters
//
#define QTMU_CHECKER_EVENT_SKIP_EVENTS                (1000)
#define QTMU_CHECKER_EVENT_SKIP_MEASUREMENT_MODES     (4)

// Auto Retrigger test parameters
//
#define QTMU_CHECKER_AUTO_RETRIG_MEASUREMENT_MODES    (6)

//---------------------------------------------------------------------------------------------------------------------
// Limits
//---------------------------------------------------------------------------------------------------------------------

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

// Indirect path
// #define QTMU_CHECKER_MIN_INDIRECT_IMPEDANCE  50 
// #define QTMU_CHECKER_MAX_INDIRECT_IMPEDANCE  60

#define QTMU_CHECKER_TGT_INDIRECT_IMPEDANCE  51.5
#define QTMU_CHECKER_MIN_INDIRECT_IMPEDANCE  48.0 
#define QTMU_CHECKER_MAX_INDIRECT_IMPEDANCE  55.0

// Buffered path (-5.0V/+25.0V)
#define QTMU_CHECKER_TGT_BUFFERED_25V_IMPEDANCE   (980.0E3)
#define QTMU_CHECKER_MIN_BUFFERED_25V_IMPEDANCE   (950.0E3)
#define QTMU_CHECKER_MAX_BUFFERED_25V_IMPEDANCE  (1010.0E3)
#define QTMU_CHECKER_TGT_BUFFERED_25V_IMPEDANCE_AT_MIN_TRIM    (960.0E3)
#define QTMU_CHECKER_TGT_BUFFERED_25V_IMPEDANCE_AT_NOM_TRIM    (980.0E3)
#define QTMU_CHECKER_TGT_BUFFERED_25V_IMPEDANCE_AT_MAX_TRIM    (989.0E3)
#define QTMU_CHECKER_25V_IMPEDANCE_TOLERANCE                   (40.0E3)

// Buffered path (-15.0V/+100.0V)
#define QTMU_CHECKER_TGT_BUFFERED_100V_IMPEDANCE  (980.0E3)
#define QTMU_CHECKER_MIN_BUFFERED_100V_IMPEDANCE  (950.0E3)
#define QTMU_CHECKER_MAX_BUFFERED_100V_IMPEDANCE  (1010.0E3)
// These new target impedance values were chosen based on analysis of actual
// measurements from two QTMU boards in Milpitas.   BJW, 2008-01-29.
#define QTMU_CHECKER_TGT_BUFFERED_100V_IMPEDANCE_AT_MIN_TRIM   (976.0E3)
#define QTMU_CHECKER_TGT_BUFFERED_100V_IMPEDANCE_AT_NOM_TRIM   (985.0E3)
#define QTMU_CHECKER_TGT_BUFFERED_100V_IMPEDANCE_AT_MAX_TRIM   (991.0E3)
#define QTMU_CHECKER_100V_IMPEDANCE_TOLERANCE                  (40.0E3)
//
// Open circuit termination test
//

// Direct path
// #define QTMU_CHECKER_MIN_DIRECT_OPEN_CIRCUIT_VOLTAGE (-5.0E-3)
// #define QTMU_CHECKER_MAX_DIRECT_OPEN_CIRCUIT_VOLTAGE (15.0E-3) 

#define QTMU_CHECKER_TGT_DIRECT_OPEN_CIRCUIT_VOLTAGE (7.5E-3) 
#define QTMU_CHECKER_MIN_DIRECT_OPEN_CIRCUIT_VOLTAGE (-15.0E-3)
#define QTMU_CHECKER_MAX_DIRECT_OPEN_CIRCUIT_VOLTAGE (15.0E-3) 

// Indirect path
#define QTMU_CHECKER_TGT_INDIRECT_OPEN_CIRCUIT_VOLTAGE (7.5E-3)
#define QTMU_CHECKER_MIN_INDIRECT_OPEN_CIRCUIT_VOLTAGE (-15.0E-3)
#define QTMU_CHECKER_MAX_INDIRECT_OPEN_CIRCUIT_VOLTAGE (15.0E-3)

// Buffered path (-5.0V/+25.0V)
#define QTMU_CHECKER_TGT_BUFFERED_25V_OPEN_CIRCUIT_VOLTAGE (-1.85) 
#define QTMU_CHECKER_MIN_BUFFERED_25V_OPEN_CIRCUIT_VOLTAGE (-1.95)
#define QTMU_CHECKER_MAX_BUFFERED_25V_OPEN_CIRCUIT_VOLTAGE (-1.65) 

// Wiper limit for 25V path test
#define QTMU_CHECKER_TGT_BUFFERED_25V_OPEN_CIRCUIT_VOLTAGE_WIPER_0 (-1.475)
#define QTMU_CHECKER_MIN_BUFFERED_25V_OPEN_CIRCUIT_VOLTAGE_WIPER_0 (-1.7)
#define QTMU_CHECKER_MAX_BUFFERED_25V_OPEN_CIRCUIT_VOLTAGE_WIPER_0 (-1.25) 

#define QTMU_CHECKER_TGT_BUFFERED_25V_OPEN_CIRCUIT_VOLTAGE_WIPER_255 (-2.0)
#define QTMU_CHECKER_MIN_BUFFERED_25V_OPEN_CIRCUIT_VOLTAGE_WIPER_255 (-2.2)
#define QTMU_CHECKER_MAX_BUFFERED_25V_OPEN_CIRCUIT_VOLTAGE_WIPER_255 (-1.8) 

// Wiper limit for 100V path test
#define QTMU_CHECKER_TGT_BUFFERED_100V_OPEN_CIRCUIT_VOLTAGE_WIPER_0 (-1.58)
#define QTMU_CHECKER_MIN_BUFFERED_100V_OPEN_CIRCUIT_VOLTAGE_WIPER_0 (-1.82)
#define QTMU_CHECKER_MAX_BUFFERED_100V_OPEN_CIRCUIT_VOLTAGE_WIPER_0 (-1.34) 

#define QTMU_CHECKER_TGT_BUFFERED_100V_OPEN_CIRCUIT_VOLTAGE_WIPER_255 (-2.22)
#define QTMU_CHECKER_MIN_BUFFERED_100V_OPEN_CIRCUIT_VOLTAGE_WIPER_255 (-2.44)
#define QTMU_CHECKER_MAX_BUFFERED_100V_OPEN_CIRCUIT_VOLTAGE_WIPER_255 (-2.0)


// Buffered path (-15.0V/+100.0V)
#define QTMU_CHECKER_TGT_BUFFERED_100V_OPEN_CIRCUIT_VOLTAGE (-1.97)
#define QTMU_CHECKER_MIN_BUFFERED_100V_OPEN_CIRCUIT_VOLTAGE (-2.10)
#define QTMU_CHECKER_MAX_BUFFERED_100V_OPEN_CIRCUIT_VOLTAGE (-1.70)
//
// Input protection clamp test
//

// Direct path
#define QTMU_CHECKER_TGT_DIRECT_PROTECTION_CLAMP_VOLTAGE (3.80)
#define QTMU_CHECKER_MIN_DIRECT_PROTECTION_CLAMP_VOLTAGE (3.0)
// spr 125037:  max direct path clamp voltage must be < 4.25V, to avoid
// excessive current into the comparator.
#define QTMU_CHECKER_MAX_DIRECT_PROTECTION_CLAMP_VOLTAGE (4.24)

// Indirect path
#define QTMU_CHECKER_TGT_INDIRECT_PROTECTION_CLAMP_VOLTAGE (3.70)
#define QTMU_CHECKER_MIN_INDIRECT_PROTECTION_CLAMP_VOLTAGE (3.0)
// SPR 125037:  Increase the max clamp voltage to 4.0 to improve Cpk.  Since
// the op-amp input is current-limited on the indirect path, it's okay to
// exceed Vcc.
#define QTMU_CHECKER_MAX_INDIRECT_PROTECTION_CLAMP_VOLTAGE (4.05)

//
// Filter performance limits
//

#define QTMU_CHECKER_TGT_FILTER_PERFORMANCE_100KHZ      (1500.0E-9)
#define QTMU_CHECKER_MIN_FILTER_PERFORMANCE_100KHZ      (1200.0E-9)
#define QTMU_CHECKER_MAX_FILTER_PERFORMANCE_100KHZ      (1750.0E-9)

#define QTMU_CHECKER_TGT_FILTER_PERFORMANCE_1MHZ         (152.0E-9)
#define QTMU_CHECKER_MIN_FILTER_PERFORMANCE_1MHZ         (125.0E-9)
#define QTMU_CHECKER_MAX_FILTER_PERFORMANCE_1MHZ         (180.0E-9)

#define QTMU_CHECKER_TGT_FILTER_PERFORMANCE_10MHZ         (16.5E-9)
#define QTMU_CHECKER_MIN_FILTER_PERFORMANCE_10MHZ          (7.5E-9)
#define QTMU_CHECKER_MAX_FILTER_PERFORMANCE_10MHZ         (25.0E-9)

 


//
// Rise time measurement limits
//  TMU BUS
#define QTMU_CHECKER_MIN_RISE_TIME_DIRECT_BUS                  (0.0)
#define QTMU_CHECKER_MAX_RISE_TIME_DIRECT_BUS                  (6.0E-9)

// Direct path

#define QTMU_CHECKER_MIN_RISE_TIME_DIRECT                  (0.0)
#define QTMU_CHECKER_MAX_RISE_TIME_DIRECT                  (6.0E-9)

// Indirect path

#define QTMU_CHECKER_TGT_RISE_TIME_INDIRECT_100KHZ      (1500.0E-9)
#define QTMU_CHECKER_MIN_RISE_TIME_INDIRECT_100KHZ      (1290.0E-9)
#define QTMU_CHECKER_MAX_RISE_TIME_INDIRECT_100KHZ      (1750.0E-9)

#define QTMU_CHECKER_TGT_RISE_TIME_INDIRECT_1MHZ         (152.0E-9)
#define QTMU_CHECKER_MIN_RISE_TIME_INDIRECT_1MHZ         (125.0E-9)
#define QTMU_CHECKER_MAX_RISE_TIME_INDIRECT_1MHZ         (175.0E-9)

#define QTMU_CHECKER_TGT_RISE_TIME_INDIRECT_10MHZ         (16.5E-9)
#define QTMU_CHECKER_MIN_RISE_TIME_INDIRECT_10MHZ          (7.5E-9)
#define QTMU_CHECKER_MAX_RISE_TIME_INDIRECT_10MHZ         (25.0E-9)


// Buffered path (-5.0V/+25.0V)

#define QTMU_CHECKER_MIN_RISE_TIME_BUFFERED_25V_100KHZ   (100.0E-9)
#define QTMU_CHECKER_MAX_RISE_TIME_BUFFERED_25V_100KHZ   (400.0E-9)
#define QTMU_CHECKER_MIN_RISE_TIME_BUFFERED_25V_1MHZ     (20.0E-9) 
#define QTMU_CHECKER_MAX_RISE_TIME_BUFFERED_25V_1MHZ     (90.0E-9)
#define QTMU_CHECKER_MIN_RISE_TIME_BUFFERED_25V_10MHZ     (9.5E-9)
#define QTMU_CHECKER_MAX_RISE_TIME_BUFFERED_25V_10MHZ    (60.0E-9)

// Buffered path (-15.0V/+100.0V)

#define QTMU_CHECKER_MIN_RISE_TIME_BUFFERED_100V_100KHZ  (10.0E-9) 
#define QTMU_CHECKER_MAX_RISE_TIME_BUFFERED_100V_100KHZ  (280.0E-9)
#define QTMU_CHECKER_MIN_RISE_TIME_BUFFERED_100V_1MHZ    (5.0E-9) 
#define QTMU_CHECKER_MAX_RISE_TIME_BUFFERED_100V_1MHZ    (100.0E-9)
#define QTMU_CHECKER_MIN_RISE_TIME_BUFFERED_100V_10MHZ   (1.0E-9) 
#define QTMU_CHECKER_MAX_RISE_TIME_BUFFERED_100V_10MHZ   (60.0E-9)



//
// Fall time measurement limits
//

// #define QTMU_CHECKER_MIN_FALL_TIME                         (3.5E-9)
// #define QTMU_CHECKER_MAX_FALL_TIME                         (6.0E-9)
#define QTMU_CHECKER_MIN_FALL_TIME                         (0.8E-9)
#define QTMU_CHECKER_MAX_FALL_TIME                         (5.0E-9)

#define QTMU_CHECKER_TRIG_FUNC_MIN_RISE_TIME              (5.0E-9)
#define QTMU_CHECKER_TRIG_FUNC_MAX_RISE_TIME              (30.0E-9)


//
// Pulse width measurement limits
//

#define QTMU_CHECKER_MIN_POSITIVE_PULSE_WIDTH            (3.5E-6)
#define QTMU_CHECKER_MAX_POSITIVE_PULSE_WIDTH            (4.5E-6)

#define QTMU_CHECKER_MIN_NEGATIVE_PULSE_WIDTH            (7.0E-6)
#define QTMU_CHECKER_MAX_NEGATIVE_PULSE_WIDTH            (9.0E-6)

// Auto Retrigger test
#define QTMU_CHECKER_MIN_POSITIVE_PULSE_WIDTH_RETRIGGER  (138E-9)
#define QTMU_CHECKER_MAX_POSITIVE_PULSE_WIDTH_RETRIGGER  (162E-9)
#define QTMU_CHECKER_MIN_NEGATIVE_PULSE_WIDTH_RETRIGGER  (138E-9)
#define QTMU_CHECKER_MAX_NEGATIVE_PULSE_WIDTH_RETRIGGER  (162E-9)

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
//

#define QTMU_CHECKER_TGT_POSITIVE_DUTY_CYCLE           (0.3333)
#define QTMU_CHECKER_MIN_POSITIVE_DUTY_CYCLE           (0.3133)
#define QTMU_CHECKER_MAX_POSITIVE_DUTY_CYCLE           (0.3533)

#define QTMU_CHECKER_TGT_NEGATIVE_DUTY_CYCLE           (0.6667)
#define QTMU_CHECKER_MIN_NEGATIVE_DUTY_CYCLE           (0.6367)
#define QTMU_CHECKER_MAX_NEGATIVE_DUTY_CYCLE           (0.6967)

// Bus Duty cycle measurement limits
#define QTMU_CHECKER_MIN_POSITIVE_DUTY_CYCLE_BUS           (0.40)
#define QTMU_CHECKER_MAX_POSITIVE_DUTY_CYCLE_BUS           (0.60)
#define QTMU_CHECKER_MIN_NEGATIVE_DUTY_CYCLE_BUS          (0.45)
#define QTMU_CHECKER_MAX_NEGATIVE_DUTY_CYCLE_BUS           (0.60)

// Streaming TED measurement limits
//

#define QTMU_CHECKER_TGT_TED_TIME     (QTMU_CHECKER_SELF_TEST_PERIOD/2.0)
#define QTMU_CHECKER_MIN_TED_TIME     (QTMU_CHECKER_MIN_TEST_PERIOD/2.0)
#define QTMU_CHECKER_MAX_TED_TIME     (QTMU_CHECKER_MAX_TEST_PERIOD/2.0)
//
// Limits for the frequency measurement test in muxed mode
//

#define QTMU_CHECKER_MIN_FREQUENCY_MUXED_MODE    (1.0/QTMU_CHECKER_MAX_MUXED_MODE_PERIOD)
#define QTMU_CHECKER_MAX_FREQUENCY_MUXED_MODE    (1.0/QTMU_CHECKER_MIN_MUXED_MODE_PERIOD)

//
// Limits for the period measurement test in muxed mode
//

#define QTMU_CHECKER_MIN_PERIOD_MUXED_MODE    QTMU_CHECKER_MIN_MUXED_MODE_PERIOD
#define QTMU_CHECKER_MAX_PERIOD_MUXED_MODE    QTMU_CHECKER_MAX_MUXED_MODE_PERIOD


//
// Limits for the duty cycle measurement test
//

#define QTMU_CHECKER_TGT_POSITIVE_DUTY_CYCLE_MUXED_MODE  (0.3333)
#define QTMU_CHECKER_MIN_POSITIVE_DUTY_CYCLE_MUXED_MODE  (0.25)  //.29
#define QTMU_CHECKER_MAX_POSITIVE_DUTY_CYCLE_MUXED_MODE  (0.40) //.36

#define QTMU_CHECKER_TGT_NEGATIVE_DUTY_CYCLE_MUXED_MODE  (0.6667)
#define QTMU_CHECKER_MIN_NEGATIVE_DUTY_CYCLE_MUXED_MODE  (0.6367)
#define QTMU_CHECKER_MAX_NEGATIVE_DUTY_CYCLE_MUXED_MODE  (0.6967)


// Limits for the streaming TED measurement in muxed mode
//

#define QTMU_CHECKER_TGT_TED_MUXED_MODE_TIME     (QTMU_CHECKER_SELF_TEST_PERIOD/2.0)
#define QTMU_CHECKER_MIN_TED_MUXED_MODE_TIME     (QTMU_CHECKER_MIN_TEST_PERIOD/2.0)
#define QTMU_CHECKER_MAX_TED_MUXED_MODE_TIME     (QTMU_CHECKER_MAX_TEST_PERIOD/2.0)


//
// Start ECL delay limits
//

#define QTMU_CHECKER_TGT_START_ECL_DELAY         (QTMU_CHECKER_START_ECL_DELAY_TIME*1.0E-9)
#define QTMU_CHECKER_MIN_START_ECL_DELAY         (QTMU_CHECKER_TGT_START_ECL_DELAY-2.5E-9)
#define QTMU_CHECKER_MAX_START_ECL_DELAY         (QTMU_CHECKER_TGT_START_ECL_DELAY+5.0E-9)

//
// Stop ECL delay limits
//

#define QTMU_CHECKER_TGT_STOP_ECL_DELAY         (QTMU_CHECKER_STOP_ECL_DELAY_TIME*1.0E-9)
#define QTMU_CHECKER_MIN_STOP_ECL_DELAY         (QTMU_CHECKER_TGT_STOP_ECL_DELAY-2.5E-9)
#define QTMU_CHECKER_MAX_STOP_ECL_DELAY         (QTMU_CHECKER_TGT_STOP_ECL_DELAY+5.0E-9)

// Event Skip limits
//
#if 0
#define QTMU_CHECKER_PULSE_WIDTH_TOLERANCE            (7.5E-9)
#else
#define QTMU_CHECKER_PULSE_WIDTH_TOLERANCE            (12.0E-9)		//	SPR 156875 - compensate for slow rise/fall
#endif


// The following two macros are used to implement looping / repeating of a
// measurement on pass or fail, within a test.  The first macro sets up the
// loop parameters, and the second completes the loop.  The actual measurement
// code should be inserted between the two macro invocations.
// The macro "pass" input arg should be a boolean that indicates true for
// measurement pass, and false for measurement fail.

#define BEGIN_DEBUG_LOOP(pass)  \
            {  /* Begin macro block.  This macro is opens a new block */  \
               /* (note curly braces), so we can safely declare stack  */  \
               /* variables.  */  \
               \
\
               /* DEBUG_LOOP controls whether looping is enabled at all.  */ \
               bool opvar_debug_loop  = false;/*var_debug_loop.Boolean();*/  \
               if(tester->GParmExists("DEBUG_LOOP")){  \
                   opvar_debug_loop = tester->GetGParmBool("DEBUG_LOOP");  \
               }  \
               /* LOOP_ON_PASS controls whether we loop on passing or failing measurement. */  \
               bool opvar_loop_pass   = false;/*var_loop_pass.Boolean();*/  \
               if(tester->GParmExists("LOOP_ON_PASS")){  \
                   opvar_loop_pass  = tester->GetGParmBool("LOOP_ON_PASS");  \
               }  \
               bool do_loop = ! (opvar_loop_pass ^ pass);  \
               if ((do_loop) && (opvar_debug_loop)) {  \
                 tester->DLogTestMessage(0, "Entering debug loop; click 'Reset' to exit.");  \
               }  \
               if (do_loop) {  \
                  while (opvar_debug_loop) {  \
                     if (RESET_PUSHED) {  \
                        break;  \
                     }

#define END_DEBUG_LOOP \
                  }  /* end while (opvar_debug_loop)  */   \
               }   /* end if (do_loop) */    \
            }   /* close macro statement block */


// These macros are similar to BEGIN_DEBUG_LOOP, but also allow for user
// selection of which filters to test or to skip within the loop.  The user
// specifies filters via Opvars; the test passes in the current filter
// selection as an argument to the macro
#define BEGIN_FILTER_DEBUG_LOOP(pass, filter)  \
            {  /* Begin macro block.  This macro is opens a new block */  \
               /* (note curly braces), so we can safely declare stack  */  \
               /* variables.  */  \
               \
               /* Convert Opars to C++ variables */   \
               /* Filter Open:  all direct input paths disconnected / open */  \
               /* Filter Not Specified:  direct / unfiltered input path */  \
               /* DEBUG_LOOP controls whether looping is enabled at all.  */ \
               bool debug_loop  = false;/*var_debug_loop.Boolean();*/  \
               if(tester->GParmExists("DEBUG_LOOP")){  \
                   debug_loop = tester->GetGParmBool("DEBUG_LOOP");  \
               }  \
               /* LOOP_ON_PASS controls whether we loop on passing or failing measurement. */  \
               bool loop_pass   = false;/*var_loop_pass.Boolean();*/  \
               if(tester->GParmExists("LOOP_ON_PASS")){  \
                   loop_pass = tester->GetGParmBool("LOOP_ON_PASS");  \
               }  \
               /* The following three opvars select which filter settings */  \
               /* to include in the loop.  */  \
               bool filt_100khz = false;/*var_filt_100khz.Boolean();*/  \
               if(tester->GParmExists("Debug_Filter_100KHz")){  \
                   filt_100khz  = tester->GetGParmBool("Debug_Filter_100KHz");  \
               }  \
               bool filt_1mhz   = false;/*var_filt_1mhz.Boolean();*/  \
               if(tester->GParmExists("Debug_Filter_1MHz")){  \
                   filt_1mhz  = tester->GetGParmBool("Debug_Filter_1MHz");  \
               }  \
               bool filt_10mhz  = false;/*var_filt_10mhz.Boolean();*/  \
               if(tester->GParmExists("Debug_Filter_10MHz")){  \
                   filt_10mhz  = tester->GetGParmBool("Debug_Filter_10MHz");  \
               }  \
               /* bool filt_open   = false; var_filt_open.Boolean();   \
               if(tester->GParmExists("Debug_Filter_10MHz")){  \
                   filt_10mhz  = tester->GetGParmBool("Debug_Filter_10MHz");  \
               }  */\
               /* bool filt_direct = false; var_filt_direct.Boolean();  \
               if(tester->GParmExists("Debug_Filter_10MHz")){  \
                   filt_10mhz  = tester->GetGParmBool("Debug_Filter_10MHz");  \
               }  */\
 \
               bool do_loop = ! (loop_pass ^ (pass));  \
               bool filter_selected = false;  \
               filter_selected |= ((filter) == Filter100KHz) && (filt_100khz);  \
               filter_selected |= ((filter) == Filter1MHz) && (filt_1mhz);  \
               filter_selected |= ((filter) == Filter10MHz) && (filt_10mhz);  \
               /* filter_selected |= ((filter) == FilterOpen) && (filt_open); */  \
               /* filter_selected |= ((filter) == FilterNotSpecified) && (filt_direct); */  \
               if ((do_loop) && (debug_loop) && (filter_selected)) {  \
                 tester->DLogTestMessage(0, "Entering filter %s debug loop; click 'Reset' to exit.", qtmu_filter_names[filter]);  \
               }  \
               if ((do_loop) && (filter_selected)) {  \
                  while (debug_loop) {  \
                     if (RESET_PUSHED) {  \
                        break;  \
                     }

#define END_FILTER_DEBUG_LOOP \
                  }  /* end while (debug_loop)  */   \
               }   /* end if (do_loop) */    \
            }   /* close macro statement block */

//-----------------------------------------------------------------------------
// EXTERNAL REFERENCE
//-----------------------------------------------------------------------------
extern void ShowTraceMessage ( char *message, TRACE_MESSAGE_TYPE TypeID );
extern BOOL g_dutTestBypassed;

extern UINT QtmuDcv_Num_OVI_Samples;

//---------------------------------------------------------------------------------------------------------------------
// PROTOTYPES
//---------------------------------------------------------------------------------------------------------------------
extern bool Qtmuck (UINT slot);

extern bool Qtmuck_ForceAllTests();
extern CCV_STATE QtmuDcvInitialization(UINT slot);
extern CCV_STATE QtmuCleanup(int Slot);
// QTMU_BoardLevel_Tests.cxx
extern CCV_STATE QtmuBoardLevelTests(UINT slot);
extern bool Qtmuck_EEPROMTest(int slot);
extern bool Qtmuck_IDTest(UINT slot);
extern bool Qtmuck_DataBusTest(UINT slot);
extern bool Qtmuck_TemperatureTest(UINT slot);
extern bool Qtmuck_MemoryTest(UINT slot);

// QTMU_DC_Tests.cxx
extern CCV_STATE QtmuDCTests(UINT slot);
extern bool Qtmuck_DirectPathInputImpedanceTest(UINT slot);
extern bool Qtmuck_IndirectPathInputImpedanceTest(UINT slot);
extern bool Qtmuck_BufferedPath25VInputImpedanceTest(UINT slot);
extern bool Qtmuck_BufferedPath100VInputImpedanceTest(UINT slot);
extern bool Qtmuck_PhxDirectPathInputImpedanceTest(UINT slot);
extern bool Qtmuck_PhxIndirectPathInputImpedanceTest(UINT slot);
extern bool Qtmuck_PhxBufferedPath25VInputImpedanceTest(UINT slot);
extern bool Qtmuck_PhxBufferedPath100VInputImpedanceTest(UINT slot);
extern bool Qtmuck_DirectPathOpenCircuitTest(UINT slot);
extern bool Qtmuck_IndirectPathOpenCircuitTest(UINT slot);
extern bool Qtmuck_BufferedPath25VOpenCircuitTest(UINT slot);
extern bool Qtmuck_BufferedPath100VOpenCircuitTest(UINT slot);
extern bool Qtmuck_DirectPathProtectionClampTest(UINT slot);
extern bool Qtmuck_IndirectPathProtectionClampTest(UINT slot);

// QTMU_PathFunction_Tests.cxx
extern CCV_STATE QtmuPathFunctionalTests(UINT slot);
extern bool Qtmuck_LowV_SelfTest_Circuit(UINT slot);
extern bool Qtmuck_HighV_SelfTest_Circuit(UINT slot);
extern bool Qtmuck_HighI_SelfTest_Circuit(UINT slot);
extern bool Qtmuck_DirectPathFunctionTest(UINT slot);
extern bool Qtmuck_DirectTriggerFunctionTest(UINT slot);
extern bool Qtmuck_IndirectPathFunctionTest(UINT slot);
extern bool Qtmuck_IndirectTriggerFunctionTest(UINT slot);
extern bool Qtmuck_BufferedPath25VFunctionTest(UINT slot);
extern bool Qtmuck_Buffered25VTriggerFunctionTest(UINT slot);
extern bool Qtmuck_BufferedPath100VFunctionTest(UINT slot);
extern bool Qtmuck_Buffered100VTriggerFunctionTest(UINT slot);
extern bool Qtmuck_BufferedPath25VFunctionLowVoltTest(UINT slot);
extern bool Qtmuck_Buffered25VTriggerFunctionLowVoltTest(UINT slot);
extern bool Qtmuck_SyncbusTest(UINT slot);

extern bool Qtmuck_DUTANALOGIndirectPathFunctionTest(UINT slot);
extern bool Qtmuck_DUTANALOGDirectTriggerFunctionTest(UINT slot);
extern bool Qtmuck_BufferedPath25VOpenCircuitWiperTest(UINT slot);
extern bool Qtmuck_BufferedPath100VOpenCircuitWiperTest(UINT slot);

// QTMU_Measurement_Tests.cxx
extern CCV_STATE QtmuMeasurementTests(UINT slot);
extern bool Qtmuck_FilterPerformanceTest(UINT slot);
extern bool Qtmuck_TriggerFuncTest(UINT slot);
extern bool Qtmuck_FallTimeTest(UINT slot);
extern bool Qtmuck_HysteresisTest(UINT slot);
extern bool Qtmuck_PulseWidthTest(UINT slot);
extern bool Qtmuck_DelayTest(UINT slot);
extern bool Qtmuck_FrequencyTest(UINT slot);
extern bool Qtmuck_PeriodTest(UINT slot);
extern bool Qtmuck_DutyCycleTest(UINT slot);
extern bool Qtmuck_FrequencyMuxedModeTest(UINT slot);
extern bool Qtmuck_PeriodMuxedModeTest(UINT slot);
extern bool Qtmuck_DutyCycleMuxedModeTest(UINT slot);
extern bool Qtmuck_StreamingTEDMuxedModeTest(UINT slot);
extern bool Qtmuck_StartECLDelayTest(UINT slot);
extern bool Qtmuck_StopECLDelayTest(UINT slot);

// QTMU_Measurement_Tests.cxx
extern bool Qtmuck_BusFrequencyTest(UINT slot);
extern bool Qtmuck_BusPeriodTest(UINT slot);
extern bool Qtmuck_BusDutyCycleTest(UINT slot);
extern bool Qtmuck_BusRiseTimeTest(UINT slot);
extern bool Qtmuck_StreamingTEDTest(UINT slot);
extern bool Qtmuck_BufferedPath100VInputTest (UINT slot);

// QTMP_Tests.cxx
extern CCV_STATE QtmpTests(unsigned int slot);
extern CCV_STATE Qtmuck_BurstReadTest(UINT slot);
extern CCV_STATE Qtmuck_AutoRetriggerTest(UINT slot);
extern CCV_STATE Qtmuck_EventSkipTest(UINT slot);

// QTMU_Factory_Pre_Tests.cxx
extern CCV_STATE QtmuFactoryPreTests( UINT Slot );
extern CCV_STATE QtmuPLLTest(unsigned int slot);
extern CCV_STATE QtmuSelfTestHighVoltLeakageCircuitTest(unsigned int slot);
extern CCV_STATE QtmuSelfTestHighCurrentLeakageCircuitTest(unsigned int slot);
extern CCV_STATE QtmuSelfTestHighCurrentCircuitTest(unsigned int slot);
extern CCV_STATE QtmuSelfTestHighVoltCircuitTest(unsigned int slot);

// QTMU_Factory_Post_Tests.cxx
extern CCV_STATE QtmuFactoryPostTests( UINT Slot );
extern CCV_STATE QtmuFrequencyCoarseTriggerDelayInFPGATest(unsigned int Slot);
extern CCV_STATE QtmuBusFreqTest(unsigned int slot);
extern CCV_STATE QtmuBusPeriodTest(unsigned int slot);
extern CCV_STATE QtmuBusDutyCycleTest(unsigned int slot);
extern CCV_STATE QtmuBusRiseTimeTest(unsigned int slot);
extern CCV_STATE QtmuDelayArmTest(unsigned int slot);
extern CCV_STATE QtmuLevelShiftingTest(unsigned int slot);
extern CCV_STATE QtmuComparatorTest(unsigned int slot);
extern CCV_STATE QtmuTriggerComparatorTest(unsigned int slot);
extern CCV_STATE Qtmu25VACCompensationTest(unsigned int slot);
extern CCV_STATE Qtmu100VACCompensationTest(unsigned int slot);

// QTMU_Calibation.cxx
extern CCV_STATE QtmuCalibration(unsigned int slot);

bool      Qtmuck_SelfTestGoNoGo(UINT slot, UINT channel, UINT trigger, eQtmuSelfTestWaveformDCMode DCMode, double setPeriod = QTMU_CHECKER_SELF_TEST_PERIOD, bool *p_done = NULL, UINT *p_num_measurements = NULL, double *p_measured_period = NULL);


void DisqualifyTMU(unsigned int tmu);
//bool ConnectAvailableChannels(unsigned int slot, eQtmuPath path, eQtmuFilter filter);

bool      FindSignalInputForTrigger(UINT trigger, eQtmuPath path, eQtmuFilter filter, UINT *channel);
void      QtmuDcv_StartSelfTestWaveform(UINT slot, double Period, double PulseWidth, unsigned int NumberOfPulses = 0, eQtmuSelfTestWaveformDCMode DCMode = SelfTestHighCurrent);
void      QtmuDcv_ClearSelfTestWaveform(UINT slot, double Period, double PulseWidth, eQtmuSelfTestWaveformDCMode DCMode = SelfTestHighCurrent);
void      QtmuDcv_StopSelfTestWaveform(UINT slot);

void SelfTestPeriodMeasurement(UINT slot, UINT channel, eQtmuPath path, double set_period, bool *p_done, unsigned int *p_num_measurements, double *p_measured_period, unsigned int trigger);

STISTATUS QtmuDcv_CheckDriverReturnValue(const char *func_name, STISTATUS retval, int slot, int channel = TR_NO_INT);

void      QtmuDcv_ConnectFilterPath(UINT slot, UINT channel, eQtmuFilter filter, eQtmuPath path);
void      QtmuDcv_ConnectCalBusRelay(UINT slot, UINT channel);

void      QtmuDcv_ConnectCalbusToBackplane(UINT slot);
void      QtmuDcv_DisconnectCalbusFromBackplane(UINT slot);
void      QtmuDcv_DisconnectPath(UINT slot, UINT channel);
void      QtmuDcv_StartQtmu(UINT slot, UINT channel);
bool      QtmuDcv_MeasurementStatus(UINT slot, UINT channel);
void      QtmuDcv_SetECLDelay(UINT slot, UINT channel, UINT startDelay, UINT stopDelay); 
void      QtmuDcv_ReadMeasurements(UINT slot, UINT channel,
            UINT *p_actual_measurements, ULONG **p_event_count, double **p_measured_value,
            unsigned int **p_st0data = 0, unsigned int **p_td0data = 0);

double    QtmuDcv_OviMeasureVoltage();
double    QtmuDcv_OviMeasureCurrent();
bool      OviTest(unsigned int slot);

// QTMU_Init.cxx

CCV_STATE QTMU_Cleanup();
CCV_STATE QTMU_Init( void );
#undef  AUTONUM
#define AUTONUM (-1000)
