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
////////////////////////////////////////////////////////////////////////////////////
// This file initializes enVision specific UI objects after BX gets done.

#include <mtplib/mtp_client.hxx>
#ifdef EXPORT
#undef EXPORT
#endif
#include <tool_globals.hxx>
#include <evm_dashboard.hxx>   //86643 the dashboard/status bar assembly
#ifndef _motif_common_hxx_
#include <Xm/ScrollBar.h>
#include <Xm/AtomMgr.h>
#include <stdlib.h>
#include <X11/Xlib.h>
#include <stdio.h>
#include <Xm/Xm.h>
#endif

#include "encryption/EncryptionInterface.h"

plot_model *modelx = NULL;
legend_sheet *legend_viewer = NULL;
sheet_plot *sheet_viewer = NULL;
character_plot *text_viewer = NULL;
shmooze *graphics_viewer  = NULL;

Pixmap ltx_bm_pixmap = 0;
int unjam_axis_mode = False; // 7-5-94 VG
static int load_interlock = False; // so the load of a plot cant get pre-empted 7-13-94 VG
Gcm *gcm = NULL;
EV_Comm *parent_comm = NULL;
Widget graph = NULL, textPlot = NULL;
evm_noname *object_holder = NULL;
Widget xdef_dialog = NULL;
Widget closeDialog;

XmFontList headerfl = NULL, footerfl = NULL;
evm_dashboard *idashboard = NULL; // 86643
static char *overlay_object_name = NULL; // for object overlay 9/9/04 VG
EV_Comm_Container *commholder = NULL; // 88214 9/22/04 VG
const char dotted_line[2] = { 1,2 };
signed int param_check_fails = 0; 
int ui_mode = MODE_PLOT_2D;    // the user selected output format
  
//extern int ui_mode;
extern char *program_name;
extern Widget app_command_line;
extern int save_xindex;
extern int save_yindex;

void setup_frame (); // in plot_frame.cxx  
void set_message_text ( Widget, const char* );
void reset_tool_cursor();
void plot_refresh ();  // in enVisionInit.cxx
void setup_ltx_logo_bitmap();
void initalize_gcm ( Display *, Window, const char * );
void load_plot( BaseSymbol * );
void exit_tool_really(int sig = 0);
void establish_context ( char * );
void client_message_handler( Widget, XtPointer, XEvent * );
void setup_graph_button_bitmap();
void MakeTextPlotWidget ( Widget ); // 2-11-94 VG
void MakeTextPlot();  // 2-12-94 VG
void set_watch_cursor(); 
void restoreButton_callback(Widget, XtPointer, XtPointer );
void tool_sig_handler(int sig, int code=0, sigcontext *scp=0, char *addr=0);
Widget evm_create_xdefault_dialog ( Widget parent, Gcm *local_gcm_pointer,  // 7-19-94 VG
     const char* local_program_name, XtCallbackProc update_callback );
void evm_add_xdefault_resource ( base_program_resource_object *app_resource );
void evm_initialize_xdefault_list ();
void evm_destroy_xdefault_dialog ();
void update_tool_for_xdefaults(); // moved from xdefaults.cxx 7-19-94 VG
void text_event_handler ( Widget, XtPointer, XEvent *event );  // bgo-like event handler
void load_plot_object (); // in read_plot_object.cxx 
char *legendLabelGenerator ( Widget, int level, double zmin, double zmax, char *label );
void build_footer_string (); // 10-18-95 VG
void postcondition_graph(); // in read_plot_object.cxx 
void read_plot_data ( int is_readable ); // in read_plot_object.cxx 
int plot_to_xrt_graph (); // assumes preped XRT/graph data structure and valid plot object
void delete_anon_object ();
int plot_to_ltx_graph ();  
void do_param_check_warning( char *message );
void exit_tool_really_func();


void UpdateStatus ( const char* string ) //86643 5/12/2004 VG 
{
  if (idashboard)
    idashboard->SetMessage ( string );   
}

void display_close_dialog()
{
    TR_DEBUG1 ( LWF_TOOL, BIT_3, 0, "display_close_dialog() closeDialog = 0x%X", closeDialog  );
    if (closeDialog == NULL)
    {
        Arg wargs[8];
        int ac = 0;

        char title[] = "Close Dialog";
        char message[] = "PlotViewTool is only accessible in Remote Debug. Click \"OK\" to close.";

        // create simple strings for pop up dialog
        XmString titled = XmStringCreateSimple (title);
        XmString mess = XmStringCreateSimple (message);

        // set arguements for dialog
        XtSetArg(wargs[ac], XmNdialogTitle, titled);
        ac++;

        XtSetArg(wargs[ac], XmNmessageString, mess);
        ac++;

        XtSetArg(wargs[ac], XmNdialogStyle, XmDIALOG_FULL_APPLICATION_MODAL);
        ac++;

        // creates message dialog and returns Widet id
        closeDialog = XmCreateMessageDialog(mainWindow, (String)"close_dialog", wargs, ac);

        XmStringFree(mess);
        XmStringFree(titled);

        XtUnmanageChild(XmMessageBoxGetChild(closeDialog, XmDIALOG_HELP_BUTTON)); // remove help button
        XtUnmanageChild(XmMessageBoxGetChild(closeDialog, XmDIALOG_CANCEL_BUTTON)); // remote cancel button
    }
    // ensure no other callbacks already exist
    XtRemoveAllCallbacks (closeDialog, XmNokCallback);
    // force updates on "ok" click to exit tool
    XtAddCallback(closeDialog, XmNokCallback, (XtCallbackProc)exit_tool_really_func, nullptr);

    // opens dialog
    if (!XtIsManaged(closeDialog))
        XtManageChild (closeDialog);
}

void AlertStatus ( const char* string ) //86643 5/12/2004 VG
{
  if (idashboard)
    idashboard->SetAlertMessage ( string );   
}

void reset_tool_cursor ()
{
   TR_DEBUG0 ( PLOT_VIEW_TOOL, BIT_21, 0, "reset_tool_cursor ()" );
   XUndefineCursor( DisplayP, WindowID );
   XFlush( DisplayP );
}

void update_tool_for_xdefaults()
{
}

void reset_reexecute_button () // 2-11-94 VG
{
   TR_DEBUG0 ( PLOT_VIEW_TOOL, BIT_5, 0, " reset_reexecute_button ()");
   Pixel bg = 0, fg = 0;
   XtVaGetValues ( restoreButton, XmNbackground, &bg, XmNforeground, &fg, NULL );
   XtVaSetValues ( reexecuteButton, XmNbackground, bg, XmNforeground, fg, NULL );
}

