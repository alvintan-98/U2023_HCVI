/*************************************************************
** This is a part of the Objective Edit C++ class library.  **
** Copyright (C) 1999, 2002 Rogue Wave Software Inc.        **
** All rights reserved.                                     **
**                                                          **
** This source code is only intended as a supplement to the **
** Objective Edit Class Reference and related               **
** electronic documentation provided with the library.      **
** See these sources for detailed information regarding the **
** Objective Edit class library.                            **
*************************************************************/

#ifndef __SECEDITSCROLLBARWRAPPER_T_H__
#define __SECEDITSCROLLBARWRAPPER_T_H__

// Objective Edit Extension DLL
// Initialize declaration context
#ifdef _SECEDITDLL
	#undef AFX_DATA
	#define AFX_DATA SECEDIT_DATAEXT
#endif // _SECEDITDLL

/////////////////////////////
// AutoDuck tag block block for SECEditCtrlWrapper_T


// adinsert AutoDuck insertion point for SECEditCtrlWrapper_T

//@doc SECEditCtrlWrapper_T
//@mdata CRect  | SECEditCtrlWrapper_T | m_rcWindow | Cached client rect, 
// converted to screen coordinates.
//@comm This member is used to more intelligently invalidate the viewport
// during resizing operations.
//@xref <c SECEditCtrlWrapper_T>

//@doc SECEditCtrlWrapper_T
//@mfunc  | SECEditCtrlWrapper_T | SECEditCtrlWrapper_T | Constructor.
//@xref <c SECEditCtrlWrapper_T>

//@doc SECEditCtrlWrapper_T
//@mfunc BOOL | SECEditCtrlWrapper_T | DisplayFatThumbForSplitters |
// Determines if splitters are drawn with a fat thumb when
// not needed in splitters.
//@comm When a splitter window is displayed, scroll bars are drawn even
// if there isn't enough text to require a scroll bar.  The default behavior
// is to disable the scroll bar when it is not required.  This method will
// also allow the scroll bar size to be minimized when not required.
//@rdesc Returns non-zero if splitter scrollbars are drawn with a fat thumb 
// when scroll bars are not required; otherwise 0 to indicate that scrollbars
// used in splitters should be drawn with a minimal width when not required.
//@xref <c SECEditCtrlWrapper_T>


//@doc SECEditCtrlWrapper_T
//@class SECEditCtrlWrapper_T is a template class that combines
// a viewport with any CWnd derived class.  This template class
// is the base class of the <c SECEditCtrl> class.  It is also
// the base class for another template class, SECEditViewWrapper_T,
// which in turn is the base class for SECEditView.
//@xref <c SECEditCtrl> <c SECEditViewWrapper_T> <c SECEditView>
//@tcarg class | wnd_t | A CWnd-derived class.
//@tcarg class | vp_t | A SECEditViewport-derived class.
//@base public | wnd_t 
//@base public | vp_t
//@end
template<class wnd_t, class vp_t>
class SECEditCtrlWrapper_T : public wnd_t, public vp_t
{
public:

	//@access Construction / initialization

	//@cmember
	/* Default constructor. */
	SECEditCtrlWrapper_T()
	{
		// Initialize the CRect that caches the last window rect
		m_rcWindow = CRect(0, 0, 0, 0);

		m_bScrollMessage = FALSE;

		m_pDropTarget = NULL;
		m_bAutoDeleteDropTarget = TRUE;
	}

	//@cmember
	/* Destructor */
	~SECEditCtrlWrapper_T()
	{
		if(m_bAutoDeleteDropTarget && m_pDropTarget)
		{
			delete m_pDropTarget;
		}
	}

	//@cmember
	/* Creates the window and viewport. */
	virtual BOOL Create(LPCTSTR lpszClassName,
						LPCTSTR lpszWindowName,
						DWORD dwStyle,
						const RECT& rect,
						CWnd* pParentWnd,
						UINT nID,
						CCreateContext* pContext = NULL);

	//@cmember
	/* Sets up default viewport initialization. */
	virtual void OnInitialUpdate();

	//@cmember
	/* Called before the creation of the window. */
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);

	//@access Attributes

	//@cmember
	/* Casts this object to the base viewport class. */
	vp_t* GetViewport();

	//@cmember
	/* Retrieves the logical units per vertical scrollbar unit. */
	virtual int GetVertSBLogUnits();

	//@cmember
	/* Retrieves the logical units per horizontal scrollbar unit. */
	virtual int GetHorzSBLogUnits();

	//@cmember
	/* Tells the viewport the size of the viewport has changed */
	virtual void SetVirtualSize(int cx,int cy);

	//@access Message handling

	//@cmember
	/*  Filters window messages before they are dispatched. */
	virtual BOOL PreTranslateMessage(MSG* pMsg);

	//@cmember
	/* Forwards commands to the embedded viewport. */
	virtual BOOL OnCmdMsg(UINT nID, int nCode, void* pExtra, AFX_CMDHANDLERINFO* pHandlerInfo);

	//@cmember
	/* Forwards messages to the embedded viewport. */
	virtual BOOL OnWndMsg( UINT message, WPARAM wParam, LPARAM lParam, LRESULT* pResult );

	//cmember
	/* Prepares the device context for drawing*/
	//virtual void OnPrepareDC(CDC* pDC, CPrintInfo* pInfo = NULL);

	//@cmember
	/* Shows or hides the scrollbars. */
	virtual void RecalcScrollBars();

	//@cmember
	/* Called to determine whether scrolling is possible. */
	virtual BOOL OnScroll(UINT nScrollCode, UINT nPos, BOOL bDoScroll = TRUE);

	//@cmember
	/* Called when the user clicks the vertical scroll bar.  */
	afx_msg void OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);

	//@cmember
	/* Called when the user clicks the horizontal scroll bar. */
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);

	//@cmember
	/* Called when the window background needs erasing. */
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);

	//@cmember
	/* Called to repaint a portion of the window. */
	afx_msg void OnPaint();

	//@cmember
	/* Called when the window is resized. */
	afx_msg void OnSize(UINT nType, int cx, int cy);


	// Drag and Drop Handlers
	virtual DROPEFFECT OnDragEnter(COleDataObject* pDataObject, DWORD dwKeyState, CPoint point);
	virtual void OnDragLeave();
	virtual DROPEFFECT OnDragOver(COleDataObject* pDataObject, DWORD dwKeyState, CPoint point);
	virtual BOOL OnDrop(COleDataObject* pDataObject, DROPEFFECT dropEffect, CPoint point);

