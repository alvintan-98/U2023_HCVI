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

#include "tool_globals.hxx"
#include "include/evm_multimenu.hxx"
#include "include/common_code.hxx"
#include "include/ev_motif_common.hxx"
#include "include/fm_tool_help.h"
#include <evm_dashboard.hxx>   //86643 the dashboard/status bar assembly
#include "../common_motif/signal_handler.h"
#include "include/PinState.hxx"

BaseSymbol *obj_list[32000];

void set_message_text ( Widget, const char* );

EVO_PinState *pinstate_holder = NULL;
Gcm *gcm = NULL;
EV_Comm *parent_comm = NULL;
evm_noname *object_holder = NULL;
char pinstate_object_name[100];
extern evm_multimenu *menu_control_pinstate;
extern pinstate_frame *pinstate_obj;
evm_dashboard *idashboard = NULL; // 86643
EV_Comm_Container *commholder = NULL; // 88214 9/22/04 VG

Widget evm_create_xdefault_dialog ( Widget, Gcm *, const char*, XtCallbackProc );
void evm_add_xdefault_resource ( base_program_resource_object *app_resource );
void evm_initialize_xdefault_list ();
void evm_destroy_xdefault_dialog ();
void xdef_changed_cb( Widget, XtPointer, XtPointer);
void setup_bitmap(Widget w, char *name);
void initalize_gcm ( Display *, Window );
void exit_tool_really(int sig = 0);
void setup_graph_button_bitmap();
extern void initialize_pinstate();
extern void init_menu_pinstate();
void ev_usage();
void reset_tool_cursor();
void load_pinstate( BaseSymbol * );
extern void establish_context ( char * );
extern void client_message_handler( Widget widget, XtPointer client_data, XEvent *event );
extern void commandTextField_callback(Widget, XtPointer, XtPointer);
void delete_anon_object(); // val_SUSTAINING_79759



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

void
reset_tool_cursor()
{

   XUndefineCursor( DisplayP, WindowID );
   XFlush( DisplayP );
}

void set_watch_cursor()
{
  if (gcm)
    gcm->change_window_cursor( WindowID, GCM_CURSOR_0 );
  XFlush( DisplayP );
}


void exit_tool_really_func()
{
    exit_tool_really();
}

void enVisionInitialization ( const char *program_name_local, Widget shell )
{

   TR_DEBUG0( OPERATOR_TOOL,BIT_2,0,"pinStateTool: Enter enVisionInitialization()");

   int slider_size = 0, page_size = 0;
   //DisplayP = XtDisplay(shell);// 08-26-2004 91722 MEM
   //WindowID = XtWindow (shell);

   InitFMHelpServer(EV_FM_TOOL_RPC_EXPRT);

   EV_SetIconTitle(shell, program_name_local, tr_sp->tcid, EV_CURTP->GetProgNumber());

   // set up the icon PinStateTool icon
   EV_SetToolXpmIcon( shell, "PinStateTool.xpm");

   EV_SetToolTitle(XtWindow(shell), XtDisplay(shell),
                   program_name_local, tr_sp->tshost,
                   tr_sp->tcid, EV_CURTP->GetProgNumber(),
                   EV_CURTP->GetDisplayableSite());

   XtUnmanageChild(main_window);
   idashboard = new evm_dashboard ( main_window, "ltx.bm" ); // 86643
   XtManageChild(main_window);
   XtVaSetValues(main_window,
		 XmNmessageWindow, idashboard->GetWidget(EMV_D_CONTAINER),
		 NULL);
   
   initalize_gcm ( DisplayP, WindowID );
   initialize_pinstate();
   init_menu_pinstate();
   evm_create_xdefault_dialog ( shell, gcm, program_name_local , xdef_changed_cb );
   evm_initialize_xdefault_list ();

   object_holder = new evm_noname ( main_window );
   object_holder->set_tool_exit_function( exit_tool_really_func );
   object_holder->set_tool_load_function ( load_pinstate );
   object_holder->set_tool_delo_function ( delete_anon_object ); 

   XtAddEventHandler ( shell, NoEventMask, TRUE,  // install client message
      (XtEventHandler)client_message_handler,  NULL  );   // event handling function

   SharedMemory::lock shmLock;
   if ( parent_comm != NULL ) {
      TR_DEBUG0( LWF_TOOL, BIT_0, 0, "enter tr_main() EV_Comm object present, do init " );
      SharedMemory::lock shmLock;
      parent_comm->set_child_top_wid (WindowID);
      parent_comm->register_child (WindowID);
      parent_comm->notify_parent ( EV_CURSOR_CHANGE );

   }
   if ( parent_comm != NULL ) {
      BaseSymbol *object_ptr = (BaseSymbol *)parent_comm->get_object_ptr();
      if ( object_ptr != NULL ) {
	object_holder->object_change_comm_own ( object_ptr );
      }
   }
   reset_tool_cursor();

        if (pinstate_obj->getCreatedRows() > 2) {
           slider_size = page_size = pinstate_obj->getCreatedRows()-2;
           EVM_configure_scrollbar ( pinstateVScrollBar,  pinstate_obj->getLocalRows(),
              slider_size, // slider size of the scrollbar
              1,  // step size ( arrow clicked size )
              page_size );  // page increment size of scrollbar
        }
	/* BQ
        if (pinstate_obj->getCreatedCols() > 2) {
           slider_size = page_size = pinstate_obj->getCreatedCols()-2;
           EVM_configure_scrollbar ( pinstateHScrollBar, pinstate_obj->getLocalCols(), // maximum value of the scrollbar
              slider_size, // slider size of the scrollbar
              1,    // step size ( arrow clicked size )
              page_size );    // page increment size of scrollbar
        }
	*/

   TR_DEBUG0( OPERATOR_TOOL,BIT_2,0,"pinStateTool: End enVisionInitialization()");

}

