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
// Module: timecal_Vern.cxx
// Created: February 4, 2005
// Description:
//             Class for calibration of verniers and VCOs.
//
// History:
//            050204  -mpb- Created from VX6 file.
//            050523  -mpb- SPR 100085 - Add cal for base period.
//            080109  -mpb- SPR 116117 - Add code to deal properly with VCOs above pin 511.
//            090306  -mpb- SPR 124890 - Add delay between VCO delay write and VCO lock readback
//                                       to allow VCO to settle.
//         
////////////////////////////////////////////////////////////////////////////////////

#if !defined(TIMECAL_VERN_HXX)
#include <timecal_Vern.hxx>
#endif

#if !defined(EVE_TIMESEARCH_HXX)
#endif

#if !defined(VFILE_HXX)
#endif

#include "tester_struct.h"              // for ev_ts
#include <verilogSim.hxx>

static double default_BP = 625e-12;  //Default base period
static double max_BP     = 638e-12;  //Minimum base period
static int32 vco_sel = 0xC0000000;   //For VCOs in pins 0 - 511
static int32 vco_sel2 = 0xC3000000;  //For VCOs in pins 512 - 1023
static int32 vco_wp  = 0x10000;
static int32 vco_default = 0xA;

EVc_VernCalClass::
EVc_VernCalClass(EVc_PinAttrs &pin_attrs,
                 EVc_TCalPrims &tcal_prims,
                 CalDLOG *dlog) :
   EVc_TimeCal(pin_attrs, tcal_prims, dlog),  //Initilization of base class member
   CalPins(pin_attrs.EVc_CalPins()),
   CompositePins(pin_attrs.EVc_CompositePins())
{
   int32 tchan;
   for (tchan = 0; tchan < PINS_PER_TPA / 4; tchan++)
   {
      vco[tchan] = 0;
   }

   for (tchan = 0; tchan < EVc_MAX_GROUPS; tchan++)
      vco_ct[tchan] = 0;
}


EVc_VernCalClass::
~EVc_VernCalClass()
{
   tr_write_float(BASE_PER, ~0, default_BP, 0);
}


int32 EVc_VernCalClass::
GetData(EVc_TCalIntData datatype, int32 tchan)
{
   switch(datatype)
   {
      case EVc_VCO_CT:        return(GetVCO_Dat(VCO_CT, tchan));
      case EVc_VCO:           return(GetVCO_Dat(VCO_PinAll, tchan));
   }
   return 0;
}


void EVc_VernCalClass::
StuffVCO_Dat(int32 vco_type, int32 inchan, int32 inval)
{
   int32 brdnum = inchan / 16;
   int32 qchan = (inchan / 4) % 4;
   int32 orval = inval & 0x1F;
   switch(vco_type)
   {
      case VCO_CT:  vco_ct[brdnum] = inval;  break;
      case VCO_Pin:
      {
         switch(qchan)
         {
            case 0: vco[brdnum] |= orval;  break;
            case 1: vco[brdnum] |= (orval << 8);  break;
            case 2: vco[brdnum] |= (orval << 16);  break;
            case 3: vco[brdnum] |= (orval << 24);  break;
         }
      }
      break;
   }
}


int32 EVc_VernCalClass::
GetVCO_Dat(int32 vco_type, int32 inchan)
{
   int32 brdnum = inchan / 16;
   int32 qchan = (inchan / 4) % 4;
   switch(vco_type)
   {
      case VCO_CT:  return(vco_ct[brdnum] & 0x1F);
      case VCO_Pin:
      {
         switch(qchan)
         {
            case 0: return(vco[brdnum] & 0x1F);
            case 1: return((vco[brdnum] & 0x1F00) >> 8);
            case 2: return((vco[brdnum] & 0x1F0000) >> 16);
            case 3: return((vco[brdnum] & 0x1F000000) >> 24);
         }
      }
      case VCO_PinAll: return(vco[brdnum]);
      default: return(-1);
   }
}


int EVc_VernCalClass::
FindSweetSpot(int32 nomBP, int32 maxBP)
{
   int retval = -1;
   int first_Match = -1/*, last_Match = -1*/;
   int cnt, tmp_Nom, tmp_Max;
   int32 intersection = 0;
   int32 valtot = 0, numgood = 0;

   for (cnt = 0; cnt < 32; cnt++)
   {
      tmp_Nom = nomBP & (1 << cnt);
      tmp_Max = maxBP & (1 << cnt);

      if ((tmp_Nom != 0) && (tmp_Nom == tmp_Max))
      {
         if (first_Match == -1)
            first_Match = cnt;
         //last_Match = cnt;
         valtot += cnt;
         numgood++;
      }
   }

   if (first_Match != -1)
   {
      if (numgood > 2)
         retval = (int)(ceil((float)valtot / numgood));
      else
         //If we only had two counts overlap, return the lowest
         retval = first_Match;
   }

   return(retval);
}


