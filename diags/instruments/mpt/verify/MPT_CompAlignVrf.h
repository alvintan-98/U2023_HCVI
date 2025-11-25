//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2014 by LTX-Credence, Milpitas, California.                         //
//                                                                                  //
//    Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                                                                                  //
//    LTX-Credence reserves all rights, title and interest with respect to copying, //
//    modification or the distribution of such software programs and associated     //
//    documentation.                                                                //
//                                                                                  //
//////////////////////////////////////////////////////////////////////////////////////
//
// Module: MPT_CompAlignVrf.h
// Created: May 7, 2014
// Description:
//             Class definition for MPT instrument compare align verification.
//
//////////////////////////////////////////////////////////////////////////////////////

#pragma once

#include "cal/MPT_TCalBase.h"
//#include "instrument_generic/generic/Instrument.h" // LTXC::Core::Resource

class MPT_CompAlignVrf : public MPT_TCalBase
{
public:
  MPT_CompAlignVrf();
  virtual ~MPT_CompAlignVrf() {};
  
  virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
  virtual void TaskSetup(const utl_IPinML&) {};
  virtual void TaskCleanup(const utl_IPinML&) {};
  
private:
  int _kingSlot;
  int _kingPin;

  void initTest();  //const utl_IPinML& iPins);
  void setupHwForTest(LTXC::Core::Resource &rsrc, bool isTx);
  double pinSearch(LTXC::Core::HWContext &hwc, PinM searchPin, int &status, int polarity);

};
