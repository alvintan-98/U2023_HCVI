#ifndef TypeDef_h_included
#define TypeDef_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       TypeDef.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia 2004
//
//  Version:        1.0
//
//  Date:           31/3/2004
//
//  Author:         Armen Margaryan
//
//  Description:    Common type definitions
//
//-----------------------------------------------------------------------------
//
//  Modification history:
//
//  Date:           31/3/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifdef WIN32
    #pragma warning (disable : 4251)
    #pragma warning (disable : 4786)
	#pragma warning (disable : 4290)
#endif

#include <string>
#include <list>
#include <vector>
#include <map>

typedef unsigned int uint32;
typedef uint32 VID;
typedef unsigned char LIMID;
typedef uint32 RPTID;
typedef uint32 CEID;
typedef uint32 StreamFunc;

#endif // #ifndef TypeDef_h_included
