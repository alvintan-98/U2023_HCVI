//-----------------------------------------------------------------------------
//
//  Workfile:       DBDlg.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        9/4/2006 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    Data Collection viewer dialog.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           9/4/2006
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#include "wxprec.h"
#include <wx/listctrl.h>

#include "DBDlg.h"
#include "cgemGUIFrm.h"
#include "cgemGUIid.h"
#include "CfgEquip.h"

using namespace cgem;
using namespace amcl::mt;

IMPLEMENT_CLASS(DBDlg, wxDialog)
BEGIN_EVENT_TABLE(DBDlg, wxDialog)
    EVT_BUTTON(ID_BUTTON_UPDATE_VARS, DBDlg::onButtonUpdateVars)
    EVT_RADIOBUTTON(ID_RADIOBUTTON_EC, DBDlg::onButtonEC)
    EVT_RADIOBUTTON(ID_RADIOBUTTON_SV, DBDlg::onButtonSV)
    EVT_RADIOBUTTON(ID_RADIOBUTTON_DV, DBDlg::onButtonDV)
    EVT_RADIOBUTTON(ID_RADIOBUTTON_AL, DBDlg::onButtonAL)
    EVT_RADIOBUTTON(ID_RADIOBUTTON_CE, DBDlg::onButtonCE)
END_EVENT_TABLE()

DBDlg::DBDlg(cgemGUIFrm* parent)
    : wxDialog(parent, wxID_ANY, wxString(_T("Data Collection viewer")),
           wxDefaultPosition, wxDefaultSize, 
           wxDEFAULT_DIALOG_STYLE)
    , m_iType(0)
    , m_pParent(parent)
    , m_pDrv(parent->getGEM())
{
    InitView(this);
    
    wxCommandEvent evt;
    onButtonEC(evt);
}

DBDlg::~DBDlg(void)
{
}

void DBDlg::onButtonUpdateVars(wxCommandEvent& event)
{
    int iSelection = m_lstVars->GetNextItem(-1, wxLIST_NEXT_ALL, 
        wxLIST_STATE_SELECTED);
    int iTopmost = m_lstVars->GetTopItem();

    wxCommandEvent evt;
    switch(m_iType)
    {
    case 0:
        onButtonEC(evt);
        break;

    case 1:
        onButtonSV(evt);
        break;

    case 2:
        onButtonDV(evt);
        break;

    case 3:
        onButtonAL(evt);
        break;

    case 4:
        onButtonCE(evt);
        break;
    }

    if(iSelection != -1)
    {
        m_lstVars->SetFocus();
        m_lstVars->SetItemState(iSelection, wxLIST_STATE_SELECTED, 
            wxLIST_STATE_SELECTED);
    }

    int iLast = iTopmost + m_lstVars->GetCountPerPage() - 1;
    if(iLast - iTopmost <= m_lstVars->GetItemCount())
    {
        if(iLast < m_lstVars->GetItemCount())
        {
            m_lstVars->EnsureVisible(iLast);            
        }
    }
}

void DBDlg::onButtonEC(wxCommandEvent& event)
{
    m_boxTitle->SetLabel("EC (Equipment Constants) list");
    fillEC();
    m_iType = 0;
}

void DBDlg::onButtonSV(wxCommandEvent& event)
{
    m_boxTitle->SetLabel("SV (Status Variables) list");
    fillSV();
    m_iType = 1;
}

void DBDlg::onButtonDV(wxCommandEvent& event)
{
    m_boxTitle->SetLabel("DV (Data Variables) list");
    fillDV();
    m_iType = 2;
}

void DBDlg::onButtonAL(wxCommandEvent& event)
{
    m_boxTitle->SetLabel("AL (Alarms) list");
    fillAL();
    m_iType = 3;
}

void DBDlg::onButtonCE(wxCommandEvent& event)
{
    m_boxTitle->SetLabel("CE (Collection Events) list");
    fillCE();
    m_iType = 4;
}

void DBDlg::removeAllItems()
{
    m_lstVars->DeleteAllItems();
    m_lstVars->DeleteAllColumns();
}

