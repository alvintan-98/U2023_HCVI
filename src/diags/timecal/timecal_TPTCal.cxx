////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Propietary.  Copyright 2005 by LTX,                  //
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
// Module: timecal_TPCAL.cxx
// Created: February 10, 2005
// Description:
//         Class for controling TPTCal board functions.
//         
// History:
//            050210  -mpb- Created from VX6 file.
//            060918  -mpb- SPR 110099 - Update to include MX20C TPTCal board.
//                          Update timing in EVc_MeasureDriveAlign and added debug code.
//                          Update setups in EVc_MeasureRiseFall to correctly terminate measuring pin.
//            070213  -mpb- SPR 112289 - Add code for FXTPCAL3 board type.
//            070308  -mpb- SPR 112289 - Add updates for PECHS cards.
//            070330  -mpb- SPR 112289 - Add updates for PECHV cards.
//            071126  -mpb- SPR 117579 - Add disconnect code to EVc_SetFXTPCAL2Relays function.
//            080111  -mpb- SPR 116117 - Add support for PECHD cards.
//            090129  -mpb- SPR 123172 - Add check for FXTPCAL3 if either PECHS or PECFX2 cards are found.
//
////////////////////////////////////////////////////////////////////////////////////

#if !defined(TIMECAL_TPCAL_HXX)
#endif

#if !defined(TESTHEADSETUP_HXX)
#endif

#if !defined(EV_TM_CBIT_HXX)
#endif

#if !defined(EVE_TIMESEARCH_HXX)
#include <etic/EVe_TimeSearch.hxx>
#endif

#if !defined(TIMECAL_DATA_HXX)
#include <timecal_Data.hxx>
#endif

#if !defined(PECTHCONFIG_HXX)
#include "dcvPinFilter.hxx"
#include "include/hp3458a.hxx"
#include "include/etic/BaseEtic.hxx"
#include "include/etic/EVe_TestPinType.hxx"
#endif

#include "tester_struct.h"              // for ev_ts
#include <verilogSim.hxx>
#include <diagWrappers.hxx>
#include "XS_Utilities.h" // For XS_VerifyPinGroup


EVc_TPTCalClass::
EVc_TPTCalClass(EVc_PinAttrs &pin_attrs,
                EVc_TCalPrims &tcal_prims,
                CalDLOG *dlog) :
   EVc_TimeCal(pin_attrs, tcal_prims, dlog),  //Initilization of base class member
   CalPins(pin_attrs.EVc_CalPins()),
   CompositePins(pin_attrs.EVc_CompositePins())
{
   errptr = &errval;
   _relay_lb_found = FALSE;
   _tpcal_lb_pn = 12345678;
   T_45 = T_50 - (T_IO * 3);
   T_55 = T_50 + (T_IO * 3);

   int32 tchan;
   for (tchan = 0; tchan < PINS_PER_TPA; tchan++)
   {
      DriverVariance[tchan] = 0;
      PreAdjustRise[tchan] = 0;
      PreAdjustFall[tchan] = 0;
      PostAdjustRise[tchan] = 0;
      PostAdjustFall[tchan] = 0;
   }

   if (TesterType() == EVX_FX1)
      _pins_per_TP = 16;
   else
      _pins_per_TP = 64;

   TCalData = NULL;
}

void EVc_TPTCalClass::
SetTCalDataPtr(void *data_ptr)
{
   TCalData = data_ptr;
}

void EVc_TPTCalClass::
EVc_SetupShortedLB ()
{
//   BasicSetup();

   if (diagUseHW() || (TR_DEBUG(TIMING_CAL, BIT_21, FALSE)))
   {
      dcv_PinFilter PinFilter;
      EV_Pgid HD_Pins = PinFilter.GetHdPins(CalPins);
      XS_VerifyPinGroup (HD_Pins);
      LoadTiming(CompositePins, CAL_TIMESET,
                 T_IO, T1_ON_LOW,
                 T_25, T2_HIGH,
                 T_75, T3_LOW,
                 T_IO, T4_NOA,
                 T_IO, T1_NOA,
                 T_IO, T2_NOA,
                 T_IO, T3_NOA,
                 T_50, T4_ES2_HIGH);

      if (HD_Pins.NumPins() > 0) 
      {
//For some reason tr_write_int doesn't work!
//         tr_write_int(SETUP, HD_Pins, 0x14000000, 0);  //Select 3D1R, T4R
         write_int(SETUP, HD_Pins, 0x14000000, __FILE__, __LINE__);  //Select 3D1R, T4R
         LoadTiming(HD_Pins, CAL_TIMESET,
                    T_IO, T1_ON_LOW,
                    T_25, T2_HIGH,
                    T_75, T3_LOW,
                    -1, -1,
                    -1, -1,             //Don't clobber T3 drive
                    T_50, T2_ES2_HIGH,
                    -1, -1,
                    -1, -1);
      }

      levels(CompositePins, 0.0, 1.5, -1.0, -1.0, 0, 0, 0, 0, 0, ev_ts->DynamicConfig.LimPETCL_Lo, ev_ts->DynamicConfig.LimPETCH_Hi, __FILE__, __LINE__, FALSE );

      tr_write_int(CBALL, ~0, 3, 0);  //Enable all-pin-write
      tr_write_int(FAFMTMD, ~0, FORCE_OFF_LO, 0);
      tr_write_int(FAFMTMD, ~0, FORCE_CLEAR, 0);
      tr_write_int(CBALL, ~0, 2, 0);  //Clear all-pin-write

      pin_mode(CompositePins, EV_DRIVER_NC, EV_STROBE_MASK, LOAD_OFF_PIN, __FILE__, __LINE__, FALSE );

      //Now connect default one-per-PEC pins to Tepee CAL LoadBoard (LBTP) connector (short them together)
      connect_pins (CompositePins, DCL_RELAY,  0, __FILE__, __LINE__, FALSE );  // close DCL (Loadboard Tee-Pee) path
      EVt_delay(1e-3, NULL, __FILE__, __LINE__);  //Wait for relays to settle

   //Force all pin ON and LOW
      tr_write_int(CBALL, ~0, 3, 0);  //Enable all-pin-write
      tr_write_int(FAFMTMD, ~0, FORCE_ON_LO, 0);
      tr_write_int(FAFMTMD, ~0, FORCE_CLEAR, 0);
      tr_write_int(CBALL, ~0, 2, 0);  //Clear all-pin-write
   }  //if diagUseHW()

   //Make sure PE and ATTEN BYPASS relays are closed on PECHV cards
   int32 channel;
   for (channel = 0; channel < PINS_PER_TPA; channel++)
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return;

      if (!PinToCal(channel)) continue;

      if (ev_ts->UserConfig.FX_BoardChan_Map[channel] == EVb_PECFXHV)
         tr_write_int(PERLY, ~channel, 0xF300, 0);  //Close DUT, PE, and ATTEN BYPASS relays.
   }

}   //SetupShortedLB()
void EVc_TPTCalClass::
EVc_DisconnectCompositePins()
{
   if (diagUseHW() || (TR_DEBUG(TIMING_CAL, BIT_21, FALSE)))
   {
      disconnect_pins (CompositePins, (ev_RTLS_relays)(DCL_RELAY),  0, __FILE__, __LINE__, FALSE );  // open relays on all pins.
   }
}  //EVc_TPTCalClass::EVc_DisconnectCompositePins


//TimeCal::SetTepeeComp
//This sets up the timing on the pin of interest during TPCAL compare cal.
//If calibrating MUX compare we need to kill the composite drive on the EVEN
//pin because the EVEN pin output is fed into the ODD pin compare logic back
//at the FARMNT board.

