/***************************************************************************
        Copyright (C) Trillium A Division of LTX 1989. All rights reserved.

        Module:  enVisionInit.cxx

        Created: Mon Aug  9 13:22:26 PDT 1993  Bob Quinn

        Purpose: This file contains the routines to initialize the
                 interface for use with enVision.

        Coding and Maintenance Information:
            See tr_error.doc

        History:
            bq   08/09/93  initial version under motif.
            yux  05/10/00  errorTool improvement
 ***************************************************************************/
#include <unistd.h>
#include <signal.h>
#include <sys/stat.h>
#include <X11/keysym.h>
#include <Xm/ToggleB.h>
#include <Xm/SelectioB.h>
#include <Xm/Text.h>
#include <globalWid.h>
//#include <char_list_xt.hxx>
//#include <ev_motif_common.hxx>
#include <common_code.hxx>
#include <fm_tool_help.h>
#include <tr_error.h>
//#include <mtplib/mtp_client.hxx>
#include <mtplib/nicif_client.hxx>
#include <stdlib.h>

#include <include/util.h>

#include <include/cmds.h>
#include "include/ltxprint.hxx"
// SPR LTXun 13457 [dls]
// end SPR LTXun 13457 [dls]
//#include <evxa/StateNotification.hxx>
#include "include/cmd_text.h"

// For EVX_OPERATION_MODE

#include <chrono>

inline int current_time_in_milliseconds()
{
    auto now = std::chrono::system_clock::now();
    auto duration = now.time_since_epoch();
    return std::chrono::duration_cast<std::chrono::milliseconds>(duration).count();
}

///#define VALMESS 1 // for vals special debugging functions... 
 

#ifdef VALMESS
FILE *valmess = NULL; //1-22-10, 127379 VG
#endif

//***** External Functions *********//
  //EXTERN_FUNCTION(  char *tr_get_error_log_filename, (void));
static void setup_local_save_file();
static void create_popup_menu(Widget parent);
char* tr_get_error_log_filename();

MSGHEAD advisory_list, // UTL_ERR_ADVISORY: no button, no pop up
  error_list,          // UTL_ERR_WARNING:  no button, but pop up
// continue_list, obselete in 116713
  ok_list,             // UTL_ERR_DIALOG_OK: 1 button, OK
  yes_no_list,         // UTL_ERR_DIALOG_YES_NO: 5 buttons, Yes, Yes to All, No, No to All and Reset
  severe_list,         // UTL_ERR_CRITICAL: no button, but pop up
//  xsevere_list, obselete in 116713
  fatal_list;          // UTL_ERR_FATAL:    1 button called Reset

struct msgid_node *msgid_list;
MSGHEAD *current_list;
static char *advmsg = NULL;         /* advisory messages are multiple lines */
static int advcount = 0;            /* total lines of advisory messages */
//static int loaded_notification = 0; /* if we got the EVX_PROGRAM_LOADED notification */

extern Display *DisplayP;
Window WindowID;
extern char *program_name;
Widget top_shell;
Widget popup_menu;
Cursor watch_cursor = 0; // 5-2-94 VG
//Pixmap tool_icon_pixmap = NULL; // 5-2-94 VG
Pixmap ltx_bm_pixmap = 0;
Pixmap hand_pixmap = 0;
Pixmap fatal_pixmap = 0;
Pixmap severe_pixmap = 0;
Pixmap error_pixmap = 0;
Pixmap warning_pixmap = 0;
Pixmap information_pixmap = 0;
Pixmap question_pixmap = 0;

XtAppContext errorToolContext = 0;  // initialized in enVisionInit
SOCK_IPC *evxio_sock = NULL;  //initialized in setupServerLoop
SOCK_IPC *nicif_sock = NULL; //make it global so we only need one connection to nicif for anything

//extern int SaveLocalErrors;
char local_save_file[2048];
FILE *localSaveFileFP = NULL;
extern int errorHead;
extern char errorTesterName[1024];
extern EVX_OPERATION_MODE cur_op_mode;
extern FILE *errToolLogFP;

//temp name for print
char temp_print_file[100] = "";
int xdef_level_setting = 1; // 97976 

// 137618 does window manager enforce Focus Stealing Prevention
void centos_54_ontop_setting(Display *display, Widget frame ); // gnome fsp 
void check_kde_fsp_user_setting(); // 137618 check kde desktop errortool rule

// 140798 errors in a loop are uncontrollable VG
bool FloodMode = false; // enable for error flood handling
bool ErrorFlooding = false; // boolean set when error interval triggers
int ErrorFloodInterval = 1234; // interval trip point in milliseconds
int ErrorFloodCount = 0; // how many successive times have we tripped?
int64_t last_error_post = 0; // when did the last error message come in?


/**
 * delay in milliseconds before the errorTool actually
 * deconifies and raises.  Done for SPR109166 to prevent
 * successive deiconify requests on linux leaving the errorTool
 * window concealed under other windows, possibly leaving other
 * tools frozen while errorTool is concealed and prompting for
 * a response.
 * 
 */
#define ERROR_TOOL_DEICONIFY_TOOL_PAUSE 250
/**
 * Flag to indicate that a deiconifcation request is already
 * pending.  Armed when a deiconfifcation reqest is made,
 * disarmed when the window raise is actually submitted to the
 * XServer.
 */
bool ErrorToolDeiconifyPending = false ;

extern void show_warning_message(const char *, ...);
extern void popup_callback(Widget, XtPointer, XtPointer); //in callbacks-c.cxx
extern void keybtn_action(Widget, XEvent*, String*, unsigned int*); //in callbacks-c.cxx
void nobutton_cb_r(ErrorAckMode ack_mode ); // 116713
void dismiss();

//define the response type for "yes to all", although we defined every possible
//user response here, we'll probably only use yesno_yes/yesno_no pair and continue1

typedef enum response_type {
    no_response = 0,
    yesno_yes,
    yesno_no,
    resetconti_reset,
    resetconti_conti,
    resetabort_reset,
    resetabort_abort,
    continue1,
    acknowledge,
    last_response
} RESPONSE_TYPE;        
    
static Boolean yesToAll[last_response] = { False, False, False, False, False,
                                           False, False, False, False };
//the keys used to store "yesToAll" info, currentKey is used to store the
//current error infomation, yesToAllKeys is used to store all keys that have
//been marked as "yesToAll". A key has the following structure
//removed the error type (it can be of only one type from a given file:lineno combination - yufeng 07/12/2004)
//      tool:file:lineno
//          tool - the tool name where error happens
//          file - the file name where error happens
//        lineno - the lineno in the file where error happens
char *LoadTimeYesToAllKeys = NULL;
char *RunTimeYesToAllKeys = NULL;
char *EditTimeYesToAllKeys = NULL;
static std::string currentKey;
// SPR LTXun13457 [dls] toolHint affects error behavior of other tools
EV_ErrorStatus::HINT toolHint = ev_get_error_hint();// Set initial behavior to DEFAULT
// end SPR LTXun13457 [dls]
//error time info
Error_Time errorTime = LoadTime;

//these variables are used to record the total number of error messages, total
//number of expanded messages and collapsed messages respectively
int total_msg_num = 0;
int expanded_msg_num = 0;
int collapsed_msg_num = 0;


//an object of ErrorToolStateNotification
//static ErrorToolStateNotification *errorStateNotification = NULL;
#ifdef VALMESS
const char* currentlist2str( MSGHEAD *list )
{
  if ( list == &advisory_list ) return "advisory_list"; // UTL_ERR_ADVISORY: no button, no pop up
  if ( list == &error_list ) return "error_list";   // UTL_ERR_WARNING:  no button, but pop up
  if ( list == &ok_list ) return "ok_list";         // UTL_ERR_DIALOG_OK: 1 button, OK
  if ( list == &yes_no_list ) return "yes_no_list"; // UTL_ERR_DIALOG_YES_NO: 5 buttons, Yes, Yes to All, No, No to All and Reset
  if ( list == &severe_list ) return "severe_list"; // UTL_ERR_CRITICAL: no button, but pop up
  if ( list == &fatal_list ) return "fatal_list";   // UTL_ERR_FATAL:    1 button called Reset
  return "NotAList";
}

const char* severity2str( int sever )
{
  if ( sever == UTL_ERR_ADVISORY) return "UTL_ERR_ADVISORY";
  if ( sever == UTL_ERR_DIALOG_YES_NO ) return "UTL_ERR_DIALOG_YES_NO";
  if ( sever == UTL_ERR_DIALOG_OK ) return "UTL_ERR_DIALOG_OK";
  if ( sever == UTL_ERR_WARNING ) return "UTL_ERR_WARNING";
  if ( sever == UTL_ERR_CRITICAL ) return "UTL_ERR_CRITICAL";
  if ( sever == UTL_ERR_FATAL ) return "UTL_ERR_FATAL";
  return "UNKNOWNS";
}

const char* priority2str( int pr )
{
  if ( pr == ADV_PRIORITY ) return "ADV_PRIORITY";
  if ( pr == CONTI_PRIORITY ) return "CONTI_PRIORITY";
  if ( pr == SEVERE_PRIORITY ) return "SEVERE_PRIORITY";
  if ( pr == FATAL_PRIORITY ) return "FATAL_PRIORITY";
  return "UNKNOWNP";
}

const char* button2str( int butt )
{
  if ( butt == NO_BUTTON_PRESS) return "NO_BUTTON_PRESS"; //-1
  if ( butt == YES_BUTTON) return "YES_BUTTON";           //0
  if ( butt == YES_NO_BUTTON) return "YES_NO_BUTTON";     //0

  if ( butt == NO_BUTTON) return "NO_BUTTON";             //1
  if ( butt == RESET_CONTI_BUTTON) return "RESET_CONTI_BUTTON"; //1

  if ( butt == RESET_BUTTON) return "RESET_BUTTON";       //2
  if ( butt == RESET_ABORT_BUTTON) return "RESET_ABORT_BUTTON"; //2

  if ( butt == CONT_BUTTON) return "CONT_BUTTON";         //3
  if ( butt == CONTI_BUTTON) return "CONTI_BUTTON";       //3

  if ( butt == CONT1_BUTTON) return "CONT1_BUTTON";       //4
  if ( butt == BLANK_BUTTON) return "BLANK_BUTTON";       //4

  if ( butt == ACK_BUTTON) return "ACK_BUTTON";           //5
  if ( butt == CLEAR_BUTTON) return "CLEAR_BUTTON";       //6
  if ( butt == ABORT_BUTTON) return "ABORT_BUTTON";       //7
  if ( butt == RESET1_BUTTON) return "RESET1_BUTTON";     //8
  if ( butt == YES_ALL_BUTTON) return "YES_ALL_BUTTON";   //9
  if ( butt == NO_ALL_BUTTON) return "NO_ALL_BUTTON";     //10
  if ( butt == CONT_ALL_BUTTON) return "CONT_ALL_BUTTON"; //11

  return "wtfbutton";
}

void vdump_msg()
{
  int nn=0;
  MSGNODE *p = NULL;
  char *fake = NULL;
  int ii=33;

  if (advisory_list.head != NULL) 
    {
      p = advisory_list.head;
      while (p != NULL) 
	{
	  fake = strdup( EV_NS(p->msg.message) );
	  fake [ii+0] = '.'; fake [ii+1] = '.'; fake [ii+2] = '.'; fake [ii+3] = '\0';
	  if (valmess) //1-22-09
	  fprintf (valmess, "VALMESS   vdump_msg() advisory_list[%d] %s %s L%d\n",
		   nn, EV_NS(p->msg.severity), fake, __LINE__  );
	  free (fake);
	  nn++;
	  p = p->next;
	}
    }
  nn=0;
  if (ok_list.head != NULL)
    {
      p = ok_list.head;
      while (p != NULL) 
	{
	  fake = strdup( EV_NS(p->msg.message) );
	  fake [ii+0] = '.'; fake [ii+1] = '.'; fake [ii+2] = '.'; fake [ii+3] = '\0';
	  if (valmess) //1-22-09
	  fprintf (valmess, "VALMESS   vdump_msg() ok_list[%d] %s %s L%d\n", 
		   nn, EV_NS(p->msg.severity), fake, __LINE__ );
	  free (fake);
	  nn++;
	  p = p->next;
	}
    }
  nn=0;
  if (yes_no_list.head != NULL)
    {
      p = yes_no_list.head;
      while (p != NULL) 
	{
	  fake = strdup( EV_NS(p->msg.message) );
	  fake [ii+0] = '.'; fake [ii+1] = '.'; fake [ii+2] = '.'; fake [ii+3] = '\0';
	  if (valmess) //1-22-09
	  fprintf (valmess, "VALMESS   vdump_msg() yes_no_list[%d] %s %s L%d\n", 
		   nn, EV_NS(p->msg.severity), fake, __LINE__ );
	  free (fake);
	  nn++;
	  p = p->next;
	}
    }
  nn=0;
  if (error_list.head != NULL) 
    {
      p = error_list.head;
      while (p != NULL)
	{
	  fake = strdup( EV_NS(p->msg.message) );
	  fake [ii+0] = '.'; fake [ii+1] = '.'; fake [ii+2] = '.'; fake [ii+3] = '\0';
	  if (valmess) //1-22-09
	  fprintf (valmess, "VALMESS   vdump_msg() error_list[%d] %s %s L%d\n",
		    nn,EV_NS(p->msg.severity), fake, __LINE__ );
	  free (fake);
	  nn++;
	  p = p->next;
	}
    }
  nn=0;
  if (severe_list.head != NULL) 
    {
      p = severe_list.head;
      while (p != NULL)
	{
	  fake = strdup( EV_NS(p->msg.message) );
	  fake [ii+0] = '.'; fake [ii+1] = '.'; fake [ii+2] = '.'; fake [ii+3] = '\0';
	  if (valmess) //1-22-09
	  fprintf (valmess, "VALMESS   vdump_msg() severe_list[%d] %s %s L%d\n", 
		    nn,EV_NS(p->msg.severity), fake, __LINE__ );
	  free (fake);
	  nn++;
          p = p->next;
	}
    }
  nn=0;
  if (fatal_list.head != NULL)
    {
      p = fatal_list.head;
      while (p != NULL) 
	{
	  fake = strdup( EV_NS(p->msg.message) );
	  fake [ii+0] = '.'; fake [ii+1] = '.'; fake [ii+2] = '.'; fake [ii+3] = '\0';
	  if (valmess) //1-22-09
	  fprintf (valmess, "VALMESS   vdump_msg() fatal_list[%d] %s %s L%d\n", 
		    nn,EV_NS(p->msg.severity), fake, __LINE__ );
	  nn++;
	  free (fake);
	  p = p->next;
	}
    }
  if (valmess) fflush(valmess); // 7-26-10

}





#endif

//135914 support to tell if errortool is already opened.
bool IsWindowNormal()
{
  if (DisplayP == NULL ) return false;
  XWindowAttributes attr;
  if ( XGetWindowAttributes(DisplayP, XtWindow(top_shell), &attr) != 0 )
    {
      if (attr.map_state == IsViewable )
	return true;
    }
  return false;
}

/****************************************************************************
 *    enVisionInit() : initialize interface for use with enVision.
 ***************************************************************************/

/**************************************************************************
This function is used to make the connection to evxio.
***************************************************************************/
boolean connectToEvxio(SOCK_IPC *the_socket)
{
  STS sts;
  boolean connectionOk = FALSE;
  int tryCount = 0;  //try for up to 60 seconds

  while ((connectionOk == FALSE) && (tryCount < 60)) {
    sts.clear();
    the_socket->setup(errorTesterName, eEvxioErrorTool, sts);
    if(sts.ok()) { // made connection with evxio
      EVX_ERROR_CONNECTION err_conn = EVX_ERR_CONNECT_INTERNAL; // tell evxio this is an internal connection
      write(the_socket->sid(), &errorHead, sizeof(errorHead));
      write(the_socket->sid(), &err_conn, sizeof(err_conn));
      connectionOk = TRUE;    
    }
    else { // did not connect with evxio so try again
      //just keep trying as long as optool is up
      //tryCount ++; 
      sleep (1);
    }
  }

  if(connectionOk == TRUE) {
    return TRUE;
  }
  else { //did not connect to evxio
    if (errToolLogFP)
      fprintf(errToolLogFP, "ERROR errorTool connectToEvxio setup: %s\n", sts.msg());
  }

  return FALSE;
}

/*********************************************************
 * void state_notification_proc(XtPointer, int *sid, XtInputId *)
 *
 * Check for state notification
 */
/*void state_notification_proc(XtPointer, int *sid, XtInputId *)
    {
    errorStateNotification->respond(*sid);
    }*/


/***********************************************************************
This function is used to add the connection to evxio to the x select loop
for errorTool.
************************************************************************/
void setupServerLoop()
{

  if(evxio_sock != NULL) {//delete evxio connection and create a new one.
    delete evxio_sock;
    evxio_sock = NULL;
  }

  evxio_sock = new SOCK_IPC();
  if(connectToEvxio(evxio_sock) == FALSE) {
    if (errToolLogFP)
      fprintf(errToolLogFP, "ERROR errorTool enVisionInit could not connect to evxio.\n");
    exit (0);
  }
  else {
    XtAppAddInput(errorToolContext, evxio_sock->sid(),(XtPointer)XtInputReadMask,
		  check_for_errors, evxio_sock);
  }
}


