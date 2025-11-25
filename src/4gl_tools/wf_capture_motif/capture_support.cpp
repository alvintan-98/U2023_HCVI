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
// support for capture objects 2-28-94 VG
// 2-3-2000 EH add support for scope frame


#include <tool_globals.hxx>

Widget pin_finder = NULL;
Widget dlog_finder = NULL;
Widget uflow_finder = NULL;
Widget fcall_finder = NULL;
char pin_paste[4095];  // 4-16-94 VG

extern EV_Comm *spec_comm; 
extern EV_Comm *expr_comm;  
extern EV_Comm *dt_comm;  
extern EV_Comm *testtool_comm;

void UpdateStatus(const char *msg);
void reset_tool_cursor();
Widget enVision_pin_finder( Widget parent, Widget finder_dialog, Expr *pin_expr_ptr, XtCallbackProc usercallback );
void create_label_builder_ui( Widget parent, const char *string, int column ); // in LabelBuilder.cxx 
void show_dialog ( Widget dialog ); // in enVisionInit.cxx
void insert_comm_object( EV_Comm *comm );  // 11-3-93 VG for better handling of comm cleanups
void set_watch_cursor();
void fix_menu_toolbars ( int which_editor );
void show_setup_editor ( Widget, XtPointer, XtPointer );

#include <spec_finder.hxx>
void found_param_resolution( Widget, XtPointer, XtPointer );
void found_param_levels( Widget, XtPointer, XtPointer );
void found_param_levels2( Widget, XtPointer, XtPointer );

void manage_findparam_levels ( Expr * expr )
{
  static spec_finder finder;
  finder.destroy();
  finder.manage ( mainWindow, expr, (XtCallbackProc)found_param_levels );
}


void manage_findparam_resolution( Expr * expr )
{
  static spec_finder finder;
  finder.destroy();
  finder.manage ( mainWindow, expr, (XtCallbackProc)found_param_resolution );
}

void establish_capture_context ( char *new_name )
{
  SharedMemory::lock shmLock;
  TR_DEBUG1 ( LWF_TOOL, BIT_8, 0, "establish_context(%s)", new_name );
  EVW_WFCapture* wfc = NULL;
  
   if ( wfc = (EVW_WFCapture*) TR_FindSymbol ( new_name, EV_WFCAPTURE ) )
     capture_holder->object_change_tool_own ( (BaseSymbol *)wfc );
   else // name dont exist
     {
       EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // MEM 146032 01-15-2013 Tell who ever is listening to stop listening
       EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 02-25-2013 So no other messages are sent
       XFlush(gcm->get_display());            // now flush that message out quickly

       wfc = new (BASE_SHMINFO) EVW_WFCapture ( new_name );
       capture_holder->object_change_tool_own ( (BaseSymbol *)wfc );

       EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 02-25-2013 So no other messages are sent
       EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// MEM 146032 01-15-2013 Tell who ever is listening to START listening
                                                           // Note that we're sort of hacking this but, we want the flow tool
                                                           // to reread the subflow when this message is recieved
       XFlush(gcm->get_display());            // now flush that message out quickly

     }
}