void EVc_TPTCalClass::
EVc_SetTepeeComp(EV_Pgid comp_pin, int32 calmkr, int32 caltype, boolean muxmd)
{
   EV_Pgid mux_pin, temp_pin;
   int32 chan = comp_pin.GetTCNum();
   int forceMode = 0;

   if (muxmd)  //Set to ODD channel
   {
      mux_pin = TCH(chan + 1);
      TR_DEBUG1(TIMING_CAL, BIT_1, FALSE, "SetTepeeComp using mux channel %d", chan);

      //Disable EVEN pin.
      if (ev_ts->UserConfig.FX_BoardChan_Map[chan] == EVb_PECFX2)
      {
         LoadTiming(comp_pin, CAL_TIMESET,
                    T_IO, T1_ON_LOW,
                    T_IO, T2_NOA,
                    T_IO, T3_NOA,
                    T_IO, T4_NOA,
                    -1, -1,
                    -1, -1,
                    -1, -1,
                    -1, -1);
         LoadTiming(comp_pin, CAL_TIMESET + 2,
                    T_IO, T1_ON_LOW,
                    T_IO, T2_NOA,
                    T_IO, T3_NOA,
                    T_IO, T4_NOA,
                    -1, -1,
                    -1, -1,
                    -1, -1,
                    -1, -1);
      }
      else
      {
         LoadTiming(comp_pin, CAL_TIMESET,
                    T_IO, T1_ON_LOW,
                    T_IO, T2_NOA,
                    T_IO, T3_NOA,
                    T_IO, T4_NOA,
                    T_IO, T1_NOA,
                    T_IO, T2_NOA,
                    T_IO, T3_NOA,
                    T_IO, T4_NOA);
         LoadTiming(comp_pin, CAL_TIMESET + 2,
                    T_IO, T1_ON_LOW,
                    T_IO, T2_NOA,
                    T_IO, T3_NOA,
                    T_IO, T4_NOA,
                    T_IO, T1_NOA,
                    T_IO, T2_NOA,
                    T_IO, T3_NOA,
                    T_IO, T4_NOA);
      }
   }

   if ((ev_ts->UserConfig.FX_BoardChan_Map[chan] == EVb_PECFX2) &&
       ((calmkr == EVc_CT1) || (calmkr == EVc_CT2)))
   {
      //If we are calibrating a PECHD type card then we need
      //to select the appropriate marker mix.  For edge strobe
      //we need to select the appropriate 3D1R mode.  All window
      //cals use the 2D2R mode
      int32 muxChan = chan + 1;
      int32 setChan = (muxmd) ? muxChan : chan;
      switch(caltype)
      {
         case EVc_COMP_WIN_LOW_SEARCH:
         case EVc_COMP_WIN_HIGH_SEARCH:
            tr_write_int(SETUP, ~setChan, 0x10000000, 0);  //Select 2D2R
            if (caltype == EVc_COMP_WIN_LOW_SEARCH)
               forceMode = FORCE_ON_LO;
            else
               forceMode = FORCE_ON_HI;
         break;
//         case EVc_COMP_ES_LOW_SEARCH:
//         case EVc_COMP_ES_LOWI_SEARCH:
//         case EVc_COMP_ES_HIGH_SEARCH:
//         case EVc_COMP_ES_HIGHI_SEARCH:
         default:
         {
            if (calmkr == EVc_CT1)
               tr_write_int(SETUP, ~setChan, 0x1C000000, 0);  //Select 3D1R, T1D, T2D, T4D, T1R
            else
               tr_write_int(SETUP, ~setChan, 0x14000000, 0);  //Select 3D1R: T1D, T2D, T3D, T2R
         }
      }
   }

   //boolean DoInvert = FALSE;    //Invert composite pulse?
   double pass_timeval = T_50;  //Value for ALWAYS PASS condition
   double win_pass_timeval = T_55;
   double win_close_pass1_timeval = 4.0e-9;   //T_50-T_45;;
   double win_close_pass2_timeval = 8.75e-9;  //T_55-T_45;;
   if (ev_ts->UserConfig.FX_BoardChan_Map[chan] == EVb_PECHS)
   {
      pass_timeval += 5e-9;
      win_pass_timeval += 5e-9;
   }
   else if (ev_ts->UserConfig.FX_BoardChan_Map[chan] == EVb_PECFXHV)
   {
      pass_timeval += 15e-9;
      win_pass_timeval += 15e-9;
      win_close_pass1_timeval += 10e-9;
      win_close_pass2_timeval += 10e-9;
   }
   int32 pass_mode;             //Compare mode for ALWAYS PASS condition
   double search_ct1_val = -1, search_ct2_val = -1, search_ct3_val = -1, search_ct4_val = -1;
   int32  search_ct1_mode = T1_NOA, search_ct2_mode = T2_NOA, search_ct3_mode = T3_NOA, search_ct4_mode = T4_NOA;
   double pass_ct1_val = -1, pass_ct2_val = -1, pass_ct3_val = -1, pass_ct4_val = -1;
   int32  pass_ct1_mode = T1_NOA, pass_ct2_mode = T2_NOA, pass_ct3_mode = T3_NOA, pass_ct4_mode = T4_NOA;

   //This switch statement will set up the timing on both the 'SEARCH' and the 'PASS' timesets
   //on the pin of interest
         
   temp_pin = (muxmd) ? mux_pin : comp_pin;
   switch(calmkr)
   {
      case EVc_CT1:
         switch(caltype)
         {
            case EVc_COMP_ES_LOW_SEARCH:
            case EVc_COMP_ES_LOWI_SEARCH:
            //CT1 ES1 Low
            //
            //  -------                  ------
            //         \                /
            //          ----------------
            //             CT1_ES_L
            //
            //  <------------------------------->
            //  0   8   16  24  32  40  48  56  
            if (caltype == EVc_COMP_ES_LOWI_SEARCH)
            {
               //DoInvert = FALSE;
               pass_mode = T1_ES1_HIGH;
            }
            else
            {
               //DoInvert = TRUE;
               pass_mode = T1_ES1_LOW;
            }
            //Set up timing on pin being calibrated
            search_ct1_val = -1;
            search_ct1_mode = T1_ES1_LOW;
            pass_ct1_val = pass_timeval;
            pass_ct1_mode = pass_mode;
            break;  //EVc_COMP_ES1_LOW_SEARCH

            case EVc_COMP_ES_HIGH_SEARCH:
            case EVc_COMP_ES_HIGHI_SEARCH:
            //CT1 ES1 HIGH
            //
            //          ----------------
            //         /                \		.
            //  -------                  ------
            //             CT1_ES_H
            //
            //  <------------------------------->
            //  0   8   16  24  32  40  48  56  
            if (caltype == EVc_COMP_ES_HIGHI_SEARCH)
            {
               //DoInvert = TRUE;
               pass_mode = T1_ES1_LOW;
            }
            else
            {
               //DoInvert = FALSE;
               pass_mode = T1_ES1_HIGH;
            }
            //Set up timing on pin being calibrated
            search_ct1_val = -1;
            search_ct1_mode = T1_ES1_HIGH;
            pass_ct1_val = pass_timeval;
            pass_ct1_mode = pass_mode;
            break;  //EVc_COMP_ES_HIGH_SEARCH
            case EVc_COMP_WIN_LOW_SEARCH:
            //CT1 OW LOW
            //
            //  -------                  ------
            //         \                /
            //          ----------------
            //              CT1_OW_LOW
            //                  CT2_CW
            //  <------------------------------->
            //  0   8   16  24  32  40  48  56  
            //Set up timing on pin being calibrated
            //DoInvert = TRUE;
            search_ct1_val = -1;
            pass_ct1_val = pass_timeval;
            search_ct1_mode = pass_ct1_mode = T1_OW_LOW;
            search_ct2_val = pass_ct2_val = win_pass_timeval;
            search_ct2_mode = pass_ct2_mode = T2_CW;
            break;  //EVc_COMP_WIN_LOW_SEARCH
            case EVc_COMP_WIN_HIGH_SEARCH:
            //CT1 OW HIGH
            //
            //          ----------------
            //         /                \		.
            //  -------                  ------
            //               T1_OW
            //                  T2_CW_HIGH
            //  <------------------------------->
            //  0   8   16  24  32  40  48  56  
            //Set up timing on pin being calibrated
            search_ct1_val = -1;
            pass_ct1_val = pass_timeval;
            search_ct1_mode = pass_ct1_mode = T1_OW_HIGH;
            search_ct2_val = pass_ct2_val = win_pass_timeval;
            search_ct2_mode = pass_ct2_mode = T2_CW;
            break;  //EVc_COMP_WIN_HIGH_SEARCH
         }
         break;  //EVc_CT1
      case EVc_CT3:
         switch(caltype)
         {
            case EVc_COMP_ES_LOW_SEARCH:
            case EVc_COMP_ES_LOWI_SEARCH:
            //CT3 ES1 LOW
            //
            //  -------                  ------
            //         \                /
            //          ----------------
            //             CT3_ES_L
            //
            //  <------------------------------->
            //  0   8   16  24  32  40  48  56  
            if (caltype == EVc_COMP_ES_LOWI_SEARCH)
            {
               //DoInvert = FALSE;
               pass_mode = T3_ES1_HIGH;
            }
            else
            {
               //DoInvert = TRUE;
               pass_mode = T3_ES1_LOW;
            }
            search_ct3_val = -1;
            search_ct3_mode = T1_ES1_LOW;
            pass_ct3_val = pass_timeval;
            pass_ct3_mode = pass_mode;
            break;  //EVc_COMP_ES1_LOW_SEARCH
            case EVc_COMP_ES_HIGH_SEARCH:
            case EVc_COMP_ES_HIGHI_SEARCH:
            //CT3 ES1 HIGH
            //
            //          ----------------
            //         /                \		.
            //  -------                  ------
            //             CT3_ES1_H
            //
            //  <------------------------------->
            //  0   8   16  24  32  40  48  56  
            if (caltype == EVc_COMP_ES_HIGHI_SEARCH)
            {
               //DoInvert = TRUE;
               pass_mode = T3_ES1_LOW;
            }
            else
            {
               //DoInvert = FALSE;
               pass_mode = T3_ES1_HIGH;
            }
            //Set up timing on pin being calibrated
            search_ct3_val = -1;
            search_ct3_mode = T3_ES1_HIGH;
            pass_ct3_val = pass_timeval;
            pass_ct3_mode = pass_mode;
            break;  //EVc_COMP_ES_HIGH_SEARCH
            case EVc_COMP_WIN_LOW_SEARCH:
            //CT3 OW LOW
            //
            //  -------                  ------
            //         \                /
            //          ----------------
            //                T3_OW
            //                    T4_CW_LOW
            //  <------------------------------->
            //  0   8   16  24  32  40  48  56  
            //DoInvert = TRUE;
            search_ct3_val = -1;
            pass_ct3_val = pass_timeval;
            search_ct3_mode = pass_ct3_mode = T3_OW_LOW;
            search_ct4_val = pass_ct4_val = win_pass_timeval;
            search_ct4_mode = pass_ct4_mode = T4_CW;
            break;  //EVc_COMP_WIN_LOW_SEARCH
            case EVc_COMP_WIN_HIGH_SEARCH:
            //CT3 OW HIGH
            //
            //          ----------------
            //         /                \		.
            //  -------                  ------
            //                 T4_OW
            //                     T3_CW_HIGH
            //  <------------------------------->
            //  0   8   16  24  32  40  48  56  
            //Set up timing on pin being calibrated
            search_ct3_val = -1;
            pass_ct3_val = pass_timeval;
            search_ct3_mode = pass_ct3_mode = T3_OW_HIGH;
            search_ct4_val = pass_ct4_val = win_pass_timeval;
            search_ct4_mode = pass_ct4_mode = T4_CW;
            break;  //EVc_COMP_WIN_HIGH_SEARCH
         }
         break;  //EVc_CT3
      case EVc_CT2:
         switch(caltype)
         {
            case EVc_COMP_ES_LOW_SEARCH:
            case EVc_COMP_ES_LOWI_SEARCH:
            //CT2 ES2 Low
            //
            //  -------                  ------
            //         \                /
            //          ----------------
            //             CT2_ES2_L
            //
            //  <------------------------------->
            //  0   8   16  24  32  40  48  56  
            if (caltype == EVc_COMP_ES_LOWI_SEARCH)
            {
               //DoInvert = FALSE;
               pass_mode = T2_ES2_HIGH;
            }
            else
            {
               //DoInvert = TRUE;
               pass_mode = T2_ES2_LOW;
            }
            //Set up timing on pin being calibrated
            search_ct2_val = -1;
            search_ct2_mode = T2_ES2_LOW;
            pass_ct2_val = pass_timeval;
            pass_ct2_mode = pass_mode;
            break;  //EVc_COMP_ES_LOW_SEARCH
            case EVc_COMP_ES_HIGH_SEARCH:
            case EVc_COMP_ES_HIGHI_SEARCH:
            //CT2 ES2 High
            //
            //          ----------------
            //         /                \		.
            //  -------                  ------
            //             CT2_ES2_H
            //
            //  <------------------------------->
            //  0   8   16  24  32  40  48  56  
            if (caltype == EVc_COMP_ES_HIGHI_SEARCH)
            {
               //DoInvert = TRUE;
               pass_mode = T2_ES2_LOW;
            }
            else
            {
               //DoInvert = FALSE;
               pass_mode = T2_ES2_HIGH;
            }
            //Set up timing on pin being calibrated
            search_ct2_val = -1;
            search_ct2_mode = T2_ES2_HIGH;
            pass_ct2_val = pass_timeval;
            pass_ct2_mode = pass_mode;
            break;  //EVc_COMP_ES_HIGH_SEARCH
            case EVc_COMP_WIN_LOW_SEARCH:
            //CT2 CW Low
            //
            //          ----------------
            //         /                \		.
            //  -------                  ------
            //   T1_OW_LOW
            //       T2_CW
            //  <------------------------------->
            //  0   8   16  24  32  40  48  56  
            //DoInvert = FALSE;
            search_ct1_val  = pass_ct1_val = win_close_pass1_timeval;
            search_ct1_mode = pass_ct1_mode = T1_OW_LOW;
            search_ct2_val = -1;
            search_ct2_mode = pass_ct2_mode = T2_CW;
            pass_ct2_val = win_close_pass2_timeval;
            break;  //EVc_COMP_WIN_LOW_SEARCH
            case EVc_COMP_WIN_HIGH_SEARCH:
            //CT2 CW High
            //
            //  -------                  ------
            //         \                /
            //          ----------------
            //   T1_OW_HIGH
            //        T2_CW
            //
            //  <------------------------------->
            //  0   8   16  24  32  40  48  56  
            //DoInvert = TRUE;
            search_ct1_val  = pass_ct1_val = win_close_pass1_timeval;
            search_ct1_mode = pass_ct1_mode = T1_OW_HIGH;
            search_ct2_val = -1;
            search_ct2_mode = pass_ct2_mode = T2_CW;
            pass_ct2_val = win_close_pass2_timeval;
            break;  //EVc_COMP_WIN_HIGH_SEARCH
         }
         break;  //EVc_CT2
      case EVc_CT4:
         switch(caltype)
         {
            case EVc_COMP_ES_LOW_SEARCH:
            case EVc_COMP_ES_LOWI_SEARCH:
            //CT4 ES2 Low
            //
            //  -------                  ------
            //         \                /
            //          ----------------
            //               T4_ES2_L
            //
            //  <------------------------------->
            //  0   8   16  24  32  40  48  56  
            if (caltype == EVc_COMP_ES_LOWI_SEARCH)
            {
               //DoInvert = FALSE;
               pass_mode = T4_ES2_HIGH;
            }
            else
            {
               //DoInvert = TRUE;
               pass_mode = T4_ES2_LOW;
            }
            //Set up timing on pin being calibrated
            search_ct4_val = -1;
            search_ct4_mode = T2_ES2_LOW;
            pass_ct4_val = pass_timeval;
            pass_ct4_mode = pass_mode;
            break;  //EVc_COMP_ES_LOW_SEARCH
            case EVc_COMP_ES_HIGH_SEARCH:
            case EVc_COMP_ES_HIGHI_SEARCH:
            //CT4 ES2 High
            //
            //          ----------------
            //         /                \		.
            //  -------                  ------
            //                T4_ES2H
            //
            //  <------------------------------->
            //  0   8   16  24  32  40  48  56  
            if (caltype == EVc_COMP_ES_HIGHI_SEARCH)
            {
               //DoInvert = TRUE;
               pass_mode = T4_ES2_LOW;
            }
            else
            {
               //DoInvert = FALSE;
               pass_mode = T4_ES2_HIGH;
            }
            //Set up timing on pin being calibrated
            search_ct4_val = -1;
            search_ct4_mode = T4_ES2_HIGH;
            pass_ct4_val = pass_timeval;
            pass_ct4_mode = pass_mode;
            break;  //EVc_COMP_ES_HIGH_SEARCH
            case EVc_COMP_WIN_LOW_SEARCH:
            //CT4 CW Low
            //
            //          ----------------
            //         /                \		.
            //  -------                  ------
            //   T3_OW
            //       T4_CW_LOW
            //  <------------------------------->
            //  0   8   16  24  32  40  48  56  
            //DoInvert = FALSE;
            search_ct3_val  = pass_ct3_val = win_close_pass1_timeval;
            search_ct3_mode = pass_ct3_mode = T3_OW_LOW;
            search_ct4_val = -1;
            search_ct4_mode = pass_ct4_mode = T4_CW;
            pass_ct4_val = win_close_pass2_timeval;
            break;  //EVc_COMP_WIN_LOW_SEARCH
            case EVc_COMP_WIN_HIGH_SEARCH:
            //CT4 CW High
            //
            //  -------                  ------
            //         \                /
            //          ----------------
            //   T4_OW
            //       T3_CW_HIGH
            //  <------------------------------->
            //  0   8   16  24  32  40  48  56  
            //DoInvert = TRUE;
            search_ct3_val  = pass_ct3_val = win_close_pass1_timeval;
            search_ct3_mode = pass_ct3_mode = T3_OW_HIGH;
            search_ct4_val = -1;
            search_ct4_mode = pass_ct4_mode = T4_CW;
            pass_ct4_val = win_close_pass2_timeval;
            break;  //EVc_COMP_WIN_HIGH_SEARCH
         }
   }  //switch(calmkr)

//   EVc_SetupCompositePulseSlope(DoInvert);
   int t1D_Mode = T1_ON_LOW;
   int t2D_Mode = T2_NOA;

   //When calibrating either CT1 or CT2 on a PECFX2 card we need
   //to do something different for the markers.  When calibrating
   //CT3 or CT4 on a PECFX2 card we're in 16 channel compatability
   //mode so this code block isn't needed.
   if ((ev_ts->UserConfig.FX_BoardChan_Map[chan] == EVb_PECFX2) &&
       ((calmkr == EVc_CT1) || (calmkr == EVc_CT2)))
   {
      search_ct3_val = -1;
      search_ct3_mode = -1;
      search_ct4_val = -1;
      search_ct4_mode = -1;

      if (calmkr == EVc_CT1)
      {
         t1D_Mode = T1_NOA;
         t2D_Mode = T2_ON_LOW;
      }

      switch(caltype)
      {
         case EVc_COMP_WIN_LOW_SEARCH:
         case EVc_COMP_WIN_HIGH_SEARCH:
         tr_write_int(FAFMTMD, ~chan, forceMode, 0);
         tr_write_int(FAFMTMD, ~chan, FORCE_CLEAR, 0);
         break;
         case EVc_COMP_ES_LOW_SEARCH:
         case EVc_COMP_ES_LOWI_SEARCH:
         case EVc_COMP_ES_HIGH_SEARCH:
         case EVc_COMP_ES_HIGHI_SEARCH:
         {
            switch(calmkr)
            {
               case EVc_CT1:
               search_ct2_val = -1;
               search_ct2_mode = -1;
               break;
               case EVc_CT2:
               search_ct1_val = -1;
               search_ct1_mode = -1;
               break;
            }
            break;
         }
      }
   }  //if PECFX2 && (CT1 || CT2)

   LoadTiming(temp_pin, CAL_TIMESET,  //SEARCH timeset
              T_IO, t1D_Mode,
              T_IO, t2D_Mode,
              T_IO, T3_NOA,
              T_25, T4_NOA,
              search_ct1_val, search_ct1_mode,
              search_ct2_val, search_ct2_mode,
              search_ct3_val, search_ct3_mode,
              search_ct4_val, search_ct4_mode);
   LoadTiming(temp_pin, CAL_TIMESET + 2,  //PASS timeset
              T_IO, t1D_Mode,
              T_IO, t2D_Mode,
              T_IO, T3_NOA,
              T_25, T4_NOA,
              pass_ct1_val, pass_ct1_mode,
              pass_ct2_val, pass_ct2_mode,
              pass_ct3_val, pass_ct3_mode,
              pass_ct4_val, pass_ct4_mode);

}  //EVc_TPTCalClass::EVc_SetTepeeComp

