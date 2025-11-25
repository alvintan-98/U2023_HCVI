////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 1989 by Trillium,            //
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
//  generic circles  1/29/90 VG

#include <graphic_objects.hxx>
#include <math.h>
#include "PinGroupData.hxx"

extern ev_SiteNumber siteNumber;   // global for the tool,  12-14-94 VG
void AlertStatus ( const char* string ); //86643 5/12/2004 VG

void draw_alignment_grid ( COORD *, int , int , int , int  )
{
   ;  // draw grid on conot
}

gen_circle::gen_circle ( COORD *system, Gcm *GCm )
			: Bgo_sm( system, GCm  )
{
        setType ( BGO_generic_circle );
}


void gen_circle::display (int x_entry, int y_entry)   // display actual object
{
  Rect[0].x = x_entry;
  Rect[0].y = y_entry;
  Rect[0].width = Cso->sX( identity[BGO_EX]);
  Rect[0].height = Cso->sY(identity[BGO_EY]);         // calculate extents at this scale

//  XSetClipRectangles( Gcmo->get_display(), (GC)Gcmo->get_GC([3], 0, 0, Rect, 1, Unsorted );

  if ( identity[BGO_SELECT] != 0 )   // preform select function too.... 10/23/89 VG
  {
    XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(3), Gcmo->get_color(GCM_WHITE) ); // select color for text
    Box ( x_entry, y_entry, Rect[0].width, Rect[0].height );
  }
     else  // select not on ... draw normal pin.
  {
    XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(3), Gcmo->get_color(identity[BGO_FG]) ); // select color for text
    XDrawArc ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(3), x_entry, y_entry, Rect[0].width-1, Rect[0].height-1, 0, 360*64 );
 }

}

void gen_circle::xorBox(  int fx, int fy, int ax, int ay )   // now specifies 2 corners
{
    XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(5), fx, fy, ax, fy  ); // top
    XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(5), ax, fy, ax, ay  ); // left
    XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(5), ax, ay, fx, ay  ); // bottom
    XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(5), fx, ay, fx, fy  ); // right

    XDrawArc( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(5), imin(fx,ax), imin(fy,ay), (imax(fx,ax)-imin(fx,ax)), (imax(fy,ay)-imin(fy,ay)), 0, 360*64 );
}

void gen_circle::Box ( int fx, int fy, int ax, int ay  )  // box
{
//    XDrawRectangle( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC([4], fx, fy, ax, ay ); // main rect
    XDrawRectangle( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(3), fx+1, fy+1, 8, 8 );  // TL gripper
    XDrawRectangle( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(3), fx+1, fy+ay-9, 8, 8 );  // BL gripper
    XDrawRectangle( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(3), fx+ax-9, fy+1, 8, 8 );  // TR gripper
    XDrawRectangle( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(3), fx+ax-9, fy+ay-9, 8, 8 );  // BR gripper

    XDrawArc ( Gcmo->get_display(), Cso->swid,(GC)Gcmo->get_GC(3), fx, fy, ax-1, ay-1, 0, 360*64 );
}

void gen_circle::rubberInit(  int x_entry, int y_entry, int exist, int snap_x, int snap_y )
{
   int ptx =  Cso->dTX(x_entry);    // determine if we are moving or resizing !!!!
   int pty =  Cso->dTY(y_entry);    // convert click to WC
   int xx = 0,yy = 0;

    if (( ptx > identity[BGO_X]) && ( ptx < identity[BGO_X]+CGRIP ) && ( pty >identity[BGO_Y]) &&
       ( pty < identity[BGO_Y]+CGRIP ))
         identity[BGO_RBFLAG] = 16;  // TL gripper
     else if (( ptx > identity[BGO_X]) && ( ptx < identity[BGO_Y]+CGRIP ) &&
             ( pty > identity[BGO_Y]+identity[BGO_EY]-CGRIP ) && ( pty < identity[BGO_Y]+identity[BGO_EY] ))
               identity[BGO_RBFLAG] = 17;  // BL gripper
      else if (( ptx > identity[BGO_X]+identity[BGO_EX]-CGRIP ) && ( ptx < identity[BGO_X]+identity[BGO_EX] ) &&
              ( pty >identity[BGO_Y]) && ( pty < identity[BGO_Y]+CGRIP ))
                identity[BGO_RBFLAG] = 18;  // TR gripper
       else if (( ptx > identity[BGO_X]+identity[BGO_EX]-CGRIP ) && ( ptx < identity[BGO_X]+identity[BGO_EX] ) &&
               ( pty > identity[BGO_Y]+identity[BGO_EY]-CGRIP ) && ( pty < identity[BGO_Y]+identity[BGO_EY] ))
                 identity[BGO_RBFLAG] = 19;  // BR gripper
         else identity[BGO_RBFLAG] = 1;     // turn on rubberband MOVE flag

   boy = box = 0;

   if ( exist == 1 ) EraseALL ();          // blasts object space

    switch ( identity[BGO_RBFLAG] )
    {
      case 1 : // MOVE
         if ( exist == 1 )             // was it there already ??
         {
            box = Cso->sX( Cso->dTX(x_entry)-identity[BGO_X]);
            boy = Cso->sY( Cso->dTY(y_entry)-identity[BGO_Y] );  // scale'm 3/7/90
            xx = Cso->dTX (( Cso->sTX(x_entry-box) / snap_x ) * snap_x  );     // convert to WC & snap it !!
            yy = Cso->dTY (( Cso->sTY(y_entry-boy) / snap_y ) * snap_y  );     // make it sexy too.
          }
           else
          {
            xx = Cso->dTX (( Cso->sTX(x_entry) / snap_x ) * snap_x  );     // convert to WC & snap it !!
            yy = Cso->dTY (( Cso->sTY(y_entry) / snap_y ) * snap_y  );     // the convert it to viewport coords !?!
          }
         xorBox (  xx, yy, xx+Cso->sX(identity[BGO_EX]), yy+Cso->sY(identity[BGO_EY]) );  // Xor 1st box
         RBx = xx;                                     // save last position coords
         RBy = yy;
        break;
      case 16 : // RESIZE from TL
         RBx = Cso->sTX( identity[BGO_X]+identity[BGO_EX] );
         RBy = Cso->sTY( identity[BGO_Y]+identity[BGO_EY] ); // use BR as an anchor point
         xorBox ( RBx, RBy, x_entry, y_entry );  // Xor 1st box
         identity[BGO_I10]= x_entry; identity[BGO_I11]= y_entry;  // save last coord pair
        break;
      case 17 : // RESIZE from BL
         RBx = Cso->sTX( identity[BGO_X] + identity[BGO_EX] );
         RBy = Cso->sTY(identity[BGO_Y]);   // use TR as an anchor point
         xorBox (  RBx, RBy, x_entry, y_entry );  // Xor 1st box
         identity[BGO_I10]= x_entry; identity[BGO_I11]= y_entry;  // save last coord pair
        break;
      case 18 : // RESIZE from TR
         RBx = Cso->sTX( identity[BGO_X] );
         RBy = Cso->sTY( identity[BGO_Y]+identity[BGO_EY] ); // use BL as an anchor point
         xorBox ( RBx, RBy, x_entry, y_entry );  // Xor 1st box
         identity[BGO_I10]= x_entry; identity[BGO_I11]= y_entry;  // save last coord pair
        break;
      case 19 : // RESIZE from BR
         RBx = Cso->sTX( identity[BGO_X]);
         RBy = Cso->sTY(identity[BGO_Y]); // use TL as an anchor point
         xorBox (  RBx, RBy, x_entry, y_entry );  // Xor 1st box
         identity[BGO_I10]= x_entry; identity[BGO_I11]= y_entry;  // save last coord pair
        break;
    }
}

void gen_circle::rubberBand( int x_entry, int y_entry, int snap_x, int snap_y )
{
    switch ( identity[BGO_RBFLAG] )
    {
      case 1 : // MOVE
         {
         xorBox (  RBx, RBy, RBx+Cso->sX(identity[BGO_EX]), RBy + Cso->sY(identity[BGO_EY])  );        // Xor away old box
         int xx = Cso->dTX (  ( Cso->sTX(x_entry-box) / snap_x ) * snap_x  );  // convert to WC & snap it !!
         int yy = Cso->dTY (  ( Cso->sTY(y_entry-boy) / snap_y ) * snap_y  );  // the convert it to viewport coords !?!
         xorBox (  xx, yy, xx+Cso->sX(identity[BGO_EX]), yy+Cso->sY(identity[BGO_EY])  );          // Xor in new box
         RBx = xx;                                               // save last position coords
         RBy = yy;
        }
       break;
      case 16 : // RESIZE from TL
      case 17 : // RESIZE from TL
      case 18 : // RESIZE from TL
      case 19 : // RESIZE from BR
         xorBox ( RBx, RBy, identity[BGO_I10], identity[BGO_I11]);  // erase last
         xorBox ( RBx, RBy, x_entry, y_entry );  // Xor new box
         identity[BGO_I10]= x_entry; identity[BGO_I11]= y_entry;  // save last coord pair
         break;
    }

}

void gen_circle::rubberEnd( int x_entry, int y_entry, int snap_x, int snap_y  )
{
    int x1 = Cso->dTX(x_entry);
    int y1 = Cso->dTY(y_entry);   // RW extents
    int x2 = 0 ,y2 = 0;

    switch ( identity[BGO_RBFLAG] )
    {
      case 1 : // MOVE
         {
         xorBox (  RBx, RBy, RBx+Cso->sX(identity[BGO_EX]), RBy+Cso->sY(identity[BGO_EY])  );        // Xor away old box
         int xx = Cso->dTX (  ( Cso->sTX(x_entry-box) / snap_x ) * snap_x  );  // convert to WC & snap it !!
         int yy = Cso->dTY (  ( Cso->sTY(y_entry-boy) / snap_y ) * snap_y  );  // the convert it to viewport coords !?!
         setWCXY( Cso->dTX(xx), Cso->dTY(yy) );                      // set screen to world coordinate position
         identity[BGO_RBFLAG] = 0;                                             // turn off flag !!!
         show();                                            // display it
         }
       break;
      case 16 : // RESIZE from TL
      case 17 : // RESIZE from TL
      case 18 : // RESIZE from TL
      case 19 : // RESIZE from BR
         xorBox ( RBx, RBy, identity[BGO_I10], identity[BGO_I11] );  // erase last
         x1 = imin( identity[BGO_I10], RBx );
         y1 = imin( identity[BGO_I11], RBy );
         x2 = imax( identity[BGO_I10], RBx );
         y2 = imax( identity[BGO_I11], RBy );
         setWCXY( Cso->dTX(x1), Cso->dTY(y1) ); // set screen to WC position
         setSize (  Cso->dX(x2-x1), Cso->dY(y2-y1));  // set size
         identity[BGO_RBFLAG] = 0;                   // turn off flag !!!
         EraseALL ();          // blasts object space
         show();                                            // display it
  ////       write_back_sm();
       break;
    }

}

void gen_circle::write_back_sm( Loadboard *plb ) // used to keep SM fresh ...
{
    SharedMemory::lock shmLock;

    if ( identity[BGO_KEY] != -1 ) // weve got a valid key...
    {
        if (  plb )
        {
            for ( int a=0; a<16; a++ )
                plb->ChangeBackInt ( identity[BGO_KEY], a, getIdentity(a));
            if ( getName() ) plb->ChangeBackStr ( identity[BGO_KEY], getName());
        }
    }
}

gen_fcircle::gen_fcircle ( COORD *system, Gcm *GCm )
                        : Bgo_sm( system, GCm  )
{
        setType ( BGO_generic_fcircle );
}

void gen_fcircle::display ( int x_entry, int y_entry )   // display actual object
{
  Rect[0].x = x_entry;
  Rect[0].y = y_entry;
  Rect[0].width = Cso->sX(identity[BGO_EX]);
  Rect[0].height = Cso->sY(identity[BGO_EY]);         // calculate extents at this scale

   if ( Gcmo->get_planes() > 1 )
   {
     XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(3), Gcmo->get_color(identity[BGO_FG]) ); // select color for text
     XFillArc ( Gcmo->get_display(), Cso->swid,(GC)Gcmo->get_GC(3), x_entry, y_entry, Rect[0].width-1, Rect[0].height-1, 0, 360*64 );
   }
   else  // mono - fill the mother
   {
        TR_DEBUG1 ( DEVICE_TOOL, BIT_16, 0, "gen_fcircle::display() bitmap index = %d",
          identity[BGO_FG]  - 15  );
         XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_3), GCM_BLACK );
         XSetBackground ( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_3), GCM_WHITE );
         if (   Gcmo->get_bitmap (  identity[BGO_FG] - 15 )  != None )
         {
            XSetStipple ( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_3),
              Gcmo->get_bitmap ( identity[BGO_FG] - 15 )  );
            XSetFillStyle ( Gcmo->get_display(),(GC)Gcmo->get_GC(GCM_3), FillOpaqueStippled );
            XFillArc ( Gcmo->get_display(), Cso->swid,(GC)Gcmo->get_GC(3),
               x_entry, y_entry, Rect[0].width-1, Rect[0].height-1, 0, 360*64 );
            XSetFillStyle ( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_3), FillSolid );
          }
          else
            XFillArc ( Gcmo->get_display(), Cso->swid,(GC)Gcmo->get_GC(3),
               x_entry, y_entry, Rect[0].width-1, Rect[0].height-1, 0, 360*64 );
   }

   if ( identity[BGO_SELECT] != 0 )   // preform select function too.... 10/23/89 VG
   {
    XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(3), Gcmo->get_color(GCM_WHITE) ); // select color for text
    Box (  x_entry, y_entry, Rect[0].width, Rect[0].height );
   }
}


void gen_fcircle::xorBox( int fx, int fy, int ax, int ay )   // now specifies 2 corners
{
    XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(5), fx, fy, ax, fy  ); // top
    XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(5), ax, fy, ax, ay  ); // left
    XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(5), ax, ay, fx, ay  ); // bottom
    XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(5), fx, ay, fx, fy  ); // right

    XDrawArc( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(5), imin(fx,ax), imin(fy,ay), (imax(fx,ax)-imin(fx,ax)), (imax(fy,ay)-imin(fy,ay)), 0, 360*64 );
}

void gen_fcircle::Box (  int fx, int fy, int ax, int ay  )  // box
{
    XDrawRectangle( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(3), fx+1, fy+1, 8, 8 );  // TL gripper
    XDrawRectangle( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(3), fx+1, fy+ay-9, 8, 8 );  // BL gripper
    XDrawRectangle( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(3), fx+ax-9, fy+1, 8, 8 );  // TR gripper
    XDrawRectangle( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(3), fx+ax-9, fy+ay-9, 8, 8 );  // BR gripper
    XFillArc ( Gcmo->get_display(), Cso->swid,(GC)Gcmo->get_GC(3), fx, fy, ax-1, ay-1, 0, 360*64 );
}

