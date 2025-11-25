
/*
//
//               INTEL CORPORATION PROPRIETARY INFORMATION
//  This software is supplied under the terms of a license agreement or
//  nondisclosure agreement with Intel Corporation and may not be copied
//  or disclosed except in accordance with the terms of that agreement.
//        Copyright (c) 1998-2000 Intel Corporation. All Rights Reserved.
//
//
//  maindlg.cpp : implementation file
//
//  Created: 08.06.98 17:36:49 by Vladimir V. Dudnik [dudnik@rstl.vniief.ru]
//
*/

#include "stdafx.h"
#ifndef __MAINDLG_H__
#include "maindlg.h"
#endif


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif




BEGIN_MESSAGE_MAP(CMainDlg,CDialog)
  //{{AFX_MSG_MAP(CMainDlg)
  ON_WM_SYSCOMMAND()
  ON_WM_PAINT()
  ON_BN_CLICKED(IDC_BN_START,OnStart)
  ON_BN_CLICKED(IDC_BN_ABOUT,OnAbout)
  ON_WM_QUERYDRAGICON()
  ON_WM_CLOSE()
  ON_BN_CLICKED(IDOK,OnExit)
  ON_CBN_SELENDOK(IDC_FFT_POINTS,OnSelendokFftPoints)
  ON_CBN_SELENDOK(IDC_BIT_DEPTH,OnSelendokBitDepth)
  ON_CBN_SELENDOK(IDC_SAMPLE_RATE,OnSelendokSampleRate)
  ON_CBN_SELENDOK(IDC_FFT_PRECISION,OnSelendokFftPrecision)
  //}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CMainDlg dialog

CMainDlg::CMainDlg(CWnd* pParent)
  : CDialog(CMainDlg::IDD,pParent)
{
  TRACE("-> constructor CMainDlg\n");

  //{{AFX_DATA_INIT(CMainDlg)
  m_idxChannels      = 0; // only 1 (mono) now supported
  m_idxSampleRate    = 1; // 22050 is default
  m_idxBitsPerSample = 1; // 16-bit is default
  m_idxFftPoints     = 2; // 1024 points is default
  m_idxFftPrecision  = 0; // float precision is default
  m_FftPerSec        = 0;
  m_pThreadObj       = NULL;
  m_bDevOk           = TRUE;
  m_bStatus          = FALSE;
  //}}AFX_DATA_INIT

  m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);

  TRACE("<- constructor CMainDlg\n");
  return;
} // ctor


CMainDlg::~CMainDlg()
{
  TRACE("-> destructor CMainDlg\n");

  DeleteThread();
//  if(NULL != m_pThreadObj)
//  {
//    TRACE("  deleting threadObj [%08X]\n",m_pThreadObj);
//    delete m_pThreadObj;
//    m_pThreadObj = NULL;
//  }

  TRACE("<- destructor CMainDlg\n");
  return;
} // dtor


void CMainDlg::DoDataExchange(CDataExchange* pDX)
{
  CDialog::DoDataExchange(pDX);
  //{{AFX_DATA_MAP(CMainDlg)
  DDX_Control(pDX,IDC_BN_START,m_bnStart);
  DDX_Control(pDX,IDC_BN_ABOUT,m_bnAbout);
  DDX_Control(pDX,IDOK,m_bnExit);
  DDX_Control(pDX,IDC_WAVE_OSC,m_waveView);
  DDX_Control(pDX,IDC_WAVE_FFT,m_specView);
  DDX_CBIndex(pDX,IDC_CHANNELS,m_idxChannels);
  DDX_CBIndex(pDX,IDC_SAMPLE_RATE,m_idxSampleRate);
  DDX_CBIndex(pDX,IDC_BIT_DEPTH,m_idxBitsPerSample);
  DDX_CBIndex(pDX,IDC_FFT_POINTS,m_idxFftPoints);
  DDX_CBIndex(pDX,IDC_FFT_PRECISION,m_idxFftPrecision);
  DDX_Text(pDX,IDC_FFT_PERSEC,m_FftPerSec);
  //}}AFX_DATA_MAP

  return;
} // CMainDlg::DoDataExchange()



