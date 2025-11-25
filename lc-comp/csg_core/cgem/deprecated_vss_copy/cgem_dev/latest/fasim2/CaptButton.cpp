//*****************************************************************************
//
//  Revision Information:
//
//-----------------------------------------------------------------------------
//
//  $Revision:      1 $
//  $Date:          16.01.03 17:17 $
//  $Author:        Suren Baghdasaryan $
//  $Reason:        Initial Submission $
//
//*****************************************************************************
//
//  $Workfile:      CaptButton.cpp $
//
//-----------------------------------------------------------------------------
//
//  Copyright(c) Credence Systems Armenia, 2003
//
//  Version:        0.0.0.1
//
//  Date:           16/01/03
//
//  Author:         Suren Baghdasaryan
//
//  Description:    Implementation for the CaptButton class.
//
//-----------------------------------------------------------------------------

// CaptButton.cpp : implementation file
//
/////////////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "CaptButton.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CCaptButton

CCaptButton::CCaptButton()
{
	m_bLBtnDown  = FALSE;
}

CCaptButton::~CCaptButton()
{
}

IMPLEMENT_DYNAMIC(CCaptButton, CButton)

BEGIN_MESSAGE_MAP(CCaptButton, CButton)
	//{{AFX_MSG_MAP(CCaptButton)
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CCaptButton message handlers

void CCaptButton::OnLButtonDown(UINT nFlags, CPoint point) 
{
	m_bLBtnDown = TRUE;
	CButton::OnLButtonDown(nFlags, point);
}

void CCaptButton::OnLButtonUp(UINT nFlags, CPoint point) 
{
	m_bLBtnDown = FALSE;
	CButton::OnLButtonUp(nFlags, point);
}

void CCaptButton::DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct) 
{
	ASSERT(lpDrawItemStruct != NULL);	
	CDC* pDC = GetDC();
	
	m_nState = lpDrawItemStruct->itemState;
	// copy the rect, and fill the background.
	m_rcItem.CopyRect(&lpDrawItemStruct->rcItem);	
	pDC->FillSolidRect(m_rcItem, ::GetSysColor(COLOR_BTNFACE));
	// define rect to be used for left button down.
	SetIconRect();
	CRect rc(m_rcItem);
	rc.DeflateRect(1,1);
	// Draw button pressed.
	if ((m_nState & ODS_SELECTED)) {
		pDC->Draw3dRect (m_rcItem, ::GetSysColor(COLOR_3DDKSHADOW),
			::GetSysColor(COLOR_BTNHIGHLIGHT));
		pDC->Draw3dRect (rc, ::GetSysColor(COLOR_BTNSHADOW),
			::GetSysColor(COLOR_BTNFACE));
	}
	// Draw button raised.
	else {
		pDC->Draw3dRect (m_rcItem, ::GetSysColor(COLOR_BTNHIGHLIGHT),
			::GetSysColor(COLOR_3DDKSHADOW));
		pDC->Draw3dRect (rc, ::GetSysColor(COLOR_BTNFACE),
			::GetSysColor(COLOR_BTNSHADOW));
	}
	// Save the item state, set background to transparent.
	pDC->SetBkMode(TRANSPARENT);
	// if an icon is associated with button, draw it.
	if(GetIcon())
	{
		DrawIconEx (pDC->GetSafeHdc(), m_rcIcon.left, m_rcIcon.top,
			GetIcon(), m_rcIcon.Width(), m_rcIcon.Height(), NULL, 
            (HBRUSH)NULL, DI_NORMAL);
	}
	ReleaseDC (pDC);
}

void CCaptButton::SetIconRect()
{
	CRect rcClient;
	GetClientRect (&rcClient);

	CRect rcWindow;
	GetWindowRect (&rcWindow);

	CPoint ptCursor;
	GetCursorPos (&ptCursor);

	CPoint ptCenter = rcClient.CenterPoint();

	int x1 = (rcClient.Width() - ptCenter.x)/2 - 1;
	int x2 = x1+rcClient.Width() - 1;
	int y1 = (rcClient.Height() - ptCenter.y)/2 - 1;
	int y2 = y1+rcClient.Height()-1;

	m_rcIcon.CopyRect (rcClient);

	if( m_bLBtnDown ) {
		if(rcWindow.PtInRect(ptCursor)) {
			m_rcIcon.OffsetRect(1,1);
		}
	}
}
