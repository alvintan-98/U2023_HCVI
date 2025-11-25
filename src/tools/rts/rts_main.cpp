/////////////////////////////////////////////////////////////////////////////
// Name:        rts_main.cpp 
// Purpose:     wx version of real time stats
// Author:      Rick Mancuso
// Copyright:   (c) LTXC  2010
/////////////////////////////////////////////////////////////////////////////

/*
 ** REAL-TIME STATISTICS
 **
 ** A tool to collect, analyze, and plot statistics
 **
 ** This tool must:
 ** 1.  Allow the user to collect statistics with ONE BUTTON PUSH
 ** 2.  Have a self-documenting GUI
 ** 3.  Have smart defaults.
 ** 4.  Save all the user's settings
 */

/*
 TODO:
 - 106029  vsepp histogram warning
 - 3631201 rf38K tests hist zoom (nan)
 - Recompare stats to Galaxy.
 - Deal with Cpk and dB units
 - For merged files, display file order somewhere (tooltip?)
*/

/*
 WISHLIST:
 - Command-line file processing
 - Capability to show only last 'x' runs in the trend plot.
 - Let user select the number of histogram bins
 - Show limit when zooming to "data", if limit is inside the data (i.e. if the measurement exceeded the limit)
 - Load previously saved .csv file
 - Have flagged test appear in red color when selected
 - Allow user to reorder and save columns
 - Have histogram gnuplot window open as a multiplot
 - Allow user to add labels to saved plots
 - Fix histogram zoom for outliers.
 - Allow user to select multiple rows (x-y plot, or overlay mode)
 - Add Cpl, Cpu to statistics
 - Add a 'Save All Plots' choice
 */

/*
 KNOWN ISSUES
 - If the site->test doesn't execute on the first run, it doesn't appear in the Histogram  03.13.2013 RM
 - If you have the test filter set in the gui and you save a PDF, then upon completion
   the currently selected row may change and not update the plots.
 */

/*
 * CHANGE LOG  (most recent at the top)
 * -- make sure to update the tool revision in rts_globals.h --
 *
 * 2024-04-19   RM  1.80    Added option (preference) to linearize dB calculations.  Note this does not work from the command-line.
 *                          Added option in Save dialog to perform a Cpk->limits recalculation in the CSV file
 * 
 * 2022-06-02   RM  1.70    Added -d command-line switch to process all files in a directory
 *                          The command-line processor will now import the user's preferences (e.g. for decimal precision)
 *                          Updated the company logo for PDF reports
 * 
 * 2018-06-11   DL  1.62    Added REALTIMESTATS_WHATIF env for CPK 2.0 limit generation
 * 
 * 2017-08-15   RM  1.61    Fixed CentOS 7 issue where /tmp directory permissions were not 777
 *
 * 2017-06-23   RM  1.60    Added support for more than 256 sites.
 *
 * 2017-02-24   RM  1.50    Changed the loop run spinner to a text widget due to 
 *                              a CentOS7/GTK bug with a GTKSpinButton inside of a GTKToolBar.
 *                              See:  https://bugs.launchpad.net/inkscape/+bug/1164150
 *                          Fixed alignment issues with various toolbar items
 *                          Changed some main window text to improve usability
 *
 * 2016-10-12   RM  1.41    Fixed bug with number of runs in UI display when there are skipped runs
 *
 * 2016-05-12   RM  1.40    Added a user Setting to change precision of statistics (display and CSV/PDF)
 *                          Added Wafer records to command-line CSV output
 *                          Preferences and window geometry are now saved on exit
 *                          Fixed crash when loading stdf file with skipped runs (fast binning)
 *                          Fixed bug in PRR:Part repair information that was preventing DCV files from being read properly
 *                          Fixed bug where Histogram wouldn't display correctly if results contained skipped runs
 *                          Switched to double-precision variables to improve statistical resolution
 *
 * 2013-03-28   RM  1.30    Changed/expanded CSV report format
 *                              Added parsing for wafer records (WCR/WRR)
 *                              Added wafer, binning, and test time information
 *                          Fixed potential buffer overflow in MPR code
 *                          Fixed issue with truecolor png setting in CentOS 6
 *                          Changed site selector spinner to 90px wide
 * l
 * 2013-03-01   RM  1.21    Fixed crash introduced in 1.20, dealing with files 
 *                          that have gaps in the run data (such as site-based wafer testing)
 * 
 * 2013-01-23   RM  1.20    Plots and file output now correctly handle missing runs
 *                          Enabled CSV generation from the command-line
 *                          Fixed rare crash on certain types of non-compliant datalogs
 *                          (Internal) Added debug output for some speed tests
 *                          
 * 
 * 2012-11-27   RM  1.17	Changed DLOG to Immediate mode. (SPR 145870)
 *                          Added a new option to plot only the current site (savable preference) 
 *                          PDF:  Capped printing at 8191 pages to not exceed HPDF limit
 *                                Increased max site count from 15 to 16
 *
 * 2012-05-30   RM  1.14	In PDF dialog, append pin name to datalog string by default.
 *
 * 2011-12-21   RM  1.13	Removed debug printout in rts_gnuplot.cpp
 * 							Changed tooltips for Load/Save files
 * 
 * 2011-12-13	RM	1.12	Added debug printouts for PDF file creation
 * 							Removed broken PDF icon from PDF dialog
 *
 * 2011-12-09	RM	1.11	Fixed sort on Runs columns
 * 							Modified MPR implementation to match LTXC datalog style
 * 
 * 2011-09-20	RM	1.10	Tool should now be 64-bit compliant
 * 							Fixed issue with EVXA gobbling data, resulting in a random crash on the first run
 * 							Fixed issue with resizing main window after saving data as PDF
 * 							Fixed issue where number of loop runs wasn't being saved with Preferences->Save Defaults
 * 							Fixed 64-bit crash in Histogram when multiplying against INF
 * 							In Settings dialog: modified MPR choice to read "Unison/enVision"
 * 											    added tooltip for "Merge duplicates"
 * 							Added link to HTML help
 * 							Window title now shows evxa program name when running real-time
 * 							Loop run limit changed from 30,000 to 1,000,000
 * 							Last column now resizes to fill the window when changing which columns are displayed
 * 							Test Index now starts counting at 1 instead of 0
 * 							Look for gnuplot at /usr/bin/gnuplot (if all else fails) 
 * 							Look for icons at CWD/rts_icons (if all else fails)
 * 							Dialog boxes are no longer resizable
 * 							Handle missing gnuplot binary without errors
 * 							Moved gnuplot launch to Trend M3 menu
 * 							Fixed number of runs during RealTime collection when MPRs or duplicate tests are present
 * 
 * 2011-04-26	RM  1.00	Release
 *
 */

#include "stgcore/licensing/client/Check.h"
LICENSE_CHECK_WITH_GUI_ERROR("RealTimeStats", "Development");

#ifndef RTS_MAIN_H  
#include <rts_main.h>
#endif
#ifndef RTS_STATUS_H  
#endif
#ifndef RTS_ICONS_H  
#include <rts_icons.h>
#endif
#ifndef RTS_DLOGS_H  
#include <rts_dlogs.h>
#endif
#ifndef RTS_THREAD_H  
#include <rts_thread.h>
#endif
#ifndef RTS_EVXA_H
#include <rts_evxa.h>
#endif
#ifndef RTS_GNUPLOT_H
#include <rts_gnuplot.h>
#endif
#ifndef RTS_PREFS_H
#include <rts_prefs.h>
#endif
#ifndef RTS_LIST_H
#include <rts_list.h>
#endif
#ifndef RTS_FILEIO_H
#endif
#ifndef STDF_FILE_H_
#include "rts_stdf_file.h"
#endif
#ifndef TEST_PROGRAM_H_
#endif
#ifndef RTS_CORRELATE_H
#endif
#ifndef TIMER_H_DEF
#include "rts_timer.h"
#endif
#include "unit_test.h"
#include <wx/dir.h>
#include <wx/tokenzr.h>
#include <signal.h>
#include <execinfo.h>
#include <stdexcept>
#include "uxi/UxiIf.h"
#include <sstream>

using namespace std;

IMPLEMENT_APP( rtsApp )

// Custom event definitions
DEFINE_EVENT_TYPE(wxEVT_WORKER_THREAD_TERMINATED)
DEFINE_EVENT_TYPE(wxEVT_UPDATE_PLOTS)
DEFINE_EVENT_TYPE(wxEVT_UPDATE_PLOT_SIZE)
DEFINE_EVENT_TYPE(wxEVT_SERVER_SHUTDOWN)
DEFINE_EVENT_TYPE(wxEVT_RUN_DONE)
DEFINE_EVENT_TYPE(wxEVT_UPDATE_TESTER_STATUS)
DEFINE_EVENT_TYPE(wxEVT_UPDATE_RUN_DATA)
DEFINE_EVENT_TYPE(wxEVT_UPDATE_PROGRESS_BAR)
DEFINE_EVENT_TYPE(wxEVT_UPDATE_GUI)
DEFINE_EVENT_TYPE(wxEVT_LOAD_FILES_DONE)
DEFINE_EVENT_TYPE(wxEVT_STATUS_BAR_MESSAGE)
DEFINE_EVENT_TYPE(wxEVT_STATUS_BAR_WARNING)
DEFINE_EVENT_TYPE(wxEVT_STATUS_BAR_ERROR)
DEFINE_EVENT_TYPE(wxEVT_CLEANUP_LOOP_RUN)

// Globals
rtsApp 		   *MyRTSApp = NULL;
wxMutex 		g_mutex;
wxCondition 	g_condition(g_mutex);
Timer			myTimer;					// Just to time some internal functions when debugging
wxString		MainFrame::s_data_dir;		// Static holding the data dir in /tmp
 
/**
 * During the initialization of our App class, the OnInit gets called.
 * it is here that we setup the most basic of things including creating
 * our main frame. Generally, there is nothing left to do here.
 */
bool rtsApp::OnInit()
{
	// Call base class in order to use command-line parsing
	if ( !wxApp::OnInit() )
		return false;

	wxInitAllImageHandlers();

	SetAppName("RTS");
	SetVendorName("LTXC Corporation");

#if wxUSE_SYSTEM_OPTIONS
	wxSystemOptions::SetOption(wxT("no-maskblt"), 1);
#endif

	MyRTSApp = (rtsApp*) wxTheApp;

//	m_frame = new MainFrame();
	if (!m_quiet_mode) 	m_frame = new MainFrame();

	if (m_frame && !m_quiet_mode) {
		m_frame->Layout();
		m_frame->Show(true);
		SetTopWindow(m_frame);

		wxSplitterWindow *horiz = (wxSplitterWindow *) m_frame->FindWindowById(RTS_ID_HORIZ_SASH);
		wxSplitterWindow *vert  = (wxSplitterWindow *) m_frame->FindWindowById(RTS_ID_VERT_SASH);

		if (horiz && vert) {
			horiz->SetSashPosition(m_frame->GetSavedHorizSash());
			vert-> SetSashPosition(m_frame->GetSavedVertSash());
		}
		return (true);
	} else{
		if (m_cmd_line_file_name != wxEmptyString){
//			cout << m_cmd_line_file_name << endl;
		}
		return (false);
	}
}

void rtsApp::processFiles(wxCmdLineParser &parser, const wxArrayString &files)
{
    wxString file_out;
    m_quiet_mode = true;

    // Instantiate the STDF class
    xTestProgram *test_program = new xStdfFile();

    // Check if merging duplicate test numbers
    if (parser.Found("merge_tests"))
        test_program->SetMergeDupes(1);
    else
        test_program->SetMergeDupes(0);

    for (auto stdfFile : files)
    {
        // Parse the stdf files
        int sts = test_program->ReadFullFile(std::string(stdfFile));

        if (sts != STS_OK)
        {
            cout << "\n*** RTS -- Couldn't read STDF file: " << m_cmd_line_file_name << " ***\n" << endl;
            delete test_program;
            return;
        }
    }

    // Instantiate prefs class which also sets defaults
    RTSPrefs *prefs = new RTSPrefs(wxGetHomeDir() + "/unison-defaults/RealTimeStats");

    // Now try to load preferences from app-defaults file
    bool prefs_ok = prefs->LoadAppPreferences();

    // Instantiate the csv writer
    RTSFile file_writer(test_program, (prefs_ok ? prefs : nullptr));

    // Check if there was an output filename/path specified
    if(parser.Found(wxT("o"), &m_cmd_line_csv_output))
    {
        file_out = m_cmd_line_csv_output;
        if (file_out.AfterLast('.') != "csv" && file_out.AfterLast('.') != "CSV")
            file_out.Append(".csv");
    }
    else
    {
        file_out = m_cmd_line_file_name.BeforeLast('.');
        if (file_out == wxEmptyString)
            file_out = m_cmd_line_file_name;
        file_out.Append(wxT(".csv"));
    }
    
    // Write the CSV file
    bool success = file_writer.WriteStatsCSV(file_out.mb_str(wxConvUTF8));

    if (success)
        cout << "RTS -- Wrote CSV file: " << file_out << endl;
    else
        cout << "RTS -- FAILED to write CSV file: " << file_out << endl;
    
    delete test_program;
}

/**
 * @return 
 */
int rtsApp::OnExit()
{
//	fprintf(stderr, "rts app on exit\n");
	return (0);
}


void rtsApp::OnInitCmdLine(wxCmdLineParser& parser)
{
	m_quiet_mode = false;
	m_cmd_line_tester_name = wxEmptyString;
	m_cmd_line_file_name   = wxEmptyString;

    parser.SetDesc (gCmdLineDesc);
    // must refuse '/' as parameter starter or cannot use "/path" style paths
    parser.SetSwitchChars (wxT("-"));
}


bool rtsApp::OnCmdLineParsed(wxCmdLineParser& parser)
{
    // Read tester name
    if(parser.Found(wxT("tester"), &m_cmd_line_tester_name))
    {
        // validate we are not in an instanced setup
        try {
            LTXC::Uipc::RemoteServer remoteServer(m_cmd_line_tester_name.c_str(), "UxiTesterSession");
            LTXC::Uxi::TesterSession testerSession(remoteServer, "TesterSession");
            // Check if the tester is an instance in an MIU session
            if (testerSession.IsInstance())
            {
                // tester is instance error
                std::cerr << "The tester: " << m_cmd_line_tester_name << " is part of an Instanced session. RealTimeStats tool does not support Instancing.";
                std::cerr << "You can use RealTimeStats tool to load the STDF file after the session is complete." << std::endl;
            }
            // If this doesn't throw an exception, tester is the host of an Instanced session
            LTXC::Uipc::RemoteServer remoteServer2(m_cmd_line_tester_name.c_str(), "UxiMIUServer");

            // tester is miu host error
            std::cerr << "The tester: " << m_cmd_line_tester_name << " is an Instanced session. RealTimeStats tool does not support Instancing.";
            std::cerr << "You can use RealTimeStats tool to load the STDF file after the session is complete." << std::endl;
        }
        catch (std::exception &e)
        {
            // tester not found error
        }
    }

    if(parser.Found(wxT("d"), &m_cmd_line_dir_name))
    {
        if (wxDirExists(m_cmd_line_dir_name))
        {
            wxArrayString files;
            
            size_t fileCount = wxDir::GetAllFiles(m_cmd_line_dir_name, &files, "*.std", wxDIR_FILES);
            
            std::cout << "Number of files found: " << fileCount << std::endl;

            // Process the files
            processFiles(parser, files);
        }
    }

    if(parser.Found(wxT("f"), &m_cmd_line_file_name))
    {
        wxArrayString file;
        file.Add(m_cmd_line_file_name);

        // Process the one file
        processFiles(parser, file);
    }

    return true;
}

/*
 * Catch global key events
 */ 
int rtsApp::FilterEvent(wxEvent& event)
{
    if ((event.GetEventType() == wxEVT_KEY_DOWN) && 
        (((wxKeyEvent&)event).GetKeyCode() == WXK_F4))
    {
        m_frame->TogglePlotAllSites();
        return true;
    }
 
    return -1;
}

static std::string GetCurrentDir()
{
    char buff[8192];
    buff[0] = '\0';
    char *full_path = getcwd(buff, sizeof(buff));
    return std::string(buff);
}

// ----------------------------------------------------------------------------
//  MainFrame
// ----------------------------------------------------------------------------
IMPLEMENT_CLASS( MainFrame, wxFrame )
///< This is the Main frame's event table. Event's we want the main frame to
///< handle are generally placed in here. 
BEGIN_EVENT_TABLE (MainFrame, wxFrame)

// Toolbar events
EVT_TOOL( RTS_ID_START, 	MainFrame::OnStart)
EVT_TOOL( RTS_ID_STOP,  	MainFrame::OnStop)
EVT_TOOL( RTS_ID_LOAD,  	MainFrame::OnLoad)
EVT_TOOL( RTS_ID_SAVE,  	MainFrame::OnSave)
EVT_TOOL( RTS_ID_CORRELATE, MainFrame::OnCorrelate)
EVT_TOOL( RTS_ID_PREFS, 	MainFrame::OnPrefs)
EVT_TOOL( RTS_ID_HELP,  	MainFrame::OnHelp)

// Test Filter events
EVT_TOGGLEBUTTON		(RTS_ID_FILTER,     MainFrame::OnFilterButton)
EVT_TEXT				(RTS_FILTER_TEXT,   MainFrame::OnFilterTextAdded)
EVT_TEXT_ENTER			(RTS_FILTER_TEXT,   MainFrame::OnFilterTextEnter)
EVT_TIMER				(RTS_ID_FILTERTIMER,MainFrame::OnFilterTimer)

