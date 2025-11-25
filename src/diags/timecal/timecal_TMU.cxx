////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2005 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//
// Author: Michael P. Bruno
// Module: timecal_TMU.cxx
// Created: February 10, 2005
// Description:
//              Functions for calibrating the TMU.
// History:
//
//            050210  -mpb- Created from VX6 file.
//            050524  -mpb- SPR 100431 - Start porting code over from VX4.
//            060106  -par- rewrite for FXTMU
//
////////////////////////////////////////////////////////////////////////////////////

#if !defined(TIMECAL_HXX)
#endif

#if !defined(TIMECAL_TMU_HXX)
#include <timecal_TMU.hxx>
#endif

#if !defined(TIMECAL_DATA_HXX)
#endif

#if !defined(VFILE_HXX)
#endif

#if !defined(EVM_TMU_HXX)
#endif

#if !defined(TESTSCAPE_OBJ_HXX)
#endif

#include <verilogSim.hxx>

#if !defined(DIAGUTIL_HXX)
#endif

#if !defined(_FXTMU_CALIBRATION_HXX_)
#endif

#if !defined(_TMUUTIL_HXX_)
#include "TmuUtil.hxx"
#endif

#if !defined(diagOpVar_hxx)
#include "diagOpVar.hxx"
#endif
#include <evIterator.hxx>

#define MUX_MODE_SUPPORTED (1)

// This is the order that slots appear (within a crate) when you step through
// the tester pins sequentially.
const unsigned int slotlookup[8] =  { 16, 18, 15, 19, 14, 20, 13, 21 };

// Macros to calculate the tester crate and slot number for a given digital
// pin.  These are correct for both FX1 and HD pins.  It does require the use
// of a lookup table (above), and the "clip" macro is used to ensure we don't
// overrun the array.
#define clip(a)       ( (a) < 0 ? 0 : ((a) > 7 ? 7 : (a)) )
#define GETTMUCRATE(pin) ( (((pin)*8) / 1024) % 4 )
#define GETTMUSLOT(pin)  ( slotlookup[ clip(((pin)/16) % 8) ] +  \
							(32*GETTMUCRATE(pin)) )
#define GETOVISLOT(pin)  ( 2 + 32*GETTMUCRATE(pin))

// These are the "base" test ID's used in timing cal.  The low-order 11 bits
// are reserved for use by the datalogger (for slot / chan numbering, etc.).
// The values were also chosen so they won't overlap with test ID's used in
// FXTMP direct path DC cal; see FXTMU_Calibration.cxx.
// Any changes here also updates to /vobs/src/diags/reporting/diagRegistry.hxx.


enum {
   RO_WVFM = 0,    // Return to one waveform
   RZ_WVFM = 1,    // Return to zero waveform
};
const unsigned int CAL_TEST_ID     = 40000000;
const unsigned int TED_TEST_ID     = 41000000;
const unsigned int MUX_TEST_ID     = 42000000;
const unsigned int VERIFY_TEST_ID  = 43000000;

//#define DEBUG_OUTPUT
enum { Rising, Falling, RisingFalling_Count };


EVc_TMU_CalClass::
EVc_TMU_CalClass(EVc_PinAttrs &pin_attrs,
                 EVc_TCalPrims &tcal_prims,
                 EVc_TPTCalClass &tp_ptr,    //Pointer to TP object
                 EVc_TCalDataClass &data_ptr,
                 CalDLOG *dlog) :
   EVc_TimeCal(pin_attrs, tcal_prims, dlog),  //Initilization of base class member
   LBTP(tp_ptr),
   TCalData(data_ptr),
   CalPins(pin_attrs.EVc_CalPins()),
   CompositePins(pin_attrs.EVc_CompositePins()),
   CTMU_result(TRUE),
   DirectPathChecker_result(TRUE)
{
   //
   // Initialize all data arrays
}

//
// Configure this pin to receive signal from the TP
// SPR 126479:  Replaced write_int() calls with the appropriate ETICs, so we
// get the necessary polling of the hardware busy flag.
void EVc_TMU_CalClass::
SetupPin(EV_Pgid temp_pin, boolean term)
{
   if (term)
   {
      // TR_NO_FLOAT means do not change that level.
      // vil, vih, vol, voh, iol, iolRange, ioh, iohRange, vref, tcl, tch
      levels(temp_pin, 1.5, TR_NO_FLOAT,  1.5,  1.5,
         TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT,
         ev_ts->DynamicConfig.LimPETCL_Lo, ev_ts->DynamicConfig.LimPETCH_Hi);
      // EVt_delay forces polling of the hardware busy bit (TTDLY), says Mark Deome.
      EVt_delay(0.0001, NULL, __FILE__, __LINE__);
      pin_mode(temp_pin, EV_DRIVER_NC, EV_STROBE_NC, DRIVE_LOW_NO_LOAD, __FILE__, __LINE__, FALSE );//sets PEMODE register
      EVt_delay(0.0001, NULL, __FILE__, __LINE__);

   }
   else
   {
      levels(temp_pin, 0.0, TR_NO_FLOAT, -1.0, -1.0,
         TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT,
         ev_ts->DynamicConfig.LimPETCL_Lo, ev_ts->DynamicConfig.LimPETCH_Hi);
      EVt_delay(0.0001, NULL, __FILE__, __LINE__);
      pin_mode(temp_pin, EV_DRIVER_NC, EV_STROBE_NC, NO_TERMINATION, __FILE__, __LINE__, FALSE );//sets PEMODE register
      EVt_delay(0.0001, NULL, __FILE__, __LINE__);
   }

}


static void setCalValues(
	TMU_CalValues& calValues,
	unsigned int tmu,
	unsigned int input,
	unsigned int mode,
	unsigned int channel,
	double value)
{
	if ((tmu < 4)  && (input < TMUInput_Count) && (mode < TMUEdgeMode_Count) && (channel < PINS_PER_TPA)) {
		calValues.digital_input[tmu][input][mode][channel] = value;
	}
	else {
	    printf("Warning:  tmu calValues array index out of range\n");
		calValues.digital_input[tmu][input][mode][channel] = TR_NO_FLOAT;
	}
}

static void setupPattern()
{
   // Setup Composite Pulse Pattern for TPCAL board.
   write_int(CPATM1,  -1, 0x5055); // set stop on  address, ignore fail by address, trigger on address
   write_int(CPAIFA, -1, 0x12);    //ignore fail address = 0x12 (18 decimal)
   write_int(CPASOA, -1, 0x12);    //stop address = 0x12 (18 decimal)
   write_int(CPAFTA, -1, 0x10);    //trigger address = 0x12 (18 decimal)
   write_int(IGSTART, -1, CPM_first);

   // SPR 122246:  Seq start addr must be on modulo 8 boundary for FXHD cards.
   tr_write_int(DPASTR, ~0, 0x10, 0);  //Write DPM start address
   tr_write_int(SQSA, ~0, 0x80000000, 0);
   tr_write_int(SQSO, ~0, 0x0, 0);
   tr_write_int(SQCN, ~0, 0x00130010, 0);
   // SPR 122246:  Seq start addr must be on modulo 8 boundary for FXHD cards.
   tr_write_int(SQST, ~0, 0x10, 0);
   tr_write_int(CPATM1, ~0, 0x4, 0);
   //
   // Perform measurement on individual channels / comparators

}

static void setupLevels(EV_Pgid CompositePins)
{
	levels(CompositePins, 0.0, 3.0, -1.0, -1.0, 0, 0, 0, 0, 0,
		ev_ts->DynamicConfig.LimPETCL_Lo, ev_ts->DynamicConfig.LimPETCH_Hi);
   EVt_delay(0.0001, NULL, __FILE__, __LINE__);
}


//
// TMU Cal Factor equations
//
// Start Reference is Channel 0 VOH rising edge into the start input
// Stop Reference is also Channel 0 VOH rising edge into the stop input
// Reference measurement is an uncalibrated measurement between the Start Reference and the Stop Reference
// Start Cal Reference is the Cal Factor for the Start Reference
// Stop Cal Reference is the Cal Factor for the Stop Reference
// Raw Measurement is the uncalibrated result from the TMU
// Start Cal is the Cal Factor for the Start Input (whatever it is)
// Stop Cal is the Cal Factor for the Stop Input

// Equation used to generate calibrated measurements:
//     Calibrated measurement = Raw Measurements + Stop Cal Factor - Start Cal Factor
//
// Note: Measurements in cal should come out to 0, because they are measuring the same input waveform.
// Hence these equations = 0
// 0 = Reference Measurement + Stop Cal Reference - Start Cal Reference
// 0 = Raw Measurement + Stop Cal Reference - Start Cal
// 0 = Raw Measurement + Stop Cal - Start Cal Reference
//
// Stop Cal Reference = Start Cal Reference - Reference Measurement
// Start Cal = Raw Measurement + Stop Cal Reference

// Stop Cal = Start Cal Reference - Raw Measurement
// Start Cal = Raw Measurement + Start Cal Reference - Reference Measurement
// Now define Start Cal Reference = 0
//
// Stop Cal = -Raw Measurement
// Start Cal = Raw Measurement - Reference Measurement


