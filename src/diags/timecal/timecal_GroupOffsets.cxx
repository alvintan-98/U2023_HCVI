///////////////////////////////////////////////////////////////////////////////////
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
// Module: timecal_GroupOffsets.cxx
// Created: February 10, 2005
// Description:
//         Class for measuring offsets between pin groups.
//
// History:
//            050210  -mpb- Created from VX6 file.
//            050309  -mpb- SPR  98357 - Add code to allow manual offset measurements.
//            060627  -mpb- SPR 108877 - Modify code to run correctly in simulate.
//            060918  -mpb- SPR 110099 - Update for MX20C TPTCal board.
//            061113  -mpb- SPR 111265 - Add code for proper test ID numbers.
//            070215  -mpb- SPR 112289 - Add code for FXTPCAL3 board type.
//            070315  -mpb- SPR 112289 - Update group offset limits for PECHS cards.
//            070523  -mpb- SPR 114079 - Update group offset code for PECHV cards.
//            071001  -mpb- SPR 115762 - Update code to pick first non-PECHV card for reference.
//            081031  -mpb- SPR 123047 - Update code for new start points depending on trigger TMBD type.
//            100928  -mpb- SPR 129720 - Add check for broken phase detector.
//
////////////////////////////////////////////////////////////////////////////////////

#if !defined(TIMECAL_GROUPOFFSET_HXX)
#include <timecal_GroupOffsets.hxx>
#endif

#if !defined(RTTS_STUBS_H)
#endif

//#if !defined(RTLS_STUBS_H)
//#include <rtls_stubs.h>  //For write_int, read_int, etc.
//#endif

#if !defined(VFILE_HXX)
#endif
#include <signal.h>

#if !defined(DIAGWRAPPERS_HXX)
#include <diagWrappers.hxx>
#endif
#include <verilogSim.hxx>
#include <stdlib.h>
#include "tester_struct.h"              // for ev_ts

#include  "TestExecApi.h"

//#include "Ovi/Ovi.h"

#ifdef LINUX // nedit on linux
const char *defaultEditor = "/usr/X11R6/bin/nedit";
#else        // VI on solaris
const char *defaultEditor = "/usr/dt/bin/dtterm -e /usr/bin/vi";
#endif

BreakOnFail *breakOnFail;
BreakInTest *breakInTest;

extern int32 EVc_isTMBD3(int32 trigChan);

EVc_GroupOffsetClass::
EVc_GroupOffsetClass(EVc_PinAttrs &pin_attrs,
                     EVc_TCalPrims &tcal_prims,
                     EVc_TPTCalClass &tp_ptr,
                     CalDLOG *dlog) :
   EVc_TimeCal(pin_attrs, tcal_prims, dlog),  //Initilization of base class member
   LBTP(tp_ptr),
   CompositePins(PinAttrs.EVc_CompositePins())
{
   int32 tchan;

   for (tchan = 0; tchan < EVc_MAX_GROUPS; tchan++)
      group_offsets[tchan] = 0.0;
}


EVc_GroupOffsetClass::
~EVc_GroupOffsetClass()
{
   ev_MinorId minorId;

   // HW Cleanup
   UINT oviSlot =2;
   ovi->GateOff(oviSlot, VI_CHAN2);
   ovi->Disconnect(oviSlot, VI_CHAN2);
   ovi->GateOff(oviSlot, VI_CHAN3);
   ovi->Disconnect(oviSlot, VI_CHAN3);
   ovi->GateOff(oviSlot, VI_CHAN4);
   ovi->Disconnect(oviSlot, VI_CHAN4);
}

void EVc_GroupOffsetClass::
SetupCompositePulse()
{

  //LBTP.EVc_Setup_LBTP();
   LBTP.EVc_SetupShortedLB();
   LBTP.EVc_SetupCompositePulse();
   LBTP.EVc_LoadCompositeTiming(EVc_CT2, -1, TRUE);  //Load timing for composite pulse on all pins using the cal factors
}

