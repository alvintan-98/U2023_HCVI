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


#ifndef __SECSCRIPTHOSTVIEW_H_
#define __SECSCRIPTHOSTVIEW_H_

// ScriptHostView.h
/////////////////////////////////////////////////////////////////////////////
#include "toolkit\ActvHost\ToolBox.h"	//thing that floats in design mode
#include "toolkit\ActvHost\CtrlItem.h"
#include "toolkit\ActvHost\Selection.h"
#include "toolkit\ActvHost\ahostres.h"
#include "toolkit\ActvHost\ScriptHostDoc.h"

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

class SECAPropBrowser;

//@doc SECScriptHostView 
//@class ActiveScript view class
//@BASE public | CFormView
//@comm This class is intended to be plugged directly into your frame window's document template. In general, you will not need to utilize any of these member functions unless deriving a class and customizing functionality.
class SECScriptHostView : public CFormView
{
protected:
	SECScriptHostView();
	DECLARE_DYNCREATE(SECScriptHostView)
public:
	//{{AFX_DATA(SECScriptHostView)
	enum{ IDD = SECAH_IDD_FORMS_FORM };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA
public:
	//item(s) selection
	SECASelection &GetSelectedItems() { return m_selection; }
	void		SetSelection(SECACtrlItem* pNewSel, BOOL bSafeSelect=FALSE, BOOL fToggle=FALSE);

	//item - tracker interaction and invalidation
	void SetupTracker(CRectTracker* pTracker, SECACtrlItem* pItem, CRect* pTrueRect=NULL);
	SECACtrlItem*	GetHitItem(CPoint point);
	void UpdateActiveItem();
	void InvalidateItem(SECACtrlItem* pItem);

	//coordinates conversions
	void ClientToDoc(CRect  &rc);
	void DocToClient(CRect  &rc);
	void ClientToDoc(CPoint &pt);
	void DocToClient(CPoint &pt);
	void ClientToDoc(CSize  &sz);
	void DocToClient(CSize  &sz);
	BOOL CanBeNormalized(CRect &SelectedRect);

	//scrolling and toolbars

	//@access Operations

	//@cmember
	/* Create the toolbars associated with the runtime form editor*/
	virtual void CreateToolBars(CWnd *pParent);

	//@cmember
	/* Display the toolbars associated with the runtime form editor*/
	virtual void DisplayToolBars();

	virtual void SetViewSize();

	// show/hide the toolbox based on edit mode reference count
	virtual void ShowToolBoxConditional(BOOL bShow);

	//container properties (window style, scrolling, color,...)
	virtual void ApplyContainerProperties(); //applies the settings

	//grid and grid snapping on/off
	void SetGridDisplay(BOOL fOn); //does not repaint

	// toolbar access 

	//@cmember
	/* Set the top-level frame toolbar to activate Edit Mode.*/
	//
	// IMPORTANT! SEC_TOOLBAR maps at compile time to SECToolBar if SECFrameWnd or SECMDIFrameWnd is used as a parent frame, otherwise CToolBar.
	virtual void SetToolBarEnterEdit(SEC_TOOLBAR* pToolEnterEdit);

	//@cmember
	/* Get the top-level frame toolbar to activate Edit Mode. See previous comments on SEC_TOOLBAR.*/
	virtual SEC_TOOLBAR* GetToolBarEnterEdit();

	//@cmember
	/* Set the edit mode toolbox toolbar. See previous comments on SEC_TOOLBAR.*/
	virtual void SetToolBox(SECAToolBox* pToolBox);

