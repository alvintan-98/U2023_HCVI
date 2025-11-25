//
// Copyright (C) Trillium A Division of LTX 1998
//               ALL RIGHTS RESERVED
//
// Author: Val Greene
// Module: Segment.cxx
// Created: Sep 02, 1998
// Description:
//
#include <Segment.hxx>
#include <Xm/Label.h>
#include <Xm/TextF.h>
#include <motif_common.hxx>
#include <Xm/ScrollBar.h>
#include <Xm/AtomMgr.h>
#include <stdlib.h>
#include <X11/Xlib.h>
#include <stdio.h>
#include <Xm/Xm.h>


headsUpDisplay::headsUpDisplay() :
  xloc(-1),
  yloc(-1),
  io(-1),
  fails(-1),
  scale_factor(0),
  addrpercell(0),
  zoom_w(NULL),
  combo_w(NULL),
  DataSource(NULL),
  is_changed(0),
  xmax(0),
  ymax(0),
  xorig(0),
  yorig(0),
  zorig(0),
  is_physical_display(BT_DISPLAY_IO)
{
}

headsUpDisplay::~headsUpDisplay()
{
  DataSource = NULL;
}

void headsUpDisplay::set_origin_x (  int value ) { xorig = value; } 
void headsUpDisplay::set_origin_y ( int value ) { yorig = value; }  
int headsUpDisplay::get_origin_x () { return xorig; }
int headsUpDisplay::get_origin_y (){ return yorig; }
void headsUpDisplay::clear_origin() { xorig = 0; yorig = 0; zorig = 0;}
void headsUpDisplay::set_physical_display() { is_physical_display = BT_DISPLAY_PHYSICAL; output_combo(); }
void headsUpDisplay::set_io_display() { is_physical_display = BT_DISPLAY_IO; output_combo(); } // 113145 05-09-2007 MEM
void headsUpDisplay::set_logical_display() { is_physical_display = BT_DISPLAY_LOGICAL; output_combo(); }
void headsUpDisplay::output_combo() // note X & Y are reversed, do we know why?
{
    // 113145 05-09-2007 MEM reorganized so that IO can update the string the way it should vs logical or physical
    // before this SPR, the IO didn't update the string and users would get confused.
  char xbuff[256];
  switch ( is_physical_display)
  {
      case BT_DISPLAY_PHYSICAL: // set_physical_display
        sprintf ( xbuff, "R:%04d C:%04d fails:%d bitspercell:%d max:%dx%d",
    	      yloc-yorig, xloc-xorig, fails, addrpercell*addrpercell,
    	      xmax, ymax);          
        break;
      case BT_DISPLAY_IO: //set_io_display
          // don't show the x & y
          if(zloc >= 0 )
          {
              sprintf ( xbuff, "io:%04d z:%04d bitspercell:%d max:%dx%d",
                    io_converted, zloc-zorig, addrpercell*addrpercell,
                    xmax, ymax);
          }
          else 
          {
              // there is no z to print
              sprintf ( xbuff, "io:%04d bitspercell:%d max:%dx%d",
                     io_converted, addrpercell*addrpercell,
                     xmax, ymax);
          }
           break;
      default: // set_logical_display
          if(zloc >= 0 )
          {
              sprintf ( xbuff, "io:%04d x:%04d y:%04d z:%04d fails:%d bitspercell:%d max:%dx%d",
                    io_converted, yloc-yorig, xloc-xorig, zloc-zorig, fails, addrpercell*addrpercell,
                    xmax, ymax);
          }
          else
          {
              // there is no z to print
              sprintf ( xbuff, "io:%04d x:%04d y:%04d fails:%d bitspercell:%d max:%dx%d",
                     io_converted, yloc-yorig, xloc-xorig, fails, addrpercell*addrpercell,
                     xmax, ymax);
          }
          break;
  }

  XmTextFieldSetString( combo_w, xbuff ); 
}

void headsUpDisplay::output_zoom()
{
  char xbuff[20];
  sprintf ( xbuff, "%dX", scale_factor );
  change_motif_label ( zoom_w, xbuff );
}

void headsUpDisplay::set_widgets ( Widget zoom, Widget hudcombo )
{
  zoom_w = zoom;
  combo_w =  hudcombo;
}

