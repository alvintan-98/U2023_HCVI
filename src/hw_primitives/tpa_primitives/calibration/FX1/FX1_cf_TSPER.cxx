/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1997. All rights reserved.

	Module: cf_TSPER.cxx

	Created: Michael P. bruno

	Purpose: Calibration handlers for TSPER

	Example:

	Performance:

	Bugs:

	Limitations & Side effects:

	Coding and Maintenance Information:

	History:
        10-25-97 -mpb- Created from cf_TSPERIOD exception.

 ***************************************************************************/

#include <standard_cal.h>

/* ***************************************************************************** */

int32 wr_cal_TSPER (reg_names, int32, tr_float_t value, int32)
{
    /* The PeriodOffset of four base periods should always resolve to a binary value of 256 */
    int32 binary_val = (int32) ((value + (ev_conf.GetPeriodLSB () / 2)) * ev_conf.GetPeriodMulti ()) - 256;
    return binary_val;
}

/* ***************************************************************************** */

tr_float_t rd_cal_TSPER (reg_names, int32, int32 value, int32)
{
    /* The PeriodOffset of four base periods should always resolve to a binary value of 256 */
    return (((tr_float_t) (value + 256)) / ev_conf.GetPeriodMulti ());
}

/* ***************************************************************************** */

int32 ld_cal_TSPER (struct ev_cal_table_t * cal_table, int32 pin, int32 range)
{
    ev_scal.GetTiming () -> LoadCell (TSPER, pin, (int)(cal_table -> cal_data1), range);
    return (0);
}

/* ***************************************************************************** */

int32 wr_cal__TSPER4 (reg_names, int32 pin, tr_float_t value, int32)
{
    return wr_cal_TSPER (TSPER, pin, value, 0);
}

/* ***************************************************************************** */

tr_float_t rd_cal__TSPER4 (reg_names, int32 pin, int32 value, int32)
{
    return rd_cal_TSPER (TSPER, pin, value, 0);
}

/* ***************************************************************************** */

int32 ld_cal__TSPER4 (struct ev_cal_table_t *, int32, int32)
{
    return (0);
}

/* ***************************************************************************** */

int32 wr_cal__TSPER16 (reg_names, int32 pin, tr_float_t value, int32)
{
    return wr_cal_TSPER (TSPER, pin, value, 0);
}

/* ***************************************************************************** */

tr_float_t rd_cal__TSPER16 (reg_names, int32 pin, int32 value, int32)
{
    return rd_cal_TSPER (TSPER, pin, value, 0);
}

/* ***************************************************************************** */

int32 ld_cal__TSPER16 (struct ev_cal_table_t *, int32, int32)
{
    return (0);
}

/* ***************************************************************************** */