protected:
	//@access Protected members

	//@cmember
	/* Determines if splitters are drawn with a fat thumb when */
	/* not needed in splitters. */
	virtual BOOL DisplayFatThumbForSplitters() { return FALSE; }

	COleDropTarget* m_pDropTarget;
	BOOL m_bAutoDeleteDropTarget;

	virtual COleDropTarget* CreateDropTarget(BOOL& bAutoDelete)
	{
		bAutoDelete = TRUE;
		return new COleDropTarget;
	}

	virtual void RegisterDropTarget()
	{
		if(!m_pDropTarget)
		{
			m_pDropTarget = CreateDropTarget(m_bAutoDeleteDropTarget);
		}

		if(m_pDropTarget)
		{
			m_pDropTarget->Register(this);
		}
	}

	//@cmember
	/* Cached client rect, converted to screen coordinates. */
	CRect m_rcWindow;

	BOOL m_bScrollMessage;
};

//@doc SECEditCtrlWrapper_T
//@mfunc Sets the number of logical units for this viewport, and
// then shows or hides the scrollbars as necessary.
//@parm int | cx | The virtual width in logical units.
//@parm int | cy | The virtual height in logical units.
//@rdesc void
//@xref <c SECEditCtrlWrapper_T>
//@tcarg class | wnd_t | A CWnd-derived class.
//@tcarg class | vp_t | A SECEditViewport-derived class.
template<class wnd_t, class vp_t>
void SECEditCtrlWrapper_T<wnd_t, vp_t>::SetVirtualSize(int cx,int cy)
{
	vp_t::SetVirtualSize(cx, cy);
	RecalcScrollBars();
}

//@doc SECEditCtrlWrapper_T
//@mfunc Filters window messages before they are dispatched. 
//@rdesc Nonzero if the message was translated and should not be dispatched; 
// 0 if the message was not translated and should be dispatched.
//@parm MSG* | pMsg | Points to a MSG structure that contains the message 
// to process.
//@xref <c SECEditCtrlWrapper_T>
//@tcarg class | wnd_t | A CWnd-derived class.
//@tcarg class | vp_t | A SECEditViewport-derived class.
template<class wnd_t, class vp_t>
BOOL SECEditCtrlWrapper_T<wnd_t, vp_t>::PreTranslateMessage(MSG* pMsg) 
{
	sfl::MvcController* pCtlr = vp_t::GetController();
	if(pCtlr)
	{
		if(pCtlr->PreTranslateMessage(pMsg))
		{
			return TRUE;
		}
	}
		
	return wnd_t::PreTranslateMessage(pMsg);
}


