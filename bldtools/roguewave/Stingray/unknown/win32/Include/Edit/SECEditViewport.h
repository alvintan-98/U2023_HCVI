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

#ifndef __SECEDITVIEWPORT_H__
#define __SECEDITVIEWPORT_H__

// Objective Edit Extension DLL
// Initialize declaration context
#ifdef _SECEDITDLL
	#undef AFX_DATA
	#define AFX_DATA SECEDIT_DATAEXT
#endif // _SECEDITDLL


// SECEditViewport.h: interface for the SECEditViewport class.
//
//////////////////////////////////////////////////////////////////////

#include "SECEditAll.h"

//@doc SECEditViewport
//@class SECEditViewport is the view for Objective Edit.
//
// The SECEditViewport class is a derivative of the MVC architecture that depends upon a model 
// and has a controller. A viewport is conceptually similar to a CView class.  It's most important 
// difference is it isn't a window (or CWnd derivative).  A CWnd class aggregates a viewport 
// and delegates the rendering to the viewport class.
//
// The SECEditCtrl and SECEditView classes aggregate the CWnd and CView classes through the 
// SECEditCtrlWrapper_T and SECEditViewWrapper_T template classes, respectively.
//@xref <c SECEditCtrl> <c SECEditCtrlWrapper_T> <c SECEditView> <c SECEditViewWrapper_T>
//@base public | MvcViewport
//@end
class SECEditViewport : public sfl::MvcViewport
{
public:
	/////////////////////////////////////////////////////////////////
	//@access Construction/Destruction

	//@cmember
	/* SECEditViewport Constructor */
	SECEditViewport();

	//@cmember
	/* SECEditViewport Destructor */
	virtual ~SECEditViewport();

	/////////////////////////////////////////////////////////////////
	// @access MvcViewport Overrides

	//@cmember
	/* Offsets the logical origin of this viewport */
	virtual CPoint OffsetLogOrigin(int xOff, int yOff);

	//@cmember
	/* Pans the logical origin of this viewport */
	virtual CRect Pan(int xOff, int yOff);

	//@cmember
	/* Gets the logical size of this viewport */
	virtual CSize GetVirtualSize() const;

	//@cmember
	/* Sets the logical origin of this viewport */
	virtual CPoint SetLogOrigin(int x, int y);

	//@cmember
	/* Sets the logical origin of this viewport */
	inline CPoint SetLogOrigin(const CPoint& ptLog)
			{ return SetLogOrigin(ptLog.x, ptLog.y); }

	//@cmember
	/* Converts from Logical Points to Device Points */
	virtual void LPtoDP(LPPOINT lpPoints, int nCount = 1) const;
	
	//@cmember
	/* Converts from Logical Points to Device Points */
	virtual void LPtoDP(LPRECT lpRect) const;
	
	//@cmember
	/* Converts from Logical Points to Device Points */
	virtual void LPtoDP(LPSIZE lpSize) const;

	//@cmember
	/* Converts from Device Points to Logical Points */
	virtual void DPtoLP(LPPOINT lpPoints, int nCount = 1) const;

	//@cmember
	/* Converts from Device Points to Logical Points */
	virtual void DPtoLP(LPRECT lpRect) const;

	//@cmember
	/* Converts from Device Points to Logical Points */
	virtual void DPtoLP(LPSIZE lpSize) const;

	//@cmember
	/* Handle notifications of change on the subject (SECEdit) this viewport is observing */
	virtual void OnUpdate(sfl::IMvcSubject* pSubject, sfl::IMvcMessage* pMsg);

	//@cmember
	/* Renders the data for this viewport */
	virtual void Draw(CDC* pDC);

	// cmember
	/* Handler for messages delegated to this viewport from the wrapping CWnd */
	virtual BOOL OnWndMsg(UINT message, WPARAM wParam, LPARAM lParam, LRESULT* pResult);

	/////////////////////////////////////////////////////////////////
	//@access Attributes

