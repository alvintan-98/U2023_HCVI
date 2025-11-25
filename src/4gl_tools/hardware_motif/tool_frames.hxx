////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//       Confidential and Proprietary.  Copyright (C) 1995 by LTX/Trillium,       //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//  LTX/Trillium reserves all rights, title and interest with respect to copying, //
//  modification or the distribution of such software programs and associated     //
//  documentation.                                                                //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////

#ifndef _tool_frames_hxx_
#define _tool_frames_hxx_

#include <stdio.h>
#include <stdlib.h>

#ifndef _XtIntrinsic_h
#include <X11/Intrinsic.h>
#endif

#ifndef _Xm_h
#include <Xm/Xm.h>
#endif

#ifndef _matrix_frame_hxx_
#include <matrix_frame.hxx>
#include "include/motif_common.hxx"
#endif

#ifndef EVM_MULTIMENU_HXX
#include <evm_multimenu.hxx>
#endif

#ifndef _motif_common_hxx_
#endif

#ifndef _ev_motif_common_hxx_
#include <ev_motif_common.hxx>
#endif

#ifndef SYMTAB_HXX
#endif

#ifndef HARDWARE_HXX
#include <HWT_Support.hxx>
#endif

#ifndef _XmText_h
#include <Xm/Text.h>
#endif

#include <Xm/ScrollBar.h>
#include <Xm/AtomMgr.h>
#include <X11/Xlib.h>
#include <globalWid.hxx>

#define RO_COLOR      2
#define CELL_BORDER   3
#define CELL_TEXT     4
#define HEADING_COLOR 5
#define CELL_SELECT   6
#define EXPR_COLOR    8


#define FRAME_MEMORY   13  // callback destinations for pg/label finders
#define FRAME_SETUP    14
#define DEF_PINS       15
#define FRAME_STATUS   16
#define TRIG_ADDR      17
#define SOURCE_UNKNOWN 20

#define SETUP_PERSONALITY   11
#define STATUS_PERSONALITY  111

#define SETUP_ROWS  5
#define STATUS_ROWS 8
#define STATUS_SETUP_COLS 3

#define MENU_SHARE_EXPR       0
#define MENU_SHARE_BOOL       1
#define MENU_SHARE_INT        2
#define MENU_SHARE_CONTROL    3
#define MENU_SHARE_OUTPUT     4
#define MENU_SHARE_EXECUTE    5
#define MENU_SHARE_SPARE2     6
#define MENU_SHARE_SPARE3     7
#define MENU_SHARE_SPARE4     8
#define MENU_SHARE_SPARE5     9
#define MENU_SHARE_SPARE6    10
#define MENU_SHARE_LAST      11

#define MENU_MEMORY   0
#define MENU_EXECUTE  1
#define MENU_PINS     2
#define MENU_START    3
#define MENU_STOP     4
#define MENU_HSIO_MEMORY 5
#define MENU_LAST     6

#define MENU_1        0
#define MENU_2        1
#define MENU_3        2
#define MENU_4        3
#define MENU_5        4
#define MENU_6        5
#define MENU_7        6
#define MENU_8        7

#define COL_MEMORY   -1
#define COL_EXECUTE   0
#define COL_PINS      1
#define COL_START     2
#define COL_STOP      3

#define COL_LABEL1   -1
#define COL_VALUE1    0
#define COL_LABEL2    1
#define COL_VALUE2    2

#define ROW_0        -1
#define ROW_1         0
#define ROW_2         1
#define ROW_3         2
#define ROW_4         3
#define ROW_5         4
#define ROW_6         5
#define ROW_7         6
#define ROW_8         7

#define AXIS_BGO_DEF1       BGO_I13
#define AXIS_BGO_DEF2       BGO_19
#define AXIS_BGO_OBJ_INDEX  BGO_20
#define AXIS_BGO_MODE       BGO_21
#define AXIS_BGO_SPECIAL    BGO_22
#define AXIS_BGO_TRIANGLE   BGO_23
#define AXIS_BGO_TRACKING   BGO_23

#define BGO_DISPLAY_NONE  0
#define BGO_DISPLAY_TRACK 1
#define BGO_DISPLAY_CHECK_SET 2
#define BGO_DISPLAY_CHECK_RESET 3

#define HW_SINGLE_SEGMENT 0
#define HW_MULTIPLE_SEGMENT 1

class hwBgo : public bgo_frame
{
  protected:

  public:

    hwBgo( COORD *system, Gcm *GCm ) : bgo_frame ( system, GCm  )
    {
        identity[BGO_FONT] = GCM_FONT_1;
    }

    ~hwBgo()
    {
    }

    void resetSafe();  // overrides
    void display ( int x_entry, int y_entry );
};


class hwt2_frame : public matrix_frame
{
  protected:
    Widget commandLine;      // id of command line widget
    Widget vScroll;          // id of vertical scrollbar widget
    Widget hScroll;          // id of horizontal scrollbar widget
    Widget dArea;            // id of drawing area widget
    evm_multimenu *menu_control; // 9-21-93 VG
    EVO_Hardware *local_hw;
    int local_site;
    int hsio_mem_num; //number of Hsio memory in the displayed list

  public:

    hwt2_frame ( Gcm *lgcm, Widget da, Widget vsb, Widget hsb, Widget cmd );
    ~hwt2_frame();
    Widget getVsb() { return vScroll; }
    Widget getHsb() { return hScroll; }
    Widget getDa()  { return dArea; }
    Widget getCmd() { return commandLine; }
    iCOORD *get_coord() { return (local_coord); }
    evm_multimenu *get_menu();  // return menu object

