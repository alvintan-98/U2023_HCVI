// StatusViewDoc.cpp : implementation file
//

#include "stdafx.h"
#include "oic.h"

#include "StatusDoc.h"
#include "StatusViewDoc.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

// CStatusViewDoc
IMPLEMENT_DYNAMIC(CStatusViewDoc, CView)

// CStatusViewDoc message handlers
BEGIN_MESSAGE_MAP(CStatusViewDoc, CView)

	// Standard printing commands
	ON_COMMAND(ID_FILE_PRINT, CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, CView::OnFilePrintPreview)
END_MESSAGE_MAP()

// CStatusViewDoc construction/destruction

CStatusViewDoc::CStatusViewDoc()
{
	// initializes the buttons here


}

CStatusViewDoc::~CStatusViewDoc()
{
}

BOOL CStatusViewDoc::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: Modify the Window class or styles here by modifying
	//  the CREATESTRUCT cs

	return CView::PreCreateWindow(cs);
}

// CStatusViewDoc drawing

void CStatusViewDoc::OnDraw(CDC* /*pDC*/)
{
	CStatusDoc* pDoc = GetDocument();
	CRect modeBtnRect = new CRect(10,10,140,50);
	CRect lotIdBtnRect = new CRect(150,10,280,50);
	ASSERT_VALID(pDoc);
	if (!pDoc)
		return;

	if(ptrModeBtn == NULL)
	{
		ptrModeBtn = new CButton;
		ptrModeBtn->Create(_T("Mode"),WS_CHILD|WS_VISIBLE,
			modeBtnRect,this,IDC_MODE_BTN);

	}

	if(ptrLotIdBtn == NULL)
	{
		ptrLotIdBtn = new CButton;
		ptrLotIdBtn->Create(_T("Lot ID"),WS_CHILD|WS_VISIBLE,
			modeBtnRect,this,IDC_LOT_ID_BTN);

	}
	// TODO: add draw code for native data here

}


// CoicView printing

BOOL CStatusViewDoc::OnPreparePrinting(CPrintInfo* pInfo)
{
	// default preparation
	return DoPreparePrinting(pInfo);
}

void CStatusViewDoc::OnBeginPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: add extra initialization before printing
}

void CStatusViewDoc::OnEndPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: add cleanup after printing
}


// CoicView diagnostics

#ifdef _DEBUG
void CStatusViewDoc::AssertValid() const
{
	CView::AssertValid();
}

void CStatusViewDoc::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}

CStatusDoc* CStatusViewDoc::GetDocument() const // non-debug version is inline
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CStatusDoc)));
	return (CStatusDoc*)m_pDocument;
}
#endif //_DEBUG


// CoicView message handlers
