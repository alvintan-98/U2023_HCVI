#pragma once

/**
 * TODO: Add class description
 * 
 * @author   vsargsya
 */

#include <wx/dynarray.h>
#include <wx/string.h>

#include <expr.hxx>
#include "map"
#include "PinVars.h"
#include "UDSDiagSupportConstants.h"
#include "SmcTesterConfig.h"
#include "SmcGuiIDs.h"

//#define DEBUG_EVENT_NOTIFICATION

// Task status for GUI at the end of task
enum ETaskStatus {
	SMC_TASK_EXEC_DONE,
	SMC_TASK_EXEC_BREAK,
	SMC_TASK_EXEC_CONT,
	SMC_TASK_EXEC_PASS, 
	SMC_TASK_EXEC_FAIL,
	SMC_TASK_EXEC_ABORTED,
	SMC_TASK_EXEC_NA, 
};


// Per slot task result
enum ESlotResult
{
	SMC_SLOT_PASS, 
	SMC_SLOT_FAIL,
	SMC_SLOT_ABORTED,
	SMC_SLOT_NA, 
};

// Per pin task result
enum ESmcPinStatus
{
	SMC_PIN_PASS, 
	SMC_PIN_FAIL,
};


enum ESmcTaskSeqState
{
	SMC_TASK_SEQ_RESUMED,
	SMC_TASK_LOADED,
	SMC_TASK_SEQ_PAUSED,
	SMC_SESSION_ENDED,
	SMC_TASK_SEQ_STOPPED,
	SMC_TASK_SEQ_ABORTED
};


struct SmcSlotResult
{
	unsigned int uiSlotNum;
	ESlotResult eSlotResult;
};

struct SmcPinStatus
{
	wxString strPinName;
	ESmcPinStatus ePinStatus;
};


class SmcMainFrame;

WX_DECLARE_OBJARRAY(SmcSlotResult, ArrayOfSlotStatus);
WX_DECLARE_OBJARRAY(SmcPinStatus, ArrayOfPinStatus);

class SmcTaskSequencer {
public:
	static SmcTaskSequencer& getInstance();

	// called by MainFrame
	// Prepare task sequencer for execution
	ESmcTaskSeqState startSession(const wxArrayInt& arrTaskInds, unsigned int uiLoops = 0);

	// called by MainFrame when task is loaded.
	void runTask();

	// Called by Notification Manager when task execution done notification is received from utlrt. 
	void endTask();

	// Called by MainFrame when it finishes task status updade proccess, providing 
	// Smc User Action if any(stop, pause, resume) or default (next task)
	// Prepare task sequencer for next task execution if it not stoped by any resion
	ESmcTaskSeqState sequencing(ESmcGuiCmd& guiCmd);

	// Current task Task List index
	int getExecTaskInd(){return (*m_arrLbTaskInds)[m_iCurrTask];};

	// Task sequencer status on task start
	void getStatus(unsigned int& uiCurrLoop, wxString& strLoadboatd, wxString& strCages, unsigned int& uiLbTasks, int& iCurrLbTask, int& iTaskInd);

	// Task sequencer status on task execution done
	void getExecStatus(unsigned int& uiCurrLoop, wxString& strLoadboatd, wxString& strCages, unsigned int& uiLbTasks, int& iCurrLbTask, int& iTaskInd);

	unsigned int getCurrLoop() const { return m_uiExecLoop;};

	enum EExecTaskPhase 
	{
		EXEC_TASK_NONE,
		EXEC_TASK_START,
		EXEC_TASK_RUN,
		EXEC_TASK_END,
		EXEC_SESSION_END,
		EXEC_JOB_LOAD,
		EXEC_JOB_UNLOAD,
		EXEC_PRINT_TO_DATAVIEWER,
		EXEC_CLOSE_STDF_FILES,
	};

	enum ESmcEventFlags 
	{
		SMC_NO_EVENT         	= 0,

		//OnEndTask - at the end of task
		SMC_END_TASK            = 0x001,

		//OnEndTask - at the end of last task of top-level task group
		SMC_END_TASK_GROUP      = 0x002,

		//OnEndLastTask - at the end of the last task in the sequence
		SMC_END_LAST_TASK       = 0x004,

		//OnEndLoop - at the end of a loop
		SMC_END_LOOP            = 0x008,

		//OnEndLastLoop - at the end of the last  loop
		SMC_END_LAST_LOOP       = 0x010,

