//
// Copyright (C) Trillium A Division of LTX 1998
//               ALL RIGHTS RESERVED
//
// Author: Val Greene
// Module: Segment.hxx
// Created: Sep 02, 1998
// Description: This class takes care of the scale factor
// for both the IO and XYD displays, it also displays the
// current io/location/fails.  

#ifndef SEGMENT_HXX
#define SEGMENT_HXX

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <X11/X.h>
#include <X11/Xlib.h>
#include <Xm/Xm.h>

#include <MemoryBitMap.hxx>

#define BT_DISPLAY_IO 0
#define BT_DISPLAY_LOGICAL 1
#define BT_DISPLAY_PHYSICAL 2

class headsUpDisplay
{
public:
  
  headsUpDisplay();
  ~headsUpDisplay();
  void set_widgets ( Widget zoom, Widget hudcombo );
  void set_cache (  ev_BitMapCache *bmc ); 
  void zoom_in();
  void zoom_out();
  void one_2_one();
  void fits( int cell_size );
  void set_zoom ( int value );
  void set_addr ( int value );
  void set_io( int value, int converted );
  void set_x( int value );
  void set_y( int value );
  void set_fails( int value );
  void set_xmax( int value );
  void set_ymax( int value );
  void set_physical_display();
  void set_logical_display();
  void set_io_display();
  int is_physical();
  int get_zoom();
  int get_addr();
  int get_io();
  int get_x();
  int get_y();
  int get_fails();
  int changed();
  int get_xmax();
  int get_ymax();
  void set_origin_x ( int );
  void set_origin_y ( int );

  int get_origin_x ();
  int get_origin_y ();
  void clear_origin();

  int get_z() {return zloc;}
  int get_zmax() {return zmax;}

  void set_z(int z);
  void set_zmax(int z);

private:
  int xloc;
  int yloc;
  int xorig;
  int yorig;
  int io;
  int io_converted;
  int fails;
  int scale_factor;
  int addrpercell;
  int is_changed;
  int is_physical_display; // 1-15-01 VG
  int xmax, ymax;
  Widget zoom_w; // output ui mechs
  Widget combo_w;
  ev_BitMapCache *DataSource; // which bitmap


  int zloc, zmax, zorig;
  void output_combo();
  void output_zoom();

};



// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:
#endif

