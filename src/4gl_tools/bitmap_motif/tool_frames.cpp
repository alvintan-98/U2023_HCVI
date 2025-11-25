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
// Copyright (C) LTX 1998
// Author: Val Greene

#ifndef TOOL_FRAMES_HXX
#include <tool_frames.hxx>
#endif

#define YSIZE 26
#define BSIZE 18
#define NUM_EXTRA_ROWS 22
static char paste_buffer[4096];
Widget xbmFinder = NULL;

#include <ev_motif_common.hxx>
#include <globalWid.hxx>

void drive_display ( ev_BitMapCache *, int ); // in callbacks.cxx
extern gbitmap_frame *gbFrame;  // 12-18-00 VG

extern Gcm *gcm;

void graphics_base::set_display ( Window value, Gcm *gcm_local )
{
  Gcmo = gcm_local;
  gb_window = value;
}

void  graphics_base::clear_window()
{
  if ( Gcmo && gb_window > 0 )
    XClearWindow ( Gcmo->get_display(), gb_window );
}

void graphics_base::draw_list()
{
  XRectangle Rect[1];
  Rect[0].x = 0;
  Rect[0].y = 0;
  Rect[0].width = gb_width;
  Rect[0].height = gb_height;

  if ( gb_window > 0 )
    {
      XSetClipRectangles( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_3), 0, 0, Rect, 1, Unsorted );
      XSetClipRectangles( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_4), 0, 0, Rect, 1, Unsorted );
      XSetClipRectangles( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_5), 0, 0, Rect, 1, Unsorted );
      XSetClipRectangles( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_6), 0, 0, Rect, 1, Unsorted );
      if (graphics) // draw gfx first, so text will sit on top of it
	{
	  int num_streams, stream_x, events_x;
	  GC *gcv = NULL;
	  XSetClipRectangles( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_3), 0, 0, Rect, 1, Unsorted );
	  XSetClipRectangles( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_4), 0, 0, Rect, 1, Unsorted );
	  XSetClipRectangles( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_6), 0, 0, Rect, 1, Unsorted );
	  //    XClearWindow ( Gcmo->get_display(), gb_window  );
	  num_streams = graphics->get_array_length();
	  for ( stream_x = 0; stream_x < num_streams; stream_x++ )
	    {
	      events_x = graphics->n_rects( stream_x );
	      if ( events_x > 0  )
		{
		  XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_4),
				   Gcmo->get_color( graphics->n_color( stream_x ) ) );
		  XFillRectangles ( Gcmo->get_display(), gb_window , (GC)Gcmo->get_GC(GCM_4),
				    graphics->i_rects( stream_x ), events_x );
		}
	    }
	  for ( stream_x = 0; stream_x < num_streams; stream_x++ )
	    {
	      events_x = graphics->n_lines( stream_x );
	      if ( events_x > 0  )
		{
		  if ( graphics->n_dash ( stream_x ) ) gcv = Gcmo->get_GC(GCM_6);
		  else gcv = Gcmo->get_GC(GCM_4);
		  XSetForeground ( Gcmo->get_display(), (GC)gcv,
				   Gcmo->get_color( graphics->n_color( stream_x ) ) );
		  XDrawSegments ( Gcmo->get_display(), gb_window, (GC)gcv,
				  graphics->i_lines( stream_x ), events_x );
		}
	    }
	}
      if ( texts )
	{
	  xyc_node *text = NULL;
	  int twidth = 0;
	  for ( int nn=0; nn<texts->get_array_length(); nn++ )
	    {
	      text = (xyc_node*)texts->get_index ( nn );
	      if ( text )
		{
		  if ( text->get_buffer() )
		    {
		      XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_4),
				       Gcmo->get_color( text->get_color() ) );
		      if ( text->get_align() > DRAW_TO_LEFT ) // do aligment, the easy way.
			{
			  twidth = XTextWidth ( Gcmo->get_font( GCM_FONT_1 ),
						text->get_buffer(),
						strlen( text->get_buffer()) );
			  if ( text->get_align() == DRAW_TO_CENTER )
			    {
			      twidth /= 2;
			    }
			}
		      XDrawString ( Gcmo->get_display(),
				    gb_window,
				    (GC)Gcmo->get_GC(GCM_4),
				    text->get_x()-twidth,
				    text->get_y(),
				    text->get_buffer(),
				    strlen( text->get_buffer()) );
		    }
		}
	    }
	}
    }
}


legend_gfx::legend_gfx ( Widget parent )
{
  mode_number = LEGEND_MODE_PASSFAIL;
  graphics = NULL;
  texts = NULL;
  for ( num_legends = 0; num_legends<MAX_LEGENDS; num_legends++)
    {
      colors[ num_legends] = 0;   // color for block
      legend_str[num_legends][0] = '\0';  // str for block
    }
  h_bins = 0;
  h_binsize = 0;
  num_legends = 0;
  last_fail_max = 0;
  if ( parent )
    XtAddEventHandler ( parent, // catch events OD style
			ButtonPressMask | MotionNotify | Button1MotionMask | Button2MotionMask
			| Button3MotionMask | ButtonReleaseMask | ExposureMask | StructureNotifyMask
			| EnterWindowMask | LeaveWindowMask | KeyPressMask,
			False, // handle non-maskable events
			(XtEventHandler)legend_gfx::x_events,
			(XtPointer) this );
}

legend_gfx::~legend_gfx()
{
  Gcmo = NULL;
  if (texts )
    {
      delete texts;
      texts = NULL;
    }
  if (graphics )
    {
      delete graphics;
      graphics = NULL;
    }
}

void legend_gfx::set_mode ( int number ) // where to put things...
{
  mode_number = number;
  TR_DEBUG1( AXIS_TOOL, BIT_19, 0, "legend_gfx::set_mode (%d)", number );

  // update gfx if possible...
  clear();
  if ( mode_number == LEGEND_MODE_PASSFAIL )
    {
      set_num (2);
      set_legend( 0, 10, "Empty" );
      set_legend( 1, 11, "Pass" );
      set_legend( 2, 12, "Fail" );
    }
  else if ( mode_number == LEGEND_MODE_FAILPERCENT )
    {
      set_num (9);
      set_legend( 0, 10, "Empty" );
      set_legend( 1, 11, "Pass" );
      set_legend( 2, 12, "00.1 ... 12.5%" );
      set_legend( 3, 13, "12.6 ... 25.0%" );
      set_legend( 4, 14, "25.1 ... 37.5%" );
      set_legend( 5, 15, "37.6 ... 50.0%" );
      set_legend( 6, 16, "50.1 ... 62.5%" );
      set_legend( 7, 17, "62.6 ... 75.0%" );
      set_legend( 8, 18, "75.1 ... 87.5%" );
      set_legend( 9, 19, "87.6 ... 100%" );
    }
  else if ( mode_number == LEGEND_MODE_FAILVALUE )
    {
	build_histogram ( num_legends );
	draw_list();
    }
}

void legend_gfx::build_histogram ( int num_elements ) // builds gfx
{
  TR_DEBUG2( AXIS_TOOL, BIT_19, 0, "legend_gfx::build_histogram(%d) num_legs = %d", num_elements, num_legends );
  if ( num_elements == -1 ) num_elements = num_legends;
  int nnx;
  char xbuf[20];
  clear();
  set_num ( num_elements );
  set_legend( 0, 10, "Empty" );
  set_legend( 1, 11, "Pass" );
  for ( nnx=1; nnx<num_elements; nnx++ )
    {
      sprintf ( xbuf, "%d", nnx * h_binsize );
      set_legend( nnx+1, nnx+FAIL_COLOR_START, xbuf );
    }
}

int legend_gfx::setup_histogram ( int max_fails ) // config histo values
{
  if ( max_fails > (MAX_LEGENDS - 3) )  // MAX_LEGENDS - 3 = 8
    {
      h_binsize = (max_fails+1) / (MAX_LEGENDS - 3);
      if ( h_binsize == 1 ) h_binsize = 2; // low value fix...
      h_bins = MAX_LEGENDS - 3;
    }
  else // go to 1:1
    {
      h_bins = max_fails;
      h_binsize = 1;
    }

  TR_DEBUG4( AXIS_TOOL, BIT_19, 0,
	     "legend_gfx::setup_histogram(%d) h_bins = %d, h_binsize=%d, num_legends=%d",
	     max_fails, h_bins, h_binsize, num_legends );
  if ( max_fails == last_fail_max ) // no change, dont do anything if you have the chance.
    return 0;

  num_legends = h_bins +2;
  last_fail_max = max_fails;

  return 1; // value changed
}

