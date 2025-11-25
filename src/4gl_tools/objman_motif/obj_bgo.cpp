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

#ifndef _obj_bgo_hxx_
#include <obj_bgo.hxx>
#endif

extern Pixmap folderopen_pixmap, folderclose_pixmap, file_pixmap; 

//        ######
//  ##### #     #   ####    ####
//    #   #     #  #    #  #    #
//    #   ######   #       #    #
//    #   #     #  #  ###  #    #
//    #   #     #  #    #  #    #
//    #   ######    ####    ####

tBgo::tBgo(COORD *system, Gcm *GCm) 
	  : bgo_frame(system, GCm)
{
      setType(BGO_FRAME_TYPE + 1);
      setFont(GCM_FONT_1);
}


// reconditions bgos back to a default state for reuse
void tBgo::resetSafe()
{
  identity[BGO_SAFE] = False;       // make bgo undisplayable
  identity[BGO_SELECT_DISABLE] = 0; // not disabled
  identity[BGO_SELECT] = 0;         // unselected
  identity[BGO_FG] = COLOR_TEXT;  
  identity[BGO_BG] = COLOR_BG; 
  identity[BGO_21] = 0; // has next 
  identity[BGO_22] = 0; // folder or file
  identity[BGO_23] = 0; // level
  labelString(NULL);                // fast dump of string
  setName(NULL);
}

