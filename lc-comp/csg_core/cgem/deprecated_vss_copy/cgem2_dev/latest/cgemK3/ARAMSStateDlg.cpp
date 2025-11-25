//-----------------------------------------------------------------------------
//
//  Workfile:       ARAMSStateDlg.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        12/8/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    ARAMS substate and symptom selection dialog.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           12/8/2005
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#include "stdafx.h"
#include "cgemK3.h"
#include "cgemK3Dlg.h"
#include "ARAMSStateDlg.h"
#include "ARAMSSubstRDDlg.h"
#include "ARAMSSympRDDlg.h"
#include "TableDlg.h"

using namespace cgem;

int ARAMSStateDlg::m_iCurSubstateTblSel = 0;
int ARAMSStateDlg::m_iCurSymptomTblSel = 0;

IMPLEMENT_DYNAMIC(ARAMSStateDlg, CDialog)
ARAMSStateDlg::ARAMSStateDlg(CWnd* pParent /*=NULL*/)
	: CDialog(ARAMSStateDlg::IDD, pParent)
    , m_sComment(_T(""))
{
    cgemK3Dlg* pMainDlg = dynamic_cast<cgemK3Dlg*>(AfxGetApp()->GetMainWnd());
    assert(pMainDlg != NULL);
    m_pDrv = pMainDlg->getGEM();
}

ARAMSStateDlg::~ARAMSStateDlg()
{
}

void ARAMSStateDlg::DoDataExchange(CDataExchange* pDX)
{
    CDialog::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_LIST_ARAMS_STATES, m_lstARAMSStates);
    DDX_Control(pDX, IDC_LIST_SYMPTOM, m_lstARAMSSymp);
    DDX_Text(pDX, IDC_EDIT_COMMENT, m_sComment);
    DDX_Control(pDX, IDC_COMBO_SUBST_TABLES, m_cboSubstTbl);
    DDX_Control(pDX, IDC_COMBO_SYMPT_TABLES, m_cboSymptTbl);
    DDX_Control(pDX, IDC_EDIT_COMMENT, m_wndComment);
}


BEGIN_MESSAGE_MAP(ARAMSStateDlg, CDialog)
    ON_BN_CLICKED(IDC_BUTTON_ADD_ARAMS_STATE, OnButtonAddAramsState)
    ON_BN_CLICKED(IDC_BUTTON_EDIT_ARAMS_STATE, OnButtonEditAramsState)
    ON_BN_CLICKED(IDC_BUTTON_DELETE_ARAMS_STATE, OnButtonDeleteAramsState)
    ON_BN_CLICKED(IDC_BUTTON_ADD_SYMPTOM, OnButtonAddSymptom)
    ON_BN_CLICKED(IDC_BUTTON_EDIT_SYMPTOM, OnButtonEditSymptom)
    ON_BN_CLICKED(IDC_BUTTON_DELETE_SYMPTOM, OnButtonDeleteSymptom)
    ON_BN_CLICKED(IDOK, OnBnClickedOk)
    ON_BN_CLICKED(IDCANCEL, OnBnClickedCancel)
    ON_BN_CLICKED(IDC_BUTTON_UNSELECT, OnButtonUnselect)
    ON_CBN_SELCHANGE(IDC_COMBO_SUBST_TABLES, OnCbnSelchangeComboSubstTables)
    ON_CBN_SELCHANGE(IDC_COMBO_SYMPT_TABLES, OnCbnSelchangeComboSymptTables)
    ON_BN_CLICKED(IDC_BUTTON_ADD_STATE_TBL, OnButtonAddStateTbl)
    ON_BN_CLICKED(IDC_BUTTON_DELETE_STATE_TBL, OnButtonDeleteStateTbl)
    ON_BN_CLICKED(IDC_BUTTON_ADD_SYMTP_TBL, OnButtonAddSymtpTbl)
    ON_BN_CLICKED(IDC_BUTTON_DELETE_SYMTP_TBL, OnButtonDeleteSymtpTbl)
    ON_NOTIFY(LVN_ITEMCHANGED, IDC_LIST_ARAMS_STATES, OnLvnItemchangedListAramsStates)
END_MESSAGE_MAP()

BOOL ARAMSStateDlg::OnInitDialog()
{
    CDialog::OnInitDialog();
    initControls();
    fillTables();
    OnCbnSelchangeComboSubstTables();
    OnCbnSelchangeComboSymptTables();

    OnButtonUnselect();

    return TRUE;  // return TRUE unless you set the focus to a control
    // EXCEPTION: OCX Property Pages should return FALSE
}

