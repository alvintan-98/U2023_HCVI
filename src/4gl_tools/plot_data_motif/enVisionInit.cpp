////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 1995 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
// This file initializes enVision specific UI objects after BX gets done.
//
// REVISION HISTORY
//
// YY-MM-DD  NAME      DESCRIPTION
// --------  --------  -----------
// 99-09-15  JHJ       LTXun04604: Fixed EV_Comm tool names.
// 01-01-23  DJF       LTXun07959: Added LoadDoubleClickDefault().
//

#include <mtplib/mtp_client.hxx>
#include <tool_globals.hxx>
#include "include/common_code.hxx"
#include "include/EVO_ParameterVariance.hxx"
#include <DoubleClick.hxx>
#include <evm_dashboard.hxx>   //86643 the dashboard/status bar assembly
#include <evm_messagebox.hxx>  //86643 error handling dialog


#include <spec_finder.hxx>

spec_finder *finder = NULL;
extern const char *program_name;
extern Time delta_click;

static Expr *pin_expr = NULL;
static Widget pin_finder = NULL, param_finder = NULL, param_finder1 = NULL, param_finder2 = NULL;
Widget spec_finder1       = NULL, category_finder = NULL, mask_finder = NULL; // 8-29-95 VG
static Widget context_finder = NULL;
Widget filter_finder = NULL;
static Widget track_finder = NULL;
evm_dashboard *idashboard = NULL; // 86643
EV_DialogContext *idialogcontext = NULL; // 86643

Gcm *gcm = NULL;
evm_noname_privacy *object_holder = NULL; 
EV_Comm *parent_comm = NULL;
EV_Comm *plot_view_comm = NULL;
EV_Comm *expr_comm = NULL;
EV_Comm *device_comm = NULL;
EV_Comm *spec_comm = NULL;
EV_Comm *axis_comm = NULL;
EV_Comm *econ_comm = NULL;
ev_ExprDisplayMode ExprMode = ev_ShowValue; 
ev_SiteNumber siteNumber = 1;
Pixmap ltx_bm_pixmap = None;
plot_frame *plot_matrix = NULL; // this is the main guy for the display 
static char *overlay_object_name = NULL; // for object overlay 9/9/04 VG
EV_Comm_Container *commholder = NULL; // 88214 9/21/04 VG

void findpingroup_callback1(Widget, XtPointer, XtPointer);
Widget evm_create_xdefault_dialog ( Widget, Gcm *, const char*, XtCallbackProc );
void evm_add_xdefault_resource ( base_program_resource_object *app_resource );
void evm_initialize_xdefault_list ();
void evm_destroy_xdefault_dialog ();
void xdef_changed_cb( Widget, XtPointer, XtPointer);
void initalize_gcm ( Display *, Window, const char * );
void exit_tool_really(int sig = 0);
void init_matrix(Widget); // callbacks.cxx: setup the matrix
void establish_context ( const char *new_name );
void holder_loads_plot ( BaseSymbol *basesymbol_ptr );  // in axis_support.cxx,  5-9-95 VG
void got_plot_object( Widget, XtPointer, XmSelectionBoxCallbackStruct *callback_data );
void ChangeSiteID( ev_SiteNumber );
void tool_sig_handler(int sig, int code=0, sigcontext *scp=0, char *addr=0);
void setup_graph_button_bitmap();
void invoke_plot_view();
extern void commandTextField_callback1(Widget w, XtPointer client, XtPointer call);
int show_tracking = HIDE_TRACKING;
extern void take_down_pcd ();
extern int execute_plot_interlock;
extern void got_axis ( Widget, XtPointer, XmSelectionBoxCallbackStruct * );
void got_tracking ( Widget, XtPointer, XmSelectionBoxCallbackStruct * );
extern Boolean enVision_site_locked();
void delete_anon_object ();
void client_message_handler( Widget, XtPointer, XEvent *event );


void show_dialog ( Widget dialog ) // incorporates bquinn fix for disappeared boxes due to motif bug.
{
    XtUnmanageChild ( dialog ); // bquinn fix
    XtManageChild ( dialog );
}

void set_watch_cursor()
{
    gcm->change_window_cursor( XtWindow(main_window), GCM_CURSOR_0 );  // 8-6-93 VG
    XFlush( gcm->get_display() );
}

void reset_tool_cursor ()
{
    XUndefineCursor( XtDisplay(main_window), XtWindow (main_window) );
    XFlush( XtDisplay(main_window) );
}


boolean IsAtBreakPoint()  // 12-06-02 MEM LTXun22094
{
    // work around the semaphore.... 02-27-03 MEM LTXun25892 
    // if the tool's interlock is set, then don't bother checking in with
    // the test program cause we're executing something
    if (execute_plot_interlock == False) {
        SharedMemory::lock shmLock;
        bool breakpoint = EV_CURTP->AtBreakPoint();
        EVO_FlowNode* fn = EV_CURTP->GetActiveEVOFlowNode();
        return (breakpoint && (fn != NULL));
    }
    return False;
}

void set_execution_sensitivity() // 12-06-02 MEM LTXun22094
{
    // b/c this tool can only execute when on a break point,
    // enable/disable the appropriate execution buttons based
    // upon whether we're at a breakpoint or not
    XtSetSensitive(executeButton, IsAtBreakPoint());
}

void UpdateStatus ( const char* string ) //86643 5/12/2004 VG 
{
  if (idashboard)
    idashboard->SetMessage ( string );   
}

void AlertStatus ( const char* string ) //86643 5/12/2004 VG
{
  if (idashboard)
    idashboard->SetAlertMessage ( string );   
}

void set_message_text ( const char* string ) // 8-4-93 VG
{
  UpdateStatus (string);
}

void set_motif_text ( Widget w, const char* string ) // 8-4-93 VG
{
   TR_DEBUG0( PLOT_DATA_TOOL,BIT_2,0,"plot_data_tool: Enter set_motif_text()");

   if (w == commandTextField) {
      XtRemoveCallback(commandTextField, XmNvalueChangedCallback, commandTextField_callback1, (XtPointer)0);
   }
   if ( string == NULL ) {
      XmTextFieldSetString( w, (char *)"" );
   }
   else {
      XmTextFieldSetString( w, (char *)string );
   }
   if (w == commandTextField) {
      XmTextFieldSetInsertionPosition(w, XmTextFieldGetLastPosition(w));
      XtAddCallback(commandTextField, XmNvalueChangedCallback, commandTextField_callback1, (XtPointer)0);
   }

}