void gen_fcircle::rubberInit( int x_entry, int y_entry, int exist, int snap_x, int snap_y )
{
   int ptx =  Cso->dTX(x_entry);    // determine if we are moving or resizing !!!!
   int pty =  Cso->dTY(y_entry);    // convert click to WC
   int xx = 0,yy = 0;

    if (( ptx > identity[BGO_X]) && ( ptx < identity[BGO_X]+CGRIP ) &&
       ( pty >identity[BGO_Y]) && ( pty < identity[BGO_Y]+CGRIP ))
         identity[BGO_RBFLAG] = 16;  // TL gripper
     else if (( ptx > identity[BGO_X]) && ( ptx < identity[BGO_X]+CGRIP ) &&
             ( pty > identity[BGO_Y]+identity[BGO_EY]-CGRIP ) && ( pty < identity[BGO_Y]+identity[BGO_EY] ))
               identity[BGO_RBFLAG] = 17;  // BL gripper
      else if (( ptx > identity[BGO_X]+identity[BGO_EX]-8 ) && ( ptx < identity[BGO_X]+identity[BGO_EX] ) &&
              ( pty >identity[BGO_Y]) && ( pty < identity[BGO_Y]+CGRIP ))
                identity[BGO_RBFLAG] = 18;  // TR gripper
       else if (( ptx > identity[BGO_X]+identity[BGO_EX]-CGRIP ) && ( ptx < identity[BGO_X]+identity[BGO_EX] ) &&
                ( pty > identity[BGO_Y]+identity[BGO_EY]-CGRIP ) && ( pty < identity[BGO_Y]+identity[BGO_EY] ))
                  identity[BGO_RBFLAG] = 19;  // BR gripper
         else identity[BGO_RBFLAG] = 1;     // turn on rubberband MOVE flag

   boy = box = 0;
   if ( exist == 1 ) EraseALL ();          // blasts object space

    switch ( identity[BGO_RBFLAG] )
    {
      case 1 : // MOVE
         if ( exist == 1 )             // was it there already ??
         {
            box = Cso->sX( Cso->dTX(x_entry)-identity[BGO_X]);
            boy = Cso->sY( Cso->dTY(y_entry)-identity[BGO_Y] );  // scale'm 3/7/90
            xx = Cso->dTX (( Cso->sTX(x_entry-box) / snap_x ) * snap_x  );     // convert to WC & snap it !!
            yy = Cso->dTY (( Cso->sTY(y_entry-boy) / snap_y ) * snap_y  );     // make it sexy too.
          }
           else
          {
            xx = Cso->dTX (( Cso->sTX(x_entry) / snap_x ) * snap_x  );     // convert to WC & snap it !!
            yy = Cso->dTY (( Cso->sTY(y_entry) / snap_y ) * snap_y  );     // the convert it to viewport coords !?!
          }
         xorBox (  xx, yy, xx+Cso->sX(identity[BGO_EX]), yy+Cso->sY(identity[BGO_EY]) );  // Xor 1st box
         RBx = xx;                                     // save last position coords
         RBy = yy;
        break;
      case 16 : // RESIZE from TL
         RBx = Cso->sTX( identity[BGO_X]+identity[BGO_EX] );
         RBy = Cso->sTY( identity[BGO_Y]+identity[BGO_EY] ); // use BR as an anchor point
         xorBox ( RBx, RBy, x_entry, y_entry );  // Xor 1st box
         identity[BGO_I10]= x_entry; identity[BGO_I11]= y_entry;  // save last coord pair
        break;
      case 17 : // RESIZE from BL
         RBx = Cso->sTX( identity[BGO_X]+identity[BGO_EX] );
         RBy = Cso->sTY(identity[BGO_Y]);   // use TR as an anchor point
         xorBox (  RBx, RBy, x_entry, y_entry );  // Xor 1st box
         identity[BGO_I10]= x_entry; identity[BGO_I11]= y_entry;  // save last coord pair
        break;
      case 18 : // RESIZE from TR
         RBx = Cso->sTX( identity[BGO_X]);
         RBy = Cso->sTY( identity[BGO_Y]+identity[BGO_EY] ); // use BL as an anchor point
         xorBox (  RBx, RBy, x_entry, y_entry );  // Xor 1st box
         identity[BGO_I10]= x_entry; identity[BGO_I11]= y_entry;  // save last coord pair
        break;
      case 19 : // RESIZE from BR
         RBx = Cso->sTX( identity[BGO_X]);
         RBy = Cso->sTY(identity[BGO_Y]); // use TL as an anchor point
         xorBox ( RBx, RBy, x_entry, y_entry );  // Xor 1st box
         identity[BGO_I10]= x_entry; identity[BGO_I11]= y_entry;  // save last coord pair
        break;
    }
}

void gen_fcircle::rubberBand( int x_entry, int y_entry, int snap_x, int snap_y )
{
    switch ( identity[BGO_RBFLAG] )
    {
      case 1 : // MOVE
         {
         xorBox (  RBx, RBy, RBx+Cso->sX(identity[BGO_EX]), RBy + Cso->sY(identity[BGO_EY])  );        // Xor away old box
         int xx = Cso->dTX (  ( Cso->sTX(x_entry-box) / snap_x ) * snap_x  );  // convert to WC & snap it !!
         int yy = Cso->dTY (  ( Cso->sTY(y_entry-boy) / snap_y ) * snap_y  );  // the convert it to viewport coords !?!
         xorBox (  xx, yy, xx+Cso->sX(identity[BGO_EX]), yy+Cso->sY(identity[BGO_EY])  );          // Xor in new box
         RBx = xx;                                               // save last position coords
         RBy = yy;
        }
       break;
      case 16 : // RESIZE from TL
      case 17 : // RESIZE from TL
      case 18 : // RESIZE from TL
      case 19 : // RESIZE from BR
         xorBox (  RBx, RBy, identity[BGO_I10],identity[BGO_I11]);  // erase last
         xorBox (  RBx, RBy, x_entry, y_entry );  // Xor new box
         identity[BGO_I10]= x_entry; identity[BGO_I11]= y_entry;  // save last coord pair
       break;
    }

}

void gen_fcircle::rubberEnd( int x_entry, int y_entry, int snap_x, int snap_y  )
{
    int x1 = Cso->dTX(x_entry);
    int y1 = Cso->dTY(y_entry);   // RW extents
    int x2 = 0, y2 = 0;

    switch ( identity[BGO_RBFLAG] )
    {
      case 1 : // MOVE
         {
         xorBox (  RBx, RBy, RBx+Cso->sX(identity[BGO_EX]), RBy+Cso->sY(identity[BGO_EY])  );        // Xor away old box
         int xx = Cso->dTX (  ( Cso->sTX(x_entry-box) / snap_x ) * snap_x  );  // convert to WC & snap it !!
         int yy = Cso->dTY (  ( Cso->sTY(y_entry-boy) / snap_y ) * snap_y  );  // the convert it to viewport coords !?!
         setWCXY( Cso->dTX(xx), Cso->dTY(yy) );                      // set screen to world coordinate position
         identity[BGO_RBFLAG] = 0;                                             // turn off flag !!!
         show();                                            // display it
        }
       break;
      case 16 : // RESIZE from TL
      case 17 : // RESIZE from TL
      case 18 : // RESIZE from TL
      case 19 : // RESIZE from BR
         xorBox ( RBx, RBy, identity[BGO_I10], identity[BGO_I11] );  // erase last
         x1 = imin( identity[BGO_I10], RBx );
         y1 = imin( identity[BGO_I11], RBy );
         x2 = imax( identity[BGO_I10], RBx );
         y2 = imax( identity[BGO_I11], RBy );
         setWCXY( Cso->dTX(x1), Cso->dTY(y1) ); // set screen to WC position
         setSize (  Cso->dX(x2-x1), Cso->dY(y2-y1));  // set size
         identity[BGO_RBFLAG] = 0;                   // turn off flag !!!
         EraseALL ();          // blasts object space
         show();                                            // display it
      //   write_back_sm();
       break;
    }
}

void gen_fcircle::write_back_sm( Loadboard *plb ) // used to keep SM fresh ...
{
   SharedMemory::lock shmLock;

   if ( identity[BGO_KEY] != -1 ) // weve got a valid key...
   {
       if  ( plb )
       {
         for ( int a=0; a<16; a++ )
            plb->ChangeBackInt ( identity[BGO_KEY], a, getIdentity(a));
         if ( getName() ) plb->ChangeBackStr ( identity[BGO_KEY], getName());
      }
   }
}


gen_rect::gen_rect( COORD *system, Gcm *GCm )
		: Bgo_sm( system, GCm  )
{
        setType ( BGO_generic_rect  );
}

void gen_rect::write_back_sm( Loadboard *plb ) // used to keep SM fresh ...
{
  SharedMemory::lock shmLock;

   if ( identity[BGO_KEY] != -1 ) // weve got a valid key...
   {
      if ( plb )
      {
         for ( int a=0; a<16; a++ )
           plb->ChangeBackInt ( identity[BGO_KEY], a, getIdentity(a));
         if ( getName() ) plb->ChangeBackStr ( identity[BGO_KEY], getName());
      }
   }
}


void gen_rect::display ( int x_entry, int y_entry )    // final displayer in chain
{
  Rect[0].x = x_entry;
  Rect[0].y = y_entry;
  Rect[0].width = Cso->sX(identity[BGO_EX]);
  Rect[0].height = Cso->sY(identity[BGO_EY]);         // calculate extents at this scale

   XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(3), Gcmo->get_color(identity[BGO_FG]) );
   XDrawRectangle( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(3),
      Rect[0].x, Rect[0].y, Rect[0].width-1, Rect[0].height-1);
   if ( identity[BGO_SELECT] > 0 )
   {
       XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(3), Gcmo->get_color(GCM_WHITE) );
       Box ( x_entry,y_entry, Rect[0].width, Rect[0].height );
   }
}

void gen_rect::xorBox( int fx, int fy, int ax, int ay )   // now specifies 2 corners
{
    XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(5), fx, fy, ax, fy  ); // top
    XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(5), ax, fy, ax, ay  ); // left
    XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(5), ax, ay, fx, ay  ); // bottom
    XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(5), fx, ay, fx, fy  ); // right

    XDrawRectangle( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(5), imin(fx,ax)+1, imin(fy,ay)+1, 8, 8 );  // TL gripper
    XDrawRectangle( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(5), imin(fx,ax)+1, imax(fy,ay)-9, 8, 8 );  // BL gripper
    XDrawRectangle( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(5), imax(fx,ax)-9, imin(fy,ay)+1, 8, 8 );  // TR gripper
    XDrawRectangle( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(5), imax(fx,ax)-9, imax(fy,ay)-9, 8, 8 );  // BR gripper
}

void gen_rect::Box ( int fx, int fy, int ax, int ay  )  // box
{
    XDrawRectangle( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(3), fx, fy, ax, ay ); // main rect

    XDrawRectangle( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(3), fx+1, fy+1, 8, 8 );  // TL gripper
    XDrawRectangle( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(3), fx+1, fy+ay-9, 8, 8 );  // BL gripper
    XDrawRectangle( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(3), fx+ax-9, fy+1, 8, 8 );  // TR gripper
    XDrawRectangle( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(3), fx+ax-9, fy+ay-9, 8, 8 );  // BR gripper
}

void gen_rect::rubberInit( int x_entry, int y_entry, int exist, int snap_x, int snap_y )
{
   int ptx = Cso->dTX(x_entry);    // determine if we are moving or resizing !!!!
   int pty = Cso->dTY(y_entry);    // convert click to WC
   int xx = 0,yy = 0;

    if (( ptx > identity[BGO_X] ) && ( ptx < identity[BGO_X]+GRIP ) &&
      ( pty > identity[BGO_Y] ) && ( pty < identity[BGO_Y]+GRIP ))
          identity[BGO_RBFLAG] = 16;    // --- TL gripper
     else if (( ptx > identity[BGO_X] ) && ( ptx < identity[BGO_X]+GRIP ) &&
       ( pty > (identity[BGO_Y]+identity[BGO_EY])-GRIP ) && ( pty < identity[BGO_Y]+identity[BGO_EY] ))
          identity[BGO_RBFLAG] = 17;    // --- BL gripper
      else if (( ptx > (identity[BGO_X]+identity[BGO_EX])-GRIP ) && ( ptx < identity[BGO_X]+identity[BGO_EX] ) &&
        ( pty > identity[BGO_Y] ) && ( pty < identity[BGO_Y]+GRIP ))
           identity[BGO_RBFLAG] = 18;   // --- TR gripper
       else if (( ptx > (identity[BGO_X]+identity[BGO_EX])-GRIP ) && ( ptx < identity[BGO_X]+identity[BGO_EX] ) &&
        ( pty > (identity[BGO_Y]+identity[BGO_EY])-GRIP ) && ( pty < identity[BGO_Y]+identity[BGO_EY] ))
           identity[BGO_RBFLAG] = 19;   // --- BR gripper
         else identity[BGO_RBFLAG] = 1; // --- turn on rubberband MOVE flag

   boy = box = 0;

   if ( exist == 1 ) EraseALL ();          // blasts object space

    switch ( identity[BGO_RBFLAG] )         // do MOVE or RESIZE operation
    {
      case 1 : // MOVE
         if ( exist == 1 )             // was it there already ??
         {
            box = Cso->sX( Cso->dTX(x_entry)-identity[BGO_X] );                   // generate beautify offset
            boy = Cso->sY( Cso->dTY(y_entry)-identity[BGO_Y] );                   // scale'm 3/7/90
            xx = Cso->dTX (( Cso->sTX(x_entry-box) / snap_x ) * snap_x  );     // convert to WC & snap it !!
            yy = Cso->dTY (( Cso->sTY(y_entry-boy) / snap_y ) * snap_y  );     // make it (too) sexy too.
          }
           else   // just drag it around.
          {
            xx = Cso->dTX (  ( Cso->sTX(x_entry) / snap_x ) * snap_x  );     // convert to WC & snap it !!
            yy = Cso->dTY (  ( Cso->sTY(y_entry) / snap_y ) * snap_y  );     // the convert it to viewport coords !?!
          }
         xorBox ( xx, yy, xx+Cso->sX(identity[BGO_EX]), yy+Cso->sY(identity[BGO_EY]) );  // Xor 1st box
         RBx = xx;                                     // save last position coords
         RBy = yy;
        break;
      case 16 : // RESIZE from TL
         RBx = Cso->sTX( identity[BGO_X]+identity[BGO_EX] );
         RBy = Cso->sTY( identity[BGO_Y]+identity[BGO_EY] ); // use BR as an anchor point
         xorBox ( RBx, RBy, x_entry, y_entry );  // Xor 1st box
         identity[BGO_I10] = x_entry; identity[BGO_I11] = y_entry;  // save last coord pair
        break;
      case 17 : // RESIZE from BL
         RBx = Cso->sTX( identity[BGO_X]+identity[BGO_EX] );
         RBy = Cso->sTY( identity[BGO_Y] );   // use TR as an anchor point
         xorBox ( RBx, RBy, x_entry, y_entry );  // Xor 1st box
         identity[BGO_I10] = x_entry; identity[BGO_I11] = y_entry;  // save last coord pair
        break;
      case 18 : // RESIZE from TR
         RBx = Cso->sTX( identity[BGO_X] );
         RBy = Cso->sTY( identity[BGO_Y]+identity[BGO_EY] ); // use BL as an anchor point
         xorBox ( RBx, RBy, x_entry, y_entry );  // Xor 1st box
         identity[BGO_I10] = x_entry; identity[BGO_I11] = y_entry;  // save last coord pair
        break;
      case 19 : // RESIZE from BR
         RBx = Cso->sTX( identity[BGO_X] );
         RBy = Cso->sTY( identity[BGO_Y] ); // use TL as an anchor point
         xorBox ( RBx, RBy, x_entry, y_entry );  // Xor 1st box
         identity[BGO_I10] = x_entry; identity[BGO_I11] = y_entry;  // save last coord pair
        break;
    }
}

void gen_rect::rubberBand(  int x_entry, int y_entry, int snap_x, int snap_y )
{
    switch ( identity[BGO_RBFLAG] )
    {
      case 1 : // MOVE
         {
         xorBox ( RBx, RBy, RBx+Cso->sX(identity[BGO_EX]), RBy + Cso->sY(identity[BGO_EY])  );        // Xor away old box
         int xx = Cso->dTX (  ( Cso->sTX(x_entry-box) / snap_x ) * snap_x  );  // convert to WC & snap it !!
         int yy = Cso->dTY (  ( Cso->sTY(y_entry-boy) / snap_y ) * snap_y  );  // the convert it to viewport coords !?!
         xorBox ( xx, yy, xx+Cso->sX(identity[BGO_EX]), yy+Cso->sY(identity[BGO_EY])  );          // Xor in new box
         RBx = xx;                                               // save last position coords
         RBy = yy;
        }
       break;
      case 16 : // RESIZE from TL
      case 17 : // RESIZE from TL
      case 18 : // RESIZE from TL
      case 19 : // RESIZE from BR
         xorBox ( RBx, RBy, identity[BGO_I10], identity[BGO_I11] );  // erase last
         xorBox ( RBx, RBy, x_entry, y_entry );  // Xor new box
         identity[BGO_I10] = x_entry; identity[BGO_I11] = y_entry;  // save last coord pair
       break;
    }
}

