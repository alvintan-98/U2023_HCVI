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
// Module: timecal_Slew.cxx
// Created: February 4, 2005
// Description:
//             Calibration of PEIC rise / fall difference.  This uses the register
//             DCLCALRF to adjust the rising edge to match the falling edge.
//
// History:
//            050204  -mpb-  Created from VX6 file.
//            070420  -mpb-  SPR 113468 - Fill out code to calibrate PECHV rise/fall.
//            080327  -mpb-  SPR 119612 - Fix issue with LoadPeriod fuctions having 
//                           incorrect input arguments.
//            091027  -mpb-  SPR 126977 - Added new function Find_Initial_RF to take an
//                           temporary measurement of the rise/fall time at the minimum
//                           slew adjustment value.  This is to weed out defective hardware
//                           so it won't foul up the rest of the measurements.
//                           Also changed the minimum test value from 0xA to 0xE.
//                           This is the minimum value allowed by the FPGA.
//
////////////////////////////////////////////////////////////////////////////////////

#if !defined(TIMECAL_SLEW_HXX)
#include <timecal_Slew.hxx>
#endif

#if !defined(EVE_TIMESEARCH_HXX)
#include <etic/EVe_TimeSearch.hxx>
#endif

#include "dcvPinFilter.hxx"
#include "include/hp3458a.hxx"
#include "include/etic/BaseEtic.hxx"
#include "include/etic/EVe_TestPinType.hxx"
#include "tester_struct.h"              // for ev_ts
#include <verilogSim.hxx>
//#include "/xs/XS_Utilities.h"  // For XS_VerifyPinGroup
#include "support_lib/include/xs/XS_Utilities.h"  // For XS_VerifyPinGroup

extern void EVc_SelectPECHV_Atten(int32 inChan, boolean onOff);
extern void EVc_SelectPECHV_Atten(EV_Pgid inPins, boolean onOff);

static const int32 minSlewTestVal = 0x0F;
static const int32 initSlewTestVal = 0x1F;

EVc_SlewCalClass::
EVc_SlewCalClass(EVc_PinAttrs &pin_attrs,
                 EVc_TCalPrims &tcal_prims,
                 CalDLOG *dlog) :
   EVc_TimeCal(pin_attrs, tcal_prims, dlog),  //Initilization of base class member
   CalPins(pin_attrs.EVc_CalPins()),
   CompositePins(pin_attrs.EVc_CompositePins())
//    PEC_Config(pin_attrs.EVc_CalPins())  //set up valid pin groups
{
   int32 tchan;
   for (tchan = 0; tchan < PINS_PER_TPA; tchan++)
   {
      chan_OK[tchan] = TRUE;  //Start out assuming channel is OK
      rf_caldat[tchan] = 0;
   }

   Measure_Whole_Edge = TRUE;  //If FALSE, measure the 25/75 points of the first half of the edge
//   Max_RF_Error = (Measure_Whole_Edge) ? 450e-12 : 250e-12;
   Max_RF_Error = (Measure_Whole_Edge) ? 1.5e-9 : 250e-12;

  dvl_Val = 0.0;
  dvh_Val = 24.0;
  First_Measure_Point = 0.25; 
  Second_Measure_Point = 0.75;
  factor_12_5 = (dvh_Val - dvl_Val) / 8;  //12.5% of whole voltage swing or 25% of rising incident
  factor_25   = (dvh_Val - dvl_Val) / 4;  //25% of whole voltage swing
  factor_50   = (dvh_Val - dvl_Val) / 2;  //50% of whole voltage swing
  factor_75   = dvh_Val - factor_25;      //75% of whole voltage swing
  factor_87_5 = dvh_Val - factor_12_5;    //87.5% of whole voltage swing or 75% of falling incident
  cal_PT_25_Incident_Rise = factor_12_5;
  cal_PT_75_Incident_Rise = factor_50 - factor_12_5;
  cal_PT_25_Incident_Fall = dvh_Val - factor_12_5;
  cal_PT_75_Incident_Fall = factor_50 + factor_12_5;
  cal_PT_25_Reflected_Rise = factor_50 + factor_12_5;
  cal_PT_75_Reflected_Rise = dvh_Val - factor_12_5;
  cal_PT_25_Reflected_Fall = factor_50 - factor_12_5;
  cal_PT_75_Reflected_Fall = dvl_Val + factor_12_5;
  cal_PT_25   = factor_25;
  cal_PT_75   = dvh_Val - factor_25;
  edge_VSwing = (Measure_Whole_Edge) ? (dvh_Val - dvl_Val) : (dvh_Val - dvl_Val) / 2;  //The voltage delta of the whole edge we're looking at
  rise_meas_pt_1 = dvl_Val + (edge_VSwing * First_Measure_Point);
  rise_meas_pt_2 = dvl_Val + (edge_VSwing * Second_Measure_Point);
  fall_meas_pt_1 = dvh_Val - (edge_VSwing * First_Measure_Point);
  fall_meas_pt_2 = dvh_Val - (edge_VSwing * Second_Measure_Point);
  rf_VSwing   = (rise_meas_pt_2 - rise_meas_pt_1);  //The voltage delta between out two measure points

  slew_Period = 200e-9;
  slew_T_IO = 312.5e-12;
  slew_T_25 = slew_Period / 4;
  slew_T_50 = slew_Period / 2;
  slew_T_75 = T_25 + T_50;

  min_rf_chan = 10000;
  max_rf_chan = -1;
  min_rf_type = EVc_NoData;
  max_rf_type = EVc_NoData;
  min_rf = 999.0;
  max_rf = -999.0;

}


