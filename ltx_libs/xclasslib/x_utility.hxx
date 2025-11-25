//
// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED
//
// Author: Val Greene
// Module: x_tility.hxx
// Created: Nov 22, 1995
// Description:
//

#ifndef X_UTILITY_HXX
#define X_UTILITY_HXX

#define CHAR_BUFF             1024
#define MAX_CLICK_TIME        1000
#define MIN_CLICK_TIME        100
#define DEFAULT_CLICK_TIME    200
#define MAX_QUEUE_EVENT       100
#define MAX_CQUEUE_EVENT      100
#define MAX_STACK_EVENT       100

#include <stdio.h>
#include <ctype.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <limits.h>
#include <assert.h>

//ifndef C_VARIETIES_H
//include <c_varieties.h>
//endif

#ifndef __math_h
#include  <math.h>
#endif

#include <X11/Intrinsic.h>
#include <Xm/Xm.h>

#ifndef _XLIB_H_
#include  <X11/Xlib.h>
#endif

#ifndef _XUTIL_H_
#include  <X11/Xutil.h>
#endif

#include  <X11/cursorfont.h>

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
#ifndef _XmList_h
#include <Xm/List.h>
#endif
#ifndef _XmFSelect_h
#include <Xm/FileSB.h>
#endif

#include <Xm/ScrollBar.h>

#ifndef GCM_HXX
#include <xclasslib/gcm.hxx>
#include <string.h>
#include  <malloc.h>
#endif

#define FIX_UI_DELAY 3000

void xpose_update_delay ( Widget ww, XmTraversalDirection ); // 132821 support



//
//
// Directions for Cohen-Sutherland clipping algorithm 
//  ***** DO NOT EDIT WITHOUT REVIEW FROM enVision UI DEPT. ******
// static char *cosu_hxx_SCCS = "%Z% %G% %I% %M% LTX";

#define NoDir       0
#define North       1  
#define NorthEast   9   
#define NorthWest   5   
#define South       2
#define SouthEast   10   
#define SouthWest   6   
#define East        8
#define West        4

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
//  put into common code tree for use in all programs 11/10/89 VG
//  file of function prototypes
//  7/8/91  VG    gcm enhancement project 
//  ***** DO NOT EDIT WITHOUT REVIEW FROM enVision UI DEPT. ******
// static char *common_code_SCCS = "@(#) 11/14/94 8.3 common_code.hxx";

int imin ( int a, int b ); // integer min function 
int imax (int a, int b ); // integer max function 
float scale_factor (int extent, int min, int max );
extern "C"{
int  non_fatal_X11_errors (Display *dP, XErrorEvent *x_error );
int fatal_X11_errors ( Display *dP );
}//end extern "C"
void ev_setup_X11_error_handlers();    
void ev_reset_X11_error_handlers(); 

// This file is for motif utility functions that DONT include
// any enVision product files.
// started 12-14-92 VG
// static char *motif_common_SCCS = "@(#) 10/24/94 8.3 motif_common.hxx LTX"; 
// This function is used to create an Xdefault Dialog instance. It will return a valid 
// widget if the call is successful. It creates the default xdef_list, where the resources
// are held, and then it goes to the gcm and extracts all valid colors and fonts and puts
// them in the list. This means that this call should be made after the gcm had been
// created.
Widget evm_create_xdefault_dialog ( Widget parent, Gcm *local_gcm_pointer,
     char* local_program_name, XtCallbackProc update_callback );

// this function is used to add application specific resource objects, such as
// int_resource, double_resource, and string_resource. These can be found in 
// $ms/include/ProgRes.hxx. This should be done before initializing the xdefault list. 
void evm_add_xdefault_resource ( base_program_resource_object *app_resource );

// This function will initialize the list of resources in the xdefaults dialog. It goes
// out and finds and collects xdefaults for gcm colors and fonts, and it also will 
// generically initialize and onther resource objects that have been placed in the 
// xdefaults list.  This step needs to be done before any resource value is queried.
// If it has not been done before the xdefault dialog is mapped for the first time, it
// will be done at this time.
void evm_initialize_xdefault_list ();

// This function is used to show Xdefault Dialog, if you're too lazy to do your own
// XtManageChild.
void evm_show_xdefault_dialog ();

// This function is used to destroy an Xdefault Dialog. It will dump the widget tree
// and other allocated objects used in the dialog.
void evm_destroy_xdefault_dialog ();

char *x_find_file(const char *path, const char *filename ); // simulated tr_find_file

void x_ErrorLog ( char * , char * ); // need to write this one...

// This function configures a motif scrollbar. It is to be used
// when the max value changes and everything else needs to get
// adjusted accordingly. There is a motif convience function that
// closely resembles this, but lacks the max size but programs the
// position( value). It is called 
// XmScrollBarSetValues ( Widget, value, slider, inc, page_inc )
// 12-14-92 VG
void x_configure_scrollbar ( Widget scrollbar, int maximum, int slider_size, int step_size, int page_size );

// This function sets the position of amotif scrollbar. It can 
// also be programmed to "fire" the value_changed callback.
// 12-14-92 VG
void x_position_scrollbar ( Widget scrollbar, int position, int fire_callback );


// selection dialog to process parts of the selection derived dialog box
// to unmanage, like XmDIALOG_HELP_BUTTON see page 744 in the blue book
// ( X, volume 6 ) 7-30-93 VG, for use with builderXcessory.
void x_dump_selection_box_items ( Widget selection_box,  unsigned char item1,
                                      unsigned char item2, unsigned char item3, unsigned char item4 );

// message dialog to process parts of the message derived dialog box
// to unmanage, like XmDIALOG_HELP_BUTTON see page 740 in the blue book
// ( X, volume 6 ) 8-4-93 VG, for use with builderXcessory.
void x_dump_message_box_items ( Widget message_box, unsigned char item1,
                                    unsigned char item2,  unsigned char item3, unsigned char item4 );
// This convience function is used to set a toggle in a motif radio box.
// It walks the entire radio box and sets each toggles state, and if you
// want nothing selected, give it a value that will not match a buttons
// index. 
void x_set_radio ( Widget radiobox, int selected_child );

// This convience function is used to get the index of the toggle button 
// selected in a motif radio box. -1 is returned when nothing is selected.
int x_get_radio ( Widget radiobox );


// queue header file
// 3/20/90 VG
// static char *queue_hxx_SCCS ="%Z% %G% %I% %M% LTX";
class generic_queue
{
    private :
      void *data_queue[MAX_QUEUE_EVENT];
      int spos;
      int rpos;

    public :
      generic_queue ()  // constructor
      {
         spos = 0;
         rpos = 0;  // queue is empty
      }

      ~generic_queue()  // decoonstructor
      {

      }


};

// queue header file
// 3/20/90 VG
// static char *cqueue_hxx_SCCS ="%Z% %G% %I% %M%";
class circular_queue
{
    private :
      void *data_queue[MAX_CQUEUE_EVENT];
      int spos;
      int rpos;

    public :
      circular_queue ()  // constructor
      {
         spos = 0;
         rpos = 0;
      }

      ~circular_queue()  // decoonstructor
      {

      }


};

// generic stack object
// 3/20/90 VG
// static char *stack_hxx_SCCS ="%Z% %G% %I% %M% LTX";
class generic_stack
{
    private :
      void *data_stack[MAX_STACK_EVENT];
      int tos;

    public :
      generic_stack ()  // constructor
      {
         tos = 0;
      }

      ~generic_stack()  // decoonstructor
      {

      }

};
 

#endif
