#pragma once

///////////////////////////////////////////////////////////////////////////
//                                                                       //
//    Confidential and Proprietary.                                      //
//    Copyright 2017 by LTX-Credence, Milpitas, California.              //
//                                                                       //
//    All Rights Reserved Under Copyright Laws Of The United States.     //
//                                                                       //
//    LTX-Credence reserves all rights, title and interest with respect  //
//    to copying, modification or the distribution of such software      //
//    programs and associated documentation.                             //
//                                                                       //
///////////////////////////////////////////////////////////////////////////
//
// Author : Hossein Moghadam
// Module : AT1x_CanResistorSwitches.h
// Created: 09/15/2017
// Purpose: Class declarations for AT1x_CanResistorSwitches Check task.
//              
// History:
//           09/15/2017   -hmoghada- Created.
//
///////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"                                    // for DCVAPI
#include "common/AT1x_DiagUtil.h"
 

class AT1x_CanResistorSwitches : public LTXC::DCVAPI::DcvTaskBase
{
public:
  virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
  virtual void TaskSetup(const utl_IPinML&) {};
  virtual void TaskCleanup(const utl_IPinML&);
  AT1x_CanResistorSwitches();
  virtual ~AT1x_CanResistorSwitches() {};

private:

  bool runtest(const utl_IPinML& iPins, DcvMode dcvMode);

  bool checkWfmsMV(const utl_IPinML& iPins,
   int slot, double expect,
   double loLimit,
   double hiLimit,
   int dlogId,
   std::stringstream &dlogMsg,
   std::map <int, double> & vMap);
   
  bool checkVoltageDiff(
    const utl_IPinML& iPins,
    int slot,
    double expect,
    double loLimit,
    double hiLimit,
    int dlogId,
    std::stringstream &dlogMsg,
    std::map <int, double> & initalV,
    std::map <int, double> & finalV);


  // generic parameters
  int verbose;
  double fvDelay;
  double rangeSwitchDelay;
  double connectDelay;
  double linDrvChangeDelay;
  AT1xDcvUtil *dcvUtil;
  int thctlSlotNum;
  double linDrvLow;
  double linDrvHigh;
  int avgCount; 
  
  //Task Limits and measurements
  double oddLinMvExpect;
  double oddLinMvHiLimit;
  double oddLinMvLoLimit;
  int oddLinMvDlogId;
  std::stringstream oddLinMvDlogMsg;
  std::map <int, double> oddLinMvMeasured;
  
  double canR60VoltageDiffExpect;
  double canR60VoltageDiffHiLimit;
  double canR60VoltageDiffLoLimit;
  int canR60VoltageDiffDlogId;
  std::stringstream canR60VoltageDiffDlogMsg;
  //std::map <int, double> canR60VoltageDiffMeasured;

  double canR180VoltageDiffExpect;
  double canR180VoltageDiffHiLimit;
  double canR180VoltageDiffLoLimit;
  int canR180VoltageDiffDlogId;
  std::stringstream canR180VoltageDiffDlogMsg;
  //std::map <int, double> canR180VoltageDiffMeasured;

  double canR60MvExpect;
  double canR60MvHiLimit;
  double canR60MvLoLimit;
  int canR60MvDlogId;
  std::stringstream canR60MvDlogMsg;
  std::map <int, double> canR60MvMeasured;

  double canR180MvExpect;
  double canR180MvHiLimit;
  double canR180MvLoLimit;
  int canR180MvDlogId;
  std::stringstream canR180MvDlogMsg;
  std::map <int, double> canR180MvMeasured;
  
  std::map<int, LTXC::Core::Resource> perBoardRsrcMap;
};
