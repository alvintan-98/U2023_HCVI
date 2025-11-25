#ifndef CAL_TABLES_H
#define CAL_TABLES_H
/* *****************************************************************************
    Copyright (C) LTX 1989.  All rights reserved.      

    File: cal_tables.h

    Created:  Mark Deome,  Date 6/4/90

    Purpose: Context sensitive lookup table for calibration tables.

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:

   ***************************************************************************** */
#ifndef TR_TYPEDEFS
#include "tr_typedefs.h"
#endif
#include <reg_arrays.h>
//#ifndef TESTER_CONFIG_H
//#include "tester_config.h"
//#endif 

extern int32 wr_std_cal(reg_names reg_name, int32 pin, tr_float_t value, int32);
extern tr_float_t rd_std_cal(reg_names reg_name, int32 pin, int32 value, int32);

#endif			/* ifndef CAL_TABLES_H */
