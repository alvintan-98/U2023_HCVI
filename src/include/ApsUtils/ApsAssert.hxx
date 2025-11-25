//
// Copyright (C) Trillium A Division of LTX 1996
//               ALL RIGHTS RESERVED
//
// Author: Jeff Danda
// Module: ApsAssert.hxx
// Created: Mar 21, 1996
// Description:
//
//  07/30/97 -jmd-  Replace rtls_stubs.h with tm_globals.hxx

#ifndef APSASSERT_HXX
#define APSASSERT_HXX

#include <rtus_bit_codes.h>
#include <tm_globals.hxx>
#include <rtts_stubs.h>
#include <stdlib.h>


/////////////////////////////////////////////////////////////////////////
///////////////////////////  Error Handling  ////////////////////////////
/////////////////////////////////////////////////////////////////////////

void
dg_Error( const boolean assertion,
          const char* className = NULL,
          const char* fileName  = NULL,
          const int lineNumber  = 0 );

void
dg_Assert( const boolean assertion,
          const char* className = NULL,
          const char* fileName  = NULL,
          const int lineNumber  = 0 );


// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:
#endif

