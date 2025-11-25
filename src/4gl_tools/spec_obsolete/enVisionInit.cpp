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

#include <tool_globals.hxx>
#include "include/motif_common.hxx"
#include "include/common_code.hxx"
#include "include/evm_noname.hxx"
#include "include/fm_tool_help.h"
#include <evm_dashboard.hxx>   //86643 the dashboard/status bar assembly
#include <time.h>
#include "PrivacyEnum.h"

#define CLIENT_DATA(x) ((window_notify_data_field *)&((x)->xclient.data))

#define TIME_OUT 1.0  // num seconds
EV_Comm *parent_comm = NULL;
EV_Comm *expr_comm = NULL;
Gcm *gcm = NULL;
enum ev_ExprDisplayMode ExprMode = ev_ShowExpr;
ev_SiteNumber siteNumber = 1;
static int already_been_here = 0;  // Ivy magic, dont touch !
evm_noname_privacy *mask_holder = NULL;
evm_noname_privacy *spec_holder = NULL;
Pixmap ltx_bm_pixmap = None;
Widget searchp_box = NULL;
Widget specasenteredButton = NULL;
Widget specsortedButton = NULL;
Widget allparametersButton = NULL;
evm_dashboard *idashboard = NULL; // 86643
EV_Comm_Container *commholder = NULL; // 88214 9/21/04 VG
static char *overlay_spec_name = NULL, *overlay_mask_name = NULL;

extern spec_frame *spec_obj;  // defined in bgo.cxx
void client_message_handler( Widget, XtPointer, XEvent *event );
Widget evm_create_xdefault_dialog ( Widget, Gcm *, const char*, XtCallbackProc );
void evm_add_xdefault_resource ( base_program_resource_object *app_resource );
void evm_destroy_xdefault_dialog ();
void evm_initialize_xdefault_list ();
void exit_tool_really();
void initalize_gcm ( Display *, Window, const char * );
void initialize_spec();
void set_message_text ( Widget, const char* );
void setup_bitmap(Widget w, char *name);
void setup_specparam();
void tool_cleanup();
void tool_sig_handler(int sig, int code=0, sigcontext *scp=0, char *addr=0);
void xdef_changed_cb( Widget, XtPointer, XtPointer);
void holder_loads_spec ( BaseSymbol *basesymbol_ptr );  // in spec_support.cxx,  5-9-95 VG
void holder_loads_mask ( BaseSymbol *basesymbol_ptr );  // in spec_support.cxx, 5-9-95 VG
void ChangeSiteID( ev_SiteNumber );
void exit_tool( Widget, int );
void change_pfilter(Widget, XtPointer, XtPointer);  // in callbacks.cxx
extern Boolean enVision_site_locked();  // LTXtr14708 
void delete_anon_spec();
void delete_anon_mask();