int legend_gfx::get_mode() // where to put things...
{
  return (mode_number);
}

void legend_gfx::set_num( int num ) // where to put things...
{
  TR_DEBUG1( AXIS_TOOL, BIT_16, 0, "legend_gfx::set_num(%d)", num );
  if (  num >= 0 && num < MAX_LEGENDS )
    {
      if (graphics==NULL) graphics = new bulk_lines;
      if (texts ==NULL) texts = new char_pointer_xyc;
    }
}

int legend_gfx::percent_to_bucket ( int value, int max_size )
{
  if ( value < 0 ) return -1;
  if ( value == 0 ) return 0;

  int got = 1;
  double bucket = (double)value /(double) max_size;

       if ( bucket < .125 ) got = 1;
  else if ( bucket < .250 ) got = 2;
  else if ( bucket < .375 ) got = 3;
  else if ( bucket < .500 ) got = 4;
  else if ( bucket < .625 ) got = 5;
  else if ( bucket < .750 ) got = 6;
  else if ( bucket < .875 ) got = 7;
  else got = 8; // do range thing
  TR_DEBUG4( AXIS_TOOL, BIT_17, 0,
	     "legend_gfx::percent_to_bucket(%d, %d) = %1.4f, got = %d",
	     value, max_size, bucket, got );
  return (got);
}


int legend_gfx::value_to_bucket ( int value )
{ // how to handle the values that are less than
  // 1 but are not zero, a victim of int rounding.
  if ( value < 0 ) return -1;
  if ( value == 0 ) return 0;
  double retdou = ( double )value / (double)h_binsize;
  if ( retdou > 0 && retdou < 1 ) retdou = 1;
  int retval = (int) retdou;
  TR_DEBUG2( AXIS_TOOL, BIT_16, 0, "legend_gfx::value_to_bucket(%d) = %d", value, retval );
  return ( retval );
}

void legend_gfx::set_legend( int number, int color, const char *str )
{
  TR_DEBUG3( AXIS_TOOL, BIT_16, 0, "legend_gfx::set_legend(%d, %d, %s)", number, color, EV_NS(str) );
  if ( number >= 0 && number < MAX_LEGENDS )
    {
      colors[number] = color;
      sprintf ( legend_str[number], "%s", str );
      graphics->set_rect( color, False, 2, number * YSIZE, BSIZE, BSIZE );
      texts->set_all ( number, legend_str[number], YSIZE, (number * YSIZE)+16, 22 );
    }
}

void legend_gfx::clear()
{
  for ( int ii=0; ii<MAX_LEGENDS; ii++)
    {
      colors[ii] = 0;
      *legend_str[ii] = '\0';
    }
  if (texts )
    {
      delete texts;
      texts = NULL;
    }
  if (graphics )
    {
      delete graphics;
      graphics = NULL;
    }
}

void legend_gfx::set_window ( int wdt, int hgt )
{
  gb_width= wdt;
  gb_height=hgt;
  draw_list(); // fix locations, rebuild lines
}


void legend_gfx::x_events ( Widget dav, XtPointer xframe, XEvent *event )  // x event handler
{
  legend_gfx *bmx = (legend_gfx *)xframe;
  switch ( event->type )
    {
    case Expose :
      if ( bmx->get_window() == 0 ) // build/fix the screen on the 1st expose event received.
        {
	  Dimension width = 0, height = 0;
	  XtVaGetValues ( dav, XmNwidth, &width, XmNheight, &height, NULL );
	  bmx->set_display ( XtWindow(dav), gcm );
	  bmx->set_window( width, height);
	  XClearWindow (  XtDisplay(dav), XtWindow(dav) );
	  bmx->draw_list();
        }

      do  // to compress the expose events in the queue
        {
	  ;
        }
      while ( XCheckWindowEvent( XtDisplay(dav), XtWindow(dav), ExposureMask, event) );
      bmx->draw_list();
      break;
    case ConfigureNotify : // happend when the window is resized
      bmx->set_window( event->xconfigure.width, event->xconfigure.height);
      bmx->clear_window();
      break;
    case ButtonPress:
//       if ( event->xbutton.button == 1 )
// 	bmx->DebugDump();
      break;
    default :
      break;
    }
}


// Author: Val Greene
// Created: May 16, 2000

#define NUM_OF_RC 4

void iobgo::display (int x_entry, int y_entry )    // final displayer in chain
{
  if ( identity[BGO_SAFE] == False ) return;  // turn off bgo

  Rect[0].x = x_entry;
  Rect[0].y = y_entry;
  Rect[0].width = Cso->sX(identity[BGO_EX]) + 1;
  Rect[0].height = Cso->sY(identity[BGO_EY]) + 1; // calculate extents at this scale

  XSetClipRectangles( Gcmo->get_display(), (GC)Gcmo->get_GC(4), 0, 0, Rect, 1, Unsorted );
  XSetClipRectangles( Gcmo->get_display(), (GC)Gcmo->get_GC(6), 0, 0, Rect, 1, Unsorted );
  XClearArea ( Gcmo->get_display(), Cso->swid, x_entry, y_entry, Rect[0].width, Rect[0].height, False );

  if ( identity[BGO_SELECT_DISABLE] > 0 )  // is selection ability turned off ?
    {
      XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( 10 ) );
      XFillRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4), Rect, 1 );
    }
  else if ( identity[BGO_SELECT] > 0 ) // is it selected ?
    {
      XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( identity[BGO_FG] ) );
      XFillRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4), Rect, 1 );
    }
  else if ( identity[BGO_BG] > 0 ) // is it an io cell
    {
      XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( identity[BGO_BG] ) );
      XFillRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4), Rect, 1 );
    }
  else // just clear the cell to parent widget background color.
    XClearArea ( Gcmo->get_display(), Cso->swid, x_entry, y_entry, Rect[0].width, Rect[0].height, False );

  if ( BGOName || cxc_name ) // is there anything in its label string ?
    {
      if ( identity[BGO_SELECT] > 0 || identity[BGO_SELECT_DISABLE] > 0 )  // is it selected or disabled ?
	XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( identity[BGO_BG] ) );
      else XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( identity[BGO_FG]) );
      Gcmo->change_font_in_gc ( identity[BGO_FONT], 4 );   // change font in GC3
      if ( cxc_mode != 0 )  // char by char mode
	{
	  if ( cxc_name != NULL ) XDrawString ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4),
						x_entry+4,
						y_entry + Rect[0].height-Gcmo->get_font_descent(identity[BGO_FONT])-3,
						cxc_name, strlen(cxc_name) );
	}
      else  // just draw whatever is in there
	{
	  if ( BGOName != NULL ) XDrawString ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4),
					       x_entry+4,
					       y_entry + Rect[0].height-Gcmo->get_font_descent(identity[BGO_FONT])-3,
					       BGOName, strlen(BGOName) );
	}
    }
  if ( buffer[0] != '\0' ) // is there anything in its label string ?
    {
      if ( identity[BGO_SELECT] > 0 || identity[BGO_SELECT_DISABLE] > 0 )  // is it selected or disabled ?
	XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( identity[BGO_BG] ) );
      else XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( identity[BGO_FG]) );
      Gcmo->change_font_in_gc ( identity[BGO_FONT], 4 );   // change font in GC3
      XDrawString ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4),
		    x_entry+4, y_entry + Rect[0].height - Gcmo->get_font_descent( identity[BGO_FONT] ) - 3,
		    buffer, strlen(buffer) );
    }
  else
    {
      if ( local_pixmap != None ) // do icon
	XCopyArea( Gcmo->get_display(), local_pixmap, Cso->swid, (GC)Gcmo->get_GC(4),
		   0, 0, identity[BGO_ICON_WIDTH], identity[BGO_ICON_HEIGHT], x_entry+3, y_entry+3 );
    }

  if ( identity[BGO_SELECT] > 0 || identity[BGO_SELECT_DISABLE] > 0 )  // is it selected or disabled ?
    XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( identity[BGO_BG] ) );
  else XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( identity[BGO_FG]) );

  XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4),
	      Rect[0].x,
	      Rect[0].y+Rect[0].height-2,
	      Rect[0].x+Rect[0].width-2,
	      Rect[0].y+Rect[0].height-2 ); // bottom side
  XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4),
	      Rect[0].x+Rect[0].width-2,
	      Rect[0].y,
	      Rect[0].x+Rect[0].width-2,
	      Rect[0].y+Rect[0].height-2 ); // Right side
}

