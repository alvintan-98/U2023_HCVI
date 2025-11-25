////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 1989 by Trillium,            //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. // 
//                         All Rights Reserved.                                   //
//                                                                                // 
//    Trillium reserves all rights, title and interest with respect to copying,   //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                // 
////////////////////////////////////////////////////////////////////////////////////
//
//  Most of these functions are/were used to build flowTools
//  utility functions  10/24/89
//  put into common code tree for use in all programs 11/10/89 VG
//  added slope  2/7/90 VG
//  added quadrant 2/21/90 VG
//  fixed line slope function added cosu_to_string and subline functions 7/2/90 VG
//  Gcm enhancement project 7/8/91 VG
//  ***** DO NOT EDIT WITHOUT REVIEW FROM enVision UI DEPT. ******
//                   
// static char *SCCS = "@(#) 8.9 11/14/94 utility.cxx LTX";

#ifndef X_UTILITY_HXX
#include <x_utility.hxx>
#endif
#include <cstdint>

/////////////////////////////////////////////////////////////////////
//
//   integer min and max functions 
//
//   Inputs
//     - 2 integers
//
//   Outputs
//     - return min, max integer values
//
/////////////////////////////////////////////////////////////////////
int imin ( int a, int b ) // integer min function 
{
  if (a < b) return (a);  else return (b);
}

int imax (int a, int b ) // integer max function 
{
  if (a > b) return (a); else return (b);
}

/////////////////////////////////////////////////////////////////////
//
//   Determines scaling factor
//    - avoids div by zero errors
//
//   Inputs
//     - integer extent 
//     - integer min and max values. 
//
//   Outputs
//     - float scale factor 
//
/////////////////////////////////////////////////////////////////////
float scale_factor (int extent, int min, int max )
{                     
  if ( max-min == 0 ) return ( 0.0 );  // avoid trap div by zero errors
  if ( extent == 0 ) return ( 0.0 );
  return ( (float)extent /(float) (max - min) );
}


////// motif code fragments to emulate enVision like services

#ifndef _XmText_h
#include <Xm/Text.h>
#endif
#ifndef _XmSelectionBox_h
#include <Xm/SelectioB.h>
#endif
#ifndef _XmLabel_h
#include <Xm/Label.h>
#endif
#ifndef _XmMessage_h
#include <Xm/MessageB.h>
#endif
#ifndef _XmToggle_h
#include <Xm/ToggleB.h>
#endif
#ifndef _XmRowColumn_h
#include <Xm/RowColumn.h>
#endif

static char path_buf [CHAR_BUFF];

char *x_find_file(const char *path, const char *filename ) // simulated tr_find_file
{
   char *buf_ptr, *return_ptr;

   if ((path == NULL) || (filename == NULL)) return NULL;
   if (strlen (path) > sizeof (path_buf))
   {
      fprintf (stderr, "ERROR: %s %d: 1st parameter string is too long in my_find_file(%s,%s)\n",
            __FILE__, __LINE__, path, filename);
      return NULL;
   }
   strcpy (path_buf, path);
   buf_ptr = path_buf;
   char* l;
   while ((return_ptr = strtok_r (buf_ptr, ":", &l)) != NULL)
   {
      static char path_buf1[CHAR_BUFF];
      int stat_result;
      struct stat stat_buf;
      buf_ptr = NULL;
      sprintf (path_buf1, "%s/%s", return_ptr, filename);
      stat_result = stat (path_buf1, &stat_buf);
      if (stat_result == 0)
         return path_buf1;
   }
    return NULL;
}

static void (*search_proc)( Widget fs,
	    XmFileSelectionBoxCallbackStruct *cbs,
	    XmFileSelectionBoxCallbackStruct *cbs1 );


void x_configure_scrollbar ( Widget scrollbar, int maximum, int slider_size, int step_size, int page_size  )
{
    Arg args[5];
    if ( slider_size < 1 ) slider_size = 1;
    if ( maximum < 1 ) maximum = 1;
    if ( step_size < 1 ) step_size = 1;
    if ( page_size < 1 ) page_size = 1;  // plug stupid Xt scroll bar warnings, 8-19-94 VG
    if ( slider_size > maximum ) slider_size = maximum;  // added 1-6-92 VG to stop warning message
    XtSetArg ( args[0], XmNmaximum, maximum );
    XtSetArg ( args[1], XmNsliderSize, slider_size );
    XtSetArg ( args[2], XmNincrement,  step_size);
    XtSetArg ( args[3], XmNpageIncrement, page_size );
    assert (scrollbar );
    int value, adjusted;
    XtVaGetValues(scrollbar, XmNvalue, &value, NULL);
    if (value > (maximum - slider_size))
        {
        value = maximum - slider_size;
        XtSetArg(args[4], XmNvalue, value);
        adjusted = 1;
        }
    else
        adjusted = 0;

    XtSetValues(scrollbar, args, 4+adjusted);
}

void x_position_scrollbar ( Widget scrollbar, int position, int fire_callback )
{
    Arg args[1];
    XtSetArg ( args[0], XmNvalue, position );
    assert (scrollbar );
    XtSetValues ( scrollbar, args, 1 );
    if ( fire_callback == True  )
        XtCallCallbacks ( scrollbar, XmNvalueChangedCallback, NULL );
}


