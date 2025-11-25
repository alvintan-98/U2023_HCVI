/////////////////////////////////////////////////////////////////////////////
// Name:        rts_thread.cpp 
// Purpose:     a thread to read files
// Author:      
// Copyright:   (c) LTXC  2010
/////////////////////////////////////////////////////////////////////////////

//#include <iostream>
#include <sstream>
#ifndef RTS_THREAD_H  
#include <rts_thread.h>
#endif
#ifndef RTS_MAIN_H
#include <rts_main.h>
#endif
#ifndef RTS_EVXA_H
#include <rts_evxa.h>
#endif
#ifndef TEST_PROGRAM_H_
#include <test_program.h>
#endif
#ifndef RTS_GLOBALS_H
#endif
#ifndef RTS_PLOT_H
#include <rts_plot.h>
#endif
#ifndef RTS_LIST_H
#include <rts_list.h>
#endif
#ifndef RTS_PREFS_H
#include <rts_prefs.h>
#endif
#ifndef TIMER_H_DEF
#include <rts_timer.h>
#endif
#ifndef RTS_DLOGS_H
#endif

using namespace std;


/*
 * Function to return a string with the time remaining in the stats loop run
 */
void calculateTimeRemaining (signed int run_num, signed int total_runs, double run_time, wxString &text_out)
{
	int				i, count, runs_left, num_runs_to_avg;
	double 			avg_time, time_left;
	int				hrs, mins, secs;
	static int		s_idx = 0;
	static double	s_time_ary[10];	// Can't be smaller than num_runs_to_avg

	num_runs_to_avg = 10;

	// Reset the static index, if needed
	if (run_num == 0 || s_idx >= num_runs_to_avg)
		s_idx = 0;

	s_time_ary[s_idx++] = run_time;

	runs_left = total_runs - run_num - 1;

	// Take the average of the last (10) runs (if available)
	avg_time = 0.0;
	count    = 0;
	if (run_num < num_runs_to_avg){
		for (i=0; i < run_num+1; i++){
			avg_time += s_time_ary[i];
			count++;
		}
		avg_time = avg_time / (count);
	}else{
		for (i=0; i < num_runs_to_avg; i++){
			avg_time += s_time_ary[i];
			count++;
		}
		avg_time = avg_time / count;
	}

	time_left = avg_time * runs_left;

	// Convert raw seconds to hrs:min:sec
	if (time_left > 3600){
		hrs  = (int)  time_left/3600;
		mins = (int)((time_left - (hrs*3600))/60);
		secs = (int) (time_left - (hrs*3600) - (mins*60));
		text_out = wxString::Format("Time:  %02d:%02d:%02d ", hrs, mins, secs);
//		snprintf(textDisplay, 50, "Remaining:  %02d:%02d:%02d", hrs, mins, secs);
	}
	else if (time_left > 60){
		mins = (int)time_left/60;
		secs = (int)(time_left - (mins*60));
		text_out = wxString::Format("Time:  %02d:%02d ", mins, secs);
//		snprintf(textDisplay, 50, "Remaining:  %02d:%02d", mins, secs);
	}
	else if (time_left >=10 & time_left <= 60){
		secs = (int)time_left;
		text_out = wxString::Format("Time:  :%02d ", secs);
//		snprintf(textDisplay, 50, "Remaining:  :%02d", secs);
	}
	else{
		secs = (int)time_left;
		text_out = wxString::Format("Time:  :%d ", secs);
//		snprintf(textDisplay, 50, "Remaining:  :%d", secs);
	}
}


/**
 * Thread to load files
 */ 
LoadFileThread::LoadFileThread ( MainFrame *frame, xTestProgram *program, RTSPrefs *prefs,
								const wxArrayString &files_in )
  :
  wxThread(wxTHREAD_DETACHED),
  m_src_files (files_in),
  m_test_program(program),
  m_prefs(prefs),
  m_frame(frame),
  m_owner ( (wxEvtHandler*)frame )
{
  if ( Create() == wxTHREAD_NO_ERROR )
    SetPriority(WXTHREAD_DEFAULT_PRIORITY); // the default setting
}

LoadFileThread ::~LoadFileThread ()
{
  wxThread::Delete();
}