EVT_TEXT_ENTER		(RTS_LOOP_RUNS,  MainFrame::OnLoopRunTextEnterPressed)
EVT_CHOICE  			(RTS_SITE_SELECTION,MainFrame::OnSiteChanged)
EVT_LIST_COL_CLICK		(RTS_ID_STATS_LIST, MainFrame::OnColHeaderClick)
EVT_LIST_COL_RIGHT_CLICK(RTS_ID_STATS_LIST, MainFrame::OnColHeaderRightClick)
EVT_LIST_ITEM_SELECTED	(RTS_ID_STATS_LIST, MainFrame::OnRowSelect)
EVT_LIST_ITEM_DESELECTED(RTS_ID_STATS_LIST, MainFrame::OnRowDeselect)
EVT_LIST_KEY_DOWN		(RTS_ID_STATS_LIST, MainFrame::OnStatsDownArrow)
EVT_TIMER				(RTS_ID_SBTIMER, 	MainFrame::OnStatusBarTimer)
EVT_TIMER				(RTS_ID_KEYTIMER, 	MainFrame::OnKeyPressTimer)
EVT_TIMER				(RTS_ID_WIN_SZ_TIMER,MainFrame::OnWindowResizeTimer)
EVT_TIMER				(RTS_ID_PPID_TIMER, MainFrame::OnPpidTimer)
EVT_TIMER				(RTS_ID_CLOSE_TIMER,MainFrame::OnCloseTimer)

// Menu events
EVT_MENU				(RTS_ID_SHOW_GRID,  MainFrame::OnPlotShowGrid)
EVT_MENU				(RTS_ID_SHOW_ALL_SITES,  MainFrame::OnPlotShowAllSites)
EVT_MENU				(RTS_ID_WHITE_BGND, MainFrame::OnPlotWhiteBackground)
EVT_MENU				(RTS_ID_TREND_MEAN, MainFrame::OnTrendShowMean)
EVT_MENU				(RTS_ID_TREND_SAVE, MainFrame::OnSaveTrend)
EVT_MENU				(RTS_ID_HIST_SAVE, 	MainFrame::OnSaveHistogram)
EVT_MENU				(RTS_ID_HIST_CDF,	MainFrame::OnHistogramCDF)
EVT_MENU				(RTS_ID_SET_PLOT_SITES, MainFrame::OnSetPlotSites)
EVT_MENU				(RTS_ID_LAUNCH_GNUPLOT,  MainFrame::OnLaunchExternalPlot)
EVT_MENU_RANGE			(RTS_ID_COL_ALL, RTS_ID_COL_DEFAULTS, MainFrame::OnShowColumns)

EVT_CLOSE 				(MainFrame::OnClose)

// Custom events
EVT_COMMAND(wxID_ANY, wxEVT_WORKER_THREAD_TERMINATED, 	MainFrame::OnWorkerThreadTerminated)
EVT_COMMAND(wxID_ANY, wxEVT_UPDATE_PLOTS, 				MainFrame::OnPlotRealTime)
EVT_COMMAND(wxID_ANY, wxEVT_UPDATE_PLOT_SIZE, 			MainFrame::OnUpdatePlotSize)
EVT_COMMAND(wxID_ANY, wxEVT_UPDATE_RUN_DATA, 			MainFrame::OnUpdateRunData)
EVT_COMMAND(wxID_ANY, wxEVT_SERVER_SHUTDOWN, 			MainFrame::OnEvxaShutdown)
EVT_COMMAND(wxID_ANY, wxEVT_RUN_DONE, 					MainFrame::OnEvxaRunDone)
EVT_COMMAND(wxID_ANY, wxEVT_UPDATE_TESTER_STATUS, 		MainFrame::OnEvxaUpdateTesterStatus)
EVT_COMMAND(wxID_ANY, wxEVT_UPDATE_GUI, 				MainFrame::OnUpdateGui)
EVT_COMMAND(wxID_ANY, wxEVT_UPDATE_PROGRESS_BAR,		MainFrame::OnUpdateProgressBar)
EVT_COMMAND(wxID_ANY, wxEVT_LOAD_FILES_DONE,			MainFrame::OnLoadFilesDone)
EVT_COMMAND(wxID_ANY, wxEVT_STATUS_BAR_MESSAGE,			MainFrame::OnStatusBarMessage)
EVT_COMMAND(wxID_ANY, wxEVT_STATUS_BAR_WARNING,			MainFrame::OnStatusBarWarning)
EVT_COMMAND(wxID_ANY, wxEVT_STATUS_BAR_ERROR,			MainFrame::OnStatusBarError)
EVT_COMMAND(wxID_ANY, wxEVT_CLEANUP_LOOP_RUN, 			MainFrame::OnCleanupLoopRun)
END_EVENT_TABLE ()


/*
 * The main frame's constructor. Everything gets started here.
 */
MainFrame::MainFrame()
    : wxFrame( (wxFrame *)NULL, RTS_ID_FRAME, _T("Real Time Statistics"), wxDefaultPosition, wxSize(800,600) )
    , m_loopText(NULL)
    , m_loopLabel(NULL)
    , m_filterText(NULL)
    , m_leftBitmap(NULL)
    , m_rightBitmap(NULL)
    , m_statList(NULL)
    , m_statusText(NULL)
    , m_sitesChoice(NULL)
    , m_cur_site_index(0)
    , m_tester_running(false)
    , m_logos_imageList(NULL)
    , m_lights_imageList(NULL)
    , m_sBarTimer(this, RTS_ID_SBTIMER)
    , m_filterTimer(this, RTS_ID_FILTERTIMER)
    , m_keyPressTimer(this, RTS_ID_KEYTIMER)
    , m_windowSizeTimer(this, RTS_ID_WIN_SZ_TIMER)
    , m_checkPpidTimer(this, RTS_ID_PPID_TIMER)
    , m_trend_visible(false)
    , m_hist_visible(false)
    , m_gui_update_done(false)
    , m_tester_name(wxT(" "))
    , m_closeProgramTimer(this, RTS_ID_CLOSE_TIMER)
    , m_window_done_moving(true)
    , m_test_program(NULL)
    , m_plotter (NULL)
    , m_has_prefs_file(false)
    , m_passive_mode(false)
    , m_tests_are_filtered(false)
    , m_last_load_filter(0)
    , m_last_save_filter(0)
    , m_load_file_index(0)
    , m_dont_replot(false)
    , m_siteDataSource(NULL)
    , m_sitesDialog(NULL)
    , m_plot_debug(false)
    , m_pdf_debug(false)
    , m_instanced(false)
    , m_stop_loop_run(false)
    , m_tester_debug(false)
    , m_pulse_progress_bar(false)
{
	bool prefs_ok = false;

	// Setup signal handlers to catch SIGTERM and others
	setupSigHandlers();

	// Set minimum window size
	SetMinSize(wxSize(700,360));

	// Set minimum pane and plot sizes
	m_min_pane_size = 15;
	m_min_plot_size = 75;

    // Set directory variables
	SetHomeDir(); 					// Set user's home directory
	SetLastLoadDir(GetCurrentDir().c_str()); 	// Set file current directory
	SetLastSaveDir(GetCurrentDir().c_str()); 	// Set file current directory
	setProgramDirectory(); 			// Store in m_program_dir class variable
	setProgramName();				// Store in m_program_name class variable
	setUserId(); 					// Set user's linux login name
	m_icon_dir = m_program_dir + wxT("rts_icons");	// Path to icons directory

	// Set default column sort
	rts_sort.col     = COL_INDEX;
	rts_sort.sort_up = true;

	// Create data directories
	pid_t my_pid = getpid();
	s_data_dir 			= wxString::Format("/tmp/rts_%s-%d", m_user_id.c_str(), my_pid);
	m_pdf_dir 			= wxString::Format("%s/PDF", s_data_dir.c_str());
	m_dlog_file_path 	= wxString::Format("%s/stats.std", s_data_dir.c_str());
	m_dlog_file_path_rt = wxString::Format("%s/stats.std_open", s_data_dir.c_str());
	if (!wxDirExists(s_data_dir.c_str())) 
	{
        // Make the directory
        const int dir_err = mkdir(s_data_dir.mb_str(), 0777);
        // Need to chmod because mkdir applies user's umask
        chmod(s_data_dir.mb_str(), 0777);
            
        if (-1 == dir_err)
        {
            std::cerr << "Error creating RTS directory! " << s_data_dir.mb_str() << std::endl;
        }
	}
	if (!wxDirExists(m_pdf_dir.c_str())) 
	{
        // Make the directory
        const int dir_err = mkdir(m_pdf_dir.mb_str(), 0777);
        // Need to chmod because mkdir applies user's umask
        chmod(m_pdf_dir.mb_str(), 0777);
            
        if (-1 == dir_err)
        {
            std::cerr << "Error creating RTS PDF directory! " << m_pdf_dir.mb_str() << std::endl;
        }
	}

	// Start a timer to check on the parent's process once/second
	m_checkPpidTimer.Start(1000);

	/*
	 * EVXA
	 * Create tester connections, get tester name
	 * and start evxa server listening for events.
	 *
	 * Pass a pointer to MainFrame into evxa for event callbacks.
	 */
	m_evxa = new TesterObjectsStruct(*this);

	// Set tester name
	if (MyRTSApp->GetCmdLineTester() == wxEmptyString){
	    wxString sim = m_user_id + "_sim";
		m_evxa->SetTesterName (sim);
	}
	else
		m_evxa->SetTesterName (MyRTSApp->GetCmdLineTester());

	// Store tester name in the MainFrame class so it's easily accessible elsewhere
	m_tester_name = m_evxa->GetTesterName();

	// Connect to the tester
	m_evxa->BuildTesterConnections();

	/*
	 * EVXA THREAD
	 * Create thread to listen for evxa events and re-connect to the tester when needed
	 */
	wxCriticalSection m_critical;
	m_critical.Enter();
	MonitorEvxaThread *mythread = new MonitorEvxaThread ( this, m_evxa );
	if(mythread) {
		mythread->Run();
	}
	m_critical.Leave();

	// Instantiate prefs class which also sets defaults
	wxString prog_name = GetProgramName();
	prog_name[0]       = wxToupper(prog_name[0]);		// Capitalize the first letter
	m_prefs            = new RTSPrefs(GetHomeDir() + "/unison-defaults/" + prog_name);

	// Now try to load preferences from app-defaults file
	prefs_ok = m_prefs->LoadAppPreferences();
	if (prefs_ok){
		this->SetSize    (m_prefs->GetWindowSize());
		this->SetPosition(m_prefs->GetWindowPos());
		m_has_prefs_file = true;
	}

	// Test Program object (for statistics and run data)
	m_test_program = new xStdfFile(*this, m_prefs);

	// Create the container for the plot site control widget (allocate one site for now)
    //~ m_siteDataSource = new RTSSiteDataSource(this, m_evxa, m_test_program, 1, SiteDataSource::CONTROL_USED_FOR_VIEWABLE);

	// Plotter object
	m_plotter = new RTSGnuplot(*this, *m_test_program, *m_prefs); //, *m_siteDataSource);

	/////	DoGetDefaultSize();
	createGUI();

	CheckForInstancing();

    // Finish some last minute UI details
	SetStatusLight(RTS_RED_LIGHT); // sets the light status to one of the global icons
	SetLogo(RTS_ENTER_ICON); // sets the logo to one of the global icons

	if(m_loopText)
		m_loopText->SetFocus(); // set the initial focus to this

	/*
	 * If we're on a workstation that controls a tester:
	 * - Display the tester name and initial status color
	 * - Connect to the tester evxa
	 * - Check to see if a program is loaded and who owns it
	 * - Known problem:  Someone else owns the tester but doesn't have a program loaded
	 * -                 Can't catch this with evxa because it only returns a username
	 * -                 if a program is loaded.  Need to use "ps aux" and parse for owner.
	 */
	if (true) {
		////	if (evxa->IsTesterValid()){
		// gtk_image_set_from_file (GTK_IMAGE(data->testerLight), data->yellowLightPath);
		SetStatusLight(RTS_GREEN_LIGHT); // sets the light status to one of the global icons
		////		evxa->ConnectTester (); //data->testerConnected = connect_tester (data);

		m_status_bar->SetStatusText(m_evxa->GetTesterName());

		/* Find out who owns the tester process */
		////		wxString currentUser = m_evxa->TesterGetUserName(); //currentUser = tester_get_user_name(data);

		/* If someone else owns the tester, run offline */
		if (false) {
			////		if (!evxa->IsTesterOwnedByUser(currentUser)){
			////			evxa->InvalidUser(); // set the programLoaded to false and tester valid to false;
			// gtk_image_set_from_file (GTK_IMAGE(data->testerLight), data->redLightPath);
			SetStatusLight(RTS_RED_LIGHT); // sets the light status to one of the global icons

			m_status_bar->SetStatusText(wxT("(offline)"));
		}
	}
	else {
		// gtk_image_set_from_file (GTK_IMAGE(data->testerLight), data->redLightPath);
		SetStatusLight(RTS_RED_LIGHT); // sets the light status to one of the global icons
		// data->programLoaded     = FALSE; handled internal to the RTSEvxa 
	}

	// Set initial GUI sensitivity
	enableGuiElements (	RTS_STOP_BTN | RTS_FILTER_BOX | RTS_SAVE_BTN | RTS_SITE_BOX |
						RTS_PROGRESS_BAR | RTS_PROGRESS_TEXT, false);

	if (m_evxa->GetProgramLoaded()){
		enableGuiElements (	RTS_START_BTN, true );
		SetStatusLight    ( RTS_GREEN_LIGHT );
	}
	else{
		enableGuiElements (	RTS_START_BTN, false );
		SetStatusLight    ( RTS_RED_LIGHT );
	}

//	m_trend_image.LoadFile(GetImage("trend-icon256x256.png"), wxBITMAP_TYPE_PNG);
//	displayPNG (RTS_ID_LEFT_WIN, m_trend_image);
//
//	m_hist_image.LoadFile(GetImage("histogram-icon256x256.png"), wxBITMAP_TYPE_PNG);
//	displayPNG (RTS_ID_RIGHT_WIN, m_hist_image);

	Connect(wxEVT_SIZE, wxSizeEventHandler(MainFrame::OnWindowResize),(wxObject*) NULL, this);

	// returns to the event loop
}


/**
 * This is the MainFrame's destructor. Generally, you don't need
 * to worry about it as the wx widgets will be destroyed when
 * the application closes. If you connected to anything, this
 * might be the place to make sure you've disconnected.
 */
MainFrame::~MainFrame()
{
    // Save the preferences to disk
    StoreWindowSizes();
    m_prefs->SaveAppPreferences();

	wxString rm_cmd;

	delete (m_plotter);
	delete (m_test_program);
	delete (m_siteDataSource);
	delete (m_sitesDialog);		// Must be deleted or RTS process won't die

	/* --- Delete data directory ---
	 * Delete it in the background since "rm -rf"
	 * is incredibly slow on large directories.
	 */
	if (wxDirExists(s_data_dir.c_str())) {
		rm_cmd = "/bin/rm -rf " + s_data_dir + "&";
		system(rm_cmd.c_str());
	}
}


/**
 * Convenience function that steps through the creation of the
 * GUI.
 */
void MainFrame::createGUI()
{
	wxInitAllImageHandlers();
	CreateStatusBar(1); // internally calls our derived OnCreateStatusBar

	//
	//********************** Toolbar Creation Section *********************
	//
	createToolbar();

	//
	//********************** Create the main RTS panel *********************
	//
	wxPanel *page = new wxPanel(this, RTS_ID_PAGE, wxDefaultPosition);
	wxBoxSizer *pageSizer = new wxBoxSizer(wxVERTICAL);

	//
	//********************** Control Creation Section *********************
	//
	createControlSection(page, pageSizer);

	//
	//**********************  Content Creation Section *********************
	//
	createContentSection(page, pageSizer);

	page->SetSizerAndFit(pageSizer);

	m_logos_imageList = new wxImageList(82, 20);
	BundleLogos(*m_logos_imageList);
	m_lights_imageList = new wxImageList(20, 20);
	BundleLights(*m_lights_imageList);

	// Column sort indicators
	m_col_imagelist = new wxImageList;
	m_col_imagelist->Add(wxBitmap(sort_up),   wxColor(255,0,0));
	m_col_imagelist->Add(wxBitmap(sort_down), wxColor(255,0,0));
	m_statList->SetImageList(m_col_imagelist, wxIMAGE_LIST_SMALL);
}


/**
 * Convenience function to create the top toolbar.
 */
