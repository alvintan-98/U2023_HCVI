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
#include <ev_motif_common.hxx>
#endif
#ifndef SYMTAB_HXX
#endif
#ifndef EVO_SPEC_HXX
#endif
#ifndef EVO_PARAMETER_HXX
#endif
#ifndef EVO_MASK_HXX
#endif
#include <Xm/ScrollBar.h>
#include <Xm/AtomMgr.h>
#include <X11/Xlib.h>

#define TOOL_NO_COL                -8  // LTXun03774  
#define TOOL_LAST_COL              -7
#define TOOL_PARAM_COL             -6
#define TOOL_COMMENT_COL           -5
#define TOOL_SELECT_COL            -4
#define TOOL_MEASURED_COL          -3
#define TOOL_MINC_COL              -2
#define TOOL_MAXC_COL              -1
#define TOOL_DATA_COL               0
#define TOOL_HEADER_ROW            -1

#define PARAM_MENU                  0

#define COMMENT_MENU                1
#define SELECT_MENU                 2
#define MEASURED_MENU               3
#define CONSTRAINT_MENU             4
#define CELL_MENU                   5
#define CAT_MENU                    6
#define MEAS_COL_MENU               7 // 70919 09-08-2004 MEM
#define SUBCAT_MENU                 8
#define SPARE1_MENU                 9
#define SPARE2_MENU                10
#define SPARE3_MENU                11
//#define QUICKSHMOO_MENU            12     // hnalband: SPR162408 - removed "Add to Shmoo Setup" menu item.
#define LAST_MENU                  13

#define SPEC_BGO_DEF1  BGO_I13  
#define SPEC_BGO_DEF2  BGO_19 
#define SPEC_BGO_MINTYPMAX  BGO_20 
#define SPEC_BGO_MODE  BGO_21  
#define SPEC_BGO_SPECIAL  BGO_22  
#define SPEC_BGO_TRIANGLE  BGO_23

// QuickShmoo 10/21/2015 TM
#define PAR_MIN                     0
#define PAR_MAX                     2
#define COMMAS                      5
#define AXIS                        1
#define MIN_MAX                     4
// hnalband: SPR162408 - removed "Add to Shmoo Setup" menu item.
//#define QUICKSHMOO_PARAM_ENTRY      8
//#define QUICKSHMOO_COMMENT_ENTRY    6
//#define QUICKSHMOO_MEASURED_ENTRY   5
//#define QUICKSHMOO_CONSTRAINT_ENTRY 7
//#define QUICKSHMOO_CELL_ENTRY       9
//#define QUICKSHMOO_SELECT_ENTRY     0
  

class SpecBgo : public bgo_frame
{     
    protected :

    public : 

    SpecBgo( COORD *system, Gcm *GCm ) : bgo_frame ( system, GCm  ) 
    {
         identity[BGO_FONT]  = GCM_FONT_1;
    }    

    ~SpecBgo() 
    { 
    }

    void resetSafe();  // overrides
    void display ( int x_entry, int y_entry );    
};


class spec_frame : public matrix_frame
{
    protected :
      int col_minus1, col_minus2, col_minus3;
      int col_minus4, col_minus5, col_minus6; // 5-4-95 VG
      int ena_minus1, ena_minus2, ena_minus3;
      int ena_minus4, ena_minus5, ena_minus6; // 5-5-95 VG
      TransCounter64 local_transaction;
      int last_display_category; // LTXtr04333, 7-29-97 VG
      Widget commandLine;      // id of command line widget
      Widget vScroll;          // id of vertical scrollbar widget
      Widget hScroll;          // id of horizontal scrollbar widget
      Widget dArea;            // id of drawing area widget
      evm_multimenu *menu_control; // 9-21-93 VG
      EVO_Spec *local_spec;  // spec object pointer
      EVO_Mask *local_mask;  // mask object pointer
      int local_site;
      int show_min_cat, show_typ_cat, show_max_cat; // LTXun03774 
      int map_len, *ui_col_map; // for coordinate translation
    
    public :

    spec_frame ( Gcm *lgcm, Widget da, Widget vsb, Widget hsb, Widget cmd ); // constructor
    ~spec_frame();  // destructor
    Widget getVsb() { return vScroll; }
    Widget getHsb() { return hScroll; }
    Widget getDa()  { return dArea; }
    Widget getCmd() { return commandLine; }
    iCOORD *get_coord() { return (local_coord); }
    EVO_Spec *get_spec_ptr();  // returns the local spec pointer
    EVO_Mask *get_mask_ptr();  // returns the local mask pointer