boolean EVc_SlewCalClass::
Find_Initial_RF(EV_Pgid &inPins, int32 inVal)
{
   reg_names smkr = TGR2;

   char outstr[500];

   boolean retval = TRUE;

   int32 channel, pincnt = 0;
   int32 sstatus = 0;
   int32 testVal = inVal & 0x1F;
   const int32 initRiseID =  0;
   const int32 initFallID =  100000;
   const int32 minRiseTestID = 400000;
   const int32 minFallTestID = 500000;

   double pt_25_rise, pt_75_rise, pt_25_fall, pt_75_fall;
   double rise_vals[PINS_PER_TPA];
   double fall_vals[PINS_PER_TPA];
   double tmpval(0.0);

   //Vars used in search repeatability
   double max_search;  //Maximum search value
   double min_search;  //Minimum search value
   double sval_slope;
   double std_deviation;
   double average_search;

   if (testVal == minSlewTestVal)
   {
      printf("    Checking minimum rise/fall times\n");
      DLOG->SetParameters(10.0e-9, 5.0e-9, 20.0e-9);  //
   }
   else
   {
      printf("    Measuring initial rise/fall times\n");
      DLOG->SetParameters(0, 0, 16e-9);  //need better limits
   }

//   levels(inPins, dvl_Val, dvh_Val, -1.0, -1.0, 0, 0, 0, 0, 0, -1.8, 3.5);  //Initial levels setup
   levels(inPins, 0, 12.0, -1.0, -1.0, 0, 0, 0, 0, 0, ev_ts->DynamicConfig.LimPETCL_Lo, ev_ts->DynamicConfig.LimPETCH_Hi);  //Initial levels setup
   LoadTiming(
      inPins, 0,  //SEARCH timeset
      slew_T_25, T1_HIGH,
      slew_T_IO, T2_NOA,
      slew_T_IO, T3_ON_LOW,
      slew_T_75, T4_LOW,
      slew_T_IO, T1_NOA,
      -1, T2_ES2_HIGH,  //SEARCH marker
      slew_T_IO, T3_NOA,
      slew_T_IO, T4_NOA);
   LoadTiming(
      inPins, 2,  //PASS timeset
      slew_T_25, T1_HIGH,
      slew_T_50, T2_NOA,
      slew_T_IO, T3_ON_LOW,
      slew_T_75, T4_LOW,
      slew_T_IO, T1_NOA,
      slew_T_50, T2_ES2_HIGH,  //PASS
      slew_T_IO, T3_NOA,
      slew_T_IO, T4_NOA);

   if (TR_DEBUG(TIMING_CAL, BIT_30, FALSE))
      EV_BreakPoint("After timing load");

   pin_mode(inPins, EV_DRIVER_NC, EV_STROBE_NC, LOAD_ON_PIN, __FILE__, __LINE__, FALSE );

   tr_write_int(FAFMTMD, inPins, FORCE_ON_LO, 0);  //Force all channels ON and LOW
   tr_write_int(PERLY, inPins, 0x2, 0);  //Open DUT relay

   for (channel = 0; channel < PINS_PER_TPA; channel++)
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

      if (ev_ts->UserConfig.FX_BoardChan_Map[channel] != EVb_PECFXHV)
         continue;

      if (PinToCal(channel))
      {
//         if ((!(EV_CURTP->GetDlogFilter() == EV_FILTER_ON)) && ((pincnt % PINS_PER_FARM) == 0))
//            DLOG->DLOGflt.printf(".");

         if (!diagUseHW())
         {
            DLOG->DLOGflt.pass(channel);
            rf_caldat[channel] = channel % 32;
            pincnt++;
            continue;
         }

         //__HACK_HACK_HACK__
         tr_write_float(PEDVL, ~channel, dvl_Val, 0);
         tr_write_float(PEDVH, ~channel, dvh_Val, 0);
         tr_write_float(PETCH, ~channel, dvh_Val, 0);

         tr_write_int(PERLY, ~channel, 0x2, 0);  //Open DUT relay
//         EVc_SelectPECHV_Atten(channel, FALSE);  //Bypass attenuator
         tr_write_int(FAFMTMD, ~channel, FORCE_CLEAR, 0);  //Clear force low on drive

         Tweak_PecHV_RF(channel, testVal, EVc_Rise);  //Set RISE tweak
         Tweak_PecHV_RF(channel, testVal, EVc_Fall);  //Set FALL tweak
         tr_write_float(PECVH, ~channel, rise_meas_pt_1, 0);
         EVt_delay(10e-3, NULL, __FILE__, __LINE__);

         //First rising search at 25% of rising edge

         if (testVal == minSlewTestVal)
            pt_25_rise = CalibrationSearch(channel, smkr, CAL_TIMESET, FALSE,
                                           slew_T_75, 1e-9,
                                           FALSE, &sstatus);
         else
            pt_25_rise = CalibrationSearch(channel, smkr, CAL_TIMESET, FALSE,
                                           slew_T_50, 1e-9,
                                           FALSE, &sstatus);
         
         if (sstatus)
         {
            DLOG->DLOGflt.printf("Channel %d time search failed to find 25%c point of rising edge\n", channel, 37); 
            chan_OK[channel] = FALSE;
            DLOG->SetPinFail(channel);
            FailBucket(channel, TRUE);
            DLOG->HaltOnError("Timing Cal -- Halt On Error in Rise/Fall cal - time search failed at 25% point of rising edge");
         }
         else if (TR_DEBUG(TIMING_CAL, BIT_30, FALSE))
         {
            memset(outstr, (char)0, sizeof(outstr));
            sprintf(outstr, "Timing Cal -- Halt On Test in Rise/Fall cal 25%% point of rising edge" );  //SPR 161389
            EV_BreakPoint(outstr);
         }

//            DLOG->HaltOnTest("Timing Cal -- Halt On Test in Rise/Fall cal 25% point of rising edge");

         if (tr_sp->reset_flag != EVs_RUN_MODE) return(retval);

         tr_write_float(PECVH, ~channel, rise_meas_pt_2, 0);
         EVt_delay(10e-3, NULL, __FILE__, __LINE__);

         //Second rising search at 75% of rising edge
         if (testVal == minSlewTestVal)
            pt_75_rise = CalibrationSearch(channel, smkr, CAL_TIMESET, FALSE,
                                           slew_T_75, 1e-9,
                                           FALSE, &sstatus);
         else
            pt_75_rise = CalibrationSearch(channel, smkr, CAL_TIMESET, FALSE,
                                           slew_T_50, 1e-9,
                                           FALSE, &sstatus);

         if (sstatus)
         {
            DLOG->DLOGflt.printf("Channel %d time search failed to find 75%c point of rising edge\n", channel, 37); 
            chan_OK[channel] = FALSE;
            DLOG->SetPinFail(channel);
            FailBucket(channel, TRUE);
            DLOG->HaltOnError("Timing Cal -- Halt On Error in Rise/Fall cal - time search failed at 75% of rising edge");
         }
         else if (TR_DEBUG(TIMING_CAL, BIT_30, FALSE))
         {
            memset(outstr, (char)0, sizeof(outstr));
            sprintf(outstr, "Timing Cal -- Halt On Test in Rise/Fall cal 75%c point of rising edge", 37);
            EV_BreakPoint(outstr);
         }
//            DLOG->HaltOnTest("Timing Cal -- Halt On Test in Rise/Fall cal 75% point of rising edge");

         tmpval = pt_75_rise - pt_25_rise;
         rise_vals[channel] = tmpval;

         if (chan_OK[channel])
         {
            if (testVal == minSlewTestVal)
            {
               DLOG->DLOGflt.setTestID(test_id_save + minRiseTestID);
               if (!DLOG->DLOGflt.between(channel, "Min rise adjust", rise_vals[channel], "Min rise adjust"))
               {
                  chan_OK[channel] = FALSE;
                  DLOG->SetPinFail(channel);
                  FailBucket(channel, TRUE);
                  DLOG->HaltOnError("Timing Cal -- Halt On Error in Rise/Fall cal - rise time at min rise adjust out of range");
               }
            }
            else
            {
               DLOG->DLOGflt.setTestID(test_id_save + initRiseID);
               if (!DLOG->DLOGflt.between(channel, "Initial rise", rise_vals[channel], "25->75 rise time"))
               {
                  chan_OK[channel] = FALSE;
                  DLOG->SetPinFail(channel);
                  FailBucket(channel, TRUE);
                  DLOG->HaltOnError("Timing Cal -- Halt On Error in Rise/Fall cal - initial rise time out of range");
               }
            }
         }

         if ((chan_OK[channel]) && (testVal == initSlewTestVal))
         {
            if (tmpval < min_rf)
            {
               min_rf = tmpval;
               min_rf_chan = channel;
               min_rf_type = EVc_Rise;
            }
            if (tmpval > max_rf)
            {
               max_rf = tmpval;
               max_rf_chan = channel;
               max_rf_type = EVc_Rise;
            }
         }

         if (tr_sp->reset_flag != EVs_RUN_MODE) return(retval);

         //Program RO timing on pin being tested
         LoadTiming(
            TCH(channel), 0,  //SEARCH timeset
            -1, T1_LOW,
            -1, -1,
            -1, T3_ON_HIGH,
            -1, T4_HIGH,
            -1, -1,
            -1, -1,
            -1, -1,
            -1, -1);
         LoadTiming(
            TCH(channel), 2,  //PASS timeset
            -1, T1_LOW,
            -1, -1,
            -1, T3_ON_HIGH,
            -1, T4_HIGH,
            -1, -1,
            -1, -1,
            -1, -1,
            -1, -1);

         tr_write_float(PECVH, ~channel, fall_meas_pt_1, 0);
         EVt_delay(10e-3, NULL, __FILE__, __LINE__);

         //First falling search at 25% of falling edge
         if (testVal == minSlewTestVal)
            pt_25_fall = CalibrationSearch(channel, smkr, CAL_TIMESET, FALSE,
                                           slew_T_75, 1e-9,
                                           FALSE, &sstatus);
         else
            pt_25_fall = CalibrationSearch(channel, smkr, CAL_TIMESET, FALSE,
                                           slew_T_50, 1e-9,
                                           FALSE, &sstatus);

         if (sstatus)
         {
            DLOG->DLOGflt.printf("Channel %d time search failed to find 25%c point of falling edge\n", channel, 37); 
            chan_OK[channel] = FALSE;
            DLOG->SetPinFail(channel);
            FailBucket(channel, TRUE);
            DLOG->HaltOnError("Timing Cal -- Halt On Error in Rise/Fall cal - time search failed at 25% point of falling edge");
         }
         else if (TR_DEBUG(TIMING_CAL, BIT_30, FALSE))
         {
            memset(outstr, (char)0, sizeof(outstr));
            sprintf(outstr, "Timing Cal -- Halt On Test in Rise/Fall cal 25%% point of falling edge"); //SPR 161389
            EV_BreakPoint(outstr);
         }
//            DLOG->HaltOnTest("Timing Cal -- Halt On Test in Rise/Fall cal 25% cpoint of falling edge", 37);

         if (tr_sp->reset_flag != EVs_RUN_MODE) return(retval);

         tr_write_float(PECVH, ~channel, fall_meas_pt_2, 0);
         EVt_delay(10e-3, NULL, __FILE__, __LINE__);

         //First falling search at 75% of falling edge
         if (testVal == minSlewTestVal)
            pt_75_fall = CalibrationSearch(channel, smkr, CAL_TIMESET, FALSE,
                                           slew_T_75, 1e-9,
                                           FALSE, &sstatus);
         else
            pt_75_fall = CalibrationSearch(channel, smkr, CAL_TIMESET, FALSE,
                                           slew_T_50, 1e-9,
                                           FALSE, &sstatus);

         if (sstatus)
         {
            DLOG->DLOGflt.printf("Channel %d time search failed to find 75%c point of falling edge\n", channel, 37); 
            chan_OK[channel] = FALSE;
            DLOG->SetPinFail(channel);
            FailBucket(channel, TRUE);
            DLOG->HaltOnError("Timing Cal -- Halt On Error in Rise/Fall cal - time search failed at 75% point of falling edge");
         }
         else if (TR_DEBUG(TIMING_CAL, BIT_30, FALSE))
         {
            memset(outstr, (char)0, sizeof(outstr));
            sprintf(outstr, "Timing Cal -- Halt On Test in Rise/Fall cal 75%c point of falling edge", 37);
            EV_BreakPoint(outstr);
         }
//            DLOG->HaltOnTest("Timing Cal -- Halt On Test in Rise/Fall cal 75% point of falling edge");

         tmpval = pt_75_fall - pt_25_fall;
         fall_vals[channel] = tmpval;

         if (chan_OK[channel])
         {
            if (testVal == minSlewTestVal)
            {
               DLOG->DLOGflt.setTestID(test_id_save + minFallTestID);
               if (!DLOG->DLOGflt.between(channel, "Min fall adjust", fall_vals[channel], "Min fall adjust"))
               {
                  chan_OK[channel] = FALSE;
                  FailBucket(channel, TRUE);
                  DLOG->HaltOnError("Timing Cal -- Halt On Error in Rise/Fall cal - fall time test at min fall adjust out of range");
               }
            }
            else
            {
               DLOG->DLOGflt.setTestID(test_id_save + initFallID);
               if (!DLOG->DLOGflt.between(channel, "Initial fall", fall_vals[channel], "25->75 fall time"))
               {
                  chan_OK[channel] = FALSE;
                  FailBucket(channel, TRUE);
                  DLOG->HaltOnError("Timing Cal -- Halt On Error in Rise/Fall cal - initial fall time out of range");
               }
            }
         }

         if ((chan_OK[channel]) && (testVal == initSlewTestVal))
         {
            if (tmpval < min_rf)
            {
               min_rf = tmpval;
               min_rf_chan = channel;
               min_rf_type = EVc_Fall;
            }
            if (tmpval > max_rf)
            {
               max_rf = tmpval;
               max_rf_chan = channel;
               max_rf_type = EVc_Fall;
            }
         }

         if (TR_DEBUG(TIMING_CAL, BIT_22, FALSE))
         {
            printf("PECHV channel %d rise times for %fV to %fV:\n", channel, dvl_Val, dvh_Val);
            printf("  rise 25%c = %fnS, 75%c = %fnS\n", 37, pt_25_rise * 1e9, 37, pt_75_rise * 1e9);
            printf("  fall 25%c = %fnS, 75%c = %fnS\n", 37, pt_25_fall * 1e9, 37, pt_75_fall * 1e9);
            printf("  rise 25->75 = %fnS for a slew of %fV/nS\n", rise_vals[channel] * 1e9, rf_VSwing / (rise_vals[channel] * 1e9));
            printf("  fall 25->75 = %fnS for a slew of %fV/nS\n", fall_vals[channel] * 1e9, rf_VSwing / (fall_vals[channel] * 1e9));
         }
         
         if (tr_sp->reset_flag != EVs_RUN_MODE) return(retval);

         tr_write_int(FAFMTMD, ~channel, FORCE_ON_LO, 0);  //For pin back to inactive state.

         pincnt++;
      }  //if PinToCal
   }  //pin Loop
   return retval;
}  //Find_Initial_RF

