////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 1993 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
//                                                                                //
//    Revision History:                                                           //
//										  //
//    02-05-17 ming          LTXun21472: Changed reconnect_interval from 5 to 1.  //    
//    01-10-23 ming          LTXun17353: Changed to raise the default dataviewer. //    
//    01-07-20 ming          LTXun17280: Changed to give visual feedback          //    
//                             when stdin is stopped.                             //
//    01-06-15 xanthe        No automatic resizing on stdin, spr 17247            //
//    00-08-29 pal           Added save_geometry 		       		  //
//    99-08-18 alam          Added crash logging capability                       //
//    98-05-27 VG            Work                                                 // 
//    98-04-21 VG,RL,SG      Mangled                                              //
//    94-05-10 Shelley Jeng  Created                                              //
//                                                                                //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <signal.h>
#include <ctype.h>
#include <sys/time.h>
#include <sys/param.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <pwd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <Xm/Xm.h>
#include <Xm/Text.h>
#include <Xm/SelectioB.h>
#include <Xm/ToggleB.h>
#include <X11/cursorfont.h>
#include "xclasslib/logo_label.hxx"
#include <Xm/DialogS.h>
#include <Xm/Form.h>
#include <Xm/Label.h>
#include <Xm/SeparatoG.h>
#include <Xm/PushB.h>
#include <Xm/ScrollBar.h>
#include <Xm/ScrolledW.h>
#include <Xm/MessageB.h>
#include <Xm/AtomMgr.h>
#include <Xm/Protocols.h>
#include <iostream>
#include <fstream>
#include <vector>
#include "include/util.h"
#include "opadsl.hxx"
#include "include/cmds.h"
#include "include/io_cmds.h"
#include "include/circlebuf.hxx"
#include "include/evxio.hxx"
#include "globalWid.hxx"
#include <Xm/MainW.h>
#include <xpm_handling.hxx>
#include "include/check_ltxhome.hxx"
#include <limits.h>

#include "DataViewer.xpm"

#define BUFSIZE MAX_MBUF

#define CLIENT_BACKLOG  5
#include <X11/keysym.h>
#if defined(LINUX_TARGET)
#include <X11/ap_keysym.h>
#endif

// stdin.cxx
//
//              Copyright 1991, LTX Corporation, Westwood, MA
//                          All rights reserved.
//
// Revision History
// 97-06-30    shm      Took the cast for the callback function out of the
//                      arguments for CreateStandardButtonBox() in
//                      create_stdin function.
// 97-01-02    sgorin   Created.
//
#include <Xm/RowColumn.h>

Widget popup_menu;
Widget current_text_widget;
// Forward declaration
extern void text_popup_callback(Widget, XtPointer, XtPointer);
static void create_popup_menu(Widget w);
static void mouseScroll(Widget, XtPointer, XEvent *);
static void xmAddMouseEventHandler( Widget widget );
Widget CreatesearchWindow(Widget);
Widget CreatemainWindow(Widget);
extern Widget MainWindow;
extern Widget SearchWindow;
XtAppContext  appContext;
COUNT  head = 1;
TEXT   tester[256] = "\0";
Display *display = NULL;
Widget toplevel;
extern Display *DisplayP;
extern Window WindowID;
extern XtAppContext context;
extern XmTextPosition tpos;
extern Widget Shell000; // allow tool to be uniconed & popped via EV_Comm object, 10-24-95 VG
XtIntervalId  timer_id;
const char* program_name = "dataviewer";
XmTextPosition  max_text_length	= 0;
Cursor gc_cursor[2];
OutputPadSL *opad = NULL;
int opad_ready = False; // can opad accept, display input
IPC_MSG iomsg;
SOCK_IPC *ioipc = NULL;
SOCK_IPC *env_ioipc = NULL;
Boolean reconnecting = False;
unsigned int reconnect_interval = 1; // try to reconnect once every 1 second,
                                      // we may want to change this
XtIntervalId reconnectTO; // tif.hxx,  12-29-94 sherryl Add reconnectTO.
static INT retries = 0;
XtInputId IoId;
XtInputId env_IoId;
Pixmap icon_bitmap = None; // LTXww00259, 5-27-98 VG
Boolean icon_argument = False;
static char *ltx_path = (char *) ltx_transform_path("/opt/ltx/ltx_os");

void update_tool_for_xdefaults();
void display_text();
void set_pop_state( int state ); //in callbacks.cxx,  LTXtr11388, 6-2-97 VG
void set_unicon_state( int state ); // LTXtr11388, 6-2-97 VG
void set_is_mapped ( int state );
void check_pop(); 
void tool_exit(int status = 0);

// from /vobs/ltx_ui/tif/stdin.hxx

// Routine to display the stdin dialog box
void display_stdin(Widget parent, const char *prompt);

// Routine to end the tester input state (stop the timers).  It is
// called whenever the tester program is disabled when it might be waiting
// for input.
void end_stdin(void);

// Routine called when the tester wants a response from the user
void get_stdin(Widget parent,
               char *prompt,
               void (*send_proc)(char *user_reply, void *data),
               void *data);

static Widget PseudoParent = NULL; // this is going to be the paned window 3-27-98 VG

// static Widget stdin_form= NULL;
static unsigned int flash_interval;
static unsigned int flash_delay_interval;
static unsigned int warn_interval;
static Widget flash_widget = NULL;
static Widget scrollw = NULL;
Widget tester_input = NULL;
static XtWorkProcId motion_work_id;
static XtIntervalId flash_timer_id;
static Boolean flash_state;
static Pixel pixels[2];
static Boolean cursor_on_first_line;
static void (*send_proc_ptr)(char *user_reply, void *data);
static void *send_proc_data;
static XtIntervalId warn_timer_id;
static Widget warning_box;

// Table of Contents
static  void popup_callback(Widget w, XtPointer closure, XtPointer);
static void get_resources(Widget w);
static void create_stdin(Widget parent);
static void set_label(const char *prompt);
void display_stdin(Widget parent, const char *prompt);
static Boolean response_sent(void);
static void stop_flash(void);
static void value_changed(Widget, XtPointer, XtPointer);
static Boolean motion_work_proc(XtPointer);
static void motion(Widget w, XtPointer, XtPointer);
static void flash(XtPointer, XtIntervalId *init);
static void start_flash(void);
static void warn(XtPointer, XtIntervalId *);
static void start_warn(Widget, XtPointer, XtPointer);
void get_stdin(Widget parent,
               char *prompt,
               void (*send_proc)(char *user_reply, void *data),
               void *data);
void end_stdin(void);
void print_hdr (DSP_HDR *hdr);
void dump_bytes (BYTE *src, INT len);
void do_connect(TEXT * tester_name, INT head_num, STS *sts);
static void DataViewerIo();
static void DataViewerIoEnv();
void setup_signal_handlers();
static VOID do_reconnect (BOOL);  // LTXww00259, 6-10-98 VG

// tasatrya, SPR148607 14/08/2014
extern bool comboFilled;
extern int initialFontSize;
void ReadFontSizeFromConfig(std::vector<char*>* vecConfigFile);
void InitFontSizeComboBox(int iInitVal);
void fontSizeOK_callback( Widget widget, XtPointer client_data, XtPointer call_data);
void SaveFontSizeToConfig(int iFontSize);

fd_set fds;
fd_set Fds;
typedef struct env ENV;
struct env
{
  TEXT        Tester[256];
  TEXT        DvName[256];  // added VG
  char        *Displayname; // LTXun00444 10-2-98 VG
  INT         sid;  /* socket id */
  INT         mypid;// added jrm
  LTXService  Service;
  HEAD_SET_TYPE    head;
  TBOOL       debug;
  TBOOL       labels;
  TBOOL       do_stdout;
  TBOOL       do_stdin;
  TBOOL       do_btup;
  TBOOL       do_dlist;
  TBOOL       do_syshdr;
  TBOOL       do_stdhdr;
  TBOOL       do_stderr;
  TBOOL       do_ocsout;
  TBOOL       do_ocsin;
  TBOOL       msgs;
  TBOOL       start_iconic;
  TBOOL       connect_envision;
};

ENV Env;

static void structure_events ( Widget, XtPointer, XEvent *event )
{
  switch ( event->type )
    {
    case UnmapNotify: set_is_mapped ( (int)False ); break;
    case MapNotify: set_is_mapped ( (int)True ); break;
    default : break;
    }
}

extern "C" void general_signal_handler (int sig);

void general_signal_handler(int sig)
{
    //block all the signals because we are handling a signal that should
    //cause this tool to exit with a bad status        
    sigset_t new_mask_set;
    sigfillset(&new_mask_set);
    sigprocmask(SIG_BLOCK, &new_mask_set, NULL);
    
    // We cannot execute things like free/delete and stream operations in
    // a signal handler because they are not re-entrant.
    // This is why I (Todor) am deleting all this code that has been here
    // for decades. The AGUTs are stressing the tool and the SIGTERM signal
    // sent by the parent coinsides with GUI operations causing malloc/free to
    // hang. This will cause Valgrind to detect memory leaks upon closing,
    // but I'll take that over a hangup.
    
    _exit(sig); // Using the version that does not clean up, otherwise we can hang up
  
}

