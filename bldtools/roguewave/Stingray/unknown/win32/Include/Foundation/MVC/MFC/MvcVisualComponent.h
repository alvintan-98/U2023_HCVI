/////////////////////////////////////////////////////////////////////////////
// MvcVisualComponent.h : Declaration of MvcVisualComponent
//
// Stingray Foundation Library
// Copyright © 1999, 2002 Rogue Wave Software Inc.
// All rights reserved.
// 
// This source code is only intended as a supplement to the Stingray
// Foundation Library and related electronic documentation provided with
// the library. See these sources for detailed information regarding the
// product.
//
// Author:       Dean Hallman
// Description:  Declaration of MvcVisualComponent interface.
//

//@doc MvcVisualComponent

#pragma once

#ifndef __MFC_MVCVISUALCOMPONENT_H__
#define __MFC_MVCVISUALCOMPONENT_H__

#include <Foundation\MVC\MvcVisualComponent.h>

//
// MVC Extension DLL
// Initialize declaration context
//
#ifdef _SFLDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA    SFL_DATAEXT
#endif //_SFLDLL

namespace stingray {
namespace foundation {

//@type MvcVisualComponent | This is an alias for <c CMvcVisualComponent> used to preserve
// compatibility with previous versions of MVC.
//@iex typedef CMvcVisualComponent MvcVisualComponent;
//@xref <c CMvcVisualComponent>
typedef CMvcVisualComponent MvcVisualComponent;

};  // namespace stingray::foundation
};  // namespace stingray

#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif  // #ifndef __MFC_MVCVISUALCOMPONENT_H__
