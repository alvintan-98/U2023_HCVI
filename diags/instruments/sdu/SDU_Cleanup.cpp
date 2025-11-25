/*************************************************************************\
* (c) Copyright 2017-2017 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

#include "SDU_Cleanup.h"
#include "SDU_TestID_Registry.h"          // for SDU_ck_Registry
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/SlotRsrcIter.h"

using namespace LTXC;

void SDU_Cleanup::DCVTaskExecute()
{
  m_dlog->useRegistry(SDU_ck_Registry);
  m_dlog->DLogTestTitle("Cleanup");

  int testID = 0;

  //Get all pins that match the Hardware Type Attribute in Task Description
  const utl_IPinML iPins = GetTaskConfiguredPins();
  Core::Resource ucstRsrc(iPins.GetFilteredTesterBusResource());
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());

  for (Core::SlotRsrcIter sItr(ucstRsrc); !sItr.atEnd(); ++sItr) {
    int slot = sItr.getSlotId();
    m_dlog->DLogPassMessage(slot, 0, testID, "Cleanup", "");
  }
}  //SDU_Cleanup::DCVTaskExecute

