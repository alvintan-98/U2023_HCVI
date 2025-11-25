////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 1993 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    Trillium reserves all rights, title and interest with respect to copying,   //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
// 4-3-93, 6-2-93, 9-24-93 VG

#ifndef _xbin_hxx_
#define _xbin_hxx_

#ifndef _bgo_frame_hxx_
#include <bgo_frame.hxx>
#endif

#define BIN_COLOR  BGO_I13
#define TEXT_COLOR   BGO_19
#define BORDER_COLOR BGO_20
#define RO_COLOR     BGO_21
#define SELECT_COLOR BGO_22
#define ERROR_COLOR  BGO_23
#define SELECT_STATE BGO_23

#define BGO_RADIO_TYPE  BGO_FRAME_TYPE + 77
#define BGO_CHECK_TYPE  BGO_FRAME_TYPE + 78
#define BGO_NORMAL_TYPE BGO_FRAME_TYPE + 79

class xbin : public bgo_frame
{
   public :

     xbin( COORD *system, Gcm *GCm );

    ~xbin()
    {
    };

     void display ( int x_entry, int y_entry );   // display actual object
     void resetSafe();

};

class ybin : public bgo_frame  // 10-27-94 VG
{
   public :

     ybin( COORD *system, Gcm *GCm );

     ~ybin() { };

     void display ( int x_entry, int y_entry );   // display actual object
     void resetSafe();
     int GetSelectState ();

};




#endif
