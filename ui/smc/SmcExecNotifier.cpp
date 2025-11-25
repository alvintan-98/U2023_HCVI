#include "SmcExecNotifier.h"
#include "SmcMainFrame.h"
#include "SmcTaskSequencer.h"


#include <TestProg.hxx>
using namespace UDS;

#ifdef __WXGTK__
// do some platform specific things... namely with X11 data structures
// so we can talk with enVision
#include <X11/Xlib.h>
extern Display *DisplayP; 
extern Window WindowID;
#endif

extern const char* GTL_error;
extern const char* GO_error;

#define TIME_OUT 1.0  // num seconds

bool in_editor_create = false;
#define XEVENT_CLIENT_DATA(x) ((window_notify_data_field *)&((x)->xclient.data))

// predicate returns true if the xevent in arg matches the xevent in event
extern "C" Bool predicate( Display * , XEvent *event, XPointer arg)
{
    Bool matches = False;
    if (arg && event)
    {
        GdkEventClient *event_to_match = (GdkEventClient*)arg;
        if (event->type == ClientMessage)
        {
           // Although  window_notify_data_field was originally defined to overlay onto the XEvent data area,
           // it turns out that GdkEventClient's have the same data area. So this works as is
            int16 message1 = XEVENT_CLIENT_DATA(event)->param1;
            int16 message2 = XEVENT_CLIENT_DATA(event)->param2;
            int16 message3 = XEVENT_CLIENT_DATA(event)->param3;
            int16 message4 = XEVENT_CLIENT_DATA(event)->param4;
            
            BaseSharedObjectPtr obj_ptr = XEVENT_CLIENT_DATA(event)->object_ptr;
            BaseSymbol *objPtr = (BaseSymbol *)obj_ptr.dref();  // 131474

            int16 message_to_match1 = GDK_EVENT_CLIENT_DATA(event_to_match)->param1;
            int16 message_to_match2 = GDK_EVENT_CLIENT_DATA(event_to_match)->param2;
            int16 message_to_match3 = GDK_EVENT_CLIENT_DATA(event_to_match)->param3;
            int16 message_to_match4 = GDK_EVENT_CLIENT_DATA(event_to_match)->param4;

            BaseSharedObjectPtr match_obj_ptr = GDK_EVENT_CLIENT_DATA(event_to_match)->object_ptr;
            BaseSymbol *matchPtr = (BaseSymbol *)match_obj_ptr.dref(); // 131474

             // 131474 so if this is the same object getting the message -- exclude new and deletes from this
            if(objPtr == matchPtr &&
               !(message1 == EV_TEST_PROG && (message2 == EV_OBJECT_NEW  ||  message2 == EV_OBJECT_DEL)))
            {
              matches = ((message_to_match1 == message1) && (message_to_match2 == message2) &&
                          (message_to_match3 == message3) && (message_to_match4 == message4) );  
#if 0
              if (matches)
              {
                wxString spam = wxString::Format(wxT("Predicate ptr1(%d) %s ptr2(%d)"), 
                                               (int)objPtr, matches?"matches" : "doesn't match", (int)matchPtr);
                wxLogMessage(spam);
              }
#endif
            }
            // we only want 1 queue event or global event -- 1 will do the same as many
            else if((message1 == EV_QUEUED_EVENTS && message_to_match1 == EV_QUEUED_EVENTS)
                    || (message1 == EV_GLOBAL_REFRESH && message_to_match1 == EV_GLOBAL_REFRESH)) 
            {
              matches = True;
#if 0
              wxString spam = wxString::Format(wxT("Predicate message(%d)"), message1);
              wxLogMessage(spam);
#endif
            }
        }            
    }
    return matches;
}

/** Called when gtk detects the event sent by signalDataToGUI(), in the end this
 * routine will call zmap routines to display data etc. */
