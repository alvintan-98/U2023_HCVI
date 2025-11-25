////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 1994 by LTX,                 //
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
//  Module: enVisionInit.cxx
//
//  Created:
//
//  Purpose:
//
//  History:  Rev   Date     Intls  Comments
//            ---   ------   -----  --------------------------------------------
//            R5.6  06/25/96 DHJ    LTXtr06412:  Display RevisionData and
//                                  remove TARGET_NAME in help revision.
//
// *****************************************************************************

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifndef __signal_h
#include  <signal.h>
#endif

#ifndef _XtIntrinsic_h
#include <X11/Intrinsic.h>
#endif
#ifndef _XmProtocols_h
#include <Xm/Protocols.h>
#endif
#ifndef _Xm_h
#include <Xm/Xm.h>
#endif

#ifndef _XmText_h
#include <Xm/Text.h>
#endif

#ifndef _XmList_h
#include <Xm/List.h>
#endif

#ifndef _XmMessage_h
#include <Xm/MessageB.h>
#endif
#ifndef _XmSelectionBox_h
#include <Xm/SelectioB.h>
#endif
#ifndef _XmScrolledWindow_h
#include <Xm/ScrolledW.h>
#endif
#ifndef _XmDrawingArea_h
#include <Xm/DrawingA.h>
#endif
#include <Xm/Scale.h>
#include <Xm/ToggleB.h>
#ifndef TR_TYPEDEFS
#endif
#ifndef PRIMITIVES_H
#endif
#ifndef FM_TOOL_HELP_H
#include  "fm_tool_help.h"   // Frame Tech. help system
#endif
#ifndef EV_COMM_HXX
#endif
#ifndef _evm_noname_hxx_
#include  <evm_noname.hxx>  // added 8-6-93 VG
#endif
#include <common_code.hxx>
#ifndef _motif_common_hxx_
#include <motif_common.hxx>
#endif
#include <Xm/ScrollBar.h>
#include <X11/Xlib.h>
#include <ev_motif_common.hxx>
#include <globalWid.hxx>

#ifndef _wafer_list_hxx_
#endif

#include <Xm/AtomMgr.h>
#ifndef _XmMainWindow_h
#include <Xm/MainW.h>
#endif
#include <evm_dashboard.hxx>   //86643 the dashboard/status bar assembly

#ifdef PURIFY_PURECOV
#include "purecov.h"
#endif /* PURIFY_PURECOV */

#include "stgcore_browser_support/browser_support.h"

#include <tool_swto.hxx>
extern SwWaferObject *swtest; // 104427 10-26-2005 MEM

extern char *program_name;

Gcm *gcm = NULL;
Pixmap ltx_map = None;
Widget version_dialog = NULL;
evm_noname *object_holder = NULL; // AOH, 
EV_Comm *parent_comm = NULL;
EV_Comm *bin_comm = NULL; 
Widget xdef_dialog = NULL;
waferView *main_list = NULL;  // 5-4-94 VG
extern char eow_printer_name[128]; // 5-11-94 VG
Pixel bkgColor = 0;  // 5-14-94 VG
evm_dashboard *idashboard = NULL; // 86643
EV_Comm_Container *commholder = NULL; // 88214 9/21/04 VG

resultSheet *result_view = NULL;
virtual_wafer *vwd = NULL; // the new container class
int sbci[32000]; // softbin color index cache 
int sbci_m1 = -1; //minus one entry
char_list *name_cache = NULL;  // cache names at change of wafer


void tool_sig_handler(int sig, int code=0, sigcontext *scp=NULL, char *addr=NULL);
void destroy_tool(Widget, XtPointer, XtPointer );
Pixmap install_label_pixmap ( char *file_name, Widget label );  // ev_motif_common.cxx
void client_message_handler( Widget widget, XtPointer client_data, XEvent *event );
void x_events ( Widget widget, XtPointer data, XEvent *event );
void delete_anon_object();
Widget evm_create_xdefault_dialog ( Widget parent, Gcm *local_gcm_pointer,  // 1-13-94 VG
     const char* local_program_name, XtCallbackProc update_callback );
void evm_add_xdefault_resource ( base_program_resource_object *app_resource );
void evm_initialize_xdefault_list ();
const char* ev_GetLibraryRevision(); // not in any header files 5-1-94 VG
void x_events ( Widget, XtPointer, XEvent *event ); // in wafer_support.cxx 5-5-94 VG
void scroll_vert ( Widget, XtPointer, XmScrollBarCallbackStruct *call );
void scroll_horiz ( Widget, XtPointer, XmScrollBarCallbackStruct *call );
void start_of_wafer_response();
void end_of_wafer_response();
void start_of_test_response( int, int );
void end_of_test_response( int );
void update_text_statistics(); // in wafer_support.cxx
void suspend_processing(); // in wafer_support.cxx
void resume_processing();
const char *evTpNotifyStr( EV_TP_NOTIFY_TY xxx ); // 111928 add centralized evTpNotifyStr reporting function.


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

void deiconify_tool()
{
   XMapWindow (DisplayP, WindowID);
}

void pop_tool()
{
  UnisonRaiseTool ( DisplayP, WindowID ); //140398 replace XRaiseWindow
}

void process_input_arg ( int argc, char **argv ) // in enVisionInit.cxx
{
   TR_DEBUG0( LWF_TOOL, BIT_0, 0, "wafermapTool process_input_arg()" );
   if ( argc > 1 )     // Check for command line arguments for object name, etc.
   {
      for ( int arg_count = 1; arg_count<argc; arg_count++ )
      {
         if  (strcmp (argv[arg_count], "-shmptr" ) == 0 )
         {
            arg_count++;
            TR_DEBUG1 ( LWF_TOOL, BIT_0, 0, "wafermapTool option -shmptr : EV_Comm = %s", argv[arg_count]);
            EV_CommPtr ss ( argv[arg_count] );  // contruct a shmptr from input
            parent_comm = ss.dref();
            TR_DEBUG1 ( LWF_TOOL, BIT_0, 0, "wafermapTool -shmptr, parent_comm = 0x%X", parent_comm );
         }
      }
   }
}

void reset_tool_cursor ()
{
   XUndefineCursor( XtDisplay(wafermapTool), XtWindow (wafermapTool) );
   XFlush( XtDisplay(wafermapTool) );
}

void set_message_text ( const char* string ) // 8-4-93 VG
{
  UpdateStatus(string);
}

void make_version_dialog()
{
  if ( version_dialog == NULL )
  {
     Arg wargs[2];

#ifdef PURIFY_PURECOV
   if ( purecov_is_running() ) {
      purecov_save_data();
      char buf[1024];
      sprintf(buf, "%s/pure/purecov/pcv/%%v.%%p.%%n.pcv", getenv("dt"));
      purecov_set_filename( buf );
   }
#endif /* PURIFY_PURECOV */

   version_dialog = XmCreateMessageDialog( mainWindow, (String)"versionDialog", NULL, 0 );

   char* szAboutText = GetVersionString(program_name);

   if(szAboutText == NULL)
       return;

     XmString mess = XmStringCreateSimple ( szAboutText );
     XtSetArg ( wargs[0], XmNmessageString, mess );
     XtSetValues ( version_dialog, wargs, 1 );
     XmStringFree ( mess );
     XtUnmanageChild(XmMessageBoxGetChild( version_dialog, XmDIALOG_HELP_BUTTON));

     delete[] szAboutText;
  }
  XtManageChild ( version_dialog );
}

void do_local_help( int number ) // 5-9-94 VG 
{
  const char *help_file_name = NULL;
  int frame_handle = 0;
  switch (  number )
  {
    case 0 : // on tool
      {
        stgcore::Browser::OpenHelp ( "Programming_Tools", "section_WafermapTool" );
      }
      break;
    case 1 : // on index
      {
        stgcore::Browser::OpenHelp ();
      }
      break;
#if 0
    case 2 : // tracking locate 9-30-93 VG // REMOVED LTXtr07117 9/96 BB
      {
         Widget helpw = NULL; 
         Cursor helpc = None;
         helpc = XCreateFontCursor ( gcm->get_display(), XC_question_arrow );
         helpw = XmTrackingLocate ( mainWindow, helpc, False );
         if ( helpw )
         {
            char buffer[80];
            sprintf ( buffer, "%s was found under the cursor", EV_NS(XtName(helpw) ));
            set_message_text ( buffer ); 
         }
         else  set_message_text ( "No Item was selected for help" ); 
         XFreeCursor ( gcm->get_display(), helpc ); 
      }
      break;
#endif
    case 3 : // on version
      make_version_dialog();
      break;
   }
}


void dump_enVision() // 7-29-93 VG deletes enVision related objects
{
   if ( object_holder )
   {
      SharedMemory::lock shmLock;
      BaseSymbol *current_obj = object_holder->get_object();
      if ( current_obj )
        if ( current_obj->AmIRegistered() )
          current_obj->UnRegister (); 
   }
    
   {
      SharedMemory::lock shmLock;

      if ( parent_comm )
	parent_comm->set_child_pid(0); // stopping this instance of the tool

      commholder = EV_CURTP->GetCommContainer();
      if (commholder)
	{
		  if ( parent_comm && bin_comm ) {
			  bin_comm->set_parent_comm(0);
			  bin_comm->set_parent_wid(parent_comm->get_parent_wid());
		  }
	  commholder->dealloc_comm(parent_comm);
	  bin_comm = NULL;
	  parent_comm = NULL;
	}    
      
       EV_CURTP->UnRegister();  // 5-4-94 VG
   }
   // 08-26-2004 91722 MEM
   if (main_list) {delete main_list;main_list = NULL;}
   if (result_view) {delete result_view;result_view= NULL;}
   if (idashboard) delete idashboard; idashboard = NULL; // 86643
   //   if ( ltx_map != None ) XmDestroyPixmap ( XtScreen(ltxLabel), ltx_map );
   if (gcm) {delete gcm;gcm= NULL;}
   if (object_holder) {delete object_holder;object_holder= NULL;}
   if (vwd)  { delete vwd; vwd = NULL; }
   if (name_cache) { delete name_cache; name_cache = NULL; }
}

void  exit_tool_really(int sig=0) // 8-6-93 VG
{
    suspend_processing(); // dont process end of test messages anymore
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

    //fprintf(stderr, "exit_tool_really uflowTool %d and %d\n", 
    //            (int)DisplayP, (int)WindowID);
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
            dump_enVision();
        }
        if (tmp_display) XCloseDisplay(tmp_display);  // close the tmp display.
        tmp_display = NULL;// 08-26-2004 91722 MEM
        if (DisplayP) XCloseDisplay(DisplayP);  // close the display in case we reenter it.
        DisplayP = NULL;
    
     	tr_cleanup();
   }
   exit(0);
}

void map_wafer_description_information()
{
//    SharedMemory::lock shmLock;
//    EVO_WaferDescriptor *current_obj = (EVO_WaferDescriptor*)object_holder->get_object();
}

void establish_context ( char *new_name )  // 8-6-93 VG, from pseq_motif
{
   SharedMemory::lock shmLock;
   TR_DEBUG1 ( LWF_TOOL, BIT_8, 0, "establish_context(%s)", new_name );

   EVO_WaferDescriptor *wmo = NULL;
   if ( wmo = (EVO_WaferDescriptor*) TR_FindSymbol ( new_name, EV_WAFER_DESCRIPTOR ) )
      object_holder->object_change_tool_own ( (BaseSymbol *)wmo );
   else // name dont exist
   {
      EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // MEM 146032 01-15-2013 Tell who ever is listening to stop listening
      EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 02-25-2013 So no other messages are sent
      XFlush(gcm->get_display());            // now flush that message out quickly
      
      wmo = new(BASE_SHMINFO) EVO_WaferDescriptor ( new_name );
      object_holder->object_change_tool_own ( (BaseSymbol *)wmo );
      
      EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 02-25-2013 So no other messages are sent
      EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// MEM 146032 01-15-2013 Tell who ever is listening to START listening
                                                          // Note that we're sort of hacking this but, we want the flow tool
                                                          // to reread the subflow when this message is recieved
       XFlush(gcm->get_display());            // now flush that message out quickly
   }
}

void load_wmt ( BaseSymbol *basesymbol_ptr ) // 8-6-93 VG, from pseq_motif
{
   SharedMemory::lock shmLock;
   Expr *expr = NULL;
   char buffer[256];
   TR_DEBUG1 ( LWF_TOOL, BIT_8, 0, "load_wft ( 0x%X )", basesymbol_ptr );
   BaseSymbol *current_obj = object_holder->get_object();
   if ( current_obj )
   {
      TR_DEBUG2 ( LWF_TOOL, BIT_8, 0, "load_wft ( 0x%X ) current_wft = 0x%X",
          basesymbol_ptr, current_obj );
      if ( current_obj->AmIRegistered() )
         current_obj->UnRegister (); // unregister object
   }
   if ( basesymbol_ptr == NULL )  // no context, clear everything
   {
      TR_DEBUG2 ( LWF_TOOL, BIT_8, 0, "load_wft ( 0x%X ) current_obj = 0x%X, clearing context",
             basesymbol_ptr, current_obj );
      current_obj = NULL;
      set_motif_text ( waferDescText, NULL ); 
      set_motif_text ( diameterText, NULL  );
      set_motif_text ( dieXLengthText,  NULL );
      set_motif_text ( dieYLengthText, NULL  );
      set_motif_text ( numOfDieText, NULL );
      set_motif_text ( firstDieXcoordText, NULL );
      set_motif_text ( firstDieYCoordText, NULL );
      set_motif_text ( firstDieXPositionText, NULL );
      set_motif_text ( firstDieYPositionText, NULL );
      set_motif_text ( saveDestinationText, NULL );
      if(autoSaveCheckBox) XmToggleButtonSetState( autoSaveCheckBox, false, false );

      EVM_set_option ( xIncreaseOptionMenu, 2 );
      EVM_set_option ( yIncreaseOptionMenu, 2 );
      EVM_set_option ( orientationOptionMenu, 4 );
      vwd->set_wd ( NULL );
      main_list->set_vwm( NULL );
      result_view->set_wafer( vwd );
      XFlush( gcm->get_display() );
   }
   else // new context
   {
      EVO_WaferDescriptor *wmo = ( EVO_WaferDescriptor* )basesymbol_ptr;
      set_motif_text ( waferDescText, wmo->GetName() ); 
      map_wafer_description_information();
      vwd->set_wd ( wmo );
      wmo->Register();  // register object   if ( current_obj )

      expr = wmo->GetDiamterExpr();
      if ( expr ) set_motif_text ( diameterText, expr->GetString() );
      expr = wmo->GetDieXExpr();
      if ( expr ) set_motif_text ( dieXLengthText, expr->GetString() );
      expr = wmo->GetDieYExpr();
      if ( expr ) set_motif_text ( dieYLengthText, expr->GetString() );
      sprintf ( buffer, "%d", wmo->NumberOfDie() ); 
      set_motif_text ( numOfDieText, buffer );

      sprintf ( buffer, "%d", wmo->XCoord1stDie() ); 
      set_motif_text ( firstDieXcoordText, buffer );
      sprintf ( buffer, "%d", wmo->YCoord1stDie() ); 
      set_motif_text ( firstDieYCoordText, buffer );
      sprintf ( buffer, "%d", wmo->XPosition1stDie() ); 
      set_motif_text ( firstDieXPositionText, buffer );
      sprintf ( buffer, "%d", wmo->YPosition1stDie() ); 
      set_motif_text ( firstDieYPositionText, buffer );

      set_motif_text ( saveDestinationText, wmo->SaveDestination() );
      expr = wmo->GetAutoSaveEnableExpr();
      sprintf(buffer, expr->GetString());
      if (expr) XmToggleButtonSetState( autoSaveCheckBox, strcasecmp ( buffer, "TRUE" ) == 0 ? true : false, false );

      switch ( wmo->Orientation() )
      {
        case Undefined_direction:  EVM_set_option ( orientationOptionMenu, 4 ); break;
        case Left:                 EVM_set_option ( orientationOptionMenu, 3 ); break;
        case Right:                EVM_set_option ( orientationOptionMenu, 1 ); break;
        case Top:                  EVM_set_option ( orientationOptionMenu, 0 ); break;
        case Bottom:               EVM_set_option ( orientationOptionMenu, 2 ); break;
      }
      switch ( wmo->IncreasingXDirection() )
      {
        case Undefined_direction:  EVM_set_option ( xIncreaseOptionMenu, 2 ); break;
        case Left:                 EVM_set_option ( xIncreaseOptionMenu, 0 ); break;
        case Right:                EVM_set_option ( xIncreaseOptionMenu, 1 ); break;
        case Top:                  EVM_set_option ( xIncreaseOptionMenu, 2 ); break;
        case Bottom:               EVM_set_option ( xIncreaseOptionMenu, 2 ); break;
      }
      switch ( wmo->IncreasingYDirection() )
      {
        case Undefined_direction:  EVM_set_option ( yIncreaseOptionMenu, 2 ); break;
        case Left:                 EVM_set_option ( yIncreaseOptionMenu, 2 ); break;
        case Right:                EVM_set_option ( yIncreaseOptionMenu, 2 ); break;
        case Top:                  EVM_set_option ( yIncreaseOptionMenu, 0 ); break;
        case Bottom:               EVM_set_option ( yIncreaseOptionMenu, 1 ); break;
      }
      
      double xval = 0.0;
      expr = wmo->GetDiamterExpr();
      if ( expr ) xval = expr->GetValue();
      else xval = 0;
      main_list->set_diameter ( xval );
      
      expr = wmo->GetDieXExpr();
      if ( expr ) xval = expr->GetValue();
      else xval = 0;
      main_list->die_width ( xval );
      
      expr = wmo->GetDieYExpr();
      if ( expr ) xval = expr->GetValue();
      else xval = 0;
      main_list->die_height (xval );
      
      if ( wmo->IncreasingXDirection() == Left ) main_list->set_display_xdelta( -1 ); // user coords
      else main_list->set_display_xdelta( 1 );
      
      if ( wmo->IncreasingYDirection() == Top ) main_list->set_display_ydelta( -1 ); // user coords
      else main_list->set_display_ydelta( 1 );
      
      main_list->set_coord_origin ( wmo->XCoord1stDie(), wmo->YCoord1stDie() ); // user coords
      main_list->set_die_offsets ( wmo->XPosition1stDie(), wmo->YPosition1stDie() );  // enVision coords
      
      main_list->set_vwm( vwd ); // build bgos if object has die contents
      result_view->set_wafer( vwd ); // build bgos if object has die contents
   }
   XFlush( gcm->get_display() );
   
   TR_DEBUG0 ( LWF_TOOL, BIT_8, 0, "exit load_wft()" );
}

// callback for object finder dialog box defined in ev_motif_common.hxx
void got_object( Widget, XtPointer, XmSelectionBoxCallbackStruct *callback_data )
{
   SharedMemory::lock shmLock;     // get semaphore
   char *string = NULL;
   char buffer[1024];
   XmStringGetLtoR ( callback_data->value, XmSTRING_DEFAULT_CHARSET, &string );
   gcm->change_window_cursor( XtWindow(wafermapTool), GCM_CURSOR_0 );  // 8-6-93 VG
   establish_context ( string );
   set_motif_text ( waferDescText, string );
   sprintf ( buffer, "Loaded Wafer Description %s", EV_NS(string) );
   set_message_text ( buffer );  // 8-4-93 VG
   reset_tool_cursor ();
   XtFree ( string );
}

void initalize_gcm ( Display *dpy, Window wid, const char *program_string )  // generic gcm initialization
{
  TR_DEBUG3 ( LWF_TOOL, BIT_7, 0, "initalize_gcm( 0x%X, 0x%X, %s", dpy, wid, EV_NS(program_string) );
   if ( wid == 0 ) return;
   if ( gcm != NULL ) return;
   // WindowID = wid;// 08-26-2004 91722 MEM
  // DisplayP = dpy;
   if ( gcm == NULL ) gcm = new Gcm;   // make a Graphics Context Manager
   if ( gcm )  // set up the basics first ...
   {
     gcm->set_display (dpy);
     gcm->set_screen ( DefaultScreen( gcm->get_display()) );
     gcm->set_planes ( XDisplayPlanes ( gcm->get_display(), gcm->get_screen()) );
     gcm->set_cmap   ( DefaultColormap( gcm->get_display(), gcm->get_screen()) );
     if ( gcm->get_planes() > 1 ) gcm->color_init(); // color initialization
     else   gcm->mono_init();

     gcm->init_color( 2, gcm->get_display(), gcm->get_cmap(), "#000000", "dieTextColor", program_string, GCM_WHITE );
     gcm->init_color( 3, gcm->get_display(), gcm->get_cmap(), "#111111", "dieBorderColor", program_string, GCM_WHITE );
     gcm->init_color( 4, gcm->get_display(), gcm->get_cmap(), "#B6AEA6", "readOnlyColor", program_string, GCM_WHITE );
     gcm->init_color( 5, gcm->get_display(), gcm->get_cmap(), "#F3AE00", "dieSelectColor", program_string, GCM_BLACK );
     gcm->init_color( 6, gcm->get_display(), gcm->get_cmap(), "#FFFF22", "dieErrorColor", program_string, GCM_WHITE );
     gcm->init_color( 7, gcm->get_display(), gcm->get_cmap(), "#00FF00", "diePassColor", program_string, GCM_WHITE );
     gcm->init_color( 8, gcm->get_display(), gcm->get_cmap(), "#FF0000", "dieFailColor", program_string, GCM_WHITE );
     gcm->init_color( 9, gcm->get_display(), gcm->get_cmap(), "#666666", "dieUntestedColor", program_string, GCM_WHITE );
     gcm->init_color( 10, gcm->get_display(), gcm->get_cmap(), "#FF0000", "waferBackgroundColor", program_string, GCM_WHITE );
     gcm->init_color( 11, gcm->get_display(), gcm->get_cmap(), "#00FF00", "binColor0", program_name, GCM_WHITE );
     gcm->init_color( 12, gcm->get_display(), gcm->get_cmap(), "#FFFF00", "binColor1", program_name, GCM_WHITE );
     gcm->init_color( 13, gcm->get_display(), gcm->get_cmap(), "#FF0000", "binColor2", program_name, GCM_WHITE );
     gcm->init_color( 14, gcm->get_display(), gcm->get_cmap(), "#0000FF", "binColor3", program_name, GCM_WHITE );
     gcm->init_color( 15, gcm->get_display(), gcm->get_cmap(), "#FFF000", "binColor4", program_name, GCM_WHITE );
     gcm->init_color( 16, gcm->get_display(), gcm->get_cmap(), "#F00000", "binColor5", program_name, GCM_WHITE );
     gcm->init_color( 17, gcm->get_display(), gcm->get_cmap(), "#0F0000", "binColor6", program_name, GCM_WHITE );
     gcm->init_color( 18, gcm->get_display(), gcm->get_cmap(), "#00F000", "binColor7", program_name, GCM_WHITE );
     gcm->init_color( 19, gcm->get_display(), gcm->get_cmap(), "#000F00", "binColor8", program_name, GCM_WHITE );
     gcm->init_color( 20, gcm->get_display(), gcm->get_cmap(), "#0000F0", "binColor9", program_name, GCM_WHITE );

      gcm->init_font ( GCM_FONT_0, gcm->get_display(), "variable", "xdefFont", program_string );
      gcm->init_font ( GCM_FONT_1, gcm->get_display(), "variable", "textFont", program_string );
      gcm->init_font ( GCM_FONT_2, gcm->get_display(), "variable", "dieFont", program_string );
     gcm->init_gc ( -1, wid, GCM_FONT_0, 0 ); // init all GCs
     gcm->scan_Xdefaults ( program_string );
     gcm->change_font_in_gc ( GCM_FONT_1, GCM_2 );
     gcm->change_font_in_gc ( GCM_FONT_1, GCM_3 );
     gcm->change_font_in_gc ( GCM_FONT_1, GCM_4 );
     gcm->change_font_in_gc ( GCM_FONT_1, GCM_6 );
     XSetForeground ( gcm->get_display(), (GC)gcm->get_GC(5), gcm->get_color( 9 ) );
     XSetBackground ( gcm->get_display(), (GC)gcm->get_GC(5), gcm->get_color( 4 ) );  // 8-5-93 VG

     gcm->init_standard_cursor ( GCM_CURSOR_0, gcm->get_display(), WindowID, XC_watch ); // creates and loads a cursor  1-16-93
   }
}


void client_message_handler( Widget wid, XtPointer, XEvent *event )
{
   char buffer[1024];
   if ( event->type != ClientMessage )
   {
     TR_DEBUG0( TOOL_CLASS, BIT_1, 0, "wmt Ouch, that wasnt a client message !!!" );
   }
   else
   {
     int queue_len = QLength( XtDisplay(wid)); // skip drawing if it gets too big
     int16 message1 = ((window_notify_data_field *)&event->xclient.data)->param1;
     int16 message2 = ((window_notify_data_field *)&event->xclient.data)->param2;
     int16 message3 = ((window_notify_data_field *)&event->xclient.data)->param3;
     int16 message4 = ((window_notify_data_field *)&event->xclient.data)->param4;
     // wafermap tool do not remove the exactly matching event from Queue
     // becase they are looking for the pair of ClientMessage.

     for ( int ii=0; ii < queue_len; ii++)
       {
	 XEvent next_match_event;
	 XPeekEvent ( XtDisplay(wid), &next_match_event );
	 Window widx = next_match_event.xclient.window;           
	 int16 next_msg1 = ((window_notify_data_field *)&next_match_event.xclient.data)->param1;
	 int16 next_msg2 = ((window_notify_data_field *)&next_match_event.xclient.data)->param2;
	 int16 next_msg3 = ((window_notify_data_field *)&next_match_event.xclient.data)->param3;
	 int16 next_msg4 = ((window_notify_data_field *)&next_match_event.xclient.data)->param4;
	  if ((widx == XtWindow(wid))
	      && (next_msg1 == message1) 
	      && (next_msg2 == message2) 
	      && (next_msg3 == message3) 
	      && (next_msg4 == message4) )
	   {
	     // if event is exactly the same as previous one, remove it
	     XNextEvent ( XtDisplay(wid), &next_match_event);
	     // fprintf ( stderr, "Swatted event %d of %d \n", ii, queue_len );
	   }
       }
	 
     if ( message1 == EV_TEST_PROG )
     {
         if (message2 == EV_TP_NT_SHOW_STATE )
             sprintf ( buffer, "wmt ClientMessage %s %s 0x%X (%d), %s, %d", 
                       EV_NS(EV_Name_ev_action(message1)), EV_NS( evTpNotifyStr((EV_TP_NOTIFY_TY)message2)),
                       message2, message2, EV_NS(EV_Name_TP_State((EV_TESTPROGSTATE)message3 ) ), message4 );
         else sprintf ( buffer, "wmt ClientMessage %s %s 0x%X (%d), %d, %d", 
                        EV_NS(EV_Name_ev_action(message1)), EV_NS(EV_Name_ev_action(message2)),
                        message2, message2, message3, message4 );
     }
     else sprintf (buffer, "wmt ClientMessage %s 0x%X (%d) 0x%X (%d) 0x%X (%d) 0x%X (%d)", 
                    EV_NS(EV_Name_ev_action(message1)), message1,  message1,  message2,
                    message2,  message3,  message3,  message4,  message4 ) ;
     TR_DEBUG1( LWF_TOOL, BIT_11, 0, "%s", buffer ); 
     
///fprintf ( stderr, "%s\n", buffer );

     switch (message1)
     {
           case EV_CURSOR_CHANGE: // 5-26-94 VG
              reset_tool_cursor();
              break;
           case EV_TP_DELETE:  // SHUTDOWN TOOL
           case EV_QUIT:
             tool_sig_handler(0);
              break;
           case EV_START_OF_WAFER :  // 5-14-94 VG
              start_of_wafer_response();
              break;
           case EV_END_OF_WAFER :  // 5-14-94 VG
              end_of_wafer_response();
              break;
           case EV_TEST_PROG:
             {
                sprintf ( buffer, "TestProg Message 0x%X (%d), %d, %d", message2, message2, message3, message4 );
                TR_DEBUG2( TOOL_CLASS, BIT_1, 0, "wmt client message %s, qlen = %d", buffer, queue_len ); 
                switch ( message2 )  // changed to this format 5-26-94 VG
                {
                   case EV_START_OF_TEST : // 5-14-94 VG
                     start_of_test_response( (int) message3, (int) message4 );
                     break;
                   case EV_END_OF_TEST : // 5-14-94 VG
                     end_of_test_response( queue_len > 50 ); //20 ); //10 );
                     break;
                }
             }
           break;
           default : 
             {
                 sprintf ( buffer, "wmt ClientMessage %s 0x%X (%d) 0x%X (%d) 0x%X (%d) 0x%X (%d)", 
                   EV_NS(EV_Name_ev_action(message1)), message1,  message1,  message2,  message2,  message3,  message3,  message4,  message4 ) ;
      //           set_message_text ( buffer );
                 TR_DEBUG1( TOOL_CLASS, BIT_1, 0, "wmt client message %s unhandled", buffer ); 
              }
              break;
     } // end switch

   }
}


void update_wmt_display( Widget, XtPointer, XtPointer )
{
   if ( main_list )
       main_list->draw_list();

   if ( result_view )
       result_view->RedrawAll();
}
void  exit_tool_really_func() // 8-6-93 VG
{  
    exit_tool_really(); // 8-6-93 VG
}

int tool_fatal_X11_errors ( Display * )
{
    suspend_processing(); // dont process end of test messages anymore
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
        	 TR_DEBUG0 ( LWF_TOOL,BIT_1,0,"tool_non_fatal_X11_errors() BadWindow detected.");

        	 SharedMemory::lock shmLock;
        	 int matched = False;

        	 matched = EV_CURTP->UnregisterAll ( x_error->resourceid ); // check testprog, both lists

        	 TR_DEBUG2 ( LWF_TOOL,BIT_1,0,
        	   "tool_non_fatal_X11_errors() WindowID 0x%X %s in the TestProg", 
                        	x_error->resourceid, (matched == TRUE) ? "was":"wasnt" );

        	 if ( matched == FALSE )                 // it wasn't in the testprog
        	 {                                       // we'll have to search the symboltable
        	    BaseSymbol *objects[MAX_EVOBJECTS];  // and check all the objects.
        	    int ii=0, num=0;
        	    //for ( ii = 0; ii<MAX_EVOBJECTS; ii++ ) objects[num] = NULL; // zip list 7-29-93 VG
        	    memset(objects, 0, sizeof(objects));

        	    num = EV_GetObjectPtrList( objects, MAX_EVOBJECTS, EV_NOTHING, NULL, TRUE );
        	    TR_DEBUG1 ( LWF_TOOL,BIT_1,0,
                	 "tool_non_fatal_X11_errors() BadWindow scanning symbol table %d objects", num );
        	    for ( ii = 0; ii<num; ii++ )
        	    {
        	       if ( objects[ii] )
        	       { 
                	  if ( objects[ii]->AmIRegistered( x_error->resourceid ) )
                	  {
                	     TR_DEBUG2 ( LWF_TOOL,BIT_1,0,
                	       "tool_non_fatal_X11_errors() WindowID 0x%X is in object %s, removing...", 
                        	x_error->resourceid, objects[ii]->GetFullName()  );
                	     objects[ii]->UnRegister( x_error->resourceid );
                	     matched = True;
                	  }
        	       }
        	    }
        	 }
		 TR_DEBUG1 ( LWF_TOOL,BIT_1,0,"tool_non_fatal_X11_errors() done with scan. matched = %d", matched );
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

         set_message_text( msg );
     }
     else 
     {
         set_message_text( "Unknown non-fatal X error occurred." );
     }
   }
   return 0;
}


