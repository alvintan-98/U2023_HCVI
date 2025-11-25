/*************************************************************************\
* (c) Copyright 2018-2019, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include <mutex>
#include <stdio.h>
#include <stdlib.h>

#include "HSIxCalDumperMrg.h"
#include "testerbus/hwaccess/HWContext.h"
#include "testerbus/manager/ThreadInfo.h"                  // for ThreadInfo
#include "testerbus/manager/TesterBusIf.h"                 // for TesterBusIf
#include "testerbus/manager/InstrumentTable.h" // for InstrumentTable
#include "testerbus/resource/SiteHelper.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "instrument_generic/generic/Instrument.h" // For Instrument
#include "support_lib/hsix/cal_data/HSI1xCalData.h"
#include "instrument_generic/caldata/CalDataCharacterizer.h"

using namespace LTXC;
using namespace Core;
using namespace LTXC::Helios;

namespace {
  // Singleton pattern for thread safety and destruction safety:
  std::recursive_mutex &mtx() {
    static std::recursive_mutex *instance(new std::recursive_mutex);
    return *instance;
  }
};

HSIxCalDumperMrg *HSIxCalDumperMrg::instance = 0;

HSIxCalDumperMrg *HSIxCalDumperMrg::getInstance(void)
{
  if (!instance) {
    std::lock_guard<std::recursive_mutex> lock(mtx());
    if (!instance) {
      Core::Resource allHsi2xRsrc(LTXC::Helios::UTL_HWTYPE_HSI2x_TX);
      allHsi2xRsrc += Core::Resource(LTXC::Helios::UTL_HWTYPE_HSI2x_PMU_TX);
      allHsi2xRsrc += Core::Resource(LTXC::Helios::UTL_HWTYPE_HSI2x_PGEN_TX);
      allHsi2xRsrc += Core::Resource(LTXC::Helios::UTL_HWTYPE_HSI2x_RX);
      allHsi2xRsrc += Core::Resource(LTXC::Helios::UTL_HWTYPE_HSI2x_PMU_RX);
      allHsi2xRsrc += Core::Resource(LTXC::Helios::UTL_HWTYPE_HSI2x_PGEN_RX);
      instance = new HSIxCalDumperMrg(allHsi2xRsrc);
    }
  }
  return instance;
}

// Working resource can only be established upon first singleton instanciation
HSIxCalDumperMrg::HSIxCalDumperMrg(const Core::Resource &newRsrc) : rsrc(newRsrc)
{
  for (Core::SlotRsrcIter slotIter(rsrc); !slotIter.atEnd(); ++slotIter) {
    int const slotId(slotIter.getSlotId());
    Core::Resource const slotRsrc(*slotIter);
    std::string const adcNameBase("HSI2x_Adc");
    calDumperSlotMap.insert(std::pair<int, CalDumperAdcMap> (slotId, CalDumperAdcMap()));
    CalDumperAdcMap &calDumperAdcMap(calDumperSlotMap[slotId]);
    for (int adcIdx(0); adcIdx < MAX_PORTS_PER_BOARD; ++adcIdx) { // 12 adc's per slot
      char idxStr[80];
      sprintf(idxStr, "%d", adcIdx);
      std::string const adcName(adcNameBase + std::string(idxStr));
      Core::Resource adcRsrc(adcName);
      adcRsrc &= slotRsrc;
      // Create a new cal dumper for each adc and insert into an indexed map
      calDumperAdcMap.insert(std::pair<int, HSIxCalDumper *> (adcIdx, new HSIxCalDumper(adcRsrc, adcIdx, slotId)));
    }
  }
}

HSIxCalDumperMrg::~HSIxCalDumperMrg()
{
  for (CalDumperSlotMap::iterator slotItr(calDumperSlotMap.begin()); slotItr != calDumperSlotMap.end(); ++slotItr) {
    CalDumperAdcMap &calDumperAdcMap(slotItr->second);
    for (CalDumperAdcMap::iterator adcItr(calDumperAdcMap.begin()); adcItr != calDumperAdcMap.end(); ++adcItr) {
      delete adcItr->second; 
    }
  }
}

void HSIxCalDumperMrg::dump()
{
  for (CalDumperSlotMap::iterator slotItr(calDumperSlotMap.begin()); slotItr != calDumperSlotMap.end(); ++slotItr) {
    CalDumperAdcMap &calDumperAdcMap(slotItr->second);
    for (CalDumperAdcMap::iterator adcItr(calDumperAdcMap.begin()); adcItr != calDumperAdcMap.end(); ++adcItr) {
      adcItr->second->dump(); 
    }
  }
}

void HSIxCalDumperMrg::dump(Core::HWContext& hwc)
{
  const Core::Resource &newRsrc(hwc.getResource());
  for (Core::SlotRsrcIter slotIter(newRsrc); !slotIter.atEnd(); ++slotIter) { 
    if (rsrc.hasIntersect(*slotIter)) {
      const Core::Resource & slotRsrc(*slotIter);
      CalDumperAdcMap &calDumperAdcMap(calDumperSlotMap[slotIter.getSlotId()]);
      for (CalDumperAdcMap::iterator adcItr(calDumperAdcMap.begin()); adcItr != calDumperAdcMap.end(); ++adcItr) {
        adcItr->second->dump(slotRsrc); 
      }
    }
  }
}

void HSIxCalDumperMrg::dump(int slotId)
{
  CalDumperSlotMap::iterator calDumperSlotItr(calDumperSlotMap.find(slotId));
  if (calDumperSlotItr != calDumperSlotMap.end()) {
    CalDumperAdcMap & calDumperAdcMap(calDumperSlotItr->second);
    for (CalDumperAdcMap::iterator adcItr(calDumperAdcMap.begin()); adcItr != calDumperAdcMap.end(); ++adcItr) {
      adcItr->second->dump(); 
    }
  }
}

void HSIxCalDumperMrg::dump(int slotId, int chanNum)
{
  CalDumperSlotMap::iterator calDumperSlotItr(calDumperSlotMap.find(slotId));
  if (calDumperSlotItr != calDumperSlotMap.end()) {
    CalDumperAdcMap & calDumperAdcMap(calDumperSlotItr->second);
    for (CalDumperAdcMap::iterator adcItr(calDumperAdcMap.begin()); adcItr != calDumperAdcMap.end(); ++adcItr) {
      adcItr->second->dump(chanNum); 
    }
  }
}

