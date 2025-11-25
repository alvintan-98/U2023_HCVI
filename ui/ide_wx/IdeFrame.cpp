//
// Copyright (C) Trillium A Division of LTX 2007
//               ALL RIGHTS RESERVED
//
// Author: Val  Greene
// Module: IdeFrame.cpp
// Created: Feb 26, 2007
// Description:
//  main window for the ide
//

#include "EWDocView.h"
#include <mutex>
#define PULSE_INTERVAL 62
#include "lsp/LSPInterface.h"

#ifndef UNISON_FRAMEWORK_H
#include <UnisonFramework.h>
#endif

#ifndef IDEAPPLICATION_H
#include "IdeApplication.h"
#endif

#ifndef MULTILINETEXTDIALOG_H
#include "MultilineTextDialog.h"
#endif

#ifndef GLOBAL_PATHS_H
#include <GlobalPathEditor.h>
#endif

#ifndef SUPPORT_DLOGS_H
  #include <SupportDlogs.h>
#endif

#ifndef IDEHTMLEDITOR_H
#include "IdeHtmlEditor.h"
#endif

#ifndef APPLIBEDITOR_H
#include "AppLibEditor.h"
#endif
#ifndef FUNCCALLEDITOR_H
#include "FuncEditor.h"
#endif

#ifndef WAFERDESCRIPTOREDITOR_H
#include "WaferDescriptorEditor.h"
#endif

#ifndef BINEDITOR_H
#include "BinEditor.h"
#endif

#ifndef CTEST_EDITOR_H
#include "CTestEditor.h"
#endif

#ifndef IDECOMPILESERVICE_H
#include "IdeCompileService.h"
#endif

#ifndef IDEBROWSERSERVICEH
#include "IdeBrowserService.h"
#endif

#ifndef IDEDOCUMENTDISPLAY_H
#include "IdeDocumentDisplay.h"
#endif

#include "IdeProcess.h"
#include "ExportDialog.h"
#include "RemoteDebugDialog.h"
#include "TestMethodSpecificationDialog.h"
#include "include/dev/ToolManager.h"
#include <iostream>

#include <IdeNewFile.h>
#ifndef _WX_AUI_H_
#include <wx/aui/aui.h>
#endif

#ifndef _WX_DOCKINFO_H_
#include <wx/aui/dockinfo.h>
#endif

#include "PrivacyFlagEditor.h"
#include <wx/ffile.h>
#include <wx/dirctrl.h>
#include <hpdf.h>
#include <wx/textdlg.h>

#include "crash_handler/CrashHandler.h"
#include <string>

#include "encryption/EncryptionInterface.h"
#include "4gl/privacy_wrappers/IsDisplayAccessAllowed.h"
#include "stgcore_browser_support/browser_support.h"

#include "DeviceSetupEditor.h"

using namespace LTXC::GUI;
using namespace stgcore;

std::vector<ToolManager::LaunchPoint> mylaunchpoints;
ToolManager::LaunchPoint myCharToolLaunchPoint("","","","","");
// In Centos 6 GLIBC has its own implementation of sockets
// which leads to name conflict with wx' GSocket class.
// Based on wx forums recommendations we undef GSocket
// for Centos 6 only
#define GSocket GlibGSocket
#include <wx/socket.h>
#undef GSocket

#include <wx/thread.h>
#include <ev_signal.hxx>
#include <evx_commands.hxx>
//#include <ewWxSocketStream.h>
#include <boost/filesystem.hpp>
#include <boost/system/error_code.hpp>
#include <future>

//2-8-10 to register for control notifies, to get reset notifications
#ifndef WNID_HXX
#include <wnid.hxx>
#endif
#ifndef LIMITTABLEEDITOR_H
#include "LimitTableEditor.h"
#endif
#ifndef FM_TOOL_HELP_H
#include <fm_tool_help.h>
#endif
#ifndef _motif_common_hxx_
#include <motif_common.hxx>
#endif

#include <Xm/ScrollBar.h>
#include <Xm/AtomMgr.h>
#include <stdlib.h>
#include <X11/Xlib.h>
#include <stdio.h>
#include <Xm/Xm.h>
//#include "../gp/lib/GpSharedObjects.h"
#include "AppLibData.h"

// SPR 162503

extern "C"
{
void tool_sig_handler( int sig, int code=0, sigcontext *scp=NULL, char *addr=NULL );
}
bool g_exiting_with_debugger = false; // this turns true if we exit and there is a debugger document open.
                                      // this will be fixed at a future time when we have better control
                                      // of the debugger.
void make_menu_editor_dialog(IdeFrame *parent ); // in IdeFrameMenus.cpp
extern void make_version_dialog(IdeFrame *parent); // in SupportDialogs.cpp
extern ev_SiteNumber getSiteNumber() ;


bool global_is_exiting = false; // set in  ~IdeFrame
bool hasGlobalRefresh = false;
EV_Comm_Container *commholder = NULL;
EV_Comm *parent_comm = NULL;
EV_Comm *spec_comm = NULL;
EV_Comm *levels_comm = NULL;
EV_Comm *pstate_comm = NULL;

// 146644 MEM 02-12-2013 for UDIG removed wft_comm
// 146644 MEM 02-12-2013 for UDIG removed pseq_comm

EV_Comm *device_comm = NULL;
// 146644 MEM 02-12-2013 removed econtext_comm;
EV_Comm *axis_comm = NULL;
EV_Comm *flow_comm = NULL;
EV_Comm *expr_comm = NULL;
EV_Comm *bit_comm = NULL;
EV_Comm *mem_comm = NULL;
EV_Comm *bin_comm = NULL;
EV_Comm *margin_comm = NULL;
EV_Comm *pattern_comm = NULL;
EV_Comm *wfc_comm = NULL;
EV_Comm *log_comm = NULL;
EV_Comm *plot_comm  = NULL;
// 146644 MEM 02-12-2013  removed hdw_comm
EV_Comm *wafer_comm = NULL;
EV_Comm *pdg_comm = NULL;
EV_Comm *gdt_comm = NULL;
EV_Comm *psetup_comm = NULL; // psetup, timeset, synctable, aliasmap and 146644 MEM 02-12-2013 for UDIG waveformTable
EV_Comm *bp_comm = NULL;

wxString traceSetOffXPM = tr_find_file ( getenv("BITMAP_PATH"), "TraceOff.xpm" );
wxString traceSetOnXPM = tr_find_file ( getenv("BITMAP_PATH"), "TraceOn.xpm" );

// 144566 MEM adding a global is_compiling flag that is available
// in dataEventCB
bool b_is_compiling = false;

//131548 id-controlname database
std::map<signed int, std::string> m_idcontrols;

extern Display *DisplayP;
#define TIME_OUT 1.0  // num seconds
#define XEVENT_CLIENT_DATA(x) ((window_notify_data_field *)&((x)->xclient.data))

// Although  window_notify_data_field was originally defined to overlay onto the XEvent data area,
// it turns out that GdkEventClient's have the same data area. So this works as is
#define GDK_EVENT_CLIENT_DATA(x) ((window_notify_data_field *)&((x)->data))

DECLARE_EVENT_TYPE(EVT_INDEXING_EVENT, -1);
DEFINE_EVENT_TYPE(EVT_INDEXING_EVENT);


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




extern const char * UnisonTPNotifyAction(EV_TP_NOTIFY_TY nt_notify);

/** SPR 127885 MEM
*   synchronize the clientmessage between the tool and the system this state
*   may or may not be shown in the status bar depending upon whether the the
*   status bar is locked to a debugger state.
*/
void IdeFrame::SetSyncState(int state)
{
  m_sync_state = state;// SPR 127885 MEM
  IdeStatusBar* sob = (IdeStatusBar*) wxWindow::FindWindowById(IDE_IDESTATUSBAR);
  if(sob)
  {
    sob->SetTestProgramState(state);
  }
}

// 146644 MEM 02-19-2013 Set the stored time that the debugger started
void IdeFrame::SetDebugConnectionTime()
{
  m_debugger_start_time = wxDateTime::UNow();
 // wxString the_time = wxString::Format( "in SetDebugConnectionTime m_debugger_start_time: %s ", m_debugger_start_time.FormatTime().c_str());
 // wxLogMessage(the_time);
}

// 146644 MEM 02-19-2013 Returns true if the debugger was started less than
// the passed in number of milliseconds. returns false otherwise
bool IdeFrame::AssumeConnectionError(int less_than_ms)
{
  wxDateTime current_time = wxDateTime::UNow();

  wxTimeSpan tspan = current_time.Subtract(m_debugger_start_time);
 // wxString the_time = wxString::Format( "in AssumeConnectionError current_time: %s diff is: %d", current_time.FormatTime().c_str(), tspan.GetMilliseconds().GetLo());
//  wxLogMessage(the_time);

  // make sure that we are just a few milliseconds
  return (tspan.GetMilliseconds().GetHi() < 1 && tspan.GetMilliseconds().GetLo() < less_than_ms);
}
BaseSymbol* IdeFrame::ConvertClientMessageObjPtr(int16 message1, BaseSymbol * client_obj_ptr)
{
  switch (message1)
  {
    case EV_CHANGE:
    {
      EV_Comm * parentComm = GetParentComm();
      SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
      if ( parentComm != NULL && tryShmLock ) // is the semaphore avaliable?
      {
        BaseSymbol *entree = (BaseSymbol *)parentComm->get_object_ptr();
        if ( entree && entree->GetType() == EV_FLOWNODE )
        {
           EVO_FlowNode *flow_node = (EVO_FlowNode*)entree; // this cast should always succeed.
           BaseSymbol *exo = flow_node->GetExecuteObj();
           return exo;
        }
        return NULL;
      }
    }
    break;

    case EV_CURSOR_CHANGE:
      return NULL; // we don't worry what object is done spawning.
      break;
  }
  return client_obj_ptr;
}


wxString IdeFrame::print_client_message(time_t timestamp, BaseSymbol * client_obj_ptr, int16 message1, int16 message2,
							            int16 message3, int16 message4, int16 message5)
{
  wxString outputString;

  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  bool canSemaphore = tryShmLock;
  ev_type objType = EV_NOTHING;
  BaseSymbol *objPtr = ConvertClientMessageObjPtr(message1, client_obj_ptr);
  wxString objectString = wxString::Format(wxT("Ptr:(%tu)"), (uintptr_t)objPtr);   // 131474 fixed so we can see pointer value

   // 131474 part of the change to see the pointer
  if(!tryShmLock)
  {
    objectString += wxT(" No Semaphore ");
  }
  else if(objPtr && tryShmLock)
  {
    if(message2 == EV_OBJECT_DEL)
    {
      objectString += wxT(" obsolete object ");
    }
    else if(message2 == EV_GLOBAL_REFRESH)
    {
       objectString += wxT(" invalid object ");
     }
    else
    {
      SharedMemory::lock shmLock;
      if ((void *)objPtr == (void *)EV_CURTP)
          objectString += "EV_CURTP";
      else
      {
          objType = objPtr->GetType();
          objectString += wxString::Format(" %s:%s", EV_Name_ev_action(objType), objPtr->GetName()?objPtr->GetName() : "No Name");
      }
    }
  }

  if(message1 == EV_TEST_PROG)
  {
    wxString msgString2 = UnisonTPNotifyAction((EV_TP_NOTIFY_TY)message2);
    if(msgString2.IsEmpty())
    {
      msgString2 = EV_Name_ev_action(message2);
    }
    wxString msgString3 = EV_Name_TP_State((EV_TESTPROGSTATE)message3);

    if(message2 != EV_OBJECT_NEW)
    {
      outputString = wxString::Format(wxT("%lu: message1(%d)=%s on %s message2(%d)=%s message3(%d)=%s  message4=%d  message5=%d  %s"),
               timestamp,message1, EV_Name_ev_action(message1),
               objectString.IsEmpty() ? "unknown" : objectString.c_str(),
               message2, msgString2.IsEmpty() ? "unknown" : msgString2.c_str(),
               message3, msgString3.IsEmpty() ? "unknown" : msgString3.c_str(),
               message4, message5,
               canSemaphore?"SEM" : "NO_SEM");
    }
    else
    {
      outputString = wxString::Format(wxT("%lu: message1(%d)=%s message2(%d)=%s on %s  message3(%d) message4=%d  message5=%d  %s"),
                timestamp,message1, EV_Name_ev_action(message1),
                message2, msgString2.IsEmpty() ? "unknown" : msgString2.c_str(),
                objectString.IsEmpty() ? "unknown" : objectString.c_str(),
                message3, message4, message5,
               canSemaphore?"SEM" : "NO_SEM");
    }
  }
  else
  {
    if(message1 == EV_INTERTOOL)
    {
      outputString = wxString::Format(wxT("%lu: message1(%d)=%s  message2(%d)  on %s  message3(%d)  message4=%d  message5=%d  %s"),
                timestamp,message1, EV_Name_ev_action(message1), message2, objectString.c_str(), message3,message4, message5,
               canSemaphore?"SEM" : "NO_SEM");
    }
    else
    {
       outputString = wxString::Format(wxT("%lu: message1(%d)=%s  on %s  message2(%d)  message3(%d)  message4=%d  message5=%d  %s"),
         timestamp,message1, EV_Name_ev_action(message1), objectString.c_str() , message2, message3, message4, message5,canSemaphore?"SEM" : "NO_SEM");
    }
  }
  return outputString;
}
bool CompareLastRecord(ClientMessageRecord * record)
{
  if(clientMessages.empty()){return false;}

  ClientMessageRecord * lastRecord = clientMessages.back();
  return lastRecord->Matches(record);
}



/** Called when gtk detects the event sent by signalDataToGUI(), in the end this
 * routine will call zmap routines to display data etc. */
gboolean dataEventCB(GtkWidget *widget, GdkEventClient *gdk_event, gpointer cb_data)
{
  static bool bStopListening = false; // used to stop listening to client messages

  if(global_is_exiting)
  {
    //were done exiting the program. no more precessing of messages
    return (true);
  }
	if(gdk_event->type == GDK_CLIENT_EVENT )
	{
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
            && difftime(current_time, start_time) < TIME_OUT)
    {
        XEvent next_event;

        // XCheckIfEvent return true if we had a match in the queue -- false otherwise
        if (XCheckIfEvent( DisplayP, &next_event, (*::predicate), (XPointer)gdk_event))
        {
            starting_queue_length--; // remove one for the one we just pulled out
        }
        else
        {
            break; // there are no more matches so get on with it.
        }
        queue_len = QLength( DisplayP );
        current_time = time(NULL);
    }

		IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
		if(frame)
		{
            if(message1 == EV_QUIT)
            {
                // This will unwind the stack back up to wxEntry and close with a -1 return value
                // This cleans up by closing the IdeFrame
                // Since we're closing in an abnormal way, this is OK
                stgcore::CommUtils::CrashHandler::getInstance()->addAction("TestTool - throw ShutdownAppException");
                throw ShutdownAppException();
            }

      static int cmr_id = 0;
			ewDocManager * docManager  = frame->GetDocManager();
      if (frame->GetClientMessageDebug() & EWDV_DEBUG_01) // 131474
      {
        wxString debugString = frame->print_client_message(cmr_id, objPtr, message1,message2,message3,message4,message5);
        if(!debugString.IsEmpty())
        {
          wxLogMessage(debugString);
        }
      }

     if((message1 == EV_INTERTOOL && message2== UNO_TestGroup::INHERIT_COMPLETED && bStopListening)
         || (message1 == EV_TEST_PROG && message2 == EV_TP_NT_ENDBATCH && bStopListening)) // 146032 04-15-2013 MEM time to start listening
      {
        bStopListening = false;  // start listening and queuing the messages

		// 152294 2014-03-05 MEM Protect the QuitDocuments with a grab for the semaphore. Otherwise,
		// we are closing ALL open object documents not just those no longer valid. If we can't call
		// this now, we'll call it in OnTimer when we look at the client message queue
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
		if(tryShmLock ) // is the semaphore avaliable?
		{
		  docManager->QuitDocuments(); // 151100 2014-02-10 MEM close any documents that are no longer valid
		}
      }
      else if(message1 == EV_INTERTOOL && message2== UNO_TestGroup::INHERIT_STARTED)
      {
        bStopListening = true;
        return (true);
      }
      else if (message2 == EV_INTERTOOL && message3 == EV_TP_NT_DEBUG_LOG)
      {
        frame->UpdateDebugLogIcon();
        return true;
      }
      else if(message1 == EV_TEST_PROG && message2 == EV_TP_NT_STARTBATCH) // 146032 04-15-2013 MEM time to stop listening so don't queue
      {
        bStopListening = true;
      }
      // for some reason we are not supposed to listen to messages during this time.
      // this is different from stop queuing. Here, we don't even queue them
      if(bStopListening)
      {
		// 151100 2014-02-10 MEM Moved the QuitDocuments up earlier so they will be closed  before we start listening again.
        return (true);
      }

      if(message1 == EV_DISCONNECT)
      {
        frame->SetOverlay(message2 == EV_BEGIN_ACTIONS);
      }
      if (message1 == EV_RESET)  // 128222 add reset handling VG
      {
	  //fyi message2 is the testprog number
	  frame->ResetStateMachine(message3);
      }

      // so we have a clue of what is going on....
      if(message1 ==  EV_TEST_PROG && message2 == EV_START_OF_TEST)
      {
        RFFocusFrequencyDlg *fffDlg = frame->GetFocusFreqDialog();
        if (fffDlg) {
           fffDlg->UpdateStartTest();
        }

        // To collect DSP frequencies
        RFDspFrequencyDlg *dspDlg = frame->GetDspFreqDialog();
        if (dspDlg)
           dspDlg->UpdateStartTest();

        // update the state on the status bar if possible SPR 127885 MEM
        frame->SetSyncState(EV_CURTP->GetState());
        UnisonSetStatusText(wxT("Please wait. Testing in progress..."), USTATUS_FOREVER);
        frame->GetDocManager()->UpdateMenu();
        frame->GetDocManager()->UpdateToolbars();
      }
      else if(message1 ==  EV_TEST_PROG && message2 == EV_END_OF_TEST)
      {
        // NOTE -- for some reason this gets called TWICE at the end of test

        frame->SetStatusText( "" );   // 135815 MEM 2012-07-20
        RFFocusFrequencyDlg *fffDlg = frame->GetFocusFreqDialog();
        if (fffDlg) {
           fffDlg->UpdateAfterTestDone();
        }

        RFDspFrequencyDlg *dspDlg = frame->GetDspFreqDialog();
        if (dspDlg)
           dspDlg->UpdateAfterTestDone();

	// update for syntax mode plots
	DARequestQueue::ClearPendingRequests(); // wipe out all pending requests
	new DASyntaxModeGetRequest (frame);     // syntax mode request, the response handler will delete
	DAHandle::RequestAllData();             // update variable data for data analysis tool

        // update the state on the status bar if possible SPR 127885 MEM
        frame->SetSyncState(EV_CURTP->GetState());
        frame->GetDocManager()->UpdateMenu();
        frame->GetDocManager()->UpdateToolbars();
        frame->SetStatusText( "" );
      }
      else if(message1 ==  EV_TEST_PROG && message2 == EV_TP_NT_STARTLIBCOMPILE)
      {
        frame->CompileDone(false); // it is false that we are done compiling

        // update the state on the status bar if possible SPR 127885 MEM
        frame->SetSyncState(EV_CURTP->GetState());
        frame->startPulseTimer();
        frame->GetDocManager()->UpdateMenu();
        frame->GetDocManager()->UpdateToolbars();

        // 144566 MEM 09-17-2012 - this is here before we recheck the message.
        // done separately sos things get updated when and how they should
        if(frame->GetClientMessageDebug() & EWDV_DEBUG_08 && !b_is_compiling)
        {
          wxLogMessage(wxT("Recieved EV_TEST_PROG EV_TP_NT_STARTLIBCOMPILE"));
        }
      }
      else if(message1 ==  EV_TEST_PROG && message2 == EV_TP_NT_ENDLIBCOMPILE)
      {
        // 144566 MEM 09-17-2012 we pretty much shut up when we're compiling. But, when it's done, make sure to add
        // EV_TP_NT_ENDLIBCOMPILE record so all documents can process as necessary
        b_is_compiling = false;

        frame->CompileDone(true); // it is true that we are done compiling
        // update the state on the status bar if possible SPR 127885 MEM
        frame->SetSyncState(EV_CURTP->GetState());
        frame->stopPulseTimer();

        wxGauge* ga = (wxGauge*)wxWindow::FindWindowById(IDE_IDESTATUSGAUGE);
        if (ga) ga->SetValue(0);

        frame->GetDocManager()->UpdateMenu();
        frame->GetDocManager()->UpdateToolbars();

        // although the applib documents don't do anything specific for compile complete,
        // we need this to kick any open AppLib and the browsers
        // this lets the rest of the system ignore this message if they don't care
        docManager->UpdateAllViews((wxObject*)exVIEW_REASON_COMPILE_STATUS);
      }
      else if (message1 == EV_TEST_PROG && message2 == EV_TP_NT_STARTSUBFLOWDESTROY)
      {
        frame->StartDeleteSubFlow();
      }

      // if this is a state message then update our state
      if(message1 == EV_TEST_PROG && (message2 == EV_TP_NT_SHOW_STATE || message2 == EV_TP_NT_TRIG))
      {
        frame->SetSyncState(EV_CURTP->GetState());
        if (EV_CURTP->GetState() == EV_TP_BREAK)
        {
            DARequestQueue::ClearPendingRequests(); // wipe out all pending requests
            new DASyntaxModeGetRequest (frame);     // syntax mode request, the response handler will delete
            DAHandle::RequestAllData();             // update variable data for data analysis tool
        }

        // only do immediate state change when we need to do shut off
        if (message3 != EV_TP_READY) docManager->UpdateAllViews((wxObject*)ewVIEW_REASON_SHOW_STATE);
        return true;  // 135815 MEM 2012-07-20 - don't put it into the records
      }

      // if this is any message OTHER THAN a state message indicating we're not ready, then cache it
      // also, don't cache EV_RESETs. We've already done everything
      if(message1 != EV_TEST_PROG || message2 != EV_TP_NT_SHOW_STATE || message3 != EV_TP_READY
         || message1 != EV_RESET)
      {
        // 144566 MEM 09-17-2012 don't put messages into the queue.
        if(b_is_compiling || (message1 == EV_TEST_PROG && message2 == EV_TP_NT_STARTLIBCOMPILE))
        {
          b_is_compiling = true;
          return(true);
        }

        ClientMessageRecord* record = new ClientMessageRecord(cmr_id,objPtr, message1, message2, message3, message4, message5);
        if(!CompareLastRecord(record))
        {

          // I want to treat EV_END_OF_TEST and EV_GLOBAL_REFRESH the same
          if((message1 != EV_GLOBAL_REFRESH && (message1 == EV_TEST_PROG && message2 != EV_END_OF_TEST))
               || !hasGlobalRefresh)
          {
            if(message1 == EV_TEST_PROG && message2 == EV_END_OF_TEST)
            {
              // 135815 MEM 2012-07-20 We really need to react to Global Refresh which is paired with
              // the END_OF_TEST
              record->SetMessage1(EV_GLOBAL_REFRESH);
              record->SetMessage2(0);
            }
            // try not to duplicate the last message
            clientMessages.push_back(record);
          }

          if(message1 == EV_GLOBAL_REFRESH || (message1 == EV_TEST_PROG && message2 == EV_END_OF_TEST))
          {
            if(hasGlobalRefresh && record != nullptr)
            {
              delete record;
            }
            hasGlobalRefresh = true; // 135815 MEM 2012-07-20 This gets set in the OnTimer when we
                                     //                       actually process the record
          }

          // 131474 added a new list that holds all of the delete records that need to be handled.
          // in OnTimer, we'll call ProcessClientRecord to see if the current record's pointer is in
          // this list. Records that are not delete events and appear in the delete list, do not get
          // handled -- they are ignored.
          if(message1 == EV_TEST_PROG && message2 == EV_OBJECT_DEL)
          {
            ClientMessageRecord* drec = new ClientMessageRecord(cmr_id,objPtr, message1, message2, message3, message4, message5);
            destroyMessages.push_back(drec);
          }
        }
        else
        {
           // 131474
          if (frame->GetClientMessageDebug() & EWDV_DEBUG_01)
          {
            wxLogMessage("pruned %d ---------------------------------------------------------------------------------", cmr_id-1);
          }
          if (record != nullptr)
          {
              delete record;
              record = nullptr;
          }
        }
        cmr_id++;  // 131474 moved here so that the delete record can have the same id in both the delete list
                   // and the clientmessage list.
      }

      //docManager->OnClientMessage((void*)objPtr, message1, message2, message3, message4, message5);
		}
  }

  return (true);
}

EV_Comm * GetParentComm()
{
  return parent_comm;
}

void init_comm ( Window xwindow )
{
  // wxLogMessage( wxT("init_comm called with  parent_comm to : %x"), (int)parent_comm );// 134144 03-15-2011 MEM

  if ( !UnisonCanAccessSharedMemory() )
    {
      return;
    }

  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(tryShmLock ) // is the semaphore avaliable?
  {
  commholder = EV_CURTP->GetCommContainer();
  if ( commholder )
    {
      spec_comm = commholder->alloc_comm (parent_comm, xwindow, EVC_spec);
      levels_comm = commholder->alloc_comm (parent_comm, xwindow, EVC_levels);
      // 146644 MEM 02-12-2013 for UDIG removed wft_comm
      // 146644 MEM 02-12-2013 for UDIG removed pseq_comm

      device_comm = commholder->alloc_comm (parent_comm, xwindow, EVC_device);
      // 146644 MEM 02-12-2013 removed econtext_comm;
      axis_comm = commholder->alloc_comm (parent_comm, xwindow, EVC_axis);
      flow_comm = commholder->alloc_comm (parent_comm, xwindow, EVC_flow);
      pstate_comm = commholder->alloc_comm (parent_comm, xwindow, EVC_pinstate);
      expr_comm = commholder->alloc_comm (parent_comm, xwindow, EVC_expr);
      bit_comm = commholder->alloc_comm (parent_comm, xwindow, EVC_bitmap );
      mem_comm = commholder->alloc_comm (parent_comm, xwindow, EVC_memory );
      bin_comm = commholder->alloc_comm(parent_comm, xwindow, EVC_bin);
      margin_comm = commholder->alloc_comm(parent_comm, xwindow, EVC_margin);
      pattern_comm = commholder->alloc_comm(parent_comm, xwindow, EVC_pattern);
      wfc_comm = commholder->alloc_comm(parent_comm, xwindow, EVC_wf_capture);
      log_comm = commholder->alloc_comm(parent_comm, xwindow, EVC_log);

      plot_comm = commholder->alloc_comm(parent_comm, xwindow, EVC_plot_data);
      // 146644 MEM 02-12-2013  removed hdw_comm
      wafer_comm = commholder->alloc_comm(parent_comm, xwindow, EVC_wafer);
      pdg_comm = commholder->alloc_comm(parent_comm, xwindow, EVC_pattern_debug);
      gdt_comm = commholder->alloc_comm(parent_comm, xwindow, EVC_gdt);
      psetup_comm = commholder->alloc_comm(parent_comm, xwindow, EVC_psetup);
      bp_comm = commholder->alloc_comm(parent_comm, xwindow, EVC_break);
    }
}
}

void dump_comm()
{
  if ( !UnisonCanAccessSharedMemory() )
    {
      return;
    }
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(tryShmLock ) // is the semaphore avaliable?
  {
  commholder = EV_CURTP->GetCommContainer();
  if( commholder )
  {
    if(spec_comm) {
		spec_comm->set_parent_comm(0);
		if (parent_comm)spec_comm->set_parent_wid(parent_comm->get_parent_wid());
	}
	if(levels_comm) {
		levels_comm->set_parent_comm(0);
		if (parent_comm) levels_comm->set_parent_wid(parent_comm->get_parent_wid());
	}
	if(device_comm) {
		device_comm->set_parent_comm(0);
		if (parent_comm) device_comm->set_parent_wid(parent_comm->get_parent_wid());
	}
	if(axis_comm) {
		axis_comm->set_parent_comm(0);
		if (parent_comm) axis_comm->set_parent_wid(parent_comm->get_parent_wid());
	}
	if(flow_comm) {
		flow_comm->set_parent_comm(0);
		if (parent_comm) flow_comm->set_parent_wid(parent_comm->get_parent_wid());
	}
	if(expr_comm) {
		expr_comm->set_parent_comm(0);
		if (parent_comm) expr_comm->set_parent_wid(parent_comm->get_parent_wid());
	}
	if(bit_comm) {
		bit_comm->set_parent_comm(0);
		if (parent_comm) bit_comm->set_parent_wid(parent_comm->get_parent_wid());
	}
	if(mem_comm) {
		mem_comm->set_parent_comm(0);
		if (parent_comm) mem_comm->set_parent_wid(parent_comm->get_parent_wid());
	}
	if(bin_comm) {
		bin_comm->set_parent_comm(0);
		if (parent_comm) bin_comm->set_parent_wid(parent_comm->get_parent_wid());
	}
	if(margin_comm) {
		margin_comm->set_parent_comm(0);
		if (parent_comm) margin_comm->set_parent_wid(parent_comm->get_parent_wid());
	}
	if(pstate_comm) {
		pstate_comm->set_parent_comm(0);
		if (parent_comm) pstate_comm->set_parent_wid(parent_comm->get_parent_wid());
	}
	if(log_comm) {
		log_comm->set_parent_comm(0);
		if (parent_comm) log_comm->set_parent_wid(parent_comm->get_parent_wid());
	}
	if(wfc_comm) {
		wfc_comm->set_parent_comm(0);
		if (parent_comm) wfc_comm->set_parent_wid(parent_comm->get_parent_wid());
	}
	if(plot_comm) {
		plot_comm->set_parent_comm(0);
		if (parent_comm) plot_comm->set_parent_wid(parent_comm->get_parent_wid());
	}
	if(wafer_comm) {
		wafer_comm->set_parent_comm(0);
		if (parent_comm) wafer_comm->set_parent_wid(parent_comm->get_parent_wid());
	}
	if(pdg_comm) {
		pdg_comm->set_parent_comm(0);
		if (parent_comm) pdg_comm->set_parent_wid(parent_comm->get_parent_wid());
	}
	if(gdt_comm) {
		gdt_comm->set_parent_comm(0);
		if (parent_comm) gdt_comm->set_parent_wid(parent_comm->get_parent_wid());
	}
	if(psetup_comm) {
		psetup_comm->set_parent_comm(0);
		if (parent_comm) psetup_comm->set_parent_wid(parent_comm->get_parent_wid());
	}
	if(bp_comm) {
		bp_comm->set_parent_comm(0);
		if (parent_comm) bp_comm->set_parent_wid(parent_comm->get_parent_wid());
	}
	if(pattern_comm) {
		pattern_comm->set_parent_comm(0);
		if (parent_comm) pattern_comm->set_parent_wid(parent_comm->get_parent_wid());
	}
      if (parent_comm)
	  {
	//	parent_comm->unregister_child( parent_comm->get_child_wid() );
		parent_comm->set_child_pid(0); // stopping this instance of the tool

		commholder->dealloc_comm(parent_comm);
	  }
      spec_comm = NULL;
      levels_comm = NULL;
      // 146644 MEM 02-12-2013 for UDIG removed wft_comm
      // 146644 MEM 02-12-2013 for UDIG removed pseq_comm
      device_comm = NULL;
      // 146644 MEM 02-12-2013 removed econtext_comm;
      axis_comm = NULL;
      flow_comm = NULL;
      expr_comm = NULL;
      bit_comm = NULL;
      mem_comm = NULL;
      pstate_comm = NULL;
      parent_comm = NULL;
      bin_comm =NULL;
      margin_comm =NULL;
      pattern_comm=NULL;
      log_comm = NULL;
      wfc_comm = NULL;

      plot_comm = NULL;
      // 146644 MEM 02-12-2013  removed hdw_comm
      wafer_comm = NULL;
      pdg_comm = NULL;
      gdt_comm = NULL;
      psetup_comm = NULL;
      bp_comm = NULL;
    }
}
}

// 140515 MEM 2012-02-17 Provide access to the derived application through the frame
void IdeFrame::SetCreatedBaseSymbol(BaseSymbol* bs)
{
  IdeApplication * ideApp = dynamic_cast<IdeApplication*>(wxTheApp);
  if (ideApp) ideApp->SetCreatedBaseSymbol(bs);
}


bool AtBreakpoint();

/// the idea is to check the if reading the
/// shared memory is possible from a system standpoint
/// NOTE The check if the semaphore is available must be
/// made separately
bool IdeFrame::CanAccessSharedMemory()
{
   // do this check up front so we exit faster
  if(g_exiting_with_debugger){return false;}

  // what I want to know is do I have the potential for getting and keeping the semaphore long enough to
  // do something. the check to see if we have a semaphore is done outside of this routine.

  bool retVal = AtBreakpoint() || !AtBreakpoint() && EV_CURTP->GetState() == EV_TP_READY ;

  if(m_docManager && m_docManager->GetEwdvDebug() & EWDV_DEBUG_06 )
    fprintf(stderr, "CanAccessSharedMemory(state = %d) = %s\n",
                 EV_CURTP->GetState(), retVal ? "TRUE" : "FALSE" );

  return retVal;
}

bool IdeFrame::AtSureTestBreakpoint()
{
  SharedMemory::lock tryShmLock {SharedMemory::try_to_lock};
  if (UnisonCanAccessSharedMemory() == false || !tryShmLock)
    return false;

  auto breakPointHelper = std::unique_ptr<ActiveBreakPointHelper>(new ActiveBreakPointHelper());
  return breakPointHelper->isStopped;
}


void IdeFrame::RaisePage(ewView* viewv)
{
  if(viewv == NULL){return;}

  ewView * currentView = GetDocManager()->GetCurrentView();
  wxWindow * view_window = viewv->GetWindow();
  if(currentView != viewv && view_window)
  {
    ActivatePage(view_window);
  }
  if(currentView && currentView->GetWindow())
  {
    ActivatePage(currentView->GetWindow());
  }
}

void IdeFrame::ActivatePage(wxWindow * win)
{
  if(win == NULL){return;}

  wxAuiNotebook *console_nb = GetWorkspaceNotebook(CONSOLE_WORKSPACE);
  int pageIdx = wxNOT_FOUND;
  if(console_nb)
  {
    pageIdx =  console_nb->GetPageIndex(win);
    if (pageIdx >= 0) console_nb->SetSelection(pageIdx);
  }
  // so they moved it.... go find it
  if (pageIdx < 0)
  {
    wxAuiNotebook *editor_nb = GetWorkspaceNotebook(EDITOR_WORKSPACE);
    if(editor_nb)
    {
       pageIdx =  editor_nb->GetPageIndex(win);
       if (pageIdx >= 0) editor_nb->SetSelection(pageIdx);
    }
  }
  // keep trying....
  if (pageIdx < 0)
  {
    wxAuiNotebook *browser_nb = GetWorkspaceNotebook(BROWSER_WORKSPACE);
    if(browser_nb)
    {
       pageIdx =  browser_nb->GetPageIndex(win);
       if (pageIdx >= 0) browser_nb->SetSelection(pageIdx);
    }
  }
  // keep trying....
  if (pageIdx < 0)
  {
    wxAuiNotebook *immediate_nb = GetWorkspaceNotebook(IMMEDIATE_WORKSPACE);
    if(immediate_nb)
    {
       pageIdx =  immediate_nb->GetPageIndex(win);
       if (pageIdx >= 0) immediate_nb->SetSelection(pageIdx);
    }
  }
}


/// the idea is to check the if reading, writing or executing
/// is possible from a system standpoint includes loading/unloading library
/// NOTE The check if the semaphore is available must be
/// made separately
bool IdeFrame::CanExecGhost()
{
  // do this check up front so we exit faster
  if(g_exiting_with_debugger){return false;}

  bool retVal = !AtBreakpoint() && EV_CURTP->GetState() == EV_TP_READY ;

  if(m_docManager && m_docManager->GetEwdvDebug() & EWDV_DEBUG_06 )
    fprintf(stderr, "CanExecGhost(state = %d) = %s\n",
                 EV_CURTP->GetState(), retVal ? "TRUE" : "FALSE" );

  return retVal;
}

/// returns false if the debugger service is still coming up. returns true if
/// if the service is fully initialized or doesn't exist. Reverwse logic on GetDebuggerOn
bool WaitForDebugger()
{
  IdeFrame *frame = ( IdeFrame *)wxWindow::FindWindowById (IDE_IDEFRAME );
  if(frame && frame->GetDocManager())
  {
    IdeDebugDocument *debugdoc = (IdeDebugDocument*)frame->GetDocManager()->FindDocument("DebugService", ewDOCVIEW_SERVICE );
    if (debugdoc)
     return !debugdoc->GetDebuggerOn();
  }
  return false;
}

// AtSourceBreakpoint(), if true, dont ask for semiphores, because
// utlrt is at a debugger breakpoint and wont be able to free the
// semaphore, creating a deadlock situation in the TestTool.
int AtSourceBreakpoint()
{
  if (  tr_sp->run_mode_flag == EVx_EXEC_BREAKPOINT
      || g_exiting_with_debugger) return true;
    return false;
}


/// AtBreakpoint() means we are either at a Unison Breakpoint or a source breakpoint but in suspend mode
bool AtIdle()
{
  if (  tr_sp->run_mode_flag == EVx_EXEC_IDLE) return true;
    return false;
}

/// AtBreakpoint() means we are either at a Unison Breakpoint or a source breakpoint but in suspend mode
bool AtBreakpoint()
{
  if (  tr_sp->run_mode_flag == EVx_EXEC_BREAKPOINT) return true;
    return false;
}
/// what to report for this condition 1-16-09 VG
/// if user == 0, this is for a user viewable string
/// else if user != 0, this is for a debug string
const char *AtSrcBrkptString(int user)
{
  if (user == ASB_USER) return (const char *)"";
  //else ASB_DEBUG
  return (const char *)"Can not comply, at debugger breakpoint";
}

void ExamineExpr( Expr * ee )
{
  if(!UnisonCanAccessSharedMemory() || ee == NULL|| expr_comm == NULL){return;}
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if (tryShmLock ) // is the semaphore avaliable?
  {
    if (ee->GetName() == NULL ){return;}
  if ( expr_comm->examine_object ( ee) )
  {
      wxBeginBusyCursor();
    }
  }
  return;
}

void ExamineGlobalPaths()
{
  if(!UnisonCanAccessSharedMemory()) return;
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(tryShmLock ) // is the semaphore avaliable?
  {
    // if we leave it to the GlobalPathEditor, then docmanager opens blank doc with a flash before globalPathdoc checks that it shouldn't, so cut it of here
    if (stgcore::Encryption::IsProtectedProgram() && !stgcore::Encryption::IsRemoteDebug()) return;

    IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
    if (frame)
    {
      GlobalPathDocument* globDoc = (GlobalPathDocument*)frame->GetDocManager()->FindDocument("GlobalPaths", ewDOCVIEW_SERVICE );
      if (globDoc == NULL)
        globDoc = (GlobalPathDocument*)frame->GetDocManager()->CreateService( "GlobalPaths", wxDOC_SILENT, evOS_SERVGLOBALPATH );
      if(globDoc)
      {
        frame->RaisePage(globDoc->GetFirstView());
      }
    }
  }
}

// returns true if the 3rd party default override was used. Otherwise false
bool DefaultOpenOverride(const BaseSymbol *bs)
{
    if (bs)
    {
        string result;
        wxString bs_type = ewObjectTypeName(bs->GetType());
        for (int ii = 0; ii < mylaunchpoints.size(); ii++)
        {
            ToolManager::LaunchPoint lp = mylaunchpoints[ii];
        	string menu_item =  lp.GetMenuItem();
            if (!lp.GetObjectType().empty() 
                && bs_type.compare(lp.GetObjectType().c_str()) == 0 
                && menu_item.compare("default") == 0)
            {
                result = lp.LaunchTool(bs->GetName());
                if (!result.empty())
                {
                    UnisonSetStatusText(result.c_str());
                }
                return true;
            }
        }
    }
    return false;
}


// find a tool for a basesymbol in IdeFrame.cxx
void ExamineObject(const BaseSymbol *bs, const ewContext *context)
{
    //  wxLogMessage(wxT("ExamineObject(0x%X)"), (int)bs );
    if (bs == NULL || !UnisonCanAccessSharedMemory())
        return;
    if (!stgcore::PrivacyWrappers::IsPartialDisplayAccessAllowed(bs))
        return;

  ExprFundementalType fund = (ExprFundementalType)0;
  EV_Comm *comm = NULL;
  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
    if (tryShmLock) // is the semaphore avaliable?
    {
    ewDocManager *docman = NULL;
    if (frame)
        docman = frame->GetDocManager();

        // returns true if the 3rd party default override was used. Otherwise false
        if (!DefaultOpenOverride(bs))
        {
    // only read the object if sem is available.
            switch(bs->GetType())
    {
      case EV_FLOWNODE:
      case EV_SHARED_FLOWNODE:
        {
                    if (ewIsAConcurrentTestGroup(bs))
          {
                        if (docman)
                            docman->CreateObject(bs->GetDisplayName(), context, wxDOC_SILENT, ewOS_OBJCONCURTEST);
          }
                    else if (ewIsATestGroup(bs))
                    {
                        if (docman)
                            docman->CreateObject(bs->GetDisplayName(), context, wxDOC_SILENT, ewOS_OBJTEST);
          }
        }
        break;
      case EV_TESTGROUP : // utest goes to ide
        {
          // 143556 MEM 2012-07-25 bazinga Need to test
                    if (docman)
                        docman->CreateObject(bs->GetName(), context, wxDOC_SILENT, ewOS_OBJTEST);
        }
        break;
      case EV_FUNCTION_CALL : // function call goes to ide
        {
                    if (docman)
                        docman->CreateObject(bs->GetName(), context, wxDOC_SILENT, evOS_OBJFUNCCALL);
        }
        break;
      case EV_WAFER_DESCRIPTOR : // wafer descriptor goes to ide
        {
                    if (docman)
                        docman->CreateObject(bs->GetName(), context, wxDOC_SILENT, evOS_OBJWAFERDESCRIPTOR);
        }
        break;
      case EV_CTESTGROUP: // Concurrent Test object
        {
          // 143556 MEM 2012-07-25 bazinga Need to test
                    if (docman)
                    {
                        docman->CreateObject(bs->GetName(), context, wxDOC_SILENT, ewOS_OBJCONCURTEST);
          }
        }
        break;
      case EV_BIN_MAP : // bin goes to ide
       {
                    if (docman)
         {
                        BinDocument *binDoc = (BinDocument *)docman->FindDocument("Bin List", ewDOCVIEW_SERVICE);
                        if (binDoc == NULL) // create and initialize the service
                            binDoc = (BinDocument *)docman->CreateService("Bin List", wxDOC_SILENT, 0);
                        if (binDoc)
                        {
                            binDoc->SelectBinMap(bs->GetName());
         }
       }
       }
       break;
      case EV_BIN : // bin goes to ide
        {
                    if (docman)
          {
                        BinDocument *binDoc = (BinDocument *)docman->FindDocument("Bin List", ewDOCVIEW_SERVICE);
                        if (binDoc == NULL) // create and initialize the service
                            binDoc = (BinDocument *)docman->CreateService("Bin List", wxDOC_SILENT, 0);
                        if (binDoc)
                        {
                            binDoc->SelectBin(bs->GetName(), true);

			 }
          }
        }
        break;
      case EV_IMM_MODE : // application library goes to ide
        {
                    if (frame)
                    {
                        frame->CreateImmediateNotebook(bs, context); // 151895 07-15-2014 vkurkchi, use one function to show and hide IM object
          }
        }
        break;
      case EV_APPL_LIB : // application library goes to ide
        {
                    if (docman)
          {

                        docman->CreateObject(bs->GetName(), context, wxDOC_SILENT, ewOS_OBJAPPLIB);
          }
        }
        break;
	case EV_LIMIT_STRUCT:
                if (docman)
          {

			 wxString activeLimitTblName = EV_CURTP->GetActiveLimitTable()->GetName();
                    LimitTableDocument *ltDoc = (LimitTableDocument *)docman->FindDocument(activeLimitTblName, ewDOCVIEW_ANY);
                    if (ltDoc == NULL) // create and initialize the service
			 {
                        docman->CreateObject(activeLimitTblName, context, wxDOC_SILENT, evOS_LIMITTABLE);
			 }
                    ltDoc = (LimitTableDocument *)docman->FindDocument(activeLimitTblName, ewDOCVIEW_ANY);
                    if (ltDoc != NULL)
                    {
				 // document is already there, select the correct cell
                        ltDoc->SelectCell(bs->GetName());
				 // Bring the existing document to front
                        if (frame != NULL)
				  {
					  frame->ActivatePage(ltDoc->GetFirstView()->GetWindow());
				  }

			 }
		}
		break;
	case EV_LIMIT_TABLE:
		{
                    if (docman)
		  {
                        docman->CreateObject(bs->GetName(), context, wxDOC_SILENT, evOS_LIMITTABLE);

		  }
        }
		break;
  case EV_DEVICE_SETUP:
		{
      if (docman)
		  {
        docman->CreateObject(bs->GetName(), context, wxDOC_SILENT, evOS_OBJDEVICE_SETUP);
      }
    }
		break;
      case EV_FLOW:
      case EV_NEW_FLOW:
        comm = flow_comm;
        break;
      case EV_SHARED_SUBFLOW:
        {
          comm = flow_comm;
                    EVO_SharedSubFlow *ssf = (EVO_SharedSubFlow *)bs;
          bs = ssf->GetSubFlow(0);
        }
        break;
      case EV_PIN_STATE:
        comm = pstate_comm;
        break;
      case EV_LEVELS:
        comm = levels_comm;
        break;
      case EV_AXIS:
        comm = axis_comm;
        break;

        // 146644 MEM 02-12-2013 removed EV_EXPR_CONTEXT
      case EV_LOADBOARD:
      case EV_PIN_TYPE:
      case EV_PIN_GROUP:
      case EV_PIN:
      case EV_CONNECTION_SETUP:
        comm = device_comm;
        break;
      case EV_SPEC:
      case EV_MASK:
      case EV_PARAM:
        comm = spec_comm;
        break;

        // 146644 MEM 02-12-2013 for UDIG removed wft_comm. EV_WAVEFORM_TABLE is now handled by PatternSetup
        // 146644 MEM 02-12-2013 for UDIG removed pseq_comm

      case EV_MEMORY_BITMAP:
        comm = bit_comm;
        break;
      case EV_MEMORY_DESCRIPTOR:
        comm = mem_comm;
        break;
      case EV_MARGIN:
        comm = margin_comm;
        break;
      case EV_PATTERN_MAP:
      case EV_PATTERN_GROUP:
      case EV_TI_PATTERN:
     // case EV_SIGNAL_HEADER: 146644 MEM 02-12-2013  for UDIG removed  EV_SIGNAL_HEADER
        comm = pattern_comm;
        break;
      case EV_WFCAPTURE:
      case EV_WFC_TABLE:
        comm = wfc_comm;
        break;
      case EV_LOG:
        comm = log_comm;
        break;
      case EV_SHMOO:
        comm = plot_comm;
      break;
      // 146644 MEM 02-12-2013  removed hdw_comm
      case EV_PATTERN_DEBUG:
        comm = pdg_comm;
      break;
      case EV_GDT:
        comm = gdt_comm;
      break;
      case EV_UWAVEFORM_TABLE: // 146644 MEM 02-12-2013 for UDIG
      case EV_PAT_SETUP:
      // case EV_TIMESET: 146644 MEM 02-12-2013  for UDIG removed  EV_TIMESET
      case EV_SYNC_REFERENCE:
      case EV_ALIAS_MAP:
      case EV_FORMAT_SET: // 147751 MEM 2013-04-22
        comm = psetup_comm;
      break;
      case EV_BREAKPOINT:
       // comm = bp_comm;
      break;
    }
        }

        if (comm)
        {
          if (context && context->GetString() != NULL)
          {
              comm->set_opt_uif1(context->GetString());
            }
            else
              comm->set_opt_uif1("");

            if (comm->examine_object(bs))
          {
            //wxBusyCursor wait_for_me; // set_watch_cursor();
            wxBeginBusyCursor();

            return;
          }
        }
    }

}

DECLARE_APP(IdeApplication)


BEGIN_EVENT_TABLE (IdeFrame, UnisonFrame)
  EVT_CONTEXT_MENU(                    IdeFrame::OnContextMenu)
  EVT_CLOSE(                           IdeFrame::OnClose)

  EVT_AUI_PANE_CLOSE(                  IdeFrame::OnPaneClose)
  EVT_AUI_PANE_BUTTON(                 IdeFrame::OnPaneButton )
  EVT_AUI_PANE_MAXIMIZE(               IdeFrame::OnPaneMax )
  EVT_AUI_PANE_RESTORE(                IdeFrame::OnPaneRestore )
  EVT_AUI_FIND_MANAGER(                IdeFrame::OnPaneFindManager )
  EVT_AUI_ACTIVE_PANE_CHANGED(         IdeFrame::OnActivePaneChanged )
  EVT_AUI_ACTIVE_PANE_CHANGING(        IdeFrame::OnActivePaneChanged )

  EVT_AUINOTEBOOK_ALLOW_DND(wxID_ANY,     IdeFrame::OnAllowNotebookDnD)
  EVT_AUINOTEBOOK_PAGE_CLOSE(wxID_ANY,    IdeFrame::OnNotebookPageClose)
  EVT_AUINOTEBOOK_PAGE_CLOSED(wxID_ANY,   IdeFrame::OnNotebookPageClosed)
  EVT_AUINOTEBOOK_PAGE_CHANGED(wxID_ANY,  IdeFrame::OnNotebookPageChanged)
  EVT_AUINOTEBOOK_PAGE_CHANGING(wxID_ANY, IdeFrame::OnNotebookPageChanging)
  EVT_AUINOTEBOOK_BUTTON(wxID_ANY,        IdeFrame::OnNotebookButton)
  EVT_AUINOTEBOOK_BEGIN_DRAG (wxID_ANY,   IdeFrame::OnNotebookDrag)
  EVT_AUINOTEBOOK_END_DRAG(wxID_ANY,      IdeFrame::OnNotebookDrag)
  EVT_AUINOTEBOOK_DRAG_MOTION(wxID_ANY,   IdeFrame::OnNotebookDrag)

  EVT_TIMER(IDE_APPTIMER,                 IdeFrame::OnTimer)
  EVT_TIMER(IDE_PULSETIMER,               IdeFrame::OnPulseTimer)
  EVT_TIMER(IDE_STATUSTIMER,              IdeFrame::OnStatusTimer) // 126913
  EVT_TIMER(IDE_INTERNALTESTTIMER,        IdeFrame::OnInternalTestTimer)
  EVT_TIMER(IDE_DEBUGERKILLTIMER,         IdeFrame::OnDebuggerKillTimer)
  EVT_TIMER(IDE_MESSAGE_TIMER,            IdeFrame::OnDelayedMessageTimer) // 146644 MEM 02-05-2013 The timer for the delayed message
  EVT_SET_FOCUS(                          IdeFrame::OnFocusWindow)  // who has the focus?

  EVT_FIND( wxID_ANY,                     IdeFrame::FindOp)  // find implementation
  EVT_FIND_NEXT(wxID_ANY,                 IdeFrame::FindOp)
  EVT_FIND_CLOSE(wxID_ANY,                IdeFrame::FindOpClose)
  EVT_FIND_REPLACE ( wxID_ANY,            IdeFrame::FindOp) // replace inplementation
  EVT_FIND_REPLACE_FIND ( wxID_ANY,       IdeFrame::FindOp) // replace inplementation
  EVT_FIND_REPLACE_ALL ( wxID_ANY,        IdeFrame::FindOp)

  EVT_MENU_RANGE( IDE_POPUP_TEXT_1, IDE_POPUP_TEXT_4,     IdeFrame::MenuOp)

  EVT_END_PROCESS( wxID_ANY,              IdeFrame::OnProcessEnd) // end process event handler 1-14-09 VG
  EVT_AUINOTEBOOK_TAB_RIGHT_DOWN(wxID_ANY, IdeFrame::OnRightMouse)
  EVT_AUINOTEBOOK_BG_DCLICK(wxID_ANY, IdeFrame::OnDClick)

  EVT_COMMAND (wxID_ANY, EVT_INDEXING_EVENT, IdeFrame::OnIndexingEvent)
  EVT_COMMAND (IDE_DASYNTAXMODELIST, wxEVT_COMMAND_TEXT_UPDATED, IdeFrame::OnPlotMessage)
  EVT_COMMAND (IDE_DADATA, wxEVT_COMMAND_TEXT_UPDATED, IdeFrame::OnPlotMessage)
  EVT_COMMAND (IDE_DACONTEXT, wxEVT_COMMAND_TEXT_UPDATED, IdeFrame::OnPlotMessage)
  EVT_COMMAND (IDE_DABADVARIABLE, wxEVT_COMMAND_TEXT_UPDATED, IdeFrame::OnPlotMessage)
  
END_EVENT_TABLE ()

void StartWxServer();

void
IdeFrame::OnServerStart()
{
    StartWxServer();
}

void IdeFrame::OnPlotMessage (wxCommandEvent &event )
{
    IdeApplication *app = (IdeApplication *)wxTheApp;
    if ( event.GetId() == IDE_DASYNTAXMODELIST )
     {
        wxLogMessage ("Syntax mode registry received");
        SyntaxModeRegistry *smr = (SyntaxModeRegistry *)event.GetClientData();
        if (smr)
        {
            if (!DASyntaxModeRegistry)
                DASyntaxModeRegistry = new SyntaxModeRegistry;

            if (smr->GetTransactionCount() != DASyntaxModeRegistry->GetTransactionCount())
            {
                *DASyntaxModeRegistry = *smr;
                app->UpdateFromSyntaxMode (DASyntaxModeRegistry);
            }
            delete smr; // free the copy allocated for the event
            smr = nullptr;
        }
    }
    else if (event.GetId() == IDE_DADATA || event.GetId() == IDE_DACONTEXT || event.GetId() == IDE_DABADVARIABLE)
    {
        ostringstream logMsg;
        UTL::BasicVar var;
        int usage_handle = event.GetInt();
        int plotReference = event.GetExtraLong();

        // debug output
//        DAHandle *handle = DAHandle::FindHandleByReference (usage_handle); // get a pointer to the handle containing this reference
//         if (handle)
//         {
//             handle->GetData(usage_handle, var);
//             logMsg << wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() << ": Received new SV data: " << handle->GetVariableName()
//         << " index="  << usage_handle << " =" << var.GetText() << " plot handle=" << plotReference;
//             wxLogMessage (logMsg.str().c_str());
//         }
//         else
//         {
//             wxLogMessage (wxString::Format ("DAHandle reference %d plot=%d not found", usage_handle, plotReference));
//         }

        plot_proxy_object *plot = (app) ? app->GetPlotFromHandle( plotReference ) : NULL;
        if (plot)
        {
            if (event.GetId() == IDE_DABADVARIABLE)
                plot->NotifyRemoveVariable (usage_handle);
            else
                plot->NotifyNewData (usage_handle);
        }

        ewDocManager *docmgr = GetDocManager();
        if (docmgr)
        {
            IdePlotDocument* plotdoc = (IdePlotDocument*)docmgr->FindDocument(app->PlotWsName(0), ewDOCVIEW_SERVICE );
            if (plotdoc)
                plotdoc->UpdateAllViews();
        }
        return;
    }
    else
    {
        event.Skip(); // let the docmanager handle this event
    }
}

IdeFrame::~IdeFrame()
{
  DestroyContents();
  if (!stgcore::Encryption::IsProtectedProgram())
      LSP::LSPInterface::instance().Stop();
}



void wait_here(signed int wait_here_delay, const wxString& message)
{
  if(wait_here_delay > 0)
  {
    if(!message.IsEmpty())
    {
      fprintf(stderr, "%s %d seconds", message.c_str(), wait_here_delay);
    }
    sleep(wait_here_delay);
    wxLogMessage(wxT("wait_here resulted in %d"), wait_here_delay);

  }
}

/// 134144 03-15-2011 One stop checking for whether you (AS THE DEVELOPER) need the logging
/// feature turned on. End Users should NEVER see these logging messages!
bool IdeFrame::NeedsDebugLogging()
{
  return (m_docManager->GetEwdvDebug() || getFrameDebug() || GetClientMessageDebug());
}
#if 0
/// 134144 03-15-2011 Convenience function to pop-up the console area when other pages are added to
/// the console farm. This is added because we are not removing the console from the tool yet. When
/// the console is finally removed, then consider removing this function
/// Does nothing if console is already visible
void IdeFrame::MakeConsoleVisible()
{
   if (m_mgr.GetPane(wxT("Consoles")).IsOk() && m_mgr.GetPane(wxT("Consoles")).best_size.GetHeight() == IDE_DEFAULT_CONSOLE_HEIGHT)
   {
     m_mgr.GetPane(wxT("Consoles")).BestSize( wxSize(300,IDE_WORKING_CONSOLE_HEIGHT) );
     m_mgr.GetPane(wxT("Consoles")).Hide();
     m_mgr.Update();
     m_mgr.GetPane(wxT("Consoles")).Show();
     m_mgr.Update();
   }
}
#endif

/// 134144 03-15-2011 Convenience function to pop-up the console area when other pages are added to
/// the console farm. This is added because we are not removing the console from the tool yet. When
/// the console is finally removed, then consider removing this function
/// Does nothing if console is already visible
void IdeFrame::MakeConsoleVisible()
{
   if (m_mgr.GetPane(wxT("Consoles")).IsOk()
       && !m_mgr.GetPane(wxT("Consoles")).IsShown())
   {
     m_mgr.GetPane(wxT("Consoles")).Show().Bottom().Layer(1).Position(1);//.BestSize( wxSize(300,IDE_WORKING_CONSOLE_HEIGHT) );
     m_mgr.Update();
   }
}


IdeFrame::IdeFrame()
  : UnisonFrame(IDE_IDEFRAME, _T("TestTool"), wxDefaultPosition, wxSize(900,800) ),
    m_settings ( "TestTool", "LTX Credence Corporation" ),
    m_logCtrl(NULL),
    m_logger(NULL),
    m_logOld(NULL),
    m_processes(),
    m_wakeUpTimer(this, IDE_APPTIMER),
    m_project_history(NULL),
    m_xid(0),   //x11/gtk clientmess
    m_init_launch(true),
    m_dlgFindReplace(NULL),
    m_findReplaceData(NULL), ///  find/replace data container, ro once created.
    m_proj_tags(NULL),
    m_file_tags(NULL),
    m_pulseTimer(this, IDE_PULSETIMER),
    m_showToolTips(true),   // follows the settings and the View->Tooltips menu
    m_showTagName(false),    // View->TagName
    _sticky_doc(NULL),      // cached target for tab context commands
    _sticky_view(NULL),      // cached target for tab context commands
    m_poll_interval(100),   // 125695 polling interval
    m_frame_debug(0),        // 125695 internal debug text enable
    m_cscope_cache(),        // 125883 add cache for include files needed for cscope operations
    _current_object(NULL),
    m_statusTimer(this, IDE_STATUSTIMER), //126913
    m_internal_test_timer(this, IDE_INTERNALTESTTIMER),
    m_debuggerKillTimer(this, IDE_DEBUGERKILLTIMER),
    m_delayedMessageTimer(this, IDE_MESSAGE_TIMER), // 146644 MEM 02-05-2013 delayed message timer
    m_debuggerKillCounter(50),
    m_senderid(0),  //2-8
    m_in_reset(false), // 128222 add reset handling VG  -- internal flag set when a reset is in progress.
    m_client_message_debug(0), // 131473 internal client message debug
    m_reset_message(0),
    m_browser_state(true),
    m_tool_reset(false), ///127478 ResetSystem to end reset client message --internal flag for tool instigated reset vs other reset requests
    m_fffRecordDlg(NULL),
    m_dspRecordDlg(nullptr),
	m_bExtModifDecetLocked(false),
    m_bDebuggerOn(false),
    m_debugger_start_time(wxDefaultDateTime),// 146644 MEM 02-19-2013 place to store the time that the debugger started
    m_bDeleteSubFlowBegin(false),
    m_immediateTemporary(NULL),
    m_immediateExists(false),
    watermarkText(NULL),
    remoteDebugDialog(nullptr),
    deviceSetupAutoFinder(false)
{
  SetName ("IdeFrame");

  stgcore::LSP::LSPInterface::instance().SetIndexingEventCallback(std::bind(&IdeFrame::IndexingEventCallback, this, std::placeholders::_1, std::placeholders::_2));

  // wxaui tell wxFrameManager to manage this frame
  m_mgr.SetManagedWindow(this);

 // Decision (for now) leave with this color scheme. At some point in the future, they would like
 // this to be user configurable.
 // MEM 2009-03-05 commented out until a decision is made on color schemes
 //  m_mgr.GetArtProvider()->SetColor(wxAUI_DOCKART_ACTIVE_CAPTION_TEXT_COLOUR, *wxWHITE);

  int r = 0x89;
  int g = 0xAD;
  int b = 0xD0;
  wxColor top_color(r, g, b);

  r = 0xD0;
  g = 0xE8;
  b = 0xFF;
  wxColor bottom_color(r, g, b);

  //top_color = m_mgr.GetArtProvider()->GetColor(wxAUI_DOCKART_INACTIVE_CAPTION_COLOUR);

  m_mgr.GetArtProvider()->SetColor(wxAUI_DOCKART_ACTIVE_CAPTION_COLOUR,top_color);
  m_mgr.GetArtProvider()->SetColor(wxAUI_DOCKART_ACTIVE_CAPTION_GRADIENT_COLOUR, bottom_color);

  SetMinSize(wxSize(320,200)); //wxaui
//  ev_signal_handler( (void*)tool_sig_handler);  // This is now handled by the CrashHandler class RM 02/11/2016

  SetDropTarget(new IdeDropFiles(this)); // setup drag'n'drop of filenames

  // Send event to crash handler
  stgcore::CommUtils::CrashHandler::getInstance()->addAction("Launching TestTool");

  // create the customized status bar
  CreateStatusBar( 3, 0, IDE_IDESTATUSBAR, "IdeStatusBar" ); // internally calls our derived OnCreateStatusBar which ignores the 3
  SetStatusText( "Debugger OFF", IDE_DEBUGGER_FIELD );

  // create console farm
  wxAuiNotebook * consolefarm = new wxAuiNotebook(this, IDE_CONSOLEFARM,
				    wxDefaultPosition,
				    wxDefaultSize,
				    wxAUI_NB_TAB_SPLIT
				    | wxAUI_NB_TAB_MOVE
				    | wxAUI_NB_TAB_EXTERNAL_MOVE
				    | wxAUI_NB_SCROLL_BUTTONS
				    | wxAUI_NB_CLOSE_ON_ALL_TABS // | wxAUI_NB_CLOSE_BUTTON
				    | wxAUI_NB_WINDOWLIST_BUTTON
				    );
  consolefarm->SetName ("ConsoleFarm" );
  consolefarm->GetAuiManager().Connect( consolefarm->GetId(), wxEVT_COMMAND_AUINOTEBOOK_PAGE_CLOSE,
                          wxAuiNotebookEventHandler(IdeFrame::OnNotebookPageClose), NULL, this);
  SetWorkspaceNotebook(CONSOLE_WORKSPACE, consolefarm);

  // create the log window, where all unhandled output should end up
  m_logCtrl = new FocusTextCtrl ( consolefarm, IDE_LOG,wxEmptyString,
			      wxDefaultPosition,wxDefaultSize,wxTE_MULTILINE, wxDefaultValidator, "FocusTextCtrl", true);

  m_logger = new wxLogTextCtrl(m_logCtrl);
  m_logOld = wxLog::SetActiveTarget(m_logger);


  wxLog::AddTraceMask(_T("clipboard"));

  // 134144 03-15-2011 MEM hiding the console messages in case we get something before we can check debug flags
  wxLog::EnableLogging(false); // we'll look at the debug flags and maybe turn it back on.

  consolefarm->SetArtProvider(new wxAuiActiveTabArt(&m_mgr));

  consolefarm->AddPage ( m_logCtrl, "Console" );

  m_mgr.AddPane( consolefarm, wxAuiPaneInfo().Name(wxT("Consoles")).Caption(wxT("Consoles")).
		 PaneBorder(true).MaximizeButton(true).MinimizeButton(true).CaptionVisible(false) ); // turned off caption 127976

  // create base farms for editors
   wxAuiNotebook * browserfarm = new wxAuiNotebook(this, IDE_BROWSERFARM,
				    wxDefaultPosition,
				    wxDefaultSize,
				    wxAUI_NB_TAB_SPLIT
				    | wxAUI_NB_TAB_MOVE
				    | wxAUI_NB_TAB_EXTERNAL_MOVE
				    | wxAUI_NB_SCROLL_BUTTONS
			// SPR 129429 Short term solution	    | wxAUI_NB_CLOSE_ON_ALL_TABS // | wxAUI_NB_CLOSE_BUTTON
				    | wxAUI_NB_WINDOWLIST_BUTTON
				    );

  browserfarm->SetName ("BrowserFarm" );
  SetWorkspaceNotebook(BROWSER_WORKSPACE, browserfarm);

  m_mgr.AddPane( browserfarm, wxAuiPaneInfo().Name(wxT("Browsers")).Caption(wxT("Browsers")).
		 PaneBorder(true).MaximizeButton(true).MinimizeButton(true).CaptionVisible(false) ); // turned off caption 127976
  browserfarm->SetArtProvider(new wxAuiActiveTabArt(&m_mgr));
  browserfarm->GetAuiManager().Connect( browserfarm->GetId(), wxEVT_COMMAND_AUINOTEBOOK_PAGE_CLOSE,
                          wxAuiNotebookEventHandler(IdeFrame::OnNotebookPageClose), NULL, this);
  // create editor farm
  wxAuiNotebook * editorfarm = new wxAuiNotebook(this, IDE_EDITORFARM,
				   wxDefaultPosition,
				   wxDefaultSize,
				   wxAUI_NB_TAB_SPLIT
				   | wxAUI_NB_TAB_MOVE
				   | wxAUI_NB_TAB_EXTERNAL_MOVE
				   | wxAUI_NB_SCROLL_BUTTONS
				   | wxAUI_NB_CLOSE_ON_ALL_TABS //   | wxAUI_NB_CLOSE_BUTTON
				   | wxAUI_NB_WINDOWLIST_BUTTON

				   );

  editorfarm->SetName ( "EditorFarm" );
  m_mgr.AddPane( editorfarm, wxAuiPaneInfo().Name(wxT("Editors")).
		 PaneBorder(true).MaximizeButton(true).MinimizeButton(true) );
  SetWorkspaceNotebook(EDITOR_WORKSPACE, editorfarm);

  editorfarm->SetArtProvider(new wxAuiActiveTabArt(&m_mgr));
  editorfarm->GetAuiManager().Connect( editorfarm->GetId(), wxEVT_COMMAND_AUINOTEBOOK_PAGE_CLOSE,
                          wxAuiNotebookEventHandler(IdeFrame::OnNotebookPageClose), NULL, this);

  // create editor farm
  wxAuiNotebook * immediatefarm = new wxAuiNotebook(this, IDE_IMMEDIATEFARM,
				   wxDefaultPosition,
				   wxDefaultSize,
				   wxAUI_NB_SCROLL_BUTTONS
				   | wxAUI_NB_CLOSE_ON_ALL_TABS
				   | wxAUI_NB_TAB_MOVE
				   | wxAUI_NB_TAB_EXTERNAL_MOVE
				   | wxAUI_NB_SCROLL_BUTTONS
				   | wxAUI_NB_WINDOWLIST_BUTTON

				   );

  immediatefarm->SetName ( "ImmediateFarm" );
  m_mgr.AddPane( immediatefarm, wxAuiPaneInfo().Name(wxT("Immediate")).
		 PaneBorder(true).MaximizeButton(false).MinimizeButton(false).CaptionVisible(false) );
  SetWorkspaceNotebook(IMMEDIATE_WORKSPACE, immediatefarm);

  immediatefarm->SetArtProvider(new wxAuiActiveTabArt(&m_mgr));
  immediatefarm->GetAuiManager().Connect( immediatefarm->GetId(), wxEVT_COMMAND_AUINOTEBOOK_PAGE_CLOSED,
                          wxAuiNotebookEventHandler(IdeFrame::OnNotebookPageClosed), NULL, this);
  immediatefarm->GetAuiManager().Connect( immediatefarm->GetId(), wxEVT_COMMAND_AUINOTEBOOK_PAGE_CLOSE,
                          wxAuiNotebookEventHandler(IdeFrame::OnNotebookPageClose), NULL, this);

  // m_mgr.GetPane(wxT("Browsers")).Hide();
  m_mgr.GetPane(wxT("Browsers")).Show().Left().Layer(1).Position(1).BestSize( wxSize(200,300) );

  /// 134144 03-15-2011 MEM first, show it all the way... this way the aui manager doesn't lose it when we
  /// double click to maximize the editor space
  m_mgr.GetPane(wxT("Consoles")).Show().Bottom().Layer(1).Position(1).BestSize( wxSize(300,IDE_WORKING_CONSOLE_HEIGHT) );
  m_mgr.GetPane(wxT("Editors")).Show().CenterPane();
  m_mgr.GetPane(wxT("Immediate")).Hide().Right().Layer(1).Position(1);
  m_mgr.Update(); // and make sure its all done.

  // Created containers

  m_docManager = new ewDocManager(wxDEFAULT_DOCMAN_FLAGS, true, IDE_IDEFRAME ); // Create a document manager

  m_docManager->SetEwdvDebug ( m_settings.GetLong("/Internal/DocMgr/Debug") ); // any debugging?
  if(!m_settings.GetBool("/Internal/DocMgr/Timestamp"))
  {
    wxLog::SetTimestamp( NULL );
  }
  m_frame_debug = m_settings.GetLong("/Internal/DocMgr/FrameDebug"); // 125695 internal debug
  m_poll_interval = m_settings.GetLong("/Internal/DocMgr/ProcessInterval"); // 125695 process polling
  m_client_message_debug = m_settings.GetLong("/Internal/DocMgr/ClientMessageDebug"); // 131473 internal client message debug

  // 134144 03-15-2011 MEM Rethink whether we want to turn on logging End Users should not see our debug logging.
  // DO NOT ENABLE LOGGING FOR END USERS!!!!! Instead add your special flag inside NeedsDebugLogging to get it working for you
  wxLog::EnableLogging(NeedsDebugLogging()); // if ANY of our debug flags are turned on, then enable logging
  if (!NeedsDebugLogging())/// 134144 03-15-2011 MEM now, hide it since we don't want users to see it unnecessarily
   {
     m_mgr.GetPane(wxT("Consoles")).Hide();
     m_mgr.Update(); // and make sure its all done.
   }

  InitMenusToolbars(); // depends on m_docManager (now), create intial menubar and toolbar assemblies

  Connect( EX_TAB_CLOSE_FILE_ID, wxEVT_COMMAND_MENU_SELECTED, wxCommandEventHandler(IdeFrame::MenuOp));
  Connect( EX_TAB_SAVE_FILE_ID, wxEVT_COMMAND_MENU_SELECTED, wxCommandEventHandler(IdeFrame::MenuOp));
  Connect( SAVEALL_MENU_ID, wxEVT_COMMAND_MENU_SELECTED, wxCommandEventHandler(IdeFrame::MenuOp));
  Connect( IDE_BROWSER_EXPAND_ALL, wxEVT_COMMAND_MENU_SELECTED, wxCommandEventHandler(IdeFrame::MenuOp));
  Connect( IDE_BROWSER_COLLAPSE_ALL, wxEVT_COMMAND_MENU_SELECTED, wxCommandEventHandler(IdeFrame::MenuOp));
  Connect( TEST_START_ID, wxEVT_COMMAND_MENU_SELECTED, wxCommandEventHandler(IdeFrame::MenuOp));

  Connect( EV_TAB_MAXIMIZE, wxEVT_COMMAND_MENU_SELECTED, wxCommandEventHandler(IdeFrame::MenuOp));
  Connect( EV_TAB_RESTORE, wxEVT_COMMAND_MENU_SELECTED, wxCommandEventHandler(IdeFrame::MenuOp));

  Connect(wxID_ANY, EVT_INDEXING_EVENT, wxCommandEventHandler(IdeFrame::OnIndexingEvent));

  m_mgr.Update();      // and make sure its all done.
  // "Created Menus, Toolbars"

  if( getFrameDebug() > 0 ) // 134144 03-15-2011 MEM
    wxLogMessage( wxT("Logging messages will appear here...") );

  // Create a ewdocview templates

   (void) new ewDocTemplate((ewDocManager *) m_docManager,
                ewDOCVIEW_FILE,
                _T("Source and Header"),
                m_settings.GetString("/App/SourceHeaderFilter"), // _T("*.cpp") _T("*.h"),
                _T(""),
                _T("cpp"),
                _T("IdeStcDocument"),
                _T("IdeStcView"),
                CLASSINFO(IdeStcDocument),
                CLASSINFO(IdeStcView),
                true, ewTEMPLATE_VISIBLE, ewHISTORY_FILE_SOURCE );
  // "Created Source Code and Header Template"

  (void) new ewDocTemplate((ewDocManager *) m_docManager, // doc manager ptr
			   ewDOCVIEW_FILE, ///< what type of object this template supports
			   _T("Source Code"),///< A short description of this template.
               m_settings.GetString("/App/SourceFilter"), // _T("*.cpp"), ///< The file filter (such as *.txt)
			   _T(""),      ///< The default directory for files of this type.
			   _T("cpp"),  ///< The default extension for files of this type.
			   _T("IdeStcDocument"), ///< The named type of the document
			   _T("IdeStcView"),///< The named type of the view
			   CLASSINFO(IdeStcDocument),///< Run-time class info for dynamic document creation
			   CLASSINFO(IdeStcView), ///< Run-time class info for dynamic view creation
               true, ewTEMPLATE_VISIBLE, ewHISTORY_FILE_SOURCE );
  // "Created Source Code Template"

  (void) new ewDocTemplate((ewDocManager *) m_docManager,
			   ewDOCVIEW_FILE,
			   _T("Source Header"),
			   m_settings.GetString("/App/HeaderFilter"), // _T("*.h"),
			   _T(""),
			   _T("h"),
			   _T("IdeStcDocument"),
			   _T("IdeStcView"),
			   CLASSINFO(IdeStcDocument),
			   CLASSINFO(IdeStcView),
			   true, ewTEMPLATE_VISIBLE, ewHISTORY_FILE_SOURCE );
  // "Created Source Header Template"


  (void) new ewDocTemplate((ewDocManager *) m_docManager,
			   ewDOCVIEW_FILE,
			   _T("Html"),
			   m_settings.GetString("/App/HtmlFilter"), // _T("*.html"),
			   _T(""),
			   _T("html"),
			   _T("IdeHtmlDocument"),
			   _T("IdeHtmlView"),
			   CLASSINFO(IdeHtmlDocument),
			   CLASSINFO(IdeHtmlView),
			   true, ewTEMPLATE_VISIBLE | ewTEMPLATE_NONEW | ewTEMPLATE_NOSAVE );
  // "Created Html Template"

  (void) new ewDocTemplate((ewDocManager *) m_docManager,
			   ewDOCVIEW_FILE,
			   _T("All files"),
			   m_settings.GetString("/App/AllFilter"), // _T("*"), // _T("*.*"),
			   _T(""),
			   _T("*"),
			   _T("IdeStcDocument"),
			   _T("IdeStcView"),
			   CLASSINFO(IdeStcDocument),
			   CLASSINFO(IdeStcView),
			   true, ewTEMPLATE_VISIBLE,ewHISTORY_FILE_SOURCE );
  // "Created Files Template"

  // unison test object
  (void) new ewDocTemplate((ewDocManager *) m_docManager, // m_documentManager
			   ewDOCVIEW_OBJECT,              // m_type
			   _T("Unison Test Object"),      // m_description
			   _T(""),                        // m_fileFilter
			   _T(""),            		 	  // m_directory
			   _T("TestGroup"),                   // The default extension for files of this type ( .cpp ) / 143556 MEM 2012-07-25
			      						  // for objects, it is the ev_type name, services, name of the service
                           _T("TestDocument"),            // m_docTypeName
                           _T("TestEditorView"),          // m_viewTypeName
                           CLASSINFO(TestDocument),       // m_docClassInfo
                           CLASSINFO(TestEditorView),     // m_viewClassInfo
                           true, ewTEMPLATE_VISIBLE | ewTEMPLATE_NONEW | ewTEMPLATE_NOSAVE,  // m_flags
                           ewHISTORY_FILE_TEST );          // m_menuEnables
  // "Created CTest Template"

  // unison test object
  (void) new ewDocTemplate((ewDocManager *) m_docManager, // m_documentManager
			   ewDOCVIEW_OBJECT,              // m_type
			   _T("Unison Concurrent Test Object"),      // m_description
			   _T(""),                        // m_fileFilter
			   _T(""),            		 	  // m_directory
			   _T("ConcurrentTestGroup"),                   // The default extension for files of this type ( .cpp ) / 143556 MEM 2012-07-25
        // for objects, it is the ev_type name, services, name of the service
           _T("CTestDocument"),            // m_docTypeName
           _T("CTestEditorView"),          // m_viewTypeName
           CLASSINFO(CTestDocument),       // m_docClassInfo
           CLASSINFO(CTestEditorView),     // m_viewClassInfo
           true, ewTEMPLATE_VISIBLE | ewTEMPLATE_NONEW | ewTEMPLATE_NOSAVE,  // m_flags
           ewHISTORY_FILE_CONCURRENT );          // m_menuEnables
  // "Created CTest Template"

    // unison test object
  (void) new ewDocTemplate((ewDocManager *) m_docManager, // m_documentManager
			   ewDOCVIEW_OBJECT,              // m_type
			   _T("Unison DeviceSetup Object"),      // m_description
			   _T(""),                        // m_fileFilter
			   _T(""),            		 	  // m_directory
			   _T("DeviceSetup"),            // default extension 
        // for objects, it is the ev_type name, services, name of the service
           _T("DeviceSetupDocument"),            // m_docTypeName
           _T("DeviceSetupView"),          // m_viewTypeName
           CLASSINFO(DeviceSetupDocument),       // m_docClassInfo
           CLASSINFO(DeviceSetupView),     // m_viewClassInfo
           true, ewTEMPLATE_VISIBLE | ewTEMPLATE_NONEW | ewTEMPLATE_NOSAVE,  // m_flags
           ewHISTORY_FILE_DEVICE_SETUP );          // m_menuEnables
  // "Created DeviceSetup Template"


  // unison LimitTable object
  (void) new ewDocTemplate((ewDocManager *) m_docManager, // m_documentManager
			   ewDOCVIEW_OBJECT,              // m_type
			   _T("Unison LimitTable Object"),      // m_description
			   _T(""),                        // m_fileFilter
			   _T(""),            		 	  // m_directory
			   _T("LimitTable"),                   // The default extension for files of this type ( .cpp )
											  // for objects, it is the ev_type name, services, name of the service
						   _T("LimitTableDocument"),            // m_docTypeName
						   _T("LimitTableView"),          // m_viewTypeName
						   CLASSINFO(LimitTableDocument),       // m_docClassInfo
						   CLASSINFO(LimitTableView),     // m_viewClassInfo
						   true,						//canReOpen
						   ewTEMPLATE_VISIBLE | ewTEMPLATE_NONEW | ewTEMPLATE_NOSAVE,  // m_flags
						    ewHISTORY_FILE_LIMITTABLE);          // use default m_menuEnables
  // "Created LimitTableTemplate"
  (void) new ewDocTemplate((ewDocManager *) m_docManager, // m_documentManager
                           ewDOCVIEW_OBJECT,              // m_type
                           _T("Function Call Object"),    // m_description
                           _T(""),                        // m_fileFilter
                           _T(""),                    // m_directory
                           _T("FunctionCall"),            // The default extension for files of this type ( .cpp )
                           // for objects, it is the ev_type name, services, name of the service
                           _T("FuncCallDocument"),        // m_docTypeName
                           _T("FuncCallView"),            // m_viewTypeName
                           CLASSINFO(FuncCallDocument),   // m_docClassInfo
                           CLASSINFO(FuncCallView),  // m_viewClassInfo
                           true, ewTEMPLATE_VISIBLE | ewTEMPLATE_NONEW | ewTEMPLATE_NOSAVE, // m_flags
                           ewHISTORY_FILE_FUNC_CALL);          // m_menuEnables
  // "Created Function Call Template"

  (void) new ewDocTemplate((ewDocManager *) m_docManager, // m_documentManager
                            ewDOCVIEW_OBJECT,              // m_type
                            _T("Wafer Descriptor Object"), // m_description
                            _T(""),                        // m_fileFilter
                            _T(""),                    // m_directory
                            _T("WaferDescriptor"),            // The default extension for files of this type ( .cpp )
                            // for objects, it is the ev_type name, services, name of the service
                            _T("WaferDescriptorDocument"),        // m_docTypeName
                            _T("WaferDescriptorView"),            // m_viewTypeName
                            CLASSINFO(WaferDescriptorDocument),   // m_docClassInfo
                            CLASSINFO(WaferDescriptorView),  // m_viewClassInfo
                            true, ewTEMPLATE_VISIBLE | ewTEMPLATE_NONEW | ewTEMPLATE_NOSAVE); // m_flags
   // "Created Wafer Descriptor Template"

  (void) new ewDocTemplate((ewDocManager *) m_docManager, // ths should be an object
                           ewDOCVIEW_OBJECT, // ewDOCVIEW_FILE, ewDOCVIEW_OBJECT or ewDOCVIEW_SERVICE
                           _T("Application Library Object"), // A short description of template
                           _T(""),      // The file filter (such as *.txt), unsed for obj & servs
                           _T(""),      // The default directory for files , unused for obj,servs.
                           _T("ApplicationLibrary"), // The default extension for files of this type ( .cpp )
                           // for objects, it is the ev_type name, services, name of the service
                           _T("AppLibDocument"), // editor creation information ....
                           _T("AppLibView"),
                           CLASSINFO(AppLibDocument),
                           CLASSINFO(AppLibView),
                           true, ewTEMPLATE_VISIBLE | ewTEMPLATE_NONEW | ewTEMPLATE_NOSAVE, ewHISTORY_FILE_APP_LIB );
  // "Created Application Library Template"
  (void) new ewDocTemplate((ewDocManager *) m_docManager, // doc manager ptr
                           ewDOCVIEW_OBJECT, ///< what type of object this template supports
                           _T("Outline Source Code"),///< A short description of this template.
                           m_settings.GetString("/App/SourceFilter"), // _T("*.cpp"), ///< The file filter (such as *.txt)
                           _T(""),      ///< The default directory for files of this type.
                           _T("ImmediateMode"),  ///< The default extension for files of this type.
                           _T("IdeOutlineDocument"), ///< The named type of the document
                           _T("IdeOutlineView"),///< The named type of the view
                           CLASSINFO(IdeOutlineDocument),///< Run-time class info for dynamic document creation
                           CLASSINFO(IdeOutlineView), ///< Run-time class info for dynamic view creation
                           true, ewTEMPLATE_VISIBLE, ewHISTORY_FILE_SOURCE );
  //true, ewTEMPLATE_VISIBLE | ewTEMPLATE_NONEW | ewTEMPLATE_NOSAVE, ewHISTORY_FILE_APP_LIB );
  // "Created Outline Source Code Template"


  (void) new ewDocTemplate((ewDocManager *) m_docManager, // create an application service
                           ewDOCVIEW_SERVICE, // ewDOCVIEW_FILE, ewDOCVIEW_OBJECT or ewDOCVIEW_SERVICE
                           _T("DebugService"), // A short description of template
                           _T("unused"),   // The file filter (such as *.txt), unsed for obj & servs
                           _T("unused"),   // The default directory for files, unused for obj,servs.
                           _T("DebugService"),// The default extension for files of this type ( .cpp )
                           // for objects, the ev_type name, for services, name of the service
                           _T("IdeDebugDocument"),
                           _T("IdeDebugView"),
                           CLASSINFO(IdeDebugDocument),
                           CLASSINFO(IdeDebugView),
                           false, ewTEMPLATE_NONEW | ewTEMPLATE_NOSAVE ); // template not visable
  // "Created DebugService Template"

  (void) new ewDocTemplate((ewDocManager *) m_docManager, // create an application service
                           ewDOCVIEW_SERVICE, // ewDOCVIEW_FILE, ewDOCVIEW_OBJECT or ewDOCVIEW_SERVICE
                           _T("Compile"),  // A short description of template
                           _T("unused"),   // The file filter (such as *.txt), unsed for obj & servs
                           _T("unused"),   // The default directory for files, unused for obj,servs.
                           _T("Compile"),  // The default extension, for services, name of the service
                           _T("IdeCompileDocument"),
                           _T("IdeCompileView"),
                           CLASSINFO(IdeCompileDocument),
                           CLASSINFO(IdeCompileView),
                           false, ewTEMPLATE_NONEW | ewTEMPLATE_NOSAVE ); // template not visable
  // "Created Compile Service Template"

  (void) new ewDocTemplate((ewDocManager *) m_docManager, // create an application service
                           ewDOCVIEW_SERVICE, // ewDOCVIEW_FILE, ewDOCVIEW_OBJECT or ewDOCVIEW_SERVICE
                           _T("FindInFilesService"),  // A short description of template
                           _T("unused"),   // The file filter (such as *.txt), unsed for obj & servs
                           _T("unused"),   // The default directory for files, unused for obj,servs.
                           _T("FindInFiles"),  // The default extension, for services, name of the service
                           _T("FindInFilesDocument"),
                           _T("FindInFilesView"),
                           CLASSINFO(FindInFilesDocument),
                           CLASSINFO(FindInFilesView),
                           false, ewTEMPLATE_NONEW | ewTEMPLATE_NOSAVE ); // template not visable
  // "Created Compile Service Template"
    { // TODO: Check to make sure this is ok
  SharedMemory::lock shmLock;
  setWatermarkFile(EV_CURTP->GetWatermarkFile()); // wait for lock to access EV_CURTP
  globalAppLibCache.Refresh(true);
    }
// MEM 2009-04-17 125276 removed building of Project Service  b/c removed IdeProject

  (void) new ewDocTemplate((ewDocManager *) m_docManager, // create an application service 118487
                           ewDOCVIEW_SERVICE, // ewDOCVIEW_FILE, ewDOCVIEW_OBJECT or ewDOCVIEW_SERVICE
                           _T("BrowserService"), // A short description of template
                           _T("unused"),   // The file filter (such as *.txt), unsed for obj & servs
                           _T("unused"),   // The default directory for files, unused for obj,servs.
                           _T("BrowserService"),// The default extension for files of this type ( .cpp )
                           // for objects, the ev_type name, for services, name of the service
                           _T("IdeBrowserDocument"),
                           _T("IdeFilesView"),
                           CLASSINFO(IdeBrowserDocument ),
                           CLASSINFO(IdeFilesView ),
                           false, ewTEMPLATE_NONEW | ewTEMPLATE_NOSAVE ); // template not visable
  // "Created Object Browser Service Template"

  (void) new ewDocTemplate((ewDocManager *) m_docManager, // m_documentManager
                              ewDOCVIEW_SERVICE,              // m_type
                              _T("Bin Object"), // m_description
                              _T(""),                        // m_fileFilter
                              _T(""),                    // m_directory
                              _T("Bin List"),            // The default extension for files of this type ( .cpp )
                              // for objects, it is the ev_type name, services, name of the service
                              _T("BinDocument"),        // m_docTypeName
                              _T("BinView"),            // m_viewTypeName
                              CLASSINFO(BinDocument),   // m_docClassInfo
                              CLASSINFO(BinView),  // m_viewClassInfo
                              true, ewTEMPLATE_NONEW | ewTEMPLATE_NOSAVE); // m_flags
     // "Created Bin Service Template"

  {
    // I moved the semaphore lock out of the GenerateDatabase to here. We will block when
    // opening the tool and we don't have the semaphore, but that will happen later as well.
    // so make sure we have something in the database.
    SharedMemory::lock shmLock;

  // Generate cache of files used for ctags and cscope
  ApplicationFileDatabase allFilesDB (ApplicationFileDatabase::AllFilesCache);
  allFilesDB.GenerateDatabase();
  ApplicationFileDatabase applicationFilesDB (ApplicationFileDatabase::ApplicationFilesCache);
  applicationFilesDB.GenerateDatabase();
  }

  (void) new ewDocTemplate((ewDocManager *) m_docManager, // 125883 create an application service
			   ewDOCVIEW_SERVICE, // ewDOCVIEW_FILE, ewDOCVIEW_OBJECT or ewDOCVIEW_SERVICE
			   _T("Cscope"),  // A short description of template
			   _T("unused"),   // The file filter (such as *.txt), unsed for obj & servs
			   _T("unused"),   // The default directory for files, unused for obj,servs.
			   _T("Cscope"),  // The default extension, for services, name of the service
			   _T("IdeCscopeDocument"),
			   _T("IdeCscopeView"),
			   CLASSINFO(IdeCscopeDocument),
			   CLASSINFO(IdeCscopeView),
			   false, ewTEMPLATE_NONEW | ewTEMPLATE_NOSAVE ); // template not visable


  (void) new ewDocTemplate((ewDocManager *) m_docManager, // 125883 create an dtags service
			   ewDOCVIEW_SERVICE, // ewDOCVIEW_FILE, ewDOCVIEW_OBJECT or ewDOCVIEW_SERVICE
			   _T("Ctags"),  // A short description of template
			   _T("unused"),   // The file filter (such as *.txt), unsed for obj & servs
			   _T("unused"),   // The default directory for files, unused for obj,servs.
			   _T("Ctags"),  // The default extension, for services, name of the service
			   _T("IdeCtagsDocument"),
			   _T("IdeCtagsView"),
			   CLASSINFO(IdeCtagsDocument),
			   CLASSINFO(IdeCtagsView),
			   false, ewTEMPLATE_NONEW | ewTEMPLATE_NOSAVE ); // template not visable

  (void) new ewDocTemplate((ewDocManager *) m_docManager, // 135693  create an global paths service
			   ewDOCVIEW_SERVICE, // ewDOCVIEW_FILE, ewDOCVIEW_OBJECT or ewDOCVIEW_SERVICE
			   _T("GlobalPaths"),  // A short description of template
			   _T("unused"),   // The file filter (such as *.txt), unsed for obj & servs
			   _T("GlobalPaths"),   // The default directory for files, unused for obj,servs.
			   _T("GlobalPaths"),  // The default extension, for services, name of the service
			   _T("GlobalPathDocument"),
			   _T("GlobalPathView"),
			   CLASSINFO(GlobalPathDocument),
			   CLASSINFO(GlobalPathView),
			   true, ewTEMPLATE_NONEW | ewTEMPLATE_NOSAVE ); // template not visable

  // hack in multiple plot workspaces as named service because
  // the definition of a ewDOCVIEW_OBJECT is ONLY an enVision object type, and
  // it was too detailed to make this cover other types of objects :( 133179
  IdeApplication *app = (IdeApplication *)wxTheApp;
  int pws = 0, pnum = app->NumPlotWsNames();
  for ( pws = 0; pws< pnum; pws++)
    {
      (void) new ewDocTemplate((ewDocManager *) m_docManager, // 133179 create a plot prototype
			       ewDOCVIEW_SERVICE, // ewDOCVIEW_FILE, ewDOCVIEW_OBJECT or ewDOCVIEW_SERVICE
			       _T(app->PlotWsName(pws)),  // A short description of template
			       _T("*.upw;*.upl"),      // The file filter (such as *.txt), unsed for obj & servs
			       _T(""),   // The default directory for files, unused for obj,servs.
			       _T(app->PlotWsName(pws)), // _T("DataAnalysis"), // name of the service
			       _T("IdePlotDocument"),
			       _T("IdePlotView"),
			       CLASSINFO(IdePlotDocument),
			       CLASSINFO(IdePlotView),
			       ewTEMPLATE_NONEW | ewTEMPLATE_NOSAVE ); // template not visable
    }

  (void) new ewDocTemplate((ewDocManager *) m_docManager, 
			   ewDOCVIEW_SERVICE, // ewDOCVIEW_FILE, ewDOCVIEW_OBJECT or ewDOCVIEW_SERVICE
			   _T("ObjectPrivacy"),  // A short description of template
			   _T("unused"),   // The file filter (such as *.txt), unsed for obj & servs
			   _T("unused"),   // The default directory for files, unused for obj,servs.
			   _T("ObjectPrivacy"),  // The default extension, for services, name of the service
			   _T("PrivacyFlagDocument"),
			   _T("PrivacyFlagView"),
			   CLASSINFO(PrivacyFlagDocument),
			   CLASSINFO(PrivacyFlagView),
			   true, ewTEMPLATE_NONEW | ewTEMPLATE_NOSAVE ); // template not visable

  // project fie history
  //m_project_history = new ewDocHistory( 9, TOOLS_APP_LIB_DYNAMIC );
  //
  m_project_history = new ewDocHistory( 9, TOOLS_LIMITTABLE_DYNAMIC);
  m_project_history->Load ( *m_settings.GetConfig() );

  m_docManager->SetFileHistoryViewMode ((ewFilenameViewType) m_settings.GetLong("/App/FileHistoryView") );

  // configure each of the histories starting with app lib
  m_docManager->FileHistoryUseMenu( ewHISTORY_FILE_APP_LIB, m_docManager->GetMenuManager()->find_menu_by_name("Application Library"),
                                    5, TOOLS_APP_LIB_DYNAMIC ); // have 5 recent files/objects in file menu
  m_docManager->FileHistoryLoad (ewHISTORY_FILE_APP_LIB, *m_settings.GetConfig() );

  m_docManager->FileHistoryUseMenu( ewHISTORY_FILE_SOURCE, m_docManager->GetMenuManager()->find_menu_by_name("Source Editors"),
                                    5, TOOLS_SOURCE_DYNAMIC ); // have 5 recent files/objects in file menu
  m_docManager->FileHistoryLoad (ewHISTORY_FILE_SOURCE, *m_settings.GetConfig() );

  m_docManager->FileHistoryUseMenu( ewHISTORY_FILE_FUNC_CALL, m_docManager->GetMenuManager()->find_menu_by_name("FunctionCall Editors"),
                                    5, TOOLS_FUNC_DYNAMIC ); // have 5 recent files/objects in file menu
  m_docManager->FileHistoryLoad (ewHISTORY_FILE_FUNC_CALL, *m_settings.GetConfig() );

  m_docManager->FileHistoryUseMenu( ewHISTORY_FILE_TEST, m_docManager->GetMenuManager()->find_menu_by_name("Test Editors"),
                                    5, TOOLS_TEST_DYNAMIC ); // have 5 recent files/objects in file menu
  m_docManager->FileHistoryLoad (ewHISTORY_FILE_TEST, *m_settings.GetConfig() );

  m_docManager->FileHistoryUseMenu( ewHISTORY_FILE_CONCURRENT, m_docManager->GetMenuManager()->find_menu_by_name("ConcurrentTest Editors"),
                                    5, TOOLS_CONCURRENT_DYNAMIC ); // have 5 recent files/objects in file menu
  m_docManager->FileHistoryLoad (ewHISTORY_FILE_CONCURRENT, *m_settings.GetConfig() );


  m_docManager->FileHistoryUseMenu( ewHISTORY_FILE_DEVICE_SETUP, m_docManager->GetMenuManager()->find_menu_by_name("DeviceSetup Editors"),
                                    5, TOOLS_DEVICE_SETUP_DYNAMIC ); // have 5 recent files/objects in file menu
  m_docManager->FileHistoryLoad (ewHISTORY_FILE_DEVICE_SETUP, *m_settings.GetConfig() );

  m_docManager->FileHistoryUseMenu( ewHISTORY_FILE_LIMITTABLE, m_docManager->GetMenuManager()->find_menu_by_name("LimitTable Editors"),
                                    5, TOOLS_LIMITTABLE_DYNAMIC ); // have 5 recent files/objects in file menu
  m_docManager->FileHistoryLoad (ewHISTORY_FILE_LIMITTABLE, *m_settings.GetConfig() );
  // get editor line number settings from config and condition the menu setting
  GetMenuBar()->Check ( LINENUMBERS_MENU_ID, m_settings.GetBool ("/TextEditor/LineNumbers" ) );
  GetMenuBar()->Check ( VALUE_MENU_ID,  true  );

  // "Configure Document History"

  m_findReplaceData = new wxFindReplaceData(wxFR_DOWN);
  m_dlgFindReplace = new TTFindReplaceDialog ( this, m_findReplaceData, _T("Find/Replace"),
                                           wxDEFAULT_DIALOG_STYLE | wxFR_NOUPDOWN | wxFR_REPLACEDIALOG );
  m_dlgFindReplace->Centre();
  m_dlgFindReplace->Show(false);

  // "Configure Replace service"

  // m_docManager->CreateService( "Project", wxDOC_SILENT ); // start a projectbrowser
  m_docManager->CreateService( "BrowserService", wxDOC_SILENT ); // start a filebrowser
  //  m_docManager->CreateService( "Directory", wxDOC_SILENT ); // start a filebrowser
  IdeCtagsDocument *ctags_doc = (IdeCtagsDocument *)m_docManager->CreateService( "Ctags", wxDOC_SILENT ); // start a filebrowser

  //  m_docManager->CreateService( "DataAnalysis-Alpha", wxDOC_SILENT ); // the plot prototype bring it up at tool start for now

  int narg = 0; // test code - remove later
#ifdef DEBUGSPAM
  wxLogMessage( wxT("TestTool Command line args are:") );
#endif
  for( narg = 0;  narg < wxTheApp->argc; narg ++)
  {
#ifdef DEBUGSPAM
    wxLogMessage( wxT("[%d] %s"), narg, wxTheApp->argv[narg] );
#endif
    if( strcmp ( wxTheApp->argv[narg], "-shmptr") == 0 ) // found parent comm
    {

      if( narg+1 == wxTheApp->argc ) // no parent wid
      {
        // error -- no next arg! exit
      }
      else
      {

        // don't do anything stupid here. We do not have a valid WindowID until we go
        // through ::OnTimer.

        SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
        if (tryShmLock ) // is the semaphore avaliable?
        {
        EV_CommPtr ss ( wxTheApp->argv[narg+1] );
        parent_comm = ss.dref();

#ifdef DEBUGSPAM
        wxLogMessage( wxT("parent_comm resolved to : %x"), (int)parent_comm );
#endif

        /// for debugging start-up issues, define UTL_IDE_ENV before starting
        signed int wait_here_delay = m_settings.GetLong("/Internal/DocMgr/StartUpDelay");
        if(wait_here_delay > 0)
        {
          wxString message = wxT("TestTool /Internal/DocMgr/StartUpDelay is set to ");
          wait_here(wait_here_delay, message);
        }
        }
        // entree handling code went to OnTimer
      }
    }
  }

  // apply the geometry settings we last saved
  ApplyGeometry();
  ex_menubar_manager * menu_bar_manager = GetDocManager()->GetMenuManager();
  exIdHandles viewMenuHandles;

  viewMenuHandles.Add( DEBUG_START_ID );
  menu_bar_manager->enable_on(viewMenuHandles);

  SetStatusText ( "" ); // done.
  ChangeSiteID( getSiteNumber() );
  SetToolTipEnable(this, GetShowToolTips(), m_settings.GetLong(wxT("/Appearance/ToolTips/Delay")));
  // Determnine whether to get the setup from profile or from test program
  if (EV_CURTP->isShowTagNameUpdated() == TRUE)
	  GetMenuBar()->Check(ENABLE_TAGNAME_MENU_ID, EV_CURTP->GetShowTagName());
  else
      GetMenuBar()->Check(ENABLE_TAGNAME_MENU_ID, m_settings.GetBool(wxT("/TestEditor/TagName")));
  SetShowTagName(GetMenuBar()->IsChecked(ENABLE_TAGNAME_MENU_ID));

  GetMenuBar()->Check (SERVICE_BIF_SERIAL_ID, EV_CURTP->GetBIFGroupSerialMode());
  GetMenuBar()->Check (SERVICE_BIF_DEBUG_ID, EV_CURTP->GetBIFGroupDebugMode());
  GetMenuBar()->Check (SERVICE_PERF_TUNE_ID, EV_CURTP->GetBIFTuningMode()); //  151024 add performance tuning
  GetMenuBar()->Check (SERVICE_EXTVALIDATION_ID, EV_CURTP->GetExtendedValidationMode ()); // 152370 stinger extended validation
  GetMenuBar()->Check (SERVICE_DISCOMPRESSION_ID, EV_CURTP->GetDisableAllCompression());  //161328 Add Disable All Compression check box


  // Creating GPBridge instance
  m_gpDBManager = new stgcore::LSP::GpDbManagerImpl();

  SwitchStcTab(NULL, "");

  if (!stgcore::Encryption::IsProtectedProgram())
  {
    const char* testProgPath = nullptr;
    {
      SharedMemory::lock shmLock;
      testProgPath = EV_CURTP->GetAioDefaultPath();
      LSP::WriteCompileCommandsFile();
    }
    LSP::LSPInterface::instance().SetInitializeOptions(testProgPath ?: "", LSP::GetTemporaryDir(), LSP::GetExtraFlags());
    LSP::LSPInterface::instance().Start();
  }

  ToolManager *toolman = ToolManager::GetInstance();
  if (toolman)
  {
	// we must tell the tool manager to read the config.xml files
	// this can only occur AFTER the tester/simulator has started
	// since it expects to find its ui.log file in the tester
	// directory
	toolman->LoadConfigFiles();

	/// Obtain all launch points for a parent tool:
	try
	{
	  // the name passed in is case sensitive.
	  mylaunchpoints = toolman->GetLaunchPoints("testtool");
            for (auto it = mylaunchpoints.begin(); it != mylaunchpoints.end(); ++it)
            {
                if (it->GetObjectType().empty())
                {
                    myCharToolLaunchPoint = *it;
                    break;
                }
            }
    }
	catch (std::exception& ex)
	{
	  // this is only worth knowing about if the user was expecting a launch point.
	  // most users won't be.
	  if (ex.what())
	  {
		// fprintf(stderr, "%s\n", ex.what());
	  }
	}
  }

  remoteDebugRefresh();
  ApplyLayout();

  if (!m_wakeUpTimer.IsRunning())
    m_wakeUpTimer.Start( getPollInterval() );
}


void IdeFrame::SaveGeometry()
{
    wxSize mainSize= GetSize();
    wxPoint mainPosition = GetPosition();
    m_settings.ObtainLong( "/Appearance/Geometry/height", 0, mainSize.GetHeight());
    m_settings.ObtainLong( "/Appearance/Geometry/width", 0, mainSize.GetWidth());
    m_settings.ObtainLong( "/Appearance/Geometry/x", 0, mainPosition.x);
    m_settings.ObtainLong( "/Appearance/Geometry/y", 0, mainPosition.y);
}

void IdeFrame::ApplyGeometry()
{
  wxSize mainSize;
  wxPoint mainPosition;
  mainSize.SetHeight(m_settings.GetLong(wxT("/Appearance/Geometry/height")));
  mainSize.SetWidth(m_settings.GetLong( wxT("/Appearance/Geometry/width")));
  mainPosition.x = m_settings.GetLong( wxT("/Appearance/Geometry/x"));
  mainPosition.y = m_settings.GetLong( wxT("/Appearance/Geometry/y"));
  SetSize(mainPosition.x, mainPosition.y, mainSize.GetWidth(), mainSize.GetHeight());
}

// caller must get the semaphore before calling
void IdeFrame::AddLibraryStatus(BaseSymbol*bs)
{
  UTL_ApplicationLibrary *alo = (UTL_ApplicationLibrary*)bs;
  if(alo)
  {
    globalAppLibCache.AddLibraryStatus(alo);
  }
}

size_t IdeFrame::NumImmediateTabs()
{
  wxAuiNotebook *farmImm = (wxAuiNotebook *)wxWindow::FindWindowById(IDE_IMMEDIATEFARM);

  if(farmImm && m_mgr.GetPane(wxT("Immediate")).IsShown())
  {
      return farmImm->GetPageCount();
  }
  return 0;
}

void IdeFrame::HideImmediateNotebook()
{
  if(m_mgr.GetPane(wxT("Immediate")).IsShown())
  {
      // Close all notebooks
      wxAuiNotebook *farmImm = (wxAuiNotebook *)wxWindow::FindWindowById(IDE_IMMEDIATEFARM);
      for(int idx = NumImmediateTabs() - 1; idx >= 0; idx--)
      {
          wxWindow *page = farmImm->GetPage(idx);
          if(page && page->IsKindOf(CLASSINFO(IdeOutlinePanel)))
          {
              IdeOutlinePanel *panel = (IdeOutlinePanel*)page;
              IdeOutlineView *view = (IdeOutlineView*)panel->GetView();
              IdeOutlineDocument *doc = (IdeOutlineDocument*)panel->GetDocument();
              wxWindow *wnd = NULL;

              if(view != NULL && doc != NULL)
              {
                  wnd = (wxWindow*)view->GetEditor();
              }

              if(wnd)
              {
                  startClosing(panel, view);
                  if(!m_docManager->CloseDocument(doc))
                  {
                      cancelClosing(panel, view);
                  }
                  else
                  {
                      farmImm->DeletePage(idx);
                  }
              }
          }
      }

      HideImmediateNotebookPane();

  }
}

void IdeFrame::HideImmediateNotebookPane(bool force)
{
  if(!global_is_exiting && m_mgr.GetPane(wxT("Immediate")).IsShown())
  {
    if(NumImmediateTabs() == 0 || force)
    {
        m_mgr.GetPane(wxT("Immediate")).Hide();
        m_mgr.Update();
    }
  }
  GetMenuBar()->Check ( WINDOW_SHOW_IMMEDIATE, m_mgr.GetPane(wxT("Immediate")).IsShown() );
}

void IdeFrame::ImmediateObjectDeleted(const BaseSymbol *imm)
{
	if(m_immediateTemporary != NULL && m_immediateTemporary == imm)
	{
		m_immediateTemporary = NULL;
  }
}

void IdeFrame::ShowImmediateNotebook()
{
  wxAuiNotebook *farmStc = (wxAuiNotebook *)wxWindow::FindWindowById(IDE_EDITORFARM);
  wxSize sz (-1, -1);

  if(farmStc && !m_mgr.GetPane(wxT("Immediate")).IsShown())
  {
      sz = farmStc->GetClientSize().Scale(0.5, 1);
      m_mgr.GetPane(wxT("Immediate")).Show().Right().MinSize( sz );
      m_mgr.GetPane(wxT("Immediate")).Show().Right().BestSize( sz );
      m_mgr.Update();
      m_mgr.GetPane(wxT("Immediate")).Show().Right().MinSize( wxSize(-1, -1) );
  }
}

void IdeFrame::CreateImmediateNotebook( const BaseSymbol * imo, const ewContext * context )
{
	bool isDebug = false;
	ewDocManager *docman = GetDocManager();
	if(docman)
	{
		IdeDebugDocument *debugdoc = (IdeDebugDocument*)docman->FindDocument("DebugService", ewDOCVIEW_SERVICE );
		if(debugdoc)
		{
			isDebug = debugdoc->GetDebuggerOn();
		}
	}

  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
	if(UnisonCanAccessSharedMemory() && tryShmLock && isDebug && (!stgcore::Encryption::IsProtectedProgram() || (stgcore::Encryption::IsProtectedProgram() && stgcore::Encryption::IsRemoteDebug())))
	{
		IdeApplication *app = (IdeApplication *)wxTheApp;
		BaseSymbol* bs = const_cast<BaseSymbol*>(imo);
		if(!bs)
		{
			// Lets try to find at least one existing IM object
			int num = TR_GetNumOfNames ( EV_IMM_MODE );
			BaseSymbol** obj_list = new BaseSymbol*[ num ];
			memset( obj_list, 0, sizeof( BaseSymbol* ) * num );
			int numobj = EV_GetObjectPtrList( obj_list, num, EV_IMM_MODE, NULL, TRUE );

			if(m_immediateTemporary != NULL)
			{
				bs = m_immediateTemporary;
			}
			else if(numobj > 0)
			{
				// There is at least one IM object
				for(int im = 0; im < numobj; im++)
				{
					if(obj_list[im] != NULL)
					{
						bs = obj_list[0];
						break;
					}
				}
			}

			delete [] obj_list;
			obj_list = NULL;

			if(bs == NULL)
			{
				// There is no IM object at this point
				// Create new IM object named "Immediate_%SomeIndex%" in range [0;255]
				for(int i = 0; i < 256; i++)
				{
					wxString bsName = i == 0 ? wxString("ImmediateMode") : wxString::Format("ImmediateMode_%d", i);
					bs = TR_FindSymbol(bsName);
					if(bs == NULL)
					{
						// Good to create
						bs = ewObjectFactory(bsName, EV_IMM_MODE);
						if(bs != NULL)
						{
							if (app)
							{
								app->SetCreatedBaseSymbol(bs);
							}
							break;
						}
					}
					else if(bs->GetType() == EV_IMM_MODE)
					{
						// There is an IM object, do nothing code will examin it later
						// [It is not possible to get here, but leave it for safety]
						break;
					}
					// else reset variables and skip to next index
					bs = NULL;
				}
			}
		}

		if(bs && bs->GetType() == EV_IMM_MODE) // Extra checking, is it Imm Object?
		{
			IdeFrame *frame = ( IdeFrame *)wxWindow::FindWindowById (IDE_IDEFRAME );
			if(!bs->AmIRegistered() && WindowID != 0)
			{
				bs->Register();
			}
      SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
			if(docman &&  tryShmLock)
			{
				docman->CreateObject ( bs->GetName(), context, wxDOC_SILENT, ewOS_OBJIMMMODE );
			}
			frame->SetCurrentObject(NULL);
		}

		GetMenuBar()->Check ( WINDOW_SHOW_IMMEDIATE, m_mgr.GetPane(wxT("Immediate")).IsShown() );
	}
}

void IdeFrame::MaximizePane(wxAuiNotebook* nb, wxAuiPaneInfo& pane)
{
  // we want who ever is currently maximized. it will need to be restored before
   // we can maximize the next one. Otherwise we loose panes
  wxAuiPaneInfoArray& panes = m_mgr.GetAllPanes();

  for(int ii = 0; ii < panes.GetCount(); ii++)
   {
     if(panes[ii].IsMaximized())
     {
       m_mgr.RestorePane(panes[ii]);

       // this is not a toggle. sometimes the RestorePane hides the browser
       m_mgr.GetPane(wxT("Browsers")).Show(m_browser_state);
       break;
     }
   }
     // re-cache browser state so we know how to return it when we restore
    m_browser_state = m_mgr.GetPane(wxT("Browsers")).IsShown();
    m_mgr.MaximizePane(pane);

    if(nb)
     {
       int selection = nb->GetSelection();
        wxWindow * win = nb->GetPage(selection);
        if(!pane.HasFlag(wxAuiPaneInfo::optionActive))
        {
          m_mgr.ActivatePane(win);
        }
     }
}

void IdeFrame::RestorePane(wxAuiNotebook* nb, wxAuiPaneInfo& pane)
{
  m_mgr.RestorePane(pane);

  // this is not a toggle. sometimes the RestorePane hides the browser
  m_mgr.GetPane(wxT("Browsers")).Show(m_browser_state);

  if(nb)
  {
    int selection = nb->GetSelection();
     wxWindow * win = nb->GetPage(selection);
     if(!pane.HasFlag(wxAuiPaneInfo::optionActive))
     {
       m_mgr.ActivatePane(win);
     }
  }
}



void IdeFrame::OnDClick(wxAuiNotebookEvent& event)
{
  wxAuiNotebook* nb = static_cast<wxAuiNotebook*>(event.GetEventObject());

  // we want who ever is currently maximized. the will need to be restored before
  // we can maximize the next one

  if(nb && nb == GetBrowserFarm() && event.GetEventObject()->IsKindOf(CLASSINFO(wxAuiNotebook)))
  {
    if(m_mgr.GetPane(wxT("Browsers")).IsMaximized())
    {
      RestorePane(nb, m_mgr.GetPane(wxT("Browsers")));
    }
    else{
      MaximizePane(nb, m_mgr.GetPane(wxT("Browsers")));
    }
  }
  else if(nb && nb == GetConsoleFarm() && event.GetEventObject()->IsKindOf(CLASSINFO(wxAuiNotebook)))
  {
    if(m_mgr.GetPane(wxT("Consoles")).IsMaximized())
    {
      RestorePane(nb, m_mgr.GetPane(wxT("Consoles")));
    }
    else{
      MaximizePane(nb, m_mgr.GetPane(wxT("Consoles")));
    }
  }
  else if(nb && nb == GetEditorFarm() && event.GetEventObject()->IsKindOf(CLASSINFO(wxAuiNotebook)))
  {
    if(m_mgr.GetPane(wxT("Editors")).IsMaximized())
     {
       RestorePane(nb, m_mgr.GetPane(wxT("Editors")));
     }
     else{
       MaximizePane(nb, m_mgr.GetPane(wxT("Editors")));
     }
  }
  else if(nb && nb == GetImmediateFarm() && event.GetEventObject()->IsKindOf(CLASSINFO(wxAuiNotebook)))
  {
    if(m_mgr.GetPane(wxT("Immediate")).IsMaximized())
     {
       RestorePane(nb, m_mgr.GetPane(wxT("Immediate")));
     }
     else{
       MaximizePane(nb, m_mgr.GetPane(wxT("Immediate")));
     }
  }

   m_mgr.Update(); // and make sure its all done

   // update the menu
   GetMenuBar()->Check ( WINDOW_SHOW_BROWSERS, m_mgr.GetPane(wxT("Browsers")).IsShown() );
   GetMenuBar()->Check ( WINDOW_SHOW_IMMEDIATE, m_mgr.GetPane(wxT("Immediate")).IsShown() );
}


void IdeFrame::OnRightMouse(wxAuiNotebookEvent& event)
{
  wxMenu menuPopup;
  int selection = event.GetSelection();
  wxAuiNotebook* nb = static_cast<wxAuiNotebook*>(event.GetEventObject());
  wxAuiManager *mgr = GetAui();
  if(mgr == NULL){return;}

  wxMenuItem* menuItem = NULL;

  // for now, we only provide the pop-up menu on the editor workspace
  if(nb && nb == GetEditorFarm() && event.GetEventObject()->IsKindOf(CLASSINFO(wxAuiNotebook)))
  {
    wxWindow * win = nb->GetPage(selection);
    if(!mgr->GetPane(wxT("Editors")).HasFlag(wxAuiPaneInfo::optionActive))
    {
      mgr->ActivatePane(win);
    }

    ewView * someView = m_docManager->WindowToView( win );
    if(someView && someView->GetDocument())
    {
      ewDocument * someDocument = someView->GetDocument();
      wxString title = wxT("&Save ");

      wxString printableName;
      someDocument->GetPrintableName(printableName);

      if(someDocument->GettemplateType() != ewDOCVIEW_SERVICE &&
         someDocument->GettemplateType() != ewDOCVIEW_UNKNOWN)
      {
        title += printableName;
      }
      menuItem =  new wxMenuItem(&menuPopup, EX_TAB_SAVE_FILE_ID, title);
      menuPopup.Append(menuItem);
      menuItem->Enable(someDocument->GettemplateType() ==  ewDOCVIEW_FILE);

      title = wxT("&Close ");
      bool canReOpen = false;
      if(someDocument->GetDocumentTemplate()->CanReOpen())
      {
        title += printableName;
        canReOpen = true;
      }
      menuItem =  new wxMenuItem(&menuPopup, EX_TAB_CLOSE_FILE_ID, title);
      menuPopup.Append(menuItem);
      menuItem->Enable(canReOpen &&!printableName.IsEmpty());

      menuPopup.AppendSeparator();

      menuItem =  new wxMenuItem(&menuPopup, SAVEALL_MENU_ID, wxT("Save A&ll"));
      menuPopup.Append(menuItem);

      menuItem =  new wxMenuItem(&menuPopup, CLOSE_ALL_MENU_ID, wxT("Close &All"));
      menuPopup.Append(menuItem);


      menuPopup.AppendSeparator();

      menuItem =  menuPopup.Append( EV_TAB_MAXIMIZE, wxT("&Maximize"), wxT("Maximize this panel"));
      bool maxed = mgr->GetPane(wxT("Editors")).IsMaximized();
      menuItem->Enable(!maxed);

      menuItem =  menuPopup.Append( EV_TAB_RESTORE, wxT("&Default Layout"), wxT("Restore the default layout"));
      menuItem->Enable(maxed);

      SetSticky(someDocument, someView);// hold on to our target document as necessary
      PopupMenu(&menuPopup); // do context command here
      SetSticky(NULL, NULL); // clear our target document
    }
    // tell it that the even was NOT skipped
    event.Skip(false);
  }
  else if(nb && nb == GetBrowserFarm() && event.GetEventObject()->IsKindOf(CLASSINFO(wxAuiNotebook)))
  {
    wxWindow * win = nb->GetPage(selection);
    if(!mgr->GetPane(wxT("Browsers")).HasFlag(wxAuiPaneInfo::optionActive))
    {
      mgr->ActivatePane(win);
    }

    ewView * someView = m_docManager->WindowToView( win );
    if(someView && someView->GetDocument())
    {
      menuPopup.Append( IDE_BROWSER_EXPAND_ALL, wxT("Expan&d All"), wxT("Expand all folders"));
      menuPopup.Append( IDE_BROWSER_COLLAPSE_ALL, wxT("Collap&se All"), wxT("Collapse all folders"));

      menuPopup.AppendSeparator();

      menuItem = menuPopup.Append( EV_TAB_MAXIMIZE, wxT("&Maximize"), wxT("Maximize this panel"));
      bool maxed = mgr->GetPane(wxT("Browsers")).IsMaximized();
      menuItem->Enable(!maxed);
      menuItem = menuPopup.Append( EV_TAB_RESTORE, wxT("&Default Layout"), wxT("Restore the default layout"));
      menuItem->Enable(maxed);

      ewDocument * someDocument = someView->GetDocument();

      SetSticky(someDocument, someView);// hold on to our target document as necessary
      PopupMenu(&menuPopup); // do context command here
      SetSticky(NULL, NULL); // clear our target document
    }

    // tell it that the even was NOT skipped
    event.Skip(false);
  }
  else if(nb && nb == GetConsoleFarm() && event.GetEventObject()->IsKindOf(CLASSINFO(wxAuiNotebook)))
  {
    wxWindow * win = nb->GetPage(selection);
    if(!mgr->GetPane(wxT("Consoles")).HasFlag(wxAuiPaneInfo::optionActive))
    {
      mgr->ActivatePane(win);
    }

    wxMenuItem*  menuItem = menuPopup.Append( EV_TAB_MAXIMIZE, wxT("&Maximize"), wxT("Maximize this panel"));
    bool maxed = mgr->GetPane(wxT("Consoles")).IsMaximized();
    menuItem->Enable(!maxed);
    menuItem = menuPopup.Append( EV_TAB_RESTORE, wxT("&Default Layout"), wxT("Restore the default layout"));
    menuItem->Enable(maxed);

    PopupMenu(&menuPopup); // do context command here

    // tell it that the even was NOT skipped
    event.Skip(false);
  }
  else if(nb && nb == GetImmediateFarm() && event.GetEventObject()->IsKindOf(CLASSINFO(wxAuiNotebook)))
  {
    wxWindow * win = nb->GetPage(selection);
    if(!mgr->GetPane(wxT("Immediate")).HasFlag(wxAuiPaneInfo::optionActive))
    {
      mgr->ActivatePane(win);
    }

    ewView * someView = m_docManager->WindowToView( win );
    if(someView && someView->GetDocument())
    {
      ewDocument * someDocument = someView->GetDocument();
      wxString title = wxT("&Save ");

      wxString printableName;
      someDocument->GetPrintableName(printableName);

      if(someDocument->GettemplateType() != ewDOCVIEW_SERVICE &&
         someDocument->GettemplateType() != ewDOCVIEW_UNKNOWN)
      {
        title += printableName;
      }
      menuItem =  new wxMenuItem(&menuPopup, EX_TAB_SAVE_FILE_ID, title);
      menuPopup.Append(menuItem);
      menuItem->Enable(someDocument->GettemplateType() ==  ewDOCVIEW_FILE);

      title = wxT("&Close ");
      bool canReOpen = false;
      if(someDocument->GetDocumentTemplate()->CanReOpen())
      {
        title += printableName;
        canReOpen = true;
      }
      menuItem =  new wxMenuItem(&menuPopup, EX_TAB_CLOSE_FILE_ID, title);
      menuPopup.Append(menuItem);
      menuItem->Enable(canReOpen &&!printableName.IsEmpty());

      menuPopup.AppendSeparator();

      menuItem =  new wxMenuItem(&menuPopup, SAVEALL_MENU_ID, wxT("Save A&ll"));
      menuPopup.Append(menuItem);

      menuItem =  new wxMenuItem(&menuPopup, CLOSE_ALL_MENU_ID, wxT("Close &All"));
      menuPopup.Append(menuItem);


      menuPopup.AppendSeparator();

      menuItem =  menuPopup.Append( EV_TAB_MAXIMIZE, wxT("&Maximize"), wxT("Maximize this panel"));
      bool maxed = mgr->GetPane(wxT("Editors")).IsMaximized();
      menuItem->Enable(!maxed);

      menuItem =  menuPopup.Append( EV_TAB_RESTORE, wxT("&Default Layout"), wxT("Restore the default layout"));
      menuItem->Enable(maxed);

      SetSticky(someDocument, someView);// hold on to our target document as necessary
      PopupMenu(&menuPopup); // do context command here
      SetSticky(NULL, NULL); // clear our target document
    }
    // tell it that the even was NOT skipped
    event.Skip(false);
  }
}

signed int IdeFrame::getPollInterval() const  ///< 125695 process polling interval
{
  return m_poll_interval;
}

int IdeFrame::GetClientMessageDebug() const ///<131473 client message internal debug
{
  return m_client_message_debug;
}

int IdeFrame::getFrameDebug() const ///< 125695 internal debug text enable
{
  return m_frame_debug;
}

// // Forward command events to the current ewDocView (from richtext sample program.)
// // but the REAL idea here is to forward events into the Active view directly
// // instead of if-ing them lout in MenuOp()...

bool IdeFrame::ProcessEvent(wxEvent& event)
{
	if ( event.IsCommandEvent() && !event.IsKindOf(CLASSINFO(wxChildFocusEvent)) )
    {

      //  wxLogMessage( wxT("ProcessEvent() matched wxChildFocusEvent") );
      // WARNING -- do not put a wxLogMessage here! it will cause this :
      //  GLib-GObject-ERROR **: gsignal.c:554: handler ref_count overflow,
      //  please report occourance circumstances to gtk-devel-list@gnome.org

      // Problem: we can get infinite recursion because the events
      // climb back up to this frame, and repeat.
      // Assume that command events don't cause another command event
      // to be called, so we can rely on inCommand not being overwritten

      static int s_eventType = 0;
      static wxWindowID s_id = 0;

      if (s_id != event.GetId() && s_eventType != event.GetEventType())
      {
          s_eventType = event.GetEventType();
          s_id = event.GetId();

          wxWindow* focusWin = wxFindFocusDescendant(this);
          if (focusWin && focusWin->ProcessEvent(event))
          {
              //s_command = NULL;
              s_eventType = 0;
              s_id = 0;
              return true;
          }
          s_eventType = 0;
          s_id = 0;
        }
        else
        {
            return false;
        }
    }
    return wxFrame::ProcessEvent(event);
}


/// virtual method to create our custom status bar
wxStatusBar* IdeFrame::OnCreateStatusBar(int, long, wxWindowID sbid, const wxString&name )
{
  {
      IdeStatusBar* sob = (IdeStatusBar*) wxWindow::FindWindowById(IDE_IDESTATUSBAR);
      if (sob)
          return (wxStatusBar*) sob;
  }

  IdeStatusBar* sob = new IdeStatusBar( this, sbid );
  sob->SetName (name);
  return (wxStatusBar*)sob;
}
bool IdeFrame::CompileInProcess()
{
  IdeCompileDocument *compileme = (IdeCompileDocument *)m_docManager->FindDocument("Compile", ewDOCVIEW_SERVICE );
  if(compileme != NULL) // create and initialize the service
  {
    // opposite logic
    // if it's done (true) then the compile is NOT in process (return false)
    // if it's NOT done (false) then the compile IS in process (return true)
    return !compileme->IsDone();
  }
  return false;
}

void IdeFrame::CompileDone(bool setIt)
{
  IdeCompileDocument *compileme = (IdeCompileDocument *)m_docManager->FindDocument("Compile", ewDOCVIEW_SERVICE );
  if(compileme != NULL) // create and initialize the service
  {
    stgcore::CommUtils::CrashHandler::getInstance()->addAction("Compile Finished");
    compileme->SetDone(setIt);
  }
}

bool IdeFrame::DebuggerOn()
{
    return m_bDebuggerOn;
}

//146644 MEM 02-19-2013 Debugger has unexpectedly quit and document is already disengaged.
// Reset the frame's settings
void IdeFrame::ClearDebugger()
{
  m_bDebuggerOn = false;
  m_docManager->UpdateMenu();
  m_docManager->UpdateToolbars();
}

// 146644 MEM 02-05-2013 The timer for the delayed message triggered. Pass it on to the timer to handle
void IdeFrame::OnDelayedMessageTimer(wxTimerEvent& event)
{
  m_delayedMessageTimer.OnDelayedMessageTimer(event);
}

// 146644 MEM 02-05-2013 Start the delayed message timer
void IdeFrame::SendDelayedMessage(wxString& message, wxString& title,void (*post_func)(IdeFrame*), int delay)
{
  m_delayedMessageTimer.StartMessage(message, title, post_func, delay);
}

void IdeFrame::DisengageDebugger()
{
	ewDocument *ddoc = m_docManager->FindDocument("DebugService", ewDOCVIEW_SERVICE );
	if(ddoc)
	{
		IdeDebugDocument* debugme = (IdeDebugDocument*)ddoc;
		if(debugme)
		{
			debugme->DisengageDebugger ();
		}
	}

	signed int exitTimeout = m_settings.GetLong("/Internal/DocMgr/ExitTimeout");
	m_debuggerKillCounter = 10;
	exitTimeout /= 1000; // Timer value is in uSec, converting it to mSec
	// m_debuggerKillCounter will be moved to OnDebuggerKillTimer
	m_debuggerKillTimer.Start( exitTimeout, wxTIMER_ONE_SHOT);
	HideImmediateNotebook();
        // If the debugger is being disengaged, mark it as not
        m_bDebuggerOn = false;
}

/// manually forward find events to the ewdocview for processing
void IdeFrame::FindOp(wxFindDialogEvent& event)
{
    char msg[2048];
   wxEventType type = event.GetEventType();
   wxFindReplaceDialog *dlg = event.GetDialog();
   sprintf(msg,"IdeFrame::FindOp() type=%d, flags=%d, id=%d, skipped=%d\n",
  	  event.GetEventType(), event.GetFlags(), event.GetId(), event.GetSkipped() );
// wxLogMessage( wxT(msg));

  if (m_docManager)  // forward this event into the docmgr
    m_docManager->ProcessEvent (event);
}


void IdeFrame::FindOpClose(wxFindDialogEvent& event)
{
   wxFindReplaceDialog *dlg = event.GetDialog();
   if (dlg)
     dlg->Hide(); // Do not destroy because both Find and Replace dialog are created once at IdeFrame construction
                  // and they will be destroy during destructor

   if (m_docManager)  // forward this event into the docmgr  //AA.
     m_docManager->ProcessEvent (event);

}



int IsDynamicMenuId(int eventId, int& menuId)
{
  menuId = wxNOT_FOUND;
  if(eventId >= TOOLS_APP_LIB_DYNAMIC &&  eventId <= TOOLS_APP_LIB_END)
    menuId = ewHISTORY_FILE_APP_LIB;
  else if(eventId >= TOOLS_SOURCE_DYNAMIC &&  eventId <= TOOLS_SOURCE_END)
    menuId = ewHISTORY_FILE_SOURCE;
  else if(eventId >= TOOLS_TEST_DYNAMIC &&  eventId <= TOOLS_TEST_END)
    menuId = ewHISTORY_FILE_TEST;
  else if(eventId >= TOOLS_FUNC_DYNAMIC &&  eventId <= TOOLS_FUNC_END)
    menuId = ewHISTORY_FILE_FUNC_CALL;
  else if(eventId >= TOOLS_CONCURRENT_DYNAMIC &&  eventId <= TOOLS_CONCURRENT_END)
    menuId = ewHISTORY_FILE_CONCURRENT;
  else if(eventId >= TOOLS_LIMITTABLE_DYNAMIC &&  eventId <= TOOLS_LIMITTABLE_END)
	  menuId = ewHISTORY_FILE_LIMITTABLE;
  else if(eventId >= TOOLS_DEVICE_SETUP_DYNAMIC &&  eventId <= TOOLS_DEVICE_SETUP_END)
     menuId = ewHISTORY_FILE_DEVICE_SETUP;
  return menuId;
}

void IdeFrame::CloseDocuments(ewDocument *doc)
{
  if(doc)
  {
    if(doc->GetDocumentTemplate()->CanReOpen()
       || (doc->GetDocumentTemplate()->GettemplateType() != ewDOCVIEW_SERVICE
       && doc->GetDocumentTemplate()->GettemplateType() != ewDOCVIEW_UNKNOWN))
    {
      closeNotebookPage(doc);
    }
  }
  else
  {
    // close all the documents
    // close backwards
    int num = m_docManager->GetCount();
    for(int ii = num -1; ii >= 0; ii--)
    {
      wxList::compatibility_iterator docNode = m_docManager->GetDocumentNode(ii);
      if(docNode)
      {
        ewDocument *currentDoc = (ewDocument *)docNode->GetData();
        if(currentDoc &&
           (currentDoc->GetDocumentTemplate()->CanReOpen() ||
           (currentDoc->GetDocumentTemplate()->GettemplateType() != ewDOCVIEW_SERVICE
           && currentDoc->GetDocumentTemplate()->GettemplateType() != ewDOCVIEW_UNKNOWN)))
        {
          closeNotebookPage(currentDoc);
        }
      }
    }
  }
}

bool IdeFrame::closeNotebookPage(ewDocument * doc)
{
  bool closed = false;
  if(doc != NULL)
  {
    wxAuiManager * man = GetAui();
    ewView * myview = doc->GetFirstView();
    if(myview && man && myview->GetWindow())
    {
      wxWindow * viewWindow = myview->GetWindow(); /// save a copy of the view window in case user cancels
                                                   /// close
      // we get the parent so that we will remove from the correct notebook in case they moved things
      // on us.
      wxWindow * parentWindow = viewWindow->GetParent();
      if(parentWindow && parentWindow->IsKindOf(CLASSINFO(wxAuiNotebook)))
      {
        wxAuiNotebook * nb = (wxAuiNotebook*)parentWindow;
        int pageIndex = nb->GetPageIndex(viewWindow);

        // SPR 132944 01/10/2011
        startClosing(viewWindow, myview);/// clear this window when AUI calls closes a document. otherwise we crash

        if (!m_docManager->CloseDocument(doc))
        {
          // SPR 132944 01/10/2011
          cancelClosing(viewWindow, myview);/// reset the window. otherwise we crash
        }
        else
        {
          nb->DeletePage(pageIndex);
          closed = true;
        }
      }
    }
  }
  return closed;
}


void IdeFrame::SaveDocuments(ewDocument *doc)
{
  if(doc)
  {
    if(doc->GetDocumentTemplate()->GettemplateType() == ewDOCVIEW_FILE
       && doc->IsModified())
    {
      doc->Save();
    }
  }
  else
  {
    // close all the documents
    // close backwards
    int num = m_docManager->GetCount();
    for(int ii = num -1; ii >= 0; ii--)
    {
      wxList::compatibility_iterator docNode = m_docManager->GetDocumentNode(ii);
      if(docNode)
      {
        ewDocument *currentDoc = (ewDocument *)docNode->GetData();
        if(currentDoc && currentDoc->GetDocumentTemplate()->GettemplateType() == ewDOCVIEW_FILE
           && currentDoc->IsModified())
        {
          currentDoc->Save();
        }
      }
    }
  }
}


void IdeFrame::SetToolTipEnable(wxWindow* parent, bool tooltipEnable, signed int tooltipDelay)
{
  if(parent)
  {
    const wxWindowList children = parent->GetChildren();
    int num_children = children.GetCount();
    for(int ii = 0; ii < num_children; ii++)
    {
      SetToolTipEnable(children[ii], tooltipEnable, tooltipDelay);
    }

    wxToolTip * tip = parent->GetToolTip();
    if(tip)
    {
      tip->Enable(tooltipEnable);
      tip->SetDelay(tooltipDelay);
    }
  }
  else
  {
    SetToolTipEnable(this, tooltipEnable, tooltipDelay);
  }
}
#include <GhostExec.hxx>
ProgramControl* IdeFrame::GetProgramControlPtr()
{
    // This seems dangerous, but I can't think of an alternative.
    // I need override to work correctly, requiring ProgramControl,
  // but if I have the semaphore when using ProgramControl,
    // envif hangs.  2003-10-18 jhj (spr 79918).
  return EV_CURTP->GetProgramControlPtr();
}

/**
 * IdeFrame::ResetSystem()
 * ResetSystem is an internal service to instigate a Unison reset.
 * it has different strategies depending on if the debugger is
 * active or not.
 * This is called by the menu/toolbar Reset button and the
 * compile service.
 * The reset action changed with 132644,137088 to have ProgramControl::reset
 * set a reset request flag, and this will be acknowledged and processed
 * at a later time.
 */
void IdeFrame::ResetSystem()
{
  if ( getFrameDebug() > 0 )
    wxLogMessage(wxT("IdeFrame::ResetSystem") );
  UnisonStatusText(wxT("Request system reset."), USTATUS_FOREVER);

  // decided not to do the pulse for reset as we don't get all of the
  // events we need to keep it responsive

  IdeStatusBar* sob = (IdeStatusBar*) wxWindow::FindWindowById(IDE_IDESTATUSBAR);
  if (sob) sob->SetLockState(false);
  SetSyncState(EV_TP_RESET);
  if (sob) sob->SetLockState(true);

  m_tool_reset = true;  // set this flag so the tool knows the menu/toolbar reset button was pressed

  ProgramControl *pcxware = GetProgramControlPtr(); // request reset to happen
  if(pcxware)
    {
      int retval = pcxware->reset("Reset request from TestTool");
      if ( getFrameDebug() > 0 )
	wxLogMessage(wxT("IdeFrame::ResetSystem issued reset, result = %d"), retval );
    }

}

void IdeFrame::StartTestProgram()
{
  ProgramControl * pcxware = GetProgramControlPtr();
  if(pcxware)
  {
    stgcore::CommUtils::CrashHandler::getInstance()->addAction("Execute - start program");
    pcxware->start(EVXA::NO_WAIT);
  }
}

void IdeFrame::renameActiveObject(ewDocument * doc)
{
  if(doc == NULL || doc->GetFirstView()==NULL){return;}
  ewView * view = doc->GetFirstView();

  if ( !UnisonCanExecGhost() ) // must be READY
  {
    return;
  }
  BaseSymbol* bs = view->GetBaseSymbol();
  renameObject(bs); // 127373 1/18/2010
}

// moved to a new function that represents the core rename functionality
// 127373 1/18/2010
void IdeFrame::renameObject(BaseSymbol * bs)
{
  wxString itemText = wxEmptyString;
  ev_type obj_type = EV_NOTHING;

  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if (bs && tryShmLock ) // is the semaphore avaliable?
  {
    if(bs && bs->GetDisplayName())
    {
      itemText = bs->GetDisplayName();
      obj_type = bs->GetType(); // only used to see if this is an applib
      // can't rename dirty libraries
      if( obj_type == EV_APPL_LIB && globalAppLibCache.NeedsCompile(bs))
      {
        wxString message = wxString::Format(wxT("The application library, %s, is dirty and cannot be renamed."), itemText.c_str());
        int style = wxOK|wxICON_WARNING;
        wxMessageBox(message, wxT("Rename Error"),style,this);
        return;
      }
    }
  }
  if (!itemText.IsEmpty())
  {
    wxString title = wxString::Format(wxT("Rename %s"), itemText.c_str());
    wxString input;
    {
      SharedMemory::reverse_lock reverseShmLock;
      input = wxGetTextFromUser(wxT("New Name:"), wxT("Rename"), itemText);
    }
    if(!input.IsEmpty() && !input.IsSameAs(itemText))
    {
      // returns the result of input.IsSameAs(bs->GetName()) or false if error
      ewRenameBasesymbol(bs, input);
      if( obj_type == EV_APPL_LIB)
      {
        globalAppLibCache.Refresh(bs);

        if (globalAppLibCache.NeedsCompile(bs))
        {
          IdeCompileDocument *compileme = (IdeCompileDocument *)m_docManager->FindDocument("Compile", ewDOCVIEW_SERVICE );
          if(compileme == NULL) // create and initialize the service
          {
            compileme = (IdeCompileDocument *) m_docManager->CreateService( "Compile", wxDOC_SILENT, 0 );
            compileme->SetFrame( this );
          }
          if (compileme)
          {
            ewBaseSymbolArray baseArray;
            baseArray.Add(bs);
            compileme->Build(baseArray, false);
          }
        }
      }

      //Rename test group SPR155341 31.10.2014 Lidia
      ewDocument* currentDoc = NULL;
      unsigned int count = m_docManager->GetDocuments().GetCount();
      for (int ii = 0; ii < count; ++ii) // extract data from docmgr
      {
        currentDoc = (ewDocument*)( m_docManager->GetDocuments().Item(ii)->GetData());
        if (currentDoc)
        {
           wxString docName;
           currentDoc->GetPrintableName(docName);
           TestDocument *testd = dynamic_cast<TestDocument*>(currentDoc);
           if (testd && docName.IsSameAs(itemText)) {
              testd->RenameObject(bs);
           }
           CTestDocument *ctestd = dynamic_cast<CTestDocument*>(currentDoc);
           if (ctestd && docName.IsSameAs(itemText)) {
              ctestd->RenameObject(bs);
           }
           FuncCallDocument *fCalld = dynamic_cast<FuncCallDocument*>(currentDoc);
           if (fCalld && docName.IsSameAs(itemText)) {
              fCalld->RenameObject(bs);
           }
           DeviceSetupDocument *dSetupd = dynamic_cast<DeviceSetupDocument*>(currentDoc);
           if (dSetupd && docName.IsSameAs(itemText)) {
             dSetupd->RenameObject(bs);
           }
        }
      }

      IdeBrowserDocument *browserDoc = (IdeBrowserDocument*)m_docManager->FindDocument( "BrowserService", ewDOCVIEW_SERVICE );
      if(browserDoc)
      {
        browserDoc->RenameObject(bs);
      }
    }
  }
}
void IdeFrame::cloneActiveObject(ewDocument * doc)
{
  if(doc == NULL || doc->GetFirstView()==NULL){return;}
  ewView * view = doc->GetFirstView();
  if ( !UnisonCanAccessSharedMemory() )
  {
   return;
  }
  BaseSymbol* bs = view->GetBaseSymbol();
  wxString seed = wxEmptyString;
  wxString title = wxEmptyString;

  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if (bs && tryShmLock ) // is the semaphore avaliable?
  {
    if(bs->GetType() != EV_NOTHING && bs->GetDisplayName())
    {
     seed = ewGenerateName(ewGetType(bs));
     title = wxString::Format(wxT("Clone %s"), bs->GetDisplayName());
    }
  }
  if (!seed.IsEmpty() && !title.IsEmpty())
  {
    wxString input;
    {
      SharedMemory::reverse_lock reverseShmLock;
      input = wxGetTextFromUser(wxT("Clone Name:"), title, seed);
    }
    if(!input.IsEmpty())
    {
      BaseSymbol * clonedBs = cloneFactory(input, bs);

      IdeApplication * ideApp = dynamic_cast<IdeApplication*>(wxTheApp);
      if (ideApp) ideApp->SetCreatedBaseSymbol(clonedBs); // clear this out regardless what we're doing.
    }
  }
}
void IdeFrame::deleteActiveObject(ewDocument * doc)
{
  if(doc == NULL || doc->GetFirstView()==NULL){return;}
  ewView * view = doc->GetFirstView();
  if ( !UnisonCanAccessSharedMemory() )
  {
   return;
  }

  BaseSymbol* bs = view->GetBaseSymbol();
  wxString name = wxEmptyString;

  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if (bs && tryShmLock ) // is the semaphore avaliable?
  {
    name = bs->GetName();
  }

  if(!name.IsEmpty())
  {
    bool auto_save_check = GetSettings()->GetBool("/Browser/AutoDelete");
    if ( auto_save_check == false ) // we should do the dialog box
    {
        wxString msg = wxString::Format(wxT("This operation cannot be undone.\nOK to delete \"%s\" from memory?"), name.c_str());
        if (LtxDontAskDialog (this, wxT("Warning"), msg, wxT("/Browser/AutoDelete")) != wxID_OK)
          return;
    }
    while(doc != NULL)
    {
      // NOTE: because of the way this is being closed, I don't think it is correct
      // to disconnect the view and window from each other. So in this case,
      // I'm not doing the startClosing

      // close it first. Otherwise, it will get all kinds of messages and crash
      m_docManager->CloseDocument(doc, true);
      doc = (ewDocument *)m_docManager->FindDocument(name, ewDOCVIEW_OBJECT);
      Update();
    }
    EV_CURTP->Notify(EV_TP_NT_STARTBATCH);// 146032 04-15-2013 MEM warn there are a bunch of messages coming
    EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 04-15-2013 So no other messages are sent
    XFlush(DisplayP);            // now flush that message out quickly

    ewSafeDestructor(bs);

    EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 04-15-2013 So no other messages are sent
    EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// 146032 04-15-2013 MEM warn that the end of the message flood
    XFlush(DisplayP);            // now flush that message out quickly
  }
}

/// router for menu events, some go to the application, some get
/// forwarded to the ewdocview
void IdeFrame::MenuOp( wxCommandEvent &event )
{
  if ( getFrameDebug() > 0 )
  {
        wxLogMessage(wxT("IdeFrame::MenuOp(%d) entry"), event.GetId() );
  }
  auto eventId = event.GetId();

  int dynamicId = wxNOT_FOUND;
  if (eventId == EXIT_MENU_ID ) OnAppCommand(event);
  else if(eventId == IDE_BROWSER_EXPAND_ALL
          || eventId == IDE_BROWSER_COLLAPSE_ALL
          || eventId == IDE_BROWSER_SAVE_SELECTED
          || eventId == IDE_BROWSER_SAVE_AS_SELECTED
          || eventId == TEST_START_ID
          || eventId == TEST_RESET_ID)
  {
 //   wxLogMessage(wxT("IdeFrame::MenuOp(%d) entry"), eventId );
    OnAppCommand(event);
  }
  else if (eventId > SUBMENU_SOURCE_FILE_ID && eventId < TOOLS_SOURCE_DYNAMIC) OnAppCommand(event);
  else if (eventId > SUBMENU_TEST_EDITOR_ID && eventId < TOOLS_TEST_DYNAMIC) OnAppCommand(event);
  else if (eventId > SUBMENU_FUNC_EDITOR_ID && eventId < TOOLS_FUNC_DYNAMIC) OnAppCommand(event);
  else if (eventId > SUBMENU_WFDES_EDITOR_ID && eventId < TOOLS_WFDES_DYNAMIC) OnAppCommand(event);
  else if (eventId > SUBMENU_BIN_EDITOR_ID && eventId < TOOLS_BIN_DYNAMIC) OnAppCommand(event);
  else if (eventId > SUBMENU_APP_LIB_ID && eventId < TOOLS_APP_LIB_DYNAMIC) OnAppCommand(event);
  else if (eventId >= SUBMENU_PLOTWSA_ID && eventId < SUBMENU_PLOTWSG_ID+1 ) OnAppCommand (event); // plot
  else if (eventId > SUBMENU_LIMITTABLE_ID && eventId < TOOLS_LIMITTABLE_DYNAMIC) OnLimitTableMenuCommand(event);
  else if (eventId > SUBMENU_CONCURRENT_ID && eventId < TOOLS_CONCURRENT_DYNAMIC) OnConcurrentTestMenuCommand(event);
  else if (eventId > SUBMENU_DEVICE_SETUP_EDITOR_ID && eventId < TOOLS_DEVICE_SETUP_DYNAMIC) OnDeviceSetupMenuCommand(event);

  else if (eventId == TOOLS_PRIVACY_EDITOR_ID) OnAppCommand(event);
  else if (eventId == SCREENSHOT_MENU_ID ) OnAppCommand (event);  // eeek 3-24-09
  //  else if (eventId == TOOLS_DEOXYGEN ) OnAppCommand (event);
  else if (eventId == TOOLS_PS_EF ) OnAppCommand (event);
  else if (eventId == FIND_MENU_ID ) OnAppCommand (event);
  else if (eventId == FINDAGAIN_MENU_ID ) OnAppCommand (event);
  else if (eventId == FINDAGAINBACK_MENU_ID ) OnAppCommand (event); //AA.
  else if (eventId == REPLACE_MENU_ID ) OnAppCommand (event);
  else if (eventId == FINDINFILES_MENU_ID ) OnAppCommand (event);
  else if (eventId == NEXT_TAB ) OnAppCommand (event);
  else if (eventId == PREV_TAB ) OnAppCommand (event);
  else if (eventId == BUILD_STOP_ID) OnAppCommand (event);
  else if (eventId >= TOOLS_SCRIPT1  && eventId <= TOOLS_SCRIPT8 ) OnAppCommand (event);
  else if (eventId >= DEBUG_START_ID && eventId < DEBUG_DYNAMIC_MAX_ID) OnAppCommand (event);
  else if (eventId >= ON_TOOL_MENU_ID && eventId < HELP_MENU_MAX_ID ) OnAppCommand (event); // help
  else if (eventId >= IDE_POPUP_TEXT_1 && eventId < IDE_POPUP_TEXT_5 ) OnAppCommand (event);  // log stuff
  else if (eventId >= TOOLS_DYNAMIC_ID  && eventId < TOOLS_DYNAMIC_MAX_ID ) OnAppCommand (event);
  else if (eventId > WINDOWS_DYNAMIC_ID && eventId < WINDOWS_DYNAMIC_MAX_ID ) OnAppCommand (event);   // show tools
  else if (eventId >= SAVE_GEO_MENU_ID && eventId < OPTIONS_MENU_ID +1 ) OnAppCommand (event); // config boxes
  else if (eventId == WINDOW_SHOW_BROWSERS) OnAppCommand(event);
  else if (eventId == WINDOW_SHOW_IMMEDIATE) OnAppCommand(event);
  else if (eventId == WINDOW_RESTORE_WINDOWS) OnAppCommand(event);
  else if (eventId == WINDOW_SAVE_LAYOUT) OnSaveLayout(event);
  else if (eventId == ENABLE_TIPS_MENU_ID) OnAppCommand(event);
  else if (eventId == ENABLE_TAGNAME_MENU_ID) OnAppCommand(event);
  else if (eventId == SERVICE_RECORD_DSP_ID) OnAppCommand(event);
  else if (eventId >= SERVICE_RECORD_FFF_ID && eventId < EX_SERVICES_END ) OnAppCommand(event); // 151024 do whole services menu
  else if (eventId == SERVICE_SET_QUALIFIED_ID) OnAppCommand(event);// 151889 MEM 2014-02-20
  else if (eventId == SERVICE_EXPORT_ID) OnAppCommand(event);
  else if (eventId == SERVICE_TEST_METHOD_SPECIFICATION) OnAppCommand(event);
  else if (eventId == REMOTE_DEBUG_ENABLE_ID || eventId == REMOTE_DEBUG_DISABLE_ID) OnAppCommand(event);
  else if (eventId == SERVICE_SET_DEFAULT_OBJ_ID) OnAppCommand(event);
  else if (eventId == SERVICE_EXTVALIDATION_ID ) OnAppCommand(event); // 152370 stinger extended validation
  else if (eventId == SERVICE_DISCOMPRESSION_ID ) OnAppCommand(event);  //161328 Add Disable All Compression check box
  else if (eventId == GLOBAL_PATH_MENU_ID) OnAppCommand(event);
  else if (eventId == BUILD_CANCEL_ID ) OnAppCommand (event);
  else if(eventId == CLOSE_MENU_ID ||eventId == CLOSE_ALL_MENU_ID ||eventId == EX_TAB_CLOSE_FILE_ID)
  {
    ewDocument * doc = NULL;
    if(eventId == CLOSE_MENU_ID)
    {
      doc = m_docManager->GetCurrentDocument();
    }
    else if(eventId == EX_TAB_CLOSE_FILE_ID)
    {
      doc = GetStickyDocument();
    }

    if(eventId != CLOSE_ALL_MENU_ID && doc == NULL)
    {
      return; // we don't do anything with out a document
    }
    CloseDocuments(doc);
  }
  else if(eventId == RENAME_MENU_ID)
  {
    ewDocument * doc = m_docManager->GetCurrentDocument();
    if(doc && doc->GettemplateType() == ewDOCVIEW_OBJECT )
    {
      renameActiveObject(doc);
    }
  }

  // let the MAKE_LOCAL_MENU_ID display a confirmation message  144853 MEM 2012-09-27
  else if(eventId == CLONE_MENU_ID)
  {
    ewDocument * doc = m_docManager->GetCurrentDocument();
    if(doc && doc->GettemplateType() == ewDOCVIEW_OBJECT )
    {
      cloneActiveObject(doc);
    }
  }
  else if(eventId == DELETE_MENU_ID)
  {
    ewDocument * doc = m_docManager->GetCurrentDocument();
    if(doc && doc->GettemplateType() == ewDOCVIEW_OBJECT )
    {
      deleteActiveObject(doc);
    }
  }
  else if (eventId == ENABLE_TAGNAME_MENU_ID)
  {
    ewDocument *doc = m_docManager->GetCurrentDocument();
    if (doc && doc->GettemplateType() == ewDOCVIEW_OBJECT )
    {

    }
  }
  else if (eventId == EV_TAB_MAXIMIZE)
   {
    if( m_mgr.GetPane(wxT("Browsers")).state & wxAuiPaneInfo::optionActive)
    {
      MaximizePane(NULL,m_mgr.GetPane(wxT("Browsers")));
    }
    else if(m_mgr.GetPane(wxT("Consoles")).state & wxAuiPaneInfo::optionActive)
    {
     MaximizePane(NULL, m_mgr.GetPane(wxT("Consoles")));
    }
    else if(m_mgr.GetPane(wxT("Editors")).state & wxAuiPaneInfo::optionActive)
    {
      MaximizePane(NULL,m_mgr.GetPane(wxT("Editors")));
    }

    m_mgr.Update();

    // update the menu
    GetMenuBar()->Check ( WINDOW_SHOW_BROWSERS, m_mgr.GetPane(wxT("Browsers")).IsShown() );
    GetMenuBar()->Check ( WINDOW_SHOW_IMMEDIATE, m_mgr.GetPane(wxT("Immediate")).IsShown() );
  }
  else if(eventId == EV_TAB_RESTORE)
  {
    if(m_mgr.GetPane(wxT("Browsers")).state & wxAuiPaneInfo::optionActive)
    {
      RestorePane(NULL, m_mgr.GetPane(wxT("Browsers")));
    }
    else if(m_mgr.GetPane(wxT("Consoles")).state & wxAuiPaneInfo::optionActive)
    {
      RestorePane(NULL, m_mgr.GetPane(wxT("Consoles")));
    }
    else if(m_mgr.GetPane(wxT("Editors")).state & wxAuiPaneInfo::optionActive)
    {
      RestorePane(NULL, m_mgr.GetPane(wxT("Editors")));
    }
    m_mgr.Update();
     // update the menu
    GetMenuBar()->Check ( WINDOW_SHOW_BROWSERS, m_mgr.GetPane(wxT("Browsers")).IsShown() );
    GetMenuBar()->Check ( WINDOW_SHOW_IMMEDIATE, m_mgr.GetPane(wxT("Immediate")).IsShown() );
 }
  else if( eventId == SAVEALL_MENU_ID || eventId == EX_TAB_SAVE_FILE_ID)
  {
    ewDocument * doc = NULL;
    if(eventId == EX_TAB_SAVE_FILE_ID)
    {
      doc = GetStickyDocument();
      if(doc == NULL)
      {
        return;
      }
    }
    SaveDocuments(doc);
  }
  else if (IsDynamicMenuId(eventId, dynamicId) != wxNOT_FOUND)
  {
    if(m_docManager)
    {
      wxString thing = m_docManager->GetHistoryFileById(dynamicId, eventId);
      if( thing.Find('/') != wxNOT_FOUND ) // assume its a file
      {
        m_docManager->CreateDocument( thing, NULL, wxDOC_SILENT );
      }
      else
      { // assume its an object
       // parse off type to render its ewObjectServiceType
        m_docManager->CreateObject ( thing, NULL, wxDOC_SILENT, ewOS_UNKNOWN );
            }
        }
    }
  else if (eventId >= TOOLBAR_DYNAMIC_ID && eventId < EX_SEARCH_BAR ) // toolbar visibility
    {
      int hack_index = eventId - TOOLBAR_DYNAMIC_ID-1;
      bool state = GetMenuBar()->IsChecked(eventId);
      //wxLogMessage( wxT("toolbar id = %d, state = %d, hacki = %d"), eventId,state, hack_index );
      switch (hack_index)
	{
	case 0: m_settings.SetBool ( "/Aui/Standard/Show", state); break;//standard
	case 1: m_settings.SetBool ( "/Aui/Toolbar1/show", state); break;//files
	case 2: m_settings.SetBool ( "/Aui/Toolbar2/show", state); break;//Object
	case 3: m_settings.SetBool ( "/Aui/Toolbar3/show", state); break;//Build
	case 4: m_settings.SetBool ( "/Aui/Toolbar4/show", state); break;//Debug
	case 5: m_settings.SetBool ( "/Aui/Toolbar5/show", state); break;//Test
	case 6: m_settings.SetBool ( "/Aui/Toolbar6/show", state); break;// Help
	case 7: m_settings.SetBool ( "/Aui/Toolbar7/show", state); break; // Find
	case 8: m_settings.SetBool ( "/Aui/Toolbar8/show", state); break; // Code
	case 9: m_settings.SetBool ( "/Aui/Toolbar9/show", state); break; // All
	case 10: m_settings.SetBool ( "/Aui/Toolbar10/show", state); break;
	default : break;
	}
      setToolbar ( eventId, state, 0, 0 );
    }
  else if (eventId == LINENUMBERS_MENU_ID ) // update config
    {
      m_settings.SetBool ("/TextEditor/LineNumbers", GetMenuBar()->IsChecked (LINENUMBERS_MENU_ID) );
      // need an onconfig message broadcast here ? yes you do!
      m_docManager->UpdateAllViews((wxObject*)exVIEW_REASON_CONFIG_ANY);
    }
  else if (eventId >= VALUE_MENU_ID && eventId <= MRANGE_MENU_ID )// update config
    {

	  if(m_docManager)
	  {
		m_docManager->UpdateAllViews((wxObject*)exVIEW_REASON_DISPLAY_MODE);
	  }
      // need an onconfig message broadcast here ?
    }
   else if (eventId == NEW_FILE_MENU_ID )
   {
       NewFileDialog newFileDialog(this, "", "New File");
       SharedMemory::reverse_lock reverseShmLock;
       newFileDialog.ShowModal();
   }
    else if (eventId == NEW_OBJECT_MENU_ID ) m_docManager->OnObjectNew (event);
    else if (eventId == OPEN_FILE_MENU_ID ) m_docManager->OnFileOpen (event);
    else if (eventId == OPEN_OBJECT_MENU_ID ) m_docManager->OnObjectOpen (event);
   else // tell the docmgr to do it ...
    {
      // instead of doing REVERT_MENU_ID,CLOSE_MENU_ID,CLOSE_ALL_MENU_ID,SAVE_MENU_ID
      // SAVEAS_MENU_ID,PRINT_MENU_ID and PRINTPREVIEW_MENU_ID events
      if (m_docManager)
	    m_docManager->ProcessEvent (event);

    }
  //wxLogMessage( wxT("IdeFrame::MenuOp() called for id %d"), eventId );
}




void IdeFrame::ToolbarToggle(wxCommandEvent& event) ///< toolbar event handler
{
  //wxLogMessage( wxT("IdeFrame::ToolbarToggle() called for id %d"), event.GetId() );
}
void IdeFrame::ToolbarChoice(wxCommandEvent& event ) ///< toolbar event handler
{
 // wxLogMessage( wxT("IdeFrame::ToolbarChoice() called for id %d"), event.GetId() );
}
void IdeFrame::ToolbarText(wxCommandEvent& event ) ///< toolbar event handler
{
 // wxLogMessage( wxT("IdeFrame::ToolbarText() called for id %d"), event.GetId() );
}


/// most of the other editors are derived from UnisonPanel. However the stc is an stc control or a
/// BrowserTreeListCtrl, we check for that too because I don't like to do mutliple inheritence in
/// C++ if I don't absolutely have to
ewView * IdeFrame::GetViewFromPage(wxWindow * page)
{
  if(page && page->IsKindOf(CLASSINFO(UnisonPanel)))
  {
    UnisonPanel * panel = (UnisonPanel*)page;
    return panel->GetFocusedView();
  }
  else if(page && page->IsKindOf(CLASSINFO(StcWindow)))
  {
    StcWindow * stcWindow = (StcWindow*)page;
    return stcWindow->GetView();
  }
  else if(page && page->IsKindOf(CLASSINFO(BrowserTreeListCtrl)))
  {
    BrowserTreeListCtrl * browserCtrl = (BrowserTreeListCtrl*)page;
    return browserCtrl->GetView();
  }
  else if(page && page->IsKindOf(CLASSINFO(HtmlWindow)))
  {
    HtmlWindow * htmlWindow = (HtmlWindow*)page;
    return htmlWindow->GetView();
  }
  return NULL;
}


/**
 * This is the start for the onclose handler. Both the File->Exit and the system menu cause the tool to
 * go through this function. It is important to get rid of the debugger service if it exits.
 *
 * TODO: We could acutally do things like warn about unsaved files before allowing to quit.
 *
 * @param event
 */
void IdeFrame::OnClose(wxCloseEvent& event)
{
  if ( getFrameDebug() > 0 ) // 125695
    wxLogMessage(wxT("IdeFrame::OnClose() entry") );

  stgcore::CommUtils::CrashHandler::getInstance()->addAction("TestTool - closing");

  // There can be several calls to this function depending upon how this is called.
  // don't do this if we've already deleted the documanger.
  if(global_is_exiting || m_docManager == NULL)
  {
    return;
  }

  // set the frame's closing flag to true. This will let the rest of the system know
  // we're shutting down so there is no need to do the various refresh thingys that get done.
  m_closing = true;

  m_bExtModifDecetLocked = true;

  // here we are telling the DetectExternalyModifiedDocs to tell all of its the documents
  // that have externally modificed documents to NOT refresh to shared memory.
  // additionally, we ask if anything displayed a dialog during its operation.
  bool detectedExternalMod = false; // 2012-04-17 MEM 142201
  m_docManager->DetectExternalyModifiedDocs(detectedExternalMod, false);

  /// TODO: We need a more elegant way of dealing with this. Hopefully, the debugger
  /// can properly detach and restart UTLRT in these situations.g_exiting_with_debugger
  /// is set false at the beginning of this file and is checked with every call to
  /// UnisonCanAccessSharedMemory or UnisonCanExecGhost.
  ewDocument *ddoc = m_docManager->FindDocument("DebugService", ewDOCVIEW_SERVICE );
  if(ddoc)
  {
    ewView * docView = ddoc->GetFirstView();
    if (docView) docView->SetWindow(NULL);/// clear this window when AUI calls closes a document. otherwise we crash

    SetStatusText(wxT("Detaching the Debugger"), IDE_DEBUGGER_FIELD);
    Refresh(); // immediately do the repaint unconditionally

    stgcore::CommUtils::CrashHandler::getInstance()->addAction("Debugger - disengage on close");
    DisengageDebugger ();

    /// TODO: this is here to wait for the debugger to actually finish all of its disconnect.
    /// TODO: we need to put this into a timer loop and handle this more elegantly.
    ///  If we don't disconnect the debugger, the test program flags are left dirty and the flow tool's comm is left open.
    signed int wait_here_delay = m_settings.GetLong(wxT("/App/DebuggerTimeout"));
    if(wait_here_delay > 0)
    {
      wait_here(wait_here_delay, wxEmptyString);
    }
    //g_exiting_with_debugger = true;
  }

  ToolManager *toolman = ToolManager::GetInstance();
  if (toolman)
  {
	toolman->TerminateToolInstances();
  }

  // MEM 2009-10-27 125663  moved the closing of the documents here so that we can provide
  // a cancel
  // Yes, I'm cheating. If you add other documents that can save, you'll have to modify this
  wxList fileDocuments;
  m_docManager->GetOpenFileDocuments(fileDocuments); // this returns FILE documents

  // walk thru the documents and see if there are any that are modified
  // and then at the 1st modified doc, ask the question
  int answer = wxNO;
  bool found_unsaved = false;

  wxList::compatibility_iterator docNode = fileDocuments.GetFirst();
  while (docNode)
    {
      ewDocument *currentDoc = (ewDocument *)docNode->GetData();
      if (currentDoc && currentDoc->IsKindOf(CLASSINFO(IdeStcDocument)))
    	{
    	  IdeStcDocument *stcd = dynamic_cast<IdeStcDocument*>(currentDoc);
    	  if(stcd && stcd->IsModified())
    	  {
          found_unsaved = true;

          // we're only going to do this once
          wxString msgTitle("Unsaved changes");

          wxString prompt;
          prompt.Printf(wxT("Do you want to save the changes to the open documents?"));
          int style = wxYES_NO|wxICON_QUESTION;
          if(event.CanVeto())
          {
            style |= wxCANCEL;
          }
          answer = wxMessageBox(prompt, msgTitle,style,this);
          if( answer == wxCANCEL)
          {
            // manually added in SPR 142488 in the event that the user canceled we need to unset the closing flag
            // AND we'll need to refresh all views that may have been updated in the previous block.
            m_closing = false;

            // although the applib documents don't do anything specific for compile complete,
            // we need to get kicked so that the icon is updated. The browsers are also updated
            // this lets the rest of the system ignore this message if they don't care
            m_docManager->UpdateAllViews((wxObject*)exVIEW_REASON_COMPILE_STATUS);

            event.Veto();
            // in the event that the user canceled we need to unset the closing flag
            // AND we'll need to refresh all views that may have been updated in the previous block.
            m_closing = false;

            // although the applib documents don't do anything specific for compile complete,
            // we need to get kicked so that the icon is updated. The browsers are also updated
            // this lets the rest of the system ignore this message if they don't care
            m_docManager->UpdateAllViews((wxObject*)exVIEW_REASON_COMPILE_STATUS);

			m_bExtModifDecetLocked = false;
            return;
          }
          break;
    		}
    	}
      docNode = docNode->GetNext();
    }

	// vkurkchi 01/10/2014 : Immediate mode object has document, but its template is
	// not type of ewDOCVIEW_FILE, so I'm iteration through all open objects and looking
	// IM objects
  wxList docListObj;
  m_docManager->GetOpenObjectDocuments(docListObj);

  wxList::compatibility_iterator docNodeObj = docListObj.GetFirst();
  if (!found_unsaved)
  {
    while (docNodeObj)
    {
      ewDocument *currentDoc = (ewDocument *)docNodeObj->GetData();
      if( currentDoc &&
          currentDoc->IsKindOf(CLASSINFO(IdeOutlineDocument)))
      {
        IdeOutlineDocument *imDoc = dynamic_cast<IdeOutlineDocument*>(currentDoc);
        if(imDoc && imDoc->IsModified())
        {
          UTL_ImmediateMode *imo = imDoc->GetObject();
          if(imo && imo->isTemporary())
          {
              // No need to save temporary file, it will be deleted after closing TestTool
              imDoc->Modify(false);
              docNodeObj = docNodeObj->GetNext();
              continue;
          }
          found_unsaved = true;

          // we're only going to do this once
          wxString msgTitle("Unsaved changes");

          wxString prompt;
          prompt.Printf(wxT("Do you want to save the changes to the open documents?"));
          int style = wxYES_NO|wxICON_QUESTION;
          if(event.CanVeto())
          {
            style |= wxCANCEL;
          }
          answer = wxMessageBox(prompt, msgTitle,style,this);
          if( answer == wxCANCEL)
          {
            // manually added in SPR 142488 in the event that the user canceled we need to unset the closing flag
            // AND we'll need to refresh all views that may have been updated in the previous block.
            m_closing = false;

            // although the applib documents don't do anything specific for compile complete,
            // we need to get kicked so that the icon is updated. The browsers are also updated
            // this lets the rest of the system ignore this message if they don't care
            m_docManager->UpdateAllViews((wxObject*)exVIEW_REASON_COMPILE_STATUS);

            event.Veto();
            // in the event that the user canceled we need to unset the closing flag
            // AND we'll need to refresh all views that may have been updated in the previous block.
            m_closing = false;

            // although the applib documents don't do anything specific for compile complete,
            // we need to get kicked so that the icon is updated. The browsers are also updated
            // this lets the rest of the system ignore this message if they don't care
            m_docManager->UpdateAllViews((wxObject*)exVIEW_REASON_COMPILE_STATUS);

            m_bExtModifDecetLocked = false;
            return;
          }
          break;
        }
      }
      docNodeObj = docNodeObj->GetNext();
    }
  }


  // MEM 2009-10-27 125663 continued....
  // it doesn't matter what was asked, we either have to save the file,
  // or we have to clear the modified. Otherwise, we get asked again.
  if(found_unsaved)
  {
    // save anything that needs saving
    wxList::compatibility_iterator saveNode = fileDocuments.GetFirst();
    while (saveNode)
    {
      ewDocument *currentDoc = (ewDocument *)saveNode->GetData();
      if (currentDoc && currentDoc->IsKindOf(CLASSINFO(IdeStcDocument)))
      {
        IdeStcDocument *stcd = dynamic_cast<IdeStcDocument*>(currentDoc);
        if(stcd && stcd->IsModified())
        {
          if (answer == wxYES) currentDoc->Save();
          else currentDoc->Modify(false);
        }
      }
      saveNode = saveNode->GetNext();
    }

    // save also immediate mode objects
    wxList::compatibility_iterator saveNodeObj = docListObj.GetFirst();
    while (saveNodeObj)
    {
      ewDocument *currentDoc = (ewDocument *)saveNodeObj->GetData();
      if (currentDoc && currentDoc->IsKindOf(CLASSINFO(IdeOutlineDocument)))
      {
        IdeOutlineDocument *docIm = dynamic_cast<IdeOutlineDocument*>(currentDoc);
        if(docIm && docIm->IsModified())
        {
          if (answer == wxYES) currentDoc->Save();
          else currentDoc->Modify(false);
        }
      }
      saveNodeObj = saveNodeObj->GetNext();
    }

  }

  m_mgr.UnInit(); // turn off the advance layout manager (so it doesnt core

  // I am commenting out the CloseDocuments because when there are several tabs
  // open and the test program is either unloaded or the Unison session is exited,
  // it is possible to get down in the document closing code and cause a segv (this
  // is because at some point, shared memory goes away so all of the pointers are
  // bad. So, when Val finally implements the frame manager, he will need to
  // make sure that documents are closed if the process isn't quiting verses
  // the whole tool is exiting.
  // MEM 2012-04-16 SPR 142201 but this came in via an email NOT an SPR.
//  m_docManager->CloseDocuments(true);  // orginal SPR that added this call- MEM 2009-10-27 125663

  // wxLogMessage( wxT("Bye.") );// 134144 03-15-2011 MEM
  delete wxConfig::Set(NULL);

  DestroyContents();

  Destroy(); // this is what the default close event does

  // this is pretty subtle. The tool doesn't get killed IF dialogs are created while inside of a
  // signal handler. Not sure why that is the case but, here you go. Because the externally
  // modified detection or the save of unsaved features can create dialogs, we have saved a flag
  // to let us know to just exit this darn thing.14
  if (found_unsaved || detectedExternalMod)
      exit(0); // Destroy is not killing the tool in all cases. Nuke it!
}

void IdeFrame::DestroyContents()
{
  // There can be several calls to this function depending upon how this is called.
  // don't do this if we've already deleted the documanger.
  if(global_is_exiting || m_docManager == NULL)
  {
    return;
  }
  global_is_exiting = true; // so that messages stop getting processed.
  // make sure this gets reset if the debugdoc has issues
  if( tr_sp->run_mode_flag == EVx_EXEC_BREAKPOINT )
  {
    // tr_sp->run_mode_flag = EVx_EXEC_IDLE; --dont change this flag! it screws up utlrt.
    // fprintf ( stderr, "TestTool exit with EVx_EXEC_BREAKPOINT in effect\n" ); //1-25
  }
  // tell the docmanager to have any of the already loaded documents to
  // register their envision objects

  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if( tryShmLock ) // is the semaphore avaliable?
  { // put in a block, incase we have to gate it.
    ewDocManager *docman = GetDocManager();
    if(docman)
    {
      docman->UnregisterObjects();
    }
    dump_comm();
    ev_remove_wnid_rec( m_senderid );    //2-8-10 VG  When a process exits, call this one
    EV_CURTP->UnRegister();
  }
  else
  { // 1-14-09 VG
    // 134144 03-15-2011 MEM
    ewDocManager *docman = GetDocManager();
    if(docman && docman->GetEwdvDebug() & EWDV_DEBUG_02)
    {
      fprintf ( stderr, "TestTool unregister skipped, shared memory access timeout.\n" );
    }
  }

  // save the toolbar positions,size?
  size_t i=0, count=0;
  wxString tbname;
  wxAuiPaneInfoArray& all_panes = m_mgr.GetAllPanes();
  for(i = 0, count = all_panes.GetCount(); i < count; ++i)
  {
    wxAuiPaneInfo& pane = all_panes.Item(i);
    wxSize mysize = pane.window->GetSize();
    wxPoint mypos = pane.window->GetPosition();
    if( pane.window->IsKindOf(CLASSINFO(wxToolBar)) )
    {
      tbname.Format("/Aui/Toolbar%zu/x", i );
      m_settings.ObtainLong (tbname, 0, mypos.x );
      tbname.Format("/Aui/Toolbar%zu/y", i );
      m_settings.ObtainLong (tbname, 0, mypos.y );
      tbname.Format("/Aui/Toolbar%zu/w", i );
      m_settings.ObtainLong (tbname, 0, mysize.GetWidth() );
      tbname.Format("/Aui/Toolbar%zu/h", i );
      m_settings.ObtainLong (tbname, 0, mysize.GetHeight() );

      wxLogMessage( wxT("pane[%zu] = %s shown:%d %d,%d, %dx%d"),
                    i,
                    pane.window->GetClassInfo()->GetClassName(),
                    pane.IsShown(),
                    mypos.x,
                    mypos.y,
                    mysize.GetWidth(),
                    mysize.GetHeight() );
    }
  }

  // MKS-7-28-2011 SPR 134765 - we dont need to save the history across launches.
  // m_docManager->FileHistorySaveAll ( *m_settings.GetConfig() );

  if (m_findReplaceData) {   //SPR162500
    delete m_findReplaceData;
    m_findReplaceData = NULL;
  }

  if(m_dlgFindReplace)
  {
    // wxFindReplaceData *fdat = m_dlgFind->GetData();
    // if (fdat) delete fdat; // do we have to delete this? -- cant its const.

    delete m_dlgFindReplace;
    m_dlgFindReplace = NULL;
  }

  if(m_proj_tags)
  {
    delete m_proj_tags;
    m_proj_tags  = NULL;
  }
  if(m_file_tags)
  {
    delete m_file_tags;
    m_file_tags = NULL;
  }
  if(m_project_history)
  {
    delete m_project_history;
    m_project_history = NULL;
  }

  m_mgr.UnInit(); // safe to call multiple times turn off the advance layout manager (so it doesnt core )
  delete m_docManager;
  m_docManager = NULL;

  while(!clientMessages.empty())
  {
    ClientMessageRecord * record = clientMessages.front();
    if(record == NULL)
    {
      break;
    }
    clientMessages.pop_front();
    delete record;

  }
  delete wxLog::SetActiveTarget(m_logOld);

  globalAppLibCache.Destroy();

  if(m_immediateTemporary != NULL)
  {
      if(m_immediateTemporary->isTemporary())
      {
          SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
          if(tryShmLock)
          {
              m_immediateTemporary->RemoveImmediateFile();
          }
      }
  }
  IdeStatusBar* sob = (IdeStatusBar*) wxWindow::FindWindowById(IDE_IDESTATUSBAR);
  if (sob)
  {
      delete sob;
      sob = nullptr;
  }

  if (m_fffRecordDlg)
  {
    delete m_fffRecordDlg;
    m_fffRecordDlg = nullptr;
  }

  delete m_dspRecordDlg;
  m_dspRecordDlg = nullptr;

  if (watermarkText)
  {
    delete watermarkText;
    watermarkText = NULL;
  }
}

// AppCommand is pretty huge function: instead of adding to its enormity, i chose to
// use this method specific to limit tables - it does the same set of tasks donein app command,
// but is specific to the limit Table
void IdeFrame::OnLimitTableMenuCommand(wxCommandEvent& event)
{
	if ( getFrameDebug() > 0 ) // 125695
		wxLogMessage(wxT("IdeFrame::OnLimitTableMenuCommand( %d ) entry"), event.GetId() );
	bool canAccessSharedMemory = UnisonCanAccessSharedMemory();

	if (event.GetId() == EXIT_MENU_ID )
	{
		// send the wxCloseEvent event
		Close( false ); // MEM 2009-10-27 125663  changed to NOT force the close here
	}
	if(event.GetId() == TOOLS_NEW_LIMITTABLE_ID)
    {
      if(!canAccessSharedMemory)
      {
        wxLogMessage(wxT("Unable to create enVision objects at a source breakpoint."));
        return;
      }
      ev_type new_type = EV_LIMIT_TABLE;
      wxString pathTmp = wxEmptyString;
      wxArrayString arrytypes;
      arrytypes.Add(ewObjectTypeName(new_type));
      NewObjectDialog dlog(this, wxT("Name:"),wxT("Create a new object"), arrytypes);
      dlog.SetValue(ewGenerateName(new_type));
      int returnCode = wxID_ANY;
      {
        SharedMemory::reverse_lock reverseShmLock;
        returnCode = dlog.ShowModal();
      }
      if (returnCode == wxID_OK)
      {
        // 140515 MEM 2012-02-20 get the derived application
        IdeApplication * ideApp = dynamic_cast<IdeApplication*>(wxTheApp);

        // 140515 MEM 2012-02-20 The client message handling should do it all
        if (ideApp) ideApp->SetCreatedBaseSymbol(dlog.GetCreateBaseSymbol());

      }
    }
    else if(canAccessSharedMemory && event.GetId() == TOOLS_OPEN_LIMITTABLE_ID)
    {
      wxArrayString arrytypes;
      arrytypes.Add(ewObjectTypeName(EV_LIMIT_TABLE));
      wxString pathTmp = wxEmptyString;
      wxArrayString objectList;

      // get a single name, will have to rewrite caller of SelectObject to deal with multiple returns
      int num_obj = ewFindObjectName2( this, arrytypes, objectList, wxEmptyString, true, true);// in ewObjectFinder.cpp
      for(int obj = 0 ; obj < objectList.GetCount() && num_obj > 0; obj++)
      {
        pathTmp = objectList[obj];
        m_docManager->CreateObject( pathTmp, NULL, wxDOC_SILENT, evOS_LIMITTABLE );
      }
    }
}

// 130678 2013-12-04 MEM
void IdeFrame::ApplyLayout()
{
  IdeSettings *settings = GetSettings();
  if (settings)
  {
	wxString perspective = settings->GetString("/Appearance/Layout/default1");
	if (!perspective.IsEmpty())
	{
	  wxString start_tag = wxT("<geometry>");
	  wxString end_tag = wxT("</geometry>");
	  int start = perspective.Find(start_tag);
	  int end = perspective.Find(end_tag);
	  start += start_tag.Length();
	  wxString geometry_string = perspective.substr(start, end-start);

	  int height = 0, width = 0;
	  wxPoint mainPosition;

	  sscanf(geometry_string.c_str(),"%d:%d:%d:%d", &mainPosition.x, &mainPosition.y, &width, &height);
	  SetSize(mainPosition.x, mainPosition.y, width, height);

	  //check that the toolbars needed already exist, if they don't then LoadPerspective won't do its job
	  wxArrayString tb_name_array;
	  GetToolbarNames(tb_name_array);

	  for (int tb_index = 0; tb_index < tb_name_array.GetCount(); tb_index++)
	  {
		if (!tb_name_array[tb_index].IsEmpty())
		{
		  wxString tag = wxString::Format("name=%s", tb_name_array[tb_index].c_str());

		  // if the toolbar is listed in the perspective and it doesn't already exist, then force it open.
		  if (perspective.Find(tag) != wxNOT_FOUND&& !m_mgr.GetPane(tb_name_array[tb_index]).IsOk())
		  {
			ForceToolbarCreation(tb_index);
		  }
		}
	  }

	  // we must prune off the <geometry> section or LoadPerspective will not load.
	  perspective = perspective.substr(end+end_tag.Length(), perspective.Length()- end-end_tag.Length());
	  if (!m_mgr.LoadPerspective(perspective, true))
	  {
		UnisonStatusText(wxT("Layout could not be loaded"), USTATUS_FOREVER);
	  }
	  else
	  {
		HideImmediateNotebook();
		m_mgr.GetPane(wxT("Immediate")).Hide();// when it first starts up, it doesn't have any tabs so never gets to code to hide

		// DO NOT ENABLE LOGGING FOR END USERS!!!!!
		if (!NeedsDebugLogging())/// 130678 2013-11-18 MEM now, hide it since we don't want users to see it unnecessarily
		 {
		  double widthPct, heightPct;
		  m_mgr.GetDockSizeConstraint(&widthPct, &heightPct);
		  m_mgr.SetDockSizeConstraint(widthPct, 1.0);
		  m_mgr.GetPane(wxT("Consoles")).Hide();
		 }
		m_mgr.Update(); // and make sure its all done.

		// update the toolbars based on what is visible.
		bool is_set = m_mgr.GetPane(wxT("Browsers")).IsOk() &&
		  m_mgr.GetPane(wxT("Browsers")).IsShown();
		GetMenuBar()->Check ( WINDOW_SHOW_BROWSERS, is_set );

		int toolbar_id = TOOLBAR_DYNAMIC_ID + 1;

		is_set = m_mgr.GetPane(wxT("Standard")).IsOk()
		   && m_mgr.GetPane(wxT("Standard")).IsShown();
		GetMenuBar()->Check ( toolbar_id, is_set );
		toolbar_id++;

		is_set = m_mgr.GetPane(wxT("Files")).IsOk()
		&& m_mgr.GetPane(wxT("Files")).IsShown();
		GetMenuBar()->Check ( toolbar_id, is_set );
		toolbar_id++;

		is_set = m_mgr.GetPane(wxT("Object")).IsOk()
		&& m_mgr.GetPane(wxT("Object")).IsShown();
		GetMenuBar()->Check ( toolbar_id, is_set );
		toolbar_id++;

		is_set = m_mgr.GetPane(wxT("Build")).IsOk()
		&& m_mgr.GetPane(wxT("Build")).IsShown();
		GetMenuBar()->Check ( toolbar_id, is_set );
		toolbar_id++;

		is_set = m_mgr.GetPane(wxT("Debug")).IsOk()
		&& m_mgr.GetPane(wxT("Debug")).IsShown();
		GetMenuBar()->Check ( toolbar_id, is_set );
		toolbar_id++;

		is_set = m_mgr.GetPane(wxT("Test")).IsOk()
		&& m_mgr.GetPane(wxT("Test")).IsShown();
		GetMenuBar()->Check ( toolbar_id, is_set );
		toolbar_id++;

		is_set = m_mgr.GetPane(wxT("Help")).IsOk()
		&& m_mgr.GetPane(wxT("Help")).IsShown();
		GetMenuBar()->Check ( toolbar_id, is_set );
		toolbar_id++;

		is_set = m_mgr.GetPane(wxT("Find")).IsOk()
		&& m_mgr.GetPane(wxT("Find")).IsShown();
		GetMenuBar()->Check ( toolbar_id, is_set );
		toolbar_id++;

		is_set = m_mgr.GetPane(wxT("Code")).IsOk()
		&& m_mgr.GetPane(wxT("Code")).IsShown();
		GetMenuBar()->Check ( toolbar_id, is_set );
	  }
	}
  }
}

// 130678 2013-12-04 MEM
void IdeFrame::OnSaveLayout(wxCommandEvent& event)
{
  IdeSettings *settings = GetSettings();
  if (settings)
  {
	// all we are saving are the toolbars,
	// The AUI manager saves all of the following in the call to SavePerspective.
	// However, we then have to prune out the support for Immediate Mode (for now at least)
	//   - the browsr tab that is focused.
	//   - whether the browser is visible or not.
	//   - the browser sash
	//   - whether the console is visible or not.
	//   - the console sash
	wxSize mainSize= GetSize();
	wxPoint mainPosition = GetPosition();
	wxString perspective = wxString::Format("<geometry>%d:%d:%d:%d</geometry>",
							  mainPosition.x, mainPosition.y, mainSize.GetWidth(), mainSize.GetHeight());

	// the aui manager iteratively goes through the panes and docks and encodes
	// the positions, sizes, and other layout into a string.
	perspective += m_mgr.SavePerspective();

	// now that we have all the pane and docking information
	if (!perspective.IsEmpty())
	{
	  // we need to remove the Immediate Mode from any perspective information
	  int start =  perspective.Find("name=Immediate");
	  if (start != wxNOT_FOUND)
	  {
		// get all of the perspective to the left of the Immediate mode perspective
		wxString left =  perspective.Left(start);

		// get all the perpective to the right of the Immediate name
		wxString right =   perspective.Right(perspective.Length() - start);

		// get all the perspective to the right of the end of the immediate mode perspective
		right = right.AfterFirst('|');

		// now that it has been removed, put the pieces back together
		perspective = left + right;
	  }

	  // remove the IsMaximized bit from all of the states
	  int i, pane_count;
	  wxAuiPaneInfoArray& paneArray = m_mgr.GetAllPanes();
	  for (i = 0, pane_count = paneArray.GetCount(); i < pane_count; ++i)
	  {
		 wxAuiPaneInfo& p = paneArray.Item(i);
		 if (!p.IsToolbar() && p.IsMaximized())
		 {
		   // we need to NOT save the maximized state. This is because the restore
		   // restores all windows even the ones that are hiddgen. Better to start the
		   // layout in a way we can control.
		   start =  perspective.Find(p.name);
		  if (start != wxNOT_FOUND)
		  {
			// we need to know the offset of "name=p.name"
			int offset = start + 6 + p.name.Length();

			// get all of the perspective to the left of the name of the maximized pane
			wxString left =  perspective.Left(offset);

			// get all the perpective to the right of the name of the maximized pane
			// save it as middle
			wxString middle = perspective.Right(perspective.Length() - offset);

			// move down to the state
			start = middle.Find("state=");
			if (start != wxNOT_FOUND)
			{
			  unsigned int optionMaximized       = 1 << 16;

			  // append everything to the left of state back onto the left string
			  left += middle.Left(start);

			  // reset middle to be everything to the right of state=
			  middle = middle.Right(middle.Length() - (start + 6));

			  // the state is at the actual front of the string.
			  // state is now JUST the state string
			  wxString state_string = middle.BeforeFirst(';');
			  int amount_to_truncate = state_string.Length();

			  // get the rest of the state and make sure we turn off JUST Maximized.
			  unsigned int state = p.state & ~optionMaximized;

			  // append the new state= to the left string
			  left += wxString::Format(wxT("state=%u"), state);

			  // now we want to put the rest of the string back on. However, middle currently contains the
			  // old state value so we need to make an adjustment
			  left += middle.Right(middle.Length() - amount_to_truncate);
			}
			perspective = left;
		  }
		  break;
		 }
	   }

	  wxAuiPaneInfo& p = m_mgr.GetPane(wxT("Consoles"));

	  // we need to adjust the Consoles best size
	  start =  perspective.Find("name=Consoles");
	  if (start != wxNOT_FOUND && p.IsOk()) // if p.window != NULL
	  {
		// get all of the perspective to the left of name=Consoles
		wxString left =  perspective.Left(start);
		wxString middle = perspective.Right(perspective.Length() - start);

		// move down to the bestw
		start = middle.Find("bestw=");
		if (start != wxNOT_FOUND)
		{
		  left += middle.Left(start);
		  middle = middle.Right(middle.Length() - start);
		  middle = middle.AfterFirst(';'); // get past bestw=%d;
		  middle = middle.AfterFirst(';'); // get past besth=%d;

		  wxSize size = p.window->GetSize();
		  int bestw = size.GetWidth();
		  int besth = size.GetHeight();

		  left += wxString::Format("bestw=%d;besth=%d;", bestw, besth);
		  perspective = left + middle;
		}
	  }

	  // remove the extra doc specifications
	  start = perspective.Find("dock_size");
	  if (start != wxNOT_FOUND)
	  {
		wxString left = perspective.Left(start);
		wxString right = perspective.Right(perspective.Length() - start);

		wxString dock_size = right.BeforeFirst('|');
		while (!dock_size.IsEmpty())
		{
		  // adjust the right to be past the current dock_size(x,y,z)=nnn
		  // We move past the '|'
		  right = right.AfterFirst('|');

		  // now we have dock_size(x,y,z)=nnn we need to determin if we keep this
		  // dock_size or dump it. We only keep Browser and Console. Otherwise we
		  // get caught up in the bad pane restore. To do that, we need to look
		  // at the x in dock_size(x,y,z)=nnn
		  wxString pane_string = dock_size.AfterFirst('(');

		  // pane_string should be x,y,z)=nnn
		  if (!pane_string.IsEmpty())
		  {
			int pane_no = 0;
			pane_string = pane_string.BeforeFirst(',');

			if (!pane_string.IsEmpty())
			{
			  sscanf(pane_string.c_str(), "%d", &pane_no);
			  if (pane_no != wxAUI_DOCK_CENTER && pane_no != wxAUI_DOCK_RIGHT)
			  {
				left += dock_size + "|";
			  }
			}
		  }

		  // now get us to the next dock_size(x,y,z)=nnn
		  dock_size = right.BeforeFirst('|');
		}
		perspective = left;
	  }

	  // save the string to the config structure
	  settings->ObtainString("/Appearance/Layout/default1", 0, perspective);
	}

	// Browser focus is a separate setting
	wxString FocusedName = "Files";
	wxAuiNotebook *browserfarm = (wxAuiNotebook *)wxWindow::FindWindowById( IDE_BROWSERFARM); //
    wxWindow *panel =  GetActivePage(browserfarm);

	if(panel && panel->IsKindOf(CLASSINFO(BrowserTreeListCtrl)))
    {
      BrowserTreeListCtrl * btree = (BrowserTreeListCtrl *)panel;
      ewView * view = btree->GetView();
	  if (view && view->IsKindOf(CLASSINFO(IdeObjectsView)))
	  {
        FocusedName = "Objects";
	  }
    }
    else if(panel && panel->IsKindOf(CLASSINFO(CtagsTreeCtrl)))
    {
      CtagsTreeCtrl * ctree = (CtagsTreeCtrl *)panel;
      ewView * view = ctree->GetView();
	  if (view && view->IsKindOf(CLASSINFO(IdeCtagsView)))
	  {
        FocusedName = "Project Tags";
	  }
    }

	if (!FocusedName.IsEmpty())
	{
	  settings->ObtainString("/Browser/Appearance/Focused1", 0, FocusedName);
	}
  }
}

// AppCommand is pretty huge function: instead of adding to its enormity, i chose to
// use this method specific to Concurrent Test - it does the same set of tasks done in app command,
// but is specific to the Concurrent Test
void IdeFrame::OnConcurrentTestMenuCommand(wxCommandEvent& event)
{
	bool canAccessSharedMemory = UnisonCanAccessSharedMemory();

	if(event.GetId() == TOOLS_NEW_CONCURRENT_ID)
    {
      if(!canAccessSharedMemory)
      {
        wxLogMessage(wxT("Unable to create enVision objects at a source breakpoint."));
        return;
      }
      // 143556 MEM 2012-07-25
      ev_type new_type = EV_CTESTGROUP;
      wxString pathTmp = wxEmptyString;
      wxArrayString arrytypes;
      arrytypes.Add(ewObjectTypeName(new_type));
      NewObjectDialog dlog(this, wxT("Name:"),wxT("Create a new object"), arrytypes);
      dlog.SetValue(ewGenerateName(new_type));
      int returnCode = wxID_ANY;
      {
        SharedMemory::reverse_lock reverseShmLock;
        returnCode = dlog.ShowModal();
      }
      if (returnCode == wxID_OK)
      {
        IdeApplication * ideApp = dynamic_cast<IdeApplication*>(wxTheApp);

        // Updated to the new way to open a newly created object based on SPR 140515 MEM
        if (ideApp) ideApp->SetCreatedBaseSymbol(dlog.GetCreateBaseSymbol());
      }
    }
    else if(canAccessSharedMemory && event.GetId() == TOOLS_OPEN_CONCURRENT_ID)
    {
      wxArrayString arrytypes;
      // 143556 MEM 2012-07-25
      arrytypes.Add(ewObjectTypeName(EV_CTESTGROUP));
      wxString pathTmp = wxEmptyString;
      wxArrayString objectList;

      // get a single name, will have to rewrite caller of SelectObject to deal with multiple returns
      int num_obj = ewFindObjectName2( this, arrytypes, objectList, wxEmptyString, true, true);// in ewObjectFinder.cpp
      for(int obj = 0 ; obj < objectList.GetCount() && num_obj > 0; obj++)
      {
        pathTmp = objectList[obj];
        m_docManager->CreateObject( pathTmp, NULL, wxDOC_SILENT, ewOS_OBJCONCURTEST );
      }
    }
}

void IdeFrame::OnDeviceSetupMenuCommand(wxCommandEvent& event)
{
	bool canAccessSharedMemory = UnisonCanAccessSharedMemory();

	if(event.GetId() == TOOLS_NEW_DEVICE_SETUP_ID)
    {
      if(!canAccessSharedMemory)
      {
        wxLogMessage(wxT("Unable to create Unison objects at a source breakpoint."));
        return;
      }
      // 143556 MEM 2012-07-25
      ev_type new_type = EV_DEVICE_SETUP;
      wxString pathTmp = wxEmptyString;
      wxArrayString arrytypes;
      arrytypes.Add(ewObjectTypeName(new_type));
      NewObjectDialog dlog(this, wxT("Name:"),wxT("Create a new object"), arrytypes);
      dlog.SetValue(ewGenerateName(new_type));
      int returnCode = wxID_ANY;
      {
        SharedMemory::reverse_lock reverseShmLock;
        returnCode = dlog.ShowModal();
      }
      if (returnCode == wxID_OK)
      {
        IdeApplication * ideApp = dynamic_cast<IdeApplication*>(wxTheApp);

        if (ideApp) ideApp->SetCreatedBaseSymbol(dlog.GetCreateBaseSymbol());
      }
    }
    else if(canAccessSharedMemory && event.GetId() == TOOLS_OPEN_DEVICE_SETUP_ID)
    {
      wxArrayString arrytypes;
      // 143556 MEM 2012-07-25
      arrytypes.Add(ewObjectTypeName(EV_DEVICE_SETUP));
      wxString pathTmp = wxEmptyString;
      wxArrayString objectList;

      // get a single name, will have to rewrite caller of SelectObject to deal with multiple returns
      int num_obj = ewFindObjectName2( this, arrytypes, objectList, wxEmptyString, true, true);// in ewObjectFinder.cpp
      for(int obj = 0 ; obj < objectList.GetCount() && num_obj > 0; obj++)
      {
        pathTmp = objectList[obj];
        m_docManager->CreateObject( pathTmp, NULL, wxDOC_SILENT, evOS_OBJDEVICE_SETUP);
      }
    }
}

/*
signed int wxExecute(const wxString& command, int sync = wxEXEC_ASYNC, wxProcess *callback = NULL)

If callback isn't NULL and if execution is asynchronous, wxProcess::OnTerminate will be
called when the process finishes. Specifying this parameter also allows you to redirect
the standard input and/or output of the process being launched by calling Redirect. If
the child process IO is redirected, under Windows the process window is not shown by
default (this avoids having to flush an unnecessary console for the processes which don't
create any windows anyhow) but a wxEXEC_NOHIDE flag can be used to prevent this from
happening, i.e. with this flag the child process window will be shown normally.
*/

/// events that the application performs
void IdeFrame::OnAppCommand(wxCommandEvent& event)
{
    if ( getFrameDebug() > 0 )
        wxLogMessage(wxT("IdeFrame::OnAppCommand( %d ) entry"), event.GetId() );
    bool canAccessSharedMemory = UnisonCanAccessSharedMemory();

    IdeApplication * ideApp = dynamic_cast<IdeApplication*>(wxTheApp);
    if (ideApp)
        ideApp->SetCreatedBaseSymbol(NULL);

    auto eventId = event.GetId();

    if (eventId == EXIT_MENU_ID )
        Close(false);

    if (eventId > SUBMENU_SOURCE_FILE_ID && eventId < TOOLS_SOURCE_END)
    {
        if(eventId == TOOLS_NEW_SOURCE_ID)
            m_docManager->OnFileNew (event);
        else if(eventId == TOOLS_OPEN_SOURCE_ID)
            m_docManager->OnFileOpen (event);
    }
  else if (eventId > SUBMENU_TEST_EDITOR_ID && eventId < TOOLS_TEST_END)
  {
    if(eventId == TOOLS_NEW_TEST_ID)
    {
      if(!canAccessSharedMemory)
      {
        // 134144 03-15-2011 MEM moved to a status message
        UnisonStatusText(wxT("Unable to create objects when the system is busy."), USTATUS_FOREVER);
        return;
      }

      ev_type new_type = EV_TESTGROUP;
      wxString pathTmp = wxEmptyString;
      wxArrayString arrytypes;
      arrytypes.Add(ewObjectTypeName(new_type));
      NewObjectDialog dlog(this, wxT("Name:"),wxT("Create a new object"), arrytypes);
      dlog.SetValue(ewGenerateName(new_type));
      int returnCode = wxID_ANY;
      {
        SharedMemory::reverse_lock reverseShmLock;
        returnCode = dlog.ShowModal();
      }
      if (returnCode == wxID_OK)
      {
        if (ideApp)
            ideApp->SetCreatedBaseSymbol(dlog.GetCreateBaseSymbol());
      }
    }
    else if(canAccessSharedMemory && eventId == TOOLS_OPEN_TEST_ID)
    {
      wxArrayString arrytypes;

      arrytypes.Add(ewObjectTypeName(EV_TESTGROUP));
      wxString pathTmp = wxEmptyString;
      wxArrayString objectList;

      // get a single name, will have to rewrite caller of SelectObject to deal with multiple returns
      int num_obj = ewFindObjectName2( this, arrytypes, objectList, wxEmptyString, true, true);// in ewObjectFinder.cpp
      for(int obj = 0 ; obj < objectList.GetCount() && num_obj > 0; obj++)
      {
        pathTmp = objectList[obj];
        m_docManager->CreateObject( pathTmp, NULL, wxDOC_SILENT, ewOS_OBJTEST );
      }
    }
  }
  else if (eventId > SUBMENU_FUNC_EDITOR_ID && eventId < TOOLS_FUNC_END)
  {

    if( eventId == TOOLS_NEW_FUNC_ID)
    {
      if(!canAccessSharedMemory)
      {
        // 134144 03-15-2011 MEM moved to a status message
        UnisonStatusText(wxT("Unable to create objects when the system is busy."), USTATUS_FOREVER);
        // wxLogMessage(wxT("Unable to create objects at a source breakpoint."));
        return;
      }

      ev_type new_type = EV_FUNCTION_CALL;
      wxString pathTmp = wxEmptyString;
      wxArrayString arrytypes;
      arrytypes.Add(ewObjectTypeName(new_type));
      NewObjectDialog dlog(this, wxT("Name:"),wxT("Create a new object"), arrytypes);
      dlog.SetValue(ewGenerateName(new_type));
      int returnCode = wxID_ANY;
      {
        SharedMemory::reverse_lock reverseShmLock;
        returnCode = dlog.ShowModal();
      }
      if (returnCode == wxID_OK)
      {
        // 140515 MEM 2012-02-17 The client message handling should do it all
        if (ideApp) ideApp->SetCreatedBaseSymbol(dlog.GetCreateBaseSymbol());
      }
    }
    else if(canAccessSharedMemory &&eventId == TOOLS_OPEN_FUNC_ID)
    {
      wxArrayString arrytypes;
      arrytypes.Add(ewObjectTypeName(EV_FUNCTION_CALL));
      wxString pathTmp = wxEmptyString;
      wxArrayString objectList;

      // get a single name, will have to rewrite caller of SelectObject to deal with multiple returns
      int num_obj = ewFindObjectName2( this, arrytypes, objectList, wxEmptyString, true, true);// in ewObjectFinder.cpp
      for(int obj = 0 ; obj < objectList.GetCount() && num_obj > 0; obj++)
      {
        pathTmp = objectList[obj];
        m_docManager->CreateObject( pathTmp, NULL, wxDOC_SILENT, evOS_OBJFUNCCALL );
      }
    }
  }
    else if (eventId > SUBMENU_WFDES_EDITOR_ID && eventId < TOOLS_WFDES_END)
  {

    if( eventId == TOOLS_NEW_WFDES_ID)
    {
      if(!canAccessSharedMemory)
      {
        // 134144 03-15-2011 MEM moved to a status message
        UnisonStatusText(wxT("Unable to create objects when the system is busy."), USTATUS_FOREVER);
        //wxLogMessage(wxT("Unable to create objects at a source breakpoint."));
        return;
      }

      ev_type new_type = EV_WAFER_DESCRIPTOR;
      wxString pathTmp = wxEmptyString;
      wxArrayString arrytypes;
      arrytypes.Add(ewObjectTypeName(new_type));
      NewObjectDialog dlog(this, wxT("Name:"),wxT("Create a new object"), arrytypes);
      dlog.SetValue(ewGenerateName(new_type));
      int returnCode = wxID_ANY;
      {
        SharedMemory::reverse_lock reverseShmLock;
        returnCode = dlog.ShowModal();
      }
      if (returnCode == wxID_OK)
      {
        // 140515 MEM 2012-02-17 The client message handling should do it all
        if (ideApp) ideApp->SetCreatedBaseSymbol(dlog.GetCreateBaseSymbol());
      }
    }
    else if(canAccessSharedMemory &&eventId == TOOLS_OPEN_WFDES_ID)
    {
      wxArrayString arrytypes;
      arrytypes.Add(ewObjectTypeName(EV_WAFER_DESCRIPTOR));
      wxString pathTmp = wxEmptyString;
      wxArrayString objectList;

      // get a single name, will have to rewrite caller of SelectObject to deal with multiple returns
      int num_obj = ewFindObjectName2( this, arrytypes, objectList, wxEmptyString, true, true);// in ewObjectFinder.cpp
      for(int obj = 0 ; obj < objectList.GetCount() && num_obj > 0; obj++)
      {
        pathTmp = objectList[obj];
        m_docManager->CreateObject( pathTmp, NULL, wxDOC_SILENT, evOS_OBJWAFERDESCRIPTOR );
      }
    }
  }
  else if (eventId > SUBMENU_BIN_EDITOR_ID && eventId < TOOLS_BIN_END)
  {

    if( eventId == TOOLS_NEW_BIN_ID)
    {
      if(!canAccessSharedMemory)
      {
        // 134144 03-15-2011 MEM moved to a status message
        UnisonStatusText(wxT("Unable to create objects when the system is busy."), USTATUS_FOREVER);
        //wxLogMessage(wxT("Unable to create objects at a source breakpoint."));
        return;
      }

      ev_type new_type = EV_BIN;
      wxString pathTmp = wxEmptyString;
      wxArrayString arrytypes;
      arrytypes.Add(ewObjectTypeName(new_type));
      NewObjectDialog dlog(this, wxT("Name:"),wxT("Create a new object"), arrytypes);
      dlog.SetValue(ewGenerateName(new_type));
      int returnCode = wxID_ANY;
      {
        SharedMemory::reverse_lock reverseShmLock;
        returnCode = dlog.ShowModal();
      }
      if (returnCode == wxID_OK)
      {
          pathTmp = dlog.GetValue();
          BinDocument *binDoc = (BinDocument *)m_docManager->FindDocument("Bin List", ewDOCVIEW_SERVICE );
          if(binDoc == NULL) // create and initialize the service
              binDoc = (BinDocument *) m_docManager->CreateService( "Bin List", wxDOC_SILENT, 0 );
          if (binDoc)
              binDoc->SelectBin( pathTmp, true );
      }
    }
    else if (canAccessSharedMemory &&eventId == TOOLS_OPEN_BIN_ID)
    {
      wxArrayString arrytypes;
      arrytypes.Add(ewObjectTypeName(EV_BIN));
      wxString pathTmp = wxEmptyString;
      wxArrayString objectList;
      //
      // get a single name, will have to rewrite caller of SelectObject to deal with multiple returns
      int num_obj = ewFindObjectName2( this, arrytypes, objectList, wxEmptyString, true, true);// in ewObjectFinder.cpp
      for (int obj = 0 ; obj < objectList.GetCount() && num_obj > 0; obj++)
      {
        pathTmp = objectList[obj];
        BinDocument *binDoc = (BinDocument *)m_docManager->FindDocument("Bin List", ewDOCVIEW_SERVICE );
        if (binDoc == NULL) // create and initialize the service
          binDoc = (BinDocument *) m_docManager->CreateService( "Bin List", wxDOC_SILENT, 0 );
        if (binDoc)
          binDoc->SelectBin( pathTmp, false );
      }
    }
  }
  else if (eventId > SUBMENU_APP_LIB_ID && eventId < TOOLS_APP_LIB_END)
  {
    if(eventId == TOOLS_NEW_APP_LIB_ID)
    {
      if(!canAccessSharedMemory)
      {
        // 134144 03-15-2011 MEM moved to a status message
        UnisonStatusText(wxT("Unable to create objects when the system is busy."), USTATUS_FOREVER);
        //wxLogMessage(wxT("Unable to create objects at a source breakpoint."));
        return;
      }
      ev_type new_type = EV_APPL_LIB;
      wxString pathTmp = wxEmptyString;
      wxArrayString arrytypes;
      arrytypes.Add(ewObjectTypeName(new_type));
      NewObjectDialog dlog(this, wxT("Name:"),wxT("Create a new object"), arrytypes);
      dlog.SetValue(ewGenerateName(new_type));
      int returnCode = wxID_ANY;
      {
        SharedMemory::reverse_lock reverseShmLock;
        returnCode = dlog.ShowModal();
      }
      if (returnCode == wxID_OK)
      {
        // 140515 MEM 2012-02-17 The client message handling should do it all
        if (ideApp) ideApp->SetCreatedBaseSymbol(dlog.GetCreateBaseSymbol());
      }
    }
    else if(canAccessSharedMemory && eventId == TOOLS_OPEN_APP_LIB_ID)
    {
      wxArrayString arrytypes;
      arrytypes.Add(ewObjectTypeName(EV_APPL_LIB));
      wxString pathTmp = wxEmptyString;
      wxArrayString objectList;

      // get a single name, will have to rewrite caller of SelectObject to deal with multiple returns
      int num_obj = ewFindObjectName2( this, arrytypes, objectList, wxEmptyString, true, true);// in ewObjectFinder.cpp
      for(int obj = 0 ; obj < objectList.GetCount() && num_obj > 0; obj++)
      {
        pathTmp = objectList[obj];
        m_docManager->CreateObject( pathTmp, NULL, wxDOC_SILENT, ewOS_OBJAPPLIB );
      }
    }
  }
  else if (eventId == HELP_ON_KEYS )
    {
      make_menu_editor_dialog ( this );
    }
  else if (eventId == VERSION_MENU_ID )
    {
      make_version_dialog(this);
    }
  else if (eventId == WHATS_THIS_MENU_ID )
    {
      if (m_docManager)
	{
	  // get active document, is there one, what is it ?
	  ewDocument *cdoc = m_docManager->GetCurrentDocument();
	  // if cdoc name == IdeStcDocument
	  if ( cdoc && cdoc->GetDocumentName().Cmp ("IdeStcDocument") == 0 )
	    {
	      IdeStcView *sview = (IdeStcView*) cdoc->GetFirstView();
	      if (sview)  // we need to know the
		{
		  StcWindow *l_stc = sview->GetEditor();
		  if (l_stc)
		    {
		      std::string link;
		      int cpos = l_stc->GetCurrentPos();   // -stc current position,
		      wxString w1,w2,w3,w4,w5;
		      l_stc->WordInfo ( cpos, w1,w2,w3,w4,w5 ); // collect words from position

		      wxString targetName; // get the location of the help distribution, tag file
		      wxGetEnv(wxT("TARGET_NAME"), &targetName);
		      wxString basedir = "/opt/ltx/releases/" + targetName + "/common/unison_doc/UnisonAPI/html/"; // eeek hard code!
 		      wxString tagpath = basedir + "default.tags" ;

		      doxy_engine ohmy ( tagpath.c_str() );  // fire up the engine
		      if ( ohmy.Init() ) // did it work?
			{
			  // get raw context information from the editor
			  char wit = ohmy.WhatIsIt ( w2.c_str(), w4.c_str(), w1.c_str(), w5.c_str(), w3.c_str() );
			  // get something from the doxygen tagfile to display...
			  int num = ohmy.FindMyString ( w1.c_str(), wit, w2.c_str(), link );
			  if ( num == 0 ) // helpless --
			    {
			      UnisonStatusText( "No Help for : " + w1 );
			    }
			  else // if (num == 1) // we lucked out!
			    {
			      SetStatusText( " " ); // clear status text
			      IdeDocumentDisplay docDisplay;
			      std::string mydoc = "file://";
			      mydoc.append ( basedir  );
			      mydoc.append (link);
			      docDisplay.ShowDocument ( mydoc.c_str() );
			    }
			}
		      else // no help system, note, dont punish.
			{
            // 134144 03-15-2011 MEM moved to a status message
            wxString msg = wxString::Format(wxT("Warning: no help installed, %s not found "), tagpath.c_str() );
            UnisonStatusText(msg, USTATUS_FOREVER);
            //wxLogMessage( wxT("Warning: no help installed, %s not found "), tagpath.c_str() );
			}
		    }
		}
	    }
	}
    }
  else if (eventId == HELP_WXWIDGETS_ID ) // legacy
    {
    }
  else if (eventId ==  TOOLS_PLOTWS ) // legacy(TOOLS_DEOXYGEN)
    {
    }
  else if (eventId >= SUBMENU_PLOTWSA_ID && eventId <= SUBMENU_PLOTWSG_ID )
    {
      // wxLogMessage( wxT(" plotws request id=%d range = %d..%d"), eventId, SUBMENU_PLOTWSA_ID, SUBMENU_PLOTWSG_ID );

      IdePlotDocument* plotdoc = NULL;
      if( eventId == SUBMENU_PLOTWSA_ID )
	{
	  plotdoc = (IdePlotDocument*)GetDocManager()->FindDocument(ideApp->PlotWsName(0), ewDOCVIEW_SERVICE );
	  if (plotdoc == NULL)
	    plotdoc = (IdePlotDocument*)GetDocManager()->CreateService( ideApp->PlotWsName(0), wxDOC_SILENT, ewOS_UNKNOWN );
	}
      else if( eventId == SUBMENU_PLOTWSB_ID )
	{
	  plotdoc = (IdePlotDocument*)GetDocManager()->FindDocument(ideApp->PlotWsName(1), ewDOCVIEW_SERVICE );
	  if (plotdoc == NULL)
	    plotdoc = (IdePlotDocument*)GetDocManager()->CreateService( ideApp->PlotWsName(1), wxDOC_SILENT, ewOS_UNKNOWN );
	}
      else if( eventId == SUBMENU_PLOTWSC_ID )
	{
	  plotdoc = (IdePlotDocument*)GetDocManager()->FindDocument(ideApp->PlotWsName(2), ewDOCVIEW_SERVICE );
	  if (plotdoc == NULL)
	    plotdoc = (IdePlotDocument*)GetDocManager()->CreateService( ideApp->PlotWsName(2), wxDOC_SILENT, ewOS_UNKNOWN );
	}
      else if( eventId == SUBMENU_PLOTWSD_ID )
	{
	  plotdoc = (IdePlotDocument*)GetDocManager()->FindDocument(ideApp->PlotWsName(3), ewDOCVIEW_SERVICE );
	  if (plotdoc == NULL)
	    plotdoc = (IdePlotDocument*)GetDocManager()->CreateService( ideApp->PlotWsName(3), wxDOC_SILENT, ewOS_UNKNOWN );
	}
      else if( eventId == SUBMENU_PLOTWSE_ID )
	{
	  plotdoc = (IdePlotDocument*)GetDocManager()->FindDocument(ideApp->PlotWsName(4), ewDOCVIEW_SERVICE );
	  if (plotdoc == NULL)
	    plotdoc = (IdePlotDocument*)GetDocManager()->CreateService( ideApp->PlotWsName(4), wxDOC_SILENT, ewOS_UNKNOWN );
	}
      else if( eventId == SUBMENU_PLOTWSF_ID )
	{
	  plotdoc = (IdePlotDocument*)GetDocManager()->FindDocument(ideApp->PlotWsName(5), ewDOCVIEW_SERVICE );
	  if (plotdoc == NULL)
	    plotdoc = (IdePlotDocument*)GetDocManager()->CreateService( ideApp->PlotWsName(5), wxDOC_SILENT, ewOS_UNKNOWN );
	}
      else if( eventId == SUBMENU_PLOTWSG_ID )
	{
	  plotdoc = (IdePlotDocument*)GetDocManager()->FindDocument(ideApp->PlotWsName(6), ewDOCVIEW_SERVICE );
	  if (plotdoc == NULL)
	    plotdoc = (IdePlotDocument*)GetDocManager()->CreateService( ideApp->PlotWsName(6), wxDOC_SILENT, ewOS_UNKNOWN );
	}
    }
  else if (eventId == TOOLS_PS_EF )  // legacy
    {
    }
  else if (eventId == OPTIONS_IDE_ID )
    {
      // Before we do anything, query the mainwindow geometry to make sure that we
      // only update change it we intentionally want to
      wxSize mainSize, cur_mainSize;
      wxPoint mainPosition, cur_mainPosition;
      mainSize.SetHeight(m_settings.GetLong(wxT("/Appearance/Geometry/height")));
      mainSize.SetWidth(m_settings.GetLong( wxT("/Appearance/Geometry/width")));
      mainPosition.x = m_settings.GetLong( wxT("/Appearance/Geometry/x"));
      mainPosition.y = m_settings.GetLong( wxT("/Appearance/Geometry/y"));
      // something went through the OK action... send an update request to all views
      if (make_config_options_dialog( this ) && m_docManager != NULL)
      {
        ConfigToolbars();

        wxMenuBar *mymb = GetMenuBar();
        if (mymb) // fix menu checkboxes per config state
        {
          mymb->Check (ENABLE_TIPS_MENU_ID, m_settings.GetBool (wxT("/Appearance/ToolTips/Enable")));
          if (mymb->IsChecked(ENABLE_TIPS_MENU_ID) != GetShowToolTips())
          {
            SetShowToolTips(mymb->IsChecked(ENABLE_TIPS_MENU_ID));
            SetToolTipEnable(this, GetShowToolTips(), m_settings.GetLong(wxT("/Appearance/ToolTips/Delay")));
          }

          mymb->Check (ENABLE_TAGNAME_MENU_ID, m_settings.GetBool (wxT("/TestEditor/TagName")));
          if (mymb->IsChecked(ENABLE_TAGNAME_MENU_ID) != GetShowTagName()) {
            SetShowTagName(mymb->IsChecked(ENABLE_TAGNAME_MENU_ID));
          }
        }
        // Query update Geometry
        cur_mainSize.SetHeight(m_settings.GetLong(wxT("/Appearance/Geometry/height")));
        cur_mainSize.SetWidth(m_settings.GetLong( wxT("/Appearance/Geometry/width")));
        cur_mainPosition.x = m_settings.GetLong( wxT("/Appearance/Geometry/x"));
        cur_mainPosition.y = m_settings.GetLong( wxT("/Appearance/Geometry/y"));
        // compare the prev and cur geometry, if different then update display
        if (mainSize.GetHeight() != cur_mainSize.GetHeight() ||
            mainSize.GetWidth() != cur_mainSize.GetWidth() ||
            mainPosition.x != cur_mainPosition.x ||
            mainPosition.y != cur_mainPosition.y)
            ApplyGeometry();  // SPR127453
        m_docManager->SetEwdvDebug ( m_settings.GetLong("/Internal/DocMgr/Debug") ); // any debugging?

        m_docManager->UpdateAllViews((wxObject*)exVIEW_REASON_CONFIG_ANY);
      }
    }
  else if ( eventId == OPTIONS_MENU_ID ) // 126103
    {
      make_menu_editor_dialog ( this );
    }
  else if ( eventId == SAVE_GEO_MENU_ID )
    {
      SaveGeometry();
    }
  else if ( eventId == SERVICE_RECORD_FFF_ID ) // 25051
    {
      if (m_fffRecordDlg == NULL)
          m_fffRecordDlg = new RFFocusFrequencyDlg( this );
      m_fffRecordDlg->Show();
    }
  else if ( event.GetId() == SERVICE_RECORD_DSP_ID )
    {
      if (!m_dspRecordDlg)
          m_dspRecordDlg = new RFDspFrequencyDlg( this );
      m_dspRecordDlg->Show();
    }
  else if ( eventId == SERVICE_BIF_SERIAL_ID )
    {
      SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
      if( UnisonCanAccessSharedMemory() && tryShmLock)
      {
           EV_CURTP->SetBIFGroupSerialMode(GetMenuBar()->IsChecked(SERVICE_BIF_SERIAL_ID));
      }
    }
  else if ( eventId == SERVICE_BIF_DEBUG_ID )
    {
      SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
      if( UnisonCanAccessSharedMemory() && tryShmLock)
      {
          EV_CURTP->SetBIFGroupDebugMode(GetMenuBar()->IsChecked(SERVICE_BIF_DEBUG_ID));
      }
    }
    // 151889 MEM 2014-02-20
  else if ( eventId == SERVICE_SET_QUALIFIED_ID )
    {
      SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
	  if (UnisonCanAccessSharedMemory() && tryShmLock)
	  {
		// do not actually get the semaphore here. If you do, then no other tools will be allowed to access
		// shared memory while the dialog is up... that's really not friendly.
		LTXSetQualifiedOSDialog *dialog = new LTXSetQualifiedOSDialog(this, wxID_ANY, wxT("Set Qualified OS"));
    SharedMemory::reverse_lock reverseShmLock;
		dialog->ShowModal();  // show dialog and capture results
		dialog->Destroy();
	  }
	  else
	  {
		UnisonStatusText( "Cannot set qualified OS while the system is busy." ); // failed, issue minimal help
	  }
	}
  else if ( eventId == SERVICE_EXTVALIDATION_ID ) // 152370 stinger extended validation
    {
      SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
      if( UnisonCanAccessSharedMemory() && tryShmLock)
      {
          EV_CURTP->SetExtendedValidationMode(GetMenuBar()->IsChecked(SERVICE_EXTVALIDATION_ID));
      }
    }
  else if ( eventId == SERVICE_DISCOMPRESSION_ID ) //161328 Add Disable All Compression check box
    {
      SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
      if( UnisonCanAccessSharedMemory() && tryShmLock )
      {
          EV_CURTP->SetDisableAllCompression(GetMenuBar()->IsChecked(SERVICE_DISCOMPRESSION_ID));
      }
    }
  else if ( eventId == SERVICE_PERF_TUNE_ID ) // 151024 add performance tuning
    {
      SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
      if( UnisonCanAccessSharedMemory() && tryShmLock)
      {
          EV_CURTP->SetBIFTuningMode(GetMenuBar()->IsChecked( eventId ));
      }
    }
  else if ( eventId == SERVICE_EXPORT_ID)
  {
      bool changed;
      int answer= wxID_YES;
      {
          SharedMemory::lock shmLock;
          changed = EV_CURTP->changed;
      }
      if (changed)
      {
          answer = LTXMessageDialog("Warning: The current program has not been saved.\nFiles saved to disk are used when exporting a program.\nAre you sure you want to continue?", 
                                      "Export with Unsaved Changes", wxYES|wxNO, this);
      }
      if (answer == wxID_YES)
      {
        ExportDialog *dialog = new ExportDialog( this, wxID_ANY, wxT("Export test program"));
        dialog->ShowModal();  // show dialog and capture results
        dialog->Destroy();
      }
  }
  else if (eventId == SERVICE_TEST_METHOD_SPECIFICATION)
  {
        TestMethodSpecificationDialog *dialog = new TestMethodSpecificationDialog( this, wxID_ANY, wxT("Test Method Specification"));
        auto rval = dialog->ShowModal();
        if (rval == wxID_OK)
        {
            auto outFile = dialog->GetOutputFilePath();
            std::vector<std::string> testMethods = dialog->GetTestMethodNames();
            std::vector<BaseSymbol*> testGroups = EV_GetObjectPtrVector(EV_TESTGROUP, nullptr, true);
            if (testGroups.size() > 0)
            {
                // Doesn't matter what UTL_UTest it is as they all just push the responsibility to somewhere else
                UTL_UTest* uTest = static_cast<EVO_SharedFlowNode*>(testGroups.at(0))->GetTestGroupExecObj();
                ostringstream message;
                if (uTest && uTest->DumpMethodsYAML(testMethods, outFile))
                {
                    message << "Outputted " << testMethods.size() << " Test Method(s) " << " to \"" << outFile << "\"";
                }
                else
                {
                    message << "Outputted unsupported Test Method(s)" << " to \"" << outFile << "\"";
                }

		        UnisonStatusText(message.str());    
            }
        }
        dialog->Destroy();
  }
  else if ( eventId == REMOTE_DEBUG_ENABLE_ID)
  {
    remoteDebugDialog = new RemoteDebugDialog( this, wxID_ANY, wxT("Enable Remote Debug"));
    remoteDebugDialog->ShowModal();
    if (remoteDebugDialog != nullptr) // check if an event destroyed the window
    {
      remoteDebugDialog->Destroy();
      remoteDebugDialog = nullptr;
    }
  }
  else if ( eventId == REMOTE_DEBUG_DISABLE_ID)
  {
      int answer = LTXMessageDialog("Do you wish to end the current remote debug session?", 
                                      "End Remote Debug", wxYES|wxNO, this);
      if (answer == wxID_YES)
      {
        stgcore::Encryption::EndRemoteDebugSession();
      }
  }
  else if (eventId == TOOLS_PRIVACY_EDITOR_ID)
  {
    PrivacyFlagDocument* privacyDoc = (PrivacyFlagDocument*)GetDocManager()->FindDocument("ObjectPrivacy", ewDOCVIEW_SERVICE );
    if (privacyDoc == NULL)
      privacyDoc = (PrivacyFlagDocument*)GetDocManager()->CreateService( "ObjectPrivacy", wxDOC_SILENT, evOS_PRIVACYFLAGS );
  }
  else if ( eventId == SERVICE_SET_DEFAULT_OBJ_ID)
  {
      LTXSetDefaultObjectsDialog *dialog = new LTXSetDefaultObjectsDialog( this, wxID_ANY, wxT("Set Default Objects"));
      SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
      dialog->ShowModal();  // show dialog and capture results
      dialog->Destroy();
    }
    else if (eventId == GLOBAL_PATH_MENU_ID) // 135693
  {
    GlobalPathDocument* globDoc = (GlobalPathDocument*)GetDocManager()->FindDocument("GlobalPaths", ewDOCVIEW_SERVICE );
    if (globDoc == NULL)
      globDoc = (GlobalPathDocument*)GetDocManager()->CreateService( "GlobalPaths", wxDOC_SILENT, evOS_SERVGLOBALPATH );
  }
  else if(eventId == ENABLE_TIPS_MENU_ID)
  {
    // update the frame's value first.
    wxMenuBar *mymb = GetMenuBar();
    if (mymb)
    {
      SetShowToolTips(mymb->IsChecked(ENABLE_TIPS_MENU_ID));
    }

    SetToolTipEnable(this, GetShowToolTips(), m_settings.GetLong(wxT("/Appearance/ToolTips/Delay")));
    m_docManager->UpdateAllViews((wxObject*)exVIEW_REASON_CONFIG_ANY);
  }
  else if (eventId == ENABLE_TAGNAME_MENU_ID) {
      wxMenuBar *mymb = GetMenuBar();
      if (mymb) {
          SetShowTagName(mymb->IsChecked(ENABLE_TAGNAME_MENU_ID));
      }
  }
  else if (eventId == TOOLS_LEDBAR )
    {
      //  if (m_ledbar == NULL)
      //	{
      //	  m_ledbar = create_ledbar (this, 0 );
      //	  m_mgr.AddPane( m_ledbar, wxAuiPaneInfo().Name(wxT("Led bar")).Caption(wxT("Led bar")).
      //			 PaneBorder(true).MaximizeButton(true).MinimizeButton(true) );
      //	}
      //  m_mgr.GetPane(wxT("Led bar")).Show().Top().Layer(1).Position(1).BestSize( wxSize(330, 120) );
      //  m_mgr.Update(); // and make sure its all done.
    }
  else if (eventId == FIND_MENU_ID ||
		   eventId == REPLACE_MENU_ID )
    {
      TTFindReplaceDialog *pDlg = m_dlgFindReplace;
      //pDlg->EnableReplacePart(eventId == REPLACE_MENU_ID );//closed on 20.06.2012//AA.
      pDlg->EnableReplacePart(true);

      if (pDlg)
      {
        pDlg->SetInfoString("");

      ewView * cview = GetDocManager()->GetCurrentView();
      if ( cview )
      {
        ewDocument*cdoc = cview->GetDocument();
        if (cdoc)
        {
          IdeStcDocument *stcd = dynamic_cast<IdeStcDocument*>(cdoc);
          if (stcd)
          {
            IdeStcView *viewx = (IdeStcView *)cview;
            if ( viewx->GetEditor() ) // get a view
            {
              pDlg->ChangeFindStyle(0);
              static bool s_bProgSetWrap=false;

              StcWindow *l_stc = viewx->GetEditor(); // get the stc
              if (l_stc)
              {
                wxString selectedText(l_stc->GetSelectedText());
                if (!selectedText.IsEmpty())
                {
                  if ( selectedText.Find('\n') == wxNOT_FOUND )
                  {
                    pDlg->InitFindField(selectedText);
                    m_findReplaceData->SetFindString(selectedText);

                    int flags = m_findReplaceData->GetFlags();
                    if(s_bProgSetWrap){
                        flags = flags & (~TT_FR_WRAP);
                        s_bProgSetWrap = false;
                        pDlg->SetWrap(s_bProgSetWrap);
                    }
                    m_findReplaceData->SetFlags( flags & (~TT_FR_SELECTEDLINES) );
                    pDlg->SetScope(TTFindReplaceDialog::current_file);
                    viewx->SetStartFindInSelection(false);

                    pDlg->EnableReplaceButt(true);
                  }
                  else
                  {
                    int flags = m_findReplaceData->GetFlags();

                    char msg[256];
                    sprintf(msg, "flags==%d, flags & TT_FR_WRAP==%d",flags, (flags & TT_FR_WRAP) );
                    if((flags & TT_FR_WRAP) == 0) {
                        flags |= TT_FR_WRAP;
                        s_bProgSetWrap = true;
                        pDlg->SetWrap(s_bProgSetWrap);
                    }

                    m_findReplaceData->SetFlags(flags | TT_FR_SELECTEDLINES);
                    pDlg->SetScope(TTFindReplaceDialog::selected_lines);
                    viewx->SetStartFindInSelection(true);
                    //1.set scope to "Selected lines"
                    //2.set
                    pDlg->EnableReplaceButt(false);
                  }
                }
                else//there is no selection
                {
                  int flags = m_findReplaceData->GetFlags();

                  if(s_bProgSetWrap){
                      flags = flags & (~TT_FR_WRAP);
                      s_bProgSetWrap = false;
                      pDlg->SetWrap(s_bProgSetWrap);
                  }

                  m_findReplaceData->SetFlags( flags & (~TT_FR_SELECTEDLINES) );
                  pDlg->SetScope(TTFindReplaceDialog::current_file);
                  pDlg->EnableReplaceButt(false);
                  viewx->SetStartFindInSelection(false);
                }


              }
            }

          }else
          {
            wxString strSelection;
            BinDocument* bind = dynamic_cast<BinDocument*>(cdoc);
            FuncCallDocument* fcd = dynamic_cast<FuncCallDocument*>(cdoc);
            LimitTableDocument* ltd = dynamic_cast<LimitTableDocument*>(cdoc);
            TestDocument* testd = dynamic_cast<TestDocument*>(cdoc);
            WaferDescriptorDocument* wfdesd = dynamic_cast<WaferDescriptorDocument*>(cdoc);
            DeviceSetupDocument* dSetupd = dynamic_cast<DeviceSetupDocument*>(cdoc);

            IdeBrowserDocument *brdoc = dynamic_cast<IdeBrowserDocument*>(cdoc);
            IdeCtagsDocument *ctgdoc = dynamic_cast<IdeCtagsDocument*>(cdoc);

            IdeBreakpointDocument* brkpdoc = dynamic_cast<IdeBreakpointDocument*>(cdoc);
            IdeDebugDocument* debddoc = dynamic_cast<IdeDebugDocument*>(cdoc);

            if(bind){
              strSelection = ((BinView *)cview)->GetSelection();
            }else
            if(fcd){
              strSelection = ((FuncCallView *)cview)->GetSelection();
            }else
            if(ltd){
              strSelection = ((LimitTableView *)cview)->GetSelection();
            }else
            if (testd){
              strSelection = ((TestEditorView *)cview)->GetSelection();
            }else
            if(wfdesd){
              strSelection = ((WaferDescriptorView *)cview)->GetSelection();
            }else
            if(brdoc){
              strSelection = ((BrowserView *)cview)->GetSelectedStr();
            }else
            if(ctgdoc){
              strSelection = ((IdeCtagsView *)cview)->GetSelectedStr();
            }else if (dSetupd) {
              strSelection = ((DeviceSetupView *)cview)->GetSelection();
            }

            if(bind || fcd || ltd || testd || wfdesd||
               brdoc || ctgdoc ||
               brkpdoc || debddoc || dSetupd)
            {
              pDlg->InitFindField(strSelection);
              pDlg->ChangeFindStyle(TT_FR_NOSELECTEDLINES);

            }else
            {
              IdeCompileDocument* cmpdoc = dynamic_cast<IdeCompileDocument*>(cdoc);
              if( cmpdoc )
              {
                pDlg->ChangeFindStyle(0);
                IdeCompileView *viewx = (IdeCompileView *)cview;

                int flags = m_findReplaceData->GetFlags();
                if( viewx->IsSelectedMultiple() ){
                  m_findReplaceData->SetFlags(flags | TT_FR_SELECTEDLINES );
                  pDlg->SetScope(TTFindReplaceDialog::selected_lines);
                  viewx->SetStartFindInSelection(true);
                }else{
                  m_findReplaceData->SetFlags( flags & (~TT_FR_SELECTEDLINES) );
                  pDlg->SetScope(TTFindReplaceDialog::current_file);
                  viewx->SetStartFindInSelection(false);
                }

              }else
                pDlg->ChangeFindStyle(0);
            }

          }
        }




        pDlg->Show(true);
        pDlg->Raise();
        pDlg->SetFocus();
        pDlg->SetFocusOnFind();
        }
      }
    }
  else if(eventId == FINDAGAIN_MENU_ID)
  {
    if(m_dlgFindReplace){
      m_dlgFindReplace->SetInfoString("");
      m_dlgFindReplace->EnableReplacePart(false);
      //m_dlgFindReplace->Show(true);
      //m_dlgFindReplace->SetFocusOnFind();
      m_dlgFindReplace->FindNext();
      }//AA.
  }
  else if(eventId == FINDAGAINBACK_MENU_ID)
  {
    if(m_dlgFindReplace){
      m_dlgFindReplace->SetInfoString("");
      m_dlgFindReplace->EnableReplacePart(false);
      m_dlgFindReplace->FindPrev();
      }//AA.
  }
  else if (eventId == ON_TOOL_MENU_ID )
    {
      if ( DisplayP )
	{
	  stgcore::Browser::OpenHelp("Programming_Tools", "section_TestTool");
 	}
    }
  else if (eventId == ON_ENVISION_MENU_ID )
    {
      if ( DisplayP )
	{
	  stgcore::Browser::OpenHelp();
 	}
    }
  else if(eventId == ON_SYNTAX_MENU_ID)
  {
    wxString targetName; // get the location of the help distribution, tag file
    wxGetEnv(wxT("TARGET_NAME"), &targetName);
    wxString help_file_name = "/opt/ltx/releases/" + targetName + "/common/unison_doc/UnisonAPI/html/index.html"; // eeek hard code!
    IdeDocumentDisplay docDisplay;
    docDisplay.SetUseExistingWindow(true);
    docDisplay.ShowDocument (help_file_name, IdeDocumentDisplay::IdeDisplayTypeHTML);

  }
  else if (eventId == TOOLS_TAGME )
    {
      tags_for_project();
      tags_for_file();
    }
  else if (eventId == FINDINFILES_MENU_ID )
    {
      make_find_in_files_dialog(this);
    }
  else if(eventId == IDE_BROWSER_EXPAND_ALL ||  eventId == IDE_BROWSER_COLLAPSE_ALL)
  {
    ewView * view = GetStickyView();
    if(view && view->IsKindOf(CLASSINFO(BrowserView)))
    {
      BrowserView * bview = (BrowserView*)view;
      bview->ProcessEvent(event);
      SetActivePage(BROWSER_WORKSPACE, bview->GetWindow());
    }
    if(view && view->IsKindOf(CLASSINFO(IdeCtagsView)))
     {
       IdeCtagsView * cview = (IdeCtagsView*)view;
       cview->ProcessEvent(event);
       SetActivePage(BROWSER_WORKSPACE, cview->GetWindow());
     }

  }
    else if( eventId == WINDOW_SHOW_BROWSERS )
    {
      // the overrides the max/restore operations
      m_browser_state = GetMenuBar()->IsChecked ( WINDOW_SHOW_BROWSERS );
      m_mgr.GetPane(wxT("Browsers")).Show(m_browser_state);
      m_mgr.Update(); // and make sure its all done

      // re-cache the state
      m_browser_state =  m_mgr.GetPane(wxT("Browsers")).IsShown();
   }
    else if( eventId == WINDOW_SHOW_IMMEDIATE )
    {
        if(!m_mgr.GetPane(wxT("Immediate")).IsShown())
        {
            CreateImmediateNotebook();
        }
        else
        {
            HideImmediateNotebook();
        }
    }
    else if(eventId == WINDOW_RESTORE_WINDOWS)
    {
      m_mgr.RestoreMaximizedPane();// restores all
      m_mgr.GetPane(wxT("Browsers")).Show(true);

      m_mgr.Update(); // and make sure its all done

      // re-cache the state
      m_browser_state =  m_mgr.GetPane(wxT("Browsers")).IsShown();
      GetMenuBar()->Check ( WINDOW_SHOW_BROWSERS, true );
   }
    // else if ( eventId == WINDOW_SHOW_LEBBAR )
    // {
    //    m_mgr.GetPane(wxT("Led bar")).Show().Top().Layer(1).Position(1).BestSize( wxSize(330, 120) );
    //    m_mgr.Update(); // and make sure its all done.
    // }
  else if (eventId == NEXT_TAB )
    {
      aui_traverse_nbtabs( 1 );
    }
  else if (eventId == PREV_TAB )
    {
      aui_traverse_nbtabs( 0 );
    }
  else if ( eventId == TOOLS_CONSOLECLEAR )
    {
      FocusTextCtrl*mylog= NULL;
      mylog = (FocusTextCtrl*)FindWindowById (IDE_LOG);
      if (mylog )
	mylog->Clear();
    }
  else if (eventId == TOOLS_STATUSINC )
    {
      wxGauge *ga = (wxGauge *)wxWindow::FindWindowById(IDE_IDESTATUSGAUGE);
      if (ga)
	{
	  ga->SetValue(33);
	}
    }
  else if (eventId == TOOLS_STATUSCLEAR )
    {
      wxGauge *ga = (wxGauge *)wxWindow::FindWindowById(IDE_IDESTATUSGAUGE);
      if (ga)
	{
	  ga->SetValue(0);
	}
    }
  else if (eventId >= TOOLS_SCRIPT1 && eventId <= TOOLS_SCRIPT8 )
    {
    }
  else if (eventId == IDE_POPUP_TEXT_1 ) // copy text
  {
    wxMenu *mymenu= (wxMenu*)event.GetEventObject();
    if(mymenu)
    {
      wxTextCtrl *mylog =  (wxTextCtrl *)mymenu->GetClientData();
      if(mylog)
      {
        long from, to;
        mylog->GetSelection(&from, &to);
        if( from == to )
        {
          mylog->SelectAll();
        }

        if(mylog->CanCopy() )
          mylog->Copy();
      }
    }
  }
  else if (eventId == IDE_POPUP_TEXT_2 ) // cut text
  {
    wxMenu *mymenu= (wxMenu*)event.GetEventObject();
    if(mymenu)
    {
      wxTextCtrl *mylog =  (wxTextCtrl *)mymenu->GetClientData();
      if(mylog)
      {
        long from, to;
        mylog->GetSelection(&from, &to);
        if( from == to )
        {
          mylog->SelectAll();
        }

        if(mylog->CanCut() )
          mylog->Cut();
      }
    }
  }
  else if (eventId == IDE_POPUP_TEXT_3 ) // clear text
    {
      wxMenu *mymenu= (wxMenu*)event.GetEventObject();
      if (mymenu)
	{
	  wxTextCtrl *mylog =  (wxTextCtrl *)mymenu->GetClientData();
	  if (mylog  )
	    mylog->Clear();
	}
    }
  else if (eventId == IDE_POPUP_TEXT_4 ) // save text
    {
      wxMenu *mymenu= (wxMenu*)event.GetEventObject();
      if (mymenu)
	{
	  wxTextCtrl *mylog =  (wxTextCtrl *)mymenu->GetClientData();
	  if (mylog && !mylog->IsEmpty() )
	    {
	      wxString descrBuf = wxT("*.txt");
        wxString filter = wxT("Text (") + descrBuf + wxT(")|") + descrBuf;

        // 2009-09-16 MEM changed from wxFileSelector so that we don't have the gtk problem
        wxString pathTmp = wxEmptyString;
        wxGenericFileDialog dfile(this, wxT("Export"),GetLastDirectory(),
                                  wxT("exported"), filter, wxFD_SAVE|wxFD_OVERWRITE_PROMPT,
                                  wxDefaultPosition);
        SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
        if(dfile.ShowModal() == wxID_OK)
        {
          pathTmp = dfile.GetPath();
        }

	      if ( !pathTmp.IsEmpty())
		mylog->SaveFile(pathTmp);
	    }
	}
    }

  else if(eventId == TEST_START_ID)
  {
      if(CanExecGhost())
	  {
		  StartTestProgram();
	  }
  }
  else if(eventId == TEST_RESET_ID )
	{
          if (m_docManager)
          {
            IdeDebugDocument *debugme = (IdeDebugDocument *)m_docManager->FindDocument( "DebugService", ewDOCVIEW_SERVICE );
            if (debugme)
            {
                int now = debugme->PollState();
                if ( now == EVM_TargetSegVError && m_bDebuggerOn )
                {
                    stgcore::CommUtils::CrashHandler::getInstance()->addAction("Debugger - stop debugger");
                    DisengageDebugger ();
                    IdeStatusBar* sob = (IdeStatusBar*) wxWindow::FindWindowById(IDE_IDESTATUSBAR);
                    if (sob)
                    {
                        sob->SetDebuggerState(DBGGR_STATE_OFF);
                        // we unlock the state here so we can start showing test prog states
                        sob->SetLockState(false);
                    }
                }
            }
          }
          ResetSystem();
	}
  else if (eventId >= DEBUG_START_ID && eventId < EX_TOOLS_BAR-1 )  // hookup to utc ...
    {
      // SPR 127885 MEM
      IdeStatusBar* sob = (IdeStatusBar*) wxWindow::FindWindowById(IDE_IDESTATUSBAR);
      IdeDebugDocument *debugme = (IdeDebugDocument *)m_docManager->FindDocument( "DebugService", ewDOCVIEW_SERVICE );

      {
      SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
      if( tryShmLock ) // is the semaphore avaliable?
      {
        m_bDebuggerOn = (EV_CURTP->debugger_pid > 0 ? true : false);
      }
      }

      if (eventId == DEBUG_QUIT_ID) // stop debugging - do not pass go, etc.
        /// TODO: MEM: (2 places) the killing of an IdeDebugDocument needs to be reworked. I don't know the reason
        /// why the document's view is deleting the document and I don't know why it doesn't crash

	{
        stgcore::CommUtils::CrashHandler::getInstance()->addAction("Debugger - stop debugger");
		DisengageDebugger ();
		// SPR 127885 MEM
		if (sob)
		{
			sob->SetDebuggerState(DBGGR_STATE_OFF);
			// we unlock the state here so we can start showing test prog states
			sob->SetLockState(false);
		}
	}
      else if (eventId == DEBUG_START_ID ) // auto-connect debugger to utlrt
	{
          Disable();
          stgcore::CommUtils::CrashHandler::getInstance()->addAction("Debugger - start debugger");

	  int yourgdb = 0;

    if(!canAccessSharedMemory)
      return;
    if( yourgdb > 0 )
    {
      if( kill ( yourgdb, 0 ) != -1 )  // is it REALLY alive???
      {
        stgcore::CommUtils::CrashHandler::getInstance()->addAction("Debugger - previous found running");
        int answer = wxMessageBox(
                                 _T("There is a debugger running\nDo you want to kill it?"),
                                 _T("Debugger Alert"), wxYES_NO | wxFRAME_FLOAT_ON_PARENT, this );
        if(answer == wxYES)
        {
          kill ( yourgdb, 9 );  // do a bloody kill
          stgcore::CommUtils::CrashHandler::getInstance()->addAction("Debugger - previous instance killed");
        }
      }
    }

    if( debugme == NULL ) // start debuggin
    {
      // MEM 2009-04-30 adding the updating of the menus and toolbars, because this engaging
      // the debugger can be a long process.
      // check to see if the debugger executable exists - if not, generate an error
      // message and do not allow the debugging to continue. 132230
      // This is done here so the debugger doc and views are not created.
      // Internal Unison developers whoa are not operating in a customer environment
      // will need to set this path initially to the factory totalview path.
      wxString debugger;
      bool no_debugger = true;
      const char *cdEnv = getenv("CUSTOMER_DIR");
      wxString got_customer_dir, real_customer_dir;  // possible resolved $CUSTOMER_DIR 150588
      wxString savedbg1, savedbg2; // names of the debuggers we will look for
      IdeSettings *settings = GetSettings();
      if (settings)
      {
	// 150588 $CUSTOMER_DIR check ... and if its not found explain why.
  	if ( cdEnv != NULL || strlen(cdEnv) > 0 )  // check to see if the env() exists?
	  {
	    got_customer_dir = cdEnv; // process what cam in thru the environment variable
	  }

	if ( !got_customer_dir.IsEmpty() ) // it has some content
	  {
	    struct stat xbuf;
	    if  ( stat ( got_customer_dir.c_str(), &xbuf) == 0 )  // get file status, call succeeded
	      {
		if (S_ISDIR(xbuf.st_mode) || S_ISLNK(xbuf.st_mode) )  // is $CUSTOMER_DIR location a directory or link?
		  {
		    real_customer_dir = got_customer_dir; // the requested $CUSTOMER_DIR is viable.
		  }
	      }
	  }

	const char* dev_debugger = getenv("UTLRT_DEBUGGER") ;  // check developer option "UTLRT_DEBUGGER"
	if (dev_debugger ) // fyi - it is possible that $CUSTOMER_DIR may be encoded in this string (see above).
	  {
	    savedbg1 = dev_debugger;
	    savedbg1 = wxString(savedbg1).Trim(true).Trim(false);// Remove white spaces at start and end
	    if( savedbg1.StartsWith("$CUSTOMER_DIR")) // for some reason they route it inside the release
	      savedbg1.Replace("$CUSTOMER_DIR", real_customer_dir, false /*remove first occurrence*/); // subsitute path
	    struct stat ybuf;
	    if  ( stat ( savedbg1.c_str(), &ybuf) == 0 )  // get file status, call succeeded
	      {
		if (S_ISREG(ybuf.st_mode) || S_ISLNK(ybuf.st_mode) )  // is it a file or link?
		  {
		    debugger = savedbg1; // the requested executable path is viable.
		    no_debugger = false; // weve found a debugger
		  }
	      }
	  }

	wxString dbgChoice = settings->GetChoiceString("/App/Program/DebuggerChoice[ARRAY]");  // check the configuration for the selected debugger
    stgcore::CommUtils::CrashHandler::getInstance()->addAction("TotalView");
	savedbg2 ="$CUSTOMER_DIR/vendor/totalview/bin/totalviewcli";
    stgcore::CommUtils::CrashHandler::getInstance()->setDebuggerType("TotalView");

	if( savedbg2.StartsWith("$CUSTOMER_DIR")) // expect that this will be there
	  savedbg2.Replace("$CUSTOMER_DIR", real_customer_dir, false /*remove first occurrence*/); // subsitute path
	struct stat zbuf;
	if  ( stat ( savedbg2.c_str(), &zbuf) == 0 )  // get file status, call succeeded
	  {
	    if (S_ISREG(zbuf.st_mode) || S_ISLNK(zbuf.st_mode) )  // is it a file or link?
	      {
		debugger = savedbg2; // the requested executable path is viable.
		no_debugger = false; // weve found a debugger
	      }
	  }
      }

      if (no_debugger == true) // there is an installation problem that the user will have to resolve
	{
	  wxString bad_cd;
	  if ( real_customer_dir.IsEmpty() )  // this is bad... $CUSTOMER_DIR is bad.
	    {
	      bad_cd = wxString::Format( "\nThe base directory `%s` is not usable.\n", got_customer_dir.c_str() );
	    }

	  debugger = savedbg1;  // who did we fail to find?
	  if ( !savedbg2.IsEmpty() ) debugger = savedbg2;  // and at what path?

	  wxString message = wxString::Format( "The debugger program %s is not installed.\nCan not debug source code.%s",
					      debugger.c_str(), bad_cd.c_str() ); // create message to user

	  tr_error_handler( EVERROR, TEST_TOOL, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, message.c_str()  );
	  wxLogError( message );  // and broadcast to TestTool and system.
	  return;
	}
    }

	debugme = (IdeDebugDocument *) m_docManager->CreateService( "DebugService", wxDOC_SILENT, -1 );
    if(debugme)
    {
      // MEM 2009-04-30 adding the updating of the menus and toolbars, because this engaging
      // the debugger can be a long process.
      m_docManager->UpdateMenu();
      m_docManager->UpdateToolbars();

      // engage luetenient....
      m_bDebuggerOn = debugme->EngageDebugger();

      if(event.GetString().IsSameAs("RunImmediateMode"))
      {
          wxAuiNotebook *farmImm = (wxAuiNotebook *)wxWindow::FindWindowById(IDE_IMMEDIATEFARM);
          if(farmImm)
          {
              // farmImm is not NULL
              wxWindow *page = farmImm->GetPage(farmImm->GetSelection());
              if(page)
              {
                  IdeOutlinePanel* panel = (IdeOutlinePanel*)page;
                  // This will queue execution message!
                  panel->ExecuteImmediateMode();
              }
          }
      }

    }
  }
    else if (eventId == DEBUG_STARTPROGRAM_ID ) // start program by name
  {
    // check for existing debugger
    if( !canAccessSharedMemory ) //checked 08092008 MEM
    {
      return;
    }
    int yourgdb = 0;
    if( yourgdb > 0 )
    {
      int answer = wxMessageBox(
                               _T("There is a debugger running\nDo you want to kill it?"),
                               _T("Debugger Alert"), wxYES_NO | wxFRAME_FLOAT_ON_PARENT, this );
      if(answer == wxYES)
      {
	    kill ( yourgdb, 9 );
	  }
	}

 	// Pop up a dialog box with title set to caption, message, and a default_value.
	// The user may type in text and press OK to return this text, or press Cancel
	// to return the empty string.
	// If centre is true, the message text (which may include new line characters)
	// is centred; if false, the message is left-justified.

	wxString debugname = ::wxGetTextFromUser( "Enter Program Name to debug",
						    "Debug Program",
						    "", // const wxString& default_value = "",
						    this //wxWindow *parent = NULL,
						    // int x = wxDefaultCoord,
						    // int y = wxDefaultCoord,
						    // bool centre = true
						    );
    if( !debugname.IsEmpty() )
	{
	  IdeDebugClient *client = new IdeDebugClient;
	  client->SetName ( debugname );
	  debugme = (IdeDebugDocument *) m_docManager->CreateService( "DebugService", wxDOC_SILENT, 0 );
      if(debugme)
      {
	    debugme->SetClient( *client );
	  }
    if (client)
    {
	      delete client;
        client = nullptr;
    }
	}
  }
    else if (eventId == DEBUG_STARTOTHER_ID )
  {
    if( !canAccessSharedMemory )
    {
      return;
    }
    int yourgdb = 0;
    if( yourgdb > 0 )
    {
      int answer = wxMessageBox(
                               _T("There is a debugger running\nDo you want to kill it?"),
                               _T("Debugger Alert"), wxYES_NO | wxFRAME_FLOAT_ON_PARENT, this );
      if(answer == wxYES)
      {
	    kill ( yourgdb, 9 );  // do a bloody kill
	  }
	}

	IdeDebugClient *client = new IdeDebugClient;
	int nn = make_debug_other_dialog(this, client);
 	client->Report();

    if( nn == getpid() ) // rut-row we are debugging ourself
	{
	  wxLogError( _T("Can not debug self.") );
	}
    else if( nn > 0 ) // start debuggin
	{
	  // client->SetPid (nn); --why do this, its already been encoded...
	  debugme = (IdeDebugDocument *) m_docManager->CreateService( "DebugService", wxDOC_SILENT, 0); // nn );
	  // setDebugger (debugme); // cache our debugger service in the frame for faster lookup?
      if(debugme)
      {
	    debugme->SetClient( *client );
	    debugme->DebugTarget ( nn ); // DebugProgram (); //
	  }
	}
  if (client)
  {
	    delete client;
      client = nullptr;
  }
  }
  else if(eventId == DEBUG_BRKPT_VIEW_ID  ) // bring up a breakpoint editor
	{                                              // if not already created.
 	} //1-6 gone away, moved back into debu session
  else if(eventId == DEBUG_RUN_ID )
	{
        if (!AtSureTestBreakpoint())
        {
            stgcore::CommUtils::CrashHandler::getInstance()->addAction("Debugger - continue to next break");
            if(debugme)
                debugme->DebugRun();
        }
        else
            EV_Command(EXEC_CONTINUE);
	}
  // removed DEBUG_STOP_ID 2010-01-08 SPR 127478
       else if (eventId == DEBUG_STEPOVER_ID )
	{
        if (!AtSureTestBreakpoint())
        {
            stgcore::CommUtils::CrashHandler::getInstance()->addAction("Debugger - step over");
            if (debugme)
                debugme->DebugStepOver();
        }
        else
            EV_Command(EXEC_CONTINUE_NEXT);
	}
       else if (eventId == DEBUG_STEPINTO_ID )
	{
      stgcore::CommUtils::CrashHandler::getInstance()->addAction("Debugger - step into");
	  if (debugme) debugme->DebugStepInto();
	}
       else if (eventId == DEBUG_STEPOUT_ID )
	{
      stgcore::CommUtils::CrashHandler::getInstance()->addAction("Debugger - step out");
	  if (debugme) debugme->DebugStepOut();
	}
       else if (eventId == DEBUG_PRINT_ID )
	{
	  if (debugme)
	    {
	      // 125621 -- add keyboard access to printing debugger variables.
	      // THere is a lot of internal STC stuff here, it should get moved
	      // into a IdeStcDocument method...
	      ewDocument* currentDoc = m_docManager->GetCurrentDocument();
	      if (currentDoc)
	      {
	          IdeStcDocument *stcd = dynamic_cast<IdeStcDocument*>(currentDoc);
	          if(stcd)
	          {
	              IdeStcView *viewx = (IdeStcView *)stcd->GetFirstView(); // iterate thru view(s)
	              if (viewx && viewx->GetEditor()) // get a view
	              {
	                  StcWindow *l_stc = viewx->GetEditor(); // get the stc

	                  // Check for a selection first  (162936)
	                  int selStart = l_stc->GetSelectionStart();
	                  int selEnd   = l_stc->GetSelectionEnd();
	                  if (selEnd - selStart > 0) // have a selection
	                  {
	                      wxString var = l_stc->GetTextRange(selStart, selEnd);
	                      if (stcd->isDebugging())
	                      {
	                          stcd->debug_tip_request (var, selStart);
	                          return;
	                      }
	                  }
	                  else
	                  {   // No selection
	                      int posnum = l_stc->GetCurrentPos(); // where are we now?
	                      int start = l_stc->WordStartPosition( posnum, true );
	                      int end =  l_stc->WordEndPosition( posnum, true );
	                      if (start != -1 && start <= posnum && (end-start > 0) )  // we found it
	                      {
	                          // Check if variable is a class/structure member (162708)
	                          start = l_stc->FindVariableHierarchy(start);

	                          wxString var = l_stc->GetTextRange(start, end );

	                          if (stcd->isDebugging() )
	                          {
	                              stcd->debug_tip_request ( var, posnum );
	                              return; // were done here...
	                          }
	                      }
	                  }
	              }
	          }
	      }
	      // else we fall thru to the interview methodology
	      wxString varname = ::wxGetTextFromUser( "Enter variable name",
						      "Debugger",
						      "", // const wxString& default_value = "",
						      this //wxWindow *parent = NULL,
						      // int x = wxDefaultCoord,
						      // int y = wxDefaultCoord,
						      // bool centre = true
						      );
	      if ( !varname.IsEmpty() )
		{
		  debugme->DebugCmdStrId (eventId,varname );
 		}
 	    }
	}
       else if (eventId == DEBUG_RUN_PC )
	{ // 126655  -- add keyboard access to setting the program counter
	  if (debugme)
	    {
	      ewView *cview = GetDocManager()->GetCurrentView();
 	      if ( cview )
		{
		  ewDocument*cdoc = cview->GetDocument();
		  if (cdoc)
		    {
		      IdeStcDocument *stcd = dynamic_cast<IdeStcDocument*>(cdoc);
		      if(stcd)
			{
			  IdeStcView *viewx = (IdeStcView *)cview;
			  if ( viewx->GetEditor() ) // get a view
			{
			  StcWindow *l_stc = viewx->GetEditor(); // get the stc
			  if (l_stc)
			    {
			      //SPR162794 Add Dialog after clicking Move Execution Pointer button
			      MoveExecPtrWarningDialog dlg(this);
			      if (!l_stc->GetValueSuppressChkBox())
			      {
			          if (dlg.ShowModal()== wxID_OK)
			          {
			      int linenum = l_stc->GetCurrentLine();
 			      if ( linenum > 0 )  // we found it
				{
				  // wxLogMessage( wxT("DebugMovePC to %s"), fname.c_str() );
				  debugme->SetUntilLocation (wxFileNameFromPath( stcd->GetFilename()), linenum+1);
				  debugme->DebugMovePC();
			                  l_stc->SetValueSuppressChkBox(dlg.IsChecked());
				  return; // were done here...
			              }
			          }
			      } 
			      else
			      {
			          int linenum = l_stc->GetCurrentLine();
			          if ( linenum > 0 )  // we found it
			          {
			              debugme->SetUntilLocation (wxFileNameFromPath( stcd->GetFilename()), linenum+1);
			              debugme->DebugMovePC();
			              return; // were done here...
			          }
				}
			    }
			}
		    }
		}
		  UnisonStatusText( "Select a line in the active editor" ); // failed, issue minimal help
		}
  	    }
	}
       else if (eventId == DEBUG_RUN_LINE )
	 { // 126655  -- add keyboard access to setting the run to line
	   if (debugme)
	     {
	       ewView *cview = GetDocManager()->GetCurrentView();
	       if ( cview )
		 {
		   ewDocument*cdoc = cview->GetDocument();
		   if (cdoc)
		     {
		       IdeStcDocument *stcd = dynamic_cast<IdeStcDocument*>(cdoc);
		       if(stcd)
			 {
			   IdeStcView *viewx = (IdeStcView *)cview;
			   if ( viewx->GetEditor() ) // get a view
			 {
			   StcWindow *l_stc = viewx->GetEditor(); // get the stc
			   if (l_stc)
			     {
			      int linenum = l_stc->GetCurrentLine();
			       if ( linenum > 0 )  // we found it
				 {
				   // wxLogMessage( wxT("DebugUntil to %s"), fname.c_str() );
			       std::ostringstream runToLine;
			       runToLine <<  "Debugger -  Run to Line: " << (linenum+1);
			       std::string actionString(runToLine.str());
                   stgcore::CommUtils::CrashHandler::getInstance()->addAction(actionString);

				   debugme->SetUntilLocation (wxFileNameFromPath( stcd->GetFilename()), linenum+1);
				   debugme->DebugUntil();
				   return; // were done here...
				 }
			     }
			 }
		     }
		 }
		   UnisonStatusText( "Select a line in the active editor" ); // failed, issue minimal help
		 }
	     }
	 }
    else if (eventId == DEBUG_ACTIVELINE_ID ) // 134657
    {
        if (!AtSureTestBreakpoint())
        {
            if (debugme)
            {
                stgcore::CommUtils::CrashHandler::getInstance()->addAction("Debugger -  go to active line");
                debugme->DebugActiveLine();
            }
        }
        else
        {
            SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
            if(UnisonCanAccessSharedMemory() && tryShmLock)
            {
                auto breakPointHelper = std::unique_ptr<ActiveBreakPointHelper>(new ActiveBreakPointHelper());
                if (breakPointHelper->isStopped)
                {
                    BaseSymbol* utest = TR_FindSymbol(breakPointHelper->testGroupName.c_str());
                    ExamineObject(utest, nullptr);
                }
            }
        }
    }
    else if (eventId == DEBUG_SURETEST_LOG_ID)
    {
        ToggleDebugLog();
    }
    else if (eventId == DEBUG_IMMEDIATE_ID)
    {
        if(!m_mgr.GetPane(wxT("Immediate")).IsShown())
        {
            stgcore::CommUtils::CrashHandler::getInstance()->addAction("Immediate Mode - open tab");
            CreateImmediateNotebook();
        }
        else
        {
            stgcore::CommUtils::CrashHandler::getInstance()->addAction("Immediate Mode - hide tab");
            HideImmediateNotebook();
        }
    }
    else // fall thru
    {
        if (debugme)
            debugme->DebugCmdId( eventId );
    }
	// Update Immediate Mode button tooltip
	{
		ex_toolbar_manager * toolbarManager = GetDocManager()->GetToolbarManager();
		if(toolbarManager)
		{
			toolbarManager->change_id_help(DEBUG_IMMEDIATE_ID,
				m_bDebuggerOn ? "Start Immediate Mode" : "Start the debugger to enable Immediate Mode" );
		}
		ex_menubar_manager *menuManager = GetDocManager()->GetMenuManager();
		if(menuManager)
		{
			menuManager->change_id_help(WINDOW_SHOW_IMMEDIATE,
				m_bDebuggerOn ? "Shows the Immediate Mode window" : "Start the debugger to enable Immediate Mode" );

			menuManager->change_id_help(DEBUG_IMMEDIATE_ID,
				m_bDebuggerOn ? "Start Immediate Mode" : "Start the debugger to enable Immediate Mode" );
		}
	}
  }
  else if (eventId == BUILD_CANCEL_ID) {  //added in 08.07.2013, by LM, SPR126758  Click Cancel button
	  IdeCompileDocument *compileme = (IdeCompileDocument *)m_docManager->FindDocument("Compile", ewDOCVIEW_SERVICE );
      if(compileme == NULL)	// create and initialize the service
      {
        compileme = (IdeCompileDocument *) m_docManager->CreateService( "Compile", wxDOC_SILENT, 0 );
        compileme->SetFrame( this );
      }

      // doing all
      if(compileme)
      {
          stgcore::CommUtils::CrashHandler::getInstance()->addAction("Compile Cancelled");
		  compileme->CancelBuild();
      }
  }
  else if ( eventId == SCREENSHOT_MENU_ID )
    {
      IdeApplication *app = (IdeApplication *)wxTheApp;
      wxImage qualitydoc = app->TakeScreenshot( this, 11, 81 );
      if ( qualitydoc.IsOk() )
	{
	  wxSize framesize = GetSize();  // where is the frame?
	  framesize.IncBy ( 11, 81 );
	  wxString name = wxString::Format ( "ltxc-screen%s-%s.jpg",
					     wxDateTime::Now().FormatISODate().c_str(),
					     wxDateTime::Now().FormatISOTime().c_str() );

	  if ( qualitydoc.SaveFile(name, wxBITMAP_TYPE_JPEG ) )
	    {
	      // convert to pdf !
	      HPDF_Doc  pdf;
	      HPDF_Font font;
	      HPDF_Page page;
	      char fname[1024];
	      HPDF_Destination dst;

	      strcpy (fname, name.c_str() );
	      strcat (fname, ".pdf");  // make the new filename

	      pdf = HPDF_New (NULL, NULL);  // shhh were not going to give it an error handler ...
	      if (!pdf)
		{
          // 134144 03-15-2011 MEM moved to a status message
          wxString msg = wxString::Format(wxT("Screenshot %s was not saved"), fname);
          UnisonStatusText(msg, USTATUS_FOREVER);
          // wxLogMessage( wxT("Screenshot %s was not saved"), fname );
		  //printf ("error: cannot create PdfDoc object\n");
		  return;
		}
	      // if (setjmp(env)) {  HPDF_Free (pdf); return; } /* error-handler */
	      else
		{
		  HPDF_SetCompressionMode (pdf, HPDF_COMP_ALL);
		  font = HPDF_GetFont (pdf, "Helvetica", NULL); /* create default-font */
		  page = HPDF_AddPage (pdf); /* add a new page object. */
		  HPDF_Page_SetWidth (page, framesize.GetWidth());
		  HPDF_Page_SetHeight (page, framesize.GetHeight()+30);
		  dst = HPDF_Page_CreateDestination (page);
		  HPDF_Destination_SetXYZ (dst, 0, HPDF_Page_GetHeight (page), 1);
		  HPDF_SetOpenAction(pdf, dst);
		  HPDF_Page page = HPDF_GetCurrentPage (pdf);
		  HPDF_Image  image = HPDF_LoadJpegImageFromFile (pdf, name.c_str());
		  HPDF_Page_DrawImage (page, image, 0, 30, /* Draw image to the canvas. */
				       HPDF_Image_GetWidth (image),
				       HPDF_Image_GetHeight (image));
		  HPDF_Page_BeginText (page); /* Print the text.  */
		  HPDF_Page_SetFontAndSize (page, font, 10);
		  HPDF_Page_SetTextLeading (page, 12);
		  HPDF_Page_MoveTextPos (page, 0, 28 );
		  HPDF_Page_ShowTextNextLine (page, "LTXC TestTool Screen Shot");
		  HPDF_Page_ShowTextNextLine (page, name.c_str() );
		  HPDF_Page_EndText (page);
		  HPDF_SaveToFile (pdf, fname);  /* save the document to a file */
		  HPDF_Free (pdf); /* clean up */
		} // end of pdf code
	      wxBell();
	    }
	}  // bm is ok
      wxLogMessage( wxT("IdeFrame::OnAppCommand() event id %d unhandled"), eventId );
    }
}

void IdeFrame::ToggleDebugLog()
{
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
    if (tryShmLock && UnisonCanAccessSharedMemory())
    {
        bool invertedDebugLog = !GetDebugLogEnable();
        EV_CURTP->SetDebugLogEnable(invertedDebugLog);
    }
}

void IdeFrame::UpdateDebugLogIcon()
{
    wxString debugLogBitmap = (GetDebugLogEnable() ? traceSetOnXPM : traceSetOffXPM);
    auto toolbarManager = GetDocManager()->GetToolbarManager();
    if (toolbarManager)
        toolbarManager->change_id_bitmap(DEBUG_SURETEST_LOG_ID, debugLogBitmap);
    m_docManager->UpdateMenu();
    m_docManager->UpdateToolbars();
}

bool IdeFrame::GetDebugLogEnable()
{
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
    if (tryShmLock && UnisonCanAccessSharedMemory())
        return EV_CURTP->GetDebugLogEnable();
    return false;
}

/// initialize the last directory cache to the una file directory.
void IdeFrame::initLastDirectory()
{
  m_lastDirectory = wxEmptyString;
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(UnisonCanAccessSharedMemory() &&  tryShmLock ) // is the semaphore avaliable?)
  {
    wxString from = EV_CURTP->GetAioDefaultFullFilename();
    m_lastDirectory = ::wxPathOnly(from);
  }

}


/// Register a process with the application, and start
/// idle timer if necessary

bool IdeFrame::RegisterProcess(IdeProcess* process)
{
  if ( getFrameDebug() > 0 ) // 125695
    wxLogMessage(wxT("IdeFrame::RegisterProcess (0x%tX)") , (uintptr_t)process );
  if (!m_processes.Find(process))
    m_processes.Append(process);

  return true;
}

bool IdeFrame::IsRegistered(IdeProcess* process)
{
  return m_processes.Find(process);
}

/// UnregisterProcess
bool IdeFrame::UnregisterProcess(IdeProcess* process)
{
  if ( getFrameDebug() > 0 ) // 125695
    wxLogMessage(wxT("IdeFrame::UnregisterProcess(%tX)"), (uintptr_t)process );

  bool success = m_processes.DeleteObject(process);

  // bool wxList::DeleteObject(T *object)
  // Finds the given object and removes it from the list, returning true
  // if successful. The application must delete the actual object
  // separately. 1-13-09 VG
  if ( m_processes.Find (process) )
    if ( getFrameDebug() > 0 ) // 125695
      wxLogMessage(wxT("IdeFrame::UnregisterProcess(%tX) still in list -- is that bad..."), (uintptr_t)process );

  return success;
}

void IdeFrame::OnPulseTimer(wxTimerEvent& WXUNUSED(event))
{
  IdeStatusBar* sob = (IdeStatusBar*)wxWindow::FindWindowById(IDE_IDESTATUSBAR);
  if (sob)
    {
      sob->PulseStatusGauge();
    }
}

void IdeFrame::startPulseTimer()
{
  if ( !m_pulseTimer.IsRunning())
    m_pulseTimer.Start(PULSE_INTERVAL);     // ooh! magic!
}

void IdeFrame::stopPulseTimer()
{
  if ( m_pulseTimer.IsRunning())
    m_pulseTimer.Stop();
}

void IdeFrame::SetShowTagName(bool show)
{
    if( !UnisonCanAccessSharedMemory())
         return;
     // if shm is available
     SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
     if ( tryShmLock ) {
        const char *showStr = (show == true) ? "TRUE" : "FALSE";
//      wxLogMessage(wxT("--- IdeFrame::setShowTagName = %s"), showStr);

        m_showTagName = show;
        m_settings.SetBool (wxT("/TestEditor/TagName"), show);
    	EV_CURTP->SetShowTagName(show);
     }
}

/// Handle any pending input, in idle time
bool IdeFrame::HandleProcessInput()
{
  if (!HasProcesses())
    return false;

  bool hasInput = false;

  wxNode* node = m_processes.GetFirst();
  while (node && node->GetData() )
    {

    // 145949 MEM for Val 12-06-2012
    // Get this pointer once and then reuse it in the casts instead of getting multiple
    // times. Appearently, with each get, you can get a differnt node.

    IdeProcess *myprocess = (IdeProcess *)node->GetData();
      // fprintf ( stderr, "IdeFrame::HandleProcessInput() for process 0x%X\n", node->GetData() );
      CommandProcess* process1 = wxDynamicCast( myprocess, CommandProcess );
      if (process1)
	  {
	  if ( process1->HasInput())
	    hasInput = true;
	  }
      CompileProcess* process2 = wxDynamicCast(myprocess, CompileProcess );
      if (process2)
	  {
	  if ( process2->HasInput())
	    hasInput = true;
	  }
      PsProcess* process3 = wxDynamicCast( myprocess, PsProcess );
      if (process3)
	  {
	  if ( process3->HasInput())
	    hasInput = true;
	  }
      StringProcess* process4 = wxDynamicCast( myprocess, StringProcess );
      if (process4)
	  {
	    if ( process4->HasInput())
	      hasInput = true;
	  }
      DebuggerProcess* process5 = wxDynamicCast( myprocess, DebuggerProcess );
      if (process5)
	{
	  if ( process5->HasInput())
	    hasInput = true;
	}
      CscopeProcess* process6 = wxDynamicCast( myprocess, CscopeProcess );
      if (process6) // 12588
        {
	  if ( process6->HasInput())
	    hasInput = true;
        }

      CtagsProcess* process7 = wxDynamicCast( myprocess, CtagsProcess );
      if (process7) // 12588
        {
	  if ( process7->HasInput())
	    hasInput = true;
        }


      node = node->GetNext();
    }


  return hasInput;
}

void exit_tool_really(int sig)
{
    /*
     *                        IMPORTANT
     *
     * this call can be called at any point in the program's
     * life after the signal handlers have been attached. Do not rely
     * on pointers to always be initialized - CHECK EVERYTHING!
     * If you delete or close something - NULL IT!
     *
     *                      TRUST NO ONE
     */

   static int exit_tool_sema = 0; // 83895 3-10-04 MEM

   TR_DEBUG0( FLOW_TOOL,BIT_2,0," Enter exit_tool_really()");
   if (!exit_tool_sema && DisplayP) { // 08-26-2004 91722 MEM
       exit_tool_sema = 1; // make sure we know we've been here once already
       UnisonFrame * frame = UnisonGetFrame();
       if(frame)
       {
         frame->Close(true);
       }
   }
}



extern "C"
{

#define MAX_EVOBJECTS 32000

void tool_sig_handler (int sig,int code, sigcontext *scp, char *addr)
{
  static bool already_been_here = false;

   if ( !already_been_here)
   {
     already_been_here = true;

     sur_main_rtm.set_exit_stack(sig,code,scp,addr);

      //log crash to file (if this was a crash)
      switch (sig)
        {
        case -1 : // comes from our X error handler.
        case 0 :       // called directly
        case SIGHUP :
        case SIGINT :
        case SIGTERM :
        case SIGPIPE : // these are not crashes
          break;
        default :
	  {
	    std::string mystack;
	    evm_get_stack(sig,mystack); // stack collection 148647 VG
            ev_mtbfErrorLog(sig, "crash", "TestTool", mystack.c_str() );
	  }
          break;
        }

       if (sig == SIGSEGV || sig == SIGBUS)
           tr_cleanup();
       exit_tool_really(sig); // in enVisionInit.cxx 11-3-93 VG
   }
   else
   {
     ToolManager *toolman = ToolManager::GetInstance();
     if (toolman)
     {
         toolman->TerminateToolInstances();
     }
     exit( 0 );
   }
}
int tool_fatal_X11_errors ( Display * )
{
  //funnel to the signal error handler
  tool_sig_handler(-1);

  return 0; // to satisfy the prototype, but should never return!
            // if we do, then X will exit for us.
}
/*
 * FUNCTION:    tool_non_fatal_X11_errors
 * PURPOSE:     clean out or report non fatal X errors
 */
int  tool_non_fatal_X11_errors (Display *dP, XErrorEvent *x_error )
{
  char msg[256];
  memset(msg, 0, sizeof(msg));

  if( dP && x_error )
  {
    XGetErrorText ( dP, x_error->error_code, msg, sizeof(msg)-1 );
    if( x_error->error_code == BadWindow )
    {
      if( x_error->resourceid > 0 )
      {
        // clean up the bad windows as best as we can... otherwise we might
        // have system performance issues.
        SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
        if( !UnisonCanAccessSharedMemory()  || !tryShmLock ) // is the semaphore avaliable?
        {
          return(0);
        }

        int matched = False;

        matched = EV_CURTP->UnregisterAll ( x_error->resourceid ); // check testprog, both lists

        if( matched == FALSE )                 // it wasn't in the testprog
        {
          // we'll have to search the symboltable
          BaseSymbol *objects[MAX_EVOBJECTS];  // and check all the objects.
          int ii=0, num=0;
          //for ( ii = 0; ii<MAX_EVOBJECTS; ii++ ) objects[num] = NULL; // zip list 7-29-93 VG
          memset(objects, 0, MAX_EVOBJECTS*sizeof(BaseSymbol*));

          num = EV_GetObjectPtrList( objects, MAX_EVOBJECTS, EV_NOTHING, NULL, TRUE );
          for( ii = 0; ii<num; ii++ )
          {
            if( objects[ii] )
            {
              if( objects[ii]->AmIRegistered( x_error->resourceid ) )
              {
                objects[ii]->UnRegister( x_error->resourceid );
                matched = True;
              }
            }
          }
        }
      }

      return( 0 ); // we were may or may not have been successful in cleaning
                   // up the bad window
    }

    // we either didn't get a BadWindow or we weren't able to clean it up
    // all messages go to the tool's status bar.
    int msg_length = strlen(msg);
    const char *msg_format = " Display %X, Resource %X, Serial number %d, code %d:%d";

    if( msg_length > 0 )
    {
      wxString fullMessage = wxEmptyString;
      fullMessage.sprintf( msg_format,dP, x_error->resourceid, x_error->serial,
                           x_error->request_code, x_error->minor_code );
      fprintf(stderr, fullMessage.c_str());
    }
    else
    {
      fprintf( stderr, "Unknown non-fatal X error occurred." );
    }
  }
  return(0);
}
}// end extern C

/**
 * IdeFrame::ProcessClientRecord
 * Looks to see if the pointer we're going to process is on the
 * destroy list. We don't want to process any records that are
 * for objects that have been deleted (this is because we work
 * on the cache). This was added to handle the case where the
 * pattern system creates needed pattern objects and then finds
 * that something about them is invalid so it deletes it.
 *
 * @param crec
 *
 * @return bool
 *
 * 131473
 */
bool IdeFrame::ProcessClientRecord(ClientMessageRecord* crec)
{
  if(crec && crec->GetBaseOjbectPtr())
  {
    int batch = destroyMessages.size();
    for(int current = 0; current < batch && !destroyMessages.empty(); current++)
    {
      ClientMessageRecord* drec = destroyMessages[current];
      if(drec != NULL  && drec->GetBaseOjbectPtr() == crec->GetBaseOjbectPtr())
      {
        // pull out the delete from record
        if(crec->GetMessage2() == EV_OBJECT_DEL)
        {
          destroyMessages.erase(destroyMessages.begin() + current);
          if(GetClientMessageDebug() & EWDV_DEBUG_03)
          {
            wxString msg = wxString::Format(wxT("Record(%lu) found BasePtr in destroy list: %tu "),
                                            crec->GetTimeStamp(), (uintptr_t)(crec->GetBaseOjbectPtr()));
            msg += wxString::Format(wxT("current event is a delete message Record(%lu)"),
                                    drec->GetTimeStamp());
            wxLogMessage(msg);
          }
          return true;
        }

        if(GetClientMessageDebug() & EWDV_DEBUG_03)
         {
           wxString msg = wxString::Format(wxT("Record(%lu) found BasePtr in destroy list: %tu "),
                                           crec->GetTimeStamp(), (uintptr_t)crec->GetBaseOjbectPtr());
           wxLogMessage(msg);
        }
        return false;
      }
    }
  }

  if(GetClientMessageDebug() & EWDV_DEBUG_03)
  {
    if(crec && crec->GetMessage2() == EV_OBJECT_NEW)
    {
      wxString msg = wxString::Format(wxT("Record(%lu) BasePtr: %tu is being created"),
                                      crec->GetTimeStamp(), (uintptr_t)crec->GetBaseOjbectPtr());
      SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
      if(UnisonCanAccessSharedMemory() && tryShmLock)
      {
        BaseSymbol* objPtr = crec->GetBaseOjbectPtr();
        if(objPtr)
        {
          msg += wxString::Format(wxT(" %s"), objPtr->GetName()?objPtr->GetName(): wxT("Anonymous"));
        }
      }
      wxLogMessage(msg);
    }
  }
  return true;
}


void IdeFrame::OnTimer(wxTimerEvent& WXUNUSED(event))
{
    if (m_wakeUpTimer.GetInterval() == 1)
        m_wakeUpTimer.Start(getPollInterval());

    if (m_xid == 0)
    {
        clientMessages.clear();
        destroyMessages.clear();

#ifdef __WXGTK__
        GtkPizza* pizza = GTK_PIZZA(this->m_wxwindow);
        if (pizza)
        {
            GdkWindow* window = pizza->bin_window;
            if (window)
            {

                if (getFrameDebug() > 0) // 125695
                {
                    wxLogMessage(wxT("IdeFrame::OnTimer() m_xid = 0x%tX"), (uintptr_t)m_xid);
                    wxLogMessage(wxT("gdk_display = 0x%tX"), (uintptr_t)gdk_display);
                    wxLogMessage(wxT("IdeFrame = 0x%tX"), (uintptr_t)this);
                    wxLogMessage(wxT("IdeFrame->m_wxwindow = 0x%tX"), (uintptr_t)(this->m_wxwindow));
                    wxLogMessage(wxT("pizza = 0x%tX"), (uintptr_t)pizza);
                    wxLogMessage(wxT("window = 0x%tX"), (uintptr_t)window);
                    wxLogMessage(wxT("XID =(hex) 0x%tX"), (uintptr_t)(GDK_WINDOW_XWINDOW(window)));
                    wxLogMessage(wxT("XID =(dec) %tu"), (uintptr_t)(GDK_WINDOW_XWINDOW(window)));
                }

                //note:  XID is valid here...
                m_xid = GDK_WINDOW_XWINDOW(window);
                if (m_xid > 0)
                {
                    gtk_signal_connect(GTK_OBJECT(pizza), // hook up clien message event handler
                                       "client_event",
                                       GTK_SIGNAL_FUNC(dataEventCB),
                                       (gpointer)NULL);
                    DisplayP = (Display*)gdk_display;
                    WindowID = (Window)m_xid;

                    // install our own x error handler I'm not bothering to save the original and replace at the
                    // end as the original is crash code... I'll stick with my own crash code thank you
                    XSetErrorHandler(tool_non_fatal_X11_errors);

                    // install our own fatal x error handler I'm not bothering to save the original and replace at the
                    // end as the original is crash code... I'll stick with my own crash code thank you
                    XSetIOErrorHandler(tool_fatal_X11_errors);

                    // 129372 post process colors from xdefaults
                    m_settings.postProcessXColors(DisplayP);
                }
            }
        }
#endif
    }
    if (m_xid > 0 && m_init_launch)
    {
        // moved the unison/envision initialization to here so we at least show a window AND we don't
        // hang in the OnTimer... we'll have mutliple chances to fill in the blanks.
        SharedMemory::lock tryShmLock {SharedMemory::try_to_lock};
        if (UnisonCanAccessSharedMemory() && tryShmLock)
        {
            m_init_launch = false;

            // moved to here so that we have a valid window for the color map
            const char* real_disk_file = tr_find_file(getenv("BITMAP_PATH"), wxT("TestTool.xpm"));
            if (real_disk_file)
            {
                wxImage testImage(real_disk_file, wxBITMAP_TYPE_XPM);
                if (testImage.HasMask())
                {
                    wxColour bg = GetBackgroundColour();
                    for (int height = 0; height < testImage.GetHeight(); height++)
                    {
                        for (int width = 0; width < testImage.GetWidth(); width++)
                        {
                            if (testImage.IsTransparent(width, height))
                            {
                                testImage.SetRGB(width, height, bg.Red(), bg.Green(), bg.Blue());
                            }
                        }
                    }
                    testImage.SetMask(false);
                }

                wxBitmap testbitmap(testImage);
                wxIcon   testIcon;
                testIcon.CopyFromBitmap(testbitmap);
                SetIcon(testIcon);
            }

            init_comm(WindowID); // fire up the comm objects

            // you cannot register with the parent until the WindowID has been determined.
            // this cannot happen until the windows have been realized.
            if (parent_comm)
            {
                // if we have a parent_comm, then some one besides the optool spawned us
                parent_comm->register_child(WindowID);
                parent_comm->notify_parent(EV_CURSOR_CHANGE); // tell it we don't need the cursor now
            }

            // register this tool with the test program
            EV_CURTP->Register();

            SetSyncState(EV_CURTP->GetState());

            // tell the docmanager to have any of the already loaded documents to
            // register their envision objects
            ewDocManager* docman = GetDocManager();
            if (docman)
            {
                docman->RegisterObjects();
            }

            // 2013-12-09 MEM 130678 - setting the active browser first
            {
                UnisonFrame* uframe = UnisonGetFrame();

                wxString       focused     = m_settings.GetString("/Browser/Appearance/Focused1");
                wxAuiNotebook* browserfarm = (wxAuiNotebook*)wxWindow::FindWindowById(IDE_BROWSERFARM); //
                if (focused.IsEmpty())
                {
                    focused = "Files";
                }
                if (!focused.IsEmpty() && browserfarm)
                {
                    for (int idx = 0; idx < browserfarm->GetPageCount(); idx++)
                    {
                        wxWindow* panel = browserfarm->GetPage(idx);

                        if (panel && panel->IsKindOf(CLASSINFO(CtagsTreeCtrl)) && focused.compare("Project Tags") == 0)
                        {
                            SetActivePage(BROWSER_WORKSPACE, panel, true);
                            break;
                        }
                        else if (panel && panel->IsKindOf(CLASSINFO(BrowserTreeListCtrl)))
                        {
                            BrowserTreeListCtrl* btree = (BrowserTreeListCtrl*)panel;
                            ewView*              view  = btree->GetView();
                            if (view && view->IsKindOf(CLASSINFO(IdeObjectsView)) && focused.compare("Objects") == 0)
                            {
                                SetActivePage(BROWSER_WORKSPACE, panel, true);
                                break;
                            }
                            else if (view && view->IsKindOf(CLASSINFO(IdeFilesView)) && focused.compare("Files") == 0)
                            {
                                SetActivePage(BROWSER_WORKSPACE, panel, true);
                                break;
                            }
                        }
                    }
                }
            }

            // the following section of code was moved from the IDEFrame contructor because
            // I actually hooked up the registration of the flownode ---eek. We have to
            // have a valid window id or else core asserts MEM 2009-04-24
            if (parent_comm)
            {
                BaseSymbol* entree = (BaseSymbol*)parent_comm->get_object_ptr();
                if (entree && entree->GetType() == EV_FLOWNODE) // we were passed a flownode
                {
                    EVO_FlowNode*       flow_node      = (EVO_FlowNode*)entree; // this cast should always succeed.
                    EVO_SharedFlowNode* sharedFlowNode = flow_node->GetSharedFlowNode();
                    if (ewIsATestGroup(sharedFlowNode)) // has something assigned to execute object pointer
                    {
                        /// 2009-09-09 MEM the following will set the first view of the this test document as the active page
                        /// if successful, will set pageSet to true so that later on we know if we should set the
                        /// first view of the browser to the active page

                        // 04-02-2012 142001 MEM because the object IS the context now, we don't need to fill in the
                        // ewcontext. This makes it so that other places in the tool that were not sending in the
                        // context b/c they didn't have it, can now properly deal with previously opened tests.
                        if (ewIsAConcurrentTestGroup(sharedFlowNode))
                        {
                            docman->CreateObject(sharedFlowNode->GetDisplayName(), NULL, wxDOC_SILENT, ewOS_OBJCONCURTEST);
                        }
                        else if (ewIsATestGroup(sharedFlowNode))
                        {
                            docman->CreateObject(sharedFlowNode->GetDisplayName(), NULL, wxDOC_SILENT, ewOS_OBJTEST);
                        }
                    }
                    else
                    {
                        wxLogMessage(wxT("FlowNode sent to the TestTool did not contain a Test object, ignoring."));
                    }
                }
                else if (entree && entree->GetType() == EV_FUNCTION_CALL)
                {
                    docman->CreateObject(entree->GetName(), NULL, wxDOC_SILENT, evOS_OBJFUNCCALL);
                }
                else if (entree && entree->GetType() == EV_WAFER_DESCRIPTOR)
                {
                    docman->CreateObject(entree->GetName(), NULL, wxDOC_SILENT, evOS_OBJWAFERDESCRIPTOR);
                }
                else if (entree && entree->GetType() == EV_BIN)
                {
                    BinDocument* binDoc = (BinDocument*)m_docManager->FindDocument("Bin List", ewDOCVIEW_SERVICE);
                    if (binDoc == NULL) // create and initialize the service
                        binDoc = (BinDocument*)m_docManager->CreateService("Bin List", wxDOC_SILENT, 0);
                    if (binDoc)
                        binDoc->SelectBin(entree->GetName(), true);
                }
                else if (entree && entree->GetType() == EV_DEVICE_SETUP)
                {
                    docman->CreateObject (entree->GetName(), NULL, wxDOC_SILENT, evOS_OBJDEVICE_SETUP);
                }
                else
                {
                    wxLogMessage(wxT("Object sent to the TestTool can not be loaded, ignoring."));
                }

                parent_comm->notify_parent(EV_CURSOR_CHANGE);
            }
            IdeBrowserDocument* browserDoc = (IdeBrowserDocument*)m_docManager->FindDocument("BrowserService", ewDOCVIEW_SERVICE);
            UpdatePinMap(); // rebuild pin map
            OnServerStart(); // start the dataanalysis message server

            // See if there are any syntax mode statements
            if (AtBreakpoint() || AtIdle())
            {
                new DASyntaxModeGetRequest(this); // syntax mode request, the response handler will delete
                wxLogMessage(wxString("Sending syntax mode request"));
            }
            else
                wxLogMessage(wxString("Not at a breakpoint or idle, skipping syntax mode request"));

            //2-9 register for ControlNotify, for Reset message
            m_senderid = ev_create_new_wnid(getenv("DISPLAY"), WindowID, EV_X_TOOL); //2-8-10 VG
        }
        else
        {
            if (getFrameDebug() > 0) // 134144 03-15-2011 MEM
                UnisonStatusText(wxT("System is busy. Waiting to load objects"), USTATUS_FOREVER);
        }
    }

    // If a process has some input it needs, restart timer with 1 second
    // else if: the process is set to 1 millisecond, restart it back to original time intervals
    if (HandleProcessInput())
        m_wakeUpTimer.Start(1);

    // poll the debug service ...
    if (m_docManager)
    {
        IdeDebugDocument* debugme = (IdeDebugDocument*)m_docManager->FindDocument("DebugService", ewDOCVIEW_SERVICE);
        if (debugme) // thrash it anyway...
        {

            int now = debugme->PollState();
            if (getFrameDebug() > 128) // 125695 --FYI this is done every poll
                wxLogMessage(wxT("IdeFrame::OnTimer() docman debugdoc ptr = 0x%tX, state = %d"), (uintptr_t)debugme, now);

            // 146644 MEM 02-05-2013 Just a note to say that IF there is something wrong with Totalview's license, no error is received.
            // Totalview simply closes. See OnTerminate for how that is being handled.

            if (now == EVM_DebuggerQuit)
            {
                stgcore::CommUtils::CrashHandler::getInstance()->addAction("Debugger - disengage for quit");
                DisengageDebugger();
                wxMessageBox(_T("Can not debug the executive process.\nIt is either already being debugged\nor is was not compiled with debug."),
                             _T("Debugging Stopped"), wxOK | wxFRAME_FLOAT_ON_PARENT, this);
            }
            else if (now == EVM_DebuggerTargetError && m_bDebuggerOn)
            {
                stgcore::CommUtils::CrashHandler::getInstance()->addAction("Debugger - disengage for target error");
                DisengageDebugger();
                wxMessageBox(_T("Can not debug the executive process.\nSomething is wrong when attaching debugger\nor something is wrong with debugger license."), _T("Debugging Stopped"), wxOK | wxFRAME_FLOAT_ON_PARENT, this);
                IdeStatusBar* sob = (IdeStatusBar*)wxWindow::FindWindowById(IDE_IDESTATUSBAR);
                if (sob)
                {
                    sob->SetDebuggerState(DBGGR_STATE_OFF);
                    sob->SetLockState(false);
                }
                m_docManager->UpdateMenu();
                m_docManager->UpdateToolbars();
            }
        }
    }

    // Immediate Mode object creation moved to this place, so it can use EV_CURTP's Notify functionality
    {
        SharedMemory::lock tryShmLock {SharedMemory::try_to_lock};
        if (!m_immediateExists && UnisonCanAccessSharedMemory() && tryShmLock)
        {
            int             numImm = TR_GetNumOfNames(EV_IMM_MODE);
            IdeApplication* app    = (IdeApplication*)wxTheApp;
            wxString        bsName = wxString("ImmediateMode");
            BaseSymbol*     bs     = NULL;

            if (numImm > 0) // At least one IM object exists at startup
            {
                m_immediateExists = true; // Thats it, we don;t need to handle IM creation on idle
                bs                = TR_FindSymbol(bsName.c_str());
                if (bs != NULL)
                {
                    // It is temporary IM object, then just remember it
                    UTL_ImmediateMode* imo = (UTL_ImmediateMode*)bs;
                    if (imo->isTemporary())
                    {
                        m_immediateTemporary = imo;
                    }
                }
            }

            else if (app && app->GetCreatedBaseSymbol() == NULL && // We are going to use SetCreatedBaseSymbol, so we can wait untill prev object creation finished
                    numImm == 0)                                  // If there is at least one IM object we don't need to create the default one
            {
                bs                   = ewObjectFactory(bsName, EV_IMM_MODE);
                m_immediateTemporary = (UTL_ImmediateMode*)bs;
                if (m_immediateTemporary)
                {
                    int target_pid = -1;                  // get ghost_pid from testprog
                    target_pid     = EV_CURTP->ghost_pid; // get utlrt pid from shared memory
                    m_immediateTemporary->setTemporary(true, target_pid);
                    m_immediateExists = true;
                }

                if (app)
                    app->SetCreatedBaseSymbol(bs);
            }
        }
    }

    // we need this because when OnClientMessage releases the busy cursor, it calls OnTimer
    // we need to make sure we don't overlap our calling of the clientmessage storage.
    static bool processing_messages = false;

    if (!clientMessages.empty() && !processing_messages)
    {
        processing_messages = true;

        if (GetClientMessageDebug() > 0) // 131473 --FYI this is done every poll // 144566 MEM
        {
            wxLogMessage(wxT("===============================BEGIN ONTIMER CLIENT MESSAGE PROCESSING =============================="));
        }
        int batch = clientMessages.size();

        for (int current = 0; current < batch; current++)
        {
            ClientMessageRecord* record = clientMessages[current];
            if (record == NULL)
            {
                break;
            }
            if (ProcessClientRecord(record)) // 131473 check to see if the object pointer is in the destroy list
            {
                int16 m1, m2, m3, m4, m5;
                m1 = m2 = m3 = m4 = m5 = 999;
                BaseSymbol* ptr        = record->GetData(m1, m2, m3, m4, m5);
                if (record->GetMessage2() == EV_RENAME)
                {
                    SharedMemory::lock tryShmLock {SharedMemory::try_to_lock};
                    if (CanAccessSharedMemory() && tryShmLock) // is the semaphore avaliable?)
                    {
                        ewDocument*  currentDoc = NULL;
                        unsigned int count      = m_docManager->GetDocuments().GetCount();
                        for (int ii = 0; ii < count; ++ii) // extract data from docmgr
                        {
                            currentDoc = (ewDocument*)(m_docManager->GetDocuments().Item(ii)->GetData());
                            if (currentDoc)
                            {
                                wxString docName;
                                currentDoc->GetPrintableName(docName);
                                BaseSymbol*   bs    = TR_FindSymbol(docName.c_str());
                                TestDocument* testd = dynamic_cast<TestDocument*>(currentDoc);
                                if (testd && bs == NULL)
                                {
                                    testd->RenameObject(ptr);
                                }
                                CTestDocument* ctestd = dynamic_cast<CTestDocument*>(currentDoc);
                                if (ctestd && bs == NULL)
                                {
                                    ctestd->RenameObject(ptr);
                                }
                                FuncCallDocument* fCalld = dynamic_cast<FuncCallDocument*>(currentDoc);
                                if (fCalld && bs == NULL)
                                {
                                    fCalld->RenameObject(ptr);
                                }
                                DeviceSetupDocument *dSetupd = dynamic_cast<DeviceSetupDocument*>(currentDoc);
                                if (dSetupd && bs == NULL) {
                                    dSetupd->RenameObject(ptr);
                                }
                            }
                        }
                    }
                }
            }
        }
        {
            SharedMemory::lock tryShmLock {SharedMemory::try_to_lock};
            if (UnisonCanAccessSharedMemory() && tryShmLock)
                m_docManager->QuitDocuments(); // 152294 2014-03-05 MEM close any documents that are no longer valid
                                               // this was added here because in the storing of the client data, we
                                               // may not have access to the semaphore which is required in order to
                                               // validate the name and pointer cached in the documents
        }

        /// 136603 MEM 07-27-2011 place holder so we can process only ONE delete message in a batch
        ClientMessageRecord* do_a_delete     = NULL;
        ClientMessageRecord* do_a_show_state = NULL; // 135815 MEM 2012-07-20

        for (int current = 0; current < batch && !clientMessages.empty(); current++)
        {
            ClientMessageRecord* record = clientMessages.front();
            if (record == NULL)
            {
                break;
            }
            if (ProcessClientRecord(record)) // 131473 check to see if the object pointer is in the destroy list
            {
                int16 m1, m2, m3, m4, m5;
                m1 = m2 = m3 = m4 = m5 = 999;
                BaseSymbol* ptr        = record->GetData(m1, m2, m3, m4, m5);
                if (GetClientMessageDebug() & EWDV_DEBUG_02) // 131473 --FYI this is done every poll
                {
                    time_t   time_stamp  = record->GetTimeStamp();
                    wxString debugString = print_client_message(time_stamp, ptr, m1, m2, m3, m4, m5);
                    if (!debugString.IsEmpty())
                    {
                        wxLogMessage(debugString);
                    }
                }

                // 135815 MEM 2012-07-20 During a test run, we get a gazillion EV_TP_NT_SHOW_STATE messages. We
                // only need to react to the last one. So prune them out.
                if (record->GetMessage1() == EV_TEST_PROG && record->GetMessage2() == EV_TP_NT_SHOW_STATE)
                {
                    if (do_a_show_state == NULL)
                    {
                        do_a_show_state = new ClientMessageRecord(record->GetTimeStamp(), record->GetBaseOjbectPtr(),
                                                                    record->GetMessage1(), record->GetMessage2(),
                                                                    record->GetMessage3(), record->GetMessage4(),
                                                                    record->GetMessage5());
                    }
                }

                /// 136603 MEM 07-27-2011 - process everything as usual EXCEPT the delete objects
                else if (IsDeleteSubFlowDone() && (record->GetMessage2() != EV_OBJECT_DEL && record->GetMessage1() != EV_QUIT))
                {
                    m_docManager->OnClientMessage((void*)ptr, m1, m2, m3, m4, m5);
                    if ((m1 == EV_GLOBAL_REFRESH))
                    {
                        hasGlobalRefresh = false;
                    }
                }
                else if (record->GetMessage1() == EV_QUIT)
                {
                    stgcore::CommUtils::CrashHandler::getInstance()->addAction("Record - EV_QUIT");
                    Close(true); // we didn't really delete out records but we're quitting so who cares?
                    return;
                }
                else if (record->GetMessage2() == EV_TP_NT_ENDSUBFLOWDESTROY)
                {
                    EndDeleteSubFlow();
                    if (m_docManager)
                        m_docManager->UpdateAllViews((wxObject*)exVIEW_REASON_GLOBAL_REFRESH);
                }
                else // if EV_OBJECT_DEL
                {
                    // 146032 04-15-2013 MEM since the object has already been deleted, make sure we don't have an editor open to it.
                    m_docManager->QuitDocument(record->GetBaseOjbectPtr());
                    if (do_a_delete == NULL)
                    {
                        /// 136603 MEM 07-27-2011 - Copy one of the delete records.
                        do_a_delete = new ClientMessageRecord(record->GetTimeStamp(), record->GetBaseOjbectPtr(),
                                                                record->GetMessage1(), record->GetMessage2(),
                                                                record->GetMessage3(), record->GetMessage4(),
                                                                record->GetMessage5());
                    }
                }
            }
            // 152121 update all GUI elements when global refresh is coming.
            if (m_docManager && !global_is_exiting && record->GetMessage1() == EV_GLOBAL_REFRESH)
            {
                m_docManager->UpdateAllViews((wxObject*)exVIEW_REASON_GLOBAL_REFRESH);
            }
            delete record;

            // set up for the next round;
            clientMessages.pop_front();
        }
        /// 136603 MEM 07-27-2011  process the one and only delete record we have left if we got one
        if (do_a_delete && IsDeleteSubFlowDone())
        {
            m_docManager->OnClientMessage((void*)do_a_delete->GetBaseOjbectPtr(),
                                            do_a_delete->GetMessage1(), do_a_delete->GetMessage2(),
                                            do_a_delete->GetMessage3(), do_a_delete->GetMessage4(),
                                            do_a_delete->GetMessage5());

            delete do_a_delete;
            do_a_delete = NULL;
        }

        // 135815 MEM 2012-07-20 During a test run, we get a gazillion EV_TP_NT_SHOW_STATE messages. We
        // only need to react to the last one. Here is where we actually react.
        if (do_a_show_state)
        {
            m_docManager->OnClientMessage((void*)do_a_show_state->GetBaseOjbectPtr(),
                                            do_a_show_state->GetMessage1(), do_a_show_state->GetMessage2(),
                                            do_a_show_state->GetMessage3(), do_a_show_state->GetMessage4(),
                                            do_a_show_state->GetMessage5());

            delete do_a_show_state;
            do_a_show_state = NULL;

            hasGlobalRefresh = false;
            UnisonSetStatusText(wxT(" "), USTATUS_FOREVER);
        }
        if (GetClientMessageDebug() & EWDV_DEBUG_02) // 131473 --FYI this is done every poll
        {
            // while we're processing these messages, more get stuck on the lists note that
            // we bracket the idle processing with the what is in the clientmessage list at the
            // beginning of this loop
            int      remaining_destroy = destroyMessages.size();
            int      remaining         = clientMessages.size();
            wxString msg               = wxString::Format(wxT("clientMessages.size() = %d, destroyMessages.size() = %d"),
                                            remaining, remaining_destroy);
            wxLogMessage(msg);
        }

        if (GetClientMessageDebug() > 0) // 144566 MEM 09-17-2012 moved outside so we can control this separately
        {
            wxLogMessage(wxT("===============================END ONTIMER CLIENT MESSAGE PROCESSING =============================="));
        }
        // ok to process more, we're done.
        processing_messages = false;
    }
}

void IdeFrame::OnAllowNotebookDnD(wxAuiNotebookEvent &event )
{
  if ( getFrameDebug() > 0 ) // 125695
    wxLogMessage( wxT("IdeFrame::OnAllowNotebookDnD") );

  // re: for the purpose of this test application,
  // explicitly allow all notebook drag and drop events
  event.Allow();
}

void IdeFrame::OnNotebookPageClose(wxAuiNotebookEvent &event )
{

  /** @warn in the wxAuiNotebook::OnTabButton() method, it will
      call DeletePage() on the page number that is coming in.
      this will delete the wxWindow at that page... If you try
      to delete this window in, say, your own DocView framework,
      you are heading for a crash. See view->SetWindow(NULL)
  *   solution below. Added a save of the window first to allow
  *   for cancelling the closing of the document
  */

  wxAuiNotebook* ctrl = (wxAuiNotebook*)event.GetEventObject();
  int page = event.GetSelection();
  wxWindow* pagewindow = ctrl->GetPage(page);

  if (ctrl->GetPage(event.GetSelection())->GetId() == IDE_LOG )
    {
      wxMessageBox(wxT("You can not close the console window"),
		   wxT("Console Window"),wxOK | wxFRAME_FLOAT_ON_PARENT ,this);

      event.Veto();
    }
  else if(ctrl->GetPage(event.GetSelection())->GetId() == IDE_BROWSER_OBJECT
          || ctrl->GetPage(event.GetSelection())->GetId() == IDE_BROWSER_FILES
          || ctrl->GetPage(event.GetSelection())->GetId() == IDE_BROWSER_HEIRARCHY )
      {
         wxMessageBox(wxT("Individual browser pages cannot be closed."),
         wxT("Browser Window"),wxOK | wxFRAME_FLOAT_ON_PARENT,this);
      event.Veto();
    }
  else
  { // tell docmgr that someone is going away ...
    if( m_docManager && ctrl )
	{ //  CloseDocument(ewDocument* doc, bool force = false);
	  // and HOW do we get the ewDocument from a wxAuiNotebookEvent ??
 	  ewView *myview = m_docManager->WindowToView( pagewindow ); // lut utility VG
      if(myview)
      {
          // Log the event in the Crash Handler
          std::string message("Tab closing - ");
          message += ctrl->GetPageText(event.GetSelection()).ToAscii();
          stgcore::CommUtils::CrashHandler::getInstance()->addAction(message);

		  bool bCancel = false;
		  if(!GetExtModifDecetLock()) {
        bool detectedExternalMod = false;  // MEM 2012-04-16 SPR 142201
			  SetExtModifDecetLock(true);
			  //bCancel = myview->GetDocument()->DetectExternalModification(detectedExternalMod);
			  // 144532 vsargsya 2012-03-12 The following line has been wrongly removed during the "Deliver from UOP to UTL" on June 15, 2012 3:46:40 AM (version 108)
			  SetExtModifDecetLock(false);
		  }
		  if (bCancel)
		  {
			  event.Veto();
			  return;
		  }



        wxWindow * viewWindow = myview->GetWindow(); /// save a copy of the view window in case user cancels
                                                     /// close

        /// if we're closing one of the debugger views, then we need to special case it
        /// TODO: MEM: (2 places) the killing of an IdeDebugDocument needs to be reworked. I don't know the reason
        /// why the document's view is deleting the document and I don't know why it doesn't crash
        if (myview->GetDocument() && myview->GetDocument()->IsKindOf(CLASSINFO(IdeDebugDocument)))
        {
            // DisengageDebugger is going to close and delete the panels, so don't let this
            // event delete the window (otherwise we get an invalid read as the view
            // OnClose tries to access the deleted window)
            event.Veto();
            stgcore::CommUtils::CrashHandler::getInstance()->addAction("Debugger - disengage on page close");
            DisengageDebugger ();
            SetStatusText( "Debugger OFF", IDE_DEBUGGER_FIELD );
        }
		else
        {
            // SPR 132944 01/10/2011
            startClosing(viewWindow, myview);

			if(!m_docManager->CloseDocument ( myview->GetDocument() ))
			{

              // put the view back into the window so things can continue SPR 132944 01/10/2011
              cancelClosing(viewWindow, myview);  // SPR 132944 01/10/2011

              // user canceled the close, so don't do anything els
              event.Veto();
            }
			int lastPage = pageList.GetLastOpenedPage();
			int lastFrontPage =  ctrl->GetSelection();
			//if (lastPage == ctrl->GetSelection())
			{
				ctrl->SetSelection(lastPage,true);
			}
			pageList.Remove(event.GetSelection());

        }
//         else if(!m_docManager->CloseDocument ( myview->GetDocument() ))
//         {
//           // put the view back into the window so things can continue SPR 132944 01/10/2011
//           cancelClosing(viewWindow, myview);  // SPR 132944 01/10/2011
//
//           // user canceled the close, so don't do anything els
//           event.Veto();
//         }

	    }
 	}
    }
}

void IdeFrame::OnNotebookPageClosed(wxAuiNotebookEvent &event )
{

	if(event.GetId() == IDE_IMMEDIATEFARM)
	{
		HideImmediateNotebookPane();
	}

	event.Skip();

}
/**
 * Disconnects the window from the view and vice versa. this is
 * so that things don't refresh in the middle of closing.
 * @param window
 * @param view
 *
 *  SPR 132944 01/10/2011
 */
void IdeFrame::startClosing(wxWindow* window, ewView * view)
{
  if(window)
  {
    if(window && window->IsKindOf(CLASSINFO(UnisonPanel)))
    {
      UnisonPanel* upan = (UnisonPanel*)window;
      upan->StartClosing();
    }
    else if(window && window->IsKindOf(CLASSINFO(wxStyledTextCtrl)))
    {
      StcWindow *stc = (StcWindow*)window;
      stc->StartClosing();
    }
    else if(window && window->IsKindOf(CLASSINFO(HtmlWindow)))
    {
      HtmlWindow * htmlWindow = (HtmlWindow*)window;
      htmlWindow->StartClosing();
    }
    else if(window && window->IsKindOf(CLASSINFO(BrowserTreeListCtrl)))
    {
      BrowserTreeListCtrl * btree = (BrowserTreeListCtrl *)window;
      btree->StartClosing();
    }
    else if(window && window->IsKindOf(CLASSINFO(IdeFileResults)))
    {
      IdeFileResults * fresults = (IdeFileResults*)window;
      fresults->StartClosing();
    }
    else if(window && window->IsKindOf(CLASSINFO(IdeOutlinePanel)))
    {
      IdeOutlinePanel * outline = (IdeOutlinePanel*)window;
      outline->StartClosing();
    }
  }
  view->SetWindow(NULL);/// clear this window when AUI calls closes a document. otherwise we crash

}

/**
 * Put the view back into the window so we can continue
 * @param window
 * @param view
 *
 * @return void
 *
 *  SPR 132944 01/10/2011
 */
void IdeFrame::cancelClosing(wxWindow* window, ewView * view)
{
  if(window)
  {
    if(window && window->IsKindOf(CLASSINFO(UnisonPanel)))
    {
      UnisonPanel* upan = (UnisonPanel*)window;
      upan->CancelClosing(view);
    }
    else if(window && window->IsKindOf(CLASSINFO(HtmlWindow)))
    {
      HtmlWindow * htmlWindow = (HtmlWindow*)window;
      htmlWindow->CancelClosing(view);
    }
    else if(window && window->IsKindOf(CLASSINFO(BrowserTreeListCtrl)))
    {
      BrowserTreeListCtrl * btree = (BrowserTreeListCtrl *)window;
      btree->CancelClosing(view);
    }
    else if(window && window->IsKindOf(CLASSINFO(IdeFileResults)))
    {
      IdeFileResults * fresults = (IdeFileResults*)window;
      fresults->CancelClosing(view);
    }
    else if(window && window->IsKindOf(CLASSINFO(wxStyledTextCtrl)))
    {
      if(window->IsKindOf(CLASSINFO(StcWindow)))
      {
        ((StcWindow*)window)->CancelClosing(view);
      }
      else if(window->IsKindOf(CLASSINFO(StcOutlineWindow)))
      {
        ((StcOutlineWindow*)window)->CancelClosing(view);
      }

      ewDocument *sdoc = view->GetDocument();
      string currentFileName = "";
      if(sdoc)
        currentFileName = sdoc->GetFilename().c_str();

      wxStyledTextCtrl *stc = (wxStyledTextCtrl*) window;
      SwitchStcTab(stc, currentFileName);
    }
    else if(window && window->IsKindOf(CLASSINFO(IdeOutlinePanel)))
    {
      IdeOutlinePanel * outline = (IdeOutlinePanel*)window;
      outline->CancelClosing(view);

      ewDocument *sdoc = view->GetDocument();
      string currentFileName = "";
      if(sdoc)
        currentFileName = sdoc->GetFilename().c_str();

      if(outline)
      {
        SwitchStcTab(outline->m_stc, currentFileName, false /*Dont update IM!*/);
      }
    }
  }
  view->SetWindow(window);
}

void IdeFrame::OnNotebookPageChanged(wxAuiNotebookEvent &event )
{
  wxAuiNotebook* ctrl = (wxAuiNotebook*)event.GetEventObject();
  wxWindow *page = ctrl ? ctrl->GetPage(event.GetSelection()) : NULL;
  if ( page && m_docManager)
  {
    ewView *myview = m_docManager->WindowToView( page ); // lut utility VG
    if (myview)
    {
      myview->Activate(true);
	  //tag-mks-pagestack begin
	  if(event.GetSelection() != wxNOT_FOUND 
          && (ctrl->GetPage(event.GetSelection())->GetId() == IDE_BROWSER_OBJECT
          || ctrl->GetPage(event.GetSelection())->GetId() == IDE_BROWSER_FILES
          || ctrl->GetPage(event.GetSelection())->GetId() == IDE_BROWSER_HEIRARCHY) )
	  {
		  // do nothing
	  }
	  else
	  {
		  if (myview->GetDocument() && myview->GetDocument()->IsKindOf(CLASSINFO(IdeDebugDocument)))
		  {
			//do nothing
		  }
 		  else{
 			  pageList.BringToTop(event.GetSelection());

			  if( page->IsKindOf(CLASSINFO(wxStyledTextCtrl))) // added to get focus on m3 -- no change
			  {
				  wxStyledTextCtrl *stc = (wxStyledTextCtrl*) page;
				  ewDocument *sdoc = myview->GetDocument();
				  string currentFileName = "";
				  if(sdoc)
					  currentFileName = sdoc->GetFilename().c_str();

				  SwitchStcTab(stc, currentFileName);
			  }
		  }
	  }

	  // tag-mks-pagestack end

	  // Report browser page to crash analytics
      if(ctrl->GetPage(event.GetSelection())->GetId() == IDE_BROWSER_OBJECT)
          stgcore::CommUtils::CrashHandler::getInstance()->addAction("Focus - Object Browser");
      else if (ctrl->GetPage(event.GetSelection())->GetId() == IDE_BROWSER_FILES)
          stgcore::CommUtils::CrashHandler::getInstance()->addAction("Focus - Files Browser");
      else if (ctrl->GetPage(event.GetSelection())->GetId() == IDE_BROWSER_HEIRARCHY)
          stgcore::CommUtils::CrashHandler::getInstance()->addAction("Focus - Project Tags Browser");
    }

  }
  if ( getFrameDebug() > 0 ) // 125695
    wxLogMessage( wxT("IdeFrame::OnNotebookPageChanged from %s (%s) page %s (%s)"),
		  ctrl->GetName().c_str(),
		  ctrl->GetClassInfo()->GetClassName(),
		  page->GetName().c_str(),
		  page->GetClassInfo()->GetClassName() );

}


void IdeFrame::OnNotebookPageChanging(wxAuiNotebookEvent & event) //event )
{
  wxAuiNotebook* ctrl = (wxAuiNotebook*)event.GetEventObject();
  wxWindow *page = ctrl->GetPage(event.GetSelection());

  if ( getFrameDebug() > 0 ) // 125695
    wxLogMessage( wxT("IdeFrame::OnNotebookPageChanging from %s (%s) page %s (%s)"),
		  ctrl->GetName().c_str(),
		  ctrl->GetClassInfo()->GetClassName(),
		  page->GetName().c_str(),
		  page->GetClassInfo()->GetClassName() );

    // Log the event in the Crash Handler
    std::string message("Tab Changing to - ");
    message += ctrl->GetPageText(event.GetSelection()).ToAscii();
    stgcore::CommUtils::CrashHandler::getInstance()->addAction(message);

    ////////////////// added for seeing if we want to veto change////////////////////
    if(page && page->IsKindOf(CLASSINFO(UnisonPanel)))
    {
      UnisonPanel* upan = (UnisonPanel*)page;
      ewView * view = upan->GetFocusedView();

      // MEM 2012-04-16 SPR 142201 -- don't bother to activate or resync to shared
      // memory as this was called because we are closing down.
      if(view && view->IsKindOf(CLASSINFO(TestEditorView) ) && !IsClosing())
      {
        // we only need to be able to access shared memory
        // when we switch to a test group tab, the editor will ExecMasks and ExecSpecs
        // which requires the semaphore. If we can't get the semaphore, then we veto
        // the change to this tab.
        SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
        if(UnisonCanAccessSharedMemory() && tryShmLock)
        {
          return;
        }

        // didn't get the semaphore so veto the change.
        event.Veto();
      }
    }
  ///////////////////////// end of tab veto code ///////////////////////////
}

void IdeFrame::OnNotebookButton(wxAuiNotebookEvent &event )
{
  if ( getFrameDebug() > 0 ) // 134144 03-15-2011 MEM
  {
    fprintf(stderr, "IdeFrame::OnNotebookButton() page %d\n", event. GetSelection()  );
  }
  wxAuiNotebook* ctrl = (wxAuiNotebook*)event.GetEventObject();
  if ( getFrameDebug() > 0 ) // 125695
    wxLogMessage( wxT("IdeFrame::OnNotebookButton from %s (%s)"),
		  ctrl->GetName().c_str(),
		  ctrl->GetClassInfo()->GetClassName() );

//  event.Skip();
}

void IdeFrame::OnNotebookDrag(wxAuiNotebookEvent& )
{
  if ( getFrameDebug() > 0 ) // 125695
    wxLogMessage( wxT("IdeFrame::OnNotebookDrag") );
}

void IdeFrame::OnPaneClose(wxAuiManagerEvent &event  )
{
  if ( getFrameDebug() > 0 ) // 125695
    wxLogMessage( wxT("IdeFrame::OnPaneClose") );

  wxAuiManager* ctrl = event.GetManager();
  wxAuiPaneInfo* pane = event.GetPane();

  stgcore::CommUtils::CrashHandler::getInstance()->addAction(std::string("OnPaneClose -") + (pane?pane->name.c_str():"NULL"));

  int butt = event.GetButton();
  wxWindow *win = NULL;

  if (ctrl)
    ctrl->GetManagedWindow();

  if ( getFrameDebug() > 0 ) // 125695
    wxLogMessage( wxT("IdeFrame::OnPaneClose from %s (%s) pane %s(%s) button %d"),
		  win?win->GetName().c_str(): "None",
		  win?win->GetClassInfo()->GetClassName():"None",
		  pane->name.c_str(),
		  pane->caption.c_str(),
		  butt );

  //   // if its a floating toolbar, veto this close operation
  //   // and instead, dock it and hide it
  //   // OI! this wacks out the toolbar
  //   if ( pane->IsFloating() ) // only tbs can float?
  //     {
  //       pane->Hide();
  //       pane->Dock();
  //       event.Veto();  // we dont want to KILL the toolbar...
  //       // update the menu & config state
  //       return;
  //     }
  if(pane->name == wxT("Browsers"))
  {
    // change the pane height instead! this is NOT described ANYWHERE
    wxSize current;
    ctrl->GetPane(wxT("Browsers")).Hide();
    ctrl->Update();
   // pane->BestSize ( current );
    GetMenuBar()->Check ( WINDOW_SHOW_BROWSERS, false );

    event.Veto();
  }

  else if (pane->name == wxT("Consoles"))
    {
      // change the pane height instead! this is NOT described ANYWHERE
      wxSize current;
      ctrl->GetPane(wxT("Consoles")).Hide();
      ctrl->Update();
      pane->BestSize ( current );
      // save off this information (if this really is where the gripper is... ) so we can restore it later
      // we may have to fish into the contained wxWidget to see how tall it was if this doesnt work
      ctrl->GetPane(wxT("Consoles")).Show().Bottom().Layer(1).Position(1);//.BestSize( wxSize(current.x, 30) );
      ctrl->Update();
      pane->BestSize( current.x, current.y );  // reset the old size

      event.Veto();
    }
  else if (pane->name == wxT("Immediate"))
    {
      // change the pane height instead! this is NOT described ANYWHERE
      wxSize current;
      ctrl->GetPane(wxT("Immediate")).Hide();
      ctrl->Update();
      GetMenuBar()->Check ( WINDOW_SHOW_IMMEDIATE, ctrl->GetPane(wxT("Immediate")).IsShown() );

      event.Veto();
    }
  //   else if (pane->name == wxT("Browsers"))
  //     {
  //       event.Veto();
  //     }
  //   else
  if (pane->name == wxT("Editors"))
    {
      event.Veto();
    }
}

void IdeFrame::OnPaneButton(wxAuiManagerEvent& event )
{
#ifdef DEBUGSPAM
  wxLogMessage( wxT("IdeFrame::OnPaneButton") );
#endif
  event.Skip();
}

void IdeFrame::OnPaneMax(wxAuiManagerEvent&  )
{
#ifdef DEBUGSPAM
  wxLogMessage( wxT("IdeFrame::OnPaneMax") );
#endif
}

void IdeFrame::OnPaneRestore(wxAuiManagerEvent&  )
{
#ifdef DEBUGSPAM
  wxLogMessage( wxT("IdeFrame::OnPaneRestore") );
#endif
}


void IdeFrame::OnActivePaneChanged(wxAuiManagerEvent& event )
{
  //static wxWindow * changing_window = NULL;
  static wxWindow * active_window = NULL;
  //static wxWindow * last_window = NULL;
  wxAuiPaneInfo* event_pane = event.GetPane();

  if(event_pane == NULL || event_pane->window == NULL)
  {
    /*if(event.GetEventType() == wxEVT_AUI_ACTIVE_PANE_CHANGING)
    {
       last_window = active_window;
    }*/
  }
  else if(event.GetEventType() == wxEVT_AUI_ACTIVE_PANE_CHANGING )
  {
    active_window = NULL;
    //changing_window = event_pane->window;
  }
  else if (event.GetEventType() == wxEVT_AUI_ACTIVE_PANE_CHANGED)
  {
    if ( getFrameDebug() > 0 ) // 125695
    {
      fprintf(stderr, "IdeFrame::OAPC() GetEventType() == wxEVT_AUI_ACTIVE_PANE_CHANGED event_pane %s\n",
            event_pane ?
                      event_pane->window ? event_pane->window->GetName().c_str() : wxT("window has no name")
                      : wxT("is null"));


      wxLogMessage(wxT("IdeFrame::OnActivePaneChanged"));
    }
    active_window = event_pane->window;

    wxWindow * panel = NULL;
    if(active_window->IsKindOf(CLASSINFO(wxAuiNotebook)))
    {
      wxAuiNotebook * nb = (wxAuiNotebook*)active_window;
      panel =  GetActivePage(nb);
    }
    if(panel && panel->IsKindOf(CLASSINFO(UnisonPanel)))
    {
      UnisonPanel* upan = (UnisonPanel*)panel;
      ewView * view = upan->GetFocusedView();
      if(view != m_docManager->GetCurrentView())
      {
        m_docManager->ActivateView(view, true);
      }
    }
    else if(panel && panel->IsKindOf(CLASSINFO(HtmlWindow)))
    {
      HtmlWindow * htmlWindow = (HtmlWindow*)panel;
      ewView * view = htmlWindow->GetView();
      if(view != m_docManager->GetCurrentView())
      {
        m_docManager->ActivateView(view, true);
      }
    }
    else if(panel && panel->IsKindOf(CLASSINFO(BrowserTreeListCtrl)))
    {
      BrowserTreeListCtrl * btree = (BrowserTreeListCtrl *)panel;
      ewView * view = btree->GetView();
      if(view != m_docManager->GetCurrentView())
      {
        m_docManager->ActivateView(view, true);
      }
    }
    else if( panel && panel->IsKindOf(CLASSINFO(wxStyledTextCtrl))) // added to get focus on m3 -- no change
    {
      StcWindow *stc = (StcWindow*)panel;
      stc->SetFocus(); // 157657 there are odd cases where the panel wasn't getting the focus and 
                       // the detect externally modified file wasn't being called. NOTE: this change
                       // was made AFTER the fix for the wxAUIManager grabbing the focus.
      ewView *view = stc->GetView();
      // SPR 158445
      // view check is added avoiding crash
      // more information in SPR Task Notes
      if(view)
      {
        if(view != m_docManager->GetCurrentView())
        {
          m_docManager->ActivateView(view, true);
        }

        ewDocument *sdoc = view->GetDocument();
        string currentFileName = "";
        if(sdoc)
          currentFileName = sdoc->GetFilename().c_str();

        wxStyledTextCtrl *p_stc = (wxStyledTextCtrl*) panel;
        SwitchStcTab(p_stc, currentFileName);

	    stc->SetFocus(); // 157657 there are odd cases where the panel wasn't getting the focus and
                         // was made AFTER the fix for the wxAUIManager grabbing the focus.
      }
    }
	else if( panel && panel->IsKindOf(CLASSINFO(IdeOutlinePanel))) 
    {
        IdeOutlinePanel *outline = (IdeOutlinePanel*)panel;
        ewView *view = outline->GetView();
        if(view)
        {
            if(view != m_docManager->GetCurrentView())
            {
                m_docManager->ActivateView(view, true);
            }

            ewDocument *sdoc = view->GetDocument();
            string currentFileName = "";
            if(sdoc)
                currentFileName = sdoc->GetFilename().c_str();

            if(outline)
                SwitchStcTab(outline->m_stc, currentFileName, false /*Dont update IM!*/);
        }
    }

    //last_window = active_window;
  }
  event.Skip(false); // wasn't skipped
}


/// It's a few process events shorter if the frame answers the question
void IdeFrame::OnPaneFindManager(wxAuiManagerEvent& event )
{
  if(m_mgr.GetManagedWindow() != NULL)
  {
    event.SetManager(&m_mgr);
  }

#ifdef DEBUGSPAM
//  wxLogMessage( wxT("IdeFrame::OnPaneFindManager") );
#endif
}
void IdeFrame::RaiseWindow()
{
  if(m_xid && DisplayP)
  {
    // make sure we pop to the top.
    UnisonRaiseTool (DisplayP, m_xid); //140398 replace XRaiseWindow
  }
  Raise();
}
bool IdeFrame::OnClientMessage(void * client_obj_ptr, int16 message1, int16 message2,
							       int16 message3, int16 message4, int16 message5)
{
  bool messageProcessed = false;
  // special case this
  if( message1 == EV_CHANGE)
  {
    if ( !UnisonCanAccessSharedMemory() )
    {
      return messageProcessed;
    }

    EV_Comm * parentComm = GetParentComm();
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
    if ( parentComm != NULL && tryShmLock ) // is the semaphore avaliable?
    {
      BaseSymbol *entree = (BaseSymbol *)parentComm->get_object_ptr();
      if ( entree && entree->GetType() == EV_FLOWNODE )
      {
         EVO_FlowNode *flow_node = (EVO_FlowNode*)entree; // this cast should always succeed.
         EVO_SharedFlowNode * sharedFlowNode = flow_node->GetSharedFlowNode();
         BaseSymbol *exo = flow_node->GetExecuteObj();
         if(ewIsATestGroup(sharedFlowNode))
         {
             ewContext context(sharedFlowNode, EV_SHARED_FLOWNODE);

             // Per Gary, we don't want to add another tab if we're looking at a different instance of the same
             // object. We want to take if over.
             ewDocument * doc = m_docManager->FindDocument(sharedFlowNode->GetDisplayName(), ewDOCVIEW_OBJECT);
             BaseTestDocument * btdoc = dynamic_cast<BaseTestDocument*>(doc);
             if(btdoc)
             {
               ewView * view =btdoc->GetFirstView();
               wxAuiNotebook *nb = GetWorkspaceNotebook(EDITOR_WORKSPACE);
               int pageIdx = wxNOT_FOUND;
               if (view && view->GetWindow() && nb)
               {
                 wxWindow * view_window = view->GetWindow();
                 if(view_window)
                 {
                   pageIdx =  nb->GetPageIndex(view_window);
                 }
                 //make sure the page is popped up
                 if (pageIdx >= 0) nb->SetSelection(pageIdx);
               }

               // it might be immediate window
               if(pageIdx < 0)
               {
                 // Handle immediate notebook page selection
                 nb = GetWorkspaceNotebook(IMMEDIATE_WORKSPACE);
                 if (view && view->GetWindow() && nb)
                 {
                   wxWindow * view_window = view->GetWindow();
                   int pageIdx = wxNOT_FOUND;
                   if(view_window)
                   {
                     pageIdx =  nb->GetPageIndex(view_window);
                   }
                   //make sure the page is popped up
                   if (pageIdx >= 0) nb->SetSelection(pageIdx);
                 }
               }
             }
             else m_docManager->CreateObject ( sharedFlowNode->GetDisplayName(), &context, wxDOC_SILENT, ewOS_OBJTEST );
             messageProcessed = true;
         }
      }
      else if ( entree && entree->GetType() == EV_FUNCTION_CALL )
      {
        m_docManager->CreateObject ( entree->GetName(), NULL, wxDOC_SILENT, evOS_OBJFUNCCALL );
        messageProcessed = true;
      }
      else if ( entree && entree->GetType() == EV_WAFER_DESCRIPTOR )
       {
         m_docManager->CreateObject ( entree->GetName(), NULL, wxDOC_SILENT, evOS_OBJWAFERDESCRIPTOR );
         messageProcessed = true;
       }
      else if ( entree && entree->GetType() == EV_BIN )
       {
          BinDocument *binDoc = (BinDocument *)m_docManager->FindDocument("Bin List", ewDOCVIEW_SERVICE );
          if(binDoc == NULL) // create and initialize the service
              binDoc = (BinDocument *) m_docManager->CreateService( "Bin List", wxDOC_SILENT, 0 );
          if (binDoc)
              binDoc->SelectBin( entree->GetName(), true );
         messageProcessed = true;
       }
      else if (entree && entree->GetType() == EV_DEVICE_SETUP)
      {
        m_docManager->CreateObject(entree->GetName(), NULL, wxDOC_SILENT, evOS_OBJDEVICE_SETUP);
        messageProcessed = true;
      }
      parentComm->notify_parent(EV_CURSOR_CHANGE);
      // make sure we pop to the top.
      if (messageProcessed)
        RaiseWindow();
    }
  }
  else if(message1 == EV_DISPLAY_SITE_CHANGE)
  {
    ChangeSiteID(getSiteNumber());
  }
  else if(message1 == EV_END_SAVE_TP)
  {
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
    if ( UnisonCanAccessSharedMemory() && tryShmLock ) // is the semaphore avaliable?
    {
      globalAppLibCache.Refresh(true);
    }
  }
  // user changed loadboard, so we need to rebuild the pin map for PGIDs to make sense 2010-12-07 PAR
  else if ( message1 == EV_TEST_PROG && message2 == EV_TP_NT_LOADBOARD )
  {
      UpdatePinMap();
      messageProcessed = true;
  }
  else if (message1 == EV_TEST_PROG && message2 == EV_TP_NT_BREAK)
  {
      SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
      if(UnisonCanAccessSharedMemory() && tryShmLock)
      {
          auto breakPointHelper = std::unique_ptr<ActiveBreakPointHelper>(new ActiveBreakPointHelper());
          if (breakPointHelper->isStopped)
          {
              BaseSymbol* utest = TR_FindSymbol(breakPointHelper->testGroupName.c_str());
              ExamineObject(utest, nullptr);
          }
      }
    // false so that client message propogates to TestEditor for additional GUI updates
    messageProcessed = false;
  }
  // we got the ev_quit message so quit! 2009-09-15 MEM
  else if(message1 == EV_QUIT)
  {
    stgcore::CommUtils::CrashHandler::getInstance()->addAction("OnClientMessage - EV_QUIT");
    Close( true );
    messageProcessed = true;
  }
  /*
  else if (message1 == EV_START_OF_TEST) {
    RFFocusFrequencyDlg *fffDlg = GetFocusFreqDialog();
    if (fffDlg) {
       fffDlg->UpdateStartTest();
    }
  }
  else if (message1 == EV_END_OF_TEST) {
      RFFocusFrequencyDlg *fffDlg = GetFocusFreqDialog();
      if (fffDlg) {
          fffDlg->UpdateAfterTestDone();
      }
  } */
  else if (message1 == EV_GLOBAL_REFRESH)
  {
    remoteDebugRefresh();
  }
  return messageProcessed;
}

void IdeFrame::remoteDebugRefresh()
{
  // upon a global refresh, we want to see if the refresh ended remote debug
  // and close debugger and/or immediate mode panels
    if (stgcore::Encryption::IsProtectedProgram() && !stgcore::Encryption::IsRemoteDebug())
    {
        IdeApplication *app = (IdeApplication *)wxTheApp;

        if (app)
        {
            int numWorkspaces = app->NumWorkspaces();
            for (int ii = 0; ii < numWorkspaces; ++ii)
            {
                workspace_proxy_object *wsx = app->GetWorkspaceFromIndex(ii);
                if (wsx)
                {
                    int numPlots = wsx->NumProxy();
                    for ( int jj = 0; jj < numPlots; ++jj)
                    {
                        plot_proxy_object *ppo = wsx->GetProxy(jj);

                        // removes vars so data is no longer displayed
                        if (ppo)
                            ppo->Zap();
                    }
                    wsx->Zap();
                }
            }
        }

        ewDocManager *docmgr = GetDocManager();
        IdePlotDocument* pdoc = nullptr;
        IdePlotView * viewx = nullptr;
        if (docmgr)
        {
            pdoc = (IdePlotDocument*)docmgr->FindDocument(app->PlotWsName(0), ewDOCVIEW_SERVICE );
            viewx = (pdoc) ? (IdePlotView*)pdoc->GetFirstView() : nullptr;
        }

        if (pdoc && viewx)
        {
            daadPanel* panel = viewx->GetEditor();
            if (panel)
            {
                // Film Strip. A.K.A: "Line Group" section in DataAnalysis tab
                FilmstripCtrl* fstrip = panel->GetFilmstrip();
                if (fstrip)
                {
                    // Keep looping at index 0 till GetHandleFromIndex returns -1. Signifying no more elements exist
                    // This is done because RemovePlotInFilmstrip modifies the array by clearing m_objects
                    // and re-populating it with one less element
                    while (fstrip->GetHandleFromIndex(0) != -1)
                    {
                        int handle = fstrip->GetHandleFromIndex(0);
                        pdoc->RemovePlotInFilmstrip(handle);
                    }
                }

            }
        }

        if (m_bDebuggerOn)
        {
            stgcore::CommUtils::CrashHandler::getInstance()->addAction("Debugger - stopping due to remote debug ending");
            SetStatusText(wxT("Detaching the Debugger"), IDE_DEBUGGER_FIELD);
            DisengageDebugger ();
            IdeStatusBar* sob = (IdeStatusBar*) wxWindow::FindWindowById(IDE_IDESTATUSBAR);
            if (sob)
            {
                sob->SetDebuggerState(DBGGR_STATE_OFF);
                sob->SetLockState(false);
            }
        } 
        else // DisengageDebugger calls HideImmediateNotebook, so no need to check twice
        {
            HideImmediateNotebook();
        }

        if (m_mgr.GetPane(wxT("Consoles")).IsOk() && m_mgr.GetPane(wxT("Consoles")).IsShown())
        {
            // If tab exists, clear out compile tab logs before hiding
            if (m_docManager)
            {
                IdeCompileDocument *compileDoc = (IdeCompileDocument *)m_docManager->FindDocument("Compile", ewDOCVIEW_SERVICE );
                if (compileDoc)
                    compileDoc->ClearLog();
            }

            m_mgr.GetPane(wxT("Consoles")).Hide();
            m_mgr.Update();
        }
    }
    else
    {
        // only want to display console if compile tab exists
        IdeCompileDocument *compileDoc = (IdeCompileDocument *)m_docManager->FindDocument("Compile", ewDOCVIEW_SERVICE );
        if (compileDoc)
            MakeConsoleVisible();
    }

    if (m_docManager)
    {
        m_docManager->UpdateMenu();
        m_docManager->UpdateToolbars();
    }
}

void IdeFrame::OnFocusWindow( wxFocusEvent &event )
{
  wxWindow *eventobject = (wxWindow*)event.GetEventObject();
#ifdef DEBUGSPAM
  wxLogMessage( wxT("IdeFrame::OnFocusWindow(%s) %s (%s), this = 0x%X"),
		(event.GetEventType() == wxEVT_SET_FOCUS ) ? "SET_FOCUS" : "KILL_FOCUS",
		eventobject ? (eventobject->GetName().IsEmpty() ? "None" : eventobject->GetName().c_str()) : "nix",
		eventobject ? eventobject->GetClassInfo()->GetClassName(): "None",
		(int)this);
#endif

  // tell the docmanager that eventobject is (in the) ActiveView
  //     if (m_docManager)
  //       {
  // 	wxLogMessage( wxT("IdeFrame::OnFocusWindow() m_DocManager = 0x%X"), m_docManager );
  // 	wxLogMessage( wxT("IdeFrame::OnFocusWindow() DocumentManager = 0x%X"), m_docManager->GetDocumentManager());
  // 	wxLogMessage( wxT("IdeFrame::OnFocusWindow() GetMaxDocsOpen() = %d"),  m_docManager->GetMaxDocsOpen());
  // 	wxLogMessage( wxT("IdeFrame::OnFocusWindow() ewDocHistory = 0x%X"), m_docManager->GetFileHistory());
  //  	wxLogMessage( wxT("IdeFrame::OnFocusWindow() ewDocument = 0x%X"), m_docManager->GetCurrentDocument());
  //  	wxLogMessage( wxT("IdeFrame::OnFocusWindow() ewView  = 0x%X"), m_docManager->GetCurrentView());
  //	ewView *view = m_docManager->WindowToView( eventobject );
  //	m_docManager->ActivateView( NULL, true );
  //       }
  //     else
  //       wxLogMessage( wxT("IdeFrame::OnFocusWindow() m_DocManager = 0x%X"), m_docManager );
  //     ewView *viewx = GetView();
  //     if (viewx )
  //       {
  // 	ewDocManager *edm = viewx->GetDocumentManager();
  // 	if (edm)
  // 	  {
  // 	    edm->ActivateView( viewx, true );
  // 	    wxLogMessage( wxT("IdeFrame::OnFocusWindow() activated view 0x%X on 0x%X"), viewx, edm );
  // 	  }
  //       }
}



void IdeFrame::tags_for_project()  // generate a tag file for the project files, fill the browser
{
  wxTreeListCtrl *myfiletags = NULL;
  myfiletags = (wxTreeListCtrl *)FindWindowById ( IDE_PROJECTTAGS );
  wxAuiNotebook* browserfarm = GetWorkspaceNotebook(BROWSER_WORKSPACE);
  if (myfiletags == NULL && browserfarm) // find or create the tree to tag into
    {
      myfiletags = new wxTreeListCtrl( browserfarm, IDE_PROJECTTAGS,
				       wxDefaultPosition,
				       wxDefaultSize,
				       wxTR_HAS_BUTTONS );
      myfiletags->AddColumn (_T("Item") );
      myfiletags->SetColumnEditable (0, false);
      myfiletags->SetColumnAlignment (0, wxALIGN_LEFT);
      myfiletags->AddColumn (_T("File:line:") );
      myfiletags->SetColumnEditable (1, false);
      myfiletags->SetColumnAlignment (1, wxALIGN_LEFT);
      myfiletags->SetIndent (1);

      browserfarm->AddPage ( myfiletags, "Project Tags", m_settings.GetBool("/Aui/AddPageSelect") );
      m_mgr.Update(); // and make sure its all done.
    }

  if (myfiletags)
    {
#ifdef DEBUGSPAM

      // gen the project tag file change +fkns to +fkn, removed -h \".h\"
      wxString cmd = "/net/metal/val/unison/bin/ctags -R --excmd=p --fields=+fkn -L read.tags -f project.tags *.cpp /usr/local/include/wx-2.8/wx/*.h /usr/local/include/wx-2.8/wx/*/*.h ";

      // try THIS, no. wxString cmd = "/net/metal/val/unison/bin/ctags -R --excmd=p --fields=afiKmsSz --c++-kinds=cfmnsvxpt -L read.tags -f project.tags *.cpp /usr/local/include/wx-2.8/wx/*.h /usr/local/include/wx-2.8/wx/*/*.h ";

      if ( wxShell (cmd ) )
	{
	  load_tag_file ( myfiletags, "project.tags", "Project Tags" );
	}
      else // command failed, clear the tree
	{
	  load_tag_file ( myfiletags, "" , "" );
	}
#endif
    }
}


void IdeFrame::tags_for_file() // generate a tag file for the current file editor, fill the browser
{
  wxTreeListCtrl *myfiletags = NULL;
  myfiletags = (wxTreeListCtrl *)FindWindowById (IDE_FILETAGS );
  wxAuiNotebook* browserfarm = GetWorkspaceNotebook(BROWSER_WORKSPACE);
  if (browserfarm && myfiletags == NULL) // find or create the tree to tag into
    {
      myfiletags = new wxTreeListCtrl( browserfarm, IDE_FILETAGS,
				   wxDefaultPosition,
				   wxDefaultSize,
				   wxTR_HAS_BUTTONS );
      myfiletags->AddColumn (_T("Item") );
      myfiletags->SetColumnEditable (0, false);
      myfiletags->SetColumnAlignment (0, wxALIGN_LEFT);
      myfiletags->AddColumn (_T("File:line:") );
      myfiletags->SetColumnEditable (1, false);
      myfiletags->SetColumnAlignment (1, wxALIGN_LEFT);
      myfiletags->SetIndent (1);

      browserfarm->AddPage ( myfiletags, "File Tags", m_settings.GetBool("/Aui/AddPageSelect") );
      m_mgr.Update(); // and make sure its all done.
    }

  if (myfiletags)
    { // gen the tag file
#ifdef DEBUGSPAM

      // what is the name of the current view's document?
      if (m_docManager)
	{
	  wxString cmd = "/net/metal/val/unison/bin/ctags -R --excmd=p --fields=+fkns -f file.tags";
	  ewDocument *docx = m_docManager->GetCurrentDocument();
	  if (docx)
	    {
	      cmd = cmd + docx->GetFilename();
	      wxBusyCursor wait_for_me;
	      if ( wxShell (cmd ) )
		{
		  load_tag_file ( myfiletags, "file.tags",  docx->GetFilename() );
		}
	      else // command failed, clear the tree
		{
		  load_tag_file ( myfiletags, "" , "");
		}
	    }
	}
#endif
    }
}

void IdeFrame::aui_traverse_nbtabs( int direction ) // increments thru notebooks and editors
{
  int nbx = -1;  // target notebook
  int nbs = -1;  // current selection in target
  int nbm = -1; // number of pages in target

  // talk to the docmanager to see what it thinks the
  // active doc/view is....
  wxWindow *activething = NULL;
  if (m_docManager)
    {
      ewView *view = m_docManager->GetCurrentView();
      if (view)
	activething = view->GetWindow();
    }

  int nn=0, ii=0, count=0;
  // enumerate notebooks, find the current one
  wxAuiPaneInfoArray& all_panes = m_mgr.GetAllPanes();
  for (ii = 0, count = all_panes.GetCount(); ii < count; ++ii)
    {
      wxAuiPaneInfo& pane = all_panes.Item(ii);
      /*     wxLogMessage( wxT("aui_doc_forward() pane[%d] %s is a %s"),
	     ii,
	     pane.window->GetName().c_str(),
	     pane.window->GetClassInfo()->GetClassName() );
      */
      if (pane.window->IsKindOf(CLASSINFO(wxAuiNotebook))) // notebook
	{
       	  wxAuiNotebook* nb = (wxAuiNotebook*)pane.window;
      	  // ruffle thru its pages?
	  /* 	  wxLogMessage( wxT(" auinotebook %s had %d pages, %d is selected"),
	     nb->GetName().c_str(),
	     nb->GetPageCount(),
	     nb->GetSelection() ); */

	  for ( nn=0; nn<(int)nb->GetPageCount(); nn++)
	    {
	      /*	      wxLogMessage( wxT("  auinotebook page[%d] = %s 0x%X"),
		nn, nb->GetPage(nn)->GetName().c_str(),
		nb->GetPage(nn) ); */

	      if (activething && activething ==  nb->GetPage(nn) )
		{
#ifdef DEBUGSPAM
		  wxLogMessage( wxT("  ** Matched page[%d] = %s with docmgr active view ** "),
				nn, nb->GetPage(nn)->GetName().c_str()  );
#endif
		  nbx = ii;
		  nbm = nb->GetPageCount();
		  nbs = nb->GetSelection();
		}
	    }
       	}
    }

  // got current nb, page, number of pages
  if ( direction == 1 )  // increment the page number
    {
      nbs ++;
      if ( nbs >= nbm ) // just wrap in the nb for now...
	{
	  nbs = 0;
	}
    }
  else if ( direction == 0 )  // increment the page number
    {
      nbs--;
      if ( nbs < 0 ) // just wrap in the nb for now...
	{
	  nbs = nbm-1;
	}
    }

  if (nbx > -1)
    {
      wxAuiPaneInfo& pane = all_panes.Item(nbx);
      if (pane.window->IsKindOf(CLASSINFO(wxAuiNotebook))) // notebook
	{
	  wxAuiNotebook* nb = (wxAuiNotebook*)pane.window;
	  nb->SetSelection (nbs);
	}
    }
}

// method that will stop the debugger, detach and close the debugdoc
// needs to be outside of the scope of the debug doc objects.
void IdeFrame::StopSourceDebugging()
{
  if(m_debuggerKillTimer.IsRunning())
    m_debuggerKillTimer.Stop();

  IdeDebugDocument *debugme = NULL;
  if (m_docManager)
      debugme = (IdeDebugDocument *)m_docManager->FindDocument( "DebugService", ewDOCVIEW_SERVICE );

  // clean up the debugdoc
  if (debugme)
    {
      ewDocManager *docman = debugme->GetDocumentManager();
      if (docman)
	{
	  docman->CloseDocument ( debugme, true );
	  // delete debugme; -- cores tool
	  // debugme = NULL;
    if(getFrameDebug()) // 134144 03-15-2011 MEM
    {
      wxLogMessage( wxT("Stopped source debugging.")  );
    }
	  //docman->UpdateAllViews( (wxObject*)exVIEW_REASON_DEBUGGER_ANY ); //125069
	  docman->UpdateAllViews( (wxObject*)exVIEW_REASON_BRK_ANY ); //125069 to remove meatballs and clp
	}
    }
  else
      wxLogMessage( wxT("Source debugger already stopped.")  );

}



bool IdeDropFiles::OnDropFiles(wxCoord, wxCoord, const wxArrayString& filenames)
{
  size_t nFiles = filenames.GetCount();
  wxString str;
  str.Format( _T("%zu files dropped"), nFiles);
  m_frame->SetStatusText (str, IDE_MODE_FIELD);

  ewDocManager *docman = m_frame->GetDocManager();
  if (docman)
    {
      for ( size_t n = 0; n < nFiles; n++ )
	{
	  docman->CreateDocument( filenames[n], NULL, wxDOC_SILENT );
	}
    }
  return TRUE;
}


void IdeFrame::OnProcessEnd(wxProcessEvent &event ) ///< handle process completion 123340 1-14-09 VG
{
  if ( getFrameDebug() > 0 ) // 125695
    wxLogMessage( wxT("IdeFrame::OnProcessEnd( pid %d, exitcode %d )"),
		  event.GetPid(), event.GetExitCode() );

  // and do what...
}

/*
 * FUNCTION:    ChangeSiteID
 * PURPOSE:     Determines the proper site to view. Updates the
 *              container objects and UI
 */
void IdeFrame::ChangeSiteID( ev_SiteNumber SiteID )
{
  wxString title_bar;
  wxString th_str;
  wxString tool_str;
  wxString tcid_str;
  wxString tnum_str;
  wxString SiteIDString;

  if( SiteID == ev_NoSite ) SiteIDString = wxT( "None" );
     else if ( SiteID == ev_DisplayableSite ) SiteIDString = wxT( "Any" );
        else if ( SiteID == ev_AllSites ) SiteIDString = wxT( "All" );
    else SiteIDString.sprintf("%d",(int)SiteID );

  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if( tryShmLock && EV_CURTP ) // is the semaphore avaliable?
  {
   tool_str.sprintf ("%s %d.", wxT("TestTool"), EV_CURTP->GetProgNumber() );
   tcid_str.sprintf ("%d:%s",  tr_sp->tcid,  EV_NS(tr_sp->tester_name));
     tcid_str.Truncate(59);

    stgcore::CommUtils::CrashHandler::getInstance()->setTesterName(tr_sp->tester_name);

    if( EV_CURTP->GetProgName() != NULL )
     {
       tnum_str = EV_CURTP->GetProgName();
       stgcore::CommUtils::CrashHandler::getInstance()->setApplicationName(tnum_str.ToAscii());
       tnum_str.Truncate(31);
     }
     else
     {
       tnum_str.sprintf("%d",EV_CURTP->GetProgNumber());
     }
     if (tr_sp != NULL)
     {
		 // MSeetharaman: Add module number to titlebar when in IMA mode
	 if (tr_sp->InMIMAMode() == true)
         {
            // Not an IMA host - we have to show which module the tool belongs to
	    th_str.sprintf ("module %d", tr_sp->GetIMAModuleNum() );
	 }
	 else
	 {
	    //  removing the "head" beign displayed on the title bar
	    //  old code
	    //th_str.sprintf(" head %d", tr_sp->test_head+1 );
	 }

     }

   }

   title_bar.sprintf ("%s%s:%s:%s:%s:%s",
                      tool_str.IsEmpty()?wxT(""):tool_str.c_str(),
                      SiteIDString.IsEmpty()?wxT(""):SiteIDString.c_str(),
                      tnum_str.IsEmpty()?wxT(""):tnum_str.c_str(),
                      tcid_str.IsEmpty()?wxT(""):tcid_str.c_str(),
                      tr_sp->tshost?tr_sp->tshost:wxT(""),
                      th_str.IsEmpty()?wxT(""):th_str.c_str() );
   SetTitle(title_bar);
 //  wxLogMessage(wxT("title bar should be updated to: ")+title_bar);

  ev_SiteNumber siteNumber = SiteID; // redundent if called from siteChangeCB
  Expr::SetDisplaySite( siteNumber ); // LTXtr12282 The active site is not
}

ev_SiteNumber getSiteNumber()
{
  return(ev_SiteNumber)EV_CURTP->GetDisplayableSite();
}
ev_ExprDisplayMode getDisplayMode()
{
  int  value = 0;
  ev_ExprDisplayMode mode =  ev_ShowValue;

  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
  if(frame)
  {
    wxMenuBar *menubar = frame->GetMenuBar();
    if(menubar)
    {
      for(int menu_id = VALUE_MENU_ID; menu_id <= MRANGE_MENU_ID; menu_id++ )
      {
        wxMenuItem * menuItem = menubar->FindItem(menu_id);
        if(menuItem && menuItem->IsChecked())
        {
          break;
        }
        value++;
      }
    }

    switch( value )
    {
      case 1:
        mode =  ev_ShowExpr;
        break;
      case 2:
        mode =  ev_ShowMultiValue;
        break;
      case 3:
        mode =  ev_ShowMultiRange;
        break;
      default:
        mode =  ev_ShowValue;
        break;
    }

  }
  return(mode);
}

void IdeFrame::DynamicStatusText(const wxString& message, int duration)
{
  UnisonStatusText(message, (UStatusTime)duration);
}
// 126913 make a function that can automatically clear the status text
void IdeFrame::UnisonStatusText ( const wxString &message, UStatusTime duration )
{
  if(GetDocManager()->GetEwdvDebug() & EWDV_DEBUG_02)
  {
    wxLogMessage(wxT("IdeFrame::UnisonStatusText %s for %d"), message.c_str(), duration);
  }

  if (duration == USTATUS_VSHORT)
    m_statusTimer.Start(UTIME_VSHORT, true );
  else if (duration == USTATUS_SHORT)
    m_statusTimer.Start(UTIME_SHORT, true );
  else if (duration == USTATUS_LONG )
    m_statusTimer.Start( UTIME_LONG, true );
  else if (duration == USTATUS_FOREVER )
    if ( m_statusTimer.IsRunning())
      m_statusTimer.Stop();

  SetStatusText( message );
}

// 126913 timer event to clear the statusbar
void IdeFrame::OnStatusTimer(wxTimerEvent& )
{
  SetStatusText( "" );

  // 163376 Crash prevention
  if(m_docManager && (m_docManager->GetEwdvDebug() & EWDV_DEBUG_02))
  {
    wxLogMessage(wxT("IdeFrame::OnStatusTimer stomp"));
  }
}

void IdeFrame::OnInternalTestTimer(wxTimerEvent& )
{
  static int ii_type = (int)EV_LOADBOARD; // starts at 1 NOT 0
  static wxArrayString generated_names;
  static wxArrayInt created;

  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(!UnisonCanAccessSharedMemory() ||  !tryShmLock ) return;

  if(ii_type < EV_END_TYPES)
  {
    wxString name = ewGenerateName ( (ev_type)ii_type );

    generated_names.Add(name); // even if it is empty, we'll use ev_type as an index, but remember to subtract 1
    if(name.IsEmpty())
    {
      wxLogMessage( wxT("Creation Setup(%d)\t%s for type %d"), ii_type,"FAIL", ii_type  );
      created.Add(0);
    }
    else
    {
      BaseSymbol * bs = ewObjectFactory(name, (ev_type)ii_type);
      wxLogMessage( wxT("Creation(%d)\t%s %s"), ii_type,bs == NULL? "FAIL" : "PASS", name.c_str()  );
      created.Add(bs == NULL?0:1);
    }
    ii_type++;
  }

  // now try to delete them and see what happens
  if(ii_type == EV_END_TYPES && generated_names.GetCount() > 0)
  {
    wxString name = generated_names.Last();
    int index = generated_names.GetCount(); // this doubles for the ev_type,

    // you can't test deletion of something that wasn't created.
    if(created.Last() == 1)
    {
      BaseSymbol * bs = TR_FindSymbol(name.c_str());
      if(bs == NULL)
      {
        wxString typeName = ewObjectTypeName((ev_type)index);
        wxLogMessage( wxT("Deletion Setup(%d)\t%s or type %s expected name is %s"),
                      index, "No Existing BaseSymbol found",  typeName.IsEmpty() ? "type undefined" : typeName.c_str(), name.IsEmpty()? "unknown" : name.c_str() );
      }
      else
      {
        ewSafeDestructor(bs);
        bs = TR_FindSymbol(name.c_str());
        wxLogMessage( wxT("Deletion(%d)\t%s %s"), index, bs == NULL? "PASS" : "FAIL", name.c_str()  );
      }
    }
    else
    {
      wxString typeName = ewObjectTypeName((ev_type)index);
      wxLogMessage( wxT("Skipped Deletion\t for type %s"), typeName.IsEmpty() ? "type undefined" : typeName.c_str() );

    }
    generated_names.RemoveAt(generated_names.GetCount()-1);
    created.RemoveAt(created.GetCount()-1);
  }
}


void IdeFrame::OnDebuggerKillTimer(wxTimerEvent& )
{
	int dbgPid = -1;
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
	if( tryShmLock ) // is the semaphore avaliable?
	{
		dbgPid = EV_CURTP->debugger_pid;
	}

	// dbgStatus == 0 means that debugger is still active
	// Even if we can get it's pid because of semaphore we cann kill it
	// later using KillDebugger.
	int dbgStatus =  dbgPid > 0 ? kill(dbgPid, 0) : 0;

	if(m_debuggerKillCounter > 0 && dbgStatus == 0)
	{
		m_debuggerKillCounter--;
		signed int exitTimeout = m_settings.GetLong("/Internal/DocMgr/ExitTimeout");
		m_debuggerKillTimer.Start( exitTimeout / 1000, wxTIMER_ONE_SHOT);
		return;
	}

	if(dbgStatus == 0)
	{
		ewDocument *ddoc = m_docManager->FindDocument("DebugService", ewDOCVIEW_SERVICE );
		if(ddoc)
		{
			IdeDebugDocument* debugme = (IdeDebugDocument*)ddoc;
			if(debugme)
			{
				debugme->KillDebugger();
			}
		}
	}

	// We want to record when the debugger actually stops (for crash reporting)
	if (dbgStatus != 0)
	{
	    stgcore::CommUtils::CrashHandler::getInstance()->addAction("Debugger - stopped");
	}

	// clean up the debugdoc
	IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
	if (frame)
	{
		frame->StopSourceDebugging();
	}
}

bool IdeFrame::InReset() const  //128222 state that can be checked
{
  return m_in_reset;
}

const char* runModeFlagName (evx_exec_modes foo ); // helper ...
const char* svTypeName ( SV_TYPE foo ); // helper ...
const char* resetModeName( evS_reset_modes rmn ); // 137088

// These states can start a reset :
// evtc_reset::RESET_EVENT0
//    FinishReset::RESET_EVENT11
//    async_signal_handler::RESET_EVENT16
// if a async_signal_handler::RESET_EVENT16 starts it, it will only close with a FinishReset::RESET_EVENT12
// if a FinishReset::RESET_EVENT11 starts it only close it with a FinishReset::RESET_EVENT12
// if a evtc_reset::RESET_EVENT0 starts it, only close with anything except FinishReset::RESET_EVENT12
// if the reset state is started, it should ignore other starts to go recursive?
// broadcast with docmgr->UpdateAllViews( (wxObject*)exVIEW_REASON_RESET_START  );
// broadcast with docmgr->UpdateAllViews( (wxObject*)exVIEW_REASON_RESET_END  );
//128222 reset event signatures for ControlNotifies in evtc_reset()
//0 eRESET_EVTC_SRT  start of evtc_reset
//1 eRESET_EVTC_END1 end of block, non-envision session - should never happen
//2 eRESET_EVTC_END2 end of block, already got reset request - should not happen
//3 eRESET_EVTC_END3 Got a reset request while the program is not running, executing on_reset flow
//4 eRESET_EVTC_END4 End Special Case 0: Execution thread itself requested reset, evtc_exec_dying
//5 eRESET_EVTC_END5 End Special Case 1: execution thread is blocked on getting user response from errorTool
//6 eRESET_EVTC_END6 End Special Case 2: execution is blocked by dataviewer stdin
//7 eRESET_EVTC_END7 End User request reset while the execution thread has terminated or crashed
//8 eRESET_EVTC_END8 End execution thread has seen the reset flag and finished reset already, if so, just stop
//9 eRESET_EVTC_END9 End execution thread crashed or terminated itself
//10 eRESET_EVTC_END0 end of evtc_reset()
//128222 reset event signatures for ControlNotifies in FinishReset()
//11 eRESET_FR_SRT    start of FinishReset
//12 eRESET_FR_END    end of FinishReset
//128222 reset event signatures for ControlNotifies in async_signal_handler()
//13 eRESET_ASYNC_SRT in async_signal_handler,  Doing automatic reset when execution crashed
//
// 137088 the reset system has changed. When a reset is wanted, you call ProgramControl::reset()
// and the EVs_SOFT_RESET state is set into tr_sp->reset_flag. a number of the messages
// above may still be issued but are now non-events, the actual reset processing is done
// only between the eRESET_FR_SRT and eRESET_FR_END messages.

void IdeFrame::ResetStateMachine (int16 message )
{
  if ( getFrameDebug() > 8 )
    wxLogMessage( wxT("IdeFrame::ResetStateMachine (%d) entry (trsprf=%d) at %s"), message,
		  tr_sp->reset_flag,
		  wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() );

  IdeStatusBar* sob = (IdeStatusBar*) wxWindow::FindWindowById(IDE_IDESTATUSBAR);

  if ( m_in_reset == false && message == eRESET_FR_SRT )  // actual reset in progress
    {
      //  if ( getFrameDebug() > 8 )
      wxLogMessage(wxT("ResetFR START (%s,%s) at %s"),
		   resetModeName(tr_sp->reset_flag),
		   runModeFlagName(tr_sp->run_mode_flag),
		   wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() );
      m_reset_message = message;  // save the instigator state
      m_in_reset = true; // we are in reset now

      if (sob) sob->SetLockState(false);
      SetSyncState(EV_TP_RESET);
      if (sob) sob->SetLockState(true);

      if (m_docManager) // tell the views
	m_docManager->UpdateAllViews( (wxObject*)exVIEW_REASON_RESET_START );
      return;
    }
  else if ( m_in_reset == true && m_reset_message == eRESET_FR_SRT && message == eRESET_FR_END )
    {
      //     if ( getFrameDebug() > 8 )
      wxLogMessage(wxT("ResetFR COMPLETE (%s,%s) at %s"),
		   resetModeName(tr_sp->reset_flag),
		   runModeFlagName(tr_sp->run_mode_flag),
		   wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() );

      m_reset_message = message;  // save the instigator state
      m_tool_reset = false;
      m_in_reset = false; // we are in reset now

      if (sob) sob->SetLockState(false);
      SetSyncState(EV_CURTP->GetState());

      if (m_docManager) // tell the views
	m_docManager->UpdateAllViews( (wxObject*)exVIEW_REASON_RESET_END );
    }


}


void IdeFrame::CheckClipboardAndUpdateMenu()
{
	if (UnisonCanAccessSharedMemory())
	{
		if (wxTheClipboard && wxTheClipboard->IsSupported(wxDF_TEXT))
		{
		// valid clipboard pointer, and there is data of the expected style in the clipboard.

			update_menu_entry (((int)PASTE_MENU_ID), true);
		}

	}
}

void IdeFrame::update_menu_entries (exIdHandles &menuHandles,bool &bEnableOn)
{
	assert (GetDocManager () != NULL);

	ex_menubar_manager *menuMgr = GetDocManager()->GetMenuManager();
	ex_toolbar_manager *toolMgr = GetDocManager()->GetToolbarManager();
	if ((menuMgr != NULL) && (toolMgr != NULL))
	{

		if (bEnableOn == true)
		{
			menuMgr->enable_on(menuHandles);
			toolMgr->enable_on(menuHandles);
		}
		else

		{
			menuMgr->enable_off(menuHandles);
			toolMgr->enable_off(menuHandles);
		}
		toolMgr->update_manager(true);
	}
}

void IdeFrame::update_menu_entry (int menuId,bool bEnableOn)
{
	exIdHandles menuHandles;
	menuHandles.Add ((int)menuId);
	update_menu_entries (menuHandles,bEnableOn);

}

void
IdeFrame::UpdatePinMap()
{
    // 2010-12-03 PAR - Build the pin map from the currently selected loadboard so
    // that PinM and PinML will function properly in this process
    if (EV_CURTP->GetAdapterboardValid ())
    {
        Loadboard *lb = (Loadboard *)(EV_CURTP -> GetActiveLoadboard ());
        if (lb != NULL) {
            lb->UpdateUnison();
        }
    }
}

void IdeFrame::SwitchStcTab(wxStyledTextCtrl *newParent, const std::string& currentFileName, bool updateIM)
{
    // if(m_gpBridge)
    // {
    //   m_gpBridge->SwitchParent(newParent, currentFileName);
    // }
    if(updateIM)
    {
      IMUpdateExternalData(currentFileName);
    }
}

void IdeFrame::IMUpdateExternalData(const wxString& filename)
{
    IdeOutlineDocument *immDoc = NULL;
    AppLibElement* appLibEl = 0;

    // Get ImmediateMode doc
    if(m_mgr.GetPane(wxT("Immediate")).IsShown())
    {
        wxAuiNotebook *farmImm = (wxAuiNotebook *)wxWindow::FindWindowById(IDE_IMMEDIATEFARM);
        wxWindow * page = farmImm->GetPage(farmImm->GetSelection());
        if(page && page->IsKindOf(CLASSINFO(IdeOutlinePanel)))
        {
            IdeOutlinePanel *panel = (IdeOutlinePanel*)page;
            immDoc = (IdeOutlineDocument*)panel->GetDocument();
        }
    }

    if(immDoc)
    {
        // Filtered applibs storage
        std::set<std::shared_ptr<AppLibElement>> filtered;
        SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
        if ( tryShmLock ) // is the semaphore avaliable?
        {
            // Filter all AppLibs and store ones that contain file we look for
            std::shared_ptr<AppLibElement> appLibEl;
            int idxEl = 0;
            while(appLibEl = globalAppLibCache.GetCacheElement(idxEl))
            {
                // Get the list of all files in current applib
                wxArrayString files = appLibEl->GetAllFiles();
                if(files.Index(filename) != wxNOT_FOUND)
                {
                    // Thats it, this applib contains the file
                    filtered.insert(appLibEl);
                }
                idxEl++;
            }
        }

        // Clean old information
        immDoc->ClearExternalIncludes();
        immDoc->ClearExternalLibraryDirs();
        immDoc->ClearExternalLibraryFlags();
        immDoc->ClearAppLibBuildDirs();

        std::set<std::shared_ptr<AppLibElement>>::iterator it = filtered.begin();
        for( ; it != filtered.end(); ++it)
        {
            UTL_ApplicationLibrary* appLib =  (*it)->GetAppLib();
            if(appLib)
            {
                const char* pLoadFromPath = appLib->getLoadFromPath();
                string loadFromPath;
                if(pLoadFromPath)
                    loadFromPath = pLoadFromPath;

                // Process include paths
                int numIncludePaths = appLib->getNumIncludePaths();
                for(int i=0; i<numIncludePaths; i++)
                {
                    const char* pIncludePath = appLib->getIncludePath(i);
                    string includePath;
                    if(pIncludePath)
                        includePath = pIncludePath;

                    string fullIncludePath;
                    if(!includePath.empty())
                    {
                        if(includePath[0]=='/')
                        {
                            fullIncludePath = includePath; // got include path is full
                        }
                        else
                        {
                            fullIncludePath = loadFromPath + "/" + includePath; // construct full path
                        }
                    }

                    immDoc->AddExternalIncludeDir(fullIncludePath);
                }

                // Process linker paths
                int numLinkerPaths = appLib->getNumLinkerPaths();
                for(int i=0; i<numLinkerPaths; i++)
                {
                    const char* pIncludePath = appLib->getLinkerPath(i);
                    string includePath;
                    if(pIncludePath)
                        includePath = pIncludePath;

                    string fullLibPath;
                    if(!includePath.empty())
                    {
                        if(includePath[0]=='/')
                        {
                            fullLibPath = includePath; // got include path is full
                        }
                        else
                        {
                            fullLibPath = loadFromPath + "/" + includePath; // construct full path
                        }
                    }
                    if(!fullLibPath.empty())
                    {
                        immDoc->AddExternalLibraryDir(fullLibPath);
                    }
                }

                // Let IM know where does app libs are compiled, so it can use global variables from them!
                const char* pBuildPath = appLib->getLibraryPath();
                string buildPath = "";
                if(pBuildPath)
                    buildPath = pBuildPath;

                const char *pArchName  = getenv("ARCH_NAME");
                string arch = "";
                if(pArchName != NULL && strlen(pArchName) != 0)
                {
                    arch = pArchName;
                }

                string fullLoadPath = "";
                if(!buildPath.empty())
                {
                    if(buildPath[0]=='/')
                    {
                        fullLoadPath = buildPath; // got include path is full
                    }
                    else
                    {
                        fullLoadPath = loadFromPath + "/" + buildPath; // construct full path
                    }

                    fullLoadPath += "/" + arch;
                }

                if(!fullLoadPath.empty())
                {
                    immDoc->AddAppLibBuildDir(fullLoadPath);
                }

                const char *pLibName = appLib->GetName();
                string libName = "";
                if(pLibName)
                {
                    libName = pLibName;
                    libName = "-l" + libName + ".un";
                }

                if(!libName.empty())
                {
                    immDoc->AddExternalLibraryFlag(libName);
                }
            }
        }
    }
}

void IdeFrame::IndexingEventCallback(bool done, std::string msg)
{
    stgcore::LSP::LSPManager::SetIndexing(!done);
    wxCommandEvent event(EVT_INDEXING_EVENT, GetId());
    if (msg.empty())
        event.SetString(msg);
    else
        event.SetString("Guided Programming indexed " + msg + " files");
    this->GetEventHandler()->AddPendingEvent(event);
}

void IdeFrame::OnIndexingEvent(wxCommandEvent& event)
{
    auto statusBar = static_cast<IdeStatusBar*>(wxWindow::FindWindowById(IDE_IDESTATUSBAR));
    if (statusBar != nullptr)
      statusBar->SetStatusText(event.GetString());
}

void IdeFrame::setWatermarkFile(const std::string & filename)
{
  if (!filename.empty())
  {
    std::ifstream t(filename);
    if (t.good())
    {
        std::string str((std::istreambuf_iterator<char>(t)),
                        std::istreambuf_iterator<char>());
        setWatermarkText(str);
        showWatermark();
    }
  }
}

void IdeFrame::setWatermarkText(const std::string & watermark)
{
  if (watermarkText)
    watermarkText->ChangeValue(watermark.c_str());
  else
    watermarkText = new wxTextCtrl(this, wxID_ANY, watermark.c_str(),
    wxDefaultPosition, wxDefaultSize, wxTE_MULTILINE|wxTE_READONLY);
}

void IdeFrame::showWatermark()
{
  auto pane = m_mgr.GetPane(wxT("Watermark"));
  if (!watermarkText)
    setWatermarkText("");

  if (!pane.IsOk())
  {
    m_mgr.AddPane(watermarkText, wxAuiPaneInfo().Name(wxT("Watermark")).Caption(wxT("Watermark")).
      PaneBorder(true).MaximizeButton(true).MinimizeButton(false).CaptionVisible(false) );
    m_mgr.GetPane(wxT("Watermark")).Show().Bottom().Layer(2).Position(1).MinSize(-1, 90);
    m_mgr.Update();
  }
}

exIdHandles IdeFrame::GetFrameEnableMenuHandles()
{
  exIdHandles frameIds;
  if(UnisonCanExecGhost() ) {
    frameIds.Add(TEST_START_ID);
    frameIds.Add(NEW_OBJECT_MENU_ID);
    frameIds.Add(SERVICE_TEST_METHOD_SPECIFICATION);

    if (UnisonCanAccessSharedMemory()) { 
      SharedMemory::lock shmLock;
      if (!EV_CURTP->GetProtectedProgram())
      {
        frameIds.Add(SERVICE_EXPORT_ID);
      }
      else
      {
        frameIds.Add(REMOTE_DEBUG_MENU_ID);
        if (stgcore::Encryption::IsRemoteDebug())
        {
          frameIds.Add(REMOTE_DEBUG_DISABLE_ID);
          frameIds.Add(TOOLS_PRIVACY_EDITOR_ID);
        }
        else
        {
          frameIds.Add(REMOTE_DEBUG_ENABLE_ID);
        }
      }
    }
  }

  bool isCompiling = UnisonCompileInProcess();
  if (!UnisonDebuggerOn() && !isCompiling)
    frameIds.Add(DEBUG_START_ID);

  return frameIds;
}

exIdHandles IdeFrame::GetFrameDisableMenuHandles()
{
  exIdHandles frameIds;
  if(UnisonDebuggerOn() ) {
    frameIds.Add(DEBUG_START_ID);
  }
  if (UnisonCanAccessSharedMemory()) 
  { 
    SharedMemory::lock shmLock;
    if (EV_CURTP->GetProtectedProgram())
    {
        frameIds.Add(OVERLAY_MENU_ID);
        frameIds.Add(OVERLAY_FILE);
        frameIds.Add(OVERLAY_SELECTED);
        frameIds.Add(SAVEAS_MENU_ID);
        frameIds.Add(IDE_BROWSER_SAVE_AS_SELECTED);
        if (!stgcore::Encryption::IsRemoteDebug())
        {
          frameIds.Add(DELETE_MENU_ID);
          frameIds.Add(RENAME_MENU_ID);
          frameIds.Add(NEW_FILE_MENU_ID);
          frameIds.Add(NEW_OBJECT_MENU_ID);
          frameIds.Add(CLONE_MENU_ID);
          frameIds.Add(INHERIT_MENU_ID);
          frameIds.Add(DISINHERIT_MENU_ID);
          frameIds.Add(MAKE_LOCAL_MENU_ID);
          frameIds.Add(TOOLS_NEW_SOURCE_ID);
          frameIds.Add(TOOLS_NEW_TEST_ID);
          frameIds.Add(TOOLS_NEW_FUNC_ID);
          frameIds.Add(TOOLS_NEW_WFDES_ID);
          frameIds.Add(TOOLS_NEW_BIN_ID);
          frameIds.Add(TOOLS_NEW_APP_LIB_ID);
          frameIds.Add(TOOLS_NEW_LIMITTABLE_ID);
          frameIds.Add(TOOLS_NEW_CONCURRENT_ID);
          frameIds.Add(TOOLS_NEW_DEVICE_SETUP_ID);
          frameIds.Add(TOOLS_PRIVACY_EDITOR_ID);
          frameIds.Add(SERVICE_EXTVALIDATION_ID);
          frameIds.Add(SERVICE_BIF_DEBUG_ID);
          frameIds.Add(SERVICE_RECORD_DSP_ID);
          frameIds.Add(SERVICE_RECORD_FFF_ID);
          frameIds.Add(GLOBAL_PATH_MENU_ID);
        }
    }
  }
  return frameIds;
}

exIdHandles IdeFrame::GetFrameDisableTBHandles()
{
  exIdHandles frameIds;
  if (UnisonCanAccessSharedMemory()) 
  { 
    SharedMemory::lock shmLock;
    if (EV_CURTP->GetProtectedProgram() && !stgcore::Encryption::IsRemoteDebug())
    {
        frameIds.Add(NEW_FILE_MENU_ID);
        frameIds.Add(NEW_OBJECT_MENU_ID);
    }
  }
  return frameIds;
}

void IdeFrame::UpdateRemoteDebugAttemptInfo()
{
  ++remoteDebugAttemptInfo.totalAttempts;
  time_t curTime = time(NULL);
  while (remoteDebugAttemptInfo.rapidAttemptTimes.size() > 0 
         && curTime - remoteDebugAttemptInfo.rapidAttemptTimes.front() > remoteDebugAttemptInfo.rapidAttemptPeriod)
  {
    remoteDebugAttemptInfo.rapidAttemptTimes.pop(); // remove really old attempts
  }
  remoteDebugAttemptInfo.rapidAttemptTimes.push(curTime);
  if (remoteDebugAttemptInfo.rapidAttemptTimes.size() > remoteDebugAttemptInfo.rapidAttemptMax)
    remoteDebugAttemptInfo.isRapidAttack = true;
}

void IdeFrame::ResetRemoteDebugAttemptInfo()
{
  remoteDebugAttemptInfo.totalAttempts = 0;
  while (remoteDebugAttemptInfo.rapidAttemptTimes.size() > 0)
    remoteDebugAttemptInfo.rapidAttemptTimes.pop();
  remoteDebugAttemptInfo.isRapidAttack = false;
}

// 146644 MEM 02-05-2013 Delayed Message constructor.
IdeDelayedMessage::IdeDelayedMessage(IdeFrame * frame, int timer_id)
: wxTimer(frame, timer_id),
  m_frame(frame),
  m_delayedMessage(),
  m_delayedTitle(),
  post_display_function(NULL)
{
}

// 146644 MEM 02-19-2013 Load up the message details - message and title cannot be empty, delay is in milliseconds and must
// be greater than 1
void IdeDelayedMessage::StartMessage(const wxString& message,const wxString& title,  void (*post_func)(IdeFrame*), int delay)
{
  m_delayedMessage = message;
  m_delayedTitle = title;
  post_display_function = post_func;

  if(!m_delayedMessage.IsEmpty()&& !m_delayedTitle.IsEmpty())
  {
    delay = (delay < 1) ? 2 : delay; // arbitrary default for the delay.
    Start( delay, wxTIMER_ONE_SHOT);
  }
}

// 146644 MEM 02-19-2013 Show the stored message and run any post function if provided.
void IdeDelayedMessage::doMessage()
{
  if(!m_delayedMessage.IsEmpty() && !m_delayedTitle.IsEmpty())
  {
    LTXMessageDialog(m_delayedMessage,m_delayedTitle, wxOK|wxSTAY_ON_TOP|wxCENTRE, m_frame );
  }

  if ( post_display_function )  // if we have a post processing function
    (*post_display_function)(m_frame);   // then execute it.
}

// 146644 MEM 02-19-2013 The timer for the delayed message triggered. Show the message..
void IdeDelayedMessage::OnDelayedMessageTimer(wxTimerEvent& event)
{
  wxObject *object = event.GetEventObject();
  if(object && ((wxTimer*)object)->GetId() == IDE_MESSAGE_TIMER)
  {
    IdeDelayedMessage * msgTimer = (IdeDelayedMessage*)object;
    msgTimer->doMessage();
  }
}

// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:
