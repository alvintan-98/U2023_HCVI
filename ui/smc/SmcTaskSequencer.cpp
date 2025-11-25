#include "SmcTaskSequencer.h"
#include "SmcExecNotifier.h"
#include "SmcMainFrame.h"
#include "SmcPdbClient.h"
#include "SmcPreferencesDlg.h"
#include "SmcLoadboard.h"
#include "SmcDutPowerClient.h"

#include <wx/arrimpl.cpp>
#include <wx/frame.h>
#include <wx/msgdlg.h>


#include <TestProg.hxx>
#include "cosmlib/file/FileUtil.h"

using namespace std;
using namespace LTXC;
using namespace UDS;
using namespace UTL;

extern const char* GTL_error;
extern const char* GO_error;


WX_DEFINE_OBJARRAY(ArrayOfSlotStatus)
WX_DEFINE_OBJARRAY(ArrayOfPinStatus)

#define EVENT_TASK_INTERNAL_NAME "SMCplus.SMCplus_Events_Notifier"

SmcTaskSequencer::EventParam SmcTaskSequencer::m_eventParams[SMC_EVENT_PARAMS]=
{
	{"EndTask", -1},
	{"EndTaskGroup",-1},
	{"EndLastTask",-1},
	{"EndLoop",-1},
	{"EndLastLoop",-1},
	{"JobUnload",-1},
	{"JobLoad",-1},
	{"StartFirstLoop",-1},
	{"StartLoop",-1},
	{"StartFirstTask",-1},
	{"StartTaskGroup",-1},
	{"StartTask",-1},
	{"CloseStdfFiles",-1},
	{"CloseStdfFilesOn",-1},
	{"TimedStdfFileName",-1},
	{"TaskGroupName",-1},
	{"BuildName",-1},
	{"PrintTxt",-1},
	{"ParamString1",-1}
	, {"UDSTaskIndex",-1}
	, {"SlotsSelectedPins",-1}
};

// Constructor implementation
SmcTaskSequencer::SmcTaskSequencer() 
	: m_uiLoops(1)
	, m_uiCurrLoop(0)
	, m_iCurrTask(0)
	, m_iSmcEventsNotifer(-1)
	, m_eExecTaskPhase(EXEC_TASK_NONE)
	, m_currGroup(-2)
	, m_eventFlags(SMC_NO_EVENT)
	, m_taskExecStart(0)
	, m_diagTaskStatus(UDS::DIAGSTATUS_NO_STATUS)
	, m_iAbortedTask(-1)
	, m_currLoadboard(0)
	, m_currCageGrp(0)
	, m_arrTaskMandLb(NULL)
	, m_arrLbTaskInds(NULL)
	,m_bRunningAfterStop(false)
{
	m_pMainFrame = (SmcMainFrame *)wxWindow::FindWindowById(SMCP_FRAME);
	assert(m_pMainFrame);

	SharedMemory::lock shmLock;
	m_exprSelPins = new(BASE_SHMINFO) Expr();
    m_exprSelAssocHwPins = new(BASE_SHMINFO) Expr();
}

// Destructor implementation
SmcTaskSequencer::~SmcTaskSequencer()
{
	SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
	if (tryShmLock) // is the semaphore avaliable?
	{
		SharedMemory::lock shmLock;
		delete m_exprSelPins;
        delete m_exprSelAssocHwPins;
	}
	delete [] m_arrTaskMandLb;
}


SmcTaskSequencer& SmcTaskSequencer::getInstance()
{
	static SmcTaskSequencer pInstance ;
	return pInstance;
}

void SmcTaskSequencer::reset()
{
	m_uiCurrLoop = 0;
	m_currLoadboard = 0;
	m_currCageGrp = 0;
	m_iCurrTask = 0;
	m_arrSlotStatus.Empty();
	m_arrPinStatus.Empty();
	m_eventFlags = SMC_NO_EVENT;
	m_iAbortedTask = -1;
	m_bRunningAfterStop = false;

	setStringParam(SmcTaskSequencer::PARAM_STRING1, "");
	SmcLoadBoardsConfig::getInstance().resetLoadboardTasks();

	if(m_arrTaskMandLb)
		delete [] m_arrTaskMandLb;
	m_arrTaskMandLb = new bool [m_arrTaskInds.GetCount()];
	memset(m_arrTaskMandLb, 0, m_arrTaskInds.GetCount()*sizeof(bool));

	setStringParam(SmcTaskSequencer::PARAM_SLOTS_SELECTED_PINS, "");
}

ESmcTaskSeqState SmcTaskSequencer::startSession(const wxArrayInt& arrTaskInds, unsigned int uiLoops)
{
#ifdef DEBUG_UTLRT
	std::cerr << "SmcTaskSequencer::startSession()"<< std::endl;
#endif //DEBUG_UTLRT

	assert(arrTaskInds.GetCount() != 0);

	m_arrTaskInds = arrTaskInds;
	m_uiLoops = uiLoops;

	reset();

#if 0
	dumpTaskList(arrTaskInds);
#endif

	arrangeNonMandTasksByLb(arrTaskInds);

	mergeExecMandatTasks();

	SmcLoadBoardsConfig::getInstance().getExecLoadboards(m_arrExecLdInds);
	m_parrSelThTasks = &SmcLoadBoardsConfig::getInstance().selectedBucketTasks(m_arrExecLdInds[m_currLoadboard]);

	currLbCageGrpTasks();

	wxArrayInt arrMissCages;
	if(SmcLoadBoardsConfig::getInstance().checkLbHandler(arrMissCages))
	{
		wxString strCages;
		for(int i=0; i < arrMissCages.GetCount(); i++) 
			strCages+=wxString::Format("%s%d", (i>0?", ":""), arrMissCages[i]);
		wxString msg = "Loadboard installation checking can not be done for the following testhead:\n\n   " 
						+ strCages 
						+ "\n\nnot having loadboard handler instrument."; 
		wxMessageBox(msg,"Warning:",wxOK | wxICON_INFORMATION,m_pMainFrame);
	}

    setGlbOptAssocHwPinCfg();
	SmcGuiDataManager::GetInstance()->OnTaskAboutToStart((*m_arrLbTaskInds)[m_iCurrTask]);

	if(!checkLoadboard(m_arrExecLdInds[m_currLoadboard], m_currCageGrp))
		return SMC_SESSION_ENDED;

	return loadTask();
}

