/***************************************************************************
        Copyright (C) Trillium A Division of LTX 1989. All rights reserved.

        Module:  enVisionInit.cxx

        Created: Mon Aug  9 13:22:26 PDT 1993  Bob Quinn

        Purpose: This file contains the routines to initialize the
                 interface for use with enVision.

        Coding and Maintenance Information:
            See tr_error.doc

        History:
            bq 8/9/93 initial version under motif.
 ***************************************************************************/
// @(#) 2/11/94 8.1 enVisionInit.cxx

#include <mtplib/mtp_client.hxx>
#include <Xm/Xm.h>
#include <Xm/Form.h>
#include <Xm/Label.h>
#include <Xm/Text.h>
#include <Xm/Separator.h>
#include <Xm/FileSB.h>
#include <Xm/MessageB.h>
#include <Xm/SelectioB.h>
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
#include <evm_noname.hxx>
#include <DoubleClick.hxx>
#include <evm_dashboard.hxx>   //86643 the dashboard/status bar assembly
#include <evm_messagebox.hxx>  //86643 error handling dialog

#include <TestProg_TRIL.hxx>  //104359 for segment stuff
#include <Device.hxx>  //104359 for segment stuff


#define UNDEFINED_SEGMENT_STR "Undefined" //104359 for segment stuff
#include <tool_swto.hxx>
extern SwHWObject * swtest; // 104427 10-26-2005 MEM

Gcm *gcm = NULL;
evm_noname *object_holder = NULL;
Widget top_shell = NULL;
ev_ExprDisplayMode ExprMode = ev_ShowValue;
ev_SiteNumber siteNumber = 1;
EV_Comm *parent_comm = NULL;
EV_Comm *expr_comm = NULL;
EV_Comm *spec_comm = NULL;
EV_Comm *pt_comm = NULL;  // 5-15-96 VG
hwt2_frame *hw_matrix = NULL; // Happy Birthday Amanda, 12-6-95 VG
hwtp_frame *setup_matrix = NULL; //5-9-96 VG
hwtp_frame *status_matrix = NULL; //5-9-96 VG
string_resource *playString = NULL; // 5-20-96 VG
static char *overlay_object_name = NULL; // for object overlay 9/9/04 VG
evm_dashboard *idashboard = NULL; // 86643
EV_DialogContext *idialogcontext = NULL; // 86643
EV_Comm_Container *commholder =NULL; // 88214 9/21/04 VG

extern Display *DisplayP;
extern Window WindowID;
extern const char *program_name;
extern Time delta_click;
extern int global_tsch_site; // 104359

void holder_loads_object ( BaseSymbol *basesymbol_ptr );
void initalize_gcm ( Display *dpy, Window wid, const char *program_string );
Widget FindTopShell(Widget start);
void setup_ltx_logo_bitmap();
void setup_hand_bitmap();
void enVisionInit(Widget w, Widget shell, XtAppContext context);
void enVision_print_utility ( Widget parent, Window window_to_print, const char* program );
void help_ontool();
void help_index();
void help_version();
void dump_menu_strings(); // in main.cxx 5-7-96 VG
void update_object_section (); // 5-1-96 VG
Widget evm_create_xdefault_dialog ( Widget, Gcm *, const char*, XtCallbackProc );
void evm_add_xdefault_resource ( base_program_resource_object *app_resource );
void evm_initialize_xdefault_list ();
void evm_destroy_xdefault_dialog ();
EVH_Setup* GetHwSetup( HWT_subunit which ); // Happy birthday, Amanda.  12-6-95 VG
void read_playscript_masterfile ( char *filename ); // in callbacks.cxx
void update_memory_section(); // 5-29-96 VG
void update_execute_section(); // 5-29-96 VG
void update_trigger_section(); // 5-29-96 VG
void update_object_section(); // 5-29-96 VG
void bulk_object_ui_load ();  // takes the current object and overlays it
void processArrowKeys(Widget w, XtPointer client, XKeyEvent *event); // in callbacks.cxx
void apply_selected_playscript(Widget w, XtPointer client, XtPointer call); // in callbacks.cxx
void tool_sig_handler(int sig, int code=0, sigcontext *scp=0, char *addr=0); // in main.cxx
void delete_anon_object(); // val_SUSTAINING_79759
void client_message_handler( Widget, XtPointer, XEvent *event );
void fix_trigger_segment_option_menu ( int ); // 104359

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
   // fprintf(stderr, "exit_tool_really hardwaretool %d  %dn",
   //           (int)DisplayP, WindowID);

    static int exit_tool_sema = 0; // 83895 3-10-04 MEM

    TR_DEBUG0( HARDWARE_TOOL,BIT_2,0,"HARDWARE_TOOL: Enter exit_tool_really()");
    if (!exit_tool_sema && DisplayP) {// 08-26-2004 91722 MEM
      exit_tool_sema = 1;
      if (swtest != NULL) // 104427 10-26-2005 MEM
      {
          delete swtest;
          swtest = NULL;
      }

      if (main_window) {// 08-26-2004 91722 MEM
          // stop listening client message event handling function
          // we cannot accept incoming messages when we are shutting down.
          XtRemoveEventHandler ( XtParent(main_window), NoEventMask, TRUE,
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
          SharedMemory::lock shmLock;

          if ( parent_comm )
	    parent_comm->set_child_pid(0); // stopping this instance of the tool

	  commholder = EV_CURTP->GetCommContainer();
	  if (commholder)
	    {
		  if ( parent_comm && expr_comm ) {
			  expr_comm->set_parent_comm(0);
			  expr_comm->set_parent_wid(parent_comm->get_parent_wid());
		  }
		  if ( parent_comm && spec_comm ) {
			  spec_comm->set_parent_comm(0);
			  spec_comm->set_parent_wid(parent_comm->get_parent_wid());
		  }
		  if ( parent_comm && pt_comm ) {
			  pt_comm->set_parent_comm(0);
			  pt_comm->set_parent_wid(parent_comm->get_parent_wid());
		  }

	      commholder->dealloc_comm(parent_comm );
	      expr_comm = NULL;
	      spec_comm = NULL;
	      pt_comm = NULL;
	      parent_comm = NULL;
	    }

          if (object_holder){
            BaseSymbol *current_obj = object_holder->get_object();
              if ( current_obj )
                if ( current_obj->AmIRegistered() )
        	  current_obj->UnRegister (); // unregister object
          }
            expr_comm = NULL;
            spec_comm = NULL;
      }
    TR_DEBUG0( HARDWARE_TOOL,BIT_2,0,"HARDWARE_TOOL: End tool_cleanup()");
    //    if ( ltx_bm_pixmap != None ) XmDestroyPixmap ( XtScreen(main_window), ltx_bm_pixmap );

    //  dump_menu_strings();
    if (status_matrix ) { delete status_matrix; status_matrix = NULL; }
    if ( setup_matrix) { delete setup_matrix; setup_matrix = NULL; }
    if (hw_matrix ) { delete hw_matrix; hw_matrix = NULL; }
    if (gcm ) { delete gcm; gcm = NULL; }
    if (idashboard) delete idashboard; idashboard = NULL; // 86643
    if (idialogcontext ) delete idialogcontext; idialogcontext = NULL; // 86643

    if (tmp_display) XCloseDisplay(tmp_display);  // close the tmp display.
    // 08-26-2004 91722 MEM
    tmp_display = NULL;
    if (DisplayP) XCloseDisplay(DisplayP);
    DisplayP = NULL;
    tr_cleanup();
    }
    exit(0);
}
void exit_tool_really_func()
{
    exit_tool_really(0);
}

