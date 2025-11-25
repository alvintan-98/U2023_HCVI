////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//       Confidential and Proprietary.  Copyright (C) 1990 by LTX/Trillium,       //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//  LTX/Trillium reserves all rights, title and interest with respect to copying, //
//  modification or the distribution of such software programs and associated     //
//  documentation.                                                                //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//      ***** DO NOT EDIT WITHOUT REVIEW FROM enVision UI DEPT. ******            //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//  Module:   pst_bgo.cxx  -  methods file for pst bgo class                      //
//                                                                                //
//  Created:  Bala Kulasekaran    Oct 17, 1990                                    //
//                                                                                //
//  Purpose:  This class implements the pst bgo cells used for displaying         //
//            pst sub-components.                                                 //
//                                                                                //
//  TR_DEBUG:  BIT_6                                                              //
//                                                                                //
//  History:  Rev   Date     Intls  Comments                                      //
//            ---   ------   -----  --------------------------------------------  //
//            1.0   10/17/90 BK     Initial Implementation                        //
//            1.1   09/12/91  GLT   Added rotating text selection                 //
//            1.2   09/18/91  GLT   Added duplication count for zipper table      //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////

#include  "pst_bgo.hxx"

pst_bgo::pst_bgo ( COORD *system, Gcm *gcm  ) : Bgo_matrix(system, gcm) // constructor
{
      text_color          = 4;
      top_shadow_color    = GCM_WHITE;
      bottom_shadow_color = GCM_BLACK;

      border_color        = 3;
      toggle_color        = 6;
      text_justify        = CENTER_JUSTIFY;

      rotation_entrys     = 0;
      current_rentry      = 0;
      matrix_offset       = 0;
}

void pst_bgo::set_top_shadow_color ( int index)  // set the gcm_lut index for top shadow
{
    top_shadow_color = index;
}
void pst_bgo::set_bottom_shadow_color ( int index)  // set the gcm_lut index for top bottom
{
    bottom_shadow_color = index;
}


void pst_bgo::display ( int x_entry, int y_entry )    // final display
{
   int twidth=0, tpos=0, str_len = 0;

	if (x_entry < *matrix_offset) return;   // entry is not in current viewport

   Rect[0].x = x_entry;
   Rect[0].y = y_entry;
   Rect[0].width = Cso->sX(identity[BGO_EX]);
   Rect[0].height = Cso->sY(identity[BGO_EY]);

   XSetClipRectangles( Gcmo->get_display(), (GC)Gcmo->get_GC(4), 0, 0, Rect, 1, Unsorted );
   XClearArea ( Gcmo->get_display(), Cso->swid,  x_entry, y_entry,
                Rect[0].width, Rect[0].height, False );
   XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4),
                    Gcmo->get_color(identity[BGO_FG]) );

   if (identity[BGO_SELECT] >= 2)
   {
      XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4),
                       Gcmo->get_color( toggle_color) );
      XFillRectangle ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4), Rect[0].x+4,
            Rect[0].y+3, Rect[0].width-7, Rect[0].height-7);
   }

   if ( ( BGOName ) || ( cxc_name ) )
   {
      XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4),
                    Gcmo->get_color(text_color) ); // select color for text
// Start VAL Problem
      Gcmo->change_font_in_gc ( identity[BGO_FONT], GCM_4 );  // change font in GC4 to  "variable"
