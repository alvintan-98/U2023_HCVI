////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//       Confidential and Proprietary.  Copyright (C) 1995 by LTX/Trillium,       //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//  LTX/Trillium reserves all rights, title and interest with respect to copying, //
//  modification or the distribution of such software programs and associated     //
//  documentation.                                                                //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////

#include <tool_globals.hxx>
#include "include/GhostExec.hxx"
#include <evm_messagebox.hxx>  //86643 error handling dialog
#include "PrivacyEnum.h"
#include "4gl/privacy_wrappers/IsDisplayAccessAllowed.h"

extern Gcm *gcm;
extern evm_noname_privacy *object_holder; 
extern EV_Comm *parent_comm;
extern ev_ExprDisplayMode ExprMode; 
extern ev_SiteNumber siteNumber;
extern plot_frame *plot_matrix;
extern EV_DialogContext *idialogcontext; // 86643

void set_watch_cursor();
void reset_tool_cursor();
Widget search_finder=NULL;
void find_search();
void got_search ( Widget, XtPointer, XmSelectionBoxCallbackStruct *callback_data);
Widget search_list ( Widget, Widget, XtCallbackProc );
void search_map ( Widget, XtPointer, XmAnyCallbackStruct *);
void got_test_object ( Widget, XtPointer, XmSelectionBoxCallbackStruct * );
extern void manage_testresultexpressionDialog();
void set_run_mode();
int pre_validate_plot_object();
void execute_plot_obj();

int execute_plot_interlock = False;
int tool_invoke_mode = 0;           // PlotViewTool invoke mode
extern EV_Comm *plot_view_comm;
extern int show_tracking;
extern void manage_completionDialog();

void autogen_axis() // when you dont have one and you need one... 5-25-95 VG
{
    TR_DEBUG0 ( PLOT_DATA_TOOL, BIT_9, 0, "autogen_axis" );
    SharedMemory::lock shmLock;
    if ( object_holder->get_object() == NULL )
    {
      EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // MEM 146032 01-15-2013 Tell who ever is listening to stop listening
      EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 02-25-2013 So no other messages are sent
      XFlush(gcm->get_display());            // now flush that message out quickly

        UNO_Shmoo *plot = new(BASE_SHMINFO) UNO_Shmoo();
        object_holder->object_change_tool_own ( (BaseSymbol *)plot );

        EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 02-25-2013 So no other messages are sent
        EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// MEM 146032 01-15-2013 Tell who ever is listening to START listening
                                                        // Note that we're sort of hacking this but, we want the flow tool
                                                        // to reread the subflow when this message is recieved
        XFlush(gcm->get_display());            // now flush that message out quickly

    }
}

void establish_context ( const char *new_name )
{
    SharedMemory::lock shmLock;
    TR_DEBUG1 ( PLOT_DATA_TOOL, BIT_9, 0, "establish_context(%s)", new_name );
    UNO_Shmoo *plot = NULL;

    if ( plot = (UNO_Shmoo*) TR_FindSymbol ( new_name, EV_SHMOO ) )
        object_holder->object_change_tool_own ( (BaseSymbol *)plot );
    else // name dont exist
    {
      EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // MEM 146032 01-15-2013 Tell who ever is listening to stop listening
      EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 02-25-2013 So no other messages are sent
      XFlush(gcm->get_display());            // now flush that message out quickly

      plot = new(BASE_SHMINFO)  UNO_Shmoo ( new_name );
      EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 02-25-2013 So no other messages are sent
      EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// MEM 146032 01-15-2013 Tell who ever is listening to START listening
                                                      // Note that we're sort of hacking this but, we want the flow tool
                                                      // to reread the subflow when this message is recieved
      XFlush(gcm->get_display());            // now flush that message out quickly

        object_holder->object_change_tool_own ( (BaseSymbol *)plot );
    }
    plot_matrix->set_plot_ptr(plot);
}

// callback for object finder dialog box defined in ev_motif_common.hxx
void got_plot_object( Widget, XtPointer, XmSelectionBoxCallbackStruct *callback_data )
{
   SharedMemory::lock shmLock;     // get semaphore
   char *string = NULL;
   XmStringGetLtoR ( callback_data->value, XmSTRING_DEFAULT_CHARSET, &string );
   set_watch_cursor();
   establish_context ( string );
   set_motif_text ( objNameText, string );
   XtFree ( string );
   set_message_text ( "Loaded UNO_Shmoo object" );  // 8-4-93 VG
   reset_tool_cursor ();
}