//Check all pins connected to the LBTP for continuity.
//This will save us headaches if, say pin 502 isn't making good contact.
//>>>>> THIS ASSUMES THAT THE SHORTED LBTP HAS ALREADY BEEN SET UP!!!!! <<<<<

boolean EVc_TPTCalClass::
EVc_CheckTPContinuity()
{
   int32 channel, rddat = 0;
   boolean retval = TRUE;  //Assume PASS;

   levels(CompositePins, TR_NO_FLOAT, TR_NO_FLOAT, 0.75, 0.75, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, __FILE__, __LINE__, FALSE );

   tr_write_int(CBALL,   -1, 0x3, 0);
   tr_write_int(FAFMTMD, -1, FORCE_ON_LO, 0); // Force FARMNT outputs to ON and LOW
   tr_write_int(FAFMTMD, -1, FORCE_CLEAR, 0); // Clear force
   tr_write_int(CBALL,   -1, 0x2, 0);

   EVc_LBTP_Reset(); //reset relays on loadboard

   EVt_delay(100e-3, NULL, __FILE__, __LINE__);       
   
   for (channel = 0; channel < PINS_PER_TPA; channel++)
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

      if (PinToCal(channel))
      {
         tr_write_int(FAFMTMD, ~channel, FORCE_ON_HI, 0); // Force FARMNT outputs to ON and LOW
         tr_write_int(FAFMTMD, ~channel, FORCE_CLEAR, 0); // Clear force
         EVt_delay(1e-6, NULL, __FILE__, __LINE__);

         rddat = tr_read_int(TPA_0, FAFMTMD, ~channel, errptr) & 0xC000;

         if (rddat != 0x4000)
         {
            printf("***ERROR*** Channel %d FAILED LBTP Continuity - read value = 0x%X!!!!!\n", channel, rddat);
            FailBucket(channel, TRUE);
            retval = FALSE;
            DLOG->HaltOnError("Timing Calibration -- Halt On Error in EVc_CheckTPContinuity");
         }
         else //if (EV_CURTP->GetDlogFilter() == EV_FILTER_ON)
         	DLOG->DLOGflt.dlog_printf("            Channel %d PASSED LBTP Continuity - read value = 0x%X!!!!!\n", channel, rddat);
         tr_write_int(FAFMTMD, ~channel, FORCE_ON_LO, 0); // Force FARMNT outputs to ON and LOW
         tr_write_int(FAFMTMD, ~channel, FORCE_CLEAR, 0); // Clear force

         EVt_delay(1e-6, NULL, __FILE__, __LINE__);
      }
   }

   levels(CompositePins, TR_NO_FLOAT, TR_NO_FLOAT, -1.0, -1.0, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, __FILE__, __LINE__, FALSE );

   return(retval);
}  //EVc_TPTCalClass::EVc_CheckTPContinuity

void EVc_TPTCalClass::
EVc_LBTP_Reset()
{

}  //EVc_TPTCalClass::EVc_LBTP_Reset()

//NOTE:  defaults:  slope = 0, channel = -1, use_float = false;
void EVc_TPTCalClass::
EVc_LoadCompositeTiming(int32 slope, int32 channel, boolean use_float)
{
   int t1_event(T1_NOA), t2_event(T2_NOA), t3_event(T3_NOA), t4_event(T4_NOA);
   int t1R_event, t2R_event, t3R_event, t4R_event;
   double t1_time, t2_time, t3_time, t4_time;
   double t1R_time, t2R_time, t3R_time, t4R_time;

   //SPR 122432 - Observed offset between rising and falling edges
   //of composite pulse on PECHS and PECFX2 cards.  PECFX cards showed
   //no such offset.
   double riseFallOffset = 100e-12;
   double tempOff = 0.0;

   if (TR_SymbolExists("TEMP_RF_OFFSET"))
   {
      BaseSymbol *symb;
      Expr *ee;

      symb = TR_FindSymbol ("TEMP_RF_OFFSET");
      if ((symb != NULL) && (symb->GetType() == EV_TEST_OPTIONS))
      {
         ee = ((EVO_Option *) symb)->GetContent();
         if ((ee != NULL) && (ee->GetFundementalType() == EXPR_REAL))
            tempOff = ee->GetValue();
         printf("Found RISE/FALL OP-VAR of value %8.4fnS\n", tempOff * 1e9);
         riseFallOffset = tempOff;
      }
   }

   t1R_event = t2R_event = t3R_event = t4R_event = -1;

   for (int chancnt = 0; chancnt < CompositePins.NumPins(); chancnt++)
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return;

      EV_Pgid temp_pin = CompositePins.GetPgid(chancnt);
      int temp_chan = temp_pin.GetTCNum();
      // If the channel parameter wasn't defaulted, skip every
      // channel except that one.
      if (channel != -1 && channel != temp_chan)
         continue;

      if (use_float)
      {
         // note: since we are setting up the TP with calibrated values,
         // and the cal factors align the channels at the pogo pin,
         // subtract off the TP length for each channel to align the
         // channels at the TP instead.

//      Need a way to access TCalData for TP_LengthOffset
//         double tp_lengthOffset = TCalData.GetData(EVc_TP_LengthOffset, temp_chan);
         switch (slope)
         {
            case 0:
            {
               //  --------                 --------
               //          \               /
               //           ---------------
               if ((ev_ts->UserConfig.FX_BoardChan_Map[temp_chan] == EVb_PECHS) ||
                   (ev_ts->UserConfig.FX_BoardChan_Map[temp_chan] == EVb_PECFX2))
               {
                  tr_write_int(FAFMTMD, temp_pin, FORCE_ON_HI, 0);
                  tr_write_int(FAFMTMD, temp_pin, FORCE_CLEAR, 0);
                  tr_write_int(FATSPTR,      temp_pin, CAL_TIMESET | 0x80, 0);
//                  tr_write_float(FATG1_ON_H, temp_pin, T_IO, 0);
                  tr_write_float(FATG1_DNOA, temp_pin, T_IO, 0);
//                  tr_write_float(FATG2_L,    temp_pin, T_25 - tp_lengthOffset, 0);  // Event being measured
                  tr_write_float(FATG2_L,    temp_pin, T_25, 0);
                  tr_write_float(FATG3_H,    temp_pin, T_75, 0);
                  tr_write_int(FATSPTR,      temp_pin, (CAL_TIMESET + 2) | 0x80, 0);  //PASS timeset
                  tr_write_float(FATG1_ON_H, temp_pin, T_IO, 0);
                  tr_write_float(FATG2_L,    temp_pin, T_25, 0);
                  tr_write_float(FATG3_H,    temp_pin, T_75, 0);
               }
               else
               {
                  tr_write_int(FATSPTR,      temp_pin, CAL_TIMESET | 0x80, 0);
                  tr_write_float(FATG1_DNOA, temp_pin, T_50, 0);  //Search marker
                  tr_write_float(FATG2_ON_H, temp_pin, T_IO, 0);
//                  tr_write_float(FATG3_L,    temp_pin, T_25 - tp_lengthOffset, 0);  // Event being measured
                  tr_write_float(FATG3_L,    temp_pin, T_25, 0);
                  tr_write_float(FATG4_H,    temp_pin, T_75, 0);
                  tr_write_int(FATSPTR,      temp_pin, (CAL_TIMESET + 2) | 0x80, 0);  //PASS timeset
                  tr_write_float(FATG1_DNOA, temp_pin, T_50, 0);
                  tr_write_float(FATG2_ON_H, temp_pin, T_IO, 0);
                  tr_write_float(FATG3_L,    temp_pin, T_25, 0);
                  tr_write_float(FATG4_H,    temp_pin, T_75, 0);
               }
            }
            break;
            case 1:
            {
               //           ---------------
               //          /               \		.
               //  --------                 --------
               if ((ev_ts->UserConfig.FX_BoardChan_Map[temp_chan] == EVb_PECHS) ||
                   (ev_ts->UserConfig.FX_BoardChan_Map[temp_chan] == EVb_PECFX2))
               {
                  tr_write_int(FAFMTMD, temp_pin, FORCE_ON_LO, 0);
                  tr_write_int(FAFMTMD, temp_pin, FORCE_CLEAR, 0);
                  tr_write_int(FATSPTR,      temp_pin, CAL_TIMESET | 0x80, 0);
//                  tr_write_float(FATG1_ON_L, temp_pin, T_IO, 0);
                  tr_write_float(FATG1_DNOA, temp_pin, T_IO, 0);
//         tr_write_float(FATG2_H,    temp_pin, T_25 - tp_lengthOffset, 0);  // Event being measured
                  tr_write_float(FATG2_H,    temp_pin, T_25, 0);
                  tr_write_float(FATG3_L,    temp_pin, T_75, 0);
                  tr_write_int(FATSPTR,      temp_pin, (CAL_TIMESET + 2) | 0x80, 0);  //PASS timeset
                  tr_write_float(FATG1_ON_L, temp_pin, T_IO, 0);
                  tr_write_float(FATG2_H,    temp_pin, T_25, 0);
                  tr_write_float(FATG3_L,    temp_pin, T_75, 0);
               }
               else
               {
                  tr_write_int(FATSPTR,      temp_pin, CAL_TIMESET | 0x80, 0);
                  tr_write_float(FATG1_DNOA, temp_pin, T_50, 0);  //Search marker
                  tr_write_float(FATG2_ON_L, temp_pin, T_IO, 0);
//         tr_write_float(FATG3_H,    temp_pin, T_25 - tp_lengthOffset, 0);  // Event being measured
                  tr_write_float(FATG3_H,    temp_pin, T_25, 0);
                  tr_write_float(FATG4_L,    temp_pin, T_75, 0);
                  tr_write_int(FATSPTR,      temp_pin, (CAL_TIMESET + 2) | 0x80, 0);  //PASS timeset
                  tr_write_float(FATG1_DNOA, temp_pin, T_50, 0);
                  tr_write_float(FATG2_ON_L, temp_pin, T_IO, 0);
                  tr_write_float(FATG3_H,    temp_pin, T_25, 0);
                  tr_write_float(FATG4_L,    temp_pin, T_75, 0);
               }
            }
            break;
         }
      }  //if (use_float)
      else
      {
         if ((ev_ts->UserConfig.FX_BoardChan_Map[temp_chan] == EVb_PECHS) ||
             (ev_ts->UserConfig.FX_BoardChan_Map[temp_chan] == EVb_PECFX2))
         {
            t1_time = T_IO;
            t2_time = T_25 + DriverVariance[temp_chan];
            t3_time = T_75 + DriverVariance[temp_chan];
            if (slope == 0)
            {
               t2_time -= riseFallOffset;
               t3_time -= riseFallOffset;
            }
            t4_time = -1;
            t1R_time = t2R_time = t3R_time = t4R_time = -1;
         }
         else
         {
            t1_time = T_IO;
            t2_time = T_IO;
            t3_time = T_25 + DriverVariance[temp_chan];
            t4_time = T_75 + DriverVariance[temp_chan];
            t1R_time = t2R_time = t3R_time = t4R_time = T_IO;
         }

         switch (slope)
         {
            //  --------                 --------
            //          \               /
            //           ---------------
            case 0:
//       case EVc_COMP_ES_LOW_SEARCH:
//       case EVc_COMP_ES_HIGHI_SEARCH:
//       case EVc_COMP_OW_LOW_SEARCH:
//       case EVc_COMP_CW_HIGH_SEARCH:
            if ((ev_ts->UserConfig.FX_BoardChan_Map[temp_chan] == EVb_PECHS) ||
                (ev_ts->UserConfig.FX_BoardChan_Map[temp_chan] == EVb_PECFX2))
            {
               t1_event = T1_ON_HIGH;
               t2_event = T2_LOW;
               t3_event = T3_HIGH;
               t4_event = T4_NOA;
            }
            else
            {
               t1_event = T1_NOA;
               t2_event = T2_ON_HIGH;
               t3_event = T3_LOW;
               t4_event = T4_HIGH;
            }
            break;
            //           ---------------
            //          /               \			.
            //  --------                 --------
            case 1:
//       case EVc_COMP_ES_HIGH_SEARCH:
//       case EVc_COMP_ES_LOWI_SEARCH:
//       case EVc_COMP_OW_HIGH_SEARCH:
//       case EVc_COMP_CW_LOW_SEARCH:
            if ((ev_ts->UserConfig.FX_BoardChan_Map[temp_chan] == EVb_PECHS) ||
                (ev_ts->UserConfig.FX_BoardChan_Map[temp_chan] == EVb_PECFX2))
            {
               t1_event = T1_ON_LOW;
               t2_event = T2_HIGH;
               t3_event = T3_LOW;
               t4_event = T4_NOA;
            }
            else
            {
               t1_event = T1_NOA;
               t2_event = T2_ON_LOW;
               t3_event = T3_HIGH;
               t4_event = T4_LOW;
            }
            break;
         }  //switch (slope)

#if 0
         if (ev_ts->UserConfig.FX_BoardChan_Map[temp_chan] == EVb_PECFX2)
         {
            LoadTiming(temp_pin, CAL_TIMESET,      //SEARCH timeset
                       -1, -1,
                       -1, -1,
                       -1, -1,
                       -1, -1,
                       T_IO, T1_NOA,
                       T_IO, T2_NOA,
                       T_IO, T3_NOA,
                       T_IO, T4_NOA);
            LoadTiming(temp_pin, CAL_TIMESET + 2,  //PASS timeset
                       -1, -1,
                       -1, -1,
                       -1, -1,
                       -1, -1,
                        T_IO,  T1_NOA,
                        T_IO,  T2_NOA,
                        T_IO,  T3_NOA,
                        T_IO,  T4_NOA);
         }
#endif
         LoadTiming(temp_pin, CAL_TIMESET,      //SEARCH timeset
                    t1_time, t1_event,                   //Search Marker
                    t2_time, t2_event,
                    t3_time, t3_event,
                    t4_time, t4_event,
                    t1R_time, t1R_event,
                    t2R_time, t2R_event,
                    t3R_time, t3R_event,
                    t4R_time, t4R_event);
         LoadTiming(temp_pin, CAL_TIMESET + 2,  //PASS timeset
                    t1_time, t1_event,
                    t2_time, t2_event,
                    t3_time, t3_event,
                    t4_time, t4_event,
                    t1R_time, t1R_event,
                    t2R_time, t2R_event,
                    t3R_time, t3R_event,
                    t4R_time, t4R_event);
      }  //!use_float
   }
}  //EVc_TPTCalClass::EVc_LoadCompositeTiming