static boolean
acknowledge_message (ErrorAckMode ack_mode, MSGNODE *m_node)
{
    // if using ACK_TOOL, only acknowledge if the toolname does not start
    // with evtc.  If this proves unreliable, we can simply add this
    // information to msgrec, and only this routine's logic would need to be
    // changed.  2004-07-27 jhj (for spr 89541)
    const char *exec_proc = "evtc";
    const char *evrt_proc = "evrt"; // 116713 
    boolean was_evtc = false;
    boolean was_evrt = false;
#ifdef VALMESS
	  if (valmess) //1-22-09
 fprintf (valmess, "VALMESS acknowledge_message (%s, %s) L%d\n",
	     ack_mode == ERROR_ACK_NONE ? "ERROR_ACK_NONE" : "ERROR_ACK_TOOL",   
	     m_node ? m_node->msg.toolname : "NONE", __LINE__ );
  if (valmess) fflush(valmess); // 7-26-10
#endif
    switch (ack_mode)
    {
      case ERROR_ACK_NONE :
        return FALSE;
      case ERROR_ACK_TOOL :
	// changed logic a little here, now it will only check the name of
	// the calling process AFTER it checks to see if m_node is valid
	// (can anyone say core if it checks nad m_node isnt valid anyway?) VG
	if ( m_node )
	  {
	    was_evtc = (strncasecmp(m_node->msg.toolname, exec_proc, 4) != 0);
	    was_evrt = (strncasecmp(m_node->msg.toolname, evrt_proc, 4) != 0);
// 	    was_evtc = (strncasecmp(m_node->msg.toolname, exec_proc, strlen(exec_proc)) != 0);
// 	    was_evrt = (strncasecmp(m_node->msg.toolname, evrt_proc, strlen(evrt_proc)) != 0);
 	    if ( was_evtc && was_evrt )
	      {
#ifdef VALMESS
	  if (valmess) //1-22-09
 fprintf (valmess, "VALMESS acknowledge_message (%s, %s) is evtc|evrt == true L%d\n",
	     ack_mode == ERROR_ACK_NONE ? "ERROR_ACK_NONE" : "ERROR_ACK_TOOL",   
	  m_node ? m_node->msg.toolname : "NONE", __LINE__  );
  if (valmess) fflush(valmess); // 7-26-10
#endif
		return true;
	      }
	    else return false;
	  }
        return FALSE;
    }
    return TRUE; // ERROR_ACK_ALL
}

static void
send_reply(WORD dest, err_recv_rec &reply)
{
  STS sts;

#ifdef VALMESS
	  if (valmess) //1-22-09
	    fprintf (valmess, "VALMESS send_reply() entry L%d\n", __LINE__  );
	  if (valmess) fflush(valmess); // 7-26-10
#endif
  if(evxio_sock != NULL) {
    IPC_MSG msg;
    sts.clear();
    msg.write_msg(evxio_sock, dest, MTP_ERROR_RESPONSE, errorHead, STS_OK, sts);
    if(!sts.ok()) {
      if (errToolLogFP)        
        fprintf(errToolLogFP, "ERROR errorTool send_reply write_msg: %s\n", sts.msg());
#ifdef VALMESS
	  if (valmess) //1-22-09
      fprintf (valmess, "VALMESS send_reply() ERROR errorTool send_reply write_msg: %s L%d\n", sts.msg(), __LINE__  );
#endif
      return;
    }
    sts.clear();
    msg.write_data(&reply, sizeof(reply),sts);
    if(!sts.ok()) {
      if (errToolLogFP)        
        fprintf(errToolLogFP, "ERROR errorTool send_reply write_data: %s\n", sts.msg());
#ifdef VALMESS
	  if (valmess) //1-22-09
      fprintf (valmess, "VALMESS send_reply() ERROR errorTool send_reply write_data: %s l%d\n", sts.msg(), __LINE__  );
#endif
      return;
    }
    sts.clear();
    msg.close_write(sts);
    if(!sts.ok()) {
      if (errToolLogFP)        
        fprintf(errToolLogFP, "ERROR errorTool send_reply close_write: %s\n", sts.msg());
#ifdef VALMESS
	  if (valmess) //1-22-09
      fprintf (valmess, "VALMESS send_reply() ERROR errorTool send_reply close_write : %s l%d\n", sts.msg(), __LINE__  );
#endif
      return;
    }
  }
#ifdef VALMESS
	  if (valmess) //1-22-09
      fprintf (valmess, "VALMESS send_reply() exit L%d\n", __LINE__  );
  if (valmess) fflush(valmess); // 7-26-10
#endif
}

// add map calback to edit menu. this fixes a bug that once 
// you use the clear entry, the menu grays and never ungrays 127379
void edit_map_callback( Widget, XtPointer, XtPointer )
{
  // sbadalya 142915 02-06-2015
  updateEditMenuItems();
}

 
void
enVisionInit(Widget /* w */, Widget shell, XtAppContext context)
{
#ifdef VALMESS
  //1-22-10 VG
  valmess = fopen ("valmess.txt", "w"); //1-22-10, 127379 VG
  if (valmess) //1-22-09
    fprintf (valmess, "VALMESS enVisionInit() L%d\n", __LINE__  );
  if (valmess) fflush(valmess); // 7-26-10
#endif
    
  DisplayP = XtDisplay(mainWindow);
  // WindowID = XtWindow (mainWindow); // 119648 04-07-2008 AE - too early to get this XtWindow: result now is 0.
  //InitFMHelpServer(EV_FM_TOOL_RPC_ET); // 9-6-94 VG
  setup_ltx_logo_bitmap();
  setup_hand_bitmap();
  setup_allother_bitmaps();
  //create the popup menu
  create_popup_menu(text);
  
  top_shell = shell;

  SetIconTitle(shell, program_name, 0,0);

  set_indicator_values();

  setup_production_mode();
  
  setup_local_save_file();
  
  init_list();

  // add map calback to edit menu. this fixes a bug that once 
  // you use the clear entry, the menu grays and never ungrays 127379
  if (clearTextButton &&  XtParent(clearTextButton) )
    XtAddCallback( XtParent(clearTextButton), XmNmapCallback, edit_map_callback, (XtPointer)0);
  
  // 137618 check to see if the kde desktop has the rule 
  // for errortool to pop to the top od the window stack 
      check_kde_fsp_user_setting();

  errorToolContext = context;
  setupServerLoop();

  // 140798 give diag users a way to enable this mode
   char *diagmode = getenv("LTXCDIAGMODE");
   if (diagmode)
     { 
       FloodMode = true; // turn on the mode, and report it.
       int range = atoi(diagmode);
       if ( range > 50 && range < 7777 ) // we can adjust the range some
	 ErrorFloodInterval = range;
       addto_text_field(const_cast<char *> ("LTXCDIAGMODE, Diagnostics Mode is enabled."));
     }

  if (FloodMode) //  140798
    {
      last_error_post = current_time_in_milliseconds();
    }

}


void setup_local_save_file()
    {
    local_save_file[0] = '\0';  // LTXtr07896, 5-2-97 VG
    //SaveLocalErrors = XmToggleButtonGetState( saveAllErrorsButton);  // LTXtr07896, 5-2-97 VG
    //XtUnmanageChild( XmSelectionBoxGetChild ( saveAllErrorsBox,
    //                                        XmDIALOG_HELP_BUTTON));
    //first our default one
    static char *ltxhome = getenv("LTXHOME");

    if (ltxhome == NULL)
      sprintf(local_save_file, "/tmp/%s/error.log", EV_NS(errorTesterName) );
    else
      sprintf(local_save_file, "%s/testers/%s/log/error.log", EV_NS(ltxhome), EV_NS(errorTesterName));
    
    //X option override default
    char *xoption = NULL;
    if (xoption = XGetDefault(DisplayP, "errorTool", "saveAllErrorsFile"))
        {
        sprintf (local_save_file, "%s", EV_NS(xoption ));
        TR_DEBUG1(ERROR_PROCESSOR, BIT_5, 0, "got xdefault saveAllErrorsFile = %s", xoption);
        }

    //open this file for update -> each session has a new one
    localSaveFileFP = fopen(local_save_file, "w+");

    //since the file is already opened, use fchmod system call instead of invoke a system command
    if (localSaveFileFP) //for tester, this file needs to be globally readable/writable - yux 05/05/2003
        fchmod (fileno(localSaveFileFP), 0666); //this can avoid error message if any
    }

/****************************************************************************
 *    setup_ltx_logo_bitmap() : Convert the LTX logo in bx with white
 *                              background and black foreground to the
 *                              interface foreground and background.
 ***************************************************************************/

void
setup_ltx_logo_bitmap()
{

   Pixel bg, fg;
   char ltx_bm_file[512];
   Arg wargs[20];
   int argcnt;

   sprintf ( ltx_bm_file, "%s", EV_NS(tr_find_file ( getenv("BITMAP_PATH"), "ltx.bm" ) ));
   XtVaGetValues ( logoBitmap, XmNbackground, &bg,
      XmNforeground, &fg,
      NULL );
   ltx_bm_pixmap = XmGetPixmap ( XtScreen(logoBitmap), ltx_bm_file, fg, bg);

   argcnt=0;
   XtSetArg(wargs[argcnt], XmNbackgroundPixmap, ltx_bm_pixmap); argcnt++;
   XtSetValues ( logoBitmap, wargs, argcnt );

}

/****************************************************************************
 *    setup_hand_bitmap() : Convert the hand bitmap in bx with white
 *                          background and black foreground to the
 *                          interface foreground and background.
 ***************************************************************************/

void
setup_hand_bitmap()
{

   Pixel bg, fg;
   char ltx_bm_file[512];
   Arg wargs[20];
   int argcnt;

   sprintf ( ltx_bm_file, "%s", EV_NS(tr_find_file ( getenv("BITMAP_PATH"), "smallhand.bm" ) ));
   XtVaGetValues ( handBitmap, XmNbackground, &bg,
      XmNforeground, &fg,
      NULL );
   hand_pixmap = XmGetPixmap ( XtScreen(handBitmap), ltx_bm_file, fg, bg);

   argcnt=0;
   XtSetArg(wargs[argcnt], XmNbackgroundPixmap, hand_pixmap); argcnt++;
   XtSetValues ( handBitmap, wargs, argcnt );

}



void
setup_allother_bitmaps()
{

   Pixel bg, fg;
   Colormap cmap;
   XColor newcolor, unused;
   char ltx_bm_file[512] = "";

   XtVaGetValues(messageLabel, XmNcolormap, &cmap, NULL);
   sprintf ( ltx_bm_file, "%s", EV_NS(tr_find_file ( getenv("BITMAP_PATH"), "my_fatal.bm" ) ));
   if (strcmp(ltx_bm_file, EV_NS( (char*) NULL)))
   {
       XtVaGetValues ( handBitmap, //XmNbackground, &bg,
                       XmNforeground, &fg,
                       NULL );
       XAllocNamedColor(XtDisplay(messageLabel), cmap, "red", &newcolor, &unused);
       bg = newcolor.pixel;
       fatal_pixmap = XmGetPixmap ( XtScreen(handBitmap), ltx_bm_file, fg, bg);
   }

   sprintf ( ltx_bm_file, "%s", EV_NS(tr_find_file ( getenv("BITMAP_PATH"), "my_severe.bm" ) ));
   /*XtVaGetValues ( handBitmap, //XmNbackground, &bg,
      XmNforeground, &fg,
      NULL );
   XAllocNamedColor(XtDisplay(messageLabel), cmap, "red", &newcolor, &unused);
   bg = newcolor.pixel;*/
   if (strcmp(ltx_bm_file, EV_NS((char*)NULL)))
       severe_pixmap = XmGetPixmap ( XtScreen(handBitmap), ltx_bm_file, fg, bg);
   
   sprintf ( ltx_bm_file, "%s", EV_NS(tr_find_file ( getenv("BITMAP_PATH"), "my_error.bm" ) ));
   /*XtVaGetValues ( handBitmap, //XmNbackground, &bg,
      XmNforeground, &fg,
      NULL );
   XAllocNamedColor(XtDisplay(messageLabel), cmap, "red", &newcolor, &unused);
   bg = newcolor.pixel;*/
   if (strcmp(ltx_bm_file, EV_NS((char*) NULL)))
       error_pixmap = XmGetPixmap ( XtScreen(handBitmap), ltx_bm_file, fg, bg);

   sprintf ( ltx_bm_file, "%s", EV_NS(tr_find_file ( getenv("BITMAP_PATH"), "my_warning.bm" ) ));
   if (strcmp(ltx_bm_file, EV_NS((char*)NULL)))
   {
       XtVaGetValues ( handBitmap, //XmNbackground, &bg,
                       XmNforeground, &fg,
                       NULL );
       XAllocNamedColor(XtDisplay(messageLabel), cmap, "yellow", &newcolor, &unused);
       bg = newcolor.pixel;
       warning_pixmap = XmGetPixmap ( XtScreen(handBitmap), ltx_bm_file, fg,
                                      bg);
   }

   sprintf ( ltx_bm_file, "%s", EV_NS(tr_find_file ( getenv("BITMAP_PATH"), "my_question.bm" ) ));
   /*XtVaGetValues ( handBitmap, XmNbackground, &bg,
      XmNforeground, &fg,
      NULL );*/
   if (strcmp(ltx_bm_file, EV_NS((char*)NULL)))
       question_pixmap = XmGetPixmap ( XtScreen(handBitmap), ltx_bm_file, fg, bg);

   sprintf ( ltx_bm_file, "%s", EV_NS(tr_find_file ( getenv("BITMAP_PATH"), "my_information.bm" ) ));
   if (strcmp(ltx_bm_file, EV_NS((char*)NULL)))
   {
       XtVaGetValues ( handBitmap, XmNbackground, &bg,
                       XmNforeground, &fg,
                       NULL );
       information_pixmap = XmGetPixmap ( XtScreen(handBitmap), ltx_bm_file, fg,
                                          bg);
   }
}



/****************************************************************************
 *    FindTopShell() : Get the top level shell of the interface.
 ***************************************************************************/

Widget
FindTopShell(Widget start)
{

   Widget p;

   while ( !XtIsShell(start) && (p = XtParent(start)) ) {
      start = p;
   }
   return(start);

}