void gen_rect::rubberEnd( int x_entry, int y_entry, int snap_x, int snap_y  )
{
    int x1 = Cso->dTX(x_entry);
    int y1 = Cso->dTY(y_entry);   // RW extents
    int x2 = 0,y2 = 0;

    switch ( identity[BGO_RBFLAG] )
    {
      case 1 : // MOVE
         {
         xorBox ( RBx, RBy, RBx+Cso->sX(identity[BGO_EX]), RBy+Cso->sY(identity[BGO_EY])  );        // Xor away old box
         int xx = Cso->dTX (  ( Cso->sTX(x_entry-box) / snap_x ) * snap_x  );  // convert to WC & snap it !!
         int yy = Cso->dTY (  ( Cso->sTY(y_entry-boy) / snap_y ) * snap_y  );  // the convert it to viewport coords !?!
         setWCXY( Cso->dTX(xx), Cso->dTY(yy) );                                // set screen to world coordinate position
         identity[BGO_RBFLAG] = 0;                                             // turn off flag !!!
         show();                                            // display it
        }
       break;
      case 16 : // RESIZE from TL -- anchor at br
      case 17 : // RESIZE from BL -- anchor = tr
      case 18 : // RESIZE from TR -- anchor at bl
      case 19 : // RESIZE from BR -- anchor at tl
         xorBox ( RBx, RBy, identity[BGO_I10], identity[BGO_I11] );  // erase last
         x1 = imin( identity[BGO_I10], RBx );
         y1 = imin( identity[BGO_I11], RBy );
         x2 = imax( identity[BGO_I10], RBx );
         y2 = imax( identity[BGO_I11], RBy );
         setWCXY( Cso->dTX(x1), Cso->dTY(y1) ); // set screen to WC position
         setSize (  Cso->dX(x2-x1), Cso->dY(y2-y1));  // set size
         identity[BGO_RBFLAG] = 0;                   // turn off flag !!!
         show();                                            // display it
       //  write_back_sm();
       break;
    }
}

gen_frect::gen_frect( COORD *system, Gcm *GCm )
		    : Bgo_sm( system, GCm  )
{
        setType ( BGO_generic_frect   );
}

void gen_frect::write_back_sm( Loadboard *plb ) // used to keep SM fresh ...
{
   SharedMemory::lock shmLock;

   if ( identity[BGO_KEY] != -1 ) // weve got a valid key...
   {
      if ( plb )
      {
           for ( int a=0; a<16; a++ )
              plb->ChangeBackInt ( identity[BGO_KEY], a, getIdentity(a));
           if ( getName() ) plb->ChangeBackStr ( identity[BGO_KEY], getName());
      }
   }
}


void gen_frect::display ( int x_entry, int y_entry )    // final displayer in chain
{
  Rect[0].x = x_entry;
  Rect[0].y = y_entry;
  Rect[0].width = Cso->sX(identity[BGO_EX]);
  Rect[0].height = Cso->sY(identity[BGO_EY]);         // calculate extents at this scale

   XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(3), Gcmo->get_color(identity[BGO_FG]) ); // select color for text

   if ( Gcmo->get_planes() > 1 )
   {
     XFillRectangle(Gcmo->get_display(),Cso->swid,(GC)Gcmo->get_GC(3), Rect[0].x, Rect[0].y, Rect[0].width, Rect[0].height);
   }
   else
   {
        TR_DEBUG1 ( DEVICE_TOOL, BIT_16, 0, "gen_frect::display() bitmap index = %d",
          identity[BGO_FG]  - 15  );
         XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_3), GCM_BLACK );
         XSetBackground ( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_3), GCM_WHITE );
         if (   Gcmo->get_bitmap (  identity[BGO_FG] - 15 )  != None )
         {
            XSetStipple ( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_3),
              Gcmo->get_bitmap (  identity[BGO_FG] - 15 )  );  // bitmap1 - 9
            XSetFillStyle ( Gcmo->get_display(),(GC)Gcmo->get_GC(GCM_3), FillOpaqueStippled );
            XFillRectangle(Gcmo->get_display(),Cso->swid,(GC)Gcmo->get_GC(3),
              Rect[0].x, Rect[0].y, Rect[0].width, Rect[0].height);
            XSetFillStyle ( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_3), FillSolid );
         }
         else
            XFillRectangle(Gcmo->get_display(),Cso->swid,(GC)Gcmo->get_GC(3),
              Rect[0].x, Rect[0].y, Rect[0].width, Rect[0].height);
   }

   if ( identity[BGO_SELECT] > 0 )
   {
       XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(3), Gcmo->get_color(GCM_WHITE) ); // select color
       Box (  x_entry, y_entry, Rect[0].width, Rect[0].height );
   }
}

void gen_frect::xorBox( int fx, int fy, int ax, int ay )   // now specifies 2 corners
{
    XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(5), fx, fy, ax, fy  ); // top
    XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(5), ax, fy, ax, ay  ); // left
    XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(5), ax, ay, fx, ay  ); // bottom
    XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(5), fx, ay, fx, fy  ); // right

    XDrawRectangle( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(5), imin(fx,ax)+1, imin(fy,ay)+1, 8, 8 );  // TL gripper
    XDrawRectangle( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(5), imin(fx,ax)+1, imax(fy,ay)-9, 8, 8 );  // BL gripper
    XDrawRectangle( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(5), imax(fx,ax)-9, imin(fy,ay)+1, 8, 8 );  // TR gripper
    XDrawRectangle( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(5), imax(fx,ax)-9, imax(fy,ay)-9, 8, 8 );  // BR gripper
}

void gen_frect::Box ( int fx, int fy, int ax, int ay  )  // box
{
    XDrawRectangle( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(3), fx, fy, ax, ay ); // main rect

    XDrawRectangle( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(3), fx+1, fy+1, 8, 8 );  // TL gripper
    XDrawRectangle( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(3), fx+1, fy+ay-9, 8, 8 );  // BL gripper
    XDrawRectangle( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(3), fx+ax-9, fy+1, 8, 8 );  // TR gripper
    XDrawRectangle( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(3), fx+ax-9, fy+ay-9, 8, 8 );  // BR gripper
}

void gen_frect::rubberInit( int x_entry, int y_entry, int exist, int snap_x, int snap_y )
{
   int ptx =  Cso->dTX(x_entry);    // determine if we are moving or resizing !!!!
   int pty =  Cso->dTY(y_entry);    // convert click to WC
   int xx = 0, yy = 0;

   boy = box = 0;

    if (( ptx > identity[BGO_X] ) && ( ptx < identity[BGO_X]+GRIP ) &&
       ( pty > identity[BGO_Y]) && ( pty < identity[BGO_Y]+GRIP ))
          identity[BGO_RBFLAG] = 16;  // TL gripper
     else if (( ptx > identity[BGO_X] ) && ( ptx < identity[BGO_X]+GRIP ) &&
             ( pty > identity[BGO_Y]+identity[BGO_EY]-GRIP ) && ( pty < identity[BGO_Y]+identity[BGO_EY] ))
               identity[BGO_RBFLAG] = 17;  // BL gripper
      else if (( ptx > identity[BGO_X]+identity[BGO_EX]-GRIP ) && ( ptx < identity[BGO_X]+identity[BGO_EX] ) &&
              ( pty > identity[BGO_Y] ) && ( pty < identity[BGO_Y]+8 ))
                identity[BGO_RBFLAG] = 18;  // TR gripper
       else if (( ptx > identity[BGO_X]+identity[BGO_EX]-GRIP ) && ( ptx < identity[BGO_X]+identity[BGO_EX] ) &&
               ( pty > identity[BGO_Y]+identity[BGO_EY]-GRIP ) && ( pty < identity[BGO_Y]+identity[BGO_EY] ))
                 identity[BGO_RBFLAG] = 19;  // BR gripper
         else identity[BGO_RBFLAG] = 1;     // turn on rubberband MOVE flag

   if ( exist == 1 ) EraseALL ( );          // blasts object space

    switch ( identity[BGO_RBFLAG] )
    {
      case 1 : // MOVE
         if ( exist == 1 )             // was it there already ??
         {
            box = Cso->sX( Cso->dTX(x_entry)-identity[BGO_X] );
            boy = Cso->sY( Cso->dTY(y_entry)-identity[BGO_Y] );  // scale'Cso 3/7/90
            xx = Cso->dTX (( Cso->sTX(x_entry-box) / snap_x ) * snap_x  );     // convert to WC & snap it !!
            yy = Cso->dTY (( Cso->sTY(y_entry-boy) / snap_y ) * snap_y  );     // make it sexy too.
          }
           else
          {
            xx = Cso->dTX (  ( Cso->sTX(x_entry) / snap_x ) * snap_x  );     // convert to WC & snap it !!
            yy = Cso->dTY (  ( Cso->sTY(y_entry) / snap_y ) * snap_y  );     // the convert it to viewport coords !?!
          }
         xorBox ( xx, yy, xx+Cso->sX(identity[BGO_EX]), yy+Cso->sY(identity[BGO_EY]) );  // Xor 1st box
         RBx = xx;                                     // save last position coords
         RBy = yy;
        break;
      case 16 : // RESIZE from TL
         RBx = Cso->sTX( identity[BGO_X]+identity[BGO_EX] );
         RBy = Cso->sTY( identity[BGO_Y]+identity[BGO_EY] ); // use BR as an anchor point
         xorBox ( RBx, RBy, x_entry, y_entry );  // Xor 1st box
         identity[BGO_I10] = x_entry; identity[BGO_I11] = y_entry;  // save last coord pair
        break;
      case 17 : // RESIZE from BL
         RBx = Cso->sTX( identity[BGO_X]+identity[BGO_EX] );
         RBy = Cso->sTY( identity[BGO_Y] );   // use TR as an anchor point
         xorBox ( RBx, RBy, x_entry, y_entry );  // Xor 1st box
         identity[BGO_I10] = x_entry; identity[BGO_I11] = y_entry;  // save last coord pair
        break;
      case 18 : // RESIZE from TR
         RBx = Cso->sTX( identity[BGO_X] );
         RBy = Cso->sTY( identity[BGO_Y]+identity[BGO_EY] ); // use BL as an anchor point
         xorBox ( RBx, RBy, x_entry, y_entry );  // Xor 1st box
         identity[BGO_I10] = x_entry; identity[BGO_I11] = y_entry;  // save last coord pair
        break;
      case 19 : // RESIZE from BR
         RBx = Cso->sTX( identity[BGO_X] );
         RBy = Cso->sTY( identity[BGO_Y] ); // use TL as an anchor point
         xorBox ( RBx, RBy, x_entry, y_entry );  // Xor 1st box
         identity[BGO_I10] = x_entry;
         identity[BGO_I11] = y_entry;  // save last coord pair
        break;
    }
}

void gen_frect::rubberBand( int x_entry, int y_entry, int snap_x, int snap_y )
{
    switch ( identity[BGO_RBFLAG] )
    {
      case 1 : // MOVE
         {
         xorBox ( RBx, RBy, RBx+Cso->sX(identity[BGO_EX]), RBy + Cso->sY(identity[BGO_EY])  );        // Xor away old box
         int xx = Cso->dTX (  ( Cso->sTX(x_entry-box) / snap_x ) * snap_x  );  // convert to WC & snap it !!
         int yy = Cso->dTY (  ( Cso->sTY(y_entry-boy) / snap_y ) * snap_y  );  // the convert it to viewport coords !?!
         xorBox ( xx, yy, xx+Cso->sX(identity[BGO_EX]), yy+Cso->sY(identity[BGO_EY])  );          // Xor in new box
         RBx = xx;                                               // save last position coords
         RBy = yy;
         }
       break;
      case 16 : // RESIZE from TL
      case 17 : // RESIZE from TL
      case 18 : // RESIZE from TL
      case 19 : // RESIZE from BR
         xorBox ( RBx, RBy, identity[BGO_I10], identity[BGO_I11] );  // erase last
         xorBox ( RBx, RBy, x_entry, y_entry );  // Xor new box
         identity[BGO_I10] = x_entry; identity[BGO_I11] = y_entry;  // save last coord pair
       break;
    }

}

void gen_frect::rubberEnd( int x_entry, int y_entry, int snap_x, int snap_y  )
{
    int x1 = Cso->dTX(x_entry);
    int y1 = Cso->dTY(y_entry);   // RW extents
    int x2 = 0, y2 = 0;

    switch ( identity[BGO_RBFLAG] )
    {
      case 1 : // MOVE
        {
         xorBox ( RBx, RBy, RBx+Cso->sX(identity[BGO_EX]), RBy+Cso->sY(identity[BGO_EY])  );        // Xor away old box
         int xx = Cso->dTX (( Cso->sTX(x_entry-box) / snap_x ) * snap_x  );  // convert to WC & snap it !!
         int yy = Cso->dTY (( Cso->sTY(y_entry-boy) / snap_y ) * snap_y  );  // the convert it to viewport coords !?!
         setWCXY( Cso->dTX(xx), Cso->dTY(yy) );                      // set screen to world coordinate position
         identity[BGO_RBFLAG] = 0;                                             // turn off flag !!!
         show( );                                            // display it
        }
       break;
      case 16 : // RESIZE from TL
      case 17 : // RESIZE from TL
      case 18 : // RESIZE from TL
      case 19 : // RESIZE from BR
         xorBox ( RBx, RBy, identity[BGO_I10], identity[BGO_I11] );  // erase last
         x1 = imin( identity[BGO_I10], RBx );
         y1 = imin( identity[BGO_I11], RBy );
         x2 = imax( identity[BGO_I10], RBx );
         y2 = imax( identity[BGO_I11], RBy );
         setWCXY( Cso->dTX(x1), Cso->dTY(y1) ); // set screen to WC position
         setSize ( Cso->dX(x2-x1), Cso->dY(y2-y1));  // set size
         identity[BGO_RBFLAG] = 0;                                             // turn off flag !!!
         show( );                                            // display it
      //   write_back_sm(); // used to keep SM fresh ...
       break;
    }
}

void gen_line::write_back_sm( Loadboard *plb ) // used to keep SM fresh ...
{
  SharedMemory::lock shmLock;

   if ( identity[BGO_KEY] != -1 ) // weve got a valid key...
   {
       if ( plb )
       {
          for ( int a=0; a<16; a++ )
            plb->ChangeBackInt ( identity[BGO_KEY], a, getIdentity(a));
          if ( getName() ) plb->ChangeBackStr ( identity[BGO_KEY], getName() );
       }
   }
}

evui_write::evui_write( COORD *system, Gcm *GCm )
			: Bgo_sm ( system, GCm  )
{
        setType ( BGO_WRITE );
        setName ( "ABCdef...");
        identity[BGO_FONT] = 0;
        identity[BGO_BKG] = 0;  // 0 = xdrawimagestring  !0= xdrawstring.

}

int evui_write::calc_font()  // calculate font size base on scale factor
{
    float current_scale = Cso->sfX(); // get scaling factor

     if ( current_scale  > 0.8 ) return ( GCM_FONT_7 );
       else if ( current_scale  > 0.5 ) return ( GCM_FONT_6 );
           else if ( current_scale  > 0.26 ) return ( GCM_FONT_5 );
               else if ( current_scale  > 0.13 )  return ( GCM_FONT_4 );
                   else if ( current_scale  > 0.09 )  return ( GCM_FONT_3 );
                        else  return ( GCM_FONT_2 );
}