void MainFrame::createToolbar()
{
	wxString path;
	wxImage image;

	m_toolbar = CreateToolBar(wxTB_HORIZONTAL);
	m_toolbar->SetToolBitmapSize(wxSize(75, 45));

	// Start button
	path = WxFindFile(getenv("BITMAP_PATH"), "rts_icons", "start_btn.png" );
	image.LoadFile(path, wxBITMAP_TYPE_PNG);
	m_toolbar->AddTool(RTS_ID_START, image,	"Start collecting real time statistics");

	// Stop button
	path = WxFindFile(getenv("BITMAP_PATH"), "rts_icons", "stop_btn.png" );
	image.LoadFile(path, wxBITMAP_TYPE_PNG);
	m_toolbar->AddTool(RTS_ID_STOP, image, "Stop the collection process");
	m_toolbar->AddSeparator();

	// Loop run control
	m_loopLabel = new wxStaticText(m_toolbar, wxID_ANY, wxT("Loop Runs: "));
	m_toolbar->AddControl(m_loopLabel);

	// LOOP RUN TEXT BOX
	// First create a numeric validator for the text box
	wxTextValidator numericValidator(wxFILTER_INCLUDE_CHAR_LIST);
	wxArrayString list;
	wxString validChars(wxT("0123456789"));
	size_t len = validChars.length();
	for (size_t i=0; i<len; ++i)
        list.Add(wxString(validChars.GetChar(i)));
    numericValidator.SetIncludes(list);
	
	// Create the loop run text box
	wxString savedRuns;
	savedRuns << m_prefs->GetLoopRuns();
	wxBoxSizer *loopTextSizer = new wxBoxSizer(wxHORIZONTAL);
	m_loopText = new wxTextCtrl(m_toolbar, 
	                            RTS_LOOP_RUNS, 
	                            savedRuns,
	                            wxDefaultPosition, 
	                            wxSize(75, 30), 
	                            wxTE_PROCESS_ENTER,
	                            numericValidator);  // use previously defined numeric validator
	m_loopText->SetToolTip(wxT("Number of device runs to collect"));
	m_toolbar->AddControl(m_loopText);

	m_toolbar->AddSeparator();

	// Load button
	path = WxFindFile(getenv("BITMAP_PATH"), "rts_icons", "load_btn.png" );
	image.LoadFile(path, wxBITMAP_TYPE_PNG);
	m_toolbar->AddTool(RTS_ID_LOAD, wxT(""), image, "Load STDF file(s)...");

	// Save button
	path = WxFindFile(getenv("BITMAP_PATH"), "rts_icons", "save_btn.png" );
	image.LoadFile(path, wxBITMAP_TYPE_PNG);
	m_toolbar->AddTool(RTS_ID_SAVE, wxT(""), image, "Save statistics...");

	// Correlate button
//	path = WxFindFile(getenv("BITMAP_PATH"), "rts_icons", "correlate_btn.png" );
//	image.LoadFile(path, wxBITMAP_TYPE_PNG);
//	m_toolbar->AddTool(RTS_ID_CORRELATE, wxT(""), image, "Correlate datasets");

	m_toolbar->AddSeparator();

	// Settings button
	path = WxFindFile(getenv("BITMAP_PATH"), "rts_icons", "settings_btn.png" );
	image.LoadFile(path, wxBITMAP_TYPE_PNG);
	m_toolbar->AddTool(RTS_ID_PREFS, wxT(""), image, "Set user preferences");

	// Help button
	path = WxFindFile(getenv("BITMAP_PATH"), "rts_icons", "help_btn.png" );
	image.LoadFile(path, wxBITMAP_TYPE_PNG);
	m_toolbar->AddTool(RTS_ID_HELP, wxT(""), image, "Display help");

	m_toolbar->Realize();
}


void MainFrame::createControlSection(wxPanel *page, wxBoxSizer* pageSizer)
{
	if (page == NULL || pageSizer == NULL) {
		return;
	}

	wxBoxSizer *controlSizer = new wxBoxSizer(wxHORIZONTAL);

	// FILTER BUTTON
	m_filterToggle = new wxToggleButton(page, RTS_ID_FILTER, wxT("Test Filter"), wxDefaultPosition, wxSize(100,30));
	controlSizer->Add(m_filterToggle, 0, +wxALL | wxALIGN_CENTER, 2 );
	m_filterToggle->SetToolTip(wxT("Filter results by test number or test name\ne.g. 1000, 1250-1500, \"_leakage\""));

	// FILTER TEXT BOX
	wxBoxSizer *filterTextSizer = new wxBoxSizer(wxHORIZONTAL);
	m_filterText = new wxTextCtrl(page, RTS_FILTER_TEXT, wxEmptyString,
			wxDefaultPosition, wxSize(125, 30), wxTE_PROCESS_ENTER);
	m_filterText->SetToolTip(wxT("Filter results by test number or test name\ne.g. 1000, 1250-1500, \"_leakage\""));

	filterTextSizer->Add(m_filterText, wxSizerFlags(0)); //, wxSizerFlags(1).Expand());
	controlSizer->Add(filterTextSizer, 0, +wxALL | wxALIGN_CENTER, 2 );

	// FILE INFO (TOP STATUS BAR)
	wxBoxSizer *statusTextSizer = new wxBoxSizer(wxHORIZONTAL);
	m_statusText = new wxStaticText(page, wxID_ANY, "", wxDefaultPosition,
			wxDefaultSize, wxALIGN_CENTER | wxST_NO_AUTORESIZE);
	m_statusText->SetForegroundColour(*wxBLUE);
	statusTextSizer->Add(m_statusText, wxSizerFlags(1).Expand().Align(
			wxALIGN_CENTER_VERTICAL).Border());
	//  controlSizer->Add(statusTextSizer, wxSizerFlags(3).Expand());
	controlSizer->Add(statusTextSizer, wxSizerFlags(1).Expand().Align(
			wxALIGN_CENTER_VERTICAL));

	// SITE TEXT
	m_sitesLabel = new wxStaticText(page, wxID_ANY, wxT("Stats for site: "),
					wxDefaultPosition, wxDefaultSize, wxALIGN_CENTER_VERTICAL);
	controlSizer->Add(m_sitesLabel, wxSizerFlags(0).Align(wxALIGN_CENTER_VERTICAL));

	// SITE SELECTOR
	m_sitesChoice = new wxChoice(page, RTS_SITE_SELECTION, wxDefaultPosition, wxSize(90, 25));
	controlSizer->Add(m_sitesChoice, 0, +wxALL | wxALIGN_CENTER, 2);
	m_sitesChoice->SetToolTip(wxT("Site selector for statistics table"));

	pageSizer->Add(controlSizer, wxSizerFlags(0).Expand().Align(wxALIGN_TOP));
}


void MainFrame::createContentSection(wxPanel *page, wxBoxSizer* pageSizer)
{
	if (page == NULL || pageSizer == NULL) {
		return;
	}

	wxBoxSizer *contentSizer = new wxBoxSizer(wxVERTICAL);

	// TOP WINDOW (STATISTICS)
	//  wxSplitterWindow * hSplitter = new wxSplitterWindow(page, RTS_ID_HORIZ_SASH, wxDefaultPosition, wxDefaultSize, wxSP_3D);
	wxSplitterWindow * hSplitter = new wxSplitterWindow(page, RTS_ID_HORIZ_SASH, wxDefaultPosition, wxSize(400, 300), wxSP_3D);
	hSplitter->SetSashGravity(1.0);
	contentSizer->Add(hSplitter, wxSizerFlags(1).Expand());

	wxPanel *topWindow = new wxPanel(hSplitter, wxID_ANY, wxDefaultPosition,
			wxDefaultSize);
	wxBoxSizer *topSizer = new wxBoxSizer(wxHORIZONTAL);
	m_statList = new StatisticsListCtrl(*this, m_test_program, m_prefs, &g_mutex, topWindow,
					RTS_ID_STATS_LIST, wxDefaultPosition, wxDefaultSize, wxLC_REPORT
					| wxLC_VIRTUAL | wxHSCROLL | wxVSCROLL | wxLC_SINGLE_SEL); //wxLC_EDIT_LABELS
	m_statList->Show();
	topSizer->Add(m_statList, wxSizerFlags(1).Expand());
	topWindow->SetSizer(topSizer);

	// BOTTOM WINDOW (PLOTS)
	wxPanel *bottomWindow = new wxPanel(hSplitter, RTS_ID_BOTTOM_WIN,
										wxDefaultPosition, wxDefaultSize);
	wxBoxSizer *bottomSizer = new wxBoxSizer(wxHORIZONTAL);
	wxSplitterWindow * vSplitter = new wxSplitterWindow(bottomWindow,
			RTS_ID_VERT_SASH, wxDefaultPosition, wxDefaultSize, wxSP_3D);
	vSplitter->SetSashGravity(0.5);
	bottomSizer->Add(vSplitter, wxSizerFlags(1).Expand());
	bottomWindow->SetSizer(bottomSizer);

	// Left plot window
	wxPanel *leftWindow = new wxPanel(vSplitter, RTS_ID_LEFT_WIN, wxDefaultPosition, wxDefaultSize);
	wxBitmap emptyBitmap1;
	wxBoxSizer *leftSizer = new wxBoxSizer(wxHORIZONTAL);
	m_leftBitmap = new wxStaticBitmap(leftWindow, wxID_ANY, emptyBitmap1,
			wxDefaultPosition, wxDefaultSize); //,
	leftSizer->Add(m_leftBitmap, wxSizerFlags(1).Expand());
	leftWindow->SetSizer(leftSizer);

	// Right plot window
	wxPanel *rightWindow = new wxPanel(vSplitter, RTS_ID_RIGHT_WIN,	wxDefaultPosition, wxDefaultSize);
	wxBitmap emptyBitmap2;
	wxBoxSizer *rightSizer = new wxBoxSizer(wxHORIZONTAL);
	m_rightBitmap = new wxStaticBitmap(rightWindow, wxID_ANY, emptyBitmap2,
			wxDefaultPosition, wxDefaultSize); //,

	rightSizer->Add(m_rightBitmap, wxSizerFlags(1).Expand());
	rightWindow->SetSizer(rightSizer);
	//  m_right_plot = new wxImagePanel (this, vSplitter, wxT("/u/rmancuso/workspace/rts/icons/histogram-icon256x256.png"),
	//								  wxBITMAP_TYPE_PNG);
	//  wxBoxSizer *rightSizer = new wxBoxSizer(wxHORIZONTAL);
	//  rightSizer->Add(m_right_plot, wxSizerFlags(1).Expand());
	//  vSplitter->SetSizer(rightSizer);


	// Set minimum pane sizes
	hSplitter->SetMinimumPaneSize(m_min_pane_size * 2);
	vSplitter->SetMinimumPaneSize(m_min_pane_size);

	hSplitter->SplitHorizontally(topWindow, bottomWindow); //, 200);
	vSplitter->SplitVertically  (leftWindow, rightWindow);

	pageSizer->Add(contentSizer, wxSizerFlags(1).Expand());

	// Connect event handlers to catch sash movement
	hSplitter->Connect(hSplitter->GetId(),
			wxEVT_COMMAND_SPLITTER_SASH_POS_CHANGED,
			wxCommandEventHandler(MainFrame::OnHorizSplit), (wxObject*) NULL,
			this);
	vSplitter->Connect(vSplitter->GetId(),
			wxEVT_COMMAND_SPLITTER_SASH_POS_CHANGED,
			wxCommandEventHandler(MainFrame::OnVertSplit), (wxObject*) NULL,
			this);

	// Connect event handlers to catch mouse clicks inside the plot areas
	m_leftBitmap-> Connect(m_leftBitmap->GetId(), wxEVT_LEFT_UP,
			wxMouseEventHandler(MainFrame::OnLeftPlotM1Up), (wxObject*) NULL,
			this);
	m_leftBitmap-> Connect(m_leftBitmap->GetId(), wxEVT_RIGHT_DOWN,
			wxMouseEventHandler(MainFrame::OnLeftPlotM3Down), (wxObject*) NULL,
			this);
	m_rightBitmap->Connect(m_rightBitmap->GetId(), wxEVT_LEFT_UP,
			wxMouseEventHandler(MainFrame::OnRightPlotM1Up), (wxObject*) NULL,
			this);
	m_rightBitmap->Connect(m_rightBitmap->GetId(), wxEVT_RIGHT_DOWN,
			wxMouseEventHandler(MainFrame::OnRightPlotM3Down), (wxObject*) NULL,
			this);
}

/**
 * Given the string array, replace what is in the sites menu with this.
 * 
 * @param sites
 */
void MainFrame::SetSiteSelector()
{
	xSite *site_ptr;
	wxArrayString sites;
	int num_sites;

	num_sites = m_test_program->GetNumSites() - 1;

	// Loop through site class and get actual site numbers
	for (int i = 0; i < num_sites; i++) {
		site_ptr = m_test_program->GetSiteRefByNumericOrder(i);
		sites.Add(wxString::Format("%u", site_ptr->GetSiteNum()));
	}

	// Append All Sites to the end of the list
	sites.Add("All Sites");

	// Send site numbers to gui
	if (m_sitesChoice && !sites.IsEmpty()) {
		int old_count = m_sitesChoice->GetCount();
		for (int dd = old_count; dd >= 0; dd--) {
			m_sitesChoice->Delete(dd);
		}

		for (int ii = 0; ii < sites.GetCount(); ii++) {
			m_sitesChoice->Append(sites[ii]);
		}
	}

	// Set site selection
	if (m_cur_site_index < m_test_program->GetNumSites())
		m_sitesChoice->SetSelection(m_cur_site_index);
	else{
		m_cur_site_index = 0;
		m_sitesChoice->SetSelection(m_cur_site_index);
	}

	// Save All Sites index
	m_all_site_index = sites.size() - 1;
}


void MainFrame::SetStatusLight(int icon_id) {
	RtsStatusBar * sob = (RtsStatusBar*) GetStatusBar();
	if (m_lights_imageList && sob && sob->IsKindOf(CLASSINFO(RtsStatusBar))
			&& icon_id >= 0 && icon_id < m_lights_imageList->GetImageCount()
			&& m_lights_imageList->GetBitmapPtr(icon_id) != NULL) {
		wxBitmap bm = m_lights_imageList->GetBitmap(icon_id);
		sob->SetStatusLight(bm);
	}
}

void MainFrame::SetLogo(int icon_id)
{
	RtsStatusBar * sob = (RtsStatusBar*) GetStatusBar();
	if (m_logos_imageList && sob && sob->IsKindOf(CLASSINFO(RtsStatusBar))
			&& icon_id >= 0 && icon_id < m_logos_imageList->GetImageCount()
			&& m_logos_imageList->GetBitmapPtr(icon_id) != NULL) {
		//    wxBitmap bm = m_logos_imageList->GetBitmap(icon_id);

		wxString logo_path = WxFindFile(getenv("BITMAP_PATH"), "rts_icons", "os_logo1.png" );
		if (logo_path != wxEmptyString){
			wxImage image (logo_path, wxBITMAP_TYPE_PNG);
			wxBitmap bm = (image);
			sob->SetLogo(bm);
		}
	}
}


/*
 *
 */
void MainFrame::exitSigHandler(int signum)
{
	wxString rm_cmd;

//	printf("exitSigHandler: %d\n", signum);

	/* --- Delete data directory ---
	 * Delete it in the background since "rm -rf"
	 * is incredibly slow on large directories.
	 */
	if (wxDirExists(s_data_dir.c_str())) {
		rm_cmd = "/bin/rm -rf " + s_data_dir + "&";
		system(rm_cmd.c_str());
	}

	exit(signum);
}


/*
 * Setup signal handlers to catch
 * termination events or errors
 */
void MainFrame::setupSigHandlers()
{
	  for (int sig = SIGHUP; sig <= SIGRTMAX; ++sig){
		switch (sig) {
			case SIGINT:
				break;
			case SIGTERM:
				signal (sig, exitSigHandler);
				break;
			case SIGQUIT:
				break;
			case SIGABRT:
				break;
			case SIGILL:
				break;
			case SIGBUS:
				break;
			case SIGSEGV:
				signal (sig, exitSigHandler);
				break;
			case SIGFPE:
				break;

			case SIGCHLD:
			case SIGKILL:		//cannot change signal handling for these
			case SIGSTOP:
			default:
				break;
		}
	}
}


/*
 * This function sets the sensitivity of various gui elements
 */
void MainFrame::enableGuiElements(signed int elem, bool enable)
{
	if (elem & RTS_START_BTN) {
		if (enable && m_evxa->GetProgramLoaded() && !m_instanced)
			m_toolbar->EnableTool(RTS_ID_START, true);
		else
			m_toolbar->EnableTool(RTS_ID_START, false);
	}
	if (elem & RTS_STOP_BTN) {
		m_toolbar->EnableTool(RTS_ID_STOP, enable);
	}
	if (elem & RTS_LOAD_BTN) {
		m_toolbar->EnableTool(RTS_ID_LOAD, enable);
	}
	if (elem & RTS_SAVE_BTN) {
		m_toolbar->EnableTool(RTS_ID_SAVE, enable);
		m_toolbar->EnableTool(RTS_ID_CORRELATE, enable);	// Enable Correlate when Save is available
	}
	if (elem & RTS_SETTINGS_BTN) {
		m_toolbar->EnableTool(RTS_ID_PREFS, enable);
	}
	if (elem & RTS_FILTER_BOX) {
		m_filterText->Enable(enable);
		m_filterToggle->Enable(enable);
	}
	if (elem & RTS_SITE_BOX) {
		m_sitesLabel->Enable(enable);
		m_sitesChoice->Enable(enable);
	}
	if (elem & RTS_LOOP_RUN_BOX) {
		m_loopText->Enable(enable);
		m_loopLabel->Enable(enable);
	}
	if (elem & RTS_PROGRESS_BAR) {
		if (enable)
			m_status_bar->ShowProgressBar();
		else
			m_status_bar->HideProgressBar();
	}
	if (elem & RTS_PROGRESS_TEXT) {
		m_status_bar->ShowProgressText(enable);
	}
	if (elem & RTS_STATISTICS) {
		m_statList->Enable(enable);
	}
	if (elem & RTS_PLOTS) {
		m_leftBitmap->Enable(enable);
		m_rightBitmap->Enable(enable);
	}
}


void MainFrame::setProgramDirectory()
{
	wxStandardPaths paths;
	wxString tmp;
	size_t found;

	tmp = paths.GetExecutablePath();
	found = tmp.find_last_of("/");
	m_program_dir = tmp.SubString(0, found);
}


/*
 * Private function to store the program name
 * in the MainFrame class
 */
void MainFrame::setProgramName()
{
	wxStandardPaths paths;
	wxString tmp;
	size_t found;

	tmp   = paths.GetExecutablePath();
	found = tmp.find_last_of("/");
	m_program_name = tmp.SubString(found+1, tmp.size());
}