boolean EVc_TMU_CalClass::
Execute()
{
   const int REPEAT_COUNT = 100;
   double tp_lengthOffset = 0;                // TP Length
   ev_multi_float measurements;
   EV_Pgid temp_pin;
   double measured_value = 0;
   int32 tmu;
   int32 channel;
   int32 status(0);
   int32 errval, *errptr = &errval;
   int32 mode;
   int32 refchan[TMU_Board_Count] = {-1, -1, -1, -1}; // Each crate has its own reference channel
   int32 input = 0;
   int32 repeat_count = REPEAT_COUNT;
   int32 repeat_index;
   double repeat_min = TR_NO_FLOAT;
   double repeat_max = TR_NO_FLOAT;
   double repeat_accum = 0;
   double repeat_data[2048];
   double ref_measurement = TR_NO_FLOAT; // Used to normalize start to stop inputs.
   // Define the boundaries of PECHD upper and lower channel banks
   // (tester-wide, not per board).
   const unsigned int MAX_HD_LOWER_PIN =  511;
   const unsigned int MAX_HD_UPPER_PIN = 1023;
   bool channelFailed = false;

   // SPR 124182 -- check for legal TMU configuration
   get_tmu_config(calValues.installedTMU);
   if (! check_tmu_config(calValues.installedTMU))
   {
	  printf ("\nFXTMU Calibration: Illegal TMU configuration.\n\n");
	  return CTMU_result;
   }

   if (diagUseHW() || (TR_DEBUG(TIMING_CAL, BIT_21, FALSE)))
   {
      status = EVm_InitTMU();
      if (status ==  MSD_UNSUPPORTED_HW) // CTMU not found
         return CTMU_result;
#if 0
      EVm_SetTMUNominalCalFactors(); // Be sure to run cal with uncalibrated TMUs
#endif
      //
      // Get board revisions, etc.
      EVm_ReadBoardInfo(calValues.board_SN, calValues.board_rev, calValues.board_partNum, calValues.board_version);
   }
   else
   {
      sprintf (calValues.board_SN[0], "DEADBEEF");
   }
   DLOG->SetTestTitle("tmu_cal: Timing Cal");
   DLOG->DLOGflt.setDisplayType(SlotChanDisplay);
   DLOG->DLOGflt.setErrorPresent();
   DLOG->DLOGflt.setChansPerSlot(128);

   //
   // configure pin modes, levels, timing
   LBTP.EVc_SetupCompositePulse();  //Set up modes of all pins defined in CompositePins to produce the composite pulse.
   LBTP.EVc_LoadCompositeTiming(0, -1, TRUE);  //Load timing for composite pulse on all pins using cal factors.
   pin_mode(CompositePins, EV_DRIVER_NC, EV_STROBE_MASK, LOAD_OFF_PIN, __FILE__, __LINE__, FALSE );
   setupLevels(CompositePins);

   //
   setupPattern();

   double period = TCalPrims.GetData(EVc_Period);
   // Calculate the expected location of the composite wvfm falling edge with
   // respect to the rising edge.  Rising edge is at 25% of period, falling
   // edge is at 75% of period, so the rise-to-fall delay is 1/2 period.
   double falling_edge_delay = (period * 0.5);

    EV_Pgid start_chan_res = 0;
    EV_Pgid stop_chan_res = 0;
    EV_Pgid channel_res = 0;
    EV_Pgid crate_ref_res[TMU_Board_Count] = {-1, -1, -1, -1};
    evPinIterator   pinLoop(CompositePins);

   // Each crate can have its own TMU. Loop over each TMU and measure all channels
   // which can be routed to that TMU.
   for (tmu = 0; tmu < TMU_Board_Count; tmu++) // Loop over multiple TMUs
   {
      if (!calValues.installedTMU[tmu])      // Check to see if this TMU is installed
	 continue;

	  refchan[tmu] = -1;   // undefined

	  printf("TMU %d\n", tmu);
	  // SPR 123136:
	  // PECHD upper channels are non-consecutive; for example, channel 511 is
	  // in crate 3, while channel 512 is in crate 0.  Therefore, to ensure
	  // the right channels are connected to the right TMU, we need to execute
	  // the channel loop twice; once for each PEC-HD pin bank.
	  for (unsigned int hdBank=0; hdBank < 2; hdBank++)
	  {
			// define the range of channels to be calibrated for each TMU board;
			int tmu_first_chan, tmu_last_chan;
			if (hdBank == 0) {
				switch (tmu) {
				case 0: tmu_first_chan =   0; tmu_last_chan = PINS_PER_TPA; break;
				case 1: tmu_first_chan = 128; tmu_last_chan = 256; break;
				case 2: tmu_first_chan = 256; tmu_last_chan = 512; break;
				case 3: tmu_first_chan = 384; tmu_last_chan = 512; break;
				default: printf ("should never happen\n");
				}
			}
			else {    // hdBank == 1
				switch (tmu) {
				case 0: tmu_first_chan =   0; tmu_last_chan =    0; break;
				case 1: tmu_first_chan = 640; tmu_last_chan =  768; break;
				case 2: tmu_first_chan = 768; tmu_last_chan = PINS_PER_TPA; break;
				case 3: tmu_first_chan = 896; tmu_last_chan = PINS_PER_TPA; break;
				default: printf ("should never happen\n");
				}
			}
		pinLoop.Start();
		if(tmu_first_chan)
		{
			for(int i = 0; i < tmu_first_chan; i++)
			{
				 if (!PinToCal(i)) {
					 continue;
				 }
				 pinLoop.Next();
			}
		}
		for (channel = tmu_first_chan; channel < tmu_last_chan; channel++)    // Loop over channels
		{
		 if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE; // Check for reset

		 if (!PinToCal(channel)) {
			 continue;
		 }
		 channel_res = pinLoop.Next();

		 if ((channel % 16) == 0) {
			// progress indicator
			printf("slot %3d\n", GETTMUSLOT(channel));
		 }
		 channelFailed = false;

		 //
		 // Loop over modes (VOHr, VOHf, VOLr, VOLf)
		 for (mode = 0; mode < TMUEdgeMode_Count; mode++)
		 {
			//
			// Loop over inputs (start / stop)
			for (input = 0; input < TMUInput_Count; input++)
			{
				// select the reference channel for these measurements
				// SPR 123136:  Reference channel is always the first channel in
				// each crate, regardless of PECHD upper/lower bank.  In other
				// words, it will always be 0, 128, 256, or 384.
				if (refchan[tmu] == -1) {
					 refchan[tmu] = (channel % (MAX_HD_LOWER_PIN+1));
					 crate_ref_res[tmu] = channel_res;
				 }

			   status = MSD_OK;
			   int samples = 1;
			   MSD_TMU_INPUT meas_comparator, start_comp, stop_comp, ref_comparator = MSD_TMU_CMPHI_INPUT;
			   MSD_TMU_EDGE meas_edge, start_edge, stop_edge, ref_edge = MSD_TMU_RISING_EDGE;
			   int32 start_chan, stop_chan;
			   switch (mode)
			   {
			  case 0: meas_comparator = MSD_TMU_CMPHI_INPUT; // VOH Rising
				 meas_edge = MSD_TMU_RISING_EDGE;
				 break;
			  case 1: meas_comparator = MSD_TMU_CMPHI_INPUT; // VOH Falling
				 meas_edge = MSD_TMU_FALLING_EDGE;
				 break;
			  case 2: meas_comparator = MSD_TMU_CMPLO_INPUT; // VOL Rising
				 meas_edge = MSD_TMU_RISING_EDGE;
				 break;
			  case 3: meas_comparator = MSD_TMU_CMPLO_INPUT; // VOL Falling
				 meas_edge = MSD_TMU_FALLING_EDGE;
				 break;
			   }
			   //
			   // Configure which input we are measuring, and which is being used as a reference
			   if (input == TMUInput_Start)
			   {
				  start_chan = channel;
				  stop_chan = refchan[tmu];
				  start_chan_res = channel_res;
				  stop_chan_res = crate_ref_res[tmu];
				  start_edge = meas_edge;
				  stop_edge = ref_edge;
				  start_comp = meas_comparator;
				  stop_comp = ref_comparator;
			   }
			   else if (input == TMUInput_Stop)
			   {
				  start_chan = refchan[tmu];
				  stop_chan = channel;
				  start_chan_res = crate_ref_res[tmu];
				  stop_chan_res = channel_res;
				  start_edge = ref_edge;
				  stop_edge = meas_edge;
				  start_comp = ref_comparator;
				  stop_comp = meas_comparator;
			   }
			   else
			  printf ("Error: Unknown input\n"); // Should never happen

			  SetupPin (TCH(channel), TRUE);    // Setup Channel for mode
			  if ((ev_ts->UserConfig.FX_BoardChan_Map[channel] == EVb_PECFXHV)) {
					  // Settling time needed for PEC-HV levels.  SPR 117776.
					  EVt_delay(30e-3, NULL, __FILE__, __LINE__);
				   }
			   //
			   // Repeatability test
			   repeat_min = TR_NO_FLOAT;
			   repeat_max = TR_NO_FLOAT;
			   repeat_accum = 0;
			   repeat_index = 0;
			   for (int index = 0; index < repeat_count; index++)
			  repeat_data[index] = TR_NO_FLOAT;

			   if (TR_DEBUG(TIMING_CAL, BIT_9, FALSE))
			  repeat_count = REPEAT_COUNT;
			   else if (input == TMUInput_Start && mode == TMUEdgeMode_VOHr && channel == refchan[tmu])
			  repeat_count = 100; // the reference measurement is important, lets take a few samples
			   // to get the variability down
			   else
			  repeat_count = 20;

			   for (int repeat = 0; repeat < repeat_count; repeat++)
			   {
			  if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE; // Check for reset
			  DLOG->HaltOnTest ("Before TMU Measurement");
			  if (diagUseHW() || (TR_DEBUG(TIMING_CAL, BIT_21, FALSE)))
			  {
				 //
				 // Take measurement
				 status |= EVm_SelectTMUInput(MSD_TMU_PIN_INPUT);
				 status |= EVm_SetTMUDelayMeasure(stop_chan_res, start_chan_res,
								  start_edge,   // Start Edge
								  stop_edge,    // Stop Edge
								  samples,      // Sample Count
								  start_comp,   // Start comparator
								  stop_comp);   // Stop comparator
				 // Implied arming parameters are MSD_TMU_RISING_EDGE & TR_NULL_PIN
				 status |= EVm_SetTMUArm(MSD_TMU_ARM_IMMEDIATELY, FALSE);
				 status |= EVm_TMUStart();
				 tr_read_int(TPA_0, TSSMODE, ~0, 0);
				 TCalPrims.EVc_CalAction(EVc_StartPat);
				 status |= EVm_TMUWait(50e-3);
				 if (!status)
					 status |= EVm_GetTMUMeasurements(TCH(channel), &measurements);
				 tr_write_int(TSSMODE, ~0, 0x82, 0);  //Stop tester loop
				 TCalPrims.EVc_CalAction(EVc_StopPat);
				 //Retry added for robustness (SPR169852)
				 if(status)
				 {
				      status = 0;
				      status |= EVm_TMUStart();
				      tr_read_int(TPA_0, TSSMODE, ~0, 0);
				      TCalPrims.EVc_CalAction(EVc_StartPat);
				      status |= EVm_TMUWait(50e-3);
				      status |= EVm_GetTMUMeasurements(TCH(channel), &measurements);
				      tr_write_int(TSSMODE, ~0, 0x82, 0);  //Stop tester loop
				      TCalPrims.EVc_CalAction(EVc_StopPat);
				 }
				 
			  }
			  else
			  {  // Simulation mode values
				 measurements = ((channel % 64) * 25e-12) + (mode * 5e-12) + ((mode == 1 || mode == 3) ? falling_edge_delay : 0);
			  }
			  //
			  // Add one pulse width to falling edge modes
			  if ((mode == TMUEdgeMode_VOHf) || (mode == TMUEdgeMode_VOLf))
				 if ((float)measurements < 0) // This should be deterministic when we go to CPU ARM mode
				measurements += falling_edge_delay;
				 else
				measurements -= falling_edge_delay;
			  //
			  // Track repeatability data
			  repeat_min = EVc_Min (repeat_min, measurements);
			  repeat_max = EVc_Max (repeat_max, measurements);
			  repeat_accum += measurements;
			  repeat_index++;
			  repeat_data[repeat] = measurements;
			   }
			   //
			   // Check measurement for validity
			   if (status)
			   {
				  // print error message
				  printf ("*** Error: FXTMU Calibration: TMU Driver failure %d: channel=%d mode=%s\n",
					  status, channel, mode_names[mode]);
				  if (channel == refchan[tmu]) // If channel failed and this is the reference channel, reset it to -1
				  {
					 printf("resetting reference channel for tmu %d to -1\n", tmu);
					 refchan[tmu] = -1;
				  }
				  ctmu_fail_bucket[channel] = TRUE;
				  FailBucket(channel, TRUE);
				  CTMU_result = FALSE;
				  DLOG->HaltOnError("Timing Calibration -- Halt On Error in TMU Calibration");
				  channelFailed = true;
				  //DLOG->SetPinFail(channel);
				  // Do _NOT_ skip the datalogging; it has valuable debug info.
			   }
			   if (TR_DEBUG(TIMING_CAL, BIT_9, FALSE)) {
					  double sum_of_squares = 0.0;
					  double stdev = 0.0;
					  double average = (repeat_accum / repeat_index);
					  for (int i = 0; i < repeat_count; i++) {
						 sum_of_squares = sum_of_squares +
							(repeat_data[i] - average) * (repeat_data[i] - average);
					  }
					  if ((repeat_count > 1) && (sum_of_squares >= 0)) {
						 stdev = sqrt(sum_of_squares/(repeat_count-1));
					  }
					  else {
						 stdev = 0.0;
					  }

			  printf ("TMU %d delay repeatability refchan=%d channel=%d %s mode=%s min=%fnS max=%fnS avg=%fnS spread=%fnS stdev=%fns\n",
				  tmu, refchan[tmu], channel, input_names[input], mode_names[mode],
				  (float)repeat_min*1e9, (float)repeat_max*1e9, (float)average*1e9,
				  (float)(repeat_max - repeat_min)*1e9,
							  (float)stdev*1e9);
				   }

			   if (repeat_index > 1)
			  measurements = repeat_accum / repeat_index;

	// Debug outputMSD_OK
//	   printf ("TMU delay measurement TMU=%d refchan=%d channel=%d %s mode=%s measurement=%f nS\n",
//			       tmu, refchan[tmu], channel, input_names[input], mode_names[mode],
//			       (float)measurements * 1e9);

			   if (input == TMUInput_Start && mode == TMUEdgeMode_VOHr && channel == refchan[tmu])
			  ref_measurement = measurements;

			   if (input == TMUInput_Stop && mode == TMUEdgeMode_VOHr && channel == refchan[tmu])
			  measurements = ref_measurement;

			   // Subtract off TPCAL Length to align signals at the connector
			   tp_lengthOffset = TCalData.GetData(EVc_TP_LengthOffset, stop_chan) -
			  TCalData.GetData(EVc_TP_LengthOffset, start_chan);

			   if (channelFailed == true)
			   {
				  setCalValues(calValues, tmu, input, mode, channel, TR_NO_FLOAT);
			   }
			   else if (input == TMUInput_Start)
			   {
				  setCalValues(calValues, tmu, input, mode, channel, (float) measurements - ref_measurement + tp_lengthOffset);
			   }
			   else
			   {
				  setCalValues(calValues, tmu, input, mode, channel, (-1 * (float)measurements) - tp_lengthOffset);
			   }
				   // Add the nominal cal value offset, dependent on PEC board
				   // type, in the same way as done in TMU_CalValues::setNominalCalValues().
				   // If we don't do this, then user program TMU measurements (and
				   // also tmu_vrf) will be off by that many nsec.
				   // SPR 121553:  loosen limits to improve Cpk
				   double nominal    = calValues.getNominal(ev_ts->TesterHWConfig.tester_config.FX_BoardChan_Map[channel]);
				   double low_limit  = nominal - 40.0e-09;
				   double high_limit = nominal + 40.0e-09;
				   if (! channelFailed)
				   {
					   setCalValues(calValues, tmu, input, mode, channel, calValues.digital_input[tmu][input][mode][channel] + nominal );
				   }

			   //
			   // See if measurement is in range
			   char buffer[256];

				   // Reset the test ID for each channel, to facilitate analysis of STDF
				   // data.  All PEC channels should perform the same, statistically, wrt
				   // the TMU.  Each of the 8 per-channel measurements (2 inputs X
				   // 4 modes) will have unique test ID's.  Test ID's are shifted
				   // left (at least) 11 bits, to allow room for the datalogger's
				   // unique test ID feature.  HV and HS cards get different test
				   // ID's, because their pass/fail limits are different.
				   // Different limits require different test ID's for STDF
				   // analysis.
				   unsigned int boardTypeOffset;
				   switch (ev_ts->TesterHWConfig.tester_config.FX_BoardChan_Map[channel]) {
				   case EVb_PECFXHV:
					  boardTypeOffset = 1;
					  break;
				   case EVb_PECHS:
					  boardTypeOffset = 2;
					  break;
				   case EVb_PECFX2:
					  boardTypeOffset = 3;
					  break;
				   case EVb_PECFX:
				   default:
					  boardTypeOffset = 0;
					  break;
				   }
				   DLOG->DLOGflt.setTestID(CAL_TEST_ID +
						 (input * 10000) +    // 0 <= input <= 1
						 (mode  * 20000) +    // 0 <= mode <= 3
						 (boardTypeOffset * 100000)
						 );

				   DLOG->SetParameters(0, low_limit, high_limit);
				   snprintf (buffer, sizeof(buffer),
						"%5s %8s meas %3s tmu %d",
						input_names[input],
						mode_names[mode],
						boardType_names[boardTypeOffset],
						tmu);
			   if (!DLOG->TestFloat(channel, "", calValues.digital_input[tmu][input][mode][channel], buffer))
			   {
				  ctmu_fail_bucket[channel] = TRUE;
						  FailBucket(channel, TRUE);
				  CTMU_result = FALSE;
				  // TBD Figure out why this messes up the cal file
				  setCalValues(calValues, tmu, input, mode, channel, TR_NO_FLOAT);
				  DLOG->HaltOnError("Timing Calibration -- Halt On Error in TMU Calibration");
			   }
			   if (channel != refchan[tmu])          // Restore channel hardware
				   SetupPin (TCH(channel), FALSE);
					  // No settling delay needed here, because SetupPin is not
					  // followed immediately by a measurement.

			} // Input Loop
		 }  // Mode Loop
		  } // Channel Loop
	  } // hdBank loop
   } // TMU Loop
   //
   // Perform measurements on FXTMU Rider board for single channel TED mode
   // This calibration is fairly simple. The first "measurement" is actually
   // the reference and is by definition at time 0. But that is some time later
   // than the actual first event. We have to figure out how far off. Since we
   // are sending in a known period (60nS for FX1), all we need to do is look at the times
   // of several edges to know where the first edge should be.
   // Only a single input (Start) is supported right now.

   //
   // Loop over inputs (start / stop)
   const int CAPTURED_EVENTS = 50;
   MSD_TMU_EDGE start_edge = MSD_TMU_RISING_EDGE;
   ev_multi_float results[CAPTURED_EVENTS], mux_results[CAPTURED_EVENTS];
   start_edge = MSD_TMU_RISING_EDGE;
   for (int edge = 0; edge < 2; edge++) // Loop over first edge rising / falling
   {
	   // edge == 0 means the TMU is programmed to capture with first
	   // (starting) edge rising.  edge == 1 means capture with first edge
	   // falling.  The driver waveform coming from the digital channel must be
	   // programmed to match.
	   int slope  = (edge == 0) ? RZ_WVFM : RO_WVFM;
	   start_edge = (edge == 0) ? MSD_TMU_RISING_EDGE : MSD_TMU_FALLING_EDGE;
	   LBTP.EVc_LoadCompositeTiming(slope, -1, TRUE);  // Load timing for composite pulse on all pins using cal factors.
      for (int crate = 0; crate < TMU_Board_Count; crate++)
      {
		 if (!calValues.installedTMU[crate]) continue;
		 //
		 // Find a reference channel on this crate
		 for (channel = crate*128; channel < (crate+1)*128; channel++)
			if (PinToCal(channel))
			  break;
		 if (channel == (crate+1)*128)
		   continue;

		 channel_res = crate_ref_res[crate];
		 //
		 // Take the measurements
		 double repeatability[RisingFalling_Count][REPEAT_COUNT];
		 double repeatability_mux[RisingFalling_Count][TMU_ACAM_Count][REPEAT_COUNT];
		 if (TR_DEBUG(TIMING_CAL, BIT_11, FALSE))
			repeat_count = REPEAT_COUNT;
		 else
			repeat_count = 1;
		 for (int repeat_idx = 0; repeat_idx < repeat_count; repeat_idx++)
		 {
			if (diagUseHW() || (TR_DEBUG(TIMING_CAL, BIT_21, FALSE)))
			  {
			   DLOG->HaltOnTest ("Before TMU TED Measurement");
			   status = 0;
			   //
			   // Take measurements normal TED
			   status |= EVm_SetTMUMuxMode(FALSE);
			   status |= EVm_SelectTMUInput(MSD_TMU_PIN_INPUT);
			   status |= EVm_SetTMUDigitizedMeasure(channel_res, start_edge, CAPTURED_EVENTS);
			   status |= EVm_SetTMUArm(MSD_TMU_ARM_IMMEDIATELY, FALSE, start_edge);
			   status |= EVm_TMUStart();
			   tr_read_int(TPA_0, TSSMODE, ~0, 0);
			   TCalPrims.EVc_CalAction(EVc_StartPat);
			   status |= EVm_TMUWait(5e-3);
			   status |= EVm_GetTMUMeasurements(TCH(channel), results);
			   tr_write_int(TSSMODE, ~0, 0x82, 0);  //Stop tester loop
			   TCalPrims.EVc_CalAction(EVc_StopPat);
			   //Retry added for robustness (SPR169852)
			   if(status)
			   {
			        status = 0;
			        status |= EVm_TMUStart();
			        tr_read_int(TPA_0, TSSMODE, ~0, 0);
			        TCalPrims.EVc_CalAction(EVc_StartPat);
			        status |= EVm_TMUWait(5e-3);
			        status |= EVm_GetTMUMeasurements(TCH(channel), results);
			        tr_write_int(TSSMODE, ~0, 0x82, 0);  //Stop tester loop
			        TCalPrims.EVc_CalAction(EVc_StopPat);
			   }
			   

#ifdef MUX_MODE_SUPPORTED
			   DLOG->HaltOnTest ("Before TMU TED Mux Measurement");
			   //
			   // Take measurements Mux mode TED
			   status |= EVm_SetTMUMuxMode(TRUE);
			   status |= EVm_SelectTMUInput(MSD_TMU_PIN_INPUT);
			   status |= EVm_SetTMUDigitizedMeasure(channel_res, start_edge, CAPTURED_EVENTS);
			   status |= EVm_SetTMUArm(MSD_TMU_ARM_IMMEDIATELY, FALSE,start_edge);
			   status |= EVm_TMUStart();
			   tr_read_int(TPA_0, TSSMODE, ~0, 0);
			   TCalPrims.EVc_CalAction(EVc_StartPat);
			   status |= EVm_TMUWait(5e-3);
			   status |= EVm_GetTMUMeasurements(TCH(channel), mux_results);
			   tr_write_int(TSSMODE, ~0, 0x82, 0);  //Stop tester loop
			   TCalPrims.EVc_CalAction(EVc_StopPat);
			   //Retry added for robustness (SPR169852)
			   if(status)
			   {
			        status = 0;
			        status |= EVm_TMUStart();
			        tr_read_int(TPA_0, TSSMODE, ~0, 0);
			        TCalPrims.EVc_CalAction(EVc_StartPat);
			        status |= EVm_TMUWait(5e-3);
			        status |= EVm_GetTMUMeasurements(TCH(channel), mux_results);
			        tr_write_int(TSSMODE, ~0, 0x82, 0);  //Stop tester loop
			        TCalPrims.EVc_CalAction(EVc_StopPat);
			   }
#endif
			}
			else
			{  // Simulation mode values
			   for (int index = 0; index < CAPTURED_EVENTS; index++)
			   {
			  results[index] = index * falling_edge_delay;
			  mux_results[index] = index * falling_edge_delay;
			   }
			}
	    ///////////////////////////////////////////
	    // DUMMY MUX MODE DATA
	    // Rather than commenting out every line of code
	    // related to mux mode calibration, just give it
		// nominal data to use.
#if !defined(MUX_MODE_SUPPORTED) ||  MUX_MODE_SUPPORTED == 0
	    for (int index = 0; index < CAPTURED_EVENTS; index++)
	    {
	       mux_results[index] = index * falling_edge_delay;
	    }
#endif
		// END OF DUMMY MUX MODE DATA
	    //
	    // Check measurement status
	    channelFailed = false;
	    if (status)
	    {
	       // print error message
          // The error may not be a timeout.  Any driver error will cause this
          // message to print.
	       printf ("*** Error: FXTMU Calibration TED Mode: TMU TED measurement timed out: channel=%d\n",
		       channel);

          DiagOpVar opv_logTimeout   ("LogTimeout",     EXPR_BOOLEAN,  FALSE, __FILE__, __LINE__);
          bool logTimeout = opv_logTimeout.Boolean();
          if (logTimeout == true) {
             // SPR 130407:  Temporary behavior for R15.4.X is to datalog a
             // failure when a timeout occurs.  This is conditioned on an
             // operator variable, so we can get an idea of how many systems
             // are timing out, before we enable it everywhere.
             // For the next release, we intend to make this unconditional.
             DLOG->SetPinFail(channel);
          }

	       ctmu_fail_bucket[channel] = TRUE;
               FailBucket(channel, TRUE);   // EVc_Timecal member func.
	       CTMU_result = FALSE;
	       calValues.TED_offset[crate][edge] = TR_NO_FLOAT;
	       calValues.TED160_offset[crate][edge][0] = calValues.TED160_offset[crate][edge][1] =
		 calValues.TED160_offset[crate][edge][2] =
		 calValues.TED160_offset[crate][edge][3] = TR_NO_FLOAT;
	       DLOG->HaltOnError("Timing Calibration -- Halt On Error in TMU TED Mode Calibration");
			   channelFailed = true;
			   // Do _NOT_ skip datalogging; it has valuable debug info.
               //DLOG->SetPinFail(channel);
	       //continue; // Skip the datalogging
	    }
	    //
	    // Calculate calibration factors
	    // For each result (other than the first) subtract off the expected time.
	    // Average together the results to get our calibration factor
	    double relative_avg[RisingFalling_Count], relative_avg_mux[RisingFalling_Count][TMU_ACAM_Count];
	    for (int risingFalling = 0; risingFalling < RisingFalling_Count; risingFalling++)
	    {
	       double relative_accum = 0, relative_count = 0;
	       double relative_edge_accum_mux[TMU_ACAM_Count], relative_edge_count_mux[TMU_ACAM_Count];

	       for (int acam_idx = 0; acam_idx < TMU_ACAM_Count; acam_idx++)
	       {
		  relative_edge_accum_mux[acam_idx] = 0;
		  relative_edge_count_mux[acam_idx] = 0;
	       }
	       for (int event_idx = 1; event_idx < CAPTURED_EVENTS; event_idx++)
	       {
		  if (event_idx % 2 == risingFalling)
		  {
		     relative_accum += (double)(results[event_idx]) - (event_idx * falling_edge_delay);
		     relative_count++;
		     //
		     // Calculate mux mode calibration factors, first two events are ACAM0 rising and falling, next two
		     // are ACAM1 rising and falling, etc. Average like events together
		     int acam = (event_idx/2) % 4;
		     relative_edge_accum_mux[acam] += ((double)mux_results[event_idx] - event_idx * (double)falling_edge_delay);
		     relative_edge_count_mux[acam]++;
		  }
	       }
	       repeatability[risingFalling][repeat_idx] = relative_avg[risingFalling] = relative_accum / relative_count;
	       for (int acam_idx = 0; acam_idx < TMU_ACAM_Count; acam_idx++)
		  repeatability_mux[risingFalling][acam_idx][repeat_idx] = relative_avg_mux[risingFalling][acam_idx] =
		    relative_edge_accum_mux[acam_idx] / relative_edge_count_mux[acam_idx];
	       //
	       // See if cal factor is in range
	       char buffer[256];
               // Reset the test ID for each crate (TMU), to facilitate
               // analysis of STDF data.  Each TMU should perform the same,
               // statistically.  Each of the 2 per-TMU measurements (rising /
               // falling) are added to the test ID as an offset, as well as
               // an offset for first edge rising/falling.  Test ID's are
               // shifted left (at least) 11 bits, to allow room for the
               // datalogger's unique test ID feature.
               DLOG->DLOGflt.setTestID(TED_TEST_ID +
                     (risingFalling * 10000) + (edge * 20000));
	       DLOG->SetParameters(0, -5e-9, 5e-9);
	       snprintf (buffer, sizeof(buffer),
				   "TMU TED Cal Factor Crate %d %4s %13s",
				   crate,
                  (risingFalling ? "Fall" : "Rise"),
                  (edge ? "1st Edge Fall" : "1st Edge Rise"));
	       if (!DLOG->TestFloat(channel, "", relative_avg[risingFalling], buffer))
	       {
		  ctmu_fail_bucket[channel] = TRUE;
                  FailBucket(channel, TRUE);   // EVc_Timecal member func.
		  CTMU_result = FALSE;
		  relative_avg[risingFalling] = TR_NO_FLOAT;
		  DLOG->HaltOnError("Timing Calibration -- Halt On Error in TED Calibration");
	       }
#ifdef MUX_MODE_SUPPORTED
	       for (int acam_idx = 0; acam_idx < TMU_ACAM_Count; acam_idx++)
	       {
		  sprintf (buffer, "TMU TED Mux Cal Crate %d Acam %d %4s %13s",
		    crate, acam_idx, (risingFalling ? "Fall" : "Rise"),
                    (edge ? "1st Edge Fall" : "1st Edge Rise"));

                  // Each ACAM and each edge gets its own test ID, since
                  // timing skew between ACAM devices is NOT statistically
                  // independent.
                  DLOG->DLOGflt.setTestID(MUX_TEST_ID +
                        (risingFalling * 10000) + (edge * 20000) + (acam_idx) * 100000);
		  if (!DLOG->TestFloat(channel, "", relative_avg_mux[risingFalling][acam_idx], buffer))
		  {
		     ctmu_fail_bucket[channel] = TRUE;
                     FailBucket(channel, TRUE);   // EVc_Timecal member func.
		     CTMU_result = FALSE;
		     relative_avg_mux[risingFalling][acam_idx] = TR_NO_FLOAT;
		     DLOG->HaltOnError("Timing Calibration -- Halt On Error in TED Mux Calibration");
		  }
	       }
#endif
	    } // for (RisingFalling...

#ifdef UGLY_DEBUG_OUTPUT
	    printf ("Cal factors crate=%d first edge=%s rise:%f fall:%f acam0r=%f acam0f=%f acam1r=%f acam1f=%f acam2r=%f acam2f=%f acam3r=%f acam3f=%f\n",
		    crate, (edge) ? "falling" : "rising",
		    relative_avg[Rising] * 1e9, relative_avg[Falling] * 1e9,
	            relative_avg_mux[Rising][0] * 1e9, relative_avg_mux[Falling][0] * 1e9,
		    relative_avg_mux[Rising][1] * 1e9, relative_avg_mux[Falling][1] * 1e9,
		    relative_avg_mux[Rising][2] * 1e9, relative_avg_mux[Falling][2] * 1e9,
		    relative_avg_mux[Rising][3] * 1e9, relative_avg_mux[Falling][3] * 1e9);

	    printf ("Crate %d events: ", crate);
	    for (int event_idx = 1; event_idx < CAPTURED_EVENTS; event_idx++)
	      printf ("%f ", ((double)(results[event_idx]) - (event_idx * falling_edge_delay)) * 1e9);
	    printf ("\n");

	    printf ("Event cal error: ");
	    for (int event_idx = 1; event_idx < CAPTURED_EVENTS; event_idx++)
	    {
	       double cal_factor = relative_avg[event_idx%2];
	       printf ("%f ", ((double)results[event_idx] - (event_idx * falling_edge_delay) - cal_factor) * 1e9);
	    }
	    printf ("\n");

	    for (int acam_idx = 0; acam_idx < TMU_ACAM_Count; acam_idx++)
	    {
	       for (int risingFalling = 0; risingFalling < RisingFalling_Count; risingFalling++)
	       {
		  printf ("Crate %d ACAM%d %s events: ", crate, acam_idx, risingFalling ? "Falling" : "Rising");
		  for (int event_idx = 1; event_idx < CAPTURED_EVENTS; event_idx++)
		     if (((event_idx/2) % 4 == acam_idx) && (event_idx%2 == risingFalling))
		     {
			double measurement = ((double)(mux_results[event_idx]) - event_idx * falling_edge_delay);
			printf ("%7.3f ", measurement*1e9);
		     }
		  printf ("\n");
		  printf ("ACAM%d  %s Event cal mux error: ", acam_idx, risingFalling ? "Falling" : "Rising");
		  for (int event_idx = 1; event_idx < CAPTURED_EVENTS; event_idx++)
		    if (((event_idx/2) % 4) == acam_idx && (event_idx%2 == risingFalling))
		     {
		       double cal_factor = relative_avg_mux[risingFalling][(event_idx/2)%4];
			printf ("%f ", ((double)mux_results[event_idx] - (event_idx * falling_edge_delay) - cal_factor) * 1e9);
		     }
		  printf ("\n");
	       }
	    }
#endif
	    if (repeat_count == REPEAT_COUNT)
	    {
	      double min[RisingFalling_Count] = { TR_NO_FLOAT, TR_NO_FLOAT };
	      double max[RisingFalling_Count] = { TR_NO_FLOAT, TR_NO_FLOAT };
	      double min_mux[RisingFalling_Count][TMU_ACAM_Count] =
		{ TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT };
	      double max_mux[RisingFalling_Count][TMU_ACAM_Count] =
		{ TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT };
	      for (int riseFall = 0; riseFall < RisingFalling_Count; riseFall++)
	       for (repeat_idx = 0; repeat_idx < repeat_count; repeat_idx++)
	       {
		  min[riseFall] = EVc_Min (min[riseFall], repeatability[riseFall][repeat_idx]);
		  max[riseFall] = EVc_Max (max[riseFall], repeatability[riseFall][repeat_idx]);
		  for (int acam_idx = 0; acam_idx < TMU_ACAM_Count; acam_idx++)
		  {
		    min_mux[riseFall][acam_idx] = EVc_Min (min_mux[riseFall][acam_idx],
							   repeatability_mux[riseFall][acam_idx][repeat_idx]);
		    max_mux[riseFall][acam_idx] = EVc_Max (max_mux[riseFall][acam_idx],
							   repeatability_mux[riseFall][acam_idx][repeat_idx]);
		  }
	       }
	       printf ("crate=%d first edge=%s rise cal factor spread = %f\n",
		       crate, (edge) ? "falling" : "rising", (max[0] - min[0]) * 1e9);
	       printf ("crate=%d first edge=%s fall cal factor spread = %f\n",
		       crate, (edge) ? "falling" : "rising", (max[1] - min[1]) * 1e9);
	       for (int acam_idx = 0; acam_idx < TMU_ACAM_Count; acam_idx++)
	       {
		  printf ("Mux crate=%d acam=%d first edge=%s rise cal factor spread = %f\n",
			  crate, acam_idx, (edge) ? "falling" : "rising", (max_mux[0][acam_idx] - min_mux[0][acam_idx]) * 1e9);
		  printf ("Mux crate=%d acam=%d first edge=%s fall cal factor spread = %f\n",
			  crate, acam_idx, (edge) ? "falling" : "rising", (max_mux[1][acam_idx] - min_mux[1][acam_idx]) * 1e9);
	       }
	    } // if (repeat_count == REPEAT_COUNT)
	    if (edge == 0)
	    {
	       calValues.TED_offset[crate][FirstRising_Rising] = relative_avg[0];
	       calValues.TED_offset[crate][FirstRising_Falling] = relative_avg[1];
	       calValues.TED160_offset[crate][FirstRising_Rising][0] = relative_avg_mux[0][0];
	       calValues.TED160_offset[crate][FirstRising_Rising][1] = relative_avg_mux[0][1];
	       calValues.TED160_offset[crate][FirstRising_Rising][2] = relative_avg_mux[0][2];
	       calValues.TED160_offset[crate][FirstRising_Rising][3] = relative_avg_mux[0][3];
	       calValues.TED160_offset[crate][FirstRising_Falling][0] = relative_avg_mux[1][0];
	       calValues.TED160_offset[crate][FirstRising_Falling][1] = relative_avg_mux[1][1];
	       calValues.TED160_offset[crate][FirstRising_Falling][2] = relative_avg_mux[1][2];
	       calValues.TED160_offset[crate][FirstRising_Falling][3] = relative_avg_mux[1][3];
	    }
	    else
	    {
		       calValues.TED_offset[crate][FirstFalling_Rising] = relative_avg[1];
		       calValues.TED_offset[crate][FirstFalling_Falling] = relative_avg[0];
		       calValues.TED160_offset[crate][FirstFalling_Rising][0] = relative_avg_mux[1][0];
		       calValues.TED160_offset[crate][FirstFalling_Rising][1] = relative_avg_mux[1][1];
		       calValues.TED160_offset[crate][FirstFalling_Rising][2] = relative_avg_mux[1][2];
		       calValues.TED160_offset[crate][FirstFalling_Rising][3] = relative_avg_mux[1][3];
		       calValues.TED160_offset[crate][FirstFalling_Falling][0] = relative_avg_mux[0][0];
		       calValues.TED160_offset[crate][FirstFalling_Falling][1] = relative_avg_mux[0][1];
		       calValues.TED160_offset[crate][FirstFalling_Falling][2] = relative_avg_mux[0][2];
		       calValues.TED160_offset[crate][FirstFalling_Falling][3] = relative_avg_mux[0][3];
	    }
	 } // for (int repeat_idx = 0; repeat_idx < repeat_count; repeat_idx++)
      } // for (int crate = 0; crate < TMU_Board_Count; crate++)
   } // for (int edge = 0; edge < 2; edge++)


   // Save cal factors (or put them in table, etc, whatever)
   VFile  cal(512, "TimeCal::CTMU_Calibration", TRUE);

   // Read in existing cal data from disk, and preserve the DC cal
   // data (i.e. all data not generated by this cal program).  In other
   // words, we need to merge the timing cal data with the DC cal data,
   // before saving the new cal file.
   {
   TMU_CalValues previousCalValues;
      if (cal.fileopen("CTMU", /*TestHeadNum()*/ 1, "r")) {
          previousCalValues.ascii_read(cal.file);
          cal.fileclose();
      }

      memcpy(calValues.Trimpot_25V, previousCalValues.Trimpot_25V,
         sizeof(calValues.Trimpot_25V));
      memcpy(calValues.Trimpot_100V, previousCalValues.Trimpot_100V,
         sizeof(calValues.Trimpot_100V));
      memcpy(calValues.Level_gain, previousCalValues.Level_gain,
         sizeof(calValues.Level_gain));
      memcpy(calValues.Level_offset, previousCalValues.Level_offset,
         sizeof(calValues.Level_offset));
      memcpy(calValues.Hysteresis_gain, previousCalValues.Hysteresis_gain,
         sizeof(calValues.Hysteresis_gain));
      memcpy(calValues.Hysteresis_offset, previousCalValues.Hysteresis_offset,
         sizeof(calValues.Hysteresis_offset));

   }

   DLOG->DLOGflt.printf("Writing new CTMU cal factors to disk\n");
   if (cal.fileopen("CTMU", /*TestHeadNum()*/1, "w")) {
      DLOG->DLOGflt.printf("Saving to file %s\n", cal.path);
      calValues.ascii_write(cal.file);
      cal.fileclose();
   }
#if TEST_FILE_IO
   TMU_CalValues testCalValues;
    if (cal.fileopen("CTMU", TestHeadNum(), "r")) {
       testCalValues.ascii_read(cal.file);
       testCalValues.ascii_write(stdout);
       cal.fileclose();
    }
#endif
//    Test_TMU_Calibration();

// Don't enable this until it's been tested.
#if 0
      if (dut_path_DC_cal() == false) {
         CTMU_result = FALSE;
      }
#endif

   return CTMU_result;               // Return pass/fail result
} //EVc_TMU_CalClass::Execute

