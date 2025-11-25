
/*
//
//               INTEL CORPORATION PROPRIETARY INFORMATION
//  This software is supplied under the terms of a license agreement or
//  nondisclosure agreement with Intel Corporation and may not be copied
//  or disclosed except in accordance with the terms of that agreement.
//        Copyright (c) 1998-2000 Intel Corporation. All Rights Reserved.
//
//  VSS
//    $Workfile:: NspMtDlg.cpp                           $
//    $Revision:: 19                                     $
//    $Modtime:: 6.05.98 18:59            $ $Nokeywords: $
//
//  Created: 09.04.98 11:43:52 by Vladimir V. Dudnik
//
*/


#include "StdAfx.h"
#ifndef __ABOUTDLG_H__
#include "AboutDlg.h"
#endif
#ifndef _NSP_H
#include "Nsp.h"
#endif
#ifndef __NSPMT_H__
#include "NspMt.h"
#endif
#ifndef __NSPMTDLG_H__
#include "NspMtDlg.h"
#endif
#ifndef __EXCEPT_H__
#include "Except.h"
#endif


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


#pragma warning(disable:4711) // selected for automatic inline expansion




BEGIN_MESSAGE_MAP(CNspMtDlg,CDialog)
  //{{AFX_MSG_MAP(CNspMtDlg)
  ON_WM_SYSCOMMAND()
  ON_WM_PAINT()
  ON_WM_QUERYDRAGICON()
  ON_BN_CLICKED(IDC_EXIT,OnExit)
  ON_BN_CLICKED(IDC_ABOUT,OnAbout)
  ON_BN_CLICKED(IDC_GO,OnGo)
  ON_LBN_DBLCLK(IDC_LST_FUNC,OnDblclkLstFunc)
  //}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CNspMtDlg dialog

CNspMtDlg::CNspMtDlg(CWnd* pParent /*=NULL*/)
  : CDialog(CNspMtDlg::IDD,pParent)
{
  m_hIcon    = NULL;
  m_bRunning = FALSE;
  m_TestObj  = NULL;

  //{{AFX_DATA_INIT(CNspMtDlg)
  m_LibDate   = _T("");
  m_LibName   = _T("");
  m_LibType   = _T("");
  m_LibVers   = _T("");
  m_InpThread = 1;
  m_ModeAuto  = 1;
  //}}AFX_DATA_INIT

  return;
} // constructor CNspMtDlg


CNspMtDlg::~CNspMtDlg()
{
  if(NULL != m_TestObj) {
    delete m_TestObj;
  }
  return;
} // destructor CNspMtDlg




void CNspMtDlg::DoDataExchange(CDataExchange* pDX)
{
  CDialog::DoDataExchange(pDX);
  //{{AFX_DATA_MAP(CNspMtDlg)
  DDX_Control(pDX,IDC_STA_THRE,m_NumThread);
  DDX_Control(pDX,IDC_STA_SUCC,m_NumSucces);
  DDX_Control(pDX,IDC_STA_FUNC,m_StrFunc);
  DDX_Control(pDX,IDC_STA_EXCP,m_NumExcept);
  DDX_Control(pDX,IDC_STA_ERRO,m_NumErrors);
  DDX_Control(pDX,IDC_PROGRESS,m_TestProgress);
  DDX_Control(pDX,IDC_GO,m_ButtonGo);
  DDX_Control(pDX,IDC_LST_FUNC,m_FuncList);
  DDX_Control(pDX,IDC_UPDOWN,m_UpDown);
  DDX_Text(pDX,IDC_LIB_DATE,m_LibDate);
  DDV_MaxChars(pDX,m_LibDate,32);
  DDX_Text(pDX,IDC_LIB_NAME,m_LibName);
  DDV_MaxChars(pDX,m_LibName,32);
  DDX_Text(pDX,IDC_LIB_TYPE,m_LibType);
  DDV_MaxChars(pDX,m_LibType,32);
  DDX_Text(pDX,IDC_LIB_VERS,m_LibVers);
  DDV_MaxChars(pDX,m_LibVers,32);
  DDX_Text(pDX,IDC_NUM_THRE,m_InpThread);
	DDV_MinMaxInt(pDX, m_InpThread, 1, 5000);
  DDX_Radio(pDX,IDC_RB_AUTO,m_ModeAuto);
	//}}AFX_DATA_MAP
  return;
} // CNspMtDlg::DoDataExchange()


BOOL CNspMtDlg::GetRunStatus(void)
{
  return m_bRunning;
} // CNspMtDlg::GetRunStatus()


void CNspMtDlg::SetRunStatus(BOOL status)
{
  m_bRunning = status;
  return;
} // CNSPMtDlg::SetRunStatus()


void CNspMtDlg::SetNumErrors(int errors)
{
  TCHAR buffer[20];
  m_NumErrors.SetWindowText(_itot(errors,buffer,10));
} // CNspMtDlg::SetNumErrors()


void CNspMtDlg::SetNumSucces(int succes)
{
  TCHAR buffer[20];
  m_NumSucces.SetWindowText(_itot(succes,buffer,10));
} // CNspMtDlg::SetNumSucces()


void CNspMtDlg::SetNumExcept(int except)
{
  TCHAR buffer[20];
  m_NumExcept.SetWindowText(_itot(except,buffer,10));
} // CNspMtDlg::SetNumExcept()


void CNspMtDlg::SetNumThread(int thread)
{
  TCHAR buffer[20];
  m_NumThread.SetWindowText(_itot(thread,buffer,10));
} // CNspMtDlg::SetNumThread()