iobgo::iobgo( COORD *system, Gcm *GCm ) : bgo_frame ( system, GCm  )
{
  setFont ( GCM_FONT_1 );
}

iobgo::~iobgo()
{
}

void iobgo::resetSafe()
{
   identity[BGO_SAFE] = False;       // make bgo undisplayable
   identity[BGO_SELECT_DISABLE] = 0; // not disabled
   identity[BGO_SELECT] = 0;         // unselected
   labelString ( NULL );             // fast dump of string
   setName ( NULL );                 // fast dump of string
}


//      ####   #         ##     ####    ####
//     #    #  #        #  #   #       #
//     #       #       #    #   ####    ####
//     #       #       ######       #       #
//     #    #  #       #    #  #    #  #    #
//      ####   ######  #    #   ####    ####
//  this is the actual top_frame class


top_frame::top_frame ( Gcm *lgcm, Widget da, Widget vsb, Widget hsb )
{
  Dimension width = 0, height = 0;   // window extents
  vScroll = vsb;
  hScroll = hsb;
  dArea = da;
  if ( da )
    {
      XtVaGetValues ( da, XmNheight, &height, XmNwidth, &width, NULL ); // get info out of widget
      local_coord = new iCOORD;
      local_coord->swid = XtWindow(da);
      local_coord->setScaling ( 1.0, 1.0 );     // scaling
      local_coord->setLimits ( 0, 0, width+200, height+200 );  // viewport origin
      local_coord->setViewportOrigin ( 0, 0 );  // viewport origin
      local_coord->setViewportExtents ( width, height );  // viewport origin
      setWindowExtents ( width, height );
    }
  setBgoPointers ( local_coord, lgcm, None );
  setWidth(-1,6);
  setHeight(-1,6);
  setAppRows(NUM_OF_RC);
  setLocalRows(NUM_OF_RC);
  setAppCols(NUM_OF_RC);
  setLocalCols(NUM_OF_RC);
  setAppSelect(-2,-2);
  if ( getVsb() )
    {
      XtAddCallback ( getVsb(), XmNvalueChangedCallback, (XtCallbackProc) scroll_vert, (XtPointer)this  );
      XtAddCallback ( getVsb(), XmNdragCallback, (XtCallbackProc) scroll_vert, (XtPointer)this  );
    }
  if ( getHsb() )
    {
      XtAddCallback ( getHsb(), XmNvalueChangedCallback, (XtCallbackProc) scroll_horz, (XtPointer)this  );
      XtAddCallback ( getHsb(), XmNdragCallback, (XtCallbackProc) scroll_horz, (XtPointer)this  );
    }
  XtAddEventHandler (  getDa(), // catch events OD style
		       ButtonPressMask | PointerMotionMask | Button1MotionMask | Button2MotionMask
		       | Button3MotionMask | ButtonReleaseMask | ExposureMask | StructureNotifyMask
		       | EnterWindowMask | LeaveWindowMask | KeyPressMask,
		       False, // handle non-maskable events
		       (XtEventHandler) x_events,
		       (XtPointer)this  );
  DataSource = NULL;  // these are application specific variables.
  ihud = NULL;
  active = True;
  zoom_level = 1;
  cell_values = NULL;
  num_cells = 0; // cache of cell values

}

top_frame::~top_frame()
{
  if (local_coord ) delete local_coord;
  if ( cell_values ) delete [] cell_values;
  local_coord = NULL;
  DataSource = NULL;
  ihud = NULL;
}

void top_frame::set_hud( headsUpDisplay *nhud )
{
  ihud = nhud;
}

headsUpDisplay *top_frame::get_hud()
{
  return ihud;
}

void top_frame::scroll_horz(Widget, XtPointer xframe, XmScrollBarCallbackStruct *acs ) // scroll bar behavior
{
    top_frame *frame = (top_frame *)xframe;
    switch ( acs->reason )
    {
      case XmCR_VALUE_CHANGED: case XmCR_DRAG:
        frame->setScrollCol( acs->value );
        break;
      default : break;
    }
    frame->update();
    frame->draw_list();
}

void top_frame::scroll_vert(Widget, XtPointer xframe, XmScrollBarCallbackStruct *acs ) // scroll bar behavior
{
    top_frame *frame = (top_frame *)xframe;
    switch ( acs->reason )
    {
      case XmCR_VALUE_CHANGED: case XmCR_DRAG:
        frame->setScrollRow( acs->value );
        break;
      default : break;
    }
    frame->update();
    frame->draw_list();
}

void top_frame::draw_list()
{
  if ( get_active() == False ) return;  // ignore this event handling
  matrix_frame::draw_list();
}


void top_frame::x_events ( Widget dav, XtPointer xframe, XEvent *event )  // x event handler
{
  top_frame *frame = (top_frame *)xframe;
  bgo_frame  *selectedBgo = NULL, *lastTh = NULL;
  //    static Time oldtime;
  static int firstXpose = True;

  if ( frame->get_active() == False ) return; // ignore this event handling
  switch ( event->type )
    {
    case Expose :
      if ( firstXpose ) // build/fix the screen on the 1st expose event received.
        {
	  iCOORD *xco = frame->get_coord();
	  xco->swid = XtWindow(dav);
	  frame->update();
	  firstXpose = False;
        }
      do  // to compress the expose events in the queue
        {
	  ;
        }
      while ( XCheckWindowEvent( XtDisplay(dav), XtWindow(dav), ExposureMask, event) );
      frame->draw_list();
      break;
    case ConfigureNotify : // happend when the window is resized
      frame->setWindowExtents ( event->xconfigure.width, event->xconfigure.height, True );
      if ( dav )
	{
	  Dimension width = 640, height = 640;   // window extents
	  if ( XtIsManaged( dav ))
	    XtVaGetValues ( dav, XmNheight, &height, XmNwidth, &width, NULL ); // get info out of widget
	  int ii, iw, ih;
	  iw = width - frame->getWidth(-1);
	  ih = height - frame->getHeight(-1);
	  iw = iw / frame->getLocalCols();
	  ih = ih / frame->getLocalRows();
	  for ( ii=0; ii< frame->getLocalCols(); ii++)
	    frame->setWidth ( ii, iw );
	  for ( ii=0; ii< frame->getLocalRows(); ii++)
	    frame->setHeight ( ii, ih );
	}
      frame->update();
      break;
    case ButtonPress :
      if ( event->xbutton.button == 1 )
        {
	  // char buffer[30];
	  int xrow, xcol;
	  selectedBgo = (bgo_frame*)frame->findBgo ( event->xbutton.x, event->xbutton.y ); //lookup the cell
	  if (selectedBgo)
            {
	      xrow = selectedBgo->getAppRow();
	      xcol = selectedBgo->getAppCol();
	      if ( xrow == -1 || xcol == -1 ) return; // do nothing in the corner...

	      //   sprintf ( buffer, "selected %d,%d", xrow, xcol );
	      int io_num = (xrow * frame->getAppCols()) + xcol;
	      if ( io_num >= 0 )
		{
		  drive_display ( frame->getDataSource(), io_num );
		}
            }
        }
      else if ( event->xbutton.button == 2 ) // this is for cell resizing in the matrix
        {                                    // dont need it for this grid!!!!
// 	  Gcm *tgcm = frame->get_gcm();
// 	  XRectangle Rc[1];
// 	  Rc[0].x = Rc[0].y = 0;
// 	  Rc[0].width = Rc[0].height = 32000;
// 	  XSetClipRectangles( tgcm->get_display(), (GC)tgcm->get_GC(5), 0, 0, Rc, 1, Unsorted );
// 	  frame->startDragArea( event->xbutton.x, event->xbutton.y, event->xbutton.state );
        }
      break;
    case LeaveNotify : // this is for cell resizing in the matrix
//       frame->stopDragArea( event->xcrossing.x, event->xcrossing.y, event->xcrossing.state );
      break;
    case ButtonRelease :
//       if ( event->xbutton.button == 2 )  // this is for cell resizing in the matrix
// 	frame->stopDragArea( event->xbutton.x, event->xbutton.y, event->xbutton.state );
      break;
    case MotionNotify :
//       if ( event->xmotion.state & Button2Mask )  // this is for cell resizing in the matrix
// 	frame->motionDragArea( event->xmotion.x, event->xmotion.y );
//       else
	frame->mouse_locale ( event->xmotion.x, event->xmotion.y );
      break;
    default :
      break;
    }
}

