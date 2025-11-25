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
// Authors: Daniel Jebaraj, Stefan Hoenig
//

// gxttn.h : tooltips implementation


#ifndef _GXTTN_H_
#define _GXTTN_H_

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
// CGXToolTipCtrlProxy
//

class CGXToolTipCtrlProxy: public CGXNoToolTipCtrlProxy
{
public:
	CGXToolTipCtrlProxy(CGXGridCore* pGrid, CWnd* pParent);
	virtual ~CGXToolTipCtrlProxy();

	// Will be called from CGXGridCore::OnGridPreTranslateMessage
	virtual void RelayEvent(LPMSG lpMsg);

	// Will be called from CGXGridCore::PreTranslateMessage
	virtual BOOL OnMouseMove(UINT flags, CPoint pt);

	// Will be called from CGXGridCore::DoSize
	virtual void UpdateTipArea();

	// Reset tips 
	virtual void Reset();

	virtual BOOL InitToolTip();

// Attributes for tooltips
	CGXGridCore* m_pGrid;
	CWnd* m_pParent;
	CButton m_btnTtnHelper;
	ROWCOL  m_nTtnRowtip,
			m_nTtnColtip;
	CString m_strTtnText;
	CToolTipCtrl m_wndTtnToolTip;
};


/////////////////////////////////////////////////////////////////////////////
// Inline function declarations

#ifdef _GX_ENABLE_INLINES

// inlines

#endif

//
// GridMFC extension DLL
// reset declaration context
//

#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

//



#endif //_GXTTN_H_