void *LoadFileThread::Entry()
{
	int			bad_file;
	Timer 		timer;
	size_t 		count = m_src_files.GetCount();
	wxString	error_msg;

	wxCommandEvent send_status_bar_error(wxEVT_STATUS_BAR_ERROR);

	// Loop through file list
	for (size_t n = 0; n < count; n++) {

		// Set the index variable so the progress text
		// inside ReadFullFile() reflects which file is loading
		if (count == 1)
			m_frame->SetLoadFileIndex(0);	// Only one file, don't change progress text
		else
			m_frame->SetLoadFileIndex(n+1);	// More than one file, pass the file index

		// Read stdf file
		m_test_program->SetMergeDupes(m_prefs->GetMergeDuplicates());

		timer.start();
		bad_file = m_test_program->ReadFullFile((string) m_src_files[n]);
		timer.stop();
        if (m_test_program->GetSpeedTestDebug()) printf("File load time: %8f s\n", timer.getElapsedTimeInMilliSec()/1000.);

		// If the read failed, send notification to the status bar
		if (bad_file){
			error_msg = wxT("*** Error opening file: ") + m_src_files[n].AfterLast('/') + wxT(" ***");
			send_status_bar_error.SetString(error_msg);
			send_status_bar_error.SetInt(4000);
			m_owner->AddPendingEvent(send_status_bar_error);
		}

//		cout << "Load time: " << timer.getElapsedTimeInMilliSec() << " ms.\n" << endl;
	}

  return 0;
}

void LoadFileThread::OnExit()
{
  // send out a custom event to let the frame know weve completed the task.
  wxCommandEvent ee(wxEVT_LOAD_FILES_DONE, GetId() );
  m_owner->AddPendingEvent(ee);  // send message
  ee.SetInt(3);
}


/**
 * Thread to save files (CSV, PDF, STDF)
 */
SaveFileThread::SaveFileThread ( MainFrame *frame, xTestProgram *program, RTSPrefs *prefs,
								RTSPlot *plotter, FILE_TYPE type, const wxString &file_in, bool stdf_exists )
  :
  wxThread(wxTHREAD_DETACHED),
  m_src_file (file_in),
  m_file_type(type),
  m_test_program(program),
  m_prefs(prefs),
  m_plotter(plotter),
  m_frame(frame),
  m_owner ( (wxEvtHandler*)frame ),
  m_stdf_exists(stdf_exists)
{
  if ( Create() == wxTHREAD_NO_ERROR )
    SetPriority(WXTHREAD_DEFAULT_PRIORITY); // the default setting
}

SaveFileThread ::~SaveFileThread ()
{
  wxThread::Delete();
}

void *SaveFileThread::Entry()
{
	bool		pdf_sts, csv_sts, stdf_sts;
	RTSFile 	file_writer(m_frame, m_test_program, m_plotter, m_prefs);
	wxString	file_name, file_root;

	wxCommandEvent send_status_bar_error(wxEVT_STATUS_BAR_ERROR);

	// Initialize all save statuses
	pdf_sts = csv_sts = stdf_sts = true;

	switch(m_file_type){
		case FILE_PDF:
			pdf_sts = file_writer.WriteStatsPDF(m_src_file);
			break;
		case FILE_CSV:
			csv_sts = file_writer.WriteStatsCSV(m_src_file.mb_str(wxConvUTF8));
            break;
		case FILE_CSV_CPK_LIMITS:
			csv_sts = file_writer.WriteStatsCSV(m_src_file.mb_str(wxConvUTF8), true, m_prefs->GetTargetCpk());
			break;
		case FILE_STDF:
			stdf_sts = wxCopyFile(m_frame->GetDlogPath(), m_src_file);
			break;
		case FILE_ALL:
			// Remove any redundant file suffix first
			file_name = m_src_file.AfterLast('.');
			file_name.LowerCase();
			if (file_name == "stdf" || file_name == "std" || file_name == "csv" || file_name == "pdf")
				file_root = m_src_file.BeforeLast('.');
			else
				file_root = m_src_file;
			// Save STDF
			if (m_stdf_exists){
				file_name = file_root + wxT(".std");
				stdf_sts = wxCopyFile(m_frame->GetDlogPath(), file_name);
			}
			// Save CSV
			file_name = file_root + wxT(".csv");
			csv_sts = file_writer.WriteStatsCSV(file_name.mb_str(wxConvUTF8));
			// Save PDF
			file_name = file_root + wxT(".pdf");
			pdf_sts = file_writer.WriteStatsPDF(file_name);
			break;
		case FILE_NONE:
			break;
	}
	// Check for file write status
	if (!pdf_sts || !csv_sts || !stdf_sts){
		// Send error to the status bar
		send_status_bar_error.SetString(wxT("*** Couldn't write the file ***"));
		send_status_bar_error.SetInt(4000);
		m_owner->AddPendingEvent(send_status_bar_error);
	}
	else{
		// Clear the status bar
		send_status_bar_error.SetString(wxT(" "));
		send_status_bar_error.SetInt(10);
		m_owner->AddPendingEvent(send_status_bar_error);
	}

	return 0;
}

