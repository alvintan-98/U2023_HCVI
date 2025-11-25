//******************************************************************************************************
//
// Copyright (C) Trillium A Division of LTX 2005
//               ALL RIGHTS RESERVED
//
// Author: Harrison T. Chu
// Module: OverLayTest.hxx
// Created: August 11st, 2005
// Description: This module contains the over lay tests.
//
//******************************************************************************************************

#ifndef OVERLAYTEST_HXX
#define OVERLAYTEST_HXX

#include "vx6DiagTestObjectBase.hxx"

void runOverLayTest(Vx6DiagContext& ctx);

class OverLay : public Vx6DiagTestObjectBase
{

   public:
      // Make the Constructor/Destructor pair
      DiagNormalRun          execPatt;
      int                    stopCount;
      int                    startAddress;
      int                    dpmstartAddress;
      int                    endAddress;
      int                    dvm_flag;
      int                    sequenceloadaddress;

      OverLay(Vx6DiagContext& TestCtx);
     ~OverLay(void){};

      // Public Function Declaration from DiagTestObject

      void ExecuteTest(void);

      int loadFile(const char* PatFile, const char* TmgFile, int bd);
      void setupMode(dcv_ExecMode mode);
      void resetMode(dcv_ExecMode mode);
};

#endif
