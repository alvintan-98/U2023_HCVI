#include <iostream>
#include <string>
#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <wx/textctrl.h>
#include <wx/choicdlg.h>
#include "CSCQAFApp.h"
#include "CSCQAFFrame.h"
#include "CSCQAFRun.h"
#include "CSCQAFResultDialog.h"
#include "CSCQAFOutputTextCtrl.h"
#include "qafFilterProps.h"
#include "utility.h"

#define FILE_TEXT_WIDTH 220

qafFrame *qafFrame::m_instance = 0;

BEGIN_EVENT_TABLE(qafFrame, wxFrame)
	EVT_CLOSE(qafFrame::onClose)
	EVT_MENU(wxID_EXIT, qafFrame::onExit)
	EVT_MENU(QAF_ONLINE_HELP, qafFrame::OnOnlineHelp)
	EVT_MENU(QAF_VERSION_HELP, qafFrame::OnVersionHelp)
	EVT_MENU(QAF_SAVE_RESULTS, qafFrame::OnSaveResults)
	EVT_MENU(QAF_SETENV_CMD, qafFrame::OnSetenvCmd)
	EVT_BUTTON(QAF_DIR_BROWSE_ID,	qafFrame::OnQafDirBrowse)
	EVT_BUTTON(QAF_FILTER_TESTS_ID,	qafFrame::OnFilterTests)
	EVT_BUTTON(QAF_RUN_TESTS_ID,	qafFrame::OnRunTests)
	EVT_BUTTON(QAF_CLEAN_TESTS_ID,	qafFrame::OnCleanTests)
	EVT_BUTTON(QAF_STOP_TESTS_ID,	qafFrame::OnStopTests)
	EVT_BUTTON(QAF_DISP_QAC_ID,	qafFrame::OnDisplayCriteria)
	EVT_CHECKBOX(QAF_RUN_FAIL_ONLY_ID,	qafFrame::OnFailOnly)
	EVT_CHECKBOX(QAF_RUN_PEND_ONLY_ID, qafFrame::OnPendingOnly)
	EVT_CHECKBOX(QAF_MODE_OFFLINE_ID,	qafFrame::OnOffline)
	EVT_CHECKBOX(QAF_MODE_ONLINE_ID,	qafFrame::OnOnline)
	EVT_CHECKBOX(QAF_RUN_PUT_ID,    qafFrame::OnRunPut)
	EVT_TEXT(QAF_PUT_RUN_COUNT_ID, qafFrame::OnChangeRunCounte)
	EVT_CHECKBOX(QAF_RUN_SIM_MODE_ID,    qafFrame::OnRunSimMode)
    
END_EVENT_TABLE()

static const std::string defaultTitle("Automated QA Framework");