void
check_for_errors(XtPointer socket_pointer, int*, XtInputId*)
{
  if (FloodMode) //  140798
    {
      int64_t was = last_error_post;
      last_error_post = current_time_in_milliseconds();
      int64_t delta = last_error_post-was;

      if ( delta < ErrorFloodInterval ) // the errors keep comin
	{
	  ErrorFloodCount++;
	  if ( ErrorFloodCount > 10 ) // incoming!
	    {
	      ErrorFlooding = true; // call off the focus dogs.
	    }
	}
      else // a break in the action, revert to normal mode
	{
	  ErrorFloodCount = 0;
	  ErrorFlooding = false;
 	}
    }
 

#ifdef VALMESS
  if (valmess) //1-22-09
    fprintf (valmess, "\nVALMESS check_for_errors() L%d\n", __LINE__ );
  if (valmess) fflush(valmess); // 7-26-10
#endif

   char *indicator_action;
   SOCK_IPC* the_socket = (SOCK_IPC*)socket_pointer;
   IPC_MSG msg;
   DSP_HDR hdr;
   STS sts;
   EVX_OPERATION_MODE new_op_mode;

   msg.read_msg(the_socket, hdr , sts);
   if(!sts.ok()) { //evxio may have gone away.  Try to reconnect
     setupServerLoop();
     return;
   }

   if (errToolLogFP)     
     fprintf(errToolLogFP, "ErrorTool: got command %d (%s)\n", hdr.cmd, dsp_cmd_text(hdr.cmd));
#ifdef VALMESS
   if (valmess) //1-22-09
     fprintf (valmess, "\nVALMESS check_for_errors() got command %d (%s) L%d\n",  hdr.cmd, dsp_cmd_text(hdr.cmd), __LINE__ );
   if (valmess) fflush(valmess); // 7-26-10
#endif
   if (hdr.cmd == MTP_ERROR)
   {
#ifdef VALMESS
     if (valmess) //1-22-09
       fprintf (valmess, "VALMESS check_for_errors() hdr.cmd == MTP_ERROR L%d\n", __LINE__   );
     if (valmess) fflush(valmess); // 7-26-10
#endif
       struct msgrec msgp;
       //for any kind of error, always BELL if it's set
       if ( get_bell_state() )
       {
           TR_DEBUG0( ERROR_PROCESSOR, BIT_5, 0, "tr_main() in loop, ring the bell ");
           XBell(XtDisplay(top_shell), 0);
       }
       else { //if bell is not set, see if other indicator is set
           TR_DEBUG0( ERROR_PROCESSOR, BIT_5, 0, "tr_main() in loop, no bell ");
           if ( indicator_action = get_indicator_action() ) {
               TR_DEBUG1( ERROR_PROCESSOR, BIT_5, 0, "tr_main() in loop, calling system(%s)",
                          indicator_action);
               
               system( indicator_action ); // run command

           }
       }
       sts.clear();
       msg.read_data(&msgp.u, sizeof(msgp.u), sts);
       if (msgp.u.mtype == USER_TYPE)
       {
           if (sts.ok()) msg.read_data(msgp.error_msg, msgp.u.urec.error_msg_size, sts);
           if (sts.ok()) msg.read_data(msgp.sccs, msgp.u.urec.sccs_size, sts);
       }
       else
       {
           if (sts.ok()) msg.read_data(msgp.error_msg, msgp.u.mrec.error_msg_size, sts);
           if (sts.ok()) msg.read_data(msgp.sccs, msgp.u.mrec.sccs_size, sts);
       }
       if(!sts.ok()) {
         if (errToolLogFP)           
           fprintf(errToolLogFP, "ERROR errorTool check_for_error read_data: %s\n", sts.msg());
	 return;
       }
       save_msg(hdr.source, &msgp);

       //for an advisory or log message, because it does not require user response, it can come in a burst,
       //so it's better not to record the error time (since it is not useful anyway), otherwise errorTool
       //and nicif may get into a race condition that causes deadlock - yux 09/02/2003      
       //record the error time info
//        if (!( (msgp.u.mtype == USER_TYPE && (msgp.u.urec.severity == EV_ErrorData::C_NO_LOG ||
//                                              msgp.u.urec.severity == EV_ErrorData::C_ADVISORY)) ||
       if (!( (msgp.u.mtype == USER_TYPE &&
               (msgp.u.urec.severity == UTL_ERR_ADVISORY )) ||
              (msgp.u.mtype == NORMAL_TYPE && (msgp.u.mrec.severity == ERR_NO_LOG ||
                                               msgp.u.mrec.severity == ERR_ADVISORY))))
           get_error_time();
       
       TR_DEBUG0(ERROR_PROCESSOR,BIT_1,0,"tr_error: show msg");
       show_msg();     // display the messages
       TR_DEBUG0(ERROR_PROCESSOR,BIT_1,0,"tr_error: show msg");
       //don't popup errorTool unless errorlevel >= level_value
       //deiconify_tool();  // popup window display
   }
   else if (hdr.cmd == MTP_ERROR_RESPONSE)
   // deal with replies coming from other error tools that are up.
   {
       err_recv_rec reply;
       sts.clear();
       msg.read_data(&reply, sizeof(reply), sts);
       if (!sts.ok())
       {
           if (errToolLogFP)
               fprintf(errToolLogFP, "ERROR errorTool check_for_error read_data: %s\n", sts.msg());
           return;
       }
       dismiss(); // dismiss the error that has buttons up

       //now it should blank the display, otherwise it will still show
       //the current error as active
       blank_display();
   }
   else if (hdr.cmd == CMD_PROG_CHANGE)
       {
#ifdef VALMESS
     if (valmess) //1-22-09
       fprintf (valmess, "VALMESS check_for_errors() hdr.cmd == CMD_PROG_CHANGE L%d\n", __LINE__   );
     if (valmess) fflush(valmess); // 7-26-10
#endif
       //start of error burst - one edit action:
       //purge the edittime yes-to-all keys
       //test shows that this kind of message burst (from
       // window_notify can happen a lot and it's not
       //necessarily designed in the way we want, so
       //I think it's better to adopt Bob's simple way in edit time
       //fprintf(errToolLogFP, "Received CMD_PROG_CHANGE!\n");
       if (EditTimeYesToAllKeys)
           free(EditTimeYesToAllKeys);
       EditTimeYesToAllKeys = NULL;      
       }
   else if (hdr.cmd == MTP_RUN_START)
       {
#ifdef VALMESS
     if (valmess) //1-22-09
       fprintf (valmess, "VALMESS check_for_errors() hdr.cmd == MTP_RUN_START  L%d\n", __LINE__   );
     if (valmess) fflush(valmess); // 7-26-10
#endif
       //fprintf(errToolLogFP, "Received MTP_RUN_START!\n");
       //purge the runtime yes-to-all keys
       if (RunTimeYesToAllKeys)
           free(RunTimeYesToAllKeys);
       RunTimeYesToAllKeys = NULL;
       }
   else if (hdr.cmd == MTP_SOFT_RESET)
       {
#ifdef VALMESS
	 if (valmess) //1-22-09
	   fprintf (valmess, "VALMESS check_for_errors() hdr.cmd == MTP_SOFT_RESET L%d\n", __LINE__   );
	 if (valmess) fflush(valmess); // 7-26-10
#endif
       //get a MTP_SOFT_RESET command, this happens when user request reset
       //if that happens at runtime and the evtc execution thread is blocked
       //on getting user response from errorTool, we will let errorTool automatically
       //continue
       LWORD blocked = 0; //tell if errorTool is blocked or not (actually if the evtc execution
       //thread is blocked or not)


       //Note: this information is not used for now, evtc is changed to not send it
       //int reset = 0;
       //msg.read_data(&reset, sizeof(reset), sts);
       
       //first check if I'm active waiting for user response,
       //Note: currently this only serves request from evtc, so we only do this if the current
       //tool that blocks on errorTool is evtc
       //Jonathan is making this a generic utility, once that work is done, there will be
       //some merge work needed.
       if (current_list && current_list->priority < ADV_PRIORITY) // has error and more severe than advisory
           {
           //if the error is from evtc, set blocked to be TRUE
	   if (current_list->head 
	       && current_list->head->msg.toolname 
	       && (
		   strncmp(current_list->head->msg.toolname, "evtc", 4) == 0 
	           || strncmp(current_list->head->msg.toolname, "evrt", 4) == 0 
	          )
	     )
	     blocked = 1; //blocked, return to evtc main thread as status

           // Only send reply back if a tool (not program execution) is
           // waiting for the response.  If we don't do this, the tool will be
           // holding on to the shared memory semaphore and will block the
           // reset or unload from finishing.  However, we don't want to reply
           // back if evtc is the sender, since reset deals with that already.
           // I don't think multiple error tools is a possibility, so I'm not
           // worried about that case.  2004-07-27 jhj (for spr 89541)
#ifdef VALMESS
	  if (valmess) //1-22-09
	   fprintf (valmess, "VALMESS check_for_errors() MTP_SOFT_RESET blocked = %s, priority = %s, button = %d L%d\n",
		    blocked?"true":"false", severity2str (current_list->priority), current_list->button, __LINE__   );
   if (valmess) fflush(valmess); // 7-26-10
#endif
           switch (current_list->button)
               {
	       case NO_BUTTON_PRESS :  //116713 for UTL_ERR_ADVISORY, UTL_ERR_WARNING, UTL_ERR_FATAL
		   nobutton_cb_r(ERROR_ACK_TOOL);
		   break; 
               case CONTI_BUTTON:
                   cont1_cb_r(ERROR_ACK_TOOL); //only option
                   break;
               case YES_NO_BUTTON:
                   no_cb_r(ERROR_ACK_TOOL); //default answer NO in such case - random choice
                   break;
               case RESET_CONTI_BUTTON: 
                   reset_cb_r(ERROR_ACK_TOOL); //default call reset - match what we are doing
                   break;
               case RESET_ABORT_BUTTON:
                   reset1_cb_r(ERROR_ACK_TOOL); //default call reset - match what we are doing
                   break;
               case ACK_BUTTON:
                   ack_cb_r(ERROR_ACK_TOOL); //only option
                   break;
               default:
                   break;
               }
           //now it should blank the display, otherwise it will still show
           //the current error as active
           blank_display();
           if (!XmToggleButtonGetState(alwaysOnToggle)  )
               iconify_tool();
           }

       //reply
       //here's the trick: because both the evtc main thread and the execution thread are listening
       //on the nicif connection, it will be bad to reply to that socket, instead, we create a connection
       //to evtc main thread directly and reply there
       STS ists;
       IPC_MSG reply;
       if (!nicif_sock)
           nicif_sock = new SOCK_IPC(errorTesterName, eNicif, ists);//nicif for the evtc main thread service
       if (!nicif_sock || !ists.ok())
           {
             if (errToolLogFP)               
               fprintf(errToolLogFP, "ErrorTool: can not connect to nicif for MTP_SOFT_RESET_ACK command : %s\n", ists.msg());
           }
       else
           {
           reply.write_msg(nicif_sock, DEV_TCIF, MTP_SOFT_RESET_ACK,
                           1, blocked, ists);
           reply.close_write(ists);
           if (!ists.ok())
               {
                 if (errToolLogFP)                   
                   fprintf(errToolLogFP, "ErrorTool: can not write MTP_SOFT_RESET_ACK to nicif eTcif service: %s\n", ists.msg());
               }
           else
               {
                 if (errToolLogFP)                   
                   fprintf(errToolLogFP, "ErrorTool: successfully replied MTP_SOFT_RESET_ACK command (blocked is %d)\n", blocked);
               }
           }
           
       }

   else if (hdr.cmd == CMD_OP_MODE_CHANGED) 
       {
#ifdef VALMESS
	 if (valmess) //1-22-09
	   fprintf (valmess, "VALMESS check_for_errors() hdr.cmd == CMD_OP_MODE_CHANGED  L%d\n", __LINE__   );
	 if (valmess) fflush(valmess); // 7-26-10
#endif
       //fprintf(errToolLogFP, "Received CMD_OP_MODE_CHANGED\n");
       // Read the data 
       sts.clear();
       msg.read_data(&new_op_mode, sizeof(EVX_OPERATION_MODE), sts);
       if(!sts.ok()) {
         if (errToolLogFP)
           fprintf(errToolLogFP, "ERROR in reading the CMD_OP_MODE_CHANGED data: %s\n", sts.msg());
	 return;
       }

       if (new_op_mode != cur_op_mode) 
	   {
	   cur_op_mode = new_op_mode;    
	   setup_production_mode();
           }
       }
   else
       {
         if (errToolLogFP)           
           fprintf(errToolLogFP, "Error: errorTool received an invalid command %s(%d)\n",
                   dsp_cmd_text(hdr.cmd), hdr.cmd);
#ifdef VALMESS
	 if (valmess) //1-22-09
	   fprintf (valmess, "VALMESS check_for_errors() errorTool received an invalid command L%d\n", __LINE__   );
	 if (valmess) fflush(valmess); // 7-26-10
#endif
       }
   
   sts.clear();
   msg.close_read(sts);
   if(!sts.ok()) {
     if (errToolLogFP)       
       fprintf(errToolLogFP, "ERROR errorTool check_for_error close_read: %s\n", sts.msg());
     return;
   }
}

/****************************************************************************
 *    iconify_tool() : This routine will iconify the tool.
 ***************************************************************************/

void
iconify_tool()
{
  if (FloodMode) //  140798
    {
      last_error_post = current_time_in_milliseconds();
       if ( ErrorFlooding ) 
	{
#ifdef VALMESS
	  fprintf ( stderr, " ErrorFlooding in progress -- no longer iconifying errortool\n" );
#endif
 	  return;
	}
   }

   Display *display=XtDisplay(top_shell);
   Window winID=XtWindow(top_shell);

   XIconifyWindow(display, winID, DefaultScreen(display));

}



/**
 * Callback for an XtAppAddTimeout event.
 * Provides a delay between the time that errortool is requested
 * to 'deiconify' and actually raise.    This was done for
 * SPR109166 where the one of the two prompts that occur for
 * a 'save as' where other files other than the .eva (a pattern
 * file for example) need to be saved.   On a linux box, the
 * errorTool remains 'popped under' other windows, probably due
 * to the popup events coming too close together and one of them
 * is being eaten by either Xserver or the window manager and
 * thus the second prompt doesn't bring the errorTool window
 * to the foreground.
 *
 * The applications freeze because the ObjectProcessor is
 * holding a lock they need to update their screens.  Error
 * tools prompt is obscured by other windows and users can
 * understandably interpret this enVision hanging.  Supplying an
 * answer to error tool will 'unfreeze' applications.
 *
 * This routine provides a delay of 250ms, and blocking of
 * extraneous popup events if one already pending.  This
 * provides a minimal delay between deiconifications, but at the
 * same time will not flood the interface with delays in the
 * event of a stream of deiconifications.
 * 
 *
 * @param XtPointer    argument required for an
 *                     XtTimeoutCallback
 * @param XtIntervalId argument required for an
 *                     XtTimeoutCallback
 *
 *
 */
void deiconify_cb(XtPointer, XtIntervalId *)
{
  ErrorToolDeiconifyPending = false ;

  //get the display and winID, those are probably macros or inline with direct access
  //to internal data pointer of the structure so should be very fast, no need to cache
  Display *display=XtDisplay(top_shell);
  Window winID=XtWindow(top_shell);

  //instead of call XMapRaised directly, it is strange sometimes XMapWindow does
  //not map (deiconify) a window, this problem can be seen all over the internet
  //(see comp.windows.x.motif newsgroup) and the answer is always XMapWindow, but
  //sometimes it does not work, call it twice in a row seems to solve the problem
  //here (see spr 91727). Also call XRaiseWindow to pop it to the top - yufeng 09/03/2004
  //XMapRaised(display, winID);
  // 
  // 
 
  XMapWindow(display, winID);
  XMapWindow(display, winID);

 //derived from SPR150874 20.11.2013 LM, now 151225
 XWindowAttributes winAttr;
 XGetWindowAttributes(display, winID, &winAttr);
 if (winAttr.map_state == IsViewable) { // dont call this on non-visible tool or you get an X11 warning
   XSetInputFocus(display, winID, RevertToParent, CurrentTime);  //Tool comes to the front LM 27.09.2013
   XSetInputFocus(display, RootWindow(display, DefaultScreen(display)), RevertToParent, CurrentTime);
 }
  XRaiseWindow(display, winID);

  // 137618 disable Focus Stealing Prevention
    centos_54_ontop_setting( display, top_shell );

  //this following call may be used to allow the X server to process locked up device
  //(e.g. mouse pointer), for example, user opened a menu from optool and then this error
  //comes up, this call will allow it not lock up
  XAllowEvents(display, AsyncBoth, CurrentTime);

}


/****************************************************************************
 *    deiconify_tool() : This routine will map the tool to an icon.
 ***************************************************************************/
void
deiconify_tool()
{
   if( ErrorToolDeiconifyPending )
     return ; 
 
   ErrorToolDeiconifyPending = true ;

   XtAppAddTimeOut(errorToolContext, ERROR_TOOL_DEICONIFY_TOOL_PAUSE, deiconify_cb, NULL) ;
}

/****************************************************************************
 *    set_indicator_values() : This routine will read the values in the
 *                             app-defaults file and initialize the
 *                             indicator values accordingly.
 ***************************************************************************/

void
set_indicator_values()
{

   char *xoption = NULL;
   Display *error_display=XtDisplay(top_shell);

   TR_DEBUG0( ERROR_PROCESSOR, BIT_4, 0, "set_indicator_values ()");

   if (xoption = XGetDefault(error_display, "errorTool", "useBell")) {
      TR_DEBUG1(ERROR_PROCESSOR, BIT_5, 0, "got xdefault Errorlog*useBell as %s", xoption);
      if ( xoption[0] == '1' || xoption[0] == 'y' || xoption[0] == 'Y' ) {
	 set_bell_state(True);
      }
      else {
	 set_bell_state(False);
      }
   }
   else {
      set_bell_state(True);
   }

   if ( xoption = XGetDefault(error_display, "errorTool", "indicatorAction" ) ) {
      TR_DEBUG1(ERROR_PROCESSOR, BIT_5, 0, "got xdefault Errorlog*indicatorAction as %s", xoption);
      set_indicator_action(xoption);
   }
   else {
      set_indicator_action("");
   }

   if ( xoption = XGetDefault(error_display, "errorTool", "warningLevel" ) ) // 97976, 3-1-05 VG
     {
       if ( strcasecmp ( "None", xoption ) == 0 ) xdef_level_setting = 0;
       else if ( strcasecmp ( "Advisory", xoption ) == 0 ) xdef_level_setting = 1;
       else if ( strcasecmp ( "Warning", xoption ) == 0 ) xdef_level_setting = 2;
     }
   
}

void setup_production_mode()
    {
    Arg args[2];
    if (cur_op_mode == EVX_PRODUCTION_MODE)
        {
        //default popup on advisory
        set_level_value(0);
        //can't turn off warning messages        
	if (XtIsManaged(levelWarning))  
	    XtUnmanageChild(levelWarning);
	if (XtIsManaged(disableYesToAllToggle))
	    XtUnmanageChild(disableYesToAllToggle);
	if (XtIsManaged(continueToAllButton))  
	    XtUnmanageChild(continueToAllButton);
        //the "yes to all" functions are also unavailable
        //how to set errorTool as Bin 0 on RunTime error?
        //set the position of "noButton" and "continue1Button"
//         XtSetArg(args[0], XmNleftPosition, 73);
//         XtSetArg(args[1], XmNrightPosition, 89);
//         XtSetValues(noButton, args, 2);

        XtSetArg(args[0], XmNleftPosition, 35);
        XtSetArg(args[1], XmNrightPosition, 55);
        XtSetValues(continue1Button, args, 2);
        }
    else
        {
	set_level_value(xdef_level_setting); //  97976, used to default to 1

	if (!XtIsManaged(levelWarning))  
	    XtManageChild(levelWarning);
        if (!XtIsManaged(disableYesToAllToggle))
	    XtManageChild(disableYesToAllToggle);
	if (!XtIsManaged(continueToAllButton) && XtIsManaged(continue1Button))  
	    XtManageChild(continueToAllButton);

//         XtSetArg(args[0], XmNleftPosition, 25);
//         XtSetArg(args[1], XmNrightPosition, 41);
//         XtSetValues(noButton, args, 2);

        XtSetArg(args[0], XmNleftPosition, 25);
        XtSetArg(args[1], XmNrightPosition, 40);
        XtSetValues(continue1Button, args, 2);
        }
    
    }
        
/****************************************************************************
 *    init_list() : This routine will initialize the message queues
 *                       for the error handler.
 ***************************************************************************/

void
init_list()
{
   TR_DEBUG0(ERROR_PROCESSOR,BIT_1,0,"Enter init_list()");
   advisory_list.head = NULL;  
   advisory_list.tail = NULL;
   advisory_list.priority = ADV_PRIORITY;  
   advisory_list.button = NO_BUTTON_PRESS; // UTL_ERR_ADVISORY: no button, no pop up 
   ok_list.head = NULL;  
   ok_list.tail = NULL;
   ok_list.priority = CONTI_PRIORITY; //127379 VG changed from ADV_PRIORITY;  
   ok_list.button = ACK_BUTTON; // YES_NO_BUTTON;   //CLEAR_BUTTON; // UTL_ERR_DIALOG_OK: 1 button called OK
   yes_no_list.head = NULL;
   yes_no_list.tail = NULL;
   yes_no_list.priority = CONTI_PRIORITY;
   yes_no_list.button = YES_NO_BUTTON; // UTL_ERR_DIALOG_YES_NO: 5 buttons, Yes, Yes to All, No, No to All and Reset
   error_list.head = NULL;
   error_list.tail = NULL;
   error_list.priority = SEVERE_PRIORITY;
   error_list.button = NO_BUTTON_PRESS;   // UTL_ERR_WARNING:  no button, but pop up
   severe_list.head = NULL;
   severe_list.tail = NULL;
   severe_list.priority = SEVERE_PRIORITY;
   severe_list.button = NO_BUTTON_PRESS;  // UTL_ERR_CRITICAL: no button, but pop up 
   fatal_list.head = NULL;
   fatal_list.tail = NULL;
   fatal_list.priority = FATAL_PRIORITY;
   fatal_list.button = RESET_BUTTON;      // UTL_ERR_FATAL: 1 button called Reset
   msgid_list = NULL;
   TR_DEBUG0(ERROR_PROCESSOR,BIT_1,0,"End init_list()");

}

/*void
set_level()
{
set_level_value(1);  //default to ADVISORY for eng mode, NONE for prod mode
}*/

/****************************************************************************
 *    save_msg() : save the received message on the message lists.
 ***************************************************************************/

