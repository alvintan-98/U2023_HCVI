//******************************************************************************************************
//
// Copyright (C) Trillium A Division of LTX 2006
//               ALL RIGHTS RESERVED
//
// Author: Harrison Chu
// Module: DigitalSend.hxx
// Created: Jan 3, 2006
// Description: This module contains the digital send tests.
//
//******************************************************************************************************

#ifndef DIGITALSEND_HXX_
#define DIGITALSEND_HXX_

#include "vx6DiagTestObjectBase.hxx"


class DigitalSend : public Vx6DiagTestObjectBase
{
   int   stopCount;
   public:
      // Make the Constructor/Destructor pair

      DigitalSend(Vx6DiagContext& TestCtx);
     ~DigitalSend(void);

      // Public Function Declaration from DiagTestObject

      void ExecuteTest(void);
      void SetLlaLlb(void);
      int loadFile(const char* PatFile, const char* TmgFile, int bd = 0);

};

void ExecuteDigitalSendTest(Vx6DiagContext& ctx);

#endif  // end DIGITALSEND_HXX_
