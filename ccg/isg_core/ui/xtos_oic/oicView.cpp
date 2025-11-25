// oicView.cpp : implementation of the CoicView class
//

#include "stdafx.h"
#include "oic.h"

#include "oicDoc.h"
#include "oicView.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

// CoicView

IMPLEMENT_DYNCREATE(CoicView, CView)

BEGIN_MESSAGE_MAP(CoicView, CView)
	// Standard printing commands
	ON_COMMAND(ID_FILE_PRINT, CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, CView::OnFilePrintPreview)
	ON_COMMAND(IDC_BUTTON_LOAD1,CoicView::LoadBtnPressed)
END_MESSAGE_MAP()

// CoicView construction/destruction

CoicView::CoicView()
{
	// TODO: add construction code here
//	ptrLoadBtn = NULL;
//	ptrProgLoad=NULL;
}

CoicView::~CoicView()
{
}

BOOL CoicView::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: Modify the Window class or styles here by modifying
	//  the CREATESTRUCT cs

	return CView::PreCreateWindow(cs);
}

// CoicView drawing

void CoicView::OnDraw(CDC* /*pDC*/)
{
	CoicDoc* pDoc = GetDocument();
	CRect loadBtnRect = new CRect(10,10,140,50);
	CRect progBtnRect = new CRect(150,10,280,50);
	ASSERT_VALID(pDoc);
	if (!pDoc)
		return;

	if(ptrLoadBtn == NULL)
	{
		ptrLoadBtn = new CButton;
		ptrLoadBtn->Create(_T("Select/LOAD"),WS_CHILD|WS_VISIBLE|BS_PUSHBUTTON,
			loadBtnRect,this,IDC_BUTTON_LOAD1);

	}

	if(ptrProgLoad == NULL)
	{
		ptrProgLoad = new CButton;
		ptrProgLoad->Create(_T("Program LOAD"),WS_CHILD|WS_VISIBLE|BS_PUSHBUTTON,
			progBtnRect,this,IDC_PROG_LOAD1);

	}
	// TODO: add draw code for native data here

}


// CoicView printing

BOOL CoicView::OnPreparePrinting(CPrintInfo* pInfo)
{
	// default preparation
	return DoPreparePrinting(pInfo);
}

void CoicView::OnBeginPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: add extra initialization before printing
}

void CoicView::OnEndPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: add cleanup after printing
}


// CoicView diagnostics

#ifdef _DEBUG
void CoicView::AssertValid() const
{
	CView::AssertValid();
}

void CoicView::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}

CoicDoc* CoicView::GetDocument() const // non-debug version is inline
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CoicDoc)));
	return (CoicDoc*)m_pDocument;
}
#endif //_DEBUG


// CoicView message handlers
