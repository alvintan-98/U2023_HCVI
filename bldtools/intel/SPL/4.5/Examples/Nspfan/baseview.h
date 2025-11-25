
/*
//
//               INTEL CORPORATION PROPRIETARY INFORMATION
//  This software is supplied under the terms of a license agreement or
//  nondisclosure agreement with Intel Corporation and may not be copied
//  or disclosed except in accordance with the terms of that agreement.
//        Copyright (c) 1998-2000 Intel Corporation. All Rights Reserved.
//
//
//  baseview.h
//
*/

#ifndef __BASEVIEW_H__
#define __BASEVIEW_H__


#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000


#ifdef _FULLDIAG
#pragma message("  baseview.h")
#endif


#ifndef __STDAFX_H__
#include "stdafx.h"
#endif
#ifndef __AFXWIN_H__
#include "afxwin.h"
#endif




class CBaseView : public CStatic
{
public:
  CBaseView();
  ~CBaseView();

  BOOL Create(CWnd* parent,int nResourceID);

  void Clear(void);

  CGdiObject* SelectStockObject(int index);
  CPen* SelectObject(CPen* pen);
  CBrush* SelectObject(CBrush* brush);
  CPoint MoveTo(int x,int y);
  BOOL LineTo(int x,int y);
  BOOL SetPixelV(int x,int y,COLORREF color);
  BOOL PolyLine(POINT* points,int num_points);
  BOOL PatBlt(int x0,int y0,int x1,int y1,int op);
  void FillSolidRect(int x0,int y0,int x1,int y1,COLORREF color);

  BOOL TextOut(int x,int y,CString& str);

  void OnPaint(void);
  void RePaint(void);

  int GetWidth(void);
  int GetHeight(void);

private:
  CDC     m_memDC;
  CBitmap m_vwnd;
  CBrush  m_brush;
  CRect   m_rect;
  CWnd*   m_pWndParent;
  CWnd*   m_pWndView;

}; // class CBaseView


#endif // __BASEVIEW_H__
