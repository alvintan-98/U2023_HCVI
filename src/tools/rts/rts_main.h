/////////////////////////////////////////////////////////////////////////////
// Name:        main.h 
// Purpose:     wx version of real time stats
// Author:      Rick Mancuso
// Copyright:   (c) LTXC  2010
/////////////////////////////////////////////////////////////////////////////

#ifndef RTS_MAIN_H  
#define RTS_MAIN_H   

#include <iostream>
#include <fstream>
#include <unistd.h>
#include <sys/types.h>
#include <pwd.h>

#include <wx/wx.h>
#include <wx/spinctrl.h>
#include <wx/log.h>
#include <wx/app.h>
#include <wx/splitter.h>
#include <wx/textctrl.h>
#include <wx/artprov.h>
#include <wx/html/htmprint.h>
#include "wx/image.h"
#include <wx/imaglist.h>
#include "wx/sysopt.h"
#include "wx/html/htmlwin.h"
#include "wx/html/htmlproc.h"
#include "wx/fs_inet.h"
#include "wx/filedlg.h"
#include "wx/stdpaths.h"
#include "wx/utils.h"
#include "wx/artprov.h"
#include "wx/fdrepdlg.h" 
#include "wx/menu.h"
#include <wx/toolbar.h>  
#include <wx/tbarbase.h>  
#include <wx/msgdlg.h>
#include <wx/cmdline.h>
#include <wx/wxprec.h>
#include <wx/tglbtn.h>

#ifndef RTS_SUPPORT_H  
#endif
#ifndef _WX_TXTSTREAM_H_
#include "wx/txtstrm.h"
#endif
#ifndef TEST_PROGRAM_H_
#include <rts_test_program.h>
#endif
#ifndef RTS_STATUS_H
#include <rts_status.h>
#endif
#ifndef RTS_GLOBALS_H
#endif
#ifndef LTX_SITE_CONTROL_HXX
#include  "LtxcSiteControl.h"
#endif

// Forward declarations
class MainFrame;
class rtsApp;
class RTSPrefs;
class RTSPlot;
class TesterObjectsStruct;
class StatisticsListCtrl;
class xTestProgram;
class wxImagePanel;
class SiteDataSource;
class RTSSiteDataSource;

extern rtsApp * MyRTSApp;

