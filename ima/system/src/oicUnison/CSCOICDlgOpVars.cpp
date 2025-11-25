#include <wx/wxprec.h>

#ifndef WX_PRECOMP
	#include <wx/wx.h>
#endif

#include <wx/statline.h>
#include <exception>

#include "CSCOICDlgOpVars.h"
#include "CSCOICTesterObjects.h"


//  Behaviour switches:
//----------------------
#define NO_ROW_EDIT_IN_PRODUCTION   		   0
#define EMPTY_COPY_PASTE_BUFFER_ON_EACH_LOAD   0
#define DISALLOW_EMPTY_CONTENT  			   0
#define CHECK_FOR_VALID_PARAMETER_NAME  	   0

// This switch is rather for further development.
// There are some problems if set it ON
#define USE_IN_PLACE_CELL_EDITOR			   0


static const int DEFAULT_COL_SIZE = 80;

static const int opvarLIST_INITIAL_WIDTH  = 300;
static const int opvarLIST_INITIAL_HEIGHT = 100;

// GUI IDs
enum
{
	ke_ID_dlg_OpVar =7200,
	ke_ID_list_OpVar,
	ke_ID_post_create,
	ke_ID_btn_Apply,
	ke_ID_edt_Text,
	ke_ID_cmbDisplayMode,
	ke_mnu_OpVar_RowIns,
	ke_mnu_OpVar_RowDel,
//  ke_mnu_OpVar_RowCut,
//  ke_mnu_OpVar_RowCopy,
//  ke_mnu_OpVar_RowPaste,
	ke_mnu_OpVar_Clear,
	ke_mnu_OpVar_Cut,
	ke_mnu_OpVar_Copy,
	ke_mnu_OpVar_Paste,
	ke_mnu_OpVar_valInp,
	ke_mnu_OpVar_valOutp,
	ke_mnu_OpVar_valEng,
	ke_mnu_OpVar_valProd
};


wxPoint  DlgOpVarSetup::ms_WndPosition = wxDefaultPosition;
wxSize   DlgOpVarSetup::ms_WndSize(800, 350);

IMPLEMENT_CLASS(DlgOpVarSetup, wxDialog)
BEGIN_EVENT_TABLE(DlgOpVarSetup, wxDialog)
	EVT_CLOSE(DlgOpVarSetup::OnClose)
	EVT_TEXT_ENTER(ke_ID_edt_Text, DlgOpVarSetup::OnTextEnter)
	EVT_CHOICE(ke_ID_cmbDisplayMode, DlgOpVarSetup::OnDisplayModeChange)
	EVT_BUTTON(wxID_OK, DlgOpVarSetup::OnBtnOk)
	EVT_BUTTON(wxID_CANCEL, DlgOpVarSetup::OnBtnDismiss)
	EVT_BUTTON(ke_ID_btn_Apply, DlgOpVarSetup::OnBtnApply)
END_EVENT_TABLE()


DlgOpVarSetup::DlgOpVarSetup(wxWindow* pParent, int userMode)
   : wxDialog(pParent, ke_ID_dlg_OpVar, "Operator Variables",
			  DlgOpVarSetup::ms_WndPosition, DlgOpVarSetup::ms_WndSize,
			  +wxDEFAULT_DIALOG_STYLE | wxDEFAULT_FRAME_STYLE)
   , m_pbtnApply(NULL)
   , m_pbtnOk(NULL)
   , m_userMode(userMode)
   , m_editingCell(-1, -1)
   , m_bHasChanged(false)

{
	wxWindow* parent = this;

	wxBoxSizer* pszrMain = new wxBoxSizer(wxVERTICAL);

	wxString strError;

	if(InitData(strError))
	{
		wxBoxSizer* pszrEditCtrl = new wxBoxSizer(wxHORIZONTAL);

		m_edtValue = new wxTextCtrl(parent, ke_ID_edt_Text, "", wxDefaultPosition, wxSize(150, -1), wxTE_PROCESS_ENTER); // | wxTE_PROCESS_TAB);
		pszrEditCtrl->Add(m_edtValue, 1, +wxEXPAND|wxALL, 5);

		wxStaticText* pTxtStatic = new wxStaticText(parent, -1, "Display:", wxDefaultPosition, wxSize(70, -1), wxALIGN_RIGHT);
		pszrEditCtrl->Add(pTxtStatic, 0, +wxALIGN_LEFT|wxALL, 5);

		wxString sarrDispTypes[4] = { "Expression", "Value", "MultiValue", "MultiRange" };
		m_cmbDisplayMode = new wxChoice(parent, ke_ID_cmbDisplayMode, wxDefaultPosition, wxSize(100, -1), 4, sarrDispTypes);
		m_cmbDisplayMode->SetSelection(ke_ExpressionMode);
		pszrEditCtrl->Add(m_cmbDisplayMode, 0, +wxALIGN_LEFT|wxALL, 5);

		pszrMain->Add(pszrEditCtrl, 0, wxEXPAND, 5);

		// Create spreadsheet
		m_pOpVarGridCtrl = new OpVarSetupGridCtrl(this);
		pszrMain->Add(m_pOpVarGridCtrl, 1, +wxEXPAND|wxALL, 5);

		wxStaticLine* line = new wxStaticLine(parent, -1, wxDefaultPosition, wxSize(opvarLIST_INITIAL_WIDTH, -1), wxLI_HORIZONTAL);
		pszrMain->Add(line, 0, +wxEXPAND|wxALL, 5);
	}
	else
	{
		wxStaticText* pTxtStatic = new wxStaticText(parent, -1, strError, wxDefaultPosition, wxDefaultSize, 0);
		pszrMain->Add(pTxtStatic, 0, +wxALIGN_CENTER|wxALL, 5);
	}

	// Create buttons bar
	wxBoxSizer* pszrButtons = new wxBoxSizer(wxHORIZONTAL);

	m_pbtnOk = new wxButton(parent, wxID_OK, "Ok", wxDefaultPosition, wxDefaultSize, 0);
	pszrButtons->Add(m_pbtnOk, 0, +wxALIGN_CENTER|wxALL, 5);

	if(strError.IsEmpty())
	{
		pszrButtons->Add(20, 20, 0, +wxALIGN_CENTER|wxALL, 5);

		m_pbtnApply = new wxButton(parent, ke_ID_btn_Apply, "Apply", wxDefaultPosition, wxDefaultSize, 0);
		pszrButtons->Add(m_pbtnApply, 0, +wxALIGN_CENTER|wxALL, 5);

		pszrButtons->Add(20, 20, 0, +wxALIGN_CENTER|wxALL, 5);

		wxButton* btn = new wxButton(parent, wxID_CANCEL, "Cancel", wxDefaultPosition, wxDefaultSize, 0);
		pszrButtons->Add(btn, 0, +wxALIGN_CENTER|wxALL, 5);

		UpdateButtonsState();
	}

	pszrMain->Add(pszrButtons, 0, +wxALIGN_CENTER|wxALL, 5);

	// Adjust sizes
	parent->SetAutoLayout(TRUE);
	parent->SetSizer(pszrMain);
//  pszrMain->Fit(parent);
	pszrMain->SetSizeHints(parent);

	if(strError.IsEmpty())
		parent->SetSize(ms_WndSize);
//  CenterOnParent();
}


