////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//       Confidential and Proprietary.  Copyright (C) 1994 by LTX,                //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//  LTX/Trillium reserves all rights, title and interest with respect to copying, //
//  modification or the distribution of such software programs and associated     //
//  documentation.                                                                //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//  bq 8/9/93 initial version under motif.
//            R5.6  06/20/96 DHJ    LTXtr06412:  Display RevisionData and
//                                  remove TARGET_NAME in help revision.

#include <Xm/Xm.h>
#include <Xm/Form.h>

#include <Xm/Label.h>
#include <Xm/Text.h>
#include <Xm/TextF.h>
#include <Xm/Separator.h>
#include <Xm/FileSB.h>
#include <Xm/MessageB.h>
#include <Xm/SelectioB.h>
#include <Xm/ScrolledW.h>
#include <Xm/DrawingA.h>
#include <X11/Intrinsic.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#include <common_code.hxx>
#include <fm_tool_help.h>
#include <Xm/ScrollBar.h>
#include <Xm/AtomMgr.h>
#include <stdlib.h>
#include <X11/Xlib.h>
#include <stdio.h>
#include <globalWid.hxx>
#ifdef EXPORT
#undef EXPORT
#endif

#include <time.h>     /* added 3-29-93, 12-9-93, 1-22-94 VG */
#include <evm_dashboard.hxx>   //86643 the dashboard/status bar assembly
#include <SciPlot.h>
#include <tool_swto.hxx>

#define CELL_WIDTH         117
#define CELL_HEIGHT         33
#define HEADERCELL_HEIGHT   33

extern SwLogObject * swtest;

extern const char *program_name;
extern Widget graph; // 3-15-94 VG
extern Display *DisplayP;
extern Window WindowID;

ev_SiteNumber siteNumber = 1; // LTXun19382 12-12-01 VG
EV_Comm_Container *commholder = NULL; // 88214 9/21/04 VG
static char *overlay_object_name = NULL; // for object overlay 9/9/04 VG
Gcm *gcm	      = NULL;
Pixmap ltx_map	      = None, sigma_map = None;
Widget xdef_dialog    = NULL, version_dialog = NULL;
EV_Comm *parent_comm  = NULL;
log_frame *LogFrame   = NULL;
evm_dashboard *idashboard = NULL; // 86643
// histogram replacement 6-3-05 VG
graph_sheet *sheet_histo = NULL;
int_resource *CellWidth = NULL, *CellHeight = NULL, *HeaderCellHeight = NULL;

extern void jamLogDisplay();
void client_message_handler( Widget, XtPointer, XEvent *event );

Widget evm_create_xdefault_dialog ( Widget parent, Gcm *local_gcm_pointer,  // 1-13-94 VG
     const char* local_program_name, XtCallbackProc update_callback );
void evm_add_xdefault_resource ( base_program_resource_object *app_resource );
void evm_initialize_xdefault_list ();
void evm_destroy_xdefault_dialog ();
const char* ev_GetLibraryRevision(); // not in any header files 5-1-94 VG
extern void tool_sig_handler(int sig, int code=0, sigcontext *scp=0, char *addr=0);
void ChangeSiteID( ev_SiteNumber );
extern Boolean enVision_site_locked();
void translate_logdata_to_histogram();
void translate_logdata_to_graph(); // 3-1-94 VG, in buildPlots.cxx
void initLogEnables( EVO_Log *logo);
void set_watch_cursor();
void init_sciplot ();

void UpdateStatus ( const char* string )  //86643 5/12/2004 VG
{
  if (idashboard)
    idashboard->SetMessage ( string );
}

void AlertStatus ( const char* string ) //86643 5/12/2004 VG
{
  if (idashboard)
    idashboard->SetAlertMessage ( string );
}

