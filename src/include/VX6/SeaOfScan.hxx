//
// Copyright (C) Trillium A Division of LTX 2001
//               ALL RIGHTS RESERVED
//
// Author: Harrison Chu
// Module: SeaOfScan.hxx
// Created: Jun 05, 2001
// Description: Test object for drive and strobe
//
// 08/29/04 -htc- clone from SeaOfScan for VX6
//

#ifndef SEAOFSCAN_HXX
#define SEAOFSCAN_HXX

#include "vx6DiagTestObjectBase.hxx"

void runSeaOfScan(Vx6DiagContext& pwtctx);

// High Speed Class

class SeaOfScan : public Vx6DiagTestObjectBase
{
public:

  DiagNormalRun          execPatt;
  int                    stopCount;

  SeaOfScan(Vx6DiagContext& pwtctx);
 ~SeaOfScan() {}

  virtual void ExecuteTest( void ) {};
  void Execute();

  int loadFile(const char* PatFile, const char* TmgFile, int bd);
  void resetMode();
  };

#endif

