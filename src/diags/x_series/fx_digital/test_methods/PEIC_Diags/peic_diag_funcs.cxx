////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2004 by LTX,                 //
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
// Module:  peic_diag_funcs.cxx
//
// Purpose: support for PeicDiagsTM
//
// History:
//          2006/10/19 -mpb-   SPR 110708 - Add path resistance repetability test.
//
////////////////////////////////////////////////////////////////////////////////////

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
#include "stdint.h"
#include "climits"
#include "DCVDatalog.h"
#include "DcvTypedefs.h"
#include "stdarg.h"
#include "string"
using namespace DCV;


void ProcessRepeatInfo(double *values, int num_vals,
                              double *min_val, double *max_val,
                              double *slope_val, double *stddev_val,
                              double *ave_val)
{
   double *valptr(0), tmp_min(0.0), tmp_max(0.0);  //, totval = 0;
   double tmpval(0.0), first_val(0.0), last_val(0.0);
   double sum = 0.0;
   double sumsquare = 0.0;
   int32 valcnt;

   valptr = values;
   for (valcnt = 0; valcnt < num_vals; valcnt++)
   {
      tmpval = *valptr;
      sum += tmpval;
      sumsquare += (tmpval * tmpval);

      if (valcnt == 0)
      {
         tmp_min = tmp_max = *valptr;
         first_val = fabs(*valptr);
      }
      else
      {
         if (tmp_max < *valptr)
            tmp_max = *valptr;
         if (tmp_min > *valptr)
            tmp_min = *valptr;
         if (valcnt == (num_vals - 1))
            last_val = fabs(*valptr);
      }
      valptr ++;
   }

   *min_val = tmp_min;
   *max_val = tmp_max;
   //Compute slope
   *slope_val = last_val - first_val;

   //Compute standard deviation
   *stddev_val = sqrt(((num_vals * sumsquare) - (sum * sum)) / (num_vals * (num_vals - 1)));

   //Compute average
   *ave_val = sum / num_vals;
}  //ProcessRepeatInfo

#if 0
void BreakPoint_Levels(boolean TestRslt, const char *brk_str) {
   if (!(  ((int) EV_CURTP->GetBreakFilter () == 2 ) ||                           // Trigger
           (((int) EV_CURTP->GetBreakFilter () == 1 ) && (!TestRslt)) )) return;  // Fail
   EV_BreakPoint(brk_str);
}



int32 getTestID_Off(dcv_BoardType brdType)
{
   switch (brdType)
   {
      case Pec_FX:  return(0);
      case Pec_HV:  return(10000);
      case Pec_HS:  return(20000);
      case Pec_HD:  return(30000);
   }
}
#endif
