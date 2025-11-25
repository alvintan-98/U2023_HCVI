/***************************************************************************
	Copyright (C) Trillium A Division of LTX 2005. All rights reserved.

	Module: FX1_cf_TSPERIOD.cxx

	Created: Rajshri Kumar

	Purpose: Calibration handlers for TSPERIOD, based on cf_TSPERIOD.cxx

	Example:

	Performance:

	Bugs:

	Limitations & Side effects:

	Coding and Maintenance Information:

	History:

 ***************************************************************************/
#include <standard_cal.h>

/* ***************************************************************************** */

int32 wr_cal_TSPERIOD (reg_names, int32 /*pin*/, tr_float_t value, int32 /*timeset*/)
{

		/* The PeriodOffset of four base periods should always resolve to a binary value of 256 */
    int32 binary_val = ((int32) ((value + (ev_conf.GetPeriodLSB () / 2)) * ev_conf.GetPeriodMulti ())) - 256;

    if (binary_val < 0)
	binary_val = 0;
    return binary_val;
}

/* ***************************************************************************** */

tr_float_t rd_cal_TSPERIOD (reg_names, int32 /*pin*/, int32 value, int32 /*timeset*/)
{
    return (((tr_float_t) (value + 256)) / ev_conf.GetPeriodMulti());
}

/* ***************************************************************************** */

int32 ld_cal_TSPERIOD (struct ev_cal_table_t *, int32 , int32 )

{
    return (0);
}
