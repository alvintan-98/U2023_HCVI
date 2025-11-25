//
// Copyright (C) Trillium A Division of LTX 2005
//               ALL RIGHTS RESERVED
//
// Author: Harrison Chu
// Module: FailProcessing.hxx
// Created: Mar 9, 2005
// Description:
//

#pragma once

#include "vx6DiagTestObjectBase.hxx"

// Create a FailProcessing Object and run it.

void runFailPerPin(Vx6DiagContext& pwtctx);
void runFailPerBoard(Vx6DiagContext& pwtctx);

enum {MaxPEC = PINS_PER_TPA / PINS_PER_PE};

// vx6 Fail Per Pin Class

class FailProcessing : public Vx6DiagTestObjectBase
{
public:
  boolean                loadOK;
  int32                  RdResult;
  int32                  RdResultCounter;
  int32                  RdResultCounter_B;
  DiagNormalRun          execPatt;
  int32                  TSFSrdMask;
  int32                  fcmaska;
  int32                  fcmaskb;
  int32                  fcmaskc;
  int32                  fcmaskd;
  int                    stopCount ;
  boolean                Cpm;
  boolean                FullMaskTestFailed[MaxPEC];
  boolean                NoMaskTestFailed[MaxPEC];
  boolean                CycleCounterFailed[MaxPEC*PINS_PER_PE];

 FailProcessing(Vx6DiagContext& pwtctx);
 ~FailProcessing();

  virtual void ExecuteTest( void ) {};
  void Execute();
  void PerBoardExecute();
  void preExecute();
  void postExecute();
  void setupMask();
  void resetMask();
  int  loadFile(const char* PatFile, const char* TmgFile);
  void checkTSFSFunctFailBit();
  void checkcyclecounterfailedboard(int Pecfailed);
  void checkOnlyLocalTSFS();
  int  maskAllcheck();
  void checkFACBslot();
};
