//-----------------------------------------------------------------------------
//
//  Workfile:       DBDlg.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        24/7/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    GEM database viewer dialog.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           24/7/2005
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#include "stdafx.h"
#include "cgemK3.h"
#include "cgemK3Dlg.h"
#include "DBDlg.h"
#include "CfgEquip.h"

using namespace cgem;

IMPLEMENT_DYNAMIC(DBDlg, CDialog)
DBDlg::DBDlg(CWnd* pParent /*=NULL*/)
	: CDialog(DBDlg::IDD, pParent)
    , m_iType(0)
{
    cgemK3Dlg* pMainDlg = dynamic_cast<cgemK3Dlg*>(AfxGetApp()->GetMainWnd());
    assert(pMainDlg != NULL);

    m_pDrv = pMainDlg->getGEM();
}

DBDlg::~DBDlg()
{
}

void DBDlg::DoDataExchange(CDataExchange* pDX)
{
    CDialog::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_LIST_OBJ, m_ListObj);
    DDX_Radio(pDX, IDC_RADIO_EC, m_iType);
}


BEGIN_MESSAGE_MAP(DBDlg, CDialog)
    ON_BN_CLICKED(IDC_RADIO_EC, OnBnClickedRadioEc)
    ON_BN_CLICKED(IDC_RADIO_SV, OnBnClickedRadioSv)
    ON_BN_CLICKED(IDC_RADIO_DV, OnBnClickedRadioDv)
    ON_BN_CLICKED(IDC_RADIO_AL, OnBnClickedRadioAl)
    ON_BN_CLICKED(IDC_RADIO_CE, OnBnClickedRadioCe)
    ON_BN_CLICKED(IDC_BUTTON_UPDATE, OnBnClickedButtonUpdate)
    ON_BN_CLICKED(IDCANCEL, OnBnClickedCancel)
END_MESSAGE_MAP()
BOOL DBDlg::OnInitDialog()
{
    CDialog::OnInitDialog();

    DWORD dwExStyle = m_ListObj.GetExtendedStyle();
    m_ListObj.SetExtendedStyle(dwExStyle | 
        LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);

    OnBnClickedRadioEc();

    return TRUE;  // return TRUE unless you set the focus to a control
    // EXCEPTION: OCX Property Pages should return FALSE
}

void DBDlg::OnBnClickedRadioEc()
{
    SetDlgItemText(IDC_STATIC_DATA, "EC (Equipment Constants) list"); 
    fillEC();
}

void DBDlg::OnBnClickedRadioSv()
{
    SetDlgItemText(IDC_STATIC_DATA, "SV (Status Variables) list"); 
    fillSV();
}

void DBDlg::OnBnClickedRadioDv()
{
    SetDlgItemText(IDC_STATIC_DATA, "DV (Data Variables) list"); 
    fillDV();
}

void DBDlg::OnBnClickedRadioAl()
{
    SetDlgItemText(IDC_STATIC_DATA, "AL (Alarms) list"); 
    fillAL();
}

void DBDlg::OnBnClickedRadioCe()
{
    SetDlgItemText(IDC_STATIC_DATA, "CE (Collection Events) list"); 
    fillCE();
}

void DBDlg::OnBnClickedButtonUpdate()
{
    UpdateData(TRUE);

    int iSelection = m_ListObj.GetSelectionMark();
    int iTopmost = m_ListObj.GetTopIndex();

    switch(m_iType)
    {
    case 0:
        OnBnClickedRadioEc();
        break;

    case 1:
        OnBnClickedRadioSv();
        break;

    case 2:
        OnBnClickedRadioDv();
        break;

    case 3:
        OnBnClickedRadioAl();
        break;

    case 4:
        OnBnClickedRadioCe();
        break;
    }

    if(iSelection != -1)
    {
        m_ListObj.SetFocus();
        m_ListObj.SetItemState(iSelection, LVIS_SELECTED, LVIS_SELECTED);

        HWND hwnd;
        GetDlgItem(IDC_LIST_OBJ, &hwnd);
        ListView_SetSelectionMark(hwnd, iSelection);
    }

    int iLast = iTopmost + m_ListObj.GetCountPerPage() - 1;
    m_ListObj.EnsureVisible(iLast, TRUE);
}

void DBDlg::OnBnClickedCancel()
{
    OnCancel();
}

