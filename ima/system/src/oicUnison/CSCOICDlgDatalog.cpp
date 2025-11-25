#include <wx/wxprec.h>

#ifndef WX_PRECOMP
	#include <wx/wx.h>
#endif

#include <wx/statline.h>

#include "ltxprint.hxx"
#include "CSCOICTesterObjects.h"
#include "CSCOICDlgDatalog.h"
#include <boost/algorithm/string/predicate.hpp>


static const char* g_szEmpty	 = "";
static const char* g_szImmediate = "Immediate";
static const char* g_szBuffered  = "Buffered";




static const char* g_szExprEnaDlogOn		= "Dlog:FilterOn";
static const char* g_szExprEnaDlogFailsOnly = "Dlog:FailOnly";
static const char* g_szExprEnaDlogOff   	= "Dlog:FilterOff";
static const char* g_szExprEnaDefault   	= "(Default)";



static const char* g_szFileFreqSession  	= "DlogFreq:Session";
static const char* g_szFileFreqLot  		= "DlogFreq:Lot";
static const char* g_szFileFreqSubLot   	= "DlogFreq:SubLot";
static const char* g_szFileFreqWafer		= "DlogFreq:Wafer";


//static const char* g_szDefaultMode = g_szImmediate;
//static const char* g_szDefaultFileFreq = g_szFileFreqLot;
static const char* g_szDefaultDlogFile = "${LTXHOME}/testers/${LTX_TESTER}/dlog/${ObjName}_${LotId}_${SublotId}_${WaferId}_${DlogSetupTime}";


//static const char* g_szDefaultSampFreq   = "1";

static const int   g_nDlogs = 10;

static const int   DL_EXP_COL  = 0;
static const int   DL_IMM_COL  = 1;
static const int   DL_BUFF_COL = 2;


// GUI IDs
enum
{
	ke_ID_dlgDlog =7400,
	ke_ID_gridDlog,
	ke_ID_post_create,
	ke_ID_btn_Apply,
	ke_ID_edt_Text,
	ke_ID_cmbDisplayMode,
	ke_ID_cbMultisite,
	ke_ID_cbExtended,
	ke_ID_cbAllSegments,
	ke_ID_cbSummary,
	ke_ID_cbOutpDevInfo,
	ke_ID_cbAllTestDescInfo,
	ke_ID_cbApplyScaling,
	ke_ID_edtFailCount,
	ke_ID_edtScanCount,
	ke_mnuMeth_Find,
	ke_mnu_Clear,
	ke_mnuMode_Immed,
	ke_mnuMode_Buff,
	ke_mnuEnExp_On,
	ke_mnuEnExp_FO,
	ke_mnuEnExp_Off,
	ke_mnuEnExp_Def,
	ke_mnuFlFrq_Session,
	ke_mnuFlFrq_Lot,
	ke_mnuFlFrq_SubLot,
	ke_mnuFlFrq_Wafer,
	ke_mnuFile_Def,
	ke_mnuFile_Brws,
	ke_mnuPrn_Find,
	ke_mnuPrn_EOF,
	ke_mnuPrn_None,
	ke_mnuDView_New,
	ke_mnuDView_Def,
	ke_mnuDView_Select,
	ke_mnuSkt_Set,
	ke_mnuSkt_Path,
	ke_last,
};


static const int dlogGRID_INITIAL_WIDTH  = 300; //830;
static const int dlogGRID_INITIAL_HEIGHT = 150; //340;

wxPoint  DlgDatalogSetup::ms_WndPosition = wxDefaultPosition;
wxSize   DlgDatalogSetup::ms_WndSize(800, 600);


int GetPrintersList(wxArrayString& sarrPrinters, int* pndxDefaultPrinter)
{
	char** pszPrinters;
	int defPrinterPos = -1;

	// Pre-initialization
	sarrPrinters.Empty();
	if(pndxDefaultPrinter)
		*pndxDefaultPrinter = -1;

	int nmbPrinters = ltxprint_printers(&pszPrinters, &defPrinterPos);

	for(int i = 0;   i < nmbPrinters;   ++i)
	{
		if(pndxDefaultPrinter  &&  i + 1 == defPrinterPos)
			*pndxDefaultPrinter = sarrPrinters.GetCount();

		sarrPrinters.Add(pszPrinters[i]);
	}

	return sarrPrinters.GetCount();
}


const char* GetCleanName(const char* szName)
{
	static char buffer[1024];

	char* pBuf = buffer;
	const char* p = szName;

	if(*p == '\'')
		++p;

	while(*p)
	{
		if(*p == '#'  ||   *p == '\'')
			break;

		*pBuf++ = *p++;
	}
	*pBuf = '\0';

	return buffer;
}


EV_IO_FLUSH GetPrinterFlush(const char* szCombinedName)
{
	const char* ptr = strchr(szCombinedName, '#');

	if(ptr && *ptr)
	{
		++ptr;
		if(0 == strncasecmp(ptr, "End of test", sizeof("End of test")-1))
			return EV_IO_FLUSH_TEST;
		else if(0 == strncasecmp(ptr, "None", sizeof("None")-1))
			return EV_IO_FLUSH_DUT;
//  	else if(0 == strncmp(ptr, "End Of Wafer", sizeof("End Of Wafer")-1))
//  		return EV_IO_FLUSH_WAFER;
	}

	return EV_IO_FLUSH_END;
}



IMPLEMENT_CLASS(DlgDatalogSetup, wxDialog)
BEGIN_EVENT_TABLE(DlgDatalogSetup, wxDialog)
	EVT_CLOSE(DlgDatalogSetup::OnClose)
	EVT_TEXT_ENTER(ke_ID_edt_Text,  	  DlgDatalogSetup::OnTextEnter)
	EVT_CHOICE(ke_ID_cmbDisplayMode,	  DlgDatalogSetup::OnDisplayModeChange)
	EVT_CHECKBOX(ke_ID_cbMultisite, 	  DlgDatalogSetup::OnOptionChange)
	EVT_CHECKBOX(ke_ID_cbExtended,  	  DlgDatalogSetup::OnOptionChange)
	EVT_CHECKBOX(ke_ID_cbAllSegments,     DlgDatalogSetup::OnOptionChange)
	EVT_CHECKBOX(ke_ID_cbSummary,   	  DlgDatalogSetup::OnOptionChange)
	EVT_CHECKBOX(ke_ID_cbOutpDevInfo,     DlgDatalogSetup::OnOptionChange)
	EVT_CHECKBOX(ke_ID_cbAllTestDescInfo, DlgDatalogSetup::OnOptionChange)
	EVT_CHECKBOX(ke_ID_cbApplyScaling,    DlgDatalogSetup::OnOptionChange)
	EVT_TEXT(ke_ID_edtFailCount,		  DlgDatalogSetup::OnOptionChange)
	EVT_TEXT(ke_ID_edtScanCount,		  DlgDatalogSetup::OnOptionChange)
	EVT_BUTTON(wxID_OK, 				  DlgDatalogSetup::OnBtnOk)
	EVT_BUTTON(wxID_CANCEL, 			  DlgDatalogSetup::OnBtnDismiss)
	EVT_BUTTON(ke_ID_btn_Apply, 		  DlgDatalogSetup::OnBtnApply)
END_EVENT_TABLE()