void load_capture ( BaseSymbol *basesymbol_ptr ) // 8-6-93 VG, from pseq_motif
{
   SharedMemory::lock shmLock;
   TR_DEBUG1 ( LWF_TOOL, BIT_8, 0, "load_capture ( 0x%X )", basesymbol_ptr );
   BaseSymbol *current_obj = capture_holder->get_object();
   if ( current_obj )
   {
      TR_DEBUG2 ( LWF_TOOL, BIT_8, 0, "load_capture ( 0x%X ) current_wft = 0x%X",
          basesymbol_ptr, current_obj );
      if ( current_obj->AmIRegistered() )
         current_obj->UnRegister (); // unregister object
   }

   if ( basesymbol_ptr == NULL)  // no context, clear everything
   {
      TR_DEBUG2 ( LWF_TOOL, BIT_8, 0, "load_capture ( 0x%X ) current_obj = 0x%X, clearing context",
             basesymbol_ptr, current_obj );
      current_obj = NULL;
      //      set_motif_text ( captureNameText, NULL ); 
      SharedUndoList.Clear();
      capLocalEditor->ExamineObject ( NULL);
      capGlobalEditor->ExamineObject ( NULL); 
      if ( XtIsManaged(setupForm) )
	XmTextFieldSetString( ActiveObject, (char*)"" );

      UpdateStatus ( "Cleared Capture object" );  // 8-4-93 VG
   }
   else // new context
   {
      EVW_WFCapture *wfc = ( EVW_WFCapture* )basesymbol_ptr;
      TR_DEBUG2 ( LWF_TOOL, BIT_8, 0, 
         "load_capture ( 0x%X ) current_obj = 0x%X, loading context", basesymbol_ptr, wfc );
      //      set_motif_text ( captureNameText, wfc->GetName() ); 
 
      SharedUndoList.Clear();

      if ( capLocalEditor->IsZoomedOut() )  // back to normal size
	capLocalEditor->ZoomIn();

      wfc->Register();  // register object

      if ( XtIsManaged(setupForm) )
	XmTextFieldSetString( ActiveObject,  (char*) (wfc->GetName()?wfc->GetName(): "") );
      
      capLocalEditor->ExamineObject ( wfc );
      capGlobalEditor->ExamineObject ( wfc ); 
 
      capLocalEditor->resync_size();
      capGlobalEditor->resync_size();

      capLocalEditor->RedrawAll();
      capGlobalEditor-> RedrawAll();

        fix_menu_toolbars ( 0 );

      // now look if its got a wfdatalog pointer, if so, load that too! 5-25-94 VG
      EVW_WFDataLog *dlog = wfc->GetResultDatalog ();
        if ( datalog_holder && dlog )
        {
            datalog_holder->object_change_comm_own ( (BaseSymbol *)dlog );
        }

  }
  TR_DEBUG0 ( LWF_TOOL, BIT_8, 0, "exit load_capture()" );
}

// callback for object finder dialog box defined in ev_motif_common.hxx
void got_capture_object( Widget, XtPointer, XmSelectionBoxCallbackStruct *callback_data )
{
  SharedMemory::lock shmLock;     // get semaphore
  char *string = NULL;
  XmStringGetLtoR ( callback_data->value, XmSTRING_DEFAULT_CHARSET, &string );
  gcm->change_window_cursor( XtWindow(waveformCapture), GCM_CURSOR_0 );  // 8-6-93 VG
  establish_capture_context ( string );
      if ( XtIsManaged(setupForm) )
  XmTextFieldSetString( ActiveObject, string );
  XtFree ( string );

  if ( XtIsManaged ( datalogForm) ) // show editor if necessary.
    show_setup_editor( NULL, NULL, NULL ); 
  else fix_menu_toolbars (0 );  //  86384 05-11-2004 MEM
    
  UpdateStatus ( "Loaded Capture object" );  // 8-4-93 VG
  reset_tool_cursor ();
}


extern Widget pat_expr_text;

void label_builder_ok ( Widget, XtPointer, XmAnyCallbackStruct *call )
{
  char *pingroup = NULL;
  XmSelectionBoxCallbackStruct *acs=(XmSelectionBoxCallbackStruct*)call;
  switch ( acs->reason )
  {
    case XmCR_OK:
    case XmCR_APPLY:
      // if (XmStringGetLtoR(acs->value, XmSTRING_DEFAULT_CHARSET, &pingroup))
      pingroup = XmTextGetString (pat_expr_text);
      {
	if (capGlobalEditor )
	  {
	    int row = -1, col = -1, tr=0, tc=0;
	    int nn = capGlobalEditor->HasSelection();
	    if ( nn == SH_CELL_SELECTION )
	      {
		capGlobalEditor->SelectedCells( row, col, tr, tc);
	      }
	    else if ( nn == SH_NO_SELECTION )
	      {
		capGlobalEditor->EntryCell ( row, col );
	      }
	    
	    capGlobalEditor->StoreCellText( row, col, pingroup, False ); 
	    capGlobalEditor->RedrawAll();
	  }
      }
      break;
   case XmCR_CANCEL:
   default:
      break;
   }
  if( pingroup ) XtFree( pingroup );
  pingroup = NULL;
}



 
void got_capture_datalog( Widget, XtPointer, XmSelectionBoxCallbackStruct *callback_data )
{
  SharedMemory::lock shmLock;     // get semaphore
  char *string = NULL;
  if ( XmStringGetLtoR ( callback_data->value, XmSTRING_DEFAULT_CHARSET, &string ) )
    {
      // yes, it works. But it ignores the fact that another object could be maned "string".
      TR_DEBUG1( AXIS_TOOL,BIT_6,0,"got_capture_datalog(%s)", string );
      
      // do creation if necessary...
      
      EVW_WFDataLog *wfc = (EVW_WFDataLog*) TR_FindSymbol ( string, EV_WFC_TABLE );  
      if ( wfc == NULL )
	{
        EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // MEM 146032 01-15-2013 Tell who ever is listening to stop listening
        EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 02-25-2013 So no other messages are sent
        XFlush(gcm->get_display());            // now flush that message out quickly

          wfc = new(BASE_SHMINFO) EVW_WFDataLog( string, 0, NULL, NULL, NULL ); // create one to rename

          EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 02-25-2013 So no other messages are sent
          EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// MEM 146032 01-15-2013 Tell who ever is listening to START listening
                                                              // Note that we're sort of hacking this but, we want the flow tool
                                                              // to reread the subflow when this message is recieved
          XFlush(gcm->get_display());            // now flush that message out quickly

          }
      
      if (capGlobalEditor )
	{
	  int row = -1, col = -1, tr=0, tc=0;
	  int nn = capGlobalEditor->HasSelection();
	  if ( nn == SH_CELL_SELECTION )
	    {
	      capGlobalEditor->SelectedCells( row, col, tr, tc);
	    }
	  else if ( nn == SH_NO_SELECTION )
	    {
	      capGlobalEditor->EntryCell ( row, col );
	    }
	  
	  capGlobalEditor->StoreCellText( row, col, string, False ); 
	  XtFree ( string );
	  capGlobalEditor->RedrawAll();
	}
    }
}