void DBDlg::fillEC()
{
    removeAllItems();

    wxListItem itemCol;
    itemCol.m_mask = wxLIST_MASK_TEXT | wxLIST_MASK_WIDTH;
    itemCol.m_format = wxLIST_FORMAT_LEFT;
    itemCol.m_image = -1;

    wxRect rect = m_lstVars->GetClientRect();
    int nColInterval = rect.GetWidth()/10;

    itemCol.m_text = _T("ID");
    itemCol.m_width = nColInterval;
    m_lstVars->InsertColumn(0, itemCol);

    itemCol.m_text = _T("Name");
    itemCol.m_width = nColInterval * 3;
    m_lstVars->InsertColumn(1, itemCol);

    itemCol.m_text = _T("Access Type");
    itemCol.m_width = nColInterval;
    m_lstVars->InsertColumn(2, itemCol);

    itemCol.m_text = _T("Built Type");
    itemCol.m_width = nColInterval;
    m_lstVars->InsertColumn(3, itemCol);

    itemCol.m_text = _T("Data Type");
    itemCol.m_width = nColInterval;
    m_lstVars->InsertColumn(4, itemCol);

    itemCol.m_text = _T("Value");
    itemCol.m_width = nColInterval * 3;
    m_lstVars->InsertColumn(5, itemCol);

    itemCol.m_text = _T("CountMin");
    itemCol.m_width = nColInterval;
    m_lstVars->InsertColumn(6, itemCol);

    itemCol.m_text = _T("CountMax");
    itemCol.m_width = nColInterval;
    m_lstVars->InsertColumn(7, itemCol);

    itemCol.m_text = _T("Dev. Value");
    itemCol.m_width = nColInterval * 3;
    m_lstVars->InsertColumn(8, itemCol);

    itemCol.m_text = _T("Min. Value");
    itemCol.m_width = nColInterval * 3;
    m_lstVars->InsertColumn(9, itemCol);

    itemCol.m_text = _T("Max. Value");
    itemCol.m_width = nColInterval * 3;
    m_lstVars->InsertColumn(10, itemCol);

    itemCol.m_text = _T("Units");
    itemCol.m_width = nColInterval;
    m_lstVars->InsertColumn(11, itemCol);

    try
    {
        //Getting EC variables ID list
        std::list<VID> lstVID;
        std::list<VID>::iterator iter;
        m_pDrv->getCfg()->getVIDList(lstVID, cgEC, false);

        wxString sItem;

        int iRow = 0;
        for (iter = lstVID.begin(); iter != lstVID.end(); ++iter, ++iRow)
        {
            const CfgItemEC* pVarItem = 
                (const CfgItemEC*)m_pDrv->getCfg()->getCfgItemVAR(*iter);

            // Insert the "ID" item
            sItem.Printf("%u", (unsigned int)pVarItem->getID());
            m_lstVars->InsertItem(iRow, sItem, 0);

            // Set subitem "Name"
            m_lstVars->SetItem(iRow, 1, pVarItem->getName());

            // Set subitem "Access Type"
            m_lstVars->SetItem(iRow, 2, 
                CfgItemVAR::getAccessTypeDesc(pVarItem->getAccessType()));

            // Set subitem "Built Type"
            m_lstVars->SetItem(iRow, 3, 
                CfgItemVAR::getBuiltTypeDesc(pVarItem->getBuiltType()));

            // Set subitem "Data Type"
            m_lstVars->SetItem(iRow, 4, 
                CfgItemVAR::getDataTypeDesc(pVarItem->getDataType()));

            std::string sValue;

            // Set subitem "Value"
            const CDataItem& diValue = 
                m_pDrv->getCfg()->getVarValue(pVarItem->getName());
            diValue.SetBeginforGetValue();
            diValue.GetValueAsString(sValue);
            m_lstVars->SetItem(iRow, 5, sValue.c_str());

            // Set subitem "CountMin"
            sItem.Printf("%u", pVarItem->getMinCount());
            m_lstVars->SetItem(iRow, 6, sItem);

            // Set subitem "CountMax"
            sItem.Printf("%u", pVarItem->getMaxCount());
            m_lstVars->SetItem(iRow, 7, sItem);

            // Set subitem "Def. Value"
            const CDataItem& diDefValue = pVarItem->getDefaultValue();
            diDefValue.SetBeginforGetValue();
            diDefValue.GetValueAsString(sValue);
            m_lstVars->SetItem(iRow, 8, sValue.c_str());

            // Set subitem "Min. Value"
            const CDataItem& diMinValue = pVarItem->getMinValue();
            diMinValue.SetBeginforGetValue();
            diMinValue.GetValueAsString(sValue);
            m_lstVars->SetItem(iRow, 9, sValue.c_str());

            // Set subitem "Max. Value"
            const CDataItem& diMaxValue = pVarItem->getMaxValue();
            diMaxValue.SetBeginforGetValue();
            diMaxValue.GetValueAsString(sValue);
            m_lstVars->SetItem(iRow, 10, sValue.c_str());

            // Set subitem "Units"
            m_lstVars->SetItem(iRow, 11, pVarItem->getUnits());
        }
    }
    catch (CGEMErr& gErr)
    {
        m_pParent->logErrr(gErr.what());
    }
}

