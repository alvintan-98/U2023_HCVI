// PlotDataTool callbacks.cxx
//
//
// *****************************************************************************
//
//  Confidential and Proprietary.  Copyright (C) 1993 by LTX, San Jose, CA.
//  Unpublished - All Rights Reserved Under Copyright Laws Of The United States.
//                         All Rights Reserved.
//
//  LTX reserves all rights, title and interest with respect to copying,
//  modification or the distribution of such software programs and associated
//  documentation.
//
// *****************************************************************************
//
//  Module: callbacks.cxx
//
//  Created:
//
//  Purpose:
//
//  History:  Rev   Date     Intls  Comments
//            ---   ------   -----  --------------------------------------------
//            R5.6  06/20/96 DHJ    LTXtr06412:  Display RevisionData and
//                                  remove TARGET_NAME in help revision.
//
// *****************************************************************************

#include <Xm/Xm.h>
#include <strings.h>
#include <Xm/Form.h>
#include <Xm/Label.h>
#include <Xm/Text.h>
#include <Xm/Separator.h>
#include <Xm/FileSB.h>
#include <Xm/MessageB.h>
#include <Xm/SelectioB.h>
#include <Xm/Scale.h>
#include <Xm/ToggleB.h>
#include <Xm/TextF.h>
#include <Xm/ArrowBG.h>
#include <Xm/ScrollBar.h>
#include <Xm/AtomMgr.h>
#include <stdlib.h>
#include <X11/Xlib.h>
#include <stdio.h>
#include <tool_globals.hxx>
#include <xclasslib/x_geometry.hxx>

#include "stgcore_browser_support/browser_support.h"

#ifdef PURIFY_PURECOV
#include "purecov.h"
#endif /* PURIFY_PURECOV */

int direction = MOVE_DIR_NONE;
Widget object_finder = NULL;
Widget comment_id = NULL; 
Widget viewWidget = NULL;

extern Display *DisplayP;
extern Window WindowID;
extern Gcm *gcm;
extern EV_Comm *parent_comm;
extern evm_noname_privacy *object_holder;
extern const char *program_name;
extern ev_ExprDisplayMode ExprMode;
extern ev_SiteNumber siteNumber;
extern plot_frame *plot_matrix; // this is the main guy for the display 

void manage_deleteplotDialog();
void help_ontool();
void help_index();
void help_version();
const char* ev_GetLibraryRevision(); // not in any header files 4-23-94 VG
void enVision_print_utility ( Widget, Window, char* );
void evm_show_xdefault_dialog ();
void evm_destroy_xdefault_dialog ();
void exit_tool_really(int sig = 0);
void establish_context ( const char *new_name );
void got_plot_object( Widget, XtPointer, XmSelectionBoxCallbackStruct *callback_data );
void show_dialog ( Widget dialog ); // incorporates bquinn fix for disappeared boxes due to motif bug.
void set_watch_cursor();
void reset_tool_cursor ();
void siteChangeCB( Widget , XtPointer, XtPointer);
void manage_plotviewtoolmodeDialog();
void manage_testresultexpressionDialog();
void clone_callback();
void  set_execution_sensitivity();
boolean IsAtBreakPoint();
extern void invoke_plot_view();
extern EV_Comm *plot_view_comm;
extern void got_test_object ( Widget, XtPointer, XmSelectionBoxCallbackStruct * );
Widget test_object_finder=NULL;
extern void set_run_mode();
void take_down_pcd();
void set_halt_mode();
extern int show_tracking;
void manage_completionDialog();
extern int execute_plot_interlock;
void AlertStatus ( const char* string ); //86643 5/12/2004 VG

