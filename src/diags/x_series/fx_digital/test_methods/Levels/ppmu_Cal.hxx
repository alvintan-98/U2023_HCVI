////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2006 by LTX,                 //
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
// Module:  ppmu_Cal.hxx
//
// Purpose: Functions for PPMU cal
//
// History:
//          061201 -mpb- Rev. 1.0  Created.
//
////////////////////////////////////////////////////////////////////////////////////

#if !defined(PPMU_CAL_HXX)
#define PPMU_CAL_HXX

#include "levels_funcs.hxx"

tm_rslt PpmuVoltageMeasCal(Opt_struct Opt);
tm_rslt PpmuVoltageForceCal(Opt_struct Opt);
tm_rslt PpmuClampCal(Opt_struct Opt);
tm_rslt PpmuICal(Opt_struct Opt);
tm_rslt PpmuResCal(Opt_struct Opt);
tm_rslt PpmuCompare(Opt_struct Opt);
#endif
