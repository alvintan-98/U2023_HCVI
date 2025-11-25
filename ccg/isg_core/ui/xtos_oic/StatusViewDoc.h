#pragma once


// CStatusViewDoc

class CStatusViewDoc : public CView
{
protected: // create from serialization only
	CStatusViewDoc();
	DECLARE_DYNAMIC(CStatusViewDoc)

//Attributes
public:
	CStatusDoc* GetDocument() const;
	CButton *ptrModeBtn;
	CButton *ptrLotIdBtn;
	// virtual ~CStatusViewDoc();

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
	virtual ~CStatusViewDoc();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:
	// void	LoadBtnPressed(void) { MessageBox(_T("LOAD"),_T("BUTTON"),MB_OK); }

// Generated message map functions
protected:
	DECLARE_MESSAGE_MAP()
};