void headsUpDisplay::set_cache ( ev_BitMapCache *bmc )
{
  DataSource = bmc;
  if ( DataSource )
    {
      // get initial stats
      set_zoom( DataSource->GetDensity () );
      set_addr( DataSource->GetAddrPerCell() );
      is_changed = 1; 
    }
}

void headsUpDisplay::one_2_one()
{
  if ( DataSource )
    {
      if ( DataSource->SetZoomLevel (0) )
	{
	  set_zoom( DataSource->GetDensity () );
	  set_addr( DataSource->GetAddrPerCell() );
	  output_combo();
	  is_changed = 1; 
	}
    }
}

void headsUpDisplay::fits( int cell_size ) // find a zoom level that fits
{                           // all in a 64x64 square
  if ( DataSource )
    {
      ev_BitMapDataCache *bmc = NULL;
      int current_zoom = DataSource->GetDensity (); 
      int zoom = 0;
      for ( zoom=0; zoom<15; zoom++)
	{
	  DataSource->SetZoomLevel (zoom);
	  bmc = DataSource->GetDataCache(0); // get the 1st databit's cache
	  if ( bmc )
	    if ( ( bmc->GetRowSize() <= cell_size )
		 && ( bmc->GetColSize() <= cell_size ))
	      break;
	}
      if ( zoom != current_zoom )
	{
	  DataSource->SetZoomLevel (0);
	  if ( DataSource->SetZoomLevel (zoom) )
	    {
	      set_zoom( DataSource->GetDensity () );
	      set_addr( DataSource->GetAddrPerCell() );
	      output_combo();
	      is_changed = 1; 
	    }
	}
      else
	DataSource->SetZoomLevel (current_zoom); // restore old zoom state    }
    }
}

void headsUpDisplay::zoom_in()
{
  if ( DataSource )
    {
      if ( DataSource->IncZoomLevel() )
	{
	  set_zoom( DataSource->GetDensity () );
	  set_addr( DataSource->GetAddrPerCell() );
	  output_combo();
	  is_changed = 1; 
	}
    }
}

void headsUpDisplay::zoom_out()
{
  if ( DataSource )
    {
      if (  DataSource->DecZoomLevel() )
	{
	  set_zoom( DataSource->GetDensity () );
	  set_addr( DataSource->GetAddrPerCell() );
	  output_combo();
	  is_changed = 1; 
	}
    }
}

void headsUpDisplay::set_zoom ( int value )
{
  scale_factor = value;
  output_zoom();
}

void headsUpDisplay::set_addr ( int value )
{
  addrpercell = value;
}

void headsUpDisplay::set_io( int value, int converted )
{
  if ( io != value || io_converted != converted)
    {
      io = value;
      io_converted = converted;
      output_combo();
    }

}

void headsUpDisplay::set_x( int value )
{
  if ( value < 0 ) value = 0;
  if ( xloc != value )
    {
      xloc = value;
      output_combo();
    }
}

void headsUpDisplay::set_y( int value )
{
  if ( value < 0 ) value = 0;
  if ( yloc != value )
    {
      yloc = value;
      output_combo();
    }
}

void headsUpDisplay::set_xmax( int value )
{
  if ( value < 0 ) value = 0;
  if ( xmax != value )
    {
      xmax= value;
      output_combo();
    }
}

void headsUpDisplay::set_ymax( int value )
{
  if ( value < 0 ) value = 0;
  if ( ymax != value )
    {
      ymax = value;
      output_combo();
    }
}

void headsUpDisplay::set_fails( int value )
{
  if ( value < 0 ) value = 0;
  if ( fails != value )
    {
      fails = value;
      output_combo();
    }
}
void headsUpDisplay::set_z(int z) 
{
    if(zloc != z)
    {
        zloc = z;
        output_combo();
    }
}

void headsUpDisplay::set_zmax(int z) 
{
    if(zmax != z)
    {
        zmax = z;
        output_combo();
    }
}


int headsUpDisplay::get_zoom()
{
  return ( scale_factor );
}

int headsUpDisplay::get_addr()
{
  return ( addrpercell );
}

int headsUpDisplay::get_xmax()
{ 
  return ( xmax );
}

int headsUpDisplay::get_ymax()
{
  return ( ymax );
}

int headsUpDisplay::changed()
{
  if ( is_changed == 1 )
    {
      is_changed = 0;
      return (True);
    }
  return (False);
}




// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:
