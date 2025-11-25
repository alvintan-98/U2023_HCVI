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
// Copyright (C) Trillium A Division of LTX 1998
// Author: Val Greene
// Created: 2-5-98

#ifndef TOOL_FRAMES_HXX
#define TOOL_FRAMES_HXX

#include <stdio.h>

#ifndef __stdlib_h
#include <stdlib.h>
#endif

#ifndef __string_h
#include <string.h>
#endif

#ifndef _strings_h
#include <strings.h>
#endif

#ifndef __math_h
#include <math.h>
#endif

#ifndef _Xm_h
#include <Xm/Xm.h>
#endif

#ifndef _XmText_h
#include <Xm/Text.h>
#endif
#include <X11/Xlib.h>
#include <X11/keysym.h>

#define CONTAINS_NO_Z_AXIS -1

#define MAX_LEGENDS 11
#define LEGEND_STRLEN 32
#define FAIL_COLOR_START 11

#define LEGEND_MODE_PASSFAIL    1
#define LEGEND_MODE_FAILVALUE   2
#define LEGEND_MODE_FAILPERCENT 3

#include <matrix_frame.hxx>
#include "include/motif_common.hxx"
#include <Segment.hxx>
#include <graphic_prims.hxx>
#ifndef EVM_MULTIMENU_HXX
#include <evm_multimenu.hxx>
#endif

class graphics_base // base class for little graphics areas
{
private:
protected:
  Window gb_window; // thw window to do it to.
  Gcm *Gcmo; // gcm for colors.
  char_pointer_xyc *texts;
  bulk_lines *graphics;
  unsigned int gb_width, gb_height;
public:
  graphics_base() : texts (NULL), graphics( NULL),
    Gcmo (NULL), gb_window (0),
    gb_width(0), gb_height(0) { }
  virtual ~graphics_base() { Gcmo = NULL; gb_window = 0; }
  virtual void set_display ( Window value, Gcm *gcm );
  virtual void set_window ( int wdt, int hgt ) { gb_width=wdt; gb_height=hgt; }
  virtual void draw_list();
  virtual void clear_window();
  virtual int get_window () { return gb_window; }
  virtual int get_width() { return gb_width; }
  virtual int get_height() { return gb_height; }
  virtual Gcm *get_gcm() { return Gcmo; }
};


class legend_gfx : public graphics_base
{
private:
  int mode_number;  // what its doing now...
  int num_legends;  // how many
  int colors[MAX_LEGENDS];   // color for block
  char legend_str[MAX_LEGENDS][LEGEND_STRLEN];  // str for block
  int h_bins, h_binsize; // on the fly reprog.
  int last_fail_max; // what was the last valus sent in as max


 public :
  legend_gfx ( Widget parent );
  ~legend_gfx();
  void set_mode ( int number );
  int get_mode();
  void set_num ( int num );
  void set_legend( int number, int color, const char *str );
  int get_num();
  int get_color ( int number );
  const char* get_str ( int number );
  void clear();
  void set_window ( int wdt, int hgt );
  static void x_events ( Widget, XtPointer, XEvent * );

  void build_histogram ( int num_elements );
  int setup_histogram ( int max_fails );
  int value_to_bucket ( int value );
  int get_histo_size (); // for render function
  int get_histo_num (); // for render function
  int percent_to_bucket ( int value, int max_size );
};

class iobgo : public bgo_frame  // 10-27-94 VG
{
public :
  iobgo( COORD *system, Gcm *GCm );
  ~iobgo();
  void resetSafe();
  void display ( int x_entry, int y_entry );   // display actual object
private :
};

