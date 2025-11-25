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
//
//  viewport operations 11/13/89 VG
//  protected setLimits workspace max values 2/28/90 VG 
//  setViewportOrigin changed to allow -1 for no change of origin 4/6/90 VG
//  added clearWindow method 3/16/93 VG
//  7-31-93 VG added dCOORD for upcoming projects
//
//  ***** DO NOT EDIT WITHOUT REVIEW FROM enVision UI DEPT. ******
//

#include "coord.hxx" 
#include <cstdint>
                             

//
//  base coordinate system methods
//
//

COORD::COORD()
    {
       wsx = 0;
       wsy = 0;         // workspace origin,
       wsw = 32000;
       wsh = 32000;     // workspace extents
       vpw = 0;
       vph = 0;         // viewport extents
       translatex = 0;
       translatey = 0;  // viewport origin
       scalex = 1.0;
       scaley = 1.0;    // default scaling factors
       swid = 0;
    }

void COORD::DebugDump()  // 9-20-93 VG
{
   fprintf ( stderr, "COORD::DebugDump() size = %zd bytes, address = 0x%tX, Window = 0x%X\n", sizeof ( COORD ), (uintptr_t)this, swid ); // 32_to_64_porting
   fprintf ( stderr, "   workspace origin x = %d, y = %d,  workspace extents w = %d, h = %d\n",  wsx, wsy,  wsw,  wsh );  // workspace 
   fprintf ( stderr, "   viewport origin  x = %d, y = %d , viewport extents w = %d, h= %d\n", translatex, translatey , vpw, vph ); // viewport 
   fprintf ( stderr, "   scale factor x = %3.3f, y = %3.3f\n", scalex, scaley  ); 
}

void COORD::clearWindow( Display *display_pointer ) // clears "swid" window, and flushes 3-16-93 VG
{
    if ( display_pointer == 0 || swid == 0 ) return; // error rejection
    XClearWindow( display_pointer, swid ); // clear window
    XFlush( display_pointer );  // and process pending x events
}

void COORD::setLimits ( int xorigin, int yorigin, int xextent, int yextent ) // define limits 
{
    wsx = xorigin;
    wsy = yorigin;
    if ( xextent > 0 ) wsw = xextent;
    if ( yextent > 0 )  wsh = yextent;      // coordinate origin, extents
}

void COORD::setViewportExtents ( int vmin, int vmax ) // define limits 
{
    vpw = vmin;
    vph = vmax;  // viewport extent 
}

void COORD::setViewportOrigin ( int transx, int transy ) // viewport origin
{ 
  if ( transx != -1 )
   if ( transx < wsx ) translatex = wsx;
     else if ( transx > wsw ) translatex = wsw;
       else translatex = transx;

  if ( transy != -1 )
    if ( transy < wsy ) translatey = wsy;
     else if ( transy > wsh ) translatey = wsh;
       else translatey = transy;                 // translated viewport origin
}               

int COORD::tX() // returns current translateX
{ 
  return ( translatex );
}                 

int COORD::tY() // returns current translateY
{ 
  return ( translatey );
}                                          

int COORD::vpW() // returns viewport X extent
{ 
  return ( vpw  );
}                 

int COORD::vpH() // returns viewport Y extent
{ 
  return ( vph );
}                                          

int COORD::wsW() // returns workspace X extent
{ 
  return ( wsw );
}                 

int COORD::wsH() // returns workspace Y extent
{ 
  return ( wsh );
}                                          

void COORD::setScaling( float xscale, float yscale )  // define scaling factors 
{
  scalex = xscale;
  scaley = yscale;   // scale factor to apply
}          

float COORD::sfX() // returns current X scaling factor 
{ 
   return ( scalex );
}

float COORD::sfY() // returns current Y scaling factor 
{
   return ( scaley );
}

#ifdef __cplusplus
double rint(double);	/* In the SunOS math library - NOT ANSI, POSIX or SVID! */
#endif

int COORD::sX ( int valueX ) // return scaled X coordinate
{
  if ( scalex == 1.0 ) return(valueX);
   else
   return (int)( ev_rint ( (float)valueX * scalex ) );
}