		//OnJobUnload - at the beginning of program unload
		SMC_JOB_UNLOAD    		= 0x020,

		//OnJobLoad -  at the beginning of program load
		SMC_JOB_LOAD    		= 0x040,

		//OnStartFirstLoop - at the start of the first  loop
		SMC_START_FIRST_LOOP    = 0x080,

		//OnStartLoop - at the start of a loop
		SMC_START_LOOP          = 0x100,

		//OnStartFirstTask - at the start of the first task in the sequence
		SMC_START_FIRST_TASK    = 0x200,

		//OnStartTaskGroup - at the start of first task of top-level task group
		SMC_START_TASK_GROUP    = 0x400,

		//OnStartTask - at the start of each task
		SMC_START_TASK          = 0x800,

		SMC_EVENT_FLAGS    		= 12,
	};


	// SmcEventsNotifier task parameter index in m_eventParams
	enum ESmcEventParams 
	{
		PARAM_END_TASK			= 0,

		PARAM_END_TASK_GROUP    = 1,

		PARAM_END_LAST_TASK     = 2,

		PARAM_END_LOOP          = 3,

		PARAM_END_LAST_LOOP     = 4,

		PARAM_JOB_UNLOAD    	= 5,

		PARAM_JOB_LOAD    		= 6,

		PARAM_START_FIRST_LOOP  = 7,

		PARAM_START_LOOP        = 8,

		PARAM_START_FIRST_TASK  = 9,

		PARAM_START_TASK_GROUP  = 10,

		PARAM_START_TASK        = 11,

		// to send close STDF files event
		PARAM_CLOSE_STDF_FILES 		= 12,

		// to send event name to close Stdf Files on
		PARAM_CLOSE_STDF_FILES_ON 	= 13,

		// to send if Timed Stdf File Name
		PARAM_TIMED_STDF_FILE_NAME 	= 14,

		// to send task group name
		PARAM_TASK_GROUP_NAME  	= 15,

		// to send build name
		PARAM_BUILD_NAME  		= 16,

		// to send text
		PARAM_PRINT_TXT  		= 17,

		// to send string
		PARAM_STRING1  			= 18,

		// to send the UDSTask index as a quoted number, e.g. "23".
		// Needed in the EventNotifier for the StartTask() event
		PARAM_UDSTASK_INDEX     = 19,


		PARAM_SLOTS_SELECTED_PINS = 20,

//--------------------------------------

		SMC_EVENT_PARAMS // Compiler will set the value
	};

	void setEventFlags(ESmcEventFlags eventFlags) {m_eventFlags = eventFlags;}

	void setEventTaskParam();

	void setStartTaskGroupName();

	void setStartTaskIndex();

	void setStartLoopBuildName();

	void setNotAllSelPinsSlot();

	void setStringParam(ESmcEventParams paramIndx, const char* txt);

	const char* getStringParam(ESmcEventParams paramIndx);

	void setBoolParam(ESmcEventParams paramIndx, bool val);

	bool getBoolParam(ESmcEventParams paramIndx);

    void ExecEvenvTask(EExecTaskPhase eExecTaskPhase);

	bool CheckEventParams(); 

	int EventsNotiferTaskInd(){return m_iSmcEventsNotifer;};

	int abortedTask(){return m_iAbortedTask >=0 ? (*m_arrLbTaskInds)[m_iAbortedTask] : -1;};

	void PrintSummaryToDataViewer(const char* txt);

	void PrintInDataViewer(const char* txt);


	bool checkLoadboard(int iLbInd, int iCageGrp);

    bool checkDutPower();

	enum EChangeLbStatus
	{
		SMC_CHLB_FAILED,
		SMC_CHLB_WAITING,
		SMC_CHLB_DONE
	};

	EChangeLbStatus changeLoadboard(int iLbInd, int iCageGrp, wxArrayInt& arrCages, std::vector<BucketLoadboard> &arrBucketLoadboard);

	static const char* isMandatory(const char* attributes); 

	static const char* isLoadboardDiag(const char* attributes); 

	bool RunningAfterStop(){return m_bRunningAfterStop;};

private:
	int topLevelTaskGroup(int iTask);

	void taskParentGroups(wxArrayInt& arrGroups, int iTask) const;

	bool FirstStartsWithSecond(const wxArrayInt& first, const wxArrayInt& second) const;

	// Do task start preparetion 
	//and send the notification to MainFrame that start task preparation is done.
	ESmcTaskSeqState loadTask();

