/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1993. All rights reserved.

	Module: cf_PECVH.cxx

	Created: Will Creek     09-28-93

	Purpose: Calibration handlers for PECVH register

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

#if 0 || 0
extern int evC_get_HVDP_type(int pin);
#endif

/* ***************************************************************************** */

int32 wr_cal_PECVH(reg_names /*reg*/, int32 pin, tr_float_t value, int32 /*range*/)
{
// The division by 2 will be taken into account by the gain calfactor 
//   if (evC_get_HVDP_type(pin) == HVDP_50V_TYPE) //For HVDP 50V pins value must be cut in half
//     value = value / 2;
  

#if 0 || 0
  EV_StandardLevels::evS_LevelCalTypes ctype = (ev_conf.GetHiperMode (pin) || (evC_get_HVDP_type(pin) == HVDP_50V_TYPE)) ? EV_StandardLevels::DIFF_HI : EV_StandardLevels::CVH;
#elif defined (VX4) || defined (VX6)

  EV_StandardLevels::evS_LevelCalTypes ctype = ev_conf.GetHiperMode (pin) ? EV_StandardLevels::DIFF_HI : EV_StandardLevels::CVH;
#endif
  struct ev_cal_table_t *ct = ev_scal.GetLevels()->GetLevelsCal(pin, ctype);

  return((int32)((value - ct->cal_data1) * ct->cal_data2));

}

/* ***************************************************************************** */

tr_float_t rd_cal_PECVH(reg_names reg, int32 pin, int32 value, int32 /*range*/)
{
#if 0 || 0
  EV_StandardLevels::evS_LevelCalTypes ctype = (ev_conf.GetHiperMode (pin) || (evC_get_HVDP_type(pin) == HVDP_50V_TYPE)) ? EV_StandardLevels::DIFF_HI : EV_StandardLevels::CVH;
#elif defined (VX4) || defined (VX6)

  EV_StandardLevels::evS_LevelCalTypes ctype = ev_conf.GetHiperMode (pin) ? EV_StandardLevels::DIFF_HI : EV_StandardLevels::CVH;
#endif
  struct ev_cal_table_t *ct = ev_scal.GetLevels()->GetLevelsCal(pin, ctype);

  return((value / ct->cal_data2) + ct->cal_data1 - (reg_info[reg].half_lsb_mul / ct->cal_data2));
}

/* ***************************************************************************** */

int32 ld_cal_PECVH(struct ev_cal_table_t *cal_table, int32 pin, int32 range)
{
  ev_scal.GetLevels()->LoadCell(PECVH, pin, cal_table, range);
  return(0);
}
