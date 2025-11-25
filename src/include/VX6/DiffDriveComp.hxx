//
// Copyright (C) Trillium A Division of LTX 2007
//               ALL RIGHTS RESERVED
//
// Author: Harrison Chu
// Module: DiffDriveComp.hxx
// Created: Sep 05, 2007
// Description: Test object for differential drive and compare
//
// 08/29/07 -htc- clone from HighSpeed for VX6
//

#ifndef DIFFDRIVECOMP_HXX
#define DIFFDRIVECOMP_HXX

#include "vx6DiagTestObjectBase.hxx"

void runDiffDrvCmp(Vx6DiagContext& pwtctx);

// High Speed Class

class DiffDriveComp : public Vx6DiagTestObjectBase
{
public:

  DiagNormalRun          execPatt;
  int                    stopCount;

  DiffDriveComp(Vx6DiagContext& pwtctx);
 ~DiffDriveComp() {}

  virtual void ExecuteTest( void ) {};
  void Execute();

  int loadFile(const char* PatFile, const char* TmgFile);
  void resetMode();
  void setupPEIC();
};

#endif