DlgDatalogSetup::DlgDatalogSetup(wxWindow* pParent, int userMode)
   : wxDialog(pParent, ke_ID_dlgDlog, "Setup Datalog",
			  DlgDatalogSetup::ms_WndPosition, DlgDatalogSetup::ms_WndSize,
			  +wxDEFAULT_DIALOG_STYLE | wxDEFAULT_FRAME_STYLE)
   , m_pbtnApply(NULL)
   , m_pbtnOk(NULL)
   , m_userMode(userMode)
   , m_editingCell(-1, -1)
   , m_bChanged(false)
{
	wxWindow* parent = this;

	wxBoxSizer* pszrMain = new wxBoxSizer(wxVERTICAL);

	wxString strError;

	if(InitData(strError))
	{
		wxBoxSizer* pszrEditCtrl = new wxBoxSizer(wxHORIZONTAL);

//  	m_edtValue = new wxTextCtrl(parent, ke_ID_edt_Text, "", wxDefaultPosition, wxSize(640, -1), wxTE_PROCESS_ENTER); // | wxTE_PROCESS_TAB);
		m_edtValue = new wxTextCtrl(parent, ke_ID_edt_Text, "", wxDefaultPosition, wxSize(100, -1), wxTE_PROCESS_ENTER); // | wxTE_PROCESS_TAB);
		pszrEditCtrl->Add(m_edtValue, 1, +wxEXPAND|wxALL, 5);  //wxALIGN_LEFT|wxALL, 5);

		wxStaticText* pTxtStatic = new wxStaticText(parent, -1, "Display:", wxDefaultPosition, wxSize(70, -1), wxALIGN_RIGHT);
		pszrEditCtrl->Add(pTxtStatic, 0, +wxALIGN_LEFT|wxALL, 5);

		wxString sarrDispTypes[4] = { "Expression", "Value" };
		m_cmbDisplayMode = new wxChoice(parent, ke_ID_cmbDisplayMode, wxDefaultPosition, wxSize(100, -1), 2, sarrDispTypes);
		m_cmbDisplayMode->SetSelection(ke_dlogModeExpression);
		pszrEditCtrl->Add(m_cmbDisplayMode, 0, +wxALIGN_LEFT|wxALL, 5);

		pszrMain->Add(pszrEditCtrl, 0, +wxEXPAND|wxALL, 5);  // wxALIGN_LEFT, 5);

		// Create spreadsheet
		m_pDlogGridCtrl = new DatalogSetupGridCtrl(this);
		pszrMain->Add(m_pDlogGridCtrl, 1, +wxEXPAND|wxALL, 5);  // wxALIGN_CENTER|wxALL, 5);

		wxStaticBox* pstbOptions = new wxStaticBox(parent, -1, "Options");
		wxStaticBoxSizer* pszrOptions = new wxStaticBoxSizer(pstbOptions, wxHORIZONTAL);

		wxBoxSizer* pszrOptLCol = new wxBoxSizer(wxVERTICAL);
		wxSize optStdSize(300, -1);

//  	m_cbMultisite = new wxCheckBox(parent, ke_ID_cbMultisite, "Output Multisite results in columns",
//  											  wxDefaultPosition, optStdSize, 0);
//  	pszrOptLCol->Add(m_cbMultisite, 0, wxALIGN_LEFT|wxALL, 5);

//  	m_cbExtended = new wxCheckBox(parent, ke_ID_cbExtended, "Output Extended Data",
//  											  wxDefaultPosition, optStdSize, 0);
//  	pszrOptLCol->Add(m_cbExtended, 0, wxALIGN_LEFT|wxALL, 5);

//  	m_cbAllSegments = new wxCheckBox(parent, ke_ID_cbAllSegments, "Output data for all segments",
//  											  wxDefaultPosition, optStdSize, 0);
//  	pszrOptLCol->Add(m_cbAllSegments, 0, wxALIGN_LEFT|wxALL, 5);

		m_cbSummary = new wxCheckBox(parent, ke_ID_cbSummary, "Collect test summary information",
												  wxDefaultPosition, optStdSize, 0);
		pszrOptLCol->Add(m_cbSummary, 0, +wxALIGN_LEFT|wxALL, 5);

//  	m_cbOutpDevInfo = new wxCheckBox(parent, ke_ID_cbOutpDevInfo, "Always output device information",
//  											  wxDefaultPosition, optStdSize, 0);
//  	pszrOptLCol->Add(m_cbOutpDevInfo, 0, wxALIGN_LEFT|wxALL, 5);

//  	m_cbAllTestDescInfo = new wxCheckBox(parent, ke_ID_cbAllTestDescInfo, "Always append object information to test text",
//  											  wxDefaultPosition, optStdSize, 0);
//  	pszrOptLCol->Add(m_cbAllTestDescInfo, 0, wxALIGN_LEFT|wxALL, 5);

//  	m_cbApplyScaling = new wxCheckBox(parent, ke_ID_cbApplyScaling, "Apply uniform scaling to parametric test records",
//  											  wxDefaultPosition, optStdSize, 0);
//  	pszrOptLCol->Add(m_cbApplyScaling, 0, wxALIGN_LEFT|wxALL, 5);

		pszrOptions->Add(pszrOptLCol, 0, +wxALIGN_LEFT|wxALL, 5);


//  	pszrOptions->AddSpacer(100);
		pszrOptions->Add(20, 20, 1, +wxEXPAND|wxALL, 0);


		wxBoxSizer* pszrOptMCol = new wxBoxSizer(wxVERTICAL);

		wxBoxSizer* pszrOptRCol = new wxBoxSizer(wxVERTICAL);

		wxBoxSizer* pszrOptFailCount = new wxBoxSizer(wxHORIZONTAL);

		pTxtStatic = new wxStaticText(parent, -1, "Functional Fail Count:", wxDefaultPosition, wxDefaultSize, wxALIGN_RIGHT);
		pszrOptFailCount->Add(pTxtStatic, 0, +wxALIGN_LEFT|wxALL, 5);

		m_edtFailCount = new wxTextCtrl(parent, ke_ID_edtFailCount, "", wxDefaultPosition, wxSize(100, -1), 0);
		pszrOptFailCount->Add(m_edtFailCount, 0, +wxALIGN_LEFT|wxALL, 5);

		pszrOptMCol->Add(pszrOptFailCount, 0, wxALIGN_LEFT, 5);
		pszrOptions->Add(pszrOptMCol, 0, +wxALIGN_LEFT|wxALL, 5);

		wxBoxSizer* pszrOptScanCount = new wxBoxSizer(wxHORIZONTAL);

		pTxtStatic = new wxStaticText(parent, -1, "Scan Fail Count:", wxDefaultPosition, wxDefaultSize, wxALIGN_RIGHT);
		pszrOptScanCount->Add(pTxtStatic, 0, +wxALIGN_LEFT|wxALL, 5);

		m_edtScanCount = new wxTextCtrl(parent, ke_ID_edtScanCount, "", wxDefaultPosition, wxSize(100, -1), 0);
		pszrOptScanCount->Add(m_edtScanCount, 0, +wxALIGN_LEFT|wxALL, 5);

		pszrOptRCol->Add(pszrOptScanCount, 0, wxALIGN_LEFT, 5);
		pszrOptions->Add(pszrOptRCol, 0, +wxALIGN_LEFT|wxALL, 5);

//  	pszrOptions->AddSpacer(140);
		pszrOptions->Add(20, 20, 1, +wxEXPAND|wxALL, 0);

		pszrMain->Add(pszrOptions, 0, +wxEXPAND|wxALL, 5);  // wxALIGN_LEFT|wxALL, 5);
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

		UpdateGuiState(false);

		m_bChanged = false;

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


bool DlgDatalogSetup::InitData(wxString& strError)
{
	return m_dataContainer.InitData(strError);
}


void DlgDatalogSetup::UpdateGuiState(bool bUpdateGrid)
{
	if(bUpdateGrid)
		m_pDlogGridCtrl->Update();

//  m_cbMultisite->SetValue(	  m_dataContainer.GetOptionBool(ke_Multisite));
//  m_cbExtended->SetValue( 	  m_dataContainer.GetOptionBool(ke_Extended));
//  m_cbAllSegments->SetValue(    m_dataContainer.GetOptionBool(ke_AllSegments));
	m_cbSummary->SetValue(  	  m_dataContainer.GetOptionBool(ke_Summary));
//  m_cbOutpDevInfo->SetValue(    m_dataContainer.GetOptionBool(ke_OutpDevInfo));
//  m_cbAllTestDescInfo->SetValue(m_dataContainer.GetOptionBool(ke_AllTestDescInfo));
//  m_cbApplyScaling->SetValue(   m_dataContainer.GetOptionBool(ke_ApplyScaling));

	m_edtFailCount->SetValue(m_dataContainer.GetFailCount());
	m_edtScanCount->SetValue(m_dataContainer.GetScanCount());
}


void DlgDatalogSetup::UpdateButtonsState()
{
	if(!m_bChanged)
		m_bChanged = m_dataContainer.IsChanged();

	if(m_pbtnApply)
		m_pbtnApply->Enable(m_bChanged);
}


bool DlgDatalogSetup::IsRdOnly(const int row, const int col) const
{
	if(row == ke_RowDlogMethod)
		return false;

	if(row == ke_RowDestinationStart)
		return true;

	if(row == ke_RowPrimaryFile || row == ke_RowPrinterDest || row == ke_RowDataviewerDest || row == ke_RowSocketDest)
	{
		ProgramControl* program = TesterObjects::getProgram();
		int which = row == ke_RowPrinterDest ? 101 : row == ke_RowDataviewerDest ? 102 : row == ke_RowSocketDest ? 103 : 100;
		const char* str = program->getDatalogString(col, which, 0);
		if (str != NULL && strcmp(str, "disabled") == 0)
		{
			m_edtValue->SetValue("");
			return true;
		}
	}

    const DlogColumn* pDlog = m_dataContainer.GetDlog(col);
	if(pDlog->IsEmpty())
	    return true;
	return false;
}


bool DlgDatalogSetup::NeedToSaveChanges()
{
	SaveFromGuiToDataContainer();

	if(m_dataContainer.IsChanged())
	{
		return (wxNO == ::wxMessageBox("Do you want to discard changes made?",
										"Changes detected", +wxYES_NO | wxICON_QUESTION, this));
	}
	return false;
}


void DlgDatalogSetup::SaveFromGuiToDataContainer()
{
//  m_dataContainer.SetOptionBool(ke_Multisite, 	  m_cbMultisite->GetValue());
//  m_dataContainer.SetOptionBool(ke_Extended,  	  m_cbExtended->GetValue());
//  m_dataContainer.SetOptionBool(ke_AllSegments,     m_cbAllSegments->GetValue());
	m_dataContainer.SetOptionBool(ke_Summary,   	  m_cbSummary->GetValue());
//  m_dataContainer.SetOptionBool(ke_OutpDevInfo,     m_cbOutpDevInfo->GetValue());
//  m_dataContainer.SetOptionBool(ke_AllTestDescInfo, m_cbAllTestDescInfo->GetValue());
//  m_dataContainer.SetOptionBool(ke_ApplyScaling,    m_cbApplyScaling->GetValue());

	m_dataContainer.SetFailCount(m_edtFailCount->GetValue());
	m_dataContainer.SetScanCount(m_edtScanCount->GetValue());
}


bool DlgDatalogSetup::SaveData()
{
	wxString strError;
	size_t i, n;

	SaveFromGuiToDataContainer();

	ArrayOfDlogColumns arrFailedDlogs;
	if(!m_dataContainer.CheckForDlogDestinationsConsistency(arrFailedDlogs))
	{
		strError = "No destinations are defined for \n";

		n = arrFailedDlogs.GetCount();
		for(i = 0;   i < n;   ++i)
		{
			strError += wxString::Format("\n	Dlog%d", arrFailedDlogs[i]->GetNdx());
		}

		strError += "\n\nCommit changes anyway?";

		if(wxNO == ::wxMessageBox(strError, "Missing Destinations", +wxYES_NO | wxICON_QUESTION, this))
		{
			// Mark all dlogs without destination as empty (not set)
			for(i = 0;   i < n;   ++i)
			{
				arrFailedDlogs[i]->Empty();
			}
		}
	}

	strError.Empty();

	bool bRetValue = m_dataContainer.SaveData(strError);

	if(!strError.IsEmpty())
	{
		strError = "An error occured during the following operqtions:\n\n" + strError;

		// Needs to be replaced by better dialog, since 'strError' may contain long text
		::wxMessageBox(strError, "Error saving data", +wxOK | wxICON_INFORMATION, this);
	}

	return bRetValue;
}


void DlgDatalogSetup::SetEditValue(const int row, const int col, const char* szText, bool bChangeFocus)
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


void DlgDatalogSetup::SaveLayout()
{
	ms_WndPosition = GetPosition();
	ms_WndSize = GetSize();
}


void DlgDatalogSetup::OnClose(wxCloseEvent& event)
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


void DlgDatalogSetup::OnBtnOk(wxCommandEvent& event)
{
	// Check for changes and save
	if(m_dataContainer.IsChanged())
		SaveData();

	SaveLayout();
	EndModal(wxID_OK);
}


void DlgDatalogSetup::OnBtnApply(wxCommandEvent& event)
{
	if(SaveData())
	{
		wxString strError;
		if(!m_dataContainer.UpdateData(strError))
		{
			::wxMessageBox(strError, "Error loading data from evxa", +wxOK | wxICON_ERROR, this);
		}
		else
		{
			m_bChanged = false;
			UpdateGuiState(true);
			UpdateButtonsState();
		}
	}
}


void DlgDatalogSetup::OnBtnDismiss(wxCommandEvent& event)
{
	if(!NeedToSaveChanges())
	{
		SaveLayout();
		EndModal(wxID_CANCEL);
	}
}


// Called when the user presses enter in expression value edit line
void DlgDatalogSetup::OnTextEnter(wxCommandEvent& event)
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
		m_pDlogGridCtrl->UpdateCellValue(m_editingCell.x, m_editingCell.y, false);
		m_pDlogGridCtrl->SetFocus();
		UpdateButtonsState();
	}
	else
	{
		::wxMessageBox(strError, "Invalid entry", +wxOK | wxICON_ERROR, this);
		m_edtValue->SetFocus();
	}
}


void DlgDatalogSetup::OnDisplayModeChange(wxCommandEvent& event)
{
	// Update contents column
	m_pDlogGridCtrl->Update();
}


////////////////////////////////////////////////////////////////////////////////////////////
//    m_pDlogGridCtrl

IMPLEMENT_CLASS(DatalogSetupGridCtrl, wxGrid)
BEGIN_EVENT_TABLE(DatalogSetupGridCtrl, wxGrid)
	EVT_MENU(ke_ID_post_create, DatalogSetupGridCtrl::OnPostCreate)
	EVT_GRID_SELECT_CELL(DatalogSetupGridCtrl::OnSelectCell)
	EVT_GRID_RANGE_SELECT(DatalogSetupGridCtrl::OnRangeSelect)
