// DBDlg.cpp : implementation file
//

#include "stdafx.h"
#include "cgemasl.h"
#include "cgemaslDlg.h"
#include "VarCfgItem.h"
#include "ECCfgItem.h"
#include "SVCfgItem.h"
#include "DVCfgItem.h"
#include "ALCfgItem.h"
#include "CECfgItem.h"
#include "DBDlg.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// DBDlg dialog


DBDlg::DBDlg(CWnd* pParent /*=NULL*/)
	: CDialog(DBDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(DBDlg)
	m_iType = 0;
	//}}AFX_DATA_INIT

    cgemaslDlg* pMainDlg = (cgemaslDlg*)AfxGetApp()->GetMainWnd();
    m_pGem = &(pMainDlg->getGEM());
}


void DBDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(DBDlg)
	DDX_Control(pDX, IDC_LIST_OBJ, m_ListObj);
	DDX_Radio(pDX, IDC_RADIO_EC, m_iType);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(DBDlg, CDialog)
	//{{AFX_MSG_MAP(DBDlg)
	ON_BN_CLICKED(IDC_RADIO_EC, OnRadioEC)
	ON_BN_CLICKED(IDC_RADIO_SV, OnRadioSV)
	ON_BN_CLICKED(IDC_RADIO_DV, OnRadioDV)
	ON_BN_CLICKED(IDC_RADIO_AL, OnRadioAL)
	ON_BN_CLICKED(IDC_RADIO_CE, OnRadioCE)
	ON_BN_CLICKED(IDC_BUTTON_UPDATE, OnButtonUpdate)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// DBDlg message handlers

BOOL DBDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
    DWORD dwExStyle = m_ListObj.GetExtendedStyle();
    m_ListObj.SetExtendedStyle(dwExStyle | 
        LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);
        
    OnRadioEC();

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void DBDlg::OnRadioEC() 
{
//    UpdateData(TRUE);

    SetDlgItemText(IDC_STATIC_DATA, "EC (Equipment Constants) list"); 
    fillEC();
}

void DBDlg::OnRadioSV() 
{
//    UpdateData(TRUE);

    SetDlgItemText(IDC_STATIC_DATA, "SV (Status Variables) list"); 
    fillSV();
}

void DBDlg::OnRadioDV() 
{
//	UpdateData(TRUE);
    
    SetDlgItemText(IDC_STATIC_DATA, "DV (Data Variables) list"); 
    fillDV();
}

void DBDlg::OnRadioAL() 
{
//    UpdateData(TRUE);
    
    SetDlgItemText(IDC_STATIC_DATA, "AL (Alarms) list"); 
    fillAL();
}