void DBDlg::removeAllItems()
{
    m_ListObj.DeleteAllItems();
    int iColCount = m_ListObj.GetHeaderCtrl()->GetItemCount();
    for (int i = 0; i < iColCount; i++)
    {
        m_ListObj.DeleteColumn(0);
    }
}

void DBDlg::fillEC()
{
    removeAllItems();

    CRect rect;
    m_ListObj.GetClientRect(&rect);
    int nColInterval = rect.Width()/10;

    m_ListObj.InsertColumn(0, _T("ID"), LVCFMT_LEFT, nColInterval);
    m_ListObj.InsertColumn(1, _T("Name"), LVCFMT_LEFT, nColInterval * 3);
    m_ListObj.InsertColumn(2, _T("Access Type"), LVCFMT_LEFT, nColInterval);
    m_ListObj.InsertColumn(3, _T("Built Type"), LVCFMT_LEFT, nColInterval);
    m_ListObj.InsertColumn(4, _T("Data Type"), LVCFMT_LEFT, nColInterval);
    m_ListObj.InsertColumn(5, _T("Value"), LVCFMT_LEFT, nColInterval * 3);
    m_ListObj.InsertColumn(6, _T("CountMin"), LVCFMT_LEFT, nColInterval);
    m_ListObj.InsertColumn(7, _T("CountMax"), LVCFMT_LEFT, nColInterval);
    m_ListObj.InsertColumn(8, _T("Def. Value"), LVCFMT_LEFT, nColInterval * 3);
    m_ListObj.InsertColumn(9, _T("Min. Value"), LVCFMT_LEFT, nColInterval * 3);
    m_ListObj.InsertColumn(10, _T("Max. Value"), LVCFMT_LEFT, nColInterval * 3);
    m_ListObj.InsertColumn(11, _T("Units"), LVCFMT_LEFT, nColInterval);

    try
    {
        //Getting EC variables ID list
        std::list<VID> lstVID;
        std::list<VID>::iterator iter;
        m_pDrv->getCfg()->getVIDList(lstVID, cgEC, false);

        LVITEM lvi;
        CString strItem;

        int iRow = 0;
        for (iter = lstVID.begin(); iter != lstVID.end(); ++iter)
        {
            const CfgItemEC* pVarItem = dynamic_cast<const CfgItemEC*>(m_pDrv->getCfg()->getCfgItemVAR(*iter));
            assert(pVarItem != NULL);

            // Insert the "ID" item
            lvi.mask =  LVIF_TEXT;
            lvi.iItem = iRow++;
            lvi.iSubItem = 0;
            strItem.Format("%u", pVarItem->getID());
            lvi.pszText = (LPTSTR)(LPCTSTR)(strItem);
            m_ListObj.InsertItem(&lvi);

            // Set subitem "Name"
            lvi.iSubItem = 1;
            lvi.pszText = (char*)pVarItem->getName();
            m_ListObj.SetItem(&lvi);

            // Set subitem "Access Type"
            lvi.iSubItem = 2;
            lvi.pszText = (char*)CfgItemVAR::getAccessTypeDesc(pVarItem->getAccessType());
            m_ListObj.SetItem(&lvi);

            // Set subitem "Built Type"
            lvi.iSubItem = 3;
            lvi.pszText = (char*)CfgItemVAR::getBuiltTypeDesc(pVarItem->getBuiltType());
            m_ListObj.SetItem(&lvi);

            // Set subitem "Data Type"
            lvi.iSubItem = 4;
            lvi.pszText = (char*)CfgItemVAR::getDataTypeDesc(pVarItem->getDataType());
            m_ListObj.SetItem(&lvi);

            std::string sValue;

            // Set subitem "Value"
            lvi.iSubItem = 5;

            const CDataItem& diValue = m_pDrv->getCfg()->getVarValue(pVarItem->getName());

            diValue.SetBeginforGetValue();
            diValue.GetValueAsString(sValue);
            lvi.pszText = (char*)sValue.c_str();
            m_ListObj.SetItem(&lvi);

            // Set subitem "CountMin"
            lvi.iSubItem = 6;
            strItem.Format("%u", pVarItem->getMinCount());
            lvi.pszText = (LPTSTR)(LPCTSTR)(strItem);
            m_ListObj.SetItem(&lvi);

            // Set subitem "CountMax"
            lvi.iSubItem = 7;
            strItem.Format("%u", pVarItem->getMaxCount());
            lvi.pszText = (LPTSTR)(LPCTSTR)(strItem);
            m_ListObj.SetItem(&lvi);

            // Set subitem "Def. Value"
            lvi.iSubItem = 8;
            const CDataItem& diDefValue = pVarItem->getDefaultValue();
            diDefValue.SetBeginforGetValue();
            diDefValue.GetValueAsString(sValue);
            lvi.pszText = (char*)sValue.c_str();
            m_ListObj.SetItem(&lvi);

            // Set subitem "Min. Value"
            lvi.iSubItem = 9;
            const CDataItem& diMinValue = pVarItem->getMinValue();
            diMinValue.SetBeginforGetValue();
            diMinValue.GetValueAsString(sValue);
            lvi.pszText = (char*)sValue.c_str();
            m_ListObj.SetItem(&lvi);

            // Set subitem "Max. Value"
            lvi.iSubItem = 10;
            const CDataItem& diMaxValue = pVarItem->getMaxValue();
            diMaxValue.SetBeginforGetValue();
            diMaxValue.GetValueAsString(sValue);
            lvi.pszText = (char*)sValue.c_str();
            m_ListObj.SetItem(&lvi);

            // Set subitem "Units"
            lvi.iSubItem = 11;
            lvi.pszText = (char*)pVarItem->getUnits();
            m_ListObj.SetItem(&lvi);
        }
    }
    catch (CGEMErr& GErr)
    {
        m_pDrv->onError("DBDLG", GErr.what());
    }
}

