//******************************************************************************************************
//
// Copyright (C) Trillium A Division of LTX 2005
//               ALL RIGHTS RESERVED
//
// Author: Harrison T. Chu
// Module: HwSSTest.hxx
// Created: August 11th, 2005
// Description: This module contains the stored state test.
//
//******************************************************************************************************

#ifndef HWSSTEST_HXX
#define HWSSTEST_HXX

#include "vx6DiagTestObjectBase.hxx"
#include "diagHwSS.hxx"

void runHwSSTest(Vx6DiagContext& ctx);

class HwSS : public Vx6DiagTestObjectBase
{

   public:
      // Make the Constructor/Destructor pair
      DiagNormalRun          execPatt;
      int                    stopCount;
      int                    dpmstartAddress;
      int                    sequenceloadaddress;
      HwSSDataBlock          hwSS;
      HwSS(Vx6DiagContext& TestCtx);
     ~HwSS(void){};

      // Public Function Declaration from DiagTestObject

      void ExecuteTest(void);

      int loadFile(const char* PatFile, const char* TmgFile, int bd);
      void setupMode(dcv_ExecMode mode);
      void resetMode(dcv_ExecMode mode);
};

#endif
