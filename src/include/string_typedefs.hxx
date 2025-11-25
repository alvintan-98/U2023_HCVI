////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      string_typedefs.hxx
// Created:     Mar 05, 2008
//
// Description:
//
// History:
//    Date             Comments
//    ----------  ---  ---------------------------------------------------------
//    2008/03/05       Initial implementation by rajanee
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////

#if !defined(STRING_TYPEDEFS_HXX)
#define STRING_TYPEDEFS_HXX

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

// CONSTANT DECLARATION ********************************************************

// CLASS DECLARATION ***********************************************************

#include <VMemString.hxx>
#include <stdlib.h>

template<class T,bool REF> class EV_StrBase;

typedef EV_StrBase<VMemString,false> EV_String;
typedef EV_StrBase<VMemString, true> EV_RefString;

// FUNCTION & PROCEUDRE DECLARATION ********************************************

// INLINE DEFINITIONS **********************************************************

//------------------------------------------------------------------------------

#endif // STRING_TYPEDEFS_HXX
