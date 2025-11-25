/*************************************************************************\
* (c) Copyright 2015-2015, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/
///////////////////////////////////////////////////////
//
//      TAILOR DIAG DRIVER
//
///////////////////////////////////////////////////////

#include "UnisonDriver.h"
#include "TAILORDiag.h"

/*
//#define DEBUG_PRINT 1
#undef DEBUG_PRINT

extern UTL_PROPERTY_MANAGER *tailorPM;
using namespace LTXC;

namespace {

#if defined(DEBUG_PRINT)
	int showDebug(1);
#else
	int showDebug(0);
#endif
}
*/

//----------------------------------------------------------------------------
// Start of TAILOR API
//----------------------------------------------------------------------------

//////////////////////////////////////////////////////////////////////////////
// For detailed comments on each API function, see the header file
// TAILORDiag.h.
//////////////////////////////////////////////////////////////////////////////

UTL::UTL_TAILORDIAG UTL::TAILORDIAG;
