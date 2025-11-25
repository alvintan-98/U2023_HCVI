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
//

#include <tool_globals.hxx>
#include <DoubleClick.hxx>
#include <evm_dashboard.hxx>   //86643 the dashboard/status bar assembly
#include <tool_swto.hxx>
#include "PrivacyEnum.h"

extern SwMarginObject * swtest;

extern const char *program_name;
extern Time delta_click;

static Expr *pin_expr = NULL;
static Widget pin_finder = NULL;
static char *overlay_object_name = NULL; // for object overlay 9/9/04 VG
EV_Comm_Container *commholder =NULL; // 88214 9/21/04 VG

Gcm *gcm = NULL;
evm_noname_privacy *object_holder = NULL;
EV_Comm *parent_comm = NULL;
EV_Comm *plot_view_comm = NULL;
EV_Comm *expr_comm = NULL;
EV_Comm *spec_comm = NULL;
EV_Comm *axis_comm = NULL;
EV_Comm *plot_comm = NULL;  // 10-4-95 VG
EV_Comm *device_comm = NULL;  // 10-14-95 VG
EV_Comm *econ_comm = NULL;  // 10-14-95 VG
EV_Comm *test_comm = NULL; // 10-20-95 VG
EV_Comm *etest_comm = NULL;
ev_ExprDisplayMode ExprMode = ev_ShowValue;
ev_SiteNumber siteNumber = 1;
Pixmap ltx_bm_pixmap = None;
margin_frame *margin_matrix = NULL; // this is the main guy for the display
Pixmap anonymous_axis_pixmap, anonymous_plot_pixmap,
        anonymous_null_pixmap, anonymous_econ_pixmap;
evm_dashboard *idashboard = NULL; // 86643

void findpingroup_callback1(Widget, XtPointer, XtPointer);
Widget evm_create_xdefault_dialog ( Widget, Gcm *, const char*, XtCallbackProc );
void evm_add_xdefault_resource ( base_program_resource_object *app_resource );
void evm_initialize_xdefault_list ();
void evm_destroy_xdefault_dialog ();
void xdef_changed_cb( Widget, XtPointer, XtPointer);
void initalize_gcm ( Display *, Window, const char * );
void exit_tool_really(int sig = 0);
void init_matrix(Widget); // callbacks.cxx: setup the matrix
void set_message_text ( const char* );
void set_motif_text (  Widget, const char* );
void establish_context ( char *new_name );
void holder_loads_axis ( BaseSymbol *basesymbol_ptr );  // in axis_support.cxx,  5-9-95 VG
void got_plot_object( Widget, XtPointer, XmSelectionBoxCallbackStruct *callback_data );
void ChangeSiteID( ev_SiteNumber );
void tool_sig_handler(int sig, int code=0, sigcontext *scp=0, char *addr=0);
void setup_graph_button_bitmap();
void invoke_plot_view();
extern void commandTextField_callback1(Widget w, XtPointer client, XtPointer call);
int show_tracking = HIDE_TRACKING;
extern void take_down_pcd ();
int execute_plot_interlock=True;
void got_axis ( Widget, XtPointer, XmSelectionBoxCallbackStruct * );
void got_tracking ( Widget, XtPointer, XmSelectionBoxCallbackStruct * );
extern Boolean enVision_site_locked();
void ev_usage();
void delete_anon_object();
void setup_tool_buttons ( UNO_Margin *margin, bool oldObject = false );  // 10-20-95 VG



/////  stubs
void holder_loads_margin ( BaseSymbol *basesymbol_ptr );
void find_search() { ; }
void take_down_pcd () {; }
void autogen_axis() { ; }
void client_message_handler( Widget, XtPointer, XEvent *event );