#if USE_IN_PLACE_CELL_EDITOR
//  EVT_GRID_EDITOR_SHOWN(DatalogSetupGridCtrl::OnCellEditorStart)
//  EVT_GRID_EDITOR_HIDDEN(DatalogSetupGridCtrl::OnCellEditorClose)
#endif
	EVT_GRID_CELL_RIGHT_CLICK(DatalogSetupGridCtrl::OnCellRightClick)
	EVT_GRID_CELL_LEFT_DCLICK(DatalogSetupGridCtrl::OnCellLeftDblClick)

	EVT_MENU(ke_mnu_Clear,  	 DatalogSetupGridCtrl::OnMnuClear)
	EVT_MENU(ke_mnuMeth_Find,    DatalogSetupGridCtrl::OnMnuMethFind)
	EVT_MENU(ke_mnuFile_Def,	 DatalogSetupGridCtrl::OnMnuFileDefault)
	EVT_MENU(ke_mnuFile_Brws,    DatalogSetupGridCtrl::OnMnuFileBrowse)
	EVT_MENU(ke_mnuPrn_Find,	 DatalogSetupGridCtrl::OnMnuPrinterFind)
	EVT_MENU(ke_mnuPrn_EOF, 	 DatalogSetupGridCtrl::OnMnuPrintEvtEOT)
	EVT_MENU(ke_mnuPrn_None,	 DatalogSetupGridCtrl::OnMnuPrintEvtNone)
	EVT_MENU(ke_mnuDView_New,    DatalogSetupGridCtrl::OnMnuDViewNew)
	EVT_MENU(ke_mnuDView_Def,    DatalogSetupGridCtrl::OnMnuDViewDefault)
	EVT_MENU(ke_mnuDView_Select, DatalogSetupGridCtrl::OnMnuDViewSelect)
	EVT_MENU(ke_mnuSkt_Set, 	 DatalogSetupGridCtrl::OnMnuSetSocket)
	EVT_MENU(ke_mnuSkt_Path,	 DatalogSetupGridCtrl::OnMnuSetSocketPath)
	EVT_MENU_RANGE(ke_mnuMode_Immed,	ke_mnuMode_Buff,   DatalogSetupGridCtrl::OnMnuSetMode)
	EVT_MENU_RANGE(ke_mnuEnExp_On,  	ke_mnuEnExp_Def,   DatalogSetupGridCtrl::OnMnuSetEnableExp)
	EVT_MENU_RANGE(ke_mnuFlFrq_Session, ke_mnuFlFrq_Wafer, DatalogSetupGridCtrl::OnMnuSetFileFreq)

END_EVENT_TABLE()


DatalogSetupGridCtrl::DatalogSetupGridCtrl(DlgDatalogSetup* pParentDlg)
   : wxGrid(pParentDlg, ke_ID_gridDlog, wxDefaultPosition,
						wxSize(dlogGRID_INITIAL_WIDTH, dlogGRID_INITIAL_HEIGHT),
						+wxWANTS_CHARS | wxSUNKEN_BORDER)
   , m_pParentDlg(pParentDlg)
   , m_clrDefBackground(wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOW))
   , m_clrDisabledBkgr(wxSystemSettings::GetColour(wxSYS_COLOUR_BTNFACE))
   , m_clrEnabledBkgr(wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOW))
   , m_mnuItemCoords(-1, -1)
{
	CreateGrid(ke_RowMax, g_nDlogs);

	SetLabelBackgroundColour(wxSystemSettings::GetColour(wxSYS_COLOUR_BTNFACE));
	SetDefaultCellBackgroundColour(wxSystemSettings::GetColour(wxSYS_COLOUR_BTNFACE));
	SetDefaultCellOverflow(true);

//  SetDefaultCellAlignment(wxALIGN_LEFT, wxALIGN_CENTER);
//  SetRowLabelAlignment(wxALIGN_LEFT, wxALIGN_CENTER);
	SetRowLabelSize(140);

	SetColLabelAlignment(wxALIGN_LEFT, wxALIGN_CENTER);

	int i;
	for(i = 0;   i < g_nDlogs;   ++i)
	{
		SetColSize(i, 200);
		SetColLabelValue(i, wxString::Format("Dlog%d", i));
	}

	SetRowLabelValue(ke_RowDlogMethod      , "Datalog Method");
	SetRowLabelValue(ke_RowDlogMode 	   , "Mode");
	SetRowLabelValue(ke_RowEnableExp	   , "Enable Expression");
	SetRowLabelValue(ke_RowSampleFreq      , "Sample Frequency");
	SetRowLabelValue(ke_RowTestID   	   , "Test ID Filter");
	SetRowLabelValue(ke_RowFileFreq 	   , "File Frequency");
	SetRowLabelValue(ke_RowDestinationStart, "Destinations");
	SetRowLabelValue(ke_RowPrimaryFile     , "    File");
	SetRowLabelValue(ke_RowPrinterDest     , "    Printer");
	SetRowLabelValue(ke_RowDataviewerDest  , "    DataViewer");
	SetRowLabelValue(ke_RowSocketDest      , "    Socket");


 // SPR 161384 Klocwork memory leak
	wxGridCellAttr* pAttr = NULL;
	for(i = 0;   i < ke_RowMax;   ++i)
	{
		// Make 'Destinations' row read only
		pAttr = new wxGridCellAttr();
		if(i == ke_RowDestinationStart)
			pAttr->SetBackgroundColour(wxSystemSettings::GetColour(wxSYS_COLOUR_BTNFACE));
		pAttr->SetReadOnly();
		pAttr->SetOverflow(false);

		SetRowAttr(i, pAttr);
	}

	SetCurrentCell(0,0);

	wxCommandEvent event(wxEVT_COMMAND_MENU_SELECTED, ke_ID_post_create);
	AddPendingEvent(event);
}


DatalogSetupGridCtrl::~DatalogSetupGridCtrl()
{
}


void DatalogSetupGridCtrl::Update()
{
	DlogColumn* pDlog;
	int col;

	for(col = 0;   col < g_nDlogs;   ++col)
	{
		pDlog = m_pParentDlg->GetDataContainer()->GetDlog(col);
		EnableColumn(col, !pDlog->IsEmpty());
	}

	SetCurrentCell(0,0);

	const char* szText = GetDlogCellText(0, 0, true);

	m_pParentDlg->SetEditValue(0, 0, szText, true);
}


bool DatalogSetupGridCtrl::IsColumnDisabled(const int col)
{
	return (m_clrDisabledBkgr == GetCellBackgroundColour(ke_RowDlogMode, col));
}


void DatalogSetupGridCtrl::EnableColumn(const int col, bool bEnable)
{
	if(bEnable)
	{
		for(int i = 0;   i < ke_RowMax;  ++i)
		{
			if(i == ke_RowDestinationStart)
			{
				SetCellBackgroundColour(i, col, m_clrDisabledBkgr);
				SetCellValue(i, col, "");
			}
			else if(i == ke_RowPrimaryFile || i == ke_RowPrinterDest || i == ke_RowDataviewerDest || i == ke_RowSocketDest)
			{
				ProgramControl* program = TesterObjects::getProgram();
				int which = i == ke_RowPrinterDest ? 101 : i == ke_RowDataviewerDest ? 102 : i == ke_RowSocketDest ? 103 : 100;
				const char* str = program->getDatalogString(col, which, 0);
				if (str != NULL && strcmp(str, "disabled") == 0)
				{
	 				wxString strError;
					SetCellBackgroundColour(i, col, m_clrDisabledBkgr);
					m_pParentDlg->GetDataContainer()->GetDlog(col)->SetValue(i, g_szEmpty, strError);
					SetCellValue(i, col, "");
				}
				else
				{
					SetCellBackgroundColour(i, col, m_clrEnabledBkgr);
					SetCellValue(i, col, GetDlogCellText(i, col, ke_dlogModeExpression == m_pParentDlg->GetDisplayMode()));
				}
			}
			else
			{
				SetCellBackgroundColour(i, col, m_clrEnabledBkgr);
				SetCellValue(i, col, GetDlogCellText(i, col, ke_dlogModeExpression == m_pParentDlg->GetDisplayMode()));
			}
		}
	}
	else
	{
		SetCellBackgroundColour(0, col, m_clrEnabledBkgr);
		SetCellValue(0, col, "");
		for(int i = 1;   i < ke_RowMax;  ++i)
		{
			SetCellBackgroundColour(i, col, m_clrDisabledBkgr);
			SetCellValue(i, col, "");
		}
	}
}


const char* DatalogSetupGridCtrl::GetDlogCellText(const int row, const int col, bool bExpressionMode) const
{
	wxASSERT(m_pParentDlg);
	wxASSERT(m_pParentDlg->GetDataContainer());

	DlogColumn* pDlog = m_pParentDlg->GetDataContainer()->GetDlog(col);

	if(pDlog->IsEmpty())
		return g_szEmpty;

	return pDlog->GetValue(row, bExpressionMode  ?  ke_dlogModeExpression : ke_dlogModeValue);
}


void DatalogSetupGridCtrl::UpdateCellValue(const int row, const int col, bool bUpdateEdtLine)
{
	const char* szValue = GetDlogCellText(row, col, ke_dlogModeExpression == m_pParentDlg->GetDisplayMode());
	SetCellValue(row, col, szValue);

	// Enable/Disable whole column if this is 'ke_RowDlogMethod' field
	if(row == ke_RowDlogMethod)
	{
		if(IsColumnDisabled(col))
		{
			if(*szValue)
			{
				EnableColumn(col, true);
			}
		}
		else if(*szValue == '\0')
		{
			EnableColumn(col, false);
		}
	}

	if(bUpdateEdtLine)
	{
		szValue = GetDlogCellText(row, col, true);
		m_pParentDlg->SetEditValue(row, col, szValue, true);
	}
}


bool DatalogSetupGridCtrl::SetNewValue(const int row, const int col, const char* szValue)
{
	wxString strError;

	bool bRet = m_pParentDlg->GetDataContainer()->SetNewValue(row, col, szValue, strError);

	if(!bRet)
	{
		::wxMessageBox(strError, "Error saving data", +wxOK | wxICON_ERROR, m_pParentDlg);
	}

	const char* ascii  = "UnisonDatalog:ASCII";
	const char* clientName = TesterObjects::getInstance()->getClientName();
	if ( row == ke_RowDlogMethod)
	{
		if (0 != strcmp(szValue, ascii) && 0 == strcmp(GetDlogCellText(ke_RowSocketDest, col, ke_dlogModeExpression), clientName))
		{
			m_pParentDlg->GetDataContainer()->SetNewValue(ke_RowSocketDest, col, g_szEmpty, strError);
		}
		else
			if (0 == strcmp(szValue, ascii))
			{
				m_pParentDlg->GetDataContainer()->SetNewValue(ke_RowSocketDest, col, clientName, strError);
			}

		UpdateCellValue(ke_RowSocketDest, col, true);
	}
	
	UpdateCellValue(row, col, true);
	return bRet;
}


void DatalogSetupGridCtrl::OnPostCreate(wxCommandEvent& event)
{
	DisableDragColMove();
	DisableDragGridSize();
	DisableDragRowSize();

	Update();
}


void DatalogSetupGridCtrl::OnRangeSelect(wxGridRangeSelectEvent& event)
{
	// Make safe from recursive call
	static bool bSkip = false;

	if(!bSkip  &&   event.GetTopRow() != event.GetBottomRow()
	   &&   event.GetLeftCol() != event.GetRightCol())
	{
		// Deselect selected region to disable selection
		bSkip = true;
		ClearSelection();
		bSkip = false;
	}
}