void tBgo::display(int x_entry, int y_entry)
{
  if (identity[BGO_SAFE] == False) return;  // turn off bgo
  Rect[0].x = x_entry;
  Rect[0].y = y_entry;
  Rect[0].width = Cso->sX(identity[BGO_EX]) + 1;
  Rect[0].height = Cso->sY(identity[BGO_EY]) + 1;
  
  XSetClipRectangles(Gcmo->get_display(), (GC)Gcmo->get_GC(4),
		     0, 0, Rect, 1, Unsorted);
  
  if (identity[BGO_SELECT_DISABLE] > 0) // selection ability turned off
    {  
      XSetForeground(Gcmo->get_display(),
		     (GC)Gcmo->get_GC(4), Gcmo->get_color(COLOR_RO));
      XFillRectangles(Gcmo->get_display(),
		      Cso->swid, (GC)Gcmo->get_GC(4), Rect, 1);
    }
  else if (identity[BGO_SELECT] > 0) // cell is selected
    {
      XSetForeground(Gcmo->get_display(),
		     (GC)Gcmo->get_GC(4), Gcmo->get_color( COLOR_SELECT) );  //identity[BGO_FG])); /// COLOR_SELECT) );
      XFillRectangles(Gcmo->get_display(),
		      Cso->swid, (GC)Gcmo->get_GC(4), Rect, 1);
    }
  else  // just clear the cell to parent widget background color.
    XClearArea(Gcmo->get_display(), Cso->swid,
	       x_entry, y_entry, Rect[0].width, Rect[0].height, False);
  
  
  XSetForeground(Gcmo->get_display(),  // color if pixmaps are avaliable
		 (GC)Gcmo->get_GC(4), Gcmo->get_color(identity[BGO_FG]));
  Gcmo->change_font_in_gc(identity[BGO_FONT], 4); // change font in GC3
  
  // identity[BGO_21] is the indicator w/h
  // identity[BGO_23] is the folder | file tag
  // identity[BGO_23] is the 'depth' of the row
  
  switch ( identity[BGO_22] ) // folder marker selections
    {
    case TF_TREE_FOLDER_NONE :
      XSetForeground(Gcmo->get_display(),
		     (GC)Gcmo->get_GC(4), Gcmo->get_color(COLOR_TEXT ));
      if ( file_pixmap != None )
        XCopyArea( Gcmo->get_display(), file_pixmap, Cso->swid, (GC)Gcmo->get_GC(4),
		   0, 0, ICON_SIDE_SIZE, ICON_SIDE_SIZE,
		   x_entry+ (LEVEL_QUANTA * identity[BGO_23]),
		   y_entry+ 2 );  // do icon
      else {
	XDrawString(Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4),
		    x_entry+ 4 + (LEVEL_QUANTA * identity[BGO_23]),
		    y_entry + Rect[0].height - Gcmo->get_font_descent(identity[BGO_FONT]) - 6,
		    ".", strlen("."));
      }
      break;
    case TF_TREE_FOLDER_CLOSED:  
      if ( folderclose_pixmap != None )
	XCopyArea( Gcmo->get_display(), folderclose_pixmap, Cso->swid, (GC)Gcmo->get_GC(4),
		   0, 0, ICON_SIDE_SIZE, ICON_SIDE_SIZE, // do icon
		   x_entry+ (LEVEL_QUANTA * identity[BGO_23]),
		   y_entry+ 2 );  // do icon
      else  
	{
	  XDrawLine(Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4),
		    Rect[0].x+  (LEVEL_QUANTA * identity[BGO_23]) + 1,
		    Rect[0].y + Rect[0].height - Gcmo->get_font_height(identity[BGO_FONT]) - 6 ,
		    Rect[0].x+ (LEVEL_QUANTA * (identity[BGO_23]+1)),
		    Rect[0].y + Rect[0].height - Gcmo->get_font_height(identity[BGO_FONT]) - 6 );  // top
	  
	  XDrawLine(Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4),
		    Rect[0].x+ (LEVEL_QUANTA * identity[BGO_23]) + 1,
		    Rect[0].y + Rect[0].height - Gcmo->get_font_height(identity[BGO_FONT]) - 6,
		    Rect[0].x + (LEVEL_QUANTA * identity[BGO_23]) + 1,
		    Rect[0].y + Rect[0].height - Gcmo->get_font_descent(identity[BGO_FONT]) - 3 );  //left
	  
	  XDrawString(Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4),
		      x_entry+ 3 + (LEVEL_QUANTA * identity[BGO_23]),
		      y_entry + Rect[0].height - Gcmo->get_font_descent(identity[BGO_FONT]) - 5,
		      ">", strlen(">"));
	  
	  XSetForeground(Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color(identity[BGO_BG]));
	  
	  XDrawLine(Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4),
		    Rect[0].x+  (LEVEL_QUANTA * identity[BGO_23])  + 1,
		    Rect[0].y+ Rect[0].height - Gcmo->get_font_descent(identity[BGO_FONT]) - 3,
		    Rect[0].x+ (LEVEL_QUANTA * (identity[BGO_23]+1)),
		    Rect[0].y+ Rect[0].height - Gcmo->get_font_descent(identity[BGO_FONT]) - 3 );  // bot
	  
	  XDrawLine(Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4),
		    Rect[0].x + (LEVEL_QUANTA * (identity[BGO_23]+1)),
		    Rect[0].y + Rect[0].height - Gcmo->get_font_height(identity[BGO_FONT]) - 6,
		    Rect[0].x + (LEVEL_QUANTA * (identity[BGO_23]+1)),
		    Rect[0].y + Rect[0].height - Gcmo->get_font_descent(identity[BGO_FONT]) - 3 );   // right
	}
      break;
    case TF_TREE_FOLDER_OPENED:  
      if ( folderopen_pixmap != None )
        XCopyArea( Gcmo->get_display(), folderopen_pixmap, Cso->swid, (GC)Gcmo->get_GC(4),
		   0, 0, ICON_SIDE_SIZE, ICON_SIDE_SIZE,  // do icon
		   x_entry+ (LEVEL_QUANTA * identity[BGO_23]),
		   y_entry+ 2 );  // do icon
      else
	{
	  XDrawLine(Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4),
		    Rect[0].x+  (LEVEL_QUANTA * identity[BGO_23])  + 1,
		    Rect[0].y + Rect[0].height - Gcmo->get_font_height(identity[BGO_FONT]) - 6 ,
		    Rect[0].x+ (LEVEL_QUANTA * (identity[BGO_23]+1)),
		    Rect[0].y + Rect[0].height - Gcmo->get_font_height(identity[BGO_FONT]) - 6 );  // top
	  
	  XDrawLine(Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4),
		    Rect[0].x+ (LEVEL_QUANTA * identity[BGO_23]) + 1,
		    Rect[0].y + Rect[0].height - Gcmo->get_font_height(identity[BGO_FONT]) - 6,
		    Rect[0].x + (LEVEL_QUANTA * identity[BGO_23]) + 1,
		    Rect[0].y + Rect[0].height - Gcmo->get_font_descent(identity[BGO_FONT]) - 3 );  //left
	  
	  XDrawString(Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4),
		      x_entry+ 3 + (LEVEL_QUANTA * identity[BGO_23]),
		      y_entry + Rect[0].height -  Gcmo->get_font_descent(identity[BGO_FONT]) - 5,
		      "v", strlen("v"));
	  
	  XSetForeground(Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color(identity[BGO_BG]));
	  
	  XDrawLine(Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4),
		    Rect[0].x+  (LEVEL_QUANTA * identity[BGO_23]) + 1,
		    Rect[0].y+ Rect[0].height - Gcmo->get_font_descent(identity[BGO_FONT]) - 3,
		    Rect[0].x+ (LEVEL_QUANTA * (identity[BGO_23]+1)),
		    Rect[0].y+ Rect[0].height - Gcmo->get_font_descent(identity[BGO_FONT]) - 3 );  // bot
	  
	  XDrawLine(Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4),
		    Rect[0].x + (LEVEL_QUANTA * (identity[BGO_23]+1)),
		    Rect[0].y + Rect[0].height - Gcmo->get_font_height(identity[BGO_FONT]) - 6,
		    Rect[0].x + (LEVEL_QUANTA * (identity[BGO_23]+1)),
		    Rect[0].y + Rect[0].height - Gcmo->get_font_descent(identity[BGO_FONT]) - 3 );   // right
	}
      break;
    default :
      break;
    }
  
  if ( identity[BGO_SELECT_DISABLE] > 0 ) // a ro cell text color
    XSetForeground(Gcmo->get_display(),
		   (GC)Gcmo->get_GC(4), Gcmo->get_color(identity[BGO_FG]));
  else if (identity[BGO_SELECT] > 0) // selected or disabled
    XSetForeground(Gcmo->get_display(),
		   (GC)Gcmo->get_GC(4), Gcmo->get_color(identity[BGO_BG]));
  else // not selected
    XSetForeground(Gcmo->get_display(),
		   (GC)Gcmo->get_GC(4), Gcmo->get_color(identity[BGO_FG]));
  
  if (getName() )
    XDrawString(Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4),
      x_entry+ 4 + ( identity[BGO_22] == TF_TREE_NA ? 0: LEVEL_QUANTA ) + (LEVEL_QUANTA * identity[BGO_23]),
		y_entry + Rect[0].height -
		Gcmo->get_font_descent(identity[BGO_FONT]) - 3,
		getName(), strlen(getName()));
 

  XSetForeground(Gcmo->get_display(),
		 (GC)Gcmo->get_GC(4), Gcmo->get_color(identity[BGO_I13]));
  
  // if (identity[ BGO_SELECT_DISABLE ] > 0) 
    {
      
      if ( identity[BGO_APP_ROW] < 0  ) 
	XDrawLine(Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4),
		  Rect[0].x,
		  Rect[0].y+Rect[0].height-2,
		  Rect[0].x+Rect[0].width-2,
		  Rect[0].y+Rect[0].height-2);// bottom side
      
      XSetForeground(Gcmo->get_display(),
		     (GC)Gcmo->get_GC(6), Gcmo->get_color(identity[BGO_I13]));
      XDrawLine(Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(6),
		Rect[0].x+Rect[0].width-2,
		Rect[0].y,
		Rect[0].x+Rect[0].width-2,
		Rect[0].y+Rect[0].height-2);// Right side
    } 
}