void setup_signal_handlers()
{
  // Set up signal handlers.
  signal (SIGHUP,     general_signal_handler);
  signal (SIGILL,     general_signal_handler);
  signal (SIGIOT,     general_signal_handler);
#ifndef LINUX_TARGET
  signal (SIGEMT,     general_signal_handler);
#endif
  signal (SIGBUS,     general_signal_handler);
  signal (SIGSYS,     general_signal_handler);
  signal (SIGPIPE,    general_signal_handler);
  signal (SIGALRM,    general_signal_handler);
  signal (SIGTERM,    general_signal_handler);
  signal (SIGUSR1,    general_signal_handler);
  signal (SIGUSR2,    general_signal_handler);
  // 6/10/99, zim - Removed the following for LTXun04934.
  // (Dataviewer shouldn't exit on CTRL-Z.)...
  // signal (SIGTSTP,    general_signal_handler);
  signal (SIGSEGV,    general_signal_handler);
  signal (SIGFPE,     general_signal_handler);
  signal (SIGABRT,    general_signal_handler);
  
  // These comments and lines are from editorbcst/edbuffs.cxx, I have not tested
  // that this is actually the case - sherryl 30-mar-95
  // The following signal is not set because it screws up the dde:
  // signal (SIGTRAP,    signal_handler);
  // the next one does not work, but maybe someday it will

  // Do not catch normal interrupt signals
  // signal (SIGINT,     general_signal_handler);
  signal (SIGQUIT,    general_signal_handler);
}

void dataviewer_message ( const char* string )
{
  if ( string )
    {
      if ( opad_ready ) opad->appendText(string);
      else
	fprintf ( stderr, "dataviewer> %s", string );
    }
}

// This structure is used to pass information between TesterIo and the
// input callback routien, IoCb.
typedef struct _input_info
{
  INT     *read_head;
  bool	 *from_envision;
  DSP_HDR *rply;
} INPUT_INFO;


//-h- static void send_user_reply_to_tester(char *user_reply, void *data)
//
//       *user_reply - text to send to tester
//       *data - pointer to INPUT_INFO
static void send_user_reply_to_tester(char *user_reply, void *data)
{
  const int buf_size = 254;
  TEXT *p, send[buf_size+2]; // 254 characters + '\n' + '\0'
  const TEXT *const Tabs = " \t";
  INT   l;
  DSP_HDR r;
  INPUT_INFO *info = (INPUT_INFO *)data;
  STS sts;
  
  opad->ResumeScrolling(); // if the button is set, unset it.
  strncpy (send, user_reply, buf_size); // Leave room for `n'
  send[buf_size] = '\0';
  
  //ignore the leading tabs
  p = send + strspn(send, Tabs);
  
  l = strlen (p);
  
  memcpy (&r, info->rply, sizeof (DSP_HDR));
  r.len = l;
  if (true == *(info->from_envision))
       iomsg.write_msg (env_ioipc, r, sts);
  else
      iomsg.write_msg (ioipc, r, sts);
  if (l && sts.ok())
    iomsg.write (p, l, sts);
  else
      {
      dataviewer_message (sts.msg());
      return;
      }
  if (sts.ok())
      iomsg.close_write (sts);
  else
      dataviewer_message (sts.msg());
  
  *(info->read_head) = 0;  // This resets input condition.
}

// 6-10-98 VG
//-h-  static VOID do_reconnect ( BOOL keep_trying)
//
//      BOOL keep_trying - if YES this routine will again be added as a
//                         TimeOut routine
//
//  Calls do_connect in order to reconnect to the tester.  This would be needed
//  if the tester (or the processes that tif communicates with such as the
//  devif or dspif were to die and come back up since tif has been brought up.
//  The code that detects the loss of the devif or dspif should call
//  do_disconnect (NO) so that the values of Tester and head will not
//  destroyed.
//
//  If keep_trying is yes and the do_connect did NOT succeed another call
//  is made to XtAppAddTimeOut so that this function will be called yet  again.
//
static VOID do_reconnect ( BOOL keep_trying )
{
  char buffer [BUFSIZ];
  if (Env.debug )
    dataviewer_message ("[debug]In do_reconnect()\n");
  
  // If the tester variable does not really give a tester name write out
  // an error and exit, don't put this function back in as a time out.
  if ( !Env.Tester || !strlen(Env.Tester) )
    {
      dataviewer_message ("No tester name available, please reconnect manually.\n");
      return;
    }
  
  STS sts;
  do_connect ( Env.Tester, Env.head, &sts);
  if ( IoId > 0 ) // i.e. "connected"
    {
      sprintf ( buffer, "Successfully reconnected to tester %s\n", Env.Tester);
      dataviewer_message ( buffer );
    }
  else
    {
      // once every 30 seconds approx. print a message that we are waiting
      if ( ++retries == 6 )
	{ 
	  sprintf ( buffer, "Reconnect failed: %s\n", sts.msg());
	  dataviewer_message ( buffer );
	  retries = 0;
	}
    }
  
  // If the connect was not successful and we were told to keep_trying,
  // reset the X timer to try to reconnect yet again (by default the timer
  // is executed just once
  if ( /* !connected*/IoId == 0 && keep_trying )
    {
      reconnectTO = XtAppAddTimeOut (appContext, reconnect_interval*1000,
				     (XtTimerCallbackProc)do_reconnect,
				     (XtPointer) YES);
    }
  return;
}

//-h- void print_hdr (DSP_HDR *hdr)
void print_hdr (DSP_HDR *hdr)
{
  char buffer[128];
  sprintf ( buffer, "src(%4X)\t",   hdr->source);   dataviewer_message ( buffer );
  sprintf ( buffer, "dst(%4X)\t",   hdr->dest);     dataviewer_message  ( buffer );
  sprintf ( buffer, "cmd(%4X)\t",   hdr->cmd);      dataviewer_message  ( buffer );
  sprintf ( buffer, "hd (%4X)\t\n", hdr->head);     dataviewer_message  ( buffer );
  sprintf ( buffer, "sts(%8lX)\t",  hdr->status);   dataviewer_message  ( buffer );
  sprintf ( buffer, "len(%8d)\t",   hdr->len);      dataviewer_message  ( buffer );
  sprintf ( buffer, "eoc(%s)\n",    hdr->eoc ? "Y" : "N"); dataviewer_message ( buffer );
}

//-h- void dump_bytes (BYTE *src, INT len)
void dump_bytes (BYTE *src, INT len)
{
  INT bc;
  char buffer[1024];
  
  if (len == 0) return;
  sprintf ( buffer, "\nDATA (%d bytes):", len); 
  dataviewer_message ( buffer );
  for (bc = 0; bc < len; bc++)
    {
      if ((bc % 16) == 0) dataviewer_message ("\n\t");
      sprintf ( buffer, "%2X ", *src++); 
      dataviewer_message ( buffer );
    }
  dataviewer_message ("\n");
}

