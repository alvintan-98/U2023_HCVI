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
// Module:  GX1PpmuTestSupport.cpp
//
// Purpose: support functions and variables common to GX1 ppmu cal/ck/ver
//
// History:
//          May 06, 2013  Created.
//
///////////////////////////////////////////////////////////////////////////

#include "GX1PpmuTestSupport.h"
#include "support_lib/gx_config_support/cal_support/GX1BoardCalData.h"

#include <math.h>

namespace DCV {

PinInfoStatusData::PinInfoStatusData(){ //constructor
   slot = -1, chNum = -1;
   isPass = true;
   meas1D.clear();
   expect1D.clear();
}


#if (0) // CWLEE
float GetPpmuCMRRAcc(float expected, int range, int ppmu_guardband) {
   float result = 0.0;
   switch (range) {
   case  LTXC::MP1::RANGEI_40_mA:
      result = (expected + ((float)ppmu_guardband / 100.0 * (fabs(expected * 0.01))) + 0.5e-3); //needs update
      break;
   case  LTXC::MP1::RANGEI_4_mA:
      result = (expected + ((float)ppmu_guardband / 100.0 * (fabs(expected * 0.01))) + 0.2e-3); //needs update
      break;
   case  LTXC::MP1::RANGEI_400_uA:
      result = (expected + ((float)ppmu_guardband / 100.0 * (fabs(expected * 0.01))) + 0.5e-3); //needs update
      break;
   case  LTXC::MP1::RANGEI_40_uA:
      result = (expected + ((float)ppmu_guardband / 100.0 * (fabs(expected * 0.01))) + 0.2e-3); //needs update
      break;
   case  LTXC::MP1::RANGEI_4_uA:
      result = (expected + ((float)ppmu_guardband / 100.0 * (fabs(expected * 0.01))) + 0.5e-3); //needs update
      break;
   default:
      result = 0.0;
      break;
   }
   return (result);
}
// Measure Voltage
float GetPpmuMeasureAcc(float expected, int ppmu_guardband, bool isVerify) {
   if (isVerify) return ((float)(ppmu_guardband) / 100.0 * 10.0e-3); //
   else return ((float)ppmu_guardband / 100.0 * 0.5);
}

// Measure Current
float GetPpmuMeasureAcc(float expected, int range, int ppmu_guardband, bool isVerify) {
   float result = 0;

   switch (range) {
   case LTXC::MP1::RANGEI_40_mA:
      if (isVerify) result = (((float)ppmu_guardband / 100.0) * (fabs(expected * 0.005) + (0.0025 * 0.032))); //needs update
      else result = (float)ppmu_guardband / 100.0 * 12.0e-3; // //needs update
      break;
   case LTXC::MP1::RANGEI_4_mA:
      if (isVerify) result = (((float)ppmu_guardband / 100.0) * (fabs(expected * 0.005) + (0.0025 * 0.008))); //
      else result = (float)ppmu_guardband / 100.0 * 3.0e-3; //
      break;
   case LTXC::MP1::RANGEI_400_uA:
      if (isVerify) result = (((float)ppmu_guardband / 100.0) * (fabs(expected * 0.005) + (0.0025 * 0.032))); //needs update
      else result = (float)ppmu_guardband / 100.0 * 12.0e-3; // //needs update
      break;
   case LTXC::MP1::RANGEI_40_uA:
      if (isVerify) result = (((float)ppmu_guardband / 100.0) * (fabs(expected * 0.005) + (0.0025 * 0.008))); //
      else result = (float)ppmu_guardband / 100.0 * 3.0e-3; //
      break;
   case LTXC::MP1::RANGEI_4_uA:
      if (isVerify) result = (((float)ppmu_guardband / 100.0) * (fabs(expected * 0.005) + (0.0025 * 0.032))); //needs update
      else result = (float)ppmu_guardband / 100.0 * 12.0e-3; // //needs update
      break;
   default:
      result = 0.0;
      break;
   }  //switch ( range )
   return (result);
}

// Force Voltage
float GetPpmuForceAcc(float expected, int ppmu_guardband, bool isVerify) {
   if (isVerify) return ((float)(ppmu_guardband) / 100 * 10.0e-3); //
   else return ((float)ppmu_guardband / 100 * 0.5);
}

// Force Current
float GetPpmuForceAcc(float expected, int range, int ppmu_guardband, bool isVerify) {
   float result = 0;

   switch (range) {
   case LTXC::MP1::RANGEI_40_mA:
      if (isVerify) result = (((float)ppmu_guardband / 100.0) * (0.0075 * 0.032)); //updated 9/15/10
      else result = (float)ppmu_guardband / 100.0 * 8.0e-3; // KB 9/9/10
      break;
   case LTXC::MP1::RANGEI_4_mA:
      if (isVerify) result = (((float)ppmu_guardband / 100.0) * ((0.0075 * 0.008))); //updated 8/31/10
      else result = (float)ppmu_guardband / 100.0 * 2.0e-3;
      break;
   case LTXC::MP1::RANGEI_400_uA:
      if (isVerify) result = (((float)ppmu_guardband / 100.0) * (0.0075 * 0.032)); //updated 9/15/10
      else result = (float)ppmu_guardband / 100.0 * 8.0e-3; // KB 9/9/10
      break;
   case LTXC::MP1::RANGEI_40_uA:
      if (isVerify) result = (((float)ppmu_guardband / 100.0) * ((0.0075 * 0.008))); //updated 8/31/10
      else result = (float)ppmu_guardband / 100.0 * 2.0e-3;
      break;
   case LTXC::MP1::RANGEI_4_uA:
      if (isVerify) result = (((float)ppmu_guardband / 100.0) * (0.0075 * 0.032)); //
      else result = (float)ppmu_guardband / 100.0 * 8.0e-3; //
      break;
   }
   return (result);
}

float GetPpmuVClampAcc(float expected, int ppmu_guardband, bool isVerify) {
   float result = 0;

   if (isVerify) result = ((float)ppmu_guardband / 100 * (fabs(expected * 0.000) + 50.0e-3)); //
   else result = (float)ppmu_guardband / 100 * 1.5;
   return (result);
}
float GetPpmuIClampAcc(float expected, int range, int ppmu_guardband, bool isVerify) {
   float result = 0;

   switch (range) {
   case LTXC::MP1::RANGEI_40_mA:
      if (isVerify) result = (((float)ppmu_guardband / 100.0) * (0.0075 * 0.032)); //
      else result = (float)ppmu_guardband / 100.0 * 8.0e-3; //
      break;
   case LTXC::MP1::RANGEI_4_mA:
      if (isVerify) result = (((float)ppmu_guardband / 100.0) * ((0.0075 * 0.008))); //
      else result = (float)ppmu_guardband / 100.0 * 2.0e-3;
      break;
   case LTXC::MP1::RANGEI_400_uA:
      if (isVerify) result = (((float)ppmu_guardband / 100.0) * (0.0075 * 0.032)); //
      else result = (float)ppmu_guardband / 100.0 * 8.0e-3; //
      break;
   case LTXC::MP1::RANGEI_40_uA:
      if (isVerify) result = (((float)ppmu_guardband / 100.0) * ((0.0075 * 0.008))); //
      else result = (float)ppmu_guardband / 100.0 * 2.0e-3;
      break;
   case LTXC::MP1::RANGEI_4_uA:
      if (isVerify) result = (((float)ppmu_guardband / 100.0) * (0.0075 * 0.032)); //
      else result = (float)ppmu_guardband / 100.0 * 8.0e-3; //
      break;
   }
   return (result);
}
#endif // CWLEE

} //end namespace DCV

