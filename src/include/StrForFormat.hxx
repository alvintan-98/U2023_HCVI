////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2005
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      StrForFormat.hxx
// Created:     May 11, 2005
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              05/11/05  rst  Initial implementation by rajanee
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/src/primitives/StrForFormat.cxx
//
////////////////////////////////////////////////////////////////////////////////

#if !defined(STRFORFORMAT_HXX)
#define STRFORFORMAT_HXX

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include "stdlib.h"
#include "EV_StrBase.hxx"
#include "string_typedefs.hxx"
#include <vector>

// CONSTANT DECLARATION ********************************************************

// CLASS DECLARATION ***********************************************************

extern const EV_RefString EMPTY;
extern const EV_RefString SPACE;
extern const EV_RefString SLASH;

extern const EV_RefString PLUS;
extern const EV_RefString MINUS;
extern const EV_RefString STAR;
extern const EV_RefString COMMA;
extern const EV_RefString UNDERSCORE;
extern const EV_RefString FULLSTOP;

extern const EV_RefString EOLINE;
extern const EV_RefString TAB;

extern const EV_RefString optStr;
extern const EV_RefString optBeg;
extern const EV_RefString optEnd;
extern const EV_RefString dashStr;

extern const EV_RefString LINE;
extern const EV_RefString BLANK;


// FUNCTION & PROCEUDRE DECLARATION ********************************************

EV_RefString replaceStrWStr( const EV_RefString& the_str,
                             const EV_RefString& the_lookup,
                             const EV_RefString& the_replace );

bool readFile2Lines( const char* the_file, std::vector<EV_RefString*>& the_lines );

// INLINE DEFINITIONS **********************************************************

//------------------------------------------------------------------------------

#endif // STRFORFORMAT_HXX