void
save_msg(WORD dest, struct msgrec *msgp)
{
    
    MSGHEAD *list = NULL;
    MSGNODE *p    = NULL;
#ifdef VALMESS
    if (valmess) //1-22-09
      fprintf (valmess, "VALMESS save_msg() entry L%d\n", __LINE__  );
   if (valmess) fflush(valmess); // 7-26-10
#endif
    
   TR_DEBUG0(ERROR_PROCESSOR,BIT_3,0,"Enter save_msg()");
    //if (TR_DEBUG(ERROR_PROCESSOR,BIT_3,0)) dump_msg();
    /* allocate a new message record */
    if (msgp == NULL)
    {
        TR_DEBUG0(ERROR_PROCESSOR,BIT_3,0,"End save_msg(), no msgp");
        return;
    }
    p = (MSGNODE *)malloc(sizeof (MSGNODE));
    if (p == NULL)
    {
        perror("malloc");
        cleanupqueue(0);
    }
    memset((char *)p,0,sizeof(MSGNODE));
    /* load the message record */
    p->next = NULL;
    p->msg.dest = dest;
    if (msgp->u.mtype == USER_TYPE)
    {
#ifdef VALMESS
      if (valmess) //1-22-09
	fprintf (valmess, "VALMESS save_msg() is USER_TYPE, severity = %s L%d\n", severity2str( msgp->u.urec.severity), __LINE__  );
      if (valmess) fflush(valmess); // 7-26-10
#endif
      /** 116713
	  UTL_ERR_ADVISORY: no button, no pop up (advisory_list)
	  UTL_ERR_WARNING:  no button, but pop up (error_list) 
	  UTL_ERR_DIALOG_OK : 1 button (Continue?) 127379 for legacy enVision only
	  UTL_ERR_DIALOG_YES_NO: 5 buttons, Yes, Yes to All, No, No to All and Reset (yes_no_list)
	  UTL_ERR_CRITICAL: no button, but pop up (severe_list)
	  UTL_ERR_FATAL:    1 button called Reset (fatal_list)
	  
	  The EV_ErrorData severity levels will be translated to the new severity as follows:
	  
	  C_NO_LOG, C_ADVISORY    = UTL_ERR_ADVISORY
	  C_EVERROR, C_CONTINUE   = UTL_ERR_WARNING
  	  ???                     = UTL_ERR_DIALOG_OK    127379 for legacy enVision only
	  C_YES_NO                = UTL_ERR_DIALOG_YES_NO
	  C_SEVERE, C_XSEVERE     = UTL_ERR_CRITICAL
	  C_FORCED_FATAL, C_FATAL = UTL_ERR_FATAL
	  
	  No C_SILENT_FATAL will be sent, this will go straight to hard reset.
	  
	  We have message lists (in order of priority ) type is MSGHEAD
	  advisory_list - ADV_PRIORITY    - CLEAR_BUTTON       (NO_LOG, ADVISORY = UTL_ERR_ADVISORY)
	  error_list    - SEVERE_PRIORITY - CONTI_BUTTON       (EVERROR,CONTINUE = UTL_ERR_WARNING ) 
???       ok_list,      - CONTI_PRIORITY  - CONT1_BUTTON       127379  UTL_ERR_DIALOG_OK
	  yes_no_list   - CONTI_PRIORITY  - YES_NO_BUTTON      (YES_NO = UTL_ERR_DIALOG_YES_NO)
	  severe_list   - SEVERE_PRIORITY - RESET_CONTI_BUTTON (SEVERE,XSEVERE= UTL_ERR_CRITICAL ) 
	  fatal_list    - FATAL_PRIORITY  - ACK_BUTTON         (FATAL,FORCED_FATAL = UTL_ERR_FATAL)
	  
	  CLEAR_BUTTON, CONTI_BUTTON == no button situations (or override via levels)
	  ACK_BUTTON == must be Reset button
	  NO_BUTTON_PRESS == NO Button!
      */
        switch(msgp->u.urec.severity)
        {
	   case UTL_ERR_ADVISORY: // handle incoming ADVISORY message 
            TR_DEBUG0(ERROR_PROCESSOR,BIT_3,0,"advisory_list received message UTL_ERR_ADVISORY");
            list = &advisory_list;
            strcpy(p->msg.severity,"ADVISORY");
            break;
           case UTL_ERR_DIALOG_OK: // handle incoming ADVISORY/OK message 
            TR_DEBUG0(ERROR_PROCESSOR,BIT_3,0,"ok_list received message UTL_ERR_DIALOG_OK");
            list = &ok_list;
            strcpy(p->msg.severity,"WARNING"); //127379 upped severity
#ifdef VALMESS
	    if (valmess)
	      fprintf (valmess, "VALMESS save_msg() is UTL_ERR_DIALOG_OK severity = %s, list = %s, L%d\n",
		       severity2str( msgp->u.urec.severity),
		       currentlist2str(list),
		       __LINE__  );
	    if (valmess) fflush(valmess); // 7-26-10
#endif
            break;
           case UTL_ERR_DIALOG_YES_NO: // handle incoming WARNING/YESNO message 
            TR_DEBUG0(ERROR_PROCESSOR,BIT_3,0,"yes_no_list received message UTL_ERR_DIALOG_YES_NO");
            list = &yes_no_list;
            strcpy(p->msg.severity,"WARNING");
            break;
           case UTL_ERR_WARNING: // handle incoming ERROR message 
            TR_DEBUG0(ERROR_PROCESSOR,BIT_3,0,"error_list received message UTL_ERR_WARNING");
            list = &error_list;
            strcpy(p->msg.severity,"ERROR");  
            break;
           case UTL_ERR_CRITICAL: // handle incoming CRITICAL message 
            TR_DEBUG0(ERROR_PROCESSOR,BIT_3,0,"severe_list received message UTL_ERR_CRITICAL");
            list = &severe_list;
            strcpy(p->msg.severity,"CRITICAL");
            break;
           case UTL_ERR_FATAL: // handle incoming FATAL message 
            TR_DEBUG0(ERROR_PROCESSOR,BIT_3,0,"fatal_list received message UTL_ERR_FATAL");
            list = &fatal_list;
            strcpy(p->msg.severity,"FATAL");
            break;
	default:  // UNKNOWN type of error message recieved
            TR_DEBUG1(ERROR_PROCESSOR,BIT_3,0,
                      "Received an unknown useverity %d",msgp->u.urec.severity);
            if (errToolLogFP)              
              fprintf(errToolLogFP,"Received an unknown useverity %d\n",msgp->u.urec.severity);
            free((char*)p);
            return;
        }
        tr_strncpy(p->msg.toolname,msgp->u.urec.toolname,ODBUF);

        tr_strncpy(p->msg.timestamp,msgp->u.urec.timestamp,ODBUF);
        tr_strncpy(p->msg.module,msgp->u.urec.module,ODBUF);
        tr_strncpy(p->msg.file,msgp->sccs,SCCSBUF);
        if ((msgp->u.urec.lineno != -1) && (msgp->u.urec.lineno < 9999999))
        {
            //spr:161388 - Klocwork (ABV.MEMBER)
            snprintf(p->msg.lineno, sizeof(p->msg.lineno), "%u", msgp->u.urec.lineno);
            //sprintf(p->msg.lineno,"%d",msgp->u.urec.lineno);
        }
        else
        {
            strcpy(p->msg.lineno,"     ");
        }
        p->msg.lineno[9] = '\0';
        tr_strncpy(p->msg.message,msgp->error_msg,MSGBUF);
#ifdef VALMESS
	if (valmess) //1-22-09
	  fprintf (valmess, "VALMESS save_msg() USER_TYPE end, severity = %s list = %s pmsg %s,%s  L%d\n", 
		   severity2str( msgp->u.urec.severity), currentlist2str(list),
		   p->msg.severity, p->msg.toolname,
		   __LINE__  );
	if (valmess) fflush(valmess); // 7-26-10
#endif
    }
    else
    {
#ifdef VALMESS
	  if (valmess) //1-22-09
      fprintf (valmess, "VALMESS save_msg() NOT USER_TYPE, severity = %s L%d\n", severity2str(msgp->u.mrec.severity), __LINE__  );
   if (valmess) fflush(valmess); // 7-26-10
#endif
        switch(msgp->u.mrec.severity)
        {
  	  case UTL_ERR_ADVISORY: // ADVISORY: NO_LOG:
            TR_DEBUG0(ERROR_PROCESSOR,BIT_3,0,"advisory_list received message");
            list = &advisory_list;
            strcpy(p->msg.severity,"ADVISORY");
            break;
	  case UTL_ERR_WARNING: // EVERROR:
            TR_DEBUG0(ERROR_PROCESSOR,BIT_3,0,"error_list received message");
            list = &error_list;
            strcpy(p->msg.severity,"ERROR");
            break;
	  case UTL_ERR_DIALOG_OK: // YES_NO:
            TR_DEBUG0(ERROR_PROCESSOR,BIT_3,0,"ok_list received message");
            list = &ok_list;
            strcpy(p->msg.severity,"WARNING"); //127379 upped severity
            break;
	  case UTL_ERR_DIALOG_YES_NO: // YES_NO:
            TR_DEBUG0(ERROR_PROCESSOR,BIT_3,0,"yes_no_list received message");
            list = &yes_no_list;
            strcpy(p->msg.severity,"WARNING");
            break;
	  case UTL_ERR_CRITICAL: // SEVERE:
            TR_DEBUG0(ERROR_PROCESSOR,BIT_3,0,"severe_list received message");
            list = &severe_list;
            strcpy(p->msg.severity,"CRITICAL"); //"SEVERE");
            break;
	  case UTL_ERR_FATAL : // FATAL:  FORCED_FATAL:
            TR_DEBUG0(ERROR_PROCESSOR,BIT_3,0,"fatal_list received message");
            list = &fatal_list;
            strcpy(p->msg.severity,"FATAL");
            break;
          default:
            TR_DEBUG1(ERROR_PROCESSOR,BIT_3,0,
                      "Received an unknown error severity %d", msgp->u.mrec.severity);
            if (errToolLogFP)
              fprintf(errToolLogFP,"Received an unknown error severity %d\n",msgp->u.mrec.severity);
            free((char*)p);
            return;
        }
        tr_strncpy(p->msg.toolname,msgp->u.mrec.toolname,ODBUF);
        tr_strncpy(p->msg.timestamp,msgp->u.mrec.timestamp,ODBUF);
        tr_strncpy(p->msg.module,statement_id_to_name(msgp->u.mrec.module),ODBUF);
        tr_strncpy(p->msg.file,msgp->sccs,SCCSBUF);
        if ((msgp->u.mrec.lineno != -1) && (msgp->u.mrec.lineno < 9999999))
        {
            //spr:161388 - Klocwork (ABV.MEMBER)
            snprintf(p->msg.lineno, sizeof(p->msg.lineno), "%u", msgp->u.mrec.lineno);
            //sprintf(p->msg.lineno,"%d",msgp->u.mrec.lineno);
        }
        else
        {
            strcpy(p->msg.lineno,"     ");
        }
        p->msg.lineno[9] = '\0';
        tr_strncpy(p->msg.message,msgp->error_msg,MSGBUF);
#ifdef VALMESS
	if (valmess) //1-22-09
	  fprintf (valmess, "VALMESS save_msg() NOT USER_TYPE end, severity = %s list = %s pmsg %s %s L%d\n", 
		   severity2str( msgp->u.mrec.severity), currentlist2str(list),
		   p->msg.toolname, p->msg.severity,
		   __LINE__  );
   if (valmess) fflush(valmess); // 7-26-10
#endif
    }
    /* append to the working list */
    if ((list->head == NULL)||(list->tail == NULL))
    {
        list->head = p;
        list->tail = p;
    }
    else
    {
        list->tail->next = p;
        list->tail = p;
    }
    // if (TR_DEBUG(ERROR_PROCESSOR,BIT_3,0)) dump_msg();
    TR_DEBUG1(ERROR_PROCESSOR,BIT_3,0,"tr_error_uti: list is %d\n",list->priority);
#ifdef VALMESS
    if (valmess) //1-22-09
      fprintf (valmess, "VALMESS save_msg() end, list = %s, current_list = %s L%d\n", 
	       currentlist2str(list),  currentlist2str(current_list), __LINE__  );
    vdump_msg();
    if (valmess) fflush(valmess); // 7-26-10
#endif
}


/****************************************************************************
 *    cleanupqueue() : close the message queues gracefully.
 ***************************************************************************/

void
cleanupqueue(int)
{
   exit(1);

}

/****************************************************************************
 *    show_msg() : select the current list to display
 ***************************************************************************/

//get rid of all the "else return" statement
void
show_msg()
{
#ifdef VALMESS
  if (valmess) //1-22-09
    fprintf (valmess, "VALMESS show_msg() entry, current_list = %s, current priority = %s, Line%d\n",
	     currentlist2str(current_list),
	     current_list? priority2str(current_list->priority) : "None",
	     __LINE__ );
  if (valmess) fflush(valmess); // 7-26-10
#endif
  
   TR_DEBUG0(ERROR_PROCESSOR,BIT_1,0,"Enter show_msg()");
   // if (TR_DEBUG(ERROR_PROCESSOR,BIT_2,0)) dump_msg();
   /* select the next msg to display */
   if (fatal_list.head != NULL) {   //fatal -> severity 1
      TR_DEBUG0(ERROR_PROCESSOR,BIT_1,0,"In show_msg(),prepare fatal_list");
      if (current_list != NULL)   {
         if (current_list->priority != FATAL_PRIORITY )  {
            // freeze_buttons();   /* can't accept any callback calls right now */
            current_list = &fatal_list;
         }
         //else return;  /* don't do anything */
      }
      else  current_list = &fatal_list;
   }
   else if (severe_list.head != NULL)  {  //severe -> severity 2
      TR_DEBUG0(ERROR_PROCESSOR,BIT_1,0,"In show_msg(),prepare servere_list");
      if (current_list != NULL)  {
         if (current_list->priority > SEVERE_PRIORITY )  {
            // freeze_buttons();
            current_list = &severe_list;
         }
         //else return;
      }
      else current_list = &severe_list;
   }
   else if (yes_no_list.head != NULL)  {  //yes-no  -> severity 3
      TR_DEBUG0(ERROR_PROCESSOR,BIT_1,0,"In show_msg(),prepare yes_no_list");
      if (current_list != NULL)  {
         if (current_list->priority > CONTI_PRIORITY )  {
            // freeze_buttons();
            current_list = &yes_no_list;
         }
         //else return;
      }
      else current_list = &yes_no_list;
   }
   else if (error_list.head != NULL)  {  //error -> severity 3
      TR_DEBUG0(ERROR_PROCESSOR,BIT_1,0,"In show_msg(),prepare error_list");
      if (current_list != NULL)  {
         if (current_list->priority > CONTI_PRIORITY )  {
            // freeze_buttons();
            current_list = &error_list;
         }
         //else return;
      }
      else current_list = &error_list;
   }
   else if (ok_list.head != NULL)  {  //advisory -> severity 4
      TR_DEBUG0(ERROR_PROCESSOR,BIT_1,0,"In show_msg(),prepare ok_list");
      if (current_list != NULL)  {
         if (current_list->priority == CONTI_PRIORITY )
            current_list = &ok_list; 
             //return;
             //else current_list = &ok_list;
      }
      else current_list = &ok_list;
   }
   else if (advisory_list.head != NULL)  {  //advisory -> severity 4
      TR_DEBUG0(ERROR_PROCESSOR,BIT_1,0,"In show_msg(),prepare advisory_list");
      if (current_list != NULL)  {
         if (current_list->priority == ADV_PRIORITY )
            current_list = &advisory_list; 
             //return;
             //else current_list = &advisory_list;
      }
      else current_list = &advisory_list;
   }
   else  {  /* nothing to display, cancel the display */
      TR_DEBUG0(ERROR_PROCESSOR,BIT_1,0,"In show_msg(),prepare blank_list");
      blank_display();
      if (!XmToggleButtonGetState(alwaysOnToggle))
          iconify_tool();


      TR_DEBUG0(ERROR_PROCESSOR,BIT_1,0,"End show_msg()");
      return;
   }
#ifdef VALMESS
   if (valmess) //1-22-09
     fprintf (valmess, "VALMESS show_msg() pre show_cur_list current_list = %s, L%d\n", currentlist2str(current_list), __LINE__   );
   if (valmess) fflush(valmess);
#endif

   show_cur_list();
   //if (TR_DEBUG(ERROR_PROCESSOR,BIT_2,0)) dump_msg();
   TR_DEBUG0(ERROR_PROCESSOR,BIT_1,0,"End show_msg()");
#ifdef VALMESS
	  if (valmess) //1-22-09
   fprintf (valmess, "VALMESS show_msg() exit, current_list = %s, L%d\n", currentlist2str(current_list), __LINE__   );
  if (valmess) fflush(valmess);
#endif

}

/***************************************************************************
 *    show_cur_list() : load msg list to od variables.
 *                      current_list is a pointer pointing to one of the
 *                      seven message linked lists.  It is maintained by
 *                      routines in tr_error_uti.cxx file.
 **************************************************************************/