/*
 * This internal function populates and launches the right-click
 * menu available in the Trend plot.
 */
void MainFrame::showTrendContextMenu(const wxPoint& pos)
{
    wxMenu 	menu;
    wxPoint	trend_loc;

    // Get coordinates (upper left corner) of Trend plot
    trend_loc = GetLeftPlotLoc();

    // Build context menu list
    //~ menu.Append         (RTS_ID_SET_PLOT_SITES, wxT("Choose Sites..."));
    menu.Append			(RTS_ID_LAUNCH_GNUPLOT, wxT("Launch zoomable plot "));
    menu.AppendSeparator();
    menu.AppendCheckItem(RTS_ID_SHOW_ALL_SITES, wxT("Show all sites\tF4"));
    //~ menu.AppendCheckItem(RTS_ID_SHOW_ALL_SITES, wxT("Show only current site\tF4"));
    menu.AppendCheckItem(RTS_ID_TREND_MEAN, wxT("Show mean"));
    menu.AppendCheckItem(RTS_ID_SHOW_GRID,  wxT("Display grid"));
    menu.AppendCheckItem(RTS_ID_WHITE_BGND, wxT("White background"));
    menu.AppendSeparator();
    menu.Append         (RTS_ID_TREND_SAVE, wxT("Save PNG as..."));

    // Set checkmarks
    menu.Check(RTS_ID_SHOW_ALL_SITES,  m_prefs->GetShowAllSites());
    menu.Check(RTS_ID_SHOW_GRID,  m_prefs->GetShowGrid());
    menu.Check(RTS_ID_WHITE_BGND, m_prefs->GetWhiteBg());
    menu.Check(RTS_ID_TREND_MEAN, m_prefs->GetTrendShowMean());

    // Launch popup menu
    PopupMenu(&menu, (trend_loc.x + pos.x), (trend_loc.y + pos.y));
}


/*
 * This internal function populates and launches the right-click
 * menu available in the Histogram plot.
 */
void MainFrame::showHistogramContextMenu(const wxPoint& pos)
{
    wxMenu 	menu;
    wxPoint	hist_loc;

    // Get coordinates (upper left corner) of Histogram plot
    hist_loc = GetRightPlotLoc();

    // Build context menu list
//    menu.Append         (RTS_ID_SET_PLOT_SITES, wxT("Set Sites..."));
//    menu.AppendSeparator();
//	menu.AppendCheckItem(RTS_ID_HIST_CDF,   wxT("CDF"));
    menu.AppendCheckItem(RTS_ID_SHOW_ALL_SITES, wxT("Show all sites\tF4"));
    menu.AppendCheckItem(RTS_ID_SHOW_GRID,  wxT("Display grid"));
    menu.AppendCheckItem(RTS_ID_WHITE_BGND, wxT("White background"));
    menu.AppendSeparator();
    menu.Append         (RTS_ID_HIST_SAVE, wxT("Save PNG as..."));

    // Set checkmarks
//	menu.Check(RTS_ID_HIST_CDF,   m_prefs->GetHistCDF());
    menu.Check(RTS_ID_SHOW_ALL_SITES,  m_prefs->GetShowAllSites());
    menu.Check(RTS_ID_SHOW_GRID,  m_prefs->GetShowGrid());
    menu.Check(RTS_ID_WHITE_BGND, m_prefs->GetWhiteBg());
    menu.Check(RTS_ID_TREND_MEAN, m_prefs->GetTrendShowMean());

    // Launch popup menu
    PopupMenu(&menu, (hist_loc.x + pos.x), (hist_loc.y + pos.y));
}


void MainFrame::savePlot(int plot_type)
{
	int				filter_choice;
	signed int			test_idx;
	xTest		   *test_ptr=NULL;
	wxString 		fullFileName = wxEmptyString;
	wxString 		pathName     = wxEmptyString;
	wxString		file_seed_name;
	size_t 			slash_pos;
	wxString 		temp_string;
	wxArrayString 	filter_buf, descr_buf;

	descr_buf.Add (wxT("PNG"));
	filter_buf.Add(wxT("*.png"));
	filter_buf.Add(wxT("*.*"));

	wxString filter = wxT("Image (")  + descr_buf[0] + wxT(")|") + filter_buf[0] + wxT("|") +
					  wxT("All ")                    + wxT("|")  + filter_buf[1] + wxT("|");

	// Get the selected stats row
	test_idx = m_statList->GetFirstSelected();

	if (test_idx == -1){
		fprintf(stderr, "*** No row selected ***\n");
		return;
	}

	// Get a pointer to the test
	test_ptr = m_test_program->GetTestByRowAndSiteIdx(test_idx, this->GetAllSiteIndex());

	// Set default filename to "T<tnum>_<tname>_trend"
	if (test_ptr != NULL){
		// Remove spaces from tname
		temp_string = test_ptr->tname;
		temp_string.Replace(wxT(" "), wxT("_"));
		// Find the first '/' and/or limit the test name to 20 characters
		slash_pos = temp_string.find_first_of('/');
		if (slash_pos > 20)
			slash_pos = 20;
		temp_string = temp_string.substr(0, slash_pos);
		if (plot_type == RTS_PLOT_TREND)
			file_seed_name = wxString::Format("T%u_%s_trend", test_ptr->tnum, temp_string.c_str()); // 32_to_64_porting
		else
			file_seed_name = wxString::Format("T%u_%s_hist", test_ptr->tnum, temp_string.c_str());  // 32_to_64_porting
	}else{
		fprintf(stderr, "*** Bad test pointer ***\n");
		return;
	}

	wxGenericFileDialog dfile(this, wxT("Save"), GetLastSaveDir(), file_seed_name,
			filter, wxFD_SAVE | wxFD_OVERWRITE_PROMPT, wxDefaultPosition);

	dfile.SetMessage(wxT("Save File (file extension will be appended if misssing)"));

	// Force the dialog to use the report view
	wxCommandEvent _event;
	dfile.OnReport(_event);

	// Use previously saved file filter
	dfile.SetFilterIndex(GetLastSaveFilter());

	if (dfile.ShowModal() == wxID_OK) {
		fullFileName = dfile.GetPath();
		pathName     = dfile.GetDirectory();

		// Save the file
		if (plot_type == RTS_PLOT_TREND)
			m_plotter->CreateTrendPict(test_idx, fullFileName, RTS_PLOT_PNG, m_prefs->GetTrendZoom(),
					m_prefs->GetShowGrid(), m_prefs->GetTrendShowMean(), true, true);
		else
			m_plotter->CreateHistogramPict(test_idx, fullFileName, RTS_PLOT_PNG, m_prefs->GetHistZoom(),
					m_prefs->GetShowGrid(), m_prefs->GetHistShowMean(), true, true);

		// Save current directory for next time
		SetLastSaveDir(dfile.GetDirectory());
	}
}


/*
 * This internal function populates and launches the right-click
 * menu available on the column headers.
 */
void MainFrame::showColHeaderContextMenu(const wxPoint& pos)
{
    wxMenu 	menu;

    // Build context menu list
    menu.AppendCheckItem(RTS_ID_COL_ALL, 	wxT("Show All"));
    menu.AppendCheckItem(RTS_ID_COL_DEFAULTS,wxT("Restore Saved"));
    menu.AppendSeparator();
    menu.AppendCheckItem(RTS_ID_COL_INDEX, 	wxT("Index"));
    menu.AppendCheckItem(RTS_ID_COL_TNUM, 	wxT("Test Number"));
    menu.AppendCheckItem(RTS_ID_COL_LLIM, 	wxT("Lower Limit"));
    menu.AppendCheckItem(RTS_ID_COL_HLIM, 	wxT("Upper Limit"));
    menu.AppendCheckItem(RTS_ID_COL_MIN, 	wxT("Min"));
    menu.AppendCheckItem(RTS_ID_COL_MEAN, 	wxT("Mean"));
    menu.AppendCheckItem(RTS_ID_COL_MAX, 	wxT("Max"));
    menu.AppendCheckItem(RTS_ID_COL_RANGE, 	wxT("Range"));
    menu.AppendCheckItem(RTS_ID_COL_STD, 	wxT("Std Dev"));
    menu.AppendCheckItem(RTS_ID_COL_CP, 	wxT("Cp"));
    menu.AppendCheckItem(RTS_ID_COL_CPK, 	wxT("Cpk"));
    menu.AppendCheckItem(RTS_ID_COL_RUNS, 	wxT("Runs"));
    menu.AppendCheckItem(RTS_ID_COL_FAILS, 	wxT("Fails"));
    menu.AppendCheckItem(RTS_ID_COL_UNITS, 	wxT("Units"));
    menu.AppendCheckItem(RTS_ID_COL_TNAME, 	wxT("Test Name"));

    // Set checkmarks
    menu.Check(RTS_ID_COL_INDEX,m_prefs->rts_cols.visible[COL_INDEX]);
    menu.Check(RTS_ID_COL_TNUM, m_prefs->rts_cols.visible[COL_TNUM]);
    menu.Check(RTS_ID_COL_LLIM, m_prefs->rts_cols.visible[COL_LLIM]);
    menu.Check(RTS_ID_COL_HLIM, m_prefs->rts_cols.visible[COL_HLIM]);
    menu.Check(RTS_ID_COL_MIN,  m_prefs->rts_cols.visible[COL_MIN]);
    menu.Check(RTS_ID_COL_MEAN, m_prefs->rts_cols.visible[COL_MEAN]);
    menu.Check(RTS_ID_COL_MAX,  m_prefs->rts_cols.visible[COL_MAX]);
    menu.Check(RTS_ID_COL_RANGE,m_prefs->rts_cols.visible[COL_RANGE]);
    menu.Check(RTS_ID_COL_STD,  m_prefs->rts_cols.visible[COL_STD]);
    menu.Check(RTS_ID_COL_CP,   m_prefs->rts_cols.visible[COL_CP]);
    menu.Check(RTS_ID_COL_CPK,  m_prefs->rts_cols.visible[COL_CPK]);
    menu.Check(RTS_ID_COL_RUNS, m_prefs->rts_cols.visible[COL_RUNS]);
    menu.Check(RTS_ID_COL_FAILS,m_prefs->rts_cols.visible[COL_FAILS]);
    menu.Check(RTS_ID_COL_UNITS,m_prefs->rts_cols.visible[COL_UNITS]);
    menu.Check(RTS_ID_COL_TNAME,m_prefs->rts_cols.visible[COL_TNAME]);

    // Disable the 'Restore Saved' option if the user has no app-defaults file
    if (!m_prefs->GetHasPreferences())
    	menu.Enable(RTS_ID_COL_DEFAULTS, false);

    // Launch popup menu
    PopupMenu(&menu, pos.x, pos.y);
}


/*
 * Loop run cleanup
 * After a real-time run, close the stdf file, perform an output summary,
 * delete the dlog entry, and re-enable the gui widgets.
 */
void MainFrame::cleanupLoopRun()
{
	//int		status;
	signed int	loop_timeout;

	// Close the stdf file
	m_test_program->ClosePartialFile();

	// Output Summary to clear out any existing DLOG
	/*status =*/ m_evxa->OutputSummary();

	// Wait until summary has finished
	loop_timeout = 0;
	while(!m_evxa->GetSummaryDone() && (loop_timeout<500)){
		wxMilliSleep(10);
		loop_timeout++;
	}

	// Delete dlog entry
	/*status =*/ m_evxa->DeleteDlogClient();

	// Clear status bar message
	printStatusBarBottom (" ", SB_MESSAGE, 10);

	// Reset GUI widgets
	enableGuiElements(RTS_START_BTN|RTS_LOAD_BTN|RTS_SAVE_BTN|RTS_LOOP_RUN_BOX, true);
	enableGuiElements(RTS_STOP_BTN|RTS_PROGRESS_BAR|RTS_PROGRESS_TEXT, false);

	// Loop run is finished and cleaned up
	SetTesterRunning(false);

	// Reset Stop button tooltip (in case it was changed by passive run)
	m_toolbar->SetToolShortHelp(RTS_ID_STOP, wxT("Stop the collection process"));
}


/*
 * Print a message to the bottom status bar for 'msg_time_ms' milliseconds.
 * If, msg_time_ms = 0, the message lasts until another message replaces it.
 */
void MainFrame::printStatusBarBottom (const wxString& message, int statusType, int msg_time_ms)
{
	wxColour color;

	// Set the text color based on the message type
	if (statusType == SB_WARNING){
	   color = wxString("#0000FF");  // blue shade
	}
	else if (statusType == SB_ERROR){
	   color = wxString("#CB0000");  // red shade
	}
	else if (statusType == SB_MESSAGE){
		color = wxString("#887426"); // dark orange
	}
	else
		color = wxString("Black");

	// Display the message
	m_status_bar->SetText(message, color);

	// Start timer to clear the message after (msg_time_ms) milliseconds
	if (msg_time_ms)
		m_sBarTimer.Start(msg_time_ms, true);
}


/*
 * Keep pulsing the indeterminate progress bar
 * until m_pulse_progress_bar is set false
 */
void MainFrame::pulseProgressBar()
{
	m_pulse_progress_bar = true;
	while (m_pulse_progress_bar){
		wxMilliSleep(200);
		m_status_bar->SetProgressPulse();
		m_status_bar->SetProgressPulse();
		m_status_bar->SetProgressPulse();
		wxGetApp().Yield();
	}
}


/*
 * Calculate the widths of all visible columns and, if necessary,
 * resize the last column to fill up the available window space.
 */
void MainFrame::resizeLastColumn()
{
	/*
	 * Resize the TNAME column to match the size of the window
	 * if it's visible and greater than 150 pixels
	 */
	// Calculate widths of visible columns
	if (m_prefs->rts_cols.visible[COL_TNAME]){
		int col_sz=0;
		for (int i=0; i < NUM_COLS; i++){
			if (m_prefs->rts_cols.visible[i])
				col_sz += m_prefs->rts_cols.width[i];
		}

		wxSize main_sz;
		this->GetClientSize(&main_sz.x, &main_sz.y);	//Does not include toolbar or status bar

		// If the main window size is into the last column, then resize that column
		if (main_sz.x > (col_sz - m_prefs->rts_cols.width[COL_TNAME])){
			int new_tname_sz =  m_prefs->rts_cols.width[COL_TNAME] + (main_sz.x - col_sz);
			if (new_tname_sz > 150){
				m_statList->SetColumnWidth(COL_TNAME, new_tname_sz);
				m_prefs->rts_cols.width[COL_TNAME] = new_tname_sz;
			}
		}
	}
}


/*
 * This internal function performs the text parse of the filter box
 * and sends the results to the TestProgram to do the filtering.
 */
bool MainFrame::filterHandler()
{
	wxString 			filter_text;
	vector <FilterPair> tnum_pairs;
	vector <string> 	tnames;
	bool  				good_parse;
	wxColour light_green (158, 253, 148);
	wxColour light_red   (251, 98, 91);
	string 				saved_tname = "";
	int					site_idx;
	static signed int 		prev_idx;
	signed int	 			num_tests, test_idx, new_test_idx, saved_tnum=0;
	xTest      		   *test_ptr=NULL;

    // Lock the mutex. If the mutex is still locked, this function will wait.
//	wxMutexLocker lock(g_mutex);

//	g_mutex.Lock();
//
//	// Get selected row
//	test_idx = m_statList->GetFirstSelected();
//	if (test_idx != -1)
//		test_ptr = m_test_program->GetTestByRowAndSiteIdx(test_idx, GetAllSiteIndex());
//
//	// Store tnum and tname
//	if (test_ptr){
//		saved_tname = test_ptr->tname;
//		saved_tnum  = test_ptr->tnum;
//	}

	// Read text input from filter box
	filter_text = m_filterText->GetValue();

	// Build the filter from the text input
	good_parse = ParseTextRange(filter_text, tnum_pairs, tnames);

	// Perform the actual filter
    num_tests = m_test_program->SetTestFilter(tnum_pairs, tnames);

    // Update the stats display
    if (num_tests >= 0){
    	m_statList->SetItemCount(num_tests);

    	if (good_parse)
    		m_filterText->SetBackgroundColour(light_green);
    	else
    		m_filterText->SetBackgroundColour(wxT("Yellow"));
    }
    else
    	m_filterText->SetBackgroundColour(wxT("LightRed"));

//	// Find new location of selected test
//	if (test_ptr){
//		new_test_idx = m_test_program->GetRowByTest(saved_tnum, saved_tname);
//		m_statList->EnsureVisible(new_test_idx);
//	}
//
//	g_mutex.Unlock();
//printf("old: %ld  new: %ld\n", test_idx, new_test_idx);
//	if (new_test_idx != test_idx){
//		m_statList->Select(-1, false);
//		m_statList->Select(new_test_idx);
//	}

    return (good_parse);
}