void DBDlg::fillSV()
{
    removeAllItems();

    CRect rect;
    m_ListObj.GetClientRect(&rect);
    int nColInterval = rect.Width()/10;

    m_ListObj.InsertColumn(0, _T("ID"), LVCFMT_LEFT, nColInterval);
    m_ListObj.InsertColumn(1, _T("Name"), LVCFMT_LEFT, nColInterval * 3);
    m_ListObj.InsertColumn(2, _T("Access Type"), LVCFMT_LEFT, nColInterval);
    m_ListObj.InsertColumn(3, _T("Built Type"), LVCFMT_LEFT, nColInterval);
    m_ListObj.InsertColumn(4, _T("Data Type"), LVCFMT_LEFT, nColInterval);
    m_ListObj.InsertColumn(5, _T("Value"), LVCFMT_LEFT, nColInterval * 3);
    m_ListObj.InsertColumn(6, _T("CountMin"), LVCFMT_LEFT, nColInterval);
    m_ListObj.InsertColumn(7, _T("CountMax"), LVCFMT_LEFT, nColInterval);
    m_ListObj.InsertColumn(8, _T("Limits Min."), LVCFMT_LEFT, nColInterval);
    m_ListObj.InsertColumn(9, _T("Limits Max."), LVCFMT_LEFT, nColInterval);
    m_ListObj.InsertColumn(10, _T("CE Limits"), LVCFMT_LEFT, nColInterval);
    m_ListObj.InsertColumn(11, _T("Units"), LVCFMT_LEFT, nColInterval);

    try
    {

        //Getting SV variables ID list
        std::list<VID> lstVID;
        std::list<VID>::iterator iter;
        m_pDrv->getCfg()->getVIDList(lstVID, cgSV, false);

        LVITEM lvi;
        CString strItem;

        int iRow = 0;
        for (iter = lstVID.begin(); iter != lstVID.end(); ++iter)
        {
            const CfgItemSV* pVarItem = dynamic_cast<const CfgItemSV*>(m_pDrv->getCfg()->getCfgItemVAR(*iter));
            assert(pVarItem != NULL);

            // Insert the "ID" item
            lvi.mask =  LVIF_TEXT;
            lvi.iItem = iRow++;
            lvi.iSubItem = 0;
            strItem.Format("%u", pVarItem->getID());
            lvi.pszText = (LPTSTR)(LPCTSTR)(strItem);
            m_ListObj.InsertItem(&lvi);

            // Set subitem "Name"
            lvi.iSubItem = 1;
            lvi.pszText = (char*)pVarItem->getName();
            m_ListObj.SetItem(&lvi);

            // Set subitem "Access Type"
            lvi.iSubItem = 2;
            lvi.pszText = (char*)CfgItemVAR::getAccessTypeDesc(pVarItem->getAccessType());
            m_ListObj.SetItem(&lvi);

            // Set subitem "Built Type"
            lvi.iSubItem = 3;
            lvi.pszText = (char*)CfgItemVAR::getBuiltTypeDesc(pVarItem->getBuiltType());
            m_ListObj.SetItem(&lvi);

            // Set subitem "Data Type"
            lvi.iSubItem = 4;
            lvi.pszText = (char*)CfgItemVAR::getDataTypeDesc(pVarItem->getDataType());
            m_ListObj.SetItem(&lvi);

            std::string sValue;

            // Set subitem "Value"
            lvi.iSubItem = 5;
            
            const CDataItem& diValue = m_pDrv->getCfg()->getVarValue(pVarItem->getName());
            diValue.SetBeginforGetValue();
            diValue.GetValueAsString(sValue);
            lvi.pszText = (char*)sValue.c_str();
            m_ListObj.SetItem(&lvi);

            // Set subitem "CountMin"
            lvi.iSubItem = 6;
            strItem.Format("%u", pVarItem->getMinCount());
            lvi.pszText = (LPTSTR)(LPCTSTR)(strItem);
            m_ListObj.SetItem(&lvi);

            // Set subitem "CountMax"
            lvi.iSubItem = 7;
            strItem.Format("%u", pVarItem->getMaxCount());
            lvi.pszText = (LPTSTR)(LPCTSTR)(strItem);
            m_ListObj.SetItem(&lvi);

            // Set subitem "Limits Min"
            lvi.iSubItem = 8;
            const CDataItem& diLimMinValue = pVarItem->getLimitsMin();
            diLimMinValue.SetBeginforGetValue();
            diLimMinValue.GetValueAsString(sValue);
            lvi.pszText = (char*)sValue.c_str();
            m_ListObj.SetItem(&lvi);

            // Set subitem "Limits Max"
            lvi.iSubItem = 9;
            const CDataItem& diLimMaxValue = pVarItem->getLimitsMax();
            diLimMaxValue.SetBeginforGetValue();
            diLimMaxValue.GetValueAsString(sValue);
            lvi.pszText = (char*)sValue.c_str();
            m_ListObj.SetItem(&lvi);

            // Set subitem "CE Limits"
            lvi.iSubItem = 10;
            lvi.pszText = (char*)pVarItem->getCELimit();
            m_ListObj.SetItem(&lvi);

            // Set subitem "Units"
            lvi.iSubItem = 11;
            lvi.pszText = (char*)pVarItem->getUnits();
            m_ListObj.SetItem(&lvi);
        }
    }
    catch (CGEMErr& GErr)
    {
        m_pDrv->onError("DBDLG", GErr.what());
    }
}

