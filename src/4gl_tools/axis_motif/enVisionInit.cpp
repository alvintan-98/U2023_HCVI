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
// 01-02-23  ming      LTXun06485: new spec finder added.
// 99-09-15  JHJ       LTXun04604: Fixed EV_Comm tool names.
// 01-01-23  DJF       LTXun07959: Added LoadDoubleClickDefault() to
//					enVisionInitialization.
//

#include <tool_globals.hxx>
#include "include/evm_noname.hxx"
#include "include/fm_tool_help.h"
#include <DoubleClick.hxx>

#include <spec_finder.hxx>

#include <evm_dashboard.hxx>   //86643 the dashboard/status bar assembly

#include <tool_swto.hxx>
#include "include/Axis.hxx"

Widget evm_create_xdefault_dialog ( Widget, Gcm *, const char*, XtCallbackProc );
void evm_add_xdefault_resource ( base_program_resource_object *app_resource );
void evm_initialize_xdefault_list ();
void evm_destroy_xdefault_dialog ();

extern SwAxisObject * swtest;

extern const char *program_name;
extern Time delta_click;

spec_finder *finder = NULL;
static Expr *pin_expr    = NULL;
static Widget pin_finder = NULL, param_finder = NULL, context_finder = NULL;
Widget
    category_finder = NULL,
    mask_finder = NULL, filter_finder = NULL;// 8-29-95 VG

Gcm *gcm = NULL;
evm_noname_privacy *axis_holder = NULL;
EV_Comm *parent_comm = NULL;
ev_ExprDisplayMode ExprMode = ev_ShowValue;
ev_SiteNumber siteNumber = 1;
Pixmap ltx_bm_pixmap = None;
axis_frame *axis_matrix = NULL; // this is the main guy for the display
EV_Comm *xspec_comm = NULL, *xexpr_comm = NULL, *econ_comm = NULL; // 9-1-95 VG
EV_Comm *device_comm = NULL, *vary_comm = NULL;  // 10-14-95 VG
static char *overlay_object_name = NULL; // for object overlay 9/9/04 VG
EV_Comm_Container *commholder =NULL; // 88214 9/17/04 VG

evm_dashboard *idashboard = NULL; // 86643

void findpingroup_callback(Widget, XtPointer, XtPointer);
void xdef_changed_cb( Widget, XtPointer, XtPointer);
void initalize_gcm ( Display *, Window, const char * );
void exit_tool_really(int sig=0);
void init_matrix(Widget); // callbacks.cxx: setup the matrix
void holder_loads_axis ( BaseSymbol *basesymbol_ptr );  // in axis_support.cxx,  5-9-95 VG
void got_axis_object( Widget, XtPointer, XmSelectionBoxCallbackStruct *callback_data );
void ChangeSiteID( ev_SiteNumber );
void tool_sig_handler(int sig, int code=0, sigcontext *scp=0, char* addr=0);
extern Boolean enVision_site_locked();
void delete_anon_axis(); // val_SUSTAINING_79759

void exit_tool_really_func()
{
    exit_tool_really(0);
}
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

void set_message_text (const char* string ) // 8-4-93 VG
{
  TR_DEBUG0( AXIS_TOOL,BIT_2,0,"axis_tool: Enter set_message_text()");
  if (idashboard)
    idashboard->SetMessage ( string );
}

void set_alert_text ( const char* string ) // 5/12/2004 VG
{
  TR_DEBUG0( AXIS_TOOL,BIT_2,0,"axis_tool: Enter set_alert_text()");
  if (idashboard)
    idashboard->SetAlertMessage ( string );
}

void update_steps() // 10-24-95 VG
{
    EVO_Axis *current_obj = (EVO_Axis*) axis_holder->get_object();
    if ( current_obj )
    {
        SharedMemory::lock shmLock;
        set_motif_text( stepsValueText, current_obj->GetNumberOfSteps(ev_ShowValue) );
        set_motif_text ( axisText, current_obj->GetName() );
        set_motif_text ( titleText,current_obj->GetTitle() );

    }
}