static void DataViewerIoBase(SOCK_IPC *ioipc_ptr, bool from_envision) // DataViewer I/O handling
{
  static DSP_HDR    Hdr;
  static DSP_HDR    rpl;
  static WORD      cmd = DSP_DATA;
  static BOOL      input_in_progress;
  static CIRCLEBUF  cbuf (64);
  static INT      read_head  = 0;
  static bool 	from_env = false;
  from_env = from_envision; // can't set from_env on declaration line and have it change.
  static INPUT_INFO input_info = {&read_head, &from_env, &rpl};
  static TEXT     question[256];

  INT   l, c = ' ';
  STS   sts (STS_MSG);
  BOOL  eoc = NO, contin = NO;
  TEXT  buf[1025], promptbuf[81], *p, buffer[1024];

  while (!eoc)
    {
      iomsg.read_msg (ioipc_ptr, Hdr, sts);
      if (!sts.ok())
	{
	  sprintf ( buffer, 
		    "Lost connection to evxio service on tester %s\nWill attempt to reconnect every %d second...\n",
		    Env.Tester, (int)reconnect_interval); 
	  dataviewer_message ( buffer );
	  if (input_in_progress)
	    {
	      end_stdin();
              opad->appendText("\nStandard input is reset by the DataViewer (read_error).\n");
	      input_in_progress = NO;
	    }
	  //// connected = NO; --> I'll use IoId as "connected"....
	  // Must take away this now, unless it will keep get back to here
	  if (IoId)
	    {
	      XtRemoveInput (IoId);
	      IoId = (XtInputId)0;
	    }
	  if (env_IoId)
	    {
	      XtRemoveInput (env_IoId);
	      env_IoId = (XtInputId)0;
	    }
	  if (reconnectTO)
	    {
	      XtRemoveTimeOut(reconnectTO);
	      reconnectTO = (XtIntervalId)0;
	    }
	  
	  // Set up an X timer routine to try to reconnect every so often
	  reconnectTO = XtAppAddTimeOut (appContext,
					 reconnect_interval*1000,
					 (XtTimerCallbackProc)do_reconnect,
					 (XtPointer) YES);
	  return;
	}
      
      if (Hdr.cmd == DSP_DATA)
	{
	  Hdr.cmd = cmd;
	  contin = YES;
	}
      else
	contin = NO;
        
      if (Hdr.len)
	iomsg.read (buf, Hdr.len);
        
      eoc = Hdr.eoc;
      if (eoc)
	iomsg.close_read();

      rpl.dest   = Hdr.source;
      rpl.source = Hdr.dest;
      rpl.head   = Hdr.head;
      rpl.status = DSP_OK;
      rpl.eoc    = YES;
      rpl.len    = 0;

      switch (Hdr.cmd)
	{
	case IO_FFLUSH:
	  rpl.cmd = IO_R_FFLUSH;
	  iomsg.write_msg (ioipc_ptr, rpl, sts);
	  if (sts.ok())
	      iomsg.close_write(sts);
	  else
	      dataviewer_message (sts.msg());
	  // cascade
	case IO_WRITE:
	  p = buf + (contin ? 0 : sizeof(IO_WRITE_HDR));
	  buf[Hdr.len] = '\0';

	  // Be careful to clear input requests only on output from
	  // the head being read.  95-04-11 jfs
	  // 95-04-20 jfs Added looking for output to both heads
	  if ((Hdr.head & read_head) && input_in_progress)
	    // cancel input now
	    {
	      end_stdin();
              opad->appendText("\nStandard input is reset by the DataViewer (io_write).\n");
	      input_in_progress = NO;
	      read_head = 0;
	    }

          // LTXun17353: raise the default dataviewer upon recieving a special string.
          if (strcmp(p,"SpecialStringToRaiseDefaultDataviewer") == 0 )
              {
              if (strstr(Env.DvName, "DataViewerDefault") == Env.DvName)
                  {
                  XWindowAttributes xwa;
                  if (XGetWindowAttributes( XtDisplay(Shell000), XtWindow(Shell000), &xwa )
                      && xwa.map_state != IsViewable )
                      {
                      XMapWindow ( XtDisplay(Shell000), XtWindow(Shell000) ); 
                      set_is_mapped ( True );
                      }
                  if (XtIsManaged(MainWindow))
                      XRaiseWindow(XtDisplay(MainWindow), XtWindow(MainWindow));
                  else
                      XtManageChild(MainWindow);
                  }
              break;
              }

              
	  if (Hdr.head & Env.head)
	    {
	      //
	      // There's no need to check the destination for
	      // these in the DataViewer. All of the data should
	      // just be routed to the output pad...
	      //
	      if (Hdr.dest == DEV_SYSHDR)
		{
		  check_pop();
		  opad->appendText (p);
		}
	      else
		{
		  // send DEV_OCSOUT and DEV_STDOUT to the transcript pad
		  check_pop();
		  opad->appendText (p);
		}

	      //if there is a question, save it to be printed on stdin
	      if(strcmp(p," ")&& strlen(p) < sizeof(question))
		strcpy(question,p);
	    }
	  else   // Hdr.head does not contain head
	    {
	      // 95-04-11 jfs  If Hdr.head does not match active head,
	      // save this output for possible prompting if the other
	      // head is not active in READ mode.
	      if (!(Hdr.head & read_head))
		{
		  if (Hdr.dest == DEV_STDOUT)
		    cbuf.append(p);
		}
	    }
	  break;

	case IO_READ:
	  read_head = Hdr.head;
	  c  = ' ';
	  //New tif ignores input request for the other head
	  if (Hdr.head != Env.head) // Input request for "other" head
	    {
	      l  = cbuf.len ();
	      TEXT *p1 = NULL;

	      cbuf.get (promptbuf, sizeof (promptbuf)-1);
	      // replace newlines
	      while ((p1 = strchr (promptbuf, '\n')))
		*p1 = '|';
	      memset (promptbuf+l, c, sizeof(promptbuf)-l);
	      // terminate prompt
	      promptbuf[sizeof (promptbuf) - 1] = '\0';
	      break;
	    }
	  else
	    {
	      memset (promptbuf, c, sizeof (promptbuf));
	      promptbuf[sizeof (promptbuf) - 1] = '\0';
	    }
	  rpl.cmd = IO_R_READ;
	  if (Hdr.dest == DEV_STDIN)
	    input_in_progress = YES;
	  else
	    {
	      sprintf ( buffer, "Unknown Device in I/O read: %X\n", Hdr.dest);
	      dataviewer_message ( buffer );
	      print_hdr (&Hdr);
	      dump_bytes ((BYTE *)buf, (INT)Hdr.len);
	    }
	  opad->ResumeScrolling();
	  opad->appendText(""); 
	  get_stdin(dataPane,
	            question,
	            send_user_reply_to_tester,
	            &input_info);
	  break;
	default:
	  sprintf ( buffer, "Unknown Command: %X\n", Hdr.cmd); 
	  dataviewer_message ( buffer );
	  print_hdr (&Hdr);
	  dump_bytes ((BYTE *)buf, (INT)Hdr.len);
	  if (input_in_progress)
	    {
	      // cancel input now
	      end_stdin();
              opad->appendText("\nStandard input is reset by the DataViewer (unknown_cmd).\n");
	      input_in_progress = NO;
	    }
	}
      cmd = Hdr.cmd;
    }
}

static void DataViewerIo() // DataViewer I/O handling
{
    DataViewerIoBase(ioipc, false);
}

static void DataViewerIoEnv() // DataViewer I/O handling
{
    DataViewerIoBase(env_ioipc, true);
}

static void do_connect_envision (bool reconnect)
{
  CONN_MSG  cxmsg;
  char buffer[1024];
  LTXService service = eAltEvxio;
  STS sts;
  
  //explicitly remove the last time out (while trying to reconnect),
  //so that request for connecting to a different tester can be granted.
  if(reconnect)
    {
      if (Env.debug)
	dataviewer_message ("[debug]In do_connect_envision. In reconnect sequence...\n");
      env_ioipc->close(sts); //Close the socket to evxio
      if (!sts.ok() && Env.debug )
	dataviewer_message("[debug]Could not close the socket to evxio (env_ioipc)\n");
      env_ioipc->setup (Env.Tester, service, sts);
      if (!sts.ok())
	{
	  if (Env.debug)
	    dataviewer_message ("[debug]problem connecting to evxio, env_ioipc->setup() failed\n");
	  env_IoId = (XtInputId)0; //i.e.  connected = NO;
	  return;
	} // else we did it.	   
    }
  else
    {
      if (Env.debug)
	{
	  sprintf ( buffer, "[debug]In do_connect_envision with tester %s and head %d\n", Env.Tester, Env.head );
	  dataviewer_message ( buffer );
	}
      //Set up the connection to evxio for io related communications.
      env_ioipc->setup (Env.Tester, service, sts);
      if (!sts.ok())
	{
	    if (Env.debug)
	      dataviewer_message("[debug]problem connecting to evxio via env_ioipc->setup()\n");
	    env_IoId = (XtInputId)0; //i.e.  connected = NO;
            return;
	}
      else
	{
	  if (Env.debug)
	    dataviewer_message ("[debug]In do_connect_envision. We succeeded.\n");
	}
    }
  
  env_IoId = XtAppAddInput( appContext , env_ioipc->sid(),
			(XtPointer) XtInputReadMask,
			(XtInputCallbackProc) DataViewerIoEnv, NULL);
  // Remember that we must register for evxio connection
  memset(&cxmsg, 0, sizeof(cxmsg));
  strcpy (cxmsg.name, Env.DvName ); // evxio
  cxmsg.id = Env.mypid; // added jrm
  cxmsg.head = Env.head;
  cxmsg.type = EV_IO_TYPE_DATAVIEWER;
  write (env_ioipc->sid(), &cxmsg, sizeof(cxmsg)); // pas it along to evxio
}

void do_connect (TEXT *tester_name, INT head_num, STS *sts) // 6-10-98 VG
{
  CONN_MSG  cxmsg;
  char buffer[1024];
  LTXService service = eEvxio;
  bool in_reconnect = false;
  
  //explicitly remove the last time out (while trying to reconnect),
  //so that request for connecting to a different tester can be granted.
  if(reconnectTO)
    {
      if (Env.debug)
	dataviewer_message ("[debug]In do_connect. In reconnectTO sequence...\n");
      XtRemoveTimeOut(reconnectTO);
      reconnectTO = (XtIntervalId)0;
      ioipc->close(*sts); //Close the socket to evxio
      if (!sts->ok() && Env.debug )
	dataviewer_message("[debug]Could not close the socket to evxio (ioipc)\n");
      ioipc->setup (tester_name, service, *sts);
      if (!sts->ok())
	{
	  if (Env.debug)
	    dataviewer_message ("[debug]problem connecting to evxio, ioipc->setup() failed\n");
          if (env_ioipc)
             env_ioipc->close(*sts);
	  return;
	} // else we did it.	   
	in_reconnect = true;
    }
  else
    {
      if (Env.debug)
	{
	  sprintf ( buffer, "[debug]In do_connect with tester %s and head %d\n", tester_name, head_num );
	  dataviewer_message ( buffer );
	}
      //Set up the connection to evxio for io related communications.
      ioipc->setup (tester_name, service, *sts);
      if (!sts->ok())
	{
	    if (Env.debug)
	      dataviewer_message("[debug]problem connecting to evxio via ioipc->setup()\n");
	    IoId = (XtInputId)0; //i.e.  connected = NO;
            return;
	}
      else
	{
	  if (Env.debug)
	    dataviewer_message ("[debug]In do_connect. We succeeded.\n");
	}
    }//else (if (reconnectTO))
  
  IoId = XtAppAddInput( appContext , ioipc->sid(),
			(XtPointer) XtInputReadMask,
			(XtInputCallbackProc) DataViewerIo, NULL);
  if (strcmp(Env.Tester, tester_name) != 0)
      strcpy ( Env.Tester, tester_name ); // put new info in our structure 
  Env.head = head_num;
  // Remember that we must register for evxio connection
  memset(&cxmsg, 0, sizeof(cxmsg));
  strcpy (cxmsg.name, Env.DvName ); // evxio
  cxmsg.id = Env.mypid; // added jrm
  cxmsg.head = head_num;
  cxmsg.type = EV_IO_TYPE_DATAVIEWER;
  write (ioipc->sid(), &cxmsg, sizeof(cxmsg)); // pas it along to evxio
  if (Env.connect_envision)
    do_connect_envision(in_reconnect);
}

