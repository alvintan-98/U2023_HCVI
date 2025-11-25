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
// 4-3-93 VG
// 930823mft  added initializing constructor, deep copy operator=
// 9-13-93 VG added BGOName, cxc drawing support.
// 1-11-94 VG added qualifyDragSelection() for matrix_frame drag and drop
//

#ifndef _bgo_frame_hxx_
#include <bgo_frame.hxx>
#endif

bgo_frame::bgo_frame( COORD *system, Gcm *GCm ) : Bgo ( system, GCm  ) 
{                                      
    setType ( BGO_FRAME_TYPE  ); 
    setFont ( GCM_FONT_0 );
    setColors( GCM_BLACK, GCM_WHITE );
    local_pixmap = None;
    buffer[0] = '\0';
    identity[BGO_SAFE] = False; // safe
    identity[BGO_VIEW_MODE] = 0; // expr-value flag
    identity[BGO_APP_COL] = -1; // app col
    identity[BGO_APP_ROW] = -1; // app row
    identity[BGO_ICON_WIDTH] = 48; // default 
    identity[BGO_ICON_HEIGHT] = 48; // default 
}    

bgo_frame::bgo_frame( bgo_frame& src): Bgo (  src)
{
    labelString( src.getLabelString() );
    setPixmap( src.getPixmap(), src.getIconWidth(), src.getIconHeight() );
}

bgo_frame& bgo_frame::operator=(bgo_frame& src)
{
    if( this != &src) {
	labelString( src.getLabelString() ); // copy the string across to buffer.
	setPixmap( src.getPixmap(), src.getIconWidth(), src.getIconHeight() );
    }
    return *this;
}

int bgo_frame::qualifyDragSelection( int x_pixel, int y_pixel ) // 1-11-94 VG 
{
    int x = Cso->sX( identity[BGO_X] - Cso->tX() );
    int y = Cso->sY( identity[BGO_Y] - Cso->tY() ); 
    int x1 = x + Cso->sX(identity[BGO_EX]); 
    int y1 = y + Cso->sY(identity[BGO_EY]);
    int zone = CAPTURE_ZONE_SIZE;

    if ( CAPTURE_ZONE_SIZE * 4 > yExt() ) // to help drag&drop 1-31-94 VG
       zone = CAPTURE_ZONE_SIZE / 4;      // if 1/2 the area isnt enought, well do 3/5ths

    if ( x_pixel > x + zone && x_pixel < x1 - zone 
          && y_pixel > y + zone && y_pixel < y1 - zone ) 
        return ( NO_RESIZE_ZONE );        // the middle of the bgo 
    else  return ( BOTTOM_RESIZE_ZONE );  // somewhere else, probably the bottom...
}

int bgo_frame::reportResizeZone ( int x_pixel, int y_pixel )  // reports which resize zone the cursor is in. 6-17-93 VG
{
    int x = Cso->sX( identity[BGO_X] - Cso->tX() );  // WORLD COORD TRANSLATION
    int y = Cso->sY( identity[BGO_Y] - Cso->tY() ); 
    int x1 = x + Cso->sX(identity[BGO_EX]); 
    int y1 = y + Cso->sY(identity[BGO_EY]);
    int halfy = y;

    if (  Cso->sY(identity[BGO_EY]) > 12 )  // to make grabbing the "bottom" easier in minimized rows. 
       halfy = y + ( Cso->sY(identity[BGO_EY]) / 2 );

	// LTXtr15506  BB 3/98                ----------V--  needed to include boundary
    if ( x_pixel >= x1 - CAPTURE_ZONE_SIZE  && x_pixel <= x1 ) // matched RIGHT_RESIZE_ZONE
        return ( RIGHT_RESIZE_ZONE );
    else if ( x_pixel >= x && x_pixel < x + CAPTURE_ZONE_SIZE ) // matched LEFT_RESIZE_ZONE
        return ( LEFT_RESIZE_ZONE );
    else if ( x_pixel > x + CAPTURE_ZONE_SIZE && x_pixel < x1 - CAPTURE_ZONE_SIZE && y_pixel > halfy ) // matched BOTTOM_RESIZE_ZONE
        return ( BOTTOM_RESIZE_ZONE );
    else  return ( TOP_RESIZE_ZONE );  // must be the bottom !
}

void bgo_frame::configureBgo ( int xpos, int ypos, int width, int height )
{
   setWCXY ( xpos, ypos );
   setSize ( width, height );
}

void bgo_frame::resizeBgo ( int width, int height )
{
   setSize ( width, height );
}

void bgo_frame::moveBgo ( int xpos, int ypos )
{
   setWCXY ( xpos, ypos );
}