gboolean dataEventCB(GtkWidget *widget, GdkEventClient *gdk_event, gpointer cb_data)
{
	if (gdk_event->type == GDK_CLIENT_EVENT && !in_editor_create) {
		static int ind = 0;
#ifdef DEBUG_UTLRT
		std::cerr << ind++ << std::endl;
#endif //DEBUG_UTLRT

		// Although  window_notify_data_field was originally defined to overlay onto the XEvent data area,
		// it turns out that GdkEventClient's have the same data area. So this works as is
		int16 message1 = GDK_EVENT_CLIENT_DATA(gdk_event)->param1;
		int16 message2 = GDK_EVENT_CLIENT_DATA(gdk_event)->param2;
		int16 message3 = GDK_EVENT_CLIENT_DATA(gdk_event)->param3;
		int16 message4 = GDK_EVENT_CLIENT_DATA(gdk_event)->param4;
		int16 message5 = GDK_EVENT_CLIENT_DATA(gdk_event)->param5;

		BaseSharedObjectPtr client_obj_ptr = GDK_EVENT_CLIENT_DATA(gdk_event)->object_ptr;
		BaseSymbol *objPtr = (BaseSymbol *)client_obj_ptr.dref();  // 131474

		// set a timer for how long we're going to look
		time_t start_time, current_time;
		start_time = current_time = time(NULL);

		// get the starting queue length
		int queue_len = QLength( DisplayP );
		int starting_queue_length = queue_len;

		// while there is something in the queue, and we haven't gone past the original queue
		// length, and we haven't expired the time out, and we're still pulling things out
		// then keep looking for matches
		while ( queue_len > 0 && starting_queue_length > 0 
				&& difftime(current_time, start_time) < TIME_OUT) {
			XEvent next_event;

			// XCheckIfEvent return true if we had a match in the queue -- false otherwise      
			if (XCheckIfEvent( DisplayP, &next_event, (*::predicate), (XPointer)gdk_event)) {
				starting_queue_length--; // remove one for the one we just pulled out
			} else {
				break; // there are no more matches so get on with it.
			}
			queue_len = QLength( DisplayP );
			current_time = time(NULL);
		} 

		SmcMainFrame *frame = (SmcMainFrame *)wxWindow::FindWindowById(SMCP_FRAME);
		if (frame) {
			static int cmr_id = 0;
#if 1
			wxString debugString = frame->print_client_message(cmr_id, objPtr, message1,message2,message3,message4,message5);
			if (!debugString.IsEmpty()) {
#ifdef DEBUG_UTLRT
				std::cerr << debugString.c_str() << std::endl;
				//return(FALSE);

#endif //DEBUG_UTLRT
				//printf("%s\n\n", debugString.c_str());
				//wxLogDebug(debugString);
				//wxLogMessage(debugString);
			}
#endif

//          if (message1 == EV_DISCONNECT) {
//              frame->SetOverlay(message2 == EV_BEGIN_ACTIONS);
//          }
//          if (message1 == EV_RESET) {  // 128222 add reset handling VG
//              //fyi message2 is the testprog number
//              frame->ResetStateMachine(message3);
//          }
//
			// so we have a clue of what is going on....
			if (message1 ==  EV_TEST_PROG && message2 == EV_START_OF_TEST) {
				//frame->SetTestProgramState(EV_CURTP->GetState());
//              frame->SetSyncState(EV_CURTP->GetState());
//              UnisonSetStatusText(wxT("Please wait. Testing in progress..."), USTATUS_FOREVER);
//              frame->GetDocManager()->UpdateMenu();
//              frame->GetDocManager()->UpdateToolbars();
			} else if (message1 ==  EV_TEST_PROG && message2 == EV_END_OF_TEST) {
				//fprintf(stderr, "message3 = %s, state  = %s\n", EV_Name_TP_State((EV_TESTPROGSTATE)message3), EV_Name_TP_State(EV_CURTP->GetState()));

				//frame->SetTestProgramState(EV_CURTP->GetState());
				if(EV_CURTP->GetState()==EV_TP_READY)
				{
					SmcExecNotifier::getInstance().CommandDoneNotify();
				}
//              frame->SetSyncState(EV_CURTP->GetState());
//              frame->GetDocManager()->UpdateMenu();
//              frame->GetDocManager()->UpdateToolbars();
//              frame->SetStatusText( "" );
			}
// 			else if (message1 ==  EV_TEST_PROG && message2 == EV_TP_NT_STARTLIBCOMPILE) {
//              frame->CompileDone(false); // it is false that we are done compiling
//
//              // update the state on the status bar if possible SPR 127885 MEM
//              frame->SetSyncState(EV_CURTP->GetState());
//              frame->startPulseTimer();
//              frame->GetDocManager()->UpdateMenu();
//              frame->GetDocManager()->UpdateToolbars();
//
//          } else if (message1 ==  EV_TEST_PROG && message2 == EV_TP_NT_ENDLIBCOMPILE) {
//              frame->CompileDone(true); // it is true that we are done compiling
//              // update the state on the status bar if possible SPR 127885 MEM
//              frame->SetSyncState(EV_CURTP->GetState());
//              frame->stopPulseTimer();
//
//              wxGauge* ga = (wxGauge*)wxWindow::FindWindowById(IDE_IDESTATUSGAUGE);
//              if (ga) ga->SetValue(0);
//
//              frame->GetDocManager()->UpdateMenu();
//              frame->GetDocManager()->UpdateToolbars();
//          }
//
//          // if this is a state message then update our state
			if (message1 == EV_TEST_PROG && message2 == EV_TP_NT_SHOW_STATE) {
				//frame->SetTestProgramState(EV_CURTP->GetState());
//              frame->SetSyncState(EV_CURTP->GetState());
//              // only do immediate state change when we need to do shut off
//              if (message3 != EV_TP_READY) docManager->UpdateAllViews((wxObject*)ewVIEW_REASON_SHOW_STATE);
			}
//
//          // if this is any message OTHER THAN a state message indicating we're not ready, then cache it
//          if (message1 != EV_TEST_PROG || message2 != EV_TP_NT_SHOW_STATE || message3 != EV_TP_READY) {
//              ClientMessageRecord* record = new ClientMessageRecord(cmr_id,objPtr, message1, message2, message3, message4, message5);
//              if (!CompareLastRecord(record)) {
//                  // try not to duplicate the last message
//                  clientMessages.push_back(record);
//
//                  // 131474 added a new list that holds all of the delete records that need to be handled.
//                  // in OnIdle, we'll call ProcessClientRecord to see if the current record's pointer is in
//                  // this list. Records that are not delete events and appear in the delete list, do not get
//                  // handled -- they are ignored.
//                  if (message1 == EV_TEST_PROG && message2 == EV_OBJECT_DEL) {
//                      ClientMessageRecord* drec = new ClientMessageRecord(cmr_id,objPtr, message1, message2, message3, message4, message5);
//                      destroyMessages.push_back(drec);
//                  }
//              } else {
//                  // 131474
//                  if (frame->GetClientMessageDebug() & EWDV_DEBUG_01) {
//                      wxLogMessage("pruned %d ---------------------------------------------------------------------------------", cmr_id-1);
//                  }
//                  delete record;
//              }
//
//              cmr_id++;  // 131474 moved here so that the delete record can have the same id in both the delete list
//                         // and the clientmessage list.
//          }
//
//          //docManager->OnClientMessage((void*)objPtr, message1, message2, message3, message4, message5);
		}
	}
	return(FALSE);
}