/** DECLARE custom events here */
DECLARE_EVENT_TYPE(wxEVT_WORKER_THREAD_TERMINATED, wxID_ANY)
DECLARE_EVENT_TYPE(wxEVT_UPDATE_PLOTS, 	 	 wxID_ANY)
DECLARE_EVENT_TYPE(wxEVT_UPDATE_PLOT_SIZE, 	 wxID_ANY)
DECLARE_EVENT_TYPE(wxEVT_SERVER_SHUTDOWN, 	 wxID_ANY)
DECLARE_EVENT_TYPE(wxEVT_RUN_DONE, 			 wxID_ANY)
DECLARE_EVENT_TYPE(wxEVT_UPDATE_TESTER_STATUS, wxID_ANY)
DECLARE_EVENT_TYPE(wxEVT_UPDATE_RUN_DATA, 	 wxID_ANY)
DECLARE_EVENT_TYPE(wxEVT_UPDATE_GUI, 		 wxID_ANY)
DECLARE_EVENT_TYPE(wxEVT_UPDATE_PROGRESS_BAR,wxID_ANY)
DECLARE_EVENT_TYPE(wxEVT_LOAD_FILES_DONE, 	 wxID_ANY)
DECLARE_EVENT_TYPE(wxEVT_STATUS_BAR_MESSAGE, wxID_ANY)
DECLARE_EVENT_TYPE(wxEVT_STATUS_BAR_WARNING, wxID_ANY)
DECLARE_EVENT_TYPE(wxEVT_STATUS_BAR_ERROR,   wxID_ANY)
DECLARE_EVENT_TYPE(wxEVT_CLEANUP_LOOP_RUN,   wxID_ANY)
/// application control ids
enum
{
    RTS_ID_START = wxID_HIGHEST + 6,
    RTS_ID_STOP,  		///< Stop button
    RTS_LOOP_RUNS, 		///< Loop runs
    RTS_ID_LOAD,  		///< Load button
    RTS_ID_SAVE, 		///< Save button
    RTS_ID_CORRELATE,	///< Correlate button
    RTS_ID_PREFS, 		///< Preferences button
    RTS_ID_HELP, 		///< Help button
    RTS_ID_FILTER, 		///< Filter button
    RTS_FILTER_TEXT, 	///< filter text field
    RTS_SITE_SELECTION, ///< Site selection Choicebox
    RTS_STATUS_BAR, 	///< Status Bar
    RTS_ID_FRAME,  		///< application main frame
    RTS_ID_SBTIMER, 	///< timer for the status bar
    RTS_ID_FILTERTIMER,	///< timer for the filter text box
    RTS_ID_KEYTIMER, 	///< timer for arrow keypresses in the stats listctrl
    RTS_ID_WIN_SZ_TIMER,///< timer for window resizing
    RTS_ID_PPID_TIMER,  ///< timer for periodically checking the parent's process
    RTS_ID_CLOSE_TIMER, ///< timer for closing the program (if the user tries to shutdown while looping)
    RTS_ID_SITE_TIMER,	///< timer for plot site widget
    RTS_ID_DELAY, 		///< preferences delay
    RTS_ID_PRECISION,   ///< preferences precision setting
    RTS_ID_STATS_LIST, 	///< statistical list control
    RTS_ID_VERT_SASH,
    RTS_ID_HORIZ_SASH,
    RTS_ID_BOTTOM_WIN,
    RTS_ID_LEFT_WIN,
    RTS_ID_RIGHT_WIN,
    RTS_ID_PAGE,
    RTS_ID_WHITE_BGND,
    RTS_ID_SHOW_GRID,
    RTS_ID_SHOW_ALL_SITES,
    RTS_ID_TREND_MEAN,
    RTS_ID_TREND_SAVE,
    RTS_ID_HIST_SAVE,
    RTS_ID_HIST_CDF,
    RTS_ID_LAUNCH_GNUPLOT,
    RTS_ID_SET_PLOT_SITES,
    RTS_ID_COL_ALL, RTS_ID_COL_INDEX, RTS_ID_COL_TNUM, RTS_ID_COL_LLIM, RTS_ID_COL_HLIM, RTS_ID_COL_MIN,
    RTS_ID_COL_MEAN, RTS_ID_COL_MAX, RTS_ID_COL_RANGE, RTS_ID_COL_STD, RTS_ID_COL_CP,
    RTS_ID_COL_CPK, RTS_ID_COL_RUNS, RTS_ID_COL_FAILS, RTS_ID_COL_UNITS, RTS_ID_COL_TNAME,
    RTS_ID_COL_DEFAULTS,
    RTS_ID_Last ///< the last ID
};


/*
 * IDs for enabling/disabling GUI sensitivity
 */
enum {
	RTS_START_BTN		= 0x0001,
	RTS_STOP_BTN		= 0x0002,
	RTS_LOAD_BTN		= 0x0004,
	RTS_SAVE_BTN		= 0x0008,
	RTS_SETTINGS_BTN	= 0x0010,
	RTS_LOOP_RUN_BOX	= 0x0020,
	RTS_FILTER_BOX		= 0x0040,
	RTS_SITE_BOX		= 0x0080,
	RTS_LOGO			= 0x0100,
	RTS_PROGRESS_BAR	= 0x0200,
	RTS_PROGRESS_TEXT	= 0x0400,
	RTS_STATISTICS		= 0x0800,
	RTS_PLOTS			= 0x1000
};

extern int spawn_pdf_doc ( const char *doc_pathname ); ///< help utility function



