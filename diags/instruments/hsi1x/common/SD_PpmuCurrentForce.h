//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2018 by Cohu, Milpitas, California.                                 //
//                                                                                  //
//    Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                                                                                  //
//    LTX-Credence reserves all rights, title and interest with respect to copying, //
//    modification or the distribution of such software programs and associated     //
//    documentation.                                                                //
//                                                                                  //
//////////////////////////////////////////////////////////////////////////////////////
//
// Author: Hossein Moghadam
// Module: SD_PpmuCurrentForce.h
// Created: September 30, 2018
// Description:
//             Class definition for HSI2x PPMU Current Force chk, cal, vrf.
//
//
//////////////////////////////////////////////////////////////////////////////////////

#pragma once

#include "dev/DcvTaskBase.h"

#include "UnsignedVars.h"
#include "PinVars.h"
#include "UnisonDriversCommon.h"
#include "DatalogData.h"
#include "../../digital/apps/DIGITAL_SUPPORT.h"

class SD_PpmuCurrentForce : public LTXC::DCVAPI::DcvTaskBase
{
private:
  int taskMode;
  int numTestPoints;
  int numSamples;
  bool loadDefaultCal;
  bool clearCoeffsC2C3;
  double fiHighPt;
  double fiLowPt;
  double addMeasDelay;
  unsigned int debugBitEnable;

  int c0DlogId;
  int c1DlogId;
  int c2DlogId;
  int c3DlogId;
  int fiDlogIdBase;

  UTL::DigitalDrvModeM1D digitalDrvModeM1D;
  UTL::DigitalLoadModeM1D digitalLoadModeM1D;

public:
  SD_PpmuCurrentForce();
  ~SD_PpmuCurrentForce() {};

  void InitParams(const utl_IPinML&);
  void GetParams();
  void TaskSetup(const utl_IPinML&);
  LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
  void TaskCleanup(const utl_IPinML&);
  void UpdateCharParams(const utl_IPinML&);
};

