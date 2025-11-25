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
// Module:  ppmu_CkVrf.hxx
//
// Purpose: Functions for PPMU check/verify
//
// History:
//          061201 -mpb- Rev. 1.0  Created.
//
////////////////////////////////////////////////////////////////////////////////////

#if !defined(PPMU_CKVRF_HXX)
#define PPMU_CKVRF_HXX

#include "levels_funcs.hxx"

tm_rslt PpmuVoltageTest(Opt_struct Opt);
tm_rslt PpmuClampTest(Opt_struct Opt);
tm_rslt PpmuImTest(Opt_struct Opt);
tm_rslt PpmuIfTest(Opt_struct Opt);

#endif
