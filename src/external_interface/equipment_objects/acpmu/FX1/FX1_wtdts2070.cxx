/*#######################################################################################################################
   File: wtdts2070.cxx
   Author: Ken Friesen, 10-14-1994.
   wtdts2070.cxx: Main code for controlling the wtdts instrument. The class definition is in wtdts2070.hxx.
   History:
            1995 -Ken-  Added code for driver on cal.
       2-05-1996 -Ken-  Modified wavetek thresholds to 0.0V for CH1 and CH2 and -0.25V for ARM1 and ARM1.
       4-30-1996 -Ken-  Modified DWBF pin group from 0 to ~0.
       5-08-1996 -Ken-  Added access into WaveTek filter capability.
       9-17-1996 -Ken-  Made the following changes:
                          1) Added support for ACMUX box with 10dB of direct path attenuation.
                          2) Added support for ARM zero level shifter buffer changes (jumpers of 1 or greater).
                          3) Resolved GPIB hangup issue with ACMUX box.
                          4) Improved throughput.
      12-03-1996 -Ken-  Added site number as last argument of select_source method.
       1-07-1997 -Ken-  Modified macro send and TRG methods so that the start and stop counts follow the measurement type. This allows
                        Microflows that setup parameters to occur before the measurement type is known.
       1-12-1997 -Ken-  Added method to retrieve all samples from measurements.
       1-31-1997 -Ken-  Added static method and data members to identify calibration executions.
       2-12-1997 -Ken-  Fixed handling of load board calibration factors.
       5-01-1997 -Ken-  Corrected ACMUX ID string and error text for error printing.
       5-30-1997 -Ken-  Added method to allow DC voltage measurements on input channels.
       6-13-1997 -Ken-  Added code to optionally disable 200MHz cal signal at end of external calibrate method.
      11-24-1997 -Ken-  Changes added by Ric Dokken
                          1) Added Shmem Debug Bits
                          2) Modified :ACQ:WIND routine in measure_strobe function to use (float) increment
                             rather than (int) increments due to WaveCrest bug.  No change in operation.
                          3) Removed array processing code from get_measurement_array function and made
                             generic private function process_returned_array that is used also by eye_width.
                          4) Added eye_width function.
                          5) Added "hack" to setup_filter function to work-around WaveCrest lock-up condition.
      12-04-1997 -Ken-  Speed improvements by substititing statusing for some delays.
      12-13-1997 -Ken-  Changes by Ric D. & John M.
                          1) Resolved setup_filter "hack".
                          2) Added Eye-Width robustness.
                          3) Added *CLS to "get_strobed_measurement_array" to clear MAV bit.
                          4) Added data valid check to "get_strobed_measurement_array".
      12-15-1997 -Ken-  Fixed direct voltage setting when using single channel measurements.
      12-16-1997 -Ken-  Fixed direct attenuation calculation in "get_strobed_measure_array".
       3-07-1998 -Ken-  Changes added by Ric Dokken
                          1) Added more Shmem Debug Bits
                          2) Changed OPC? to OPC.  This eliminated necessary listen after busy-poll.
                             Resolved much of lock-up problem when using Ultra.
                          3) Modified cal to use defaults if calfile does not exist rather than abort.
                          4) Changed select sources to only load cal in two-channel (tpd) measurements.
                             Made period/freq/pw type cal factors common amonst all pins.
                          5) Added support for Fusion-DS (NT)
                          6) Started conversion of cout to fprintf(get_execfp(IO_DD) to avoid stream racing.
       4-25-1998 -Ken-  Changes added by Ric Dokken
                          1) Changed Eye routine to Data_analysis and expanded functionality.
                          2) Added debug bit to characterize calibration load time.
       7-21-1998 -Re -  Implemented Jim P fix for initialization and external arm delays.
       8-20-1999 -RST-  Change exec_fp[xx] to get_execfp( xx ) because of possible NULL pointer.
       5-21-2000 -MPB-  LTXun10042 - Update get_results and get_measurement_array functions to correctly
                        apply POGO and LB_Off values.  Removed D50 code.  Update TMU pointer. Add function
                        load_lb_offsets to allow for focus cal offsets to be loaded into the object.
       5-26-2000 -MPB-  LTXun10042 - Update measure function to compensate for non-1nS base periods.
       6-15-2000 -MPB-  LTXun10042 - Add changes to deal with loadboard offsets.  Update get _results
                        to show cal factors in simulate mode.
       8- 1-2000 -ADay  Work to speed up the CTMU
      11- 5-2000 -BS -  Added code to check if a CTMU is on the tester prior to creating a wtdts
                        object.   If no CTMU, do not create object but return NULL pointer (SPR LTXun05011).
      11-18-2000 -BS -  Removed erroneous text for failure to open CTMU calfile (SPR LTXun05011).
       5-18-2001 -JFA-  Revised code.
       050523    -mpb-  SPR 100431 - Change GPIB bus selection to GPIB_PH bus.

       ########################################################################################################################*/

