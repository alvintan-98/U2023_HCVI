// LogFiltersDlg.cpp : implementation file
//

#include "stdafx.h"
#include "cgemkalos.h"
#include "LogFiltersDlg.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// LogFiltersDlg dialog


LogFiltersDlg::LogFiltersDlg(CWnd* pParent /*=NULL*/)
	: CDialog(LogFiltersDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(LogFiltersDlg)
	m_chkINFO = FALSE;
	m_chkWARN = FALSE;
	m_chkPERR = FALSE;
	m_chkSERR = FALSE;
	m_chkOERR = FALSE;
	m_chkDI01 = FALSE;
	m_chkDI02 = FALSE;
	m_chkDI03 = FALSE;
	m_chkDI04 = FALSE;
	m_chkDI05 = FALSE;
	//}}AFX_DATA_INIT
}


void LogFiltersDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(LogFiltersDlg)
	DDX_Check(pDX, IDC_CHECK_01, m_chkINFO);
	DDX_Check(pDX, IDC_CHECK_02, m_chkWARN);
	DDX_Check(pDX, IDC_CHECK_03, m_chkPERR);
	DDX_Check(pDX, IDC_CHECK_04, m_chkSERR);
	DDX_Check(pDX, IDC_CHECK_05, m_chkOERR);
	DDX_Check(pDX, IDC_CHECK_06, m_chkDI01);
	DDX_Check(pDX, IDC_CHECK_07, m_chkDI02);
	DDX_Check(pDX, IDC_CHECK_08, m_chkDI03);
	DDX_Check(pDX, IDC_CHECK_09, m_chkDI04);
	DDX_Check(pDX, IDC_CHECK_10, m_chkDI05);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(LogFiltersDlg, CDialog)
	//{{AFX_MSG_MAP(LogFiltersDlg)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// LogFiltersDlg message handlers

void LogFiltersDlg::OnOK() 
{
	CDialog::OnOK();
}

BOOL LogFiltersDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}