void ChangeSiteID( ev_SiteNumber newID )
{
  EV_SetToolTitle( WindowID, DisplayP, program_name, tr_sp->tshost,
		   tr_sp->tcid, EV_CURTP->GetProgNumber(), newID );

  siteNumber = newID; // redundent if called from siteChangeCB
  LogFrame->set_site_num ( siteNumber );
  TR_DEBUG1( LOG_TOOL, BIT_0, 0, "logTool ChangeSiteID(%d)", newID );

  if ( XtIsManaged(logWindow) )
    {
      LogFrame->update();
      LogFrame->draw_list();
    }
  else if ( XtIsManaged(histoWindow ) )
    {
      translate_logdata_to_histogram();
    }
  else if ( XtIsManaged(graph) )
    {
      translate_logdata_to_graph();
    }
}

void siteChangeCB( Widget parent, XtPointer, XtPointer)
{
    siteNumber = (ev_SiteNumber)enVision_get_site(parent);
    ChangeSiteID( siteNumber );
}

void process_input_arg ( int argc, char **argv ) // in enVisionInit.cxx
{
   TR_DEBUG0( LOG_TOOL, BIT_0, 0, "logTool process_input_arg()" );
   if ( argc > 1 )     // Check for command line arguments for object name, etc.
   {
      for ( int arg_count = 1; arg_count<argc; arg_count++ )
      {
         if  (strcmp (argv[arg_count], "-shmptr" ) == 0 )
         {
            arg_count++;
            TR_DEBUG1 ( LOG_TOOL, BIT_0, 0, "logTool option -shmptr : EV_Comm = %s", argv[arg_count]);
            EV_CommPtr ss ( argv[arg_count] );  // contruct a shmptr from input
            parent_comm = ss.dref();
            TR_DEBUG1 ( LOG_TOOL, BIT_0, 0, "logTool -shmptr, parent_comm = 0x%X", parent_comm );
         }
      }
   }
}

void make_version_dialog()
{
  if ( version_dialog == NULL )
  {
     Arg wargs[2];
     char information[4096];
     version_dialog = XmCreateMessageDialog( logTool, (String)"versionDialog", NULL, 0 );

     char* szAboutText = GetVersionString(program_name);

     if(szAboutText)
     {
         strcpy(information, szAboutText);
         delete[] szAboutText;
     }

     strcat (information, "\n\nThis program uses the Sciplot Widget.\n");
     strcat (information, "Copyright (c) 1996 Robert W. McMullen.\n");
     strcat (information, "Portions of the SciPlot Widget source code, as marked, are\n");
     strcat (information, "Copyright (c) 1993 Alan Richardson <mppa3@syma.sussex.ac.uk> \n");
     strcat (information, "\nThis library is free software; you can redistribute it and/or \n");
     strcat (information, "modify it under the terms of the GNU Library General Public License\n");
     strcat (information, "as published by the Free Software Foundation; either version 2\n");
     strcat (information, "of the License, or (at your option) any later version. \n");
     strcat (information, "This library is distributed in the hope that it will be useful, \n");
     strcat (information, "but WITHOUT ANY WARRANTY; without even the implied warranty of\n");
     strcat (information, "MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the\n");
     strcat (information, "GNU Library General Public License for more details. \n");
     strcat (information, "\nYou should have received a copy of the GNU Library General Public\n");
     strcat (information, "License along with this library; if not, write to the Free Software\n");
     strcat (information, "Foundation, Inc., 675 Mass Ave, Cambridge, MA 02139, USA. \n");

     XmString mess = XmStringCreateLtoR( information, XmSTRING_DEFAULT_CHARSET);
     XtSetArg ( wargs[0], XmNmessageString, mess );
     XtSetValues ( version_dialog, wargs, 1 );
     XmStringFree ( mess );
     XtUnmanageChild(XmMessageBoxGetChild( version_dialog, XmDIALOG_HELP_BUTTON));
  }
  XtManageChild ( version_dialog );
}


void set_watch_cursor()
{
  if (gcm)
    gcm->change_window_cursor( WindowID, GCM_CURSOR_0 );

   XFlush( XtDisplay(logTool) );
}

void reset_tool_cursor ()
{
   XUndefineCursor( XtDisplay(logTool), XtWindow (logTool) );
   XFlush( XtDisplay(logTool) );
}

