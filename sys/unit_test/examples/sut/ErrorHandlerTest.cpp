////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Julie Techasaratoole (juliet)
// Module:      ErrorHandlerTest.cpp
// Created:     Sep 28, 2007
//
// Description:
//
// History:
//    Date             Comments
//    ----------  ---  ---------------------------------------------------------
//    2007/09/28       Initial implementation by juliet
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

#include <iostream>
using namespace std;

// IMPORT -- LOCAL LIBRARIES ***************************************************
#include <unit_test/LtxSutMacros.h>
#include <UTLErrorHandler.hxx>
// CONSTANT DECLARATION ********************************************************

// GLOBAL VARIABLE DECLARATION *************************************************

// CLASS IMPLEMENTATION ********************************************************
TEST(ErrorHandlerTest)
{
   UTL_ReportError( UTL_ERR_GENERIC_WARNING, "This is a warning." );
   UTL_ReportError( UTL_ERR_INVALID_SITE, "This is an invalid site.  Critical.",
                    (statement_id)0, __FILE__, __LINE__ );
//    UTL_ProcessErrorLog( UTL_ERR_PROCESS_CONTEXT_ALL );
}

//==============================================================================
// Please use ONLY one type of these macros, and remove the rest of it
// Software Unit Test
SIMPLE_RUN_ALL()