void setup_plot_data(BaseSymbol * basesymbol_ptr)
{
    UNO_Shmoo * plot = (object_holder->is_object_accessible() ? (UNO_Shmoo *)basesymbol_ptr : nullptr);
    UNO_Shmoo *plot_tmp = nullptr;
    std::string plotName = (basesymbol_ptr != nullptr && basesymbol_ptr->GetName() != nullptr ? basesymbol_ptr->GetName() : "");
    if ( plot == nullptr )  // no context, clear everything
    {
        set_motif_text ( objNameText, plotName.c_str() );

        plot_matrix->setScrollRow(0);
        plot_matrix->setScrollCol(0);

        EVM_position_scrollbar ( plot_matrix->getVsb(), 0, False );
        EVM_position_scrollbar ( plot_matrix->getHsb(), 0, False );

        plot_matrix->set_plot_ptr( NULL );
        plot_matrix->set_axis_ptr( NULL );
        plot_matrix->update();

        XFlush( gcm->get_display() );

        plot_matrix->draw_list();

        if (basesymbol_ptr)
        {
            auto privacy = basesymbol_ptr->GetDerivedPrivacy();
            std::string status = "";
            if (privacy == stgcore::Privacy::Private)
                status = "Object is set to Private and is not viewable";
            set_message_text (status.c_str());
            MotifCommon::SetPrivacyLabel(privacyLabel, privacy == stgcore::Privacy::Private);
            set_message_text (status.c_str());  // 8-4-93 VG
        }
        else
        {
            MotifCommon::SetPrivacyLabel(privacyLabel, false);
            set_message_text ( "holder_loads_plot Cleared  object" );  // 8-4-93 VG
        }
    }
    else // new context
    {
        TR_DEBUG2 ( PLOT_DATA_TOOL, BIT_9, 0, 
        "holder_loads_plot  ( 0x%X ) current_obj = 0x%X, loading context", basesymbol_ptr, plot );

        set_motif_text ( objNameText, plotName.c_str() );

        plot->Register();  // register object        
        plot_matrix->setScrollRow(0);
        plot_matrix->setScrollCol(0);

        EVM_position_scrollbar ( plot_matrix->getVsb(), 0, False );
        EVM_position_scrollbar ( plot_matrix->getHsb(), 0, False );

        plot_matrix->set_plot_ptr( plot );
        plot_matrix->configure_object_matrix();
        plot_matrix->update();

        XFlush( gcm->get_display() );

        plot_matrix->draw_list();
        MotifCommon::SetPrivacyLabel(privacyLabel, plot->GetDerivedPrivacy() == stgcore::Privacy::Private);
    } 
    set_motif_text( commandTextField, NULL );

    plot_tmp = plot_matrix->get_plot_ptr();
    if (plot_tmp)
    {
        set_motif_text( plottitleTextField, plot_tmp->GetTitle() );

        EVO_FlowNode *test = plot_tmp->GetTestGroup(0);
        if (test != nullptr)
            set_motif_text ( testTextField, test->GetDisplayName() );
        else
            set_motif_text ( testTextField, nullptr );

        EVP_TestSpaceStatus rex = plot_tmp->GetTestSpaceStatus(0);

        int fail_count_mode = rex.IsBitSet( EVP_TestSpaceStatus::UsePatCntOnFail );
        XmToggleButtonSetState ( testfailcountToggleButton, fail_count_mode, False );
            
        int rtls_mode = rex.IsBitSet( EVP_TestSpaceStatus::UseLastTestRtls );

        if ( rtls_mode ) {
            XtVaSetValues(someMenu, XmNmenuHistory, lastrtlsButton, NULL);
            XtVaSetValues(testButton, XmNsensitive, False, NULL);
            XtVaSetValues(testTextField, XmNsensitive, False, NULL);
        }
        else {
            XtVaSetValues(someMenu, XmNmenuHistory, testobjectButton, NULL);
            XtVaSetValues(testButton, XmNsensitive, True, NULL);
            XtVaSetValues(testTextField, XmNsensitive, True, NULL);
        }
    }
    else
    {
        set_motif_text( plottitleTextField, nullptr );
        set_motif_text ( testTextField, NULL );
        XmToggleButtonSetState ( testfailcountToggleButton, 0, False );
        XtVaSetValues(someMenu, XmNmenuHistory, testobjectButton, NULL);
        XtVaSetValues(testButton, XmNsensitive, True, NULL);
        XtVaSetValues(testTextField, XmNsensitive, True, NULL);
    }
}

