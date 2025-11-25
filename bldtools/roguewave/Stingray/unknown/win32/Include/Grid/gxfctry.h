// This is a part of the Objective Grid C++ Library.
// Copyright (C) 1999, 2002 Rogue Wave Software Inc.
// All rights reserved.
//
// This source code is only intended as a supplement to
// the Objective Grid Classes Reference and related
// electronic documentation provided with the library.
// See these sources for detailed information regarding
// the Objective Grid product.
//
// Author: Stefan Hoenig
//

// gxfctry.h : interface of CGXControlFactory 


#ifndef _GXFCTRY_H_
#define _GXFCTRY_H_

#ifndef _GXABSTR_H_
#include "grid\gxabstr.h"
#endif

//
// GridMFC Extension DLL
// initialize declaration context
//

#ifdef _GXDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA    GX_DATAEXT
#endif

/////////////////////////////////////////////////////////////////////////////
// Control Factory

// default implementation (knows all control classes and will
// therefore force your application to be linked with all control classes)

class CGXControlFactory: public CGXAbstractControlFactory
{
public:
	virtual CGXControl* CreateControl(UINT nID, CGXGridCore* pGrid);
	virtual void RegisterAllControls(CGXStylesMap* pStylesMap);
	virtual void RegisterAllUserAttributes(CGXStylesMap* pStylesMap);
	virtual void InitializeGridComponents(CGXGridCore* pGrid);
	virtual void InitializeApplicationComponents();
	virtual void RegisterWndClasses(HINSTANCE hResource);
	virtual void UnregisterWndClasses(HINSTANCE hResource);
};


/////////////////////////////////////////////////////////////////////////////

//
// GridMFC extension DLL
// reset declaration context
//

#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

//

#endif //_GXFCTRY_H_