ESmcTaskSeqState SmcTaskSequencer::loadTask()
{
#ifdef DEBUG_UTLRT
	std::cerr << "SmcTaskSequencer::loadTask()"<< std::endl;
#endif //DEBUG_UTLRT

	// Do task start preparetion 

	m_eventFlags = (ESmcEventFlags) (m_eventFlags | SMC_START_TASK);
	setStartTaskIndex();

	if(m_iCurrTask == 0)
	{
		m_currGroup = -2;
		if(m_currCageGrp==0 && m_currLoadboard==0){ 
			m_eventFlags = (ESmcEventFlags) (m_eventFlags | SMC_START_FIRST_TASK);
			setStartLoopBuildName();
		}
	}
	
	if(isFirstTask()) {
		m_eventFlags = (ESmcEventFlags) (m_eventFlags | SMC_START_LOOP);

		if(m_uiCurrLoop == 0)
			m_eventFlags = (ESmcEventFlags) (m_eventFlags | SMC_START_FIRST_LOOP);
	}

	int iGroup = topLevelTaskGroup((*m_arrLbTaskInds)[m_iCurrTask]);
	if(iGroup != m_currGroup) 
	{
		m_eventFlags = (ESmcEventFlags) (m_eventFlags | SMC_START_TASK_GROUP);
		m_currGroup = iGroup;
		setStartTaskGroupName();
		setStringParam(SmcTaskSequencer::PARAM_STRING1, 
					   SmcLoadBoardsConfig::getInstance().smcLoadboardType(m_arrExecLdInds[m_currLoadboard]) == SmcLoadboard::SMC_LB_REQUIRED
					   ? SmcLoadBoardsConfig::getInstance().loadboardName(m_arrExecLdInds[m_currLoadboard])
					   : "");

		setNotAllSelPinsSlot();
	}

	return SMC_TASK_LOADED;
}

void SmcTaskSequencer::runTask()
{
#ifdef DEBUG_UTLRT
	std::cerr << "SmcTaskSequencer::runTask()"<< std::endl;
#endif //DEBUG_UTLRT

	ExecEvenvTask(EXEC_TASK_START);
}

void SmcTaskSequencer::ExecEvenvTask(EExecTaskPhase eExecTaskPhase)
{
#ifdef DEBUG_EVENT_NOTIFICATION
	std::cerr << "SmcTaskSequencer::ExecEvenvTask()"<< std::endl;
#endif //DEBUG_EVENT_NOTIFICATION
	m_eExecTaskPhase = eExecTaskPhase;

	setEventTaskParam();
	SmcExecNotifier::getInstance().ExecuteTask(m_iSmcEventsNotifer);
}

void SmcTaskSequencer::endTask()
{
#ifdef DEBUG_UTLRT
	std::cerr << "SmcTaskSequencer::endTask()"<< std::endl;
#endif //DEBUG_UTLRT

	if(m_eExecTaskPhase != EXEC_TASK_START) {
		SharedMemory::lock shmLock;
		UTL_UDSTaskDesc* pTaskDesc = EV_CURTP->GetUDSGlobalTaskList()->GetTaskDesc(m_iSmcEventsNotifer);

		if(pTaskDesc->GetDiagStatus()!=UDS::DIAGSTATUS_PASS) {
			wxString msg = wxString::Format("The task \"%s\" has failed!", EVENT_TASK_INTERNAL_NAME);
			wxMessageBox(msg,"Event notification error:",wxOK | wxICON_ERROR,m_pMainFrame);
			// cerr << "Event notification error:" << endl;
			// cerr << msg << endl;
			m_pMainFrame->Quit();
			return;
		}
	}

	switch (m_eExecTaskPhase) 
	{
	case EXEC_TASK_START:
		{
			if((m_eventFlags & SMC_END_LOOP) && Preferences::GetAutoSummaryMode()==Preferences::ASUM_OPT_END_LOOP)
				m_pMainFrame->DoAutosaveSummary(m_uiExecLoop+1);

            SmcGuiDataManager::GetInstance()->OnStartTask();

			m_eExecTaskPhase = EXEC_TASK_RUN;
			SmcExecNotifier::getInstance().ExecuteTask((*m_arrLbTaskInds)[m_iCurrTask]);
		}
		break;
	case EXEC_TASK_RUN:
		{
			m_uiExecLoop = m_uiCurrLoop;
			m_strExecLd = SmcLoadBoardsConfig::getInstance().loadboardName(m_arrExecLdInds[m_currLoadboard]);
			m_bLbRequired = SmcLoadBoardsConfig::getInstance().smcLoadboardType(m_arrExecLdInds[m_currLoadboard]) == SmcLoadboard::SMC_LB_REQUIRED;
			m_parrExecSelThTasks = m_parrSelThTasks;
			m_iExecCageGrp = m_currCageGrp;
			m_iExecTask = m_iCurrTask;
			m_uiExecTaskInd = (*m_arrLbTaskInds)[m_iCurrTask];
			m_uiExecLbTasks =m_arrLbTaskInds->GetCount();

			m_taskExecStart = SmcExecNotifier::getInstance().GetTaskExecStart();
			SmcExecNotifier::getInstance().GetTaskExecInterval(m_execTime);
			{
				SharedMemory::lock shmLock;
				UTL_UDSTaskDesc* pTaskDesc = EV_CURTP->GetUDSGlobalTaskList()->GetTaskDesc((*m_arrLbTaskInds)[m_iCurrTask]);
				m_diagTaskStatus = pTaskDesc->GetDiagStatus();
			}
#ifdef DEBUG_UTLRT
			cerr << "DiagStatus = " <<  m_diagTaskStatus << endl;
#endif //DEBUG_UTLRT
			m_eventFlags = SMC_END_TASK;
			ExecEvenvTask(SmcTaskSequencer::EXEC_TASK_END);
		}
		break;
	case EXEC_TASK_END:
		{
			wxArrayInt arrCages;

			if (m_bLbRequired)
				arrCages = (*m_parrExecSelThTasks)[m_iExecCageGrp]->m_arrBucket;

			m_pMainFrame->ExecTaskDone(m_uiExecLoop, m_uiExecTaskInd, m_taskExecStart, m_diagTaskStatus, m_execTime, arrCages);
			m_pMainFrame->ExecTask();
		}
		break;
	case EXEC_SESSION_END:
        m_eExecTaskPhase = EXEC_TASK_NONE;
		m_pMainFrame->ExecEventTaskDone();
		break;
	case EXEC_JOB_LOAD:
		m_eExecTaskPhase = EXEC_TASK_NONE;
		m_pMainFrame->ResetRoleDependedData();
		break;
	case EXEC_JOB_UNLOAD:
		m_eExecTaskPhase = EXEC_TASK_NONE;
		m_pMainFrame->SaveConfiguration();
		SmcPdbClient::getInstance().savePdb();
		m_pMainFrame->Quit(false);
		return;
		break;
	case EXEC_PRINT_TO_DATAVIEWER:
		m_eExecTaskPhase = EXEC_TASK_NONE;
		setStringParam(PARAM_PRINT_TXT, "");
		m_pMainFrame->EventTaskDone();
		break;
	case EXEC_CLOSE_STDF_FILES:
		m_eExecTaskPhase = EXEC_TASK_NONE;
		setBoolParam(PARAM_CLOSE_STDF_FILES, false);
		m_pMainFrame->EventTaskDone();
		break;
	default:
		assert(false);
		break;
	}
}

