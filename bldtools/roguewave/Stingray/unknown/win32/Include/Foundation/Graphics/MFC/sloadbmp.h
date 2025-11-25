/////////////////////////////////////////////////////////////////////////////
// SecLdBmp.h : Declaration for SECLoadSysColorBitmap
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
//		Author:		Don			04/02/96
//


#ifndef __SFL_SLOADBMP_H__
#define __SFL_SLOADBMP_H__

//
// Header include diagnostics
//
#if defined(WIN32) && defined(SEC_DBG_HEADER_DIAGNOSTICS)
	#pragma message ( __TIME__ ":  include " __FILE__ )
#endif

namespace stingray {
namespace foundation {

/////////////////////////////////////////////////////////////////////////////
// 
//
// Function to load a bitmap, changing it's colors to the current system 
// color scheme.
BOOL SECLoadSysColorBitmap(CBitmap& bmp, LPCTSTR lpszName);

};  // namespace stingray::foundation
};  // namespace stingray

#endif // __SFL_SLOADBMP_H__