void ARAMSStateDlg::initControls()
{
    DWORD dwExStyle = m_lstARAMSStates.GetExtendedStyle();
    m_lstARAMSStates.SetExtendedStyle(dwExStyle | 
        LVS_EX_FULLROWSELECT);

    dwExStyle = m_lstARAMSSymp.GetExtendedStyle();
    m_lstARAMSSymp.SetExtendedStyle(dwExStyle | 
        LVS_EX_FULLROWSELECT);

    /*
    // Use the 3D button face color for the background.
    COLORREF crBkColor = ::GetSysColor(COLOR_3DFACE);

    m_lstARAMSStates.SetBkColor(crBkColor);
    m_lstARAMSStates.SetTextBkColor(crBkColor);

    m_lstARAMSSymp.SetBkColor(crBkColor);
    m_lstARAMSSymp.SetTextBkColor(crBkColor);
    */

    CRect rect;
    int nColInterval = 0;

    m_lstARAMSStates.GetClientRect(&rect);
    nColInterval = rect.Width()/16;

    m_lstARAMSStates.InsertColumn(0, _T("Code"), LVCFMT_LEFT, nColInterval * 2);
    m_lstARAMSStates.InsertColumn(1, _T("Text"), LVCFMT_LEFT, rect.Width() - 
        (nColInterval * 2) - 20);

    m_lstARAMSSymp.GetClientRect(&rect);
    nColInterval = rect.Width()/16;

    m_lstARAMSSymp.InsertColumn(0, _T("ID"), LVCFMT_LEFT, nColInterval * 2);
    m_lstARAMSSymp.InsertColumn(1, _T("Indicator"), LVCFMT_LEFT, nColInterval * 3);
    m_lstARAMSSymp.InsertColumn(2, _T("Text"), LVCFMT_LEFT, rect.Width() - 
        (nColInterval * 5) - 20);
}

void ARAMSStateDlg::fillTables()
{
    m_cboSubstTbl.ResetContent();
    m_cboSymptTbl.ResetContent();

    TableMgr* pTblMgr = m_pDrv->getTableMgr();
    
    std::list<Table*> lstTbl;
    pTblMgr->getAllTables(lstTbl);
   
    std::list<Table*>::iterator iter;
    for(iter = lstTbl.begin(); iter != lstTbl.end(); ++iter)
    {
        Table* pTbl = (*iter);
        if (strcmp(pTbl->getTableType(), TABLE_ARAMS_CODE) == 0)
        {
            m_cboSubstTbl.AddString(pTbl->getTableId());
        }
        else if(strcmp(pTbl->getTableType(), TABLE_ARAMS_SYMPTOM) == 0)
        {
            m_cboSymptTbl.AddString(pTbl->getTableId());
        }
        else
        {
            //other table types are not supported
        }
    }

    if(m_cboSubstTbl.SetCurSel(m_iCurSubstateTblSel) == CB_ERR)
    {
        m_cboSubstTbl.SetCurSel(m_cboSubstTbl.GetCount() - 1);
    }
    
    if(m_cboSymptTbl.SetCurSel(m_iCurSymptomTblSel) == CB_ERR)
    {
        m_cboSymptTbl.SetCurSel(m_cboSymptTbl.GetCount() - 1);
    }
}

