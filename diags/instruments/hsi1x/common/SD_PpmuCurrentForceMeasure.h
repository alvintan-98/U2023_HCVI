//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2018 by LTX-Credence, Milpitas, California.                         //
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
// Module: SD_PpmuCurrentForceMeasure.h
// Created: September 30, 2018
// Description:
//    Class definition for HSI2x PPMU Current Force/Measure checker.
//
//
//////////////////////////////////////////////////////////////////////////////////////

#pragma once

#include "dev/DcvTaskBase.h"

class SD_PpmuCurrentForceMeasure : public LTXC::DCVAPI::DcvTaskBase
{
public:
  int    verbose;
  int    taskMode;
  int    numTestPoints;
  double rangePctLimit;
  double targetPctLimit;
  double fvLoadHighPt;
  double fvLoadLowPt;
  double fimiHighPt;
  double fimiLowPt;

  SD_PpmuCurrentForceMeasure() {};
  ~SD_PpmuCurrentForceMeasure() {};

  void InitParams(const utl_IPinML&);
  void GetParams();
  void TaskSetup(const utl_IPinML&);
  LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
  void TaskCleanup(const utl_IPinML&);
  void UpdateCharParams(const utl_IPinML&);
};

