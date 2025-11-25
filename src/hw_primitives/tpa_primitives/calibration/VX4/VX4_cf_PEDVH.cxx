/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1993. All rights reserved.

	Module: cf_PEDVH.cxx

	Created: Will Creek     09-28-93

	Purpose: Calibration handlers for PEDVH register

	Example:

	Performance:

	Bugs:

	Limitations & Side effects:

	Coding and Maintenance Information:

	History:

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


int32 wr_cal_PEDVH(reg_names reg, int32 pin, tr_float_t value, int32 /*range*/)
{
  struct ev_cal_table_t *ct;
  ct = ev_scal.GetLevels()->GetVihHi(pin);
  
  if( ev_conf.GetCachedSWCALMODE() ){
     struct ev_cal_table_m *ct_m;  
     ct_m = ev_scal.GetLevels()->GetVihHiMP(pin);
     
     value = (ct_m->cal_A * (value*value)) + (ct_m->cal_B*value) + ct_m->cal_C;
  }

  if (ev_conf.GetDriverRange(pin)) { //LV mode
     struct ev_cal_table_t *ct_lvh;
     struct ev_cal_table_t *ct_dvl;
     struct ev_cal_table_t *ct_lvsh;
     ct_dvl  = ev_scal.GetLevels()->GetVilHi(pin); 
     ct_lvh  = ev_scal.GetLevels()->GetLVH(pin); 
     ct_lvsh = ev_scal.GetLevels()->GetLVSH(pin); 
//calculate PESWNG value
     float swng_val = value - ( (ev_conf.GetCachedPEDVL(pin) / ct_dvl->cal_data2) + ct_dvl->cal_data1 - (reg_info[reg].half_lsb_mul / ct_dvl->cal_data2));//apply cal to int value of DVL
//write PESWNG value
     int tmp_range = 0;  // need to call evWrite with a range value inorder to get to the cal exception for PESWNG
     evWrite(PESWNG, (const evTestCh)pin, swng_val, tmp_range);
//calculate DVH value
     value = value - ct_lvh->cal_data1 - (ev_conf.GetCachedPESWNG(pin) * ct_lvsh->cal_data1);
  }

     return( (int32)((value - ct->cal_data1) * ct->cal_data2) );
}

/* ***************************************************************************** */

tr_float_t rd_cal_PEDVH(reg_names reg, int32 pin, int32 value, int32 /*range*/)
{
  float rslt = 0.0;
  struct ev_cal_table_t *ct;
  ct = ev_scal.GetLevels()->GetVihHi(pin);

  if (ev_conf.GetDriverRange(pin)) { 
     struct ev_cal_table_t *ct_lvh;
     struct ev_cal_table_t *ct_lvsh;
     ct_lvh = ev_scal.GetLevels()->GetLVH(pin); 
     ct_lvsh = ev_scal.GetLevels()->GetLVSH(pin); 
     int32 swng_val = tr_read(PESWNG, pin);
     
     rslt = ( ((value / ct->cal_data2) + ct->cal_data1) + ct_lvh->cal_data1 + (swng_val * ct_lvsh->cal_data1) - (reg_info[reg].half_lsb_mul / ct->cal_data2) );
  }
  else
     rslt = ((value / ct->cal_data2) + ct->cal_data1 - (reg_info[reg].half_lsb_mul / ct->cal_data2));

  if( ev_conf.GetCachedSWCALMODE() ){
      struct ev_cal_table_m *ct_m;
      double  sol_A = 0.0, sol_B = 0.0, diffA = 0.0, diffB = 0.0, sroot = 0.0;
      
      ct_m = ev_scal.GetLevels()->GetVihHiMP(pin);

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
  }
  return(rslt);
}

/* ***************************************************************************** */

int32 ld_cal_PEDVH(struct ev_cal_table_t *cal_table, int32 pin, int32 range)
{
  ev_scal.GetLevels()->LoadCell(PEDVH, pin, cal_table, range);
  return(0);
}