void exit_tool_really_func()
{
    exit_tool_really();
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

void set_message_text ( const char* string ) // 8-4-93 VG
{
  if (idashboard)
    idashboard->SetMessage ( string );
}

void AlertStatus (const char* string ) //86643 5/12/2004 VG
{
  if (idashboard)
    idashboard->SetAlertMessage ( string );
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
            TR_DEBUG1 ( AXIS_TOOL, BIT_0, 0, "PlotDataTool option -shmptr : EV_Comm = %s", argv[arg_count]);
            EV_CommPtr ss ( argv[arg_count] );  // contruct a shmptr from input
            parent_comm = ss.dref();
            TR_DEBUG1 ( AXIS_TOOL, BIT_0, 0, "plotDataTool  -shmptr, parent_comm = 0x%X", parent_comm );
         }
      }
   }
}

void init_matrix(Widget drawingArea)
{
    Dimension width, height;
    const char *icon_file = NULL;
    const char *anon_axis_file = NULL, *anon_plot_file = NULL, *anon_null_file = NULL,*anon_econ_file = NULL;
    Pixel bg = 0, fg = 1;  // 4-30-93 VG

    TR_DEBUG0 ( AXIS_TOOL, BIT_4, 0, "init_matrix ENTER");
    XtVaGetValues ( drawingArea, XmNbackground, &bg, XmNforeground, &fg, NULL ); // get bg color for pixmaps

    anon_axis_file = tr_find_file( getenv("BITMAP_PATH"), "anonAxis.bm" );
    anon_plot_file = tr_find_file( getenv("BITMAP_PATH"), "anonPlot.bm" );
    anon_null_file = tr_find_file( getenv("BITMAP_PATH"), "anonNull.bm" );
    anon_econ_file = tr_find_file( getenv("BITMAP_PATH"), "anonContext.bm" );
    if ( anon_axis_file ) anonymous_axis_pixmap = XmGetPixmap ( XtScreen (drawingArea), (char*)anon_axis_file, fg, bg );
    if ( anon_plot_file ) anonymous_plot_pixmap = XmGetPixmap ( XtScreen (drawingArea), (char*)anon_plot_file, fg, bg );
    if ( anon_null_file ) anonymous_null_pixmap = XmGetPixmap ( XtScreen (drawingArea), (char*)anon_null_file, fg, bg );
    if ( anon_econ_file ) anonymous_econ_pixmap = XmGetPixmap ( XtScreen (drawingArea), (char*)anon_econ_file, fg, bg );


    XtVaGetValues ( drawingArea, XmNheight, &height, XmNwidth, &width, NULL );
    margin_matrix = new margin_frame(gcm, plotDrawingArea, plotVScrollBar, plotHScrollBar, commandText );
    margin_matrix->setWindowExtents( width, height );
    margin_matrix->setExprDisplay ( ( int)ExprMode );
    Expr::SetDisplayMode(ExprMode);
    margin_matrix->setup_icons ( anonymous_axis_pixmap, anonymous_plot_pixmap, anonymous_null_pixmap, anonymous_econ_pixmap );  // 10-6-95 VG
    margin_matrix->update();
    margin_matrix->draw_list();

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
              TR_DEBUG1 ( AXIS_TOOL, BIT_18, 0, "specTool client message EV_DISPLAY_SITE_CHANGE (%d)",
                          EV_CURTP->GetDisplayableSite() );

	      if(enVision_site_locked()) break;	// ignore if we're locked
              ChangeSiteID( EV_CURTP->GetDisplayableSite() );
              margin_matrix->update();
              margin_matrix->draw_list();
          }
          break;
          case EV_CURSOR_CHANGE:
            reset_tool_cursor();
            break;
          case  EV_GLOBAL_REFRESH :
            // in order to maintain axis_holder->object_ptr and registering object,
            // force get object
            object_holder->object_change_comm_own(object_holder->force_get_object());
            reset_tool_cursor();
          break;
          case  EV_RENAME :
            margin_matrix->configure_object_matrix();  // it is suspected the object has changed, re-layout the matrix
	    margin_matrix->simpleConnect();
            margin_matrix->draw_list();
          break;

	  case EV_DISCONNECT : // object about 2be overlayed, pull the ejection handle  9/9/04 VG
	    if (message2 == EV_BEGIN_ACTIONS)
	      {
		if (object_holder->get_object())
		  {
		    char *oname = XmTextGetString ( objNameText ); // get name out of tool, the object
		    set_message_text ( "Overlaying object, it will be reloaded upon completion." );
		    if ( oname ) overlay_object_name = strdup(oname); // save name for reload
		    object_holder->clear_object_reference(); // 8-5-94 VG
		    set_watch_cursor();
		    margin_matrix->set_margin_ptr ( NULL );  // gets semaphore blockage in here
		    margin_matrix->update();
		    margin_matrix->draw_list();
		    setup_tool_buttons (NULL);  // 10-20-95 VG
		    if (oname) XtFree((char*)oname );
		  }
 	      }
	    else  if (message2 == EV_END_ACTIONS ) // suppose to reanimate object zapped via overlay
	      {
 		if ( overlay_object_name != NULL )
		  {
		    BaseSymbol *temp_mg = NULL;
		    SharedMemory::lock shmLock;
		    temp_mg = TR_FindSymbol ( overlay_object_name );
		    if ( temp_mg )
		      object_holder->object_change_comm_own ( temp_mg );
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
		  BaseSymbol *new_obj = (BaseSymbol*)parent_comm->get_object_ptr();   // get data pointer  10-4-93 VG
		  TR_DEBUG1 ( AXIS_TOOL, BIT_1, 0,
			      "client_message_handler() parent_comm entry object = 0x%X", new_obj );
		  if ( new_obj )
		    {
		      object_holder->object_change_comm_own ( new_obj );
		    }
		  else  TR_DEBUG0 ( AXIS_TOOL, BIT_1, 0,
				    "client_message_handler() no object in parent_comm" );
                  
		  // change cursor back to original
		  parent_comm->notify_parent(EV_CURSOR_CHANGE);
		}
            }
            break;
	case EV_TP_DELETE:  // obselete
          case EV_QUIT: // SHUTDOWN TOOL from comm object
            exit_tool_really();

            break;
          case EV_QUEUED_EVENTS:
              margin_matrix->configure_object_matrix();  // it is suspected the object has changed, re-layout the matrix
	      margin_matrix->simpleConnect();
	      margin_matrix->draw_list();
	      //   set_message_text ( "EV_QUEUED_EVENTS Client Message" );  // 8-4-93 VG
              break;
           case EV_EXPR_ATTR_CHANGE :
             margin_matrix->simpleConnect();
             margin_matrix->draw_list();
	     // set_message_text ( "EV_EXPR_ATTR_CHANGE  Client Message" );  // 8-4-93 VG
             break;
          case  EV_INTERTOOL :
	    if ( message2 == EV_CHANGE ) {
	       XtVaSetValues ( completionScrollBar, XmNsliderSize, message3, NULL);
	    }
            break;

          case EV_TEST_PROG:  // update break/trace buttons
          {
             switch(message2)
             {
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

             }

          }
          break;
          default :
          {
              char buffer[234];
              sprintf ( buffer, "%s %d(0x%X), %d(0x%X), %d(0x%X), %d(0x%X)",
                        EV_NS(EV_Name_ev_action(message1)), message1,  message1,  message2,
                        message2,  message3,  message3,  message4,  message4 ) ;
              TR_DEBUG1( AXIS_TOOL, BIT_1, 0,
                         "client message %s, unhandled", buffer );
	      //        set_message_text (buffer);
          }
          break;
        }
    }
}