void top_frame::mouse_locale ( int xxpix, int yypix )
{
  bgo_frame* got = (bgo_frame*) findBgo ( xxpix,  yypix  );
  if (got)
    {
      int mfails = 0;
      int mrow = got->getAppRow();
      int mcol = got->getAppCol();

      if ( mrow == -1 || mcol == -1 ) return; // do nothing in the corner...
      int io_num = (mrow * getAppCols()) + mcol;
      if ( io_num >= 0 )
      {
          int io_converted = got->getIdentity(BGO_23);// 113145 05-09-2007 MEM
          int z = got->getIdentity(BGO_22);

      //    fprintf(stderr, "top_frame::mouse_locale(%d, %d) io_num = %d io_converted %d and z = %d\n",
      //            xxpix, yypix, io_num, io_converted, z);
          headsUpDisplay *hdx = get_hud();
          if ( hdx )
          {
              hdx->set_z(z); // 113145 05-09-2007 MEM
              hdx->set_io(io_num, io_converted);
          }
      }
    }
}

bgo_frame* top_frame::userCreateBgo()   // you may need this later...
{
   iobgo* return_bgo = new iobgo ( local_coord, local_gcm );  // default bgo_frame
          // constructor, when a new type bgo_frame is used, put it's constructor here.
   return ( (bgo_frame *)return_bgo );   // send it back to matrix_frame::getBgo()
}

void top_frame::setDataSource ( ev_BitMapCache *datasource )  // this is the method that connects your data
{                             // to the matrix_frame domain.
  DataSource = datasource; // assign the pointer
  if ( ihud )
    {
      ihud->set_cache ( datasource );
    }
  set_optimum_size(); // compute zoom factor where 1 io = 1 cell.
  resync_size();    // routine that queries the max size of the datasource, fixes the scrollbar sizes.
  draw_list();      // displays the spreadsheet
}

ev_BitMapCache *top_frame::getDataSource ()  // and it will even let you have it back!
{
    return ( DataSource );
}

void top_frame::grow_cells( int num )  // 2-26-01 VG
{
  if ( num > num_cells ) /// make it bigger!!!! (only)
    {
      TR_DEBUG2( AXIS_TOOL, BIT_6, 0, " top_frame::grow_cells ( %d) numc = %d",
			    num, num_cells );
      int nn, *tempbuf = new int [num+NUM_EXTRA_ROWS];
      for ( nn=0; nn<num+NUM_EXTRA_ROWS; nn++ )
	tempbuf[nn] = 0;
      if ( cell_values ) // copy old values
	{
	  for ( nn=0; nn<num_cells; nn++ )
	    tempbuf[nn] = cell_values[nn];
	  delete [] cell_values;
	  cell_values = NULL;
	}
      cell_values = tempbuf;
      num_cells = num+NUM_EXTRA_ROWS;
    }
}

void top_frame::set_cell_value ( int cell_num, int value )
{
  if ( cell_num < 0 ) return;
  if ( cell_num >= num_cells )
    grow_cells ( cell_num );
  cell_values[cell_num] = value;
}

int top_frame::get_cell_value( int cell_num )
{
  if (  cell_num >= 0 && cell_num < num_cells )
    return  cell_values[cell_num];
  return 0;
}

void top_frame::set_optimum_size()  // best fit for highest zoom factor 2-23-01 VG
{
  zoom_level = 1;
  if (DataSource )
    {
      ev_BitMapDataCache *bmc = NULL;
      int zoom = 0;
      for ( zoom=0; zoom<16; zoom++)
	{
	  DataSource->SetZoomLevel (zoom);
	  bmc = DataSource->GetDataCache(0); // get the 1st databit's cache
	  if ( bmc )
	    {
		TR_DEBUG3( AXIS_TOOL, BIT_6, 0, " top_frame::set_optimum_size() zoom = %d rs = %d, cs = %d",
			   zoom,  bmc->GetRowSize(),  bmc->GetColSize() );
	    if ( ( bmc->GetRowSize() == 1)
		 && ( bmc->GetColSize() == 1 ))
	      {
		zoom_level = zoom;
		TR_DEBUG1( AXIS_TOOL, BIT_6, 0, " top_frame::set_optimum_size() zoom = %d",
			   zoom_level );
		return;
	      }
	    }
	}
    }
}

void top_frame::resync_size()
{
  if ( DataSource )
    {
      // find out the number of steps for each dimension
      int num_valid = DataSource->NumDataBits(), gridrow= 0, gridcol= 0;
      int fail_display = LEGEND_MODE_PASSFAIL, max_cells = 1;
      int chop_rows = 0, count = 0, nn = 0, row = 0, col = 0, got = 0, maxf = 0;
      int square = (int)sqrt ((double)num_valid );

      grow_cells( num_valid ); // create our cache of cells

      legend_gfx *legd = get_legend ();

      TR_DEBUG3 ( AXIS_TOOL, BIT_6, 0, "top_frame::resync_size() ds = 0x%X, valid = %d, sqr = %d",
		  DataSource, num_valid, square );
      if ( square * square < num_valid ) // watch out for imperfect squares
	{
	  square++; // next square please
	  if ( num_valid > ( square * square ) - square )
	    chop_rows = 0;
	  else chop_rows = 1; // but remove a row, it wont be needing it.
	}
      TR_DEBUG3 ( AXIS_TOOL, BIT_6, 0, "top_frame::resync_size() rows = %d, cols = %d chop = %d",
		  square - chop_rows, square, chop_rows );
      setAppRows( square - chop_rows );
      setLocalRows( square - chop_rows );
      setAppCols ( square );
      setLocalCols ( square );
      if ( getLocalCols() < 1 ) setLocalCols (1); // hang prevent
      if ( getLocalRows() < 1 ) setLocalRows (1);

      ev_BitMapDataCache *bmdc = NULL;
      TR_DEBUG1 ( AXIS_TOOL, BIT_6, 0, "top_frame::resync_size() zoom = %d ",
		  zoom_level );

      for (nn=0; nn<(square*square); nn++) set_cell_value( nn, 10 );

      if ( legd )
	{
	  fail_display = legd->get_mode();
	  if ( fail_display == LEGEND_MODE_FAILVALUE ) // fix histogram
	    {
	      for (nn=0; nn<num_valid; nn++)
		{
		  bmdc = DataSource->GetDataCache(zoom_level, nn);
		  if ( bmdc )
		    {
		      if ( bmdc->NumFails(row, col) > maxf )
			maxf = bmdc->NumFails(row, col);
		    }
		}
	      TR_DEBUG1 ( AXIS_TOOL, BIT_13, 0, "top_frame::resync_size()  maxf = %d ", maxf );
	      if ( legd->setup_histogram (maxf) > 0 ) // get overall max num of fails
		{
		  legd->build_histogram ( -1 );
		  legd->clear_window();
		  legd->draw_list();
		}
	    }
	}
      if (ihud )// get max from hud!
	{ // works for normal, global bitmaps!
	  max_cells = ihud->get_xmax() * ihud->get_ymax();
	}
      else
	max_cells = bmdc->GetFullRowSize() * bmdc->GetFullColSize();

      for (nn=0; nn<num_valid; nn++)
	{
	  bmdc = DataSource->GetDataCache(zoom_level, nn);
	  if ( bmdc )
	    {
	      gridrow = bmdc->GetRowSize();
	      gridcol = bmdc->GetColSize();
	      got = bmdc->NumFails(row, col); // this value == bmdc->GetMaxNumFails() at this scale, by design

	      TR_DEBUG6( AXIS_TOOL, BIT_17, 0,
			 "top_frame::resync_size() io = %d, mr = %d, mc = %d, fails = %d, cellmax = %d, maxf = %d,",
			 nn, gridrow, gridcol, got, max_cells, maxf );

	      if ( fail_display == LEGEND_MODE_PASSFAIL ) // pass/fail/na
		{
		  if ( got > 1 ) got = 1;
		}
	      else if ( fail_display == LEGEND_MODE_FAILPERCENT ) // pass/failrange/na
		{
		  if ( legd )
		    got = legd->percent_to_bucket ( got, max_cells );
		  else
		    if ( got > 1 ) got = 1;
		}
	      else if ( fail_display == LEGEND_MODE_FAILVALUE )
		{
		  if ( legd )
		    got = legd->value_to_bucket ( got );
		  else
		    if ( got > 1 ) got = 1;
		}
	      set_cell_value( nn, got+FAIL_COLOR_START );
	    }
	}
    }
  else // no datasource, just fill the screen
    {
      setAppRows(NUM_OF_RC);
      setLocalRows(NUM_OF_RC);
      setAppCols(NUM_OF_RC);
      setLocalCols(NUM_OF_RC);
    }

  if ( dArea )
    {
      Dimension width = 640, height = 640;   // window extents
      if ( XtIsManaged( dArea ))
	XtVaGetValues ( dArea, XmNheight, &height, XmNwidth, &width, NULL ); // get info out of widget
      int ii, iw, ih;
      iw = width - getWidth(-1);
      ih = height - getHeight(-1);
      iw = iw / getLocalCols();
      ih = ih / getLocalRows();
      for ( ii=0; ii< getLocalCols(); ii++)
	setWidth ( ii, iw );
      for ( ii=0; ii< getLocalRows(); ii++)
	setHeight ( ii, ih );
    }

  update();  // Layout BGOS, see how many will be on screen,

  // then adjust the scroll bars too.
  if (  getVsb() && getHsb()  )
    {
      int slider_size = getCreatedRows()-2;
      if ( getCreatedRows() < 2 ) slider_size = 1;
      EVM_configure_scrollbar  ( getVsb(), getLocalRows(),
				 slider_size, 1, slider_size );
      slider_size = getCreatedCols()-2;
      if ( getCreatedCols() < 2 ) slider_size = 1;
      EVM_configure_scrollbar ( getHsb(), getLocalCols(),
				slider_size, 1, slider_size );
    }
}

