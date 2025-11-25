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


#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <X11/Intrinsic.h>
#include <Xm/Xm.h>
#include <xpm.h>

/// these functions appear in /vobs/src/4gl/primitives/pm_cache.cxx
extern Pixmap CreateXpmPixmap( Widget, XpmImage *xpm);
extern Pixmap CreateTransparentPixmap(Widget parent, Pixmap pixmap, Pixmap mask,
                               unsigned int width, unsigned int height);