void exit_tool_really(int sig = 0)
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

 // fprintf(stderr, "exit_tool_really logTool %d and %d\n",
 //               (int)DisplayP, (int)WindowID);

  TR_DEBUG0 ( LOG_TOOL, BIT_0, 0, "exit_tool_really()" );
  static int exit_tool_sema= 0;
  
  if (!exit_tool_sema && DisplayP) { // 08-26-2004 91722 MEM
    exit_tool_sema = 1;
    if (swtest != NULL) // 104427 10-26-2005 MEM
    {
        delete swtest;
        swtest = NULL;
    }

    if (mainWindow) {// 08-26-2004 91722 MEM
        // stop listening client message event handling function
        // we cannot accept incoming messages when we are shutting down.
        XtRemoveEventHandler ( XtParent(mainWindow), NoEventMask, TRUE,
                              (XtEventHandler)client_message_handler,  NULL  );
    }

    // do this now so as not to risk ErrorTool w/ non-fatal x errors
    ev_reset_X11_error_handlers();   // send x errors back to stdout

    // if we're in the fatal x error situation, check to see if we still can
    // talk with the display
    Display *tmp_display = NULL;
    if (sig == EV_X_FATAL_ERROR_SIGNAL) tmp_display = XOpenDisplay(NULL);

    // We really want to clean up if we can. If we don't clean up, it leads to BadWindows.
    // If we're not in a fatal x error condition, then we can ask for the semaphore
    // and wait until we can get it. If we ARE in a fatal x error condition, then
    // first we must have a display and the semaphore must be available otherwise
    // we'll hang around fer ever. 79760 3-15-04 MEM
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
    if ( sig != EV_X_FATAL_ERROR_SIGNAL
         || (tmp_display && tryShmLock)) {
      if ( LogFrame )
        {
          EVO_Log *logg = LogFrame->get_log();
          if ( logg )
    	{
        SharedMemory::lock shmLock;
    	  if ( logg->AmIRegistered() )
    	    logg->UnRegister (); // unregister object or youll get bad windows
    	}
        }

      {
        SharedMemory::lock shmLock;
        if ( parent_comm )
	  parent_comm->set_child_pid(0); // stopping this instance of the tool

	commholder = EV_CURTP->GetCommContainer(); // 88214 9-21-04 VG
	if (commholder)
	  {
	    commholder->dealloc_comm(parent_comm );
	    parent_comm = NULL;
	  }
      }

      evm_destroy_xdefault_dialog ();
      if ( ltx_map != None ) {
          XmDestroyPixmap ( XtScreen(logTool), ltx_map );
          ltx_map = None; // 08-26-2004 91722 MEM
      }

      if (idashboard) delete idashboard; idashboard = NULL; // 86643
      if (LogFrame) { delete LogFrame; LogFrame = NULL; }
    }
    if (tmp_display) XCloseDisplay(tmp_display);  // close the tmp display.
    // 08-26-2004 91722 MEM
    tmp_display = NULL;
    if (DisplayP) XCloseDisplay(DisplayP);
    DisplayP = NULL;
    tr_cleanup();
  }
  exit(0);
}

