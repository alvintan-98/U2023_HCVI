////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Propietary.  Copyright 2005 by LTX,                 //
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
// Module: FX1_timecal_TS.cxx
// Created: February 10, 2005
// Description:
//         This file has tester specific code for FX1.
//
// History:
//           050210  -mpb- Created.
//           071002  -mpb- SPR 115762 - Update SetupTrigger function to use the first
//                         installed PEC card as the trigger source.
//           071210  -mpb- SPR 117649 - Added inital code for diff drive cal.
//           081205  -mpb- SPR 123792 - Add function to bypass PECHV attenuator.
//
////////////////////////////////////////////////////////////////////////////////////

#if !defined(TIMECAL_GROUPOFFSET_HXX)
#endif

#if !defined(TIMECAL_TPCAL_HXX)
#endif

#if !defined(TIMECAL_SLEW_HXX)
#endif

#if !defined(TIMECAL_DRIVEALIGN_HXX)
#endif

#if !defined(EVE_TIMESEARCH_HXX)
#include <etic/EVe_TimeSearch.hxx>
#endif

#if !defined(TIMECAL_DATA_HXX)
#include <timecal_Data.hxx>  //For EVc_TCalDataClass
#endif

#if !defined(EVITERATOR_HXX)
#include <evIterator.hxx>  //evPinIterator
#endif

#if !defined(EVE_ACTIVESITES_HXX)
#include <etic/EVe_Sites.hxx>  //For set_active_sites
#endif

#include "tester_struct.h"              // for ev_ts

#include <verilogSim.hxx>

using namespace std;
using namespace DCV;

int32 EVc_isTMBD3(int32 trigChan)
{
   int32 errval, *errptr = &errval;
   int32 readChan = (trigChan > 511) ? trigChan - 512 : trigChan;
   int32 tmbdRev = tr_read_int(TPA_0, TMREV, ~readChan, errptr);

   //for TMBD3 we need a different starting point for the search.
   if (tmbdRev < 129)
      return(FALSE);
   else
      return(TRUE);
}


void EVc_SelectPECHV_Atten(int32 inChan, boolean onOff)
{
   if (onOff)
      tr_write_int(DCLCR, ~inChan, 0x30000000, 0);  //Select attenuator
   else
      tr_write_int(DCLCR, ~inChan, 0x20000000, 0);  //Bypass attenuator
}


void EVc_SelectPECHV_Atten(EV_Pgid inPins, boolean onOff)
{
   if (onOff)
      tr_write_int(DCLCR, inPins, 0x30000000, 0);  //Select attenuator
   else
      tr_write_int(DCLCR, inPins, 0x20000000, 0);  //Bypass attenuator
}


void EVc_TPTCalClass::
EVc_SetupCompositePulseSlope(boolean InvertIt)
{
   TR_DEBUG1(TIMING_CAL, BIT_2, FALSE, "My SetupCompositePulseSlope - InvertIt = %d", InvertIt);

   int32 t2_val = (InvertIt == TRUE) ? T2_ON_LOW  : T2_ON_HIGH;
   int32 t3_val = (InvertIt == TRUE) ? T3_LOW  : T3_HIGH;
   int32 t4_val = (InvertIt == TRUE) ? T4_HIGH : T4_LOW;
   LoadTiming(CompositePins, CAL_TIMESET,
              -1, -1,
              -1, t2_val,
              -1, t3_val,
              -1, t4_val,
              -1, -1,
              -1, -1,
              -1, -1,
              -1, -1);
   LoadTiming(CompositePins, CAL_TIMESET + 2,  //PASS timeset
              -1, -1,
              -1, t2_val,
              -1, t3_val,
              -1, t4_val,
              -1, -1,
              -1, -1,
              -1, -1,
              -1, -1);
}  //EVc_TPTCalClass::EVc_SetupCompositePulseSlope


void EVc_TimeCal::
EVc_SetupPEDIFF(EV_Pgid pin_group, int32 inval)
{
   tr_write_int(DCLCR, pin_group, inval & 0xF00000, 0);
}


void EVc_TimeCal::
EVc_ResetPEIC(int32 inchan)
{
   if (inchan == -1)
   {
      tr_write_int(CBALL, -1, 3, 0);
      tr_write_int(DCLCR, -1, 0xC88044A, 0);
      tr_write_int(CBALL, -1, 2, 0);
   }
   else
      tr_write_int(DCLCR, ~inchan, 0xC88044A, 0);
}


void EVc_TimeCal::
EVc_DisableClamps(int32 inchan)
{
   if (inchan == -1)
   {
      tr_write_int(CBALL, -1, 3, 0);
      tr_write_int(DCLCR, -1, 0xC000000, 0);
      tr_write_int(CBALL, -1, 2, 0);
   }
   else
      tr_write_int(DCLCR, ~inchan, 0xC000000, 0);
}


void EVc_TimeCal::
EVc_SetupMUX(int32 inchan, int32 whichMUX, boolean enable)
{
   int32 errval, *errptr = &errval;
   int32 saveval = tr_read_int(TPA_0, TGMODE, ~inchan, errptr) & 0x700000;
   int32 wrval = 0x800000;  //initialize to WP value for MUX field

   switch(whichMUX)
   {
      case EVc_DriveCal:
      wrval |= (saveval & 0x400000);  //Preserve Comp MUX info
      if (enable)
         wrval |= DMUX_ENABLE;
      else
         wrval |= DMUX_DISABLE;
      break;
      case EVc_CompCal:
      wrval |= (saveval & 0x300000);  //Preserve Drive MUX info
      if (enable)
         wrval |= CMUX_ENABLE;
      else
         wrval |= CMUX_DISABLE;
      break;
   }

   if (inchan == -1)
   {
      tr_write_int(CBALL, ~0, 3, 0);
      tr_write_int(TGMODE, ~0, wrval, 0);
      tr_write_int(CBALL, ~0, 2, 0);
   }
   else
      tr_write_int(TGMODE, ~inchan, wrval, 0);
}


