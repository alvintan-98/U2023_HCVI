////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//       Confidential and Proprietary.  Copyright 1989 by LTX/Trillium,           //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//  LTX/Trillium reserves all rights, title and interest with respect to copying, //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
// 4/24/90 Bgo_matrix subclass
//  7/8/91   VG   Gcm enhancement project
//

#include "bgo_matrix.hxx"


//
//  ***Note***  Bgos use GC[5] as an XOR GC and GC[1] as normal drawing GC
//

Bgo_matrix::Bgo_matrix( COORD *system, Gcm *GCm ) : Bgo( system, GCm  )
{
    identity[BGO_ROW] = -1; // row
    identity[BGO_COL] = -1; // col
    identity[BGO_KEY] = -1; // key
    identity[BGO_MAX_HEIGHT] = 20; // default max height
    identity[BGO_MAX_WIDTH] = 60;  // default max width
}


void Bgo_matrix::xorBox ( int fx, int fy, int ax, int ay )  // Xor box
{
    XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(5), fx, fy, fx+ax, fy );       // top
    XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(5), fx+ax, fy, fx+ax, fy+ay ); // left
    XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(5), fx+ax, fy+ay, fx, fy+ay ); // bottom
    XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(5), fx, fy+ay, fx, fy );       // right
}

void Bgo_matrix::Box ( int fx, int fy, int ax, int ay  )  // box
{
    XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(1), fx, fy, fx+ax, fy );       // top
    XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(1), fx+ax, fy, fx+ax, fy+ay ); // left
    XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(1), fx+ax, fy+ay, fx, fy+ay ); // bottom
    XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(1), fx, fy+ay, fx, fy );       // right
}

int Bgo_matrix::show ( int ox, int oy, int fx, int fy  )  // VP display routine
{
  if ( identity[BGO_RBFLAG] > 0 ) return(0);  // dont redraw object when its suppose to be ruberbanding                                            // also needed for graphics expose handling !!!
  if ( area_check (ox,oy,fx,fy) == 1 )  // is obj in a area ?
  {
     display( Cso->sX(identity[BGO_X]-Cso->tX()), Cso->sY(identity[BGO_Y]-Cso->tY()) ); // WORLD COORD TRANSLATION
     return (1);
  }
  return (0);
}

void Bgo_matrix::display ( int x_entry, int y_entry ) // Default Bgo display
{
  Rect[0].x = x_entry;
  Rect[0].y = y_entry;
  Rect[0].width = Cso->sX(identity[BGO_EX]);
  Rect[0].height = Cso->sY(identity[BGO_EY]);

  if ( identity[BGO_SELECT]  == 0 )
  {
    XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(1), Gcmo->get_color( identity[BGO_BG] ) ); // set fg color
    XFillRectangle( Gcmo->get_display(),		 // fill rect
					Cso->swid,
					(GC)Gcmo->get_GC(1),
					Rect[0].x,
					Rect[0].y,
					Rect[0].width,
					Rect[0].height);

    XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(1), Gcmo->get_color( identity[BGO_FG] ) ); // restore color
//    XSetBackground ( Gcmo->get_display(), (GC)Gcmo->get_GC(1), Gcmo->get_color( identity[BGO_BG] ) ); // restore color
    if ( BGOName )  // text string
    {
       XDrawString ( Gcmo->get_display(), Cso->swid,  (GC)Gcmo->get_GC(1),    // X params
       x_entry + 6, y_entry + Rect[0].height - 6,  BGOName, strlen(BGOName) );
    }
  }
  else // add a select look 7-31-92 VG
  {
    XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(1), Gcmo->get_color( identity[BGO_FG] ) ); // set fg color
    XFillRectangle( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(1),
					Rect[0].x, Rect[0].y, Rect[0].width, Rect[0].height);
    XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(1), Gcmo->get_color( identity[BGO_BG] ) ); // restore color
    if ( BGOName )  // text string
    {
       XDrawString ( Gcmo->get_display(), Cso->swid,  (GC)Gcmo->get_GC(1),    // X params
       x_entry + 6, y_entry + Rect[0].height - 6,  BGOName, strlen(BGOName) );
    }
  }

  Box ( x_entry, y_entry, Rect[0].width, Rect[0].height );
}

void Bgo_matrix::rubberInit ( int x_entry, int y_entry, int exist, int snap_x, int snap_y ) // start RB process (dummy)
{
  int xx = 0,yy = 0;

      identity[BGO_RBFLAG] = 1;  // turn on rubberband flag !!! -- "show" will not happen
      if ( exist == 1 )       // was it there already ??
      {
         EraseALL ();    // blasts object space
         box = Cso->sX( Cso->dTX(x_entry)-identity[BGO_X] );
         boy = Cso->sY( Cso->dTY(y_entry)-identity[BGO_Y] );  // scale'm 3/7/90
         xx = Cso->dTX( Cso->sTX( (x_entry-box) / snap_x  * snap_x ) );     // convert to WC & snap it !!
         yy = Cso->dTY( Cso->sTY( (y_entry-boy) / snap_y  * snap_y )  );     // make it sexy too.
      }
       else
      {
         box = boy = 0;
         xx = Cso->dTX( Cso->sTX( (x_entry) / snap_x * snap_x )  );     // convert to WC & snap it !!
         yy = Cso->dTY( Cso->sTY( (y_entry) / snap_y * snap_y ) );     // the convert it to viewport coords !?!
      }
      xorBox ( xx, yy, Cso->sX(identity[BGO_EX]), Cso->sY(identity[BGO_EY]) );  // Xor 1st box
      RBx = xx;                                     // save last position coords
      RBy = yy;
}

