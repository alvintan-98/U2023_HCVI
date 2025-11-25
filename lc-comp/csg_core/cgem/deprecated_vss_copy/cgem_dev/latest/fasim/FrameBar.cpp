// FrameBar.cpp : implementation file
//  
/////////////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "FrameBar.h"
#include <afxpriv.h>    // for CDockContext
#include "resource.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CFrameBar

#define IDC_BUTTON_CLOSE 1000
#define IDC_BUTTON_MINI 1001

#define BORDER_WIDTH	2
#define BUTTON_WIDTH	12
#define EDGE_WIDTH		5

CFrameBar::CFrameBar()
{
	m_sizeMin		= CSize(32, 32);
	m_sizeHorz		= CSize(250, 200);
	m_sizeVert		= CSize(250, 200);
	m_sizeFloat		= CSize(250, 200);
	m_ImageList		= NULL;
	m_bTracking		= FALSE;
	m_bInRecalcNC	= FALSE;
	m_bGripper		= TRUE;
	m_nDockBarID	= 0;
	m_pMsgWnd = NULL;
}

CFrameBar::~CFrameBar()
{
	if (m_ImageList)
		delete m_ImageList;
}

IMPLEMENT_DYNAMIC(CFrameBar, CControlBar)

BEGIN_MESSAGE_MAP(CFrameBar, CControlBar)
	//{{AFX_MSG_MAP(CFrameBar)
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_WM_SETCURSOR()
	ON_WM_WINDOWPOSCHANGED()
	ON_WM_NCPAINT()
	ON_WM_NCLBUTTONDOWN()
	ON_WM_NCHITTEST()
	ON_WM_NCCALCSIZE()
	ON_WM_LBUTTONDOWN()
	ON_WM_CAPTURECHANGED()
	ON_WM_LBUTTONDBLCLK()
	ON_WM_PAINT()
	ON_WM_CREATE()
	ON_UPDATE_COMMAND_UI(IDC_BUTTON_CLOSE, OnUpdateButtonClose)
	ON_COMMAND(IDC_BUTTON_CLOSE, OnButtonClose)
	ON_COMMAND(IDC_BUTTON_MINI, OnButtonMinimize)
	ON_UPDATE_COMMAND_UI(IDC_BUTTON_MINI, OnUpdateButtonMinimize)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CFrameBar message handlers

void CFrameBar::OnUpdateCmdUI(CFrameWnd* pTarget, BOOL bDisableIfNoHndler)
{
    UpdateDialogControls(pTarget, bDisableIfNoHndler);
}

BOOL CFrameBar::Create(CWnd* pParentWnd,
                       UINT nFrameBarID,
                       CWnd* pMsgWnd,
                       LPCTSTR lpszWindowName,
                       CVisBtns Btns, DWORD dwStyle)
{
	ASSERT_VALID(pParentWnd);
	m_pChild = NULL;
	// save the style
	SetBarStyle(dwStyle & CBRS_ALL);
	CString wndclass = ::AfxRegisterWndClass(CS_DBLCLKS,
        ::LoadCursor(NULL, IDC_ARROW), ::GetSysColorBrush(COLOR_BTNFACE), 0);
	dwStyle &= ~CBRS_ALL;
	dwStyle &= WS_VISIBLE | WS_CHILD;
	m_Buttons = Btns;
	m_pMsgWnd = pMsgWnd;
	if (m_Buttons != btNone)
	{
		m_ImageList = new CImageList();
		m_ImageList->Create(IDB_BUTTONS, BUTTON_WIDTH, 0, RGB(0, 255, 0));
	}
	return CWnd::Create(wndclass, lpszWindowName, dwStyle, 
                        CRect(0, 0, 0, 0), pParentWnd, nFrameBarID);
}

void CFrameBar::AttachChild(CWnd* pChild, BOOL bAlignChild)
{
	ASSERT_VALID(pChild);
	m_pChild = pChild;
	if (!bAlignChild)
	{
	    CRect rc;
		m_pChild->GetWindowRect(rc);
		m_sizeHorz = m_sizeVert = m_sizeFloat = rc.Size();
		m_sizeHorz.cy += EDGE_WIDTH + 2 * BORDER_WIDTH;
		m_sizeVert.cx += EDGE_WIDTH + 2 * BORDER_WIDTH;
	}
}