void SaveFileThread::OnExit()
{
	// Send out a custom events to let the frame know we've completed the task.
	wxCommandEvent update_run_info 	(wxEVT_UPDATE_RUN_DATA);
	wxCommandEvent update_gui		(wxEVT_UPDATE_GUI);

	// Hide progress bar
	update_gui.SetInt(RTS_PROGRESS_BAR | RTS_PROGRESS_TEXT);
	update_gui.SetString("false");
	m_owner->AddPendingEvent(update_gui);  // send message

	// Enable other elements
	update_gui.SetInt(RTS_FILTER_BOX | RTS_LOAD_BTN  | RTS_SETTINGS_BTN |
			  RTS_SAVE_BTN   | RTS_SITE_BOX  | RTS_LOOP_RUN_BOX |
			  RTS_PLOTS      | RTS_START_BTN | RTS_STATISTICS);
	update_gui.SetString("true");
	m_owner->AddPendingEvent(update_gui);  // send message

	// Update statistics
	m_test_program->UnsetTestFilter();			// Unset the test filter (in case it was used)
	update_run_info.SetInt(-1);					// Don't update the top status bar or the site selector
	m_owner->AddPendingEvent(update_run_info);	// Send message (this will re-set the test filter if needed by the gui)
}


/**
 UpdatePlotSizeThread
 @brief Thread that waits for the main window to stop moving
 */

//UpdatePlotSizeThread::UpdatePlotSizeThread ( MainFrame *frame, wxWindow *window )
//  :
//  wxThread(wxTHREAD_DETACHED),
//  m_main_window (window),
//  m_owner ( (wxEvtHandler*)frame ),
//  m_frame (frame)
//{
//  if ( Create() == wxTHREAD_NO_ERROR )
//    SetPriority(WXTHREAD_DEFAULT_PRIORITY); // the default setting
//}
//
//UpdatePlotSizeThread ::~UpdatePlotSizeThread ()
//{
//  wxThread::Delete();
//}
//
//void *UpdatePlotSizeThread::Entry()
//{
//	wxSize 		cur_size;
//	int 		i;
//	long		rowID;
//
//	/* Initialize */
//	cur_size = wxSize(0,0);
//	m_main_win_size = m_main_window->GetSize();
//
//	/* Wait in here until the window stops moving */
//	while (cur_size != m_main_win_size){
//		m_main_win_size = m_main_window->GetSize();
//		usleep(200000);		//wait 200ms
//		cur_size = m_main_window->GetSize();
////		printf("thread width: %d %d\n", myData->mainWindowWidth, width);
//	}
//
//	/* Get ready to track the next window size change */
//	m_frame->SetWindowDoneMoving(true);
//
//	return ((void *)i);
//}
//
//void UpdatePlotSizeThread::OnExit()
//{
//  // send out a custom event to let the frame know weve completed the task.
//	wxCommandEvent ee(wxEVT_UPDATE_PLOT_SIZE, GetId() );
//	m_owner->AddPendingEvent(ee);  // send message
//	ee.SetInt(3);
//}


/**
 MonitorEvxaThread
 @brief Thread that starts EVXA listening for events
 */

