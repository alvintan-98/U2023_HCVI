#ifndef fahapi2_h_included
#define fahapi2_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       fahapi2.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        18/2/2006 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    Types, consts, enums used in fahapi2.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           18/2/2006
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifdef WIN32
    #ifdef FAHAPI2_EXPORTS
        #define FAHAPI2_API __declspec(dllexport)
    #else
        #define FAHAPI2_API __declspec(dllimport)
    #endif
#else
    #define FAHAPI2_API
#endif 

#include "cgem.h"

#endif // #ifndef fahapi2_h_included
