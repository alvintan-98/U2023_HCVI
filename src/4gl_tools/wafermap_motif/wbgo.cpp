////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 1994 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////

#ifndef _WBGO_hxx_
#endif

#ifndef _wafer_list_hxx_
#include <wlist.hxx>
#endif

#define CELL_EXTENT 90

int getSoftBinColorIndex ( int softbin_numer );  //r5.6.LTXtr05168,  5-8-96 VG

wafer_bgo::wafer_bgo( COORD *system, Gcm *GCm )
		    : Bgo ( system, GCm  )
{
  setType ( WAFERMAP_DIE );
  setFont ( GCM_FONT_2 );
  text_color = 2;
  border_color = 3;
  vwp = NULL;
  identity[BGO_23] = 0; // in progress flag
  identity[BGO_FG] = 9;
  setSize ( CELL_EXTENT, CELL_EXTENT );
  // result_color = 9;
  // result_state = -1;
  // wafer_x = -32768;
  // wafer_y = -32768;
  // serial_num = 0;
}


// void wafer_bgo::set_result ( int color_index, char *text ) // die background color
// {
//   if ( color_index != result_color ) identity[BGO_23] = 1; // tag as changed
//   result_color = color_index;
//   if ( text && getName() )
//     {
//       if ( strcmp ( text, getName()) != 0 ) identity[BGO_23] = 1; // tag as changed
//     }
//   else  
//     identity[BGO_23] = 1; // tag as changed
//   setName(text);
// }



// void wafer_bgo::enter_die ( int x_coord, int y_coord, int ser_num, int result )
// {
//   if ( result_state != result ) identity[BGO_23] = 1; // tag as changed
//   if ( wafer_x != x_coord ) identity[BGO_23] = 1; // tag as changed
//   if ( wafer_y != y_coord ) identity[BGO_23] = 1; // tag as changed
//   if ( serial_num != ser_num ) identity[BGO_23] = 1; // tag as changed
//     result_state = result;  // cache waferpoint info
//     wafer_x = x_coord;       // cache waferpoint info
//     wafer_y = y_coord;       // cache waferpoint info
//     serial_num = ser_num;    // cache waferpoint info
// }


int wafer_bgo::get_wafer_x() 
{
  if (vwp)
    return vwp->get_xcoord();
  return -1;
}

int wafer_bgo::get_wafer_y() 
{
   if (vwp)
    return vwp->get_ycoord();
  return -1;
}

void wafer_bgo::set_vwp ( virtual_wp *vx )
{
  vwp = vx;
}

virtual_wp *wafer_bgo::get_vwp()
{
  return vwp;
}

int wafer_bgo::lookup_wafer ( int x_coord, int y_coord )
{
  if (vwp)
    return vwp->check_coord ( x_coord,y_coord );
  
  return ( False );
}

// int wafer_bgo::diff_die ( int x_coord, int y_coord, int ser_num, int result )
// {
//   if ( (x_coord==wafer_x) && (y_coord==wafer_y) )
//     {
//         if ( ( ser_num == serial_num ) && (result == result_state))  return ( DIFF_DIE_SAME );
//         else return ( DIFF_DIE_CHANGED );
//     }
//     else return ( DIFF_NOT_DIE  );
// }


void wafer_bgo::display ( int x_entry, int y_entry )    // final displayer in chain
{  
  if (vwp)
    {
      Rect[0].x = x_entry;
      Rect[0].y = y_entry;
      Rect[0].width = Cso->sX(identity[BGO_EX]) + 1; 
      Rect[0].height = Cso->sY(identity[BGO_EY]) + 1;         // calculate extents at this scale
      
      if ( Rect[0].height < 1 ) Rect[0].height = 1; // scaling protection
      
      XSetClipRectangles( Gcmo->get_display(), (GC)Gcmo->get_GC(4), 0, 0, Rect, 1, Unsorted );  // clip it
      
      if ( identity[BGO_23] == 1 ) // in progress
	XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( 5 ) );
      else
	XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( identity[BGO_FG] ) );
      XFillRectangle ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4), // fill background with a color
		       Rect[0].x, Rect[0].y, Rect[0].width-1, Rect[0].height-1 );
      
      XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( border_color ) );
      XDrawRectangle ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4), // fill background with a color
		       Rect[0].x, Rect[0].y, Rect[0].width-1, Rect[0].height-1 );
      
      if ( getName() )
	{
	  int slen = 0, twidth = 0, tpos = 0, hpos = 0; 
	  XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( text_color ) ); 
	  Gcmo->change_font_in_gc ( identity[BGO_FONT], GCM_4 );   // set text font
	  slen = strlen( getName() );
	  twidth = XTextWidth ( Gcmo->get_font (identity[BGO_FONT]), getName(), slen ); // text width
	  if ( twidth < int (Rect[0].width) )
	    tpos = int ( Rect[0].width - twidth ) / 2;  // attempt to center
	  else tpos = 4;  // can't center, left justify & clip it
	  
	  if (Rect[0].width < 8 ) // too small - dont do text!
	    return;
	  hpos = int( Rect[0].height / 2 ) + ( Gcmo->get_font_height(identity[BGO_FONT]) / 2 );
	  XDrawString ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4),
			x_entry + tpos, y_entry + hpos,  // position text
			getName(), slen );    // draw the text
	}
    }   
}