	void reset();

	// remove the following non mandatory task starting from the current task
	// parent top level and nested groups
	// remove all following tasks for other following groups. 
	void removeNonParentGroupsMandatTasks(int iTask);

	// return parent groups hierarchy indexes of iTask task in arrParentGroups.
	void parentGroups(wxArrayInt& arrParentGroups, int iTask);

	void arrangeNonMandTasksByLb(const wxArrayInt& arrTaskInds);

	void nonMandTasksLbCages(const wxArrayInt& arrTaskInds);

	bool isFirstTask(){return m_currLoadboard==0 && m_currCageGrp==0 && m_iCurrTask==0;};

	bool isLastTask() {return m_iCurrTask+1 >= m_arrLbTaskInds->GetCount() &&
								m_currCageGrp+1 >= m_parrSelThTasks->GetCount() &&
								m_currLoadboard+1 >= m_arrExecLdInds.GetCount(); };

	void setGlbOptConfigPin();

    void setGlbOptAssocHwPinCfg();

    void mergeExecMandatTasks();

	void mergeLbReqTasks(wxArrayInt& arrLbTasks);

	void mergeLbOptTasks(wxArrayInt& arrLbTasks);

	void lbOptMandatTasks(wxArrayInt& arrMandatTasks) const;

	void lbOptMandTasksCages(const wxArrayInt& arrMandatTasks);

	void arrangeLbOptMandTasksByLb(const wxArrayInt& arrMandatTasks);

	void mergeLbOptMandTasks();

	void currLbCageGrpTasks();

#ifdef UNUSED_SMC_CODE
	void dumpTaskList(const wxArrayInt& arrTaskInds);
#endif // UNUSED_SMC_CODE

private:

	SmcMainFrame* m_pMainFrame;

	// array of UTL_UDSTaskDesc indexes requested to be executed at startup.
	wxArrayInt m_arrTaskInds;


	//parallel array of m_arrTaskInds presenting if the mandatory task is raquired for any loadboard task
	bool* m_arrTaskMandLb;

	// Pointer to array of UTL_UDSTaskDesc indexes in the sequence they will be executed for current loadboard.
	wxArrayInt* m_arrLbTaskInds;

	// array of slected slots
    //wxArrayInt m_arrSelSlots;

	// expression of selected pins of selected slots
	Expr* m_exprSelPins;

    // expression of selected pins of selected slots
    Expr* m_exprSelAssocHwPins;
    
	// loop count of task sequence execution.
    unsigned int m_uiLoops;

	// loop counter of task sequence execution.
	unsigned int m_uiCurrLoop;

	int m_iCurrTask;

	// Per slot task status
	ArrayOfSlotStatus m_arrSlotStatus;

	//Per pin task status 
	ArrayOfPinStatus m_arrPinStatus;

	// The Smc event flags setting task index
	int m_iSmcEventsNotifer;

	EExecTaskPhase m_eExecTaskPhase;

	// Current executing task top-level group task
	int m_currGroup;

	ESmcEventFlags m_eventFlags;

	struct EventParam
	{
		const char* name;
		int index;
	};

	static EventParam m_eventParams[SMC_EVENT_PARAMS]; 

	time_t m_taskExecStart;

	UDS::DiagStatus m_diagTaskStatus;

	struct timeval m_execTime;

	bool m_bContOnError;

	int m_iAbortedTask;

	int m_currLoadboard;

	const wxArrayInt* m_LoadboardTasks;

	wxArrayInt m_arrExecLdInds;

	int m_currCageGrp;

	// current loadboard cages,slots,taks
	const ArraySelectedBucketTasks* m_parrSelThTasks;

	// executed task loop number.
	unsigned int m_uiExecLoop;

	wxString m_strExecLd;

	// executed loadboard cages,slots,taks
	const ArraySelectedBucketTasks* m_parrExecSelThTasks;

	int m_iExecCageGrp;

	int m_iExecTask;

	unsigned int m_uiExecTaskInd;

	unsigned int m_uiExecLbTasks;

	bool m_bRunningAfterStop;

	bool m_bLbRequired;

private:
	// Constructor
	SmcTaskSequencer();

	// Destructor
	~SmcTaskSequencer();

	SmcTaskSequencer(const SmcTaskSequencer& src);
	SmcTaskSequencer& operator=(const SmcTaskSequencer& src);
};

