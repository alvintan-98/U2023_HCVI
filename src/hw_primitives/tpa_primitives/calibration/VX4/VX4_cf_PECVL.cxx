/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1993. All rights reserved.

	Module: cf_PECVL.cxx

	Created: Will Creek     09-28-93

	Purpose: Calibration handlers for PECVL register

	Example:

	Performance:

	Bugs:

	Limitations & Side effects:

	Coding and Maintenance Information:

	History:
	  03-05-01  vas  Revisions for VX4 (SPR LTXun15824)

 ***************************************************************************/
#include "tr_typedefs.h"
#include "reg_arrays.h"
#include "tester_config.h"
#include "standard_cal.h"
#include "tpa.h"
#include "primitives.h"
#include "reg_exceptions.h"
 
#include <math.h>

/* ***************************************************************************** */

int32 wr_cal_PECVL(reg_names /*reg*/, int32 pin, tr_float_t value, int32 /*range*/)
{
  EV_StandardLevels::evS_LevelCalTypes ctype = ev_conf.GetHiperMode (pin) ? EV_StandardLevels::DIFF_LO : EV_StandardLevels::CVL;

  struct ev_cal_table_t *ct;

  if( ev_conf.GetCachedSWCALMODE() ){
     struct ev_cal_table_m *ct_m;
     ct = ev_scal.GetLevels()->GetLevelsCal(pin, EV_StandardLevels::CVL);
     ct_m = ev_scal.GetLevels()->GetLevelsCalMP(pin, EV_StandardLevels::CVL);
     
     if(ctype == EV_StandardLevels::DIFF_LO){
        struct ev_cal_table_t *ct_diff = ev_scal.GetLevels()->GetLevelsCal(pin, ctype);
        value = ((value - ct_diff->cal_data1)/ ct_diff->cal_data2);
     }
     
     value = (ct_m->cal_A * (value*value)) + (ct_m->cal_B*value) + ct_m->cal_C;
  }else
     ct = ev_scal.GetLevels()->GetLevelsCal(pin, ctype);
     
  return((int32)((value - ct->cal_data1) * ct->cal_data2));
}

/* ***************************************************************************** */

tr_float_t rd_cal_PECVL(reg_names reg, int32 pin, int32 value, int32 /*range*/)
{
   float rslt = 0.0;
   EV_StandardLevels::evS_LevelCalTypes ctype = ev_conf.GetHiperMode (pin) ? EV_StandardLevels::DIFF_LO : EV_StandardLevels::CVL;
   
   struct ev_cal_table_t *ct;
   
   if( ev_conf.GetCachedSWCALMODE() )
      ct = ev_scal.GetLevels()->GetLevelsCal(pin, EV_StandardLevels::CVL);
   else
      ct = ev_scal.GetLevels()->GetLevelsCal(pin, ctype);
   
   rslt = ((value / ct->cal_data2) + ct->cal_data1 - (reg_info[reg].half_lsb_mul / ct->cal_data2));
   
   if( ev_conf.GetCachedSWCALMODE() ){
      struct ev_cal_table_m *ct_m;
      double  sol_A = 0.0, sol_B = 0.0, diffA = 0.0, diffB = 0.0, sroot = 0.0;
      
      ct_m = ev_scal.GetLevels()->GetLevelsCalMP(pin, EV_StandardLevels::CVL);
      
      if( fabs(ct_m->cal_A) < 1.0e-12 )  ct_m->cal_A = 1.0e-12;

      sroot = sqrt( (ct_m->cal_B*ct_m->cal_B) - (4*ct_m->cal_A*(ct_m->cal_C-rslt)) );
      sol_A = (-ct_m->cal_B + sroot) / (2*ct_m->cal_A);
      sol_B = (-ct_m->cal_B - sroot) / (2*ct_m->cal_A);
      
      if(sol_A <= rslt)   diffA = (rslt - sol_A);
      else                diffA = (sol_A - rslt);
      
      if(sol_B <= rslt)   diffB = (rslt - sol_B);
      else                diffB = (sol_B - rslt);
      
      if(diffA <= diffB)  rslt = sol_A;
      else                rslt = sol_B;
      
      if(ctype == EV_StandardLevels::DIFF_LO){
         struct ev_cal_table_t *ct_diff = ev_scal.GetLevels()->GetLevelsCal(pin, ctype);
         rslt = ((rslt * ct_diff->cal_data2) + ct_diff->cal_data1);
      }
   }
   return(rslt);  
}

/* ***************************************************************************** */

int32 ld_cal_PECVL(struct ev_cal_table_t *cal_table, int32 pin, int32 range)
{
  ev_scal.GetLevels()->LoadCell(PECVL, pin, cal_table, range);
  return(0);
}