void process_input_arg ( int argc, char **argv ) // in enVisionInit.cxx
{
   TR_DEBUG0( PLOT_DATA_TOOL, BIT_0, 0, "axisTool process_input_arg()" );
   if ( argc > 1 )     // Check for command line arguments for object name, etc.
   {
      for ( int arg_count = 1; arg_count<argc; arg_count++ )
      {
         if  (strcmp (argv[arg_count], "-shmptr" ) == 0 )
         {
            arg_count++;
            TR_DEBUG1 ( PLOT_DATA_TOOL, BIT_0, 0, "PlotDataTool option -shmptr : EV_Comm = %s", argv[arg_count]);
            EV_CommPtr ss ( argv[arg_count] );  // contruct a shmptr from input
            parent_comm = ss.dref();
            TR_DEBUG1 ( PLOT_DATA_TOOL, BIT_0, 0, "plotDataTool  -shmptr, parent_comm = 0x%X", parent_comm );
         }
      }
   }
}

void init_matrix(Widget drawingArea)
{
    Dimension width, height;
    memset( &width, 0, sizeof( width ));
    memset( &height, 0, sizeof( height ));
    TR_DEBUG0 ( PLOT_DATA_TOOL, BIT_4, 0, "init_matrix ENTER");
    
    XtVaGetValues ( drawingArea, XmNheight, &height, XmNwidth, &width, NULL );
    plot_matrix = new plot_frame(gcm, drawingArea, plotVScrollBar, plotHScrollBar, commandTextField );
    plot_matrix->setWindowExtents( width, height );
    plot_matrix->setLocalRows(10);
    plot_matrix->setAppRows(10);
    plot_matrix->setLocalCols(10);
    plot_matrix->setAppCols(10);
    plot_matrix->setExprDisplay ( ( int)ExprMode );
    Expr::SetDisplayMode(ExprMode);
    plot_matrix->draw_list();   
    TR_DEBUG0 ( PLOT_DATA_TOOL, BIT_4, 0, "init_matrix EXIT");
}