qafFrame::qafFrame(wxWindow *parent, wxWindowID id, const wxString& title,
  const wxPoint& pos, const wxSize& size, long style, const wxString& name)
  : wxFrame(parent, id, title, pos, size, style, name),
	m_suite(0),
	m_splitter(0),
        m_online(false),
        m_savedResults(true),
        m_strPut(""),
        m_strRunCount("1")
{
	m_instance = this;
        m_lb = 0xFFFFFFFF;

	// Create the async process manager
	m_asyncProcessManager = new cscAsyncProcessManager(this, -1);

	setTitle();

	wxMenuBar *menuBar = new wxMenuBar();
	wxMenu *menu = new wxMenu();
	menu->Append(QAF_SAVE_RESULTS, "Save Results...");
	menu->Append(wxID_EXIT, "Exit");
	menuBar->Append(menu, "&File");
	menu = new wxMenu();
	menu->Append(QAF_SETENV_CMD, "setenv command");
	menuBar->Append(menu, "Tools");
	menu = new wxMenu();
	menu->Append(QAF_ONLINE_HELP, "Online &Help");
	menu->Append(QAF_VERSION_HELP, "&About QAF...");
	menuBar->Append(menu, "Help");
	SetMenuBar(menuBar);

	SetStatusBar(new wxStatusBar(this, QAF_STATUS_BAR_ID, wxST_SIZEGRIP));
	m_statusMessages[Initialized] = "Initialized";
	m_statusMessages[Ready] = "Ready";
	m_statusMessages[Running] = "Testing...";
	m_statusMessages[Stopping] = "Stopping...";
	m_statusMessages[Stopped] = "Testing Stopped";
	m_statusMessages[Done] = "Tests Complete";
	wxCoord maxWidth = 0;
	wxClientDC dc(this);
	for (std::map<ToolStatus,wxString>::const_iterator
	  msgPos = m_statusMessages.begin(); msgPos != m_statusMessages.end();
	  ++msgPos) {
		wxCoord w, h;
		dc.GetTextExtent(msgPos->second + "M", &w, &h);
		maxWidth = w > maxWidth ? w : maxWidth;
	}
	int widths[2];
	widths[0] = static_cast<int>(maxWidth);
	widths[1] = -1;
	GetStatusBar()->SetFieldsCount(2, widths);

	m_splitter = new wxSplitterWindow(this, QAF_SPLITTER_ID,
	  wxDefaultPosition, wxDefaultSize,  wxSP_3D|wxSP_LIVE_UPDATE);
	m_splitter->SetMinimumPaneSize(50);

	wxPanel* topSplitterPane = new wxPanel(m_splitter, -1);
	wxPanel* bottomSplitterPane = new wxPanel(m_splitter, -1);
	//	wxScrolledWindow* topSplitterPane = new wxScrolledWindow(m_splitter, -1);
	//	wxScrolledWindow* bottomSplitterPane = new wxScrolledWindow(m_splitter);


	wxStaticText* label;

	wxBoxSizer* topSizer = new wxBoxSizer(wxVERTICAL);
	topSplitterPane->SetAutoLayout(true);
	topSplitterPane->SetSizer(topSizer);

	wxStaticBoxSizer* contentSizer = new wxStaticBoxSizer(new wxStaticBox(topSplitterPane, -1, wxT("")), wxVERTICAL);

	// Put the working content into a grid sizer
	wxFlexGridSizer* qafBaseGridSizer = new wxFlexGridSizer(1,4, 5, 5);
	qafBaseGridSizer->AddGrowableCol(1);

	label = new wxStaticText(topSplitterPane, -1, wxT("QA Framework Test Cases Directory"));
	qafBaseGridSizer->Add(label, 0, wxALIGN_LEFT, 0);

	m_qafBaseTextCtrl = 
	  new wxTextCtrl(topSplitterPane, QAF_BASE_DIR_ID, wxEmptyString, wxDefaultPosition, 
			 wxSize(FILE_TEXT_WIDTH,-1));

	// Set the default value to the environment variable if specified
	wxString path;
	::wxGetEnv("DMD_QA_TESTCASE_REPOSITORY", &path);
	if (!path.IsEmpty()) {
	  m_qafBaseTextCtrl->SetValue(path);
	} else {
	  // Use CWD
	  m_qafBaseTextCtrl->SetValue(::wxGetCwd());
	}
	
	qafBaseGridSizer->Add(m_qafBaseTextCtrl, 1, wxEXPAND | wxALIGN_CENTER_VERTICAL);
	m_qafBaseBrowseButton = new wxButton(topSplitterPane, QAF_DIR_BROWSE_ID, wxT("..."));
	m_qafBaseBrowseButton->SetToolTip(wxT("Browse to set the base QA Framework test case directory"));
	qafBaseGridSizer->Add(m_qafBaseBrowseButton, 0, wxALIGN_RIGHT|wxALIGN_BOTTOM);

	contentSizer->Add(0,4);
	contentSizer->Add(qafBaseGridSizer, 0, wxEXPAND, 0);

// Add the Filters
	wxStaticBoxSizer* filterSizer = new wxStaticBoxSizer(new wxStaticBox(
          topSplitterPane, -1, "Test Filters"), wxVERTICAL);

	// Put the filters into a grid
	wxFlexGridSizer* filterGridSizer = new wxFlexGridSizer(1,5, 5, 5);


	// Software Version
	const wxString swVersionChoices[] = {
	  wxT("x.x.x"),
	  wxT("1.3.0"),
	  wxT("1.3.1"),
	  wxT("1.3.2"),
	  wxT("1.4.0"),
	  wxT("1.4.1"),
	  wxT("1.5.0"),
	  wxT("1.5.1"),
	  wxT("1.5.2"),
	  wxT("1.5.3"),
	  wxT("2.0.0"),
	  wxT("2.1.0")
	};

	m_swVersionChoiceCtrl = 
	  new wxChoice(topSplitterPane, QAF_SW_VERSION_ID, wxDefaultPosition, wxDefaultSize, 12,
		       swVersionChoices, 0);
	m_swVersionChoiceCtrl->SetSelection(0);
	m_swVersionChoiceCtrl->SetToolTip("Select SW Version being tested (ex: 1.5.2)");

	filterSizer->Add(0,4);
	wxStaticBoxSizer* swVersionFilter = new wxStaticBoxSizer(new wxStaticBox(
	  topSplitterPane, -1, "SW Filter"), wxHORIZONTAL);
	swVersionFilter->Add(m_swVersionChoiceCtrl);
	filterGridSizer->Add(swVersionFilter, 1, wxEXPAND, 0);

	// Test Type Filter
	m_typeFuncCB = new wxCheckBox(topSplitterPane, QAF_TYPE_FUNC_ID, "Functional ");
	m_typeFuncCB->SetToolTip("Run Functional Tests ");
	m_typeFuncCB->SetValue(true);
	m_typeRegrCB = new wxCheckBox(topSplitterPane, QAF_TYPE_REGR_ID, "Regression ");
	m_typeRegrCB->SetToolTip("Run Regression Tests ");
	m_typeRegrCB->SetValue(true);
	m_typePerfCB = new wxCheckBox(topSplitterPane, QAF_TYPE_PERF_ID, "Performance ");
	m_typePerfCB->SetToolTip("Run Performance Tests ");
	m_typePerfCB->SetValue(true);

	wxStaticBoxSizer* testTypeFilter = new wxStaticBoxSizer(new wxStaticBox(
	  topSplitterPane, -1, "Test Type Filter"), wxHORIZONTAL);
	testTypeFilter->Add(m_typeFuncCB);
	testTypeFilter->Add(m_typeRegrCB);
	testTypeFilter->Add(m_typePerfCB);
	filterGridSizer->Add(testTypeFilter, 1, wxEXPAND, 0);

	// Test Mode Filter
	m_modeOnlineCB = new wxCheckBox(topSplitterPane, QAF_MODE_ONLINE_ID, "Online ");
	m_modeOnlineCB->SetToolTip("Run Online Tests ");
	m_modeOnlineCB->SetValue(true);
	m_modeOfflineCB = new wxCheckBox(topSplitterPane, QAF_MODE_OFFLINE_ID, "Offline ");
	m_modeOfflineCB->SetToolTip("Run Offline Tests ");
	m_modeOfflineCB->SetValue(true);

	wxStaticBoxSizer* testModeFilter = new wxStaticBoxSizer(new wxStaticBox(
	  topSplitterPane, -1, "Test Mode Filter"), wxHORIZONTAL);
	testModeFilter->Add(m_modeOnlineCB);
	testModeFilter->Add(m_modeOfflineCB);
	filterGridSizer->Add(testModeFilter, 1, wxEXPAND, 0);

	// Program Filter
	m_progDmdExeCB = new wxCheckBox(topSplitterPane, QAF_PROG_DMD_EXE_ID, "dmd_exe ");
	m_progDmdExeCB->SetToolTip("Run dmd_exe Tests");
	m_progDmdExeCB->SetValue(true);
	m_progDscCB = new wxCheckBox(topSplitterPane, QAF_PROG_DMD_EXE_ID, "dsc ");
	m_progDscCB->SetToolTip("Run STIL Compiler (dsc) Tests");
	m_progDscCB->SetValue(true);
	m_progApgcCB = new wxCheckBox(topSplitterPane, QAF_PROG_DSC_ID, "apgc ");
	m_progApgcCB->SetToolTip("Run APG Compiler (apgc) Tests");
	m_progApgcCB->SetValue(true);
	m_progLinkCB = new wxCheckBox(topSplitterPane, QAF_PROG_DSC_ID, "Link ");
	m_progLinkCB->SetToolTip("Run Diamond Linker (Link) Tests");
	m_progLinkCB->SetValue(true);
	m_progScriptCB = new wxCheckBox(topSplitterPane, QAF_PROG_SCRIPT_ID, "Script ");
	m_progScriptCB->SetToolTip("Run Script (.scr) File Tests");
	m_progScriptCB->SetValue(true);
	m_progHUTCB = new wxCheckBox(topSplitterPane, QAF_PROG_HUT_ID, "HUT ");
	m_progHUTCB->SetToolTip("Run Hardware Unit Test (.ut)");
	m_progHUTCB->SetValue(true);
	m_progAUTCB = new wxCheckBox(topSplitterPane, QAF_PROG_AUT_ID, "AUT ");
	m_progAUTCB->SetToolTip("Run Application Unit Test (.ut)");
	m_progAUTCB->SetValue(true);

	wxStaticBoxSizer* testProgramFilter = new wxStaticBoxSizer(new wxStaticBox(
	  topSplitterPane, -1, "Test Program Filter"), wxHORIZONTAL);
	testProgramFilter->Add(m_progDmdExeCB);
	testProgramFilter->Add(m_progDscCB);
	testProgramFilter->Add(m_progApgcCB);
	testProgramFilter->Add(m_progLinkCB);
	testProgramFilter->Add(m_progScriptCB);
	testProgramFilter->Add(m_progHUTCB);
	testProgramFilter->Add(m_progAUTCB);
	filterGridSizer->Add(testProgramFilter, 1, wxEXPAND, 0);

	// Tester Filter
	m_testerDCB = new wxCheckBox(topSplitterPane, QAF_TESTER_D10, "D ");
	m_testerDCB->SetToolTip("D10 Tests ");
	m_testerDCB->SetValue(true);
	m_testerXCB = new wxCheckBox(topSplitterPane, QAF_TESTER_X, "X ");
	m_testerXCB->SetToolTip("X-Series Tests ");
	m_testerXCB->SetValue(false);
	m_testerPCB = new wxCheckBox(topSplitterPane, QAF_TESTER_PHOENIX, "Dx ");
	m_testerPCB->SetToolTip("Diamondx Tests ");
	m_testerPCB->SetValue(false);

	wxStaticBoxSizer* testerFilter = new wxStaticBoxSizer(new wxStaticBox(
	  topSplitterPane, -1, "Tester Filter"), wxHORIZONTAL);
	testerFilter->Add(m_testerDCB);
	testerFilter->Add(m_testerXCB);
	testerFilter->Add(m_testerPCB);
	filterGridSizer->Add(testerFilter, 1, wxEXPAND, 0);

	// Add the above filters to the main filter sizer
	filterSizer->Add(filterGridSizer, 1, wxEXPAND, 0);

	CSCQafFilterOptions& options = qafFilterProps::getInstance()->getOptions();
	wxArrayString fixtureChoices;
	std::map<std::string, long unsigned int>fixtureTypes = options.getFixtureType();
	std::map<std::string, long unsigned int>::const_iterator ftPos;
	for (ftPos = fixtureTypes.begin(); ftPos != fixtureTypes.end(); ++ftPos) {	
	  wxString choice;
	  stringTowxString((*ftPos).first, choice);
	  fixtureChoices.Add(choice);
	}
	m_fixtureRadioBox = new wxRadioBox(topSplitterPane, QAF_FIX_RADIO_ID, 
					   "Test Fixture Filter", 
					   wxDefaultPosition, wxDefaultSize,
					   fixtureChoices, 2, wxRA_SPECIFY_ROWS);
	m_fixtureRadioBox->SetStringSelection("Any");
	filterSizer->Add(m_fixtureRadioBox, 1, wxEXPAND, 0);

	// Now add the filters to the main page
	contentSizer->Add(filterSizer, 0, wxEXPAND, 0);

	// Add Control Buttons
	wxStaticBoxSizer* buttonSizer = new wxStaticBoxSizer(new wxStaticBox(topSplitterPane, -1, 
									     ""), wxHORIZONTAL);
	// Add Filter Checkbox
	buttonSizer->Add(4,0);
	m_filterAddCB = new wxCheckBox(topSplitterPane, QAF_FILTER_ADD_ID, wxT("Add"));
	m_filterAddCB->SetToolTip("Add new filtered tests to grid; Do not clear grid");
	buttonSizer->Add(m_filterAddCB, 0, wxALIGN_LEFT|wxALIGN_BOTTOM);

	// Filter Tests button
	buttonSizer->Add(4,0);
	m_filterTests = new wxButton(topSplitterPane, QAF_FILTER_TESTS_ID, wxT("Filter Tests"));
	m_filterTests->SetToolTip("Reload the test grid using the selected filters");
	buttonSizer->Add(m_filterTests, 0, wxALIGN_LEFT|wxALIGN_BOTTOM);

	// Clean Check Box
	buttonSizer->Add(4,0);
	m_runCleanCB = new wxCheckBox(topSplitterPane, QAF_RUN_CLEAN_ID, wxT("Clean"));
	m_runCleanCB->SetToolTip("Make clean before Running each test listed in the grid");
	buttonSizer->Add(m_runCleanCB, 0, wxALIGN_LEFT|wxALIGN_BOTTOM);

	// Debug Check Box
	buttonSizer->Add(4,0);
	m_runDebugCB = new wxCheckBox(topSplitterPane, QAF_RUN_DEBUG_ID, wxT("Debug"));
	m_runDebugCB->SetToolTip("Enable Debug Messages when Running each test listed in the grid");
	buttonSizer->Add(m_runDebugCB, 0, wxALIGN_LEFT|wxALIGN_BOTTOM);

	// FailOnly Check Box
	buttonSizer->Add(4,0);
	m_runFailOnlyCB = new wxCheckBox(topSplitterPane, QAF_RUN_FAIL_ONLY_ID, wxT("Fail Only"));
	m_runFailOnlyCB->SetToolTip("Rerun failed tests only");
	buttonSizer->Add(m_runFailOnlyCB, 0, wxALIGN_LEFT|wxALIGN_BOTTOM);

	// PendingOnly Check Box
	buttonSizer->Add(4,0);
	m_runPendingOnlyCB = new wxCheckBox(topSplitterPane, QAF_RUN_PEND_ONLY_ID, wxT("Pending Only"));
	m_runPendingOnlyCB->SetToolTip("Run pending tests only");
	buttonSizer->Add(m_runPendingOnlyCB, 0, wxALIGN_LEFT|wxALIGN_BOTTOM);

	// Query Load Board Check Box
	buttonSizer->Add(4,0);
	m_runQueryLoadboardCB = new wxCheckBox(topSplitterPane, QAF_RUN_QUERY_LOADBOARD_ID, wxT("Query Loadboard"));
	m_runQueryLoadboardCB->SetToolTip("Query user to install the correct load board");
	buttonSizer->Add(m_runQueryLoadboardCB, 0, wxALIGN_LEFT|wxALIGN_BOTTOM);

	//Sim Check box
	buttonSizer->Add(4,0);
	m_runSimMode_CB = new wxCheckBox(topSplitterPane, QAF_RUN_SIM_MODE_ID,  wxT("Sim"));
	m_runSimMode_CB->SetToolTip("Run tests in simulation mode");
	buttonSizer->Add(m_runSimMode_CB, 0, wxALIGN_LEFT|wxALIGN_BOTTOM);

	buttonSizer->Add(4,0);
	m_runTests = new wxButton(topSplitterPane, QAF_RUN_TESTS_ID, wxT("Run Tests"));
	m_runTests->SetToolTip("Run the tests listed in the grid");
	buttonSizer->Add(m_runTests, 0, wxALIGN_LEFT|wxALIGN_BOTTOM);
	m_runTests->Disable();

	buttonSizer->Add(4,0);
	m_stopTests = new wxButton(topSplitterPane, QAF_STOP_TESTS_ID, wxT("Stop Tests"));
	m_stopTests->SetToolTip("Stop running tests aftet the current test completes.");
	buttonSizer->Add(m_stopTests, 0, wxALIGN_LEFT|wxALIGN_BOTTOM);
	m_stopTests->Disable();

	buttonSizer->Add(4,0);
	m_cleanTests = new wxButton(topSplitterPane, QAF_CLEAN_TESTS_ID, wxT("Clean Tests"));
	m_cleanTests->SetToolTip("\"make clean\" on all tests listed in the grid");
	buttonSizer->Add(m_cleanTests, 0, wxALIGN_LEFT|wxALIGN_BOTTOM);
	m_cleanTests->Disable();

	buttonSizer->Add(4,0);
	m_dispQac = new wxButton(topSplitterPane, QAF_DISP_QAC_ID, wxT("Show Criteria"));
	m_dispQac->SetToolTip("Display the criteria for the selected rows.");
	buttonSizer->Add(m_dispQac, 0, wxALIGN_LEFT|wxALIGN_BOTTOM);
	m_dispQac->Disable();
    
	// Performance Unit Test Check Box
	buttonSizer->Add(4,0);
	m_runPUT_CB = new wxCheckBox(topSplitterPane, QAF_RUN_PUT_ID, wxT("PUT"));
	m_runPUT_CB->SetToolTip("Performance Unit Test");
	buttonSizer->Add(m_runPUT_CB, 0, wxALIGN_LEFT|wxALIGN_BOTTOM);

	buttonSizer->Add(4,0);
	m_runPUT_TextCtrl = new wxTextCtrl(topSplitterPane, QAF_PUT_RUN_COUNT_ID, _T("1"), wxDefaultPosition, wxDefaultSize);
	m_runPUT_TextCtrl->Disable();
	buttonSizer->Add(m_runPUT_TextCtrl, 0, wxALIGN_LEFT|wxALIGN_BOTTOM);
    

	contentSizer->Add(buttonSizer, 0, wxEXPAND, 0);

	wxBoxSizer* gridSizer = new wxBoxSizer(wxVERTICAL);
	m_grid = new wxGrid(topSplitterPane, -1, wxDefaultPosition, 
			    wxDefaultSize, wxWANTS_CHARS);

	m_grid->CreateGrid(0, 7);
	m_grid->SetColLabelValue(GRID_TEST_NAME, "Test Case");
	m_grid->SetColMinimalWidth(GRID_TEST_NAME, 300);
	m_grid->SetColSize(GRID_TEST_NAME, 300);

	m_grid->SetColLabelValue(GRID_TEST_TYPE, "Test Type");
	m_grid->SetColMinimalWidth(GRID_TEST_TYPE, 50);
	m_grid->SetColSize(GRID_TEST_TYPE, 70);

	m_grid->SetColLabelValue(GRID_TEST_STATUS, "Status");
	m_grid->SetColMinimalWidth(GRID_TEST_STATUS, 50);
	m_grid->SetColSize(GRID_TEST_STATUS, 75);

	m_grid->SetColLabelValue(GRID_TEST_RESULT, "Result");
	m_grid->SetColMinimalWidth(GRID_TEST_RESULT, 50);
	m_grid->SetColSize(GRID_TEST_RESULT, 50);

	m_grid->SetColLabelValue(GRID_TEST_TIME, "Time");
	m_grid->SetColMinimalWidth(GRID_TEST_TIME, 50);
	m_grid->SetColSize(GRID_TEST_TIME, 50);

	m_grid->SetColLabelValue(GRID_TEST_REASON, "Fail Reason");
	m_grid->SetColMinimalWidth(GRID_TEST_REASON, 250);
	m_grid->SetColSize(GRID_TEST_REASON, 250);

	m_grid->SetColLabelValue(GRID_LOAD_BOARD, "LB");
	m_grid->SetColMinimalWidth(GRID_LOAD_BOARD, 150);
	m_grid->SetColSize(GRID_LOAD_BOARD, 150);
	m_grid->ForceRefresh();
	
	gridSizer->Add(m_grid, 1, wxEXPAND, 0);

	contentSizer->Add(gridSizer, 1, wxEXPAND, 0);	

	// @@@ Add more to the topSplitterPane here

	topSizer->Add(contentSizer, 1, wxEXPAND, 0);

	// NOW THE BOTTOM SPLITTER	

	wxBoxSizer* bottomSizer = new wxBoxSizer(wxVERTICAL);

	wxStaticBoxSizer* textSizer = new wxStaticBoxSizer(new wxStaticBox(
	  bottomSplitterPane, -1, "Output"), wxHORIZONTAL);
	m_testText = 
	  new CSCQAFOutputTextCtrl (bottomSplitterPane, -1, wxEmptyString, 
			 wxDefaultPosition, wxDefaultSize, 
			 wxTE_MULTILINE | wxHSCROLL | wxTE_READONLY);
	textSizer->Add(m_testText, 1, wxEXPAND);
	m_testText->SetFont(wxFont(m_testText->GetFont().GetPointSize(), 
				   wxMODERN, wxNORMAL, wxNORMAL, 0, ""));

	bottomSizer->Add(textSizer, 1, wxEXPAND, 0);

	bottomSplitterPane->SetAutoLayout(true);
	bottomSplitterPane->SetSizer(bottomSizer);

	m_splitter->SplitHorizontally(topSplitterPane, bottomSplitterPane, 360);
	m_splitter->Layout();

	setStatus(Initialized);

	Layout();


	//	SetSizer( mainSizer );
	// SetAutoLayout(TRUE);
	//	SetSizer( mainSizer );
	//	mainSizer->Fit( this );
	//	mainSizer->SetSizeHints( this );
	//	Centre( wxBOTH );

	Show(true);
}

