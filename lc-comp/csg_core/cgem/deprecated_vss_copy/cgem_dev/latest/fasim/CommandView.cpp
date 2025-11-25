//*****************************************************************************
//
//  Revision Information:
//
//  $Revision:      8 $
//  $Date:          16.02.04 17:17 $
//  $Author:        Victor Dallakyan $
//
//*****************************************************************************
//
//  $Workfile:      CommandView.cpp $
//
//-----------------------------------------------------------------------------
//
//  Copyright(c) Credence Systems Armenia, 2004
//
//  Version:        0.0.0.1
//
//  Date:           16/02/04
//
//  Author:         Victor Dallakyan
//
//  Description:    implementation of the CCommandView class.
//                  CCommandView class is used in CSplitterWnd type object 
//                  of the CChildFrame object.
//
//-----------------------------------------------------------------------------


#include "stdafx.h"
#include "FASIM.h"
#include "CommandView.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CCommandView

IMPLEMENT_DYNCREATE(CCommandView, CFormView)

CCommandView::CCommandView()
	: CFormView(CCommandView::IDD)
{
}

CCommandView::~CCommandView()
{
}

void CCommandView::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CConsoleView)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CCommandView, CFormView)
	//{{AFX_MSG_MAP(CCommandView)
	ON_WM_SIZE()
	ON_WM_CLOSE()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CCommandView diagnostics

#ifdef DEBUG
void CCommandView::AssertValid() const
{
	CFormView::AssertValid();
}

void CCommandView::Dump(CDumpContext& dc) const
{
	CFormView::Dump(dc);
}
#endif //_DEBUG

BOOL CCommandView::Create(LPCTSTR lpszClassName, 
                          LPCTSTR lpszWindowName,
                          DWORD dwStyle,
                          const RECT& rect,
                          CWnd* pParentWnd,
                          UINT nID,
                          CCreateContext* pContext) 
{
	if ( CFormView::Create(lpszClassName, lpszWindowName, dwStyle,
                                rect, pParentWnd, nID, pContext) )
	{
		m_LogDlg.Create(this);
		return TRUE;
	}
	return FALSE;
}

BOOL CCommandView::DestroyWindow() 
{
	m_LogDlg.DestroyWindow();
	return CFormView::DestroyWindow();
}

void	CCommandView::ArrangeControls()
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


/////////////////////////////////////////////////////////////////////////////
// CCommandView message handlers

void CCommandView::OnSize(UINT nType, int cx, int cy) 
{
	CFormView::OnSize(nType, cx, cy);

    ArrangeControls();
}

void CCommandView::SetLog(CLogBuf* pLog)
{
	POSITION	pos = pLog->GetFirstItemPos();
    while (pos)
	{
		CLogItem*	pItem = pLog->GetNextItem(pos);

        // Colour determination
        COLORREF crColour = RGB(0,0,0);
        if ( pItem->GetSuccess() )
        {
            switch( pItem->GetType() )
            {
            case CLogItem::log_in_p:    crColour = COLOR_IN_P;      break;
            case CLogItem::log_in_s:    crColour = COLOR_IN_S;      break;
            case CLogItem::log_out_p:   crColour = COLOR_OUT_P;     break;
            case CLogItem::log_out_s:   crColour = COLOR_OUT_S;     break;
            case CLogItem::log_diagnos: crColour = COLOR_DIAGNOSTIC;break;
            }
        }
        else
        {
            crColour = COLOR_UNSUCCESS;
        }
        
        // Add to Equipment Detail window Log
        m_LogDlg.AddLog(pItem->GetText(), crColour);
	}
}

///////////////////////////////////////////////////////////////////////////////
//  void CCommandView::AddLog(CLogBuf* pLog,
//                            POSITION pos,
//                            COLORREF crColour)
///////////////////////////////////////////////////////////////////////////////
void CCommandView::AddLog(CLogBuf* pLog, POSITION pos, COLORREF crColour)
{
	CLogItem*	pItem = pLog->GetAt(pos);

    const char* pp = pItem->GetText();
    m_LogDlg.AddLog(pItem->GetText(), crColour);
}

