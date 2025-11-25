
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
#ifndef __INC_MATH
#include <math.h>
#endif
#ifndef __SPECVIEW_H__
#include "specview.h"
#endif


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif




static const int PITCH_WIDTH      = 5;
static const int FREQ_SCALE_WIDTH = 40;
static const int LEVL_SCALE_PITCH = 8;
static const int LEVL_SCALE_WIDTH = 50;


CSpectrumView::CSpectrumView()
{
  TRACE("-> constructor spectrumView object\n");

  m_x         = FREQ_SCALE_WIDTH;
  m_y         = 0;
  m_precision = 0;
  m_order     = 0;
  m_length    = 0;
  m_factor    = 0;
  m_ibuffer   = NULL;
  m_imag      = NULL;
  m_fbuffer   = NULL;
  m_fmag      = NULL;

  m_num_pitch = LEVL_SCALE_PITCH;
  m_colors.SetSize(m_num_pitch);
  m_strings.SetSize(m_num_pitch);

  TRACE("<- constructor spectrumView object\n");

  return;
} // default ctor


CSpectrumView::~CSpectrumView()
{
  TRACE("-> destructor spectrumView object\n");

  if(NULL != m_ibuffer)
  {
    TRACE("  delete m_ibuffer [0x%08X]\n",m_ibuffer);
    nspFree(m_ibuffer);
  }

  if(NULL != m_fbuffer)
  {
    TRACE("  delete m_fbuffer [0x%08X]\n",m_fbuffer);
    nspFree(m_fbuffer);
  }

  if(NULL != m_imag)
  {
    TRACE("  delete m_imag [0x%08X]\n",m_imag);
    nspFree(m_imag);
  }

  if(NULL != m_fmag)
  {
    TRACE("  delete m_fmag [0x%08X]\n",m_fmag);
    nspFree(m_fmag);
  }

  // delete twiddle tables...
  nspwRealFft(NULL,m_order,NSP_Free,NSP_NO_SCALE,NULL);
  nspsRealFft(NULL,m_order,NSP_Free);

  m_colors.RemoveAll();
  m_strings.RemoveAll();

  TRACE("<- destructor spectrumView object\n");

  return;
} // dtor




BOOL CSpectrumView::Create(CWnd* pParentWnd,int nResourceID)
{
  return CBaseView::Create(pParentWnd,nResourceID);
} // CSpectrumView::Create()


COLORREF CSpectrumView::MapColor(double dB)
{
  COLORREF color;

    if(dB < -50) {
      // amplitude     0 ...   103
      color = RGB(0,0,0);
    } else if(dB < -45) {
      // amplitude   103 ...   185
      color = RGB(64,64,64);
    } else if(dB < -40) {
      // amplitude   185 ...   327
      color = RGB(0,0,128);
    } else if(dB < -35) {
      // amplitude   327 ...   585
      color = RGB(0,0,255);
    } else if(dB < -30) {
      // amplitude   587 ...  1057
//      color = RGB(0,255,0);
      color = RGB(255,0,0);
    } else if(dB < -25) {
      // amplitude  1057 ...  1840
//      color = RGB(255,255,0);
      color = RGB(0,255,0);
    } else if(dB < -20) {
      // amplitude  1840 ...  3276
//      color = RGB(128,0,0);
      color = RGB(255,255,0);
    } else {
      // amplitude  3276 ... 32767
//      color = RGB(255,0,0);
      color = RGB(255,255,255);
    }

  return color;
} // CSpectrumView::MapColor()


void CSpectrumView::Draw(CWaveHeader* pBuffer)
{
  int width  = GetWidth();
  int height = GetHeight();

  if(m_precision == 0)
  {
    fCopy(pBuffer);
    fFft();
  } else {
    iCopy(pBuffer);
    iFft();
  }

  SelectStockObject(BLACK_PEN);
  MoveTo(m_x,m_y);
  LineTo(m_x,height);
  MoveTo(m_x+1,m_y);
  LineTo(m_x+1,height);

  DrawSpectrum();

  m_x += 2;

  if(m_x >= width - LEVL_SCALE_WIDTH - 2)
  {
    m_x = FREQ_SCALE_WIDTH;
  }

  SelectStockObject(WHITE_PEN);
  MoveTo(m_x,m_y);
  LineTo(m_x,height);

  RePaint();

  return;
} // CSpectrumView::Draw()