//===========================================================================
//       SmcExecNotifier
//===========================================================================

SmcExecNotifier::SmcExecNotifier():
	m_command(GTL_NA),
	m_currTask(-1)
{
	m_pMainFrame = (SmcMainFrame *)wxWindow::FindWindowById(SMCP_FRAME);
}

// Destructor implementation
SmcExecNotifier::~SmcExecNotifier()
{
}

SmcExecNotifier& SmcExecNotifier::getInstance()
{
	static SmcExecNotifier pInstance ;
	return pInstance;
}

void SmcExecNotifier::CommunicationFaild()
{
	m_command = GTL_NA;
	wxMessageBox("RPC error or state error with communications!","Communication error:",wxOK | wxICON_ERROR,m_pMainFrame);
	// cerr << "Communication error:" << endl;
	// cerr << RPC_error << endl;
	::wxExit();
}

void SmcExecNotifier::ExecuteTask(int index)
{
	assert(m_command==GTL_NA);

	SharedMemory::lock shmLock;

#if defined(DEBUG_UTLRT) || defined(DEBUG_EVENT_NOTIFICATION) 
	cerr << "SmcExecNotifier::ExecuteTask(): index = "<<  index  << " InternalName: "<< EV_CURTP->GetUDSGlobalTaskList()->GetTaskDesc(index)->GetInternalName() << endl;
#endif //DEBUG_UTLRT || DEBUG_EVENT_NOTIFICATION

	gettimeofday(&m_taskStart, NULL);

	if(!EV_CURTP->GetUDSGlobalTaskList()->ExecuteTask(index))
	{
		CommunicationFaild();
		return;
	}

#ifdef SIMULATE_PDB_WRITE
	static int taskIndex;
	taskIndex = index;
	SmcPdbClient::getInstance().createThread(SmcPdbClient::getInstance().simulatePdbWr, (void*)taskIndex);
#endif //SIMULATE_PDB_WRITE

	m_command = GTL_EXECUTE_TASK;
	return;
}

