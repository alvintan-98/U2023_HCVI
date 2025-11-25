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
#endif
#ifndef EVM_MULTIMENU_HXX
#include <evm_multimenu.hxx>
#endif
#ifndef _motif_common_hxx_
#endif
#ifndef _ev_motif_common_hxx_
#endif
#ifndef SYMTAB_HXX
#endif

#ifndef AXIS_HXX
#endif

#ifndef PLOT_HXX
#endif

#ifndef EVO_Variance_HXX
#endif

#ifndef EVO_PARAMETERVARIANCE_HXX
#endif

#ifndef EVO_SPECVARIANCE_HXX
#endif

#ifndef EVO_EXPRVARIANCE_HXX
#endif
#ifndef EVO_RELATIVEVARIANCE_HXX
#include "PatSetup.hxx"
#endif

#include <UNO_Margin.h>

#ifndef _POINTER_BASE_
#endif

#ifndef _XmText_h
#include <Xm/Text.h>
#endif

#include <Xm/ScrollBar.h>
#include <Xm/AtomMgr.h>
#include <X11/Xlib.h>
#include <Xm/TextF.h>


#define HIDE_TRACKING 0
#define SHOW_TRACKING 1

#define PLOT_AXIS_0     0
#define PLOT_AXIS_1     1
#define PLOT_AXIS_2     2
#define PLOT_AXIS_3     3
#define AXIS_VARIANCE_0 0

#define NO_REASON       0
#define EXAMINE_REASON  1
#define EXPR_REASON     2
#define SPARE_REASON    3

#define NON_INDEX             -1
#define NON_HEADER             0
#define PLOT_HEADER            1
#define AXIS_HEADER            2
#define PARAM_HEADER           3
#define SPEC_HEADER            4
#define EXPR_HEADER            5
#define RELATIVE_HEADER        6
#define ABSOLUTE_HEADER        7
#define ALGO_HEADER            8
#define NULL_OBJECT_HEADER     9

#define COL_ENABLE -1 // all columns ( except headers ) will have the enable button 1st.

#define PLOT_COL_NAME          0
#define PLOT_COL_A0_PARAM      1
#define PLOT_COL_A0_PINS       2
#define PLOT_COL_A0_STEPS      3
#define PLOT_COL_A0_START      4
#define PLOT_COL_A0_STOP       5
#define PLOT_COL_A0_INC        6
#define PLOT_COL_A1_PARAM      7
#define PLOT_COL_A1_PINS       8
#define PLOT_COL_A1_STEPS      9
#define PLOT_COL_A1_START      10
#define PLOT_COL_A1_STOP       11
#define PLOT_COL_A1_INC        12
#define PLOT_COL_A2_PARAM      13
#define PLOT_COL_A2_PINS       14
#define PLOT_COL_A2_STEPS      15
#define PLOT_COL_A2_START      16
#define PLOT_COL_A2_STOP       17
#define PLOT_COL_A2_INC        18
#define PLOT_COL_A3_PARAM      19
#define PLOT_COL_A3_PINS       20
#define PLOT_COL_A3_STEPS      21
#define PLOT_COL_A3_START      22
#define PLOT_COL_A3_STOP       23
#define PLOT_COL_A3_INC        24

#define AXIS_COL_NAME         0
#define AXIS_COL_POST         1 // LTXun20396 Axis Post Process Expression
#define AXIS_COL_TITLE        2  // added 10-20-95 VG
#define AXIS_COL_PINS         3
#define AXIS_COL_OBJECT       4
#define AXIS_COL_STEPS        5
#define AXIS_COL_START        6
#define AXIS_COL_STOP         7

#define AXIS_COL_PARAM_INCR            8
#define AXIS_COL_EXPR_INCR             8
#define AXIS_COL_EXPR_ALGOR            9   // 10-13-95 VG
#define AXIS_COL_SPEC_START_CONTEXT    8
#define AXIS_COL_SPEC_STOP_CONTEXT     9
#define AXIS_COL_RELATIVE_DIR          8
#define AXIS_COL_RELATIVE_WFTID        9

