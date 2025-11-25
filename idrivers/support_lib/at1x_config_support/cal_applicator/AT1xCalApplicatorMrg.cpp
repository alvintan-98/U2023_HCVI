/*************************************************************************\
* (c) Copyright 2012-2014, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include <mutex>

#include "AT1xCalApplicatorMrg.h"
#include "testerbus/manager/ThreadInfo.h"                  // for ThreadInfo
#include "testerbus/manager/TesterBusIf.h"                 // for TesterBusIf
#include "testerbus/manager/InstrumentTable.h" // for InstrumentTable
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/SegmentRsrcIter.h"

using namespace LTXC;
using namespace Core;
using namespace LTXC::AT1x;

namespace {
  // Singleton pattern for thread safety and destruction safety:
  std::recursive_mutex &mtx() {
    static std::recursive_mutex *instance(new std::recursive_mutex);
    return *instance;
  }
};

AT1xCalApplicatorMrg *AT1xCalApplicatorMrg::instance = 0;

// Working resource can only be established upon first singleton instanciation
AT1xCalApplicatorMrg::AT1xCalApplicatorMrg(const Core::Resource &newRsrc) : rsrc(newRsrc)
{
  if (rsrc.empty()) {
    return;
  }
  Core::HWContext& hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  initialize(hwc, rsrc);
}

AT1xCalApplicatorMrg *AT1xCalApplicatorMrg::getInstance(void)
{
  if (!instance) {
    std::lock_guard<std::recursive_mutex> lock(mtx());
    if (!instance) {
      Core::Resource allAT1xResource(LTXC::PHX_AT1x::UTL_PHX_HWTYPE_AT1x);
      instance = new AT1xCalApplicatorMrg(allAT1xResource);
    }
  }
  return instance;
}

//-----------------------------------------------------------------------------
// This is called by the runtime driver startup to build the internal cal tables
// The assumption is that the context contains all resources for AT1x instruments
//  
void AT1xCalApplicatorMrg::initialize(Core::HWContext &hwc, const Core::Resource &newRsrc)
{
  for (Core::SlotRsrcIter slotIter(newRsrc); !slotIter.atEnd(); ++slotIter) {
    int const slotId(slotIter.getSlotId());
    Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slotId));
    AT1x::AT1xCalData &calData(AT1x::AT1xCalData::reference(instr->getInstrInfo(), Core::InstrCal::FIELD_CAL));
    int segIdx(0); // the segment index is from 0 to 3 per each slot
    for (Core::SegmentRsrcIter segIter(*slotIter); !segIter.atEnd(); ++segIter, ++segIdx) {
      Core::HWContext::ResourcePusher pushit(hwc, *segIter);
      // Create a  new cal applicator for each segment and insert into an indexed map
      int const segId((*segIter).getRegisterBus().getUid());
      AT1xCalApplicator *calAppl(new AT1xCalApplicator(hwc, segId, slotId, (segIdx*maxChannels), calData));
      // Use the registerbus Uid for uniqueness
      calApplicatorSegMap.insert(std::pair<int, AT1xCalApplicator*> (segId, calAppl));
      calApplicatorSlotMap[slotId][segIdx] = calAppl;
    }
  }
}

void AT1xCalApplicatorMrg::dump(int calTypeBits)
{
  for (CalApplicatorSegMap::iterator itr(calApplicatorSegMap.begin()); itr != calApplicatorSegMap.end(); ++itr)
    itr->second->dump(calTypeBits);
}

void AT1xCalApplicatorMrg::dump(Core::HWContext& hwc, int calTypeBits)
{
  const Core::Resource &newRsrc(hwc.getResource());
  for (Core::SlotRsrcIter slotIter(newRsrc); !slotIter.atEnd(); ++slotIter) { 
    if (!rsrc.hasIntersect(*slotIter))
      continue;
    for (Core::SegmentRsrcIter segIter(*slotIter); !segIter.atEnd(); ++segIter)
      calApplicatorSegMap[((*segIter).getRegisterBus().getUid())]->dump(calTypeBits);
  }
}

void AT1xCalApplicatorMrg::dump(int slotId, int calTypeBits)
{
  CalApplicatorSlotMap::iterator calApplicatorSlotItr(calApplicatorSlotMap.find(slotId));
  if (calApplicatorSlotItr != calApplicatorSlotMap.end()) {
    CalApplicatorSegMap & calApplicatorSegMap(calApplicatorSlotItr->second);
    for (CalApplicatorSegMap::iterator calApplicatorSegtItr(calApplicatorSegMap.begin()); 
         calApplicatorSegtItr != calApplicatorSegMap.end();
         ++calApplicatorSegtItr)
    {
      calApplicatorSegtItr->second->dump(calTypeBits); 
    }
  }
}

void AT1xCalApplicatorMrg::dump(int slotId, int chanNum, int calTypeBits)
{
  int chanId(chanNum - 1);
  CalApplicatorSlotMap::iterator calApplicatorSlotItr(calApplicatorSlotMap.find(slotId));
  if (calApplicatorSlotItr != calApplicatorSlotMap.end()) {
    int segIdx(chanId / maxChannels);
    CalApplicatorSegMap & calApplicatorSegMap(calApplicatorSlotItr->second);
    CalApplicatorSegMap::iterator calApplicatorSegtItr(calApplicatorSegMap.find(segIdx));
    if (calApplicatorSegtItr != calApplicatorSegMap.end())
      calApplicatorSegtItr->second->dump(chanId, calTypeBits); 
  }
}

//-----------------------------------------------------------------------------
// This is called by the runtime driver when the fixture cal runs.
// This is used to cache the fixture lengths for the timing calibration
//  
void AT1xCalApplicatorMrg::setFixtureCalValue(const Core::ResourceItem &rsrcItem, double value)
{
  // Obtain the cal map for this segment and call the fixture cal
  int const segId(rsrcItem.getRegisterBus().getUid());
  CalApplicatorSegMap::iterator calApplicatorItr(calApplicatorSegMap.find(segId));
  if (calApplicatorItr != calApplicatorSegMap.end())
    calApplicatorItr->second->setFixtureCalValue(rsrcItem, value);
}

//-----------------------------------------------------------------------------
// This is called by the cal diags rebuild the internal cal tables
// The assumption is that the context contains all resources for AT1x instruments 
void AT1xCalApplicatorMrg::update(Core::HWContext &hwc)
{
  const Core::Resource &newRsrc(hwc.getResource());
  for (Core::SlotRsrcIter slotIter(newRsrc); !slotIter.atEnd(); ++slotIter) { 
    if (!rsrc.hasIntersect(*slotIter))
      continue;
    const Core::InstrumentInfo &info((*slotIter).getInstrInfo());
    AT1xCalData *calData(dynamic_cast<AT1xCalData*>(Core::InstrCal::findCalTable(info.getSlotId())));
    if (calData) {
      for (Core::SegmentRsrcIter segIter(*slotIter); !segIter.atEnd(); ++segIter) {
        // Obtain the cal map for this segment and call the update function
        Core::HWContext::ResourcePusher pushit(hwc, *segIter);
        int const segId((*segIter).getRegisterBus().getUid());
        CalApplicatorSegMap::iterator calApplicatorItr(calApplicatorSegMap.find(segId));
        if (calApplicatorItr != calApplicatorSegMap.end())
          calApplicatorItr->second->loadCalData(hwc, *calData);
      }
    }
  }
}

double AT1xCalApplicatorMrg::getT_DUTdrv(const LTXC::Core::ResourceItem & rsrcItem, bool isDifferential)
{
  int const segId(rsrcItem.getRegisterBus().getUid());
  CalApplicatorSegMap::iterator calApplicatorItr(calApplicatorSegMap.find(segId));
  double value(0.0);
  if (calApplicatorItr != calApplicatorSegMap.end())
    value = calApplicatorItr->second->getT_DUTdrv(rsrcItem, isDifferential);
  return value;
}

double AT1xCalApplicatorMrg::getT_DUTrcv(const LTXC::Core::ResourceItem & rsrcItem, bool isDifferential)
{
  int const segId(rsrcItem.getRegisterBus().getUid());
  CalApplicatorSegMap::iterator calApplicatorItr(calApplicatorSegMap.find(segId));
  double value(0.0);
  if (calApplicatorItr != calApplicatorSegMap.end())
   value = calApplicatorItr->second->getT_DUTrcv(rsrcItem, isDifferential);
  return value;
}

double AT1xCalApplicatorMrg::getT_DUT2digP(const LTXC::Core::ResourceItem & rsrcItem)
{
  int const segId(rsrcItem.getRegisterBus().getUid());
  CalApplicatorSegMap::iterator calApplicatorItr(calApplicatorSegMap.find(segId));
  double value(0.0);
  if (calApplicatorItr != calApplicatorSegMap.end())
    value = calApplicatorItr->second->getT_DUT2digP(rsrcItem);
  return value;
}

double AT1xCalApplicatorMrg::getT_tmu2DUT(const LTXC::Core::ResourceItem & rsrcItem)
{
  int const segId(rsrcItem.getRegisterBus().getUid());
  CalApplicatorSegMap::iterator calApplicatorItr(calApplicatorSegMap.find(segId));
  double value(0.0);
  if (calApplicatorItr != calApplicatorSegMap.end())
    value = calApplicatorItr->second->getT_tmu2DUT(rsrcItem);
  return value;
}

double AT1xCalApplicatorMrg::getT_tmu2TreP(const LTXC::Core::ResourceItem & rsrcItem)
{
  int const segId(rsrcItem.getRegisterBus().getUid());
  CalApplicatorSegMap::iterator calApplicatorItr(calApplicatorSegMap.find(segId));
  double value(0.0);
  if (calApplicatorItr != calApplicatorSegMap.end())
    value = calApplicatorItr->second->getT_tmu2TreP(rsrcItem);
  return value;
}

double AT1xCalApplicatorMrg::getDCPathResistance(const LTXC::Core::ResourceItem & rsrcItem)
{
  int const segId(rsrcItem.getRegisterBus().getUid());
  CalApplicatorSegMap::iterator calApplicatorItr(calApplicatorSegMap.find(segId));
  double value(0.0);
  if (calApplicatorItr != calApplicatorSegMap.end())
    value = calApplicatorItr->second->getR_dc2DUT(rsrcItem);
  return value;
}

double AT1xCalApplicatorMrg::getDigitalPathResistance(const LTXC::Core::ResourceItem & rsrcItem)
{
  int const segId(rsrcItem.getRegisterBus().getUid());
  CalApplicatorSegMap::iterator calApplicatorItr(calApplicatorSegMap.find(segId));
  double value(0.0);
  if (calApplicatorItr != calApplicatorSegMap.end())
    value = calApplicatorItr->second->getR_dig2DUT(rsrcItem);
  return value;
}