void SmcExecNotifier::InitializeTasks(const wxArrayInt& arrTaskInds)
{
	assert(arrTaskInds.GetCount() && m_command==GTL_NA);

	m_arrTaskInds = arrTaskInds;
	m_currTask = 0;

	if(!InitializeTask(m_arrTaskInds[m_currTask])){
		m_command = GTL_NA;
		m_currTask = -1;
	}
}

bool SmcExecNotifier::InitializeTask(int index)
{
	assert(m_currTask <= 0 ? m_command==GTL_NA : (m_command==GTL_INITIALIZE_TASK && m_currTask < m_arrTaskInds.GetCount()));

	SharedMemory::lock shmLock;

#ifdef DEBUG_UTLRT
	std::cerr << "SmcExecNotifier::InitializeTask(): index = "<<  index << std::endl;
	std::cerr << "                      task internal name = "<<  EV_CURTP->GetUDSGlobalTaskList()->GetTaskDesc(index)->GetInternalName() << std::endl;
#endif //DEBUG_UTLRT

	if(!EV_CURTP->GetUDSGlobalTaskList()->Initialize(index))
	{
		CommunicationFaild();
		return false;
	}
	m_command = GTL_INITIALIZE_TASK;
	return true;
}

bool SmcExecNotifier::UpdateTasks()
{
#ifdef DEBUG_UTLRT
	std::cerr << "SmcExecNotifier::UpdateTasks()"<<  std::endl;
#endif //DEBUG_UTLRT

	assert(m_arrTaskInds.GetCount() && m_command==GTL_SET_USER_ROLE);

	m_command = GTL_NA;
	m_currTask = 0;

	if(!UpdateTask(m_arrTaskInds[m_currTask])) {
		m_command = GTL_NA;
		m_currTask = -1;
		return false;
	}
	return true;
}


bool SmcExecNotifier::UpdateTask(int index)
{
	assert(m_currTask <= 0 ? m_command==GTL_NA : (m_command==GTL_UPDATE_TASK && m_currTask < m_arrTaskInds.GetCount()));
#ifdef DEBUG_UTLRT
	std::cerr << "SmcExecNotifier::UpdateTask(): index = "<<  index << std::endl;
#endif //DEBUG_UTLRT

	SharedMemory::lock shmLock;

	if(!EV_CURTP->GetUDSGlobalTaskList()->Update(index))
	{
		CommunicationFaild();
		return false;
	}
	m_command = GTL_UPDATE_TASK;
	return true;
}

void SmcExecNotifier::ExecuteAction(int index)
{
	assert(m_command==GTL_NA );
#ifdef DEBUG_UTLRT
	std::cerr << "SmcExecNotifier::ExecuteAction(): index = "<<  index << std::endl;
#endif //DEBUG_UTLRT

	SharedMemory::lock shmLock;

	if(!EV_CURTP->GetUDSGlobalTaskList()->ExecuteAction(index))
	{
		CommunicationFaild();
		return;
	}
	m_command = GTL_EXECUTE_ACTION;
	return;
}


