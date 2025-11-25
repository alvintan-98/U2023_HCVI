//-----------------------------------------------------------------------------
//
//  Workfile:       ARAMSSympRDDlg.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        14/8/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    ARAMS symptom table row data add/edit dialog.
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
#include "ARAMSSympRDDlg.h"

#include "CfgEquip.h"

using namespace cgem;

IMPLEMENT_DYNAMIC(ARAMSSympRDDlg, CDialog)

ARAMSSympRDDlg::ARAMSSympRDDlg(CWnd* pParent /*=NULL*/)
	: CDialog(ARAMSSympRDDlg::IDD, pParent)
    , m_uiID(0)
    , m_sText(_T(""))
    , m_sIndicator(_T(""))
    , m_bAddNew(true)
{
    init();    
}

ARAMSSympRDDlg::ARAMSSympRDDlg(UINT uiID,
    const char* pszText, const char* pszIndicator, CWnd* pParent /*=NULL*/)
    : CDialog(ARAMSSympRDDlg::IDD, pParent)
    , m_uiID(uiID)
    , m_sText(pszText)
    , m_sIndicator(pszIndicator)
    , m_bAddNew(false)
{
    init();
}

ARAMSSympRDDlg::~ARAMSSympRDDlg()
{
}

void ARAMSSympRDDlg::init()
{
    cgemK3Dlg* pMainDlg = (cgemK3Dlg*)AfxGetApp()->GetMainWnd();
    assert(pMainDlg != NULL);

    m_pDrv = pMainDlg->getGEM();
}

void ARAMSSympRDDlg::DoDataExchange(CDataExchange* pDX)
{
    CDialog::DoDataExchange(pDX);
    DDX_Text(pDX, IDC_EDIT_ID, m_uiID);
    DDX_Text(pDX, IDC_EDIT_TEXT, m_sText);
    DDV_MaxChars(pDX, m_sText, 80);
    DDX_Text(pDX, IDC_EDIT_INDICATOR, m_sIndicator);
	DDV_MaxChars(pDX, m_sIndicator, 4);
}


BEGIN_MESSAGE_MAP(ARAMSSympRDDlg, CDialog)
    ON_BN_CLICKED(IDOK, OnBnClickedOk)
END_MESSAGE_MAP()


BOOL ARAMSSympRDDlg::OnInitDialog()
{
    CDialog::OnInitDialog();

    if(m_bAddNew)
    {
        SetWindowText("Add ARAMS symptom");
    }
    else
    {
        SetWindowText("Edit ARAMS symptom");
    }

    return TRUE;  // return TRUE unless you set the focus to a control
    // EXCEPTION: OCX Property Pages should return FALSE
}

void ARAMSSympRDDlg::OnBnClickedOk()
{
    UpdateData(TRUE);

    if(m_uiID == 0)
    {
        AfxMessageBox("The 'ID' can not be equal to '0'!", MB_ICONERROR);
        return;
    }

    if(m_sIndicator.GetLength() < 1 || m_sIndicator.GetLength() > 4)
    {
        AfxMessageBox("The 'Indicator' can not be empty or contain"
            " more than 4 symbols!", MB_ICONERROR);
        return;
    }

    if(!isIndicatorValid(m_sIndicator))
    {
        AfxMessageBox("The 'Indicator' is not a valid code indicator"
            " for ARAMS substate!", MB_ICONERROR);
        return;
    }
    
    OnOK();
}

bool ARAMSSympRDDlg::isIndicatorValid(const CString& sIndicator) const
{
    int iLen = sIndicator.GetLength();

    if(iLen >= 1  && iLen <= 4)
    {
        if(sIndicator[0] >= '1' &&  sIndicator[0] <='6')
        {
            if(iLen >=2)
            {
                if(sIndicator[1] >= '0' &&  sIndicator[1] <='9')
                {
                    for(int i = 2 ; i < iLen; ++i)
                    {
                        if((sIndicator[i] >= '0' && sIndicator[i] <= '9') ||
                        (sIndicator[i] >= 'A' && sIndicator[i] <= 'Z') ||
                        (sIndicator[i] >= 'a' && sIndicator[i] <= 'z'))
                        {
                            continue;
                        }
                        else
                        {
                            return false;
                        }
                    }
                    return true;
                }
            }
            else
            {
                return true;
            }
        }
    }

    return false;
}