void init_display ()
{
  Shell000 = toplevel;
  WindowID = XtWindow(Shell000);
  DisplayP = XtDisplay(Shell000);

  Cardinal argcnt;
  Arg  args[52];

  Widget ltx_logo = logoLabel(mainForm);
  argcnt = 0;
  XtSetArg(args[argcnt], XmNmarginWidth, 0); argcnt++;
  XtSetArg(args[argcnt], XmNmarginHeight, 0); argcnt++;
  XtSetArg(args[argcnt], XmNtopAttachment, XmATTACH_FORM); argcnt++;
  XtSetArg(args[argcnt], XmNbottomAttachment, XmATTACH_FORM); argcnt++;
  XtSetArg(args[argcnt], XmNtopOffset, 4); argcnt++;
  XtSetArg(args[argcnt], XmNx, 9); argcnt++;
  XtSetArg(args[argcnt], XmNy, 4); argcnt++;
  XtSetArg(args[argcnt], XmNwidth, 90); argcnt++;
  XtSetArg(args[argcnt], XmNheight, 36); argcnt++;
  XtSetArg(args[argcnt], XmNbottomAttachment, XmATTACH_WIDGET); argcnt++;
  XtSetArg(args[argcnt], XmNbottomWidget, dataPane); argcnt++;
  XtSetValues( ltx_logo, args, argcnt);

  opad = new OutputPadSL ( dataPane, "Output" ); // 4-21-98 VG
  create_stdin( dataPane ); // 3-30-98 VG
  opad->registerToggle (holdScreenButton); // 7-27-98 VG
  opad_ready = True; // now we can send text to opad.

  XmToggleButtonSetState (holdScreenButton, FALSE, FALSE);  // start allowing scrolling

  //create the popup menu for output text
  create_popup_menu(opad->wText);
  //create the popup menu for input text
  create_popup_menu(tester_input);
  // Add wheel scroll event handler for text panel
  xmAddMouseEventHandler(opad->wText);
  xmAddMouseEventHandler(tester_input);

  for (int ii=0; ii<2; ii++) gc_cursor[ii] = None;
  gc_cursor[0] = XCreateFontCursor( XtDisplay(Shell000), XC_watch );
  gc_cursor[1] = XCreateFontCursor( XtDisplay(Shell000), XC_question_arrow );

  XtAddEventHandler ( Shell000, StructureNotifyMask, False,
		      (XtEventHandler)structure_events, NULL );

  XtUnmanageChild ( XmSelectionBoxGetChild ( saveFileSelectionBox, XmDIALOG_HELP_BUTTON ));

  // configure limit text options thru xdefaults, if set 6-22-00 VG
  char *option = NULL;
  option = XGetDefault( XtDisplay(Shell000), "DataViewer", "doLimit" ); // un/limit
  if ( option != NULL )
    {
      if ( option[0] == 'Y' || option[0] == 'y' || option[0] == 'T' || option[0] == 't' )
	opad->set_save_flag ( True);
      else opad->set_save_flag (False);
    }
  option = XGetDefault( XtDisplay(Shell000), "DataViewer", "doLimitCharacters" ); // limit amount
  if ( option != NULL )
    {
      opad->set_text_limit ( atol (option) );
    }
  
  option = XGetDefault( XtDisplay(Shell000), "DataViewer", "saveLimit" ); // action
  if ( option != NULL )
    {
      if ( option[0] == 'Y' || option[0] == 'y' || option[0] == 'T' || option[0] == 't' )
	opad->set_save_action( True);
      else opad->set_save_action(False);
    }
  option = XGetDefault( XtDisplay(Shell000), "DataViewer", "saveLimitDirectory" ); // save dir
  if ( option != NULL )
    {
      opad->set_save_directory ( option );
    }
  
  set_pop_state((int)XmToggleButtonGetState(popButton) ); //in callbacks.cxx,  LTXtr11388, 6-2-97 VG
  set_unicon_state((int)XmToggleButtonGetState(uniconButton) ); // LTXtr11388, 6-2-97 VG
  
  if ( XmToggleButtonGetState(stdinButton) ) display_stdin ( dataPane, "");
  else
    {
      if (stdin_form && XtIsManaged(stdin_form)) // added 3-30-98 VG
	XtUnmanageChild(stdin_form);
    }
  
  if (Env.debug)
    {
      char buf[1024];
      sprintf (buf, "Tester:        %s\n", Env.Tester);                 opad->appendText (buf );
      sprintf (buf, "Name:          %s\n", Env.DvName);                 opad->appendText (buf );
      if ( Env.Displayname )
	{ sprintf (buf, "X Display:     %s\n", Env.Displayname); opad->appendText (buf ); }
      else { sprintf (buf, "X Display:    NULL <default>\n"); opad->appendText (buf ); }
      sprintf (buf, "Head:          %d\n", Env.head);                   opad->appendText (buf );
      sprintf (buf, "Debug on:      %s\n", Env.debug? "Yes":"No");      opad->appendText (buf );
      sprintf (buf, "Output stdout: %s\n", Env.do_stdout? "Yes":"No");  opad->appendText (buf );
      sprintf (buf, "Output stdin:  %s\n", Env.do_stdin? "Yes":"No");   opad->appendText (buf );
      sprintf (buf, "Output bootup: %s\n", Env.do_btup? "Yes":"No");    opad->appendText (buf );
      sprintf (buf, "Output dlist:  %s\n", Env.do_dlist? "Yes":"No");   opad->appendText (buf );
      sprintf (buf, "Output syshdr: %s\n", Env.do_syshdr? "Yes":"No");  opad->appendText (buf );
      sprintf (buf, "Output stdhdr: %s\n", Env.do_stdhdr? "Yes":"No");  opad->appendText (buf );
      sprintf (buf, "Output stderr: %s\n", Env.do_stderr? "Yes":"No");  opad->appendText (buf );
      sprintf (buf, "Output labels: %s\n", Env.labels? "Yes":"No");     opad->appendText (buf );
      sprintf (buf, "Print conn msg:%s\n", Env.msgs? "Yes":"No");       opad->appendText (buf );
    } 
}


void tool_exit(int status)
{
  if (Env.Displayname) delete Env.Displayname;  
  // if (IoId) XtRemoveInput(IoId); // Can hang tool upon exit due to mutex lock
  IoId = (XtInputId)0;
  if (ioipc) ioipc->close();
  //if (env_IoId) XtRemoveInput(env_IoId); // Can hang tool upon exit  due to mutex lock
  env_IoId = (XtInputId)0;
  if (env_ioipc) env_ioipc->close();

  // There appears to be a problem with the Solaris X code.  It sometimes hangs
  // in a call to _XFlushInt from XFreePixmap or XFreeCursor, leaving the
  // dataviewer running and hogging the CPU indefinitely.  I also got the hang
  // in _XFlushInt on a call to XtVaSetValues.  The only solution at this
  // point seems to be not calling XFreePixmap or XFreeCursor.  This doesn't
  // appear to be leaking memory in the X server, as subsequent runs seem to be
  // allocating icon_bitmap at the same address.
  // LTXun25776, jhj, 2003-02-24
  //if ( icon_bitmap ) XFreePixmap( XtDisplay(Shell000), icon_bitmap );
  //for (int ii=0; ii<2; ii++) XFreeCursor ( XtDisplay(Shell000), gc_cursor[ii] ); // dont leak X!
  
  // Dont sync (last argument) when coming here from the signal handler, or it will lock 
  // up on the nonrecursive Xt mutex:

  //To indicate that the application context should exit
  XtAppSetExitFlag(appContext);//sboyajya - SPR 162944 
}

void tool_exit_x( Widget, XtPointer, XtPointer)
{
  tool_exit(0);
}

