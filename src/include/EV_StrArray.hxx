////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      EV_StrArray.hxx
// Created:     Apr 03, 2008
//
// Description:
//
// History:
//    Date             Comments
//    ----------  ---  ---------------------------------------------------------
//    2008/04/03       Initial implementation by rajanee
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/src/include/EV_StrArray.cxx
//
////////////////////////////////////////////////////////////////////////////////

#if !defined(EV_STRARRAY_HXX)
#define EV_STRARRAY_HXX

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************
#include <VMemArray.hxx>
#include <EV_AryBase.hxx>

// CONSTANT DECLARATION ********************************************************

// CLASS DECLARATION ***********************************************************
typedef EV_AryBase<VMemArray,EV_String>    EV_StringAry;
typedef EV_AryBase<VMemArray,EV_RefString> EV_RefStrAry;

//------------------------------------------------------------------------------

#endif // EV_STRARRAY_HXX
