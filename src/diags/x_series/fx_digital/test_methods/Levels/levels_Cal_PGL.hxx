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
// Module:  levels_Cal_PGL.cxx
//
// Purpose: External functions for levels calibration
//
// History:
//          070201 -mpb- Rev. 1.0  Created.
//
////////////////////////////////////////////////////////////////////////////////////

#if !defined(LEVELS_CAL_PGL_HXX)
#define LEVELS_CAL_PGL_HXX

#include "levels_funcs.hxx"

tm_rslt PGLCal(Opt_struct &Opt);
tm_rslt VRefVTrmCal(Opt_struct &Opt);
tm_rslt HVTrmCal(Opt_struct &Opt);
tm_rslt VRefCalHV(Opt_struct &Opt);
// tm_rslt PGLCalSerial(PEC_Head *PEC_Config, Opt_struct &Opt);

#endif