//@doc SECEditCtrlWrapper_T
//@mfunc Forwards commands to the embedded viewport. 
//@comm Handling by the viewport can be overridden by adding default handling 
// inside the window class.
//@parm UINT | nID | Contains the command ID.
//@parm int | nCode | Identifies the command notification code.
//@parm void* | pExtra | Used according to the value of nCode.
//@parm AFX_CMDHANDLERINFO* | pHandlerInfo | If not NULL, OnCmdMsg 
// fills in the pTarget and pmf members of the pHandlerInfo structure 
// instead of dispatching the command. Typically, this parameter should be NULL.
//@rdesc Nonzero if the message is handled; otherwise 0.
//@xref <c SECEditCtrlWrapper_T>
//@tcarg class | wnd_t | A CWnd-derived class.
//@tcarg class | vp_t | A SECEditViewport-derived class.
template<class wnd_t, class vp_t>
void SECEditCtrlWrapper_T<wnd_t, vp_t>::RecalcScrollBars()
{
	if(!GetController())
	{
		return;
	}
	// This sets the current position of the scroll bars based
	// on the viewport

	// Overall size is based on GetVirtualSize, and
	// Position is based on GetBounds

	// We check these below to see if we are using the built in window
	// scroll bars, or some wrapper scrollbars
	CScrollBar* pVerticalScrollBar = GetScrollBarCtrl(SB_VERT);
	CScrollBar* pHorizontalScrollBar = GetScrollBarCtrl(SB_HORZ);

	CRect r = GetLogBounds();

	CSize szAll = GetVirtualSize();

	int nScrollMax;

	// nContentsHeight && nContentsWidth are in terms of
	// scroll units, which are 1 to every n Logical units,
	// as defined by GetVertSBLogUnits and GetHorzSBLogUnits
	int nContentsHeight = szAll.cy;
	int nContentsWidth = szAll.cx;
	// Adjust
	if(GetVertSBLogUnits() > 0)
	{
		nContentsHeight /= GetVertSBLogUnits();
	}

	if(GetHorzSBLogUnits() > 0)
	{
		nContentsWidth /= GetHorzSBLogUnits();
	}

	// Getting the height of the Client Area of the Window
	int cy = r.Height();
	int cx = r.Width();
	cx -= GetPS()->GetGutterWidth();

	// Adjust
	if(GetVertSBLogUnits() > 0)
	{
		cy /= GetVertSBLogUnits();
	}

	if(GetHorzSBLogUnits() > 0)
	{
		cx /= GetHorzSBLogUnits();
	}

	int nVertPageSize = cy;
	int nVertScrollPos = 0;
	if(r.top > 0)
	{
		nVertScrollPos = r.top / GetVertSBLogUnits();
	}

	int nHorzPageSize = cx;

	int nHorzScrollPos = 0;
	if(r.left > 0)
	{
		nHorzScrollPos = r.left / GetHorzSBLogUnits();
	}

	SCROLLINFO si;

	//////////////////////////////////////////////////////
	// Do the vertical Scroll Bar

	// Fix 002
	// If we don't have scroll bar style bits, and are using
	// the integral scroll bars, then skip the sb calcs
	if(pVerticalScrollBar || GetStyle() & WS_VSCROLL)
	{
		if(cy < nContentsHeight)
		{
			// Window is too small to show data, so we need
			// to synch/set up the vertical scroll bar
			nVertPageSize = cy;
			nScrollMax = nContentsHeight - 1;
		}
		else
		{
			// Data can all fit on one window.
			// Make a fat thumb that exactly fills the range
			// This will disable the scroll bar for regular windows
			// that have the SIF_DISABLENOSCROLL, or make them disappear.
			// Scroll bars on a dynamic CSplitterWnd can't disappear, so if
			// SIF_DISABLENOSCROLL is not specified, there will be a fat thumb
			// that fills the scroll bar, and if specified, the scroll bars will
			// be disabled if not necessary, except when they first come up,
			// unless they are specifically disabled.
			nScrollMax = cy;
			nVertPageSize = cy + 1;
			nVertScrollPos = 0;

			// If fat thumbs are enabled, do nothing, else
			// since all the data can fit on the screen and the SB is going away,
			// the top of the view needs to be logical point 0
			if(!DisplayFatThumbForSplitters())
			{
				CPoint ptLogOrigin = GetLogOrigin();
				// This check for 0 is a recursion guard
				if(ptLogOrigin.y != 0)
				{
					// Set the Scroll Position to 0
					// So this will command us to scroll there
					// The 2nd parameter to OnVScroll and OnHScroll is
					// ignored and the ScrollInfo retrieved from the scroll bars
					SetScrollPos(SB_VERT, 0, FALSE);
					OnVScroll(SB_THUMBPOSITION, 0, NULL);
				}
			}
		}

		ZeroMemory(&si, sizeof(SCROLLINFO));
		si.fMask = SIF_PAGE | SIF_RANGE | SIF_POS;

		// Always have the style SIF_DISABLENOSCROLL, because we want the SB to
		// be disabled and not to disappear, unless we want the fat thumb
		// for splitters like DevStudio has
		if((pVerticalScrollBar == NULL) || (pVerticalScrollBar && !DisplayFatThumbForSplitters()))
			si.fMask |= SIF_DISABLENOSCROLL;

		si.nMin = 0;
		si.nMax = nScrollMax;
		si.nPos = nVertScrollPos;
		si.nPage = nVertPageSize;

		SetScrollInfo(SB_VERT, &si, TRUE);

		if(pVerticalScrollBar && !DisplayFatThumbForSplitters())
		{
			// If we want a fat thumb for splitters, we leave this alone, 
			// and also don't set si.fMask |= SIF_DISABLENOSCROLL; above
			// otherwise, we disable the buttons if our page size
			// is greater than our range
			if((si.nMax - si.nMin) < (int)si.nPage)
				pVerticalScrollBar->EnableScrollBar(ESB_DISABLE_BOTH);
			else
				pVerticalScrollBar->EnableScrollBar();
		}
	}

	///////////////////////////////////////////////////////////////////
	// Do the Horizontal Scroll Bar
	// Fix 002
	// If we don't have scroll bar style bits, and are using
	// the integral scroll bars, then skip the sb calcs
	if(pHorizontalScrollBar || GetStyle() & WS_HSCROLL)
	{
		if(cx < nContentsWidth) // 99% of all cases
		{
			// Window is too small to show data, so we need
			// to synch/set up the horizontal scroll bar
			nScrollMax = nContentsWidth - 1;
			nHorzPageSize = cx;
		}
		else
		{
			// Data can all fit on one window.
			// Make a fat thumb that exactly fills the range
			// This will disable the scroll bar for regular windows
			// that have the SIF_DISABLENOSCROLL, or make them disappear.
			// Scroll bars on a dynamic CSplitterWnd can't disappear, so if
			// SIF_DISABLENOSCROLL is not specified, there will be a fat thumb
			// that fills the scroll bar, and if specified, the scroll bars will
			// be disabled if not necessary, except when they first come up,
			// unless they are specifically disabled.
			nScrollMax = cx;
			nHorzPageSize = cx + 1;
			nHorzScrollPos = 0;

			// If fat thumbs are enabled, do nothing, else
			// since all the data can fit on the screen and the SB is going away,
			// the top of the view needs to be logical point 0
			if(!DisplayFatThumbForSplitters())
			{
				CPoint ptLogOrigin = GetLogOrigin();
				// This check for 0 is a recursion guard
				if(ptLogOrigin.x != 0)
				{
					// Set the Scroll Position to 0
					// So this will command us to scroll there
					// The 2nd parameter to OnVScroll and OnHScroll is
					// ignored and the ScrollInfo retrieved from the scroll bars
					SetScrollPos(SB_HORZ, 0, FALSE);
					OnHScroll(SB_THUMBPOSITION, 0, NULL);
				}
			}
		}

		ZeroMemory(&si, sizeof(SCROLLINFO));
		si.fMask = SIF_PAGE | SIF_RANGE | SIF_POS;
		// Always have the style SIF_DISABLENOSCROLL, because we want the SB to
		// be disabled and not to disappear, unless we want the fat thumb
		// for splitters like DevStudio has
		if((pHorizontalScrollBar == NULL) || (pHorizontalScrollBar && !DisplayFatThumbForSplitters()))
			si.fMask |= SIF_DISABLENOSCROLL;

		si.nMin = 0;
		si.nMax = nScrollMax;
		si.nPos = nHorzScrollPos;
		si.nPage = nHorzPageSize;

		SetScrollInfo(SB_HORZ, &si, TRUE);

		if(pHorizontalScrollBar && !DisplayFatThumbForSplitters())
		{
			// If we want a fat thumb for splitters, we leave this alone, 
			// and also don't set si.fMask |= SIF_DISABLENOSCROLL; above
			// otherwise, we disable the buttons if our page size
			// is greater than our range
			if((si.nMax - si.nMin) < (int)si.nPage)
				pHorizontalScrollBar->EnableScrollBar(ESB_DISABLE_BOTH);
			else
				pHorizontalScrollBar->EnableScrollBar();
		}
	}
}

