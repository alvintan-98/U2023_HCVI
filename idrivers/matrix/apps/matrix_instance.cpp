/*************************************************************************\
* (c) Copyright 2002-2013, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

// generic matrix driver - apps

#include "matrix.h"

//UTL_MATRIX UTL::MATRIX; // instance of UTL_MATRIX to be exported to applications


//--------------------------------------------------------------------------------------------------------------------------
// MATRIX_DRIVER Class
//--------------------------------------------------------------------------------------------------------------------------

// single instance of applications MATRIX_DRIVER
MATRIX_DRIVER *MATRIXDriver = NULL;

// "entry point" called by dll loader
extern "C" UTL_DRIVER* get_matrix_driver_instance() {
    if ( MATRIXDriver == NULL ) {
        MATRIXDriver = new MATRIX_DRIVER();
    }
    return MATRIXDriver;
}