void xdef_changed_cb( Widget, XtPointer, XtPointer)
{

   TR_DEBUG0( OPERATOR_TOOL,BIT_2,0,"pinStateTool: Enter xdef_changed_cb()");

   pinstate_obj->update();
   pinstate_obj->draw_list();

   TR_DEBUG0( OPERATOR_TOOL,BIT_2,0,"pinStateTool: End xdef_changed_cb()");

}

void
set_message_text ( Widget w, const char* string ) // 8-4-93 VG
{

   char buffer[1024];
   TR_DEBUG0( OPERATOR_TOOL,BIT_2,0,"pinStateTool: Enter set_message_text()");

   if (w == commandTextField) {
      XtRemoveCallback(w, XmNmodifyVerifyCallback, commandTextField_callback, (XtPointer)0);
   }
   if ( string == NULL ) {
      *buffer = '\0';
   }
   else {
   // AlexK spr76445, 8/2003, it is possible for the expression and/or its value to
   // contain format specifiers, so added "%s" format to the sprintfs below.
      sprintf(buffer, "%s", string);
   }
   if ( XmIsTextField(w) ) {
      XmTextFieldSetString( w, buffer );
   }
   else if ( XmIsText(w) ) {
      XmTextSetString( w, buffer );
   }
   if (w == commandTextField) {
      XmTextFieldSetInsertionPosition(w, XmTextFieldGetLastPosition(w));
      XtAddCallback(w, XmNmodifyVerifyCallback, commandTextField_callback, (XtPointer)0);
   }

   TR_DEBUG0( OPERATOR_TOOL,BIT_2,0,"pinStateTool: End set_message_text()");

}

