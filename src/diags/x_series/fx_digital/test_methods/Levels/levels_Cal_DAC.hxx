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
// Module:  levels_Cal_DAC.hxx
//
// Purpose: External functions for PECHV DAC cal/ck/ver
//
// History:
//          070611 -mpb- Rev. 1.0  Created.
//
////////////////////////////////////////////////////////////////////////////////////
#include "levels_funcs.hxx"

#if !defined(LEVELS_CAL_DAC_HXX)
#define LEVELS_CAL_DAC_HXX
enum dcv_levelType{ DCV_VOLTAGE = 0,
		DCV_PGL_CURRENT = 1,
		DCV_PPMU_CURRENT = 2
};

tm_rslt CalPECHV_DACs(Opt_struct &Opt);
#endif
