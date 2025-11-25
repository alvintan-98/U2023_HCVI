/*************************************************************************\
* (c) Copyright 2019-2020, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
// This unit test tests all the functionality of the WDSP JESD support functions.
// Each TEST() should leave the instrument in its default state to avoid interaction between tests.

#include <iomanip>
#include <iostream>
#include "config/icpi_wdsp/WDSPGlobals.h"
#include "core/instrument_generic/generic/InstrumentBusSM.h"
#include "core/instrument_generic/generic/InstrumentHistory.h"
#include "support_lib/wdsp_dig/WDSPJESDSupport.h"
#include "core/testerbus/manager/InstrumentTable.h"
#include "core/testerbus/resource/ResourceManager.h"        // for Core::ResourceManager::Reference().getNullResourceItem();
#include "core/testerbus/resource/RsrcItemIter.h"
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "UnisonDriver.h"
#include "unit_test/LtxUtso.h"
#include "support_lib/wdsp_dig/wdspUnitTestDebug.h"
#include "instrument_generic/generic/Instrument.h"

using namespace LTXC;
using namespace LTXC::WDSP_DIG;

TEST(ReadWriteInternalJesd)
{
  PrintTestName();
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Resource wdspRsrc(UTL_HWTYPE_WDSP_DIG);
  Core::HWContext::ResourcePusher pushit(hwc, wdspRsrc);
  Core::Register &reg(hwc.getRegister());
  const WDSPJESDSupport &jesdRef(WDSPJESDSupport::reference());
  unsigned int readVal(0);

  // Check invalid addr reads
  CHECK_EQUAL(false, jesdRef.ReadFromInternalJesd(hwc, 0x002, readVal));
  // Check invalid addr write
  CHECK_EQUAL(false, jesdRef.WriteToInternalJesd(hwc, 0x038, 0xff));

  // Verify valid addr write and read
  CHECK_EQUAL(true, jesdRef.WriteToInternalJesd(hwc, 0x00c, 0x15));

  for (Core::SegmentRsrcIter segItr(wdspRsrc); !segItr.atEnd(); ++segItr) {
    reg.setResource(*segItr);
    CHECK_EQUAL(true, jesdRef.ReadFromInternalJesd(hwc, 0x00c, readVal));
    CHECK_EQUAL(0x15, readVal);
  }
}

TEST(JesdInterface)
{
  // There is not anyway to test the following methods in Sim except for
  // readback of registers. Testing added for GCOV purposes and catch any
  // exceptions thrown by the methods.
  PrintTestName();
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Resource wdspRsrc(UTL_HWTYPE_WDSP_DIG);
  Core::HWContext::ResourcePusher pushit(hwc, wdspRsrc);
  Core::Register &reg(hwc.getRegister());
  const WDSPJESDSupport &jesdRef(WDSPJESDSupport::reference());
  unsigned int readVal(0);
  bool syncAchieved(false);
  bool sysrefAchieved(false);
  uint32_t linkErrStatus(1);
  uint32_t debugStatus(0xeeeeeeee);

  CHECK_EQUAL(true, jesdRef.SyncJesd(hwc));

#if 0 // TODO: update EUT testing for UpdateJesdSettings
  CHECK_EQUAL(true, jesdRef.UpdateJesdSettings(hwc,0x4, 0x2));
  CHECK_EQUAL(true, jesdRef.ReadFromInternalJesd(hwc, 0x020, readVal));
  CHECK_EQUAL(0x4-0x1, readVal);
  CHECK_EQUAL(true, jesdRef.ReadFromInternalJesd(hwc, 0x028, readVal));
  CHECK_EQUAL(0x2, readVal);
#endif

  CHECK_EQUAL(true, jesdRef.GetFpgaJesdLinkStatus(hwc, syncAchieved, sysrefAchieved,linkErrStatus,debugStatus));
  CHECK_EQUAL(true, syncAchieved);
  CHECK_EQUAL(true, sysrefAchieved);
  CHECK_EQUAL(0, linkErrStatus);
  CHECK_EQUAL(0, debugStatus);

  CHECK_EQUAL(false, jesdRef.ChangePllParams(hwc, CPLL, 1));
}
