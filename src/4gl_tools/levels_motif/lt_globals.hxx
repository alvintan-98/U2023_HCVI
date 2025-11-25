////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//       Confidential and Proprietary.  Copyright (C) 1993 by LTX/Trillium,       //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//  LTX/Trillium reserves all rights, title and interest with respect to copying, //
//  modification or the distribution of such software programs and associated     //
//  documentation.                                                                //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
   
#ifndef _lt_globals_hxx_
#define _lt_globals_hxx_

#include <stdio.h>
#include <strings.h>
#include <signal.h>
#include <unistd.h>
#include <math.h>

#ifndef TR_TYPEDEFS
#endif

#ifndef SYMTAB_HXX
#endif

#ifndef TESTPROG_HXX
#endif

#ifndef EXPR_HXX
#endif

#ifndef EV_COMM_HXX
#endif

#ifndef _coord_hxx_         
#endif

#ifndef _gcm_enh_hxx_
#endif

#ifndef _common_code_hxx_
#endif

#ifndef _cosu_hxx_
#endif

#ifndef FM_TOOL_HELP_H
#endif

#ifndef _xdef_bgo_hxx_
#endif

#ifndef _mat_list2_HXX_
#endif

#ifndef TRUE_MATRIX_HXX
#include  "true_matrix.hxx"    // true array-oriented matrix class
#endif

#ifndef  _levels_bgo_hxx_
#endif

#ifndef LEVELS_HXX
#include "Levels.hxx"         // 4gl Levels Object
#endif

#ifndef GHOST_EXEC_HXX
#endif

#ifndef _evm_noname_hxx_
#include <evm_noname.hxx>
#endif

#include <evm_multimenu.hxx>
#include <DoubleClick.hxx>

#include <motif_common.hxx>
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

#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <X11/cursorfont.h>
#include <Xm/DrawingA.h>
#include <Xm/DrawnB.h>
#include <Xm/Scale.h>
#include <Xm/ScrolledW.h>
#include <Xm/Frame.h>
#include <Xm/TextF.h>

#define TITLE_FONT              11
#define CELL_FONT               10
#define TEXT_FONT               9
#define MAIN_FONT               8
#define XDEF_FONT               7

#define SHADOW_BOTTOM           6
#define SHADOW_TOP              5
#define FIXED_TEXT              4
#define PIN_GROUP_TEXT          3
#define TITLE_TEXT              2
#define CELL_FOREGROUND         1
#define CELL_BORDER             0

#define GCM_COLOR_0 5
#define GCM_COLOR_1 6
#define GCM_COLOR_2 7
#define GCM_COLOR_3 8
#define GCM_COLOR_4 9
#define GCM_COLOR_5 10
#define GCM_COLOR_6 11
#define GCM_COLOR_7 12
#define GCM_COLOR_8 13

#define NUM_COLOR_XDEFS 7
#define NUM_FONT_XDEFS 5
#define NUM_XDEFS NUM_COLOR_XDEFS + NUM_FONT_XDEFS

#define   EV_OPT_LEVEL          "-levels"
#define   EV_OPT_COMM           "-shmptr"

extern    const char          *program_name;             // for loading XDefaults
extern    Gcm           *gcm;                      // pointer to a GCM
extern    true_matrix   *lt_up_left_cell_head;     // upper left win head of bgo true matrix
extern    true_matrix   *lt_up_right_cell_head;    // upper right win head of bgo true matrix
extern    true_matrix   *lt_low_left_cell_head;    // lower left win head of bgo true matrix
extern    true_matrix   *lt_low_right_cell_head;   // lower right win head of bgo true matrix
extern    iCOORD        *up_left_coord;            // coordinate object for upper left window
extern    iCOORD        *up_right_coord;           // coordinate object for upper right window
extern    iCOORD        *low_left_coord;           // coordinate object for lower left window
extern    iCOORD        *low_right_coord;          // coordinate object for lower right window
extern    iCOORD        *xdef_coord;               // coordinate object for xdefault
extern    char          lt_object_name[100];       // cmdline load of levels object
extern    Levels        *levels_holder;            // holder for current levels object
extern    char          **left_labels;             // array of labels used in left window
extern    EV_Comm       *dt_comm;                  // DeviceTool comm obj
extern    EV_Comm       *expr_comm;                // ExprTool comm obj
extern    int           disp_mode;                 //  levels_actions.cxx: 0 = value, 1 = expr
extern    int           win_mode;                  //  0 = upper right, 1 = lower right window
extern    int           left_cell_height;          //  height of left window cell
extern    int           right_cell_width;          //  width of right window cell
extern    int           xpos_vp_origin;            //  position of x viewport for scrolling
extern    int           ypos_vp_origin;            //  position of y viewport for scrolling
extern    int           select_row;                //  "selected" row
extern    int           select_col;                //  "selected" column


extern void setup_ltx_logo_bitmap();
extern void enVisionInit(Widget w, Widget shell, XtAppContext context);
extern void enVision_print_utility ( Widget parent, Window window_to_print, const char* program );
extern void help_ontool();
extern void help_index();
extern void help_version();
extern void SetIconTitle(Widget w, const char *prog_name, int tcid_number, int test_number);
extern void ev_usage();
extern void lt_sig_handler();
extern void lt_cleanup(int sig);
void exit_tool_really(int sig = 0);
void load_levels( BaseSymbol *basesymbol_ptr );
void establish_context ( const char *new_name );
void set_message_text ( Widget w, const char* string );
void client_message_handler( Widget widget, XtPointer client_data, XEvent *event );
void initialize_graphics( Widget drawingArea );
void initalize_gcm ( Display *dpy, Window wid, const char *program_string );
void invoke_xdefault_dialog ( Widget parent, Gcm *local_gcm_pointer, const char* local_program_name );
void resize_cell_width();
void x_events ( Widget widget, XtPointer data, XEvent *event );
void init_multimenu ( Widget Parent );
void do_title_menu ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *data );
void do_pingroup_menu ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *data );
void do_cell_menu ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *data );
extern void commandTextField_callback1(Widget, XtPointer, XtPointer);
void invoke_expr();
void reset_tool_cursor ();
void manage_findpingroupDialog();
void manage_pinsonlyDialog();
void select_pin_groups(char *str);
void add_pin(char *name);
void check_double_click(XEvent *xevent, int row);
void tr_count_filler();

#endif
