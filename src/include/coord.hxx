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
//   coordinate system object  11/22/89 VG
//
//  ***** DO NOT EDIT WITHOUT REVIEW FROM enVision UI DEPT. ******, that means YOU, neela!
//  9-20-93 VG added DebugDump() nad initializing values in constructors.
//
//                          
#ifndef _coord_hxx_         
#define _coord_hxx_         

#include <stdio.h>
                             
#ifndef __math_h
#include  <math.h>
#endif

#ifndef _XLIB_H_
#include  <X11/Xlib.h>
#endif

#ifdef __cplusplus
double rint(double);	/* In the SunOS math library - NOT ANSI, POSIX or SVID! */
#endif
inline int ev_rint( double x )
{
	// may have to implement this someday, but for now...
	return (int)rint(x);
}


class COORD  // the base coordinate system
{
   protected :             
    int wsx, wsy;                // workspace origin,
    int wsw, wsh;                // workspace extents
    int vpw, vph;                // viewport extents
    int translatex, translatey;  // viewport origin
    float scalex, scaley;        // default scaling factors

   public :      
    signed int swid;          // public subwindow id
    COORD (); 

    virtual ~COORD() {};
    virtual void setLimits ( int xorigin, int yorigin, int xextent, int yextent ); // define limits 
    virtual void setViewportOrigin ( int transx, int transy );                     // viewport origin
    virtual void setViewportExtents ( int vmin, int vmax );                        // viewport limits 
    virtual int tX();               // returns current translateX (viewport origin)
    virtual int tY();               // returns current translateY (vp origin)
    virtual int wsW();              // returns workspace X extent ( ws origin is assumed to be 0,0 )
    virtual int wsH();              // returns workspace Y extent
    virtual int vpW();              // returns viewport X extent
    virtual int vpH();              // returns viewport Y extent
    virtual void setScaling( float xscale, float yscale ); // define scaling factors 
    virtual float sfX();            // returns current X scaling factor 
    virtual float sfY();            // returns current Y scaling factor 
    virtual int sX ( int valueX );  // return scaled X coordinate
    virtual int sY ( int valueY );  // return scaled Y coordinate
    virtual int dX ( int valueX );  // return unscaled X coordinate
    virtual int dY ( int valueY );  // return unscaled Y coordinate
    virtual int sTX ( int valueX ); // return scaled X coordinate - offset
    virtual int sTY ( int valueY ); // return scaled Y coordinate - offset
    virtual int dTX ( int valueX ); // return unscaled X coordinate + offset
    virtual int dTY ( int valueY ); // return unscaled Y coordinate + offset
    virtual signed int get_window_id ()  {   return swid; }

    signed int getSwid () { return swid; }      
    void setSwid ( signed int wid ) { swid = wid; }      
    void clearWindow( Display *display_pointer ); // clears "swid" window, and flushes 3-16-93 VG
    virtual void DebugDump();  // 9-20-93 VG
};       

class sCOORD  : public COORD  // float scaling coordinate system
{
};       

class iCOORD  : public COORD  // integer scaling coordinate system
{
   private :
    int iscaleX;                // scale factor to apply
    int iscaleY;                

   public :
    iCOORD();
    void setScaling( float xscale, float yscale ); // define scaling factors 
    float sfX();            // returns current X scaling factor 
    float sfY();            // returns current Y scaling factor 
    int sX ( int valueX );  // return scaled X coordinate
    int sY ( int valueY );  // return scaled Y coordinate
    int dX ( int valueX );  // return unscaled X coordinate
    int dY ( int valueY );  // return unscaled Y coordinate
    int sTX ( int valueX ); // return scaled X coordinate - offset
    int sTY ( int valueY ); // return scaled Y coordinate - offset
    int dTX ( int valueX ); // return unscaled X coordinate + offset
    int dTY ( int valueY ); // return unscaled Y coordinate + offset
    void DebugDump();  // 9-20-93 VG
};       


class dCOORD  : public COORD  // digital (pixel) integer scaling coordinate system
{
   private :
    int iscaleX;     // scale factor to apply
    int iscaleY;                

   public :
    dCOORD()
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
    void setScaling( float xscale, float yscale ); // define scaling factors 
    float sfX();            // returns current X scaling factor 
    float sfY();            // returns current Y scaling factor 
    int sX ( int valueX );  // return scaled X coordinate
    int sY ( int valueY );  // return scaled Y coordinate
    int dX ( int valueX );  // return unscaled X coordinate
    int dY ( int valueY );  // return unscaled Y coordinate
    int sTX ( int valueX ); // return scaled X coordinate - offset
    int sTY ( int valueY ); // return scaled Y coordinate - offset
    int dTX ( int valueX ); // return unscaled X coordinate + offset
    int dTY ( int valueY ); // return unscaled Y coordinate + offset
    void DebugDump();  // 9-20-93 VG
};       


#endif