void top_frame::simpleConnect()  //  walks the displayable cells and assigns text and other attributes.
{
  int arow = -1, acol = -1, count = 0;
  for ( count=0; count<cache_length; count++ ) // walk thru the cache of bgos that are created
    {
      if ( bgo_cache[count] != NULL )
	if ( bgo_cache[count]->getSafe() == True ) // are we actively using it ?
	  {
	    arow = bgo_cache[count]->getAppRow();  // retrieve the normalized cell location that has
	    acol = bgo_cache[count]->getAppCol();  // been encoded in it during update().
	    if (getSelectRow() == arow && getSelectCol() == acol)
	      bgo_cache[count]->setSelect(1);
	    else
	      bgo_cache[count]->setSelect(0);
	    if ( arow >= 0 && acol >= 0 )
	      {
		int what_cell = ( arow * getAppCols()) + acol;
		iobgo *nnn = (iobgo*)bgo_cache[count];
		bgo_cache[count]->labelString ( get_string(arow, acol) ); // get the string for the cell.
		bgo_cache[count]->setColors ( 1,  get_cell_value(what_cell) ); // get cell bg coloring
        bgo_cache[count]->setIdentity(BGO_23, get_converted_io(arow, acol)); // 113145 05-09-2007 MEM
        bgo_cache[count]->setIdentity(BGO_22, get_z(arow, acol));
	      }
	    else
	      {
		bgo_cache[count]->setIdentity( BGO_SELECT_DISABLE, 1 );
	      }
	  }
    }
}

// 113145 05-09-2007 MEM support the z axis
int top_frame::get_z(int row, int col )
{
    if ( row >= 0 && col >= 0)
    {
        if ( DataSource )
        {
            int io_num = (row * getAppCols()) + col;
            return DataSource->GetZAddr(io_num);
        }
    }
    return ( -1 );
}
// 113145 05-09-2007 MEM get the IO number w/o getting the z component
int top_frame::get_converted_io(int row, int col )
{
    if ( row >= 0 && col >= 0)
    {
        if ( DataSource )
        {
            int io_num = (row * getAppCols()) + col;
            return DataSource->GetIo(io_num);
        }
    }
    return ( -1 );
}

const char *top_frame::get_string( int row, int col ) // the main work, to get application specific data
{                                               // into string form.
  static char buffer[40];

  if ( row >= 0 && col >= 0)
    {
      if ( DataSource )
	{
	  int io_num = (row * getAppCols()) + col;
	  if ( io_num <  DataSource->NumDataBits() )
	    {
              sprintf ( buffer, "%s", DataSource->GetLabel(io_num) );
//	      sprintf ( buffer, "IO %d", (row * getAppCols()) + col );
	      return (buffer);
	    }
	}
    }
  return (  "" );
}

//
//  ####   #####      #     #####  #    #    ##    #####
// #    #  #    #     #       #    ##  ##   #  #   #    #
// #       #####      #       #    # ## #  #    #  #    #
// #  ###  #    #     #       #    #    #  ######  #####
// #    #  #    #     #       #    #    #  #    #  #
//  ####   #####      #       #    #    #  #    #  #
//

#define GB_COLUMNS 6

gbitmap_frame::gbitmap_frame ( Gcm *lgcm, Widget da, Widget vsb, Widget hsb, Widget xcmd )
{
  Dimension width = 0, height = 0;   // window extents
  cmd = xcmd;
  vScroll = vsb;
  hScroll = hsb;
  dArea = da;
  if ( da )
    {
      XtVaGetValues ( da, XmNheight, &height, XmNwidth, &width, NULL ); // get info out of widget
      local_coord = new iCOORD;
      local_coord->swid = XtWindow(da);
      local_coord->setScaling ( 1.0, 1.0 );     // scaling
      local_coord->setLimits ( 0, 0, width+200, height+200 );  // viewport origin
      local_coord->setViewportOrigin ( 0, 0 );  // viewport origin
      local_coord->setViewportExtents ( width, height );  // viewport origin
      setWindowExtents ( width, height );
    }
    setBgoPointers ( local_coord, lgcm, None );
    setWidth(-1,30);
    setAppRows(40);
    setLocalRows(40);
    setAppCols(GB_COLUMNS);
    setLocalCols( GB_COLUMNS);
    setAppSelect(-2,-2);
    if ( getVsb() )
      {
	XtAddCallback ( getVsb(), XmNvalueChangedCallback, (XtCallbackProc) scroll_vert, (XtPointer)this );
	XtAddCallback ( getVsb(), XmNdragCallback, (XtCallbackProc) scroll_vert, (XtPointer)this  );
      }
    if ( getHsb() )
      {
	XtAddCallback ( getHsb(), XmNvalueChangedCallback, (XtCallbackProc) scroll_horz, (XtPointer)this  );
	XtAddCallback ( getHsb(), XmNdragCallback, (XtCallbackProc) scroll_horz, (XtPointer)this  );
      }
    if ( getDa() )
      {
	XtAddEventHandler (  getDa(), // catch events OD style
			     ButtonPressMask | PointerMotionMask | Button1MotionMask | Button2MotionMask
			     | Button3MotionMask | ButtonReleaseMask | ExposureMask | StructureNotifyMask
			     | EnterWindowMask | LeaveWindowMask | KeyPressMask,
			     False, // handle non-maskable events
			     (XtEventHandler) gbitmap_frame::x_events,
			     (XtPointer)this  );
      }
    if ( getCmd() )
      XtAddCallback ( getCmd(), XmNactivateCallback, (XtCallbackProc)gbitmap_frame::command_exec, (XtPointer)this  );
    DataSource = NULL;  // these are application specific variables.
    init_menus();
  paste_buffer[0] = '\0';
}

gbitmap_frame::~gbitmap_frame()
{
  delete local_coord;
  local_coord = NULL;
  DataSource = NULL;
}

evm_multimenu * gbitmap_frame::get_menu()  { return (menu_control); }  // return menu object