// Get slot and channel for pin
static void GetSlotChan(int pin, int& slot, int& chan)
{
    const int num_slots[] = {16, 18, 15, 19, 14, 20, 13, 21};
    int p1, p2, p3;

    p1 = pin / 16;
	p2 = p1 % 32;
	p3 = p2 % 8;
	slot = num_slots[p3] + 32 * (p2 / 8);
	chan = pin % 16 + 16 * (pin / 512 );
}

//
// A braindead test since it doesn't do anything different from the
// calibration itself, but better than nothing. It will check to see
// that the cal factors are being correctly applied at least
// Also note that I am counting on the composite pulse, pattern, levels,
// etc. to still be set up from the cal.
boolean EVc_TMU_CalClass::
Verify_TMU_Calibration()
{
   int32 mode;
   int32 refchan = -1;
   int32 ref_slot, ref_chan;
   int32 input = 0;
   ev_multi_float measurements;
   int32 status = MSD_OK;
   unsigned int repeat_count = 1;
   double repeat_data[2048];
   double repeat_min, repeat_max;
   EV_Pgid start_chan_res = 0;
   EV_Pgid stop_chan_res = 0;
   EV_Pgid channel_res = 0;
   evPinIterator   pinLoop(CompositePins);
   evPinIterator   refpinLoop(CompositePins);
   EV_Pgid ref_chan_res = 0;
  //
#if 0
  // Load the Calibration file
   TMU_CalValues testCalValues;
   VFile  cal(512, "TimeCal::CTMU_Calibration", TRUE);
   if (cal.fileopen("CTMU", /*TestHeadNum()*/ 1, "r")) {
      testCalValues.ascii_read(cal.file);
      cal.fileclose();
   }
   // Upload the cal factors to the driver
  EVm_LoadTMUCalFactors(&testCalValues);
#endif

  CTMU_result = TRUE;   // result is fail (false) until the test completes.
  double LB_Lengths[PINS_PER_TPA];
  // Upload Loadboard Lengths which are equal to the TP lengths
  for (int channel = 0; channel < PINS_PER_TPA; channel++)
    LB_Lengths[channel] = (PinToCal(channel)) ?
       TCalData.GetData(EVc_TP_LengthOffset, channel): TR_NO_FLOAT;
  EVm_LoadLBLengths(LB_Lengths);

  refpinLoop.Start();

  // Loop over measurements (should all be 0, ideally)
  // SPR 123136:  For verify, select both upper and lower bank HD pins as
  // reference channels.  Post-cal performance s/b the same.
  for (refchan = 0; refchan < PINS_PER_TPA; refchan += 16)    // Loop over channels
  {
    if (!PinToCal(refchan)) {
        continue;
    }
     GetSlotChan(refchan, ref_slot, ref_chan);
	 printf("Reference Channel %4d (Slot %d Chan %d)\n", refchan, ref_slot, ref_chan);

	 if(refchan == 0)
		 ref_chan_res = refpinLoop.Next();
	 else
	 {
		 for(int i = 0; i<16; i++)
			 ref_chan_res = refpinLoop.Next();
	 }
	 pinLoop.Start();
     for (int channel = 0; channel < PINS_PER_TPA; channel++)    // Loop over channels
     {
        // Reset the test ID for each channel, to facilitate analysis of STDF
        // data.  All PEC channels should perform the same, statistically, wrt
        // the TMU.  Each of the 8 per-channel measurements will have unique
        // test ID's.
        if (tr_sp->reset_flag != EVs_RUN_MODE) {
           return FALSE; // Check for reset
        }

        if (!PinToCal(channel)) continue;
        if (!PinToCal(refchan)) continue;

        channel_res = pinLoop.Next();
        //
        // Loop over modes (VOHr, VOHf, VOLr, VOLf)
        for (mode = 0; mode < TMUEdgeMode_Count; mode++)
        {
           //
           // Loop over inputs (start / stop)
           for (input = 0; input < TMUInput_Count; input++)
           {
              status = MSD_OK;
              int samples = 1;
              MSD_TMU_DIGITAL_DIRECTION direction = MSD_TMU_DIGITAL_RECEIVE;
              MSD_TMU_INPUT meas_comparator, start_comp, stop_comp, ref_comparator = MSD_TMU_CMPHI_INPUT;
              MSD_TMU_EDGE meas_edge, start_edge, stop_edge, ref_edge = MSD_TMU_RISING_EDGE;
              //int32 start_chan, stop_chan;
              switch (mode)
              {
                 case 0: meas_comparator = MSD_TMU_CMPHI_INPUT; // VOH Rising
                 meas_edge = MSD_TMU_RISING_EDGE;
                 break;
                 case 1: meas_comparator = MSD_TMU_CMPHI_INPUT; // VOH Falling
                 meas_edge = MSD_TMU_FALLING_EDGE;
                 break;
                 case 2: meas_comparator = MSD_TMU_CMPLO_INPUT; // VOL Rising
                 meas_edge = MSD_TMU_RISING_EDGE;
                 break;
                 case 3: meas_comparator = MSD_TMU_CMPLO_INPUT; // VOL Falling
                 meas_edge = MSD_TMU_FALLING_EDGE;
                 break;
              }
              //
              // Configure which input we are measuring, and which is being used as a reference
              if (input == TMUInput_Start)
              {
                 //start_chan = channel;
                 //stop_chan = refchan;
                 start_chan_res = channel_res;
                 stop_chan_res = ref_chan_res;
                 start_edge = meas_edge;
                 stop_edge = ref_edge;
                 start_comp = meas_comparator;
                 stop_comp = ref_comparator;
              }
              else if (input == TMUInput_Stop)
              {
                 //start_chan = refchan;
                 //stop_chan = channel;
                 start_chan_res = ref_chan_res;
                 stop_chan_res = channel_res;
                 start_edge = ref_edge;
                 stop_edge = meas_edge;
                 start_comp = ref_comparator;
                 stop_comp = meas_comparator;
              }
              else
                 printf ("Error: Unknown input\n"); // Should never happen

              SetupPin (TCH(channel), TRUE);    // Setup Channel for mode
              SetupPin (TCH(refchan), TRUE);    // Setup Channel for mode
              if ((ev_ts->UserConfig.FX_BoardChan_Map[channel] == EVb_PECFXHV) ||
                  (ev_ts->UserConfig.FX_BoardChan_Map[refchan] == EVb_PECFXHV)) {
                 // Settling time needed for PEC-HV levels.  See SPR 117776.
                 // Smaller delays were tried, but were not sufficient.
                 // Intermittent failures were seen at 20msec delay.
                 EVt_delay(30e-3, NULL, __FILE__, __LINE__);
              }

              // For verification, we normally do NOT want to take multiple
              // samples (because our specs are for single-shot accuracy), but
              // for debugging / characterization purposes, we might.
	      if (TR_DEBUG(TIMING_CAL, BIT_9, FALSE)) {
                 repeat_count = 20;
              }
              else {
                 repeat_count = 1;
              }

	      double period = TCalPrims.GetData(EVc_Period);
              // Calculate the expected location of the composite wvfm falling edge with
              // respect to the rising edge.  Rising edge is at 25% of period, falling
              // edge is at 75% of period, so the rise-to-fall delay is 1/2 period.
              double falling_edge_delay = (period * 0.5);

              double repeat_accum = 0;
	      repeat_min = TR_NO_FLOAT;
	      repeat_max = TR_NO_FLOAT;
              for (unsigned int rpt = 0; rpt < repeat_count; rpt++) {
                 if (tr_sp->reset_flag != EVs_RUN_MODE) {
                    return FALSE; // Check for reset
                 }
                 DLOG->HaltOnTest ("Before TMU Measurement");
                 if (diagUseHW() || (TR_DEBUG(TIMING_CAL, BIT_21, FALSE)))
                 {
                    //
                    // Take measurement
                    status |= EVm_SelectTMUInput(MSD_TMU_PIN_INPUT);
                    status |= EVm_SetTMUDelayMeasure(stop_chan_res, start_chan_res,
                                                     start_edge,   // Start Edge
                                                     stop_edge,    // Stop Edge
                                                     samples,      // Sample Count
                                                     start_comp,   // Start comparator
                                                     stop_comp,    // Stop comparator
                                                     direction,    // Start direction
                                                     direction );  // Stop direction
                    status |= EVm_SetTMUArm(MSD_TMU_ARM_IMMEDIATELY, FALSE, MSD_TMU_RISING_EDGE);
                    status |= EVm_TMUStart();
                    tr_read_int(TPA_0, TSSMODE, ~0, 0);
                    TCalPrims.EVc_CalAction(EVc_StartPat);
                    status |= EVm_TMUWait(5e-3);
                    status |= EVm_GetTMUMeasurements(TCH(channel), &measurements);
                    tr_write_int(TSSMODE, ~0, 0x82, 0);  //Stop tester loop
                    TCalPrims.EVc_CalAction(EVc_StopPat);
                    //Retry added for robustness (SPR169852)
                    if(status)
                         {
                         status = 0;
                         status |= EVm_TMUStart();
                         tr_read_int(TPA_0, TSSMODE, ~0, 0);
                         TCalPrims.EVc_CalAction(EVc_StartPat);
                         status |= EVm_TMUWait(5e-3);
                         status |= EVm_GetTMUMeasurements(TCH(channel), &measurements);
                         tr_write_int(TSSMODE, ~0, 0x82, 0);  //Stop tester loop
                         TCalPrims.EVc_CalAction(EVc_StopPat);
                         }

                 }
                 else
                 {  // Simulation mode values
                    measurements = ((channel % 64) * 25e-12) + (mode * 5e-12) + ((mode == 1 || mode == 3) ? falling_edge_delay : 0);
                 }
                 repeat_accum += (float) measurements;
                 repeat_data[rpt] = (float) measurements;
		 repeat_min = EVc_Min (repeat_min, measurements);
		 repeat_max = EVc_Max (repeat_max, measurements);

              }   // for (rpt)
              measurements = repeat_accum / repeat_count;
			   // Check measurement for validity
			   if (status)
			   {
				  // print error message
				  printf ("*** Error: FXTMU Verify: TMU Driver failure %d: channel=%d mode=%s\n",
					  status, channel, mode_names[mode]);

				  CTMU_result = FALSE;
				  DLOG->HaltOnError("Timing Verify -- Halt On Error in TMU Verify");
			   }

              //
              // Add one pulse width to falling edge modes
              if ((mode == TMUEdgeMode_VOHf) || (mode == TMUEdgeMode_VOLf))
                 if ((float)measurements < 0) // This should be deterministic when we go to CPU ARM mode
                    measurements += falling_edge_delay;
                 else
                    measurements -= falling_edge_delay;

//              printf ("TMU Verify measurement refchan=%d channel=%d %s mode=%s measurement=%f nS\n",
//                      refchan, channel, input_names[input], mode_names[mode],
//                      (float)measurements * 1e9);

	       if (TR_DEBUG(TIMING_CAL, BIT_9, FALSE)) {
                  double sum_of_squares = 0.0;
                  double stdev = 0.0;
                  double average = (repeat_accum / repeat_count);
                  for (int i = 0; i < repeat_count; i++) {
                     sum_of_squares = sum_of_squares +
                        (repeat_data[i] - average) * (repeat_data[i] - average);
                  }
                  if ((repeat_count > 1) && (sum_of_squares >= 0)) {
                     stdev = sqrt(sum_of_squares/(repeat_count-1));
                  }
                  else {
                     stdev = 0.0;
                  }

		  printf ("TMU delay repeatability refchan=%d channel=%d %s mode=%s min=%fnS max=%fnS avg=%fnS spread=%fnS stdev=%fns\n",
			  refchan, channel, input_names[input], mode_names[mode],
			  (float)repeat_min*1e9, (float)repeat_max*1e9, (float)average*1e9,
			  (float)(repeat_max - repeat_min)*1e9,
                          (float)stdev*1e9);
               }

              //
              // See if measurement is in range
              char buffer[256];
              // Reset the test ID for each channel, to facilitate analysis of STDF
              // data.  All PEC channels should perform the same, statistically, wrt
              // the TMU.  Each of the 8 per-channel measurements (2 inputs X
              // 4 modes) will have unique test ID's.  Test ID's are shifted
              // left (at least) 11 bits, to allow room for the datalogger's
              // unique test ID feature.
              DLOG->DLOGflt.setTestID(VERIFY_TEST_ID +
                    (input*10000) + (mode*100000) );
              DLOG->SetParameters(0, -700e-12, 700e-12);
              sprintf (buffer, "%5s %8s Ref=%4d verify",
                 input_names[input], mode_names[mode], refchan);
              if (!DLOG->TestFloat(channel, "", measurements, buffer))
                 DLOG->HaltOnError("Timing Calibration -- Halt On Error in TMU Verify");

              SetupPin (TCH(channel), FALSE);
              SetupPin (TCH(refchan), FALSE);
              // No settling delay needed here, because SetupPin is not
              // followed immediately by a measurement.
           }
        }  // Mode Loop
     } // Channel Loop
  } // refchan loop

  return(CTMU_result);
}
boolean EVc_TMU_CalClass::
Verify_TED_Calibration()
{
	unsigned int repeat_count = 1;
	const int TED_mode_FPGA_rev = 102;
	//EV_Pgid start_chan_res = 0;
    //EV_Pgid stop_chan_res = 0;
	//EV_Pgid channel_res = 0;
	evPinIterator   pinLoop(CompositePins);
	evPinIterator   refpinLoop(CompositePins);
	//EV_Pgid ref_chan_res = 0;
	int32 ref_slot, ref_chan;
	int32 status;

	// The opvar is used to control error handling behavior only
	// for older TMU firmware rev's.  For new firmware, timeouts and other
	// driver errors are always logged as failures.
	DiagOpVar opv_logTimeout("LogTimeout", EXPR_BOOLEAN, FALSE, __FILE__, __LINE__);
	const bool logTimeout = opv_logTimeout.Boolean();

	//
	// Load the Calibration file
	TMU_CalValues testCalValues;
	double LB_Lengths[PINS_PER_TPA];

#if 0
	VFile cal(512, "TimeCal::CTMU_Calibration", TRUE);
	if (cal.fileopen("CTMU", /*TestHeadNum()*/1, "r")) {
		testCalValues.ascii_read(cal.file);
		cal.fileclose();
	}
	// Upload the cal factors to the driver
	EVm_LoadTMUCalFactors(&testCalValues);
#endif

	double period = TCalPrims.GetData(EVc_Period);
	// Calculate the expected location of the composite wvfm falling edge with
	// respect to the rising edge.  Rising edge is at 25% of period, falling
	// edge is at 75% of period, so the rise-to-fall delay is 1/2 period.
	double falling_edge_delay = (period * 0.5);

	CTMU_result = TRUE;


	// Upload Loadboard Lengths which are equal to the TP lengths
	for (unsigned int channel = 0; channel < PINS_PER_TPA; channel++) {
		LB_Lengths[channel] = (PinToCal(channel)) ?
				TCalData.GetData(EVc_TP_LengthOffset, channel) : TR_NO_FLOAT;
	}
	EVm_LoadLBLengths(LB_Lengths);

	// Perform measurements on FXTMU Rider board for single channel TED mode
	//
	// Capture enough events to make sure all mux inputs are exercised.
	const int CAPTURED_EVENTS = 20;
	MSD_TMU_EDGE start_edge = MSD_TMU_RISING_EDGE;
	ev_multi_float results[CAPTURED_EVENTS], mux_results[CAPTURED_EVENTS];
	for (int edge = MSD_TMU_RISING_EDGE; edge <= MSD_TMU_FALLING_EDGE; edge++)  // Loop over first edge rising / falling
	{
		start_edge = static_cast<MSD_TMU_EDGE> (edge);
		// EVc_LoadCompositeTiming defines slope == 0 as first edge falling, or
		// an RO waveform.  1 == RZ waveform.
		// Choose RZ waveform for rising edge, RO for falling edge
		int slope = (edge == MSD_TMU_RISING_EDGE) ? RZ_WVFM : RO_WVFM;
		LBTP.EVc_LoadCompositeTiming(slope, -1, TRUE);  // Load timing for composite pulse on all pins using cal factors.
		for (int crate = 0; crate < TMU_Board_Count; crate++) {
			if (!calValues.installedTMU[crate]) {
				continue;
			}
			//
			// Find a reference channel on this crate
			unsigned int refChannel;
			EV_Pgid ref_channel;//???
			for (refChannel = crate * 128; refChannel < (crate + 1) * 128; refChannel++) {
				if (PinToCal(refChannel)) {
					break;
				}
			}
			if (refChannel == (crate + 1) * 128) {
				// If channel is 128 (modulo crate), then there are no channels
				// selected in the current crate, so skip this crate.
				continue;
			}

			pinLoop.Start();
			if(refChannel)
			{
				for(int i = 0; i < refChannel; i++)
				{
					 if (!PinToCal(i)) {
						 continue;
					 }
					 pinLoop.Next();
				}
			}
			ref_channel = pinLoop.Next();


			int tmbdslot;
			GetSlotChan(refChannel, tmbdslot, ref_chan);
			SetupPin(ref_channel, TRUE);
			//
			// Take the measurements
			const unsigned int REPEAT_COUNT = 10;
			double repeatability[RisingFalling_Count][REPEAT_COUNT];
			double repeatability_mux[RisingFalling_Count][TMU_ACAM_Count][REPEAT_COUNT];
			ev_multi_int32 st0_array[CAPTURED_EVENTS * 2];
			ev_multi_int32 td0_array[CAPTURED_EVENTS * 2];
			if (TR_DEBUG(TIMING_CAL, BIT_11, FALSE)) {
				repeat_count = REPEAT_COUNT;
			} else {
				repeat_count = 1;
			}


			for (int repeat_idx = 0; repeat_idx < repeat_count; repeat_idx++) {
				if (diagUseHW() || (TR_DEBUG(TIMING_CAL, BIT_21, FALSE))) {
					DLOG->HaltOnTest("Before TMU TED Measurement");
					status = MSD_OK;
					//
					// Take measurements normal TED
					status |= EVm_SetTMUMuxMode(FALSE);
					status |= EVm_SelectTMUInput(MSD_TMU_PIN_INPUT);
					status |= EVm_SetTMUDigitizedMeasure(ref_channel, start_edge, CAPTURED_EVENTS);
					status |= EVm_SetTMUArm(MSD_TMU_ARM_IMMEDIATELY, FALSE, start_edge);
					status |= EVm_TMUStart();
					tr_read_int(TPA_0, TSSMODE, ~0, 0);
					TCalPrims.EVc_CalAction(EVc_StartPat);
					status |= EVm_TMUWait(5e-3);
					status |= EVm_GetTMUMeasurements(ref_channel, results, st0_array, td0_array);
					tr_write_int(TSSMODE, ~0, 0x82, 0);  //Stop tester loop
					TCalPrims.EVc_CalAction(EVc_StopPat);
                                       
					if(status)
					{
					     status = 0;
					     status |= EVm_TMUStart();
					     tr_read_int(TPA_0, TSSMODE, ~0, 0);
					     TCalPrims.EVc_CalAction(EVc_StartPat);
					     status |= EVm_TMUWait(5e-3);
					     status |= EVm_GetTMUMeasurements(ref_channel, results, st0_array, td0_array);
					     tr_write_int(TSSMODE, ~0, 0x82, 0);  //Stop tester loop
					     TCalPrims.EVc_CalAction(EVc_StopPat);
					}

				 if (status)
					 {
					  // print error message
					  // The error may not be a timeout.  Any driver error will cause this
					  // message to print.
					 printf("FXTMU Verify TED non-Mux mode: TMU driver error : channel=%d\n",
							 								 refChannel);

					 DiagOpVar opv_logTimeout   ("LogTimeout",     EXPR_BOOLEAN,  FALSE, __FILE__, __LINE__);
					 bool logTimeout = opv_logTimeout.Boolean();
					 if (logTimeout == true) {
						 DLOG->SetPinFail(refChannel);
					 }

					 ctmu_fail_bucket[refChannel] = TRUE;
					 FailBucket(refChannel, TRUE);   // EVc_Timecal member func.
					 CTMU_result = FALSE;
					 DLOG->HaltOnError("Timing Calibration -- Halt On Error in TMU TED Mode Calibration");

					}
					// Mux mode TED verify is conditional on proper FPGA rev.
					//if (board->GetTmuFPGARev() >= TED_mode_FPGA_rev) {
				 DLOG->HaltOnTest("Before TMU TED Mux Measurement");
				 status =0;
				 //
				// Take measurements Mux mode TED
				//TmuDcv_ClearDriverStatus();
				 status |= EVm_SetTMUMuxMode(TRUE);
				 status |= EVm_SelectTMUInput(MSD_TMU_PIN_INPUT);
				 status |= EVm_SetTMUDigitizedMeasure(ref_channel, start_edge, CAPTURED_EVENTS);
				 status |= EVm_SetTMUArm(MSD_TMU_ARM_IMMEDIATELY, FALSE, start_edge);
				 status |= EVm_TMUStart();
				 tr_read_int(TPA_0, TSSMODE, ~0, 0);
				 TCalPrims.EVc_CalAction(EVc_StartPat);
				 status |= EVm_TMUWait(5e-3);
				 status |= EVm_GetTMUMeasurements(ref_channel, mux_results, st0_array, td0_array);

				tr_write_int(TSSMODE, ~0, 0x82, 0);  //Stop tester loop
				TCalPrims.EVc_CalAction(EVc_StopPat);

                                //Retry added for robustness (SPR169852)
				 if(status)
				 {
				      status = 0;
				      status |= EVm_TMUStart();
				      tr_read_int(TPA_0, TSSMODE, ~0, 0);
				      TCalPrims.EVc_CalAction(EVc_StartPat);
				      status |= EVm_TMUWait(5e-3);
				      status |= EVm_GetTMUMeasurements(ref_channel, mux_results, st0_array, td0_array);
				      tr_write_int(TSSMODE, ~0, 0x82, 0);  //Stop tester loop
				      TCalPrims.EVc_CalAction(EVc_StopPat);
				 }
				 
				if (status) {
					// Handle driver errors.
					printf("FXTMU Verify TED mux mode: TMU driver error : channel=%d\n",
							refChannel);
					DiagOpVar opv_logTimeout   ("LogTimeout",     EXPR_BOOLEAN,  FALSE, __FILE__, __LINE__);
					bool logTimeout = opv_logTimeout.Boolean();
					if (logTimeout == true) {
						DLOG->SetPinFail(refChannel);
					}

					ctmu_fail_bucket[refChannel] = TRUE;
					FailBucket(refChannel, TRUE);  // EVc_Timecal member func.
					CTMU_result = FALSE;
					DLOG->HaltOnError ("Timing Verify -- Halt On Error in TMU TED mux mode Verify");
				}

					//}   // if board->GetTmuFPGARev()
				}   // if diagUseHW()
				else {     // Simulation mode values
					for (int index = 0; index < CAPTURED_EVENTS; index++) {
						results[index] = index * falling_edge_delay;
						mux_results[index] = index * falling_edge_delay;
					}
				}

				// See if measurements are in range
				char buffer[256];
				// Reset the test ID for each crate (TMU), to facilitate analysis of
				// STDF data.  Each TMU should perform the same, and each event (sample)
				// should be as accurate as any other, since cal factors are being
				// applied.
				DLOG->SetParameters(0, -700.0e-12, 700.0e-12);
				snprintf(buffer, sizeof(buffer),
								 "TMU TED Verify Crate %d %13s",
								 crate,
								 ((edge == MSD_TMU_FALLING_EDGE) ? "1st Edge Fall" :
								  "1st Edge Rise"));
				for (unsigned int i = 0; i < CAPTURED_EVENTS; i++) {
					DLOG->DLOGflt.setTestID(TED_TEST_ID + (edge * 20000));
					double adjusted_result =
							static_cast<double>(results[i]) - (falling_edge_delay * i);
					bool status_end = DLOG->TestFloat(refChannel, "", adjusted_result, buffer);
					if (!status_end) {
						ctmu_fail_bucket[refChannel] = TRUE;
						FailBucket(refChannel, TRUE);  // EVc_Timecal member func.
						CTMU_result = FALSE;
						DLOG->HaltOnError("Timing Verify -- Halt On Error in TED Verify");
					}
				}  // for i

				//if (board->GetTmuFPGARev() >= TED_mode_FPGA_rev) {
					DLOG->SetParameters(0, -700.0e-12, 700.0e-12);
					sprintf(buffer, "TMU TED Mux Verify Crate %d %13s",
									crate,
									((edge == MSD_TMU_FALLING_EDGE) ? "1st Edge Fall" :
									 "1st Edge Rise"));
					for (unsigned int i = 0; i < CAPTURED_EVENTS; i++) {
						DLOG->DLOGflt.setTestID(MUX_TEST_ID + (edge * 20000));
						double adjusted_result =
								static_cast<double>(mux_results[i]) - (falling_edge_delay * i);
						bool status = DLOG->TestFloat(refChannel, "", adjusted_result, buffer);
						if (!status) {
							ctmu_fail_bucket[refChannel] = TRUE;
							FailBucket(refChannel, TRUE);  // EVc_Timecal member func.
							CTMU_result = FALSE;
							DLOG->HaltOnError("Timing Calibration -- Halt On Error in TED Mux Verify");
						}
					}  // for i
				//}  // if board->GetTmuFPGARev()

			}  // for (int repeat_idx = 0; repeat_idx < repeat_count; repeat_idx++)
			SetupPin(TCH(refChannel), FALSE);
		}  // for (int crate = 0; crate < TMU_Board_Count; crate++)
	}  // for edge

	return (CTMU_result);
}  // Verify_TED_Calibration()