static const int PRIORITY = THREAD_PRIORITY_NORMAL;
static const int MODE     = CREATE_SUSPENDED;
static const int STACK    = 0;
static const int RES_ERR  = 0xFFFFFFFF;

BOOL CMainDlg::CreateThread(void)
{
  int  res  = 0;
  BOOL bres = TRUE;

  TRACE("-> CMainDlg::CreateThread\n");

  m_pThreadObj = AfxBeginThread(RecordThread,this,PRIORITY,STACK,MODE);
  if(NULL == m_pThreadObj)
  {
    TRACE("  can't create thread\n");
    bres = FALSE;
    goto Exit;
  }

  TRACE("  create threadObj [%08X]\n",m_pThreadObj);
  m_pThreadObj->m_bAutoDelete = FALSE;

  SetStatus(TRUE);

  res = m_pThreadObj->ResumeThread();
  if(RES_ERR == res)
  {
    TRACE("  can't start thread\n");
    SetStatus(FALSE);
    bres = FALSE;
    goto Exit;
  }

Exit:

  TRACE("<- CMainDlg::CreateThread\n");

  return bres;
} // CMainDlg::CreateThread()


BOOL CMainDlg::DeleteThread(void)
{
  BOOL bres = TRUE;

  TRACE("-> CMainDlg::DeleteThread\n");

  SetStatus(FALSE);

  WaitThread();

  if(NULL != m_pThreadObj)
  {
    TRACE("  delete threadObj [%08X]\n",m_pThreadObj);
    delete m_pThreadObj;
    m_pThreadObj = NULL;
  }

  TRACE("<- CMainDlg::DeleteThread\n");
  return bres;
} // CMainDlg::DeleteThread()


BOOL CMainDlg::WaitThread(void)
{
  DWORD res;
  BOOL  bres = FALSE;

  TRACE("-> CMainDlg::WaitThread\n");

  if(NULL == m_pThreadObj)
  {
    TRACE("  thread not exist\n");
    goto Exit;
  }

  res = WaitForSingleObject(m_pThreadObj->m_hThread,1000);

  if(WAIT_ABANDONED == res)
  {
    TRACE("  WAIT_ABANDONED\n");
    DeleteThread();
    AfxMessageBox("record thread: WAIT_ABANDONED");
  }

  if(WAIT_TIMEOUT == res)
  {
    TRACE("  WAIT_TIMEOUT\n");
    DeleteThread();
    AfxMessageBox("record thread: WAIT_TIMEOUT");
  }

Exit:

  TRACE("<- CMainDlg::WaitThread\n");

  return bres;
} // CMainDlg::WaitThread()


BOOL CMainDlg::GetStatus(void)
{
  return m_bStatus;
} // CMainDlg::GetStatus()


void CMainDlg::SetStatus(BOOL status)
{
  m_bStatus = status;
  return;
} // CMainDlg::SetStatus()


