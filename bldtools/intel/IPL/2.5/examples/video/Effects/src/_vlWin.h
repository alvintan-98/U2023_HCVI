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
// File    : "_vlwin.h".
// Author  : V. Pisarevsky and Lev Nezhdanov.
// Purpose : Use header "windows.h" with warning level 4.
*/


#ifndef ___VLWIN_H__
#define ___VLWIN_H__

#if ( _MSC_VER >= 1000 )
    #pragma once
#endif /* _MSC_VER */

#if ( _MSC_VER >= 1000 )
    /* Unreferenced inline function has been removed. */
    #pragma warning( disable : 4514 )
#endif /* _MSC_VER */

#if ( _MSC_VER >= 1000 )
    /* Nonstandard extension used : nameless struct/union. */
    #pragma warning( disable: 4201 )
    /* Nonstandard extension used : bit field types other than int. */
    #pragma warning( disable: 4214 )
    /* Named type definition in parentheses. */
    #pragma warning( disable: 4115 )
#endif /* _MSC_VER */

#ifndef STRICT
    #define STRICT
#endif /* STRICT */
#include <windows.h>

#if ( _MSC_VER >= 1000 )
    /* Nonstandard extension used : nameless struct/union. */
    #pragma warning( default: 4201 )
    /* Nonstandard extension used : bit field types other than int. */
    #pragma warning( default: 4214 )
    /* Named type definition in parentheses. */
    #pragma warning( default: 4115 )
#endif /* _MSC_VER */

#endif /* ___VLWIN_H__ */

/* End of file. */
