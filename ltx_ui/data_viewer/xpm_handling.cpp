
////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2010 LTXCredence             //
//                         Milpits, California.                                   //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTXCredence reserves all rights, title and interest with respect to copying,//
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
// Copyright (C) LTXCredence 2010
// Author: Mylene Marquez
// Created: Feb 10, 2010


#include <xpm_handling.hxx>
/// these functions appear in /vobs/src/4gl/primitives/pm_cache.cxx

// http://www.motifzone.net/tmd/articles/Kurt_Huhner/jun96.html
// http://www.motifzone.net/tmd/articles/Kurt_Huhner/june96_pixmap_func.html
// by Kurt Huhner
// Copyright © 1995-96 Kurt Huhner, All Rights Reserved. Used With Permission.
/*===========================================================================*/
/*==========================    CreateXpmPixmap    ==========================*/
/*===========================================================================*/

Pixmap CreateXpmPixmap(Widget widget, XpmImage *xpm)
{
    Display *display = NULL;
    Window window = 0L;
    Pixmap pixmap = None, shapemask= None, temp= None;

    /************************************************************/
    /*  Get the display and window.                             */
    /************************************************************/
    display = XtDisplay(widget);
    window = XtWindow(widget);
    if ( window == 0 )
      window = DefaultRootWindow(display);


    /**************************************************************/
    /*  Create the pixmap and, if neccessary, make it transparent */
    /**************************************************************/
    XpmCreatePixmapFromXpmImage(display, window, xpm,
              &temp, &shapemask, NULL);
    if (shapemask > 0)
    {
        pixmap = CreateTransparentPixmap(widget, temp,
                        shapemask, xpm->width, xpm->height);
        XFreePixmap(display, temp);
        XFreePixmap(display, shapemask);
    }
    else
        pixmap = temp;

    return pixmap;
}

/*===========================================================================*/
/*======================    CreateTransparentPixmap    ======================*/
/*===========================================================================*/

Pixmap CreateTransparentPixmap(Widget parent, Pixmap pixmap, Pixmap mask,
                               unsigned int width, unsigned int height)
{
    GC gc;
    XGCValues gcvalues;
    Pixmap transpix = None;
    Display *display = NULL;
    Window window = 0L;
    Screen *screen = NULL;
    Pixel background = 0L, foreground = 1L;


    /************************************************************/
    /*  Get the display, window, screen and background and      */
    /*  foreground colors from the parent.                      */
    /************************************************************/
    display = XtDisplay(parent);
    window = XtWindow(parent);
    if ( window == 0 ) window = DefaultRootWindow(display ); // added 3-13-02 VG
    screen = DefaultScreenOfDisplay(display);
    XtVaGetValues(parent, XmNbackground, &background,
                          XmNforeground, &foreground, NULL);


    /************************************************************/
    /*  Allocate the new pixmap.                                */
    /************************************************************/
    transpix = XCreatePixmap(display, window, width, height,
                             DefaultDepthOfScreen(screen));


    /************************************************************/
    /*  Create a GC to fill in the pixmap - no clipping and the */
    /*  foreground color the same as the background color.      */
    /************************************************************/
    gcvalues.background = background;
    gcvalues.foreground = background;
    gcvalues.clip_mask = 0;
    gc = XtAllocateGC(parent, 0, GCBackground | GCForeground | GCClipMask,
                      &gcvalues, 0, 0);
    XFillRectangle(display, transpix, gc, 0, 0, width, height);


    /************************************************************/
    /*  Now set the clipping mask and copy the pixmap into the  */
    /*  new pixmap.                                             */
    /************************************************************/
    XSetClipMask(display, gc, mask);
    XCopyArea(display, pixmap, transpix, gc, 0, 0, width, height, 0, 0);


    /************************************************************/
    /*  Reset the clipmask and free the GC.                     */
    /************************************************************/
    XSetClipMask(display, gc, 0);
    XtReleaseGC(parent, gc);

    return transpix;
}


