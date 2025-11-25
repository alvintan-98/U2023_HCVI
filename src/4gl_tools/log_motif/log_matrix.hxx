////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//       Confidential and Proprietary.  Copyright (C) 1994 by LTX/Trillium,       //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//  LTX/Trillium reserves all rights, title and interest with respect to copying, //
//  modification or the distribution of such software programs and associated     //
//  documentation.                                                                //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////

#ifndef _log_matrix_hxx_
#define _log_matrix_hxx_

#include <stdio.h>
#include <stdlib.h>

#ifndef _XtIntrinsic_h
#include <X11/Intrinsic.h>
#endif

#ifndef _matrix_frame_hxx_
#include <matrix_frame.hxx>
#include "include/motif_common.hxx"
#endif

#ifndef DEVICE_HXX
#endif

#ifndef PINGROUPEXPR_HXX
#endif

#ifndef EV_LOGCOMPOSITE_HXX
#endif

#ifndef LOG_OBJECT_HXX
#include "Log.hxx"
#endif

#include <evm_multimenu.hxx>
#include <X11/cursorfont.h>
#include <ev_motif_common.hxx>
#include <Xm/ScrollBar.h>
#include <Xm/AtomMgr.h>
#include <X11/Xlib.h>
#include <Xm/Xm.h>
#include <spreadsheet.hxx>

#define LOGBGO_ID 232
#define SELECT_COLOR BGO_19
#define RO_COLOR BGO_20

class lbgo : public bgo_frame
{
   private :
      char toggle_behave;
      char toggle_set;
   public :
      lbgo( COORD *system, Gcm *GCm );
     ~lbgo() { };
      void display ( int x_entry, int y_entry );   // display actual object
      void resetSafe();
      void set_toggle_behavior(); // 2-23-94 VG
      void set_toggle_toggle();

      void set_toggle_state ( char value );
      int get_toggle_state();

};

#define COL_NUMBER -1
#define COL_DSTART 0
#define ROW_TITLE1 -1
#define ROW_TITLE2 -1
#define ROW_DSTART 0

#define USER_HEIGHT 27
#define NO_OBJECT_ROWS 20
#define SELECT_NOWHERE -2

class log_frame : public matrix_frame  // 1-15-93 VG, Go Raiders, Niners!
{
  protected :

     Widget commandLine;        // id of command line widget
     Widget vScroll;            // id of vertical scrollbar widget
     Widget hScroll;            // id of horizontal scrollbar widget
     Widget dArea;              // id of drawing area widget
     EVO_Log *holder;           // data source
     evm_multimenu *log_control; // 1-15-93 VG
     int local_site;

     int *plot_x, *plot_y;   // data source index arrays
     int x_len, y_len;       // length of buffers
     int plot_dir;           // rows are x = True, rows are y = False

  public :
     log_frame ( Gcm *lgcm=NULL, Widget da=NULL, Widget vsb=NULL, Widget hsb=NULL, Widget cmd=NULL );
     ~log_frame();  // destructor
     Widget getVsb() { return vScroll; }
     Widget getHsb() { return hScroll; }
     Widget getDa()  { return dArea; }
     Widget getCmd() { return commandLine; }
     void clearWindow();
     void setWindowExtents ( int width, int height, int update_on_shrink = True );
     void simpleConnect();
     bgo_frame* userCreateBgo();
     const char *get_string( int row, int col, int sub , int site );
     void set_string( int row, int col, char *str, int sub = 0 );
     int get_cell_color ( int row, int col );
     double get_data(  int row, int col, int *status );  // for graphs 3-1-94 VG

     EVO_Log *get_log() { return (holder); } // for graphs 3-1-94 VG
     void set_log ( EVO_Log *log_holder = NULL ); // 1-15-94 VG
     void reset_log ();
     void update_scrollbars();
     Gcm *get_gcm();

     static void log_events ( Widget dav, XtPointer lframe, XEvent *event );  // event handler
     static void scroll_sh_horz(Widget sbh, XtPointer lframe, XmScrollBarCallbackStruct *acs );
     static void scroll_sh_vert(Widget sbv, XtPointer lframe, XmScrollBarCallbackStruct *acs );

     void set_row_enable ( int row, int value ); // 1-15-94 VG
     int  get_row_enable ( int row );
     void set_col_enable ( int col, int value );
     int  get_col_enable ( int col );
     void set_plot_dir ( int value );
     int  get_plot_dir ();
     void gen_plot_data ();

     void set_site_num ( int xsite ){  local_site = xsite; }
     int get_site_number () { return ( local_site ); }
};


#define HDATA_OFFSET 4


// reimplememtation of histogram 6-3-05 VG
// base on bin graph display...
class graph_sheet : public SpreadsheetInterface
{
protected :
  char_list *titles;
  char_list *labels;
  int *bucket_counts;
  double max_count;
  int max_bucket;
  int num_buckets;

public :
  graph_sheet();
  ~graph_sheet();
  Boolean StoreCellText(int, int, const char*, char, SHUndoEvent* );
  char *FetchCellText (int row, int col, Boolean useValue, Boolean isCellOp );
  void FetchCellStyle( int row, int col, SHStyleData *style);
  void DrawCell(int row, int col ); // thing that draws graphics in a cell
  void resync_size();
  void init_sheet();


  void set_num_buckets( int );
  int save_plot ( char * );

};

#endif

