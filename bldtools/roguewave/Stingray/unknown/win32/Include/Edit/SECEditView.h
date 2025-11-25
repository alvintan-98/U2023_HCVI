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

#ifndef __SECEDITVIEW_H__
#define __SECEDITVIEW_H__

// Objective Edit Extension DLL
// Initialize declaration context
#ifdef _SECEDITDLL
	#undef AFX_DATA
	#define AFX_DATA SECEDIT_DATAEXT
#endif // _SECEDITDLL

#if _MFC_VER >= 0x0700
#define CSPLITTERWND_ISCHILDPANE(theClass, thisPTR, row, col) \
		theClass->IsChildPane(thisPTR, &row, &col)
#else
#define CSPLITTERWND_ISCHILDPANE(theClass, thisPTR, row, col) \
			theClass->IsChildPane(thisPTR, row, col)
#endif

// SECEditView.h : header file
//
#include "SECEditAll.h"

//@doc SECEditView
//@mdata CArray  | SECEditView | m_PageArray | 
// This is a printing helper array.  Each index is a line to print, and the value
// tells what line number and character to print. This allows the view to peek 
// ahead to the next element to see if we are printing all of this line, or just 
// a part.
//@xref <c SECEditView> <mf SECEditView::SetPagination>

//@doc SECEditView
//@mdata int  | SECEditView | m_nPageHeight | The printer page height.
// This is calculated in <mf SECEditView::OnBeginPrinting>.
//@xref <c SECEditView> <mf SECEditView::OnBeginPrinting>

//@doc SECEditView
//@mdata int  | SECEditView | m_nPageWidth | The printer page width.
// This is calculated in <mf SECEditView::OnBeginPrinting>.
//@xref <c SECEditView> <mf SECEditView::OnBeginPrinting>

//@doc SECEditView
//@mdata int  | SECEditView | m_nPrinterLinesPerPage | 
// The number of lines per printed page.
// This is calculated in <mf SECEditView::OnBeginPrinting>.
//@xref <c SECEditView> <mf SECEditView::OnBeginPrinting>

//@doc SECEditView
//@mdata int  | SECEditView | m_nPrinterLineHeight | The printer line height.
// This is calculated in <mf SECEditView::OnBeginPrinting>.
//@xref <c SECEditView> <mf SECEditView::OnBeginPrinting>

//@doc SECEditView
//@mdata int  | SECEditView | m_nPrinterCharWidth | The printer character width.
// This is calculated in <mf SECEditView::OnBeginPrinting>.
//@xref <c SECEditView> <mf SECEditView::OnBeginPrinting>

//@doc SECEditView
//@mdata CFont  | SECEditView | m_printerfont | The printer font.
// This is created in <mf SECEditView::OnBeginPrinting>.
//@xref <c SECEditView> <mf SECEditView::OnBeginPrinting>


/////////////////////////////
// AutoDuck tag block block for _SECEditPrinterInfo
//@doc _SECEditPrinterInfo
//@mdata CArray\<SECEditLineCol, SECEditLineCol\>  | _SECEditPrinterInfo | m_PageArray |
// This is a printing helper array.
// Each index is a line to print, and the value
// tells what line # and character to print
// peek ahead to the next element to see if we
// are printing all of this line, or just a part

//@doc _SECEditPrinterInfo
//@mdata SECEditFontInfo  | _SECEditPrinterInfo | m_PrinterFontInfo |
// Font information for the current print job

//@doc _SECEditPrinterInfo
//@mdata CRect  | _SECEditPrinterInfo | m_rcBodyRect |
// The Rectangle for the body area of the page

//@doc _SECEditPrinterInfo
//@mdata CRect  | _SECEditPrinterInfo | m_rcHeaderRect |
// The Rectangle for the header area of the page

//@doc _SECEditPrinterInfo
//@mdata CRect  | _SECEditPrinterInfo | m_rcFooterRect |
// The Rectangle for the footer area of the page

//@doc _SECEditPrinterInfo
//@mdata int  | _SECEditPrinterInfo | m_nPrinterLinesPerPage |
// the number of lines that will fit on a page in the current print job

//@doc _SECEditPrinterInfo
//@class This is used during printing operations to hold information
// about the current print job.
class _SECEditPrinterInfo
{
public:
	// This is a printing helper array
	// Each index is a line to print, and the value
	// tells what line # and character to print
	// peek ahead to the next element to see if we
	// are printing all of this line, or just a part
	//@cmember
	/* Pagination array */
	CArray<SECEditLineCol, SECEditLineCol> m_PageArray;

	//@cmember
	/* Font information for this print job */
	SECEditFontInfo m_PrinterFontInfo;

	//@cmember
	/* The rectangle containg the printable area for the body of the page, 
	   excluding margins, headers, and footers. */
	CRect m_rcBodyRect;

	//@cmember
	/* The header area */
	CRect m_rcHeaderRect;

	//@cmember
	/* The footer area */
	CRect m_rcFooterRect;
	
	//@cmember
	/* The number of lines per printer page. */
	int m_nPrinterLinesPerPage;
};


