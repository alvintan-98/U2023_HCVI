///////////////////////////////////////////////////////////////////////////////
// Stingray Software Extension Classes
// Copyright © 1999, 2002 Rogue Wave Software Inc.  
// All rights reserved.
//
// This source code is only intended as a supplement to
// the Objective Toolkit Class Reference and related
// electronic documentation provided with the library.
// See these sources for detailed information regarding
// the Objective Toolkit product.
//


#ifndef _SEL_TRACKER_H
#define _SEL_TRACKER_H

//
// SEC Extension DLL
// Initialize declaration context
//
#ifdef _SECDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA    SEC_DATAEXT
#endif //_SECDLL

class SECASelTracker : public CRectTracker
{
public:
	SECASelTracker(SECASelection &sel, SECACtrlItem *pOrigItem,
					  SECScriptHostView	*pView)
	: m_selection(sel),  m_pView(pView), m_fInitilized(FALSE),
	  m_pOriginalItem(pOrigItem) {}

	enum SelectionTrackerStyleFlags
	{
		hatchInside1 = hatchInside,
		selectedItem = 64
	};

	void SetGridSnap(BOOL fSnap, int xStep, int yStep)
												{ m_fSnap = fSnap;
												  m_xStep = xStep;
												  m_yStep = yStep; }								 
	CRect SnapRect(const LPRECT lpRect);

	virtual void DrawTrackerRect(LPCRECT lpRect, CWnd* pWndClipTo,
								 CDC* pDC, CWnd* pWnd);
	  
	virtual void AdjustRect(int nHandle, LPRECT lpRect);

	void Draw(CDC* pDC) const;

protected:
	int SnapX(int nValue);
	int SnapY(int nValue);

	SECASelection		&m_selection;
	SECScriptHostView	*m_pView;
	SECACtrlItem		*m_pOriginalItem;
	BOOL			 m_fInitilized;
	CRect			 m_startRect;
	int				 m_xStep; 
	int				 m_yStep;
	BOOL			 m_fSnap;
};

//
// SEC Extension DLL
// Reset declaration context
//

#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif
