//-----------------------------------------------------------------------------
//
//  Workfile:       ARAMSStateDlg.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        2/5/2006 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    ARAMS substate and symptom selection dialog.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           2/5/2006
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#include "wxprec.h"
#include "ARAMSStateDlg.h"
#include "cgemGUIid.h"
#include "cgemGUIFrm.h"
#include "TableMgr.h"
#include "TableDlg.h"
#include "ARAMSSubstRD.h"
#include "ARAMSSympRD.h"

#include "CfgEquip.h"

#include <wx/listctrl.h>
#include <wx/choice.h>

using namespace cgem;
using namespace amcl::mt;

namespace
{

};

int ARAMSStateDlg::m_iCurSubstTblSel = 0;
int ARAMSStateDlg::m_iCurSympTblSel = 0;

IMPLEMENT_CLASS(ARAMSStateDlg, wxDialog)
BEGIN_EVENT_TABLE(ARAMSStateDlg, wxDialog)
    EVT_CHOICE(ID_CBO_SUBST_TBL, ARAMSStateDlg::onChoiceSubstTable)
    EVT_CHOICE(ID_CBO_SYMP_TBL, ARAMSStateDlg::onChoiceSympTable)
    
    EVT_BUTTON(ID_BUTTON_ADD_SUBST_TBL, ARAMSStateDlg::onButtonAddSubstTbl)
    EVT_BUTTON(ID_BUTTON_DEL_SUBST_TBL, ARAMSStateDlg::onButtonDelSubstTbl)
    
    EVT_BUTTON(ID_BUTTON_ADD_ARAMS_SUBST, ARAMSStateDlg::onButtonAddSubst)
    EVT_BUTTON(ID_BUTTON_EDIT_ARAMS_SUBST, ARAMSStateDlg::onButtonEditSubst)
    EVT_BUTTON(ID_BUTTON_DELETE_ARAMS_SUBST, ARAMSStateDlg::onButtonDelSubst)

    EVT_BUTTON(ID_BUTTON_ADD_SYMP_TBL, ARAMSStateDlg::onButtonAddSympTbl)
    EVT_BUTTON(ID_BUTTON_DEL_SYMP_TBL, ARAMSStateDlg::onButtonDelSympTbl)

    EVT_BUTTON(ID_BUTTON_ADD_ARAMS_SYMP, ARAMSStateDlg::onButtonAddSymp)
    EVT_BUTTON(ID_BUTTON_EDIT_ARAMS_SYMP, ARAMSStateDlg::onButtonEditSymp)
    EVT_BUTTON(ID_BUTTON_DELETE_ARAMS_SYMP, ARAMSStateDlg::onButtonDelSymp)
    
    EVT_BUTTON(ID_BUTTON_UNSELECT_ARAMS, ARAMSStateDlg::onButtonUnselect)
    EVT_BUTTON(wxID_OK, ARAMSStateDlg::onButtonSelect)

    EVT_LIST_ITEM_SELECTED(ID_LISTCTRL_SUBST_TBL_CONTENT,
        ARAMSStateDlg::onListSubstItemSelected)


END_EVENT_TABLE()

ARAMSStateDlg::ARAMSStateDlg(cgemGUIFrm* parent)
    : wxDialog(parent, wxID_ANY, wxString(_T("Select ARAMS Substate and Symptom")),
           wxDefaultPosition, wxDefaultSize, 
           wxDEFAULT_DIALOG_STYLE)
    , m_pParent(parent)
    , m_pDrv(parent->getGEM())
    
{
    InitView(this);
    initControls();
    fillTables();

    wxCommandEvent event;
    onChoiceSubstTable(event);
    onChoiceSympTable(event);

    wxListEvent eventLst;
    onListSubstItemSelected(eventLst);
}

ARAMSStateDlg::~ARAMSStateDlg(void)
{
}

void ARAMSStateDlg::onChoiceSubstTable(wxCommandEvent& event)
{
    wxString sTableID;
    getCurSubstTable(sTableID);
    fillSubstates(sTableID);
}

void ARAMSStateDlg::onChoiceSympTable(wxCommandEvent& event)
{
    wxString sTableID;
    getCurSympTable(sTableID);
    fillSymptoms(sTableID);
}

void ARAMSStateDlg::onButtonAddSubstTbl(wxCommandEvent& event)
{
    TableDlg dlg(m_pParent);
    dlg.Centre();
    dlg.m_sTblType = TABLE_ARAMS_CODE;
    if (dlg.ShowModal() == wxID_OK)
    {
        try
        {
            std::list<CDataItem> lstAttrs;
            std::list<std::string> lstCols;
            std::list<CDataItem> lstRows;
            m_pDrv->getTableMgr()->createTable(dlg.m_sTblType, dlg.m_sTblID, 
                lstAttrs, lstCols, lstRows, false);
            fillTables();
            setCurSubstTable(dlg.m_sTblID);
        }
        catch(CGEMErr& gErr)
        {
            m_pParent->logErrr(gErr.what());
        }
    }
}

