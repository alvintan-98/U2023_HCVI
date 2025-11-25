/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1988. All rights reserved.

	Primitive: rtls_param_error (error processing routine to be used
			when illegal arguments are passed to RTLS routines).

	Created: Don Organ, November 7, 1988

	Purpose: Provides a common and consistent RTLS argument error
		handler to all RTLS routines. Isolates the RTLS routines
		from the specifics of error processing. The routine is
		this file (rtls_param_error) is intended to be called
		from the RTLS_PARAM_CHECK macro, not directly by a RTLS
		programmer. RTLS_PARAM_CHECK is implemented as a macro
		so that this function does not need to be invoked for
		every parameter verification, thus RTLS_PARAM_CHECK is
		very efficient at run-time.

	Example: signed int log_id;

		log_id = rtls_identify( statement, __FILE__, ...

		RTLS_PARAM_CHECK( x>0, log_id, 0, "X must be > 0, value was %d", x, 0);

	Bugs:	None known.

	Limitations & Side effects:
		RTLS_PARAM_CHECK always requires exactly 2 arguments for the
		fmt string, even if these are unneeded.

	Coding and Maintenance Information:
		It is expected that is routine will be enhanced to use
		the run-time windowing system.

	History: Modified to build under C++ 09/16/93 -Neela

 ***************************************************************************/

