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
//      TAILOR APPS DRIVER
//
///////////////////////////////////////////////////////

#include "UnisonDriver.h"
#include "TAILOR.h"

namespace UTL {
  //---------------------------------------------------------------------------
  // TAILOR Class Singleton - It is through this singleton instance that user accesses all driver methods.
  //---------------------------------------------------------------------------
  UTL_TAILOR TAILOR; // useless since all methods are static be still define for completeness
}
//-----------------------------------------------------------------------------
// Static pointers to manager instances
//-----------------------------------------------------------------------------
//extern UTL_PROPERTY_MANAGER *tailorPM;

//-----------------------------------------------------------------------------
// Start of TAILOR API
//-----------------------------------------------------------------------------
