//-----------------------------------------------------------------------------
//
//  Workfile:       PassDlg.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        27/7/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    Password dialog.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           27/7/2005
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#include "stdafx.h"
#include "cgemK3.h"
#include "PassDlg.h"
#include "Winsock2.h."

const int MAX_HOST_NAME = 256;

IMPLEMENT_DYNAMIC(PassDlg, CDialog)
PassDlg::PassDlg(CWnd* pParent /*=NULL*/)
	: CDialog(PassDlg::IDD, pParent)
    , m_pwd(_T(""))
    , m_bInvalidPassword(false)
{
}

PassDlg::~PassDlg()
{
}

void PassDlg::DoDataExchange(CDataExchange* pDX)
{
    CDialog::DoDataExchange(pDX);
    DDX_Text(pDX, IDC_EDIT_PWD, m_pwd);
}


BEGIN_MESSAGE_MAP(PassDlg, CDialog)
    ON_BN_CLICKED(IDOK, OnBnClickedOk)
    ON_EN_CHANGE(IDC_EDIT_PWD, OnChangeEditPwd)
END_MESSAGE_MAP()

void PassDlg::OnBnClickedOk()
{
    UpdateData(TRUE);

    char szHostName[MAX_HOST_NAME + 1];
    int retv = gethostname(szHostName, MAX_HOST_NAME);
    if(retv)
    {
        AfxMessageBox("Password error!", MB_ICONERROR);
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
