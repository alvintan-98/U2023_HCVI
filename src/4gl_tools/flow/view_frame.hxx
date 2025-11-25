////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//       Confidential and Proprietary.  Copyright (C) 1993 by LTX/Trillium,       //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//  LTX/Trillium reserves all rights, title and interest with respect to copying, //
//  modification or the distribution of such software programs and associated     //
//  documentation.                                                                //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////

#ifndef _view_frame_hxx_
#define _view_frame_hxx_

#include <stdio.h>
#include <stdlib.h>

#ifndef _matrix_frame_hxx_
#include <matrix_frame.hxx>
#endif


#ifndef _bgo_frame_hxx_
#endif

///define BIN_COLOR  BGO_I13
#define TEXT_COLOR   BGO_19
#define BORDER_COLOR BGO_20
#define RO_COLOR     BGO_21
#define SELECT_COLOR BGO_22
#define ERROR_COLOR BGO_23

class xbin : public bgo_frame
{
   public :

     xbin( COORD *system, Gcm *GCm ) ;
     ~xbin()
    {
    };
     void display ( int x_entry, int y_entry );   // display actual object
     void resetSafe();
};


#endif
