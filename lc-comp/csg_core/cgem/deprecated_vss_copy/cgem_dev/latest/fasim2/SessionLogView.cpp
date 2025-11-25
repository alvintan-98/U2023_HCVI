//-----------------------------------------------------------------------------
//
//  Workfile:       SessionLogView.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        24/3/2006 (dd/mm/yyyy)
//
//  Author:         Victor Dallakyan
//
//  Description:    implementation fil.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           24/3/2006
//  Author:         Victor Dallakyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------


#include "stdafx.h"
#include "fasim2.h"
#include "SessionLogView.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CSessionLogView

IMPLEMENT_DYNCREATE(CSessionLogView, CFormView)

CSessionLogView::CSessionLogView()
	: CFormView(CSessionLogView::IDD)
{
	//{{AFX_DATA_INIT(CSessionLogView)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}

CSessionLogView::~CSessionLogView()
{
}

void CSessionLogView::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CSessionLogView)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CSessionLogView, CFormView)
	//{{AFX_MSG_MAP(CSessionLogView)
	ON_WM_SIZE()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CSessionLogView diagnostics

#ifdef DEBUG
void CSessionLogView::AssertValid() const
{
	CFormView::AssertValid();
}

void CSessionLogView::Dump(CDumpContext& dc) const
{
	CFormView::Dump(dc);
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CSessionLogView message handlers

BOOL CSessionLogView::Create(LPCTSTR lpszClassName,
                             LPCTSTR lpszWindowName,
                             DWORD dwStyle,
                             const RECT& rect,
                             CWnd* pParentWnd,
                             UINT nID,
                             CCreateContext* pContext) 
{
	// TODO: Add your specialized code here and/or call the base class
	
    //	return CFormView::Create(lpszClassName, lpszWindowName, dwStyle, rect, 
    //    pParentWnd, nID, pContext);
    if (CFormView::Create(lpszClassName, lpszWindowName, dwStyle, rect, 
                          pParentWnd, nID, pContext))
    {
		m_LogDlg.Create(this);
		return TRUE;
    }
    return FALSE;
}

BOOL CSessionLogView::DestroyWindow() 
{
	// TODO: Add your specialized code here and/or call the base class
    m_LogDlg.DestroyWindow();
    //
    
	return CFormView::DestroyWindow();
}

void CSessionLogView::OnSize(UINT nType, int cx, int cy) 
{
	CFormView::OnSize(nType, cx, cy);

	// TODO: Add your message handler code here
    ArrangeControls();
}

//////////////////////////////////////////////////////////////////////////
//

void	CSessionLogView::ArrangeControls()
{
	//	resize controls
	if (::IsWindow(m_LogDlg.m_hWnd))
	{
		CRect		rect;
		GetClientRect(rect);
		m_LogDlg.MoveWindow(rect);
		//	repaint after resizing
		Invalidate();
		UpdateWindow();
	}
}


void CSessionLogView::SetLogMazSize()
{
    m_LogDlg.SetLogMaxSize();
}

void CSessionLogView::SetLogBgColor()
{
    m_LogDlg.SetLogBgColor();
}

void CSessionLogView::SetLogFont()
{
    m_LogDlg.SetLogFont();
}

void CSessionLogView::SetLogOptions()
{
    m_LogDlg.SetLogOptions();
}


void CSessionLogView::AddLog(void* pLogData)
{
     m_LogDlg.AddLog(pLogData);
}

void CSessionLogView::SaveAs()
{
    m_LogDlg.SaveAs();
}

void CSessionLogView::SetLoggger(void* pSimLogger)
{
    m_LogDlg.SetLoggger(pSimLogger);
}
//////////////////////////////////////////////////////////////////////////