/**
 rtsApp
 @brief The application class, used for startup and shutdown services
*/
class rtsApp : public wxApp
{
private:
    void processFiles(wxCmdLineParser& parser, const wxArrayString &files);

	MainFrame  *m_frame;
	bool	 	m_quiet_mode;				///< Turn off the GUI
	wxString 	m_cmd_line_tester_name;		///< Command-line - tester name
	wxString 	m_cmd_line_file_name;		///< Command-line - stdf file name
	wxString 	m_cmd_line_dir_name;		///< Command-line - stdf directory name
	wxString 	m_cmd_line_csv_output;		///< Command-line - csv output file name
public:
    rtsApp(){m_frame=NULL;}

    const wxString &GetCmdLineTester() const {return m_cmd_line_tester_name;};

    virtual bool OnInit(); ///< app initialization
    virtual int  OnExit (); ///< app exit
    virtual void OnInitCmdLine  (wxCmdLineParser& parser);
    virtual bool OnCmdLineParsed(wxCmdLineParser& parser);
    int FilterEvent(wxEvent& event);
    void CheckForInstancing();
};

// Help descriptions for command-line input
static const wxCmdLineEntryDesc gCmdLineDesc [] =
{
     { wxCMD_LINE_SWITCH, wxT("h"), wxT("help"), wxT("Displays help on the command line parameters"),
          wxCMD_LINE_VAL_NONE, wxCMD_LINE_OPTION_HELP },
     { wxCMD_LINE_OPTION, wxT("tester"), wxT(""), wxT("Tester name"),
    	 wxCMD_LINE_VAL_STRING, wxCMD_LINE_PARAM_OPTIONAL  },
     { wxCMD_LINE_SWITCH, wxT("merge_tests"), wxT(""), wxT("Merge duplicate test numbers"),
          wxCMD_LINE_VAL_NONE, wxCMD_LINE_PARAM_OPTIONAL },
     { wxCMD_LINE_OPTION, wxT("f"), wxT("file"), wxT("Single STDF file to process"),
       	 wxCMD_LINE_VAL_STRING, wxCMD_LINE_PARAM_OPTIONAL  },
     { wxCMD_LINE_OPTION, wxT("d"), wxT("dir"), wxT("Directory of STDF files to process"),
       	 wxCMD_LINE_VAL_STRING, wxCMD_LINE_PARAM_OPTIONAL  },
     { wxCMD_LINE_OPTION, wxT("o"), wxT("file"), wxT("CSV output file"),
       	 wxCMD_LINE_VAL_STRING, wxCMD_LINE_PARAM_OPTIONAL  },
     { wxCMD_LINE_NONE }
};


/**
   The MainFrame class.
   @brief Used to provide most of the visual parts of the program.
 */
class MainFrame: public wxFrame 
{
  DECLARE_CLASS(MainFrame)
  DECLARE_EVENT_TABLE()

private:
  TesterObjectsStruct  *m_evxa;				///< Pointer to evxa class
  RTSPrefs			   *m_prefs;			///< Pointer to rts prefs class
  StatisticsListCtrl   *m_statList;    		///< Statistics list view
  xTestProgram 		   *m_test_program; 	///< Pointer to test data structure
  RTSPlot			   *m_plotter;			///< Pointer to plot class
  wxImagePanel		   *m_left_plot;		///< Image panel in lower left
  wxImagePanel		   *m_right_plot;		///< Image panel in lower right
  RtsStatusBar		   *m_status_bar;		///< Bottom status bar
  RTSSiteDataSource	   *m_siteDataSource;	///< Data container for the plot site control widget
  SitesDialog 		   *m_sitesDialog;		///< Site control dialog for plots
  
