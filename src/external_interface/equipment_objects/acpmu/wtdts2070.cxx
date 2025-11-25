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
########################################################################################################################*/

#include <tm_globals.hxx>
#include <strings.h>
#include <standard_cal.h>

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

//############################################################
//  WTDTS_FlushBlockBuffer
//############################################################
static void WTDTS_FlushBlockBuffer() {
    if (BufferWrites > 0) {
        tr_block_write(BlockBufferPointer, BufferWrites * sizeof(ev_block_struct_t), 0);
        BufferWrites = 0;
        (void)tr_read_int(TPA_0, TSSMODE, ~0, NULL);  // Resync TPA
    }
} // WTDTS_FlushBlockBuffer

//############################################################
//  WTDTS_LoadReg
//############################################################
static void WTDTS_LoadReg(boolean FloatPoint, reg_names reg_name, int pin_def, int32 i_value, float f_value) {
    BlockBuffer[BufferWrites].reg_name = reg_name;
    BlockBuffer[BufferWrites].pin_def = pin_def;
    if (FloatPoint) {
        BlockBuffer[BufferWrites].i_value = 0;
        BlockBuffer[BufferWrites++].f_value = f_value;
    }
    else {
        BlockBuffer[BufferWrites].i_value = i_value;
        BlockBuffer[BufferWrites++].f_value = TR_NO_FLOAT;
    }
    if (BufferWrites >= BlockBufferSize)
        WTDTS_FlushBlockBuffer();
} // WTDTS_LoadReg

/************************************************************
***********************************************************/
static void TimeDelay(double time)
{
   if (time < 0)
      time = 0.0;
   //check if time is greater than 2 seconds.  If it is, then sleep
   if (time > 1.0)  {
      int sleepTime = (int)time;
      sleep(sleepTime);
   }
   else {
      double origTime = ev_GetTime();
      double presentTime = origTime;
      while (presentTime < origTime + time)
      {
         presentTime = ev_GetTime();
      }
  }
}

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
    
    // Check if we can emulate the internal WTDTS with the C3G:
    if (EVe_CTMU::GetInstrumentType() != NO_CTMU && device_address != TMU_2nd_wtdts_address)
    {
        // The following C3G parameters are not subject to change by this
	// emulator:
        for (int ch = 0; ch < CTMU_DIRECT_CHANNEL_NUMBER; ch++)
	{
	    C3GParameters[ch].DirectTerminationLevel = 0.0;
	    C3GParameters[ch].DirectMinFrequency = 1e6;

	    C3GParameters[ch].BlockArm = C3G_BLOCK_IMMEDIATELY;
	    C3GParameters[ch].BlockArmRepeatTime = 0.0;

	    C3GParameters[ch].StartArmRepeatTime = 0.0;
	    C3GParameters[ch].StartArmTdelEnable = TRUE;
	    C3GParameters[ch].StartArmTdel = DTS_ARM_LATENCY;
	    C3GParameters[ch].StartArmEdelInc = 0;
	    C3GParameters[ch].StartArmEdelIncMode = C3G_PER_BLOCK_INCREMENT;

	    C3GParameters[ch].StopArm = C3G_STOP_DEFAULT;
	    C3GParameters[ch].StopArmTdelEnable = FALSE;
	    C3GParameters[ch].StopArmEdelIncMode = C3G_PER_BLOCK_INCREMENT;

	    C3GParameters[ch].WaitForCTMUReady = TRUE;

            C3GInstalled = TRUE;
            C3GExtArmUpdateNeeded = FALSE;    
	}
    }
    else
        C3GInstalled = FALSE;

    TR_DEBUG1(GPIB_COMMAND, BIT_0, FALSE, "eVt_wtdts[constructor]: entering. LRWNVN = %d: ", last_request);
    if (test_head != 1 && test_head != 2) {
        last_request = TMU_invalid_test_head; // Non valid test head number.
        actual_test_head = 1;
    }
    else actual_test_head = test_head; // Place test head in class variable.
    if (!C3GInstalled)
    {
    	wtdts_ptr = new eVt_gpib(eV_gpib_sys_bus, device_address, actual_test_head); // Open GPIB object
    	ARM_buffer_with_zero_ref = TRUE; // Defaults to new ACMUX box buffer.
    	if (EVt_CONNECTED_TO_TESTER) {
    	    acmux_object_active = make_acmux_object;
    	    if (acmux_object_active) {
    		acmux_ptr = new eVt_acmux(actual_test_head); // Construct ACMUX object.
    		if (!acmux_ptr->valid()) { // Check the ACMUX object.
//---- Execute reset and then check if valid again.
    		    acmux_ptr->reset();
    		    if (!acmux_ptr->valid()) {
    			if (last_request == TMU_valid_request)
    			    last_request = TMU_acmux_invalid; // ACMUX did not initialize.
    			TR_DEBUG0(GPIB_COMMAND, BIT_0, FALSE, "Unable to validate acmux object");
    			status = last_request;
    			return;
    		    }
    		}
    		else {
    		    acmux_ptr->reset(); 					   // Reset this new object.
int                 major_rev, minor_rev, jumpers;  // TMU box is identified by a different jumper setting.
    		    if (!acmux_ptr->identify(major_rev, minor_rev, jumpers)) {
    			last_request = TMU_acmux_invalid;	    // ACMUX is not valid..
    			return;
    		    }
    		    ARM_buffer_with_zero_ref = (boolean)(jumpers > 0); // Jumpers of 1 and over are zero ref.
    		    TR_DEBUG3(GPIB_COMMAND, BIT_0, FALSE, "eVt_wtdts [constructor]: ACMUX major rev = %d, minor rev = %d, jumpers = %d", major_rev, minor_rev, jumpers);
    		}
    	    }
    	    if (!wtdts_ptr->initialize()) { // Initialize the gpib line.
    		last_request = TMU_init_error;  	       // GPIB did not initialize.
    		TR_DEBUG0(GPIB_COMMAND, BIT_0, FALSE, "Unable to initialize wtdts device");
    		status = last_request;
    		return;
    	    }
    	    else if (!wtdts_ptr->valid()) { // Check the TMU object.
    		last_request = TMU_object_not_valid;  // TMU did not initialize.
    		TR_DEBUG0(GPIB_COMMAND, BIT_0, FALSE, "Unable to validate wtdts object");
    		status = last_request;
    		return;
    	    }
    	}
    } // !C3GInstalled
    if (last_request == TMU_valid_request)
        last_request = initialize(); // Initialize this new object.
    if (!C3GInstalled) 
        check_meter_status();
    status = last_request;
    TR_DEBUG1(GPIB_COMMAND, BIT_0, FALSE, "eVt_wtdts [constructor]: exiting. LRWNVN = %d:", last_request);
} // Class constructor

//############################################################
//  Class destructor
//############################################################
eVt_wtdts::~eVt_wtdts(void) {
    if (EVt_CONNECTED_TO_TESTER) {
        TR_DEBUG1(GPIB_COMMAND, BIT_0, FALSE, "eVt_wtdts [destructor]: entering. LRWNVN = %d:", last_request);
//---- Disables the last pin w/AllPinWrite:
#if 0 || 0
        tr_write_int(BIALL  , ~0,          9, 0);
        tr_write_int(FAMODE , ~0, 0X00002800, 0);
        tr_write_int(BIALL  , ~0,          8, 0);
#elif defined (VX4) || defined (VX6_TEMPNT)

        tr_write_int(CBALL  , ~0,          3, TR_SECURITY_CODE);
        tr_write_int(PETMUCH, ~0,       0x24, TR_SECURITY_CODE);
        tr_write_int(CBALL  , ~0,          2, TR_SECURITY_CODE);
#endif
        if (!C3GInstalled)
	{
            select_cal_signal(TMU_cal_signal_off); // Turn off 200MHz cal signal to reduce noise.
            if (acmux_object_active) {
                acmux_ptr->reset(); // Reset to insure no relays are left in imcompatible states.
                delete acmux_ptr;                                                  // Deallocate the dynamic memory.
            }
            delete wtdts_ptr;                                                // Deallocate the dynamic memory.
        }    
    }
} // Class destructor

//############################################################
//  Initialize
//############################################################
int32 eVt_wtdts::initialize(void) {
    if (TR_DEBUG(GPIB_COMMAND, BIT_26, 0)) wtdts_timeout_debug = TRUE;
    TR_DEBUG1(GPIB_COMMAND, BIT_0, FALSE, "eVt_wtdts [initialize]: entering. LRWNVN = %d:", last_request);
    obj_valid = FALSE;
    last_request = TMU_valid_request;
    if (!C3GInstalled)
    {
    	wtdts_ptr->remote_enable();
    	TR_DEBUG1(GPIB_COMMAND, BIT_0, FALSE, "[initialize]: After object created. LRWNVN = %d:", last_request);
    	if (EVt_CONNECTED_TO_TESTER) {
    	    wtdts_ptr->talk("*CLS; *IDN?"); // Request the meters ID.
    	    if (!Wait_for_status_time(0X10, 15))
    		return(last_request);
    	    wtdts_ptr->serial_poll(sp_status);
    	    if (sp_status & 0X02) {
    		TR_DEBUG0(GPIB_COMMAND, BIT_0, FALSE, "[initialize]: Sending GO.");
    		wtdts_ptr->talk("*CLS; :SYST:GO; *OPC?"); // Respond to any powerup messages.
    		if (!Wait_for_status_count(0X10, 1000))
    		    return(last_request);
    		wtdts_ptr->listen(outputBuff, data_len, TMU_output_string_max_length);  // Toss the one
    	    }
    	    else wtdts_ptr->talk("*CLS"); // Clear all errors.
    	    TR_DEBUG1(GPIB_COMMAND, BIT_0, FALSE, "[initialize]: Initial Serial Poll is 0x%X", (int)sp_status);
    	    check_meter_status();
    	    wtdts_ptr->timeout(1.0);  // Set GPIB timeout to low value.
    	    get_wtdts_id();
    	    if (last_request != TMU_valid_request)
    		return(last_request);
    	    TR_DEBUG1(GPIB_COMMAND, BIT_0, FALSE, "[initialize]: After initial ID read : %s", outputBuff);
    	    check_meter_status();
    	    if (last_request != TMU_valid_request)
    		return(last_request);
    	    wtdts_ptr->timeout(TMU_default_timeout);  // Set GPIB timeout to default.
    	    wtdts_ptr->talk("*ESE127; *SRE59; *RST; *OPC?"); // All but PON, SDS. Reset.
    	    if (!Wait_for_status_count(0X10))
    		return(last_request);
    	    wtdts_ptr->listen(outputBuff, data_len, TMU_output_string_max_length);  // Toss the one.
    	    check_meter_status();
    	    wtdts_ptr->talk("*CLS; *ESE 127; *SRE 59; *OPC?"); //All but PON and SDS
    	    if (!Wait_for_status_count(0X10))
    		return(last_request);
    	    wtdts_ptr->listen(outputBuff, data_len, TMU_output_string_max_length);  // Toss the one.
//---- Disable filter, Turn off front panel and keyboard.
    	    wtdts_ptr->talk(":SYST:LONGOFF; :SYST:HEADOFF; :DISP:FILT OFF; :DISP:STAT OFF; :DISP:PAN OFF; *OPC?");
    	    if (!Wait_for_status_count(0X10))
    		return(last_request);
    	    wtdts_ptr->listen(outputBuff, data_len, TMU_output_string_max_length);  // Toss the one.
    	    select_cal_signal(TMU_cal_signal_off);  // Turn off 200MHz cal signal to reduce noise.
#if 0 || defined (VX6_TEMPNT)

            // Set the TMBD2 board to arm on pattern:
            tr_write_int (TMCTMUARM, ~0, 0x2000000, TR_SECURITY_CODE);
#endif
    	}
    } // !C3GInstalled
    else 
        get_wtdts_id();
    
    obj_valid = TRUE;
    stored_ch1_driver_on_cal = FALSE; // Set to false.
    stored_ch2_driver_on_cal = FALSE; // Set to false.
    last_ch1_mux_pin         = -1;    // Set last mux pin to not used.
    last_ch2_mux_pin         = -1;    // Set last mux pin to not used.
    ch1_tc                   = 0;     // Set ch1 tester channel to 0.
    ch2_tc                   = 0;     // Set ch2 tester channel to 0.
    ch1_direct               = 0;     // Initialize ch1 to non-direct enable.
    start_direct_vref        = 0.0;   // initial ch1 (start) direct reference voltage
    start_pinmux_vref        = 0.0;   // initial ch1 (start) pinmux reference voltage
    ch2_direct               = 0;     // Initialize ch2 to non-direct enable.
    stop_direct_vref         = 0.0;   // initial ch2 (stop) direct reference voltage
    stop_pinmux_vref         = 0.0;   // initial ch2 (stop) pinmux reference voltage
    arm1_direct              = 0;     // Initialize arm1 to non-direct enable.
    arm1_direct_vref         = 0.0;   // initial arm1 direct reference voltage
    arm2_direct              = 0;     // Initialize arm2 to non-direct enable.
    arm2_direct_vref         = 0.0;   // initial arm2 direct reference voltage
    v_start_strobe           = TMU_min_strobe_delay;   // initial voltage strobe start delay
    v_stop_strobe            = TMU_min_strobe_delay + 100e-9;   // initial voltage strobe start delay
    if (ARM_buffer_with_zero_ref)
         arm1_pinmux_vref = arm2_pinmux_vref = TMU_ch_threshold_voltage;
    else arm1_pinmux_vref = arm2_pinmux_vref = TMU_arm_threshold_voltage;   // initial arm2 pinmux reference voltage
    measurement_delay  = TMU_default_measure_time;  // Initialize measurement delay.
    trigger_pending    = FALSE;  // No trigger pending.
    percentage_used    = FALSE;  // User levels are default
    last_average_value = 0.0;
    last_stddev_value  = 0.0;
    last_min_value     = 0.0;
    last_max_value     = 0.0;
    currMsrChan = TMU_select_ch1;
    currFunc = TMU_high_pulse;
//---- Initialize arrays:
    bzero(&initVals, sizeof(initVals));
    bzero(testParams, sizeof(testParams));
//---- Initialize the DTS functional parameter structures if on simulator
    initVals.initialized = FALSE;
    initVals.newParam    = FALSE;
    initVals.channel     = TMU_select_ch1;
    initVals.armTrgSrc   = TMU_internal_source;
    initVals.armEnaSeq   = TMU_stop;
    initVals.armStartInp = TMU_arm1;
    initVals.armStopInp  = TMU_arm1;
    if (get_rev_number() < 2)
         { initVals.arm1InpSlope = initVals.arm2InpSlope = TMU_rise; }
    else { initVals.arm1InpSlope = initVals.arm2InpSlope = TMU_fall; }
    initVals.arm1InpVref = ARM_buffer_with_zero_ref ? TMU_ch_threshold_voltage : TMU_arm_threshold_voltage;
    initVals.arm2InpVref = ARM_buffer_with_zero_ref ? TMU_ch_threshold_voltage : TMU_arm_threshold_voltage;
    initVals.chanPercent   = 50;
    initVals.startChanVref = TMU_ch_threshold_voltage;
    initVals.stopChanVref  = TMU_ch_threshold_voltage;
    initVals.armStartCount = 1;
    initVals.armStopCount  = 1;
    initVals.sampleSize    = 1;
    initVals.vstrobeStart  = TMU_min_strobe_delay;
    initVals.vstrobeStop   = TMU_min_strobe_delay + 10e-9;
    initVals.dispUserOn    = 1;
    if (TR_DEBUG(GPIB_COMMAND, BIT_0, 0)) {
        fprintf( stdout, "  Setup Params :\tInitialize %d\t\tnewParams %d\n", initVals.initialized, initVals.newParam );
        fprintf( stdout, "  \t\tchannel %d\t\ttrig src %d\t\tarm seq %d\n", initVals.channel, initVals.armTrgSrc, initVals.armEnaSeq );
        fprintf( stdout, "  \t\tstrt inp %d\t\tstop inp %d\t\tstrt slope %d\n", initVals.armStartInp, initVals.armStopInp, initVals.arm1InpSlope );
        fprintf( stdout, "  \t\tstop slope %d\t\tstrt vref %g\t\tstop vref %g\n", initVals.arm2InpSlope, initVals.startChanVref, initVals.stopChanVref );
        fprintf( stdout, "  \t\tstrt count %d\t\tstop count %d\t\tpercent %d\n", initVals.armStartCount, initVals.armStopCount, initVals.chanPercent );
        fprintf( stdout, "  \t\tarm1 ref %g\t\tarm2 ref %g\t\tvstrb strt %g\n", initVals.arm1InpVref, initVals.arm2InpVref, initVals.vstrobeStart);
        fprintf( stdout, "  \t\tvstrb stop %g\n", initVals.vstrobeStop);
    }
    for (TMU_meas_type func = TMU_high_pulse; func < TMU_MaxTests; (*(int*)&func)++) {
        testParams[func] = initVals;
//---- Handle the exceptions in the initializations here
        switch (func) {
            case TMU_rise_time:
            case TMU_fall_time: testParams[func].chanPercent  =  10; break;
            case TMU_period:    testParams[func].armStopCount =   2; break;
            case TMU_frequency: testParams[func].armStopCount = 256; break;
            case TMU_TPDrr:
            case TMU_TPDrf:
            case TMU_TPDfr:
            case TMU_TPDff:     testParams[func].channel = TMU_select_both; break;
        }
        if (func < TMU_Eye)
            SetFunctionParams(func, testParams[func]);
    }
    last_request = load_calfile_into_object(FALSE); // get the calfactors from the disk.
    last_request = load_cal_factors(TMU_cal_factors.DTS_ext_vals);
    for (int index = 0; index < EVc_MAX_CTMUPINS; index++)
        TMU_cal_factors.LdBd[index] = 0;
    SetArm2Path(TMU_off); // Second arm not supported
    (void)direct_threshold_voltages(0.0, 0.0, 0.0, 0.0);  // Set direct path thresholds to 0V.
    TR_DEBUG1(GPIB_COMMAND, BIT_0, FALSE, "eVt_wtdts [initialize]: exiting. LRWNVN = %d:", last_request);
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
    if (extDTS) {  //  use the external unit
        if (XDTS == NULL) {
            XDTS = new eVt_wtdts(status, evc_RunTime::GetTestHead(), TMU_2nd_wtdts_address, FALSE);
            if (status) {
                if (XDTS)
                    delete XDTS;
                XDTS = NULL;
            }
        }
        ptrDTS = XDTS;
    }
    else {  //  use the internal unit
        if (DTS == 0) {
            if (!ev_ts->TesterHWConfig.GetCTMUStatus())   // CTMU on tester?
                DTS = NULL;
            else if (DTS == NULL) {
                DTS = new eVt_wtdts(status, evc_RunTime::GetTestHead());
                if (status) {
                    if (DTS)
                        delete DTS;
                    DTS = NULL;
                }
            }
        }
        ptrDTS = DTS;
    }
    return(ptrDTS);
} // allocateTmu

//############################################################
//  Wait_for_status_time
//############################################################
boolean eVt_wtdts::Wait_for_status_time(int16 status, int32 timeout) {
double origTime = ev_GetTime();
double presentTime = origTime;
    while (presentTime < origTime + timeout) {
        wtdts_ptr->serial_poll(sp_status);
        if (sp_status & status) {
            presentTime = ev_GetTime();
            break;
        }
        presentTime = ev_GetTime();
    }
    if (!(sp_status & status)) {   // MAV bit
        last_request = TMU_gpib_timeout;
        if (wtdts_timeout_debug) cout << "[initialize]: Timeout after : " << presentTime-origTime << " seconds." << endl;
        return(FALSE);
    }
    return(TRUE);
} // Wait_for_status_time