void CFrameBar::Open(const CRect rc, BOOL bMaximized)
{
	((CFrameWnd*)GetParent())->ShowControlBar(this, TRUE, FALSE);
	if (!bMaximized)
	{
		MoveWindow(rc);
		CRect rect = rc;
		(m_pDockContext->m_pDockSite)->ClientToScreen(rect);
		(m_pDockContext->m_pDockSite)->FloatControlBar(this, rect.TopLeft(),
                                                       CBRS_ALIGN_BOTTOM);
		m_pDockContext->m_ptMRUFloatPos = rect.TopLeft();
	}
}

void CFrameBar::Open()
{
	((CFrameWnd*)GetParent())->ShowControlBar(this, TRUE, FALSE);
}

void CFrameBar::Close()
{
	((CFrameWnd*)GetParent())->ShowControlBar(this, FALSE, FALSE);
	if (m_pMsgWnd)
		m_pMsgWnd->PostMessage(FBM_CLOSED, 0, (LPARAM)m_hWnd);
}


CSize CFrameBar::CalcFixedLayout(BOOL bStretch, BOOL bHorz)
{
	CRect rc;
	
	m_pDockSite->GetControlBar(AFX_IDW_DOCKBAR_TOP)->GetWindowRect(rc);
	int nHorzDockBarWidth = bStretch ? 32767 : rc.Width() + 4;
	m_pDockSite->GetControlBar(AFX_IDW_DOCKBAR_LEFT)->GetWindowRect(rc);
	int nVertDockBarHeight = bStretch ? 32767 : rc.Height() + 4;
	if (bHorz)
		return CSize(nHorzDockBarWidth, m_sizeHorz.cy);
	else
		return CSize(m_sizeVert.cx, nVertDockBarHeight);
}

CSize CFrameBar::CalcDynamicLayout(int nLength, DWORD dwMode)
{
	if (dwMode & (LM_HORZDOCK | LM_VERTDOCK))
	{
		if (nLength == -1)
			GetDockingFrame()->DelayRecalcLayout();
		return CControlBar::CalcDynamicLayout(nLength,dwMode);
	}
	if (dwMode & LM_MRUWIDTH)
		return m_sizeFloat;
	if (dwMode & LM_COMMIT)
	{
		m_sizeFloat.cx = nLength;
		return m_sizeFloat;
	}
	if (dwMode & LM_LENGTHY)
		return CSize(m_sizeFloat.cx,
		m_sizeFloat.cy = max(m_sizeMin.cy, nLength));
	else
		return CSize(max(m_sizeMin.cx, nLength), m_sizeFloat.cy);
}

void CFrameBar::MoveWindow(int x, int y, int nWidth, int nHeight,
                           BOOL bRepaint)
{
	if (IsFloating())
		m_sizeFloat = CSize(nWidth, nHeight);
	else
	{
		if (IsHorzDocked())
			m_sizeHorz.cy = nHeight;
		else
			m_sizeVert.cx = nWidth;
	}
	CWnd::MoveWindow(x, y, nWidth, nHeight, bRepaint);
	GetDockingFrame()->ShowControlBar(this, IsWindowVisible(), FALSE);
}

void CFrameBar::MoveWindow( LPCRECT lpRect, BOOL bRepaint)
{
	MoveWindow(lpRect->left, lpRect->top, lpRect->right - lpRect->left,
               lpRect->bottom - lpRect->top, bRepaint);
}


