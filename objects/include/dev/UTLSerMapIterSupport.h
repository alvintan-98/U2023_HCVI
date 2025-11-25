/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#pragma once

// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.
#include <string>
#include <stdio.h>
#include "UTL_OA_SerMap.h" 

/// @file
/// @brief Serialization Map Iterator support
/// @defgroup SerMapIter support
/// @ingroup ModelSupport
/// @par Description
//  @provide SerMapIter supports API for the RF drivers
/// @{


/// @brief SerMapIterSupport data object
/// @par
/// The UTLSerMapIterSupport object is the main object for accessing some data from the SerMapIter

class UTLSerMapIterSupport
{
public:

/// @par
/// Get the current Serialization Map Iterator name
    static const char *GetSerMapIterName();

/// @par
/// Get the current Serialization Map Iterator Loop Index

    static const int   GetSerMapIterCurrentLoopIndex(); 

/// @par
/// Get the current Serialization Map Iterator maximum loop index
    static const int   GetSerMapIterMaxLoopIndex();

/// @par
/// Get the current Serialization Map Iterator pointer
    static UTL::SerMapIter *GetSerMapIterPtr();

};
/// @}