void client_message_handler( Widget, XtPointer, XEvent *event )
{

    UNO_Shmoo *plot_holder = plot_matrix->get_plot_ptr();
    if ( event->type != ClientMessage )
    {
        TR_DEBUG0( PLOT_DATA_TOOL, BIT_1, 0, "Ouch, that wasnt a client message !!!" );
    }
    else
    {
        int16 message1 = ((window_notify_data_field *)&event->xclient.data)->param1;
        int16 message2 = ((window_notify_data_field *)&event->xclient.data)->param2;
        int16 message3 = ((window_notify_data_field *)&event->xclient.data)->param3;
        int16 message4 = ((window_notify_data_field *)&event->xclient.data)->param4;
        TR_DEBUG9( PLOT_DATA_TOOL, BIT_1, 0,
                   "axisTool client message ( %s %d(0x%X), %d(0x%X), %d(0x%X), %d(0x%X) )",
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
          case EV_DISPLAY_SITE_CHANGE: // multisite work
          {
              TR_DEBUG1 ( PLOT_DATA_TOOL, BIT_18, 0, "specTool client message EV_DISPLAY_SITE_CHANGE (%d)",
                          EV_CURTP->GetDisplayableSite() );
	      if(enVision_site_locked()) break;	// ignore if we're locked
              ChangeSiteID( EV_CURTP->GetDisplayableSite() );
              plot_matrix->update();
              plot_matrix->draw_list();
          }
          break;
          case EV_CURSOR_CHANGE:
            reset_tool_cursor(); 
            break;
          case  EV_GLOBAL_REFRESH :
            reset_tool_cursor();
            if ( plot_holder )
	      {
                SharedMemory::lock shmLock;                  // ignore single point executions, they
                TR_DEBUG2 ( PLOT_DATA_TOOL, BIT_29, 0, "pdt_axis_list_up_events () EV_GLOBAL_REFRESH, singexec = %d, interlock = %d",
                    plot_holder->SinglePointExec(), execute_plot_interlock );
                if ( ! plot_holder->SinglePointExec () && execute_plot_interlock == True &&
		     ! plot_holder->Halted()) // Thanks, Hal, 5-12-94 VG
                {
                   take_down_pcd();  // in callbacks.cxx 7-13-94 VG
                   plot_view_comm->examine_object (plot_holder); // are handled locally in the PVT 6-22-94 VG
                   execute_plot_interlock = False;
                } 

		// Tony Yee for spr LTXtr06506 6/28/96
		if (plot_holder->Halted()) {
                    execute_plot_interlock = False;
		}
            }
            object_holder->object_change_comm_own(object_holder->force_get_object());
            set_execution_sensitivity(); // 12-06-02 MEM LTXun22094
            break;

          case EV_TEST_PROG:
          {
            switch(message2)
            {
              case EV_TP_NT_SHOW_STATE:
                set_execution_sensitivity(); // 12-06-02 MEM LTXun22094
              break;
              case EV_TP_NT_STARTLIBCOMPILE: // compile has completed 
              {
                EV_TESTPROGSTATE state = EV_CURTP->GetState();
                if( state == EV_TP_LIBCOMPILING) // 129380 MEM added EV_TP_LIBCOMPILING
                {
                  if (executeButton) XtVaSetValues(executeButton, XmNsensitive, False, NULL); 
                }      
              }
              break;
              case EV_TP_NT_ENDLIBCOMPILE: // compile has completed 
              {
                if (executeButton) XtVaSetValues(executeButton, XmNsensitive, True, NULL); 
              }
              break;

              case EV_TP_NT_STARTBATCH:
              {
                if(object_holder->get_object())
                {
                  char *oname = XmTextGetString ( objNameText ); // get name out of tool, the object  
                  if(oname == NULL || *oname == '\0')
                  {
                    SharedMemory::lock shmLock;                  // ignore single point executions, they
                    /// this is an anonymous object and we need to save the fullname.
                    BaseSymbol* bs = object_holder->get_object();
                    oname = (char*)bs->GetFullName();
                    if( oname ) overlay_object_name = strdup(oname); // save name for reload 
                  }
                  else
                  {
                    overlay_object_name = strdup(oname); // save name for reload                 
                    XtFree((char*)oname );
                  }
                  oname = NULL;
                  set_motif_text ( commandTextField, "" );
                  set_motif_text ( objNameText, "" );
 
                  object_holder->clear_object_reference(); // 8-5-94 VG
                  set_message_text ( "Bulk operation in progress, it will be reloaded upon completion." );
                  set_watch_cursor();
                  plot_matrix->set_plot_ptr ( NULL );
                  plot_matrix->set_axis_ptr ( NULL );
                  plot_matrix->configure_object_matrix();
                  plot_matrix->update();
                  plot_matrix->draw_list(); 
                }
              }
              break;
              case EV_TP_NT_ENDBATCH: // suppose to reanimate object zapped via bulk 
              {
                BaseSymbol *temp_pd = NULL;
                if( overlay_object_name != NULL )
                {
                  SharedMemory::lock shmLock;
                  temp_pd = TR_FindSymbol ( overlay_object_name );
                  if( temp_pd )
                    object_holder->object_change_comm_own ( temp_pd );
                  if(overlay_object_name) free (overlay_object_name);
                  overlay_object_name = NULL;
                  set_message_text ( "Done with bulk operation." );  
                  reset_tool_cursor(); 
                }
              }
              break;
            }
          }
          break;

	case EV_DISCONNECT : // object about 2be overlayed, pull the ejection handle  9/9/04 VG
	  if (message2 == EV_BEGIN_ACTIONS )  
	    {
	      if (object_holder->get_object())
		{
		  char *oname = XmTextGetString ( objNameText ); // get name out of tool, the object  
		  object_holder->clear_object_reference(); // 8-5-94 VG
		  set_motif_text ( commandTextField, "" );
		  set_motif_text ( objNameText, "" );
		  if ( oname ) overlay_object_name = strdup(oname); // save name for reload
		  set_message_text ( "Overlaying object, it will be reloaded upon completion." );
		  set_watch_cursor();
		  plot_matrix->set_plot_ptr ( NULL );
 		  plot_matrix->set_axis_ptr ( NULL );
		  plot_matrix->configure_object_matrix();
		  plot_matrix->update();
		  plot_matrix->draw_list(); 
		  if (oname) XtFree((char*)oname );
		}
	    }
	  else if (message2 == EV_END_ACTIONS ) // suppose to reanimate object zapped via overlay 
	    {
	      BaseSymbol *temp_pd = NULL;
	      if ( overlay_object_name != NULL )
		{
		  SharedMemory::lock shmLock;
		  temp_pd = TR_FindSymbol ( overlay_object_name );
		  if ( temp_pd )
		    object_holder->object_change_comm_own ( temp_pd );
		  if (overlay_object_name) free (overlay_object_name);
		  overlay_object_name = NULL;
		  set_message_text ( "Done with object overlay operation." );  
		  reset_tool_cursor(); 
		}
	    }
	  break;
	  
	  case EV_CHANGE:
            TR_DEBUG0( PLOT_DATA_TOOL, BIT_3, 0, "EV_CHANGE client message" );
            {
	      if ( message2 != -1 ) // object overlay actions, 9/9/04 VG
		{
		}
	      else // more normal usage
		{
		  if ( parent_comm != NULL )   // check for EV_Comm object present
		    {
		      SharedMemory::lock shmLock;
		      BaseSymbol *new_obj = (BaseSymbol*)parent_comm->get_object_ptr();   // get data pointer  10-4-93 VG
		      if ( new_obj )
			{
			  TR_DEBUG1 ( PLOT_DATA_TOOL, BIT_1, 0,
				      "client_message_handler() parent_comm entry object = 0x%X", new_obj );
			  object_holder->object_change_comm_own ( new_obj );
			}
		      else  TR_DEBUG0 ( PLOT_DATA_TOOL, BIT_1, 0,
					"client_message_handler() no object in parent_comm" );

		      // change cursor back to original
		      parent_comm->notify_parent(EV_CURSOR_CHANGE);
		    }
		}
            }
            break;
          case EV_SHMOO:
             reset_tool_cursor();
             if ( plot_holder )
             {
                SharedMemory::lock shmLock;
//                if ( ! plot_holder->SinglePointExec () ) // ignore single point executions 6-22-94 VG
//                    redisplay_axis_list ();
                take_down_pcd();  // in callbacks.cxx 7-13-94 VG
             }
            break;
	  case EV_DELETE : // the object we WERE looking at has been removed
	    {              // get over it, clean up and move on. 11/18/03 VG
	      object_holder->clear_object_reference();  // this can be done from
	      plot_matrix->set_plot_ptr ( NULL );       // pvt, fyi
	      plot_matrix->set_axis_ptr ( NULL );
	      object_holder->object_change_tool_own ( NULL );
	      plot_matrix->configure_object_matrix();
	      plot_matrix->update(); 
	      plot_matrix->draw_list();
              set_motif_text ( commandTextField, "" );
              set_motif_text ( objNameText, "" );
              set_message_text ( "Plot object has been deleted." );  // 8-4-93 VG
	    }
	    break;
	  case EV_TP_DELETE: // obselete
          case EV_QUIT: // SHUTDOWN TOOL
             exit_tool_really();
            break;
          case EV_QUEUED_EVENTS:
	      plot_matrix->configure_object_matrix();
	      plot_matrix->update();
	      plot_matrix->draw_list();
	      //              set_message_text ( "EV_QUEUED_EVENTS Client Message" );  // 8-4-93 VG
              break;
           case EV_EXPR_ATTR_CHANGE :
	     plot_matrix->configure_object_matrix();
             plot_matrix->update(); // simpleConnect(); 10-9-95 VG
             plot_matrix->draw_list();
	     //             set_message_text ( "EV_EXPR_ATTR_CHANGE  Client Message" );  // 8-4-93 VG
             break;
          case  EV_INTERTOOL :
	    if ( message2 == EV_CHANGE ) {
	       XtVaSetValues ( completionScrollBar, XmNsliderSize, message3, NULL);
	    }
            break;
          default : 
          {
              char buffer[234];
              sprintf ( buffer, "%s %d(0x%X), %d(0x%X), %d(0x%X), %d(0x%X)", 
                        EV_NS(EV_Name_ev_action(message1)), message1,  message1,  message2, 
                        message2,  message3,  message3,  message4,  message4 ) ;
              TR_DEBUG1( PLOT_DATA_TOOL, BIT_1, 0, 
                         "client message %s, unhandled", buffer );
              // set_message_text (buffer);
          }
          break;
        }
    }
}
void exit_tool_really_func()
{
    exit_tool_really();
}
void enVisionInitialization ( const char *program_name_local, Widget shell )
{
    SharedMemory::lock shmLock;

    TR_DEBUG0( PLOT_DATA_TOOL,BIT_2,0,"Enter enVisionInitialization");

   // DisplayP = XtDisplay(shell);// 08-26-2004 91722 MEM
   // WindowID = XtWindow (shell);// 08-26-2004 91722 MEM

    delta_click = LoadDoubleClickDefault(DisplayP, program_name_local);
    set_execution_sensitivity();
    InitFMHelpServer(EV_FM_TOOL_RPC_EXPRT);
    setup_graph_button_bitmap();

    EV_SetIconTitle(shell, program_name_local, tr_sp->tcid, EV_CURTP->GetProgNumber());

    // set up the icon PlotDataTool icon
    EV_SetToolXpmIcon( shell, "PlotDataTool.xpm");

    EV_SetToolTitle( WindowID, DisplayP,
                     program_name_local, tr_sp->tshost,
                     tr_sp->tcid, EV_CURTP->GetProgNumber(),
                     EV_CURTP->GetDisplayableSite());

   XtUnmanageChild(main_window);
   idashboard = new evm_dashboard ( main_window, "ltx.bm" ); // 86643
  {
      SharedMemory::lock shmLock;
      idashboard->SetWatermarkFile(EV_CURTP->GetWatermarkFile());
  }

  MotifCommon::SetPrivacyLabel(privacyLabel, false);

   if (EV_CURTP->getSessionType() ==  EVX_UNISON_SESSION_TYPE )
   {
     Boolean  argok = False;
     XmString tmp0 = XmStringCreateLtoR((char*)"CallbackFunction", XmSTRING_DEFAULT_CHARSET);
     XtVaSetValues(lastrtlsButton, XmNlabelString, tmp0, NULL);
     XmStringFree((XmString)tmp0);
   }

   XtManageChild(main_window);
   XtVaSetValues(main_window,
		 XmNmessageWindow, idashboard->GetWidget(EMV_D_CONTAINER),
		 NULL);

    initalize_gcm ( DisplayP, WindowID, program_name_local );
    evm_create_xdefault_dialog ( shell, gcm, program_name_local , xdef_changed_cb );
    evm_initialize_xdefault_list ();

    object_holder = new evm_noname_privacy ( shell ); // 4-8-93 
    object_holder->set_tool_exit_function( exit_tool_really_func );
    object_holder->set_tool_load_function ( holder_loads_plot ); 
    object_holder->set_tool_delo_function ( delete_anon_object );

    init_matrix(plotDrawingArea); // setup the spreadsheet

    XtAddEventHandler ( shell, NoEventMask, TRUE,  // install client message
       (XtEventHandler)client_message_handler,  NULL  );   // event handling function

    idialogcontext = new EV_DialogContext(main_window); // create the dialog object

    EV_CURTP->Register();  // 12-06-02 MEM LTXun22094
    
    
    commholder = EV_CURTP->GetCommContainer();
    if (commholder)
      {
	plot_view_comm = commholder->alloc_comm (parent_comm, WindowID, EVC_plot_view2d);
	if (plot_view_comm) // plot view tool
	  {
	    plot_view_comm->set_object_type (EV_SHMOO);
	    plot_view_comm->set_parent_top_wid (WindowID);
	  }
	expr_comm  = commholder->alloc_comm (parent_comm, WindowID,EVC_expr);
	if (expr_comm)
	  expr_comm->set_custom_dtype( EV_PIN_GROUP_EXPR );
	device_comm = commholder->alloc_comm (parent_comm, WindowID,EVC_device);
	axis_comm = commholder->alloc_comm (parent_comm, WindowID,EVC_axis);
	econ_comm = commholder->alloc_comm (parent_comm, WindowID,EVC_expr_context );
      }
    
    if ( parent_comm != NULL )
    {
        TR_DEBUG0( PLOT_DATA_TOOL, BIT_2, 0, "enter tr_main() EV_Comm object present, do init " );
        parent_comm->set_child_top_wid (WindowID);
        parent_comm->register_child (WindowID);
        parent_comm->notify_parent ( EV_CURSOR_CHANGE );
    }
    if ( parent_comm != NULL )
    {
        BaseSymbol *object_ptr = (BaseSymbol *)parent_comm->get_object_ptr();
	if ( object_ptr != NULL )
        {
	  object_holder->object_change_comm_own ( object_ptr );
	}
    }

    TR_DEBUG0( PLOT_DATA_TOOL,BIT_2,0,"Exit enVisionInitialization()");
}