  int					m_min_pane_size;	///< Minimum pane size allowable
  int					m_min_plot_size;	///< Minimum pane size to display a plot (= m_min_pane_size + a buffer)
  int					m_last_load_filter; ///< Last filter choice used in the Load File dialog
  int					m_last_save_filter; ///< Last filter choice used in the Save File dialog
  wxTimer               m_sBarTimer; 		///< Timer to clear statusbar
  wxTimer               m_filterTimer;		///< Timer to track character entry in the filter text box
  wxTimer				m_keyPressTimer;	///< Timer to track time between plot requests (to make sure the user isn't holding down an arrow key just to scroll)
  wxTimer				m_windowSizeTimer;	///< Timer to track window resize events (to avoid constant replotting)
  wxTimer				m_checkPpidTimer;	///< Timer to update the statistics with new data from an stdf file
  wxTimer				m_closeProgramTimer;///< Timer to check when loop run is finished, if user tried to close the program while looping
  wxStaticText		   *m_loopLabel;		///< Loop Spin text
  wxStaticText 		   *m_sitesLabel;		///< Site pulldown text
  wxTextValidator   m_numericValidator; ///< Allows only numbers 0-9
  wxTextCtrl        *m_loopText;  		///< Loop Run text control
  wxStaticBitmap	   *m_leftBitmap; 		///< image in lower left area
  wxStaticBitmap	   *m_rightBitmap; 		///< image in lower right area
  wxSize				m_leftWinSize; 		///< left  image size (x,y)
  wxSize				m_rightWinSize;		///< right image size (x,y)
  wxPoint				m_left_win_loc;		///< left  image location (upper left corner)
  wxPoint				m_right_win_loc;	///< right image location (upper left corner)
  wxTextCtrl           *m_filterText;  		///< filter text control
  wxStaticText         *m_statusText;  		///< colored static text
  wxChoice             *m_sitesChoice; 		///< sites choice selection
  wxToolBar			   *m_toolbar;	   		///< top toolbar
  wxButton             *m_filterButton; 	///< filter button
  wxToggleButton	   *m_filterToggle;		///< filter toggle button
  wxImageList          *m_logos_imageList; 	///< place to store all of our logos
  wxImageList          *m_lights_imageList; ///< place to store all of our lights
  wxImageList		   *m_col_imagelist; 	///< place to store our column sort indicators
  wxImage			   	m_trend_image; 		///< image for trend plot
  wxImage			   	m_hist_image; 		///< image for histogram plot
  bool					m_window_done_moving; ///< boolean to check window movement between threads
  bool 					m_trend_visible;	///< Is the trend plot visible?
  bool 					m_hist_visible;		///< Is the histogram visible?
  bool					m_stop_loop_run;	///< Did the user press the stop button?
  bool					m_tester_running;	///< Is the tester currently looping?
  bool					m_gui_update_done;  ///< Is the real-time gui update finished?
  bool					m_tests_are_filtered;///< True if the filter is set to look at a reduced test list
  bool					m_dont_replot;		///< True if the OnRowClick() handler should ignore a replot request
  bool					m_pulse_progress_bar; ///< Stop the progress bar from pulsing
  bool					m_has_prefs_file; 	///< Does the user have a preferences file saved?
  bool					m_passive_mode;		///< Sets the tool to run in passive mode (not documented)
  bool					m_plot_debug;		///< Enables debug printouts in the plot timing
  bool					m_tester_debug;		///< Enables debug printouts in the real-time engine
  bool					m_pdf_debug;		///< Enables debug printouts in the pdf engine
  bool					m_instanced;        ///< Tester running in instancing mode
  wxSize				m_main_window_size; ///< variable to track window sizes betwen threads
  wxString				m_tester_name;		///< name of tester the RTS is connected to, or (offline) for none
  wxString				m_user_id;			///< user's linux login name
  wxString				m_home_dir;			///< user's home directory
  wxString   			m_last_load_dir; 	///< last directory where a file was loaded
  wxString   			m_last_save_dir; 	///< last directory where a file was saved
  wxString   			m_program_dir; 		///< location of program
  wxString				m_program_name;		///< Name of the program executable
  static wxString		s_data_dir;			///< /tmp/rts_<username>-<pid>
  wxString				m_pdf_dir;			///< /tmp/rts_<username>-<pid>/PDF
  wxString				m_dlog_file_path;	///< /tmp/rts_<username>-<pid>/stats.std
  wxString				m_dlog_file_path_rt;///< /tmp/rts_<username>-<pid>/stats.std_open
  wxString				m_icon_dir;			///< Location of application icons & pictures
  unsigned int			m_cur_site_index;	///< Index of the current site in the site chooser (starts with 0)
  unsigned int			m_all_site_index;  	///< Index of all sites in the site chooser (last choice in the list)
  unsigned int			m_load_file_index;	///< Used to change the progress text when loading multiple files