void EVc_TCalPrims::
EVc_ResetPEDHIDEL()
{
   tr_write_int(CBALL, ~0, 3, 0);
   tr_write_int(PEDHIDEL, ~0, 0x80908090, 0);
   tr_write_int(CBALL, ~0, 2, 0);
}


void EVc_TCalPrims::
EVc_MiscInit()
{
}


void EVc_TCalPrims::
EVc_ResetTMU_Mux()
{
   tr_write_int(CBALL, ~0, 0x3, 0);  //All-pin-write ON
   tr_write_int(PSTMUX, ~0, 0x8080, 0);
   tr_write_int(TMUSEL, ~0, 0x944, 0);
   tr_write_int(TMSTART, ~0, 0x220, 0);
   tr_write_int(TMSTOP, ~0, 0x220, 0);
   tr_write_int(TMINSTRIG1, ~0, 0x220, 0);
   tr_write_int(CBALL, ~0, 0x2, 0);  //All-pin-write OFF
}


void EVc_GroupOffsetClass::
SetupTrigger()
{
   int32 trigRise = 0x300;  //15nS  was 0x100 and 0x700 - adjusted for PECHV
   int32 trigFall = 0x900;  //45nS
   int32 groupIdx, trigChan = 0, trigSlot = 0;
   int32 errval, *errptr = &errval;

   //if we don't find something other than a PECHV then take the first installed PEC value
   reg_names BdIDReg = ev_name_to_reg_name("PEXBID");
   for (groupIdx = 0; groupIdx < EVc_MAX_GROUPS;  groupIdx++)
   {
      if (ev_ts->GetUserBdStatus(BdIDReg, ~0, groupIdx) == INSTALLED)
      {
         trigSlot = groupIdx;
         trigChan = groupIdx * 16;
         TR_DEBUG1(TIMING_CAL, BIT_2, FALSE, "Group offset trigger setup - using channel %d for trigger", trigChan);
         break;
      }
   }

   if ((TR_SymbolExists("TPCalTrigRise")) || (TR_SymbolExists("TPCalTrigFall")))
   {
      BaseSymbol *symb;
      Expr *ee;
      int32 riseVal(0), fallVal(0);

      symb = TR_FindSymbol ("TPCalTrigRise");
      if ((symb != NULL) && (symb->GetType() == EV_TEST_OPTIONS))
      {
         ee = ((EVO_Option *) symb)->GetContent();
         if ((ee != NULL) && (ee->GetFundementalType() == EXPR_REAL))
            riseVal = (int)ee->GetValue();
         printf("Found TPCalTrigRise OP-VAR of value 0x%X\n", riseVal);
         trigRise = riseVal;
      }

      symb = TR_FindSymbol ("TPCalTrigFall");
      if ((symb != NULL) && (symb->GetType() == EV_TEST_OPTIONS))
      {
         ee = ((EVO_Option *) symb)->GetContent();
         if ((ee != NULL) && (ee->GetFundementalType() == EXPR_REAL))
            fallVal = (int)ee->GetValue();
         printf("Found TPCalTrigFall OP-VAR of value 0x%X\n", fallVal);
         trigFall = fallVal;
      }
   }

   tr_write_int(CBALL, ~0, 3, 0);
   tr_write_int(FAFMTMDCTC, ~0, 0x2A, 0);
   tr_write_int(CBALL, ~0, 2, 0);

   //Setup channel 'C' of control PATGEN to pulse ON @ trigRise(20nS) and OFF @ trigFall(50nS)
   tr_write_int(FAFMTMDCTC, ~trigChan, 0x20, 0);

   tr_write_int(TSPTRCTC,   ~trigChan, 0x80, 0);   // Timeset 0
   tr_write_int(TGD1CTC,    ~trigChan, trigRise, 0);  //20nS
   tr_write_int(TGD2CTC,    ~trigChan, trigFall, 0);  //50nS (30nS pulse for 50% duty cycle)
   tr_write_int(TGD3CTC,    ~trigChan, 0, 0);
   tr_write_int(TGD4CTC,    ~trigChan, 0, 0);
   tr_write_int(TGD12EVCTC, ~trigChan, 0xA000A0, 0);  //TG1, TG2 NOA
   tr_write_int(TGD34EVCTC, ~trigChan, 0xA000A0, 0);  //TG3, TG4 NOA

   tr_write_int(TSPTRCTC,   ~trigChan, 0x81, 0);   // Timeset 1
   tr_write_int(TGD1CTC,    ~trigChan, trigRise, 0);  //20nS
   tr_write_int(TGD2CTC,    ~trigChan, trigFall, 0);  //50nS (30nS pulse for 50% duty cycle)
   tr_write_int(TGD3CTC,    ~trigChan, 0, 0);
   tr_write_int(TGD4CTC,    ~trigChan, 0, 0);
   tr_write_int(TGD12EVCTC, ~trigChan, 0xA400A5, 0);  //TG1 ON, TG2 OFF
   tr_write_int(TGD34EVCTC, ~trigChan, 0xA000A0, 0);  //TG3, TG4 NOA

   tr_write_int(TSPTRCTC,   ~trigChan, 0x82, 0);   // Timeset 2
   tr_write_int(TGD1CTC,    ~trigChan, trigRise, 0);  //20nS
   tr_write_int(TGD2CTC,    ~trigChan, trigFall, 0);  //50nS (30nS pulse for 50% duty cycle)
   tr_write_int(TGD3CTC,    ~trigChan, 0, 0);
   tr_write_int(TGD4CTC,    ~trigChan, 0, 0);
   tr_write_int(TGD12EVCTC, ~trigChan, 0xA400A5, 0);  //TG1 ON, TG2 OFF
   tr_write_int(TGD34EVCTC, ~trigChan, 0xA000A0, 0);  //TG3, TG4 NOA

   tr_write_int(TSPTRCTC,   ~trigChan, 0xFF, 0);   // Timeset 3f
   tr_write_int(TGD1CTC,    ~trigChan, trigRise, 0);  //20nS
   tr_write_int(TGD2CTC,    ~trigChan, trigFall, 0);  //50nS (30nS pulse for 50% duty cycle)
   tr_write_int(TGD3CTC,    ~trigChan, 0, 0);
   tr_write_int(TGD4CTC,    ~trigChan, 0, 0);
   tr_write_int(TGD12EVCTC, ~trigChan, 0xA400A5, 0);  //TG1 ON, TG2 OFF
   tr_write_int(TGD34EVCTC, ~trigChan, 0xA000A0, 0);  //TG3, TG4 NOA
   if (TR_DEBUG(TIMING_CAL, BIT_12, FALSE))
   {
      printf ("Placing tester trigger on vector 64 only. Make scope happy, make Wavecrest confused.\n");
      tr_write_int(CPMPTR, ~0, 0x40, 0);
      tr_write_int(CTCCON, ~trigChan, 0x08000000, 0);  //Trigger at vector 64
      tr_write_int(CPMPTR, ~0, 0x44, 0);
      tr_write_int(CTCCON, ~trigChan, 0x00000000, 0);
   }
   else
   {
      tr_write_int(CPMPTR, ~0, 0x40, 0);
      tr_write_int(CTCCON, ~trigChan, 0x08080808, 0);  //Trigger at vector 64, 65, 66, 67
      tr_write_int(CPMPTR, ~0, 0x44, 0);
      tr_write_int(CTCCON, ~trigChan, 0x08080808, 0);  //Trigger at vector 68, 69, 70, 71
   }

   tr_write_int(CBALL,  ~0, 3, 0);
   tr_write_int(PSTMUX, ~0, 0x9191, 0);  //Select Comp HIGH of PATGEN 0
   tr_write_int(TMUSEL, ~0, 0x924, 0);   //Select Instrument Trigger, TMUST[0], TMUSP[0]
   tr_write_int(CBALL,  ~0, 2, 0);

   int32 tmuMuxSel = 0x220;  //0x263;  //Default to Select QUAD 0, Slot 16
   int trigQuad = trigChan / 128;

   switch (trigQuad)
   {
      case 0: tmuMuxSel |= 0x040;  break;  //QUAD 0
      case 1: tmuMuxSel |= 0x080;  break;  //QUAD 1
      case 2: tmuMuxSel |= 0x0C0;  break;  //QUAD 2
      case 3: tmuMuxSel |= 0x100;  break;  //QUAD 3
   }

   int32 tmbdRev = tr_read_int(TPA_0, TMREV, ~trigChan, errptr);

   if (tmbdRev < 129)
   {
      //NOTE: for bits 0 - 2 of the TMU MUX select registers the slots are
      //      selected as follows (WP is bit 5):
      //000  -    PEC Slot 13   96 - 111  NOTE: For MX20C cards at 96 & 112 are swapped
      //001  -    PEC Slot 14   64 -  79  NOTE: For MX20C cards at 64 & 80 are swapped
      //010  -    PEC Slot 15   32 -  47
      //011  -    PEC Slot 16    0 -  15
      //100  -    PEC Slot 18   16 -  31
      //101  -    PEC Slot 19   48 -  63
      //110  -    PEC Slot 20   80 -  95
      //111  -    PEC Slot 21  112 - 127

      switch (trigSlot)
      {
         case 0: tmuMuxSel |= 0x3;  break;  //Pins   0 - 15
         case 1: tmuMuxSel |= 0x4;  break;  //Pins  16 - 31
         case 2: tmuMuxSel |= 0x2;  break;  //Pins  32 - 47
         case 3: tmuMuxSel |= 0x5;  break;  //Pins  48 - 63
         case 4:  //Pins  64 - 79
         {
            if (ev_ts->TesterHWConfig.tester_config.test_head_type == EVX_MX20C_HEAD)
               tmuMuxSel |= 0x6;
            else
               tmuMuxSel |= 0x1;
         }
         break;
         case 5:   //Pins  80 - 95
         {
            if (ev_ts->TesterHWConfig.tester_config.test_head_type == EVX_MX20C_HEAD)
               tmuMuxSel |= 0x1;
            else
               tmuMuxSel |= 0x6;
         }
         break;
         case 6:  //Pins  96 - 111
         {
            if (ev_ts->TesterHWConfig.tester_config.test_head_type == EVX_MX20C_HEAD)
               tmuMuxSel |= 0x7;
            else
               tmuMuxSel |= 0x0;
         }
         break;
         case 7:   //Pins 112 - 127
         {
            if (ev_ts->TesterHWConfig.tester_config.test_head_type == EVX_MX20C_HEAD)
               tmuMuxSel |= 0x0;
            else
               tmuMuxSel |= 0x7;
         }
         break;
      }
   }
   else
   {
      //For TMBD3 we just program the slot number directly
      tmuMuxSel |= (trigChan % 128) / 16;
   }

   TR_DEBUG3(TIMING_CAL, BIT_2, FALSE, "Group offset trigger setup - writing 0x%X to TMU select MUX for QUAD %d, Slot %d",
             tmuMuxSel, trigQuad, trigSlot);

   tr_write_int(TMSTART,    ~trigChan, tmuMuxSel, 0);   //Select quad and slot for TMUST
   tr_write_int(TMSTOP,     ~trigChan, tmuMuxSel, 0);   //Select quad and slot for TMUSP
   tr_write_int(TMINSTRIG1, ~trigChan, tmuMuxSel, 0);   //Select quad and slot for TRIG
}

