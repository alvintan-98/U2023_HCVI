////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2003 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////

#ifndef TOOL_GLOBALS_HXX
#define TOOL_GLOBALS_HXX


#define GCM_COLOR_0 2
#define GCM_COLOR_1 3
#define GCM_COLOR_2 4
#define GCM_COLOR_3 5
#define GCM_COLOR_4 6
#define GCM_COLOR_5 7  // drive color
#define GCM_COLOR_6 8  // compare color
#define GCM_COLOR_7 9  // expect color
#define GCM_COLOR_8 10
#define GCM_COLOR_9 11
#define GCM_COLOR_10 12
#define GCM_COLOR_11 13
#define GCM_COLOR_12 14

// all accessable colors
#define G_TEXT      2
#define G_BORDER    3
#define G_RO        4
#define G_CSELECT   5
#define G_FAIL      6
#define G_DRIVE     7
#define G_COMPARE   8
#define G_SCOPE     9
#define G_RESPONSE  10
#define G_PLINE     11
#define G_PTEXT     12
#define G_PERIOD    13
#define G_TIME      14
#define G_HTEXT     15
#define G_PSEG0     16
#define G_PSEG1     17
#define G_PSEG2     18
#define G_PSEG3     19
#define G_PSEG4     20
#define G_PSEG5     21
#define G_WSEG0     22
#define G_WSEG1     23
#define G_WSEG2     24
#define G_WSEG3     25
#define G_WSEG4     26
#define G_WSEG5     27
#define G_FRAME     28
#define G_COLRO     29
#define G_SELFAIL   30
#define G_SSHEAD    31
#define G_DSPSEND   32
#define G_SELDSP    33
#define G_REGSEND   34
#define G_SELREG    35
#define G_HEADING   36
#define G_RPT       37
#define G_WBG       38
#define G_PBG       39



#define ROW_TEXT_TSCH    0x80  // tester channel ( integer )
#define ROW_TEXT_PGID    0x40  // pgid ( integer )
#define ROW_TEXT_NAME    0x20  // name of pin ( string )
#define ROW_TEXT_MUX     0x10  // M or nothing ( char )
#define ROW_TEXT_MODE    0x08  // ie I,O, or B ( char )
#define ROW_TEXT_PPID    0x04  // ppid ( integer )
#define ROW_TEXT_HEADER  0x02  // tag for header info
#define ROW_TEXT_PROFILE 0x01  // tag for profiler

// moving from an array to a bit field.
#define HDR_BIT_NONE    0x0000  // header bit none
#define HDR_BIT_NAME    0x0001  // header bit Segment name
#define HDR_BIT_CTIME   0x0002  // header bit cummulative time
#define HDR_BIT_CYCLE   0x0004  // header bit Cycle number
#define HDR_BIT_CPM     0x0008  // header bit Cpm location
#define HDR_BIT_CPMO    0x0010  // header bit Cpm offset location
#define HDR_BIT_DPM     0x0020  // header bit Dpm location
#define HDR_BIT_DPMO    0x0040  // header bit Dpm offset location
#define HDR_BIT_PERIOD  0x0080  // header bit Period value
#define HDR_BIT_RESULT  0x0100  // header bit pass-fail result
#define HDR_BIT_WFTREF  0x0200  // header bit WFT ref
#define HDR_BIT_SCAN    0x0400  // header bit scan bit
#define HDR_BIT_ACTIONENA 0x0800  // LTXun18410 TRIGNT software integration 
#define HDR_BIT_ACTIONBUS 0x1000  // LTXun18410 TRIGNT software integration
#define HDR_BIT_SPARE0  0x2000  // spares for future use
#define HDR_BIT_LAST    0x4000 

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
#include <gcm_enh.hxx>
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

#ifndef EV_COMM_HXX
#endif

#ifndef _evm_noname_hxx_
#include  <evm_noname.hxx>  // added 8-6-93 VG
#endif

#ifndef EV_REGEXPR_HXX
#endif

#ifndef  Spreadsheet_H
#endif

#ifndef _undo_hxx_
#endif

#ifndef  _DigitalToolbars_hxx_  
#include <DigitalToolbars.hxx>
#endif
 
#ifndef _hardware_sheet_hxx_
#endif

#ifndef PD_VIEW_HXX
#endif

#include <tool_swto.hxx>

extern SwPdebugObject* swtest;

extern Pixmap icon_map;
extern Pixmap ltx_map;
extern const char *program_name;
extern EV_Comm *parent_comm; 
extern EV_Comm *wft_comm; 
extern EV_Comm *wfc_comm; 
extern Display* DisplayP;
extern Window WindowID;
extern evm_noname *current_holder;
extern Widget Shell000;
extern Widget Main_window;
extern Gcm *gcm;
extern Window WindowID;
extern Display* DisplayP;
extern UndoList SharedUndoList;
extern evm_toolbar *Toolbarx; // digital tool's toolbar
extern pm_cache *Tb_icons; // tool bar icons...
extern Widget BackButton;
extern Widget ForwardButton;
extern Widget ActiveObject;
extern Widget ValueMenu;
extern Widget UndoButton;
extern Widget RedoButton;
extern Widget supaHsb;
extern Widget supaVsb;
extern Widget supaWindow;
extern Widget supaSheet;
extern Widget msdHsb;
extern Widget msdVsb;
extern Widget msdWindow;
extern Widget msdSheet;


extern void UpdateStatus(const char *msg);
#endif