ESmcTaskSeqState SmcTaskSequencer::sequencing(ESmcGuiCmd& guiCmd)
{
#ifdef DEBUG_UTLRT
	std::cerr << "SmcTaskSequencer::sequencing()"<< std::endl;
#endif //DEBUG_UTLRT
	ESmcTaskSeqState taskSeqState = SMC_TASK_LOADED;
	m_eventFlags = SMC_NO_EVENT;

	if(	(m_iAbortedTask==-1 &&
		!Preferences::GetContOnErrorCB() && 
		(m_diagTaskStatus==UDS::DIAGSTATUS_RESET || m_diagTaskStatus==UDS::DIAGSTATUS_ERROR)) 
		|| (!m_bRunningAfterStop /*&& Preferences::GetRunMandatoryTasksAfterStop()*/ && (guiCmd==SMC_STOP_TASK_SEQ || guiCmd==SMC_RESET_TASK_SEQ)))
	{
		if (!m_bRunningAfterStop /*&& Preferences::GetRunMandatoryTasksAfterStop()*/ && (guiCmd==SMC_STOP_TASK_SEQ || guiCmd==SMC_RESET_TASK_SEQ))
		{
			guiCmd = SMC_RUN_TASK_SEQ;
			m_bRunningAfterStop = true;
			//cerr << "(*m_arrLbTaskInds)[m_iCurrTask]= " << (*m_arrLbTaskInds)[m_iCurrTask] << endl;
		}
		else
			m_iAbortedTask = m_iCurrTask;

		removeNonParentGroupsMandatTasks(m_iCurrTask);
		SmcLoadBoardsConfig::getInstance().rmSelectedBucketTasks(m_arrExecLdInds[m_currLoadboard], m_currCageGrp+1);
		m_arrExecLdInds.RemoveAt(m_currLoadboard+1, m_arrExecLdInds.GetCount()-m_currLoadboard-1);
		m_uiLoops = 1;
	}

	if(   isLastTask() 
		  && ( m_uiLoops != 0 && (m_uiLoops == 1 || m_uiCurrLoop+1 >= m_uiLoops)))
		taskSeqState = SMC_SESSION_ENDED;


	// the SMC_RESUME_TASK_SEQ should be following the SMC_PAUSE_TASK_SEQ
	// it means at least one task is remaining which had been paused
	if(guiCmd != SMC_PAUSE_TASK_SEQ || taskSeqState == SMC_SESSION_ENDED) 
	{
		//m_eventFlags = (ESmcEventFlags) (m_eventFlags | SMC_END_TASK);

		if( isLastTask()) 
		{
			m_eventFlags = (ESmcEventFlags) (m_eventFlags | SMC_END_LAST_TASK | SMC_END_TASK_GROUP);

			if(m_uiLoops == 0) // Loop forever
				m_eventFlags = (ESmcEventFlags) (m_eventFlags | SMC_END_LOOP);
			else  {
				m_eventFlags = (ESmcEventFlags) (m_eventFlags | SMC_END_LOOP);
				if(m_uiCurrLoop+1 >= m_uiLoops)
					m_eventFlags = (ESmcEventFlags) (m_eventFlags | SMC_END_LAST_LOOP);
			}
		}
	}

	if(taskSeqState == SMC_SESSION_ENDED)
		return taskSeqState;

	if(guiCmd==SMC_RESUME_TASK_SEQ || guiCmd==SMC_RUN_TASK_SEQ)
    {
		if(isLastTask())
		{
			m_iCurrTask = 0;
			m_currCageGrp = 0;
			m_currLoadboard = 0;
			m_parrSelThTasks = &SmcLoadBoardsConfig::getInstance().selectedBucketTasks(m_arrExecLdInds[m_currLoadboard]);
			if(m_uiLoops != 1)
			{
				m_uiCurrLoop++;
				currLbCageGrpTasks();
			}

            setGlbOptAssocHwPinCfg();
			SmcGuiDataManager::GetInstance()->OnTaskAboutToStart((*m_arrLbTaskInds)[m_iCurrTask]);

			if(!checkLoadboard(m_arrExecLdInds[m_currLoadboard], m_currCageGrp))
				guiCmd = SMC_STOP_TASK_SEQ;
		}
		else 
		{
			if(m_iCurrTask+1 >= m_arrLbTaskInds->GetCount()) {
				m_iCurrTask=0;
				if(m_currCageGrp+1 >= m_parrSelThTasks->GetCount()) {
					m_currCageGrp = 0;
					m_currLoadboard++;
					m_parrSelThTasks = &SmcLoadBoardsConfig::getInstance().selectedBucketTasks(m_arrExecLdInds[m_currLoadboard]);
				}
				else
				{
					m_currCageGrp++;
				}
				m_eventFlags = (ESmcEventFlags) (m_eventFlags | SMC_END_TASK_GROUP);
				currLbCageGrpTasks();

                setGlbOptAssocHwPinCfg();
				SmcGuiDataManager::GetInstance()->OnTaskAboutToStart((*m_arrLbTaskInds)[m_iCurrTask]);

				if(!checkLoadboard(m_arrExecLdInds[m_currLoadboard], m_currCageGrp))
					guiCmd = SMC_STOP_TASK_SEQ;
			}
			else{ 
				m_iCurrTask++;
				int iGroup = topLevelTaskGroup((*m_arrLbTaskInds)[m_iCurrTask]);
				if(iGroup != m_currGroup) 
					m_eventFlags = (ESmcEventFlags) (m_eventFlags | SMC_END_TASK_GROUP);

                setGlbOptAssocHwPinCfg();
				SmcGuiDataManager::GetInstance()->OnTaskAboutToStart((*m_arrLbTaskInds)[m_iCurrTask]);

			}
		}
	}

	switch (guiCmd) {
	case SMC_RESUME_TASK_SEQ:
	case SMC_RUN_TASK_SEQ:
		loadTask();
		taskSeqState = guiCmd == SMC_RESUME_TASK_SEQ ? SMC_TASK_SEQ_RESUMED : SMC_TASK_LOADED;
		break;
	case SMC_RESET_TASK_SEQ:
	case SMC_STOP_TASK_SEQ:
		m_eventFlags = (ESmcEventFlags) (m_eventFlags | /*SMC_END_TASK | */SMC_END_LAST_TASK | SMC_END_TASK_GROUP);

		m_eventFlags = (ESmcEventFlags) (m_eventFlags | SMC_END_LOOP | SMC_END_LAST_LOOP);

		taskSeqState = SMC_TASK_SEQ_STOPPED;
		break;
	case SMC_PAUSE_TASK_SEQ:
		taskSeqState = SMC_TASK_SEQ_PAUSED;
		break;
	}
	return taskSeqState;
}

void SmcTaskSequencer::setEventTaskParam()
{
#ifdef DEBUG_EVENT_NOTIFICATION
	cerr << "SmcTaskSequencer::setEventTaskParam() " << hex << m_eventFlags << dec << endl;
#endif //DEBUG_EVENT_NOTIFICATION

	SharedMemory::lock shmLock;

	UTL_UDSTaskDesc* task = EV_CURTP->GetUDSGlobalTaskList()->GetTaskDesc(m_iSmcEventsNotifer);
	if (task)
	{
		for(int i=0; i < SMC_EVENT_FLAGS; i++) {
			UTL_UDSTaskParameter* pParam = task->GetTaskParameterByIndex(m_eventParams[i].index);
			if(pParam)
				pParam->SetParameterValue(!!(m_eventFlags & (1 << i)));
		}
	}
}