	//@cmember
	/* Get the edit mode toolbox toolbar. See previous comments on SEC_TOOLBAR.*/
	virtual SECAToolBox* GetToolBox();	

public:
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(SECScriptHostView)
	public:
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	virtual void OnInitialUpdate();
	virtual void OnPrepareDC(CDC* pDC, CPrintInfo* pInfo = NULL);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnPreparePrinting(CPrintInfo* pInfo);
	virtual void OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnEndPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnPrint(CDC* pDC, CPrintInfo*);
	virtual void OnDraw(CDC* pDC);
	virtual void OnUpdate(CView* pSender, LPARAM lHint, CObject* pHint);
	virtual BOOL OnScrollBy(CSize sizeScroll, BOOL bDoScroll = TRUE);
	//}}AFX_VIRTUAL

protected:
	// overridables

	// override this to disable/modify custom accelerators
	virtual BOOL OnPreTranslateChar(UINT nChar,LONG lKeyData);

protected:
	// 1 per all views in MDI: (if SDI, there is a new toolbar per each view)
	static SECAToolBox* m_pToolBox;		
	static SEC_TOOLBAR* m_pToolEnterEdit; 

	// 1 edit toolbar per view, regardless
	SEC_TOOLBAR* m_pToolEdit;	

	// If SDI, 1 toolbar per view (since we can have multiple top level SDIs).
	SECAToolBox* m_pSDIToolBox;
	SEC_TOOLBAR* m_pSDIToolEnterEdit;
         
	// Is this view inside an MDI child frame?
	BOOL m_bInsideMDIFrame;

	//copy/paste
	void DoPasteNative(COleDataObject* pDataObject, CPoint* pPoint, SECACtrlItem* pItem);
	SECACtrlItem* DoPasteItem(BOOL bLink, COleDataObject* pDataObject, CPoint* pPoint, CLIPFORMAT cfFormat = 0);

	//layout helpers
	void InvalidateSelectedItems();
	void MakesamesizeHeight();
	void MakesamesizeWidth();


	//safe item creation and validation
	BOOL CreateAndAddItem( REFCLSID CLSID, const CString &strNameInScript, const CRect *initialRect=NULL);
	int GetNextItemID();

	SEC_TOOLBAR	 m_Layout;	   //these bars are owned by the view because they can fire
						       //actions that are only handled by this view
	BOOL		 m_fSelecting;  //---for doing selections
	CPoint		 m_lastPt;	    //
	CPoint		 m_downPt;		//
	CRect		 m_SelectedRect;//
	SECASelection	 m_selection;	//current selection of SECACtrlItems (does multiple selection as well, multiple item copy/paste)

	// override these to customize created toolbars
	virtual SEC_TOOLBAR* CreateEditToolBar(CFrameWnd* pParent);
	virtual SEC_TOOLBAR* CreateEnterEditToolBar(CFrameWnd* pParent);
	virtual SECAToolBox* CreateToolBox(CFrameWnd* pParent);

	//grid, background and form's color
	void DrawGrid(CDC* pDC);
	int		 m_xStep;
	int		 m_yStep;
	BOOL	 m_fGrid;
	COLORREF m_GridColor;