UINT CMainDlg::RecordThread(LPVOID pArg)
{
  int            index     = 0;
  BOOL           bres      = FALSE;
  DWORD          result    = 0;
  CWaveHeader*   pBuffer   = NULL;
  CMainDlg*      pDialog   = NULL;
  CRecorder*     pRecorder = NULL;
  CWaveView*     pWaveView = NULL;
  CSpectrumView* pSpecView = NULL;

  TRACE("-> CMainDlg::RecordThread\n");

  try
  {
    pDialog = reinterpret_cast<CMainDlg*>(pArg);
    
    ASSERT(NULL != pDialog);
    
    pRecorder = pDialog->GetRecorderPtr();
    pWaveView = pDialog->GetWaveViewPtr();
    pSpecView = pDialog->GetSpecViewPtr();
    
    ASSERT(NULL != pRecorder);
    ASSERT(NULL != pWaveView);
    ASSERT(NULL != pSpecView);
    
    bres = pRecorder->OpenDevice(pDialog->GetWaveFormat());
    if(FALSE == bres)
    {
      throw "Can't open waveIn device...";
    }                        
    
    int p = pDialog->GetFftPrecision();
    
    pWaveView->Initialize(pDialog->GetWaveFormat(),pDialog->GetFftPoints());
    pSpecView->Initialize(pDialog->GetWaveFormat(),pDialog->GetFftPoints(),p);
    
    // create buffers queue
    bres = pRecorder->CreateQueue();
    if(FALSE == bres)
    {
      throw "Can't create buffers queue...";
    }                        
    
    pRecorder->ResetEvent();
    pRecorder->StartRecord();
    
    do
    {
      // we wait, while the buffer will be filled
      pRecorder->WaitEvent();
      
      pBuffer = pRecorder->GetBuffer(index);
      pRecorder->UnprepareBuffer(pBuffer);
      
      pWaveView->Clear();
      
      // draw 
      pWaveView->Draw(pBuffer);
      pSpecView->Draw(pBuffer);
      
      // let's return the buffer
      pRecorder->PrepareBuffer(pBuffer);
      pRecorder->SendBuffer(pBuffer);
      
      index++;
      
      // let's use cyclically buffers
      if(index == pRecorder->GetNumBuffers())
      {
        index = 0;
      }

    } while(FALSE != pDialog->GetStatus());
    
    pRecorder->StopRecord();
    pRecorder->ResetDevice();
    pRecorder->CloseDevice();

  } // try


  // exception handling
  catch(char* str)
  {
    result = (UINT)-1;

    if(NULL != pRecorder)
    {
      pRecorder->StopRecord();
      pRecorder->ResetDevice();
      pRecorder->CloseDevice();
    }

    AfxMessageBox(str);
  }

  catch(...)
  {
    result = (UINT)-1;

    if(NULL != pRecorder)
    {
      pRecorder->StopRecord();
      pRecorder->ResetDevice();
      pRecorder->CloseDevice();
    }

    AfxMessageBox("internal error in recording thread");
  }

  TRACE("<- CMainDlg::RecordThread\n");

  return result;
} // CMainDlg::RecordThread()




CWaveFormat& CMainDlg::GetWaveFormat(void)
{
  return m_waveFormat;
} // CMainDlg::GetWaveFormat()


CWaveView* CMainDlg::GetWaveViewPtr(void)
{
  return &m_waveView;
} // CMainDlg::GetWaveViewPtr()


CSpectrumView* CMainDlg::GetSpecViewPtr(void)
{
  return &m_specView;
} // CMainDlg::GetSpectrumViewPtr()


CRecorder* CMainDlg::GetRecorderPtr(void)
{
  return &m_waveRecorder;
} // CMainDlg::GetRecorderPtr()


WORD CMainDlg::GetChannels(void)
{
  WORD nChannels;

  TRACE("-> CMainDlg::GetChannels\n");

  switch(m_idxChannels)
  {
  case 0:
    nChannels = (WORD)1;
    break;

  case 1:
    nChannels = (WORD)2;
    break;

  default:
    nChannels = (WORD)1;
    break;
  }

  TRACE("  nChannels - %d\n",nChannels);

  TRACE("<- CMainDlg::GetChannels\n");

  return nChannels;
} // CMainDlg::GetChannels()


DWORD CMainDlg::GetSampleRate(void)
{
  DWORD sample_rate;

  TRACE("-> CMainDlg::GetSampleRate\n");

  switch(m_idxSampleRate)
  {
  case 0:
    sample_rate = (DWORD)11025;
    break;

  case 1:
    sample_rate = (DWORD)22050;
    break;

  case 2:
    sample_rate = (DWORD)44100;
    break;

  default:
    sample_rate = (DWORD)11025;
    break;
  }

  TRACE("  SampleRate - %d\n",sample_rate);

  TRACE("<- CMainDlg::GetSampleRate\n");

  return sample_rate;
} // CMainDlg::GetSampleRate()