void DBDlg::fillDV()
{
    removeAllItems();

    CRect rect;
    m_ListObj.GetClientRect(&rect);
    int nColInterval = rect.Width()/10;

    m_ListObj.InsertColumn(0, _T("ID"), LVCFMT_LEFT, nColInterval);
    m_ListObj.InsertColumn(1, _T("Name"), LVCFMT_LEFT, nColInterval * 3);
    m_ListObj.InsertColumn(2, _T("Access Type"), LVCFMT_LEFT, nColInterval);
    m_ListObj.InsertColumn(3, _T("Built Type"), LVCFMT_LEFT, nColInterval);
    m_ListObj.InsertColumn(4, _T("Data Type"), LVCFMT_LEFT, nColInterval);
    m_ListObj.InsertColumn(5, _T("Value"), LVCFMT_LEFT, nColInterval * 3);
    m_ListObj.InsertColumn(6, _T("CountMin"), LVCFMT_LEFT, nColInterval);
    m_ListObj.InsertColumn(7, _T("CountMax"), LVCFMT_LEFT, nColInterval);
    m_ListObj.InsertColumn(8, _T("Units"), LVCFMT_LEFT, nColInterval);


    try
    {
        //Getting DV variables ID list
        std::list<VID> lstVID;
        std::list<VID>::iterator iter;
        m_pDrv->getCfg()->getVIDList(lstVID, cgDV, false);

        LVITEM lvi;
        CString strItem;

        int iRow = 0;
        for (iter = lstVID.begin(); iter != lstVID.end(); ++iter)
        {
            const CfgItemDV* pVarItem = dynamic_cast<const CfgItemDV*>(m_pDrv->getCfg()->getCfgItemVAR(*iter));
            assert(pVarItem != NULL);

            // Insert the "ID" item
            lvi.mask =  LVIF_TEXT;
            lvi.iItem = iRow++;
            lvi.iSubItem = 0;
            strItem.Format("%u", pVarItem->getID());
            lvi.pszText = (LPTSTR)(LPCTSTR)(strItem);
            m_ListObj.InsertItem(&lvi);

            // Set subitem "Name"
            lvi.iSubItem = 1;
            lvi.pszText = (char*)pVarItem->getName();
            m_ListObj.SetItem(&lvi);

            // Set subitem "Access Type"
            lvi.iSubItem = 2;
            lvi.pszText = (char*)CfgItemVAR::getAccessTypeDesc(pVarItem->getAccessType());
            m_ListObj.SetItem(&lvi);

            // Set subitem "Built Type"
            lvi.iSubItem = 3;
            lvi.pszText = (char*)CfgItemVAR::getBuiltTypeDesc(pVarItem->getBuiltType());
            m_ListObj.SetItem(&lvi);

            // Set subitem "Data Type"
            lvi.iSubItem = 4;
            lvi.pszText = (char*)CfgItemVAR::getDataTypeDesc(pVarItem->getDataType());
            m_ListObj.SetItem(&lvi);

            std::string sValue;

            // Set subitem "Value"
            lvi.iSubItem = 5;
            const CDataItem& diValue = m_pDrv->getCfg()->getVarValue(pVarItem->getName());
            diValue.SetBeginforGetValue();
            diValue.GetValueAsString(sValue);
            lvi.pszText = (char*)sValue.c_str();
            m_ListObj.SetItem(&lvi);

            // Set subitem "CountMin"
            lvi.iSubItem = 6;
            strItem.Format("%u", pVarItem->getMinCount());
            lvi.pszText = (LPTSTR)(LPCTSTR)(strItem);
            m_ListObj.SetItem(&lvi);

            // Set subitem "CountMax"
            lvi.iSubItem = 7;
            strItem.Format("%u", pVarItem->getMaxCount());
            lvi.pszText = (LPTSTR)(LPCTSTR)(strItem);
            m_ListObj.SetItem(&lvi);

            // Set subitem "Units"
            lvi.iSubItem = 8;
            lvi.pszText = (char*)pVarItem->getUnits();
            m_ListObj.SetItem(&lvi);
        }
    }
    catch (CGEMErr& GErr)
    {
        m_pDrv->onError("DBDLG", GErr.what());
    }
}

