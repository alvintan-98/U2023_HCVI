/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1993. All rights reserved.

	Module: cf_PEVREF.cxx

	Created: Will Creek     09-28-93

	Purpose: Calibration handlers for PEVREF register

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

extern int32 wr_cal_PESSVTT(reg_names reg, int32 pin, tr_float_t value, int32 range);
extern tr_float_t rd_cal_PESSVTT(reg_names reg, int32 pin, int32 value, int32 range);
/* ***************************************************************************** */

int32 wr_cal_PEVREF(reg_names /*reg*/, int32 pin, tr_float_t value, int32 /*range*/)
{
  struct ev_cal_table_t *ct;
  ct = ev_scal.GetLevels()->GetVrefHi(pin);

   if( ev_conf.GetCachedSWCALMODE() ){
      struct ev_cal_table_m *ct_m;  
      ct_m = ev_scal.GetLevels()->GetVrefHiMP(pin);
      
      value = (ct_m->cal_A * (value*value)) + (ct_m->cal_B*value) + ct_m->cal_C;
   }
  return((int32)((value - ct->cal_data1) * ct->cal_data2));
}

/* ***************************************************************************** */

tr_float_t rd_cal_PEVREF(reg_names reg, int32 pin, int32 value, int32 /*range*/)
{
  float rslt = 0.0;
  struct ev_cal_table_t *ct;

  ct = ev_scal.GetLevels()->GetVrefHi(pin);
  rslt = ((value / ct->cal_data2) + ct->cal_data1 - (reg_info[reg].half_lsb_mul / ct->cal_data2));

  if( ev_conf.GetCachedSWCALMODE() ){
      struct ev_cal_table_m *ct_m;
      double  sol_A = 0.0, sol_B = 0.0, diffA = 0.0, diffB = 0.0, sroot = 0.0;
      
      ct_m = ev_scal.GetLevels()->GetVrefHiMP(pin);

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

int32 ld_cal_PEVREF(struct ev_cal_table_t *cal_table, int32 pin, int32 range)
{
  ev_scal.GetLevels()->LoadCell(PEVREF, pin, cal_table, range);
  return(0);
}


/* *************** FOR JPEC & CPEC **************************************************** */

#if defined(VX4) || defined(VX6)
int32 wr_cal_PEVTRM(reg_names , int32 pin, tr_float_t value, int32 range)
{

  struct ev_cal_table_t *ct;

  if((pin >= 0) && (pin < EV_NUM_LOGIC_PINS)){
     ct = ev_scal.GetLevels()->GetVrefHi(pin);

     if(ev_conf.GetDriverRange(pin)){
        struct ev_cal_table_t *ct_lvv;
        struct ev_cal_table_t *ct_lvsv;
        ct_lvv = ev_scal.GetLevels()->GetLVV(pin); 
        ct_lvsv = ev_scal.GetLevels()->GetLVSV(pin); 

        value = value - ct_lvv->cal_data1 - (ev_conf.GetCachedPESWNG(pin) * ct_lvsv->cal_data1);
     }

     if( ev_conf.GetCachedSWCALMODE() ){
        struct ev_cal_table_m *ct_m;
        ct_m = ev_scal.GetLevels()->GetVrefHiMP(pin);
      
        value = (ct_m->cal_A * (value*value)) + (ct_m->cal_B*value) + ct_m->cal_C;
     }     
      return((int32)((value - ct->cal_data1) * ct->cal_data2));
  }
  else{
      if((pin >= ev_FIRST_EXT_SS_CLOCK) && (pin <= ev_LAST_EXT_SS_CLOCK))
	  return (wr_cal_PESSVTT(PESSVTT, (((pin - SSCP0) & 0x3F) * 16), value, range));
      else 
	  return 0;
  }
}

/* *************** FOR JPEC & CPEC **************************************************** */

tr_float_t rd_cal_PEVTRM(reg_names reg, int32 pin, int32 value, int32 range)
{
  struct ev_cal_table_t *ct;
  float rslt = 0.0;

  ct = ev_scal.GetLevels()->GetVrefHi(pin);

  if((pin >= 0) && (pin < EV_NUM_LOGIC_PINS)){
     if (ev_conf.GetDriverRange(pin)) { 
	struct ev_cal_table_t *ct_lvv;
	struct ev_cal_table_t *ct_lvsv;
	ct_lvv = ev_scal.GetLevels()->GetLVV(pin); 
	ct_lvsv = ev_scal.GetLevels()->GetLVSV(pin); 
	int32 swng_val = tr_read(PESWNG, pin);
     
	rslt =( ((value / ct->cal_data2) + ct->cal_data1) + ct_lvv->cal_data1 + (swng_val * ct_lvsv->cal_data1) - (reg_info[reg].half_lsb_mul / ct->cal_data2) );
     }
     else
	rslt =((value / ct->cal_data2) + ct->cal_data1 - (reg_info[reg].half_lsb_mul / ct->cal_data2));

     if( ev_conf.GetCachedSWCALMODE() ){
        struct ev_cal_table_m *ct_m;
        double  sol_A = 0.0, sol_B = 0.0, diffA = 0.0, diffB = 0.0, sroot = 0.0;
        
        ct_m = ev_scal.GetLevels()->GetVrefHiMP(pin);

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
  else{
     if((pin >= ev_FIRST_EXT_SS_CLOCK) && (pin <= ev_LAST_EXT_SS_CLOCK))
        return (rd_cal_PESSVTT(PESSVTT, (((pin - SSCP0) & 0x3F) * 16), value, range));
     else 
        return 0;
  }
}

/* *************** FOR JPEC & CPEC **************************************************** */

int32 ld_cal_PEVTRM(struct ev_cal_table_t *cal_table, int32 pin, int32 range)
{
  ev_scal.GetLevels()->LoadCell(PEVREF, pin, cal_table, range);
  return(0);
}

#endif


