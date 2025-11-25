#pragma once

#include <Unison.h>
#include <UnisonDiag.h>
#include <GNUplotSV.h>
#include <DiagCommonSupport.h> 
#include <RFDiag.h>

BoolS OpenRFGen();
BoolS CloseRFGen();
BoolS RFInitializeRFGen( const bool full=false);
double GetCableLoss(const unsigned &port, const double &freq);