//SetupCompositePulse
// Tee-Pee TCal setup routine: Sets up all shorted drivers to form a composite
//  reference pulse for the pin of interest to align its strobe to. <<IPB>>
//

void EVc_TPTCalClass::
EVc_SetupCompositePulse()
{
//Setup relay connections, modes * levels for all pins involved in the driving of the composite pulse;
//Note that CompositePins is a pingroup which should be all physically present, functional pins.
//This means that if non-functional pins exist, they may be excluded from this pingroup.
//The system accuracy is impaired in that non-functional excluded pins cause stubbing and attenuation,
//while included non-functional pins may cause similar or even greater composite pulse distortion
//depending upon pin driver and path failure mode(s).  It is recommended that non-functional
//pins be excluded, in that the stubbing/attenuation effects are considered the lesser of
//potential evils. <<IPB>>

   //Is this REALY needed?
   pin_mode(CompositePins, EV_DRIVER_DROFF, EV_STROBE_MASK, LOAD_OFF_PIN, __FILE__, __LINE__, FALSE ); /* shut pin off */

   //Is this REALY needed?
   disconnect_pins (CompositePins, (ev_RTLS_relays)(CAL_RELAY | CAL1_RELAY),  0, __FILE__, __LINE__, FALSE );  // Open TCAL(Tee-Pee) path

   connect_pins(CompositePins, DCL, 0,__FILE__, __LINE__, FALSE); // Close PEPINFUN (DCL relays) to short all pins to the LoadBoard Tepee

   EVt_delay(1e-3, NULL, __FILE__, __LINE__);  //Wait for relays to settle

    //SPR 162376 - ev_ts->DynamicConfig no longer returns correct values
   levels(CompositePins, 0.0 , 3.0 , -1.0, -1.0 , 0, 0, 0, 0, 1.5, -1.5, 7.0);  //ev_ts->DynamicConfig.LimPETCL_Lo, ev_ts->DynamicConfig.LimPETCH_Hi);
   write_float(PEVTRM, CompositePins, 1.5, __FILE__, __LINE__);

//   levels(CompositePins,
//          TP_CAL_VIL, TP_CAL_VIH,
//          -1.0, -1.0,
//          TP_CAL_IOH, TP_CAL_IOHR,
//          TP_CAL_IOL, TP_CAL_IOLR,
//          TP_CAL_VRF,
//          TP_CAL_TCL, TP_CAL_TCH,
//          __FILE__, __LINE__, FALSE );

   EVt_delay(10e-3, NULL, __FILE__, __LINE__);       
   pin_mode(CompositePins, EV_DRIVER_NC, EV_STROBE_MASK, LOAD_OFF_PIN, __FILE__, __LINE__, FALSE );

   tr_write_int(CBALL, -1, 3, 0);
   tr_write_int(FAFMTMD, -1, FORCE_ON_LO, 0); // Force FARMNT outputs to ON and LOW
   tr_write_int(FAFMTMD, -1, FORCE_CLEAR, 0); // Clear force
   tr_write_int(CBALL, -1, 2, 0);

}  //EVc_TPTCalClass::EVc_SetupCompositePulse