void DBDlg::fillAL()
{
    removeAllItems();

    CRect rect;
    m_ListObj.GetClientRect(&rect);
    int nColInterval = rect.Width()/10;

    m_ListObj.InsertColumn(0, _T("ID"), LVCFMT_LEFT, nColInterval);
    m_ListObj.InsertColumn(1, _T("Name"), LVCFMT_LEFT, nColInterval * 2);
    m_ListObj.InsertColumn(2, _T("Built Type"), LVCFMT_LEFT, nColInterval);
    m_ListObj.InsertColumn(3, _T("ALCD"), LVCFMT_LEFT, nColInterval);
    m_ListObj.InsertColumn(4, _T("ALTX"), LVCFMT_LEFT, nColInterval * 2);
    m_ListObj.InsertColumn(5, _T("CEON"), LVCFMT_LEFT, nColInterval * 2);
    m_ListObj.InsertColumn(6, _T("CEOFF"), LVCFMT_LEFT, nColInterval * 2);

    m_ListObj.InsertColumn(7, _T("Enabled"), LVCFMT_LEFT, nColInterval);

    try
    {
        //Getting AL ID list
        std::list<VID> lstVID;
        std::list<VID>::iterator iter;
        m_pDrv->getCfg()->getALIDList(lstVID);

        LVITEM lvi;
        CString strItem;

        int iRow = 0;
        for (iter = lstVID.begin(); iter != lstVID.end(); ++iter)
        {
            const CfgItemAL* pVarItem = dynamic_cast<const CfgItemAL*>(m_pDrv->getCfg()->getCfgItemAL(*iter));
            assert (pVarItem != NULL);

            // Insert the "ID" item
            lvi.mask =  LVIF_TEXT;
            lvi.iItem = iRow++;
            lvi.iSubItem = 0;
            strItem.Format("%u", pVarItem->getID());
            lvi.pszText = (LPTSTR)(LPCTSTR)(strItem);
            m_ListObj.InsertItem(&lvi);

            // Set subitem "Name"
            lvi.iSubItem = 1;
            lvi.pszText = (char*)pVarItem->getName();
            m_ListObj.SetItem(&lvi);

            // Set subitem "Built Type"
            lvi.iSubItem = 2;
            lvi.pszText = (char*)CfgItemVAR::getBuiltTypeDesc(pVarItem->getBuiltType());
            m_ListObj.SetItem(&lvi);

            // Set subitem "ALCD"
            lvi.iSubItem = 3;
            strItem.Format("%u", pVarItem->getALCD());
            lvi.pszText = (LPTSTR)(LPCTSTR)(strItem);
            m_ListObj.SetItem(&lvi);

            // Set subitem "ALTX"
            lvi.iSubItem = 4;
            lvi.pszText = (char*)pVarItem->getALTX();
            m_ListObj.SetItem(&lvi);

            // Set subitem "CEON"
            lvi.iSubItem = 5;
            lvi.pszText = (char*)pVarItem->getCEON();
            m_ListObj.SetItem(&lvi);

            // Set subitem "CEOFF"
            lvi.iSubItem = 6;
            lvi.pszText = (char*)pVarItem->getCEOFF();
            m_ListObj.SetItem(&lvi);

            // Set subitem "Enabled"
            lvi.iSubItem = 7;
            lvi.pszText = pVarItem->getEnableStatus() ?  "true" : "false";
            m_ListObj.SetItem(&lvi);

        }
    }
    catch (CGEMErr& GErr)
    {
        m_pDrv->onError("DBDLG", GErr.what());
    }
}