void ARAMSStateDlg::onButtonDelSubstTbl(wxCommandEvent& event)
{
    try
    {
        wxString sTableID;
        getCurSubstTable(sTableID);

        wxString sMsg = wxString::Format("Are you sure you want to delete"
            " the '%s:%s>' table?", TABLE_ARAMS_CODE, sTableID.c_str()); 
        if (wxMessageBox(sMsg, g_szAPPNAME, 
            wxYES_NO|wxICON_QUESTION|wxNO_DEFAULT) == wxYES) 
        {
            m_pDrv->getTableMgr()->remove(TABLE_ARAMS_CODE, sTableID);
            fillTables();

            wxCommandEvent event;
            onChoiceSubstTable(event);
        }
    }
    catch (CGEMErr& gErr)
    {
        m_pParent->logErrr(gErr.what());
    }
}

void ARAMSStateDlg::onButtonAddSubst(wxCommandEvent& event)
{
    try
    {
        wxString sTableID;
        getCurSubstTable(sTableID);

        Table* pTbl = m_pDrv->getTableMgr()->getTable(TABLE_ARAMS_CODE,
            sTableID);

        if(pTbl->isReadOnly())
        {
            wxMessageBox("Unable to add a row to the read-only table!", 
                g_szAPPNAME, wxICON_ERROR);
            return;
        }

        ARAMSSubstRD dlg(m_pParent, true);
        dlg.Centre();
        if(dlg.ShowModal() == wxID_OK)
        {
            const wxString& sCode = dlg.m_sCode;
            const wxString& sText = dlg.m_sText;

            CDataItem diRow;
            ARAMSCtrl::packARAMSTableCodeRowDI(diRow, 
                sCode.c_str(), sText.c_str());

            if(isSubstExist(pTbl, sCode))
            {
                wxMessageBox("Unable to add a row,"
                    " the table already contains a row with given code!", 
                    g_szAPPNAME, wxICON_ERROR);

                return;
            }

            pTbl->addRow(diRow);
            m_pDrv->getTableMgr()->updateTable(pTbl);

            int nCount = m_lstSubst->GetItemCount();
            m_lstSubst->InsertItem(nCount, sCode, 0);
            m_lstSubst->SetItem(nCount, 1, sText);
        }
    }
    catch(CGEMErr& gErr)
    {
        m_pParent->logErrr(gErr.what());
    }
}

void ARAMSStateDlg::onButtonEditSubst(wxCommandEvent& event)
{
    //Determine the selected item
    int nSelected = -1;
    nSelected = m_lstSubst->GetNextItem(nSelected, wxLIST_NEXT_ALL,
        wxLIST_STATE_SELECTED);

    if(nSelected == -1)
    {
        wxMessageBox("Please select the ARAMS substate you want to edit.",
            g_szAPPNAME);
        return;
    }

    try
    {
        wxString sTableID;
        getCurSubstTable(sTableID);

        Table* pTbl = m_pDrv->getTableMgr()->getTable(TABLE_ARAMS_CODE,
            sTableID);

        if(pTbl->isReadOnly())
        {
            wxMessageBox("Unable to edit a row in the read-only table!", 
                g_szAPPNAME, wxICON_ERROR);
            return;
        }

        wxListItem item; 
        item.SetMask(wxLIST_MASK_TEXT);
        item.SetId(nSelected);
        
        //Reading the first column
        item.SetColumn(0); 
        m_lstSubst->GetItem(item); 
        wxString sCodeBefore  = item.GetText();

        //Reading the second column
        item.SetColumn(1); 
        m_lstSubst->GetItem(item); 
        wxString sTextBefore = item.GetText();

        CDataItem diOldRow;
        ARAMSCtrl::packARAMSTableCodeRowDI(diOldRow, 
            sCodeBefore, sTextBefore);

        ARAMSSubstRD dlg(m_pParent, false);
        dlg.m_sCode = sCodeBefore;
        dlg.m_sText = sTextBefore;
        dlg.Centre();

        if(dlg.ShowModal() == wxID_OK)
        {
            const wxString& sCodeAfter =  dlg.m_sCode;
            const wxString& sTextAfter =  dlg.m_sText;

            CDataItem diNewRow;
            ARAMSCtrl::packARAMSTableCodeRowDI(diNewRow, 
                sCodeAfter.c_str(), sTextAfter.c_str());

            if(sCodeAfter != sCodeBefore &&
                isSubstExist(pTbl, sCodeAfter.c_str()))
            {
                wxMessageBox("Unable to edit the row!\n\r"
                    "The table already contains a row with the given 'Code'!", 
                    g_szAPPNAME, wxICON_ERROR);

                return;
            }

            pTbl->editRow(diOldRow, diNewRow);
            m_pDrv->getTableMgr()->updateTable(pTbl);

            m_lstSubst->SetItem(nSelected, 0, sCodeAfter);
            m_lstSubst->SetItem(nSelected, 1, sTextAfter);
        }
    }
    catch(CGEMErr& gErr)
    {
        m_pParent->logErrr(gErr.what());
    }
}

