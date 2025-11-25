////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2006
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      ptrKprTypeDefs.hxx
// Created:     Dec 22, 2006
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              12/22/06  rst  Initial implementation by rajanee
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/src/include/ptrKprTypeDefs.cxx
//
////////////////////////////////////////////////////////////////////////////////

#if !defined(PTRKPRTYPEDEFS_HXX)
#define PTRKPRTYPEDEFS_HXX

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <pointer_base.hxx>

// CONSTANT DECLARATION ********************************************************

// CLASS DECLARATION ***********************************************************

#define EV_StrKeeper   PointerKeeper<EV_String>
#define EVRStrKeeper   PointerKeeper<EV_RefString>
#define StringKeeper   PointerKeeper<char>

// FUNCTION & PROCEUDRE DECLARATION ********************************************

// INLINE DEFINITIONS **********************************************************

//------------------------------------------------------------------------------

#endif // PTRKPRTYPEDEFS_HXX