void initalize_gcm ( Display *dpy, Window wid, const char *program_string )  // generic gcm initialization
{
   if ( wid == 0 ) return;
   if ( gcm != NULL ) return;
   if ( gcm == NULL ) gcm = new Gcm;   // make a Graphics Context Manager
   if ( gcm )  // set up the basics first ...
   {
     gcm->set_display (dpy);
     gcm->set_screen ( DefaultScreen( gcm->get_display()) );
     gcm->set_planes ( XDisplayPlanes ( gcm->get_display(), gcm->get_screen()) );
     gcm->set_cmap   ( DefaultColormap( gcm->get_display(), gcm->get_screen()) );
     if ( gcm->get_planes() > 1 )gcm->color_init(); // color initialization
     else gcm->mono_init();

     gcm->init_tool_colors( program_name );
     gcm->init_tool_fonts( program_name );

     //gcm->init_color(  4, gcm->get_display(), gcm->get_cmap(), "#B6AEA6", "headerBorder", program_string, GCM_WHITE );
     //gcm->init_color(  5, gcm->get_display(), gcm->get_cmap(), "#F3E4C5", "header", program_string, GCM_BLACK );
     gcm->init_color(  16, gcm->get_display(), gcm->get_cmap(), "#100100", "logColor0",  program_string, GCM_BLACK );
     gcm->init_color(  17, gcm->get_display(), gcm->get_cmap(), "#006400", "logColor1",  program_string, GCM_BLACK );
     gcm->init_color(  18, gcm->get_display(), gcm->get_cmap(), "#FFF68F", "logColor2",  program_string, GCM_BLACK );
     gcm->init_color(  19, gcm->get_display(), gcm->get_cmap(), "#2368BD", "logColor3",  program_string, GCM_BLACK );
     gcm->init_color( 20, gcm->get_display(), gcm->get_cmap(), "#A60049", "logColor4",  program_string, GCM_BLACK );
     //gcm->init_color( 11, gcm->get_display(), gcm->get_cmap(), "#CDC1C5", "cellBackground", program_string, GCM_WHITE );
     gcm->init_color( 24, gcm->get_display(), gcm->get_cmap(), "#FFFFFF", "graphBackgroundColor", program_string, GCM_WHITE );
     gcm->init_color( 25, gcm->get_display(), gcm->get_cmap(), "#000000", "graphForegroundColor", program_string, GCM_WHITE );

     gcm->init_gc ( -1, wid, GCM_TEXT_FONT, 0 ); // init all GCs
     gcm->change_font_in_gc ( GCM_TEXT_FONT, GCM_2 );
     gcm->change_font_in_gc ( GCM_TEXT_FONT, GCM_3 );
     gcm->change_font_in_gc ( GCM_TEXT_FONT, GCM_4 );
     XSetForeground ( gcm->get_display(), (GC)gcm->get_GC(5), gcm->get_color( 8 ) );
     XSetBackground ( gcm->get_display(), (GC)gcm->get_GC(5), gcm->get_color( GCM_CELL_BORDER ) );  // 8-5-93 VG

     gcm->init_standard_cursor ( GCM_CURSOR_0, gcm->get_display(), WindowID, XC_watch ); // creates and loads a cursor  1-16-93
     gcm->init_standard_cursor ( GCM_CURSOR_1, gcm->get_display(), WindowID, XC_dotbox ); // creates and loads a cursor  1-16-93
     gcm->init_standard_cursor ( GCM_CURSOR_2, gcm->get_display(), WindowID, XC_icon );
     gcm->init_standard_cursor ( GCM_CURSOR_3, gcm->get_display(), WindowID, XC_sb_v_double_arrow );
     gcm->init_standard_cursor ( GCM_CURSOR_4, gcm->get_display(), WindowID, XC_sb_h_double_arrow );
   }
}