// This function is called when a function call object is selected from the
// object finder for OnContinous field.

void got_capture_fcall( Widget, XtPointer, XmSelectionBoxCallbackStruct *callback_data )
{
  SharedMemory::lock shmLock;     // get semaphore
  char *string = NULL;
  if ( XmStringGetLtoR ( callback_data->value, XmSTRING_DEFAULT_CHARSET, &string ) )
    {
      // yes, it works. But it ignores the fact that another object could be named "string".
      TR_DEBUG1( AXIS_TOOL,BIT_6,0,"got_capture_fcall(%s)", string );
      UTL_FunctionCall *fcall = (UTL_FunctionCall*) TR_FindSymbol ( string, EV_FUNCTION_CALL );  
      if ( fcall == NULL )
	{
        EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // MEM 146032 01-15-2013 Tell who ever is listening to stop listening
        EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 02-25-2013 So no other messages are sent
        XFlush(gcm->get_display());            // now flush that message out quickly
        
        fcall = new(BASE_SHMINFO) UTL_FunctionCall(string); // create one to rename
        
        EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 02-25-2013 So no other messages are sent
        EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// MEM 146032 01-15-2013 Tell who ever is listening to START listening
                                                            // Note that we're sort of hacking this but, we want the flow tool
                                                            // to reread the subflow when this message is recieved
        XFlush(gcm->get_display());            // now flush that message out quickly

	}
      
      if (capGlobalEditor )
	{
	  int row = -1, col = -1, tr=0, tc=0;
	  int nn = capGlobalEditor->HasSelection();
	  if ( nn == SH_CELL_SELECTION )
	    {
	      capGlobalEditor->SelectedCells( row, col, tr, tc);
	    }
	  else if ( nn == SH_NO_SELECTION )
	    {
	      capGlobalEditor->EntryCell ( row, col );
	    }
	  
	  capGlobalEditor->StoreCellText( row, col, string, False ); 
	  XtFree ( string );
	  capGlobalEditor->RedrawAll();
	}
    }
}


// 2-8-2000 EH Support for scope frame

void got_pins (Widget, XtPointer, XtPointer call )
{
  char *pingroup = NULL;
  XmSelectionBoxCallbackStruct *acs=(XmSelectionBoxCallbackStruct*)call;
  switch ( acs->reason )
  {
    case XmCR_OK:
    case XmCR_APPLY:
      if (XmStringGetLtoR(acs->value, XmSTRING_DEFAULT_CHARSET, &pingroup))
      {
	if ( capLocalEditor )
	  {
	    int row = -1, col = -1, tr=0, tc=0;
	    int nn = capLocalEditor->HasSelection();
	    if ( nn == SH_CELL_SELECTION )
	      {
		capLocalEditor->SelectedCells( row, col, tr, tc);
	      }
	    else if ( nn == SH_NO_SELECTION )
	      {
		capLocalEditor->EntryCell ( row, col );
	      }
	    capLocalEditor->StoreCellText( row, col, pingroup, False ); 
	    capLocalEditor->RedrawAll();
	  }
      }
      break;
  case XmCR_CANCEL:
   default:
      break;
   }
  if( pingroup ) XtFree( pingroup );
  pingroup = NULL;
}

 
 
 
