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

// gxgmouse.h : header file
//

#ifndef _GXGMOUSE_H_
#define _GXGMOUSE_H_

#ifndef _GXIMOUSE_H_
#include "grid\gximouse.h"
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
// CGXGridMouseWheelPlugin window

class CGXGridMouseWheelPlugin : public CGXMouseWheelPlugin
{
// Construction
public:
	CGXGridMouseWheelPlugin(CGXGridCore* pGrid);

// Attributes
public:
	CGXGridCore* m_pGrid;

// Operations
public:

// Overrides
	virtual int OnIMouseGetZoom();
	virtual void OnIMouseSetZoom(int nZoom);

	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CGXGridMouseWheelPlugin)
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CGXGridMouseWheelPlugin();

	// Generated message map functions
protected:
	//{{AFX_MSG(CGXGridMouseWheelPlugin)
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////
// CGXGridIntelliMousePlugin window

class CGXGridIntelliMousePlugin : public CGXIntelliMousePlugin
{
// Construction
public:
	CGXGridIntelliMousePlugin(CGXGridCore* pGrid);

// Attributes
public:
	CGXGridCore* m_pGrid;

// Operations
public:

// Overrides
	virtual int OnIMouseGetZoom();
	virtual void OnIMouseSetZoom(int nZoom);
	virtual void OnIMouseVScroll(UINT nSBCode, UINT nScroll);
	virtual void OnIMouseHScroll(UINT nSBCode, UINT nScroll);

	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CGXGridIntelliMousePlugin)
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CGXGridIntelliMousePlugin();

	// Generated message map functions
protected:
	//{{AFX_MSG(CGXGridIntelliMousePlugin)
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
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


#endif //_GXGMOUSE_H_

