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
// comment
// another comment


#include <tool_globals.hxx>

extern Gcm *gcm;
spec_frame *spec_obj = NULL;

void pre_init() // to install new translations on widgets
{    // MUST be done before they are managed.
  
  matrix_install_translations ( commandText );  // add traverse translations
  
  XtVaSetValues ( commandText,  // do multiline pop-out
                  XmNnavigationType,XmEXCLUSIVE_TAB_GROUP,
                  XmNbottomAttachment,XmATTACH_NONE,
                  XmNeditMode, XmMULTI_LINE_EDIT,  
                  XmNresizeHeight, True, NULL );
  
  XtVaSetValues ( drawingArea, XmNnavigationType,XmEXCLUSIVE_TAB_GROUP, NULL ); 
}

void initialize_spec()
{
   TR_DEBUG1( SPEC_TOOL,BIT_2,0,"initialize_spec()  enter --> window id = 0x%X", XtWindow(drawingArea) );

   spec_obj = new spec_frame( gcm, drawingArea, verticalScrollBar, horizontalScrollBar, commandText);

   spec_obj->show_column ( TOOL_COMMENT_COL, XmToggleButtonGetState (showCommentsButton) );
   spec_obj->show_column ( TOOL_SELECT_COL, XmToggleButtonGetState (showSelectedButton) );
   spec_obj->show_column ( TOOL_MEASURED_COL, XmToggleButtonGetState (showMeasuredButton) );
   spec_obj->show_column ( TOOL_MINC_COL, XmToggleButtonGetState (showMinimumButton) );
   spec_obj->show_column ( TOOL_MAXC_COL, XmToggleButtonGetState (showMaximumButton) );
   spec_obj->update();
   spec_obj->configure_object_matrix ();
   TR_DEBUG0( SPEC_TOOL,BIT_2,0,"initialize_spec() exit" );
}