bool DlgOpVarSetup::InitData(wxString& strError)
{
	return m_dataContainer.InitData(strError);
}


void DlgOpVarSetup::SetEditValue(const int row, const int col, const char* szText, bool bChangeFocus)
{
	wxASSERT(szText);

	m_editingCell.x = row;
	m_editingCell.y = col;
	m_edtValue->SetValue(szText);
	if(IsRdOnly(row, col))
	{
		m_edtValue->SetBackgroundColour(wxSystemSettings::GetColour(wxSYS_COLOUR_BTNFACE));
		m_edtValue->SetEditable(false);
	}
	else
	{
		m_edtValue->SetBackgroundColour(wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOW));
		m_edtValue->SetEditable(true);
		if(bChangeFocus)
		{
			m_edtValue->SetFocus();
			m_edtValue->SetSelection(0,0);
		}
	}

	// Not the optimal place to call it from. Just for a quick solution.
	UpdateButtonsState();
}


bool DlgOpVarSetup::IsRdOnly(const int row, const int col) const
{
	if(IsProductionMode())
	{
		// In production nmode disallow changing direction and user mode values
		if(col == ke_Direction
		   ||  col == ke_UserMode)
		{
			return true;
		}

		// Disallow editing of a whole row unless User Mode for this row is set to Production
		OvRow* pOvRow = m_dataContainer.GetRow(row);
		if(pOvRow   &&   0 != pOvRow->GetUserMode())
		{
			return true;
		}
	}

	return false;
}


void DlgOpVarSetup::UpdateButtonsState()
{
	// SPR 129989 - make Apply button available after first change made
	// and keep it enabled even if it has changed back
	if(m_pbtnApply)
	{
		if(!m_bHasChanged)
		{
			m_bHasChanged = m_dataContainer.IsChanged();
		}

		m_pbtnApply->Enable(m_bHasChanged);
		//m_pbtnOk->Enable(m_bHasChanged);
	}
}


bool DlgOpVarSetup::NeedToSaveChanges()
{
	if(m_dataContainer.IsChanged())
	{
		return (wxNO == ::wxMessageBox("Do you want to discard changes made?",
										"Changes detected", +wxYES_NO | wxICON_QUESTION, this));
	}
	return false;
}


bool DlgOpVarSetup::SaveData()
{
	wxString strError;
	if(!m_dataContainer.SaveData(strError))
	{
		::wxMessageBox(strError, "Error saving data to evxa", +wxOK | wxICON_ERROR, this);
		return false;
	}

	return true;
}


void DlgOpVarSetup::SaveLayout()
{
	ms_WndPosition = GetPosition();
	ms_WndSize = GetSize();
}


void DlgOpVarSetup::OnClose(wxCloseEvent& event)
{
	if(event.CanVeto())
	{
		// Check for changes
		if(NeedToSaveChanges())
		{
			event.Veto();
			return;
		}
	}
	SaveLayout();
	EndModal(wxID_CANCEL);
}


void DlgOpVarSetup::OnBtnOk(wxCommandEvent& event)
{
	// Check for changes and save
	if(!m_dataContainer.IsChanged()  ||  SaveData())
	{
		SaveLayout();
		EndModal(wxID_OK);
	}
}


void DlgOpVarSetup::OnBtnApply(wxCommandEvent& event)
{
	if(SaveData())  // <-- will popup message box if failed
	{
		// Try to reload back saved data (with expression values resolved)
		wxString strError;
		if(!m_dataContainer.InitData(strError))
		{
			::wxMessageBox(strError, "Error loading data from evxa", +wxOK | wxICON_ERROR, this);
		}
		else
		{
			m_pOpVarGridCtrl->Update();
			m_bHasChanged = false;
			UpdateButtonsState();
		}
	}
}


void DlgOpVarSetup::OnBtnDismiss(wxCommandEvent& event)
{
	if(!NeedToSaveChanges())
	{
		SaveLayout();
		EndModal(wxID_CANCEL);
	}
}


// Called when the user presses enter in expression value edit line
void DlgOpVarSetup::OnTextEnter(wxCommandEvent& event)
{
	wxASSERT(m_editingCell.x >= 0);
	wxASSERT(m_editingCell.y >= 0);

	wxString strError;
	wxString strValue = m_edtValue->GetValue();
	strValue.Trim(false);
	strValue.Trim(true);
	if(m_dataContainer.SetNewValue(m_editingCell.x, m_editingCell.y,
								   strValue.c_str(), strError))
	{
		m_pOpVarGridCtrl->UpdateCellValue(m_editingCell.x, m_editingCell.y, false);
		m_pOpVarGridCtrl->SetFocus();
	}
	else
	{
		::wxMessageBox(strError, "Invalid entry", +wxOK | wxICON_ERROR, this);
		m_edtValue->SetFocus();
	}

	m_pOpVarGridCtrl->CheckIfNewRowHasToBeAdded();
}


