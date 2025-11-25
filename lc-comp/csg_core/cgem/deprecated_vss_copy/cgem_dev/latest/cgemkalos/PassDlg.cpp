// PassDlg.cpp : implementation file
//

#include "stdafx.h"
#include "cgemkalos.h"
#include "PassDlg.h"
#include "Winsock2.h."

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// PassDlg dialog


PassDlg::PassDlg(CWnd* pParent /*=NULL*/)
	: CDialog(PassDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(PassDlg)
	m_pwd = _T("");
    m_bInvalidPassword = false;
	//}}AFX_DATA_INIT
}


void PassDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(PassDlg)
	DDX_Text(pDX, IDC_EDIT_PWD, m_pwd);
	DDV_MaxChars(pDX, m_pwd, 64);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(PassDlg, CDialog)
	//{{AFX_MSG_MAP(PassDlg)
	ON_EN_CHANGE(IDC_EDIT_PWD, OnChangeEditPwd)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// PassDlg message handlers

void PassDlg::OnOK() 
{
	UpdateData(TRUE);
	
    char szHostName[256];
    int retv = gethostname(szHostName, 64);
	if(retv)
	{
		AfxMessageBox("Password error:");
	}
	else
	{
		if(m_pwd.CompareNoCase(szHostName) == 0)
		{
			CDialog::OnOK();
			m_bInvalidPassword = false;
		}
		else if(m_pwd.CompareNoCase(_T("kalos")) == 0)
		{
			CDialog::OnOK();
			m_bInvalidPassword = false;
		}
		else
		{
			SetWindowText("Invalid password");
			m_bInvalidPassword = true;
		}
	}
}

void PassDlg::OnChangeEditPwd() 
{
    if (m_bInvalidPassword)
	{
		SetWindowText("Password");
		m_bInvalidPassword = false;
	}
}