  // Structure to keep track of column sort
  struct _rts_sort{
	  int 		col;
	  bool		sort_up;			// true = sort ascending
  } rts_sort;

  // convenience functions 
  void createGUI(); ///< all the other GUI convenience functions are called from here
  void createToolbar(); ///<  convenience function to create the toolbar
  void createControlSection(wxPanel *page, wxBoxSizer* pageSizer);///< convenience function to create the filter and site control section
  void createContentSection(wxPanel *page, wxBoxSizer* pageSizer); ///< convenience function to create the statistics display section
  void enableGuiElements (signed int elem, bool enable); ///< set sensitivity for various gui pieces
  void setProgramDirectory(); 	///< stores the program directory in m_program_dir
  void setProgramName();		///< stores the program name in m_program_name
  void setUserId(){m_user_id = wxGetUserId();};
  bool filterHandler();
  void savePlot(int plot_type);
  bool sortHandler(int clicked_col, bool update_the_dir);
  void showTrendContextMenu(const wxPoint& pos);
  void showHistogramContextMenu(const wxPoint& pos);
  void showColHeaderContextMenu(const wxPoint& pos);
  void setupSigHandlers();
  static void exitSigHandler(int signum);
  void printStatusBarBottom (const wxString& message, int statusType, int msg_time_ms);
  void pulseProgressBar();
  void resizeLastColumn();
  void CheckForInstancing();


protected:

public:

  MainFrame ();				///< Main window frame constructor that is used to provide most of the visual parts of the program.
  virtual ~MainFrame (); 	///< Main window frame destructor that allows for subsystem disconnection

  wxString WxFindFile ( wxString path,  wxString sub_dir, wxString filename );
  void LaunchExternalPlot ( signed int row_id );

  wxString ParseSiteList(xTestProgram *program);
  bool     ParseTextRange(wxString text_in, std::vector <FilterPair> &pairs, std::vector <std::string> &string_list);

  //-----------     Setters and Getters
  int  GetLoopRunsValue() const;
  void SetLoopRunsValue(wxString value) { if (m_loopText) m_loopText->SetValue(value);} ///< sets the integer value into the loop control

  bool GetStopLoopRun() const {return m_stop_loop_run;};
  void SetStopLoopRun(bool setit) {m_stop_loop_run = setit;};

  bool GetTesterRunning() const {return m_tester_running;};			///< Is the tester loop running?
  void SetTesterRunning(bool setit) {m_tester_running = setit;};

  wxString GetTesterName() const {return m_tester_name;};	///< Convenience function.  Evxa class holds master copy.
  void SetSiteSelector(); ///< sets the available choices in the site choices widget
  int  GetSiteIndex()    const {return m_cur_site_index;};	///< gets the stored site index (0-based) last read from the site selector (very fast)
  int  GetAllSiteIndex() const {return m_all_site_index;};	///< gets the    all site index (0-based) last read from the site selector (very fast)

  void SetStatusLight(int icon_id); ///< sets the light status to one of the global icons
  void SetLogo(int icon_id); ///< sets the logo to one of the global icons