void DlgOpVarSetup::OnDisplayModeChange(wxCommandEvent& event)
{
	// Update contents column
	int n = m_dataContainer.GetRowsNmb();
	while(n--)
	{
		m_pOpVarGridCtrl->UpdateCellValue(n, ke_Content, false);
	}
}


//int DlgOpVarSetup::ShowModalSafe()
//{
//  // Just reasonably safe
//  int retVal = wxID_CANCEL;
//  try
//  {
//  	retVal = ShowModal();
//  }
//  catch(bad_alloc&)
//  {
//  	m_dataContainer->Clear(); // Supposed to free some memory
//
//  	retVal = wxID_CANCEL;
//  	::wxMessageBox("Insuffiscient memory", "Error", wxOK | wxICON_ERROR, this);
//  }
//  	return retVal;
//}

////////////////////////////////////////////////////////////////////////////////////////////
//    OpVarSetupGridCtrl

IMPLEMENT_CLASS(OpVarSetupGridCtrl, wxGrid)
BEGIN_EVENT_TABLE(OpVarSetupGridCtrl, wxGrid)
	EVT_MENU(ke_ID_post_create, OpVarSetupGridCtrl::OnPostCreate)
	EVT_GRID_SELECT_CELL(OpVarSetupGridCtrl::OnSelectCell)
	EVT_GRID_LABEL_LEFT_CLICK(OpVarSetupGridCtrl::OnLabelLeftClick)
	EVT_GRID_RANGE_SELECT(OpVarSetupGridCtrl::OnRangeSelect)
#if USE_IN_PLACE_CELL_EDITOR
	EVT_GRID_EDITOR_SHOWN(OpVarSetupGridCtrl::OnCellEditorStart)
	EVT_GRID_EDITOR_HIDDEN(OpVarSetupGridCtrl::OnCellEditorClose)
#endif
	EVT_GRID_LABEL_RIGHT_CLICK(OpVarSetupGridCtrl::OnLabelRightClick)
	EVT_GRID_CELL_RIGHT_CLICK(OpVarSetupGridCtrl::OnCellRightClick)
	EVT_GRID_CELL_LEFT_DCLICK(OpVarSetupGridCtrl::OnCellLeftDclick)

	EVT_MENU(ke_mnu_OpVar_RowIns   , OpVarSetupGridCtrl::OnMnuInsRow )
	EVT_MENU(ke_mnu_OpVar_RowDel   , OpVarSetupGridCtrl::OnMnuDelRow )
	EVT_MENU(ke_mnu_OpVar_Clear    , OpVarSetupGridCtrl::OnMnuClear  )
	EVT_MENU(ke_mnu_OpVar_Cut      , OpVarSetupGridCtrl::OnMnuCut    )
	EVT_MENU(ke_mnu_OpVar_Copy     , OpVarSetupGridCtrl::OnMnuCopy   )
	EVT_MENU(ke_mnu_OpVar_Paste    , OpVarSetupGridCtrl::OnMnuPaste  )
	EVT_MENU(ke_mnu_OpVar_valInp   , OpVarSetupGridCtrl::OnMnuValDirection)
	EVT_MENU(ke_mnu_OpVar_valOutp  , OpVarSetupGridCtrl::OnMnuValDirection)
	EVT_MENU(ke_mnu_OpVar_valEng   , OpVarSetupGridCtrl::OnMnuValUserMode)
	EVT_MENU(ke_mnu_OpVar_valProd  , OpVarSetupGridCtrl::OnMnuValUserMode)
END_EVENT_TABLE()


OpVarSetupGridCtrl::OpVarSetupGridCtrl(DlgOpVarSetup* pParentDlg)
   : wxGrid(pParentDlg, ke_ID_list_OpVar, wxDefaultPosition,
						wxSize(opvarLIST_INITIAL_WIDTH, opvarLIST_INITIAL_HEIGHT),
						+wxWANTS_CHARS | wxSUNKEN_BORDER)
   , m_pParentDlg(pParentDlg)
   , m_clrDefBackground(wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOW))
   , m_mnuItemCoords(-1, -1)
{
	CreateGrid(0, ke_TotalCols);

	SetLabelBackgroundColour(wxSystemSettings::GetColour(wxSYS_COLOUR_BTNFACE));
	SetDefaultCellBackgroundColour(wxSystemSettings::GetColour(wxSYS_COLOUR_BTNFACE));

//  SetDefaultCellAlignment(wxALIGN_LEFT, wxALIGN_CENTER);
//  SetRowLabelAlignment(wxALIGN_LEFT, wxALIGN_CENTER);
	SetRowLabelSize(20);

	SetColLabelAlignment(wxALIGN_LEFT, wxALIGN_CENTER);

	SetColSize(ke_Parameter, 200);
	SetColLabelValue(ke_Parameter, "Parameter");

	SetColSize(ke_Content, 100);
	SetColLabelValue(ke_Content, "Content");

	SetColSize(ke_Direction, 100);
	SetColLabelValue(ke_Direction, "Direction");

	SetColSize(ke_UserMode, 100);
	SetColLabelValue(ke_UserMode, "User Mode");

	SetColSize(ke_Comment, 400);
	SetColLabelValue(ke_Comment, "Comment");

	InitAttributes();
	Update();

	wxCommandEvent event(wxEVT_COMMAND_MENU_SELECTED, ke_ID_post_create);
	AddPendingEvent(event);
}


OpVarSetupGridCtrl::~OpVarSetupGridCtrl()
{
}