void set_execution_sensitivity(bool state) // 12-06-02 MEM LTXun22094
{
    // b/c this tool can only execute when on a break point,
    // enable/disable the appropriate execution buttons based
    // upon whether we're at a breakpoint or not
    SharedMemory::lock shmLock;
    EVO_FlowNode* fn = EV_CURTP->GetActiveEVOFlowNode();
    XtSetSensitive(reexecuteButton, (state && (fn != NULL)));
    if ( !state || (fn == NULL)) {
        reset_reexecute_button();
    }
}
void set_watch_cursor()
{
   TR_DEBUG0 ( PLOT_VIEW_TOOL, BIT_21, 0, "set_watch_cursor()" );
   gcm->change_window_cursor( XtWindow(XtParent(mainWindow)), GCM_CURSOR_0 );
}
 
boolean just_get_param_check() 
{
  UNO_Shmoo *plotx = modelx->get_plot();
    if ( plotx )
    {
        SharedMemory::lock shmLock;
        boolean paramCheck = plotx->GetCheckParam( modelx->global_selected );
        TR_DEBUG2( PLOT_VIEW_TOOL, BIT_27, 0, "get_param_check(%s)=%d",  
                   modelx->global_selected.Print(), paramCheck );
        return paramCheck;
    }
    return FALSE;
}
 
double just_get_the_point_value()  // 10-7-95 VG
{
  UNO_Shmoo *plotx = modelx->get_plot();
  if ( plotx )
    {
      SharedMemory::lock shmLock;
      return ( plotx->GetValue( modelx->global_selected ) );
    }
  return ( TR_NO_FLOAT );
}

void exit_tool_really_func()
{
  exit_tool_really();
}