void DatalogSetupGridCtrl::OnSelectCell(wxGridEvent& event)
{
	wxASSERT(m_pParentDlg);

	int row = event.GetRow();
	int col = event.GetCol();

	const char* szText = GetDlogCellText(row, col, true);

	m_pParentDlg->SetEditValue(row, col, szText, false); //true);

	event.Skip();
}


void DatalogSetupGridCtrl::OnCellLeftDblClick(wxGridEvent& event)
{
	m_pParentDlg->SetFocusToValueEdtCtrl();
}


void DatalogSetupGridCtrl::OnCellRightClick (wxGridEvent& event)
{
	int row = event.GetRow();
	int col = event.GetCol();

	SetCurrentCell(row, col);
    
    if( m_clrDisabledBkgr == GetCellBackgroundColour(row, col)) return;

	wxMenu* pMenu = NULL;
	wxMenu* pSubMenu = NULL;

	switch(row)
	{
		case ke_RowDlogMethod:  	pMenu = new wxMenu("Datalog formatting Function Selection");
									pMenu->Append(ke_mnuMeth_Find, "Find",   "");
									pMenu->Append(ke_mnu_Clear,    "Clear",  "");
									break;

		case ke_RowDlogMode:		pMenu = new wxMenu("Datalog Mode");
									pMenu->Append(ke_mnuMode_Immed,  g_szImmediate,  "");
									pMenu->Append(ke_mnuMode_Buff,   g_szBuffered ,  "");
									break;

		case ke_RowEnableExp:   	pMenu = new wxMenu("Enable Expression");
									pMenu->Append(ke_mnuEnExp_On,  g_szExprEnaDlogOn,  "");
									pMenu->Append(ke_mnuEnExp_FO,  g_szExprEnaDlogFailsOnly,  "");
									pMenu->Append(ke_mnuEnExp_Off, g_szExprEnaDlogOff,  "");
									pMenu->Append(ke_mnuEnExp_Def, g_szExprEnaDefault,  "");
									break;

		case ke_RowFileFreq:		pMenu = new wxMenu("File Frequency");
									pMenu->Append(ke_mnuFlFrq_Session, g_szFileFreqSession,  "");
									pMenu->Append(ke_mnuFlFrq_Lot,     g_szFileFreqLot,  "");
									pMenu->Append(ke_mnuFlFrq_SubLot,  g_szFileFreqSubLot ,  "");
									pMenu->Append(ke_mnuFlFrq_Wafer,   g_szFileFreqWafer,  "");
									break;

		case ke_RowPrimaryFile: 	pMenu = new wxMenu("Output File");
									pMenu->Append(ke_mnuFile_Def,  "Default",  "");
									pMenu->Append(ke_mnuFile_Brws, "Browse...",  "");
									pMenu->Append(ke_mnu_Clear,    "Clear",  "");
									break;

		case ke_RowPrinterDest: 	pMenu = new wxMenu("Output Printer");
									pMenu->Append(ke_mnuPrn_Find,  "Printer...",  "");
									pMenu->Append(ke_mnu_Clear,    "Clear",    "");

									pSubMenu = new wxMenu("Print Event");
									pSubMenu->Append(ke_mnuPrn_EOF,  "End of test", "");
									pSubMenu->Append(ke_mnuPrn_None, "None",	 "");

									pMenu->AppendSubMenu(pSubMenu, "Print Event", "");
									break;

		case ke_RowDataviewerDest:  pMenu = new wxMenu("Output Dataviewer");
									pMenu->Append(ke_mnuDView_New,    "New...",  "");
									pMenu->Append(ke_mnuDView_Def,    "Default",  "");
									pMenu->Append(ke_mnuDView_Select, "Select...",  "");
									pMenu->Append(ke_mnu_Clear, 	  "Clear",  "");
									break;

		case ke_RowSocketDest:  	pMenu = new wxMenu("Output Socket");
									pMenu->Append(ke_mnuSkt_Set,   "Socket...",  "");
									pMenu->Append(ke_mnuSkt_Path,  "Socket Path",  "");
									pMenu->Append(ke_mnu_Clear,    "Clear",  "");
									break;

		default:	 // Do nothing
									return;
	}

	m_mnuItemCoords.x = row;
	m_mnuItemCoords.y = col;

	wxPoint pt = ScreenToClient(::wxGetMousePosition());
	PopupMenu(pMenu, pt.x, pt.y);

	delete pMenu;
}


void DatalogSetupGridCtrl::OnMnuClear(wxCommandEvent& event)
{
	SetNewValue(m_mnuItemCoords.x, m_mnuItemCoords.y, g_szEmpty);
}


void DatalogSetupGridCtrl::OnMnuMethFind(wxCommandEvent& event)
{
	wxASSERT(m_mnuItemCoords.x == ke_RowDlogMethod);

	wxString strRet = ::wxGetSingleChoice("Functions:", "Datalog Functions:",
										  m_pParentDlg->GetDataContainer()->GetSarrMethods(),
										  m_pParentDlg);
	if(!strRet.IsEmpty())
	{
		SetNewValue(m_mnuItemCoords.x, m_mnuItemCoords.y, strRet.c_str());
	}
}


void DatalogSetupGridCtrl::OnMnuSetMode(wxCommandEvent& event)
{
	wxASSERT(m_mnuItemCoords.x == ke_RowDlogMode);
	SetNewValue(m_mnuItemCoords.x, m_mnuItemCoords.y,
				(ke_mnuMode_Immed == event.GetId()   ?   g_szImmediate : g_szBuffered));
}


void DatalogSetupGridCtrl::OnMnuSetEnableExp(wxCommandEvent& event)
{
	wxASSERT(m_mnuItemCoords.x == ke_RowEnableExp);

	const char* szVal = NULL;
	switch(event.GetId())
	{
		case ke_mnuEnExp_On:	szVal = g_szExprEnaDlogOn;
								break;

		case ke_mnuEnExp_FO:	szVal = g_szExprEnaDlogFailsOnly;
								break;

		case ke_mnuEnExp_Off:   szVal = g_szExprEnaDlogOff;
								break;

		case ke_mnuEnExp_Def:   szVal = g_szExprEnaDefault;
								break;

		default:				wxASSERT(false);  return;
	}

	SetNewValue(m_mnuItemCoords.x, m_mnuItemCoords.y, szVal);
}


void DatalogSetupGridCtrl::OnMnuSetFileFreq(wxCommandEvent& event)
{
	wxASSERT(m_mnuItemCoords.x == ke_RowFileFreq);

	const char* szVal = NULL;
	switch(event.GetId())
	{
		case ke_mnuFlFrq_Session:   szVal = g_szFileFreqSession;
									break;

		case ke_mnuFlFrq_Lot:   	szVal = g_szFileFreqLot;
									break;

		case ke_mnuFlFrq_SubLot:	szVal = g_szFileFreqSubLot;
									break;

		case ke_mnuFlFrq_Wafer: 	szVal = g_szFileFreqWafer;
									break;

		default:					wxASSERT(false);  return;
	}

	SetNewValue(m_mnuItemCoords.x, m_mnuItemCoords.y, szVal);
}


void DatalogSetupGridCtrl::OnMnuFileDefault(wxCommandEvent& event)
{
	wxASSERT(m_mnuItemCoords.x == ke_RowPrimaryFile);

	const char* szMethod = GetDlogCellText(ke_RowDlogMethod, m_mnuItemCoords.y, true);
	const char* szExt = "dat";
	if(0 == strcmp(szMethod, "enVisionAscii_DL"))
	   szExt = "txt";
	else if(0 == strncmp(szMethod, "STDF", 4))
	   szExt = "std";
	else if(0 == strncmp(szMethod, "UnisonDatalog:ASCII", strlen("UnisonDatalog:ASCII")))
	   szExt = "txt";
	else if(0 == strncmp(szMethod, "UnisonDatalog:STDFV4", strlen("UnisonDatalog:STDFV4")))
	   szExt = "std";
	else if(0 == strncmp(szMethod, "LTXC_RITdb:File", strlen("LTXC_RITdb:File")))
	   szExt = "ritdb";

	wxString strDefFileName = wxString::Format("'%s.%s'", g_szDefaultDlogFile, szExt);

	SetNewValue(m_mnuItemCoords.x, m_mnuItemCoords.y, strDefFileName.c_str());
}


void DatalogSetupGridCtrl::OnMnuFileBrowse(wxCommandEvent& event)
{
	wxASSERT(m_mnuItemCoords.x == ke_RowPrimaryFile);

	wxString strFile = ::wxFileSelector("Select destination file:", "", "", "", "*", 0, m_pParentDlg);
	if(!strFile.IsEmpty())
	{
		SetNewValue(m_mnuItemCoords.x, m_mnuItemCoords.y, strFile.c_str());
	}
}


void DatalogSetupGridCtrl::OnMnuPrinterFind(wxCommandEvent& event)
{
	wxASSERT(m_mnuItemCoords.x == ke_RowPrinterDest);

	wxArrayString sarrPrinters;
	int ndxDefPrinter = 0;
	if(0 >= GetPrintersList(sarrPrinters, &ndxDefPrinter))
	{
		wxASSERT(false);
		return;
	}

	DlogColumn* pColumn = m_pParentDlg->GetDataContainer()->GetDlog(m_mnuItemCoords.y);
	wxString strCurrPrinter = ::GetCleanName(pColumn->GetValue(ke_RowPrinterDest, ke_dlogModeExpression));

	// Make default value first
	if(!strCurrPrinter.IsEmpty())
	{
		int i = sarrPrinters.GetCount();
		while(i--)
		{
			if(strCurrPrinter == sarrPrinters[i])
				ndxDefPrinter = i;
		}
	}

	if(ndxDefPrinter > 0)
	{
		wxString str = sarrPrinters[0];
		sarrPrinters[0] = sarrPrinters[ndxDefPrinter];
		sarrPrinters[ndxDefPrinter] = str;
	}

	wxString strPrinter = ::wxGetSingleChoice("Select printer", "IO Streams Printer", sarrPrinters, this);
	if(!strPrinter.IsEmpty())
	{
		strPrinter += "#End Of Test"; // default value
	}

	SetNewValue(m_mnuItemCoords.x, m_mnuItemCoords.y, strPrinter);
}


void DatalogSetupGridCtrl::OnMnuPrintEvtEOT(wxCommandEvent& event)
{
	wxASSERT(m_mnuItemCoords.x == ke_RowPrinterDest);

	DlogColumn* pColumn = m_pParentDlg->GetDataContainer()->GetDlog(m_mnuItemCoords.y);
	pColumn->SetPrinterFlush(EV_IO_FLUSH_TEST);

	SetNewValue(m_mnuItemCoords.x, m_mnuItemCoords.y, pColumn->GetValue(ke_RowPrinterDest, ke_dlogModeExpression));
}


void DatalogSetupGridCtrl::OnMnuPrintEvtNone(wxCommandEvent& event)
{
	wxASSERT(m_mnuItemCoords.x == ke_RowPrinterDest);

	DlogColumn* pColumn = m_pParentDlg->GetDataContainer()->GetDlog(m_mnuItemCoords.y);
	pColumn->SetPrinterFlush(EV_IO_FLUSH_DUT);

	SetNewValue(m_mnuItemCoords.x, m_mnuItemCoords.y, pColumn->GetValue(ke_RowPrinterDest, ke_dlogModeExpression));
}