void client_message_handler( Widget, XtPointer, XEvent *event )
{
   if ( event->type != ClientMessage )
   {
      TR_DEBUG0( LOG_TOOL, BIT_1, 0, "Ouch, that wasnt a client message !!!" );
   }
   else
   {
     int16 message1 = ((window_notify_data_field *)&event->xclient.data)->param1;
     int16 message2 = ((window_notify_data_field *)&event->xclient.data)->param2;
     int16 message3 = ((window_notify_data_field *)&event->xclient.data)->param3;
     int16 message4 = ((window_notify_data_field *)&event->xclient.data)->param4;
     TR_DEBUG8( LOG_TOOL, BIT_1, 0, "LogTool client message ( %d(0x%X), %d(0x%X), %d(0x%X), %d(0x%X) )",
          message1, message1, message2, message2, message3, message3, message4, message4 );
     switch (message1)
       {
       case EV_CURSOR_CHANGE:
	 reset_tool_cursor();  // 8-4-93 VG enVisionInit.cxx
	 break;
       case EV_CHANGE:
	 TR_DEBUG0( LOG_TOOL, BIT_1, 0, "EV_CHANGE client message" );
	 if ( parent_comm != NULL )   // check for EV_Comm object present
	   {
	     jamLogDisplay();
	     parent_comm->notify_parent ( EV_CURSOR_CHANGE ); // change parent cursor to original
	   }
	 break;
       case EV_DISPLAY_SITE_CHANGE: // multisite work
	 {
	   if(enVision_site_locked()) break;	// ignore if we're locked
	   ChangeSiteID( EV_CURTP->GetDisplayableSite() );
	   LogFrame->update();
	   LogFrame->draw_list();
	 }
       break;
       case EV_DISCONNECT:
	 if ( message2 == EV_BEGIN_ACTIONS )
	   {
	     if ( LogFrame->get_log() )
	       {
		 char *oname = XmTextGetString ( topText);
		 set_motif_text ( topText, "" );
		 if ( oname ) overlay_object_name = strdup(oname); // save name for reload
		 UpdateStatus ( "Overlaying object, it will be reloaded upon completion."  );
		 set_watch_cursor();
		 LogFrame->set_log( (EVO_Log *)NULL); // wont clear, has semaphore
		 XtFree((char*)oname );
	       }
	   }
	 else if ( message2 == EV_END_ACTIONS )
	   {
 	     if ( overlay_object_name != NULL )
	       {
		 BaseSymbol *temp_log = NULL;
		 SharedMemory::lock shmLock;
		 temp_log = TR_FindSymbol ( overlay_object_name );
		 if ( temp_log )
		   {
		     initLogEnables( (EVO_Log *)temp_log  );
		     LogFrame->set_log ( (EVO_Log *)temp_log  );
		     ChangeSiteID( siteNumber ); // make it fill out
		   }
		 if (overlay_object_name) free (overlay_object_name);
		 overlay_object_name = NULL;
		 reset_tool_cursor();  // 8-4-93 VG enVisionInit.cxx
		 UpdateStatus ( "Done with object overlay operation." );
	       }
 	   }
	 break;
     case EV_DELETE :
         // 85052 07-19-2005 MEM  -- deal with the delete message!
       if ( LogFrame->get_log() )
       {
           set_motif_text ( topText, "" );
           LogFrame->set_log( (EVO_Log *)NULL );
           ChangeSiteID( siteNumber ); // make it fill out
           reset_tool_cursor();  //  enVisionInit.cxx
       }
       break;

       case EV_TP_DELETE:  // SHUTDOWN TOOL
       case EV_QUIT:
	 tool_sig_handler(0);
	 break;
       default :
	 TR_DEBUG2( LOG_TOOL, BIT_1, 0, "LogTool unknown client message %d (%X)",
		    message1,  message1);
	 break;
       }
   }
}


void xdef_changed_cb( Widget, XtPointer, XtPointer)
{

}
int tool_fatal_X11_errors ( Display * )
{
    // Game over
    tool_sig_handler(EV_X_FATAL_ERROR_SIGNAL);

    return 0; // to satisfy the prototype, but should never return!
              // if we do, then X will exit for us.
}

