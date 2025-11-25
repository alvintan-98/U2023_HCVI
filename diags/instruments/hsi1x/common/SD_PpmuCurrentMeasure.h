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
// Module: SD_PpmuCurrentMeasure.h
// Created: September 30, 2018
// Description:
//             Class definition for HSI2x PPMU Current Measure tasks.
//
//
//////////////////////////////////////////////////////////////////////////////////////

#pragma once

#include "dev/DcvTaskBase.h"
#include "dev/PinGroupFilter.h"

class SD_PpmuCurrentMeasure : public LTXC::DCVAPI::DcvTaskBase
{
private:
  int taskMode;
  int numTestPoints;
  int numSamples;
  int numOfSensePmus;
  bool loadDefaultCal;
  bool clearCoeffsC2C3;
  double miHighPt;
  double miLowPt;
  double AddMeasDelay;

  double vlowGndExpect;
  double vlowGndLoLimit;
  double vlowGndHiLimit;
  int vlowGndDlogId;

  double vlow2v375Expect;
  double vlow2v375LoLimit;
  double vlow2v375HiLimit;
  int vlow2v375DlogId;

  double rawMiPctLimit;
  double rawMiExpect;
  double rawMiLoLimit;
  double rawMiHiLimit;
  int rawMiDlogId;

  double vdropAcrossResExpect;
  double vdropAcrossResLoLimit;
  double vdropAcrossResHiLimit;
  int vdropAcrossResDlogId;

  double miPctLimit;
  double miLoLimit;
  double miHiLimit;
  int c0DlogId;
  int c1DlogId;
  int c2DlogId;
  int c3DlogId;
  int miDlogIdBase;

  unsigned int DebugBitEnable;

  void doMiMv(
    const utl_IPinML & iPins,
    const utl_IPinML & onePinPerSlot,
    const UTL::FloatM & simVal,
    LTXC::DCVAPI::SlotIPinMLMap & slotPinsGrpBySlotSenseMap,
    const std::stringstream & rawMiDlogMsg,
    int taskRng,
    int EFswitchSense,
    int writePeChMonCtl,
    double iRange,
    double tstPt,
    double idealRes,
    FloatM1D & resultM1D,
    FloatS1D & adcMeasS1D);
 
public:
  SD_PpmuCurrentMeasure();
  ~SD_PpmuCurrentMeasure() {};

  void InitParams(const utl_IPinML&);
  void GetParams();
  void TaskSetup(const utl_IPinML&);
  LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
  void TaskCleanup(const utl_IPinML&);
  void UpdateCharParams(const utl_IPinML&);
};
