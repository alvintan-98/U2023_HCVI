
//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2016 by Xcerra, Milpitas, California.                         //
//                                                                                  //
//    Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                                                                                  //
//    LTX-Credence reserves all rights, title and interest with respect to copying, //
//    modification or the distribution of such software programs and associated     //
//    documentation.                                                                //
//                                                                                  //
//////////////////////////////////////////////////////////////////////////////////////
//
// Module: PecFxVco.cxx
// Description: Implementation of PEC VCO adjustment function.
//
//////////////////////////////////////////////////////////////////////////////////////

#include "diagCriteria.hxx"
#include "tm_globals.hxx"
#include "include/etic/EVe_TestPins.hxx"
#include "include/etic/EVe_VoltagePs.hxx"
#include "include/etic/EVe_WriteFloat.hxx"
#include "include/gpib.hxx"
#include "include/etic/EVe_VXControl.hxx"
#include "include/hp34401a.hxx"
#include "include/etic/EVe_WriteInt.hxx"
#include "include/etic/EVe_VoltageAdc.hxx"
#include "include/etic/EVe_VoltageCalibrator.hxx"
#include "include/etic/EVe_VoltagePmu.hxx"
#include "include/hp3458a.hxx"
#include "include/etic/BaseEtic.hxx"
#include "include/etic/EVe_TestPinType.hxx"
#include "PecFxVco.hxx"

namespace 
{
    int32 vco_sel = 0xC0000000;
    int32 vco_wp  = 0x10000;
    double default_BP = 625e-12;  //Default base period
    double max_BP     = 638e-12;  //Minimum base period
    char tb_DlogStr [1024];

    using namespace DCV;

int Find_VCO_SweetSpot(int32 nomBP, int32 maxBP)
{
   int retval = -1;
   int first_Match = -1/*, last_Match = -1*/;
   int cnt, tmp_Nom, tmp_Max;
//   int32 intersection = 0;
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


int32 GetVCO_Info(int32 vcotype, int32 inchan)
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
   DiagCriteriaInt log;

   reg_names vcoreg = (vcotype == VCO_Pin) ? VXAMSU : _VXAMSU16;
   tr_write_int(vcoreg, ~inchan, vco_sel, 0);

   do
   {
      wdat = vco_wp | cnt;
      tr_write_int(vcoreg, ~inchan, wdat, 0);
      EVt_delay(100e-6, NULL, __FILE__, __LINE__);  //SPR 125884 - Add delay to ensure stability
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

  // if ((EV_CURTP->GetDlogFilter() == EV_FILTER_ON) || !goodval)
   {

      if (goodval)
    	  sprintf(tb_DlogStr,"    ");
      else
    	  sprintf(tb_DlogStr,"-F- ");
      log.dlog_printf(tb_DlogStr);

      sprintf(tb_DlogStr,"Channel %4d  -- ", inchan);
      log.dlog_printf(tb_DlogStr);
      int32 baseper = tr_read_int(TPA_0, BASE_PER, ~0, 0);
      if (baseper == 0)
    	  sprintf(tb_DlogStr,"DEFLT  ");
      else
    	 sprintf(tb_DlogStr,"OTHER  ");
      log.dlog_printf(tb_DlogStr);

      for (cnt = 0; cnt < 32; cnt++)
      {
    	  sprintf(tb_DlogStr,"%d", vals[cnt]);
    	  log.dlog_printf(tb_DlogStr);
      }
	  sprintf(tb_DlogStr," (BASE_PER = %d)\n", baseper);
	  log.dlog_printf(tb_DlogStr);
    }

   if (goodval)
      return(retval);

   return(-1);
}  //GetVCO_Info

};

int32 CalVCO(int32 vcotype, int32 inchan)
{
    DiagCriteriaInt log;
    int32 vco_base = 0, vco_max = 0;
    int32 wrval, sweety;
    const char *vname = (vcotype == VCO_Pin) ? "Channel" : "Control";
    reg_names vcoreg = (vcotype == VCO_Pin) ? VXAMVCO4 : VXAMVCO16;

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
    sweety = Find_VCO_SweetSpot(vco_base, vco_max);

    sprintf(tb_DlogStr,"Channel %4d %s VC0 final value = %d\n", inchan, EV_NS(vname), sweety);
    log.dlog_printf(tb_DlogStr);
    wrval = vco_sel | vco_wp;

    if (sweety == -1)
	wrval |= 0xA;
    else
	wrval |= sweety;

    tr_write_int(vcoreg, ~inchan, wrval, 0);

    if (vcotype == VCO_Pin)
	tr_write_int(VXAMSU, ~inchan, wrval, 0);
    else
	tr_write_int(_VXAMSU16, ~inchan, wrval, 0);

    return(sweety);
}  //CalVCO