bool MainFrame::sortHandler(int clicked_col, bool update_the_dir)
{
	string 	saved_name = "";
	signed int	saved_num = 0, test_idx, new_test_idx;
	int		site_idx;
	wxPoint start_pos, end_pos;
	xTest  *test_ptr=NULL;

	// Sort with All Sites data if the following columns were clicked
	if (clicked_col == COL_INDEX || clicked_col == COL_TNUM || clicked_col == COL_TNAME)
		site_idx = GetAllSiteIndex();
	else
		site_idx = GetSiteIndex();

	// Update the sort direction arrow
	if (update_the_dir){
		// Sorting the current column (reverse the sort)
		if (clicked_col == rts_sort.col){
			rts_sort.sort_up = !rts_sort.sort_up;
			m_statList->SetColumnImage(clicked_col, rts_sort.sort_up ? 0 : 1);
		}
		else{
			// Sorting a new column (sort ascending)
			m_statList->ClearColumnImage(rts_sort.col);
			rts_sort.col     = clicked_col;
			rts_sort.sort_up = true;
			m_statList->SetColumnImage(clicked_col, 0);
		}
	}

    // Lock the mutex. If the mutex is still locked, this function will wait.
	g_mutex.Lock();

	// Store the current selected test so we can reselect it after the sort
	test_idx = m_statList->GetFirstSelected();
    m_statList->GetItemPosition(test_idx, start_pos);
	if (test_idx != -1)
		test_ptr = m_test_program->GetTestByRowAndSiteIdx(test_idx, site_idx);

	// Store tnum and tname
	if (test_ptr){
		saved_name = test_ptr->tname;
		saved_num  = test_ptr->tnum;
	}

	// Perform the sort
    myTimer.start();
	if (rts_sort.sort_up)
		m_test_program->SortTestsOnSite(site_idx, clicked_col, SORT_UP);
	else
		m_test_program->SortTestsOnSite(site_idx, clicked_col, SORT_DOWN);
    myTimer.stop();
    if (m_test_program->GetSpeedTestDebug()) printf("Column sort: %8.3f ms\n", myTimer.getElapsedTimeInMilliSec());

	// Filter results (if requested)
	if (m_tests_are_filtered){
		filterHandler();
	}
	else
		m_statList->SetItemCount(m_test_program->GetNumTests());
	//	m_statList->SetItemCount ((long)m_test_program->GetNumGlobalTests());		    // Tell listctrl how many rows to display

	// Find new location of selected test
	if (test_ptr){
		new_test_idx = m_test_program->GetRowByTest(saved_num, saved_name);
		m_statList->EnsureVisible(new_test_idx);
		m_statList->GetItemPosition(new_test_idx, end_pos);
		m_statList->ScrollList((end_pos.x-start_pos.x), (end_pos.y-start_pos.y));
	}
	g_mutex.Unlock();

	// Selection must be done outside of the mutex lock
	// because OnRowClick will re-lock it
	if (test_ptr && new_test_idx != test_idx){
		// Since we're just reselecting the same test, don't replot the same data
		m_dont_replot = true;
		m_statList->Select(-1, false);
		m_statList->Select(new_test_idx);
	}

    return (true);
}


/*
 * Launch the external plotter (to allow for zooming)
 */
void MainFrame::LaunchExternalPlot ( signed int row_id )
{
	if (row_id != -1){
		m_plotter->CreateTrendPict (row_id, m_plotter->GetTrendPlot(), RTS_PLOT_X11,
								m_prefs->GetTrendZoom(), m_prefs->GetShowGrid(),
								m_prefs->GetTrendShowMean(), m_prefs->GetWhiteBg(), false);
	}
}


/*
 * Simulated tr_find_file
 */
wxString MainFrame::WxFindFile ( wxString path,  wxString sub_dir, wxString filename )
{
   if ((path.IsEmpty()) || (filename.IsEmpty())) return wxEmptyString;

   wxStringTokenizer tokenizer(path, ":");
   while (tokenizer.HasMoreTokens())
   {
      wxString token = tokenizer.GetNextToken();
      wxString check_path = token;
      if(!sub_dir.IsEmpty())
      {
        check_path += "/";
        check_path += sub_dir;
      }
      check_path += "/";
      check_path += filename;

      if(wxFileExists(check_path))
      {
        return check_path;
      }
   }
   // If we didn't find the rts_icons directory, make one last check in CWD/rts_icons
   if (sub_dir == wxT("rts_icons")){
		wxString old_path = m_icon_dir + wxT("/") + filename;
		if (wxFileExists(old_path))
			return old_path;
   }
    return wxEmptyString;
}


/*
 * This function parses a site list and returns it as
 * comma-separated text of the form: "1 - 4, 6, 8"
 */
wxString MainFrame::ParseSiteList(xTestProgram *program)
{
	wxString		parse_string;
	unsigned int	num_sites=0, site_num;
	int				site_idx, prev_site_num, first_site_num, consecutive_count;
	xSite		   *site_ptr=NULL;

	num_sites 			= program->GetNumSites() - 1;
	prev_site_num 		= -999;
	consecutive_count 	= 0;

	// Loop through all sites to create text string
	for (site_idx=0; site_idx < num_sites; site_idx++){
		site_ptr = program->GetSiteRefByNumericOrder(site_idx);

		if (site_ptr){
			site_num = site_ptr->GetSiteNum();

			// Special handling for the first site
			if (site_idx == 0){
				parse_string   = wxString::Format("%d", site_num);
				first_site_num = site_num;
				prev_site_num  = site_num;
			}
			// Found a non-consecutive site number
			else if (site_num != prev_site_num+1){
				if (consecutive_count > 1){
					parse_string = parse_string +
									wxString::Format(" - %u, %u", prev_site_num, site_num);
				}
				else{
					if (prev_site_num == first_site_num)
						parse_string = parse_string + wxString::Format(", %u", site_num);
					else
						parse_string = parse_string + wxString::Format(", %u, %u", prev_site_num, site_num);
				}
				consecutive_count = 0;
				prev_site_num     = site_num;
			}
			else{
				prev_site_num = site_num;
				consecutive_count++;
			}
		}
	}
	if (consecutive_count > 1)
		parse_string = parse_string + wxString::Format(" - %u", site_num);
	else if (consecutive_count == 1)
		parse_string = parse_string + wxString::Format(", %u", site_num);

	return(parse_string);
}


/*
 * This function parses a test number/name comma-separated filter of the form:
 * "continui", 1000, 1005, 1100-1300, "Leakage"
 *
 * Where:
 * Numbers can be a single test or a range of tests.
 * Strings can be a sub-string match of any test name.
 *
 * The results are put into two vectors:
 *
 * pairs       = Holds test range pairs inside the filter_pair class
 * string_list = Holds sequence of test name sub-strings for matching
 *
 * Returns: true  = if parse found no errors
 * 			false = if there was bad input
 */
bool MainFrame::ParseTextRange(wxString text_in, vector <FilterPair> &pairs, vector <string> &string_list)
{
	FilterPair	this_filter;
	wxString	parse_string;
	int			result=0;
	bool		ret_val = true;
	int			i, quote_cnt;
	unsigned int start_range, end_range;

	// Remove all whitespace
	i = 0;
	quote_cnt = 0;
	while (i < text_in.length()){
		if (text_in[i] == '"'){
			quote_cnt++;
		}
		if ((quote_cnt % 2 == 0) && (text_in[i] == ' ')){
			text_in = text_in.erase(i, 1);
		}
		else
			i++;
	}

	// Break into ',' separated tokens
	wxStringTokenizer tokenizer(text_in, ",");
	while (tokenizer.HasMoreTokens()){
		wxString token = tokenizer.GetNextToken();

		// Parse with sscanf to match test number ranges first  (num1-num2)
		result = sscanf(token, "%u-%u", &start_range, &end_range);

		// Got a valid test number range
		if (result == 2){
			this_filter.start = start_range;
			this_filter.stop  = end_range;
			pairs.push_back(this_filter);
		}
		// Got a single test
		else if (result == 1){
			this_filter.start = start_range;
			this_filter.stop  = start_range;
			pairs.push_back(this_filter);
		}
		// Got no match, check for a string beginning and ending in quotes
		else{
			wxString temp;
			if (token.StartsWith(wxT("\""), &token))
				if (token.EndsWith(wxT("\""), &temp)){
					string_list.push_back(string(temp));
				}
				else {
					ret_val = false;
				}
			else {
				ret_val = false;
			}
		}
	}
	return (ret_val);
}


/*
 * Calculate the plot window sizes
 */
void MainFrame::CalcWindowSizes()
{
	int sash_x, sash_y, offset;
	wxSize main_sz;

	offset = 33; //122; // Height of the Site chooser

	wxWindow *main = FindWindowById(RTS_ID_FRAME);
	wxSplitterWindow *horiz = (wxSplitterWindow *) FindWindowById(RTS_ID_HORIZ_SASH);
	wxSplitterWindow *vert  = (wxSplitterWindow *) FindWindowById(RTS_ID_VERT_SASH);

	if (horiz && vert && main) {
		main->GetClientSize(&main_sz.x, &main_sz.y);	//Does not include toolbar or status bar
		sash_x = vert->GetSashPosition();
		sash_y = horiz->GetSashPosition();

		m_leftWinSize.x   = sash_x;
		m_leftWinSize.y   = main_sz.y - sash_y - offset;
		m_rightWinSize.x  = main_sz.x - sash_x;
		m_rightWinSize.y  = m_leftWinSize.y;
		m_left_win_loc.x  = 0;
		m_left_win_loc.y  = main_sz.y - m_leftWinSize.y;
		m_right_win_loc.x = m_leftWinSize.x;
		m_right_win_loc.y = main_sz.y - m_rightWinSize.y;
	}
}


/*
 * Store the plot window sizes in the prefs class
 */
void MainFrame::StoreWindowSizes()
{
	int sash_x, sash_y;
	wxSize main_sz;

	wxWindow *main          = FindWindowById(RTS_ID_FRAME);
	wxSplitterWindow *horiz = (wxSplitterWindow *) FindWindowById(RTS_ID_HORIZ_SASH);
	wxSplitterWindow *vert  = (wxSplitterWindow *) FindWindowById(RTS_ID_VERT_SASH);

	if (horiz && vert && main) {
		main->GetClientSize(&main_sz.x, &main_sz.y);	//Does not include toolbar or status bar
		sash_x = vert->GetSashPosition();
		sash_y = horiz->GetSashPosition();
	}

	// Store preferences
	m_prefs->SetWindowPos (main->GetPosition());
	m_prefs->SetWindowSize(main->GetSize());
	m_prefs->SetHorizontalSash(sash_y);
	m_prefs->SetVerticalSash  (sash_x);
}


/*
 * Convenience function to access the Prefs class
 * through the MainFrame class (so it can be used
 * inside the rtsApp class)
 */
int MainFrame::GetSavedHorizSash()
{
	return (m_prefs->GetHorizontalSash());	// Return horizontal sash preference value
}


/*
 * Convenience function to access the Prefs class
 * through the MainFrame class (so it can be used
 * inside the rtsApp class)
 */
int MainFrame::GetSavedVertSash()
{
	return (m_prefs->GetVerticalSash());	// Return the vertical sash preference value
}


/*
 *  Method to refresh the data and display of both plots
 */
void MainFrame::UpdateBothPlots()
{
	Timer 	_timer;
	signed int 	test_idx;

    // Lock the mutex. If the mutex is still locked, this function will wait.
	wxMutexLocker lock(g_mutex);

	// Poll the GUI for the left & right plot sizes
	_timer.start();
	CalcWindowSizes();
	_timer.stop();
	if (GetPlotDebug()) system("clear");		//clears the screen
	if (GetPlotDebug()) printf("%-20s %8.3f ms\n",  "Calc Window Sizes:", _timer.getElapsedTimeInMilliSec());

	// Send window pane sizes to the plotter
	_timer.start();
	m_plotter->SetTrendPlotSize(m_leftWinSize);
	m_plotter->SetHistPlotSize (m_rightWinSize);
	_timer.stop();
	if (GetPlotDebug()) printf("%-20s %8.3f ms\n",  "Set Plot Sizes:", _timer.getElapsedTimeInMilliSec());

	// Get the selected stats row
	test_idx = m_statList->GetFirstSelected();

	_timer.start();
	UpdateLeftPlot (test_idx); // Trend
	_timer.stop();
	if (GetPlotDebug()) printf("%-20s %8.3f ms\n\n",  "Trend total:", _timer.getElapsedTimeInMilliSec());
	_timer.start();
	UpdateRightPlot(test_idx); // Histogram
	_timer.stop();
	if (GetPlotDebug()) printf("%-20s %8.3f ms\n\n",  "Histogram total:", _timer.getElapsedTimeInMilliSec());
}


/*
 *  Method to refresh the data and display of the trend plot
 */
void MainFrame::UpdateLeftPlot(signed int test_idx)
{
	Timer	_timer;
	bool	trend_ok = false;

	// Write trend data to disk
	_timer.start();
	if (test_idx != -1)
		m_plotter->CreateTrendData (test_idx);
	_timer.stop();
	if (GetPlotDebug()) printf("%-20s %8.3f ms\n",  "Trend data:", _timer.getElapsedTimeInMilliSec());

	// Create trend png
	_timer.start();
	if ((m_leftWinSize.x > (m_min_plot_size)) && (m_leftWinSize.y > (m_min_plot_size))
			&& test_idx != -1) {
			trend_ok = m_plotter->CreateTrendPict (test_idx, m_plotter->GetTrendPlot(), RTS_PLOT_PNG,
										m_prefs->GetTrendZoom(), m_prefs->GetShowGrid(),
										m_prefs->GetTrendShowMean(), m_prefs->GetWhiteBg(), false);
	}
	_timer.stop();
	if (GetPlotDebug()) printf("%-20s %8.3f ms\n",  "Trend png:", _timer.getElapsedTimeInMilliSec());

	// Display in the window
	_timer.start();
	if (trend_ok){
		m_plotter->DisplayTrend(test_idx);
	}
	else
		m_leftBitmap->Hide();
	_timer.stop();
	if (GetPlotDebug()) printf("%-20s %8.3f ms\n",  "Show trend:", _timer.getElapsedTimeInMilliSec());
}


/*
 *  Method to refresh the data and display of the histogram plot
 */
void MainFrame::UpdateRightPlot(signed int test_idx)
{
	Timer	_timer;
	bool	hist_ok = false;

	// Write histogram data to disk
	_timer.start();
	if (test_idx != -1)
		m_plotter->CreateHistogramData (test_idx);
	_timer.stop();
	if (GetPlotDebug()) printf("%-20s %8.3f ms\n",  "Histogram data:", _timer.getElapsedTimeInMilliSec());

	// Create histogram png
	_timer.start();
	if ((m_rightWinSize.x > (m_min_plot_size)) && (m_rightWinSize.y > (m_min_plot_size))
			&& test_idx != -1) {
		hist_ok = m_plotter->CreateHistogramPict (test_idx, m_plotter->GetHistogramPlot(), RTS_PLOT_PNG,
										m_prefs->GetHistZoom(), m_prefs->GetShowGrid(),
										m_prefs->GetHistShowMean(), m_prefs->GetWhiteBg(), false);
	}
	_timer.stop();
	if (GetPlotDebug()) printf("%-20s %8.3f ms\n",  "Histogram png:", _timer.getElapsedTimeInMilliSec());

	// Display in the window
	_timer.start();
	if (hist_ok)
		m_plotter->DisplayHistogram(test_idx);
	else
		m_rightBitmap->Hide();
	_timer.stop();
	if (GetPlotDebug()) printf("%-20s %8.3f ms\n",  "Show histogram:", _timer.getElapsedTimeInMilliSec());
}


/*
 * The user toggled the plot all sites choice
 */
void MainFrame::TogglePlotAllSites()
{
	m_prefs->SetShowAllSites(!m_prefs->GetShowAllSites());
	UpdateBothPlots();
}

/**
 * Get the loop run value from the text box
 * Parse to make sure it's valid
 */
int  MainFrame::GetLoopRunsValue() const 
{
    int num = 30;
    try
    {
        num = std::stoi(std::string(m_loopText->GetValue().mb_str()));
    }
    catch (const std::invalid_argument &arg)
    {
        // Since the text validator only allows numeric numbers 0-9
        // we'll only get an exception if the entry is blank  
        // In that case, we'll return the default value for runs (30)
    }

    return num;
}


/*
 * User clicked the Start button or hit [Enter] inside the Loop Run box
 */
void MainFrame::OnStart(wxCommandEvent &event)
{
	signed int loop_runs, loop_timeout;

	// Clear any current data
	m_test_program->Cleanup();

	// Clear stats display
	m_statList->SetItemCount(0);
	m_statList->Refresh();

	// Clear the plots
	m_leftBitmap->Hide();
	m_rightBitmap->Hide();

	// Tell test program class where data is coming from (used in OnSave())
	m_test_program->SetRanRealtime(true);

	// Get merge duplicate setting from gui
	m_test_program->SetMergeDupes(m_prefs->GetMergeDuplicates());

	// Set the window title to reflect the open file
	SetTitle(wxString("RTS - ") << m_evxa->GetProgramName() << " (real-time)");

	// If the user CTRL-clicked, run in passive mode (not documented)
	if (wxGetKeyState(WXK_CONTROL)) {

		// Clear site combobox
		m_sitesChoice->Clear();

		enableGuiElements(RTS_START_BTN | RTS_LOAD_BTN | RTS_SAVE_BTN | RTS_LOOP_RUN_BOX, false);
		enableGuiElements(RTS_STOP_BTN | RTS_FILTER_BOX | RTS_SITE_BOX, true);

		m_toolbar->SetToolShortHelp(RTS_ID_STOP, wxT("Stop listening and output lot summary"));

		// Delete DLOG entry from location Dlog9
		m_evxa->DeleteDlogClient();

		// Add a stats DLOG entry in location Dlog9
		m_evxa->AddDlogClient(GetDlogPath());

		wxString sys_cmd = "/bin/rm -rf " + GetDlogPath();
		system (sys_cmd.c_str());

		// Passive mode is starting
		m_passive_mode = true;
		SetTesterRunning(true);	// Used in case the user closes the program during the loop run

		// Launch thread to monitor the stdf file
		wxCriticalSection m_critical;
		m_critical.Enter();
		MonitorStdfThread *mythread = new MonitorStdfThread ( this, m_test_program, m_evxa,
															m_plotter, m_statList, m_prefs, &g_mutex );
		if(mythread) {
			mythread->Run();
		}
		m_critical.Leave();

		printStatusBarBottom(wxT("--- Monitoring the tester (run from OpTool) ---"), SB_MESSAGE, 0);

		return;
	}

	// Clear any previous progress values
	m_status_bar->SetProgressValue(0);
	m_status_bar->SetProgressText(wxT(""));

	// Enable/Disable gui elements for real-time run
	enableGuiElements(RTS_START_BTN | RTS_LOAD_BTN | RTS_SAVE_BTN | RTS_LOOP_RUN_BOX, false);
	enableGuiElements(RTS_STOP_BTN | RTS_FILTER_BOX | RTS_SITE_BOX | RTS_PROGRESS_BAR | RTS_PROGRESS_TEXT, true);

	// Get loop control value
	m_prefs->SetLoopRuns(GetLoopRunsValue());

	// Launch thread for tester loop control
	wxCriticalSection m_critical;
	m_critical.Enter();
	LoopTesterThread *mythread = new LoopTesterThread(this, m_evxa, m_test_program, m_plotter, m_statList, m_prefs,
														m_status_bar, &g_mutex, m_siteDataSource, m_prefs->GetLoopRuns());
	if (mythread) { // it was created successfully.
		mythread->Run(); // this thread will self destruct at the end of its task
	}
	m_critical.Leave();
}


