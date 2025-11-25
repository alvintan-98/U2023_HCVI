
/*************************************************************************\
* (c) Copyright 2002-2013, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#pragma once

#include "target_name.h"
#include "UTLDriver.h"


class CLOCK_DRIVER : public UTL_DRIVER {
public:
    // constructor creates single object
    CLOCK_DRIVER( );
    CLOCK_DRIVER( UTL_DRIVER_TYPE driver_type ) : UTL_DRIVER("clock", BUILD_ID, driver_type) {} ; 

    // create and register resource and properties
	void Initialize( UTL_DRIVER_MODE driver_mode);
        void ProcessEvent (UTL_DRIVER_EVENT driver_event);
};