boolean EVc_PinAttrs::
SaveInitialCondition()
{
   int32 pinnum, location, loc;

   InitialConditionSaved = FALSE;

   if (TR_DEBUG(TIMING_CAL, BIT_0, FALSE))
      printf("\nEnter EVc_PinAttrs :: SaveInitialCondition\n");
   else if (EV_CURTP->GetDlogFilter() == EV_FILTER_ON)
      printf("\nSaving Original Tester Condition \n");

   if (!GetUserModes())
      return(FALSE);

   if (tr_sp->reset_flag != EVs_RUN_MODE) return(FALSE);

   SaveCalLevels();
   if (tr_sp->reset_flag != EVs_RUN_MODE) return(FALSE);

   InitialCondition.IGSTART_data = tr_read_int(TPA_0, IGSTART, ~0, errptr);
   InitialCondition.TSCPMA_data  = tr_read_int(TPA_0, TSCPMA, ~0, errptr);
   InitialCondition.CPATM1_data  = tr_read_int(TPA_0, CPATM1, ~0, errptr) | 0x00104444;
   InitialCondition.CPAIFC_data  = tr_read_int(TPA_0, CPAIFC, ~0, errptr);
   InitialCondition.CPASOC_data  = tr_read_int(TPA_0, CPASOC, ~0, errptr);

   for (loc = CPM_first; loc < CPM_last; loc++)
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return(FALSE);

      tr_write_int(IGSTART, ~0, loc, 0);
      InitialCondition.IGINS_data[loc] = tr_read_int(TPA_0, IGINS, ~0, errptr);
      InitialCondition.IGDAT_data[loc] = tr_read_int(TPA_0, IGDAT, ~0, errptr);
      InitialCondition.DPACM_data[loc] = tr_read_int(TPA_0, DPACM, ~0, errptr);

      //Save TSINT period timeset and pattern select.
      tr_write_int(TSCPMA, ~0, loc, 0);
      InitialCondition.TSCLTSA_data[loc] = tr_read_int(TPA_0, TSCLTSA, ~0, errptr);
   }

   //Save CPM data
   for (pinnum = 0; pinnum < PINS_PER_TPA; pinnum++)
   {
      if (!pins_to_cal[pinnum]) continue;

      if (tr_sp->reset_flag != EVs_RUN_MODE) return(FALSE);

      for (location = CPM_first, loc = 0; location < CPM_last; location += 4, loc++)
      {
         if (tr_sp->reset_flag != EVs_RUN_MODE) return(FALSE);

         tr_write_int(CPMPTR_D2, ~0, location, 0);
         InitialCondition.FACPM_data[pinnum][loc] = tr_read_int(TPA_0, FACPM, ~pinnum, errptr);
      }
   }  //Pin Loop

   //Save Drive MUX Mode, Sync Clock, and PECHF MUX/Differential modes
   for (pinnum = 0; pinnum < PINS_PER_TPA; pinnum++)
   {
      if (!pins_to_cal[pinnum]) continue;

      if (tr_sp->reset_flag != EVs_RUN_MODE) return(FALSE);

      InitialCondition.TGMODE_data[pinnum] = (tr_read_int(TPA_0, TGMODE, ~pinnum, errptr) & 0x8000) | 0x10000;
      InitialCondition.PEMODE_data[pinnum] = (tr_read_int(TPA_0, PEMODE, ~pinnum, errptr) & 0x2B37) | 0x5448;
//      InitialCondition.PEDIFF_data[pinnum] = (tr_read_int(TPA_0, PEDIFF, ~pinnum, errptr) & 0x5B6F6F) | 0xA49090;
//      InitialCondition.PEBIBBCT_data[pinnum] = (tr_read_int(TPA_0, PEBIBBCT, ~pinnum, errptr) & 0x7) | 0x8;
   }

   //The following writes are needed due to the fact that processing a pattern sequence
   //object in SaveInitialCondition that has output_only, MUX, or SYNC pins will leave
   //these pins set up in these modes thereby making it impossible to run standard timing
   //calibration on these pins. These setups will be restored in RestoreInitialCondition.
   tr_write_int(TGMODE, Cal_Pins, 0x800, 0);  //Reset Drive MUX
   tr_write_int(PEMODE, Cal_Pins, 0x448, 0);  //Reset XOR mode, load normal.
   tr_write_int(VXSCMD, Cal_Pins, 0x4AA, 0);      //Reset sync clock modes on the channel PATI
   tr_write_int(VXSCMDCT, Cal_Pins, 0x4AA, 0);  //Reset sync clock modes on the control PATI.