void
show_cur_list()
{
#ifdef VALMESS
	  if (valmess) //1-22-09
      fprintf (valmess, "VALMESS show_cur_list() entry, current_list = %s L%d\n",
	       currentlist2str(current_list), __LINE__ );
  if (valmess) fflush(valmess);
#endif
   static int error_no[5] = {0, 0, 0, 0, 0};

   TEXT string[20] = "";
   
   MSGNODE *p = NULL;
   int bytecount = 0;

   char msg_header[128] = "";                

   TR_DEBUG0(ERROR_PROCESSOR,BIT_3,0,"Enter show_cur_list()");
   if (current_list != NULL)  {   /*   1  */
      TR_DEBUG1(ERROR_PROCESSOR,BIT_3,0,"current_list is %d",current_list->priority);
      p = current_list->head;
      if ( p != NULL)  {         /*   2  */
#ifdef VALMESS
	  if (valmess) //1-22-09
      fprintf (valmess, "VALMESS show_cur_list() current_list = %s priority = %s, button %s L%d\n",
	       currentlist2str(current_list), 
	       priority2str (current_list->priority), 
	       button2str(current_list->button), __LINE__  );
  if (valmess) fflush(valmess);
#endif

       // 146489 MEM 02-05-2013 moved a couple lines down so that it doesn't
       // happen for advisory

         clear_button_label();
         if (current_list->priority < ADV_PRIORITY )  {    /* 3 */

           // 146489 MEM 02-05-2013 moved from a couple lines avobe so that it doesn't
           // happen for advisory
           if (IsWindowNormal() )//135914 pop tool if already opened VG
           {
              if (!FloodMode) // 140798 but not in flood mode
                deiconify_tool();
           }

            if (current_list->priority <= SEVERE_PRIORITY )  /* fatal,xsevere,and severe
                                                                have red color */
               {
               set_message_label("red", p->msg.severity);
               if (current_list->priority == FATAL_PRIORITY ) //fatal
                   set_message_icon("fatal");
               else if (current_list->button == CONTI_BUTTON) //error
                   set_message_icon("error");
               else
                   set_message_icon("severe"); //severe
               }
            else     /* yes_no and continue have yellow color - warning*/
                {
               set_message_label("yellow", p->msg.severity);
               if (current_list->button == YES_NO_BUTTON)
                   set_message_icon("question");
               else
                   {
                   set_message_icon("warning");
                   }
                }
            set_error_info(p->msg.timestamp, p->msg.toolname, p->msg.file,
                           p->msg.module, p->msg.lineno);
            get_current_key(p->msg.toolname, p->msg.file, p->msg.lineno);

            //if there's only one button(e.g. Continue) there, shouldn't set
            //buton label, shouldn't expect response from user
            //but if we decide to always put an "Abort" button there, it's
            //a different story
            //set_button_label(current_list->button);
            //if (update)  
            //{
                if (!strcmp(p->msg.severity, "WARNING"))
                    {
                    error_no[1]++;
                    error_svnprintf(msg_header, "%s%s %d:%s", FILL_CHAR,
                              HEADER_LEN, FULL_EXPAND,
                            p->msg.severity, error_no[1], SEPARATOR);
                    }
                else if (!strcmp(p->msg.severity, "ERROR") )
                    {
                    error_no[2]++;
                    error_svnprintf(msg_header, "%s%s %d:%s", FILL_CHAR,
                              HEADER_LEN, FULL_EXPAND,
                            p->msg.severity, error_no[2], SEPARATOR);
                    }
                else if (!strcmp(p->msg.severity, "SEVERE") ||
                         !strcmp( p->msg.severity, "CRITICAL" ) )
                    {
                    error_no[3]++;
                    error_svnprintf(msg_header, "%s%s %d:%s", FILL_CHAR,
                              HEADER_LEN, FULL_EXPAND,
                            p->msg.severity, error_no[3], SEPARATOR);
                    }
                else if (!strcmp(p->msg.severity, "FATAL"))
                    {
                    error_no[4]++;
                    error_svnprintf(msg_header, "%s%s %d:%s", FILL_CHAR,
                              HEADER_LEN, FULL_EXPAND,
                            p->msg.severity, error_no[4], SEPARATOR);
                    }
                addto_text_field(msg_header);
                total_msg_num++;
                expanded_msg_num++;
		if (localSaveFileFP == NULL ){
                    char buf[256];
                    snprintf(buf, sizeof(buf), "Can't output to log file: %s %s %s \n",EV_NS(local_save_file), EXPAND_INDICATOR,
                            EV_NS(msg_header+strlen(EXPAND_INDICATOR)+1));
                    display_msg(buf);
                    set_button_label(CLEAR_BUTTON);
                    return;}
                else
                {
		//time_str(string);
                fprintf(localSaveFileFP, "%s\n", EV_NS(msg_header));
		}	
                display_msg(p->msg.message);
                //}
// SPR LTXun13457 [d Set errorTool behavior of other tools.
		if( strcmp( p->msg.toolname, "levelsTool") == 0 )// Get behavior hint from tool
		    toolHint = ev_set_error_hint(EV_ErrorStatus::FORCE_OUTPUT);
		else
		    toolHint = ev_set_error_hint(EV_ErrorStatus::DEFAULT);
// end SPR LTXun13457 [
#ifdef VALMESS
	  if (valmess) //1-22-09
      fprintf (valmess, "VALMESS show_cur_list() current_list->button = %s L%d\n", 
	       button2str(current_list->button), __LINE__ );
  if (valmess) fflush(valmess);
#endif
            //if the button type is not "Clear",check if this error is marked as
            //"yes to all", if true, then errorTool automatically responses with
            //the right answer, otherwise manage the proper buttons
            if (current_list->button != CLEAR_BUTTON)
                {
                if ((errorTime == LoadTime && LoadTimeYesToAllKeys &&
                     strstr(LoadTimeYesToAllKeys, currentKey.c_str())) ||
                        (errorTime == RunTime && RunTimeYesToAllKeys &&
                         strstr(RunTimeYesToAllKeys, currentKey.c_str())) ||
                        (errorTime == EditTime && EditTimeYesToAllKeys &&
                         strstr(EditTimeYesToAllKeys, currentKey.c_str())))
                    {
#ifdef VALMESS
	  if (valmess) //1-22-09
      fprintf (valmess, "VALMESS show_cur_list() current_list->button = %s end up in block 1 L%d\n", 
	       button2str(current_list->button), __LINE__ );
  if (valmess) fflush(valmess);
#endif
                    if (current_list->button == CONTI_BUTTON && yesToAll[continue1])
                         cont1_cb_r();
                    /*else if (current_list->button == ACK_BUTTON && yesToAll[acknowledge])
                         ack_cb_r();*/
                    else if( current_list->button == YES_NO_BUTTON && yesToAll[yesno_yes] )
			yes_cb_r();
		    else if( yesToAll[yesno_no] )
			no_cb_r();
                    /*else if (current_list->button == RESET_CONTI_BUTTON && yesToAll[resetconti_reset])
                         reset_cb_r();
                    else if (current_list->button == RESET_CONTI_BUTTON && yesToAll[resetconti_conti])
                         cont_cb_r();
                    else if (current_list->button == RESET_ABORT_BUTTON && yesToAll[resetabort_reset])
                         reset1_cb_r();
                    else if ((current_list->button == RESET_ABORT_BUTTON ||
                         current_list->button == RESET_CONTI_BUTTON) &&
                         yesToAll[resetabort_abort])
                         abort_cb_r();*/
                    }
                else if ( get_level_value() == 2 
			 && current_list->priority == CONTI_PRIORITY  
			 && current_list->button == CONTI_BUTTON)
                    {
#ifdef VALMESS
	  if (valmess) //1-22-09
      fprintf (valmess, "VALMESS show_cur_list() current_list->button = %s end up in block 2 L%d\n", 
	       button2str(current_list->button), __LINE__ );
#endif
                    //warning - automatic continue, don't care if "yes to all"
                    //note: we implement this only if the button type is 'Continue', for 'Yes' or 'No'
                    //button type, we still require user response even if the level is >= Warning                    
                    cont1_cb_r();
                    //yesToAll[continue1] = True;
                    }

		else if (current_list->button == NO_BUTTON_PRESS ) /// UTL behavior 
		  {
#ifdef VALMESS
	  if (valmess) //1-22-09
      fprintf (valmess, "VALMESS show_cur_list() current_list->button = %s end up in block 2a, sbl, L%d \n", 
	       button2str(current_list->button), __LINE__ );
#endif
                    set_button_label(current_list->button);
		    if ( current_list->priority != ADV_PRIORITY ) // everything execept ADV pops up
		      deiconify_tool();
		    
		    nobutton_cb_r(ERROR_ACK_TOOL); // and process the lists
		  }
                else
                    { //always popup for the first time
#ifdef VALMESS
	  if (valmess) //1-22-09
      fprintf (valmess, "VALMESS show_cur_list() current_list->button = %s end up in block 3, sbl, L%d \n", 
	       button2str(current_list->button), __LINE__ );
#endif
                    set_button_label(current_list->button);
                    deiconify_tool();
                    //for edit time error, clear the yes-to-all key to expect
                    //new error
                    //if (errorTime == EditTime && EditTimeYesToAllKeys)
                    //    {
                    //    free (EditTimeYesToAllKeys);
                    //    EditTimeYesToAllKeys = NULL;
                    //    }
                    }
                }
            else //this is unreachable because it's Advisory
                {
#ifdef VALMESS
	  if (valmess) //1-22-09
        fprintf (valmess, "VALMESS show_cur_list() this is unreachable because it's Advisory, sbl, butt %s L%d\n", 
	       button2str(current_list->button) , __LINE__ );
#endif
                set_button_label(current_list->button);
                deiconify_tool();
                }
            TR_DEBUG1(ERROR_PROCESSOR,BIT_3,0,"In show_cur_cb() display msg %s",p->msg.message);
            //if (update)    display_msg(p->msg.message);
            //now make the infoButton sensitive
            XtVaSetValues(infoButton, XmNsensitive, True, NULL);
            //popup errortool for non-advisory error
            //deiconify_tool();
            TR_DEBUG0(ERROR_PROCESSOR,BIT_3,0,"In show_cur_cb() end display msg");
         }    /*  end of 3, current_list->priority < ADV_PRIORITY */
         else {  /* advisory messages don't need to be responded by response
                     buttons */
#ifdef VALMESS
	  if (valmess) //1-22-09
      fprintf (valmess,
  "VALMESS show_cur_list() advisory messages don't need to be responded by response buttons, butt %s, L%d\n",
	       button2str(current_list->button), __LINE__ );
  if (valmess) fflush(valmess);
#endif
            TR_DEBUG1(ERROR_PROCESSOR,BIT_3,0,"In show_cur_cb() display advisory msg=%s",p->msg.message);
            set_message_label("background", "ADVISORY");
            set_message_icon("information");
            set_error_info("", "", "", "", "");
            //set_error_info(p->msg.timestamp, p->msg.toolname, p->msg.file,
            //               p->msg.module, p->msg.lineno);
	    
	    if (current_list->button == CLEAR_BUTTON ) // stop showing this damn button in UTL
	      set_button_label(CLEAR_BUTTON);

            //if user wants popup, do it
            if (get_level_value() == 0)
                deiconify_tool();
            //in case it is uniconified, it means user wants to see it, so don't
            //iconify it explicitly
            //else if (!XmToggleButtonGetState(alwaysOnToggle))//in case it was uniconified
            //    iconify_tool();
            bytecount = 0;
            while (p!= NULL)  {
               bytecount = bytecount + strlen(p->msg.message) + 1;
               p = p->next;
            }
            /* if there is any change since last time */
            if ((advmsg == NULL) || (bytecount != advcount))  {
#ifdef VALMESS
	  if (valmess) //1-22-09
      fprintf (valmess, "VALMESS show_cur_list()  logic change block, butt %s L%d\n",
	         button2str(current_list->button), __LINE__ );
#endif
		/* The logic has been changed to print only the last node from the
		   advisory_list. This way we will stop showing the cumulative advisories.
		   */
		advcount = bytecount;
		// get the tail node from advisory_list
		p = current_list->tail;
		if (p != NULL) {
		    int msglen = strlen(EV_NS(p->msg.message));
		 
		    if (advmsg != NULL) free((char*)advmsg);
		    advmsg = (char*)malloc (msglen +1) ;
		    if (advmsg == NULL) cleanupqueue(0);
		    memset(advmsg, 0, msglen + 1);
		    strcpy(advmsg, p->msg.message);
		}

		TR_DEBUG2(ERROR_PROCESSOR,BIT_3,0,"len of advmsg %d\n advmsg %s",strlen(EV_NS(advmsg)), EV_NS(advmsg));

		error_no[0]++;
		error_svnprintf(msg_header, "%s%s %d:%s", FILL_CHAR,
                                HEADER_LEN, FULL_CONTRACT, //changed from EXPAND_INDICATOR
				"ADVISORY", error_no[0], SEPARATOR);
                //display as collapsed, but saved as expanded
		static char *ltxhome = getenv("LTXHOME");
		if (localSaveFileFP == NULL ){
		    char buf[256];
		    snprintf(buf, sizeof(buf), "Can't output to log file: %s %s %s \n",EV_NS(local_save_file), EXPAND_INDICATOR,
			    EV_NS(msg_header+strlen(EXPAND_INDICATOR)+1));
		    display_msg(buf);
		    set_button_label(CLEAR_BUTTON);
		    return;}  
		else
		  {
                  //time_str(string);
		    fprintf(localSaveFileFP, "%s %s\n", EXPAND_INDICATOR,
			    EV_NS(msg_header+strlen(EXPAND_INDICATOR)+1));
		  }
		addto_text_field(msg_header);
                total_msg_num++;
                collapsed_msg_num++;
                //display_msg(advmsg);
                //experience shows that advisory messages dominate the number of
                //text messages and usually each advisory message is quite long,
                //if added to the text area, it will becomes slower to contract
                //the messages and it's inconvenient to view the (long) message,
                //so I decided instead of showing it, only save it, and user can
                //expand the message to see the detailed information
                save_error ( local_save_file, advmsg );

                //if in production and run-time error, automatically clear
                //if (errorTime == RunTime && production_mode)
                //    clear_cb_r();

		if (current_list->button == NO_BUTTON_PRESS ) /// new UTL behavior 
		  {
#ifdef VALMESS
	  if (valmess) //1-22-09
		    fprintf (valmess, "VALMESS show_cur_list() current_list->button = %s do processing L%d\n", 
			     button2str(current_list->button), __LINE__ );
#endif
		    nobutton_cb_r(ERROR_ACK_TOOL); // and process the lists
		  }
	    }
            TR_DEBUG0(ERROR_PROCESSOR,BIT_3,0,"In show_cur_cb() end advmsg");
         }    /* end of else 3 */
      }   /* end of 2 */
      else {
         TR_DEBUG0(ERROR_PROCESSOR,BIT_3,0,"No current_list contents");
         blank_display();
      }
   }   /* end of  1 */
   else  {
      TR_DEBUG0(ERROR_PROCESSOR,BIT_3,0,"No current_list");
      blank_display();
   }
   TR_DEBUG0(ERROR_PROCESSOR,BIT_3,0,"End show_cur_list()");
#ifdef VALMESS
	  if (valmess) //1-22-09
      fprintf (valmess, "VALMESS show_cur_list() exit, current_list = %s L%d\n", 
	       currentlist2str(current_list) , __LINE__ );
  if (valmess) fflush(valmess);
#endif

}

/***************************************************************************
 *   save_error() : take the contents of the error display and
 *   appends them to the requested file.
 **************************************************************************/

void
save_error(char *filename, char *msg)
{

   FILE *fp = NULL;
   char *message_label = NULL;
   char *time = NULL;
   char *tool = NULL;
   char *file = NULL;
   char *module = NULL;
   char *lineno = NULL;
   TEXT string[20] = "";
   
   TR_DEBUG1(ERROR_PROCESSOR,BIT_3,0,"Opening %s for append", filename );

   if (( filename ) && ( strlen (filename) > 0 )) { // file name intergrity check
      if (filename == local_save_file)
          fp = localSaveFileFP;
      else
          fp = fopen( filename, "w+" );
      if (fp != NULL) {  // attempt to open file
	 message_label = get_message_label();
	 time = get_error_info_time();
	 tool = get_error_info_tool();
	 file = get_error_info_file();
	 module = get_error_info_module();
	 lineno = get_error_info_lineno();
	 
	 if (fp != localSaveFileFP)
             {
	     time_str(string);
	     char *all_msg = get_text_field();
             fprintf(fp,"%s %s\n", string, EV_NS(all_msg));
             XtFree(all_msg);
             }
         else
             {
             //fprintf(fp,"**** Error Message Log : %s on %s ****\n", EV_NS(message_label), EV_NS(time));
             //don't do this for ADVISORY messages
             if (*tool)
                 {
                 //time_str(string);
		   fprintf(fp,"In %s (%s), %s, line %s, at %s\n",
		     EV_NS(tool),
                     EV_NS(module),
                     EV_NS(file),
                     EV_NS(lineno),
                     EV_NS(time));
		 }
	     //time_str(string);
             fprintf(fp,"%s\n", EV_NS(msg));
             }
	 fprintf(fp,"\n");
         if (fp && fp != localSaveFileFP)    fclose(fp);
	 if( message_label ) XtFree((char*)message_label);
	 if( time ) free((char*)time);
	 if( tool ) free((char*)tool);
	 if( file ) free((char*)file);
	 if( module )free((char*)module);
	 if( lineno ) free((char*)lineno);
      }
   }

}

/****************************************************************************
 *    dismiss() : dismiss error buttons. This is called when some other process
 *    has already responded to the error
 ***************************************************************************/

void dismiss()
{
   //change icon back
   set_message_icon("hand");

   //contract the message since it's processed
   contract_message(-1, XmTextGetLastPosition(text));
   
   MSGNODE *p = NULL;

   if (current_list == NULL) return;
   if (current_list != &advisory_list)  { // advisory messages have no buttons
      p = current_list->head;
      if (p != NULL)
      {
          /* update the list */
          current_list->head = p->next;
          free((char*)p);
          if (current_list->head == NULL)
              current_list->tail = NULL;
      }
      current_list = NULL;
      //blank_display();
      show_msg();
   }
}

/****************************************************************************
 *    nobutton_cb_r() : handle no button case for UTL, free list.
 ***************************************************************************/