//############################################################
//  Wait_for_status_count
//############################################################
boolean eVt_wtdts::Wait_for_status_count(int16 status, int32 timeout) {
int counter = 0;
    do
        wtdts_ptr->serial_poll(sp_status);
        while (!(sp_status & status) && counter++ <= timeout);  // Wait for MAV.
    if (wtdts_timeout_debug) cout << "[initialize]: timeout_counter : " << timeout_counter << endl;
    if (counter >= timeout) {
        last_request = TMU_gpib_error;
        if (wtdts_timeout_debug) cout << "[initialize]: exiting. LRWNVN : " << last_request << endl;
        return(FALSE);
    }
    return(TRUE);
} // Wait_for_status
//############################################################
//  get_wtdts_id
//############################################################
void eVt_wtdts::get_wtdts_id() {
    last_request = TMU_valid_request;
    if (!EVt_CONNECTED_TO_TESTER && !C3GInstalled) {
        strcpy(outputBuff, "TMU running in simulate mode");
        wtdts_rev_number = 0;
        wtdts_dash_number = 0;
        return;
    }
    if (C3GInstalled)
    {
        strcpy(outputBuff, "DTS is being emulated with CTMU_3G.");
        wtdts_rev_number = 5;  // any number greater than 1 should do
        wtdts_dash_number = 1; // any number greater than 0 should do
        return;
    }
    TR_DEBUG1(GPIB_COMMAND, BIT_0, FALSE, "eVt_wtdts [get_wtdts_id]: entering. LRWNVN = %d:", last_request);
    strcpy(outputBuff, "THIS IS THE DEFAULT.");
    wtdts_ptr->talk("*CLS; *IDN?");  // Request the meters ID.
    if (!Wait_for_status_count(0X10))
        return;
    wtdts_ptr->listen(outputBuff, data_len, TMU_output_string_max_length); // Read ID back from meter.
    check_meter_status();
//---- Form of returned string is 'WAVE,DTS,03.06'.  Retrieving WaveCrest's Model Number.
char conv_string[6]; bzero(conv_string, 6);
int ix = 0;
    while (outputBuff[ix] != '-' && ix < 30)
        ix++;
    if (outputBuff[ix] == '-') {
         conv_string[0] = outputBuff[ix + 1];
         conv_string[1] = outputBuff[ix + 2];
         conv_string[2] = outputBuff[ix + 3];
         conv_string[3] = outputBuff[ix + 4];
         conv_string[4] = 0;
         wtdts_model_number = atoi(conv_string);
         if (wtdts_gpib_debug) cout << "[initialize]: " << "Model number of Wavetek is " << wtdts_model_number << "." << endl;
    }
    else if (last_request == TMU_valid_request)
        last_request = TMU_invalid_wtdts_rev;  // Error reading model, rev or dash number.
//---- Retrieving WaveCrest's Model Number:
    ix = 0;
    while (outputBuff[ix] != '.' && ix < 30)
        ix++;
    if (outputBuff[ix] == '.') {
        conv_string[0] = outputBuff[ix - 2];
        conv_string[1] = outputBuff[ix - 1];
        conv_string[2] = 0;
        wtdts_rev_number = atoi(conv_string);
        conv_string[0] = outputBuff[ix + 1];
        conv_string[1] = outputBuff[ix + 2];
        conv_string[2] = 0;
        wtdts_dash_number = atoi(conv_string);
        TR_DEBUG2(GPIB_COMMAND, BIT_0, FALSE, "[get wtdts id]: Revision number of Wavetek is %d, Dash number of Wavetek is %d", wtdts_rev_number, wtdts_dash_number);
    }
    else if (last_request == TMU_valid_request)
        last_request = TMU_invalid_wtdts_rev;  // Error reading rev or dash number.
    if (wtdts_rev_number < 1 || wtdts_rev_number > 99 || wtdts_dash_number < 1 || wtdts_dash_number > 99) {
        wtdts_dash_number = 0;
        wtdts_rev_number = 0;
        if (last_request == TMU_valid_request)
            last_request = TMU_invalid_wtdts_rev;  // rev or dash number is illegal.
    }
    TR_DEBUG1(GPIB_COMMAND, BIT_0, FALSE, "[get_wtdts_id]: id = %d:", outputBuff);
    TR_DEBUG1(GPIB_COMMAND, BIT_0, FALSE, "eVt_wtdts [get_wtdts_id]: exiting. LRWNVN = %d:", last_request);
} // get_wtdts_id

//############################################################
//  load_cal_factors
//############################################################
int32 eVt_wtdts::load_cal_factors(TMU_DTS_cal_factor_struct& tmu_cals) {
boolean wtdts_cal_debug = FALSE;
    if (TR_DEBUG(GPIB_COMMAND, BIT_19, 0)) wtdts_cal_debug = TRUE;
    if (!EVt_CONNECTED_TO_TESTER || C3GInstalled)
        return(TMU_valid_request);
    if (!obj_valid)
        return(TMU_object_not_valid);
    last_request = TMU_valid_request;
    bzero(outputBuff, TMU_output_string_max_length);
    if (wtdts_cal_debug) cout << "[load_calfactors]: entering. LRWNVN : " << last_request << endl;
    sprintf(outputBuff, "*CLS; :CAL:DATA %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d; *OPC",
           (int32)(tmu_cals.TPDpp  *1E+12), (int32)(tmu_cals.TPDnn  *1E+12), (int32)(tmu_cals.TPDpn  *1E+12),
           (int32)(tmu_cals.TPDnp  *1E+12), (int32)(tmu_cals.TTp_ch1*1E+12), (int32)(tmu_cals.TTn_ch1*1E+12),
           (int32)(tmu_cals.PWp_ch1*1E+12), (int32)(tmu_cals.PWn_ch1*1E+12), (int32)(tmu_cals.PER_ch1*1E+12),
           (int32)(tmu_cals.FRQ_ch1*1E+12), (int32)(tmu_cals.TTp_ch2*1E+12), (int32)(tmu_cals.TTn_ch2*1E+12),
           (int32)(tmu_cals.PWp_ch2*1E+12), (int32)(tmu_cals.PWn_ch2*1E+12), (int32)(tmu_cals.PER_ch2*1E+12),
           (int32)(tmu_cals.FRQ_ch2*1E+12));
    if (wtdts_cal_debug) cout << "[load_calfactors]: Sending cal factors : " << outputBuff << endl;
    wtdts_ptr->talk(outputBuff);             // Send calibration data to meter.
    if (TR_DEBUG(GPIB_COMMAND, BIT_26, 0)) wtdts_timeout_debug = TRUE;
    if (!Wait_for_status_count(0X20))
        return(last_request);
    if (wtdts_cal_debug) {
        wtdts_ptr->talk(":CAL:DATA?");            // Request the calibration data.
        if (!Wait_for_status_count(0X10))
            return(last_request);
        wtdts_ptr->listen(outputBuff, data_len, 200);
        if (wtdts_cal_debug) cout << "[load cal factors]: Cal Factor buffer read is " << outputBuff << " Length is : " << data_len << endl;
    }
    check_meter_status();
    if (wtdts_cal_debug) cout << "[load_cal_factors]: exiting. LRWNVN : " << last_request << endl;
    return(last_request);
} // load_cal_factors

//############################################################
//  select_cal_signal.
//############################################################
int32 eVt_wtdts::select_cal_signal(const TMU_cal_signal_control cal_signal) {
    if (C3GInstalled)
        return(TMU_valid_request);
    if (!obj_valid)
        return(TMU_object_not_valid);
    if (wtdts_gpib_debug) cout << "[select_cal_signal]: entering. LRWNVN : " << last_request << endl;
    last_request = TMU_valid_request;
    if (wtdts_model_number == 2070 && (wtdts_rev_number >= 4 || wtdts_rev_number == 3 && wtdts_dash_number >= 6) || wtdts_model_number == 2075) {
        if (cal_signal == TMU_cal_signal_1M)
             wtdts_ptr->talk(":CAL:SIG 1M");     // Turn on 1MHz square wave.
        else if (cal_signal == TMU_cal_signal_200M)
             wtdts_ptr->talk (":CAL:SIG 200M");   // Turn on 200MHz sinwave.
        else wtdts_ptr->talk (":CAL:SIG OFF");    // Turn off calibration signal.
    }
    check_meter_status();
    if (wtdts_gpib_debug) cout << "[select_cal_signal]: leaving. LRWNVN : " << last_request << endl;
    return(last_request);
} // select_cal_signal.

//############################################################
//  SetDirectPath
//############################################################
void eVt_wtdts::SetDirectPath(void) {
   SelectMuxPath(eVt_acmux::CH1_DIRECT);
   SelectMuxPath(eVt_acmux::CH2_DIRECT);
   ch1_direct = 1;
   ch2_direct = 1;
   return;
} // SetDirectPath

//############################################################
//  SetPinMuxPath
//############################################################
void eVt_wtdts::SetPinMuxPath(void) {
    SelectMuxPath(eVt_acmux::CH1_MUX);
    SelectMuxPath(eVt_acmux::CH2_MUX);
    ch1_direct = 0;
    ch2_direct = 0;
    return;
} // SetPinMuxPath

//############################################################
//  SetArm1Path
//############################################################
int32 eVt_wtdts::SetArm1Path(TMU_arm_source mode) {
    C3GExtArmUpdateNeeded = TRUE;
    arm1_direct = 0;
    last_request = TMU_valid_request;
    switch (mode) {
        case TMU_direct_arm: SelectMuxPath(eVt_acmux::ARM1_DIRECT); arm1_direct = 1; break;
        case TMU_channel_2 : SelectMuxPath(eVt_acmux::ARM1_CHAN2); break;
        case TMU_off       : SelectMuxPath(eVt_acmux::ARM1_OFF); break;
        case TMU_sync_1    : SelectMuxPath(eVt_acmux::ARM1_SYNC1); break;
        case TMU_sync_2    : last_request = TMU_invalid_scope_sync_2; break;
        default            : last_request = TMU_invalid_arm_source; break;
    }
    return(last_request);
} // SetArm1Path

//############################################################
//  SetArm2Path
//############################################################
int32 eVt_wtdts::SetArm2Path(TMU_arm_source mode) {
    arm2_direct = 0;
    if (C3GInstalled && mode != TMU_off)
        return(TMU_invalid_C3G_function);
    last_request  = TMU_valid_request;
    switch (mode) {
        case TMU_direct_arm : SelectMuxPath(eVt_acmux::ARM2_DIRECT); arm2_direct = 1; break;
        case TMU_channel_2  : SelectMuxPath(eVt_acmux::ARM2_CHAN2); break;
        case TMU_off        : SelectMuxPath(eVt_acmux::ARM2_OFF); break;
        case TMU_sync_1     : SelectMuxPath(eVt_acmux::ARM2_SYNC1); break;
        case TMU_sync_2     : last_request = TMU_invalid_scope_sync_2; return(last_request);
        default             : last_request = TMU_invalid_arm_source; return(last_request);
    }
    return(last_request);
} // SetArm2Path

//############################################################
//  SelectMuxPath
//############################################################
boolean eVt_wtdts::SelectMuxPath( eVt_acmux::eVt_acmux_connect conn) {
boolean newPath = FALSE;
    if (EVt_CONNECTED_TO_TESTER && acmux_object_active)
        newPath = acmux_ptr->connect(conn, TRUE);
    return(newPath);
} // SelectMuxPath

//############################################################
//  SelectDigitalPin
//############################################################
int32 eVt_wtdts::SelectDigitalPin(TMU_channel_select chan, evc_Pgid selPin, const int site_num, boolean driver_on) {
//---- Select the specified digital pin for the acmux channel specified
boolean wtdts_select_DP_debug = FALSE;
    if (TR_DEBUG(GPIB_COMMAND, BIT_17, 0)) wtdts_select_DP_debug = TRUE;
    if (!selPin.Valid()) {
        last_request = TMU_invalid_mux_path_pin;
        return(last_request);
    }
int32 pin = selPin.GetTCNum(site_num);
    last_request = TMU_valid_request;
    switch (chan) {
        case TMU_select_ch1:
            ch1_tc = pin;
            last_ch1_mux_pin = ch1_tc;
            stored_ch1_driver_on_cal = driver_on;
            ch1_direct = 0;
            if (wtdts_select_DP_debug) fprintf(get_execfp(IO_DD),"[SelectDigitalPin]: ch1 mux pin selected is : %d\n",ch1_tc);
	    if (C3GInstalled)
	       break;
#if 0 || 0
            if (EVt_CONNECTED_TO_TESTER) {
//---- Use All-Pin-Write to turn off previously selected channel:
                WTDTS_LoadReg(FALSE, BIALL , ~0,          9, TR_NO_FLOAT);
                WTDTS_LoadReg(FALSE, FAMODE, ~0, 0x00002000, TR_NO_FLOAT);
                WTDTS_LoadReg(FALSE, BIALL , ~0,          8, TR_NO_FLOAT);
int32           hmux_data = ((ch1_tc % 16) << 5) | 0x00003200;
//---- Add in LMUX if debug bit set:
                if (TR_DEBUG(GPIB_COMMAND, BIT_1, 0)) hmux_data |= (0x00000c10 | (ch1_tc % 16));
//---- Enables the new pin's hmux:
                WTDTS_LoadReg(FALSE, FAMODE, ~ch1_tc, hmux_data, TR_NO_FLOAT);
//---- Send register writes to Hardware:
                WTDTS_FlushBlockBuffer();
            }

#elif defined (VX4) || defined (VX6_TEMPNT)

            if (EVt_CONNECTED_TO_TESTER) {
	        // Turn off previously selected channels:
                WTDTS_LoadReg(FALSE, BIALL ,  ~0,    3, TR_NO_FLOAT);
                WTDTS_LoadReg(FALSE, PETMUCH, ~0, 0x20, TR_NO_FLOAT);
                WTDTS_LoadReg(FALSE, BIALL,   ~0,    2, TR_NO_FLOAT);
	        // Select even/odd channel's CMPHI:
                WTDTS_LoadReg(FALSE, PETMUCH, ~ch1_tc, ((ch1_tc & 0x1) << 3) | 0x30, TR_NO_FLOAT);
		// Select CMPHI for the PECVX:
                WTDTS_LoadReg(FALSE, PETMUX,  ~ch1_tc, ((ch1_tc & 0xe) << 3) | 0x80, TR_NO_FLOAT);
		// Select that PECVX on the TMBD2 board:
                WTDTS_LoadReg(FALSE, TMCTMUHI, ~0, EVe_CTMU::TMBD2_LUT[((ch1_tc & 0x3f0) >> 4)], TR_NO_FLOAT);
                if (evC_TesterType == EVX_VX5)
		{
		    // Enable and reset the delay line on the path, BL4:
                    WTDTS_LoadReg(FALSE, PESSCTL, ~ch1_tc, 0xF0, TR_NO_FLOAT);
                    WTDTS_LoadReg(FALSE, PESSHCA, ~ch1_tc, 0,    TR_NO_FLOAT);
                    WTDTS_LoadReg(FALSE, PESSHFA, ~ch1_tc, 0,    TR_NO_FLOAT);
		}
//---- Send register writes to Hardware:
                WTDTS_FlushBlockBuffer();
            }
#endif
            break;
        case TMU_select_ch2:
            ch2_tc = pin;
            last_ch2_mux_pin = ch2_tc;
            stored_ch2_driver_on_cal = driver_on;
            ch2_direct = 0;
            if (wtdts_select_DP_debug) fprintf(get_execfp(IO_DD),"[SelectDigitalPin]: ch2 mux pin selected is : %d\n",ch2_tc);
	    if (C3GInstalled)
	       break;
#if 0 || 0
            if (EVt_CONNECTED_TO_TESTER) {
//---- Use All-Pin-Write to turn off previously selected channel:
                WTDTS_LoadReg(FALSE, BIALL , ~0,          9, TR_NO_FLOAT);
                WTDTS_LoadReg(FALSE, FAMODE, ~0, 0x00000800, TR_NO_FLOAT);
                WTDTS_LoadReg(FALSE, BIALL , ~0,          8, TR_NO_FLOAT);
int32           lmux_data = (ch2_tc % 16) | 0x00000c10;
//---- Enables the new pin's lmux:
                WTDTS_LoadReg(FALSE, FAMODE, ~ch2_tc, lmux_data, TR_NO_FLOAT);
//---- Send register writes to Hardware:
                WTDTS_FlushBlockBuffer();
            }

#elif defined (VX4) || defined (VX6_TEMPNT)

            if (EVt_CONNECTED_TO_TESTER) {
	        // Turn off previously selected channels:
                WTDTS_LoadReg(FALSE, BIALL ,  ~0,   3, TR_NO_FLOAT);
                WTDTS_LoadReg(FALSE, PETMUCH, ~0, 0x4, TR_NO_FLOAT);
                WTDTS_LoadReg(FALSE, BIALL,   ~0,   2, TR_NO_FLOAT);
	        // Select even/odd channel's CMPLO:
                WTDTS_LoadReg(FALSE, PETMUCH, ~ch2_tc, (ch2_tc & 0x1) | 0x6, TR_NO_FLOAT);
		// Select CMPLO for the PECVX:
                WTDTS_LoadReg(FALSE, PETMUX,  ~ch2_tc, ((ch2_tc & 0xe) >> 1) | 0x8, TR_NO_FLOAT);
		// Select that PECVX on the TMBD2 board:
                WTDTS_LoadReg(FALSE, TMCTMULO, ~0, EVe_CTMU::TMBD2_LUT[((ch2_tc & 0x3f0) >> 4)], TR_NO_FLOAT);
                if (evC_TesterType == EVX_VX5)
		{
		    // Enable and reset the delay line on the path, BL4:
                    WTDTS_LoadReg(FALSE, PESSCTL, ~ch2_tc, 0xF0, TR_NO_FLOAT);
                    WTDTS_LoadReg(FALSE, PESSLCA, ~ch2_tc, 0,    TR_NO_FLOAT);
                    WTDTS_LoadReg(FALSE, PESSLFA, ~ch2_tc, 0,    TR_NO_FLOAT);
		}
//---- Send register writes to Hardware:
                WTDTS_FlushBlockBuffer();
            }
#endif
            break;
        default:  last_request = TMU_invalid_channel; break;
    }
    return(last_request);
} // SelectDigitalPin