void evui_write::display ( int x_entry, int y_entry )    // final displayer in chain
{
   identity[BGO_FONT] = calc_font(); // get correct font for this operation

   if ( BGOName )  // do we in fact have any string to display ?
   {
      int sl = strlen ( BGOName );   // get its length.

      Rect[0].x = x_entry;    // establish its rectangle base on font & text
      Rect[0].y = y_entry;
      Rect[0].width =  XTextWidth ( Gcmo->get_font(identity[BGO_FONT]), BGOName, sl ) + 6;
      Rect[0].height = (int) (( Gcmo->get_font_descent( identity[BGO_FONT] )
            + Gcmo->get_font_height(identity[BGO_FONT]) ) * 1.3) ;
      setSize ( Rect[0].width, Rect[0].height ); // sets object clipping extents

     // XSetClipRectangles( Gcmo->get_display(), (GC)Gcmo->get_GC(3), 0, 0, Rect, 1, Unsorted );
     //  XClearArea ( Gcmo->get_display(), Cso->swid, x_entry, y_entry, Rect[0].width, Rect[0].height, False );

      // draw text in FG/BG  colors
      if ( identity[BGO_SELECT] > 0 ) // i.e. it is selected
      {
         if ( identity[BGO_BKG] == 0 ) // invert fg/bg for Image text
         {
           XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(3), Gcmo->get_color( identity[BGO_BG] ) ); // select color for text
           XSetBackground ( Gcmo->get_display(), (GC)Gcmo->get_GC(3), Gcmo->get_color( identity[BGO_FG] ) ); // select color for text
         }
         else  // leave it alone for DrawText and draw a box to indicate selection
         {
           XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(3), Gcmo->get_color ( identity[BGO_FG] ) ); // select color for text
           Box ( x_entry+1, y_entry+1, Rect[0].width - 2, Rect[0].height - 2 );       // add box ????
         }
      }
      else // the thing aint selected. period.
      {
         XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(3), Gcmo->get_color( identity[BGO_FG] ) ); // select color for text
         XSetBackground ( Gcmo->get_display(), (GC)Gcmo->get_GC(3), Gcmo->get_color( identity[BGO_BG] ) ); // select color for text
      }

       Gcmo->change_font_in_gc ( identity[BGO_FONT], 3 );   // change font in GC3

       if ( identity[BGO_BKG] == 0 ) // what type text to draw, see-thru or imaged.
          XDrawImageString ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(3),                // X params
            x_entry, y_entry + Rect[0].height - Gcmo->get_font_descent( identity[BGO_FONT] ),
            BGOName, sl );                // text
       else
         XDrawString ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(3),                // X params
          x_entry, y_entry + Rect[0].height - Gcmo->get_font_descent( identity[BGO_FONT] ),
          BGOName, sl );                // text

   }
   else // no text - just make a filled rectangle ..
   {
      Rect[0].x = x_entry;    // establish its rectangle base on font & text
      Rect[0].y = y_entry;
      Rect[0].width = 32;
      Rect[0].height = 16;
      setSize ( Rect[0].width, Rect[0].height ); // sets object clipping extents
      XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(3), Gcmo->get_color( identity[BGO_FG] ) ); // select color for text
      XFillRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(3), Rect, 1 );
   }
//      fprintf ( stderr,"draw X=%d,Y=%d,EX=%d,EY=%d\n", xPos(), yPos(), xExt(), yExt() );
}

int evui_write::display_font( int disp_font )
{
   if ( disp_font != BGO_QUERY ) identity[BGO_FONT] = disp_font;
   return ( identity[BGO_FONT] );
}

int evui_write::display_style( int value )
{
   if ( value != BGO_QUERY ) identity[BGO_BKG] = value;
   return ( identity[BGO_BKG] );
}

void evui_write::calc_extents() // find the string lenght, height in this font
{
//   int width = 32;
//   int height = 16;
//
//   if ( BGOName )
//   {
//      width = XTextWidth ( Gcmo->get_font( identity[BGO_FONT] ), BGOName, strlen(BGOName) ) + 6;  // get text width in pixels ...
//      height = ( Gcmo->get_font_descent( identity[BGO_FONT] )
//            + Gcmo->get_font_height(identity[BGO_FONT]) ) * 1.3 ;
//   }
//   setSize ( width, height ); // sets object clipping extents
}


void evui_write::write_back_sm( Loadboard *plb ) // used to keep SM fresh ...
{
   SharedMemory::lock shmLock;

   if ( identity[BGO_KEY] != -1 ) // weve got a valid key...
   {
       if  (plb )
       {
          for ( int a=0; a<16; a++ )
            plb->ChangeBackInt ( identity[BGO_KEY], a, getIdentity(a));
          if ( getName() ) plb->ChangeBackStr ( identity[BGO_KEY], getName());
       }
   }
}

void evui_write::rubberInit ( int x_entry, int y_entry, int exist, int snap_x, int snap_y ) // start RB process (dummy)
{
  int xx = 0, yy = 0;

      identity[BGO_RBFLAG] = 1;                                              // turn on rubberband flag! - "show" will not happen
      identity[BGO_DIRTY] = 1;                                               // turn on dirty bit
      if ( exist == 1 )                                                      // was it there already ??
      {
         XClearArea ( Gcmo->get_display(), Cso->swid,
            Cso->sTX( xPos() ), Cso->sTY( yPos() ),
            xExt()+2, yExt()+2, False );
// is THIS making like miserable ???  EraseALL ();    // blasts object space
         box = Cso->sX( Cso->dTX(x_entry)-identity[BGO_X] );
         boy = Cso->sY( Cso->dTY(y_entry)-identity[BGO_Y] );                  // scale'm 3/7/90
         xx = Cso->dTX( Cso->sTX( (x_entry-box) / snap_x  * snap_x ) );       // convert to WC & snap it !!
         yy = Cso->dTY( Cso->sTY( (y_entry-boy) / snap_y  * snap_y )  );      // make it sexy too.
      }
      else
      {
         box = boy = 0;
         xx = Cso->dTX( Cso->sTX( (x_entry) / snap_x * snap_x )  );            // convert to WC & snap it !!
         yy = Cso->dTY( Cso->sTY( (y_entry) / snap_y * snap_y ) );             // the convert it to viewport coords !?!
      }
      xorBox ( xx, yy,  xExt(), yExt());                                       // Xor 1st box
      RBx = xx;                                                                // save last position coords
      RBy = yy;
 //     fprintf ( stderr,"RB srt X=%d,Y=%d,EX=%d,EY=%d\n", xx,yy, xExt(), yExt() );
}

void evui_write::rubberBand ( int x_entry, int y_entry, int snap_x, int snap_y )    // RBing
{
      xorBox ( RBx, RBy,  xExt(), yExt() );                                    // Xor away old box
      int xx = Cso->dTX( Cso->sTX( (x_entry-boy) / snap_x * snap_x ) );        // convert to WC & snap it !!
      int yy = Cso->dTY( Cso->sTY( (y_entry-boy) / snap_y * snap_y ) );        // the convert it to viewport coords !?!
      xorBox (  xx, yy,  xExt(), yExt()  );                                    // Xor in new box
      RBx = xx;                                                                // save last position coords
      RBy = yy;
}

void evui_write::rubberEnd  (  int x_entry, int y_entry, int snap_x, int snap_y )   // complete RB process  (dummy)
{
      xorBox ( RBx, RBy, identity[BGO_EX], identity[BGO_EY]  );                // Xor away old box
      int xx = Cso->dTX ( Cso->sTX( (x_entry-boy) / snap_x  * snap_x ) );      // convert to WC & snap it !!
      int yy = Cso->dTY ( Cso->sTY( (y_entry-boy) / snap_y  * snap_y ) );      // the convert it to viewport coords !?!
      setWCXY( Cso->dTX(xx), Cso->dTY(yy) );                                   // set screen to world coordinate position
      identity[BGO_RBFLAG] = 0;                                                // turn off flag !!!
  //    fprintf ( stderr,"RB stp X=%d,Y=%d,EX=%d,EY=%d\n", xPos(), yPos(), xExt(), yExt() );
//      show();  it already redraws                                                                // display it
}


/////////////////////////////////////////////////////////////////////////////////////////
///
///           DT_PIN CLASS
///
/////////////////////////////////////////////////////////////////////////////////////////

dt_pin::dt_pin ( COORD *system, Gcm *GCm )
		: Bgo_sm( system, GCm  )
{
        setType ( BGO_DT_ROUND );  // default type, can also be BGO_DT_SQUARE
        local_pin = NULL;
        user_1 = NULL;
        user_2 = NULL;
	identity[BGO_EX] = 100; // default pin size
	identity[BGO_EY] = 100; // default pin size
	identity[BGO_FONT] = 3; // autoscale font
        dtop = 0;
        dbot = 0;
        horz_text = True;
}


PackagePin *dt_pin::get_lp()  // returns load pin for this object...
{
  return ( local_pin );
}

int dt_pin::setFont ( int font_number )    // for pin displays
{
   if ( font_number != -1 )
   {
     identity[BGO_FONT] = font_number + 2;  // move it up to the "scaled" family
   }
   return ( identity[BGO_FONT] );
}

void dt_pin::display ( int x_entry, int y_entry )   // display actual object
{
  Rect[0].x = x_entry;
  Rect[0].y = y_entry;
  Rect[0].width = Cso->sX(identity[BGO_EX]);
  Rect[0].height = Cso->sY(identity[BGO_EY]);         // calculate extents at this scale

//  XSetClipRectangles( Gcmo->get_display(), (GC)Gcmo->get_GC(4), 0, 0, Rect, 1, Unsorted );
  borderX = Cso->sX( (int)( identity[BGO_EX] * 0.1 ) );    // calculate the border
  borderY = Cso->sY( (int)( identity[BGO_EY] * 0.1 ) );    // for top/bottom and l/r

  switch ( identity[BGO_TYPE] )
  {
     case BGO_DT_ROUND :
     {
        int centerEX =(int)( Rect[0].width * 0.7 );            // center circle width, height
        int centerEY =(int)( Rect[0].height * 0.7);            // which is 70% of the x and y extents.
        int centerX = x_entry + (( Rect[0].width - centerEX ) / 2 );
        int centerY = y_entry + (( Rect[0].height - centerEY ) / 2 );  // calculate center circle origin

        if ( identity[BGO_SELECT] != 0 )   // preform select function too.... 10/23/89 VG
        {
          if ( Gcmo->get_planes() > 1 ) // color
          {
            XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color(identity[BGO_FG]) );
            XFillArc ( Gcmo->get_display(), Cso->swid,(GC)Gcmo->get_GC(4), x_entry, y_entry, Rect[0].width, Rect[0].height, 0, 360*64 );

            if ( identity[BGO_SELECT] == 1 )  // "normal" select
               XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color(DEVICE_PIN_SELECT) ); // select color for dt_pins
            else  // if number > 0 use that as a global cmap index
               XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( identity[BGO_SELECT] ) );

            XFillArc ( Gcmo->get_display(), Cso->swid,(GC)Gcmo->get_GC(4), x_entry, y_entry, Rect[0].width, Rect[0].height, 45*64, 225*64  );
            XFillArc ( Gcmo->get_display(), Cso->swid,(GC)Gcmo->get_GC(4), centerX, centerY, centerEX, centerEY, 0, 360*64 );
          }
          else   // mono
          {
            XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color(GCM_BLACK) ); // select color for text
            XFillArc ( Gcmo->get_display(), Cso->swid,(GC)Gcmo->get_GC(4), x_entry, y_entry, Rect[0].width, Rect[0].height, 0, 360*64 );
            XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color(GCM_WHITE) ); // select color for dt_pins
            XDrawArc ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4), x_entry, y_entry, Rect[0].width, Rect[0].height, 0, 360*64 );
            XDrawArc ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4), centerX, centerY, centerEX, centerEY, 225*360,45*360 );
          }
       }
       else  // select not on ... draw normal pin.
       {
         if ( Gcmo->get_planes() > 1 ) // color
         {
           XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color(identity[BGO_FG]) ); // select color for text
           XFillArc ( Gcmo->get_display(), Cso->swid,(GC)Gcmo->get_GC(4), x_entry, y_entry, Rect[0].width, Rect[0].height, 0, 360*64 );
           XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color(identity[BGO_BG]) ); // select color for text
           XFillArc ( Gcmo->get_display(), Cso->swid,(GC)Gcmo->get_GC(4), x_entry, y_entry, Rect[0].width, Rect[0].height, 45*64, 225*64  );
           XFillArc ( Gcmo->get_display(), Cso->swid,(GC)Gcmo->get_GC(4), centerX, centerY, centerEX, centerEY, 0, 360*64 );
         }  else   // mono
         {
           XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color(GCM_WHITE) ); // select color for text
           XFillArc ( Gcmo->get_display(), Cso->swid,(GC)Gcmo->get_GC(4), x_entry, y_entry, Rect[0].width, Rect[0].height, 0, 360*64 );
           XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color(GCM_BLACK) ); // select color for dt_pins
           XDrawArc ( Gcmo->get_display(), Cso->swid,(GC)Gcmo->get_GC(4), x_entry, y_entry, Rect[0].width, Rect[0].height, 0, 360*64 );
           XDrawArc ( Gcmo->get_display(), Cso->swid,(GC)Gcmo->get_GC(4), centerX, centerY, centerEX, centerEY, 45*360, 225*360 );
         }
      }
     }
    break;

    case BGO_DT_SQUARE :
      trex[0].x = x_entry + borderX;
      trex[0].y = y_entry + borderY;
      trex[0].width = Cso->sX( identity[BGO_EX] ) - ( borderX + borderX );
      trex[0].height = Cso->sY( identity[BGO_EY] ) -  ( borderY + borderY );  // calculate text area

       if ( identity[BGO_SELECT] != 0 )   // preform select function too.... 10/23/89 VG
      {
         if ( Gcmo->get_planes() > 1 ) // color
         {
            XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color(identity[BGO_BG]) ); // select color for text
            XFillRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4), Rect, 1 );
//            XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color(GCM_BLACK) ); // select color for dt_pins

           if ( identity[BGO_SELECT] == 1 )  // "normal" select
              XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color(DEVICE_PIN_SELECT) ); // select color for dt_pins
           else  // if number > 0 use that as a global cmap index
              XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( identity[BGO_SELECT] ) );

            XFillRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4), trex, 1 );
         }
         else  // mono
         {
            XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color(GCM_BLACK) ); // select color for text
            XFillRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4), Rect, 1 );
            XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color(GCM_WHITE) ); // select color for text
            Rect[0].width--;  Rect[0].height--;
            XDrawRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4), Rect, 1 );
            XDrawLine( Gcmo->get_display(),Cso->swid,(GC)Gcmo->get_GC(4),
               trex[0].x, trex[0].y, trex[0].x+ trex[0].width , trex[0].y ); // top
            XDrawLine( Gcmo->get_display(),Cso->swid,(GC)Gcmo->get_GC(4),
               trex[0].x, trex[0].y, trex[0].x, trex[0].y+trex[0].height  ); // left
         }
      }
      else  // select not on ... draw normal pin.
      {
         if ( Gcmo->get_planes() > 1 ) // color
         {
           XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color(identity[BGO_FG]) ); // select color for text
           XFillRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4), Rect, 1 );
           XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color(identity[BGO_BG]) ); // select color for text
           XFillRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4), trex, 1 );
         }
         else  // mono
         {
            XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color(GCM_WHITE) ); // select color for text
            XFillRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4), Rect, 1 );
            XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color(GCM_BLACK) ); // select color for text
            Rect[0].width--;  Rect[0].height--;
            XDrawRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4), Rect, 1 );
            XDrawLine( Gcmo->get_display(),Cso->swid,(GC)Gcmo->get_GC(4),
               trex[0].x, trex[0].y+trex[0].height, trex[0].x+trex[0].width, trex[0].y+trex[0].height ); // bottom
            XDrawLine( Gcmo->get_display(),Cso->swid,(GC)Gcmo->get_GC(4),
               trex[0].x+trex[0].width, trex[0].y, trex[0].x+trex[0].width, trex[0].y+trex[0].height  ); // right
         }
     }
     break;
     default : return; // to stop unwanted pins from drawing, 4-21-95 VG
   }

