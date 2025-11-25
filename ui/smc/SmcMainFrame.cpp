
#ifndef WX_PRECOMP
#endif

#include <wx/filename.h>

#include "SmcApplication.h"
#include "SmcMainFrame.h"

#include "SmcImages.h"
#include "wx/imagjpeg.h"
#include "wx/imagpcx.h"
#include "wx/imagtga.h"
#include "wx/imagxpm.h"
#include "wx/imagpng.h"
#include "wx/imaggif.h"
#include "wx/object.h"
#include <wx/imaglist.h>
#include "wx/imagtiff.h"
#include "wx/hashmap.h"
#include "string.h"
#include "wx/imagbmp.h"
#include "wx/variant.h"
#include "wx/defs.h"
#include "wx/stream.h"
#include "wx/imagpnm.h"
#include "wx/imagiff.h"
#include "SmcUtilitySelectWnd.h"

#include "SmcOptionsDlg.h"
#include "SmcAttributeDlg.h"
#include "SmcPreferencesDlg.h"
#include "SmcPreferencesClient.h"
#include "SmcRoleManager.h"

#include "SmcTaskSequencer.h"
#include "SmcExecNotifier.h"
#include "SmcLoadboard.h"

#include "SmcHwNameDictionary.h"
    #include <assert.h>
    #include <sys/stat.h>
    #include <sys/types.h>

#include <ev_signal.hxx>
#include <evx_commands.hxx>
#include <evxa/ProgramControl.hxx>
#include <include/evxio.hxx>
#include <include/evxio_sts.h>

#ifndef EWOBJECTFINDER_H
#endif
#include "TestProg.hxx"

//#include <UDIAGS_ControlLayer.h>
#include "cosmlib/file/FileUtil.h"
#include <sys/utsname.h>

using namespace std;
using namespace LTXC;
using namespace UDS;
using namespace SMC;

#define RF32_TASK_INDEX 577 // 77 //
#define THCTL_CAL_TASK_INDEX 516


extern "C"
{
void tool_sig_handler( int sig, int code=0, sigcontext *scp=NULL, char *addr=NULL );
}

// 128222 This function is used to supress the the warning messages
// (TestTool:23695): Gdk-WARNING **: gdkproperty-x11.c:300 invalid X atom: 8209592
// which occur from using ControlNotify in utlrt to report reset actions.
// For unknown reasons, gdk often has issues with internal Xatoms during
// the transport of the XClentMessage and emits this message to stderr. This
// is fixed in later versions of gtk/gdk. We'll capture and ignore it.
void my_gdk_warnings  ( const gchar *, GLogLevelFlags,
			const gchar * /*message */, gpointer )
{
#if 0
  //wxLogMessage( wxT("my_gdk_warnings ( %s ) "),  message? message:"no message" );
#endif
}

extern Display *DisplayP;

extern const char * UnisonTPNotifyAction(EV_TP_NOTIFY_TY nt_notify);

// ----------------------------------------------------------------------------
// constants
// ----------------------------------------------------------------------------

SmcMainFrame* SmcMainFrame::ms_pThis = NULL;
const char* SmcMainFrame::ms_szLayoutName = "/Layout/MainFrame";

const char* SmcMainFrame::m_chDefUserSetupList = "/.smcplus_setuplist.xml";

wxConfigBase* SmcMainFrame::m_pCfg = NULL;

// status bar field (SBF)
#define SMC_SBF_FRAME  		0
#define SMC_SBF_MESSAGE  	1
#define SMC_SBF_LOOP		2
#define SMC_SBF_ROLE		3

// IDs for the controls and the menu commands
enum
{
    // menu items
	SMC_TESTER_CONFIG = 100,

	SMC_TASK_LIST,

	SMC_QUIT = wxID_EXIT,


    // it is important for the id corresponding to the "About" command to have
    // this standard value as otherwise it won't be handled properly under Mac
    // (where it is special and put into the "Apple" menu)
    SMC_ABOUT = wxID_ABOUT
};

// ----------------------------------------------------------------------------
// event tables and other macros for wxWidgets
// ----------------------------------------------------------------------------

// the event tables connect the wxWidgets events with the functions (event
// handlers) which process them. It can be also done at run-time, but for the
// simple menu events like this the static method is much simpler.
IMPLEMENT_CLASS(SmcMainFrame, wxFrame)
BEGIN_EVENT_TABLE(SmcMainFrame, wxFrame)
    EVT_CLOSE(SmcMainFrame::OnClose)
    EVT_MENU(SMC::mnu_Initialize, SmcMainFrame::OnInitialize)
    EVT_MENU(SMC::mnu_ReportBadSlotPins, SmcMainFrame::OnReportBadSlotPins)
    EVT_MENU(SMC::mnuFile_Quit, SmcMainFrame::OnQuit)
//    EVT_MENU(SMC::mnuHelp_About, SmcMainFrame::OnAbout)
    EVT_MENU(SMC::mnuFile_SelectTasks, SmcMainFrame::OnShowTaskSelectionWindow)
    EVT_UPDATE_UI(SMC::mnuFile_SelectTasks, SmcMainFrame::UI_ShowTaskSelectionWindow)
    EVT_MENU(SMC::mnuFile_SelectUtilities, SmcMainFrame::OnShowAddUtilityWindow)
    EVT_UPDATE_UI(SMC::mnuFile_SelectUtilities, SmcMainFrame::UI_ShowAddUtilityWindow)
    EVT_MENU(SMC::mnuFile_LoadSetupList, SmcMainFrame::OnLoadSetupList)
    EVT_UPDATE_UI(SMC::mnuFile_LoadSetupList, SmcMainFrame::UI_LoadSetupList)
    EVT_MENU(SMC::mnuFile_AddSetupList, SmcMainFrame::OnAddSetupList)
    EVT_UPDATE_UI(SMC::mnuFile_AddSetupList, SmcMainFrame::UI_AddSetupList)
    EVT_MENU(SMC::mnuFile_SaveSetupList, SmcMainFrame::OnSaveSetupList)
    EVT_UPDATE_UI(SMC::mnuFile_SaveSetupList, SmcMainFrame::UI_SaveSetupList)
    EVT_MENU(SMC::mnuFile_SaveSummary, SmcMainFrame::OnSaveSummary)
    EVT_UPDATE_UI(SMC::mnuFile_SaveSummary, SmcMainFrame::UI_SaveSummary)
    EVT_MENU(SMC::mnuFile_CloseStdfFile, SmcMainFrame::OnCloseStdfFiles)
    EVT_UPDATE_UI(SMC::mnuFile_CloseStdfFile, SmcMainFrame::UI_CloseStdfFiles)
    EVT_MENU(SMC::mnuFile_ResetAllPins, SmcMainFrame::OnResetAllPins)
    EVT_UPDATE_UI(SMC::mnuFile_ResetAllPins, SmcMainFrame::UI_ResetAllPins)
	EVT_MENU(SMC::mnuFile_RestartDiagSession, SmcMainFrame::OnRestartDiagSession)
    EVT_MENU(SMC::mnuView_Detailed, SmcMainFrame::OnChangeSummaryMode)
    EVT_UPDATE_UI(SMC::mnuView_Detailed, SmcMainFrame::UI_ChangeSummaryMode)
    EVT_MENU(SMC::mnuRun_Start, SmcMainFrame::OnRunStart)
    EVT_UPDATE_UI(SMC::mnuRun_Start, SmcMainFrame::UI_RunStart)
    EVT_MENU(SMC::mnuRun_Stop, SmcMainFrame::OnRunStop)
    EVT_UPDATE_UI(SMC::mnuRun_Stop, SmcMainFrame::UI_RunStop)
    EVT_MENU(SMC::mnuRun_Reset, SmcMainFrame::OnRunReset)
    EVT_UPDATE_UI(SMC::mnuRun_Reset, SmcMainFrame::UI_RunReset)
    EVT_MENU(SMC::mnuRun_Pause, SmcMainFrame::OnRunPause)
    EVT_UPDATE_UI(SMC::mnuRun_Pause, SmcMainFrame::UI_RunPause)
    EVT_MENU(SMC::mnuRun_Resume, SmcMainFrame::OnRunResume)
    EVT_SPLITTER_SASH_POS_CHANGED(SMC::ID_FRM_VSPLITTER, SmcMainFrame::OnSplitChanged)
    EVT_SPLITTER_SASH_POS_CHANGING(SMC::ID_FRM_VSPLITTER, SmcMainFrame::OnSplitChanging)
    EVT_MENU_RANGE(SMC::mnuRun_SetLoopsOff, SMC::mnuRun_SetLoopsInf, SmcMainFrame::OnLoopsChange)
    EVT_UPDATE_UI_RANGE(SMC::mnuRun_SetLoopsOff, SMC::mnuRun_SetLoopsInf, SmcMainFrame::UI_LoopsChange)

    EVT_CHOICE(SMC::ID_EXT_TB_LOOP_CTRL, SmcMainFrame::OnExtToolbarLoops)
    EVT_UPDATE_UI(SMC::ID_EXT_TB_LOOP_CTRL, SmcMainFrame::UI_Loops)

    EVT_MENU(SMC::mnuView_Options, SmcMainFrame::OnEditInstrSpecOptions)
    EVT_MENU(SMC::mnuView_Filter, SmcMainFrame::OnSetAttributesFilter)
    EVT_MENU(SMC::mnuView_Preferences, SmcMainFrame::OnEditPreferences)

    EVT_MENU(SMC::mnuEdit_RestoreDefaults, SmcMainFrame::OnRestoreDefaults)
    EVT_UPDATE_UI(SMC::mnuEdit_RestoreDefaults, SmcMainFrame::UI_RestoreDefaults)

    EVT_UPDATE_UI(SMC::mnuView_Options, SmcMainFrame::UI_InstrSpecOptions)
    EVT_UPDATE_UI(SMC::mnuView_Filter, SmcMainFrame::OnAttributesFilterUi)
    EVT_UPDATE_UI_RANGE(SMC::mnuDatalog_All,SMC::mnuDatalog_Off,SmcMainFrame::UI_Datalog)

    EVT_MENU_RANGE(SMC::mnuRolePMUser,SMC::mnuRoleEngDev, SmcMainFrame::OnMenuRole)

    EVT_UPDATE_UI(SMC::ID_FRM_TASKTREE, SmcMainFrame::UI_TasksSessionTree)

    EVT_MENU(SMC::mnuDatalog_Off, SmcMainFrame::OnDatalogOff)
    EVT_MENU(SMC::mnuDatalog_All, SmcMainFrame::OnDatalogAll)
    EVT_MENU(SMC::mnuDatalog_FailsOnly, SmcMainFrame::OnDatalogFailsOnly)

    EVT_CHOICE(SMC::ID_EXT_TB_DLOG_FILTER, SmcMainFrame::OnExtToolbarDlog)
    EVT_UPDATE_UI(SMC::ID_EXT_TB_DLOG_FILTER, SmcMainFrame::UI_Datalog)

    EVT_MENU(SMC::mnuTools_BreakPoint, SmcMainFrame::OnLaunchBreakPoint)
    EVT_MENU(SMC::mnuTools_Examinator, SmcMainFrame::OnLaunchExaminator)
    EVT_MENU(SMC::mnuTools_Gdt, SmcMainFrame::OnLaunchGdt)
    EVT_MENU(SMC::mnuTools_Xterm, SmcMainFrame::OnLaunchXterm)

#ifdef ON_IDLE
	EVT_IDLE(SmcMainFrame::OnIdle)
#endif
    EVT_MENU(SMC::mnuView_PopupDlgProperties, SmcMainFrame::OnPopupDlProp)
    EVT_UPDATE_UI(SMC::mnuView_PopupDlgProperties, SmcMainFrame::UI_PopupDlProp)
    EVT_MENU_RANGE(SMC::mnuAction_Start, SMC::mnuAction_End, SmcMainFrame::OnCustomActionMenu)
    EVT_UPDATE_UI_RANGE(SMC::mnuAction_Start,SMC::mnuAction_End,SmcMainFrame::OnCustomActionMenuUi)
    EVT_SMC_SIGNAL_RAISED(wxID_ANY, SmcMainFrame::OnSmcSignal)
    EVT_MENU(SMC::mnuView_Dataviewer, SmcMainFrame::OnDataviewer)
    EVT_MENU(SMC::mnuView_RFCalfileManager, SmcMainFrame::OnLaunchRFCalfileManager)
END_EVENT_TABLE()


// ============================================================================
// implementation
// ============================================================================

// ----------------------------------------------------------------------------
// main frame
// ----------------------------------------------------------------------------

// frame constructor
SmcMainFrame::SmcMainFrame(const wxString& title, const wxPoint& pos, const wxSize& size, wxConfigBase* pCfg)
  : UnisonFrame(SMC::ID_SMCP_FRAME, title, pos, size )
  , m_xid(0)   //x11/gtk clientmess
  , m_init_launch(true)
  , m_frame_debug(0)          // 125695 internal debug text enable
  , m_pDataManager(NULL)
  , m_posSplitrSash(0)
  , m_pTskTreeImageList(NULL)
  , m_pTskTreeImageListWBox(NULL)
  , m_pSessionTskTreeImageList(NULL)
  , m_p16x16ImageList(NULL)
  , m_pTaskSelectWnd(NULL)
  , m_pAttrRecords(NULL)
  , m_mnuActions(NULL)
  , m_tmpTaskNdx(-1)
  , m_eSmcGuiCmd(SMC_NC)
  , m_tpState(-1)
  , m_maskChildWindows(enNone)
  , m_InstrSpecOptionsAvailable(false)
  , m_eTaskSeqState(SMC_SESSION_ENDED)
  , m_restart_tester(false)
  , m_autoStartStop(false)
{
        wxASSERT(ms_pThis == NULL);

    ms_pThis = this;

//    SetName ("SmcPlusFrame");

  ev_signal_handler( (void*)tool_sig_handler);

    bool bMaximize = false;
    if(pCfg)
    {
        wxString strIsMaximized;
        pCfg->Read("Maximized", &strIsMaximized, "No");
        if(0 == strIsMaximized.CmpNoCase("Yes"))
        {
            bMaximize = true;
        }
    }

    m_rfCalManagerLocation = "/opt/ltx/unison_tools/RfCalfileManager/" + getArchName() + "/bin/RfCalfileManager";

    // load the menubar
    InitMenu();

    // load the toolbar
    InitToolBar();

    SetBackgroundColour(wxSystemSettings::GetColour(wxSYS_COLOUR_BTNFACE));

    SetTitle("SMC+");

    InitImages();
    CreateGUI(pCfg);

    InitStatusBar();

    if(bMaximize)
    {
        Maximize(true);
    }

}


// frame destructor
SmcMainFrame::~SmcMainFrame()
{
        smcASSERT(NULL == SmcTaskSelWnd::GetInstance());
        smcASSERT(NULL == SmcUtilitySelWnd::GetInstance());

    if (m_pAttrRecords)
    {
        for (int i = 0; i < m_pAttrRecords->GetCount(); ++i)
        {
            delete m_pAttrRecords->Item(i);
        }
        delete m_pAttrRecords;
    }

    m_pTaskTreeCtrl->SetImageList(NULL);

    delete m_pDataManager;
    delete m_pTskTreeImageList;
    delete m_pTskTreeImageListWBox;
    delete m_pSessionTskTreeImageList;
    delete m_p16x16ImageList;

    if (m_pCfg)
        delete m_pCfg;
}

// event handlers

void SmcMainFrame::OnQuit(wxCommandEvent& WXUNUSED(event))
{
    Close();
}

#ifdef UNUSED_SMC_CODE
void SmcMainFrame::OnAbout(wxCommandEvent& WXUNUSED(event))
{
    wxMessageBox(wxString::Format(
                    _T("Welcome to %s!\n")
                    _T("\n")
                    _T("This is the minimal wxWidgets sample\n")
                    _T("running under %s."),
                    wxVERSION_STRING,
                    wxGetOsDescription().c_str()
                 ),
                 _T("About wxWidgets minimal sample"),
                 wxOK | wxICON_INFORMATION,
                 this);
}
#endif // UNUSED_SMC_CODE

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
            ev_mtbfErrorLog(sig, "crash", "smcplus");
          break;
        }

       if (sig == SIGSEGV || sig == SIGBUS)
           tr_cleanup();
       exit_tool_really(sig); // in enVisionInit.cxx 11-3-93 VG
   }
   else
   {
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
}
BaseSymbol* SmcMainFrame::ConvertClientMessageObjPtr(int16 message1, BaseSymbol * client_obj_ptr)
{
  switch (message1)
  {
    case EV_CHANGE:
    break;
    case EV_CURSOR_CHANGE:
      return NULL; // we don't worry what object is done spawning.
      break;
  }
  return client_obj_ptr;
}


wxString SmcMainFrame::print_client_message(time_t timestamp, BaseSymbol * client_obj_ptr, int16 message1, int16 message2,
							            int16 message3, int16 message4, int16 message5)
{
  wxString outputString;

  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  bool canSemaphore = tryShmLock;
  ev_type objType = EV_NOTHING;
  BaseSymbol *objPtr = ConvertClientMessageObjPtr(message1, client_obj_ptr);
  //32_to_64_porting
  wxString objectString = wxString::Format(wxT("Ptr:(%td)"), (uintptr_t)objPtr);   // 131474 fixed so we can see pointer value

   // 131474 part of the change to see the pointer
  if(!tryShmLock)
  {
    objectString += wxT(" No Semaphore ");
  }
  else if(objPtr)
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
      outputString = wxString::Format(wxT("%ld: message1(%d)=%s on %s message2(%d)=%s message3(%d)=%s  message4=%d  message5=%d  %s"), 
               timestamp,message1, EV_Name_ev_action(message1),
               objectString.IsEmpty() ? "unknown" : objectString.c_str(),
               message2, msgString2.IsEmpty() ? "unknown" : msgString2.c_str(),
               message3, msgString3.IsEmpty() ? "unknown" : msgString3.c_str(),
               message4, message5,
               canSemaphore?"SEM" : "NO_SEM");//32_to_64_porting
    }
    else
    {
      outputString = wxString::Format(wxT("%ld: message1(%d)=%s message2(%d)=%s on %s  message3(%d) message4=%d  message5=%d  %s"), 
                timestamp,message1, EV_Name_ev_action(message1),
                message2, msgString2.IsEmpty() ? "unknown" : msgString2.c_str(),
                objectString.IsEmpty() ? "unknown" : objectString.c_str(),
                message3, message4, message5,
               canSemaphore?"SEM" : "NO_SEM");//32_to_64_porting
    }
  }
  else
  {
    if(message1 == EV_INTERTOOL)
    {
      outputString = wxString::Format(wxT("%ld: message1(%d)=%s  message2(%d)  on %s  message3(%d)  message4=%d  message5=%d  %s"), 
                timestamp,message1, EV_Name_ev_action(message1), message2, objectString.c_str(), message3,message4, message5,
               canSemaphore?"SEM" : "NO_SEM");//32_to_64_porting
    }
    else
    {
       outputString = wxString::Format(wxT("%ld: message1(%d)=%s  on %s  message2(%d)  message3(%d)  message4=%d  message5=%d  %s"), 
         timestamp,message1, EV_Name_ev_action(message1), objectString.c_str() , message2, message3, message4, message5,canSemaphore?"SEM" : "NO_SEM");//32_to_64_porting
    }
  }
  return outputString;
}

int last_poll_state = -1;
#ifdef ON_IDLE
void SmcMainFrame::OnIdle(wxIdleEvent& event)
{
	if ( m_xid == 0) {
#ifdef __WXGTK__
		GtkPizza *pizza = GTK_PIZZA( this->m_wxwindow );
		if ( pizza) {
			GdkWindow *window = pizza->bin_window;
			if (window ) {
				//note:  XID is valid here...
				m_xid = GDK_WINDOW_XWINDOW( window );
				if (m_xid > 0 ) {
					gtk_signal_connect(GTK_OBJECT(pizza),  // hook up clien message event handler
									   "client_event",
									   GTK_SIGNAL_FUNC(dataEventCB),
									   (gpointer)NULL);
					DisplayP = (Display *)gdk_display;
					WindowID = (Window)m_xid;

					// install our own x error handler I'm not bothering to save the original and replace at the
					// end as the original is crash code... I'll stick with my own crash code thank you
					XSetErrorHandler(tool_non_fatal_X11_errors);

					// install our own fatal x error handler I'm not bothering to save the original and replace at the
					// end as the original is crash code... I'll stick with my own crash code thank you
					XSetIOErrorHandler(tool_fatal_X11_errors);

					//128222 supress (TestTool:???): Gdk-WARNING **: gdkproperty-x11.c:300 invalid X atom: 8209592
					//by capturing them before they get out to stderr.
					g_log_set_handler ("Gdk", G_LOG_LEVEL_WARNING, (GLogFunc)my_gdk_warnings, NULL);

					// 129372 post process colors from xdefaults
//                  m_settings.postProcessXColors ( DisplayP );
				}
			}
		}
#endif
	}
	if (m_xid > 0 && m_init_launch) {
		// moved the unison/envision initialization to here so we at least show a window AND we don't
		// hang in the OnIdle... we'll have mutliple chances to fill in the blanks.
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
		if (UnisonCanAccessSharedMemory() && tryShmLock) {

			// register this tool with the test program
			EV_CURTP->Register();

			SetSyncState(EV_CURTP->GetState());

			m_init_launch = false;
			m_pProgramControl = EV_CURTP->GetProgramControlPtr();

			string buildString = Cosmos::FileUtil::getTargetName();
			SetTitle(wxString::Format("SMC+ : %s ( %s )", buildString.c_str(), tr_sp->tester_name));

			::wxBeginBusyCursor();
			if(SmcRoleManager::getInstance().GetDiagRole()!=UDS::ROLE_UNDEFINED)
				SetUserRole();
		}
		else {
			wxLogMessage( wxT("System is busy. Waiting to load objects"));
		}
	}

//  DoInternalTesting();

	event.Skip();
}
#endif

//=======================================================================================
void SmcMainFrame::InitImages()
{
    int i = 0;

    m_pTskTreeImageList = new wxImageList(22, 16, true);
    m_pTskTreeImageListWBox = new wxImageList(26, 16, true);
    m_pSessionTskTreeImageList = new wxImageList(26, 16, true);
    for(i = 0;   i < IMGID_MAX;   ++i)
    {
        m_pTskTreeImageList->Add(GetTreeImage(i));
        m_pTskTreeImageListWBox->Add(GetTreeImageWBox(i));
        m_pSessionTskTreeImageList->Add(GetSessionTreeImage(i));
    }

    m_p16x16ImageList = new wxImageList(16, 16, true);
    for(i = 0;   i < IMG16_MAX;   ++i)
        m_p16x16ImageList->Add(GetImg16x16(i));
}