void CFrameBar::OnWindowPosChanged(WINDOWPOS FAR* lpwndpos) 
{
	CControlBar::OnWindowPosChanged(lpwndpos);
	if (m_pChild)
	{
		// Find on which side are we docked
		m_nDockBarID = GetParent()->GetDlgCtrlID();
		if (m_bInRecalcNC) 
		{
			CRect rc;
			GetFreeRect(rc);
			m_pChild->MoveWindow(rc);
			return;
		}
		if (!m_bInRecalcNC)
		{
		
            m_bInRecalcNC = TRUE;
			// Force recalc the non-client area
/*			SetWindowPos(NULL, 0, 0, 0, 0,
				SWP_NOMOVE | SWP_NOSIZE |
				SWP_NOACTIVATE | SWP_NOZORDER |
				SWP_FRAMECHANGED);
*/
			SetWindowPos(NULL, 0, 0, 0, 0,
				SWP_NOMOVE | SWP_NOSIZE |
				//SWP_NOACTIVATE | 
                SWP_NOZORDER | 
SWP_NOOWNERZORDER |   SWP_NOSENDCHANGING|   SWP_DRAWFRAME | SWP_NOCOPYBITS |  SWP_NOREDRAW | SWP_NOREPOSITION |
// no |WM_NCCALCSIZE |
// no SWP_SHOWWINDOW |
				SWP_FRAMECHANGED);

			m_bInRecalcNC = FALSE;
		}
		if (m_Buttons != btNone)
		{
			ASSERT(m_ImageList);
			if (IsFloating()) 
			{
				m_btnClose.ShowWindow(SW_HIDE);
				if (m_Buttons == btBoth)
					m_btnMinim.ShowWindow(SW_HIDE);
				return;
			}
			else 
			{
				m_btnClose.ShowWindow(SW_SHOW);
				if (m_Buttons == btBoth)
					m_btnMinim.ShowWindow(SW_SHOW);
			}
			CRect rcClose(GetButtonRect());
			CRect rcMinim(GetButtonRect());
			if (IsHorzDocked()) 
			{
				if (m_Buttons == btBoth)
				{
					rcMinim.OffsetRect(0, 14);
					m_btnMinim.SetIcon(m_ImageList->ExtractIcon(2));
				}
			}
			else 
			{
				rcClose.OffsetRect(14, 0);
				if (m_Buttons == btBoth)
					m_btnMinim.SetIcon(m_ImageList->ExtractIcon(1));
			}
			m_btnClose.MoveWindow(rcClose);
			if (m_Buttons == btBoth)
				m_btnMinim.MoveWindow(rcMinim);
		}
		Invalidate();
	}
}

BOOL CFrameBar::OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message)
{
	if ((nHitTest != HTSIZE) || m_bTracking)
		return CControlBar::OnSetCursor(pWnd, nHitTest, message);
	
	if (IsHorzDocked())
		SetCursor(LoadCursor(NULL, IDC_SIZENS));
	else
		SetCursor(LoadCursor(NULL, IDC_SIZEWE));
	return TRUE;
}

BOOL CFrameBar::IsHorzDocked() const
{
	return (m_nDockBarID == AFX_IDW_DOCKBAR_TOP ||
		    m_nDockBarID == AFX_IDW_DOCKBAR_BOTTOM);
}

BOOL CFrameBar::IsVertDocked() const
{
	return (m_nDockBarID == AFX_IDW_DOCKBAR_LEFT ||
		    m_nDockBarID == AFX_IDW_DOCKBAR_RIGHT);
}

void CFrameBar::OnNcCalcSize(BOOL bCalcValidRects,
                             NCCALCSIZE_PARAMS FAR* lpncsp)
{
	// Compute the rectangle of the mobile edge
	GetWindowRect(m_rectBorder);
	m_rectBorder.OffsetRect(-m_rectBorder.left, -m_rectBorder.top);
	m_rectBorder.DeflateRect(1, 1);
	
	CRect rcWnd = lpncsp->rgrc[0];
	DWORD dwBorderStyle = m_dwStyle | CBRS_BORDER_ANY;
	
	switch (m_nDockBarID)
	{
	case AFX_IDW_DOCKBAR_TOP:
		dwBorderStyle &= ~CBRS_BORDER_BOTTOM;
		rcWnd.DeflateRect(2, 2, 2, EDGE_WIDTH + 2);
		m_rectBorder.top = m_rectBorder.bottom - EDGE_WIDTH;
		break;
	case AFX_IDW_DOCKBAR_BOTTOM:
		dwBorderStyle &= ~CBRS_BORDER_TOP;
		rcWnd.DeflateRect(2, EDGE_WIDTH + 2, 2, 2);
		m_rectBorder.bottom = m_rectBorder.top + EDGE_WIDTH;
		break;
	case AFX_IDW_DOCKBAR_LEFT:
		dwBorderStyle &= ~CBRS_BORDER_RIGHT;
		rcWnd.DeflateRect(2, 2, EDGE_WIDTH + 2, 6);
		m_rectBorder.left = m_rectBorder.right - EDGE_WIDTH;
		break;
	case AFX_IDW_DOCKBAR_RIGHT:
		dwBorderStyle &= ~CBRS_BORDER_LEFT;
		rcWnd.DeflateRect(EDGE_WIDTH + 2, 2, 2, 6);
		m_rectBorder.right = m_rectBorder.left + EDGE_WIDTH;
		break;
	default:
		m_rectBorder.SetRectEmpty();
		break;
	}
	lpncsp->rgrc[0] = rcWnd;
	SetBarStyle(dwBorderStyle);
}

