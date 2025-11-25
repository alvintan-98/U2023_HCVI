//
// Copyright (C) Trillium A Division of LTX 2005
//               ALL RIGHTS RESERVED
//
// Author: Harrison Chu
// Module: normalExecution.hxx
// Created: April 15, 2005
// Description: Test object for drive and strobe
//
// 04/15/05 -htc- Initial coding normalExecution test object
//

#ifndef NORMALEXECUTION_HXX
#define NORMALEXECUTION_HXX

#include "ObjectBase.hxx"

void runnormalExecution(DiagContext& pwtctx);



class normalExecution : public ObjectBase
{
public:

  diagNorRun             execPatt;
  DiagLoaders            load;
  float                  period;
  int                    stopCount;

  normalExecution(DiagContext& pwtctx);
 ~normalExecution() {}
      
  virtual void ExecuteTest( void ) {};
  void Execute();

  int loadFile(const char* PatFile, const char* TmgFile);    
  };

#endif

