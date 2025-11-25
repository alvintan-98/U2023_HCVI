
/* *****************************************************************************
    Copyright (C) LTX 1989.  All rights reserved.      

    File: cal_tables.cxx

    Created:  Mark Deome,  Date 6/6/90

    Purpose: House all calibration functions.

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:

   ***************************************************************************** */
#include <tpa_context.h>
 
#include <math.h>


/**********************************************************************************************/
/*  The HWP standard calibration routines.						      */
/**********************************************************************************************/

/* *****************************************************************************
   Routine: wr_std_cal
   Purpose: Ideal calibration or nc (no cal) version of calibration. This routine
	    will convert a floating point to a binary to be written to the tester.
   ***************************************************************************** */

#define EVc_STD_WR_HW_CAL(value,offset,gain) return((int32)cal_ftoi((value),(offset),(gain)))
int32 wr_std_cal(reg_names reg_name, int32 , tr_float_t value, int32)
{
  return((int32)((value - reg_info[reg_name].wr_default_cal.cal_data1) * reg_info[reg_name].wr_default_cal.cal_data2));
}

/* *****************************************************************************
   Routine: rd_std_cal
   Purpose: Ideal calibration or nc (no cal) version of calibration. This routine
	    will convert an binary to a floating point to be passed back to driver.
   ***************************************************************************** */

tr_float_t rd_std_cal(reg_names reg_name, int32 , int32 value, int32)
{
  return((value * reg_info[reg_name].rd_default_cal.cal_data1) + reg_info[reg_name].rd_default_cal.cal_data2);
}