void OpVarSetupGridCtrl::Update()
{
	OvDataContainer* pDataContainer = m_pParentDlg->GetDataContainer();
	wxASSERT(pDataContainer);

#if EMPTY_COPY_PASTE_BUFFER_ON_EACH_LOAD
	m_strCopyPasteBuf.Empty();
#endif

	int row, nRows = pDataContainer->GetRowsNmb();
#if NO_ROW_EDIT_IN_PRODUCTION
	if(!m_pParentDlg->IsProductionMode())
#endif
	{
		++nRows;  // Make +1 for an additional empty row for adding new parameter
	}

	OvRow* pOvRow;

	// Adjust row numbers
	int n = GetNumberRows();
	if(n > nRows)
		DeleteRows(nRows, n - nRows);
	else if(n < nRows)
	{
		InsertRows(n, nRows - n);
		// Set attributes for new rows
		do
		{
			pOvRow = pDataContainer->GetRow(n);
			if(pOvRow)
			{
				// Disable all rows with user mode = Engineering if the dialog is working
				// in Production mode
				SetOvRowAttr(n, !m_pParentDlg->IsProductionMode()  ||  0 == pOvRow->GetUserMode());
			}
			else
				SetOvRowAttr(n, true);

		} while(++n < nRows);
	}

	for(row = 0;   row < nRows;   ++row)
	{
		pOvRow = pDataContainer->GetRow(row);

		if(pOvRow)  // for last "new" row pOvRow may be NULL
		{
			SetCellValue(row,  ke_Parameter, pOvRow->GetName());
			SetCellValue(row,  ke_Content,   pOvRow->GetContent(m_pParentDlg->GetDisplayMode()));
			SetCellValue(row,  ke_Direction, pOvRow->GetDirectionTxt());
			SetCellValue(row,  ke_UserMode,  pOvRow->GetUserModeTxt());
			SetCellValue(row,  ke_Comment,   pOvRow->GetComment());
		}
		else
		{
#if NO_ROW_EDIT_IN_PRODUCTION
			wxASSERT(!m_pParentDlg->IsProductionMode());
#endif
			// Initialize a "new" empty row (should be only in Engineering mode)
			n = ke_TotalCols;
			while(n--)
				SetCellValue(row,  n,  "");
		}
	}
}


void OpVarSetupGridCtrl::SetOvRowAttr(int row, bool bEnabled)
{
	wxGridCellAttr* pAttr = new wxGridCellAttr();
	pAttr->SetBackgroundColour(wxSystemSettings::GetColour(bEnabled ? wxSYS_COLOUR_WINDOW : wxSYS_COLOUR_BTNFACE));
	if(bEnabled)
	{
#if USE_IN_PLACE_CELL_EDITOR == 0
		pAttr->SetReadOnly();
#endif
	}
	else
		pAttr->SetReadOnly();

	SetRowAttr(row, pAttr);
}


void OpVarSetupGridCtrl::SetOvColAttr(int col, bool bEnabled)
{
	wxGridCellAttr* pAttr = new wxGridCellAttr();
	pAttr->SetBackgroundColour(wxSystemSettings::GetColour(bEnabled ? wxSYS_COLOUR_WINDOW : wxSYS_COLOUR_BTNFACE));
	if(!bEnabled)
		pAttr->SetReadOnly();

	SetColAttr(col, pAttr);
}


void OpVarSetupGridCtrl::InitAttributes()
{
	if(m_pParentDlg->IsProductionMode())
	{
		// Disallow editing "Direction" and "User Mode" columns if working in Production mode
		SetOvColAttr(ke_Direction, false);
		SetOvColAttr(ke_UserMode,  false);
	}
}


const char* OpVarSetupGridCtrl::GetOvCellText(const int row, const int col, bool bExpressionMode) const
{
	OvDataContainer* pDataContainer = m_pParentDlg->GetDataContainer();
	wxASSERT(pDataContainer);

	const char* szText = OvRow::ms_szEMPTY;

	if(row < (int)pDataContainer->GetRowsNmb())
	{
		OvRow* pRow = pDataContainer->GetRow(row);
		switch(col)
		{
			case ke_Parameter:  szText = pRow->GetName();
								break;

			case ke_Content:	szText = pRow->GetContent(bExpressionMode ? ke_ExpressionMode : m_pParentDlg->GetDisplayMode());
								break;

			case ke_Direction:  szText = pRow->GetDirectionTxt();
								break;

			case ke_UserMode:   szText = pRow->GetUserModeTxt();
								break;

			case ke_Comment:	szText = pRow->GetComment();
								break;

			default:			wxASSERT(false);; // Should never get here  (keep ";;" for release mode)
		}
	}

	return szText;
}


void OpVarSetupGridCtrl::UpdateCellValue(const int row, const int col, bool bUpdateEdtLine)
{
	const char* szValue = GetOvCellText(row, col, false);
	SetCellValue(row, col, szValue);
	if(bUpdateEdtLine)
	{
		if(col == ke_Content)
		{
			szValue = GetOvCellText(row, col, true);
		}
		m_pParentDlg->SetEditValue(row, col, szValue, true);
	}
}


void OpVarSetupGridCtrl::CheckIfNewRowHasToBeAdded()
{
#if NO_ROW_EDIT_IN_PRODUCTION
	// No empty row for "new" parameter is going to be added in production mode
	if(m_pParentDlg->IsProductionMode())
		return;
#endif

	OvDataContainer* pDataContainer = m_pParentDlg->GetDataContainer();
	wxASSERT(pDataContainer);
	wxASSERT(pDataContainer->GetRowsNmb() <= (size_t)GetNumberRows());

	int nRows = pDataContainer->GetRowsNmb();
	if(nRows == (int)GetNumberRows())
	{
		AppendRows(1);
		SetOvRowAttr(nRows, true);
	}
}


void OpVarSetupGridCtrl::OnPostCreate(wxCommandEvent& event)
{
	DisableDragColMove();
	DisableDragGridSize();
	DisableDragRowSize();

	SetCurrentCell(0,0);

	const char* szText = OvRow::ms_szEMPTY;
	OvRow* pRow = m_pParentDlg->GetDataContainer()->GetRow(0);
	if(pRow)
	{
		szText = pRow->GetName();
	}
	m_pParentDlg->SetEditValue(0, 0, szText, true);
}


