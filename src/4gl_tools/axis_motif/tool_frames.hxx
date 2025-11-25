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

#include <Xm/Text.h>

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

#ifndef _POINTER_BASE_
#endif

#include <Xm/ScrollBar.h>
#include <Xm/AtomMgr.h>
#include <X11/Xlib.h>
#include <globalWid.hxx>

#define NO_REASON       0
#define EXAMINE_REASON  1
#define EXPR_REASON     2
#define SPARE_REASON    3

#define NON_INDEX             -1
#define NON_HEADER             0
#define PARAM_HEADER           1
#define SPEC_HEADER            2
#define EXPR_HEADER            3
#define RELATIVE_HEADER        4
#define ABS_HEADER             5
#define NULL_HEADER            6

#define PARAM_TYPE_COL        -1
#define PARAM_PIN_COL          0
#define PARAM_START_COL        1
#define PARAM_STOP_COL         2
#define PARAM_INCR_COL         3
#define PARAM_PARAM_COL        4

#define SPEC_TYPE_COL         -1
#define SPEC_PIN_COL           0
#define SPEC_REF_PARAM_COL     1
#define SPEC_REF_START_COL     2
#define SPEC_REF_STOP_COL      3
#define SPEC_START_CONTEXT_COL 4
#define SPEC_STOP_CONTEXT_COL  5

#define EXPR_TYPE_COL         -1
#define EXPR_PIN_COL           0
#define EXPR_START_COL         1
#define EXPR_STOP_COL          2
#define EXPR_INCR_COL          3
#define EXPR_ALGORITHM_COL     4
#define EXPR_SENDTO_COL        5

#define REL_TYPE_COL          -1
#define REL_PIN_COL            0
#define REL_PARAM_COL          1
#define REL_START_COL          2
#define REL_STOP_COL           3
#define REL_DIR_COL            4
#define REL_FILTER_COL         5

#define PARAM_MENU             0
#define PIN_MENU               1
#define START_MENU             2
#define STOP_MENU              3
#define INCR_MENU              4
#define CELL_MENU              5
#define SENDTO_MENU            6
#define CONTEXT_MENU           7
#define MASK_MENU              8
#define CAT_MENU               9
#define FILTER_MENU            10
#define DIRECTION_MENU         11
#define ALGORITHM_MENU         12   // 134764  06-11-2012
#define SPARE3_MENU            13
#define LAST_MENU              14

#define AXIS_BGO_DEF1       BGO_I13
#define AXIS_BGO_DEF2       BGO_19
#define AXIS_BGO_OBJ_INDEX  BGO_20
#define AXIS_BGO_MODE       BGO_21
#define AXIS_BGO_SPECIAL    BGO_22
#define AXIS_BGO_TRIANGLE   BGO_23

class AxisBgo : public bgo_frame
{
    protected :

    public :

    AxisBgo( COORD *system, Gcm *GCm ) : bgo_frame ( system, GCm  )
    {
        identity[BGO_FONT] = GCM_FONT_1;
    }

    ~AxisBgo()
    {
    }

    void resetSafe();  // overrides
    void display ( int x_entry, int y_entry );
};

class row_node
{
   private :
     EVO_Variance *evovar;
     int header_type;
     int sel;
     int spare;
     int object_index;

   public :
      row_node ( EVO_Variance *xvar, int htype, int obj_index )
      {
        evovar = xvar;
        sel = 0;
        spare = 0;
        header_type = htype;
        object_index = obj_index;
      }
     ~row_node () { evovar = NULL; }
    EVO_Variance *get_var()  { return evovar; }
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
      row_node *alloc_node ( EVO_Variance *evo_variance = NULL, int header = NON_HEADER, int obj_index = NON_INDEX );
      void dealloc_node ( int at_index );

   public :

     row_list();
     ~row_list();

     int list_len() const;      // number of nodes in the list
     int get_num_selected();  // number of selected nodes in list
     void clear_list();        // removes contents ( bs_nodes ) in the list
     void housekeep_list();    // cleanup, recalc list stats
     EVO_Variance *get_row_variance( int row );
     const char *get_row_string( int row, int column, int display_mode, int site=1 ); // return string for column
     void set_row_string( int row, int column, const char *string = NULL ); // set string for column
     void insert_row ( int row, EVO_Variance *var, int header, int obj_index );  // insert row, assume creation
     void set_row ( int row, EVO_Variance *var=NULL, int header=NON_HEADER, int obj_index = NON_INDEX ); // set row, replaces contents
     void DebugDump() const; // dump it
     int get_row_object_index ( int row );
     int get_cell_status ( int row, int col );
     int get_row_status ( int row ); // LTXun04867
     Expr* get_expr ( int row, int col, int reason = NO_REASON );

};

class axis_frame : public matrix_frame
{
    protected :
    signed int transaction_count;
    Widget commandLine;      // id of command line widget
    Widget vScroll;          // id of vertical scrollbar widget
    Widget hScroll;          // id of horizontal scrollbar widget
    Widget dArea;            // id of drawing area widget
    evm_multimenu *menu_control; // 9-21-93 VG
    EVO_Axis *local_axis;  // axis object pointer
    row_list *rowlist;
    int local_site;

    public :

    axis_frame ( Gcm *lgcm, Widget da, Widget vsb, Widget hsb, Widget cmd ); // constructor
    ~axis_frame();  // destructor
    Widget getVsb() { return vScroll; }
    Widget getHsb() { return hScroll; }
    Widget getDa()  { return dArea; }
    Widget getCmd() { return commandLine; }
    iCOORD *get_coord() { return (local_coord); }
    EVO_Axis *get_axis_ptr();  // returns the local spec pointer

    evm_multimenu *get_menu();  // return menu object

    void simpleConnect();
    void update(); // 5-4-95 VG
    void layoutMatrix(); // 5-4-95 VG

    void setWindowExtents ( int width, int height, int update_on_shrink = True );
    void clearWindow();
    void DropSiteUpdate ( int xpos, int ypos, int modifier_key );

    void init_menus(); // initialize the multimenu for the different columns
    bgo_frame* userCreateBgo();

    void set_axis_ptr ( EVO_Axis *axis_ptr );  // assign the local spec pointer
    void configure_object_matrix ();  // it is suspected the object has changed, re-layout the matrix

    void set_text ( int row, int col, const char *string, int dmode=0, int site=0 );  // user entered text, or dnd-ed it
    const char *get_text ( int row, int col, int dmode=0, int site=0 );  // display, command line needs the current text

    Expr *get_cell_expr ( int row, int col, int reason = NO_REASON );  // returns meat.
    void do_queued_events();  // special case this bad boy..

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
    static void menu_7 ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *data );
    static void menu_9 ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *data );
    static void menu_10 ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *data );
    static void menu_11 ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *data );
    static void menu_12 ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *data ); // 134764  06-11-2012

    void set_site_num ( int xsite ){  local_site = xsite; }
    int get_site_number () { return ( local_site ); }

    int get_object_row ( int ui_row );
    int get_ui_celltype ( int ui_row, int ui_col );
    int get_ui_rowtype ( int ui_row );


};

#endif