void  gbitmap_frame::init_menus() // initialize the multimenu for the different columns
{
    TR_DEBUG0( AXIS_TOOL,BIT_16,0," gbitmap_frame::init_menus()");
    menu_control = new evm_multimenu ( dArea, 4 ); // the big one, 7-17-93 VG
    menu_control->set_info_pointer ( (XtPointer)this );
    menu_control->add_menu( 0, "gbm1", (XtCallbackProc)gbitmap_frame::menu_1 );
    menu_control->add_menu( 1, "gbm2", (XtCallbackProc)gbitmap_frame::menu_2 );
    menu_control->add_menu( 2, "gbm3", (XtCallbackProc)gbitmap_frame::menu_3 );
    menu_control->add_menu( 3, "gbm4", (XtCallbackProc)gbitmap_frame::menu_4 );

    menu_control->add_menu_entry( 0, XmTITLE  );      //bm
    menu_control->add_menu_entry( 0, XmSEPARATOR );
    menu_control->add_menu_entry( 0, XmPUSHBUTTON );  // find...

    menu_control->add_menu_entry( 1, XmTITLE  );      //  cell
    menu_control->add_menu_entry( 1, XmSEPARATOR );
    menu_control->add_menu_entry( 1, XmPUSHBUTTON );  // copy
    menu_control->add_menu_entry( 1, XmPUSHBUTTON );  // paste
    menu_control->add_menu_entry( 1, XmPUSHBUTTON );  // insert
    menu_control->add_menu_entry( 1, XmPUSHBUTTON );  // delete

    menu_control->add_menu_entry( 2, XmTITLE  );      //
    menu_control->add_menu_entry( 2, XmSEPARATOR );
    menu_control->add_menu_entry( 2, XmPUSHBUTTON );  //
    menu_control->add_menu_entry( 2, XmPUSHBUTTON );  //
    menu_control->add_menu_entry( 2, XmPUSHBUTTON );  //
    menu_control->add_menu_entry( 2, XmPUSHBUTTON );  //

    menu_control->add_menu_entry( 3, XmTITLE  );      //
    menu_control->add_menu_entry( 3, XmSEPARATOR );
    menu_control->add_menu_entry( 3, XmPUSHBUTTON );  //
    menu_control->add_menu_entry( 3, XmPUSHBUTTON );  //
    menu_control->add_menu_entry( 3, XmPUSHBUTTON );  //
    menu_control->add_menu_entry( 3, XmPUSHBUTTON );  //
}

void gbitmap_frame::command_exec( Widget cmd_text, XtPointer client, XmAnyCallbackStruct * )
{
    gbitmap_frame *frame = (gbitmap_frame*)client;
    int row = frame->getSelectRow();  // returns select obj row
    int col = frame->getSelectCol();  // returns select obj col
    char *str = XmTextGetString(cmd_text);
    frame->set_string ( row, col, str );
    if ( frame->selectNextCell() )
    {
        row = frame->getSelectRow();  // returns select obj row
        col = frame->getSelectCol();  // returns select obj col
        XmTextReplace( frame->getCmd(), (XmTextPosition)0,
                       XmTextGetLastPosition( frame->getCmd() ), (char*)frame->get_string( row, col ) );
    }
    frame->update();
    frame->draw_list();
    if ( str ) XtFree ( str );
}

void gbitmap_frame::scroll_horz(Widget, XtPointer xframe, XmScrollBarCallbackStruct *acs ) // scroll bar behavior
{
  gbitmap_frame *frame = (gbitmap_frame *)xframe;
  switch ( acs->reason )
    {
    case XmCR_VALUE_CHANGED: case XmCR_DRAG:
      frame->setScrollCol( acs->value );
      break;
    default : break;
    }
    frame->update();
    frame->draw_list();
}

void gbitmap_frame::scroll_vert(Widget, XtPointer xframe, XmScrollBarCallbackStruct *acs ) // scroll bar behavior
{
  gbitmap_frame *frame = (gbitmap_frame *)xframe;
  switch ( acs->reason )
    {
    case XmCR_VALUE_CHANGED: case XmCR_DRAG:
      frame->setScrollRow( acs->value );
      break;
    default : break;
    }
  frame->update();
  frame->draw_list();
}

void gbitmap_frame::x_events ( Widget dav, XtPointer xframe, XEvent *event )  // x event handler
{
  gbitmap_frame *frame = (gbitmap_frame *)xframe;
  bgo_frame  *foundBgo = NULL;
  static int firstXpose = True;
  switch ( event->type )
    {
    case Expose :
      if ( firstXpose ) // build/fix the screen on the 1st expose event received.
        {
	  iCOORD *xco = frame->get_coord();
	  xco->swid = XtWindow(dav);
	  frame->update();
	  if ( xco->swid > 0 ) firstXpose = False;
        }
      do  // to compress the expose events in the queue
        {
	  ;
        }
      while ( XCheckWindowEvent( XtDisplay(dav), XtWindow(dav), ExposureMask, event) );
      frame->draw_list();
      break;
    case ConfigureNotify : // happend when the window is resized
      frame->setWindowExtents ( event->xconfigure.width, event->xconfigure.height, True );
      frame->update();
      break;
    case ButtonPress:
      if ( event->xbutton.button == 1 || event->xbutton.button == 3 )
        {
	  int xrow, xcol;
	  foundBgo = (bgo_frame*)frame->findBgo ( event->xbutton.x, event->xbutton.y ); //lookup the cell

	  // we find the last selected cell ( if any ) and unselect it
	  xrow = frame->getSelectRow();  // returns select obj row
	  xcol = frame->getSelectCol();  // returns select obj row
	  bgo_frame *lastSelected = frame->get_frame_bgo(xrow, xcol );
	  if (lastSelected)
	    {
	      lastSelected->setSelect(0);
	      lastSelected->show();
	    }

	  if (foundBgo) // did we select anything ?
	    {
	      if (foundBgo->getIdentity( BGO_SELECT_DISABLE) == 0 ) // did we select anything ?
		{
		  xrow = foundBgo->getAppRow();
		  xcol = foundBgo->getAppCol();
		  frame->setAppSelect( xrow, xcol ); // sets selected row, col which is relative to the
		}
	      else frame->setAppSelect(-2,-2 );
	    }
	  else frame->setAppSelect(-2,-2 );
	  ev_ProcessTraversal( frame->getCmd(), XmTRAVERSE_CURRENT );
	  XmTextSetString( frame->getCmd(), (char*)frame->get_string(xrow, xcol) );
	  frame->simpleConnect();
	  frame->draw_list();
        }

      if ( event->xbutton.button == 2 ) // this is for cell resizing in the matrix
        {
	  int is_wacked = frame->DragStart ( event->xbutton.x, event->xbutton.y, event->xbutton.state );
	  if ( is_wacked == False )
	    frame->startDragArea( event->xbutton.x, event->xbutton.y, event->xbutton.state );
        }
        if ( event->xbutton.button == 3 )
        {
            evm_multimenu *menu = frame->get_menu();
            int column = -1, row = -1;
            if (foundBgo )
	      {
		column =  foundBgo->getAppCol();
		row = foundBgo ->getAppRow();
		if ( column == 0 && row >=0 ) menu->popup_menu ( 0, (XButtonPressedEvent*)event );
		else if ( column == 4 && row >=0 ) menu->popup_menu ( 2, (XButtonPressedEvent*)event );
		else if ( column == 5 && row >=0 ) menu->popup_menu ( 3, (XButtonPressedEvent*)event );
		else if ( column > 0  && row >=0 ) menu->popup_menu ( 1, (XButtonPressedEvent*)event );
		else menu->popup_menu ( MULTIMENU_DEFAULT, (XButtonPressedEvent*)event );
	      }
            else menu->popup_menu ( MULTIMENU_DEFAULT, (XButtonPressedEvent*)event );
        }
      break;
    case LeaveNotify : // this is for cell resizing in the matrix
      frame->DragCancel();
      frame->stopDragArea( event->xcrossing.x, event->xcrossing.y, event->xcrossing.state );
      break;
    case ButtonRelease:
      if ( event->xbutton.button == 2 )  // this is for cell resizing in the matrix
        {
	  frame->DropSiteUpdate ( event->xbutton.x, event->xbutton.y,event->xbutton.state );
	  frame->stopDragArea( event->xbutton.x, event->xbutton.y );
        }
      break;
    case MotionNotify:
      if ( event->xmotion.state & Button2Mask )  // this is for cell resizing in the matrix
       	frame->motionDragArea( event->xmotion.x, event->xmotion.y );
      break;
    default :
      break;
    }
}

bgo_frame* gbitmap_frame::userCreateBgo()   // you may need this later...
{
  return ( matrix_frame::userCreateBgo() );
}

EV_BitMapContainer*  gbitmap_frame::get_object()
{
  return DataSource;
}

void gbitmap_frame::set_object ( EV_BitMapContainer *obj )  // this is the method that connects your data
{                                                    // to the matrix_frame domain.
  DataSource = obj; // assign the pointer
  resync_size();    // routine that queries the max size of the datasource, fixes the scrollbar sizes.
  if (local_coord->swid > 0 ) draw_list();      // displays the spreadsheet
}

