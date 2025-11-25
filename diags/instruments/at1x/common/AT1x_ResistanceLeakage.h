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
// Module : AT1x_ResistanceLeakage.h
// Created: 09/14/2017
// Purpose: Class declarations for AT1x_ResistanceLeakage Check task.
//              
// History:
//           08/28/2017   -athongkh- Created.
//
///////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"                                    // for DCVAPI
#include "common/AT1x_DiagUtil.h"
 

class AT1x_ResistanceLeakage : public LTXC::DCVAPI::DcvTaskBase
{
public:
  virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
  virtual void TaskSetup(const utl_IPinML&) {};
  virtual void TaskCleanup(const utl_IPinML&);
  AT1x_ResistanceLeakage();
  virtual ~AT1x_ResistanceLeakage() {};

private:
  bool runtest(const utl_IPinML& iPins, DcvMode dcvMode);
  bool measCurrentUsingSlms(const utl_IPinML& iPins, int slot, LTXC::Core::RegisterBus &regBus);
  bool measVoltageUsingWfms(const utl_IPinML& iPins, int slot, LTXC::Core::RegisterBus &regBus);
  bool doWfmsVMeasure(
    const utl_IPinML& iPins,
    std::map<int, double> & measMap,
    double measExpect,
    double loLimit,
    double hiLimit,
    int dlogId,
    const std::stringstream & dlogMsg);
  bool doSlmsIMeasure(
    const utl_IPinML& iPins,
    std::map<int, double> & measMap,
    double measExpect,
    double loLimit,
    double hiLimit,
    int dlogId,
    const std::stringstream & dlogMsg,
    bool needToLog = true);

  std::map<int, LTXC::Core::Resource> perBoardFirstSegRsrcMap;

  // generic parameters
  int verbose;
  int slmsAvgCount;
  int wfmsAvgCount;
  double slmsVForce100V;
  double slmsVForce28V;
  double slmsVForce14V;
  double slmsVForce0V;
  double slmsVForce1p5V;
  AT1xDcvUtil *dcvUtil;
  int thctlSlotNum;

  // measure current using SLMS
  double slmsLeak100VExpect;
  double slmsLeak100VLoLimit;
  double slmsLeak100VHiLimit;
  int slmsLeak100VDlogId;
  std::stringstream slmsLeak100VDlogMsg;

  double dutTraceLeak100VRawExpect;
  double dutTraceLeak100VRawLoLimit;
  double dutTraceLeak100VRawHiLimit;
  int dutTraceLeak100VRawDlogId;
  std::stringstream dutTraceLeak100VRawDlogMsg;

  double dutTraceLeak100VExpect;
  double dutTraceLeak100VLoLimit;
  double dutTraceLeak100VHiLimit;
  int dutTraceLeak100VDlogId;
  std::stringstream dutTraceLeak100VDlogMsg;

  double tdCurrent100VExpect;
  double tdCurrent100VLoLimit;
  double tdCurrent100VHiLimit;
  int tdCurrent100VDlogId;
  std::stringstream tdCurrent100VDlogMsg;

  double tdRes100VExpect;
  double tdRes100VLoLimit;
  double tdRes100VHiLimit;
  int tdRes100VDlogId;
  std::stringstream tdRes100VDlogMsg;

  double calLoadCurrent100VExpect;
  double calLoadCurrent100VLoLimit;
  double calLoadCurrent100VHiLimit;
  int calLoadCurrent100VDlogId;
  std::stringstream calLoadCurrent100VDlogMsg;

  double calLoadRes100VExpect;
  double calLoadRes100VLoLimit;
  double calLoadRes100VHiLimit;
  int calLoadRes100VDlogId;
  std::stringstream calLoadRes100VDlogMsg;

  double wfmsInputCurrent28VExpect;
  double wfmsInputCurrent28VLoLimit;
  double wfmsInputCurrent28VHiLimit;
  int wfmsInputCurrent28VDlogId;
  std::string wfmsInputCurrent28VDlogStr;

  double wfmsInputCurrent14VExpect;
  double wfmsInputCurrent14VLoLimit;
  double wfmsInputCurrent14VHiLimit;
  int wfmsInputCurrent14VDlogId;
  std::string wfmsInputCurrent14VDlogStr;

  double wfmsInputCurrent0VExpect;
  double wfmsInputCurrent0VLoLimit;
  double wfmsInputCurrent0VHiLimit;
  int wfmsInputCurrent0VDlogId;
  std::string wfmsInputCurrent0VDlogStr;

  // measure voltage using WFMS 
  double ldrReceiveVolOpenExpect;
  double ldrReceiveVolOpenLoLimit;
  double ldrReceiveVolOpenHiLimit;
  int ldrReceiveVolOpenDlogId;
  std::stringstream ldrReceiveVolOpenDlogMsg;

  double ldrReceiveVolLoadedExpect;
  double ldrReceiveVolLoadedLoLimit;
  double ldrReceiveVolLoadedHiLimit;
  int ldrReceiveVolLoadedDlogId;
  std::stringstream ldrReceiveVolLoadedDlogMsg;

  double ldrReceiveLoadedCurrentExpect;
  double ldrReceiveLoadedCurrentLoLimit;
  double ldrReceiveLoadedCurrentHiLimit;
  int ldrReceiveLoadedCurrentDlogId;
  std::stringstream ldrReceiveLoadedCurrentDlogMsg;

  double ldrReceiveRoutExpect;
  double ldrReceiveRoutLoLimit;
  double ldrReceiveRoutHiLimit;
  int ldrReceiveRoutDlogId;
  std::stringstream ldrReceiveRoutDlogMsg;

  double slmsRoutExpect;
  double slmsRoutLoLimit;
  double slmsRoutHiLimit;
  int slmsRoutDlogId;
  std::stringstream slmsRoutDlogMsg;
};