//
// This function measures the rise and fall time of the TP pulse. It's not part of calibration, it's just a tool to be called.
void EVc_TPTCalClass::
EVc_MeasureRiseFall(int pre_post)
{
   int32 channel = 0;
   int32 lastChan = -1;
   double rise2575, fall7525;
   double riseMin = TR_NO_FLOAT, riseMax = TR_NO_FLOAT, fallMin = TR_NO_FLOAT, fallMax = TR_NO_FLOAT;
   double riseSum = 0, fallSum = 0;
   int riseCount = 0, fallCount = 0;
   double rise25, rise75, fall75, fall25;
   double maxVoltage=3.0, minVoltage = 0;
   int marker = 0;
   int sstatus[8];
   reg_names measmkr = TGR1;


   EVc_SetupCompositePulse();  //Set up modes of all pins defined in CompositePins to produce the composite pulse.
   //   EVc_LoadCompositeTiming();
   for (channel = 0; channel < PINS_PER_TPA; channel++)
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return;

      if (!PinToCal(channel)) continue;

      if (TR_DEBUG(TIMING_CAL, BIT_19, FALSE) /*&& (EV_CURTP->GetDlogFilter() == EV_FILTER_ON)*/)
    	  DLOG->DLOGflt.dlog_printf("MeasureRiseFall -- Channel %4d driver variance = %.3f\n", channel, DriverVariance[channel] * 1e9);

      if (ev_ts->UserConfig.FX_BoardChan_Map[channel] == EVb_PECFX2)
         tr_write_int(SETUP, ~channel, 0x14000000, 0);  //Select 3D1R: T1D, T2D, T3D, T2R
      //      EVc_SetupCompositePulseSlope(FALSE);// rising edge
      EVc_LoadCompositeTiming(1); // rising edge

      // Setup rising TP pulse compare
      if (ev_ts->UserConfig.FX_BoardChan_Map[channel] == EVb_PECFX2)
      {
         measmkr = TGR2;
         EVc_SetTepeeComp(TCH(channel), EVc_CT2, EVc_COMP_ES_HIGH_SEARCH);
      }
      else
      {
         measmkr = TGR1;
         EVc_SetTepeeComp(TCH(channel), EVc_CT1, EVc_COMP_ES_HIGH_SEARCH);
      }

      if (channel > 0)
         //Reset previous channel timing for composite pulse and move compare levels out of the way.
         EVc_LoadCompositeTiming(1, lastChan);

      //Set VIL to 50% of swing.  This is to provide proper termination
      //of the composite comming into the measuring channel
      tr_write_float (PEDVL, ~channel, (maxVoltage-minVoltage) / 2, 0);

      // Set VOH to 25%
      tr_write_float (PECVH, ~channel, (((maxVoltage-minVoltage) * .25) + minVoltage), 0);
      EVt_delay(1e-3, NULL, __FILE__, __LINE__);  //Delay after levels setup.
      // Search
      rise25 = CalibrationSearch(channel, measmkr, CAL_TIMESET, FALSE,
                             T_25 + 10e-9, T_25 - 6e-9, FALSE, &sstatus[0]);

      if (sstatus[0])
         DLOG->HaltOnError("rise25 failed");

      // Set VOH to 75%
      tr_write_float (PECVH, ~channel, (((maxVoltage-minVoltage) * .75) + minVoltage), 0);
      EVt_delay(1e-3, NULL, __FILE__, __LINE__);  //Delay after levels setup.
      // Search
      rise75 = CalibrationSearch(channel, measmkr, CAL_TIMESET, FALSE,
                             T_25 + 10e-9, T_25 - 6e-9, FALSE, &sstatus[1]);

      if (sstatus[1])
         DLOG->HaltOnError("rise75 failed");

      char buffer[80];
      if (pre_post == 0)
      {
         PreAdjustRise[channel] = rise75 - rise25;
         snprintf (buffer, sizeof(buffer), "Channel %d pre-adjustment risetime measured %fnS  (25%c = %fnS,  75%c = %fnS)\n",
                  channel, PreAdjustRise[channel] * 1e9, 0x25, rise25 * 1e9, 0x25, rise75 * 1e9);
      }
      else
      {
         PostAdjustRise[channel] = rise75 - rise25;
         snprintf (buffer, sizeof(buffer), "Channel %d post-adjustment risetime measured %fnS  (25%c = %fnS,  75%c = %fnS)\n",
                  channel, PreAdjustRise[channel] * 1e9, 0x25, rise25 * 1e9, 0x25, rise75 * 1e9);
      }
      DLOG->HaltOnTest(buffer);

      if (PreAdjustRise[channel] > 1.7e-9)
      {
         EV_BreakPoint("Rise time is greater than expected!\n"); 
         RunShmooPlot(channel, measmkr,
                      100, 0, 3.0,
                      100, rise25 - 10e-9, rise75 + 10e-9,
                      EVc_NORM_SHMOO, EVc_USE_CVH);
      }

      //Move PECVH out of the way
      tr_write_float (PECVH, ~channel, 4.0, 0);

      // Setup falling TP pulse compare
      EVc_LoadCompositeTiming(0); // falling edge

      // Setup falling TP pulse compare
      if (ev_ts->UserConfig.FX_BoardChan_Map[channel] == EVb_PECFX2)
      {
         measmkr = TGR2;
         EVc_SetTepeeComp(TCH(channel), EVc_CT2, EVc_COMP_ES_LOW_SEARCH);
      }
      else
      {
         measmkr = TGR1;
         EVc_SetTepeeComp(TCH(channel), EVc_CT1, EVc_COMP_ES_LOW_SEARCH);
      }

      if (channel > 0)
         //Reset previous channel timing for composite pulse and move compare levels out of the way.
         EVc_LoadCompositeTiming(0, lastChan);

      //      EVc_SetupCompositePulseSlope(TRUE);// falling edge
      // Set VOL to 75%
      tr_write_float (PECVL, ~channel, (((maxVoltage-minVoltage) * .75) + minVoltage), 0);
      EVt_delay(1e-3, NULL, __FILE__, __LINE__);  //Delay after levels setup.

      // Search
      fall75 = CalibrationSearch(channel, measmkr, CAL_TIMESET, FALSE,
                             T_25 + 10e-9, T_25 - 6e-9, FALSE, &sstatus[2]);
      if (sstatus[2])
         DLOG->HaltOnError("fall75 failed");

      // Set VOL to 25%
      tr_write_float (PECVL, ~channel, (((maxVoltage-minVoltage) * .25) + minVoltage), 0);
      EVt_delay(1e-3, NULL, __FILE__, __LINE__);  //Delay after levels setup.

      // Search
      fall25 = CalibrationSearch(channel, measmkr, CAL_TIMESET, FALSE,
                             T_25 + 10e-9, T_25 - 6e-9, FALSE, &sstatus[3]);
      if (sstatus[3])
         DLOG->HaltOnError("fall25 failed");

      if (pre_post == 0)
      {
         PreAdjustFall[channel] = fall25 - fall75;
         snprintf (buffer, sizeof(buffer), "Channel %d pre-adjustment falltime measured %fnS  (25%c = %fnS,  75%c = %fnS)\n",
                  channel, PreAdjustFall[channel] * 1e9, 0x25, fall25 * 1e9, 0x25, fall75 * 1e9);
      }
      else
      {
         PostAdjustFall[channel] = fall25 - fall75;
         snprintf (buffer, sizeof(buffer), "Channel %d post-adjustment falltime measured %fnS  (25%c = %fnS,  75%c = %fnS)\n",
                  channel, PostAdjustFall[channel] * 1e9, 0x25, fall25 * 1e9, 0x25, fall75 * 1e9);
      }
      DLOG->HaltOnTest(buffer);

      if (PreAdjustFall[channel] > 1.7e-9)
      {
         EV_BreakPoint("Fall time is greater than expected!\n");
         RunShmooPlot(channel, TGR1,
                      100, 0, 3.0,
                      100, fall75 - 10e-9, fall25 + 10e-9,
                      EVc_NORM_SHMOO, EVc_USE_CVL);
      }

      //Move PECVL out of the way
      tr_write_float (PECVL, ~channel, -1.0, 0);

      if (sstatus[0] || sstatus[1] || sstatus[2] || sstatus[3]) 
      {
         printf ("channel %4d, searches failed\n", channel);
         continue;
      }

//      rise2575 = rise75 - rise25;
//      fall7525 = fall25 - fall75;
//      printf ("Channel %4d  pre-adjustment 25-75 risetime = %f  75-25 falltime = %f\n",  channel, rise2575*1e9, fall7525*1e9);
//      riseMin = EVc_Min (riseMin, PreAdjustRise[channel});
//      riseMax = EVc_Max (riseMax, PreAdjustRise[channel});
//      riseSum += rise2575;
      if (pre_post == 0)
      {
         printf ("Channel %4d  pre-adjustment 25-75 risetime = %fnS (25%c = %fnS,  75%c = %fnS) 75-25 falltime = %f (25%c = %fnS,  75%c = %fnS)\n",
                 channel, PreAdjustRise[channel] * 1e9,  0x25, rise25 * 1e9, 0x25, rise75 * 1e9,
                 PreAdjustFall[channel] * 1e9, 0x25, fall25 * 1e9, 0x25, fall75 * 1e9);
         riseMin = EVc_Min (riseMin, PreAdjustRise[channel]);
         riseMax = EVc_Max (riseMax, PreAdjustRise[channel]);
         riseSum += PreAdjustRise[channel];

         fallMin = EVc_Min (fallMin, PreAdjustFall[channel]);
         fallMax = EVc_Max (fallMax, PreAdjustFall[channel]);
         fallSum += PreAdjustFall[channel];
      }
      else
      {
         printf ("Channel %4d  post-adjustment 25-75 risetime = %fnS (25%c = %fnS,  75%c = %fnS) 75-25 falltime = %fnS (25%c = %fnS,  75%c = %fnS)\n",
                 channel, PostAdjustRise[channel] * 1e9,  0x25, rise25 * 1e9, 0x25, rise75 * 1e9,
                 PostAdjustFall[channel] * 1e9, 0x25, fall25 * 1e9, 0x25, fall75 * 1e9);
         riseMin = EVc_Min (riseMin, PostAdjustRise[channel]);
         riseMax = EVc_Max (riseMax, PostAdjustRise[channel]);
         riseSum += PostAdjustRise[channel];

         fallMin = EVc_Min (fallMin, PostAdjustFall[channel]);
         fallMax = EVc_Max (fallMax, PostAdjustFall[channel]);
         fallSum += PostAdjustFall[channel];
      }
      riseCount++;

//      fallMin = EVc_Min (fallMin, fall7525);
//      fallMax = EVc_Max (fallMax, fall7525);
//      fallSum += fall7525;
      fallCount++;

#if 0
//Why is this here?????  The drive timing for the channel will be
//reset by LoadCompositeTiming at the start of the loop.
      EVc_LoadCompositeTiming(EVc_CT1, channel);
      LoadTiming(TCH(channel), CAL_TIMESET,
                 -1, -1,
                 -1, -1,
                 T_25+DriverVariance[channel], -1,
                 -1, -1,
                 -1, -1,
                 -1, -1,
                 -1, -1,
                 -1, -1);
#endif
      if (pre_post == 1)
         printf ("Channel %d Post-adjustment improvement in rise time %.3f,  fall time%.3f\n", 
                 channel, ((PreAdjustRise[channel] - PostAdjustRise[channel]) * 1e9), ((PreAdjustFall[channel] - PostAdjustFall[channel]) * 1e9));

      if ((channel % _pins_per_TP) == _pins_per_TP-1)
      {
         if (pre_post == 0)
            printf ("Pre-adjustment rise range=%.3f avg=%.3f  fall range=%.3f avg=%.3f\n", 
                    (riseMax-riseMin)*1e9, (riseSum/riseCount)*1e9, (fallMax-fallMin)*1e9, (fallSum/fallCount)*1e9);
         else
            printf ("Post-adjustment rise range=%.3f avg=%.3f  fall range=%.3f avg=%.3f\n", 
                    (riseMax-riseMin)*1e9, (riseSum/riseCount)*1e9, (fallMax-fallMin)*1e9, (fallSum/fallCount)*1e9);
         riseSum = 0;
         riseCount = 0;
         fallSum = 0;
         fallCount = 0;
         riseMin = fallMin = TR_NO_FLOAT;
         riseMax = fallMax = 0;
      }

      //Restore PEDVL value
      tr_write_float (PEDVL, ~channel, 0.0, 0);
      lastChan = channel;

   }  //Pin loop

   EVc_SetupCompositePulseSlope(FALSE);// rising edge
}  //EVc_TPTCalClass::EVc_MeasureRiseFall()


