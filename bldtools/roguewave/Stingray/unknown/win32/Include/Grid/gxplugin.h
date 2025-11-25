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

//
// gxplugin.h : interface of the CGXPluginComponent class

#ifndef _GXPLUGIN_H_
#define _GXPLUGIN_H_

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

class CGXPluginComponent: public CWnd
{
	DECLARE_DYNAMIC(CGXPluginComponent);

public:
	CGXPluginComponent();
	virtual BOOL PlugIn(CWnd* pParentWnd);
	virtual ~CGXPluginComponent();

public:
	// Attributes 
	// Reserved for later usage with a PluginManager
	BOOL m_bSkipOtherPlugins;	// set this TRUE from within your message handler
								// if no other plugins should be called	for this message
	BOOL m_bExitMesssage;		// set this TRUE from within your message handler        
								// if no other plugins and also not the default window message 
								// should be called

// Generated message map functions
protected:
	//{{AFX_MSG(CGXPluginComponent)
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

public:
	// for processing Windows messages
	BOOL HandleMessage(UINT message, WPARAM wParam, LPARAM lParam, LRESULT* pResult);

protected:
	// for handling default processing
	virtual LRESULT DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam);

#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif
};

#define CGXPlugInComponent CGXPluginComponent	// for backward compatibility

//
// GridMFC extension DLL
// reset declaration context
//

#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

//

#endif //_GXPLUGIN_H_