boolean EVc_GroupOffsetClass::
Execute(boolean save_file)
{
   int32 groupIdx;
   int32 errval;
   int32 *errvalptr = &errval;
   double offset_factor[EVc_MAX_GROUPS];  //Calculated offset values for each 64-pin group
   boolean return_val = TRUE;
   boolean mixedSystem = FALSE;
   boolean pechsFound = FALSE;
   boolean pecfx2Found = FALSE;
   boolean pecfxFound = FALSE;

   breakOnFail = breakOnFail->create();
   breakInTest = breakInTest->create();
   DLOG->SetTestTitle("TimeCal Group Offset");
   DLOG->DLOGflt.setTestIDIncrement(0);

   EVc_InitDutSite();  // Initialize OVIs, the DUT power cycling done by the user to switch the DUT 
                       // board will have messed them up
   //
   // Hardware setup, this applies to both group offset methodologies.
   TCalPrims.EVc_CalAction(EVc_LoadTimeCalPat); // Make sure we're set up to run the proper pattern.
   tr_write_int(SQST, ~0, 0x10, 0);              // Select Group Offset Pattern
   connect_pins (CompositePins, (ev_RTLS_relays)(DCL_RELAY),  0, __FILE__, __LINE__, FALSE );  // close relays on all pins.
   pin_mode(CompositePins, EV_DRIVER_NC, EV_STROBE_STATE, LOAD_OFF_PIN, __FILE__, __LINE__, FALSE );
   SetupCompositePulse();  // Set up modes of all pins defined in CompositePins to produce the composite pulse.
   levels(CompositePins, 0.0 , 3.0 , -1.0, -1.0 , 0, 0, 0, 0, 1.5, ev_ts->DynamicConfig.LimPETCL_Lo, ev_ts->DynamicConfig.LimPETCH_Hi);    // setup levels, a 0-3v swing
   tr_write_int(CBALL, -1, 0x3, 0);
   tr_write_int(FAPFM, -1, 0xFFFFFFFF, 0);   // Mask all fails
   tr_write_int(FAFMTMD, -1, 0x300000, 0);   // Turn off fails
   tr_write_int(CBALL, -1, 0x2, 0);

   SetupTrigger();
   
   for (groupIdx = 0; groupIdx < EVc_MAX_GROUPS;  groupIdx++) // Init offset factor array
   {
      if (!diagUseHW())
         offset_factor[groupIdx] = groupIdx * 10e-12;  //Set up dummy number in simulate
      else
         offset_factor[groupIdx] = TR_NO_FLOAT;
   }

   if (diagUseHW())
   {
      for (groupIdx = 0; groupIdx < EVc_MAX_GROUPS;  groupIdx++)
      {
         if (!BoardToCal(groupIdx)) continue;
         if (tr_sp->reset_flag != EVs_RUN_MODE) return(FALSE);

         if (ev_ts->UserConfig.FX_BoardChan_Map[groupIdx * 16] == EVb_PECFX)
            pecfxFound = TRUE;
         else if (ev_ts->UserConfig.FX_BoardChan_Map[groupIdx * 16] == EVb_PECHS)
            pechsFound = TRUE;
         else if (ev_ts->UserConfig.FX_BoardChan_Map[groupIdx * 16] == EVb_PECFX2)
            pecfx2Found = TRUE;
      }
      if (pecfxFound && (pechsFound || pecfx2Found))
         mixedSystem = TRUE;

      if ((LBTP.EVc_LoadBoard_Type() == FXTPCAL2) ||
          (LBTP.EVc_LoadBoard_Type() == MX20CTPCAL) ||
          (LBTP.EVc_LoadBoard_Type() == FXTPCAL3))
      {
         GroupOffsetFXTPCAL2(offset_factor); // calibrate group offsets using the FXTPCAL2 loadboard
      }
      else
      {
         GetUserInput(offset_factor);        // calibrate group offsets using the sucky manual method
      }
      //
      // Hardware cleanup
      disconnect_pins (CompositePins, (ev_RTLS_relays)(DCL_RELAY),  0, __FILE__, __LINE__, FALSE );  // close relays on all pins.
   }

   int32 test_id_save = DLOG->DLOGflt.getTestID();
   
   //
   // Datalogging, check for valid group offset values
   for (groupIdx = 0; groupIdx < EVc_MAX_GROUPS;  groupIdx++)
   {
      int32 channel = groupIdx * 16;
      int32 testIdOff = GetTestID_Off(channel);
      DLOG->DLOGflt.setTestID(test_id_save + testIdOff);

      //Set up group offset limits
      switch (ev_ts->UserConfig.FX_BoardChan_Map[groupIdx * 16])
      {
         case EVb_PECFXHV:
         {
            double HV_Limit = 20e-9;
            if (TR_SymbolExists("HV_GroupLimit"))
            {
               BaseSymbol *symb;
               Expr *ee;

               symb = TR_FindSymbol ("HV_GroupLimit");
               if ((symb != NULL) && (symb->GetType() == EV_TEST_OPTIONS))
               {
                  ee = ((EVO_Option *) symb)->GetContent();
                  if ((ee != NULL) && (ee->GetFundementalType() == EXPR_REAL))
                     HV_Limit = ee->GetValue();
                  printf("Found PECHV GroupOffset limit of %8.4fnS\n", HV_Limit * 1e9);
               }
            }
            DLOG->SetParameters(0.0, -HV_Limit, HV_Limit);  //Set special limits for PECHV.
         }
         break;
         default:
            if (mixedSystem)
               DLOG->SetParameters(0.0, -2.5e-9, 2.5e-9);
            else
               DLOG->SetParameters(0.0, -1.5e-9, 1.5e-9);
         break;
         break;
      }

      if (!BoardToCal(groupIdx)) continue;
      
      int32 stPin = groupIdx * 16, spPin = stPin + 1;
      if (!DLOG->TestFloat(stPin, "Group offset measurement", offset_factor[groupIdx]))
      {
         offset_factor[groupIdx] = 0.0;  //Set offset to default of 0 
         return_val = FALSE;
         int32 pinIdx;
         for (pinIdx = stPin; pinIdx < spPin; pinIdx++)
            DLOG->SetPinFail(pinIdx);
//         DLOG->SetPinFail(groupIdx*16);
      }
   }  //group loop
   //
   // Save cal factors to file
   if (save_file)
   {
      //Now write the offset values to the file
      char  buf[256];  // Temporary storage for VFile
      VFile OutFile(buf, "EVc_GroupOffsetClass", TRUE);

      memset(buf, (char)0, sizeof(buf));

      if (OutFile.fileopen("group_offsets", 1, "wb"))//TestHeadNum()
      {
         printf("Saving group offset file\n");
         for (groupIdx = 0; groupIdx < EVc_MAX_GROUPS;  groupIdx++)
         {
            if (!BoardToCal(groupIdx)) continue;
            fprintf(OutFile.file, "Group %d %f\n", groupIdx, offset_factor[groupIdx] * 1e9);
         }
      }
      else
      {
         printf ("Error: Could not open group_offsets file for write. Cal factors not saved.\n");
      }
   }
   else
   {
      printf("\n****************************************************\n");
      printf("****************************************************\n");
      printf("** WARNING:  Cal files have not been saved due to **\n");
      printf("** the SaveCalFile option being set to FALSE.     **\n");
      printf("****************************************************\n");
      printf("****************************************************\n\n");
   }
   return (return_val);
}  //Execute

//
// Take a measurement using the phase detector on the FXTPCAL2.
// The phase detector output ranges from -15V to +15V, this output is 
// routed to OVI4. Measue output voltage using OVI4
// I'm not sure how to set the voltage measure range on OVI4. We
// could look into that sometime in the future for extra accuracy.
double EVc_GroupOffsetClass::
GetPhaseDetectorMeasurement(double /*v_range*/) // voltage measure range
{
  ev_multi_float vcc;
  double voltage = TR_NO_FLOAT;
  char gpdmMsg[256];

  if (diagUseHW() || (TR_DEBUG(TIMING_CAL, BIT_21, FALSE)))
    {
	ovi->MeasureSetup(2, 4, OVI_MODE_VOLTAGE, OVI_INTERNAL, 1, SAMPLE_PERIOD_MINIMUM, SYNCBUS_LINE_1);
	voltage =  ovi->MeasureVoltage(2, 4);
    }
  else
    {
      voltage = 0;
    }

  breakInTest->now(gpdmMsg, "Get Phase Detector Measurement");
  return (voltage);
}