void DBDlg::fillCE()
{
    removeAllItems();

    CRect rect;
    m_ListObj.GetClientRect(&rect);
    int nColInterval = rect.Width()/10;

    m_ListObj.InsertColumn(0, _T("ID"), LVCFMT_LEFT, nColInterval);
    m_ListObj.InsertColumn(1, _T("Name"), LVCFMT_LEFT, nColInterval * 3);
    m_ListObj.InsertColumn(2, _T("Built Type"), LVCFMT_LEFT, nColInterval);
    m_ListObj.InsertColumn(3, _T("Enabled"), LVCFMT_LEFT, nColInterval);

    try
    {

        //Getting CE ID list
        std::list<VID> lstVID;
        std::list<VID>::iterator iter;
        m_pDrv->getCfg()->getCEIDList(lstVID);

        LVITEM lvi;
        CString strItem;

        int iRow = 0;
        for (iter = lstVID.begin(); iter != lstVID.end(); ++iter)
        {
            const CfgItemCE* pVarItem = dynamic_cast<const CfgItemCE*>(m_pDrv->getCfg()->getCfgItemCE(*iter));
            assert(pVarItem != NULL);

            // Insert the "ID" item
            lvi.mask =  LVIF_TEXT;
            lvi.iItem = iRow++;
            lvi.iSubItem = 0;
            strItem.Format("%u", pVarItem->getID());
            lvi.pszText = (LPTSTR)(LPCTSTR)(strItem);
            m_ListObj.InsertItem(&lvi);

            // Set subitem "Name"
            lvi.iSubItem = 1;
            lvi.pszText = (char*)pVarItem->getName();
            m_ListObj.SetItem(&lvi);

            // Set subitem "Built Type"
            lvi.iSubItem = 2;
            lvi.pszText = (char*)CfgItemVAR::getBuiltTypeDesc(pVarItem->getBuiltType());
            m_ListObj.SetItem(&lvi);

            // Set subitem "Enabled"
            lvi.iSubItem = 3;
            lvi.pszText = pVarItem->getEnableStatus() ?  "true" : "false";
            m_ListObj.SetItem(&lvi);

            
        }
    }
    catch (CGEMErr& GErr)
    {
        m_pDrv->onError("DBDLG", GErr.what());
    }
}