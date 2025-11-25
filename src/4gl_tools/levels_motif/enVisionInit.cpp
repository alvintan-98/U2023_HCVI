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

#include <mtplib/mtp_client.hxx>
#include <evx_commands.hxx>
#include "lt_globals.hxx"
#include "include/common_code.hxx"
#include "include/ev_motif_common.hxx"
#include "include/fm_tool_help.h"
#include <evm_dashboard.hxx>   //86643 the dashboard/status bar assembly
#include <evm_messagebox.hxx>  //86643 error handling dialog
#include "PrivacyEnum.h"
#include <tool_swto.hxx>
#include  <ev_signal.hxx>
#include "4gl/privacy_wrappers/IsDisplayAccessAllowed.h"

extern SwLevelsObject * swtest; // 104427 10-26-2005 MEM  

extern levels_frame *levels_obj;
//////////  graphics globals  ///////////////
Gcm          *gcm = NULL;                        // a graphics context manager
evm_noname_privacy *object_holder = NULL;
EV_Comm *parent_comm = NULL;
xdef_list *xdef_cell_head = NULL;
EV_Comm_Container *commholder=NULL; // 88214 9/21/04 VG

/////////   level specific stuff   ////////////////
char         lt_object_name[100];                // cmdline load of levels object
Levels       *levels_holder= NULL;               // holder for current levels object
EV_Comm      *dt_comm= NULL;                            // device tool comm obj
EV_Comm      *expr_comm= NULL;                       // device tool comm obj
evm_multimenu *menu_control = NULL;
//static int original_form_size = 0; // for pcp show/hide
//enVisionPcp *pcp = NULL;
evm_dashboard *idashboard = NULL; // 86643
EV_DialogContext *idialogcontext = NULL; // 86643

Time delta_click = 200;
Time oldtime_arg_obj = 0;

extern Display *DisplayP;
extern Window WindowID;

Widget evm_create_xdefault_dialog ( Widget, Gcm *, const char*, XtCallbackProc );
void evm_initialize_xdefault_list ();
void xdef_changed_cb( Widget, XtPointer, XtPointer);
void executeButton_callback(Widget, XtPointer, XtPointer call);
void delete_anon_object();

void lt_sig_handler (int sig, int code=0, sigcontext *scp=0, char *addr=0);
/****************************************************************************
 *    enVisionInit() : initialize interface for use with enVision.
 ***************************************************************************/
/*void pcp_visible ( int setting )
{
  if ( setting ) // make it so
    {
      XtVaSetValues ( bottomForm, XmNtopOffset, original_form_size, NULL );  
      XtManageChild ( pcpForm );
    }
  else // pcp hide
    {
      XtVaSetValues ( bottomForm, XmNtopOffset, original_form_size - 33, NULL );
      XtUnmanageChild ( pcpForm );
    }  
}
*/

void UpdateStatus (const char* string )  //86643 5/12/2004 VG 
{
  if (idashboard)
    idashboard->SetMessage ( string );   
}

void AlertStatus (const  char* string ) //86643 5/12/2004 VG
{
  if (idashboard)
    idashboard->SetAlertMessage ( string );   
}

void exit_tool_really_func()
{
    exit_tool_really(0);
}

