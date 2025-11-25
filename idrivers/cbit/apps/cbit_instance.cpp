//
// Copyright (C) LTX Corporation 2007
//               ALL RIGHTS RESERVED
//

// generic cbit driver - apps

#include "cbit.h"

//UTL_CBIT UTL::CBIT; // instance of UTL_CBIT to be exported to applications


//--------------------------------------------------------------------------------------------------------------------------
// CBIT_DRIVER Class
//--------------------------------------------------------------------------------------------------------------------------

// single instance of applications CBIT_DRIVER
CBIT_DRIVER *CBITDriver = NULL;

// "entry point" called by dll loader
extern "C" UTL_DRIVER* get_cbit_driver_instance() {
    if ( CBITDriver == NULL ) {
        CBITDriver = new CBIT_DRIVER();
    }
    return CBITDriver;
}