void process_input_arg ( int argc, char **argv ) // in enVisionInit.cxx
{
   TR_DEBUG0( AXIS_TOOL, BIT_0, 0, "axisTool process_input_arg()" );
   if ( argc > 1 )     // Check for command line arguments for object name, etc.
   {
      for ( int arg_count = 1; arg_count<argc; arg_count++ )
      {
         if  (strcmp (argv[arg_count], "-shmptr" ) == 0 )
         {
            arg_count++;
            TR_DEBUG1 ( AXIS_TOOL, BIT_0, 0, "AxisTool option -shmptr : EV_Comm = %s", argv[arg_count]);
            EV_CommPtr ss ( argv[arg_count] );  // contruct a shmptr from input
            parent_comm = ss.dref();
            TR_DEBUG1 ( AXIS_TOOL, BIT_0, 0, "axisTool  -shmptr, parent_comm = 0x%X", parent_comm );
         }
      }
   }
}

void init_matrix(Widget drawingArea_local)
{
    Dimension width = 0, height = 0;
    TR_DEBUG0 ( AXIS_TOOL, BIT_4, 0, "init_matrix ENTER");

    XtVaGetValues ( drawingArea_local, XmNheight, &height, XmNwidth, &width, NULL );
    axis_matrix = new axis_frame(gcm, drawingArea_local, verticalScrollBar, horizontalScrollBar, commandText );
    axis_matrix->setWindowExtents( width, height );
    axis_matrix->setLocalRows(10);
    axis_matrix->setAppRows(10);
    axis_matrix->setLocalCols(10);
    axis_matrix->setAppCols(10);
    axis_matrix->draw_list();
    TR_DEBUG0 ( AXIS_TOOL, BIT_4, 0, "init_matrix EXIT");
}