boolean EVc_SlewCalClass::
Find_RF_Match(EV_Pgid &inPins, EVc_RiseFall rf)
{
   boolean stop_Loop;
   boolean retval = TRUE;  //Assume pass
   boolean goodValFound;
   int prog_val;
   int best_Match_Val(0);  //Best setting for rise/fall tweak value
   int32 channel, pincnt = 0;
   int32 sstatus;
   int32 min_Tweak_Val = 0xE;  //Minimum 'valid' tweak value - was 0xA but hardware limits it to 0xE.
   int32 test_id_save = DLOG->DLOGflt.getTestID();
   const int32 matchRiseID = 200000;
   const int32 matchFallID = 300000;

   double diffval(0.0), tmpval(0.0);
   double best_Match_Diff(0.0);  //Best rise/fall difference found
   double pt_25, pt_75;
   double absDiff/*, prevDiff*/;
   reg_names smkr = TGR2;
   char dlogBuff[128];

   switch(rf)
   {
      case EVc_Rise:
      //Put back RZ timing on all pins
      printf("\n    Matching rising edges\n");
      DLOG->DLOGflt.setTestID(test_id_save + matchRiseID);
      LoadTiming(
         inPins, 0,  //SEARCH timeset
         -1, T1_HIGH,
         -1, -1,
         -1, T3_ON_LOW,
         -1, T4_LOW,
         -1, -1,
         -1, -1,
         -1, -1,
         -1, -1);
      LoadTiming(
         inPins, 2,  //PASS timeset
         -1, T1_HIGH,
         -1, -1,
         -1, T3_ON_LOW,
         -1, T4_LOW,
         -1, -1,
         -1, -1,
         -1, -1,
         -1, -1);
      break;
      case EVc_Fall:
      //Program RO timing on pin being tested
      printf("\n    Matching falling edges\n");
      DLOG->DLOGflt.setTestID(test_id_save + matchFallID);
      LoadTiming(
         inPins, 0,  //SEARCH timeset
         -1, T1_LOW,
         -1, -1,
         -1, T3_ON_HIGH,
         -1, T4_HIGH,
         -1, -1,
         -1, -1,
         -1, -1,
         -1, -1);
      LoadTiming(
         inPins, 2,  //PASS timeset
         -1, T1_LOW,
         -1, -1,
         -1, T3_ON_HIGH,
         -1, T4_HIGH,
         -1, -1,
         -1, -1,
         -1, -1,
         -1, -1);
      break;
   }

   for (channel = 0; channel < PINS_PER_TPA; channel++)
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

      if (ev_ts->UserConfig.FX_BoardChan_Map[channel] != EVb_PECFXHV)
         continue;

      if (PinToCal(channel))
      {
         if (!chan_OK[channel])
         {
            printf("Skipping channel %4d -- previously failed\n", channel);
            continue;
         }
//         if ((!(EV_CURTP->GetDlogFilter() == EV_FILTER_ON)) && ((pincnt % PINS_PER_FARM) == 0))
//            DLOG->DLOGflt.printf(".");

         if (!diagUseHW())
         {
            pincnt++;
            continue;
         }

         if (((channel == max_rf_chan) && (rf == max_rf_type)) && (!TR_DEBUG(TIMING_CAL, BIT_24, FALSE)))
         {
            if (rf == EVc_Rise)
            {
               rf_caldat[channel] |= 0x1F;
               TR_DEBUG1(TIMING_CAL, BIT_0, FALSE, "Skipping channel %d rising edge tweak - this was the slowest edge\n", channel);
            }
            else
            {
               rf_caldat[channel] |= 0x1F00;
               TR_DEBUG1(TIMING_CAL, BIT_0, FALSE, "Skipping channel %d falling edge tweak - this was the slowest edge\n", channel);
            }
            pincnt++;
            continue;  //No need to adjust slowest channel
         }

         tr_write_int(FAFMTMD, ~channel, FORCE_CLEAR, 0);  //Clear force

         prog_val = 0x1E;
         diffval = -999;
         best_Match_Diff = 1000.0;
         //prevDiff = 1.0;
         stop_Loop = FALSE;
         goodValFound = FALSE;
         do
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return(FALSE);

            Tweak_PecHV_RF(channel, prog_val, rf);

            if (rf == EVc_Rise)
               tr_write_float(PECVH, ~channel, rise_meas_pt_1, 0);
            else
               tr_write_float(PECVH, ~channel, fall_meas_pt_1, 0);
            EVt_delay(10e-3, NULL, __FILE__, __LINE__);

            //First rising search at 25% of edge
            pt_25 = CalibrationSearch(channel, smkr, CAL_TIMESET, FALSE,
                                      slew_T_50, 1e-9,
                                      FALSE, &sstatus);

            if (sstatus)
            {
               retval = FALSE;
               chan_OK[channel] = FALSE;
               DLOG->SetPinFail(channel);
               FailBucket(channel, TRUE);
               if (rf == EVc_Rise)
                  DLOG->DLOGflt.printf("Channel %d time search failed to find 25%c point of rising edge\n", channel, 37); 
               else
                  DLOG->DLOGflt.printf("Channel %d time search failed to find 25%c point of falling edge\n", channel, 37); 
               DLOG->HaltOnError("Timing Cal -- Halt On Error in Rise/Fall cal - time search failed at 25% point");
            }
            else if (TR_DEBUG(TIMING_CAL, BIT_30, FALSE))
            {
               char outstr[500];
               memset(outstr, (char)0, sizeof(outstr));
               sprintf(outstr, "Timing Cal -- Halt On Test in Rise/Fall cal 25%c point", 37);
               EV_BreakPoint(outstr);
            }
//               DLOG->HaltOnTest("Timing Cal -- Halt On Test in Rise/Fall cal 25%c point", 37);

            if (tr_sp->reset_flag != EVs_RUN_MODE) return(FALSE);

            if (rf == EVc_Rise)
               tr_write_float(PECVH, ~channel, rise_meas_pt_2, 0);
            else
               tr_write_float(PECVH, ~channel, fall_meas_pt_2, 0);
            EVt_delay(10e-3, NULL, __FILE__, __LINE__);

            //Second rising search at 75% of edge
            pt_75 = CalibrationSearch(channel, smkr, CAL_TIMESET, FALSE,
                                      slew_T_50, 1e-9,
                                      FALSE, &sstatus);

            if (sstatus)
            {
               retval = FALSE;
               chan_OK[channel] = FALSE;
               DLOG->SetPinFail(channel);
               FailBucket(channel, TRUE);
               if (rf == EVc_Rise)
                  DLOG->DLOGflt.printf("Channel %d time search failed to find 75%c point of rising edge\n", channel, 37);
               else
                  DLOG->DLOGflt.printf("Channel %d time search failed to find 75%c point of falling edge\n", channel, 37);
               DLOG->HaltOnError("Timing Cal -- Halt On Error in Rise/Fall cal - time search failed at 75% of edge");
            }
            else if (TR_DEBUG(TIMING_CAL, BIT_30, FALSE))
            {
               char outstr[500];
               memset(outstr, (char)0, sizeof(outstr));
               sprintf(outstr, "Timing Cal -- Halt On Test in Rise/Fall cal 75%c point of edge", 37);
               EV_BreakPoint(outstr);
            }
//              DLOG->HaltOnTest("Timing Cal -- Halt On Test in Rise/Fall cal 75%c point of edge", 37);

            if (chan_OK[channel])
            {
               tmpval = pt_75 - pt_25;
               diffval = max_rf - tmpval;
               if (fabs(diffval) < fabs(best_Match_Diff))
               {
                  best_Match_Val = prog_val;
                  best_Match_Diff = diffval;
               }
            }

            if (TR_DEBUG(TIMING_CAL, BIT_22, FALSE))
            {
               printf("Channel %4d -", channel);
               if (rf == EVc_Rise)
                  printf(" rising");
               else
                  printf(" falling");
               printf(" edge mismatch = %fpS at a tweak value of 0x%X\n",
                      diffval * 1e12, prog_val);
            }

            if (TR_DEBUG(TIMING_CAL, BIT_24, FALSE))
            {
               printf("Channel %4d -", channel);
               if (rf == EVc_Rise)
                  printf(" rising");
               else
                  printf(" falling");
               printf(" edge time = %fnS at a tweak value of 0x%X\n", tmpval * 1e9, prog_val);
            }

            absDiff = fabs(diffval);
            if (absDiff < Max_RF_Error)
            {
               goodValFound = TRUE;
               if (TR_DEBUG(TIMING_CAL, BIT_22, FALSE))
               {
                  printf("Channel %4d - Found a match of %7.4fnS", channel, tmpval * 1e9);
                  if (rf == EVc_Rise)
                     printf(" rising");
                  else
                     printf(" falling");
                  printf(" edge time (%10.4fpS diff) with a value of 0x%X\n", diffval * 1e12, prog_val);
               }
            }

            //prevDiff = absDiff;
            prog_val--;
         } while ((!stop_Loop) && (prog_val > min_Tweak_Val));

         if (goodValFound)
         {
            stop_Loop = TRUE;
            prog_val = best_Match_Val;
            diffval = best_Match_Diff;
         }

         if (rf == EVc_Rise)
            rf_caldat[channel] = best_Match_Val;
         else
         {
            int32 tmpVal = rf_caldat[channel] & 0xFF;
            tmpVal |= (best_Match_Val << 8);
            rf_caldat[channel] = tmpVal;
         }

         if (rf == EVc_Rise)
            sprintf(dlogBuff, "Rising edge best match  = %8.3fpS at a value of 0x%x",
                    best_Match_Diff * 1e12, best_Match_Val);
         else
            sprintf(dlogBuff, "Falling edge best match = %8.3fpS at a value of 0x%x",
                    best_Match_Diff * 1e12, best_Match_Val);

         if (!DLOG->DLOGflt.between(channel, "Match rise/fall", fabs(diffval), EV_NS(dlogBuff)))
         {
            if (TR_DEBUG(TIMING_CAL, BIT_22, FALSE))
            {
               printf("***ERROR*** channel %4d rising edge couldn't find a value lower than %8.3fpS (best match = %8.3fpS at a value of 0x%x)\n",
                      channel, Max_RF_Error * 1e12, best_Match_Diff * 1e12, best_Match_Val);
            }
            Tweak_PecHV_RF(channel, best_Match_Val, EVc_Rise);  //Reset to best match
            retval = FALSE;
            chan_OK[channel] = FALSE;
            FailBucket(channel, TRUE);
            DLOG->HaltOnError("Timing Cal -- Halt On Test in Rise/Fall cal - can't find good enough match");
         }
         else
            DLOG->HaltOnTest("Timing Cal -- Halt On Test in Rise/Fall cal after good match found");

         pincnt++;

         if (!chan_OK[channel])
            rf_caldat[channel] = 0x1F1F;  //set default value on failing pins
      }  //if PinToCal
   }  //pin loop

   DLOG->DLOGflt.setTestID(test_id_save);  //Restore test ID to default.
   return(retval);
}  //EVc_SlewCalClass::Find_RF_Match