void ARAMSStateDlg::fillSubstates(const char* pszTblID)
{
    assert(pszTblID != NULL);

    m_lstARAMSStates.DeleteAllItems();

    TableMgr* pTblMgr = m_pDrv->getTableMgr();

    std::list<Table*> lstTbl;
    pTblMgr->getAllTables(lstTbl);

    Table* pTable = NULL;
    std::list<Table*>::iterator iter;
    for(iter = lstTbl.begin(); iter != lstTbl.end(); ++iter)
    {
        //try to find a table with given TableID
         pTable = (*iter);
         if((strcmp(pTable->getTableType(), TABLE_ARAMS_CODE) == 0) &&
            (strcmp(pTable->getTableId(), pszTblID) == 0))
         {
             break;
         }
    }

    if(!pTable)
    {
        //should not continue if table with given id is not found
        return;
    }

    try
    {

        char szCode[CODE_F + 1];
        char szText[TEXT_F + 1];

        LVITEM lvi;
        int iRow = 0;

        const std::list<CDataItem>& lstRows = pTable->getRows();
        std::list<CDataItem>::const_iterator iter;
        for(iter = lstRows.begin(); iter != lstRows.end(); ++iter)
        {
            //each CDataItem contains a full row definition:
            //for substate tables this list contains two elements
            //"Code" and "Text"
            const CDataItem& diRow = (*iter);
            SECS_COUNT nCount = diRow.GetFirstValue(SEMI_L, NULL);
            
            nCount = diRow.GetNextValue(SEMI_A, szCode);
            szCode[nCount] = '\0';

            nCount = diRow.GetNextValue(SEMI_A, szText);
            szText[nCount] = '\0';

            // Insert the "Code" item
            lvi.mask =  LVIF_TEXT;
            lvi.iItem = iRow++;
            lvi.iSubItem = 0;
            lvi.pszText = szCode;
            m_lstARAMSStates.InsertItem(&lvi);

            // Set subitem "Text"
            lvi.iSubItem = 1;
            lvi.pszText = szText;
            m_lstARAMSStates.SetItem(&lvi);
        }

        CWnd* pWnd  = GetDlgItem(IDC_STATIC_SUBST_RO);
        if(pTable->isReadOnly())
        {
            pWnd->SetWindowText("Content (read-only):");
        }
        else
        {
            pWnd->SetWindowText("Content:");
        }
    }
    catch(SECSError::SECS_error&)
    {
        std::string sErrDesc;
        format(sErrDesc, "Unable to fill table substate codes"
            " and texts: wrong table content!");
        AfxMessageBox(sErrDesc.c_str(), MB_ICONERROR);
    }

}

void ARAMSStateDlg::fillSymptoms(const char* pszTblID)
{
    assert(pszTblID != NULL);

    m_lstARAMSSymp.DeleteAllItems();

    TableMgr* pTblMgr = m_pDrv->getTableMgr();

    std::list<Table*> lstTbl;
    pTblMgr->getAllTables(lstTbl);

    Table* pTable = NULL;
    std::list<Table*>::iterator iter;
    for(iter = lstTbl.begin(); iter != lstTbl.end(); ++iter)
    {
        //try to find a table with given TableID
        pTable = (*iter);
        if((strcmp(pTable->getTableType(), TABLE_ARAMS_SYMPTOM) == 0) &&
            (strcmp(pTable->getTableId(), pszTblID) == 0))
        {
            break;
        }
    }

    if(!pTable)
    {
        //should not continue if table with given id is not found
        return;
    }

    try
    {
        char szID[16];
        char szIndicator[CODE_F + 1];
        char szText[TEXT_F + 1];

        LVITEM lvi;
        int iRow = 0;

        const std::list<CDataItem>& lstRows = pTable->getRows();
        std::list<CDataItem>::const_iterator iter;
        for(iter = lstRows.begin(); iter != lstRows.end(); ++iter)
        {
            //each CDataItem contains a full row definition:
            //for symptom tables this list contains 3 elements
            //"ID", "Indicator" and "Text"
            const CDataItem& diRow = (*iter);
            SECS_COUNT nCount = diRow.GetFirstValue(SEMI_L, NULL);

            SECS_U4 nID = 0;
            diRow.GetNextValue(SEMI_U4, &nID);
            sprintf(szID, "%u", nID);
            
            nCount = diRow.GetNextValue(SEMI_A, szIndicator);
            szIndicator[nCount] = '\0';

            nCount = diRow.GetNextValue(SEMI_A, szText);
            szText[nCount] = '\0';

            // Insert the "Id" item
            lvi.mask =  LVIF_TEXT;
            lvi.iItem = iRow++;
            lvi.iSubItem = 0;
            lvi.pszText = szID;
            m_lstARAMSSymp.InsertItem(&lvi);

            // Set subitem "Indicator"
            lvi.iSubItem = 1;
            lvi.pszText = szIndicator;
            m_lstARAMSSymp.SetItem(&lvi);

            // Set subitem "Text"
            lvi.iSubItem = 2;
            lvi.pszText = szText;
            m_lstARAMSSymp.SetItem(&lvi);
        }

        CWnd* pWnd  = GetDlgItem(IDC_STATIC_SYMP_RO);
        if(pTable->isReadOnly())
        {
            pWnd->SetWindowText("Content (read-only):");
        }
        else
        {
            pWnd->SetWindowText("Content:");
        }
    }
    catch(SECSError::SECS_error&)
    {
        std::string sErrDesc;
        format(sErrDesc, "Unable to fill table symptoms"
            " and texts: wrong table content!");
        AfxMessageBox(sErrDesc.c_str(), MB_ICONERROR);
    }

}