void process_input_arg ( int argc, char **argv ) // in enVisionInit.cxx
{
    TR_DEBUG0( HARDWARE_TOOL, BIT_0, 0, "hardwareTool process_input_arg()" );
    if ( argc > 1 )     // Check for command line arguments for object name, etc.
    {
        for ( int arg_count = 1; arg_count<argc; arg_count++ )
        {
            if  (strcmp (argv[arg_count], "-shmptr" ) == 0 )
            {
                arg_count++;
                TR_DEBUG1 ( HARDWARE_TOOL, BIT_0, 0, "hardwareTool  option -shmptr : EV_Comm = %s", argv[arg_count]);
                EV_CommPtr ss ( argv[arg_count] );  // contruct a shmptr from input
                parent_comm = ss.dref();
                TR_DEBUG1 ( HARDWARE_TOOL, BIT_0, 0, "hardwareTool   -shmptr, parent_comm = 0x%X", parent_comm );
            }
        }
    }
}

void module_change_request()  // 12-6-95 VG
{
    Position lastx = 0, lasty = 0;
    Dimension height = 0;

    if ( XmToggleButtonGetState (mainViewButton) ) // is it on ?
    {
        XtVaSetValues ( mainForm, XmNx, lastx, XmNy, lasty, NULL );
        XtVaGetValues ( mainForm, XmNheight, &height, NULL );
        XtManageChild ( mainForm );
        lasty+=height;
        update_memory_section(); // 5-29-96 VG
    }
    else
    {
        XtUnmanageChild (mainForm );
    }

    if ( XmToggleButtonGetState (patternExecViewButton) )
    {
        XtVaSetValues ( executeForm, XmNx, lastx, XmNy, lasty, NULL );
        XtVaGetValues ( executeForm, XmNheight, &height, NULL );
        XtManageChild ( executeForm  );
        lasty+=height;
        update_execute_section(); // 5-29-96 VG
    }
    else
    {
        XtUnmanageChild ( executeForm  );
    }

    if ( XmToggleButtonGetState (scopeTriggerViewButton) )
    {
        XtVaSetValues ( scopeTrigForm, XmNx, lastx, XmNy, lasty, NULL );
        XtVaGetValues ( scopeTrigForm, XmNheight, &height, NULL );
        XtManageChild ( scopeTrigForm );
        lasty+=height;
        update_trigger_section(); // 5-29-96 VG
    }
    else
    {
        XtUnmanageChild ( scopeTrigForm );
    }
}


void client_message_handler( Widget, XtPointer, XEvent *event )
{
    if ( event->type != ClientMessage )
    {
        TR_DEBUG0( HARDWARE_TOOL, BIT_1, 0, "Ouch, that wasnt a client message !!!" );
    }
    else
    {
        int16 message1 = ((window_notify_data_field *)&event->xclient.data)->param1;
        int16 message2 = ((window_notify_data_field *)&event->xclient.data)->param2;
        int16 message3 = ((window_notify_data_field *)&event->xclient.data)->param3;
        int16 message4 = ((window_notify_data_field *)&event->xclient.data)->param4;
        TR_DEBUG9( HARDWARE_TOOL, BIT_1, 0,
                   "hardwareTool client message ( %s %d(0x%X), %d(0x%X), %d(0x%X), %d(0x%X) )",
                   EV_Name_ev_action(message1), message1, message1,
                   message2, message2, message3, message3, message4, message4 );
        // remove the rest of extactly same messages
        int queue_len = QLength( gcm->get_display()); // a.k.a the Shelley Jeng voyour function
        for ( int ii=0; ii < queue_len; ii++)
        {
            XEvent next_match_event;
            XPeekEvent ( gcm->get_display(), &next_match_event );
            int16 next_msg1 = ((window_notify_data_field *)&next_match_event.xclient.data)->param1;
            int16 next_msg2 = ((window_notify_data_field *)&next_match_event.xclient.data)->param2;
            int16 next_msg3 = ((window_notify_data_field *)&next_match_event.xclient.data)->param3;
            int16 next_msg4 = ((window_notify_data_field *)&next_match_event.xclient.data)->param4;
            if ((next_msg1 == message1) && (next_msg2 == message2) &&
                (next_msg3 == message3) && (next_msg4 == message4) )
            {
                // if event is exactly the same as previous one, remove it
                XNextEvent (gcm->get_display(), &next_match_event);
            }
        }
        switch (message1)
        {
            //     case EV_DISPLAY_SITE_CHANGE: // multisite work
            //     {
            //         TR_DEBUG1 ( HARDWARE_TOOL, BIT_18, 0, "specTool client message EV_DISPLAY_SITE_CHANGE (%d)",
            //                     EV_CURTP->GetDisplayableSite() );
            //          ChangeSiteID( EV_CURTP->GetDisplayableSite() );
            //    }
            //    break;
            //    case EV_CURSOR_CHANGE:
            //      reset_tool_cursor();
            //      break;
          case  EV_GLOBAL_REFRESH :
            TR_DEBUG0( HARDWARE_TOOL, BIT_3, 0, "EV_GLOBAL_REFRESH  client message" );
            bulk_object_ui_load ();
            break;
          case EV_CHANGE_USER_MODE  : // 5-29-96 VG
            TR_DEBUG0( HARDWARE_TOOL, BIT_3, 0, "EV_CHANGE_USER_MODE  client message" );
            switch ( message2 )
            {
              case EVH_HWT_CommandLine: break; // do nothing
              case EVH_HWT_Display: update_memory_section();   break;
              case EVH_HWT_Execute: update_execute_section();  break;
              case EVH_HWT_ScopeTrigger:update_trigger_section(); break;
              case EVH_HWT_ObjUpdate: update_object_section ();  break;// 5-1-96 VG
              case EVH_HWT_MAX:
              default:  bulk_object_ui_load ();  break;
            }
            break;

	  case EV_DISCONNECT: // object about 2be overlayed, pull the ejection handle  9/9/04 VG
	    if ( message2 == EV_BEGIN_ACTIONS ) // object overlay actions, 9/9/04 VG
	      {
		if (object_holder->get_object() ) // only if there is an object
		  {
		    char *oname = XmTextGetString (objectNameText ); // get name out of tool, the object
		    object_holder->clear_object_reference(); // 8-5-94 VG
		    if ( oname ) overlay_object_name = strdup(oname); // save name for reload
		    XmTextSetString ( setupCommandText, (char*)"" );
		    XmTextSetString ( objectNameText, (char*)"" );
		    bulk_object_ui_load ();  // takes the current object and overlays it
		    //  set_message_text ( "Overlaying object, it will be reloaded upon completion." );
		    if (oname) XtFree((char*)oname );
		  }
	      }
	    else if ( message2 == EV_END_ACTIONS ) // suppose to reanimate object zapped via overlay
	      {
 		if ( overlay_object_name != NULL )
		  {
		    BaseSymbol *temp_hw = NULL;
		    SharedMemory::lock shmLock;
		    temp_hw = TR_FindSymbol ( overlay_object_name );
		    if ( temp_hw )
		      object_holder->object_change_comm_own ( temp_hw );
		    if (overlay_object_name) free (overlay_object_name);
		    overlay_object_name = NULL;
		    // set_message_text ( "Done with object overlay operation." );
		  }
	      }
	    break;

          case EV_CHANGE:
            TR_DEBUG0( HARDWARE_TOOL, BIT_3, 0, "EV_CHANGE client message" );
            {
	      if ( parent_comm != NULL )   // check for EV_Comm object present
		{
		  SharedMemory::lock shmLock;
		  BaseSymbol *new_obj = (BaseSymbol*)parent_comm->get_object_ptr();   // get data pointer  10-4-93 VG
		  if ( new_obj )
		    {
		      TR_DEBUG1 ( HARDWARE_TOOL, BIT_1, 0,
				  "client_message_handler() parent_comm entry object = 0x%X", new_obj );
			  object_holder->object_change_comm_own ( new_obj );
		    }
		  else  TR_DEBUG0 ( HARDWARE_TOOL, BIT_1, 0,
				    "client_message_handler() no object in parent_comm" );
		}
            }
            break;
	case EV_TP_DELETE:  // obselete
          case EV_QUIT: // SHUTDOWN TOOL from evcomm
            exit_tool_really();
            break;
          default :
            {
                char buffer[234];
                sprintf ( buffer, "%s %d(0x%X), %d(0x%X), %d(0x%X), %d(0x%X)",
                          EV_NS(EV_Name_ev_action(message1)), message1,  message1,  message2,
                          message2,  message3,  message3,  message4,  message4 ) ;
                TR_DEBUG1( HARDWARE_TOOL, BIT_1, 0,
                           "client message %s, unhandled", buffer );
                //                 fprintf ( stderr,"DEFAULT %s\n", buffer );
            }
            break;
        }
    }
}

