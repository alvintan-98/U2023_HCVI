/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1993. All rights reserved.

	Module: cf_PPMU.cxx

	Created: Mark Deome

	Purpose: Calibration handlers for PECHF PPMU registers

	Example:

	Performance:

	Bugs:

	Limitations & Side effects:

	Coding and Maintenance Information:

	History:
	  02-19-01  vas  Added temporary code for PPMU on PECVX
          05-16-02  jw   Added PPRNG for PPmuMeaRange (SPR LTXun21491)
   
 ***************************************************************************/
#include <tr_typedefs.h>
#include <reg_arrays.h>
#include <tester_config.h>
#include <standard_cal.h>
#include <tpa.h>
#include <primitives.h>
#include <reg_exceptions.h>
#if 0
#include <DNT_reg_ranges.hxx>
#elif defined(VX500)
#include <VX500_reg_ranges.hxx>
#elif defined(VX4)
#include <VX4_reg_ranges.hxx>
#elif defined(VX6)
#include <VX6_reg_ranges.hxx>
#endif

#include <math.h>

#if 0 || defined (VX6)

static tr_float_t evPPmuForceVals[PINS_PER_TPA];
#endif

/* ***************************************************************************** */

int32 wr_cal_PEPMEAS(reg_names, int32 pin, tr_float_t value, int32)
{
    return ev_conf.CalcPPmuRangeBits (pin, value);
}

/* ***************************************************************************** */

tr_float_t rd_cal_PEPMEAS(reg_names, int32 pin, int32 value, int32)
{
    return ev_conf.CalcPPmuRange (pin, value);
}

/* ***************************************************************************** */

int32 ld_cal_PEPMEAS(struct ev_cal_table_t *, int32 , int32 )
{
  return(0);
}
/* ***************************************************************************** */

int32 wr_cal_PEPMEM(reg_names /*reg*/, int32 pin, tr_float_t value, int32 /*range*/)
{
#if 0 || 0
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetPPmuCal (pin, evR_PEADC_enum (ev_conf.GetPPmuMeasRange (pin)));
#elif defined (VX4) || defined (VX6)

  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetPPmuCal (pin, evR_PEPMEM_enum (ev_conf.GetPPmuMeasRange (pin)));
#endif

  return((int32)((value - ct->cal_data1) * ct->cal_data2));

}

/* ***************************************************************************** */

tr_float_t rd_cal_PEPMEM(reg_names reg, int32 pin, int32 value, int32 /*range*/)
{
#if 0 || 0
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetPPmuCal (pin, evR_PEADC_enum (ev_conf.GetPPmuMeasRange (pin)));
  return((value / ct->cal_data2) + ct->cal_data1 - (reg_info[reg].half_lsb_mul / ct->cal_data2));
#elif defined (VX4) || defined (VX6)

  evR_PEPMEM_enum meas_range = (evR_PEPMEM_enum) ev_conf.GetPPmuMeasRange (pin);
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetPPmuCal (pin, meas_range);
  if (meas_range >= EV_PE_R640nA) {
    tr_float_t add = ev_scal.GetLevels()->GetPPmuCommonMode (pin, meas_range) * evPPmuForceVals[pin];
    if ((add < (-(EV_PE_R2mA_H * 2))) || (add > (EV_PE_R2mA_H * 2)))
	add = 0;
    return((value / ct->cal_data2) + ct->cal_data1 + add - (reg_info[reg].half_lsb_mul / ct->cal_data2));
  }
  else
    return((value / ct->cal_data2) + ct->cal_data1 - (reg_info[reg].half_lsb_mul / ct->cal_data2));
#endif

}

/* ***************************************************************************** */

int32 ld_cal_PEPMEM(struct ev_cal_table_t *, int32 , int32 )
{
  return(0);
}
/* ***************************************************************************** */

int32 wr_cal_PEPPMU(reg_names /*reg*/, int32 pin, tr_float_t value, int32 /*range*/)
{
#if 0 || 0
   struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetPPmuCal (pin);
#else
    evR_PEPPMU_enum force_range = (evR_PEPPMU_enum) ev_conf.GetPPmuFrcRange (pin);
    struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetPPmuForce (pin, force_range);
    
    if ((pin >= 0) && (pin < PINS_PER_TPA))    evPPmuForceVals[pin] = value;
#endif
    
    return((int32)((value - ct->cal_data1) * ct->cal_data2));
}

/* ***************************************************************************** */

tr_float_t rd_cal_PEPPMU(reg_names reg, int32 pin, int32 value, int32 /*range*/)
{
#if 0 || 0
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetPPmuCal (pin);
#else
  evR_PEPPMU_enum force_range = (evR_PEPPMU_enum) ev_conf.GetPPmuFrcRange (pin);
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetPPmuForce (pin, force_range);
#endif
  return((value / ct->cal_data2) + ct->cal_data1 - (reg_info[reg].half_lsb_mul / ct->cal_data2));
}

/* ***************************************************************************** */

int32 ld_cal_PEPPMU(struct ev_cal_table_t */*cal_table*/, int32 /*pin*/, int32 /*range*/)
{
  return(0);
}

/* ***************************************************************************** */
/* ***************************************************************************** */

#if 0 || defined (VX6)


/* ***************************************************************************** */

int32 wr_cal_PEPPCH(reg_names , int32 pin, tr_float_t value, int32 )
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetPpch(pin);

  return(int32)((value - ct->cal_data1) * ct->cal_data2);
}

/* ***************************************************************************** */

tr_float_t rd_cal_PEPPCH(reg_names reg, int32 pin, int32 value, int32 )
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetPpch(pin);

  return((value / ct->cal_data2) + ct->cal_data1 - (reg_info[reg].half_lsb_mul / ct->cal_data2));
}

/* ***************************************************************************** */

int32 ld_cal_PEPPCH(struct ev_cal_table_t *cal_table, int32 pin, int32 range)
{
   ev_scal.GetLevels()->LoadCell(PEPPCH, pin, cal_table, range);
   return(0);
}


/* ***************************************************************************** */

int32 wr_cal_PEPPCL(reg_names , int32 pin, tr_float_t value, int32 )
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetPpcl(pin);

  return((int32)((value - ct->cal_data1) * ct->cal_data2));
}

/* ***************************************************************************** */

tr_float_t rd_cal_PEPPCL(reg_names reg, int32 pin, int32 value, int32 )
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetPpcl(pin);

  return((value / ct->cal_data2) + ct->cal_data1 - (reg_info[reg].half_lsb_mul / ct->cal_data2));
}

/* ***************************************************************************** */

int32 ld_cal_PEPPCL(struct ev_cal_table_t *cal_table, int32 pin, int32 range)
{
  ev_scal.GetLevels()->LoadCell(PEPPCL, pin, cal_table, range);
  return(0);
}


/* ***************************************************************************** */

int32 wr_cal_PPRNG(reg_names, int32 pin, tr_float_t value, int32)
{
    return ev_conf.CalcPPmuRangeBits (pin, value);
}

/* ***************************************************************************** */

tr_float_t rd_cal_PPRNG(reg_names, int32 pin, int32 value, int32)
{
    return ev_conf.CalcPPmuRange (pin, value);
}

/* ***************************************************************************** */

int32 ld_cal_PPRNG(struct ev_cal_table_t *, int32 , int32 )
{
  return(0);
}
/* ***************************************************************************** */




#endif /* VX4 */
