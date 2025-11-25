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
// 7/8/91   VG   Gcm enhancement project  
//

#include "bgo_sm.hxx" 


//
//  ***Note***  Bgos use GC[5] as an XOR GC and GC[1] as normal drawing GC
//

void Bgo_sm::xorBox ( int fx, int fy, int ax, int ay )  // Xor box 
{ 
    XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(5), fx, fy, fx+ax, fy );       // top              
    XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(5), fx+ax, fy, fx+ax, fy+ay ); // left             
    XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(5), fx+ax, fy+ay, fx, fy+ay ); // bottom             
    XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(5), fx, fy+ay, fx, fy );       // right             
}

void Bgo_sm::Box ( int fx, int fy, int ax, int ay  )  // box 
{ 
    XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(1), fx, fy, fx+ax, fy );       // top              
    XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(1), fx+ax, fy, fx+ax, fy+ay ); // left             
    XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(1), fx+ax, fy+ay, fx, fy+ay ); // bottom             
    XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(1), fx, fy+ay, fx, fy );       // right             
}      

int Bgo_sm::show ( int ox, int oy, int fx, int fy  )  // VP display routine
{
  if ( identity[BGO_RBFLAG] > 0 ) return(0);  // dont redraw object when its suppose to be ruberbanding                            
                                           // also needed for graphics expose handling !!!
  if ( area_check (ox,oy,fx,fy) == 1 )  // is obj in a area ?
  {  
     checkDirty (0); // reset the DIRTY bit. when it is validly shown.
     display( Cso->sX(identity[BGO_X]-Cso->tX()), Cso->sY(identity[BGO_Y]-Cso->tY()) ); // WORLD COORD TRANSLATION
     return (1);
  }
  return (0);
}   

void Bgo_sm::display ( int x_entry, int y_entry ) // Default Bgo display
{               
  Rect[0].x = x_entry;
  Rect[0].y = y_entry;
  Rect[0].width = Cso->sX(identity[BGO_EX]); 
  Rect[0].height = Cso->sY(identity[BGO_EY]);
  if ( identity[BGO_SELECT] != 0 )   // preform select function too.... 10/23/89 VG
  {
    XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(1), Gcmo->get_color(identity[BGO_SELECT] )); // select color
    XSetBackground ( Gcmo->get_display(), (GC)Gcmo->get_GC(1), Gcmo->get_color(identity[BGO_SELECT] )); // select color
    XFillRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(1), Rect, 1 );   // blast select color rectangle
    XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(1), Gcmo->get_color(identity[BGO_FG]) );      // restore color
    XSetBackground ( Gcmo->get_display(), (GC)Gcmo->get_GC(1), Gcmo->get_color(identity[BGO_BG]) );      // restore color
  }  // else Erase(Cso->swid,x_entry,y_entry);
  XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(1), Gcmo->get_color(identity[BGO_FG] ) );      // restore color
  XSetBackground ( Gcmo->get_display(), (GC)Gcmo->get_GC(1), Gcmo->get_color(identity[BGO_BG] ) );      // restore color
  XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(1), x_entry, y_entry, x_entry+ Rect[0].width,y_entry+Rect[0].height );   // diagnl            
  XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(1), x_entry, y_entry+Rect[0].height,x_entry+Rect[0].width, y_entry  );   // diagnl             
  Box ( x_entry, y_entry, Rect[0].width, Rect[0].height );
} 
                                                                             