// find out how wide and center text(s)

   // which font ?? -- get from GCM
   char *disp_text = NULL;
   int twidth = 0, tpos = 0, str_len = 0;
   int using_font = 2;

   if ( identity[BGO_SELECT] != 0 )   // preform select function too.... 10/23/89 VG
   {
     if ( Gcmo->get_planes() > 1 ) XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4),
       Gcmo->get_color(DEVICE_PIN_TEXT) );     // color text
       else XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color(GCM_WHITE) );     // mono text
   }
   else
   {
     if ( Gcmo->get_planes() > 1 ) XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4),
        Gcmo->get_color( DEVICE_PIN_TEXT ) );  // color select text
       else  XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color(GCM_BLACK) );     // mono select text
   }

   if ( identity[BGO_FONT] == 8  )  // autoscale the font
   {
     int ns = 0;
     for ( ns = 7; ns > 2; ns-- )   // find a font with a height that will fit in the clip box
     {
       if ( Gcmo->get_font_height ( ns ) <= ( Rect[0].height * 0.35 ) ) break;  // .45
     }
     using_font = ns;
   }
   else  // font locked
     using_font = identity[BGO_FONT];


   if ( using_font > 1 && using_font < 9 ) // no font small enough -- dont draw text
   {
     Gcmo->change_font_in_gc ( using_font, 4 );   // change font in GC3

     if ( horz_text == True )
     {
        if ( disp_text = pin_text ( dtop ) )
        {
           str_len = strlen(disp_text);
           twidth = XTextWidth ( Gcmo->get_font(using_font), disp_text, str_len ); // text width
           if ( twidth < Rect[0].width ) // attempt to center
           {
              tpos = (Rect[0].width - twidth ) / 2;
              if ( tpos < 0 ) tpos = 0;
           }
           else tpos = 0;  // cant center, left justify & clip it
           XDrawString ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4),            // X params
             x_entry + tpos, y_entry + (Rect[0].height/2) - 2,      // position -- use to access font_descent !!
              disp_text, str_len );        // text
        }

        if ( disp_text = pin_text ( dbot ) )
        {
           str_len = strlen(disp_text);
           twidth = XTextWidth ( Gcmo->get_font(using_font), disp_text, str_len ); // text width
           if ( twidth < Rect[0].width ) // attempt to center
           {
              tpos = (Rect[0].width - twidth ) / 2;
              if ( tpos < 0 ) tpos = 0;
           }
           else tpos = 0;  // cant center, left justify & clip it
           XDrawString ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4),            // X params
             x_entry+tpos, y_entry + (int)( Rect[0].height * 0.85 ) - 2,  // position -- use to access font_descent !!
               disp_text, str_len );        // text
        }
     }
     else // draw vertical text 3-12-94 VG
     {
        int ystep = 0;
        char buf2[2];
        int fh = Gcmo->get_font_height(using_font);
        buf2[1] = '\0';

        if ( disp_text = pin_text ( dtop ) )
        {
           str_len = strlen(disp_text);
           for ( ystep=0; ystep<str_len; ystep++)
           {
              buf2[0] = disp_text[ystep];
              XDrawString ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4),
                x_entry+borderX+1, y_entry + ( fh * ystep )+fh+1,
                  buf2, 1 );        // text
           }
        }
        if ( disp_text = pin_text ( dbot ) )
        {
           int wide = XTextWidth ( Gcmo->get_font(using_font), "a", 1 ) + borderX;
           str_len = strlen(disp_text);
           for ( ystep=0; ystep<str_len; ystep++)
           {
              buf2[0] = disp_text[ystep];
              XDrawString ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4),
                x_entry + Rect[0].width - wide, y_entry + ( fh * ystep )+fh+1,
                  buf2, 1 ); // text
           }
        }
     }

     Gcmo->change_font_in_gc ( using_font, 4 );   // restore GC4 font
   }
}

void dt_pin::rubberEnd( int x_entry, int y_entry, int snap_x, int snap_y ) // updates lbpin
{
  Bgo_sm::rubberEnd  ( x_entry, y_entry, snap_x, snap_y ); // complete RB process
  if ( local_pin )
  {
     int xp = xPos();  // to fix sprs 1167, 1176
     int yp = yPos();  // 7-29-93 VG
     if ( xp < 1 ) xp = 1;
     if ( yp < 1 ) yp = 1;
     local_pin->PutXYpos( xp, yp );   // update lbpin object
     setWCXY ( xp, yp );
  }
}


void dt_pin::text_view( int upper, int lower )   // display for upper/lower text in pin
{                                                // 0 = nothing, 1=ppid, 2=tch, 3=pn, 4=pnind,5=alien,6=alien
   if ( upper != -1 ) dtop = upper;              // set upper text to ...
   if ( lower != -1 ) dbot = lower;
}


int dt_pin::link_pin ( Loadboard *lb, PackagePin *lp ) // maps dt_pin to local_pin ( PackagePin )
{
  SharedMemory::lock shmLock;

  if ( lb )
  {
//    if ( GetKey() != -1 )
    if ( lp != NULL )
    {
      local_pin = lp; // lb->GetPackagePin ( GetKey() );  // mapped
      if ( local_pin )
      {
        int upin = 0;
        if ( horz_text == False ) upin = 100;
        local_pin->PutShapeNumber ( setType(BGO_QUERY) + upin );
        identity[BGO_X] = local_pin->GetXpos();  // get where it thinks it is
        identity[BGO_Y] = local_pin->GetYpos();
       } //else
  //     fprintf ( stderr, "dt_pin::link_pin error !!! didnt find package_pin !!! \n" );
     }// else
  //    fprintf ( stderr, "dt_pin::link_pin error !!! didnt find link key !!! \n" );
   }// else
  //    fprintf ( stderr, "dt_pin::link_pin error !!! passed NULL as LB pointer !!! \n" );
  return 0;
}


char* dt_pin::pin_text ( int param )  // get pin text back for display
{
  SharedMemory::lock shmLock;
  static char buf[50];
  int i = -1;
  Loadboard *l1 = NULL;
  ev_SiteNumber site = siteNumber; // 12-14-94 VG
       // EV_CURTP->GetDisplayableSite(); // mulitsite work 11-10-94 VG

  buf[0]= '\0';
  buf[1]= '\0'; // default return

   switch ( param )
   {
     case 0 : return ( NULL ); // print nothing !!!
     case 1 : // pinname
         {
                char *ret = (char*)local_pin->GetPinName ();
                if ( ret )
                {
                   sprintf ( buf,"%s%c", EV_NS(ret ), '\0');	// 32_to_64_porting
                   setName ( buf );
                   return ( buf );
                }
                else return ( buf );
          }
     case 2 : if ( local_pin )
              {
                 char* tchstr = (char*)local_pin->GetTCStr(site);
                 if (tchstr != NULL )
                 {
                   sprintf (buf,"%s%c", EV_NS(tchstr ), '\0');	// 32_to_64_porting
                   return ( buf );
                 }
                 else return ( buf);
             }
             else
             {
                 sprintf(buf,"---%c", '\0');	// 32_to_64_porting
                 return ( buf );
             }
     case 3 : if ( local_pin )
              {
                 char *ppid = (char*)local_pin->GetPPID();
                 if ( ppid )
                 {
                   sprintf (buf,"%s%c", EV_NS(ppid ), '\0');	// 32_to_64_porting
                   return ( buf );
                 }
                 else return ( buf);
              }
              else return ( buf );
     case 4 :
              if ( local_pin->GetPinType() == NULL ) return ( buf );
              sprintf (buf,"%s%c", EV_NS(local_pin->GetPinType()), '\0');	// 32_to_64_porting
              return ( buf );
     case 5 :
              if ( get_user_char(0) == NULL ) return ( buf );
              sprintf (buf,"%s%c", EV_NS(get_user_char(0)), '\0');	// 32_to_64_porting
              return ( buf );
     case 6 :
              if ( get_user_char(1) == NULL ) return ( buf );
              sprintf (buf,"%s%c", EV_NS(get_user_char(1)), '\0');	// 32_to_64_porting
              return ( buf );
     default :
   //     fprintf ( stderr, "dt_pin::pin_text(%d) was reached !!!\n",param );
        return (buf);
    }
}

int dt_pin::remove_sm_pin ( int which_one ) // removes packagepin or pinname
{
  SharedMemory::lock shmLock;

  switch ( which_one )
    {
        case 0: // PackagePin
           if ( GetKey() != -1 )
           {
               if ( local_pin )
               {
                  Loadboard *l1 = (Loadboard *)local_pin->GetParent();           // pointer to current AB
                  if ( l1 )
                  {
                     l1->DelPin( GetKey() ); // dump packagepin at this LB index
                     local_pin = NULL;   // reset values
                     SetKey ( -1 );
                  }
               }
           }
           break;
        case 1: //PinName
          break;
    }
   return 0;
}

void dt_pin::set_user_char ( int which, const char *string )
{
   if ( string )
   {
      int len = strlen ( string );
      if ( len > 0)
      {
        if ( which == 0 )
        {
           if ( user_1 != NULL )
             free ( user_1 );
           user_1 = (char*) malloc ( (sizeof(char) * len ) + 1 );
           strcpy ( user_1, string );
        }
        else
        {
           if ( user_2 != NULL )
              free ( user_2 );
           user_2 = (char*) malloc ( (sizeof(char) * len ) + 1 );
           strcpy ( user_2, string );
        }
     }
  }
  else  // reset string to NULL !!
  {
     if ( which == 0 )
     {
        if ( user_1 != NULL )
        {
          free ( user_1 );
          user_1 = NULL;
        }
     }
     else
     {
        if ( user_2 != NULL )
        {
          free ( user_2 );
          user_2 = NULL;
        }
     }
  }
}

char* dt_pin::get_user_char ( int which )
{
  if ( which == 0 )  return ( user_1 );
  else return ( user_2 );
}

void dt_pin::reset_user()
{
   setSelect (0);
   set_user_char ( 0, NULL );
   set_user_char ( 1, NULL );
}



node_list::node_list(void) :
  ico(NULL),
  igcm(NULL),
  ilb (NULL),
  header_node(NULL),
  plane0_enable (0),  // enables this plane for display, selection
  plane0_last(0),    // total number of bgos in list
  composite_flag (False ),  // multisite stuff 11-10-94 VG
  tile_xoffset(0),
  tile_yoffset(0),  // multisite stuff 11-10-94 VG
  top_view_text(0),
  bot_view_text(0),
  font_view(6),
  top_lok(0),
  bot_lok(0),
  fnt_lok(0)
{
  header_node = new gnode;
  for ( int xx=0; xx<EVdt_NUM_OF_BGOS; xx++)
    {
      plane0[xx] = NULL;
      plane0_toc[xx] = -1;
    }
}

node_list::~node_list(void)
{
  ico = NULL;
  igcm = NULL;
  ilb = NULL;
  empty_out();
  p0_clear();   // dumps every thing
  delete header_node;
}

void node_list::assign_coordgcm ( sCOORD *xcoord, Gcm *xgcm )  // 11-18-96 VG
{
    ico = xcoord;
    igcm = xgcm;
}

void node_list::set_text_view( int top, int bot )
{
  if (top_lok == False)
    top_view_text = top; // only allow to happen when the user wants it to
  if (bot_lok == False)
    bot_view_text = bot; // only allow to happen when the user wants it to

  // filter thru the pins.
    gnode *temp = header_node->get_next();
    while ( temp != header_node )
    {
        if ( temp != NULL )
            if ( temp->bgo != NULL )
            {
                switch ( temp->bgo->setType(BGO_QUERY) )
                {
                  case BGO_DT_ROUND  :
                  case BGO_DT_SQUARE :
                    {
                        dt_pin *temp_pin = (dt_pin*)temp->bgo; // recast
                        temp_pin->text_view( top_view_text, bot_view_text );
                    }
                    break;
                  default : break;
                }
            }
        temp = temp->get_next();
    }
}

void node_list::set_font_view ( int ifont )
{
    if (fnt_lok == False)  // only allow to happen when the user wants it to
      font_view = ifont;
    gnode *temp = header_node->get_next();
    while ( temp != header_node )
    {
        if ( temp != NULL )
            if ( temp->bgo != NULL )
            {
                switch ( temp->bgo->setType(BGO_QUERY) )
                {
                  case BGO_DT_ROUND  :
                  case BGO_DT_SQUARE :
                    {
                        dt_pin *temp_pin = (dt_pin*)temp->bgo; // recast
                        temp_pin->setFont( font_view  );
                    }
                    break;
                  default : break;
                }
            }
        temp = temp->get_next();
    }
}

int node_list::get_top_view() { return (top_view_text); }
int node_list::get_bot_view() { return (bot_view_text); }
int node_list::get_font_view() { return (font_view); }
void node_list::set_top_lok ( int value ) { top_lok = value; }
void node_list::set_bot_lok ( int value ) { bot_lok = value; }
void node_list::set_fnt_lok ( int value ) { fnt_lok = value; }
int node_list::get_top_lok() { return top_lok; }
int node_list::get_bot_lok() { return bot_lok; }
int node_list::get_fnt_lok() { return fnt_lok; }


void node_list :: insert_bot(gnode* a_node_ptr)
{
    a_node_ptr->insert_before(header_node);
}

void   node_list :: empty_out(void)
{
    while(!empty())
        delete header_node->get_next();
    p0_clear();   // dumps everything
}

int    node_list :: empty(void)
{
    return( header_node->singular() );
}


/////////
/////////  Val/FT program methods 2/22/90 VG
/////////

void  node_list::extent_max( int *xmax, int *ymax )  // iicollect maximums  12/7/90 VG
{
    gnode* temp = header_node->get_next();

    TR_DEBUG0( DEVICE_TOOL, BIT_17, 0, "node_list::extent_max" );

    if ( plane0_enable == 1 ) // DRAW BACKGROUND GRAPHICS
    {
        for (int pos = 0; pos < plane0_last; pos++)
            if ( plane0[pos] != NULL ) // iicontinue evaluating
            {
                if (  (plane0[pos]->xPos() + plane0[pos]->xExt()) > *xmax )
                    *xmax = plane0[pos]->xPos() + plane0[pos]->xExt();
                if ( ( plane0[pos]->yPos() + plane0[pos]->yExt()) > *ymax )
                    *ymax = plane0[pos]->yPos() + plane0[pos]->yExt();
            }
    }
    if ( temp != NULL )
    {
        while (temp!=header_node)
        {
            if ( temp != NULL )
                if ( temp->bgo != NULL )
                {
                    if ( (temp->bgo->xPos() + temp->bgo->xExt()) > *xmax )
                        *xmax = temp->bgo->xPos() + temp->bgo->xExt();
                    if ( (temp->bgo->yPos() + temp->bgo->yExt()) > *ymax )
                        *ymax = temp->bgo->yPos() + temp->bgo->yExt();
                }
            temp = temp->get_next();
        }
    }
}

void node_list::clear_window()
{
    if ( ico->getSwid() != 0 ) // window id was not valid on creation!
        XClearWindow ( igcm->get_display(), ico->getSwid() );
}

