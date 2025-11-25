///////////////////////////////////////////////////////////////////////////
//                                                                       //
//    Confidential and Proprietary.                                      //
//    Copyright 2017 by LTX-Credence, Milpitas, California.              //
//                                                                       //
//    All Rights Reserved Under Copyright Laws Of The United States.     //
//                                                                       //
//    LTX-Credence reserves all rights, title and interest with respect  //
//    to copying, modification or the distribution of such software      //
//    programs and associated documentation.                             //
//                                                                       //
///////////////////////////////////////////////////////////////////////////
//
// Author : Adel Sawaya
// Module : ChkCleanup.cpp
// Created: 10/03/2017
// Description:
//             Reset the hardware after a reset or abort 
//
// History:
//           10/03/2017   -asawaya- Created.
//
///////////////////////////////////////////////////////////////////////////



#include "AT1x_Checker.h"                                        // Class definition (must be first #include)
#include "testerbus/resource/SlotRsrcIter.h"                    // for SlotRsrcIter
#include "common/AT1x_DiagUtil.h"
#include "DcvDlogControl.h"
#include "genericDlog.h"

using namespace LTXC;
using namespace UTL;
using namespace Core;
using namespace DCV;

LTXC::DCVAPI::DiagStatus ChkCleanup::Execute(const utl_IPinML& iPins)
{

  PinML pins(UTL_GetPinMLFromPgid(iPins.GetPgid()));
  bool testPassed(true);

  DcvDlogControl::SetStdfEnable(true);

  AT1xDcvUtil::getInstance()->disconnectAll(iPins);

  const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());
  for (Core::SlotRsrcIter sItr(groupRsrc); !sItr.atEnd(); ++sItr) {
    DCV::GenericDlog::DLogPassMessage(sItr.getSlotId(), 0, 0, "", "");  //For SMC+ status
  }

  return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;

}; // end ChkCleanup::TaskCleanup(const utl_IPinML& iPins)
