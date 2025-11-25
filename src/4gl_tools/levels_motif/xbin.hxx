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

class special_bgo : public bgo_frame
{        
   public : 

     special_bgo( COORD *system, Gcm *GCm ); 

     ~special_bgo() 
      { 
      };

     void display ( int x_entry, int y_entry );   // display actual object 
     void resetSafe();

};
                              
#endif