WORD CMainDlg::GetBitsPerSample(void)
{
  WORD bits_per_sample;

  TRACE("-> CMainDlg::GetBitsPerSample\n");

  switch(m_idxBitsPerSample)
  {
  case 0:
    bits_per_sample = (WORD)8;
    break;

  case 1:
    bits_per_sample = (WORD)16;
    break;

  default:
    bits_per_sample = (WORD)16;
    break;
  }

  TRACE("  BitsPerSample - %d\n",bits_per_sample);

  TRACE("<- CMainDlg::GetBitsPerSample\n");

  return bits_per_sample;
} // CMainDlg::GetBitsPerSample()


int CMainDlg::GetFftPoints(void)
{
  int fft_points;

  TRACE("-> CMainDlg::GetFftPoints\n");

  switch(m_idxFftPoints)
  {
  case 0:
    fft_points = 256;
    break;

  case 1:
    fft_points = 512;
    break;

  case 2:
    fft_points = 1024;
    break;

  case 3:
    fft_points = 2048;
    break;

  default:
    fft_points = 1024;
    break;
  }

  TRACE("  FftPoints - %d\n",fft_points);

  TRACE("<- CMainDlg::GetFftPoints\n");

  return fft_points;
} // CMainDlg::GetFftPoints()


int CMainDlg::GetFftPrecision(void)
{
  return m_idxFftPrecision;
} // CMainDlg::GetFftPrecision()


int CMainDlg::GetBytesPerBuffer(void)
{
  TRACE("-> CMainDlg::GetBytesPerBuffer\n");

  int nc = GetChannels();
  int bs = GetBitsPerSample();
  int fp = GetFftPoints();
  int buff_len = nc * (bs >> 3) * fp;

  TRACE("  BufferLength - %d\n",buff_len);

  TRACE("<- CMainDlg::GetBytesPerBuffer\n");

  return buff_len;
} // CMainDlg::GetBytesPerBuffer()


int CMainDlg::GetFftPerSec(void)
{
  return m_waveFormat.GetSamplesPerSec() / GetFftPoints();
} // CMainDlg::GetFftPerSec()




/////////////////////////////////////////////////////////////////////////////
// CMainDlg message handlers

BOOL CMainDlg::OnInitDialog()
{
  BOOL bres;

  TRACE("-> CMainDlg::OnInitDialog\n");

  CDialog::OnInitDialog();

  ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
  ASSERT(IDM_ABOUTBOX < 0xF000);

  CMenu* pSysMenu = GetSystemMenu(FALSE);
  if(pSysMenu != NULL)
  {
    // disable maximize command
    // it no good method (i think) (4 is command maximize)
    pSysMenu->EnableMenuItem(4,MF_GRAYED|MF_BYPOSITION);

    CString strThanks;
    strThanks.LoadString(IDS_THANKS);

    if(!strThanks.IsEmpty())
    {
      pSysMenu->AppendMenu(MF_SEPARATOR);
      pSysMenu->AppendMenu(MF_STRING,IDM_THANKBOX,strThanks);
    }

    CString strAboutMenu;
    strAboutMenu.LoadString(IDS_ABOUTBOX);

    if(!strAboutMenu.IsEmpty())
    {
      pSysMenu->AppendMenu(MF_STRING,IDM_ABOUTBOX,strAboutMenu);
    }

  } // if pSysMenu

  SetIcon(m_hIcon,TRUE);  // Set big icon
  SetIcon(m_hIcon,FALSE); // Set small icon
  
  WORD  nChannels     = GetChannels();
  DWORD SampleRate    = GetSampleRate();
  WORD  BitsPerSample = GetBitsPerSample();

  m_waveFormat.Set(nChannels,SampleRate,BitsPerSample);

  m_FftPerSec = GetFftPerSec();

  int buff_len = GetBytesPerBuffer();

  bres = m_waveRecorder.Create(m_waveFormat,buff_len);
  if(FALSE == bres)
  {
    TRACE("  Can't create waveRecorder object...\n");
    // todo: what can i do ?..
    m_bDevOk = FALSE;
  }                        

  bres = m_waveView.Create(this,IDC_WAVE_OSC);
  if(FALSE == bres)
  {
    // todo: what can i do ?..
    TRACE("  Can't create waveView object...\n");
  }

  bres = m_specView.Create(this,IDC_WAVE_FFT);
  if(FALSE == bres)
  {
    // todo: what can i do ?..
    TRACE("  Can't create spectrumView object...\n");
  }

  m_specView.DrawScale(GetSampleRate(),GetFftPoints());

  UpdateData(FALSE);

  TRACE("<- CMainDlg::OnInitDialog\n");

  return TRUE;
} // CMainDlg::OnInitDialog()