void ARAMSStateDlg::onButtonDelSubst(wxCommandEvent& event)
{
    //Determine the selected item
    int nSelected = -1;
    nSelected = m_lstSubst->GetNextItem(nSelected, wxLIST_NEXT_ALL,
        wxLIST_STATE_SELECTED);

    if(nSelected == -1)
    {
        wxMessageBox("Please select the ARAMS substate you want to delete.",
            g_szAPPNAME);
        return;
    }

    try
    {
        wxString sTableID;
        getCurSubstTable(sTableID);

        Table* pTbl = m_pDrv->getTableMgr()->getTable(TABLE_ARAMS_CODE,
            sTableID);

        if(pTbl->isReadOnly())
        {
            wxMessageBox("Unable to delete a row in the read-only table!", 
                g_szAPPNAME, wxICON_ERROR);
            return;
        }
        wxListItem item; 
        item.SetMask(wxLIST_MASK_TEXT);
        item.SetId(nSelected);

        //Reading the first column
        item.SetColumn(0); 
        m_lstSubst->GetItem(item); 
        wxString sCode  = item.GetText();

        //Reading the second column
        item.SetColumn(1); 
        m_lstSubst->GetItem(item); 
        wxString sText = item.GetText();

        wxString sMsg = wxString::Format("Are you sure you want"
            " to delete the '%s - %s' substate?", 
            sCode.c_str(), sText.c_str()); 
        if (wxMessageBox(sMsg, g_szAPPNAME, 
            wxYES_NO|wxICON_QUESTION|wxNO_DEFAULT) == wxYES) 
        {
            CDataItem diOldRow;
            ARAMSCtrl::packARAMSTableCodeRowDI(diOldRow, sCode, sText);

            pTbl->deleteRow(diOldRow);
            m_pDrv->getTableMgr()->updateTable(pTbl);

            m_lstSubst->DeleteItem(nSelected);
        }
    }
    catch(CGEMErr& gErr)
    {
        m_pParent->logErrr(gErr.what());
    }
}

void ARAMSStateDlg::onButtonAddSympTbl(wxCommandEvent& event)
{
    TableDlg dlg(m_pParent);
    dlg.Centre();
    dlg.m_sTblType = TABLE_ARAMS_SYMPTOM;
    if (dlg.ShowModal() == wxID_OK)
    {
        try
        {
            std::list<CDataItem> lstAttrs;
            std::list<std::string> lstCols;
            std::list<CDataItem> lstRows;
            m_pDrv->getTableMgr()->createTable(dlg.m_sTblType, dlg.m_sTblID, 
                lstAttrs, lstCols, lstRows, false);
            fillTables();
            setCurSympTable(dlg.m_sTblID);
        }
        catch(CGEMErr& gErr)
        {
            m_pParent->logErrr(gErr.what());
        }
    }
}

void ARAMSStateDlg::onButtonDelSympTbl(wxCommandEvent& event)
{
    try
    {
        wxString sTableID;
        getCurSympTable(sTableID);

        wxString sMsg = wxString::Format("Are you sure you want to delete"
            " the '%s:%s>' table?", TABLE_ARAMS_SYMPTOM, sTableID.c_str()); 
        if (wxMessageBox(sMsg, g_szAPPNAME, 
            wxYES_NO|wxICON_QUESTION|wxNO_DEFAULT) == wxYES) 
        {
            m_pDrv->getTableMgr()->remove(TABLE_ARAMS_SYMPTOM, sTableID);
            fillTables();

            wxCommandEvent event;
            onChoiceSympTable(event);
        }
    }
    catch (CGEMErr& gErr)
    {
        m_pParent->logErrr(gErr.what());
    }
}

void ARAMSStateDlg::onButtonAddSymp(wxCommandEvent& event)
{
    try
    {
        wxString sTableID;
        getCurSympTable(sTableID);

        Table* pTbl = m_pDrv->getTableMgr()->getTable(TABLE_ARAMS_SYMPTOM,
            sTableID);

        if(pTbl->isReadOnly())
        {
            wxMessageBox("Unable to add a row to the read-only table!", 
                g_szAPPNAME, wxICON_ERROR);
            return;
        }

        ARAMSSympRD dlg(m_pParent, true);
        dlg.Centre();
        if(dlg.ShowModal() == wxID_OK)
        {
            const wxString& sID = dlg.m_sID;
            const wxString& sIndicator = dlg.m_sIndicator;
            const wxString& sText = dlg.m_sText;

            char* pszStop = NULL;
            unsigned int uiID = strtoul(sID.c_str(), &pszStop, 10);

            CDataItem diRow;
            ARAMSCtrl::packARAMSTableSympRowDI(diRow, 
                uiID, sIndicator.c_str(), sText.c_str());

            if(isSymptExist(pTbl, uiID))
            {
                wxMessageBox("Unable to add a row,"
                    " the table already contains a row with given id!", 
                    g_szAPPNAME, wxICON_ERROR);

                return;
            }

            pTbl->addRow(diRow);
            m_pDrv->getTableMgr()->updateTable(pTbl);

            int nCount = m_lstSymp->GetItemCount();
            m_lstSymp->InsertItem(nCount, sID, 0);
            m_lstSymp->SetItem(nCount, 1, sIndicator);
            m_lstSymp->SetItem(nCount, 2, sText);
        }
    }
    catch(CGEMErr& gErr)
    {
        m_pParent->logErrr(gErr.what());
    }
}