void arrowButton_callback(Widget , XtPointer , XtPointer call)
{
   static int i=0;
   /*SUPPRESS 594*/XmAnyCallbackStruct *acs=(XmAnyCallbackStruct*)call;

   switch (i) {
   case 0:  /* set direction to right */
      XtVaSetValues(arrowButton, XmNarrowDirection, XmARROW_RIGHT, NULL);
      XtUnmanageChild(moveButton);
      XtManageChild(arrowButton);
      direction = MOVE_DIR_RIGHT;
      i++;
      break;
   case 1:  /* set direction to down */
      XtVaSetValues(arrowButton, XmNarrowDirection, XmARROW_DOWN, NULL);
      direction = MOVE_DIR_DOWN;
      i++;
      break;
   case 2:  /* set direction to left */
      XtVaSetValues(arrowButton, XmNarrowDirection, XmARROW_LEFT, NULL);
      direction = MOVE_DIR_LEFT;
      i++;
      break;
   case 3:  /* set direction to up */
      XtVaSetValues(arrowButton, XmNarrowDirection, XmARROW_UP, NULL);
      direction = MOVE_DIR_UP;
      i++;
      break;
   case 4:  /* set direction to none */
      XtUnmanageChild(arrowButton);
      XtManageChild(moveButton);
      direction = MOVE_DIR_NONE;
      i=0;
      break;
   }
   plot_matrix->setMoveDirection(direction);
}

void plotButton_callback(Widget , XtPointer , XtPointer )
{

     object_finder = enVision_object_list( object_finder, main_window, EV_SHMOO, (XtCallbackProc)got_plot_object, "Plot", "Plot_enVisionObjectDialog" );

}

// this callback is no longer a bx gend callback 11/18/03 VG
void destroy_tool(Widget, XtPointer, XtPointer)
{
   if ( object_holder )
       object_holder->close_tool_request();
   else
       exit_tool_really();
}

void displayMenu_callback(Widget, XtPointer client, XtPointer)
{
    intptr_t number = reinterpret_cast<intptr_t>(client);	// 32_to_64_porting
    switch (number)
    {
      case 0: ExprMode = ev_ShowValue; break; /* display value */
      case 1: ExprMode = ev_ShowExpr; break; /* display expression */
      case 2: ExprMode = ev_ShowMultiValue; break; // multiValue
      case 3: ExprMode = ev_ShowMultiRange; break; // multiRange
      default: break;
    }
    plot_matrix->setExprDisplay ( ( int)ExprMode );
    Expr::SetDisplayMode(ExprMode);
    plot_matrix->update();
    plot_matrix->draw_list();
}

void fileButton_callback(Widget, XtPointer client, XtPointer )
{

   intptr_t number = reinterpret_cast<intptr_t>(client); // 32_to_64_porting
   switch (number) {
   case 0:  /* find */
     object_finder = enVision_object_list(object_finder, main_window, EV_SHMOO, (XtCallbackProc)got_plot_object, "Plot", "Plot_enVisionObjectDialog" );
      break;
   case 1:  /* delete */
      manage_deleteplotDialog();
      break;
   case 2:  /* clone */
      clone_callback();
      break;
   case 3:  /* load */
      break;
   case 4:  /* save */
      break;
   case 5:  /* print */
      enVision_print_utility(main_window, XtWindow(main_window), program_name);
      break;
   case 6:  /* exit */
     if ( object_holder ) {
         object_holder->close_tool_request();
     }
     else {
         exit_tool_really();  
     }
     break;
   default:
      break;
   }

}

void editButton_callback(Widget , XtPointer client, XtPointer )
{
   intptr_t number = reinterpret_cast<intptr_t>(client);  // 32_to_64_porting
   switch (number) {
   case 0:  /* PlotViewTool Mode... */
      manage_plotviewtoolmodeDialog();
      break;
   case 1:  /* test result expression */
      manage_testresultexpressionDialog();
      break;
   case 2:  /* comments */
      comment_id = enVision_comment_dialog(main_window, comment_id, (BaseSymbol *)object_holder->get_object() );
      break;
   default:
      break;
   }
}