int COORD::sY ( int valueY ) // return scaled Y coordinate
{
  if ( scaley == 1.0 ) return(valueY);
   else
   return (int)( ev_rint ( (float)valueY * scaley ) );
}

int COORD::dX ( int valueX ) // return unscaled X coordinate
{
  if ( scalex == 1.0 ) return(valueX);
   else
   return (int)( ev_rint ( (float)valueX / scalex ) );
}

int COORD::dY ( int valueY ) // return unscaled Y coordinate
{
  if ( scaley == 1.0 ) return(valueY);
   else
   return (int)( ev_rint ( (float)valueY / scaley ) );
} 

int COORD::sTX ( int valueX ) // return scaled X coordinate - offset
{
  if ( scalex == 1.0 ) return(valueX-translatex);
   else
   return (int)( ev_rint ( (float)(valueX-translatex) * scalex ) );
}

int COORD::sTY ( int valueY ) // return scaled Y coordinate - offset
{
  if ( scaley == 1.0 ) return(valueY-translatey);
   else
   return (int)( ev_rint ( (float)(valueY-translatey) * scaley ) );
}
                                                                      
int COORD::dTX ( int valueX ) // return unscaled X coordinate + offset
{
  if ( scalex == 1.0 ) return(valueX + translatex);
   else
   return (int)( ev_rint ( (float)valueX / scalex ) +translatex );
}

int COORD::dTY ( int valueY ) // return unscaled Y coordinate + offset
{
  if ( scaley == 1.0 ) return(valueY+translatey);
   else
   return (int)( ev_rint ( (float)valueY / scaley ) + translatey );
} 


//
//  integer scaling coordinate system methods
//
//

iCOORD::
iCOORD()
{
   wsx = 0;
   wsy = 0;          // workspace origin,
   wsw = 32000;
   wsh = 32000;      // workspace extents
   vpw = 0;
   vph = 0;          // viewport extents
   translatex = 0;
   translatey = 0;   // viewport origin
   scalex = 1.0;
   scaley = 1.0;     // default scaling factors
   swid = 0;
   iscaleX = 0;      // scale factor to apply
   iscaleY = 0;
}

void iCOORD::DebugDump()  // 9-20-93 VG
{
   fprintf ( stderr, "iCOORD::DebugDump() size = %zd bytes, address = 0x%tX, Window = 0x%X\n", sizeof ( COORD ), (uintptr_t)this, swid ); // 32_to_64_porting
   fprintf ( stderr, "   workspace origin x = %d, y = %d,  workspace extents w = %d, h = %d\n",  wsx, wsy,  wsw,  wsh );  // workspace 
   fprintf ( stderr, "   viewport origin  x = %d, y = %d , viewport extents w = %d, h= %d\n", translatex, translatey , vpw, vph ); // viewport 
   fprintf ( stderr, "   scale factor x = %3.3f, y = %3.3f, int scale factor x = %d, y = %d\n", scalex, scaley , iscaleX,  iscaleY ); 
}

void iCOORD::setScaling( float xscale, float yscale )  // define scaling factors 
{
  iscaleX = ev_rint ( xscale );
  iscaleY = ev_rint ( yscale );   // scale factor to apply
}          

float iCOORD::sfX() // returns current X scaling factor 
{ 
   return ( (float) iscaleX );
}

float iCOORD::sfY() // returns current Y scaling factor 
{
   return ( (float) iscaleY );
}

int iCOORD::sX ( int valueX ) // return scaled X coordinate
{
  if ( iscaleX == 1 ) return(valueX);
   else
   return ( ev_rint ( valueX * iscaleX ) );
}

int iCOORD::sY ( int valueY ) // return scaled Y coordinate
{
  if ( iscaleY == 1 ) return(valueY);
   else
   return ( ev_rint ( valueY * iscaleY ) );
}

int iCOORD::dX ( int valueX ) // return unscaled X coordinate
{
  if ( iscaleX == 1 ) return(valueX);
   else
   return ( ev_rint ( valueX / iscaleX ) );
}

int iCOORD::dY ( int valueY ) // return unscaled Y coordinate
{
  if ( iscaleY == 1 ) return(valueY);
   else
   return ( ev_rint ( valueY / iscaleY ) );
} 