void process_input_args ( int argc , char **argv )
{
  //from tio, void initenv (void)
  TEXT *p = NULL;
  INT argix;
  static char *uname = get_username();
  int dpid = 0;
    
  // Set up the defaults
  strcpy(Env.Tester, default_sim_name());

  dpid = (int) getpid();
  sprintf ( Env.DvName, "dataViewer_%s:%d", (uname ? uname : "None"), dpid );
  Env.sid     = 0;
  Env.Service = eDev;
  Env.head    = 1;
  Env.do_stdout = YES;
  Env.debug     = NO;
  Env.do_stdin  = YES;
  Env.do_syshdr = NO;
  Env.do_stdhdr = NO;
  Env.do_ocsout = NO; 
  Env.do_btup   = YES;
  Env.do_dlist  = YES;
  Env.do_stderr = NO;
  Env.do_ocsin  = NO;
  Env.labels    = NO;
  Env.msgs      = YES;
  Env.start_iconic = YES;
  Env.connect_envision = NO;
  Env.Displayname = NULL;
  
  // Check if the environment variables are set for LTX_TESTER or HEAD

  p = getenv ("LTX_TESTER");
  if (p) strncpy (Env.Tester, p, 256);
  
  p = getenv ("HEAD");
  if (p) Env.head = atoi(p);

  Env.mypid = (INT)getpid();
  
  for (argix = 1; argix < argc; argix++)
    {
      
      if ( !strcmp (argv[argix], "-debug"))
	{
	  Env.debug = YES;
	  printf ("Debug ON\n");
	}
      else if (!strcmp (argv[argix], "-d") || !strcmp (argv[argix], "-display"))
	{                                     // LTXun00444
	  char *dpy = argv[++argix];          // get the display name
	  int len = strlen ( dpy );           // how long is it ?
	  Env.Displayname = new char [len+2]; // make it so
	  strcpy (Env.Displayname, dpy );     // copy it
	  if (Env.debug) printf ("display from args = \"%s\"\n", Env.Displayname );
	}
      else if (!strcmp (argv[argix], "-t") || !strcmp (argv[argix], "-tester") )
	{
	  strcpy (Env.Tester, argv[++argix]);
	  if (Env.debug) printf ("tester from args = \"%s\"\n", Env.Tester);
	}
      else if (!strcmp (argv[argix], "-n") || !strcmp (argv[argix], "-name") )
	{
	  strcpy (Env.DvName, argv[++argix]);
	  if (Env.debug) printf ("DvName from args = \"%s\"\n", Env.DvName );
	}
      else if (!strcmp (argv[argix], "-hd") || !strcmp (argv[argix], "-head") )
	{
	  Env.head = atoi (argv[++argix]);
	  if (Env.debug) printf ("head from args = %d\n", Env.head);
	}
      else if (!strcmp (argv[argix], "-no_stdout"))
	{
	  Env.do_stdout = NO;
	}
      else if (!strcmp (argv[argix], "-no_btup"))
	{
	  Env.do_btup = NO;
	}
      else if (!strcmp (argv[argix], "-stdin"))
	{
	  Env.do_stdin = YES;
	}
      else if (!strcmp (argv[argix], "-no_dlist"))
	{
	  Env.do_dlist = NO;
	}
      else if (!strcmp (argv[argix], "-syshdr"))
	{
	  Env.do_syshdr = YES;
	}
      else if (!strcmp (argv[argix], "-stdhdr"))
	{
	  Env.do_stdhdr = YES;
	}
      else if (!strcmp (argv[argix], "-ocsin"))
	{
	  Env.do_ocsin = YES;
	}
      else if (!strcmp (argv[argix], "-stderr"))
	{
	  Env.do_stderr = YES;
	}
      else if (!strcmp (argv[argix], "-labels"))
	{
	  Env.labels = YES;
	}
      else if (!strcmp (argv[argix], "-noconnmsg"))
	{
	  Env.msgs = NO;
	}
      else if (!strcmp (argv[argix], "-iconic"))
	{
      icon_argument = True;
	  Env.start_iconic = YES;
	}
      else if (!strcmp (argv[argix], "-uniconic"))
	{
      icon_argument = True;
	  Env.start_iconic = NO;
	}
      else if (!strcmp (argv[argix], "-u2e"))
	{
	  Env.connect_envision = YES;
	}
      else if (!strncmp (argv[argix], "-help", strlen(argv[argix])) ||
	       !strcmp (argv[argix], "-?"))
	{
	  //            printhelp(argv[0]);
	  exit(0);
	}
      else
	{
	  printf ("Unknown argument \"%s\"\n", argv[argix]);
	  //            printhelp(argv[0]);
	  exit (-1);
	}
    }
}

int main(int argc, char *argv[])
{
  STS sts;
  SOCK_IPC dipc;
  ioipc  = &dipc;
  SOCK_IPC env_dipc;
  env_ioipc = &env_dipc;
  int initialState;
  
  process_input_args ( argc, argv );

  // Check for LTXHOME & set it to "/ltx" if it's not set
  check_ltxhome();

  // Setup the XFILESEARCHPATH and XUSERFILESEARCHPATH for data_viewer.
  // This is so data_viewer can find it's own app-default file if started standalone.

  evxSetFilesearchPath(getenv("LTXHOME"));
  
  Display *dname = XOpenDisplay ( Env.Displayname );
  if ( dname == NULL )
      {
      fprintf ( stderr, "%s can not open X Display\n", argv[0] );
      exit(1);
      } 
  XCloseDisplay (dname); // XtVaAppInitialize opens its own display

  toplevel = XtVaAppInitialize(&appContext, "DataViewer", NULL, 0,
                               &argc, argv, NULL,
                               XmNdeleteResponse, XmDO_NOTHING,
                               NULL,NULL);


  // arguments over-ride X resources
  if (icon_argument)
      {
      if (Env.start_iconic)
          XtVaSetValues(toplevel, XmNinitialState, IconicState, NULL);
      else
          XtVaSetValues(toplevel, XmNinitialState, NormalState, NULL);
      }
  
  display = XtDisplay (toplevel);
  MainWindow = CreatemainWindow(toplevel);
  XtAddCallback( toplevel, XmNdestroyCallback, // r10.0_LTXun01311 does not wm_close
                 (XtCallbackProc)tool_exit_x, (XtPointer)0);

  XtManageChild(MainWindow);
  WindowID = XtWindow(MainWindow);
  DisplayP = XtDisplay(MainWindow);
  reconnectTO = (XtIntervalId) 0;


  char hname[1024];
  memset( hname, 0, sizeof( hname ));

  sprintf ( hname, "%s", Env.DvName );
  if ( Env.head == 2 )  // the "rule" is when head 2, capitalize the tool name.
    {                   // LTXun08637 needs head 2 icon title and tool title
      int len = strlen ( "dataviewer" );  // 1-7-00 VG
      if ( strncasecmp ( hname, "dataviewer", len ) == 0 ) // only if the 1st word is
	{                                                  // dataviewer. Its not manditory....
	  for ( int nn=0; nn<len; nn++ ) // convert head 2 names to all caps.
	      hname[nn] = toupper ( hname[nn] );
	}
    }
  XtVaSetValues ( toplevel, XmNtitle, Env.DvName, XmNiconName, hname, NULL );

  // Set up the signal handler for interesting signals except for SIGCHLD.
  // (see below)
  setup_signal_handlers();

  Atom WmDeleteWindow = XmInternAtom( XtDisplay(toplevel ), const_cast<char *>("WM_DELETE_WINDOW"), False );
  XmAddWMProtocolCallback( toplevel, WmDeleteWindow, (XtCallbackProc)tool_exit_x, NULL);
  //r10.0_LTXun01311 does not wm_close, 12-2-98 VG

  init_display ();

  do_connect(Env.Tester, Env.head, &sts); // Connect to evxio
  if (!sts.ok())
      {
      printf("dataviewer> Could not connect to tester %s, exiting.\n", Env.Tester);
      exit(1);
      }

  XtVaGetValues(toplevel, XmNinitialState, &initialState, NULL);
  if (initialState == NormalState)
      {
      Env.start_iconic = NO;
      XtVaSetValues(toplevel, XmNiconic, False, NULL);
      }
  else
      {
      Env.start_iconic = YES;
      XtVaSetValues(toplevel, XmNiconic, True, NULL);
      }

  // changed to xpm 
  XpmAttributes xattr;
  xattr.valuemask = 0;
  XpmImage xxpm;  // make transparent icons

  int status = XpmCreateXpmImageFromData( (char**)DataViewer_bits, &xxpm, NULL );
  if(status == XpmSuccess)
  {
    icon_bitmap = CreateXpmPixmap( toplevel, &xxpm);
    XpmFreeXpmImage(&xxpm);
    XSync(XtDisplay (toplevel),True);
  }
  // end of icon creation

  // tasatrya, SPR148607 14/08/2014
  // read the default font for current user
  ReadFontSizeFromConfig(NULL);
  
  XtVaSetValues(toplevel, XmNiconPixmap, icon_bitmap, NULL);

  XtRealizeWidget (toplevel);
  XtAppMainLoop (appContext);
    
  XtDestroyApplicationContext (appContext); 

}


// stdin.cxx (from tif)
//  #####  ####### ######    ###   #     #
// #     #    #    #     #    #    ##    #
// #          #    #     #    #    # #   #
//  #####     #    #     #    #    #  #  #
//       #    #    #     #    #    #   # #
// #     #    #    #     #    #    #    ##
//  #####     #    ######    ###   #     #
// 3-27,30-98 VG
//extern HelpManager *helpMgr;
//extern ErrorManager *errMgr;
//extern ShellPad *Spad;