void CSpectrumView::DrawSpectrum(void)
{
  int      height;
  COLORREF color;

  height = GetHeight();

  if(m_length == 256) {
    
    if(m_precision == 0) {
      for(int i = 0,n = 0; i < height; i++, n += 2) {
        if(i < m_length/2) {
          color = MapColor(Mag2dB(m_fmag[i]));
          SetPixelV(m_x,  height-n-1,color);
          SetPixelV(m_x+1,height-n-1,color);
          SetPixelV(m_x,  height-n-2,color);
          SetPixelV(m_x+1,height-n-2,color);
        }
      }
    } else {
      for(int i = 0,n = 0; i < height; i++, n += 2) {
        if(i < m_length/2) {
          color = MapColor(Mag2dB(m_imag[i]));
          SetPixelV(m_x,  height-n-1,color);
          SetPixelV(m_x+1,height-n-1,color);
          SetPixelV(m_x,  height-n-2,color);
          SetPixelV(m_x+1,height-n-2,color);
        }
      }
    }
    
  } else if(m_length == 512) {
    
    if(m_precision == 0) {
      for(int i = 0; i < height; i++) {
        if(i < m_length/2) {
          color = MapColor(Mag2dB(m_fmag[i]));
          SetPixelV(m_x,  height-i-1,color);
          SetPixelV(m_x+1,height-i-1,color);
        }
      }
    } else {
      for(int i = 0; i < GetHeight(); i++) {
        if(i < m_length/2) {
          color = MapColor(Mag2dB(m_imag[i]));
          SetPixelV(m_x,  height-i-1,color);
          SetPixelV(m_x+1,height-i-1,color);
        }
      }
    }
    
  } else if(m_length == 1024) {
    
    if(m_precision == 0) {
      for(int i = 0, n = 0; i < m_length/2; i+=2, n++) {
        if(i < m_length/2) {
          color = MapColor(Mag2dB(m_fmag[i]));
          SetPixelV(m_x,  height-n-1,color);
          SetPixelV(m_x+1,height-n-1,color);
        }
      }
    } else {
      for(int i = 0, n = 0; i < m_length/2; i+=2, n++) {
        if(i < m_length/2) {
          color = MapColor(Mag2dB(m_imag[i]));
          SetPixelV(m_x,  height-n-1,color);
          SetPixelV(m_x+1,height-n-1,color);
        }
      }
    }
    
  } else if(m_length == 2048) {
    
    if(m_precision == 0) {
      for(int i = 0, n = 0; i < m_length/2; i+=3, n++) {
        if(i < m_length/2) {
          color = MapColor(Mag2dB(m_fmag[i]));
          SetPixelV(m_x,  height-n-1,color);
          SetPixelV(m_x+1,height-n-1,color);
        }
      }
    } else {
      for(int i = 0, n = 0; i < m_length/2; i+=3, n++) {
        if(i < m_length/2) {
          color = MapColor(Mag2dB(m_imag[i]));
          SetPixelV(m_x,  height-n-1,color);
          SetPixelV(m_x+1,height-n-1,color);
        }
      }
    }
    
  }


  return;
} // CSpectrumView::DrawSpectrum()


void CSpectrumView::DrawScale(int rate,int points)
{
  int width  = GetWidth();
  int height = GetHeight();
  int del = (1000*points)/rate;

  SelectStockObject(BLACK_PEN);
  SelectStockObject(GRAY_BRUSH);
  PatBlt(0,0,FREQ_SCALE_WIDTH,height,PATCOPY);
  PatBlt(width-LEVL_SCALE_WIDTH,0,width,height,PATCOPY);

  if(points == 256) {
    del = del * 2;
  } else if(points == 512) {
    // do nothing
  } else if(points == 1024) {
    del = del / 2;
  } else if(points == 2048) {
    del = del / 3;
  }

  CString strHz("   Hz");
  TextOut(PITCH_WIDTH,0,strHz);

  CString str;

  for(int i = del, n = 1; i < height; i+=del, n++)
  {
    str.Format("%d",n*1000);
    TextOut(PITCH_WIDTH,height-i,str);
    MoveTo(FREQ_SCALE_WIDTH-PITCH_WIDTH,height-i);
    LineTo(FREQ_SCALE_WIDTH,height-i);
  }

  DrawLevelScale();
  RePaint();

  return;
} // CSpectrumView::DrawScale()