int iCOORD::sTX ( int valueX ) // return scaled X coordinate - offset
{
  if ( iscaleX == 1 ) return(valueX-translatex);
   else
   return ( ev_rint ( (valueX-translatex) * iscaleX ) );
}

int iCOORD::sTY ( int valueY ) // return scaled Y coordinate - offset
{
  if ( iscaleY == 1 ) return(valueY-translatey);
   else
   return ( ev_rint ( (valueY-translatey) * iscaleY ) );
}
                                                                      
int iCOORD::dTX ( int valueX ) // return unscaled X coordinate + offset
{
  if ( iscaleX == 1 ) return(valueX + translatex);
   else
   return ( ev_rint ( valueX / iscaleX ) +translatex  );
}

int iCOORD::dTY ( int valueY ) // return unscaled Y coordinate + offset
{
  if ( iscaleY == 1 ) return(valueY+translatey);
   else
   return ( ev_rint ( valueY / iscaleY ) + translatey  );
} 


//
//  digital integer scaling coordinate system methods
//
//
void dCOORD::DebugDump()  // 9-20-93 VG
{
   fprintf ( stderr, "dCOORD::DebugDump() size = %zd bytes, address = 0x%tX, Window = 0x%X\n", sizeof ( COORD ), (uintptr_t)this, swid ); // 32_to_64_porting
   fprintf ( stderr, "   workspace origin x = %d, y = %d,  workspace extents w = %d, h = %d\n",  wsx, wsy,  wsw,  wsh );  // workspace 
   fprintf ( stderr, "   viewport origin  x = %d, y = %d , viewport extents w = %d, h= %d\n", translatex, translatey , vpw, vph ); // viewport 
   fprintf ( stderr, "   scale factor x = %3.3f, y = %3.3f, int scale factor x = %d, y = %d\n", scalex, scaley , iscaleX,  iscaleY ); 
}

void dCOORD::setScaling( float xscale, float yscale )  // define scaling factors 
{
  iscaleX = ev_rint ( xscale );
  iscaleY = ev_rint ( yscale );   // scale factor to apply
}          

float dCOORD::sfX() // returns current X scaling factor 
{ 
   return ( (float) iscaleX );
}

float dCOORD::sfY() // returns current Y scaling factor 
{
   return ( (float) iscaleY );
}

int dCOORD::sX ( int valueX ) // return scaled X coordinate
{
  if ( iscaleX == 1 ) return(valueX);
   else
   return ( ev_rint ( valueX * iscaleX ) );
}

int dCOORD::sY ( int valueY ) // return scaled Y coordinate
{
  if ( iscaleY == 1 ) return(valueY);
   else
   return ( ev_rint ( valueY * iscaleY ) );
}

int dCOORD::dX ( int valueX ) // return unscaled X coordinate
{
  if ( iscaleX == 1 ) return(valueX);
   else
   return ( ev_rint ( valueX / iscaleX ) );
}

int dCOORD::dY ( int valueY ) // return unscaled Y coordinate
{
  if ( iscaleY == 1 ) return(valueY);
   else
   return ( ev_rint ( valueY / iscaleY ) );
} 

int dCOORD::sTX ( int valueX ) // return scaled X coordinate - offset
{
  if ( iscaleX == 1 ) return(valueX-translatex);
   else
   return ( ev_rint ( (valueX-translatex) * iscaleX ) );
}

int dCOORD::sTY ( int valueY ) // return scaled Y coordinate - offset
{
  if ( iscaleY == 1 ) return(valueY-translatey);
   else
   return ( ev_rint ( (valueY-translatey) * iscaleY ) );
}
                                                                      
int dCOORD::dTX ( int valueX ) // return unscaled X coordinate + offset
{
  if ( iscaleX == 1 ) return(valueX + translatex);
   else
   return ( ev_rint ( valueX / iscaleX ) +translatex  );
}

int dCOORD::dTY ( int valueY ) // return unscaled Y coordinate + offset
{
  if ( iscaleY == 1 ) return(valueY+translatey);
   else
   return ( ev_rint ( valueY / iscaleY ) + translatey  );
} 


