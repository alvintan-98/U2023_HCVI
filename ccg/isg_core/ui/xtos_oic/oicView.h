// oicView.h : interface of the CoicView class
//


#pragma once


class CoicView : public CView
{
protected: // create from serialization only
	CoicView();
	DECLARE_DYNCREATE(CoicView)

// Attributes
public:
	CoicDoc* GetDocument() const;
	CButton *ptrLoadBtn;
	CButton *ptrProgLoad;

// Operations
public:

// Overrides
	public:
	virtual void OnDraw(CDC* pDC);  // overridden to draw this view
virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
protected:
	virtual BOOL OnPreparePrinting(CPrintInfo* pInfo);
	virtual void OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnEndPrinting(CDC* pDC, CPrintInfo* pInfo);

// Implementation
public:
	virtual ~CoicView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:
	void	LoadBtnPressed(void) { MessageBox(_T("LOAD"),_T("BUTTON"),MB_OK); }

// Generated message map functions
protected:
	DECLARE_MESSAGE_MAP()
};

#ifndef _DEBUG  // debug version in oicView.cpp
inline CoicDoc* CoicView::GetDocument() const
   { return reinterpret_cast<CoicDoc*>(m_pDocument); }
#endif