// Put the hostname, mode (on/offline) and release of view into the title 
void qafFrame::setTitle()
{
	struct stat fileStat; // For file existance test
	wxString hostinfo;
	std::string cmd;
	char tmpfilename[32];
	pid_t tis_pid;

	tis_pid = getpid();

	// Get the hostname
	m_hostinfo = ::wxGetHostName();
	hostinfo = "  (" + m_hostinfo;

	// Save syscon info
	sprintf(tmpfilename, "/tmp/syscon_%d.txt", tis_pid);
	if (stat(tmpfilename, &fileStat) == 0) { 
	  ::unlink(tmpfilename);
	}
	std::string sysfilename(tmpfilename);
	cmd = "syscon > " + sysfilename;
	if (system(cmd.c_str()) == 0) {
	  if (stat(tmpfilename, &fileStat) == 0) {
	    cmd = "grep Mode " + sysfilename + " | grep online > /dev/null";
	    if (system(cmd.c_str()) == 0) {
	      hostinfo += ":Online)";
	      m_online = true;
	    } else {
	      hostinfo += ":Offline)";
	      m_online = false;
	    }
	  }
	}
	::unlink(tmpfilename);

	sprintf(tmpfilename, "/tmp/sysinfo.%d", tis_pid);
	sysfilename = tmpfilename;

	// See if it is a view or a release. Then put it in too
	cmd = "version_info > " + sysfilename;
	if (system(cmd.c_str()) == 0) {
	  if (stat(tmpfilename, &fileStat) == 0) {
	    cmd = "grep Product " + sysfilename + " | grep N/A > /dev/null";
	    if (system(cmd.c_str()) != 0) {
	      FILE *fd;
	      fd = fopen(tmpfilename, "r");
	      char release[128];
	      fgets(release, 127, fd);
	      fclose(fd);
	      ::unlink(tmpfilename);
	      // Release will be "Product Version: vX.X.X_BLDX"
	      wxString wxRelease(release);
	      m_release = wxRelease.AfterFirst(':');
	      m_view.Empty();
	      hostinfo += "  Release: " + m_release;
	    } else {
	      sprintf(tmpfilename, "/tmp/lsview.%d", tis_pid);
	      sysfilename = tmpfilename;
	      // Use the view name
	      cmd = "cleartool lsview -cview > " + sysfilename;
	      if (system(cmd.c_str()) == 0) {
		if (stat(tmpfilename, &fileStat) == 0) {
		  FILE *fd;
		  fd = fopen(tmpfilename, "r");
		  char view[128];
		  fgets(view, 127, fd);
		  fclose(fd);
		  ::unlink(tmpfilename);
		  // View will be "* viewName viewDir"
		  wxString wxView(view);
		  m_view = wxView.AfterFirst(' ').BeforeLast(' ');
		  m_release.Empty();
		  hostinfo += "  View: " + m_view;
		}
	      }
	    }
	    ::unlink(tmpfilename);
	  }
	} else {
	  // Unison
	  m_release.Empty();
	  // Use the view name if it is set
	  sprintf(tmpfilename, "/tmp/lsview.%d", tis_pid);
	  sysfilename = tmpfilename;
	  // Use the view name
	  cmd = "cleartool lsview -cview > " + sysfilename;
	  if (system(cmd.c_str()) == 0) {
	    if (stat(tmpfilename, &fileStat) == 0) {
	      FILE *fd;
	      fd = fopen(tmpfilename, "r");
	      char view[128];
	      fgets(view, 127, fd);
	      fclose(fd);
	      ::unlink(tmpfilename);
	      // View will be "* viewName viewDir"
	      wxString wxView(view);
	      m_view = wxView.AfterFirst(' ').BeforeLast(' ');
	      m_release.Empty();
	      hostinfo += ") View: " + m_view;
	    }
	  } else {
	    // Use the build name
	    sprintf(tmpfilename, "/tmp/which_ltx.%d", tis_pid);
	    sysfilename = tmpfilename;
	    cmd = "/opt/ltx/ltx_os/service/build_version > " + sysfilename;
	    if (system(cmd.c_str()) == 0) {
	      if (stat(tmpfilename, &fileStat) == 0) {
		FILE *fd;
		fd = fopen(tmpfilename, "r");
		char build[128];
		fgets(build, 127, fd);
		fclose(fd);
		::unlink(tmpfilename);
		wxString wxBuild(build);
		m_view = wxBuild;
		hostinfo += ") Build: " + m_view;
	      }
	    }
	  }
	}
	
	wxString title(defaultTitle.c_str());
	title += " " + hostinfo;
	SetTitle(title);
}