void
exit_tool_really(int sig)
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

  // fprintf(stderr, "exit_tool_really pinStateTool %d and %d\n", 
  //              (int)DisplayP, (int)WindowID);

   TR_DEBUG0( OPERATOR_TOOL,BIT_2,0,"pinStateTool: Enter exit_tool_really()");
   static int exit_tool_sema = 0;
      
   if (!exit_tool_sema && DisplayP) {// 08-26-2004 91722 MEM
     exit_tool_sema = 1;
     if (swtest != NULL) // 104427 10-26-2005 MEM
     {
       delete swtest;
       swtest = NULL;
     }
     
     if (main_window){// 08-26-2004 91722 MEM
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
	   //  SPR155972 8.01.2015 Lidia
           if ( parent_comm && parent_comm->get_child_wid()) 
	     parent_comm->unregister_child( parent_comm->get_child_wid() ); // stopping this instance of the tool

	   commholder = EV_CURTP->GetCommContainer();
	   if (commholder)
	     {
	       commholder->dealloc_comm(parent_comm);
	       parent_comm = NULL;
	     }    
	   
           if ( object_holder ) {// 08-26-2004 91722 MEM
               BaseSymbol *current_obj = object_holder->get_object();
               if ( current_obj ) {
                  if ( current_obj->AmIRegistered() )
                     current_obj->UnRegister (); // unregister object
               }
           }
           if (pinstate_obj)              {delete pinstate_obj;pinstate_obj=NULL;}
           if ( gcm )                     {delete gcm;gcm=NULL;}
           if ( object_holder )           {delete object_holder;object_holder=NULL;}
           if ( menu_control_pinstate )   {delete menu_control_pinstate;menu_control_pinstate=NULL;}
           if (idashboard) delete idashboard; idashboard = NULL; // 86643 

     }
     if (tmp_display) XCloseDisplay(tmp_display);  // close the tmp display.
     tmp_display = NULL;// 08-26-2004 91722 MEM

     if (DisplayP) XCloseDisplay(DisplayP);
     DisplayP = NULL;
     tr_cleanup(); 
   }
   exit(0);
}

void initalize_gcm ( Display *dpy, Window wid )  // generic gcm initialization
{

   TR_DEBUG0( OPERATOR_TOOL,BIT_2,0,"pinStateTool: Enter initalize_gcm()");

   if ( wid == 0 ) return;
   if ( gcm != NULL ) return;
   //WindowID = wid;// 08-26-2004 91722 MEM
   //DisplayP = dpy;
   if ( gcm == NULL ) gcm = new Gcm;   // make a Graphics Context Manager
   if ( gcm )
   {
      gcm->set_display(dpy);
      gcm->set_screen ( DefaultScreen( gcm->get_display() ));
      gcm->set_planes( XDisplayPlanes ( gcm->get_display(), gcm->get_screen() ));
      gcm->set_cmap( DefaultColormap( gcm->get_display(), gcm->get_screen() )); 
      if ( gcm->get_planes() > 1 ) gcm->color_init(); // color initialization
      else   gcm->mono_init();

      gcm->init_font ( GCM_FONT_1, gcm->get_display(), "variable", "mainFont", program_name );

      gcm->init_font ( GCM_FONT_0, gcm->get_display(), "variable", "xdefFont", program_name );

      gcm->init_color( GCM_COLOR_0, gcm->get_display(), gcm->get_cmap(),
        "#F3E4C5", "cellSelect", program_name, GCM_BLACK );

      gcm->init_color( GCM_COLOR_1, gcm->get_display(), gcm->get_cmap(),
        "#000000", "cellForeground", program_name, GCM_BLACK );

      gcm->init_color( GCM_COLOR_2, gcm->get_display(), gcm->get_cmap(),
        "#B6AEA6", "readOnlyColor", program_name, GCM_BLACK );

      gcm->init_color( GCM_COLOR_3, gcm->get_display(), gcm->get_cmap(), //129372
        "#DBECFC", "headingBackground", program_name, GCM_BLACK );




      gcm->init_gc ( -1, wid, GCM_FONT_0, 0 );   // init all GCs

      gcm->scan_Xdefaults ( program_name );

      gcm->change_font_in_gc ( GCM_FONT_0, GCM_0 );
      gcm->change_font_in_gc ( GCM_FONT_0, GCM_1 );
      gcm->change_font_in_gc ( GCM_FONT_0, GCM_2 );
      gcm->init_standard_cursor ( GCM_CURSOR_0, gcm->get_display(), WindowID, XC_watch );
      gcm->init_standard_cursor ( GCM_CURSOR_1, gcm->get_display(), WindowID, XC_dotbox );
      gcm->init_standard_cursor ( GCM_CURSOR_2, gcm->get_display(), WindowID, XC_icon );
      gcm->init_standard_cursor ( GCM_CURSOR_3, gcm->get_display(), WindowID, XC_sb_v_double_arrow );
      gcm->init_standard_cursor ( GCM_CURSOR_4, gcm->get_display(), WindowID, XC_sb_h_double_arrow );

  }

  TR_DEBUG0( OPERATOR_TOOL,BIT_2,0,"pinStateTool: End initalize_gcm()");

}

