//
// Copyright (C) Trillium A Division of LTX 2001
//               ALL RIGHTS RESERVED
//
// Author: Harrison Chu
// Module: PatternLog.hxx
// Created: Jun 05, 2001
// Description:
//

#ifndef PATTERNLOG_HXX
#define PATTERNLOG_HXX

#include "vx6DiagTestObjectBase.hxx"
#include "memDiagTpaPort.hxx"


// Create a PatternLog Object and run it.

void runPatternLog(Vx6DiagContext& pwtctx);

// vx6 Pattern Log Class

class PatternLog : public Vx6DiagTestObjectBase
{
public:

  DiagNormalRun          execPatt;
  dcv_TestFunction       testFn;
  memDiagArgsTpa*        mem;
  memDiagTpaPort         memory;
  int32                  stopCount;
  int32                  expLog[1024];
  int32                  DpmStartAddr;
  PatternLog(Vx6DiagContext& pwtctx);
 ~PatternLog();

//  virtual void ExecuteTest(void);
  void Execute();
  void preExecute();
  void postExecute();
  void LoadMemory(dcv_Boardtype Bdtype);
  int  loadFile(const char* PatFile, const char* TmgFile, bool resetPattern, int bd = 0);
  void copyPat(int32 srcAddr, int32* dst, int32 mask, int n);
  };


#endif


