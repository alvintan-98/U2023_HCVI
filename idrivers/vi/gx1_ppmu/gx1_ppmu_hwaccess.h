#pragma once
/*************************************************************************\
* (c) Copyright 2013-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

#include <vector>
#include "PinSupport.h"


// ---------------------------------------------------------------------------------------------
//                                  Stinger PPMU Hardware Access Functions
// ---------------------------------------------------------------------------------------------
typedef std::map <int, unsigned> RdDataMap; // pin, status
class GX_PpmuHwAccess {
public:

  void connectCalBusToBackplane(const utl_IPinML &ipins,bool connect);
  void connectPpmuToPeCalBusFH(const utl_IPinML &pins, bool connect);
  bool connectCalBusHfToCalResistor(const utl_IPinML &pins, bool connect);
};