void qafFrame::OnQafDirBrowse(wxCommandEvent &event)
{
    wxString path;
    wxString current;
    if ( !m_qafBaseTextCtrl->GetValue().IsEmpty() )
    {
	current = m_qafBaseTextCtrl->GetValue();
	current.Append("/");
	wxFileName fn = current;
	path = fn.GetPath();
    }

    if ( event.GetEventObject() == m_qafBaseBrowseButton)
    {
	// It's a directory file control
	wxString dirname = wxDirSelector(wxT("Select Directory"), path);
	if ( !dirname.empty() ) {
		m_qafBaseTextCtrl->SetValue(dirname);
	}
    }
}

void qafFrame::OnFilterTests(wxCommandEvent &event)
{
    std::string qafBase;
    wxStringTostring(m_qafBaseTextCtrl->GetValue(), qafBase);
    qafSuite* suite = new qafSuite(qafBase);

    // Tell the suite that we are calling from the GUI so it outputs to the output text ctrl
    suite->setGUI(true);

// Set the Filters
    CSCQaCriteriaOptions::QaTestType       type = CSCQaCriteriaOptions::QA_TEST_TYPE_NONE;
    CSCQaCriteriaOptions::QaProgramType    program = CSCQaCriteriaOptions::QA_PROG_NONE;
    CSCQaCriteriaOptions::QaTesterMode     mode = CSCQaCriteriaOptions::QA_TESTER_NONE;
    CSCQaCriteriaOptions::QaTesterType     testerType = CSCQaCriteriaOptions::QA_TESTER_TYPE_NONE;
    std::string swVersion;

    // SW Version
    if (m_swVersionChoiceCtrl->GetSelection() != 0) {
      std::string val;
      wxStringTostring(m_swVersionChoiceCtrl->GetString(m_swVersionChoiceCtrl->GetSelection()), val);
      suite->setSwVersionFilter(val);
    }

    // Test Type Filter
    if (m_typeFuncCB->IsChecked()) {
      type = static_cast<CSCQaCriteriaOptions::QaTestType>(CSCQaCriteriaOptions::QA_FUNCTIONAL_TEST | type);
    }
    if (m_typeRegrCB->IsChecked()) {
      type = static_cast<CSCQaCriteriaOptions::QaTestType>(CSCQaCriteriaOptions::QA_REGRESSION_TEST | type);
    }
    if (m_typePerfCB->IsChecked()) {
      type = static_cast<CSCQaCriteriaOptions::QaTestType>(CSCQaCriteriaOptions::QA_PERFORMANCE_TEST | type);
    }
    suite->setTypeFilter(type);

    // Test Program Filter
    if (m_progDmdExeCB->IsChecked()) {
      program = static_cast<CSCQaCriteriaOptions::QaProgramType>(CSCQaCriteriaOptions::QA_PROG_DMD_EXE | program);
    }
    if (m_progDscCB->IsChecked()) {
      program = static_cast<CSCQaCriteriaOptions::QaProgramType>(CSCQaCriteriaOptions::QA_PROG_DSC| program);
    }
    if (m_progApgcCB->IsChecked()) {
      program = static_cast<CSCQaCriteriaOptions::QaProgramType>(CSCQaCriteriaOptions::QA_PROG_APGC | program);
    }
    if (m_progLinkCB->IsChecked()) {
      program = static_cast<CSCQaCriteriaOptions::QaProgramType>(CSCQaCriteriaOptions::QA_PROG_LINK | program);
    }
    if (m_progScriptCB->IsChecked()) {
      program = static_cast<CSCQaCriteriaOptions::QaProgramType>(CSCQaCriteriaOptions::QA_PROG_SCRIPT | program);
    }
    if (m_progHUTCB->IsChecked()) {
      program = static_cast<CSCQaCriteriaOptions::QaProgramType>(CSCQaCriteriaOptions::QA_PROG_HUT_TEST | program);
    }
    if (m_progAUTCB->IsChecked()) {
      program = static_cast<CSCQaCriteriaOptions::QaProgramType>(CSCQaCriteriaOptions::QA_PROG_AUT_TEST | program);
    }
    suite->setProgramFilter(program);

    // Set the fixture filter
    CSCQafFilterOptions& options = qafFilterProps::getInstance()->getOptions();
    std::map<std::string, long unsigned int>fixtureTypes = options.getFixtureType();
    std::map<std::string, long unsigned int>::const_iterator ftPos;
    std::string fixtureSelection;
    wxStringTostring(m_fixtureRadioBox->GetStringSelection(), fixtureSelection);
    suite->setFixtureFilter(fixtureTypes[fixtureSelection]);

    //Tester Mode filter
    if (m_modeOnlineCB->IsChecked() && m_modeOfflineCB->IsChecked()) {
      mode = CSCQaCriteriaOptions::QA_TESTER_BOTH;
    } else if (m_modeOnlineCB->IsChecked()) {
      mode = CSCQaCriteriaOptions::QA_TESTER_ONLINE;
    } else {
      mode = CSCQaCriteriaOptions::QA_TESTER_OFFLINE;
    }
    suite->setModeFilter(mode);

    //Tester Type filter
    if (m_testerDCB->IsChecked()) {
      testerType = static_cast<CSCQaCriteriaOptions::QaTesterType>(CSCQaCriteriaOptions::QA_TESTER_TYPE_D | testerType);
    } 
    if (m_testerXCB->IsChecked()) {
      testerType = static_cast<CSCQaCriteriaOptions::QaTesterType>(CSCQaCriteriaOptions::QA_TESTER_TYPE_X | testerType);
    }
    if (m_testerPCB->IsChecked()) {
      testerType = static_cast<CSCQaCriteriaOptions::QaTesterType>(CSCQaCriteriaOptions::QA_TESTER_TYPE_P | testerType);
    }
    suite->setTesterTypeFilter(testerType);

    suite->createTestcases(m_runQueryLoadboardCB->IsChecked());
    if (suite->getTestCases().size() == 0) {
      wxMessageBox("Zero test cases to add.", "Filter Tests", wxOK, this);
      delete suite;
      return;
    }

    if (!m_filterAddCB->IsChecked() || (m_suite == 0)) {
      // Keep the new test suite and remove the old
      delete m_suite;
      m_suite = suite;
      std::vector<std::string> testcases = m_suite->getTestCases();

      // Clear the existing grid if not adding tests
      if (m_grid->GetNumberRows() > 0) {
	int answer = wxMessageBox("This will clear the test case grid. Do you want to Continue?", 
				  "Filter Tests", wxYES_NO, this);
	if (answer == wxNO) {
	  return;
	}
	m_grid->DeleteRows(0, m_grid->GetNumberRows());
	m_grid->ClearGrid();
	m_grid->ForceRefresh();
      }
      m_grid->AppendRows(testcases.size());

      wxString val;
      int row;
      std::vector<std::string>::iterator pos;
      for (pos = testcases.begin(), row = 0; pos != testcases.end(); ++pos, ++row) {
	stringTowxString(*pos, val);
	m_grid->SetCellValue(val, row, GRID_TEST_NAME);
	// Get the criteria options
	CSCQaCriteriaOptions& options = qaCriteriaProps::getInstance(*pos)->getOptions();
	CSCQaCriteriaOptions::QaProgramType program = options.getProgramType();
	switch (program) {
	case CSCQaCriteriaOptions::QA_PROG_DMD_EXE:
	  m_grid->SetCellValue("dmd_exe", row, GRID_TEST_TYPE);
	  break;
	case CSCQaCriteriaOptions::QA_PROG_DSC:
	  m_grid->SetCellValue("dsc", row, GRID_TEST_TYPE);
	  break;
	case CSCQaCriteriaOptions::QA_PROG_APGC:
	  m_grid->SetCellValue("apgc", row, GRID_TEST_TYPE);
	  break;	  
	case CSCQaCriteriaOptions::QA_PROG_LINK:
	  m_grid->SetCellValue("Link", row, GRID_TEST_TYPE);
	  break;
	case CSCQaCriteriaOptions::QA_PROG_SCRIPT:
	  m_grid->SetCellValue("Script", row, GRID_TEST_TYPE);
	  break;
	case CSCQaCriteriaOptions::QA_PROG_HUT_TEST:
	  m_grid->SetCellValue("HUT", row, GRID_TEST_TYPE);
	  break;
	case CSCQaCriteriaOptions::QA_PROG_AUT_TEST:
	  m_grid->SetCellValue("AUT", row, GRID_TEST_TYPE);
	  break;
	default:
	  break;
	}
	wxString loadboard;
	long unsigned int lb_num = options.getFixtureType();
	for (ftPos = fixtureTypes.begin(); ftPos != fixtureTypes.end(); ++ftPos) {	
	  // Build a string with the possible load board options
	  if (lb_num == 0xFFFFFFFF) {
	    loadboard.append("Any");	    
	    break;
	  }
	  else if (((*ftPos).second != 0xFFFFFFFF) && ((*ftPos).second & lb_num)) {
	    loadboard.append((*ftPos).first);
	    loadboard.append("|");
	  }
	}
	//	loadboard = wxString::Format("%i",lb_num);
	m_grid->SetCellValue(loadboard, row, GRID_LOAD_BOARD);
	qaCriteriaProps::getInstance()->unload();

	m_grid->SetCellValue("Pending", row, GRID_TEST_STATUS);
	m_grid->SetCellValue("N/A", row, GRID_TEST_RESULT);
	m_grid->SetCellValue("", row, GRID_TEST_TIME);
	m_grid->SetCellValue("", row, GRID_TEST_REASON);
      }
    } else {
      // Merge this new filtered list with the existing list.
      if (m_suite) {
	m_suite->mergeTestcases(suite);
      }
      delete suite;
      
      std::vector<std::string> testcases = m_suite->getTestCases();

      wxString val;
      std::vector<std::string>::iterator pos;
      for (pos = testcases.begin(); pos != testcases.end(); ++pos) {
	stringTowxString(*pos, val);
	// check if the test case is already there
	int row;
	for (row = 0; row < m_grid->GetNumberRows(); ++row) {
	  if (val.IsSameAs(m_grid->GetCellValue(row, GRID_TEST_NAME))) {
	    break;
	  }
	}
	if (row ==  m_grid->GetNumberRows()) {
	  m_grid->AppendRows(1);

	  // Get the criteria options for the Test Type
	  CSCQaCriteriaOptions& options = qaCriteriaProps::getInstance(*pos)->getOptions();
	  CSCQaCriteriaOptions::QaProgramType program = options.getProgramType();
	  switch (program) {
	  case CSCQaCriteriaOptions::QA_PROG_DMD_EXE:
	    m_grid->SetCellValue("dmd_exe", row, GRID_TEST_TYPE);
	    break;
	  case CSCQaCriteriaOptions::QA_PROG_DSC:
	    m_grid->SetCellValue("dsc", row, GRID_TEST_TYPE);
	    break;
	  case CSCQaCriteriaOptions::QA_PROG_APGC:
	    m_grid->SetCellValue("apgc", row, GRID_TEST_TYPE);
	    break;	  
	  case CSCQaCriteriaOptions::QA_PROG_LINK:
	    m_grid->SetCellValue("Link", row, GRID_TEST_TYPE);
	    break;
	  case CSCQaCriteriaOptions::QA_PROG_SCRIPT:
	    m_grid->SetCellValue("Script", row, GRID_TEST_TYPE);
	    break;
	  case CSCQaCriteriaOptions::QA_PROG_HUT_TEST:
	    m_grid->SetCellValue("HUT", row, GRID_TEST_TYPE);
	    break;
	  case CSCQaCriteriaOptions::QA_PROG_AUT_TEST:
	    m_grid->SetCellValue("AUT", row, GRID_TEST_TYPE);
	    break;
	  default:
	    break;
	  }

	  m_grid->SetCellValue(val, row, GRID_TEST_NAME);
	  m_grid->SetCellValue("Pending", row, GRID_TEST_STATUS);
	  m_grid->SetCellValue("N/A", row, GRID_TEST_RESULT);
	  m_grid->SetCellValue("", row, GRID_TEST_TIME);
	  m_grid->SetCellValue("", row, GRID_TEST_REASON);

	  wxString loadboard;
	 long unsigned int lb_num = (int) options.getFixtureType();
	     for (ftPos = fixtureTypes.begin(); ftPos != fixtureTypes.end(); ++ftPos) {  
            // Build a string with the possible load board options
                 if (lb_num == 0xFFFFFFFF) {
                     loadboard.append("Any");        
                      break;
                 }
                 else if (((*ftPos).second != 0xFFFFFFFF) && ((*ftPos).second & lb_num)) {
                     loadboard.append((*ftPos).first);
                     loadboard.append("|");
                 }
             }      
         
          // loadboard = wxString::Format("%i",lb_num);
	  m_grid->SetCellValue(loadboard, row, GRID_LOAD_BOARD);
	  qaCriteriaProps::getInstance()->unload();

	}
      }
    }

    // Set the correct button states
    m_runTests->Enable();
    m_cleanTests->Enable();
    m_dispQac->Enable();
    m_stopTests->Disable();
    m_stopTesting = false;
    m_savedResults = false;
    m_suite->setSavedResults(false);
    setStatus(Ready);
}

