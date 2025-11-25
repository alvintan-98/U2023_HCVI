////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 1989 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//  LTX reserves all rights, title and interest with respect to copying,          //
//  modification or the distribution of such software programs and associated     //
//  documentation.                                                                //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
///
/*********************************************************************
    This is the include file for DoubleClick.cxx 
 	This file contains routines that support double-click actions using mouse button 1
    File:   DoubleClick.hxx
    Author: Jim Ward
    Date:   6/28/90 
*********************************************************************/


#ifndef DOUBLE_CLICK_HXX
#define DOUBLE_CLICK_HXX

#include <stdio.h>
#include <X11/Xlib.h> 

#include <tr_typedefs.h>

#define MAX_CLICK_TIME 		1000	
#define MIN_CLICK_TIME 		100	
#define DEFAULT_CLICK_TIME	200

extern Time LoadDoubleClickDefault( Display *DisplayP, const char *program_name);
extern boolean DoubleClickAction (Time newtime, Time oldtime, Time delta_click);

#endif
