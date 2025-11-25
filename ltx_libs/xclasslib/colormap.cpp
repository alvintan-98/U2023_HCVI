// colormap.cxx - source for color utilities
//
//  Copyright 1991 (unpublished), LTX Corporation, Westwood, MA
//  
//                      All rights reserved.
// 
// Revision History
// 
//  02-04-94    judd    Deleted unnecessary #includes.
//  12-07-93 	wendy   coloramp.hxx is no longer a local include file
//			because it is being moved up to xclasslib
//  05-20-93 	wendy   coloramp.hxx is now a local include file.
//  05-10-91    jfs     Created.
// 

#include "include/ltx_std.h"
#include <X11/Intrinsic.h>
//#include <X11/Xos.h>
#include <Xm/Xm.h>
#include <string.h>
#include <stdio.h>

// static information which only has to be gotten once

BOOL      init   = {NO};
INT       depth;
Colormap  cmap;
Display  *disp;
INT       screen;

/*-h- Pixel NameToPixel (Widget w, const char *cname)
 *
 *    ColorToPixel returns the pixel value corresponding to the
 *    string cname in the rgb color database.
 */
Pixel NameToPixel (Widget w, const char *cname)
    {
    XColor exact_def;
    XColor colorcell_def;
    Status s;
    if (!init)
        {
        disp    = XtDisplay(w);
        screen  = DefaultScreen (disp);
        depth   = DisplayPlanes (disp, screen);
        cmap    = DefaultColormap (disp, screen);
        init = YES;
        }
                                     
    colorcell_def.pixel = 5;
    if ((!strcmp (cname, "black")))              // just do it
        return (BlackPixel (disp, screen));

    else if (depth == 1)
        return (WhitePixel (disp, screen)); // monochrome colors = white

    else if (!(s = XAllocNamedColor(disp, cmap, cname, &colorcell_def, &exact_def)))
        return (WhitePixel (disp, screen)); // unknown colors are white

    else
        return (exact_def.pixel);
    }
