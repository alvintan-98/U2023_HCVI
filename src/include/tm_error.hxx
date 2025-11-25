#ifndef EV_TM_ERROR_HXX
#define EV_TM_ERROR_HXX
/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1990. All rights reserved.

	Module: tm_error.hxx - Error handler for Test Methods.

	Created: Don Organ - June 19, 1990


 ***************************************************************************/

enum  ev_tm_severity {
    EV_TM_WARNING = 2000,
    EV_TM_ERROR
};


#ifndef TM_ERROR_BOGUS
 /* Workaround to a C++ bug regarding variable number of parameters (DVO June 19, 1990) */


/*-------------------------------------------
	ev_tm_error()
  -------------------------------------------*/

 /* Call this routine from TestMethods to generate an error message on the error tool. */
void
ev_tm_error (const char *method_name,	       /* The name of your TestMethod. */
	     ev_tm_severity,	       /* How bad is the error - an enumeration. */
	     const char *fmt,...	       /* printf style format string - this routine will act like
				          printf with respect to %d, %s, etc. - using the following
				          arguments. */
);

#endif

#endif
