//-----------------------------------------------------------------------------
//
//  Workfile:       AlarmsDlg.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        26/7/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    Alarms dialog.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           26/7/2005
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#include "stdafx.h"
#include "cgemK3.h"
#include "cgemK3Dlg.h"
#include "AlarmsDlg.h"

#include "CfgEquip.h"

using namespace cgem;

IMPLEMENT_DYNAMIC(AlarmsDlg, CDialog)
AlarmsDlg::AlarmsDlg(CWnd* pParent /*=NULL*/)
	: CDialog(AlarmsDlg::IDD, pParent)
{
    cgemK3Dlg* pMainDlg = dynamic_cast<cgemK3Dlg*>(AfxGetApp()->GetMainWnd());
    assert(pMainDlg != NULL);

    m_pDrv = pMainDlg->getGEM();
}

AlarmsDlg::~AlarmsDlg()
{
}

void AlarmsDlg::DoDataExchange(CDataExchange* pDX)
{
    CDialog::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_LIST_SET_ALARMS, m_wndSetAlarms);
}


BEGIN_MESSAGE_MAP(AlarmsDlg, CDialog)
    ON_BN_CLICKED(IDC_BUTTON_CLEAR_ALARM, OnBnClickedButtonClearAlarm)
END_MESSAGE_MAP()

BOOL AlarmsDlg::OnInitDialog()
{
    CDialog::OnInitDialog();
   
    fillSetAL();

    return TRUE;  // return TRUE unless you set the focus to a control
    // EXCEPTION: OCX Property Pages should return FALSE
}

void AlarmsDlg::fillSetAL()
{
    m_wndSetAlarms.ResetContent();

    try
    {
        std::list<VID> lstVID;
        m_pDrv->getCfg()->getALIDList(lstVID);

        for (std::list<VID>::iterator iter = lstVID.begin(); 
            iter != lstVID.end(); ++iter)
        {
            const CfgItemAL* pVarItem = 
                (const CfgItemAL*)m_pDrv->getCfg()->getCfgItemAL(*iter);

            if(pVarItem->getAlarmStatus())
            {
                m_wndSetAlarms.AddString(pVarItem->getName());
            }
        }
    }
    catch (CGEMErr& GErr)
    {
        m_pDrv->onError("ALDLG", GErr.what());
    }

    UpdateData(FALSE);
}

void AlarmsDlg::OnBnClickedButtonClearAlarm()
{
    if(m_wndSetAlarms.GetCount())
    {
        int iCurrent = m_wndSetAlarms.GetCurSel();
        if (iCurrent != LB_ERR) 
        {
            CString sAlarm;
            m_wndSetAlarms.GetText(iCurrent, sAlarm);
            try
            {
                m_pDrv->getCfg()->setAlarm(sAlarm, false);
            }
            catch (CGEMErr& GErr)
            {
                m_pDrv->onError("ALDLG", GErr.what());
            }

            fillSetAL();
        }
        else
        {
            AfxMessageBox("Please select the alarm you want to clear.");
        }
    }
    else
    {
        AfxMessageBox("There is no set alarm to clear.");
    }
}
