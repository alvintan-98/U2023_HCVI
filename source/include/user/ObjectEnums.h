////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Module:      ObjectEnums.h
// Created:     Aug 16, 2007
//
// History:
//    Date             Comments
//    ----------  ---  ---------------------------------------------------------
//    2007/08/16       Initial implementation
//
////////////////////////////////////////////////////////////////////////////////

#pragma once

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include "BasicVars.h"

// CONSTANT DECLARATION ********************************************************

// ENUM DECLARATIONS ***********************************************************
// UTL NAMESPACE
namespace UTL
{
/** @file
@brief Defines @ref SVGlobals "Structured Variable Types" for all structured variables */
/** @addtogroup SVGlobals
@{

*/
    typedef EnumM<OBJECT_TYPE>           ObjectTypeM;
    typedef EnumS<SV_TYPE>               VarTypeS;
    typedef EnumM<SV_TYPE>               VarTypeM;
    typedef EnumS<SV_CONFIG>             VarConfigS;
    typedef EnumM<SV_CONFIG>             VarConfigM;
/** @} */
} // UTL namespace

//------------------------------------------------------------------------------