void ARAMSStateDlg::OnButtonAddAramsState()
{
    try
    {
        CString sTableID;
        getCurSubstateTable(sTableID);

        Table* pTbl = m_pDrv->getTableMgr()->getTable(TABLE_ARAMS_CODE,
            sTableID);

        if(pTbl->isReadOnly())
        {
            AfxMessageBox("Unable to add a row to the read-only table!", 
                MB_ICONERROR);
            return;
        }
        
        ARAMSSubstRDDlg dlg;
        if(dlg.DoModal() == IDOK)
        {
            const CString& sCode = dlg.getCode();
            const CString& sText = dlg.getText();
            
            CDataItem diRow;
            ARAMSCtrl::packARAMSTableCodeRowDI(diRow, sCode, sText);

            if(isSubstExist(pTbl, sCode))
            {
                AfxMessageBox("Unable to add a row,"
                    " the table already contains a row with given code!", 
                    MB_ICONERROR);

                return;
            }

            pTbl->addRow(diRow);
            m_pDrv->getTableMgr()->updateTable(pTbl);

            int nCount = m_lstARAMSStates.GetItemCount();
            LVITEM lvi;

            // Insert the "Code" item
            lvi.mask =  LVIF_TEXT;
            lvi.iItem = nCount;
            lvi.iSubItem = 0;
            lvi.pszText = (char*)((LPCTSTR)sCode);

            m_lstARAMSStates.InsertItem(&lvi);

            // Set sub-item "Text"
            lvi.iSubItem = 1;
            lvi.pszText = (char*)((LPCTSTR)sText);
            m_lstARAMSStates.SetItem(&lvi);
        }
    }
    catch(CGEMErr& GErr)
    {
        AfxMessageBox(GErr.what(), MB_ICONERROR);
    }
}

void ARAMSStateDlg::OnButtonEditAramsState()
{
    int nSelected = m_lstARAMSStates.GetSelectionMark();
    if(nSelected == -1)
    {
        AfxMessageBox("Please select the ARAMS substate you want to edit.");
        return;
    }

    try
    {
        CString sTableID;
        getCurSubstateTable(sTableID);

        Table* pTbl = m_pDrv->getTableMgr()->getTable(TABLE_ARAMS_CODE,
            sTableID);

        if(pTbl->isReadOnly())
        {
            AfxMessageBox("Unable to edit a row in the read-only table!", 
                MB_ICONERROR);
            return;
        }
        
        CString sCodeBefore = m_lstARAMSStates.GetItemText(nSelected, 0);
        CString sTextBefore = m_lstARAMSStates.GetItemText(nSelected, 1);

        CDataItem diOldRow;
        ARAMSCtrl::packARAMSTableCodeRowDI(diOldRow, 
            sCodeBefore, sTextBefore);

        ARAMSSubstRDDlg dlg(sCodeBefore, sTextBefore);
        if(dlg.DoModal() == IDOK)
        {
            CString sCodeAfter =  dlg.getCode();
            CString sTextAfter =  dlg.getText();
            
            CDataItem diNewRow;
            ARAMSCtrl::packARAMSTableCodeRowDI(diNewRow, 
                sCodeAfter, sTextAfter);

            if(sCodeAfter != sCodeBefore &&
               isSubstExist(pTbl, sCodeAfter))
            {
                AfxMessageBox("Unable to edit the row!\n\r"
                    "The table already contains a row with the given 'Code'!", 
                    MB_ICONERROR);

                return;
            }

            pTbl->editRow(diOldRow, diNewRow);
            m_pDrv->getTableMgr()->updateTable(pTbl);

            LVITEM lvi;

            // Insert the "Code" item
            lvi.mask =  LVIF_TEXT;
            lvi.iItem = nSelected;
            lvi.iSubItem = 0;
            lvi.pszText = (char*)((LPCTSTR)sCodeAfter);

            m_lstARAMSStates.SetItem(&lvi);

            // Set sub-item "Text"
            lvi.iSubItem = 1;
            lvi.pszText = (char*)((LPCTSTR)sTextAfter);
            m_lstARAMSStates.SetItem(&lvi);
        }
    }
    catch(CGEMErr& GErr)
    {
        AfxMessageBox(GErr.what(), MB_ICONERROR);
    }
}

