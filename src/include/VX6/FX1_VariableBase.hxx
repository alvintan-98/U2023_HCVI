//
// Copyright (C) Trillium A Division of LTX 2006
//               ALL RIGHTS RESERVED
//
// Author: Peter Reiter
// Module: FX1_VariableBase.hxx
// Created: May 01, 2006
// Description:
//

#ifndef FX1_VARIABLEBASE_HXX
#define FX1_VARIABLEBASE_HXX

#include <vx6DiagTestObjectBase.hxx>

class VariableBase : public Vx6DiagTestObjectBase
{
public:
  VariableBase(Vx6DiagContext& pwtctx);
 ~VariableBase() {}

  virtual void ExecuteTest( void ) {};
  void Execute();
};

void runVariableBase (Vx6DiagContext& pwtctx);

#endif