void node_list::draw_list( int draw_dirt )                                     // draw entire viewport
{
    gnode* temp = header_node->get_next();
    XRectangle expose_area[1];

    expose_area[0].x = 0;
    expose_area[0].y = 0;
    expose_area[0].width = ico->vpW();
    expose_area[0].height = ico->vpH();
    XSetClipRectangles( igcm->get_display(), (GC)igcm->get_GC(3), 0, 0, expose_area, 1, Unsorted );
    XSetClipRectangles( igcm->get_display(), (GC)igcm->get_GC(4), 0, 0, expose_area, 1, Unsorted );

    TR_DEBUG4( DEVICE_TOOL, BIT_17, 0, "node_list::draw_list clip_rect = %d %d %d %d",
               expose_area[0].x, expose_area[0].y, expose_area[0].width, expose_area[0].height );

    if (( draw_dirt & 2 ) || ( draw_dirt == 0 ))
        draw_alignment_grid ( (COORD*)ico, 0, 0, ico->vpW(), ico->vpH() );  // draw grid on iiconotfys, exposes

    if ( composite_flag )  // create mosiac
    {
        int loop = 0, save_x = 0, sites = 4;
        extent_max( &tile_xoffset, &tile_yoffset );  // find out how big things are...
        tile_xoffset = (int) (tile_xoffset * 1.3);

        if ( plane0_enable == 1 ) // DRAW BACKGROUND GRAPHICS
        {
            for (int pos = 0; pos < plane0_last; pos++)
                if ( plane0[pos] != NULL ) // iicontinue evaluating
                {
                    save_x = plane0[pos]->getIdentity( BGO_X );
                    for ( loop = 0; loop<sites; loop++)
                    {
                        plane0[pos]->setIdentity( BGO_X, save_x + (tile_xoffset*loop) );
                        plane0[pos]->show( 0, 0, ico->vpW(), ico->vpH());
                    }
                    plane0[pos]->setIdentity( BGO_X, save_x );
                }
        }
        if ( temp != NULL )
        {
            while (temp!=header_node)
            {
                if ( temp != NULL )
                    if ( temp->bgo != NULL )
                    {
                        save_x = temp->bgo->getIdentity( BGO_X );
                        for ( loop = 0; loop<sites; loop++)
                        {
                            if  ( draw_dirt & 1 )  // only the dirty get washed
                            {
                                if ( temp->bgo->checkDirty(BGO_QUERY) != 0 )
                                {
                                    temp->bgo->setIdentity( BGO_X, save_x + (tile_xoffset*loop) );
                                    temp->bgo->show( 0, 0,ico->vpW(), ico->vpH());
                                }
                            }
                            else
                            {
                                temp->bgo->setIdentity( BGO_X, save_x + (tile_xoffset*loop) );
                                temp->bgo->show( 0, 0, ico->vpW(), ico->vpH());
                            }
                        }
                        temp->bgo->setIdentity( BGO_X, save_x );
                    }
                temp = temp->get_next();
            }
        }
    }
    else
    {

        if ( plane0_enable == 1 ) // DRAW BACKGROUND GRAPHICS
        {
            for (int pos = 0; pos < plane0_last; pos++)
                if ( plane0[pos] != NULL ) // iicontinue evaluating
                    plane0[pos]->show( 0, 0, ico->vpW(), ico->vpH());
        }

        if ( temp != NULL )
        {
            while (temp!=header_node)
            {
                if ( temp != NULL )
                    if ( temp->bgo != NULL )
                        if  ( draw_dirt & 1 )  // only the dirty get washed
                        {
                            if ( temp->bgo->checkDirty(BGO_QUERY) != 0 )
                                temp->bgo->show( 0, 0,ico->vpW(), ico->vpH());
                        }
                        else  temp->bgo->show( 0, 0, ico->vpW(), ico->vpH());
                temp = temp->get_next();
            }
        }
    }
}


void node_list::redraw_list( int rect, int recl, int recb, int recr, int draw_grid ) // redraw after an expose event
{
    int x = 0,y = 0,w = 0,h = 0;
    gnode* temp = NULL;
    XRectangle expose_area[1];

    if ( draw_grid == 1 ) draw_alignment_grid ( (iCOORD *)ico, rect, recl, recb, recr  );  // draw grid on iiconotfys, exposes

    expose_area[0].x = x = rect;
    expose_area[0].y = y = recl;
    expose_area[0].width = w = recb;
    expose_area[0].height = h = recr;
    XSetClipRectangles( igcm->get_display(), (GC)igcm->get_GC(3), 0, 0, expose_area, 1, Unsorted );
    XSetClipRectangles( igcm->get_display(), (GC)igcm->get_GC(4), 0, 0, expose_area, 1, Unsorted );

    TR_DEBUG4( DEVICE_TOOL, BIT_17, 0, "node_list::redraw_list clip_rect = %d %d %d %d",
               expose_area[0].x,
               expose_area[0].y,
               expose_area[0].width,
               expose_area[0].height );

    if ( plane0_enable == 1 ) // DRAW BACKGROUND GRAPHICS
    {
        for (int pos = 0; pos < plane0_last; pos++)
            if ( plane0[pos] != NULL ) // iicontinue evaluating
                plane0[pos]->show( 0, 0, ico->vpW(), ico->vpH()  );
    }

    if ( p0_count() == 0 )  //  returns number of things in plane.
    {
        temp = header_node->get_next();
        while (temp!=header_node)
        {
            if ( temp != NULL )
                if ( temp->bgo != NULL )
                    temp->bgo->show( x,y,w,h );
            temp = temp->get_next();
        }
    }
    else  // force ENTIRE redraw !!!
    {
        temp = header_node->get_next();
        while (temp!=header_node)
        {
            if ( temp != NULL )
                if ( temp->bgo != NULL )
                    temp->bgo->show( 0, 0, ico->vpW(), ico->vpH()  );
            temp = temp->get_next();
        }
    }
}

void node_list::redraw_from( Bgo * /* here */ ) // redraws iicontents from this bgo
{
    int found = 0;
    //  int orgx, orgy, extx, exty; // the Area
    gnode *temp = header_node->get_next();

    XRectangle expose_area[1];

    expose_area[0].x = 0;
    expose_area[0].y = 0;
    expose_area[0].width = ico->vpW();
    expose_area[0].height = ico->vpH();
    XSetClipRectangles( igcm->get_display(), (GC)igcm->get_GC(3), 0, 0, expose_area, 1, Unsorted );
    XSetClipRectangles( igcm->get_display(), (GC)igcm->get_GC(4), 0, 0, expose_area, 1, Unsorted );

    TR_DEBUG4( DEVICE_TOOL, BIT_17, 0, "node_list::redraw_from clip_rect = %d %d %d %d",
               expose_area[0].x,
               expose_area[0].y,
               expose_area[0].width,
               expose_area[0].height );

    if ( plane0_enable == 1 ) // DRAW BACKGROUND GRAPHICS
    {
        for (int pos = 0; pos < plane0_last; pos++)
            if ( plane0[pos] != NULL ) // iicontinue evaluating
                plane0[pos]->show( 0, 0, ico->vpW(), ico->vpH()  );
    }

    while ( temp != header_node )  // find "here" object
    {
        if ( temp != NULL )
            if ( temp->bgo != NULL )
                temp->bgo->show( 0, 0, ico->vpW(), ico->vpH()  );
        temp = temp->get_next();
    }
}


void* node_list::find_exact(int findx, int findy, int delta ) // finds object from (+/- delta) origin point
{
    gnode* temp = header_node->get_prev();
    int rx = 0, ry = 0;

    TR_DEBUG0( DEVICE_TOOL, BIT_17, 0, "node_list::find_exact()" );

    while (temp!=header_node)
    {
        if ( temp->bgo != NULL )
        {
            rx =  temp->bgo->xPos();
            ry =  temp->bgo->yPos();
            if ( (( findx - delta < rx ) && ( findx + delta > rx ))
                 && (( findy - delta < ry ) && ( findy + delta > ry )) )
                return ( temp->bgo );  // taker
        }
        temp = temp->get_prev();
    }
    return ( NULL ); // no takers
}

void* node_list::find_object(int findx, int findy )     // finds first object that iicontains findx,findy
{                                                       // reverse direction of search 4/4/90 VG
    gnode* temp = header_node->get_prev();                // now has to search ENTIRE list, but is more intelligent.
    TR_DEBUG0( DEVICE_TOOL, BIT_17, 0, "node_list::find_object()" );

    while (temp!=header_node)
    {
        if ( temp->bgo != NULL )
            if ( temp->bgo->pt_check( findx,findy ) == 1 )
                return ( temp->bgo );

        temp = temp->get_prev();
    }

    if ( plane0_enable == 1 ) // SEARCH REVERSE ORDER !!!!
    {
        for (int pos = plane0_last-1; pos >= 0; pos-- )
            if ( plane0[pos] != NULL ) // iicontinue evaluating
                if ( plane0[pos]->pt_check( findx,findy ) == 1 )
                    return ( plane0[pos] );
    }

    return ( NULL );  // no takers
}


void* node_list::get_selected_object( int select_level )     // finds first selected object in the list
{                                          // reverse this one too...
    gnode* temp = header_node->get_prev();
    TR_DEBUG0( DEVICE_TOOL, BIT_17, 0, "node_list::get_selected_object()" );

    while (temp!=header_node)
    {
        if ( temp->bgo != NULL )
            if ( temp->bgo->setSelect(BGO_QUERY) == select_level ) return ( temp->bgo );  // return selected object
        temp = temp->get_prev();
    }

    if ( plane0_enable == 1 ) // DRAW BACKGROUND GRAPHICS
    {
        for (int pos = 0; pos < plane0_last; pos++)
            if ( plane0[pos] != NULL ) // iicontinue evaluating
                if ( plane0[pos]->setSelect(BGO_QUERY) == select_level )
                    return ( plane0[pos] );
    }

    return (NULL);  // no takers
}


void* node_list::get_selected_type( int bgo_object_type, int select_level )  // finds  selected type object in the list
{
    gnode* temp = header_node->get_prev();
    TR_DEBUG0( DEVICE_TOOL, BIT_17, 0, "node_list::get_selected_type()" );

    while (temp!=header_node)
    {
        if ( temp->bgo != NULL )
            if ( temp->bgo->setSelect(BGO_QUERY) == select_level )
                if ( temp->bgo->setType(BGO_QUERY) == bgo_object_type )
                    return ( temp->bgo );  // return selected object
        temp = temp->get_prev();
    }

    if ( plane0_enable == 1 ) // DRAW BACKGROUND GRAPHICS
    {
        for (int pos = 0; pos < plane0_last; pos++)
            if ( plane0[pos] != NULL ) // iicontinue evaluating
                if ( plane0[pos]->setSelect(BGO_QUERY) == select_level )
                    if ( plane0[pos]->setType(BGO_QUERY) == bgo_object_type )
                        return ( plane0[pos] );  // return selected object
    }

    return (NULL);  // no takers
}

void node_list::erase_all_pin_graphics() // for use with autogenerated adapterboard
{
  gnode *temp = header_node->get_next();
  gnode *tprev = NULL;
  Bgo *tbgo = NULL;

  TR_DEBUG0( DEVICE_TOOL, BIT_17, 0, "node_list::erase_all_pin_graphics()" );

  while (temp!=header_node)
    {
      if ( temp->bgo != NULL )
	{
	  tbgo = (Bgo*)temp->bgo; // dump gfx object
	  temp->bgo = NULL;       // null out LL reference
	  tprev = temp->get_prev();   // hold prev pointer
	  delete temp;            // remove LL node ??
	  temp = tprev;
	  tbgo->EraseALL();      // erase offending object
	  if ( tbgo ) delete tbgo;  // call BGO destructor
	}
      temp = temp->get_next();
    }
}

void node_list::delete_selected_objects()  // deletes ALL selected objects in the list
{
    gnode *temp = header_node->get_next();
    gnode *tprev = NULL;
    Bgo *tbgo = NULL;

    TR_DEBUG0( DEVICE_TOOL, BIT_17, 0, "node_list::delete_selected_objects()" );

    while (temp!=header_node)
    {
        if ( temp->bgo != NULL )
            if ( temp->bgo->setSelect(BGO_QUERY) > 0 )
            {
                tbgo = (Bgo*)temp->bgo; // dump gfx object
                temp->bgo = NULL;       // null out LL reference
                tprev = temp->get_prev();   // hold prev pointer
                delete temp;            // remove LL node ??
                temp = tprev;
                tbgo->EraseALL(); // erase offending object
                if ( tbgo ) delete tbgo;  // call BGO destructor
            }
        temp = temp->get_next();
    }
    draw_list(1);
}

void* node_list::named_object_actions( const char *name , int action ) // find, delete, select, based on name, returns obj ptr
{
    gnode *temp = header_node->get_next();
    gnode *tprev = NULL;
    Bgo *tbgo = NULL;

    TR_DEBUG0( DEVICE_TOOL, BIT_17, 0, "node_list::namedobject_actions()" );

    if ( !name ) return ((void*)NULL);

    while (temp!=header_node)
    {
        if ( temp->bgo != NULL )
            if ( temp->bgo->getName() )
                if ( strcmp ( name, temp->bgo->getName()) == 0 ) // matched, qualified to delete
                {
                    switch ( action )
                    {
                      case 1 : // select
                        temp->bgo->setSelect(1);
                        return ((void*) temp->bgo );
                      case 2 : // unselect
                        temp->bgo->setSelect(0);
                        return ((void*) temp->bgo );
                      case 3 : // delete
                        tbgo = (Bgo*)temp->bgo;   // dump gfx object
                        temp->bgo = NULL;         // null out LL reference
                        tprev = temp->get_prev(); // hold prev pointer
                        delete temp;              // remove LL node ??
                        temp = tprev;
                        if ( tbgo ) delete tbgo;  // call BGO destructor
                        return ((void*) NULL );
                      default :  // return objs pointer
                        return ((void*) temp->bgo );
                    }
                }
        temp = temp->get_next();
    }
    return((NC_CHAR)"Unknown");
}


void node_list::clear_select( int select_level )  // unselects ALL levels of  selected objects in the list
{
    gnode* temp = header_node->get_next();
    Bgo *sentinal = NULL;

    TR_DEBUG0( DEVICE_TOOL, BIT_17, 0, "node_list::clear_select()" );

    while (temp!=header_node)
    {
        if ( temp->bgo != NULL )
            if ( temp->bgo->setSelect(BGO_QUERY) == select_level )
            {
                //  	 if ( sentinal == NULL ) sentinal = temp->bgo;
                temp->bgo->setSelect (0);
            }
        temp = temp->get_next();
    }

    if ( plane0_enable == 1 ) // DRAW BACKGROUND GRAPHICS
    {
        for (int pos = 0; pos < plane0_last; pos++)
            if ( plane0[pos] != NULL ) // iicontinue evaluating
                if ( plane0[pos]->setSelect(BGO_QUERY) == select_level )
                    plane0[pos]->setSelect(0);
    }

    //  redraw_from( sentinal );
}

int node_list::element_count()  // number of nodes in the list
{
    int i = 0;
    gnode* temp = header_node->get_next();
    TR_DEBUG0( DEVICE_TOOL, BIT_17, 0, "node_list::element_count()" );

    while (temp!=header_node)
    {
        if ( temp->bgo != NULL ) i++;
        temp = temp->get_next();
    }
    return (i);
}


// go through the list and return the nth item
void* node_list::get_element (int nth)  // 88916
{
  int ii = 0;
  gnode* temp = header_node->get_next();
  TR_DEBUG1( DEVICE_TOOL, BIT_17, 0, "node_list::get_element(%d)", nth );
  while (nth >=0 && temp!=header_node)
    {
      if ( temp->bgo != NULL )
	{
	  if ( ii == nth ) return (void*)temp->bgo;
	  ii++;
	}
      temp = temp->get_next();
    }
  return (NULL);
}



void* node_list::get_bgo_at_loadboard_index ( int index ) // returns dt_pin at lb index N
{                                                         // used internally by hilight pins
    gnode *trace = NULL;

    TR_DEBUG1( DEVICE_TOOL, BIT_17, 0, "node_list::get_bgo_at_loadboard_index(%d)", index  );

    trace = header_node->get_next();
    while ( trace != header_node )
    {
        if ( trace->bgo != NULL )
            switch ( trace->bgo->setType(BGO_QUERY) )
            {
              case BGO_DT_ROUND  :
              case BGO_DT_SQUARE :
                {
                    dt_pin *temp_pin = (dt_pin*)trace->bgo; // recast
                    if ( temp_pin )
                    {
                        //   if ( temp_pin->GetKey() == index )
                        //    return ( temp_pin );
                        PackagePin *lp = temp_pin->get_lp();
                        if ( lp )
                            if ( lp->GetPgid() == index )
                                return ( temp_pin );
                    }
                }
                break;
            }
        trace = trace->get_next();
    }
    return ( NULL ); // no pin found !
}