void viewButton_callback(Widget, XtPointer client, XtPointer )
{
    intptr_t number = reinterpret_cast<intptr_t>(client);  // 32_to_64_porting
    switch (number)
    {
      case 0:  /* view site */
      {
          if ( viewWidget == NULL) // make initial value what's in the test program.
          { 
              siteNumber = (ev_SiteNumber)EV_CURTP->GetDisplayableSite();
          }
          TR_DEBUG1(PLOT_DATA_TOOL,BIT_0,0,"in viewSiteCB(), number %d\n",(int)siteNumber);
          viewWidget = enVision_site_dialog( viewWidget, main_window, siteChangeCB, siteNumber);
      }
      break;
      default:
        break;
   }
}
 
void optionsButton_callback(Widget w, XtPointer client, XtPointer)
{

   intptr_t number = reinterpret_cast<intptr_t>(client);  // 32_to_64_porting
   switch (number)
   {
     case 0:  /* Xdefault */
       evm_show_xdefault_dialog();
       break;
     case 1: /* Save Geometry */
       printf( "%s\n", save_position(w).c_str() );
       break;
     default:
       break;
   }
}
void helpButton_callback(Widget , XtPointer client, XtPointer call)
{
   intptr_t number = reinterpret_cast<intptr_t>(client);  // 32_to_64_porting
   /*SUPPRESS 594*/XmAnyCallbackStruct *acs=(XmAnyCallbackStruct*)call;
   switch (number) {
   case 0:  /* on tool */
      help_ontool();
      break;
   case 1:  /* index */
      help_index();
      break;
   case 2:  /* on version */
      help_version();
      break;
   default:
      break;
   }
}

void manage_deleteplotDialog()
{
   if (! XtIsRealized(deleteplotMessageBox)) {
      XtUnmanageChild(XmMessageBoxGetChild(deleteplotMessageBox, XmDIALOG_HELP_BUTTON));
   }
   XtManageChild(deleteplotMessageBox);
}

/****************************************************************************
 *    help_ontool() : this callback will pull up framemaker with the
 *                    ErrorTool help file.
 ***************************************************************************/

void help_ontool()
{
    stgcore::Browser::OpenHelp("Characterization", "section_PlotDataTool");
}


/****************************************************************************
 *    help_index() : this callback will pull up framemaker with the
 *                   Index help file.
 ***************************************************************************/

void help_index()
{
    stgcore::Browser::OpenHelp();
}

void help_version()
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

   char* szAboutText = GetVersionString(program_name);

   if(szAboutText)
   {
       if (! XtIsRealized(versionMessageBox)) {
          XtUnmanageChild(XmMessageBoxGetChild(versionMessageBox, XmDIALOG_HELP_BUTTON));
          XtUnmanageChild(XmMessageBoxGetChild(versionMessageBox, XmDIALOG_CANCEL_BUTTON));
          XmString mess = XmStringCreateSimple ( szAboutText );
          XtSetArg ( wargs[0], XmNmessageString, mess );
          XtSetValues ( versionMessageBox, wargs, 1 );
          XmStringFree ( mess );
       }
       XtManageChild(versionMessageBox);

       delete[] szAboutText;
   }
}

void label_callback(Widget widget, XtPointer, XtPointer )
{
    char *text = NULL;
    if (text = XmTextGetString(widget))
    {
        UNO_Shmoo *current_obj = NULL;
        {
            SharedMemory::lock shmLock;
            current_obj = (UNO_Shmoo*) object_holder->get_object();
            TR_DEBUG3 ( PLOT_DATA_TOOL, BIT_8, 0, "label_callback ( widget = 0x%X (%s) ) = %s",
                   widget, XtName (widget), text );
            if ( current_obj )
                current_obj->SetTitle ( text ); // attempt object rename
        }
        XtFree(text);
    }
}

void object_rename_callback(Widget w , XtPointer , XtPointer call)
{

   /*SUPPRESS 594*/XmAnyCallbackStruct *acs=(XmAnyCallbackStruct*)call;

   SharedMemory::lock shmLock;
   char *new_object_name = XmTextGetString(w);
   BaseSymbol *current_obj = object_holder->get_object();
   if ( current_obj ) {
      current_obj->Rename ( new_object_name ); // attempt object rename
   }
   else {
      establish_context ( new_object_name ); // make something out of nothing...  added 5-2-93 VG
   }

}


/* ARGSUSED */
void
addtrackingrow_callback(Widget, XtPointer, XtPointer call)
{
	/*SUPPRESS 594*/XmAnyCallbackStruct *acs=(XmAnyCallbackStruct*)call;
}

/* ARGSUSED */
void
algorithm_callback(Widget, XtPointer, XtPointer call)
{
	/*SUPPRESS 594*/XmAnyCallbackStruct *acs=(XmAnyCallbackStruct*)call;
}

/* ARGSUSED */
void
deleteplot_callback(Widget, XtPointer client, XtPointer)
{

   intptr_t number = reinterpret_cast<intptr_t>(client);  // 32_to_64_porting

   switch (number) {
   case 0:
      {
         SharedMemory::lock shmLock;
         BaseSymbol *current_obj = object_holder->get_object();
         if (EV_CURTP->GetState() == EV_TP_BREAK) // don't allow deletes during a break
         {
            set_message_text ( "Can't delete at a break point");
            return;
         }
         if ( current_obj ) {
	    object_holder->object_change_tool_own ( NULL );
            if ( current_obj->AmIRegistered() ) {
	       UNO_Shmoo *plot_ptr = (UNO_Shmoo *)current_obj;
               plot_ptr->UnRegister (); // unregister object
            }
	    object_holder->clear_object_reference(); // 8-5-94 VG
            
            EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // MEM 146032 01-15-2013 Tell who ever is listening to stop listening
            EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 02-25-2013 So no other messages are sent
            XFlush(gcm->get_display());            // now flush that message out quickly

            current_obj->Destruct();
            EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 02-25-2013 So no other messages are sent
            EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// MEM 146032 01-15-2013 Tell who ever is listening to START listening
                                                            // Note that we're sort of hacking this but, we want the flow tool
                                                            // to reread the subflow when this message is recieved
            XFlush(gcm->get_display());            // now flush that message out quickly

	    current_obj = NULL;
            set_motif_text ( commandTextField, "" );
            set_motif_text ( objNameText, "" );
            set_motif_text ( plottitleTextField, "" );
            set_message_text ( "Deleted Plot object" );  // 8-4-93 VG
            plot_matrix->set_plot_ptr ( NULL );
            plot_matrix->set_axis_ptr ( NULL );
            plot_matrix->configure_object_matrix();
            plot_matrix->update();
            plot_matrix->draw_list(); 
         }
         else
            set_message_text ("Object is not deletable.");
      }
      break;
   default:
      break;
   }

}

void delete_anon_object ()
{
  SharedMemory::lock shmLock;
  BaseSymbol *current_obj = object_holder->get_object();
  if ( current_obj && current_obj->GetName() == NULL )
    {
      if ( current_obj->AmIRegistered() )
	{
	  UNO_Shmoo *plot_ptr = (UNO_Shmoo *)current_obj;
	  plot_ptr->UnRegister (); // unregister object
	}
      object_holder->clear_object_reference(); // 8-5-94 VG
      fprintf(stderr, "delete_anon_object EV_TP_NT_STARTBATCH\n");
      EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // MEM 146032 01-15-2013 Tell who ever is listening to stop listening
      EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 02-25-2013 So no other messages are sent
      XFlush(gcm->get_display());            // now flush that message out quickly

      current_obj->Destruct();
      EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 02-25-2013 So no other messages are sent
      EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// MEM 146032 01-15-2013 Tell who ever is listening to START listening
                                                      // Note that we're sort of hacking this but, we want the flow tool
                                                      // to reread the subflow when this message is recieved
      XFlush(gcm->get_display());            // now flush that message out quickly

      current_obj = NULL;
      object_holder->object_change_tool_own ( NULL );
      plot_matrix->set_plot_ptr ( NULL );
      plot_matrix->set_axis_ptr ( NULL );
    }
}