///// cache this!!!! sheesh
int getSoftBinColorIndex ( int softbin_numer )  //r5.6.LTXtr05168,  5-8-96 VG
{
  if ( softbin_numer >= 0 && softbin_numer < 32000 )
    return sbci[softbin_numer] + 11;
  else if (softbin_numer == -1 )
    return 9; // sbci_m1 + 11;
  return 4;
}

#define TESTPROGNAME 0
#define LOTIDNAME    1
#define WAFERNAME    2
#define DEVICENAME   3

void capture_test_prog_names()
{
  char buffer[8000];
  SharedMemory::lock shmLock;
  
  if ( EV_CURTP->GetProgName () )
    sprintf ( buffer, "Program : %s", EV_NS(EV_CURTP->GetProgName () ));
  else sprintf ( buffer, "Program :(None)" );
  name_cache->set_entry ( TESTPROGNAME, buffer );
  
  if ( EV_CURTP->GetLotId() ) sprintf (  buffer, "Lot ID : %s", EV_NS(EV_CURTP->GetLotId() ));
  else sprintf ( buffer, "Lot ID : (None)" );
  name_cache->set_entry ( LOTIDNAME, buffer );
  
  if ( EV_CURTP->GetWaferId () ) sprintf ( buffer, "Wafer ID : %s", EV_NS(EV_CURTP->GetWaferId () ));
  else sprintf ( buffer, "Wafer ID : (None)" );
  name_cache->set_entry ( WAFERNAME, buffer );
  
  if ( EV_CURTP->GetDevice () ) sprintf ( buffer, "Device : %s", EV_NS(EV_CURTP->GetDevice() ));
  else sprintf ( buffer, "Device : (None)" );
  name_cache->set_entry ( DEVICENAME, buffer );

}