void holder_loads_plot ( BaseSymbol *basesymbol_ptr )  // in axis_support.cxx,  5-9-95 VG
{
    SharedMemory::lock shmLock;
    BaseSymbol *current_obj = object_holder->force_get_old_object();
    TR_DEBUG2 ( PLOT_DATA_TOOL, BIT_9, 0, "holder_loads_plot ( 0x%X ) oldie = 0x%X", basesymbol_ptr, current_obj );
    if ( current_obj == basesymbol_ptr ) // same object, just freshen up a bit
    {
        setup_plot_data(basesymbol_ptr);
        return;
    }
    if ( current_obj )
    {
        TR_DEBUG2 ( PLOT_DATA_TOOL, BIT_9, 0, "holder_loads_plot ( 0x%X ) old obj = 0x%X",
                    basesymbol_ptr, current_obj );
        if ( current_obj->AmIRegistered() ) {
	    UNO_Shmoo *plot_ptr = (UNO_Shmoo *)current_obj;
            plot_ptr->UnRegister (); // unregister object
	}
    }
    plot_matrix->setAppSelect( -2, -2 ); // clear_all_selections(); // in services.cxx
    set_motif_text( commandTextField, NULL );
    if ( basesymbol_ptr == NULL )  // no context, clear everything
    {
        TR_DEBUG2 ( PLOT_DATA_TOOL, BIT_9, 0, "holder_loads_plot  ( 0x%X ) current_obj = 0x%X, clearing context",
                  basesymbol_ptr, current_obj );
        setup_plot_data(basesymbol_ptr);
    }
    else // new context
    {
        UNO_Shmoo *plot = ( UNO_Shmoo* )basesymbol_ptr;
        TR_DEBUG2 ( PLOT_DATA_TOOL, BIT_9, 0, 
                    "holder_loads_plot  ( 0x%X ) current_obj = 0x%X, loading context", basesymbol_ptr, plot );
        setup_plot_data(basesymbol_ptr);
  }

  TR_DEBUG0 ( PLOT_DATA_TOOL, BIT_9, 0, "exit holder_loads_plot ()" );
}

void
find_search()
{

   search_finder = search_list ( search_finder, main_window, (XtCallbackProc)got_search );

}

void search_map ( Widget selection_dialog, XtPointer, XmAnyCallbackStruct *)
{
  SharedMemory::lock shmLock;     // get semaphore
  int num = 0;                 // number of objects found in symbol table
  char_list_xt *Items = NULL;  // char list object for converting char** list to motif
  Widget object_names = None;  // Widget ID in selection box dialog
  int i = 0;
  UNO_Shmoo *plot_tmp=NULL;
  EVO_Axis *axis_ptr = NULL;

  plot_tmp = plot_matrix->get_plot_ptr();
  if ( plot_tmp != NULL ) {
     axis_ptr = plot_tmp->GetAxis(0);
     if ( axis_ptr != NULL ) {
	// num = axis_ptr->GetNumSearchTypes();
	num = 1;
        object_names = XmSelectionBoxGetChild ( selection_dialog, XmDIALOG_LIST );
        XmListDeleteAllItems ( object_names );      // just clear it out, no items
	if (num > 0) {
	   Items = new char_list_xt ( num, OBJECT_NAME_LENGTH );   // create str container
	   for (i=0; i<num; i++) {
	      // Items->set_entry ( i, (char *)axis_ptr->GetSearchTypeStr(i));
	      Items->set_entry ( i, "Linear" );
	   }
	   XmListAddItems ( object_names, Items->create_string_table(), num, 0 );
	   delete Items;
	}
     }
  }

}


Widget
search_list ( Widget selection_dialog, Widget parent, XtCallbackProc ok_callback )
{
   if ( selection_dialog == NULL ) // create selection box if not initialized,
   {                               // otherwise just show it.
        // create selection dialog
     selection_dialog = XmCreateSelectionDialog( parent, (String)"enVisionObjectDialog", NULL, 0 );
     if ( ok_callback )
        XtAddCallback ( selection_dialog, XmNokCallback, (XtCallbackProc)ok_callback, NULL );
     XtAddCallback ( selection_dialog, XmNmapCallback,
          (XtCallbackProc)search_map, NULL );
       // dump these, we dont want to look at them!
     XtUnmanageChild ( XmSelectionBoxGetChild ( selection_dialog, XmDIALOG_HELP_BUTTON ));
     XtUnmanageChild ( XmSelectionBoxGetChild ( selection_dialog,
     XmDIALOG_APPLY_BUTTON ));
   }
   XtManageChild ( selection_dialog );  // make the selection dialog box show up.
   return ( selection_dialog );   // added return of selection box widget 9-30-93 VG
}