/*
 * Handler for the Stop button.  When the user clicks Stop to end the loop run.
 */
void MainFrame::OnStop(wxCommandEvent &event)
{
	SetStopLoopRun(true);

	// Disable the stop button
	enableGuiElements(RTS_STOP_BTN, false);

	// Notify the user in the bottom status bar
	if (m_passive_mode){
		m_passive_mode = false;
		printStatusBarBottom(wxT("--- Closing dlog and stopping real-time monitoring ---"), SB_MESSAGE, 3000);
	}
	else
		printStatusBarBottom(wxT("--- Stopping after the next run ---"), SB_MESSAGE, 3000);
}


/** Handler for the Load button. It is used to select one or more files and load them
 * 
 * @param event is a command event
 */
void MainFrame::OnLoad(wxCommandEvent &event)
{
    // CORRELATE function (Beta)
//    if (wxGetKeyState(WXK_CONTROL))
//    {
//        OnCorrelate(event);
//        return;
//    }

	int		 filter_choice;
	wxString descrBuf  = wxT("*.std;*.stdf");
	wxString descrBuf2 = wxT("*.*");
	wxString filter = wxT("STDF (") + descrBuf + wxT(")|") + descrBuf +
					  wxT("|ALL|") + descrBuf2;

	wxGenericFileDialog dfile(
					this,
					wxT("Load File(s) -- [CTRL/SHIFT click to merge multiple files]"),
					GetLastLoadDir(), wxEmptyString, filter, wxFD_OPEN
					| wxFD_FILE_MUST_EXIST | wxFD_MULTIPLE,
					wxDefaultPosition);

	// Use previously saved file filter
	dfile.SetFilterIndex(GetLastLoadFilter());

	// Force the dialog to use the report view
	wxCommandEvent _event;
	dfile.OnReport(_event);

	// User pressed OK
	if (dfile.ShowModal() == wxID_OK) {
		wxArrayString paths, filenames;

		// Clear previous TestProgram data
		m_test_program->Cleanup();

		// Clear the listctrl
		m_statList->Select(-1, false);
		m_statList->SetItemCount(0);

		// Limit status bar max progress to 100%
		// Clear any previous progress values
		m_status_bar->SetProgressRange(100);
		m_status_bar->SetProgressValue(0);
		m_status_bar->SetProgressText(wxT(""));

		//Clear the plots
		m_leftBitmap->Hide();
		m_rightBitmap->Hide();

		// Tell test program class where data is coming from (used in OnSave())
		m_test_program->SetRanRealtime(false);

		// Set default column sort
		m_statList->ClearColumnImage(rts_sort.col);
		rts_sort.col     = COL_INDEX;
		rts_sort.sort_up = true;

		dfile.GetPaths(paths);
		dfile.GetFilenames(filenames);
		size_t count = paths.GetCount();

		// Turn off other buttons; enable progress bar
		enableGuiElements(RTS_START_BTN    | RTS_LOAD_BTN   | RTS_SAVE_BTN | RTS_SETTINGS_BTN |
						  RTS_LOOP_RUN_BOX | RTS_FILTER_BOX | RTS_SITE_BOX, false);
		enableGuiElements(RTS_PROGRESS_BAR | RTS_PROGRESS_TEXT, true);

		// Launch thread to load files
		wxCriticalSection m_critical;
		m_critical.Enter();
		LoadFileThread *mythread = new LoadFileThread(this, m_test_program, m_prefs, paths);
		if (mythread) { // it was created successfully.
			mythread->Run(); // this thread will self destruct at the end of its task
		}
		m_critical.Leave();

		// Set the window title to reflect the open file
		if (count > 1)
			SetTitle(wxString("RTS - (merged) ") << filenames[count-1]);
		else
			SetTitle(wxString("RTS - ") << filenames[0]);

		// Save current directory for next time
		SetLastLoadDir(dfile.GetDirectory());

		// Save current file filter for next time
		SetLastLoadFilter(dfile.GetFilterIndex());

		// Delete sites dialog to format it correctly on next launch
		if (m_sitesDialog){
		    m_sitesDialog->Show(false);
			delete (m_sitesDialog);
			m_sitesDialog = NULL;
		}
	}
}


/**
 * Handler invokes the generic file
 * dialog when the user clicks the Save
 * button
 * 
 * @param event is a command event
 */
void MainFrame::OnSave(wxCommandEvent &event)
{
	int				filter_choice;
	wxString 		fullFileName = wxEmptyString;
	wxString 		pathName     = wxEmptyString;
	wxString		file_seed_name;
	wxString 		filter;
	wxArrayString 	filter_buf, descr_buf;
	bool			stdf_exists = false;

	if (false) {
//	if (wxGetKeyState(WXK_CONTROL)) {
		RTSCorrelateDlog dlog(this, m_prefs, m_test_program);
		int returncode = dlog.ShowModal(); // show dialog and capture results
		if (returncode == wxID_OK) // OK button handling
		{

		}
		return;
	}

	// First check to see if real-time STDF file exists
	if ((wxFileExists(m_dlog_file_path) || wxFileExists(m_dlog_file_path_rt))
			&& m_test_program->GetRanRealtime())
		stdf_exists = true;

	descr_buf.Add (wxT("PDF"));
	descr_buf.Add (wxT("CSV"));
	if (stdf_exists){
		descr_buf.Add (wxT("STDF"));
		descr_buf.Add (wxT("PDF + CSV + STDF"));
	}
	else
		descr_buf.Add (wxT("PDF + CSV"));

	filter_buf.Add(wxT("*.pdf"));
	filter_buf.Add(wxT("*.csv"));

	if (stdf_exists){
		filter_buf.Add(wxT("*.std"));
		filter_buf.Add(wxT("*.pdf;*.csv;*.std"));
	}
	else
		filter_buf.Add(wxT("*.pdf;*.csv"));


	if (stdf_exists){
		filter = wxT("Presentation (") + descr_buf[0] + wxT(")|") + filter_buf[0] + wxT("|") +
				 wxT("Statistics (")   + descr_buf[1] + wxT(")|") + filter_buf[1] + wxT("|") +
				 wxT("Raw data (")     + descr_buf[2] + wxT(")|") + filter_buf[2] + wxT("|") +
				 wxT("ALL (")          + descr_buf[3] + wxT(")|") + filter_buf[3] + wxT("|") +
				 wxT("CPK -> Limits (")+ descr_buf[1] + wxT(")|") + filter_buf[1] + wxT("|");
	}
	else{
		filter = wxT("Presentation (") + descr_buf[0] + wxT(")|") + filter_buf[0] + wxT("|") +
				 wxT("Statistics (")   + descr_buf[1] + wxT(")|") + filter_buf[1] + wxT("|") +
				 wxT("ALL (")          + descr_buf[2] + wxT(")|") + filter_buf[2] + wxT("|") +
				 wxT("CPK -> Limits (")+ descr_buf[1] + wxT(")|") + filter_buf[1] + wxT("|");
	}

	// Set default filename to "<program name>_<date>"
	file_seed_name = m_test_program->prog_name + wxDateTime::Now().Format("_%Y%m%d_%Hh%Mm", wxDateTime::Local).c_str();
//	file_seed_name = m_test_program->prog_name + wxDateTime::Now().Format("_%b_%d_%Y", wxDateTime::Local).c_str();

	wxGenericFileDialog dfile(this, wxT("Save"), GetLastSaveDir(), file_seed_name,
			filter, wxFD_SAVE | wxFD_OVERWRITE_PROMPT, wxDefaultPosition);

	dfile.SetMessage(wxT("Save File ([.csv/.pdf/.std] extension will be appended if missing)"));

	// Force the dialog to use the report view
	wxCommandEvent _event;
	dfile.OnReport(_event);

	// Use previously saved file filter (unless it doesn't exist)
	if (GetLastSaveFilter() == 3 && stdf_exists == false)
		dfile.SetFilterIndex(0);
	else
		dfile.SetFilterIndex(GetLastSaveFilter());

	if (dfile.ShowModal() == wxID_OK) {
		fullFileName = dfile.GetPath();
		pathName     = dfile.GetDirectory();

		// Get the filter selection
		filter_choice = dfile.GetFilterIndex();

		FILE_TYPE _file_type;

		switch (filter_choice){
			// Presentation (PDF)
			case 0:
				_file_type = FILE_PDF;
				break;

			// Statistics (CSV)
			case 1:
				_file_type = FILE_CSV;
				break;

			// Raw data (STDF)
			case 2:
				if (stdf_exists)
					_file_type = FILE_STDF;
				else
					_file_type = FILE_ALL;
				break;

			// ALL (PDF + CSV + STDF)
			case 3:
				if (stdf_exists)
					_file_type = FILE_ALL;
				else
					_file_type = FILE_CSV_CPK_LIMITS;
				break;

			// CPK -> Limits
			case 4:
				_file_type = FILE_CSV_CPK_LIMITS;
				break;

			default:
				break;
		}

		// Limit status bar max progress to 100%
		// Clear any previous progress values
		m_status_bar->SetProgressValue(0);
		m_status_bar->SetProgressRange(100);
		m_status_bar->SetProgressText(wxT(""));

		// Turn off other buttons; enable progress bar
		enableGuiElements(RTS_START_BTN    | RTS_LOAD_BTN   | RTS_SAVE_BTN | RTS_SETTINGS_BTN |
						  RTS_LOOP_RUN_BOX | RTS_FILTER_BOX | RTS_SITE_BOX | RTS_STATISTICS   | RTS_PLOTS , false);
		enableGuiElements(RTS_PROGRESS_BAR | RTS_PROGRESS_TEXT, true);

    	// Display PDF dialog
    	if (_file_type == FILE_PDF || _file_type == FILE_ALL){
			RTSPdfDlog dlog(this, m_prefs, m_test_program);
			int returncode = dlog.ShowModal(); 	// show dialog and capture results
			if (returncode == wxID_OK){			// OK button handling
		    	printStatusBarBottom ("Saving PDF file...", SB_MESSAGE, 4000);  // Add status bar message
			}
			else
				_file_type = FILE_NONE;			// user pressed Cancel
    	}
		else if (_file_type == FILE_CSV_CPK_LIMITS)
		{
			RTSCpkDlog dlog(this, m_prefs);
			int returncode = dlog.ShowModal(); 	// show dialog and capture results
			if (returncode == wxID_OK)
			{
				printStatusBarBottom ("Saving CSV files...", SB_MESSAGE, 4000);  // Add status bar message
			}
			else
				_file_type = FILE_NONE;			// user pressed Cancel
		}

		// Launch thread to save files
		wxCriticalSection m_critical;
		m_critical.Enter();
		SaveFileThread *mythread = new SaveFileThread (this, m_test_program, m_prefs,
														m_plotter, _file_type, fullFileName, stdf_exists);
		if (mythread) { // it was created successfully.
			mythread->Run(); // this thread will self destruct at the end of its task
		}
		m_critical.Leave();

		// Save current directory for next time
		SetLastSaveDir(dfile.GetDirectory());

		// Save current file filter for next time
		SetLastSaveFilter(filter_choice);
	}
}


/**
 * Handler invokes the generic file
 * dialog when the user clicks the Correlate button
 *
 * @param event is a command event
 */
void MainFrame::OnCorrelate(wxCommandEvent &event)
{
	RTSCorrelateDlog dlog(this, m_prefs, m_test_program);
	int returncode = dlog.ShowModal(); // show dialog and capture results
	if (returncode == wxID_OK) // OK button handling
	{

	}
}


/*
 * Event when user clicks the Preferences/Settings button
 */
void MainFrame::OnPrefs(wxCommandEvent &event)
{
	// CTRL key + click --> show debug mode options (internal use)
	if (wxGetKeyState(WXK_CONTROL)){
		RTSDebugDlog dlog(this, m_test_program);

		int returncode = dlog.ShowModal(); // show dialog and capture results
		if (returncode == wxID_OK) // OK button handling
		{
			//~ cout << "outside: " << ENABLE_STDF_DEBUG << endl;
		}
	}
	else{
		RTSPrefDlog dlog(m_prefs, this);

		int returncode = dlog.ShowModal(); // show dialog and capture results
		if (returncode == wxID_OK) // OK button handling
		{
			// Store the MPR preferences directly in the test program class
			if (m_prefs->GetMprPhysical())
				m_test_program->SetMprRecordType(MPR_PHYSICAL);
			else if (m_prefs->GetMprLogical())
				m_test_program->SetMprRecordType(MPR_LOGICAL);
			else
				m_test_program->SetMprRecordType(MPR_CHANNEL);

            // Send message to the status bar to notify the user
            // that preferences have been saved
            wxCommandEvent send_status_bar_msg(wxEVT_STATUS_BAR_MESSAGE);

            send_status_bar_msg.SetString(wxT("--- Preferences saved ---"));
            send_status_bar_msg.SetInt(4000);
            AddPendingEvent(send_status_bar_msg);
		}
	}
}


/*
 * Display Help graphic and provide button to help document
 */
void MainFrame::OnHelp(wxCommandEvent &event)
{
	// If the user CTRL-clicked, run the unit test if in the vobs (not documented)
	if (wxGetKeyState(WXK_CONTROL)) {
		// Turn off other buttons; enable progress bar
		//~ enableGuiElements(RTS_START_BTN    | RTS_LOAD_BTN   | RTS_SAVE_BTN | RTS_SETTINGS_BTN |
						  //~ RTS_LOOP_RUN_BOX | RTS_FILTER_BOX | RTS_SITE_BOX, false);
		//~ enableGuiElements(RTS_PROGRESS_BAR | RTS_PROGRESS_TEXT, true);

		//~ if (ENABLE_STDF_DEBUG)
			//~ printStatusBarBottom(wxT("--- Enabling debug data ---"), SB_MESSAGE, 5000);
		//~ else
			//~ printStatusBarBottom(wxT("--- Disabling debug data ---"), SB_MESSAGE, 5000);

		//~ RTSUnitTest *rts_test = new RTSUnitTest(this, m_evxa, m_test_program, m_prefs);
        RTSUnitTest();
	}
	else {
		RTSHelpDlog dlog(this);
		int returncode = dlog.ShowModal(); // show dialog and capture results
		if (returncode == wxID_OK) // OK button handling
		{

		}
	}

}


/**
 * Handler invokes the generic file
 * dialog when the user selects Save
 * from the Trend right-click menu
 *
 * @param event is a command event
 */
void MainFrame::OnSaveTrend(wxCommandEvent &event)
{
	// Launch file dialog to save the trend plot
	savePlot(RTS_PLOT_TREND);
}


/**
 * Handler invokes the generic file
 * dialog when the user selects Save
 * from the Histogram right-click menu
 *
 * @param event is a command event
 */
void MainFrame::OnSaveHistogram(wxCommandEvent &event)
{
	// Launch file dialog to save the trend plot
	savePlot(RTS_PLOT_HIST);
}


/*
 * User hit ENTER in the loop-run text box.  Start collecting data.
 */
void MainFrame::OnLoopRunTextEnterPressed(wxCommandEvent &event)
{
	OnStart(event);
}


/*
 * Called when the horizontal sash is changed
 */
void MainFrame::OnHorizSplit(wxCommandEvent &event)
{
	if (GetWindowDoneMoving()) {
		signed int test_idx;
		bool hist_ok  = false;
		bool trend_ok = false;

		// Poll the GUI for the left & right plot sizes
		CalcWindowSizes();

		// Send window pane sizes to the plotter
		m_plotter->SetTrendPlotSize(m_leftWinSize);
		m_plotter->SetHistPlotSize (m_rightWinSize);

		// Get the selected stats row
		test_idx = m_statList->GetFirstSelected();

		// As a backup, try to get the focused item
		if (test_idx == -1)
			test_idx = m_statList->GetFocusedItem();

	    // Lock the mutex. If the mutex is still locked, this function will wait.
		wxMutexLocker lock(g_mutex);

		// Trend
		if ((m_leftWinSize.x > (m_min_plot_size)) && (m_leftWinSize.y > (m_min_plot_size))
				&& test_idx != -1)
			trend_ok = m_plotter->CreateTrendPict (test_idx, m_plotter->GetTrendPlot(), RTS_PLOT_PNG,
									m_prefs->GetTrendZoom(), m_prefs->GetShowGrid(),
									m_prefs->GetTrendShowMean(), m_prefs->GetWhiteBg(), false);

		// Histogram
		if ((m_rightWinSize.x > (m_min_plot_size)) && (m_rightWinSize.y > (m_min_plot_size))
				&& test_idx != -1)
			hist_ok = m_plotter->CreateHistogramPict (test_idx, m_plotter->GetHistogramPlot(), RTS_PLOT_PNG,
											m_prefs->GetHistZoom(), m_prefs->GetShowGrid(),
											m_prefs->GetHistShowMean(), m_prefs->GetWhiteBg(), false);

		// Display both plots in the window
		if (trend_ok)
			m_plotter->DisplayTrend(test_idx);
		else
			m_leftBitmap->Hide();

		if (hist_ok)
			m_plotter->DisplayHistogram(test_idx);
		else
			m_rightBitmap->Hide();
	}
}