//End VAL Problem
//      identity[BGO_FONT] = Gcmo->get_font_from_gc (4);
      int font_height = Gcmo->get_font_height (identity[BGO_FONT]);

      if ( cxc_mode == 1 )
      {
         if ( cxc_name != NULL )
         {
            str_len = strlen (cxc_name);
            twidth = XTextWidth ( Gcmo->get_font ( identity[BGO_FONT] ),
                              cxc_name, str_len ); // text width
            if ( text_justify == CENTER_JUSTIFY )
            {
               if ( twidth < Rect[0].width ) // attempt to center
                  tpos = (Rect[0].width - twidth ) / 2;
               else   // can't center, left justify & clip it
                  tpos = 0;
            }
            else
               tpos = 6;
            XDrawString ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4),
                x_entry + tpos, y_entry + (Rect[0].height + font_height)/2,
                    cxc_name, str_len );
         }
      }
      else
      {
         if ( BGOName != NULL )
         {
            str_len = strlen (BGOName);
            twidth = XTextWidth (  Gcmo->get_font (identity[BGO_FONT]),
                              BGOName, str_len ); // text width
            if ( text_justify == CENTER_JUSTIFY )
            {
               if ( twidth < Rect[0].width ) // attempt to center
                  tpos = (Rect[0].width - twidth ) / 2;
               else   // can't center, left justify & clip it
                  tpos = 0;
            }
            else
               tpos = 6;
            XDrawString ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4),
                x_entry + tpos, y_entry + (Rect[0].height + font_height)/2,
                    BGOName, str_len );
         }
      }
   }

   if ( identity[BGO_SELECT] > 0 )          //  it is selected
   {                 // Cell "Shadow out mode"
      //  top shadow
      if ( Gcmo->get_planes() > 1 ) // color
      {
         if (identity[BGO_SELECT] >= 2)
            XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4),
                             Gcmo->get_color(bottom_shadow_color) );
         else
            XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4),
                             Gcmo->get_color(top_shadow_color) );
      }
      else
         XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4),
                          Gcmo->get_color(GCM_WHITE) );

      XDrawLine (Gcmo->get_display(),Cso->swid, (GC)Gcmo->get_GC(4),       //left side
             Rect[0].x+2, Rect[0].y+2,
             Rect[0].x+2, Rect[0].y+Rect[0].height-1);
      XDrawLine( Gcmo->get_display(),Cso->swid, (GC)Gcmo->get_GC(4),       //left side
             Rect[0].x+1, Rect[0].y+1,
             Rect[0].x+1, Rect[0].y+Rect[0].height-1);
      XDrawLine( Gcmo->get_display(),Cso->swid, (GC)Gcmo->get_GC(4),       //top side
             Rect[0].x+2, Rect[0].y+2,
             Rect[0].x+Rect[0].width - 1, Rect[0].y + 2);
      XDrawLine( Gcmo->get_display(),Cso->swid, (GC)Gcmo->get_GC(4),       //top side
             Rect[0].x+1, Rect[0].y+1,
             Rect[0].x+Rect[0].width - 1, Rect[0].y + 1);

      // bottom shadow
      if ( Gcmo->get_planes() > 1 ) // color
      {
         if (identity[BGO_SELECT] >= 2)
            XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4),
                             Gcmo->get_color(top_shadow_color) );
         else
            XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4),
                             Gcmo->get_color(bottom_shadow_color) );
      }
      else
         XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4),
                          Gcmo->get_color(GCM_BLACK) );

      XDrawLine ( Gcmo->get_display(), Cso->swid,  (GC)Gcmo->get_GC(4),    // Right side
             Rect[0].x+Rect[0].width-2, Rect[0].y+1,
             Rect[0].x+Rect[0].width-2, Rect[0].y+Rect[0].height-2 );
      XDrawLine ( Gcmo->get_display(), Cso->swid,  (GC)Gcmo->get_GC(4),    // Right side
             Rect[0].x+Rect[0].width-3, Rect[0].y+2,
             Rect[0].x+Rect[0].width-3, Rect[0].y+Rect[0].height-3 );
      XDrawLine ( Gcmo->get_display(), Cso->swid,  (GC)Gcmo->get_GC(4),    // bottom side
             Rect[0].x+3, Rect[0].y+Rect[0].height-3,
             Rect[0].x+Rect[0].width-3,Rect[0].y+Rect[0].height-3 );
      XDrawLine ( Gcmo->get_display(), Cso->swid,  (GC)Gcmo->get_GC(4),    // bottom side
             Rect[0].x+2, Rect[0].y+Rect[0].height-2,
             Rect[0].x+Rect[0].width-2,Rect[0].y+Rect[0].height-2 );

   }

   // Cell "box mode"

   XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4),
                    Gcmo->get_color(border_color) );
   XDrawLine ( Gcmo->get_display(), Cso->swid,  (GC)Gcmo->get_GC(4),    // bottom side
      Rect[0].x, Rect[0].y+Rect[0].height-1,
      Rect[0].x+Rect[0].width-1,Rect[0].y+Rect[0].height-1 );
   XDrawLine ( Gcmo->get_display(), Cso->swid,  (GC)Gcmo->get_GC(4),    // Right side
      Rect[0].x+Rect[0].width-1, Rect[0].y,
      Rect[0].x+Rect[0].width-1, Rect[0].y+Rect[0].height-1 );

}

void pst_bgo::xorBox ( int , int fy, int ax, int ay )
{
   XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(5), ax, fy, ax, ay  ); // right
}