void CMainDlg::OnSysCommand(UINT nID,LPARAM lParam)
{
  if((nID & 0xFFF0) == IDM_ABOUTBOX)
  {
    OnAbout();
  } else if((nID & 0xFFF0) == IDM_THANKBOX)
  {
    OnThanks();
  } else {
    CDialog::OnSysCommand(nID,lParam);
  }

  return;
} // CMainDlg::OnSysCommand()


void CMainDlg::OnPaint(void)
{
  if(IsIconic())
  {
    CPaintDC dc(this);

    SendMessage(WM_ICONERASEBKGND,(WPARAM)dc.GetSafeHdc(),0);

    // Center icon in client rectangle
    int cxIcon = GetSystemMetrics(SM_CXICON);
    int cyIcon = GetSystemMetrics(SM_CYICON);
    CRect rect;
    GetClientRect(&rect);
    int x = (rect.Width()  - cxIcon + 1) / 2;
    int y = (rect.Height() - cyIcon + 1) / 2;

    // Draw the icon
    dc.DrawIcon(x,y,m_hIcon);
  } else {
    CDialog::OnPaint();
  }

  m_waveView.OnPaint();
  m_specView.OnPaint();

  return;
} // CMainDlg::OnPaint()


HCURSOR CMainDlg::OnQueryDragIcon()
{
  return (HCURSOR)m_hIcon;
} // CMainDlg::OnQueryDragIcon()


void CMainDlg::OnStart(void) 
{
  BOOL     bres;

  TRACE("-> CMainDlg::OnStart\n");

  CButton* button = (CButton*)GetDlgItem(IDC_BN_START);

  // check, if waveInDevice was open succesfully
  if(FALSE == m_bDevOk)
  {
    TRACE("  WaveIn device was not open\n");
    goto Exit;
  }

  // check, if record already started
  if(FALSE != GetStatus())
  {
    TRACE("  record already active\n");
    bres = DeleteThread();
    if(FALSE == bres)
    {
      // todo: what can i do ?..
      TRACE("  Can't delete record thread...\n");
    }                        

    button->SetWindowText("Start");

  } else {

    TRACE("  record not active\n");
    // get user input from dialog controls
    bres = UpdateData(TRUE);
    if(FALSE == bres)
    {
      // todo: what can i do ?..
      TRACE("  Can't get data from dialog controls...\n");
    }                        
    
    // tune CWaveFormat according user choose
    m_waveFormat.Set(GetChannels(),GetSampleRate(),GetBitsPerSample());
    
    bres = CreateThread();
    if(FALSE == bres)
    {
      // todo: what can i do ?..
      TRACE("  Can't create record thread...\n");
    }                        

    button->SetWindowText("Stop");

  }

Exit:

  TRACE("<- CMainDlg::OnStart\n");

  return;
} // CMainDlg::OnStart()


void CMainDlg::OnThanks(void) 
{
  CThanksDlg ThanksDlg;
  ThanksDlg.DoModal();
  return;
} // CMainDlg::OnThanks()


void CMainDlg::OnAbout(void) 
{
  CAboutDlg AboutDlg;
  AboutDlg.DoModal();
  return;
} // CMainDlg::OnAbout()


void CMainDlg::OnExit()
{
  DeleteThread();
  EndDialog(IDOK);
  return;
} // CMainDlg::OnExit()


