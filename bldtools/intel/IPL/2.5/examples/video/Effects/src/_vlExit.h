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
// File   : "_vlExit.h".
// Author : Lev Nezhdanov.
*/


#ifndef ___VLEXIT_H__
#define ___VLEXIT_H__

#if ( _MSC_VER >= 1000 )
    #pragma once
#endif


#ifdef VEL_EXIT_ANSI

    /* Make ANSI C definitions. */
    #define __BEGIN__       {
    #define __EXIT__        goto exit; exit: ; }; {
    #define __RETURN__      };
    #define EXIT            { goto exit; }

#else

    /* Make definitions with Microsoft C extensions. */
    #define __BEGIN__       __try {
    #define __EXIT__        goto exit; exit: ; } __finally {
    #define __RETURN__      };
    #define EXIT            { goto exit; }

#endif /* VEL_EXIT_ANSI */


#endif /* ___VLEXIT_H__ */


/* End of file. */