//############################################################
//  select_sources.
//############################################################
int32 eVt_wtdts::select_sources(const TMU_channel_source  ch1,
                                const evc_Pgid&           ch1_pin,
                                const TMU_channel_source  ch2,
                                const evc_Pgid&           ch2_pin,
                                const TMU_arm_source      arm1,
                                const TMU_arm_source      arm2,
                                const boolean             ch1_driver_on_cal,
                                const boolean             ch2_driver_on_cal,
                                const int                 site_number) {
boolean must_restart = FALSE;
    if (!EVt_CONNECTED_TO_TESTER && !C3GInstalled)
        return(TMU_valid_request);
boolean wtdts_select_sources_debug = FALSE;
    if (TR_DEBUG(GPIB_COMMAND, BIT_17, 0)) wtdts_select_sources_debug = TRUE;
    if (wtdts_select_sources_debug) fprintf(get_execfp(IO_DD),"[select_sources]: entering. LRWNVN : %d\n", last_request);
    if (!obj_valid)
        return(TMU_object_not_valid);
    last_request = TMU_valid_request;
    if (acmux_object_active)
        acmux_ptr->context();
    if (ch1 == TMU_direct_ch_path && ch2 == TMU_pin_card_mux || ch2 == TMU_direct_ch_path && ch1 == TMU_pin_card_mux)
        return(TMU_invalid_path_mix);
    stored_ch1_driver_on_cal = ch1_driver_on_cal;
    stored_ch2_driver_on_cal = ch2_driver_on_cal;
    if (wtdts_select_sources_debug) {
        fprintf(get_execfp(IO_DD),"[select_sources]: Stored_ch1_driver_on_cal: %s , %s\n", stored_ch1_driver_on_cal ? "TRUE" : "FALSE", ch1_driver_on_cal ? "TRUE" : "FALSE");
        fprintf(get_execfp(IO_DD),"[select_sources]: Stored_ch2_driver_on_cal: %s , %s\n", stored_ch2_driver_on_cal ? "TRUE" : "FALSE", ch2_driver_on_cal ? "TRUE" : "FALSE");
    }
//---- SETUP CHANNEL 1 ON TMU:
    if (ch1 != TR_NO_INT)
        switch (ch1) {
            case TMU_direct_ch_path:
                SelectMuxPath(eVt_acmux::CH1_DIRECT);
                ch1_direct = 1;
                ch1_tc = 512;    // This is the calfactor location for direct path.
                break;
            case TMU_pin_card_mux:
                SelectMuxPath(eVt_acmux::CH1_MUX);
                if (SelectDigitalPin(TMU_select_ch1, ch1_pin, site_number))
                    return(last_request);    //  bail out on failure
                break;
            default:
                last_request = TMU_invalid_mux_path_pin;
                return(last_request);
        }
//---- SETUP CHANNEL 2 ON TMU:
    if (ch2 != TR_NO_INT)
        switch (ch2) {
            case TMU_direct_ch_path:
                SelectMuxPath(eVt_acmux::CH2_DIRECT);
                ch2_direct = 1;
                ch2_tc = 512;    // This is the calfactor location for direct path.
                break;
            case TMU_pin_card_mux:
                SelectMuxPath(eVt_acmux::CH2_MUX);
                if (SelectDigitalPin(TMU_select_ch2, ch2_pin, site_number))
                    return(last_request);    //  bail out on failure
                break;
            default:
                last_request = TMU_invalid_mux_path_pin;
                return(last_request);
        }
//---- SETUP ARM 1 ON TMU:
    if (arm1 != TR_NO_INT)
        SetArm1Path (arm1);
//---- SETUP ARM 2 ON TMU:
    if (arm2 != TR_NO_INT)
        SetArm2Path (arm2);
    if (!C3GInstalled)	
    {
        while (acmux_ptr->busy())
            TimeDelay(0.001);
    }	    
    if (wtdts_select_sources_debug) fprintf(get_execfp(IO_DD),"[select_sources]: exiting. LRWNVN : %d\n",last_request);
    return(last_request);
} // select_sources.

//############################################################
//  direct_threshold_voltages
//############################################################
int32 eVt_wtdts::direct_threshold_voltages(const float start_vref,
                                           const float stop_vref,
                                           const float arm1_vref,
                                           const float arm2_vref) {
    if (wtdts_gpib_debug) cout << "[direct_threshold_voltages]: entering. LRWNVN : " << last_request << endl;
    last_request = TMU_valid_request;
    if (start_vref != TR_NO_FLOAT) {
        if (start_vref > TMU_max_threshold_voltage || start_vref < TMU_min_threshold_voltage) {
            last_request = TMU_voltage_out_of_range;
            return(last_request);
        }
        else start_direct_vref = start_vref / TMU_direct_attenuation_ratio;  // Compensate for attenuators.
    }
    if (stop_vref != TR_NO_FLOAT) {
        if (stop_vref > TMU_max_threshold_voltage || stop_vref < TMU_min_threshold_voltage) {
            last_request = TMU_voltage_out_of_range;
            return(last_request);
        }
        else stop_direct_vref = stop_vref / TMU_direct_attenuation_ratio;  // Compensate for attenuators.
    }
    if (arm1_vref != TR_NO_FLOAT) {
        if (arm1_vref > TMU_max_threshold_voltage || arm1_vref < TMU_min_threshold_voltage) {
            last_request = TMU_voltage_out_of_range;
            return(last_request);
        }
        else arm1_direct_vref = arm1_vref / TMU_direct_attenuation_ratio;  // Compensate for attenuators.
	C3GExtArmUpdateNeeded = TRUE;
    }
    if (arm2_vref != TR_NO_FLOAT) {
        if (arm2_vref > TMU_max_threshold_voltage || arm2_vref < TMU_min_threshold_voltage) {
            last_request = TMU_voltage_out_of_range;
            return(last_request);
        }
        else arm2_direct_vref = arm2_vref / TMU_direct_attenuation_ratio;  // Compensate for attenuators.
    }
    if (wtdts_gpib_debug) cout << "[direct_threshold_voltages]: exiting. LRWNVN : " << last_request << endl;
    return(last_request);
} // direct_threshold_voltages
//############################################################
//  GetFunctionParams
//        The DTS allows an unique set of paramters for each of the 13 functions it performs. The DTSParamStruct
//        array specifies the latest values sent to the DTS if the initialized bit is set TRUE. This routine is
//        used to retrieve values from the struct for the given function.
//############################################################
int32 eVt_wtdts::GetFunctionParams(TMU_meas_type func, DTSParamStruct* pFS) {
    last_request = TMU_valid_request;
    if (func >= TMU_high_pulse && func < TMU_Eye) { // only first 13 functions are valid for DTS
DTSParamStruct* pPS = &testParams[func];  // select struct related to this function
        *pFS = *pPS;    // fill in the passed struct
        if (TR_DEBUG(GPIB_COMMAND, BIT_14, 0)) {
            fprintf(stdout, "\n  Get Params :\tFunction %d\t\tInitialize %d\t\tnewParams %d\n", func, pPS->initialized, pPS->newParam );
            fprintf(stdout, "  \t\tchannel %d\t\ttrig src %d\t\tarm seq %d\n", pPS->channel, pPS->armTrgSrc, pPS->armEnaSeq );
            fprintf(stdout, "  \t\tstrt in %d\t\tstop inp %d\t\tstrt slope %d\n", pPS->armStartInp, pPS->armStopInp, pPS->arm1InpSlope );
            fprintf(stdout, "  \t\tstop slope %d\t\tstrt vref %g\t\tstop vref %g\n", pPS->arm2InpSlope, pPS->startChanVref, pPS->stopChanVref );
            fprintf(stdout, "  \t\tstrt count %d\t\tstop count %d\t\tpercent %d\n", pPS->armStartCount, pPS->armStopCount, pPS->chanPercent );
            fprintf(stdout, "  \t\tarm1 ref %g\t\tarm2 ref %g\t\tsamples %d\n", pPS->arm1InpVref, pPS->arm2InpVref, pPS->sampleSize );
            fprintf(stdout, "  \t\tvstrb strt %g\t\tvstrb stop %g\n\n", pPS->vstrobeStart, pPS->vstrobeStop );
        }
    }
    else last_request = TMU_invalid_meas_type;
    return(last_request);
} // GetFunctionParams

//############################################################
//  GetDTSSetup
//        The DTS allows an unique set of parameters for each of the 10 functions it performs.
//        TThis routine is used to retrieve values from the DTS for the current function.
//############################################################
void eVt_wtdts::GetDTSSetup(void) {
    if (EVt_CONNECTED_TO_TESTER && !C3GInstalled) {
char    outBuff[512] = "";
int     max_data_len = sizeof(outBuff);
        fprintf(stdout, "\n");
        wtdts_ptr->talk("*IDN?");  // what wavecrest box / firmware ?
        WaitForStatusBit(0x10);
        wtdts_ptr->listen(outBuff, data_len, max_data_len);
        fprintf(stdout, "  Identification   : %12s\n", outBuff);
        wtdts_ptr->talk(":ACQ:FUNC?");  // what function ?
        WaitForStatusBit(0x10);
        wtdts_ptr->listen(outBuff, data_len, max_data_len);
        fprintf(stdout, "  Function         : %12s\n", outBuff);
        wtdts_ptr->talk(":SYST:CHAN?");  // what channel ?
        WaitForStatusBit(0x10);
        wtdts_ptr->listen(outBuff, data_len, max_data_len);
        fprintf(stdout, "  Channel          : %12s\n", outBuff);
        wtdts_ptr->talk(":CHANNELSTART:COUNT?");  // what start channel count ?
        WaitForStatusBit(0x10);
        wtdts_ptr->listen(outBuff, data_len, max_data_len);
        fprintf(stdout, "  Start Count      : %12s\n", outBuff);
        wtdts_ptr->talk(":CHANNELSTOP:COUNT?");  // what stop channel count ?
        WaitForStatusBit(0x10);
        wtdts_ptr->listen(outBuff, data_len, max_data_len);
        fprintf(stdout, "  Stop Count       : %12s\n", outBuff);
        wtdts_ptr->talk(":CHANNELSTART:LEVEL?");  // what start channel level ?
        WaitForStatusBit(0x10);
        wtdts_ptr->listen(outBuff, data_len, max_data_len);
        fprintf(stdout, "  Start Level      : %13s\n", outBuff);
        wtdts_ptr->talk(":CHANNELSTOP:LEVEL?");  // what stop channel level ?
        WaitForStatusBit(0x10);
        wtdts_ptr->listen(outBuff, data_len, max_data_len);
        fprintf(stdout, "  Stop Level       : %13s\n", outBuff);
        wtdts_ptr->talk(":TRIG:SOUR?");  // what trigger source ?
        WaitForStatusBit(0x10);
        wtdts_ptr->listen(outBuff, data_len, max_data_len);
        fprintf(stdout, "  Trigger Source   : %12s\n", outBuff);
        wtdts_ptr->talk(":TRIG:SEQ?");  // what trigger sequence ?
        WaitForStatusBit(0x10);
        wtdts_ptr->listen(outBuff, data_len, max_data_len);
        fprintf(stdout, "  Trigger Sequence : %12s\n", outBuff);
        wtdts_ptr->talk(":TRIG:LEVELARM1?");  // what arming level ?
        WaitForStatusBit(0x10);
        wtdts_ptr->listen(outBuff, data_len, max_data_len);
        fprintf(stdout, "  Trigger Level    : %13s\n", outBuff);
        wtdts_ptr->talk(":TRIG:SLOPEARM1?");  // what arming slope ?
        WaitForStatusBit(0x10);
        wtdts_ptr->listen(outBuff, data_len, max_data_len);
        fprintf(stdout, "  Trigger Slope    : %12s\n", outBuff);
        wtdts_ptr->talk(":TRIG:MAXARM1?");  // what maximum arming level
        WaitForStatusBit(0x10);
        wtdts_ptr->listen(outBuff, data_len, max_data_len);
        fprintf(stdout, "  Max Arm Level    : %13s\n", outBuff);
        wtdts_ptr->talk(":TRIG:MINARM1?");  // what minimum arming level
        WaitForStatusBit(0x10);
        wtdts_ptr->listen(outBuff, data_len, max_data_len);
        fprintf(stdout, "  Min Arm Level    : %13s\n", outBuff);
        wtdts_ptr->talk(":DISP:LEVEL?");  // start and stop percentage levels ?
        WaitForStatusBit(0x10);
        wtdts_ptr->listen(outBuff, data_len, max_data_len);
        fprintf(stdout, "  Percent Levels   : %12s\n", outBuff);
        wtdts_ptr->talk(":ACQ:COUNT?");  // how many samples wanted ?
        WaitForStatusBit(0x10);
        wtdts_ptr->listen(outBuff, data_len, max_data_len);
        fprintf(stdout, "  Sample Size      : %12s\n", outBuff);
        wtdts_ptr->talk(":ACQ:COMPLETE?");  // how many samples completed ?
        WaitForStatusBit(0x10);
        wtdts_ptr->listen(outBuff, data_len, max_data_len);
        fprintf(stdout, " Completed Samples : %12s\n", outBuff );
        fprintf(stdout, "\n");
    }
} // GetDTSSetup
//############################################################
//  WaitForStatusBit
//############################################################
boolean eVt_wtdts::WaitForStatusBit(char status, int32 timeout) {
    timeout_counter = 0;
    if (EVt_CONNECTED_TO_TESTER)
        do {
            wtdts_ptr->serial_poll(sp_status);
        } while (!( sp_status & status) && timeout_counter++ <= timeout);  // Wait for status .
    return(timeout_counter > timeout) ? FALSE : TRUE;
} //  WaitForStatusBit

