////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2007 by LTX,                 //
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
// Module:  levels_Cal.hxx
//
// Purpose: Functions for levels cal
//
// History:
//          070201 -mpb- Rev. 1.0  Created.
//
////////////////////////////////////////////////////////////////////////////////////

#if !defined(LEVELS_CAL_DRIVE_HXX)
#define LEVELS_CAL_DRIVE_HXX

#include "levels_funcs.hxx"

tm_rslt DriverCal(Opt_struct &Opt);
tm_rslt DriverCalSerial(Opt_struct &Opt);

#endif