void xdef_changed_cb( Widget, XtPointer, XtPointer)
{
    TR_DEBUG0( HARDWARE_TOOL,BIT_2,0,"Enter xdef_changed_cb()");
    hw_matrix->update();
    hw_matrix->draw_list();
    status_matrix->update();
    status_matrix->draw_list();
    setup_matrix->update();
    setup_matrix->draw_list();
    TR_DEBUG0( HARDWARE_TOOL,BIT_2,0,"End xdef_changed_cb()");
}

/****************************************************************************
 *    enVisionInit() : initialize interface for use with enVision.
 ***************************************************************************/

void enVisionInit(Widget , Widget shell, XtAppContext context) // context)
{
    TR_DEBUG0( HARDWARE_TOOL,BIT_2,0,"Enter enVisionInit ()");

    MTP_Client::SetContext(context);

    // these values are now set in tr_main... not to mention that they
    // were being reset in initialize_gcm so this was useless. 08-26-2004 91722 MEM
    //Widget top;

   // top = FindTopShell(w);
    //DisplayP = XtDisplay(top);
   // WindowID = XtWindow (top);
    InitFMHelpServer(EV_FM_TOOL_RPC_EXPRT);
    top_shell = shell;

    delta_click = LoadDoubleClickDefault(DisplayP, program_name);

    initalize_gcm ( XtDisplay(top_shell), XtWindow(top_shell), program_name );
    evm_create_xdefault_dialog ( top_shell, gcm, program_name, xdef_changed_cb );
    evm_add_xdefault_resource( playString );
    evm_initialize_xdefault_list ();

    // set up the icon HardwareTool icon
    EV_SetToolXpmIcon( shell, "HardwareTool.xpm");

    EV_SetToolTitle( WindowID, DisplayP,
                    program_name, tr_sp->tshost,
                     tr_sp->tcid, EV_CURTP->GetProgNumber(),
                     EV_CURTP->GetDisplayableSite());
    EV_SetIconTitle(shell, program_name, tr_sp->tcid, EV_CURTP->GetProgNumber());

    XtUnmanageChild(main_window);
    idashboard = new evm_dashboard ( main_window, "ltx.bm" ); // 86643
    XtManageChild(main_window);
    XtVaSetValues(main_window,
 		  XmNmessageWindow, idashboard->GetWidget(EMV_D_CONTAINER),
		  NULL);

    SharedMemory::lock shmLock;

    object_holder = new evm_noname ( shell ); // 4-8-93
    object_holder->set_tool_exit_function( exit_tool_really_func );
    object_holder->set_tool_load_function ( holder_loads_object );
    object_holder->set_tool_delo_function( delete_anon_object); // val_SUSTAINING_79759

    hw_matrix = new hwt2_frame ( gcm,
                                 displayArea,
                                 displayHScrollBar,
                                 displayVScrollBar,
                                 displayText );
    status_matrix = new hwtp_frame ( gcm,
                                     statusArea,
                                     statusVScrollBar,
                                     statusHScrollBar,
                                     NULL );
    status_matrix->set_personality (STATUS_PERSONALITY);
    status_matrix->set_view_toc( segmentList ); //LTXun26056 multisegment display
    status_matrix->set_seg_mode ( HW_SINGLE_SEGMENT );

#if !defined (VX6)

    // if its not a vx4, then we dont need this area, hide it.
    XtUnmanageChild ( segmentWindow ); // dump the display
    XtVaSetValues ( statusWindow, XmNtopAttachment, XmATTACH_FORM, XmNtopOffset, 34, NULL ); // move up the sheet
    if ( XtIsRealized (segmentOptionMenu) )
      XtUnmanageChild ( segmentOptionMenu ); // no display if no segment hardware

#endif

    setup_matrix = new hwtp_frame ( gcm,
                                    setupArea,
                                    setupVScrollBar,
                                    setupHScrollBar,
                                    setupCommandText );
    setup_matrix->set_personality (SETUP_PERSONALITY);
    setup_matrix->init_menus();
    fix_trigger_segment_option_menu (-1);  // 104359

    commholder = EV_CURTP->GetCommContainer(); // 88214 9-21-04 VG
    if (commholder)
      {
	expr_comm = commholder->alloc_comm(parent_comm, WindowID, EVC_expr );
	pt_comm	= commholder->alloc_comm(parent_comm, WindowID, EVC_pattern );
      }
    if ( parent_comm != NULL )
    {
        TR_DEBUG0( HARDWARE_TOOL, BIT_2, 0, "enter tr_main() EV_Comm object present, do init " );
        parent_comm->set_child_top_wid (WindowID);
        parent_comm->register_child (WindowID);
        parent_comm->notify_parent ( EV_CURSOR_CHANGE );
    }
    if ( parent_comm != NULL )
    {
        BaseSymbol *object_ptr = (BaseSymbol *)parent_comm->get_object_ptr();
	if ( object_ptr != NULL )
        {
	  TR_DEBUG1 ( HARDWARE_TOOL, BIT_9, 0, "paren comm object = 0x%X",object_ptr  );
	  object_holder->object_change_comm_own ( object_ptr );
	}
        else
        {
            TR_DEBUG0 ( HARDWARE_TOOL, BIT_9, 0, "paren comm has no shmptr." );
            if (EV_CURTP -> GetExecNestLevel () > 1) // if at a breakpoint and no object
            {                                        // is passed in, create one. 6-5-96 VG
                TR_DEBUG0 ( HARDWARE_TOOL, BIT_9, 0, "create brkpoint anon object" );
                EVO_Hardware *hw2 =  new(BASE_SHMINFO) EVO_Hardware;
                object_holder->object_change_tool_own ( (BaseSymbol *)hw2 );
            }
        }
    }
    else
    {
        if (EV_CURTP -> GetExecNestLevel () > 1) // if at a breakpoint and no object
        {                                        // is passed in, create one. 6-5-96 VG
            TR_DEBUG0 ( HARDWARE_TOOL, BIT_9, 0, "create brkpoint anon object, no paren comm" );
            EVO_Hardware *hw3 =  new(BASE_SHMINFO) EVO_Hardware;
            object_holder->object_change_tool_own ( (BaseSymbol *)hw3 );
        }
    }

    XtAddEventHandler ( shell, NoEventMask, TRUE,  // install client message
                        (XtEventHandler)client_message_handler, NULL );   // event handling function

    XtUnmanageChild(XmSelectionBoxGetChild( triggerBox, XmDIALOG_HELP_BUTTON));
    XtUnmanageChild(XmSelectionBoxGetChild( loadFileSelectionBox, XmDIALOG_HELP_BUTTON));
    XtUnmanageChild(XmSelectionBoxGetChild( historyLengthBox, XmDIALOG_HELP_BUTTON));
    XtUnmanageChild(XmSelectionBoxGetChild( findhardwareSelectionBox, XmDIALOG_HELP_BUTTON));
    XtUnmanageChild(XmSelectionBoxGetChild( saveFileSelectionBox, XmDIALOG_HELP_BUTTON));
    XtUnmanageChild(XmMessageBoxGetChild( versionMessageBox, XmDIALOG_HELP_BUTTON));
    XtUnmanageChild(XmMessageBoxGetChild( deletehardwareMessageBox, XmDIALOG_HELP_BUTTON));

    XtUnmanageChild(XmSelectionBoxGetChild( addEntryFileBox, XmDIALOG_HELP_BUTTON));
    XtUnmanageChild(XmSelectionBoxGetChild( addEntryBox, XmDIALOG_HELP_BUTTON));
    XtUnmanageChild(XmSelectionBoxGetChild( playscriptsBox, XmDIALOG_HELP_BUTTON));
    XtUnmanageChild(XmSelectionBoxGetChild( playscriptsBox, XmDIALOG_OK_BUTTON));
    XtUnmanageChild(XmSelectionBoxGetChild( playscriptsBox, XmDIALOG_SELECTION_LABEL) );
    XtUnmanageChild(XmSelectionBoxGetChild( playscriptsBox, XmDIALOG_TEXT) );

    XtUnmanageChild(XmSelectionBoxGetChild( historyBox, XmDIALOG_HELP_BUTTON) );
    XtUnmanageChild(XmSelectionBoxGetChild( historyBox, XmDIALOG_SELECTION_LABEL) );
    XtUnmanageChild(XmSelectionBoxGetChild( historyBox, XmDIALOG_TEXT) );
    Widget xlist = XmSelectionBoxGetChild( historyBox, XmDIALOG_LIST );
    XtVaSetValues( xlist, XmNselectionPolicy, XmEXTENDED_SELECT, NULL );
    Widget plist = XmSelectionBoxGetChild( playscriptsBox, XmDIALOG_LIST );
    XtAddCallback( plist, XmNdefaultActionCallback,(XtCallbackProc)apply_selected_playscript, NULL);
    //     XtAddEventHandler ( xlist, ButtonPressMask, False,
    //                         (XtEventHandler)history_popup, (XtPointer)NULL );

    idialogcontext = new EV_DialogContext(main_window); // create the dialog object

    update_object_section(); // 5-29-96 VG
    module_change_request();  // 12-6-95 VG

    read_playscript_masterfile ( playString->GetValue() ); // read if there 5-20-96 VG

    // condition the command line to use arrow keys for history ala nedit 5-29-96 VG
    XtAddEventHandler( commandText, KeyPressMask, False,
                       (XtEventHandler)processArrowKeys, NULL);

}


