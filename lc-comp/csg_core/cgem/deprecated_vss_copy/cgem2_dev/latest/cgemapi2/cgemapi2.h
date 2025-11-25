#ifndef cgemapi2_h_included
#define cgemapi2_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       cgemapi2.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        8/6/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    Types, consts, enums used in cgemapi2.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           8/6/2005
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifdef WIN32
    #ifdef CGEMAPI2_EXPORTS
        #define CGEMAPI2_API __declspec(dllexport)
    #else
        #define CGEMAPI2_API __declspec(dllimport)
    #endif
#else
    #define CGEMAPI2_API
#endif

#include "cgem.h"

#endif // #ifndef cgemapi2_h_included