void client_message_handler( Widget, XtPointer, XEvent *event )
{
    if ( event->type != ClientMessage )
    {
        TR_DEBUG0( AXIS_TOOL, BIT_1, 0, "Ouch, that wasnt a client message !!!" );
    }
    else
    {
        int16 message1 = ((window_notify_data_field *)&event->xclient.data)->param1;
        int16 message2 = ((window_notify_data_field *)&event->xclient.data)->param2;
        int16 message3 = ((window_notify_data_field *)&event->xclient.data)->param3;
        int16 message4 = ((window_notify_data_field *)&event->xclient.data)->param4;
        TR_DEBUG9( AXIS_TOOL, BIT_1, 0,
                   "axisTool client message ( %s %d(0x%X), %d(0x%X), %d(0x%X), %d(0x%X) )",
                   EV_Name_ev_action(message1), message1, message1,
                   message2, message2, message3, message3, message4, message4 );
         // remove the rest of exactly same messages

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
              TR_DEBUG1 ( AXIS_TOOL, BIT_18, 0, "specTool client message EV_DISPLAY_SITE_CHANGE (%d)",
                          EV_CURTP->GetDisplayableSite() );
	      if(enVision_site_locked()) break;	// ignore if we're locked
              ChangeSiteID( EV_CURTP->GetDisplayableSite() );
              axis_matrix->update();
              axis_matrix->draw_list();
          }
          break;
          case EV_CURSOR_CHANGE:
            reset_tool_cursor();
            break;
          case  EV_GLOBAL_REFRESH :
            // in order to maintain axis_holder->object_ptr and registering object,
            // force get object
            axis_holder->object_change_comm_own(axis_holder->force_get_object());
            reset_tool_cursor();
            break;

	  case EV_DISCONNECT: // object about 2be overlayed, pull the ejection handle  9/9/04 VG
	    if ( message2 == EV_BEGIN_ACTIONS )
	      {
		if (axis_holder->get_object()) // only if there is an object
		  {
		    char *oname = XmTextGetString (axisText); // get name out of tool, the object
		    axis_matrix->set_axis_ptr ( NULL );     // is probably already gone
		    axis_holder->clear_object_reference();  // do these 1st, if not sooner
		    if ( oname ) overlay_object_name = strdup(oname); // save name for reload
 		    set_motif_text( axisText, NULL );
		    set_motif_text( commandText, NULL );
		    set_motif_text( stepsText, NULL );
		    set_motif_text( stepsValueText, NULL );
		    set_motif_text( titleText, NULL );
		    axis_matrix->update();
		    axis_matrix->draw_list();
		    set_message_text ( "Overlaying object, it will be reloaded upon completion." );
		    set_watch_cursor();
		    XtFree (oname );
		  }
	      }
	    else if (message2 == EV_END_ACTIONS ) // suppose to reanimate object zapped via overlay
	      {
 		if ( overlay_object_name != NULL ) // only if we've encoded a name to restore
		  {
		    BaseSymbol *temp_axis = NULL;
		    SharedMemory::lock shmLock;
		    temp_axis = TR_FindSymbol ( overlay_object_name );
		    if ( temp_axis )
		      axis_holder->object_change_comm_own ( temp_axis );
		    if (overlay_object_name) free (overlay_object_name);
		    overlay_object_name = NULL;
		    set_message_text ( "Done with object overlay operation." );
		    reset_tool_cursor();
		  }
	      }
	    break;

	case EV_CHANGE:
	    TR_DEBUG0( AXIS_TOOL, BIT_3, 0, "EV_CHANGE client message" );
	    {
	      if ( parent_comm != NULL )   // check for EV_Comm object present
		{
		  SharedMemory::lock shmLock;
		  BaseSymbol* new_obj = (BaseSymbol*)parent_comm->get_object_ptr();   // get data pointer  10-4-93 VG
		  TR_DEBUG1 ( AXIS_TOOL, BIT_1, 0,
			      "client_message_handler() parent_comm entry object = 0x%X", new_obj );
		  if ( new_obj != NULL )
		    {
		      axis_holder->object_change_comm_own ( new_obj );
		    }
		  else  TR_DEBUG0 ( AXIS_TOOL, BIT_1, 0,
				    "client_message_handler() no object in parent_comm" );
		  parent_comm->notify_parent ( EV_CURSOR_CHANGE ); // 10-9-95 VG
		}
	    }
	    break;
          case EV_TP_DELETE:  // SHUTDOWN TOOL
          case EV_QUIT:
	    // just exit the tool, dont check for anon objects.
            exit_tool_really(); // tool_sig_handler(0);
            break;
          case EV_QUEUED_EVENTS:
            // if we receive 100 EV_QUEUED_EVENTS in a row,
            // well shut them off until another event type comes thru.
            TR_DEBUG0( AXIS_TOOL, BIT_1, 0,  "axisTool client message EV_QUEUED_EVENTS"  );
                axis_matrix->simpleConnect();
                axis_matrix->draw_list();
                update_steps(); // 10-24-95 VG
            //        set_message_text ( "EV_QUEUED_EVENTS Client Message" );  // 8-4-93 VG
            break;
           case EV_EXPR_ATTR_CHANGE :
             axis_matrix->update(); // simpleConnect(); 10-9-95 VG
             axis_matrix->draw_list();
      //       set_message_text ( "EV_EXPR_ATTR_CHANGE  Client Message" );  // 8-4-93 VG
             break;
          default :
          {
              char buffer[234];
              sprintf ( buffer, "%s %d(0x%X), %d(0x%X), %d(0x%X), %d(0x%X)",
                        EV_NS(EV_Name_ev_action(message1)), message1,  message1,  message2,
                        message2,  message3,  message3,  message4,  message4 ) ;
              TR_DEBUG1( AXIS_TOOL, BIT_1, 0,
                         "client message %s, unhandled", buffer );
          //    set_message_text (buffer);
          }
          break;
        }
    }
}