void Bgo_matrix::rubberBand ( int x_entry, int y_entry, int snap_x, int snap_y )  // RBing
{
      xorBox ( RBx, RBy, Cso->sX(identity[BGO_EX]), Cso->sY(identity[BGO_EY])  );           // Xor away old box
      int xx = Cso->dTX( Cso->sTX( (x_entry-boy) / snap_x * snap_x ) );     // convert to WC & snap it !!
      int yy = Cso->dTY( Cso->sTY( (y_entry-boy) / snap_y * snap_y ) );     // the convert it to viewport coords !?!
      xorBox (  xx, yy, Cso->sX(identity[BGO_EX]), Cso->sY(identity[BGO_EY])  );             // Xor in new box
      RBx = xx;                                                  // save last position coords
      RBy = yy;
}

void Bgo_matrix::rubberEnd  (  int x_entry, int y_entry, int snap_x, int snap_y ) // complete RB process  (dummy)
{
      xorBox ( RBx, RBy, Cso->sX(identity[BGO_EX]), Cso->sY(identity[BGO_EY])  );       // Xor away old box
      int xx = Cso->dTX ( Cso->sTX( (x_entry-boy) / snap_x  * snap_x ) );     // convert to WC & snap it !!
      int yy = Cso->dTY ( Cso->sTY( (y_entry-boy) / snap_y  * snap_y ) );     // the convert it to viewport coords !?!
      setWCXY( Cso->dTX(xx), Cso->dTY(yy) );         // set screen to world coordinate position
      identity[BGO_RBFLAG] = 0;                                            // turn off flag !!!
      show();                                           // display it
}

void Bgo_matrix::setWCXY( int wcx, int wcy )                       // set world coordinate position
{
   if ( wcx != BGO_QUERY )
   {
      identity[BGO_X] = wcx;
      identity[BGO_DIRTY] = 1;
   }

   if ( wcy != BGO_QUERY )
   {
     identity[BGO_Y] = wcy;
     identity[BGO_DIRTY] = 1;
   }
}

int Bgo_matrix::setSelect( int sel )       // set/return select
{
	if (identity[BGO_SELECT_DISABLE] == 0)	// ONLY ALLOW SELECTIONS IF NOT SELECT_DISABLE
	{
   		if ( sel != BGO_QUERY )
   		{
      		identity[BGO_SELECT] = sel;
      		identity[BGO_DIRTY] = 1;
   		}
   		return ( identity[BGO_SELECT] );
	}
	else
		return (-1);	// return -1 if BGO_SELECT_DISABLE 7/2/90 jrw
}

void Bgo_matrix::setName ( const char *name )   // assign a text string to BGO
{
  if ( name )
  {
     int len = strlen ( name );
     if ( len > 0 )
     {
       if ( BGOName != NULL ) free ( BGOName );
       BGOName = (char*) malloc ( (sizeof(char) * len ) + 1 );
       strcpy ( BGOName, name );
       identity[BGO_DIRTY] = 1;
     }
     else // bugs 260, 269, why test col titles wont clear 7-31-92 VG
     {
       if ( BGOName != NULL ) free ( BGOName );
       BGOName = NULL;
       identity[BGO_DIRTY] = 1;
     }
  }
  else  // reset name to NULL !!
  {
    if ( BGOName != NULL )
    {
      free ( BGOName );
      BGOName = NULL;
      identity[BGO_DIRTY] = 1;
    }
  }
}

char* Bgo_matrix::getName() // returns BgoName string
{
   return ( BGOName );
}

void Bgo_matrix::setIdentity ( int index, int value )  // blasts in this BGOs identity array
{
     tr_assert ((index >= 0) && (index < SIZE_OF_IDENTITY));
     identity[index] = value;
}

int Bgo_matrix::getIdentity ( int index ) // spits out this BGOs identity array
{
    if ((index >= 0) && (index < SIZE_OF_IDENTITY))
        return ( identity[index] );
    else
    {
        fprintf (stderr,
				 "D A N G E R: IN Bgo_matrix::getIdentity: INVALID index = %d, return = -1 \n",
				 index);
        return (-1);
    }

}

void Bgo_matrix::SetMaxExtents ( int width, int height )  // sets the row and column indicies.
{
  if ( width != BGO_QUERY )
  {
    identity[BGO_MAX_WIDTH] = width;
    identity[BGO_DIRTY] = 1;
  }

  if ( height != BGO_QUERY )
  {
    identity[BGO_MAX_HEIGHT] = height;
    identity[BGO_DIRTY] = 1;
  }
}

int Bgo_matrix::GetMaxWidth() // returns how wide it should be
{
   return ( identity[BGO_MAX_WIDTH] );
}

int Bgo_matrix::GetMaxHeight()
{
   return ( identity[BGO_MAX_HEIGHT] );
}


void Bgo_matrix::SetRc ( int row, int col )  // sets the row and column indicies.
{
  if ( row != BGO_QUERY )
  {
    identity[BGO_ROW] = row;
    identity[BGO_DIRTY] = 1;
  }

  if ( col != BGO_QUERY )
  {
    identity[BGO_COL] = col;
    identity[BGO_DIRTY] = 1;
  }
}

int Bgo_matrix::GetRow()  // returns the row index - rows are across from 0 to n.
{
   return ( identity[BGO_ROW] );
}

int Bgo_matrix::GetCol()  // returns the col index - cols are down from 0 to n.
{
   return ( identity[BGO_COL] );
}

void Bgo_matrix::ResetRc () // Resets the row and column indicies to -1.
{
  identity[BGO_ROW] = -1;
  identity[BGO_COL] = -1;
  identity[BGO_DIRTY] = 1;
}





















