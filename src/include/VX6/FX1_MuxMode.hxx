//
// Copyright (C) Trillium A Division of LTX 2006
//               ALL RIGHTS RESERVED
//
// Author: Peter Reiter
// Module: FX1_MuxMode.hxx
// Created: May 01, 2006
// Description:
//

#ifndef FX1_MUXMODE_HXX
#define FX1_MUXMODE_HXX



// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:
#include <vx6DiagTestObjectBase.hxx>

class MuxMode : public Vx6DiagTestObjectBase
{
private:
   DiagNormalRun execPatt;

public:
  MuxMode(Vx6DiagContext& pwtctx);
 ~MuxMode() {}

  virtual void ExecuteTest( void ) {};
  void Execute();
};

void runMuxMode (Vx6DiagContext& pwtctx);

#endif