void CMainDlg::OnClose()
{
  BOOL bres;

  TRACE("-> CMainDlg::OnClose\n");

  bres = DeleteThread();
  if(FALSE == bres)
  {
    // todo: what can i do ?..
    TRACE("  Can't delete record thread\n");
  }                        

  CDialog::OnClose();

  TRACE("<- CMainDlg::OnClose\n");

  return;
} // CMainDlg::OnClose()


void CMainDlg::OnSelendokFftPoints(void)
{
  TRACE("-> CMainDlg::OnSelendokFftPoints\n");

  // get user input from dialog controls
  UpdateData(TRUE);

  int buff_len = GetBytesPerBuffer();

  m_specView.DrawScale(GetSampleRate(),GetFftPoints());

  // check, if record already started
  if(FALSE != GetStatus())
  {
    TRACE("  record is active\n");
    DeleteThread();
    m_waveRecorder.ReInitialize(m_waveFormat,buff_len);
    CreateThread();
  } else {
    TRACE("  record is not active\n");
    m_waveRecorder.ReInitialize(m_waveFormat,buff_len);
  }

  m_FftPerSec = GetFftPerSec();

  // update dialog controls
  UpdateData(FALSE);

  TRACE("<- CMainDlg::OnSelendokFftPoints\n");

  return;
} // CMainDlg::OnSelendokFftPoints()


void CMainDlg::OnSelendokBitDepth()
{
  TRACE("-> CMainDlg::OnSelendokBitDepth\n");

  // get user input from dialog controls
  UpdateData(TRUE);

  int buff_len = GetBytesPerBuffer();

  m_waveFormat.Set(GetChannels(),GetSampleRate(),GetBitsPerSample());

  // check, if record already started
  if(FALSE != GetStatus())
  {
    TRACE("  record is active\n");
    DeleteThread();
    m_waveRecorder.ReInitialize(m_waveFormat,buff_len);
    CreateThread();
  } else {
    TRACE("  record is not active\n");
    m_waveRecorder.ReInitialize(m_waveFormat,buff_len);
  }

  TRACE("<- CMainDlg::OnSelendokBitDepth\n");

  return;
} // CMainDlg::OnSelendokBitDepth()



void CMainDlg::OnSelendokSampleRate()
{
  TRACE("-> CMainDlg::OnSelendokSampleRate\n");

  // get user input from dialog controls
  UpdateData(TRUE);

  int buff_len = GetBytesPerBuffer();

  m_waveFormat.Set(GetChannels(),GetSampleRate(),GetBitsPerSample());

  m_specView.DrawScale(GetSampleRate(),GetFftPoints());

  // check, if record already started
  if(FALSE != GetStatus())
  {
    TRACE("  record is active\n");
    DeleteThread();
    m_waveRecorder.ReInitialize(m_waveFormat,buff_len);
    CreateThread();
  } else {
    TRACE("  record is not active\n");
    m_waveRecorder.ReInitialize(m_waveFormat,buff_len);
  }

  m_FftPerSec = GetFftPerSec();

  // update dialog controls
  UpdateData(FALSE);

  TRACE("<- CMainDlg::OnSelendokSampleRate\n");

  return;
} // CMainDlg::OnSelendokSampleRate()


void CMainDlg::OnSelendokFftPrecision(void)
{
  TRACE("-> CMainDlg::OnSelendokFftPrecision\n");

  // get user input from dialog controls
  UpdateData(TRUE);

  int buff_len = GetBytesPerBuffer();

  m_waveFormat.Set(GetChannels(),GetSampleRate(),GetBitsPerSample());

  // check, if record already started
  if(FALSE != GetStatus())
  {
    TRACE("  record is active\n");
    DeleteThread();
    m_waveRecorder.ReInitialize(m_waveFormat,buff_len);
    CreateThread();
  } else {
    TRACE("  record is not active\n");
    m_waveRecorder.ReInitialize(m_waveFormat,buff_len);
  }

  TRACE("<- CMainDlg::OnSelendokFftPrecision\n");

  return;
} // CMainDlg::OnSelendokFftPrecision()