//
// The pattern never stops, instead it has two loops which are gated by CPU flags 1 and 2.
// Using the CPU flags we switch the pattern from loop to loop so that we can update the
// timeset which is not being looped upon. This prevent having to stop the pattern which
// seems to hose the phase detector. Note that the register field for CPU flag 1 has a bug
// in it (which should be fixed soon), you need to hit the write protect field for CPU flag
// 2 to get it to update.  NOTE: This is NOT a 'keep alive' pattern.  It mearly takes advantage
// of a PATGEN feature that allows writing to timeset memory while the pattern is running.
void  EVc_GroupOffsetClass::
UpdateTimesets(int groupIdx, double offset)
{
  if (diagUseHW() || (TR_DEBUG(TIMING_CAL, BIT_21, FALSE)))
    {
       if (ev_ts->UserConfig.FX_BoardChan_Map[groupIdx * 16] == EVb_PECFX2)
          LBTP.EVc_LoadGroupOffset(0x7, groupIdx, offset);  // Load alternate timeset with offset value
       else
          LBTP.EVc_LoadGroupOffset(0x3F, groupIdx, offset); // Load alternate timeset with offset value
      tr_write_int(IGTSMD, ~0, 0xB, 0);	                // Put pattern into the F1 loop (F2 OFF, F1 ON)
      EVt_delay(5e-3, NULL, __FILE__, __LINE__);  //SPR 123047 - Increase delay from 1mS to 5mS

      LBTP.EVc_LoadGroupOffset(2, groupIdx, offset);    // Load primary timeset with offset value
      tr_write_int(IGTSMD, ~0, 0xC, 0);	                // Put pattern into the F2 loop (F2 ON)
      EVt_delay(5e-3, NULL, __FILE__, __LINE__);  //SPR 123047 - Increase delay from 1mS to 5mS
    }
}

