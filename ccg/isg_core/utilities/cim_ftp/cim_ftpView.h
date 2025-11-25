// cim_ftpView.h : interface of the CCim_ftpView class
//
/////////////////////////////////////////////////////////////////////////////

#if !defined(AFX_CIM_FTPVIEW_H__62F66C10_E8C9_4A2F_B3D6_A5BDDD35E9F2__INCLUDED_)
#define AFX_CIM_FTPVIEW_H__62F66C10_E8C9_4A2F_B3D6_A5BDDD35E9F2__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000


class CCim_ftpView : public CView
{
protected: // create from serialization only
	CCim_ftpView();
	DECLARE_DYNCREATE(CCim_ftpView)

// Attributes
public:
	CCim_ftpDoc* GetDocument();

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CCim_ftpView)
	public:
	virtual void OnDraw(CDC* pDC);  // overridden to draw this view
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
	protected:
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CCim_ftpView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// Generated message map functions
protected:
	//{{AFX_MSG(CCim_ftpView)
		// NOTE - the ClassWizard will add and remove member functions here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

#ifndef _DEBUG  // debug version in cim_ftpView.cpp
inline CCim_ftpDoc* CCim_ftpView::GetDocument()
   { return (CCim_ftpDoc*)m_pDocument; }
#endif

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CIM_FTPVIEW_H__62F66C10_E8C9_4A2F_B3D6_A5BDDD35E9F2__INCLUDED_)