void bgo_frame::labelString ( const char *string )
{
  if ( string == NULL ) buffer[0] = '\0';
  else if( strlen( string ) < BGO_LABEL_LENGTH )
     strcpy( buffer, string );
  else
  {
     strncpy( buffer, string, BGO_LABEL_LENGTH - 1 );
     buffer[ BGO_LABEL_LENGTH - 1 ] = '\0';
  }
}

void bgo_frame::setPixmap ( Pixmap pixmap, int width, int height )
{
  local_pixmap = pixmap;
  identity[BGO_ICON_WIDTH] = width; 
  identity[BGO_ICON_HEIGHT] = height; 
}

char* bgo_frame::getLabelString() {  return (buffer); }
Pixmap bgo_frame::getPixmap() { return (local_pixmap); }
void bgo_frame::setValueExpr ( int mode ) { identity[BGO_VIEW_MODE] = mode; } // 4-11-93 VG
int bgo_frame::getValueExpr() { return ( identity[BGO_VIEW_MODE] ); } 
void bgo_frame::setAppRow( int row ) { identity[BGO_APP_ROW] = row; }
void bgo_frame::setAppCol( int column ) { identity[BGO_APP_COL] = column; }
int bgo_frame::getAppRow() { return ( identity[BGO_APP_ROW] ); }
int bgo_frame::getAppCol() { return (identity[BGO_APP_COL]  ); }
void bgo_frame::setSafe() { identity[BGO_SAFE] = True; }
int bgo_frame::getSafe() { return ( identity[BGO_SAFE] ); } 
int bgo_frame::getIconWidth() { return ( identity[BGO_ICON_WIDTH] ); } 
int bgo_frame::getIconHeight() { return ( identity[BGO_ICON_HEIGHT] ); } 

void bgo_frame::setAppCoord ( int row, int column )
{
   identity[BGO_APP_ROW] = row;
   identity[BGO_APP_COL] = column;
}

bool bgo_frame::isInCoord ( int row, int column )//AA.
{
   return (identity[BGO_APP_ROW] == row && identity[BGO_APP_COL] == column);
}

void bgo_frame::resetSafe() 
{
   identity[BGO_SAFE] = False;       // make bgo undisplayable
   identity[BGO_SELECT_DISABLE] = 0; // not disabled
   identity[BGO_SELECT] = 0;         // unselected
   labelString ( NULL );             // fast dump of string
}

void bgo_frame::display (int x_entry, int y_entry )    // final displayer in chain
{  
  if ( identity[BGO_SAFE] == False ) return;  // turn off bgo
  Rect[0].x = x_entry;
  Rect[0].y = y_entry;
  Rect[0].width = Cso->sX(identity[BGO_EX]) + 1; 
  Rect[0].height = Cso->sY(identity[BGO_EY]) + 1;         // calculate extents at this scale

  XSetClipRectangles( Gcmo->get_display(), (GC)Gcmo->get_GC(4), 0, 0, Rect, 1, Unsorted ); 

  if ( identity[BGO_SELECT_DISABLE] > 0 )  // is selection ability turned off ?
  {
    XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( identity[BGO_FG] ) );
    XFillRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4), Rect, 1 );
  }
  else if ( identity[BGO_SELECT] > 0 ) // is it selected ?
  { 
    XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( identity[BGO_FG] ) );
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
           x_entry+4, y_entry + Rect[0].height - Gcmo->get_font_descent( identity[BGO_FONT] ) - 3, 
             cxc_name, strlen(cxc_name) ); 
     }
     else  // just draw whatever is in there
     {
        if ( BGOName != NULL ) XDrawString ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4),
          x_entry+4, y_entry + Rect[0].height - Gcmo->get_font_descent( identity[BGO_FONT] ) - 3, 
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
     if ( local_pixmap != None )
       XCopyArea( Gcmo->get_display(), local_pixmap, Cso->swid, (GC)Gcmo->get_GC(4),
         0, 0, identity[BGO_ICON_WIDTH], identity[BGO_ICON_HEIGHT], x_entry+3, y_entry+3 );  // do icon
//      else // icon not avaliable, draw something... 4-14-93 VG
//      {
//        XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( identity[BGO_FG] ) );
//        XFillRectangle ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4), x_entry+13, y_entry+3, Rect[0].height-5, Rect[0].height-5 );
//      }
  }


  if ( identity[BGO_SELECT] > 0 || identity[BGO_SELECT_DISABLE] > 0 )  // is it selected or disabled ?
    XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( identity[BGO_BG] ) );
   else XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( identity[BGO_FG]) );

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