void enVisionInitialization ( const char *program_name_local, Widget shell )
{
   TR_DEBUG0 ( PLOT_VIEW_TOOL, BIT_5, 0, "enVisionInitialization() enter");
   modelx = new plot_model;
   
   TR_DEBUG0 ( PLOT_VIEW_TOOL, BIT_5, 0, "enVisionInitialization() Init help system");
   InitFMHelpServer(EV_FM_TOOL_RPC_EXPRT);

   TR_DEBUG0 ( PLOT_VIEW_TOOL, BIT_5, 0, "enVisionInitialization() setup tool icons, titles ");
   initalize_gcm ( DisplayP, WindowID, program_name_local );
   setup_graph_button_bitmap();

   // set up the icon PlotViewTool icon
   EV_SetToolXpmIcon( shell, "PlotViewTool.xpm");

   EV_SetIconTitle( shell, program_name_local, tr_sp->tcid, EV_CURTP->GetProgNumber());
   EV_SetToolTitle( XtWindow(shell),
                    XtDisplay(shell),
                    program_name_local,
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

   dump_selection_box_items ( testExecBox, XmDIALOG_HELP_BUTTON, XmDIALOG_TEXT, XmDIALOG_SELECTION_LABEL, 0 );
   dump_selection_box_items ( twoDBox, XmDIALOG_HELP_BUTTON, XmDIALOG_TEXT, XmDIALOG_SELECTION_LABEL, 0 );
   dump_selection_box_items ( dimensionBox, XmDIALOG_HELP_BUTTON, XmDIALOG_TEXT, XmDIALOG_SELECTION_LABEL, 0 );
   XtManageChild ( XmSelectionBoxGetChild( dimensionBox, XmDIALOG_APPLY_BUTTON ) );
   XtManageChild ( XmSelectionBoxGetChild( twoDBox, XmDIALOG_APPLY_BUTTON ) );

   TR_DEBUG0 ( PLOT_VIEW_TOOL, BIT_5, 0, "enVisionInitialization() determine initial plot display mode");
   char *option = NULL;
   if ( option = XGetDefault( gcm->get_display(), program_name_local, "plotMode" ) )  // need to update OMB widget too.
   {
      TR_DEBUG1 ( PLOT_VIEW_TOOL, BIT_30, 0, "enVisionInitialization()  plotMode xdefault = %s", option );
      if ( strcasecmp ( option, "Graphics2D" ) == 0 ) ui_mode = MODE_TEXT; //MODE_PLOT_2D;
      if ( strcasecmp ( option, "Graphics3D" ) == 0 ) ui_mode = MODE_TEXT; //MODE_PLOT_3D;
      else if ( strcasecmp ( option, "Text" ) == 0 ) ui_mode = MODE_TEXT;
      else if ( strcasecmp ( option, "SpreadSheet" ) == 0 ) ui_mode =  MODE_SPREADSHEET;
   }

   if ( option = XGetDefault( gcm->get_display(), program_name_local, "ParamEqNotest" ) )     
     {
       if ( modelx)
	 {
	   if ( option[0] == 'T'    || option[0] == 't'
		|| option[0] == 'Y' || option[0] == 'y'
		|| option[0] == '1' )
	     modelx->set_pen ( True );
	 }
     }
   
   text_viewer = new character_plot;
   if (text_viewer)
     {
       text_viewer->set_widget(plotText);
       text_viewer->set_model ( modelx);
       XtAddEventHandler ( plotText, ButtonPressMask, False, (XtEventHandler)text_event_handler, NULL );
     }

   sheet_viewer = new sheet_plot;
   if (sheet_viewer)
     {
       sheet_viewer->set_model ( modelx);
       XtVaSetValues ( spreadSheetArea,
		       spreadsheetNinterface, sheet_viewer,
		       spreadsheetNhScrollBar, shScrollBar,
		       spreadsheetNvScrollBar, svScrollBar, 
		       NULL );
     }

   legend_viewer = new legend_sheet;
   if ( legend_viewer)
     {
       legend_viewer->set_model (modelx);
       XtVaSetValues ( legendArea,
		       spreadsheetNinterface, legend_viewer,
		       spreadsheetNhScrollBar, lhScrollBar,
		       spreadsheetNvScrollBar, lvScrollBar, 
		       NULL );
     }

   graphics_viewer = new shmooze;
   if ( graphics_viewer  )
     {
       graphics_viewer->set_widgets ( twoDGraph, twoDHScrollBar, twoDVScrollBar );
       graphics_viewer->set_model ( modelx );
     }
   
   SharedMemory::lock shmLock;
   EV_CURTP->Register();     // 12-06-02 MEM LTXun22094
   if ( parent_comm ) 
   {  // a zero here will allow tool or xdefault to determine mode.
      int startup_mode = parent_comm->get_uif1();
      if ( startup_mode == 1 || startup_mode == 2 ) ui_mode = MODE_PLOT_2D;
      else if ( startup_mode == 3 ) ui_mode = MODE_SPREADSHEET;
      else if ( startup_mode == 4 ) ui_mode = MODE_TEXT;
      // else ui_mode = MODE_PLOT_3D;
      TR_DEBUG1 ( PLOT_VIEW_TOOL, BIT_30, 0,
                  "enVisionInitialization() parent_comm override mode = %d", startup_mode );
   }

   TR_DEBUG0 ( PLOT_VIEW_TOOL, BIT_5, 0, "enVisionInitialization() create display widgets");
   TR_DEBUG1 ( PLOT_VIEW_TOOL, BIT_5, 0,
               "enVisionInitialization() configure tool for plot_mode = %d", ui_mode );

 //   plotFrame = new plot_frame ( gcm, spreadSheetArea, sSscrollBar, sSscrollBar1, commandText );
//    setup_frame (); 
 




   XtUnmanageChild ( spreadsheetWindow );  // 9-12-95 VG
   XtUnmanageChild ( textWindow );
   XtUnmanageChild ( graphicsWindow );

   switch ( ui_mode ) // 9-12-95 VG
   {
     case MODE_PLOT_2D:
       XtManageChild ( graphicsWindow );
       UnisonRaiseTool ( DisplayP, XtWindow( graphicsWindow ) ); //140398 replace XRaiseWindow
       EVM_set_radio ( outputModeRadioBox, 0 );
       break;
     case MODE_SPREADSHEET:
       XtManageChild ( spreadsheetWindow );
       UnisonRaiseTool ( DisplayP, XtWindow( spreadsheetWindow ) );
       EVM_set_radio ( outputModeRadioBox, 1 );
       break;
     case MODE_TEXT:
       XtManageChild ( textWindow );
       UnisonRaiseTool ( DisplayP, XtWindow(textWindow ) );
       EVM_set_radio ( outputModeRadioBox, 2);
       break;
    }
   
   TR_DEBUG0 ( PLOT_VIEW_TOOL, BIT_5, 0, "enVisionInitialization() create and setup noname object");
   object_holder = new evm_noname ( shell );
   object_holder->set_tool_exit_function( exit_tool_really_func );
   object_holder->set_tool_load_function ( load_plot );
   object_holder->set_tool_delo_function ( delete_anon_object );

    
   TR_DEBUG1 ( PLOT_VIEW_TOOL, BIT_5, 0,
               "enVisionInitialization() extract parent_comm (0x%X) information", parent_comm );

   if ( parent_comm ) 
   {
      BaseSymbol *object_ptr = (BaseSymbol *)parent_comm->get_object_ptr();
      if ( object_ptr != NULL ) 
      {
    TR_DEBUG1 ( PLOT_VIEW_TOOL, BIT_5, 0,
                     "enVisionInitialization() parent_comm object_ptr = 0x%X", object_ptr  );
    object_holder->object_change_comm_own ( object_ptr );
      }
      else 
        TR_DEBUG0 ( PLOT_VIEW_TOOL, BIT_5, 0, "enVisionInitialization() parent_comm object_ptr.IsNull()" );
      parent_comm->set_child_top_wid (WindowID);
      parent_comm->register_child (WindowID);
      parent_comm->notify_parent ( EV_CURSOR_CHANGE );
   }

   TR_DEBUG0 ( PLOT_VIEW_TOOL, BIT_5, 0, "enVisionInitialization() install client message handler");

   XtAddEventHandler ( shell, NoEventMask, TRUE,  // install client message
      (XtEventHandler)client_message_handler, NULL );   // event handling function

   xdef_dialog = evm_create_xdefault_dialog ( shell, gcm, program_name_local,
                                              (XtCallbackProc)update_tool_for_xdefaults );
   evm_initialize_xdefault_list ();
   set_execution_sensitivity( EV_CURTP->AtBreakPoint() );    // 12-06-02 MEM LTXun22094

    // If we are in a protected program and in non-remote debug, pop up dialog and exit tool
    if (stgcore::Encryption::IsProtectedProgram() && !stgcore::Encryption::IsRemoteDebug())
        display_close_dialog();

   TR_DEBUG0 ( PLOT_VIEW_TOOL, BIT_5, 0, "enVisionInitialization() exit");
}


void client_message_handler( Widget, XtPointer, XEvent *event )
{
    char buffer[200]; // 6-22-94 VG
    if ( event->type != ClientMessage )
    {
        TR_DEBUG0( PLOT_VIEW_TOOL, BIT_1, 0, "Ouch, that wasnt a client message !!!" );
    }
    else
    {
        int16 message1 = ((window_notify_data_field *)&event->xclient.data)->param1;
        int16 message2 = ((window_notify_data_field *)&event->xclient.data)->param2;
        int16 message3 = ((window_notify_data_field *)&event->xclient.data)->param3;
        int16 message4 = ((window_notify_data_field *)&event->xclient.data)->param4;
        sprintf ( buffer, "ClientMessage %s 0x%X (%d) 0x%X (%d) 0x%X (%d) 0x%X (%d) at 0x%lX", // 32_to_64_porting
                  EV_NS(EV_Name_ev_action(message1)), message1,  message1,  message2,  message2,
                  message3,  message3,  message4,  message4, event->xany.serial );
        //     set_message_text ( message_text, buffer );  // 8-4-93 VG
        TR_DEBUG1 ( PLOT_VIEW_TOOL, BIT_5, 0, "PVT client_message_handler() %s", buffer );
        switch (message1)
        {
          case EV_DELETE:
            {
                SharedMemory::lock shmLock;
                object_holder->object_change_tool_own ( NULL );
                modelx->set_plot(NULL);
                set_motif_text ( obj_name_text, "" );
                UpdateStatus ( "Deleted object" );
		// update current view 
            }
            break;

	  case EV_DISCONNECT: // object about 2be overlayed, pull the ejection handle  9/9/04 VG
	    if (message2 == EV_BEGIN_ACTIONS )
	      {
		if (object_holder->get_object())
		  {
		    char *oname = XmTextGetString ( obj_name_text ); // get name out of tool, the object  
		    object_holder->clear_object_reference(); // 8-5-94 VG
		    modelx->set_plot( NULL );
		    if ( oname ) overlay_object_name = strdup(oname); // save name for reload
		    set_motif_text ( obj_name_text, "" );
		    UpdateStatus ( "Overlaying object, it will be reloaded upon completion." );
		    set_watch_cursor();  
		    if (oname) XtFree((char*)oname );
		  }
	      }
	    else if (message2 == EV_END_ACTIONS ) // suppose to reanimate object zapped via overlay 
	      {
 		if ( overlay_object_name != NULL )
		  {
		    BaseSymbol *temp_pd = NULL;
		    SharedMemory::lock shmLock;
		    temp_pd = TR_FindSymbol ( overlay_object_name );
		    if ( temp_pd )
		      object_holder->object_change_comm_own ( temp_pd );
		    if (overlay_object_name) free (overlay_object_name);
		    overlay_object_name = NULL;
		    UpdateStatus ( "Done with object overlay operation." );  
		    reset_tool_cursor();
		  }
	      }
	  break;
	  
	case EV_CHANGE:
            {
	      SharedMemory::lock shmLock;
	      if ( parent_comm != NULL )
		{
		  BaseSymbol *object_ptr = (BaseSymbol *)parent_comm->get_object_ptr();
		  if ( object_ptr != NULL )
		    {
		      object_holder->object_change_comm_own ( object_ptr );
		    }
		  parent_comm->notify_parent ( EV_CURSOR_CHANGE );  // 10-8-95 VG
		}
            }
            break;
            case EV_CURSOR_CHANGE:
            reset_tool_cursor();
            break;
          case EV_TP_DELETE:  // SHUTDOWN TOOL
          case EV_QUIT:
            parent_comm = NULL; // to stop single-kill death, 7-15-94 VG
            tool_sig_handler (0);  // shelley merge 7-12-94 VG
            break;
          case EV_SHMOO:
            //UpdateStatus( buffer );  // 8-4-93 VG
            plot_refresh();
            break;
          case EV_GLOBAL_REFRESH:
            // If we are in a protected program and in non-remote debug, pop up dialog and exit tool
            if (stgcore::Encryption::IsProtectedProgram() && !stgcore::Encryption::IsRemoteDebug())
                display_close_dialog();
            else
                set_execution_sensitivity(EV_CURTP->AtBreakPoint() ); // 12-06-02 MEM LTXun22094
            reset_tool_cursor(); // 2-18-94 VG
            break;
          case EV_INTERTOOL : // 6-22-94 VG
            //UpdateStatus( buffer );  // 8-4-93 VG
            if ( message2 == EV_CURSOR_CHANGE )
            {
                set_watch_cursor();
                //UpdateStatus( "Plot object execution in progress " );  // 8-4-93 VG
            }
            if ( message2 == EV_CHANGE ) // 7-5-94 VG
            {
                //sprintf ( buffer, "Plot execution %d%c complete",  message3, '%'  );
                //UpdateStatus( buffer );  // 8-4-93 VG
                //                  XmTextPosition pos = XmTextGetLastPosition(message_text);
                //                  XmTextInsert ( message_text, pos, "." ); 
            }
            if ( message2 == EV_QUIT ) // 101514 plotview support
            {
	      // re-read plot object
	      modelx->obtain_all_data(); 
	      // and update view
	      if ( ui_mode == MODE_TEXT ) text_viewer->updateView();
	      else if ( ui_mode == MODE_PLOT_2D ) graphics_viewer->updateView();      
	      else if ( ui_mode == MODE_SPREADSHEET ) sheet_viewer->updateView();
	      
	      UpdateStatus( "Plot Halted." );  
            }

            break;
            case EV_TEST_PROG:
                {
                    //EV_TESTPROGSTATE state = EV_TESTPROGSTATE();
                    switch (message2) {
                        case EV_TP_NT_TRIG:
                        case EV_TP_NT_BREAK:
                        case EV_TP_NT_SHOW_STATE:
                            /*if (message3 == 0) state = EV_CURTP->GetState();
                            else state = (EV_TESTPROGSTATE)message3;*/
                            set_execution_sensitivity( EV_CURTP->AtBreakPoint() ); // 12-06-02 MEM LTXun22094
                            break;
                        case EV_START_OF_TEST:
                        case EV_END_OF_TEST:
			  //state = EV_CURTP->GetState();
                            set_execution_sensitivity( EV_CURTP->AtBreakPoint() ); // 12-06-02 MEM LTXun22094
                            break;
                        /*default:
                            state = EV_CURTP->GetState();*/
                    }
                }
            break;
          default :
            break;
        }
    }
   // set_message_text ( message_text, buffer );  // 8-4-93 VG
}

void get_args ( int argc, char **argv )
{
   TR_DEBUG1 ( PLOT_VIEW_TOOL, BIT_5, 0, "get_args () %d args, enter ", argc );
   if (argc > 1) {   // Check for command line arguments for object name, etc.
      for ( int count = 1; count < argc; count++ ) 
      {
         if  (strcmp (argv[count],  "-shmptr" ) == 0 ) 
         {
            count++;
            if ( count == argc ) 
            { 
//                tr_error_handler( EVERROR,PLOT_VIEW_TOOL,TR,"ERROR_1_STR",0,__FILE__,__LINE__,
//                 "Can not fully initialize the PlotViewTool, incorrect arguments were passed in." );
//                return;
            }
            else 
            {
           EV_CommPtr tt_shmptr (argv[count]);
           parent_comm = tt_shmptr.dref();
            }
         }
      }
   }
   TR_DEBUG1 ( PLOT_VIEW_TOOL, BIT_5, 0, "get_args () parent_comm = 0x%X", parent_comm );
}

void get_jam_answer ( Widget, int *client, XtPointer call )
{
    XmAnyCallbackStruct *acs=(XmAnyCallbackStruct*)call;
    switch ( acs->reason )
    {
//        case XmCR_OK : *client = LEAVE_JAMMED;  break;    // LTXtr04333 An expression is jammed when 
//        case XmCR_CANCEL : *client = UN_JAMMED;  break;   // re-executing a point on the PlotViewTool.
       case  XmCR_CANCEL : *client = LEAVE_JAMMED;  break;  // 3-31-98 VG
       case  XmCR_OK : *client = UN_JAMMED;  break;
       default : *client = NO_ANSWER;  break;
    }
    TR_DEBUG1 ( PLOT_VIEW_TOOL, BIT_5, 0, "get_jam_answer() = %d", *client );
}

int jammin_check()   // 7-5-94 VG
{
   static Widget jamDialog = NULL;
   static int answer = NO_ANSWER;
   XtAppContext wcontext = XtWidgetToApplicationContext(mainWindow);
   TR_DEBUG0 ( PLOT_VIEW_TOOL, BIT_5, 0, "jammin_check() enter ");

   if ( jamDialog == NULL )
   {
      jamDialog = XmCreateQuestionDialog ( mainWindow, (String)"unjamDialog", NULL, 0  );
      XtUnmanageChild ( XmMessageBoxGetChild( jamDialog, XmDIALOG_HELP_BUTTON ) );
      XtAddCallback ( jamDialog, XmNokCallback, (XtCallbackProc)get_jam_answer, &answer );
      XtAddCallback ( jamDialog, XmNcancelCallback, (XtCallbackProc)get_jam_answer, &answer );
   }   
   XtManageChild ( jamDialog );

   while ( answer == NO_ANSWER )
      XtAppProcessEvent( wcontext, XtIMAll );

   TR_DEBUG1 ( PLOT_VIEW_TOOL, BIT_5, 0, "jammin_check() returning %d ", answer );
   return ( answer );
}

void exit_funnel() // all of the functions that cause the tool to exit
{                  // normally should now go thru here. 10-5-99 VG
   TR_DEBUG0 ( PLOT_VIEW_TOOL, BIT_5, 0, "PlotViewTool exit_funnel() enter");

   if ( unjam_axis_mode == True ) // 7-5-94 VG
     if ( jammin_check() == UN_JAMMED )
       restoreButton_callback( 0,0,0 );
   
   if ( parent_comm ) // fix parent comm, PDT may use it later
     parent_comm->set_child_pid(0); // stopping this instance of the tool
    
   commholder = EV_CURTP->GetCommContainer();
   if (commholder)
     {
       commholder->dealloc_comm(parent_comm);
       parent_comm = NULL;
     }    
   
//    BaseSymbol *current_obj = object_holder->get_object();
//    if ( current_obj )
//      {
//        SharedMemory::lock shmLock;
//        if ( current_obj->AmIRegistered() )
//   current_obj->UnRegister (); // unregister object
//      }
   if (object_holder) {// 08-26-2004 91722 MEM
       UNO_Shmoo *current_obj = (UNO_Shmoo *)object_holder->get_object();
       if ( current_obj ) // must cast to Plot object because it has overridden un/register methods!!!!
         {                // LTXun06839 Bad Window errors using enVision++, 10-5-99 VG
           SharedMemory::lock shmLock;
           if ( current_obj->AmIRegistered() )
         current_obj->UnRegister (); // unregister object
         }
   }

   {   // 12-06-02 MEM LTXun22094
       SharedMemory::lock shmLock;
       EV_CURTP->UnRegister();
   }

   if ( headerfl ) { XmFontListFree (headerfl); headerfl=NULL;}
   if ( footerfl ) { XmFontListFree (footerfl); footerfl=NULL;}
   if ( graphics_viewer) { delete graphics_viewer; graphics_viewer = NULL; }
   if ( sheet_viewer) { delete sheet_viewer; sheet_viewer = NULL; }
   if ( text_viewer) { delete text_viewer; text_viewer = NULL; }
   if ( legend_viewer) { delete legend_viewer; legend_viewer= NULL; }
   if (object_holder) delete object_holder;
   object_holder = NULL;
   if (idashboard) delete idashboard; idashboard = NULL; // 86643

   evm_destroy_xdefault_dialog ();
   if ( ltx_bm_pixmap != 0 && mainWindow) {
       XmDestroyPixmap ( XtScreen(mainWindow), ltx_bm_pixmap );
       ltx_bm_pixmap = 0;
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

    //fprintf(stderr, "exit_tool_really plot_viewTool %d and %d\n", 
    //            (int)DisplayP, (int)WindowID);

    TR_DEBUG0 ( PLOT_VIEW_TOOL, BIT_5, 0, "PlotViewTool exit_tool_really() enter");
    static int exit_tool_sema = 0;
    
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
          exit_funnel();
      }
      if (tmp_display) XCloseDisplay(tmp_display);  // close the tmp display.
      tmp_display = NULL;// 08-26-2004 91722 MEM
      if (DisplayP) XCloseDisplay(DisplayP);  // close the display in case we reenter it.
      DisplayP = NULL;
      tr_cleanup();
    }
    exit(0);
}