void node_list::select_screen( int start_x, int start_y, int extx, int exty, int action, int data )  // select everything in the rectangle
{
    gnode *trace = NULL;
    gnode *tprev = NULL;
    dt_pin *dp = NULL;

    TR_DEBUG0( DEVICE_TOOL, BIT_17, 0, "node_list::select_screen()"  );

    trace = header_node->get_next();
    while ( trace != header_node )
    {
        if ( trace->bgo != NULL )
        {
            if ( ( trace->bgo->setType(BGO_QUERY) == BGO_DT_ROUND ) || ( trace->bgo->setType(BGO_QUERY) == BGO_DT_SQUARE ))
            {
                dp = ( dt_pin*)trace->bgo;
                switch ( action )
                {
                  case 1 : // toggle pin existence
                    if ( dp->screen_check( start_x, start_y, extx, exty ) == 1 ) // dump these pinz
                    {
                        dp->remove_sm_pin (0); // remove sm instance before BGO is dumped !!
                        delete dp; // call dt_pin destuctor
                        dp = NULL;
                        tprev = trace->get_prev();
                        delete trace;
                        trace = tprev;
                    }
                    break;
                  case 2: // add to pingroup -- target PGID == data
                    if ( dp->screen_check( start_x, start_y, extx, exty ) == 1 )
                    {
                        dp->setSelect(1);
                        if ( dp->GetKey() >= 0 )
                        {
                            ev_PG_Union_Equals ( data, dp->GetKey() );
                            dp->show( 0, 0, 32000, 32000 );     // the whole window
                        }
                    }
                    break;
                  case 3 : // assign pintype ??
                    break;
                  default : // just select them
                    if ( dp->screen_check( start_x, start_y, extx, exty ) == 1 ) dp->setSelect( 1 );
                    break;
                }

            }
        }
        trace = trace->get_next();
    }
}

int node_list::p0_count() //  returns number of things in plane - actually the last used index
{
    return ( plane0_last );
}

int node_list::p0_num_bgos() // gets the number of things in the plane 88916
{
    int num = 0;

    TR_DEBUG0( DEVICE_TOOL, BIT_17, 0, "node_list::p0_num_bgos()" );

    for (int i = 0; i < EVdt_NUM_OF_BGOS; i++ )
    {
        if (plane0[i] != NULL )
        {
            num++;
        }
    }
    return (num);
}

Bgo_sm* node_list::p0_get ( int nth )   // gets nth object at entry_index 88916
{
  int ii = 0;

  TR_DEBUG1( DEVICE_TOOL, BIT_17, 0, "node_list::p0_get(%d)", nth );
  for (int index = 0; index < EVdt_NUM_OF_BGOS; index++)
  {
     if ( plane0[index] != NULL )
     {
         if ( ii == nth )
         {
             return plane0[index];
         }
         ii++;
     }
  }
  return (NULL);
}

int node_list::p0_enable ( int value )   // gets/sets  plane0_enable value
{
    TR_DEBUG2 ( DEVICE_TOOL, BIT_27, 0, "node_list::p0_enable (%d) = %d ", value, plane0_enable );
    if ( value != -1 )  plane0_enable = value;
    return (  plane0_enable );
}

void  node_list::p0_clear()   // dumps everything
{
    TR_DEBUG0( DEVICE_TOOL, BIT_27, 0, "node_list::p0_clear()");
    for (int i = 0; i < EVdt_NUM_OF_BGOS; i++)
    {
        if ( plane0[i] != NULL )  // recast & dump Bgos ???
        {
            delete plane0[i];
            plane0[i] = NULL;
        }
        plane0_toc[i] = -1; // table of iicontents for SM
    }
    plane0_last = 0;
}

int node_list::p0_find( Bgo_sm *entry )  // finds object and returns entry_index
{
    static int pos = -1;

    TR_DEBUG1 ( DEVICE_TOOL, BIT_27, 0, "node_list::p0_find(%X)",entry );
    for ( pos = 0; pos < EVdt_NUM_OF_BGOS; pos++) // search ENTIRE list 5-10-93 VG
        if ( plane0[pos] != NULL ) // iicontinue evaluating
            if (  plane0[pos] == entry ) return ( pos );
    return (-1); // not found
}

void node_list::p0_insert ( Bgo_sm *entry, int entry_index  )   // inserts entry at entry index, update list, toc, SM
{
    TR_DEBUG2 ( DEVICE_TOOL, BIT_10, 0, "node_list::p0_insert(%X, %d)", entry, entry_index );
    if ( entry_index >= 0 && entry_index < EVdt_NUM_OF_BGOS )
    {
        if ( plane0[entry_index] != NULL ) delete plane0[entry_index]; // make it clean
        plane0[entry_index] = entry;
        if ( entry_index >= plane0_last ) plane0_last = entry_index + 1; // make it clean
    }
    //   p0_write_toc(); // writes plane0 toc to SM
}

void node_list::p0_update_sm ( Bgo_sm *entry )   // finds and pushes entry to bottom, update list, toc, SM
{
    int  pos = 0;
    Bgo_sm *temp = NULL;
    SharedMemory::lock shmLock;

    if ( entry == NULL ) // do all!
    {
        TR_DEBUG1 ( DEVICE_TOOL, BIT_27, 0, "node_list::p0_update_sm (%X)",entry );
        for ( pos = 0; pos < EVdt_NUM_OF_BGOS; pos++) // search ENTIRE list 5-10-93 VG
            if ( plane0[pos] != NULL ) // iicontinue evaluating
            {
                temp = plane0[pos];
                switch ( temp->setType(BGO_QUERY) )
                {
                  case BGO_generic_line: ((gen_line*)temp)->write_back_sm( ilb ); break;
                  case BGO_generic_fcircle: ((gen_fcircle*)temp)->write_back_sm( ilb ); break;
                  case BGO_generic_circle: ((gen_circle*)temp)->write_back_sm( ilb ); break;
                  case BGO_WRITE: ((evui_write*)temp)->write_back_sm( ilb ); break;
                  case BGO_generic_rect: ((gen_rect*)temp)->write_back_sm( ilb ); break;
                  case BGO_generic_frect: ((gen_frect*)temp)->write_back_sm( ilb ); break;
                  default : break;
                }
            }
    }
    else
    {

        pos = p0_find ( entry );
        TR_DEBUG3( DEVICE_TOOL, BIT_10, 0, "node_list::p0_update_sm(%X) pos = %d, num=%d", entry , pos, plane0_last);
        if ( pos >= 0 )
        {
            temp = plane0[pos];
            switch ( temp->setType(BGO_QUERY) )
            {
              case BGO_generic_line: ((gen_line*)temp)->write_back_sm( ilb ); break;
              case BGO_generic_fcircle: ((gen_fcircle*)temp)->write_back_sm( ilb ); break;
              case BGO_generic_circle: ((gen_circle*)temp)->write_back_sm( ilb ); break;
              case BGO_WRITE: ((evui_write*)temp)->write_back_sm( ilb ); break;
              case BGO_generic_rect: ((gen_rect*)temp)->write_back_sm( ilb ); break;
              case BGO_generic_frect: ((gen_frect*)temp)->write_back_sm( ilb ); break;
              default : break;
            }
        }
    }
}

void  node_list::p0_push ( Bgo_sm *entry )   // finds and pushes entry to bottom, update list, toc, SM
{
    int i = 0, pos = 0;
    Bgo_sm *temp = NULL;

    pos = p0_find ( entry );
    TR_DEBUG3( DEVICE_TOOL, BIT_10, 0, "node_list::p0_push(%X) pos = %d, num=%d", entry , pos, plane0_last);
    if ( pos >= 0 )
    {
        temp = plane0[pos];
        plane0[pos] = NULL;
        for ( i = pos; i<plane0_last-1; i++ )
        {
            plane0[i] = plane0[i+1]; // "pull up" ptrs
            TR_DEBUG2 ( DEVICE_TOOL, BIT_10, 0, "node_list::p0_push(), iicoping %d to %d", i+1, i );
        }
        plane0[plane0_last-1] = temp;
        TR_DEBUG1 ( DEVICE_TOOL, BIT_10, 0, "node_list::p0_push(), dumping temp to %d", plane0_last-1 );
        p0_write_toc(); // writes plane0 toc to SM
    }
}


void  node_list::p0_pop ( Bgo_sm *entry )   // finds and pops entry to top, update list, toc, SM
{
    int i = 0, pos = 0;
    Bgo_sm *temp = NULL;

    pos = p0_find ( entry );
    TR_DEBUG3( DEVICE_TOOL, BIT_10, 0, "node_list::p0_pop(%X) pos = %d, num=%d", entry, pos, plane0_last );
    if ( pos >= 0 )
    {
        temp = plane0[pos];
        plane0[pos] = NULL;
        for ( i = pos; i>0; i-- ) plane0[i] = plane0[i-1]; // "pull up" ptrs
        plane0[0] = temp;
        p0_write_toc(); // writes plane0 toc to SM
    }
}

void  node_list::p0_delete ( Bgo_sm *entry ) // finds and removes entry from list, update list, toc, SM
{
    int i = 0, pos = 0;

    TR_DEBUG1 ( DEVICE_TOOL, BIT_10, 0, "node_list::p0_delete(%X)",entry );

    pos = p0_find ( entry );
    TR_DEBUG3 ( DEVICE_TOOL, BIT_10, 0, "node_list::p0_delete(%X), pos = %d, num=%d",entry, pos, plane0_last );
    if ( pos >= 0 )
    {
       Bgo_sm* killed = plane0[pos];
        for ( i = pos; i<plane0_last-1; i++ )
        {
            plane0[i] = plane0[i+1]; // "pull up" ptrs
            TR_DEBUG2 ( DEVICE_TOOL, BIT_10, 0, "node_list::p0_delete(), iicoping %d to %d", i+1, i );
        }
        if( killed ) delete killed;
        plane0[plane0_last-1] = NULL;  //swat last

        //find the last valid entry 5-10-93 VG
        for ( i = 0; i< EVdt_NUM_OF_BGOS; i++ )
            if ( plane0[i] != NULL ) plane0_last = i+1;
        p0_write_toc(); // writes plane0 toc to SM
    }
}

void  node_list::p0_add ( Bgo_sm *entry )    // adds entry to top of list, update list, toc, SM
{
    TR_DEBUG2 ( DEVICE_TOOL, BIT_10, 0, "node_list::p0_add(%X), key = %d", entry, entry->GetKey());
    for ( int i = 0; i< EVdt_NUM_OF_BGOS; i++ )
        if ( plane0[i] != NULL ) plane0_last = i+1;

    if( plane0_last < EVdt_NUM_OF_BGOS) {
	plane0[plane0_last] = entry;
	plane0_last++;
    }

    p0_write_toc(); // writes plane0 toc to SM
}

void  node_list::p0_write_toc() // writes plane0 toc to SM
{
    SharedMemory::lock shmLock;
    int pos = 0;

    if ( ilb )  // pointer to current AB
    {
        TR_DEBUG0 ( DEVICE_TOOL, BIT_10, 0, "node_list::p0_write_toc()" );
        for (pos = 0; pos < EVdt_NUM_OF_BGOS; pos++)
        {
            if ( plane0[pos] != NULL ) // iicontinue evaluating
            {
                plane0_toc[pos] = plane0[pos]->GetKey();
                ilb->ChangeBackInt ( 0, pos, plane0_toc[pos] ); // write sm toc
                switch ( plane0[pos]->setType(BGO_QUERY) )
                {
                  case BGO_WRITE :
                    TR_DEBUG3 ( DEVICE_TOOL, BIT_10, 0, "%d.%d = key %d - text", pos, plane0_last, plane0_toc[pos] ); break;
                  case BGO_generic_rect :
                    TR_DEBUG3 ( DEVICE_TOOL, BIT_10, 0, "%d.%d = key %d - rect", pos, plane0_last, plane0_toc[pos] ); break;
                  case BGO_generic_frect :
                    TR_DEBUG3 ( DEVICE_TOOL, BIT_10, 0, "%d.%d = key %d - frect", pos, plane0_last, plane0_toc[pos] ); break;
                  case BGO_generic_circle  :
                    TR_DEBUG3 ( DEVICE_TOOL, BIT_10, 0, "%d.%d = key %d - circle", pos, plane0_last, plane0_toc[pos] ); break;
                  case BGO_generic_fcircle :
                    TR_DEBUG3 ( DEVICE_TOOL, BIT_10, 0, "%d.%d = key %d - fcircle", pos, plane0_last, plane0_toc[pos] ); break;
                  default : // nothing
                    TR_DEBUG3 ( DEVICE_TOOL, BIT_10, 0, "%d.%d = key %d - unknown", pos, plane0_last, plane0_toc[pos] ); break;

                }
            }
            else
            {
                ilb->ChangeBackInt ( 0, pos, -1 ); // write sm toc
                TR_DEBUG2 ( DEVICE_TOOL, BIT_10, 0, "%d.%d = NULL", pos, plane0_last );
            }
        }
    } else TR_DEBUG0( DEVICE_TOOL, BIT_10, 0, "node_list::p0_write_toc iicouldnt get lb ptr");

}


//
// this file handles packing/unpacking of BGOs to SM and search&destroy missions
// 4/5/90 VG

void node_list::pin_factory ( Loadboard* xlb )
{                         //reconstruct_pin () make a bgo dt_pin at LB load time
    gnode *trace = NULL;  // create new linked list node ...
    PackagePin *lp  = NULL;
    int bgo_pin_shape = 0, shape = 0 , pin = 0, pins = 0, ii = 0;

    TR_DEBUG1( DEVICE_TOOL, BIT_16, 0, "pin_factory( 0x%X)", xlb  );
    ilb = xlb;
    clear_window();
    empty_out();  // clear out linked list TOTALLY, leave head intact.
    p0_clear();
    p0_enable (1);   // gets/sets  plane0 enable value

    if ( ilb )
    {
      SharedMemory::lock shmLock;
      pins = ilb->NumOfPins();
        TR_DEBUG1( DEVICE_TOOL, BIT_16, 0, "pin_factory() %d pins ", pins );
        if ( pins > 0 )
        {
            for (pin=0; pin<pins; pin++)
            {
                lp = ilb->GetPin( pin );
                TR_DEBUG2( DEVICE_TOOL, BIT_16, 0, "pin_factory() pin %d LP = 0x%X ", pin, lp );
                if ( lp )
                {
                    bgo_pin_shape = lp->GetShapeNumber();
                    trace = new gnode;  // create new linked list node ...
                    if ( trace )
                    {
                        dt_pin *DR = new dt_pin ( ico, igcm );
                        if ( DR )
                        {
                            if ( bgo_pin_shape > 100 ) // handle new text drawing 3-12-94 VG
                            {
                                shape = bgo_pin_shape - 100;
                                DR->set_horz_text ( False );
                            }
                            else shape = bgo_pin_shape;
                            DR->setType ( shape );  // removed all that crap that made it not work, 4-18-95 VG
                            DR->setWCXY ( lp->GetXpos(), lp->GetYpos() );
                            DR->SetKey ( pin );                  // set index FIRST
                            DR->link_pin( ilb, lp );            // then link to loadpin

                            if (!IsPinDrawn(DR))
                            {
                                // Move this object out of the visible area of the 'Graphics' window
                                // while it is invisible
                                DR->setIdentity (BGO_X, -(DR->getIdentity(BGO_EX)) );
                                DR->setIdentity (BGO_Y, -(DR->getIdentity(BGO_EY)) );
                            }
                            char *trash = DR->pin_text (1);        // invoke pinName if any
                            DR->setColors ( DEVICE_PIN_FG, DEVICE_PIN_BG );
                            DR->text_view( top_view_text, bot_view_text ); // returns the setting of pin display dialog
                            DR->setFont ( font_view ); // autoscale ???
                            trace->bgo = (Bgo*)DR;                 // assign to LL
                            if ( trace->bgo )
                            {
                                //  trace->bgo->show(  0, 0, Co->vpW(), Co->vpH() );     // the whole window
                                insert_bot ( trace );
                            }
                        }
                    }
                }
            }
        }

        char buffer[132];
        pins = ilb->NumOfBacks();  // do backs
        TR_DEBUG1( DEVICE_TOOL, BIT_16, 0, "pin_factory() %d backs", pins );
        if ( pins > EVdt_NUM_OF_BGOS )  // alert the user 6-7-94 VG
        {
	  sprintf ( buffer, "There are %d graphics objects defined, The limit is %d.", pins, EVdt_NUM_OF_BGOS );
	    AlertStatus ( buffer );
            pins = EVdt_NUM_OF_BGOS;
        }
        if ( pins > 0 )
        {
            char *xstr = NULL;
            int backdata[16], bgo_entry = 0, got_data = 0;
            for ( pin=0; pin<pins; pin++)   // get n-1 backs, 0=TOC
            {
                bgo_entry = ilb->GetBackInt( 0, pin ); // read "key" of bgo at this index...
                TR_DEBUG2( DEVICE_TOOL, BIT_16, 0, "pin_factory()  back %d = %d", pin, bgo_entry );
                if ( bgo_entry >= 0 && bgo_entry != TR_NO_INT) // its it allocated and not TOC ???
                {
                    for (ii=0; ii<16; ii++) // get # of args params
                    {
                        got_data = ilb->GetBackInt( bgo_entry, ii );   // get args
                        TR_DEBUG3 ( DEVICE_TOOL, BIT_28, 0, "*** Back[%2d] data[%2d] = %d", bgo_entry, ii, got_data );
                        backdata[ii] = got_data;
                    }
                    xstr = (char*)ilb->GetBackStr(bgo_entry);
                    TR_DEBUG2( DEVICE_TOOL, BIT_16, 0, "pin_factory() back %d string = %s", pin,  xstr ? xstr : "" );
                    graphics_factory ( pin, bgo_entry, backdata,  xstr );   // send it off
                }
            }  // end back for
        } // end num
        autosize_display();
        draw_list();
    }
}

