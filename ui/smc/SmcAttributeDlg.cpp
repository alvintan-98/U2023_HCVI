/////////////////////////////////////////////////////////////////////////////
// Name:        SmcAttributeDlg.cpp
/////////////////////////////////////////////////////////////////////////////

//#if defined(__GNUG__) && !defined(NO_GCC_PRAGMA)
//#pragma implementation "AttributeDlg.h"
//#endif

// For compilers that support precompilation, includes "wx/wx.h".
#include "wx/wxprec.h"

//#ifdef __BORLANDC__
//#pragma hdrstop
//#endif

#ifndef WX_PRECOMP
#include "wx/wx.h"
#endif

#include "TestProg.hxx"
#include <wx/config.h>
#include "SmcAttributeDlg.h"
#include "SmcMainFrame.h"

const char* SelectbyAttribute::m_arrOperNames[keCmd_OR_NOT + 1] = 
{
	"NOT", "AND", "AND NOT", "OR", "OR NOT"
};


IMPLEMENT_CLASS( SelectbyAttribute, wxDialog )
BEGIN_EVENT_TABLE( SelectbyAttribute, wxDialog )
    EVT_GRID_CELL_LEFT_CLICK( SelectbyAttribute::OnCellLeftClick )
    EVT_GRID_CELL_LEFT_DCLICK( SelectbyAttribute::OnCellLeftDClick )
    EVT_GRID_CELL_RIGHT_CLICK( SelectbyAttribute::OnCellRightClick )
    EVT_GRID_LABEL_RIGHT_CLICK( SelectbyAttribute::OnLabelRightClick )
    EVT_GRID_LABEL_LEFT_CLICK( SelectbyAttribute::OnLabelLeftClick )

    EVT_GRID_EDITOR_HIDDEN( SelectbyAttribute::OnGridEditorHidden )
    EVT_GRID_EDITOR_SHOWN( SelectbyAttribute::OnGridEditorShown )

    EVT_BUTTON( ID_BUTTON_OK, SelectbyAttribute::OnButtonOkClick )
    EVT_BUTTON( ID_BUTTON_CANCEL, SelectbyAttribute::OnButtonCancelClick )
    EVT_BUTTON( ID_BUTTON_INSROW, SelectbyAttribute::OnButtonInsertRowClick )
    EVT_BUTTON( ID_BUTTON_DELROW, SelectbyAttribute::OnButtonDelRowClick )
    EVT_BUTTON( ID_BUTTON_LOAD, SelectbyAttribute::OnButtonLoadClick )
    EVT_BUTTON( ID_BUTTON_SAVE, SelectbyAttribute::OnButtonSaveClick )
    EVT_BUTTON( ID_BUTTON_CLEAR, SelectbyAttribute::OnButtonClearClick )
    EVT_BUTTON( ID_BUTTON_ROLE_DEF, SelectbyAttribute::OnButtonRoleDefClick )

    EVT_BUTTON( ID_BUTTON_FINDFIRST, SelectbyAttribute::OnButtonFindFirst )
    EVT_BUTTON( ID_BUTTON_MAKEBOLD, SelectbyAttribute::OnButtonMakeBold )
    EVT_BUTTON( ID_BUTTON_SELECT, SelectbyAttribute::OnButtonSelectInTree )
    EVT_UPDATE_UI( ID_BUTTON_OK, SelectbyAttribute::OnButtonOkUpdateUi )
    EVT_UPDATE_UI( ID_BUTTON_SAVE, SelectbyAttribute::OnButtonSaveUpdateUi )
    EVT_UPDATE_UI( ID_BUTTON_CLEAR, SelectbyAttribute::OnButtonClearUpdateUi )
    EVT_UPDATE_UI( ID_BUTTON_FINDFIRST, SelectbyAttribute::OnButtonClearUpdateUi )
    EVT_UPDATE_UI( ID_BUTTON_MAKEBOLD, SelectbyAttribute::OnButtonClearUpdateUi )
    EVT_UPDATE_UI( ID_BUTTON_SELECT, SelectbyAttribute::OnButtonClearUpdateUi )

    EVT_MENU( SMC::mnuAttrFilterInsertRow, SelectbyAttribute::OnButtonInsertRowClick )
    EVT_MENU( SMC::mnuAttrFilterDelRow, SelectbyAttribute::OnButtonDelRowClick )
    EVT_MENU( SMC_ATTR_FIRST_OPER, SelectbyAttribute::OnCheckFirstOperation )
    EVT_MENU( SMC_ATTR_SECOND_OPER, SelectbyAttribute::OnCorrectSecondOperation )

    EVT_GRID_CELL_CHANGE(SelectbyAttribute::OnGridCellChange)

END_EVENT_TABLE()

bool GetFactoryMode();


SelectbyAttribute::SelectbyAttribute( wxWindow* parent, SmcArrayAttrRecordsPtrs* pAttrRecords, 
                   const SmcArrayAttrNamePtrs* parrAttrNames, wxWindowID id, const wxPoint& pos, const wxSize& size, bool bIsGlobalFilterDialog)
                   : wxDialog(parent, id, (bIsGlobalFilterDialog ? "Set global filter by attributes" : "Find by attributes"), 
                              pos, size, wxCAPTION|wxSYSTEM_MENU|wxCLOSE_BOX)
                   , m_pAttrRecords(NULL)
                   , m_pAttrRecordsCallerSide(pAttrRecords)
                   , m_ButtonFindFirst(NULL)
                   , m_ButtonMakeBold(NULL)
                   , m_ButtonSelectInTree(NULL)
                   , m_bIsGlobalFilterDialog(bIsGlobalFilterDialog)
                   , m_bCellEditorShown(false)
                   , m_bModifiedFlag(false)
{
    m_pAttrRecordsCallerSide = pAttrRecords;
    m_bFactoryMode = GetFactoryMode();
    CreateAttrRecArr(pAttrRecords, false);

    m_parrAttrNames = parrAttrNames;

    Init();
}

