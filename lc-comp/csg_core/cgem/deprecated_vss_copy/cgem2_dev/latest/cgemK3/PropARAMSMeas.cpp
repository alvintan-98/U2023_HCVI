//-----------------------------------------------------------------------------
//
//  Workfile:       PropARAMSMeas.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        2/3/2006 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    RAM measurement metrics dialog.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           2/3/2006
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#include "stdafx.h"
#include "cgemK3.h"
#include "cgemK3Dlg.h"
#include "PropARAMSMeas.h"

#include "CfgEquip.h"
#include "ARAMSCtrlK3.h"

using namespace cgem;

IMPLEMENT_DYNAMIC(PropARAMSMeas, CPropertyPage)
PropARAMSMeas::PropARAMSMeas()
	: CPropertyPage(PropARAMSMeas::IDD)
{
    cgemK3Dlg* pMainDlg = dynamic_cast<cgemK3Dlg*>(AfxGetApp()->GetMainWnd());
    assert(pMainDlg != NULL);

    m_pDrv = pMainDlg->getGEM();
}

PropARAMSMeas::~PropARAMSMeas()
{
}

void PropARAMSMeas::DoDataExchange(CDataExchange* pDX)
{
    CPropertyPage::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_LIST_METRIC, m_lstMetric);
}

BEGIN_MESSAGE_MAP(PropARAMSMeas, CPropertyPage)
    ON_BN_CLICKED(IDC_BUTTON_UPDATE_RAM_MEAS, OnButtonUpdateRamMeas)
END_MESSAGE_MAP()

BOOL PropARAMSMeas::OnInitDialog()
{
    CPropertyPage::OnInitDialog();

    initMeasList();
    meas();

    UpdateData(FALSE);

    return TRUE;  // return TRUE unless you set the focus to a control
    // EXCEPTION: OCX Property Pages should return FALSE
}

void PropARAMSMeas::initMeasList()
{
    DWORD dwExStyle = m_lstMetric.GetExtendedStyle();
    m_lstMetric.SetExtendedStyle(dwExStyle | 
        LVS_EX_FULLROWSELECT);

    CRect rect;
    m_lstMetric.GetClientRect(&rect);
    int nColInterval = rect.Width()/32;

    m_lstMetric.InsertColumn(0, _T("Metric"), LVCFMT_LEFT, nColInterval * 27);
    m_lstMetric.InsertColumn(1, _T("Value"), LVCFMT_RIGHT, nColInterval * 4);
}

