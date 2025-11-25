/***************************************************************************
	Copyright (C) LTX 1997. All rights reserved.

	Module: cf_PTS_PER.cxx

	Created: Henk Zantman

	Purpose: Handler for changing a floating point base period in the
                 to the number of 0.1Hz ticks.

	Example:

	Performance:

	Bugs:

	Limitations & Side effects:

	Coding and Maintenance Information:

	History:
        4-22-99  -hfz-   Created.

 ***************************************************************************/
#include <standard_cal.h>

/* ***************************************************************************** */

int32 wr_cal_PTS_PER (reg_names,  int32 /*pin*/, tr_float_t base_per, int32 /*eventnum*/)
{
    float64 Freq = (float64) (1.0 / (base_per * PTS_TO_TGEN_CONVERSION_FACTOR));
    /*
     * For DNT:
     * Returns the number of ticks away from 250MHz in 100mHz ticks.   
     * In normal working condition, the base period can vary from 250MHz down to           
     * 218.75MHz. We provide the ability to exceed this limit for diagnostic purposes.
     */
    int32 steps = (int32) ((PTS_CLOCK_DEFAULT - Freq) * BASE_PERIOD_STEP_RATIO);
    return steps;
}

/* ***************************************************************************** */

tr_float_t rd_cal_PTS_PER (reg_names, int32 /*pin*/, int32 steps, int32 /*eventnum*/)
{
    float64 Freq = (float64) (PTS_CLOCK_DEFAULT - (float64 (steps) / BASE_PERIOD_STEP_RATIO));           
    float64 base_per = (float64) (1.0 / (Freq * PTS_TO_TGEN_CONVERSION_FACTOR));
    return base_per;
}

/* ***************************************************************************** */

int32 ld_cal_PTS_PER (struct ev_cal_table_t * , int32 , int32 )
{
   return (0);
}