/*
 * Called when the vertical sash is changed
 */
void MainFrame::OnVertSplit(wxCommandEvent &event)
{
	if (GetWindowDoneMoving()) {
		signed int test_idx;
		bool hist_ok  = false;
		bool trend_ok = false;

		// Poll the GUI for the left & right plot sizes
		CalcWindowSizes();

		// Send window pane sizes to the plotter
		m_plotter->SetTrendPlotSize(m_leftWinSize);
		m_plotter->SetHistPlotSize (m_rightWinSize);

		// Get the selected stats row
		test_idx = m_statList->GetFirstSelected();

		// As a backup, try to get the focused item
		if (test_idx == -1)
			test_idx = m_statList->GetFocusedItem();

	    // Lock the mutex. If the mutex is still locked, this function will wait.
		wxMutexLocker lock(g_mutex);

		// Trend
		if ((m_leftWinSize.x > (m_min_plot_size)) && (m_leftWinSize.y > (m_min_plot_size))
				&& test_idx != -1)
			trend_ok = m_plotter->CreateTrendPict (test_idx, m_plotter->GetTrendPlot(), RTS_PLOT_PNG,
									m_prefs->GetTrendZoom(), m_prefs->GetShowGrid(),
									m_prefs->GetTrendShowMean(), m_prefs->GetWhiteBg(), false);

		// Histogram
		if ((m_rightWinSize.x > (m_min_plot_size)) && (m_rightWinSize.y > (m_min_plot_size))
				&& test_idx != -1)
			hist_ok = m_plotter->CreateHistogramPict (test_idx, m_plotter->GetHistogramPlot(), RTS_PLOT_PNG,
											m_prefs->GetHistZoom(), m_prefs->GetShowGrid(),
											m_prefs->GetHistShowMean(), m_prefs->GetWhiteBg(), false);

		// Display both plots in the window
		if (trend_ok)
			m_plotter->DisplayTrend(test_idx);
		else
			m_leftBitmap->Hide();

		if (hist_ok)
			m_plotter->DisplayHistogram(test_idx);
		else
			m_rightBitmap->Hide();
	}
}


/** OnWindowResize
 @the main window is changing in size
 */
void MainFrame::OnWindowResize(wxSizeEvent &event)
{
	// Resize the last column to use all the available window space
	resizeLastColumn();
	
	/*
	 * First time inside, "m_window_done_moving" is true
	 *
	 * Since the window resize event constantly triggers a sash resize event and
	 * we only want to update the plots when everything has *stopped* moving,
	 * we need to lock-out the sash resize event and start a timer to find out when
	 * the main window has stopped moving.  Then we'll update the plots.
	 */

	m_window_done_moving = false;
	m_windowSizeTimer.Start(200, true);

	// Need to refresh the panel to avoid tearing in the column headers
	wxPanel *page = (wxPanel *) FindWindowById(RTS_ID_PAGE);
	page->Refresh();

	// Skip the rest of the events
	event.Skip();
}


/*
 * Event triggered from the window size timer
 * Creates new plots once the whole window has stopped moving for 200ms
 */
void MainFrame::OnWindowResizeTimer( wxTimerEvent& event )
{
	// Update our internal variable
	m_window_done_moving = true;

	// Replot both
	UpdateBothPlots();
}


/*
 *  When user clicks on a column header to sort
 */
void MainFrame::OnColHeaderClick(wxListEvent& event)
{
	int clicked_col = event.GetColumn();

	// Sort the column and update the arrow indicator
	sortHandler(clicked_col, true);
}


/*
 *  When user right-clicks on a column header for context menu
 */
void MainFrame::OnColHeaderRightClick(wxListEvent& event)
{
	showColHeaderContextMenu(event.GetPoint());
}


/*
 *  When user right-clicks on a column header for context menu
 */
void MainFrame::OnShowColumns(wxCommandEvent &event)
{
	int which_col;

	if (event.GetId() == RTS_ID_COL_ALL){
		for (int col=0; col < NUM_COLS; col++)
			m_prefs->rts_cols.visible[col] = true;		// Show all columns
	}
	else if (event.GetId() == RTS_ID_COL_DEFAULTS){
		m_prefs->LoadAppPreferences(true);				// Reload column settings from app-defaults file
	}
	else{
		which_col = event.GetId() - RTS_ID_COL_INDEX;
		m_prefs->rts_cols.visible[which_col] = !m_prefs->rts_cols.visible[which_col];
	}

	// Update column display
	m_statList->PrefsChanged();
	
	// Expand the last column if necessary
	resizeLastColumn();
}


/*
 *  When user clicks on a row or uses the arrow keys
 *  We need to plot this test
 */
void MainFrame::OnRowSelect(wxListEvent& event)
{
	// First check private variable to see if we can ignore the row click
	// because it came from another gui event
	if (m_dont_replot){
		m_dont_replot = false;
		return;
	}

	// Replot both
//	UpdateBothPlots();
	m_keyPressTimer.Start(50, true);  // calls OnKeyPressTimer()
}


/*
 *  When user clicks off a row
 */
void MainFrame::OnRowDeselect(wxListEvent& event)
{
//	long	test_idx;
//	Timer   timer;
//	bool	trend_ok, hist_ok;
//
//	printf("OnRowDeselect\n");
//	printf("selected row: %ld\n", m_statList->GetFirstSelected());
//	printf("focused row:  %ld\n\n", m_statList->GetFocusedItem());
}


/*
 *  When user presses a key inside the stats list ctrl
 */
void MainFrame::OnStatsDownArrow(wxListEvent& event)
{
//	printf("OnStatsDownArrow:  %d\n", event.GetKeyCode());
}


/*
 * Event triggered from key press timer
 * Creates new plots as long as the user isn't holding down
 * an arrow key to scroll quickly
 */
void MainFrame::OnKeyPressTimer( wxTimerEvent& event )
{
	Timer   		timer;
	double			plot_time;

	timer.start();

	// Replot both
	UpdateBothPlots();

	timer.stop();
	plot_time = timer.getElapsedTimeInMilliSec();
	//~ if (GetPlotDebug()) cout << "Gnuplot time: " << plot_time << " ms.\n" << endl;
	if (GetPlotDebug()) printf("%-20s %8.3f ms\n",  "Gnuplot time:", plot_time);
}


/*
 *  Event to update both plots from real-time thread
 */
void MainFrame::OnPlotRealTime(wxCommandEvent& event)
{
	signed int test_idx;

	// Get the selected stats row
	test_idx = m_statList->GetFirstSelected();

	// Update the display
	m_plotter->DisplayTrend    (test_idx);
	m_plotter->DisplayHistogram(test_idx);
}


/*
 *  Event triggered when plot sizes have changed
 */
void MainFrame::OnUpdatePlotSize(wxCommandEvent& event)
{
	signed int	test_idx;
	bool	hist_ok  = false;
	bool	trend_ok = false;

	// Poll the GUI for the left & right plot sizes
	CalcWindowSizes();

	// Send window pane sizes to the plotter
	m_plotter->SetTrendPlotSize(m_leftWinSize);
	m_plotter->SetHistPlotSize (m_rightWinSize);

	// Get the selected stats row
	test_idx = m_statList->GetFirstSelected();

	// As a backup, try to get the focused item
//	if (test_idx == -1)
//		test_idx = m_statList->GetFocusedItem();

    // Lock the mutex. If the mutex is still locked, this function will wait.
	wxMutexLocker lock(g_mutex);

	// Create trend png
	if ((m_leftWinSize.x > (m_min_plot_size)) && (m_leftWinSize.y > (m_min_plot_size))
			&& test_idx != -1) {
		trend_ok = m_plotter->CreateTrendPict (test_idx, m_plotter->GetTrendPlot(), RTS_PLOT_PNG,
									m_prefs->GetTrendZoom(), m_prefs->GetShowGrid(),
									m_prefs->GetTrendShowMean(), m_prefs->GetWhiteBg(), false);
	}

	// Create histogram png
	if ((m_rightWinSize.x > (m_min_plot_size)) && (m_rightWinSize.y > (m_min_plot_size))
			&& test_idx != -1) {
		hist_ok = m_plotter->CreateHistogramPict (test_idx, m_plotter->GetHistogramPlot(), RTS_PLOT_PNG,
									m_prefs->GetHistZoom(), m_prefs->GetShowGrid(),
									m_prefs->GetHistShowMean(), m_prefs->GetWhiteBg(), false);
	}

	// Display both plots in the window
	if (trend_ok)
		m_plotter->DisplayTrend    (test_idx);
	else
		m_leftBitmap->Hide();

	if (hist_ok)
		m_plotter->DisplayHistogram(test_idx);
	else
		m_rightBitmap->Hide();
}


/*
 * Event called when the left mouse button (M1) is released inside the left plot
 * Toggles the zoom setting of the Trend plot
 */
void MainFrame::OnLeftPlotM1Up(wxMouseEvent& event)
{
	signed int test_idx;
	bool previous_zoom, trend_ok;

    // Lock the mutex. If the mutex is still locked, this function will wait.
	wxMutexLocker lock(g_mutex);

	// Toggle the trend zoom
	previous_zoom = m_prefs->GetTrendZoom();
	m_prefs->SetTrendZoom(!previous_zoom);

	// Get currently selected row and update the plot
//	UpdateLeftPlot(m_statList->GetFirstSelected());

	// Get the selected stats row
	test_idx = m_statList->GetFocusedItem();
//	test_idx = m_statList->GetFirstSelected();

	// Create trend png
	if ((m_leftWinSize.x > (m_min_plot_size)) && (m_leftWinSize.y > (m_min_plot_size))
			&& test_idx != -1) {
//			trend_ok = m_plotter->CreateTrendPNG(test_idx);
			trend_ok = m_plotter->CreateTrendPict (test_idx, m_plotter->GetTrendPlot(), RTS_PLOT_PNG,
										m_prefs->GetTrendZoom(), m_prefs->GetShowGrid(),
										m_prefs->GetTrendShowMean(), m_prefs->GetWhiteBg(), false);
	}

	// Display the plot in the window
	if (trend_ok)
		m_plotter->DisplayTrend(test_idx);

	//skip the event.
	event.Skip();
}


/*
 * Event called when the left mouse button (M1) is released inside the right plot
 * Toggles the zoom setting of the Histogram plot
 */
void MainFrame::OnRightPlotM1Up(wxMouseEvent& event)
{
	signed int test_idx;
	bool previous_zoom, hist_ok;

    // Lock the mutex. If the mutex is still locked, this function will wait.
	wxMutexLocker lock(g_mutex);

	// Toggle the histogram zoom
	previous_zoom = m_prefs->GetHistZoom();
	m_prefs->SetHistZoom(!previous_zoom);

	// Get currently selected row and update the plot
//	UpdateRightPlot(m_statList->GetFirstSelected());

	// Get the selected stats row
	test_idx = m_statList->GetFocusedItem();
//	test_idx = m_statList->GetFirstSelected();

	// Create histogram png
	if ((m_rightWinSize.x > (m_min_plot_size)) && (m_rightWinSize.y > (m_min_plot_size))
			&& test_idx != -1) {
			hist_ok = m_plotter->CreateHistogramPict (test_idx, m_plotter->GetHistogramPlot(), RTS_PLOT_PNG,
											m_prefs->GetHistZoom(), m_prefs->GetShowGrid(),
											m_prefs->GetHistShowMean(), m_prefs->GetWhiteBg(), false);
	}

	// Display the plot in the window
	if (hist_ok)
		m_plotter->DisplayHistogram(test_idx);

	//skip the event.
	event.Skip();
}


/*
 * Event called when the right mouse button (M3) is pressed inside the left plot
 * Triggers the pull-down menu inside the Trend plot
 */
void MainFrame::OnLeftPlotM3Down(wxMouseEvent& event)
{
	signed int test_idx;
	bool previous_zoom, trend_ok;

	// Launch the context menu
	showTrendContextMenu(event.GetPosition());
}


/*
 * Event called when the right mouse button (M3) is pressed inside the right plot
 * Triggers the pull-down menu inside the Histogram plot
 */
void MainFrame::OnRightPlotM3Down(wxMouseEvent& event)
{
	signed int test_idx;
	bool previous_zoom, trend_ok;

	// Launch the context menu
	showHistogramContextMenu(event.GetPosition());
}


/*
 * Event for launching a zoomable gnuplot window
 * From a right-click menu popup
 */
void MainFrame::OnLaunchExternalPlot(wxCommandEvent &event)
{
	signed int	row_id;

	row_id = m_statList->GetFirstSelected();
	if (row_id != -1)
		LaunchExternalPlot(row_id);
}

/*
 * Event for changing the sites that are being displayed in the plots
 */
void MainFrame::OnSetPlotSites(wxCommandEvent &event)
{
/*
	unsigned int num_sites;
	wxPoint mouse_pos = wxGetMousePosition();

	// Get number of sites
	num_sites = m_test_program->GetHighestSiteNumber();
	m_siteDataSource->SetNumberOfSites(num_sites, false);

//~ RTSSiteDataSource *site_data = new RTSSiteDataSource(this, m_evxa, m_test_program, num_sites, SiteDataSource::CONTROL_USED_FOR_VIEWABLE);
//	LTXCSiteControl *sitez = new LTXCSiteControl(); //(this, wxID_ANY, site_data, wxDefaultPosition, wxBORDER, wxT("LTXCSiteControl")); 
//	sitez->ReplaceDataSource(site_data);
	if (!m_sitesDialog)
		m_sitesDialog = new SitesDialog((LTXCSiteControl*)this, wxID_ANY, wxT("Choose Sites"), m_siteDataSource,  mouse_pos);

	m_sitesDialog->Show();
	//sitez->ShowSitesDialog();
*/
}


/*
 * Event for changing the histogram to a CDF (someday)
 */
void MainFrame::OnHistogramCDF(wxCommandEvent &event)
{
	m_prefs->SetHistCDF(!m_prefs->GetHistCDF());
	UpdateBothPlots();
}


/*
 * Event for changing the plot grid on/off
 */
void MainFrame::OnPlotShowGrid(wxCommandEvent &event)
{
	m_prefs->SetShowGrid(!m_prefs->GetShowGrid());
	UpdateBothPlots();
}


/*
 * Event for toggling whether to plot all sites or only the current site
 */
void MainFrame::OnPlotShowAllSites(wxCommandEvent &event)
{
    TogglePlotAllSites();
}


/*
 * Event for changing the plot background white/transparent
 */
void MainFrame::OnPlotWhiteBackground(wxCommandEvent &event)
{
	m_prefs->SetWhiteBg(!m_prefs->GetWhiteBg());
	UpdateBothPlots();
}


/*
 * Show the mean on the Trend plot
 */
void MainFrame::OnTrendShowMean(wxCommandEvent &event)
{
	m_prefs->SetTrendShowMean(!m_prefs->GetTrendShowMean());
	UpdateBothPlots();
}


/*
 * Event called from real-time thread to update the stats, site selector, and top status bar
 *
 * If the event.GetInt() =  0, the site selector will not get updated
 *                       =  1, the site selector will get updated
 *                       = -1, neither the top status bar nor the site selector will not get updated
 */
void MainFrame::OnUpdateRunData(wxCommandEvent &event)
{
	int	update_flag;

	update_flag = event.GetInt();

	// Update the top status bar
	if (update_flag != -1)
		m_statusText->SetLabel(event.GetString());

	// If it's the first run, or if sites have changed
	// update the site selection spinner
	if (update_flag == 1){
		SetSiteSelector();
	}
	
	// Update the sort
	sortHandler(rts_sort.col, false);

	m_gui_update_done = true;
}


/*
 * Event to update the progress bar (wxGauge) from another thread
 */
void MainFrame::OnUpdateProgressBar(wxCommandEvent &event)
{
	// Update value is passed as an event integer
	m_status_bar->SetProgressText (event.GetString());

	if (event.GetInt() == START_PULSE)
		pulseProgressBar();
	else if(event.GetInt() == STOP_PULSE)
		m_pulse_progress_bar = false;
	else
		m_status_bar->SetProgressValue(event.GetInt());
}


/*
 * Event to update the sensitivity of various gui elements from another thread
 */
void MainFrame::OnUpdateGui(wxCommandEvent &event)
{
	if (event.GetString() == "true")
		enableGuiElements(event.GetInt(), true);
	else
		enableGuiElements(event.GetInt(), false);
}


/*
 * Event send from another thread, when all files have finished loading.
 *
 * Now we update the GUI.
 */