void
enVisionInit(Widget, Widget shell, XtAppContext context)
{
    MTP_Client::SetContext(context);
    // DisplayP = XtDisplay(main_window); // 08-26-2004 91722 MEM
    // WindowID = XtWindow (shell);// 08-26-2004 91722 MEM
    TR_DEBUG1 ( LEVELS_TOOL, BIT_10, 0, "enVisionInit() WindowID = 0x%X ", WindowID );
    InitFMHelpServer(EV_FM_TOOL_RPC_EXPRT);
    // setup_ltx_logo_bitmap();

    //XtVaGetValues ( bottomForm, XmNtopOffset, &original_form_size, NULL ); // pcp hide

    EV_SetIconTitle(shell, program_name, tr_sp->tcid, EV_CURTP->GetProgNumber());

    // set up the icon LevelsTool icon
    EV_SetToolXpmIcon( shell, "LevelsTool.xpm");

    EV_SetToolTitle(WindowID, XtDisplay(shell),
                    program_name, tr_sp->tshost,
                    tr_sp->tcid, EV_CURTP->GetProgNumber(),
                    EV_CURTP->GetDisplayableSite());

    XtUnmanageChild(main_window);
    idashboard = new evm_dashboard ( main_window, "ltx.bm");
    {
        SharedMemory::lock shmLock;
        idashboard->SetWatermarkFile(EV_CURTP->GetWatermarkFile());
    }
    MotifCommon::SetPrivacyLabel(privacyLabel, false);
    XtManageChild(main_window);
    XtVaSetValues(main_window,
 		  XmNmessageWindow, idashboard->GetWidget(EMV_D_CONTAINER),
		  NULL);

    initalize_gcm ( DisplayP, WindowID, program_name );
    initialize_graphics(drawingArea);
    init_multimenu ( drawingArea );

    evm_create_xdefault_dialog ( shell, gcm, program_name , xdef_changed_cb );
    evm_initialize_xdefault_list ();


    object_holder = new evm_noname_privacy ( main_window );
    object_holder->set_tool_exit_function( exit_tool_really_func );
    object_holder->set_tool_load_function ( load_levels );
    object_holder->set_tool_delo_function( delete_anon_object );

    /*pcp = new enVisionPcp ( pcpForm, True ); // 1-26-00 VG
    if ( pcp )
      {
        int butts = PCPB_Start | PCPB_Reset | PCPB_Status1 | PCPB_Restart| PCPB_Custom1 ;
        pcp->select_buttons( butts, butts );
        pcp->set_label( PCPN_StartButton, "Start" ); // change displayed string
        pcp->set_label( PCPN_ResetButton, "Reset" ); // change displayed string
        pcp->set_label( PCPN_RestartButton, "Retest" ); // change displayed string
	
	pcp->set_label( PCPN_Custom1Button, "Execute Levels" ); // change displayed string
	pcp->set_gray_mask ( PCPN_Custom1Button, PCPS_Reset | PCPS_Busy );
	pcp->add_callback ( PCPN_Custom1Button, executeButton_callback, pcp );
	
        pcp->install_default_callbacks();
        pcp->set_state( PCPS_Ready );
        pcp->set_label( PCPN_StatusLabel1, "Ready" );
      }
*/
    XtAddEventHandler ( shell, NoEventMask, TRUE,  // install client message
                        (XtEventHandler)client_message_handler,  NULL  );   // event handling function

    //pcp_visible ( XmToggleButtonGetState(pcpShowButton) );

    SharedMemory::lock shmLock;    
    EV_CURTP->Register();
    if ( parent_comm != NULL ) {
        TR_DEBUG0( LEVELS_TOOL, BIT_0, 0, "enter tr_main() EV_Comm object present, do init " );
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

    commholder = EV_CURTP->GetCommContainer(); // 88214 9/21/04 VG
    if (commholder)
      {
	expr_comm = commholder->alloc_comm(parent_comm, WindowID, EVC_expr); 
	dt_comm = commholder->alloc_comm (parent_comm, WindowID, EVC_device );
      }

    reset_tool_cursor();

    EVM_configure_scrollbar ( verticalScrollBar,  levels_obj->getLocalRows(),
                              levels_obj->getCreatedRows()-2, // slider size of the scrollbar
                              1,  // step size ( arrow clicked size )
                              levels_obj->getCreatedRows()-2 );  // page increment size of scrollbar
    EVM_configure_scrollbar ( horizontalScrollBar,  levels_obj->getLocalCols(),
                              levels_obj->getCreatedCols()-2, // slider size of the scrollbar
                              1,  // step size ( arrow clicked size )
                              levels_obj->getCreatedCols()-2 );  // page increment size of scrollbar

    idialogcontext = new EV_DialogContext(main_window); // create the dialog object

}

void xdef_changed_cb( Widget, XtPointer, XtPointer)
{

   TR_DEBUG0( LEVELS_TOOL,BIT_2,0,"mt: Enter xdef_changed_cb()");

   //  printf("xdef_changed_cb called\n");

   TR_DEBUG0( LEVELS_TOOL,BIT_2,0,"mt: End xdef_changed_cb()");

}

void
levelsInit(int argc, char **argv)
{

   TR_DEBUG0 ( LEVELS_TOOL, BIT_10, 0, "levelsInit() " );
   int arg_count = 0;

   if (argc > 1) {   // Check for command line arguments for object name, etc.
      for (arg_count = 1; arg_count < argc; arg_count++) {
         if (strcmp (argv[arg_count], EV_OPT_LEVEL) == 0) {
            arg_count++;
            if (arg_count == argc) {
               ev_usage();
               lt_sig_handler(0);
            }
            else {
               strcpy (lt_object_name, argv[arg_count]);
            }
         }
         if  (strcmp (argv[arg_count], EV_OPT_COMM) == 0) {
            arg_count++;             // obtain the parent wid
            if (arg_count == argc) { // no parent wid
               ev_usage();
               return;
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
   TR_DEBUG0 ( LEVELS_TOOL, BIT_10, 0, " " );
   fprintf (stderr,"usage: LevelsTool [-options]\n");
   fprintf (stderr,"where options include:\n");
   fprintf (stderr,"-levels <levels_object_name>\n");
}

/* ******************************************************************** */
/*                          lt_sig_handler                              */
/* ******************************************************************** */
void lt_sig_handler (int sig, int code, sigcontext *scp, char *addr)
{
   TR_DEBUG0 ( LEVELS_TOOL, BIT_10, 0, "lt_sig_handler () enter " );
   static int already_been_here = 0;
   if (already_been_here == 0)// 83895 3-10-04 MEM
   {
       already_been_here++;

        //log crash to file (if this was a crash)
        switch (sig)
          {
            case EV_X_FATAL_ERROR_SIGNAL : // comes from our X error handler.
            case 0 :       // called directly
            case SIGHUP :
            case SIGINT :
            case SIGTERM :
            case SIGPIPE : // these are not crashes
              break;
            default :// 83895 3-10-04 MEM - ACK-ACK-ACK this was missing!
                std::string mystack;
                if ( TR_DEBUG ( TRIGGER_TOOL, BIT_31, 0 ) ) 
                {
                  evm_get_stack(sig,mystack); // stack collection 145836 MEM
                }
                ev_mtbfErrorLog(sig, "crash", "levelsTool", mystack.c_str() );            
            break;

          }
    
       SharedMemory::lock shmLock;
       sur_main_rtm.set_exit_stack (sig,code,scp,addr);
       if (sig == SIGSEGV || sig == SIGBUS) tr_cleanup();
       exit_tool_really(sig);
   }
   else 
   {
       exit(0);
   }

   TR_DEBUG0 ( LEVELS_TOOL, BIT_10, 0, "lt_sig_handler () exit " );
}

/* ******************************************************************** */
/*                             lt_cleanup                               */
/* ******************************************************************** */
void lt_cleanup ()
{
    TR_DEBUG0 ( LEVELS_TOOL, BIT_10, 0, "lt_cleanup () enter " );

    SharedMemory::lock shmLock;

    // notify the test tool comm object that the child is NULL
    if(EV_CURTP) EV_CURTP->UnRegister(); //LTXun06839 get rid of bad windows 10-1-99 VG
    if (object_holder) // 08-26-2004 91722 MEM
    {
        BaseSymbol *current_obj = object_holder->get_object();
        if ( current_obj ) 
        {
           if ( current_obj->AmIRegistered() )
           {
             TR_DEBUG0 ( LEVELS_TOOL, BIT_10, 0, "lt_sig_handler() current_obj->UnRegister()" );
             current_obj->UnRegister (); // unregister object
           }
        }
    }
 
    //if (levels_holder)
   // {
   //     TR_DEBUG0 ( LEVELS_TOOL, BIT_10, 0, "lt_sig_handler () levels_holder->UnRegister()" );
   //     levels_holder->UnRegister();
  //  }
    
    // 08-26-2004 91722 MEM
    //  SPR155972 8.01.2015 Lidia
    if ( parent_comm != NULL && parent_comm->get_child_wid())
	parent_comm->unregister_child( parent_comm->get_child_wid() ); // stopping this instance of the tool

    commholder = EV_CURTP->GetCommContainer(); // 88214 9/17/04 VG
    if ( commholder )
      {
		if ( expr_comm && parent_comm != NULL) {
			expr_comm->set_parent_comm(0);
			expr_comm->set_parent_wid(parent_comm->get_parent_wid());
		}
		if ( dt_comm && parent_comm != NULL ) {
			dt_comm->set_parent_comm(0);
			dt_comm->set_parent_wid(parent_comm->get_parent_wid());
		}
	commholder->dealloc_comm (parent_comm );
	expr_comm = NULL;
	dt_comm = NULL;
	parent_comm = NULL;
      }   
     
    if ( gcm ) { delete gcm; gcm = NULL; }
    if ( object_holder ) { delete object_holder; object_holder = NULL; }
    if ( menu_control ) { delete menu_control; menu_control = NULL; }
    if (idashboard) delete idashboard; idashboard = NULL; // 86643
	if (idialogcontext ) delete idialogcontext; idialogcontext = NULL; // 86643
    
    TR_DEBUG0 ( LEVELS_TOOL, BIT_10, 0, "lt_cleanup () exit " );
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

  // fprintf(stderr, "exit_tool_really levelsTools %d and %d\n", 
  //              (int)DisplayP, (int)WindowID);

   TR_DEBUG0 ( LEVELS_TOOL, BIT_10, 0, "exit_tool_really() enter ( no exit...) " );
   static int exit_tool_sema= 0;
      
   if (!exit_tool_sema && DisplayP) { // 08-26-2004 91722 MEM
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
   
         lt_cleanup();

     }
     if (tmp_display) XCloseDisplay(tmp_display);  // close the tmp display.
     // 08-26-2004 91722 MEM
     tmp_display = NULL;
     if (DisplayP) XCloseDisplay(DisplayP); 
     DisplayP = NULL;

     tr_cleanup ();

   }
   exit(0);
}

void
load_levels( BaseSymbol *basesymbol_ptr )
{
   TR_DEBUG1 ( LEVELS_TOOL, BIT_8, 0, "load_levels ( 0x%X )", basesymbol_ptr );
   BaseSymbol *current_obj = object_holder->force_get_object();
   if ( current_obj ) {
      SharedMemory::lock shmLock;
      TR_DEBUG2 ( LEVELS_TOOL, BIT_8, 0, "load_levels ( 0x%X ) current_wft = 0x%X",
          basesymbol_ptr, current_obj );
      if ( current_obj->AmIRegistered() )
         current_obj->UnRegister (); // unregister object
   }
   if ( basesymbol_ptr == NULL ) { // no context, clear everything
      TR_DEBUG2 ( LEVELS_TOOL, BIT_8, 0, "load_levels ( 0x%X ) current_obj = 0x%X, clearing context",
             basesymbol_ptr, current_obj );
      current_obj = NULL;
      set_message_text ( objNameText, NULL );
      set_message_text( alwaysExecTextField, NULL); // 156720 5/12/2015 MEM
      set_message_text( commandTextField, NULL );
      MotifCommon::SetPrivacyLabel(privacyLabel, false);
   }
   else { // new context
      SharedMemory::lock shmLock;
      Levels *levels = ( Levels* )basesymbol_ptr;
      stgcore::Privacy derivedPrivacy = levels->GetDerivedPrivacy();
      bool isPrivate = !stgcore::PrivacyWrappers::IsDisplayAccessAllowed((BaseSymbol *) levels);
      std::string name = levels->GetName()?:"";
      set_message_text( commandTextField, NULL );
      TR_DEBUG2 ( LEVELS_TOOL, BIT_8, 0,
         "load_levels ( 0x%X ) current_obj = 0x%X, loading context", basesymbol_ptr, levels );
      levels->Register();  // register object

      if (levels)
      {
         std::string status = "";
         if (isPrivate)
            status = "Object is set to Private and is not viewable";
         UpdateStatus (status.c_str());
         MotifCommon::SetPrivacyLabel(privacyLabel, derivedPrivacy == stgcore::Privacy::Private);
      }
      else
         UpdateStatus ("");

      // if object is set to Private, set to BaseSymbol Levels or nullptr
      // will need to be updated later if it is nullptr to maintain ownership in levels_obj
      levels = (object_holder->is_object_accessible() ? ( Levels* )basesymbol_ptr : nullptr);
      levels_obj->setLevels(levels);

      set_message_text ( objNameText, name.c_str() );
      MotifCommon::SetPrivacyLabel(privacyLabel, derivedPrivacy == stgcore::Privacy::Private);
      levels_obj->update_levels_frame();
      levels_obj->updateAlwaysExecExpr(); // 156720 5/12/2015 MEM

      // if levels is set to nullptr, it means that the object is set to Private and levels_obj now contains a nullptr
      // we want to set it back to it's original BaseSymbol to maintain the levels_obj ownership
      if (levels == nullptr)
      {
         levels = ( Levels* )basesymbol_ptr;
         levels_obj->setLevels(levels);
      }
  }
}

// callback for object finder dialog box defined in ev_motif_common.hxx
void got_object ( Widget, XtPointer, XmSelectionBoxCallbackStruct *callback_data )
{
   TR_DEBUG0 ( LEVELS_TOOL, BIT_10, 0, "got_object () " );
   char *string = NULL;
   char buffer [1024];
   XmStringGetLtoR ( callback_data->value, XmSTRING_DEFAULT_CHARSET, &string );

   establish_context ( string );

   if (object_holder->is_object_accessible())
   {
      set_message_text ( objNameText, string );
      sprintf ( buffer, "Loaded Levels object %s", EV_NS(string) );
   }
   else
      sprintf ( buffer, "Object is set to private and is not viewable: %s", EV_NS(string) );
   UpdateStatus (buffer);
   XtFree ( string );
   reset_tool_cursor ();
}

void
establish_context ( const char *new_name )
{

   SharedMemory::lock shmLock;
   TR_DEBUG1 ( LEVELS_TOOL, BIT_8, 0, "establish_context(%s)", new_name );

   Levels *levels = (Levels*) TR_FindSymbol(new_name, EV_LEVELS);
   if (levels)
      object_holder->object_change_tool_own ( (BaseSymbol *)levels );
   else {
     EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // MEM 146032 01-15-2013 Tell who ever is listening to stop listening
     EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 02-25-2013 So no other messages are sent
     XFlush(gcm->get_display());            // now flush that message out quickly

     levels = new(BASE_SHMINFO) Levels ( new_name );

     EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 02-25-2013 So no other messages are sent
     EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// MEM 146032 01-15-2013 Tell who ever is listening to START listening
                                                         // Note that we're sort of hacking this but, we want the flow tool
                                                         // to reread the subflow when this message is recieved
     XFlush(gcm->get_display());            // now flush that message out quickly

     object_holder->object_change_tool_own ( (BaseSymbol *)levels );
   }

}

void
set_message_text ( Widget w, const char* string ) // 8-4-93 VG
{
  TR_DEBUG0 ( LEVELS_TOOL, BIT_10, 0, "set_message_text() " );
  if ( string == NULL ) 
    XmTextSetString( w, (char*)"" );
  else 
    XmTextSetString( w, (char*)string );
}
 
void
reset_tool_cursor ()
{
   TR_DEBUG0 ( LEVELS_TOOL, BIT_10, 0, "reset_tool_cursor () " );

   XUndefineCursor( DisplayP, WindowID );
   XFlush( DisplayP );

}

void set_watch_cursor()
{
  if (gcm)
    gcm->change_window_cursor( WindowID, GCM_CURSOR_0 );
   XFlush( DisplayP );
}