//   tr_write_int(PEDIFF, Cal_Pins, 0xA49090, 0);  //Reset MUX and differential modes.
//   tr_write_int(PEBIBBCT, Cal_Pins, 0x8, 0);   //Reset S/S control bits.
   TR_DEBUG0(TIMING_CAL, BIT_0, FALSE, "\nEVc_PinAttrs :: SaveInitialCondition Exit\n");

   InitialConditionSaved = TRUE;
   return TRUE;
}  //EVc_PinAttrs::SaveInitialCondition()


void EVc_SlewCalClass::
Tweak_PecHV_RF(int32 inchan, int32 twkval, EVc_RiseFall rf)
{
   int32 prog_Val(0);
   switch (rf)
   {
      case EVc_Rise: prog_Val = twkval | 0x1000;  break;
      case EVc_Fall: prog_Val = (twkval << 16) | 0x10000000;  break;
   }
   tr_write_int(DCLCALRF, ~inchan, prog_Val, 0);
}

//  Focus cal only function that deskews PECHS differential
//  pair pins using the PEDHIDEL register
//
//  There are couple of steps to do this:
//  1) Set up the following conditions:
//     a)Even pin with differential compare and single-ended drive.
//     b)Odd pin driving HIGH at 50% of even pin swing
//     c)Set up differential compare
//  2) Time search rising and falling edges to get both
//     crossover points
//  3) Set up even pin with differential drive
//  4) Time search rising and falling edges to get both
//     crossover points
//  5) Tweak PEDHIDEL register until the crossovers for both
//     rising and falling match.
boolean EVc_DriveAlignClass::
CalibrateDiffPairs()
{
   int32 channel, oddChan = 0;
   int32 pincnt = 0;
   const int riseWP = 0x80;
   const int fallWP = 0x800000;
   int s_status[4];
   double crossPtRise_1, crossPtFall_1;
   double initCrossPtRise_2, initCrossPtFall_2;
   boolean retval = RETURN_PASS;  //Return value of function.
   boolean adjustOddPin = TRUE;  //FALSE;
   boolean riseErr = FALSE;
   boolean fallErr = FALSE;

   EVc_TCalDataClass *tcal_Data = (EVc_TCalDataClass*)TCalData;

   DLOG->SetTestTitle("FocusCal: Differential Drive Deskew");
   DLOG->DLOGflt.setTestIDIncrement(0);

   int32 test_id_save = DLOG->DLOGflt.getTestID();

   int tstrChan;
   EV_Pgid tempPin;
   evPinIterator pinInfo(CalPins);

   ev_SiteNumber siteNum;
   ev_SiteInfo loaded = EV_CURTP->GetLoadedSites();
   ev_SiteIterator siteIter(EV_CURTP->GetLoadedSites());
   set_active_sites(loaded);

   //Make sure we're in D3R1 mode on channels calibrated in DiffMode.
   for (tempPin = pinInfo.Next(); !pinInfo.Done(); tempPin = pinInfo.Next())  //Check group.
   {
      //Iterate through all sites for the current tempPin.
      for (siteNum = siteIter.Start(); !siteIter.Done(); siteNum = siteIter.Next())
      {
         tstrChan = tempPin.GetTCNum(siteNum);  //Get real tester channel for this pgid pin for this site.

         if (PinToCal(tstrChan) && DiffPin(tstrChan))
         {
            TR_DEBUG1(TIMING_CAL, BIT_0, FALSE, "Setting D3R1 mode on channel %d", tstrChan);
            tr_write_int(SETUP, ~tstrChan, 0x14000000, 0);
         }
      }
   }

   tr_write_int(CBALL, ~0, 0x3, 0);
   tr_write_int(PEDHIDEL, ~0, 0x80908090, 0);  //Write all channels coarse delay to 0, fine delay to default value of 0x10
   tr_write_int(FAFMTMD, ~0, FORCE_ON_LO, 0);
   tr_write_int(FAFMTMD, ~0, FORCE_CLEAR, 0);
   tr_write_int(PERLY, ~0, 2, 0);
   tr_write_int(CBALL, ~0, 0x2, 0);

   write_int(FATSPTR, CalPins, 0x80, __FILE__, __LINE__);
   write_float(FATG4_DNOA, CalPins, T_IO, __FILE__, __LINE__);  //NOTE: We only use 3 drive markers to make sure this works
   write_float(FATG1_H,    CalPins, T_25, __FILE__, __LINE__);  //with both PECHS and PECFX2 cards.
   write_float(FATG2_ES2H, CalPins, T_IO, __FILE__, __LINE__);
   write_float(FATG3_L,    CalPins, T_75, __FILE__, __LINE__);

   write_int(FATSPTR, CalPins, 0x82, __FILE__, __LINE__);
   write_float(FATG4_DNOA, CalPins, T_IO, __FILE__, __LINE__);
   write_float(FATG1_H,    CalPins, T_25, __FILE__, __LINE__);
   write_float(FATG2_ES2H, CalPins, T_50, __FILE__, __LINE__);
   write_float(FATG3_L,    CalPins, T_75, __FILE__, __LINE__);

   for (channel = 0; channel < PINS_PER_TPA; channel++)
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

      if ((!PinToCal(channel)) || (!DiffPin(channel)))
         continue;

      if ((channel % 2) != 0)
         continue;  //Skip odd pins

      if ((ev_ts->UserConfig.FX_BoardChan_Map[channel] != EVb_PECHS) &&
          (ev_ts->UserConfig.FX_BoardChan_Map[channel] != EVb_PECFX2))
         continue;  //Skip non-PECHS pins

      int32 testIdOff = GetTestID_Off(channel);
      DLOG->DLOGflt.setTestID(test_id_save + testIdOff);

      if ((!(EV_CURTP->GetDlogFilter() == EV_FILTER_ON)) && ((pincnt % PINS_PER_FARM) == 0))
         DLOG->DLOGflt.printf(".");

      oddChan = channel + 1;

      int32 adjChan = adjustOddPin ? oddChan : channel;  //Which channel to adjust
      double user_DVH = PinAttrs.EVc_CalLevel(channel, EVc_VIH);
      double user_DVL = PinAttrs.EVc_CalLevel(channel, EVc_VIL);
      double midPt = user_DVL + ((user_DVH - user_DVL) / 2);
      TR_DEBUG4(TIMING_CAL, BIT_15, FALSE, "Channel %d user_DVH = %fV, user_DVL = %fV, midPt = %fV",
                channel, user_DVH, user_DVL, midPt);

      tr_write_float(PEDVH, ~channel, user_DVH, 0);
      tr_write_float(PEDVL, ~channel, user_DVL, 0);
      tr_write_float(PECVH, ~channel, 5.0, 0);
      tr_write_float(PECVL, ~channel, -1.0, 0);

      tr_write_float(PEDVH, ~oddChan, midPt, 0);
      tr_write_float(PEDVL, ~oddChan, user_DVL, 0);
      tr_write_float(PECVH, ~oddChan, 5.0, 0);
      tr_write_float(PECVL, ~oddChan, -1.0, 0);
      EVt_delay(10e-3, NULL, __FILE__, __LINE__);

      tr_write_int(FAFMTMD, ~channel, 0x20, 0);
      tr_write_int(FAFMTMD, ~oddChan, 0x2F, 0);
      tr_write_int(DCLCR, ~channel, 0x890000, 0);  //Set single-ended drive and DIFF compare

      double temp_comp = T_25;
      DLOG->SetParameters(temp_comp, temp_comp - 5e-9, temp_comp + 5e-9);
      if (!diagUseHW())
         DLOG->DLOGflt.setUpper(100e-9);  //Set higher upper limit for simulate mode

      if (diagUseHW())
      {
         crossPtRise_1 = CalibrationSearch(channel, TGR2, CAL_TIMESET, FALSE,
                                           T_25-5e-9, T_50, FALSE, &s_status[0]);

         if (s_status[0])
         {
            printf("-F- Channel %4d time search_1 failed during intial differential Rise edge mesaurement!\n", channel);
            FailBucket(channel, TRUE);
            CalValid(channel, FALSE);
            retval = RETURN_FAIL;
            DLOG->HaltOnError("Timing Calibration -- Halt On Error in Drive Align DIFF Cal, Rise 1 - time search failed");
         }
         else
         {
            TR_DEBUG2(TIMING_CAL, BIT_15, FALSE, "Channel %d cross point RISE 1 = %fnS",
                      channel, crossPtRise_1 * 1e9);

            char outstr[500];
            memset(outstr, (char)0, sizeof(outstr));
            sprintf(outstr, "Timing Calibration -- Halt On Test in Drive Align DIFF Cal, Channel %d Rise 1", channel);
            DLOG->HaltOnTest(outstr);
            if (TR_DEBUG(TIMING_CAL, BIT_30, FALSE))
            {
               EV_BreakPoint(outstr);
            }
         }

         if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

         crossPtFall_1 = CalibrationSearch(channel, TGR2, CAL_TIMESET, FALSE,
                                           T_75+10e-9, T_50, FALSE, &s_status[1]);

         if (s_status[1])
         {
            printf("-F- Channel %4d time search_1 failed during intial differential FALL edge mesaurement!\n", channel);
            FailBucket(channel, TRUE);
            CalValid(channel, FALSE);
            retval = RETURN_FAIL;
            DLOG->HaltOnError("Timing Calibration -- Halt On Error in Drive Align DIFF Cal, Fall 1 - time search failed");
         }
         else
         {
            TR_DEBUG2(TIMING_CAL, BIT_15, FALSE, "Channel %d cross point FALL 1 = %fnS",
                      channel, crossPtFall_1 * 1e9);

            char outstr[500];
            memset(outstr, (char)0, sizeof(outstr));
            sprintf(outstr, "Timing Calibration -- Halt On Test in Drive Align DIFF Cal, Channel %d Fall 1", channel);
            DLOG->HaltOnTest(outstr);
            if (TR_DEBUG(TIMING_CAL, BIT_30, FALSE))
            {
               EV_BreakPoint(outstr);
            }
         }


         if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

         tr_write_float(PEDVH, ~oddChan, user_DVH, 0);
         tr_write_int(FAFMTMD, ~oddChan, 0x20, 0);  //Re-enable odd pin.
         tr_write_int(DCLCR, ~channel, 0x990000, 0);  //Set DIFF drive and DIFF compare
         EVt_delay(10e-3, NULL, __FILE__, __LINE__);

         initCrossPtRise_2 = CalibrationSearch(channel, TGR2, CAL_TIMESET, FALSE,
                                               T_25-5e-9, T_50, FALSE, &s_status[2]);

         if (s_status[2])
         {
            printf("-F- Channel %4d time search_2 failed during intial differential Rise edge mesaurement!\n", channel);
            FailBucket(channel, TRUE);
            CalValid(channel, FALSE);
            retval = RETURN_FAIL;
            DLOG->HaltOnError("Timing Calibration -- Halt On Error in Drive Align DIFF Cal, initial cross point Rise 2 - time search failed");
         }
         else
         {
            TR_DEBUG2(TIMING_CAL, BIT_15, FALSE, "Channel %d intitial cross point RISE 2 = %fnS",
                      channel, initCrossPtRise_2 * 1e9);

            char outstr[500];
            memset(outstr, (char)0, sizeof(outstr));
            sprintf(outstr, "Timing Calibration -- Halt On Test in Drive Align DIFF Cal, Channel %d initial cross point Rise 2", channel);
            DLOG->HaltOnTest(outstr);
            if (TR_DEBUG(TIMING_CAL, BIT_30, FALSE))
            {
               EV_BreakPoint(outstr);
            }
         }

         if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

         initCrossPtFall_2 = CalibrationSearch(channel, TGR2, CAL_TIMESET, FALSE,
                                               T_75+10e-9, T_50, FALSE, &s_status[1]);

         if (s_status[2])
         {
            printf("-F- Channel %4d time search_2 failed during intial differential FALL edge mesaurement!\n", channel);
            FailBucket(channel, TRUE);
            CalValid(channel, FALSE);
            retval = RETURN_FAIL;
            DLOG->HaltOnError("Timing Calibration -- Halt On Error in Drive Align DIFF Cal, intitial cross point Fall 2 - time search failed");
         }
         else
         {
            TR_DEBUG2(TIMING_CAL, BIT_15, FALSE, "Channel %d intitial cross point FALL 2 = %fnS",
                      channel, initCrossPtFall_2 * 1e9);

            char outstr[500];
            memset(outstr, (char)0, sizeof(outstr));
            sprintf(outstr, "Timing Calibration -- Halt On Test in Drive Align DIFF Cal, Channel %d initial cross point Fall 2", channel);
            DLOG->HaltOnTest(outstr);
            if (TR_DEBUG(TIMING_CAL, BIT_30, FALSE))
            {
               EV_BreakPoint(outstr);
            }
         }

         if (TR_DEBUG(TIMING_CAL, BIT_15, FALSE))
         {
            printf("Channel %d\n", channel);
            printf("  Initial Rise diff = %fpS\n", (initCrossPtRise_2 - crossPtRise_1) * 1e12);
            printf("  Initial Fall diff = %fpS\n", (initCrossPtFall_2 - crossPtFall_1) * 1e12);
         }


// ++++++++++++++++++++++++++++++++++++++++++++++++++++++++

         double crossPtRise_2, crossPtFall_2;
         double riseDiff = 0.0;
         double fallDiff = 0.0;
         double absDiff = 0.0;
         boolean riseDone = FALSE;
         boolean fallDone = FALSE;
         int riseDly = 16;
         int fallDly = 16;
         int dlyMax = 31;
         int dlyMin = 0;
         int32 delayVal;

         riseErr = FALSE;
         fallErr = FALSE;

         do
         {
            riseDiff = 0.0;
            crossPtRise_2 = CalibrationSearch(channel, TGR2, CAL_TIMESET, FALSE,
                                              T_25-5e-9, T_50, FALSE, &s_status[0]);

            if (s_status[0])
            {
               printf("-F- Channel %4d time search_1 failed during differential Rise adjustment!\n", channel);
               FailBucket(channel, TRUE);
               CalValid(channel, FALSE);
               retval = RETURN_FAIL;
               riseErr = TRUE;
               DLOG->HaltOnError("Timing Calibration -- Halt On Error in Drive Align DIFF Cal, cross point Rise 2 - time search failed");
            }
            else
            {
               riseDiff = crossPtRise_2 - crossPtRise_1;

               TR_DEBUG4(TIMING_CAL, BIT_15, FALSE, "Channel %d cross point RISE 2 with rise delay of 0x%X  = %fnS, RISE diff = %fpS",
                         channel, riseDly, crossPtRise_2 * 1e9, riseDiff * 1e12);

               char outstr[500];
               memset(outstr, (char)0, sizeof(outstr));
               sprintf(outstr, "Timing Calibration -- Halt On Test in Drive Align DIFF Cal, Channel %d cross point Rise 2", channel);
               DLOG->HaltOnTest(outstr);
               if (TR_DEBUG(TIMING_CAL, BIT_30, FALSE))
               {
                  EV_BreakPoint(outstr);
               }
            }


            absDiff = fabs(riseDiff);
            if (absDiff > 20e-12)
            {
               if (riseDiff > 0)
                  riseDly--;
               else
                  riseDly++;
               if ((riseDly > dlyMax) || (riseDly < dlyMin))
               {
                  printf("-F- Channel %4d exceeded limit of RISE adjustment!\n", channel);
                  riseDly = 0x10;
                  riseErr = TRUE;
                  DLOG->HaltOnError("Timing Calibration -- Halt On Error in Drive Align DIFF Cal");
               }
            }
            else
               riseDone = TRUE;

            //Write new rise delay value.
            if ((!riseDone) && (!riseErr))
            {
               if (adjustOddPin)
               {
                  //The odd pin is inverted so the 'rise' delay ajusts the fall
                  //and the 'fall' delay adjusts the rise.
                  delayVal = (riseDly << 16) | fallWP;
                  tr_write_int(PEDHIDEL, ~oddChan, delayVal, 0);
               }
               else
               {
                  delayVal = riseDly | riseWP;
                  tr_write_int(PEDHIDEL, ~channel, delayVal, 0);
               }
               EVt_delay(10e-3, NULL, __FILE__, __LINE__);
            }

         } while ((!riseDone) && (!riseErr));

         do
         {
            fallDiff = 0.0;
            crossPtFall_2 = CalibrationSearch(channel, TGR2, CAL_TIMESET, FALSE,
                                              T_75+10e-9, T_50, FALSE, &s_status[1]);

            if (s_status[1])
            {
               printf("-F- Channel %4d time search_2 failed during differential FALL adjustment!\n", channel);
               FailBucket(channel, TRUE);
               CalValid(channel, FALSE);
               retval = RETURN_FAIL;
               DLOG->HaltOnError("Timing Calibration -- Halt On Error in Drive Align DIFF Cal, cross point Fall 2 - time search failed");
               fallErr = TRUE;
            }
            else
            {
               fallDiff = crossPtFall_2 - crossPtFall_1;

               TR_DEBUG4(TIMING_CAL, BIT_15, FALSE, "Channel %d cross point FALL 2 with fall delay of 0x%X  = %fnS, FALL diff = %fpS",
                         channel, fallDly, crossPtFall_2 * 1e9, fallDiff * 1e12);

               char outstr[500];
               memset(outstr, (char)0, sizeof(outstr));
               sprintf(outstr, "Timing Calibration -- Halt On Test in Drive Align DIFF Cal, Channel %d cross point Fall 2", channel);
               DLOG->HaltOnTest(outstr);
               if (TR_DEBUG(TIMING_CAL, BIT_30, FALSE))
               {
                  EV_BreakPoint(outstr);
               }
            }

            absDiff = fabs(fallDiff);
            if (absDiff > 20e-12)
            {
               if (fallDiff > 0)
                  fallDly--;
               else
                  fallDly++;
               if ((fallDly > dlyMax) || (fallDly < dlyMin))
               {
                  printf("-F- Channel %4d exceeded limit of FALL adjustment!\n", channel);
                  fallDly = 0x10;
                  fallErr = TRUE;
                  DLOG->HaltOnError("Timing Calibration -- Halt On Error in Drive Align DIFF Cal");
               }
            }
            else
               fallDone = TRUE;

            //Write new fall delay value.
            if ((!fallDone) && (!fallErr))
            {
               //The odd pin is inverted so the 'rise' delay ajusts the fall
               //and the 'fall' delay adjusts the rise.
               if (adjustOddPin)
               {
                  delayVal = fallDly | riseWP;
                  tr_write_int(PEDHIDEL, ~oddChan, delayVal, 0);
               }
               else
               {
                  delayVal = (fallDly << 16) | fallWP;
                  tr_write_int(PEDHIDEL, ~channel, delayVal, 0);
               }
               EVt_delay(10e-3, NULL, __FILE__, __LINE__);
            }

         } while ((!fallDone) && (!fallErr));

         //Clean up
         tr_write_int(DCLCR, ~channel, 0x880000, 0);  //Set single-ended drive and compare
         tr_write_int(FAFMTMD, ~oddChan, 0x20, 0);
         tr_write_float(PEDVH, ~oddChan, 3.0, 0);

         //The odd pin is inverted so the 'rise' delay ajusts the fall
         //and the 'fall' delay adjusts the rise.
         int32 saveVal = adjustOddPin ? ((riseDly << 16) | fallDly) : ((fallDly << 16) | riseDly);
         diff_drive_rf_cal[adjChan] = saveVal;
//        if (EV_CURTP->GetDlogFilter() == EV_FILTER_ON)
	 if ((!riseErr) && (!fallErr))     
         {
	     DLOG->DLOGflt.setUnit("S");
	     DLOG->DLOGflt.setDisableScaling(FALSE);
	     DLOG->DLOGflt.setScale(DLOG_SCALE_AUTO);
	     DLOG->SetParameters(0.0, -1.0e-9, 1.0e-9);

            double driveSwing = user_DVH - user_DVL;
//            printf("Channel %d final delay values for a spread of ", adjChan);
//            if (driveSwing < 1.0)
//               printf("%fmV ", driveSwing * 1000);
//            else
//               printf("%fV ", driveSwing);
//            printf("--  Rise = 0x%X, Fall = 0x%X\n\n", riseDly, fallDly);
	    char valStr[8];
            if (driveSwing < 1.0)
		snprintf(valStr, sizeof(valStr), "%fmV ", driveSwing * 1000);
            else
		snprintf(valStr, sizeof(valStr), "%fV ", driveSwing);

	    std::string dlogStr("Differential RISE adjust for swing of ");
	    dlogStr += valStr;
	    DLOG->TestFloat(channel, dlogStr.c_str(), riseDly * 20e-12, "");

	    int32 curTestId = DLOG->DLOGflt.getTestID();
	    DLOG->DLOGflt.setTestID(curTestId + 1000);

	    dlogStr = "Differential FALL adjust for swing of ";
	    dlogStr += valStr;
	    DLOG->TestFloat(channel, dlogStr.c_str(), fallDly * 20e-12, "");

	    curTestId = DLOG->DLOGflt.getTestID();
	    DLOG->DLOGflt.setTestID(curTestId - 1000);
         }

      }  //If HW
      else
      {
         diff_drive_rf_cal[adjChan] = ((channel / 16) << 16) | channel % 16;
         printf("Channel %d simulated cal value for rise/fall DIFF pair = 0x%X\n", adjChan, diff_drive_rf_cal[adjChan]);
      }

      //Update cal data sturcture with data
      if (tcal_Data != NULL)
         tcal_Data->StuffData(EVc_DiffDriveRF_Cal, adjChan, diff_drive_rf_cal[adjChan]);

      if (riseErr || fallErr)
      {
         retval = RETURN_FAIL;
         FailBucket(channel, TRUE);
         CalValid(channel, FALSE);
      }
      pincnt +=2;
   }  //pin loop

   return(retval);
}  //EVc_DriveAlignClass::CalibrateDiffPairs()