void nobutton_cb_r(ErrorAckMode ack_mode ) // 116713
{   
  MSGNODE *node = NULL;
  struct err_recv_rec reply; 
  memset( &reply, 0, sizeof( reply ));
#ifdef VALMESS
	  if (valmess) //1-22-09
      fprintf (valmess, "VALMESS nobutton_cb_r() entry, current_list = %s L%d\n", currentlist2str(current_list), __LINE__  );
#endif
  
  set_message_icon("hand"); //change icon back
  
  if (current_list == NULL) return; // handle bad states
  
  if (current_list != NULL ) // we got something .. 
    {
      if ( current_list->priority == ADV_PRIORITY ) // exception handling ?
	{
	  advcount = 0;
	  if (advmsg != NULL) 
	    {
	      free(advmsg);
	      advmsg = NULL;
	    }
	}
      
      if (current_list == &advisory_list ) // UTL_ERR_ADVISORY: no button, no pop up 
	{
 	  current_list = NULL;
	  node = advisory_list.head;
	  while (node != NULL)  
	    {
	      advisory_list.head = node->next;
	      free((char*)node);
	      node = advisory_list.head;
	    }
	  advisory_list.head = NULL;
	  advisory_list.tail = NULL;
	  blank_display();
	  // if (!XmToggleButtonGetState(alwaysOnToggle)) iconify_tool();
	}
      else if (current_list == &severe_list ) // UTL_ERR_CRITICAL: no button, but pop up 
	{
	  //contract the message since it's processed
	  //no contract_message(-1, XmTextGetLastPosition(text));
	  
	  current_list = NULL;
	  node = severe_list.head;
	  if (node != NULL)
	    {
	      /* send the response */
	      reply.mtype = NON_RETURN_COMMAND; // NORMAL_TYPE;
	      reply.button_type = NO_BUTTON_PRESS; //CONT_BUTTON;
	      reply.mtext[0] = 1;
	      
	      if (acknowledge_message(ack_mode, node)) // UTL do we need to do this???
		send_reply(node->msg.dest, reply);
	      
	      /* update the list */
// 	      severe_list.head = node->next;
// 	      free((char*)node);
// 	      if (severe_list.head == NULL)
// 		severe_list.tail = NULL;
	      node = severe_list.head;
	      while (node != NULL)  
		{
		  severe_list.head = node->next;
		  free((char*)node);
		  node = severe_list.head;
		}
	      severe_list.head = NULL;
	      severe_list.tail = NULL;
	    }
	  current_list = NULL;
	  show_msg();
	}
      else if ( current_list == &error_list ) // UTL_ERR_WARNING:  no button, but pop up 
	{
	  //contract the message since it's processed
	  // no - contract_message(-1, XmTextGetLastPosition(text));
 	  
	  node = current_list->head;
	  if (node != NULL)
	    {
	      /* send the response */
	      reply.mtype = NON_RETURN_COMMAND; //NORMAL_TYPE;
	      reply.button_type = NO_BUTTON_PRESS; //CONT1_BUTTON;
	      reply.mtext[0] = 1;
	      
	      if (acknowledge_message(ack_mode, node))   // UTL do we need to do this???
		send_reply(node->msg.dest, reply);
	      
	      /* update the list */
// 	      current_list->head = node->next;
// 	      free((char*)node);
// 	      if (current_list->head == NULL)
// 		current_list->tail = NULL;
	      node = error_list.head;
	      while (node != NULL)  
		{
		  error_list.head = node->next;
		  free((char*)node);
		  node = error_list.head;
		}
	      error_list.head = NULL;
	      error_list.tail = NULL;
	    }
  
	  current_list = NULL;
	  show_msg();
	}
      
    }
  TR_DEBUG0(ERROR_PROCESSOR,BIT_1,0,"End nobutton_cb_r()");
#ifdef VALMESS
	  if (valmess) //1-22-09
      fprintf (valmess, "VALMESS nobutton_cb_r() exit, current_list = %s L%d\n", currentlist2str(current_list), __LINE__  );
#endif
}



/****************************************************************************
 *    clear_cb_r() : free advisory list.
 ***************************************************************************/

void
clear_cb_r()
{
#if 0  // not used ...

#ifdef VALMESS
	  if (valmess) //1-22-09
      fprintf (valmess, "VALMESS clear_cb_r() entry, current_list = %s L%d\n", currentlist2str(current_list), __LINE__  );
#endif

   //change icon back
   set_message_icon("hand");
   
   MSGNODE *p = NULL;

   TR_DEBUG0(ERROR_PROCESSOR,BIT_1,0,"Enter clear_cb_r()");
   /* if the advisory list is the current list, free the list  */
   if ((current_list != NULL) && (current_list->priority == ADV_PRIORITY )) {
      TR_DEBUG0(ERROR_PROCESSOR,BIT_1,0,"In clear_cb_r(),erase advisory message");
      //blank_display();  //don't call it twice
      advcount = 0;
      if (advmsg != NULL)  {
         free(advmsg);
         advmsg = NULL;
      }
      current_list = NULL;
      p = ok_list.head;
      while (p != NULL) {     // remove all pending advisories from linked list
         ok_list.head = p->next;
         free((char*)p);
         p = ok_list.head;
      }
      ok_list.head = NULL;
      ok_list.tail = NULL;
      blank_display();
      //contract all messages
      //contract_all();  //now advisory messages are default contracted
      if (!XmToggleButtonGetState(alwaysOnToggle))
          iconify_tool();
   }
   TR_DEBUG0(ERROR_PROCESSOR,BIT_1,0,"End clear_cb_r()");

#ifdef VALMESS
	  if (valmess) //1-22-09
      fprintf (valmess, "VALMESS clear_cb_r() exit, current_list = %s L%d\n", currentlist2str(current_list), __LINE__  );
#endif

#endif
}

/****************************************************************************
 *    yes_cb_r() : popup yes_no_list first msg and return 1 to sender.
 ***************************************************************************/

void
yes_cb_r(ErrorAckMode ack_mode)
{
   //change icon back
   set_message_icon("hand");
#ifdef VALMESS
	  if (valmess) //1-22-09
      fprintf (valmess, "VALMESS yes_cb_r() entry, current_list = %s L%d\n", currentlist2str(current_list), __LINE__  );
#endif

   //contract the message since it's processed
   contract_message(-1, XmTextGetLastPosition(text));
   
   MSGNODE *p = NULL;
   struct err_recv_rec reply;  memset( &reply, 0, sizeof( reply ));

   TR_DEBUG0(ERROR_PROCESSOR,BIT_1,0,"Enter yes_cb_r()");
   if (current_list == &yes_no_list)  {
      current_list = NULL;
      p = yes_no_list.head;
      if (p != NULL)
      {
          /* send the response */
          reply.mtype = NORMAL_TYPE;
          reply.button_type = YES_BUTTON;
          reply.mtext[0] = 1;

          if (acknowledge_message(ack_mode, p))
	    {
#ifdef VALMESS
	  if (valmess) //1-22-09
      fprintf (valmess, "VALMESS yes_cb_r() entry, current_list = %s, send_reply yes L%d\n", currentlist2str(current_list), __LINE__  );
#endif
              send_reply(p->msg.dest, reply);
	    }
          
          /* update the list */
          yes_no_list.head = p->next;
          free((char*)p);
          if (yes_no_list.head == NULL)
              yes_no_list.tail = NULL;
      }
      else
         TR_DEBUG0(ERROR_PROCESSOR,BIT_1,0,"No message is waiting for yes button.");
      //blank_display();
      show_msg();
   }
   else
      TR_DEBUG0(ERROR_PROCESSOR,BIT_1,0,"No msg list is waiting for yes button.");

}

/****************************************************************************
 *    no_cb_r() :  popup yes_no list and send 0 back.
 ***************************************************************************/

void
no_cb_r(ErrorAckMode ack_mode)
{
   //change icon back
   set_message_icon("hand");
#ifdef VALMESS
	  if (valmess) //1-22-09
      fprintf (valmess, "VALMESS no_cb_r() entry, current_list = %s L%d\n", currentlist2str(current_list), __LINE__  );
#endif

   //contract the message since it's processed
   contract_message(-1, XmTextGetLastPosition(text));
   
   MSGNODE *p = NULL;
   struct err_recv_rec reply;  memset( &reply, 0, sizeof( reply ));

   TR_DEBUG0(ERROR_PROCESSOR,BIT_1,0,"Enter no_cb_r()");
   if (current_list == &yes_no_list)  {
      current_list = NULL;
      p = yes_no_list.head;
      if (p != NULL)
      {
          /* send the response */
          reply.mtype = NORMAL_TYPE;
          reply.button_type = NO_BUTTON;
          reply.mtext[0] = '\0';
          
          if (acknowledge_message(ack_mode, p))
	    {
#ifdef VALMESS
 	  if (valmess) //1-22-09
     fprintf (valmess, "VALMESS no_cb_r() entry, current_list = %s, send_reply NO L%d\n", currentlist2str(current_list), __LINE__  );
#endif
              send_reply(p->msg.dest, reply);
	    }
          
          /* update the list */
          yes_no_list.head = p->next;
          free((char*)p);
          if (yes_no_list.head == NULL)
              yes_no_list.tail = NULL;
      }
      else
         TR_DEBUG0(ERROR_PROCESSOR,BIT_1,0,"No message is waiting for no button.");
      //blank_display();
      show_msg();
   }
   else
      TR_DEBUG0(ERROR_PROCESSOR,BIT_1,0,"No msg list is waiting for no button.");

}


/****************************************************************************
 *    abort_r() : abort the calling process
 ***************************************************************************/

void
abort_cb_r(ErrorAckMode ack_mode)
{
   //change icon back
   set_message_icon("hand");
#ifdef VALMESS
	  if (valmess) //1-22-09
      fprintf (valmess, "VALMESS abort_cb_r() entry, current_list = %s L%d\n", currentlist2str(current_list), __LINE__  );
#endif

   //contract the message since it's processed
   contract_message(-1, XmTextGetLastPosition(text));
   
   MSGNODE *p = NULL;
   struct err_recv_rec reply;  memset( &reply, 0, sizeof( reply ));

   TR_DEBUG0(ERROR_PROCESSOR,BIT_1,0,"Enter abort_r()");
   if (current_list == NULL) return;
   if (current_list != &advisory_list)  {
      p = current_list->head;
      if (p != NULL)
      {
          /* send the response */
          reply.mtype = ABORT_TYPE;
          reply.button_type = ABORT_BUTTON;
          reply.mtext[0] = '\0';
          
          if (acknowledge_message(ack_mode, p))
	    {
#ifdef VALMESS
	  if (valmess) //1-22-09
      fprintf (valmess, "VALMESS abort_cb_r() entry, current_list = %s send_reply ABORT L%d\n", currentlist2str(current_list), __LINE__  );
#endif
              send_reply(p->msg.dest, reply);
	    }
          
          /* update the list */
          current_list->head = p->next;
          free((char*)p);
          if (current_list->head == NULL)
              current_list->tail = NULL;
      }
      else
          TR_DEBUG0(ERROR_PROCESSOR,BIT_1,0,"No message is waiting for abort button.\n");
      current_list = NULL;
      //blank_display();
      show_msg();
   }
   else
      TR_DEBUG0(ERROR_PROCESSOR,BIT_1,0,"No msg list is waiting for abort button.\n");

}

/****************************************************************************
 *    reset_cb_r() : pop severe_list and send 1 back.
 ***************************************************************************/

void
reset_cb_r(ErrorAckMode ack_mode)
{
   //change icon back
   set_message_icon("hand");
#ifdef VALMESS
	  if (valmess) //1-22-09
      fprintf (valmess, "VALMESS reset_cb_r() entry, current_list = %s L%d\n", currentlist2str(current_list) , __LINE__  );
#endif

   //contract the message since it's processed
   contract_message(-1, XmTextGetLastPosition(text));
   
   MSGNODE *p = NULL;
   struct err_recv_rec reply;  memset( &reply, 0, sizeof( reply ));

   TR_DEBUG0(ERROR_PROCESSOR,BIT_1,0,"Enter reset_cb_r()");
   if (current_list == &fatal_list )  {
      current_list = NULL;
      p = fatal_list.head;
      if (p != NULL)
      {
          /* send the response */
          reply.mtype = NORMAL_TYPE;
          reply.button_type = RESET_BUTTON;
          reply.mtext[0] = '\0';
          
          if (acknowledge_message(ack_mode, p))
	    {
#ifdef VALMESS
	  if (valmess) //1-22-09
      fprintf (valmess, "VALMESS reset_cb_r() entry, current_list = %s, send_reply RESET Message L%d\n",
	       currentlist2str(current_list), __LINE__   );
#endif
              send_reply(p->msg.dest, reply);
	    }
          
          /* update the list */
          fatal_list.head = p->next;
          free((char*)p);
          if (fatal_list.head == NULL)
              fatal_list.tail = NULL;
      }
      else
          TR_DEBUG0(ERROR_PROCESSOR,BIT_1,0,"No message is waiting for reset button.\n");
      //blank_display();
      show_msg();
   }
   else
      TR_DEBUG0(ERROR_PROCESSOR,BIT_1,0,"No msg list is waiting for reset button.\n");

}

/****************************************************************************
 *    reset1_cb_r() : pop xsevere_list and send 1 back.
 ***************************************************************************/

void
reset1_cb_r(ErrorAckMode ack_mode)
{
   //change icon back
   set_message_icon("hand");
#ifdef VALMESS
	  if (valmess) //1-22-09
      fprintf (valmess, "VALMESS reset1_cb_r() entry, current_list = %s L%d\n", currentlist2str(current_list), __LINE__  );
#endif

   //contract the message since it's processed
   contract_message(-1, XmTextGetLastPosition(text));
   
   MSGNODE *p = NULL;
   struct err_recv_rec reply;  memset( &reply, 0, sizeof( reply ));

   TR_DEBUG0(ERROR_PROCESSOR,BIT_1,0,"Enter reset1_cb_r()");
   if (current_list == &yes_no_list)  { 
      current_list = NULL;
      p = yes_no_list.head;
      if (p != NULL)
      {
          /* send the response */
          reply.mtype = NORMAL_TYPE;
          reply.button_type = RESET_BUTTON;
          reply.mtext[0] = '\0';
          
          if (acknowledge_message(ack_mode, p))
	    {
#ifdef VALMESS
	  if (valmess) //1-22-09
      fprintf (valmess, "VALMESS reset1_cb_r() entry, current_list = %s, send_reply RESET1 Message L%d\n",
	       currentlist2str(current_list), __LINE__   );
#endif
              send_reply(p->msg.dest, reply);
	    }
          /* update the list */
          yes_no_list.head = p->next;
          free((char*)p);
          if (yes_no_list.head == NULL)
              yes_no_list.tail = NULL;
      }
      else
          TR_DEBUG0(ERROR_PROCESSOR,BIT_1,0,"No message is waiting for reset button.\n");
      //blank_display();
      show_msg();
   }
   else
       TR_DEBUG0(ERROR_PROCESSOR,BIT_1,0,"No msg list is waiting for reset button.\n");
}

/****************************************************************************
 *    continue_cb_r() : pop severe_list and send 0 back.
 ***************************************************************************/

void
cont_cb_r(ErrorAckMode ack_mode)
{
   //change icon back
   set_message_icon("hand");
#ifdef VALMESS
	  if (valmess) //1-22-09
      fprintf (valmess, "VALMESS cont_cb_r() entry, current_list = %s L%d\n", currentlist2str(current_list), __LINE__  );
#endif

   //contract the message since it's processed
   contract_message(-1, XmTextGetLastPosition(text));

   MSGNODE *p = NULL;
   struct err_recv_rec reply;  memset( &reply, 0, sizeof( reply ));

   TR_DEBUG0(ERROR_PROCESSOR,BIT_1,0,"Enter continue_cb_r()");
   if (current_list == &severe_list)  {
      current_list = NULL;
      p = severe_list.head;
      if (p != NULL)
      {
          /* send the response */
          reply.mtype = NORMAL_TYPE;
          reply.button_type = CONT_BUTTON;
          reply.mtext[0] = 1;
          
          if (acknowledge_message(ack_mode, p))
              send_reply(p->msg.dest, reply);
          
          /* update the list */
          severe_list.head = p->next;
          free((char*)p);
          if (severe_list.head == NULL)
              severe_list.tail = NULL;
      }
      else
          TR_DEBUG0(ERROR_PROCESSOR,BIT_1,0,"No message is waiting for continue/reset button.\n");
      //blank_display();
      show_msg();
   }
   else
       TR_DEBUG0(ERROR_PROCESSOR,BIT_1,0,"No msg list is waiting for continue/reset button.\n");
}

/****************************************************************************
 *    cont1_cb_r() :  popup continue_list and send 1 back.
 ***************************************************************************/

void
cont1_cb_r(ErrorAckMode ack_mode)
{

   //change icon back
   set_message_icon("hand");
#ifdef VALMESS
	  if (valmess) //1-22-09
      fprintf (valmess, "VALMESS cont1_cb_r() entry, current_list = %s L%d\n", currentlist2str(current_list), __LINE__  );
#endif

   //contract the message since it's processed
   contract_message(-1, XmTextGetLastPosition(text));
   
   MSGNODE *p = NULL;
   struct err_recv_rec reply;  memset( &reply, 0, sizeof( reply ));

   TR_DEBUG0(ERROR_PROCESSOR,BIT_1,0,"Enter cont1_cb_r()");
   if (current_list == NULL)  {
      TR_DEBUG0(ERROR_PROCESSOR,BIT_1,0,"End cont1_cb_r(),empty current_list");
#ifdef VALMESS
	  if (valmess) //1-22-09
      fprintf (valmess, "VALMESS cont1_cb_r() entry, current_list = NULL returning L%d\n", __LINE__  );
#endif
      return;
   }
   p = current_list->head;
   if ( current_list == &error_list )  {
       if (p != NULL)
       {
           /* send the response */
           reply.mtype = NORMAL_TYPE;
           reply.button_type = CONT1_BUTTON;
           reply.mtext[0] = 1;
           
           if (acknowledge_message(ack_mode, p))
              send_reply(p->msg.dest, reply);
           
           /* update the list */
           current_list->head = p->next;
           free((char*)p);
           if (current_list->head == NULL)
               current_list->tail = NULL;
       }
     else
       TR_DEBUG0(ERROR_PROCESSOR,BIT_1 ,0,"No message is waiting for continue button.\n");
     current_list = NULL;
     show_msg();
   }
   else
     TR_DEBUG0(ERROR_PROCESSOR,BIT_1,0,"No msg list is waiting for continue button.\n");
   
}

/****************************************************************************
 *    ack_cb_r() :  popup xsevere or fatal list and send 1 back.
 ***************************************************************************/
void
ack_cb_r(ErrorAckMode ack_mode)
{

   //change icon back
   set_message_icon("hand");
#ifdef VALMESS
	  if (valmess) //1-22-09
      fprintf (valmess, "VALMESS ack_cb_r() entry, current_list = %s L%d\n", currentlist2str(current_list), __LINE__   );
#endif

   //contract the message since it's processed
   contract_message(-1, XmTextGetLastPosition(text));

   MSGNODE *p = NULL;
   struct err_recv_rec reply;  memset( &reply, 0, sizeof( reply ));

   TR_DEBUG0(ERROR_PROCESSOR,BIT_1,0,"Enter ack_cb_r()");
   if (current_list == &fatal_list)  {
      p = current_list->head;
      if (p != NULL)
      {
          /* send the response */
          reply.mtype = NORMAL_TYPE;
          reply.button_type = ACK_BUTTON;
          reply.mtext[0] = 1;
          
          if (acknowledge_message(ack_mode, p))
              send_reply(p->msg.dest, reply);
          
          /* update the list */
          current_list->head = p->next;
          free((char*)p);
          if (current_list->head == NULL)
              current_list->tail = NULL;
      }
      else
          TR_DEBUG0(ERROR_PROCESSOR,BIT_1,0,"No message is waiting for ack button.\n");
      current_list = NULL;
      //blank_display();
      show_msg();
   }
   else if (current_list == &ok_list)  //127379
     {
      p = current_list->head;
      if (p != NULL)
      {
          /* send the response */
          reply.mtype = NORMAL_TYPE;
          reply.button_type = ACK_BUTTON;
          reply.mtext[0] = 1;
          
          if (acknowledge_message(ack_mode, p))
              send_reply(p->msg.dest, reply);
          
          /* update the list */
          current_list->head = p->next;
          free((char*)p);
          if (current_list->head == NULL)
              current_list->tail = NULL;
      }
      else
          TR_DEBUG0(ERROR_PROCESSOR,BIT_1,0,"No message is waiting for ack button.\n");
      current_list = NULL;
      show_msg();
   }   
   else
       TR_DEBUG0(ERROR_PROCESSOR,BIT_1,0,"No msg list is waiting for ack button.\n");

}