//Measure the offsets between groups using the on-board phase detector.
void EVc_GroupOffsetClass::
GroupOffsetFXTPCAL2(double offset_factor[EVc_MAX_GROUPS])
{
  const double PS_CONVERT = 1000e-12;       // experimentally determined relationship between phase detector output voltage and time
//  double FIRST_OFFSET = -5.500e-9;          // experimentally determined starting point for search, biased toward starting with
  double FIRST_OFFSET = 5.500e-9;          // experimentally determined starting point for search, biased toward starting with
                                            // the TP later than the trigger to avoid the 150pS dead zone on the minus side
  const double GO_PERIOD = 60e-9;           // period used in the group offset search, chosen to match the reference signal
  const double MARGIN = 5e-12;              // stop search when groups match within 5ps
  boolean return_val = TRUE;
  double group_offset_meas[EVc_MAX_GROUPS]; // the measurements get stored here
  int32 groupIdx;
  double offset = FIRST_OFFSET;             // current offset being tested
  double adjustment;                        // adjustment to be applied to offset
  double difference;                        // time different measured by phase detector
  ev_MinorId minorId;
  ev_multi_float voltage, vcc;

  //
  // Iterate over all groups and set up the loadboard to select that group so that the hardware
  // dudes can do TDR measurements
  if (TR_DEBUG(TIMING_CAL, BIT_3, FALSE)) {
    disconnect_pins (CompositePins, (ev_RTLS_relays)(DCL_RELAY),  0, __FILE__, __LINE__, FALSE );  // open relays on all pins.
    while (1) {
      for (groupIdx = 0; groupIdx < 32; groupIdx++)
	{
	  if (tr_sp->reset_flag != EVs_RUN_MODE) return;
	  LBTP.EVc_SetFXTPCAL2Relays (groupIdx); // Point this group to the phase detector
	  EVc_WriteDutBusRegister (2, 0x10);     // flip the relay that takes input from the SMA on the board
	  char buffer[128];
	  sprintf (buffer, "FXTPCAL2 board connected to group %d\n", groupIdx);
	  breakInTest->now(buffer, "Group Offset Calibration");
	}
    }
  }

  int32 trigChan = 0;
  //int32 trigBoard = EVb_PECFX;
  reg_names BdIDReg = ev_name_to_reg_name("PEXBID");
  //Find channel being used for trigger.
  for (groupIdx = 0; groupIdx < EVc_MAX_GROUPS;  groupIdx++)
  {
     if (ev_ts->GetUserBdStatus(BdIDReg, ~0, groupIdx) == INSTALLED)
     {
        trigChan = groupIdx * 16;
        //trigBoard = ev_ts->UserConfig.FX_BoardChan_Map[groupIdx * 16];
        break;
     }
  }

  //Vars used in search repeatability
  double max_search;  //Maximum search value
  double min_search;  //Minimum search value
  double sval_slope;
  double std_deviation;
  double average_search;
  double search_vals[EVc_MAX_GROUPS][EVc_MaxSearchRpt];
  int maxRptCount = 1;
  if ((TR_DEBUG(TIMING_CAL, BIT_9, FALSE)) && diagUseHW())
  {
     if (TR_SymbolExists("CalRepeatCount"))
     {
        BaseSymbol *symb;
        Expr *ee;

        symb = TR_FindSymbol ("CalRepeatCount");
        if ((symb != NULL) && (symb->GetType() == EV_TEST_OPTIONS))
        {
           ee = ((EVO_Option *) symb)->GetContent();
           if ((ee != NULL) && (ee->GetFundementalType() == EXPR_REAL))
              maxRptCount = (int32)ee->GetValue();
//         printf("Found CalRepeatCount OP-VAR of value %d\n", rptcnt);
        }
     }
     else 
        maxRptCount = EVc_MaxSearchRpt;
     printf("Running group offset repeatability %d times - this will cause the test to run slowly\n", maxRptCount);
  }

  int32 maxRepeats = 1;
  int32 maxGrps = 1;
  char  buf[256];  // Temporary storage for VFile
  VFile rpt(buf, "TimeCal::GroupOffsets");

  if ((TR_DEBUG(TIMING_CAL, BIT_9, FALSE)) && diagUseHW())
  {
     for (groupIdx = 0; groupIdx < EVc_MAX_GROUPS;  groupIdx++)
     {
        if (BoardToCal(groupIdx))
           maxGrps++;
     }

     if (rpt.fileopen("group_offset_rpt_data.xyp", -1, "wb"))
     {
        fprintf(rpt.file, "plot_title Group Offset Search Repeatability\n");
        fprintf(rpt.file, "x_title Loop Number\n");
        fprintf(rpt.file, "y_title Search Result\n");
        fprintf(rpt.file, "y_unit nS\n");
        fprintf(rpt.file, "lines\n");
        fprintf(rpt.file, "user_grids\n");
        fprintf(rpt.file, "user_grid_x_step 10\n");
        fprintf(rpt.file, "number_sets %d\n", maxGrps);
     }
     maxRepeats = maxRptCount;  //EVc_MaxSearchRpt;
  }

  int32 srchcnt = 0;
  for (srchcnt = 0; srchcnt < maxRepeats; srchcnt++)
  {
     if (tr_sp->reset_flag != EVs_RUN_MODE) return;

     TR_DEBUG1(TIMING_CAL, BIT_9, FALSE, "\n\nGroup offset calibration loop %2d", srchcnt);
  //
  // Init group offset factors
  for (groupIdx = 0; groupIdx < EVc_MAX_GROUPS; groupIdx++)
    {
      group_offset_meas[groupIdx] = TR_NO_FLOAT;
    }
  //
  // Overall hardware setup for test
  if (diagUseHW() || (TR_DEBUG(TIMING_CAL, BIT_21, FALSE)))
  {
      // OVI4 is used to measure the phase detector output
      // OVI3 provides the reference level for the channel comparator
      // OVI2 is the reference for the trigger signal
      // Voltages are x -4 (board divides by 4 and inverts)

      UINT oviSlot =2;

      // Force voltage on OVI3
      voltage = -5;  //1.25V realized at comparator

      ovi->SetVoltage(oviSlot, VI_CHAN3, voltage, 20.0e-3,-20.0e-3, VI_RANGE_1A, VI_RANGE_16V);
      ovi->ConnectLocalGroundSense(oviSlot, VI_RELAY_CLOSE);
      ovi->Connect(oviSlot, VI_CHAN3, OVI_REMOTE);
      ovi->GateOn(oviSlot, VI_CHAN3);


      // Force voltage on OVI2
      voltage = -1.4;  //350mV realized at comparator

      ovi->SetVoltage(oviSlot, VI_CHAN2, voltage, 20.0e-3,-20.0e-3, VI_RANGE_1A, VI_RANGE_16V);
      ovi->ConnectLocalGroundSense(oviSlot, VI_RELAY_CLOSE);
      ovi->Connect(oviSlot, VI_CHAN2, OVI_REMOTE);
      ovi->GateOn(oviSlot, VI_CHAN2);

      // Connect OVI4 to the DUT board
      ovi->ConnectLocalGroundSense(oviSlot, VI_RELAY_CLOSE);
      ovi->Connect(oviSlot, VI_CHAN4, OVI_REMOTE);
  }

  EVt_delay(1000e-3, NULL, __FILE__, __LINE__);        // delay to let OVIs settle

  for (groupIdx = 0; groupIdx < EVc_MAX_GROUPS;  groupIdx++)
    {
      int failCount = 0;
      if (!BoardToCal(groupIdx)) continue;
      if (tr_sp->reset_flag != EVs_RUN_MODE) return;
      printf (".");

      if (diagUseHW() || (TR_DEBUG(TIMING_CAL, BIT_21, FALSE)))
	{
	  // Force all pins ON and LOW and mask all drive marker outputs.
	  tr_write_int(CBALL, ~0, 3, 0);
	  tr_write_int(FAFMTMD, ~0, FORCE_ON_LO, 0);
	  tr_write_int(CBALL, ~0, 2, 0);

	  LBTP.EVc_SetFXTPCAL2Relays (groupIdx); // Point this group to the phase detector
	  //
	  // Let this group's channels drive
	  int32 start_group = groupIdx*16, stop_group = (groupIdx+1)*16;
	  for (int channel = start_group; channel < stop_group; channel++)
            tr_write_int (FAFMTMD, ~channel, FORCE_CLEAR, 0);

	}

      if (tr_sp->reset_flag != EVs_RUN_MODE) return;

      //for TMBD3 we need a different starting point for the search.
//      if (EVc_isTMBD3(groupIdx * 16))
      if (EVc_isTMBD3(trigChan))
      {
         TR_DEBUG0(TIMING_CAL, BIT_2, FALSE, "Running cal with TMBD3 providing trigger");
        //NOTE: These values work on a EX system (s50016) with TMP
         if (ev_ts->UserConfig.FX_BoardChan_Map[groupIdx * 16] == EVb_PECFX)
            FIRST_OFFSET = 5.500e-9;
         else if (ev_ts->UserConfig.FX_BoardChan_Map[groupIdx * 16] == EVb_PECFXHV)
            FIRST_OFFSET = 0.0;
         else  //PECFX2, PECHS
            FIRST_OFFSET = 6.500e-9;
      }
      else
      {
         //NOTE: These values work on a LX system in Japan with TMBD1
         if (ev_ts->UserConfig.FX_BoardChan_Map[groupIdx * 16] == EVb_PECFX)
            FIRST_OFFSET = 5.500e-9;
         else if (ev_ts->UserConfig.FX_BoardChan_Map[groupIdx * 16] == EVb_PECFXHV)
            FIRST_OFFSET = 0.0e-9;
         else  //PECFX2, PECHS
            FIRST_OFFSET = 4.500e-9;
      }

      difference = MARGIN; // init to a value that will fail

      offset = FIRST_OFFSET;
      int fail_count = 0;
      int failFlag = 0;
      int iterations = 0;
      double lastMeasurement = TR_NO_FLOAT;
      char gpMsg[64];

      UpdateTimesets (groupIdx, 0.0);  //Make sure that everyone starts at the same place

      TCalPrims.EVc_CalAction(EVc_StartPat);
      sprintf(gpMsg, "After pattern start for group %d (pins %d -> %d)\n", groupIdx, groupIdx * 16, (groupIdx * 16) + 15);
      breakInTest->now(gpMsg, "Group Offset Calibration");

      while (fabs(difference) >= MARGIN)
	{
	  if (tr_sp->reset_flag != EVs_RUN_MODE) return;

	  UpdateTimesets (groupIdx, offset);
	  EVt_delay(100e-3, NULL, __FILE__, __LINE__);        // delay to let phase detector settle
	  double measurement = GetPhaseDetectorMeasurement(lastMeasurement);
	  difference = measurement * PS_CONVERT;
	  lastMeasurement = measurement;

          TR_DEBUG3(TIMING_CAL, BIT_2, FALSE, "Group %d count %d difference = %fpS\n", groupIdx, fail_count, difference * 1e12);

	  if (fabs(difference) > 13e-9) { // phase detector is full scale, sometimes it comes up that
	                                  // way and if you reverse the order of the signals you can
	                                  // unstick it
	    if (fail_count < 5) {
              TR_DEBUG2(TIMING_CAL, BIT_2, FALSE, "Group %d phase detector measurement %fpS out of range", groupIdx, difference * 1e12); 
              double mkrTweak = 10e-9;
              if (ev_ts->UserConfig.FX_BoardChan_Map[groupIdx * 16] == EVb_PECFXHV)
              {
                 //SPR 125694 - Choose different tweak for TMBD3/TMP
                 if (EVc_isTMBD3(trigChan))
                    mkrTweak = 5e-9;

                 if (TR_SymbolExists("MarkerTweak"))
                 {
                    BaseSymbol *symb;
                    Expr *ee;

                    symb = TR_FindSymbol ("MarkerTweak");
                    if ((symb != NULL) && (symb->GetType() == EV_TEST_OPTIONS))
                    {
                       ee = ((EVO_Option *) symb)->GetContent();
                       if ((ee != NULL) && (ee->GetFundementalType() == EXPR_REAL))
                          mkrTweak = ee->GetValue();
                       printf("Found MarkerTweak of %8.4fnS\n", mkrTweak * 1e9);
                    }
                 }
              }

              TR_DEBUG2(TIMING_CAL, BIT_2, FALSE, "Group %d  - Applying marker tweak of = %fnS\n", groupIdx, mkrTweak * 1e9);

              UpdateTimesets (groupIdx, FIRST_OFFSET + mkrTweak);
              UpdateTimesets (groupIdx, FIRST_OFFSET - mkrTweak);

	      fail_count++;
	      continue;
	    }  //if (fail_count < 5)
	    else
	      {
		printf ("Group %d, phase detector measures full scale.\n", groupIdx);
		failFlag = 1;
	      }
	  }  //if (fabs(difference) > 13e-9)
	  iterations++;
	  if (iterations > 50)
	    {
	      printf ("Group %d, could not converge on a measurement\n", groupIdx);
	      failFlag = 1;
	    }
	  adjustment = -difference * .9;  // only adjust to 90% of the difference so we don't overshoot

	  char diffstr[128];
	  sprintf (diffstr, "%7.3fpS", (float)difference*1e12);

	  TR_DEBUG4(TIMING_CAL, BIT_2, FALSE, 
		    "GOLB_measure: Group %d measured %s difference at %7.3fps offset. Applying %7.3fps correction",
		    groupIdx, diffstr, (float)offset*1e12, (float)adjustment*1e12);

	  offset += adjustment; // Apply the correction

	  if (failFlag)
	    {
	      offset = difference = 0e-9;
	      breakOnFail->now ("group measurement failed");
	      printf ("Group %d measurement failed\n", groupIdx);
	      for (int pinIdx=groupIdx*16; pinIdx < (groupIdx+1)*16; pinIdx++)
		if (offset_factor[groupIdx] == TR_NO_FLOAT)
		  DLOG->DLOGflt.fail(pinIdx);
		else
		  DLOG->DLOGflt.pass(pinIdx);
//	      break; // break out of the while loop
	    }

	  if (TR_DEBUG(TIMING_CAL, BIT_30, FALSE))
          {
//	      UpdateTimesets (groupIdx, offset);
//	      EVt_delay(100e-3, NULL, __FILE__, __LINE__);        // delay to let phase detector settle
//	      measurement = GetPhaseDetectorMeasurement(lastMeasurement);
//	      printf ("Group %d final measurement=%fv, phases should be matched\n", groupIdx, measurement);
               printf ("Group %d measurement %d\n", groupIdx, iterations);
	      EV_BreakPoint("BREAKPOINT after group offset.......");
          }

	  if (failFlag)
             break; // break out of the while loop
	}  //while (fabs(difference) >= MARGIN)

      //SPR 129720 - Check for pass on first test - indicates probable bad phase detector
      if (iterations == 1)
      {
         printf("Phase match found in 1 search iterations for group %d - possible bad phase detector on TPCAL board\n", groupIdx);

         breakOnFail->now ("Group measurement failed - pattern running");

         for (int pinIdx=groupIdx*16; pinIdx < (groupIdx+1)*16; pinIdx++)
            DLOG->DLOGflt.fail(pinIdx);
      }

      group_offset_meas[groupIdx] = offset;
      search_vals[groupIdx][srchcnt] = group_offset_meas[groupIdx];

      if ((TR_DEBUG(TIMING_CAL, BIT_9, FALSE)) && diagUseHW())
      {
         TR_DEBUG3(TIMING_CAL, BIT_2, FALSE, "GOLB_measure: Group %d (Repeat count %d) final offset = %7.3fps correction",
                   groupIdx, srchcnt, group_offset_meas[groupIdx] * 1e12);
      }
      else
      {
         TR_DEBUG2(TIMING_CAL, BIT_2, FALSE, "GOLB_measure: Group %d final offset = %7.3fps correction", groupIdx, group_offset_meas[groupIdx] * 1e12);
      }

      if (diagUseHW() || (TR_DEBUG(TIMING_CAL, BIT_21, FALSE)))
	{
	  tr_write_int(TSSMODE, ~0, 0xA, 0);  //Stop tester loop
	  TCalPrims.EVc_CalAction(EVc_StopPat);
	} 
    }  //Group loop

  //
  // HW Cleanup
  UINT oviSlot =2;
  ovi->SetVoltage(oviSlot, VI_CHAN3, voltage, 20.0e-3,-20.0e-3, VI_RANGE_1A, VI_RANGE_16V);
  ovi->GateOff(oviSlot, VI_CHAN3);
  ovi->Disconnect(oviSlot, VI_CHAN3);

  ovi->SetVoltage(oviSlot, VI_CHAN2, voltage, 20.0e-3,-20.0e-3, VI_RANGE_1A, VI_RANGE_16V);
  ovi->GateOff(oviSlot, VI_CHAN2);
  ovi->Disconnect(oviSlot, VI_CHAN2);

  ovi->SetVoltage(oviSlot, VI_CHAN4, voltage, 20.0e-3,-20.0e-3, VI_RANGE_1A, VI_RANGE_16V);
  ovi->GateOff(oviSlot, VI_CHAN4);
  ovi->Disconnect(oviSlot, VI_CHAN4);

  }  //Repeat loop

  if ((TR_DEBUG(TIMING_CAL, BIT_9, FALSE)) && diagUseHW())
  {
     printf("\n");
     for (groupIdx = 0; groupIdx < EVc_MAX_GROUPS;  groupIdx++)
     {
        int failCount = 0;
        if (!BoardToCal(groupIdx)) continue;
        if (tr_sp->reset_flag != EVs_RUN_MODE) return;

        ProcessRepeatInfo(&search_vals[groupIdx][0], &min_search, &max_search, &sval_slope, &std_deviation, &average_search, maxRepeats);

        DLOG->DLOGflt.printf("Group %4d, min_search = %10.6fnS, max_search = %10.6fnS\n",
                             groupIdx, min_search * 1e9, max_search * 1e9);
        DLOG->DLOGflt.printf("    spread = %10.6fpS, slope = %10.6f, standard deviation = %10.6fpS, average_search = %10.6fnS\n",
                             fabs(min_search - max_search) * 1e12, sval_slope * 1e12, std_deviation * 1e12, average_search * 1e9);

        if (rpt.file)
        {
           fprintf(rpt.file, "data Group_%d\n", groupIdx);

//           for (srchcnt = 0; srchcnt < EVc_MaxSearchRpt; srchcnt++)  //Get average of all searches
           for (srchcnt = 0; srchcnt < maxRptCount; srchcnt++)  //Get average of all searches
           {
              if (tr_sp->reset_flag != EVs_RUN_MODE) return;

              fprintf(rpt.file, " %4d  %10.5f\n", srchcnt, search_vals[groupIdx][srchcnt] * 1e9);
           }
        }
     }  //Group loop
  }

  printf ("\n");
  //In a mixed card system (i.e. a system with PECHV and other PECs we need to find
  //and use the first non-PECHV card as a reference for calculating group offset
  //values.  This is because there is a large offset associated with the PECHV cards
  //and using a non-PECHV should help minimize cal factors on non-PECHV cards.
  double first_PEC_Val = 0.0;
  boolean PEC_Found = FALSE;  //non-PECHV found
  for (groupIdx = 0; groupIdx < EVc_MAX_GROUPS;  groupIdx++)
  {
     if ((ev_ts->UserConfig.FX_BoardChan_Map[groupIdx * 16] == EVb_PECFX) ||
         (ev_ts->UserConfig.FX_BoardChan_Map[groupIdx * 16] == EVb_PECHS) ||
         (ev_ts->UserConfig.FX_BoardChan_Map[groupIdx * 16] == EVb_PECFX2))
     {
        first_PEC_Val = group_offset_meas[groupIdx];
        TR_DEBUG2(TIMING_CAL, BIT_2, FALSE, "First group = %d, offset meas = %fpS", groupIdx, group_offset_meas[groupIdx] * 1e12);
        PEC_Found = TRUE;
        break;
     }
  }

  //if we don't find something other than a PECHV then take the first installed PEC value
  if (!PEC_Found)
  {
     for (groupIdx = 0; groupIdx < EVc_MAX_GROUPS;  groupIdx++)
     {
         if (ev_ts->GetUserBdStatus(BdIDReg, ~0, groupIdx) == INSTALLED)
         {
            first_PEC_Val = group_offset_meas[groupIdx];
            TR_DEBUG2(TIMING_CAL, BIT_2, FALSE, "First PECHV group = %d, offset meas = %fpS", groupIdx, group_offset_meas[groupIdx] * 1e12);
            break;
         }
     }
  }
     
  //
  // Calculate group offset calibration factors.
  for (groupIdx = 0; groupIdx < EVc_MAX_GROUPS;  groupIdx++)
    {
      if (!BoardToCal(groupIdx)) continue;

      offset_factor[groupIdx] = first_PEC_Val - group_offset_meas[groupIdx];   
      TR_DEBUG2(TIMING_CAL, BIT_2, FALSE, "group %d offset factor = %7.1fpS", 
                groupIdx, offset_factor[groupIdx]*1e12);
    }
}  //GroupOffsetFXTPCAL2


