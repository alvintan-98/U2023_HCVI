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
//
// REVISION HISTORY
//
// YY-MM-DD  NAME      DESCRIPTION
// --------  --------  -----------
// 99-08-06  JHJ       LTXun04604: Changed to use an XmMessageBox.  It resizes
//                       the scrolled text in a more desirable way when the
//                       window is resized.
//

#include <stdio.h>
#ifndef __stdlib_h
#include <stdlib.h>
#endif
#ifndef __string_h
#include <string.h>
#endif
#ifndef __signal_h
#include  <signal.h>
#endif
#ifndef _XtIntrinsic_h
#include <X11/Intrinsic.h>
#endif
#ifndef _Xm_h
#include <Xm/Xm.h>
#endif
#ifndef _XmText_h
#include <Xm/Text.h>
#endif
#ifndef _XmMessageBox_h
#include <Xm/MessageB.h>
#endif
#ifndef TR_TYPEDEFS
#endif
#ifndef PRIMITIVES_H
#endif
#ifndef SYMTAB_HXX
#endif
#ifndef TIPATTERN_HXX
#include <TIPattern.hxx>
#endif
#ifndef PATTERNLV_HXX
#endif

// To make the user interface happen, cat $ms/4gl_tools/app-defaults/CommentDialog.ad
// on to the end of your current tool's app-defaults file.

                                 // returns the created comment dialog box widget id
Widget enVision_comment_dialog ( // function to create and use a common comment dialog box
   Widget parent,                // parent widget, from which the comment dialog is created
   Widget comment_dialog,        // widget id of the comment dialog
   BaseSymbol *object_4gl );     // pointer to the 4gl object


// This callback is called when the comment dialog box goes from a unmapped to
// mapped state. It gets the multiline text widgets id thru the client data field
// of the callback. It also get the BaseSymbol pointer from the userData in the
// comment dialog box widget. This is done so the 4gl object pointer is always
// current.
static void comment_map ( Widget comment_dialog, XtPointer client_data, XmAnyCallbackStruct *  /*  call_data   */)
{
  Widget text = (Widget)client_data;   // collect text widget id
  BaseSymbol *object_4gl = NULL;
  XtVaGetValues ( comment_dialog, XmNuserData, &object_4gl, NULL );  // retrive 4gl object pointer
  TR_DEBUG3 ( UI_SUPPORT, BIT_3, 0, "comment_map (%s) text = 0x%X, object = 0x%X",
      XtName(comment_dialog), text, object_4gl  );
  SharedMemory::lock shmLock;  // get the semiphore when talking to sm
   if ( object_4gl  ) // fill the text widget, feel the joy.
    XmTextReplace( text, (XmTextPosition)0, XmTextGetLastPosition(text),
             (char*)object_4gl->GetComment() );
   else XmTextReplace( text, (XmTextPosition)0, XmTextGetLastPosition(text), (char *)"" );
}


// This callback is called when the ok button in the comment dialog box is activated.
// It gets the multiline text widgets id thru the client data field of the callback.
// It also get the BaseSymbol pointer from the userData in the comment dialog box widget.
// This is done so the 4gl object pointer is always current.
static void comment_ok ( Widget comment_dialog, XtPointer client_data, XmAnyCallbackStruct *  /*  call_data   */)
{
  Widget text = (Widget)client_data;
  BaseSymbol *object_4gl = NULL;
  XtVaGetValues ( comment_dialog, XmNuserData, &object_4gl, NULL );
  TR_DEBUG3 ( UI_SUPPORT, BIT_3, 0, "comment_ok (%s) text = 0x%X, object = 0x%X",
      XtName(comment_dialog), text, object_4gl  );
  SharedMemory::lock shmLock;  // get the semiphore when talking to sm
   if ( object_4gl )
   {
      char* str = XmTextGetString( text );
      if( str )
      {
         object_4gl->PutComment ( str );
	 if ( object_4gl->GetType () == EV_TI_PATTERN)
	 {
	     // Mark the comment flag dirty in PatternLV, so it get's saved to FLEX file
	     EVO_TIPattern *tipat = (EVO_TIPattern *) object_4gl;
	     PatternLV *patlv = tipat->GetLoadVariation ();
	     if (patlv != NULL) {
		 patlv->SetFileDirtyBits (LV_PatternCommentDirty);
	     }
	 }
         XtFree( str );
      }
   }
}


Widget enVision_comment_dialog ( Widget parent, Widget comment_dialog, BaseSymbol *object_4gl )
{
  TR_DEBUG3 ( UI_SUPPORT, BIT_3, 0, "invoke_comment_dialog( from %s ) comment_dialog = 0x%X, obj = 0x%X",
           XtName( parent ), comment_dialog, object_4gl );
  if ( comment_dialog == NULL ) // create message box if not initialized, otherwise just show it.
  {
     comment_dialog = XmCreateMessageDialog( parent, (String)"commentDialog", NULL, 0 );  // create dialog
     XtUnmanageChild( XmMessageBoxGetChild( comment_dialog, XmDIALOG_HELP_BUTTON));  // dump the things that are
     XtUnmanageChild( XmMessageBoxGetChild( comment_dialog, XmDIALOG_MESSAGE_LABEL )); // not needed
     XtUnmanageChild( XmMessageBoxGetChild( comment_dialog, XmDIALOG_SYMBOL_LABEL ));     // in the dialog.
     Widget comment_text = XmCreateScrolledText ( comment_dialog, (String)"commentText", NULL, 0 ); // create multiline text
     XtManageChild ( comment_text ); // manage it so  the user can see it...
     XtAddCallback ( comment_dialog, XmNokCallback, (XtCallbackProc)comment_ok, (XtPointer)comment_text );
     XtAddCallback ( comment_dialog, XmNmapCallback, (XtCallbackProc)comment_map, (XtPointer)comment_text );
   }
   XtVaSetValues ( comment_dialog, XmNuserData, (XtPointer)object_4gl, NULL );  // assign pointer every time
   XtManageChild ( comment_dialog );   // make the comment dialog box show up on request
   return (comment_dialog);  // and finally return dialog box widget
}

