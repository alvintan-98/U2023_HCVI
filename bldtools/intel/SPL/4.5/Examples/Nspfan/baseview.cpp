
/*
//
//               INTEL CORPORATION PROPRIETARY INFORMATION
//  This software is supplied under the terms of a license agreement or
//  nondisclosure agreement with Intel Corporation and may not be copied
//  or disclosed except in accordance with the terms of that agreement.
//        Copyright (c) 1998-2000 Intel Corporation. All Rights Reserved.
//
//
//  Created: 08.06.98 18:45:31 by Vladimir V. Dudnik [dudnik@rstl.vniief.ru]
//
*/

#include "stdafx.h"
#ifndef __BASEVIEW_H__
#include "baseview.h"
#endif


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif




CBaseView::CBaseView()
{
  TRACE("-> costructor CBaseView\n");

  m_pWndParent = NULL;
  m_pWndView   = NULL;

  TRACE("<- costructor CBaseView\n");

  return;
} // default ctor


CBaseView::~CBaseView()
{
  TRACE("-> destructor CBaseView\n");
  TRACE("<- destructor CBaseView\n");
  return;
} // dtor




BOOL CBaseView::Create(CWnd* parent,int nResourceID)
{
  TRACE("-> CBaseView::Create\n");

  m_pWndParent = parent;
  m_pWndView   = m_pWndParent->GetDlgItem(nResourceID);

  m_pWndView->GetClientRect(&m_rect);

  CClientDC DC(m_pWndView);

  m_memDC.CreateCompatibleDC(&DC);
  m_vwnd.CreateCompatibleBitmap(&DC,GetWidth(),GetHeight());
  m_memDC.SelectObject(&m_vwnd);

  m_brush.CreateStockObject(BLACK_BRUSH);

  m_memDC.SelectStockObject(WHITE_PEN);
  m_memDC.SelectObject(&m_brush);

  CFont font;
  font.CreatePointFont(80,"font",&DC);
  m_memDC.SelectObject(&font);

  m_memDC.PatBlt(0,0,GetWidth(),GetHeight(),PATCOPY);

  m_memDC.SetBkMode(TRANSPARENT);
  m_memDC.SetTextColor(RGB(0,0,0));

  TRACE("<- CBaseView::Create\n");

  return TRUE;
} // CBaseView::Create()


void CBaseView::Clear(void)
{
  m_memDC.SelectObject(&m_brush);
  m_memDC.PatBlt(0,0,GetWidth(),GetHeight(),PATCOPY);
  m_memDC.MoveTo(0,GetHeight()/2);
  return;
} // CBaseView::Clear()


CGdiObject* CBaseView::SelectStockObject(int index)
{
  return m_memDC.SelectStockObject(index);
} // CBaseView::SelectStockObject()


CPen* CBaseView::SelectObject(CPen* pen)
{
  return m_memDC.SelectObject(pen);
} // CBaseView::SelectObject()


CBrush* CBaseView::SelectObject(CBrush* brush)
{
  return m_memDC.SelectObject(brush);
} // CBaseView::SelectObject()


CPoint CBaseView::MoveTo(int x,int y)
{
  return m_memDC.MoveTo(x,y);
} // CBaseView::MoveTo()


BOOL CBaseView::LineTo(int x,int y)
{
  return m_memDC.LineTo(x,y);
} // CBaseView::LineTo()


BOOL CBaseView::SetPixelV(int x,int y,COLORREF color)
{
  return m_memDC.SetPixelV(x,y,color);
} // CBaseView::SetPixelV()


BOOL CBaseView::PolyLine(POINT* points,int num_points)
{
  return m_memDC.Polyline(points,num_points);
} // CBaseView::PolyLine()


BOOL CBaseView::PatBlt(int x0,int y0,int x1,int y1,int op)
{
  return m_memDC.PatBlt(x0,y0,x1,y1,op);
} // CBaseView::PatBlt()


void CBaseView::FillSolidRect(int x0,int y0,int x1,int y1,COLORREF color)
{
  m_memDC.FillSolidRect(x0,y0,x1,y1,color);
  return;
} // CBaseView::FillSolidRect()


void CBaseView::OnPaint(void)
{
  m_pWndView->Invalidate(FALSE);
  CPaintDC DC(m_pWndView);
  DC.BitBlt(0,0,m_rect.Width(),m_rect.Height(),&m_memDC,0,0,SRCCOPY);
  return;
} // CBaseView::OnPaint()


void CBaseView::RePaint()
{
  CClientDC DC(m_pWndView);
  DC.BitBlt(0,0,GetWidth(),GetHeight(),&m_memDC,0,0,SRCCOPY);
  return;
} // CBaseView::RePaint()


BOOL CBaseView::TextOut(int x,int y,CString& str)
{
  return m_memDC.TextOut(x,y,str);
} // CBaseView::TextOut()


int CBaseView::GetWidth()
{
  return m_rect.Width();
} // CBaseView::GetWidth()


int CBaseView::GetHeight()
{
  return m_rect.Height();
} // CBaseView::GetHeight()

