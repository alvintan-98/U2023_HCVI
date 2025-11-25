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
// *****************************************************************************
//
//  Module: Menubar.cxx
//
//  Created:
//
//  Purpose:
//
//  History:  Rev   Date     Intls  Comments
//            ---   ------   -----  --------------------------------------------
//            R7.0  03/10/98 RHJ    LTXtr13508:  Add confirmation box at "Paste Col..."
//
// *****************************************************************************
#include "tool_globals.hxx"
#ifndef _XmFSelect_h
#include <Xm/FileSB.h>
#endif
#ifndef __sys_unistd_h
#include <unistd.h>
#endif
#include <limits.h>

void enVision_print_utility ( // function to access the window storage utility
   Widget parent,             // widget that is the dialog's parent, only used for creation of the dialog
   Window window_to_print,    // window Id of the thing you want printed
   char* program );           // name of the program, used to create default file names
void ev_load_file_cb(char *filename);  // scarfed 7-13-93 VG from OT
void find_path (char *, char *);
void load_list();  // 9-2-93 VG in ApplicationArea.cxx
void load_object_mode( char *tp_name );  // 9-2-93 VG, in load_program.cxx
void reset_tool_cursor();
void save_as_object_mode( char *tp_name );  // 9-2-93 VG, in load_program.cxx
void save_as_selected_object_mode( char * );
void save_object_mode();  // 7-13-93 VG
void saveas_selected_objects();
void saveas_selected_objects_cb ( Widget, XtPointer, XmFileSelectionBoxCallbackStruct * );
void set_message_text ( Widget, const char* );
void show_ancestor_list( BaseSymbol *object );

static Widget loadFileSelector = NULL, saveFileSelector = NULL, pathFileSelector = NULL;
static Widget saveasFileSelector = NULL;
Widget evaToggleButton = NULL;
Widget relocateAgentButton = NULL;
Widget selected_objs_relocateAgentButton = NULL;

extern obj_frame *lowerArea;
extern Widget test_path_text;
extern Gcm *gcm;

void cancelcb( Widget widget, XtPointer, XmFileSelectionBoxCallbackStruct * )
{
    XtUnmanageChild ( widget );
}

static void file_select_ok ( Widget widget, XtPointer , XmFileSelectionBoxCallbackStruct *callback )
{
  char *text = NULL;
  char *new_filename = NULL;
  Boolean file_type = FALSE;
  if ( XmStringGetLtoR ( callback->value, XmSTRING_DEFAULT_CHARSET, &text ) )
  {
     if (*text)
     {
        if ( evm_need_to_evaluate(text) )
           new_filename = evm_evaluate(text);
         else
           new_filename = text;
     }
     if ( widget == loadFileSelector )
     {
        XtUnmanageChild ( widget );
        XmUpdateDisplay(main_window);
        load_object_mode( new_filename );  // 9-2-93 VG, in load_program.cxx
     }
     if ( widget == saveFileSelector  )
     {
        XtUnmanageChild ( widget );
        XmUpdateDisplay(main_window);
	file_type = XmToggleButtonGetState( evaToggleButton );
        save_as_object_mode( new_filename );  // 9-2-93 VG, in load_program.cxx
     }
  }
  if ( text ) XtFree ( text );
}

void saveas_selected_objects_cb ( Widget widget, XtPointer client_data, XmFileSelectionBoxCallbackStruct *callback )
{
  char *text = NULL;
  char *new_filename = NULL;
  // 32_to_64_porting
  intptr_t number = reinterpret_cast<intptr_t>(client_data);

  if ( number == 1) {  // Cancel
     XtUnmanageChild ( widget );
     return;
  }

  if ( XmStringGetLtoR ( callback->value, XmSTRING_DEFAULT_CHARSET, &text ) )
  {
     if (*text)
     {
        if ( evm_need_to_evaluate(text) )
           new_filename = evm_evaluate(text);
         else
           new_filename = text;
     }
     XtUnmanageChild ( widget );
     XmUpdateDisplay(main_window);
     save_as_selected_object_mode( new_filename );  // 9-2-93 VG, in load_program.cxx
  }
  if ( text ) XtFree ( text );
}


void save_envision_program()  // 9-2-93 VG
{

   SharedMemory::lock shmLock;

   if ( saveFileSelector == NULL)
   {
      saveFileSelector = enVision_FileSelectionDialog( main_window, "ObjectManagerTool" );
      XtAddCallback( saveFileSelector, XmNokCallback, (XtCallbackProc)file_select_ok, (XtPointer)0 );
      XtAddCallback( saveFileSelector, XmNcancelCallback, (XtCallbackProc)cancelcb, (XtPointer)1 );
      Widget row_col = XmCreateRowColumn ( saveFileSelector, (String)"evxRowColumn", NULL, 0 );
      Widget rad_box = XmCreateRadioBox ( row_col, (String)"evxRadioBox", NULL, 0 );
      evaToggleButton = XtVaCreateManagedWidget( "evaButton", xmToggleButtonWidgetClass, rad_box, XmNset, True, NULL );
      XtManageChild ( rad_box );
      relocateAgentButton = XtVaCreateManagedWidget( "relocateAgentButton", xmToggleButtonWidgetClass, row_col, NULL );
      XtManageChild ( row_col );
   }
   char current_dir[ PATH_MAX ];
   sprintf( current_dir, "%s/*.eva", EV_NS( GetAIODefaultPath() ));
   XmString d = XmStringCreateSimple( current_dir );
   XmFileSelectionDoSearch( saveFileSelector, d );
   XtUnmanageChild( saveFileSelector );
   XtManageChild( saveFileSelector );
}

void saveas_selected_objects()  // 9-2-93 VG
{
   SharedMemory::lock shmLock;
   if ( saveasFileSelector == NULL)
   {
      saveasFileSelector = enVision_FileSelectionDialog( main_window, "ObjectManagerTool" );
      XtAddCallback( saveasFileSelector, XmNokCallback, (XtCallbackProc)saveas_selected_objects_cb, (XtPointer)0 );
      XtAddCallback( saveasFileSelector, XmNcancelCallback, (XtCallbackProc)saveas_selected_objects_cb, (XtPointer)1 );
   }
   char current_dir[ PATH_MAX ];
   sprintf( current_dir, "%s/*.ev[aco]", EV_NS( GetAIODefaultPath() ));
   XmString d = XmStringCreateSimple( current_dir );
   XmFileSelectionDoSearch( saveasFileSelector, d );
   XtUnmanageChild( saveasFileSelector );
   XtManageChild( saveasFileSelector );
}


/* LTXtr13508 */
