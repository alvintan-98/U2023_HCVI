////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 1993 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    Trillium reserves all rights, title and interest with respect to copying,   //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
// 9-93 VG

#ifndef _xbin_hxx_
#include <xbin.hxx>
#endif

int get_contrasting_fg ( int gcm_color_index ); // 9-24-93 VG, in bgo.cxx
int get_site_fg ( int gcm_color_index ); // 1-6-00 VG

xbin::xbin( COORD *system, Gcm *GCm ) : bgo_frame ( system, GCm  )
{
    setType ( BGO_FRAME_TYPE + 1  );
    setFont ( GCM_FONT_1 );
    identity[ TEXT_COLOR ] =   0;
    identity[ BORDER_COLOR ] = 0;
    identity[ RO_COLOR ] =     1;
    identity[ SELECT_COLOR ] = 1;
    identity[ ERROR_COLOR ] =  1;
    identity[ BIN_COLOR ] = -1;
}


void xbin::resetSafe()
{
   identity[BGO_SAFE] = False;       // make bgo undisplayable
   identity[BGO_SELECT_DISABLE] = 0; // not disabled
   identity[BGO_SELECT] = 0;         // unselected
   identity[BIN_COLOR] = -1;         // clear bin color
   labelString ( NULL );             // fast dump of string
   identity[BGO_RBFLAG] = 0;  // 2-14-94 VG, happy birthday to me?
}


void xbin::display (int x_entry, int y_entry )    // final displayer in chain
{
  if ( identity[BGO_SAFE] == False ) return;  // turn off bgo
  Rect[0].x = x_entry;
  Rect[0].y = y_entry;
  Rect[0].width = Cso->sX(identity[BGO_EX]) + 1;
  Rect[0].height = Cso->sY(identity[BGO_EY]) + 1;         // calculate extents at this scale


  XSetClipRectangles( Gcmo->get_display(), (GC)Gcmo->get_GC(4), 0, 0, Rect, 1, Unsorted );

  if ( identity[BGO_SELECT_DISABLE] > 0 )
  {
     XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( identity[RO_COLOR] ) );
     XFillRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4), Rect, 1 );
     XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( identity[TEXT_COLOR] ) );
  }
  else if ( identity[BGO_SELECT] == 1 )
  {
     XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( identity[SELECT_COLOR] ) );
     XFillRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4), Rect, 1 );
     XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( identity[TEXT_COLOR] ) );
  }
  else if ( identity[BIN_COLOR] != -1 )
  {
     XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( (identity[BIN_COLOR] + 6) ) );
     XFillRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4), Rect, 1 );
     XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), get_contrasting_fg ( (identity[BIN_COLOR] + 6) ) );
  }
  else
  {
     XClearArea ( Gcmo->get_display(), Cso->swid, x_entry, y_entry, Rect[0].width, Rect[0].height, False );
     XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( identity[TEXT_COLOR] ) );
  }

   if ( buffer[0] != '\0' )
   {
      Gcmo->change_font_in_gc ( identity[BGO_FONT], 4 );   // change font in GC3
      XDrawString ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4),
       x_entry+4,  y_entry + Rect[0].height - Gcmo->get_font_descent( identity[BGO_FONT] ) - 3,
              buffer, strlen(buffer) );
   }

   XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( identity[BORDER_COLOR] ) ); //  bottom shadow
   XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4),
         Rect[0].x,
         Rect[0].y+Rect[0].height-2,
         Rect[0].x+Rect[0].width-2,
         Rect[0].y+Rect[0].height-2 );// bottom side
   XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4),
         Rect[0].x+Rect[0].width-2,
         Rect[0].y,
         Rect[0].x+Rect[0].width-2,
         Rect[0].y+Rect[0].height-2 );// Right side
}

ybin::ybin( COORD *system, Gcm *GCm ) : bgo_frame ( system, GCm  )
{
  setType ( BGO_NORMAL_TYPE );
  setFont ( GCM_FONT_1 );
  identity[ TEXT_COLOR ] =   0;
  identity[ BORDER_COLOR ] = 0;
  identity[ RO_COLOR ] =     1;
  identity[ SELECT_COLOR ] = 1;
  identity[ SELECT_STATE ] = 0;
  identity[ BIN_COLOR ] = -1;
}

