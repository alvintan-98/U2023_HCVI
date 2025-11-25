#pragma once
/*************************************************************************\
* (c) Copyright 2015-2015, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/
//----------------------------------------------------------------------------
// tailor_diag_driver.h
//----------------------------------------------------------------------------

#include "tailor_driver.h"

//----------------------------------------------------------------------------
// class TAILORDIAG_DRIVER
//----------------------------------------------------------------------------
class TAILORDIAG_DRIVER : public TAILOR_DRIVER
{
public:
  // constructor
  TAILORDIAG_DRIVER() : TAILOR_DRIVER(UTL_DRIVER_TYPE_GENERIC_DIAG)
  {}

  // initialize
  //void Initialize(UTL_DRIVER_MODE driverMode);
};