/****************************************************************************
 *    do_stack_traceback() : Issue a command back to the calling process.
		Error tool stays active.
 ***************************************************************************/
static void
do_stack_traceback(ev_nrc_Command command)
{
   TR_DEBUG1(ERROR_PROCESSOR,BIT_1,0,"Enter do_stack_traceback(%d)", command);
   struct err_recv_rec reply;  memset( &reply, 0, sizeof( reply ));
   /* send the response */
   reply.mtype = NON_RETURN_COMMAND;
   reply.button_type = NO_BUTTON_PRESS;
   reply.mtext[0] = command;
   if (current_list != NULL)  {
      MSGNODE *p = current_list->head;
      if ( p != NULL)  {
         send_reply(p->msg.dest, reply);
      } /* if p */
   } /* if current_list */
}

/****************************************************************************
 *    stack_traceback_cb_r() : dump the WhereStack to the user. ErrorTool
	stays active.
 ***************************************************************************/
void
stack_traceback_cb_r()
{
   TR_DEBUG0(ERROR_PROCESSOR,BIT_1,0,"Enter stack_traceback_cb_r()");
   do_stack_traceback(ev_nrc_UserStackTraceback);
}


/*************************************************************************
 *    blank_display() : blank all fields
 ************************************************************************/

void
blank_display()
{
   TR_DEBUG0(ERROR_PROCESSOR,BIT_1,0,"Enter blank_display()");

   set_message_label("background", "");
   set_error_info("", "", "", "", "");
   //display_blank_msg();
   clear_button_label();
   set_message_icon("hand");

   //after display is blanked, set the "Error information.." button to be
   //insensitive
   XtVaSetValues(infoButton, XmNsensitive, False, NULL);
   XtVaSetValues(dumpStackButton, XmNsensitive, False, NULL);

   TR_DEBUG0(ERROR_PROCESSOR,BIT_3,0,"End display_blank_msg()");

}

/***************************************************************************
 *    display_blank_msg() : display No error message, free msgstr.
 **************************************************************************/

void
display_blank_msg()
{
  set_text_field("No error message");
}

/***************************************************************************
 *    display_msg() : display the msg string
 **************************************************************************/

void
display_msg(char *message)
{
#ifdef VALMESS
	  if (valmess) //1-22-09
  fprintf (valmess, "VALMESS display_msg (%s) l%d\n", message?message: "", __LINE__   );
#endif

   TR_DEBUG0(ERROR_PROCESSOR,BIT_3,0,"Enter display_msg()");

   if (message != NULL) {
   //set_text_field(message);
   //load_test_tool(NULL, NULL, NULL);
       addto_text_field(message);
       //make this button sensitive
       XtVaSetValues(dumpStackButton, XmNsensitive, True, NULL);
       //if ( SaveLocalErrors == True ) // LTXtr07896 Save All Errors under Edit menu
       //{   // does not appear to work in the Error Tool. 5-2-97 VG
       save_error ( local_save_file, message );
           //}
   }
   else {
      display_blank_msg();
      XtVaSetValues(dumpStackButton, XmNsensitive, False, NULL);
   }

   TR_DEBUG0(ERROR_PROCESSOR,BIT_3,0,"End display_msg()");

}

char *current_error = NULL;    

//I think we should show your personally saved error text, not the whole stuff
void display_saved_errorlog()
    {
    //static XmString label[2];

    //if (!label[1])    label[1] = XmStringCreateLocalized("Current Error");
    //if (!label[0])    label[0] = XmStringCreateLocalized("Error log");
    
    TR_DEBUG0(ERROR_PROCESSOR, BIT_1, 0, "Enter display_saved_errorlog()");

    if (!*local_save_file)  //not set yet
        {
        show_warning_message("Can't find error log file.");
        return;
        }

    //close the file first
    if (localSaveFileFP)    fclose(localSaveFileFP);
    localSaveFileFP = NULL;

    FILE *errorFP = NULL;
    //find out the file size
    struct stat status;
    if (stat(local_save_file, &status) == -1 ||
        (status.st_mode & S_IFMT) != S_IFREG ||
        !(errorFP = fopen(local_save_file, "r")))
        {
        show_warning_message("Can't open errorlog file or it's empty!");
        return;
        }

    char *errorlog = NULL;
    if (!(errorlog = XtMalloc((unsigned)(status.st_size + 1))))
        {
        show_warning_message("Out of memory!");
        if(errorFP) fclose(errorFP);
        return;
        }

    if (!fread(errorlog, sizeof(char), status.st_size+1, errorFP))
        {
        show_warning_message("Warning: may not have read the entire file!");
        }

    errorlog[status.st_size] = '\0';  //null terminate

    //save the current error message
    if (current_error)    XtFree(current_error);
    current_error = XmTextGetString(text);
    //blank_display();

    //set the error log
    set_text_field(errorlog);
    XmTextSetCursorPosition(text, 0);

    //cleanup
    XtFree(errorlog);
    if(errorFP) fclose(errorFP);
    localSaveFileFP = fopen(local_save_file, "a+");

    //XtVaSetValues(errorlogButton, XmNlabelString, label[1], NULL);
    }

void display_current_error()
    {
    //show_msg(False);  //don't iconify even no error(otherwise strange)
    set_text_field((current_error ? current_error : ""));        
    //XtVaSetValues(errorlogButton, XmNlabelString, label[0], NULL);
    XmTextShowPosition(text, (XmTextPosition)strlen(current_error ?
                                                    current_error : ""));
    }

    
/****************************************************************************
 *    display_errorlog() :  start up editor to display errlog.txt file
 ***************************************************************************/   
void
display_errorlog()
{
    char *filename = NULL;

    TR_DEBUG0(ERROR_PROCESSOR,BIT_1,0,"Enter errorlog_cb_r()");

    if ((filename = tr_get_error_log_filename()) == NULL) {
        show_warning_message("Can't find error log file.");
    }
    else  {
       edit_file(filename);
    }
    if (filename)    free(filename);
    TR_DEBUG0(ERROR_PROCESSOR,BIT_1,0,"End errorlog_cb_r()");

}

char *
tr_get_error_log_filename()
{

   char filename[256];   memset( filename, 0, sizeof( filename ));
   static char *ltxhome = getenv("LTXHOME");

   if (ltxhome == NULL) {
      return (NULL);
   }
   else {
      snprintf(filename, sizeof(filename), "%s/testers/%s/log/errlog.txt", EV_NS(ltxhome), EV_NS(errorTesterName));
      return(strdup(filename));
   }

}

void
edit_file(char *filename)
{
    if (filename != NULL)
    {
        char command[512] = ""; // size is arbitrary
        static char *ename = getenv("EDITOR"); // prefer the EDITOR environment variable
        if (ename == NULL) // if EDITOR is empty, check VISUAL
            ename = getenv("VISUAL");

        if (ename != NULL)
            // if we found an editor defined in the environment, the use it.
        {
            snprintf(command, 512, "%s %s&", EV_NS(ename), EV_NS(filename));
        }
        else
            // if there's no editor defined in the environment, default to vi in
            // an xterm
        {
            fold_file(filename);
            snprintf(command, 512, "xterm -e vi %s&", EV_NS(filename));
        }
        system( command ); // run command

    }
}

void
SetIconTitle(Widget w, char *prog_name, int tcid_number, int test_number)
{
  char title[256];
  char hname[256];
  char icon_title[256];  
  char hostname[256];
  memset( title, 0, sizeof( title ));
  memset( hname, 0, sizeof( hname ));
  memset( icon_title, 0, sizeof( icon_title ));
  memset( hostname, 0, sizeof( hostname ));

  gethostname(hostname, sizeof (hostname));
  
  snprintf ( hname, sizeof(hname), "%s", EV_NS(prog_name));
  if ( errorHead == 2 )  // the "rule" is when head 2, capitalize the tool name.
    {                    // LTXun08637 needs head 2 icon title and tool title
      int len = strlen ( hname );  // 1-7-00 VG
      if ( len > 0 )
	{
	  for ( int nn=0; nn<len; nn++ ) // convert head 2 names to all caps.
	    {
	      hname[nn] = toupper ( hname[nn] );
	    }
	}
    }
   snprintf( icon_title, sizeof(icon_title), "%s %d:%d head %d", hname, test_number, tcid_number, errorHead );
   snprintf( title, sizeof(title), "%s %d:%d %s:%s head %d", hname, test_number, tcid_number, EV_NS(errorTesterName), hostname, errorHead );
   XtVaSetValues(w, XmNiconName, icon_title, NULL);
   XtVaSetValues (w, XmNtitle, title, NULL);
}

void
fold_file(char *filename)
{

   FILE *infile = NULL, *outfile = NULL;
   int count=0;
   char tmp_filename[2048];
   char buf[2001];
              memset( buf, 0, sizeof( buf ));
   strcpy( tmp_filename, "/tmp/ev_fold_file_XXXXXX" );

   set_watch_cursor();
   if ((outfile = ev_fmktemp( tmp_filename ) ) == NULL) {
      return;
   }
   if ((infile = fopen(filename, "r")) == NULL) {
       fclose( outfile );
      return;
   }
   while (fgets(buf , 2000, infile) != NULL) {
      fprintf(outfile, "%.1000s", EV_NS(buf));
      if (strlen(buf) > 1000) {      // vi does not like lines >= 1024
         fprintf(outfile, "\n");
         fprintf(outfile, "%s", EV_NS(buf+1000));
      }
   }
   fclose(infile);
   fclose(outfile);
   if ((infile = fopen(tmp_filename, "r")) == NULL) {
      return;
   }
   if ((outfile = fopen(filename, "w")) == NULL) {
      return;
   }
   while (fgets(buf , 2047, infile) != NULL) {
      fprintf(outfile, "%s", EV_NS(buf));
   }
   fclose(infile);
   fclose(outfile);
   unlink(tmp_filename);
   reset_tool_cursor();

}

void
reset_tool_cursor()
{

   XUndefineCursor( DisplayP, XtWindow(mainWindow) ); // 119648 04-07-2008 AE - get XtWindow now that mainWindow is ready.
   XFlush( DisplayP );

}

void
set_watch_cursor()
{
   if ( watch_cursor == 0 )  // create it ONCE, 5-2-94 VG
      watch_cursor = XCreateFontCursor( DisplayP, XC_watch );
   XDefineCursor( DisplayP, XtWindow(mainWindow), watch_cursor ); // 119648 04-07-2008 AE - get XtWindow now that mainWindow is ready.
   XFlush( DisplayP );
}

void install_tool_icon_fast( Window window, Display *display, char *bitmap ) // 5-2-94 VG
{
//int ret = 0, hotx = 0, hoty = 0;
//unsigned int stipple_w = 0, stipple_h = 0;
   XWMHints wmhints;
   memset( &wmhints, 0, sizeof( wmhints ));

   if ( window == 0 || display == NULL || bitmap == NULL )
   {
     if (errToolLogFP)       
       fprintf ( errToolLogFP, "install_tool_icon_fast(%s) has errors, Window = 0x%lX, Display* = 0x%p\n", 
         EV_NS(bitmap), window, display );
     return;
   }
   /*const char *real_disk_file = tr_find_file ( getenv ( "BITMAP_PATH" ), bitmap_file );
   if ( real_disk_file )  
   {
      ret = XReadBitmapFile ( display, window, real_disk_file,
         &stipple_w, &stipple_h, &tool_icon_pixmap, &hotx, &hoty );
      if ( ret != BitmapSuccess )
      {
         fprintf ( errToolLogFP, "install_tool_icon_fast(%s) had loading errors.\n", EV_NS(real_disk_file ));
         return; 
      }  
      else
      {
         wmhints.flags = IconPixmapHint;
         wmhints.icon_pixmap = tool_icon_pixmap;
         XSetWMHints( display, window, &wmhints );
         return;
      }
   }
   else
     fprintf ( errToolLogFP, "install_tool_icon_fast(%s) could not find file.\n",
     EV_NS(bitmap_file ));
     */
   Pixmap pixmap;
   if (!strcmp(bitmap, "hand"))
       pixmap = hand_pixmap;
   else if (!strcmp(bitmap, "fatal"))
       pixmap = fatal_pixmap;
   else if (!strcmp(bitmap, "severe"))
       pixmap = severe_pixmap;
   else if (!strcmp(bitmap, "error"))
       pixmap = error_pixmap;
   else if (!strcmp(bitmap, "warning"))
       pixmap = warning_pixmap;
   else if (!strcmp(bitmap, "information"))
       pixmap = information_pixmap;
   else if (!strcmp(bitmap, "question"))
       pixmap = question_pixmap;
   
   wmhints.flags = IconPixmapHint;
   wmhints.icon_pixmap = pixmap;
   XSetWMHints( display, window, &wmhints );
   return;                  
}

/* void get_current_key(char *tool, char *file, char *lineno)
 *
 * Store the current key using tool name, file name and lineno infomation
 * it is used to implement the "yes to all" function
 */
void get_current_key(char *tool, char *file, char *lineno)
    {
    //leave a space at the end to separate different keys
    currentKey = std::string(EV_NS(tool)) + ":" + EV_NS(file) + ":" + EV_NS(lineno) + " ";
    }

/* void update_keys()
 *
 * Update the yesToAllKeys when one of the "yes to all" button is activated
 * (these buttons include yesToAllButton/noToAllButton pair and
 * continueToAllButton. Update the yesToAllKeys only if the currentKey is not
 * in it.(this should be always true).
 */
 
void update_keys(int button_type)
    {
    //if any of the tool, file or lineno information in the currentKey is empty, don't
    //add it, we can not trust they are exactly from the same source (spr 89131)
    const char *tool_end = strchr(currentKey.c_str(), ':');
    const char *file_end = strchr(tool_end + 1, ':');
    const char *lineno_end = strrchr(currentKey.c_str(), ' '); //the tailing space
    if ((tool_end - currentKey.c_str()) == 0 || (file_end - tool_end) == 1 || (lineno_end - file_end) == 1)
        return;

    switch (errorTime)
        {
        case LoadTime:
            if (!LoadTimeYesToAllKeys || !strstr(LoadTimeYesToAllKeys, currentKey.c_str()))
                {
                int len = LoadTimeYesToAllKeys ? strlen(LoadTimeYesToAllKeys) : 0;
                LoadTimeYesToAllKeys = (char *)realloc(LoadTimeYesToAllKeys, len+currentKey.size()+1);
                strcpy(LoadTimeYesToAllKeys + len, currentKey.c_str());
                }
            break;
        case RunTime:
            if (!RunTimeYesToAllKeys || !strstr(RunTimeYesToAllKeys, currentKey.c_str()))
                {
                int len = RunTimeYesToAllKeys ? strlen(RunTimeYesToAllKeys) : 0;
                RunTimeYesToAllKeys = (char *)realloc(RunTimeYesToAllKeys, len+currentKey.size()+1);
                strcpy(RunTimeYesToAllKeys + len, currentKey.c_str());
                }
            break;
        case EditTime:
            if (!EditTimeYesToAllKeys || !strstr(EditTimeYesToAllKeys, currentKey.c_str()))
                {
                int len = EditTimeYesToAllKeys ? strlen(EditTimeYesToAllKeys) : 0;
                EditTimeYesToAllKeys = (char *)realloc(EditTimeYesToAllKeys, len+currentKey.size()+1);
                strcpy(EditTimeYesToAllKeys + len, currentKey.c_str());
                }
            break;            
        }

    switch (button_type)
        {
        case YES_ALL_BUTTON:
            yesToAll[yesno_yes] = True;
            break;
        case NO_ALL_BUTTON:
            yesToAll[yesno_no] = True;
            break;
        case CONT_ALL_BUTTON:
            yesToAll[continue1] = True;
            break;
        }
    }

/***********************************************************
 * void get_error_time()
 *
 * This function returns the time in which the error happens
 * Actually execpt LoadTime, RunTime and EditTime, there could
 * be some other time stage: unload, spawn tool, ...
 */
void get_error_time()
    {
    static BOOL loaded = NO;
    BOOL pgm_running = NO;    
    static NICIF_CLIENT *nicif_client = NULL;

    STS sts;        

    if (!nicif_client)
        {
        if (!nicif_sock)
            nicif_sock = new SOCK_IPC(errorTesterName, eNicif, sts);
        if (!sts.ok())
            {
              if (errToolLogFP)                
                fprintf(errToolLogFP, "ErrorTool: Can't create socket: %s\n", sts.msg());
            exit (1);
            }

        sts.clear();
        nicif_client = new NICIF_CLIENT(nicif_sock, errorHead, sts);
        if (!sts.ok())
            {
              if (errToolLogFP)                
                fprintf(errToolLogFP, "ErrorTool: Can't create NICIF_CLIENT: %s\n", sts.msg());
            exit (1);
            }
        }

    //tell if it's loaded
    sts.clear();
    EVX_LOAD_STATUS load_status = EVX_LOAD_NO_INFO;
    char *status_string = NULL;
        
    if (!loaded)
        {
        //although we got the loaded notification, we may get this before
        //the OnLoadFlow execution, make sure if it's loaded successfully or failed
        nicif_client->get_program_load_status(load_status, status_string, sts);
        delete [] status_string;
        if (!sts.ok())
            {
              if (errToolLogFP)                
                fprintf(errToolLogFP, "ErrorTool Can't get program load status: %s\n", sts.msg());
            exit (1);
            }
        if (load_status != EVX_LOAD_SUCCEEDED && load_status != EVX_LOAD_FAILED)//!loaded)
            {
            errorTime = LoadTime; //return LoadTime;  //error is in load time
            return;
            }
        //other wise it's loaded(either successful or fail), we don't need the global key anymore
        if (LoadTimeYesToAllKeys)
            free(LoadTimeYesToAllKeys);
        LoadTimeYesToAllKeys = NULL;
        loaded = YES;

        //now program is loaded
        if (errorTime != RunTime)
            errorTime = EditTime; //prepare editTime error
        }    

    //loaded
    //see if program is running
    sts.clear();
    nicif_client->is_program_running(pgm_running, sts);
    if (!sts.ok())
        {
          if (errToolLogFP)            
            fprintf(errToolLogFP, "ErrorTool: Error get program running state: %s\n", sts.msg());
        exit (1);
        }

    errorTime = pgm_running ? RunTime : EditTime;
    //Sometimes although error happens while program is running, the returned
    //value may not be true(why?), in production mode, because it's impossible
    //to be an EditTime error, we hard set it to be RunTime error
    if (cur_op_mode == EVX_PRODUCTION_MODE)
        errorTime = RunTime;
    }
                        
        