void enVisionInitialization ( const char *program_name_local, Widget shell )
{
    SharedMemory::lock shmLock;
    char *option = NULL;
    TR_DEBUG0( AXIS_TOOL,BIT_2,0,"Enter enVisionInitialization");

    // DisplayP = XtDisplay(shell);// 08-26-2004 91722 MEM
    // WindowID = XtWindow (shell);// 08-26-2004 91722 MEM

    delta_click = LoadDoubleClickDefault(DisplayP, program_name_local);

    InitFMHelpServer(EV_FM_TOOL_RPC_EXPRT);

    XtUnmanageChild(main_window);
    idashboard = new evm_dashboard ( main_window, "ltx.bm" ); // 86643
    {
        SharedMemory::lock shmLock;
        idashboard->SetWatermarkFile(EV_CURTP->GetWatermarkFile());
    }
    MotifCommon::SetPrivacyLabel(privacyLabel, false);
    XtManageChild(main_window);
    XtVaSetValues(main_window,
 		  XmNmessageWindow, idashboard->GetWidget(EMV_D_CONTAINER),
		  NULL);

    EV_SetIconTitle(shell, program_name_local, tr_sp->tcid, EV_CURTP->GetProgNumber());

     // set up the icon AxisTool icon
    EV_SetToolXpmIcon( shell, "AxisTool.xpm");

    EV_SetToolTitle( WindowID, DisplayP,
                     program_name_local, tr_sp->tshost,
                     tr_sp->tcid, EV_CURTP->GetProgNumber(),
                     EV_CURTP->GetDisplayableSite());

    initalize_gcm ( DisplayP, WindowID, program_name_local );
    evm_create_xdefault_dialog ( shell, gcm, program_name_local , xdef_changed_cb );
    evm_initialize_xdefault_list ();

    axis_holder = new evm_noname_privacy ( shell ); // 4-8-93
    axis_holder->set_tool_exit_function( exit_tool_really_func );
    axis_holder->set_tool_load_function ( holder_loads_axis );
    axis_holder->set_tool_delo_function ( delete_anon_axis );

    init_matrix(drawingArea); // setup the spreadsheet

    XtAddEventHandler ( shell, NoEventMask, TRUE,  // install client message
       (XtEventHandler)client_message_handler,  NULL  );   // event handling function

    if ( option = XGetDefault( gcm->get_display(), program_name_local, "expressionDisplay" ) ) // 6-7-94 VG
    {
        if ( option[0] == 't' || option[0] == 'T' || option[0] == '1' || option[0] == 'y' || option[0] == 'Y' )  // expression
        {
             Expr::SetDisplayMode(ev_ShowExpr);
             axis_matrix->setExprDisplay( (int)ev_ShowExpr );
             EVM_set_option ( displayMenu, 1 );
        }
        else  // value display
        {
            Expr::SetDisplayMode(ev_ShowValue);
            axis_matrix->setExprDisplay((int)ev_ShowValue );
            EVM_set_option ( displayMenu,0 );
        }

    }else
    {
        Expr::SetDisplayMode(ev_ShowValue);
        axis_matrix->setExprDisplay((int)ev_ShowValue );
        EVM_set_option ( displayMenu, 0);
    }

    commholder = EV_CURTP->GetCommContainer(); // 88214 9/17/04 VG
    if (commholder)
      {
 	if ( xexpr_comm == NULL )
	  {
	    xexpr_comm = commholder->alloc_comm( parent_comm, WindowID, EVC_expr); // 5-12-92 VG
	    if (xexpr_comm) // sets custom data type for custom_data !!!! VG 4-9-91
	      xexpr_comm->set_custom_dtype( EV_PIN_GROUP_EXPR );
	  }
	if ( econ_comm == NULL ) // 9-27-95 VG
	  {
	    econ_comm = commholder->alloc_comm( parent_comm, WindowID, EVC_expr_context );
	  }
	if ( device_comm == NULL ) // 10-14-95 VG
	  {
	    device_comm = commholder->alloc_comm (parent_comm, WindowID, EVC_device );
	  }
	if ( vary_comm == NULL )
	  {
	    vary_comm = commholder->alloc_comm( parent_comm, WindowID, EVC_vary );
	    if (vary_comm) vary_comm->set_custom_dtype (EV_EXPR);
	  }
	// commholder->DumpDebug();
      }

    if ( parent_comm != NULL )
    {
        TR_DEBUG0( AXIS_TOOL, BIT_2, 0, "enter tr_main() EV_Comm object present, do init " );
        parent_comm->set_child_top_wid (WindowID);
        parent_comm->register_child (WindowID);
        parent_comm->notify_parent ( EV_CURSOR_CHANGE );
    }
    if ( parent_comm != NULL )
    {
        BaseSymbol* object_ptr = (BaseSymbol*)parent_comm->get_object_ptr();
        if ( object_ptr != NULL )
        {
	  axis_holder->object_change_comm_own ( object_ptr );
        }
    }
    TR_DEBUG0( AXIS_TOOL,BIT_2,0,"Exit enVisionInitialization()");
}

void xdef_changed_cb( Widget, XtPointer, XtPointer)
{
    TR_DEBUG0( AXIS_TOOL,BIT_2,0,"Enter xdef_changed_cb()");
    axis_matrix->update();
    axis_matrix->draw_list();
    TR_DEBUG0( AXIS_TOOL,BIT_2,0,"End xdef_changed_cb()");
}


void minimum_cleanup()
{
    TR_DEBUG0( AXIS_TOOL,BIT_2,0,"axis_tool: Enter minimum_cleanup()");
    SharedMemory::lock shmLock;
    BaseSymbol *current_obj = axis_holder->get_object();
    if ( current_obj )
        if ( current_obj->AmIRegistered() )
            current_obj->UnRegister (); // unregister object
}