void gbitmap_frame::resync_size()
{
  if (DataSource == NULL ) // no datasource, just fill the screen
  {
    setAppRows(40);
    setLocalRows(40);
    setAppCols(GB_COLUMNS);
    setLocalCols(GB_COLUMNS);
  }
else
  {
    SharedMemory::lock shmLock;
    setAppRows( DataSource->NumGlobalCoords() + NUM_EXTRA_ROWS);
    setLocalRows( DataSource->NumGlobalCoords() + NUM_EXTRA_ROWS);
    setAppCols(GB_COLUMNS);
    setLocalCols(GB_COLUMNS);
  }
  update();  // Layout BGOS, see how many will be on screen,
  // then adjust the scroll bars too.
  int slider_size = getCreatedRows()-2;
  if ( getCreatedRows() < 2 ) slider_size = 1;
  if ( getVsb() )
    EVM_configure_scrollbar  ( getVsb(), getLocalRows(),
			       slider_size, 1, slider_size );
  slider_size = getCreatedCols()-2;
  if ( getCreatedCols() < 2 ) slider_size = 1;
  if ( getHsb() )
    EVM_configure_scrollbar ( getHsb(), getLocalCols(),
			      slider_size, 1, slider_size );
}

bgo_frame* gbitmap_frame::get_frame_bgo( int row, int col ) // walks the displayable cells find the requested one
{
  int arow = -1 , acol = -1, count = 0;
  for ( count=0; count<cache_length; count++ ) // walk thru the cache of bgos that are created
    {
      if ( bgo_cache[count] != NULL )
	if ( bgo_cache[count]->getSafe() == True ) // are we actively using it ?
	  {
	    arow = bgo_cache[count]->getAppRow();  // retrieve the normalized cell location that has
	    acol = bgo_cache[count]->getAppCol();  // been encoded in it during update().
	    if ( arow == row && acol == col )
	      return (bgo_cache[count]);
	  }
    }
  return ( NULL );
}

void gbitmap_frame::simpleConnect()  //  walks the displayable cells and assigns text and other attributes.
{
  int arow = -1 , acol = -1, count = 0;

  for ( count=0; count<cache_length; count++ ) // walk thru the cache of bgos that are created
    {
      if ( bgo_cache[count] != NULL )
	if ( bgo_cache[count]->getSafe() == True ) // are we actively using it ?
	  {
	    arow = bgo_cache[count]->getAppRow();  // retrieve the normalized cell location that has
	    acol = bgo_cache[count]->getAppCol();  // been encoded in it during update().
	    if ( arow == -1 ||  acol == -1 )
	      bgo_cache[count]->setIdentity( BGO_SELECT_DISABLE, 1 );

	    if ( getSelectRow() == arow && getSelectCol() == acol ) bgo_cache[count]->setSelect(1);

	    bgo_cache[count]->labelString ( get_string(arow, acol) ); // get the string for the cell.
	  }
    }
}

const char *gbitmap_frame::get_string( int row, int col ) // the main work, to get application specific data
{                                                   // into string form.
  static char buffer[40];
  if ( row < 0 )
    {
      if ( col == -1 ) return ("" );
      if ( col == 0 ) return ( "Source Bitmap" );
      if ( col == 1 ) return ( "Source TopLeft" );
      if ( col == 2 ) return ( "Source BotRight" );
      if ( col == 3 ) return ( "Dest Origin" );
      if ( col == 4 ) return ( "Flip Rule" );
      if ( col == 5 ) return ( "Rotate Rule" );
     }
  else if ( col < 0 )
    {
      if ( row >= 0 )
        {
	  sprintf ( buffer, "%d", row );
	  return (buffer);
        }
    }

  if ( DataSource ) // find the segment at %d,%d, return %c
    {
      SharedMemory::lock shmLock;
      int num = DataSource->NumGlobalCoords();
      if ( row < num )
	{
	  const EVM_GlobalCoords *gcd = DataSource->GetGlobalCoords (row);
 	  if ( gcd )
	    {
	      if ( col == 0 ) // GetSourceBM
		{
		  const EV_BitMapContainer *bmx = gcd->GetSourceBM();
		  if ( bmx )
           return (EV_NS(bmx->GetName() ) );
		}
	      if ( col == 1 ) // SourceTopLeft
		{
		  const EVM_Coord stl = gcd->GetSourceTopLeft ();
		  return ( stl.Id() );
		}
	      if ( col == 2 ) // SourceBotRight
		{
		  const EVM_Coord sbr = gcd->GetSourceBotRight();
		  return ( sbr.Id() );
		}
	      if ( col == 3 ) // Dest origin
		{
		  const EVM_Coord dtl  = gcd->GetDestTopLeft();
		  return ( dtl.Id() );
		}
	      if ( col == 4 ) //flip
		{
		 EV_BitMapFlipRule flipper = gcd->GetFlipRule ();
		  return ( EV_BitMapFlipRuleToName(flipper)  );
		}
	      if ( col == 5 ) //rotate
		{
		  EV_BitMapRotateRule rula = gcd->GetRotateRule ();
		  return ( EV_BitMapRotateRuleToName (rula) );
		}
	    }
	}
    }
  return ( "" );
}

void gbitmap_frame::set_string ( int row, int col, const char* str  )
{
  if ( DataSource && row >= 0 && col >= 0 )
    {
      SharedMemory::lock shmLock;
      EVM_GlobalCoords &gcd = DataSource->ObtainGlobalCoords (row);
      if ( col == 0 ) // SourceBM
	{
	  EV_BitMapContainer *bmc = ( EV_BitMapContainer*) TR_FindSymbol ( str, EV_MEMORY_BITMAP  );
	  gcd.SetSourceBM ( *bmc ); // convert name to object
	}
      if ( col == 1)  // SourceTopLeft
	{
	  EVM_Coord stl;
	  stl.Set( str );
	  gcd.SetSourceTopLeft ( stl );
	}
      if ( col == 2 ) // SourceBotRight
	{
	  EVM_Coord sbr;
	  sbr.Set( str );
	  gcd.SetSourceBotRight( sbr );
	}
      if ( col == 3 ) // Dest origin
	{
	  EVM_Coord dtl;
	  dtl.Set( str );
	  gcd.SetDestTopLeft( dtl );
	}
      if ( col == 4 ) // flop
	{
	  if ( str == NULL ) { gcd.SetFlipRule(EVM_NoFlipping); }
	  else if ( str[0] == 'n' || str[0] == 'N' ) { gcd.SetFlipRule(EVM_NoFlipping); } // no flip
	  else if ( str[0] == 'h' || str[0] == 'H' ) { gcd.SetFlipRule(EVM_FlipHorizontal); } // horz
	  else if ( str[0] == 'v' || str[0] == 'V' ) { gcd.SetFlipRule(EVM_FlipVertical); } // vert
	  else if ( str[0] == 'c' || str[0] == 'C' ) { gcd.SetFlipRule(EVM_FullFlip); } // full ( complete )
 	}
      if ( col == 5) // rotate
	{
	  if ( str == NULL ) { gcd.SetRotateRule(EVM_NoRotation); }
	  else if ( str[0] == 'n' || str[0] == 'N' ) { gcd.SetRotateRule(EVM_NoRotation); } // no rot
	  else if ( str[0] == '9' ) { gcd.SetRotateRule(EVM_Rotate90); } // 90
	  else if ( str[0] == '1' ) { gcd.SetRotateRule(EVM_Rotate180);  } // 180
	  else if ( str[0] == '2' ) { gcd.SetRotateRule(EVM_Rotate270);  } // 270
	  else
	    {
	      if ( strcmp (  str, EV_BitMapRotateRuleToName(EVM_NoRotation) ) ==  0 )
		{ gcd.SetRotateRule(EVM_NoRotation); }
	      else if ( strcmp (  str, EV_BitMapRotateRuleToName(EVM_Rotate90 ) ) ==  0 )
		{ gcd.SetRotateRule(EVM_Rotate90 ); }
	      else if ( strcmp (  str, EV_BitMapRotateRuleToName(EVM_Rotate180 ) ) ==  0 )
		{ gcd.SetRotateRule(EVM_Rotate180 ); }
	      else if ( strcmp (  str, EV_BitMapRotateRuleToName(EVM_Rotate270 ) ) ==  0 )
		{ gcd.SetRotateRule(EVM_Rotate270 ); }
	    }
	}
    }
}

