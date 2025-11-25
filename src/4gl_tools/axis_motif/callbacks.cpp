// AxisTool callbacks.cxx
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
#include "include/evm_noname.hxx"
#include "include/fm_tool_help.h"
#include <tool_frames.hxx>
#include "include/motif_common.hxx"
#include "include/ev_motif_common.hxx"
#include "include/Axis.hxx"
#include <xclasslib/x_geometry.hxx>
#include "UtlObjectFinder.h"

#include "stgcore_browser_support/browser_support.h"

#ifdef PURIFY_PURECOV
#include "purecov.h"
#endif /* PURIFY_PURECOV */

int direction = MOVE_DIR_NONE;
utlObjectFinderDialog* axisFinder = nullptr;
Widget comment_id = NULL; 
Widget viewWidget = NULL;

extern Widget Shell000;
extern Display *DisplayP;
extern Window WindowID;
extern Gcm *gcm;
extern EV_Comm *parent_comm;
extern evm_noname *axis_holder;
extern const char *program_name;
extern ev_ExprDisplayMode ExprMode;
extern ev_SiteNumber siteNumber;
extern axis_frame *axis_matrix; // this is the main guy for the display 

void manage_deleteaxisDialog();
void help_ontool();
void help_index();
void help_version();
void load_current_axis_ptr (EVO_Axis *axis_ptr);
const char* ev_GetLibraryRevision(); // not in any header files 4-23-94 VG
void enVision_print_utility ( Widget, Window, const char* );
void evm_show_xdefault_dialog ();
void evm_destroy_xdefault_dialog ();
void exit_tool_really(int sig= 0);
void holder_loads_axis ( BaseSymbol *basesymbol_ptr );  // in axis_support.cxx,  5-9-95 VG
void got_axis_object( Widget, XtPointer, XmSelectionBoxCallbackStruct *callback_data );
void show_dialog ( Widget dialog ); // incorporates bquinn fix for disappeared boxes due to motif bug.
void set_watch_cursor();
void reset_tool_cursor ();
void siteChangeCB( Widget , XtPointer, XtPointer);
void update_steps(); //in enVisionInit.cxx, 10-24-95 VG
void autogen_axis(); // when you dont have one and you need one... 5-25-95 VG
void increment_broadcast_count();
void clear_broadcast_count();
int get_broadcast_mode();
int get_broadcast_count();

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
   axis_matrix->setMoveDirection(direction);
}

void showAxisFinder()
{
    if (!axisFinder)
        axisFinder = utlCreateObjectFinder(main_window, gcm);
    axisFinder->ShowFinder(EV_AXIS, (XtCallbackProc)got_axis_object);
}

void axisButton_callback(Widget , XtPointer , XtPointer )
{
    showAxisFinder();
}

void deleteaxis_callback(Widget, XtPointer client, XtPointer)
{
   std::intptr_t number = reinterpret_cast<std::intptr_t>(client);
   switch (number)
   {
     case 0:
     {
         SharedMemory::lock shmLock;
         TR_DEBUG0 ( AXIS_TOOL, BIT_3, 0, "deleteaxis_callback()");
         BaseSymbol *current_obj = axis_holder->get_object();
         if ( current_obj )
         {
	     char buffer[1024];
	     const char *ao_name = NULL;
	     ao_name = current_obj->GetName();
	     if ( ao_name != NULL )
	       sprintf ( buffer, "Deleted Axis object %s", EV_NS(ao_name) );
	     else sprintf ( buffer, "Deleted Axis object");
             set_message_text ( buffer );  
             axis_matrix->set_axis_ptr ( NULL );
             axis_matrix->update();
             axis_matrix->draw_list();
             if ( current_obj->AmIRegistered() )
                 current_obj->UnRegister (); // unregister object
             axis_holder->clear_object_reference(); // 8-5-94 VG
                                                    // 
             EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // SPR 145836 2013-07-23 MEM Tell who ever is listening to stop listening
             EV_CURTP->SetDoNotify(FALSE);          // SPR 145836 2013-07-23 MEM So no other messages are sent
             XFlush(gcm->get_display());            // SPR 145836 2013-07-23 MEM now flush that message out quickly

             current_obj->Destruct();

             EV_CURTP->SetDoNotify(TRUE);          //  SPR 145836 2013-07-23 MEM So no other messages are sent
             EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);//  SPR 145836 2013-07-23 MEM Tell who ever is listening to START listening
             XFlush(gcm->get_display());            //  SPR 145836 2013-07-23 MEMnow flush that message out quickly

             set_motif_text( axisText, NULL ); 
             set_motif_text( commandText, NULL );
             set_motif_text( stepsText, NULL );  // LTXtr06710 delete doesnt cleanup 12-3-96 VG
             set_motif_text( stepsValueText, NULL );
             set_motif_text( titleText, NULL );
         }
         else
            set_message_text ("Object is not deletable.");
     }
     break;
     case 1:
     default:
       break;
   }
}


void delete_anon_axis() // val_SUSTAINING_79759
{
  TR_DEBUG0 ( AXIS_TOOL, BIT_3, 0, "delete_anon_axis()");
  SharedMemory::lock shmLock;
  BaseSymbol *current_obj = axis_holder->get_object();
  if ( current_obj && current_obj->GetName() == NULL )
    {
      axis_matrix->set_axis_ptr ( NULL );
      if ( current_obj->AmIRegistered() )
	current_obj->UnRegister (); // unregister object
      axis_holder->clear_object_reference(); // 8-5-94 VG

      EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // SPR 145836 2013-07-23 MEM Tell who ever is listening to stop listening
      EV_CURTP->SetDoNotify(FALSE);          // SPR 145836 2013-07-23 MEM So no other messages are sent
      XFlush(gcm->get_display());            // SPR 145836 2013-07-23 MEM now flush that message out quickly

      current_obj->Destruct();

      EV_CURTP->SetDoNotify(TRUE);          //  SPR 145836 2013-07-23 MEM So no other messages are sent
      EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);//  SPR 145836 2013-07-23 MEM Tell who ever is listening to START listening
      XFlush(gcm->get_display());            //  SPR 145836 2013-07-23 MEMnow flush that message out quickly

      current_obj = NULL;
    }
}

// we want to exit, check for anonymous objects along the way.
void destroy_tool(Widget, XtPointer, XtPointer)
{
  TR_DEBUG0 ( AXIS_TOOL, BIT_3, 0, "destroy_tool()");
  if ( axis_holder )
    axis_holder->close_tool_request(); // bring up the box for the 1st exit request
  else // something is wrong, just exit
    exit_tool_really(); 
}

void displayMenu_callback(Widget, XtPointer client, XtPointer)
{
    std::intptr_t number = reinterpret_cast<std::intptr_t>(client);
    switch (number)
    {
      case 0: ExprMode = ev_ShowValue; break; /* display value */
      case 1: ExprMode = ev_ShowExpr; break; /* display expression */
      case 2: ExprMode = ev_ShowMultiValue; break; // multiValue
      case 3: ExprMode = ev_ShowMultiRange; break; // multiRange
      default: break;
    }
    axis_matrix->setExprDisplay ( ( int)ExprMode );
    Expr::SetDisplayMode(ExprMode);
    axis_matrix->update();
    axis_matrix->draw_list();
}

void fileButton_callback(Widget, XtPointer client, XtPointer )
{
   std::intptr_t number = reinterpret_cast<std::intptr_t>(client);
   switch (number)
   {
   case 0:  /* find */
     showAxisFinder();
      break;
   case 1:  /* delete */
      manage_deleteaxisDialog();
      break;
   case 2:  /* clone */
   {
       SharedMemory::lock shmLock;
       EVO_Axis *loca = (EVO_Axis*)axis_holder->get_object();
       EVO_Axis *clone_girl = NULL;
       if ( loca )
       {
         EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // SPR 145836 2013-07-23 MEM Tell who ever is listening to stop listening
         EV_CURTP->SetDoNotify(FALSE);          // SPR 145836 2013-07-23 MEM So no other messages are sent
         XFlush(gcm->get_display());            // SPR 145836 2013-07-23 MEM now flush that message out quickly

         clone_girl = new(BASE_SHMINFO) EVO_Axis ( *loca );

         EV_CURTP->SetDoNotify(TRUE);          //  SPR 145836 2013-07-23 MEM So no other messages are sent
         EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);//  SPR 145836 2013-07-23 MEM Tell who ever is listening to START listening
         XFlush(gcm->get_display());            //  SPR 145836 2013-07-23 MEMnow flush that message out quickly

       } 
       if ( clone_girl )
       {
           set_message_text ( "cloned Axis" );
           axis_holder->object_change_tool_own ( (BaseSymbol *)clone_girl );
       }
       else set_alert_text ( "Clone Operation failed ! cloned object is NULL" );          
   }
   break;
   case 3: break;   /* load */
   case 4: break;   /* save */
   case 5:  /* print */
      if (axis_holder->get_object())
         enVision_print_utility(main_window, XtWindow(main_window), program_name);
      else
         set_alert_text ( "Object is set to Private or no object has been selected" );
      break;
   case 6:  /* exit */
     set_message_text ( "Close tool." ); 
     destroy_tool ( NULL, NULL, NULL );
     break;
   default:
      break;
   }
}

void editButton_callback(Widget , XtPointer client, XtPointer )
{
   std::intptr_t number = reinterpret_cast<std::intptr_t>(client);
   switch (number) {
   case 0:  /* comments */
      comment_id = enVision_comment_dialog(main_window, comment_id, (BaseSymbol *)axis_holder->get_object() );
      break;
   default:
      break;
   }
}

void viewButton_callback(Widget, XtPointer client, XtPointer )
{
    std::intptr_t number = reinterpret_cast<std::intptr_t>(client);
    switch (number)
    {
      case 0:  /* view site */
      {
          if ( viewWidget == NULL) // make initial value what's in the test program.
          { 
              siteNumber = (ev_SiteNumber)EV_CURTP->GetDisplayableSite();
          }
          TR_DEBUG1(AXIS_TOOL,BIT_0,0,"in viewSiteCB(), number %d\n",(int)siteNumber);
          viewWidget = enVision_site_dialog( viewWidget, main_window, siteChangeCB, siteNumber);
      }
      break;
      default:
        break;
   }
}
 
void optionsButton_callback(Widget w, XtPointer client, XtPointer)
{
   std::intptr_t number = reinterpret_cast<std::intptr_t>(client);
   switch (number)
   {
     case 0:  /* Xdefault */
       evm_show_xdefault_dialog();
       break;
     case 1:  /*save Geometry */
	 printf( "%s\n", save_position(w).c_str() );
       break;
     default:
       break;
   }
}
void helpButton_callback(Widget , XtPointer client, XtPointer call)
{
   std::intptr_t number = reinterpret_cast<std::intptr_t>(client);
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

void manage_deleteaxisDialog()
{
   if (! XtIsRealized(deleteaxisMessageBox)) {
      XtUnmanageChild(XmMessageBoxGetChild(deleteaxisMessageBox, XmDIALOG_HELP_BUTTON));
   }
   XtManageChild(deleteaxisMessageBox);
}


/****************************************************************************
 *    help_ontool() : this callback will pull up framemaker with the
 *                    ErrorTool help file.
 ***************************************************************************/
void help_ontool()
{
    stgcore::Browser::OpenHelp("Characterization", "section_AxisTool");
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
          XmString mess = XmStringCreateSimple(szAboutText);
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
    // 118045 2007-12-27 MEM
    char *text = XmTextGetString(widget);
    SharedMemory::lock shmLock;
    EVO_Axis *current_obj = (EVO_Axis*) axis_holder->get_object();
    if ( current_obj  == NULL )
        autogen_axis(); // when you dont have one and you need one... 5-25-95 VG
    current_obj = (EVO_Axis*) axis_holder->get_object();
    TR_DEBUG3 ( AXIS_TOOL, BIT_8, 0, "label_callback ( widget = 0x%X (%s) ) = %s",
                widget, XtName (widget), text );
    if ( current_obj ) current_obj->SetTitle ( text ); // attempt object rename
    if ( text ) XtFree(text);
}

void steps_callback(Widget widget, XtPointer, XtPointer  )
{
    char *text = XmTextGetString(widget);
    SharedMemory::lock shmLock;
    EVO_Axis *current_obj = (EVO_Axis*) axis_holder->get_object();
    if ( current_obj == NULL )
        autogen_axis(); // when you dont have one and you need one... 5-25-95 VG
    current_obj = (EVO_Axis*) axis_holder->get_object();
    TR_DEBUG3 ( AXIS_TOOL, BIT_8, 0, "steps_callback ( widget = 0x%X (%s) ) = %s",
                widget, XtName (widget), text );
    if ( current_obj )
    {
       if ( current_obj->ChangeNumberOfSteps ( text ) ) // attempt object rename
       {  
           set_motif_text( stepsValueText, current_obj->GetNumberOfSteps(ev_ShowValue) );

           // re-read the stepsText in case we created an object... that wipes out the data.           
           set_motif_text( stepsText,current_obj->GetNumberOfSteps(ev_ShowExpr));// 107533 2006-04-12 MEM
       }
    }
    if ( text )  XtFree(text);
}

void object_rename_callback(Widget widget , XtPointer , XtPointer )
{
    char *text = NULL;
    if (text = XmTextGetString(widget))
    {
        BaseSymbol *current_obj = NULL;
        {
            SharedMemory::lock shmLock;
            current_obj = axis_holder->get_object();
            TR_DEBUG3 ( AXIS_TOOL, BIT_8, 0, "axis_rename_action ( widget = 0x%X (%s) ) = %s",
                   widget, XtName (widget), text );
            if ( current_obj )
                current_obj->Rename ( text ); // attempt object rename
            else
                establish_axis_context ( text );
        }
        XtFree(text);
    }
}


//LTXun20396 Axis Post Process Expression 3-15-02 VG
//void change_post_process_expr( Widget widget, XtPointer, XtPointer )
//{
//  char *text = NULL;
//  if (text = XmTextGetString(widget))
//    {
//      {
//	SharedMemory::lock shmLock;
//	EVO_Axis *current_obj = (EVO_Axis*) axis_holder->get_object();
//	if ( current_obj )
//	  {
//	    current_obj->SetPostProcessExpr (text ); // change post processing expression
//	    set_motif_text ( postValueText,current_obj->GetPostProcessExpr(ev_ShowValue) );
//	  }
//      }
//      XtFree(text);
//    }
//}

