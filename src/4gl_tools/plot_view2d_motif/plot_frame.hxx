/*
////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 1995 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
// Copyright (C) Trillium A Division of LTX 1995
// Author: Val Greene
// Module: local_plot.hxx
// Created: Jun 05, 1995
*/

#ifndef PLOT_FRAME_HXX
#define PLOT_FRAME_HXX

#include <tool_globals.hxx>
#include "include/primitives.h"
#include "include/coord.hxx"
#include "include/EV_Comm.hxx"
#include "include/Multisite.hxx"
#include "include/motif_common.hxx"
#include "include/tool_comm.hxx"
#include "include/spreadsheet.hxx"
#include "include/bgo_base.hxx"
#include "include/expr.hxx"
#include "include/EVO_ParameterVariance.hxx"
#include "include/symtab.hxx"
#include "include/EVO_Mask.hxx"
#include "include/l_list.hxx"
#include "include/Spec.hxx"
#include "include/EVO_ExprVariance.hxx"
#include "include/gcm_enh.hxx"
#include "include/char_list.hxx"
#include "include/bgo_types.hxx"
#include "include/tr_typedefs.h"
#include "include/matrix_frame.hxx"
#include "include/EVO_SpecVariance.hxx"
#include "include/ProgRes.hxx"
#include "include/GhostExec.hxx"
#include "include/char_list_xt.hxx"
#include "include/SwTestObject.hxx"
#include "include/EVO_Spec.hxx"
#include "include/array_typedefs.hxx"
#include "include/statement_id.h"


// hershey font drawing directions
#define H_DRW_LR 0.0
#define H_DRW_RL 3.14159265358979323846
#define H_DRW_TB H_DRW_RL / 2.0
#define H_DRW_BT H_DRW_RL + H_DRW_TB - 0.002

// predefined font sizes
#define SMLR_TEXT 0.349
#define MED_TEXT  0.566


// plot colors
#define GCM_C_BACK    2
#define GCM_C_FORE    3
#define GCM_C_HIGH    4
#define GCM_C_FAIL    5
#define GCM_C_PASS    6
#define GCM_C_NOTEST  7
#define GCM_C_PARAM   8 //added for all modes
#define GCM_C_NORANGE 9 //added for FCM,value modes
#define GCM_C_RES01  10
#define GCM_C_RES02  11
#define GCM_C_RES03  12
#define GCM_C_RES04  13
#define GCM_C_RES05  14
#define GCM_C_RES06  15
#define GCM_C_RES07  16
#define GCM_C_RES08  17
#define GCM_C_RES09  18
#define GCM_C_RES10  19
#define GCM_C_RES11  20
// need more colors? or autogen r/g/b/gray series?


// plot display orientation
#define P_ORIGIN_X0M_Y0M  1
#define P_ORIGIN_XM0_Y0M  2
#define P_ORIGIN_X0M_YM0  4
#define P_ORIGIN_XM0_YM0  8

#define P_ORIGIN_MIN_MAX 0
#define P_ORIGIN_MAX_MIN 1


// local plot object datatypes
#define TAG_LINE_FCM     1
#define TAG_LINE_DOUBLE  2
#define TAG_LINE_BOOL    3

// label farm areas
#define AREA_TITLE  0
#define AREA_DIM0   1
#define AREA_DIM1   2
#define AREA_FCF    3
#define AREA_FCL    4

// legend area of the plot
#define S_LEGEND_LEFT   0
#define S_LEGEND_RIGHT  1
#define S_LEGEND_OFF    2  // where is the legend located

// title area of the plot
#define S_TITLE_TOP     0
#define S_TITLE_BOTTOM  1
#define S_TITLE_OFF     2  // where is the plot title is located

// variance area of the plot
#define S_VARIANCE_TOP     0
#define S_VARIANCE_BOTTOM  1
#define S_VARIANCE_OFF     2  // where is the variance report is located

// pre-defined strings in the plot
#define S_STRING_TITLE1     0 // plot autogen title
#define S_STRING_TITLE2     1 // plot object title
#define S_STRING_TITLEX     2 // x axis title
#define S_STRING_TITLEY     3 // y axis title
#define S_STRING_VARIANCE1  4 // variance strings start here

