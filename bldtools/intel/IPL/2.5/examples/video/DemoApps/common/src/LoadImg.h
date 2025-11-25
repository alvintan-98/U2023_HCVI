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

// LoadImg.h : Interface to velload.cpp.
// Author : Belenov Roman.

#ifndef __LOADIMG_H__
#define __LOADIMG_H__

#if ( _MSC_VER >= 1000 )
    #pragma once
#endif

#include <windows.h>

//  Loads bitmap into outBmp and returns TRUE on success.

BOOL LoadImageFromFile(HWND hwndOwner, HBITMAP &outBmp);

#endif // __LOADIMG_H__

// End of file.