/****************************************************************************
 *    FindTopShell() : Get the top level shell of the interface.
 ***************************************************************************/

Widget
FindTopShell(Widget start)
{
    Widget p = NULL;

    while ( p = XtParent(start) ) {
        start = p;
    }
    return(start);

}

void ChangeSiteID( ev_SiteNumber newID )
{
    EV_SetToolTitle( WindowID, DisplayP,  program_name, tr_sp->tshost,
                     tr_sp->tcid, EV_CURTP->GetProgNumber(), newID );
    siteNumber = newID; // redundent if called from siteChangeCB
}

void siteChangeCB( Widget parent, XtPointer, XtPointer)
{
    siteNumber = (ev_SiteNumber)enVision_get_site(parent);
    ChangeSiteID( siteNumber );
}

void initalize_gcm ( Display *dpy, Window wid, const char *FOR_DEBUG( program_string ) )  // generic gcm initialization
{
    TR_DEBUG1( HARDWARE_TOOL,BIT_2,0,"HARDWARE_TOOL: Enter initalize_gcm(%s)", program_string );
    if ( wid == 0 ) return;
    if ( gcm != NULL ) return;
    WindowID = wid;
    DisplayP = dpy;
    if ( gcm == NULL ) gcm = new Gcm;   // make a Graphics Context Manager
    if ( gcm )
    {
        gcm->set_display(dpy);
        gcm->set_screen ( DefaultScreen( gcm->get_display() ));
        gcm->set_planes( XDisplayPlanes ( gcm->get_display(), gcm->get_screen() ));
        gcm->set_cmap( DefaultColormap( gcm->get_display(), gcm->get_screen() ));
        if ( gcm->get_planes() > 1 ) gcm->color_init(); // color initialization
        else gcm->mono_init();

        gcm->init_font ( GCM_FONT_0, gcm->get_display(), "variable", "xdefFont", program_name );
        gcm->init_font ( GCM_FONT_1, gcm->get_display(), "variable", "cellFont", program_name );

        gcm->init_color( RO_COLOR, gcm->get_display(), gcm->get_cmap(),
                         "#B6AEA6", "readOnlyColor", program_name, GCM_WHITE );
        gcm->init_color( CELL_BORDER, gcm->get_display(), gcm->get_cmap(),
                         "black", "cellBorder", program_name, GCM_BLACK );
        gcm->init_color( CELL_TEXT, gcm->get_display(), gcm->get_cmap(),
                         "black", "cellText", program_name, GCM_BLACK );
	gcm->init_color(  HEADING_COLOR, gcm->get_display(), gcm->get_cmap(),
			  "#DBECFC", "headingBackground", program_name, GCM_BLACK );
	gcm->init_color( CELL_SELECT, gcm->get_display(), gcm->get_cmap(),
			 "#F3E4C5", "cellSelect", program_name, GCM_WHITE );
        //       gcm->init_color( 7, gcm->get_display(), gcm->get_cmap(),
        //                        "#B22222", "trackingIndicator", program_name, GCM_BLACK );
        gcm->init_color( EXPR_COLOR, gcm->get_display(), gcm->get_cmap(),
                         "#0000FF", "expr", program_name, GCM_BLACK );
        //       gcm->init_color( 9, gcm->get_display(), gcm->get_cmap(),
        //                        "#FF1111", "toggleColor", program_name, GCM_BLACK );

        playString = new string_resource(PRO_STRING_CLASS, (NC_CHAR)"playScriptFile", (NC_CHAR)"",  (NC_CHAR)"");

        gcm->init_gc ( -1, wid, GCM_FONT_0, 0 );   // init all GCs

        gcm->scan_Xdefaults ( program_name );
        gcm->change_font_in_gc ( GCM_FONT_0, GCM_0 );
        gcm->change_font_in_gc ( GCM_FONT_0, GCM_1 );
        gcm->change_font_in_gc ( GCM_FONT_0, GCM_2 );
        gcm->change_font_in_gc ( GCM_FONT_0, GCM_4 );
        gcm->change_font_in_gc ( GCM_FONT_1, GCM_3 );
        gcm->change_font_in_gc ( GCM_FONT_1, GCM_5 );
        gcm->change_font_in_gc ( GCM_FONT_1, GCM_6 );
        gcm->change_font_in_gc ( GCM_FONT_1, GCM_7 );
        gcm->init_standard_cursor ( GCM_CURSOR_0, gcm->get_display(), WindowID, XC_watch );
        gcm->init_standard_cursor ( GCM_CURSOR_1, gcm->get_display(), WindowID, XC_dotbox );
        gcm->init_standard_cursor ( GCM_CURSOR_2, gcm->get_display(), WindowID, XC_icon );
        gcm->init_standard_cursor ( GCM_CURSOR_3, gcm->get_display(), WindowID, XC_sb_v_double_arrow );
        gcm->init_standard_cursor ( GCM_CURSOR_4, gcm->get_display(), WindowID, XC_sb_h_double_arrow );
    }

    TR_DEBUG0( HARDWARE_TOOL,BIT_2,0,"HARDWARE_TOOL: End initalize_gcm()");
}