// modifier to value histograms
#define MAXHIST_FAIL   0  // histogram fail bucket for bool
#define MAXHIST_PASS   1  // histogram pass bucket for bool,fcm
#define MAXHIST_NOTEST 2  // histogram NOTEST bucket
#define MAXHIST_PARAM  3  // histogram ParamCheck bucket
#define MAXHIST_NA     4  // histogram "no bucket" bucket
#define MAXHIST_END    5  // the real end of a histogram.

// make some more symbolic numbers to convey whats going on
#define NO_TEST_FLOAT    TR_NO_FLOAT
#define NO_PARAM_FLOAT   TR_NO_FLOAT+1.0
#define NO_RANGE_FLOAT   TR_NO_FLOAT+2.0

#define NO_TEST_INT      TR_NO_INT
#define NO_PARAM_INT     TR_NO_INT+1
#define NO_RANGE_INT     TR_NO_INT+2

#define PASS_STR "PASS"
#define FAIL_STR "FAIL"
#define NOTEST_STR "NOTEST"
#define PARAM_STR "PARAMCHK"
#define NORANGE_STR "NORANGE"

// hershey font functions.
void HDrawString ( Display *, Window, GC, int, int, const char *, int, double, double );
XRectangle HStringExtent ( const char *, double, double );


////////////////////////////////////////////////////////////////////////////
//
//  #    #   ####   #####   ######  #        ####
//  ##  ##  #    #  #    #  #       #       #
//  # ## #  #    #  #    #  #####   #        ####
//  #    #  #    #  #    #  #       #            #
//  #    #  #    #  #    #  #       #       #    #
//  #    #   ####   #####   ######  ######   ####
//
////////////////////////////////////////////////////////////////////////////


// one row of the cached results data as chars
// use the same characters as the text view and share the database?
class char_cache
{
protected:
  int row_number;  // conceptual row number
  int num_entries; // how many entries in stream
  char *data;      // the stream of results as chars
public:
  char_cache( int, int );
  ~char_cache();
  int get_num();
  void Zap ( char ); // zaps all the values to a single state.
  int set_value ( int, char ); // sets stuff in the line
  char get_value ( int );  // get stuff outta the line
};


// one row of the cached results data as long ints
class long_cache
{
protected:
  int row_number;  // conceptual row number
  int num_entries; // how many entries in stream
  signed int *data;      // the stream of results as chars
public:
   long_cache( int, int );
  ~long_cache();
  int get_num();
  void Zap ( signed int ); // zaps all the values to a single state.
  int set_value ( int, signed int ); // sets stuff in the line, returns 1 for success, 0 for failure
  signed int get_value ( int );  // get stuff outta the line
};


// one row of the cached results data as long ints
class double_cache
{
protected:
  int row_number;  // conceptual row number
  int num_entries; // how many entries in stream
  double *data;      // the stream of results as chars
public:
   double_cache( int, int );
  ~double_cache();
  int get_num();
  void Zap ( double ); // zaps all the values to a single state.
  int set_value ( int, double ); // sets stuff in the line
  double get_value ( int );  // get stuff outta the line
};



// the database that caches and collects info from an UNO_Shmoo
// dim0 is traditionally the X axis
// dim1 is traditionally the Y axis
class plot_model : public pointer_base
{
protected :
  UNO_Shmoo *plot_object; // the basis of the model

  int internal_data_type;  // internal data type of the model
  int internal_num_cols;   // keep track, instead of looking it up
  char_cache *alloc_bool ( int, int ); // create char_cache n, sized m
  long_cache *alloc_fcm ( int, int ); // create long_cache n, sized m
  double_cache *alloc_double ( int, int ); // create double_cache n, sized m
  void dealloc_node ( int at_index ); // remover

  int hist_type;     // type of histogram buckets
  int hist_num;      // number of histogram buckets
  double *dhist;     // double histogram buckets
  double dhseeda, dhseedb; // seed values for histogram 102502
  signed int *lhist;       // long histogram buckets
  signed int lhseeda, lhseedb; // seed values for histogram 102502
  char *chist;       // bool histogram buckets
  signed int *hcount;      // counts in histogram buckets

  int dim0_value;    // dim0 value/index -- is this already done???
  int dim1_value;    // dim1 value/index

  int internal_dim0_origin; // origin point min x
  int internal_dim1_origin; // origin point min y

