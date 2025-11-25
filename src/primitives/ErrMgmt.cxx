////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      
// Module:      ErrMgmt.cxx
// Created:     May 09, 2008
//
// Description: Split from ErrorMgmt.cxx
//
// History:
//    Date             Comments
//    ----------  ---  ---------------------------------------------------------
//    2008/05/09       Initial implementation by rajanee
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <ErrorMgmt.hxx>
#include <tr_error_handler.h>

void ErrorMgmt::report()
{
  if (noErrors + noWarnings && p > errbuf)
    tr_error_handler(noErrors ? ERR_EVERROR :  ERR_ADVISORY, EV_OBJLOAD, TR,
		     "AIO_ERRORS", 0, GetFileName() , GetLineNumber(), EV_NS(description),
		     EV_NS(errbuf), noErrors);
}

//==============================================================================
