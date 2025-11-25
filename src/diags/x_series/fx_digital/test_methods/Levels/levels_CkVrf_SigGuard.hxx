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
// Module:  levels_CkVrf_SigGuard.hxx
//
// Purpose: Functions for levels check/verify
//
// History:
//          070201 -mpb- Rev. 1.0  Created.
//
////////////////////////////////////////////////////////////////////////////////////

#if !defined(LEVELS_CKVRF_SIGGUARD_HXX)
#define LEVELS_CKVRF_SIGGUARD_HXX

#include "levels_funcs.hxx"

tm_rslt SignalGuardTest(Opt_struct &Opt);
tm_rslt SignalGuardTestSerial(Opt_struct &Opt);

#endif