//-h- static Boolean enable_edit(XtPointer w)
//
//       w - Widget ID
//  Work proc to set the text widget editable after the copy.
static Boolean enable_edit(XtPointer w)
{
  XtVaSetValues((Widget) w, XmNeditable, True, NULL);
  return True;
}

//-h- static void disable_edit(Widget w, XEvent *, String *, Cardinal *)
//
//       w - Widget ID
//  Action routine disables editing and adds a work proc to enable it
//  after the copy
static void disable_edit(Widget w, XEvent *, String *, Cardinal *)
{
  XtVaSetValues(w, XmNeditable, False, NULL);
  XtAppAddWorkProc(XtWidgetToApplicationContext(w), enable_edit, 0);
}

//-h- static void key_press_handler(Widget w, XtPointer, XEvent *event)
//
//       w      - Widget ID
//       *event - KeyPress event
//  KeyPress event handler
static void key_press_handler(Widget w, XtPointer, XEvent *event, Boolean *)
{
  KeySym keysym;
  char buf[16];

  buf[0] = '\0';
  XLookupString(&event->xkey, buf, 16, &keysym, (XComposeStatus *)NULL);
  if (keysym == apXK_Copy)
    {
      // On the Apollo Copy does a cut.  The work-around is to set the
      // text widget non editable before doing the copy.
      // The editable resource is set back to True from a workproc.
      XtVaSetValues(w,
		    XmNeditable, False,
		    NULL);
      XmTextCopy(w, event->xkey.time);
      XtAppAddWorkProc(XtWidgetToApplicationContext(w), enable_edit, 0);
    }
  else if (keysym == XK_L8)
    {
      // Setting a translation for the Sun Paste key doesn't work,
      // so do the paste here.
      XmTextPaste(w);
    }
}

//-h- void AddTextActions(Widget w)
//
//       w - specifies the to get the actions
// Sets standard text/textfield actions for both sun and apollo keyboards.
// Adds a keypress event handler that handles the sun copy key and deals with
// abberations of the apollo copy key.
void AddTextActions(Widget w)
{
  static XtTranslations text_parsed;

  if (!text_parsed)
    {
      XtActionsRec actions[] =
      {
	{const_cast<char*>("ltx-disable-edit"), (XtActionProc) disable_edit}
      };
      int num_actions = sizeof(actions) / sizeof(actions[0]);

      // L6 is the Sun Copy key.
      // L10 is the Sun Cut key.  apCut is the Apollo cut key.
      // Shift Insert is the Apollo Ins key.
      static char translations[] =
	"<Key>L6: copy-clipboard()\n\
<Key>L10: cut-clipboard()\n\
<Key>apCut: cut-clipboard()\n\
Shift ~Meta ~Alt <Key>Insert: ltx-disable-edit()\n\
Ctrl ~Shift ~Meta ~Alt <Key>u: delete-to-start-of-line()\n\
<Key>apLineDel: delete-to-start-of-line() delete-to-end-of-line()\n\
~Ctrl Shift ~Meta ~Alt <Key>Delete: delete-to-start-of-line() delete-to-end-of-line()\n\
~Ctrl Shift ~Meta ~Alt <Key>Delete: delete-next-character()";

      XtAppAddActions(XtWidgetToApplicationContext(w), actions, num_actions);
      text_parsed = XtParseTranslationTable(translations);
    }
  XtOverrideTranslations(w, text_parsed);
  XtAddEventHandler (w, KeyPressMask, False, key_press_handler, 0);

}


static void popup_callback(Widget w, XtPointer closure, XtPointer)
{
  Position x, y;
  Dimension width, height;

  XtRemoveCallback(w, XmNpopupCallback, popup_callback, closure);
  XtVaGetValues(XtParent(/*Spad->opad->wText*/ PseudoParent ),
		XmNy, &y,
		XmNheight, &height,
		XmNwidth, &width,
		NULL);
  XtTranslateCoords(XtParent(/*Spad->opad->wText*/ PseudoParent), 0, y, &x, &y);
  y += height - 1;
  XtVaSetValues(scrollw, XmNwidth, width, NULL);
  XtVaGetValues(w, XmNwidth, &width, XmNheight, &height, NULL);
  // make sure it fits on screen
  if (x < 0)
    x = 0;
  else if ((int) (x + width + 10) >
	   (int) DisplayWidth(XtDisplay(w), DefaultScreen(XtDisplay(w))))
    x = DisplayWidth(XtDisplay(w), DefaultScreen(XtDisplay(w))) -
      width - 10;
  if (y < 0)
    y = 0;
  else if ((int) (y + height + 31) >
	   (int) DisplayHeight(XtDisplay(w), DefaultScreen(XtDisplay(w))))
    y = DisplayHeight(XtDisplay(w), DefaultScreen(XtDisplay(w))) -
      height - 31;
  XtVaSetValues(w, XmNx, x, XmNy, y, NULL);
}


//-h- static void get_resources(Widget w)
//
//       w - Any valid Widget will do

static void get_resources(Widget w)
{
  struct _resources
  {
    int FlashIntervalMsecs;
    int FlashDelaySecs;
    int WarnIntervalSecs;
  } resources;

#define offset(field) XtOffset(struct _resources *, field)
  XtResource Resources[] =
  {
    {
      const_cast<char*>("stdinFlashIntervalMsecs"),
      const_cast<char*>("StdinFlashIntervalMsecs"),
      XmRInt,
      sizeof(int),
      offset(FlashIntervalMsecs),
      XmRImmediate,
      (caddr_t) 800
    },
    {
      const_cast<char*>("stdinFlashDelaySecs"),
      const_cast<char*>("StdinFlashDelaySecs"),
      XmRInt,
      sizeof(int),
      offset(FlashDelaySecs),
      XmRImmediate,
      (caddr_t) 10
    },
    {
      const_cast<char*>("stdinWarnIntervalSecs"),
      const_cast<char*>("StdinWarnIntervalSecs"),
      XmRInt,
      sizeof(int),
      offset(WarnIntervalSecs),
      XmRImmediate,
      (caddr_t) 120
    },
  };
#undef offset

  XtGetApplicationResources(w, (XtPointer) &resources,
			    Resources, XtNumber(Resources), NULL, 0);
  flash_interval = resources.FlashIntervalMsecs;
  flash_delay_interval = 1000 * resources.FlashDelaySecs;
  warn_interval = 1000 * resources.WarnIntervalSecs;
}

static void create_stdin(Widget parent)
{
  if ( scrollw ) // if this widget is created, then we dont
    return;      // need to do the rest of the function

  Cardinal argcnt = 0;
  Arg args[52];
    
  XtInitializeWidgetClass(xmFormWidgetClass);
  argcnt = 0;
  XtSetArg(args[argcnt], XmNresizePolicy, XmRESIZE_GROW); argcnt++;
  XtSetArg(args[argcnt], XmNpaneMinimum, 80); argcnt++;
  XtSetArg(args[argcnt], XmNpaneMaximum, 1280); argcnt++;
  XtSetArg(args[argcnt], XmNheight, 190 ); argcnt++;
  XtSetArg(args[argcnt], XmNskipAdjust, True); argcnt++;
  XtSetArg(args[argcnt], XmNheight, 90 ); argcnt++;
  stdin_form = XtCreateWidget("stdin_form",
			      xmFormWidgetClass,
			      parent,
			      args,
			      argcnt);
  XtManageChild(stdin_form);
    
  get_resources(parent);
    
  scrollw = XtVaCreateManagedWidget("StdinSW",
				    xmScrolledWindowWidgetClass,
				    stdin_form,
				    XmNscrollingPolicy, XmAPPLICATION_DEFINED,
				    XmNvisualPolicy, XmVARIABLE,
				    XmNscrollBarDisplayPolicy, XmSTATIC,
				    XmNshadowThickness, 0,
				    XmNscrolledWindowMarginHeight, 2,
				    XmNscrolledWindowMarginWidth, 2,
				    XmNtopAttachment, XmATTACH_FORM,
				    XmNbottomAttachment, XmATTACH_FORM,
				    //  XmNbottomOffset, 5,
				    XmNleftAttachment, XmATTACH_FORM,
				    //  XmNleftOffset, 5,
				    XmNrightAttachment, XmATTACH_FORM,
				    //  XmNrightOffset, 5,
				    NULL);
  tester_input = XtVaCreateManagedWidget("StdinText",
					 xmTextWidgetClass, scrollw,
					 XmNeditMode, XmMULTI_LINE_EDIT,
					 NULL);
  flash_widget = tester_input;
  XtVaGetValues(tester_input, XmNbackground, &pixels[0], NULL);
  XtVaGetValues(tester_input, XmNforeground, &pixels[1], NULL);
  AddTextActions(tester_input);
}

static void set_label(const char * ) // not used anymore...
{
//   XmString string =
//     XmStringCreateLtoR((prompt && *prompt) ? prompt : " \n",
// 		       XmSTRING_DEFAULT_CHARSET);
//   //    XtVaSetValues(flash_widget, XmNlabelString, string, NULL);
//   XmStringFree(string);
}

