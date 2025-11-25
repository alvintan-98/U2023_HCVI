#ifndef cfgequip_h_included
#define cfgequip_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       cfgequip.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        4/4/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    .
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           4/4/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifdef WIN32
	#ifdef CCFGEQUIP_EXPORTS
	#define CCFGEQUIP_API  __declspec(dllexport)
	#else
	#define CCFGEQUIP_API  __declspec(dllimport)
	#endif
#else
	#define CCFGEQUIP_API
#endif

#include "cgem.h"

#endif // #ifndef cfgequip_h_included