void Bgo_sm::rubberInit ( int x_entry, int y_entry, int exist, int snap_x, int snap_y ) // start RB process (dummy)
{ 
  int xx = 0,yy =0;
 
      identity[BGO_RBFLAG] = 1;  // turn on rubberband flag !!! -- "show" will not happen
      identity[BGO_DIRTY] = 1;  // turn on dirty bit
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

void Bgo_sm::rubberBand ( int x_entry, int y_entry, int snap_x, int snap_y )  // RBing  
{                                                                 
      xorBox ( RBx, RBy, Cso->sX(identity[BGO_EX]), Cso->sY(identity[BGO_EY])  );           // Xor away old box 
      int xx = Cso->dTX( Cso->sTX( (x_entry-boy) / snap_x * snap_x ) );     // convert to WC & snap it !!
      int yy = Cso->dTY( Cso->sTY( (y_entry-boy) / snap_y * snap_y ) );     // the convert it to viewport coords !?!
      xorBox (  xx, yy, Cso->sX(identity[BGO_EX]), Cso->sY(identity[BGO_EY])  );             // Xor in new box
      RBx = xx;                                                  // save last position coords
      RBy = yy;                                     
}

void Bgo_sm::rubberEnd  (  int x_entry, int y_entry, int snap_x, int snap_y ) // complete RB process  (dummy)
{
      xorBox ( RBx, RBy, Cso->sX(identity[BGO_EX]), Cso->sY(identity[BGO_EY])  );       // Xor away old box 
      int xx = Cso->dTX ( Cso->sTX( (x_entry-boy) / snap_x  * snap_x ) );     // convert to WC & snap it !!
      int yy = Cso->dTY ( Cso->sTY( (y_entry-boy) / snap_y  * snap_y ) );     // the convert it to viewport coords !?!
      setWCXY( Cso->dTX(xx), Cso->dTY(yy));         // set screen to world coordinate position
      identity[BGO_RBFLAG] = 0;                                            // turn off flag !!!
      show();                                           // display it
}  

void Bgo_sm::setWCXY( int wcx, int wcy )                       // set world coordinate position
{
   if ( wcx != BGO_QUERY )
     if (  identity[BGO_X] != wcx )
     {
       identity[BGO_DIRTY] = 1;
       identity[BGO_X] = wcx;
       UpdateSm();
     }

   if ( wcy != BGO_QUERY )
     if (  identity[BGO_Y] != wcy )
     {
       identity[BGO_Y] = wcy;
       identity[BGO_DIRTY] = 1;
       UpdateSm();
     }                                              
}

void Bgo_sm::setColors( int fgc, int bgc )       // what color the blits/lines should be
{
   if ( fgc != BGO_QUERY )
    if (   identity[BGO_FG] != fgc ) 
    { 
      identity[BGO_FG] = fgc; 
      identity[BGO_DIRTY] = 1;
      UpdateSm();
    }    
                                           
   if ( bgc != BGO_QUERY )
    if ( identity[BGO_BG] != bgc )
   {
      identity[BGO_BG] = bgc;
      identity[BGO_DIRTY] = 1;
      UpdateSm();
   }                                              
}

void Bgo_sm::setSize( int xs, int ys )       // change size of an object
{
   if ( xs != BGO_QUERY )
    if ( identity[BGO_EX] != xs ) 
   {
       identity[BGO_EX] = xs; 
       identity[BGO_DIRTY] = 1;
       UpdateSm();
   }
                                               
   if ( ys != BGO_QUERY )
    if (  identity[BGO_EY] != ys )
   {
      identity[BGO_EY] = ys;
      identity[BGO_DIRTY] = 1;
      UpdateSm();
   }                                              
}

int Bgo_sm::setSelect( int sel )       // set/return select
{
   if ( sel != BGO_QUERY )
    if (  identity[BGO_SELECT] != sel ) 
   { 
      identity[BGO_SELECT] = sel; 
      identity[BGO_DIRTY] = 1;
   }
   return ( identity[BGO_SELECT] );                                            
}

void Bgo_sm::setName ( const char *name )   // assign a text string to BGO 
{
  if ( name )
  {
     int len = strlen ( name );
     if ( len > 0) 
     {
       if ( BGOName != NULL ) free ( BGOName );
       BGOName = (char*) malloc ( (sizeof(char) * len ) + 1 );
       strcpy ( BGOName, name );
       identity[BGO_DIRTY] = 1;
       UpdateSm();
     }
  }
  else  // reset name to NULL !!
  {
    if ( BGOName != NULL )
    {
      free ( BGOName );
      BGOName = NULL;
      identity[BGO_DIRTY] = 1;
      UpdateSm();    
    }
  } 
}

char* Bgo_sm::getName() // returns BgoName string
{
   return ( BGOName );
}

void Bgo_sm::setIdentity ( int index, int value )  // blasts in this BGOs identity array
{
   if ( index >= 0 && index < 16 )
    identity[index] = value;
}

int Bgo_sm::getIdentity ( int index ) // spits out this BGOs identity array
{ 
   if ( index >= 0 && index < 16 )
     return ( identity[index] );
   return (-1);
}


void Bgo_sm::SetKey ( int value )        // sets the application key index for general purpose use.
{
     identity[BGO_KEY] = value;
     identity[BGO_DIRTY] = 1;
}

int Bgo_sm::GetKey()  // returns the application key
{
   return ( identity[BGO_KEY] ); 
}


void Bgo_sm::UpdateSm() // used for applications
{
   ;
}