BOOL CSpectrumView::DrawLevelScale(void)
{
  BOOL bres = TRUE;

  int x0 = GetWidth()-LEVL_SCALE_WIDTH;
  int y0 = 0;
  int x1 = LEVL_SCALE_WIDTH  / 3;
  int y1 = GetHeight() / m_num_pitch;
  int yc = y1;

  m_colors[0] = RGB(0,0,0);
  m_colors[1] = RGB(64,64,64);
  m_colors[2] = RGB(0,0,128);
  m_colors[3] = RGB(0,0,255);
  m_colors[4] = RGB(255,0,0);
  m_colors[5] = RGB(0,255,0);
  m_colors[6] = RGB(255,255,0);
  m_colors[7] = RGB(255,255,255);
//  m_colors[4] = RGB(0,255,0);
//  m_colors[5] = RGB(255,255,0);
//  m_colors[6] = RGB(128,0,0);
//  m_colors[7] = RGB(255,0,0);

  m_strings[0] = " 50 dB";
  m_strings[1] = " 45 dB";
  m_strings[2] = " 40 dB";
  m_strings[3] = " 35 dB";
  m_strings[4] = " 30 dB";
  m_strings[5] = " 25 dB";
  m_strings[6] = " 20 dB";
  m_strings[7] = " 15 dB";

  for(int i = 0; i < m_num_pitch; i++, y0 += y1, yc += y1) {
    TextOut(x0+x1,y1*i,m_strings[i]);
    FillSolidRect(x0,y0,x1,yc,m_colors[i]);
  }

  return bres;
} // CSpectrumView::DrawLevelScale()


void CSpectrumView::iFft(void)
{
  int factor = 0;
  m_factor = 0;
  nspwWinHamming(m_ibuffer,m_length);
  nspwRealFft(m_ibuffer,m_order,NSP_Forw,NSP_AUTO_SCALE,&m_factor);
  nspvbMag((WCplx*)m_ibuffer,m_imag,m_length/2,NSP_AUTO_SCALE,&factor);
  m_factor += factor;
  return;
} // CSpectrumView::iFft()


void CSpectrumView::fFft(void)
{
  nspsWinHamming(m_fbuffer,m_length);
  nspsRealFft(m_fbuffer,m_order,NSP_Forw);
  nspcbMag((SCplx*)m_fbuffer,m_fmag,m_length/2);
  return;
} // CSpectrumView::fFft()


double CSpectrumView::Mag2dB(int magnitude)
{
  double dB;
  double SIG_MAX;

  magnitude <<= m_factor;

  // to make log10() happy...
  if(magnitude < 1)
  {
    magnitude = 1;
  }

  if(m_waveFormat.GetBitsPerSample() == 8)
  {
    SIG_MAX = (double)127.0;
  } else {
    SIG_MAX = (double)32767.0;
  }

  dB = 20 * log10( magnitude / (SIG_MAX * m_length));

  return dB;
} // CSpectrumView::Mag2dB()


double CSpectrumView::Mag2dB(float magnitude)
{
  double dB;
  double SIG_MAX;

  // to make log10() happy...
  if(magnitude < (float)1.0) {
    magnitude = (float)1.0;
  }

  if(m_waveFormat.GetBitsPerSample() == 8) {
    SIG_MAX = (double)127.0;
  } else {
    SIG_MAX = (double)32767.0;
  }

  dB = 20 * log10( magnitude / (SIG_MAX * m_length) );

  return dB;
} // CSpectrumView::Mag2dB()