void DBDlg::fillSV()
{
    removeAllItems();

    wxListItem itemCol;
    itemCol.m_mask = wxLIST_MASK_TEXT | wxLIST_MASK_WIDTH;
    itemCol.m_format = wxLIST_FORMAT_LEFT;
    itemCol.m_image = -1;

    wxRect rect = m_lstVars->GetClientRect();
    int nColInterval = rect.GetWidth()/10;

    itemCol.m_text = _T("ID");
    itemCol.m_width = nColInterval;
    m_lstVars->InsertColumn(0, itemCol);

    itemCol.m_text = _T("Name");
    itemCol.m_width = nColInterval * 3;
    m_lstVars->InsertColumn(1, itemCol);

    itemCol.m_text = _T("Access Type");
    itemCol.m_width = nColInterval;
    m_lstVars->InsertColumn(2, itemCol);

    itemCol.m_text = _T("Built Type");
    itemCol.m_width = nColInterval;
    m_lstVars->InsertColumn(3, itemCol);

    itemCol.m_text = _T("Data Type");
    itemCol.m_width = nColInterval;
    m_lstVars->InsertColumn(4, itemCol);

    itemCol.m_text = _T("Value");
    itemCol.m_width = nColInterval * 3;
    m_lstVars->InsertColumn(5, itemCol);

    itemCol.m_text = _T("CountMin");
    itemCol.m_width = nColInterval;
    m_lstVars->InsertColumn(6, itemCol);

    itemCol.m_text = _T("CountMax");
    itemCol.m_width = nColInterval;
    m_lstVars->InsertColumn(7, itemCol);

    itemCol.m_text = _T("Limits Min.");
    itemCol.m_width = nColInterval;
    m_lstVars->InsertColumn(8, itemCol);

    itemCol.m_text = _T("Limits Max.");
    itemCol.m_width = nColInterval;
    m_lstVars->InsertColumn(9, itemCol);

    itemCol.m_text = _T("CE Limits");
    itemCol.m_width = nColInterval;
    m_lstVars->InsertColumn(10, itemCol);

    itemCol.m_text = _T("Units");
    itemCol.m_width = nColInterval;
    m_lstVars->InsertColumn(11, itemCol);

    try
    {
        //Getting SV variables ID list
        std::list<VID> lstVID;
        std::list<VID>::iterator iter;
        m_pDrv->getCfg()->getVIDList(lstVID, cgSV, false);

        wxString sItem;

        int iRow = 0;
        for (iter = lstVID.begin(); iter != lstVID.end(); ++iter, ++iRow)
        {
            const CfgItemSV* pVarItem = 
                (const CfgItemSV*)m_pDrv->getCfg()->getCfgItemVAR(*iter);

            // Insert the "ID" item
            sItem.Printf("%u", (unsigned int)pVarItem->getID());
            m_lstVars->InsertItem(iRow, sItem, 0);

            // Set subitem "Name"
            m_lstVars->SetItem(iRow, 1, pVarItem->getName());

            // Set subitem "Access Type"
            m_lstVars->SetItem(iRow, 2, 
                CfgItemVAR::getAccessTypeDesc(pVarItem->getAccessType()));

            // Set subitem "Built Type"
            m_lstVars->SetItem(iRow, 3, 
                CfgItemVAR::getBuiltTypeDesc(pVarItem->getBuiltType()));

            // Set subitem "Data Type"
            m_lstVars->SetItem(iRow, 4, 
                CfgItemVAR::getDataTypeDesc(pVarItem->getDataType()));

            std::string sValue;

            // Set subitem "Value"
            const CDataItem& diValue = 
                m_pDrv->getCfg()->getVarValue(pVarItem->getName());
            diValue.SetBeginforGetValue();
            diValue.GetValueAsString(sValue);
            m_lstVars->SetItem(iRow, 5, sValue.c_str());

            // Set subitem "CountMin"
            sItem.Printf("%u", pVarItem->getMinCount());
            m_lstVars->SetItem(iRow, 6, sItem);

            // Set subitem "CountMax"
            sItem.Printf("%u", pVarItem->getMaxCount());
            m_lstVars->SetItem(iRow, 7, sItem);
            
            // Set subitem "Limits Min"
            const CDataItem& diLimMinValue = pVarItem->getLimitsMin();
            diLimMinValue.SetBeginforGetValue();
            diLimMinValue.GetValueAsString(sValue);
            m_lstVars->SetItem(iRow, 8, sValue.c_str());

            // Set subitem "Limits Max"
            const CDataItem& diLimMaxValue = pVarItem->getLimitsMax();
            diLimMaxValue.SetBeginforGetValue();
            diLimMaxValue.GetValueAsString(sValue);
            m_lstVars->SetItem(iRow, 9, sValue.c_str());

            // Set subitem "CE Limits"
            m_lstVars->SetItem(iRow, 10, pVarItem->getCELimit());

            // Set subitem "Units"
            m_lstVars->SetItem(iRow, 11, pVarItem->getUnits());
        }
    }
    catch (CGEMErr& gErr)
    {
        m_pParent->logErrr(gErr.what());
    }
}