//@doc SECEditCtrlWrapper_T
//@mfunc  Called to determine whether scrolling is possible.
//@parm UINT | nScrollCode| A scroll-bar code that indicates the user’s scrolling request. 
//@parm UINT | nPos | Contains the current scroll-box position if the scroll-bar code is 
// SB_THUMBTRACK; otherwise it is not used. 
//@parm BOOL | bDoScroll | Determines whether you should actually do the specified scrolling 
// action. If TRUE, then scrolling should take place; if FALSE, then scrolling should not occur.
//@rdesc If bDoScroll is TRUE and the view was actually scrolled, then return nonzero; 
// otherwise 0. If bDoScroll is FALSE, then return the value that you would have 
// returned if bDoScroll were TRUE, even though you don’t actually do the scrolling.
//@xref <c SECEditCtrlWrapper_T> 
//@xref <mf SECEditCtrlWrapper_T::OnVScroll> <mf SECEditCtrlWrapper_T::OnHScroll>
//@tcarg class | wnd_t | A CWnd-derived class.
//@tcarg class | vp_t | A SECEditViewport-derived class.
template<class wnd_t, class vp_t>
BOOL SECEditCtrlWrapper_T<wnd_t, vp_t>::OnScroll(UINT nScrollCode, UINT nPos, BOOL bDoScroll) 
{
	BYTE HorzCode = LOBYTE(nScrollCode);
	BYTE VertCode = HIBYTE(nScrollCode);

	BOOL bScroll = FALSE;

	// Get some info from the viewport that we are wrapping
	// Get info in terms of max char widths and line heights
	CRect rcBounds = vp_t::GetLogBounds();

	CSize szAll = vp_t::GetVirtualSize();

	int nContentsHeight = szAll.cy;
	int nContentsWidth = szAll.cx;

	// Adjust
	if(GetVertSBLogUnits() > 0)
	{
		nContentsHeight /= GetVertSBLogUnits();
	}

	if(GetHorzSBLogUnits() > 0)
	{
		nContentsWidth /= GetHorzSBLogUnits();
	}

	// Getting the height of the Client Area of the Window
	int cy = rcBounds.Height();

	cy /= GetVertSBLogUnits();

	int nVertPageSize = cy;
	int nVertScrollPos = 0;

	if(rcBounds.top > 0)
	{
		nVertScrollPos = rcBounds.top / GetVertSBLogUnits();
	}

	// Getting the height of the Client Area of the Window
	int cx = rcBounds.Width();

	// Adjust to char sizes
	cx /= GetHorzSBLogUnits();

	int nHorzScrollPos = 0;

	if(rcBounds.left > 0)
	{
		nHorzScrollPos = rcBounds.left / GetHorzSBLogUnits();
	}

	switch(HorzCode)
	{
	case SB_LINEUP:
		bScroll = (nHorzScrollPos > 0);
		if(bDoScroll && bScroll)
			OnHScroll(HorzCode, nPos, NULL);
		break;

	case SB_LINEDOWN:
		bScroll = (nHorzScrollPos < nContentsWidth);
		if(bDoScroll && bScroll)
			OnHScroll(HorzCode, nPos, NULL);
		break;
	}

	switch(VertCode)
	{
	case SB_LINEUP:
		bScroll = (nVertScrollPos > 0);
		if(bDoScroll && bScroll)
			OnVScroll(VertCode, nPos, NULL);
		break;

	case SB_LINEDOWN:
		bScroll = (nVertScrollPos < nContentsHeight - nVertPageSize);
		if(bDoScroll && bScroll)
			OnVScroll(VertCode, nPos, NULL);
		break;
	}

	return bScroll;
}

//@doc SECEditCtrlWrapper_T
//@mfunc  Called when when the user clicks the window’s vertical scroll bar. 
//@parm UINT | nSBCode | A scroll-bar code that indicates the user’s scrolling request. 
//This parameter can be one of the following:<nl> 
// SB_LEFT          <tab>Scroll to far left.<nl>
// SB_ENDSCROLL     <tab>End scroll.<nl>
// SB_LINELEFT      <tab>Scroll left.<nl>
// SB_LINERIGHT     <tab>Scroll right.<nl>
// SB_PAGELEFT      <tab>Scroll one page left.<nl>
// SB_PAGERIGHT     <tab>Scroll one page right.<nl>
// SB_RIGHT         <tab>Scroll to far right.<nl>
// SB_THUMBPOSITION <tab>Scroll to absolute position. The current position is 
// specified by the nPos parameter.<nl>
//SB_THUMBTRACK    <tab>Drag scroll box to specified position. The current 
// position is specified by the nPos parameter.
//@parm UINT | nPos | Contains the current scroll-box position if the scroll-bar code is 
// SB_THUMBTRACK; otherwise it is not used. 
//@parm CScrollBar* | pScrollBar | If the scroll message came from a scroll-bar control, 
// contains a pointer to the control. If the user clicked a window’s scroll bar, this 
// parameter is NULL. The pointer may be temporary and should not be stored for later use.
//@rdesc void
//@xref <c SECEditCtrlWrapper_T> <mf SECEditCtrlWrapper_T::OnHScroll>
//@tcarg class | wnd_t | A CWnd-derived class.
//@tcarg class | vp_t | A SECEditViewport-derived class.
template<class wnd_t, class vp_t>
void SECEditCtrlWrapper_T<wnd_t, vp_t>::OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	UNUSED_ALWAYS(pScrollBar);
	// Allow 32 bit Scrolling (although that is a lot of lines...)
	SCROLLINFO si;
	GetScrollInfo(SB_VERT, &si);

	if(nSBCode == SB_THUMBTRACK)
		nPos = si.nTrackPos;
	else
		nPos = si.nPos;

	// Get some info from the viewport that we are wrapping
	// Get info in terms of char widths and line heights
	CRect rcBounds = vp_t::GetLogBounds();

	CSize szAll = vp_t::GetVirtualSize();

	int nContentsHeight = szAll.cy;
	ASSERT(nContentsHeight % GetVertSBLogUnits() == 0);

	// Adjust
	if(GetVertSBLogUnits() > 0)
	{
		nContentsHeight /= GetVertSBLogUnits();
	}


	// Getting the height of the Client Area of the Window
	int cy = rcBounds.Height();

	cy /= GetVertSBLogUnits();

	int nVertPageSize = cy;
	int nVertScrollPos = 0;

	if(rcBounds.top > 0)
	{
		nVertScrollPos = rcBounds.top / GetVertSBLogUnits();
	}

	///////////////////////////////////////////

    int nDelta;

    int nMaxPos = nContentsHeight - nVertPageSize;

    switch (nSBCode) 
	{

    case SB_LINEUP:
        if(nVertScrollPos <= 0)
            return;
        nDelta = -1;
        break;

    case SB_PAGEUP:
        if(nVertScrollPos <= 0)
            return;
        nDelta = -(min(nVertPageSize, nVertScrollPos));
        break;

	case SB_THUMBTRACK:
    case SB_THUMBPOSITION:
        nDelta = (int)nPos - nVertScrollPos;
        break;

    case SB_PAGEDOWN:
        if(nVertScrollPos >= nMaxPos)
            return;
        nDelta = min(nVertPageSize, nMaxPos - nVertScrollPos);
        break;

    case SB_LINEDOWN:
        if(nVertScrollPos >= nMaxPos)
            return;
        nDelta = 1;
        break;

    default: // Ignore other scroll bar messages
        return;
    }


	// Make sure that we are going in even line increments
	if(nDelta != 0) // Only update if we have moved, default should catch this
	{
		// Should already be in line and char increments
		//nDelta = (int(nDelta / m_nLineHeight)) * m_nLineHeight;


		nVertScrollPos += nDelta;

		SetScrollPos(SB_VERT, nVertScrollPos, TRUE);

		m_bScrollMessage = TRUE;
		vp_t::OffsetLogOrigin(0, nDelta * GetVertSBLogUnits());
		m_bScrollMessage = FALSE;

		// This will Invalidate just the new exposed portion
		ScrollWindow(0, -nDelta * GetVertSBLogUnits());
		// update now, because if we are in a splitter, it won't
		// keep up otherwise
		UpdateWindow();
	}
}