void ybin::display (int x_entry, int y_entry )    // final displayer in chain
{
  XPoint shape[5];
  int delta = 0, points = 4;

  if ( identity[BGO_SAFE] == False ) return;  // turn off bgo
  Rect[0].x = x_entry;
  Rect[0].y = y_entry;
  Rect[0].width = Cso->sX(identity[BGO_EX]) + 1;
  Rect[0].height = Cso->sY(identity[BGO_EY]) + 1;         // calculate extents at this scale

  XSetClipRectangles( Gcmo->get_display(), (GC)Gcmo->get_GC(4), 0, 0, Rect, 1, Unsorted );

  if ( identity[BGO_SELECT_DISABLE] > 0 )
  {
     XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( identity[RO_COLOR] ) );
     XFillRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4), Rect, 1 );
  }
  else if ( identity[BGO_SELECT] == 1 )
  {
     XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( identity[SELECT_COLOR] ) );
     XFillRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4), Rect, 1 );
  }
  else if ( identity[BIN_COLOR] >= 0 )
  {
     XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color(  identity[BIN_COLOR] ) );
     XFillRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4), Rect, 1 );
  }
  else
  {
     XClearArea ( Gcmo->get_display(), Cso->swid, x_entry, y_entry, Rect[0].width, Rect[0].height, False );
  }
  XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( identity[BORDER_COLOR] ) ); //  bottom shadow
  XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4), Rect[0].x, Rect[0].y+Rect[0].height-2,
         Rect[0].x+Rect[0].width-2, Rect[0].y+Rect[0].height-2 );// bottom side
  XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4), Rect[0].x+Rect[0].width-2, Rect[0].y,
         Rect[0].x+Rect[0].width-2, Rect[0].y+Rect[0].height-2 );// Right side

  if ( setType(BGO_QUERY) == BGO_RADIO_TYPE )  // draw diamond, look at state
  {
     Rect[0].x = x_entry + 4;
     Rect[0].y = y_entry + 4;
     Rect[0].width = ( Rect[0].height / 2 );  // make it square ( not!)
     Rect[0].height = Rect[0].width;
     delta = Rect[0].width / 2 + 1;
     if ( GetSelectState() ) // draw it selected red filled
        XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( 17 ) );
      else XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( identity[RO_COLOR] ) );
     shape[0].x = Rect[0].x + delta;
     shape[0].y = Rect[0].y;                    // top vertex
     shape[1].x = Rect[0].x + ( delta * 2 );
     shape[1].y = Rect[0].y + delta; // right vertex
     shape[2].x = shape[0].x;
     shape[2].y = Rect[0].y + ( delta * 2 );    // bottom vertex
     shape[3].x = Rect[0].x;
     shape[3].y = shape[1].y; // left vertex
     shape[4].x = shape[0].x;
     shape[4].y = shape[0].y;                    // top vertex
     XFillPolygon ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4), (XPoint*)shape, points, Convex, CoordModeOrigin );
     XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( identity[BORDER_COLOR] ) ); //  bottom shadow
     XDrawLines ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4), (XPoint*)shape, points+1, CoordModeOrigin );
     shape[0].y = shape[0].y + 1;   // top vertex
     shape[1].x = shape[1].x - 1;
     shape[2].y = shape[2].y - 1;    // bottom vertex
     XDrawLines ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4), (XPoint*)shape, 3, CoordModeOrigin );
       // inset shadows
  }
  else if ( setType(BGO_QUERY) == BGO_CHECK_TYPE )  // draw check button, text, look at state
  {
     if ( buffer[0] != '\0' )
     {
        Gcmo->change_font_in_gc ( identity[BGO_FONT], 4 );   // change font in GC3
        XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( identity[TEXT_COLOR] ) );
        XDrawString ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4),
         x_entry+ ( Rect[0].height / 2 ) +8 ,
          y_entry + Rect[0].height - Gcmo->get_font_descent( identity[BGO_FONT] ) - 3,
              buffer, strlen(buffer) );
     }
     Rect[0].x = x_entry + 4;
     Rect[0].y = y_entry + 4;
     Rect[0].width = ( Rect[0].height / 2 );  // make it square
     Rect[0].height = Rect[0].width;
     if ( GetSelectState() ) // draw it selected
        XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( 17 ) );
      else  XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( identity[RO_COLOR] ) );

     XFillRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4), Rect, 1 );
     // black border
     XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( identity[BORDER_COLOR] ) ); //  bottom shadow
     XDrawRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4), Rect, 1 );
     Rect[0].width = Rect[0].width - 1;
     Rect[0].height = Rect[0].height -1;
     XDrawRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4), Rect, 1 );
  }
  else  // draw text and background color ...
  {
     if ( buffer[0] != '\0' )
     {
        Gcmo->change_font_in_gc ( identity[BGO_FONT], 4 );   // change font in GC3
        if ( identity[BIN_COLOR] >= 0 )
           XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color(  get_site_fg (identity[BIN_COLOR]) ) );
        else
           XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( identity[TEXT_COLOR] ) );
        XDrawString ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4),
         x_entry+4,  y_entry + Rect[0].height - Gcmo->get_font_descent( identity[BGO_FONT] ) - 3,
              buffer, strlen(buffer) );
     }
   }

}


void ybin::resetSafe()
{
   identity[BGO_SAFE] = False;       // make bgo undisplayable
   identity[BGO_SELECT_DISABLE] = 0; // not disabled
   identity[BGO_SELECT] = 0;         // unselected
   identity[BIN_COLOR] = -1;         // clear bin color
   labelString ( NULL );             // fast dump of string
   identity[BGO_RBFLAG] = 0;  // 2-14-94 VG, happy birthday to me?
   identity[ SELECT_STATE ] = 0;
   setType (BGO_NORMAL_TYPE);
}

int ybin::GetSelectState () // 10-27-94 VG
{
   return ( identity[ SELECT_STATE ]  );
}

