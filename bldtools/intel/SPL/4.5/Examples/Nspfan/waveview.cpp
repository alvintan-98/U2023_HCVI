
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
#ifndef __WAVEVIEW_H__
#include "waveview.h"
#endif


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif




CWaveView::CWaveView()
{
  TRACE("-> constructor CWaveView\n");

  m_pos_x  = 20;
  m_buffer = NULL;
  m_points = NULL;

  TRACE("<- constructor CWaveView\n");

  return;
} // default ctor


CWaveView::~CWaveView()
{
  TRACE("-> destructor CWaveView\n");

  if(NULL != m_buffer)
  {
    TRACE("  delete m_buffer [0x%08X]\n",m_buffer);
    delete[] m_buffer;
  }

  if(NULL != m_points)
  {
    TRACE("  delete m_points [0x%08X]\n",m_points);
    delete[] m_points;
  }

  TRACE("<- destructor CWaveView\n");

  return;
} // dtor




BOOL CWaveView::Create(CWnd* pParentWnd,int nResourceID)
{
  BOOL bres;

  TRACE("-> CWaveView::Create\n");

  bres = CBaseView::Create(pParentWnd,nResourceID);
  if(FALSE == bres)
  {
    TRACE("  can't create CBaseView\n");
    goto Exit;
  }

  bres = m_sclPen.CreatePen(PS_SOLID,0,RGB(0,128,0));
  if(FALSE == bres)
  {
    TRACE("  can't create pen for scale\n");
    goto Exit;
  }

  bres = m_sigPen.CreatePen(PS_SOLID,0,RGB(0,255,0));
  if(FALSE == bres)
  {
    TRACE("  can't create pen for signal\n");
    goto Exit;
  }

  bres = DrawScale();
  if(FALSE == bres)
  {
    TRACE("  can't draw scale\n");
    goto Exit;
  }

Exit:

  TRACE("<- CWaveView::Create\n");

  return bres;
} // CWaveView::Create()


void CWaveView::Initialize(CWaveFormat& format,int buff_len)
{
  TRACE("-> CWaveView::Initialize\n");

  m_waveFormat = format;

  if(NULL != m_buffer)
  {
    TRACE("  delete m_buffer [0x%08X]\n",m_buffer);
    delete[] m_buffer;
    m_buffer = NULL;
  }

  if(NULL != m_points)
  {
    TRACE("  delete m_points [0x%08X]\n",m_points);
    delete[] m_points;
    m_points = NULL;
  }

  m_buffer = new WORD[buff_len];

  if(NULL == m_buffer)
  {
    TRACE("  can't alloc %d bytes for m_buffer\n",sizeof(WORD)*buff_len);
    goto Exit;
  }

  m_points = new POINT[buff_len];

  if(NULL == m_points)
  {
    TRACE("  can't alloc %d bytes for m_points\n",sizeof(POINT)*buff_len);
    goto Exit;
  }

  TRACE("  alloc %d bytes for m_buffer at 0x%08X\n",
    sizeof(WORD)*buff_len,m_buffer);
  TRACE("  alloc %d bytes for m_points at 0x%08X\n",
    sizeof(POINT)*buff_len,m_points);

Exit:

  TRACE("<- CWaveView::Initialize\n");

  return;
} // CWaveView::Initialize()


void CWaveView::Copy(CWaveHeader* pBuffer)
{
  int scale;
  int height = GetHeight();

  if(m_waveFormat.GetBitsPerSample() == 8) {
    BYTE* ptr = (BYTE*)pBuffer->GetDataPtr();
    scale = 255 / height;
    for(int i = m_pos_x, n = 0; i < GetWidth(); i++, n++) {
      m_buffer[n] = (WORD)ptr[n];
      m_points[n].x = i;
      m_points[n].y = ( (int)m_buffer[n] / scale );
    }
  } else {
    WORD* ptr = (WORD*)pBuffer->GetDataPtr();
    scale = 65535 / height;
    for(int i = m_pos_x, n = 0; i < GetWidth(); i++, n++) {
      m_buffer[n] = (WORD)(ptr[n] + 32767);
      m_points[n].x = i;
      m_points[n].y = ( (int)m_buffer[n] / scale );
    }
  }

  return;
} // CWaveView::Copy()


void CWaveView::Draw(CWaveHeader* pBuffer)
{

  DrawScale();

  Copy(pBuffer);

  CPen* old_pen = SelectObject(&m_sigPen);
  PolyLine(m_points,GetWidth()-m_pos_x);
  SelectObject(old_pen);

  RePaint();

  return;
} // CWaveView::Draw()


BOOL CWaveView::DrawScale(void)
{
  int width = GetWidth() - m_pos_x;

  SelectStockObject(GRAY_BRUSH);
  PatBlt(0,0,m_pos_x,GetHeight(),PATCOPY);

  SelectStockObject(BLACK_PEN);

  MoveTo(15,GetHeight() / 2);
  LineTo(20,GetHeight() / 2);

  MoveTo(15,GetHeight() / 4);
  LineTo(20,GetHeight() / 4);

  MoveTo(15,GetHeight() * 3 / 4);
  LineTo(20,GetHeight() * 3 / 4);

  CPen* old_pen = SelectObject(&m_sclPen);

  MoveTo(m_pos_x,GetHeight() / 2);
  LineTo(GetWidth(),GetHeight() / 2);

  MoveTo(m_pos_x,GetHeight() / 4);
  LineTo(GetWidth(),GetHeight() / 4);

  MoveTo(m_pos_x,GetHeight() * 3 / 4);
  LineTo(GetWidth(),GetHeight() * 3 / 4);

  MoveTo((width / 2) + m_pos_x,0);
  LineTo((width / 2) + m_pos_x,GetHeight());

  MoveTo((width / 4) + m_pos_x,0);
  LineTo((width / 4) + m_pos_x,GetHeight());

  MoveTo((width * 3 / 4) + m_pos_x,0);
  LineTo((width * 3 / 4) + m_pos_x,GetHeight());

  SelectObject(old_pen);

  return TRUE;
} // CWaveView::DrawScale()