	// edit mode reference counting
	virtual void OnDecrementIfEditModeRefCount();
	virtual void OnUpdateModeRefCount();
	ScriptMode m_modeLast;
	static int m_nMDIEditRefCount;	// number of view objects in "edit mode" at any 1 time (MDI)
	static int m_nMDIViewRefCount;	// total number of MDI view objects of this type

protected:
	//{{AFX_MSG(SECScriptHostView)
	afx_msg void OnDestroy();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg BOOL OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message);
	afx_msg void OnEditInsertControl();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnSetFocus(CWnd* pOldWnd);
	afx_msg void OnEditCut();
	afx_msg void OnLayoutEdit();
	afx_msg void OnUpdateLayoutEdit(CCmdUI* pCmdUI);
	afx_msg void OnProperties();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnViewToolbox();
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnUpdateViewToolbox(CCmdUI* pCmdUI);
	afx_msg void OnUpdateEditCut(CCmdUI* pCmdUI);
	afx_msg void OnUpdateViewProperties(CCmdUI* pCmdUI);
	afx_msg void OnEditCopy();
	afx_msg void OnUpdateEditCopy(CCmdUI* pCmdUI);
	afx_msg void OnEditPaste();
	afx_msg void OnUpdateEditPaste(CCmdUI* pCmdUI);
	afx_msg void OnEditDelete();
	afx_msg void OnUpdateEditDelete(CCmdUI* pCmdUI);
	afx_msg void OnLayoutAlignLeft();
	afx_msg void OnUpdateLayoutAlignLeft(CCmdUI* pCmdUI);
	afx_msg void OnLayoutAlignRight();
	afx_msg void OnUpdateLayoutAlignRight(CCmdUI* pCmdUI);
	afx_msg void OnLayoutAlignTop();
	afx_msg void OnUpdateLayoutAlignTop(CCmdUI* pCmdUI);
	afx_msg void OnLayoutAlignBottom();
	afx_msg void OnUpdateLayoutAlignBottom(CCmdUI* pCmdUI);
	afx_msg void OnLayoutAlignVertcenter();
	afx_msg void OnUpdateLayoutAlignVertcenter(CCmdUI* pCmdUI);
	afx_msg void OnLayoutAlignHorcenter();
	afx_msg void OnUpdateLayoutAlignHorcenter(CCmdUI* pCmdUI);
	afx_msg void OnLayoutSpaceEvenlyAcross();
	afx_msg void OnUpdateLayoutSpaceEvenlyAcross(CCmdUI* pCmdUI);
	afx_msg void OnLayoutSpaceEvenlyDown();
	afx_msg void OnUpdateLayoutSpaceEvenlyDown(CCmdUI* pCmdUI);
	afx_msg void OnLayoutCnterInViewHoriz();
	afx_msg void OnUpdateLayoutCnterInViewHoriz(CCmdUI* pCmdUI);
	afx_msg void OnLayoutCnterInViewVert();
	afx_msg void OnUpdateLayoutCnterInViewVert(CCmdUI* pCmdUI);
	afx_msg void OnLayoutMakesamesizeBoth();
	afx_msg void OnUpdateLayoutMakesamesizeBoth(CCmdUI* pCmdUI);
	afx_msg void OnLayoutMakesamesizeHeight();
	afx_msg void OnUpdateLayoutMakesamesizeHeight(CCmdUI* pCmdUI);
	afx_msg void OnLayoutMakesamesizeWidth();
	afx_msg void OnUpdateLayoutMakesamesizeWidth(CCmdUI* pCmdUI);
	afx_msg void OnLayoutSendToBack();
	afx_msg void OnUpdateLayoutSendToBack(CCmdUI* pCmdUI);
	afx_msg void OnLayoutBringToFront();
	afx_msg void OnUpdateLayoutBringToFront(CCmdUI* pCmdUI);
	afx_msg void OnViewLayoutBar();
	afx_msg void OnUpdateViewLayoutBar(CCmdUI* pCmdUI);
	afx_msg void OnUpdateEditInsertControl(CCmdUI* pCmdUI);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnViewPropertiesControl();
	//}}AFX_MSG
	afx_msg void OnContainerProperties();
	afx_msg void OnToggleGrid();
	afx_msg void OnUpdateToggleGrid(CCmdUI* pCmdUI);
	afx_msg void OnPickedTool( UINT nToolCommandID );
	afx_msg void OnPickedToolUpdate(CCmdUI* pCmdUI);
	DECLARE_MESSAGE_MAP()
public:
	virtual ~SECScriptHostView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
	SECScriptHostDoc* GetDocument();
#endif
#ifndef _DEBUG 
	inline 
	SECScriptHostDoc* GetDocument(){return (SECScriptHostDoc*)m_pDocument;}
#endif
};

//
// SEC Extension DLL
// Reset declaration context
//

#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif		// __SECSCRIPTHOSTVIEW_H_


/////////////////////////////////////////////////////////////////////////////