  int dim0orig_step;  // orig selected value on an axis
  int dim1orig_step;

  char_list *string_farm;  // titles and sundry strings
  char_list *dim0_axis;    // titles and sundry strings
  char_list *dim1_axis;    // titles and sundry strings
  char_list *first_fail;   // in fcm, collect fail locations
  char_list *last_fail;

  char *unit_string;    // for legend gening 6-29-94 VG

  int param_eq_notest;  // mode to make parameter check be displayed as notest


public :

  EVO_Coord global_selected; // the globally known selected data point, for re-execs 10-8-95 VG

  plot_model(); // make one cache of some data type
  virtual ~plot_model();

  void set_plot ( UNO_Shmoo *);  
  UNO_Shmoo *get_plot();

  void obtain_all_data(); // new object, or reexec
  void obtain_axis_data(); // seeks axis conditions
  void obtain_plot_data(); // transfer UNO_Shmoo data into local cache
  void obtain_fc_data();   // finds (retro) FCM boundry fail counts
  void obtain_status_data(); // recomputes histogram statistics
  void resync_single_point_exec(); // fetches new data from UNO_Shmoo from exec

  virtual void Zap(); // clears the elements
  void add_row ( int, int ); // adds new internal_data_type data cache
  int plot_type();
  void debugDump();

  void set_dim0 (int); // establish which dimension (of 9) is which.
  void set_dim1 (int);

  int dim0(); // returns which dimension == visual x and y
  int dim1();

  void set_dim0_orig(int); // original selected value steps
  void set_dim1_orig(int);

  int dim0_orig(); // original selected value steps
  int dim1_orig();

  int num_dim0();
  int num_dim1();

  int dim0_orient();
  int dim1_orient();

  void set_dim0_orient ( int ); // change in origin may flip axis
  void set_dim1_orient ( int );

  void set_pen( int ); // parameter equals notest
  int get_pen(); // parameter equals notest

  int add_bool ( int, int, char );   // transfer data from plot object to internal cache
  int add_fcm ( int, int, signed int );
  int add_value ( int, int, double );

  char get_bool ( int, int, int );  // returns a single value from a row cache
  signed int get_fcm ( int, int, int );
  double get_double ( int, int, int );


  void init_data_cache ( int, int, int ); // set some storage space

  // histogram features
  void init_histogram ( int num, int type ); // setup histogram

  void set_num_histogram ( int, int ); // set how many ranges, long or double
  int num_histogram();  // returns number of ranges
  int type_histogram(); // returns type of histogram

  double get_value_range( int );        // returns double range bucket value
  void set_value_range ( int, double ); // manually adjust double ranges
  int feed_value( double );             // add a value to histogram, did ranges change?
  int value_to_value ( double );        // convert value to histogram bucket value
  void stat_value ( double );           // collect histogram stats

  signed int get_fcm_range( int );            // returns double range bucket value
  void set_fcm_range ( int, signed int );     // manually adjust double ranges
  int feed_fcm( signed int );                 // add a value to histogram, did ranges change?
  int fcm_to_value ( signed int );            // convert value to histogram bucket value
  void stat_fcm ( signed int );               // collect histogram stats, counts

  int stat_bool ( char );               // stating, collect histogram counts
  int bool_to_value ( signed int );           // convert value graphics color

  int get_range_count( int num );   // returns count for any bucket value

  int get_fc_left(int);    // get fail counts for transitions
  int get_fc_right(int);
  void set_shmoo_string ( int area, int number, const char *str ); // interface to strings


  // services
  const char *get_unit_string(); // units for data collected.

  void swap_dim0_axis();  // api from old tool to reverse the x axis
  void swap_dim1_axis();  // api from old tool to reverse the y axis
  void original_axis(); // api from old tool to set x,y axis to default directions
  void select_point( int, int); // replace global api.

  const char *str_title( int ); // label access
  const char *str_dim0( int );
  const char *str_dim1( int );
  char *str_fcf( int );
  char *str_fcl( int );

  int num_labels( int area ); // number of labels in char_list
  int longest_label( int area ); // longest label in hershey pixels
  int strlen_label( int area ); // longest label in characters

  // plot object interface == requires semiphore

