/*COPYRIGHT**
// -------------------------------------------------------------------------
//               INTEL CORPORATION PROPRIETARY INFORMATION
//  This software is supplied under the terms of the accompanying license
//  agreement or nondisclosure agreement with Intel Corporation and may not
//  be copied or disclosed except in accordance with the terms of that
//  agreement.
//        Copyright (c) 1998-2000 Intel Corporation. All Rights Reserved.
// -------------------------------------------------------------------------
**COPYRIGHT*/

// ZoomWnd.cpp : implementation file
//

#include "stdafx.h"
#include "Shutt.h"
#include "ZoomWnd.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CZoomWnd dialog


CZoomWnd::CZoomWnd(CPoint start, CPoint end, HBITMAP bmp):
    CDialog(), zoom_start(start), zoom_end(end), result(bmp)
{
}

CZoomWnd::CZoomWnd(CWnd* pParent /*=NULL*/)
	: CDialog(CZoomWnd::IDD, pParent)
{
	//{{AFX_DATA_INIT(CZoomWnd)
    // NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void CZoomWnd::DoDataExchange(CDataExchange* pDX)
{ 
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CZoomWnd)
    // NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CZoomWnd, CDialog)
	//{{AFX_MSG_MAP(CZoomWnd)
	ON_WM_PAINT()
	ON_WM_SIZE()
	//}}AFX_MSG_MAP
    END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CZoomWnd message handlers

    void CZoomWnd::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
    CDialog::OnPaint();
    
    dc.SetStretchBltMode(COLORONCOLOR);
    dc.SetMapMode(MM_TEXT);
   
    RECT     r;
    GetClientRect(&r);
        
    CDC      tmp;
    tmp.CreateCompatibleDC(0);
    CBitmap *old = tmp.SelectObject(CBitmap::FromHandle(result));
    
    int      w   = r.right  - r.left;
    int      h   = r.bottom - r.top;

    dc.StretchBlt(r.left,r.top,w,h,&tmp,zoom_start.x,zoom_start.y,
                  zoom_end.x-zoom_start.x,zoom_end.y-zoom_start.y,SRCCOPY);

    tmp.SelectObject(old);

}

void CZoomWnd::ChangeResult(HBITMAP res)
{
    result = res;
}

void CZoomWnd::OnSize(UINT nType, int cx, int cy) 
{
	CDialog::OnSize(nType, cx, cy);
	
	// TODO: Add your message handler code here
    Invalidate(0);
	
}

