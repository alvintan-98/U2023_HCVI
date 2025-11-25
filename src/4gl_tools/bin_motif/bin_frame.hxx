////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//       Confidential and Proprietary.  Copyright (C) 1993 by LTX/Trillium,       //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//  LTX/Trillium reserves all rights, title and interest with respect to copying, //
//  modification or the distribution of such software programs and associated     //
//  documentation..                                                                //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
#ifndef _bin_frame_hxx_
#define _bin_frame_hxx_

#include <stdio.h>
#include <stdlib.h>

#include <X11/Intrinsic.h>
#include <Xm/Xm.h>

#include <Xm/Text.h>
#include <Xm/DrawingA.h>
#include <motif_common.hxx>
#include <Xm/ScrollBar.h>
#include <Xm/AtomMgr.h>
#include <X11/Xlib.h>
#include <ev_motif_common.hxx>
#include <evm_multimenu.hxx>
#include "bin_array.hxx"
#include <spreadsheet.hxx>

extern Gcm *gcm; // a graphics context manager

#define SORT_MENU     0
#define MAIN_MENU     1
#define COUNT_MENU    2
#define PF_MENU       3
#define OVERFLOW_MENU 4
#define MAX_MENU      5
#define HWBIN_MENU    6



#define SITECOL_NUMBER       0
#define SITECOL_DISPLAYABLE  1
#define SITECOL_LOADED       2
#define SITECOL_SELECTED     3
#define SITECOL_RESULTS      4
#define SITECOL_SERIALNO     5
#define SITECOL_SBIN         6
#define SITECOL_HBIN         7
#define SITECOL_TESTTIME     8
#define SITECOL_CUMTIME      9
#define SITECOL_NONE         11
#define SITECOL_NUM          10


enum BinColumn
{
   BinColSWNumber,
   BinColSWName,
   BinColCount,
   BinColMax,
   BinColHW,
   BinColPF,
   BinColOverflow,
   BinColComment
};


#define BSHEET_COLS 8

class site_sheet : public SpreadsheetInterface
{
protected :
  bin_array *loco_list;     // 9-27-93 VG
  int column_set[SITECOL_NUM];
  int loaded_site_sensitive;
  int selected_site_sensitive;
  int font_used;
  char_list *cache_result; // LTXun08124 bintool useless when running
  char_list *cache_serial;
  char_list *cache_sb;
  char_list *cache_hb;
  evm_multimenu *menu_control; // 137221

public :

  site_sheet();
  ~site_sheet();
  Boolean StoreCellText(int, int, const char*, char, SHUndoEvent* );
  char *FetchCellText (int row, int col, Boolean useValue, Boolean isCellOp );
  void FetchCellStyle( int row, int col, SHStyleData *style);
  void resync_size();

  evm_multimenu *get_menu();  // return object
  static void menu_one ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *data ); // for sorting columns
  static void menu_two ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *data ); // main operations
  static void menu_three ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *data ); //count column operations

  int row_to_site ( int row_number );
  const char *get_site_result ( int site_number );
  const char *get_site_swbin ( int site_number );
  const char *get_site_hwbin ( int site_number );
  const char *get_site_testtime (  int site_number);
  int get_site_color ( int site_number );
  int get_site_enable ( int site_number );
  int get_site_displayable ( int site_number );

  void set_site_displayable ( int site_number );

  void update_site ( int site_number );  // 10-27-94 VG

  int get_hbin_from_sbin( int swbin_number ); // 11-1-94 VG
  void set_site_enable ( int site_number, int enable_state );  // 11-2-94 VG

  int get_site_loaded ( int site_number ); // 12-15-94 VG
  void set_site_loaded ( int site_number, int enable_state );  // 12-15-94 VG

  const char *get_site_cumtime ( int site_number );  // 2-7-95 VG
  void set_loaded_site_sensitive ( boolean );
  void set_selected_site_sensitive ( boolean );
  int is_loaded_site_sensitive() { return loaded_site_sensitive; }
  int is_selected_site_sensitive() { return selected_site_sensitive; }

  const char *get_site_serialno ( int site_number ); // LTXun00614 add serial number
  void change_font ( int font_to_use = 0 ); // LTXun04355 need LARGE/normal size
  void show_column ( int which_column, int state );

  int get_known_sites();

  void set_bin_array ( bin_array * );
  bin_array *get_bin_array ();

  int get_colwidth ( int );

  void PostBGMenu(int, int, XEvent *); // 137221
  static void main_menu ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *data ); // 137221
  void set_all_site_enable ( int site_number, int enable_state );  // 137221
};