int32 EVc_VernCalClass::
GetVCO_Info(int32 vcotype, int32 inchan)
{
   int32 wdat, rdval, vcoval, cnt = 0;
   int32 errval, *errptr = &errval;
   int32 valtot = 0;
   int32 vco_msk = 0xF00;
   int32 vco_shft = 8;
   int numgood = 0/*, lastgood = -1*/;
   int vals[32];
   int32 retval = 0;
   boolean goodval = FALSE;
   const char *vname = (vcotype == VCO_Pin) ? "Channel" : "Control";

   reg_names vcoreg = (vcotype == VCO_Pin) ? VXAMSU : _VXAMSU16;
   if ((inchan > 511) && (ev_ts->UserConfig.FX_BoardChan_Map[inchan] == EVb_PECFX2))
      tr_write_int(vcoreg, ~inchan, vco_sel2, 0);
   else
      tr_write_int(vcoreg, ~inchan, vco_sel, 0);

   do
   {
      wdat = vco_wp | cnt;
      tr_write_int(vcoreg, ~inchan, wdat, 0);
      EVt_delay(100e-6, NULL, __FILE__, __LINE__);  //SPR 124890 - Add delay to ensure stability
      rdval = tr_read_int(TPA_0, vcoreg, ~inchan, errptr);

      vcoval = (rdval & vco_msk) >> vco_shft;
      if (vcoval == 5)
      {
         goodval = TRUE;
         retval |= (1 << cnt);
         numgood++;
         valtot += cnt;
         //lastgood = cnt;
      }

      if (vcoval == 5)
      {
         TR_DEBUG3(TIMING_CAL, BIT_1, FALSE, "Channel %4d -- Found good %s VCO status for value of %d", inchan, vname, cnt);

         vals[cnt] = 1;
      }
      else
      {
         TR_DEBUG4(TIMING_CAL, BIT_1, FALSE, "Channel %4d -- %s VCO status = 0x%X for value of %d", inchan, vname, rdval, cnt);
         vals[cnt] = 0;
      }
      if (TR_DEBUG(TIMING_CAL, BIT_30, FALSE))
      {
         char outstr[500];
         memset(outstr, (char)0, sizeof(outstr));
         sprintf(outstr, "In %s VCO cal loop!!!!!", vname);
         EV_BreakPoint(outstr);
      }
      cnt++;
   } while (cnt < 32);

 //  if ((EV_CURTP->GetDlogFilter() == EV_FILTER_ON) || !goodval)
   {
      if (!goodval)
      	 DLOG->DLOGflt.dlog_printf("*** ");
      DLOG->DLOGflt.dlog_printf("Channel %4d  -- ", inchan);
      int32 baseper = tr_read_int(TPA_0, BASE_PER, ~0, 0);
      if (baseper == 0)
         DLOG->DLOGflt.dlog_printf("DEFLT  ");
      else
         DLOG->DLOGflt.dlog_printf("OTHER  ");
      for (cnt = 0; cnt < 32; cnt++)
         DLOG->DLOGflt.dlog_printf("%d", vals[cnt]);
      DLOG->DLOGflt.dlog_printf(" (BASE_PER = %d)\n", baseper);
   }

   if (goodval)
      return(retval);

   return(-1);
}  //GetVCO_Info

int32 EVc_VernCalClass::
CalVCO(int32 vcotype, int32 inchan)
{
   int32 vco_base = 0, vco_max = 0;
   int32 wrval, sweety;
   const char *vname = (vcotype == VCO_Pin) ? "Channel" : "Control";
   reg_names vcoreg = (vcotype == VCO_Pin) ? VXAMSU : _VXAMSU16;

   if (TR_DEBUG(TIMING_CAL, BIT_1, FALSE))
      printf("Cal VCO @ DEFAULT base period\n");

   tr_write_float(BASE_PER, ~0, default_BP, 0);
   vco_base = GetVCO_Info(vcotype, inchan);
   if (vco_base == -1)
      return(vco_base);

   if (tr_sp->reset_flag != EVs_RUN_MODE) return -1;

   if (TR_DEBUG(TIMING_CAL, BIT_1, FALSE))
      printf("Cal VCO @ MAX base period\n");

   tr_write_float(BASE_PER, ~0, max_BP, 0);
   vco_max = GetVCO_Info(vcotype, inchan);
   if (vco_max == -1)
      return(vco_max);

   if (tr_sp->reset_flag != EVs_RUN_MODE) return -1;

   tr_write_float(BASE_PER, ~0, default_BP, 0);
   sweety = FindSweetSpot(vco_base, vco_max);
  // if (EV_CURTP->GetDlogFilter() == EV_FILTER_ON)
   DLOG->DLOGflt.dlog_printf("Channel %4d %s VC0 final value = %d\n", inchan, EV_NS(vname), sweety);

   if ((inchan > 511) && (ev_ts->UserConfig.FX_BoardChan_Map[inchan] == EVb_PECFX2))
      wrval = vco_sel2 | vco_wp;
   else
      wrval = vco_sel | vco_wp;
   if (sweety == -1)
      wrval |= 0xA;
   else
      wrval |= sweety;

   tr_write_int(vcoreg, ~inchan, wrval, 0);

   return(sweety);
}