void DatalogSetupGridCtrl::OnMnuDViewNew(wxCommandEvent& event)
{
	wxASSERT(m_mnuItemCoords.x == ke_RowDataviewerDest);

	wxString strDViewName = GetDlogCellText(m_mnuItemCoords.x, m_mnuItemCoords.y, true);
	strDViewName = ::wxGetTextFromUser("Name:", "Unique Dataviewer Name", strDViewName, m_pParentDlg);

	if(!strDViewName.IsEmpty())
	{
		SetNewValue(m_mnuItemCoords.x, m_mnuItemCoords.y, strDViewName.c_str());
	}
}


void DatalogSetupGridCtrl::OnMnuDViewDefault(wxCommandEvent& event)
{
	wxASSERT(m_mnuItemCoords.x == ke_RowDataviewerDest);

	const char* szDefaultDataviewer = DlogDataContainer::GetDefaultDataViewer();

	SetNewValue(m_mnuItemCoords.x, m_mnuItemCoords.y, szDefaultDataviewer);
}


void DatalogSetupGridCtrl::OnMnuDViewSelect(wxCommandEvent& event)
{
	wxASSERT(m_mnuItemCoords.x == ke_RowDataviewerDest);

	ArrayOfEvxioClients arrDVClients;
	size_t i, nDataViewers = m_pParentDlg->GetDataContainer()->GetEvxIOClients(EV_IO_TYPE_DATAVIEWER, arrDVClients);
	wxASSERT(nDataViewers == arrDVClients.GetCount());

	if(nDataViewers == 0)
	{
		::wxMessageBox("No DataViewer client found");
	}
	else
	{
		wxArrayString sarr;
		for(i = 0;   i < nDataViewers;   ++i)
		{
			sarr.Add(arrDVClients[i]->m_strName);
		}

		wxString strDV = ::wxGetSingleChoice("Dataviewer:", "IO Streams Dataviewer:", sarr, m_pParentDlg);
		if(!strDV.IsEmpty())
		{
			SetNewValue(m_mnuItemCoords.x, m_mnuItemCoords.y, strDV.c_str());
		}
	}
}


void DatalogSetupGridCtrl::OnMnuSetSocket(wxCommandEvent& event)
{
	wxASSERT(m_mnuItemCoords.x == ke_RowSocketDest);
	wxString strSocket = GetDlogCellText(m_mnuItemCoords.x, m_mnuItemCoords.y);

	strSocket = ::wxGetTextFromUser("Name:", "Unique Socket Name", strSocket, m_pParentDlg,
											wxDefaultCoord, wxDefaultCoord, false);

	if(!strSocket.IsEmpty())
	{
		SetNewValue(m_mnuItemCoords.x, m_mnuItemCoords.y, strSocket.c_str());
	}
}


void DatalogSetupGridCtrl::OnMnuSetSocketPath(wxCommandEvent& event)
{
	wxASSERT(m_mnuItemCoords.x == ke_RowSocketDest);

	DlogColumn* pColumn = m_pParentDlg->GetDataContainer()->GetDlog(m_mnuItemCoords.y);
	wxString strOldSockPath = pColumn->GetSocketPath();
	wxString strPath;

	if(!strOldSockPath.IsEmpty())
		strPath = ::wxPathOnly(strOldSockPath);

	wxString strSocketPath = ::wxFileSelector("IO Streams File", strPath, strOldSockPath, "",
											 "All files (*)|*", wxOPEN, m_pParentDlg);

	if(!strSocketPath.IsEmpty())
	{
		pColumn->SetSocketPath(strSocketPath.c_str());
	}
}


///////////////////////////////////////////////////////////////////////////////////////////
//    DlogEvxioClient

// Takes apart printer#flush and just return the printer name.
// If it has 'filename' remove the '' parts
const char* DlogEvxioClient::GetCleanName() const
{
	return ::GetCleanName(m_strName.c_str());
}


///////////////////////////////////////////////////////////////////////////////////////////
//    DlogColumn

enum	{
			EXP_DISPLAY_MODE = 0,
			VAL_DISPLAY_MODE
		};


bool DlogColumn::Init(wxString& strError)
{
	ProgramControl* program = TesterObjects::getProgram();

	const char* szPtr2;

	// RowDlogMethod  and  RowDlogMode
	//=================================

	// Expression:
	const char* szPtr = program->getDatalogString(m_ndx, DL_IMM_COL, EXP_DISPLAY_MODE);
	if(szPtr == NULL   ||   *szPtr == '\0')
	{
		szPtr = program->getDatalogString(m_ndx, DL_BUFF_COL, EXP_DISPLAY_MODE);
		szPtr2 = g_szBuffered;
	}
	else
		szPtr2 = g_szImmediate;

	if(szPtr == NULL)
	{
		szPtr  = g_szEmpty;
		szPtr2 = g_szEmpty;
	}

	m_sarrExpr.Add(szPtr);   // RowDlogMethod
	m_sarrExpr.Add(szPtr2);  // RowDlogMode

	// Value:
	szPtr = program->getDatalogString(m_ndx, DL_IMM_COL, VAL_DISPLAY_MODE);
	if(szPtr == NULL   ||   *szPtr == '\0')
	{
		szPtr = program->getDatalogString(m_ndx, DL_BUFF_COL, VAL_DISPLAY_MODE);
		szPtr2 = g_szBuffered;
	}
	else
		szPtr2 = g_szImmediate;

	if(szPtr == NULL)
	{
		szPtr  = g_szEmpty;
		szPtr2 = g_szEmpty;
	}

	m_sarrVal.Add(szPtr);   // RowDlogMethod
	m_sarrVal.Add(szPtr2);  // RowDlogMode

	// RowEnableExp
	//==============

	// Expression:
	szPtr = program->getDatalogString(m_ndx, DL_EXP_COL, EXP_DISPLAY_MODE);
	if(szPtr == NULL   ||   *szPtr == '\0')
	{
		szPtr = g_szExprEnaDefault;
	}

	m_sarrExpr.Add(szPtr);   // RowEnableExp

	// Value:
	szPtr = program->getDatalogString(m_ndx, DL_EXP_COL, VAL_DISPLAY_MODE);
	if(szPtr == NULL   ||   *szPtr == '\0')
	{
		szPtr = g_szExprEnaDefault;
	}

	m_sarrVal.Add(szPtr);   // RowEnableExp


	// RowSampleFreq
	//==============
	szPtr = program->getSampleFreqForStream(m_ndx);
	m_sarrExpr.Add(szPtr); // expression
	m_sarrVal.Add(szPtr);  // value

	// RowTestID
	//==============
	szPtr = program->getTestIdForStream(m_ndx, EXP_DISPLAY_MODE);
	m_sarrExpr.Add(szPtr); // expression
	szPtr = program->getTestIdForStream(m_ndx, VAL_DISPLAY_MODE);
	m_sarrVal.Add(szPtr);  // value

	// RowFileFreq
	//==============
	szPtr = program->getDatalogFileFreq(m_ndx, EXP_DISPLAY_MODE);
	m_sarrExpr.Add(szPtr); // expression
	szPtr = program->getDatalogFileFreq(m_ndx, VAL_DISPLAY_MODE);
	m_sarrVal.Add(szPtr);  // value

	// RowDestinationStart (no data)
	//=====================
	m_sarrExpr.Add(g_szEmpty); // expression
	m_sarrVal.Add(g_szEmpty);  // value

	// RowPrimaryFile
	//================

	// Take value mode for expression mode.
	// Comment from old envision's code: (118491 02-21-2008 AE - fake it out)
	// (i.e. request value mode instead of expression)
	szPtr = program->getDatalogFileDestination(m_ndx, VAL_DISPLAY_MODE);
	m_sarrExpr.Add(szPtr); // expression
	m_sarrVal.Add(szPtr);  // value


	// Just add empty strings for Printer, Dataviewer and Socket
	unsigned int i = ke_RowPrimaryFile;
	while(++i < ke_RowMax)
	{
		m_sarrExpr.Add(g_szEmpty); // expression
		m_sarrVal.Add(g_szEmpty);  // value
	}


	// Init Printer, Dataviewer and Socket
	//=====================================
	wxASSERT(m_pDataContainer);
	unsigned int mask = DLUSER0 >> m_ndx;
	DlogEvxioClient* pClient;
	size_t numClients = m_pDataContainer->GetClientsCount();
	for(i = 0;   i < numClients;   ++i)
	{
		pClient = m_pDataContainer->GetClient(i);
		wxASSERT(pClient);
		if(pClient->m_maskStreams & mask)
		{
			switch(pClient->m_ioType)
			{
				case EV_IO_TYPE_FILE:   	wxASSERT(!m_sarrVal[ke_RowPrimaryFile].IsEmpty());
											break;
				case EV_IO_TYPE_PRINTER:	m_sarrExpr[ke_RowPrinterDest] = pClient->GetCleanName();
											SetPrinterFlush(pClient->m_flushType);
											m_sarrVal[ke_RowPrinterDest]  = pClient->m_strName;
											break;
				case EV_IO_TYPE_DATAVIEWER: m_sarrExpr[ke_RowDataviewerDest] = pClient->GetCleanName();
											m_sarrVal[ke_RowDataviewerDest]  = pClient->m_strName;
											break;
				case EV_IO_TYPE_SOCKET: 	m_sarrExpr[ke_RowSocketDest] = pClient->GetCleanName();
											m_sarrVal[ke_RowSocketDest]  = pClient->m_strName;
											SetSocketPath(pClient->m_strOther);
											break;
				default:  wxASSERT(false); ; // Just for the sake of clean build (do not remove second ';')
			}
		}
	}


	// Now save these values as original
	for(i = ke_RowDlogMethod;   i < ke_RowMax;   ++i)
	{
		m_sarrOrigExpr.Add(m_sarrExpr[i]); // expression
		m_sarrOrigVals.Add(m_sarrVal[i]);  // value
	}

	return true;
}


bool DlogColumn::IsEmpty() const
{
	if(!m_sarrExpr[ke_RowDlogMethod].IsEmpty())
	{
		return false;
	}

	return true;
}


const char* DlogColumn::GetValue(const int ndxValue, teDlogDisplayMode mode) const
{
	const wxArrayString& sarr = (mode == ke_dlogModeExpression   ?   m_sarrExpr : m_sarrVal);

	wxASSERT(0 <= ndxValue   &&   ndxValue < (int)sarr.GetCount());

	if(ndxValue == ke_RowDestinationStart
	   ||  IsEmpty())
	{
		return g_szEmpty;
	}

	return sarr[ndxValue].c_str();
}


bool ValidateMethod(const char*& szValue, wxString& strError)
{
	if(*szValue == '\0')
		return true;

	int i, nMethods = DlogDataContainer::GetMethodsNmb();

	for(i = 0;   i < nMethods;   ++i)
	{
		if(0 == ::wxStricmp(szValue, DlogDataContainer::GetMethod(i)))
		{
			szValue = DlogDataContainer::GetMethod(i);
			break;
		}
	}

	if(i >= nMethods)
	{
		strError = "Method value can only be one of the following:";
		for(i = 0;   i < nMethods;   ++i)
		{
			strError += "\n    \"";
			strError += DlogDataContainer::GetMethod(i);
			strError += "\"";
		}

		return false;
	}

	return true;
}


