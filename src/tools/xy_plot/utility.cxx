////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 1995 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
#include <stdio.h>
#include <stdlib.h>
#include <Xm/Xm.h>
#include <globalWid.hxx>
#include <X11/Intrinsic.h>
#include <Xm/Form.h>
#include <Xm/Text.h>
#include <Xm/List.h>
#include <Xm/MessageB.h>
#include <Xm/RowColumn.h>
#include <Xm/SelectioB.h>
#include <Xm/ToggleB.h>
#include <Xm/PushB.h>
#include <Xm/MainW.h>
#include <time.h>

void dump_selection_box_items (  Widget selection_box, // selection dialog to process
  unsigned char item1,  // parts of the selection derived dialog box
  unsigned char item2,  // to unmanage, like XmDIALOG_HELP_BUTTON
  unsigned char item3,  // see page 744 in the blue book ( X, volume 6 )
  unsigned char item4 ) // 7-30-93 VG, for use with builderXcessory.
{
   if ( item1 != 0 ) XtUnmanageChild ( XmSelectionBoxGetChild ( selection_box, item1 ));
   if ( item2 != 0 ) XtUnmanageChild ( XmSelectionBoxGetChild ( selection_box, item2 ));
   if ( item3 != 0 ) XtUnmanageChild ( XmSelectionBoxGetChild ( selection_box, item3 ));
   if ( item4 != 0 ) XtUnmanageChild ( XmSelectionBoxGetChild ( selection_box, item4 ));
}

void dump_message_box_items (  Widget message_box, // message dialog to process
  unsigned char item1,  // parts of the message derived dialog box
  unsigned char item2,  // to unmanage, like XmDIALOG_HELP_BUTTON
  unsigned char item3,  // see page 740 in the blue book ( X, volume 6 )
  unsigned char item4 ) // 8-4-93 VG, for use with builderXcessory.
{
   if ( item1 != 0 ) XtUnmanageChild ( XmMessageBoxGetChild ( message_box, item1 ));
   if ( item2 != 0 ) XtUnmanageChild ( XmMessageBoxGetChild ( message_box, item2 ));
   if ( item3 != 0 ) XtUnmanageChild ( XmMessageBoxGetChild ( message_box, item3 ));
   if ( item4 != 0 ) XtUnmanageChild ( XmMessageBoxGetChild ( message_box, item4 ));
}

void set_radio ( Widget radiobox, int selected_child )
{
  if ( radiobox )
  { 
     Widget *buttons = NULL;   // setup option menu button to correct state
     Widget menu = NULL;
     int nchildren = 0;
     XtVaGetValues ( radiobox, XmNchildren, &buttons, XmNnumChildren, &nchildren, NULL ); 
     for ( int i=0; i <nchildren; i++ )
     {
      if ( i == selected_child ) XmToggleButtonSetState ( buttons[i], True, False);
         else XmToggleButtonSetState ( buttons[i], False, False);
     }
  }
}

int get_radio ( Widget radiobox )
{
  if ( radiobox )
  { 
     Widget *buttons = NULL;   // setup option menu button to correct state
     Widget menu = NULL;
     int nchildren = 0;
     XtVaGetValues ( radiobox, XmNchildren, &buttons, XmNnumChildren, &nchildren, NULL ); 
     for ( int i=0; i <nchildren; i++ )
     {
        if ( XmToggleButtonGetState ( buttons[i] ) )
           return ( i );
     }
  }
  return ( -1 );
}