SelectbyAttribute::~SelectbyAttribute()
{
    if(m_pAttrRecords)
    {
        size_t i = m_pAttrRecords->GetCount();
        while(i--)
        {
            delete m_pAttrRecords->Item(i);
        }
        m_pAttrRecords->Clear();
        delete m_pAttrRecords;
    }
}

void SelectbyAttribute::Init()
{
    m_gridAttr = NULL;

    // Since Init() is called after dialog is construced this late call blocks close event
    // There is no need to call SetExtraStyle(wxWS_EX_BLOCK_EVENTS) here since 
    // wxWS_EX_BLOCK_EVENTS stile is set by default for dialogs.
    // ( aararaty - ERT 144692 - Commented out the following line:)
    // SetExtraStyle(wxWS_EX_BLOCK_EVENTS);

    CreateControls();
    Centre();

    SetEnableLoadPerRoleAttrBtn();
    SetEnableLoadDefAttrBtn();
}

void SelectbyAttribute::SetEnableLoadPerRoleAttrBtn()
{
    wxString strAttr;
    SharedMemory::lock shmLock;

    UDS::UTL_UDSGlobalTaskList* pGlobalTaskList = EV_CURTP->GetUDSGlobalTaskList();
    if(pGlobalTaskList)
        strAttr = pGlobalTaskList->GetRoleAttribute();

    m_ButtonRoleDef->Enable(!strAttr.IsEmpty());
}

/*!
 * Control creation for SelectbyAttribute
 */