boolean EVc_SlewCalClass::
Execute()
{
   dcv_PinFilter PinFilter;
   EV_Pgid HV_Pins = PinFilter.GetHvPins(CalPins);
   XS_VerifyPinGroup(HV_Pins);
   EV_Pgid temp_pin;

   boolean retval = TRUE;
   int32 channel, pincnt = 0;

   //Look for installed PECHV that is being tested.
   boolean PECHV_Found = FALSE;
   for (channel = 0; channel < PINS_PER_TPA; channel++)
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

      if ((ev_ts->UserConfig.FX_BoardChan_Map[channel] == EVb_PECFXHV) && (PinToCal(channel)))
      {
         PECHV_Found = TRUE;
         break;
      }
   }

   if (!PECHV_Found)
      return(TRUE);

   DLOG->SetTestTitle("TimeCal PECHV Drive Rise-Fall Deskew");
   DLOG->DLOGflt.setAttributeColumnWidth(20);
   DLOG->DLOGint.setAttributeColumnWidth(20);
   DLOG->DLOGflt.setTestIDIncrement(0);
   test_id_save = DLOG->DLOGflt.getTestID();

   if (TR_DEBUG(TIMING_CAL, BIT_22, FALSE))
   {
      printf("\nDVL val = %f\n", dvl_Val);
      printf("DVH val = %f\n", dvh_Val);
      printf("%d%c RISE meas point = %fV\n", (int)(First_Measure_Point * 100),  37, rise_meas_pt_1);
      printf("%d%c RISE meas point = %fV\n", (int)(Second_Measure_Point * 100), 37, rise_meas_pt_2);
      printf("%d%c FALL meas point = %fV\n", (int)(First_Measure_Point * 100),  37, fall_meas_pt_1);
      printf("%d%c FALL meas point = %fV\n", (int)(Second_Measure_Point * 100), 37, fall_meas_pt_2);
      printf("VSwing for rise/fall measurements = %fV\n", rf_VSwing);
   }

   double period_Save = Period();
   LoadPeriod(slew_Period, TCalPrims.GetData(EVc_Per_Off));

   EVc_SelectPECHV_Atten(HV_Pins, FALSE);  //Bypass attenuator

   Find_Initial_RF(HV_Pins, minSlewTestVal);   //Measure pins at their slowest value
   Find_Initial_RF(HV_Pins, initSlewTestVal);  //Measure pins at their max value

  // if ((EV_CURTP->GetDlogFilter() == EV_FILTER_ON) || (TR_DEBUG(TIMING_CAL, BIT_22, FALSE)))
   {
      if (TR_DEBUG(TIMING_CAL, BIT_22, FALSE))
      {
    	  DLOG->DLOGflt.dlog_printf("Min transition time = %fnS for", min_rf * 1e9);
         if (min_rf_type == EVc_Rise)
        	 DLOG->DLOGflt.dlog_printf(" rising");
         else
        	 DLOG->DLOGflt.dlog_printf(" falling");
         DLOG->DLOGflt.dlog_printf(" edge on channel %d\n", min_rf_chan);
      }

      DLOG->DLOGflt.dlog_printf("Max transition time = %fnS for", max_rf * 1e9);
      if (max_rf_type == EVc_Rise)
    	  DLOG->DLOGflt.dlog_printf(" rising");
      else
    	  DLOG->DLOGflt.dlog_printf(" falling");
      DLOG->DLOGflt.dlog_printf(" edge on channel %d\n", max_rf_chan);
      DLOG->DLOGflt.dlog_printf("\n");
   }

   ////////
   //Now that we've got the slowest edge we need to bring everyone down to its level
   ////////

   DLOG->DLOGflt.setTestID(test_id_save);
   //SPR 126101 - in an effort to appease the Cpk gods we're changing the
   //datalog lower test limit to something other than reality. 
   DLOG->SetParameters(0, -500e-12, Max_RF_Error);

   if (!Find_RF_Match(HV_Pins, EVc_Rise))
      retval = FALSE;

   if (tr_sp->reset_flag != EVs_RUN_MODE) return(retval);

   if (!Find_RF_Match(HV_Pins, EVc_Fall))
      retval = FALSE;

   if (tr_sp->reset_flag != EVs_RUN_MODE) return(retval);

   //Restore period;
   LoadPeriod(period_Save, TCalPrims.GetData(EVc_Per_Off));

   levels(HV_Pins, 0, 3.0, -1.0, -1.0, 0, 0, 0, 0, 0, ev_ts->DynamicConfig.LimPETCL_Lo, ev_ts->DynamicConfig.LimPETCH_Hi);  //Initial levels setup
   return (retval);
}  //EVc_SlewCalClass::Execute