void ARAMSStateDlg::OnButtonDeleteAramsState()
{
    int nSelected = m_lstARAMSStates.GetSelectionMark();
    if(nSelected == -1)
    {
        AfxMessageBox("Please select the ARAMS substate you want to delete.");
        return;
    }

    try
    {
        CString sTableID;
        getCurSubstateTable(sTableID);

        Table* pTbl = m_pDrv->getTableMgr()->getTable(TABLE_ARAMS_CODE,
            sTableID);

        if(pTbl->isReadOnly())
        {
            AfxMessageBox("Unable to delete a row from the read-only table!", 
                MB_ICONERROR);
            return;
        }

        CString sCode = m_lstARAMSStates.GetItemText(nSelected, 0);
        CString sText = m_lstARAMSStates.GetItemText(nSelected, 1);

        CString sMsg;
        sMsg.Format("Are you sure you want to delete the '%s - %s' substate?",
            sCode, sText); 

        if (AfxMessageBox(sMsg, MB_YESNO|MB_ICONQUESTION|MB_DEFBUTTON2) == IDYES) 
        {
            CDataItem diOldRow;
            ARAMSCtrl::packARAMSTableCodeRowDI(diOldRow, sCode, sText);

            pTbl->deleteRow(diOldRow);
            m_pDrv->getTableMgr()->updateTable(pTbl);

            m_lstARAMSStates.DeleteItem(nSelected);
        }
    }
    catch(CGEMErr& GErr)
    {
        AfxMessageBox(GErr.what(), MB_ICONERROR);
    }
}

void ARAMSStateDlg::OnButtonAddSymptom()
{
    try
    {
        CString sTableID;
        getCurSymptomTable(sTableID);

        Table* pTbl = m_pDrv->getTableMgr()->getTable(TABLE_ARAMS_SYMPTOM,
            sTableID);

        if(pTbl->isReadOnly())
        {
            AfxMessageBox("Unable to add a row to the read-only table!", 
                MB_ICONERROR);
            return;
        }

        ARAMSSympRDDlg dlg;
        if(dlg.DoModal() == IDOK)
        {
            UINT uiID = dlg.getID();
            const CString& sIndicator = dlg.getIndicator();
            const CString& sText = dlg.getText();

            CDataItem diRow;
            ARAMSCtrl::packARAMSTableSympRowDI(diRow, uiID, sIndicator, sText);

            if(isSymptExist(pTbl, uiID))
            {
                AfxMessageBox("Unable to add a row,"
                    " the table already contains a row with given id!", 
                    MB_ICONERROR);

                return;
            }

            pTbl->addRow(diRow);
            m_pDrv->getTableMgr()->updateTable(pTbl);

            int nCount = m_lstARAMSSymp.GetItemCount();
            LVITEM lvi;

            char szID[16];
            sprintf(szID, "%u", uiID);

            // Insert the "ID" item
            lvi.mask =  LVIF_TEXT;
            lvi.iItem = nCount;
            lvi.iSubItem = 0;
            lvi.pszText = szID;

            m_lstARAMSSymp.InsertItem(&lvi);

            // Set sub-item "Indicator"
            lvi.iSubItem = 1;
            lvi.pszText = (char*)((LPCTSTR)sIndicator);
            m_lstARAMSSymp.SetItem(&lvi);

            // Set sub-item "Text"
            lvi.iSubItem = 2;
            lvi.pszText = (char*)((LPCTSTR)sText);
            m_lstARAMSSymp.SetItem(&lvi);
        }
    }
    catch(CGEMErr& GErr)
    {
        AfxMessageBox(GErr.what(), MB_ICONERROR);
    }
}