bool ValidateMode(const char*& szValue, wxString& strError)
{
	if(0 == ::wxStricmp(szValue, g_szImmediate))
		szValue = g_szImmediate;
	else if(0 == ::wxStricmp(szValue, g_szBuffered))
		szValue = g_szBuffered;
	else
	{
		strError = "Mode value can be only \"";
		strError += g_szImmediate;
		strError += "\" or \"";
		strError += g_szBuffered;
		strError += "\"";

		return false;
	}

	return true;
}


bool ValidateExpEna(const char*& szValue, wxString& strError)
{
	if(0 == ::wxStricmp(szValue, g_szExprEnaDlogOn))
		szValue = g_szExprEnaDlogOn;
	else if(0 == ::wxStricmp(szValue, g_szExprEnaDlogFailsOnly))
		szValue = g_szExprEnaDlogFailsOnly;
	else if(0 == ::wxStricmp(szValue, g_szExprEnaDlogOff))
		szValue = g_szExprEnaDlogOff;
	else if(0 == ::wxStricmp(szValue, g_szExprEnaDefault))
		szValue = g_szExprEnaDefault;
	else
	{
		strError = "Enable Expression value can be only on of the following:\n\"";
		strError += g_szExprEnaDlogOn;
		strError += "\" , \"";
		strError += g_szExprEnaDlogFailsOnly;
		strError += "\" , \"";
		strError += g_szExprEnaDlogOff;
		strError += "\" , \"";
		strError += g_szExprEnaDefault;
		strError += "\"";

		return false;
	}

	return true;
}


bool ValidateFileFreq(const char*& szValue, wxString& strError)
{
	if(0 == ::wxStricmp(szValue, g_szFileFreqSession))
		szValue = g_szFileFreqSession;
	else if(0 == ::wxStricmp(szValue, g_szFileFreqLot))
		szValue = g_szFileFreqLot;
	else if(0 == ::wxStricmp(szValue, g_szFileFreqSubLot))
		szValue = g_szFileFreqSubLot;
	else if(0 == ::wxStricmp(szValue, g_szFileFreqWafer))
		szValue = g_szFileFreqWafer;
	else
	{
		strError = "File Frequency value can be only on of the following:\n\"";
		strError += g_szFileFreqSession;
		strError += "\" , \"";
		strError += g_szFileFreqLot;
		strError += "\" , \"";
		strError += g_szFileFreqSubLot;
		strError += "\" , \"";
		strError += g_szFileFreqWafer;
		strError += "\"";

		return false;
	}

	return true;
}


bool ValidatePrinter(const char*& szValue, wxString& strError)
{
	const char* ptr = ::GetCleanName(szValue);
	if(*ptr)
	{
		char** pszPrinters;
		int nmbPrinters = ltxprint_printers(&pszPrinters); //, &defPrinterPos);
		while(nmbPrinters--)
		{
			if(0 == strcmp(ptr, *pszPrinters++))
				break;
		}

		if(nmbPrinters < 0)
		{
			strError  = "Printer not found: '";
			strError += szValue;
			strError += "'";

			return false;
		}

		ptr = strchr(ptr, '#');
		if(ptr && *ptr)
		{
			++ptr;
			if(0 != strncasecmp(ptr, "End of test", sizeof("End of test")-1)
			   &&   0 != strncasecmp(ptr, "None", sizeof("None")-1))
			{
				strError  = "Illegal printer flush: '";
				strError += ptr;
				strError += "'";

				return false;
			}
		}
	}

	return true;
}


bool ValidateAccepAll(const char*& szValue, wxString& strError)
{
	// Accept anything
	return true;
}

typedef bool fnValidateField(const char*& szValue, wxString& strError);

static fnValidateField*  g_fValidateField[ke_RowMax] =
			{
				ValidateMethod,    // ke_RowDlogMethod
				ValidateMode,      // ke_RowDlogMode
				ValidateExpEna,    // ke_RowEnableExp
				ValidateAccepAll,  // ke_RowSampleFreq
				ValidateAccepAll,  // ke_RowTestID
				ValidateFileFreq,  // ke_RowFileFreq
				ValidateAccepAll,  // ke_RowDestinationStart
				ValidateAccepAll,  // ke_RowPrimaryFile
				ValidatePrinter,   // ke_RowPrinterDest
				ValidateAccepAll,  // ke_RowDataviewerDest
				ValidateAccepAll   // ke_RowSocketDest
			};


bool DlogColumn::SetValue(const int ndxValue, const char* szValue, wxString& strError)
{
	wxASSERT(0 <= ndxValue   &&   ndxValue < (int)m_sarrExpr.GetCount());

	// Check validity of the value
	if(!g_fValidateField[ndxValue](szValue, strError))
	{
		return false;
	}

	const char* clientName = TesterObjects::getInstance()->getClientName();
	if (ndxValue == ke_RowSocketDest && 0 == strcmp(GetValue(ke_RowDlogMethod, ke_dlogModeExpression), "UnisonDatalog:STDFV4") && 0 == strcmp(szValue, clientName))
	{
		return false;
	}

	if(0 != m_sarrExpr[ndxValue].CmpNoCase(szValue))
	{
		m_sarrVal[ndxValue] = "???";
	}
	m_sarrExpr[ndxValue] = szValue;

	return true;
}


bool DlogColumn::IsChanged() const
{
	if(m_sarrExpr[ke_dlogModeExpression].IsEmpty())
	{
		return !m_sarrOrigExpr[ke_dlogModeExpression].IsEmpty();
	}

	// Now if the datalog is not empty (i.e. has method set)
	if(m_sarrOrigExpr[ke_dlogModeExpression].IsEmpty())
		return true;   // Newly enabled method

	for(int i = ke_RowDlogMode;  i < ke_RowMax;  ++i)
	{
		if(m_sarrExpr[i] != m_sarrOrigExpr[i])
		{
			return true;
		}
	}

	return !(m_strOrigSockPath == m_strSockPath);
}


bool DlogColumn::SaveData(wxString& strError)
{
	ProgramControl* program = TesterObjects::getProgram();

	if(IsEmpty())
	{
		// Do not know how important is here to minimise number of 'program' calls.
		// Since in original envision code there was such attempt try to minimize here too.
		if(!m_sarrOrigExpr[ke_RowDlogMethod].IsEmpty())
		{
			// Reset all
			program->setDatalogString(m_ndx, DL_BUFF_COL, NULL); // reset all values
			program->setDatalogString(m_ndx, DL_IMM_COL, NULL);
			program->setDatalogString(m_ndx, DL_EXP_COL, NULL);
			program->setSampleFreqForStream(m_ndx, NULL);
			program->setTestIdForStream(m_ndx, NULL);
			program->setDatalogFileFreq(m_ndx, NULL);
			program->setDatalogFileDestination(m_ndx, NULL);
		}

		return true;
	}

	// Dlog Method  and  Mode
	//=========================

	// If method or mode had hanged
	if(m_sarrExpr[ke_RowDlogMethod] != m_sarrOrigExpr[ke_RowDlogMethod]
	   ||  m_sarrExpr[ke_RowDlogMode] != m_sarrOrigExpr[ke_RowDlogMode])
	{
		if(0 == m_sarrExpr[ke_RowDlogMode].Cmp(g_szImmediate))
		{
			program->setDatalogString(m_ndx, DL_IMM_COL, m_sarrExpr[ke_RowDlogMethod].c_str());
			program->setDatalogString(m_ndx, DL_BUFF_COL, NULL);
		}
		else
		{
			program->setDatalogString(m_ndx, DL_IMM_COL, NULL);
			program->setDatalogString(m_ndx, DL_BUFF_COL, m_sarrExpr[ke_RowDlogMethod].c_str());
		}
	}

	// Enable Expression
	//===================
	if(m_sarrExpr[ke_RowEnableExp] != m_sarrOrigExpr[ke_RowEnableExp])
	{
		if(0 == m_sarrExpr[ke_RowEnableExp].Cmp(g_szExprEnaDefault))
		{
			program->setDatalogString(m_ndx, DL_EXP_COL, NULL); // pass NULL instead of 'g_szExprEnaDefault' string
		}
		else
		{
			program->setDatalogString(m_ndx, DL_EXP_COL, m_sarrExpr[ke_RowEnableExp].c_str());
		}
	}

	// Sample Frequency
	//===================
	if(m_sarrExpr[ke_RowSampleFreq] != m_sarrOrigExpr[ke_RowSampleFreq])
	{
		program->setSampleFreqForStream(m_ndx, m_sarrExpr[ke_RowSampleFreq].c_str());
	}

	// Test ID Filter
	//=================
	if(m_sarrExpr[ke_RowTestID] != m_sarrOrigExpr[ke_RowTestID])
	{
		program->setTestIdForStream(m_ndx, m_sarrExpr[ke_RowTestID].c_str());
	}

	// File Frequency
	//=================
	if(m_sarrExpr[ke_RowFileFreq] != m_sarrOrigExpr[ke_RowFileFreq])
	{
		program->setDatalogFileFreq(m_ndx, m_sarrExpr[ke_RowFileFreq].c_str());
	}

	// Destination File Name
	//=========================
	if(m_sarrExpr[ke_RowPrimaryFile] != m_sarrOrigExpr[ke_RowPrimaryFile])
	{
		program->setDatalogFileDestination(m_ndx, m_sarrExpr[ke_RowPrimaryFile].c_str());
	}

	m_strOrigSockPath = m_strSockPath;

	return true;
}


EV_IO_FLUSH DlogColumn::GetPrinterFlush() const
{
	return ::GetPrinterFlush(m_sarrExpr[ke_RowPrinterDest].c_str());
}


void DlogColumn::SetPrinterFlush(const EV_IO_FLUSH flush)
{
	wxString str = ::GetCleanName(m_sarrExpr[ke_RowPrinterDest].c_str());
	if(flush == EV_IO_FLUSH_DUT)
	{
		str += "#None";
	}
	else
	{
		str += "#End Of Test";
	}
	m_sarrExpr[ke_RowPrinterDest] = str;
}

///////////////////////////////////////////////////////////////////////////////////////////
//    DlogDataContainer

wxArrayString DlogDataContainer::m_sarrMethods;


DlogDataContainer::DlogDataContainer()
  : m_optMask(0)
{
}


void DlogDataContainer::Clear()
{
	int n = m_arrpClients.Count();
	while(n--)
	{
		delete m_arrpClients[n];
	}
	m_arrpClients.Empty();

	n = m_arrpColumns.Count();
	while(n--)
	{
		delete m_arrpColumns[n];
	}
	m_arrpColumns.Empty();

	m_sarrMethods.Empty();
}


bool DlogDataContainer::InitData(wxString& strError)
{
	// Init a set of supported datalog methods
	if(m_sarrMethods.IsEmpty())
	{
		ProgramControl* program = TesterObjects::getProgram();

		int nMethods = program->getNumDatalogFormats();
		if(nMethods == 0)
		{
			m_sarrMethods.Add("DlogFunction1");
		}
		else
		{
			for(int i = 0;   i < nMethods;   ++i)
			{
				m_sarrMethods.Add(program->getDatalogFormat(i));
			}
			m_sarrMethods.Sort();
		}
	}


	wxString str;
	strError.Empty();

	if(0 <= InitStreams(strError))
	{
		if(InitDlogs(str))
		{
			strError += str;

			if(InitOptions(str))
			{
				strError += str;

				return true;
			}
		}
	}

	strError += str;

	return false;
}


