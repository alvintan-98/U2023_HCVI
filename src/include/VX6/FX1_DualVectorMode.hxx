//
// Copyright (C) Trillium A Division of LTX 2006
//               ALL RIGHTS RESERVED
//
// Author: Peter Reiter
// Module: FX1_DualVectorMode.hxx
// Created: May 01, 2006
// Description:
//

#ifndef FX1_DUALVECTORMODE_HXX
#define FX1_DUALVECTORMODE_HXX


#include <vx6DiagTestObjectBase.hxx>

class DualVectorMode : public Vx6DiagTestObjectBase
{
private:
   DiagNormalRun execPatt;

public:
   DualVectorMode(Vx6DiagContext& pwtctx);
   ~DualVectorMode() {}

   virtual void ExecuteTest( void ) {};
   void Execute();
};

void runDualVectorMode (Vx6DiagContext& pwtctx);

#endif