void
PinStateInit(int argc, char **argv)
{

   int arg_count = 0;
   TR_DEBUG0( OPERATOR_TOOL,BIT_2,0,"pinStateTool: Enter PinStateInit()");

   if (argc > 1) {   // Check for command line arguments for object name, etc.
      for (arg_count = 1; arg_count < argc; arg_count++) {
         if (strcmp (argv[arg_count], EV_OPT_PINSTATE) == 0) {
            arg_count++;
            if (arg_count == argc) {
               ev_usage();
               tool_sig_handler(0);
            }
            else {
               strcpy (pinstate_object_name, argv[arg_count]);
            }
         }
         if  (strcmp (argv[arg_count], EV_OPT_COMM) == 0) {
            arg_count++;             // obtain the parent wid
            if (arg_count == argc) { // no parent wid
               ev_usage();
               exit_tool_really();
               exit(1);
            }
            else {
               EV_CommPtr tt_shmptr (argv[arg_count]);
               parent_comm = tt_shmptr.dref();
            }
         }
      }
   }

}

/* ******************************************************************** */
/*                             ev_usage                                 */
/* ******************************************************************** */
void ev_usage()
{
   fprintf (stderr,"usage: PinStateTool [-options]\n");
   fprintf (stderr,"where options include:\n");
   fprintf (stderr,"-pinstate <pinstate_object_name>\n");
}


void load_pinstate( BaseSymbol *basesymbol_ptr )
{

   SharedMemory::lock shmLock;
   TR_DEBUG1( OPERATOR_TOOL,BIT_2,0,"pinStateTool: Enter load_pinstate(0x%X)", basesymbol_ptr );

   BaseSymbol *current_obj = object_holder->get_old_object(); // 3-31-95 VG
   if ( current_obj ) {
      if ( current_obj->AmIRegistered() )
         current_obj->UnRegister (); // unregister object
   }
   if ( basesymbol_ptr == NULL ) { // no context, clear everything
      current_obj = NULL;
      set_message_text ( objNameText, "" );
      pinstate_obj->setPinstate(NULL);            // 3-31-95 VG
   }
   else { // new context
      EVO_PinState *pinstate = ( EVO_PinState* )basesymbol_ptr;
      set_message_text ( objNameText, pinstate->GetName() );
      pinstate->Register();  // register object
      pinstate_obj->setPinstate(pinstate);
      pinstate_obj->regen_flat_loadpins( (Loadboard *)EV_CURTP->GetActiveLoadboard() );  // 3-31-95 VG
      pinstate_obj->setPinstate(pinstate);
  }

}

void got_object ( Widget, XtPointer, XmSelectionBoxCallbackStruct *callback_data )
{
   SharedMemory::lock shmLock;     // get semaphore
   char *string = NULL;
   XmStringGetLtoR ( callback_data->value, XmSTRING_DEFAULT_CHARSET, &string );

   establish_context ( string );
   set_message_text ( objNameText, string );
   UpdateStatus( "Loaded object" );  // 8-4-93 VG
   XtFree ( string );
}

void
establish_context ( char *new_name )
{
   TR_DEBUG1( OPERATOR_TOOL,BIT_2,0,"pinStateTool: establish_context (%s)", new_name  );

   SharedMemory::lock shmLock;
   EVO_PinState *pinstate = NULL;

   if ( pinstate = (EVO_PinState*) TR_FindSymbol ( new_name, EV_PIN_STATE ) )
      object_holder->object_change_tool_own ( (BaseSymbol *)pinstate );
   else {
     EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // MEM 146032 01-15-2013 Tell who ever is listening to stop listening
     EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 02-25-2013 So no other messages are sent
     XFlush(gcm->get_display());            // now flush that message out quickly

     pinstate = new(BASE_SHMINFO) EVO_PinState ( new_name );

      EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 02-25-2013 So no other messages are sent
      EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// MEM 146032 01-15-2013 Tell who ever is listening to START listening
                                                         // Note that we're sort of hacking this but, we want the flow tool
                                                         // to reread the subflow when this message is recieved
      XFlush(gcm->get_display());            // now flush that message out quickly

      object_holder->object_change_tool_own ( (BaseSymbol *)pinstate );
   }

}