class top_frame : public matrix_frame
{
protected :
  Widget message;          // id of message line widget
  Widget vScroll;          // id of vertical scrollbar widget
  Widget hScroll;          // id of horizontal scrollbar widget
  Widget dArea;            // id of drawing area widget
  ev_BitMapCache *DataSource; // your pointer, cast this to whatever, if you want
  headsUpDisplay *ihud; // heads up display pointer
  legend_gfx *ilegend;  // legend display pointer;
  int active;
  int zoom_level; // 2-23-01 VG
  int *cell_values, num_cells; // cache of cell values

public :
  top_frame ( Gcm *lgcm, Widget da, Widget vsb, Widget hsb );  // constructor
  ~top_frame();  // destructor, dump data, pointers you've allocated.
  bgo_frame* userCreateBgo();   // for "internal" use, if you need a different looking cell. and we do.
  Widget getVsb() { return vScroll; } // these things are needed for user requested
  Widget getHsb() { return hScroll; } // geometry related changes, such as resizing
  Widget getDa() { return dArea; }    // the tool...
  Gcm *get_gcm() { return (local_gcm); }
  iCOORD *get_coord() { return (local_coord); }
  legend_gfx *get_legend () { return ilegend; }
  void set_legend (legend_gfx *le ) { ilegend = le; }
  static void scroll_vert( Widget, XtPointer, XmScrollBarCallbackStruct * ); // scroll event handler
  static void scroll_horz( Widget, XtPointer, XmScrollBarCallbackStruct * ); // scroll event handler
  static void x_events ( Widget , XtPointer, XEvent * ); // x event handler
  void setDataSource ( ev_BitMapCache *datasource );
  ev_BitMapCache *getDataSource (); // and it will even let you have it back!
  void simpleConnect();
  const char *get_string( int row, int col );
  int get_converted_io(int row, int col ); // 113145 05-09-2007 MEM
  int get_z(int row, int col ); // 113145 05-09-2007 MEM
  void resync_size();
  void bigger();
  void smaller();
  int get_active() { return (active); }
  void set_active ( int value ) { active = value; }
  void draw_list();
  void set_hud( headsUpDisplay *nhud );
  headsUpDisplay *get_hud();
  void mouse_locale ( int xxpix, int yypix );
  void set_optimum_size();  // best fit for highest zoom factor 2-23-01 VG
  void grow_cells( int num ); // 2-26-01 VG
  void set_cell_value ( int cell_num, int value );
  int get_cell_value( int cell_num );
};


class gbitmap_frame : public matrix_frame  // 10-19-98 VG
{
protected:
  Widget cmd;                // id of command line widget
  Widget vScroll;            // id of vertical scrollbar widget
  Widget hScroll;            // id of horizontal scrollbar widget
  Widget dArea;              // id of drawing area widget
  EV_BitMapContainer *DataSource;  // source o'data
  evm_multimenu *menu_control;  // 9-21-93 VG
public:
  gbitmap_frame( Gcm *lgcm, Widget da, Widget vsb, Widget hsb, Widget xcmd );  // constructor
  ~gbitmap_frame ();  // destructor, dump data, pointers you've allocated.
  bgo_frame* userCreateBgo();   // for "internal" use, if you need a different looking cell.
  Widget getVsb() { return vScroll; }       // these things are needed for user requested
  Widget getHsb() { return hScroll; }       // geometry related changes, such as resizing
  Widget getDa()  { return dArea; }         // the tool...
  Widget getCmd() { return cmd; }   // you wont need to edit these.
  Gcm *get_gcm() { return (local_gcm); }
  bgo_frame* get_frame_bgo( int row, int col ); // get a bgo in the frame
  iCOORD *get_coord() { return (local_coord); }
  static void scroll_vert( Widget, XtPointer, XmScrollBarCallbackStruct * ); // scroll event handler
  static void scroll_horz( Widget, XtPointer, XmScrollBarCallbackStruct * ); // scroll event handler
  static void x_events ( Widget , XtPointer, XEvent * );  // x event handler
  static void command_exec( Widget cmd_text, XtPointer client, XmAnyCallbackStruct * );
  void simpleConnect();
  const char *get_string( int row, int col );
  void set_string ( int row, int col, const char* str );
  void resync_size();
  void DropSiteUpdate ( int xpos, int ypos, int modifier_key );
  void set_object ( EV_BitMapContainer *obj );
  EV_BitMapContainer* get_object();

  evm_multimenu *get_menu();  // return menu object
  void init_menus(); // initialize the multimenu for the different columns
  static void menu_1 ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *data );
  static void menu_2 ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *data );
  static void menu_3 ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *data );
  static void menu_4 ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *data );

};


#endif