void DBDlg::OnRadioCE() 
{
//    UpdateData(TRUE);
    
    SetDlgItemText(IDC_STATIC_DATA, "CE (Collection Events) list"); 
    fillCE();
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
    int nColInterval = rect.Width()/12;

    m_ListObj.InsertColumn(0, _T("ID"), LVCFMT_LEFT, nColInterval);
    m_ListObj.InsertColumn(1, _T("Name"), LVCFMT_LEFT, nColInterval * 3);
    m_ListObj.InsertColumn(2, _T("Access Type"), LVCFMT_LEFT, nColInterval * 2);
    m_ListObj.InsertColumn(3, _T("Built Type"), LVCFMT_LEFT, nColInterval * 2);
    m_ListObj.InsertColumn(4, _T("Data Type"), LVCFMT_LEFT, nColInterval * 2);
    m_ListObj.InsertColumn(5, _T("Value"), LVCFMT_LEFT, nColInterval * 3);
    m_ListObj.InsertColumn(6, _T("CountMin"), LVCFMT_LEFT, nColInterval * 2);
    m_ListObj.InsertColumn(7, _T("CountMax"), LVCFMT_LEFT, nColInterval * 2);
    m_ListObj.InsertColumn(8, _T("Def. Value"), LVCFMT_LEFT, nColInterval * 3);
    m_ListObj.InsertColumn(9, _T("Min. Value"), LVCFMT_LEFT, nColInterval * 3);
    m_ListObj.InsertColumn(10, _T("Max. Value"), LVCFMT_LEFT, nColInterval * 3);
    m_ListObj.InsertColumn(11, _T("Units"), LVCFMT_LEFT, nColInterval);
    
	try
	{
		//Getting EC variables ID list
		std::list<VID> lstVID;
		std::list<VID>::iterator iter;
		m_pGem->getVIDList(lstVID, cgEC, false);
    
		LVITEM lvi;
		CString strItem;

		int iRow = 0;
		for (iter = lstVID.begin(); iter != lstVID.end(); ++iter)
		{
			const ECCfgItem* pVarItem = (const ECCfgItem*)m_pGem->getVarCfgItem(*iter);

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
			lvi.pszText = (char*)VarHelper::getAccessTypeDesc(pVarItem->getAccessType());
			m_ListObj.SetItem(&lvi);

			// Set subitem "Built Type"
			lvi.iSubItem = 3;
			lvi.pszText = (char*)VarHelper::getBuiltTypeDesc(pVarItem->getBuiltType());
			m_ListObj.SetItem(&lvi);

			// Set subitem "Data Type"
			lvi.iSubItem = 4;
			lvi.pszText = (char*)VarHelper::getDataTypeDesc(pVarItem->getDataType());
			m_ListObj.SetItem(&lvi);

			std::string sValue;

			// Set subitem "Value"
			lvi.iSubItem = 5;
			CDataItem& diValue = const_cast<CDataItem&>(pVarItem->getValue());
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
			CDataItem& diDefValue = const_cast<CDataItem&>(pVarItem->getDefaultValue());
			diDefValue.SetBeginforGetValue();
			diDefValue.GetValueAsString(sValue);
			lvi.pszText = (char*)sValue.c_str();
			m_ListObj.SetItem(&lvi);

			// Set subitem "Min. Value"
			lvi.iSubItem = 9;
			CDataItem& diMinValue = const_cast<CDataItem&>(pVarItem->getMinValue());
			diMinValue.SetBeginforGetValue();
			diMinValue.GetValueAsString(sValue);
			lvi.pszText = (char*)sValue.c_str();
			m_ListObj.SetItem(&lvi);

			// Set subitem "Max. Value"
			lvi.iSubItem = 10;
			CDataItem& diMaxValue = const_cast<CDataItem&>(pVarItem->getMaxValue());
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
	catch (CGEMErr& E)
	{
		m_pGem->getLog()->add(PrgError, "DBDLG", E.what());
	}
}

void DBDlg::fillSV()
{
    removeAllItems();

    CRect rect;
    m_ListObj.GetClientRect(&rect);
    int nColInterval = rect.Width()/12;

    m_ListObj.InsertColumn(0, _T("ID"), LVCFMT_LEFT, nColInterval);
    m_ListObj.InsertColumn(1, _T("Name"), LVCFMT_LEFT, nColInterval * 3);
    m_ListObj.InsertColumn(2, _T("Access Type"), LVCFMT_LEFT, nColInterval * 2);
    m_ListObj.InsertColumn(3, _T("Built Type"), LVCFMT_LEFT, nColInterval * 2);
    m_ListObj.InsertColumn(4, _T("Data Type"), LVCFMT_LEFT, nColInterval * 2);
    m_ListObj.InsertColumn(5, _T("Value"), LVCFMT_LEFT, nColInterval * 3);
    m_ListObj.InsertColumn(6, _T("CountMin"), LVCFMT_LEFT, nColInterval * 2);
    m_ListObj.InsertColumn(7, _T("CountMax"), LVCFMT_LEFT, nColInterval * 2);
    m_ListObj.InsertColumn(8, _T("Limits Min."), LVCFMT_LEFT, nColInterval * 3);
    m_ListObj.InsertColumn(9, _T("Limits Max."), LVCFMT_LEFT, nColInterval * 3);
    m_ListObj.InsertColumn(10, _T("CE Limits"), LVCFMT_LEFT, nColInterval * 3);
    m_ListObj.InsertColumn(11, _T("Units"), LVCFMT_LEFT, nColInterval);
    
	try
	{
    
		//Getting SV variables ID list
		std::list<VID> lstVID;
		std::list<VID>::iterator iter;
		m_pGem->getVIDList(lstVID, cgSV, false);
    
		LVITEM lvi;
		CString strItem;

		int iRow = 0;
		for (iter = lstVID.begin(); iter != lstVID.end(); ++iter)
		{
			const SVCfgItem* pVarItem = (const SVCfgItem*)m_pGem->getVarCfgItem(*iter);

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
			lvi.pszText = (char*)VarHelper::getAccessTypeDesc(pVarItem->getAccessType());
			m_ListObj.SetItem(&lvi);

			// Set subitem "Built Type"
			lvi.iSubItem = 3;
			lvi.pszText = (char*)VarHelper::getBuiltTypeDesc(pVarItem->getBuiltType());
			m_ListObj.SetItem(&lvi);

			// Set subitem "Data Type"
			lvi.iSubItem = 4;
			lvi.pszText = (char*)VarHelper::getDataTypeDesc(pVarItem->getDataType());
			m_ListObj.SetItem(&lvi);

			std::string sValue;

			// Set subitem "Value"
			lvi.iSubItem = 5;
			CDataItem& diValue = const_cast<CDataItem&>(pVarItem->getValue());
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
			CDataItem& diLimMinValue = const_cast<CDataItem&>(pVarItem->getLimitsMin());
			diLimMinValue.SetBeginforGetValue();
			diLimMinValue.GetValueAsString(sValue);
			lvi.pszText = (char*)sValue.c_str();
			m_ListObj.SetItem(&lvi);

			// Set subitem "Limits Max"
			lvi.iSubItem = 9;
			CDataItem& diLimMaxValue = const_cast<CDataItem&>(pVarItem->getLimitsMax());
			diLimMaxValue.SetBeginforGetValue();
			diLimMaxValue.GetValueAsString(sValue);
			lvi.pszText = (char*)sValue.c_str();
			m_ListObj.SetItem(&lvi);

			// Set subitem "CE Limits"
			lvi.iSubItem = 10;
			lvi.pszText = (char*)pVarItem->getCELimit().c_str();
			m_ListObj.SetItem(&lvi);

			// Set subitem "Units"
			lvi.iSubItem = 11;
			lvi.pszText = (char*)pVarItem->getUnits();
			m_ListObj.SetItem(&lvi);
		}
	}
	catch (CGEMErr& E)
	{
		m_pGem->getLog()->add(PrgError, "DBDLG", E.what());
	}
}

void DBDlg::fillDV()
{
    removeAllItems();

    CRect rect;
    m_ListObj.GetClientRect(&rect);
    int nColInterval = rect.Width()/12;

    m_ListObj.InsertColumn(0, _T("ID"), LVCFMT_LEFT, nColInterval);
    m_ListObj.InsertColumn(1, _T("Name"), LVCFMT_LEFT, nColInterval * 3);
    m_ListObj.InsertColumn(2, _T("Access Type"), LVCFMT_LEFT, nColInterval * 2);
    m_ListObj.InsertColumn(3, _T("Built Type"), LVCFMT_LEFT, nColInterval * 2);
    m_ListObj.InsertColumn(4, _T("Data Type"), LVCFMT_LEFT, nColInterval * 2);
    m_ListObj.InsertColumn(5, _T("Value"), LVCFMT_LEFT, nColInterval * 3);
    m_ListObj.InsertColumn(6, _T("CountMin"), LVCFMT_LEFT, nColInterval * 2);
    m_ListObj.InsertColumn(7, _T("CountMax"), LVCFMT_LEFT, nColInterval * 2);
    m_ListObj.InsertColumn(8, _T("Units"), LVCFMT_LEFT, nColInterval);
    

    try
	{
		//Getting DV variables ID list
		std::list<VID> lstVID;
		std::list<VID>::iterator iter;
		m_pGem->getVIDList(lstVID, cgDV, false);
    
		LVITEM lvi;
		CString strItem;

		int iRow = 0;
		for (iter = lstVID.begin(); iter != lstVID.end(); ++iter)
		{
			const DVCfgItem* pVarItem = (const DVCfgItem*)m_pGem->getVarCfgItem(*iter);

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
			lvi.pszText = (char*)VarHelper::getAccessTypeDesc(pVarItem->getAccessType());
			m_ListObj.SetItem(&lvi);

			// Set subitem "Built Type"
			lvi.iSubItem = 3;
			lvi.pszText = (char*)VarHelper::getBuiltTypeDesc(pVarItem->getBuiltType());
			m_ListObj.SetItem(&lvi);

			// Set subitem "Data Type"
			lvi.iSubItem = 4;
			lvi.pszText = (char*)VarHelper::getDataTypeDesc(pVarItem->getDataType());
			m_ListObj.SetItem(&lvi);

			std::string sValue;

			// Set subitem "Value"
			lvi.iSubItem = 5;
			CDataItem& diValue = const_cast<CDataItem&>(pVarItem->getValue());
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
	catch (CGEMErr& E)
	{
		m_pGem->getLog()->add(PrgError, "DBDLG", E.what());
	}
}

void DBDlg::fillAL()
{
    removeAllItems();

    CRect rect;
    m_ListObj.GetClientRect(&rect);
    int nColInterval = rect.Width()/12;

    m_ListObj.InsertColumn(0, _T("ID"), LVCFMT_LEFT, nColInterval);
    m_ListObj.InsertColumn(1, _T("Name"), LVCFMT_LEFT, nColInterval * 3);
    m_ListObj.InsertColumn(2, _T("Built Type"), LVCFMT_LEFT, nColInterval * 2);
    m_ListObj.InsertColumn(3, _T("ALCD"), LVCFMT_LEFT, nColInterval);
    m_ListObj.InsertColumn(4, _T("ALTX"), LVCFMT_LEFT, nColInterval * 3);
    m_ListObj.InsertColumn(5, _T("CEON"), LVCFMT_LEFT, nColInterval * 3);
    m_ListObj.InsertColumn(6, _T("CEOFF"), LVCFMT_LEFT, nColInterval * 3);
    
	try
	{
		//Getting AL ID list
		std::list<VID> lstVID;
		std::list<VID>::iterator iter;
		m_pGem->getALIDList(lstVID);
    
		LVITEM lvi;
		CString strItem;

		int iRow = 0;
		for (iter = lstVID.begin(); iter != lstVID.end(); ++iter)
		{
			const ALCfgItem* pVarItem = (const ALCfgItem*)m_pGem->getALCfgItem(*iter);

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
			lvi.pszText = (char*)VarHelper::getBuiltTypeDesc(pVarItem->getBuiltType());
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

		}
	}
	catch (CGEMErr& E)
	{
		m_pGem->getLog()->add(PrgError, "DBDLG", E.what());
	}
}

void DBDlg::fillCE()
{
    removeAllItems();

    CRect rect;
    m_ListObj.GetClientRect(&rect);
    int nColInterval = rect.Width()/12;

    m_ListObj.InsertColumn(0, _T("ID"), LVCFMT_LEFT, nColInterval);
    m_ListObj.InsertColumn(1, _T("Name"), LVCFMT_LEFT, nColInterval * 3);
    m_ListObj.InsertColumn(2, _T("Built Type"), LVCFMT_LEFT, nColInterval * 2);
    
	try
	{

		//Getting CE ID list
		std::list<VID> lstVID;
		std::list<VID>::iterator iter;
		m_pGem->getCEIDList(lstVID);
    
		LVITEM lvi;
		CString strItem;

		int iRow = 0;
		for (iter = lstVID.begin(); iter != lstVID.end(); ++iter)
		{
			const CECfgItem* pVarItem = (const CECfgItem*)m_pGem->getCECfgItem(*iter);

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
			lvi.pszText = (char*)VarHelper::getBuiltTypeDesc(pVarItem->getBuiltType());
			m_ListObj.SetItem(&lvi);
		}
	}
	catch (CGEMErr& E)
	{
		m_pGem->getLog()->add(PrgError, "DBDLG", E.what());
	}
}

void DBDlg::OnButtonUpdate() 
{
	UpdateData(TRUE);
	
	int iSelection = m_ListObj.GetSelectionMark();
	    
    switch(m_iType)
    {
        case 0:
            OnRadioEC();
            break;
        
        case 1:
            OnRadioSV();
            break;

        case 2:
            OnRadioDV();
            break;

        case 3:
            OnRadioAL();
            break;

        case 4:
            OnRadioCE();
            break;
    }

	if(iSelection != -1)
	{
		int iRet = m_ListObj.SetSelectionMark(iSelection);
	}
	UpdateData(FALSE);
}

void DBDlg::OnOK() 
{

}