void CFrameBar::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	DrawGripper(&dc);
}

void CFrameBar::OnNcPaint() 
{
	// get window DC that is clipped to the non-client area
	CWindowDC dc(this);
	CRect rectWindow;
	GetWindowRect(rectWindow);
	ScreenToClient(rectWindow);
	CRect rectClient;
	GetClientRect(rectClient);
	rectClient.OffsetRect(-rectWindow.left, -rectWindow.top);
	dc.ExcludeClipRect(rectClient);	
	// erase NC background the hard way
	dc.FillRect(rectWindow, &CBrush(::GetSysColor(COLOR_BTNFACE)));	
	// draw borders in non-client area
	rectWindow.OffsetRect(-rectWindow.left, -rectWindow.top);
	DrawBorders(&dc, rectWindow);	
	// paint the mobile edge
	dc.Draw3dRect(m_rectBorder, ::GetSysColor(COLOR_BTNHIGHLIGHT),
		::GetSysColor(COLOR_BTNSHADOW));	
	// ReleaseDC(&dc);
}

UINT CFrameBar::OnNcHitTest(CPoint point) 
{
	if (IsFloating())
		return CControlBar::OnNcHitTest(point);
	CRect rc;
	GetWindowRect(rc);
	point.Offset(-rc.left, -rc.top);
	if (m_rectBorder.PtInRect(point))
		return HTSIZE;
	else
		return HTCLIENT;
}

BOOL CFrameBar::IsFloating() const
{
	return (!IsHorzDocked() && !IsVertDocked());
}

void CFrameBar::StartTracking()
{
	SetCapture();
	// make sure no updates are pending
	RedrawWindow(NULL, NULL, RDW_ALLCHILDREN | RDW_UPDATENOW);
	m_pDockSite->LockWindowUpdate();
	m_ptOld = m_rectBorder.CenterPoint();
	m_bTracking = TRUE;
	m_rectTracker = m_rectBorder;
	if (!IsHorzDocked()) m_rectTracker.bottom -= 4;
	OnInvertTracker(m_rectTracker);
}

void CFrameBar::StopTracking(BOOL bAccept)
{
	OnInvertTracker(m_rectTracker);
	m_pDockSite->UnlockWindowUpdate();
	m_bTracking = FALSE;
	ReleaseCapture();
	if (!bAccept)
		return;
	int maxsize, minsize, newsize;
	CRect rcc;
	m_pDockSite->GetClientRect(rcc);
	newsize = IsHorzDocked() ? m_sizeHorz.cy : m_sizeVert.cx;
	maxsize = newsize + (IsHorzDocked() ? rcc.Height() : rcc.Width());
	minsize = IsHorzDocked() ? m_sizeMin.cy : m_sizeMin.cx;
	CPoint point = m_rectTracker.CenterPoint();
	switch (m_nDockBarID)
	{
	case AFX_IDW_DOCKBAR_TOP:
		newsize += point.y - m_ptOld.y;
		break;
	case AFX_IDW_DOCKBAR_BOTTOM:
		newsize += -point.y + m_ptOld.y;
		break;
	case AFX_IDW_DOCKBAR_LEFT:
		newsize += point.x - m_ptOld.x;
		break;
	case AFX_IDW_DOCKBAR_RIGHT:
		newsize += -point.x + m_ptOld.x;
		break;
	}
	newsize = max(minsize, min(maxsize, newsize));
	if (IsHorzDocked())
		m_sizeHorz.cy = newsize;
	else
		m_sizeVert.cx = newsize;
	m_pDockSite->DelayRecalcLayout();
}

