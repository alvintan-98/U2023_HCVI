/////////////////////////////////////////////////////////////////////////////
// SflDef.h : SFL External Routines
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
// Author:       Gilberto Araya
// Description:  SFL External Routines declarations and definitions
//

#if !defined(_SFL)
#define _SFL
#endif

#include <foundation\sflcommon.h>

/////////////////////////////////////////////////////////////////////////////
// Library support

#if !defined(_SFL_MFC_SUPPORT) && defined(_DEFINE_ATL_ROUTINES) && !defined(_SFLLIB)
#if !defined(_LIBFUNCTIONS_DEFINED)
#define _LIBFUNCTIONS_DEFINED
namespace stingray {
namespace foundation {

#if defined(_SFL_ATL_SUPPORT)
HINSTANCE __stdcall GetResourceHandle()
#if (_ATL_VER < 0x0700)
{return _Module.GetResourceInstance();}
#else
{return _AtlBaseModule.GetResourceInstance();}
#endif
#endif	// defined(_SFL_ATL_SUPPORT)

};
};


#endif	// defined(_LIBFUNCTIONS_DEFINED)

#else 
namespace stingray {
namespace foundation {

#if defined(_SFLDLL) && !defined(_SFL_MFC_SUPPORT)
	extern HINSTANCE _hinstDll;
#endif

// Just declare the symbol, it will be defined elsewhere
	extern HINSTANCE __stdcall GetResourceHandle();
};
};

#endif	// 

