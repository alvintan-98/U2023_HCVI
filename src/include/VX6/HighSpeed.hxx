//
// Copyright (C) Trillium A Division of LTX 2001
//               ALL RIGHTS RESERVED
//
// Author: Harrison Chu
// Module: HighSpeed.hxx
// Created: Jun 05, 2001
// Description: Test object for drive and strobe
//
// 08/29/04 -htc- clone from HighSpeed for VX6
//

#pragma once

#include "vx6DiagTestObjectBase.hxx"

void runHighSpeed(Vx6DiagContext& pwtctx);

// High Speed Class

class HighSpeed : public Vx6DiagTestObjectBase
{
public:

  DiagNormalRun          execPatt;
  int                    stopCount;
  int                    ssCodeselectEven;
  int                    ssCodeselectOdd;

  HighSpeed(Vx6DiagContext& pwtctx);
 ~HighSpeed() {}

  virtual void ExecuteTest( void ) {};

  void Execute();

      int loadFile(const char* PatFile, const char* TmgFile, int bd);
  void resetMode();
  };

