////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 1997 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//
// Author: Michael P. Bruno
// Module: FX1_ev_bft_array.cxx
// Created: Dec 14, 2007
// Description:
//             Tester specific function for ev_bft_array class.
//
// History:
//           2007/12/14 -mpb- SPR 117649 - New file
//           2009/04/04 -mpb- SPR 125225 - Fix issue with bogus data getting written
//                                         to PEDHIDEL.
//
////////////////////////////////////////////////////////////////////////////////////

#if !defined(__EV_BFT_H__)
#include <ev_bft.h>
#endif

#if !defined(__HWP_H__)
#endif

#if !defined(evPIN_HXX)
#endif



void ev_bft_array::
writeDiffDriveCal(ev_bft_Norm *bftPtr, int32 t_pin)
{
   int32 RF_Cal = bftPtr->GetDiffDriveRF_Cal(t_pin);
   if ((RF_Cal != TR_NO_INT) && (RF_Cal != -1))
   {
      RF_Cal = (RF_Cal & 0x1F001F) | 0x80808080;  //AND out coarse values, add in write protects
      evReg.Write (PEDHIDEL, t_pin, RF_Cal);
   }
}
