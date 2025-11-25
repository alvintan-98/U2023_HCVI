/*******************************************************************************************************


	Copyright (C) Trillium A Division of LTX 1992. All rights reserved.

	DS_hndlrs.h 

	Maintenance Information:
                This file is included in tpa_lib/common/enum_names.c 
                only ( at the time of this writing)

	Created: Todd Kemmerling, March 2, 1992

	Purpose: This file is for Delta Series tester specific call.
    
	History:
          2-2-92   TRK  Creation.
	  7-6-93   vas  Added PPMU RTTS handlers for Delta Series
	 3-22-95   vas  Added evC_measure_voltage_calibrator()


********************************************************************************************************/
#include "fifo.h"

#if ENVISION_TC && !PHASE_EV_LIB

#include <stdarg.h>
#include "trigger.h"

/* EXTERN_CXX_FUNCTIONS go here */

char *evC_current_ppmu (EV_TRIG_BIT_FIELD mode, const char *source_file, unsigned32 line_num, va_list arg);
char *evC_get_current_ppmu (EV_TRIG_BIT_FIELD mode, const char *source_file, unsigned32 line_num, va_list arg);
char *evC_measure_voltage_ppmu (EV_TRIG_BIT_FIELD mode, const char *source_file, unsigned32 line_num, va_list arg);
char *evC_test_voltage_ppmu (EV_TRIG_BIT_FIELD mode, const char *source_file, unsigned32 line_num, va_list arg);
char *evC_measure_voltage_calibrator (EV_TRIG_BIT_FIELD mode, const char *source_file, unsigned32 line_num, va_list arg);

#endif    /* #if ENVISION_TC && !PHASE_EV_LIB */


/*
#ifdef cc_3
c_rtts_handler (write_buss_handler);
#else
rtts_handler (write_buss_handler);
#endif
*/
rtts_handler (write_buss_handler);

rtts_handler (hndlr_i_ppmu);
rtts_handler (hndlr_get_i_ppmu);
rtts_handler (hndlr_measv_ppmu);
rtts_handler (hndlr_testv_ppmu);