void gbitmap_frame::DropSiteUpdate (  int xpos, int ypos, int modifier_key ) // user drag and drop 1-6-94 VG
{
  TR_DEBUG0( AXIS_TOOL,BIT_16,0,"axis_frame::DropSiteUpdate ()");
  const char *instr = NULL;
  bgo_frame *selectedBgo = NULL;

  if ( getDropStatus() == True )
    {
      XUndefineCursor( local_gcm->get_display(), local_coord->swid );
      XFlush( local_gcm->get_display() );
      selectedBgo = findBgo ( xpos, ypos );
      if ( selectedBgo )
	{
	  int row = selectedBgo->getAppRow();
	  int col = selectedBgo->getAppCol();
	  int udrag_row = getDragSource(EV_DRAG_ROW);
	  int udrag_col = getDragSource(EV_DRAG_COL);
	  if ( row == -1 ) {
	    set_motif_text( getCmd(), NULL );
	    // set_motif_text( helpMessages, "Incorrect destination for drag and drop operation" );
	    setDragSource ( -2, -2 );  // for drag and drop 1-6-94 VG
	   setDropStatus ( False );
	   return;
	  }
	  if ( (row == udrag_row) && (col == udrag_col) ) {
	    set_motif_text( getCmd(), NULL );
	    //            set_motif_text( helpMessages, "Mouse Button 2 = Move or Resize Cell, Mouse Button 2 + Control = Copy Operation" );
	    setDragSource ( -2, -2 );  // for drag and drop 1-6-94 VG
	    setDropStatus ( False );
	    return;
	  }
	  if ( modifier_key & ControlMask )
	    {  // copy
	      TR_DEBUG4( AXIS_TOOL,BIT_16,0,"axis_frame::DropSiteUpdate Copy from %d,%d to %d,%d", udrag_row,udrag_col,row,col);
	      instr = get_string( udrag_row, udrag_col  );
	      if ( instr ) sprintf ( paste_buffer, "%s", EV_NS(instr ));  // copy source into paste buffer
	      else paste_buffer[0] = '\0';
	      set_string ( row, col, paste_buffer  );
	      //             set_motif_text( helpMessages, "Completed Copy drag and drop operation." );
	    }
	  else
	    {  // move
	      TR_DEBUG4( AXIS_TOOL,BIT_16,0,"axis_frame::DropSiteUpdate Move from %d,%d to %d,%d ", udrag_row,udrag_col,row,col);
	      instr = get_string( udrag_row, udrag_col );
	      if ( instr ) sprintf ( paste_buffer, "%s", EV_NS(instr ));  // copy source into paste buffer
	      else paste_buffer[0] = '\0';
	      set_string ( row, col, paste_buffer  );
	      set_string ( udrag_row, udrag_col, NULL );
	      //             set_motif_text( helpMessages, "Completed Move drag and drop operation." );
	    }
	}
      set_motif_text( getCmd(), NULL );
      setDragSource ( -2, -2 );  // for drag and drop 1-6-94 VG
      setDropStatus ( False );
      update();
      draw_list();
    }
}



void got_gbm( Widget, XtPointer, XmSelectionBoxCallbackStruct *callback_data )
{
  char *string = NULL;
  XmStringGetLtoR ( callback_data->value, XmSTRING_DEFAULT_CHARSET, &string );
  bgo_frame *selectedBgo = gbFrame->getSelectedBgo();
  if ( selectedBgo )
    {
      int row = gbFrame->getSelectRow();
      int col = gbFrame->getSelectCol();
      gbFrame->set_string( row, col, string );
      gbFrame->update();
      gbFrame->draw_list();
    }
  XtFree ( string );
}

void gbitmap_frame::menu_1 ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *  )
{
    std::intptr_t number = reinterpret_cast<std::intptr_t>(client_data);
    gbitmap_frame *frame = ( gbitmap_frame *)evm_get_info_pointer ( widget );
    TR_DEBUG1( AXIS_TOOL,BIT_2,0," gbitmap_frame::menu_1(%d)", number );
    switch ( number )
    {
      case 2 :  /* find...  */
      xbmFinder = enVision_object_list(xbmFinder, mainWindow,
				      EV_MEMORY_BITMAP, (XtCallbackProc)got_gbm,
                                       "Bitmaps", // list
                                       "xBitmaps_enVisionObjectDialog" );
        break;
      default:
        break;
    }
}

void gbitmap_frame::menu_2 ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *  )
{
  int row, col;
  std::intptr_t number = reinterpret_cast<std::intptr_t>(client_data);
  bgo_frame *selectedBgo = NULL;
  gbitmap_frame  *frame = ( gbitmap_frame *)evm_get_info_pointer ( widget );
  const char *instr = NULL;

  TR_DEBUG1( AXIS_TOOL,BIT_2,0," axis_frame::menu_2 (%d) pin cell", number );
  selectedBgo = frame->getSelectedBgo();
  if ( selectedBgo )
    {
      row = frame->getSelectRow();
      col = frame->getSelectCol();
    }
  switch ( number )
    {
    case 2 :  /* copy */
      instr = frame->get_string( row, col );
      if ( instr )
	sprintf ( paste_buffer, "%s", EV_NS(instr ));
      break;
    case 3 :  /*paster */
      frame->set_string( row, col, paste_buffer );
      frame->update();
      frame->draw_list();
      break;
    case 4 :  /* insert */
      {
        EV_BitMapContainer *ibm = frame->get_object();
	if ( ibm)
	  {
	    SharedMemory::lock shmLock;
	    ibm->InsertGlobalCoords (row);
	    frame->update();
	    frame->draw_list();
	  }
      }
    break;
    case 5 :  /*delete */
      {
	EV_BitMapContainer *dbm = frame->get_object();
	if (dbm)
	  {
	    SharedMemory::lock shmLock;
	    dbm->DeleteGlobalCoords (row);
	    frame->update();
	    frame->draw_list();
	  }
      }
      break;
    default:
      break;
    }
}

void gbitmap_frame::menu_3 ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *  )
{
  int row, col;
  std::intptr_t number = reinterpret_cast<std::intptr_t>(client_data);
  bgo_frame *selectedBgo = NULL;
  gbitmap_frame *frame = ( gbitmap_frame *)evm_get_info_pointer ( widget );
  TR_DEBUG1( AXIS_TOOL,BIT_2,0," gbitmap_frame::menu_3(%d)", number );
  selectedBgo = frame->getSelectedBgo();
  if ( selectedBgo )
    {
      row = frame->getSelectRow();
      col = frame->getSelectCol();
    }
  switch ( number )
    {
    case 2 : frame->set_string( row, col, EV_BitMapFlipRuleToName(EVM_NoFlipping) ); break;  // flip - none
    case 3 : frame->set_string( row, col, EV_BitMapFlipRuleToName(EVM_FlipHorizontal) ); break;  // flip - horz
    case 4 : frame->set_string( row, col, EV_BitMapFlipRuleToName(EVM_FlipVertical) ); break;  // flip - vert
    case 5 : frame->set_string( row, col, EV_BitMapFlipRuleToName(EVM_FullFlip) ); break;  // flip - complete
    default:
      break;
    }
  frame->update();
  frame->draw_list();
}

void gbitmap_frame::menu_4 ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *  )
{
  int row, col;
  std::intptr_t number = reinterpret_cast<std::intptr_t>(client_data);
  bgo_frame *selectedBgo = NULL;
  gbitmap_frame *frame = ( gbitmap_frame *)evm_get_info_pointer ( widget );
  TR_DEBUG1( AXIS_TOOL,BIT_2,0," gbitmap_frame::menu_4(%d)", number );
  selectedBgo = frame->getSelectedBgo();
  if ( selectedBgo )
    {
      row = frame->getSelectRow();
      col = frame->getSelectCol();
    }
  switch ( number )
    {
    case 2 : frame->set_string( row, col, EV_BitMapRotateRuleToName(EVM_NoRotation) );  break;  // rotate - no
    case 3 : frame->set_string( row, col, EV_BitMapRotateRuleToName(EVM_Rotate90) );  break;  // rotate - 90
    case 4 : frame->set_string( row, col, EV_BitMapRotateRuleToName(EVM_Rotate180) );  break;  // rotate - 180
    case 5 : frame->set_string( row, col, EV_BitMapRotateRuleToName(EVM_Rotate270) );  break;  // rotate - 270
    default:
      break;
    }
  frame->update();
  frame->draw_list();
}