    evm_multimenu *get_menu();  // return menu object
    TransCounter64 get_trans_count();  // return last local_transaction
    void set_trans_count( TransCounter64 count ){ local_transaction = count; }  // sets last local_transaction, 7-29-97 VG
    void display_name_dialog(char *);
    void simpleConnect();
    void update(); // 5-4-95 VG
    void layoutMatrix(); // 5-4-95 VG
    void setWidth( int ui_col, int width );  // set the width of col
    int getWidth( int ui_col );  // get the width of col
    int getPixelAtCol ( int ui_col_index ); // returns origin pixel for col index
    int getMaxColPixel(); // returns total height in pixels
    
    void setWindowExtents ( int width, int height, int update_on_shrink = True );
    void clearWindow();
    int DragStart ( int xpos, int ypos, int modifier_key );
    void DropSiteUpdate ( int xpos, int ypos, int modifier_key );
    void DragCancel(); 
 
    void init_menus(); // initialize the multimenu for the different columns
    bgo_frame* userCreateBgo();  

    void show_column ( int which_column, int state );  // hide or show the comment/select/meas/minc/maxc columns
    int show_column ( int which_column );  // hide or show the comment/select/meas/minc/maxc columns

    void set_spec_ptr ( EVO_Spec *spec_ptr );  // assign the local spec pointer
    void set_mask_ptr ( EVO_Mask *mask_ptr );  // assign the local mask pointer
    void configure_object_matrix ();  // it is suspected the object has changed, re-layout the matrix

    void set_text ( int row, int ui_col, const char *string, int dmode=0, int site=0 );  // user entered text, or dnd-ed it
    const char *get_text ( int row, int ui_col, int dmode=0, int site=0 );  // display, command line needs the current text
    void set_cell_mask ( int row, int ui_col, int state );  // change the mask somehow
    int get_cell_mask( int row, int ui_col );  // retrieve the fact that it is masked...
    int get_cell_color ( int row, int ui_col );  // is it background color, masked, RO or error colored ?
    int get_cell_special ( int row, int ui_col );  // is it being talked to by the expressionTool ?

    Expr *get_cell_expr ( int row, int ui_col );  // returns meat.
    EVO_Parameter *get_row_param( int row ); // more meat.
    void do_queued_events();  // special case this bad boy..

    static void scroll_horiz ( Widget scrollbar, XtPointer client, XmScrollBarCallbackStruct * );
    static void scroll_vert ( Widget scrollbar, XtPointer client, XmScrollBarCallbackStruct * );
    static void x_events ( Widget drawing_area, XtPointer client, XEvent *event );
    static void command_exec( Widget cmd_text, XtPointer client, XmAnyCallbackStruct * );

    static void menu_param ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *data );
    //static void menu_shmoo ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *  );     // hnalband: SPR162408 - removed "Add to Shmoo Setup" menu item.
    static void menu_comment ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *data );
    static void menu_meas ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *data );
    static void menu_constraint ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *data ); 
    static void menu_cell ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *data );
    static void menu_cat ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *data );
    // 70919 09-08-2004 MEM
    static void menu_meas_col ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *data );

    void draw_list();  // faster version 5-5-95 VG
    void set_site_num ( int xsite ){  local_site = xsite; }
    int get_site_number () { return ( local_site ); }

    void condition_bgo ( bgo_frame *xbgo );  // to setup all these param/spec/mask things! 5-24-95 VG
    void update_screen_fast(); // LTXtr04333 An expression is jammed when... 7-29-97 VG 

    void set_visible_min_cat( int state ); // LTXun03774  
    void set_visible_typ_cat( int state ); // LTXun03774  
    void set_visible_max_cat( int state ); // LTXun03774  
    void set_visible_mintypmax( int minv, int typv, int maxv ); // LTXun03774  
    int ui_to_object_col( int ui_col ); // LTXun03774  
    void map_object_to_ui(); // LTXun03774  

    int selectNextCell( int do_update=True );  // performs function to move the selected cell 9-9-93 VG, 7-24-01 VG
    bgo_frame *get_sbgo ( int row, int col );
    void sent_to_cmdline ( const char *string ); 
    int col_traverse_check( int wanted_cell ); // check to see if the next traversed cell is good, otherwise return a better one
    int row_traverse_check( int wanted_cell );

    void do_cut(); // x copy buffer
    void do_copy(); // x copy buffer
    void do_paste(); // x copy buffer

  int check_param_name ( const char * ); // checks if nameis valid for a new parameter 79030, 10-29-03 VG
};

#endif