void x_dump_selection_box_items (  Widget selection_box, // selection dialog to process
  unsigned char item1,  // parts of the selection derived dialog box
  unsigned char item2,  // to unmanage, like XmDIALOG_HELP_BUTTON
  unsigned char item3,  // see page 744 in the blue book ( X, volume 6 )
  unsigned char item4 ) // 7-30-93 VG, for use with builderXcessory.
{
    assert ( selection_box );
    if ( item1 != 0 ) XtUnmanageChild ( XmSelectionBoxGetChild ( selection_box, item1 ));
    if ( item2 != 0 ) XtUnmanageChild ( XmSelectionBoxGetChild ( selection_box, item2 ));
    if ( item3 != 0 ) XtUnmanageChild ( XmSelectionBoxGetChild ( selection_box, item3 ));
    if ( item4 != 0 ) XtUnmanageChild ( XmSelectionBoxGetChild ( selection_box, item4 ));
}

void x_dump_message_box_items (  Widget message_box, // message dialog to process
  unsigned char item1,  // parts of the message derived dialog box
  unsigned char item2,  // to unmanage, like XmDIALOG_HELP_BUTTON
  unsigned char item3,  // see page 740 in the blue book ( X, volume 6 )
  unsigned char item4 ) // 8-4-93 VG, for use with builderXcessory.
{
    assert (message_box);
    if ( item1 != 0 ) XtUnmanageChild ( XmMessageBoxGetChild ( message_box, item1 ));
    if ( item2 != 0 ) XtUnmanageChild ( XmMessageBoxGetChild ( message_box, item2 ));
    if ( item3 != 0 ) XtUnmanageChild ( XmMessageBoxGetChild ( message_box, item3 ));
    if ( item4 != 0 ) XtUnmanageChild ( XmMessageBoxGetChild ( message_box, item4 ));
}

// This convience function is used to set a toggle in a motif radio box.
// It walks the entire radio box and sets each toggles state, and if you
// want nothing selected, give it a value that will not match a buttons
// index. 
void x_set_radio ( Widget radiobox, int selected_child )
{
    assert ( radiobox );
    Widget *buttons = NULL;   // setup option menu button to correct state
    //    Widget menu = NULL;
    int nchildren = 0;
    XtVaGetValues ( radiobox, XmNchildren, &buttons, XmNnumChildren, &nchildren, NULL ); 
    for ( int i=0; i<nchildren; i++ )
    {
        if ( i == selected_child ) XmToggleButtonSetState ( buttons[i], True, False);
        else XmToggleButtonSetState ( buttons[i], False, False);
    }
}

// This convience function is used to get the index of the toggle button 
// selected in a motif radio box. -1 is returned when nothing is selected.
int x_get_radio ( Widget radiobox )
{
    assert ( radiobox );
    Widget *buttons = NULL;   // setup option menu button to correct state
    //    Widget menu = NULL;
    int nchildren = 0;
    XtVaGetValues ( radiobox, XmNchildren, &buttons, XmNnumChildren, &nchildren, NULL ); 
    for ( int i=0; i <nchildren; i++ )
    {
        if ( XmToggleButtonGetState ( buttons[i] ) )
            return ( i );
    }
    return ( -1 );
}




//
// Copyright (C) LTX 1998
//               ALL RIGHTS RESERVED
//// Description: simple, small, sometimes useful objects
//




//  handle X non-fatal errors
//  handle X fatal errors 
//  11/7/90 VG                     
//
// static char *SCCS = "@(#) 6/30/94 8.5 ev_x_error.cxx LTX";

#include <stdio.h>
#include <X11/Xlib.h>  
     
int  non_fatal_X11_errors (Display *dP, XErrorEvent *x_error )
{ 
    char msg[132];
    XGetErrorText ( dP, x_error->error_code, msg, 132 );
    // 32_to_64_porting
    fprintf( stderr, "Warning - X11 error on display %tX, %s, error code %d",
       (uintptr_t)dP, msg, x_error->error_code );
    return 0;
}

int fatal_X11_errors ( Display *dP )
{
   // 32_to_64_porting
   fprintf( stderr, "Fatal X11 error on display %tX", (uintptr_t)dP );
   return 0;
}

void ev_setup_X11_error_handlers()       
{
   XSetErrorHandler ( non_fatal_X11_errors );
   XSetIOErrorHandler ( fatal_X11_errors );
}

void ev_reset_X11_error_handlers()       
{
   XSetErrorHandler ( NULL );
   XSetIOErrorHandler ( NULL );
}





// function to do the actual damage repair caused by the
// local event loop taking the tools expose event and
// not proccessing them :( 12-14-10
static void xpose_update_tool(void *data, XtIntervalId *) 
{
  if (data)
    { 
      XtUnmanageChild ( (Widget) data );
      XtManageChild ( (Widget) data );
      XmUpdateDisplay( (Widget) data );
#ifdef DEBUG_PROPS
      fprintf ( stderr, "xpose_update_tool (%X)\n", data );
#endif
    }
}

// use a timer to clean up the moz menu display mess
void xpose_update_delay ( Widget ww, XmTraversalDirection )
{
  XtAppAddTimeOut(XtWidgetToApplicationContext(ww), FIX_UI_DELAY, xpose_update_tool, ww);
}

