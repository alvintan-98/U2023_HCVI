//
// Copyright (C) Trillium A Division of LTX 2008
//               ALL RIGHTS RESERVED
//
// Author: Harrison Chu
// Module: QuadChannelMux.hxx
// Created: Jun 05, 2008
// Description: Test object for quad channel drive mode
//
// 08/29/08 -htc- QuadChannelMux for VX6
//

#ifndef QUADCHANNELMUX_HXX
#define QUADCHANNELMUX_HXX

#include "vx6DiagTestObjectBase.hxx"

void runQuadChannelMux(Vx6DiagContext& pwtctx);

class QuadChannelMux : public Vx6DiagTestObjectBase
{
public:

  DiagNormalRun          execPatt;
  int                    stopCount;
  int                    ssCodeselectEven;
  int                    ssCodeselectOdd;

  QuadChannelMux(Vx6DiagContext& pwtctx);
 ~QuadChannelMux() {}

  virtual void ExecuteTest( void ) {};
  void Execute();

      int loadFile(const char* PatFile, const char* TmgFile, int bd);
  void setMode();
  void resetMode();
  };

#endif