MonitorEvxaThread::MonitorEvxaThread ( MainFrame *frame, TesterObjectsStruct *evxa)
  :
  wxThread(wxTHREAD_DETACHED),
  m_evxa(evxa),
  m_owner ( (wxEvtHandler*)frame )
{
  if ( Create() == wxTHREAD_NO_ERROR )
    SetPriority(WXTHREAD_DEFAULT_PRIORITY); // the default setting
}

MonitorEvxaThread ::~MonitorEvxaThread ()
{
	wxThread::Delete();
}

void *MonitorEvxaThread::Entry()
{
	int 		i;

	i = 4;

	/*
	 * Start evxa server to create tester connections
	 * and listen for events
	 */
	m_evxa->MainServerLoop();

	return reinterpret_cast<void *>(i);

}

void MonitorEvxaThread::OnExit()
{
  // send out a custom event to let the frame know weve completed the task.
	wxCommandEvent ee(wxEVT_SERVER_SHUTDOWN, GetId() );
	m_owner->AddPendingEvent(ee);  // send message
	ee.SetInt(3);
}


/**
 MonitorStdfThread
 @brief Thread that watches an stdf file for updates
 */

MonitorStdfThread::MonitorStdfThread ( MainFrame *frame, xTestProgram *program, TesterObjectsStruct *evxa,
									RTSPlot *plotter, StatisticsListCtrl *stat_list, RTSPrefs *prefs,
									wxMutex *mutex )
  :
  wxThread(wxTHREAD_DETACHED),
  m_frame (frame),
  m_mutex (mutex),
  m_plotter (plotter),
  m_statList (stat_list),
  m_prefs (prefs),
  m_test_program (program),
  m_evxa (evxa),
  m_owner ( (wxEvtHandler*)frame )
{
  if ( Create() == wxTHREAD_NO_ERROR )
    SetPriority(WXTHREAD_DEFAULT_PRIORITY); // the default setting
}

MonitorStdfThread ::~MonitorStdfThread ()
{
	wxThread::Delete();
}

void *MonitorStdfThread::Entry()
{
	int					i;
	signed int 			cur_size;
	static signed int 	prev_size = 0;		// STDF file size from previous run
	static vector <int> prev_site_list;
	vector <int> 		site_list;
	wxString	 		file_info;
	signed int				run_num = 0, test_idx;

	// Define events used to communicate with the gui thread
	wxCommandEvent update_run_info 		(wxEVT_UPDATE_RUN_DATA);
	wxCommandEvent update_plots    		(wxEVT_UPDATE_PLOTS);

	// Clear previous site list
	prev_site_list.clear();

	while(!m_frame->GetStopLoopRun()){
		m_mutex->Lock();
		cur_size = m_test_program->ReadPartialFile((string)m_frame->GetDlogPathRT());
		m_mutex->Unlock();
		if (cur_size != prev_size && cur_size != -1){
			prev_size = cur_size;

			// Get active sites
			m_evxa->GetActiveSites(site_list);

			// Compare site list to previous run, pass site update flag through PendingEvent
			if (site_list == prev_site_list)
				update_run_info.SetInt(0);
			else
				update_run_info.SetInt(1);

			prev_site_list = site_list;

			// Display file info
			file_info = m_test_program->prog_name  + "    " +
						m_test_program->part_type  + "    " +
						m_test_program->start_time + "    ";
			file_info = file_info + wxString::Format(wxT("(Run: %d)"), m_test_program->GetNumRunsMax());

			update_run_info.SetString(file_info);
			m_frame->SetGuiUpdateDone(false);
			m_owner->AddPendingEvent(update_run_info);

			// Wait for the GUI update to finish
			while(!m_frame->GetGuiUpdateDone()){
				wxMilliSleep(10);
			}

			// If valid row is found, then plot the data
			test_idx = m_statList->GetFirstSelected();
			if (test_idx != -1){
				wxSize left_win, right_win;
				int    min_plot_size;

				m_plotter->CreateTrendData    (test_idx);
				m_plotter->CreateHistogramData(test_idx);

				/*
				 * Create TREND/HISTOGRAM PNGs
				 * Important:  	Absorb the time hit inside this thread, rather than the main thread
				 * 				so the gui remains responsive
				 */
				m_mutex->Lock();
				m_frame->GetWindowSizes(left_win, right_win);
				min_plot_size = m_frame->GetMinPlotSize();
				if ((left_win.x > (min_plot_size)) && (left_win.y > (min_plot_size)))
						m_plotter->CreateTrendPict (test_idx, m_plotter->GetTrendPlot(), RTS_PLOT_PNG,
												m_prefs->GetTrendZoom(), m_prefs->GetShowGrid(),
												m_prefs->GetTrendShowMean(), m_prefs->GetWhiteBg(), false);
				if ((right_win.x > (min_plot_size)) && (right_win.y > (min_plot_size)))
					m_plotter->CreateHistogramPict (test_idx, m_plotter->GetHistogramPlot(), RTS_PLOT_PNG,
													m_prefs->GetHistZoom(), m_prefs->GetShowGrid(),
													m_prefs->GetHistShowMean(), m_prefs->GetWhiteBg(), false);
				m_mutex->Unlock();

				// Send event to main thread
				m_owner->AddPendingEvent(update_plots);  // send message
			}
		}
		wxThread::Sleep(300);	// Wait before reading file again
	}
	m_frame->SetStopLoopRun(false);
	return reinterpret_cast<void *>(i);
}

