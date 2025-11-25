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
// Module:  ppmuCalSupportFuncs.hxx
//
// Purpose: External functions for HSIO ppmu cal
//
// History:
//          20100310 -nbg- Rev. 1.0  Created.
//
////////////////////////////////////////////////////////////////////////////////////

#if !defined(PPMUCALSUPPORTFUNCS_HXX)
#define PPMUCALSUPPORTFUNCS_HXX
#include "ppmuTestSupportFuncs.hxx"


static const int NUM_VCAL_POINTS = 2;//3 points used for current calibration/2 points for everything else
static const int NUM_MICAL_POINTS = 3;
static const int NUM_FICAL_POINTS = 4;
static const int NUM_CAL_POINTS_ARRAYSIZE = 4;

static const int LOW_PT      = 0;
static const int HIGH_PT     = 1;
static const int MZERO_PT    = 2;
static const int FZERO_HI_PT = 2;
static const int FZERO_LO_PT = 3;

static const float NOMGAIN   =  1.0;

typedef struct TResult_struct EVc_TestResults[NUM_CAL_POINTS_ARRAYSIZE][MAX_TESTER_PINS_ARRAYSIZE_HSIO];

enum EVc_CalSelect
{
   EVc_PpmuMV_Cal,
   EVc_PpmuFV_Cal,
   EVc_PpmuMI_Cal,
   EVc_PpmuFI_Cal,
   EVc_PpmuCMRR_Cal,
   EVc_PpmuVClamp_Cal,
   EVc_PpmuIClamp_Cal
};

void InitCalData(EVc_CalSelect cal_select,
		 Opt_struct &Opt,
		 EVc_TestResults &results);


#endif