/* ARGSUSED */
void
executeButton_callback(Widget, XtPointer, XtPointer call)
{
   /*SUPPRESS 594*/XmAnyCallbackStruct *acs=(XmAnyCallbackStruct*)call;
   set_execution_sensitivity();  // 12-06-02 MEM LTXun22094
   if ( !IsAtBreakPoint()) {       
       set_message_text ( "Not at a breakpoint." );
       return;
   }
   set_run_mode();
}

/* ARGSUSED */
void
executionMenu_callback(Widget, XtPointer client, XtPointer call)
{

   SharedMemory::lock shmLock;
   intptr_t number = reinterpret_cast<intptr_t>(client);  // 32_to_64_porting
   UNO_Shmoo *plot_tmp;
   /*SUPPRESS 594*/XmAnyCallbackStruct *acs=(XmAnyCallbackStruct*)call;

   plot_tmp = plot_matrix->get_plot_ptr();
   if ( plot_tmp != NULL ) {
      switch (number) {
      case 0:  /* real time */
         plot_tmp->SetIncrementalExec ( ev_True );
         break;
      case 1:  /* collect */
      case 2:  /* preview */
         plot_tmp->SetIncrementalExec ( ev_False );
         break;
      default:
         break;
      }
   }

}

/* ARGSUSED */
void
findparameter_callback(Widget, XtPointer, XtPointer call)
{
	/*SUPPRESS 594*/XmAnyCallbackStruct *acs=(XmAnyCallbackStruct*)call;
}

/* ARGSUSED */
void
findpingroup_callback(Widget, XtPointer, XtPointer call)
{
	/*SUPPRESS 594*/XmAnyCallbackStruct *acs=(XmAnyCallbackStruct*)call;
}

/* ARGSUSED */
void
graphButton_callback(Widget, XtPointer, XtPointer call)
{

   /*SUPPRESS 594*/XmAnyCallbackStruct *acs=(XmAnyCallbackStruct*)call;
   invoke_plot_view();

}

/* ARGSUSED */
void
haltButton_callback(Widget, XtPointer, XtPointer call)
{

   /*SUPPRESS 594*/XmAnyCallbackStruct *acs=(XmAnyCallbackStruct*)call;
   set_halt_mode();

}

/* ARGSUSED */
void
horizontalScrollBar_callback(Widget, XtPointer, XtPointer call)
{
	/*SUPPRESS 594*/XmAnyCallbackStruct *acs=(XmAnyCallbackStruct*)call;
}

/* ARGSUSED */
void
pindisplaymode_callback(Widget, XtPointer, XtPointer call)
{
	/*SUPPRESS 594*/XmAnyCallbackStruct *acs=(XmAnyCallbackStruct*)call;
}

/* ARGSUSED */
void
plottitleTextField_callback(Widget w, XtPointer, XtPointer call)
{

   /*SUPPRESS 594*/XmAnyCallbackStruct *acs=(XmAnyCallbackStruct*)call;
   char *title = XmTextFieldGetString(w);
   UNO_Shmoo *plot_tmp;
   SharedMemory::lock shmLock;

   plot_tmp = plot_matrix->get_plot_ptr();
   if ( plot_tmp != NULL ) {
      plot_tmp->SetTitle(title);
   }
   XtFree(title);

}

/* ARGSUSED */
void
plotviewtoolmode_callback(Widget, XtPointer, XtPointer call)
{

   /*SUPPRESS 594*/XmAnyCallbackStruct *acs=(XmAnyCallbackStruct*)call;

   if ( XmToggleButtonGetState(defaultToggleButton) ) {
      plot_view_comm->set_uif1 ( MODE_PLOT_DEFAULT );
   }
   else if ( XmToggleButtonGetState(twodbooleanToggleButton) ) {
      plot_view_comm->set_uif1 ( MODE_PLOT_2D );
   }
   else if ( XmToggleButtonGetState(spreadsheetToggleButton) ) {
      plot_view_comm->set_uif1 ( MODE_SPREADSHEET );
   }
   else if ( XmToggleButtonGetState(textToggleButton) ) {
      plot_view_comm->set_uif1 ( MODE_TEXT );
   }

}