void OpVarSetupGridCtrl::OnLabelLeftClick(wxGridEvent& event)
{
	int row = event.GetRow();
	if(row >= 0)
	{
		SelectRow(row);
	}
}


void OpVarSetupGridCtrl::OnSelectCell(wxGridEvent& event)
{
	wxASSERT(m_pParentDlg);

	int row = event.GetRow();
	int col = event.GetCol();

	const char* szText = GetOvCellText(row, col, true);

	m_pParentDlg->SetEditValue(row, col, szText, false); //true);

	event.Skip();
}




void OpVarSetupGridCtrl::OnRangeSelect(wxGridRangeSelectEvent& event)
{
	// Make safe from recursive call
	static bool bSkip = false;

	if(!bSkip  &&   event.GetTopRow() != event.GetBottomRow())
	{
		// Deselect selected region to disable selection
		bSkip = true;
		ClearSelection();
		bSkip = false;
	}
}


void OpVarSetupGridCtrl::OnLabelRightClick(wxGridEvent& event)
{
	int row = event.GetRow();
#if NO_ROW_EDIT_IN_PRODUCTION
	if(m_pParentDlg->IsProductionMode()  ||   row < 0)
#else
	if(row < 0)
#endif
	{
		return;   // Do nothing if done on column
	}

	if(event.GetCol() >= 0)
	{
		wxArrayInt rows = GetSelectedRows();
		if(rows.GetCount())
		{
			wxASSERT(1 == rows.GetCount());
			row = rows[0];
		}
	}
	SelectRow(row);

	OvDataContainer* pDataContainer = m_pParentDlg->GetDataContainer();
	wxASSERT(pDataContainer);

	OvRow* pRow = pDataContainer->GetRow(row);

	wxString strDelText = "Delete Row";
	if(pRow)
	{
		strDelText += " \"";
		strDelText += pRow->GetName();
		strDelText += "\"";
	}

	wxMenu menu("Rows");
	menu.Append(ke_mnu_OpVar_RowIns,  "Insert Row",  "");
	menu.Append(ke_mnu_OpVar_RowDel,  strDelText,    "");

	// If row is read only (enough to check if "Content" field is read only
	if(m_pParentDlg->IsRdOnly(row, ke_Content))
	{
		menu.Enable(ke_mnu_OpVar_RowDel, false);
	}

	m_mnuItemCoords.x = row;
	m_mnuItemCoords.y = -1;

	wxPoint pt = ScreenToClient(::wxGetMousePosition());
	PopupMenu(&menu, pt.x, pt.y);
}


void OpVarSetupGridCtrl::OnCellRightClick(wxGridEvent& event)
{
	int row = event.GetRow();
	int col = event.GetCol();

	// If there is single selected row proceed with row mwnu rather than cell
	if(1 == GetSelectedRows().GetCount()   ||   col == ke_Parameter)
	{
		OnLabelRightClick(event);
		return;
	}

	SetCurrentCell(row, col);

	wxMenu* pMenu = NULL;
	const char* szCaption = NULL;

	switch(col)
	{
		case ke_Direction:  if(m_pParentDlg->IsProductionMode())
								return;
							pMenu = new wxMenu("Direction");
							pMenu->Append(ke_mnu_OpVar_valInp,  "Input",  "");
							pMenu->Append(ke_mnu_OpVar_valOutp, "Output", "");
							break;
		case ke_UserMode:   if(m_pParentDlg->IsProductionMode())
								return;
							pMenu = new wxMenu("User Mode");
							pMenu->Append(ke_mnu_OpVar_valProd, "Production",  "");
							pMenu->Append(ke_mnu_OpVar_valEng,  "Engineering", "");
							break;

		case ke_Content:	szCaption = "Content";
							break;

		case ke_Comment:	szCaption = "Comment";
							break;

		case ke_Parameter:  //szCaption = "Parameter";
		default:			wxASSERT(false);; // Should never get here  (keep ";;" for release mode)
	}

	if(pMenu == NULL)
	{
		wxASSERT(szCaption);
		pMenu = new wxMenu(szCaption);

		pMenu->Append(ke_mnu_OpVar_Clear,  "Clear",  "");
		pMenu->Append(ke_mnu_OpVar_Cut  ,  "Cut",    "");
		pMenu->Append(ke_mnu_OpVar_Copy ,  "Copy",   "");
		pMenu->Append(ke_mnu_OpVar_Paste,  "Paste",  "");

		wxString strVal = GetCellValue(row, col);

		if(m_pParentDlg->IsRdOnly(row, col) 			   // for read only cells
		   ||  GetCellValue(row, ke_Parameter).IsEmpty())  // or empty, non-initialized row
		{
			pMenu->Enable(ke_mnu_OpVar_Clear, false);
			pMenu->Enable(ke_mnu_OpVar_Cut  , false);
			pMenu->Enable(ke_mnu_OpVar_Paste, false);
		}
		else
		{
			pMenu->Enable(ke_mnu_OpVar_Clear, !strVal.IsEmpty());
			pMenu->Enable(ke_mnu_OpVar_Cut  , !strVal.IsEmpty());
			pMenu->Enable(ke_mnu_OpVar_Paste, !m_strCopyPasteBuf.IsEmpty());
		}

#if DISALLOW_EMPTY_CONTENT
		if(col == ke_Content)
		{
			pMenu->Enable(ke_mnu_OpVar_Clear, false);
			pMenu->Enable(ke_mnu_OpVar_Cut  , false);
		}
#endif
		pMenu->Enable(ke_mnu_OpVar_Copy, !strVal.IsEmpty());
	}

	m_mnuItemCoords.x = row;
	m_mnuItemCoords.y = col;

	wxPoint pt = ScreenToClient(::wxGetMousePosition());
	PopupMenu(pMenu, pt.x, pt.y);

	delete pMenu;
}