void SmcExecNotifier::CommandDoneNotify()
{
#ifdef DEBUG_UTLRT
	std::cerr << "SmcExecNotifier::CommandDoneNotify()"<<  std::endl;
#endif //DEBUG_UTLRT
	int iTaskCnt = m_arrTaskInds.GetCount();

	switch (m_command) {
	case GTL_EXECUTE_TASK:
		m_command = GTL_NA;
#ifdef SIMULATE_PDB_WRITE
		pthread_join(SmcPdbClient::getInstance().m_wrThread, NULL);
#endif //SIMULATE_PDB_WRITE

		gettimeofday(&m_taskEnd, NULL);
		SmcTaskSequencer::getInstance().endTask();
		break;
	case GTL_INITIALIZE_TASK:
		if(m_currTask == -1 || m_currTask+1 >= iTaskCnt) {
			m_command = GTL_NA;
			m_currTask = -1;
            m_pMainFrame->SmcCmdDone();
		}
		else
		{
			if(!InitializeTask(m_arrTaskInds[++m_currTask])) {
				m_arrTaskInds.RemoveAt(m_currTask, iTaskCnt-m_currTask);
				m_command = GTL_NA;
				m_currTask = -1;
                m_pMainFrame->SmcCmdDone();
			}
		}
		break;
	case GTL_UPDATE_TASK:
		if(m_currTask == -1 || ++m_currTask >= iTaskCnt) {
			m_command = GTL_NA;
			m_currTask = -1;
			m_pMainFrame->SmcCmdDone();
		}
		else
		{
			if(!UpdateTask(m_arrTaskInds[m_currTask])) {
				m_command = GTL_NA;
				m_currTask = -1;
                m_pMainFrame->SmcCmdDone();
			}
		}
		break;
	case GTL_EXECUTE_ACTION:
		m_command = GTL_NA;
		m_pMainFrame->SmcCmdDone();
        break;
	case GTL_SET_USER_ROLE:
		{
			ResetTasksCharParams();
			if (m_arrTaskInds.GetCount()){ 
				UpdateTasks();
				return;
			}

			m_command = GTL_NA;
			m_currTask = -1;
			m_pMainFrame->SmcCmdDone();
		}
        break;
	default:
		//assert(false);
		break;
	}
}

void SmcExecNotifier::SetUserRole(int diagRoles)
{
	SharedMemory::lock shmLock;

	EV_CURTP->GetUDSGlobalOptions()->SetUserRole((DiagRoles)diagRoles);
	m_command = GTL_SET_USER_ROLE;
#ifdef DEBUG_UTLRT
	std::cerr << "SmcExecNotifier::SetUserRole(): role = "<<  diagRoles << std::endl;
#endif //DEBUG_UTLRT
}

void SmcExecNotifier::ResetTasksCharParams()
{
    // reset characterization parameters to default values
	m_arrTaskInds.Empty();
	SharedMemory::lock shmLock;

	UDS::UTL_UDSGlobalTaskList *globalTaskList = EV_CURTP->GetUDSGlobalTaskList();
	for (int j = 0; j < globalTaskList->GetNumberOfTaskDescs(); ++j)
	{
		UDS::UTL_UDSTaskDesc* task = globalTaskList->GetTaskDesc(j/*iTaskNdx*/);
		if (task)
		{
			const char *taskTesterType = task->GetTesterType();
			if(SmcTesterConfig::getInstance().IsTesterExists(taskTesterType)){
				for (int i = 0; i < task->GetNumberOfTaskChars(); ++i)
				{
					const char* charName;
					UDS::DataType dType;
					task->GetTaskCharacterization(i, charName, dType);
					task->ResetTaskCharacterization(charName);
				}
				if(task->GetNumberOfTaskChars()) 
					m_arrTaskInds.Add(task->GetTaskDescIndex());
			}
		}
	}
}

void SmcExecNotifier::GetTaskExecInterval(struct timeval& interval)
{
	interval.tv_sec = m_taskEnd.tv_sec - m_taskStart.tv_sec ;
	interval.tv_usec= m_taskEnd.tv_usec - m_taskStart.tv_usec;
	
	if(interval.tv_usec<0)
	{
		interval.tv_usec+=1000000;
		interval.tv_sec -=1;
	}
}

