/*******************************************************************************************************


	Copyright (C) Trillium A Division of LTX 1992. All rights reserved.

	MM_hndlrs.h 

	Maintenance Information:
                This file is included in tpa_lib/common/enum_names.c 
                only ( at the time of this writing)

	Created: Todd Kemmerling, March 2, 1992

	Purpose: This file is for MM only tester specific calls.
    
	History:
          2-2-92   TRK  Creation. 
	  2-18-93  vas  Moved RTLS call back routines common to MM and DS to 'handlers.h' from here
	  5-30-95  vas  Added evC_measure_voltage_calibrator()


********************************************************************************************************/

#if ENVISION_TC && !PHASE_EV_LIB


/* EXTERN_CXX_FUNCTIONS go here */
EXTERN_CXX_FUNCTION( char *evC_measure_voltage_calibrator, (EV_TRIG_BIT_FIELD mode, const char *source_file, unsigned32 line_num, va_list arg));

#endif    /* #if ENVISION_TC && !PHASE_EV_LIB */