void show_dialog ( Widget dialog ) // incorporates bquinn fix for disappeared boxes due to motif bug.
{
    XtUnmanageChild ( dialog ); // bquinn fix
    XtManageChild ( dialog );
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

void set_message_text ( const char* string ) 
{
  UpdateStatus (string );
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

void process_input_arg ( int argc, char **argv ) // in enVisionInit.cxx
{
   TR_DEBUG0( SPEC_TOOL, BIT_0, 0, "specTool process_input_arg()" );
   if ( argc > 1 )     // Check for command line arguments for object name, etc.
   {
      for ( int arg_count = 1; arg_count<argc; arg_count++ )
      {
         if  (strcmp (argv[arg_count], "-shmptr" ) == 0 )
         {
            arg_count++;
            TR_DEBUG1 ( SPEC_TOOL, BIT_0, 0, "SpecTool option -shmptr : EV_Comm = %s", argv[arg_count]);
            EV_CommPtr ss ( argv[arg_count] );  // contruct a shmptr from input
            parent_comm = ss.dref();
            TR_DEBUG1 ( SPEC_TOOL, BIT_0, 0, "specTool  -shmptr, parent_comm = 0x%X", parent_comm );
         }
      }
   }
}

BaseSymbol *where_is_spec ( BaseSymbol *parameter ) // 5-24-95 VG
{
    SharedMemory::lock shmLock;
    BaseSymbol *obj_list[32000];
    int num = 0, ii = 0, jj = 0, pms = 0;
    
    for ( num = 0; num<32000; num++ ) obj_list[num] = NULL;
    
    num = EV_GetObjectPtrList( obj_list, 32000, EV_SPEC, NULL, (boolean)TRUE );

    for ( ii=0; ii<num; ii++ )
    {
        EVO_Spec *spec = ( EVO_Spec*) obj_list[ii];
        pms = spec->NumberOfParameters();
        for ( jj= 0; jj< pms; jj++)
        {
            if ( parameter == spec->GetParameter(jj) )
                return ( obj_list[ii] );
        }
    }
    return ((BaseSymbol*)NULL);
}

BaseSymbol *where_is_mask ( BaseSymbol *parameter ) // 9-1-95 VG
{
    SharedMemory::lock shmLock;
    int num = 0, pms = 0;

    if ( parameter )
    {
        pms = parameter->NumAncestors();
        for ( num = 0; num<pms; num++ )
        {
            if ( parameter->GetAncestor(num) )
            {
                if ( parameter->GetAncestor(num)->GetType() == EV_MASK )
                {
                    return ((BaseSymbol*)parameter->GetAncestor(num) );
                }
            }
        }
    }
    return ( NULL );
}

BaseSymbol *where_is_maskspec ( BaseSymbol *masko ) // 10-6-95 VG
{
    SharedMemory::lock shmLock;
    if ( masko == NULL ) return ( NULL ); 
    
    EVO_Mask *mask = (EVO_Mask*) masko;
    EVO_ParameterMask *pm = mask->GetParameterMask(0);  // LTXtr05224, LTXtr05823 examined mask doesnt load spec,
    if ( pm )                                           // as suggested by Mike Carney.
    {
         EVO_Parameter *param = pm->GetParam();
         if ( param )
         {
            return ( (BaseSymbol *)param->GetParentSpec() );
         }
    }
    return ( NULL );
}
// predicate returns true if the xevent in arg matches the xevent in event
extern "C" Bool predicate( Display * , XEvent *event, XPointer arg)
{
    Bool matches = False;
    if (arg && event)
    {
        XEvent *event_to_match = (XEvent*)arg;
        if (event->type == ClientMessage)
        {
            int16 message1 = CLIENT_DATA(event)->param1;
            int16 message2 = CLIENT_DATA(event)->param2;
            int16 message3 = CLIENT_DATA(event)->param3;
            int16 message4 = CLIENT_DATA(event)->param4;
            
            int16 message_to_match1 = CLIENT_DATA(event_to_match)->param1;
            int16 message_to_match2 = CLIENT_DATA(event_to_match)->param2;
            int16 message_to_match3 = CLIENT_DATA(event_to_match)->param3;
            int16 message_to_match4 = CLIENT_DATA(event_to_match)->param4;
            
            matches = ( (event_to_match->xclient.window == WindowID)  &&
                        (message_to_match1 == message1) && (message_to_match2 == message2) &&
                        (message_to_match3 == message3) && (message_to_match4 == message4) );
                  
            // for informational purposes to see all messages    
            TR_DEBUG2 (SPEC_TOOL,(BIT_13) ,0, "%s ClientMessage %s",
                          matches?"gobbling":"", 
                          EV_Name_ev_action(message1) );   
                          
            // to only see gobbles                          
            if (matches) 
            {
                TR_DEBUG1(SPEC_TOOL,(BIT_15), 0, 
                                    "gobbling ClientMessage %s",
                                    EV_Name_ev_action(message1) );     
            }             
        }            
    }
    return matches;
}
void client_message_handler( Widget, XtPointer, XEvent *event )
{
    if ( event->type != ClientMessage )
    {
        TR_DEBUG0( SPEC_TOOL, BIT_1, 0, "Ouch, that wasnt a client message !!!" );
    }
    else
    {
        int16 message1 = ((window_notify_data_field *)&event->xclient.data)->param1;
        int16 message2 = ((window_notify_data_field *)&event->xclient.data)->param2;
        int16 message3 = ((window_notify_data_field *)&event->xclient.data)->param3;
        int16 message4 = ((window_notify_data_field *)&event->xclient.data)->param4;
        TR_DEBUG9( SPEC_TOOL, BIT_1, 0,
                   "specTool client message ( %s %d(0x%X), %d(0x%X), %d(0x%X), %d(0x%X) )",
                   EV_Name_ev_action(message1), message1, message1,
                   message2, message2, message3, message3, message4, message4 );
         // remove the rest of extactly same messages
        // remove the rest of extactly same messages
        // remove the rest of extactly same messages
        // set a timer for how long we're going to look
        time_t start_time, current_time;
        start_time = current_time = time(NULL);
        
        // get the starting queue length
        int queue_len = QLength( gcm->get_display() );
        int starting_queue_length = queue_len;
        
        // while there is something in the queue, and we haven't gone past the original queue
        // length, and we haven't expired the time out, and we're still pulling things out
        // then keep looking for matches
        while ( queue_len > 0 && starting_queue_length > 0 
                && difftime(current_time, start_time) < TIME_OUT)
        {
            XEvent next_event;
        
            // XCheckIfEvent return true if we had a match in the queue -- false otherwise      
            if (XCheckIfEvent( gcm->get_display(), &next_event, 
                                (*::predicate), (XPointer)event))
            {
                starting_queue_length--; // remove one for the one we just pulled out
            }
            else
            {
                break; // there are no more matches so get on with it.
            }
            queue_len = QLength( gcm->get_display() );
            current_time = time(NULL);
        } 
        switch (message1)
        {
          case EV_DISPLAY_SITE_CHANGE: // multisite work
          {
              TR_DEBUG1 ( SPEC_TOOL, BIT_18, 0, "specTool client message EV_DISPLAY_SITE_CHANGE (%d)",
                          EV_CURTP->GetDisplayableSite() );
	      if(enVision_site_locked()) break; // LTXtr14708
              ChangeSiteID( EV_CURTP->GetDisplayableSite() );
              spec_obj->update();
              spec_obj->draw_list();
              TR_DEBUG2 ( SPEC_TOOL, BIT_18, 0, "specTool draw_list() clientmsg-site changein  %s, line: %d",
                           __FILE__, __LINE__ );
          }
          break;
          case EV_CURSOR_CHANGE:
            reset_tool_cursor(); 
            break;
          case  EV_GLOBAL_REFRESH:
	    {
            // deleting a spec or mask object will cause an EV_GLOBAL_REFRESH to occur.
            // because of this, by the time we hit here, the spec or mask objects will no longer be in shared memory
            // added additional checking and handling to ensure crashing does not happen
            BaseSymbol* specCheck = nullptr;
            BaseSymbol* maskCheck = nullptr;
            {
		        SharedMemory::lock shmLock;
                specCheck = TR_FindSymbol(XmTextGetString(specText));
                maskCheck = TR_FindSymbol(XmTextGetString(maskText));
            }
            if (specCheck != nullptr)
                spec_holder->object_change_comm_own(spec_holder->force_get_object());
            else
            {
		        spec_holder->clear_object_reference();
                set_motif_text(specText, "");
                spec_obj->set_spec_ptr(nullptr);
            }

            if (maskCheck != nullptr)
                mask_holder->object_change_comm_own(mask_holder->force_get_object());
            else
            {
		        mask_holder->clear_object_reference();
                set_motif_text(maskText, "");
		        spec_obj->set_mask_ptr(nullptr);
            }

            spec_obj->update_screen_fast(); // LTXtr04333 An expression is jammed when... 7-29-97 VG
	    }
            reset_tool_cursor(); 
            break;

	  case EV_DISCONNECT: // object about 2be overlayed, pull the ejection handle  9/9/04 VG
	    if (message2 == EV_BEGIN_ACTIONS )
	      {
		if (spec_holder->get_object() || mask_holder->get_object() )
		  {
		    char *sname = XmTextGetString (specText ); // get name out of tool, the object  
		    char *mname = XmTextGetString (maskText ); // get name out of tool, the object  
		    spec_holder->clear_object_reference(); // 8-5-94 VG
		    mask_holder->clear_object_reference(); // 8-5-94 VG
		    if ( sname ) overlay_spec_name = strdup(sname); // save name for reload
		    if ( mname ) overlay_mask_name = strdup(mname); // save name for reload
		    set_motif_text (  specText, "" );
		    set_motif_text (  maskText, "" );
		    set_message_text( "Overlaying object, it will be reloaded upon completion." );
		    set_watch_cursor();
		    spec_obj->set_spec_ptr ( NULL );
		    spec_obj->set_mask_ptr ( NULL );
		    spec_obj->update();  
		    spec_obj->draw_list();
		    if (sname) XtFree((char*)sname );
		    if (mname) XtFree((char*)mname );
		  }
	      }
	    else if (message2 == EV_END_ACTIONS ) // suppose to reanimate object zapped via overlay 
	      {
 		if ( overlay_spec_name != NULL )
		  {
		    BaseSymbol *temp_spec = NULL;
		    BaseSymbol *temp_mask = NULL;
		    SharedMemory::lock shmLock;
		    temp_spec = TR_FindSymbol ( overlay_spec_name );
		    temp_mask = TR_FindSymbol ( overlay_mask_name );
		    if ( temp_spec ) spec_holder->object_change_comm_own ( temp_spec );
		    if ( temp_mask ) mask_holder->object_change_comm_own ( temp_mask );
		    
		    if (overlay_spec_name) free (overlay_spec_name);
		    overlay_spec_name = NULL;
		    if (overlay_mask_name) free (overlay_mask_name);
		    overlay_mask_name = NULL;
		    set_message_text ( "Done with object overlay operation." );  
		    reset_tool_cursor(); 
		  }
	      }
	    break;

          case EV_CHANGE:
            TR_DEBUG0( SPEC_TOOL, BIT_3, 0, "EV_CHANGE client message" );
            {
                if ( parent_comm != NULL )   // check for EV_Comm object present
                {
                    SharedMemory::lock shmLock;
		    BaseSymbol *new_obj = (BaseSymbol*)parent_comm->get_object_ptr();   // get data pointer  10-4-93 VG
		    if ( new_obj )
		      {
			    TR_DEBUG1 ( SPEC_TOOL, BIT_1, 0,"client_message_handler() parent_comm entry object = 0x%X", new_obj);
                            if ( new_obj->GetType() == EV_SPEC )
                                spec_holder->object_change_comm_own ( new_obj );
                            if ( new_obj->GetType() == EV_MASK )
                            {
                                BaseSymbol *sym_spec = where_is_maskspec ( new_obj ); // 10-6-95 VG
				TR_DEBUG2( SPEC_TOOL, BIT_1, 0,"client_message_handler() mask = 0x%X, spec =0x%X", new_obj, sym_spec );
                                if ( sym_spec ) 
                                {
                                   EVO_Spec *real_spec = (EVO_Spec *)sym_spec;
                                   int selcat = ( real_spec->GetActiveCategory() * 3 ); // compute this.
                                   parent_comm->set_uif2 ( selcat ); // LTXtr05696 SpecTool(mask object) should show selected catagory 
                                   TR_DEBUG3 ( SPEC_TOOL, BIT_1, 0," client_message_handler() mask 0x%X, spec 0x%X, selcat*3 = %d", 
                                         new_obj, real_spec, selcat );
                                   spec_holder->object_change_comm_own ( sym_spec );
                                }
				else // clear spec context LTXun06442 10-15-99 VG
				  {
				    TR_DEBUG0 ( SPEC_TOOL, BIT_1, 0,"client_message_handler() clear spec for mask" );
				    BaseSymbol *current_obj = spec_holder->force_get_object();
				    if ( current_obj )
				      {
					spec_obj->set_spec_ptr ( NULL );
					spec_obj->update();
					spec_obj->draw_list();
					if ( current_obj->AmIRegistered() )
					  current_obj->UnRegister (); // unregister object
					spec_holder->clear_object_reference(); // 8-5-94 VG
				      }
				    set_motif_text ( specText, NULL ); 
				    XFlush( gcm->get_display() );
				  }
                                mask_holder->object_change_comm_own ( new_obj );
                             }
                            if ( new_obj->GetType() == EV_PARAM )
                            {
                                BaseSymbol *sym_spec = where_is_spec ( new_obj ); // 5-24-95 VG
                                BaseSymbol *sym_mask = where_is_mask ( new_obj ); // 9-1-95 VG
                                if ( sym_spec ) spec_holder->object_change_comm_own ( sym_spec );
                                if ( sym_mask ) mask_holder->object_change_comm_own ( sym_mask );
                            }
		      }
		    else
		      {
			TR_DEBUG0 ( SPEC_TOOL, BIT_1, 0,"enVisionInitialization() no object in parent_comm" );
			spec_holder->object_change_comm_own ( NULL);
		      }
                    parent_comm->notify_parent ( EV_CURSOR_CHANGE ); // change parent cursor to original
                }
            }
        break;
      case EV_TP_DELETE:  // SHUTDOWN TOOL
      case EV_QUIT:
        tool_sig_handler(0);
        break;
      case EV_QUEUED_EVENTS:
	spec_obj->update_screen_fast(); // LTXtr04333 An expression is jammed when... 7-29-97 VG 
	// spec_obj->simpleConnect();
	// spec_obj->draw_list();
        TR_DEBUG2 ( SPEC_TOOL, BIT_18, 0, "specTool draw_list() clientmsg-queued events in  %s, line: %d",
                           __FILE__, __LINE__ );
        break;
      case EV_EXPR_ATTR_CHANGE:
        spec_obj->simpleConnect();
        spec_obj->draw_list();
        TR_DEBUG2 ( SPEC_TOOL, BIT_18, 0, "specTool draw_list() clientmsg-sttrchnge in  %s, line: %d",
                           __FILE__, __LINE__ );
        //  set_message_text ( "EV_EXPR_ATTR_CHANGE  Client Message" );  // 8-4-93 VG
        break;
      default : 
        {
            char buffer[234];
            sprintf ( buffer, "%s %d(0x%X), %d(0x%X), %d(0x%X), %d(0x%X)", 
                      EV_NS(EV_Name_ev_action(message1)), message1,  message1,  message2, 
                      message2,  message3,  message3,  message4,  message4 ) ;
            TR_DEBUG1( SPEC_TOOL, BIT_1, 0, 
                       "client message %s, unhandled", buffer );
            //         set_message_text (buffer);
        }
        break;
        }
    }
}


void enVisionInitialization ( const char *program_name_local, Widget shell )
{
    TR_DEBUG0( SPEC_TOOL,BIT_2,0,"specTool Enter enVisionInitialization()");
    //DisplayP = XtDisplay(shell);// 08-26-2004 91722 MEM
    //WindowID = XtWindow (shell);
    InitFMHelpServer(EV_FM_TOOL_RPC_EXPRT);
    EV_SetIconTitle(shell, program_name_local, tr_sp->tcid, EV_CURTP->GetProgNumber());
    static Stipple* icon_static = EV_SetToolIcon ( XtWindow(shell), XtDisplay(shell), "SpecTool.bm", SPEC_TOOL );

    EV_SetToolTitle(XtWindow(shell), XtDisplay(shell),
                    program_name_local, tr_sp->tshost,
                    tr_sp->tcid, EV_CURTP->GetProgNumber(),
                    EV_CURTP->GetDisplayableSite());

   XtUnmanageChild(main_window);
   idashboard = new evm_dashboard ( main_window, "ltx.bm" ); // 86643
   {
       SharedMemory::lock shmLock;
       idashboard->SetWatermarkFile(EV_CURTP->GetWatermarkFile());
   }
   MotifCommon::SetPrivacyLabel(specPrivacyLabel, false);
   MotifCommon::SetPrivacyLabel(maskPrivacyLabel, false);
   XtManageChild(main_window);
   XtVaSetValues(main_window,
		 XmNmessageWindow, idashboard->GetWidget(EMV_D_CONTAINER),
		 NULL);

    initalize_gcm ( DisplayP, WindowID, program_name_local );
    set_watch_cursor();
    initialize_spec();

    XtAddEventHandler ( shell, NoEventMask, TRUE,  // install client message
       (XtEventHandler)client_message_handler,  NULL  );   // event handling function

    evm_create_xdefault_dialog ( shell, gcm, program_name_local, xdef_changed_cb );
    evm_initialize_xdefault_list ();
    setup_specparam();

    char *option = NULL;
    if ( option = XGetDefault( gcm->get_display(), program_name_local, "exprDisplay" ) ) 
    {
        if ( strcmp ( option, "Value" ) == 0 ) ExprMode = ev_ShowValue; 
        if ( strcmp ( option, "Expr" ) == 0 ) ExprMode = ev_ShowExpr;
        if ( strcmp ( option, "MultiValue" ) == 0 ) ExprMode = ev_ShowMultiValue;
        if ( strcmp ( option, "MultiRange" ) == 0 ) ExprMode = ev_ShowMultiRange;
    }
    ExprMode = ev_ShowValue; 
    if ( ExprMode == ev_ShowValue) EVM_set_option(displayMenu, 0 );
    else if ( ExprMode == ev_ShowExpr) EVM_set_option(displayMenu, 1 );
    else if ( ExprMode == ev_ShowMultiValue) EVM_set_option(displayMenu, 2 );
    else if ( ExprMode == ev_ShowMultiRange) EVM_set_option(displayMenu, 3 );
    spec_obj->setExprDisplay ( ( int)ExprMode );
    Expr::SetDisplayMode(ExprMode);


    // set the syntax button if we are already in the "use latest" mode
//    if (EV_CURTP->GetSpecSyntaxMode() == EV_TestProg::ALWAYS_USE_LATEST_SPEC_SYNTAX)
//      XmToggleButtonSetState ( saveSyntaxButton, True, False );
    
    spec_holder = new evm_noname_privacy ( main_window ); // 4-8-93 
    spec_holder->set_tool_exit_function( exit_tool_really );
    spec_holder->set_tool_load_function ( holder_loads_spec ); 
    spec_holder->set_tool_delo_function( delete_anon_spec );

    mask_holder = new evm_noname_privacy ( main_window ); // 4-8-93 
    mask_holder->set_tool_exit_function( tool_cleanup );
    mask_holder->set_tool_load_function ( holder_loads_mask ); 
    mask_holder->set_tool_delo_function( delete_anon_mask );

    SharedMemory::lock shmLock;

    commholder = EV_CURTP->GetCommContainer();
    if (commholder)
      {
	expr_comm = commholder->alloc_comm (parent_comm, WindowID, EVC_expr);
      }
    
    if ( parent_comm != NULL )   // check for EV_Comm object present
    {
        TR_DEBUG0( SPEC_TOOL, BIT_0, 0, "enVisionInitialization() EV_Comm object present, do init " );
        parent_comm->set_child_top_wid (WindowID);     // pop magic 6-19-92 VG
        parent_comm->register_child (WindowID);        // register child for window notifies
	BaseSymbol *new_obj = (BaseSymbol*)parent_comm->get_object_ptr();   // get data pointer  10-4-93 VG
	if ( new_obj )
	  {
                TR_DEBUG1 ( SPEC_TOOL, BIT_1, 0,"enVisionInitialization() parent_comm check to load entry object 0x%X", new_obj );
                if ( new_obj->GetType() == EV_SPEC )
                   spec_holder->object_change_comm_own ( new_obj );
                if ( new_obj->GetType() == EV_MASK )
                {
                    BaseSymbol *sym_spec = where_is_maskspec ( new_obj ); // 10-6-95 VG
                    if ( sym_spec ) 
                    {
                       EVO_Spec *real_spec = (EVO_Spec *)sym_spec;
                       int selcat = ( real_spec->GetActiveCategory() * 3 ); // compute this.
                       parent_comm->set_uif2 ( selcat ); // LTXtr05696 SpecTool(mask object) should show selected catagory 
                       TR_DEBUG3 ( SPEC_TOOL, BIT_1, 0,"enVisionInitialization() mask 0x%X, spec 0x%X, selcat*3 = %d", 
                                       new_obj, real_spec, selcat );
                       spec_holder->object_change_comm_own ( sym_spec );
                    }
                    mask_holder->object_change_comm_own ( new_obj );
                }
                if ( new_obj->GetType() == EV_PARAM )
                {
                    BaseSymbol *sym_spec = where_is_spec ( new_obj ); // 5-24-95 VG
                    BaseSymbol *sym_mask = where_is_mask ( new_obj ); // 9-1-95 VG
                    if ( sym_spec ) spec_holder->object_change_comm_own ( sym_spec );
                    if ( sym_mask ) mask_holder->object_change_comm_own ( sym_mask );
                }
	  }
	else
	  {
	    TR_DEBUG0 ( SPEC_TOOL, BIT_1, 0,"enVisionInitialization() no object in parent_comm" );
	    spec_holder->object_change_comm_own ( NULL);
	  }
        parent_comm->notify_parent ( EV_CURSOR_CHANGE ); // change parent cursor to original
    }
    else
    {
        TR_DEBUG0 ( SPEC_TOOL, BIT_1, 0,"enVisionInitialization() no parent_comm" );
        spec_holder->object_change_comm_own ( NULL);
    }
    reset_tool_cursor();

    int minv = XmToggleButtonGetState ( showMinButton ); // LTXun03774, et al
    int typv = XmToggleButtonGetState ( showTypButton );
    int maxv = XmToggleButtonGetState ( showMaxButton );
    spec_obj->set_visible_mintypmax( minv, typv, maxv );

    spec_obj->update();
    spec_obj->configure_object_matrix();
    spec_obj->draw_list();
    TR_DEBUG2 ( SPEC_TOOL, BIT_18, 0, "specTool draw_list() enVinit in  %s, line: %d",
                           __FILE__, __LINE__ );
    TR_DEBUG0( SPEC_TOOL,BIT_2,0,"specTool End enVisionInitialization()");
}

void setup_specparam()
{
   Widget row_col = NULL;

   row_col = XmCreateRowColumn ( parametersearchSelectionBox, (String)"evxRowColumn", NULL, 0 );
   searchp_box = XmCreateRadioBox ( row_col, (String)"evxRadioBox", NULL, 0 );
   specasenteredButton = XtVaCreateManagedWidget( "specasenteredButton", xmToggleButtonWidgetClass, searchp_box, NULL );
   specsortedButton = XtVaCreateManagedWidget( "specsortedButton", xmToggleButtonWidgetClass, searchp_box, NULL );
   allparametersButton = XtVaCreateManagedWidget( "allparametersButton", xmToggleButtonWidgetClass, searchp_box, XmNset, True, NULL );
   XtAddCallback( specasenteredButton, XmNvalueChangedCallback, change_pfilter, (XtPointer)0);
   XtAddCallback( specsortedButton, XmNvalueChangedCallback, change_pfilter, (XtPointer)1);
   XtAddCallback( allparametersButton, XmNvalueChangedCallback, change_pfilter, (XtPointer)2);
   XtManageChild ( searchp_box );
   XtManageChild ( row_col );
}

void xdef_changed_cb( Widget, XtPointer, XtPointer)
{
   TR_DEBUG0( SPEC_TOOL,BIT_2,0,"specTool Enter xdef_changed_cb()");
   spec_obj->update();
   spec_obj->draw_list();
   TR_DEBUG2 ( SPEC_TOOL, BIT_18, 0, "specTool draw_list() xdef in  %s, line: %d",
                           __FILE__, __LINE__ );
   TR_DEBUG0( SPEC_TOOL,BIT_2,0,"specTool End xdef_changed_cb()");
}

void initalize_gcm ( Display *dpy, Window wid, const char * )  // generic gcm initialization
{
   TR_DEBUG0( SPEC_TOOL,BIT_2,0, "Enter initalize_gcm()");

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
      else gcm->mono_init();

      gcm->init_tool_fonts( program_name );
      gcm->init_tool_colors( program_name );

      gcm->init_color( INHERIT_TEXT_COLOR, gcm->get_display(), gcm->get_cmap(), // LTXun03773 , 7-2-99 VG
        "#008822", "inheritText", program_name, GCM_BLACK );

      gcm->init_color(  SUBCAT_TEXT_COLOR, gcm->get_display(), gcm->get_cmap(), // LTXtr05225, 6-10-96 VG
        "#FFF0F5", "maskByproduct", program_name, GCM_BLACK );

      gcm->init_color( MASK_COLOR, gcm->get_display(), gcm->get_cmap(),
        "#FFFF00", "mask", program_name, GCM_WHITE );

      gcm->init_color( CAT_COLOR, gcm->get_display(), gcm->get_cmap(),
        "#E4DCE0", "activeCategory", program_name, GCM_WHITE );

      gcm->init_color( EXPR_DISP_COLOR, gcm->get_display(), gcm->get_cmap(),
        "#0000FF"/*blue*/, "expr", program_name, GCM_BLACK );

      gcm->init_gc ( -1, wid, GCM_CELL_FONT, 0 );   // init all GCs

      gcm->scan_Xdefaults ( program_name );

      gcm->change_font_in_gc ( GCM_XDEF_FONT, GCM_0 );
      gcm->change_font_in_gc ( GCM_XDEF_FONT, GCM_1 );
      gcm->change_font_in_gc ( GCM_XDEF_FONT, GCM_2 );
      gcm->change_font_in_gc ( GCM_XDEF_FONT, GCM_4 );

      gcm->change_font_in_gc ( GCM_CELL_FONT, GCM_3 );
      gcm->change_font_in_gc ( GCM_CELL_FONT, GCM_5 );
      gcm->change_font_in_gc ( GCM_CELL_FONT, GCM_6 );
      gcm->change_font_in_gc ( GCM_CELL_FONT, GCM_7 );
      gcm->init_standard_cursor ( GCM_CURSOR_0, gcm->get_display(), WindowID, XC_watch );
      gcm->init_standard_cursor ( GCM_CURSOR_1, gcm->get_display(), WindowID, XC_dotbox );
      gcm->init_standard_cursor ( GCM_CURSOR_2, gcm->get_display(), WindowID, XC_icon );
      gcm->init_standard_cursor ( GCM_CURSOR_3, gcm->get_display(), WindowID, XC_sb_v_double_arrow );
      gcm->init_standard_cursor ( GCM_CURSOR_4, gcm->get_display(), WindowID, XC_sb_h_double_arrow );

  }
  TR_DEBUG0( SPEC_TOOL,BIT_2,0,"specTool End initalize_gcm()");
}


void exit_tool_really()  // response to spec_holder->process_exit();
{
    TR_DEBUG2( SPEC_TOOL,BIT_2,0,"exit_tool_really() spec_holder = 0x%X, mask_holder = 0x%X",spec_holder,mask_holder  );
    static int exit_tool_sema = 0;
        
    if (!exit_tool_sema) { // 83895 3-10-04 MEM
        exit_tool_sema = 1;
        if (swtest != NULL) // 104427 10-26-2005 MEM
        {
          delete swtest;
          swtest = NULL;
        }

        BaseSymbol *current_obj = NULL;
        if ( spec_holder )
        {
            SharedMemory::lock shmLock;
            current_obj = spec_holder->force_get_object();
            if ( current_obj )
                if ( current_obj->AmIRegistered() )
              current_obj->UnRegister (); 
            if ( spec_holder )
              {
                delete spec_holder;
                spec_holder = NULL; // remove object to avoid re-entrancy
              }
        }
        if ( mask_holder )
        {
            BaseSymbol *current_obj_inner = mask_holder->force_get_object();
            TR_DEBUG2( SPEC_TOOL,BIT_2,0, "exit_tool_really() mask_holder = 0x%X, object = 0x%X  calling process_exit...",
                       mask_holder, current_obj_inner );
            mask_holder->close_tool_request();  // look for unnamed mask
        }
        tool_sig_handler(0);// does not return from this
    }
    else
    {
        exit(0);
    }
}

void tool_cleanup() // response to mask_holder->process_exit()
{
    TR_DEBUG2( SPEC_TOOL,BIT_2,0,"tool_cleanup spec_holder = 0x%X, mask_holder = 0x%X",spec_holder,mask_holder  );
    static int exit_tool_sema = 0;
    if (!exit_tool_sema) { // 83895 3-10-04 MEM
        exit_tool_sema = 1;
        BaseSymbol *current_obj = NULL;
        if ( mask_holder )
        {
            SharedMemory::lock shmLock;
            current_obj = mask_holder->get_object();
            if ( current_obj )
                if ( current_obj->AmIRegistered() )
                    current_obj->UnRegister (); 
        	if (mask_holder)
        	  {
        	    delete mask_holder;
        	    mask_holder = NULL;  // remove object to avoid re-entrancy
        	  }
        }
        if ( spec_holder )
            spec_holder-> close_tool_request();  // look for unnamed mask
        else
        {
           tool_sig_handler(0); // does not return from this
        }

    }
    TR_DEBUG0( SPEC_TOOL,BIT_2,0,"exit tool_cleanup()");
    exit(0);
}

void exit_tool( Widget, int FOR_DEBUG( tool_request = 0 ) )
{
    TR_DEBUG1( SPEC_TOOL, BIT_1, 0, "exit_tool( %d )", tool_request );
    tool_sig_handler(0);
    exit(0);
}

void ChangeSiteID( ev_SiteNumber newID )
{
    TR_DEBUG1( SPEC_TOOL, BIT_2, 0, "ChangeSiteID(%d)",  newID );
    EV_SetToolTitle( WindowID, DisplayP,  program_name, tr_sp->tshost,
                     tr_sp->tcid, EV_CURTP->GetProgNumber(), newID );
    siteNumber = newID; // redundent if called from siteChangeCB
    Expr::SetDisplaySite(newID); // 6-27-95 VG
    spec_obj->set_site_num ( siteNumber );
    spec_obj->update();
    spec_obj->draw_list();
    TR_DEBUG2 ( SPEC_TOOL, BIT_18, 0, "specTool draw_list() chnge site in  %s, line: %d",
                           __FILE__, __LINE__ );
}

void siteChangeCB( Widget parent, XtPointer, XtPointer)
{
    siteNumber = (ev_SiteNumber)enVision_get_site(parent);
    ChangeSiteID( siteNumber );
}