void DBDlg::fillDV()
{
    removeAllItems();

    wxListItem itemCol;
    itemCol.m_mask = wxLIST_MASK_TEXT | wxLIST_MASK_WIDTH;
    itemCol.m_format = wxLIST_FORMAT_LEFT;
    itemCol.m_image = -1;

    wxRect rect = m_lstVars->GetClientRect();
    int nColInterval = rect.GetWidth()/10;

    itemCol.m_text = _T("ID");
    itemCol.m_width = nColInterval;
    m_lstVars->InsertColumn(0, itemCol);

    itemCol.m_text = _T("Name");
    itemCol.m_width = nColInterval * 3;
    m_lstVars->InsertColumn(1, itemCol);

    itemCol.m_text = _T("Access Type");
    itemCol.m_width = nColInterval;
    m_lstVars->InsertColumn(2, itemCol);

    itemCol.m_text = _T("Built Type");
    itemCol.m_width = nColInterval;
    m_lstVars->InsertColumn(3, itemCol);

    itemCol.m_text = _T("Data Type");
    itemCol.m_width = nColInterval;
    m_lstVars->InsertColumn(4, itemCol);

    itemCol.m_text = _T("Value");
    itemCol.m_width = nColInterval * 3;
    m_lstVars->InsertColumn(5, itemCol);

    itemCol.m_text = _T("CountMin");
    itemCol.m_width = nColInterval;
    m_lstVars->InsertColumn(6, itemCol);

    itemCol.m_text = _T("CountMax");
    itemCol.m_width = nColInterval;
    m_lstVars->InsertColumn(7, itemCol);

    itemCol.m_text = _T("Units");
    itemCol.m_width = nColInterval;
    m_lstVars->InsertColumn(8, itemCol);

    try
    {
        //Getting DV variables ID list
        std::list<VID> lstVID;
        std::list<VID>::iterator iter;
        m_pDrv->getCfg()->getVIDList(lstVID, cgDV, false);

        wxString sItem;

        int iRow = 0;
        for (iter = lstVID.begin(); iter != lstVID.end(); ++iter, ++iRow)
        {
            const CfgItemDV* pVarItem = 
                (const CfgItemDV*)m_pDrv->getCfg()->getCfgItemVAR(*iter);

            // Insert the "ID" item
            sItem.Printf("%u", (unsigned int)pVarItem->getID());
            m_lstVars->InsertItem(iRow, sItem, 0);

            // Set subitem "Name"
            m_lstVars->SetItem(iRow, 1, pVarItem->getName());

            // Set subitem "Access Type"
            m_lstVars->SetItem(iRow, 2, 
                CfgItemVAR::getAccessTypeDesc(pVarItem->getAccessType()));

            // Set subitem "Built Type"
            m_lstVars->SetItem(iRow, 3, 
                CfgItemVAR::getBuiltTypeDesc(pVarItem->getBuiltType()));

            // Set subitem "Data Type"
            m_lstVars->SetItem(iRow, 4, 
                CfgItemVAR::getDataTypeDesc(pVarItem->getDataType()));

            std::string sValue;

            // Set subitem "Value"
            const CDataItem& diValue = 
                m_pDrv->getCfg()->getVarValue(pVarItem->getName());
            diValue.SetBeginforGetValue();
            diValue.GetValueAsString(sValue);
            m_lstVars->SetItem(iRow, 5, sValue.c_str());

            // Set subitem "CountMin"
            sItem.Printf("%u", pVarItem->getMinCount());
            m_lstVars->SetItem(iRow, 6, sItem);

            // Set subitem "CountMax"
            sItem.Printf("%u", pVarItem->getMaxCount());
            m_lstVars->SetItem(iRow, 7, sItem);

            // Set subitem "Units"
            m_lstVars->SetItem(iRow, 8, pVarItem->getUnits());
        }
    }
    catch (CGEMErr& gErr)
    {
        m_pParent->logErrr(gErr.what());
    }
}