    void setWindowExtents ( int width, int height, int update_on_shrink = True );
    void clearWindow();
    int  DragStart ( int xpos, int ypos, int modifier_key );
    void DropSiteUpdate ( int xpos, int ypos, int modifier_key );

    void init_menus(); // initialize the multimenu for the different columns
    bgo_frame* userCreateBgo();
    void configure_bgo ( bgo_frame *bgo, int row, int col ); // 5-7-96 VG

    void refresh_object_display(); //use loaded object, extract new states 5-9-96 VG
    EVO_Hardware *get_hardware_ptr() { return local_hw; }
    void set_hardware_ptr ( EVO_Hardware *Hardware_ptr );  // assign the local plot pointer
    void simpleConnect();
    void set_site_num ( int xsite ){  local_site = xsite; }
    int  get_site_number () { return ( local_site ); }
    void set_text ( int row, int col, const char *string, int dmode=0, int site=1 );  // user entered text, or dnd-ed it
    const char *get_text ( int row, int col, int dmode=0, int site=1 );  // display, command line needs the current text
    Expr *get_cell_expr ( int row, int col );  // returns meat.
    void do_queued_events();  // special case this bad boy..
    void execute_row ( bgo_frame *bgo, int row ); // 5-7-96 VG
    int get_hsio_num() {return hsio_mem_num;} //SDRAM/BRAM/TX_SEQ/RX_SEQ commands' callback needs the hsio memory number

    static void scroll_horiz ( Widget scrollbar, XtPointer client, XmScrollBarCallbackStruct * );
    static void scroll_vert ( Widget scrollbar, XtPointer client, XmScrollBarCallbackStruct * );
    static void x_events ( Widget drawing_area, XtPointer client, XEvent *event );
    static void command_exec( Widget cmd_text, XtPointer client, XmAnyCallbackStruct * );

    static void menu_execute ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *data );
    static void menu_memory ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *data );
    static void menu_pins ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *data );
    static void menu_start ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *data );
    static void menu_stop ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *data );
    static void menu_hsio_memory ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *data );

};


class hwtp_frame : public matrix_frame  // the personable frame...
{
  protected:
    Widget commandLine;      // id of command line widget
    Widget vScroll;          // id of vertical scrollbar widget
    Widget hScroll;          // id of horizontal scrollbar widget
    Widget dArea;            // id of drawing area widget
    evm_multimenu *menu_control; // 9-21-93 VG
    EVO_Hardware *local_hw;
    int local_site;
    int personality;
    int max_segs;    // how many do we have to create a TOC for?
    int which_segment; // which one are we looking at?
    int is_multiple_segs;  // is it a multiple segment view?
    Widget segTocList;  // list widget that is the table of contents

  public:

    hwtp_frame ( Gcm *lgcm, Widget da, Widget vsb, Widget hsb, Widget cmd );
    ~hwtp_frame();
    Widget getVsb() { return vScroll; }
    Widget getHsb() { return hScroll; }
    Widget getDa()  { return dArea; }
    Widget getCmd() { return commandLine; }
    iCOORD *get_coord() { return (local_coord); }
    evm_multimenu *get_menu();  // return menu object
    void set_site_num ( int xsite ){  local_site = xsite; }
    int  get_site_number () { return ( local_site ); }

    void set_personality ( int value){  personality  = value; }
    int  get_personality () { return (  personality ); }

    void setWindowExtents ( int width, int height, int update_on_shrink = True );
    void clearWindow();
    int  DragStart ( int xpos, int ypos, int modifier_key );
    void DropSiteUpdate ( int xpos, int ypos, int modifier_key );

    void init_menus(); // initialize the multimenu for the different columns
    bgo_frame* userCreateBgo();
    void configure_bgo ( bgo_frame *bgo, int row, int col ); // 5-7-96 VG

    EVO_Hardware *get_hardware_ptr() { return local_hw; }
    void set_hardware_ptr ( EVO_Hardware *Hardware_ptr );  // assign the local plot pointer
    void simpleConnect();

    void set_text ( int row, int col, const char *string, int dmode=0, int site=1 );  // user entered text, or dnd-ed it
    const char *get_text ( int row, int col, int dmode=0, int site=1 );  // display, command line needs the current text
    Expr *get_cell_expr ( int row, int col );  // returns meat.

    static void scroll_horiz ( Widget scrollbar, XtPointer client, XmScrollBarCallbackStruct * );
    static void scroll_vert ( Widget scrollbar, XtPointer client, XmScrollBarCallbackStruct * );
    static void x_events ( Widget drawing_area, XtPointer client, XEvent *event );
    static void command_exec( Widget cmd_text, XtPointer client, XmAnyCallbackStruct * );

    static void menu_1 ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *data );
    static void menu_2 ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *data );
    static void menu_3 ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *data );
    static void menu_4 ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *data );
    static void menu_5 ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *data );
    static void menu_6 ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *data );

    // LTXun26056 multisegment display  3-13-03 VG
    void set_view_toc ( Widget ); // tell the sheet about the widget
    void set_view_seg ( int ); // set the seg number currently viewed
    void set_seg_mode ( int ); // setup ui depending if its a single seg or multiseg.
    void guess_ui_change(); // examine the object, tool, determine if change is necessary.

};

#endif

