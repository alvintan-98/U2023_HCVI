/*************************************************************************\
* (c) Copyright 2012-2014, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include <UnisonDriver.h> // include this instead of UTLDriver.h for simplicity
#include <dev/UTLDigitalSupport.h>
#include "GXModesCache.h"
//#include <Profiler/Region_Timer.hxx>
#include "cosmlib/string_util/EnvAccess.h"
#include "testerbus/manager/ThreadInfo.h"                  // for ThreadInfo
#include "testerbus/manager/TesterBusIf.h"                 // for TesterBusIf
#include "testerbus/resource/SiteHelper.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "testerbus/resource/SlotRsrcIter.h"

using namespace LTXC;
using namespace LTXC::PHX_GX1;

GXModesCache *GXModesCache::_instance(0);

GXModesCache::GXModesCache(const Core::Resource &rsrc) : _rsrc(rsrc) // Working resource can only be established upon first singleton instanciation
{
  if (rsrc.empty()) {
    return;
  }
  Core::HWContext& hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  initialize(hwc, _rsrc);
}

GXModesCache *GXModesCache::instance(void)
{
  if (!_instance) {
    Core::Resource allGXResource(LTXC::UTL_PHX_HWTYPE_GX1);
    allGXResource |= Core::Resource(LTXC::UTL_PHX_HWTYPE_GX1_256);      // So accumulate all known GX resources from testerbus area
    allGXResource |= Core::Resource(LTXC::UTL_PHX_HWTYPE_GX1_SPEARLET); // So accumulate all known GX resources from testerbus area
    _instance = new GXModesCache(allGXResource);
  }
  return _instance;
}

//-----------------------------------------------------------------------------
// This is called by the runtime driver based on the Waveform Compiler PinModes
// or when the user sets the levels mode (HV, HS, or FE) via the SetInstrumentMode API.
// Flags are set to indicate (per resource) what mode each resource is in.
// Flags are also set to indicate a change was made.
//  
void GXModesCache::setPowerMode(const Core::Resource &rsrc, const GX::GX_PowerModes& PowerMode)
{
  for (Core::SegmentRsrcIter segIter(rsrc);!segIter.atEnd();++segIter) { // Iterate (by segment)
    Cosmos::BitMask rsrcsMask;
    (*segIter).constructMask(rsrcsMask, false);
    ChangeMasks *chngMask(_ChangeMasksMap[((*segIter).getRegisterBus().getUid())]);
    Cosmos::BitMask oldRsrcLSB(chngMask -> newPowerModeLSB()); // Save a copy of the previous modes
    Cosmos::BitMask oldRsrcMSB(chngMask -> newPowerModeMSB());
    switch (PowerMode) {
        case GX::HighVoltage: { // Setting HV mode (a "01" in a bit location means HV mode)
          chngMask -> newPowerModeMSB() -= rsrcsMask; 
          chngMask -> newPowerModeLSB() |= rsrcsMask;
          break;
        }
        case GX::FastEdge: { // Setting FE mode (a "10" in a bit location means FE mode)
          chngMask -> newPowerModeMSB() |= rsrcsMask; 
          chngMask -> newPowerModeLSB() -= rsrcsMask; 
          break;
        }
        default: { // Setting HS mode (a "00" in a bit location means HS mode)
          chngMask -> newPowerModeMSB() -= rsrcsMask;
          chngMask -> newPowerModeLSB() -= rsrcsMask; 
          break;
        }
        //case: { // Leave "11" open for potential future mode
        //  chngMask -> newPowerModeMSB() |= rsrcsMask; 
        //  chngMask -> newPowerModeLSB() |= rsrcsMask; 
        //}
    }

    oldRsrcMSB ^= chngMask -> newPowerModeMSB(); // Get set of bits that changed this time
    oldRsrcLSB ^= chngMask -> newPowerModeLSB();
    chngMask -> PowerModeChange() |= (oldRsrcMSB | oldRsrcLSB);
  }
}

// Get or restore the set of masks. Used as recovery if the user specifies an illegal mode to restore back
void GXModesCache::getSetMasks(BitMaskPair& PowerMask, BitMaskPair& LevelsMask, bool setMask)
{
  for (Core::SegmentRsrcIter segIter(_rsrc);!segIter.atEnd();++segIter) { // Iterate (by segment)
    Cosmos::BitMask rsrcsMask;
    (*segIter).constructMask(rsrcsMask, false);
    ChangeMasks *chngMask(_ChangeMasksMap[((*segIter).getRegisterBus().getUid())]); // Get resource mask for this segment

    if (setMask) { // Setting (restoring)
      Cosmos::BitMask oldRsrcMSB(chngMask -> newPowerModeMSB()); // Save a copy of the previous modes
      Cosmos::BitMask oldRsrcLSB(chngMask -> newPowerModeLSB()); // Save a copy of the previous modes
      chngMask -> newPowerModeMSB() = PowerMask.first & rsrcsMask; // Just mask off resource for only our segment
      chngMask -> newPowerModeLSB() = PowerMask.second & rsrcsMask; // Just mask off resource for only our segment
      chngMask -> PowerLevelsMSB() = LevelsMask.first & rsrcsMask;
      chngMask -> PowerLevelsLSB() = LevelsMask.second & rsrcsMask;
      oldRsrcMSB ^= chngMask -> newPowerModeMSB(); // Get set of bits that changed this time
      oldRsrcLSB ^= chngMask -> newPowerModeLSB(); // Get set of bits that changed this time
      chngMask -> PowerModeChange() |= (oldRsrcMSB | oldRsrcLSB);
    }
    else {
      PowerMask.first -= rsrcsMask; // Clear out resources from our segment first
      PowerMask.second -= rsrcsMask; 
      LevelsMask.first -= rsrcsMask;
      LevelsMask.second -= rsrcsMask;
      PowerMask.first |= chngMask -> newPowerModeMSB(); // Or them into final result.
      PowerMask.second |= chngMask -> newPowerModeLSB(); 
      LevelsMask.first |= chngMask -> PowerLevelsMSB();
      LevelsMask.second |= chngMask -> PowerLevelsLSB();
    }
  }
}

//-----------------------------------------------------------------------------
// This is called by the runtime driver when the user programs the levels. This is used to cache the VIH and VIL levels
// values because the timing placement calibration is swing based, that is, the difference between high and low swing
// affects the calibration factors
//  
void GXModesCache::setLevelValue(const Core::Resource &rsrc, GX1CalApplicator::GX1_CAL_VAL_TYPE valType, double value, bool updateCalApplicator)
{
  for (Core::SegmentRsrcIter segIter(rsrc);!segIter.atEnd();++segIter) { // Iterate (by segment)
    Cosmos::BitMask rsrcsMask;
    (*segIter).constructMask(rsrcsMask, false);
    if (updateCalApplicator) {
      // Obtain the cal map for this segment and call the update levels
      _calApplicatorMap[((*segIter).getRegisterBus().getUid())] -> setLevelValue(*segIter, valType, value);
    }
    _ChangeMasksMap[((*segIter).getRegisterBus().getUid())] -> LevelsChange() |= rsrcsMask;
  }
}

//-----------------------------------------------------------------------------
// This is called by the runtime driver when the fixture cal runs. This is used to cache the fixture lengths for the timing calibration
//  
void GXModesCache::setFixtureCalValue(const Core::ResourceItem &rsrcItem, double value)
{
  // Obtain the cal map for this segment and call the fixture cal
  _calApplicatorMap[(rsrcItem.getRegisterBus().getUid())] -> setFixtureCalValue(rsrcItem, value);
  _ChangeMasksMap[(rsrcItem.getRegisterBus().getUid())] -> LevelsChange() |= rsrcItem.getMask(); // Record that there was a change so we can reload cal factors later
}

//-----------------------------------------------------------------------------
// This is called by the runtime driver when the user programs the levels. The mode represents what range (HV, HS, or FE) is programmed based on the value
// Flags are set to indicate (per resource) what mode each resource is in.
// Flags are also set to indicate a change was made.
//  
void GXModesCache::setLevelsModeChange(const Core::Resource &rsrc, const GX::GX_PowerModes &PowerMode)
{
  for (Core::SegmentRsrcIter segIter(rsrc);!segIter.atEnd();++segIter) {
    Cosmos::BitMask rsrcsMask;
    (*segIter).constructMask(rsrcsMask, false);
    ChangeMasks *chngMask(_ChangeMasksMap[((*segIter).getRegisterBus().getUid())]);
    switch (PowerMode) {
        case GX::HighSpeed: {
            chngMask -> PowerLevelsMSB() -= rsrcsMask; 
            chngMask -> PowerLevelsLSB() -= rsrcsMask; 
            break;
        }
        case GX::HighVoltage: {
            chngMask -> PowerLevelsMSB() -= rsrcsMask; 
            chngMask -> PowerLevelsLSB() |= rsrcsMask; 
            break;
        }
        case GX::FastEdge: {
            chngMask -> PowerLevelsMSB() |= rsrcsMask; 
            chngMask -> PowerLevelsLSB() -= rsrcsMask; 
            break;
        }
        //default: {
        //    chngMask -> PowerLevelsMSB() |= rsrcsMask; 
        //    chngMask -> PowerLevelsLSB() |= rsrcsMask; 
        //}
    }
    chngMask -> PowerModeChange() -= rsrcsMask; // record that levels were set AFTER mode change for extended validation
  }
}

//-----------------------------------------------------------------------------
// This is called by the runtime driver for extended validation to make sure that levels were set after any mode changes
// Returns true, indicates all resources mode were updated with levels changes following them
//         false, if one or more resources mode got changes and level have not been updated for them
// Returns list of resources having missing levels after their modes change in "faultList".
//  
bool GXModesCache::checkLevelsModeChangeOK(const Core::Resource &rsrc, ConstResourceItemList &faultList)
{
  faultList.clear();
  for (Core::SegmentRsrcIter segIter(rsrc); !segIter.atEnd(); ++segIter) {
    ChangeMasks *chngMask(_ChangeMasksMap[((*segIter).getRegisterBus().getUid())]);
    if (chngMask -> PowerModeChange().any()) {  // Check any bits that are still set in levels mode change
      Cosmos::BitMask tmpMask(chngMask -> PowerModeChange()); // Make a copy of the current PowerModeChange state
      tmpMask &= rsrc.getSiteRsrcs();
      if (!tmpMask.empty()) { // Mismatch in some channels.
        for (Core::RsrcItemIter itemIter(*segIter);!itemIter.atEnd();++itemIter) {
          if ((*itemIter).hasIntersect(tmpMask)) {
            faultList.push_back(&itemIter.getResourceItem()); // Return list of ResourceItems that are wrong.
          }
        }
      }
    }
  }
  return faultList.empty();
}

//-----------------------------------------------------------------------------
// This is called by the runtime driver to test if all the resources are in a specfied condition
bool GXModesCache::checkModeSetToAll(const Core::Resource &rsrc, const GX::GX_PowerModes& val) const
{
  for (Core::SegmentRsrcIter segIter(rsrc); !segIter.atEnd(); ++segIter) {
    ChangeMasks *chngMask(((GXModesCache *)this) -> _ChangeMasksMap[((*segIter).getRegisterBus().getUid())]);
    Cosmos::BitMask rsrcsMask;
    (*segIter).constructMask(rsrcsMask, false);

        switch (val) {
            case GX::HighSpeed: { // "00"
                if (((chngMask -> newPowerModeMSB() | chngMask -> newPowerModeLSB()) & rsrcsMask).any())
                    return false;
                break;
            }
            case GX::HighVoltage: { // "01"
                if ((chngMask -> newPowerModeMSB() & rsrcsMask).any() || !chngMask -> newPowerModeLSB().isInclusive(rsrcsMask))
                    return false;
                break;
            }
            case GX::FastEdge: { // "10"
                if ((!chngMask -> newPowerModeMSB().isInclusive(rsrcsMask)) || (chngMask -> newPowerModeLSB() & rsrcsMask).any())
                    return false;
                break;
            }
            //case: { // "11"
            //    if (!(chngMask -> newPowerModeMSB().isInclusive(rsrcsMask) && chngMask -> newPowerModeLSB().isInclusive(rsrcsMask)))
            //        return false;
            //    break;
            //}
        }
  }
  return true;
}

//-----------------------------------------------------------------------------
// This is called by the runtime driver to make sure that modes are exclusive between set mode and actual level swings
//  
bool GXModesCache::checkLevelsModeOK(const Core::Resource &rsrc, ConstResourceItemList &faultList)
{
  faultList.clear();
  for (Core::SegmentRsrcIter segIter(rsrc);!segIter.atEnd();++segIter) {
    ChangeMasks *chngMask(_ChangeMasksMap[((*segIter).getRegisterBus().getUid())]);

    // If level is HV, mode has to be HV 
    Cosmos::BitMask faultMask(chngMask -> PowerLevelsLSB());
    faultMask -= chngMask -> newPowerModeLSB();
    // IF WE ADD A FOURTH MODE TO BE REPRESENTED BY A "11"....
    // faultMask -= (chngMask -> newPowerModeLSB() ^ chngMask -> newPowerModeMSB()) & chngMask -> newPowerModeLSB;

    // If level is HS, mode has to be HV or HS (not FE)
    Cosmos::BitMask tmpMask(chngMask -> newPowerModeMSB());
    tmpMask -= (chngMask -> PowerLevelsLSB() | chngMask -> PowerLevelsMSB());

    faultMask |= tmpMask;
    faultMask &= rsrc.getSiteRsrcs();
    if (!faultMask.empty()) { // Mismatch in some channels.
      for (Core::RsrcItemIter itemIter(*segIter);!itemIter.atEnd();++itemIter)
        if ((*itemIter).hasIntersect(faultMask))
          faultList.push_back(&itemIter.getResourceItem()); // Return list of ResourceItems that are wrong.
    }
  }
  return (faultList.size() == 0);
}

//-----------------------------------------------------------------------------
// This is called by the runtime driver to make sure that modes are exclusive between set mode and actual level swings
//  
bool GXModesCache::levelsModeOK(ConstResourceItemList &faultList)
{
    return checkLevelsModeOK(_rsrc, faultList);
}

//-----------------------------------------------------------------------------
// This is called by the cal diags rebuild the internal cal tables, or load defaults if loadDefaults is true
//  
void GXModesCache::DCV_Update(Core::HWContext &hwc, GX1CalApplicator::GX1_CAL_DCV_MODES dcvMode, bool loadDefaults)
{
  const Core::Resource &rsrc(hwc.getResource());
  for (Core::SlotRsrcIter slotIter(rsrc);!slotIter.atEnd();++slotIter) { // The assumption is that the context contains all resources for GX instruments
    if (loadDefaults) {
      for (Core::SegmentRsrcIter segIter(*slotIter);!segIter.atEnd();++segIter) {
        ChangeMasks *chngMask(_ChangeMasksMap[((*segIter).getRegisterBus().getUid())]);
        Core::HWContext::ResourcePusher pushit(hwc, *segIter);
        _calApplicatorMap[((*segIter).getRegisterBus().getUid())] -> loadCalData(hwc, dcvMode, chngMask -> newPowerModeMSB(), chngMask -> newPowerModeLSB());
        chngMask -> oldPowerModeMSB() = chngMask -> newPowerModeMSB(); // Save a copy of the current state
        chngMask -> oldPowerModeLSB() = chngMask -> newPowerModeLSB(); // Save a copy of the current state
      }
    }
    else {
      const Core::InstrumentInfo &info((*slotIter).getInstrInfo());
      GX1BoardBaseCalData *calData(dynamic_cast<GX1BoardBaseCalData*>(Core::InstrCal::findCalTable(info.getSlotId())));
      if (!calData)
        COSMOS_THROW(Cosmos::RuntimeError, "GX1BoardBaseCalData::reference() error", 
                     ("Instrument cal has not been initialized: "+info.getName()));
      for (Core::SegmentRsrcIter segIter(*slotIter);!segIter.atEnd();++segIter) {
        ChangeMasks *chngMask(_ChangeMasksMap[((*segIter).getRegisterBus().getUid())]);
        // Obtain the cal map for this segment and call the update function
        Core::HWContext::ResourcePusher pushit(hwc, *segIter);
        _calApplicatorMap[((*segIter).getRegisterBus().getUid())] -> loadCalData(hwc, *calData, dcvMode, chngMask -> newPowerModeMSB(), chngMask -> newPowerModeLSB());
        chngMask -> oldPowerModeMSB() = chngMask -> newPowerModeMSB(); // Save a copy of the current state
        chngMask -> oldPowerModeLSB() = chngMask -> newPowerModeLSB(); // Save a copy of the current state
      }
    }
  }
}

//-----------------------------------------------------------------------------
// This is called by the runtime driver startup to build the internal cal tables
//  
void GXModesCache::initialize(Core::HWContext &hwc, const Core::Resource &rsrc)
{
  for (Core::SlotRsrcIter slotIter(rsrc);!slotIter.atEnd();++slotIter) { // The assumption is that the context contains all resources for GX instruments
    const Core::InstrumentInfo &info((*slotIter).getInstrInfo());
    GX1BoardBaseCalData *calData(dynamic_cast<GX1BoardBaseCalData*>(Core::InstrCal::findCalTable(info.getSlotId())));
    if (!calData)
      COSMOS_THROW(Cosmos::RuntimeError, "GX1BoardBaseCalData::reference() error", 
                   ("Instrument cal has not been initialized: "+info.getName()));
    for (Core::SegmentRsrcIter segIter(*slotIter);!segIter.atEnd();++segIter) { // The assumption is that the context contains all resources for GX instruments
      Core::HWContext::ResourcePusher pushit(hwc, *segIter);
      GX1CalApplicator *calAppl(new GX1CalApplicator(hwc, (*segIter).getRegisterBus().getUid(), *calData)); // Create a  new cal applicator for each segment and insert into an indexed map
      _calApplicatorMap.insert(std::pair<int, GX1CalApplicator*> ((*segIter).getRegisterBus().getUid(), calAppl)); // Use the registerbus Uid for uniqueness
      ChangeMasks *chngMask(new ChangeMasks()); // Create a  new cal applicator for each segment and insert into an indexed map
      _ChangeMasksMap.insert(std::pair<int, ChangeMasks*> ((*segIter).getRegisterBus().getUid(), chngMask)); // Use the registerbus Uid for uniqueness
    }
  }
}

//-----------------------------------------------------------------------------
// This is called by the runtime driver to resolve the changes needed to the calibration factors based on the accumulated modes
//  
void GXModesCache::resolveChanges(Core::HWContext &hwc)
{
  for (Core::SegmentRsrcIter segIter(_rsrc);!segIter.atEnd();++segIter) { // Iterate (by segment)
    ChangeMasks *chngMask(_ChangeMasksMap[((*segIter).getRegisterBus().getUid())]);
    Cosmos::BitMask changeSetMSB((chngMask -> oldPowerModeMSB()) ^ (chngMask -> newPowerModeMSB()));
    Cosmos::BitMask changeSetLSB((chngMask -> oldPowerModeLSB()) ^ (chngMask -> newPowerModeLSB()));
    Cosmos::BitMask changeSet = changeSetMSB | changeSetLSB | chngMask -> LevelsChange();
    if (!(*segIter).hasIntersect(changeSet)) // Skip segments that have had no changes
      continue;
    Core::HWContext::ResourcePusher pushit(hwc, *segIter); // Set the resources for this segment into the context
    // Obtain the cal map for this segment and call the update function
    _calApplicatorMap[((*segIter).getRegisterBus().getUid())] -> PowerModeUpdate(hwc, changeSet, 
         chngMask -> newPowerModeMSB(), 
         chngMask -> newPowerModeLSB(), 
         GX1CalApplicator::GX1_CAL_DRV_NORMAL_ONLY,
         GX1CalApplicator::GX1_CAL_IOE_NONE);
    chngMask -> oldPowerModeMSB() = chngMask -> newPowerModeMSB(); // Save a copy of the current state
    chngMask -> oldPowerModeLSB() = chngMask -> newPowerModeLSB(); // Save a copy of the current state
    chngMask -> LevelsChange().clear(); // Clear out levels change indication
  }
}

// ---------------------------------------------------------------------------

class UidFocusCalTimingBee : public LTXC::Cosmos::FutureData {
public:
    enum FocusCalTask {
        GEN_FOCUS_CAL,
        EXEC_FOCUS_CAL
    };
    UidFocusCalTimingBee(const FocusCalTask task, const int calId, const Core::Resource &res, GX1CalApplicator *ptr);
    virtual void UserCode();
    void CheckForErrors();
private:
    const FocusCalTask Task;
    const int CalId;
    const Core::Resource &Res;
    GX1CalApplicator *GX1CalApplicatorPtr;
    Core::HWContext& _parContext;  // Parent thread hw context reference (Note: Only use its address/reference in sub-thread. Do NOT use its content, as they could change and are not thread-safe for accessing)
    Cosmos::BitMask _sites;        // Sites to run with under thread context (assigned during constructor and used to validate during UserCode)

    ~UidFocusCalTimingBee();                                       // Only deletable by base class destroy method
    UidFocusCalTimingBee(const UidFocusCalTimingBee&);            // Disable
    UidFocusCalTimingBee &operator=(const UidFocusCalTimingBee&); // Disable
};

// ---------------------------------------------------------------------------

UidFocusCalTimingBee::
UidFocusCalTimingBee(const FocusCalTask task, const int calId, const Core::Resource &res, GX1CalApplicator *ptr) :
    FutureData(),
    Task(task),
    CalId(calId),
    Res(res),
    GX1CalApplicatorPtr(ptr),
    _parContext(Core::HWContext::getCurrentThreadHWContext()),
    _sites(_parContext.getSites())
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------

UidFocusCalTimingBee::
~UidFocusCalTimingBee()
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------

void UidFocusCalTimingBee::
UserCode()
{
    if (GX1CalApplicatorPtr) {
        Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
        bool runningInParent(&hwc == &_parContext);
        if (!runningInParent) { // If current UserCode is NOT running in parent thread, make sure current thread sites are in-sync with parent thread sites (cached during constructor).
            hwc.usDelay().clear();              // Clear any remnants from threads delay.
            if (_sites != hwc.getSites())
                Core::ResourceManager::Reference().setCurrThreadSiteMask(_sites);
        }
        Core::HWContext::ResourcePusher pushit(hwc, Res);
        if (Task == GEN_FOCUS_CAL) {
            GX1CalApplicatorPtr -> GenCalibrateTiming(hwc, CalId, true);
        }
        else if (Task == EXEC_FOCUS_CAL) {
            GX1CalApplicatorPtr -> ExecCalibrateTiming(hwc, CalId);
        }
    }
}

// ---------------------------------------------------------------------------

void UidFocusCalTimingBee::
CheckForErrors()
{
    if (hasException()) {
        if (getBaseException() != NULL)
            UTL_ReportError(UTL_ERR_INTERNAL, getBaseException() -> what());
        else if (!getStdExceptionString().empty())
            UTL_ReportError(UTL_ERR_INTERNAL, getStdExceptionString().c_str());
        else 
            UTL_ReportError(UTL_ERR_INTERNAL, "Encountered an unknown exception in GX Calibrate Timing");
    }
}

// ---------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// This is called by the DIGITAL.CalibrateTiming() driver.
// Only resources passed on hwc context are affected.
//-----------------------------------------------------------------------------
void GXModesCache::GenCalibrateTiming(Core::HWContext& hwc, int calId)
{
    static int serial_gx1_gen_cal = -1;
    if (serial_gx1_gen_cal < 0) {
        std::string serial_gx1_gen_cal_env = Cosmos::EnvAccess::getStr("SERIAL_GX1_GEN_CAL");
        serial_gx1_gen_cal = (!serial_gx1_gen_cal_env.empty()) ? 1 : 0;
    }

    // Enable all the loaded sites, to ensure timing calibration is generated on all resources
    LTXC::Core::SiteHelper setLoadedSites(LTXC::Core::ResourceManager::Reference().getLoadedSites());

    const std::map<int, LTXC::Core::Resource> &all_gx_by_uid = GX::ResAllocatorManager::GetAllGXResourceByUid();
    Cosmos::ManagedObjectVector<UidFocusCalTimingBee> thread_objs;
    // Iterate (by segment) for resources passed on the hwc context
    for (Core::SegmentRsrcIter segIter(hwc.getResource()); !segIter.atEnd(); ++segIter) {
        int uid = (*segIter).getRegisterBus().getUid();
        std::map<int, LTXC::Core::Resource>::const_iterator uidResItr = all_gx_by_uid.find(uid);
        GX1CalApplicatorMap::iterator uidCalAplItr = _calApplicatorMap.find(uid);
        if ((uidResItr != all_gx_by_uid.end()) && (uidCalAplItr != _calApplicatorMap.end())) {
            UidFocusCalTimingBee *ptr = new UidFocusCalTimingBee(UidFocusCalTimingBee::GEN_FOCUS_CAL, calId, uidResItr -> second, uidCalAplItr -> second);
            thread_objs.push_back(ptr);
            if (serial_gx1_gen_cal == 1) {
                ptr -> UserCode();
            }
            else {
                ptr -> triggerExecution();
            }
        }
    }
    if (serial_gx1_gen_cal == 0) {
        Cosmos::MicroSecDelay timeOut(1000000000);
        int ii;
        for (ii = 0; ii < thread_objs.size(); ++ii)
            thread_objs[ii] -> waitForDone(timeOut);
        for (ii = 0; ii < thread_objs.size(); ++ii)
            thread_objs[ii] -> CheckForErrors();
    }
}

//-----------------------------------------------------------------------------
// This is called by the gx_UpdateCalIdTiming() MCL callback from GX_ResourceAllocator driver.
// Only segments of the resources passed on hwc context are affected.
//-----------------------------------------------------------------------------
void GXModesCache::ExecCalibrateTiming(Core::HWContext& hwc, int calId)
{
    static int serial_gx1_exec_cal = -1;
    if (serial_gx1_exec_cal < 0) {
        std::string serial_gx1_exec_cal_env = Cosmos::EnvAccess::getStr("SERIAL_GX1_EXEC_CAL");
        serial_gx1_exec_cal = (!serial_gx1_exec_cal_env.empty()) ? 1 : 0;
    }
    bool calIdGenCal = false, calIdExecCal = false;
    // Iterate (by segment) for resources passed on the hwc context
    for (Core::SegmentRsrcIter segIter(hwc.getResource()); !segIter.atEnd(); ++segIter) {
        // Obtain the cal map for this segment and call CheckCalibrateTiming() to identify what is needed
        bool genCal = false, execCal = false;
        _calApplicatorMap[((*segIter).getRegisterBus().getUid())] -> CheckCalibrateTiming(hwc, calId, genCal, execCal);
        calIdGenCal |= genCal;
        calIdExecCal |= execCal;
    }

    // If any Cal Applicator needs generation of calibration values, call it
    if (calIdGenCal) {
        GenCalibrateTiming(hwc, calId);
    }
    if (calIdExecCal) {
        const std::map<int, LTXC::Core::Resource> &all_gx_by_uid = GX::ResAllocatorManager::GetAllGXResourceByUid();
        Cosmos::ManagedObjectVector<UidFocusCalTimingBee> thread_objs;
        // Iterate (by segment) for resources passed on the hwc context
        for (Core::SegmentRsrcIter segIter(hwc.getResource()); !segIter.atEnd(); ++segIter) {
            int uid = (*segIter).getRegisterBus().getUid();
            std::map<int, LTXC::Core::Resource>::const_iterator uidResItr = all_gx_by_uid.find(uid);
            GX1CalApplicatorMap::iterator uidCalAplItr = _calApplicatorMap.find(uid);
            if ((uidResItr != all_gx_by_uid.end()) && (uidCalAplItr != _calApplicatorMap.end())) {
                UidFocusCalTimingBee *ptr = new UidFocusCalTimingBee(UidFocusCalTimingBee::EXEC_FOCUS_CAL, calId, uidResItr -> second, uidCalAplItr -> second);
                thread_objs.push_back(ptr);
                if (serial_gx1_exec_cal == 1) {
                    ptr -> UserCode();
                }
                else {
                    ptr -> triggerExecution();
                }
            }
        }
        if (serial_gx1_exec_cal == 0) {
            Cosmos::MicroSecDelay timeOut(1000000000);
            int ii;
            for (ii = 0; ii < thread_objs.size(); ++ii)
                thread_objs[ii] -> waitForDone(timeOut);
            for (ii = 0; ii < thread_objs.size(); ++ii)
                thread_objs[ii] -> CheckForErrors();
        }
    }
}

// ---------------------------------------------------------------------------
