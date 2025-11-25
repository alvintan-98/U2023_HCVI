
/*
//
//               INTEL CORPORATION PROPRIETARY INFORMATION
//  This software is supplied under the terms of a license agreement or
//  nondisclosure agreement with Intel Corporation and may not be copied
//  or disclosed except in accordance with the terms of that agreement.
//        Copyright (c) 1998-2000 Intel Corporation. All Rights Reserved.
//
//  VSS
//    $Workfile:: StdAfx.h                               $
//    $Revision:: 19                                     $
//    $Modtime:: 14.06.98 15:51           $ $Nokeywords: $
//
//
//  stdafx.h : include file for standard system include files,
//             or project specific include files that are used frequently,
//             but are changed infrequently
*/


#ifndef __STDAFX_H__
#define __STDAFX_H__


#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000

#define VC_EXTRALEAN

#include <afxwin.h>
#include <afxext.h>
#ifndef _AFX_NO_AFXCMN_SUPPORT
#include <afxcmn.h>
#endif // _AFX_NO_AFXCMN_SUPPORT
#include <afxtempl.h>
#include <math.h>
#include <float.h>
#ifndef _NSP_H
#define nsp_UsesAll
#include "Nsp.h"
#endif


//{{AFX_INSERT_LOCATION}}

#endif // __STDAFX_H__