//
// PAR - Experimental code. As of 3-12-2004, this code makes a significant improvement to the rise/fall time of the TP
// pulse. This translates to a minor, but measureable improvement to the accuracy of the tester. However, the stability
// of the test is questionable. It attempts to measure 3 uncalibrated edges which are rather close together. At this time
// I don't think that the result really justifies the risk. However, as the accuracy of the tester improves, the
// improvement represented by this code will become more significant and we may decide to put it in.
//
//
// For each channel, set up a TP measurement with that channel's driver programmed to -10ns relative to the other channels.
// The resultant waveform should look like:
//
// Measure channel              TP channels
// High @ T_50-10nS             High @ T_50
//                                   +------------------------------------------------
//                                   |
//                                   |
//     +-------+^                    |
//     |       || 1/2 amplitude      |
//     |       |v    pulse           |
// ----+       +---------------------+                             
//     ^       ^                     ^
//     |       |                     |
//     |  (b)reflection of       (c)TP Pulse
//           shorted TP
//  (a)initial edge 
//      from driver
//
//
// From this we can well how well the driver aligns to the other channels in the TP pulse.
//
// (Edge b - Edge a) / 2 is the line length from the driver to the TP (TDR length)
// Edge c - Edge a - 10nS - 2*TDR length = Correction factor to align this pin with the TP.
// Explanation:
// Edge c is the time of the TP pulse.
// Edge a is the pin being measured
// 10nS is the time difference we programmed between the pin being measured and the TP pulse,
//    so we need to account for it.
// -2 * TDR length - we need to account for the TDR length twice. The first TDR length is the different
//    between where edge A is generated (right next to the comparator) and where the TP pulse is coming
//    from (the TP point on the TPCal board).
//    The second TDR length is for when we apply these adjustments. The driver timing needs to be corrected
//    for not only how the local driver differs from the TP pulse, but also for the length it needs to
//    travel to reach the TP point.
//
// By accounting for this difference when we program the TP, we should be able to align all of the channels 
// that make up the TP, making a cleaner TP pulse with a faster rise time.
//
// 2006/10/10 -mpb-  SPR 110099 - Update this function to use the already measured DCL->TP values that
//                   are obtained in a previous step (this function is normally run as a part of the
//                   CompAlign process.
bool EVc_TPTCalClass::
EVc_MeasureDriveAlign()
{
   double initialRise, finalRise;  //initialFall, 
   int sstatus[3];
   double minVariance, maxVariance, varianceSum, varianceCount;
   bool returnValue = TRUE;
   char msgbuff[128];

   if (tr_sp->reset_flag != EVs_RUN_MODE);

   // Set TP pulse on all pins (high @ 50%, use same marker/edge as compare calibration)
   EVc_SetupCompositePulse();  //Set up modes of all pins defined in CompositePins to produce the composite pulse.

   for (int chancnt = 0; chancnt < CompositePins.NumPins(); chancnt++)
   {

      if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

      EV_Pgid temp_pin = CompositePins.GetPgid(chancnt);
      int temp_chan = temp_pin.GetTCNum();
      if (ev_ts->UserConfig.FX_BoardChan_Map[temp_chan] == EVb_PECFX2)
      {
         LoadTiming(temp_pin, CAL_TIMESET,  //Search Timeset
                     0, T1_ON_LOW,
                    T_50+DriverVariance[temp_chan], T2_HIGH,
                    T_75+5e-9, T3_LOW,
                    -1, T4_NOA,
                    -1, -1,     //Don't clobber T3 drive
                    -1, -1,     // Search Marker
                    -1, T3_NOA,
                    -1, T4_NOA);
         LoadTiming(temp_pin, CAL_TIMESET+2,  //Pass Timeset
                     0, T1_ON_LOW,
                    T_50+DriverVariance[temp_chan], T2_HIGH,
                    T_75+5e-9, T3_LOW,
                    -1, T4_NOA,
                    -1, -1,     //Don't clobber T3 drive
                    -1, -1,
                    -1, T3_NOA,
                    -1, T4_NOA);
      }
      else
      {
         LoadTiming(temp_pin, CAL_TIMESET,  //Search Timeset
                    -1, T1_NOA,
                     0, T2_ON_LOW,
                    T_50+DriverVariance[temp_chan], T3_HIGH,
                    T_75+5e-9, T4_LOW,
                    -1, T1_NOA,     // Search Marker
                    -1, T2_NOA,
                    -1, T3_NOA,
                    -1, T4_NOA);
         LoadTiming(temp_pin, CAL_TIMESET+2,  //Pass Timeset
                    -1, T1_NOA,
                     0, T2_ON_LOW,
                    T_50+DriverVariance[temp_chan], T3_HIGH,
                    T_75+5e-9, T4_LOW,
                    -1, T1_NOA,
                    -1, T2_NOA,
                    -1, T3_NOA,
                    -1, T4_NOA);
      }
   }

   // ====================================================================
   if (TR_DEBUG(TIMING_CAL, BIT_19, FALSE))
   {
      printf("Measuring RISE/FALL of composite BEFORE corrections\n");
      EVc_MeasureRiseFall(0);
      //Reload timing
      for (int chancnt = 0; chancnt < CompositePins.NumPins(); chancnt++)
      {
         if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

         EV_Pgid temp_pin = CompositePins.GetPgid(chancnt);
         int temp_chan = temp_pin.GetTCNum();
         if (ev_ts->UserConfig.FX_BoardChan_Map[temp_chan] == EVb_PECFX2)
         {
            LoadTiming(temp_pin, CAL_TIMESET,  //Search Timeset
                        0, T1_ON_LOW,
                       T_50+DriverVariance[temp_chan], T2_HIGH,
                       T_75+5e-9, T3_LOW,
                       -1, T4_NOA,
                       -1, -1,     //Don't clobber T3 drive
                       -1, -1,      // Search Marker
                       -1, T3_NOA,
                       -1, T4_NOA);
            LoadTiming(temp_pin, CAL_TIMESET+2,  //Pass Timeset
                        0, T1_ON_LOW,
                       T_50+DriverVariance[temp_chan], T2_HIGH,
                       T_75+5e-9, T3_LOW,
                       -1, T4_NOA,
                       -1, -1,     //Don't clobber T3 drive
                       -1, -1,
                       -1, T3_NOA,
                       -1, T4_NOA);
         }
         else
         {
            LoadTiming(temp_pin, CAL_TIMESET,  //Search Timeset
                       -1, T1_NOA,
                        0, T2_ON_LOW,
                       T_50+DriverVariance[temp_chan], T3_HIGH,
                       T_75+5e-9, T4_LOW,
                       -1, T1_NOA,     // Search Marker
                       -1, T2_NOA,
                       -1, T3_NOA,
                       -1, T4_NOA);
            LoadTiming(temp_pin, CAL_TIMESET+2,  //Pass Timeset
                       -1, T1_NOA,
                        0, T2_ON_LOW,
                       T_50+DriverVariance[temp_chan], T3_HIGH,
                       T_75+5e-9, T4_LOW,
                       -1, T1_NOA,
                       -1, T2_NOA,
                       -1, T3_NOA,
                       -1, T4_NOA);
         }
      }  //pin loop
   }  //if (TR_DEBUG(TIMING_CAL, BIT_19, FALSE))
   // ====================================================================

   for (int group = 0; group < (PINS_PER_TPA/_pins_per_TP); group++)
   {
      minVariance = TR_NO_FLOAT;
      maxVariance = TR_NO_FLOAT;
      varianceSum=0;
      varianceCount=0;
      boolean group_used = FALSE;
      reg_names measmkr = TGR1;

      for (int channel = group*_pins_per_TP; channel < (group+1)*_pins_per_TP; channel++)
      {
         if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

         if (!PinToCal(channel)) continue;

         if (!group_used)
            group_used = TRUE;

         //Dont run this on PECHV for now
         if (ev_ts->UserConfig.FX_BoardChan_Map[channel] == EVb_PECFXHV)
         {
            group_used = FALSE;
            continue;
         }

         if (ev_ts->UserConfig.FX_BoardChan_Map[channel] == EVb_PECFX2)
            measmkr = TGR2;

         //Set compare high level to measure pin early incident (rising) edge
         tr_write_float (PECVH, ~channel, 1, 0);

#if __DONT_DO_FIRST_SHMOO__
         // ====================================================================
         if (TR_DEBUG(TIMING_CAL, BIT_7, FALSE))
         {
            printf("Channel %d - Shmoo of composite BEFORE correction\n", channel);
            //Kill off drive on current channel for clean shmoo
            if (ev_ts->UserConfig.FX_BoardChan_Map[channel] == EVb_PECFX2)
            {
               LoadTiming(TCH(channel), CAL_TIMESET, 
                          -1, T1_NOA, 
                          -1, T2_NOA, 
                          -1, T3_NOA,
                          -1, -1,
                          -1, -1,,          //Don't clobber T3 drive
                          -1, T2_ES2_HIGH,  //Make sure strobe is enabled for shmoo 
                          -1, -1,
                          -1, -1);
            }
            else
            {
               LoadTiming(TCH(channel), CAL_TIMESET, 
                          -1, -1,
                          -1, T2_NOA, 
                          -1, T3_NOA, 
                          -1, T4_NOA,
                          -1, T1_ES1_HIGH,  //Make sure strobe is enabled for shmoo 
                          -1, -1,
                          -1, -1,
                          -1, -1);
            }

            RunShmooPlot(channel, measmkr,
                         100, 0, 3.0,
                         100, T_50-15e-9, T_50+10e-9,
                         EVc_NORM_SHMOO, EVc_USE_CVH);
            //Reprogram drive on current channel to same timing as before
            if (ev_ts->UserConfig.FX_BoardChan_Map[channel] == EVb_PECFX2)
            {
               LoadTiming(TCH(channel), CAL_TIMESET,  //Search Timeset
                          -1, T1_ON_LOW,
                          -1, T2_HIGH,
                          -1, T3_LOW,
                          -1, -1,
                          -1, -1,
                          -1, -1,
                          -1, -1,
                          -1, -1);
            }
            else
            {
               LoadTiming(TCH(channel), CAL_TIMESET,  //Search Timeset
                          -1, -1,
                          -1, T2_ON_LOW,
                          -1, T3_HIGH,
                          -1, T4_LOW,
                          -1, -1,
                          -1, -1,
                          -1, -1,
                          -1, -1);
            }

            if (TR_DEBUG(TIMING_CAL, BIT_30, FALSE))
            {
               char outstr[500];
               memset(outstr, (char)0, sizeof(outstr));
               sprintf(outstr, "In EVc_MeasureDriveAlign Characterization - BEFORE correction!!!!!\nChannel %d", channel);
               EV_BreakPoint(outstr);
            }
         }  //if (TR_DEBUG(TIMING_CAL, BIT_7, FALSE))
         // ====================================================================
#endif

         // Set timing on measure pin T_50 - 10ns with high compare
         if (ev_ts->UserConfig.FX_BoardChan_Map[channel] == EVb_PECFX2)
         {
            LoadTiming(TCH(channel), CAL_TIMESET, 
                       -1, -1, 
                       T_50-10e-9, -1, 
                       -1, -1, 
                       -1, -1,
                       -1, -1,
                       -1, T2_ES2_HIGH, 
                       -1, -1,
                       -1, -1);
         }
         else
         { 
            LoadTiming(TCH(channel), CAL_TIMESET, 
                       -1, -1, 
                       -1, -1, 
                       T_50-10e-9, -1, 
                       -1, -1,
                       -1, T1_ES1_HIGH, 
                       -1, -1,
                       -1, -1,
                       -1, -1);
         }

         //
         // Find high transition at T_50 - 10ns
         if (ev_ts->UserConfig.FX_BoardChan_Map[channel] == EVb_PECHS)
            initialRise = CalibrationSearch(channel, measmkr, CAL_TIMESET, FALSE,
                                            T_50-15e-9, T_50, FALSE, &sstatus[0]);
         else
            initialRise = CalibrationSearch(channel, measmkr, CAL_TIMESET, FALSE,
                                            T_50-15e-9, T_50-8.0e-9, FALSE, &sstatus[0]);

         sprintf(msgbuff, "Channel %d Initial Rise failed", channel);
	 if (sstatus[0]) DLOG->HaltOnError(msgbuff);

//SPR 110099 - Remove falling edge search - replace pulse width with
//shorted TDR measurement
         sstatus[1]=0;
#if 0
         //Set compare low level to measure pin early reflected (falling) edge
         tr_write_float (PECVL, ~channel, 1, 0);

         // Change compare event to low compare
         if (ev_ts->UserConfig.FX_BoardChan_Map[channel] == EVb_PECFX2)
         {
            LoadTiming(TCH(channel), CAL_TIMESET,
                       -1, -1,
                       -1, -1,
                       -1, -1, 
                       -1, -1, 
                       -1, -1,
                       -1, T2_ES2_LOW,
                       -1, -1,
                       -1, -1);
         }
         else
         {
            LoadTiming(TCH(channel), CAL_TIMESET,
                       -1, -1,
                       -1, -1,
                       -1, -1, 
                       -1, -1, 
                       -1, T1_ES1_LOW,
                       -1, -1,
                       -1, -1,
                       -1, -1);
         }

         // Find low transition between T_50-10 and T_50
         initialFall =  CalibrationSearch(channel, measmkr, CAL_TIMESET, FALSE,
                                      initialRise+1.0e-9, T_50, FALSE, &sstatus[1]);

         sprintf(msgbuff, "Channel %d Initial Fall failed", channel);
	 if (sstatus[1])  DLOG->HaltOnError(msgbuff);
#endif

         //Set compare high level to measure pin incident (rising) edge of composite
         tr_write_float (PECVH, ~channel, 2, 0);

         if (ev_ts->UserConfig.FX_BoardChan_Map[channel] == EVb_PECFX2)
         {
            LoadTiming(TCH(channel), CAL_TIMESET,
                       -1, -1,
                       -1, -1, 
                       -1, -1,
                       -1, -1, 
                       -1, -1,
                       -1, T2_ES2_HIGH,
                       -1, -1,
                       -1, -1);
         }
         else
         {
            LoadTiming(TCH(channel), CAL_TIMESET,
                       -1, -1,
                       -1, -1, 
                       -1, -1,
                       -1, -1, 
                       -1, T1_ES1_HIGH,
                       -1, -1,
                       -1, -1,
                       -1, -1);
         }

         // Find high transition at T_50
         if (ev_ts->UserConfig.FX_BoardChan_Map[channel] == EVb_PECHS)
            finalRise =  CalibrationSearch(channel, measmkr, CAL_TIMESET, FALSE,
                                           initialRise, initialRise+25.0e-9, FALSE, &sstatus[2]);
         else
            finalRise =  CalibrationSearch(channel, measmkr, CAL_TIMESET, FALSE,
                                           initialRise+5.0e-9, T_50+15.0e-9, FALSE, &sstatus[2]);

         sprintf(msgbuff, "Channel %d Final Rise failed", channel);
	 if (sstatus[2])  DLOG->HaltOnError(msgbuff);

         // ====================================================================
	 if (TR_DEBUG(TIMING_CAL, BIT_7, FALSE))
         {
	    RunShmooPlot(channel, measmkr,
	    	         100, 0, 3.0,
			 100, 0, T_50+10e-9,
			 EVc_NORM_SHMOO, EVc_USE_CVH);
            char buffer[256];
            sprintf (buffer, "Channel %d -- After SHMOO plot!\n", channel);
            DLOG->HaltOnTest(buffer);
	 }
         // ====================================================================

//         if (sstatus[0] || sstatus[1] || sstatus[2]) 
         if (sstatus[0] || sstatus[2]) 
         {
	    // PAR - SPR 106000
	    // Adding this check now represents a new liability, i.e. current good hardware 
	    // in the field could fail this test. Taking out for now the ability for this to 
	    // fail. If it's a little bit off, it will really have only a very minor effect
	    // on system accuracy. If it's off by a bunch it will fail something else anwyay.
	    // We can restore the chance of failure on the next baseline of hardware.
            DriverVariance[channel] = 0; 
#if 0
            // We had a measurement failure. We can't really trust the drive alignments
            // for this group anymore, so just clear them and skip to the next group.
            printf ("*** ERROR: channel %d driver pre-align search failed\n", channel);

            DLOG->SetPinFail(channel);
            CalValid(channel, FALSE);
            FailBucket(channel, TRUE);      // keep track of all failing pins.

            for (int chanIdx = group*_pins_per_TP; chanIdx < (group+1)*_pins_per_TP; chanIdx++)
               DriverVariance[chanIdx] = 0;

            returnValue = FALSE;
            break;
#endif
         }
         else
         {
            double TDRLength = 0;  //(initialFall - initialRise) / 2.0;
            if (TCalData)
               TDRLength = ((EVc_TCalDataClass*)TCalData)->GetData(EVc_TP_Length, channel);
            DriverVariance[channel] = finalRise - initialRise - 10e-9 - 2*TDRLength;

            TR_DEBUG5(TIMING_CAL, BIT_26, FALSE, "channel %4d Pin Edge = %.3f  TP Edge = %.3f  Raw Driver Variance = %.3f  DCL->TP length = %.3f",
                      channel, initialRise * 1e9, finalRise * 1e9, DriverVariance[channel] * 1e9, TDRLength * 1e9);

            if (!FailBucket(channel))
            {
               minVariance = EVc_Min (minVariance, DriverVariance[channel]);
               maxVariance = EVc_Max (maxVariance, DriverVariance[channel]);
               varianceSum += DriverVariance[channel];
               varianceCount++;
            }

            if (TR_DEBUG(TIMING_CAL, BIT_30, FALSE))
            {
               char outstr[500];
               memset(outstr, (char)0, sizeof(outstr));
               sprintf(outstr, "In EVc_MeasureDriveAlign Pin Loop - after searches!!!!!");
               EV_BreakPoint(outstr);
            }
         }
         //
         // Restore timing on measure pin to T_50
         if (ev_ts->UserConfig.FX_BoardChan_Map[channel] == EVb_PECFX2)
         {
            LoadTiming(TCH(channel), CAL_TIMESET, 
                       -1, -1, 
//                    T_50+DriverVariance[channel], -1, 
//NOTE:  If we want the search to run iteratively then we need to make another local
//       version of DriverVariance to store the values and update the global version
//       of DriverVariance outside of this pin loop.
                       T_50, -1, 
                       -1, -1,
                       -1, -1,
                       -1, -1,
                       -1, T2_NOA, 
                       -1, -1,
                       -1, -1);
         }
         else
         {
            LoadTiming(TCH(channel), CAL_TIMESET, 
                       -1, -1, 
                       -1, -1,
//                    T_50+DriverVariance[channel], -1, 
//NOTE:  If we want the search to run iteratively then we need to make another local
//       version of DriverVariance to store the values and update the global version
//       of DriverVariance outside of this pin loop.
                       T_50, -1, 
                       -1, -1,
                       -1, T1_NOA, 
                       -1, -1,
                       -1, -1,
                       -1, -1);
         }
      } // for (channel)

      double grp_ave = varianceSum / varianceCount;
      if (group_used)
      {
         TR_DEBUG3(TIMING_CAL, BIT_26, FALSE, "minVariance=%.3f  maxVariance=%.3f  varianceAvg=%.3f\n", 
                   minVariance*1e9, maxVariance*1e9, grp_ave*1e9);
      }

      // Normalize the DriverVariance by subtracting the average from each one.
      for (int channel = group*_pins_per_TP; channel < (group+1)*_pins_per_TP; channel++)
      {
         if (PinToCal(channel) && varianceCount)
         {
            //Dont run this on PECHV for now
            if (ev_ts->UserConfig.FX_BoardChan_Map[channel] == EVb_PECFXHV)
               DriverVariance[channel] = 0;
            else
               DriverVariance[channel] -= grp_ave;
            TR_DEBUG2(TIMING_CAL, BIT_19, FALSE, "channel %4d Normalized Driver Variance = %.3f", 
                      channel, DriverVariance[channel]*1e9);  

         }
      }

      // ====================================================================
#if __DONT_DO_POST_CORRECTION_SHMOO__
      if (TR_DEBUG(TIMING_CAL, BIT_7, FALSE) && group_used)   //Run shmoo plots
      {
         //Load timing with DriverVariance
         //NOTE: This is the same setup as initially programmed above);
         printf("Reporgramming timing with DriverVariance added\n");
         for (int channel = group*_pins_per_TP; channel < (group+1)*_pins_per_TP; channel++)
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

            //Dont run this on PECHV for now
            if (ev_ts->UserConfig.FX_BoardChan_Map[channel] == EVb_PECFXHV)
               continue;

            EV_Pgid temp_pin = CompositePins.GetPgid(channel);
            printf("Channel %4d DriverVariance = %.3f\n", channel, DriverVariance[channel] * 1e9);
            if (ev_ts->UserConfig.FX_BoardChan_Map[channel] == EVb_PECFX2)
            {
               LoadTiming(temp_pin, CAL_TIMESET,      //SEARCH timeset
                          0, T1_ON_LOW,
                          T_50+DriverVariance[channel], T2_HIGH,
                          T_75+5e-9, T3_LOW,
                          -1, -1,
                          -1, -1,,            //Don't clobber T3 drive
                          T_IO, T2_ES2_HIGH,  //Make sure strobe is enabled for shmoo
                          -1, -1,
                          -1, -1);
               LoadTiming(temp_pin, CAL_TIMESET + 2,  //PASS timeset
                          0, T1_ON_LOW,
                          T_50+DriverVariance[channel], T2_HIGH,
                          T_75+5e-9, T3_LOW,
                          -1, -1,
                          -1, -1,,     //Don't clobber T3 drive
                          -1, T2_NOA,
                          -1, -1,
                          -1, -1);
            }
            else
            {
               LoadTiming(temp_pin, CAL_TIMESET,      //SEARCH timeset
                          -1, -1,
                           0, T2_ON_LOW,
                          T_50+DriverVariance[channel], T3_HIGH,
                          T_75+5e-9, T4_LOW,
                          T_IO, T1_ES1_HIGH,  //Make sure strobe is enabled for shmoo
                          -1, T2_NOA,
                          -1, T3_NOA,
                          -1, T4_NOA);
               LoadTiming(temp_pin, CAL_TIMESET + 2,  //PASS timeset
                          -1, -1,
                           0, T2_ON_LOW,
                          T_50+DriverVariance[channel], T3_HIGH,
                          T_75+5e-9, T4_LOW,
                          -1, T1_NOA,
                          -1, T2_NOA,
                          -1, T3_NOA,
                          -1, T4_NOA);
            }
         }

         for (int channel = group*_pins_per_TP; channel < (group+1)*_pins_per_TP; channel++)
         {
            printf("Channel %d - Shmoo of composite AFTER correction\n", channel);
            if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;
            //Kill off drive on current channel for clean shmoo
            if (ev_ts->UserConfig.FX_BoardChan_Map[channel] == EVb_PECFX2)
            {
               LoadTiming(TCH(channel), CAL_TIMESET, 
                          -1, T1_NOA, 
                          -1, T2_NOA, 
                          -1, T3_NOA,
                          -1, -1,
                          -1, -1,
                          -1, T2_ES2_HIGH,  //Make sure strobe is enabled for shmoo 
                          -1, -1,
                          -1, -1);
            }
            else
            {
               LoadTiming(TCH(channel), CAL_TIMESET, 
                          -1, -1,
                          -1, T2_NOA, 
                          -1, T3_NOA, 
                          -1, T4_NOA,
                          -1, T1_ES1_HIGH,  //Make sure strobe is enabled for shmoo 
                          -1, -1,
                          -1, -1,
                          -1, -1);
            }

            RunShmooPlot(channel, measmkr,
                         100, 0, 3.0,
                         100, T_50-15e-9, T_50+10e-9,
                         EVc_NORM_SHMOO, EVc_USE_CVH);

            //Reprogram drive on current channel to same timing as before
            if (ev_ts->UserConfig.FX_BoardChan_Map[channel] == EVb_PECFX2)
            {
               LoadTiming(TCH(channel), CAL_TIMESET,  //Search Timeset
                          -1, T1_ON_LOW,
                          -1, T2_HIGH,
                          -1, T3_LOW,
                          -1, -1,
                          -1, -1,
                          -1, T2_NOA,
                          -1, -1,
                          -1, -1);
            }
            else
            {
               LoadTiming(TCH(channel), CAL_TIMESET,  //Search Timeset
                          -1, -1,
                          -1, T2_ON_LOW,
                          -1, T3_HIGH,
                          -1, T4_LOW,
                          -1, T1_NOA,
                          -1, -1,
                          -1, -1,
                          -1, -1);
            }

            if (TR_DEBUG(TIMING_CAL, BIT_30, FALSE))
            {
               char outstr[500];
               memset(outstr, (char)0, sizeof(outstr));
               sprintf(outstr, "In EVc_MeasureDriveAlign Characterization - AFTER correction!!!!!\nChannel %d", channel);
               EV_BreakPoint(outstr);
            }
         }  //group channel loop
      }  //if run shmoo plots
#endif
      // ====================================================================

   } // for (group)

   // ====================================================================
   if (TR_DEBUG(TIMING_CAL, BIT_19, FALSE))
   {
      printf("Measuring RISE/FALL of composite AFTER corrections\n");
      EVc_MeasureRiseFall(1);
   }
   // ====================================================================

   return (returnValue);
}  //EVc_TPTCalClass::EVc_MeasureDriveAlign

