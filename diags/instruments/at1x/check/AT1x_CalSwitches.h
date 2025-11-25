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
// Author : Anthony Thongkham
// Module : AT1x_CalSwitches.h
// Created: 08/28/2017
// Purpose: Class declarations for AT1x_CalSwitches Check task.
//              
// History:
//           08/28/2017   -athongkh- Created.
//
///////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"                                    // for DCVAPI
#include "common/AT1x_DiagUtil.h"
 

class AT1x_CalSwitches : public LTXC::DCVAPI::DcvTaskBase
{
public:
  virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
  virtual void TaskSetup(const utl_IPinML&) {};
  virtual void TaskCleanup(const utl_IPinML&);
  AT1x_CalSwitches();
  virtual ~AT1x_CalSwitches() {};

private:
  bool runtest(const utl_IPinML& iPins, DcvMode dcvMode);
  bool testCalAndSegCalSwitches(const utl_IPinML& iPins, int slot, LTXC::Core::RegisterBus &regBus);
  bool testBackplaneSwitches(const utl_IPinML& iPins, int slot, LTXC::Core::RegisterBus &regBus);
  bool testAttenAndLoadSwitches(const utl_IPinML& iPins, int slot, LTXC::Core::RegisterBus &regBus);
  bool testAttenEnableSwitches(const utl_IPinML& iPins, int slot, LTXC::Core::RegisterBus &regBus);
  bool checkTd(
    const utl_IPinML& iPins,
    int expect,
    int loLimit,
    int hiLimit,
    int dlogId,
    std::stringstream &dlogMsg);

  bool doWfmsMeasure(
    const utl_IPinML& iPins,
    std::map<int, double> & measMap,
    double measExpect,
    double loLimit,
    double hiLimit,
    int dlogId,
    const std::stringstream & dlogMsg);

  std::map<int, LTXC::Core::Resource> perBoardFirstSegRsrcMap;

  // generic parameters
  int verbose;
  int thctlAvgCount;
  double tdThreshold;
  double thctlVSource;
  double slmsVForce;
  double thctlBigISource;
  double thctlSmallISource;
  AT1xDcvUtil *dcvUtil;
  int thctlSlotNum;

  // cal and seg_cal switch section

  int transientOpenExpect;
  int transientOpenLoLimit;
  int transientOpenHiLimit;
  int transientOpenDlogId;
  std::stringstream transientOpenDlogMsg;

  int kdcCalSegCalOpenExpect;
  int kdcCalSegCalOpenLoLimit;
  int kdcCalSegCalOpenHiLimit;
  int kdcCalSegCalOpenDlogId;
  std::stringstream kdcCalSegCalOpenDlogMsg;

  int calOpenExpect;
  int calOpenLoLimit;
  int calOpenHiLimit;
  int calOpenDlogId;
  std::stringstream calOpenDlogMsg;

  int segCalOpenExpect;
  int segCalOpenLoLimit;
  int segCalOpenHiLimit;
  int segCalOpenDlogId;
  std::stringstream segCalOpenDlogMsg;

  int kdcOpenExpect;
  int kdcOpenLoLimit;
  int kdcOpenHiLimit;
  int kdcOpenDlogId;
  std::stringstream kdcOpenDlogMsg;

  // back plane section

  double thctlFiVopenExpect;
  double thctlFiVopenLoLimit;
  double thctlFiVopenHiLimit;
  int thctlFiVopenDlogId;
  std::stringstream thctlFiVopenDlogMsg;

  double blfClosedExpect;
  double blfClosedLoLimit;
  double blfClosedHiLimit;
  int blfClosedDlogId;
  std::stringstream blfClosedDlogMsg;

  double blsClosedExpect;
  double blsClosedLoLimit;
  double blsClosedHiLimit;
  int blsClosedDlogId;
  std::stringstream blsClosedDlogMsg;