void pst_bgo::rubberInit ( int x_entry, int y_entry, int ,
                                int , int )
{
   TR_DEBUG0 ( PSEQ_TOOL, BIT_6, 0,"rubberInit(): ENTER");

   TR_DEBUG2 ( PSEQ_TOOL, BIT_6, 0,
      "\t x_entry = %d, y_entry = %d", x_entry, y_entry);

   int ptx = Cso->dTX(x_entry);    // determine if we are moving or resizing
   int pty = Cso->dTY(y_entry);    // convert click to WC

   if ( ( ptx > identity[BGO_X]+identity[BGO_EX] - GRIPPER_WIDTH ) &&
             ( ptx < identity[BGO_X]+identity[BGO_EX] ) &&
             ( pty > identity[BGO_Y] ) &&
             ( pty < identity[BGO_Y]+identity[BGO_EY] ))
      identity[BGO_RBFLAG] = 17;    // ZONE 2 gripper -- right side
   else
      identity[BGO_RBFLAG] = 0; // --- not in a ZONE -- NO ACTION

   boy = box = 0;

   switch ( identity[BGO_RBFLAG] )    // do MOVE or RESIZE operation
   {
      case 17 :     // RESIZE  ZONE 2
         //change_cursor (Gcmo->get_display(), Cso->swid, XC_right_side );// CAN'T CALL THIS HERE BALA
                                                                          // Val says, put it in the tool.
                                                                          // jim ward 5/14/92

         RBx = identity[BGO_X] - Cso->tX();
         box = identity[BGO_EX];
         TR_DEBUG2 ( PSEQ_TOOL, BIT_6, 0,
            "\t RBx = %d, box = %d", RBx, box);
//         RBx = Cso->sTX( identity[BGO_X] );
//         RBy = Cso->sTY( identity[BGO_Y] );
//         box = Cso->sTX( identity[BGO_X] + identity[BGO_EX] );
//         box = Cso->sTX( identity[BGO_X] + identity[BGO_EX] );
//         boy = Cso->sTY( identity[BGO_Y] + identity[BGO_EY]);
      break;
   }

   TR_DEBUG0 ( PSEQ_TOOL, BIT_6, 0,"rubberInit(): EXIT");
}

void pst_bgo::rubberBand(  int x_entry, int , int , int  )
{
   TR_DEBUG0 ( PSEQ_TOOL, BIT_6, 0,"rubberBand(): ENTER");

   switch ( identity[BGO_RBFLAG] )
   {
      case 17 : // zone 1
         box = x_entry;  // save last coord pair
         TR_DEBUG1 ( PSEQ_TOOL, BIT_6, 0,
            "\t box = %d", box);
      break;
   }

   TR_DEBUG0 ( PSEQ_TOOL, BIT_6, 0,"rubberBand(): EXIT");
}

void pst_bgo::rubberEnd( int x_entry, int y_entry, int , int )
{
   TR_DEBUG0 ( PSEQ_TOOL, BIT_6, 0,"rubberBand(): ENTER");

    int x1 = Cso->dTX (x_entry);
    int y1 = Cso->dTY (y_entry);   // RW extents
    int x2 = 0;

    switch ( identity[BGO_RBFLAG] )
    {
      case 16 :
      case 17 :
      case 18 :
      case 19 :
         //change_cursor (Gcmo->get_display(), Cso->swid, XC_hand2);// CAN'T CALL THIS HERE BALA
                                                                          // Val says, put it in the tool.
                                                                          // jim ward 5/14/92

//         y1 = imin( boy, RBy );
//         y2 = imax( boy, RBy );
//         x1 = imin( box, RBx );
//         x2 = imax( box, RBx );
         x1 = RBx;
         if ( box < RBx )
            x2 = RBx + 6;
         else
            x2 = box;
         TR_DEBUG2 ( PSEQ_TOOL, BIT_6, 0,
            "\t x1 = %d, x2 = %d", x1, x2);
         TR_DEBUG2 ( PSEQ_TOOL, BIT_6, 0,
            "\t WC pos = %d, x size = %d", Cso->dTX(x1), Cso->dX(x2-x1));
         setWCXY ( Cso->dTX(x1), -1 ); // set screen to WC position
         setSize (  Cso->dX(x2-x1), -1 );  // set size
         SetMaxExtents (  Cso->dX(x2-x1), -1 );  // set size for geoMgr
         identity[BGO_RBFLAG] = 0;   // turn off flag !!!
         show();    // display it
      break;
    }

   TR_DEBUG0 ( PSEQ_TOOL, BIT_6, 0,"rubberBand(): EXIT");
}