//@doc SECEditView
//@mdata CSplitterWnd*  | SECEditView | m_pSplitterParent | 
// The CSplitterWnd parent of this view, if contained in a splitter. 
//@xref <c SECEditView>

//@doc SECEditView
//@mdata int  | SECEditView | m_nSplitRow |
// The splitter row for this view, if contained in a splitter window. 
//@xref <c SECEditView> <md SECEditView::m_pSplitterParent>

//@doc SECEditView
//@mdata int  | SECEditView | m_nSplitCol | 
// The splitter column for this view, if contained in a splitter window. 
//@xref <c SECEditView> <md SECEditView::m_pSplitterParent>

//@doc SECEditView
//@mdata _SECEditPrinterInfo*  | SECEditView | m_pPrinterInfo | 
// Printing information structure for the curent print job in progress
//@xref <c SECEditView> <c _SECEditPrinterInfo>

//@doc SECEditView 
//@class The SECEditView class combines a CView with a SECEditViewport
// for rendering the data associated with the model (SECEdit) and
// directing user input to the controller (SECEditController).
// This class represents the view portion of the model-view-controller
// triad. Unlike the SECEditCtrl class, SECEditView provides print
// / print preview support.  
//@xref <c SECEditViewport> <c SECEdit> <c SECEditController>
//@base public | SECEditViewWrapper_T
//@base public | CView
//@base public | SECEditViewport
//@end
class SECEditView : public SECEditViewWrapper_T<CView, SECEditViewport>
{
protected:
//@access Construction / initialization

	//@cmember
	/* Protected constructor used by dynamic creation */
	SECEditView();
	
	DECLARE_DYNCREATE(SECEditView)

//@access Attributes
public:
	//@cmember
	/* Sets the logical origin. */
	virtual CPoint SetLogOrigin(int x, int y);
	
	//@cmember
	/* Sets the logical origin */
	inline CPoint SetLogOrigin(const CPoint& ptLog) 
		{ return SetLogOrigin(ptLog.x, ptLog.y); }


//@access Operations
public:
	
	//@cmember
	/* Handle notifications of changes to the subject this viewport is observing. */
	virtual void OnUpdate(sfl::IMvcSubject* pSubject, sfl::IMvcMessage* pMsg);

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(SECEditView)
	public:
	//@cmember
	/* Called when window is first initialized */
	virtual void OnInitialUpdate();
	
	protected:
	//@cmember
	/* Called when printing is beginning */
	virtual void OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo);

	//@cmember
	/* Called when printing is complete */
	virtual void OnEndPrinting(CDC* pDC, CPrintInfo* pInfo);

	//@cmember
	/* Called to preapare for printing */
	virtual BOOL OnPreparePrinting(CPrintInfo* pInfo);

	//@cmember
	/* Called to print each page */
	virtual void OnPrint(CDC* pDC, CPrintInfo* pInfo);

	// Overridden because we have an overload that must be called
	virtual void OnUpdate(CView* pSender, LPARAM lHint, CObject* pHint);
	//}}AFX_VIRTUAL

//@access Implementation
protected:

	//@cmember
	/* Destructor */
	virtual ~SECEditView();

#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

	// Generated message map functions
protected:

	//@cmember
	/* Printing information structure for the curent print job in progress */
	_SECEditPrinterInfo* m_pPrinterInfo;

	//@cmember
	/* Sets the pagination of the document based on the device context. */
	virtual void SetPagination(CDC* pDC);

	//@cmember
	/* Sets the print margins */
	virtual void SetMargins(CDC* pDC, CRect& rcPage);

	//@cmember
	/* Gets the height for the header area */
	virtual int GetHeaderHeight(CDC* pDC);

	//@cmember
	/* Gets the height for the footer area */
	virtual int GetFooterHeight(CDC* pDC);

	//@cmember
	/* Prints the header */
	virtual void PrintHeader(CDC* pDC, CPrintInfo* pInfo, const CRect& rcHeader);

	//@cmember
	/* Prints the body of the page */
	virtual void PrintBody(CDC* pDC, CPrintInfo* pInfo, const CRect& rcBody);

	//@cmember
	/* Prints the footer */
	virtual void PrintFooter(CDC* pDC, CPrintInfo* pInfo, const CRect& rcFooter);
	
	//@cmember
	/* Returns a pointer to the SECEdit model for this view. */
	virtual SECEdit* GetEdit();
	
	//{{AFX_MSG(SECEditView)
	//@cmember
	/* WM_CREATE handler for this view */
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
		
//@access Protected data members
protected:
	//@cmember
	/* The CSplitterWnd parent of this view, if contained in a splitter window. */
	CSplitterWnd* m_pSplitterParent;
	
	//@cmember
	/* The splitter row for this view, if contained in a splitter window. */
	int m_nSplitRow;
	
	//@cmember
	/* The splitter column of this view, if contained in a splitter window. */
	int m_nSplitCol;
};
/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.


/////////////////////////////////////////////////////////////////////////////
// Objective Edit Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA

#endif //__SECEDITVIEW_H__