// 86384 06/08/04 MEM
#define MAX_EVOBJECTS 32000
int  tool_non_fatal_X11_errors (Display *dP, XErrorEvent *x_error )
{
   char msg[256];
   memset(msg, 0, sizeof(msg));

   if (dP && x_error)
   {
      XGetErrorText ( dP, x_error->error_code, msg, sizeof(msg)-1 );
      if ( x_error->error_code == BadWindow )
      {
      	if ( x_error->resourceid > 0 )
	      {
        	  // clean up the bad windows as best as we can... otherwise we might
        	  // have system performance issues.
        	 TR_DEBUG0 ( LOG_TOOL,BIT_1,0,"tool_non_fatal_X11_errors() BadWindow detected.");

        	 SharedMemory::lock shmLock;
        	 int matched = False;

        	 matched = EV_CURTP->UnregisterAll ( x_error->resourceid ); // check testprog, both lists

        	 TR_DEBUG2 ( LOG_TOOL,BIT_1,0,
        	   "tool_non_fatal_X11_errors() WindowID 0x%X %s in the TestProg",
                        	x_error->resourceid, (matched == TRUE) ? "was":"wasnt" );

        	 if ( matched == FALSE )                 // it wasn't in the testprog
        	 {                                       // we'll have to search the symboltable
        	    BaseSymbol *objects[MAX_EVOBJECTS];  // and check all the objects.
        	    int ii=0, num=0;
        	    //for ( ii = 0; ii<MAX_EVOBJECTS; ii++ ) objects[num] = NULL; // zip list 7-29-93 VG
        	    memset(objects, 0, MAX_EVOBJECTS*sizeof(BaseSymbol*));

        	    num = EV_GetObjectPtrList( objects, MAX_EVOBJECTS, EV_NOTHING, NULL, TRUE );
        	    TR_DEBUG1 ( LOG_TOOL,BIT_1,0,
                	 "tool_non_fatal_X11_errors() BadWindow scanning symbol table %d objects", num );
        	    for ( ii = 0; ii<num; ii++ )
        	    {
        	       if ( objects[ii] )
        	       {
                	  if ( objects[ii]->AmIRegistered( x_error->resourceid ) )
                	  {
                	     TR_DEBUG2 ( LOG_TOOL,BIT_1,0,
                	       "tool_non_fatal_X11_errors() WindowID 0x%X is in object %s, removing...",
                        	x_error->resourceid, objects[ii]->GetFullName()  );
                	     objects[ii]->UnRegister( x_error->resourceid );
                	     matched = True;
                	  }
        	       }
        	    }
        	 }
               TR_DEBUG1 ( LOG_TOOL,BIT_1,0,"tool_non_fatal_X11_errors() done with scan. matched = %d", matched );
	}

         return ( 0 ); // we were may or may not have been successful in cleaning
                       // up the bad window
      }

      // we either didn't get a BadWindow or we weren't able to clean it up
      // all messages go to the tool's status bar.
      int msg_length = strlen(msg);
      const char *msg_format = " Display %X, Resource %X, Serial number %d, code %d:%d";
      int format_length = strlen(msg_format) + 51; // leave plenty of room for the additional

      if (msg_length < sizeof(msg)-format_length)
      {
          msg_length += sprintf( &msg[msg_length], msg_format,dP,
                                 x_error->resourceid, x_error->serial,
                                 x_error->request_code, x_error->minor_code );

         UpdateStatus(msg);
     }
     else
     {
         UpdateStatus ( "Unknown non-fatal X error occurred.");
      }
   }
   return 0;
}

