#pragma once
/*************************************************************************\
* (c) Copyright 2013, LTX-Credence Corporation                            *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

///////////////////////////////////////////////////////////////////////////
//
// Module:  GX1PpmuTestSupport.h
//
// Purpose: support functions and variables common to GX1 ppmu cal/ck/ver
//
// History:
//          May 06, 2013  Created.
//
///////////////////////////////////////////////////////////////////////////

#include <vector>

namespace DCV{
static const unsigned int MAX_NUM_GX1 			= 64;
static const unsigned int GX1_MAX_PINS_PER_PE 	= 8;
static const unsigned int MAX_SLOTS_PER_CAGE 	= 32;
static const unsigned int MAX_CAGES_PER_SYSTEM 	= 2;
static const unsigned int GX1_MAX_PINS_PER_SLOT = 192;//DCV::TornadoDcvUtil::getNumTornadoChannelsPerBoard(void);

enum{
   LOW_CLAMP,
   HIGH_CLAMP,
   CLAMP_MAX_TYPE
};

static const int numPpmuAvgs[3] =  {10, 100, 100}; // ck, cal, vrf

//class to store pin results and data
   class PinInfoStatusData{
   public:
      std::vector<double> meas1D;
      std::vector<double> expect1D;
      std::vector<int>    fixData1D;
      int slot, chNum;
      bool isPass;
      PinInfoStatusData();
   };

#if (0) // CWLEE
//Functions for PPMU Ck/Cal/Vrf
float GetPpmuCMRRAcc(float expected, int range, int ppmu_guardband);
float GetPpmuMeasureAcc(float expected, int ppmu_guardband, bool isVerify);
float GetPpmuMeasureAcc(float expected, int range, int ppmu_guardband, bool isVerify);
float GetPpmuForceAcc(float expected, int ppmu_guardband, bool isVerify);
float GetPpmuForceAcc(float expected, int range, int ppmu_guardband, bool isVerify);
float GetPpmuVClampAcc(float expected, int ppmu_guardband, bool isVerify);
float GetPpmuIClampAcc(float expected, int range, int ppmu_guardband, bool isVerify);
#endif // CWLEE

}