/* ARGSUSED */
void
selectpin_callback(Widget, XtPointer, XtPointer call)
{
	/*SUPPRESS 594*/XmAnyCallbackStruct *acs=(XmAnyCallbackStruct*)call;
}

/* ARGSUSED */
void
selectpingroup_callback(Widget, XtPointer, XtPointer call)
{
	/*SUPPRESS 594*/XmAnyCallbackStruct *acs=(XmAnyCallbackStruct*)call;
}

/* ARGSUSED */
void
someMenu_callback(Widget, XtPointer client, XtPointer call)
{

   intptr_t number = reinterpret_cast<intptr_t>(client);  // 32_to_64_porting
   /*SUPPRESS 594*/XmAnyCallbackStruct *acs=(XmAnyCallbackStruct*)call;
   SharedMemory::lock shmLock;
   UNO_Shmoo *plot_tmp;


   plot_tmp = plot_matrix->get_plot_ptr();
   switch (number) {
   case 0:  /* Last RTLS */
      if ( plot_tmp != NULL ) {
         plot_tmp->SetLastTestRtls( 0, ev_True );
      }
      XtVaSetValues(testButton, XmNsensitive, False, NULL);
      XtVaSetValues(testTextField, XmNsensitive, False, NULL);
      break;
   case 1:  /* Test Object */
      if ( plot_tmp != NULL ) {
         plot_tmp->SetLastTestRtls( 0, ev_False );
      }
      XtVaSetValues(testButton, XmNsensitive, True, NULL);
      XtVaSetValues(testTextField, XmNsensitive, True, NULL);
      break;
   default:
      break;
   }

}

/* ARGSUSED */
void
testButton_callback(Widget, XtPointer, XtPointer call)
{
   /*SUPPRESS 594*/XmAnyCallbackStruct *acs=(XmAnyCallbackStruct*)call;
   test_object_finder = unison_testgroup_finder ( test_object_finder, //  selection_dialog
					 main_window,  // parent widget
					 0, // 0=tg,1=ctg,2=tg+ctg
					 (XtCallbackProc)got_test_object, //ok_callback
					 "TestGroup Object:", // list_name
					 "Find TestGroups" ); // dialog name
}

/* ARGSUSED */
void
testfailcountToggleButton_callback(Widget, XtPointer, XtPointer call)
{

   /*SUPPRESS 594*/XmToggleButtonCallbackStruct *acs=(XmToggleButtonCallbackStruct*)call;
   UNO_Shmoo *plot_tmp;
   SharedMemory::lock shmLock;

   plot_tmp = plot_matrix->get_plot_ptr();
   if ( plot_tmp != NULL ) {
      plot_tmp->SetPatCntOnFail( 0, acs->set ? ev_True : ev_False );
   }

}

/* ARGSUSED */
void
testresultsexpression_callback(Widget, XtPointer, XtPointer call)
{
#ifdef OBSOLETE_IN_CHAR
   /*SUPPRESS 594*/XmAnyCallbackStruct *acs=(XmAnyCallbackStruct*)call;
   char *testresults = XmTextFieldGetString(expressionTextField);
   UNO_Shmoo *plot_tmp;
   SharedMemory::lock shmLock;

   plot_tmp = plot_matrix->get_plot_ptr();
   if ( plot_tmp != NULL ) {
      EVO_TestSpace& space = plot_tmp->GetTestSpace( 0 );
      space.ChangeDataGen( testresults, 0 );
      set_motif_text ( expressionTextField, space.GetDataGenStr( 0 ) );
      set_motif_text ( valueTextField, space.GetDataGenVal(0, NATURAL_FORMAT) );
   }
   XtFree(testresults);
#endif
}