bool DlogDataContainer::InitDlogs(wxString& strError)
{
	wxASSERT(m_arrpColumns.IsEmpty());

	DlogColumn* pDlog = NULL;
	int ndxDlog = 0;
	while(ndxDlog < g_nDlogs)
	{
		pDlog = new DlogColumn(this, ndxDlog++);
		if(!pDlog->Init(strError))
		{
			delete pDlog;
			return false;
		}

		const char* clientName = TesterObjects::getInstance()->getClientName();
		if (0 == strcmp(pDlog->GetValue(ke_RowDlogMethod, ke_dlogModeExpression), "UnisonDatalog:STDFV4") &&
			0 == strcmp(pDlog->GetValue(ke_RowSocketDest, ke_dlogModeExpression), clientName))
		{
			wxString strError;
			pDlog->SetValue(ke_RowSocketDest, g_szEmpty, strError);
		}
		
		m_arrpColumns.Add(pDlog);
	}

	return true;
}


int DlogDataContainer::FindNextDlogNdx(unsigned int mask, unsigned int dlogFirst)
{
	int n = 0;
	unsigned int dlog = DLUSER0;

	// First find an index of 'dlogFirst'
	while(dlog > dlogFirst)
	{
		dlog >>= 1;
		++n;
	}

	while(dlogFirst >= DLUSER9)
	{
		if(mask & dlogFirst)
		{
			return n;
		}

		dlogFirst >>= 1;
		++n;
	}

	return -1;
}


int DlogDataContainer::InitStreams(wxString& strError)
{
	int retVal = 0;

	char bufClientName[MAX_CLIENT_NAME];
	EV_IO_TYPE  ioType;
	EV_IO_FLUSH flushType;
	EVXA_ULONG maskStreams = 0;
	char bufSocketCmd[1024];

	ProgramControl* program = TesterObjects::getProgram();
	TestheadConnection* testhead = TesterObjects::getTestheadConnection();

	wxASSERT(m_arrpClients.IsEmpty());

	DlogEvxioClient* pClient;
	int nClients = testhead->getNumClients();
	int i=0;

	strError.Empty();

	for(i = 0;   i < nClients;   i++)  // examine clients in evxio-land
	{
		testhead->clearStatus();
		bufClientName[0] = '\0';

		if(EVXA::OK != testhead->getClient(i, bufClientName,
										   &ioType,
										   &flushType,
										   &maskStreams,
										   bufSocketCmd))
		{
			strError += wxString::Format("Getting information about client %d of %d : %s\n",
										i+1, nClients, testhead->getStatusBuffer());
			testhead->clearStatus();

			++retVal;
		}
		else
		{
			int dlogNdx = FindNextDlogNdx(maskStreams);

			// Add only clients with types, which are 'interesting' to the datalog
			if(ioType == EV_IO_TYPE_FILE
			   ||  ioType == EV_IO_TYPE_PRINTER
			   ||  ioType == EV_IO_TYPE_DATAVIEWER
			   ||  ioType == EV_IO_TYPE_SOCKET)
			{
				if(ioType == EV_IO_TYPE_FILE)
				{

					// go fetch the real expression for the filename
					strcpy(bufClientName, program->getDatalogFileDestination(dlogNdx, EVX_SHOW_EXPRESSION));
				}

				pClient = new DlogEvxioClient(bufClientName, ioType, flushType, maskStreams, bufSocketCmd);
				pClient->SetAsSaved();
				m_arrpClients.Add(pClient);
			}
		}
	}

	if(nClients   &&   retVal == nClients)
		retVal = -1;  // No client was loaded successfully

	return retVal;
}


bool DlogDataContainer::InitOptions(wxString& strError)
{
	ProgramControl* program = TesterObjects::getProgram();

//  const char* szPtr = program->getExpression("TestProgData.ExtendedDlog", EVX_SHOW_VALUE);
//  SetOptionBool(ke_Extended, (szPtr   &&   0 == strcmp(szPtr, "TRUE")));

//  szPtr = program->getExpression("TestProgData.MulticolumnDlog", EVX_SHOW_VALUE);
//  SetOptionBool(ke_Multisite, (szPtr   &&   0 == strcmp(szPtr, "TRUE")));

//  szPtr = program->getExpression("TestProgData.DlogAllSegmentInfo", EVX_SHOW_VALUE);
//  SetOptionBool(ke_AllSegments, (szPtr   &&   0 == strcmp(szPtr, "TRUE")));

	const char* szPtr = program->getExpression("TestProgData.CollectTestSummaryInfo", EVX_SHOW_VALUE);
	SetOptionBool(ke_Summary, (szPtr   &&   0 == strcmp(szPtr, "TRUE")));

//  szPtr = program->getExpression("TestProgData.DlogAllDeviceInfo", EVX_SHOW_VALUE);
//  SetOptionBool(ke_OutpDevInfo, (szPtr   &&   0 == strcmp(szPtr, "TRUE")));

//  szPtr = program->getExpression("TestProgData.DlogAllTestDescInfo", EVX_SHOW_VALUE);
//  SetOptionBool(ke_AllTestDescInfo, (szPtr   &&   0 == strcmp(szPtr, "TRUE")));

//  szPtr = program->getExpression("TestProgData.UniformDlogUnitsScaling", EVX_SHOW_VALUE);
//  SetOptionBool(ke_ApplyScaling, (szPtr   &&   0 == strcmp(szPtr, "TRUE")));

	m_optMaskOriginal = m_optMask;

	szPtr = program->getFunctionFailcount();
	m_strOrgFailCount = m_strFailCount = program->getFunctionFailcount();
	m_strOrgScanCount = m_strScanCount = program->getScanFailcount();

	return true;
}


bool DlogDataContainer::IsChanged() const
{
	int n = m_arrpColumns.GetCount();
	while(n--)
	{
		if(m_arrpColumns[n]->IsChanged())
		{
			return true;
		}
	}

	return (m_optMaskOriginal != m_optMask    ||	0 != m_strFailCount.Cmp(m_strFailCount));
}


bool DlogDataContainer::SetNewValue(const int row, const int col, const char* szValue, wxString& strError)
{
	DlogColumn* pDlog = GetDlog(col);

	return pDlog->SetValue(row, szValue, strError);
}


const char* DlogDataContainer::GetDefaultDataViewer()
{
	TestheadConnection* testhead = TesterObjects::getTestheadConnection();

	testhead->clearStatus();
	int currHead = testhead->getHead();

	// LTXun24884: use the same title for dataviewer as changed by LTXun14948
	static wxString str = getenv("LTX_TESTER");
	if(str.IsEmpty())
		str = "null";

	str = "DataViewerDefault:" + str;

	char host[100];
	host[0] = '\0';
	gethostname(host, 100);

	static wxString strPID;
	if(strPID.IsEmpty())
	{
		strPID = wxString::Format("%d", getpid());
	}

	str += ":";
	str += host;
	str += ":" + strPID + wxString::Format(":head_%d", currHead);

	return str.c_str();
}


size_t DlogDataContainer::GetEvxIOClients(EV_IO_TYPE filterType , ArrayOfEvxioClients& arrClients)
{
	arrClients.Empty();

	DlogEvxioClient* pClient = NULL;
	size_t i, nClients = m_arrpClients.GetCount();
	for(i = 0;   i < nClients;   ++i)
	{
		pClient = m_arrpClients[i];
		if(pClient->m_ioType == filterType)
		{
			arrClients.Add(pClient);
		}
	}

	return arrClients.GetCount();
}


bool DlogDataContainer::SaveData(wxString& strError)
{
	strError.Empty();

	// Save non-streams' part
	//========================
	DlogColumn* pDlog;

	for(int i = 0;   i < g_nDlogs;   ++i)
	{
		pDlog = GetDlog(i);

		if(!pDlog->SaveData(strError))
		{
			return false;
		}
	}

	UpdateDlogClients();

	if(!SaveClients(strError))
	{
		return false;
	}

	return SaveOptions(strError);
}


