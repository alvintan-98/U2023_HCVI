// cim_ftpView.cpp : implementation of the CCim_ftpView class
//

#include "stdafx.h"
#include "cim_ftp.h"

#include "cim_ftpDoc.h"
#include "cim_ftpView.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CCim_ftpView

IMPLEMENT_DYNCREATE(CCim_ftpView, CView)

BEGIN_MESSAGE_MAP(CCim_ftpView, CView)
	//{{AFX_MSG_MAP(CCim_ftpView)
		// NOTE - the ClassWizard will add and remove mapping macros here.
		//    DO NOT EDIT what you see in these blocks of generated code!
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CCim_ftpView construction/destruction

CCim_ftpView::CCim_ftpView()
{
	// TODO: add construction code here

}

CCim_ftpView::~CCim_ftpView()
{
}

BOOL CCim_ftpView::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: Modify the Window class or styles here by modifying
	//  the CREATESTRUCT cs

	return CView::PreCreateWindow(cs);
}

/////////////////////////////////////////////////////////////////////////////
// CCim_ftpView drawing

void CCim_ftpView::OnDraw(CDC* pDC)
{
	CCim_ftpDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	// TODO: add draw code for native data here
}

/////////////////////////////////////////////////////////////////////////////
// CCim_ftpView diagnostics

#ifdef _DEBUG
void CCim_ftpView::AssertValid() const
{
	CView::AssertValid();
}

void CCim_ftpView::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}

CCim_ftpDoc* CCim_ftpView::GetDocument() // non-debug version is inline
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CCim_ftpDoc)));
	return (CCim_ftpDoc*)m_pDocument;
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CCim_ftpView message handlers