// If a cell of "Content" column has value "TRUE" or "FALSE" allow
// it switch to the opposite by doubleclick.
void OpVarSetupGridCtrl::OnCellLeftDclick (wxGridEvent& event)
{
	if(event.GetCol() == ke_Content)
	{
		OvDataContainer* pDataContainer = m_pParentDlg->GetDataContainer();
		wxASSERT(pDataContainer);

		int row = event.GetRow();
                if(m_pParentDlg->IsRdOnly(row, ke_Content))
                    return;

		OvRow* pRow = pDataContainer->GetRow(row);
		const char* szValue = pRow->GetContent(ke_ExpressionMode);
		const char* szContent = NULL;
		if(0 == wxStricmp(szValue, "FALSE"))
		{
			szContent = "TRUE";
		}
		else if(0 == wxStricmp(szValue, "TRUE"))
		{
			szContent = "FALSE";
		}

		if(szContent)
		{
			pRow->SetContent(szContent);
			UpdateCellValue(row, ke_Content);
			return;
		}
	}

	m_pParentDlg->SetFocusToValueEdtCtrl();
//  event.Skip();
}


void OpVarSetupGridCtrl::OnMnuInsRow(wxCommandEvent& event)
{
	OvDataContainer* pDataContainer = m_pParentDlg->GetDataContainer();
	wxASSERT(pDataContainer);

	int row = m_mnuItemCoords.x;

	wxString strName;

	do
	{
		strName = ::wxGetTextFromUser("Parameter Name:", "Unique Parameter Name", "", m_pParentDlg,
												wxDefaultCoord, wxDefaultCoord, false);
		if(!strName.IsEmpty())
		{
			if(pDataContainer->FindRow(strName.c_str()))
			{
				::wxMessageBox("Parameter with the name \"" + strName + "\" already exists.\nPlease choose different name",
							   "Invalid Name", +wxOK | wxICON_ERROR, m_pParentDlg);
			}
			else
			{
				break;
			}
		}

	} while(!strName.IsEmpty());

	if(!strName.IsEmpty())
	{
		pDataContainer->InsertRow(row, strName.c_str());
		Update();
	}
}


void OpVarSetupGridCtrl::OnMnuDelRow(wxCommandEvent& event)
{
	OvDataContainer* pDataContainer = m_pParentDlg->GetDataContainer();
	wxASSERT(pDataContainer);

	int row = m_mnuItemCoords.x;
	wxASSERT(0 <= row  &&  row < (int)pDataContainer->GetRowsNmb());

	pDataContainer->DeleteRow(row);
	Update();
}


void OpVarSetupGridCtrl::OnMnuClear(wxCommandEvent& event)
{
	OvDataContainer* pDataContainer = m_pParentDlg->GetDataContainer();
	wxASSERT(pDataContainer);

	int row = m_mnuItemCoords.x;
	int col = m_mnuItemCoords.y;

	wxString strError;
	wxASSERT(!GetCellValue(row, col).IsEmpty());

	if(pDataContainer->SetNewValue(row, col, "", strError))
	{
		UpdateCellValue(row, col);
		m_pParentDlg->SetEditValue(row, col, "", true);
	}
}


// Gets just cell value unless for "Content" column, where always returns expression value
void OpVarSetupGridCtrl::GetCellValueForCutCopy(const int row, const int col, wxString& strValue)
{
	if(col == ke_Content)
	{
		OvDataContainer* pDataContainer = m_pParentDlg->GetDataContainer();
		wxASSERT(pDataContainer);
		OvRow* pRow = pDataContainer->GetRow(row);
		strValue = pRow->GetContent(ke_ExpressionMode);
	}
	else
	{
		strValue = GetCellValue(row, col);
	}
}


void OpVarSetupGridCtrl::OnMnuCut(wxCommandEvent& event)
{
	int row = m_mnuItemCoords.x;
	int col = m_mnuItemCoords.y;

	wxString strValue;
	GetCellValueForCutCopy(row, col, strValue);

	wxASSERT(!strValue.IsEmpty());
	m_strCopyPasteBuf = strValue;

	wxString strError;
	OvDataContainer* pDataContainer = m_pParentDlg->GetDataContainer();
	wxASSERT(pDataContainer);

	if(pDataContainer->SetNewValue(row, col, "", strError))
	{
		UpdateCellValue(row, col);
		m_pParentDlg->SetEditValue(row, col, "", true);
	}
}


void OpVarSetupGridCtrl::OnMnuCopy(wxCommandEvent& event)
{
	int row = m_mnuItemCoords.x;
	int col = m_mnuItemCoords.y;

	wxString strValue;
	GetCellValueForCutCopy(row, col, strValue);

	wxASSERT(!strValue.IsEmpty());
	m_strCopyPasteBuf = strValue;
}


void OpVarSetupGridCtrl::OnMnuPaste(wxCommandEvent& event)
{
	wxASSERT(!m_strCopyPasteBuf.IsEmpty());

	int row = m_mnuItemCoords.x;
	int col = m_mnuItemCoords.y;

	wxString strValue;
	GetCellValueForCutCopy(row, col, strValue);

	// First check to see if it was changed
	if(0 == strValue.Cmp(m_strCopyPasteBuf))
	{
		return;
	}

	wxString strError;
	OvDataContainer* pDataContainer = m_pParentDlg->GetDataContainer();
	wxASSERT(pDataContainer);

	if(pDataContainer->SetNewValue(row, col, m_strCopyPasteBuf.c_str(), strError))
	{
		UpdateCellValue(row, col);
		m_pParentDlg->SetEditValue(row, col, m_strCopyPasteBuf.c_str(), true);
	}
}


