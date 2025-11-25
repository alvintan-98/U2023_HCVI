//-----------------------------------------------------------------------------
//
//  Workfile:       TableDlg.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        31/1/2006 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    Used to create a table.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           31/1/2006
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#include "stdafx.h"
#include "cgemK3.h"
#include "TableDlg.h"
#include "CfgItemTB.h"

using namespace cgem;

IMPLEMENT_DYNAMIC(TableDlg, CDialog)
TableDlg::TableDlg(CWnd* pParent /*=NULL*/)
	: CDialog(TableDlg::IDD, pParent)
    , m_sTblType(_T(""))
    , m_sTblID(_T(""))
{
}

TableDlg::~TableDlg()
{
}

void TableDlg::DoDataExchange(CDataExchange* pDX)
{
    CDialog::DoDataExchange(pDX);
    DDX_Text(pDX, IDC_EDIT_TYPE, m_sTblType);
    DDV_MaxChars(pDX, m_sTblType, 80);
    DDX_Text(pDX, IDC_EDIT_ID, m_sTblID);
    DDV_MaxChars(pDX, m_sTblID, 80);
    DDX_Control(pDX, IDC_EDIT_TYPE, m_wndTblType);
    DDX_Control(pDX, IDC_EDIT_ID, m_wndTblID);
}


BEGIN_MESSAGE_MAP(TableDlg, CDialog)
    ON_BN_CLICKED(IDOK, OnBnClickedOk)
END_MESSAGE_MAP()



void TableDlg::OnBnClickedOk()
{
    UpdateData(TRUE);
    
    try
    {
        if(m_sTblType.GetLength() < 1 || m_sTblType.GetLength() > 80)    
        {
            AfxMessageBox("The 'Type' should be specified!", MB_ICONERROR);
            return;
        }

        CfgItemTB::validateOBJTYPE((const char*)m_sTblType);
          
        if(m_sTblID.GetLength() < 1 || m_sTblID.GetLength() > 80)    
        {
            AfxMessageBox("The 'ID' should be specified!", MB_ICONERROR);
            return;
        }

        CfgItemTB::validateOBJID((const char*)m_sTblID);

        OnOK();
    }
    catch(CGEMErr& GErr)
    {
        AfxMessageBox(GErr.what(), MB_ICONERROR);
    }
}
