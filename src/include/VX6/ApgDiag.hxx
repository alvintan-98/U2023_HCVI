//
// Copyright (C) Trillium A Division of LTX 2006
//               ALL RIGHTS RESERVED
//
// Author: Harrison Chu
// Module: ApgDiag.hxx
// Created: May 3, 2006
// Description:
//

#ifndef APGDIAG_HXX
#define APGDIAG_HXX

#include "vx6DiagTestObjectBase.hxx"
//#include "diagRunPattern.hxx"
//#include "DiagContext.hxx"
//#include "ObjectBase.hxx"
//#include "diagrunPatt.hxx"
//#include "diagLoaders.hxx"

void runApgDiag(Vx6DiagContext& pwtctx);  //(DiagContext& pwtctx);

// ApgDiag Class

class ApgDiag : public Vx6DiagTestObjectBase  //ObjectBase
{
public:

//  DiagLoaders            load;
//  DiagNormalRun          execPatt;
  //diagNorRun             execPatt;
  int32                  stopCount;
  int32                  bitToTest;
  int32                  btsl;
  int32                  apscm;
  int32                  vregx;
  int32                  vregy;
  int32                  vregz;

  ApgDiag(Vx6DiagContext& pwtctx);
 ~ApgDiag();

  virtual void ExecuteTest( void ) {};
  void Execute();

  void setupMode(dcv_ExecMode mode);
  void resetMode(dcv_ExecMode mode);
  void registerSetup(int i);
  void clearSetup();
  void apgBitToTest(int bitselected);
  int  loadFile(const char* PatFile, const char* TmgFile, int bd);

  };


#endif