void ARAMSStateDlg::OnButtonEditSymptom()
{
    int nSelected = m_lstARAMSSymp.GetSelectionMark();
    if(nSelected == -1)
    {
        AfxMessageBox("Please select the ARAMS symptom you want to edit.");
        return;
    }

    try
    {
        CString sTableID;
        getCurSymptomTable(sTableID);

        Table* pTbl = m_pDrv->getTableMgr()->getTable(TABLE_ARAMS_SYMPTOM,
            sTableID);

        if(pTbl->isReadOnly())
        {
            AfxMessageBox("Unable to edit a row in the read-only table!", 
                MB_ICONERROR);
            return;
        }

        CString sIDBefore = m_lstARAMSSymp.GetItemText(nSelected, 0);
        CString sIndicatorBefore = m_lstARAMSSymp.GetItemText(nSelected, 1);
        CString sTextBefore = m_lstARAMSSymp.GetItemText(nSelected, 2);

        char* pszStop = NULL;
        UINT uiIDBefore = strtoul(sIDBefore, &pszStop, 10);

        CDataItem diOldRow;
        ARAMSCtrl::packARAMSTableSympRowDI(diOldRow, 
            uiIDBefore, sIndicatorBefore, sTextBefore);

        ARAMSSympRDDlg dlg(uiIDBefore, sTextBefore, sIndicatorBefore);
        if(dlg.DoModal() == IDOK )
        {
            UINT uiIDAfter = dlg.getID();
            CString sIndicatorAfter =  dlg.getIndicator();
            CString sTextAfter =  dlg.getText();
            
            CDataItem diNewRow;
            ARAMSCtrl::packARAMSTableSympRowDI(diNewRow, 
                uiIDAfter, sIndicatorAfter, sTextAfter);
            
            if(uiIDAfter != uiIDBefore &&
                isSymptExist(pTbl, uiIDAfter))
            {
                AfxMessageBox("Unable to edit the row!\n\r"
                    "The table already contains a row with the given 'ID'!", 
                    MB_ICONERROR);

                return;
            }

            pTbl->editRow(diOldRow, diNewRow);
            m_pDrv->getTableMgr()->updateTable(pTbl);

            LVITEM lvi;

            char szID[16];
            sprintf(szID, "%u", uiIDAfter);

            // Insert the "ID" item
            lvi.mask =  LVIF_TEXT;
            lvi.iItem = nSelected;
            lvi.iSubItem = 0;
            lvi.pszText = (char*)szID;
            m_lstARAMSSymp.SetItem(&lvi);

            // Set sub-item "Indicator"
            lvi.iSubItem = 1;
            lvi.pszText = (char*)((LPCTSTR)sIndicatorAfter);
            m_lstARAMSSymp.SetItem(&lvi);

            // Set sub-item "Text"
            lvi.iSubItem = 2;
            lvi.pszText = (char*)((LPCTSTR)sTextAfter);
            m_lstARAMSSymp.SetItem(&lvi);
        }
    }
    catch(CGEMErr& GErr)
    {
        AfxMessageBox(GErr.what(), MB_ICONERROR);
    }
}

void ARAMSStateDlg::OnButtonDeleteSymptom()
{
    int nSelected = m_lstARAMSSymp.GetSelectionMark();
    if(nSelected == -1)
    {
        AfxMessageBox("Please select the ARAMS symptom you want to delete.");
        return;
    }
    try
    {
        CString sTableID;
        getCurSymptomTable(sTableID);

        Table* pTbl = m_pDrv->getTableMgr()->getTable(TABLE_ARAMS_SYMPTOM,
            sTableID);

        if(pTbl->isReadOnly())
        {
            AfxMessageBox("Unable to delete a row from the read-only table!", 
                MB_ICONERROR);
            return;
        }

        CString sID = m_lstARAMSSymp.GetItemText(nSelected, 0);
        CString sIndicator = m_lstARAMSSymp.GetItemText(nSelected, 1);
        CString sText = m_lstARAMSSymp.GetItemText(nSelected, 2);

        char* pszStop = NULL;
        UINT uiID = strtoul(sID, &pszStop, 10);

        CString sMsg;
        sMsg.Format("Are you sure you want to delete the '%s - %s - %s' symptom?",
            sID, sIndicator, sText); 

        if (AfxMessageBox(sMsg, MB_YESNO|MB_ICONQUESTION|MB_DEFBUTTON2) == IDYES) 
        {
            CDataItem diOldRow;
            ARAMSCtrl::packARAMSTableSympRowDI(diOldRow, uiID, sIndicator, sText);

            pTbl->deleteRow(diOldRow);
            m_pDrv->getTableMgr()->updateTable(pTbl);
            
            m_lstARAMSSymp.DeleteItem(nSelected);
        }
    }
    catch(CGEMErr& GErr)
    {
        AfxMessageBox(GErr.what(), MB_ICONERROR);
    }
}

void ARAMSStateDlg::OnBnClickedOk()
{
    UpdateData(TRUE);

    int nSelected = m_lstARAMSStates.GetSelectionMark();
    if(nSelected == -1)
    {
        AfxMessageBox("Please select ARAMS substate.");
        return;
    }
    m_sSelectedARAMSCode = m_lstARAMSStates.GetItemText(nSelected, 0);
    
    nSelected = m_lstARAMSSymp.GetSelectionMark();
    if(nSelected != -1)
    {
        char* pszStop = NULL;
        CString sID = m_lstARAMSSymp.GetItemText(nSelected, 0);
        m_uiSelectedSymptomID = strtoul(sID, &pszStop, 10);
        m_sSelectedSymptomText = m_lstARAMSSymp.GetItemText(nSelected, 2);
    }
    else
    {
        m_uiSelectedSymptomID = 0;
        m_sSelectedSymptomText.Empty();
    }
    
    if(m_wndComment.IsWindowEnabled())
    {
        m_sSelectedComment = m_sComment;
    }
    else
    {
        m_sSelectedComment.Empty();
    }
    
    OnOK();
}