void SelectbyAttribute::CreateControls()
{    
    SelectbyAttribute* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer1 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer1);

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer1->Add(itemBoxSizer2, 0, wxEXPAND, 0);

    wxBoxSizer* itemBoxSizer114 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer114, 0, +wxEXPAND|wxALL, 5);

    m_gridAttr = new wxGrid( itemDialog1, ID_GRID_ATTR, wxDefaultPosition, wxSize(370, 250), wxSUNKEN_BORDER|wxHSCROLL|wxVSCROLL );
    m_gridAttr->SetDefaultColSize(170);
    m_gridAttr->SetDefaultRowSize(25);
    m_gridAttr->SetColLabelSize(25);
    m_gridAttr->SetRowLabelSize(50);
    m_gridAttr->CreateGrid(0, 2/*, wxGrid::wxGridSelectCells*/);
    itemBoxSizer114->Add(m_gridAttr, 1, +wxGROW|wxALL, 5);

    if(m_bIsGlobalFilterDialog)
    {
        wxBoxSizer* itemBoxSizer115 = new wxBoxSizer(wxHORIZONTAL);
        itemBoxSizer114->Add(itemBoxSizer115, 0, +wxEXPAND|wxALL, 5);
    
        m_ButtonOK = new wxButton( itemDialog1, ID_BUTTON_OK, _("OK"), wxDefaultPosition, wxDefaultSize, 0 );
        itemBoxSizer115->Add(m_ButtonOK, 0, +wxALIGN_CENTER_VERTICAL|wxALL, 5);
    
        wxButton* itemButton6 = new wxButton( itemDialog1, ID_BUTTON_CANCEL, _("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
        itemBoxSizer115->Add(itemButton6, 0, +wxALIGN_CENTER_VERTICAL|wxALL, 5);
    }

    wxBoxSizer* itemBoxSizer4 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer4, 0, +wxEXPAND|wxALL, 5);

    m_ButtonRoleDef = new wxButton( itemDialog1, ID_BUTTON_ROLE_DEF, _("Role attribute"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer4->Add(m_ButtonRoleDef, 0, +wxEXPAND|wxALL, 5);

    m_ButtonLoad = new wxButton( itemDialog1, ID_BUTTON_LOAD, _("Load default"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer4->Add(m_ButtonLoad, 0, +wxEXPAND|wxALL, 5);
    m_ButtonLoad->SetToolTip(_("Load saved attributes from configuration file."));

    m_ButtonSave = new wxButton( itemDialog1, ID_BUTTON_SAVE, _("Save as default"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer4->Add(m_ButtonSave, 0, +wxEXPAND|wxALL, 5);
    m_ButtonSave->SetToolTip(_("Save attributes in configuration file."));

    m_ButtonClear = new wxButton( itemDialog1, ID_BUTTON_CLEAR, _("Clear"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer4->Add(m_ButtonClear, 0, +wxEXPAND|wxALL, 5);

    if(!m_bIsGlobalFilterDialog)
    {
        wxBoxSizer* szrBottomButtons = new wxBoxSizer(wxHORIZONTAL);

        m_ButtonFindFirst = new wxButton( itemDialog1, ID_BUTTON_FINDFIRST, "Find first", wxDefaultPosition, wxDefaultSize, 0 );
        szrBottomButtons->Add(m_ButtonFindFirst, 0, +wxALIGN_CENTER|wxALL, 5);
        m_ButtonFindFirst->SetToolTip("Find first task");

        m_ButtonMakeBold = new wxButton( itemDialog1, ID_BUTTON_MAKEBOLD, "Mark as bold", wxDefaultPosition, wxDefaultSize, 0 );
        szrBottomButtons->Add(m_ButtonMakeBold, 0, +wxALIGN_CENTER|wxALL, 5);
        m_ButtonMakeBold->SetToolTip("Mark as bold in tree");

        m_ButtonSelectInTree = new wxButton( itemDialog1, ID_BUTTON_SELECT, "Select in tree", wxDefaultPosition, wxDefaultSize, 0 );
        szrBottomButtons->Add(m_ButtonSelectInTree, 0, +wxALIGN_CENTER|wxALL, 5);
        m_ButtonSelectInTree->SetToolTip("Select in tree");

        wxButton* pBtnCancel = new wxButton( itemDialog1, ID_BUTTON_CANCEL, "Cancel", wxDefaultPosition, wxDefaultSize, 0 );
        szrBottomButtons->Add(pBtnCancel, 0, +wxALIGN_CENTER|wxALL, 5);

        itemBoxSizer1->Add(szrBottomButtons, 0, +wxEXPAND|wxALL, 5);
    }

    m_gridAttr->SetColSize(0, 140);
    m_gridAttr->SetColLabelValue(0, "Operation");
    m_gridAttr->SetColLabelValue(1, "Attribute");

    SetAutoLayout(true);
    itemBoxSizer1->Fit(this);
    itemBoxSizer1->SetSizeHints(this);
    //initialize the grid items
    FillGrid();
}

void SelectbyAttribute::FillGrid()
{
    int i;
    AddGridRow();
    wxString strCmd;
    SmcAttrFilterRecord* pSmcAttrFilterRecord;
    for (i = 0; i < m_pAttrRecords->GetCount(); ++i)
    {
        pSmcAttrFilterRecord = m_pAttrRecords->Item(i);
        if(pSmcAttrFilterRecord->cmd == keCmd_NOT)
            strCmd = m_arrOperNames[keCmd_NOT];
        else if(pSmcAttrFilterRecord->cmd == keCmd_AND)
            strCmd = m_arrOperNames[keCmd_AND];
        else if(pSmcAttrFilterRecord->cmd == keCmd_AND_NOT)
            strCmd = m_arrOperNames[keCmd_AND_NOT];
        else if(pSmcAttrFilterRecord->cmd == keCmd_OR)
            strCmd = m_arrOperNames[keCmd_OR];
        else if(pSmcAttrFilterRecord->cmd == keCmd_OR_NOT)
            strCmd = m_arrOperNames[keCmd_OR_NOT];

        m_gridAttr->SetGridCursor(0, 0);
        m_gridAttr->SetCellValue(i, 0, strCmd);
        m_gridAttr->SetCellValue(i, 1, GetAttributeNameFromNdx(pSmcAttrFilterRecord->iAttrNdx));
        AddGridRow();
    }
}

wxString SelectbyAttribute::GetAttributeNameFromNdx(int iNdx)
{
    for (int i = 0; i < m_parrAttrNames->GetCount(); ++i)
    {
        if (m_parrAttrNames->Item(i)->iAttrNdx == iNdx)
            return m_parrAttrNames->Item(i)->szName;
    }
    return "";
}

int SelectbyAttribute::GetIndexFromAttrName(const char* szAttrName)
{
    for (int i = 0; i < m_parrAttrNames->GetCount(); ++i)
    {
        if (strcmp(m_parrAttrNames->Item(i)->szName, szAttrName) == 0)
            return m_parrAttrNames->Item(i)->iAttrNdx;
    }
    return -1;
}

void SelectbyAttribute::OnButtonOkClick( wxCommandEvent& event )
{
    if(ValidateData())
    {
        SaveResults();
//        SaveToConfigFile();
        EndModal(wxID_OK);
    }
}


void SelectbyAttribute::OnButtonOkUpdateUi( wxUpdateUIEvent& event )
{
    m_ButtonOK->Enable(m_bModifiedFlag);
}


void SelectbyAttribute::OnButtonSaveUpdateUi( wxUpdateUIEvent& event )
{
    m_ButtonSave->Enable(true);
}

void SelectbyAttribute::OnButtonClearUpdateUi( wxUpdateUIEvent& event )
{
    event.Enable(IsGridEmpty());
}

bool SelectbyAttribute::IsGridEmpty()
{
    for (int i = 0; i < m_gridAttr->GetNumberRows(); ++i)
    {
        if (m_gridAttr->GetCellValue(i, 0).IsEmpty() && m_gridAttr->GetCellValue(i, 1).IsEmpty())
            continue;
        else
        {
            return true;
        }
    }
    return false;
}

void SelectbyAttribute::OnButtonFindFirst( wxCommandEvent& event )
{
    if(ValidateData())
    {
        //SaveToConfigFile();
        SaveResults();
        EndModal(SelectbyAttribute::FindFirst);
    }
}


void SelectbyAttribute::OnButtonMakeBold( wxCommandEvent& event )
{
    if(ValidateData())
    {
        //SaveToConfigFile();
        SaveResults();
        EndModal(SelectbyAttribute::MakeBold);
    }
}


void SelectbyAttribute::OnButtonSelectInTree( wxCommandEvent& event )
{
    if(ValidateData())
    {
        //SaveToConfigFile();
        SaveResults();
        EndModal(SelectbyAttribute::SelectInTree);
    }
}

int SelectbyAttribute::CheckEmptyCells()
{
    for (int i = 0; i < m_gridAttr->GetNumberRows(); ++i)
    {
        if (i == 0 && m_gridAttr->GetCellValue(i, 0).IsEmpty())
            continue;

        if (m_gridAttr->GetCellValue(i, 0).IsEmpty() && !m_gridAttr->GetCellValue(i, 1).IsEmpty() ||
            !m_gridAttr->GetCellValue(i, 0).IsEmpty() && m_gridAttr->GetCellValue(i, 1).IsEmpty())
        {
            return i;
        }
    }
    return -1;
}

int SelectbyAttribute::CheckNotOperation()
{
    for (int i = 1; i < m_gridAttr->GetNumberRows(); ++i)
    {
        if (m_gridAttr->GetCellValue(i, 0) == m_arrOperNames[keCmd_NOT])
            return (i + 1);
    }
    return 0;
}

void SelectbyAttribute::SaveResults()
{
    wxString strCommand;
    wxString strAttr;
    for (int i = 0; i < m_pAttrRecords->GetCount(); ++i)
    {
        delete m_pAttrRecords->Item(i);
    }
    m_pAttrRecords->Clear();
    for (int i = 0; i < m_gridAttr->GetNumberRows(); ++i)
    {
        strCommand = m_gridAttr->GetCellValue(i, 0);
        strAttr = m_gridAttr->GetCellValue(i, 1);
        if ((i == 0 && strAttr.IsEmpty()) || (i > 0 && (strCommand.IsEmpty() || strAttr.IsEmpty())))
            continue;

        SmcAttrFilterRecord* pSmcAttrFilterRecord = new SmcAttrFilterRecord;
        if(strCommand.Cmp(m_arrOperNames[keCmd_NOT]) == 0)
            pSmcAttrFilterRecord->cmd = keCmd_NOT;
        else if(strCommand.Cmp(m_arrOperNames[keCmd_AND]) == 0)
            pSmcAttrFilterRecord->cmd = keCmd_AND;
        else if(strCommand.Cmp(m_arrOperNames[keCmd_AND_NOT]) == 0)
            pSmcAttrFilterRecord->cmd = keCmd_AND_NOT;
        else if(strCommand.Cmp(m_arrOperNames[keCmd_OR]) == 0)
            pSmcAttrFilterRecord->cmd = keCmd_OR;
        else if(strCommand.Cmp(m_arrOperNames[keCmd_OR_NOT]) == 0)
            pSmcAttrFilterRecord->cmd = keCmd_OR_NOT;
        else
            pSmcAttrFilterRecord->cmd = keCmd_NONE;

        pSmcAttrFilterRecord->iAttrNdx = GetIndexFromAttrName(strAttr.c_str());

        m_pAttrRecords->Add(pSmcAttrFilterRecord);
    }

    CopyAttrRecToClient();
}

void SelectbyAttribute::OnButtonInsertRowClick( wxCommandEvent& event )
{
    int iRowCount = m_gridAttr->GetNumberRows();
    int iRow = m_gridAttr->GetGridCursorRow();
    m_gridAttr->InsertRows(iRow);

    m_gridAttr->SetCellEditor(iRow, 0, new wxGridCellChoiceEditor);
    m_gridAttr->SetCellEditor(iRow, 1, new wxGridCellChoiceEditor);

    wxCommandEvent evtCorrectSecondOper(wxEVT_COMMAND_MENU_SELECTED, SMC_ATTR_SECOND_OPER);
	AddPendingEvent(evtCorrectSecondOper);

    event.Skip();
}

void SelectbyAttribute::OnButtonDelRowClick( wxCommandEvent& event )
{
    int i;
    wxArrayInt arrSelRows = m_gridAttr->GetSelectedRows();
    for (i = arrSelRows.GetCount() - 1; i >= 0; --i)
    {
        int iRow = arrSelRows.Item(i);
        m_gridAttr->DeleteRows(iRow);
    }
    wxGridCellCoordsArray arrTopLeft = m_gridAttr->GetSelectionBlockTopLeft();
    wxGridCellCoordsArray arrBottomRight = m_gridAttr->GetSelectionBlockBottomRight();

    int iTopLeft;
    int iBottomRight;
    for(i = arrTopLeft.size() - 1; i >= 0; --i)
    {
        iTopLeft = arrTopLeft.Item(i).GetRow();
        iBottomRight = arrBottomRight.Item(i).GetRow();
        for (int j = iBottomRight; j >= iTopLeft; --j)
        {
            m_gridAttr->DeleteRows(j);
        }
    }

    int iRowCount = m_gridAttr->GetNumberRows();
    if (iRowCount < m_parrAttrNames->GetCount())
        AddGridRow();

	wxCommandEvent evtCheckFirstOper(wxEVT_COMMAND_MENU_SELECTED, SMC_ATTR_FIRST_OPER);
	AddPendingEvent(evtCheckFirstOper);

    event.Skip();
}

void SelectbyAttribute::OnCheckFirstOperation( wxCommandEvent& event )
{
    //change operation of first row to 'empty' if it was 'AND' or 'OR'
    //and to 'NOT' if it was 'AND NOT' or 'OR NOT'

    FillOperationsColChoices(0, 0);
    wxString strPrevOp = m_gridAttr->GetCellValue(0, 0);
    if (strPrevOp.Cmp(m_arrOperNames[keCmd_AND_NOT]) == 0 || 
        strPrevOp.Cmp(m_arrOperNames[keCmd_OR_NOT]) == 0)
    {
        m_gridAttr->SetCellValue(0, 0, m_arrOperNames[keCmd_NOT]);
    }
    else if (strPrevOp.Cmp(m_arrOperNames[keCmd_AND]) == 0 || 
             strPrevOp.Cmp(m_arrOperNames[keCmd_OR]) == 0)
    {
        m_gridAttr->SetCellValue(0, 0, "");
    }
}

void SelectbyAttribute::OnCorrectSecondOperation( wxCommandEvent& event )
{
    //change operation of second row from 'empty' to OR, from NOT to OR NOT

    FillOperationsColChoices(1, 0);
    wxString strPrevOp = m_gridAttr->GetCellValue(1, 0);
    strPrevOp.Trim();
    strPrevOp.Trim(false);
    if (strPrevOp.Cmp(m_arrOperNames[keCmd_NOT]) == 0)
    {
        m_gridAttr->SetCellValue(1, 0, m_arrOperNames[keCmd_OR_NOT]);
    }
    else if (strPrevOp.IsEmpty())
    {
        m_gridAttr->SetCellValue(1, 0, m_arrOperNames[keCmd_OR]);
    }
}

void SelectbyAttribute::OnButtonLoadClick( wxCommandEvent& event )
{
    wxConfigBase* pConfig = SmcMainFrame::GetConfig();
    //read per-role settings
    wxString strPerRole("/PerRoleSettings/"); 

    // attributes filter
    bool bWarning = false;
    wxString strAttr;
    wxString strPath = strPerRole + "Attributes";
    if (pConfig->Exists(strPath))
        pConfig->Read(strPath, &strAttr, "");
    else
        bWarning = true;

    if (!strAttr.IsEmpty())
    {
        // parse attributes
        SmcArrayAttrRecordsPtrs* pAttrRec = new SmcArrayAttrRecordsPtrs;
        if (ParseAttributes(strAttr, pAttrRec, this, true))
        {
            ClearAttributes();
            CreateAttrRecArr(pAttrRec, true);
            FillGrid();
            m_bModifiedFlag = true;
        }
        delete pAttrRec;
    }
    else
        bWarning = true;

    if (bWarning)
        ::wxMessageBox("There are not saved attributes", "Attribute information", wxOK | wxICON_INFORMATION, this);
}

void SelectbyAttribute::SetEnableLoadDefAttrBtn()
{
    wxConfigBase* pConfig = SmcMainFrame::GetConfig();
    //read per-role settings
    wxString strPerRole("/PerRoleSettings/"); 

    // attributes filter
    bool bEnable = false;
    wxString strAttr;
    wxString strPath = strPerRole + "Attributes";
    if (pConfig->Exists(strPath))
    {
        pConfig->Read(strPath, &strAttr, "");
        strAttr.Trim();
        strAttr.Trim(false);
        if (!strAttr.IsEmpty())
            bEnable = true;
    }
    m_ButtonLoad->Enable(bEnable);
}

void SelectbyAttribute::OnButtonSaveClick( wxCommandEvent& event )
{
    SaveToConfigFile();
}

void SelectbyAttribute::OnButtonClearClick( wxCommandEvent& event )
{
    ClearAttributes();

    // If initial flter was not empty set modified flag to true. 
    // Clear the flag overwise
    m_bModifiedFlag = (m_pAttrRecordsCallerSide   &&   m_pAttrRecordsCallerSide->GetCount());
    // m_bModifiedFlag = true;
}

void SelectbyAttribute::OnButtonRoleDefClick( wxCommandEvent& event )
{
    LoadPerRoleAttributes(this);
}

void SelectbyAttribute::OnButtonCancelClick( wxCommandEvent& event )
{
    EndModal(wxID_CANCEL);
}

void SelectbyAttribute::OnCellLeftClick( wxGridEvent& event )
{
    InvokeComboBox(event.GetRow(), event.GetCol());

    event.Skip();
}

void SelectbyAttribute::OnCellLeftDClick( wxGridEvent& event )
{
    InvokeComboBox(event.GetRow(), event.GetCol());

    event.Skip();
}

void SelectbyAttribute::InvokeComboBox(int iRow, int iCol)
{
    wxString strCurCell = m_gridAttr->GetCellValue(iRow, iCol);
    if (iCol == 0)
    {
        FillOperationsColChoices(iRow, 0);
    }
    else if (iCol == 1)
    {
        FillAttributesColChoices(iRow, iCol);
    }
    AddGridRow();
    m_gridAttr->ClearSelection();
    m_gridAttr->ForceRefresh();
}

void SelectbyAttribute::SaveToConfigFile()
{
    // attributes filter
    if(!ValidateData())
        return;

    wxConfigBase* pConfig = SmcMainFrame::GetConfig();
    wxString strPerRole("/PerRoleSettings/"); 
    wxString strCommand;
    wxString strAttr;
    wxString strAttrSet;
    for (int i = 0; i < m_gridAttr->GetNumberRows(); ++i)
    {
        strCommand = m_gridAttr->GetCellValue(i, 0);
        strAttr = m_gridAttr->GetCellValue(i, 1);
        if ((i == 0 && strAttr.IsEmpty()) || (i > 0 && (strCommand.IsEmpty() || strAttr.IsEmpty())))
            continue;

        SmcAttrFilterRecord* pSmcAttrFilterRecord = new SmcAttrFilterRecord;
        if(strCommand.Cmp(m_arrOperNames[keCmd_NOT]) == 0)
            strAttrSet += "~";
        else if(strCommand.Cmp(m_arrOperNames[keCmd_AND]) == 0)
            strAttrSet += "& ";
        else if(strCommand.Cmp(m_arrOperNames[keCmd_AND_NOT]) == 0)
            strAttrSet += "& ~";
        else if(strCommand.Cmp(m_arrOperNames[keCmd_OR]) == 0)
            strAttrSet += "| ";
        else if(strCommand.Cmp(m_arrOperNames[keCmd_OR_NOT]) == 0)
            strAttrSet += "| ~";
        else
            strAttrSet += " ";

        strAttrSet += strAttr;
        strAttrSet += " ";
    }
    wxString strValue = strPerRole + "Attributes";
    pConfig->Write(strValue, strAttrSet);
    pConfig->Flush(false);
    SetEnableLoadDefAttrBtn();
}


void SelectbyAttribute::ClearAttributes()
{
    size_t i;
    if (m_pAttrRecords != NULL)
    {
        for (i = 0; i < m_pAttrRecords->GetCount(); ++i)
        {
            delete m_pAttrRecords->Item(i);
        }
        m_pAttrRecords->Clear();
    }
    m_gridAttr->ClearGrid();
    m_gridAttr->DeleteRows(1, m_gridAttr->GetNumberRows() - 1);
}

void SelectbyAttribute::AddGridRow()
{
    int iRow = m_gridAttr->GetNumberRows() - 1;
    if (m_gridAttr->GetCellValue(iRow, 0).IsEmpty() && m_gridAttr->GetCellValue(iRow, 1).IsEmpty() && iRow >= 0)
        return;

    m_gridAttr->AppendRows();
    iRow = m_gridAttr->GetNumberRows() - 1;
    m_gridAttr->SetCellEditor(iRow, 0, new wxGridCellChoiceEditor);
    m_gridAttr->SetCellEditor(iRow, 1, new wxGridCellChoiceEditor);
}


void SelectbyAttribute::FillOperationsColChoices(int row, int col)
{
    wxGridCellEditor* pEditor = m_gridAttr->GetCellEditor(row, col);
    pEditor->Destroy();
    wxString strChoices;
    if (row == 0)
        strChoices = " ,NOT";
    else
        strChoices = "AND NOT,AND,OR NOT,OR";

    m_gridAttr->SetCellEditor(row, col, new wxGridCellChoiceEditor());
    pEditor = m_gridAttr->GetCellEditor(row, col);
    pEditor->SetParameters(strChoices);
}

void SelectbyAttribute::FillAttributesColChoices(int row, int col)
{
    wxGridCellEditor* pEditor = m_gridAttr->GetCellEditor(row, col);
    pEditor->Destroy();
    wxString strChoices;
    wxString strTmp;
    int i;
    strChoices.Empty();
    for (i = 0; i < m_parrAttrNames->GetCount(); ++i)
    {
#if 1   // old
        if (strcmp(m_parrAttrNames->Item(i)->szName, "Hidden") == 0)
        {
            continue;
        }
#endif
        if (!strChoices.IsEmpty())
            strChoices += ",";
        else if (m_gridAttr->GetCellValue(row, col).IsEmpty())
        {
            m_gridAttr->SetCellValue(row, col, m_parrAttrNames->Item(i)->szName);
            m_bModifiedFlag = true;
        }

        strChoices += m_parrAttrNames->Item(i)->szName;
    }
    m_gridAttr->SetCellEditor(row, col, new wxGridCellChoiceEditor());
    pEditor = m_gridAttr->GetCellEditor(row, col);
    pEditor->SetParameters(strChoices);
}

void SelectbyAttribute::OnGridEditorShown( wxGridEvent& event )
{
    m_bCellEditorShown = true;
    m_EditedCell.x = event.GetRow();
    m_EditedCell.y = event.GetCol();
    m_CurrEditedCellVal = m_gridAttr->GetCellValue(m_EditedCell.x, m_EditedCell.y);
    event.Skip();
}

void SelectbyAttribute::CreateContextMenu()
{
	wxMenu menu("");
	/*wxMenuItem* item =*/ menu.Append( SMC::mnuAttrFilterInsertRow, _T("Insert row"));
	/*item =*/ menu.Append( SMC::mnuAttrFilterDelRow, _T("Delete row"));

    wxPoint pt = ScreenToClient(::wxGetMousePosition());
    PopupMenu(&menu, pt.x, pt.y);
}

void SelectbyAttribute::OnCellRightClick( wxGridEvent& event )
{
    int iRow = event.GetRow();
    int iCol = event.GetCol();
    m_gridAttr->SetGridCursor(iRow, iCol);
    m_gridAttr->SelectRow(iRow);
    m_gridAttr->Refresh();
    CreateContextMenu();
}

void SelectbyAttribute::OnLabelRightClick( wxGridEvent& event )
{
    int iRow = event.GetRow();
    int iCol = event.GetCol();
    m_gridAttr->SetGridCursor(iRow == -1 ? 0 : iRow, iCol == -1 ? 0 : iRow);
    if (iCol == -1)
    {
        m_gridAttr->SelectRow(iRow == -1 ? 0 : iRow);
        m_gridAttr->Refresh();
        CreateContextMenu();
    }
}

void SelectbyAttribute::OnLabelLeftClick( wxGridEvent& event )
{
    int iRow = event.GetRow();
    int iCol = event.GetCol();
    m_gridAttr->SetGridCursor(iRow == -1 ? 0 : iRow, iCol == -1 ? 0 : iRow);
    if (iCol == -1)
    {
        m_gridAttr->SelectRow(iRow == -1 ? 0 : iRow);
        m_gridAttr->Refresh();
    }
}

void SelectbyAttribute::OnGridEditorHidden( wxGridEvent& event )
{
    m_bCellEditorShown = false;
}

void SelectbyAttribute::OnGridCellChange( wxGridEvent& event )
{
    m_bModifiedFlag = true;
}

void SelectbyAttribute::CreateAttrRecArr(SmcArrayAttrRecordsPtrs* pAttrRec, bool bUseGivenPointers)
{
    size_t i;
    if (m_pAttrRecords != NULL)
    {
        for (i = 0; i < m_pAttrRecords->GetCount(); ++i)
        {
            delete m_pAttrRecords->Item(i);
        }
        m_pAttrRecords->Clear();
    }
    else
        m_pAttrRecords = new SmcArrayAttrRecordsPtrs;

    SmcAttrFilterRecord* pAttrFilterRecord;
    for (i = 0; i < pAttrRec->GetCount(); ++i)
    {
        if(bUseGivenPointers)
        {
            pAttrFilterRecord = pAttrRec->Item(i);
        }
        else
        {
            pAttrFilterRecord = new SmcAttrFilterRecord;
            pAttrFilterRecord->cmd = pAttrRec->Item(i)->cmd;
            pAttrFilterRecord->iAttrNdx = pAttrRec->Item(i)->iAttrNdx;
        }
        m_pAttrRecords->Add(pAttrFilterRecord);
    }
}

void SelectbyAttribute::CopyAttrRecToClient()
{
        assert(m_pAttrRecordsCallerSide);
    size_t i = m_pAttrRecordsCallerSide->GetCount();
    while(i--)
    {
//        delete m_pAttrRecordsCallerSide->Item(i);
    }
    m_pAttrRecordsCallerSide->Empty();

    SmcAttrFilterRecord* pAttrFilterRecord;
    for (i = 0; i < m_pAttrRecords->GetCount(); ++i)
    {
        pAttrFilterRecord = new SmcAttrFilterRecord;
        pAttrFilterRecord->cmd = m_pAttrRecords->Item(i)->cmd;
        pAttrFilterRecord->iAttrNdx = m_pAttrRecords->Item(i)->iAttrNdx;
        m_pAttrRecordsCallerSide->Add(pAttrFilterRecord);
    }
}

bool SelectbyAttribute::ParseAttributes(wxString& strAttr, SmcArrayAttrRecordsPtrs* pAttrRec, wxWindow* parent, bool bClear)
{
    wxString strOperation;
    wxString strAttribute;
    bool bNewOp = true;
    bool bNewAt = true;
    bool bReadOper = false;
    int iNdx = -1;
    size_t i;
    for (i = 0; i < strAttr.Len(); ++i)
    {
        if (strAttr[i] == '~' || strAttr[i] == '|' || strAttr[i] == '&')
        {
            bReadOper = false;
            if (bNewOp && bNewAt)
                bNewOp = false;

            if (bNewOp)
            {
                strAttribute.Trim();
                strAttribute.Trim(false);
                strOperation.Trim();
                strOperation.Trim(false);
                iNdx = GetIndexFromAttrName(strAttribute.c_str());
                if (!strAttribute.IsEmpty() && iNdx != -1)
                {
                    if (!AddRecord(strAttr, strOperation, iNdx, pAttrRec, parent))
                        return false;
                }
                else
                {
                    wxString str = wxString::Format("Attribute filter:\n %s\n\nCurrently there is no task with attribute '%s' loaded.", strAttr.c_str(), strAttribute.c_str());
                    ShowMessage(parent, str, bClear);
                    return false;
                }

                bNewAt = true;
                bNewOp = false;

                strOperation.Empty();
                strAttribute.Empty();
            }
            strOperation += strAttr[i];
            if (!ValidateOperation(strOperation))
            {
                wxString str = wxString::Format("Attribute filter:\n %s\n\nInvalid operation '%s' found.", strAttr.c_str(), strOperation.c_str());
                ShowMessage(parent, str, bClear);
                return false;
            }
        }
        else if (strAttr[i] == ' ' || strAttr[i] == '\t' || strAttr[i] == '\n' || strAttr[i] == '\r')
        {
            bReadOper = false;
            if (!bNewAt && bNewOp)
            {
                if (!ValidateAttribute(strAttribute))
                {
                    wxString str = wxString::Format("Attribute filter:\n %s\n\nCurrently there is no task with attribute '%s' loaded.", strAttr.c_str(), strAttribute.c_str());
                    ShowMessage(parent, str, bClear);
                    return false;
                }
                strAttribute.Trim();
                strAttribute.Trim(false);
                strOperation.Trim();
                strOperation.Trim(false);
                iNdx = GetIndexFromAttrName(strAttribute.c_str());
                if (!strAttribute.IsEmpty() && iNdx != -1)
                {
                    if (!AddRecord(strAttr, strOperation, iNdx, pAttrRec, parent))
                        return false;
                }
                else
                {
                    wxString str = wxString::Format("Attribute filter:\n %s\n\nCurrently there is no task with attribute '%s' loaded.", strAttr.c_str(), strAttribute.c_str());
                    ShowMessage(parent, str, bClear);
                    return false;
                }
                bNewAt = true;
                bNewOp = false;
    
                bReadOper = true;
    
                strOperation.Empty();
                strAttribute.Empty();
            }
            continue;
        }
        else
        {
            if (bReadOper)
            {
                bReadOper = false;
                strOperation += strAttr[i];
                if (!ValidateOperation(strOperation))
                {
                    wxString str = wxString::Format("Attribute filter:\n %s\n\nInvalid operation '%s' found.", strAttr.c_str(), strOperation.c_str());
                    ShowMessage(parent, str, bClear);
                    return false;
                }
            }
            else
            {
                if (bNewAt)
                {
                    bNewAt = false;
                    bNewOp = true;
                }
                strAttribute += strAttr[i];
            }
        }
    }
    if (!strAttribute.IsEmpty())
    {
        strAttribute.Trim();
        strAttribute.Trim(false);
        iNdx = GetIndexFromAttrName(strAttribute.c_str());
        if (iNdx == -1)
        {
            wxString str = wxString::Format("Attribute filter:\n %s\n\nCurrently there is no task with attribute '%s' loaded.", strAttr.c_str(), strAttribute.c_str());
            ShowMessage(parent, str, bClear);
            return false;
        }
    }
    strOperation.Trim();
    strOperation.Trim(false);
    if (!strOperation.IsEmpty() && iNdx != -1)
    {
        if (!ValidateOperation(strOperation))
        {
            wxString str = wxString::Format("Attribute filter:\n %s\n\nInvalid operation '%s' found.", strAttr.c_str(), strOperation.c_str());
            ShowMessage(parent, str, bClear);
            return false;
        }
        if (!AddRecord(strAttr, strOperation, iNdx, pAttrRec, parent))
            return false;
    }
    else if (strOperation.IsEmpty() && !strAttribute.IsEmpty())
    {
        wxString str = wxString::Format("Attribute filter:\n %s\n\nMissing operation.", strAttr.c_str());
        ShowMessage(parent, str, bClear);
        return false;
    }
    return true;
}

bool SelectbyAttribute::ValidateAttribute(wxString& strAttribute)
{
    if (GetIndexFromAttrName(strAttribute.c_str()) == -1)
        return false;
    return true;
}

bool SelectbyAttribute::ValidateOperation(wxString& strOperation)
{
    char* pOper = (char*)strOperation.c_str();
    for (int i = 0; i < strlen(pOper); ++i, ++pOper)
    {
        if (strncmp(pOper, "|", 1) == 0 ||
            strncmp(pOper, "~", 1) == 0 ||
            strncmp(pOper, "&", 1) == 0 ||
            strncmp(pOper, " ", 1) == 0 ||
            strncmp(pOper, "\t", 1) == 0)
        continue;
        else
            return false;
        pOper ++;
    }
    return true;
}

void SelectbyAttribute::ShowMessage(wxWindow* parent, wxString str, bool bClear)
{
    if (!bClear)
        ::wxMessageBox(str, "Role attribute error", wxOK | wxICON_ERROR, parent);
    else
    {
        str += "\nDo you want to clear default attributes?";
        if (wxYES == ::wxMessageBox(str, "Attribute error", wxICON_ERROR | wxYES_NO, parent))
        {
            ClearDefaultAttr();
            SetEnableLoadDefAttrBtn();
        }
    }
}

void SelectbyAttribute::ClearDefaultAttr()
{
    wxConfigBase* pConfig = SmcMainFrame::GetConfig();
    wxString strPerRole("/PerRoleSettings/"); 
    strPerRole += "Attributes";
    pConfig->Write(strPerRole, "");
    pConfig->Flush(false);
}

bool SelectbyAttribute::AddRecord(wxString& strAttr, wxString strOperation, int iNdx, SmcArrayAttrRecordsPtrs* pAttrRec, wxWindow* parent)
{
    assert(pAttrRec);

    SmcAttrFilterRecord* pSmcAttrFilterRecord;
    pSmcAttrFilterRecord = new SmcAttrFilterRecord;

    if(strOperation.Cmp("~") == 0)
        pSmcAttrFilterRecord->cmd = keCmd_NOT;
    else if(strOperation.Cmp("&") == 0)
        pSmcAttrFilterRecord->cmd = keCmd_AND;
    else if(strOperation.Cmp("&~") == 0)
        pSmcAttrFilterRecord->cmd = keCmd_AND_NOT;
    else if(strOperation.Cmp("|") == 0)
        pSmcAttrFilterRecord->cmd = keCmd_OR;
    else if(strOperation.Cmp("|~") == 0)
        pSmcAttrFilterRecord->cmd = keCmd_OR_NOT;
    else
    {
        if (pAttrRec->GetCount() != 0 || 
            pAttrRec->GetCount() == 0 && !strOperation.IsEmpty())
        {
            wxString str = wxString::Format("Attribute filter:\n %s\n\nUnknown operation: %s", strAttr.c_str(), strOperation.c_str());
            ::wxMessageBox(str, "Attribute error", wxOK | wxICON_ERROR, parent);
            return false;
        }
    }

    pSmcAttrFilterRecord->iAttrNdx = iNdx;

    pAttrRec->Add(pSmcAttrFilterRecord);
    return true;
}

void SelectbyAttribute::LoadPerRoleAttributes(wxWindow* parent)
{
    wxString strAttr;
    SharedMemory::lock shmLock;

    UDS::UTL_UDSGlobalTaskList* pGlobalTaskList = EV_CURTP->GetUDSGlobalTaskList();
    if(pGlobalTaskList)
        strAttr = pGlobalTaskList->GetRoleAttribute();

    if (!strAttr.IsEmpty())
    {
        // parse attributes
        SmcArrayAttrRecordsPtrs* pAttrRec = new SmcArrayAttrRecordsPtrs;
        if (ParseAttributes(strAttr, pAttrRec, parent, false))
        {
            ClearAttributes();
            CreateAttrRecArr(pAttrRec, true);
            FillGrid();
            m_bModifiedFlag = true;
        }
        delete pAttrRec;
    }
}

void SelectbyAttribute::SaveEditedCell()
{
    wxGridCellEditor* pEditor = m_gridAttr->GetCellEditor(m_EditedCell.x, m_EditedCell.y);
    m_gridAttr->SetCellValue(m_EditedCell.x, m_EditedCell.y, pEditor->GetValue());
}

bool SelectbyAttribute::ValidateData()
{
    if (m_bCellEditorShown)
        SaveEditedCell();

    int row = CheckEmptyCells();
    if (row >= 0)
    {
        wxString strError = wxString::Format("There is an empty cell on %d row.", row + 1);
        wxMessageBox(strError, _T("Information"), wxICON_INFORMATION, this);
        return false;
    }
    int iLine = CheckNotOperation();
    if (iLine > 0)
    {
        wxString str = wxString::Format("There is 'NOT' operation on row %d.\n'NOT' operation is allowed only on row 1.", iLine);
        wxMessageBox(str, _T("Information"), wxICON_INFORMATION, this);
        return false;
    }

    return true;
}

/////////////////////////   class SmcAttrFilter   ////////////////////////////
#ifdef UNUSED_SMC_CODE
SmcAttrFilter::SmcAttrFilter()
{
}
#endif // UNUSED_SMC_CODE

SmcAttrFilter::~SmcAttrFilter()
{
}

#ifdef UNUSED_SMC_CODE
void SmcAttrFilter::Clear()
{
    for (int i = 0; i < m_arrRecords.GetCount(); ++i)
    {
        delete m_arrRecords.Item(i);
    }
    m_arrRecords.Clear(); 
}
#endif // UNUSED_SMC_CODE

#ifdef UNUSED_SMC_CODE
void SmcAttrFilter::AddRecord(SmcAttrFilterRecord* record)
{ 
    m_arrRecords.Add(record); 
}
#endif // UNUSED_SMC_CODE

#ifdef UNUSED_SMC_CODE
void SmcAttrFilter::InsertRecord(SmcAttrFilterRecord* record, int pos)
{ 
    m_arrRecords.Insert(record, pos); 
}
#endif // UNUSED_SMC_CODE

#ifdef UNUSED_SMC_CODE
void SmcAttrFilter::RemoveRecord(SmcAttrFilterRecord* record)
{ 
    m_arrRecords.Remove(record); 
}
#endif // UNUSED_SMC_CODE

#ifdef UNUSED_SMC_CODE
size_t SmcAttrFilter::GetRecordsCount()  
{ 
    return m_arrRecords.GetCount(); 
}
#endif // UNUSED_SMC_CODE

#ifdef UNUSED_SMC_CODE
SmcAttrFilterRecord* SmcAttrFilter::GetRecord(int ndx)
{ 
    return m_arrRecords.Item(ndx); 
}
#endif // UNUSED_SMC_CODE

#ifdef UNUSED_SMC_CODE
SmcArrayAttrRecordsPtrs& SmcAttrFilter::GetRecords()  
{ 
    return m_arrRecords; 
}
#endif // UNUSED_SMC_CODE

#ifdef UNUSED_SMC_CODE
teAttrCommand SmcAttrFilter::GetRecordOperation(int recNdx)
{
    SmcAttrFilterRecord* pRecord = GetRecord(recNdx);

    assert (pRecord);

    return pRecord->cmd;
}
#endif // UNUSED_SMC_CODE


/*
wxString SmcAttrFilter::GetRecordAttributeNdx(int recNdx)
{
    SmcAttrFilterRecord* pRecord = GetRecord(recNdx);

    assert (pRecord);

    return pRecord->iAttrNdx;
}
*/