//@doc SECEditCtrlWrapper_T
//@mfunc  Called when when the user clicks the viewport's horizontal scroll bar. 
//@parm UINT | nSBCode | A scroll-bar code that indicates the user’s scrolling request. 
//This parameter can be one of the following:<nl> 
// SB_LEFT          <tab>Scroll to far left.<nl>
// SB_ENDSCROLL     <tab>End scroll.<nl>
// SB_LINELEFT      <tab>Scroll left.<nl>
// SB_LINERIGHT     <tab>Scroll right.<nl>
// SB_PAGELEFT      <tab>Scroll one page left.<nl>
// SB_PAGERIGHT     <tab>Scroll one page right.<nl>
// SB_RIGHT         <tab>Scroll to far right.<nl>
// SB_THUMBPOSITION <tab>Scroll to absolute position. The current position is 
// specified by the nPos parameter.<nl>
//SB_THUMBTRACK    <tab>Drag scroll box to specified position. The current 
// position is specified by the nPos parameter.
////@parm UINT | nPos | Contains the current scroll-box position if the scroll-bar code is 
// SB_THUMBTRACK; otherwise it is not used. 
//@parm CScrollBar* | pScrollBar | If the scroll message came from a scroll-bar control, 
// contains a pointer to the control. If the user clicked a window’s scroll bar, this 
// parameter is NULL. The pointer may be temporary and should not be stored for later use.
//@rdesc void
//@xref <c SECEditCtrlWrapper_T> <mf SECEditCtrlWrapper_T::OnVScroll>
//@tcarg class | wnd_t | A CWnd-derived class.
//@tcarg class | vp_t | A SECEditViewport-derived class.
template<class wnd_t, class vp_t>
void SECEditCtrlWrapper_T<wnd_t, vp_t>::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	UNUSED_ALWAYS(pScrollBar);

	// Allow 32 bit Scrolling
	SCROLLINFO si;
	GetScrollInfo(SB_HORZ, &si);

	if(nSBCode == SB_THUMBTRACK)
		nPos = si.nTrackPos;
	else
		nPos = si.nPos;


	// Get some info from the viewport that we are wrapping
	// Get info in terms of char widths and line heights
	CRect rcBounds = vp_t::GetLogBounds();

	CSize szAll = vp_t::GetVirtualSize();

	int nContentsWidth = szAll.cx;


	if(GetHorzSBLogUnits() > 0)
	{
		nContentsWidth /= GetHorzSBLogUnits();
	}

	// Getting the height of the Client Area of the Window
	int cx = rcBounds.Width();
	cx -= GetPS()->GetGutterWidth();

	// Adjust to char sizes
	cx /= GetHorzSBLogUnits();

	int nHorzPageSize = cx;
	int nHorzScrollPos = 0;

	if(rcBounds.left > 0)
	{
		nHorzScrollPos = rcBounds.left / GetHorzSBLogUnits();
	}


    int nDelta;

    int nMaxPos = nContentsWidth - nHorzPageSize;

    switch (nSBCode) 
	{

    case SB_LINELEFT:
        if(nHorzScrollPos <= 0)
            return;
        nDelta = -1;
        break;

    case SB_PAGELEFT:
        if(nHorzScrollPos <= 0)
            return;
        nDelta = -(min(nHorzPageSize, nHorzScrollPos));
        break;

	case SB_THUMBTRACK:
    case SB_THUMBPOSITION:
        nDelta = (int)nPos - nHorzScrollPos;
        break;

    case SB_PAGERIGHT:
        if(nHorzScrollPos >= nMaxPos)
            return;
        nDelta = min(nHorzPageSize, nMaxPos - nHorzScrollPos);
        break;

    case SB_LINERIGHT:
        if(nHorzScrollPos >= nMaxPos)
            return;
        nDelta = 1;
        break;

    default: // Ignore other scroll bar messages
        return;
    }


	if(nDelta != 0)
	{
		nHorzScrollPos += nDelta;

		SetScrollPos(SB_HORZ, nHorzScrollPos, TRUE);

		m_bScrollMessage = TRUE;
		OffsetLogOrigin(nDelta * GetHorzSBLogUnits(), 0);
		m_bScrollMessage = FALSE;

		CRect rcClient;
		wnd_t::GetClientRect(&rcClient);
		rcClient.DeflateRect(GetPS()->GetGutterWidth(), 0, 0, 0);
		ScrollWindow(-nDelta * GetHorzSBLogUnits(), 0, NULL, &rcClient);
		// Let caret know it has moved
		GetSECEditController()->UpdateCaretPos();
		wnd_t::UpdateWindow();
	}
}