void autogen_hardware() // when you dont have one and you need one... 5-29-96 VG
{
    TR_DEBUG0 ( HARDWARE_TOOL, BIT_9, 0, "autogen_hardware " );
    SharedMemory::lock shmLock;
    if ( object_holder->get_object() == NULL )
    {
        EVO_Hardware  *hwo = new(BASE_SHMINFO) EVO_Hardware();
        object_holder->object_change_tool_own ( (BaseSymbol *)hwo );
    }
}

void establish_context ( char *new_name )
{
    SharedMemory::lock shmLock;
    TR_DEBUG1 ( HARDWARE_TOOL, BIT_9, 0, "establish_margin_context(%s)", new_name );
    EVO_Hardware *hw2 = NULL;

    if ( hw2 = (EVO_Hardware*) TR_FindSymbol ( new_name, EV_HARDWARE ) )
        object_holder->object_change_tool_own ( (BaseSymbol *)hw2 );
    else // name dont exist
    {
        hw2 = new(BASE_SHMINFO) EVO_Hardware ( new_name );
        object_holder->object_change_tool_own ( (BaseSymbol *)hw2 );
    }
}

void got_hw_object( Widget, XtPointer, XmSelectionBoxCallbackStruct *callback_data )
{
    TR_DEBUG0 ( HARDWARE_TOOL, BIT_9, 0, "got_hw_object()" );
    SharedMemory::lock shmLock;     // get semaphore
    char *string = NULL;
    XmStringGetLtoR ( callback_data->value, XmSTRING_DEFAULT_CHARSET, &string );
    establish_context ( string );
    set_motif_text ( objectNameText, string );
    XtFree ( string );
}

void update_memory_section()
{
    TR_DEBUG1 ( HARDWARE_TOOL, BIT_9, 0, "update_memory_section() object_holder = 0x%X ", object_holder );
    EVO_Hardware *hw2 = NULL;
    if ( object_holder )
    {
        SharedMemory::lock shmLock;
        hw2 = ( EVO_Hardware* )object_holder->get_object();
        if ( hw2 )
        {
            EVH_Display *module = (EVH_Display*) hw2->GetSetup( EVH_HWT_Display ); // Happy birthday, Amanda.  12-6-95 VG
            if ( module )
            {
                const Expr *expr = module->GetDefPinExpr ();
                if ( expr )
                    XmTextSetString ( pingroupText, (char*) expr->DisplayCell (ev_ShowExpr) ); // 12-6-95 VG
                else  XmTextSetString ( pingroupText, (char*)"" );
            }
            else XmTextSetString ( pingroupText, (char*)"" );
        }
        else XmTextSetString ( pingroupText, (char*)"" );
    }
    else XmTextSetString ( pingroupText, (char*)"" );

    hw_matrix->set_hardware_ptr ( hw2 );
    hw_matrix->update();
    hw_matrix->draw_list();
}

