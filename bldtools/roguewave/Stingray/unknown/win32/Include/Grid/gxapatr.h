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
// Author: Daniel Jebaraj
//

// gxapatr.h : header file
//

#ifndef _GX_AP_ATR_H__
#define _GX_AP_ATR_H__

#include <afxtempl.h>
#include "grid\gxman.h"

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


// forward decl for CGXTabWndMgr

class CGXTabWndMgr;

// Your application class will inherit from this class or a class derived from this class. This class
// establishes the following essential links

// 1) The link between the frame that is used and the tab manager that is to be used. The relationship
// betwen the two can be established by overidding GetTabManager. This will return (by default) an instance
// of CGXTabWndMgr

// 2) The link betwen view, doc classes and the document template that is to be used for managing them. This relationship
// is established by the GetDoctemplate override. This function always needs to be overriden either in your application
// class or in your derived CGXAppAdapter class

class CGXAppAdapter
{
public:

// constructors / destructor
	CGXAppAdapter();
	~CGXAppAdapter();

// access
	virtual CGXTabWndMgr* GetTabManager(CRuntimeClass* pRClass, CDocument* pDocument);
	virtual void RemoveTabManager(CRuntimeClass* pRClass, CDocument* pDocument);

	virtual CDocTemplate* GetDocTemplate(CRuntimeClass* pViewClass, CRuntimeClass* pDocClass) = 0;
	virtual CDocTemplate* GetDocTemplate(CCreateContext* pContext);

	virtual CGXNodeManager<CGXTabWndMgr>* CreateTabWndHolder();

// implementation
protected:
	CGXNodeManager<CGXTabWndMgr>* m_pTabWndHolder;
};

//
// GridMFC extension DLL
// reset declaration context
//

#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

//
#endif 