void setup_graph_button_bitmap()
{
   TR_DEBUG0 ( PLOT_VIEW_TOOL, BIT_5, 0, "setup_graph_button_bitmap()");

   Pixel bg = 0, fg = 0;
   char ltx_bm_file[132];
   Arg wargs[20];
   int argcnt = 0;
   Pixmap ltx_bm_pixmap_local = 0;

   sprintf ( ltx_bm_file, "%s", EV_NS(tr_find_file ( getenv("BITMAP_PATH"), "PDTool.bm" )));
   XtVaGetValues ( graphButton, XmNbackground, &bg, XmNforeground, &fg, NULL );
   ltx_bm_pixmap_local = XmGetPixmap ( XtScreen(graphButton), ltx_bm_file, fg, bg );
   XtSetArg(wargs[argcnt], XmNlabelType, XmPIXMAP); argcnt++;
   XtSetArg(wargs[argcnt], XmNarmPixmap, ltx_bm_pixmap_local); argcnt++;
   XtSetValues ( graphButton, wargs, argcnt );
}

void got_object ( Widget, XtPointer, XmSelectionBoxCallbackStruct *callback_data)
{
  char *string = NULL;
  if ( XmStringGetLtoR ( callback_data->value, XmSTRING_DEFAULT_CHARSET, &string ) )
    {
      TR_DEBUG1 ( PLOT_VIEW_TOOL, BIT_5, 0, "got_object (%s)",  string );
      establish_context ( string );
      // UpdateStatus( "Loaded object" );  // 8-4-93 VG
    }
  XtFree ( string );
  TR_DEBUG0 ( PLOT_VIEW_TOOL, BIT_5, 0, "got_object() exit" );
}

