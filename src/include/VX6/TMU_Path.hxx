//################################################################################
//
// Copyright (C) Trillium A Division of LTX 2007
//               ALL RIGHTS RESERVED
//
// Author: Harrison Chu
// Module: TMU_Path.hxx
// Created: April 4, 2007
// Description: Test object for TMU path check
//################################################################################


#ifndef TMU_PATH_HXX
#define TMU_PATH_HXX

#include "vx6DiagTestObjectBase.hxx"

void runTmuPath(Vx6DiagContext& pwtctx);

// High Speed Class

class TMU_Path : public Vx6DiagTestObjectBase
{
public:

  DiagNormalRun          execPatt;
  int                    stopCount;
  int                    ssCodeselectEven;
  int                    ssCodeselectOdd;

  TMU_Path(Vx6DiagContext& pwtctx);
 ~TMU_Path() {}

  virtual void ExecuteTest( void ) {};
  void Execute();

  int loadFile(const char* PatFile, const char* TmgFile);

  };

#endif