#define PARAM_MENU             0
#define PINGROUP_MENU          1
#define START_MENU             2
#define STOP_MENU              3
#define STEPS_MENU             4
#define INCR_MENU              5
#define CONTEXT_MENU           6
#define CELL_MENU              7
#define AXIS_MENU              8
#define PLOT_MENU              9
#define FIND_MENU              10
#define INSERT_MENU            11
#define DIR_MENU               12
#define WFTID_MENU             13
#define SPARE1_MENU            14
#define SPARE2_MENU            15
#define SPARE3_MENU            16
#define TITLE_MENU             17
#define POST_MENU              18
#define ALGORITHM_MENU         19   // 134764  06-11-2012
#define LAST_MENU              20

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

class MarginBgo : public bgo_frame
{
    protected :

    public :

    MarginBgo( COORD *system, Gcm *GCm ) : bgo_frame ( system, GCm  )
    {
        identity[BGO_FONT] = GCM_FONT_1;
    }

    ~MarginBgo()
    {
    }

    void resetSafe();  // overrides
    void display ( int x_entry, int y_entry );
};

class row_node
{
   private :
     BaseSymbol *evo_obj;
     int header_type;
     int sel;
     int spare;
     int object_index;

   public :

      row_node ( BaseSymbol *bsym, int hdrtype, int obj_index )
      {
        evo_obj = bsym;
        sel = 0;
        spare = 0;
        header_type = hdrtype;
        object_index = obj_index;
      }
     ~row_node () { evo_obj = NULL; }

    BaseSymbol *get_object() { return evo_obj; }
    int get_sel () { return sel; }
    void set_sel ( int value ) { sel = value; }
    void clear_sel () { sel = 0; }
    int get_header_type() { return header_type; }
    int get_object_index() { return  object_index; }
    void set_object_index( int obj_index ) {object_index = obj_index; }

};

class row_list : public pointer_base
{
   protected :
      int num_selected;
      row_node *alloc_node (BaseSymbol *bsym=NULL, int header = NON_HEADER, int obj_index = NON_INDEX );
      void dealloc_node ( int at_index );
      Pixmap local_axis_pixmap; // 10-6-95 VG
      Pixmap local_plot_pixmap;
      Pixmap local_null_pixmap;
      Pixmap local_excontext_pixmap; // 10-13-95 VG
      UNO_Margin *loca_margin;  // 10-13-95 VG

   public :

     row_list();
     ~row_list();

     int list_len() const;      // number of nodes in the list
     int get_num_selected();  // number of selected nodes in list
     void clear_list();        // removes contents ( bs_nodes ) in the list
     void housekeep_list();    // cleanup, recalc list stats
     BaseSymbol *get_row_object( int row );
     const char *get_row_string( int row, int column, int display_mode, int site=1 ); // return string for column
     void set_row_string( int row, int column, const char *string = NULL ); // set string for column
     void insert_row ( int row, BaseSymbol *bsym=NULL, int header=NON_HEADER, int obj_index= NON_INDEX  );  // insert row, assume creation
     void set_row ( int row, BaseSymbol *bsym=NULL, int header=NON_HEADER, int obj_index = NON_INDEX ); // set row, replaces contents
     void delete_row ( int row );    // remove bs_node, deref BS
     void DebugDump() const; // dump it
     int get_row_object_index ( int row );
     int get_cell_status ( int row, int col );
     int get_row_status ( int row ); // LTXun04867
     void setup_row_cell ( int row, int col, int display_mode, // 10-6-95 VG
                          int site=1, MarginBgo *mbgo= NULL, int reason=NO_REASON ); // backdoor doubleclick 10-13-95 VG
     void set_icons ( Pixmap axis_pix = None, Pixmap plot_pix = None, Pixmap null_pix = None, Pixmap econ_pix = None );  // 10-6-95 VG
     void set_margin ( UNO_Margin * ); // 10-13-95 VG
     Expr* get_expr ( int row, int col );
};

