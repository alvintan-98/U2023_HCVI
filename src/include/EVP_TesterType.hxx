////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2005
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      EVP_TesterType.hxx
// Created:     Aug 24, 2005
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              08/24/05  rst  Initial implementation by rajanee
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/src/primitives/VirtNamePool.cxx
//
////////////////////////////////////////////////////////////////////////////////

#if !defined(EVP_TESTERTYPE_HXX)
#define EVP_TESTERTYPE_HXX

// IMPORT -- STANDARD LIBRARIES ************************************************

#include <limits.h>
#include <stdio.h>

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <mtplib/mtp_boolean.h>

// CONSTANT DECLARATION ********************************************************

// CLASS DECLARATION ***********************************************************

// The EVP_TesterType enumeration contains the tester types that are used by the
// EVP_PatternType object.
enum EVP_TesterType {
   EVP_DNT = 3,
   EVP_VX500,
   EVP_VX4,
   EVP_VX6,
   EVP_FX1,
   EVP_FX2,
   EVP_NO_TESTER,
   EVP_END_TESTER_TYPES
};

extern const char *EVP_TesterTypeName (EVP_TesterType, int build_name = FALSE);

// FUNCTION & PROCEUDRE DECLARATION ********************************************

// INLINE DEFINITIONS **********************************************************

//------------------------------------------------------------------------------

#endif // EVP_TESTERTYPE_HXX