// These two check boxes are mutually exclusive
void qafFrame::OnPendingOnly(wxCommandEvent &event) 
{
  if (event.IsChecked()) {
    m_runFailOnlyCB->SetValue(false);
  }
}

void qafFrame::OnFailOnly(wxCommandEvent &event) 
{
  if (event.IsChecked()) {
    m_runPendingOnlyCB->SetValue(false);
  }
}

// One of the Online or Offline must always be checked
void qafFrame::OnOnline(wxCommandEvent &event) 
{
  if (!event.IsChecked()) {
    if (!m_modeOfflineCB->IsChecked()) {
      m_modeOfflineCB->SetValue(true);
    }
  }
}
void qafFrame::OnOffline(wxCommandEvent &event) 
{
  if (!event.IsChecked()) {
    if (!m_modeOnlineCB->IsChecked()) {
      m_modeOnlineCB->SetValue(true);
    }
  }
}

void qafFrame::OnChangeRunCounte(wxCommandEvent &even)
{
    if(!m_runPUT_TextCtrl->IsModified())
        return;
    
    m_strRunCount = m_runPUT_TextCtrl->GetValue();
      
    unsigned int i = 0;
    if ( '0' == m_strRunCount[0] )
    {
       m_runPUT_TextCtrl->SetValue("1");
       m_strRunCount = "1";
     }
        
    while(i < m_strRunCount.length())
    { 
        if( '0' > m_strRunCount[i] || '9' < m_strRunCount[i] )  
        {
          m_runPUT_TextCtrl->SetValue("1");
          m_strRunCount = "1";
        }

        i++;
     } 
    m_strPut = " -put " + m_strRunCount;
}