void got_search ( Widget w, XtPointer, XmSelectionBoxCallbackStruct *)
{

   SharedMemory::lock shmLock;     // get semaphore
   Widget object_names=NULL;
   UNO_Shmoo *plot_tmp=NULL;
   EVO_Axis *axis_ptr = NULL;
   bgo_frame *selectedBgo = NULL;
   int row=0;

   selectedBgo = plot_matrix->getSelectedBgo();
   if ( selectedBgo ) {
      row = plot_matrix->getSelectRow();
   }
   object_names = XmSelectionBoxGetChild ( w, XmDIALOG_LIST );
   plot_tmp = plot_matrix->get_plot_ptr();
   if ( plot_tmp != NULL ) {
      axis_ptr = plot_tmp->GetAxis(row);
      if ( axis_ptr != NULL ) {
	 // axis_ptr->SetSearchType ( XmListItemPos(object_names, callback_data->value)-1 );
	 // printf("Set the search type to '%d'\n", XmListItemPos(object_names, callback_data->value)-1 );
      }
   }
   plot_matrix->update();
   plot_matrix->draw_list();

}

void got_test_object ( Widget, XtPointer, XmSelectionBoxCallbackStruct *callback_data )
{
#ifdef OBSOLETE_IN_CHAR
   SharedMemory::lock shmLock;     // get semaphore
   char tgen[1024];
   char *name = NULL;
   UNO_Shmoo *plot_tmp=NULL;
   XmStringGetLtoR ( callback_data->value, XmSTRING_DEFAULT_CHARSET, &name );

   plot_tmp = plot_matrix->get_plot_ptr();

   EVO_FlowNode *tgfn = ( EVO_FlowNode *) TR_FindDisplaySymbol( name, EV_UTEST );
   // EVO_Test *test_ptr = (EVO_Test *)TR_FindSymbol ( name );
   // if ( test_ptr && !EVT_OBJ_IS_TEST(test_ptr) ) test_ptr = NULL;
   if ( plot_tmp != NULL ) {
      plot_tmp->SetTestGroup( tgfn, TESTSPACE_0 );
      if ( tgfn ) {
         EVO_TestSpace& space = plot_tmp->GetTestSpace( 0 );
         if ( space.GetDataGenStr(0) == NULL ) {
	    const char *pass = (EV_CURTP->getSessionType() == EVX_UNISON_SESSION_TYPE)
		               ? "TM_RESULT:TM_PASS" : "tm_rslt:PASS";
            if ( tgfn->GetDisplayName() ) {
               sprintf ( tgen, "%s.Result = %s", EV_NS( tgfn->GetDisplayName()), pass);
            }
            else {
               sprintf ( tgen, ".Result = %s", pass);
            }
            space.ChangeDataGen ( tgen, TESTSPACE_0 );
         }
      }
   }
   set_motif_text ( testTextField, name );
   manage_testresultexpressionDialog();
   XtFree ( name );
#endif
}

/* ******************************************************************** */
/* Callback:                set_run_mode                                */
/*                                                                      */
/* Purpose:   run the plot object for data collection.                  */
/* ******************************************************************** */
void
set_run_mode()
{

   TR_DEBUG0 ( PLOT_DATA_TOOL, BIT_3, 0, "set_run_mode(): ENTER");

   boolean started = (boolean)FALSE;
   tool_invoke_mode = 0;
   int is_ok = -1; // 2-18-94 VG
   UNO_Shmoo *plot_tmp= NULL;

   plot_tmp = plot_matrix->get_plot_ptr();
   if ( plot_tmp != NULL )
   {
      is_ok = pre_validate_plot_object(); // 2-18-94 VG to stop from ploting with incomplete
                                          // axis definitions !!! will return bad axis # or -1
      if ( is_ok >= 0 ) // a bad axis was found
      {
	char buffer[1024];
	sprintf ( buffer, "The definition of row %d is not complete.\nDo you want to continue anyway ?", is_ok );
	if (idialogcontext)
	  if ( idialogcontext->QuestionDialog( buffer, 2, "Yes", "No" ) == 1 )
	    return; 
      }
      
      // primitive breakpoint check 4-15-94 VG, tax day
      // last of Henks outstanding issues from March 29, 1994
/* by Tony Yee for LTXtr06506, move the message to Plot_Stage3.cxx
      if ( EV_CURTP->GetState() != EV_TP_BREAK )
      {
         if ( ! tr_error_handler ( ERR_YES_NO, PLOT_DATA_TOOL, ERR_TR, "ERROR_2_STR",
           0, __FILE__, __LINE__, "You are not at a Breakpoint.", "Do you want to continue anyway ?") )
            return;
      }
*/

//      if ( plot_exec_mode == 0 )         // real time
//      {
//         if ( plot_view_comm != NULL )   // bring up the PlotViewTool
//         {
//            change_cursor_all (XC_watch);
//            if ( plot_view_comm->get_child_wid () == 0 )   // PlotViewTool not up
//            {
//               tool_invoke_mode = 1;
//               plot_view_comm->spawn_child_no_obj ();
//            }
//            else
//              execute_plot_obj ();
//         }
//      }
//      else   // collect and view
//      {
//        change_cursor_all (XC_watch);
//         if ( plot_view_comm->get_child_wid () == 0 )   // PlotViewTool not up
//         {
//            tool_invoke_mode = 1;
//            plot_view_comm->spawn_child_no_obj ();
//         }
//         else
            execute_plot_obj ();  // this is all it takes now, 6-22-94 VG
//      }
   }

   TR_DEBUG0 ( PLOT_DATA_TOOL, BIT_3, 0, "set_run_mode(): EXIT");

}