void enVisionInit( Widget shell )
{
  void evm_initialize_xdefault_list ();
  void evm_add_xdefault_resource ( base_program_resource_object * );
  char buff[100];

  morph_bx_selection_dialog ( findlogSelectionBox, EV_LOG, NULL );
  //  XtCallbackProc ok_callback = NULL );

  // DisplayP = XtDisplay(shell);// 08-26-2004 91722 MEM
  // WindowID = XtWindow (shell);// 08-26-2004 91722 MEM
  InitFMHelpServer(EV_FM_TOOL_RPC_EXPRT);

  // turn on our x error handlers. Note that we feed in our own fatal as we want to
  // try and clean up 79760 03/17/04 MEM
  evSetupX11ErrorHandlers((void*)tool_non_fatal_X11_errors, // 86384 06/08/04 MEM
                          (void*)tool_fatal_X11_errors);   // 86384 06/08/04 MEM

  // set up the icon LogTool icon
  EV_SetToolXpmIcon( shell, "LogTool.xpm");

  EV_SetIconTitle( shell, program_name, tr_sp->tcid, EV_CURTP->GetProgNumber());

  EV_SetToolTitle( XtWindow(shell),
		   XtDisplay(shell),
		   program_name,
		   tr_sp->tshost,
		   tr_sp->tcid,
		   EV_CURTP->GetProgNumber(),
		   EV_CURTP->GetDisplayableSite());

  XtUnmanageChild(mainWindow);
  idashboard = new evm_dashboard ( mainWindow, "ltx.bm" ); // 86643
  XtManageChild(mainWindow);
  XtVaSetValues(mainWindow,
		XmNmessageWindow, idashboard->GetWidget(EMV_D_CONTAINER),
		NULL);

  initalize_gcm ( DisplayP, WindowID, program_name );  // generic gcm initialization

  graph = XtVaCreateManagedWidget("graph",
				  sciplotWidgetClass, mainWindowForm,
      XmNleftAttachment, XmATTACH_FORM,
				  XmNtopOffset, 4,
				  XmNtopAttachment, XmATTACH_WIDGET,
				  XmNtopWidget, bottomText,
				  XmNbottomOffset, 4,
				  XmNbottomAttachment, XmATTACH_FORM,
				  XmNrightOffset, 4,
				  XmNrightAttachment, XmATTACH_FORM,
				  NULL);
  XtUnmanageChild ( graph );
  init_sciplot();

  LogFrame = new log_frame ( gcm, logarea, verticalScrollBar, horizontalScrollBar, NULL );

  XtAddEventHandler ( shell, NoEventMask, TRUE,  // install client message
       (XtEventHandler)client_message_handler,  NULL  );   // event handling function

  sprintf (buff,"%d",CELL_WIDTH);
  CellWidth = new int_resource ( PRO_INT_CLASS, "cellWidth", buff, buff);

  sprintf (buff,"%d",CELL_HEIGHT);
  CellHeight = new int_resource ( PRO_INT_CLASS, "cellHeight", buff, buff);

  sprintf (buff,"%d",HEADERCELL_HEIGHT);
  HeaderCellHeight = new int_resource ( PRO_INT_CLASS, "headerCellHeight", buff, buff);

  sheet_histo = new graph_sheet();

  XtVaSetValues ( graph_histo,
		  spreadsheetNinterface, sheet_histo,
		  spreadsheetNhScrollBar, hhScrollBar,
		  spreadsheetNvScrollBar, hvScrollBar,
		  // spreadsheetNtextEntryWidget, commandText,
		  NULL );


    evm_create_xdefault_dialog ( shell, gcm, program_name , xdef_changed_cb );
	evm_add_xdefault_resource( CellWidth );
	evm_add_xdefault_resource( CellHeight );
	evm_add_xdefault_resource( HeaderCellHeight );
    evm_initialize_xdefault_list ();

	LogFrame->setDefaultHeight(    CellHeight->GetValue());
	LogFrame->setHeight( -1, HeaderCellHeight->GetValue());
	LogFrame->setDefaultWidth (     CellWidth->GetValue());

//	LogFrame->setWidth(-1,          CellWidth->GetValue());
	LogFrame->setWidth(-1, 50 ); // make it small at Jose's request 2-19-95 VG
                                     // and NOT follow the xdefault for cell width ( makes sense ).
	for(int ci=0;ci<LogFrame->getAppCols();ci++)
	   LogFrame->setWidth(ci, CellWidth->GetValue());

       TR_DEBUG3( LOG_TOOL, BIT_4, 0, "xdefault specials: cellWidth %d, cellHeight %d, HeaderHeight %d",
				  CellWidth->GetValue(),
				  CellHeight->GetValue(),
				  HeaderCellHeight->GetValue());

//	 XmToggleButtonSetState(graphButton,TRUE,TRUE);
	XtUnmanageChild( XmSelectionBoxGetChild( configBox, XmDIALOG_TEXT) );
	XtUnmanageChild( XmSelectionBoxGetChild( configBox, XmDIALOG_SELECTION_LABEL));
	XtUnmanageChild( XmSelectionBoxGetChild( configBox, XmDIALOG_HELP_BUTTON));
	XtUnmanageChild( XmSelectionBoxGetChild( histConfigBox, XmDIALOG_TEXT) );
	XtUnmanageChild( XmSelectionBoxGetChild( histConfigBox, XmDIALOG_SELECTION_LABEL));
	XtUnmanageChild( XmSelectionBoxGetChild( histConfigBox, XmDIALOG_HELP_BUTTON));
	XtManageChild( XmSelectionBoxGetChild( histConfigBox, XmDIALOG_APPLY_BUTTON));
   if ( parent_comm != NULL )   // check for EV_Comm object present
   {
       TR_DEBUG0( LOG_TOOL, BIT_0, 0, "EV_Comm object present, do init " );
       SharedMemory::lock shmLock;
       parent_comm->set_child_top_wid (WindowID);     // pop magic 6-19-92 VG
       parent_comm->register_child (WindowID);        // register child for window notifies
       parent_comm->notify_parent ( EV_CURSOR_CHANGE ); // change parent cursor to original
   }
}


