////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//       Confidential and Proprietary.  Copyright (C) 1990 by LTX/Trillium,       //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. // 
//                         All Rights Reserved.                                   //
//                                                                                // 
//  LTX/Trillium reserves all rights, title and interest with respect to copying, //
//  modification or the distribution of such software programs and associated     //
//  documentation.                                                                //
//                                                                                // 
////////////////////////////////////////////////////////////////////////////////////
//                                                                                // 
//      ***** DO NOT EDIT WITHOUT REVIEW FROM enVision UI DEPT. ******            //
//                                                                                // 
////////////////////////////////////////////////////////////////////////////////////
//                                                                                // 
//  Module:   tool_globals.hxx  -  include file for graphics area globals         //
//                                                                                // 
//                                                                                // 
////////////////////////////////////////////////////////////////////////////////////
   
#ifndef _lt_globals_hxx_
#define _lt_globals_hxx_

        
#include <stdio.h>
#include <strings.h>
#include <signal.h>
#include <unistd.h>
#include <math.h>
#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <Xm/DrawingA.h>
#include <X11/cursorfont.h>
#include <Xm/DrawnB.h>
#include <Xm/Scale.h>
#include <Xm/ScrolledW.h>
#include <Xm/Frame.h>
#include <Xm/TextF.h>

#include <Xm/ScrollBar.h>
#include <Xm/AtomMgr.h>
#include <stdlib.h>
#include <Xm/Xm.h>
#include <Xm/PushB.h>
#include <Xm/ToggleB.h>
#include <Xm/CascadeBG.h>
#include <Xm/RowColumn.h>
#include <Xm/Label.h>
#include <Xm/Separator.h>
#include <Xm/CascadeB.h>
#include <globalWid.hxx>
#include <bin_frame.hxx>
#include <tool_swto.hxx>

extern SwBinObject * swtest;
extern bin_sheet *binz;
extern site_sheet *sitez;  
extern graph_sheet *graphz; 
 
#define TITLE_FONT              11
#define CELL_FONT               10
#define TEXT_FONT               9
#define MAIN_FONT               8
#define XDEF_FONT               7

#define SHADOW_BOTTOM           6
#define SHADOW_TOP              5
#define FIXED_TEXT              4

#define GCM_COLOR_0 2
#define GCM_COLOR_1 3
#define GCM_COLOR_2 4
#define GCM_COLOR_3 5
#define FT_BIN_COLOR_0  6
#define FT_BIN_COLOR_1  7
#define FT_BIN_COLOR_2  8
#define FT_BIN_COLOR_3  9
#define FT_BIN_COLOR_4  10
#define FT_BIN_COLOR_5  11
#define FT_BIN_COLOR_6  12
#define FT_BIN_COLOR_7  13
#define FT_BIN_COLOR_8  14
#define FT_BIN_COLOR_9  15

#define GRAPH_ALL_SITES 0          // bin graph work 2-8-96 VG
#define GRAPH_SOFTBIN   1
#define GRAPH_HARDBIN   2
#define GRAPH_UNKNOWN   3

#define GRAPH_VIEW_BAR    0
#define GRAPH_VIEW_LINE   1
#define GRAPH_VIEW_MARKER 2
#define GRAPH_VIEW_UNKNOWN 3

#define GRAPH_SHOW_COUNT   0 
#define GRAPH_SHOW_PERCENT 1
#define GRAPH_SHOW_UNKNOWN 2

#define NUM_COLOR_XDEFS 7
#define NUM_FONT_XDEFS 5
#define NUM_XDEFS NUM_COLOR_XDEFS + NUM_FONT_XDEFS

#define   EV_OPT_LEVEL          "-bin"
#define   EV_OPT_COMM           "-shmptr"

extern    const char          *program_name;             // for loading XDefaults
extern    Gcm           *gcm;                      // pointer to a GCM
extern    EV_Comm       *dt_comm;                  // DeviceTool comm obj
extern    EV_Comm       *expr_comm;                // ExprTool comm obj
extern EV_Comm *parent_comm;


extern void setup_ltx_logo_bitmap();
extern void enVisionInit(Widget w, Widget shell, XtAppContext context);
extern void enVision_print_utility ( Widget parent, Window window_to_print, char* program );
extern void help_ontool();
extern void help_index();
extern void help_version();
extern void SetIconTitle(Widget w, const char *prog_name, int tcid_number, int test_number);
extern void ev_usage();
extern void lt_sig_handler();
extern void lt_cleanup();
void exit_tool_really(int sig = 0);
void load_levels( BaseSymbol *basesymbol_ptr );
void establish_context ( char *new_name );
void set_message_text ( const char* string );
void client_message_handler( Widget widget, XtPointer client_data, XEvent *event );
void initialize_graphics( Widget drawingArea );
void initalize_gcm ( Display *dpy, Window wid, const char *program_string );
void invoke_xdefault_dialog ( Widget parent, Gcm *local_gcm_pointer, char* local_program_name );
void resize_cell_width();
void x_events ( Widget widget, XtPointer data, XEvent *event );
void deiconify_tool();

#endif