void display_stdin(Widget parent, const char *prompt)
{
  create_stdin(parent);
  set_label(prompt);

  bool bMaped = false;
  // LTXun00617, unicon when input is required. 10-8-98 VG
  XWindowAttributes xwa;
  if (XGetWindowAttributes( XtDisplay(Shell000), XtWindow(Shell000), &xwa )
      && xwa.map_state != IsViewable )
    {
      XMapWindow ( XtDisplay(Shell000), XtWindow(Shell000) ); 

      XSetInputFocus(XtDisplay(MainWindow), RootWindow(XtDisplay(MainWindow), DefaultScreen(XtDisplay(MainWindow))), RevertToParent, CurrentTime);

      set_is_mapped ( True );

      bMaped = true;
    }
  
  if (XtIsManaged(stdin_form))
  {
    if (!bMaped)
    {
      //this comment is transfered from ErrorTool
      //instead of call XMapRaised directly, it is strange sometimes XMapWindow does
      //not map (deiconify) a window, this problem can be seen all over the internet
      //(see comp.windows.x.motif newsgroup) and the answer is always XMapWindow, but
      //sometimes it does not work, call it twice in a row seems to solve the problem
      //here (see spr 91727). Also call XRaiseWindow to pop it to the top - yufeng 09/03/2004
      //XMapRaised(display, winID);
      XMapWindow(XtDisplay(MainWindow), XtWindow(MainWindow));
      XMapWindow(XtDisplay(MainWindow), XtWindow(MainWindow));
      XSetInputFocus(XtDisplay(MainWindow), XtWindow(MainWindow), RevertToParent, CurrentTime);
      XSetInputFocus(XtDisplay(MainWindow), RootWindow(XtDisplay(MainWindow), DefaultScreen(XtDisplay(MainWindow))), RevertToParent, CurrentTime);
      check_pop();
    }
    else
    {
      XRaiseWindow(XtDisplay(Shell000), XtWindow(Shell000));
      XSetInputFocus(XtDisplay(stdin_form), RootWindow(XtDisplay(MainWindow), DefaultScreen(XtDisplay(MainWindow))), RevertToParent, CurrentTime);
    }
  }
  else
    XtManageChild(stdin_form);

  XmToggleButtonSetState(stdinButton, True, False);
}



//-h- static Boolean response_sent(void)
//
//  When the first line is terminated by `\n` and the cursor position is not
//  on the first line, this routine:
//      1. Removes the first linefrom the text widget.
//      2. Calls the send procedure.
//      3. Returns True.
//
//  Otherwise, this routine:
//      1. Sets cursor_on_first_line to True when the cursor is on the first
//         line, which is terminated by '\n' and there are characters
//         following '\n'.
//      2. Returns False;
//
static Boolean response_sent(void)
{
  Boolean sent = False;
  char *user_response = XmTextGetString(tester_input);
  char *nl = strchr(user_response, '\n');

  if (nl)
    {
      XmTextPosition insert_pos = XmTextGetInsertionPosition(tester_input);

      if ((user_response + insert_pos) <= nl)
	// Cursor is on the first line so set True when there are
	// characters following the newline.
	cursor_on_first_line =
	  XmTextGetLastPosition(tester_input) > (nl - user_response);
      else
	{
	  end_stdin();
	  XmTextSetString(tester_input, ++nl);
	  *nl = '\0';
	  XmTextSetInsertionPosition(tester_input,
				     insert_pos - strlen(user_response));
	  (send_proc_ptr)(user_response, send_proc_data);
	  sent = True;
	}
    }
  else
    cursor_on_first_line = XmTextGetLastPosition(tester_input) > 0;

  XtFree(user_response);
  return sent;
}

//-h- static void stop_flash(void)
//

static void stop_flash(void)
{
  if (flash_timer_id)
    {
      XtRemoveTimeOut(flash_timer_id);
      flash_timer_id = 0;
      if (flash_state)
	{
	  flash_state = 0;
	  XtVaSetValues(flash_widget,
			XmNbackground, pixels[flash_state],
			NULL);
	}
    }
}

//-h- static void value_changed(Widget, XtPointer, XtPointer)
//
// Value changed callback is called when the text widget's value changed.
// It is also called from motion_work_proc().

static void value_changed(Widget, XtPointer, XtPointer)
{
  // When we get here and there is a motion work proc pending, remove it,
  // so it won't call this routine for the same event.
  if (motion_work_id)
    {
      XtRemoveWorkProc(motion_work_id);
      motion_work_id = 0;
    }

  if (!response_sent())
    // The insertion point is still on the first line, but the user
    // is doing something, so stop annoying.
    stop_flash();
}


//-h- static Boolean motion_work_proc(XtPointer)
//
// The insertion cursor has moved without changing the text value, so call the
// value changed callback to determine if the cursor moved off the first line.

static Boolean motion_work_proc(XtPointer)
{
  motion_work_id = 0; // No need to remove this work proc, because returning
  // True does that.
  value_changed(0, 0, 0);
  return True;
}


//-h- static void motion(Widget w, XtPointer, XtPointer)
//
// Motion verify callback is called when the insertion point is about to be
// moved.  Set a work proc, which will be called after the insertion point
// is moved, in order to determine if the insertion point is not on the first
// line.

static void motion(Widget w, XtPointer, XtPointer)
{
  motion_work_id = XtAppAddWorkProc(XtWidgetToApplicationContext(w),
				    motion_work_proc, 0);
}


//-h- static void flash(XtPointer, XtIntervalId *init)
//

static void flash(XtPointer, XtIntervalId *init)
{
  unsigned int interval = (!init) ? flash_delay_interval : flash_interval;
  if (init)
    {
      flash_state = !flash_state;
      XtVaSetValues(flash_widget, XmNbackground, pixels[flash_state], NULL);
    }
  flash_timer_id = XtAppAddTimeOut(XtWidgetToApplicationContext(flash_widget),
				   interval, flash, 0);
}


//-h- static void start_flash(void)
//
//
static void start_flash(void)
{
  if (!flash_interval)
    return;
  flash_state = 0;
  flash(0, (XtIntervalId *)0);
}

//-h- static void warn(XtPointer, XtIntervalId *)
//
// The warning interval has elapsed, so put up the warning box
static void warn(XtPointer, XtIntervalId *)
{
  static Boolean prev_cursor_state = -1;

  warn_timer_id = 0;
  if (!warning_box)
    {
      warning_box = XmCreateWarningDialog(stdin_form, const_cast<char *>("TesterInputWarning"),
					  (ArgList)0, 0);
      XtUnmanageChild(XmMessageBoxGetChild(warning_box, XmDIALOG_CANCEL_BUTTON));
      XtUnmanageChild(XmMessageBoxGetChild(warning_box, XmDIALOG_SEPARATOR));
      XtUnmanageChild(XmMessageBoxGetChild(warning_box, XmDIALOG_HELP_BUTTON));
      
      XmString tstring = XmStringCreate (const_cast<char *>("Tester Input Warning"),
					 XmSTRING_DEFAULT_CHARSET);
      XmString ostring = XmStringCreate (const_cast<char *>("Dismiss"),
					 XmSTRING_DEFAULT_CHARSET);
      XtVaSetValues(warning_box,
		    XmNdialogTitle, tstring,
		    XmNokLabelString, ostring,
		    NULL);
      // XtAddCallback (warning_box, XmNhelpCallback, give_help, 0);
      XtAddCallback (warning_box, XmNokCallback, start_warn, 0);
      XmAddWMProtocolCallback(XtParent(warning_box),
			      XmInternAtom(XtDisplay(warning_box),
					   const_cast<char *>("WM_DELETE_WINDOW"),
					   False),
			      start_warn, 0);
    }
  
  if (prev_cursor_state != cursor_on_first_line)
    {
      char message[512] = "Please enter data for the tester";
      XmString string;
      
      prev_cursor_state = cursor_on_first_line;
      if (cursor_on_first_line)
	strcat(message, "\n\nYou may need to move the I-Beam\ncursor off the first line of the\nstdin input area");
      string = XmStringCreateLtoR(message, XmSTRING_DEFAULT_CHARSET);
      XtVaSetValues(warning_box, XmNmessageString, string, NULL);
      XmStringFree(string);
    }
  
  stop_flash();
  if (XtIsManaged(stdin_form))
    XRaiseWindow(XtDisplay(stdin_form), XtWindow(stdin_form));
  else
    XtManageChild(stdin_form);
  XtManageChild(warning_box);
}


//-h- static void start_warn(Widget, XtPointer, XtPointer)
//
// Start the warning timer and flashing

static void start_warn(Widget, XtPointer, XtPointer)
{
  if (warn_interval)
    warn_timer_id = XtAppAddTimeOut(
				    XtWidgetToApplicationContext(stdin_form),
				    warn_interval,
				    warn,
				    0);

  start_flash();
}


void get_stdin(Widget parent,
               char *prompt,
               void (*send_proc)(char *user_reply, void *data),
               void *data)
{
  send_proc_ptr = send_proc;
  send_proc_data = data;

  create_stdin(parent);
 
  if (response_sent())
    return;
  else
    {
      display_stdin(parent, prompt);
      start_warn(0, 0, 0);  // Also starts flash.
      XtAddCallback(tester_input,
		    XmNvalueChangedCallback, value_changed, 0);
      XtAddCallback(tester_input,
		    XmNmotionVerifyCallback, motion, 0);
      XmTextPosition insert_pos = XmTextGetInsertionPosition(tester_input);
      XmProcessTraversal(tester_input, XmTRAVERSE_CURRENT);
      XmTextSetInsertionPosition(tester_input, insert_pos);
    }
}