void xdef_changed_cb( Widget, XtPointer, XtPointer)
{
    TR_DEBUG0( PLOT_DATA_TOOL,BIT_2,0,"Enter xdef_changed_cb()");
    plot_matrix->update();
    plot_matrix->draw_list();
    TR_DEBUG0( PLOT_DATA_TOOL,BIT_2,0,"End xdef_changed_cb()");
}


void minimum_cleanup()
{
    TR_DEBUG0( PLOT_DATA_TOOL,BIT_2,0,"plot_data_tool: Enter minimum_cleanup()");
    SharedMemory::lock shmLock;
    BaseSymbol *current_obj = object_holder->get_object();
    if ( current_obj )
        if ( current_obj->AmIRegistered() ) {
	    UNO_Shmoo *plot_ptr = (UNO_Shmoo *)current_obj;
            plot_ptr->UnRegister (); // unregister object
	}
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

    //fprintf(stderr, "exit_tool_really plot_dataTool %d and %d\n", 
    //            (int)DisplayP, (int)WindowID);

    static int exit_tool_sema = 0; // 83895 3-10-04 MEM

        

    TR_DEBUG0( PLOT_DATA_TOOL,BIT_2,0,"plot_data_tool: Enter exit_tool_really()");
    if (!exit_tool_sema && DisplayP) {  // 08-26-2004 91722 MEM
        exit_tool_sema = 1; // make sure we know we've been here once already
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

            if(EV_CURTP)EV_CURTP->UnRegister();   // 12-06-02 MEM LTXun22094
           
	    //  SPR155972 8.01.2015 Lidia 
            if ( parent_comm && parent_comm->get_child_wid()) 
	      parent_comm->unregister_child( parent_comm->get_child_wid() ); // stopping this instance of the tool
        
	    commholder = EV_CURTP->GetCommContainer();
	    if (parent_comm && commholder)
	      {
			if ( plot_view_comm ) {
				plot_view_comm->set_parent_comm(0);
				plot_view_comm->set_parent_wid(parent_comm->get_parent_wid());
			}
			if ( expr_comm ) {
				expr_comm->set_parent_comm(0);
				expr_comm->set_parent_wid(parent_comm->get_parent_wid());
			}
			if ( device_comm ) {
				device_comm->set_parent_comm(0);
				device_comm->set_parent_wid(parent_comm->get_parent_wid());
			}
			if ( spec_comm ) {
				spec_comm->set_parent_comm(0);
				spec_comm->set_parent_wid(parent_comm->get_parent_wid());
			}
			if ( axis_comm ) {
				axis_comm->set_parent_comm(0);
				axis_comm->set_parent_wid(parent_comm->get_parent_wid());
			}
			if ( econ_comm ) {
				econ_comm->set_parent_comm(0);
				econ_comm->set_parent_wid(parent_comm->get_parent_wid());
			}
		commholder->dealloc_comm(parent_comm );
 		plot_view_comm = NULL;
		expr_comm = NULL;
		device_comm = NULL;
		spec_comm = NULL;
		axis_comm = NULL;
		econ_comm = NULL;
		parent_comm = NULL;
	      }
        
            if (object_holder) {// 08-26-2004 91722 MEM
                BaseSymbol *current_obj = object_holder->get_object();
                if ( current_obj )
                    if ( current_obj->AmIRegistered() ) {
            	    UNO_Shmoo *plot_ptr = (UNO_Shmoo *)current_obj;
                        plot_ptr->UnRegister (); // unregister object
            	}
            }
            TR_DEBUG0( PLOT_DATA_TOOL,BIT_2,0,"plot_data_tool: End tool_cleanup()");
        
            if (object_holder) {delete object_holder;object_holder=NULL;}
            if (plot_matrix) {delete plot_matrix;plot_matrix=NULL;}
            if (gcm) {delete gcm;gcm=NULL;}
            if (idashboard) delete idashboard; idashboard = NULL; // 86643
            if (idialogcontext ) delete idialogcontext; idialogcontext = NULL; // 86643
        }
        if (tmp_display) XCloseDisplay(tmp_display);  // close the tmp display.
        tmp_display = NULL; // 08-26-2004 91722 MEM
        if (DisplayP) XCloseDisplay(DisplayP);  // close the display in case we reenter it.
        DisplayP = NULL;
        tr_cleanup();
    }
   exit(0);
}

