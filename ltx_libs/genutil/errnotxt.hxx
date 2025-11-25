/*****************************************************************************************

Copyright (C) LTX Corp. 2001-2005 ALL RIGHTS RESERVED

Module : errnotxt.hxx
Purpose: For obtaining text string corresponding to ERRNO values.

Tabs   : set at 4 places.
 
History:
	2001.05.16 - Michael Holman
		-Original
	2005.01.10 - Michael Holman
		-Convert to new C++ standard headers.
	2008.02.05 - Michael Holman
		-Update
*****************************************************************************************/

#ifndef ERRNOTXT_HXX
#define	ERRNOTXT_HXX

#include <cerrno>


#ifdef	__cplusplus
extern "C" {
#endif



/*****************************************************************************
* *** errno_name/strerrno ***
*
*  DESCRIPTION:
*	Returns a string representation of the errno.
*	Multi-thread safe.
*****************************************************************************/
const char* errno_name(int code = errno);
inline const char* strerrno(int code = errno) { return errno_name(code); }




#ifdef	__cplusplus
}
#endif

#endif	// ERRNOTXT_HXX