#include <unistd.h>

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

     TR_DEBUG0( AXIS_TOOL,BIT_2,0,"axis_tool: Enter exit_tool_really()");
     static int exit_tool_sema = 0;

    // fprintf(stderr, "exit_tool_really axistool %d\n", (int)DisplayP);

     if (!exit_tool_sema && DisplayP) { // 08-26-2004 91722 MEM

       exit_tool_sema = 1;

       if (main_window) { // 08-26-2004 91722 MEM
           // stop listening client message event handling function
           // we cannot accept incoming messages when we are shutting down.
           XtRemoveEventHandler ( XtParent(main_window), NoEventMask, TRUE,
                                  (XtEventHandler)client_message_handler,  NULL  );

    	   // 104427 10-26-2005 MEM
    	   if (swtest != NULL)
    	   {
    	   	delete swtest;
    		swtest = NULL;
    	   }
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

	 //  SPR155972 8.01.2015 Lidia 
	 if ( parent_comm && parent_comm->get_child_wid())
		 parent_comm->unregister_child( parent_comm->get_child_wid() );  // we are closing this instance of the tool.

	 commholder = EV_CURTP->GetCommContainer(); // 88214 9/17/04 VG
	 if ( commholder )
	   {
               if (parent_comm) {
		 if ( xexpr_comm ) {
			 xexpr_comm->set_parent_comm(0);
			 xexpr_comm->set_parent_wid(parent_comm->get_parent_wid());
		 }
		 if ( econ_comm ) {
			 econ_comm->set_parent_comm(0);
			 econ_comm->set_parent_wid(parent_comm->get_parent_wid());
		 }
		 if ( device_comm ) {
			 device_comm->set_parent_comm(0);
			 device_comm->set_parent_wid(parent_comm->get_parent_wid());
		 }
		 if ( vary_comm ) {
			 vary_comm->set_parent_comm(0);
			 vary_comm->set_parent_wid(parent_comm->get_parent_wid());
		 }
		 if ( xspec_comm ) {
			 xspec_comm->set_parent_comm(0);
			 xspec_comm->set_parent_wid(parent_comm->get_parent_wid());
		 }
               }
	     commholder->dealloc_comm (parent_comm);
	     xexpr_comm = NULL;
	     econ_comm = NULL;
	     device_comm = NULL;
	     vary_comm = NULL;
	     xspec_comm = NULL;
	     parent_comm = NULL;
	     //  commholder->DumpDebug();
	   }

           if (axis_holder) {// 83895 3-10-04 MEM
               BaseSymbol *current_obj = axis_holder->force_get_object();
               if ( current_obj )
                   if ( current_obj->AmIRegistered() )
                       current_obj->UnRegister (); // unregister object
           }

           TR_DEBUG0( AXIS_TOOL,BIT_2,0,"axis_tool: End tool_cleanup()");

           // 83895 3-10-04 MEM
           // 08-26-2004 91722 MEM
           if (axis_holder) delete axis_holder;
           axis_holder = NULL;
           if (axis_matrix ) delete axis_matrix;
           axis_matrix = NULL;
           if (gcm ) delete gcm;
           gcm = NULL;
           if (idashboard) delete idashboard; idashboard = NULL; // 86643
       }

       if (tmp_display) XCloseDisplay(tmp_display);  // close the tmp display.

       // 08-26-2004 91722 MEM
       tmp_display = NULL;
       if (DisplayP) XCloseDisplay(DisplayP);
       DisplayP = NULL;
       tr_cleanup();
     }
 }


void initalize_gcm ( Display *dpy, Window wid, const char * )  // generic gcm initialization
{
   TR_DEBUG0( AXIS_TOOL,BIT_2,0,"axis_tool: Enter initalize_gcm()");

   if ( wid == 0 ) return;
   if ( gcm != NULL ) return;
   // WindowID = wid;// 08-26-2004 91722 MEM
   // DisplayP = dpy;// 08-26-2004 91722 MEM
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
//        gcm->init_color( BLUE_TR, gcm->get_display(), gcm->get_cmap(),
//                         "#B22222", "trIndicator", program_name, GCM_BLACK );
       gcm->init_color( EXPR_DISP_COLOR, gcm->get_display(), gcm->get_cmap(),
                        "#0000FF", "expr", program_name, GCM_BLACK );
//        gcm->init_color( DRAG_COLOR, gcm->get_display(), gcm->get_cmap(),
//                         "#FF0000", "resizeLine", program_name, GCM_BLACK );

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

  TR_DEBUG0( AXIS_TOOL,BIT_2,0,"axis_tool: End initalize_gcm()");
}