//
// This function loads timing for group offset measurements with the FXTPCAL2 loadboard.
// It needs to set up a pulse that matches the reference signal.
void EVc_TPTCalClass::
EVc_LoadGroupOffset(int32 timeset, int32 group, double offset)
{
   double trigger_pulse_start = 20e-9;                                // Matches trigger pulse
   double trigger_pulse_width = 30e-9;                                // Matches trigger pulse
   //Set up "RZ" composite pulse on specified pin
   for (int chancnt = 0; chancnt < CompositePins.NumPins(); chancnt++)
   {    
      if (tr_sp->reset_flag != EVs_RUN_MODE) return;

      EV_Pgid temp_pin = CompositePins.GetPgid(chancnt);
      int temp_chan = temp_pin.GetTCNum();
      //
      // we only need to program timing for the group we are measuring
      if (temp_chan / 16 != group) continue;

      // note: since we are setting up the TP with calibrated values,
      // and the cal factors align the channels at the pogo pin,
      // subtract off the TP length for each channel to align the
      // channels at the TP instead.
      double tp_lengthOffset = TR_NO_FLOAT;
      if (TCalData)
         tp_lengthOffset = ((EVc_TCalDataClass*)TCalData)->GetData(EVc_TP_LengthOffset, temp_chan);

      // Write this using floats instead of the EVc_LoadTiming function to
      // get the values applied using calibration factors.
      double pulse_start = trigger_pulse_start - tp_lengthOffset + offset;

      tr_write_int(FATSPTR, temp_pin, timeset | 0x80, 0);
      if (ev_ts->UserConfig.FX_BoardChan_Map[temp_chan] == EVb_PECFX2)
      {
         tr_write_float(FATG1_ON_L, temp_pin, pulse_start-(1e-9), 0);             // move with pulse
         tr_write_float(FATG2_H, temp_pin, pulse_start, 0);                       // Event being measured
         tr_write_float(FATG3_L, temp_pin, pulse_start + trigger_pulse_width, 0); // move with pulse
         //
         // the feature which allows writing to a timeset while the pattern
         // is running seems a bit buggy, it's wiping out the event for TG3.
         // rewrite it here.
         tr_write_int(TGD12EV, temp_pin, T1_ON_LOW | T2_HIGH | 0xA000A0, 0);
         tr_write_int(TGD34EV, temp_pin, T3_LOW | 0xA0, 0);
      }
      else
      {
         tr_write_float(FATG1_DNOA, temp_pin, T_50, 0);
         tr_write_float(FATG2_ON_L, temp_pin, pulse_start-(1e-9), 0);             // move with pulse
         tr_write_float(FATG3_H, temp_pin, pulse_start, 0);                       // Event being measured
         tr_write_float(FATG4_L, temp_pin, pulse_start + trigger_pulse_width, 0); // move with pulse
         //
         // the feature which allows writing to a timeset while the pattern
         // is running seems a bit buggy, it's wiping out the event for TG3.
         // rewrite it here.
         tr_write_int(TGD34EV, temp_pin, T3_HIGH | T4_LOW | 0xA000A0, 0);
      }
   }
}