/* ARGSUSED */
void
trackingMenu_callback(Widget, XtPointer client, XtPointer call)
{

   /*SUPPRESS 594*/XmAnyCallbackStruct *acs=(XmAnyCallbackStruct*)call;

   intptr_t number = reinterpret_cast<intptr_t>(client);  // 32_to_64_porting
   switch (number) {
   case 0:
      show_tracking = HIDE_TRACKING;
      plot_matrix->configure_object_matrix();
      break;
   case 1:
      show_tracking = SHOW_TRACKING;
      plot_matrix->configure_object_matrix();
      break;
   default:
      break;
   }
   plot_matrix->update();
   plot_matrix->draw_list();

}

/* ARGSUSED */
void
verticalScrollBar_callback(Widget, XtPointer, XtPointer call)
{
	/*SUPPRESS 594*/XmAnyCallbackStruct *acs=(XmAnyCallbackStruct*)call;
}

/* ARGSUSED */
void
viewsite_callback(Widget, XtPointer, XtPointer call)
{
	/*SUPPRESS 594*/XmAnyCallbackStruct *acs=(XmAnyCallbackStruct*)call;
}

void
manage_plotviewtoolmodeDialog()
{

   if (! XtIsRealized(plotviewtoolmodeSelectionBox)) {
      XtUnmanageChild(XmSelectionBoxGetChild(plotviewtoolmodeSelectionBox, XmDIALOG_SELECTION_LABEL));
      XtUnmanageChild(XmSelectionBoxGetChild(plotviewtoolmodeSelectionBox, XmDIALOG_TEXT));
      XtUnmanageChild(XmSelectionBoxGetChild(plotviewtoolmodeSelectionBox, XmDIALOG_HELP_BUTTON));
   }
   XtManageChild(plotviewtoolmodeSelectionBox);

}

void
manage_testresultexpressionDialog()
{
#ifdef OBSOLETE_IN_CHAR
   SharedMemory::lock shmLock;
   UNO_Shmoo *plot_tmp;

   plot_tmp = plot_matrix->get_plot_ptr();
   if ( plot_tmp != NULL ) {
      EVO_TestSpace& space = plot_tmp->GetTestSpace( 0 );
      set_motif_text ( expressionTextField, space.GetDataGenStr( 0 ) );
      set_motif_text ( valueTextField, space.GetDataGenVal(0, NATURAL_FORMAT) );
   }
   if (! XtIsRealized(testresultexpressionSelectionBox)) {
      XtUnmanageChild(XmSelectionBoxGetChild(testresultexpressionSelectionBox, XmDIALOG_SELECTION_LABEL));
      XtUnmanageChild(XmSelectionBoxGetChild(testresultexpressionSelectionBox, XmDIALOG_TEXT));
      XtUnmanageChild(XmSelectionBoxGetChild(testresultexpressionSelectionBox, XmDIALOG_HELP_BUTTON));
      XtManageChild(XmSelectionBoxGetChild(testresultexpressionSelectionBox, XmDIALOG_APPLY_BUTTON));
   }
   XtManageChild(testresultexpressionSelectionBox);
#endif
}

void
clone_callback()
{

   SharedMemory::lock shmLock;
   UNO_Shmoo *loco = (UNO_Shmoo*)object_holder->get_object();
   UNO_Shmoo *clone_boy = NULL;

   if ( loco ) {

        EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // MEM 146032 01-15-2013 Tell who ever is listening to stop listening
        EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 02-25-2013 So no other messages are sent
        XFlush(gcm->get_display());            // now flush that message out quickly
        
        clone_boy = new(BASE_SHMINFO) UNO_Shmoo ( *loco );
        
        EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 02-25-2013 So no other messages are sent
        EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// MEM 146032 01-15-2013 Tell who ever is listening to START listening
                                                        // Note that we're sort of hacking this but, we want the flow tool
                                                        // to reread the subflow when this message is recieved
        XFlush(gcm->get_display());            // now flush that message out quickly
   }

   if ( clone_boy )
   {
       set_message_text ( "Cloned Plot" );
       object_holder->object_change_tool_own ( (BaseSymbol *)clone_boy );
       plot_matrix->set_plot_ptr(clone_boy);
   }
   else {
      set_message_text ( "Clone Operation failed ! cloned object is NULL" );
   }

}