void update_execute_section()
{
    EVO_Hardware *hw2 = NULL;
    TR_DEBUG1 ( HARDWARE_TOOL, BIT_9, 0,  "update_execute_section() object_holder = 0x%X ", object_holder );
    if ( object_holder)
    {
        SharedMemory::lock shmLock;
        hw2 = ( EVO_Hardware* )object_holder->get_object();
        if ( hw2 != NULL ) // fill out other things
        {
            EVH_Execute *exec = ( EVH_Execute *) hw2->GetSetup( EVH_HWT_Execute );
            if ( exec )
            {
                const char *failstat = exec->GetStatusStr(EVH_FailStatus);
                if ( failstat == 0 )failstat = " ";
                change_motif_label( statusStateLabel, failstat );
                switch ( exec->GetExecStatus() )
                {
                  case EVH_Pass: change_motif_label( execStatusLabel, "Pass" ); break;
                  case EVH_Fail: change_motif_label( execStatusLabel, "Fail" ); break;
                  case EVH_Continuous: change_motif_label( execStatusLabel, "Continuous" ); break;
                  case EVH_Looping: change_motif_label( execStatusLabel, "Looping" ); break;
                  case EVH_Running: change_motif_label( execStatusLabel, "Running" ); break;
                  default : change_motif_label( execStatusLabel, "" ); break;
                }
            }
            else
            {
                change_motif_label( execStatusLabel, "" );
                change_motif_label( statusStateLabel, "" );
            }
        }
        else
        {
            change_motif_label( execStatusLabel, "" );
            change_motif_label( statusStateLabel, "" );
        }
    }
    else
    {
        change_motif_label( execStatusLabel, "" );
        change_motif_label( statusStateLabel, "" );
    }

    setup_matrix->set_hardware_ptr ( hw2 );
    setup_matrix->update();
    setup_matrix->draw_list();
    status_matrix->set_hardware_ptr ( hw2 );
    status_matrix->guess_ui_change(); //LTXun26056 check for multi/single seg ui changing
    status_matrix->setAppSelect( -2, -2 );
    status_matrix->update();
    status_matrix->draw_list();
}

void map_tester_channels ( Widget wid ) //104359 fix list based on selected segment
{
  if (wid == NULL) return;

  int mpin = 0, nn = 0;
  char_list_xt *Items = NULL;
  Widget dlist = XmSelectionBoxGetChild ( wid, XmDIALOG_LIST );  // get internal widgets
  XmListDeselectAllItems ( dlist );  // clear out old information
  XmListDeleteAllItems ( dlist );
  Items = new char_list_xt ( 1, OBJECT_NAME_LENGTH );

  // get value from seg omb
  int selectedw = -1;

  if ( XtIsRealized (segmentOptionMenu) )
    selectedw = EVM_get_option (segmentOptionMenu); // get ui count for segment

  SharedMemory::lock shmLock;

  if ( selectedw == -1 )  // not found, assume single segment, show all site 1 channels.
    {
      Loadboard *lbhead = (Loadboard *)EV_CURTP->GetActiveLoadboard(); // get active ab
      if (lbhead)
	{
	  int pcount = 0;
	  PackagePin *pp = NULL;
	  mpin = lbhead->NumOfPins(); // get num pins
	  for ( nn=0; nn<mpin; nn++) // need list of testerchannel numbers, not names
	    {
	      pp = lbhead->GetPin(nn); // get pins
	      if ( pp )
		{
		  Items->set_entry ( pcount, pp->GetTCStr( global_tsch_site ) );  // extract tstch'z
		  pcount++;
		}
	    }
	}
      Items->sort_list();
      XmStringTable table = Items->create_string_table();
      XmListAddItems ( dlist, table, Items->list_length(), 1 );
      delete Items;   // destroy transport data structures
      Items = NULL;
      return;
    }

  // get selected widgets name
  Widget submenu = NULL, *all_chd = NULL;
  int num_chd = 0;

  if ( XtIsRealized (segmentOptionMenu) )
    XtVaGetValues( segmentOptionMenu, XmNsubMenuId, &submenu, NULL);
  if (submenu)
    XtVaGetValues( submenu, XmNchildren, &all_chd, XmNnumChildren, &num_chd, NULL);

  if (submenu== NULL) return;

  // convert to segid
  XmString labelString = NULL;
  XtVaGetValues( all_chd[selectedw], XmNlabelString, &labelString, NULL);
  char *name = NULL;
  XmStringGetLtoR(labelString, XmFONTLIST_DEFAULT_TAG, &name);

  int segid = -1;

  if ( name && name[0] == '\0' )
    {
      XmStringFree( labelString );
      XtFree(name);
    }
  else
    {
	segid = EV_CURTP->Stage2()->GetDomainId(name, 0);  // lookup segid from name of segment
      XmStringFree( labelString );
      XtFree(name);
    }

  if ( segid != -1 ) // have a valid segment id
    {
       mpin = EV_CURTP->Stage2()->GetSegmentPins(segid).NumPins();
      for ( nn=0; nn<mpin; nn++) // need list of testerchannel numbers, not names
	{
	  Items->set_entry ( nn,
              EV_Pgid (EV_CURTP->Stage2()->GetSegmentPins(segid).GetPin(nn)).GetTCStr(global_tsch_site) );
	}
    }
  else // cant figure out segid, do all pin numbers -- and for single seg proggies
    {
      Loadboard *lbhead = (Loadboard *)EV_CURTP->GetActiveLoadboard(); // get active ab
      if (lbhead)
	{
	  int pincount = 0;
	  PackagePin *pp = NULL;
	  mpin = lbhead->NumOfPins(); // get num pins
	  for ( nn=0; nn<mpin; nn++) // need list of testerchannel numbers, not names
	    {
	      pp = lbhead->GetPin(nn); // get pins
	      if ( pp )
		{
		  Items->set_entry ( pincount, pp->GetTCStr(global_tsch_site) );  // extract tstch'z
		  pincount++;
		}
	    }
	  Items->sort_list();
	}
    }

  XmStringTable table = Items->create_string_table();
  XmListAddItems ( dlist, table, Items->list_length(), 1 );
  delete Items;   // destroy transport data structures
  Items = NULL;
}