void CNspMtDlg::SetStrFunc(LPCTSTR func)
{
  m_StrFunc.SetWindowText(func);
} // CNspMtDlg::SetStrFunc()




//////////////////////////////////////////////////////////////////////////////
//
//  Function for Progress Bar Control
//

void CNspMtDlg::ProgressSetRange(int minVal,int maxVal)
{
  m_TestProgress.SetRange((short)minVal,(short)maxVal);
  return;
} // CNspMtDlg::ProgressSetRange()


void CNspMtDlg::ProgressSetPos(int pos)
{
  m_TestProgress.SetPos(pos);
  return;
} // CNspMtDlg::ProgressSetPos()


void CNspMtDlg::ProgressSetStep(int step)
{
  m_TestProgress.SetStep(step);
  return;
} // CNspMtDlg::ProgressSetStep()


void CNspMtDlg::ProgressStepIt(void)
{
  m_TestProgress.StepIt();
  return;
} // CNspMtDlg::ProgressStepIt()




void CNspMtDlg::SetSelected(int index)
{
  m_FuncList.SetCurSel(index);
  return;
} // CNspMtDlg::SetSelected()


void CNspMtDlg::InitFuncList(void)
{
  int n = m_TestObj->GetNumberOfFunc();

  for(int i = 0; i < n; i++) {
    m_FuncList.AddString(m_TestObj->GetFuncName(i));
  }

  m_FuncList.SetCurSel(0);

  return;
} // CNspMtDlg::InitFuncList()


int CNspMtDlg::GetFuncID(void)
{
  return m_FuncList.GetCurSel();
} // CNspMtDlg::GetFuncID()


int CNspMtDlg::GetNumThreads(void)
{
  return m_InpThread;
} // CNspMtDlg::GetNumThreads()


int CNspMtDlg::GetTestMode()
{
  return m_ModeAuto;
} // CNspMtDlg::GetTestMode()



static const int MIN_POS = 1;
static const int MAX_POS = 100;

/////////////////////////////////////////////////////////////////////////////
// CNspMtDlg message handlers

BOOL CNspMtDlg::OnInitDialog()
{
  TRY

  CDialog::OnInitDialog();

  ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
  ASSERT(IDM_ABOUTBOX < 0xF000);

  m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);

  SetIcon(m_hIcon,TRUE);
//  SetIcon(m_hIcon,FALSE);
  
  CMenu* pSysMenu = GetSystemMenu(FALSE);

  if(pSysMenu != NULL) {
    CString strAboutMenu;
    strAboutMenu.LoadString(IDS_ABOUTBOX);
    if(!strAboutMenu.IsEmpty()) {
      pSysMenu->AppendMenu(MF_SEPARATOR);
      pSysMenu->AppendMenu(MF_STRING,IDM_ABOUTBOX,strAboutMenu);
    }
  }

  m_LibVersion = const_cast<NSPLibVersion*>(nspGetLibVersion());
  THROW_IF(NULL == m_LibVersion,"function nspGetLibVersion() failed");

  m_LibDate   = m_LibVersion->BuildDate;
  m_LibName   = m_LibVersion->Name;
  m_LibType   = m_LibVersion->CallConv;
  m_LibVers   = m_LibVersion->Version;

  m_ModeAuto  = 1;
  m_InpThread = 1;
  
  m_UpDown.SetBuddy(GetDlgItem(IDC_NUM_THRE));
  m_UpDown.SetPos(MIN_POS);
  m_UpDown.SetRange(MIN_POS,MAX_POS);

  m_TestObj = new CTestObj();
  THROW_IF(NULL == m_TestObj,"Not enough memory");

  m_TestObj->InitTestObj(this);

  InitFuncList();

  SetRunStatus(FALSE);

  UpdateData(FALSE);

  CATCH(CMyException,exception)

  exception->ReportError();

  END_CATCH

  return TRUE;
} // CNspMtDlg::OnInitDialog()


void CNspMtDlg::OnSysCommand(UINT nID,LPARAM lParam)
{
  if((nID & 0xFFF0) == IDM_ABOUTBOX) {
    CAboutDlg dlgAbout;
    dlgAbout.DoModal();
  } else {
    CDialog::OnSysCommand(nID,lParam);
  }

  return;
} // CNspMtDlg::OnSysCommand()


void CNspMtDlg::OnPaint() 
{
  if(IsIconic()) {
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

  return;
} // CNspMtDlg::OnPaint()


HCURSOR CNspMtDlg::OnQueryDragIcon()
{
  return (HCURSOR)m_hIcon;
} // CNspMtDlg::OnQueryDragIcon()


void CNspMtDlg::OnAbout(void)
{
  CAboutDlg dlgAbout;
  dlgAbout.DoModal();
  return;
} // CNspMtDlg::OnAbout()


void CNspMtDlg::OnGo(void)
{
  if(FALSE == GetRunStatus()) {
    SetRunStatus(TRUE);
    UpdateData();
    m_TestObj->SetFuncID(GetFuncID());
    m_TestObj->SetNumThreads(GetNumThreads());
    m_TestObj->SetTestMode(GetTestMode());
    m_TestObj->StartWorkThread();
  }

  return;
} // CNspMtDlg::OnGo()


void CNspMtDlg::OnExit(void)
{
  EndDialog(IDOK);
  return;
} // CNspMtDlg::OnExit()


void CNspMtDlg::OnDblclkLstFunc(void)
{
  OnGo();
  return;
} // CNspMtDlg::OnDblclkLstFunc()


void CNspMtDlg::Serialize(CArchive& ar) 
{
  if(ar.IsStoring()) {
	} else {
	}
  return;
} // CNspMtDlg::Serialize