int SmcTaskSequencer::topLevelTaskGroup(int iTask)
{
	SharedMemory::lock shmLock;
	while(iTask!=-1) 
	{
		UTL_UDSTaskDesc* task = EV_CURTP->GetUDSGlobalTaskList()->GetTaskDesc(iTask);
		const char* parentName = task->GetParent();

		if(strcmp(parentName, "Root")==0)
			return task->IsTaskGroup() ? iTask : -1;
		else
			iTask = EV_CURTP->GetUDSGlobalTaskList()->GetTaskDescIndex(parentName);
	}
	return -1;
}

bool SmcTaskSequencer::CheckEventParams() 
{
	SharedMemory::lock shmLock;

	m_iSmcEventsNotifer = EV_CURTP->GetUDSGlobalTaskList()->GetTaskDescIndex(EVENT_TASK_INTERNAL_NAME);
	if(m_iSmcEventsNotifer==-1)
	{
		wxString msg = wxString::Format("The task \"%s\" has not been defined.", EVENT_TASK_INTERNAL_NAME);
		wxMessageBox(msg,"Smc.xml error:",wxOK | wxICON_ERROR,m_pMainFrame);
		// cerr << "Smc.xml error: " << endl;
		// cerr << msg << endl;
		return false;
	}

	UTL_UDSTaskDesc* task = EV_CURTP->GetUDSGlobalTaskList()->GetTaskDesc(m_iSmcEventsNotifer);
	if (task)
	{
		for(int i=0; i < SMC_EVENT_PARAMS; i++) {
			if( !task->foundParameterSet(m_eventParams[i].name, m_eventParams[i].index))
			{
				wxString msg = wxString::Format("The task \"%s\" has no \"%s\" event parameter.", EVENT_TASK_INTERNAL_NAME, m_eventParams[i].name);
				wxMessageBox(msg,"Smc.xml error:",wxOK | wxICON_ERROR,m_pMainFrame);
				// cerr << "Smc.xml error: " << endl;
				// cerr << msg << endl;
				return false;
			}
		}
	}
	return true;
}

void SmcTaskSequencer::setStartTaskIndex()
{
	SharedMemory::lock shmLock;

	UTL_UDSTaskDesc* task = EV_CURTP->GetUDSGlobalTaskList()->GetTaskDesc(m_iSmcEventsNotifer);
	if (task)
	{
		UTL_UDSTaskParameter* pParam = task->GetTaskParameterByIndex(m_eventParams[PARAM_UDSTASK_INDEX].index);
		if(pParam)
		{
			pParam->SetParameterValue(getExecTaskInd());
		}
	}
}

void SmcTaskSequencer::setStartTaskGroupName()
{
	SharedMemory::lock shmLock;

	UTL_UDSTaskDesc* task = EV_CURTP->GetUDSGlobalTaskList()->GetTaskDesc(m_iSmcEventsNotifer);
	if (task)
	{
		UTL_UDSTaskParameter* pParam = task->GetTaskParameterByIndex(m_eventParams[PARAM_TASK_GROUP_NAME].index);
		if(pParam)
		{
			const char* taskGroupExtName = "Root";
			if(m_currGroup >=0)
			{
				UTL_UDSTaskDesc* taskGroup = EV_CURTP->GetUDSGlobalTaskList()->GetTaskDesc(m_currGroup);
				if (taskGroup)
					taskGroupExtName = taskGroup->GetExternalName();
			}
			pParam->SetParameterValue(taskGroupExtName);
		}
	}
}

void SmcTaskSequencer::setStartLoopBuildName()
{
	SharedMemory::lock shmLock;

	UTL_UDSTaskDesc* task = EV_CURTP->GetUDSGlobalTaskList()->GetTaskDesc(m_iSmcEventsNotifer);
	if (task) {
		UTL_UDSTaskParameter* pParam = task->GetTaskParameterByIndex(m_eventParams[PARAM_BUILD_NAME].index);
		if (pParam) {
			string buildString = Cosmos::FileUtil::getTargetName();
			pParam->SetParameterValue(buildString.c_str());
		}
	}
}

void SmcTaskSequencer::setNotAllSelPinsSlot()
{
	wxArrayInt arrSlots;

	for (int i = 0; i < m_arrExecLdInds.GetCount(); i++)
	{
		const ArraySelectedBucketTasks* parrSelThTasks = &SmcLoadBoardsConfig::getInstance().selectedBucketTasks(m_arrExecLdInds[i]);

		for (int j = 0; j < parrSelThTasks->GetCount(); j++)
		{
			wxArrayInt& slots = (*parrSelThTasks)[j]->m_arrSlots; 

			for (int k = 0; k < slots.GetCount(); k++)
			{
				int l = 0;
				for (; l < arrSlots.GetCount(); l++)
				{
					if (slots[k] < arrSlots[l])
					{
						arrSlots.Insert(slots[k], l);
						break;
					}
					else if (slots[k] == arrSlots[l])
						break;
				}
				if (l == arrSlots.GetCount())
					arrSlots.Add(slots[k]);
			}
		}
	}

	wxString slotsNotAllSelPins = SmcTesterConfig::getInstance().getSlotsNotAllSelPins(arrSlots);
	if (!slotsNotAllSelPins.IsEmpty())
	{
		slotsNotAllSelPins = "\n-----------------------\nSlot | Selected pins\n-----|-----------------"+ 
							 slotsNotAllSelPins + "\n-----------------------";
	}
	setStringParam(SmcTaskSequencer::PARAM_SLOTS_SELECTED_PINS, slotsNotAllSelPins.c_str());
}

void SmcTaskSequencer::setStringParam(ESmcEventParams paramIndx, const char* txt)
{
	SharedMemory::lock shmLock;

	UTL_UDSTaskDesc* task = EV_CURTP->GetUDSGlobalTaskList()->GetTaskDesc(m_iSmcEventsNotifer);
	if (task) {
		UTL_UDSTaskParameter* pParam = task->GetTaskParameterByIndex(m_eventParams[paramIndx].index);
		if (pParam) {
			pParam->SetParameterValue(txt);
		}
	}
}

const char* SmcTaskSequencer::getStringParam(ESmcEventParams paramIndx)
{
	SharedMemory::lock shmLock;

	UTL_UDSTaskDesc* task = EV_CURTP->GetUDSGlobalTaskList()->GetTaskDesc(m_iSmcEventsNotifer);
	if (task) {
		UTL_UDSTaskParameter* pParam = task->GetTaskParameterByIndex(m_eventParams[paramIndx].index);
		if (pParam) {
			const char *Name = pParam->GetParameterName();
			const char *svalue = NULL;
            if (pParam->GetParameterValue(Name, svalue) == true)
                return svalue;
		}
	}
	return NULL;
}

