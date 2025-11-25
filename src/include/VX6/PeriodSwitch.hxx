//******************************************************************************************************
//
// Copyright (C) Trillium A Division of LTX 2007
//               ALL RIGHTS RESERVED
//
// Author: Harrison Chu
// Module: PeriodSwitch.hxx
// Created: March 23, 2007
// Description: This module contains the period switching tests.
//
//******************************************************************************************************

#ifndef _PERIODSWITCH_HXX_
#define _PERIODSWITCH_HXX_

#include "vx6DiagTestObjectBase.hxx"


class PeriodSwitch : public Vx6DiagTestObjectBase
{

   public:
      // Make the Constructor/Destructor pair

      PeriodSwitch(Vx6DiagContext& Ctx) : Vx6DiagTestObjectBase(Ctx) {};
     ~PeriodSwitch() {} ;

      // Public Function Declaration from DiagTestObject
      void ExecuteTest();

   private:
      void CheckFreqCounter(int expected, int pin, int pintype = 0xf0);
};

void ExecutePeriodSwitchTest(Vx6DiagContext& ctx);

#endif  // end _PERIODSWITCH_HXX_