void CFrameBar::OnInvertTracker(const CRect &rect)
{
	ASSERT_VALID(this);
	ASSERT(!rect.IsRectEmpty());
	ASSERT(m_bTracking);
	CRect rct = rect, rcc, rcf;
	GetWindowRect(rcc);
	m_pDockSite->GetWindowRect(rcf);
	rct.OffsetRect(rcc.left - rcf.left, rcc.top - rcf.top);
	rct.DeflateRect(1, 1);
	CDC* pDC = m_pDockSite->GetDCEx(NULL, 
                                    DCX_WINDOW|DCX_CACHE|DCX_LOCKWINDOWUPDATE);
	CBrush* pBrush = CDC::GetHalftoneBrush();
	HBRUSH hOldBrush = NULL;
	if (pBrush != NULL)
		hOldBrush = (HBRUSH)SelectObject(pDC->m_hDC, pBrush->m_hObject);
	pDC->PatBlt(rct.left, rct.top, rct.Width(), rct.Height(), PATINVERT);
	if (hOldBrush != NULL)
		SelectObject(pDC->m_hDC, hOldBrush);
	m_pDockSite->ReleaseDC(pDC);
}

void CFrameBar::OnCaptureChanged(CWnd* pWnd) 
{
	if (m_bTracking && pWnd != this)
		StopTracking(FALSE); // cancel tracking
	CControlBar::OnCaptureChanged(pWnd);
}

void CFrameBar::OnNcLButtonDown(UINT nHitTest, CPoint point) 
{
	if (m_bTracking)
		return;
	if ((nHitTest == HTSIZE) && !IsFloating())
		StartTracking();
	else    
		CControlBar::OnNcLButtonDown(nHitTest, point);
}

void CFrameBar::OnMouseMove(UINT nFlags, CPoint point) 
{
	if (IsFloating() || !m_bTracking) {
		CControlBar::OnMouseMove(nFlags, point);
		return;
	}
	CPoint cpt = m_rectTracker.CenterPoint();
	ClientToWnd(point);
	if (IsHorzDocked()) {
		if (cpt.y != point.y) {
			OnInvertTracker(m_rectTracker);
			m_rectTracker.OffsetRect(0, point.y - cpt.y);
			OnInvertTracker(m_rectTracker);
		}
	}
	else {
		if (cpt.x != point.x) {
			OnInvertTracker(m_rectTracker);
			m_rectTracker.OffsetRect(point.x - cpt.x, 0);
			OnInvertTracker(m_rectTracker);
		}
	}
}

void CFrameBar::OnLButtonDown(UINT nFlags, CPoint point) 
{
	if (m_pDockBar != NULL)
	{
		// start the drag
		ASSERT(m_pDockContext != NULL);
		ClientToScreen(&point);
		m_pDockContext->StartDrag(point);
	}
	else
		CControlBar::OnLButtonDown(nFlags, point);
}

void CFrameBar::OnLButtonUp(UINT nFlags, CPoint point) 
{
	if (!m_bTracking)
		CControlBar::OnLButtonUp(nFlags, point);
	else
	{
		ClientToWnd(point);
		StopTracking(TRUE);
	}
}

void CFrameBar::OnLButtonDblClk(UINT nFlags, CPoint point) 
{
	if (m_pDockBar != NULL)
	{
		// toggle docking
		ASSERT(m_pDockContext != NULL);
		m_pDockContext->ToggleDocking();
	}
	else
		CControlBar::OnLButtonDblClk(nFlags, point);
}

CPoint& CFrameBar::ClientToWnd(CPoint &point)
{
	point.Offset(BORDER_WIDTH, BORDER_WIDTH);
	if (m_nDockBarID == AFX_IDW_DOCKBAR_BOTTOM)
		point.y += EDGE_WIDTH;
	else if (m_nDockBarID == AFX_IDW_DOCKBAR_RIGHT)
		point.x += EDGE_WIDTH;
	return point;
}

CRect CFrameBar::GetButtonRect()
{
	CRect rect;
	GetClientRect(rect);
	rect.OffsetRect(-rect.left, -rect.top);
	if(IsHorzDocked()) 
	{
		rect.top += BORDER_WIDTH;
		rect.bottom = rect.top + BUTTON_WIDTH;
		rect.left += 1;
		rect.right = rect.left + BUTTON_WIDTH;
	}
	else
	{
		rect.right -= 16;
		rect.left = rect.right - BUTTON_WIDTH;
		rect.top += 2;
		rect.bottom = rect.top + BUTTON_WIDTH;
	}
	return rect;
}

