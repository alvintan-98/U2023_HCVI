//
// Copyright (C) Trillium A Division of LTX 1998
//               ALL RIGHTS RESERVED
//
// Author: Val Greene
// Module: TopMap.hxx
// Created: Aug 31, 1998
// Description:
//   main locator display in the bitmaptool
//

#ifndef TOPMAP_HXX
#define TOPMAP_HXX

#define GO_NODIR       0
#define GO_NORTH       1  
#define GO_NORTHEAST   9   
#define GO_NORTHWEST   5   
#define GO_SOUTH       2
#define GO_SOUTHEAST   10   
#define GO_SOUTHWEST   6   
#define GO_EAST        8
#define GO_WEST        4

#define GO_PAGEUP      17
#define GO_PAGEDOWN    18
#define GO_PAGELEFT    19
#define GO_PAGERIGHT   20
#define GO_HOME        21
#define GO_END         22


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <X11/X.h>
#include <X11/Xlib.h>
#include <Xm/Xm.h>
#include <tool_frames.hxx>
#include <X11/StringDefs.h>
#include <X11/keysym.h>

class rect_sav // for global bitmap outlines 2/6/01 VG
{
protected :
  int itlr, itlc, ibrr, ibrc;
public:
  rect_sav() { itlr=0; itlc=0; ibrr =0; ibrc=0; }
  ~rect_sav() { itlr=0; itlc=0; ibrr =0; ibrc=0; }
  void set ( int tlr, int tlc, int brr, int brc )  { itlr=tlr; ibrr=brr; itlc=tlc; ibrc=brc; }
  int get_tlr() { return itlr; }
  int get_tlc() { return itlc; }
  int get_brr() { return ibrr; }
  int get_brc() { return ibrc; }
};

class topcell // a rectangle in the bitmap display
{
public:
  topcell() { xcolor=0; xdirty=True; }
  ~topcell() { xcolor=0; xdirty=True; }
  void color ( int value ) { if ( value != xcolor ) { xcolor=value; xdirty=True; } }
  void dirty ( int value ) { xdirty=value; }
  int get_color() { return xcolor; }
private:
  int xcolor, xdirty;
};

class topmap // the main bitmap display
{
protected:
  Gcm *Gcmo;  // gcm for colors
  Widget wid;
  Window win; // thw window to do it to.
  bulk_lines *graphics2;  // "compiled" X data structs to blast out
  char_pointer_xyc *text2;  // generic text
  ev_BitMapCache *DataSource; // which bitmap
  headsUpDisplay *ihud;
  int active;     // using it?
  int count_cols; // number of cells across
  int count_rows; // number of cells down
  int gfx_col_offset; // identifies where the segment graphics start
  int gfx_row_offset;
  int io_number, density, addrs; // which io
  int num_cells;  // size of cache
  int num_rectz; // size of list
  int row_lines, col_lines;
  signed int idrag_row, idrag_col; // drag it out
  signed int isrt_row, isrt_col;   // scroll location in io
  rect_sav *rectz;  // global bm outlines
  topcell *cells; // rectangular cache of colors
  int gbmlines; // show outlines for globalbitmaps
  unsigned int icell_height; // cell size in pixels
  unsigned int icell_width; // cell size in pixels
  unsigned int window_pixel_height; // in pixels
  unsigned int window_pixel_width;  // in pixels
  virtual void build_cells(); // create cells cache
  virtual void dirty_cells(); // mark all calls as dirty
  legend_gfx *ilegend;  // legend display pointer;
  
public:
  topmap ( Widget widget, Gcm *gcmx );
  virtual ~topmap();
  virtual int total_rows() { return count_rows; }
  virtual int total_cols() { return count_cols; }
  virtual int total_cells() { return num_cells; }
  virtual int cell_width() { return icell_width; }
  virtual int cell_height() { return icell_height; }
  virtual unsigned int window_width() { return window_pixel_width; }
  virtual unsigned int window_height() { return window_pixel_height; }
  virtual topcell *get_cell ( int num );
  virtual void set_num_blocks( int rows, int cols );
  virtual int get_io_number();
  virtual int get_active() { return (active); } 
  virtual void set_active ( int value ) { active = value; } 
  virtual void set_display ( Window value, Gcm *gcm );
  virtual void change_window_size ( unsigned int width, unsigned int height );
  virtual void set_hud ( headsUpDisplay* trackx );
  virtual headsUpDisplay* get_hud();
  virtual legend_gfx *get_legend () { return ilegend; }
  virtual void set_legend (legend_gfx *le ) { ilegend = le; }
  virtual void recompute_geometry(); // make view adjustments for window size changes.
  virtual void clear_window();
  virtual void render();
  virtual void draw_list();
  virtual void layout();
  virtual void DebugDump();
  virtual void setDataSource ( ev_BitMapCache *datasource, int io_selected ); 
  virtual ev_BitMapCache *getDataSource (); // and it will even let you have it back!
  virtual void mouse_locale( int xpixel, int ypixel );
  virtual void do_scroll ( int directive );
  virtual void bigger();
  virtual void smaller();
  virtual void set_cell ( int row, int col, int value );
  virtual int get_density();
  virtual int get_addrs();
  virtual int what_screen_row( int pixel );
  virtual int what_screen_col( int pixel );
  virtual void one_to_one();
  virtual void best_fit();
  virtual void set_rowcol ( int row, int col );
  virtual void set_istart ( int row, int col );
  virtual void mouse_press( int xpixel, int ypixel, int button );
  virtual void mouse_double( int xpixel, int ypixel, int button );
  virtual void mouse_release( int xpixel, int ypixel );
  virtual void set_row_lines ( int nlines );
  virtual void set_col_lines ( int nlines );
  virtual int get_row_lines();
  virtual int get_col_lines();
  virtual void set_logical(); // 11-21-00 VG
  virtual void set_physical();
  virtual void alloc_rects ( int number ); // 2-6-01 VG
  virtual void zap_rects();
  virtual void set_rect  ( int number, int tlr, int tlc, int brr, int brc );
  virtual int plot_line ( int rtlr, int rtlc, int rbrr, int brc, int *lx1, int *ly1, int *lx2, int *ly2 );
  static void x_events ( Widget, XtPointer, XEvent * ); // x event handler
  virtual void set_gbmline ( int value );
  virtual int get_gbmline();
};

class xstamp : public topmap
{
protected:
  int zoom_level;
public:
  xstamp( Widget xwidget, Gcm *xgcmx );
  ~xstamp();
  Gcm* get_gcm() { return Gcmo; }
  static void x_events ( Widget, XtPointer, XEvent * ); // x event handler
  void render();
  void draw_list();
  void DebugDump();
  void set_optimum_size();  // best fit w/o the hud pointer
  void mouse_locale( int xpixel, int ypixel );
  void mouse_press( int xpixel, int ypixel, int button );
  void mouse_double( int xpixel, int ypixel, int button );
  void mouse_release( int xpixel, int ypixel );
};

// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:
#endif