#include <tm_globals.hxx>
#include <strings.h>
#include <standard_cal.h>

using namespace std;

//---- Global declarations:
const int      BlockBufferSize = 20;
eVt_wtdts*     eVt_wtdts::DTS  = NULL;     // DTS internal to the system configured with ACMUX
eVt_wtdts*     eVt_wtdts::XDTS = NULL;     // DTS external to the system without ACMUX
static boolean wtdts_gpib_debug = FALSE;
static boolean wtdts_timeout_debug = FALSE;
static int32   timeout_counter = 0;
static int     BufferWrites = 0;
static int32   data_len;
static char    sp_status;
static char    outputBuff[TMU_output_string_max_length] = "";
static ev_block_struct_t BlockBuffer[BlockBufferSize];
static ev_block_array BlockBufferPointer = &(BlockBuffer[0]);

/************************************************************
***********************************************************/

#define DTS_EXTERNAL_ARM_LATENCY 2.5e-9
#define DTS_ARM_LATENCY 0.5e-9

//############################################################
//  Class constructor
//############################################################
eVt_wtdts::eVt_wtdts(int32& status,
                     const int16  test_head,
                     const int16  device_address,
                     const int16  make_acmux_object)
    : last_request(0), actual_test_head(0), acmux_object_active(0), wtdts_ptr(NULL),
      acmux_ptr(NULL), trigger_pending(FALSE), obj_valid(FALSE), last_ch1_mux_pin(-1), last_ch2_mux_pin(-1),
      ch1_tc(0), ch2_tc(0), measurement_delay(TMU_default_measure_time), ch1_direct(0), ch2_direct(0),
      arm1_direct(0), arm2_direct(0), stored_measurement_type((TMU_meas_type)0), stored_ch1_driver_on_cal(FALSE),
      stored_ch2_driver_on_cal(FALSE), stored_last_sample_size(0), ARM_buffer_with_zero_ref(TRUE),
      percentage_used(FALSE), last_average_value(0.0), last_stddev_value(0.0), last_min_value(0.0),
      last_max_value(0.0), wtdts_model_number(0), wtdts_rev_number(0), wtdts_dash_number(0),
      currMsrChan(TMU_select_ch1), currFunc(TMU_high_pulse), CH1_RTD_value(0.0), CH2_RTD_value(0.0) {
    last_request = TMU_valid_request;

    status = last_request;
    TR_DEBUG1(GPIB_COMMAND, BIT_0, FALSE, "eVt_wtdts [constructor]: exiting. LRWNVN = %d:", last_request);
} // Class constructor

//############################################################
//  Class destructor
//############################################################
eVt_wtdts::~eVt_wtdts(void) {
} // Class destructor

//############################################################
//  Initialize
//############################################################
int32 eVt_wtdts::initialize(void) {

    return(last_request);
} // Initialize

//############################################################
//  allocateTmu
//      Returns an unique instance of eVt_wtdts class for the CTMU internal DTS207x (DTS)
//      or for the CTMU external DTS207x (XDTS)
//############################################################
eVt_wtdts* eVt_wtdts::allocateTmu(boolean extDTS) {
eVt_wtdts* ptrDTS = NULL;
int32 status;
    return(ptrDTS);
} // allocateTmu