void DBDlg::fillAL()
{
    removeAllItems();

    wxListItem itemCol;
    itemCol.m_mask = wxLIST_MASK_TEXT | wxLIST_MASK_WIDTH;
    itemCol.m_format = wxLIST_FORMAT_LEFT;
    itemCol.m_image = -1;

    wxRect rect = m_lstVars->GetClientRect();
    int nColInterval = rect.GetWidth()/10;

    itemCol.m_text = _T("ID");
    itemCol.m_width = nColInterval;
    m_lstVars->InsertColumn(0, itemCol);

    itemCol.m_text = _T("Name");
    itemCol.m_width = nColInterval * 3;
    m_lstVars->InsertColumn(1, itemCol);

    itemCol.m_text = _T("Built Type");
    itemCol.m_width = nColInterval;
    m_lstVars->InsertColumn(2, itemCol);

    itemCol.m_text = _T("ALCD");
    itemCol.m_width = nColInterval;
    m_lstVars->InsertColumn(3, itemCol);

    itemCol.m_text = _T("ALTX");
    itemCol.m_width = nColInterval * 2;
    m_lstVars->InsertColumn(4, itemCol);

    itemCol.m_text = _T("CEON");
    itemCol.m_width = nColInterval * 2;
    m_lstVars->InsertColumn(5, itemCol);

    itemCol.m_text = _T("CEOFF");
    itemCol.m_width = nColInterval * 2;
    m_lstVars->InsertColumn(6, itemCol);

    itemCol.m_text = _T("Enabled");
    itemCol.m_width = nColInterval;
    m_lstVars->InsertColumn(7, itemCol);

    try
    {
        //Getting DV variables ID list
        std::list<VID> lstVID;
        std::list<VID>::iterator iter;
        m_pDrv->getCfg()->getALIDList(lstVID);

        wxString sItem;

        int iRow = 0;
        for (iter = lstVID.begin(); iter != lstVID.end(); ++iter, ++iRow)
        {
            const CfgItemAL* pVarItem = 
                (const CfgItemAL*)m_pDrv->getCfg()->getCfgItemAL(*iter);

            // Insert the "ID" item
            sItem.Printf("%u", (unsigned int)pVarItem->getID());
            m_lstVars->InsertItem(iRow, sItem, 0);

            // Set subitem "Name"
            m_lstVars->SetItem(iRow, 1, pVarItem->getName());

            // Set subitem "Built Type"
            m_lstVars->SetItem(iRow, 2, 
                CfgItemVAR::getBuiltTypeDesc(pVarItem->getBuiltType()));

            // Set subitem "ALCD"
            sItem.Format("%u", (unsigned int)pVarItem->getALCD());
            m_lstVars->SetItem(iRow, 3, sItem);

            // Set subitem "ALTX"
            m_lstVars->SetItem(iRow, 4, pVarItem->getALTX());

            // Set subitem "CEON"
            m_lstVars->SetItem(iRow, 5, pVarItem->getCEON());

            // Set subitem "CEOFF"
            m_lstVars->SetItem(iRow, 6, pVarItem->getCEOFF());

            // Set subitem "Enabled"
            m_lstVars->SetItem(iRow, 7, 
                pVarItem->getEnableStatus() ?  "true" : "false");
        }
    }
    catch (CGEMErr& gErr)
    {
        m_pParent->logErrr(gErr.what());
    }
}