void ARAMSStateDlg::onButtonEditSymp(wxCommandEvent& event)
{
    //Determine the selected item
    int nSelected = -1;
    nSelected = m_lstSymp->GetNextItem(nSelected, wxLIST_NEXT_ALL,
        wxLIST_STATE_SELECTED);

    if(nSelected == -1)
    {
        wxMessageBox("Please select the ARAMS symptom you want to edit.",
            g_szAPPNAME);
        return;
    }

    try
    {
        wxString sTableID;
        getCurSympTable(sTableID);

        Table* pTbl = m_pDrv->getTableMgr()->getTable(TABLE_ARAMS_SYMPTOM,
            sTableID);

        if(pTbl->isReadOnly())
        {
            wxMessageBox("Unable to edit a row in the read-only table!", 
                g_szAPPNAME, wxICON_ERROR);
            return;
        }

        wxListItem item; 
        item.SetMask(wxLIST_MASK_TEXT);
        item.SetId(nSelected);

        //Reading the first column
        item.SetColumn(0); 
        m_lstSymp->GetItem(item); 
        wxString sIDBefore  = item.GetText();

        //Reading the second column
        item.SetColumn(1); 
        m_lstSymp->GetItem(item); 
        wxString sIndicatorBefore = item.GetText();

        //Reading the third column
        item.SetColumn(2); 
        m_lstSymp->GetItem(item); 
        wxString sTextBefore = item.GetText();

        char* pszStop = NULL;
        unsigned int uiIDBefore = strtoul(sIDBefore.c_str(), &pszStop, 10);

        CDataItem diOldRow;
        ARAMSCtrl::packARAMSTableSympRowDI(diOldRow, 
            uiIDBefore, sIndicatorBefore.c_str(), sTextBefore.c_str());

        ARAMSSympRD dlg(m_pParent, false);
        dlg.m_sID = sIDBefore;
        dlg.m_sIndicator = sIndicatorBefore;
        dlg.m_sText = sTextBefore;
        dlg.Centre();

        if(dlg.ShowModal() == wxID_OK)
        {
            const wxString& sIDAfter = dlg.m_sID;
            const wxString& sIndicatorAfter = dlg.m_sIndicator;
            const wxString& sTextAfter = dlg.m_sText;

            unsigned int uiIDAfter = strtoul(sIDAfter.c_str(), &pszStop, 10);

            CDataItem diNewRow;
            ARAMSCtrl::packARAMSTableSympRowDI(diNewRow, 
                uiIDAfter, sIndicatorAfter.c_str(), sTextAfter.c_str());

            if(uiIDAfter != uiIDBefore &&
                isSymptExist(pTbl, uiIDAfter))
            {
                wxMessageBox("Unable to edit the row!\n\r"
                    "The table already contains a row with the given 'ID'!", 
                    g_szAPPNAME, wxICON_ERROR);

                return;
            }

            pTbl->editRow(diOldRow, diNewRow);
            m_pDrv->getTableMgr()->updateTable(pTbl);

            m_lstSymp->SetItem(nSelected, 0, sIDAfter);
            m_lstSymp->SetItem(nSelected, 1, sIndicatorAfter);
            m_lstSymp->SetItem(nSelected, 2, sTextAfter);
        }
    }
    catch(CGEMErr& gErr)
    {
        m_pParent->logErrr(gErr.what());
    }
}

void ARAMSStateDlg::onButtonDelSymp(wxCommandEvent& event)
{
    //Determine the selected item
    int nSelected = -1;
    nSelected = m_lstSymp->GetNextItem(nSelected, wxLIST_NEXT_ALL,
        wxLIST_STATE_SELECTED);

    if(nSelected == -1)
    {
        wxMessageBox("Please select the ARAMS symptom you want to delete.",
            g_szAPPNAME);
        return;
    }

    try
    {
        wxString sTableID;
        getCurSympTable(sTableID);

        Table* pTbl = m_pDrv->getTableMgr()->getTable(TABLE_ARAMS_SYMPTOM,
            sTableID);

        if(pTbl->isReadOnly())
        {
            wxMessageBox("Unable to delete a row in the read-only table!", 
                g_szAPPNAME, wxICON_ERROR);
            return;
        }
        wxListItem item; 
        item.SetMask(wxLIST_MASK_TEXT);
        item.SetId(nSelected);

        //Reading the first column
        item.SetColumn(0); 
        m_lstSymp->GetItem(item); 
        wxString sID  = item.GetText();

        //Reading the second column
        item.SetColumn(1); 
        m_lstSymp->GetItem(item); 
        wxString sIndicator = item.GetText();

        //Reading the third column
        item.SetColumn(2); 
        m_lstSymp->GetItem(item); 
        wxString sText = item.GetText();

        char* pszStop = NULL;
        unsigned int uiID = strtoul(sID, &pszStop, 10);

        wxString sMsg = wxString::Format("Are you sure you want to" 
            " delete the '%s - %s - %s' symptom?",
            sID.c_str(), sIndicator.c_str(), sText.c_str()); 
        if (wxMessageBox(sMsg, g_szAPPNAME, 
            wxYES_NO|wxICON_QUESTION|wxNO_DEFAULT) == wxYES) 
        {
            CDataItem diOldRow;
            ARAMSCtrl::packARAMSTableSympRowDI(diOldRow, uiID, 
                sIndicator.c_str(), sText.c_str());

            pTbl->deleteRow(diOldRow);
            m_pDrv->getTableMgr()->updateTable(pTbl);

            m_lstSymp->DeleteItem(nSelected);
        }
    }
    catch(CGEMErr& gErr)
    {
        m_pParent->logErrr(gErr.what());
    }
}