void initalize_gcm ( Display *dpy, Window wid, const char *)  // generic gcm initialization
{
   TR_DEBUG0( PLOT_DATA_TOOL,BIT_2,0,"plot_data_tool: Enter initalize_gcm()");

   if ( wid == 0 ) return;
   if ( gcm != NULL ) return;
  // WindowID = wid;// 08-26-2004 91722 MEM
  // DisplayP = dpy;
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
       gcm->init_color( CELL_BORDER_COLOR, gcm->get_display(), gcm->get_cmap(),
                        "black", "cellBorder", program_name, GCM_BLACK );
       gcm->init_color( CELL_TEXT_COLOR, gcm->get_display(), gcm->get_cmap(),
                        "black", "cellText", program_name, GCM_BLACK );
       gcm->init_color( HEADING_COLOR, gcm->get_display(), gcm->get_cmap(),
                        "#DBECFC", "headingBackground", program_name, GCM_BLACK );
       gcm->init_color( SELECT_COLOR, gcm->get_display(), gcm->get_cmap(),
                        "#F3E4C5", "cellSelect", program_name, GCM_WHITE );
       gcm->init_color( BLUE_TR, gcm->get_display(), gcm->get_cmap(),
                        "#B22222", "trIndicator", program_name, GCM_BLACK );
       gcm->init_color( EXPR_DISP_COLOR, gcm->get_display(), gcm->get_cmap(),
                        "#0000FF", "expr", program_name, GCM_BLACK );
       gcm->init_color( DRAG_COLOR, gcm->get_display(), gcm->get_cmap(),
                        "#FF0000", "resizeLine", program_name, GCM_BLACK );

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

  TR_DEBUG0( PLOT_DATA_TOOL,BIT_2,0,"plot_data_tool: End initalize_gcm()");
}

void manage_findpingroup( const char *pins )
{
   SharedMemory::lock shmLock;

   if (  pin_expr == NULL )
       pin_expr = new(BASE_SHMINFO) Expr();
   pin_expr->Change ( pins );
   pin_finder = enVision_pin_finder( main_window, pin_finder, pin_expr, (XtCallbackProc) findpingroup_callback1 );
}

void findpingroup_callback1(Widget, XtPointer, XtPointer call)
{
    char *pingroup = NULL;
    bgo_frame *selectedBgo = NULL;
    int row, col;
    SharedMemory::lock shmLock;
    XmSelectionBoxCallbackStruct *acs=(XmSelectionBoxCallbackStruct*)call;

    selectedBgo = plot_matrix->getSelectedBgo();
    if ( selectedBgo )
    {
        row =  plot_matrix->getSelectRow();
        col =  plot_matrix->getSelectCol();
        // if (row != 0) return;
    }
    switch ( acs->reason )
    {
      case XmCR_OK:
      case XmCR_APPLY:
        if ( XmStringGetLtoR(acs->value, XmSTRING_DEFAULT_CHARSET, &pingroup))
        {
            plot_matrix->set_text( row, col, pingroup, 0, 0 );
            XtFree ( pingroup );
            if ( acs->reason == XmCR_OK )
            {
                delete pin_expr;
                pin_expr = NULL;
            }
        }
        break;
      case XmCR_CANCEL:
      default:
      {
          delete pin_expr;
          pin_expr = NULL;
      }
      break;
    }
    plot_matrix->update();
    plot_matrix->draw_list();
}

void map_categories( Widget, XtPointer, XmAnyCallbackStruct *)
{
#ifdef PIN_MARGINS_IN_HELL
    
    SharedMemory::lock shmLock;
    const EVO_Spec *spec = NULL;
    EVO_SpecVariance *sv    = NULL;
    EVO_Variance *local_var = NULL;
    Widget object_names = NULL;
    int num, count = 0, i;
    bgo_frame *selectedBgo  = NULL;
    int row = -1, col = -1;
    char buffer[132];
    char_list_xt *Items = NULL;

    if ( category_finder )
    {
        object_names = XmSelectionBoxGetChild ( selection_dialog, XmDIALOG_LIST);
        XmListDeleteAllItems ( object_names );

        selectedBgo = plot_matrix->getSelectedBgo();    // get row,col context variance
        if ( selectedBgo )
        {
            row = plot_matrix->getSelectRow();
            col = plot_matrix->getSelectCol();
        }

        local_var = plot_matrix->get_variance (row);  // get spec pointer if any...
        if ( local_var )
        {
            sv   = local_var->CastToSpecVariance();
            spec = sv->GetSpec();  // get ptr to 4gl object

            if ( spec )    // do the cat deed.
            {
                num   = spec->NumberOfCategories();
                Items = new char_list_xt ( 1, OBJECT_NAME_LENGTH );
                for ( i=0; i<num; i++ )
                {
                    //  if ( spec->VerifyCategoryExists (i) ) not needed ideally....
                    if ( spec->GetCategoryName(i) ) // anonymous cats in LS245 !!! 10-19-93 VG
                    {                               // the "new" way, 3-17-94 VG
                        sprintf ( buffer, "%s.%s", EV_NS(spec->GetName()), EV_NS((char *)spec->GetCategoryName(i) ));
                        Items->set_entry ( count, buffer );
                        count++;
                    }
                }
                Items->sort_list();
                XmListAddItems ( object_names, Items->create_string_table(), count, 0 );
                delete Items;
            }
        }
    }
#endif
}