void MainFrame::OnLoadFilesDone(wxCommandEvent &)
{
	// Turn on gui elements
	enableGuiElements(RTS_FILTER_BOX | RTS_LOAD_BTN | RTS_SETTINGS_BTN |
					  RTS_SAVE_BTN | RTS_SITE_BOX | RTS_LOOP_RUN_BOX, true);

	enableGuiElements(RTS_START_BTN, m_evxa->GetProgramLoaded());

	enableGuiElements(RTS_PROGRESS_BAR | RTS_PROGRESS_TEXT, false);

	// Display file info
	wxString file_info =  m_test_program->prog_name  + "    "
						+ m_test_program->part_type  + "    "
						+ m_test_program->start_time + "    "
						+ wxString::Format("%d runs", m_test_program->GetNumRunsMax());
	m_statusText->SetLabel(file_info);

	// Update site selection spinner
	SetSiteSelector();

	// Pass STDF structure to listctrl
	m_statList->SetItemCount(m_test_program->GetNumGlobalTests()); // Tell listctrl how many rows to display
	m_statList->Refresh();

	// Setup user site selector for the plots
	unsigned int num_sites = m_test_program->GetHighestSiteNumber();
	//~ m_siteDataSource->SetNumberOfSites(num_sites, false);

	// Clear any previous listview selection
	signed int row = m_statList->GetFocusedItem();
	m_statList->Select(row, false);

	// Set new selection to the first row in the listview
	m_statList->Select(0, true);
	m_statList->Focus(0);
}


/*
 * EVXA event when the program run is finished
 */
void MainFrame::OnEvxaRunDone(wxCommandEvent &event)
{
//	if (m_passive_mode){
//		wxMilliSleep(100);
//		g_mutex.Lock();
//		m_test_program->ReadPartialFile((string)GetDlogPathRT());
//	 	g_mutex.Unlock();
//	 	wxCommandEvent event;
//	 	OnUpdateRunData(event);
//	 	UpdateBothPlots();
//	}
//	static int count = 1;
//	fprintf(stderr, "run callback: %d\n", count++);
}


void MainFrame::OnEvxaShutdown(wxCommandEvent &event)
{
	fprintf(stderr, "EVXA server stopped!\n");
}


/*
 * EVXA event when the program state changes
 */
void MainFrame::OnEvxaUpdateTesterStatus(wxCommandEvent &event)
{
	int	sts = event.GetInt();

	if (sts == EVX_PROGRAM_UNLOADING){
		enableGuiElements (	RTS_START_BTN | RTS_LOOP_RUN_BOX, false);
		SetStatusLight(RTS_YELLOW_LIGHT);
	}
	if (sts == EVX_PROGRAM_LOADED){
		enableGuiElements (	RTS_START_BTN | RTS_LOOP_RUN_BOX, true);
		SetStatusLight(RTS_GREEN_LIGHT);
	}
}


/*
 * Event triggered by the ppid timer
 * Checks the parent's process.  If it has ended, quit the program.
 */
void MainFrame::OnPpidTimer( wxTimerEvent& event )
{
	pid_t ppid = getppid();

	// Did the parent's process quit?
	if (ppid == 1){
		if (GetTesterRunning())
			cleanupLoopRun();
		wxGetApp().ExitMainLoop();		// Quit
	}
}


/*
 * Event triggered from typing in the filter text box
 * Calls the filterHandler()
 */
void MainFrame::OnFilterTimer( wxTimerEvent& event )
{
	// Call the handler routine to parse the input text and filter the results
//	g_mutex.Lock();
	filterHandler();
//	g_mutex.Unlock();

	m_tests_are_filtered = true;

	// Send selection to plotter for a replot
    UpdateBothPlots();
}


/*
 * Event triggered when user types something in the Filter text box
 */
void MainFrame::OnFilterTextAdded(wxCommandEvent& event)
{
	// If button is depressed, start timer to check for end of user entry
	if (m_filterToggle->GetValue())
		m_filterTimer.Start(300, true);
}


/*
 * Event triggered when user hits [Enter] in the Filter text box
 */
void MainFrame::OnFilterTextEnter(wxCommandEvent& event)
{
	string 		saved_tname = "";
	signed int	 	test_idx, new_test_idx, saved_tnum=0;
	xTest      *test_ptr=NULL;

	// Depress the toggle button
	m_filterToggle->SetValue(true);

	// Call the handler routine to parse the input text and filter the results
	g_mutex.Lock();

	// Hide both bitmaps
	m_leftBitmap->Hide();
	m_rightBitmap->Hide();

	// Get selected row
	test_idx      = m_statList->GetFirstSelected();
	new_test_idx  = test_idx;
	if (test_idx != -1)
		test_ptr = m_test_program->GetTestByRowAndSiteIdx(test_idx, GetAllSiteIndex());

	// Store tnum and tname
	if (test_ptr){
		saved_tname = test_ptr->tname;
		saved_tnum  = test_ptr->tnum;
	}

	// Filter results
	filterHandler();

	// Find new location of selected test
	if (test_ptr){
		new_test_idx = m_test_program->GetRowByTest(saved_tnum, saved_tname);
		m_statList->EnsureVisible(new_test_idx);
	}
	g_mutex.Unlock();

	m_tests_are_filtered = true;

	if (new_test_idx != test_idx){
		m_statList->Select(-1, false);
		m_statList->Select(new_test_idx);
	}
	else
		UpdateBothPlots();
}


/*
 * Event triggered when user presses the "Filter" button
 */
void MainFrame::OnFilterButton(wxCommandEvent& event)
{
	string 		saved_tname = "";
	signed int	 	test_idx, new_test_idx, saved_tnum=0;
	xTest      *test_ptr=NULL;

	// Set the boolean
	m_tests_are_filtered = m_filterToggle->GetValue();

	// Call the handler routine to parse the input text and filter the results
	if (m_tests_are_filtered){
		g_mutex.Lock();

		// Hide both bitmaps
		m_leftBitmap->Hide();
		m_rightBitmap->Hide();

		// Get selected row
		test_idx      = m_statList->GetFirstSelected();
		new_test_idx  = test_idx;
		if (test_idx != -1)
			test_ptr = m_test_program->GetTestByRowAndSiteIdx(test_idx, GetAllSiteIndex());

		// Store tnum and tname
		if (test_ptr){
			saved_tname = test_ptr->tname;
			saved_tnum  = test_ptr->tnum;
		}

		// Filter results
		filterHandler();

		// Find new location of selected test
		if (test_ptr){
			new_test_idx = m_test_program->GetRowByTest(saved_tnum, saved_tname);
			m_statList->EnsureVisible(new_test_idx);
		}
		g_mutex.Unlock();

		if (new_test_idx != test_idx){
			m_statList->Select(-1, false);
			m_statList->Select(new_test_idx);	// Select will fire the update plot event
		}
		else
			UpdateBothPlots();
	}

	// Turn off filter
	else{
		g_mutex.Lock();

		// Get selected row
		test_idx = m_statList->GetFirstSelected();
		if (test_idx != -1)
			test_ptr = m_test_program->GetTestByRowAndSiteIdx(test_idx, GetAllSiteIndex());

		// Store tnum and tname
		if (test_ptr){
			saved_tname = test_ptr->tname;
			saved_tnum  = test_ptr->tnum;
		}

//		m_statList->Select(-1, false);
		m_test_program->UnsetTestFilter();
		m_filterText->SetBackgroundColour(wxT(""));
		m_statList->SetItemCount(m_test_program->GetNumTests());

		// Find new location of selected test
		if (test_ptr){
			new_test_idx = m_test_program->GetRowByTest(saved_tnum, saved_tname);
			m_statList->EnsureVisible(new_test_idx);
		}
		g_mutex.Unlock();
//		test_idx = m_statList->GetFirstSelected();
//		printf("sel: %ld\n", test_idx);
//		m_statList->Select(test_idx);

		// Selection must be done outside of the mutex lock
		// because OnRowClick will re-lock it
		if (new_test_idx != test_idx){
			m_statList->Select(-1, false);
			m_statList->Select(new_test_idx);
		}
		// Send selection to plotter for a replot
////	    UpdateBothPlots();
	}
}


// User changed the site selector
void MainFrame::OnSiteChanged(wxCommandEvent& event)
{
	m_cur_site_index = m_sitesChoice->GetSelection();
	m_statList->Refresh();
    
    // If plotting by individual site, then update the plots
	if (!m_prefs->GetShowAllSites())
        UpdateBothPlots();
}


wxStatusBar* MainFrame::OnCreateStatusBar(int, long, wxWindowID sbid,
		const wxString& name)
{
	m_status_bar = new RtsStatusBar(this, RTS_STATUS_BAR);
	m_status_bar->SetName(name);
	return (wxStatusBar*) m_status_bar;
}


/*
 * Event triggered from status bar timer
 * Clears the status bar of any text
 */
void MainFrame::OnStatusBarTimer( wxTimerEvent& event )
{
	m_status_bar->SetText(wxT(""));
}


/*
 * Send a message to the status bar from another thread
 */
void MainFrame::OnStatusBarMessage(wxCommandEvent &event)
{
	printStatusBarBottom (event.GetString(), SB_MESSAGE, event.GetInt());
}


/*
 * Send a warning to the status bar from another thread
 */
void MainFrame::OnStatusBarWarning(wxCommandEvent &event)
{
	printStatusBarBottom (event.GetString(), SB_WARNING, event.GetInt());
}


/*
 * Send an error to the status bar from another thread
 */
void MainFrame::OnStatusBarError(wxCommandEvent &event)
{
	printStatusBarBottom (event.GetString(), SB_ERROR, event.GetInt());
}


/*
 * Event from another thread to cleanup a real-time run
 */
void MainFrame::OnCleanupLoopRun(wxCommandEvent &event)
{
	cleanupLoopRun();
}


/** OnWorkerThreadTerminated
 @brief the thread done handler
 */
void MainFrame::OnWorkerThreadTerminated(wxCommandEvent &) {
	fprintf(stderr, "MainFrame::OnWorkerThreadTerminated() \n");
}


/** OnClose
 @brief user clicked the 'x' to close the window
 */
void MainFrame::OnClose(wxCloseEvent &event)
{
	unsigned int loop_timeout;

	/*
	 * Make sure the tester isn't looping
	 * If it is, wait up to 60sec for it to finish
	 */
	if (event.CanVeto() && GetTesterRunning()){

		// Stop the loop run
		SetStopLoopRun(true);

		// Notify the user
		printStatusBarBottom(wxT("--- Closing program at the end of the current run ---"), SB_MESSAGE, 0);

		// Start timer to wait for end of current run
		m_closeProgramTimer.Start(500);
	}
	else
		event.Skip();
}


/*
 * Event triggered by the close timer
 * if the user tried to close the app in the middle of a loop run
 * Checks to make sure the loop is finished, if so, quit the program.
 */
void MainFrame::OnCloseTimer( wxTimerEvent& event )
{
	static unsigned int count = 0;

	count++;

	// Wait up to 20 x 500ms = 10s, else just quit
	if (count < 20){
		if (!GetTesterRunning()){
			m_closeProgramTimer.Stop();
			cleanupLoopRun();
			wxGetApp().ExitMainLoop();	// Quit
		}
	}
	else{
		m_closeProgramTimer.Stop();
		cleanupLoopRun();
		wxGetApp().ExitMainLoop();		// Quit
	}
}


void MainFrame::CheckForInstancing()
{
    // validate we are not in an instanced setup
    try {
        std::stringstream errorMessage;

        LTXC::Uipc::RemoteServer remoteServer(m_tester_name.c_str(), "UxiTesterSession");
        LTXC::Uxi::TesterSession testerSession(remoteServer, "TesterSession");
        // Check if the tester is an instance in an MIU session
        if (testerSession.IsInstance())
        {
            // tester is instance error
            errorMessage << "The tester: " << m_tester_name << " is part of an Instanced session. RealTimeStats tool does not support Instancing.";
            errorMessage << "You can use RealTimeStats tool to load the STDF file after the session is complete." << std::endl;
            errorMessage << "Would you like to abort the application?\n\n";
        }
        else
        {
            // If this doesn't throw an exception, tester is the host of an Instanced session
            LTXC::Uipc::RemoteServer remoteServer2(m_tester_name.c_str(), "UxiMIUServer");
            
            // tester is miu host error
            errorMessage << "The tester: " << m_tester_name << " is an Instanced session. RealTimeStats tool does not support Instancing.";
            errorMessage << "You can use RealTimeStats tool to load the STDF file after the session is complete." << std::endl;
            errorMessage << "Would you like to abort the application?\n\n";
        }

        // if we have fatal errors, show user and give the possibility to abort
        if(!errorMessage.str().empty())
        {
            m_instanced = true;
            int res = ::wxMessageBox(errorMessage.str().c_str(), wxT("Fatal errors!"), wxICON_HAND | wxYES_NO);
            if(res == wxYES)
                ::wxLogFatalError(errorMessage.str().c_str());
        }
    }
    catch (std::exception &e)
    {
        // tester not found error
    }
}





// ----------------------------------------------------------------------------
//  RTSSiteDataSource
// ----------------------------------------------------------------------------
RTSSiteDataSource::RTSSiteDataSource (MainFrame *frame, TesterObjectsStruct *evxa, xTestProgram *test_program,
									  int highest_site, SiteDataSource::CONTROL_USE_MODE use_mode)
: SiteDataSource(highest_site, use_mode),
  m_frame(frame),
  m_owner ( (wxEvtHandler*)frame ),
  m_evxa(evxa),
  m_test_program(test_program),
  m_use_mode(use_mode),
  m_siteTimer(this, RTS_ID_SITE_TIMER)
{
	xSite *site_ptr;
	unsigned int site;

	// Allocate site array
	m_site_array.Alloc(highest_site);

	// Disable all sites first
	for (int ii=0; ii<highest_site; ++ii){
		m_site_array[ii] = SiteDataSource::SITE_STATE_0;
	}

	// Enable loaded sites
	int num_sites = m_test_program->GetNumSites() - 1; 				// subtract one because ALL_SITES data is at the end
	for (int ii=0; ii < num_sites; ii++){
		site_ptr = m_test_program->GetSiteRefByNumericOrder(ii);	// Get a pointer to the site
		if (site_ptr){
			site                 = site_ptr->GetSiteNum();			// Get numerical site number
			m_site_array[site-1] = SiteDataSource::SITE_STATE_2;
		}
	}

	// Connect timer
	Connect( RTS_ID_SITE_TIMER, wxEVT_TIMER, wxTimerEventHandler(RTSSiteDataSource::OnSiteTimer), NULL, this );

	// Events to contact the gui thread
	m_updatePlotsEvent.SetEventType(wxEVT_UPDATE_PLOTS);
}


RTSSiteDataSource::~RTSSiteDataSource()
{
	
}


void RTSSiteDataSource::SetNumberOfSites(int num_sites, bool checkAllSame)
{
	xSite *site_ptr;
	unsigned int site;

	if (_num_sites != num_sites)
	{
		_num_sites = num_sites;		// This updates the widget

		// Allocate site array
		m_site_array.Alloc(num_sites);

		// Disable all sites first
		for (int ii=0; ii<num_sites; ++ii){
			m_site_array[ii] = SiteDataSource::SITE_STATE_0;
		}

		// Enable loaded sites
		int sites = m_test_program->GetNumSites() - 1; 					// subtract one because ALL_SITES data is at the end
		for (int ii=0; ii < sites; ii++){
			site_ptr = m_test_program->GetSiteRefByNumericOrder(ii);	// Get a pointer to the site
			if (site_ptr){
				site                 = site_ptr->GetSiteNum();			// Get numerical site number
				m_site_array[site-1] = SiteDataSource::SITE_STATE_2;
			}
		}
	}	
}


/*
 * Event called when the user toggles a site inside the sheet 
 * Pure virtual - must be implemented
 */
void RTSSiteDataSource::SetChecked(int site, bool checkIt, bool checkAllSame)
{
	// Start timer to hold-off plots in case user is toggling
	// many sites at once.
	m_siteTimer.Start(500, true);

	if (checkIt)
		m_site_array[site] = SiteDataSource::SITE_STATE_2;
	else
		m_site_array[site] = SiteDataSource::SITE_STATE_1;

	StateChanged();
}


/*
 * Called internally to populate the site sheet with the correct state
 * for each site.
 * Pure virtual - must be implemented
 */ 
RTSSiteDataSource::SITE_STATE RTSSiteDataSource::GetSiteState(int site)
{
	return((SiteDataSource::SITE_STATE)m_site_array[site]);
}


/*
 * Timer to hold-off updating the plots while the user is 
 * still changing the site selector
 */ 
void RTSSiteDataSource::OnSiteTimer(wxTimerEvent& event)
{
	// Send event to main thread
	//~ m_owner->AddPendingEvent(m_updatePlotsEvent);  // send message
	m_frame->UpdateBothPlots();
}


/*
 * Does the user have the site enabled for viewing?
 */
bool RTSSiteDataSource::SiteIsViewable(int site)
{
	if (m_site_array[site]==SiteDataSource::SITE_STATE_2)
		return(true);
	else
		return(false);
} 



/**  spawn_pdf_doc utility function
 @param doc_pathname full pathname to pdf document
 @return returns 0 for failure, 1 for success
 */
int spawn_pdf_doc(const char *doc_pathname)
{
	struct stat buf;
	if (stat(doc_pathname, &buf)) /* does the file exist */
	{
		return (0); /* failed. file not found */
	}

	/* Check the default enVision install of acrobat reader */
	static const char *AcroReader = "/usr/local/Adobe/Acrobat7.0/bin/acroread";
	if (stat(AcroReader, &buf)) {
		AcroReader = "xpdf"; /* acroread is not installed, fallback to xpdf */
		if (!fork()) {
			if (execlp(AcroReader, AcroReader, doc_pathname, "", (char *)NULL) == -1) {
				printf("%s could not launch the help document\n", AcroReader);
				return (0); //failed, check errno for reason
			}
		}
	} else { /* acroread is installed. display the document */
		if (!fork()) {
			if (execlp(AcroReader, AcroReader, "-openInNewWindow",
					doc_pathname, (char *)NULL) == -1) {
				printf("%s could not launch the help document\n", AcroReader);
				return (0); /* fail, check errno for reason */
			}
		}
	}
	return (1); /* 1= success, 0 = failed */
}
