//******************************************************************************************************
//
// Copyright (C) Trillium A Division of LTX 2005
//               ALL RIGHTS RESERVED
//
// Author: harrison Chu
// Module: SequentialMatch.hxx
// Created: Sept 1, 2005
// Description: This module contains the sequentail match tests.
//
//******************************************************************************************************

#ifndef _SEQUENTIALMATCH_HXX_
#define _SEQUENTIALMATCH_HXX_

#include "vx6DiagTestObjectBase.hxx"


class SequentialMatch : public Vx6DiagTestObjectBase
{

   public:
      // Make the Constructor/Destructor pair

      SequentialMatch(Vx6DiagContext& Ctx) : Vx6DiagTestObjectBase(Ctx) {};
     ~SequentialMatch(){} ;

      // Public Function Declaration from DiagTestObject

      void ExecuteTest();
   private:
      void CheckAddressLog();
};

void ExecuteSequentialMatchTest(Vx6DiagContext& ctx);

#endif  // end _SEQUENTIALMATCH_HXX_