void ARAMSStateDlg::onButtonUnselect(wxCommandEvent& event)
{
    int nSelected = -1;

    nSelected = m_lstSubst->GetNextItem(-1, wxLIST_NEXT_ALL,
        wxLIST_STATE_SELECTED);
    if (nSelected != -1)
    {
        m_lstSubst->SetItemState(nSelected, 0, wxLIST_STATE_SELECTED);
    }

    nSelected = m_lstSymp->GetNextItem(-1, wxLIST_NEXT_ALL,
        wxLIST_STATE_SELECTED);
    if (nSelected != -1)
    {
        m_lstSymp->SetItemState(nSelected, 0, wxLIST_STATE_SELECTED);
    }
}

void ARAMSStateDlg::onButtonSelect(wxCommandEvent& event)
{
    if (Validate() && TransferDataFromWindow())
    {
        //Determine the selected item (Substate)
        int nSelected = -1;
        nSelected = m_lstSubst->GetNextItem(nSelected, wxLIST_NEXT_ALL,
            wxLIST_STATE_SELECTED);

        if(nSelected == -1)
        {
            wxMessageBox("Please select ARAMS substate.");
            return;
        }

        wxListItem item; 
        item.SetMask(wxLIST_MASK_TEXT);
        item.SetId(nSelected);

        //Reading the first column
        item.SetColumn(0); 
        m_lstSubst->GetItem(item); 
        m_sSelectedARAMSCode  = item.GetText();

        //Determine the selected item (Symptom)
        nSelected = -1;
        nSelected = m_lstSymp->GetNextItem(nSelected, wxLIST_NEXT_ALL,
            wxLIST_STATE_SELECTED);

        if(nSelected != -1)
        {
            item.SetMask(wxLIST_MASK_TEXT);
            item.SetId(nSelected);

            //Reading the first column
            item.SetColumn(0); 
            m_lstSymp->GetItem(item); 
            wxString sID  = item.GetText();
            
            char* pszStop = NULL;
            m_uiSelectedSymptomID = strtoul(sID.c_str(), &pszStop, 10);

            //Reading the third column
            item.SetColumn(2); 
            m_lstSymp->GetItem(item); 
            m_sSelectedSymptomText  = item.GetText();
        }
        else
        {
            m_uiSelectedSymptomID = 0;
            m_sSelectedSymptomText.Empty();
        }

        if(m_txtComment->IsEnabled())
        {
            m_sSelectedComment = m_txtComment->GetValue();
        }
        else
        {
            m_sSelectedComment.Empty();
        }

#if wxCHECK_VERSION(2,8,0)
        EndDialog(wxID_OK);
#else
        wxCommandEvent event;
        wxDialog::OnOK(event);
#endif
    }
}

void ARAMSStateDlg::onListSubstItemSelected(wxListEvent& event)
{
    wxListItem info;
    info.m_itemId = event.m_itemIndex;
    info.m_col = 0;
    info.m_mask = wxLIST_MASK_TEXT;
    if (m_lstSubst->GetItemCount() && m_lstSubst->GetItem(info))
    {
        wxString sCode = info.m_text;

        eARAMSState state = ARAMSCtrl::getARAMSBasicState(sCode.c_str());

        if(state == SCHEDULED_DOWNTIME || state == UNSCHEDULED_DOWNTIME)
        {
            m_txtComment->Enable(true);
            m_txtComment->SetBackgroundColour(m_lstSubst->GetBackgroundColour());
        }
        else
        {
            m_txtComment->SetValue("");
            m_txtComment->Enable(false);
            m_txtComment->SetBackgroundColour(GetBackgroundColour());
        }
    }
}

void ARAMSStateDlg::getCurSubstTable(wxString& sTableID) const
{
    m_iCurSubstTblSel = m_cboSubstTbl->GetSelection();
    if(m_iCurSubstTblSel != wxNOT_FOUND)
    {
        if(m_cboSubstTbl->GetCount() != 0)
        {
           sTableID = m_cboSubstTbl->GetString(m_iCurSubstTblSel);    
        }
    }
}

void ARAMSStateDlg::getCurSympTable(wxString& sTableID) const
{
    m_iCurSympTblSel = m_cboSympTbl->GetSelection();
    if(m_iCurSympTblSel != wxNOT_FOUND)
    {
        if(m_cboSympTbl->GetCount() != 0)
        {
            sTableID = m_cboSympTbl->GetString(m_iCurSympTblSel);    
        }
    }
}

void ARAMSStateDlg::setCurSubstTable(const wxString& sTableID)
{
    int iPos = m_cboSubstTbl->FindString(sTableID);
    if(iPos != wxNOT_FOUND)
    {
        m_cboSubstTbl->SetSelection(iPos);

        wxCommandEvent event;
        onChoiceSubstTable(event);
    }
}