void qafFrame::OnRunPut(wxCommandEvent &event)
{
      if (!event.IsChecked()) {
        m_runPUT_TextCtrl->Disable();
        m_strPut = "";
      }
      else{
        m_runPUT_TextCtrl->Enable();
        m_strPut = " -put " + m_strRunCount;
      }
}

void qafFrame::
OnRunSimMode(wxCommandEvent &event)
{
	if (!event.IsChecked()) {
	      	m_strSimMode = "";
	}
}
		    
std::string qafFrame::
GetRunSimMode() 
{
	if (m_runSimMode_CB->IsChecked()) {
              if (m_testerType & CSCQaCriteriaOptions::QA_TESTER_TYPE_D) {			
	      	m_strSimMode = " -tester DMD ";
	      } else if (m_testerType & CSCQaCriteriaOptions::QA_TESTER_TYPE_X) {
	      	m_strSimMode = " -tester FX1 ";
	      } else {
	      	m_strSimMode = " -tester PHX ";
	      }
	}
	return m_strSimMode;
}


void qafFrame::OnStopTests( wxCommandEvent &event) 
{
  setStatus(Stopping);
  m_stopTesting = true;
}

void qafFrame::OnDisplayCriteria( wxCommandEvent &event) 
{
  qafRun *run;
  wxArrayInt rows;

  // Make cout's go to the output textControl
  ::wxStreamToTextRedirector redirect(m_testText);

  rows = m_grid->GetSelectedRows();
  if (rows.GetCount() > 0) {
    for (unsigned int i=0; i < rows.GetCount(); i++) {
      std::string testcase;
      wxStringTostring(m_grid->GetCellValue(rows.Item(i), GRID_TEST_NAME), testcase);
      run = new qafRun(this, testcase);
      run->setGUI(true); // Output to the output text control when running test      
      run->setPrint(true);
      run->Test(false);	
      delete run;
    }
  } else {
    ::wxMessageBox(wxT("Select rows to display criteria. Then hit the Show Criteria button"),
		   "QA Framework", wxOK);
  }
}