/****************************************************************
 * char *error_svnprintf(char s[], char *format, char fill, int len, ...)
 *
 * Implement the snprintf function. The return string length is exactly
 * 'len', s[] should be at least of size 'len'+1 (1 for the null terminator)
 * Here we assume the maximum print out size is 1024.
 *
 * s      - the char array to store print result
 * format - print format
 * fill   - the char to fill s if not long enough
 * len    - the desired length of the return string
 * ...    - variable arguments
 *****************************************************************/ 
const char *error_svnprintf(char s[], const char *format, char fill, int len, ...)
    {
    if (!format || !*format)
      return "";

    char temp_s[1024] = ""; //we assume maximum size of 1024
    va_list args;
    va_start(args, len);
    vsprintf(temp_s, format, args);
    va_end(args);

    int l = strlen(temp_s);
    if (l > len) l = len;
    memcpy(s, temp_s, l);
    if (l < len)
        memset(s + l, fill, len - l);
    s[len-1] = '\0';  //null terminate

    return s;
    }

/*search for the last pattern 'pat' in string 'src'*/
const char *error_strrstr(const char *src, const char *pat)
    {
    char *p1 = (char *)src;
    char *p2 = NULL;
    if (!src || !pat || (strlen(src) < strlen(pat)) || !(p2 = strstr(p1, pat)))
        return NULL;

    if (strlen(pat) == 0)
        return (src+strlen(src));

    while (p2)
        {
        p1 = p2;
        p2 = strstr(p1+strlen(pat), pat);
        }

    return p1;
    }


//this function uses the ltxprint utility(a printer selector) to select a
//printer to print the error text
void print_tpad(void */*data*/, char *printer)
{
    STS sts;
    if ( temp_print_file[0] )
        unlink(temp_print_file); //remove temporary file
    strcpy( temp_print_file, "/tmp/ev_print_XXXXXX.txt" );
    int fd = ev_mktemp_name( temp_print_file );
    if (errToolLogFP)      
      fprintf(errToolLogFP, "temp file is: %s\n", temp_print_file);
    save_error(temp_print_file, NULL);
    ltxprint_text(printer, temp_print_file, sts);
    //the last temp file will be removed when exit
}

// static Boolean is_abort_event(XEvent *event)
//
//   XEvent *event - a pointer to the event to be tested
//
//   Return value:
//       True  -  if the event is an abort event(Ctrl+Q)
//       False -  otherwise
//
//a helper function used to tell if the event is an abort event defined by programmer
static Boolean is_abort_event(XEvent *event);

static Boolean is_abort_event (XEvent *event)
    {
    char key_string[16];
    int len;
    KeySym keysym; 


    if (event->type != KeyPress)
        return False;

    len = XLookupString (&(event->xkey), key_string, 15, &keysym, NULL);
    key_string[len] = '\0';
 
    return ((keysym == ABORT_KEY_UC || keysym == ABORT_KEY_LC) &&
            (event->xkey.state & ControlMask)); 
    } 


/*  void set_wait_timeout(XtPointer timeout, XtIntervalId *)
 *
 *     timeout - a pointer to the timeout value to be decreased in this function
 *     XtIntervalId * - Note used
 *
 *     return value : none
 *
 *  This function is used to setup the timer function, it decreases the timeout
 *  value by one every 1 sec until it reaches 0. It is used with
 *  check_abort_event_or_timeout defined below to detect timeout, it is mainly
 *  used by expand_all and contract_all.
 */
void set_wait_timeout(XtPointer timeout, XtIntervalId *)
{
    int *timeout_value = (int *)timeout;
    (*timeout_value)--;
    if (*timeout_value <= 0)
    {
      if (errToolLogFP)        
        fprintf(errToolLogFP, "Timeout happened!\n");
      *timeout_value = 0; //timeout
    }
    else
    {
        //decreas one and reestablish itself, trigger each sec
        XtAppAddTimeOut(XtWidgetToApplicationContext(text), 1000, set_wait_timeout,
                        timeout);
    }
}

/*  int check_abort_event_or_timeout(int *timeout)
 * 
 *     int *timeout - a pointer to the timeout value
 *
 *     return value:
 *        0   -   nothing happens or don't care
 *        1   -   abort operation
 *        2   -   timeout
 *
 *  This function is used to detect abort event(defined by programmer as Ctrl+Q)
 *  or timeout event to allow the termination of expand_all and contract_all
 *  because these two operations can take a long time. In the mean while it also
 *  check for input from other enVision++ tools to errorTool(otherwise the
 *  message will be blocked while it is processing expand_all or contract_all.
 */
int check_abort_event_or_timeout(int *timeout)
{
    Window text_window = XtWindow(text);
    XtAppContext text_context = XtWidgetToApplicationContext(text);
    XAllowEvents(DisplayP, SyncKeyboard, CurrentTime);

    XEvent event;
    XtInputMask inputs;
    //experience shows use XCheckTypedWindowEvent will block the timer
    //while (XCheckTypedWindowEvent (DisplayP, text_window, KeyPress, &event) &&
    //       *timeout > 0)
    if (inputs = XtAppPending(text_context))
    {
        if (inputs & XtIMXEvent)
        {
            XtAppNextEvent(text_context, &event);
            if (is_abort_event(&event))
            {
              if (errToolLogFP)                
                fprintf(errToolLogFP, "Got abort event!\n"); //X event
              *timeout = 1; //disable timer
              return 1;  //abort event
            }
        }
        else if (inputs & (XtIMTimer | XtIMAlternateInput)) //timer or other
            //input source
            //input
            XtAppProcessEvent(text_context, XtIMTimer | XtIMAlternateInput);
    }

    //allow new errors from all other enVision++ tools, otherwize it gonna be
    //blocked until the routine which calls this finishes
    //only honour incoming error message, no X events or timer 
    if ((inputs = XtAppPending(errorToolContext)) && (inputs & XtIMAlternateInput))
        XtAppProcessEvent(errorToolContext, XtIMAlternateInput);
    
    if (*timeout <= 0)
        return 2; //timeout
    
    return 0; //no abort, no timeout
}

static void create_popup_menu(Widget parent)
    {
    //create the Btn2/3 and key(Home, End) translation table for text
      XtActionsRec textKeyBtnActions = {(char*) "keybtn_action", keybtn_action};
    String textKeyBtnTransTable = (String)"<Btn3Down>: keybtn_action(button3) \n \
                                <Btn2Down>: keybtn_action(button2) \n \
                                <Key>osfBeginLine: keybtn_action(keyHome) \n \
                                <Key>osfEndLine: keybtn_action(keyEnd) \n \
                                <Key>osfLeft: keybtn_action(keyLeft) \n \
                                <Key>osfRight: keybtn_action(keyRight)";
    XtAppAddActions(XtWidgetToApplicationContext(text), &textKeyBtnActions, 1);
    XtTranslations textKeyBtnTranslations = XtParseTranslationTable(
        textKeyBtnTransTable);
    XtOverrideTranslations(text, textKeyBtnTranslations);
    //create the popup menu
    String popup_items[] = {
      (String)"Clear all", (String)"Undo cut", (String)"Cut this error", (String)"Copy this error",
        (String)"Expand this error", (String)"Collapse this error", (String)"Expand all",
        (String)"Collapse all", (String)"Previous error", (String)"Next error", (String)"This error information",
        (String)"Copy" // sbadalya 142915 02-06-2015
    };

    XmString copyAcc = XmStringCreateLocalized ((char*) "Ctrl+C"); // sbadalya 142915 02-06-2015

    XmString menuitems[XtNumber(popup_items)];
    for (int i = 0; i < XtNumber(popup_items); i++)
       menuitems[i] = XmStringCreateLocalized(popup_items[i]);
    popup_menu = XmVaCreateSimplePopupMenu(text,(char*) "popup", popup_callback, 
	XmVaPUSHBUTTON, menuitems[0], 'r', NULL, NULL,
        XmVaSEPARATOR,                                   
	XmVaPUSHBUTTON, menuitems[1], 'U', NULL, NULL,
	XmVaPUSHBUTTON, menuitems[2], 'C', NULL, NULL,
	XmVaPUSHBUTTON, menuitems[3], 'y', NULL, NULL,
        XmVaSEPARATOR,                                   
	XmVaPUSHBUTTON, menuitems[4], 'E', NULL, NULL,
	XmVaPUSHBUTTON, menuitems[5], 'l', NULL, NULL,
        XmVaPUSHBUTTON, menuitems[6], 'd', NULL, NULL,
	XmVaPUSHBUTTON, menuitems[7], 's', NULL, NULL,                                   
        XmVaSEPARATOR,
        XmVaPUSHBUTTON, menuitems[8], 'P', NULL, NULL,
	XmVaPUSHBUTTON, menuitems[9], 'N', NULL, NULL,
        XmVaSEPARATOR,                                           
	XmVaPUSHBUTTON, menuitems[10], 'e', NULL, NULL,
    XmVaSEPARATOR, // sbadalya 142915 02-06-2015
    XmVaPUSHBUTTON, menuitems[11], 'o', "Ctrl<Key>C", copyAcc,
	NULL);	

    XmStringFree(copyAcc); // sbadalya 142915 02-06-2015

    Pixel bg;
    XtVaGetValues(XtParent(parent), XmNbackground, &bg, NULL);
    XtVaSetValues(popup_menu, XmNbackground, bg, NULL);
                  
    for (int ii = 0; ii < XtNumber(popup_items); ii++)
        XmStringFree(menuitems[ii]);
    }



// 137618 on centos 5.4 the errortool does not behave as it did on 4.6.
// for a cure(ish) read http://blogs.gnome.org/metacity/2007/12/24/stacking/
// this will fix the gnome desktop.
void centos_54_ontop_setting(Display *display, Widget frame )
{
  if (FloodMode && ErrorFlooding) // swat the focus grab
    return; 
  
  Atom net_active_win = XInternAtom( display, "_NET_ACTIVE_WINDOW", False);
  XClientMessageEvent ev;
  ev.type = ClientMessage;
  ev.display = display;
  ev.window = XtWindow(frame);
  ev.message_type = net_active_win;
  ev.format = 32;
  ev.data.l[0] = 1; // 1 if from app, 2 if from pager
  ev.data.l[1] = CurrentTime;  //timestamp MUST be the latest in order for the XRaiseWindow to work.
  ev.data.l[2] = 0; // requestor's currently active window, 0 if none
  XSendEvent(display, 
	     RootWindow(display, DefaultScreen(display)), FALSE,
	     SubstructureNotifyMask | SubstructureRedirectMask,
	     (XEvent *)&ev);
}

#include <pwd.h>
#include <vector>
// 137618 check to see if the kde desktop has the rule 
// for errortool to pop to the top od the window stack 
// and if it is not setup, do so on the users behalf.
void check_kde_fsp_user_setting()
{
  int nn=0;
  int rule = -1;
  int wuz = -1;
  FILE *fp = NULL;
  std::string output;
  std::vector <std::string> outputs;
  char line[1024], cmd[1024];
  memset(line, 0, sizeof(line));
  memset(cmd, 0, sizeof(cmd));
  
  // find out if we are running the kde window manager...
  outputs.clear();
  wuz = -1;
  memset(line, 0, sizeof(line));
  memset(cmd, 0, sizeof(cmd));
  strcpy( cmd, "dcop \"kwin*\" 2>&1" );  // command to issue, 138212 route stupid error message too, sheesh  
  fp = popen( cmd, "r"); // execute the command, retrieve the results
  if ( fp )
    {
      while ( fgets( line, sizeof(line), fp))
	{
	  outputs.push_back(line);
	  memset(line, 0, sizeof(line));
	}
      pclose(fp);
      wuz = 0;
    }
  
   if ( wuz == -1 || outputs.size() == 0 ) // the command didnt execute or there was no output
    {
      return; // abort operation
    }
  else // we have output, parse it
    {
      wuz = -1; // we are not using kwin, prove that we are..
      for (nn=0; nn<outputs.size(); nn++ ) // walk thru the response(s)
	{
	  // this is the message you get on gnome desktop
	  // ERROR: Couldn't attach to DCOP server! 
	  if ( outputs[nn].find ( "ERROR" ) != std::string::npos )
	    {
	      return; // we got an error, return
	    }
	  if ( outputs[nn].find ( "kwin" ) != std::string::npos )
	    {
	      wuz = 1;  // the user is running kwin 
	    }
	}
      if ( wuz == -1 ) // kwin not found, dont bother with the kde window rule
	return; 
    }
  
  //
  // phase 0 test passed to see if we need to bother with kde 
  // window rule instrumemtation
  //
  

 uid_t uid = 0;
 uid = getuid();
 char buf_passw[1024];
 int rc;
 struct passwd password;
 struct passwd *passwd_info;

 rc = getpwuid_r(uid, &password, buf_passw, 1024, &passwd_info);

 if (passwd_info == NULL)
 {
     if (rc != 0)
         errno = rc;
     return; // this failed, abort operation
 }

 sprintf( cmd, "%s/.kde/share/config/kwinrulesrc", passwd_info->pw_dir?passwd_info->pw_dir:"." );  // file to instrument
 fp = fopen( cmd, "r"); // open the file
 if ( fp )
   {
     while ( fgets( line, sizeof(line), fp)) // read the file
       {
	 output = line;
	 memset(line, 0, sizeof(line));
	 // check for the string "(Unison) Window settings for errortool" 
	 if ( output.find ( "(Unison) Window settings for errortool" ) != std::string::npos )
	   {
	     fclose(fp);  // its already instrumented.
	     return;      // we are done
	   }
       }
     fclose(fp); // close the file
   }
 else  // file not found, nothing to instrument
   {
     return; // abort operation 
   }

 //
 // phase 1 is complete, we now know if there is an instrumented 
 //  kwinrulesrc in the users account.
 //
 
 outputs.clear();
 wuz = -1;
 memset(line, 0, sizeof(line));
 memset(cmd, 0, sizeof(cmd));
 strcpy( cmd, "kreadconfig --file kwinrulesrc --group General -key count" );  
 fp = popen( cmd, "r"); // issue command to retrieve the number of window rules
 if ( fp )
   {
     while ( fgets( line, sizeof(line), fp))  // collect the resulting output
       {
	 outputs.push_back(line);
	 memset(line, 0, sizeof(line));
       }
     pclose(fp);  // and the command completes.
     wuz = 0;
   }
 // evaluate output contents
 if ( wuz == -1 || outputs.size() == 0 ) // the command didnt execute or there was no output
   {
     return; // abort operation
   }
 else // we have output, parse it
   {
     // convert outputs[0] to integer rule... it could have been an error message...
     if ( outputs.size() > 0 )
       {
	 rule = atoi ( outputs[0].c_str() ); 
	 // get that number, increment it by 1. we'll append a new rule
	 rule++;
       }
   }
 
 //
 // phase 2 is complete, weve contacted the KDE config system and found out the number
 // of window exception rules, since we will be creating a new one
 //

 if ( rule > 0 ) //write the new rule for errortool in the users kwinrulesrc
   {
     sprintf ( line, "kwriteconfig --file kwinrulesrc --group %d -key description \"(Unison) Window settings for errortool\"", rule );
     system (line);
     sprintf ( line, "kwriteconfig --file kwinrulesrc --group %d -key fsplevel 0", rule );
     system (line);
     sprintf ( line, "kwriteconfig --file kwinrulesrc --group %d -key fsplevelrule 2", rule );   
     system (line);
     sprintf ( line, "kwriteconfig --file kwinrulesrc --group %d -key wmclass errortool", rule ); 
     system (line);
     sprintf ( line, "kwriteconfig --file kwinrulesrc --group %d -key wmclasscomplete false", rule );  
     system (line);
     sprintf ( line, "kwriteconfig --file kwinrulesrc --group %d -key wmclassmatch 2", rule );  
     system (line);
     sprintf ( line, "kwriteconfig --file kwinrulesrc --group General -key count %d", rule );
     system (line);
   }
 

 //
 // phase 3 is complete, weve inserted a rule for errortool to ensure that it 
 // will pop to the top of the window stack, as is our requirement
 //

 outputs.clear();
 wuz = -1;
 memset(line, 0, sizeof(line));
 memset(cmd, 0, sizeof(cmd));
 strcpy( cmd, "dcop \"kwin*\"" );  // command to issue (again) 
 fp = popen( cmd, "r");
 if ( fp )
   {
     while ( fgets( line, sizeof(line), fp))
       {
	 outputs.push_back(line);
	 memset(line, 0, sizeof(line));
       }
     pclose(fp);
     wuz = 0;
   }
 
 // if "dcop "kwin*" does not return "kwin" then abort.
 if ( wuz == -1 || outputs.size() == 0 )  //the command didnt execute or there was no output
   {
      return; // so abort operation
   }
 else // we have output, parse it
   {
     for (nn=0; nn<outputs.size(); nn++ ) // convert all returned kwin window managers ( should only be one... )
       {
	 if ( outputs[nn].find ( "kwin" ) != std::string::npos )
	   {
	     outputs[nn].replace ( outputs[nn].length()-1, 1, "\0" ); // remove newline at end, genius
 	     sprintf ( line, "dcop %s KWinInterface reconfigure", outputs[nn].c_str() );
	     system (line);
	   }
       }
   }
  // were done. 
}