void SmcMainFrame::CreateGUI(wxConfigBase* pCfg)
{
    wxWindow* pParent = this;

////
    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    pParent->SetSizer(itemBoxSizer2);

    wxPanel* itemPanel3 = new wxPanel( pParent, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxTAB_TRAVERSAL );
    itemBoxSizer2->Add(itemPanel3, 0, +wxGROW|wxALL, 5);

    wxBoxSizer* itemBoxSizer4 = new wxBoxSizer(wxHORIZONTAL);
    itemPanel3->SetSizer(itemBoxSizer4);

    wxStaticText* itemStaticText5 = new wxStaticText( itemPanel3, wxID_ANY, _("Datalog"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer4->Add(itemStaticText5, 0, +wxALIGN_CENTER_VERTICAL|wxADJUST_MINSIZE, 0);

    wxArrayString itemChoice6Strings;
    itemChoice6Strings.Add("Off");
    itemChoice6Strings.Add("All");
    itemChoice6Strings.Add("Fails only");
    m_ExtToolbarDlog = new wxChoice( itemPanel3, SMC::ID_EXT_TB_DLOG_FILTER, wxDefaultPosition, wxDefaultSize, itemChoice6Strings, 0 );
    itemBoxSizer4->Add(m_ExtToolbarDlog, 0, wxALIGN_CENTER_VERTICAL, 0);

    itemBoxSizer4->Add(5, 5, 0, wxALIGN_CENTER_VERTICAL, 0);

    wxStaticText* itemStaticText8 = new wxStaticText( itemPanel3, wxID_ANY, _("Loops"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer4->Add(itemStaticText8, 0, +wxALIGN_CENTER_VERTICAL|wxADJUST_MINSIZE, 0);

    wxArrayString itemChoice9Strings;
    itemChoice9Strings.Add("Off");
    itemChoice9Strings.Add("Number");
    itemChoice9Strings.Add("Infinite");
    m_ExtToolbarLoops = new wxChoice( itemPanel3, SMC::ID_EXT_TB_LOOP_CTRL, wxDefaultPosition, wxDefaultSize, itemChoice9Strings, 0 );
    itemBoxSizer4->Add(m_ExtToolbarLoops, 0, wxALIGN_CENTER_VERTICAL, 0);
////
    m_pSplitter = new wxSplitterWindow(pParent, SMC::ID_FRM_VSPLITTER, wxDefaultPosition, wxDefaultSize, wxSP_LIVE_UPDATE | wxCLIP_CHILDREN);
    m_pSplitter->SetMinimumPaneSize(20);
    itemBoxSizer2->Add(m_pSplitter, 1, +wxGROW|wxALL, 5);

    wxString strPath;
    if(pCfg)
    {
        strPath = pCfg->GetPath();

        // Read ContinueOnError settings needed by child windows. Normally it is loaded later for unknown reason.
        signed int lContinueOnError = 0;
        pCfg->Read("/Preferences/ContinueOnError", &lContinueOnError, (signed int)Preferences::GetContOnErrorCB());
        Preferences::SetContOnErrorCB(lContinueOnError == 0 ? false : true);
    }


    if(pCfg)
        pCfg->SetPath(strPath);
    m_pTaskTreeCtrl = new SmcTasksSessionTreeCtrl(m_pSplitter, SMC::ID_FRM_TASKTREE, wxDefaultPosition, wxSize(360, 300), pCfg);

    if(pCfg)
        pCfg->SetPath(strPath);
    m_pDetailedWnd = new SmcSVDetailedWnd(m_pSplitter, -1, wxDefaultSize, pCfg);

    m_bIsDetailedMode = true;
    m_pSplitter->SplitVertically(m_pTaskTreeCtrl, m_pDetailedWnd, m_pTaskTreeCtrl->GetColumnWidth(0));

    wxCommandEvent evtDummy;
    OnChangeSummaryMode(evtDummy);
}


void SmcMainFrame::InitMenu()
{
    // Create menu bars
    wxMenu* mnuFile = new wxMenu("", wxMENU_TEAROFF);
    wxMenu* mnuEdit = new wxMenu("", wxMENU_TEAROFF);
    wxMenu* mnuView = new wxMenu("", wxMENU_TEAROFF);
    //wxMenu* mnuOpt  = new wxMenu("", wxMENU_TEAROFF);
    m_mnuRun  = new wxMenu("", wxMENU_TEAROFF);
    m_mnuActions  = new wxMenu("", wxMENU_TEAROFF);
    wxMenu* mnuTools  = new wxMenu("", wxMENU_TEAROFF);
    //wxMenu* mnuHelp = new wxMenu("", wxMENU_TEAROFF);

    // File
    //------
    mnuFile->AppendCheckItem(SMC::mnuFile_SelectTasks, "Add/Remove &Tasks to run", "Shows Task Selection window");
    mnuFile->AppendCheckItem(SMC::mnuFile_SelectUtilities, "Add/Remove &Utilities to run", "Add System Utilities to run");
    mnuFile->Append(SMC::mnuFile_LoadSetupList, "&Load Setup List", "Restore saved tasks selection from a file");
    mnuFile->Append(SMC::mnuFile_AddSetupList, "&Add Setup List", "Add saved tasks from a file to current selection");
    //mnuFile->Append(SMC::mnu_FileSave, "&Save", "Save current task selection");
    mnuFile->Append(SMC::mnuFile_SaveSetupList, "&Save Setup List As...", "Save current task selection to a file");
    mnuFile->Append(SMC::mnuFile_SaveSummary, "Save Summary...", "Save summary currently apeearin in the main window to a file");

	mnuFile->AppendSeparator();
    mnuFile->Append(SMC::mnuFile_CloseStdfFile, "&Close STDF files", "Close all opened STDF files");
    mnuFile->Append(SMC::mnuFile_ResetAllPins, "Reset all &pins", "Reset all selected pin subsets to \"all\"");

	mnuFile->AppendSeparator();
//    mnuFile->Append(SMC::mnuFile_ChangeRole, "Change &Role", "Change current operator's Role");
//
//
    wxMenu* subMnuRoles = new wxMenu("");
    mnuFile->AppendSubMenu(subMnuRoles, "Change &Role", "Change current operator's Role");

    mnuFile->AppendSeparator();

    if (getenv("START_FROM_START_DIAG")) {
        mnuFile->Append(SMC::mnuFile_RestartDiagSession, "&Restart tester", "Restart diagnostic session");
    }

    mnuFile->Append(SMC::mnuFile_Quit, "E&xit\tAlt-X", "Quit this program");

    // Edit
    //------
    //mnuEdit->Append(SMC::mnuEdit_CharParams, "&Characterisation parameters", "Show characterisation parameters edit dialog");
    //mnuEdit->Append(SMC::mnuEdit_Preferences, "&Preferences", "Edit preferences");
    //mnuEdit->Append(SMC::mnuEdit_Pins, "&Pins", "Show pin selection dialog");
    mnuEdit->AppendCheckItem(SMC::mnuView_Filter, "&Filter...", "Set global filter for tasks");
    mnuEdit->Append(SMC::mnuView_Options, "&Instrument Specific Options...", "Edit Instrument Specific Options");
	mnuEdit->Append(SMC::mnuEdit_RestoreDefaults, "&Restore Defaults", "Restore defaults state");
    mnuEdit->Append(SMC::mnuView_Preferences, "&Preferences...", "Edit preferences");

    // View
    //------
    mnuView->AppendCheckItem(SMC::mnuView_Detailed, "&Detailed", "Switch to detailed view mode");
//    mnuView->AppendCheckItem(SMC::mnuView_ShowPdbData, "Show saved data", "Show data from previous run");
    mnuView->AppendSeparator();

    mnuView->AppendCheckItem(SMC::mnuView_PopupDlgProperties, "&Properties", "Show/Hide task properties");
    mnuView->AppendSeparator();


    wxMenu* subMnuDatalog = new wxMenu("");
    subMnuDatalog->AppendRadioItem(SMC::mnuDatalog_Off, "&Off", "");
    subMnuDatalog->AppendRadioItem(SMC::mnuDatalog_All, "&All", "");
    subMnuDatalog->AppendRadioItem(SMC::mnuDatalog_FailsOnly, "&Fails only", "");

    mnuView->AppendSubMenu(subMnuDatalog, "Data&log", "Datalog settings");

    //mnuOpt->Append(mnu_Opt_Options, "&Options", "Edit options");

    // Run
    //------
    m_mnuRun->Append(SMC::mnuRun_Start, "&Start", "Run all tasks");
    m_mnuRun->Append(SMC::mnuRun_Stop,  "S&top",  "Stop session after current task finishes");
    m_mitPause = m_mnuRun->Append(SMC::mnuRun_Pause, "&Pause", "Pause session after current task");
	m_posPause = m_mnuRun->GetMenuItemCount();
    m_mitResume = m_mnuRun->Append(SMC::mnuRun_Resume, "Resu&me", "Resume paused session");
    m_mnuRun->Append(SMC::mnuRun_Reset, "&Reset", "Stop session immediately");
    m_mnuRun->AppendSeparator();
    m_mnuRun->Remove(SMC::mnuRun_Resume);

    wxMenu* subMnuLoops = new wxMenu("");
    subMnuLoops->AppendCheckItem(SMC::mnuRun_SetLoopsOff, "Off", "");
    subMnuLoops->AppendCheckItem(SMC::mnuRun_SetLoopsNmb, "Set number", "");
    subMnuLoops->AppendCheckItem(SMC::mnuRun_SetLoopsInf, "Infinite", "");
    m_mnuRun->AppendSubMenu(subMnuLoops, "&Loops", "Set loops...");

//  m_mnuRun->AppendSeparator();
//  m_mnuRun->Append(SMC::mnuRun_Options, "&Options...", "Choose running options");

    //mnuHelp->Append(SMC::mnuHelp_General, "System Maintenance Controller &Help", "General help for System Maintenance Controller");
    //mnuHelp->AppendSeparator();
    //mnuHelp->Append(SMC::mnu_HelpAbout, "&About...\tCtrl-A", "Show about dialog");

    // Tools
    //------
    mnuTools->Append(SMC::mnuTools_BreakPoint, "&BreakPoint", "Launch BreakPoint tool");
    mnuTools->Append(SMC::mnuTools_Examinator, "&Examinator", "Launch Examinator tool");
    mnuTools->Append(SMC::mnuTools_Gdt, "&GraphicalDebugTool", "Launch Graphical Debug tool");
    mnuTools->Append(SMC::mnuTools_Xterm, "&XTerm", "Launch XTerm");
    mnuTools->Append(SMC::mnuView_Dataviewer, "&Dataviewer", "Show dataviewer");
    if (wxFile::Exists(m_rfCalManagerLocation.c_str()))
        mnuTools->Append(SMC::mnuView_RFCalfileManager, "&RF Calfile Manager", "RF Calfile Manager");


    // Now append the freshly created menu to the menu bar...
    wxMenuBar *menuBar = new wxMenuBar();
    menuBar->Append(mnuFile, "&File");
    menuBar->Append(mnuEdit, "&Edit");
    menuBar->Append(mnuView, "&View");
    //menuBar->Append(mnuOpt,  "&Options");
    menuBar->Append(m_mnuRun,  "&Run");
    menuBar->Append(m_mnuActions,  "&Actions");
    menuBar->Append(mnuTools,  "&Tools");
    //menuBar->Append(mnuHelp, "&Help");

    // ... and attach this menu bar to the frame
    SetMenuBar(menuBar);

    // Actions
    //---------
    LoadActions();
}

void SmcMainFrame::AppendRolesMenu()
{
    wxMenu* file_menu = GetMenuBar()->GetMenu(GetMenuBar()->FindMenu("File"));
    wxMenu* roles_menu = file_menu->FindItem(file_menu->FindItem("Change &Role"))->GetSubMenu();

    if (SmcRoleManager::getInstance().IsRoleLicensed(SMC::mnuRoleEngDev - SMC::mnuRolePMUser))
        roles_menu->Append(SMC::mnuRoleEngDev, "&EngDev", "");

    if (SmcRoleManager::getInstance().IsRoleLicensed(SMC::mnuRoleBoardUser - SMC::mnuRolePMUser))
        roles_menu->Append(SMC::mnuRoleBoardUser, "&BoardUser", "");

    if (SmcRoleManager::getInstance().IsRoleLicensed(SMC::mnuRoleExtSysUser - SMC::mnuRolePMUser))
        roles_menu->Append(SMC::mnuRoleExtSysUser, "E&xtSysUser", "");

    if (SmcRoleManager::getInstance().IsRoleLicensed(SMC::mnuRoleSysUser - SMC::mnuRolePMUser))
        roles_menu->Append(SMC::mnuRoleSysUser, "&SysUser", "");

    if (SmcRoleManager::getInstance().IsRoleLicensed(SMC::mnuRolePMUser - SMC::mnuRolePMUser))
        roles_menu->Append(SMC::mnuRolePMUser, "&PmUser", "");
}

//wxBitmap GetTBDicon();
wxBitmap GetToolbarImg(unsigned int index);
static const int gc_pauseBtnOffset = 6;

void SmcMainFrame::InitToolBar()
{
    wxToolBar* pToolBar = CreateToolBar(+wxNO_BORDER | wxTB_HORIZONTAL | wxTB_TEXT);

    wxBitmap bmp = GetToolbarImg(SMC::mnuFile_SelectTasks);
    pToolBar->AddCheckTool(SMC::mnuFile_SelectTasks, "Tasks", bmp, bmp, "Shows Task Selection window");

    bmp = GetToolbarImg(SMC::mnuFile_SelectUtilities);
    pToolBar->AddCheckTool(SMC::mnuFile_SelectUtilities, "Utilities", bmp, bmp, "Shows SystemUtilities window");

    pToolBar->AddTool(SMC::mnuEdit_RestoreDefaults, "Restore", GetToolbarImg(SMC::mnuEdit_RestoreDefaults), "Restore defaults state");
    pToolBar->AddSeparator();
    pToolBar->AddTool(SMC::mnuRun_Start, "Start", GetToolbarImg(SMC::mnuRun_Start), "Run all tasks");
    pToolBar->AddTool(SMC::mnuRun_Stop,  "Stop", GetToolbarImg(SMC::mnuRun_Stop),  "Stop session after current task finishes");

    // Please update 'gc_pauseBtnOffset' above with the position of 'Pause'/'Resume' button when inserting/deleting buttons.
    bmp = GetToolbarImg(SMC::mnuRun_Resume);
    pToolBar->AddCheckTool(SMC::mnuRun_Resume, "Resume", bmp, bmp, "Resume paused session");
    pToolBar->AddTool(SMC::mnuRun_Pause, " Pause  ", GetToolbarImg(SMC::mnuRun_Pause), "Pause session after current task");

    pToolBar->AddTool(SMC::mnuRun_Reset,  "Reset", GetToolbarImg(SMC::mnuRun_Reset),  "Stop session immediately");

    m_pBtnPauseResume = pToolBar->RemoveTool(SMC::mnuRun_Resume);

    pToolBar->AddSeparator();
    bmp = GetToolbarImg(SMC::mnuView_Detailed);
    pToolBar->AddCheckTool(SMC::mnuView_Detailed, "Detailed", bmp, bmp, "Switch to detailed view mode");

//    bmp = GetToolbarImg(SMC::mnuView_ShowPdbData);
//    pToolBar->AddCheckTool(SMC::mnuView_ShowPdbData, "Show saved data", bmp, bmp, "Show data from previous run");

    bmp = GetToolbarImg(SMC::mnuView_PopupDlgProperties);
    pToolBar->AddCheckTool(SMC::mnuView_PopupDlgProperties, "Properties", bmp, bmp, "Show/Hide task properties");

    pToolBar->AddSeparator();

    bmp = GetToolbarImg(SMC::mnuView_Filter);
    pToolBar->AddCheckTool(SMC::mnuView_Filter, "Filter", bmp, bmp, "Set global filter for tasks");
    //pToolBar->SetToolPacking(50);
    //pToolBar->SetToolSeparation(30);

    pToolBar->Realize();
}


void SmcMainFrame::InitStatusBar()
{
    m_pStatusBar = CreateStatusBar(4);

    int arrWidths[5] = { -1, 150, 450, 120, };
    m_pStatusBar->SetStatusWidths(4, arrWidths);

    m_pStatusBar->SetStatusText("", SMC_SBF_FRAME);
    m_pStatusBar->SetStatusText("", SMC_SBF_MESSAGE);
    m_pStatusBar->SetStatusText("", SMC_SBF_LOOP);
}


void SmcMainFrame::LoadActions()
{
    assert(m_mnuActions);

    int i;
    for (i = m_mnuActions->GetMenuItemCount() - 1; i >= 0; --i)
    {
        m_mnuActions->Delete(SMC::mnuAction_Start + i);
    }
    if (!SmcRoleManager::getInstance().IsFeatureAllowed(eActionsMenu))
    {
        GetMenuBar()->EnableTop(GetMenuBar()->FindMenu("Actions"), false);
        return;
    }
    else
        GetMenuBar()->EnableTop(GetMenuBar()->FindMenu("Actions"), true);

    SharedMemory::lock shmLock;
    UDS::UTL_UDSGlobalTaskList* pGlobalTaskList = EV_CURTP->GetUDSGlobalTaskList();
    if(pGlobalTaskList)
    {
        int iNmCustomActions = pGlobalTaskList->GetNumberOfCustomActions();
        for (i = 0; i < iNmCustomActions; ++i)
        {
            m_mnuActions->Append(SMC::mnuAction_Start + i, pGlobalTaskList->GetCustomActionName(i));
        }
    }
    if (m_mnuActions->GetMenuItemCount() == 0)
        GetMenuBar()->EnableTop(GetMenuBar()->FindMenu("Actions"), false);
    else
        GetMenuBar()->EnableTop(GetMenuBar()->FindMenu("Actions"), true);
}

void SmcMainFrame::OnCustomActionMenu(wxCommandEvent& event)
{
    int iMenuNdx = event.GetId() - SMC::mnuAction_Start;
    ExecCustomAction(iMenuNdx);
}

void SmcMainFrame::OnCustomActionMenuUi(wxUpdateUIEvent& event)
{
    if (SmcRoleManager::getInstance().IsFeatureAllowed(eActionsMenu) && !IsTesterBusy())
        event.Enable(true);
    else
        event.Enable(false);
}

#ifdef UNUSED_SMC_CODE
void SmcMainFrame::CreateSimulationData()
{

    wxTreeItemId idRoot = m_pTaskTreeCtrl->AddRoot("Selected Tasks");
    m_pTaskTreeCtrl->SetItemText(idRoot, 1, "54");
    m_pTaskTreeCtrl->SetItemText(idRoot, 2, "9");
    m_pTaskTreeCtrl->SetItemText(idRoot, 4, "1.3");
    m_pTaskTreeCtrl->SetItemImage(idRoot, IMGID_EXP_FAIL, wxTreeItemIcon_Normal);
//    m_pTaskTreeCtrl->SetItemBold(idRoot, true);
    wxTreeItemId idDpsTasks = m_pTaskTreeCtrl->AppendItem(idRoot, "DPS Tasks");
    m_pTaskTreeCtrl->SetItemText(idDpsTasks, 1, "54");
    m_pTaskTreeCtrl->SetItemText(idDpsTasks, 2, "9");
    m_pTaskTreeCtrl->SetItemText(idDpsTasks, 4, "1.3");
    m_pTaskTreeCtrl->SetItemText(idDpsTasks, 5, "DPS");
    m_pTaskTreeCtrl->SetItemImage(idDpsTasks, IMGID_EXP_FAIL, wxTreeItemIcon_Normal);

    wxTreeItemId idDpsTasksCals = m_pTaskTreeCtrl->AppendItem(idDpsTasks, "DPS Calibrations");
    m_pTaskTreeCtrl->SetItemImage(idDpsTasksCals, IMGID_EXP_FAIL, wxTreeItemIcon_Normal);
//    m_pTaskTreeCtrl->SetItemBold(idDpsTasksCals, true);
    m_pTaskTreeCtrl->SetItemText(idDpsTasksCals, 1, "24");
    m_pTaskTreeCtrl->SetItemText(idDpsTasksCals, 2, "0");
    m_pTaskTreeCtrl->SetItemText(idDpsTasksCals, 4, "0.8");
    m_pTaskTreeCtrl->SetItemText(idDpsTasksCals, 5, "DPS");

    wxTreeItemId idDpsTasksVrfs = m_pTaskTreeCtrl->AppendItem(idDpsTasks, "DPS Verifications");
    m_pTaskTreeCtrl->SetItemImage(idDpsTasksVrfs, IMGID_FAILED, wxTreeItemIcon_Normal);
//    m_pTaskTreeCtrl->SetItemBold(idDpsTasksVrfs, true);
    m_pTaskTreeCtrl->SetItemText(idDpsTasksVrfs, 1, "18");
    m_pTaskTreeCtrl->SetItemText(idDpsTasksVrfs, 2, "3");
    m_pTaskTreeCtrl->SetItemText(idDpsTasksVrfs, 4, "0.3");
    m_pTaskTreeCtrl->SetItemText(idDpsTasksVrfs, 5, "DPS");

    wxTreeItemId idDpsTasksChkrs = m_pTaskTreeCtrl->AppendItem(idDpsTasks, "DPS Checkers");
    m_pTaskTreeCtrl->SetItemImage(idDpsTasksChkrs, IMGID_FAILED, wxTreeItemIcon_Normal);
//    m_pTaskTreeCtrl->SetItemBold(idDpsTasksChkrs, false);
    m_pTaskTreeCtrl->SetItemText(idDpsTasksChkrs, 1, "12");
    m_pTaskTreeCtrl->SetItemText(idDpsTasksChkrs, 2, "6");
    m_pTaskTreeCtrl->SetItemText(idDpsTasksChkrs, 4, "0.2");
    m_pTaskTreeCtrl->SetItemText(idDpsTasksChkrs, 5, "DPS");

    wxTreeItemId idDpsChkrVForse = m_pTaskTreeCtrl->AppendItem(idDpsTasksChkrs, "Read FPGA Version");
    m_pTaskTreeCtrl->SetItemImage(idDpsChkrVForse, IMGID_FAILED, wxTreeItemIcon_Normal);
//    m_pTaskTreeCtrl->SetItemBold(idDpsChkrVForse, false);
    m_pTaskTreeCtrl->SetItemText(idDpsChkrVForse, 1, "6");
    m_pTaskTreeCtrl->SetItemText(idDpsChkrVForse, 2, "0");
    m_pTaskTreeCtrl->SetItemText(idDpsChkrVForse, 3, "2010 09-23 18:49");
    m_pTaskTreeCtrl->SetItemText(idDpsChkrVForse, 4, "0.1");
    m_pTaskTreeCtrl->SetItemText(idDpsChkrVForse, 5, "DPS");
    wxTreeItemId idDpsChkrVMeas = m_pTaskTreeCtrl->AppendItem(idDpsTasksChkrs, "Check Dps16 Memory");
    m_pTaskTreeCtrl->SetItemText(idDpsChkrVMeas, 1, "6");
    m_pTaskTreeCtrl->SetItemText(idDpsChkrVMeas, 2, "6");
    m_pTaskTreeCtrl->SetItemText(idDpsChkrVMeas, 3, "2010 09-23 18:50");
    m_pTaskTreeCtrl->SetItemText(idDpsChkrVMeas, 4, "0.1");
    m_pTaskTreeCtrl->SetItemText(idDpsChkrVMeas, 5, "DPS");
    m_pTaskTreeCtrl->SetItemImage(idDpsChkrVMeas, IMGID_FAILED, wxTreeItemIcon_Normal);
//    m_pTaskTreeCtrl->SetItemBold(idDpsChkrVMeas, false);

    wxTreeItemId idDpsCal1 = m_pTaskTreeCtrl->AppendItem(idDpsTasksCals, "Set Dps16 Calibration Values to Default");
    m_pTaskTreeCtrl->SetItemImage(idDpsCal1, IMGID_PASSED, wxTreeItemIcon_Normal);
//    m_pTaskTreeCtrl->SetItemBold(idDpsCal1, false);
    m_pTaskTreeCtrl->SetItemText(idDpsCal1, 1, "6");
    m_pTaskTreeCtrl->SetItemText(idDpsCal1, 2, "0");
    m_pTaskTreeCtrl->SetItemText(idDpsCal1, 3, "2010 09-23 17:32");
    m_pTaskTreeCtrl->SetItemText(idDpsCal1, 4, "0.1");
    m_pTaskTreeCtrl->SetItemText(idDpsCal1, 5, "DPS");
    wxTreeItemId idDpsCal2 = m_pTaskTreeCtrl->AppendItem(idDpsTasksCals, "Measure Dps16 Ref Voltages and Resistors");
    m_pTaskTreeCtrl->SetItemImage(idDpsCal2, IMGID_FAILED, wxTreeItemIcon_Normal);
//    m_pTaskTreeCtrl->SetItemBold(idDpsCal2, false);
    m_pTaskTreeCtrl->SetItemText(idDpsCal2, 1, "6");
    m_pTaskTreeCtrl->SetItemText(idDpsCal2, 2, "3");
    m_pTaskTreeCtrl->SetItemText(idDpsCal2, 3, "2010 09-23 17:32");
    m_pTaskTreeCtrl->SetItemText(idDpsCal2, 4, "0.2");
    m_pTaskTreeCtrl->SetItemText(idDpsCal2, 5, "DPS");
    wxTreeItemId idDpsCal3 = m_pTaskTreeCtrl->AppendItem(idDpsTasksCals, "Calibrate Dps16 ADC");
    m_pTaskTreeCtrl->SetItemImage(idDpsCal3, IMGID_PASSED, wxTreeItemIcon_Normal);
//    m_pTaskTreeCtrl->SetItemBold(idDpsCal3, false);
    m_pTaskTreeCtrl->SetItemText(idDpsCal3, 1, "6");
    m_pTaskTreeCtrl->SetItemText(idDpsCal3, 2, "0");
    m_pTaskTreeCtrl->SetItemText(idDpsCal3, 3, "2010 09-23 17:33");
    m_pTaskTreeCtrl->SetItemText(idDpsCal3, 4, "0.2");
    m_pTaskTreeCtrl->SetItemText(idDpsCal3, 5, "DPS");
//    wxTreeItemId idDpsCal4 = m_pTaskTreeCtrl->AppendItem(idDpsTasksCals, "DPS16.CAL.Calibrate_Dps16_Force_Voltage");
//    m_pTaskTreeCtrl->SetItemImage(idDpsCal4, IMGID_NONE, wxTreeItemIcon_Normal);
//    m_pTaskTreeCtrl->SetItemBold(idDpsCal4, true);
//    m_pTaskTreeCtrl->SetItemText(idDpsCal4, 1, "2010 09-23 17:34");
//    m_pTaskTreeCtrl->SetItemText(idDpsCal4, 2, "0.3");
//    wxTreeItemId idDpsCal5 = m_pTaskTreeCtrl->AppendItem(idDpsTasksCals, "Calibrate Dps16 Current Measure");
//    m_pTaskTreeCtrl->SetItemImage(idDpsCal5, IMGID_EXP, wxTreeItemIcon_Normal);
//    m_pTaskTreeCtrl->SetItemBold(idDpsCal5, true);
//    m_pTaskTreeCtrl->SetItemText(idDpsCal5, 1, "2010 09-23 17:34");
//    m_pTaskTreeCtrl->SetItemText(idDpsCal5, 2, "0.1");
    wxTreeItemId idDpsCal6 = m_pTaskTreeCtrl->AppendItem(idDpsTasksCals, "Calibrate Dps16 Current Limit");
    m_pTaskTreeCtrl->SetItemImage(idDpsCal6, IMGID_EXPCAL, wxTreeItemIcon_Normal);
//    m_pTaskTreeCtrl->SetItemBold(idDpsCal6, false);
    m_pTaskTreeCtrl->SetItemText(idDpsCal6, 1, "6");
    m_pTaskTreeCtrl->SetItemText(idDpsCal6, 2, "0");
    m_pTaskTreeCtrl->SetItemText(idDpsCal6, 3, "2010 09-23 18:34");
    m_pTaskTreeCtrl->SetItemText(idDpsCal6, 4, "0.3");
    m_pTaskTreeCtrl->SetItemText(idDpsCal6, 5, "DPS");

    wxTreeItemId idDpsVrf1  = m_pTaskTreeCtrl->AppendItem(idDpsTasksVrfs, "Verify the Dps16 ADC");
    m_pTaskTreeCtrl->SetItemImage(idDpsVrf1, IMGID_NONE, wxTreeItemIcon_Normal);
    m_pTaskTreeCtrl->SetItemText(idDpsVrf1, 1, "6");
    m_pTaskTreeCtrl->SetItemText(idDpsVrf1, 2, "0");
    m_pTaskTreeCtrl->SetItemText(idDpsVrf1, 3, "2010 09-23 18:44");
    m_pTaskTreeCtrl->SetItemText(idDpsVrf1, 4, "0.1");
    m_pTaskTreeCtrl->SetItemText(idDpsVrf1, 5, "DPS");
    wxTreeItemId idDpsVrf2  = m_pTaskTreeCtrl->AppendItem(idDpsTasksVrfs, "Verify Dps16 Force Voltage");
    m_pTaskTreeCtrl->SetItemImage(idDpsVrf2, IMGID_FAILED, wxTreeItemIcon_Normal);
    m_pTaskTreeCtrl->SetItemText(idDpsVrf2, 1, "6");
    m_pTaskTreeCtrl->SetItemText(idDpsVrf2, 2, "3");
    m_pTaskTreeCtrl->SetItemText(idDpsVrf2, 3, "2010 09-23 18:44");
    m_pTaskTreeCtrl->SetItemText(idDpsVrf2, 4, "0.1");
    m_pTaskTreeCtrl->SetItemText(idDpsVrf2, 5, "DPS");
    wxTreeItemId idDpsVrf3  = m_pTaskTreeCtrl->AppendItem(idDpsTasksVrfs, "Verify Dps16 Measure Current");
    m_pTaskTreeCtrl->SetItemImage(idDpsVrf3, IMGID_ABORT, wxTreeItemIcon_Normal);
    m_pTaskTreeCtrl->SetItemText(idDpsVrf3, 1, "6");
    m_pTaskTreeCtrl->SetItemText(idDpsVrf3, 2, "0");
    m_pTaskTreeCtrl->SetItemText(idDpsVrf3, 3, "2010 09-23 18:45");
    m_pTaskTreeCtrl->SetItemText(idDpsVrf3, 4, "0.1");
    m_pTaskTreeCtrl->SetItemText(idDpsVrf3, 5, "DPS");

    wxTreeItemId idUtility = m_pTaskTreeCtrl->AppendItem(idRoot, "System Utilities");
    m_pTaskTreeCtrl->SetItemImage(idUtility, IMGID_NONE, wxTreeItemIcon_Normal);

    wxTreeItemId idUtlFanChk = m_pTaskTreeCtrl->AppendItem(idUtility, "Fan Check");
    m_pTaskTreeCtrl->SetItemImage(idUtlFanChk, IMGID_NONE, wxTreeItemIcon_Normal);

//    m_pTaskTreeCtrl->SetColumnShown(1, false);
//    m_pTaskTreeCtrl->SetColumnShown(2, false);
//    m_pTaskTreeCtrl->SetColumnShown(3, false);
//    m_pTaskTreeCtrl->SetColumnShown(4, false);
//    m_pTaskTreeCtrl->SetColumnShown(5, false);

    m_pTaskTreeCtrl->SetColumnWidth(0, 360);
    m_pTaskTreeCtrl->ExpandAll(idRoot);
}
#endif // UNUSED_SMC_CODE

void SmcMainFrame::OnSplitChanging(wxSplitterEvent& event)
{
    int sachPosition = event.GetSashPosition();
    if(sachPosition > m_posSplitrSash)
    {
        m_pTaskTreeCtrl->SetColumnWidth(0, sachPosition);
        m_posSplitrSash = sachPosition;
    }

    event.Skip();

}

void SmcMainFrame::OnSplitChanged(wxSplitterEvent& event)
{
    m_posSplitrSash = event.GetSashPosition();
    m_pTaskTreeCtrl->SetColumnWidth(0, m_posSplitrSash);

    event.Skip();

}


void SmcMainFrame::OnShowTaskSelectionWindow(wxCommandEvent& event)
{
    if(SmcRoleManager::getInstance().IsFeatureAllowed(eSelectAllTasks))
    {
        OnRestoreDefaults(event);
        // Suppress displaying message for slots with empty pin set
        // since this message is supposed to have already been displayed
        // once when SMC+ was started or role changed
            smcASSERT(SmcSlotEmptyPinSetDetector::GetInstance());
        SmcSlotEmptyPinSetDetector::GetInstance()->Reset();
    }

    SmcTaskSelWnd* pTaskSelectWnd = SmcTaskSelWnd::GetInstance();

    if(pTaskSelectWnd)
    {
            smcASSERT(pTaskSelectWnd->IsShown());
        SmcTaskSelWnd::SetNewParent(NULL);
    }
    else
    {
        SmcTaskSelWnd::SetNewParent(this);
    }
}


void SmcMainFrame::OnShowAddUtilityWindow(wxCommandEvent& event)
{
    // For PM users unselect all tasks and select all utilities
    if(SmcRoleManager::getInstance().IsFeatureAllowed(eSelectAllUtilityTasks))
    {
        m_pAttrRecords->Empty();

            smcASSERT(SmcGuiDataManager::GetInstance());
        SmcGuiDataManager::GetInstance()->UpdateTaskValidity(true);
        // SPR140735 - Just unselect all tasks. Do not select utilities.
        // SmcGuiDataManager::GetInstance()->SelectAll(true);
        SmcGuiDataManager::GetInstance()->SelectAllSlots();

        // Suppress displaying message for slots with empty pin set
        // since this message is supposed to have already been displayed
        // once when SMC+ was started or role changed
            smcASSERT(SmcSlotEmptyPinSetDetector::GetInstance());
        SmcSlotEmptyPinSetDetector::GetInstance()->Reset();

        SmcGuiDataManager::GetInstance()->SelectAllLoadboards();
        SmcTaskDef* pRoot = SmcGuiDataManager::GetInstance()->GetTasksRoot();
        if(pRoot)
        {
            pRoot->Select(false);
        }
    }

    SmcUtilitySelWnd* pUtilitySelectWnd = SmcUtilitySelWnd::GetInstance();

    if(pUtilitySelectWnd)
    {
            smcASSERT(pUtilitySelectWnd->IsShown());
        SmcUtilitySelWnd::SetNewParent(NULL);
    }
    else
    {
        wxWindow* pParent = SmcTaskSelWnd::GetInstance();
        if(pParent == NULL)
        {
            pParent = this;
        }

        SmcUtilitySelWnd::SetNewParent(pParent);
    }
}


void SmcMainFrame::OnChangeSummaryMode(wxCommandEvent& event)
{
    SetDetailedMode(!m_bIsDetailedMode);
}


void SmcMainFrame::SetDetailedMode(bool bOn)
{
    int i = 6, w, h;

    if(bOn)
    {
        if(!m_bIsDetailedMode   &&   SmcRoleManager::getInstance().IsFeatureAllowed(eSummaryPanelViewDetailed))
        {
            m_bIsDetailedMode = true;

            GetClientSize(&w, &h);
            m_pTaskTreeCtrl->SetSize(m_pTaskTreeCtrl->GetColumnWidth(0), h);

            SmcTaskDef* pTask = NULL;
            wxArrayTreeItemIds arrSelectedIDs;
            size_t nSelected = m_pTaskTreeCtrl->GetSelections(arrSelectedIDs);
            if(nSelected == 1)
            {
                    smcASSERT(arrSelectedIDs[0].IsOk());
                pTask = m_pTaskTreeCtrl->GetTaskDef(arrSelectedIDs[0]);
            }

            m_pDetailedWnd->Show(true);
            m_pDetailedWnd->Update(pTask);
            m_pSplitter->SplitVertically(m_pTaskTreeCtrl, m_pDetailedWnd, m_pTaskTreeCtrl->GetColumnWidth(0));
            m_pDetailedWnd->EnsureSplit();

            #if 0
                while(--i)
                    m_pTaskTreeCtrl->SetColumnShown(i, false);
            #endif

            SetFocusOnTree();
        }
    }
    else if(m_bIsDetailedMode)
    {
        m_bIsDetailedMode = false;

        #if 0
            while(--i)
                m_pTaskTreeCtrl->SetColumnShown(i, true);

            GetClientSize(&w, &h);
            m_pTaskTreeCtrl->SetSize(w, h);
        #endif

        m_pSplitter->Unsplit(m_pDetailedWnd);
        m_pDetailedWnd->Show(false);

        SetFocusOnTree();
    }
}


void SmcMainFrame::UI_ChangeSummaryMode(wxUpdateUIEvent& event)
{
    event.Check(m_bIsDetailedMode);
    event.Enable(SmcRoleManager::getInstance().IsFeatureAllowed(eSummaryPanelViewDetailed));
}


#ifdef UNUSED_SMC_CODE
void SmcMainFrame::OnToggleShowPdbData(wxCommandEvent& event)
{
//    SetShowingPdbData(!IsShowingPdbData());
//    if(SmcSignalManager::GetInstance())
//    {
//        SmcSignalManager::GetInstance()->SetShowPdbModeChanged();
//    }
}
#endif // UNUSED_SMC_CODE


#ifdef UNUSED_SMC_CODE
void SmcMainFrame::UI_ToggleShowPdbData(wxUpdateUIEvent& event)
{
    event.Enable(false);
//    event.Check(false); //IsShowingPdbData());
//    event.Enable(SmcRoleManager::getInstance().IsFeatureAllowed(eSummaryPanelView???));
}
#endif // UNUSED_SMC_CODE


void SmcMainFrame::UI_ShowAddUtilityWindow(wxUpdateUIEvent& event)
{
//    event.Enable(???);
    SmcUtilitySelWnd* pAddUtlWnd = SmcUtilitySelWnd::GetInstance();
    event.Check(pAddUtlWnd  &&  pAddUtlWnd->IsOn());

    bool bEnable = false;

    if(SmcRoleManager::getInstance().IsFeatureAllowed(eUtilitySelectModif)   &&   !IsTesterBusy())
    {
        SmcGuiDataManager* pDataMan = SmcGuiDataManager::GetInstance();
        if(pDataMan   &&   pDataMan->GetTasksRoot())
        {
            bEnable = pDataMan->GetTasksRoot()->HasTaskOfParticullarType(SMC::keMaskAttr_Utility, false);
        }
    }

    event.Enable(bEnable);
}


void SmcMainFrame::UI_ShowTaskSelectionWindow(wxUpdateUIEvent& event)
{
//    event.Enable(???);
    SmcTaskSelWnd* pTaskSelectWnd = SmcTaskSelWnd::GetInstance();
    event.Check(pTaskSelectWnd  &&  pTaskSelectWnd->IsOn());
    bool bEnable = ((SmcRoleManager::getInstance().IsFeatureAllowed(eTaskSelectModif)
                     ||   SmcRoleManager::getInstance().IsFeatureAllowed(eHwConfigModif))
                    &&   !IsTesterBusy());
    event.Enable(bEnable);
}


void SmcMainFrame::OnRunStart(wxCommandEvent& event)
{
#ifdef EXEC_TASK
#ifdef DEBUG_UTLRT
	std::cerr << "SmcMainFrame::OnRunStart() begin"<< std::endl;
#endif //DEBUG_UTLRT

	// Set Preferences in CAP utlrt.DCV.GUIOPTIONS.PREFERENCES.DLogUseTargetInSim
	SmcPreferencesClient::getInstance().SetDLogUseTargetInSim( Preferences::GetDLogUseTargetInSim() );

	const char* err = NULL;
    wxArrayInt arrSelectedTaskInds;

	SmcGuiDataManager* pDataManager = SmcGuiDataManager::GetInstance();
        smcASSERT(pDataManager);
    size_t nTasks = pDataManager->GetSelectedTasksIndexes(arrSelectedTaskInds);

    pDataManager->StartSession(arrSelectedTaskInds);

    wxTreeItemId idRoot = m_pTaskTreeCtrl->GetRootItem();
    if(idRoot.IsOk())
    {
        bool bUsePdb = true; //SmcMainFrame::GetInstance()->IsShowingPdbData();
        m_pTaskTreeCtrl->UpdateDataWithSubnodes(idRoot, &bUsePdb);
    }

#endif //EXEC_TASK
}

void SmcMainFrame::SessionStart(wxArrayInt& arrExecTaskInds, wxArrayInt& arrNotInitTaskInds)
{
#ifdef EXEC_TASK
#ifdef DEBUG_UTLRT
	std::cerr << "SmcMainFrame::SessionStart()"<< std::endl;
#endif //DEBUG_UTLRT

	const char* err = NULL;
	m_arrExecTaskInds = arrExecTaskInds;
	m_uiSessionTasks = arrNotInitTaskInds.GetCount();

	if (m_uiSessionTasks==0) {
		RunStart();
		return;
	}
	SmcExecNotifier::getInstance().InitializeTasks(arrNotInitTaskInds);
	m_eSmcGuiCmd = SMC_INITIALIZE_EXEC_TASK;
	m_pStatusBar->SetStatusText("Initializing task ...", SMC_SBF_MESSAGE);
#endif //EXEC_TASK
}

void SmcMainFrame::LoadTaskCharParams(int iTaskInd)
{
#ifdef EXEC_TASK
#ifdef DEBUG_UTLRT
	std::cerr << "SmcMainFrame::LoadTaskCharParams()"<< std::endl;
#endif //DEBUG_UTLRT

	if(m_eSmcGuiCmd != SMC_NC) {
		m_tmpTaskNdx = iTaskInd;
		return;
	}

	m_eSmcGuiCmd = SMC_LAOD_TASK_CHAR_PARAMS;

	if (!SmcExecNotifier::getInstance().InitializeTask(iTaskInd))
		return;

    m_tmpTaskNdx = iTaskInd;
	m_pStatusBar->SetStatusText("Initializing task ...", SMC_SBF_MESSAGE);
#endif //EXEC_TASK
}

void SmcMainFrame::UpdateTaskCharParams(int iTaskInd)
{
#ifdef EXEC_TASK
#ifdef DEBUG_UTLRT
	std::cerr << "SmcMainFrame::UpdateTaskCharParams() begin"<< std::endl;
#endif //DEBUG_UTLRT
	m_eSmcGuiCmd = SMC_UPDATE_TASK_CHAR_PARAMS;

	SmcExecNotifier::getInstance().UpdateTask(iTaskInd);
	m_pStatusBar->SetStatusText("Updating task ...", SMC_SBF_MESSAGE);

#endif //EXEC_TASK
}

void SmcMainFrame::RunStart()
{
#ifdef DEBUG_UTLRT
	std::cerr << "SmcMainFrame::RunStart() "<< std::endl;
#endif //DEBUG_UTLRT

    SmcGuiDataManager* pDataManager = SmcGuiDataManager::GetInstance();
    smcASSERT(pDataManager);

    // Get Number of Loops set information
    unsigned int uiLoops = pDataManager->GetLoopsNumber();

	m_uiSessionTasks = m_arrExecTaskInds.GetCount();

	m_eTaskSeqState = SmcTaskSequencer::getInstance().startSession(m_arrExecTaskInds, uiLoops);
	if(m_eTaskSeqState != SMC_SESSION_ENDED) {
		m_eSmcGuiCmd = SMC_RUN_TASK_SEQ;

		SmcTaskSequencer::getInstance().runTask();
		m_pStatusBar->SetStatusText("Session running...", SMC_SBF_MESSAGE);
	}
	else
		m_eSmcGuiCmd = SMC_NC;
}

void SmcMainFrame::UI_RunStart(wxUpdateUIEvent& event)
{
	wxArrayInt arrTaskInds;

	bool enable = m_eSmcGuiCmd==SMC_NC
				&& SmcGuiDataManager::GetInstance()
				&& !SmcGuiDataManager::GetInstance()->IsTaskSelectionEmpty()
				;
    event.Check(!enable);
    event.Enable(enable);
}

void SmcMainFrame::OnRunStop(wxCommandEvent& event)
{
#ifdef EXEC_TASK

#ifdef DEBUG_UTLRT
	std::cerr << "SmcMainFrame::OnRunStop() "<< std::endl;
#endif //DEBUG_UTLRT


	if(m_eSmcGuiCmd==SMC_PAUSE_TASK_SEQ)
	{
		m_eSmcGuiCmd = SMC_STOP_TASK_SEQ;
		ExecTask();
		ResumeToPause();
	}
	else
		m_eSmcGuiCmd = SMC_STOP_TASK_SEQ;
#endif //EXEC_TASK
}

void SmcMainFrame::UI_RunStop(wxUpdateUIEvent& event)
{
	bool enable = !SmcTaskSequencer::getInstance().RunningAfterStop() &&
			(( m_eSmcGuiCmd==SMC_PAUSE_TASK_SEQ && m_eTaskSeqState==SMC_TASK_SEQ_PAUSED)
			|| ( m_eTaskSeqState <= SMC_TASK_LOADED
				&& m_eSmcGuiCmd != SMC_STOP_TASK_SEQ
				&& m_eSmcGuiCmd != SMC_RESET_TASK_SEQ
				&& m_eSmcGuiCmd != SMC_PAUSE_TASK_SEQ  ));

    event.Check(!enable);
    event.Enable(enable);
}


void SmcMainFrame::OnRunReset(wxCommandEvent& event)
{
#ifdef EXEC_TASK

#ifdef DEBUG_UTLRT
	std::cerr << "SmcMainFrame::OnRunReset() "<< std::endl;
#endif //DEBUG_UTLRT

	if(m_eSmcGuiCmd != SMC_STOP_TASK_SEQ)
		OnRunStop(event);

	m_eSmcGuiCmd = SMC_RESET_TASK_SEQ;

	if (m_pProgramControl )
	{
		m_pProgramControl->clearStatus();
		if (m_pProgramControl->reset() != EVXA::OK)
		{
			wxString err(m_pProgramControl->getStatusBuffer());
			wxMessageBox(err, _T("Task run reset error:"),wxOK | wxICON_ERROR, this);
		}
	}
#endif //EXEC_TASK
}

void SmcMainFrame::UI_RunReset(wxUpdateUIEvent& event)
{
	bool enable =  !SmcTaskSequencer::getInstance().RunningAfterStop() &&
			(( m_eSmcGuiCmd==SMC_PAUSE_TASK_SEQ && m_eTaskSeqState==SMC_TASK_SEQ_PAUSED)
			|| (m_eTaskSeqState <= SMC_TASK_LOADED
				&& m_eSmcGuiCmd != SMC_RESET_TASK_SEQ
				&& m_eSmcGuiCmd != SMC_PAUSE_TASK_SEQ  ));

	event.Check(!enable);
    event.Enable(enable);
}

void SmcMainFrame::OnRunPause(wxCommandEvent& event)
{
#ifdef DEBUG_UTLRT
    std::cerr << "SmcMainFrame::OnRunPause() "<< std::endl;
#endif //DEBUG_UTLRT

    wxToolBar* pToolBar = GetToolBar();
    if(pToolBar)
    {
        wxToolBarToolBase* pTool = pToolBar->RemoveTool(SMC::mnuRun_Pause);
        pToolBar->InsertTool(gc_pauseBtnOffset, m_pBtnPauseResume);
        pToolBar->ToggleTool(SMC::mnuRun_Resume, true);
        pToolBar->EnableTool(SMC::mnuRun_Resume, false);
        m_pBtnPauseResume = pTool;
        pToolBar->Realize();
        m_mnuRun->Insert(m_posPause, m_mitResume);
        m_mnuRun->Remove(m_mitPause);
    }
    m_eSmcGuiCmd = SMC_PAUSE_TASK_SEQ;
}

void SmcMainFrame::UI_RunPause(wxUpdateUIEvent& event)
{
	bool enable =  m_eTaskSeqState <= SMC_TASK_LOADED
				&& m_eSmcGuiCmd != SMC_STOP_TASK_SEQ
				&& m_eSmcGuiCmd != SMC_RESET_TASK_SEQ
				&& m_eSmcGuiCmd != SMC_PAUSE_TASK_SEQ;

	event.Check(!enable);
    event.Enable(enable);
}

void SmcMainFrame::OnRunResume(wxCommandEvent& event)
{
#ifdef DEBUG_UTLRT
	std::cerr << "SmcMainFrame::OnRunResume() "<< std::endl;
#endif //DEBUG_UTLRT

	ResumeToPause();
	m_eSmcGuiCmd = SMC_RESUME_TASK_SEQ;
	ExecTask();
}

void SmcMainFrame::ResumeToPause()
{
    wxToolBar* pToolBar = GetToolBar();
    if(pToolBar)
    {
        wxToolBarToolBase* pTool = pToolBar->RemoveTool(SMC::mnuRun_Resume);
        if(pTool) {
#ifdef DEBUG_UTLRT
            std::cerr << "SmcMainFrame::ResumeToPause() "<< std::endl;
#endif //DEBUG_UTLRT
            pToolBar->InsertTool(gc_pauseBtnOffset, m_pBtnPauseResume);
            m_pBtnPauseResume = pTool;
            pToolBar->Realize();
			m_mnuRun->Insert(m_posPause, m_mitPause);
			m_mnuRun->Remove(m_mitResume);
        }
    }
}

void SmcMainFrame::OnInitialize(wxCommandEvent& event)
{
    #if 0
        if(!m_pDataManager)
        {
            m_pDataManager = new SmcGuiDataManager();

            m_pDataManager->LoadHwInventoryCfg();
            wxString strErrorNoHwTypeList;
            m_pDataManager->LoadTasks(&strErrorNoHwTypeList);

            wxString strErrorAttr;
            m_pDataManager->CheckMandatoryAttributes(strErrorAttr);

            bool bInconsistentTasksFound = (!strErrorNoHwTypeList.IsEmpty()  ||  !strErrorAttr.IsEmpty());

            m_pDataManager->LoadSetupList(true);
            m_pTaskTreeCtrl->InitContents();

                smcASSERT(SmcSignalManager::GetInstance());
            SmcSignalManager::GetInstance()->Register(m_pTaskTreeCtrl, smcSig_TaskSelectionChanged
                                                                       | smcSig_ActiveTasksSetChanged
                                                                       | smcSig_DetailViewTask_Changed
                                                                       | smcSig_OptionsChanged
                                                                       | smcSig_StartOfTask
                                                                       | smcSig_EndOfTask
                                                                       | smcSig_ShowPdbDataChanged
                                                                       | smcSig_LoadbrdSelChanged);

            m_pDetailedWnd->Initialize();

            if(bInconsistentTasksFound)
            {
                 wxReportDialog dlgReportError("WARNING! Inconsistent task definitions detected in XML files!", this, -1, wxDefaultPosition, wxSize(600, 300));
                 if(!strErrorNoHwTypeList.IsEmpty())
                 {
                     dlgReportError.AddText(strErrorNoHwTypeList.c_str());
                     dlgReportError.AddText("\n\n\n");
                 }
                 if(!strErrorAttr.IsEmpty())
                 {
                     dlgReportError.AddText(strErrorAttr.c_str());
                 }
                 dlgReportError.ShowModal();
            }
        }
        // CreateSimulationData();
    #endif

// TODO: Check role acceptance!
    // Launch popups
    wxCommandEvent evtDummy;
    if(m_maskChildWindows & enDetailedViewPane)
    {
        OnChangeSummaryMode(evtDummy);
    }

    if(m_maskChildWindows & enTaskSelectionWnd)
    {
        OnShowTaskSelectionWindow(evtDummy);
    }

    if(m_maskChildWindows & enUtilitySelectionWnd)
    {
        OnShowAddUtilityWindow(evtDummy);
    }

    if(m_maskChildWindows & enPropetyDialog)
    {
        OnPopupDlProp(evtDummy);
    }
}


void SmcMainFrame::OnReportBadSlotPins(wxCommandEvent& event)
{
    // Decide the parent to make sure displayed box does not go below other window
    // (based on hierarchy we are trying to keep: MainFrm > TaskSelEnd > UtilSelWnd > PropertWnd)
    wxWindow* pParent = SmcTaskPropertyDialog::GetInstance();

    if(pParent == NULL)
        pParent = SmcUtilitySelWnd::GetInstance();

    if(pParent == NULL)
        pParent = SmcTaskSelWnd::GetInstance();

    if(pParent == NULL)
        pParent = this;


    wxString* pStrError = static_cast<wxString*>(event.GetClientData());

    ::wxMessageBox(*pStrError, "Slots with empty pin sets detected", wxOK, pParent);

    delete pStrError;
}


void SmcMainFrame::OnEditInstrSpecOptions(wxCommandEvent& event)
{
    OptionsDlg dlg(this);
    dlg.ShowModal();

        smcASSERT(SmcGuiDataManager::GetInstance());
    SmcGuiDataManager::GetInstance()->UpdateFromGlobalOptions(true);
//    SmcGuiDataManager::GetInstance()->UpdateFactoryMode();
//    SmcGuiDataManager::GetInstance()->SetCharacterizationMode(PreferencesDlg::m_bCharacterizationMode);
}

void SmcMainFrame::OnEditPreferences(wxCommandEvent& event)
{
    // Save old options for which smc signal can be raised
    bool bContinueOnError = Preferences::GetContOnErrorCB();
    bool bUseOutlinedChecks = Preferences::GetUseOutlinedChecks();
    bool bDisplayAllIfTophat = Preferences::GetDisplayAllIfTophatCB();
    int  expandLevel  = GetCurrExpandSettings();
    unsigned int maskDvOldState = (Preferences::GetDvOutputToFile()  ?  0x01 : 0);
    if(Preferences::GetDvUseStdFileName())
        maskDvOldState += 0x02;
    if(Preferences::GetDvAppendToDatalogFile())
        maskDvOldState += 0x04;

    // Call preferences dialog
    PreferencesDlg dlg(this);
    dlg.ShowModal();

    SmcGuiDataManager::GetInstance()->UpdateFromGlobalOptions(true);
    // See if any signal-required preference has been changed
    unsigned int maskOptions = 0;

    if((bContinueOnError  ||  Preferences::GetContOnErrorCB())
       &&   !(bContinueOnError  &&  Preferences::GetContOnErrorCB()))
    {
        maskOptions |= smcOpt_ContinueOnError;
    }

    if((bUseOutlinedChecks  ||  Preferences::GetUseOutlinedChecks())
       &&   !(bUseOutlinedChecks  &&  Preferences::GetUseOutlinedChecks()))
    {
        maskOptions |= smcOpt_TreeImage;
    }

    if((bDisplayAllIfTophat  !=  Preferences::GetDisplayAllIfTophatCB()) )
    {
       SmcGuiDataManager::GetInstance()->SetDisplayAllIfTophatMode(Preferences::GetDisplayAllIfTophatCB(),true);
    }
    // expanding/collapsing groups of the tasks,
    // if task selection window was opened and the expanding level was changed.
    if ( SmcTaskSelWnd::GetInstance() != NULL  &&  expandLevel != GetCurrExpandSettings() )
    {
        SmcGuiDataManager* pDataManager = SmcGuiDataManager::GetInstance();
        int nLB = pDataManager->GetLoadboardsCount();
        SmcLoadboardType* pLoadboard;
        SmcTasksChoiceTreeCtrl* pTaskChTree = SmcTaskSelWnd::GetInstance()->GetTasksChoiceTreeCtrl();
        while(nLB--)
        {
            pLoadboard = pDataManager->GetLoadboard(nLB);
            if (pLoadboard->IsSelected())
            {   // a trick for task tree refreshing - loadboard is unselected and again selected.
                pLoadboard->Select(false);
                pTaskChTree->InitContents();
                SmcGuiDataManager::GetInstance()->GetTasksRoot()->UpdateDataInTaskChoiceTree(pTaskChTree, true);
                pLoadboard->Select(true);
                pTaskChTree->InitContents();
                SmcGuiDataManager::GetInstance()->GetTasksRoot()->UpdateDataInTaskChoiceTree(pTaskChTree, true);
            }
        }
    }


    // Raise smc signal if has.
    if(maskOptions)
    {
            smcASSERT(SmcSignalManager::GetInstance());
        SmcSignalManager::GetInstance()->SetOptionsChanged(maskOptions);
    }

    // Check if Dataviewer logs output to file settings were changed
    unsigned int maskDvNewState = (Preferences::GetDvOutputToFile()  ?  0x01 : 0);
    if(Preferences::GetDvUseStdFileName())
        maskDvNewState += 0x02;
    if(Preferences::GetDvAppendToDatalogFile())
        maskDvNewState += 0x04;

    wxString pathDatalogOutpFile = ::wxPathOnly(m_strDatalogOutpFile);
    if(maskDvNewState != maskDvOldState
       ||   ((maskDvNewState & 0x03) == 0x01  // Do output to file and use custom file name
             &&  0 != m_strDatalogOutpFile.CmpNoCase(Preferences::GetDvCustomFileName()))
       ||   (( maskDvNewState & 0x03) == 0x03  // Do output to file use path to standard file name
             &&  0 != pathDatalogOutpFile.CmpNoCase(Preferences::GetDvPathStdFileName())))
    {
        bool appendCBChanged  = ((maskDvOldState ^ maskDvNewState) & 0x04) ? true : false;
        UpdateDatalogOutputFileClient(appendCBChanged);
    }
}

//void SmcMainFrame::UI_Preferences(wxUpdateUIEvent& event)
//{
//    event.Enable(!IsTesterBusy());
//}

void SmcMainFrame::UI_InstrSpecOptions(wxUpdateUIEvent& event)
{
    bool bEnable = (SmcRoleManager::getInstance().IsFeatureAllowed(eFactoryMode) ||
                    SmcRoleManager::getInstance().IsFeatureAllowed(eCharacterizationMode) ) &&
                    m_InstrSpecOptionsAvailable &&
                    !IsTesterBusy();

    event.Enable(bEnable); //SmcRoleManager::getInstance().IsFeatureAllowed(eOptionsMenu));
}

void SmcMainFrame::OnMenuRole(wxCommandEvent& event)
{
//	std::cerr << "SmcMainFrame::OnMenuRole() "<< std::endl;

    // Save setup list of current role before changing
        smcASSERT(SmcGuiDataManager::GetInstance());
    SmcGuiDataManager::GetInstance()->SaveSetupList(NULL);

    SaveRoleDependentConfig();

	int iDiagRole = event.GetId()-SMC::mnuRolePMUser;
	SmcRoleManager::getInstance().SetDiagRole(iDiagRole, SMC_ROLE_MENU);
	SetUserRole();
}

void SmcMainFrame::OnDatalogOff(wxCommandEvent& event)
{
    SharedMemory::lock shmLock;
    UDS::UTL_UDSGlobalOptions *globalOptions = EV_CURTP->GetUDSGlobalOptions();
    if (globalOptions)
    {
        globalOptions->SetDlogLevel(DLOG_OFF);
    }

    // syncronize ext toolbar's dlog choice ctrl
    m_ExtToolbarDlog->SetSelection(0);
    if (SmcRoleManager::getInstance().IsFeatureAllowed(eStoreDatalogLevel))
        m_dlogLevel = DLOG_OFF;
}

void SmcMainFrame::OnDatalogAll(wxCommandEvent& event)
{
    SharedMemory::lock shmLock;
    UDS::UTL_UDSGlobalOptions *globalOptions = EV_CURTP->GetUDSGlobalOptions();
    if (globalOptions)
    {
        globalOptions->SetDlogLevel(DLOG_ON);
    }

    // syncronize ext toolbar's dlog choice ctrl
    m_ExtToolbarDlog->SetSelection(1);
    if (SmcRoleManager::getInstance().IsFeatureAllowed(eStoreDatalogLevel))
        m_dlogLevel = DLOG_ON;
}

void SmcMainFrame::OnDatalogFailsOnly(wxCommandEvent& event)
{
    SharedMemory::lock shmLock;
    UDS::UTL_UDSGlobalOptions *globalOptions = EV_CURTP->GetUDSGlobalOptions();
    if (globalOptions)
    {
        globalOptions->SetDlogLevel(DLOG_ON_FAIL);
    }

    // syncronize ext toolbar's dlog choice ctrl
    m_ExtToolbarDlog->SetSelection(2);
    if (SmcRoleManager::getInstance().IsFeatureAllowed(eStoreDatalogLevel))
        m_dlogLevel = DLOG_ON_FAIL;
}

void SmcMainFrame::UI_Datalog(wxUpdateUIEvent& event)
{
	// SPR 143420 - It is OK to turn the datalogger on and off while running or looping.
	event.Enable(true);
}


void SmcMainFrame::OnLaunchRFCalfileManager(wxCommandEvent &event)
{
    wxProcess::Open(m_rfCalManagerLocation);
}

void SmcMainFrame::OnDataviewer(wxCommandEvent&)
{
    if (m_pProgramControl == nullptr)
        return;

    m_pProgramControl->startTool(EVX_dataviewer);
}

void SmcMainFrame::OnExtToolbarDlog(wxCommandEvent& event)
{
    int iSelection = event.GetSelection();
    DlogLevel dLevel;
    if (iSelection == 0)    // Dlog Off
        dLevel = DLOG_OFF;
    else if (iSelection == 1)    // Dlog All
        dLevel = DLOG_ON;
    else if (iSelection == 2)    // Dlog Fails only
        dLevel = DLOG_ON_FAIL;

    if (SmcRoleManager::getInstance().IsFeatureAllowed(eStoreDatalogLevel))
        m_dlogLevel = dLevel;

    SetDatalogLevel(dLevel);
}


void SmcMainFrame::SetDatalogLevel(DlogLevel  dLevel)
{
    SharedMemory::lock shmLock;
    UDS::UTL_UDSGlobalOptions *globalOptions = EV_CURTP->GetUDSGlobalOptions();

    if (dLevel == DLOG_OFF)    // Dlog Off
    {
        m_ExtToolbarDlog->SetSelection(0);
        GetMenuBar()->FindItem(SMC::mnuDatalog_Off)->Check();
    }
    else if (dLevel == DLOG_ON)    // Dlog All
    {
        m_ExtToolbarDlog->SetSelection(1);
        GetMenuBar()->FindItem(SMC::mnuDatalog_All)->Check();
    }
    else if (dLevel == DLOG_ON_FAIL)    // Dlog Fails only
    {
        m_ExtToolbarDlog->SetSelection(2);
        GetMenuBar()->FindItem(SMC::mnuDatalog_FailsOnly)->Check();
    }
    if (globalOptions)
    {
        globalOptions->SetDlogLevel(dLevel);
    }
}


void SmcMainFrame::OnLaunchBreakPoint(wxCommandEvent& event)
{
        assert(m_pProgramControl);

    m_pProgramControl->startTool(EVX_break);
}

void SmcMainFrame::OnLaunchExaminator(wxCommandEvent& event)
{
    char* const arg_list[4] = {(char*)"examinator", 0, 0, 0};

    pid_t pid;

    char* file = getenv("CUSTOMER_DIR");

    char szCustomerDir[2048];

    strcpy(szCustomerDir, file);
    strcat(szCustomerDir, "/vendor/gex");

    char resolvePath[1024];
    if (realpath(szCustomerDir, resolvePath))
    {
        setenv("GEX_PATH", resolvePath, 0);
    }
    else
    {
		wxMessageBox(wxString::Format("Unable to resolve path: \n%s", szCustomerDir),
					_T("Tool start error:"),wxOK | wxICON_ERROR, this);
        return;
    }

    if (EVXA::startTool(arg_list, &pid) != EVXA::OK)
    {
		wxMessageBox(wxString::Format("Unable to start examinator tool because: \n%s", EVXA::getStatusBuffer()),
					_T("Tool start error:"),wxOK | wxICON_ERROR, this);
        EVXA::clearStatus();
    }
}

void SmcMainFrame::OnLaunchGdt(wxCommandEvent& event)
{
        assert(m_pProgramControl);

    m_pProgramControl->startTool(EVX_gdt);
}

void SmcMainFrame::OnLaunchXterm(wxCommandEvent& event)
{
    char* arg_list[4] = {(char*)"xterm", 0, 0, 0};

    pid_t pid;

    if (EVXA::startTool(arg_list, &pid) != EVXA::OK)
    {
		wxMessageBox(wxString::Format("Unable to start xterm because: \n%s", EVXA::getStatusBuffer()),
					_T("Tool start error:"),wxOK | wxICON_ERROR, this);
    }
}

void SmcMainFrame::OnRestartDiagSession(wxCommandEvent& event)
{
	((SmcApplication*)wxTheApp)->setStartDiagsCmd(wxString::Format("start_diags -t %s -r %s", tr_sp->tester_name,
                   SmcRoleManager::getInstance().m_arrRoleNames[SmcRoleManager::getInstance().GetDiagRole()]));
    // This event is a restart_tester, not a complete exit of the app.
	m_restart_tester = true;
	wxCloseEvent evtClose;
	OnClose(evtClose);
    return;
}

void SmcMainFrame::OnSetAttributesFilter(wxCommandEvent& event)
{
    SmcGuiDataManager* pSmcMan = SmcGuiDataManager::GetInstance();

    assert(pSmcMan);


#if 1   // old
        wxArrayString parrAttrNames = pSmcMan->GetAttributes();

        if (m_pAttrRecords == NULL)
        {
            m_pAttrRecords = new SmcArrayAttrRecordsPtrs;
        }
#endif

    // New implementation
    SmcArrayAttrNamePtrs arrpAttrNames;
    pSmcMan->GetAttrNamesForDialog(arrpAttrNames);


    SelectbyAttribute dlg(this, m_pAttrRecords, &arrpAttrNames);
    int usrChoice = dlg.ShowModal();
    if(usrChoice != wxID_CANCEL    &&    usrChoice != wxCANCEL)
    {
            smcASSERT(SmcGuiDataManager::GetInstance());
        SmcGuiDataManager::GetInstance()->UpdateTaskValidity(true);
    }

    // Clean up arrpAttrNames
    size_t n = arrpAttrNames.GetCount();
    while(n--)
    {
        delete arrpAttrNames[n];
    }
    arrpAttrNames.Clear();
}


void SmcMainFrame::OnAttributesFilterUi(wxUpdateUIEvent& event)
{
        event.Enable(!IsTesterBusy()   &&   SmcRoleManager::getInstance().IsFeatureAllowed(eSelectByAttribute));
    event.Check(m_pAttrRecords   &&   !m_pAttrRecords->IsEmpty());
}

void SmcMainFrame::SmcCmdDone()
{
	static const char* glbTaskLstCmds[4] = {"ExecuteTask", "Initialize", "Update", "ExecuteAction"};
#ifdef DEBUG_UTLRT
	std::cerr << "SmcMainFrame::SmcCmdDone() m_eSmcGuiCmd = "<< m_eSmcGuiCmd << std::endl;
#endif //DEBUG_UTLRT

	m_pStatusBar->SetStatusText("", SMC_SBF_MESSAGE);

	switch (m_eSmcGuiCmd) {
	case SMC_INITIALIZE_EVENT_TASK:
		SmcTaskSequencer::getInstance().setEventFlags(SmcTaskSequencer::SMC_JOB_LOAD);
		SmcTaskSequencer::getInstance().ExecEvenvTask(SmcTaskSequencer::EXEC_JOB_LOAD);
		m_eSmcGuiCmd = SMC_SET_USER_ROLE;
		return;
		break;
	case SMC_LAOD_TASK_CHAR_PARAMS:
		{
			SmcGuiDataManager* pDataManager = SmcGuiDataManager::GetInstance();
			smcASSERT(pDataManager);
			pDataManager->SetTaskInitialized(m_tmpTaskNdx);
			m_tmpTaskNdx = -1;
		}
		break;
	case SMC_INITIALIZE_EXEC_TASK:
		{
			SmcGuiDataManager* pDataManager = SmcGuiDataManager::GetInstance();
			smcASSERT(pDataManager);

			wxArrayInt arrInitTaskInds;
			SmcExecNotifier::getInstance().InitializedTasks(arrInitTaskInds);
			pDataManager->SetTasksInitialized(arrInitTaskInds);
#if 1
			RunStart();
#else
			// To find out tasks having CharParams
			SmcTesterConfig::getInstance().GlobalTaskList();
#endif
			return;
		}
		break;
	case SMC_SET_USER_ROLE:
        {
			static bool jobLoad = true;

			if(jobLoad) {
				if(!SmcTaskSequencer::getInstance().CheckEventParams())
					Quit();
				else
				{
					if(SmcRoleManager::getInstance().CheckRoleLicense())
					{
                        AppendRolesMenu();
						SmcTesterConfig::getInstance().getPinGroupNames();
						SmcTesterConfig::getInstance().dumpSlotPins();
						m_eSmcGuiCmd = SMC_INITIALIZE_EVENT_TASK;
						SmcExecNotifier::getInstance().InitializeTask(SmcTaskSequencer::getInstance().EventsNotiferTaskInd());
						jobLoad = false;
					}
					else
						Quit();
				}
			}
			else
				ResetRoleDependedData();
			return;
        }
		break;
	case SMC_UPDATE_TASK_CHAR_PARAMS:
		if(m_tmpTaskNdx != -1)
		{
			m_eSmcGuiCmd = SMC_LAOD_TASK_CHAR_PARAMS;
			SmcExecNotifier::getInstance().InitializeTask(m_tmpTaskNdx);
			m_pStatusBar->SetStatusText("Initializing task ...", SMC_SBF_MESSAGE);
			return;
		}
		break;
	case SMC_EXECUTE_CUSTOM_ACTION:
		break;
	}
	m_eSmcGuiCmd = SMC_NC;
    return;
}

void SmcMainFrame::ExecTaskDone(int iLoop, int iTaskInd, time_t taskStart, UDS::DiagStatus diagStatus, struct timeval& execTime,
								wxArrayInt arrCages)
{
#if 0
	cerr << "SmcMainFrame::ExecTaskDone() => iLoop = "<< iLoop << ", iTaskInd= "<< iTaskInd << endl;
#endif

#ifdef EXEC_TASK

#ifdef DEBUG_UTLRT
    fprintf(stderr, "Task execution time: %lds %ldus\n",execTime.tv_sec,execTime.tv_usec);
	std::cerr << "SmcMainFrame::ExecTaskDone() "<< std::endl;
#endif //DEBUG_UTLRT

	//{ TBD: Any GUI work...

#define DIAG_STATUSES 8
	static const char * DiagStatusStr[DIAG_STATUSES] =
	{
        "NO_STATUS  ",  // 0x0,  Nothing assigned yet
        "PASS       ",  // 0x1,  Task passed
        "FAIL       ",  // 0x2,  Task failed
        "DONE       ",  // 0x4,  Non test Task completed
        "RESET      ",  // 0x8,  Reset hit during task
        "INCOMPLETE ",  // 0x10, Task not run last execution
        "ERROR      ",  // 0x20, System error, driver fault, etc.
        "NEEDS_RECAL"   // 0x40  missing or outdated calibration
	};

	int i;
	for(i=0; i < DIAG_STATUSES && !(diagStatus & (1 << i)); i++);
	assert(i < DIAG_STATUSES || !diagStatus);
	i = (i==DIAG_STATUSES) ? 0 : i+1;

#ifdef DEBUG_UTLRT
	std::cerr << " DiagStatusStr = " << DiagStatusStr[i] << std::endl;
#endif //DEBUG_UTLRT

    int smcStatus[DIAG_STATUSES] =
    {
        IMGID_NONE,   //"NO_STATUS  "
        IMGID_NONE,   //"PASS       "
        IMGID_FAILED, //"FAIL       "
        IMGID_NONE,   //"DONE       "
        IMGID_ABORT,  //"RESET      "
        IMGID_NONE,   //"INCOMPLETE "
        IMGID_ABORT,  //"ERROR      "
        IMGID_EXPCAL  //"NEEDS_RECAL"
    };

        smcASSERT(0 <= i  &&  i < DIAG_STATUSES);
    SmcGuiDataManager::GetInstance()->OnEndOfTask(iTaskInd, taskStart, smcStatus[i], &execTime, iLoop, arrCages);

#if 0
	if(diagStatus == UDS::ERROR)
	{
		UTL_UDSTaskDesc* task = EV_CURTP->GetUDSGlobalTaskList()->GetTaskDesc(mcTaskSequencer::getInstance().getExecTaskInd());
		wxMessageBox(wxString::Format("The task \"%s\" \n has returned ERROR status!", task->GetExternalName()),
										_T("Task Error:"),wxOK | wxICON_ERROR, this);
	}
#endif

	unsigned int uiCurrLoop;
	wxString strLoadboatd;
	wxString strCages;
    int iCurrLbTask;
	int iTaskInd1;
	unsigned int uiLbTasks;
	SmcTaskSequencer::getInstance().getExecStatus(uiCurrLoop, strLoadboatd, strCages, uiLbTasks, iCurrLbTask, iTaskInd1);

	m_pStatusBar->SetStatusText(SessionCurrentStatus(uiCurrLoop, strLoadboatd, strCages, iCurrLbTask, uiLbTasks), SMC_SBF_LOOP);

#endif //EXEC_TASK
}

void SmcMainFrame::ExecTask()
{
#ifdef DEBUG_UTLRT
	std::cerr << "SmcMainFrame::ExecTask() "<< std::endl;
#endif //DEBUG_UTLRT

	m_eTaskSeqState = SmcTaskSequencer::getInstance().sequencing(m_eSmcGuiCmd);

	if ( m_eTaskSeqState >= SMC_SESSION_ENDED)
		SmcTaskSequencer::getInstance().ExecEvenvTask(SmcTaskSequencer::EXEC_SESSION_END);
    else
		ExecEventTaskDone();
}

void SmcMainFrame::ExecEventTaskDone()
{
	SmcGuiDataManager* pDataManager = SmcGuiDataManager::GetInstance();
	smcASSERT(pDataManager);

	// Get Number of Loops set information
	unsigned int uiLoops = pDataManager->GetLoopsNumber();

	unsigned int uiCurrLoop = SmcTaskSequencer::getInstance().getCurrLoop();

	switch (m_eTaskSeqState)
	{
	case SMC_SESSION_ENDED:
	case SMC_TASK_SEQ_STOPPED:
		{
			static const char* pchTaskSeqStates[]={"DONE", "STOPPED", "ABORTED"};
			int iAbortedTask = SmcTaskSequencer::getInstance().abortedTask();

			ResumeToPause();

//			m_pStatusBar->SetStatusText(SessionCurrentStatus(uiCurrLoop, strLoadboatd, strCages, iCurrLbTask, uiLbTasks), SMC_SBF_LOOP);
			m_eSmcGuiCmd = SMC_NC;

			/// Summary
			if(Preferences::GetSummaryToDataviwer())
			{
				m_eSmcGuiCmd = SMC_PRINT_SUMMARY_IN_DATAVIEWER;
				SmcTaskSequencer::getInstance().PrintSummaryToDataViewer(GetSummaryText().c_str());
			}

			if(Preferences::GetAutoSummaryMode() >= Preferences::ASUM_OPT_END_LOOP)
				DoAutosaveSummary(uiLoops==1 ? 0 : uiCurrLoop+1);
			///

            m_pStatusBar->SetStatusText(wxString("Session ")+
				pchTaskSeqStates[((m_eTaskSeqState!=SMC_TASK_SEQ_STOPPED && iAbortedTask!=-1) ? SMC_TASK_SEQ_ABORTED : m_eTaskSeqState)-SMC_SESSION_ENDED],
				SMC_SBF_MESSAGE);
				
			if (m_autoStartStop)
            { 
                wxCommandEvent evt_closestdf_file(wxEVT_COMMAND_MENU_SELECTED, SMC::mnuFile_CloseStdfFile);
                OnCloseStdfFiles(evt_closestdf_file);
                wxCommandEvent evt(wxEVT_COMMAND_MENU_SELECTED, SMC::mnuFile_Quit);
                GetInstance()->AddPendingEvent(evt);
            }   

			if(m_eTaskSeqState!=SMC_TASK_SEQ_STOPPED && iAbortedTask!=-1) {
				SharedMemory::lock shmLock;
				UTL_UDSTaskDesc* task = EV_CURTP->GetUDSGlobalTaskList()->GetTaskDesc(iAbortedTask);
				wxString msg = ((iAbortedTask == SmcTaskSequencer::getInstance().getExecTaskInd()) ?
									wxString::Format("\nThe task \"%s\" \n has been ABORTED!\n", task->GetInternalName()) :
									wxString::Format("\nThe \"%s\" \n is the first ABORTED task!\n", task->GetInternalName()));
				wxMessageBox(msg,_T("Task Error:"),wxOK | wxICON_ERROR, this);
			}
		}
		break;
	case SMC_TASK_SEQ_RESUMED:
	case SMC_TASK_LOADED:
		{
			//m_pStatusBar->SetStatusText(SessionCurrentStatus(uiCurrLoop, strLoadboatd, strCages, iCurrLbTask, uiLbTasks), SMC_SBF_LOOP);

			SmcTaskSequencer::getInstance().runTask();
			if(m_eTaskSeqState == SMC_TASK_SEQ_RESUMED) {
				m_pStatusBar->SetStatusText("Session running...", SMC_SBF_MESSAGE);
				m_eSmcGuiCmd = SMC_RUN_TASK_SEQ;
			}
		}
		break;
	case SMC_TASK_SEQ_PAUSED:
		GetToolBar()->EnableTool(SMC::mnuRun_Resume, true);
		m_pStatusBar->SetStatusText("Session PAUSED", SMC_SBF_MESSAGE);
		break;
	default:
		assert(false);
		break;
	}

	m_mnuRun->UpdateUI();
	return;
}

void SmcMainFrame::OnClose(wxCloseEvent& event)
{
	//fprintf(stderr,"SmcMainFrame::OnClose()\n");

	if (!ExitQuestion(event.CanVeto()))
		return;

	if(SmcExecNotifier::getInstance().currGltCommand()!=GTL_NA)
	{
		Quit(false);
		return;
	}

        smcASSERT(SmcGuiDataManager::GetInstance());
    SmcGuiDataManager::GetInstance()->SaveSetupList(NULL);

	SmcTaskSequencer::getInstance().setEventFlags(SmcTaskSequencer::SMC_JOB_UNLOAD);
	SmcTaskSequencer::getInstance().ExecEvenvTask(SmcTaskSequencer::EXEC_JOB_UNLOAD);
}

#ifdef _DBG_VERIFY_TASK_TO_TREE_CONNECTION_SAFETY
    bool g_bBypassNormalCloseSequence = true;
#endif

void SmcMainFrame::Quit(bool ask)
{
	if(ask)
		ExitQuestion(false);

	// NOTE! Do not call CloseZOrderSupport() if you happen to Veto() this event
    CloseZOrderChildren();

    SmcTaskSelWnd::SetNewParent(NULL);

    SmcSignalManager* pSignalManager = SmcSignalManager::GetInstance();
    if(pSignalManager)
    {
        pSignalManager->Unregister(m_pTaskTreeCtrl);
        pSignalManager->Unregister(m_pDetailedWnd);
    }
    m_pTaskTreeCtrl->DetachTasks();

    // Close datalog output file client (if any was created)
    SetDatalogOutputToFile(NULL, NULL);

#ifdef _DBG_VERIFY_TASK_TO_TREE_CONNECTION_SAFETY
    g_bBypassNormalCloseSequence = false;
#endif

	Destroy();
}

void SmcMainFrame::ResetRoleDependedData()
{
	m_eSmcGuiCmd = SMC_NC;

	SmcRoleManager::getInstance().SetRoleDone();
	m_pStatusBar->SetStatusText( wxString::Format("Role: %s",
						SmcRoleManager::m_arrRoleNames[SmcRoleManager::getInstance().GetDiagRole()]),
						SMC_SBF_ROLE);
#if 0
	//SmcTesterConfig::getInstance().dumpGlobalTaskList();
	SmcTesterConfig::getInstance().dumpCustomActions();
#endif

    // See if we need to close some windows
    //=====================================
    wxCommandEvent cmdEvtDummy;

    // Task Property Window
    if(SmcTaskPropertyDialog::GetInstance()
       &&   !SmcRoleManager::getInstance().IsFeatureAllowed(eViewPropertyDlg))
    {
        // Close property dialog window
         OnPopupDlProp(cmdEvtDummy);
    }

    // Utility Selection Window
    if(SmcUtilitySelWnd::GetInstance()
       &&   !SmcRoleManager::getInstance().IsFeatureAllowed(eUtilitySelectModif))
    {
        // Close Utility Selection Window
         OnShowAddUtilityWindow(cmdEvtDummy);
    }

    // Task Selection Window
    if(SmcTaskSelWnd::GetInstance()
       &&   !SmcRoleManager::getInstance().IsFeatureAllowed(eTaskSelectModif)
       &&   !SmcRoleManager::getInstance().IsFeatureAllowed(eHwConfigModif))
    {
        // Close Task Selection Window
         OnShowTaskSelectionWindow(cmdEvtDummy);
    }


    // Detailed View Window
    if(m_bIsDetailedMode   &&   !SmcRoleManager::getInstance().IsFeatureAllowed(eSummaryPanelViewDetailed))
    {
        // Close Detailed View Window
         OnChangeSummaryMode(cmdEvtDummy);
    }

    // reset characterization parameters to default values
// if (there is a selected task)
//  	SmcSVDetailCharParams*  pWndChrParams = (SmcSVDetailCharParams*)wxWindow::FindWindowById(SMC::ID_DTLVIEW_CHARPAR);
//  	assert(pWndChrParams);
//  	pWndChrParams->TaskCharParamsReady(<selected task index>);
// else
//    m_pDetailedWnd->GetSVDetailCharParamsPtr()->ClearCharParameters();

    LoadRoleDependendConfig();

    if(!m_pDataManager)
    {
        SmcHwNameDictionary::GetInstance()->Initialize();

        if (!SmcLoadBoardsConfig::getInstance().testerLoadboards())
        {
            //SmcLoadBoardsConfig::getInstance().dumpLoadboards();
            ::wxEndBusyCursor();
            Quit();
            return;
        }

        m_pDataManager = new SmcGuiDataManager();

        LoadConfiguration();
        SmcGuiDataManager::GetInstance()->SetDisplayAllIfTophatMode(Preferences::GetDisplayAllIfTophatCB(), false);

        UpdateDatalogOutputFileClient();

        m_pDataManager->LoadHwInventoryCfg();

        SmcReportManager errReportManager(NULL);

        m_pDataManager->LoadTasks();


            smcASSERT(SmcSignalManager::GetInstance());
        SmcSignalManager::GetInstance()->Register(m_pTaskTreeCtrl, smcSig_TaskSelectionChanged
                                                                   | smcSig_ActiveTasksSetChanged
                                                                   | smcSig_DetailViewTask_Changed
                                                                   | smcSig_OptionsChanged
                                                                   | smcSig_StartOfTask
                                                                   | smcSig_EndOfTask
                                                                   | smcSig_ShowPdbDataChanged
                                                                   | smcSig_LoadbrdSelChanged
                                                                   | smcSig_SlotSelectionChanged);

        SmcSignalManager::GetInstance()->Register(this, smcSig_TaskSelectionChanged);


        m_pDetailedWnd->Initialize();

        ::wxEndBusyCursor();

        if(0 < errReportManager.GetErrorsCount())
        {
            bool bUseInternalNames = SmcRoleManager::getInstance().IsFeatureAllowed(eResetRoleDependentData);
            SmcTaskReportDlg dlgReportError("WARNING! Inconsistent task definitions detected in XML files!",
                                            "Inconsistent records found in task definition XML files:\n\n",
                                            &errReportManager,
                                            bUseInternalNames,
                                            NULL, -1, wxDefaultPosition, wxSize(600, 300));
            dlgReportError.BuildGUI();
            dlgReportError.Initialize();

            dlgReportError.ShowModal();
        }

        wxCommandEvent evtInit(wxEVT_COMMAND_MENU_SELECTED, SMC::mnu_Initialize);
        AddPendingEvent(evtInit);
    }
        smcASSERT(SmcGuiDataManager::GetInstance());
        smcASSERT(m_pDataManager == SmcGuiDataManager::GetInstance());

    if (SmcRoleManager::getInstance().IsFeatureAllowed(eStoreDatalogLevel))
        SetDatalogLevel(m_dlogLevel);
    else
        SetDatalogLevel(DLOG_ON_FAIL);

    LoadActions();

    //reset Attributes

    if (m_pAttrRecords == NULL)
    {
        m_pAttrRecords = new SmcArrayAttrRecordsPtrs;
    }

    if (SmcRoleManager::getInstance().IsFeatureAllowed(eSelectByAttribute))
    {
        SmcArrayAttrNamePtrs arrpAttrNames;
        m_pDataManager->GetAttrNamesForDialog(arrpAttrNames);

        SelectbyAttribute dlg(this, m_pAttrRecords, &arrpAttrNames);
        dlg.ClearAttributes();
        dlg.LoadPerRoleAttributes();
        dlg.CopyAttrRecToClient();

        // Clean up arrpAttrNames
        size_t n = arrpAttrNames.GetCount();
        while(n--)
        {
            delete arrpAttrNames[n];
        }
        arrpAttrNames.Clear();
    }

    if (SmcRoleManager::getInstance().IsFeatureAllowed(eLoadSavedSession))
        LoadInstrAndLbSelection();

    m_pDataManager->OnUserRoleChanged();

    // check for availability of instrument specific options
    if (SmcRoleManager::getInstance().IsFeatureAllowed(eOptionsInstrumentSpecific))
    {
        OptionsDlg dlg(this);
        m_InstrSpecOptionsAvailable = dlg.AreAvailableInstrSpecOptions();
    }
    else
        m_InstrSpecOptionsAvailable = false;

    if (SmcRoleManager::getInstance().IsFeatureAllowed(eLoadSavedSession))
    {
        if(!m_strUserSetupList.IsEmpty()) {
            LoadSetupList(m_strUserSetupList, true);
            m_strUserSetupList.Empty();
        }
        else
        {
            //  TOBD: SetupList: Exclude the following line
            // when new setup list will be implemented
#if 1
            wxString setupListFileName = GetSetupListFileName();

            // for compatibility with old setuplist file
            // if "/.smcplus_setuplist.xml" exists read it and delete
            wxString setupListPath = getenv("HOME");
            wxString oldSetupListFileName;
            bool bOldSetupListFile = false;
            if (!setupListPath.IsEmpty())
            {
                oldSetupListFileName = setupListPath + m_chDefUserSetupList;
                if (access(oldSetupListFileName, F_OK) == 0)
                {
                    bOldSetupListFile = true;
                    setupListFileName = oldSetupListFileName;
                }
            }

            if (!setupListFileName.IsEmpty())
            {
                //m_pDataManager->SelectAllSlots();
                m_pDataManager->LoadSetupList(setupListFileName.c_str(), true);
            }

            if (bOldSetupListFile)
            {
                unlink(setupListFileName.c_str());
            }
#endif
        }
    }
    else
    {
        wxCommandEvent event;
        OnRestoreDefaults(event);
        // Displaying message for slots with empty pin set (if any)
            smcASSERT(SmcSlotEmptyPinSetDetector::GetInstance());
        SmcSlotEmptyPinSetDetector::GetInstance()->Check();
    }

    // Regardless of role, load the setup list specified in the "Load Saved
    // Setup" preferences tab.  This file may contain saved char parameter
    // values.
    wxString ldPrefFileName = Preferences::GetLoadPrefFileName();
    if (!ldPrefFileName.IsEmpty()) {
        // The 2nd (bool) arg here indicates whether to clear/remove
        // previously selected tasks.
        m_pDataManager->LoadSetupList(ldPrefFileName.c_str(), true);
    }
    
    
    if(m_autoStartStop)
    {
        wxCommandEvent evt(wxEVT_COMMAND_MENU_SELECTED, SMC::mnuRun_Start);
        GetInstance()->AddPendingEvent(evt);              
    }  
}

void SmcMainFrame::OnLoopsChange(wxCommandEvent& event)
{
        smcASSERT(SmcGuiDataManager::GetInstance());

    unsigned int nLoops = 1;
    switch(event.GetId())
    {
        case SMC::mnuRun_SetLoopsOff:   nLoops = 1;

                                        //syncronize extTollbar loops choice
                                        m_ExtToolbarLoops->Clear();
                                        m_ExtToolbarLoops->Append("Off");
                                        m_ExtToolbarLoops->Append("Number");
                                        m_ExtToolbarLoops->Append("Infinite");
                                        m_ExtToolbarLoops->SetSelection(0);
                                        break;

        case SMC::mnuRun_SetLoopsInf:   nLoops = 0;

                                        //syncronize extTollbar loops choice
                                        m_ExtToolbarLoops->Clear();
                                        m_ExtToolbarLoops->Append("Off");
                                        m_ExtToolbarLoops->Append("Number");
                                        m_ExtToolbarLoops->Append("Infinite");
                                        m_ExtToolbarLoops->SetSelection(2);
                                        break;

        default:  smcASSERT(SMC::mnuRun_SetLoopsNmb == event.GetId());
                    {
                        wxString strNmb;
                        long lLoops = 0;
                        do
                        {
                            strNmb = ::wxGetTextFromUser("Set number of loops", "Set Loops",
                                                         wxString::Format("%d", SmcGuiDataManager::GetInstance()->GetLoopsNumber()),
                                                         this);
                            if(strNmb.IsEmpty())
                            {
                                // Cancel was pressed
                                return;
                            }

                            if(!strNmb.ToLong(&lLoops, 10)  ||  lLoops <= 0)
                            {
                               lLoops = 0;
                               ::wxMessageBox("Please enter valid positive value", "Invalid Loop Number",
                                              wxOK | wxICON_HAND, this);
                            }
                            else
                                nLoops = lLoops;
                        } while(lLoops == 0);

                        //syncronize extTollbar loops choice
                        m_ExtToolbarLoops->Clear();
                        m_ExtToolbarLoops->Append("Off");
                        if (nLoops > 0)
                            m_ExtToolbarLoops->Append(wxString::Format("%u times", nLoops));//32_to_64_porting
                        else
                            m_ExtToolbarLoops->Append("Number");

                        m_ExtToolbarLoops->Append("Infinite");
                        if (nLoops > 0)
                            m_ExtToolbarLoops->SetSelection(1);
                        else
                            m_ExtToolbarLoops->SetSelection(0);
                    }
    }

    SmcGuiDataManager::GetInstance()->SetLoopsNumber((unsigned int)nLoops);
}

void SmcMainFrame::OnExtToolbarLoops(wxCommandEvent& event)
{
    int iSelection = event.GetSelection();
    if (iSelection == 0)    // Loops Off
    {
        event.SetId(SMC::mnuRun_SetLoopsOff);
        OnLoopsChange(event);

        // syncronize dlog menu
        GetMenuBar()->FindItem(SMC::mnuRun_SetLoopsOff)->Check();
    }
    else if (iSelection == 1)    // Loops number
    {
        event.SetId(SMC::mnuRun_SetLoopsNmb);
        OnLoopsChange(event);

        // syncronize dlog menu
        GetMenuBar()->FindItem(SMC::mnuRun_SetLoopsNmb)->Check();
    }
    else if (iSelection == 2)    // Loops infinite
    {
        event.SetId(SMC::mnuRun_SetLoopsInf);
        OnLoopsChange(event);

        // syncronize dlog menu
        GetMenuBar()->FindItem(SMC::mnuRun_SetLoopsInf)->Check();
    }
}

void SmcMainFrame::UI_Loops(wxUpdateUIEvent& event)
{
	event.Enable(!IsTesterBusy());
}

void SmcMainFrame::UI_LoopsChange(wxUpdateUIEvent& event)
{
        smcASSERT(SmcGuiDataManager::GetInstance());

    unsigned int nLoops = SmcGuiDataManager::GetInstance()->GetLoopsNumber();

    switch(event.GetId())
    {
        case SMC::mnuRun_SetLoopsNmb:   if(nLoops > 1)
                                        {
                                            event.Check(true);
                                            event.SetText(wxString::Format("%d times", (int)nLoops));
                                        }
                                        else
                                        {
                                            event.Check(false);
                                            event.SetText("Number");
                                        }
                                        break;

        case SMC::mnuRun_SetLoopsInf:   event.Check(nLoops == 0);
                                        break;

        default:   smcASSERT(SMC::mnuRun_SetLoopsOff == event.GetId());
                                        event.Check(nLoops == 1);
    }

	UI_Loops(event);
}

void SmcMainFrame::LoadConfiguration()
{
    wxConfigBase* pConfig = SmcMainFrame::GetConfig();

    pConfig->SetRecordDefaults();

	int i;

    // Preferences, expand/collaps level
    signed int lExpCol = 0;
    pConfig->Read("/Preferences/ExpandCollapsLevel", &lExpCol, (signed int)Preferences::GetExpandCollapsLevel());
    Preferences::SetExpandCollapsLevel((unsigned int)lExpCol);

    // Preferences, max display loops
    signed int lMaxLoops = 0;
    pConfig->Read("/Preferences/MaxDisplayLoops", &lMaxLoops, (signed int)Preferences::GetMaxLoops());
    if (lMaxLoops <= 0)
        lMaxLoops = Preferences::GetMaxLoops();

    Preferences::SetMaxLoops((unsigned int)lMaxLoops);

    // Preferences, Task Group Show Collaps
    signed int lShowCollaps = 0;
    pConfig->Read("/Preferences/TaskGroupShowCollaps", &lShowCollaps, (signed int)Preferences::GetExpandAllCB());
    Preferences::SetExpandAllCB(lShowCollaps == 0 ? false : true);

    // Preferences, Expand/Collaps level radiobutton
    signed int lExpColLevelRB = 0;
    pConfig->Read("/Preferences/Expand_Collaps_level_rb", &lExpColLevelRB, (signed int)Preferences::GetExpColLevelRB());
    Preferences::SetExpColLevelRB(lExpColLevelRB == 0 ? false : true);

    // Preferences, Expand All radiobutton
    signed int lExpAll = 0;
    pConfig->Read("/Preferences/ExpandAll", &lExpAll, (signed int)Preferences::GetExpandAll());
    Preferences::SetExpandAll(lExpAll == 0 ? false : true);

    // Preferences, Show Groups Only
    signed int lShowGroups = 0;
    pConfig->Read("/Preferences/ShowGroupsOnly", &lShowGroups, (signed int)Preferences::GetShowGroups());
    Preferences::SetShowGroups(lShowGroups == 0 ? false : true);

    // Preferences, Continue on error
    signed int lContinueOnError = 0;
    pConfig->Read("/Preferences/ContinueOnError", &lContinueOnError, (signed int)Preferences::GetContOnErrorCB());
    Preferences::SetContOnErrorCB(lContinueOnError == 0 ? false : true);

    // Preferences, Display All Tasks, if Tophat exist
    signed int lDisplayAllIfTophat = 0;
    pConfig->Read("/Preferences/DisplayAllIfTophat", &lDisplayAllIfTophat, (signed int)Preferences::GetDisplayAllIfTophatCB());
    Preferences::SetDisplayAllIfTophatCB(lDisplayAllIfTophat == 0 ? false : true);

    // Preferences, Run mandatory tasks after Stop
//    bool bRunMandatoryTasksAfterStop = true;
//    pConfig->Read("/Preferences/RunMandatoryTasksAfterStop", &bRunMandatoryTasksAfterStop, Preferences::GetRunMandatoryTasksAfterStop());
//    Preferences::SetRunMandatoryTasksAfterStop(bRunMandatoryTasksAfterStop);

    // Preferences, m_strLastSetupListPath (not in preferences dialog)
    pConfig->Read("/Preferences/SetupListPath", &m_strLastSetupListPath, "");

    // Preferences, m_strLastSetupListFile (not in preferences dialog)
    pConfig->Read("/Preferences/SetupListFile", &m_strLastSetupListFile, "");

    // Preferences, dataviewer output to file
    wxString str;
    pConfig->Read("/Preferences/DataViewLogsToFile/OutputToFile", &str, (Preferences::GetDvOutputToFile()  ?  "yes" : "no"));
    Preferences::SetDvOutputToFile(0 == str.CmpNoCase("yes"));

    // Preferences, dataviewer - append log to datalog file
    pConfig->Read("/Preferences/DataViewLogsToFile/AppendToDatalogFile", &str, (Preferences::GetDvAppendToDatalogFile()  ?  "yes" : "no"));
    Preferences::SetDvAppendToDatalogFile(0 == str.CmpNoCase("yes"));

    // Preferences, dataviewer use std file name
    pConfig->Read("/Preferences/DataViewLogsToFile/UseStdandardFile", &str, (Preferences::GetDvUseStdFileName()  ?  "yes" : "no"));
    Preferences::SetDvUseStdFileName(0 == str.CmpNoCase("yes"));

    // Preferences, dataviewer custom file name
    pConfig->Read("/Preferences/DataViewLogsToFile/CustomFileName", &str, Preferences::GetDvCustomFileName());
    // SPR 161997
    // smcplus.conf can contain wrong assignement CustomFileName=
    // it can raise a crash
    int statError = 0;
    wxString selPath = Preferences::selectPath();
    if(!::wxFileExists(str) || !Preferences::checkPathPermission(str.c_str(), statError))
    {
      str = "";
    }


    Preferences::SetDvCustomFileName(str);

    // Preferences, dataviewer path for std file name
    pConfig->Read("/Preferences/DataViewLogsToFile/PathStdFileName", &str, Preferences::GetDvPathStdFileName());
    // SPR 161997
    // smcplus.conf can contain wrong assignement PathStdFileName=
    // it can raise a crash
    if(!::wxDirExists(str) || !Preferences::checkPathPermission(str.c_str(), statError))
    {
      str = selPath;
    }

    Preferences::SetDvPathStdFileName(str);


	// Preferences, use outlined checks
    signed int lUseOutlinedChecks = 0;
    pConfig->Read("/Preferences/UseOutlinedChecks", &lUseOutlinedChecks, (signed int)Preferences::GetUseOutlinedChecks());
    Preferences::SetUseOutlinedChecks(lUseOutlinedChecks == 0 ? false : true);

	// Preferences, DLog Use Target In Sim
	signed int lDLogUseTargetInSim = 0;
	pConfig->Read("/Preferences/DLogUseTargetInSim", &lDLogUseTargetInSim, (signed int)Preferences::GetDLogUseTargetInSim());
	Preferences::SetDLogUseTargetInSim(lDLogUseTargetInSim == 0 ? false : true);

    // Datalog
    {
        DlogLevel dLevelDefault;
        wxString strDefault, strVal;
        SharedMemory::lock shmLock;
        UDS::UTL_UDSGlobalOptions *globalOptions = EV_CURTP->GetUDSGlobalOptions();
        if (globalOptions)
        {
            dLevelDefault = globalOptions->GetDlogLevel();
        }
        if (dLevelDefault == DLOG_OFF)
            strDefault = "DLOG_OFF";
        else if (dLevelDefault == DLOG_ON)
            strDefault = "DLOG_ON";
        else if (dLevelDefault == DLOG_ON_FAIL)
            strDefault = "DLOG_ON_FAIL";

        pConfig->Read("/Preferences/Datalog", &strVal, strDefault);

        if (strVal.Cmp("DLOG_OFF") == 0)
            m_dlogLevel = DLOG_OFF;
        else if (strVal.Cmp("DLOG_ON") == 0)
            m_dlogLevel = DLOG_ON;
        else if (strVal.Cmp("DLOG_ON_FAIL") == 0)
            m_dlogLevel = DLOG_ON_FAIL;
    }

    smcASSERT(SmcGuiDataManager::GetInstance());

    // Preferences Runloops
    signed int lRunLoops;
    pConfig->Read("/Preferences/Runloops", &lRunLoops, 1);
    SmcGuiDataManager::GetInstance()->SetLoopsNumber((unsigned int)lRunLoops);
    //syncronize extTollbar loops choice
    m_ExtToolbarLoops->Clear();
    m_ExtToolbarLoops->Append("Off");
    if(lRunLoops > 1)
        m_ExtToolbarLoops->Append(wxString::Format("%d times", (int)lRunLoops));
    else
        m_ExtToolbarLoops->Append("Number");
    m_ExtToolbarLoops->Append("Infinite");

    if(lRunLoops > 1)
        m_ExtToolbarLoops->SetSelection(1);
    else if (lRunLoops == 0)
        m_ExtToolbarLoops->SetSelection(2);
    else
        m_ExtToolbarLoops->SetSelection(0);

    // SPR143420 - Override saved Preferences for TimedStdfFileName
    // Preferences, Timed Stdf File Name state
    Preferences::SetTimedStdfFileName(false);

    // SPR 143420 - Override saved Preferences for CloseStdfFileOn
    // Preferences, Close Stdf File On event
    Preferences::SetCloseStdfFileOn("JobUnload");

    // Preferences, Auto Save Summary Options
    //-----------------------------------------
    pConfig->Read("/Preferences/Summary/AutoSave", &str, Preferences::m_strAutoSaveSummaryModes[Preferences::GetAutoSummaryMode()]);
    for(i = 0;   i < Preferences::ASUM_OPT_TOTAL;   ++i)
    {
        if(0 == str.CmpNoCase(Preferences::m_strAutoSaveSummaryModes[i]))
        {
            break;
        }
    }
    if(i >= Preferences::ASUM_OPT_TOTAL)
    {
        i = Preferences::ASUM_OPT_NOAUTOSAVE;
    }
    Preferences::SetAutoSummaryMode((Preferences::EAutoSaveSummaryModes)i);


    pConfig->Read("/Preferences/Summary/FileType", &str, Preferences::m_strAutoSaveSummaryFormats[Preferences::GetAutoSummaryFileFormat()]);
    for(i = 0;   i < Preferences::ASUM_FMT_TOTAL;   ++i)
    {
        if(0 == str.CmpNoCase(Preferences::m_strAutoSaveSummaryFormats[i]))
        {
            break;
        }
    }
    if(i >= Preferences::ASUM_FMT_TOTAL)
    {
        i = Preferences::ASUM_FMT_CSV;
    }
    Preferences::SetAutoSummaryFileFormat((Preferences::EAutoSaveSummaryFormats)i);

    bool bValue = Preferences::GetAutoSummaryUseStdFileName();
    pConfig->Read("/Preferences/Summary/UseStandardName", &str, (bValue ? "Yes" : "No"));
    // Foce default value in case of indeterminate value
    bValue = (bValue  ?  (0 != str.CmpNoCase("No")) : (0 == str.CmpNoCase("Yes")));
    Preferences::SetAutoSummaryUseStdFileName(bValue);

    pConfig->Read("/Preferences/Summary/UserDefinedFile", &str, Preferences::GetAutoSummaryCustomFileName());
    Preferences::SetAutoSummaryCustomFileName(str); // Anything except "No"

    signed int lValue = 0;
    pConfig->Read("/Preferences/Summary/PrintToDataviewer", &lValue, Preferences::GetSummaryToDataviwer());
    Preferences::SetSummaryToDataviwer(lValue != 0);


	if(SmcTesterConfig::getInstance().bucketLbNumber()==1)
		Preferences::SetLdbAutoProceedAfterPrompt(true);

    if (strcmp(SmcTesterConfig::getInstance().systemTypeName(), "VTAP") != 0)  //SPR162192 Set 2 to NmbLoadboardsRequired variable's value in smcplus.conf if VTAP system is detected
        pConfig->Read("/Preferences/Loadboards/NmbLoadboardsRequired", &lValue, Preferences::GetNmbLoadboardsRequired());
    else
        lValue = 2;

    // Leave saved values only if configuration has not changed and still able to
    // support saved number of loadboards
    if(lValue > 0 && lValue <= SmcTesterConfig::getInstance().bucketLbNumber())
    {
        Preferences::SetNmbLoadboardsRequired(lValue);

        bValue = Preferences::GetLdbAutoProceedAfterPrompt();
        pConfig->Read("/Preferences/Loadboards/AutoproceedAfterPrompt", &str, "Undefined");
        // Foce default value in case of indeterminate value
        bValue = str=="Undefined" ? bValue : (0 == str.CmpNoCase("Yes"));
        // Force auto proceed to be off if XSeries and role isn't eng_dev
        if(SmcTesterConfig::getInstance().systemConfigurator() == SmcTesterConfig::SC_XSERIES
            && SmcRoleManager::getInstance().GetDiagRole() != UDS::ENG_DEV)
        {
            bValue = false;
        }
        Preferences::SetLdbAutoProceedAfterPrompt(bValue);

		bValue = Preferences::GetLdbAutoProceedAfterPrompt();
        pConfig->Read("/Preferences/Loadboards/VerifyLoadboardPresence", &str, (bValue ? "Yes" : "No"));
		// Foce default value in case of indeterminate value
		bValue = (bValue  ?  (0 != str.CmpNoCase("No")) : (0 == str.CmpNoCase("Yes")));
		Preferences::SetVerifyLbPresence(bValue);
    }
    
    // Preferences, load preferences from file
    pConfig->Read("/Preferences/LoadSavedSetupFromFile/LoadFromFile", &str, (Preferences::GetLdPrefOption()  ?  "yes" : "no"));
    Preferences::SetLdPrefOption(0 == str.CmpNoCase("yes"));
    pConfig->Read("/Preferences/LoadSavedSetupFromFile/LoadFileName", &str, Preferences::GetLoadPrefFileName());
    Preferences::SetLoadPrefFileName(str);

    LoadLayoutConfiguration();
}


void SmcMainFrame::LoadLayoutConfiguration()
{
    wxConfigBase* pConfig = SmcMainFrame::GetConfig();

    // Load child windows popup states
    //===================================

    wxString str;
    m_maskChildWindows = 0;

    // Detailed pane
    wxString strPath = SmcMainFrame::ms_szLayoutName;
    strPath << "/" << SmcSVDetailedWnd::ms_szLayoutName;
    pConfig->SetPath(strPath);
    pConfig->Read("Show", &str, "No");
    if(0 == str.CmpNoCase("Yes")  &&  SmcRoleManager::getInstance().IsFeatureAllowed(eSummaryPanelViewDetailed))
    {
        m_maskChildWindows |= enDetailedViewPane;
    }

    // Task Selection Window
    strPath = "/Layout/";
    strPath += SmcTaskSelWnd::ms_szLayoutName;
    pConfig->SetPath(strPath);
    pConfig->Read("Show", &str, "No");
    if(0 == str.CmpNoCase("Yes")
       &&  (SmcRoleManager::getInstance().IsFeatureAllowed(eTaskSelectModif)
            ||    SmcRoleManager::getInstance().IsFeatureAllowed(eHwConfigModif)))
    {
        m_maskChildWindows |= enTaskSelectionWnd;
    }

    // Utility Selection Window
    strPath = "/Layout/";
    strPath += SmcUtilitySelWnd::ms_szLayoutName;
    pConfig->SetPath(strPath);
    pConfig->Read("Show", &str, "No");
    if(0 == str.CmpNoCase("Yes")   &&   SmcRoleManager::getInstance().IsFeatureAllowed(eUtilitySelectModif))
    {
        m_maskChildWindows |= enUtilitySelectionWnd;
    }

    // Property Dialog
    strPath = "/Layout/";
    strPath += SmcTaskPropertyDialog::ms_szLayoutName;
    pConfig->SetPath(strPath);
    pConfig->Read("Show", &str, "No");
    if(0 == str.CmpNoCase("Yes")   &&   SmcRoleManager::getInstance().IsFeatureAllowed(eViewPropertyDlg))
    {
        m_maskChildWindows |= enPropetyDialog;
    }
}


void SmcMainFrame::SaveConfiguration()
{
    wxConfigBase* pConfig = SmcMainFrame::GetConfig();
    
    wxString str;
    pConfig->Read("/Preferences/Loadboards/AutoproceedAfterPrompt", &str, "Undefined");
    bool previousAutoProceedAfterPrompt;
    previousAutoProceedAfterPrompt = str=="Undefined" ? true : (0 == str.CmpNoCase("Yes"));

#if 1  // remove this block in the future
    if (pConfig->Exists("/Inventory"))
    {
        pConfig->DeleteGroup("/Inventory");
    }
    if (pConfig->Exists("/Loadboards"))
    {
        pConfig->DeleteGroup("/Loadboards");
    }
    if (pConfig->Exists("/Menu/View"))
    {
        pConfig->DeleteGroup("/Menu/View");
    }
    if (pConfig->Exists("/Preferences/MaxLoops"))
    {
        pConfig->DeleteEntry("/Preferences/MaxLoops");
    }
    if (pConfig->Exists("/Preferences/LaunchLastSavedSession"))
    {
        pConfig->DeleteEntry("/Preferences/LaunchLastSavedSession");
    }
    if (pConfig->Exists("/PerRoleSettings/LimitScale"))
    {
        pConfig->DeleteEntry("/PerRoleSettings/LimitScale");
    }
    if (pConfig->Exists("/PerRoleSettings/BoardUser/LimitScale"))
    {
        pConfig->DeleteEntry("/PerRoleSettings/BoardUser/LimitScale");
    }
    if (pConfig->Exists("/PerRoleSettings/EngDev/LimitScale"))
    {
        pConfig->DeleteEntry("/PerRoleSettings/EngDev/LimitScale");
    }
#endif

    SaveRoleDependentConfig();

    // Preferences, expand/collaps level
    pConfig->Write("/Preferences/ExpandCollapsLevel", (signed int)Preferences::GetExpandCollapsLevel());

    // Preferences, max display loops
    pConfig->Write("/Preferences/MaxDisplayLoops", (signed int)Preferences::GetMaxLoops());

    // Preferences, Task Group Show Collaps
    pConfig->Write("/Preferences/TaskGroupShowCollaps", Preferences::GetExpandAllCB() == false ? 0 : 1);

    // Preferences, Expand All radiobutton
    pConfig->Write("/Preferences/ExpandAll", Preferences::GetExpandAll() == false ? 0 : 1);

    // Preferences, Expand/Collaps level radiobutton
    pConfig->Write("/Preferences/Expand_Collaps_level_rb", Preferences::GetExpColLevelRB() == false ? 0 : 1);

    // Preferences, Show Groups Only
    pConfig->Write("/Preferences/ShowGroupsOnly", Preferences::GetShowGroups() == false ? 0 : 1);

    // Preferences, Continue on error
    pConfig->Write("/Preferences/ContinueOnError", Preferences::GetContOnErrorCB() == false ? 0 : 1);

    // Preferences, Display All Tasks, if Tophat exist
    pConfig->Write("/Preferences/DisplayAllIfTophat", Preferences::GetDisplayAllIfTophatCB() == false ? 0 : 1);

    // Preferences, Run mandatory tasks after Stop
//    pConfig->Write("/Preferences/RunMandatoryTasksAfterStop", Preferences::GetRunMandatoryTasksAfterStop());

    // Preferences, m_strLastSetupListPath (not in preferences dialog)
    pConfig->Write("/Preferences/SetupListPath", m_strLastSetupListPath);

    // Preferences, m_strLastSetupListFile (not in preferences dialog)
    pConfig->Write("/Preferences/SetupListFile", m_strLastSetupListFile);

    // Preferences, dataviewer output to file
    pConfig->Write("/Preferences/DataViewLogsToFile/OutputToFile", (Preferences::GetDvOutputToFile()  ?  "yes" : "no"));

    // Preferences, dataviewer - append log to datalog file
    pConfig->Write("/Preferences/DataViewLogsToFile/AppendToDatalogFile", (Preferences::GetDvAppendToDatalogFile()  ?  "yes" : "no"));

    // Preferences, dataviewer use std file name
    pConfig->Write("/Preferences/DataViewLogsToFile/UseStdandardFile", (Preferences::GetDvUseStdFileName()  ?  "yes" : "no"));

    // Preferences, dataviewer custom file name
    pConfig->Write("/Preferences/DataViewLogsToFile/CustomFileName", Preferences::GetDvCustomFileName());

    // Preferences, dataviewer path for std file name
    pConfig->Write("/Preferences/DataViewLogsToFile/PathStdFileName", Preferences::GetDvPathStdFileName());


    // Preferences, use outlined checks
    pConfig->Write("/Preferences/DLogUseTargetInSim", Preferences::GetDLogUseTargetInSim() == false ? 0 : 1);

	// Preferences, DLog Use Target In Sim
	pConfig->Write("/Preferences/UseOutlinedChecks", Preferences::GetUseOutlinedChecks() == false ? 0 : 1);

    // Datalog
    {
        DlogLevel dLevel;
        wxString str;
        if (m_dlogLevel == DLOG_OFF)
            str = "DLOG_OFF";
        else if (m_dlogLevel == DLOG_ON)
            str = "DLOG_ON";
        else if (m_dlogLevel == DLOG_ON_FAIL)
            str = "DLOG_ON_FAIL";
        pConfig->Write("/Preferences/Datalog", str);
    }

        smcASSERT(SmcGuiDataManager::GetInstance());

    // Preferences Runloops
    pConfig->Write("/Preferences/Runloops", (signed int)SmcGuiDataManager::GetInstance()->GetLoopsNumber());

    // SPR143420 - Always save TimedStdfFileName state as 0.
    // Preferences, Timed Stdf File Name state
    pConfig->Write("/Preferences/STDF/TimedStdfFileName", 0);

    // SPR143420 - Always save CloseStdfFileOn state as "JobUnload".
    // Preferences, Close Stdf File On event
    pConfig->Write("/Preferences/STDF/CloseStdfFileOn", "JobUnload");

    // Preferences, Auto Save Summary Options
    pConfig->Write("/Preferences/Summary/AutoSave", Preferences::m_strAutoSaveSummaryModes[Preferences::GetAutoSummaryMode()]);
    pConfig->Write("/Preferences/Summary/FileType", Preferences::m_strAutoSaveSummaryFormats[Preferences::GetAutoSummaryFileFormat()]);
    pConfig->Write("/Preferences/Summary/UseStandardName", Preferences::GetAutoSummaryUseStdFileName()  ?  "Yes" : "No");
    pConfig->Write("/Preferences/Summary/UserDefinedFile", Preferences::GetAutoSummaryCustomFileName());

	// Preferences, Print Summary To Dataviewer
    pConfig->Write("/Preferences/Summary/PrintToDataviewer", Preferences::GetSummaryToDataviwer());

    pConfig->Write("/Preferences/Loadboards/NmbLoadboardsRequired", (int)Preferences::GetNmbLoadboardsRequired());
    if(SmcTesterConfig::getInstance().systemConfigurator() != SmcTesterConfig::SC_XSERIES)
    {
        pConfig->Write("/Preferences/Loadboards/AutoproceedAfterPrompt", (Preferences::GetLdbAutoProceedAfterPrompt() ? "Yes" : "No"));
    }
    else
    {
        pConfig->Write("/Preferences/Loadboards/AutoproceedAfterPrompt", (previousAutoProceedAfterPrompt ? "Yes" : "No"));
    }
	pConfig->Write("/Preferences/Loadboards/VerifyLoadboardPresence", (Preferences::GetVerifyLbPresence() ? "Yes" : "No"));
	
	// Preferences, load preferences from file
    pConfig->Write("/Preferences/LoadSavedSetupFromFile/LoadFromFile", (Preferences::GetLdPrefOption()  ?  "yes" : "no"));
    pConfig->Write("/Preferences/LoadSavedSetupFromFile/LoadFileName", Preferences::GetLoadPrefFileName());

    SavePopupChildrenMask();
    SaveLayoutCfg();

    pConfig->Flush();
}


void SmcMainFrame::SaveLayoutCfg()
{
    wxConfigBase* pConfig = SmcMainFrame::GetConfig();

    // Layout - MainFrame
    pConfig->SetPath(SmcMainFrame::ms_szLayoutName);

    int x, y;
    GetPosition(&x, &y);

    pConfig->Write("Left",   (signed int)x);
    pConfig->Write("Top",    (signed int)y);

    GetSize(&x, &y);

    pConfig->Write("Width",  (signed int)x);
    pConfig->Write("Height", (signed int)y);

    wxString str = (IsMaximized() ? "Yes" : "No");
    pConfig->Write("Maximized", str);

    pConfig->SetPath(SmcMainFrame::ms_szLayoutName);
    m_pDetailedWnd->SaveLayout(pConfig);

    pConfig->SetPath(SmcMainFrame::ms_szLayoutName);
    m_pTaskTreeCtrl->SaveLayout(SmcTasksSessionTreeCtrl::ms_szLayoutName, pConfig);

    // Save child windows popup states
    //===================================

    // Detailed pane
    str = (m_maskChildWindows & enDetailedViewPane   ?   "Yes"  :  "No");
    wxString strPath = SmcMainFrame::ms_szLayoutName;
    strPath << "/" << SmcSVDetailedWnd::ms_szLayoutName;
    pConfig->SetPath(strPath);
    pConfig->Write("Show", str);

    // Task Selection Window
    str = (m_maskChildWindows & enTaskSelectionWnd   ?   "Yes"  :  "No");
    strPath = "/Layout/";
    strPath += SmcTaskSelWnd::ms_szLayoutName;
    pConfig->SetPath(strPath);
    pConfig->Write("Show", str);

    // Utility Selection Window
    str = (m_maskChildWindows & enUtilitySelectionWnd   ?   "Yes"  :  "No");
    strPath = "/Layout/";
    strPath += SmcUtilitySelWnd::ms_szLayoutName;
    pConfig->SetPath(strPath);
    pConfig->Write("Show", str);

    // Property Dialog
    str = (m_maskChildWindows & enPropetyDialog   ?   "Yes"  :  "No");
    strPath = "/Layout/";
    strPath += SmcTaskPropertyDialog::ms_szLayoutName;
    pConfig->SetPath(strPath);
    pConfig->Write("Show", str);

    pConfig->Flush();
}


void SmcMainFrame::SaveRoleDependentConfig()
{
    //write per-role settings
    wxString strPerRole("/PerRoleSettings/");
    strPerRole += SmcRoleManager::getInstance().m_arrRoleNames[SmcRoleManager::getInstance().GetDiagRole()];

    wxConfigBase* pConfig = SmcMainFrame::GetConfig();

    if (pConfig->Exists(strPerRole))
        pConfig->DeleteGroup(strPerRole);

    if (SmcRoleManager::getInstance().IsFeatureAllowed(eLoadSavedSession))
    {
        SaveInstrAndLbSelection();
        m_pDataManager->SaveSetupList(GetSetupListFileName());
    }

    strPerRole += "/";
    wxString strValue;
    if(SmcRoleManager::getInstance().IsFeatureAllowed(eOptionsMain))
    {
        // FactoryMode (options dialog)
        if (SmcRoleManager::getInstance().IsFeatureAllowed(eFactoryMode))
        {
            strValue.Empty();
            strValue = strPerRole + "FactoryMode";
            bool bFactoryMode = PreferencesDlg::m_bDefaultFactoryMode;
            SharedMemory::lock shmLock;
            UDS::UTL_UDSGlobalOptions *globalOptions = EV_CURTP->GetUDSGlobalOptions();
            if (globalOptions)
            {
                bFactoryMode = globalOptions->GetFactoryMode();
            }
            pConfig->Write(strValue, bFactoryMode);
        }

        // ToolsMode
        if (SmcRoleManager::getInstance().IsFeatureAllowed(eAllowFilteringByToolAttr))
        {
            strValue.Empty();
            strValue = strPerRole + "ToolsMode";
            bool bToolsMode = SmcGuiDataManager::IsToolsMode();
            pConfig->Write(strValue, bToolsMode);
        }

        // HaltOnFail (options dialog)
        if (SmcRoleManager::getInstance().IsFeatureAllowed(eHaltOnFail))
        {
            strValue.Empty();
            strValue = strPerRole + "HaltOnFail";
            bool bHaltOnFail = PreferencesDlg::m_bDefaultHaltOnFail;
            SharedMemory::lock shmLock;
            UDS::UTL_UDSGlobalOptions *globalOptions = EV_CURTP->GetUDSGlobalOptions();
            if (globalOptions)
            {
                bHaltOnFail = globalOptions->GetHaltOnFail();
            }
            pConfig->Write(strValue, bHaltOnFail);
        }
        // Characterization Mode check (options dialog, Main tab)
        if (SmcRoleManager::getInstance().IsFeatureAllowed(eCharacterizationMode))
        {
            strValue.Empty();
            strValue = strPerRole + "CharacterizationMode";
            pConfig->Write(strValue, PreferencesDlg::m_bCharacterizationMode);
        }
    }

    // Verify loadboard presence
    if (SmcRoleManager::getInstance().IsFeatureAllowed(eVerifyLbPresence))
    {
        strValue.Empty();
        strValue = strPerRole + "VerifyLoadboardPresence";
        pConfig->Write(strValue, Preferences::GetVerifyLbPresence());
    }
}

void SmcMainFrame::LoadRoleDependendConfig()
{
    wxConfigBase* pConfig = SmcMainFrame::GetConfig();

    //read per-role settings
    wxString strPerRole("/PerRoleSettings/");
    strPerRole += SmcRoleManager::getInstance().m_arrRoleNames[SmcRoleManager::getInstance().GetDiagRole()];
    strPerRole += "/";

    // reset values to defaults when launch smc+ or change role
    signed int lFactoryMode = (PreferencesDlg::m_bDefaultFactoryMode == false) ? 0 : 1;
    signed int lHaltOnFail = (PreferencesDlg::m_bDefaultHaltOnFail == false) ? 0 : 1;
    PreferencesDlg::m_bCharacterizationMode = PreferencesDlg::m_bDefaultCharacterizationMode;

    if (SmcRoleManager::getInstance().IsFeatureAllowed(eLoadSavedSession))
    {
        // FactoryMode (options dialog)
        if (SmcRoleManager::getInstance().IsFeatureAllowed(eFactoryMode))
        {
            wxString str = strPerRole + "FactoryMode";
            pConfig->Read(str, &lFactoryMode, lFactoryMode);
        }

        // Characterization Mode (options dialog)
        if (SmcRoleManager::getInstance().IsFeatureAllowed(eCharacterizationMode))
        {
            wxString str = strPerRole + "CharacterizationMode";
            pConfig->Read(str, &PreferencesDlg::m_bCharacterizationMode, PreferencesDlg::m_bCharacterizationMode);
        }

        // HaltOnFail (options dialog)
        if (SmcRoleManager::getInstance().IsFeatureAllowed(eHaltOnFail))
        {
            wxString str = strPerRole + "HaltOnFail";
            pConfig->Read(str, &lHaltOnFail, lHaltOnFail );
        }

        // Verify loadboard presence
        if (SmcRoleManager::getInstance().IsFeatureAllowed(eVerifyLbPresence))
        {
            wxString str = strPerRole + "VerifyLoadboardPresence";
            bool bVerifyLbPresence = Preferences::m_bVerifyLbPresenceDefault;
            pConfig->Read(str, &bVerifyLbPresence, bVerifyLbPresence);
            Preferences::SetVerifyLbPresence(bVerifyLbPresence);
        }

        // Tools Mode
        // (At this point it is going to be too early to update "Tools" mode in SmcGuiDataManager,
        // which may even not exist at this point yet)
        // This is done in OnUserRoleChanged() in SmcGuiDataManager.
    }
    else if (SmcRoleManager::getInstance().IsFeatureAllowed(eGetPinGroupNames))
        SmcTesterConfig::getInstance().getPinGroupNames();

    SharedMemory::lock shmLock;
    UDS::UTL_UDSGlobalOptions *globalOptions = EV_CURTP->GetUDSGlobalOptions();
    if (globalOptions)
    {
        globalOptions->SetFactoryMode(lFactoryMode != 0);
        globalOptions->SetHaltOnFail(lHaltOnFail != 0);
    }
}

void SmcMainFrame::SavePopupChildrenMask()
{
    m_maskChildWindows = (m_bIsDetailedMode   ?   enDetailedViewPane : 0);

    if(SmcTaskSelWnd::GetInstance())
    {
            smcASSERT(SmcTaskSelWnd::GetInstance()->IsShown());
        m_maskChildWindows |= enTaskSelectionWnd;
    }

    if(SmcUtilitySelWnd::GetInstance())
    {
            smcASSERT(SmcUtilitySelWnd::GetInstance()->IsShown());
        m_maskChildWindows |= enUtilitySelectionWnd;
    }

    if(SmcTaskPropertyDialog::GetInstance())
    {
            smcASSERT(SmcTaskPropertyDialog::GetInstance()->IsShown());
        m_maskChildWindows |= enPropetyDialog;
    }
}


void SmcMainFrame::OnPopupDlProp(wxCommandEvent& event)
{
    SmcTaskPropertyDialog* pPopupPropertyDlg = SmcTaskPropertyDialog::GetInstance();
    if(pPopupPropertyDlg)
    {
        pPopupPropertyDlg->CloseAndDestroy();
    }
    else
    {
//        pPopupPropertyDlg = new SmcTaskPropertyDialog("Properties:", (wxWindow*)GetTopDlgCurrParent(),
//                                                      SMC::ID_TOP_DLG_PROPERTIES, true);
        pPopupPropertyDlg = SmcTaskPropertyDialog::Create((wxWindow*)GetTopDlgCurrParent(), true);
        pPopupPropertyDlg->Show(true);
    }
}


void SmcMainFrame::UI_PopupDlProp(wxUpdateUIEvent& event)
{
    SmcTaskPropertyDialog* pPopupPropertyDlg = SmcTaskPropertyDialog::GetInstance();
    event.Check(pPopupPropertyDlg  &&  pPopupPropertyDlg->IsShown());
    event.Enable(SmcRoleManager::getInstance().IsFeatureAllowed(eViewPropertyDlg));
}


int SmcMainFrame::GetTopDialogIDs(wxArrayInt& arrTopDlgIDs) const
{
    arrTopDlgIDs.Empty();

    // At the moment we have one top-level dialog

    SmcTaskPropertyDialog* pPopupPropertyDlg = SmcTaskPropertyDialog::GetInstance();

    if(pPopupPropertyDlg    &&   pPopupPropertyDlg->IsShown())
        arrTopDlgIDs.Add(SMC::ID_TOP_DLG_PROPERTIES);

    return arrTopDlgIDs.GetCount();
}


void SmcMainFrame::SetFocusOnTree()
{
    if(m_pTaskTreeCtrl)
        m_pTaskTreeCtrl->SetFocus();
}

// Changes parent of given top dialogs to pWnd.
// If pWnd is NULL, existing dialogs are closed.
// else if requested dialog doesn't exist it is created.
void SmcMainFrame::SetTopDialogsParent(wxWindow* pWnd, wxArrayInt& arrTopDlgIDs)
{
    size_t n = arrTopDlgIDs.GetCount();
    for(size_t i = 0;   i < n;   ++i)
    {
        switch(arrTopDlgIDs[i])
        {
            case SMC::ID_TOP_DLG_PROPERTIES:
                        {
                            SmcTaskPropertyDialog* pPopupPropertyDlg = SmcTaskPropertyDialog::GetInstance();

                            if(pPopupPropertyDlg)
                            {
                                    smcASSERT(pPopupPropertyDlg->IsShown());

                                if(pWnd)
                                {
                                    if(g_bUseZOrder)
                                    {
                                        if(pWnd == pPopupPropertyDlg->GetParent())
                                            return;
                                    }
                                    else if(NULL == pPopupPropertyDlg->GetParent())
                                    {
                                        // No children Z-order support. No option switching.
                                        // Parent is NULL. Do nothing
                                        return;
                                    }
                                }

                                pPopupPropertyDlg->CloseAndDestroy();
                            }

                            if(pWnd)
                            {
                                pPopupPropertyDlg = SmcTaskPropertyDialog::Create(pWnd, true);
                                pPopupPropertyDlg->Show(true);
                            }
                        }
                        break;
            default: ; // just for the sake of not getting compillation warnings.
        }
    }
}


void SmcMainFrame::CloseZOrderChildren()
{
    // Close all Z-Order-Top windows
    wxArrayInt arrTopDialogs;
    GetTopDialogIDs(arrTopDialogs);
    SetTopDialogsParent(NULL, arrTopDialogs);

    // Close Utility Selection Window
    SmcUtilitySelWnd* pUtilitySelWnd = SmcUtilitySelWnd::GetInstance();
    if(pUtilitySelWnd)
    {
        pUtilitySelWnd->CloseAndDestroy();
    }

    // Close task selection window
    SmcTaskSelWnd* pTaskSelectWnd = SmcTaskSelWnd::GetInstance();
    if(pTaskSelectWnd)
    {
        pTaskSelectWnd->CloseAndDestroy();
    }

    SmcMainFrame::GetConfig()->Flush();
}


const wxWindow* SmcMainFrame::GetTopDlgCurrParent() const
{
    const wxWindow* pTopDialogsParent = this;

    SmcUtilitySelWnd* pUtilitySelWnd = SmcUtilitySelWnd::GetInstance();
    if(pUtilitySelWnd   &&  pUtilitySelWnd->IsShown())
    {
        pTopDialogsParent = pUtilitySelWnd;
    }
    else
    {
        SmcTaskSelWnd* pTaskSelWnd = SmcTaskSelWnd::GetInstance();
        if(pTaskSelWnd   &&  pTaskSelWnd->IsShown())
        {
            pTopDialogsParent = pTaskSelWnd;
        }
    }


    return pTopDialogsParent;
}


wxImageList* SmcMainFrame::GetTreeImgListOfSelectedType()
{
    return (Preferences::GetUseOutlinedChecks()  ?   GetTreeImgListWBox() : GetTreeImgList());
}


void SmcMainFrame::SetUserRole()
{
#ifdef EXEC_TASK

	SharedMemory::lock shmLock;

	DiagRoles iRoleReq= (DiagRoles) SmcRoleManager::getInstance().GetDiagRole();
	DiagRoles diagRoles = EV_CURTP->GetUDSGlobalOptions()->GetUserRole();

	if(iRoleReq == diagRoles)
	{
		SmcRoleManager::getInstance().SetRoleDone();
        m_pStatusBar->SetStatusText(wxString::Format("Role: %s", SmcRoleManager::m_arrRoleNames[diagRoles]), SMC_SBF_ROLE);
		return;
	}

	EV_CURTP->GetUDSGlobalTaskList()->CleanupCustomActions();

	m_eSmcGuiCmd = SMC_SET_USER_ROLE;

	SmcExecNotifier::getInstance().SetUserRole(iRoleReq);
	m_pStatusBar->SetStatusText("Setting User Role ...", SMC_SBF_MESSAGE);

#endif //EXEC_TASK

}

void SmcMainFrame::ExecCustomAction(int iCustomAction)
{
#ifdef EXEC_TASK
	m_eSmcGuiCmd = SMC_EXECUTE_CUSTOM_ACTION;

	SmcExecNotifier::getInstance().ExecuteAction(iCustomAction);
	m_pStatusBar->SetStatusText("Executing Action ...", SMC_SBF_MESSAGE);

#endif //EXEC_TASK
}

void SmcMainFrame::UI_TasksSessionTree(wxUpdateUIEvent& event)
{
    bool enable = m_eSmcGuiCmd <= SMC_RUN_TASK_SEQ;
    event.Enable(enable);
}

void SmcMainFrame::OnAddSetupList(wxCommandEvent& event)
{
    wxString strFile;
    wxGenericFileDialog dfile(this, "Add Setup List...", m_strLastSetupListPath, m_strLastSetupListFile,
                     "XML files (*.xml)|*.xml|All files (*.*)|*.*",wxFD_OPEN|wxFD_FILE_MUST_EXIST,
                     wxDefaultPosition);
    if(dfile.ShowModal() == wxID_OK)
    {
        strFile = dfile.GetPath();
    }
    if(!strFile.IsEmpty())
    {
        LoadSetupList(strFile, false);
    }
}

void SmcMainFrame::OnLoadSetupList(wxCommandEvent& event)
{
    wxString strFile;
    wxGenericFileDialog dfile(this, "Load Setup List...", m_strLastSetupListPath, m_strLastSetupListFile,
                     "XML files (*.xml)|*.xml|All files (*.*)|*.*",wxFD_OPEN|wxFD_FILE_MUST_EXIST,
                     wxDefaultPosition);
    if(dfile.ShowModal() == wxID_OK)
    {
        strFile = dfile.GetPath();
    }
    if(!strFile.IsEmpty())
    {
        LoadSetupList(strFile, true);
    }
}

void SmcMainFrame::UI_AddSetupList(wxUpdateUIEvent& event)
{
    if(!IsTesterBusy()   &&   SmcRoleManager::getInstance().IsFeatureAllowed(eSaveSetup))
    {
            smcASSERT(SmcGuiDataManager::GetInstance());
        if(!SmcGuiDataManager::GetInstance()->IsTaskSelectionEmpty())
        {
            event.Enable(true);
            return;
        }
    }

    event.Enable(false);
}

void SmcMainFrame::LoadSetupList(wxString& strFile, bool bResetOldSelection)
{
    SmcGuiDataManager* pDataManager = SmcGuiDataManager::GetInstance();
        smcASSERT(pDataManager);
    pDataManager->SelectAllSlots();
    // Display message for slots with empty pin set (if any)
        smcASSERT(SmcSlotEmptyPinSetDetector::GetInstance());
    SmcSlotEmptyPinSetDetector::GetInstance()->Check();

    pDataManager->LoadSetupList(strFile.c_str(), bResetOldSelection);

        smcASSERT(SmcSignalManager::GetInstance());
    SmcSignalManager::GetInstance()->Raise();

    if(m_pTaskTreeCtrl->GetRootItem().IsOk())
    {
        bool bUsePdb = true; //IsShowingPdbData();
        m_pTaskTreeCtrl->UpdateItemImages(m_pTaskTreeCtrl->GetRootItem(), true, false, &bUsePdb);
    }

    // Update m_strLastSetupListXXX
    wxFileName fn(strFile);
    m_strLastSetupListPath = fn.GetPath(wxPATH_GET_VOLUME | wxPATH_GET_SEPARATOR);
    m_strLastSetupListFile = fn.GetFullName();
}

void SmcMainFrame::UI_LoadSetupList(wxUpdateUIEvent& event)
{
    event.Enable(!IsTesterBusy()   &&   SmcRoleManager::getInstance().IsFeatureAllowed(eSaveSetup));
}


void SmcMainFrame::OnSaveSetupList(wxCommandEvent& event)
{
    wxString strFile;
    wxGenericFileDialog dfile(this, "Save Setup List...", m_strLastSetupListPath, m_strLastSetupListFile,
                     "XML files (*.xml)|*.xml|All files (*.*)|*.*",wxFD_SAVE|wxFD_FILE_MUST_EXIST,
                     wxDefaultPosition);
    if(dfile.ShowModal() == wxID_OK)
    {
        strFile = dfile.GetPath();
    }
    if(!strFile.IsEmpty())
    {
        // add extension 'xml' to file name if one is empty
        wxFileName ff(strFile);
        if (ff.GetExt().IsEmpty())
        {
            ff.SetExt("xml");
            strFile = ff.GetFullPath();
        }

            smcASSERT(SmcGuiDataManager::GetInstance());
        SmcGuiDataManager::GetInstance()->SaveSetupList(strFile.c_str());

        // Update m_strLastSetupListXXX
        wxFileName fn(strFile);
        m_strLastSetupListPath = fn.GetPath(wxPATH_GET_VOLUME | wxPATH_GET_SEPARATOR);
        m_strLastSetupListFile = fn.GetFullName();
    }
}


void SmcMainFrame::UI_SaveSetupList(wxUpdateUIEvent& event)
{
    bool bEnable = (!IsTesterBusy()   &&   SmcRoleManager::getInstance().IsFeatureAllowed(eSaveSetup));

    if(bEnable   &&   SmcGuiDataManager::GetInstance())
    {
        bEnable = !SmcGuiDataManager::GetInstance()->IsTaskSelectionEmpty();
    }

    event.Enable(bEnable);
}


void SmcMainFrame::OnSaveSummary(wxCommandEvent& event)
{
//    wxString strFile = ::wxFileSelector("Save Setup List...",
//                                        m_strLastSetupListPath, m_strLastSetupListFile, "xml",
//                                        "XML files (*.xml)|*.xml|All files (*.*)|*.*",
//                                        wxSAVE | wxOVERWRITE_PROMPT, this);

    wxFileDialog dlgSaveFile(this, "Save Summary...",
                             m_strLastSummaryPath, m_strLastSummaryFile,
                             "CSV files (*.csv)|*.csv|XML files (*.xml)|*.xml", //|All files (*.*)|*.*",
                             wxSAVE | wxOVERWRITE_PROMPT | wxFD_PREVIEW);

    // Define which file type to offer initially based on 'm_strLastSummaryPath'
    wxString strExt;
    bool bHasExt = false;
    int ndxFileType = 1;

    if(!m_strLastSummaryFile.IsEmpty())
    {
        wxFileName::SplitPath(m_strLastSummaryFile, NULL, NULL, NULL, &strExt, &bHasExt);
        if(bHasExt)
        {
            if(0 == strExt.CmpNoCase("xml"))
            {
                ndxFileType = 0;
            }
            else if(0 == strExt.CmpNoCase("csv"))
            {
                ndxFileType = 1;
            }
        }
    }

    dlgSaveFile.SetFilterIndex(ndxFileType);
    if(wxID_OK != dlgSaveFile.ShowModal())
    {
        return;
    }

    wxString strFile = dlgSaveFile.GetPath();

    if(!strFile.IsEmpty())
    {
        // Decide required file type
        wxFileName::SplitPath(strFile, NULL, NULL, NULL, &strExt, &bHasExt);

        ndxFileType = -1; // undefined type

        if(bHasExt)
        {
            // If typed file has an extension decide the type based on extension
            if(0 == strExt.CmpNoCase("xml"))
            {
                ndxFileType = Preferences::ASUM_FMT_XML;
            }
            else if(0 == strExt.CmpNoCase("csv"))
            {
                ndxFileType = Preferences::ASUM_FMT_CSV;
            }
            else
            {
                // If extension is unknown or an empty extension is given (aka "myfile.")
                // then decide file type from what was set by the User
                ndxFileType = dlgSaveFile.GetFilterIndex();
                if(ndxFileType > 1)
                {
                    ndxFileType = Preferences::ASUM_FMT_XML;  // Force to XML for unknown types (like "all files")
                }
            }
        }
        else
        {
            // If no extention was typed add it based on user's file type coice
            ndxFileType = dlgSaveFile.GetFilterIndex();

            if(ndxFileType > 1)
            {
                ndxFileType = Preferences::ASUM_FMT_XML; // set XML for "all files"
            }
                smcASSERT(ndxFileType == 0   ||   ndxFileType == 1);

            strFile += (ndxFileType == Preferences::ASUM_FMT_CSV   ?   ".csv" : ".xml");
        }

            smcASSERT(0 <= ndxFileType   &&   ndxFileType < 2);
            smcASSERT(SmcGuiDataManager::GetInstance());

        SaveSummaryFile(strFile, ndxFileType);
/*
        wxString strErr;
        if(ndxFileType == 1)
        {
            // Save SCV format
            if(!SmcGuiDataManager::GetInstance()->SaveSummaryCSV(strFile.c_str(), m_pTaskTreeCtrl, &strErr))
            {
                ::wxMessageBox(strErr, "File open error", wxOK | wxICON_HAND, NULL);
                return;
            }
        }
        else
        {
            // Save XML format
            if(!SmcGuiDataManager::GetInstance()->SaveSummaryXML(strFile.c_str(), m_pTaskTreeCtrl, &strErr))
            {
                ::wxMessageBox(strErr, "File open error", wxOK | wxICON_HAND, NULL);
                return;
            }
        }
*/

        // Update m_strLastSummaryXXX
        wxFileName fn(strFile);
        m_strLastSummaryPath = fn.GetPath(wxPATH_GET_VOLUME | wxPATH_GET_SEPARATOR);
        m_strLastSummaryFile = fn.GetFullName();
    }
}


void SmcMainFrame::SaveSummaryFile(const wxString& strFile, int fileType) const
{
    wxString strErr;
    if(fileType == Preferences::ASUM_FMT_CSV)
    {
        // Save CSV format
        if(SmcGuiDataManager::GetInstance()->SaveSummaryCSV(strFile.c_str(), m_pTaskTreeCtrl, &strErr))
        {
            return;
        }
    }
    else
    {
        // Save XML format
        if(SmcGuiDataManager::GetInstance()->SaveSummaryXML(strFile.c_str(), m_pTaskTreeCtrl, &strErr))
        {
            return;
        }
    }

    ::wxMessageBox(strErr, "File open error", wxOK | wxICON_HAND, NULL);
}


wxString SmcMainFrame::GetSummaryText() const
{
        smcASSERT(SmcGuiDataManager::GetInstance());
        smcASSERT(SmcSignalManager::GetInstance());

	// Force signal processing before getting data from session tree control
	SmcSignalManager::GetInstance()->Raise();

    wxString strSummary;
    if(SmcGuiDataManager::GetInstance()->GetSummaryText(strSummary, m_pTaskTreeCtrl))
    {
        return strSummary;
    }

    return wxEmptyString;
}


void SmcMainFrame::UI_SaveSummary(wxUpdateUIEvent& event)
{
    bool bEnable = !IsTesterBusy(); //   &&   SmcRoleManager::getInstance().IsFeatureAllowed(eSaveSetup));

    if(bEnable   &&   SmcGuiDataManager::GetInstance())
    {
        bEnable = !SmcGuiDataManager::GetInstance()->IsTaskSelectionEmpty();
    }

    event.Enable(bEnable);
}


void SmcMainFrame::OnSmcSignal(wxSmcSignalEvent& event)
{
        smcASSERT(smcSig_TaskSelectionChanged  &  event.GetSignalType()); // At the moment we register for the single signal
        smcASSERT(SmcGuiDataManager::GetInstance());

    if(smcSig_TaskSelectionChanged  &  event.GetSignalType())
    {
        // TODO: Update status bar
		m_pStatusBar->SetStatusText("", SMC_SBF_MESSAGE);
		m_pStatusBar->SetStatusText("", SMC_SBF_LOOP);
    }
}

void  SmcMainFrame::OnRestoreDefaults(wxCommandEvent& event)
{
	smcASSERT(SmcGuiDataManager::GetInstance());

	m_pAttrRecords->Empty();
	SmcGuiDataManager::GetInstance()->UpdateTaskValidity(true);
	SmcGuiDataManager::GetInstance()->SelectAll(false);
}

void SmcMainFrame::UI_RestoreDefaults(wxUpdateUIEvent& event)
{
    event.Enable(!IsTesterBusy());
}

void SmcMainFrame::PrintToDataViewer(const char* txt, bool bPrintFirst)
{
	if(!txt)
		return;

	if(IsTesterBusy())
	{
		assert(m_eSmcGuiCmd == SMC_PRINT_IN_DATAVIEWER);
		m_strPrnDtViewBuf += txt;
	}
	else
	{
		m_eSmcGuiCmd = SMC_PRINT_IN_DATAVIEWER;

		if(bPrintFirst)
			SmcTaskSequencer::getInstance().PrintInDataViewer(txt);
		else
	    {
			SmcTaskSequencer::getInstance().PrintInDataViewer("");
			m_strPrnDtViewBuf += txt;
		}
	}
}

void SmcMainFrame::EventTaskDone()
{
	if(m_eSmcGuiCmd == SMC_PRINT_IN_DATAVIEWER && !m_strPrnDtViewBuf.IsEmpty()) {
		SmcTaskSequencer::getInstance().PrintInDataViewer(m_strPrnDtViewBuf.c_str());
		m_strPrnDtViewBuf.Empty();
		return;
	}

	m_eSmcGuiCmd = SMC_NC;
}

bool SmcMainFrame::UpdateDatalogOutputFileClient(bool appendCBChanged)
{
    wxString strErr;
    wxString strFileName;
    const char* szFileName = NULL;

    if(Preferences::GetDvOutputToFile())
    {
        if(Preferences::GetDvUseStdFileName())
        {
            // Generate standard name
            strFileName << Preferences::GetDvPathStdFileName() << '/';

            wxDateTime tm = wxDateTime::Now();
            strFileName << "smc" << tm.GetYear()
                        << wxString::Format("%02d%02d%02d%02d%02d.txt", tm.GetMonth() + 1, tm.GetDay(),
                                            tm.GetHour(), tm.GetMinute(), tm.GetSecond());

        }
        else
        {
            strFileName = Preferences::GetDvCustomFileName();
        }

        szFileName = strFileName.c_str();
    }
    else if(m_strDatalogOutpFile.IsEmpty())
    {
        // no update necessary
        return true;
    }

    bool bResult = SetDatalogOutputToFile(szFileName, &strErr, appendCBChanged);
    if(!bResult   ||   !strErr.IsEmpty())
    {
        ::wxMessageBox(strErr, (bResult  ?  "WARNING!" : "Error!"), wxOK|wxICON_HAND);

        return false;
    }

    return true;
}


bool SmcMainFrame::SetDatalogOutputToFile(const char* szFileName, wxString* pStrErr, bool appendCBChanged)
{
    if(m_pProgramControl == NULL)
    {
        return false;
    }

//    TestheadConnection* testhead = m_pProgramControl->getTestheadConnection();
//        smcASSERT(testhead);

    // Remove old output client if not the same as 'szFileName'
    EVXAStatus evxaStatus;
    bool bResult = true;

    if(!m_strDatalogOutpFile.IsEmpty()
       &&   (szFileName == NULL
    		 || 0 != m_strDatalogOutpFile.CmpNoCase(szFileName)
    		 || (Preferences::GetDvOutputToFile() && appendCBChanged) )
       )
    {
        evxaStatus = m_pProgramControl->delClient((char*)m_strDatalogOutpFile.c_str(), EV_IO_TYPE_FILE);
        if(evxaStatus != EVXA::OK  &&  evxaStatus !=  EVXA::BACKUP_OK)
        {
            if(pStrErr)
            {
                *pStrErr = wxString::Format("Can not delete client \"%s\":\n   %s",
                                            m_strDatalogOutpFile.c_str(),
                                            m_pProgramControl->getStatusBuffer());
            }

            bResult = false;
        }

        m_strDatalogOutpFile.Empty();
    }

    if(szFileName == NULL   ||   *szFileName == '\0')
    {
        return bResult;
    }

    // Ctreate new client
    char* szNewName;
    const unsigned int maskStreams = ( STDOUT | BOOTUP_MSG | STDERR | SUM | WMAP 
                                            | CHRTZ | EXTVALIDATION | HWT | EV_DLOG );

    bool backUp = true;
    if (Preferences::GetDvOutputToFile() && (Preferences::GetDvUseStdFileName() || Preferences::GetDvAppendToDatalogFile()))
        backUp = false;
    evxaStatus = m_pProgramControl->addClient( (char*)szFileName,
                                               EV_IO_TYPE_FILE,
                                               EV_IO_FLUSH_BEGIN,
                                               maskStreams, // DFLT_FILE_STRM_LIST,
                                               (char*)"",
                                               "SMC+", //( char* )tool_display_name(),
                                               szNewName,
                                               backUp);
    if(evxaStatus !=  EVXA::OK  &&  evxaStatus !=  EVXA::BACKUP_OK)
    {
        if(pStrErr)
        {
            *pStrErr << wxString::Format("Can not add client \"%s\":\n   %s", szFileName,
                                        m_pProgramControl->getStatusBuffer());
        }
        return false;
    }

    m_strDatalogOutpFile = szNewName;

    return true;
}

void SmcMainFrame::OnCloseStdfFiles(wxCommandEvent& event)
{
	smcASSERT(!IsTesterBusy());

	m_eSmcGuiCmd = SMC_CLOSE_STDF_FILES;

	SmcTaskSequencer::getInstance().setBoolParam(SmcTaskSequencer::PARAM_CLOSE_STDF_FILES, true);
	SmcTaskSequencer::getInstance().ExecEvenvTask(SmcTaskSequencer::EXEC_CLOSE_STDF_FILES);
}

void SmcMainFrame::UI_CloseStdfFiles(wxUpdateUIEvent& event)
{
    event.Enable(!IsTesterBusy());
}

void SmcMainFrame::OnResetAllPins(wxCommandEvent& event)
{
	smcASSERT(!IsTesterBusy());

    SmcTesterConfig::getInstance().ResetAllPins();
}

void SmcMainFrame::UI_ResetAllPins(wxUpdateUIEvent& event)
{
    event.Enable(!IsTesterBusy()   &&   SmcRoleManager::getInstance().IsFeatureAllowed(eAllowEditPins));
}

int GetSummaryFileExtensionFromName(const wxString& strName);


void SmcMainFrame::DoAutosaveSummary(unsigned int optionalLoopNumber) const
{
		smcASSERT(SmcSignalManager::GetInstance());

	// Force signal processing before getting data from session tree control
	SmcSignalManager::GetInstance()->Raise();

    wxString strFileName = Preferences::GetAutoSummaryFileName(optionalLoopNumber);

    if(!strFileName.IsEmpty())
    {
        int fileType = GetSummaryFileExtensionFromName(strFileName);
            // in this case strFileName supposed to be guaranteed to have valid extension
            smcASSERT(0 <= fileType   &&   fileType < Preferences::ASUM_FMT_TOTAL);
        SaveSummaryFile(strFileName, fileType);
    }
}

wxString SmcMainFrame::GetSetupListFileName()
{
    wxString setupListPath = getenv("HOME");
    wxString strFileName = "";
    if (!setupListPath.IsEmpty())
    {
        strFileName = wxString::Format("/smcplus_%s_setuplist.xml",
                      SmcRoleManager::getInstance().m_arrRoleNames[SmcRoleManager::getInstance().GetDiagRole()]);
    }
    setupListPath += "/.smcplus_config";
    return (setupListPath + strFileName);
}

wxConfigBase* SmcMainFrame::GetConfig()
{
    if (!m_pCfg)
    {
        struct stat st;

        wxString configPath = getenv("HOME");
        wxString configFileName = configPath + "/.smcplus";
        wxString configFileName1 = configPath + "/.smcplus_config";

        if (stat(configFileName1.c_str(), &st) != 0)
        {
            // Directory "/.smcplus_config" or file does not exist
            mkdir(configFileName1.c_str(), 0777);
        }
        else if (S_ISREG(st.st_mode))
        {
            // "/.smcplus_config" is regular file
            // rename "/.smcplus_config" to "/.smcplus_config_" to allow to
            // create directory "/.smcplus_config"
            wxString configFileName1_ = configFileName1 + "_";
            rename(configFileName1.c_str(), configFileName1_.c_str());
            mkdir(configFileName1.c_str(), 0777);
        }
        wxString strNewConfigFileName = configFileName1 + "/smcplus.conf";
        if (stat(configFileName.c_str(), &st) == 0 && S_ISREG(st.st_mode))
        {
            // file .smcplus exists, so move it into .smcplus_config/smcplus.conf
            rename(configFileName.c_str(), strNewConfigFileName.c_str());
        }
        m_pCfg = new wxFileConfig(strNewConfigFileName, "", strNewConfigFileName, "", wxCONFIG_USE_LOCAL_FILE|wxCONFIG_USE_SUBDIR);
//        wxFileInputStream stream1(configFileName1 + "/smcplus.conf");
//        m_pCfg = new wxFileConfig(stream1);
        wxConfigBase::Set(m_pCfg);
    }

    assert (m_pCfg);

    return m_pCfg;
}

wxString SmcMainFrame::SessionCurrentStatus(unsigned int uiCurrLoop, wxString& strLoadboatd, wxString& strCages, int iCurrLbTask, unsigned int uiLbTasks)
{
	SmcGuiDataManager* pDataManager = SmcGuiDataManager::GetInstance();
	smcASSERT(pDataManager);

	// Get Number of Loops set information
	unsigned int uiLoops = pDataManager->GetLoopsNumber();
	wxString strStatus;

	if(uiLoops!=1)
		strStatus += wxString::Format("Loop %d:%d ",uiCurrLoop+1, uiLoops);
	if(!strLoadboatd.IsEmpty())
		strStatus += wxString::Format(" LB:%s",strLoadboatd.c_str());
	if(!strCages.IsEmpty())
		strStatus += wxString::Format(" TH:%s",strCages.c_str());
	strStatus += wxString::Format(" Task %d:%d ", iCurrLbTask+1, uiLbTasks);

	return strStatus;
}

bool SmcMainFrame::ExitQuestion(bool canVeto)
{
    if (getenv("START_FROM_START_DIAG"))
    {
        // SPR 139121:  The message displayed must vary, depending on whether
        // the user request is exit SMC+, or restart_tester.
        std::string tester("tester");
        if (SmcTesterConfig::getInstance().isSimulation()) {
            tester = "simulator";
        }
        const std::string restart_message = "During Restart Tester the SMC will exit and restart.\n"
                                            "Do you want to kill the " + tester + " before the SMC exits?";
        const std::string exit_message    = "Do you want to kill the " + tester + " before exiting?";
        const std::string restart_title   = "Restart SMC+";
        const std::string exit_title      = "Exit SMC+";
        int style = wxYES_NO|wxICON_QUESTION;

		if(canVeto)
			style |= wxCANCEL;
        int answer = 0;
        if (m_autoStartStop)
        {
            answer = wxYES;
        }
        else
        {
		     answer = ::wxMessageBox((m_restart_tester ? restart_message : exit_message),
                    (m_restart_tester ? restart_title : exit_title),
                    style);
        }

		if (answer == wxCANCEL )
		{
			if(m_restart_tester) {
				m_restart_tester = false;
				((SmcApplication*)wxTheApp)->setStartDiagsCmd("");
			}
			return false;
		}

        ((SmcApplication*)wxTheApp)->SetRestartTester(answer == wxNO ? SMC_EXIT_UNLOAD_NO_RT : SMC_EXIT_UNLOAD_RT);
    }
	else if(canVeto && SmcExecNotifier::getInstance().currGltCommand()!=GTL_NA)
	{
		if(wxMessageBox("The current processing command will be canceled.\nDo you want to exit?",
						"Exit SMC+",
						wxYES_NO | wxICON_QUESTION,
						this) == wxNO) {
			return false;
		}
	}

	return true;
}

void SmcMainFrame::LoadInstrAndLbSelection()
{
	wxString strPerRole("/PerRoleSettings/");
	strPerRole += SmcRoleManager::getInstance().m_arrRoleNames[SmcRoleManager::getInstance().GetDiagRole()];

	wxConfigBase* pConfig = SmcMainFrame::GetConfig();
	int i, j;

	wxString strInventory = strPerRole + "/Inventory";

	bool bSelected;
	ArrayOfUInts arrCages;
	SmcTesterConfig::getInstance().getTesterCages(arrCages);
		smcASSERT(SmcSlotEmptyPinSetDetector::GetInstance());
		smcASSERT(SmcGuiDataManager::GetInstance());

	for (i = 0; i < arrCages.GetCount(); ++i)
	{
		ArrayOfUInts arrSlots;
		SmcTesterConfig::getInstance().getTesterCageSlots(arrCages[i], arrSlots);
		for (j = 0; j < arrSlots.GetCount(); ++j)
		{
			// read given cage and slot instrument properties from tester config
			wxString strCurInstName;
			wxString strCurInstrPartNo;
			wxString strCurSerialNo;
			SmcTesterConfig::getInstance().getSlotInstrInfo(arrCages[i], arrSlots[j], strCurInstName, strCurInstrPartNo, strCurSerialNo);

			// read given cage and slot instrument properties from configuration file
			wxString strInstName;
			wxString strInstrPartNo;
			wxString strSerialNo;
			pConfig->Read(wxString::Format("%s/Cage%d/Slot%d/instrument", strInventory.c_str(), arrCages[i], arrSlots[j]), &strInstName, "");
			pConfig->Read(wxString::Format("%s/Cage%d/Slot%d/part_nm", strInventory.c_str(), arrCages[i], arrSlots[j]), &strInstrPartNo, "");
			pConfig->Read(wxString::Format("%s/Cage%d/Slot%d/serial_nm", strInventory.c_str(), arrCages[i], arrSlots[j]), &strSerialNo, "");

			bSelected = strInstName.Cmp(strCurInstName) == 0 &&
						strInstrPartNo.Cmp(strCurInstrPartNo) == 0 &&
						strSerialNo.Cmp(strCurSerialNo) == 0;

			if(bSelected)
			{
				if(!SmcTesterConfig::getInstance().IsSlotPinGroupExist(arrSlots[j]))
				{
						smcASSERT(SmcGuiDataManager::GetInstance()->GetSlotObj(arrSlots[j]));
						smcASSERT(SmcGuiDataManager::GetInstance()->GetSlotObj(arrSlots[j])->GetInstrument());
					// Check if there are tasks targeting to this slot
					if(SmcGuiDataManager::GetInstance()->GetSlotObj(arrSlots[j])->GetInstrument()->HasTargetTasks())
					{
						// force unselection of that slot
						bSelected = false;

						SmcSlotEmptyPinSetDetector::GetInstance()->ReportEmptySlot(arrSlots[j]);
					}
				}

				if(bSelected)
				{
					wxString strSelPins;
					pConfig->Read(wxString::Format("%s/Cage%d/Slot%d/sel_pins", strInventory.c_str(), arrCages[i], arrSlots[j]), &strSelPins, "");
					SmcTesterConfig::getInstance().setSelSlotPinSel(arrCages[i], arrSlots[j], strSelPins);
				}
			}

			SmcTesterConfig::getInstance().slotSelect(arrCages[i], arrSlots[j], bSelected);
		}
	}

    LoadAssociatedPins(pConfig, strPerRole);

	wxString strLb = strPerRole + "/Loadboard/";

	wxString strPath;
	wxString strLbName;
	wxArrayString sarrLoadboards;
	SmcLoadBoardsConfig::getInstance().loadboardsDispLst(sarrLoadboards);
	for(i = 0; i < sarrLoadboards.GetCount(); ++i)
	{
		strLbName = sarrLoadboards[i];
		//strLbName.Replace(" ", "_", true);
		strPath = strLb + strLbName + "/selected";
		pConfig->Read(strPath, &bSelected, false);

		SmcLoadBoardsConfig::getInstance().loadboardSelect(sarrLoadboards[i], bSelected);
	}


	SmcSlotEmptyPinSetDetector::GetInstance()->Check();
}

void SmcMainFrame::SaveInstrAndLbSelection()
{
    wxString strPerRole("/PerRoleSettings/");
    strPerRole += SmcRoleManager::getInstance().m_arrRoleNames[SmcRoleManager::getInstance().GetDiagRole()];

	wxConfigBase* pConfig = SmcMainFrame::GetConfig();
    int i, j;

	wxString strInventory = strPerRole + "/Inventory";
	ArrayOfUInts arrCages;
    SmcTesterConfig::getInstance().getTesterCages(arrCages);
    for (i = 0; i < arrCages.GetCount(); ++i)
    {
        ArrayOfUInts arrSlots;
        SmcTesterConfig::getInstance().getTesterCageSlots(arrCages.Item(i), arrSlots);
        for (j = 0; j < arrSlots.GetCount(); ++j)
        {
            wxString strInstrName;
            wxString strInstrPartNo;
            wxString strSerialNo;
            SmcTesterConfig::getInstance().getSlotInstrInfo(arrCages.Item(i), arrSlots.Item(j), strInstrName, strInstrPartNo, strSerialNo);

			if (SmcTesterConfig::getInstance().isSlotSelected(arrCages.Item(i), arrSlots.Item(j))){
				pConfig->Write(wxString::Format("%s/Cage%d/Slot%d/instrument", strInventory.c_str(), arrCages.Item(i), arrSlots.Item(j)), strInstrName);
				pConfig->Write(wxString::Format("%s/Cage%d/Slot%d/part_nm", strInventory.c_str(), arrCages.Item(i), arrSlots.Item(j)), strInstrPartNo);
				pConfig->Write(wxString::Format("%s/Cage%d/Slot%d/serial_nm", strInventory.c_str(), arrCages.Item(i), arrSlots.Item(j)), strSerialNo);
				pConfig->Write(wxString::Format("%s/Cage%d/Slot%d/sel_pins", strInventory.c_str(), arrCages.Item(i), arrSlots.Item(j)),
							   SmcTesterConfig::getInstance().getSelSlotPins(arrCages.Item(i), arrSlots.Item(j)));
			}
        }
    }

    SaveAssociatedPins(pConfig, strPerRole);

	wxString strLb = strPerRole + "/Loadboard/";
    wxString strPath;
    wxString strLbName;
    wxArrayString sarrLoadboards;
    SmcLoadBoardsConfig::getInstance().loadboardsDispLst(sarrLoadboards);
    for(i = 0; i < sarrLoadboards.GetCount(); ++i)
    {
		if(SmcLoadBoardsConfig::getInstance().isLoadboardSelected(sarrLoadboards[i])) {
			strLbName = sarrLoadboards[i];
			//strLbName.Replace(" ", "_", true);
			strPath = strLb + strLbName + "/selected";
			pConfig->Write(strPath, true);
		}
    }
}


void SmcMainFrame::SaveAssociatedPins(wxConfigBase* pConfig, const wxString& strRoleSection)
{
    int i, j;

    wxString strSection = strRoleSection + "/AssociatedHwPins";
    ArrayOfUInts arrCages;
    SmcTesterConfig::getInstance().getTesterCages(arrCages);
    for (i = 0; i < arrCages.GetCount(); ++i)
    {
        ArrayOfUInts arrSlots;
        SmcTesterConfig::getInstance().getTesterCageSlots(arrCages.Item(i), arrSlots);
        for (j = 0; j < arrSlots.GetCount(); ++j)
        {
            SmcBoard* pBoard = SmcTesterConfig::getInstance().getSlot(arrSlots[j]);
            if (pBoard   &&   !pBoard->hasDefaultAssocHwPins())
            {
                wxString strAssocHwPins = pBoard->getSlotAssocHwPins();

                wxString strInstrName;
                wxString strInstrPartNo;
                wxString strSerialNo;
                SmcTesterConfig::getInstance().getSlotInstrInfo(arrCages.Item(i), arrSlots.Item(j), strInstrName, strInstrPartNo, strSerialNo);

                pConfig->Write(wxString::Format("%s/Cage%d/Slot%d/instrument", strSection.c_str(), arrCages.Item(i), arrSlots.Item(j)), strInstrName);
                pConfig->Write(wxString::Format("%s/Cage%d/Slot%d/part_nm", strSection.c_str(), arrCages.Item(i), arrSlots.Item(j)), strInstrPartNo);
                pConfig->Write(wxString::Format("%s/Cage%d/Slot%d/serial_nm", strSection.c_str(), arrCages.Item(i), arrSlots.Item(j)), strSerialNo);
                pConfig->Write(wxString::Format("%s/Cage%d/Slot%d/assoc_HW_pins", strSection.c_str(), arrCages.Item(i), arrSlots.Item(j)), strAssocHwPins);
            }
        }
    }
}


void SmcMainFrame::LoadAssociatedPins(wxConfigBase* pConfig, const wxString& strRoleSection)
{
    int i, j;

    wxString strSection = strRoleSection + "/AssociatedHwPins";

    ArrayOfUInts arrCages;
    SmcTesterConfig::getInstance().getTesterCages(arrCages);
        smcASSERT(SmcSlotEmptyPinSetDetector::GetInstance());
        smcASSERT(SmcGuiDataManager::GetInstance());

    for (i = 0; i < arrCages.GetCount(); ++i)
    {
        ArrayOfUInts arrSlots;
        SmcTesterConfig::getInstance().getTesterCageSlots(arrCages[i], arrSlots);
        for (j = 0; j < arrSlots.GetCount(); ++j)
        {
            wxString strAssocHwPins;
            wxString strSlotPath = wxString::Format("%s/Cage%d/Slot%d", strSection.c_str(), arrCages[i], arrSlots[j]);

            if(pConfig->Read(wxString::Format("%s/assoc_HW_pins", strSlotPath.c_str()), &strAssocHwPins))
            {// read given cage and slot instrument properties from tester config
                wxString strCurInstName;
                wxString strCurInstrPartNo;
                wxString strCurSerialNo;
                SmcTesterConfig::getInstance().getSlotInstrInfo(arrCages[i], arrSlots[j], strCurInstName, strCurInstrPartNo, strCurSerialNo);

                // read given cage and slot instrument properties from configuration file
                wxString strInstName;
                wxString strInstrPartNo;
                wxString strSerialNo;

                pConfig->Read(wxString::Format("%s/instrument", strSlotPath.c_str()), &strInstName, "");
                pConfig->Read(wxString::Format("%s/part_nm", strSlotPath.c_str()), &strInstrPartNo, "");
                pConfig->Read(wxString::Format("%s/serial_nm", strSlotPath.c_str()), &strSerialNo, "");

                // Check if the slot still contains the same board
                if (0 == strInstName.Cmp(strCurInstName)   &&   0 == strInstrPartNo.Cmp(strCurInstrPartNo)   &&  0 == strSerialNo.Cmp(strCurSerialNo))
                {
                    if(!SmcTesterConfig::getInstance().IsSlotPinGroupExist(arrSlots[j]))
                    {
                        SmcSlotEmptyPinSetDetector::GetInstance()->ReportEmptySlot(arrSlots[j]);
                    }
                    else
                    {
                        SmcTesterConfig::getInstance().setSelAssocHwPins(arrCages[i], arrSlots[j], strAssocHwPins);
                    }
                }
            }
        }
    }
}

std::string SmcMainFrame::getArchName()
{
    std::string archName;

    utsname buf;
    if (uname(&buf) == 0)
    {
        // Reformat the parts to match the format we want.

        for (char* ptr = buf.sysname; *ptr; ++ptr)
            *ptr = tolower(*ptr);

        for (char* ptr = buf.release; *ptr; ++ptr)
        {
            if (*ptr == '-')
            {
                *ptr = 0;
                break;
            }
        }

        // Put all the parts together.

        archName = buf.machine;
        archName += "_";
        archName += buf.sysname;
        archName += "_";
        archName += buf.release;
    }

    return archName;
}
