//
// Copyright (C) LTX Corporation 2007
//               ALL RIGHTS RESERVED
//

// generic cbit driver - apps

//#include "Unison.h"
#include "cbit_diag_driver.h"


//--------------------------------------------------------------------------------------------------------------------------
// CBIT_DRIVER Class
//--------------------------------------------------------------------------------------------------------------------------

// single instance of applications CBIT_DRIVER
// The pointer to base class object can be reassigned to be a pointer to a
// derived class.
CBIT_DIAG_DRIVER *CBITDiagDriver = NULL;

// "entry point" called by dll loader
extern "C" UTL_DRIVER* get_cbit_driver_instance() {
    if ( CBITDiagDriver == NULL ) {
        CBITDiagDriver = new CBIT_DIAG_DRIVER();
    }
    return CBITDiagDriver;
}