void SmcTaskSequencer::setBoolParam(ESmcEventParams paramIndx, bool val)
{
	SharedMemory::lock shmLock;

	UTL_UDSTaskDesc* task = EV_CURTP->GetUDSGlobalTaskList()->GetTaskDesc(m_iSmcEventsNotifer);
	if (task) {
		UTL_UDSTaskParameter* pParam = task->GetTaskParameterByIndex(m_eventParams[paramIndx].index);
		if (pParam) {
			pParam->SetParameterValue(val);
		}
	}
}

bool SmcTaskSequencer::getBoolParam(ESmcEventParams paramIndx)
{
	SharedMemory::lock shmLock;

	UTL_UDSTaskDesc* task = EV_CURTP->GetUDSGlobalTaskList()->GetTaskDesc(m_iSmcEventsNotifer);
	if (task) {
		UTL_UDSTaskParameter* pParam = task->GetTaskParameterByIndex(m_eventParams[paramIndx].index);
		if (pParam) {
			const char *Name = pParam->GetParameterName();
			bool bVal = false;
            if (pParam->GetParameterValue(Name, bVal) == true)
                return bVal;
		}
	}
	return false;
}

void SmcTaskSequencer::parentGroups(wxArrayInt& arrParentGroups, int iTask)
{
	SharedMemory::lock shmLock;
	for(;;) 
	{
		UTL_UDSTaskDesc* task = EV_CURTP->GetUDSGlobalTaskList()->GetTaskDesc(iTask);
		const char* parentName = task->GetParent();

		if(strcmp(parentName, "Root")==0)
		{
			arrParentGroups.Add(-1);
			return;
		}
		else
		{
			iTask = EV_CURTP->GetUDSGlobalTaskList()->GetTaskDescIndex(parentName);
			arrParentGroups.Add(iTask);
		}
	}
}

void SmcTaskSequencer::removeNonParentGroupsMandatTasks(int iTask)
{
	int iMandTasks=iTask+1;

	wxArrayInt arrParentGroups;
	parentGroups(arrParentGroups, (*m_arrLbTaskInds)[iTask]);

	SharedMemory::lock shmLock;
	int iCurrGroup = 0;  
	for( int i=iTask+1; i < m_arrLbTaskInds->GetCount(); i++)
	{
		UTL_UDSTaskDesc* task = EV_CURTP->GetUDSGlobalTaskList()->GetTaskDesc((*m_arrLbTaskInds)[i]);
		if( isMandatory(task->GetAttributes()))
		{
			const char* parentName = task->GetParent();
			int parentInd = EV_CURTP->GetUDSGlobalTaskList()->GetTaskDescIndex(parentName);

			if(arrParentGroups.Index(parentInd)!=wxNOT_FOUND)
				(*m_arrLbTaskInds)[iMandTasks++] = (*m_arrLbTaskInds)[i];
		}
	}
	m_arrLbTaskInds->RemoveAt(iMandTasks, m_arrLbTaskInds->GetCount()-iMandTasks);
}

void SmcTaskSequencer::PrintSummaryToDataViewer(const char* txt)
{
	wxString summary;
	summary.Printf("\n\n%s\n\nLoops : %u\n\n%s\n%s\n", 
				   "###############################  SMC+ summary  #################################",
                   m_uiCurrLoop+1, 
				   txt,
				   "################################################################################\n");
	setStringParam(PARAM_PRINT_TXT, summary.c_str() );
	ExecEvenvTask(SmcTaskSequencer::EXEC_PRINT_TO_DATAVIEWER);
}

void SmcTaskSequencer::PrintInDataViewer(const char* txt)
{
	setStringParam(SmcTaskSequencer::PARAM_PRINT_TXT, txt);
	ExecEvenvTask(SmcTaskSequencer::EXEC_PRINT_TO_DATAVIEWER);
}

void SmcTaskSequencer::nonMandTasksLbCages(const wxArrayInt& arrTaskInds)
{
	for(int i=0; i < arrTaskInds.GetCount(); i++) {
		SharedMemory::lock shmLock;

		int iTaskInd = arrTaskInds[i];
		UTL_UDSTaskDesc* pTask = EV_CURTP->GetUDSGlobalTaskList()->GetTaskDesc(iTaskInd);

		if( isMandatory(pTask->GetAttributes()))
			continue;

		SmcLoadBoardsConfig::getInstance().loadboardCages(iTaskInd, pTask->GetHardwareTypeStr());
	}
	SmcLoadBoardsConfig::getInstance().createLbCageGropus(Preferences::GetNmbLoadboardsRequired());
}

void SmcTaskSequencer::arrangeNonMandTasksByLb(const wxArrayInt& arrTaskInds)
{
	nonMandTasksLbCages(arrTaskInds);

	for(int i=0; i < arrTaskInds.GetCount(); i++) {
		SharedMemory::lock shmLock;

		int iTaskInd = arrTaskInds[i];
		UTL_UDSTaskDesc* pTask = EV_CURTP->GetUDSGlobalTaskList()->GetTaskDesc(iTaskInd);

		if( isMandatory(pTask->GetAttributes()))
			continue;

		SmcLoadBoardsConfig::getInstance().addLoadboardTask(iTaskInd, pTask->GetHardwareTypeStr());
	}
}

void SmcTaskSequencer::getStatus(unsigned int& uiCurrLoop, wxString& strLoadboatd, wxString& strCages, unsigned int& uiLbTasks, int& iCurrLbTask, int& iTaskInd)
{ 
	uiCurrLoop=m_uiCurrLoop; 
    strLoadboatd = SmcLoadBoardsConfig::getInstance().loadboardName(m_arrExecLdInds[m_currLoadboard]);
	if(strLoadboatd.IsSameAs(SmcLoadboard::m_szLbOptional))
		strLoadboatd.Clear();

	wxArrayInt& arrCages = (*m_parrSelThTasks)[m_currCageGrp]->m_arrBucket; 

	if(!strLoadboatd.IsEmpty()) {
		for(int i=0; i < arrCages.GetCount(); i++) 
			strCages+=wxString::Format("%s%d", (i>0?",":""), arrCages[i]);
	}

	uiLbTasks=m_arrLbTaskInds->GetCount();
    
	iTaskInd=(*m_arrLbTaskInds)[m_iCurrTask];
	iCurrLbTask = m_iCurrTask;

}

void SmcTaskSequencer::getExecStatus(unsigned int& uiCurrLoop, wxString& strLoadboatd, wxString& strCages, unsigned int& uiLbTasks, int& iCurrLbTask, int& iTaskInd)
{ 
	uiCurrLoop = m_uiExecLoop; 
    strLoadboatd = m_strExecLd;
	if(strLoadboatd.IsSameAs(SmcLoadboard::m_szLbOptional))
		strLoadboatd.Clear();

	if(!strLoadboatd.IsEmpty()) {
		wxArrayInt& arrCages = (*m_parrExecSelThTasks)[m_currCageGrp]->m_arrBucket; 
		for(int i=0; i < arrCages.GetCount(); i++) 
			strCages+=wxString::Format("%s%d", (i>0?",":""), arrCages[i]);
	}

	uiLbTasks = m_uiExecLbTasks;
    iTaskInd = m_uiExecTaskInd;
	iCurrLbTask = m_iExecTask;
}