  void GetWindowSizes(wxSize &left_win, wxSize &right_win) const {left_win = m_leftWinSize; right_win = m_rightWinSize;}; ///< gets the sizes of both plot windows
  int  GetSavedHorizSash();									///< Return the horiz sash setting stored in prefs class
  int  GetSavedVertSash();									///< Return the vert  sash setting stored in prefs class
  void CalcWindowSizes(); 									///< Compute the sizes of both plot windows
  void StoreWindowSizes();									///< Store the window sizes in the prefs class

  // Booleans to keep track of which plots are currently displayed
  void SetTrendVisible    (bool setit) {m_trend_visible = setit;};
  void SetHistogramVisible(bool setit) {m_hist_visible  = setit;};

  // Show/hide the plots
  void ShowTrend     (bool setit) {setit ? m_leftBitmap->Show()  : m_leftBitmap->Hide();};
  void ShowHistogram (bool setit) {setit ? m_rightBitmap->Show() : m_rightBitmap->Hide();};

  // Display the plot image
  void SetTrendBitmap 	 (wxBitmap &bm) {m_leftBitmap->SetBitmap(bm);};
  void SetHistogramBitmap(wxBitmap &bm) {m_rightBitmap->SetBitmap(bm);};

  // Get minimum plot size
  int GetMinPlotSize() const {return m_min_plot_size;};

  // Get test filter state
  bool GetTestFilter() const {return m_tests_are_filtered;};

  // Is the main window currently being resized?
  bool GetWindowDoneMoving() const {return m_window_done_moving;}  		///< Is the main window still being resized?
  void SetWindowDoneMoving(bool setit) {m_window_done_moving = setit;};	///< Set window resize variable

  // Plot time debug printouts (internal use)
  bool GetPlotDebug() const {return m_plot_debug;};
  void SetPlotDebug(bool setit) {m_plot_debug = setit;};
  
  // Real time debug printouts (internal use)
  bool GetTesterDebug() const {return m_tester_debug;};
  void SetTesterDebug(bool setit) {m_tester_debug = setit;};

  // Real time debug printouts (internal use)
  bool GetPdfDebug() const {return m_pdf_debug;};
  void SetPdfDebug(bool setit) {m_pdf_debug = setit;};

  wxSize  GetMainWindowSize() const; ///< gets the main window size
  wxPoint GetLeftPlotLoc()  const {return m_left_win_loc;};
  wxPoint GetRightPlotLoc() const {return m_right_win_loc;};

  //------------          Directory locations
  void      SetHomeDir() {m_home_dir = wxGetHomeDir();};
  wxString  GetHomeDir() const {return m_home_dir;};

  void      SetLastLoadDir(const wxString& dir) {m_last_load_dir = dir;};
  wxString  GetLastLoadDir() const {return m_last_load_dir;};

  void      SetLastSaveDir(const wxString& dir) {m_last_save_dir = dir;};
  wxString  GetLastSaveDir() const {return m_last_save_dir;};

  void		SetLastLoadFilter (int filter) {m_last_load_filter = filter;};
  int		GetLastLoadFilter () const {return m_last_load_filter;};

  void		SetLastSaveFilter (int filter) {m_last_save_filter = filter;};
  int		GetLastSaveFilter () const {return m_last_save_filter;};

  wxString  GetProgramDirectory() 	const {return m_program_dir;}		///< path to the program directory
  wxString  GetProgramName()	 	const {return m_program_name;}		///< name of the program executable
  wxString  GetUserId() 			const {return m_user_id;}			///< users linux login name
  wxString  GetDataDirectory() 		const {return s_data_dir;};			///< location of directory in /tmp
  wxString  GetDlogPath() 			const {return m_dlog_file_path;};	///< path to closed stdf file
  wxString  GetDlogPathRT() 		const {return m_dlog_file_path_rt;};///< path to open stdf file
  wxString  GetIconDirectory() 		const {return m_icon_dir;};  		///< path to application icons
  wxString	GetPdfDirectory()		const {return m_pdf_dir;};			///< path to PDF directory in /tmp