void establish_context ( char *new_name )
{
  UNO_Shmoo *plot_holder = NULL;
  SharedMemory::lock shmLock;
  TR_DEBUG1 ( PLOT_VIEW_TOOL, BIT_5, 0, "establish_context (%s) enter", new_name );
  if ( plot_holder = (UNO_Shmoo*) TR_FindSymbol ( new_name, EV_SHMOO ) )
    object_holder->object_change_tool_own ( (BaseSymbol *)plot_holder );
  else {
    EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // MEM 146032 01-15-2013 Tell who ever is listening to stop listening
    EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 02-25-2013 So no other messages are sent
    XFlush(gcm->get_display());            // now flush that message out quickly

    plot_holder = new(BASE_SHMINFO) UNO_Shmoo ( new_name );

    EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 02-25-2013 So no other messages are sent
    EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// MEM 146032 01-15-2013 Tell who ever is listening to START listening
                                                    // Note that we're sort of hacking this but, we want the flow tool
                                                    // to reread the subflow when this message is recieved
    XFlush(gcm->get_display());            // now flush that message out quickly

    object_holder->object_change_tool_own ( (BaseSymbol *)plot_holder );
  }
  TR_DEBUG1 ( PLOT_VIEW_TOOL, BIT_5, 0, "establish_context (%s) exit ", new_name );
}