boolean EVc_VernCalClass::
Execute()
{
   boolean retval = RETURN_PASS; //Assume PASS
   int32 channel, vcoch, chanmod;
   int32 pincnt = 0, tmpcnt;

   DLOG->SetTestTitle("TimeCal VCO Calibration");

   for (channel = 0; channel < PINS_PER_TPA; channel++)
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

      if (PinToCal(channel))
      {
//         if ((!(EV_CURTP->GetDlogFilter() == EV_FILTER_ON)) && ((pincnt % PINS_PER_FARM) == 0))
//            DLOG->DLOGflt.printf(".");
         pincnt++;

         if (!diagUseHW())
         {
            DLOG->DLOGflt.pass(channel);
            chanmod = channel % 4;
            if (chanmod == 0)
            {
               vcoch = channel / 4;
               StuffVCO_Dat(VCO_Pin, channel, vcoch);
               //if (EV_CURTP->GetDlogFilter() == EV_FILTER_ON)
               DLOG->DLOGflt.dlog_printf("Writing channel %d vco to simulated value of %d\n", channel, GetVCO_Dat(VCO_Pin, channel));
            }

            chanmod = channel % 16;
            if (chanmod == 0)
            {
               vcoch = channel / 16;
               StuffVCO_Dat(VCO_CT, channel, vcoch);
               //if (EV_CURTP->GetDlogFilter() == EV_FILTER_ON)
               DLOG->DLOGflt.dlog_printf("Writing channel %d vco_ct to simulated value of %d\n", channel, vco_ct[vcoch]);
            }
            continue;
         }  //If SIMUATE

         chanmod = channel % 16;
         if (chanmod == 0)
         {
            //Do per-board control PATI cal
            vcoch = CalVCO(VCO_CT, channel);
            if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

            if (vcoch == -1)
            {
               StuffVCO_Dat(VCO_CT, channel, vco_default);
               retval = FALSE;
               printf("*** Channel %4d Control PATI VCO calibration failed!!!!!\n", channel);
               for(tmpcnt = channel; tmpcnt < channel + 16; tmpcnt++)
               {
                  DLOG->SetPinFail(tmpcnt);
                  FailBucket(tmpcnt, TRUE);
               }
               DLOG->HaltOnError("Timing Calibration -- Halt On Error in control PATI VCO calibration - cal failed");
            }
            else
            {
               StuffVCO_Dat(VCO_CT, channel, vcoch);
               for(tmpcnt = channel; tmpcnt < channel + 16; tmpcnt++)
                  DLOG->DLOGflt.pass(tmpcnt);
            }
            DLOG->HaltOnTest("Timing Calibration -- Halt On Test in control PATI VCO calibration");
         }

         chanmod = channel % 4;
         if (chanmod == 0)
         {
            //Do per channel PATI cal
            vcoch = CalVCO(VCO_Pin, channel);
            if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

            if (vcoch == -1)
            {
               StuffVCO_Dat(VCO_Pin, channel, vco_default);
               retval = FALSE;
               printf("*** Channel %4d Channel PATI VCO calibration failed!!!!!\n", channel);
               for(tmpcnt = channel; tmpcnt < channel + 4; tmpcnt++)
               {
                  DLOG->SetPinFail(tmpcnt);
                  FailBucket(tmpcnt, TRUE);
               }
               DLOG->HaltOnError("Timing Calibration -- Halt On Error in channel PATI VCO calibration - cal failed");
            }
            else
            {
               StuffVCO_Dat(VCO_Pin, channel, vcoch);
               for(tmpcnt = channel; tmpcnt < channel + 4; tmpcnt++)
                  DLOG->DLOGflt.pass(tmpcnt);
            }
            DLOG->HaltOnTest("Timing Calibration -- Halt On Test in channel PATI VCO calibration");
         }
      }  //if PinToCal
   }  //Pin Loop
   printf("\n");

   tr_write_float(BASE_PER, ~0, default_BP, 0);

   return (retval);
}  //EVc_VernCalClass::Execute