void enVisionInitialization ( const char *program_name_local )
{
    suspend_processing(); // dont process end of test messages until we are ready to

    name_cache = new char_list ( 1, 1024 );
//    vals_quest_for_info();
    TR_DEBUG1( LWF_TOOL, BIT_11, 0, "enVisionInitialization( %s )", program_name_local ); 
    //DisplayP = XtDisplay(wafermapTool);// 08-26-2004 91722 MEM
    //WindowID = XtWindow(wafermapTool);  // form comms, client msgs

    // turn on our x error handlers. Note that we feed in our own fatal as we want to
    // try and clean up 79760 03/17/04 MEM
    evSetupX11ErrorHandlers((void*)tool_non_fatal_X11_errors, // 86384 06/08/04 MEM
                            (void*)tool_fatal_X11_errors);

    InitFMHelpServer(EV_FM_TOOL_RPC_VTV);  // 9-6-94 VG
    XmMainWindowSetAreas( mainWindow, menuBar, NULL, NULL, NULL, mainForm );  // make bx uifs work properly ....
    eow_printer_name[0] = '\0';
    
    initalize_gcm ( DisplayP, WindowID, program_name_local );  // generic gcm initialization
    //ltx_map = install_label_pixmap ( "ltx.bm", ltxLabel );
    
    // set up the icon WaferMapTool icon
    EV_SetToolXpmIcon( wafermapTool, "WaferMapTool.xpm");

   EV_SetIconTitle( wafermapTool, program_name_local, tr_sp->tcid, EV_CURTP->GetProgNumber());
   EV_SetToolTitle(XtWindow(wafermapTool), XtDisplay(wafermapTool),
                   program_name_local, tr_sp->tshost,
                   tr_sp->tcid, EV_CURTP->GetProgNumber(),
                   EV_CURTP->GetDisplayableSite());

   XtUnmanageChild(mainWindow);
   idashboard = new evm_dashboard ( mainWindow, "ltx.bm" ); // 86643
   XtManageChild(mainWindow);
   XtVaSetValues(mainWindow,
		 XmNmessageWindow, idashboard->GetWidget(EMV_D_CONTAINER),
		 NULL);

    gcm->change_window_cursor ( XtWindow(wafermapTool), GCM_CURSOR_0 );  // 8-6-93 VG
    XtVaGetValues( mainWindow, XmNbackground, &bkgColor, NULL );

    dump_selection_box_items ( waferDescBox, XmDIALOG_HELP_BUTTON, XmDIALOG_TEXT, XmDIALOG_SELECTION_LABEL, 0 );
    dump_selection_box_items ( scaleBox, XmDIALOG_HELP_BUTTON, 0, 0, 0 );
    dump_selection_box_items ( printWaferBox, XmDIALOG_HELP_BUTTON, 0, 0, 0 );
    xdef_dialog = evm_create_xdefault_dialog ( wafermapTool, gcm, program_name_local, (XtCallbackProc)update_wmt_display );
    evm_initialize_xdefault_list ();
 
    object_holder = new evm_noname ( mainWindow ); // 4-8-93 
    object_holder->set_tool_exit_function( exit_tool_really_func );
    object_holder->set_tool_load_function ( load_wmt ); 
    object_holder->set_tool_delo_function( delete_anon_object );

    vwd = new virtual_wafer; // the new container class

    XtAddEventHandler ( wafermapTool, NoEventMask, TRUE,  // install client message
       (XtEventHandler)client_message_handler,  NULL  );   // event handling function

    Atom WmDeleteWindow = XmInternAtom( DisplayP, (String)"WM_DELETE_WINDOW", False );  // fix spr.1460 4-17-94 VG
    XmAddWMProtocolCallback( wafermapTool, WmDeleteWindow, (XtCallbackProc)destroy_tool, NULL);

    SharedMemory::lock shmLock; 

    // fill up software bin color index cache
    BaseSymbol *obj_list[32000];
    EVO_Bin *xbin = NULL;
    int num = 0, objects = 0, swb = -1;
    for ( num = 0; num<32000; num++ ) obj_list[num] = NULL;  // zip list 7-29-93 VG
    objects = EV_GetObjectPtrList( obj_list, 32000, EV_BIN, NULL, (boolean)TRUE );
    for ( num = 0; num<objects; num++ )
      {
	xbin = (EVO_Bin *)obj_list[num];
	if (xbin)
	  {
	    swb = xbin->GetSoftBinNumber();
	    if ( swb >= 0 && swb < 32000 )
	      sbci[swb] = xbin->GetXColorMapIndex();
	    else if (swb == -1 )
	      sbci_m1 = xbin->GetXColorMapIndex();
	  }
      }


    XtAddCallback ( waferVSb, XmNvalueChangedCallback, (XtCallbackProc)scroll_vert, NULL );
    XtAddCallback ( waferVSb, XmNdragCallback,         (XtCallbackProc)scroll_vert, NULL );
    XtAddCallback ( waferHSb, XmNvalueChangedCallback, (XtCallbackProc)scroll_horiz, NULL );
    XtAddCallback ( waferHSb, XmNdragCallback,         (XtCallbackProc)scroll_horiz, NULL );
    XtAddEventHandler ( waferArea, ButtonPressMask | MotionNotify | Button1MotionMask | Button2MotionMask
      | Button3MotionMask | ButtonReleaseMask | ExposureMask | StructureNotifyMask
       | LeaveWindowMask | KeyPressMask | OwnerGrabButtonMask, False,
        (XtEventHandler)x_events, NULL  );

    main_list = new waferView ( gcm, waferArea, waferHSb, waferVSb );
    main_list->autoscale(); // establish a scale ...
    main_list->set_autoscale ( XmToggleButtonGetState ( autoscaleButton ) ); // get the real thing
    main_list->scale_scrollbars();
    vwd->register_view1 (main_list);

    result_view = new resultSheet(); 
    XtVaSetValues ( resultArea,
		    spreadsheetNinterface, result_view,
		    spreadsheetNvScrollBar, resultScrollBar, 
		    NULL );
    vwd->register_view2 ( result_view );
    
    
    commholder = EV_CURTP->GetCommContainer();
    if (commholder)
      {
	bin_comm = commholder->alloc_comm (parent_comm, WindowID, EVC_bin);
      }
    
    if ( parent_comm != NULL )   // check for EV_Comm object present
    {
       TR_DEBUG0( LWF_TOOL, BIT_0, 0, "enter tr_main() EV_Comm object present, do init " );
       BaseSymbol *new_wm = NULL;
       parent_comm->set_child_top_wid (WindowID);     // pop magic 6-19-92 VG
       parent_comm->register_child (WindowID);        // register child for window notifies
       parent_comm->notify_parent ( EV_CURSOR_CHANGE ); // change parent cursor to original
       new_wm = (BaseSymbol*)parent_comm->get_object_ptr();   // get data pointer  10-4-93 VG
       TR_DEBUG1 ( LWF_TOOL, BIT_1, 0,"parent_comm check to load entry object 0x%X", new_wm );
       if ( new_wm == NULL ) // not passed one, go after the active one... 6-8-95 VG
	 new_wm = EV_CURTP->GetActiveWaferMap();
       if (  new_wm )
	 object_holder->object_change_comm_own ( new_wm );
    }
    EV_CURTP->Register();  // 5-4-94 VG
    capture_test_prog_names();
    update_text_statistics(); // in wafer_support.cxx

//    comm_tracer ( parent_comm, "parent_comm" ); // dumps those wacky comm objects 2-4-92 VG
    
    reset_tool_cursor();  
    resume_processing(); // allow processing of end of test messages

}