void PropARAMSMeas::meas()
{
    m_lstMetric.DeleteAllItems();

    try
    {
        ARAMSCtrlK3* m_pARAMS = m_pDrv->getARAMS();
        char szBuf[32];

        //calculate reliability
        double dMBTFp = 0.0;
        double dEqMTBFp = 0.0;
        double dMCBF = 0.0;
        double dEqMCBF = 0.0;
        m_pARAMS->getEqRealibility(dMBTFp, dEqMTBFp, dMCBF, dEqMCBF);

        insertValue(0, "EQUIPMENT RELIABILITY", NULL);
                        
        sprintf(szBuf, "%0.2f", dMBTFp);
        insertValue(1, "   MBTFp:   Mean (productive) time between failures", szBuf);

        sprintf(szBuf, "%0.2f", dEqMTBFp);
        insertValue(2, "   E-MTBFp: Mean (productive) time between equipment-related failures", szBuf);

        sprintf(szBuf, "%0.2f", dMCBF);
        insertValue(3, "   MCBF:    Mean cycles between failures", szBuf);

        sprintf(szBuf, "%0.2f", dEqMCBF);
        insertValue(4, "   E-MCBF:  Mean cycles between equipment-related failures", szBuf);

        //calculate availability
        double dEqDepUptimeP = 0.0; 
        double dSupplierDepUptimeP = 0.0;
        double dOperationalUptimeP = 0.0;
        m_pARAMS->getEqAvailability(dEqDepUptimeP, dSupplierDepUptimeP, dOperationalUptimeP);

        insertValue(5, NULL, NULL);
        insertValue(6, "EQUIPMENT AVAILABILITY", NULL);

        sprintf(szBuf, "%0.2f", dEqDepUptimeP);
        insertValue(7, "   Equipment dependent uptime (%)", szBuf);

        sprintf(szBuf, "%0.2f", dSupplierDepUptimeP);
        insertValue(8, "   Supplier dependent uptime (%)", szBuf);

        sprintf(szBuf, "%0.2f", dOperationalUptimeP);
        insertValue(9, "   Operational uptime (%)", szBuf);

        //calculate maintainability
        double dMTTR = 0.0;
        double dEqMTTR = 0.0;
        double dMTOL = 0.0;
        double dEqDepSDTimeP = 0.0; 
        double dSuppDepSDTimeP = 0.0;
        m_pARAMS->getEqMaintainability(dMTTR, dEqMTTR, dMTOL,
            dEqDepSDTimeP, dSuppDepSDTimeP);

        insertValue(10, NULL, NULL);
        insertValue(11, "EQUIPMENT MAINTAINABILITY", NULL);

        sprintf(szBuf, "%0.2f", dMTTR);
        insertValue(12, "   MTTR: Mean time to repair", szBuf);

        sprintf(szBuf, "%0.2f", dEqMTTR);
        insertValue(13, "   E-MTTR: Mean time to repair for equipment-related failures", szBuf);

        sprintf(szBuf, "%0.2f", dMTOL);
        insertValue(14, "   MTOL: Mean time off-line", szBuf);

        sprintf(szBuf, "%0.2f", dEqDepSDTimeP);
        insertValue(15, "   Equipment dependent scheduled downtime (%)", szBuf);
        
        sprintf(szBuf, "%0.2f", dSuppDepSDTimeP);
        insertValue(16, "   Supplier dependent scheduled downtime (%)", szBuf);

        //calculate utilization
        double dOperationalUutilizationP = 0.0; 
        double dTotalUtilizationP = 0.0;
        m_pARAMS->getEqUtilization(dOperationalUutilizationP, dTotalUtilizationP);

        insertValue(17, NULL, NULL);
        insertValue(18, "EQUIPMENT UTILIZATION", NULL);

        sprintf(szBuf, "%0.2f", dOperationalUutilizationP);
        insertValue(19, "   Operational utilization (%)", szBuf);

        sprintf(szBuf, "%0.2f", dTotalUtilizationP);
        insertValue(20, "   Total utilization (%)", szBuf);
    }
    catch (CGEMErr& GErr) 
    {
        m_pDrv->onError("ARAMSM", GErr.what());
    }
}

void PropARAMSMeas::insertValue(int iIndex, const char* pszMetric, 
                                const char* pszValue)
{
    LVITEM lvi;

    lvi.mask =  LVIF_TEXT;
    lvi.iItem = iIndex;
    lvi.iSubItem = 0;
    lvi.pszText = (char*)pszMetric;
    m_lstMetric.InsertItem(&lvi);

    lvi.iSubItem = 1;
    lvi.pszText = (char*)pszValue;
    m_lstMetric.SetItem(&lvi);
}

void PropARAMSMeas::insertGroup(int iIndex, const char* pszGroupName)
{
    LVITEM lvi;

    lvi.mask =  LVIF_TEXT;
    lvi.iItem = iIndex;
    lvi.iSubItem = 0;
    lvi.pszText = (char*)pszGroupName;
    m_lstMetric.InsertItem(&lvi);
}

void PropARAMSMeas::OnButtonUpdateRamMeas()
{
    UpdateData(TRUE);

    int iSelection = m_lstMetric.GetSelectionMark();
    int iTopmost = m_lstMetric.GetTopIndex();

    meas();

    if(iSelection != -1)
    {
        m_lstMetric.SetFocus();
        m_lstMetric.SetItemState(iSelection, LVIS_SELECTED, LVIS_SELECTED);

        HWND hwnd;
        GetDlgItem(IDC_LIST_METRIC, &hwnd);
        ListView_SetSelectionMark(hwnd, iSelection);
    }

    int iLast = iTopmost + m_lstMetric.GetCountPerPage() - 1;
    m_lstMetric.EnsureVisible(iLast, TRUE);
}