void found_param(Widget, XtPointer user_data, XtPointer call)
{
    TR_DEBUG0 ( PLOT_DATA_TOOL, BIT_22, 0, " found_param()");
    XmSelectionBoxCallbackStruct *acs = ( XmSelectionBoxCallbackStruct *)call;
    char *string = NULL;
    bgo_frame *selectedBgo = NULL;
    int row = -1, col = -1;
    char param[132], junk[122];

    finder = ( spec_finder * ) user_data;
    
    //    if ( XmStringGetLtoR ( acs->value, XmSTRING_DEFAULT_CHARSET, &string )
    //    )
    string = finder->get_spec_value();
    if ( string && *string && strspn(string, " \t") != strlen(string)) // skip if all spaces
    {
        TR_DEBUG1 ( PLOT_DATA_TOOL, BIT_22, 0, " found_param() = %s", string);
        sscanf ( string, "%s %s", param, junk );
        selectedBgo = plot_matrix->getSelectedBgo();
        if ( selectedBgo )
        {
            row = plot_matrix->getSelectRow();
            col = plot_matrix->getSelectCol();
        }
        plot_matrix->set_text( row, col, param, 0, 0 );
        plot_matrix->update();
        plot_matrix->draw_list();
    }
    if (string) XtFree ( string );
}

void found_param1(Widget, XtPointer user_data, XtPointer call)
{
    TR_DEBUG0 ( PLOT_DATA_TOOL, BIT_22, 0, " found_param()");
    XmSelectionBoxCallbackStruct *acs = ( XmSelectionBoxCallbackStruct *)call;
    char *string = NULL;
    bgo_frame *selectedBgo = NULL;
    int row = -1, col = -1;
    char param[132], junk[122];
    UNO_Shmoo *plot_ptr = NULL;

    finder = ( spec_finder * ) user_data;
    
    SharedMemory::lock shmLock;

    //    if ( XmStringGetLtoR ( acs->value, XmSTRING_DEFAULT_CHARSET, &string )
    //    )
    string = finder->get_spec_value();
    if ( string && *string)
    {
        TR_DEBUG1 ( PLOT_DATA_TOOL, BIT_22, 0, " found_param() = %s", string);
        sscanf ( string, "%s %s", param, junk );
        selectedBgo = plot_matrix->getSelectedBgo();
        if ( selectedBgo )
        {
            row = plot_matrix->getSelectRow();
            col = plot_matrix->getSelectCol();
        }
        plot_ptr = plot_matrix->get_plot_ptr();
        if (plot_ptr == NULL) {
           establish_context("");
           plot_ptr = plot_matrix->get_plot_ptr();
        }

  
  EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // MEM 146032 01-15-2013 Tell who ever is listening to stop listening
  EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 02-25-2013 So no other messages are sent
  XFlush(gcm->get_display());            // now flush that message out quickly

	EVO_Axis *new_axis = new(BASE_SHMINFO) EVO_Axis();
  EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 02-25-2013 So no other messages are sent
  EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// MEM 146032 01-15-2013 Tell who ever is listening to START listening
                                                  // Note that we're sort of hacking this but, we want the flow tool
                                                  // to reread the subflow when this message is recieved
  XFlush(gcm->get_display());            // now flush that message out quickly

	new_axis->InsertVariance( 0 );  // hard code for now...
	new_axis->AllocVariance ( EVO_Variance::PARAMETER, 0 );
	EVO_Variance *local_var = new_axis->GetVariance(0); // LTXun18227 9/26-01 VG
	EVO_ParameterVariance *pv = local_var->CastToParameterVariance();
	EVO_Parameter *pa = (EVO_Parameter *)TR_FindSymbol ( param, EV_PARAM );
	if ( pa ) {
	   if ( ! pv->AddParameter( pa ) ) {
	      set_message_text ( "Parameter insert failed." );
	   }
	}
        plot_matrix->set_axis_ptr(new_axis);
        int axis_index = plot_matrix->get_axis_index(row);
        if (axis_index == -1) {
// SPR LTXun16501 [dls] Cryptic error message generated by plotDataTool
//           plot_ptr->SetAxis(plot_ptr->GetNumAxes(), new_axis);
	   plot_ptr->InsertAxis(plot_ptr->GetNumAxes(), new_axis);
// end SPR LTXun16501 [dls]
        }
        else {
           plot_ptr->SetAxis(axis_index, new_axis);
        }
	plot_matrix->configure_object_matrix();
        plot_matrix ->update();
        plot_matrix ->draw_list();
    }
    if (string) XtFree ( string );
}

