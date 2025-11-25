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


#ifndef _SECCODEVIEW_H_
#define _SECCODEVIEW_H_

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

// CodeView.h : header file
//
class SECAColorEditor;
class CDoc;
class SECAEventBar;
/////////////////////////////////////////////////////////////////////////////
// SECACodeView view

class SECACodeView : public CView
{
public: //for now.
	SECACodeView();           // protected constructor used by dynamic creation
protected:
	DECLARE_DYNCREATE(SECACodeView)

public:
	virtual BOOL IsModified() const;
	virtual void SetModified(BOOL bModified = TRUE);


	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(SECACodeView)
	public:
	virtual void OnFinalRelease();
	virtual void OnInitialUpdate();
	protected:
	virtual void OnDraw(CDC* pDC);      // overridden to draw this view
	virtual void OnActivateView(BOOL bActivate, CView* pActivateView, CView* pDeactiveView);
	virtual void OnUpdate(CView* pSender, LPARAM lHint, CObject* pHint);
	//}}AFX_VIRTUAL

protected:
	virtual ~SECACodeView();
	virtual CDocument* GetDocument() const;
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif
protected:

	//{{AFX_MSG(SECACodeView)
	afx_msg void OnSetFocus(CWnd* pOldWnd);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnEditPaste();
	afx_msg void OnEditCopy();
	afx_msg void OnEditCut();
	afx_msg void OnEditUndo();
	afx_msg void OnViewEventBar();
	afx_msg void OnUpdateViewEventBar(CCmdUI* pCmdUI);
	afx_msg void OnDestroy();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
	// Generated OLE dispatch map functions
	//{{AFX_DISPATCH(SECACodeView)
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_DISPATCH
	DECLARE_DISPATCH_MAP()
	DECLARE_INTERFACE_MAP()

public:
	SEC_TOOLBAR*	 m_pToolEdit;

protected:
	SECAColorEditor *m_pColorEditor;
	SECAEventBar	 *m_pEventBar;
	inline BOOL	  IsEventBarVisible() { return (m_pEventBar != NULL); }
	virtual void CreateEditToolbar();
	void		  ShowEventBar();
	void		  HideEventBar(BOOL fReLayout = TRUE);
	BOOL			m_bCreatingContext;

public: //temp...
	void		  CreateContext(CWnd *pWnd);
};

//
// SEC Extension DLL
// Reset declaration context
//

#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif		// _SECCODEVIEW_H_


/////////////////////////////////////////////////////////////////////////////