//@doc SECEditCtrlWrapper_T
//@mfunc Retrieves the logical units per vertical scrollbar unit.
//@rdesc The number of logical units per vertical scrollbar unit.
// The default value returned is the number of logical units for a 
// single line of text (based on the current font).
//@xref <c SECEditCtrlWrapper_T>
//@tcarg class | wnd_t | A CWnd-derived class.
//@tcarg class | vp_t | A SECEditViewport-derived class.
template<class wnd_t, class vp_t>
int SECEditCtrlWrapper_T<wnd_t, vp_t>::GetVertSBLogUnits()
{
	SECEditFontInfo* pFontInfo = GetFontInfo();
	if(pFontInfo)
	{
		return pFontInfo->GetLineHeight();
	}
	else
	{
		return 0;
	}
}

//@doc SECEditCtrlWrapper_T
//@mfunc Retrieves the logical units per horizontal scrollbar unit.
//@rdesc The number of logical units per horizontal scrollbar unit.
// The default value returned is the number of logical units for a 
// single character of text (based on the average character width of
// the current font).
//@xref <c SECEditCtrlWrapper_T>
//@tcarg class | wnd_t | A CWnd-derived class.
//@tcarg class | vp_t | A SECEditViewport-derived class.
template<class wnd_t, class vp_t>
int SECEditCtrlWrapper_T<wnd_t, vp_t>::GetHorzSBLogUnits()
{
	SECEditFontInfo* pFontInfo = GetFontInfo();
	if(pFontInfo)
	{
		return pFontInfo->GetCharWidth();
	}
	else
	{
		return 0;
	}
}

//@doc SECEditCtrlWrapper_T
//@mfunc Forwards commands to the embedded viewport. 
//@comm Handling by the viewport can be overridden by adding default handling 
// inside the window class.
//@parm UINT | nID | Contains the command ID.
//@parm int | nCode | Identifies the command notification code.
//@parm void* | pExtra | Used according to the value of nCode.
//@parm AFX_CMDHANDLERINFO* | pHandlerInfo | If not NULL, OnCmdMsg 
// fills in the pTarget and pmf members of the pHandlerInfo structure 
// instead of dispatching the command. Typically, this parameter should be NULL.
//@rdesc Nonzero if the message is handled; otherwise 0.
//@xref <c SECEditCtrlWrapper_T>
//@tcarg class | wnd_t | A CWnd-derived class.
//@tcarg class | vp_t | A SECEditViewport-derived class.
template<class wnd_t, class vp_t>
int SECEditCtrlWrapper_T<wnd_t, vp_t>::OnCmdMsg(UINT nID, int nCode, void* pExtra, AFX_CMDHANDLERINFO* pHandlerInfo) 
{
	// First pump through normal channels. This allows you to override
	// the components' default handling inside the view class.
	if(wnd_t::OnCmdMsg(nID, nCode, pExtra, pHandlerInfo))
		return TRUE;

	// Then pump through the visual component
	return vp_t::OnCmdMsg(nID, nCode, pExtra, pHandlerInfo);
}

//@doc SECEditCtrlWrapper_T
//@mfunc Forwards messages to the embedded viewport.
//@comm If the message is not handled by the viewport, it is routed to the
// window class. 
//@parm UINT | message | Specifies the message to be sent.
//@parm WPARAM | wParam | Specifies additional message-dependent information.
//@parm LPARAM | lParam | Specifies additional message-dependent information.
//@parm LRESULT | *pResult | The return value of WindowProc. Depends on the 
// message; may be NULL.
//@rdesc Nonzero if the message is handled; otherwise 0.
//@xref <c SECEditCtrlWrapper_T>
//@tcarg class | wnd_t | A CWnd-derived class.
//@tcarg class | vp_t | A SECEditViewport-derived class.
template<class wnd_t, class vp_t>
BOOL SECEditCtrlWrapper_T<wnd_t, vp_t>::OnWndMsg(UINT message, WPARAM wParam, LPARAM lParam, LRESULT *pResult)
{
	// Give the viewport a chance to route the message to a controller.
	if(vp_t::OnWndMsg(message, wParam, lParam, pResult))
	{
		return TRUE;
	}

	return wnd_t::OnWndMsg(message, wParam, lParam, pResult);
}


//@doc SECEditCtrlWrapper_T
//@mfunc Creates the window and viewport.
//@rdesc Nonzero if successful; otherwise 0.
//@parm LPCTSTR | lpszClassName | Points to a null-terminated character 
// string that names the Windows class (a WNDCLASS structure). The class 
// name can be any name registered with the global AfxRegisterWndClass 
// function or any of the predefined control-class names. If NULL, uses 
// the default CWnd attributes.
//@parm LPCTSTR | lpszWindowName | Points to a null-terminated character 
// string that contains the window name.
//@parm DWORD | dwStyle | Specifies the window style attributes.  
// WS_POPUP cannot be used. 
//@parm const RECT& | rect | The size and position of the window, in client 
// coordinates of pParentWnd.
//@parm CWnd* | pParentWnd | The parent window.
//@parm UINT | nID | The ID of the child window.
//@parm CCreateContext* | pContext | The create context of the window.
//@comm You construct a child window in two steps. First, call the constructor, 
// which constructs the CWnd object. Then call Create, which creates the Windows 
// child window and attaches it to CWnd. Create initializes the window’s class name 
// and window name and registers values for its style, parent, and ID.
//@xref <c SECEditCtrlWrapper_T>
//@tcarg class | wnd_t | A CWnd-derived class.
//@tcarg class | vp_t | A SECEditViewport-derived class.
template<class wnd_t, class vp_t>
BOOL SECEditCtrlWrapper_T<wnd_t, vp_t>::Create(LPCTSTR lpszClassName,
										  LPCTSTR lpszWindowName,
										  DWORD dwStyle,
										  const RECT& rect,
										  CWnd* pParentWnd,
										  UINT nID,
										  CCreateContext* pContext)
{
	m_pWnd = this;
	SetContainer(NULL);

	BOOL bSuccess = wnd_t::Create(lpszClassName,
								  lpszWindowName,
								  dwStyle,
								  rect,
								  pParentWnd,
								  nID,
								  pContext);


	if (bSuccess)
	{
		bSuccess = vp_t::Create(this, NULL);

		if (bSuccess && m_pCtlr != NULL)
		{
			// Make sure model is set on controller, because model
			// may have been assigned to this viewport before
			// the controller was created.
			m_pCtlr->SetModel(m_pModel);
		}
	}

	return bSuccess;
}

 
//@doc SECEditCtrlWrapper_T
//@mfunc Casts this object to its base viewport class.
//@rdesc A pointer to this object statically cast to the viewport class.
//@xref <c SECEditCtrlWrapper_T>
//@tcarg class | wnd_t | A CWnd-derived class.
//@tcarg class | vp_t | A SECEditViewport-derived class.
template<class wnd_t, class vp_t>
vp_t* SECEditCtrlWrapper_T<wnd_t, vp_t>::GetViewport()
{
	return static_cast<vp_t*>(this);
}