void qafFrame::OnRunTests(wxCommandEvent &event)
{
  m_savedResults = false;
  m_suite->setSavedResults(false);
  RunTests();
}

void qafFrame::OnCleanTests(wxCommandEvent &event)
{
  //Clean Tests
  qafRun *run;
  QAFStatusFlag result;
  wxArrayInt rows;
  int row;

  // Make cout's go to the output textControl
  ::wxStreamToTextRedirector redirect(m_testText);

  // Disable the run button and enable the stop button
  m_runTests->Disable();
  m_cleanTests->Disable();
  m_stopTests->Enable();
  m_dispQac->Disable();
  m_stopTesting = false;
  
  setStatus(Running);  

  // If there are rows selected in the Grid, only clean them
  rows = m_grid->GetSelectedRows();
  if (rows.GetCount() == 0) {
    // No selected rows, so run all rows
    for (unsigned int i = 0; i < m_suite->getTestCases().size(); i++) {
      rows.Add(i);
    }
  }

  // Begin going through the tests.
  for (unsigned int i = 0; i < rows.GetCount(); i++) {
      row = rows.Item(i);
      // Check for filtering of tests to run
      if (m_runFailOnlyCB->IsChecked() && m_runPendingOnlyCB->IsChecked()) {
	if (m_grid->GetCellValue(row, GRID_TEST_STATUS).IsSameAs("Pending")) {
	  continue;
	}
      }
      if (m_runFailOnlyCB->IsChecked() && 
	  (!m_grid->GetCellValue(row, GRID_TEST_RESULT).IsSameAs("Failed"))) {
	continue;
      }
      if (m_runPendingOnlyCB->IsChecked() && 
	  (!m_grid->GetCellValue(row, GRID_TEST_STATUS).IsSameAs("Pending"))) {
	continue;
      }

      // Get the test name from the row and create the run object
      std::string testName;
      wxStringTostring(m_grid->GetCellValue(row, GRID_TEST_NAME), testName);
      run = new qafRun(this, testName);

      run->setGUI(true); // Output to the output text control when running test
      if (m_runDebugCB->IsChecked()) {
	run->setDebug(true);
      }

      result = run->Clean();

      delete run;
      if (m_stopTesting) {
	setStatus(Stopped);
	break;
      }
  }

  if (!m_stopTesting) {
    setStatus(Done);
  }

  // Enable the run and display buttons and disable the stop button
  m_runTests->Enable();
  m_cleanTests->Enable();
  m_dispQac->Enable();
  m_stopTests->Disable();
  m_stopTesting = false;

}

void qafFrame::RunTests() 
{
  qafRun *run;
  QAFStatusFlag result;
  std::string failReason;
  wxString failString;
  wxArrayInt rows;
  int row;

  // Make cout's go to the output textControl
  ::wxStreamToTextRedirector redirect(m_testText);

  // Disable the run button and enable the stop button
  m_runTests->Disable();
  m_cleanTests->Disable();
  m_stopTests->Enable();
  m_dispQac->Enable();
  m_stopTesting = false;

  // If there are rows selected in the Grid, only run them
  rows = m_grid->GetSelectedRows();
  if (rows.GetCount() == 0) {
    // No selected rows, so run all rows
    for (unsigned int i = 0; i < m_suite->getTestCases().size(); i++) {
      rows.Add(i);
    }
  }
  
  // change the status to pending if re-running without filtering
  for (unsigned int i = 0; i < rows.GetCount(); i++) {
    row = rows.Item(i);
    // Check for filtering of tests to run
    if (!m_runFailOnlyCB->IsChecked() && !m_runPendingOnlyCB->IsChecked()) {
      m_grid->SetCellValue("Pending", row, GRID_TEST_STATUS);      
      m_grid->SetCellTextColour(row, GRID_TEST_RESULT, *wxBLACK);
      m_grid->SetCellValue("N/A", row, GRID_TEST_RESULT);
      m_grid->SetCellValue("", row, GRID_TEST_TIME);
      m_grid->SetCellValue("", row, GRID_TEST_REASON);
    } else {
      if (m_runFailOnlyCB->IsChecked() && 
	  m_grid->GetCellValue(row, GRID_TEST_RESULT).IsSameAs("Failed")) {
	m_grid->SetCellValue("Pending", row, GRID_TEST_STATUS);
	m_grid->SetCellValue("", row, GRID_TEST_TIME);
	m_grid->SetCellValue("", row, GRID_TEST_REASON);
      }
    }
  }

  CSCQafFilterOptions& f_options = qafFilterProps::getInstance()->getOptions();
  std::map<std::string, long unsigned int>fixtureTypes = f_options.getFixtureType();
  std::map<std::string, long unsigned int>::const_iterator ftPos;

  setStatus(Running);  
  // Begin going through the tests.
  for (unsigned int i = 0; i < rows.GetCount(); i++) {
      row = rows.Item(i);
      // Check for filtering of tests to run
      if (m_runFailOnlyCB->IsChecked() && m_runPendingOnlyCB->IsChecked()) {
	if (m_grid->GetCellValue(row, GRID_TEST_STATUS).IsSameAs("Pending")) {
	  continue;
	}
      }
      if (m_runFailOnlyCB->IsChecked() && 
	  (!m_grid->GetCellValue(row, GRID_TEST_RESULT).IsSameAs("Failed"))) {
	continue;
      }
      if (m_runPendingOnlyCB->IsChecked() && 
	  (!m_grid->GetCellValue(row, GRID_TEST_STATUS).IsSameAs("Pending"))) {
	continue;
      }

      // Get the test name from the row and create the run object
      std::string testName;
      wxStringTostring(m_grid->GetCellValue(row, GRID_TEST_NAME), testName);
      
      // Check if querying the user for the load board name
      if (m_runQueryLoadboardCB->IsChecked()) {
	CSCQaCriteriaOptions& c_options = qaCriteriaProps::getInstance(testName)->getOptions();
	long unsigned int lb = c_options.getFixtureType();
	if ((lb == 0xFFFFFFFF) || (lb == m_lb)) {
	  // Any board or same as last loadboard
	  qaCriteriaProps::getInstance()->unload();
	} else {
	  // Put up the dialog to give the user a chance to run it or cancel it
	  wxString lb_msg = "Install one of these load boards on each instrument used by the next series of tests:\n";
	
	  for (ftPos = fixtureTypes.begin(); ftPos != fixtureTypes.end(); ++ftPos) {	
	    // Build a string with the possible load board options
	    if (((*ftPos).second != 0xFFFFFFFF) && ((*ftPos).second & lb)) {
	      lb_msg.append((*ftPos).first);
	      lb_msg.append("\n");
	    }
	  }
	  qaCriteriaProps::getInstance()->unload();
	  int answer = wxMessageBox(lb_msg, 
				    m_grid->GetCellValue(row, GRID_TEST_NAME).AfterLast('/'), 
				    wxOK|wxCANCEL, this);
	  if (answer == wxCANCEL) {
	    continue;
	  } else {
	    // Assume they put the correct loadboard on so set the last lb type
	    m_lb = lb;
	  }
	}
      }

      run = new qafRun(this, testName);
      
      run->setGUI(true); // Output to the output text control when running test
      if (m_runDebugCB->IsChecked()) {
	     run->setDebug(true);
      }

      // Change Focus to this row!!
      m_grid->MakeCellVisible(row,0);

      // Change the result to "Running"
      m_grid->SetCellTextColour(row, GRID_TEST_RESULT, *wxBLUE);
      m_grid->SetCellValue("Running", row, GRID_TEST_RESULT);
      wxGetApp().Yield(TRUE); // Let the update happen
  
      if (m_runPUT_CB->IsChecked())    //TODO 
      { 
         if (m_runPUT_TextCtrl->IsEmpty())
         {
            m_runPUT_TextCtrl->ChangeValue("1");
            m_strRunCount = "1";
            m_strPut = " -put " + m_strRunCount;
         }
          run->SetPut(m_strPut);
      }
         
      if (m_runCleanCB->IsChecked()) {
	result = run->Test(true);
      } else {
	result = run->Test(false);	
      }
      // Save the results
      m_suite->setTestResult(testName, result);
      m_suite->setMakeTime(testName, run->getMakeTime());
      m_suite->setTestTime(testName, run->getRunTime());
      m_suite->setRunStatus(testName, QAF_COMPLETE);

      m_grid->SetCellValue("Complete", row, GRID_TEST_STATUS);
      if (result != QAF_OK) {
	m_grid->SetCellTextColour(row, GRID_TEST_RESULT, *wxRED);
	m_grid->SetCellValue("Failed", row, GRID_TEST_RESULT);
	failReason = m_suite->resultToString(result);
	stringTowxString(failReason, failString);
	m_grid->SetCellValue(failString, row, GRID_TEST_REASON);	
      } else {
	m_grid->SetCellTextColour(row, GRID_TEST_RESULT, *wxGREEN);
	m_grid->SetCellValue("Passed", row, GRID_TEST_RESULT);
      }
      // Record the total test time too
      wxString testTime;
      testTime.Printf("%lld sec.", run->getRunTime() + run->getMakeTime());
      m_grid->SetCellValue(testTime, row, GRID_TEST_TIME);

      delete run;
      if (m_stopTesting) {
	setStatus(Stopped);
	break;
      }

      // If an HUT or AUT wait for few seconds to make all the unison processes are gone 
      // before starting another test
      CSCQaCriteriaOptions& c_options = qaCriteriaProps::getInstance(testName)->getOptions();
      CSCQaCriteriaOptions::QaProgramType program = c_options.getProgramType();
      if ((program == CSCQaCriteriaOptions::QA_PROG_HUT_TEST) ||
      	  (program == CSCQaCriteriaOptions::QA_PROG_AUT_TEST)) {
	fflush(stdout);
	printf("\nWait for Unison to die off...");
	fflush(stdout);
	for (int z = 0; z < 10; z++) {
	  wxGetApp().Yield(TRUE); // Let the update happen
	  printf(".");
	  fflush(stdout);
	  wxMilliSleep(1000);
	}
	printf(" continue\n");
	fflush(stdout);
      }
      qaCriteriaProps::getInstance()->unload();

  }

  if (!m_stopTesting) {
    setStatus(Done);
  }

  // Enable the run and display buttons and disable the stop button
  m_runTests->Enable();
  m_cleanTests->Enable();
  m_dispQac->Enable();
  m_stopTests->Disable();
  m_stopTesting = false;
}