//104359 change the segment setting
void segment_change( Widget wid, XtPointer, XtPointer )
{
  EVH_ScopeTrigger *trig = ( EVH_ScopeTrigger *)GetHwSetup( EVH_HWT_ScopeTrigger );
  if ( trig )
    {
      SharedMemory::lock shmLock;
      int current_trigger_row = trig->GetActiveTrigger();
      if ( current_trigger_row != -1 )
        {
	  EVH_TriggerRow *xrow = trig->ObtainRow (current_trigger_row);

	  // find name in calling widget...
	  XmString labelString = NULL;
	  XtVaGetValues( wid, XmNlabelString, &labelString, NULL);
	  char *name = NULL;
	  XmStringGetLtoR(labelString, XmFONTLIST_DEFAULT_TAG, &name);
	  if (name && xrow)
	    {
	      int sid = 0, vsid = 0;
	      char nsid[8196];
	      int usid=0, nseg = xrow->GetNumberOfSegments();

	      if ( strcmp ( name, UNDEFINED_SEGMENT_STR ) == 0 ) // user picked undefined seg
		{
		  xrow->SetVSegmentId( -1 );
		  XmStringFree( labelString );
		  XtFree( name );
		  return;
		}

	      if ( nseg <= 1 || name[0] == '\0' ) // not segmented program
		{
		  XmStringFree( labelString );
		  XtFree( name );
		  return;
		}
	      for  ( usid=0; usid<nseg; usid++ )
		{
		  xrow->GetSegmentData (usid, sid, vsid, nsid);
		  if ( strcmp ( EV_NS(name), EV_NS(nsid) ) == 0 )
			{
			  xrow->SetVSegmentId( vsid );
			}
		}
	      XmStringFree( labelString );
	      XtFree( name );
	    }
        }
    }
  map_tester_channels (testerChannelBox); // fix displayed pins too
}


// we build the number of segments + the undefined seg button
void fix_trigger_segment_option_menu (int row ) // 104359
{
  Widget submenu = NULL;
  Widget *all_chd = NULL;
  int nn = 0, num_chd = 0;
  char_list *sItems = NULL;

  if ( XtIsRealized (segmentOptionMenu) ) // get the submenu widget
    XtVaGetValues( segmentOptionMenu, XmNsubMenuId, &submenu, NULL);

  if (submenu)
    XtVaGetValues( submenu, XmNchildren, &all_chd, XmNnumChildren, &num_chd, NULL);
  else
    return;

  if ( row < 0 ) // if no row, we are either not at a breakpoint or single segment
    {
      if ( num_chd > 0 ) // remove segment names from pushbuttons
	{                // so we wont decode a segment from them
	  int nch = 0;
	  for ( nch = 0; nch < num_chd; nch ++)
	    {
	      change_motif_label ( all_chd[nch],"");
	    }
	}
      return;
    }

  SharedMemory::lock shmLock;
  EVH_TriggerRow *xrow  = NULL;
  EVH_ScopeTrigger *trig = ( EVH_ScopeTrigger *)GetHwSetup( EVH_HWT_ScopeTrigger );
  if ( trig )
     xrow = trig->ObtainRow (row);

  if ( trig == NULL ) return;  // fallback error conditions
  if ( xrow == NULL ) return;

  int sid=0, vsid=0, usid=0, numseg = xrow->GetNumberOfSegments();
  char nsid[8196];

  if ( numseg <= 1 ) // not a segmented program, or not at a breakpoint
   {
     for ( nn = 0; nn < num_chd; nn++) // clear submenu contents
       {
	 if ( all_chd[nn] )
	   change_motif_label ( all_chd[nn], "" );
       }
     return; // not a segmented program
   }

  if ( numseg > 1 ) // we have valid data, capture it.
    {
      sItems = new char_list( numseg, 80);
      for ( usid=0; usid<numseg; usid++ )
	{
	  xrow->GetSegmentData (usid, sid, vsid, nsid);
	  if (sItems)
	    sItems->set_entry ( usid, nsid );
	}
      sItems->set_entry ( usid, UNDEFINED_SEGMENT_STR ); // add undefined segment tag at end of the list
      numseg++; // and increase the numseg count so the next part manages the menu construction right.
    }

  // eval the widget for right num of buttons, names
  if ( num_chd != numseg )
    {
      if ( num_chd > numseg ) // remove some pushbuttons
	{
	  for ( nn = numseg; nn < num_chd; nn++)
	    {
	      XtDestroyWidget ( all_chd[nn] );
	      all_chd[nn] = NULL;
	    }
	}
      if ( num_chd < numseg ) // add some pushbuttons
	{
	  for ( nn = 0; nn <num_chd; nn++)
	    {
	      if ( sItems )
		change_motif_label ( all_chd[nn], sItems->get_entry(nn) );
	      XtRemoveCallback( all_chd[nn], XmNactivateCallback, segment_change, NULL );
	      XtAddCallback( all_chd[nn], XmNactivateCallback, segment_change, (XtPointer)0);
	    }
	  for ( nn = num_chd; nn < numseg; nn++)
	    {
	      Widget foo = NULL;
	      if ( sItems )
		{
		  foo = XtVaCreateManagedWidget ( sItems->get_entry(nn), xmPushButtonWidgetClass, submenu, NULL );
		  XtAddCallback( foo, XmNactivateCallback, segment_change, (XtPointer)0);
		}
	    }
	}
    }
  else // just fix'm
    {
      for ( nn = 0; nn <num_chd; nn++)
	{
	  if ( sItems )
	    change_motif_label ( all_chd[nn], sItems->get_entry(nn) );
	}
    }

  if (sItems) delete sItems;
  sItems = NULL;
}

