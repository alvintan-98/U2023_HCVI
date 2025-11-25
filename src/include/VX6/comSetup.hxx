//
// Copyright (C) Trillium A Division of LTX 2005
//               ALL RIGHTS RESERVED
//
// Author: Harrison Chu
// Module: comSetup.hxx
// Created: Apr 11, 2005
// Description:
//

#ifndef COMSETUP_HXX
#define COMSETUP_HXX
#include "stdint.h"
#include "climits"
#include "genericDlog.h"
#include "diagNotation.h"
#include <verilogSim.hxx>

 void displayBoards(DCV::DiagCriteriaInt& Criteria);
 void resetRegistersMode();
 void unMask();
 void restoredMask();
 void cleanupbeforeleavingTM();


// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:
#endif