void ARAMSStateDlg::OnBnClickedCancel()
{
    OnCancel();
}


void ARAMSStateDlg::OnButtonUnselect()
{
    HWND hwnd;
    int nSel;

    GetDlgItem(IDC_LIST_ARAMS_STATES, &hwnd);
    ListView_SetSelectionMark(hwnd, -1);

    GetDlgItem(IDC_LIST_SYMPTOM, &hwnd);
    ListView_SetSelectionMark(hwnd, -1);
    
    nSel = m_lstARAMSStates.GetNextItem(-1, LVNI_SELECTED);
    if (nSel != -1)
    {
        m_lstARAMSStates.SetItemState(nSel, 0, LVIS_SELECTED);
    }

    nSel = m_lstARAMSSymp.GetNextItem(-1, LVNI_SELECTED);
    if (nSel != -1)
    {
        m_lstARAMSSymp.SetItemState(nSel, 0, LVIS_SELECTED);
    }
}

void ARAMSStateDlg::OnCbnSelchangeComboSubstTables()
{
    CString sTableID;
    getCurSubstateTable(sTableID);
    fillSubstates(sTableID);
}

void ARAMSStateDlg::OnCbnSelchangeComboSymptTables()
{
    CString sTableID;
    getCurSymptomTable(sTableID);
    fillSymptoms(sTableID);
}

void ARAMSStateDlg::OnButtonAddStateTbl()
{
    TableDlg dlg;
    dlg.m_sTblType = TABLE_ARAMS_CODE;
    if(dlg.DoModal() ==IDOK)
    {
        try
        {
            std::list<CDataItem> lstAttrs;
            std::list<std::string> lstCols;
            std::list<CDataItem> lstRows;
            m_pDrv->getTableMgr()->createTable(dlg.m_sTblType, dlg.m_sTblID, 
                lstAttrs, lstCols, lstRows, false);
            fillTables();
            setCurSubstateTable(dlg.m_sTblID);
        }
        catch(CGEMErr& GErr)
        {
            AfxMessageBox(GErr.what(), MB_ICONERROR);
        }
    }
}

void ARAMSStateDlg::OnButtonDeleteStateTbl()
{
    try
    {
        CString sTableID;
        getCurSubstateTable(sTableID);

        CString sMsg;
        sMsg.Format("Are you sure you want to delete the '%s:%s>' table?",
            TABLE_ARAMS_CODE, sTableID); 
        
        if(AfxMessageBox(sMsg, MB_YESNO|MB_ICONQUESTION|MB_DEFBUTTON2) == IDYES)
        {
            m_pDrv->getTableMgr()->remove(TABLE_ARAMS_CODE, sTableID);
            fillTables();
            OnCbnSelchangeComboSubstTables();
        }
    }
    catch (CGEMErr& GErr)
    {
        AfxMessageBox(GErr.what(), MB_ICONERROR);
    }
}

void ARAMSStateDlg::OnButtonAddSymtpTbl()
{
    TableDlg dlg;
    dlg.m_sTblType = TABLE_ARAMS_SYMPTOM;
    if(dlg.DoModal() ==IDOK)
    {
        try
        {
            std::list<CDataItem> lstAttrs;
            std::list<std::string> lstCols;
            std::list<CDataItem> lstRows;
            m_pDrv->getTableMgr()->createTable(dlg.m_sTblType, dlg.m_sTblID, 
                lstAttrs, lstCols, lstRows, false);
            fillTables();
            setCurSymptomTable(dlg.m_sTblID);
        }
        catch(CGEMErr& GErr)
        {
            AfxMessageBox(GErr.what(), MB_ICONERROR);
        }
    }
}

void ARAMSStateDlg::OnButtonDeleteSymtpTbl()
{
    try
    {
        CString sTableID;
        getCurSymptomTable(sTableID);

        CString sMsg;
        sMsg.Format("Are you sure you want to delete the '%s:%s>' table?",
            TABLE_ARAMS_SYMPTOM, sTableID);

        if(AfxMessageBox(sMsg, MB_YESNO|MB_ICONQUESTION|MB_DEFBUTTON2) == IDYES)
        {
            m_pDrv->getTableMgr()->remove(TABLE_ARAMS_SYMPTOM, sTableID);
            fillTables();
            OnCbnSelchangeComboSymptTables();
        }
    }
    catch (CGEMErr& GErr)
    {
        AfxMessageBox(GErr.what(), MB_ICONERROR);
    }
}

