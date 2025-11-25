#ifndef amcl_h_included
#define amcl_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       amcl.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        26/2/2007 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    amcl class library.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           26/2/2007
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifdef WIN32
    #ifdef AMCL_EXPORTS
        #define AMCL_API __declspec(dllexport)
    #else
        #define AMCL_API __declspec(dllimport)
    #endif
#else
    #define AMCL_API
#endif

#endif // #ifndef amcl_h_included