void MonitorStdfThread::OnExit()
{
	// Cleanup tester loop run
	wxCommandEvent ee(wxEVT_CLEANUP_LOOP_RUN);
	m_owner->AddPendingEvent(ee);
}


/**
 LoopTesterThread
 @brief Thread that handles the real-time loop run
 */
LoopTesterThread::LoopTesterThread ( MainFrame *frame, TesterObjectsStruct *evxa, xTestProgram *program,
									RTSPlot *plotter, StatisticsListCtrl *stat_list, RTSPrefs *prefs,
									RtsStatusBar *status_bar, wxMutex *mutex, RTSSiteDataSource *siteDataSource, signed int num_runs )
  :
  wxThread(wxTHREAD_DETACHED),
  m_evxa(evxa),
  m_test_program(program),
  m_loop_runs (num_runs),
  m_owner ( (wxEvtHandler*)frame ),
  m_frame (frame),
  m_plotter (plotter),
  m_stat_list (stat_list),
  m_prefs (prefs),
  m_status_bar(status_bar),
  m_mutex (mutex),
  m_siteDataSource(siteDataSource)
{
  if ( Create() == wxTHREAD_NO_ERROR )
    SetPriority(WXTHREAD_DEFAULT_PRIORITY); // the default setting
}

LoopTesterThread ::~LoopTesterThread ()
{
	wxThread::Delete();
}

