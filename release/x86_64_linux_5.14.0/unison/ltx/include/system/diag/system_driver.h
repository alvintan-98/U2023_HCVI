#pragma once
/*************************************************************************\
* (c) Copyright 2011-2013, LTX-Credence Corporation
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in
*   writing by LTX-Credence, you have no license to use or exploit this
*   program, and all use, disclosure, and/or reproduction is prohibited
*   unless authorized in writing by an officer of LTX-Credence.
*   All Rights Reserved.
\*************************************************************************/

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// system_driver.h
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2010-02-01 jfulco
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

#include "UnisonDriver.h"               // for UTL_DRIVER
#include "target_name.h"                // for BUILD_ID

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// class SYSTEM_DRIVER
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class SYSTEM_DRIVER : public UTL_DRIVER
{

  public:
  
    // constructor
    SYSTEM_DRIVER (UTL_DRIVER_TYPE driver_type) : UTL_DRIVER ("system", BUILD_ID, driver_type)
    {
    }
  
    // initialize
	void Initialize( UTL_DRIVER_MODE driver_mode);

  private:
    UTL_RESOURCE_DESCRIPTOR *GPIB_RESOURCE;
};