  void 		SetLoadFileIndex(int setit) {m_load_file_index = setit;};
  int		GetLoadFileIndex() const {return m_load_file_index;};

  //------------          Display plot
//  wxString GetImage(const wxString &img) const {return(m_program_dir + "icons/" + img);};	///< returns full path to image in the ./icons directory
  void UpdateBothPlots();					///< update both the trend and histogram with new settings or data
  void UpdateLeftPlot(signed int test_idx);		///< update the trend with new settings or data
  void UpdateRightPlot(signed int test_idx);		///< update the histogram with new settings or data
  void TogglePlotAllSites();                ///< user toggled the plot all sites choice

  //------------          Envision Functions Here
  void GetLoadedSites(wxArrayString& sites); ///< looks at what sites are loaded

  //------------          Handshaking back to real-time thread
  void SetGuiUpdateDone(bool setit) {m_gui_update_done = setit;};
  bool GetGuiUpdateDone() const {return m_gui_update_done;};

  void cleanupLoopRun();					///< Real-time run is finished.  Clean-up DLOG and GUI.

  //------------      Event Handlers Here
 // void OnIdle(wxIdleEvent& );  ///< Handle idle events
 // void OnTimer(wxTimerEvent& ); ///< timer events for predictable timed events 

  // toolbar event handlers
  void OnStart(wxCommandEvent &event);  	///< Start button event handler
  void OnStop(wxCommandEvent &event); 		///< Stop button event handler
  void OnLoad(wxCommandEvent &event); 		///< Load button event handler
  void OnSave(wxCommandEvent &event); 		///< Save button event handler
  void OnCorrelate(wxCommandEvent &event);	///< Correlate button event handler
  void OnPrefs(wxCommandEvent &event); 		///< Preferences button event handler
  void OnHelp(wxCommandEvent &event); 		///< Help button event handler

  void OnSaveTrend    (wxCommandEvent &event);  ///< From right-click on trend/histogram plot
  void OnSaveHistogram(wxCommandEvent &event);  ///< From right-click on trend/histogram plot

  // toolbar loop run event handlers
  void OnLoopRunTextEnterPressed(wxCommandEvent &event);

  // Plot sizer event handlers
  void OnHorizSplit(wxCommandEvent &event);
  void OnVertSplit (wxCommandEvent &event);

  // control panel event handlers
  void OnFilterTimer	(wxTimerEvent& event);		///< Timer that starts when the user enters a character
  void OnFilterTextAdded(wxCommandEvent& event); 	///< User added a character inside the filter text box
  void OnFilterTextEnter(wxCommandEvent& event); 	///< User pressed [Enter] inside the filter text box
  void OnFilterButton	(wxCommandEvent& event); 	///< Filter button event handler
  void OnSiteChanged	(wxCommandEvent& event); 	///< Site choice event handler

  // general event handlers
  wxStatusBar* OnCreateStatusBar(int, long, wxWindowID sbid, const wxString &name );

  // thread completion event handler
  void OnWorkerThreadTerminated(wxCommandEvent &); 
  void OnLoadFilesDone		(wxCommandEvent &);

  // main window resized
  void OnWindowResize		(wxSizeEvent & );
  void OnColHeaderClick		(wxListEvent	&event);
  void OnColHeaderRightClick(wxListEvent	&event);
  void OnRowSelect			(wxListEvent	&event);
  void OnRowDeselect		(wxListEvent	&event);
  void OnStatsDownArrow		(wxListEvent	&event);
  void OnKeyPressTimer		(wxTimerEvent	&event);
  void OnWindowResizeTimer	(wxTimerEvent 	&event);
  void OnPlotRealTime		(wxCommandEvent &event);
 // void OnLaunchGnuplot		(wxCommandEvent &event)
  void OnLaunchExternalPlot	(wxCommandEvent &event);
  void OnUpdatePlotSize		(wxCommandEvent &event);
  void OnUpdateRunData		(wxCommandEvent &event); ///< Event to update the stats with new real-time data
  void OnUpdateProgressBar  (wxCommandEvent &event); ///< Event to update the wxGauge (progress bar)
  void OnUpdateGui			(wxCommandEvent &event);