CRect CFrameBar::GetGripperRect()
{
	CRect rect;
	GetClientRect(rect);
	rect.OffsetRect(-rect.left, -rect.top);
	rect.DeflateRect(BORDER_WIDTH, BORDER_WIDTH);
	if(IsHorzDocked()) 
	{
		rect.left += 1;
		rect.right = rect.left + 3;
		rect.bottom	-= 1;
		switch (m_Buttons)
		{
		case btBoth:
			rect.top += 17;
		case btClose:
			rect.top += 14;
		case btNone:
			rect.top += 1;
		}
	}
	else 
	{
		rect.top += 2;
		rect.bottom = rect.top + 3;
		switch (m_Buttons)
		{
		case btBoth:
			rect.right -= 15;
		case btClose:
			rect.right -= 13;
		case btNone:
			rect.right -= 2;
		}
	}
	return rect;
}

void CFrameBar::DrawGripper(CDC* pDC)
{
	if (IsFloating())
		return;
	if (m_bGripper)
	{
		// draw the gripper.
		CRect rect(GetGripperRect());
		pDC->Draw3dRect(rect, ::GetSysColor(COLOR_BTNHIGHLIGHT),
			::GetSysColor(COLOR_BTNSHADOW));		
		if(IsHorzDocked())
			rect.OffsetRect(4, 0);
		else
			rect.OffsetRect(0, 4);		
		pDC->Draw3dRect(rect, ::GetSysColor(COLOR_BTNHIGHLIGHT),
			::GetSysColor(COLOR_BTNSHADOW));
	}    
	m_pDockSite->RecalcLayout();
}

int CFrameBar::OnCreate(LPCREATESTRUCT lpCreateStruct) 
{
	if (CControlBar::OnCreate(lpCreateStruct) == -1)
		return -1;
	if (m_Buttons != btNone)
	{
		ASSERT(m_ImageList);
		if (!m_btnClose.Create(NULL, 
            WS_CHILD | WS_VISIBLE | BS_NOTIFY | BS_OWNERDRAW | BS_ICON,
			CRect(0,0,0,0), this, IDC_BUTTON_CLOSE))
		{
			TRACE0("Unable to create CFrameBar close button\n");
			return -1;
		}
		if(!m_btnMinim.Create(NULL,
            WS_CHILD | WS_VISIBLE | BS_NOTIFY | BS_OWNERDRAW | BS_ICON,
			CRect(0,0,0,0), this, IDC_BUTTON_MINI))
		{
			TRACE0("Unable to create CFrameBar close button\n");
			return -1;
		}
		m_btnClose.SetIcon(m_ImageList->ExtractIcon(0));
	}
	return 0;
}

void CFrameBar::OnButtonClose()
{
	GetDockingFrame()->ShowControlBar(this, FALSE, FALSE);
	if (m_pMsgWnd)
		m_pMsgWnd->PostMessage(FBM_CLOSED, 0, (LPARAM)m_hWnd);
}

void CFrameBar::OnUpdateButtonClose(CCmdUI* pCmdUI)
{
	pCmdUI->Enable(true);
}

void CFrameBar::OnButtonMinimize()
{
	m_pDockContext->ToggleDocking();
}

void CFrameBar::OnUpdateButtonMinimize(CCmdUI* pCmdUI)
{
	pCmdUI->Enable(true);
}

void CFrameBar::GetFreeRect(LPRECT lpRect) const
{
	GetClientRect(lpRect);
	lpRect->left += BORDER_WIDTH;
	lpRect->right -= BORDER_WIDTH;
	lpRect->top += BORDER_WIDTH;
	lpRect->bottom -= BORDER_WIDTH;
	if (IsFloating())
		return;
	if (IsHorzDocked())
	{
		lpRect->left += BUTTON_WIDTH + BORDER_WIDTH;
		lpRect->right -= BUTTON_WIDTH + BORDER_WIDTH;
	}
	else
	{
		lpRect->top += BUTTON_WIDTH + BORDER_WIDTH;
		lpRect->bottom -= BUTTON_WIDTH + BORDER_WIDTH;
	}
}