/* ARGSUSED */
void
commandTextField_callback(Widget w, XtPointer client, XtPointer call)
{

   SharedMemory::lock shmLock;
   bgo_frame *selectedBgo = NULL;
   int row;
   int col;
   char *text;
   intptr_t number = reinterpret_cast<intptr_t>(client);  // 32_to_64_porting
   /*SUPPRESS 594*/XmAnyCallbackStruct *acs=(XmAnyCallbackStruct*)call;

   selectedBgo = plot_matrix->getSelectedBgo();
   if ( selectedBgo ) {
      row = plot_matrix->getSelectRow();
      col = plot_matrix->getSelectCol();
      if (text = XmTextFieldGetString(w)) {
         if ( *text ) {
            plot_matrix->set_text ( row, col, text, 0, plot_matrix->get_site_number() );
         }
         else {
            plot_matrix->set_text ( row, col, NULL, 0, plot_matrix->get_site_number() );
         }
         XtFree(text);
      }
   }

}

/* ARGSUSED */
void
commandTextField_callback1(Widget w, XtPointer client, XtPointer call)
{

   SharedMemory::lock shmLock;
   bgo_frame *selectedBgo = NULL;
   int row;
   int col;
   char *text;
   intptr_t number = reinterpret_cast<intptr_t>(client);  // 32_to_64_porting
   /*SUPPRESS 594*/XmAnyCallbackStruct *acs=(XmAnyCallbackStruct*)call;

   selectedBgo = plot_matrix->getSelectedBgo();
   if ( selectedBgo ) {
      row = plot_matrix->getSelectRow();
      col = plot_matrix->getSelectCol();
      if (text = XmTextFieldGetString(w)) {
         selectedBgo->labelString(text);
         selectedBgo->show();
         XtFree(text);
      }
   }

}

void
set_halt_mode()
{

   UNO_Shmoo *plot_tmp = NULL;

   TR_DEBUG0 ( PLOT_DATA_TOOL, BIT_3, 0, "set_halt_mode(): ENTER");

   plot_tmp = plot_matrix->get_plot_ptr();
   if ( plot_tmp != NULL ) {
      plot_tmp->SetHalt ( (boolean)True );
      reset_tool_cursor();   // change cursor to arrow
      set_message_text ( "Halting plot." );
      set_message_text ( "Halting plot.." );
      set_message_text ( "Halting plot..." );
   }

   take_down_pcd();
   set_message_text ( "Plot Halted" );
   execute_plot_interlock = False; // Thanks, Hal, 5-12-94 VG

   // send message to pvt to update, 101514 plotview support
   if ( plot_view_comm )
     {
       SharedMemory::lock shmLock; // sem it ?
       plot_view_comm->notify_child( EV_INTERTOOL, EV_QUIT );
     }

   set_message_text ( "Plot Halted." );

   TR_DEBUG0 ( PLOT_DATA_TOOL, BIT_3, 0, "set_halt_mode(): EXIT");

}

void
take_down_pcd()  // 7-13-94 VG
{
  
  if ( XtIsManaged (completionSelectionBox))
    XtUnmanageChild(completionSelectionBox);

}

void
manage_completionDialog()
{

   if (! XtIsRealized(completionSelectionBox)) {
      XtUnmanageChild(XmSelectionBoxGetChild(completionSelectionBox, XmDIALOG_SELECTION_LABEL));
      XtUnmanageChild(XmSelectionBoxGetChild(completionSelectionBox, XmDIALOG_TEXT));
      //BQ XtUnmanageChild(XmSelectionBoxGetChild(completionSelectionBox, XmDIALOG_OK_BUTTON));
      XtUnmanageChild(XmSelectionBoxGetChild(completionSelectionBox, XmDIALOG_CANCEL_BUTTON));
      XtUnmanageChild(XmSelectionBoxGetChild(completionSelectionBox, XmDIALOG_HELP_BUTTON));
   }
   XtManageChild(completionSelectionBox);

}