void end_stdin(void)
{
  stop_flash();
  set_label("");

  if (warn_timer_id)
    {
      XtRemoveTimeOut(warn_timer_id);
      warn_timer_id = 0;
    }

  if (warning_box && XtIsManaged(warning_box))
    XtUnmanageChild(warning_box);

  if ( tester_input )
    {
      XtRemoveCallback(tester_input,
		       XmNvalueChangedCallback, value_changed, 0);
      XtRemoveCallback(tester_input,
		       XmNmotionVerifyCallback, motion, 0);
    }
//   if (stdin_form  && XtIsManaged(stdin_form)) // added 3-30-98 VG
//     XtUnmanageChild(stdin_form);
}



/*******************************************************************/
/*                                                                 */
/* NAME:      mouseScroll                                          */
/*                                                                 */
/* FUNCTION:  do scrolling on button 4 and 5                       */
/*            scrolling width depend on shift and control keys     */
/*            without pressed key the scrollwidth 1/2 page         */
/*            with the control key                1   page         */
/*            with the shift key                  1   line         */
/*            Control + Shift is handled as Shift                  */
/*                                                                 */
/* INPUT:     Widget w              not relevant                   */
/*            XtPointer client_data really the scrollbar widget    */
/*            Xevent                the mosuse button event        */
/*                                                                 */
/* OUTPUT:    -                                                    */
/*                                                                 */
/* RETURN:    -                                                    */
/*                                                                 */
/* REMARKS:   Scrolling don't modify the selection.                */
/*            VG fixed unmodified scroll value, protected          */
/*            pointer values                                       */
/*                                                                 */
/*******************************************************************/
static void mouseScroll(Widget, XtPointer client_data, XEvent *event)
{
   Widget scrollbar = (Widget)client_data;
   int value_return = 0;
   int slider_size_return = 0;
   int increment_return = 0;
   int page_increment_return = 0;
   int count = 0;
   int step = 0;

   // protect our pointers a little.
   if ( scrollbar == NULL || event == NULL ) return; 
   if ( !XmIsScrollBar(scrollbar) ) return; 

   // get values for the scrollbar state
   XmScrollBarGetValues ( scrollbar,           // widget 
			 &value_return,        // Returns the ScrollBars slider position 
			 &slider_size_return,  // size of the slider 
			 &increment_return,    // amount of increment and decrement
			 &page_increment_return); // amount of page increment and decrement 

   // calculate the step wide according to the pressed keys 
   if ( event->xbutton.state & ShiftMask ) // shift == single step
     step = 1; 
   else if ( event->xbutton.state & ControlMask ) // ctrl = page
     step = page_increment_return; 
   else // without a pressed key, the scrollwidth is 1/2 page...
     {
       // step = page_increment_return >> 1;  (yeah, under ideal conditions...)
       step = (page_increment_return/4);  // may want to adjust this number
       if (step == 0) step = 1; // fallback for calculation failure
     }
   
   if ( event->xbutton.button == Button4 )
     {
       value_return -= step;
       if ( value_return < 0 )
	 value_return = 0;
     }
   else if ( event->xbutton.button == Button5 )
     { // and the max value for increment
       XtVaGetValues(scrollbar, XmNmaximum, &count, NULL);
       value_return += step;
       if ( value_return > count - slider_size_return )
	 value_return = count - slider_size_return;
     }
   
   // finally perform scrolling with the calculated step
   if ( event->xbutton.button == Button4  
	|| event->xbutton.button == Button5 )
     {
       XmScrollBarSetValues (scrollbar,              // widget
			     value_return,           // value
			     slider_size_return,     // slider_size
			     increment_return,       // increment
			     page_increment_return,  // page increment
			     True);                  // call notify callbacks 
     }
}

/*******************************************************************/ 
/*                                                                 */ 
/* NAME:      xmAddMouseEventHandler                               */ 
/*                                                                 */ 
/* FUNCTION:  Register the event handler for the button 4 and 5    */
/*                                                                 */
/* INPUT:     Widget widget is The list/text widget                */
/*                                                                 */
/*******************************************************************/
void xmAddMouseEventHandler( Widget widget )
{
  Widget scrollbar = NULL;
 
  XtVaGetValues(XtParent(widget), XmNverticalScrollBar, &scrollbar, NULL);
  
  /* handler for the scrolledList/ScrolledText */
  XtAddEventHandler(widget, ButtonReleaseMask, False,
		    (XtEventHandler) mouseScroll, scrollbar);
  
  /* and for the scrollbar itself */
  XtAddEventHandler(scrollbar, ButtonReleaseMask, False,
		    (XtEventHandler) mouseScroll, scrollbar);

} 

void keybtn_action(Widget w, XEvent *event, String *args, unsigned int *num_arg)
{
    if (*num_arg != 1)
        XtError("Wrong number of args to the translation routine in DataViewerTool!");

    current_text_widget = w;
    XmProcessTraversal( current_text_widget, XmTRAVERSE_CURRENT);
    char *action = args[0];
    if (strncmp((const char *)action, "button", 6) == 0) //button 2/3 actions
    {
        XButtonEvent *bevent = (XButtonEvent *)event;

        if (event->xany.type != ButtonPress)
            return;

        if (event->xbutton.button == 3) {
            XmMenuPosition(popup_menu, (XButtonPressedEvent *)(bevent));
            XtManageChild(popup_menu);
            Widget *children = NULL;
            int number = 0;
            XtVaGetValues ( popup_menu, XmNchildren, &children, XmNnumChildren, &number, NULL );
            if (current_text_widget == opad->wText && number == 3)
            {
                XtSetSensitive(children[0], false);  // diable cut
                XtSetSensitive(children[2], false);  // diable paste
            } else {
                XtSetSensitive(children[0], true);   // enable cut
                XtSetSensitive(children[2], true);   // enable paste
            }
        }
        return;
    }
}


static void create_popup_menu(Widget parent)
{
    XtActionsRec textKeyBtnActions = {(char*) "keybtn_action", keybtn_action};
    String textKeyBtnTransTable = (String)"<Btn3Down>: keybtn_action(button3) \n \
                                  <Btn2Down>: keybtn_action(button2)";
    XtAppAddActions(XtWidgetToApplicationContext(parent), &textKeyBtnActions, 1);
    XtTranslations textKeyBtnTranslations = XtParseTranslationTable(
        textKeyBtnTransTable);
    XtOverrideTranslations(parent, textKeyBtnTranslations);
    //create the popup menu
    String popup_items[] = {
      (String)"Cut      Ctrl+X", (String)"Copy    Ctrl+C", (String)"Paste    Ctrl+V" };

    XmString menuitems[XtNumber(popup_items)];
    for (int i = 0; i < XtNumber(popup_items); i++)
       menuitems[i] = XmStringCreateLocalized(popup_items[i]);
    popup_menu = XmVaCreateSimplePopupMenu(parent,(parent == opad->wText) ? (char *)"popup_output" : (char*) "popup_input", text_popup_callback, 
         XmVaPUSHBUTTON, menuitems[0], NULL, NULL, NULL,
         XmVaPUSHBUTTON, menuitems[1], NULL, NULL, NULL,
         XmVaPUSHBUTTON, menuitems[2], NULL, NULL, NULL,
         NULL);	
    
    Pixel bg;
    XtVaGetValues(XtParent(parent), XmNbackground, &bg, NULL);
    XtVaSetValues(popup_menu, XmNbackground, bg, NULL);
                  
    for (int ii = 0; ii < XtNumber(popup_items); ii++)
        XmStringFree(menuitems[ii]);
}

// tasatrya, SPR148607 14/08/2014
// if the parameter vecConfigFile is not NULL the function fills the vector vecConfigFile and exits
// if it NULL the function reads the saved font size and set initialFontSize variable for further use
// see callbacks.cpp
void ReadFontSizeFromConfig(std::vector<char*>* vecConfigFile)
{
    char configFullName[256];
    strncpy(configFullName, getenv("HOME"), 243); 
    strncat(configFullName, "/.data_viewer", 13);

    if (access(configFullName, R_OK) == 0)
    {
        std::string line;
        std::ifstream configFile (configFullName);
        std::string strTmp("FontSize=");
        if (configFile.is_open())
        {
            while (getline(configFile,line))
            {
                if (vecConfigFile)
                {
                    char* l = new char[strlen(line.c_str())];
                    strcpy(l, line.c_str());
                    vecConfigFile->push_back(l);
                    continue;
                }
                std::size_t found = line.find(strTmp);
                if (found != std::string::npos)
                {   
                    std::string strValue = line.substr(found + strTmp.length());
                    if (strValue.length() > 0)
                        initialFontSize = atoi(strValue.c_str());
                    else
                        initialFontSize = -1;

                    if (initialFontSize == 0)
                        initialFontSize = -1;

                    break;
                }
            }
        }
        configFile.close();
    }
    if (!comboFilled)
    {
        InitFontSizeComboBox(initialFontSize);
        initialFontSize = -1;
    }
}