  int get_ndimension_steps ( int dimension_number );
  const char *get_ndimension_start ( int dimension_number );
  const char *get_ndimension_stop ( int dimension_number );
  const char *get_ndimension_value_str ( int dimension_number, int step );  // 10-12-95 VG
  double get_ndimension_initial_value ( int dimension_number );  // 10-18-95 VG
  double get_ndimension_value ( int dimension_number, int step );  // 10-12-95 VG
  const char *get_ndimension_title ( int dimension_number );
  char *get_ndimension_footer ( int dimension_number ); // 10-18-95

};





////////////////////////////////////////////////////////////////////////////
//
//  #    #     #    ######  #    #  ######  #####    ####
//  #    #     #    #       #    #  #       #    #  #
//  #    #     #    #####   #    #  #####   #    #   ####
//  #    #     #    #       # ## #  #       #####        #
//   #  #      #    #       ##  ##  #       #   #   #    #
//    ##       #    ######  #    #  ######  #    #   ####
//
////////////////////////////////////////////////////////////////////////////


//// legend /editor of data
class legend_sheet : public SpreadsheetInterface
{
protected:
  plot_model *model;
  char_list *revert_data;  // revert data

public:
  legend_sheet();
  ~legend_sheet ();

  char *FetchCellText(int row, int col, Boolean useValue=True,
		      Boolean isCellOp=True);
  Boolean StoreCellText(int row, int col, const char *text,
			Boolean isCellOp=True, SHUndoEvent* undo=NULL);
  void FetchCellStyle(int row, int col, SHStyleData *style);
  void resync_size();
  void set_model (plot_model *);
  void updateView();  //redraw cached infromation

};


//// Spreadsheet viewer of data
class sheet_plot : public SpreadsheetInterface
{
protected:
  plot_model *model;

public:
   sheet_plot();
  ~sheet_plot();

  char *FetchCellText(int row, int col, Boolean useValue=True,
		      Boolean isCellOp=True);
  Boolean StoreCellText(int row, int col, const char *text,
			Boolean isCellOp=True, SHUndoEvent* undo=NULL);
  void FetchCellStyle(int row, int col, SHStyleData *style);
  void set_model (plot_model *);
  void resync_size();
  void updateView();  //redraw cached infromation
};


class character_plot
{
protected:
  plot_model *model;
  Widget text_widget;
  int text_grid;
  XmTextPosition virtual_pos;

public:
  character_plot();
  ~character_plot();
  void set_model (plot_model *);
  void set_widget ( Widget );

  void MakeTextPlot(); // send the text plot out to the text widget
  void set_line_display ( int ); // control display of lines (grid pattern)
  int get_line_display ();  // get display of lines
  XmTextPosition get_vpos();
  void clear_text();
  void plot_string ( const char *string ); // 2-12-94 VG
  void updateView(); //redraw cached infromation
};



// The XPoint structure contains:  typedef struct { short x, y; } XPoint;
class plot_pixmap
{
protected:
  Pixmap plotter_pixmap; // pixmap
  int r_width;           // real width of alloced pixmap
  int r_height;          // real height of alloced pixmap
  int pel_size;          // assuming square pels, how wide/tall it is.
  int v_width;           // width of virtual area when pel > 1
  int v_height;          // height of  virtual area when pel > 1
  XPoint current;        // current select point in real pixels
  XPoint anchor;         // anchor point for area select, in real pixels
  int line_flag;         // should there be lines?

public:
  plot_pixmap ();
  virtual ~plot_pixmap();

  // real pixmap ops
  Pixmap pixmap(); // returns pixmap
  int width(); //returns real width
  int height(); //returns real height
  int resize ( int width, int height ); // real size request, returns success
  void clear ( int color ); // assumes gcm colormap

  // virtualized pixmap ops
  int get_vwidth();   // get width in pels
  int get_vheight();  // get height in pels
  int get_pel(); // returns the width (or height) of a pel
  void set_pel ( int ); // sets the size of a pel.
  int row_r2v ( int ); // convert pixel value to a pel coordinate.
  int col_r2v ( int ); // convert pixel value to a pel coord.
  int row_v2r ( int ); // convert virtual row to real pixel.
  int col_v2r ( int ); // convert virtual col to real pixel.
  int set_value ( int v_x, int v_y, int color ); // plot a virtual point, returns success
  int set_current ( int, int ); // sets the current point
  void clear_current(); // resets the current XPoint to ?
  void make_lines();    // creates grid line overlay
  void render_data ( plot_model * ); // render a plot from the data container
  void set_lines( int );
};


