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

///////////////////////////////////////////////////////
//
//      TAILOR DIAG DRIVER
//      Additional APIs unique to diags.
//
///////////////////////////////////////////////////////

#include "UnisonIncludeDiag.h"
#include "TAILOR.h"

namespace UTL {
  // Class for TAILORDIAG driver API calls
/*  class UTL_TAILORDIAG : public UTL_TAILOR
  {
  public:
    UTL_TAILORDIAG()  {} // xtor
    ~UTL_TAILORDIAG() {} // dtor
  };*/
  typedef UTL_TAILOR UTL_TAILORDIAG;

  extern UTL_TAILORDIAG TAILORDIAG; // Instantiated class for TAILORDIAG driver APIs
}