void manage_findpingroup( const char *pins )
{
   SharedMemory::lock shmLock;

   // SPR 145836 2013-07-23 MEM I am not wrapping the pin finder creation of the expression as the
   // object_new will be ignored by all of the tools and we don't show in this in the TestTool's browser.
   if (  pin_expr == NULL )
       pin_expr = new(BASE_SHMINFO) Expr();
   pin_expr->Change ( pins );
   pin_finder = enVision_pin_finder( main_window, pin_finder, pin_expr, (XtCallbackProc) findpingroup_callback );
}

void findpingroup_callback(Widget, XtPointer, XtPointer call)
{
    char *pingroup = NULL;
    bgo_frame *selectedBgo = NULL;
    int row = 0 , col = 0;
    SharedMemory::lock shmLock;
    XmSelectionBoxCallbackStruct *acs=(XmSelectionBoxCallbackStruct*)call;

    selectedBgo = axis_matrix->getSelectedBgo();
    if ( selectedBgo )
    {
        row =  axis_matrix->getSelectRow();
        col =  axis_matrix->getSelectCol();
        // if (row != 0) return;
    }
    switch ( acs->reason )
    {
      case XmCR_OK:
      case XmCR_APPLY:
        if ( XmStringGetLtoR(acs->value, XmSTRING_DEFAULT_CHARSET, &pingroup))
        {
            axis_matrix->set_text( row, col, pingroup, 0, 0 );
            XmTextReplace(commandText, (XmTextPosition)0,  // LTXtr05865,LTXtr05866 4-26-96 VG
                          XmTextGetLastPosition( commandText ), pingroup );

            if( pingroup ) XtFree ( pingroup );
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
    axis_matrix->update();
    axis_matrix->draw_list();
}

// void map_categories( Widget selection_dialog, XtPointer, XmAnyCallbackStruct *)
// {
//     SharedMemory::lock shmLock;
//     const EVO_Spec *spec = NULL;
//     EVO_SpecVariance *sv    = NULL;
//     EVO_Variance *local_var = NULL;
//     Widget object_names = NULL;
//     int num, count = 0, i;
//     bgo_frame *selectedBgo  = NULL;
//     int row = -1, col = -1;
//     char buffer[132];
//     char_list_xt *Items = NULL;
//     if ( category_finder )
//     {
//         object_names = XmSelectionBoxGetChild ( selection_dialog, XmDIALOG_LIST );
//         XmListDeleteAllItems ( object_names );
//         selectedBgo = axis_matrix->getSelectedBgo();    // get row,col context variance
//         if ( selectedBgo )
//         {
//             row = axis_matrix->getSelectRow();
//             col = axis_matrix->getSelectCol();
//         }
//         local_var = axis_matrix->get_variance (row);  // get spec pointer if any ...
//         if ( local_var )
//         {
// #if 0
//             sv   = local_var->CastToSpecVariance();
//             spec = sv->GetSpec();  // get ptr to 4gl object
//             if ( spec )    // do the cat deed.
//             {
//                 num   = spec->NumberOfCategories();
//                 Items = new char_list_xt ( 1, OBJECT_NAME_LENGTH );
//                 for ( i=0; i<num; i++ )
//                 {
//                     //  if ( spec->VerifyCategoryExists (i) ) not needed ideally....
//                     if ( spec->GetCategoryName(i) ) // anonymous cats in LS245 !!! 10-19-93 VG
//                     {                               // the "new" way, 3-17-94 VG
//                         sprintf ( buffer, "%s.%s", (char*) spec->GetName(), (char *)spec->GetCategoryName(i) );
//                         Items->set_entry ( count, buffer );
//                         count++;
//                     }
//                 }
//                 Items->sort_list();
//                 XmListAddItems ( object_names, Items->create_string_table(), count, 0 );
//                 delete Items;
//             }
// #endif
//         }
//     }
// }

void found_param(Widget, XtPointer user_data, XtPointer call)
{
    TR_DEBUG0 ( AXIS_TOOL, BIT_22, 0, " found_param()");
    XmSelectionBoxCallbackStruct *acs = ( XmSelectionBoxCallbackStruct *)call;
    char *string = NULL;
    bgo_frame *selectedBgo = NULL;
    int row = -1, col = -1;
    char param[132], junk[122];

    finder = ( spec_finder *) user_data;

    //    if ( XmStringGetLtoR ( acs->value, XmSTRING_DEFAULT_CHARSET, &string )
    //    )
    string = finder->get_spec_value();
    if ( string && *string && strspn(string, " \t") != strlen(string)) // skip if all spaces
    {
        TR_DEBUG1 ( AXIS_TOOL, BIT_22, 0, " found_param() = %s", string);
        sscanf ( string, "%s %s", param, junk );
        selectedBgo = axis_matrix->getSelectedBgo();
        if ( selectedBgo )
        {
            row = axis_matrix->getSelectRow();
            col = axis_matrix->getSelectCol();
        }
        axis_matrix->set_text( row, col, param, 0, 0 );
        XmTextReplace(commandText, (XmTextPosition)0,  // LTXtr05865,LTXtr05866 4-26-96 VG
                      XmTextGetLastPosition( commandText ), param );
        axis_matrix ->update();
        axis_matrix ->draw_list();
    }
    if (string) XtFree ( string );
}

// void found_spec_cat_mask(Widget, XtPointer, XtPointer call)
// {
//     TR_DEBUG0 ( AXIS_TOOL, BIT_22, 0, " found_spec_cat_mask()");
//     XmSelectionBoxCallbackStruct *acs = ( XmSelectionBoxCallbackStruct *)call;
//     char *string = NULL;
//     bgo_frame *selectedBgo = NULL;
//     int row = -1, col = -1;
//     char param[132], junk[122];
//     if ( XmStringGetLtoR ( acs->value, XmSTRING_DEFAULT_CHARSET, &string ) )
//     {
//         TR_DEBUG1 ( AXIS_TOOL, BIT_22, 0, " found_spec() = %s", string);
//         sscanf ( string, "%s %s", param, junk );
//         selectedBgo = axis_matrix->getSelectedBgo();
//         if ( selectedBgo )
//         {
//             row = axis_matrix->getSelectRow();
//             col = axis_matrix->getSelectCol();
//         }
//         axis_matrix->set_text( row, col, param, 0, 0 );
//         axis_matrix ->update();
//         axis_matrix ->draw_list();
//         if (string) XtFree ( string );
//     }
// }

void found_context(Widget, XtPointer, XtPointer call)
{
    TR_DEBUG0 ( AXIS_TOOL, BIT_22, 0, "found_context()");
    XmSelectionBoxCallbackStruct *acs = ( XmSelectionBoxCallbackStruct *)call;
    char *string = NULL;
    bgo_frame *selectedBgo = NULL;
    int row = -1, col = -1;

    if ( XmStringGetLtoR ( acs->value, XmSTRING_DEFAULT_CHARSET, &string ) )
    {
        selectedBgo = axis_matrix->getSelectedBgo();
        if ( selectedBgo )
        {
            row = axis_matrix->getSelectRow();
            col = axis_matrix->getSelectCol();
        }
        axis_matrix->set_text( row, col, string, 0, 0 );
        XmTextReplace(commandText, (XmTextPosition)0,  // LTXtr05865,LTXtr05866 4-26-96 VG
                      XmTextGetLastPosition( commandText ), string );
        axis_matrix ->update();
        axis_matrix ->draw_list();
        if (string) XtFree ( string );
    }
}

void manage_findparam(Expr * expr)  // in enVisionInit.cxx
{
   if ( finder == NULL )  //SPR 84131
    finder = new spec_finder;
    finder->manage (main_window, expr, (XtCallbackProc)found_param);
}

void manage_findcontext()  // in enVisionInit.cxx 9-18-95 VG
{
   TR_DEBUG0 ( AXIS_TOOL, BIT_10, 0, " manage_findcontext ()" );
   context_finder = enVision_object_list ( context_finder, main_window,
       EV_EXPR_CONTEXT, (XtCallbackProc)found_context, "Expression Context",
        "ExpContext_enVisionObjectDialog" ); // 88916
}

void found_filter(Widget, XtPointer, XtPointer call)
{
    TR_DEBUG0 ( AXIS_TOOL, BIT_22, 0, "found_philter()");
    XmSelectionBoxCallbackStruct *acs = ( XmSelectionBoxCallbackStruct *)call;
    char *string = NULL;
    bgo_frame *selectedBgo = NULL;
    int row = -1, col = -1;
    if ( XmStringGetLtoR ( acs->value, XmSTRING_DEFAULT_CHARSET, &string ) )
    {
        selectedBgo = axis_matrix->getSelectedBgo();
        if ( selectedBgo )
        {
            row = axis_matrix->getSelectRow();
            col = axis_matrix->getSelectCol();
        }
        axis_matrix->set_text( row, col, string, 0, 0 );
        XmTextReplace(commandText, (XmTextPosition)0,  // LTXtr05865,LTXtr05866 4-26-96 VG
                      XmTextGetLastPosition( commandText ), string );
        axis_matrix ->update();
        axis_matrix ->draw_list();
        if (string) XtFree ( string );
    }
}

#ifndef TESTPROG_TRIL_HXX
#endif

void map_filter( Widget selection_dialog, XtPointer, XmAnyCallbackStruct *) // 10-3-94 VG
{
    SharedMemory::lock shmLock;      // with email assist from M.E.D.
    Widget object_names = NULL;
    int num = 0, count = 0, i = 0;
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
   TR_DEBUG0 ( AXIS_TOOL, BIT_10, 0, " manage_findfilter()" );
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

// void manage_findspec()  // in enVisionInit.cxx
// {
//    TR_DEBUG0 ( AXIS_TOOL, BIT_10, 0, " manage_findspec()" );
//    spec_finder = enVision_object_list (  spec_finder, main_window,
//         EV_SPEC, (XtCallbackProc)found_spec_cat_mask, "Specs" );
// }
//
// void manage_findcategory()  // in enVisionInit.cxx
// {
//    TR_DEBUG0 ( AXIS_TOOL, BIT_10, 0, " manage_findcategory ()" );
//    if ( category_finder == NULL ) // create selection box if not initialized, otherwise just show it.
//    {
//       category_finder = XmCreateSelectionDialog( main_window, "categoryFinderBox", NULL, 0 );  // create selection dialog
//       XtAddCallback ( category_finder, XmNokCallback, (XtCallbackProc)found_spec_cat_mask, NULL );
//       XtAddCallback ( category_finder, XmNmapCallback, (XtCallbackProc) map_categories, NULL );
//       XtUnmanageChild ( XmSelectionBoxGetChild (  category_finder, XmDIALOG_SELECTION_LABEL ));  // dump these, we dont
//       XtUnmanageChild ( XmSelectionBoxGetChild (  category_finder, XmDIALOG_TEXT ));  // dump these, we dont
//       XtUnmanageChild ( XmSelectionBoxGetChild (  category_finder, XmDIALOG_HELP_BUTTON ));  // dump these, we dont
//       XtUnmanageChild ( XmSelectionBoxGetChild (  category_finder, XmDIALOG_APPLY_BUTTON )); // want to look at them!
//    }
//    if ( XtIsManaged(category_finder) ) // may have been up already, re-map it.
//        XtCallCallbacks (  category_finder,  XmNmapCallback, NULL );
//    show_dialog ( category_finder );  // make the selection dialog box show up.
// }
//
// void manage_findmask()  // in enVisionInit.cxx
// {
//    TR_DEBUG0 ( AXIS_TOOL, BIT_10, 0, " manage_findmask()" );
//    mask_finder = enVision_object_list (  mask_finder, main_window,
//       EV_MASK, (XtCallbackProc)found_spec_cat_mask, "Specs" );
// }


void ChangeSiteID( ev_SiteNumber newID )
{
    EV_SetToolTitle( WindowID, DisplayP,  program_name, tr_sp->tshost,
                     tr_sp->tcid, EV_CURTP->GetProgNumber(), newID );
    siteNumber = newID; // redundent if called from siteChangeCB
    axis_matrix->set_site_num ( siteNumber );
    axis_matrix ->update();
    axis_matrix ->draw_list();
}

void siteChangeCB( Widget parent, XtPointer, XtPointer)
{
    siteNumber = (ev_SiteNumber)enVision_get_site(parent);
    ChangeSiteID( siteNumber );
}

