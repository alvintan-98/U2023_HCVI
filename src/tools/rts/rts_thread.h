/////////////////////////////////////////////////////////////////////////////
// Name:        rts_thread.h 
// Purpose:     Threads used in the RTS
// Author:      Rick Mancuso
// Copyright:   (c) LTXC 2010
/////////////////////////////////////////////////////////////////////////////

#ifndef RTS_THREAD_H  
#define RTS_THREAD_H   

#ifndef _WX_WX_H_
#include <wx/wx.h>
#endif
#include <wx/thread.h>
#ifndef RTS_FILEIO_H
#include <rts_fileio.h>
#endif


// Forward declarations
class MainFrame;
class TesterObjectsStruct;
class StatisticsListCtrl;
class xTestProgram;
class RTSPlot;
class RTSPrefs;
class RtsStatusBar;
class RTSSiteDataSource;

void calculateTimeRemaining (signed int run_num, signed int total_runs, double run_time, wxString &text_out);

/**
   LoadFileThread
   @brief a thread to read files 
*/
class LoadFileThread : public wxThread
{
 private :
  MainFrame			   *m_frame;
  wxArrayString 		m_src_files;
  wxEvtHandler 		   *m_owner;
  xTestProgram		   *m_test_program;
  RTSPrefs			   *m_prefs;

 public:
  LoadFileThread ( MainFrame *frame, xTestProgram *program, RTSPrefs *prefs, const wxArrayString &files_in );
  virtual ~LoadFileThread ();
  virtual void *Entry();
  virtual void OnExit();
};


/**
   SaveFileThread
   @brief a thread to write files
*/
class SaveFileThread : public wxThread
{
 private :
  MainFrame			   *m_frame;
  wxString 				m_src_file;
  wxEvtHandler 		   *m_owner;
  xTestProgram		   *m_test_program;
  RTSPrefs			   *m_prefs;
  RTSPlot			   *m_plotter;
  FILE_TYPE				m_file_type;
  bool					m_stdf_exists;

 public:
  SaveFileThread ( MainFrame *frame, xTestProgram *program, RTSPrefs *prefs,
  					RTSPlot *plotter, FILE_TYPE type, const wxString &file_in, bool stdf_exists);
  virtual ~SaveFileThread ();
  virtual void *Entry();
  virtual void OnExit();
};


/**
   UpdatePlotSizeThread
   @brief A thread to check the window size and update the plots
*/
//class UpdatePlotSizeThread : public wxThread
//{
// private :
//  wxSize m_main_win_size;
//  wxWindow *m_main_window;
//  wxString m_dest_file;
//  wxEvtHandler *m_owner;
//  MainFrame *m_frame;
// public:
//  UpdatePlotSizeThread ( MainFrame *frame, wxWindow *window );
//  virtual ~UpdatePlotSizeThread ();
//  virtual void *Entry();
//  virtual void OnExit();
//};


/**
   MonitorEvxaThread
   @brief A thread to constantly monitor the evxa tester connections and notifications
*/
class MonitorEvxaThread : public wxThread
{
 private :
  TesterObjectsStruct *m_evxa;
  wxString m_dest_file;
  wxEvtHandler *m_owner;
 public:
  MonitorEvxaThread ( MainFrame *frame, TesterObjectsStruct *evxa);
  virtual ~MonitorEvxaThread ();
  virtual void *Entry();
  virtual void OnExit();
};


/**
   MonitorStdfThread
   @brief A thread to constantly monitor the evxa tester connections and notifications
*/
class MonitorStdfThread : public wxThread
{
 private :
  MainFrame 		   *m_frame;
  wxString 				m_dest_file;
  wxEvtHandler 		   *m_owner;
  wxMutex			   *m_mutex;
  xTestProgram		   *m_test_program;
  TesterObjectsStruct  *m_evxa;
  RTSPlot			   *m_plotter;
  StatisticsListCtrl   *m_statList;
  RTSPrefs			   *m_prefs;

 public:
  MonitorStdfThread ( MainFrame *frame, xTestProgram *program, TesterObjectsStruct *evxa,
					  RTSPlot *plotter, StatisticsListCtrl *stat_list, RTSPrefs *prefs, wxMutex *mutex);
  virtual ~MonitorStdfThread ();
  virtual void *Entry();
  virtual void OnExit();
};


/**
   LoopTesterThread
   @brief Thread that handles the real-time loop run
*/
class LoopTesterThread : public wxThread
{
 private :
  TesterObjectsStruct  *m_evxa;
  MainFrame 		   *m_frame;
  xTestProgram		   *m_test_program;
  RTSPlot			   *m_plotter;
  StatisticsListCtrl   *m_stat_list;
  RTSPrefs			   *m_prefs;
  RtsStatusBar		   *m_status_bar;
  wxSize				m_main_win_size;
  signed int 					m_loop_runs;
  wxString 				m_dest_file;
  wxEvtHandler 		   *m_owner;
  wxMutex			   *m_mutex;
  RTSSiteDataSource	   *m_siteDataSource;

 public:
  LoopTesterThread ( MainFrame *frame, TesterObjectsStruct *evxa, xTestProgram *program, RTSPlot *plotter,
					  StatisticsListCtrl *stat_list, RTSPrefs *prefs, RtsStatusBar *status_bar, wxMutex *mutex,
					  RTSSiteDataSource *siteDataSource, signed int num_runs );
  virtual ~LoopTesterThread ();
  virtual void *Entry();
  virtual void OnExit();
};



#endif
