//
// Copyright (C) Trillium A Division of LTX 2006
//               ALL RIGHTS RESERVED
//
// Author: Val  Greene
// Module: tool_globals.hxx
// Created: Jul 20, 2006
// Description:
//

#ifndef TOOL_GLOBALS_HXX
#define TOOL_GLOBALS_HXX

#include <stdlib.h>
#include <strings.h>
#include <X11/Intrinsic.h>
#include <X11/IntrinsicP.h>
#include <Xm/Xm.h>
#include <tool_frames.hxx>
#include <evm_dashboard.hxx>
#include <motif_common.hxx>

#ifndef EVM_TOOLBAR_HXX
#include <evm_toolbar.hxx>
#endif
#ifndef EVM_FAST_HELP_HXX
#include <evm_fast_help.hxx> 
#endif

#include <toolbars.hxx>

#define XLIMIT 2400 // this sets the width of the displayed GDT panel(SPR115496)
#define YLIMIT 1000  

struct gr_object
{
  int gr_proxy; //proxy graphics 0=line, 1=box.
  int gr_index; // index of the active elem,pix,control
  dc_elem *gr_elem; // pointer for the active element
  dc_picture *gr_pix; // pointer for the active element
  control *gr_control; // pointer for the active element
  int gr_x1, gr_y1; // geometry for interactive controls
  int gr_x2, gr_y2;
  int gr_action; // -1 = off, 0=move, 1=resize_tl, 2=resize_tr, 3=rezise_bl, 4=resize_br 
  char *gr_string; // for text moving
  XFontStruct *gr_font; // for text display
};

struct app_globals
{
  Display* dpy;
  char input_file[1024]; // file to load in.

  Widget gdtbase;  // widgets that are useful
  Widget ceditWidget;
  Widget geditWidget;
  Widget peditWidget;
  
  Pixel evm_color_bg; // predefined x colors
  Pixel evm_color_fg;
  Pixel evm_color1;
  Pixel evm_color2;
  Pixel evm_color3;
  Pixel evm_color4;
  Pixel evm_color5;
  Pixel evm_color_ro;
  Pixel evm_color_uni;
  Pixel evm_color_app;
  Pixel evm_color_err;
  Pixel evm_color_sts;
  Pixel evm_color_select; 
  
  fast_help *fasthelper;     // live objects
  evm_dashboard *idashboard;
  evm_toolbar *toolbarx; // toolbar object
  block_document *blocdoc;
  block_document *palettedoc;
  ceditSheet *cedit;
  geditSheet *gedit;
  peditSheet *pedit;
  evm_tab_manager *tman;

  int editmode; // 0=work, 1=edit
  int lock_h;
  int lock_v; // for drawing lines, locks a dimension
  int snappy; 
  int snap_size;
  int grid_size;
  int set_color;
  int set_family;
  int set_points;
  int set_linewidth;

  dc_elem *active_elem;
  dc_picture *active_pix;
  control *active_control;

  int show_grid;
  int show_graphics;
  int show_components;
  int show_controls;
  int show_tooltips;

  gr_object gr_sel;
  gr_object gr_undo; // single undo
  gr_object gr_redo; // single redo

  
  PointerKeeper <SelEntry> sellist;
};



// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:
#endif

