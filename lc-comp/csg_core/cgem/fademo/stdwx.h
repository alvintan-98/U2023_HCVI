#ifndef stdwx_h_included
#define stdwx_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       stdwx.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia 2004
//
//  Version:        1.0
//
//  Date:           2/5/2004
//
//  Author:         Armen Margaryan
//
//  Description:    Common wxWidgets header
//
//-----------------------------------------------------------------------------
//
//  Modification history:
//
//  Date:           2/5/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifdef WIN32
    #pragma warning (disable:4786)
#endif

#include "wx/wxprec.h"               // wxWidgets precompiled / standard headers 
#ifndef WX_PRECOMP
	#include "wx/wx.h"
#endif

#include "wx/listctrl.h"


#endif // #ifndef stdwx_h_included