void DBDlg::fillCE()
{
    removeAllItems();

    wxListItem itemCol;
    itemCol.m_mask = wxLIST_MASK_TEXT | wxLIST_MASK_WIDTH;
    itemCol.m_format = wxLIST_FORMAT_LEFT;
    itemCol.m_image = -1;

    wxRect rect = m_lstVars->GetClientRect();
    int nColInterval = rect.GetWidth()/10;

    itemCol.m_text = _T("ID");
    itemCol.m_width = nColInterval;
    m_lstVars->InsertColumn(0, itemCol);

    itemCol.m_text = _T("Name");
    itemCol.m_width = nColInterval * 3;
    m_lstVars->InsertColumn(1, itemCol);

    itemCol.m_text = _T("Built Type");
    itemCol.m_width = nColInterval;
    m_lstVars->InsertColumn(2, itemCol);

    itemCol.m_text = _T("Enabled");
    itemCol.m_width = nColInterval;
    m_lstVars->InsertColumn(3, itemCol);

    try
    {
        //Getting DV variables ID list
        std::list<VID> lstVID;
        std::list<VID>::iterator iter;
        m_pDrv->getCfg()->getCEIDList(lstVID);

        wxString sItem;

        int iRow = 0;
        for (iter = lstVID.begin(); iter != lstVID.end(); ++iter, ++iRow)
        {
            const CfgItemCE* pVarItem = 
                (const CfgItemCE*)m_pDrv->getCfg()->getCfgItemCE(*iter);

            // Insert the "ID" item
            sItem.Printf("%u", (unsigned int)pVarItem->getID());
            m_lstVars->InsertItem(iRow, sItem, 0);

            // Set subitem "Name"
            m_lstVars->SetItem(iRow, 1, pVarItem->getName());

            // Set subitem "Built Type"
            m_lstVars->SetItem(iRow, 2, 
                CfgItemVAR::getBuiltTypeDesc(pVarItem->getBuiltType()));

            // Set subitem "Enabled"
            m_lstVars->SetItem(iRow, 3, 
                pVarItem->getEnableStatus() ?  "true" : "false");
        }
    }
    catch (CGEMErr& gErr)
    {
        m_pParent->logErrr(gErr.what());
    }
}

