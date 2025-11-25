/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1997. All rights reserved.

	Module: VX6_cf_TSPER.cxx

	Created: Rajshri Kumar

	Purpose: Calibration handlers for TSPER, based on cf_TSPER

	Example:

	Performance:

	Bugs:

	Limitations & Side effects:

	Coding and Maintenance Information:

	History:

 ***************************************************************************/

#include <tr_typedefs.h>
#include <reg_arrays.h>
#include <tester_config.h>
#include <standard_cal.h>
#include <tpa.h>
#include <primitives.h>
#include <reg_exceptions.h>
#include <tpa_context.h>
#include <ev_bft.h>

/* ***************************************************************************** */

int32 wr_cal_TSPER (reg_names, int32 , tr_float_t value, int32)
{
   int32 binary_val = (int32) (((value - ev_conf.GetPeriodOffset ()) + (ev_conf.GetPeriodLSB () / 2)) * ev_conf.GetPeriodMulti ());
   return binary_val;
}

/* ***************************************************************************** */

int32 wr_cal__TSPER (reg_names, int32 , tr_float_t value, int32)
{
   int32 binary_val = (int32) (((value - ev_conf.GetPeriodOffset ()) + (ev_conf.GetPeriodLSB () / 2)) * ev_conf.GetPeriodMulti ());

   return binary_val;
}

/* ***************************************************************************** */

tr_float_t rd_cal__TSPER (reg_names, int32 , int32 value, int32)
{
   return (((tr_float_t) value / ev_conf.GetPeriodMulti ()) + ev_conf.GetPeriodOffset ());
}


/* ***************************************************************************** */

tr_float_t rd_cal_TSPER (reg_names, int32 , int32 value, int32)
{
   return (((tr_float_t) value / ev_conf.GetPeriodMulti ()) + ev_conf.GetPeriodOffset ());
}

/* ***************************************************************************** */

int32 ld_cal_TSPER (struct ev_cal_table_t * cal_table, int32 pin, int32 range)
{
   ev_scal.GetTiming () -> LoadCell (TSPER, pin, (int)(cal_table -> cal_data1), range);
   return (0);
}

/* ***************************************************************************** */
#if defined (VX6)

int32 ld_cal__TSPER (struct ev_cal_table_t *, int32 , int32 )
{
   return (0);
}

int32 wr_cal__TSPERAB (reg_names, int32 pin, tr_float_t value, int32)
{
    return wr_cal_TSPER (TSPER, pin, value, 0);
}

tr_float_t rd_cal__TSPERAB (reg_names, int32 pin, int32 value, int32)
{
    return rd_cal_TSPER (TSPER, pin, value, 0);
}

int32 ld_cal__TSPERAB (struct ev_cal_table_t *, int32, int32)
{
   return (0);
}

int32 wr_cal__TSPERAC (reg_names, int32 pin, tr_float_t value, int32)
{
    return wr_cal_TSPER (TSPER, pin, value, 0);
}

tr_float_t rd_cal__TSPERAC (reg_names, int32 pin, int32 value, int32)
{
    return rd_cal_TSPER (TSPER, pin, value, 0);
}

int32 ld_cal__TSPERAC (struct ev_cal_table_t *, int32, int32)
{
   return (0);
}

int32 wr_cal__TSPER4 (reg_names, int32 pin, tr_float_t value, int32)
{
    return wr_cal_TSPER (TSPER, pin, value, 0);
}

tr_float_t rd_cal__TSPER4 (reg_names, int32 pin, int32 value, int32)
{
    return rd_cal_TSPER (TSPER, pin, value, 0);
}

int32 ld_cal__TSPER4 (struct ev_cal_table_t *, int32, int32)
{
   return (0);
}

int32 wr_cal__TSPER16 (reg_names, int32 pin, tr_float_t value, int32)
{
    return wr_cal_TSPER (TSPER, pin, value, 0);
}

tr_float_t rd_cal__TSPER16 (reg_names, int32 pin, int32 value, int32)
{
    return rd_cal_TSPER (TSPER, pin, value, 0);
}

int32 ld_cal__TSPER16 (struct ev_cal_table_t *, int32, int32)
{
   return (0);
}

#endif			/* #if 0 || defined (VX6_TEMPNT) */