int
pre_validate_plot_object() // 2-18-94 VG to stop from ploting with incomplete
{                              // axis definitions !!! will return bad axis # or -1
   int return_value = -1;      // Q: should there be at least one Pin/Group ? 2-19-94 VG
   TR_DEBUG0 ( PLOT_DATA_TOOL, BIT_5, 0, "pre_validate_plot_object() ENTER");
   SharedMemory::lock shmLock;
   EVO_Axis *axis = NULL;
   int axe = 0;
   int has_srt=0, has_stp =0, has_inc=0, has_parm=0;
   int has_alg=0, has_sendto=0;  // 69698 4/2/04 VG
   EVO_Variance* var0 = NULL;		
   UNO_Shmoo *plot_holder = plot_matrix->get_plot_ptr();
   if ( plot_holder != NULL )
   {
      TR_DEBUG2 ( PLOT_DATA_TOOL, BIT_5, 0, "pre_validate_plot_object() plot_holder = 0x%X, num_axe = %d",
         plot_holder, plot_holder->GetNumAxes() );
      for ( axe = 0; axe < plot_holder->GetNumAxes(); axe++)  // walk down axis list, look for incompletes!
      {
         axis = plot_holder->GetAxis( axe );
         if ( axis )  // got a live one
         {
            has_srt = False; // init stats
            has_stp = False;
            has_inc = False;
            has_parm = False;
	    has_alg = False;
            has_sendto = False;
            	
            var0 = axis->GetVariance(0); // what kind of variance is in 0 ???
            if ( var0 && var0->GetType() == EVO_Variance::PARAMETER ) 
            { // checking parameter variance for completeness
               if ( plot_matrix->get_text( axe+1, PARAM_PARAM_COL ) )
                  if ( strlen(plot_matrix->get_text( axe+1, PARAM_PARAM_COL )) >= 1 ) 
                     has_parm = True;
               if ( plot_matrix->get_text(axe+1, PARAM_START_COL ) )
                  if ( strlen( plot_matrix->get_text(axe+1, PARAM_START_COL )) >= 1 )
                     has_srt = True;
               if ( plot_matrix->get_text(axe+1, PARAM_STOP_COL) )
                  if ( strlen(plot_matrix->get_text(axe+1, PARAM_STOP_COL )) >= 1 )
                     has_stp = True;
               if ( plot_matrix->get_text(axe+1, PARAM_INCR_COL ) )
                  if ( strlen( plot_matrix->get_text(axe+1, PARAM_INCR_COL )) >= 1 )
                      has_inc = True;

               if ( !has_parm )
               {
                   return_value = axe+1;
                   return ( return_value );
               }
               if ( has_parm && !has_srt && !has_stp && !has_inc )  // 2-19-94 VG forgot a simp case.
               {
                   return_value = axe+1;
                   return ( return_value );
               }
               if ( has_parm && has_srt && !has_stp && !has_inc )
               {
                   return_value = axe+1;
                   return ( return_value );
               }
               if ( has_parm && !has_srt && has_stp && !has_inc )
               {
                   return_value = axe+1;
                   return ( return_value );
               }
               if ( has_parm && !has_srt && !has_stp && has_inc )
               {
                   return_value = axe+1;
                   return ( return_value );
               }
            }
            else if (var0 && var0->GetType() == EVO_Variance::EXPRESSION ) 
            {
               if ( plot_matrix->get_text( axe+1, EXPR_SENDTO_COL ) )
                  if ( strlen(plot_matrix->get_text( axe+1, EXPR_SENDTO_COL )) >= 1 ) 
                     has_sendto = True;
               if ( plot_matrix->get_text( axe+1,EXPR_ALGORITHM_COL ) )
                  if ( strlen(plot_matrix->get_text( axe+1,EXPR_ALGORITHM_COL )) >= 1 ) 
                     has_alg = True;
               if ( plot_matrix->get_text(axe+1, EXPR_START_COL ) )
                  if ( strlen( plot_matrix->get_text(axe+1, EXPR_START_COL )) >= 1 )
                     has_srt = True;
               if ( plot_matrix->get_text(axe+1,EXPR_STOP_COL ) )
                  if ( strlen(plot_matrix->get_text(axe+1, EXPR_STOP_COL )) >= 1 )
                     has_stp = True;
               if ( plot_matrix->get_text(axe+1,EXPR_INCR_COL ) )
                  if ( strlen( plot_matrix->get_text(axe+1, EXPR_INCR_COL )) >= 1 )
                      has_inc = True;

               if ( !has_sendto ) // no sendto
               {
                   return_value = axe+1;
                   return ( return_value );
               }

               if ( has_sendto && !has_alg ) // no alg, might still be ok...
	       {
		   if ( !has_srt || !has_stp || !has_inc ) // is srt/stp/inc there?
		   {
		     return_value = axe+1;    // no, its not filled in enough,
		     return ( return_value ); // give warning.
		   }
	       }
            }
            // else we're are not checking the SPEC,RELATIVE or ABSOLUTE variances.
         }
      }
   }
   TR_DEBUG1 ( PLOT_DATA_TOOL, BIT_5, 0, "pre_validate_plot_object() EXIT, fall thru return_value = %d", return_value );
   return ( return_value );

}

