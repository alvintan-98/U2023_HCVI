////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      SM_String.hxx
// Created:     Mar 12, 2008
//
// Description:
//
// History:
//    Date             Comments
//    ----------  ---  ---------------------------------------------------------
//    2008/03/12       Initial implementation by rajanee
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////

#if !defined(SM_STRING_HXX)
#define SM_STRING_HXX

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <SMemString.hxx>
#include <EV_StrBase.hxx>
typedef EV_StrBase<SMemString,false> SM_String;
typedef EV_StrBase<SMemString, true> SM_RefString;

// #include <SMemArray.hxx>
// #include <EV_AryBase.hxx>
// typedef EV_AryBase<SMemArray, SM_String>    SM_StrAry;
// typedef EV_AryBase<SMemArray, SM_RefString> SM_RefStrAry;

// CONSTANT DECLARATION ********************************************************

// CLASS DECLARATION ***********************************************************

// FUNCTION & PROCEUDRE DECLARATION ********************************************

// INLINE DEFINITIONS **********************************************************

//------------------------------------------------------------------------------

#endif // SM_STRING_HXX
