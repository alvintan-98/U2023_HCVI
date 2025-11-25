/*COPYRIGHT**
// -------------------------------------------------------------------------
//               INTEL CORPORATION PROPRIETARY INFORMATION
//  This software is supplied under the terms of the accompanying license
//  agreement or nondisclosure agreement with Intel Corporation and may not
//  be copied or disclosed except in accordance with the terms of that
//  agreement.
//        Copyright (c) 1998-2000 Intel Corporation. All Rights Reserved.
// -------------------------------------------------------------------------
**COPYRIGHT*/

/*
// File   : "_vlError.h".
// Author : Lev Nezhdanov.
*/


#ifndef ___VLERROR_H__
#define ___VLERROR_H__

#if ( _MSC_VER >= 1000 )
    #pragma once
#endif

#include "ipl.h"

/* Undefine IPL error macros. */
#undef IPL_ERROR
#undef IPL_ERRCHK
#undef IPL_ASSERT

/*
// Note:
// Before using macros VEL_ERROR, VEL_CHECK, VEL_CALL, and VEL_ASSERT in your
// function, you must define two object in function: string constant FuncName
// and label exit. You can define string constant by macro VEL_FUNCNAME or
// manually. If you use features from header "_vlexit.h", label exit will be
// defined by it's macros, otherwise you must define this label manually.
*/

/*
// You can define string constant FuncName (required by VEL_ERROR) by macro
// VEL_FUNCNAME, for example:
//     VEL_FUNCNAME( "velDoSomething" );
*/
#define VEL_FUNCNAME( Name )                                                \
    static char FuncName[] = Name

/*
// This macro unconditionally raises error with passed code and message.
// After raising error, control will be transferred to the exit label. For
// example:
//     if ( a == 0 ) {
//         VEL_ERROR( IPL_StsBadArg, "Bad argument \"a\"." );
//     };
*/
#define VEL_ERROR( Code, Mess )                                             \
    {                                                                       \
        iplError( (Code), (FuncName), (Mess), __FILE__, __LINE__ );         \
        goto exit;                                                          \
    }

/*
// You can use macro VEL_CHECK for checking error status after VEL (or IPL)
// function call. If error detected, control will be transferred to the exit
// label. For exapmle:
//     velDoSomething( 1, 2, 3 );
//     VEL_CHECK();
*/
#define VEL_CHECK()                                                         \
    {                                                                       \
        if ( iplGetErrStatus() < 0 ) {                                      \
            VEL_ERROR( IPL_StsBackTrace, "Inner function failed." );        \
        };                                                                  \
    }

/*
// Use this macro to call VEL (or IPL) procedure (i. e. function with void
// return valiu) and check error status after calling. If called function
// failed, control will be transferred to the exit label.
//     VEL_CALL( velDoSomething( 1, 2, 3 ) );
*/
#define VEL_CALL( Func )                                                    \
    {                                                                       \
        Func;                                                               \
        VEL_CHECK();                                                        \
    }

/*
// This macro asserts given condition. If condition evaliated as false (i. e.
// zero), error will be raised with code IPL_StsInternal, and control will be
// transferred to the exit label. If condition evaluated as true, normal
// execution will continue (control will flow to the next statement). For
// example:
//     VEL_ASSERT( i != 0 );
*/
#define VEL_ASSERT( Condition )                                             \
    {                                                                       \
        if ( ! (Condition) ) {                                              \
            VEL_ERROR( IPL_StsInternal, "Assertion failed." );              \
        };                                                                  \
    }


#endif /* ___VLERROR_H__ */


/* End of file. */