void ARAMSStateDlg::setCurSympTable(const wxString& sTableID)
{
    int iPos = m_cboSympTbl->FindString(sTableID);
    if(iPos != wxNOT_FOUND)
    {
        m_cboSympTbl->SetSelection(iPos);

        wxCommandEvent event;
        onChoiceSympTable(event);
    }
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

bool ARAMSStateDlg::isSymptExist(Table* pTbl, unsigned int uiSymptID) const
throw (CGEMErr)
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

            if(uiVal == uiSymptID)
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

void ARAMSStateDlg::initControls()
{
    wxListItem itemCol;
    itemCol.m_mask = wxLIST_MASK_TEXT | wxLIST_MASK_WIDTH;
    itemCol.m_format = wxLIST_FORMAT_LEFT;
    itemCol.m_image = -1;

    //Substate table
    wxRect rect = m_lstSubst->GetClientRect();
    int nColInterval = rect.GetWidth()/16;

    itemCol.m_text = _T("Code");
    itemCol.m_width = nColInterval * 2;
    m_lstSubst->InsertColumn(0, itemCol);

    itemCol.m_text = _T("Value");
    itemCol.m_width = rect.GetWidth() - (nColInterval * 2) - 20;
    m_lstSubst->InsertColumn(1, itemCol);

    //Symptom table
    rect = m_lstSymp->GetClientRect();
    nColInterval = rect.GetWidth()/16;

    itemCol.m_text = _T("ID");
    itemCol.m_width = nColInterval * 2;
    m_lstSymp->InsertColumn(0, itemCol);

    itemCol.m_text = _T("Indicator");
    itemCol.m_width = nColInterval * 3;
    m_lstSymp->InsertColumn(1, itemCol);

    itemCol.m_text = _T("Text");
    itemCol.m_width = rect.GetWidth() -  (nColInterval * 5) - 20;
    m_lstSymp->InsertColumn(2, itemCol);
}

void ARAMSStateDlg::fillTables()
{
    m_cboSubstTbl->Clear();
    m_cboSympTbl->Clear();

    TableMgr* pTblMgr = m_pDrv->getTableMgr();

    std::list<Table*> lstTbl;
    pTblMgr->getAllTables(lstTbl);

    std::list<Table*>::iterator iter;
    for(iter = lstTbl.begin(); iter != lstTbl.end(); ++iter)
    {
        Table* pTbl = (*iter);
        if (strcmp(pTbl->getTableType(), TABLE_ARAMS_CODE) == 0)
        {
            m_cboSubstTbl->Append(pTbl->getTableId());
        }
        else if(strcmp(pTbl->getTableType(), TABLE_ARAMS_SYMPTOM) == 0)
        {
            m_cboSympTbl->Append(pTbl->getTableId());
        }
        else
        {
            //other table types are currently not supported
        }
    }

    m_cboSubstTbl->SetSelection(m_iCurSubstTblSel);
    if(m_cboSubstTbl->GetSelection() == wxNOT_FOUND)
    {
        m_cboSubstTbl->SetSelection(m_cboSubstTbl->GetCount() - 1);
    }

    m_cboSympTbl->SetSelection(m_iCurSympTblSel);
    if(m_cboSympTbl->GetSelection() == wxNOT_FOUND)
    {
        m_cboSympTbl->SetSelection(m_cboSympTbl->GetCount() - 1);
    }
}

void ARAMSStateDlg::fillSubstates(const wxString& sTableID)
{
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
            (strcmp(pTable->getTableId(), sTableID.c_str()) == 0))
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
        m_lstSubst->DeleteAllItems();

        char szCode[CODE_F + 1];
        char szText[TEXT_F + 1];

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

            m_lstSubst->InsertItem(iRow, szCode, 0);
            m_lstSubst->SetItem(iRow++, 1, szText);
        }

        if(pTable->isReadOnly())
        {
            m_lblSubstContent->SetLabel("Content (read-only):");
        }
        else
        {
            m_lblSubstContent->SetLabel("Content:");
        }
    }
    catch(SECSError::SECS_error& sErr)
    {
        m_pParent->logErrr(sErr.ExDescription());
    }
}

void ARAMSStateDlg::fillSymptoms(const wxString& sTableID)
{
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
            (strcmp(pTable->getTableId(), sTableID.c_str()) == 0))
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
        m_lstSymp->DeleteAllItems();

        char szID[16];
        char szIndicator[CODE_F + 1];
        char szText[TEXT_F + 1];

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

            m_lstSymp->InsertItem(iRow, szID, 0);
            m_lstSymp->SetItem(iRow, 1, szIndicator);
            m_lstSymp->SetItem(iRow++, 2, szText);
        }

        if(pTable->isReadOnly())
        {
            m_lblSympContent->SetLabel("Content (read-only):");
        }
        else
        {
            m_lblSympContent->SetLabel("Content:");
        }
    }
    catch(SECSError::SECS_error& sErr)
    {
        m_pParent->logErrr(sErr.ExDescription());
    }

}