void set_message_text ( Widget widget, const char* string ) // 8-4-93 VG
{
   if ( widget )
   {
     TR_DEBUG2 ( PLOT_VIEW_TOOL, BIT_5, 0, "set_message_text (%s, %s)", XtName(widget), EV_NS(string) );
     if ( string == NULL ) XmTextFieldSetString( widget, (char *)"" );
       else
       {
       
       	  // modifying a const char * is bad... make a copy, make your changes, print it, and then get out.
       	  char * ncStr = SHStrDup(string);
          for ( int i=0; i<strlen(ncStr); i++)
             if ( ncStr[i] == '\n' ) 
                 ncStr[i] = ' ';
          XmTextFieldSetString( widget, ncStr );
		  delete [] ncStr;
       }
   }
}

void load_plot( BaseSymbol * basesymbol_ptr)
{
   TR_DEBUG2 ( PLOT_VIEW_TOOL, BIT_5, 0, "load_plot( 0x%X ) enter interlock = %d", basesymbol_ptr, load_interlock );
   if ( load_interlock == True )
   {
      TR_DEBUG0 ( PLOT_VIEW_TOOL, BIT_5, 0, "load_plot(), interlocking **** IGNORING LOAD REQUEST ******" );
      return; // dont do it, were already loading !!!! 7-13-94 VG
   }
   load_interlock = True; // 7-13-94 VG
   UNO_Shmoo *current_obj = ( UNO_Shmoo* )object_holder->get_object(); // MUST cast to plot object!!
   if ( current_obj ) // because it has overridden un/register methods!!!! LTXun06839
   {
      SharedMemory::lock shmLock;
      TR_DEBUG2 ( PLOT_VIEW_TOOL, BIT_5, 0, "load_plot( 0x%X ) has current obj 0x%X, may unregister",
         basesymbol_ptr, current_obj );
      if ( current_obj->AmIRegistered() && current_obj != basesymbol_ptr ) // added && 7-8-94 VG
      {
         TR_DEBUG2 ( PLOT_VIEW_TOOL, BIT_5, 0, "load_plot( 0x%X ) unjam, unregistered 0x%X",
             basesymbol_ptr, current_obj );
         if ( unjam_axis_mode == True ) // 7-5-94 VG
           if ( jammin_check() == UN_JAMMED )
             restoreButton_callback( 0,0,0 );

          current_obj->UnRegister (); // unregister object
      }
   }

   bool inNotAccessible = stgcore::Encryption::IsProtectedProgram() && !stgcore::Encryption::IsRemoteDebug();

   if ( basesymbol_ptr == NULL || inNotAccessible )  // no context, clear everything
   {
      TR_DEBUG1 ( PLOT_VIEW_TOOL, BIT_5, 0, "load_plot( 0x%X ) is NULL, clearing...", basesymbol_ptr );
      current_obj = NULL;
      modelx->set_plot (NULL);
      object_holder->clear_object_reference();
      set_message_text ( obj_name_text, NULL );
   }
   else // got new context
   {
     char buffer[1024];

      set_watch_cursor(); // 2-18-94 VG

      UNO_Shmoo *plot_holder = ( UNO_Shmoo* )basesymbol_ptr;

      { // collect a myriad of useful informations 7-21-94 VG
	SharedMemory::lock shmLock;
	plot_holder->Register();  // register object
      }
      set_message_text ( obj_name_text, plot_holder->GetName() );
      sprintf ( buffer, "Loading plot %s", EV_NS(plot_holder->GetName()) );
      UpdateStatus( buffer );  // 8-4-93 VG

      modelx->set_plot ( plot_holder );
      
      TR_DEBUG1 ( PLOT_VIEW_TOOL, BIT_5, 0, "load_plot(0x%X) time to reset all relevent data...", basesymbol_ptr );
      graphics_viewer->reset_bigger(); // new object clears "bigger" value
       param_check_fails = 0;
      
      TR_DEBUG2 ( PLOT_VIEW_TOOL, BIT_5, 0, "load_plot(0x%X) creating display for mode %d",
		  basesymbol_ptr, ui_mode );
      
      modelx->obtain_all_data(); // load_plot_object ();
         
      // let the user know that there were param check errors
      if ( param_check_fails > 0 ) 
	{
	  char message[256];
	  sprintf( message, "Plot data contained %d parameter check errors.\nThose points will not show test results.",  // 32_to_64_porting
		     param_check_fails );
	  do_param_check_warning( message );
	}

      if ( ui_mode == MODE_TEXT )
	text_viewer->updateView();
      else if ( ui_mode == MODE_PLOT_2D )
	graphics_viewer->updateView();      
      else if ( ui_mode == MODE_SPREADSHEET )
	sheet_viewer->updateView();

      legend_viewer->set_model ( modelx ); // let the legend know there is a new object
      legend_viewer->updateView();

      reset_tool_cursor(); // 2-18-94 VG
   }
   load_interlock = False; // 7-13-94 VG
   TR_DEBUG1 ( PLOT_VIEW_TOOL, BIT_5, 0, "load_plot(0x%X) exit", basesymbol_ptr );
}

