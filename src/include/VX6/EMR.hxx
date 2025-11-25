//******************************************************************************************************
//
// Copyright (C) Trillium A Division of LTX 2006
//               ALL RIGHTS RESERVED
//
// Author: Harrison Chu
// Module: EMR.hxx
// Created: Aujust,21 2006
// Description: This module contains the EMR tests.
//
//******************************************************************************************************

#ifndef EMR_hxx
#define EMR_hxx

#include "vx6DiagTestObjectBase.hxx"


class EMR : public Vx6DiagTestObjectBase
{

   public:

      int32    stopCount;
      int32    expLog[1024];
      int32    DpmStartAddr;
      // Make the Constructor/Destructor pair
      EMR(Vx6DiagContext& Ctx) : Vx6DiagTestObjectBase(Ctx) {};
     ~EMR() {} ;

      // Public Function Declaration from DiagTestObject

      void ExecuteTest();
};

void ExecuteEMRTest(Vx6DiagContext& ctx);

#endif  // end __EMR_HXX_
