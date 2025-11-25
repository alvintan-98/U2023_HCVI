#pragma once
/*************************************************************************\
* (c) Copyright 2015-2015, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

///////////////////////////////////////////////////////////////////////////
//
// Module:  DPS1TestSupport.h
//
// Purpose: support functions and variables common to DPS1 cal/ck/ver
//
// History:
//          Nov.30, 2015  Created.
//
///////////////////////////////////////////////////////////////////////////

#include <vector>

namespace DCV{
static const unsigned int MAX_NUM_DPS1 			= 16;
static const unsigned int MAX_SLOTS_PER_CAGE 	= 32;
static const unsigned int MAX_CAGES_PER_SYSTEM 	= 2;
static const unsigned int MAX_PINS_PER_SLOT		= 16;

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