void qafFrame::onExit(wxCommandEvent& event)
{
  if (!m_savedResults) {
    saveResults();
    m_savedResults = true; // only do this once
    //    return;
  }
  m_asyncProcessManager->KillAllProcesses();
  Destroy();
}

void qafFrame::onClose(wxCloseEvent& event)
{
  if (!m_savedResults) {
    saveResults();
    m_savedResults = true; // only do this once
    //    return;
  }
  m_asyncProcessManager->KillAllProcesses();
  Destroy();
}

void qafFrame::OnSetenvCmd(wxCommandEvent& event)
{

  wxString envVar, envVal, envDef;
  std::string envVarString, envValString;
  int choice_idx;

  const wxString envVarChoices[] = {
    wxT("DMD_TESTER_MODE"),
    wxT("DMD_DMA_LOAD"),
    wxT("DMD_EXE_STARTUP_TIME"),
    wxT("other")
  };

  choice_idx = ::wxGetSingleChoiceIndex("Choose environment variable name to set. Or \"other\" to name your own.",
					"Choose one", 4, envVarChoices, this);
  // handle cancel
  if (choice_idx == -1)
    return;

  if (choice_idx == 3) {
    // Put up a dialog box to get the environment variable
    envVar = wxGetTextFromUser("Enter environment variable name.", 
			       "Input text", "", this);
    if (envVar.IsEmpty())
      return;
  } else {
    envVar = envVarChoices[choice_idx];
  }

  
  // Put up a dialog box to get the environment variable
  if (envVar == "DMD_TESTER_MODE") {
    envDef = "offline";
  } else {
    envDef = "";
  }
  
  envVal = wxGetTextFromUser("Enter value", 
			     "Input text", envDef, this);
  if (envVal.IsEmpty()) {
    printf("\nMust enter a value. Nothing set.\n");
    return;
  }

  wxStringTostring(envVar, envVarString);
  wxStringTostring(envVal, envValString);

  setenv(envVarString.c_str(), envValString.c_str(), 1);
  if (envVarString.compare("DMD_TESTER_MODE") == 0) {
    setTitle();
  }
}


void qafFrame::OnOnlineHelp(wxCommandEvent& event)
{
	wxString qafEnv;
	if (wxGetEnv("DMD_QA_FRAMEWORK", &qafEnv) == true) {
		wxFileName fName(qafEnv + wxFileName::GetPathSeparator() + "doc" +
				 wxFileName::GetPathSeparator() + "QafUserGuide.pdf");
		(void)RunAsyncCmd("acroread " + fName.GetFullPath());
	} else {
		wxString errMsg("Unable to find Documentation Folder.\n");
		errMsg += "Your environment variable \"DMD_QA_FRAMEWORK\" is not set.\n";
		wxMessageBox(errMsg, "", wxOK|wxCENTER|wxICON_ERROR, this);
	}
}

void qafFrame::OnVersionHelp(wxCommandEvent& event)
{
	wxString productName;

	wxMessageBox(wxT("Version 1.1.0\n(c) Credence Systems Corporation 2010."),
		     "About QA Framework",
		     wxOK | wxICON_INFORMATION, this);
}

void qafFrame::saveResults() 
{
  ResultDialog *resultDialog = new ResultDialog(this, -1, wxT("Result Dialog"), 
						wxDefaultPosition, wxDefaultSize, 
						wxDEFAULT_DIALOG_STYLE | wxRESIZE_BORDER);
  resultDialog->ShowModal();

  // Only set the savedResults if they actually saved the results.
  if (m_suite->getSavedResults()) {
    printf("\nResults saved\n");
    m_savedResults = true;
  } else {
    printf("\nResults NOT saved\n");
  }
}

  
void qafFrame::OnSaveResults(wxCommandEvent& event)
{
  saveResults();
}


void qafFrame::setStatus(ToolStatus status)
{
	std::map<ToolStatus,wxString>::const_iterator pos =
	  m_statusMessages.find(status);
	wxASSERT(pos != m_statusMessages.end());
	GetStatusBar()->SetStatusText(pos->second);
}

int qafFrame::getSplitterScreenPosition() const
{
	int y = m_splitter->GetSashPosition();
	int x = 0;
	m_splitter->ClientToScreen(&x, &y);
	return y + 40; // Note: 40 is empirical to get the right positon.
}