class margin_frame : public matrix_frame
{
    protected :
    signed int transaction_count;
    Widget commandLine;      // id of command line widget
    Widget vScroll;          // id of vertical scrollbar widget
    Widget hScroll;          // id of horizontal scrollbar widget
    Widget dArea;            // id of drawing area widget
    evm_multimenu *menu_control; // 9-21-93 VG
    UNO_Margin *local_margin;
    row_list *rowlist;
    int local_site;

    public :

    margin_frame ( Gcm *lgcm, Widget da, Widget vsb, Widget hsb, Widget cmd ); // constructor
    ~margin_frame();  // destructor
    Widget getVsb() { return vScroll; }
    Widget getHsb() { return hScroll; }
    Widget getDa()  { return dArea; }
    Widget getCmd() { return commandLine; }
    iCOORD *get_coord() { return (local_coord); }
    evm_multimenu *get_menu();  // return menu object


    void setWindowExtents ( int width, int height, int update_on_shrink = True );
    void clearWindow();
    int DragStart ( int xpos, int ypos, int modifier_key );
    void DropSiteUpdate ( int xpos, int ypos, int modifier_key );

    void init_menus(); // initialize the multimenu for the different columns
    bgo_frame* userCreateBgo();

    UNO_Margin *get_margin_ptr() { return local_margin; }
    void set_margin_ptr ( UNO_Margin *margin_ptr );  // assign the local plot pointer
    void configure_object_matrix ();  // it is suspected the object has changed, re-layout the matrix
    void simpleConnect();
    void update(); // 5-4-95 VG
    void layoutMatrix(); // 5-4-95 VG

    void set_text ( int row, int col, const char *string, int dmode=0, int site=1 );  // user entered text, or dnd-ed it
    const char *get_text ( int row, int col, int dmode=0, int site=1 );  // display, command line needs the current text

    Expr *get_cell_expr ( int row, int col );  // returns meat.
    void do_queued_events();  // special case this bad boy..

    static void scroll_horiz ( Widget scrollbar, XtPointer client, XmScrollBarCallbackStruct * );
    static void scroll_vert ( Widget scrollbar, XtPointer client, XmScrollBarCallbackStruct * );
    static void x_events ( Widget drawing_area, XtPointer client, XEvent *event );
    static void command_exec( Widget cmd_text, XtPointer client, XmAnyCallbackStruct * );

    static void menu_param ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *data );
    static void menu_pin ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *data );
    static void menu_start ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *data );
    static void menu_stop ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *data );
    static void menu_step ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *data );
    static void menu_incr ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *data );
    static void menu_algo ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *data ); // 134764
    static void menu_context ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *data );
    static void menu_cell ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *data );
    static void menu_axis ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *data );
    static void menu_plot ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *data );
    static void menu_find ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *data );
    static void menu_insert ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *data );
    static void menu_dir ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *data );
    static void menu_wftid ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *data );
    static void menu_15 ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *data );
    static void menu_post ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *data );

    void set_site_num ( int xsite ){  local_site = xsite; }
    int get_site_number () { return ( local_site ); }

    int get_object_row ( int ui_row );
    int get_ui_celltype ( int ui_row, int ui_col );
    int get_ui_rowtype ( int ui_row  ); // LTXun04867

    void setup_icons ( Pixmap axis_pix, Pixmap plot_pix, Pixmap null_pix, Pixmap ec_pix );  // 10-6-95 VG
    void setup_bgo ( int row, int column, int dmode=0, int site=1, bgo_frame *bgo=NULL, int reason = NO_REASON );  // 10-6-95 VG
    void toggle_cell_enable ( int ui_row ); // 10-13-95 VG
};

#endif