void CSpectrumView::iCopy(CWaveHeader* pBuffer)
{
  if(m_waveFormat.GetBitsPerSample() == 8) {
    BYTE* ptr = (BYTE*)pBuffer->GetDataPtr();
    for(int i = 0; i < (int)pBuffer->GetDataLen(); i++) {
      // make signed from unsigned
      m_ibuffer[i] = (WORD)(ptr[i]-128);
      m_imag[i]    = 0;
    }
  } else {
    WORD* ptr = (WORD*)pBuffer->GetDataPtr();
    for(int i = 0; i < (int)pBuffer->GetDataLen()/2; i++) {
      // already is signed
      m_ibuffer[i] = (WORD)ptr[i];
      m_imag[i]    = 0;
    }
  }
  return;
} // CSpectrumView::iCopy()


void CSpectrumView::fCopy(CWaveHeader* pBuffer)
{
  if(m_waveFormat.GetBitsPerSample() == 8) {
    BYTE* ptr = (BYTE*)pBuffer->GetDataPtr();
    for(int i = 0; i < (int)pBuffer->GetDataLen(); i++) {
      // make signed from unsigned
      m_fbuffer[i] = (float)(ptr[i]-128);
      m_fmag[i]    = (float)0.0;
    }
  } else {
    WORD* ptr = (WORD*)pBuffer->GetDataPtr();
    for(int i = 0; i < (int)pBuffer->GetDataLen()/2; i++) {
      // already is signed
      m_fbuffer[i] = (float)ptr[i];
      m_fmag[i]    = (float)0.0;
    }
  }
  return;
} // CSpectrumView::fCopy()


void CSpectrumView::Initialize(CWaveFormat& format,int points,int precision)
{
  TRACE("-> CSpectrumView::Initialize\n");

  m_precision  = precision;
  m_waveFormat = format;

  if(NULL != m_ibuffer)
  {
    TRACE("  delete m_ibuffer [0x%08X]\n",m_ibuffer);
    nspFree(m_ibuffer);
    m_ibuffer = NULL;
  }

  if(NULL != m_fbuffer)
  {
    TRACE("  delete m_fbuffer [0x%08X]\n",m_fbuffer);
    nspFree(m_fbuffer);
    m_fbuffer = NULL;
  }

  if(NULL != m_imag)
  {
    TRACE("  delete m_imag [0x%08X]\n",m_imag);
    nspFree(m_imag);
    m_imag    = NULL;
  }

  if(NULL != m_fmag)
  {
    TRACE("  delete m_fmag [0x%08X]\n",m_fmag);
    nspFree(m_fmag);
    m_fmag    = NULL;
  }

  if(m_precision == 0)
  {
    m_fbuffer = nspsMalloc(points);
    m_fmag    = nspsMalloc(points);
    TRACE("  allocate m_fbuffer [%d bytes at 0x%08X]\n",
      points*sizeof(float),m_fbuffer);
    TRACE("  allocate m_fmag [%d bytes at 0x%08X]\n",
      points*sizeof(float),m_fmag);
    if(NULL == m_fbuffer || NULL == m_fmag)
    {
      TRACE("  memory allocation problem\n");
      TRACE("  can't allocate %d bytes\n",points*sizeof(float));
    }
  } else {
    m_ibuffer = nspwMalloc(points);
    m_imag    = nspwMalloc(points);
    TRACE("  allocate m_ibuffer [%d bytes at 0x%08X]\n",
      points*sizeof(short),m_ibuffer);
    TRACE("  allocate m_imag [%d bytes at 0x%08X]\n",
      points*sizeof(short),m_imag);
    if(NULL == m_ibuffer || NULL == m_imag)
    {
      TRACE("  memory allocation problem\n");
      TRACE("  can't allocate %d bytes\n",points*sizeof(short));
    }
  }

  m_length = points;
  m_order  = Length2Order(points);

  // initialize twiddle tables for FFT...
  nspwRealFft(NULL,m_order,NSP_Init,NSP_NO_SCALE,NULL);
  nspsRealFft(NULL,m_order,NSP_Init);

  DrawScale(format.GetSamplesPerSec(),points);

  TRACE("<- CSpectrumView::Initialize\n");

  return;
} // CSpectrumView::Initialize()


int CSpectrumView::Length2Order(int length)
{
  int order = 0;

  while(0 != length) {
    length >>= 1;
    order ++;
  }

  order--;

  return order;
} // CSpectrumView::Length2Order()