wxSizer* DBDlg::InitView(wxWindow* parent, bool bFit, bool bSetSizer)
{
    wxBoxSizer* item0 = new wxBoxSizer(wxVERTICAL);

    wxBoxSizer* item1 = new wxBoxSizer(wxVERTICAL);

    m_boxTitle = new wxStaticBox(parent, -1, 
        wxT("EC (Equipment Constants) list"));

    m_boxList = new wxStaticBoxSizer(m_boxTitle, wxVERTICAL);

    wxFlexGridSizer* item4 = new wxFlexGridSizer(1, 0, 0);
    item4->AddGrowableCol(0);
    item4->AddGrowableRow(0);

    //calculate vertical size as a multiplier of default font size
    wxFont guiFont = wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT);
    m_lstVars = new wxListCtrl(parent, ID_LISTCTRL_VARS, 
        wxDefaultPosition, wxSize(550,guiFont.GetPointSize() * 30), 
        wxLC_REPORT|wxLC_SINGLE_SEL|wxSUNKEN_BORDER|wxLC_HRULES|wxLC_VRULES);

    m_lstVars->SetName(wxT("m_lstVars"));
    item4->Add(m_lstVars, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxFlexGridSizer* item6 = new wxFlexGridSizer(5, 0, 0);

    m_rbEC = new wxRadioButton(parent, ID_RADIOBUTTON_EC, 
        wxT("EC list"), wxDefaultPosition, wxDefaultSize, wxRB_GROUP);

    m_rbEC->SetName(wxT("m_rbEC"));
    item6->Add(m_rbEC, 0, wxALIGN_CENTER|wxALL, 5);

    m_rbSV = new wxRadioButton(parent, ID_RADIOBUTTON_SV,
        wxT("SV list"), wxDefaultPosition, wxDefaultSize, 0);

    m_rbSV->SetName(wxT("m_rbSV"));
    item6->Add(m_rbSV, 0, wxALIGN_CENTER|wxALL, 5);

    m_rbDV = new wxRadioButton(parent, ID_RADIOBUTTON_DV, 
        wxT("DV list"), wxDefaultPosition, wxDefaultSize, 0);

    m_rbDV->SetName(wxT("m_rbDV"));
    item6->Add(m_rbDV, 0, wxALIGN_CENTER|wxALL, 5);

    m_rbAL = new wxRadioButton(parent, ID_RADIOBUTTON_AL, 
        wxT("AL list"), wxDefaultPosition, wxDefaultSize, 0);

    m_rbAL->SetName(wxT("m_rbAL"));
    item6->Add(m_rbAL, 0, wxALIGN_CENTER|wxALL, 5);

    m_rbCE = new wxRadioButton(parent, ID_RADIOBUTTON_CE, 
        wxT("CE list"), wxDefaultPosition, wxDefaultSize, 0);

    m_rbCE->SetName(wxT("m_rbCE"));
    item6->Add(m_rbCE, 0, wxALIGN_CENTER|wxALL, 5);

    item4->Add(item6, 0, wxGROW|wxALIGN_CENTER_VERTICAL, 5);

    m_boxList->Add(item4, 0, wxGROW|wxALIGN_CENTER_VERTICAL, 5);

    item1->Add(m_boxList, 0,
        wxGROW|wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, 5);

    item0->Add(item1, 0, 
        wxGROW|wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, 5);

    wxBoxSizer* item12 = new wxBoxSizer(wxVERTICAL);

    wxStaticBox* item14 = new wxStaticBox(parent, -1, wxT(""));
    wxStaticBoxSizer* item13 = new wxStaticBoxSizer(item14, wxVERTICAL);

    wxBoxSizer* item15 = new wxBoxSizer(wxHORIZONTAL);

    m_btnUpdateVars = new wxButton(parent, ID_BUTTON_UPDATE_VARS, 
        wxT("Update"), wxDefaultPosition, wxDefaultSize, 0);

    m_btnUpdateVars->SetName(wxT("m_btnUpdateVars"));
    item15->Add(m_btnUpdateVars, 0, wxALIGN_CENTER|wxALL, 5);

    wxButton* item17 = new wxButton(parent, wxID_CANCEL, wxT("Close"), 
        wxDefaultPosition, wxDefaultSize, 0);

    item17->SetDefault();
    item15->Add(item17, 0, wxALIGN_CENTER|wxALL, 5);

    item13->Add(item15, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL, 5);

    item12->Add(item13, 0, 
        wxGROW|wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxBOTTOM, 5);
    
    item0->Add(item12, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    if (bSetSizer)
    {
        parent->SetSizer(item0);
        if (bFit)
            item0->SetSizeHints(parent);
    }

    return item0;
}
