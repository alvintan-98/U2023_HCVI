//
// Copyright (C) LTX Corporation 2007
//               ALL RIGHTS RESERVED
//

// generic clock driver - apps

#include "clock.h"

//UTL_CLOCK UTL::CLOCK; // instance of UTL_CLOCK to be exported to applications


//--------------------------------------------------------------------------------------------------------------------------
// CLOCK_DRIVER Class
//--------------------------------------------------------------------------------------------------------------------------

// single instance of applications CLOCK_DRIVER
CLOCK_DRIVER *CLOCKDriver = NULL;

// "entry point" called by dll loader
extern "C" UTL_DRIVER* get_clock_driver_instance() {
    if ( CLOCKDriver == NULL ) {
        CLOCKDriver = new CLOCK_DRIVER();
    }
    return CLOCKDriver;
}