//
// Setup relays on the FXTPCAL2.
void EVc_TPTCalClass::
EVc_SetFXTPCAL2Relays (int group, boolean disconnect)
{
   BreakInTest *breakInTest = breakInTest->create();

// Codes to program into FXTPCAL2 to program a particular group into the phase comparator.
// These numbers came from the FXTPCAL2 spec.
//                       Group     0     1     2     3     4     5     6     7     8     9    10    11    12    13    14    15   16    17    18    19    20    21    22    23    24    25    26    27    28    29    30    31
   int relay_codes_FX[3][32] = { 0xf2, 0xd1, 0x53, 0x53, 0xf3, 0xd3, 0xf6, 0xf1, 0xf8, 0xe4, 0xe7, 0xac, 0xfc, 0xec, 0xfa, 0xe4, 0x19, 0x0b, 0x39, 0x39, 0x2d, 0x39, 0x0d, 0x0f, 0x8f, 0x6f, 0xce, 0xcf, 0xcf, 0xef, 0xaf, 0x7f,
                                 0x4f, 0x5f, 0x4f, 0x5f, 0x4e, 0x5e, 0x4e, 0x5e, 0x8f, 0xaf, 0x8f, 0xaf, 0x8d, 0xad, 0x8d, 0xad, 0xef, 0xcf, 0xef, 0xcf, 0xeb, 0xcb, 0xeb, 0xcb, 0x1f, 0x0f, 0x1f, 0x0f, 0x17, 0x07, 0x17, 0x07,
                                 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11,
   };

// Codes to program into MX20TPCAL2 to program a particular group into the phase comparator.
// These numbers came from the MX20TPCAL2 spec.
//                          Channel   0    16    32    48    80    64   112    96     | 8 - 31 Not Used  on MX20C ->
//                          Group     0     1     2     3     4     5     6     7     8     9    10    11    12    13    14    15   16    17    18    19    20    21    22    23    24    25    26    27    28    29    30    31
   int relay_codes_MX20C[3][32] = { 0x06, 0x0D, 0x07, 0x0F, 0x0B, 0x03, 0x09, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                                    0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
                                    0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11,
   };

// Codes to program into FXTPCAL3 to program a particular group into the phase comparator.
// These numbers came from the FXTPCAL3 spec and Daphne.
// The array is Register/Group/Tier where Tier is which 512 pin group

//                                   Group     0     1     2     3     4     5     6     7     8     9     10    11    12    13    14    15    16    17    18    19    20    21    22    23    24    25    26    27    28    29    30    31
   int relay_codes_FXTPCAL3[2][6][32] = { { { 0xFE, 0xFD, 0xFF, 0xFF, 0xFF, 0xFF, 0xFE, 0xFD, 0xFB, 0xF7, 0xFF, 0xFF, 0xFF, 0xFF, 0xFB, 0xF7, 0xEF, 0xDF, 0xFF, 0xFF, 0xFF, 0xFF, 0xEF, 0xDF, 0xBF, 0x7F, 0xFF, 0xFF, 0xFF, 0xFF, 0xBF, 0x7F }, //Reg 1
                                            { 0xAF, 0xBF, 0xAF, 0xBF, 0xAE, 0xBE, 0xAE, 0xBE, 0x5F, 0x7F, 0x5F, 0x7F, 0x5D, 0x7D, 0x5D, 0x7D, 0x3F, 0x1F, 0x3F, 0x1F, 0x3B, 0x1B, 0x3B, 0x1B, 0xFF, 0xEF, 0xFF, 0xEF, 0xF7, 0xE7, 0xF7, 0xE7 }, //Reg 2
                                            { 0xDB, 0xDB, 0xDB, 0xDB, 0xDB, 0xDB, 0xDB, 0xDB, 0xDB, 0xDB, 0xDB, 0xDB, 0xDB, 0xDB, 0xDB, 0xDB, 0xDB, 0xDB, 0xDB, 0xDB, 0xDB, 0xDB, 0xDB, 0xDB, 0xDB, 0xDB, 0xDB, 0xDB, 0xDB, 0xDB, 0xDB, 0xDB }, //Reg 3
                                            { 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, //Reg 4
                                            { 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, //Reg 5
                                            { 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF } }, //Reg 6
  

                                          { { 0xFE, 0xFD, 0xFF, 0xFF, 0xFF, 0xFF, 0xFE, 0xFD, 0xFB, 0xF7, 0xFF, 0xFF, 0xFF, 0xFF, 0xFB, 0xF7, 0xEF, 0xDF, 0xFF, 0xFF, 0xFF, 0xFF, 0xEF, 0xDF, 0xBF, 0x7F, 0xFF, 0xFF, 0xFF, 0xFF, 0xBF, 0x7F }, //Reg 1
                                            { 0xAF, 0xBF, 0xAF, 0xBF, 0xAE, 0xBE, 0xAE, 0xBE, 0x5F, 0x7F, 0x5F, 0x7F, 0x5D, 0x7D, 0x5D, 0x7D, 0x3F, 0x1F, 0x3F, 0x1F, 0x3B, 0x1B, 0x3B, 0x1B, 0xFF, 0xEF, 0xFF, 0xEF, 0xF7, 0xE7, 0xF7, 0xE7 }, //Reg 2
                                            { 0xDB, 0xDB, 0xDB, 0xDB, 0xDB, 0xDB, 0xDB, 0xDB, 0xDB, 0xDB, 0xDB, 0xDB, 0xDB, 0xDB, 0xDB, 0xDB, 0xDB, 0xDB, 0xDB, 0xDB, 0xDB, 0xDB, 0xDB, 0xDB, 0xDB, 0xDB, 0xDB, 0xDB, 0xDB, 0xDB, 0xDB, 0xDB }, //Reg 3
                                            { 0xFD, 0xFB, 0xFD, 0xFB, 0xFE, 0xF7, 0xFE, 0xF7, 0xDF, 0xBF, 0xDF, 0xBF, 0xEF, 0x7F, 0xEF, 0x7F, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, //Reg 4
                                            { 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFD, 0xFB, 0xFD, 0xFB, 0xFE, 0xF7, 0xFE, 0xF7, 0xDF, 0xBF, 0xDF, 0xBF, 0xEF, 0x7F, 0xEF, 0x7F }, //Reg 5
                                            { 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF } } //Reg 6
                                            
   };

//                    Group        0     1     2     3     4     5     6     7     8     9     10    11    12    13    14    15
   int relay_codes_HS[6][16] = { { 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },  //Reg 1
                                 { 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },  //Reg 2
                                 { 0xDD, 0xDD, 0xDD, 0xDD, 0xDF, 0xDF, 0xDF, 0xDF, 0xDF, 0xDF, 0xDF, 0xDF, 0xDD, 0xDD, 0xDD, 0xDD },  //Reg 3
                                 { 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },  //Reg 4
                                 { 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },  //Reg 5
                                 { 0xFE, 0xFF, 0xDF, 0xDE, 0xBD, 0xBF, 0xAF, 0xAD, 0xEB, 0xEF, 0xFF, 0xFB, 0x97, 0x9F, 0xBF, 0xB7 }   //Reg 6
   };

   //int32 dummy_rd;
   int32 tier = 0;
   int32 grpsel = group;

   /*dummy_rd =*/ tr_read_int(TPA_0, TSTCA, ~0, errptr);  //"Syncronizing" read per MMS

   // Use testscape function WriteRegister to access the DUT bus registers
   // on the SSBA board
   if (_tpcal_lb_pn == FXTPCAL2)
   {
      EVc_WriteDutBusRegister (0, relay_codes_FX[0][group]);
      EVc_WriteDutBusRegister (1, relay_codes_FX[1][group]);
      EVc_WriteDutBusRegister (2, relay_codes_FX[2][group]);
   }
   else if (_tpcal_lb_pn == MX20CTPCAL)
   {
      if (disconnect)
      {
         //Select the opposite group on the first tier relay to be connected.
         //This ensures that a mimimal stub attached to the dot for the pins being calibrated.
         int32 tmpVal = group % 4;
         switch(tmpVal)
         {
            case 0:
            case 3:
               grpsel += 1;
               break;
            case 1:
            case 2:
               grpsel -= 1;
               break;
         }
      }
      EVc_WriteDutBusRegister (0, relay_codes_MX20C[0][grpsel]);
      EVc_WriteDutBusRegister (1, relay_codes_MX20C[1][grpsel]);
      EVc_WriteDutBusRegister (2, relay_codes_MX20C[2][grpsel]);
   }
   else if (_tpcal_lb_pn == FXTPCAL3)
   {
      if (ev_ts->UserConfig.FX_BoardChan_Map[group * 16] == EVb_PECHS)
      {
         switch(group)
         {
            //This switch statement is used to translate between the tester group
            //and the relay select matrix that was given to me.  As you can see
            //in the comments below the HS pins are numbered starting in the high
            //order slot in the cage and the HS pin increases as the slot number
            //decreases.  Slot 21 = HS 0 - 15, slot 20 = HS 16 - 31, etc.  The
            //relay select matrix follows the same order but since the group number
            //is a function of the tester channel we have to translate.
            //This whole mess could easily be replace by an array but this codebdilmrsv
            //is a bit more descriptive of what's going on.
            case 4:  grpsel = 2;    break;  // Slot 14, Pins  64 -  79, HS  32 -  47
            case 5:  grpsel = 1;    break;  // Slot 20, Pins  80 -  95, HS  16 -  31, 
            case 6:  grpsel = 3;    break;  // Slot 13, Pins  96 - 111, HS  48 -  63
            case 7:  grpsel = 0;    break;  // Slot 21, Pins 112 - 127, HS   0 -  15

            case 12:  grpsel = 6;   break;  // Slot 14, Pins 192 - 207, HS  96 - 111
            case 13:  grpsel = 5;   break;  // Slot 20, Pins 208 - 223, HS  80 -  95
            case 14:  grpsel = 7;   break;  // Slot 13, Pins 224 - 239, HS 112 - 127
            case 15:  grpsel = 4;   break;  // Slot 21, Pins 240 - 255, HS  64 -  79

            case 20:  grpsel = 10;  break;  // Slot 14, Pins 320 - 335, HS 160 - 175
            case 21:  grpsel = 9;   break;  // Slot 20, Pins 336 - 351, HS 144 - 159
            case 22:  grpsel = 11;  break;  // Slot 13, Pins 352 - 367, HS 176 - 191
            case 23:  grpsel = 8;   break;  // Slot 21, Pins 368 - 383, HS 128 - 143

            case 28:  grpsel = 14;  break;  // Slot 14, Pins 448 - 463, HS 224 - 239
            case 29:  grpsel = 13;  break;  // Slot 20, Pins 464 - 479, HS 208 - 223
            case 30:  grpsel = 15;  break;  // Slot 13, Pins 480 - 495, HS 240 - 255
            case 31:  grpsel = 12;  break;  // Slot 21, Pins 496 - 511, HS 192 - 207
         }

         if (disconnect)
         {
            //Select the opposite group on the first tier relay to be connected.
            //This ensures that a mimimal stub attached to the dot for the pins being calibrated.
            int32 tmpVal = group % 4;
            switch(tmpVal)
            {
               case 0:
               case 3:
               grpsel += 1;
               break;
               case 1:
               case 2:
               grpsel -= 1;
               break;
            }
         }
//printf("Found PECHS in pins %d - %d -- grpsel = %d\n", group * 16, (group * 16) + 15, grpsel);
//printf("Reg 1 = 0x%X\n", relay_codes_HS[0][grpsel]);
//printf("Reg 2 = 0x%X\n", relay_codes_HS[1][grpsel]);
//printf("Reg 3 = 0x%X\n", relay_codes_HS[2][grpsel]);
//printf("Reg 4 = 0x%X\n", relay_codes_HS[3][grpsel]);
//printf("Reg 5 = 0x%X\n", relay_codes_HS[4][grpsel]);
//printf("Reg 6 = 0x%X\n", relay_codes_HS[5][grpsel]);
         EVc_WriteDutBusRegister (0, relay_codes_HS[0][grpsel]);
         EVc_WriteDutBusRegister (1, relay_codes_HS[1][grpsel]);
         EVc_WriteDutBusRegister (2, relay_codes_HS[2][grpsel]);
         EVc_WriteDutBusRegister (3, relay_codes_HS[3][grpsel]);
         EVc_WriteDutBusRegister (4, relay_codes_HS[4][grpsel]);
         EVc_WriteDutBusRegister (5, relay_codes_HS[5][grpsel]);
      }
      else
      {
         grpsel = group % 32;
         if (disconnect)
         {
            //Select the opposite group on the first tier relay to be connected.
            //This ensures that a mimimal stub attached to the dot for the pins being calibrated.
            if (group < 32)
               tier = 1;  //Select upper 512 pin group
            else
               tier = 0;  //Select lower 512 pin group
         }
         else
            tier = group / 32;
         EVc_WriteDutBusRegister (0, relay_codes_FXTPCAL3[tier][0][grpsel]);
         EVc_WriteDutBusRegister (1, relay_codes_FXTPCAL3[tier][1][grpsel]);
         EVc_WriteDutBusRegister (2, relay_codes_FXTPCAL3[tier][2][grpsel]);
         EVc_WriteDutBusRegister (3, relay_codes_FXTPCAL3[tier][3][grpsel]);
         EVc_WriteDutBusRegister (4, relay_codes_FXTPCAL3[tier][4][grpsel]);
         EVc_WriteDutBusRegister (5, relay_codes_FXTPCAL3[tier][5][grpsel]);
      }
   }  //FXTPCAL3

   /*dummy_rd =*/ tr_read_int(TPA_0, TSTCA, ~0, errptr);  //"Syncronizing" read per MMS
}  //EVc_SetFXTPCAL2Relays