// major plot areas
#define S_TITLE          0  // plot title, one string autogened, one from the object
#define S_VARIANCE       1  // X,Y variance reports ( may do tracking params )
#define S_LEGEND         2  // legend for the plot
#define S_PLOT           3  // shmoo-town
#define NUM_S_AREAS      4

// x_keypoints[] for the plot floorplan
#define KX_YTITLE   0  // y axis title - may hold 1 string or none
#define KX_YLABEL   1  // y axis labels - calc largest label width?
#define KX_Y2LABEL  2  // fcm y2 labels - for 1st fail count
#define KX_YTIC     3  // y axis tic marks and plot bound line
#define KX_PLOT     4  // where the left edge of the plot is
#define KX_EPLOT    5  // right edge of the plot
#define KX_YTIC2    6  // right tics
#define KX_Y2LABEL2 7  // fcm y22 labels - for last fail count
#define KX_END      8

// y_keypoints[] for the plot floorplan
#define KY_PLOT    0  // plot top
#define KY_XTIC    1  // x axis tic marks and plot bound line and plot bottom
#define KY_XLABEL  2  // x axis labels - calc largest label width?
#define KY_XTITLE  3  // x axis title - may hold 1 string or none
#define KY_END     4

// the plot
class shmooze
{
protected :
  plot_model *model;         // pointer to a database
  Widget sb1;                // the widget at the side.
  Widget sb2;                // the widget at the bottom.
  Widget iwidget;            // where the drawing lives
  Pixmap blaster_pixmap;     // double buffer pixmap
  int buffer;                // enable double buffering ( on by default )
  int pw, ph;                // known size of the iwidget window
  int vis_rows, vis_cols;    // how many steps are visible - scrolling indicator
  signed int scr_x, scr_y;         // scroll values
  int wpid, wprow, wpcol, wpcount;   // plot loader work proc id, phased loading variables
  XRectangle floorplan[NUM_S_AREAS]; // rectangles where things live
  int x_keypoints[KX_END];   // key values on the x axis
  int y_keypoints[KY_END];   // key values on the y axis
  plot_pixmap plotpixmap;    // object that contains the visualized plot data
  int view_title, view_variances, view_legend, view_lines; // viewables
  int bigger;   // user controlled option to make the plot "bigger" (or smaller)
  int master_dim0_orient, master_dim1_orient; // x,y axis orientation
  int can_plot;  // value to gate the drawing of the plot based on size constraints

public :
  shmooze();
  virtual ~shmooze();
  void RedrawAll();
  void set_widgets ( Widget, Widget, Widget );
  Widget get_sb1();
  Widget get_sb2();
  static void scroll_horiz( Widget, XtPointer, XmScrollBarCallbackStruct * );
  static void scroll_vert( Widget, XtPointer, XmScrollBarCallbackStruct * );
  static void x_events ( Widget, XtPointer, XEvent * );  // x event handler
  void fix_sbs ();
  void set_start_x ( int );
  void set_start_y ( int );
  void set_model (plot_model *);
  void window_resize ( int, int );
  void set_can_plot ( int );
  int get_can_plot();


  int new_floorplan ( int dwidth = 0, int dheight = 0 ); // calculate space required
  void set_title_display ( int );  // control display and position of the titles
  void set_variance_display ( int );  // control display and position of the variances
  void set_legend_display ( int ); // control display and position of the legend
  void set_line_display ( int ); // control display and position of the lines
  int get_title_display (); // get display and position of the titles
  int get_variance_display ();  // get display and position of the variances
  int get_legend_display ();  // get display and position of the legend
  int get_line_display ();  // get display of lines
  int mouse_in_plot ( int, int );  // did we click in the plot
  int select_point ( int, int );  // get real data point in plot

  void load_object (); // start the load processing

  int get_vis_rows(); // how many row steps are visible
  int get_vis_cols(); // how many col steps are visible

  void inc_bigger(); // the user controlled "bigger" interface.
  void dec_bigger();
  void reset_bigger();

  void updateView(); //redraw cached infromation

};






#endif