void *LoopTesterThread::Entry()
{
	static vector <int> prev_site_list;
	vector <int> 		site_list;
	Timer 				run_timer, calc_timer, temp_timer;
	double				run_time, calc_time;
	signed int 				extra_wait;
	wxSize 				cur_size;
	wxString	 		file_info, progress_text;
	int 				i, status;
	signed int				run_num, max_runs, rowID, loop_timeout, test_idx;
	bool				local_stop_flag = false;
	bool 				first_run = true;

	// Define events used to communicate with the gui thread
	wxCommandEvent update_run_info 		(wxEVT_UPDATE_RUN_DATA);
	wxCommandEvent update_plots    		(wxEVT_UPDATE_PLOTS);
	wxCommandEvent update_progress 		(wxEVT_UPDATE_PROGRESS_BAR);
	wxCommandEvent send_status_bar_error(wxEVT_STATUS_BAR_ERROR);
	wxCommandEvent cleanup_loop_run		(wxEVT_CLEANUP_LOOP_RUN);

	// Clear previous site list
	prev_site_list.clear();

	// Output Summary to clear out any existing DLOG
	status = m_evxa->OutputSummary();

	// Wait until summary has finished
	loop_timeout = 0;
	while(!m_evxa->GetSummaryDone() && (loop_timeout<5000)){
		wxMilliSleep(1);
		loop_timeout++;
	}
	
	// Delete previous stdf (if necessary)
//	if (wxFileExists())

//	counter = 1;
//
//	/* Set running variable so we can handle the case when a user closes the app during a run */
//	myData->testerRunning    = TRUE;
//	myData->plotFromCallback = TRUE;
//
	// Enable dlog (wait time needed to avoid outrunning the tester)
	wxMilliSleep(10);

	// Delete any existing DLOG entry in location Dlog9
	status = m_evxa->DeleteDlogClient();
	if (status == 0){
		// Send error to the status bar
		send_status_bar_error.SetString(wxT("*** Couldn't delete dlog entry in Dlog9 ***"));
		send_status_bar_error.SetInt(4000);
		m_owner->AddPendingEvent(send_status_bar_error);

		printf("\n\n*** Realtime Statistics Error ***\n");
		printf("Could not delete existing dlog entry in location 9\n");
		printf("Please check OpTool->Setup->Datalog and remove entry from Dlog9 if necessary\n");

		return reinterpret_cast<void *>(i);
	}
	wxMilliSleep(10);

	// Add a stats DLOG entry in location Dlog9
	status = m_evxa->AddDlogClient(m_frame->GetDlogPath());
	if (status == 0){
		// Send error to the status bar
		send_status_bar_error.SetString(wxT("*** Couldn't add dlog entry in Dlog9 ***"));
		send_status_bar_error.SetInt(4000);
		m_owner->AddPendingEvent(send_status_bar_error);

		printf("\n\n*** Realtime Statistics Error ***\n");
		printf("Could not add dlog entry in location 9\n");
		printf("Please check OpTool->Setup->Datalog and remove entry from Dlog9 if necessary\n");

		return reinterpret_cast<void *>(i);
	}
	if (m_frame->GetTesterDebug()) printf("\nAdded dlog client\n");
	wxMilliSleep(10);

	// Remove old STDF file, if it exists
	wxString sys_cmd = "/bin/rm -rf " + m_frame->GetDlogPath();
//	wxString sys_cmd = "/bin/rm -rf " + m_frame->GetDlogPathRT();
	system (sys_cmd.c_str());

//	/* Calculate the total number of "end tests" to look for in the stdf records */
//	totalRuns = myData->numSites * myData->numLoops;

	// Check to see if the user wants to loop forever
	if (m_loop_runs == 0)
		max_runs = 1000000;
	else
		max_runs = m_loop_runs;

	// Set progress bar (wxGauge) max value
	m_status_bar->SetProgressRange(max_runs);

	// Loop run is starting
	m_frame->SetTesterRunning(true);	// Used in case the user closes the program during the loop run

/*
 * START TESTER LOOP RUN
 */
	for (run_num=0; run_num < max_runs; run_num++){
		if (m_frame->GetTesterDebug()) printf("\nRun num: %d\n", run_num);

		// Start timer to keep track of run time
		run_timer.start();

		// Call evxa to start tester
		status = m_evxa->StartTester();

		if (m_frame->GetTesterDebug()) printf("Sent start command: (%d/%d)\n", run_num+1, max_runs);

		// Double-check if run was executed
		if (status != 0){
			// Send error to the status bar
			send_status_bar_error.SetString(wxT("*** Couldn't start the tester ***"));
			send_status_bar_error.SetInt(4000);
			m_owner->AddPendingEvent(send_status_bar_error);
			break;
		}

		// Check for Tester Ready and Run Done flags
		if (m_frame->GetTesterDebug()) printf("Waiting for tester ready\n");
		while(!m_evxa->GetProgramReady()){
			wxMilliSleep(10);
		}
		if (m_frame->GetTesterDebug()) printf("Got tester ready\n");

		// Start timer to keep track of calc time
		calc_timer.start();

		// Sleep 10ms to allow program to write STDF file
		wxMilliSleep(10);

		// 0pen the STDF file and read from it real-time
		m_mutex->Lock();
		if (m_frame->GetTesterDebug()) printf("Reading file\n");
		status = m_test_program->ReadPartialFile((string)m_frame->GetDlogPathRT());
	 	if (m_frame->GetTesterDebug()) printf("finished reading file\n");
	 	m_mutex->Unlock();

		// If it failed to open, keep trying for 2 seconds
		if (status == FILE_READ_ERROR){
			loop_timeout = 0;
			while((status == FILE_READ_ERROR) && (loop_timeout<200)){
				wxMilliSleep(10);
				loop_timeout++;
				m_mutex->Lock();
				status = m_test_program->ReadPartialFile((string)m_frame->GetDlogPath());
			 	m_mutex->Unlock();
			}
			if (loop_timeout >= 200){
				// Send error to the status bar
				send_status_bar_error.SetString(wxT("*** Error opening STDF file ***"));
				send_status_bar_error.SetInt(4000);
				m_owner->AddPendingEvent(send_status_bar_error);
				wxSleep(3);
				break;
			}
		}
		// Exit if there were any problems
		if (status < STS_OK){
			// Send error to the status bar
			send_status_bar_error.SetString(wxT("*** Error opening STDF file ***"));
			send_status_bar_error.SetInt(4000);
			m_owner->AddPendingEvent(send_status_bar_error);
			wxSleep(3);
			break;
		}

		// Get active sites
		m_evxa->GetActiveSites(site_list);
	 	if (m_frame->GetTesterDebug()) printf("Got active site list: %d - %d\n", site_list.front(), site_list.back());

		// Compare site list to previous run, pass site update flag through PendingEvent
		if (site_list == prev_site_list)
			update_run_info.SetInt(0);
		else{
			update_run_info.SetInt(1);
			// Update site control widget for plots
			if (m_siteDataSource) 
				m_siteDataSource->SetNumberOfSites(m_test_program->GetHighestSiteNumber(), false);
		}

		prev_site_list = site_list;

//		/*
//		 * If FIRST run, LAST run, or if the user pressed STOP:
//		 * Keep re-reading stdf file until we get all the data
//		 */
//		if (((i == 0) && (myData->numEndOfTests == 0)) ||
//			(i == myData->numLoops-1) && (totalRuns != myData->numEndOfTests) ||
//			(myData->stopLoopRun == TRUE)){
//
//			targetRuns = i+1;

			// User pressed STOP
			if (m_frame->GetStopLoopRun()){
				m_frame->SetStopLoopRun(false);
				local_stop_flag       = true;

////				targetRuns          = i+1;
//
//				if (targetRuns*myData->numSites != myData->numEndOfTests)
//					reReadStdf = TRUE;
//				else
//					reReadStdf = FALSE;
			}
//			/* FIRST run or LAST run */
//			else{
////				targetRuns = myData->numLoops;
//				reReadStdf = TRUE;
//			}
//
//			if (reReadStdf){
//				printStatusBarBottom ("Waiting for tester dlog file ...",	SB_MESSAGE, FALSE, myData);
//
//				readAllData = reread_stdf_file (stdfFile, targetRuns, 10.0, myData);
//
//				if (readAllData == FALSE){
//					printStatusBarBottom ("*** Couldn't get all the stdf data ***", SB_ERROR, FALSE, myData);
//					backup_stdf_file(myData);
//				}
//			}
//		}
//
//		/* Get active site list from STDF record */
//		myData->numSites = get_active_sites (myData->statsData, myData->numTestsPerSite, myData->siteList);
//		if (m_frame->GetTesterDebug()) printf("Number of sites: %d\n", myData->numSites);
//
//		if (myData->numSites == 0){
//			printStatusBarBottom ("*** STDF file was blank ***", SB_ERROR, FALSE, myData);
////			backup_stdf_file(myData);
////			destroy_all_data(myData->statsData, myData);
//			break;
//		}

		// Display file info
		file_info = m_test_program->prog_name  + "    " +
					m_test_program->part_type  + "    " +
					m_test_program->start_time + "    ";
		file_info = file_info + wxString::Format(wxT("(%d/%d) runs"), (run_num+1), max_runs);

		if (m_frame->GetTesterDebug()) printf("Updating status bar and table\n");
		update_run_info.SetString(file_info);
		if (m_frame->GetTesterDebug()) printf("adding pending event\n");
		m_frame->SetGuiUpdateDone(false);
		if (m_frame->GetTesterDebug()) printf("set gui update false\n");
		m_owner->AddPendingEvent(update_run_info);
		if (m_frame->GetTesterDebug()) printf("added pending event (update run info)\n");

		// Wait for the GUI update to finish
		while(!m_frame->GetGuiUpdateDone()){
			wxMilliSleep(10);
		}
		if (m_frame->GetTesterDebug()) printf("finished gui update\n");

		// If valid row is found, then plot the data
		test_idx = m_stat_list->GetFirstSelected();
		if (test_idx != -1){
		 	wxSize left_win, right_win;
		 	int    min_plot_size;

			if (m_frame->GetTesterDebug()) printf("Creating trend/histogram data\n");
			m_plotter->CreateTrendData    (test_idx);
			m_plotter->CreateHistogramData(test_idx);

			/*
			 * Create TREND/HISTOGRAM PNGs
			 * Important:  	Absorb the time hit inside this thread, rather than the main thread
			 * 				so the gui remains responsive
			 */
			if (m_frame->GetTesterDebug()) printf("Creating trend/histogram PNGs\n");

		 	m_mutex->Lock();
		 	m_frame->GetWindowSizes(left_win, right_win);
		 	min_plot_size = m_frame->GetMinPlotSize();
			if ((left_win.x > (min_plot_size)) && (left_win.y > (min_plot_size)))
					m_plotter->CreateTrendPict (test_idx, m_plotter->GetTrendPlot(), RTS_PLOT_PNG,
											m_prefs->GetTrendZoom(), m_prefs->GetShowGrid(),
											m_prefs->GetTrendShowMean(), m_prefs->GetWhiteBg(), false);
			if ((right_win.x > (min_plot_size)) && (right_win.y > (min_plot_size)))
				m_plotter->CreateHistogramPict (test_idx, m_plotter->GetHistogramPlot(), RTS_PLOT_PNG,
												m_prefs->GetHistZoom(), m_prefs->GetShowGrid(),
												m_prefs->GetHistShowMean(), m_prefs->GetWhiteBg(), false);
		 	m_mutex->Unlock();

		 	// Send event to main thread
			m_owner->AddPendingEvent(update_plots);  // send message
		}

//		/* Set up maxTests variable for next run */
//		if (m_frame->GetTesterDebug()) printf("Prev max tests: %lu\n", myData->prevMaxTests);
//		if (m_frame->GetTesterDebug()) printf("Cur  max tests: %lu\n", myData->maxTests);
//		myData->prevMaxTests = myData->maxTests;

		/*
		 *  Wait time per user setting
		 *  Account for already elapsed time since end of run
		 */
		calc_timer.stop();
		calc_time = calc_timer.getElapsedTimeInMilliSec();

		extra_wait = (signed int) (m_prefs->GetDelay() - calc_time);
		if (extra_wait > 0.0)
			wxMilliSleep(extra_wait);

		// Get single run time
		run_timer.stop();
		run_time = run_timer.getElapsedTimeInMilliSec();

		// Calculate time remaining
		calculateTimeRemaining (run_num, max_runs, run_time/1000, progress_text);

		// Update progress bar
		update_progress.SetInt(run_num+1);
		update_progress.SetString(progress_text);
		m_owner->AddPendingEvent(update_progress);  // send event to main thread

		// Check if the user pressed the STOP button
		if (local_stop_flag)
			break;
	}  // END TESTER LOOP RUN

	// Loop run is finished
	m_frame->SetTesterRunning(false);

	// If user pressed STOP, increment run count by one (because we're zero-based)
	if (run_num != max_runs)
		run_num++;
		
	// Display final file info
	file_info = m_test_program->prog_name  + "    " +
				m_test_program->part_type  + "    " +
				m_test_program->start_time + "    ";
	file_info = file_info + wxString::Format(wxT("%d runs"), run_num); //(m_test_program->GetNumRunsMax()));

	update_run_info.SetString(file_info);
	m_owner->AddPendingEvent(update_run_info);

	return reinterpret_cast<void *>(i);
}

void LoopTesterThread::OnExit()
{
	// Cleanup tester loop run
 	if (m_frame->GetTesterDebug()) printf("Exiting tester loop thread\n");
	wxCommandEvent ee(wxEVT_CLEANUP_LOOP_RUN);
	m_owner->AddPendingEvent(ee);
}
