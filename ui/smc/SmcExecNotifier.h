#pragma once

/**
 * TODO: Add class description
 * 
 * @author   vsargsya
 */
#include <wx/thread.h>
#include <wx/frame.h>
//#include <glib.h>
#include <gdk/gdk.h>

#ifndef _SMCPLUS_GUI_IDS__H_
#endif

#define EXEC_TASK
//#define DEBUG_UTLRT

// Although  window_notify_data_field was originally defined to overlay onto the XEvent data area,
// it turns out that GdkEventClient's have the same data area. So this works as is
#define GDK_EVENT_CLIENT_DATA(x) ((window_notify_data_field *)&((x)->data))


gboolean dataEventCB(GtkWidget *widget, GdkEventClient *gdk_event, gpointer cb_data);

// Global Task List commands
enum EGtlCmd
{
	// All commands return true if the run-time process
	// actually processes the command. Any RPC error or
	// state error with communications will result in false
	
	GTL_NA					= -1,		// No Action
	GTL_EXECUTE_TASK 		= 0,		// Execute a specific Task
	GTL_INITIALIZE_TASK,				// Initialize the Task
	GTL_UPDATE_TASK,					// Update the Task due to edits
	GTL_EXECUTE_ACTION,					// Execute a custom action
	GTL_SET_USER_ROLE,					// set user role
};

class SmcMainFrame;

//----------------------------------------------------------------------------
// 		SmcExecNotifier
//----------------------------------------------------------------------------

class SmcExecNotifier {
public:
	enum EErrMsgId
	{
		ERR_GTL,
		ERR_RPC,
		ERR_NONE
	};
	enum EExecMsgId
	{
		EMID_SESSION_DONE 			= 1,
		EMID_TASKS_INITIALIZE_DONE	= 2,
		EMID_TASK_UPDATE_DONE		= 3,
		EMID_EXECUTE_ACTION_DONE	= 4,

		EMID_OTHER					= 5,
		//EMID_ERROR = 0x80,
	};

	static SmcExecNotifier& getInstance();

	void CommunicationFaild();

	void ExecuteTask(int index);				// Execute a specific Task

	void InitializeTasks(const wxArrayInt& arrTaskInds);

	bool InitializeTask(int index);			// Initialize the Task

	bool UpdateTasks();

	bool UpdateTask(int index);				// Update the Task due to edits

	void ExecuteAction(int index);			// Execute a custom action

	void SetUserRole(int diagRoles);

	// notification from utlrt
	void CommandDoneNotify();

	void InitializedTasks(wxArrayInt& arrTaskInds){arrTaskInds=m_arrTaskInds;};

	void ResetTasksCharParams();

	void GetTaskExecInterval(struct timeval& interval);

	time_t GetTaskExecStart(){return m_taskStart.tv_sec;};

	EGtlCmd currGltCommand() {return m_command;}

	void resetGltCommand() {m_command=GTL_NA;}

private:

	SmcMainFrame* m_pMainFrame;

	EGtlCmd m_command;

	int m_currTask;

	wxArrayInt m_arrTaskInds;

    struct timeval m_taskStart;

	struct timeval m_taskEnd;

private:
	// Constructor
	SmcExecNotifier();

	// Destructor
	~SmcExecNotifier();

	SmcExecNotifier(const SmcExecNotifier& src);
	SmcExecNotifier& operator=(const SmcExecNotifier& src);
};