//@doc SECEditCtrlWrapper_T
//@mfunc Sets up default viewport initialization.
//@comm Called after the viewport is first attached to the window, but before 
// the viewport is initially displayed. Override this function to perform 
// any one-time initialization that is required by the viewport. 
//@rdesc void
//@xref <c SECEditCtrlWrapper_T>
//@tcarg class | wnd_t | A CWnd-derived class.
//@tcarg class | vp_t | A SECEditViewport-derived class.
template<class wnd_t, class vp_t>
void SECEditCtrlWrapper_T<wnd_t, vp_t>::OnInitialUpdate()
{
	// viewport initialization
	CRect r;
	GetClientRect(&r);
	vp_t::SetSize(r.Size());
	vp_t::OnInitialUpdate();

	RecalcScrollBars();
}

//@doc SECEditCtrlWrapper_T
//@mfunc Called before the creation of the window.
//@comm This method modifies the window class such that it requires
// the CS_DBLCLKS style and the I-beam cursor.
//@xref <c SECEditCtrlWrapper_T>
//@tcarg class | wnd_t | A CWnd-derived class.
//@tcarg class | vp_t | A SECEditViewport-derived class.
template<class wnd_t, class vp_t>
BOOL SECEditCtrlWrapper_T<wnd_t, vp_t>::PreCreateWindow(CREATESTRUCT& cs) 
{
	HCURSOR hCursor = ::LoadCursor(NULL, IDC_IBEAM);
	ASSERT(hCursor);
	// We need only the CS_DBLCLKS and the I-beam cursor
	cs.lpszClass = AfxRegisterWndClass(CS_DBLCLKS, hCursor);
	
	return wnd_t::PreCreateWindow(cs);
}

//@doc SECEditCtrlWrapper_T
//@mfunc Called when the window needs erasing.
//@comm This method does nothing, since the viewport performs all drawing.
//@parm CDC* | pDC | 
//@xref <c SECEditCtrlWrapper_T> <mf SECEditCtrlWrapper::OnPaint>
//@tcarg class | wnd_t | A CWnd-derived class.
//@tcarg class | vp_t | A SECEditViewport-derived class.
template<class wnd_t, class vp_t> 
BOOL SECEditCtrlWrapper_T<wnd_t, vp_t>::OnEraseBkgnd(CDC* pDC) 
{
	// Do Nothing, since the viewport will do all drawing
	UNUSED_ALWAYS(pDC);
	return TRUE;
}

template<class wnd_t, class vp_t>
DROPEFFECT SECEditCtrlWrapper_T<wnd_t, vp_t>::OnDragEnter(COleDataObject* pDataObject, DWORD dwKeyState, CPoint point) 
{
	SECEditController* pCtlr = static_cast<SECEditController*>(GetController());
	ASSERT(pCtlr);
	return pCtlr->OnDragEnter(pDataObject, dwKeyState, point);
}

template<class wnd_t, class vp_t>
void SECEditCtrlWrapper_T<wnd_t, vp_t>::OnDragLeave() 
{
	SECEditController* pCtlr = static_cast<SECEditController*>(GetController());
	ASSERT(pCtlr);
	pCtlr->OnDragLeave();
}

template<class wnd_t, class vp_t>
DROPEFFECT SECEditCtrlWrapper_T<wnd_t, vp_t>::OnDragOver(COleDataObject* pDataObject, DWORD dwKeyState, CPoint point) 
{
	SECEditController* pCtlr = static_cast<SECEditController*>(GetController());
	ASSERT(pCtlr);
	return pCtlr->OnDragOver(pDataObject, dwKeyState, point);
}

template<class wnd_t, class vp_t>
BOOL SECEditCtrlWrapper_T<wnd_t, vp_t>::OnDrop(COleDataObject* pDataObject, DROPEFFECT dropEffect, CPoint point) 
{
	SECEditController* pCtlr = static_cast<SECEditController*>(GetController());
	ASSERT(pCtlr);
	return pCtlr->OnDrop(pDataObject, dropEffect, point);
}

//@doc SECEditCtrlWrapper_T
//@mfunc Called to repaint a portion of the window.
//@comm This method calls the Draw method to allow the 
// viewport to perform the necessary drawing.
//@xref <c SECEditCtrlWrapper_T> <mf SECEditCtrlWrapper_T::OnEraseBkgnd>
//@tcarg class | wnd_t | A CWnd-derived class.
//@tcarg class | vp_t | A SECEditViewport-derived class.
template<class wnd_t, class vp_t> 
void SECEditCtrlWrapper_T<wnd_t, vp_t>::OnPaint() 
{
	CPaintDC dc(this); // device context for painting

	Draw(&dc);
}

