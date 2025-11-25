//
// Copyright (C) Trillium A Division of LTX 2001
//               ALL RIGHTS RESERVED
//
// Author: Harrison Chu
// Module: Trigger.hxx
// Created: Jun 05, 2001
// Description: Test object for drive and strobe
//
// 08/29/04 -htc- clone from Trigger for VX6
//

#ifndef DIAGTRIGGER_HXX
#define DIAGTRIGGER_HXX

#include "vx6DiagTestObjectBase.hxx"

void rundiagTrigger(Vx6DiagContext& pwtctx);

// High Speed Class

class diagTrigger : public Vx6DiagTestObjectBase
{
public:

  DiagNormalRun          execPatt;
  int                    stopCount;
  int                    ssCodeselectEven;
  int                    ssCodeselectOdd;

  diagTrigger(Vx6DiagContext& pwtctx);
 ~diagTrigger() {}

  virtual void ExecuteTest( void ) {};
  void Execute();

  int loadFile(const char* PatFile, const char* TmgFile);
  void checktrigger(int pec, boolean CompHi);
  void readFailCount(int expfails, int pec);
  void resetMode();
  };

#endif

