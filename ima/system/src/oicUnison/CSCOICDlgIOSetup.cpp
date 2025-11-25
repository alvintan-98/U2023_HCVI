#include <wx/wxprec.h>

#ifndef WX_PRECOMP
	#include <wx/wx.h>
#endif

#include <wx/statline.h>

#include "CSCOICDlgIOSetup.h"

#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>

//#include "evxa/ProgramControl.hxx"
//#include "evxa/StateNotification.hxx"
//#include "evxa/EvxioStreamsClient.hxx"
//#include "evxa/EVXA_Structs.hxx"

#include "evxio.hxx"
#include "ltxprint.hxx"

#include "CSCOICTesterObjects.h"

static const int sioDEFAULT_COL_SIZE = 120;

static const int sioGRID_INITIAL_WIDTH  = 200;
static const int sioGRID_INITIAL_HEIGHT = 100;

// GUI IDs
enum te_oicGUIds
{
	ke_ID_dlg_IOSetup = 7000,
	ke_ID_grd_IOStreams,
	ke_ID_post_create,
	ke_ID_btn_Apply,
	ke_mnu_IOStream_Dataviewer,
	ke_mnu_IOStream_File,
	ke_mnu_IOStream_Printer,
	ke_mnu_IOStream_Socket,
	ke_mnu_IOStream_SocketPath,
	ke_mnu_IOStream_Remove,
	ke_mnu_IOStream_Restore,
	ke_mnu_IOStream_PrnEvt_EndTest,
	ke_mnu_IOStream_PrnEvt_None
};

wxPoint  DlgIOStreamsSetup::ms_WndPosition = wxDefaultPosition;
wxSize   DlgIOStreamsSetup::ms_WndSize(600, 400);

IMPLEMENT_CLASS(DlgIOStreamsSetup, wxDialog)
BEGIN_EVENT_TABLE(DlgIOStreamsSetup, wxDialog)
	EVT_CLOSE(DlgIOStreamsSetup::OnClose)
	EVT_BUTTON(wxID_OK, DlgIOStreamsSetup::OnBtnOk)
	EVT_BUTTON(wxID_CANCEL, DlgIOStreamsSetup::OnBtnDismiss)
	EVT_BUTTON(ke_ID_btn_Apply, DlgIOStreamsSetup::OnBtnApply)
END_EVENT_TABLE()


