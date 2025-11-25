/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1993. All rights reserved.

	Module: FX1_cf_PEVPDN.cxx

	Created: Niraj Rangwala    02-03-2005

	Purpose: Calibration handlers for PEVPDN register

	Example:

	Performance:

	Bugs:

	Limitations & Side effects:

	Coding and Maintenance Information:

	History:

 ***************************************************************************/
#include "standard_cal.h"

#include <math.h>

/* ***************************************************************************** */

int32 wr_cal_PEVPDN (reg_names /* reg */, int32 pin, tr_float_t value, int32)
{
    struct ev_cal_table_t *ct = ev_scal.GetLevels()->GetVtrmHi(pin);

    return ((int32)((value - ct->cal_data1) * ct->cal_data2));
}

/* ***************************************************************************** */

tr_float_t rd_cal_PEVPDN (reg_names /* reg */, int32 pin, int32 value, int32)
{
    struct ev_cal_table_t *ct = ev_scal.GetLevels()->GetVtrmHi(pin);

    return ((value / ct->cal_data2) + ct->cal_data1 - (reg_info[PEVTRM].half_lsb_mul / ct->cal_data2));
}

/* ***************************************************************************** */

int32 ld_cal_PEVPDN (struct ev_cal_table_t * /* cal_table */, int32 /* pin */, int32 /* range */)
{
    // Nothing to load for PEVPDN, as its psuedo register for FX1 and
    // it uses PEVTRM calibration values.
    return(0);
}

/* ***************************************************************************** */
