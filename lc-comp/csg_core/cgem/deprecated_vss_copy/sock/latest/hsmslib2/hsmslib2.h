#ifndef hsmslib2_h_included
#define hsmslib2_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       hsmslib2.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        26/2/2007 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    HSMS-SS protocol implementation.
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
    #ifdef HSMSLIB2_EXPORTS
        #define HSMSLIB2_API __declspec(dllexport)
    #else
        #define HSMSLIB2_API __declspec(dllimport)
    #endif
#else
    #define HSMSLIB2_API
#endif

#endif // #ifndef hsmslib2_h_included