//NOTE: This is no longer used.  It was intended as a stop-gap measure while the new group offset
//loadboards were being developed.  It allows the user to manually measure the group to group
//offsets via a specialized loadboard that has MMCX connectors on it that connect to each of the
//group dots.
void EVc_GroupOffsetClass::
GetUserInput(double offset_factor[EVc_MAX_GROUPS])
{
   int32 firstpec = -1;
   int32 groupIdx;
   char TPCal_JackNames[MAX_TESTER_PINS_ARRAYSIZE / 16][128];
   static int fxtpcal_group_order[EVc_MAX_GROUPS] = {
      6, 4, 2, 0, 1, 3, 5, 7, 30, 28, 26, 24, 25, 27, 29, 31,
      14, 12, 10, 8, 9, 11, 13, 15, 22, 20, 18, 16, 17, 19, 21, 23 };

   TCalPrims.EVc_CalAction(EVc_StartPat);

   strcpy(TPCal_JackNames[0],  "P4  / J1_SLOT_16 / Channels   0 -  15");  //   0 - 15
   strcpy(TPCal_JackNames[1],  "P5  / J1_SLOT_18 / Channels  16 -  31");  //  16 - 31
   strcpy(TPCal_JackNames[2],  "P3  / J1_SLOT_15 / Channels  32 -  47");  //  32 - 47
   strcpy(TPCal_JackNames[3],  "P6  / J1_SLOT_19 / Channels  48 -  63");  //  48 - 63
   strcpy(TPCal_JackNames[4],  "P2  / J1_SLOT_14 / Channels  64 -  79");  //  64 - 79
   strcpy(TPCal_JackNames[5],  "P7  / J1_SLOT_20 / Channels  80 -  95");  //  80 - 95
   strcpy(TPCal_JackNames[6],  "P1  / J1_SLOT_13 / Channels  96 - 111");  //  96 - 111
   strcpy(TPCal_JackNames[7],  "P8  / J1_SLOT_21 / Channels 112 - 127");  // 112 - 127

   strcpy(TPCal_JackNames[8],  "P12 / J2_SLOT_16 / Channels 128 - 143");  // 128 - 143
   strcpy(TPCal_JackNames[9],  "P13 / J2_SLOT_18 / Channels 144 - 159");  // 144 - 159
   strcpy(TPCal_JackNames[10], "P11 / J2_SLOT_15 / Channels 160 - 175");  // 160 - 175
   strcpy(TPCal_JackNames[11], "P14 / J2_SLOT_19 / Channels 176 - 191");  // 176 - 191
   strcpy(TPCal_JackNames[12], "P10 / J2_SLOT_14 / Channels 192 - 207");  // 192 - 207
   strcpy(TPCal_JackNames[13], "P15 / J2_SLOT_20 / Channels 208 - 223");  // 208 - 223
   strcpy(TPCal_JackNames[14], "P9  / J2_SLOT_13 / Channels 224 - 239");  // 224 - 239
   strcpy(TPCal_JackNames[15], "P16 / J2_SLOT_21 / Channels 240 - 255");  // 240 - 255

   strcpy(TPCal_JackNames[16], "P20 / J3_SLOT_16 / Channels 256 - 271");  // 256 - 271
   strcpy(TPCal_JackNames[17], "P21 / J3_SLOT_18 / Channels 272 - 287");  // 272 - 287
   strcpy(TPCal_JackNames[18], "P19 / J3_SLOT_15 / Channels 288 - 303");  // 288 - 303
   strcpy(TPCal_JackNames[19], "P22 / J3_SLOT_19 / Channels 304 - 319");  // 304 - 319
   strcpy(TPCal_JackNames[20], "P18 / J3_SLOT_14 / Channels 320 - 335");  // 320 - 335
   strcpy(TPCal_JackNames[21], "P23 / J3_SLOT_20 / Channels 336 - 351");  // 336 - 351
   strcpy(TPCal_JackNames[22], "P17 / J3_SLOT_14 / Channels 352 - 367");  // 352 - 367
   strcpy(TPCal_JackNames[23], "P24 / J3_SLOT_20 / Channels 368 - 383");  // 368 - 383

   strcpy(TPCal_JackNames[24], "P28 / J4_SLOT_16 / Channels 384 - 399");  // 384 - 399
   strcpy(TPCal_JackNames[25], "P29 / J4_SLOT_18 / Channels 400 - 415");  // 400 - 415
   strcpy(TPCal_JackNames[26], "P27 / J4_SLOT_15 / Channels 416 - 431");  // 416 - 431
   strcpy(TPCal_JackNames[27], "P30 / J4_SLOT_19 / Channels 432 - 447");  // 432 - 447
   strcpy(TPCal_JackNames[28], "P26 / J4_SLOT_14 / Channels 448 - 463");  // 448 - 463
   strcpy(TPCal_JackNames[29], "P31 / J4_SLOT_20 / Channels 464 - 479");  // 464 - 479
   strcpy(TPCal_JackNames[30], "P25 / J4_SLOT_14 / Channels 480 - 495");  // 480 - 495
   strcpy(TPCal_JackNames[31], "P32 / J4_SLOT_20 / Channels 496 - 511");  // 496 - 511

   double userInput[EVc_MAX_GROUPS];
   int uncalibrated_groups = 0;

   boolean make_meas = (boolean)tr_error_handler (ERR_YES_NO, STD_CAL, ERR_TR, "!ERROR_1_STR", 0, NULL, -1, "Do you wish to measure the offsets?");
   if (!make_meas)
      return;

   for (groupIdx = 0; groupIdx < EVc_MAX_GROUPS; groupIdx++)
   {
      userInput[groupIdx] = TR_NO_FLOAT;
   }
   do
   {
      uncalibrated_groups = 0;
      printf ("Manual group offset calibration:\n");
      printf ("Spawning editor with calibration procedure...\n");

      char calfiles_path[1024];
      memset(calfiles_path, (char)0, sizeof(calfiles_path));
      calpath (calfiles_path);  //Call calpath function - defined in VFile.cxx
      char userInputFileName[512], syscommand[512];
      snprintf (userInputFileName, 512, "%s/%s", calfiles_path, "group_offsets_UserInput");
      FILE *userInputFile = fopen (userInputFileName, "w");
      fprintf (userInputFile, "// Configure the Wavecrest-DTS 2070/2075:\n");
      fprintf (userInputFile, "//    Use the 4 directional buttons to select which setting to change.\n");
      fprintf (userInputFile, "//    Use the up/down buttons to change the setting.\n");
      fprintf (userInputFile, "//    For the function, select TPD++ (FCN: TPD++)\n");
      fprintf (userInputFile, "//    For trigger levels, select 50%% - 50%% (TR: 50%%-50%%)\n");
      fprintf (userInputFile, "//    For channels, select 1-2 (CH:1-2)\n");
      fprintf (userInputFile, "//    Push the Cont button to enable continuous measurements.\n");
      fprintf (userInputFile, "//    Push the Auto button to enable automatic triggering.\n");
      fprintf (userInputFile, "// Connect the Wavecrest-DTS 2070/2075 to the tester:\n");            
      fprintf (userInputFile, "//    Connect the SMA cable from the tester trigger to channel 1 on the Wavecrest.\n");
      fprintf (userInputFile, "//    Put a 6dB attenuator on Channel 2 of the Wavecrest.\n");
      fprintf (userInputFile, "//    Connect the SMA to MMCX cable from the attenuator on Channel 2 to the jacks on the FXTPCAL board.\n");
      fprintf (userInputFile, "//    The jack identifier for each group is listed below.\n");
      fprintf (userInputFile, "//    Connect the cable to the appropriate jack for group 0.\n");
      fprintf (userInputFile, "// Take the group offset measurements:\n");            
      fprintf (userInputFile, "//    Press the Pulse Find button to measure the input levels.\n");
      fprintf (userInputFile, "//    Read the measurement off of the Wavecrest-DTS (MEAS=) and enter it below\n");
      fprintf (userInputFile, "//       in place of the ??? next to the group entry. Enter the measurement in nS.\n");
      fprintf (userInputFile, "//    Note that the Wavecrest displays the measurement in pS.\n");
      fprintf (userInputFile, "//    Move the MMCX cable to the appropriate jack for the next group and repeat measurement.\n");
      fprintf (userInputFile, "//    \n");
      fprintf (userInputFile, "// When each group has been measured, save and exit this file.\n");
      fprintf (userInputFile, "\n");
      for (int pecIdx = 0; pecIdx < 32; pecIdx++)
      {
         int group = fxtpcal_group_order[pecIdx];
         if (!BoardToCal(group)) continue;
         if (firstpec == -1)   // firstpec is what we normalize to
            firstpec = pecIdx;
         fprintf (userInputFile, "Group %2d ???nS // %s\n", group, TPCal_JackNames[group]);
      }
      fclose (userInputFile);
      breakInTest->now("Perform measurements now", "Group Offset Calibration");
      snprintf (syscommand, 512, "/bin/chmod 666 %s", userInputFileName);
      /*int sys_result =*/ system(syscommand);

            
      const char *editorName = getenv ("EDITOR");
      // vi doesn't pop up its own window, so if we want to use it,
      // pop it up in a dtterm
      if (editorName)
         if (strstr (editorName, "vi"))
            editorName = defaultEditor;
      //
      // if EDITOR env variable wasn't set, pop up vi in a dtterm
      if (editorName == NULL)
         editorName = defaultEditor;

      snprintf (syscommand, 512, "%s %s", editorName, userInputFileName);
      /*sys_result =*/ system(syscommand);

      userInputFile = fopen (userInputFileName, "r");
      if (!userInputFile)
         printf ("Error: Failed to open %s\n", userInputFileName); //SPR 161389 
            
      char inputline[1024];
      char *line_ptr = NULL;
      while ((line_ptr = fgets(inputline, 1024, userInputFile)) != NULL)
      {
         if (strncmp (inputline, "Group ", 6)) continue;
         int32 groupNumber = TR_NO_INT;
         double measurement = TR_NO_FLOAT;
         sscanf (inputline, "Group %d %lfnS\n", &groupNumber, &measurement);

         if (groupNumber == TR_NO_INT || measurement == TR_NO_FLOAT)
         {
            printf ("Bad line in group offsets file: %s", inputline);
            uncalibrated_groups++;
         }
         if (groupNumber >= 0 && groupNumber < EVc_MAX_GROUPS)
            userInput[groupNumber] = measurement * 1e-9;
      }
      fclose (userInputFile);
      snprintf (syscommand, 512, "/bin/rm -f %s", userInputFileName);
      /*sys_result =*/ system(syscommand);

      //
      // Normalize all measurements to group 0. Check them and flag the ones that don't look correct.
      for (groupIdx = firstpec; groupIdx < EVc_MAX_GROUPS; groupIdx++)
      {
         if (tr_sp->reset_flag != EVs_RUN_MODE) return;
         if (!BoardToCal(groupIdx)) continue;
            
         offset_factor[groupIdx] = userInput[groupIdx] - userInput[firstpec];
         if (fabs(offset_factor[groupIdx]) > 1.5e-9)
         {
            printf ("*** Group %d offset=%f\n", groupIdx, offset_factor[groupIdx]*1e9);
            uncalibrated_groups++;
         }
         else
            printf ("Group %d offset=%f\n", groupIdx, offset_factor[groupIdx]*1e9);
      }
            
      if (uncalibrated_groups) {
         char buf2[256];
         sprintf(buf2,"\n***ERROR*** It looks as though some measurements were entered incorrectly, would you like to try again?");
         bool recheck = boolean(tr_error_handler (ERR_YES_NO, TIMING_CAL, ERR_TR, "!ERROR_1_STR", 0, NULL, -1, buf2));
         if (recheck == FALSE)
         {
            uncalibrated_groups = 0; // let the loop end
         }
         else
         {
            //
            // Reset the cal factors
            if (uncalibrated_groups > (EVc_MAX_GROUPS/2))
               for (groupIdx = firstpec; groupIdx < EVc_MAX_GROUPS; groupIdx++)
                  offset_factor[groupIdx] = TR_NO_FLOAT;
         }
      }
   }
   while (uncalibrated_groups);

   //
   // Datalog results
   for (groupIdx = firstpec; groupIdx < EVc_MAX_GROUPS; groupIdx++)
   {
      if (!BoardToCal(groupIdx)) continue;
      for (int pinIdx=groupIdx*16; pinIdx < (groupIdx+1)*16; pinIdx++)
         if (offset_factor[groupIdx] == TR_NO_FLOAT)
            DLOG->DLOGflt.fail(pinIdx);
         else
            DLOG->DLOGflt.pass(pinIdx);
   }
   tr_write_int(TSSMODE, ~0, 0xA, 0);  //Stop tester loop
   TCalPrims.EVc_CalAction(EVc_StopPat);
} // GetUserInput

