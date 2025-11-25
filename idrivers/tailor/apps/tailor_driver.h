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

//-----------------------------------------------------------------------------
// tailor_driver.h
//-----------------------------------------------------------------------------

#include "UTLDriver.h"

//-----------------------------------------------------------------------------
// class TAILOR_DRIVER
//-----------------------------------------------------------------------------
class TAILOR_DRIVER : public UTL_DRIVER
{
public:
  // constructor
  TAILOR_DRIVER(UTL_DRIVER_TYPE driverType);

  // initialize
  void Initialize(UTL_DRIVER_MODE driverMode);
};