void node_list::pin_factory ( int what_kind, int x, int y, int , int , int usepin )
{                                      //   add_dt_pin()
    SharedMemory::lock shmLock;
    int lb_index = 0;
    PackagePin *lp = NULL;
    gnode *trace = NULL;

    if ( ilb == NULL )
    {
        return ;
    }

    int xp = x;  // sprs 1167, 1176 :  7-29-93 VG
    int yp = y;
    if ( xp < 1 ) xp = 1;
    if ( yp < 1 ) yp = 1;

    if ( ilb )
      {
	if ( usepin == -1 ) // legacy way
	  {
	    lp = ilb->AllocPin();  // create pin first
	  }
	else // lookup pin in AB
	  {
	    lp = ilb->GetPin ( usepin );
	  }

        if ( lp )
        {
            trace = new gnode;  // create new linked list node ...
            if ( trace )
            {
                switch ( what_kind )
                {
                  case 1 : // dt_pin round
                    {
                        dt_pin *round_pin = new dt_pin ( ico, igcm );
                        if ( round_pin )
                        {
                            lp->PutXYpos ( xp, yp );
                            if ( what_kind == 3 )   // new pin drawing 3-12-94 VG
                            {
                                lp->PutShapeNumber( BGO_DT_ROUND + 100 );
                                round_pin->set_horz_text ( False );
                            }
                            else lp->PutShapeNumber( BGO_DT_ROUND );
                            lb_index = lp->GetIndex();
                            round_pin->setColors ( DEVICE_PIN_FG, DEVICE_PIN_BG  );
                            round_pin->SetKey ( lb_index  );
                            round_pin->link_pin ( ilb, lp );
                            MarkPinAsDrawn(round_pin);
                            round_pin->text_view(  top_view_text, bot_view_text  ); // returns the setting of pin display dialog
                            round_pin->setFont ( font_view );
                            round_pin->show (0,0,32000,32000);
                            trace->bgo = (Bgo*)round_pin; // assign to LL
                            TR_DEBUG0 ( DEVICE_TOOL, BIT_16, 0, "add_dt_pin(ROUND) ok" );
                            insert_bot ( trace );
			    //    return;
                        }
                    }
                    break;
                  case 2 : // dt_pin square
                    {
                        dt_pin *square_pin = new dt_pin ( ico, igcm );
                        if ( square_pin )
                        {
                            lp->PutXYpos ( xp,yp );
                            lb_index = lp->GetIndex(); // is this even needed anymore ???
                            if ( what_kind == 4 )   // new pin drawing 3-12-94 VG
                            {
                                lp->PutShapeNumber( BGO_DT_SQUARE + 100 );
                                square_pin->set_horz_text ( False );
                            }
                            else lp->PutShapeNumber( BGO_DT_SQUARE );
                            square_pin->setType ( BGO_DT_SQUARE ); // make it a square pin
                            square_pin->setColors ( DEVICE_PIN_FG, DEVICE_PIN_BG  );
                            square_pin->SetKey ( lb_index );
                            square_pin->link_pin ( ilb, lp );
                            MarkPinAsDrawn(square_pin);
                            square_pin->text_view( top_view_text, bot_view_text  ); // returns the setting of pin display dialog
                            square_pin->setFont ( font_view ); // autoscale ???
                            square_pin->show (0,0,32000,32000);
                            trace->bgo = (Bgo*)square_pin; // assign to LL
                            TR_DEBUG0 ( DEVICE_TOOL, BIT_16, 0, "add_dt_pin(SQUARE) ok" );
                            insert_bot ( trace );
			    //                            return;
                        }
                    }
                    break;
                } // switch
            } // trace
        } // lp
        else
            TR_DEBUG0 ( DEVICE_TOOL, BIT_16, 0, "add_dt_pin() allocing LP failed" );
    } // ab
    TR_DEBUG0 ( DEVICE_TOOL, BIT_16, 0, "add_dt_pin() failed, Make a loadboard first - genius." );
}


void node_list::graphics_factory( int what_kind, int x, int y, int icolor, int ifont )
{                                // add_draw_object()
    SharedMemory::lock shmLock;
    Bgo_sm *trace = NULL;
    int sm_key = -1;
    TR_DEBUG5 ( DEVICE_TOOL, BIT_16, 0, "node_list::graphics_factory(%d,%d,%d,%d,%d)",
                what_kind, x, y, icolor, ifont );

    if ( ilb == NULL )  return;

    clear_select ();  // clear everything

    if ( ilb )
    {
        if ( what_kind > 2 )
        {
            sm_key = ilb->AllocBack();
            if ( sm_key < 1 ) return;  // 0 = toc,  error !!!!!
            TR_DEBUG2 ( DEVICE_TOOL, BIT_16, 0,
                        "node_list::graphics_factory adding draw type %d got AllocBack ( %d)",
                        what_kind, sm_key );
        }
        switch ( what_kind )
        {
          case 3 : // rect
            {
                gen_rect *GR = new  gen_rect ( ico, igcm );
                GR->SetKey ( sm_key );
                trace= (Bgo_sm*)GR; // assign to LL
                trace->setWCXY ( x,y );
                trace->setColors ( icolor, -1 );
                trace->setSelect(1);
                GR->write_back_sm ( ilb );
                p0_add ( trace );
            }
            break;
          case 4 : // frect
            {
                gen_frect *GF = new gen_frect ( ico, igcm );
                GF->SetKey ( sm_key );
                trace = (Bgo_sm*)GF; // assign to LL
                trace->setWCXY ( x,y );
                trace->setColors ( icolor, -1 );
                trace->setSelect(1);
                GF->write_back_sm ( ilb );
                p0_add ( trace );
            }
            break;
          case 5 : // circle
            {
                gen_circle *gC = new gen_circle ( ico, igcm );
                gC->SetKey ( sm_key );
                trace  = (Bgo_sm*)gC;  // assign to LL
                trace->setWCXY ( x,y );
                trace->setColors ( icolor, -1 );
                trace->setSelect(1);
                gC->write_back_sm ( ilb );
                p0_add ( trace );
            }
            break;
          case 6 : // filled circle
            {
                gen_fcircle *gf = new gen_fcircle ( ico, igcm );
                gf->SetKey ( sm_key );
                trace = (Bgo_sm*)gf; // assign to LL
                trace->setWCXY ( x,y );
                trace->setColors ( icolor, -1 );
                trace->setSelect(1);
                gf->write_back_sm ( ilb );
                p0_add ( trace );
            }
            break;
          case 7 : // text/write
            {
                evui_write *Wrf = new evui_write ( ico, igcm );
                Wrf->display_font ( ifont );
                Wrf->calc_extents();
                Wrf->SetKey ( sm_key );
                trace = (Bgo_sm*)Wrf; // assign to LL
                trace->setWCXY ( x,y );
                trace->setColors ( icolor, -1 );
                trace->setSelect(1);
                Wrf->write_back_sm ( ilb );
                p0_add ( trace );
            }
            break;
          case 8 : // transparent text
            {
                evui_write *Wrt = new evui_write ( ico, igcm );
                Wrt->display_font ( ifont );
                Wrt->calc_extents();
                Wrt->SetKey ( sm_key );
                Wrt->display_style ( 1 );
                trace = (Bgo_sm*)Wrt; // assign to LL
                trace->setWCXY ( x,y );
                trace->setColors ( icolor, -1 );
                trace->setSelect(1);
                Wrt->write_back_sm ( ilb );
                p0_add ( trace );
            }
            break;
          default : // nothing
            trace = NULL;
            break;
        }
    }
    return;   // error condition.
}


void node_list::graphics_factory(int position, int sm_key, int data[16], char* name )
{     // reanimate_object() remake BGO derivitives, reading data from SM
    int v = 0;
    Bgo_sm *trace = NULL;

    TR_DEBUG3 ( DEVICE_TOOL, BIT_16, 0, "node_list::graphics_factory (%d, %d, int[16], %s)", position, sm_key, name ? name : "" );

    switch ( data[0] ) // aka identity[BGO_TYPE]
    {
      case BGO_WRITE :
        {
            evui_write *w = new evui_write ( ico, igcm ); // create a new write
            if ( w )
            {
                for ( v=0; v<16; v++ )  w->setIdentity( v, (int)data[v]);  // blasts in this BGOs identity array
                if ( name ) w->setName ( name );
                w->SetKey ( sm_key );
                trace= (Bgo_sm*)w; // assign to LL
            }
        }
        break;

      case BGO_generic_rect :
        {
            gen_rect *GR = new  gen_rect ( ico, igcm );
            if ( GR)
            {
                for ( v=0; v<16; v++ )
                    GR->setIdentity( v, (int)data[v]);  // blasts in this BGOs identity array
                if ( name ) GR->setName ( name );
                GR->SetKey ( sm_key ); // overwite KEY
                trace = (Bgo_sm*)GR; // assign to LL
            }
        }
        break;

      case BGO_generic_frect :
        {
            gen_frect *GF = new gen_frect ( ico, igcm );
            if ( GF )
            {
                for ( v=0; v<16; v++ )
                    GF->setIdentity( v, (int)data[v]);  // blasts in this BGOs identity array
                if ( name ) GF->setName ( name );
                GF->SetKey ( sm_key );
                trace = (Bgo_sm*)GF; // assign to LL
            }
        }
        break;

      case BGO_generic_circle  :
        {
            gen_circle *gC = new gen_circle ( ico, igcm );
            if ( gC )
            {
                for ( v=0; v<16; v++ )  gC->setIdentity( v, (int)data[v]);  // blasts in this BGOs identity array
                if ( name ) gC->setName ( name );
                gC->SetKey ( sm_key );
                trace = (Bgo_sm*)gC;  // assign to LL
            }
        }
        break;

      case BGO_generic_fcircle :
        {
            gen_fcircle *gf = new gen_fcircle ( ico, igcm );
            if ( gf )
            {
                for ( v=0; v<16; v++ )  gf->setIdentity( v, (int)data[v]);  // blasts in this BGOs identity array
                if ( name ) gf->setName ( name );
                gf->SetKey ( sm_key );
                trace = (Bgo_sm*)gf; // assign to LL
            }
        }
        break;

      default : // nothing
        TR_DEBUG2 ( DEVICE_TOOL, BIT_16, 0, "Unknown object %d encountered (%d)", sm_key,  data[0] );
        /*
        fprintf ( stderr, "Unknown object %d encountered (%d)\n", sm_key,  data[0] );
	fprintf( stderr, "\n\tThe above message has been courteously generated His Royal Highness: Val Greene.\n" );
	fprintf( stderr, "\tWe, his subjects, are all gratefully indebted to him both for the conciseness\n" );
	fprintf( stderr, "\tand clarity of this message. We patiently await His Highness's attention to\n" );
	fprintf( stderr, "\tthis matter, and acknowledge that 31 days is but an instant in the developement\n" );
	fprintf( stderr, "\tcycle of this, the device tool. Further noted, is His Highness's priviledge of\n" );
	fprintf( stderr, "\tutilizing stderr for His error messages. Presummably, this is due to the utter\n" );
	fprintf( stderr, "\trobustness of His software and the intuitive nature of all of His user interfaces;\n" );
	fprintf( stderr, "\trare is the occaision when a user encounters an error. For those seeking\n" );
	extern char *tr_program_name;
	fprintf( stderr, "\tthe challenge of determining the true meaning of this message, it is generated\n" );
	fprintf( stderr, "\tnear line %d of %s in %s.\n", __LINE__, __FILE__, tr_program_name );
        */
        //
        //  I'd like to thank the Academy for this lovely pre-written speech, My agent and my mentor DVO.
        //
        trace = NULL;
        break;
    }

    if ( trace)
    {
        trace->checkRB(0); // clears the RB bit Just-in-Case
        trace->setSelect(0); // unselect if
        p0_insert ( trace, position ); //      head->insert_top ( trace );
    }
}

void node_list::autosize_display()
{
    int xdim=0, ydim=0;
    float xscale=0.0, yscale=0.0;

    TR_DEBUG0 ( DEVICE_TOOL, BIT_0, 0, "node_list::autosize_display()" );

    extent_max ( &xdim, &ydim ); // collect max extents

    if ( xdim == 0 && ydim == 0 ) return; // no action for shut-ins

    xscale = ico->vpW() / float(xdim+75);
    yscale = ico->vpH() / float(ydim+75);

    ico->setViewportOrigin ( 0,0 );

    if ( xscale < yscale )
    {
        TR_DEBUG2 ( DEVICE_TOOL, BIT_0, 0, " autosize_display()  xscale = %f, yscale = %f choose xscale...",  xscale, yscale   );
        if ( xscale < 0.01 ) xscale = 0.01; // spr.826 9-21-92 VG
        if ( xscale > 1.0 ) xscale = 1.0;
        ico->setScaling( xscale, xscale );
    }
    else
    {
        TR_DEBUG2 ( DEVICE_TOOL, BIT_0, 0, "autosize_display()  xscale = %f, yscale = %f choose yscale...",  xscale, yscale   );
        if ( yscale < 0.01 ) yscale = 0.01; // spr.826 9-21-92 VG
        if ( yscale > 1.0 ) yscale = 1.0;
        ico->setScaling( yscale, yscale );
    }
}

bool node_list::IsPinDrawn(dt_pin* pin)
{
    PackagePin* pPin = pin->get_lp();
    std::vector<dt_pin*>::iterator it;
    for(it = m_arrDrawedPins.begin(); it != m_arrDrawedPins.end(); ++it)
    {
        if ((*it)->get_lp() == pPin)
            return true;
    }
    return false;
}

void node_list::MarkPinAsDrawn(dt_pin* pin)
{
    m_arrDrawedPins.push_back(pin);
}

void node_list::DeletePinFromDrawnArr(dt_pin* dt_Pin)
{
    PackagePin* pPin = dt_Pin->get_lp();
    DeletePackagePinFromDrawnArr(pPin);
}

void node_list::DeletePackagePinFromDrawnArr(PackagePin* pPin)
{
    std::vector<dt_pin*> arrSwap;
    std::vector<dt_pin*>::iterator it;
    for(it = m_arrDrawedPins.begin(); it != m_arrDrawedPins.end(); ++it)
    {
        if ((*it)->get_lp() != pPin)
            arrSwap.push_back(*it);
    }
    m_arrDrawedPins.swap(arrSwap);
}





