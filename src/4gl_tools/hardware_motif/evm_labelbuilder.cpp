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
//  started 4-8-93 VG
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
#ifndef _XmForm_h
#include <Xm/Form.h>
#endif
#ifndef _XmPButton_h
#include <Xm/PushB.h>
#endif
#ifndef _XmRowColumn_h
#include <Xm/RowColumn.h>
#endif
#ifndef _XmSelectionBox_h
#include <Xm/SelectioB.h>
#endif
#ifndef _XmLabel_h
#include <Xm/Label.h>
#endif
#ifndef _XmToggle_h
#include <Xm/ToggleB.h>
#endif
#ifndef _XmSeparator_h
#include <Xm/Separator.h>
#endif
#ifndef _XmFSelect_h
#include <Xm/FileSB.h>
#endif
#ifndef _XmList_h
#include <Xm/List.h>
#endif
#ifndef _XmScrolledWindow_h
#include <Xm/ScrolledW.h>
#endif
#ifndef TR_TYPEDEFS
#endif
#ifndef PRIMITIVES_H
#endif
#ifndef PATNAMES_HXX
#endif
#ifndef EV_REGEXPR_HXX
#endif
#ifndef _ev_motif_common_hxx_
#include <ev_motif_common.hxx>
#endif
#ifndef PATTERN_LABELS_HXX
#endif
#ifndef TIPATTERN_HXX
#include <TIPattern.hxx>
#endif

/****************

BELOW IS A SAMPLE OF THE USAGE OF THIS FUNCTION.......
   You will need:
      Your own Widget for the labelbuilder text string that\'s built
	  Your own XtCallbackProc for the OK button.
	  Four function declarations.


Widget labelbuilder_text = NULL;  // the main widget for the labelbuilder

// This function builds labelbuilder dialog
Widget *evm_labelbuilder(  Widget ,        // the parent, usually tool_shell
                           XtCallbackProc, // the procedure to call on OK
                           char *);         // seed string from the Bgo

void evm_set_labelbuilder_mode ( int mode ); // one of EV_SELECT_SUPER,EV_SELECT_SUPER_SUB,EV_SELECT_SUPER_SUB_LABEL
int  evm_get_labelbuilder_mode () ;  // returns the current mode
void evm_dump_labelbuilder();        // this takes down the labelbuilder gracefully.


 // in your code, do this to bring up the labelbuilder.
   .
   .
   .
   labelbuilder_text = evm_labelbuilder( parentWidget, labelbuildOK_cb, seedString);
   .
   .
   .

   // sample callback:
 void labelbuildOK_cb( Widget widget, XtPointer client_data, XmAnyCallbackStruct * callback_data)
 {
   char *string = XmTextGetString (labelbuilder_text); // the resulting string.
   .
   .
   dosomethingwith(string);
   .
   .
   if ( callback_data )
     if ( callback_data->reason == XmCR_OK )
       evm_dump_labelbuilder();
	   }
*********/


#ifndef TESTPROG_TRIL_HXX
#endif


static int label_builder_mode = EV_SELECT_SUPER_SUB_LABEL;
static int label_builder_context = EV_START_OR_STOP_LABEL;
static char local_super_name[80];
static char local_sub_name[80];
static char local_label_name[80];  // 4-14-93 VG
static char pat_label_cache[40];    // 6-5-94 VG

static Widget label_builder_dialog = NULL;  // labelBuilderDialog
static Widget main_form = NULL;             // mainLabelForm
static Widget selector_form = NULL;         // selectorForm
static Widget super_form = NULL;            // superForm
static Widget super_title = NULL;           // superTitleLabel
static Widget super_filter = NULL;          // filterLabel
static Widget super_text = NULL;            // superFilterText
static Widget super_apply = NULL;           // applyButton
static Widget super_list = NULL;            // superList
static Widget sub_form = NULL;              // subForm
static Widget sub_title = NULL;             // subTitleLabel
static Widget sub_filter = NULL;            // filterLabel
static Widget sub_text = NULL;              // subFilterText
static Widget sub_apply = NULL;             // applyButton
static Widget sub_list = NULL;              // subList
static Widget label_form = NULL;            // labelForm
static Widget label_title = NULL;           // labelTitleLabel
static Widget label_filter = NULL;          // filterLabel
static Widget label_text = NULL;            // labelFilterText
static Widget label_apply = NULL;           // applyButton
static Widget label_list = NULL;            // labelList
static Widget pat_expr_label = NULL;        // patternExprLabel
static Widget pat_expr_text = NULL;         // patternExprText
static Widget pat_type_text = NULL; // 6-9-93

