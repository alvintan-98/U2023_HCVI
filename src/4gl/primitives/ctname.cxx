////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 1990 by Trillium,            //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    Trillium reserves all rights, title and interest with respect to copying,   //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
// DT pin object ( circular )  12/4/89 VG
// DT_SQUARE  pin object   12/11/89 VG
// SGO object 12/20/89 VG
// uses GCS[4]
// fixed for X11R4, name cooonventioons
// 7/8/91   VG   Gcm enhancement project


#include "ctname.hxx"



void ctname::set_top_shadow_color ( int index)  // set the gcm_lut index for top shadow
{
    top_shadow_color = index;
}

void ctname::set_bottom_shadow_color ( int index)  // set the gcm_lut index for top bottom
{
    bottom_shadow_color = index;
}


void ctname::display ( int x_entry, int y_entry )    // final displayer in chain
{
  TR_DEBUG0 (TEST_SUPPORT,BIT_0,0,"/////////////////// E N T E R ctname::display //////////////");
  TR_DEBUG2 (TEST_SUPPORT,BIT_0,0,"x_entry = %d, y_entry = %d",x_entry,y_entry);
  Rect[0].x = x_entry;
  Rect[0].y = y_entry;
  Rect[0].width = Cso->sX(identity[BGO_EX]);
  Rect[0].height = Cso->sY(identity[BGO_EY]);         // calculate extents at this scale

	if (identity[BGO_SELECT_DISABLE] != 0)			// 11/20/90 jrw
		XSetFillStyle ( Gcmo->get_display(),  (GC)Gcmo->get_GC(4), FillStippled  );

  	XSetClipRectangles( Gcmo->get_display(), (GC)Gcmo->get_GC(4), 0, 0, Rect, 1, Unsorted );
  	XClearArea (Gcmo->get_display(), Cso->swid,  x_entry, y_entry,
				Rect[0].width, Rect[0].height, False );  // blast to bkg, NO gfx expose


   	if ( identity[SPECIAL_COLOR] > 0  )   // fill with special color....
   	{
		TR_DEBUG0 (TEST_SUPPORT,BIT_0,0,"Special Fill Color");
       	XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( fill_color) ); //  fill color
       	XSetBackground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( fill_color) ); // fill  color
       	XFillRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4), Rect, 1 );   // special color rectangle
       	XSetBackground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color(identity[BGO_BG] ) ); // restore BG color
   	}


	switch (identity[BGO_SELECT])	// S E T   T H E   S E L E C T   F E A T U R E
	{
   		case 0:	 // Cell "box mode"	// NON SELECTED
				TR_DEBUG0 (TEST_SUPPORT,BIT_0,0,"Non-Selected case 0: Draw box border");
     			XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color(border_color) );
     			XDrawRectangle(Gcmo->get_display(),Cso->swid,(GC)Gcmo->get_GC(4), Rect[0].x, Rect[0].y,
								Rect[0].width-1, Rect[0].height-1);
			break;

		case 1: // Cell "Shadow out mode"
				TR_DEBUG0 (TEST_SUPPORT,BIT_0,0,"Select case 1: Draw shadow out");
     			XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color(top_shadow_color) ); //  top shadow
     			XDrawLine(	Gcmo->get_display(),Cso->swid, (GC)Gcmo->get_GC(4),
      						Rect[0].x+3, Rect[0].y+3, Rect[0].x+3, Rect[0].y+Rect[0].height-1); //left side
     			XDrawLine( Gcmo->get_display(),Cso->swid, (GC)Gcmo->get_GC(4),
       						Rect[0].x+2, Rect[0].y+2, Rect[0].x+2, Rect[0].y+Rect[0].height-1); //left side
     			XDrawLine( Gcmo->get_display(),Cso->swid, (GC)Gcmo->get_GC(4),
       						Rect[0].x+3, Rect[0].y+3, Rect[0].x+Rect[0].width - 1, Rect[0].y + 3); //top side
     			XDrawLine( Gcmo->get_display(),Cso->swid, (GC)Gcmo->get_GC(4),
       						Rect[0].x+2, Rect[0].y+2, Rect[0].x+Rect[0].width - 1, Rect[0].y + 2); //top side

     			XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color(bottom_shadow_color) ); // bottom shadow
     			XDrawLine ( Gcmo->get_display(), Cso->swid,  (GC)Gcmo->get_GC(4),
       						Rect[0].x+Rect[0].width-1, Rect[0].y+2, Rect[0].x+Rect[0].width-1,
							Rect[0].y+Rect[0].height-1 );// Right side
     			XDrawLine ( Gcmo->get_display(), Cso->swid,  (GC)Gcmo->get_GC(4),
       						Rect[0].x+Rect[0].width-2, Rect[0].y+3, Rect[0].x+Rect[0].width-2,
							Rect[0].y+Rect[0].height-1 );// Right side
     			XDrawLine ( Gcmo->get_display(), Cso->swid,  (GC)Gcmo->get_GC(4),
       						Rect[0].x+3, Rect[0].y+Rect[0].height-2, Rect[0].x+Rect[0].width-1,
							Rect[0].y+Rect[0].height-2 );// bottom side
     						XDrawLine ( Gcmo->get_display(), Cso->swid,  (GC)Gcmo->get_GC(4),
       						Rect[0].x+2, Rect[0].y+Rect[0].height-1, Rect[0].x+Rect[0].width-1,
							Rect[0].y+Rect[0].height-1 );// bottom side
			break;

		case 2: //  select color
				TR_DEBUG0 (TEST_SUPPORT,BIT_0,0,"Select case 2: Draw Select fill color with box border");
       			XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color(select_color) ); //  fill color
       			XSetBackground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color(select_color) ); // fill  color
       			XFillRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4), Rect, 1 );   // special color rectangle
       			XSetBackground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( identity[BGO_BG] ) );// restore BG color
     			XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( border_color ) ); //draw the border
     			XDrawRectangle(Gcmo->get_display(),Cso->swid,(GC)Gcmo->get_GC(4), Rect[0].x, Rect[0].y,
								Rect[0].width-1, Rect[0].height-1);
			break;

  	}

   	if ( BGOName )	// D R A W   T H E   T E X T
   	{
		TR_DEBUG0 (TEST_SUPPORT,BIT_0,0,"Draw the TEXT");
		Gcmo->change_font_in_gc ( identity[BGO_FONT], GCM_4 );  // change font in GC4 to whatever
   		XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color(text_color) ); // color for text
     	XDrawString ( 	Gcmo->get_display(), Cso->swid,  (GC)Gcmo->get_GC(4),    	// X params
       					x_entry + 6, y_entry + Rect[0].height - 6,	// location -- the "- 6" should be "- text->descent-2"
     					BGOName, strlen(BGOName) );                 // text
   	}
   	XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( identity[BGO_FG] ) ); // restore FG color
    XSetBackground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( identity[BGO_BG] ) ); // restore BG color

    if (identity[BGO_SELECT_DISABLE] != 0)
        XSetFillStyle ( Gcmo->get_display(),  (GC)Gcmo->get_GC(4), FillSolid  );


  TR_DEBUG0 (TEST_SUPPORT,BIT_0,0,"///////////////////  E X I T  ctname::display //////////////");
}