	//@cmember
	/* Gets the Font and Coloring information for this viewport to use */
	virtual SECEditFontInfo* GetFontInfo() const;

	//@cmember
	/* Returns a pointer to the SECEdit Model that this viewport observes */
	virtual SECEdit* GetEditModel() const;

	//@cmember
	/* Returns a pointer to the SECEditController for this viewport */
	virtual SECEditController* GetSECEditController() const;

	//@cmember
	/* Gets the Syntax and Language Settings this viewport is using */
	virtual ISECEditLangConfig* GetLangPtr() const;

	/////////////////////////////////////////////////////////////////
	//@access Operations

	//@cmember
	/* Invalidates a range of lines */
	void InvalidateLines(int nStartLine, int nEndLine = -1);

protected:
	// Implementation
	//@access Protected methods

	//@cmember
	/* Fills the gutter background area */
	virtual void RenderGutter(CDC* pDC, const CRect& rcGutter) const;

	//@cmember
	/* Draws the gutter area and any gutter marks */
	virtual void DrawGutter(CRect rcInvalid) const;

	//@cmember
	/* Draws a Breakpoint in the gutter */
	virtual void DrawBreakpoint(int nLine, CDC* pDC, CRect rcMark) const;

	//@cmember
	/* Draws a Bookmark in the gutter */
	virtual void DrawBookmark(int nLine, CDC* pDC, CRect rcMark) const;

	//@cmember
	/* Called before any items are drawn in the gutter */
	virtual void PreDrawMarks(int nLine, CDC* pDC, CRect rcMark) const;

	//@cmember
	/* Called to draw the items in the gutter */
	virtual void DrawMarks(int nLine, CDC* pDC, const CRect& rcMark) const;
	//@cmember
	/* Called to draw the ittems in the Index section of gutter */
	virtual void DrawIndex(int nLine, CDC* pDC, const CRect& rcIndex) const;

	//@cmember
	/* Called after the items have been drawn in the gutter */
	virtual void PostDrawMarks(int nLine, CDC* pDC, CRect rcMark) const;

	//@cmember
	/* Prepares the viewport to render an individual block of text */
	virtual CSize DrawBlock(CDC* pDC,
							int nTabStops,
							int nLeftEdge,
							int nY,
							int nLeftEdgeOffset,
							LPCTSTR lpszText, 
							int nLength, 
							int nCol,
							int nLineNo,
							SECEditColorInfo* pFontInfo, 
							BOOL bShowWhitespace = FALSE, 
							BOOL bInSelection = FALSE, 
							int nSelStartCol = 0, 
							int nSelEndCol = 0) const;

	//@cmember
	/* Renders a block of text to the viewport. Override to customize the text rendering */
	virtual CSize RenderBlockText(CDC* pDC,
								  int nTabStops,
								  int nLeftEdge,
								  int nY,
								  int nLeftEdgeOffset,
								  LPCTSTR lpszText, 
								  int nLength, 
								  int nCol,
								  int nLineNo,
								  SECEditColorInfo* pFontInfo, 
								  BOOL bInSelection) const;

	//@cmember
	/* Draws the background space between the last line and the bottom of the window */
	virtual void FillBackgroundRect(CDC* pDC, const CRect& rcBack, COLORREF clrBack) const;

	//@cmember
	/* Draws the Column Selection when in progress */
	virtual void DrawColumnSelectInProgress(CDC* pDC) const;

	//@cmember
	/* Gets the Presentation State for this viewport */
	virtual ISECEditPresentationState* GetPS() const;

	//@cmember
	/* Creates the controller for this viewport */
	virtual BOOL CreateController();

	CBrush* m_pGutterBrush;

	virtual BOOL OnCreate();
	void CreateGutterBrush();
	CBrush* GetGutterBrush() const;
};


/////////////////////////////////////////////////////////////////////////////
// Objective Edit Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA

#endif //__SECEDITVIEWPORT_H__
