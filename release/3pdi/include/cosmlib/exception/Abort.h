/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#pragma once


/*
Acknowledgments: 
     Developed based on XTOS abort concept that was yet to be implemented.
*/

#include "BaseAbort.h"

//-----------------------------------------------------------------------------
// Internal usage.
#define COSMOS_ABORT_CHECK(method,info)\
    { if (Cosmos::BaseAbort::CheckPoint()) \
          throw Cosmos::BaseAbort(method,info,__FILE__,__LINE__); }

//-----------------------------------------------------------------------------