//@doc SECEditCtrlWrapper_T
//@mfunc Called after the window’s size has changed. 
//@comm This method invalidates the entire window and then selectively
// revalidates the portions of the window that remain visible by
// using a cached window rect.
//@xref <c SECEditCtrlWrapper_T> <mf SECEditCtrlWrapper_T::OnPaint>
//@tcarg class | wnd_t | A CWnd-derived class.
//@tcarg class | vp_t | A SECEditViewport-derived class.
template<class wnd_t, class vp_t>
void SECEditCtrlWrapper_T<wnd_t, vp_t>::OnSize(UINT nType, int cx, int cy) 
{
	// This works if we have smart resizing turned on
	// to turn on smart resizing, the container of this window
	// must not have the CS_VREDRAW and CS_HREDRAW window class
	// attributes.
	// For MFC apps, turn this off like this:
	/*
	BOOL CChildFrame::PreCreateWindow(CREATESTRUCT& cs)
	{
		// No auto-invalidate on resize
		cs.lpszClass = AfxRegisterWndClass(NULL,
										   NULL,
										   NULL,   // Your resource ID in LoadIcon
										   AfxGetApp()->LoadIcon(IDR_YOUR_DOC_TYPE));

		return CMDIChildWnd::PreCreateWindow(cs);
	}
	*/

	wnd_t::UpdateWindow();

	wnd_t::OnSize(nType, cx, cy);

	if(GetModel())
	{
		SetSize(cx, cy);
		SetLogSize(cx, cy);

		RecalcScrollBars();
	}

	// Validate the entire client rect
	wnd_t::ValidateRect(NULL);

	// Get the client rect
	CRect rcClient;
	wnd_t::GetClientRect(&rcClient);

	// Take the cached rect, and convert it back to client
	// coordinates
	wnd_t::ScreenToClient(&m_rcWindow);

	// We only need to have the newly exposed portion of the window
	// Invalidated. If the top left point of the window has moved, then
	// we need to invalidate all
	if(rcClient.TopLeft() == m_rcWindow.TopLeft())
	{
		CRgn rgnPrev;
		CRgn rgnNew;
		
		if((!rgnPrev.CreateRectRgn(m_rcWindow.left, m_rcWindow.top, m_rcWindow.right, m_rcWindow.bottom) ||
			!rgnNew.CreateRectRgn(rcClient.left, rcClient.top, rcClient.right, rcClient.bottom) ||
			ERROR == rgnNew.CombineRgn(&rgnPrev, &rgnNew, RGN_XOR)))
		{
			// Couldn't get the region
			wnd_t::Invalidate();
		}
		else
		{
			wnd_t::InvalidateRgn(&rgnNew);
		}
	}
	else
	{
		// Invalidate the whole window since the top-left
		// point moved
		wnd_t::Invalidate();
	}

	wnd_t::UpdateWindow();

	// Cache the current client rect which has been converted to
	// screen coordinates so we can check the top-left point next time
	wnd_t::ClientToScreen(&rcClient);
	m_rcWindow = rcClient;
}

/////////////////////////////
// AutoDuck tag block block for SECEditViewWrapper_T

// adinsert AutoDuck insertion point for SECEditViewWrapper_T

//@doc SECEditViewWrapper_T
//@mfunc  | SECEditViewWrapper_T | SECEditViewWrapper_T | Constructor.
//@xref <c SECEditViewWrapper_T>


//@doc SECEditViewWrapper_T
//@class SECEditViewWrapper_T is a template class that combines
// a viewport with a CView derived class.  This template class
// is the base class of the <c SECEditView> class.  For embedding
// other types of windows, the <c SECEditCtrlWrapper_T> class should
// be used, which is the base class of the <c SECEditCtrl> class.
//@xref <c SECEditView>
//@tcarg class | wnd_t | A CView-derived class.
//@tcarg class | vp_t | A SECEditViewport-derived class.
//@base public | wnd_t
//@base public | vp_t
template<class wnd_t, class vp_t>
class SECEditViewWrapper_T : public SECEditCtrlWrapper_T<wnd_t, vp_t>
{
	//@access Construction
public:
	//@cmember
	/* Constructor */
	SECEditViewWrapper_T() {};

	//@cmember
	/* Sets up default viewport initialization. */
	virtual void OnInitialUpdate();

	//@cmember
	/* Called to render an image of the document.  */
	virtual void OnDraw(CDC* pDC);
};

//@doc SECEditViewWrapper_T
//@mfunc Sets up default viewport initialization.
//@comm Called after the viewport is first attached to the view, but before 
// the viewport is initially displayed. Override this function to perform 
// any one-time initialization that is required by the viewport. This method
// also OnInitialUpdate() on the view before calling the base class.
//@rdesc void
//@xref <c SECEditViewWrapper_T> <mf SECEditCtrlWrapper_T::OnInitialUpdate>
//@tcarg class | wnd_t | A CView-derived class.
//@tcarg class | vp_t | A SECEditViewport-derived class.
template<class wnd_t, class vp_t>
void SECEditViewWrapper_T<wnd_t, vp_t>::OnInitialUpdate()
{
	// This wrapper is only for CView and derivatives
	ASSERT(((CObject*)this)->IsKindOf(RUNTIME_CLASS(CView)));

	// Call the wnd_t::OnInitialUpdate
	wnd_t::OnInitialUpdate();

	// Now call the base class
	SECEditCtrlWrapper_T<wnd_t, vp_t>::OnInitialUpdate();
}

//@doc SECEditViewWrapper_T
//@mfunc Called to render an image of the document.
//@comm This method does not perform any actions.  All drawing is peformed
// by the base class <mf SECEditCtrlWrapper_T::OnPaint> handler; however,
// CView::OnDraw() is a pure virtual method and therefore which must be 
// implemented.
//@rdesc void
//@xref <c SECEditViewWrapper_T> <mf SECEditCtrlWrapper_T::OnInitialUpdate>
//@tcarg class | wnd_t | A CView-derived class.
//@tcarg class | vp_t | A SECEditViewport-derived class.
template<class wnd_t, class vp_t>
void SECEditViewWrapper_T<wnd_t, vp_t>::OnDraw(CDC* pDC)
{
	UNUSED_ALWAYS(pDC);

	// This is handled by the base class handling WM_PAINT
	// But OnDraw is a pure virtual function that we must implement
}

// Objective Edit Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA

#endif //__SECEDITSCROLLBARWRAPPER_T_H__