wxSizer* ARAMSStateDlg::InitView(wxWindow* parent, bool bFit, bool bSetSizer)
{
    wxBoxSizer* item0 = new wxBoxSizer(wxVERTICAL);

    wxBoxSizer* item1 = new wxBoxSizer(wxVERTICAL);

    wxStaticBox* item3 = new wxStaticBox(parent, -1, 
        wxT("ARAMS Substate Tables"));

    wxStaticBoxSizer* item2 = new wxStaticBoxSizer(item3, wxVERTICAL);

    wxFlexGridSizer* item4 = new wxFlexGridSizer(4, 0, 0);
    item4->AddGrowableCol(1);

    wxStaticText* item5 = new wxStaticText(parent, ID_TEXT, 
        wxT("Current table:"), wxDefaultPosition, wxDefaultSize, 0);

    item4->Add(item5, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxString strs6[] = 
    {
        wxT("N/A")
    };
    
    m_cboSubstTbl = new wxChoice(parent, ID_CBO_SUBST_TBL, 
        wxDefaultPosition, wxSize(235,-1), 1, strs6, 0);

    m_cboSubstTbl->SetName(wxT("m_cboSubstTbl"));
    item4->Add(m_cboSubstTbl, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_btnAddSubstTbl = new wxButton(parent, ID_BUTTON_ADD_SUBST_TBL, 
        wxT("Add table"), wxDefaultPosition, wxDefaultSize, 0);

    m_btnAddSubstTbl->SetName(wxT("m_btnAddSubstTbl"));
    item4->Add(m_btnAddSubstTbl, 0, wxALIGN_CENTER|wxALL, 5);

    m_btnDelSubstTbl = new wxButton(parent, ID_BUTTON_DEL_SUBST_TBL, 
        wxT("Delete table"), wxDefaultPosition, wxDefaultSize, 0);

    m_btnDelSubstTbl->SetName(wxT("m_btnDelSubstTbl"));
    item4->Add(m_btnDelSubstTbl, 0, wxALIGN_CENTER|wxALL, 5);

    item2->Add(item4, 0, wxGROW|wxALIGN_CENTER_VERTICAL, 10);

    m_lblSubstContent = new wxStaticText(parent, ID_TEXT_SUBST_TBL, 
        wxT("Content:"), wxDefaultPosition, wxDefaultSize, 0);

    m_lblSubstContent->SetName(wxT("m_lblSubstContent"));
    item2->Add(m_lblSubstContent, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxLEFT, 5);

    wxFlexGridSizer* item10 = new wxFlexGridSizer(2, 0, 0);
    item10->AddGrowableCol(0);
    item10->AddGrowableRow(0);

    m_lstSubst = new wxListCtrl(parent, ID_LISTCTRL_SUBST_TBL_CONTENT, 
        wxDefaultPosition, wxSize(400,80), 
        wxLC_REPORT|wxLC_SINGLE_SEL|wxSUNKEN_BORDER);

    m_lstSubst->SetName(wxT("m_lstSubst"));
    item10->Add(m_lstSubst, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxBoxSizer* item12 = new wxBoxSizer(wxVERTICAL);

    m_btnAddSubst = new wxButton(parent, ID_BUTTON_ADD_ARAMS_SUBST, 
        wxT("Add row"), wxDefaultPosition, wxDefaultSize, 0);

    m_btnAddSubst->SetName(wxT("m_btnAddSubst"));
    item12->Add(m_btnAddSubst, 0, wxALIGN_CENTER|wxALL, 5);

    m_btnEditSubst = new wxButton(parent, ID_BUTTON_EDIT_ARAMS_SUBST, 
        wxT("Edit row"), wxDefaultPosition, wxDefaultSize, 0);

    m_btnEditSubst->SetName(wxT("m_btnEditSubst"));
    item12->Add(m_btnEditSubst, 0, wxALIGN_CENTER|wxLEFT|wxRIGHT|wxBOTTOM, 5);

    m_btnDeleteSubst = new wxButton(parent, ID_BUTTON_DELETE_ARAMS_SUBST, 
        wxT("Delete row"), wxDefaultPosition, wxDefaultSize, 0);

    m_btnDeleteSubst->SetName(wxT("m_btnDeleteSubst"));
    item12->Add(m_btnDeleteSubst, 0, wxALIGN_CENTER|wxLEFT|wxRIGHT|wxBOTTOM, 5);

    item10->Add(item12, 0, wxGROW|wxALIGN_CENTER_HORIZONTAL, 5);

    item2->Add(item10, 0, wxGROW|wxALIGN_CENTER_VERTICAL, 5);

    wxStaticText* item16 = new wxStaticText(parent, ID_TEXT, 
        wxT("Comment (enabled if SDT or UDT is selected):"), 
        wxDefaultPosition, wxDefaultSize, 0);

    item2->Add(item16, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, 5);

    m_txtComment = new wxTextCtrl(parent, ID_TEXTCTRL_ARAMS_COMMENT, 
        wxT(""), wxDefaultPosition, wxSize(80,-1), 0);

    m_txtComment->Enable(false);
    m_txtComment->SetName(wxT("m_txtComment"));
    item2->Add(m_txtComment, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    item1->Add(item2, 0, wxGROW|wxALL, 5);

    wxStaticBox* item19 = new wxStaticBox(parent, -1, 
        wxT("ARAMS Symptom Tables"));

    wxStaticBoxSizer* item18 = new wxStaticBoxSizer(item19, wxVERTICAL);

    wxFlexGridSizer* item20 = new wxFlexGridSizer(4, 0, 0);
    item20->AddGrowableCol(1);

    wxStaticText* item21 = new wxStaticText(parent, ID_TEXT, 
        wxT("Current table:"), wxDefaultPosition, wxDefaultSize, 0);

    item20->Add(item21, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxString strs22[] = 
    {
        wxT("N/A")
    };
    m_cboSympTbl = new wxChoice(parent, ID_CBO_SYMP_TBL, 
        wxDefaultPosition, wxSize(235,-1), 1, strs22, 0);

    m_cboSympTbl->SetName(wxT("m_cboSympTbl"));
    item20->Add(m_cboSympTbl, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_btnAddSympTbl = new wxButton(parent, ID_BUTTON_ADD_SYMP_TBL, 
        wxT("Add table"), wxDefaultPosition, wxDefaultSize, 0);

    m_btnAddSympTbl->SetName(wxT("m_btnAddSympTbl"));
    item20->Add(m_btnAddSympTbl, 0, wxALIGN_CENTER|wxALL, 5);

    m_btnDelSympTbl = new wxButton(parent, ID_BUTTON_DEL_SYMP_TBL, 
        wxT("Delete table"), wxDefaultPosition, wxDefaultSize, 0);

    m_btnDelSympTbl->SetName(wxT("m_btnDelSympTbl"));
    item20->Add(m_btnDelSympTbl, 0, wxALIGN_CENTER|wxALL, 5);

    item18->Add(item20, 0, wxGROW|wxALIGN_CENTER_VERTICAL, 10);

    m_lblSympContent = new wxStaticText(parent, ID_TEXT_SYMP_TBL, 
        wxT("Content:"), wxDefaultPosition, wxDefaultSize, 0);

    m_lblSympContent->SetName(wxT("m_lblSympContent"));
    item18->Add(m_lblSympContent, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxLEFT, 5);

    wxFlexGridSizer* item26 = new wxFlexGridSizer(2, 0, 0);
    item26->AddGrowableCol(0);

    m_lstSymp = new wxListCtrl(parent, ID_LISTCTRL_SYMP_TBL_CONTENT, 
        wxDefaultPosition, wxSize(400,80), 
        wxLC_REPORT|wxLC_SINGLE_SEL|wxSUNKEN_BORDER);

    m_lstSymp->SetName(wxT("m_lstSymp"));
    item26->Add(m_lstSymp, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxBoxSizer* item28 = new wxBoxSizer(wxVERTICAL);

    m_btnAddSymp = new wxButton(parent, ID_BUTTON_ADD_ARAMS_SYMP, 
        wxT("Add row"), wxDefaultPosition, wxDefaultSize, 0);

    m_btnAddSymp->SetName(wxT("m_btnAddSymp"));
    item28->Add(m_btnAddSymp, 0, wxALIGN_CENTER|wxALL, 5);

    m_btnEditSymp = new wxButton(parent, ID_BUTTON_EDIT_ARAMS_SYMP, 
        wxT("Edit row"), wxDefaultPosition, wxDefaultSize, 0);

    m_btnEditSymp->SetName(wxT("m_btnEditSymp"));
    item28->Add(m_btnEditSymp, 0, wxALIGN_CENTER|wxLEFT|wxRIGHT|wxBOTTOM, 5);

    m_btnDeleteSymp = new wxButton(parent, ID_BUTTON_DELETE_ARAMS_SYMP, 
        wxT("Delete row"), wxDefaultPosition, wxDefaultSize, 0);

    m_btnDeleteSymp->SetName(wxT("m_btnDeleteSymp"));
    item28->Add(m_btnDeleteSymp, 0, wxALIGN_CENTER|wxLEFT|wxRIGHT|wxBOTTOM, 5);

    item26->Add(item28, 0, wxGROW|wxALIGN_CENTER_HORIZONTAL, 5);

    item18->Add(item26, 0, wxGROW|wxALIGN_CENTER_VERTICAL, 5);

    item1->Add(item18, 0, wxGROW|wxALL, 5);

    wxStaticBox* item33 = new wxStaticBox(parent, -1, wxT(""));
    wxStaticBoxSizer* item32 = new wxStaticBoxSizer(item33, wxVERTICAL);

    wxGridSizer* item34 = new wxGridSizer(3, 0, 0);

    wxButton* item35 = new wxButton(parent, wxID_OK, 
        wxT("Select"), wxDefaultPosition, wxDefaultSize, 0);

    item34->Add(item35, 0, wxALIGN_CENTER|wxALL, 5);

    wxButton* item36 = new wxButton(parent, ID_BUTTON_UNSELECT_ARAMS, 
        wxT("Unselect"), wxDefaultPosition, wxDefaultSize, 0);

    item34->Add(item36, 0, wxALIGN_CENTER|wxALL, 5);

    wxButton* item37 = new wxButton(parent, wxID_CANCEL, wxT("Close"), 
        wxDefaultPosition, wxDefaultSize, 0);

    item34->Add(item37, 0, wxALIGN_CENTER|wxALL, 5);

    item32->Add(item34, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL, 5);

    item1->Add(item32, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    item0->Add(item1, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    if (bSetSizer)
    {
        parent->SetSizer(item0);
        if (bFit)
            item0->SetSizeHints(parent);
    }

    return item0;
}
