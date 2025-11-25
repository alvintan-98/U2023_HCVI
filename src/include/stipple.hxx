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
// Photo class 12/20/89 VG
// photo rev 2 6-5-90 VG
// bitmap/stipple object 7-11-90 VG

#ifndef _stipple_hxx_
#define _stipple_hxx_

#include <stdio.h>
#include <string.h>

#include <X11/Xlib.h>
#include <X11/Xutil.h>

#ifndef DO_SAUILIB
#ifndef PRIMITIVES_H  // for TR_find_file
#include <primitives.h>
#endif
#else
#include <SaUi_Utility.hxx>
#endif

class Stipple  // bitmap based object
{ 
   private : 
     Display *dP;

   public:  
     Pixmap stipple_pixmap;  // mono only icon
     unsigned int stipple_w, stipple_h; // icon w,h 

     Stipple (const char *disk_file, Display *displayP, Window swid );
     ~Stipple ();
     int load (const char *disk_file, Display *displayP, Window swid );  
     Pixmap getStipple() { return (stipple_pixmap); }
     int swidth() { return (stipple_w); }
     int sheight() { return (stipple_h); }
};    

#endif



