//******************************************************************************************************
//
// Copyright (C) Trillium A Division of LTX 2007
//               ALL RIGHTS RESERVED
//
// Author: Harrison Chu
// Module: diagFrequency.hxx
// Created: Aug 22, 2007
// Description: This module contains the Frequency tests.
//
//******************************************************************************************************

#ifndef _DIAGFREQUENCY_HXX_
#define _DIAGFREQUENCY_HXX_

#include "vx6DiagTestObjectBase.hxx"


class Frequency : public Vx6DiagTestObjectBase
{
   private:
      boolean ExecSyncFreqCounter(DiagNormalRun& patStruct, int Pin);
      boolean ExecAsyncFreqCounter(DiagNormalRun& patStruct, int Pin);
      boolean CheckSourceGate();
      boolean RunPattern(DiagNormalRun& patStruct);
      boolean CheckFreqCounter(int Pin);
      void    InitTest(int Pin);
      void    RestoreValues();

   public:
      // Make the Constructor/Destructor pair

      Frequency(Vx6DiagContext& TestCtx) : Vx6DiagTestObjectBase(TestCtx) {};
     ~Frequency(void) {};

      // Public Function Declaration from DiagTestObject
      void ExecuteTest(void);
};

void ExecuteFrequencyTest(Vx6DiagContext& ctx);

#endif  // end _DIAGFREQUENCY_HXX_

