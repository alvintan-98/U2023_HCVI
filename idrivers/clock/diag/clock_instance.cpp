//
// Copyright (C) LTX Corporation 2007
//               ALL RIGHTS RESERVED
//

// generic clock driver - apps

//#include "Unison.h"
#include "clock_diag_driver.h"


//--------------------------------------------------------------------------------------------------------------------------
// CLOCK_DRIVER Class
//--------------------------------------------------------------------------------------------------------------------------

// single instance of applications CLOCK_DRIVER
// The pointer to base class object can be reassigned to be a pointer to a
// derived class.
CLOCK_DIAG_DRIVER *CLOCKDiagDriver = NULL;

// "entry point" called by dll loader
extern "C" UTL_DRIVER* get_clock_driver_instance() {
    if ( CLOCKDiagDriver == NULL ) {
        CLOCKDiagDriver = new CLOCK_DIAG_DRIVER();
    }
    return CLOCKDiagDriver;
}