void initalize_gcm ( Display *dpy, Window wid, const char * )  // generic gcm initialization
{
   TR_DEBUG0 ( PLOT_VIEW_TOOL, BIT_5, 0, "initalize_gcm ()");
   if ( wid == 0 ) return;
   if ( gcm != NULL ) return;
   if ( gcm == NULL ) gcm = new Gcm;   // make a Graphics Context Manager
   if ( gcm )  // set up the basics first ...
   {
     gcm->set_display (dpy);
     gcm->set_screen ( DefaultScreen( gcm->get_display()) );
     gcm->set_planes ( XDisplayPlanes ( gcm->get_display(), gcm->get_screen()) );
     gcm->set_cmap   ( DefaultColormap( gcm->get_display(), gcm->get_screen()) );
     if ( gcm->get_planes() > 1 ) gcm->color_init(); // color initialization
     else  gcm->mono_init();
     
     gcm->init_color ( GCM_C_BACK, gcm->get_display(), gcm->get_cmap(),
               "#e5e5e5e5e5e5", "backgroundColor", program_name, GCM_WHITE );
     gcm->init_color ( GCM_C_FORE, gcm->get_display(), gcm->get_cmap(),
               "#000000"/*black*/, "foregroundColor", program_name, GCM_BLACK );
     gcm->init_color ( GCM_C_HIGH, gcm->get_display(), gcm->get_cmap(),
               "#0000FF" /* blue */, "hilightColor", program_name, GCM_WHITE );
     //-------------------------------------------------------------------------
     gcm->init_color ( GCM_C_FAIL, gcm->get_display(), gcm->get_cmap(),
               "#B22222"/* firebrick */, "failColor", program_name, GCM_WHITE );
     gcm->init_color ( GCM_C_PASS, gcm->get_display(), gcm->get_cmap(),
               "#00FF7F"/*SpringGreen*/, "passColor", program_name, GCM_WHITE );
     gcm->init_color ( GCM_C_NOTEST, gcm->get_display(), gcm->get_cmap(),
               "#CDC1C5"/* LavenderBlush3 */, "notestColor", program_name, GCM_WHITE );

     // param check color??? magenta!
     gcm->init_color( GCM_C_PARAM, gcm->get_display(), gcm->get_cmap(),
		     "#FF00FF", "resultParamFailColor", program_name, GCM_BLACK );
     // not in range color = black
     gcm->init_color( GCM_C_NORANGE, gcm->get_display(), gcm->get_cmap(),
		     "#000000", "noRangeColor", program_name, GCM_BLACK );

     //-------------------------------------------------------------------------
     gcm->init_color ( GCM_C_RES01, gcm->get_display(), gcm->get_cmap(),
		       // "#00C500", "result1Color", program_name, GCM_WHITE );
               "white", "result1Color", program_name, GCM_WHITE );
     gcm->init_color ( GCM_C_RES02, gcm->get_display(), gcm->get_cmap(),
               "#FAFF00", "result2Color", program_name, GCM_WHITE );
     gcm->init_color ( GCM_C_RES03, gcm->get_display(), gcm->get_cmap(),
               "#FFFF9E", "result3Color", program_name, GCM_WHITE );
     gcm->init_color ( GCM_C_RES04, gcm->get_display(), gcm->get_cmap(),
               "#E8BDA2", "result4Color", program_name, GCM_WHITE );
     gcm->init_color ( GCM_C_RES05, gcm->get_display(), gcm->get_cmap(),
               "#FFAA00", "result5Color", program_name, GCM_WHITE );
     gcm->init_color ( GCM_C_RES06, gcm->get_display(), gcm->get_cmap(),
               "#FF8300", "result6Color", program_name, GCM_WHITE );
     gcm->init_color ( GCM_C_RES07, gcm->get_display(), gcm->get_cmap(),
               "#FB6400", "result7Color", program_name, GCM_WHITE );
     gcm->init_color ( GCM_C_RES08, gcm->get_display(), gcm->get_cmap(),
               "#E86C46", "result8Color", program_name, GCM_WHITE );
     gcm->init_color ( GCM_C_RES09, gcm->get_display(), gcm->get_cmap(),
               "#D52B00", "result9Color", program_name, GCM_WHITE );
     gcm->init_color ( GCM_C_RES10, gcm->get_display(), gcm->get_cmap(),
               "#C53A00", "result10Color", program_name, GCM_WHITE );
     gcm->init_color ( GCM_C_RES11, gcm->get_display(), gcm->get_cmap(),
               "#FF0000", "result11Color", program_name, GCM_WHITE );

     gcm->init_font ( GCM_FONT_0, gcm->get_display(),
              "variable", "xdefFont", program_name );
     gcm->init_font ( GCM_FONT_1, gcm->get_display(),
              "variable", "graphFont", program_name );
     gcm->init_font ( GCM_FONT_2, gcm->get_display(),
              "variable", "headerFont", program_name );
     gcm->init_font ( GCM_FONT_3, gcm->get_display(),
              "fixed", "footerFont", program_name );
     gcm->init_gc ( -1, wid, GCM_FONT_0, 0 ); // init all GCs
 

//       gcm->init_font ( GCM_FONT_0, gcm->get_display(), "variable", "font0", program_name );
//       gcm->init_font ( GCM_FONT_1, gcm->get_display(), "6x13", "font1", program_name );
//       gcm->init_font ( GCM_FONT_2, gcm->get_display(), "8x13", "font2", program_name );
//       gcm->init_font ( GCM_FONT_3, gcm->get_display(), "9x15", "font3", program_name ); 
      gcm->init_gc ( -1, WindowID, GCM_FONT_0, 0 );   // init all GCs
      XSetForeground ( gcm->get_display(), (GC)gcm->get_GC(GCM_5), gcm->get_color( 2 ) );
      XSetBackground ( gcm->get_display(), (GC)gcm->get_GC(GCM_5), gcm->get_color( 3 ) ); 
      XSetDashes( gcm->get_display(), (GC)gcm->get_GC(6), 0, dotted_line, 2 );  // dotted lines
      XSetForeground ( gcm->get_display(), (GC)gcm->get_GC(GCM_6), gcm->get_color( 3 ) );
      XSetBackground ( gcm->get_display(), (GC)gcm->get_GC(GCM_6), gcm->get_color( 2 ) ); 

     gcm->scan_Xdefaults ( program_name );

      gcm->change_font_in_gc ( GCM_FONT_0, GCM_0 );
      gcm->change_font_in_gc ( GCM_FONT_0, GCM_1 );
      gcm->change_font_in_gc ( GCM_FONT_0, GCM_2 );
      gcm->change_font_in_gc ( GCM_FONT_0, GCM_4 );
      gcm->change_font_in_gc ( GCM_FONT_0, GCM_3 );
      gcm->change_font_in_gc ( GCM_FONT_0, GCM_5 );
      gcm->init_standard_cursor ( GCM_CURSOR_0, gcm->get_display(), WindowID, XC_watch );
      gcm->init_standard_cursor ( GCM_CURSOR_1, gcm->get_display(), WindowID, XC_dotbox );
      gcm->init_standard_cursor ( GCM_CURSOR_2, gcm->get_display(), WindowID, XC_icon );
      gcm->init_standard_cursor ( GCM_CURSOR_3, gcm->get_display(), WindowID, XC_sb_v_double_arrow );
      gcm->init_standard_cursor ( GCM_CURSOR_4, gcm->get_display(), WindowID, XC_sb_h_double_arrow );
 
 
   }
}