bool DlogDataContainer::SaveClients(wxString& strError)
{
	ProgramControl* program = TesterObjects::getProgram();
	TestheadConnection* testhead = TesterObjects::getTestheadConnection();

	int idClient = -1;
	EVXAStatus status;
	unsigned int maskStream = 0;

	const unsigned int maskAllDlogs = (DLUSER0 | DLUSER1 | DLUSER2 | DLUSER3 | DLUSER4
											| DLUSER5 | DLUSER6 | DLUSER7 | DLUSER8 | DLUSER9);

	strError.Empty();

	DlogEvxioClient* pClient;
	size_t ndxClient, nClients = m_arrpClients.GetCount();

	for(ndxClient = 0;   ndxClient < nClients;   ++ndxClient)
	{
		pClient = m_arrpClients[ndxClient];

		// See if the client exists
		testhead->clearStatus();
		idClient = testhead->checkForClient((char*)pClient->m_strName.c_str(), pClient->m_ioType);
		status = testhead->getStatus();

		bool bNeedToCreateNewClient = false;

		if(idClient != 0   &&   status == EVXA::OK) // its there ( and we got good status )
		{
			// WARNING: There is the following comment in optool/ss_datalog.cxx:
			// "we need to fix the checkForClient call above
			// ...because for some reason it [checkForClient()] passes when the client already exists."
			// Has it been fixed yet? /aararaty/

			// Get stream mask for this destination client
			testhead->clearStatus();
			maskStream = testhead->getStreams((char*)pClient->m_strName.c_str(), pClient->m_ioType);
			status = testhead->getStatus();

			if(status == EVXA::OK)
			{
				// See if there are changes
				if((pClient->m_maskStreams & maskAllDlogs) != (maskStream & maskAllDlogs))
				{
					// Clean all Dlog bits from maskStream
					maskStream &= ~maskAllDlogs;

					if((pClient->m_maskStreams & maskAllDlogs) == 0)
					{
						// No Dlogs were set (probably deleted by the User).

						// Check if the stream mask contains any other destination set.
						if (maskStream == 0)
						{

							// Delete the client
							if(pClient->m_ioType != EV_IO_TYPE_FILE)  // exception for file iotype, it is handled elsewhere (<-- from optool/ss_datalog.cxx /aararaty/)
							{
								// Is it necessary to set an empty mask before deleteting? /aararaty/

//  							// Set updated mask to the destination client before deleting
//  							testhead->clearStatus();
//  							status = testhead->setStreams(pClient->m_strName.c_str(), pClient->m_ioType, maskStream);
								program->clearStatus();
								status = program->delClient((char*)pClient->m_strName.c_str(), pClient->m_ioType);
								if(status != EVXA::OK)  // the client didnt want to go...
								{
									// Accumulate error message
									strError += "Deleting client \"" + pClient->m_strName;
									strError += wxString::Format("\":\n    %s\n", program->getStatusBuffer());
								}
							}

							// move to the next client
							continue;
						}
					}
					else
					{
						wxASSERT((pClient->m_maskStreams & ~maskAllDlogs) == 0); // should contain only dlog bits set

						// Adjust selected dlogs in maskStream
						maskStream |= pClient->m_maskStreams;
					}



					// For printer clients check if the flush was changed - delete it and create a new client,
					// because (the following comment is from old envision code - optool/ss_datalog.cxx):
					// "stupid printer doesnt have an API to change its flush type while its running,
					// so if the user changed the flush type, we have to kill the current client and
					// start it back up with the right type."

					// Note, that at this point we have maskStream updated for this printer

					if(pClient->m_ioType == EV_IO_TYPE_PRINTER)
					{
						wxASSERT_MSG(false, "Printer and Socket type support is underdeveloped yet. Do not use");

						if(pClient->m_savedFlushType != pClient->m_flushType)
						{
							// Delete the client from EVXA
							program->clearStatus();
							status = program->delClient((char*)pClient->GetCleanName(), pClient->m_ioType);
							if(status != EVXA::OK)  // the client didnt want to go...
							{
								// Accumulate error message
								strError += "Deleting client \"" + pClient->m_strName;
								strError += wxString::Format("\":\n    %s\n", program->getStatusBuffer());
							}

							bNeedToCreateNewClient = true;
						}
					}
					// Do we need the similar thing for socket? /aararaty/


					if(!bNeedToCreateNewClient)
					{
						// Set updated mask to the destination client
						testhead->clearStatus();
						status = testhead->setStreams((char*)pClient->m_strName.c_str(), pClient->m_ioType, maskStream);

						// No status check? /aararaty/
					}
				}
				else if(pClient->m_ioType == EV_IO_TYPE_PRINTER)
				{
					// Only flush might have been changed...

					wxASSERT_MSG(false, "Printer and Socket type support is underdeveloped yet. Do not use");

					if(pClient->m_savedFlushType != pClient->m_flushType)
					{
						// Delete the client
						program->clearStatus();
						status = program->delClient((char*)pClient->GetCleanName(), pClient->m_ioType);
						if(status != EVXA::OK)  // the client didnt want to go...
						{
							// Accumulate error message
							strError += "Deleting client \"" + pClient->m_strName;
							strError += wxString::Format("\":\n    %s\n", program->getStatusBuffer());
						}

						bNeedToCreateNewClient = true;
					}
				}

				// else if no changes just leave the client alone
			}
		}
		else
			bNeedToCreateNewClient = true;

		if(bNeedToCreateNewClient)
		{
			if(pClient->m_ioType != EV_IO_TYPE_FILE)	// exception for files
			{
				char* newName;
				program->clearStatus();
				status = program->addClient((char*)pClient->GetCleanName(),
											pClient->m_ioType,
											pClient->m_flushType,
											//EV_IO_TYPE_PRINTER == pClient->m_ioType ?
											//  	pClient->GetFlushName() : EV_IO_FLUSH_BEGIN,
											pClient->m_maskStreams,
											(char*)pClient->m_strOther.c_str(),
											"Datalog Setup",
											newName);
				if(status != EVXA::OK)
				{
					// Accumulate error message
					strError += "Adding client \"" + pClient->m_strName;
					strError += wxString::Format("\":\n    %s\n", program->getStatusBuffer());
				}

				pClient->SetAsSaved();
			}
		}
	}

	// Tell evxio that new datalog entries have been selected.
	program->setDatalogString(-1, -1, "EXEC_OUTPUT_CHANGE");

	return true;
}


bool DlogDataContainer::SaveOptions(wxString& strError)
{
	ProgramControl* program = TesterObjects::getProgram();

	const char* szTrue = "TRUE";
	const char* szFalse = "FALSE";

	unsigned int mask = 0x0001;

	wxASSERT(mask == 0x0001 << ke_Multisite);
	if((m_optMask & mask)   !=   (m_optMaskOriginal & mask))
	{
		program->setExpression("TestProgData.MulticolumnDlog", (m_optMask & mask) ? szTrue : szFalse);
	}

	mask <<= 1;
	wxASSERT(mask == 0x0001 << ke_Extended);
	if((m_optMask & mask)   !=   (m_optMaskOriginal & mask))
	{
		program->setExpression("TestProgData.ExtendedDlog", (m_optMask & mask) ? szTrue : szFalse);
	}

	mask <<= 1;
	wxASSERT(mask == 0x0001 << ke_AllSegments);
	if((m_optMask & mask)   !=   (m_optMaskOriginal & mask))
	{
		program->setExpression("TestProgData.DlogAllSegmentInfo", (m_optMask & mask) ? szTrue : szFalse);
	}

	mask <<= 1;
	wxASSERT(mask == 0x0001 << ke_Summary);
	if((m_optMask & mask)   !=   (m_optMaskOriginal & mask))
	{
		program->setExpression("TestProgData.CollectTestSummaryInfo", (m_optMask & mask) ? szTrue : szFalse);
	}

	mask <<= 1;
	wxASSERT(mask == 0x0001 << ke_OutpDevInfo);
	if((m_optMask & mask)   !=   (m_optMaskOriginal & mask))
	{
		program->setExpression("TestProgData.DlogAllDeviceInfo", (m_optMask & mask) ? szTrue : szFalse);
	}

	mask <<= 1;
	wxASSERT(mask == 0x0001 << ke_AllTestDescInfo);
	if((m_optMask & mask)   !=   (m_optMaskOriginal & mask))
	{
		program->setExpression("TestProgData.DlogAllTestDescInfo", (m_optMask & mask) ? szTrue : szFalse);
	}

	mask <<= 1;
	wxASSERT(mask == 0x0001 << ke_ApplyScaling);
	if((m_optMask & mask)   !=   (m_optMaskOriginal & mask))
	{
		program->setExpression("TestProgData.UniformDlogUnitsScaling", (m_optMask & mask) ? szTrue : szFalse);
	}

	if(m_strFailCount != m_strOrgFailCount)
	{
		program->setFunctionFailcount(m_strFailCount.c_str());
	}

	if(m_strScanCount != m_strOrgScanCount)
	{
		program->setScanFailcount(m_strScanCount.c_str());
	}
	return true;
}


bool DlogDataContainer::CheckForDlogDestinationsConsistency(ArrayOfDlogColumns& arrFailedDlogs)
{
	arrFailedDlogs.Empty();   // prophylactic measure
	DlogColumn* pDlog;

	for(int i = 0;   i < g_nDlogs;   ++i)
	{
		pDlog = GetDlog(i);
		// If no destination is been set for non-empty dlog...
		if(!pDlog->IsEmpty()
           &&  !boost::algorithm::ends_with(pDlog->GetValue(ke_RowDlogMethod, ke_dlogModeExpression), ":Stream")
		   &&  *pDlog->GetValue(ke_RowPrimaryFile, ke_dlogModeExpression) == '\0'
		   &&  *pDlog->GetValue(ke_RowPrinterDest, ke_dlogModeExpression) == '\0'
		   &&  *pDlog->GetValue(ke_RowDataviewerDest, ke_dlogModeExpression) == '\0'
		   &&  *pDlog->GetValue(ke_RowSocketDest, ke_dlogModeExpression) == '\0')
		{
			// ...add that dlog to failed array
			arrFailedDlogs.Add(pDlog);
		}
	}

	return arrFailedDlogs.IsEmpty();
}


void DlogDataContainer::UpdateDlogClients()
{
	int i = m_arrpClients.GetCount();
	while(i--)
	{
		m_arrpClients[i]->ResetStreams();
	}

	for(i = 0;   i < g_nDlogs;   ++i)
	{
		UpdateDlogClients(m_arrpColumns[i]);
	}
}


void DlogDataContainer::UpdateDlogClients(DlogColumn* pDlog)
{
	DlogEvxioClient* pDestClient;
	// See if File destination is set for pDlog and adjust appropriate client's stream mask
	const char* szDestinationName = pDlog->GetValue(ke_RowPrimaryFile, ke_dlogModeExpression);
	if(*szDestinationName)
	{
		pDestClient = GetClient(szDestinationName, EV_IO_TYPE_FILE);
		if(pDestClient == NULL)
		{
			// new destination client (file) has been set for pDlog
			pDestClient = new DlogEvxioClient(szDestinationName, EV_IO_TYPE_FILE, EV_IO_FLUSH_BEGIN, 0, g_szEmpty);
			m_arrpClients.Add(pDestClient);
		}

		pDestClient->m_maskStreams |= pDlog->GetMaskBit();
	}

	// Do the same for printer
	szDestinationName = pDlog->GetValue(ke_RowPrinterDest, ke_dlogModeExpression);
	if(*szDestinationName)
	{
		const char* pCleanPrinterName = ::GetCleanName(szDestinationName);
		pDestClient = GetClient(pCleanPrinterName, EV_IO_TYPE_PRINTER);
		if(pDestClient == NULL)
		{
			// new destination client (file) has been set for pDlog
			pDestClient = new DlogEvxioClient(pCleanPrinterName, EV_IO_TYPE_PRINTER, pDlog->GetPrinterFlush(), 0, g_szEmpty);
			m_arrpClients.Add(pDestClient);
		}
		else
			pDestClient->m_flushType = pDlog->GetPrinterFlush();

		pDestClient->m_maskStreams |= pDlog->GetMaskBit();
	}

	// ...for Dataviewer
	szDestinationName = pDlog->GetValue(ke_RowDataviewerDest, ke_dlogModeExpression);
	if(*szDestinationName)
	{
		pDestClient = GetClient(szDestinationName, EV_IO_TYPE_DATAVIEWER);
		if(pDestClient == NULL)
		{
			// new destination client (file) has been set for pDlog
			pDestClient = new DlogEvxioClient(szDestinationName, EV_IO_TYPE_DATAVIEWER, EV_IO_FLUSH_BEGIN, 0, g_szEmpty);
			m_arrpClients.Add(pDestClient);
		}

		pDestClient->m_maskStreams |= pDlog->GetMaskBit();
	}

	// ...for Socket
	szDestinationName = pDlog->GetValue(ke_RowSocketDest, ke_dlogModeExpression);
	if(*szDestinationName)
	{
		pDestClient = GetClient(szDestinationName, EV_IO_TYPE_SOCKET);
		if(pDestClient == NULL)
		{
			// new destination client (file) has been set for pDlog
			pDestClient = new DlogEvxioClient(szDestinationName, EV_IO_TYPE_SOCKET, EV_IO_FLUSH_BEGIN, 0, pDlog->GetSocketPath()); // DFLT_SOCKET_STRM_LIST);
			m_arrpClients.Add(pDestClient);
		}
		else
			pDestClient->m_strOther = pDlog->GetSocketPath();

		pDestClient->m_maskStreams |= pDlog->GetMaskBit();
	}
}


DlogEvxioClient* DlogDataContainer::GetClient(const char* szName, EV_IO_TYPE ioType)
{
	wxASSERT(szName   &&   *szName);

	DlogEvxioClient* pClient;
	size_t i = m_arrpClients.GetCount();
	while(i--)
	{
		pClient = m_arrpClients[i];
		if(ioType == pClient->m_ioType
		   &&   *szName == *(pClient->m_strName.c_str())
		   &&   0 == pClient->m_strName.Cmp(szName))
		{
			return pClient;
		}
	}

	return NULL;
}


// (char*)program->getDlogAttributeString(col, attribute)
// program->getNumDatalogAttributes ( dlogn )