void found_param2(Widget, XtPointer user_data, XtPointer call)
{
    TR_DEBUG0 ( PLOT_DATA_TOOL, BIT_22, 0, " found_param()");
    XmSelectionBoxCallbackStruct *acs = ( XmSelectionBoxCallbackStruct *)call;
    char *string = NULL;
    bgo_frame *selectedBgo = NULL;
    int row = -1, col = -1;
    char param[132], junk[122];
    UNO_Shmoo *plot_ptr = NULL;

    finder = ( spec_finder * ) user_data;
    
    SharedMemory::lock shmLock;

    //    if ( XmStringGetLtoR ( acs->value, XmSTRING_DEFAULT_CHARSET, &string )
    //    )
    string = finder->get_spec_value();
    if ( string && *string )
    {
        TR_DEBUG1 ( PLOT_DATA_TOOL, BIT_22, 0, " found_param() = %s", string);
        sscanf ( string, "%s %s", param, junk );
        selectedBgo = plot_matrix->getSelectedBgo();
        if ( selectedBgo )
        {
            row = plot_matrix->getSelectRow();
            col = plot_matrix->getSelectCol();
        }
        plot_ptr = plot_matrix->get_plot_ptr();
        if (plot_ptr == NULL) {
           establish_context("");
           plot_ptr = plot_matrix->get_plot_ptr();
        }

       
        EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // MEM 146032 01-15-2013 Tell who ever is listening to stop listening
        EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 02-25-2013 So no other messages are sent
        XFlush(gcm->get_display());            // now flush that message out quickly

        EVO_Axis *new_axis = new(BASE_SHMINFO) EVO_Axis();

        EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 02-25-2013 So no other messages are sent
        EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// MEM 146032 01-15-2013 Tell who ever is listening to START listening
                                                        // Note that we're sort of hacking this but, we want the flow tool
                                                        // to reread the subflow when this message is recieved
        XFlush(gcm->get_display());            // now flush that message out quickly

        new_axis->InsertVariance( 0 );  // hard code for now...
        new_axis->AllocVariance ( EVO_Variance::PARAMETER, 0 );
        EVO_Variance *local_var = new_axis->GetVariance(0); // LTXun18227 9/26-01 VG
        EVO_ParameterVariance *pv = local_var->CastToParameterVariance();
        EVO_Parameter *pa = (EVO_Parameter *)TR_FindSymbol ( param, EV_PARAM );
        if ( pa ) {
           if ( ! pv->AddParameter( pa ) ) {
              set_message_text ( "Parameter insert failed." );
           }
        }
        plot_matrix->set_axis_ptr(new_axis);
        int axis_index = plot_matrix->get_axis_index(row);
        if (axis_index == -1) {
           plot_ptr->InsertAxis(plot_ptr->GetNumAxes(), new_axis);
        }
        else {
           plot_ptr->InsertAxis(axis_index, new_axis);
        }
        plot_matrix->configure_object_matrix();
        plot_matrix ->update();
        plot_matrix ->draw_list();
    }
    if (string) XtFree ( string );
}

void found_context(Widget, XtPointer, XtPointer call)
{
    TR_DEBUG0 ( PLOT_DATA_TOOL, BIT_22, 0, " found_context()");
    XmSelectionBoxCallbackStruct *acs = ( XmSelectionBoxCallbackStruct *)call;
    char *string = NULL;
    bgo_frame *selectedBgo = NULL;
    int row = -1, col = -1;

    if ( XmStringGetLtoR ( acs->value, XmSTRING_DEFAULT_CHARSET, &string ) )
    {
        selectedBgo = plot_matrix->getSelectedBgo();
        if ( selectedBgo )
        {
            row = plot_matrix->getSelectRow();
            col = plot_matrix->getSelectCol();
        }
        plot_matrix->set_text( row, col, string, 0, 0 );
        plot_matrix ->update();
        plot_matrix ->draw_list();
        if (string) XtFree ( string );
    }
}

void found_spec_cat_mask(Widget, XtPointer, XtPointer call)
{
    TR_DEBUG0 ( PLOT_DATA_TOOL, BIT_22, 0, " found_spec_cat_mask()");
    XmSelectionBoxCallbackStruct *acs = ( XmSelectionBoxCallbackStruct *)call;
    char *string = NULL;
    bgo_frame *selectedBgo = NULL;
    int row = -1, col = -1;
    char param[132], junk[122];

    if ( XmStringGetLtoR ( acs->value, XmSTRING_DEFAULT_CHARSET, &string ) )
    {
        TR_DEBUG1 ( PLOT_DATA_TOOL, BIT_22, 0, " found_spec() = %s", string);
        sscanf ( string, "%s %s", param, junk );
        selectedBgo = plot_matrix->getSelectedBgo();
        if ( selectedBgo )
        {
            row = plot_matrix->getSelectRow();
            col = plot_matrix->getSelectCol();
        }
        plot_matrix->set_text( row, col, param, 0, 0 );
        plot_matrix ->update();
        plot_matrix ->draw_list();
        if (string) XtFree ( string );
    }
}


void manage_findparam( Expr * expr )  // in enVisionInit.cxx
{
   if ( finder == NULL )  //SPR 84131 
    finder = new spec_finder;
    finder->manage (main_window, expr, (XtCallbackProc)found_param);
}

void manage_findparam1( )  // in enVisionInit.cxx
{
   if ( finder == NULL )  // SPR 84131
    finder = new spec_finder;
    finder->manage (main_window, NULL, (XtCallbackProc)found_param1);
}

void manage_findparam2( )  // in enVisionInit.cxx
{
   if ( finder == NULL )
       finder = new spec_finder;
   finder->manage (main_window, NULL, (XtCallbackProc)found_param2);
}

void manage_findspec()  // in enVisionInit.cxx
{
   TR_DEBUG0 ( PLOT_DATA_TOOL, BIT_10, 0, " manage_findspec()" );
   spec_finder1 = enVision_object_list (  spec_finder1, main_window,
        EV_SPEC, (XtCallbackProc)found_spec_cat_mask, "Specs",
                                          "Specs_enVisionObjectDialog" );// 88916
}

void manage_findcategory()  // in enVisionInit.cxx
{
   TR_DEBUG0 ( PLOT_DATA_TOOL, BIT_10, 0, " manage_findcategory ()" );
   if ( category_finder == NULL ) // create selection box if not initialized, otherwise just show it.
   {
     category_finder = XmCreateSelectionDialog( main_window, (String)"categoryFinderBox", NULL, 0 );  // create selection dialog
      XtAddCallback ( category_finder, XmNokCallback, (XtCallbackProc)found_spec_cat_mask, NULL );
      XtAddCallback ( category_finder, XmNmapCallback, (XtCallbackProc) map_categories, NULL );
      XtUnmanageChild ( XmSelectionBoxGetChild (  category_finder, XmDIALOG_SELECTION_LABEL ));  // dump these, we dont
      XtUnmanageChild ( XmSelectionBoxGetChild (  category_finder, XmDIALOG_TEXT));  // dump these, we dont
      XtUnmanageChild ( XmSelectionBoxGetChild (  category_finder, XmDIALOG_HELP_BUTTON ));  // dump these, we dont
      XtUnmanageChild ( XmSelectionBoxGetChild (  category_finder, XmDIALOG_APPLY_BUTTON )); // want to look at them!
   }

   if ( XtIsManaged(category_finder) ) // may have been up already, re-map it.
       XtCallCallbacks (  category_finder,  XmNmapCallback, NULL );

   show_dialog ( category_finder );  // make the selection dialog box show up.
}

