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
// 7-9-93 VG

#ifndef _xbin_hxx_
#include <xbin.hxx>
#endif

special_bgo::special_bgo( COORD *system, Gcm *GCm ) :
	bgo_frame ( system, GCm  )
{
	setType ( BGO_FRAME_TYPE + 1  );
        setFont ( GCM_TEXT_FONT );
}

void special_bgo::resetSafe()
{
   identity[BGO_SAFE] = False;       // make bgo undisplayable
   identity[BGO_SELECT_DISABLE] = 0; // not disabled
   identity[BGO_SELECT] = 0;         // unselected
   identity[BGO_19] = 0;             // clear expr "special" display
   identity[BGO_20] = 0;             // clear header display LTXun24902 01-21-2004 MEM
   labelString ( NULL );             // fast dump of string
}

void special_bgo::display (int x_entry, int y_entry )    // final displayer in chain
{  

  if ( identity[BGO_SAFE] == False ) return;  // turn off bgo
  Rect[0].x = x_entry;
  Rect[0].y = y_entry;
  Rect[0].width = Cso->sX(identity[BGO_EX]) + 1;
  Rect[0].height = Cso->sY(identity[BGO_EY]) + 1;         // calculate extents at this scale

  XSetClipRectangles( Gcmo->get_display(), (GC)Gcmo->get_GC(4), 0, 0, Rect, 1, Unsorted );

  if ( identity[BGO_SELECT_DISABLE] > 0 )  // is selection ability turned off ?
  {
     XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( identity[BGO_SELECT_DISABLE]  ) );
     XFillRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4), Rect, 1 );
  }
  else if ( identity[BGO_SELECT] > 0 ) // is it selected ?
  {
    XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( GCM_CELL_SELECT ) );
    XFillRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4), Rect, 1 );
  }
  else if ( identity[BGO_20] > 0 ) // is it the first cell in a data column? LTXun24902 01-21-2004 MEM
  {
    XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( identity[BGO_20] ) );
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
       XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( identity[BGO_FG] ) );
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
  }

  XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( GCM_CELL_BORDER ) );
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

   if ( getIdentity(BGO_19) )
   {
      int off = 2;
      XDrawLine ( Gcmo->get_display(), Cso->swid,  (GC)Gcmo->get_GC(4),    // bottom side
         Rect[0].x + off, Rect[0].y+Rect[0].height-1 - 2*off,
         Rect[0].x+Rect[0].width-1 - 2*off,Rect[0].y+Rect[0].height-1 - 2*off );
      XDrawLine ( Gcmo->get_display(), Cso->swid,  (GC)Gcmo->get_GC(4),    // Right side
         Rect[0].x+Rect[0].width-1 - 2*off , Rect[0].y + off,
         Rect[0].x+Rect[0].width-1 - 2*off , Rect[0].y+Rect[0].height-1 - 2*off );
      XDrawLine( Gcmo->get_display(),Cso->swid, (GC)Gcmo->get_GC(4),       //left side
         Rect[0].x + off, Rect[0].y + off,
         Rect[0].x + off, Rect[0].y+Rect[0].height-1 - 2*off );
      XDrawLine( Gcmo->get_display(),Cso->swid, (GC)Gcmo->get_GC(4),       //top side
         Rect[0].x + off, Rect[0].y + off,
         Rect[0].x+Rect[0].width - 1 - 2*off, Rect[0].y + off);
   }

}