void SmcTaskSequencer::setGlbOptConfigPin()
{
	wxString strSelPins = SmcTesterConfig::getInstance().getSlotPins((*m_parrSelThTasks)[m_currCageGrp]->m_arrSlots);
	
	SharedMemory::lock shmLock;
	m_exprSelPins->Change(strSelPins.c_str());
#ifdef DEBUG_UTLRT
//      std::cerr << "SmcTaskSequencer::startSession()  PinId = " <<  m_exprSelPins->GetIntValue() << std::endl;
//      std::cerr << "SmcTaskSequencer::startSession()  Pin string  = " <<  m_exprSelPins->GetString() << std::endl;
#endif //DEBUG_UTLRT
	EV_CURTP->GetUDSGlobalOptions()->SetConfigPin(m_exprSelPins->GetIntValue());
}


// defined in SmcHwNameDictionary.cpp
int ResolveCommaSeparatedStrings(const char* szTextWithCommas, wxArrayString& sarrTokens);

void SmcTaskSequencer::setGlbOptAssocHwPinCfg()
{
    SharedMemory::lock shmLock;

//	wxString strSelPins = SmcTesterConfig::getInstance().getAssocHwPinsCfg(???);  // (*m_parrSelThTasks)[m_currCageGrp]->m_arrSlots);
//    wxString strSelPins = SmcTesterConfig::getInstance().getAssocHwPins((*m_parrSelThTasks)[m_currCageGrp]->m_arrSlots);
    wxString strAssocHwPins;

    UTL_UDSTaskDesc* pTaskDesc = EV_CURTP->GetUDSGlobalTaskList()->GetTaskDesc((*m_arrLbTaskInds)[m_iCurrTask]);
    if (pTaskDesc)
    {
        const char* szAssocHwTypes = pTaskDesc->GetAssociatedHwTypeStr();

        if (szAssocHwTypes   &&   *szAssocHwTypes)
        {
            wxArrayString sarrAssocHwTypes;

            if( 0 < ::ResolveCommaSeparatedStrings(szAssocHwTypes, sarrAssocHwTypes))
            {
                strAssocHwPins = SmcTesterConfig::getInstance().getAssocHwPins(sarrAssocHwTypes);
            }
        }

    }
	
	m_exprSelAssocHwPins->Change(strAssocHwPins.c_str());
#ifdef DEBUG_UTLRT
//      std::cerr << "SmcTaskSequencer::startSession()  PinId = " <<  m_exprSelAssocHwPins->GetIntValue() << std::endl;
//      std::cerr << "SmcTaskSequencer::startSession()  Pin string  = " <<  m_exprSelAssocHwPins->GetString() << std::endl;
#endif //DEBUG_UTLRT

	EV_CURTP->GetUDSGlobalOptions()->SetAssociatedHwPinCfg(strAssocHwPins.IsEmpty() ? -1 : m_exprSelAssocHwPins->GetIntValue());
}


SmcTaskSequencer::EChangeLbStatus SmcTaskSequencer::changeLoadboard(int iLbInd, int iCageGrp, wxArrayInt& arrCages, std::vector<BucketLoadboard> &arrBucketLoadboard)
{
	const char* szLoadboard = SmcLoadBoardsConfig::getInstance().loadboardName(iLbInd);

	const ArraySelectedBucketTasks arrSelThTasks = SmcLoadBoardsConfig::getInstance().selectedBucketTasks(iLbInd);
	arrCages = arrSelThTasks[iCageGrp]->m_arrBucket; 

	wxArrayInt& arrTaskCages = arrSelThTasks[iCageGrp]->m_arrBucket;

	int iBcktLb = SmcTesterConfig::getInstance().bucketLbNumber();
	arrBucketLoadboard.resize(iBcktLb);

	if(!SmcTesterConfig::getInstance().updateTesterLoadboards())
		return SMC_CHLB_FAILED;

	SmcGuiDataManager::GetInstance()->UpdateHwInventoryCfg();
	SmcTesterConfig::getInstance().bucketLoadboard(&arrBucketLoadboard[0]);

	for(int i=0; i < arrTaskCages.GetCount(); i++) {
		int j=0;
		for(; j < iBcktLb && arrBucketLoadboard[j].iBucket!=arrTaskCages[i]; j++);
		if(j >= iBcktLb) 
			arrCages.Remove(arrTaskCages[i]);
	}

	if (arrCages.GetCount()) {
	
		for(int i=0; i < iBcktLb; i++) {
			if(arrBucketLoadboard[i].strLoadboard.IsSameAs(szLoadboard))
				arrCages.Remove(arrBucketLoadboard[i].iBucket);
			else {
				// This is special handling for loadboards which have LTXC_ prefix in the name,
				// i.e. loadboards which are also an instrument, such as Thor.
				//
				// If loadboard Slot Resource intersects with LOADBOARD_AS_INSTRUMENT special
				// resource group, then this is an instrument, and not an ordinary loadboard.  The
				// CAP area operations here are equivalent to calling Resource::hasIntersect() in
				// the utlrt process.
				Cosmos::CapArea::Pointer testerBus(Cosmos::CapArea::rootArea("TesterBus"));
				Cosmos::CapArea::Pointer Resource(testerBus->getArea("Resource"));
				bool isValid1=false, isValid2=false;
				Resource->setS("FindName", "LOADBOARD_AS_INSTRUMENT");
				Resource->getB("IsValid", isValid1);
				Resource->setS("FindName", szLoadboard);
				Resource->getB("IsValid", isValid2);
				if (isValid1 && isValid2) {
					Resource->setS("Name" , szLoadboard);
					Resource->setS("AND" , "LOADBOARD_AS_INSTRUMENT");
					int numItems=0;
					Resource->getI("NumItems", numItems);
					if (numItems == 1) {
						if (!strncmp(arrBucketLoadboard[i].strLoadboard, "LTXC_", 5)) {
							const char *installedLoadboard = (arrBucketLoadboard[i].strLoadboard.mb_str());
							installedLoadboard += 5;  // Omit the LTXC prefix in this case.
							if (!strcmp(installedLoadboard, szLoadboard))
								arrCages.Remove(arrBucketLoadboard[i].iBucket);
						}
					}
				}
			}
		}
	}

	return arrCages.GetCount() ? SMC_CHLB_WAITING : SMC_CHLB_DONE;
}