// This function allows Test_TMU_Calibration() to be called without first
// running calibration.  It does all the necessary levels (and other) setups
// required to run verify.
boolean EVc_TMU_CalClass::tmu_verify(boolean ted_mux)
{
   int32 status;

   CTMU_result = FALSE;   // result is fail (false) until the test completes.

   // SPR 124182 -- check for legal TMU configuration
   get_tmu_config(calValues.installedTMU);
   if (! check_tmu_config(calValues.installedTMU))
   {
	  printf ("\nFXTMU Calibration: Illegal TMU configuration.\n\n");
	  return CTMU_result;
   }

   if (diagUseHW() || (TR_DEBUG(TIMING_CAL, BIT_21, FALSE)))
   {
      status = EVm_InitTMU();
      if (status ==  MSD_UNSUPPORTED_HW) // CTMU not found
         return CTMU_result;
#if 0
      EVm_SetTMUNominalCalFactors(); // Be sure to run cal with uncalibrated TMUs
#endif
      //
      // Get board revisions, etc.
      EVm_ReadBoardInfo(calValues.board_SN, calValues.board_rev, calValues.board_partNum, calValues.board_version);
   }
   else
   {
      sprintf (calValues.board_SN[0], "DEADBEEF");
   }
   DLOG->SetTestTitle("tmu_vrf: Timing Verify");
   DLOG->DLOGflt.setDisplayType(SlotChanDisplay);
   DLOG->DLOGflt.setErrorPresent();
   DLOG->DLOGflt.setChansPerSlot(128);

   //
   // configure pin modes, levels, timing

#if 0
   // 60 nsec is the default period for timing cal.  Enable the next statement
   // if you need another period value.  This won't change the edge placement
   // in EVc_LoadCompositeTiming, however.  A bug?      BJW, 2007-12-10
   LoadPeriod((double) 60.0E-9, (double) 0.0, (int32) -1);
#endif

   LBTP.EVc_SetupCompositePulse();  //Set up modes of all pins defined in CompositePins to produce the composite pulse.
   LBTP.EVc_LoadCompositeTiming(RO_WVFM, -1, TRUE);  //Load timing for composite pulse on all pins using cal factors.
   pin_mode(CompositePins, EV_DRIVER_NC, EV_STROBE_MASK, LOAD_OFF_PIN, __FILE__, __LINE__, FALSE );
   setupLevels(CompositePins);
   //
   setupPattern();

   boolean TMU_result = Verify_TMU_Calibration();
   boolean TED_result = TRUE;
   if (ted_mux)
	   TED_result = Verify_TED_Calibration();
   // Convert the combined result from all verify tests to a boolean, which is
   // what the timecal infrastructure expects.  All tests must pass (TRUE)
   // order for verify to pass.

   boolean combined_result = CTMU_result = (TMU_result && TED_result);
   return combined_result;               // Return pass/fail result

}