void manage_findmask()  // in enVisionInit.cxx
{
   TR_DEBUG0 ( PLOT_DATA_TOOL, BIT_10, 0, " manage_findmask()" );
   mask_finder = enVision_object_list (  mask_finder, main_window,
      EV_MASK, (XtCallbackProc)found_spec_cat_mask, "Specs",
                                         "Masks_enVisionObjectDialog" ); //88916
}



void ChangeSiteID( ev_SiteNumber newID )
{
    EV_SetToolTitle( WindowID, DisplayP,  program_name, tr_sp->tshost,
                     tr_sp->tcid, EV_CURTP->GetProgNumber(), newID );
    siteNumber = newID; // redundent if called from siteChangeCB
    plot_matrix->set_site_num ( siteNumber );
    plot_matrix ->update();
    plot_matrix ->draw_list();
}

void siteChangeCB( Widget parent, XtPointer, XtPointer)
{
    siteNumber = (ev_SiteNumber)enVision_get_site(parent);
    ChangeSiteID( siteNumber );
}

void
setup_graph_button_bitmap()
{

   Pixel bg, fg;
   char ltx_bm_file[132];
   Arg wargs[20];
   int argcnt;
   Pixmap ltx_bm_pixmap_local;

   sprintf ( ltx_bm_file, "%s", EV_NS(tr_find_file ( getenv("BITMAP_PATH"), "PVTool.bm" )));
   XtVaGetValues ( graphButton, XmNbackground, &bg,
      XmNforeground, &fg,
      NULL );
   ltx_bm_pixmap_local = XmGetPixmap ( XtScreen(graphButton), ltx_bm_file, fg, bg);

   argcnt=0;
   XtSetArg(wargs[argcnt], XmNlabelType, XmPIXMAP); argcnt++;
   XtSetArg(wargs[argcnt], XmNarmPixmap, ltx_bm_pixmap_local); argcnt++;
   XtSetValues ( graphButton, wargs, argcnt );

}

void
invoke_plot_view ()
{

   TR_DEBUG0 ( PLOT_DATA_TOOL, BIT_3, 0, "invoke_plot_view(): ENTER");

   SharedMemory::lock shmLock;

   if ( plot_view_comm != NULL ) {
      if ( plot_view_comm->get_child_wid () == 0 ) {  // PlotViewTool not up
         set_watch_cursor();
         plot_view_comm->spawn_child_no_obj ();
      }
      else {
          plot_view_comm->pop_child (DisplayP);
      }
   }
 
   TR_DEBUG0 ( PLOT_DATA_TOOL, BIT_3, 0, "invoke_plot_view(): EXIT");

}


void manage_findcontext()  // in enVisionInit.cxx 9-18-95 VG
{
   TR_DEBUG0 ( PLOT_DATA_TOOL, BIT_10, 0, " manage_findcontext ()" );
   context_finder = enVision_object_list ( context_finder, main_window,
       EV_EXPR_CONTEXT, (XtCallbackProc)found_context, "Expression Context",
                                           "EContext_enVisionObjectDialog" );
}

void found_filter(Widget, XtPointer, XtPointer call)
{
    TR_DEBUG0 ( PLOT_DATA_TOOL, BIT_22, 0, "found_philter()");
    XmSelectionBoxCallbackStruct *acs = ( XmSelectionBoxCallbackStruct *)call;
    char *string = NULL;
    bgo_frame *selectedBgo = NULL;
    int row = -1, col = -1;
    if ( XmStringGetLtoR ( acs->value, XmSTRING_DEFAULT_CHARSET, &string ) )
    {
        selectedBgo = plot_matrix->getSelectedBgo();
        if ( selectedBgo )
        {
            row = plot_matrix->getSelectRow();
            col = plot_matrix->getSelectCol();
        }
        plot_matrix->set_text( row, col, string, 0, 0 );
        plot_matrix ->update();
        plot_matrix ->draw_list();
        if (string) XtFree ( string );
    }
}

#ifndef TESTPROG_TRIL_HXX
#endif

void map_filter( Widget selection_dialog, XtPointer, XmAnyCallbackStruct *) // 10-3-94 VG
{
    SharedMemory::lock shmLock;      // with email assist from M.E.D.
    Widget object_names = NULL;
    int num, count = 0, i;
    char buffer[132];
    char_list_xt *Items = NULL;
    EV_WFTName *wname = NULL;
    object_names = XmSelectionBoxGetChild ( selection_dialog, XmDIALOG_LIST );
    XmListDeleteAllItems ( object_names );
    num = EV_CURTP->Stage2()->GetNumWFTNames();
    Items = new char_list_xt ( 1, OBJECT_NAME_LENGTH );
    for ( i=0; i<num; i++ )
    {
        wname = EV_CURTP->Stage2()->GetWFTName(i);
        if ( wname )
        {
            const EV_Cpgid &cpgid = wname -> GetPatternId ();
            sprintf ( buffer, "%s-%s", EV_NS(wname->GetName()), EV_NS((cpgid.Valid ()) ? cpgid.GetName () : ""  ));
            Items->set_entry ( count, buffer );
            count++;
        }
    }
    Items->sort_list();
    XmListAddItems ( object_names, Items->create_string_table(), count, 0 );
    delete Items;
}


void manage_findfilter()  // 10-3-95 VG
{
   TR_DEBUG0 ( PLOT_DATA_TOOL, BIT_10, 0, " manage_findfilter()" );
   if ( filter_finder == NULL ) // create selection box if not initialized, otherwise just show it.
   {
       filter_finder = XmCreateSelectionDialog( main_window, (String)"filterFinderBox", NULL, 0 );  // create selection dialog
       XtAddCallback ( filter_finder, XmNokCallback, (XtCallbackProc)found_filter, NULL );
       XtAddCallback ( filter_finder, XmNmapCallback, (XtCallbackProc)map_filter, NULL );
       // XtUnmanageChild ( XmSelectionBoxGetChild ( filter_finder, XmDIALOG_SELECTION_LABEL ));  // dump these, we dont
       // XtUnmanageChild ( XmSelectionBoxGetChild ( filter_finder, XmDIALOG_TEXT ));  // dump these, we dont
       XtUnmanageChild ( XmSelectionBoxGetChild ( filter_finder, XmDIALOG_HELP_BUTTON ));  // dump these, we dont
       XtUnmanageChild ( XmSelectionBoxGetChild ( filter_finder, XmDIALOG_APPLY_BUTTON )); // want to look at them!
   }
   show_dialog ( filter_finder );  // make the selection dialog box show up.
}