void enVisionInitialization ( const char *program_name_local, Widget shell )
{
    SharedMemory::lock shmLock;

    TR_DEBUG0( AXIS_TOOL,BIT_2,0,"Enter enVisionInitialization");

    //DisplayP = XtDisplay(shell); // 08-26-2004 91722 MEM
    //WindowID = XtWindow (shell); // 08-26-2004 91722 MEM

    InitFMHelpServer(EV_FM_TOOL_RPC_EXPRT);

    delta_click = LoadDoubleClickDefault(DisplayP, program_name_local);

    EV_SetIconTitle(shell, program_name_local, tr_sp->tcid, EV_CURTP->GetProgNumber());

    // set up the icon MarginTool icon
    EV_SetToolXpmIcon( shell, "MarginTool.xpm");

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
      XtVaSetValues(eticButton, XmNlabelString, tmp0, NULL);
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
    object_holder->set_tool_load_function ( holder_loads_margin );
    object_holder->set_tool_delo_function( delete_anon_object );

    init_matrix(plotDrawingArea); // setup the spreadsheet

    XtAddEventHandler ( shell, NoEventMask, TRUE,  // install client message
       (XtEventHandler)client_message_handler,  NULL  );   // event handling function

    if ( parent_comm != NULL )
    {
        TR_DEBUG0( AXIS_TOOL, BIT_2, 0, "enter tr_main() EV_Comm object present, do init " );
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

    // plot view tool
    commholder = EV_CURTP->GetCommContainer();
    if (commholder)
      {
	plot_view_comm = commholder->alloc_comm(parent_comm, WindowID, EVC_plot_view2d );
	if (plot_view_comm)
	  {
	    plot_view_comm->set_object_type (EV_PLOT);
	    plot_view_comm->set_parent_top_wid (WindowID);
	  }
	plot_comm = commholder->alloc_comm  (parent_comm, WindowID, EVC_plot_data ); // 10-4-95 VG
	expr_comm = commholder->alloc_comm(parent_comm, WindowID, EVC_expr );
	axis_comm = commholder->alloc_comm (parent_comm, WindowID, EVC_axis );
	device_comm = commholder->alloc_comm(parent_comm, WindowID, EVC_device );
	econ_comm = commholder->alloc_comm (parent_comm, WindowID, EVC_expr_context );
	if (EV_CURTP->getSessionType() ==  EVX_UNISON_SESSION_TYPE )
	  test_comm = commholder->alloc_comm(parent_comm, WindowID, EVC_ide );
	else
	  test_comm = commholder->alloc_comm(parent_comm, WindowID, EVC_test );
	etest_comm = commholder->alloc_comm (parent_comm, WindowID, EVC_etest );
      }
    TR_DEBUG0( AXIS_TOOL,BIT_2,0,"Exit enVisionInitialization()");
}

void xdef_changed_cb( Widget, XtPointer, XtPointer)
{
    TR_DEBUG0( AXIS_TOOL,BIT_2,0,"Enter xdef_changed_cb()");
    margin_matrix->update();
    margin_matrix->draw_list();
    TR_DEBUG0( AXIS_TOOL,BIT_2,0,"End xdef_changed_cb()");
}


void minimum_cleanup()
{
    TR_DEBUG0( AXIS_TOOL,BIT_2,0,"axis_tool: Enter minimum_cleanup()");
    SharedMemory::lock shmLock;
    BaseSymbol *current_obj = object_holder->get_object();
    if ( current_obj )
        if ( current_obj->AmIRegistered() )
            current_obj->UnRegister (); // unregister object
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

   //fprintf(stderr, "exit_tool_really marginTool %d and %d\n",
   //             (int)DisplayP, (int)WindowID);

    TR_DEBUG0( AXIS_TOOL,BIT_2,0,"axis_tool: Enter exit_tool_really()");
    static int exit_tool_sema = 0;
    
    if (!exit_tool_sema && DisplayP) {// 08-26-2004 91722 MEM
      exit_tool_sema = 1;
      if (swtest != NULL) // 104427 10-26-2005 MEM
      {
          delete swtest;
          swtest = NULL;
      }

      if (main_window) { // 83895 3-10-04 MEM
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

              if (object_holder) { // 08-26-2004 91722 MEM
                  BaseSymbol *current_obj = object_holder->force_get_object();
                  if ( current_obj )
                    if ( current_obj->AmIRegistered() )
                  current_obj->UnRegister (); // unregister object
              }

	      //  SPR155972 8.01.2015 Lidia
              if ( parent_comm && parent_comm->get_child_wid())
		parent_comm->unregister_child( parent_comm->get_child_wid() );  // stopping this instance of the tool

	      commholder = EV_CURTP->GetCommContainer();
	      if (commholder)
		{
                     if (parent_comm) {
			  if ( plot_comm ) {
				  plot_comm->set_parent_comm(0);
				  plot_comm->set_parent_wid(parent_comm->get_parent_wid());
			  }
			  if ( plot_view_comm ) {
				  plot_view_comm->set_parent_comm(0);
				  plot_view_comm->set_parent_wid(parent_comm->get_parent_wid());
			  }
			  if ( expr_comm ) {
				  expr_comm->set_parent_comm(0);
				  expr_comm->set_parent_wid(parent_comm->get_parent_wid());
			  }
			  if ( spec_comm ) {
				  spec_comm->set_parent_comm(0);
				  spec_comm->set_parent_wid(parent_comm->get_parent_wid());
			  }
			  if ( axis_comm ) {
				  axis_comm->set_parent_comm(0);
				  axis_comm->set_parent_wid(parent_comm->get_parent_wid());
			  }
			  if ( device_comm ) {
				  device_comm->set_parent_comm(0);
				  device_comm->set_parent_wid(parent_comm->get_parent_wid());
			  }
			  if ( econ_comm ) {
				  econ_comm->set_parent_comm(0);
				  econ_comm->set_parent_wid(parent_comm->get_parent_wid());
			  }
			  if ( test_comm ) {
				  test_comm->set_parent_comm(0);
				  test_comm->set_parent_wid(parent_comm->get_parent_wid());
			  }
			  if ( etest_comm ) {
				  etest_comm->set_parent_comm(0);
				  etest_comm->set_parent_wid(parent_comm->get_parent_wid());
			  }
                     }
		  commholder->dealloc_comm(parent_comm);

		  plot_comm= NULL;
		  plot_view_comm= NULL;
		  expr_comm= NULL;
		  spec_comm= NULL;
		  axis_comm= NULL;
		  device_comm= NULL;
		  econ_comm= NULL;
		  test_comm= NULL;
		  etest_comm= NULL;
		  parent_comm= NULL;
		}

            TR_DEBUG0( AXIS_TOOL,BIT_2,0,"axis_tool: End tool_cleanup()");
            if ( ltx_bm_pixmap != None ) XmDestroyPixmap ( XtScreen(main_window), ltx_bm_pixmap );
            if ( anonymous_axis_pixmap != None ) XmDestroyPixmap ( XtScreen(main_window), anonymous_axis_pixmap );
            if ( anonymous_plot_pixmap != None ) XmDestroyPixmap ( XtScreen(main_window), anonymous_plot_pixmap );
            if ( anonymous_null_pixmap != None ) XmDestroyPixmap ( XtScreen(main_window), anonymous_null_pixmap );
            if ( anonymous_econ_pixmap != None ) XmDestroyPixmap ( XtScreen(main_window), anonymous_econ_pixmap );
            ltx_bm_pixmap = None;
            anonymous_axis_pixmap = None;
            anonymous_plot_pixmap = None;
            anonymous_econ_pixmap = None;
            anonymous_null_pixmap = None;
      }
       	if (idashboard) delete idashboard; idashboard = NULL; // 86643
        if (object_holder) { delete object_holder; object_holder = NULL; }
        if (margin_matrix) { delete margin_matrix; margin_matrix = NULL; }
        if (gcm) { delete gcm; gcm = NULL; }

        if (tmp_display) XCloseDisplay(tmp_display);  // close the tmp display.
        // 08-26-2004 91722 MEM
        tmp_display = NULL;
        if (DisplayP) XCloseDisplay(DisplayP);
        DisplayP = NULL;
        tr_cleanup();
    }
    exit(0);
}

void initalize_gcm ( Display *dpy, Window wid, const char *  /* program_string */ )  // generic gcm initialization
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
       else  gcm->mono_init();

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
                        "#B22222", "trackingIndicator", program_name, GCM_BLACK );
       gcm->init_color( EXPR_DISP_COLOR, gcm->get_display(), gcm->get_cmap(),
                        "#0000FF", "expr", program_name, GCM_BLACK );
       gcm->init_color( DRAG_COLOR, gcm->get_display(), gcm->get_cmap(),
                        "#FF1111", "toggleColor", program_name, GCM_BLACK );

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

    selectedBgo = margin_matrix->getSelectedBgo();
    if ( selectedBgo )
    {
        row =  margin_matrix->getSelectRow();
        col =  margin_matrix->getSelectCol();
        // if (row != 0) return;
    }
    switch ( acs->reason )
    {
      case XmCR_OK:
      case XmCR_APPLY:
        if ( XmStringGetLtoR(acs->value, XmSTRING_DEFAULT_CHARSET, &pingroup))
        {
            margin_matrix->set_text( row, col, pingroup, 0, 0 );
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
    margin_matrix->update();
    margin_matrix->draw_list();
}

void ChangeSiteID( ev_SiteNumber newID )
{
#ifdef NEVER
    EV_SetToolTitle( WindowID, DisplayP,  program_name, tr_sp->tshost,
                     tr_sp->tcid, EV_CURTP->GetProgNumber(), newID );
#endif
    siteNumber = newID; // redundent if called from siteChangeCB
    margin_matrix->set_site_num ( siteNumber );
    margin_matrix ->update();
    margin_matrix ->draw_list();
}

void siteChangeCB( Widget parent, XtPointer, XtPointer)
{
    siteNumber = (ev_SiteNumber)enVision_get_site(parent);
    ChangeSiteID( siteNumber );
}

void autogen_margin() // when you dont have one and you need one... 5-25-95 VG
{
    TR_DEBUG0 ( AXIS_TOOL, BIT_9, 0, "autogen_margin" );
    SharedMemory::lock shmLock;
    // force get object in order to signify that a new margin is created
    if ( object_holder->force_get_object() == NULL )
    {
      EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // MEM 146032 01-15-2013 Tell who ever is listening to stop listening
      EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 02-25-2013 So no other messages are sent
      XFlush(gcm->get_display());            // now flush that message out quickly
                                             //
        UNO_Margin *margin = new(BASE_SHMINFO) UNO_Margin();
        EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 02-25-2013 So no other messages are sent
        EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// MEM 146032 01-15-2013 Tell who ever is listening to START listening
                                                           // Note that we're sort of hacking this but, we want the flow tool
                                                           // to reread the subflow when this message is recieved
        XFlush(gcm->get_display());            // now flush that message out quickly

        object_holder->object_change_tool_own ( (BaseSymbol *)margin );
    }
}

void establish_margin_context ( char *new_name )
{
    SharedMemory::lock shmLock;
    TR_DEBUG1 ( AXIS_TOOL, BIT_9, 0, "establish_margin_context(%s)", new_name );
    UNO_Margin *margin = NULL;

    if ( margin = (UNO_Margin*) TR_FindSymbol ( new_name, EV_MARGIN ) )
        object_holder->object_change_tool_own ( (BaseSymbol *)margin );
    else // name dont exist
    {
      EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // MEM 146032 01-15-2013 Tell who ever is listening to stop listening
      EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 02-25-2013 So no other messages are sent
      XFlush(gcm->get_display());            // now flush that message out quickly
                                             //
        margin = new(BASE_SHMINFO)  UNO_Margin ( new_name );
        EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 02-25-2013 So no other messages are sent
        EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// MEM 146032 01-15-2013 Tell who ever is listening to START listening
                                                           // Note that we're sort of hacking this but, we want the flow tool
                                                           // to reread the subflow when this message is recieved
        XFlush(gcm->get_display());            // now flush that message out quickly

        object_holder->object_change_tool_own ( (BaseSymbol *)margin );
    }
}

// callback for object finder dialog box defined in ev_motif_common.hxx
void got_margin_object( Widget, XtPointer, XmSelectionBoxCallbackStruct *callback_data )
{
    SharedMemory::lock shmLock;     // get semaphore
    char *string = NULL;
    char buffer[1024];
    XmStringGetLtoR ( callback_data->value, XmSTRING_DEFAULT_CHARSET, &string );
    set_watch_cursor();

    // Must set this before calling is_object_accessible later on
    // since this establishes the object_holder data correctly
    establish_margin_context ( string );

    if (object_holder->is_object_accessible())
    {
        set_motif_text ( objNameText, string );
        sprintf ( buffer, "Loaded UNO_Margin object %s", EV_NS(string) );
    }
    else
        sprintf ( buffer, "Object is set to private and is not viewable: %s", EV_NS(string) );

    reset_tool_cursor ();
    set_message_text (buffer );
    XtFree ( string );
}


int EnumToIndex ( EVm_MarginMode mode )
{
    switch (mode)
    {
        case EVm_Normal:        return 0;
        case EVm_Scan:          return 1;
        case EVm_MMInvalid:
        default:                return 0;
    }
}

int EnumToIndex ( EVm_MarginTest test )
{
    switch (test)
    {
        case EVm_UseEtic:               return 0;
        //case EVm_UseTestMethod:         return 1; // not used, 2003-08-07 jhj
        case EVm_UseTest:               return 1;
        case EVm_MTInvalid:
        default:                return 0;
    }
}

int EnumToIndex ( evS_search_types stype )
{
    switch (stype)
    {
        case EVS_BINARY_SEARCH:         return 0;
        case EVS_LINEAR_SEARCH:         return 1;
        case EVS_BIN_LIN_SEARCH:        return 2;
        case EVS_LIN_LIN_SEARCH:        return 3;
        case EVS_USER_DEFINED:
        case EVS_USE_PREVIOUS:
        default:                        return -1;
    }
}

void setup_tool_buttons ( UNO_Margin *basesymbol_ptr, bool oldObject )  // 10-20-95 VG
{
    UNO_Margin *margin = NULL;
    // need to establish if we are populating based on the old object ptr or a new one coming in
    if (oldObject)
      margin = (object_holder->is_old_object_accessible() ? basesymbol_ptr : nullptr);
    else
      margin = (object_holder->is_object_accessible() ? basesymbol_ptr : nullptr);

    // Even if we set margin to nullptr, we still want to display the Base Symbol name while not displaying the data
    std::string marginName = (basesymbol_ptr != NULL && basesymbol_ptr->GetName() != NULL ? basesymbol_ptr->GetName() : "");

    if ( margin == NULL )
    {
        set_motif_text ( objNameText, marginName.c_str());
        margin_matrix->setScrollRow(0);
        margin_matrix->setScrollCol(0);
        EVM_position_scrollbar ( margin_matrix->getVsb(), 0, False );
        EVM_position_scrollbar ( margin_matrix->getHsb(), 0, False );
        margin_matrix->set_margin_ptr( NULL );
        EVM_set_option ( modeMenu, 0 );
        EVM_set_option ( testMenu, 0);
        EVM_set_option ( searchMenu, 0);
        XtSetSensitive ( searchMenu, True ); // 78753 01-19-2004 MEM
        set_motif_text ( testText, NULL );
        set_motif_text ( axisText, NULL );
        set_motif_text ( commandText, NULL );
        XmToggleButtonSetState ( groupButton, False, False );
        margin_matrix->update();
        margin_matrix->draw_list();
        if (basesymbol_ptr)
        {
            auto privacy = basesymbol_ptr->GetDerivedPrivacy();
            std::string status = "";
            if (privacy == stgcore::Privacy::Private)
                status = "Object is set to Private and is not viewable";
            set_message_text (status.c_str());
            MotifCommon::SetPrivacyLabel(privacyLabel, privacy == stgcore::Privacy::Private);
        }
        else
        {
            set_message_text ("");
            MotifCommon::SetPrivacyLabel(privacyLabel, false);
        }
    }
    else
    {
        SharedMemory::lock shmLock;
        BaseSymbol *name_obj = NULL;

        margin_matrix->set_margin_ptr( margin );
        set_motif_text ( objNameText, marginName.c_str() );
        EVM_set_option ( modeMenu, EnumToIndex ( margin->GetMarginMode() ));
        // 78753 01-19-2004 MEM searchMenu greyed out if in EVm_Scan mode.
        XtSetSensitive ( searchMenu, margin->GetMarginMode() !=  EVm_Scan );
        EVM_set_option ( testMenu, EnumToIndex ( margin->GetMarginTest() ));
        EVM_set_option ( searchMenu, EnumToIndex ( margin->GetSearchType() ));
        name_obj = margin->GetTestGroup();
        if ( name_obj ) set_motif_text ( testText,  name_obj->GetDisplayName() );
          else set_motif_text ( testText, NULL );
        name_obj = margin->GetIndependent();
        if ( name_obj ) set_motif_text ( axisText,  name_obj->GetName() );
          else set_motif_text ( axisText, NULL );
        name_obj = margin->GetPerColumnMF();
        EVm_MarginStatus ms1 = margin->GetStatus ();
        XmToggleButtonSetState ( groupButton, (EVm_IndividualPins & ms1) ? True : False, False );
        set_motif_text ( commandText, NULL );
        margin_matrix->configure_object_matrix();
        margin_matrix->update();
        margin_matrix->draw_list();
        MotifCommon::SetPrivacyLabel(privacyLabel, margin->GetDerivedPrivacy() == stgcore::Privacy::Private);
        set_message_text ("");
    }
}

void holder_loads_margin ( BaseSymbol *basesymbol_ptr )
{
    char *names = NULL;
    BaseSymbol *current_obj = object_holder->force_get_old_object();
    TR_DEBUG2 ( AXIS_TOOL, BIT_9, 0, "holder_loads_margin ( 0x%X ) oldie = 0x%X", basesymbol_ptr, current_obj );
    if ( current_obj == basesymbol_ptr ) // same object, just freshen up a bit
    {
        setup_tool_buttons ( (UNO_Margin *)current_obj, true );
        return;
    }
    if ( current_obj )
    {
        SharedMemory::lock shmLock;
        TR_DEBUG2 ( AXIS_TOOL, BIT_9, 0, "holder_loads_margin ( 0x%X ) old obj = 0x%X",
                    basesymbol_ptr, current_obj );
        if ( current_obj->AmIRegistered() )
            current_obj->UnRegister (); // unregister object
    }
    //  margin_matrix->setAppSelect( -2, -2 ); // clear_all_selections(); // in services.cxx do we need to ??
    set_motif_text( commandText, NULL );
    if ( basesymbol_ptr == NULL )  // no context, clear everything
    {
        TR_DEBUG2 ( AXIS_TOOL, BIT_9, 0, "holder_loads_margin  ( 0x%X ) current_obj = 0x%X, clearing context",
                  basesymbol_ptr, current_obj );
        current_obj = NULL;
        setup_tool_buttons ( NULL );
    }
    else // new context
    {
        SharedMemory::lock shmLock;
        UNO_Margin *margin = ( UNO_Margin* )basesymbol_ptr;
        TR_DEBUG2 ( AXIS_TOOL, BIT_9, 0,
                    "holder_loads_margin  ( 0x%X ) current_obj = 0x%X, loading context", basesymbol_ptr, margin );
        margin->Register();  // register object
        margin_matrix->setScrollRow(0);
        margin_matrix->setScrollCol(0);
        EVM_position_scrollbar ( margin_matrix->getVsb(), 0, False );
        EVM_position_scrollbar ( margin_matrix->getHsb(), 0, False );
        margin_matrix->set_margin_ptr( margin );

        setup_tool_buttons ( (UNO_Margin *)basesymbol_ptr );
    }
    TR_DEBUG0 ( AXIS_TOOL, BIT_9, 0, "exit holder_loads_margin ()" );
}