//############################################################
//  ClearDTS
//############################################################
void eVt_wtdts::ClearDTS(int32 timeout) {
int counter = 0;
    if (EVt_CONNECTED_TO_TESTER) {
        wtdts_ptr->talk("*CLS"); // clear registers
        do {
            wtdts_ptr->serial_poll(sp_status);
        } while (sp_status != 0x00 && counter++ <= timeout);  // Wait for clear.
    }
} // ClearDTS
//############################################################//
//  SetFunctionParams
//        The DTS allows an unique set of paramters for each of the 13 functions it performs. The DTSParamStruct
//        array specifies the latest values sent to the DTS if the initialized bit is set TRUE. This routine is
//        used to update values in the struct and in the DTS for the given function.
//    !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
//    CAUTION:
//        In the if statements used below, the use of = instead of == is deliberate. This will cause an
//        initialization of the variable if the user has not provided one and if the structure is not yet
//        initialized.
//############################################################
int32 eVt_wtdts::SetFunctionParams(TMU_meas_type func, DTSParamStruct paramVals) {
    last_request = TMU_valid_request;
    if (func < TMU_high_pulse || func >= TMU_Eye) { // only first 13 functions are valid for DTS
        last_request = TMU_invalid_meas_type;
        return(last_request);
    }
DTSParamStruct* pPS = &testParams[func];  // select struct related to this function
char armingBuff[100], macroBuff[100];
    bzero(armingBuff, sizeof(armingBuff));
    bzero(macroBuff, sizeof(macroBuff));
    bzero(outputBuff, sizeof(outputBuff));
static int32 currSampleSize = -1;
#define NON_SELECTIVE_UPDATE
#ifndef NON_SELECTIVE_UPDATE
boolean newMacro = FALSE;
boolean newArm = FALSE;
#else
boolean newMacro = TRUE;
boolean newArm = TRUE;
#endif
    if (EVt_CONNECTED_TO_TESTER && !C3GInstalled)
        ClearDTS();
//----  User doesn't get to set reference voltage here.  If in direct mode, use direct voltages else the pinmux settings
    paramVals.startChanVref = ch1_direct  ? start_direct_vref : start_pinmux_vref;
    paramVals.stopChanVref  = ch2_direct  ? stop_direct_vref  : stop_pinmux_vref;
    paramVals.arm1InpVref   = arm1_direct ? arm1_direct_vref  : arm1_pinmux_vref;
    paramVals.arm2InpVref   = arm2_direct ? arm2_direct_vref  : arm2_pinmux_vref;
    paramVals.vstrobeStart  = v_start_strobe;
    paramVals.vstrobeStop   = v_stop_strobe;
//---- Set up the function macro, always sent to make sure correct function has been selected in the DTS
    strcpy(macroBuff, ":SYST:MAC/");     // function macro.
    if (func == (TMU_meas_type)TR_NO_INT)  // if not specified, use the one currently specified
        func = currFunc;
    currFunc = func;
    switch (func) {
        case TMU_high_pulse: strcat(macroBuff, "PW+");  break;
        case TMU_low_pulse : strcat(macroBuff, "PW-");  break;
        case TMU_rise_time : strcat(macroBuff, "TT+");  break;
        case TMU_fall_time : strcat(macroBuff, "TT-");  break;
        case TMU_period    : strcat(macroBuff, "PER");   break;
        case TMU_frequency : strcat(macroBuff, "FREQ");  break;
        case TMU_TPDrr     : strcat(macroBuff, "TPD++"); break;
        case TMU_TPDrf     : strcat(macroBuff, "TPD+-"); break;
        case TMU_TPDfr     : strcat(macroBuff, "TPD-+"); break;
        case TMU_TPDff     : strcat(macroBuff, "TPD--"); break;
        case TMU_Vdc       : strcpy(macroBuff, ":SYST:DCCHAN"); break;
        case TMU_Vstrobe   : strcpy(macroBuff, ":SYST:STROCHAN"); break;
        case TMU_Vwindow   : strcpy(macroBuff, ":SYST:STROCHAN"); break;
        default            : last_request = TMU_invalid_meas_type; return(last_request);
    }
    if (func < TMU_Vdc)
        strcat(macroBuff, "/");
    if (paramVals.channel != (TMU_channel_select)TR_NO_INT && paramVals.channel != pPS->channel
     || !pPS->initialized && ((paramVals.channel = pPS->channel) || 1)) {
        switch (paramVals.channel) {  // select a channel
            case TMU_select_ch1 : strcat(macroBuff, "1");    break;
            case TMU_select_ch2 : strcat(macroBuff, "2");    break;
            case TMU_select_both: strcat(macroBuff, "BOTH"); break;
            default: pPS->channel = initVals.channel;    // restore default value
                     last_request = TMU_invalid_channel;
                     return(last_request);
        }
        pPS->channel = paramVals.channel;
        newMacro = TRUE;
    }
char numBuff[100];
    if (func == TMU_Vstrobe || func == TMU_Vwindow)
        strcat(macroBuff, ";:SYST:STROARMARM1FAL");
    if (func == TMU_Vstrobe) {
        if (paramVals.vstrobeStart != TR_NO_FLOAT && paramVals.vstrobeStart != pPS->vstrobeStart
         || !pPS->initialized && ((paramVals.vstrobeStart = pPS->vstrobeStart) || 1)) {
            if (paramVals.vstrobeStart >= TMU_min_strobe_delay && paramVals.vstrobeStart <= TMU_max_strobe_delay) {
                sprintf(numBuff, ";:SYST:STRODEL%d", int((paramVals.vstrobeStart + 0.5e-12) * 1E12));
                strcat(macroBuff, numBuff);
                pPS->vstrobeStart = paramVals.vstrobeStart;
            }
            else {
                last_request = TMU_invalid_strobe_delay;
                return(last_request);
            }
            newMacro = TRUE;
        }
        newArm = FALSE;
    } // End of if (func == TMU_Vstrobe)...
    if (func == TMU_Vwindow) {
        strcat(macroBuff, ";:SYST:WIND/");
        if (paramVals.vstrobeStart != TR_NO_FLOAT && paramVals.vstrobeStart != pPS->vstrobeStart
         || !pPS->initialized && ((paramVals.vstrobeStart = pPS->vstrobeStart) || 1)) {
            if (paramVals.vstrobeStart >= TMU_min_strobe_delay && paramVals.vstrobeStart <= TMU_max_strobe_delay) {
                sprintf(numBuff, "%d", int((paramVals.vstrobeStart + 0.5e-12) * 1E12));
                strcat(macroBuff, numBuff);
                pPS->vstrobeStart = paramVals.vstrobeStart;
            }
            else {
                last_request = TMU_invalid_strobe_delay;
                return(last_request);
            }
            newMacro = TRUE;
        }
        strcat(macroBuff, "/");
        if (paramVals.vstrobeStop != TR_NO_FLOAT && paramVals.vstrobeStop != pPS->vstrobeStop
         || !pPS->initialized && ((paramVals.vstrobeStop = pPS->vstrobeStop) || 1)) {
            if (paramVals.vstrobeStop >= TMU_min_strobe_delay && paramVals.vstrobeStop <= TMU_max_strobe_delay) {
                sprintf(numBuff, "%d", int((paramVals.vstrobeStop + 0.5e-12) * 1E12));
                strcat(macroBuff, numBuff);
                pPS->vstrobeStop = paramVals.vstrobeStop;
            }
            else {
                last_request = TMU_invalid_strobe_delay;
                return(last_request);
            }
            newMacro = TRUE;
        }
        strcat(macroBuff, "/");
        if (paramVals.sampleSize != TR_NO_INT && paramVals.sampleSize != pPS->sampleSize
         || !pPS->initialized && ((paramVals.sampleSize = pPS->sampleSize) || 1)) {
            if (paramVals.sampleSize >= TMU_min_sample_size && paramVals.sampleSize <= TMU_max_sample_size) {
                sprintf(numBuff, "#%d", paramVals.sampleSize);
                strcat(macroBuff, numBuff);
                pPS->sampleSize = paramVals.sampleSize;
            }
            else {
                last_request = TMU_invalid_strobe_samples;
                return(last_request);
            }
            newMacro = TRUE;
        }
        newArm = FALSE;
    } // End of if (func == TMU_Vwindow)...
    if (func < TMU_Vdc) { // Not a voltage measurement.
        strcat(macroBuff, "/");
        if (paramVals.armTrgSrc != (TMU_trigger_source)TR_NO_INT && paramVals.armTrgSrc != pPS->armTrgSrc
         || !pPS->initialized && paramVals.armTrgSrc == pPS->armTrgSrc) {
            switch (paramVals.armTrgSrc) {  // select the trigger source
                case TMU_external_source: strcat(macroBuff, "EXT"); break;
                case TMU_internal_source: strcat(macroBuff, "AUT"); break;
                default: last_request = TMU_invalid_trigger_source; return(last_request);
            }
            pPS->armTrgSrc = paramVals.armTrgSrc;
            newMacro = TRUE;
        }
        strcat(macroBuff, "/");
        if (paramVals.armEnaSeq != (TMU_arm_sequence)TR_NO_INT && paramVals.armEnaSeq != pPS->armEnaSeq
         || !pPS->initialized && ((paramVals.armEnaSeq = pPS->armEnaSeq) || 1)) {
            switch (paramVals.armEnaSeq) {  // select the arming enable sequence
                case TMU_start     : strcat(macroBuff, "START");      break;
                case TMU_stop      : strcat(macroBuff, "STOP");       break;
                case TMU_startfirst: strcat(macroBuff, "STARTFIRST"); break;      // <= 250 MHz only
                default: last_request = TMU_invalid_trigger_seq; return(last_request);
            }
            pPS->armEnaSeq = paramVals.armEnaSeq;
            newMacro = TRUE;
        }
        strcat(macroBuff, "/");
        if (paramVals.chanPercent != TR_NO_INT && paramVals.chanPercent != pPS->chanPercent
         || !pPS->initialized && ((paramVals.chanPercent = pPS->chanPercent) || 1)) {
            if (paramVals.chanPercent >= TMU_min_level_percent && paramVals.chanPercent <= TMU_max_level_percent) {
                sprintf(numBuff, "%d %d", paramVals.chanPercent, 100 - paramVals.chanPercent);
                strcat(macroBuff, numBuff);
                pPS->chanPercent = paramVals.chanPercent;
            }
            else {
                last_request = TMU_invalid_level_percent;
                return(last_request);
            }
            newMacro = TRUE;
        }
        strcat(macroBuff, "/");
        if (paramVals.startChanVref != TR_NO_FLOAT && paramVals.startChanVref != pPS->startChanVref
         || !pPS->initialized && ((paramVals.startChanVref = pPS->startChanVref) || 1)) {
            sprintf(numBuff, "%.3f", paramVals.startChanVref);
            strcat(macroBuff, numBuff);
            pPS->startChanVref = paramVals.startChanVref;
            newMacro = TRUE;
        }
        strcat(macroBuff, "/");
        if (paramVals.stopChanVref != TR_NO_FLOAT && paramVals.stopChanVref != pPS->stopChanVref
         || !pPS->initialized && ((paramVals.stopChanVref = pPS->stopChanVref) || 1)) {
            sprintf(numBuff, "%.3f", paramVals.stopChanVref);
            strcat(macroBuff, numBuff);
            pPS->stopChanVref = paramVals.stopChanVref;
            newMacro = TRUE;
        }
        else strcat(macroBuff, "/");
        strcpy(armingBuff, ";:SYST:ARM/"); // Arm macro.
        strcat(armingBuff, "/");           // omit trigger source
        strcat(armingBuff, "/");           // omit enable sequence
        if (paramVals.armStartInp != (TMU_arm_input)TR_NO_INT && paramVals.armStartInp != pPS->armStartInp
         || !pPS->initialized && ((paramVals.armStartInp = pPS->armStartInp) || 1)) {
            switch (paramVals.armStartInp) { // select the start arming input
                case TMU_arm1: strcat(armingBuff, "ARM1"); break;
                case TMU_arm2: strcat(armingBuff, "ARM2"); break;
                default: last_request = TMU_invalid_trigger_input;
                         return(last_request);
            }
            newArm = TRUE;
            pPS->armStartInp = paramVals.armStartInp;
        }
        strcat(armingBuff, "/");
        if (paramVals.armStopInp != (TMU_arm_input)TR_NO_INT && paramVals.armStopInp != pPS->armStopInp
         || !pPS->initialized && ((paramVals.armStopInp = pPS->armStopInp) || 1)) {
            switch (paramVals.armStopInp) {  // select the stop arming input
                case TMU_arm1: strcat(armingBuff, "ARM1"); break;
                case TMU_arm2: strcat(armingBuff, "ARM2"); break;
                default: last_request = TMU_invalid_trigger_input;
                         return(last_request);
            }
            newArm = TRUE;
            pPS->armStopInp = paramVals.armStopInp;
        }
        strcat(armingBuff, "/");
        if (paramVals.arm1InpVref != TR_NO_FLOAT && paramVals.arm1InpVref != pPS->arm1InpVref
         || !pPS->initialized && ((paramVals.arm1InpVref = pPS->arm1InpVref) || 1)) {
            sprintf(numBuff, "%.3f", paramVals.arm1InpVref);  // select arm1 reference level
            strcat(armingBuff, numBuff);
            newArm = TRUE;
            pPS->arm1InpVref = paramVals.arm1InpVref;
        }
        strcat(armingBuff, "/");
        if (paramVals.arm2InpVref != TR_NO_FLOAT && paramVals.arm2InpVref != pPS->arm2InpVref
         || !pPS->initialized && ((paramVals.arm2InpVref = pPS->arm2InpVref) || 1)) {
            sprintf(numBuff, "%.3f", paramVals.arm2InpVref);  // select arm2 reference level
            strcat(armingBuff, numBuff);
            newArm = TRUE;
            pPS->arm2InpVref = paramVals.arm2InpVref;
        }
        strcat(armingBuff, "/");
        if (paramVals.arm1InpSlope != (TMU_arm_slope)TR_NO_INT && paramVals.arm1InpSlope != pPS->arm1InpSlope
         || !pPS->initialized && ((paramVals.arm1InpSlope = pPS->arm1InpSlope) || 1)) {
            switch (paramVals.arm1InpSlope) {  // select arm1 slope
                case TMU_rise: strcat(armingBuff, "RIS"); break;
                case TMU_fall: strcat(armingBuff, "FAL"); break;
                default: last_request = TMU_invalid_trigger_slope;
                         return(last_request);
            }
            newArm = TRUE;
            pPS->arm1InpSlope = paramVals.arm1InpSlope;
        }
        strcat(armingBuff, "/");
        if (paramVals.arm2InpSlope != (TMU_arm_slope)TR_NO_INT && paramVals.arm2InpSlope != pPS->arm2InpSlope
         || !pPS->initialized && ((paramVals.arm2InpSlope = pPS->arm2InpSlope) || 1)) {
            switch (paramVals.arm2InpSlope) {  // select arm2 slope
                case TMU_rise: strcat(armingBuff, "RIS"); break;
                case TMU_fall: strcat(armingBuff, "FAL"); break;
                default: last_request = TMU_invalid_trigger_slope;
                         return(last_request);
            }
            newArm = TRUE;
            pPS->arm2InpSlope = paramVals.arm2InpSlope;
        }
        strcat(armingBuff, "/");
        if (paramVals.armStartCount != TR_NO_INT && paramVals.armStartCount != pPS->armStartCount
         || !pPS->initialized && ((paramVals.armStartCount = pPS->armStartCount) || 1)) {
            sprintf(numBuff, "%d", paramVals.armStartCount);  // select start arm on count
            strcat(armingBuff, numBuff);
            newArm = TRUE;
            pPS->armStartCount = paramVals.armStartCount;
        }
        strcat(armingBuff, "/");
        if (paramVals.armStopCount != TR_NO_INT && paramVals.armStopCount != pPS->armStopCount
         || !pPS->initialized && ((paramVals.armStopCount = pPS->armStopCount) || 1)) {
            sprintf(numBuff, "%d", paramVals.armStopCount);  // select stop arm on count
            strcat(armingBuff, numBuff);
            newArm = TRUE;
            pPS->armStopCount = paramVals.armStopCount;
        }
    } // End of if (func < TMU_Vdc...
    strcat(outputBuff, macroBuff);
    if (newArm) // only issue :SYST:ARM use if something changed
        strcat(outputBuff, armingBuff);
#ifndef NON_SELECTIVE_UPDATE
// sample size is per instrument, not per function
    if (paramVals.sampleSize != TR_NO_INT && paramVals.sampleSize != currSampleSize) {
#else
// sample size is per instrument, not per function ??????
    if (paramVals.sampleSize != TR_NO_INT) {
#endif
        currSampleSize = paramVals.sampleSize;
        stored_last_sample_size = paramVals.sampleSize;
char    sampBuff[40];
        sprintf(sampBuff, ";:ACQ:COUN%d", paramVals.sampleSize);
        strcat(outputBuff, sampBuff);
        newMacro = TRUE;
    }
    if (percentage_used != pPS->dispUserOn) {  // only issue if mode changed
        if (percentage_used) {
            strcat(outputBuff, ";:DISP:USEROFF");  // select percentage values.
            pPS->dispUserOn = TRUE;
        }
        else {
            strcat(outputBuff, ";:DISP:USERON");  // select user values.
            pPS->dispUserOn = FALSE;
        }
        newMacro = TRUE;
    }
    strcat(outputBuff, ";*OPC?");      // Wait for completion message.
    if (TR_DEBUG(GPIB_COMMAND, BIT_15, 0)) {
        fprintf(stdout, "\n  Set Params :\tFunction %d\t\tInitialize %d\t\tnewParams %d\n", currFunc, pPS->initialized, pPS->newParam );
        fprintf(stdout, "  \t\tchannel %d\t\ttrig src %d\t\tarm seq %d\n", pPS->channel, pPS->armTrgSrc, pPS->armEnaSeq );
        fprintf(stdout, "  \t\tstrt in %d\t\tstop inp %d\t\tstrt slope %d\n", pPS->armStartInp, pPS->armStopInp, pPS->arm1InpSlope );
        fprintf(stdout, "  \t\tstop slope %d\t\tstrt vref %g\t\tstop vref %g\n", pPS->arm2InpSlope, pPS->startChanVref, pPS->stopChanVref );
        fprintf(stdout, "  \t\tstrt count %d\t\tstop count %d\t\tpercent %d\n", pPS->armStartCount, pPS->armStopCount, pPS->chanPercent );
        fprintf(stdout, "  \t\tarm1 ref %g\t\tarm2 ref %g\t\tsample size %d\n", pPS->arm1InpVref, pPS->arm2InpVref, pPS->sampleSize );
        fprintf(stdout, "  \t\tvstrb strt %g\t\tvstrb stop %g\t\tuser state %d\n\n", pPS->vstrobeStart, pPS->vstrobeStop, pPS->dispUserOn );
        fprintf(stdout, "  --> '%s'\n", outputBuff);
    }
    if (newMacro || newArm) {
        if (EVt_CONNECTED_TO_TESTER && !C3GInstalled) { // only send if connected to a tester and there is a gpib bus
            wtdts_ptr->talk(outputBuff);
            if (!Wait_for_status_count(0X10, 1000))
                return(last_request);
char        replyBuff[80];
            wtdts_ptr->listen(replyBuff, data_len, 80);
            if (replyBuff[0] == '1') {
                last_request = TMU_valid_request;
#ifndef NON_SELECTIVE_UPDATE
                pPS->initialized = TRUE;
#endif
            }
            else { // Something failed to be set so declare all to be invalid
                last_request = TMU_init_error;
                pPS->initialized = FALSE;
            }
        }
        else pPS->initialized = TRUE;
    }
    if (TR_DEBUG(GPIB_COMMAND, BIT_12, 0)) GetDTSSetup();
    return(last_request);
} // SetFunctionParams

//############################################################
//  trigger_setup
//############################################################
int32 eVt_wtdts::trigger_setup(const TMU_meas_type       func,         // 1 of 13 DTS functions
                               const TMU_trigger_source  source,       // external or auto (internal)
                               const TMU_arm_sequence    sequence,     // start/stop/startfirst
                               const TMU_arm_input       start_input,  // arm1/arm2
                               const TMU_arm_input       stop_input,   // arm1/arm2
                               const TMU_arm_slope       arm1_slope,   // rise/fall
                               const TMU_arm_slope       arm2_slope,   // rise/fall
                               const int32               start_count,  // 1 to 131972
                               const int32               stop_count,   // 1 to 131972
                               const int32               sampleSize,
                               const TMU_channel_select  channel,      // TMU_select_ch1/TMU_select_ch2
                               const int32               level_percent) {
TMU_meas_type lfunc = func;
    last_request = TMU_valid_request;
    if (wtdts_gpib_debug) cout << "[trigger_setup]: entering. LRWNVN : " << last_request << endl;
    if (lfunc == (TMU_meas_type)TR_NO_INT || lfunc == TMU_Eye || lfunc == TMU_analysis)   // if not specified, or non-wdtds function
        lfunc = currFunc;
	
    if (C3GInstalled && (start_input == TMU_arm2 || stop_input == TMU_arm2))
        return TMU_invalid_C3G_arm;
        
// Update the parameters for the selected functions if needed.  Retrieve the current parameters first and modify them
DTSParamStruct funcVals;
    last_request = GetFunctionParams(lfunc, &funcVals);
    if (last_request == TMU_valid_request) {
        funcVals.armTrgSrc     = source;
        funcVals.armEnaSeq     = sequence;
        funcVals.armStartInp   = start_input;
        funcVals.armStopInp    = stop_input;
        funcVals.arm1InpSlope  = arm1_slope;
        funcVals.arm2InpSlope  = arm2_slope;
        funcVals.armStartCount = start_count;
        funcVals.armStopCount  = stop_count;
        funcVals.sampleSize    = sampleSize;
        funcVals.channel       = channel;
        funcVals.chanPercent   = level_percent;
        last_request = SetFunctionParams(lfunc, funcVals);
    }
    if (wtdts_gpib_debug) cout << "[trigger_setup]: exiting. LRWNVN : " << last_request << endl;
    return(last_request);
} // trigger_setup

//############################################################
//  data_analysis
//       The technique employed for the eye_width measurement is to perform
//       a pulse width measurement followed by a period measurement.  For each
//       of the two measurements, an array is returned with all points in the
//       measurement.  The array is indexed by the stop event.  For the pulse
//       width example, the user may specify the start count as 1, the low stop
//       count as 1, and the high stop count as 20.  This will return 20 measurements
//       of incrementing pulse width effectively finding actual placement of all
//       data '0' events.  The subsequent period measurement finds all data '1'
//       events.  The modulo of each measurement divided by the defined bit cell
//       period will produce a spread equal to te jitter.  This jitter value
//       subtracted from the bit cell yields the eye width.
//
//       This routine only returns the array of data.  The Test Method processes
//       the data for the resultant eye width and jitter value.
//############################################################
int32 eVt_wtdts::data_analysis(float*              data_array,
                               TMU_meas_type       meas_type,
                         const int32               start_count,
                         const int32               low_stop_count,
                         const int32               high_stop_count,
                         const TMU_channel_select  channel) {
    if (!EVt_CONNECTED_TO_TESTER && !C3GInstalled)
        return(TMU_valid_request);
    if (!obj_valid)
        return(TMU_object_not_valid);
    last_request = TMU_valid_request;
boolean wtdts_eye_debug = FALSE;
    if (TR_DEBUG(GPIB_COMMAND, BIT_20, 0)) wtdts_eye_debug = TRUE;
    if (wtdts_eye_debug) fprintf(get_execfp(IO_DD),"[data_analysis]: entering. LRWNVN : %d\n",last_request);
int32 returned_values_per_point = 3;
int32 data_points = high_stop_count - low_stop_count + 1;
int32 collect_points = data_points + 1;  // Collect an extra point so we can handle initial data state.
float* array = NULL;
    array = new float[collect_points * returned_values_per_point];
int output_buffer_size = 4 * collect_points * returned_values_per_point + 100;
char* output_buffer = NULL;
    output_buffer = new char[output_buffer_size];
int EdgeLoops = 0;
int LowStop[2], HighStop[2];
char Func[2][4];
boolean initial_state_1 = FALSE;
float ref_pt = 0;
    switch (meas_type) {
        case TMU_Eye :        EdgeLoops = 2;
                              LowStop[0] = low_stop_count;     LowStop[1]  = low_stop_count+1;
                              HighStop[0] = high_stop_count+1; HighStop[1] = high_stop_count+1;
                              strcpy(Func[0],"PW+");           strcpy(Func[1],"PER");
                              break;
        case TMU_high_pulse : EdgeLoops = 1;
                              LowStop[0]  = low_stop_count; HighStop[0] = high_stop_count;
                              strcpy(Func[0],"PW+");        break;
        case TMU_low_pulse :  EdgeLoops   = 1;
                              LowStop[0]  = low_stop_count; HighStop[0] = high_stop_count;
                              strcpy(Func[0],"PW-");        break;
        case  TMU_rise_time :
        case  TMU_fall_time :
        case  TMU_period    :
        case  TMU_frequency :
        case  TMU_TPDrr     :
        case  TMU_TPDrf     :
        case  TMU_TPDfr     :
        case  TMU_TPDff     :
        default : if (wtdts_eye_debug) fprintf(get_execfp(IO_DD),"[data_analysis]: Non-Supported meas_type: %d\n",meas_type);
                  last_request = TMU_invalid_eye_width_response;
                  EdgeLoops = 0;
    }
char Formatted_Command[100];
    for (int EdgeLoop = 0; EdgeLoop < EdgeLoops; EdgeLoop++) {
        if (last_request == TMU_valid_request) {
            if (!C3GInstalled)
	        ClearDTS();
            currFunc = (EdgeLoop == 1) ? TMU_period : TMU_high_pulse;
DTSParamStruct* pPS = &(testParams[currFunc]);    // select struct related to this function
            pPS->channel = (channel == TMU_select_ch1 ? TMU_select_ch1 : TMU_select_ch2);
            pPS->armStartCount = start_count;
            pPS->armStopCount = HighStop[EdgeLoop];
int32       wait_time = collect_points * 100 + 1000; // A stab at a valid wait time.
            if (!C3GInstalled)
	    {
                sprintf(Formatted_Command,":ACQ:ANALJITT/%3s/%d/%d/%d/%d", Func[EdgeLoop], (channel == TMU_select_ch1 ? 1 : 2), start_count, LowStop[EdgeLoop], HighStop[EdgeLoop]);
                eV_timer::delay(0.002);
                if (wtdts_eye_debug) fprintf(get_execfp(IO_DD),"[data_analysis]: Formatted String: '%s'\n",Formatted_Command);
                wtdts_ptr->talk(Formatted_Command);
// Ideally, the box would time-out if it did not see any transitions, making for a shorter
// time-out.  In this setup, the time-out must check for all points done.
double          timeNow = ev_GetTime();
double          endTime = timeNow + wait_time * 500e-6;
                do {
                    wtdts_ptr->serial_poll(sp_status);
                } while (!(sp_status & 0x10) && ev_GetTime() <= endTime);  // Wait for MAV or timeout
                if (wtdts_eye_debug) cout << "[get_results]: " << "Status " << hex << (int)sp_status << dec << "  Waited " << ev_GetTime() - timeNow << " secs. Max wait is " << wait_time * 500e-6 << endl;
                if (!(sp_status & 0x10)) {  // no MAV. Must be timeout.
                    if (wtdts_eye_debug) fprintf(get_execfp(IO_DD),"[data_analysis]: Time-Out in MAV Serial Poll.\n");
                    last_request = TMU_gpib_timeout;
                    break;
                }
                bzero(output_buffer, output_buffer_size);
                wtdts_ptr->listen(output_buffer, data_len, output_buffer_size, TRUE);
	    }   // !C3GInstalled
	    else
	    {
	        // Take the measurement with C3G.
		
		// Frankly, this driver is a big mess. It thinks that the DTS
		// memorizes all settings for each function. That doesn't seem
		// to be true especially for the external/auto arming mode. While
		// coding the emulation with CTMU_3G I noticed that the PW+ with the
		// DTS is taken with the external arm setup of the PER function and
		// that's why the eye measurement works. Judjing by the front panel,
		// the DTS keeps only the following settings on a per function basis:
		// CH1&2 levels (percentage&voltage), arm sequence and start/stop counts.
		// That makes me think that the SetFunctionParams can hose itself up
		// with those checks for which settings need to be reloaded. That also
		// may be the reason for that dummy call of the trigger_setup function
		// in the Test Method.
		// For the data analysis function the trigger_setup is called as for
		// a period measurement (TMU_period) and some of the right settings are 
		// in the DTSParamStruct of that function, so we will be using a pointer 
		// to it to get them.
		// -TKP
		
                DTSParamStruct *periodparam = &testParams[TMU_period];    
		
		// Number of points to take:
                int32 numpoints = HighStop[EdgeLoop] - LowStop[EdgeLoop] + 1;

		// First, figure out the channel numbers and 
		// update the direct path levels if in direct mode:
		if (ch1_direct && ch2_direct)
		{
                    C3GChan[0] = (channel == TMU_select_ch1) ? 1 : 2;
		    C3GParameters[0].ChanType = DIRECT_SE_CHAN;
		    C3GParameters[0].DirectTh2Level = 0;

		    if (periodparam->dispUserOn)
		    {
		    	// Percentage levels mode is required.
		        C3GParameters[0].DirectTh1Level   = periodparam->chanPercent;
		    	C3GParameters[0].DirectLevelsMode = C3G_PERCENTAGE_LEVELS;
		    }
		    else
		    {
		    	// Voltage levels mode is required.
		        C3GParameters[0].DirectTh1Level   = periodparam->startChanVref;
		    	C3GParameters[0].DirectLevelsMode = C3G_VOLTAGE_LEVELS;
		    }
	
                    // Call C3G:
		    if (ctmu_3g_set_levels (C3GChan, 1, C3GParameters))
		    {
                        last_request = TMU_C3G_call_failed;
		    	break;
		    }	
		}
		else
		{   // We are in digital mode here:
                    C3GParameters[0].ChanType = DIGITAL_INPUT_CHAN;
		    if (channel == TMU_select_ch2)
		    {
		    	C3GChan[0] = ch2_tc;
		    	C3GParameters[0].CompType = COMP_LOW;
		    }
		    else
		    {
		    	C3GChan[0] = ch1_tc;
		    	C3GParameters[0].CompType = COMP_HIGH;
		    }
		}

                // Set the measurement function and the start/stop edges:
		C3GParameters[0].MeasType = (periodparam->armEnaSeq == TMU_startfirst) ?
 	            C3G_TI_UNSIGNED_1CH_MEAS : C3G_TI_SIGNED_1CH_MEAS;
		C3GParameters[0].StartEdgeType = (currFunc == TMU_low_pulse) ? 
		    FALLING_EDGE: RISING_EDGE;
		C3GParameters[0].StopEdgeType  = (currFunc == TMU_high_pulse) ?
		    FALLING_EDGE: RISING_EDGE;
	
		// Set the block size & block count:
		C3GParameters[0].BlockSize  = stored_last_sample_size;
		C3GParameters[0].BlockCount = numpoints;

                // Set the stats mode:
                C3GParameters[0].AdditionalResults = C3G_ROW_STATS_RESULT;
	        C3GParameters[0].RawDataMode = C3G_NO_RAW_DATA;
	
		// Figure out the start/stop/external arms:
		if (periodparam->armTrgSrc == TMU_external_source)
		{
		    // Set up external arm source:
		    C3GParameters[0].StartArm = C3G_START_ON_EXTERNAL_ARM;
		    C3GParameters[0].StartArmEdgeType =
		        (periodparam->arm1InpSlope == TMU_rise) ? RISING_EDGE : FALLING_EDGE;
 	            C3GParameters[0].StartArmTdel = DTS_EXTERNAL_ARM_LATENCY;
		}
		else
		{
		    // Set up internal arm source:
		    C3GParameters[0].StartArm = C3G_START_ON_MEASCHAN;
		    C3GParameters[0].StartArmEdgeType = 
		        (periodparam->armEnaSeq == TMU_start) ?
			C3GParameters[0].StartEdgeType : C3GParameters[0].StopEdgeType;
	            C3GParameters[0].StartArmTdel = DTS_ARM_LATENCY;
		}
	
		// Set up start/stop counts:
		C3GParameters[0].StartArmEdel   = start_count - 1;
		C3GParameters[0].StopArmEdel    = LowStop[EdgeLoop] - 1;
		C3GParameters[0].StopArmEdelInc = 1;

                // Convert the external arm settings if necessary:
		if (C3GExtArmUpdateNeeded && periodparam->armTrgSrc == TMU_external_source)
		{
		    if (arm1_direct)
		    {
		        C3GParameters[0].DirectArmLevel = periodparam->arm1InpVref;
		        C3GParameters[0].ExternalArm = C3G_ARM_ON_DIRECT;
		    }
		    else
		        C3GParameters[0].ExternalArm = C3G_ARM_ON_PATTERN;

                    // Send the external arm  command:
		    if (C3GParameters[0].ChanType == DIRECT_SE_CHAN)
		    {
		        // We are in direct mode here:
  	  	        if (ctmu_3g_set_external_arm (C3GParameters))
		        {
                            last_request = TMU_C3G_call_failed;
		    	    break;
		        }	
		    }
		    else
		    {   
		        // We are in digital mode here:
  	  	        if (vx_tmu_set_external_arm (C3GParameters))
		        {
                            last_request = TMU_C3G_call_failed;
		    	    break;
		        }	
		    }
		    C3GExtArmUpdateNeeded = FALSE;
		}    
		    
                // Send the enable command:
		if (C3GParameters[0].ChanType == DIRECT_SE_CHAN)
		{
		    if (ctmu_3g_enable (C3GChan, 1, C3GParameters))
		    {
                    	last_request = TMU_C3G_call_failed;
		    	break;
		    }	    
		}
		else
		{
		    // We are in digital mode here:
		    if (vx_tmu_enable (C3GChan, 1, &C3GRefChan, C3GParameters))
		    {
                    	last_request = TMU_C3G_call_failed;
		    	break;
		    }	    
		}
		
		// Wait and read the results:
	        CTMU_meas_status *pstatus;
	        double           *preaddata;

                // Set the parameters for the wait and read commands:
	        C3GParameters[0].MeasurementTimeout = wait_time * 500e-6;
                C3GParameters[0].ReadType = 
	            (CTMU_read_type)(C3G_ROW_MIN_READ | C3G_ROW_MAX_READ);

                // Do wait and read for direct or digital:
	        if (C3GParameters[0].ChanType == DIRECT_SE_CHAN)
	        {
	            if (ctmu_3g_wait (C3GChan, 1, C3GParameters, &pstatus))
		    {
                    	last_request = TMU_C3G_call_failed;
		    	break;
		    }	    
	            if (*pstatus != C3G_OK)
		    {
                    	last_request = TMU_gpib_timeout;
		    	break;
		    }	    
	            if (ctmu_3g_read (C3GChan, 1, C3GParameters, (void**)&preaddata))
		    {
                    	last_request = TMU_C3G_call_failed;
		    	break;
		    }	    
	        }
	        else
	        {
	            if (vx_tmu_wait (C3GChan, 1, C3GParameters, &pstatus))
		    {
                    	last_request = TMU_C3G_call_failed;
		    	break;
		    }	    
	            if (*pstatus != C3G_OK)
		    {
                    	last_request = TMU_gpib_timeout;
		    	break;
		    }	    
	            if (vx_tmu_read (C3GChan, 1, C3GParameters, (void**)&preaddata))
		    {
                    	last_request = TMU_C3G_call_failed;
		    	break;
		    }	    
	        }
	    
	        // Put the results in the array for further processing:
		for (int i = 0; i < numpoints; i++)
		{
                    array[i*returned_values_per_point +1] = preaddata[i];             // min value
                    array[i*returned_values_per_point +2] = preaddata[i + numpoints]; // max value
		}    
            } // End of C3G measurement
            if (data_len || C3GInstalled) {
	        if (!C3GInstalled)    
		{
                    if (process_returned_array(collect_points * returned_values_per_point, output_buffer, array)) {
                        last_request = TMU_invalid_eye_width_response;
                        if (wtdts_eye_debug) printf("[data_analysis]: Bad Response from process_returned_array\n");
			break;
                    }
		}    
//---- Data Descriptor does not work, ideal choice is to get mean only, we have to settle for
//---- stddev/min/max,  so, we are going to average min/max for returned value.
//---- If the first PW is negative, then data stream started high.  If the data stream started low,
//---- the encode sequence would be  PW,PER,PW,PER,PW,PER,...  If the data stream started high,
//---- the encode sequence would be  PW,PW,PER,PW,PER,PW,...
                    if (meas_type == TMU_Eye) {
//---- If the first PW is less than zero, we have been armed with the initial data state high.
int                     loop_start = 0;
                        if (EdgeLoop == 0 && array[1] < 0) {
                            initial_state_1 = TRUE;
                            loop_start = 1;
                            ref_pt = -((array[1] + array[2]) / 2);
                            data_array[0] = ref_pt;
                        }
int                     xloop_stop = data_points;
                        if (EdgeLoop == 1 && initial_state_1)
                            xloop_stop--;
                        for (int x1 = 0; x1 < xloop_stop; x1++)
                            data_array[x1 * EdgeLoops + EdgeLoop + (initial_state_1 ? 1 : 0)]
                             = ref_pt + (array[(x1 + loop_start) * returned_values_per_point + 1] // +1 = min,  +0 is stddev
                               + array[(x1 + loop_start) * returned_values_per_point + 2]) / 2;  // +2 = max
                    }  // End of Eye Data Encode
                    else for (int x1 = 0; x1 < data_points; x1++)
                        data_array[x1] = (array[x1 * returned_values_per_point + 1] // +1 = min,  +0 is stddev
                            + array[x1 * returned_values_per_point + 2]) / 2;  // +2 = max
            }  // data_len != 0
            else {
                last_request = TMU_invalid_eye_width_response;
                if (wtdts_eye_debug) printf("[data_analysis]: data_len from listen = %d.\n",data_len);
            }
        }
        else if (wtdts_eye_debug) printf("[data_analysis]: Skipping EdgeLoop:%1d  Bad LRWNVN:%d\n", EdgeLoop,last_request);
    }  // End Edge Loops
    delete array;
    delete output_buffer;
    if (wtdts_eye_debug) fprintf(get_execfp(IO_DD),"[data_analysis]: exiting. LRWNVN : %d\n",last_request);
    return(last_request);
} // data_analysis

//############################################################
//  MeasureFunction
//############################################################
int32 eVt_wtdts::MeasureFunction(const TMU_meas_type func) {
TMU_meas_type lfunc = func;
    last_request = TMU_valid_request;
    if (wtdts_gpib_debug) cout << "[MeasureFunction]: entering. LRWNVN : " << last_request << endl;
    
    if (C3GInstalled)
    { 
        // Skip the TMU_Analysis, because the measure function setup is done
	// in the data_analysis function anyway.
	// Report invalid function for Vdc, Vstrobe and Vwindow. 
        if (lfunc >= TMU_Eye)
            return TMU_valid_request;
        if (lfunc >= TMU_Vdc)
            return(TMU_invalid_C3G_function);
    }	

    if (lfunc == (TMU_meas_type)TR_NO_INT || lfunc == TMU_Eye || lfunc == TMU_analysis)   // if not specified or non-WTDTS function
        lfunc = currFunc;
    currFunc = lfunc;
    stored_measurement_type = lfunc;
    
    if (!C3GInstalled)
    {
    	char outBuff[40]; bzero(outBuff, 40);
    	strcpy(outBuff, ":ACQ:ALL");
    	switch (lfunc) {
    	    case TMU_high_pulse: strcat(outBuff, "PW+");   break;
    	    case TMU_low_pulse : strcat(outBuff, "PW-");   break;
    	    case TMU_rise_time : strcat(outBuff, "TT+");   break;
    	    case TMU_fall_time : strcat(outBuff, "TT-");   break;
    	    case TMU_period    : strcat(outBuff, "PER");   break;
    	    case TMU_frequency : strcat(outBuff, "FREQ");  break;
    	    case TMU_TPDrr     : strcat(outBuff, "TPD++"); break;
    	    case TMU_TPDrf     : strcat(outBuff, "TPD+-"); break;
    	    case TMU_TPDfr     : strcat(outBuff, "TPD-+"); break;
    	    case TMU_TPDff     : strcat(outBuff, "TPD--"); break;
    	    case TMU_Vdc       : strcpy(outBuff, ":MEAS:DC?"); break;
            case TMU_Vstrobe   : strcpy(outBuff, ":MEAS:STROVLEV?"); break;
            case TMU_Vwindow   : strcpy(outBuff, ":MEAS:WIND?"); break;
            default: last_request = TMU_invalid_meas_type; return(last_request);
    	}
    	strcat(outBuff, ";*ESR?");
    	if (wtdts_gpib_debug) fprintf( stdout, "  --> '%s'\n", outBuff );
    	if (EVt_CONNECTED_TO_TESTER) {
//  	  ClearDTS();
    	    wtdts_ptr->talk(outBuff);
    	    trigger_pending = TRUE;
        }
    }	// !C3GInstalled
    else
    {
        DTSParamStruct *dtsparam = &testParams[lfunc];
	
	// Check if the previous operation is complete. If it's not,
	// complete it. Such case may occur if the caller is confused.
	if (trigger_pending)
	{
	    CTMU_meas_status *pstatus;

            // Set the minimum timeout (1ms):
	    C3GParameters[0].MeasurementTimeout = 0.001;

            // Do wait and read for direct or digital:
	    if (C3GParameters[0].ChanType == DIRECT_SE_CHAN)
	    {
	        if (ctmu_3g_wait (C3GChan, 1, C3GParameters, &pstatus))
	            return TMU_C3G_call_failed;
	    }
	    else
	        if (vx_tmu_wait (C3GChan, 1, C3GParameters, &pstatus))
	            return TMU_C3G_call_failed;

    	    trigger_pending = FALSE;
        }
	
	// Update the direct path levels if in direct mode:
	if (ch1_direct && ch2_direct)
	{
	    double	     start_level,
	    		     stop_level;
	    int              ch;	     
	    CTMU_levels_mode level_mode;

            C3GChan[0] = 3;
            C3GChan[1] = 4;
	    C3GParameters[0].ChanType = 
	        C3GParameters[1].ChanType = DIRECT_SE_CHAN;

	    if (dtsparam->dispUserOn)
	    {
	    	// Percentage levels mode is required.
	    	start_level = dtsparam->chanPercent;
	    	stop_level  = 100 - start_level;
	    	level_mode  = C3G_PERCENTAGE_LEVELS;
	    }
	    else
	    {
	    	// Voltage levels mode is required.
	    	start_level = dtsparam->startChanVref;
	    	stop_level  = dtsparam->stopChanVref;
	    	level_mode  = C3G_VOLTAGE_LEVELS;
	    }
	
    	    switch (lfunc)
	    {
    	    	case TMU_rise_time:
	    	    for (ch = 0; ch < CTMU_DIRECT_CHANNEL_NUMBER; ch++)
	    	    {
	    		C3GParameters[ch].DirectLevelsMode = level_mode;
	    		C3GParameters[ch].DirectTh1Level = stop_level; // high level
	    		C3GParameters[ch].DirectTh2Level = start_level; // low level
	    	    }
            	    break;
    	    	case TMU_TPDrr:
    	    	case TMU_TPDrf:
    	    	case TMU_TPDfr:
    	    	case TMU_TPDff:
	    		// Chan1's Th1 and Chan2's Th2 are used only.
	    		C3GParameters[0].DirectLevelsMode =
	    		    C3GParameters[1].DirectLevelsMode = level_mode;
	    		C3GParameters[0].DirectTh1Level =
	    		    C3GParameters[1].DirectTh2Level = start_level;
	    		C3GParameters[0].DirectTh2Level =
	    		    C3GParameters[1].DirectTh1Level = stop_level;
            	    break;
    	    	default:
	    	    for (ch = 0; ch < CTMU_DIRECT_CHANNEL_NUMBER; ch++)
	    	    {
	    		// Th2 (low level) is used only for the fall time.
	    		// All functions here use Th1 (general/high level)
	    		C3GParameters[ch].DirectLevelsMode = level_mode;
	    		C3GParameters[ch].DirectTh1Level = start_level;
	    		C3GParameters[ch].DirectTh2Level = stop_level;
	    	    }
    	    }
 
            // Call C3G:
	    if (ctmu_3g_set_levels (C3GChan, 2, C3GParameters))
	    	return TMU_C3G_call_failed;
	}
        
	// Figure out the test&ref channels:
	if (ch1_direct && ch2_direct)
	{
	    // We are in direct path mode.
	    C3GParameters[0].ChanType = C3GParameters[0].RefChanType = DIRECT_SE_CHAN;
	    
	    // There is no second channel for the direct path TPDs. The sibling channel
	    // of the site is assumed. It is used as stop channel.
	    C3GChan[0] = (dtsparam->channel == TMU_select_ch2) ? 4: 3;
	}
	else
	{
            // We are in digital mode:
	    if (lfunc >= TMU_TPDrr && lfunc <= TMU_TPDff)
	    {
	        // The TPDs are being measured positive from refchan to chan:
	        C3GChan[0] = ch2_tc;
	        C3GRefChan = ch1_tc;
		C3GParameters[0].CompType = COMP_HIGH;  // must set something
	        C3GParameters[0].ChanType = (stored_ch2_driver_on_cal) ?  
		    DIGITAL_OUTPUT_CHAN: DIGITAL_INPUT_CHAN;
	        C3GParameters[0].RefChanType = (stored_ch1_driver_on_cal) ?  
		    DIGITAL_OUTPUT_CHAN: DIGITAL_INPUT_CHAN;
	    }
	    else
	        if (dtsparam->channel == TMU_select_ch2)
		{
	            C3GChan[0] = ch2_tc;
		    C3GParameters[0].CompType = COMP_LOW;
	            C3GParameters[0].ChanType = (stored_ch2_driver_on_cal) ?  
		        DIGITAL_OUTPUT_CHAN: DIGITAL_INPUT_CHAN;
		}
		else
		{
	            C3GChan[0] = ch1_tc;
		    C3GParameters[0].CompType = COMP_HIGH;
	            C3GParameters[0].ChanType = (stored_ch1_driver_on_cal) ?  
		        DIGITAL_OUTPUT_CHAN: DIGITAL_INPUT_CHAN;
	        }		
	}
	
        // Convert the measurement function and the start/stop edges:
        switch (lfunc) 
	{
            case TMU_high_pulse:
	    	C3GParameters[0].MeasType = 
		    (dtsparam->armEnaSeq == TMU_startfirst) ?
		    C3G_TI_UNSIGNED_1CH_MEAS : C3G_TI_SIGNED_1CH_MEAS;
	    	C3GParameters[0].StartEdgeType = RISING_EDGE;
	    	C3GParameters[0].StopEdgeType = FALLING_EDGE;
	    	break;
            case TMU_low_pulse:
	    	C3GParameters[0].MeasType = 
		    (dtsparam->armEnaSeq == TMU_startfirst) ?
		    C3G_TI_UNSIGNED_1CH_MEAS : C3G_TI_SIGNED_1CH_MEAS;
	    	C3GParameters[0].StartEdgeType = FALLING_EDGE;
	    	C3GParameters[0].StopEdgeType = RISING_EDGE;
	    	break;
            case TMU_rise_time:
	    	C3GParameters[0].MeasType = 
		    (dtsparam->armEnaSeq == TMU_startfirst) ?
		    C3G_RISE_TIME_SF_MEAS : C3G_RISE_TIME_MEAS;
		// The following edges are not required, but 
		// we make use of them below:
	    	C3GParameters[0].StartEdgeType = RISING_EDGE;
	    	C3GParameters[0].StopEdgeType = RISING_EDGE;
	    	break;
            case TMU_fall_time:
	    	C3GParameters[0].MeasType = 
		    (dtsparam->armEnaSeq == TMU_startfirst) ?
		    C3G_FALL_TIME_SF_MEAS : C3G_FALL_TIME_MEAS;
		// The following edges are not required, but 
		// we make use of them below:
	        C3GParameters[0].StartEdgeType = FALLING_EDGE;
	        C3GParameters[0].StopEdgeType  = FALLING_EDGE;
	    	break;
            case TMU_frequency: // Post processing is needed!
            case TMU_period:
	    	C3GParameters[0].MeasType =
		    (dtsparam->armEnaSeq == TMU_startfirst) ?
		    C3G_TI_UNSIGNED_1CH_MEAS : C3G_TI_SIGNED_1CH_MEAS;
	    	C3GParameters[0].StartEdgeType = RISING_EDGE;
	    	C3GParameters[0].StopEdgeType = RISING_EDGE;
	    	break;
            case TMU_TPDrr:
	    	C3GParameters[0].MeasType =
		    (dtsparam->armEnaSeq == TMU_startfirst) ?
		    C3G_TI_UNSIGNED_2CH_MEAS : C3G_TI_SIGNED_2CH_MEAS;
	    	C3GParameters[0].StartEdgeType = RISING_EDGE;
	        C3GParameters[0].StopEdgeType  = RISING_EDGE;
	        break;
            case TMU_TPDrf:
	        C3GParameters[0].MeasType = 
		    (dtsparam->armEnaSeq == TMU_startfirst) ?
		    C3G_TI_UNSIGNED_2CH_MEAS : C3G_TI_SIGNED_2CH_MEAS;
	        C3GParameters[0].StartEdgeType = RISING_EDGE;
	        C3GParameters[0].StopEdgeType  = FALLING_EDGE;
	        break;
            case TMU_TPDfr:
	        C3GParameters[0].MeasType =
		    (dtsparam->armEnaSeq == TMU_startfirst) ?
		    C3G_TI_UNSIGNED_2CH_MEAS : C3G_TI_SIGNED_2CH_MEAS;
	        C3GParameters[0].StartEdgeType = FALLING_EDGE;
	        C3GParameters[0].StopEdgeType  = RISING_EDGE;
	        break;
            case TMU_TPDff:
	        C3GParameters[0].MeasType = 
		    (dtsparam->armEnaSeq == TMU_startfirst) ?
		    C3G_TI_UNSIGNED_2CH_MEAS : C3G_TI_SIGNED_2CH_MEAS;
	        C3GParameters[0].StartEdgeType = FALLING_EDGE;
	        C3GParameters[0].StopEdgeType  = FALLING_EDGE;
	        break;
            default: return (TMU_invalid_meas_type);
	}
	
	// Set the block size & count:
	C3GParameters[0].BlockSize  = stored_last_sample_size;
        C3GParameters[0].BlockCount = 1;

        // Set the stats mode:
        C3GParameters[0].AdditionalResults = C3G_TOTAL_STATS_RESULT;
	C3GParameters[0].RawDataMode = C3G_RAW_DATA;
	    
	// Figure out the start/stop/external arms:
	if (dtsparam->armTrgSrc == TMU_external_source)
	{
	    // Set up external arm source:
	    C3GParameters[0].StartArm = C3G_START_ON_EXTERNAL_ARM; 
	    C3GParameters[0].StartArmEdgeType = 
	        (dtsparam->arm1InpSlope == TMU_rise) ? RISING_EDGE : FALLING_EDGE; 
	    C3GParameters[0].StartArmTdel = DTS_EXTERNAL_ARM_LATENCY;
	}    
	else
	{
	    // Set up internal arm source:
	    
	    C3GParameters[0].StartArm = 
	        ((dtsparam->armEnaSeq == TMU_start && 
		 !(lfunc == TMU_rise_time && ch1_direct && ch2_direct)) ||
                 (dtsparam->armEnaSeq == TMU_stop && 
		 lfunc == TMU_rise_time && ch1_direct && ch2_direct) ||		 
		 lfunc == TMU_high_pulse ||
		 lfunc == TMU_low_pulse ||
		 lfunc == TMU_frequency ||
		 lfunc == TMU_period) ?
	        C3G_START_ON_MEASCHAN : C3G_START_ON_SIBCHAN; 
	    C3GParameters[0].StartArmEdgeType = 
	        (dtsparam->armEnaSeq == TMU_start) ? 
		C3GParameters[0].StartEdgeType : C3GParameters[0].StopEdgeType; 
	    C3GParameters[0].StartArmTdel = DTS_ARM_LATENCY;
	}
	
	// Set up start/stop counts:
	C3GParameters[0].StartArmEdel = dtsparam->armStartCount - 1;
	C3GParameters[0].StopArmEdel  = 
	    ((lfunc == TMU_fall_time || lfunc == TMU_rise_time) && 
	     C3GParameters[0].ChanType == DIRECT_SE_CHAN) ? 0:
	     dtsparam->armStopCount  - 1;
        
	// Set the stop increment to 0. Another value is used for the
	// data analysis mode.
	C3GParameters[0].StopArmEdelInc = 0;

        // Gate the C3GExtArmUpdateNeeded flag by armTrgSrc and produce a 
	// new ext_arm_update_flag, i.e. let the new extarm settings take effect
	// only if the measurement function is going to use them.
	boolean ext_arm_update_flag = C3GExtArmUpdateNeeded && 
	                              dtsparam->armTrgSrc == TMU_external_source;

        // Convert the external arm settings if necessary:
	if (ext_arm_update_flag)
	{
	    if (arm1_direct)
	    {
	        C3GParameters[0].DirectArmLevel = dtsparam->arm1InpVref;
	        C3GParameters[0].ExternalArm = C3G_ARM_ON_DIRECT;
	    }   
	    else
	        C3GParameters[0].ExternalArm = C3G_ARM_ON_PATTERN;
	}
		
        // Send the C3G commands:
	if (C3GParameters[0].ChanType == DIRECT_SE_CHAN)
	{
	    // We are in direct mode here:
	    if (ext_arm_update_flag)
	    {
  	        if (ctmu_3g_set_external_arm (C3GParameters))
	            return TMU_C3G_call_failed;
		C3GExtArmUpdateNeeded = FALSE;    
	    }    
	    if (ctmu_3g_enable (C3GChan, 1, C3GParameters))
	        return TMU_C3G_call_failed;
	}
	else	
	{
	    // We are in digital mode here:
	    if (ext_arm_update_flag)
	    {
  	        if (vx_tmu_set_external_arm (C3GParameters))
	            return TMU_C3G_call_failed;
		C3GExtArmUpdateNeeded = FALSE;    
	    }    
	    if (vx_tmu_enable (C3GChan, 1, &C3GRefChan, C3GParameters))
	        return TMU_C3G_call_failed;
	}

    	trigger_pending = TRUE;
    } // C3GInstalled
    if (wtdts_gpib_debug) cout << "[MeasureFunction]: exiting. LRWNVN : " << last_request << endl;
    return(last_request);
} // MeasureFunction

//############################################################
//  measure
//############################################################
int32 eVt_wtdts::measure(const TMU_meas_type func,
                         const int32               averages,
                         const TMU_channel_select  channel,
                         const int32               level_percentage) {
TMU_meas_type lfunc = func;
    last_request = TMU_valid_request;
    if (wtdts_gpib_debug) cout << "[measure]: entering. LRWNVN : " << last_request << endl;
    if (lfunc == (TMU_meas_type)TR_NO_INT || lfunc == TMU_Eye || lfunc == TMU_analysis)   // if not specified or non-wtdts function
        lfunc = currFunc;
// Update the parameters for the selected functions if needed.  Retrieve the current parameters first and modify them
DTSParamStruct funcVals;
    last_request = GetFunctionParams(lfunc, &funcVals);
    if (last_request == TMU_valid_request) {
boolean newVal = FALSE;
        if (channel != funcVals.channel) {
            funcVals.channel = channel;
            newVal = TRUE;
        }
        if (level_percentage != TR_NO_INT) {
            if (!percentage_used && level_percentage == TMU_user_levels) {
                percentage_used = FALSE;
                newVal = TRUE;
            }
            else if (level_percentage != funcVals.chanPercent) {
                funcVals.chanPercent = level_percentage;
                percentage_used = TRUE;
                newVal = TRUE;
            }
        }
        if (averages != funcVals.sampleSize) {
            funcVals.sampleSize = averages;
            newVal = TRUE;
        }
        if (newVal)
            last_request = SetFunctionParams(lfunc, funcVals);
    }
    if (last_request == TMU_valid_request) {
         currFunc = lfunc;
         currMsrChan = channel;
         stored_measurement_type = func;  //Update object measurement type for simulate
         stored_last_sample_size = averages;
         MeasureFunction(lfunc);
    }
    if (wtdts_gpib_debug) cout << "[measure]: exiting. LRWNVN : " << last_request << endl;
    return(last_request);
} // measure

//############################################################
//  CalMeasureData
//############################################################
double eVt_wtdts::CalMeasureData(double measurement) {
boolean wtdts_CalMeasureData_debug = FALSE;
    if (TR_DEBUG(GPIB_COMMAND, BIT_28, 0)) wtdts_CalMeasureData_debug = TRUE;
//------>>  Add Calibration...
    if (wtdts_CalMeasureData_debug) {
        fprintf(get_execfp(IO_DD),"[CalMeasureData]: Applying calibration...\n");
        fprintf(get_execfp(IO_DD),"[CalMeasureData]: CH1 channel: %4d   Direct: %5s   CH2 channel: %4d   Direct: %5s\n", ch1_tc, (ch1_direct) ? "TRUE " : "FALSE", ch2_tc, (ch2_direct) ? "TRUE " : "FALSE");
//---- Print out CH1 cal factors
        switch (stored_measurement_type) {
            case TMU_TPDrr:
            case TMU_TPDrf:      fprintf(get_execfp(IO_DD),"[CalMeasureData]: TMU_cal_factors.CVHR[ch1_tc]: %8.3fpS\n", TMU_cal_factors.CVHR[ch1_tc]*1e12); break;
            case TMU_TPDfr:
            case TMU_TPDff:      fprintf(get_execfp(IO_DD),"[CalMeasureData]: TMU_cal_factors.CVHF[ch1_tc]: %8.3fpS\n", TMU_cal_factors.CVHF[ch1_tc]*1e12); break;
            case TMU_high_pulse: if (currMsrChan == TMU_select_ch1) fprintf(get_execfp(IO_DD),"[CalMeasureData]: TMU_cal_factors.CVHPWP[ch1_tc]: %8.3fpS\n", TMU_cal_factors.CVHPWP[ch1_tc] * 1e12); break;
            case TMU_low_pulse:  if (currMsrChan == TMU_select_ch1) fprintf(get_execfp(IO_DD),"[CalMeasureData]: TMU_cal_factors.CVHPWM[ch1_tc]: %8.3fpS\n", TMU_cal_factors.CVHPWM[ch1_tc] * 1e12); break;
            case TMU_rise_time:  fprintf(get_execfp(IO_DD),"[CalMeasureData]: TMU_cal_factors.RISE[ch1_tc]: %8.3fpS\n", TMU_cal_factors.RISE[ch1_tc] * 1e12); break;
            case TMU_fall_time:  fprintf(get_execfp(IO_DD),"[CalMeasureData]: TMU_cal_factors.FALL[ch1_tc]: %8.3fpS\n", TMU_cal_factors.FALL[ch1_tc] * 1e12); break;
        }
        switch (stored_measurement_type) {
            case TMU_TPDrr: case TMU_TPDrf: case TMU_TPDfr: case TMU_TPDff:
                fprintf(get_execfp(IO_DD),"[CalMeasureData]: TMU_cal_factors.POGO[ch1_tc]: %8.3fnS\n", TMU_cal_factors.POGO[ch1_tc] * 1e9);
                fprintf(get_execfp(IO_DD),"[CalMeasureData]: TMU_cal_factors.LdBd[ch1_tc]: %10.6fnS\n", TMU_cal_factors.LdBd[ch1_tc] * 1e9);
                break;
        }
        fprintf(get_execfp(IO_DD),"[CalMeasureData]: Channel 1 Direction: %s\n", stored_ch1_driver_on_cal ? "INPUT" : "OUTPUT");
//---- Print out CH2 cal factors
        switch (stored_measurement_type) {
            case TMU_TPDrr:
            case TMU_TPDfr:      fprintf(get_execfp(IO_DD),"[CalMeasureData]: TMU_cal_factors.CVLR[ch2_tc]: %8.3fpS\n", TMU_cal_factors.CVLR[ch2_tc] * 1e12); break;
            case TMU_TPDrf:
            case TMU_TPDff:      fprintf(get_execfp(IO_DD),"[CalMeasureData]: TMU_cal_factors.CVLF[ch2_tc]: %8.3fpS\n", TMU_cal_factors.CVLF[ch2_tc] * 1e12); break;
            case TMU_high_pulse: if (currMsrChan == TMU_select_ch2) fprintf(get_execfp(IO_DD),"[CalMeasureData]: TMU_cal_factors.CVLPWP[ch2_tc]: %8.3fpS\n", TMU_cal_factors.CVLPWP[ch2_tc] * 1e12); break;
            case TMU_low_pulse:  if (currMsrChan == TMU_select_ch2) fprintf(get_execfp(IO_DD),"[CalMeasureData]: TMU_cal_factors.CVLPWM[ch2_tc]: %8.3fpS\n", TMU_cal_factors.CVLPWM[ch2_tc] * 1e12); break;
        }
        switch (stored_measurement_type) {
            case TMU_TPDrr: case TMU_TPDrf: case TMU_TPDfr: case TMU_TPDff:
                fprintf(get_execfp(IO_DD),"[CalMeasureData]: TMU_cal_factors.POGO[ch2_tc]: %8.3fnS\n", TMU_cal_factors.POGO[ch2_tc] * 1e9);
                fprintf(get_execfp(IO_DD),"[CalMeasureData]: TMU_cal_factors.LdBd[ch2_tc]: %10.6fnS\n", TMU_cal_factors.LdBd[ch2_tc] * 1e9);
                break;
        }
        fprintf(get_execfp(IO_DD),"[CalMeasureData]: Channel 2 Direction: %s\n", stored_ch2_driver_on_cal ? "INPUT" : "OUTPUT");
    } // Debug
    CH1_RTD_value = 0.0;
    CH2_RTD_value = 0.0;
#if defined(PHASE_EXEC_LIB)
//---- Get RTD offset for each channel:
    switch (stored_measurement_type) {
        case TMU_TPDrr: case TMU_TPDrf: case TMU_TPDfr: case TMU_TPDff:
EVO_FlowNode* local_FlowNode = ev_RunTime.GetEVOFlowNode();
            if (local_FlowNode != NULL) {
EVO_Calibration* local_CalObj = local_FlowNode->GetCalObj();
                if (local_CalObj != NULL) {
                    CH1_RTD_value = local_CalObj->GetRtdOffset(ch1_tc);
                    if (wtdts_CalMeasureData_debug) fprintf(get_execfp(IO_DD),"[CalMeasureData]: Channel %d RTD offset = %fpS\n", ch1_tc, CH1_RTD_value * 1e12);
                    CH2_RTD_value = local_CalObj->GetRtdOffset(ch2_tc);
                    if (wtdts_CalMeasureData_debug) fprintf(get_execfp(IO_DD),"[CalMeasureData]: Channel %d RTD offset = %fpS\n", ch2_tc, CH2_RTD_value * 1e12);
                }
            }
            break;
    }
#endif
//Apply cal factors
//For TPD measurements:
//   The actual measurement is CH2 - CH1 so the cal
//   factors are applied as:  measurement + CH1_cal - CH2_cal.
//   For CH1 INPUT pins we do:  measurement -= ((2 * DCL->Pogo Length) + Loadboard Trace Length)
//   For CH1 OUTPUT pins we do: measurement += Loadboard Trace Length
//   For CH2 INPUT pins we do:  measurement += ((2 * DCL->Pogo Length) + Loadboard Trace Length)
//   For CH2 OUTPUT pins we do: measurement -= Loadboard Trace Length
    switch (stored_measurement_type) {
        case TMU_TPDrr:
            if (!ch1_direct) {
                measurement += TMU_cal_factors.CVHR[ch1_tc];
                if (!stored_ch1_driver_on_cal)  // pin is an OUTPUT pin
                     measurement += TMU_cal_factors.LdBd[ch1_tc];
                else measurement -= ((2 * TMU_cal_factors.POGO[ch1_tc]) + TMU_cal_factors.LdBd[ch1_tc]);
                measurement -= CH1_RTD_value;
            }
            if (!ch2_direct) {
                measurement -= TMU_cal_factors.CVLR[ch2_tc];
                if (!stored_ch2_driver_on_cal)  // pin is an OUTPUT pin
                     measurement -= TMU_cal_factors.LdBd[ch2_tc];
                else measurement += ((2 * TMU_cal_factors.POGO[ch2_tc]) + TMU_cal_factors.LdBd[ch2_tc]); //pin is an INPUT pin
                measurement += CH2_RTD_value;
            }
            break;
        case TMU_TPDrf:
            if (wtdts_CalMeasureData_debug) fprintf(get_execfp(IO_DD),"[CalMeasureData]: Calibrating %s...\n","TMU_TPDrf");
            if (!ch1_direct) {
                measurement += TMU_cal_factors.CVHR[ch1_tc];
                if (!stored_ch1_driver_on_cal)  //pin is an OUTPUT pin
                     measurement += TMU_cal_factors.LdBd[ch1_tc];
                else measurement -= ((2 * TMU_cal_factors.POGO[ch1_tc]) + TMU_cal_factors.LdBd[ch1_tc]); //pin is an INPUT pin
                measurement -= CH1_RTD_value;
            }
            if (!ch2_direct) {
                measurement -= TMU_cal_factors.CVLF[ch2_tc];
                if (!stored_ch2_driver_on_cal)  //pin is an OUTPUT pin
                     measurement -= TMU_cal_factors.LdBd[ch2_tc];
                else measurement += ((2 * TMU_cal_factors.POGO[ch2_tc]) + TMU_cal_factors.LdBd[ch2_tc]); //pin is an INPUT pin
                measurement += CH2_RTD_value;
            }
            break;
        case TMU_TPDfr:
            if (wtdts_CalMeasureData_debug) fprintf(get_execfp(IO_DD),"[CalMeasureData]: Calibrating %s...\n","TMU_TPDfr");
            if (!ch1_direct) {
                measurement += TMU_cal_factors.CVHF[ch1_tc];
                if (!stored_ch1_driver_on_cal)  //pin is an OUTPUT pin
                     measurement += TMU_cal_factors.LdBd[ch1_tc];
                else measurement -= ((2 * TMU_cal_factors.POGO[ch1_tc]) + TMU_cal_factors.LdBd[ch1_tc]); //pin is an INPUT pin
                measurement -= CH1_RTD_value;
            }
            if (!ch2_direct) {
                measurement -= TMU_cal_factors.CVLR[ch2_tc];
                if (!stored_ch2_driver_on_cal)   //pin is an OUTPUT pin
                     measurement -= TMU_cal_factors.LdBd[ch2_tc];
                else measurement += ((2 * TMU_cal_factors.POGO[ch2_tc]) + TMU_cal_factors.LdBd[ch2_tc]);  //pin is an INPUT pin
                measurement += CH2_RTD_value;
            }
            break;
        case TMU_TPDff:
            if (wtdts_CalMeasureData_debug) fprintf(get_execfp(IO_DD),"[CalMeasureData]: Calibrating %s...\n","TMU_TPDff");
            if (!ch1_direct) {
                measurement += TMU_cal_factors.CVHF[ch1_tc];
                if (!stored_ch1_driver_on_cal)  //pin is an OUTPUT pin
                     measurement += TMU_cal_factors.LdBd[ch1_tc];
                else measurement -= ((2 * TMU_cal_factors.POGO[ch1_tc]) + TMU_cal_factors.LdBd[ch1_tc]);  //pin is an INPUT pin
                measurement -= CH1_RTD_value;
            }
            if (!ch2_direct) {
                measurement -= TMU_cal_factors.CVLF[ch2_tc];
                if (!stored_ch2_driver_on_cal)   //pin is an OUTPUT pin
                     measurement -= TMU_cal_factors.LdBd[ch2_tc];
                else measurement += ((2 * TMU_cal_factors.POGO[ch2_tc]) + TMU_cal_factors.LdBd[ch2_tc]);   //pin is an INPUT pin
                    measurement += CH2_RTD_value;
            }
            break;
        case TMU_high_pulse:
            if (wtdts_CalMeasureData_debug) fprintf(get_execfp(IO_DD),"[CalMeasureData]: Calibrating %s...\n","TMU_high_pulse");
            if (currMsrChan == TMU_select_ch1)
                 measurement += (ch1_direct ? 0.0 : (-TMU_cal_factors.CVHPWP[ch1_tc]));
         	else if (currMsrChan == TMU_select_ch2)
                 measurement += (ch2_direct ? 0.0 : (-TMU_cal_factors.CVLPWP[ch2_tc])); 
            break;
         case TMU_low_pulse:
            if (wtdts_CalMeasureData_debug) fprintf(get_execfp(IO_DD),"[CalMeasureData]: Calibrating %s...\n","TMU_low_pulse");
            if (currMsrChan == TMU_select_ch1)
                 measurement += (ch1_direct ? 0.0 : (-TMU_cal_factors.CVHPWM[ch1_tc]));
            else measurement += (ch2_direct ? 0.0 : (-TMU_cal_factors.CVLPWM[ch2_tc]));
            break;
         case TMU_rise_time:
            if (wtdts_CalMeasureData_debug) fprintf(get_execfp(IO_DD),"[CalMeasureData]: Calibrating %s...\n","TMU_rise_time");
            measurement += (ch1_direct ? 0.0 : (-TMU_cal_factors.RISE[ch1_tc]));
            break;
        case TMU_fall_time:
            if (wtdts_CalMeasureData_debug) fprintf(get_execfp(IO_DD),"[CalMeasureData]: Calibrating %s...\n","TMU_fall_time");
            measurement += (ch1_direct ? 0.0 : (-TMU_cal_factors.FALL[ch1_tc]));
            break;
    }  //----->>  End Case
    return(measurement);
} // CalMeasureData

//############################################################
//  get_results
//############################################################
int32 eVt_wtdts::get_results(double &value, const TMU_result_type type, const float measure_time, float sim_value) {
boolean wtdts_results_debug = FALSE;
static boolean c3g_stddev_computed = TRUE;
static int     c3g_freq_pulse_num;

// Check for reset to help speed things up.
   if (tr_sp->reset_flag != EVs_RUN_MODE)
        return((int32)TR_NO_FLOAT);
   if (TR_DEBUG(GPIB_COMMAND, BIT_26, 0)) wtdts_timeout_debug = TRUE;
   if (TR_DEBUG(GPIB_COMMAND, BIT_28, 0)) wtdts_results_debug = TRUE;
   if (wtdts_results_debug) fprintf(get_execfp(IO_DD), "[get_results]: entering. LRWNVN : %d\n", last_request);
   if (!EVt_CONNECTED_TO_TESTER && !C3GInstalled) {
        value = sim_value;
        if (wtdts_results_debug) {
            fprintf(get_execfp(IO_DD),"[get_results]: Applying calibration...\n");
            fprintf(get_execfp(IO_DD),"[get_results]: CH1 channel: %4d   Direct: %5s   CH2 channel: %4d   Direct: %5s\n", ch1_tc, (ch1_direct) ? "TRUE " : "FALSE", ch2_tc, (ch2_direct) ? "TRUE " : "FALSE");
            switch (stored_measurement_type) {
                case TMU_TPDrr:
                case TMU_TPDrf: fprintf(get_execfp(IO_DD),"[get_results]: TMU_cal_factors.CVHR[ch1_tc]: %8.3fpS\n", TMU_cal_factors.CVHR[ch1_tc]*1e12); break;
                case TMU_TPDfr:
                case TMU_TPDff: fprintf(get_execfp(IO_DD),"[get_results]: TMU_cal_factors.CVHF[ch1_tc]: %8.3fpS\n", TMU_cal_factors.CVHF[ch1_tc]*1e12); break;
                case TMU_high_pulse: if (currMsrChan == 1) fprintf(get_execfp(IO_DD),"[get_results]: TMU_cal_factors.CVHPWP[ch1_tc]: %8.3fpS\n", TMU_cal_factors.CVHPWP[ch1_tc] * 1e12); break;
                case TMU_low_pulse:  if (currMsrChan == 1) fprintf(get_execfp(IO_DD),"[get_results]: TMU_cal_factors.CVHPWM[ch1_tc]: %8.3fpS\n", TMU_cal_factors.CVHPWM[ch1_tc] * 1e12); break;
                case TMU_rise_time:  fprintf(get_execfp(IO_DD),"[get_results]: TMU_cal_factors.RISE[ch1_tc]: %8.3fpS\n", TMU_cal_factors.RISE[ch1_tc] * 1e12); break;
                case TMU_fall_time:  fprintf(get_execfp(IO_DD),"[get_results]: TMU_cal_factors.FALL[ch1_tc]: %8.3fpS\n", TMU_cal_factors.FALL[ch1_tc] * 1e12); break;
            }
            switch (stored_measurement_type) {
                case TMU_TPDrr:
                case TMU_TPDrf:
                case TMU_TPDfr:
                case TMU_TPDff:
                    fprintf(get_execfp(IO_DD),"[get_results]: TMU_cal_factors.POGO[ch1_tc]: %8.3fnS\n", TMU_cal_factors.POGO[ch1_tc] * 1e9);
                    fprintf(get_execfp(IO_DD),"[get_results]: TMU_cal_factors.LdBd[ch1_tc]: %8.3fnS\n", TMU_cal_factors.LdBd[ch1_tc] * 1e9);
                    break;
            }
            fprintf(get_execfp(IO_DD),"[get_results]: Channel 1 Direction: %s\n", stored_ch1_driver_on_cal ? "INPUT" : "OUTPUT");
            switch (stored_measurement_type) {
                case TMU_TPDrr:
                case TMU_TPDfr:
                    fprintf(get_execfp(IO_DD),"[get_results]: TMU_cal_factors.CVLR[ch2_tc]: %8.3fpS\n",  TMU_cal_factors.CVLR[ch2_tc] * 1e12);
                    break;
                case TMU_TPDrf:
                case TMU_TPDff:
                    fprintf(get_execfp(IO_DD),"[get_results]: TMU_cal_factors.CVLF[ch2_tc]: %8.3fpS\n", TMU_cal_factors.CVLF[ch2_tc] * 1e12);
                    break;
                case TMU_high_pulse:
                    if (currMsrChan == 2) fprintf(get_execfp(IO_DD),"[get_results]: TMU_cal_factors.CVLPWP[ch2_tc]: %8.3fpS\n",  TMU_cal_factors.CVLPWP[ch2_tc] * 1e12);
                    break;
                case TMU_low_pulse:
                    if (currMsrChan == 2) fprintf(get_execfp(IO_DD),"[get_results]: TMU_cal_factors.CVLPWM[ch2_tc]: %8.3fpS\n",  TMU_cal_factors.CVLPWM[ch2_tc] * 1e12);
                    break;
            }
            switch (stored_measurement_type) {
                case TMU_TPDrr:
                case TMU_TPDrf:
                case TMU_TPDfr:
                case TMU_TPDff:
                    fprintf(get_execfp(IO_DD),"[get_results]: TMU_cal_factors.POGO[ch2_tc]: %8.3fnS\n",  TMU_cal_factors.POGO[ch2_tc] * 1e9);
                    fprintf(get_execfp(IO_DD),"[get_results]: TMU_cal_factors.LdBd[ch2_tc]: %8.3fnS\n", TMU_cal_factors.LdBd[ch2_tc] * 1e9);
                    break;
            }
            fprintf(get_execfp(IO_DD),"[get_results]: Channel 2 Direction: %s\n",stored_ch2_driver_on_cal ? "INPUT" : "OUTPUT");
        }
        return(TMU_valid_request);
    }
    if (!obj_valid)
        return(TMU_object_not_valid);
    last_request   = TMU_valid_request;
double measurement = value = TR_NO_FLOAT;
    if (trigger_pending) {  // If trigger should have occured, wait for it.
    
        if (measure_time != TR_NO_FLOAT) {
            if (measure_time < TMU_min_measure_time || measure_time > TMU_max_measure_time) {
        	last_request = TMU_invalid_timeout_range;
        	return(last_request);
            }
            measurement_delay = measure_time;
	    if (!C3GInstalled)
	    {
                if (measurement_delay > TMU_default_timeout)
        	    wtdts_ptr->timeout(measurement_delay);
                else wtdts_ptr->timeout(TMU_default_timeout);
	    }	
        }
        if (wtdts_results_debug || wtdts_timeout_debug) cout << "[get_results] : " << "Measurement delay is : " << measurement_delay << " sec." << endl;
        if (!C3GInstalled)
	{
            double  timeNow = ev_GetTime();
            double  endTime = timeNow + measurement_delay;
            do {
            	wtdts_ptr->serial_poll(sp_status);
            } while (!(sp_status & 0x10) && ev_GetTime() <= endTime);  // Wait for MAV or timeout
            if (wtdts_timeout_debug) cout << "[get_results]: " << "Status " << hex << (int)sp_status << dec << "  Waited " << ev_GetTime() - timeNow << " secs. Max wait is " << measurement_delay << endl;
            if (!(sp_status & 0x10)) { // no MAV. Must be timeout.
            	if (wtdts_timeout_debug) GetDTSSetup();
            	last_request = TMU_gpib_timeout;
            	return(last_request);
            }
            else {
            	trigger_pending = FALSE;  // Trigger is no longer pending since we got response above
            	wtdts_ptr->listen(outputBuff, data_len, TMU_output_string_max_length); // Get values.
            	if (wtdts_results_debug) cout << "[get_results]: ACQ Output buffer is '" << outputBuff << "'." << endl;
            	char*	    nptr = outputBuff;
            	char*	    endptr;
            	int	    int_esr = -1;
            	last_average_value = strtod(nptr, &endptr);
            	if (endptr != NULL) {
            	    nptr = endptr;
            	    last_stddev_value = strtod(nptr, &endptr);
            	    if (endptr != NULL) {
            		nptr = endptr;
            		last_min_value = strtod(nptr, &endptr);
            		if (endptr != NULL) {
            		    nptr = endptr;
            		    last_max_value = strtod(nptr, &endptr);
            		    nptr = strchr(endptr, ';');
            		    if (nptr != NULL && *nptr == ';')
            			int_esr = atoi(nptr + 1);
            		}
            	    }
            	}
            	if (wtdts_results_debug) cout << "[get_results]: " << "After measure ESR is " << hex << int_esr << dec << endl;
            	// ---- Check DDE bit.
            	if ((int_esr & 0x08) == 0x08)
            	    last_request = TMU_no_trigger_happened;
                // ---- Obtain window voltage statistics:
                if (stored_measurement_type == TMU_Vwindow) {
                    last_request = TMU_valid_request;
                    if (wtdts_gpib_debug) cout << "[get_results]: window voltage statistics. LRWNVN : " << last_request << endl;
                    // ---- Obtain max voltage from last window voltage:
                    strcpy(outputBuff, ":MEAS:VMAX?;*ESR?");
                    if (wtdts_gpib_debug) fprintf( stdout, "  --> '%s'\n", outputBuff );
                    wtdts_ptr->talk(outputBuff);
                    wtdts_ptr->listen(outputBuff, data_len, TMU_output_string_max_length); // Get values.
                    if (wtdts_results_debug) cout << "[get_results]: VMAX Output buffer is '" << outputBuff << "'." << endl;
                    nptr = outputBuff;
                    check_meter_status();
                    last_max_value = strtod(nptr, &endptr);
                    // ---- Obtain min voltage from last window voltage:
                    strcpy(outputBuff, ":MEAS:VMIN?;*ESR?");
                    if (wtdts_gpib_debug) fprintf( stdout, "  --> '%s'\n", outputBuff );
                    wtdts_ptr->talk(outputBuff);
                    wtdts_ptr->listen(outputBuff, data_len, TMU_output_string_max_length); // Get values.
                    if (wtdts_results_debug) cout << "[get_results]: VMIN Output buffer is '" << outputBuff << "'." << endl;
                    nptr = outputBuff;
                    check_meter_status();
                    last_min_value = strtod(nptr, &endptr);
                    // ---- Obtain standard deviation voltage from last window voltage:
                    strcpy(outputBuff, ":MEAS:VSDEV?;*ESR?");
                    if (wtdts_gpib_debug) fprintf( stdout, "  --> '%s'\n", outputBuff );
                    wtdts_ptr->talk(outputBuff);
                    wtdts_ptr->listen(outputBuff, data_len, TMU_output_string_max_length); // Get values.
                    if (wtdts_results_debug) cout << "[get_results]: VSDEV Output buffer is '" << outputBuff << "'." << endl;
                    nptr = outputBuff;
                    check_meter_status();
                    last_stddev_value = strtod(nptr, &endptr);
                } // End of if (stored_measurement_type == TMU_Vwindow)...
            }
            check_meter_status();
	}   // !C3GInstalled
	else
	{
	    CTMU_meas_status *pstatus;
	    double           *preaddata;

            // Set the parameters for the wait and read commands:
	    C3GParameters[0].MeasurementTimeout = measurement_delay;
            C3GParameters[0].ReadType = 
	        (CTMU_read_type)(C3G_TOTAL_MEAN_READ |
		                 C3G_TOTAL_STDDEV_READ |
		                 C3G_TOTAL_MIN_READ | 
				 C3G_TOTAL_MAX_READ);

            // Do wait and read for direct or digital:
	    if (C3GParameters[0].ChanType == DIRECT_SE_CHAN)
	    {
	        if (ctmu_3g_wait (C3GChan, 1, C3GParameters, &pstatus))
	            return TMU_C3G_call_failed;
            	trigger_pending = FALSE;  // Trigger is no longer pending since we got response above
	        if (*pstatus != C3G_OK)
		    return TMU_gpib_timeout;
	        if (ctmu_3g_read (C3GChan, 1, C3GParameters, (void**)&preaddata))
	            return TMU_C3G_call_failed;
	    }
	    else
	    {
	        if (vx_tmu_wait (C3GChan, 1, C3GParameters, &pstatus))
	            return TMU_C3G_call_failed;
            	trigger_pending = FALSE;  // Trigger is no longer pending since we got response above
	        if (*pstatus != C3G_OK)
		    return TMU_gpib_timeout;
	        if (vx_tmu_read (C3GChan, 1, C3GParameters, (void**)&preaddata))
	            return TMU_C3G_call_failed;
	    }
	    
	    // Get the results:
	    last_average_value = preaddata[0];
	    last_min_value     = preaddata[2];
	    last_max_value     = preaddata[3];
	    
	    // Convert the results for the frequency measurement:
	    if (stored_measurement_type == TMU_frequency)
	    {
	        c3g_freq_pulse_num = 
		    (C3GParameters[0].MeasType == C3G_TI_UNSIGNED_1CH_MEAS) ?
		    C3GParameters[0].StopArmEdel + 1 : 
		    C3GParameters[0].StopArmEdel - C3GParameters[0].StartArmEdel;

		// The Freq min value corresponds to the TI max value and
		// vice versa!
                float ti_min_value = last_min_value;
		last_average_value = c3g_freq_pulse_num / last_average_value;    
		last_min_value     = c3g_freq_pulse_num / last_max_value;    
		last_max_value     = c3g_freq_pulse_num / ti_min_value;    
		if (C3GParameters[0].BlockSize == 1)    
		{
	            last_stddev_value = 0;
                    c3g_stddev_computed = TRUE;		
		}
		else
                   c3g_stddev_computed = FALSE;		
	    }
	    else
	    {
	        last_stddev_value = preaddata[1];
                c3g_stddev_computed = TRUE;		
	    }	
	    
	} // C3GInstalled    
    }   // Trigger was pending.

    // Compute C3G frequency stddev from raw data only if necessary:
    if (!c3g_stddev_computed &&
    	(type == TMU_jitter || type == TMU_jitter))
    {
	double *preaddata;
	
    	// Get the raw data first:
    	C3GParameters[0].ReadType = C3G_RAW_DATA_READ;
    	if (C3GParameters[0].ChanType == DIRECT_SE_CHAN)
    	{
    	    if (ctmu_3g_read (C3GChan, 1, C3GParameters,
    		(void**)&preaddata))
    		return TMU_C3G_call_failed;
    	}
    	else
    	    if (vx_tmu_read (C3GChan, 1, C3GParameters,
    		(void**)&preaddata))
    		return TMU_C3G_call_failed;

    	// Compute the standard deviation:
    	float sum = 0, diff;
    	unsigned samplenum = C3GParameters[0].BlockSize;
 
    	for (int i = samplenum; i; i--)
    	{
    	    diff = (c3g_freq_pulse_num / (float)(*preaddata++)) - last_average_value;
    	    sum += diff * diff;
    	}
 
    	last_stddev_value = sqrt (sum / (samplenum - 1));
        c3g_stddev_computed = TRUE;		
    }
 
    if (wtdts_results_debug) cout << "[get_results] " << "Type requested is " << type << endl;
    switch (type) {
        case TMU_average: measurement = last_average_value; break;
        case TMU_min:     measurement = last_min_value;     break;
        case TMU_max:     measurement = last_max_value;     break;
        case TMU_jitter:  measurement = last_stddev_value;  break;
        case TMU_std_dev: measurement = last_stddev_value;  break;
        case TMU_range:   measurement = last_max_value - last_min_value; break;
    }
    if (wtdts_results_debug) fprintf(get_execfp(IO_DD),"[get_results]: Raw measurement is %11.3fnS\n",measurement*1e9);
//---- Add Calibration:
    if (!C3GInstalled && (type == TMU_average || type == TMU_min || type == TMU_max))
        measurement = CalMeasureData(measurement);
    if (stored_measurement_type == TMU_Vwindow && last_min_value > TMU_max_threshold_voltage && last_max_value < TMU_min_threshold_voltage)
        last_request = TMU_no_trigger_happened;
    if (last_request != TMU_valid_request)
        measurement = TR_NO_FLOAT;
    value = (!EVt_CONNECTED_TO_TESTER) ? sim_value: measurement;
    if (wtdts_results_debug) fprintf(get_execfp(IO_DD),"[get_results]: Final value = %f\n", value * 1e9);
    if (!C3GInstalled) 
        check_meter_status();
    if (wtdts_results_debug) cout << "[get_results]: exiting. LRWNVN : " << last_request << endl;
    return(last_request);
} // get_results



//############################################################
//  setup_filter
//############################################################
int32 eVt_wtdts::setup_filter(boolean enable_filter, float min_limit, float max_limit) {
    if (C3GInstalled)
        return(TMU_valid_request);
    if (!obj_valid)
        return(TMU_object_not_valid);
    if (TR_DEBUG(GPIB_COMMAND, BIT_21, 0)) wtdts_gpib_debug = TRUE;
    last_request = TMU_valid_request;
    bzero(outputBuff, TMU_output_string_max_length);
    if (wtdts_gpib_debug) cout << "[setup_filter]: entering. LRWNVN : " << last_request << endl;
    if (enable_filter) {
        if (wtdts_gpib_debug) cout << "[setup_filter]: min limit: " << min_limit << " max limit: " << max_limit << endl;
        wtdts_ptr->talk("*CLS; :DISP:FILT ON");
        if (max_limit > TMU_maximum_filter || min_limit < TMU_minimum_filter || min_limit >= max_limit)
            last_request = TMU_invalid_filter_value;
        else {
            sprintf(outputBuff, ":DISP:FILT MIN %15.12f", min_limit);
            wtdts_ptr->talk(outputBuff);
            if (wtdts_gpib_debug) cout << "[setup_filter]: Filter minimum buffer sent is: " << outputBuff << endl;
            sprintf(outputBuff, ":DISP:FILT MAX %15.12f", max_limit);
            wtdts_ptr->talk(outputBuff);
            if (wtdts_gpib_debug) cout << "[setup_filter]: Filter maximum buffer sent is: " << outputBuff << endl;
        }
    }
    else wtdts_ptr->talk("*CLS; :DISP:FILT OFF");
    if (wtdts_gpib_debug) cout << "[setup_filter]: Before CMS. LRWNVN : " << last_request << endl;
    check_meter_status();
    if (wtdts_gpib_debug) cout << "[setup_filter]: exiting. LRWNVN : " << last_request << endl;
    wtdts_gpib_debug = FALSE;
    return(last_request);
} // setup_filter
//############################################################
//  check meter status
//############################################################
int32 eVt_wtdts::check_meter_status() {
    int32 code;
    char error_string[TMU_output_string_max_length]; bzero(error_string, TMU_output_string_max_length);
    if (wtdts_gpib_debug) cout << "[check_meter_status]: entering. LRWNVN : " << last_request << endl;
    if (last_request == TMU_valid_request) {
        if (wtdts_ptr->error(code, error_string, TRUE)) {
            last_request = TMU_gpib_error;
            if (wtdts_gpib_debug) cout << "[check_meter_status]: GPIB error found : " << error_string << endl;
        }
        if (wtdts_gpib_debug && last_request != TMU_valid_request) cout << "$$$$$$$$$$$$$$$$$ [check_meter_status]." << endl;
    }
    if (wtdts_gpib_debug) cout << "[check_meter_status]: exiting. LRWNVN : " << last_request << endl;
    return(last_request);
} // check_meter_status
//############################################################
//  load_calfile_into_object
//############################################################
int32 eVt_wtdts::load_calfile_into_object(boolean initialize_to_zero) {
boolean wtdts_cal_debug = FALSE;
    if (TR_DEBUG(GPIB_COMMAND, BIT_19, 0)) wtdts_cal_debug = TRUE;
    if (wtdts_cal_debug) {
        fprintf(get_execfp(IO_DD), "[load_calfile_into_object]: enterring. LRWNVN : %d\n", last_request);
        fprintf(get_execfp(IO_DD), "[load_calfile_into_object]: Test head number : %d\n" , actual_test_head);
    }
boolean failed_to_read = FALSE;
    if (!initialize_to_zero) {
FILE*   calfile = NULL;
char    file_path[192]; bzero(file_path, 192);
const char* file_name = NULL;
int     num_elements  = MAX_TMU_cal_factors;
int     load_elements = 0;
char*   env_ptr = getenv("CALFILES");

#if 0 || defined (VX6_TEMPNT)

        // For VX4 multisite we can have 2 cal factor records per channel.
	// The second one is for the intersite Tpd measurements, while
	// the first one is for everything else.
	// We need this check-list to mark if cal factors have been already
	// read for a particular channel so when a second record is found,
	// it can be placed into the array at an index greater that 1023.
boolean check_list[EVc_MAX_CTMUPINS];
        bzero (check_list, sizeof(check_list));
#endif

        if (env_ptr == NULL)
             strcpy(file_path, "/user/local/envision");  // Default name.
        else strcpy(file_path, env_ptr);                 // Read env variable.
        if (actual_test_head == 1)
             file_name = "CTMU_th1";
        else file_name = "CTMU_th2";
        strcat(file_path, "/");
        strcat(file_path, file_name);
        if (wtdts_cal_debug) fprintf(get_execfp(IO_DD),"[load_calfile_into_object]: File path : '%s'. File name '%s'\n", file_path,file_name);
        if (calfile  = fopen(file_path , "r")) {
int         CHANNEL = -1;
char        rdline[1024], *lp;
            while (1) {
                if (fgets(rdline,1024-1 ,calfile) == NULL) break;  // EOF
                lp = rdline;
                while (*lp) {
//------- Check for Channel Number
                    if (!strncmp(lp,"CHANNEL",7)) {
                        lp+= 7;
                        while (isspace(*lp)) lp++;
                        CHANNEL = atoi(lp);
#if 0 || defined (VX6_TEMPNT)

			if (check_list[CHANNEL])
			// A-ha! We have a second record for intersite Tpds.
			    CHANNEL += 1024;
			else
			// Mark the first record for the channel in the list:    
			    check_list[CHANNEL] = TRUE;
#endif
                        while (!isspace(*lp)) lp++;
                        while (isspace(*lp)) lp++;
                        TMU_cal_factors.CVLR[CHANNEL] = atof(lp);
                        while (!isspace(*lp)) lp++;
                        while (isspace(*lp)) lp++;
                        TMU_cal_factors.CVLF[CHANNEL] = atof(lp);
                        while (!isspace(*lp)) lp++;
                        while (isspace(*lp)) lp++;
                        TMU_cal_factors.CVHR[CHANNEL] = atof(lp);
                        while (!isspace(*lp)) lp++;
                        while (isspace(*lp)) lp++;
                        TMU_cal_factors.CVHF[CHANNEL] = atof(lp);
                        while (!isspace(*lp)) lp++;
                        while (isspace(*lp)) lp++;
                        TMU_cal_factors.CVHPWP[CHANNEL] = atof(lp);
                        while (!isspace(*lp)) lp++;
                        while (isspace(*lp)) lp++;
                        TMU_cal_factors.CVHPWM[CHANNEL] = atof(lp);
                        while (!isspace(*lp)) lp++;
                        while (isspace(*lp)) lp++;
                        TMU_cal_factors.CVLPWP[CHANNEL] = atof(lp);
                        while (!isspace(*lp)) lp++;
                        while (isspace(*lp)) lp++;
                        TMU_cal_factors.CVLPWM[CHANNEL] = atof(lp);
                        while (!isspace(*lp)) lp++;
                        while (isspace(*lp)) lp++;
                        TMU_cal_factors.RISE[CHANNEL] = atof(lp);
                        while (!isspace(*lp)) lp++;
                        while (isspace(*lp)) lp++;
                        TMU_cal_factors.FALL[CHANNEL] = atof(lp);
                        while (!isspace(*lp)) lp++;
                        while (isspace(*lp)) lp++;
                        TMU_cal_factors.POGO[CHANNEL] = atof(lp);
                        while (!isspace(*lp)) lp++;
                        while (isspace(*lp)) lp++;
                        continue;
                    }
//------- Check for EXTERNAL FACTORS
                    if (!strncmp(lp,"EXTERNAL FACTORS",16)) {
                        lp+= 16;
                        while (isspace(*lp)) lp++;
                        TMU_cal_factors.DTS_ext_vals.TPDpp    = atof(lp);
                        while (!isspace(*lp)) lp++;
                        while (isspace(*lp)) lp++;
                        TMU_cal_factors.DTS_ext_vals.TPDnn    = atof(lp);
                        while (!isspace(*lp)) lp++;
                        while (isspace(*lp)) lp++;
                        TMU_cal_factors.DTS_ext_vals.TPDpn    = atof(lp);
                        while (!isspace(*lp)) lp++;
                        while (isspace(*lp)) lp++;
                        TMU_cal_factors.DTS_ext_vals.TPDnp    = atof(lp);
                        while (!isspace(*lp)) lp++;
                        while (isspace(*lp)) lp++;
                        TMU_cal_factors.DTS_ext_vals.TTp_ch1  = atof(lp);
                        while (!isspace(*lp)) lp++;
                        while (isspace(*lp)) lp++;
                        TMU_cal_factors.DTS_ext_vals.TTn_ch1  = atof(lp);
                        while (!isspace(*lp)) lp++;
                        while (isspace(*lp)) lp++;
                        TMU_cal_factors.DTS_ext_vals.PWp_ch1  = atof(lp);
                        while (!isspace(*lp)) lp++;
                        while (isspace(*lp)) lp++;
                        TMU_cal_factors.DTS_ext_vals.PWn_ch1  = atof(lp);
                        while (!isspace(*lp)) lp++;
                        while (isspace(*lp)) lp++;
                        TMU_cal_factors.DTS_ext_vals.PER_ch1  = atof(lp);
                        while (!isspace(*lp)) lp++;
                        while (isspace(*lp)) lp++;
                        TMU_cal_factors.DTS_ext_vals.FRQ_ch1  = atof(lp);
                        while (!isspace(*lp)) lp++;
                        while (isspace(*lp)) lp++;
                        TMU_cal_factors.DTS_ext_vals.TTp_ch2  = atof(lp);
                        while (!isspace(*lp)) lp++;
                        while (isspace(*lp)) lp++;
                        TMU_cal_factors.DTS_ext_vals.TTn_ch2  = atof(lp);
                        while (!isspace(*lp)) lp++;
                        while (isspace(*lp)) lp++;
                        TMU_cal_factors.DTS_ext_vals.PWp_ch2  = atof(lp);
                        while (!isspace(*lp)) lp++;
                        while (isspace(*lp)) lp++;
                        TMU_cal_factors.DTS_ext_vals.PWn_ch2  = atof(lp);
                        while (!isspace(*lp)) lp++;
                        while (isspace(*lp)) lp++;
                        TMU_cal_factors.DTS_ext_vals.PER_ch2  = atof(lp);
                        while (!isspace(*lp)) lp++;
                        while (isspace(*lp)) lp++;
                        TMU_cal_factors.DTS_ext_vals.FRQ_ch2  = atof(lp);
                        continue;
                    }
                    lp++;
                }
            }
            fclose(calfile);
        }
        else {
	    if (tr_sp->execute_mode == EVx_USING_HW)
            fprintf(get_execfp(IO_DD),"Failed to open TMU calfile. Loading defaults...\n");
            failed_to_read = TRUE;
            TMU_cal_factors.DTS_ext_vals.TPDpp    = 0.0;
            TMU_cal_factors.DTS_ext_vals.TPDnn    = 0.0;
            TMU_cal_factors.DTS_ext_vals.TPDpn    = 0.0;
            TMU_cal_factors.DTS_ext_vals.TPDnp    = 0.0;
            TMU_cal_factors.DTS_ext_vals.TTp_ch1  = 0.0;
            TMU_cal_factors.DTS_ext_vals.TTn_ch1  = 0.0;
            TMU_cal_factors.DTS_ext_vals.PWp_ch1  = 0.0;
            TMU_cal_factors.DTS_ext_vals.PWn_ch1  = 0.0;
            TMU_cal_factors.DTS_ext_vals.PER_ch1  = 0.0;
            TMU_cal_factors.DTS_ext_vals.FRQ_ch1  = 0.0;
            TMU_cal_factors.DTS_ext_vals.TTp_ch2  = 0.0;
            TMU_cal_factors.DTS_ext_vals.TTn_ch2  = 0.0;
            TMU_cal_factors.DTS_ext_vals.PWp_ch2  = 0.0;
            TMU_cal_factors.DTS_ext_vals.PWn_ch2  = 0.0;
            TMU_cal_factors.DTS_ext_vals.PER_ch2  = 0.0;
            TMU_cal_factors.DTS_ext_vals.FRQ_ch2  = 0.0;
        }
    }  // ----->> if (!initialize_to_zero)
    if (failed_to_read || initialize_to_zero)
        for (int index = 0; index < MAX_TMU_cal_factors; index++)  {
            TMU_cal_factors.CVLR[index]   = 0.0;
            TMU_cal_factors.CVLF[index]   = 0.0;
            TMU_cal_factors.CVHR[index]   = 0.0;
            TMU_cal_factors.CVHF[index]   = 0.0;
            TMU_cal_factors.CVHPWP[index] = 0.0;
            TMU_cal_factors.CVHPWM[index] = 0.0;
            TMU_cal_factors.CVLPWP[index] = 0.0;
            TMU_cal_factors.CVLPWM[index] = 0.0;
            TMU_cal_factors.RISE[index]   = 0.0;
            TMU_cal_factors.FALL[index]   = 0.0;
            TMU_cal_factors.POGO[index]   = 0.0;
            TMU_cal_factors.LdBd[index]   = 0.0;
        }
    return(last_request);
} // eVt_wtdts::load_calfile_into_object
//############################################################
//  process_returned_array
//############################################################
int32 eVt_wtdts::process_returned_array(int number_of_points, char* output_buffer, float* array) {
boolean debug_pra = FALSE;
    if (TR_DEBUG(GPIB_COMMAND, BIT_22, 0)) debug_pra = TRUE;
int16 size_of_count_word = output_buffer[1] - '0';
    if (debug_pra) fprintf(get_execfp(IO_DD),"[process_returned_array]: Size of count word: %d\n",size_of_count_word );
    if (output_buffer[0] != '#' || size_of_count_word < 1 || size_of_count_word > 9) {
        if (debug_pra) fprintf(get_execfp(IO_DD),"[process_returned_array]: ABORTING.  Cannot process response\n");
        return(1);
    }
char small_buff[10]; bzero(small_buff, 10);  // Max number needed is a count of 1 million or 6 bytes.
    memcpy(small_buff, output_buffer + 2, size_of_count_word);
short bytes_per_value = 4;
int32 number_of_returned_values = atoi(small_buff) / bytes_per_value;  // Convert to integer.
    if (debug_pra) fprintf(get_execfp(IO_DD),"[process_returned_array]: Number of returned values: %d\n",number_of_returned_values);
//---- Restrict samples processed to only what was requested:
    if (number_of_returned_values < number_of_points)
        number_of_points = number_of_returned_values;
    if (debug_pra) fprintf(get_execfp(IO_DD),"[process_returned_array]:  Number of points: %d\n",size_of_count_word );
    for (int32 counter = 0; counter < (number_of_points * bytes_per_value) + 2 + size_of_count_word; counter++) {
        if (debug_pra) fprintf(get_execfp(IO_DD),"[process_returned_array]: Raw array: Index = %3d,  Char is (0x%2x):'%c'.\n", counter, output_buffer[counter] & 0xff, output_buffer[counter]);
        output_buffer[counter] = output_buffer[counter + 2 + size_of_count_word];
    }

#ifndef	LINUX_TARGET
	//
	//	dts instruments use a little endian processor and it shows here
	//	only need to byte swap for Big Endian workstations
	//

//---- reverse order of bytes:
    for (int32 swap_counter = 0; swap_counter < number_of_points; swap_counter++)  {
char    temp = output_buffer[(swap_counter * bytes_per_value) + 0];
        output_buffer[(swap_counter * bytes_per_value) + 0] = output_buffer[(swap_counter * bytes_per_value) + 3];
        output_buffer[(swap_counter * bytes_per_value) + 3] = temp;
        temp = output_buffer[(swap_counter * bytes_per_value) + 1];
        output_buffer[(swap_counter * bytes_per_value) + 1] = output_buffer[(swap_counter * bytes_per_value) + 2];
        output_buffer[(swap_counter * bytes_per_value) + 2] = temp;
    }
#endif

char* char_ptr = &output_buffer[0];
    for (int32 sample_counter = 0; sample_counter < number_of_points; sample_counter++)  {
        array[sample_counter] = *((float*)char_ptr);
        if (debug_pra) fprintf(get_execfp(IO_DD),"[process_returned_array]: sample %d is %10.6g\n", sample_counter,array[sample_counter]);
        char_ptr += sizeof(float);
    }
    return(0);
} // process_returned_array

  