bool SmcTaskSequencer::checkDutPower()
{
    bool isDutPowerOn = SmcDutPowerClient::getInstance().dutPowerOn();

    if (!isDutPowerOn)
    {
        int userChoice = SmcCheckDutPowerDlg::RETRY;

        // Re-check DUT power every time "Retry" button is pressed
        while (userChoice == SmcCheckDutPowerDlg::RETRY   &&   !isDutPowerOn)
        {
            SmcCheckDutPowerDlg dlgCheckDutPower(m_pMainFrame);

            userChoice = dlgCheckDutPower.ShowModal();

            if (userChoice == SmcCheckDutPowerDlg::RETRY)
            {
                isDutPowerOn = SmcDutPowerClient::getInstance().dutPowerOn();
            }
        }

        // Return 'false' (i.e. stop running tasks) only when ABORT button was pressed
        if (userChoice == SmcCheckDutPowerDlg::ABORT)
        {
            return false;
        }
    }

    // Give a green light to continue running tasks in case of 
    // 1. DUT power was initally ON 
    // 2. DUT power was OFF but was turned ON after the prompt 
    // 3. DUT power is OFF but the user chose to "Continue"
    return true;
}


bool SmcTaskSequencer::checkLoadboard(int iLbInd, int iCageGrp)
{
	// Don't require loadboard in sim mode
	if( SmcTesterConfig::getInstance().isSimulation() )
	{
        // This also skips DUT power status check in simulation
		return true;
	}

	SmcLoadboard::ESmcLdType eSmcLdType= SmcLoadBoardsConfig::getInstance().smcLoadboardType(iLbInd);

	if(eSmcLdType==SmcLoadboard::SMC_LB_OPTIONAL)
        return checkDutPower();

	wxArrayInt arrCages;
	std::vector<BucketLoadboard> arrBucketLoadboard;
	EChangeLbStatus eChangeLbStatus = changeLoadboard(iLbInd, iCageGrp, arrCages, arrBucketLoadboard);
	if(eChangeLbStatus == SMC_CHLB_FAILED)
		return false;
	else if(eChangeLbStatus == SMC_CHLB_DONE)
		return checkDutPower();

	const char* szLoadboard = SmcLoadBoardsConfig::getInstance().loadboardName(iLbInd);
	SmcLoadboardChangeDlg dlg(m_pMainFrame, iLbInd, szLoadboard, iCageGrp, arrCages, arrBucketLoadboard);

	dlg.ShowModal();

	m_pMainFrame->Raise();
	Cosmos::MicroSecDelay::wait(10000000);  // 10 seconds
	if(dlg.getLbChangedStatus())
        return checkDutPower();

    return false;
}

void SmcTaskSequencer::mergeExecMandatTasks()
{
	wxArrayInt arrExecLdInds;
	SmcLoadBoardsConfig::getInstance().getExecLoadboards(arrExecLdInds);

	for(int i=0; i < arrExecLdInds.GetCount(); i++) {
		if(SmcLoadBoardsConfig::getInstance().smcLoadboardType(arrExecLdInds[i]) != SmcLoadboard::SMC_LB_OPTIONAL)
		{
			const ArraySelectedBucketTasks& arrSelThTasks = SmcLoadBoardsConfig::getInstance().selectedBucketTasks(arrExecLdInds[i]);
			for(int j=0; j < arrSelThTasks.GetCount();j++) {
				mergeLbReqTasks(arrSelThTasks[j]->m_arrTasks);
			}
		}
	}

	wxArrayInt arrMandatTasks;
	lbOptMandatTasks(arrMandatTasks);
	if(arrMandatTasks.GetCount()) 
		arrangeLbOptMandTasksByLb(arrMandatTasks);
    
	wxArrayInt* arrTasks = SmcLoadBoardsConfig::getInstance().lbOptTasks();

	if(arrTasks && arrTasks->GetCount())
		mergeLbOptTasks(*arrTasks);

#ifdef DEBUG_LOADBOARD
	SmcLoadBoardsConfig::getInstance().dumpTasks();
#endif //DEBUG_LOADBOARD
}



void SmcTaskSequencer::mergeLbReqTasks(wxArrayInt& arrLbTasks)
{
	SharedMemory::lock shmLock;

	wxArrayInt arrLbTaskInds;
	arrLbTaskInds.Alloc(m_arrTaskInds.GetCount());

	int iLbTask=0;
	int iTask = arrLbTasks[0];
	wxArrayInt arrPrevLbTaskParentGroups;
	wxArrayInt arrCurrLbTaskParentGroups;
	taskParentGroups(arrCurrLbTaskParentGroups, iTask);

	for(int i=0; i < m_arrTaskInds.GetCount();i++) {
		UTL_UDSTaskDesc* task = EV_CURTP->GetUDSGlobalTaskList()->GetTaskDesc(m_arrTaskInds[i]);
        iTask = m_arrTaskInds[i];
		if( isMandatory(task->GetAttributes()))
		{
			wxArrayInt arrMandTaskParentGroups;
			taskParentGroups(arrMandTaskParentGroups, iTask);

			if(FirstStartsWithSecond(arrPrevLbTaskParentGroups,arrMandTaskParentGroups) || 
					FirstStartsWithSecond(arrCurrLbTaskParentGroups,arrMandTaskParentGroups)){
				arrLbTaskInds.Add(m_arrTaskInds[i]);
				m_arrTaskMandLb[i]=true;
			}
		}
		else if (arrLbTasks[iLbTask]==m_arrTaskInds[i]) {
			arrLbTaskInds.Add(m_arrTaskInds[i]);
			if(iLbTask+1 < arrLbTasks.GetCount()) {
				iLbTask++;
				iTask = arrLbTasks[iLbTask];
				arrPrevLbTaskParentGroups = arrCurrLbTaskParentGroups;
				taskParentGroups(arrCurrLbTaskParentGroups, iTask);
			}
		}
	}

	arrLbTasks = arrLbTaskInds;
}

void SmcTaskSequencer::mergeLbOptTasks(wxArrayInt& arrLbTasks)
{
	SharedMemory::lock shmLock;

	wxArrayInt arrLbTaskInds;
	arrLbTaskInds.Alloc(m_arrTaskInds.GetCount());

    int iLbTask=0;
	int iTask = arrLbTasks[0];
	wxArrayInt arrPrevLbTaskParentGroups;
	wxArrayInt arrCurrLbTaskParentGroups;
	taskParentGroups(arrCurrLbTaskParentGroups, iTask);

	for(int i=0; i < m_arrTaskInds.GetCount();i++) {
		iTask = m_arrTaskInds[i];
		UTL_UDSTaskDesc* task = EV_CURTP->GetUDSGlobalTaskList()->GetTaskDesc(m_arrTaskInds[i]);
#ifdef DEBUG_LOADBOARD
		cerr << "i=" << i << " m_arrTaskInds[i]=" << m_arrTaskInds[i] << " iLbTask=" << iLbTask << " arrLbTasks[iLbTask]="<<arrLbTasks[iLbTask]<< endl;
#endif // DEBUG_LOADBOARD

		if( isMandatory(task->GetAttributes()) && m_arrTaskMandLb[i])
		{
			wxArrayInt arrMandTaskParentGroups;
			taskParentGroups(arrMandTaskParentGroups, iTask);

			if(FirstStartsWithSecond(arrPrevLbTaskParentGroups,arrMandTaskParentGroups) || 
					FirstStartsWithSecond(arrCurrLbTaskParentGroups,arrMandTaskParentGroups)){
				arrLbTaskInds.Add(m_arrTaskInds[i]);
			}
		}
		else if (arrLbTasks[iLbTask]==m_arrTaskInds[i]) {
			arrLbTaskInds.Add(m_arrTaskInds[i]);
			if(iLbTask+1 < arrLbTasks.GetCount()) {
				iLbTask++;
				iTask = arrLbTasks[iLbTask];
				arrPrevLbTaskParentGroups = arrCurrLbTaskParentGroups;
				taskParentGroups(arrCurrLbTaskParentGroups, iTask);
			}
		}
	}

	arrLbTasks = arrLbTaskInds;
}


