//-----------------------------------------------------------------------------
//
//  Workfile:       ARAMSSubstRDDlg.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        14/8/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    ARAMS susbstate row data enter/edit dialog.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           14/8/2005
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#include "stdafx.h"
#include "cgemK3.h"
#include "cgemK3Dlg.h"
#include "ARAMSSubstRDDlg.h"
#include "CfgEquip.h"

using namespace cgem;

IMPLEMENT_DYNAMIC(ARAMSSubstRDDlg, CDialog)
ARAMSSubstRDDlg::ARAMSSubstRDDlg(CWnd* pParent /*=NULL*/)
	: CDialog(ARAMSSubstRDDlg::IDD, pParent)
    , m_sCode(_T(""))
    , m_sText(_T(""))
    , m_bAddNew(true)
{
    init();
}

ARAMSSubstRDDlg::ARAMSSubstRDDlg(const char* pszCode,
                     const char* pszText, 
                     CWnd* pParent /*=NULL*/)
    : CDialog(ARAMSSubstRDDlg::IDD, pParent)
    , m_sCode(pszCode)
    , m_sText(pszText)
    , m_bAddNew(false)
{
    init();
}

ARAMSSubstRDDlg::~ARAMSSubstRDDlg()
{
}

void ARAMSSubstRDDlg::init()
{
    cgemK3Dlg* pMainDlg = dynamic_cast<cgemK3Dlg*>(AfxGetApp()->GetMainWnd());
    assert(pMainDlg != NULL);

    m_pDrv = pMainDlg->getGEM();
}


void ARAMSSubstRDDlg::DoDataExchange(CDataExchange* pDX)
{
    CDialog::DoDataExchange(pDX);
    DDX_Text(pDX, IDC_EDIT_CODE, m_sCode);
    DDV_MaxChars(pDX, m_sCode, 4);
    DDX_Text(pDX, IDC_EDIT_TEXT, m_sText);
    DDV_MaxChars(pDX, m_sText, 80);
}

BEGIN_MESSAGE_MAP(ARAMSSubstRDDlg, CDialog)
    ON_BN_CLICKED(IDOK, OnBnClickedOk)
END_MESSAGE_MAP()




BOOL ARAMSSubstRDDlg::OnInitDialog()
{
    CDialog::OnInitDialog();

    if(m_bAddNew)
    {
        SetWindowText("Add ARAMS substate");
    }
    else
    {
        SetWindowText("Edit ARAMS substate");
    }

    return TRUE;  // return TRUE unless you set the focus to a control
    // EXCEPTION: OCX Property Pages should return FALSE
}

void ARAMSSubstRDDlg::OnBnClickedOk()
{
    UpdateData(TRUE);
    
    if(m_sCode.IsEmpty() || m_sText.IsEmpty())
    {
        AfxMessageBox("Both 'Code' and 'Text' should be specified!", 
            MB_ICONERROR);
        return;
    }

    if(!isCodeValid(m_sCode))
    {
        AfxMessageBox("The 'Code' is not a valid user"
            " defined code for ARAMS substate!", MB_ICONERROR);
        return;
    }

    if(!isTextValid(m_sText))
    {
        AfxMessageBox("The 'Text' is not a valid text description"
            " for the ARAMS substate!", MB_ICONERROR);
        return;
    }

    if(!isCodeTextValid(m_sCode, m_sText))
    {
        AfxMessageBox("The 'Code' does not correspond to the 'Text'!", 
            MB_ICONERROR);
        return;
    }
    
    OnOK();
}

bool ARAMSSubstRDDlg::isCodeValid(const CString& sCode) const
{
    if(ARAMSCtrl::isValidSubstateCode(sCode))
    {
        //check whether the code is used defined or not
        if(ARAMSCtrl::getCodeOwner(sCode) == USER_DEFINED)
        {
            return true;
        }
    }
    return false;
}

bool ARAMSSubstRDDlg::isTextValid(const CString& sText) const
{
    if(sText.GetLength() >= 5 && sText.GetLength() <= 80)
    {
        char szBuf[5] = {0};
        strncpy(szBuf, sText, 4);

        if(strcmp(szBuf, "PRD/") == 0 ||
           strcmp(szBuf, "SBY/") == 0 ||
           strcmp(szBuf, "ENG/") == 0 ||
           strcmp(szBuf, "SDT/") == 0 ||
           strcmp(szBuf, "UDT/") == 0 ||
           strcmp(szBuf, "NST/") == 0)
        {
            return true;
        }
    }
    return false;
}

bool ARAMSSubstRDDlg::isCodeTextValid(const CString& sCode, 
                                      const CString& sText) const
{
    char szBuf[4] = {0};
    strncpy(szBuf, sText, 3);

    eARAMSState state = ARAMSCtrl::getARAMSBasicState(sCode);
    if(strcmp(szBuf, ARAMSCtrl::getARAMSBasicStateAbbrev(state)) == 0)
    {
        return true;
    }
    return false;
}