void update_trigger_section ()
{
    TR_DEBUG1 ( HARDWARE_TOOL, BIT_9, 0,  "update_trigger_section() object_holder = 0x%X ", object_holder );
    if ( object_holder )
    {
        SharedMemory::lock shmLock;
        EVO_Hardware *hw2 = ( EVO_Hardware* )object_holder->get_object();
        if ( hw2 != NULL ) // fill out other things
        {
            EVH_ScopeTrigger *trig = ( EVH_ScopeTrigger *) hw2->GetSetup ( EVH_HWT_ScopeTrigger );
            if ( trig )
            {
                SharedMemory::lock shmLock;
                const Expr *rocko = NULL;
                int row_number = trig->GetActiveTrigger();
		fix_trigger_segment_option_menu ( row_number ); // 104359
		if ( row_number >= 0 )
		  {
		    const EVH_TriggerRow *row = trig->GetRow ( row_number );
		    if ( row )
		      {
			set_motif_text ( triggerNameText, row->GetName() );
			rocko = row->GetInfoExpr ( EVH_TriggerTCNum );
			if ( rocko ) set_motif_text (triggerTesterText, rocko->GetString() );
			else  set_motif_text (triggerTesterText, "" );
			rocko = row->GetInfoExpr ( EVH_TriggerAddr );
			if ( rocko ) set_motif_text (triggerAddressText, rocko->GetString()  );
			else set_motif_text (triggerAddressText, "" );
			rocko = row->GetInfoExpr ( EVH_TriggerCount );
			if ( rocko ) set_motif_text (triggerCountText, rocko->GetString() );
			else set_motif_text (triggerCountText, "" );
			rocko = row->GetInfoExpr ( EVH_TimePhase );
			if ( rocko ) set_motif_text (timePhaseText, rocko->GetString() );
			else set_motif_text (timePhaseText, "" );
			if ( row->GetAlgorithm() == EVH_HWT_Trigger ) EVM_set_radio ( triggerRadioBox, 0 );
			else if ( row->GetAlgorithm() == EVH_HWT_Toggle ) EVM_set_radio ( triggerRadioBox, 1 );
			else if ( row->GetAlgorithm() == EVH_HWT_Clear ) EVM_set_radio ( triggerRadioBox, 2 );

			EVH_TriggerRow *xrow = trig->GetRow ( row_number ); // bad jim, no const access!
			if (xrow)
			  {
			    int segid = xrow->GetVSegmentId(); //104359 fix segment OMB if necessary.

			    if ( segid > -1 )  // set the current segment
			      {
				if ( XtIsRealized (segmentOptionMenu) )
				  {
				    int sid = 0, vsid = 0, usid=0, nseg = xrow->GetNumberOfSegments();
				    char nsid[8192];

				    if ( nseg <= 1 ) // not segmented program
				      return;

				    for ( usid=0; usid<nseg; usid++ )
				      {
					xrow->GetSegmentData (usid, sid, vsid, nsid);
					if (segid == vsid)
					  {
					    EVM_set_option (segmentOptionMenu, usid );
					  }
				      }
				  }
			      }
			    else // set it to undefined (last) selection
			      {
				if ( XtIsRealized (segmentOptionMenu) )
				  {
				    Widget submenu = NULL;
				    int num_chd = 0;
				    XtVaGetValues( segmentOptionMenu, XmNsubMenuId, &submenu, NULL);
				    if (submenu)
				      XtVaGetValues( submenu, XmNnumChildren, &num_chd, NULL);
				    EVM_set_option (segmentOptionMenu, num_chd-1 );
				  }
			      }
			  }
			return;
		      }
		  }
            }
        }
    }
    set_motif_text (triggerNameText, "");
    set_motif_text (triggerTesterText, "" );
    set_motif_text (triggerAddressText, "" );
    set_motif_text (triggerCountText, "" );
    set_motif_text (timePhaseText, "" );
    EVM_set_radio ( triggerRadioBox, 0 );
}

void update_object_section () // 5-1-96 VG
{
    EVO_Hardware *hw2 = NULL;
    TR_DEBUG1 ( HARDWARE_TOOL, BIT_9, 0,  "update_object_section() object_holder = 0x%X ", object_holder );
    if (object_holder)
    {
        SharedMemory::lock shmLock;
        hw2 = ( EVO_Hardware* )object_holder->get_object();
        TR_DEBUG1 ( HARDWARE_TOOL, BIT_9, 0,  "update_object_section() EVO_Hardware = 0x%X ", hw2  );
        if ( hw2 )
        {
            EVH_ObjectUpdate *updater = ( EVH_ObjectUpdate *)  hw2->GetSetup ( EVH_HWT_ObjUpdate );
            TR_DEBUG1 ( HARDWARE_TOOL, BIT_9, 0,  "update_object_section() EVH_ObjectUpdate = 0x%X ", updater  );
            if ( updater )
            {
                SharedMemory::lock shmLock;
                if ( updater->NeedsUpdate ( EVH_UDThread ) ) change_motif_label ( threadUpdateLabel, "*" );
                else change_motif_label ( threadUpdateLabel, " " );
                if ( updater->NeedsUpdate ( EVH_UDPatSeq ) ) change_motif_label ( pseqUpdateLabel, "*" );
                else change_motif_label ( pseqUpdateLabel, " " );
                if ( updater-> NeedsUpdate( EVH_UDLevels ) )  change_motif_label ( levelsUpdateLabel, "*" );
                else change_motif_label ( levelsUpdateLabel, " " );
                if ( updater-> NeedsUpdate( EVH_UDAll ) ) change_motif_label ( allUpdateLabel, "*" );
                else change_motif_label ( allUpdateLabel, " " );
            }
        }
    }
    else  // 6-4-96 VG
    {
        change_motif_label ( threadUpdateLabel, " " );
        change_motif_label ( pseqUpdateLabel, " " );
        change_motif_label ( levelsUpdateLabel, " " );
        change_motif_label ( allUpdateLabel, " " );
    }
}

void bulk_object_ui_load ()  // takes the current object and overlays it
{                            // on to the ui 5-10-96 VG
    TR_DEBUG0 ( HARDWARE_TOOL, BIT_9, 0,  "bulk_object_ui_load()" );
    update_memory_section();
    update_execute_section();
    update_trigger_section();
    update_object_section (); // 5-1-96 VG
}

void holder_loads_object ( BaseSymbol *basesymbol_ptr )
{
    SharedMemory::lock shmLock;
    char *names = NULL;
    BaseSymbol *name_obj = NULL, *current_obj = object_holder->get_old_object();
    TR_DEBUG2 ( HARDWARE_TOOL, BIT_9, 0, "holder_loads_margin ( 0x%X ) oldie = 0x%X",
                basesymbol_ptr, current_obj );
    if ( current_obj == basesymbol_ptr ) // same object, just freshen up a bit
    {
        bulk_object_ui_load ();
        return;
    }
    if ( current_obj )
    {
        TR_DEBUG2 ( HARDWARE_TOOL, BIT_9, 0, "holder_loads_margin ( 0x%X ) old obj = 0x%X",
                    basesymbol_ptr, current_obj );
        if ( current_obj->AmIRegistered() )
            current_obj->UnRegister (); // unregister object
    }
    set_motif_text( objectNameText, NULL );
    if ( basesymbol_ptr == NULL )  // no context, clear everything
    {
        TR_DEBUG2 ( HARDWARE_TOOL, BIT_9, 0,
                    "holder_loads_margin  ( 0x%X ) current_obj = 0x%X, clearing context",
                    basesymbol_ptr, current_obj );
        current_obj = NULL;
        bulk_object_ui_load ();
    }
    else // new context
    {
        EVO_Hardware *hw2 = ( EVO_Hardware* )basesymbol_ptr;
        TR_DEBUG2 ( HARDWARE_TOOL, BIT_9, 0,
                    "holder_loads_margin  ( 0x%X ) current_obj = 0x%X, loading context",
                    basesymbol_ptr, hw2 );
        hw2->Register();  // register object
        set_motif_text ( objectNameText,  hw2->GetName() );
        bulk_object_ui_load ();
    }
    TR_DEBUG0 ( HARDWARE_TOOL, BIT_9, 0, "exit holder_loads_margin ()" );
}