  double bhfCalHfClosedExpect;
  double bhfCalHfClosedLoLimit;
  double bhfCalHfClosedHiLimit;
  int bhfCalHfClosedDlogId;
  std::stringstream bhfCalHfClosedDlogMsg;

  double bhfOpenExpect;
  double bhfOpenLoLimit;
  double bhfOpenHiLimit;
  int bhfOpenDlogId;
  std::stringstream bhfOpenDlogMsg;

  double calHfOpenExpect;
  double calHfOpenLoLimit;
  double calHfOpenHiLimit;
  int calHfOpenDlogId;
  std::stringstream calHfOpenDlogMsg;

  double bhsCalHsClosedExpect;
  double bhsCalHsClosedLoLimit;
  double bhsCalHsClosedHiLimit;
  int bhsCalHsClosedDlogId;
  std::stringstream bhsCalHsClosedDlogMsg;

  double bhsOpenExpect;
  double bhsOpenLoLimit;
  double bhsOpenHiLimit;
  int bhsOpenDlogId;
  std::stringstream bhsOpenDlogMsg;

  double calHsOpenExpect;
  double calHsOpenLoLimit;
  double calHsOpenHiLimit;
  int calHsOpenDlogId;
  std::stringstream calHsOpenDlogMsg;

  // attenuator and load section

  double calAttenHsAttenHfClosedExpect;
  double calAttenHsAttenHfClosedLoLimit;
  double calAttenHsAttenHfClosedHiLimit;
  int calAttenHsAttenHfClosedDlogId;
  std::stringstream calAttenHsAttenHfClosedDlogMsg;

  double calAttenHsOpenExpect;
  double calAttenHsOpenLoLimit;
  double calAttenHsOpenHiLimit;
  int calAttenHsOpenDlogId;
  std::stringstream calAttenHsOpenDlogMsg;

  double attenHfOpenExpect;
  double attenHfOpenLoLimit;
  double attenHfOpenHiLimit;
  int attenHfOpenDlogId;
  std::stringstream attenHfOpenDlogMsg;

  double cmLoadClosedExpect;
  double cmLoadClosedLoLimit;
  double cmLoadClosedHiLimit;
  int cmLoadClosedDlogId;
  std::stringstream cmLoadClosedDlogMsg;

  double cmLoadOpenExpect;
  double cmLoadOpenLoLimit;
  double cmLoadOpenHiLimit;
  int cmLoadOpenDlogId;
  std::stringstream cmLoadOpenDlogMsg;

  // attenuator enable section

  int numTestPoints;
  int wfmsAvgCount;
  double vLinLow;
  double vLinHigh;
  double vclosedDeltaMax;
  double vopenBaseLimit;
  double vclosedBaseLimit;
  std::vector<double> vLins;
   
  std::vector<double> vopen2SwExpects;
  std::vector<double> vopen2SwLoLimits;
  std::vector<double> vopen2SwHiLimits;
  int vopen2SwDlogId;
  std::stringstream vopen2SwDlogMsg;

  std::vector<double> vopen1SwExpects;
  std::vector<double> vopen1SwLoLimits;
  std::vector<double> vopen1SwHiLimits;
  int vopen1SwDlogId;
  std::stringstream vopen1SwDlogMsg;

  double vopenDeltaExpect;
  double vopenDeltaLoLimit;
  double vopenDeltaHiLimit;
  int vopenDeltaDlogId;
  std::stringstream vopenDeltaDlogMsg;

  std::vector<double> vclosedExpects;
  std::vector<double> vclosedLoLimits;
  std::vector<double> vclosedHiLimits;
  int vclosedDlogId;
  std::stringstream vclosedDlogMsg;

  double vclosedDeltaExpect;
  double vclosedDeltaLoLimit;
  double vclosedDeltaHiLimit;
  int vclosedDeltaDlogId;
  std::stringstream vclosedDeltaDlogMsg;

  double vclampExpect;
  double vclampLoLimit;
  double vclampHiLimit;
  int vclampDlogId;
  std::stringstream vclampDlogMsg;
};
