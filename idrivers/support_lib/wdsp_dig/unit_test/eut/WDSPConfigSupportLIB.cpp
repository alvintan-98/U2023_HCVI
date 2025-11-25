/*************************************************************************\
* (c) Copyright 2019-2019, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
// This unit test tests all the functionality of the WDSP config support functions.
// Each TEST() should leave the instrument in its default state to avoid interaction between tests.

#include <iomanip>
#include <iostream>
#include "config/icpi_wdsp/WDSPGlobals.h"
#include "core/instrument_generic/generic/InstrumentBusSM.h"
#include "core/instrument_generic/generic/InstrumentHistory.h"
#include "support_lib/wdsp_dig/WDSPConfigSupport.h"
#include "core/testerbus/manager/InstrumentTable.h"
#include "core/testerbus/resource/ResourceManager.h"        // for Core::ResourceManager::Reference().getNullResourceItem();
#include "core/testerbus/resource/RsrcItemIter.h"
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "UnisonDriver.h"
#include "unit_test/LtxUtso.h"

#include "instrument_generic/generic/Instrument.h"

#define WDSP_CONFIG_SUPPORT_TEST 1

using namespace LTXC;
using namespace LTXC::WDSP_DIG;

namespace {
  int isDebug() {
    static int debug(0);
    static bool first(true);
    if (first) {
      first = false;
      char *tmp(getenv("WDSP_DIG_DEBUG"));
      if (tmp)
        debug = ('\0' == *tmp) ? 1 : strtol(tmp, 0, 10);
    }
    return debug;
  }

  void testHeader(std::string const &str) {
    static char const padding[] = "********************";
    std::cout << "\n" << padding << " " << str << " " << padding << std::endl;
  }

  void subTestHeader(std::string const &str) {
    static char const padding[] = "----------";
    std::cout << "  " << padding << " " << str << " " << padding << std::endl;
  }
}

#ifdef WDSP_CONFIG_SUPPORT_TEST
TEST(WdspConfigSupport_Test)
{
  testHeader("WdspConfigSupport Test");

  struct TestStruct {
    int rsrcNum;      // Tester bus resource number (relative on the instrument)
    int ch1RsrcNum;   // Tester bus channel group first resource number (WDSPConfigSupport::getChannelFirstRsrcItem(rsrcItem))
    int dspRelId;     // Relative DspId (WDSPConfigSupport::getDspRelChannelId(rsrcItem))
  };

  subTestHeader("Case #1: Single DIG Channel pins (A+B)");
  {
    Core::Resource const wdspdig("WDSP_DIG");

    TestStruct expectArray[] = {
      //rsrcNum - Tester bus resource number (relative on the instrument)
      //   ch1RsrcNum - Tester bus channel group first resource number (WDSPConfigSupport::getChannelFirstRsrcItem(rsrcItem))
      //        dspRelId - Relative DspId (WDSPConfigSupport::getDspRelChannelId({rsrcItem,instRelId}))
      {   0,   0,   1}, //   Slot21.DIG_1_A
      {   1,   0,   1}, //   Slot21.DIG_1_B
      {   2,   2,   2}, //   Slot21.DIG_2_A
      {   3,   2,   2}, //   Slot21.DIG_2_B
      {   4,   4,   3}, //   Slot21.DIG_3_A
      {   5,   4,   3}, //   Slot21.DIG_3_B
      {   6,   6,   4}, //   Slot21.DIG_4_A
      {   7,   6,   4}, //   Slot21.DIG_4_B
      {   8,   8,  -1}, //   Slot21.DIGADC_1_0
      {   9,   8,  -1}, //   Slot21.DIGADC_1_1
      {   10,  10, -1}, //   Slot21.DIGADC_2_0
      {   11,  10, -1}, //   Slot21.DIGADC_2_1
      {   12,  12, -1}, //   Slot21.DIGDFA_1
      {   13,  12, -1}, //   Slot21.DIGDFA_2
      {   14,  14, -1}, //   Slot21.DIGDFA_3
      {   15,  14, -1}, //   Slot21.DIGDFA_4
      {   0,   0,   1}, //   Slot22.DIG_1_A
      {   1,   0,   1}, //   Slot22.DIG_1_B
      {   2,   2,   2}, //   Slot22.DIG_2_A
      {   3,   2,   2}, //   Slot22.DIG_2_B
      {   4,   4,   3}, //   Slot22.DIG_3_A
      {   5,   4,   3}, //   Slot22.DIG_3_B
      {   6,   6,   4}, //   Slot22.DIG_4_A
      {   7,   6,   4}, //   Slot22.DIG_4_B
      {   8,   8,  -1}, //   Slot22.DIGADC_1_0
      {   9,   8,  -1}, //   Slot22.DIGADC_1_1
      {   10,  10, -1}, //   Slot22.DIGADC_2_0
      {   11,  10, -1}, //   Slot22.DIGADC_2_1
      {   12,  12, -1}, //   Slot22.DIGDFA_1
      {   13,  12, -1}, //   Slot22.DIGDFA_2
      {   14,  14, -1}, //   Slot22.DIGDFA_3
      {   15,  14, -1}, //   Slot22.DIGDFA_4
    };

    int idx(0);
    int numExpect(sizeof(expectArray)/sizeof(TestStruct));
    for (Core::RsrcItemIter rItr(wdspdig); !rItr.atEnd() && idx < numExpect; ++rItr, ++idx) { // go through all resources
      Core::ResourceItem const &rsrcItem(rItr.getFirstResourceItem());
      int baseRsrcNum(rsrcItem.getInstrInfo().getBaseRsrc());

      if (isDebug())
        std::cout << "idx," << std::setw(2) << idx
                  << ", rItem," << rsrcItem
                  << ", rsrcNum," << (rsrcItem.getRsrcNum() - baseRsrcNum)
                  << ", ch1rItem," << WDSPConfigSupport::getDigChannelFirstRsrcItem(rsrcItem)
                  << ", dspRelIdr," << WDSPConfigSupport::getDspRelChannelId(rsrcItem)
                  << ", dspRelIdn: " << WDSPConfigSupport::getDspRelChannelId(rsrcItem.getInstrRelativeId())
                  << std::endl;
      CHECK_EQUAL(expectArray[idx].rsrcNum, rsrcItem.getRsrcNum() - baseRsrcNum);
      CHECK_EQUAL(expectArray[idx].ch1RsrcNum, WDSPConfigSupport::getDigChannelFirstRsrcItem(rsrcItem).getRsrcNum() - baseRsrcNum);
      CHECK_EQUAL(expectArray[idx].dspRelId, WDSPConfigSupport::getDspRelChannelId(rsrcItem));
      CHECK_EQUAL(expectArray[idx].dspRelId, WDSPConfigSupport::getDspRelChannelId(rsrcItem.getInstrRelativeId()));
    }
  }

  subTestHeader("Case #2: Validate handling of invalid resource item");
  {
    Core::ResourceItem &rsrcItem(Core::ResourceManager::Reference().getNullResourceItem());

    TestStruct expectArray[] = {
      //rsrcNum - Tester bus resource number (relative on the instrument)
      //   ch1RsrcNum - Tester bus channel group first resource number (WDSPConfigSupport::getChannelFirstRsrcItem(rsrcItem))
      //        dspRelId - Relative DspId (WDSPConfigSupport::getDspRelChannelId({rsrcItem,instRelId}))
      {  -1,  -1,  -1}, //   NullResourceItem
    };

    int idx(0);

    if (isDebug())
      std::cout << "idx," << std::setw(2) << idx
                << ", rItem," << rsrcItem
                << ", rsrcNum," << rsrcItem.getRsrcNum()
                << ", ch1rItem," << WDSPConfigSupport::getDigChannelFirstRsrcItem(rsrcItem)
                << ", dspRelIdr," << WDSPConfigSupport::getDspRelChannelId(rsrcItem)
                << ", dspRelIdn: " << WDSPConfigSupport::getDspRelChannelId(rsrcItem.getInstrRelativeId())
                << std::endl;
    CHECK_EQUAL(expectArray[idx].rsrcNum, rsrcItem.getRsrcNum());
    CHECK_EQUAL(expectArray[idx].ch1RsrcNum, WDSPConfigSupport::getDigChannelFirstRsrcItem(rsrcItem).getRsrcNum());
    CHECK_EQUAL(expectArray[idx].dspRelId, WDSPConfigSupport::getDspRelChannelId(rsrcItem));
    CHECK_EQUAL(expectArray[idx].dspRelId, WDSPConfigSupport::getDspRelChannelId(rsrcItem.getInstrRelativeId()));
  }

  subTestHeader("Case #3: Validate correct Adc Rsrc and RegBus is returned from instrRelativeId()");
  {
    std::string expectRsrcArray[8] = { "Slot21.DIGADC_1",
                                       "Slot21.DIGADC_1",
                                       "Slot21.DIGADC_2",
                                       "Slot21.DIGADC_2",
                                       "Slot21.DIGADC_3",
                                       "Slot21.DIGADC_3",
                                       "Slot21.DIGADC_4",
                                       "Slot21.DIGADC_4" };
    int expectChArray[8] = {1, 1, 2, 2, 3, 3, 4, 4};
    std::string expectRegbusArray[8] = { "AD9689Seg1",
                                         "AD9689Seg1",
                                         "AD9689Seg1",
                                         "AD9689Seg1",
                                         "AD9689Seg2",
                                         "AD9689Seg2",
                                         "AD9689Seg2",
                                         "AD9689Seg2" };
    std::string adcRsrcName;
    std::string adcRegBusName;

    for(int id(0); id < 8; ++id)
    {
      CHECK_EQUAL(expectChArray[id], WDSPConfigSupport::getAdcRsrcStrFromRelId(id, 21, adcRsrcName, adcRegBusName));
      CHECK_EQUAL(expectRsrcArray[id], adcRsrcName);
      CHECK_EQUAL(expectRegbusArray[id], adcRegBusName);
    }
  }
}
#endif // WDSP_CONFIG_SUPPORT_TEST