void SmcTaskSequencer::lbOptMandatTasks(wxArrayInt& arrMandatTasks) const
{
	for(int i=0; i < m_arrTaskInds.GetCount();i++)
	{
		SharedMemory::lock shmLock;
		UTL_UDSTaskDesc* task = EV_CURTP->GetUDSGlobalTaskList()->GetTaskDesc(m_arrTaskInds[i]);
		if( isMandatory(task->GetAttributes()) && !m_arrTaskMandLb[i])
			arrMandatTasks.Add(m_arrTaskInds[i]);
	}
}

void SmcTaskSequencer::lbOptMandTasksCages(const wxArrayInt& arrMandatTasks)
{
	for(int i=0; i < arrMandatTasks.GetCount(); i++) {
		SharedMemory::lock shmLock;

		int iTaskInd = arrMandatTasks[i];
		UTL_UDSTaskDesc* pTask = EV_CURTP->GetUDSGlobalTaskList()->GetTaskDesc(iTaskInd);

		SmcLoadBoardsConfig::getInstance().lbOptMandTaskCages(iTaskInd, pTask->GetHardwareTypeStr());
	}
	SmcLoadBoardsConfig::getInstance().sortLbOptCages();
}

void SmcTaskSequencer::arrangeLbOptMandTasksByLb(const wxArrayInt& arrMandatTasks)
{
	lbOptMandTasksCages(arrMandatTasks);

	for(int i=0; i < arrMandatTasks.GetCount(); i++) {
		SharedMemory::lock shmLock;

		int iTaskInd = arrMandatTasks[i];
		UTL_UDSTaskDesc* pTask = EV_CURTP->GetUDSGlobalTaskList()->GetTaskDesc(iTaskInd);

		SmcLoadBoardsConfig::getInstance().addLbOptMandTask(iTaskInd, pTask->GetHardwareTypeStr());
	}

	mergeLbOptMandTasks();
}

void SmcTaskSequencer::mergeLbOptMandTasks()
{
	SharedMemory::lock shmLock;

	wxArrayInt arrLbTaskInds;
	arrLbTaskInds.Alloc(m_arrTaskInds.GetCount());

	wxArrayInt* arrLbTasks = SmcLoadBoardsConfig::getInstance().lbOptTasks(); 

	int iLbTask=0;

	for(int i=0; i < m_arrTaskInds.GetCount();i++) {
		UTL_UDSTaskDesc* task = EV_CURTP->GetUDSGlobalTaskList()->GetTaskDesc(m_arrTaskInds[i]);
		if( isMandatory(task->GetAttributes()) && !m_arrTaskMandLb[i]){
			arrLbTaskInds.Add(m_arrTaskInds[i]);
		}
		else if (arrLbTasks && iLbTask < arrLbTasks->GetCount() &&  (*arrLbTasks)[iLbTask]==m_arrTaskInds[i]) {
			arrLbTaskInds.Add(m_arrTaskInds[i]);
			iLbTask++;
		}
	}
	*arrLbTasks = arrLbTaskInds;
}

void SmcTaskSequencer::currLbCageGrpTasks()
{
	m_arrLbTaskInds = &(*m_parrSelThTasks)[m_currCageGrp]->m_arrTasks;

	setGlbOptConfigPin();

}

#ifdef UNUSED_SMC_CODE
void SmcTaskSequencer::dumpTaskList(const wxArrayInt& arrTaskInds)
{
	SharedMemory::lock shmLock;

	UTL_UDSGlobalTaskList *globalTaskList = EV_CURTP->GetUDSGlobalTaskList();
	int tasks = globalTaskList->GetNumberOfTaskDescs();
	cerr << "globalTaskList->GetNumberOfTaskDescs() : " <<  tasks << endl;

	for(int i=0; i < arrTaskInds.GetCount(); i++) {
		UTL_UDSTaskDesc* task = globalTaskList->GetTaskDesc(arrTaskInds[i]);
		if(task) {
			const char *taskTesterType = task->GetTesterType();
			if(SmcTesterConfig::getInstance().IsTesterExists(taskTesterType)){
				printf("Index : %d\n", task->GetTaskDescIndex());
				wxString InternalName(task->GetInternalName());
				wxString indent;
				indent.Append('\t', InternalName.Freq('.'));
				printf("%s %s\n", indent.c_str(), task->GetInternalName());
				printf("%s %s", indent.c_str(), isMandatory(task->GetAttributes()));
				printf("%s %s\n", indent.c_str(), task->GetLoadboards() ? task->GetLoadboards() : "");
				printf("\n");
			}
		}
	}
}
#endif // UNUSED_SMC_CODE

const char* SmcTaskSequencer::isMandatory(const char* attributes) 
{
	const static char* pchMandatory="Mandatory";
	return (attributes && strstr(attributes, pchMandatory)) ? pchMandatory : NULL;
}

const char* SmcTaskSequencer::isLoadboardDiag(const char* attributes) 
{
	const static char* pchLoadboardDiag="LoadboardDiag";
	return (attributes && strstr(attributes, pchLoadboardDiag)) ? pchLoadboardDiag : NULL;
}

void SmcTaskSequencer::taskParentGroups(wxArrayInt& arrGroups, int iTask) const
{
	arrGroups.Empty();
	SharedMemory::lock shmLock;
	while(iTask!=-1) 
	{
		UTL_UDSTaskDesc* task = EV_CURTP->GetUDSGlobalTaskList()->GetTaskDesc(iTask);
		const char* parentName = task->GetParent();

		if(strcmp(parentName, "Root")==0)
			break;
		else
		{
			iTask = EV_CURTP->GetUDSGlobalTaskList()->GetTaskDescIndex(parentName);
			arrGroups.Insert(iTask,0);
		}
	}
}

bool SmcTaskSequencer::FirstStartsWithSecond(const wxArrayInt& first, const wxArrayInt& second) const
{
	if(!second.GetCount())
		return true;
	else if(!first.GetCount() || second.GetCount() > first.GetCount()) 
		return false;

	int i=0;
	for(; i < second.GetCount() && first[i]==second[i]; i++); 
	return i >= second.GetCount();
}