void
execute_plot_obj()
{

   int max_size = 1;
   UNO_Shmoo *plot_holder = plot_matrix->get_plot_ptr();

   TR_DEBUG2 ( PLOT_DATA_TOOL, BIT_4, 0, "execute_plot_obj() plot_holder = 0x%X, execute_plot_interlock = %d,  ENTER",
       plot_holder, execute_plot_interlock );
   if ( plot_holder && execute_plot_interlock == False ) 
      {
         SharedMemory::lock shmLock;
         int ax = 0, axes = plot_holder->GetNumAxes ();
         EVO_Axis *axis_ptr = NULL;
         plot_holder -> Register (); // This is done because removing an axis unregisters the test program 
                                     // and the plotviewer does not run after a deletion of an axis. 8-9-00 peh

         for ( ax =0; ax < axes; ax++ ) 
         {  // collect steps out of axises 6-30-94 VG
            axis_ptr = plot_holder->GetAxis ( ax );
            max_size *= ( axis_ptr->GetNumberOfSteps() + 1 );
            TR_DEBUG4 ( PLOT_DATA_TOOL, BIT_4, 0, "execute_plot_obj() axis %d (0x%X) points = %d, max = %d",
              ax, axis_ptr, axis_ptr->GetNumberOfSteps() + 1, max_size );

         }
   //      max_size = plot_holder->GetDataSpace()->GetDimInfo().GetNumElements();  // race conditioned... oops Mike

         plot_holder->SetSinglePointExec ( (boolean)False ); // set here no longer done in PVT, 6-22-94 VG
//         BaseSharedObjectPtr tmp_ptr = *plot_holder;
         if ( EV_Command (EXEC_OBJECT, *plot_holder) ) 
         {
            set_watch_cursor();
            if ( plot_view_comm ) 
            { // tell the PVT to use the watch cursor 6-22-94 VG
               execute_plot_interlock = True; // 7-12-94 VG
	       XtVaSetValues ( completionScrollBar, XmNsliderSize, 1, NULL); 
	       if ( plot_view_comm->get_child_pid() > 0 ) // LTXun06839 
	         plot_view_comm->notify_child( EV_INTERTOOL, EV_CURSOR_CHANGE );
               manage_completionDialog();
            }
         }
      }
   TR_DEBUG0 ( PLOT_DATA_TOOL, BIT_4, 0, "execute_plot_obj(): EXIT");

}