void ARAMSStateDlg::setCurSubstateTable(const char* pszTblID)
{
    assert(pszTblID != NULL);

    int iPos = m_cboSubstTbl.FindStringExact(0, pszTblID);
    if(iPos != LB_ERR)
    {
        m_cboSubstTbl.SetCurSel(iPos);
        OnCbnSelchangeComboSubstTables();
    }
}

void ARAMSStateDlg::getCurSubstateTable(CString& sTableID) const
{
    m_iCurSubstateTblSel = m_cboSubstTbl.GetCurSel();
    if(m_iCurSymptomTblSel != -1)
    {
        if(m_cboSubstTbl.GetCount() !=0)
        {
            m_cboSubstTbl.GetLBText(m_iCurSubstateTblSel, sTableID);    
        }
    }
}

void ARAMSStateDlg::setCurSymptomTable(const char* pszTblID)
{
    assert(pszTblID != NULL);

    int iPos = m_cboSymptTbl.FindStringExact(0, pszTblID);
    if(iPos != LB_ERR)
    {
        m_cboSymptTbl.SetCurSel(iPos);
        OnCbnSelchangeComboSymptTables();
    }
}

void ARAMSStateDlg::getCurSymptomTable(CString& sTableID) const
{
    m_iCurSymptomTblSel = m_cboSymptTbl.GetCurSel();
    if(m_iCurSymptomTblSel != -1)
    {
        if(m_cboSymptTbl.GetCount() !=0)
        {
            m_cboSymptTbl.GetLBText(m_iCurSymptomTblSel, sTableID);    
        }
    }
}

void ARAMSStateDlg::OnLvnItemchangedListAramsStates(NMHDR *pNMHDR, 
                                                    LRESULT *pResult)
{
    LPNMLISTVIEW pNMLV = reinterpret_cast<LPNMLISTVIEW>(pNMHDR);
    if(pNMLV->iItem != -1 && pNMLV->uNewState != 0)
    {
        CString sCode = m_lstARAMSStates.GetItemText(pNMLV->iItem, 0);
        CString sText = m_lstARAMSStates.GetItemText(pNMLV->iItem, 1);

        eARAMSState state = ARAMSCtrl::getARAMSBasicState(sCode);
    
        if(state == SCHEDULED_DOWNTIME || state == UNSCHEDULED_DOWNTIME)
        {
            m_wndComment.EnableWindow(TRUE);
        }
        else
        {
            m_wndComment.SetWindowText(NULL);
            m_wndComment.EnableWindow(FALSE);
        }
    }
    
    *pResult = 0;
}

bool ARAMSStateDlg::isSubstExist(Table* pTbl, const char* pszSubst) const
throw (CGEMErr)
{
    assert(pTbl != NULL);
    
    bool bRet = false;
    try
    {
        char szBuf[CODE_F + 1];

        const std::list<CDataItem>& lstRows = pTbl->getRows();
        std::list<CDataItem>::const_iterator iter;
        for(iter = lstRows.begin(); iter != lstRows.end(); ++iter)
        {
            const CDataItem& diRow = (*iter);
            diRow.GetFirstValue(SEMI_L);
            diRow.GetNextValue(SEMI_A, szBuf);
            szBuf[CODE_F] = '\0';
            
            diRow.SetBeginforGetValue();
            
            if(strcmp(szBuf, pszSubst) == 0)
            {
                bRet = true;
                break;
            }
        }
    }
    catch(SECSError::SECS_error)
    {
        throw CGEMErr("Wrong substate table row data!");
    }
    
    return bRet;
}

bool ARAMSStateDlg::isSymptExist(Table* pTbl, unsigned int uiSympt) const
{
    assert(pTbl != NULL);

    bool bRet = false;
    try
    {
        unsigned int uiVal;

        const std::list<CDataItem>& lstRows = pTbl->getRows();
        std::list<CDataItem>::const_iterator iter;
        for(iter = lstRows.begin(); iter != lstRows.end(); ++iter)
        {
            const CDataItem& diRow = (*iter);
            diRow.GetFirstValue(SEMI_L);
            diRow.GetNextValue(SEMI_U4, &uiVal);
            
            diRow.SetBeginforGetValue();

            if(uiVal == uiSympt)
            {
                bRet = true;
                break;
            }
        }
    }
    catch(SECSError::SECS_error)
    {
        throw CGEMErr("Wrong symptom table row data!");
    }

    return bRet;    
}