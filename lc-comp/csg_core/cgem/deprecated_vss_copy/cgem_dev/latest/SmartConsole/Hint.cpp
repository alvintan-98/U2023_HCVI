// Hint.cpp : implementation file
//

#include "stdafx.h"
#include "Hint.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#define BORDER_OFFSX	3
#define BORDER_OFFSY	1

/////////////////////////////////////////////////////////////////////////////
// CHint

CHint::CHint()
{
}

CHint::~CHint()
{
}


BEGIN_MESSAGE_MAP(CHint, CWnd)
	//{{AFX_MSG_MAP(CHint)
	ON_WM_PAINT()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CHint public members

void CHint::SetPos(const CPoint pt)
{
	CString	str, FntName;
	CDC*	pDC;
	CSize	sz;
	CFont	font, *oldfont;
	CRect	rect;

	GetWindowText(str);
	pDC = GetDC();
	font.CreatePointFont(90, "MS Sans Serif");
	oldfont = pDC->SelectObject(&font);
	sz = pDC->GetTextExtent(str);

	sz.cx += 2 * BORDER_OFFSX;
	sz.cy += 2 * BORDER_OFFSY;
	rect.SetRect(pt, pt + sz);
	MoveWindow(rect);
	pDC->SelectObject(oldfont);
	font.DeleteObject();
	ReleaseDC(pDC);
}

/////////////////////////////////////////////////////////////////////////////
// CHint message handlers

BOOL CHint::Create(CWnd* pParentWnd) 
{	
	return  CWnd::Create(NULL, "", WS_CHILD, CRect(0, 0, 0, 0), pParentWnd, 0);
}

void CHint::OnPaint() 
{
	CPaintDC dc(this); // device context for painting	
	CRect	rect;
	CFont	font, *oldfont;
	CString	str;
	CBrush	brush, *oldbrush;

	GetClientRect(rect);
	dc.SelectStockObject(BLACK_PEN);
	brush.CreateSolidBrush(RGB(255, 255, 180));
	oldbrush = dc.SelectObject(&brush);
	dc.Rectangle(rect);	
	GetWindowText(str);
	font.CreatePointFont(90, "MS Sans Serif");
	oldfont = dc.SelectObject(&font);
	dc.SetBkColor(RGB(255, 255, 180));
	rect.DeflateRect(BORDER_OFFSX, BORDER_OFFSY);
	dc.DrawText(str, rect, DT_CENTER);	
	dc.SelectObject(oldfont);
	dc.SelectObject(oldbrush);
	brush.DeleteObject();
	font.DeleteObject();
}
