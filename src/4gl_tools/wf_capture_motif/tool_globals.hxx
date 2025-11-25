////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 1994 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
// include file for captureTool 2-28-94 VG
// 2-3-2000 EH adds scopeFrame

#ifndef TOOL_GLOBALS_HXX
#define TOOL_GLOBALS_HXX


#define GCM_COLOR_0 2
#define GCM_COLOR_1 3
#define GCM_COLOR_2 4
#define GCM_COLOR_3 5
#define GCM_COLOR_4 6
#define DRIVE_COLOR 7  // drive color
#define COMPARE_COLOR 8  // compare color
#define EXPECT_COLOR 9  // expect color
#define RESPONSE_COLOR 10
#define GCM_COLOR_9 11
#define GCM_COLOR_10 12
#define GCM_COLOR_11 13
#define GCM_COLOR_12 14
#define HEADER_TEXT 15 
#define WAVEBG 16
#define WSEG_0 17
#define WSEG_1 18
#define WSEG_2 19
#define WSEG_3 20
#define WSEG_4 21
#define WSEG_5 22
#define FRAMELN 23


#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifndef __signal_h
#include  <signal.h>
#endif

#ifndef _XtIntrinsic_h
#include <X11/Intrinsic.h>
#endif

#ifndef _XtAtom_h_
#include <X11/StringDefs.h>
#endif

#ifndef _XmProtocols_h
#include <Xm/Protocols.h>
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

#ifndef _XmBulletinBoard_h
#include <Xm/BulletinB.h>
#endif

#ifndef _XmPButton_h
#include <Xm/PushB.h>
#endif

#ifndef _XmList_h
#include <Xm/List.h>
#endif

#ifndef _XmMessage_h
#include <Xm/MessageB.h>
#endif

#ifndef _XmRowColumn_h
#include <Xm/RowColumn.h>
#endif

#ifndef _XmMainWindow_h
#include <Xm/MainW.h>
#endif

#ifndef _XmCascadeB_h
#include <Xm/CascadeB.h>
#endif

#ifndef _XmSelectionBox_h
#include <Xm/SelectioB.h>
#endif

#ifndef _XmScrolledWindow_h
#include <Xm/ScrolledW.h>
#endif

#ifndef _XmPButtonG_h
#include <Xm/PushBG.h>
#endif

#ifndef _XmLabel_h
#include <Xm/Label.h>
#endif

#ifndef _XmToggle_h
#include <Xm/ToggleB.h>
#endif

#ifndef _XmToggleG_h
#include <Xm/ToggleBG.h>
#endif

#include <Xm/Scale.h>

#ifndef TR_TYPEDEFS
#endif

#ifndef PRIMITIVES_H
#endif

#ifndef SYMTAB_HXX
#endif

#ifndef _coord_hxx_
#endif

#ifndef _gcm_enh_hxx_
#endif

#ifndef _cosu_hxx_
#endif

#ifndef _common_code_hxx_
#endif

#ifndef FM_TOOL_HELP_H
#endif

#include <Xm/ScrollBar.h>
#include <Xm/AtomMgr.h>
#include <X11/Xlib.h>
#include <Xm/CascadeBG.h>
#include <Xm/Separator.h>

#include <Xm/PanedW.h>

#ifndef _XmDrawingArea_h
#include <Xm/DrawingA.h>
#endif

#ifndef _wfcap_matrix_hxx_
#include  <wfcap_matrix.hxx>
#endif

#ifndef EV_COMM_HXX
#endif

#ifndef _evm_noname_hxx_
#include  <evm_noname.hxx>  // added 8-6-93 VG
#endif

#ifndef EV_REGEXPR_HXX
#endif

#ifndef WFCAPTURE_HXX
#endif

#ifndef WFDATA_LOG_HXX
#endif

#ifndef _wfdlog_matrix_hxx_
#endif


#include <globalWid.hxx>
#include <tool_swto.hxx>

extern SwCaptureObject *swtest;
extern Pixmap icon_map;
extern Pixmap ltx_map;
extern char *program_name;
extern EV_Comm *parent_comm; 
extern EV_Comm *wft_comm; 
extern EV_Comm *wfc_comm; 
extern Display* DisplayP;
extern Window WindowID;
extern evm_noname *capture_holder;
extern evm_noname *datalog_holder;
extern evm_noname *current_holder;
extern Widget Shell000;
extern Widget Main_window;
extern Gcm *gcm;
extern Window WindowID;
extern Display* DisplayP;
extern SetupLocalPage *capLocalEditor;
extern SetupGlobalPage *capGlobalEditor;
extern UndoList SharedUndoList;
extern evm_toolbar *Toolbarx; // digital tool's toolbar
extern pm_cache *Tb_icons; // tool bar icons...
extern Widget BackButton;
extern Widget ForwardButton;
extern Widget ActiveObject;
extern Widget ValueMenu;
extern Widget UndoButton;
extern Widget RedoButton;

#endif
