/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1993. All rights reserved.

	Module: cf_PEISNK.cxx

	Created: Will Creek     09-28-93

	Purpose: Calibration handlers for PEISNK register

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

int32 wr_cal_PEISNK(reg_names /*reg*/, int32 pin, tr_float_t value, int32 /*range*/)
{
  struct ev_cal_table_t *ct;

#if defined(VX4)
  int32 lr = ev_conf.GetLoadRange (pin);
  if ((lr == 0) && (value >= -25e-6))
    return 0;
  ct = (lr) ? ev_scal.GetLevels()->GetIohHi (pin) : ev_scal.GetLevels()->GetIohLo (pin);
#else
  ct = (ev_conf.GetLoadRange (pin)) ? ev_scal.GetLevels()->GetIohHi (pin) : ev_scal.GetLevels()->GetIohLo (pin);
#endif
  
  if( ev_conf.GetCachedSWCALMODE() ){
     struct ev_cal_table_m *ct_m;
     ct_m = (lr) ? ev_scal.GetLevels()->GetIohHiMP (pin) : ev_scal.GetLevels()->GetIohLoMP (pin);
     
     value = (ct_m->cal_A * (value*value)) + (ct_m->cal_B*value) + ct_m->cal_C;
  }
  
  int32 int_data = (int32)((value - ct->cal_data1) * ct->cal_data2);

  if (int_data < 0)
    int_data = 0;
  
  return (int_data);
}

/* ***************************************************************************** */

tr_float_t rd_cal_PEISNK(reg_names reg, int32 pin, int32 value, int32 /*range*/)
{
  struct ev_cal_table_t *ct;
  float rslt = 0.0;

#if defined(VX4)
  if (value == 0)
    return 0.0;
#endif
  ct = (ev_conf.GetLoadRange (pin)) ? ev_scal.GetLevels()->GetIohHi (pin) : ev_scal.GetLevels()->GetIohLo (pin);

  rslt = ((value / ct->cal_data2) + ct->cal_data1 - (reg_info[reg].half_lsb_mul / ct->cal_data2));

  if( ev_conf.GetCachedSWCALMODE() ){
      struct ev_cal_table_m *ct_m;
      double  sol_A = 0.0, sol_B = 0.0, diffA = 0.0, diffB = 0.0, sroot = 0.0;
      
      ct_m = (ev_conf.GetLoadRange (pin)) ? ev_scal.GetLevels()->GetIohHiMP (pin) : ev_scal.GetLevels()->GetIohLoMP (pin);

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

int32 ld_cal_PEISNK(struct ev_cal_table_t *cal_table, int32 pin, int32 range)
{
  ev_scal.GetLevels()->LoadCell(PEISNK, pin, cal_table, range);
  return(0);
}