void plot_refresh ()
{
  TR_DEBUG0 ( PLOT_VIEW_TOOL, BIT_17, 0, "plot_refresh (): ENTER");
  char buffer[8192], select_value[4096];
  UNO_Shmoo *plotx = modelx->get_plot();
  if ( plotx ) 
    {
      SharedMemory::lock shmLock;
      if ( plotx->SinglePointExec() ) 
        {
	  TR_DEBUG1 ( PLOT_VIEW_TOOL, BIT_17, 0, "plot_refresh (): single_point exec at %s", 
		      modelx->global_selected.Print() );
	  plotx->SetSinglePointExec( (boolean)FALSE); // turn it off 10-23-95 VG
	  
	  if ( plotx->Readable () ) // hangup avoidance  12-10-93 VG
            { 
	      modelx->resync_single_point_exec(); // fetches new data from UNO_Shmoo from exec
	      
	      
	      double select_point = just_get_the_point_value();  // 10-7-95 VG
	      boolean paramCheck = just_get_param_check();
	      
	      if ( modelx->plot_type() == TAG_LINE_BOOL ) 
		{		  
		  if ( paramCheck ) 
		    {
		      snprintf ( select_value, sizeof(select_value), "%s", modelx->get_pen() ? NOTEST_STR : PARAM_STR );
		      XtVaSetValues ( reexecuteButton, XmNbackground, 
				      gcm->get_color ( modelx->get_pen() ?GCM_C_NOTEST :GCM_C_PARAM ), NULL );
		    }
		  else if ( select_point  < 0.0 )
		    {
		      snprintf ( select_value, sizeof(select_value), "%s", NOTEST_STR );
		      XtVaSetValues ( reexecuteButton, XmNbackground, gcm->get_color (GCM_C_NOTEST ), NULL );
		    }
		  else if ( select_point == 0.0 )
		    {
		      snprintf ( select_value, sizeof(select_value), "%s", FAIL_STR );
		      XtVaSetValues ( reexecuteButton, XmNbackground, gcm->get_color (GCM_C_FAIL ), NULL );
		    }
		  else if ( select_point > 0.0 )
		    {
		      snprintf ( select_value, sizeof(select_value), "%s", PASS_STR );
		      XtVaSetValues ( reexecuteButton, XmNbackground, gcm->get_color (GCM_C_PASS ), NULL );
		    }
		}
	      else if (modelx-> plot_type() == TAG_LINE_FCM ) 
		{
		  if ( paramCheck )
		    {
		      snprintf ( select_value, sizeof(select_value), "%s", modelx->get_pen() ? NOTEST_STR : PARAM_STR );
		      XtVaSetValues ( reexecuteButton, XmNbackground, 
				      gcm->get_color ( modelx->get_pen() ?GCM_C_NOTEST :GCM_C_PARAM ), NULL );
		    }
		  else if ( select_point == TR_NO_INT ) 
		    {
		      snprintf ( select_value, sizeof(select_value), "%s", NOTEST_STR ); 
		      XtVaSetValues ( reexecuteButton, XmNbackground, gcm->get_color (GCM_C_NOTEST), NULL );
		    }
		  else if ( select_point == INT_MAX )
		    { 
		      snprintf ( select_value, sizeof(select_value), "%s", PASS_STR ); 
		      XtVaSetValues ( reexecuteButton, XmNbackground, gcm->get_color (GCM_C_PASS), NULL );
		    }
		  else snprintf ( select_value, sizeof(select_value), "%d", int(select_point) ); 
		}
	      else if (modelx->plot_type() == TAG_LINE_DOUBLE )
		{
		  if ( paramCheck )
		    {
		      snprintf ( select_value, sizeof(select_value), "%s", modelx->get_pen() ? NOTEST_STR : PARAM_STR );
		      XtVaSetValues ( reexecuteButton, XmNbackground, 
				      gcm->get_color ( modelx->get_pen() ?GCM_C_NOTEST :GCM_C_PARAM ), NULL );
		    }
 		  if ( select_point == TR_NO_FLOAT ) 
		    {
		      snprintf ( select_value, sizeof(select_value), "%s", NOTEST_STR );
		      XtVaSetValues ( reexecuteButton, XmNbackground, gcm->get_color (GCM_C_NOTEST ), NULL );
		    }
		  else snprintf ( select_value, sizeof(select_value), "%s%s", EV_NS(feng( select_point )), EV_NS(modelx->get_unit_string() ));
 		}
	      else 
		snprintf ( select_value, sizeof(select_value), "%s", "Unknown" );
	      
	      snprintf ( buffer, sizeof(buffer), "Completed single point %s re-execution, result = %s", 
			EV_NS(modelx->global_selected.Print()), EV_NS(select_value ));
	      UpdateStatus( buffer );


	      if ( ui_mode == MODE_TEXT )
		text_viewer->updateView();
	      else if ( ui_mode == MODE_PLOT_2D )
		graphics_viewer->updateView();      
	      else if ( ui_mode == MODE_SPREADSHEET )
		sheet_viewer->updateView();
	      
	      legend_viewer->updateView();
            }
	  else
	    UpdateStatus( "No point selected to re-execute." );
	  
	  reset_tool_cursor ();
        }
      else
        {
	  TR_DEBUG0 ( PLOT_VIEW_TOOL, BIT_17, 0, "plot_refresh (), plot not readable, ignore." );
        }
    }
  reset_tool_cursor ();
  TR_DEBUG0 ( PLOT_VIEW_TOOL, BIT_17, 0, "plot_refresh (): EXIT");
}



