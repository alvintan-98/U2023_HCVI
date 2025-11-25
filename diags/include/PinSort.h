#pragma once

/////////////////////////////////////////////////////////////////////////////////////
/// File:     PinSort.h
///
/// This is to sort pin list, which will be the same order as Envision pin
/// iterator uses in diagnostics
/////////////////////////////////////////////////////////////////////////////////////

#include "Pgid.hxx"
#include "utl_PinML.h"

void SortInsances(int*,int*,int,int);
void Merge(int*,int*,int,int,int);
EV_Pgid  SortUnisonPinsByEnvisionOrder(const utl_IPinML& iPins);