class bin_sheet : public SpreadsheetInterface
{
protected :
   evm_multimenu *menu_control; // 9-21-93 VG
   bin_array *loco_list;     // 9-27-93 VG
   bool has_popped;

public :
  bin_sheet();
  ~bin_sheet();
  Boolean StoreCellText(int, int, const char*, char, SHUndoEvent* );
  char *FetchCellText (int row, int col, Boolean useValue, Boolean isCellOp );
  void FetchCellStyle( int row, int col, SHStyleData *style);
  void EntryCellChange( int row, int col );
  void PostBGMenu(int, int, XEvent *);

  // We can track when to init the scroll position
  bool HasPopped() {return has_popped;}
  void SetHasPopped(bool popped) { has_popped = popped;}

  void resync_size();
  void init_sheet();

  void set_bin_array ( bin_array * );
  bin_array *get_bin_array ();
  void set_bin_map ( EVO_BinMap * );
  EVO_BinMap *get_bin_map();

  void scroll_to_row ( int ); // scroll to softbin number
  int unique_sbin ( int ); // is this soft bin number unique?
  int unique_bname ( const char * ); // is this bin name unique?
  void set_in_progress( int );
  void not_in_progress();

  evm_multimenu *get_menu();  // return object
  static void sort_menu ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *data ); // for sorting columns
  static void main_menu ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *data ); // main operations
  static void max_menu ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *data ); //max count operations
  static void pf_menu ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *data ); // p/f/x
  static void overflow_menu ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *data ); // oflow, bypass
  static void hwbin_menu ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *data ); // hardware bin 3-29-94 VG

};

int sbnum_sort (const void *n1, const void *n2);
int sbname_sort (const void *n1, const void *n2);
int sbcount_sort (const void *n1, const void *n2);


class graph_row
{
protected :
  bin_node *bin_nodex; // pointer to bin_node class in bin_array (bin_cache)
  // this is and should be considered a read-only data source.

  int hb_num;  // when no bin_node is present, it is a hardware bin proxy
  int hb_count;
  int hb_passfail;

public:
  graph_row( bin_node *bnx = NULL );
  ~graph_row();

  void set_sbn ( bin_node * );  // softbin api
  void set_hbn ( int num, int count, int pf ); // hardbin api

  const int get_number(); // softbin or hardbin number
  const int get_count(int);  // softbin or hardbin count
  const char *get_name(); // softbin name
  const int get_color();  // colorize
};


/// bin graph display list, the filtering
/// and the results of filtering
class graph_display : public pointer_base
{
protected :
  int show_type;    // sw or hw bins
  int show_always;  // use always bins
  int show_limit;   // limit trip point
  int show_sort;    // ascend/decend
  double hcountmax, scountmax;     // highest individual bin count
  double totaltested;  // total of all individual bin counts

  bin_array *local_bin_cache; // pointer to bin_array object

  graph_row *alloc_node ();
  void dealloc_node ( int at_index );

public:
  graph_display();
  ~graph_display();

  void Zap(); // removes contents in the list
  void set_bin_cache ( bin_array * ); // pointer to the bin_array

  void set_show_type( int );
  int get_show_type();
  void set_show_limit( int );
  int get_show_limit();
  void set_show_sort( int );

  // softbin display
  void get_all_sbins_list(); // get all sbins from bin_cache
  void filter_sbins_always (); // get list of always display softbins
  void filter_sbins_limit ( int limitpt ); // add sbins that have tripped the limits
  void filter_sbins_direction ( int dir ); // sort sbins ascend/decend

  // hardbin display
  void get_all_hbins_list(); // get all hbins from bin_cache
  void filter_hbins_always (int yesno ); // always show all hbins?
  void filter_hbins_limit ( int limitpt ); // add hbins that have tripped the limits
  void filter_hbins_direction ( int dir ); // sort hbins ascend/decend

  void update();  // conditions have changed, recreate the display list
  void compute_autoscale ( double );
  void set_totaltested ( double );

  double get_countmax();
  double get_totaltested();

};


class graph_sheet : public SpreadsheetInterface
{
protected :
  graph_display *loco_graph; // 12-8-04 VG
  int has_sw_heading; // changed this to mean this is what I'm showing 0 = sw , 1 = hw MEM 129716 06/15/2010

public :

  graph_sheet();
  ~graph_sheet();
  Boolean StoreCellText(int, int, const char*, char, SHUndoEvent* );
  char *FetchCellText (int row, int col, Boolean useValue, Boolean isCellOp );
  void FetchCellStyle( int row, int col, SHStyleData *style);
  void DrawCell(int row, int col ); // thing that draws graphics in a cell
  void resync_size(bool needs_heading_reload = false);
  void init_sheet();
  void set_graph ( graph_display * );
  double get_countmax ();
  double get_totaltested ();
};


#endif