void OpVarSetupGridCtrl::OnMnuValDirection(wxCommandEvent& event)
{
	OvDataContainer* pDataContainer = m_pParentDlg->GetDataContainer();
	wxASSERT(pDataContainer);
	wxASSERT(m_mnuItemCoords.y == ke_Direction);
	wxASSERT(!m_pParentDlg->IsProductionMode());

	OvRow* pRow = pDataContainer->GetRow(m_mnuItemCoords.x);
	pRow->SetDirection(event.GetId() == ke_mnu_OpVar_valInp  ?  0 : 1);

	UpdateCellValue(m_mnuItemCoords.x, ke_Direction);
}


void OpVarSetupGridCtrl::OnMnuValUserMode(wxCommandEvent& event)
{
	OvDataContainer* pDataContainer = m_pParentDlg->GetDataContainer();
	wxASSERT(pDataContainer);
	wxASSERT(m_mnuItemCoords.y == ke_UserMode);
	wxASSERT(!m_pParentDlg->IsProductionMode());

	OvRow* pRow = pDataContainer->GetRow(m_mnuItemCoords.x);
	pRow->SetUserMode(event.GetId() == ke_mnu_OpVar_valProd  ?  0 : 1);

	UpdateCellValue(m_mnuItemCoords.x, ke_UserMode);
}



///////////////////////////////////////////////////////////////////////////////////
//  OvDataContainer

const char* OvRow::ms_szEMPTY = "";


OvRow::OvRow()
  : m_ioDirection(0)
  , m_usrMode(0)
  , m_internal(0)
  , m_pOrgRow(NULL)
{
}


OvRow::OvRow(OpVarStruct* pOpVal)
  : m_strName(pOpVal->name)
  , m_strValueExpression(pOpVal->value_expression)
  , m_strComment(pOpVal->comment)
  , m_ioDirection(pOpVal->direction)
  , m_usrMode(pOpVal->mode)
  , m_internal(pOpVal->internal)
  , m_pOrgRow(pOpVal)
{
}


void OvRow::ClearOpVarElement(OpVarStruct* pOpVal, bool bResetToNull)
{
	if(pOpVal)
	{
		ClearOpVarTextField(pOpVal->name);
		ClearOpVarTextField(pOpVal->value_expression);
		ClearOpVarTextField(pOpVal->value_value);
		ClearOpVarTextField(pOpVal->value_multivalue);
		ClearOpVarTextField(pOpVal->value_multirange);
		ClearOpVarTextField(pOpVal->comment);

		if(bResetToNull)
		{
			pOpVal->name = (char*)ms_szEMPTY;
			pOpVal->value_expression = (char*)ms_szEMPTY;
			pOpVal->value_value = (char*)ms_szEMPTY;
			pOpVal->value_multivalue = (char*)ms_szEMPTY;
			pOpVal->value_multirange = (char*)ms_szEMPTY;
			pOpVal->comment = (char*)ms_szEMPTY;
			pOpVal->direction = 0;
			pOpVal->mode = 0;
			pOpVal->internal = 0;
		}
	}
}


void OvRow::Clear()
{
	if(m_pOrgRow)
	{
		ClearOpVarElement(m_pOrgRow, false);

		// Can not delete m_pOrgRow here. Instead the whole array should be deleted
		// in OvDataContainer m_pbufOrignalValues;
		m_pOrgRow = NULL;
	}
}


bool OvRow::IsChanged() const
{
	return (m_pOrgRow == NULL
			|| 0 != m_strName.Cmp(m_pOrgRow->name)
			|| 0 != m_strValueExpression.Cmp(m_pOrgRow->value_expression)
			|| 0 != m_strComment.Cmp(m_pOrgRow->comment)
			|| m_ioDirection != m_pOrgRow->direction
//  		|| m_internal == m_pOrgRow->internal		   // ??
			|| m_usrMode != m_pOrgRow->mode);
}


void OvRow::Save(OpVarStruct* pOpVal) const
{
	pOpVal->name			 = (char*)m_strName.c_str();
	pOpVal->value_expression = (char*)(m_strValueExpression.IsEmpty() ? ms_szEMPTY : m_strValueExpression.c_str());
	pOpVal->value_value 	 = (char*)ms_szEMPTY;
	pOpVal->value_multivalue = (char*)ms_szEMPTY;
	pOpVal->value_multirange = (char*)ms_szEMPTY;
	pOpVal->comment 		 = (char*)(m_strComment.IsEmpty() ? ms_szEMPTY : m_strComment.c_str());
	pOpVal->direction   	 = m_ioDirection;
	pOpVal->mode			 = m_usrMode;
	pOpVal->internal		 = m_internal;
}


const char* OvRow::GetContent(teDisplayMode mode)  const
{
	if(mode == ke_ExpressionMode)
	{
		return m_strValueExpression.c_str();
	}

	// If newly inserted parameter or value was changed
	if(m_pOrgRow == NULL  ||   0 != m_strValueExpression.Cmp(m_pOrgRow->value_expression))
	{
		return "???";
	}

	switch(mode)
	{
		case ke_ValueNode:   return m_pOrgRow->value_value;
		case ke_Multivalue:  return m_pOrgRow->value_multivalue;
		case ke_Multirange:  return m_pOrgRow->value_multirange;

		// only for the sake of not getting compillation warning
		default:			 return ms_szEMPTY;
	}

	return ms_szEMPTY;
}


const char* OvRow::GetDirectionTxt() const
{
	return (m_ioDirection == 0    ?   "Input" : "Output");
}


const char* OvRow::GetUserModeTxt() const
{
	return (m_usrMode == 0    ?    "Production" : "Engineering");
}


void OvDataContainer::Clear()
{
	int n = m_arrpOvRows.GetCount();
	while(n--)
	{
		wxASSERT(m_arrpOvRows[n]);
		delete m_arrpOvRows[n];
	}
	m_arrpOvRows.Clear();

	if(m_pbufOrignalValues)
	{
		delete[] m_pbufOrignalValues;
		m_pbufOrignalValues = NULL;
	}
}