  // Plot zoom and pulldown menus
  void OnLeftPlotM1Up		(wxMouseEvent &event);
  void OnRightPlotM1Up		(wxMouseEvent &event);
  void OnLeftPlotM3Down		(wxMouseEvent &event);
  void OnRightPlotM3Down	(wxMouseEvent &event);

  void OnSetPlotSites		(wxCommandEvent &event);
  void OnHistogramCDF		(wxCommandEvent &event);
  void OnPlotShowGrid		(wxCommandEvent &event);
  void OnPlotShowAllSites	(wxCommandEvent &event);
  void OnPlotWhiteBackground(wxCommandEvent &event);
  void OnTrendShowMean		(wxCommandEvent &event);

  void OnShowColumns(wxCommandEvent &event);

  // evxa events
  void OnEvxaRunDone		(wxCommandEvent &event);
  void OnEvxaShutdown		(wxCommandEvent &event);
  void OnEvxaUpdateTesterStatus(wxCommandEvent &event);

  // Status bar (bottom)
  void OnStatusBarTimer( wxTimerEvent& event );
  void OnStatusBarMessage(wxCommandEvent &event);
  void OnStatusBarWarning(wxCommandEvent &event);
  void OnStatusBarError(wxCommandEvent &event);

  void OnCloseTimer( wxTimerEvent& event );
  void OnPpidTimer( wxTimerEvent& event );
  void OnCleanupLoopRun(wxCommandEvent &event);

  // Close main window (with 'X')
  void OnClose(wxCloseEvent &event);

  void paintEvent(wxPaintEvent &event);	// not used
};


class RTSSiteDataSource : public SiteDataSource, wxFrame
{
private:
	MainFrame 	   *m_frame;				///< Pointer to MainFrame class
	TesterObjectsStruct  *m_evxa;			///< Pointer to evxa class
	xTestProgram   *m_test_program;			///< Pointer to TestProgram class
	wxArrayInt 		m_site_array;			///< Site array for plot display
	wxTimer  		m_siteTimer; 			///< Timer to hold-off updating the plots
	SiteDataSource::CONTROL_USE_MODE  m_use_mode; 
	wxEvtHandler   *m_owner;
	wxCommandEvent 	m_updatePlotsEvent;

public:
	RTSSiteDataSource (MainFrame *frame, TesterObjectsStruct *evxa, xTestProgram *test_program, int highest_site, SiteDataSource::CONTROL_USE_MODE use_mode);
	virtual ~RTSSiteDataSource(); //{};
	virtual void SetNumberOfSites(int num_sites, bool checkAllSame);
	//~ void UpdatePlotSiteSelector(int highest_site);
	void OnSiteTimer(wxTimerEvent& event);
	virtual bool SiteIsViewable(int site);

	//pure virtual functions
	virtual SITE_STATE GetSiteState(int site);
	virtual void SetChecked(int site, bool checkIt, bool checkAllSame);
};


/**
   The wxImagePanel class.
   @brief Used to display the two plots in the main window.
 */
//class wxImagePanel : public wxPanel
//{
//  DECLARE_CLASS(wxImagePanel)
//  DECLARE_EVENT_TABLE()
//
//private:
//  wxImage left_image, right_image;
//  MainFrame *m_frame;
//
//public:
//  wxImagePanel(MainFrame *frame, wxWindow* parent, wxString file, wxBitmapType format);
//
//  void paintNow();
//  void render(wxDC& dc);
//  void OnPaint(wxPaintEvent & evt);
//  void OnSize(wxSizeEvent& event);
//  void OnMouseReleased(wxMouseEvent& event);
//};

#endif //RTS_MAIN_H