DlgIOStreamsSetup::DlgIOStreamsSetup(wxWindow* pParent)
   : wxDialog(pParent, ke_ID_dlg_IOSetup, "Setup IO streams",
			  DlgIOStreamsSetup::ms_WndPosition, DlgIOStreamsSetup::ms_WndSize,
			  +wxDEFAULT_DIALOG_STYLE | wxDEFAULT_FRAME_STYLE)
   , m_bHasChanged(false)
{
	wxWindow* parent = this;

	wxBoxSizer* pszrMain = new wxBoxSizer(wxVERTICAL);

	wxString strError;

	if(InitData(strError))
	{
		// Create spreadsheet
		m_pIOListCtrl = new IOSetupGridCtrl(this);
		pszrMain->Add(m_pIOListCtrl, 1, +wxEXPAND|wxALL, 5);

		wxStaticLine* line = new wxStaticLine(parent, -1, wxDefaultPosition, wxSize(sioGRID_INITIAL_WIDTH, -1), wxLI_HORIZONTAL);
		pszrMain->Add(line, 0, +wxEXPAND|wxALL, 5);

		m_pIOListCtrl->EnableCellEditControl(false);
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


bool DlgIOStreamsSetup::InitData(wxString& strError)
{
	return m_dataContainer.InitData(strError);
}


bool DlgIOStreamsSetup::CheckForValidWritableFile(const wxString& strFile, wxString& strErr)
{
	struct stat st;

	if(NULL != m_dataContainer.FindColumn(strFile.c_str(), EV_IO_TYPE_FILE))
	{
		strErr = "IO client with the file \"" + strFile + "\" already exists.";
		return false;
	}

	if(::wxFileExists(strFile))
	{
		unsigned int maskRequiredPermissions = (S_IWUSR | S_IRUSR | S_IWGRP | S_IWOTH);

		if(0 == stat(strFile.c_str(), &st)
		   &&  (st.st_mode  &  maskRequiredPermissions) != maskRequiredPermissions)
		{
			strErr = strFile + ": Permission denied\n"
			  "This dlog file must have r+w permission for user and w permission for group and other";
			return false;
		}
	}
	else  // new file
	{
		wxString strPath = ::wxPathOnly(strFile);
		if(0 != stat(strPath.c_str(), &st)  ||  (st.st_mode  &  S_IFDIR) == 0)
		{
			strErr = "Cannot open file for writing: \"" + strFile + "\"\nPath not found";
			return false;
		}

		if((st.st_mode  &  S_IWUSR) == 0)
		{
			strErr = "Cannot open file for writing: \"" + strFile + "\"\nPermission denied";
			return false;
		}
	}

	strErr.Empty();
	return true;
}


void DlgIOStreamsSetup::UpdateButtonsState()
{
	if(!m_bHasChanged)
	{
		int n = m_dataContainer.GetColumnsNmb();
		while(n--)
		{
			if(m_dataContainer.GetColumn(n)->IsChanged())
				break;
		}

		m_bHasChanged = (n >= 0);
	}

	m_pbtnApply->Enable(m_bHasChanged);
	//m_pbtnOk->Enable(m_bHasChanged);
}


void DlgIOStreamsSetup::SaveLayout()
{
	ms_WndPosition = GetPosition();
	ms_WndSize = GetSize();
}


void DlgIOStreamsSetup::OnClose(wxCloseEvent& event)
{
	SaveLayout();
	EndModal(wxCANCEL);
}


void DlgIOStreamsSetup::OnBtnApply(wxCommandEvent& WXUNUSED(event))
{
	wxString strError;

	if(m_dataContainer.SaveData(strError))
	{
		m_pIOListCtrl->UpdateAllColumns();
		m_bHasChanged = false;
	}

	if(!strError.IsEmpty())
	{
		strError = "The following errors occured during saving:\n\n" + strError;
		::wxMessageBox(strError, "Error", +wxOK | wxICON_INFORMATION, this);
	}

	UpdateButtonsState();
}


void DlgIOStreamsSetup::OnBtnOk(wxCommandEvent& event)
{
	OnBtnApply(event);
	SaveLayout();
	EndModal(wxOK);
}


void DlgIOStreamsSetup::OnBtnDismiss(wxCommandEvent& WXUNUSED(event))
{
	SaveLayout();
	EndModal(wxCANCEL);
}


//////////////////////////////////////////////////////////////////////////
//    IOSetupGridCtrl

// Do nothing on Cell and Label Left click and Select Cell to disable
// cell selection and cell editor

IMPLEMENT_CLASS(IOSetupGridCtrl, wxGrid)
BEGIN_EVENT_TABLE(IOSetupGridCtrl, wxGrid)
	EVT_GRID_LABEL_RIGHT_CLICK(IOSetupGridCtrl::OnCellRightClick)
	EVT_GRID_CELL_RIGHT_CLICK(IOSetupGridCtrl::OnCellRightClick)
	EVT_GRID_CELL_LEFT_DCLICK(IOSetupGridCtrl::OnCellDblClick)
	EVT_MENU(ke_ID_post_create, IOSetupGridCtrl::OnPostCreate)
	EVT_GRID_LABEL_LEFT_CLICK(IOSetupGridCtrl::DoNothing)
	EVT_GRID_CELL_LEFT_CLICK(IOSetupGridCtrl::DoNothing)
	EVT_GRID_SELECT_CELL(IOSetupGridCtrl::DoNothing)
	EVT_GRID_RANGE_SELECT(IOSetupGridCtrl::OnRangeSelect)
	EVT_MENU(ke_mnu_IOStream_Dataviewer, IOSetupGridCtrl::OnMnuDataviewer)
	EVT_MENU(ke_mnu_IOStream_File      , IOSetupGridCtrl::OnMnuFile)
	EVT_MENU(ke_mnu_IOStream_Socket    , IOSetupGridCtrl::OnMnuSocket)
	EVT_MENU(ke_mnu_IOStream_Printer   , IOSetupGridCtrl::OnMnuPrinter)
	EVT_MENU(ke_mnu_IOStream_Remove    , IOSetupGridCtrl::OnMnuRemove)
	EVT_MENU(ke_mnu_IOStream_Restore   , IOSetupGridCtrl::OnMnuRestore)
	EVT_MENU(ke_mnu_IOStream_SocketPath, IOSetupGridCtrl::OnMnuSocketPath)
	EVT_MENU(ke_mnu_IOStream_PrnEvt_EndTest, IOSetupGridCtrl::OnMnuPrnEvtEndOfTest)
	EVT_MENU(ke_mnu_IOStream_PrnEvt_None   , IOSetupGridCtrl::OnMnuPrnEvtNone)


END_EVENT_TABLE()

IOSetupGridCtrl::IOSetupGridCtrl(DlgIOStreamsSetup* pParentDlg)
   : wxGrid(pParentDlg, ke_ID_grd_IOStreams, wxDefaultPosition,
						wxSize(sioGRID_INITIAL_WIDTH, sioGRID_INITIAL_HEIGHT),
						+wxWANTS_CHARS | wxSUNKEN_BORDER)
   , m_pParentDlg(pParentDlg)
   , m_mnuItemCoords(-1, -1)
{
	m_clrDefBackground = wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOW);

	DataContainer* pDataCon = pParentDlg->GetDataContainer();
	int nColumns = pDataCon->GetColumnsNmb();

	ProgramControl* program = TesterObjects::getProgram();

	CreateGrid(SS_ROWS, nColumns + 1);

	SetLabelBackgroundColour(wxSystemSettings::GetColour(wxSYS_COLOUR_BTNFACE));
	SetDefaultCellBackgroundColour(wxSystemSettings::GetColour(wxSYS_COLOUR_BTNFACE));
//    SetDefaultCellAlignment(wxALIGN_LEFT, wxALIGN_CENTER);
	SetRowLabelAlignment(wxALIGN_LEFT, wxALIGN_CENTER);
	SetColLabelAlignment(wxALIGN_LEFT, wxALIGN_CENTER);

	// Init Row Headers

	SetRowLabelSize(200);

	int row, col, ndx;
	const char* szStreamName;
	const char* szDlog;
	wxString str;
	char buffer[100];

	for(row = 0;   row < SS_ROWS;   ++row)
	{
		szStreamName = EvxioClient::GetStreamName((EvxioClient::te_StreamType)row);
		if (szStreamName == NULL) continue;

		// for dlog streams, append the associated datalog formatter name...
		if(0 == strncmp(szStreamName, "Dlog", 4))
		{
			ndx = strtol(szStreamName + 4, NULL, 10);

			if (0 <= ndx   &&   ndx < MAX_DATALOG_NUMBER)
			{
				// check immediate formats first...
				szDlog = program->getDatalogString(ndx, 1, 1);
				if (!(szDlog   &&   szDlog[0]))
				{
					// no immediate format found - check buffered formats...
					szDlog = program->getDatalogString(ndx, 2, 1);
				}

				if (szDlog  &&  szDlog[0])
					sprintf(buffer, "%s  (%s)", szStreamName, szDlog);
				else
					sprintf(buffer, "%s  (Unassigned)", szStreamName);

				szStreamName = buffer;
			}
		}

		SetRowLabelValue(row, szStreamName);
	}

	// Init columns
	for(col = 0;	col <= nColumns;	++col)
	{
		SetColSize(col, sioDEFAULT_COL_SIZE);

		UpdateColumn(col);
	}

	if(m_currentCellCoords != wxGridNoCellCoords)
	{
		SetCellHighlightPenWidth(0);
	}


	wxCommandEvent event(wxEVT_COMMAND_MENU_SELECTED, ke_ID_post_create);
	AddPendingEvent(event);
}


IOSetupGridCtrl::~IOSetupGridCtrl()
{
}


ClientColumn* IOSetupGridCtrl::GetColumn(const unsigned int col)
{
	DataContainer* pDataCon = m_pParentDlg->GetDataContainer();
	if(pDataCon)
	{
		return pDataCon->GetColumn(col);
	}
	return NULL;
}


void IOSetupGridCtrl::UpdateColumn(const unsigned int col)
{
	const char* values[] = {"", "OFF", "ON"};
	te_ToggleState state;
	int row;

	ClientColumn* pColumn = GetColumn(col);
	if(pColumn    &&	!pColumn->m_clientCurrent.IsEmpty())
	{
		wxString strLabel = pColumn->m_clientCurrent.GetName();
		if(EV_IO_TYPE_PRINTER == pColumn->m_clientCurrent.GetType())
		{
			strLabel += " - ";
			strLabel += pColumn->m_clientCurrent.GetFlushName();
		}
		SetColLabelValue(col, strLabel);

		const char* clientName = TesterObjects::getInstance()->getClientName();
		for(row = 0;   row < SS_ROWS;   ++row)
		{
			state = pColumn->m_clientCurrent.GetStreamsMaskState((EvxioClient::te_StreamType)row);
			wxString rowLabel = GetRowLabelValue(row);

			if (strLabel.Cmp(clientName) == 0 && rowLabel.Find("LTXC_Datalog:STDFV4") != wxNOT_FOUND && state == ke_TOGGLE_ON) 
			{
				pColumn->m_clientCurrent.SetStreamsMaskState((EvxioClient::te_StreamType)row, ke_TOGGLE_OFF);
				state = ke_TOGGLE_OFF;
			}
			SetCellValue(row, col, values[state]);
			SetCellBackgroundColour(row, col, (state == ke_TOGGLE_ON  ?  *wxGREEN  :  m_clrDefBackground));
		}
	}
	else
	{
		SetColLabelValue(col, "");
		for(row = 0;   row < SS_ROWS;   ++row)
		{
			SetCellValue(row, col, "");
			SetCellBackgroundColour(row, col, m_clrDefBackground);
		}
	}
}


void IOSetupGridCtrl::UpdateAllColumns()
{
	int nColumns = m_pParentDlg->GetDataContainer()->GetColumnsNmb();
	int nColumnsInGrid = GetNumberCols();
	wxASSERT(nColumns <= nColumnsInGrid - 1);

	// '--nColumnsInGrid'  and  'nColumns+1' because of the last empty column for the "new" client
	if(nColumns < --nColumnsInGrid)
	{
		DeleteCols(nColumns + 1, nColumnsInGrid - nColumns);
	}

	do
	{
		UpdateColumn(nColumns);

	} while(nColumns--);
}


ClientColumn* IOSetupGridCtrl::AddNewColumn(const char* szName, EV_IO_TYPE type, EV_IO_FLUSH flush,
											const unsigned int mask, const char* szSocketCmd)
{
	ClientColumn* pColumn = m_pParentDlg->GetDataContainer()->AddNewColumn(szName, type, flush, mask, szSocketCmd, false);
	if(pColumn)
	{
		int col = m_pParentDlg->GetDataContainer()->GetColumnsNmb();
		wxASSERT(col == GetNumberCols());
		AppendCols(1);
		SetColSize(col, sioDEFAULT_COL_SIZE);

		UpdateColumn(col - 1);
		UpdateColumn(col);
	}
	return pColumn;
}


void IOSetupGridCtrl::OnPostCreate(wxCommandEvent& WXUNUSED(event))
{
//    SetCurrentCell(wxGridNoCellCoords);
//    SetCurrentCell(0,0);
//    SetCellHighlightPenWidth(0);

	DisableDragColMove();
	DisableDragGridSize();
	DisableDragRowSize();

	DisableCellEditControl();  // <-- This one doesn't work for unknown reason
	EnableEditing(false);      // <-- Use this as a workaround

	// The following works only for the first call for unknown reason
	SetCurrentCell(wxGridNoCellCoords);
	if(m_currentCellCoords != wxGridNoCellCoords)
	{
		SetCellHighlightPenWidth(0);
	}
}

void IOSetupGridCtrl::OnCellRightClick(wxGridEvent& event)
{
	int col = event.GetCol();
	if(col < 0)
		return;

	wxMenu menu("Output Destination");
	menu.Append(ke_mnu_IOStream_Dataviewer, "Dataviewer...", "");
	menu.Append(ke_mnu_IOStream_File,   	"File...",  	 "");
	menu.Append(ke_mnu_IOStream_Printer,	"Printer...",  "");

	DataContainer* pDataCon = m_pParentDlg->GetDataContainer();
	wxArrayString sarrPrinters;
	if(0 >= pDataCon->GetFreePrinters(sarrPrinters))
	{
		menu.Enable(ke_mnu_IOStream_Printer, false);
	}
	menu.Append(ke_mnu_IOStream_Socket,  "Socket...",  "");

	if(col < pDataCon->GetColumnsNmb())
	{
		ClientColumn* pColumn = pDataCon->GetColumn(col);
		wxASSERT(pColumn);

		if(pColumn->m_clientCurrent.IsEmpty())
		{
			menu.Append(ke_mnu_IOStream_Restore,  "Restore",  "");
			if(pColumn->m_clientRemoved.IsEmpty())
			{
				menu.Enable(ke_mnu_IOStream_Restore, false);
			}
		}
		else
		{
			if(EV_IO_TYPE_SOCKET == pColumn->m_clientCurrent.GetType())
			{
				menu.Append(ke_mnu_IOStream_SocketPath,  "Socket Path...",  "");
			}
			else if(EV_IO_TYPE_PRINTER == pColumn->m_clientCurrent.GetType())
			{
				wxMenu* pmnuFlash = new wxMenu;
				pmnuFlash->Append(ke_mnu_IOStream_PrnEvt_EndTest,  "End Of Test",  "");
				pmnuFlash->Append(ke_mnu_IOStream_PrnEvt_None,     "None",  "");

				menu.AppendSubMenu(pmnuFlash, "Print Event");
			}
			menu.Append(ke_mnu_IOStream_Remove,  "Remove",  "");
		}
	}

	// Save cell cords
	m_mnuItemCoords.x = event.GetRow();
	m_mnuItemCoords.y = col;

	wxPoint pt = ScreenToClient(::wxGetMousePosition());
	PopupMenu(&menu, pt.x, pt.y);
}


void IOSetupGridCtrl::OnCellDblClick(wxGridEvent& event)
{
	int row = event.GetRow();
	int col = event.GetCol();
	ClientColumn* pColumn = m_pParentDlg->GetDataContainer()->GetColumn(col);

	if(row >= 0  &&  col >= 0)
	{
		wxString str = GetCellValue(row, col);
		wxString rowLabel = GetRowLabelValue(row),
				 colLabel = GetColLabelValue(col);

		if(str == "OFF")
		{
		        const char* clientName = TesterObjects::getInstance()->getClientName();
			if (colLabel.Cmp(clientName) != 0 || rowLabel.Find("LTXC_Datalog:STDFV4") == wxNOT_FOUND)
			{
				pColumn->m_clientCurrent.SetStreamsMaskState((EvxioClient::te_StreamType)row, ke_TOGGLE_ON);
				SetCellValue(row, col, "ON");
				SetCellBackgroundColour(row, col, *wxGREEN);
			}
		}
		else if(str == "ON")
		{
			pColumn->m_clientCurrent.SetStreamsMaskState((EvxioClient::te_StreamType)row, ke_TOGGLE_OFF);
			SetCellValue(row, col, "OFF");
			SetCellBackgroundColour(row, col, m_clrDefBackground);
		}

		m_pParentDlg->UpdateButtonsState();
	}
}


void IOSetupGridCtrl::OnRangeSelect(wxGridRangeSelectEvent& event)
{
	// Deselect selected region to disable selection

	// Make safe from recursive call
	static bool bSkip = true;

	bSkip = !bSkip;

	if(!bSkip)
	{
		ClearSelection();
	}
}


void IOSetupGridCtrl::OnMnuDataviewer(wxCommandEvent& event)
{
	wxString strDataviewer;
	DataContainer* pDataCon = m_pParentDlg->GetDataContainer();

	ClientColumn* pColumn = pDataCon->GetColumn(m_mnuItemCoords.y);

	// If we already have  a File-type client then make the file appear in the dialog as default
	if(pColumn    &&   !pColumn->m_clientCurrent.IsEmpty()
		   &&     EV_IO_TYPE_DATAVIEWER == pColumn->m_clientCurrent.GetType())
	{
		strDataviewer = pColumn->m_clientCurrent.GetName();
	}

	strDataviewer = ::wxGetTextFromUser("Name:", "Unique Dataviewer Name", strDataviewer, m_pParentDlg,
											wxDefaultCoord, wxDefaultCoord, false);

	if(strDataviewer.IsEmpty())
	{
		return;
	}

	// Chek validity of characters
	const char* ptr = strDataviewer.c_str();
	do
	{
		if(!isgraph(*ptr))
			break;
	} while(*(++ptr));

	if(*ptr)
	{
		::wxMessageBox("Invalid characters in the DataViewer name. \n"
					   "Please use only displayable charactres.",
					   "Error creating IO Stream Dataviewer", +wxOK | wxICON_HAND, m_pParentDlg);

		return;
	}


	// Check for the name being unique
	if(NULL != pDataCon->FindColumn(strDataviewer.c_str(), EV_IO_TYPE_DATAVIEWER))
	{
		wxString strErr = "IO client with the Dataviewer \"" + strDataviewer + "\" already exists.";

		::wxMessageBox(strErr, "Error creating IO Stream Dataviewer", +wxOK | wxICON_HAND, m_pParentDlg);

		return;
	}


	if(pColumn == NULL)
	{
		pColumn = AddNewColumn(strDataviewer.c_str(), EV_IO_TYPE_DATAVIEWER, EV_IO_FLUSH_BEGIN, DFLT_DV_STRM_LIST);
	}
	else
	{
		pColumn->Clear(false);
		pColumn->m_clientCurrent.SetType(EV_IO_TYPE_DATAVIEWER);
		pColumn->m_clientCurrent.SetName(strDataviewer.c_str());
		pColumn->m_clientCurrent.SetFlush(EV_IO_FLUSH_BEGIN);
		pColumn->m_clientCurrent.SetStreamsMask(DFLT_DV_STRM_LIST);

		UpdateColumn(m_mnuItemCoords.y);
	}

	m_pParentDlg->UpdateButtonsState();
}



void IOSetupGridCtrl::OnMnuFile(wxCommandEvent& event)
{
	wxString strPath, strOldFile;

	ClientColumn* pColumn = GetColumn(m_mnuItemCoords.y);

	// If we already have  a File-type client then make the file appear in the dialog as default
	if(pColumn    &&   !pColumn->m_clientCurrent.IsEmpty()
			&&     EV_IO_TYPE_FILE == pColumn->m_clientCurrent.GetType())
	{
		strOldFile = pColumn->m_clientCurrent.GetName();
		strPath = ::wxPathOnly(strOldFile);
		strOldFile = strOldFile.Mid(strPath.Length() + 1);
	}

	wxString strFile = ::wxFileSelector("IO Streams File", strPath, strOldFile, "", "All files (*)|*",
										wxOPEN, m_pParentDlg);

	if(strFile.IsEmpty())
	{
		return;
	}

	if(!m_pParentDlg->CheckForValidWritableFile(strFile, strPath))
	{
		::wxMessageBox(strPath, "Error creating IO Stream File", +wxOK | wxICON_HAND, m_pParentDlg);
		return;
	}


	if(pColumn == NULL)
	{
		pColumn = AddNewColumn(strFile.c_str(), EV_IO_TYPE_FILE, EV_IO_FLUSH_BEGIN, DFLT_FILE_STRM_LIST);
	}
	else
	{
		pColumn->Clear(false);
		pColumn->m_clientCurrent.SetType(EV_IO_TYPE_FILE);
		pColumn->m_clientCurrent.SetName(strFile.c_str());
		pColumn->m_clientCurrent.SetFlush(EV_IO_FLUSH_BEGIN);
		pColumn->m_clientCurrent.SetStreamsMask(DFLT_FILE_STRM_LIST);

		UpdateColumn(m_mnuItemCoords.y);
	}

	m_pParentDlg->UpdateButtonsState();
}


void IOSetupGridCtrl::OnMnuSocket(wxCommandEvent& event)
{
	wxString strSocket;
	DataContainer* pDataCon = m_pParentDlg->GetDataContainer();

	ClientColumn* pColumn = pDataCon->GetColumn(m_mnuItemCoords.y);

	// If we already have  a Socket-type client then make its name appear in the dialog as default
	if(pColumn    &&   !pColumn->m_clientCurrent.IsEmpty()
		   &&     EV_IO_TYPE_SOCKET == pColumn->m_clientCurrent.GetType())
	{
		strSocket = pColumn->m_clientCurrent.GetName();
	}

	strSocket = ::wxGetTextFromUser("Name:", "Unique Socket Name", strSocket, m_pParentDlg,
											wxDefaultCoord, wxDefaultCoord, false);

	if(strSocket.IsEmpty())
	{
		return;
	}


	if(NULL != pDataCon->FindColumn(strSocket.c_str(), EV_IO_TYPE_SOCKET))
	{
		wxString strErr = "IO client with the socket \"" + strSocket + "\" already exists.";

		::wxMessageBox(strErr, "Error creating IO Stream Socket", +wxOK | wxICON_HAND, m_pParentDlg);

		return;
	}


	if(pColumn == NULL)
	{
		pColumn = AddNewColumn(strSocket.c_str(), EV_IO_TYPE_SOCKET, EV_IO_FLUSH_BEGIN, DFLT_SOCKET_STRM_LIST);
	}
	else
	{
		pColumn->Clear(false);
		pColumn->m_clientCurrent.SetType(EV_IO_TYPE_SOCKET);
		pColumn->m_clientCurrent.SetName(strSocket.c_str());
		pColumn->m_clientCurrent.SetFlush(EV_IO_FLUSH_BEGIN);
		pColumn->m_clientCurrent.SetStreamsMask(DFLT_SOCKET_STRM_LIST);

		UpdateColumn(m_mnuItemCoords.y);
	}

	m_pParentDlg->UpdateButtonsState();
}


void IOSetupGridCtrl::OnMnuSocketPath(wxCommandEvent& event)
{
	wxString strPath, strOldSockCmd;

	ClientColumn* pColumn = GetColumn(m_mnuItemCoords.y);

	// If we already have  a Socket-type client with path set then make
	// that path appear in the dialog as default
	wxASSERT(pColumn	&&   !pColumn->m_clientCurrent.IsEmpty());
	wxASSERT(EV_IO_TYPE_SOCKET == pColumn->m_clientCurrent.GetType());

	strOldSockCmd = pColumn->m_clientCurrent.GetSocketCmd();
	if(!strOldSockCmd.IsEmpty())
	{
		strPath = ::wxPathOnly(strOldSockCmd);
		strOldSockCmd = strOldSockCmd.Mid(strPath.Length() + 1);
	}

	wxString strSocketCmd = ::wxFileSelector("IO Streams File", strPath, strOldSockCmd, "",
											 "All files (*)|*", wxOPEN, m_pParentDlg);

	if(strSocketCmd.IsEmpty())
	{
		return;
	}

	pColumn->m_clientCurrent.SetSocketCmd(strSocketCmd.c_str());

	m_pParentDlg->UpdateButtonsState();
}


void IOSetupGridCtrl::OnMnuPrinter(wxCommandEvent& event)
{
	DataContainer* pDataCon = m_pParentDlg->GetDataContainer();

	wxString strOldPrinter;
	ClientColumn* pColumn = pDataCon->GetColumn(m_mnuItemCoords.y);

	// If was clicked o already printer-type client then make its name appear in list
	if(pColumn    &&   !pColumn->m_clientCurrent.IsEmpty()
		   &&     EV_IO_TYPE_PRINTER == pColumn->m_clientCurrent.GetType())
	{
		strOldPrinter = pColumn->m_clientCurrent.GetName();
	}

	wxArrayString sarrPrinters;
	int ndxDefPrinter = 0;
	if(0 >= pDataCon->GetFreePrinters(sarrPrinters, &ndxDefPrinter))
	{
		wxASSERT(false);
		return;
	}

	// Make default value first
	if(!strOldPrinter.IsEmpty())
	{
		// strOldPrinter is not supposed to be in sarrPrinters at this point
		sarrPrinters.Insert(strOldPrinter, 0);
	}
	else if(ndxDefPrinter > 0)
	{
		wxString str = sarrPrinters[0];
		sarrPrinters[0] = sarrPrinters[ndxDefPrinter];
		sarrPrinters[ndxDefPrinter] = str;
	}

	wxString strPrinter = ::wxGetSingleChoice("Select printer", "IO Streams Printer", sarrPrinters, this);
	if(strPrinter.IsEmpty()   ||   strPrinter == strOldPrinter)
	{
		return;
	}

	if(pColumn == NULL)
	{
		pColumn = AddNewColumn(strPrinter.c_str(), EV_IO_TYPE_PRINTER, EV_IO_FLUSH_TEST, DFLT_PRINTER_STRM_LIST);
	}
	else
	{
		pColumn->Clear(false);
		pColumn->m_clientCurrent.SetType(EV_IO_TYPE_PRINTER);
		pColumn->m_clientCurrent.SetName(strPrinter.c_str());
		pColumn->m_clientCurrent.SetFlush(EV_IO_FLUSH_TEST);
		pColumn->m_clientCurrent.SetStreamsMask(DFLT_PRINTER_STRM_LIST);

		UpdateColumn(m_mnuItemCoords.y);
	}

	m_pParentDlg->UpdateButtonsState();
}


void IOSetupGridCtrl::OnMnuPrnEvtEndOfTest(wxCommandEvent& event)
{
	DataContainer* pDataCon = m_pParentDlg->GetDataContainer();

	ClientColumn* pColumn = pDataCon->GetColumn(m_mnuItemCoords.y);

	// If we already have  a Socket-type client then make its name appear in the dialog as default
	if(pColumn    &&   !pColumn->m_clientCurrent.IsEmpty()
		   &&     EV_IO_TYPE_PRINTER == pColumn->m_clientCurrent.GetType())
	{
		if(EV_IO_FLUSH_TEST != pColumn->m_clientCurrent.GetFlush())
		{
			pColumn->m_clientCurrent.SetFlush(EV_IO_FLUSH_TEST);
			UpdateColumn(m_mnuItemCoords.y);
			m_pParentDlg->UpdateButtonsState();
		}
	}
}


void IOSetupGridCtrl::OnMnuPrnEvtNone(wxCommandEvent& event)
{
	DataContainer* pDataCon = m_pParentDlg->GetDataContainer();

	ClientColumn* pColumn = pDataCon->GetColumn(m_mnuItemCoords.y);

	// If we already have  a Socket-type client then make its name appear in the dialog as default
	if(pColumn    &&   !pColumn->m_clientCurrent.IsEmpty()
		   &&     EV_IO_TYPE_PRINTER == pColumn->m_clientCurrent.GetType())
	{
		if(EV_IO_FLUSH_DUT != pColumn->m_clientCurrent.GetFlush())
		{
			pColumn->m_clientCurrent.SetFlush(EV_IO_FLUSH_DUT);
			UpdateColumn(m_mnuItemCoords.y);
			m_pParentDlg->UpdateButtonsState();
		}
	}
}


void IOSetupGridCtrl::OnMnuRemove(wxCommandEvent& event)
{
	ClientColumn* pColumn = GetColumn(m_mnuItemCoords.y);

	wxASSERT(pColumn   &&   !pColumn->m_clientCurrent.IsEmpty());
	wxASSERT(pColumn->m_clientRemoved.IsEmpty());

	pColumn->Remove();
	UpdateColumn(m_mnuItemCoords.y);

	m_pParentDlg->UpdateButtonsState();
}


void IOSetupGridCtrl::OnMnuRestore(wxCommandEvent& event)
{
	ClientColumn* pColumn = GetColumn(m_mnuItemCoords.y);

	wxASSERT(pColumn   &&   pColumn->m_clientCurrent.IsEmpty());
	wxASSERT(!pColumn->m_clientRemoved.IsEmpty());

	pColumn->Restore();
	UpdateColumn(m_mnuItemCoords.y);

	m_pParentDlg->UpdateButtonsState();
}



////////////////////////////////////////////////////////////////////////////////////////////
//   EvxioClient implementation


const EvxioClient::FlushList EvxioClient::m_FlushList[4] =
{
	{EV_IO_FLUSH_TEST  , "End Of Test"   },
	//{EV_IO_FLUSH_LOT , "End Of Lot"  },
	{EV_IO_FLUSH_DUT   , "None" },
	{EV_IO_FLUSH_WAFER , "End Of Wafer"  },
	{EV_IO_FLUSH_END   , "" 			 }
};

const EvxioClient::StreamsList EvxioClient::m_StreamsList[SS_ROWS] =
{
	{STDOUT    , "Test Method Stdout"},
	{BOOTUP_MSG, "Tester Boot-up Messages"},
	{STDERR    , "Test Method Stderr"},
	{SUM	   , "Summary"},
	{WMAP      , "WaferMap"},
	{CHRTZ     , "Characterization"},
	{EXTVALIDATION , "Extended Validation"},
	{HWT	   , "Hardware Tool"},
	{STDIN     , "stdin"},
	{DLUSER0   , "Dlog0"},
	{DLUSER1   , "Dlog1"},
	{DLUSER2   , "Dlog2"},
	{DLUSER3   , "Dlog3"},
	{DLUSER4   , "Dlog4"},
	{DLUSER5   , "Dlog5"},
	{DLUSER6   , "Dlog6"},
	{DLUSER7   , "Dlog7"},
	{DLUSER8   , "Dlog8"},
	{DLUSER9   , "Dlog9"}
};

const char* EvxioClient::GetFlushName() const
{
	if(IsEmpty())
		return "";

	for(int i = 0; *m_FlushList[i].name; ++i)
	{
		if(m_FlushList[i].flush == GetFlush())
			return m_FlushList[i].name;
	}
	return "";
}


te_ToggleState EvxioClient::GetStreamsMaskState(const te_StreamType streamType) const
{
	if((IsEmpty()) || (streamType == ke_NoStream))
		return ke_TOGGLE_BLANK;

	return (m_StreamsMask & m_StreamsList[streamType].mask) ? ke_TOGGLE_ON : ke_TOGGLE_OFF;
}

void EvxioClient::SetStreamsMaskState(const te_StreamType streamType, const te_ToggleState state)
{
	if(state == ke_TOGGLE_ON)
		m_StreamsMask |= m_StreamsList[streamType].mask;
	else
		m_StreamsMask &= ~(m_StreamsList[streamType].mask);
}

/////////////////////////////////////////////////////////////////////////
// ClientColumn implementation

void ClientColumn::Initialize(const char* szName, EV_IO_TYPE type, EV_IO_FLUSH flush,
				const unsigned int mask, const char* szSocketCmd, bool bFromEvxaData)
{
	m_clientCurrent.Initialize(szName, type, flush, mask, szSocketCmd);

	if(bFromEvxaData)
		m_clientEvxioTable = m_clientCurrent;
	else
		m_clientEvxioTable.Clear();

	m_clientRemoved.Clear();
}


void ClientColumn::Clear(bool bClearEvxioTbl)
{
	m_clientCurrent.Clear();
	m_clientRemoved.Clear();

	if(bClearEvxioTbl)
		m_clientEvxioTable.Clear();
}


bool ClientColumn::IsChanged()
{
	if(m_clientCurrent.IsEmpty()   &&   m_clientEvxioTable.IsEmpty())
		return false;

	return (IsNameOrTypeChanged()   ||
				(m_clientEvxioTable.GetStreamsMask() != m_clientCurrent.GetStreamsMask()));
}

bool ClientColumn::IsNameOrTypeChanged()
{
	if(m_clientCurrent.IsEmpty()   &&   m_clientEvxioTable.IsEmpty())
		return false;

	if(m_clientCurrent.IsEmpty() != m_clientEvxioTable.IsEmpty())
		return true;

	bool io_changed = (m_clientEvxioTable.GetType() != m_clientCurrent.GetType());
	bool flush_changed = (m_clientEvxioTable.GetFlush() != m_clientCurrent.GetFlush());
	bool name_changed = (0 != strcmp(m_clientEvxioTable.GetName(), m_clientCurrent.GetName()));
	bool cmd_changed = ((m_clientCurrent.GetType() == EV_IO_TYPE_SOCKET) &&
						   (0 != strcmp(m_clientEvxioTable.GetSocketCmd(), m_clientCurrent.GetSocketCmd())));

	return (io_changed || flush_changed || name_changed || cmd_changed);
}

////////////////////////////////////////////////////////////////////////////////////////////
// DataContainer implementation

void DataContainer::Clear()
{
	int nColumns = m_arrColumns.GetCount();
	while(nColumns--)
	{
		if(m_arrColumns[nColumns])
		{
			delete m_arrColumns[nColumns];
		}
	}
	m_arrColumns.Clear();
}

bool DataContainer::InitData(wxString& strError)
{
	char bufClientName[MAX_CLIENT_NAME];
	EV_IO_TYPE io_type;
	EV_IO_FLUSH io_flush;
	EVXA_ULONG streams;
	char bufSocketCmd[MAX_PNAME];

	TestheadConnection* testhead = TesterObjects::getTestheadConnection();

	testhead->clearStatus();

	int nColumns = testhead->getNumClients();
	EVXAStatus evxaStatus = testhead->getStatus();

	if (evxaStatus  != EVXA::OK)
	{
		strError = wxString::Format("Error getting the number of I/O Streams clients:\n\n   %s",
													testhead->getStatusBuffer());
		testhead->clearStatus();

		return false;
	}

	for(int col = 0;   col < nColumns;   col++)
	{
		evxaStatus = testhead->getClient(col,
									 bufClientName,
									 &io_type,
									 &io_flush,
									 &streams,
									 bufSocketCmd);

		if(evxaStatus  != EVXA::OK)
		{
			strError = wxString::Format("Error getting information about client %d of %d clients:\n\n   %s",
										 col+1, nColumns, testhead->getStatusBuffer());
			testhead->clearStatus();
			return false;
		}

		AddNewColumn(bufClientName, io_type, io_flush, streams, bufSocketCmd, true);
	}

	char** pszPrinters;
	int defPrinterPos = -1;
	int nmbPrinters = ltxprint_printers(&pszPrinters, &defPrinterPos);

	for(int i = 0;   i < nmbPrinters;   ++i)
	{
		m_sarrPrinters.Add(pszPrinters[i]);
	}
	m_szDefaultPrinter = ltxprint_default_printer();


	return true;
}


ClientColumn* DataContainer::AddNewColumn(const char* szName, EV_IO_TYPE type, EV_IO_FLUSH flush,
										  const unsigned int mask, const char* szSocketCmd,
										  bool bFromEvxaData)
{
	ClientColumn* pColumn = new ClientColumn;
	if(pColumn)
	{
		pColumn->Initialize(szName, type, flush, mask, szSocketCmd, bFromEvxaData);
		m_arrColumns.Add(pColumn);
		return m_arrColumns.Last();
	}

	return NULL;
};


ClientColumn* DataContainer::FindColumn(const char* szName, EV_IO_TYPE type)
{
	ClientColumn* pColumn;
	int n = m_arrColumns.GetCount();
	while(n--)
	{
		pColumn = m_arrColumns[n];
		if(pColumn->IsNameMatched(szName, type))
		{
			return pColumn;
		}
	}

	return NULL;
}


bool DataContainer::SaveData(wxString& strError)
{
	ClientColumn* pColumn;
	int col, nColumns = m_arrColumns.GetCount();
	wxArrayInt arrColsToRemove;
	const char* szName;
	EVXAStatus evxaStatus;
	bool bHasChanged = false;

	ProgramControl* program = TesterObjects::getProgram();
	TestheadConnection* testhead = TesterObjects::getTestheadConnection();

	strError.Empty();

	for(col = 0;   col < nColumns;   ++col)
	{
		pColumn = m_arrColumns[col];

		if(pColumn->IsChanged())
		{
			unsigned int streamMask = pColumn->m_clientCurrent.GetStreamsMask();

			if(pColumn->IsNameOrTypeChanged())
			{
				// Delete old client if there was one
				//------------------------------------
				if(!pColumn->m_clientEvxioTable.IsEmpty())
				{
					szName = pColumn->m_clientEvxioTable.GetName();

					//PrintTimeMessage("Deleting client %s\n", szName); <-- Do it later during integration if necessary

					program->clearStatus();
					evxaStatus = program->delClient((char*)szName, pColumn->m_clientEvxioTable.GetType());
					if(evxaStatus != EVXA::OK)
					{
						strError += wxString::Format("*  Deleting client \"%s\":\n   %s", szName,
															testhead->getStatusBuffer());
//  				  errMgr->issue(ERR_ERROR,
//  								"Deleting client \"%s\":\n   %s", szName,
//  								testhead->getStatusBuffer());
					}
				}

				// If there id \sa data to save...
				//---------------------------------
				if(!pColumn->m_clientCurrent.IsEmpty())
				{
					szName = pColumn->m_clientCurrent.GetName();
					char* szNewName;

					// If socket - check that data set is complete
					//----------------------------------------------
					if(pColumn->m_clientCurrent.GetType() == EV_IO_TYPE_SOCKET
						&&   0 == strlen(pColumn->m_clientCurrent.GetSocketCmd()))
					{
						strError += wxString::Format("*  No Socket Path specified for socket client %s.\n    Client will not be created.",
														pColumn->m_clientCurrent.GetName());
//  					errMgr->issue(ERR_ERROR,
//  									"No Socket Path specified for socket client %s.\nClient will not be created.",
//  									pColumn->m_clientCurrent.GetName());
						pColumn->Clear(true);

						arrColsToRemove.Add(col);

						continue;
					}

					// Save the stream as a new client
					//---------------------------------

//  				PrintTimeMessage("Adding client %s\n", szName);
					program->clearStatus();
					evxaStatus = program->addClient( (char*)szName,
													 pColumn->m_clientCurrent.GetType(),
													 pColumn->m_clientCurrent.GetFlush(),
													 streamMask,
													 (char*)pColumn->m_clientCurrent.GetSocketCmd(),
													 "IO Streams Setup", //( char* )tool_display_name(),
													 szNewName);
					if (evxaStatus !=  EVXA::OK)
					{
						strError += wxString::Format("*  Adding client \"%s\":\n   %s", szName,
															program->getStatusBuffer());
//  					errMgr->issue(ERR_ERROR,
//  									"Adding client \"%s\":\n   %s",
//  									szName,
//  									program->getStatusBuffer());
						pColumn->Clear(true);
					}
					else
					{
						// ???pColumn->m_clientCurrent.SetName(szNewName);
//  					invoke_client( new_name, ccol->current.getType() );
						pColumn->Initialize(szNewName,  //pColumn->m_clientCurrent.GetName(),
											pColumn->m_clientCurrent.GetType(),
											pColumn->m_clientCurrent.GetFlush(),
											streamMask,
											pColumn->m_clientCurrent.GetSocketCmd(),
											true);
					}
				}
				else if(!pColumn->m_clientRemoved.IsEmpty())
				{
					// Remove client from internal data.
					//-----------------------------------
					arrColsToRemove.Add(col);
				}
			}   // end of if(pColumn->IsNameOrTypeChanged())
			else
			{
				// Only events On/Off state was changed.
				//--------------------------------------

//  			  PrintTimeMessage("Modifying streams for client %s\n",
//  							   pColumn->current.getName());
				testhead->clearStatus();

				// ...so, change only stream state mask in existing client
				//---------------------------------------------------------
				evxaStatus = testhead->setStreams((char*)pColumn->m_clientCurrent.GetName(),
												  pColumn->m_clientCurrent.GetType(),
												  streamMask);

				if(evxaStatus !=  EVXA::OK)
				{
					strError += wxString::Format("*  Modifying client \"%s\":\n   %s",
													pColumn->m_clientCurrent.GetName(),
													testhead->getStatusBuffer());
//  				  errMgr->issue(ERR_ERROR,
//  								"Modifying client \"%s\":\n   %s",
//  								pColumn->m_clientCurrent.GetName(),
//  								testhead->getStatusBuffer());

				}

				// Make pColumn->m_clientEvxioTable == pColumn->m_clientCurrent
				// and pColumn->m_clientRemoved emty. (in this weird way)
				//---------------------------------------------------------------
				pColumn->Initialize(pColumn->m_clientCurrent.GetName(),
									pColumn->m_clientCurrent.GetType(),
									pColumn->m_clientCurrent.GetFlush(),
									streamMask,
									pColumn->m_clientCurrent.GetSocketCmd(), true);

//  			  // update the saved streams in the optool client_table...
//  			  update_client_streams(ccol->current.getName(),
//  									ccol->current.getType(),
//  									stream_mask);
			}

			bHasChanged = true;
		}
		else if(!pColumn->m_clientRemoved.IsEmpty())
		{
			// We have a newly created and removed client. Make no changes in evxa.
			//-----------------------------------------------------------------------
			arrColsToRemove.Add(col);
		}
		else
		{
//  		PrintTimeMessage("Client %s was not changed\n", pColumn->m_clientCurrent.GetName());
		}
	}

	// Remove columns marked to be removed
	//-------------------------------------
	col = arrColsToRemove.GetCount();
	if(col > 0)
	{
		while(col--)
		{
			m_arrColumns.RemoveAt(arrColsToRemove[col]);
		}

		bHasChanged = true;
	}

	return bHasChanged;
}


int DataContainer::GetFreePrinters(wxArrayString& sarrPrinters, int* pndxDefaultPrinter)
{
	char** pszPrinters;
	int defPrinterPos = -1;

	// Pre-initialization
	sarrPrinters.Empty();
	if(pndxDefaultPrinter)
		*pndxDefaultPrinter = -1;

	int nmbPrinters = ltxprint_printers(&pszPrinters, &defPrinterPos);

	int n, nColumns = m_arrColumns.GetCount();

	for(int i = 0;   i < nmbPrinters;   ++i)
	{
		n = nColumns;
		while(n--)
		{
			if(m_arrColumns[n]->IsNameMatched(pszPrinters[i], EV_IO_TYPE_PRINTER))
				break;
		}

		if(n < 0)
		{
			if(pndxDefaultPrinter  &&  i + 1 == defPrinterPos)
				*pndxDefaultPrinter = sarrPrinters.GetCount();

			sarrPrinters.Add(pszPrinters[i]);
		}
	}

	return sarrPrinters.GetCount();
}


