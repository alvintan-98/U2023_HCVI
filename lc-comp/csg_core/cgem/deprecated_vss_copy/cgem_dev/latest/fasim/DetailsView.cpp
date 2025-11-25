//*****************************************************************************
//
//  Revision Information:
//
//  ---------------------------------------------------------------------------
//  $Revision:      2 $
//  $Date:          09.02.04 17:28 $
//  $Author:        Victor Dallakyan $
//  $Reason:        The control elements are removed from form. $
//                  
//  ---------------------------------------------------------------------------
//  $Revision:      1 $
//  $Date:          13.11.03 19:28 $
//  $Author:        Victor Dallakyan $
//  $Reason:        Initial Submission $
//
//*****************************************************************************
//
//  $Workfile:      DetailsView.cpp $
//
//-----------------------------------------------------------------------------
//
//  Copyright(c) Credence Systems Armenia, 2003
//
//  Version:        0.0.0.1
//
//  Date:           01/16/03
//
//  Author:         Victor Dallakyan
//
//  Description:    Defines the CDetailsView class based on CFormView class
//                  used for form views of the select Equipment detail log.
//
//-----------------------------------------------------------------------------

// DetailsView.cpp : implementation file
//

#include "stdafx.h"
#include "FASIM.h"
#include "DetailsView.h"
//#include "ChildFrm.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDetailsView

IMPLEMENT_DYNCREATE(CDetailsView, CFormView)

CDetailsView::CDetailsView()
	: CFormView(CDetailsView::IDD)
{
	//{{AFX_DATA_INIT(CDetailsView)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	m_pEquipment = NULL;
}

CDetailsView::~CDetailsView()
{
}

void CDetailsView::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDetailsView)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDetailsView, CFormView)
	//{{AFX_MSG_MAP(CDetailsView)
	ON_WM_SIZE()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDetailsView diagnostics

#ifdef DEBUG
void CDetailsView::AssertValid() const
{
	CFormView::AssertValid();
}

void CDetailsView::Dump(CDumpContext& dc) const
{
	CFormView::Dump(dc);
}
#endif //_DEBUG

BOOL CDetailsView::Create(LPCTSTR lpszClassName,
                          LPCTSTR lpszWindowName,
                          DWORD dwStyle,
                          const RECT& rect,
                          CWnd* pParentWnd,
                          UINT nID,
                          CCreateContext* pContext) 
{
	if (CFormView::Create(lpszClassName, lpszWindowName, dwStyle, rect,
                          pParentWnd, nID, pContext))
	{
		return TRUE;
	}
	return FALSE;
}

BOOL CDetailsView::DestroyWindow() 
{

	return CFormView::DestroyWindow();
}

void CDetailsView::SetEquipment(equip_info_S* pEquipment)
{
	if (pEquipment)
	{
		m_pEquipment = pEquipment;
	}
}


/////////////////////////////////////////////////////////////////////////////
// CDetailsView message handlers

void CDetailsView::OnSize(UINT nType, int cx, int cy) 
{
	CFormView::OnSize(nType, cx, cy);
}