bool OvDataContainer::InitData(wxString& strError)
{
	// Reset old data if any exists
	Clear();
	strError.Empty();

	ProgramControl* program = TesterObjects::getProgram();

	int nRows = program->getNumOpVars();
	m_pbufOrignalValues = program->getOpVarList();

	if(m_pbufOrignalValues)
	{
		OpVarStruct* pOpVal = m_pbufOrignalValues;
		for(int row = 0;   row < nRows;   ++row)
		{
			if(pOpVal->name   &&   *pOpVal->name
			   &&  0 != strcmp(pOpVal->name, "EMPTY_OPVAR_EXPR_ROW"))  // <--can have been set from original optool's dialog
			{
				m_arrpOvRows.Add(new OvRow(pOpVal));
			}
			++pOpVal;
		}
	}

	return true;
}


bool OvDataContainer::SaveData(wxString& strError)
{
	ProgramControl* program = TesterObjects::getProgram();

	strError.Empty();

	// Prepare data buffer
	int row, nRows = m_arrpOvRows.GetCount();

	if(nRows)
	{
		OpVarStruct* bufOpVars = new OpVarStruct[nRows];

		OpVarStruct* pOpVar = bufOpVars;

		for(row = 0;   row < nRows;   ++row)
		{
			m_arrpOvRows[row]->Save(pOpVar++); //, ptrData);
		}

		EVXAStatus evxaStatus = program->setOpVarList(bufOpVars, nRows);

		delete[] bufOpVars;

		if(evxaStatus != EVXA::OK)
		{
			strError  = "Error saving operation variables:\n";
			strError += program->getStatusBuffer();
			return false;
		}
	}

	return true;
}



bool OvDataContainer::IsChanged()
{
	size_t n = m_arrpOvRows.GetCount();

	while(n--)
	{
		if(m_arrpOvRows[n]->IsChanged())
		{
			return true;
		}
	}

	return false;
}


OvRow* OvDataContainer::FindRow(const char* szName)
{
	wxASSERT(szName);
	if(*szName)
	{
		size_t n = GetRowsNmb();
		while(n--)
		{
			if(0 == wxStricmp(m_arrpOvRows[n]->GetName(), szName))
			   return m_arrpOvRows[n];
		}
	}
	return NULL;
}


bool OvDataContainer::SetNewValue(const int row, const int col,
								  const char* szValue, wxString& strError)
{
	wxASSERT(szValue);

	strError.Empty();

	OvRow* pRow;
	int idValue = -1;

	// First perform error checking (and do some standardization):
	switch(col)
	{
		case ke_Parameter:  if(*szValue == '\0')
							{
								strError = "Please enter non-empty parameter name";
								return false;
							}

							// Check for duplicate names
							pRow = FindRow(szValue);
							if(pRow   &&   pRow != GetRow(row))
							{
								strError  = "Parameter with the name \"";
								strError += szValue;
								strError += "\" already exists. Please choose different name";
								return false;
							}

#if CHECK_FOR_VALID_PARAMETER_NAME
							// Check the name to comply with [_a-zA-Z](_a-zA-Z0-9)
							{
								const char* ptr = szValue;
								if(isalpha(*ptr)   ||   *ptr == '_')
								{
									while(*(++ptr))
									{
										if(!isalnum(*ptr)   &&   *ptr != '_')
										{
											break;
										}
									}
								}

								if(*ptr)  // then name is not ok
								{
									strError  = "Name must be of the form [_a-zA-Z](_a-zA-Z0-9)*";
									return false;
								}
							}
#endif
							break;

		case ke_Content:
							#if DISALLOW_EMPTY_CONTENT
								if(*szValue == '\0')
								{
									strError = "Please enter non-empty value";
									return false;
								}
								else
							#endif

							if(0 == wxStricmp(szValue, "TRUE"))
								szValue = "TRUE";
							else if(0 == wxStricmp(szValue, "FALSE"))
								szValue = "FALSE";
							break;

		case ke_Direction:  if(0 == wxStricmp(szValue, "Input"))
								idValue = 0;
							else if(0 == wxStricmp(szValue, "Output"))
								idValue = 1;
							else
							{
								strError = "Please enter either \"Input\" or \"Output\"";
								return false;
							}
							break;

		case ke_UserMode:   if(0 == wxStricmp(szValue, "Production"))
								idValue = 0;
							else if(0 == wxStricmp(szValue, "Engineering"))
								idValue = 1;
							else
							{
								strError = "Please enter either \"Production\" or \"Engineering\"";
								return false;
							}
							break;

		case ke_Comment:
		default:	;  // No restrictions
	}

	pRow = GetRow(row);
	if(pRow == NULL)   // i.e. new row
	{
		pRow = new OvRow();
		m_arrpOvRows.Add(pRow);
	}
	switch(col)
	{
		case ke_Parameter: pRow->SetName(szValue);
						   break;
		case ke_Content:   pRow->SetContent(szValue);
						   break;
		case ke_Direction: pRow->SetDirection(idValue);
						   break;
		case ke_UserMode:  pRow->SetUserMode(idValue);
						   break;
		case ke_Comment:   pRow->SetComment(szValue);
						   break;
		default:		   wxASSERT(false);; // Should never get here  (keep ";;" for release mode)
	}

	return true;
}


OvRow* OvDataContainer::InsertRow(const int beforeRow, const char* szName)
{
	wxASSERT(beforeRow <= (int)m_arrpOvRows.GetCount());

	OvRow* pRow = new OvRow();
	pRow->SetName(szName);

	if(0 <= beforeRow   &&   beforeRow < (int)m_arrpOvRows.GetCount())
		m_arrpOvRows.Insert(pRow, beforeRow);
	else
		m_arrpOvRows.Add(pRow);

	return NULL;
}

void OvDataContainer::DeleteRow(const int row)
{
	if(0 <= row   &&   row < (int)m_arrpOvRows.GetCount())
	{
		wxASSERT(m_arrpOvRows[row]);
		delete m_arrpOvRows[row];
		m_arrpOvRows.RemoveAt(row);
	}
}



