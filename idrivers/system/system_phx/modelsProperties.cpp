///////////////////////////////////////////////////////
// Models properties for SYSTEM driver on Phoenix
///////////////////////////////////////////////////////

// .h is intentionally a non self contained (see comment in .h)
// and requires prior necessary inclusions.
#include "utl_support/UTLDMDHelpers.h" // including UnisonDriver.h
#include "modelsProperties.h"
#include "support_lib/gx_digital/waveform_compile/GX_ResourceAllocator.h"
#include "support_lib/pd_digital/waveform_compile/PD_ResourceAllocator.h"
#include "support_lib/mp_digital/waveform_compiler_support/MP_ResourceAllocator.h"
#include "support_lib/hsi_digital/waveform_compile/HSI_WFCompiler.h"
#include "support_lib/phx_digital/phx_global_digital.h"
// lc-comp/core
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/manager/TesterBusIf.h"
// dmd/system/include
#include "utl_support/UODResMapInterface.h"
// objects/include
#include "UTL_ModelInterface.h"
// source/include
#include "UTL_CosmosExceptions.h"
#ifndef XS_SYSTEM_SUPPORT_H
#include "xs/XS_SystemSupport.h"
#endif
#include "UTLSyncReference.h"

using namespace LTXC;

bool isDMDRsrcMgrInitialized = false; // used in system_phx.cpp via extern

namespace {
  bool isAdapterboardChanged = false;
  Sites lastActiveSites;
}

void UTL_PHXSyncActiveSites()
{
  Core::TesterBus::InstrumentTable const &itable = Core::TesterBus::InstrumentTable::getInstrumentTable();
  bool isAnyBoardD(itable.getLabeledSlots("DMD").any());
  //bool isAnyBoardP(itable.getLabeledSlots("PHX").any());
  bool isAnyBoardX(itable.getLabeledSlots("Xseries").any());
//std::cout << "UTL_PHXSyncActiveSites PHX" << isAnyBoardD << isAnyBoardP << isAnyBoardX << std::endl;

  if (isAnyBoardD) {
    // if any adapted DMD boards on system
    if (isDMDRsrcMgrInitialized &&
        (isAdapterboardChanged || lastActiveSites != ActiveSites)) {
      isAdapterboardChanged = false;
      lastActiveSites = ActiveSites;

      // Do not store anything in static as sites may change with adapter boards
      UTL_DMDSites dmdSites(false); // no restore of current active sites state
      int nsites;
      SITE const *sites = UTL_SiteInfo::GetLoadedSites(nsites);
      UTL_DMDSites::clearUnisonToDmdSiteMap();
      for (int idx(0); idx < nsites; ++idx) {
        if (ActiveSites.IsSiteEnabled(sites[idx])) {
          dmdSites.setSiteBit(idx); // DMD sites are consecutive. unison sites do not have to.
          UTL_DMDSites::addUnisonToDmdMapEntry(sites[idx], idx);
        }
      }

      // there will never be sites per thread, thus this single idriver will always handle all loaded sites
      dmdSites.apply(nsites);
    }
  }
  if (isAnyBoardX) {
    XS_SystemSupport::UpdateActiveSites ();
  } // if (isAnyBoardX)
}

SYS_PR_ADAPTERBOARD_PHX::~SYS_PR_ADAPTERBOARD_PHX()
{
  // if any adapted DMD boards on system
	Core::TesterBus::InstrumentTable const &itable = Core::TesterBus::InstrumentTable::getInstrumentTable();
	bool isAnyBoardD(itable.getLabeledSlots("DMD").any());
	if (isAnyBoardD)
		UODResMapInterface::Instance()->clear();
}

bool SYS_PR_ADAPTERBOARD_PHX::CheckForDiamondResources(utl_IPinML const &pins) const
{
  // TODO rework for efficiency using testerbus cpid resource group (bitmask intersect)
  // if any adapted DMD boards on system
  Core::TesterBus::InstrumentTable const &itable = Core::TesterBus::InstrumentTable::getInstrumentTable();
  bool isAnyBoardD(itable.getLabeledSlots("DMD").any());
  if (isAnyBoardD) {
    UTL_RESOURCE_MANAGER *rsrcMgr = UTL_RESOURCE_MANAGER::instance();
    int HWTypes[32]; // Diamond has just a few types so this is overkill
    int NHWTypes = -1;
    HWTypes[++NHWTypes] = rsrcMgr->GetHardwareType(UTL_DMD_HWTYPE_DD1096_32);
    HWTypes[++NHWTypes] = rsrcMgr->GetHardwareType(UTL_DMD_HWTYPE_DD1096_64);
    HWTypes[++NHWTypes] = rsrcMgr->GetHardwareType(UTL_DMD_HWTYPE_DIBUCBIT);
    HWTypes[++NHWTypes] = rsrcMgr->GetHardwareType(UTL_DMD_HWTYPE_DIBUP5V);
    HWTypes[++NHWTypes] = rsrcMgr->GetHardwareType(UTL_DMD_HWTYPE_DIBUN5V);
    HWTypes[++NHWTypes] = rsrcMgr->GetHardwareType(UTL_DMD_HWTYPE_DIBUR5V);
    HWTypes[++NHWTypes] = rsrcMgr->GetHardwareType(UTL_DMD_HWTYPE_DIBUP12V);
    HWTypes[++NHWTypes] = rsrcMgr->GetHardwareType(UTL_DMD_HWTYPE_DIBUF24V);
    HWTypes[++NHWTypes] = rsrcMgr->GetHardwareType(UTL_DMD_HWTYPE_DIBUI2C);
    HWTypes[++NHWTypes] = rsrcMgr->GetHardwareType(UTL_DMD_HWTYPE_DIBUSPI);
    HWTypes[++NHWTypes] = rsrcMgr->GetHardwareType(UTL_DMD_HWTYPE_DIBUCAL);
    HWTypes[++NHWTypes] = rsrcMgr->GetHardwareType(UTL_DMD_HWTYPE_DPS16);
    HWTypes[++NHWTypes] = rsrcMgr->GetHardwareType(UTL_DMD_HWTYPE_HDVI);
    HWTypes[++NHWTypes] = rsrcMgr->GetHardwareType(UTL_DMD_HWTYPE_AWGMW);
    HWTypes[++NHWTypes] = rsrcMgr->GetHardwareType(UTL_DMD_HWTYPE_DIGMW);
    HWTypes[++NHWTypes] = rsrcMgr->GetHardwareType(UTL_DMD_HWTYPE_VIS16);
    HWTypes[++NHWTypes] = rsrcMgr->GetHardwareType(UTL_DMD_HWTYPE_VI1);

    // If any of the adapterboard pins have Diamond resources then we should load the Diamond pin map
    for (utl_IPinMLIter itr(pins.Begin()); !itr.End(); ++itr)
      for (int idx(0); idx <= NHWTypes; ++idx)
        if ((*itr).GetHardwareType() == HWTypes[idx])
          return true;
  }
  return false;
}

void SYS_PR_ADAPTERBOARD_PHX::Write(const UTL_GENERIC_STRUCT &value)
{
  UTLResMapStruct &resMapStruct(static_cast<UTLResMapStruct &>(const_cast<UTL_GENERIC_STRUCT &>(value)));
  utl_IPinML pinML = resMapStruct.Pins;
  GlobalPhxDigital::instance() -> ReportProgramPins(pinML);
  //const std::string&  adaptName = value.AdapterName;
  //Adapterboard adapt(adaptName);
  // if any adapted DMD boards on system
  Core::TesterBus::InstrumentTable const &itable = Core::TesterBus::InstrumentTable::getInstrumentTable();
  bool isAnyBoardD(itable.getLabeledSlots("DMD").any());
  if (isAnyBoardD) {
    if (CheckForDiamondResources(pinML)) {
      UODResMapInterface *resMapIF = UODResMapInterface::Instance();
      resMapIF->LoadDiamondResource(pinML/*, adapt*/);
      isDMDRsrcMgrInitialized = true;
      isAdapterboardChanged = true;
      UTL_PHXSyncActiveSites(); // need to setup active sites based off possible change to loaded sites
    }
    else
      isDMDRsrcMgrInitialized = false;
  }
  bool isAnyBoardX(itable.getLabeledSlots("Xseries").any());
  if (isAnyBoardX) {
    XS_SystemSupport::UpdatePinMap (pinML);
  } // if (isAnyBoardX)
  Core::Resource all_mp1("MP1");
  if (all_mp1.any())
    LTXC::MP::RsrcAllocManager::Instance() -> UpdatePgidToSignalId();
  Core::Resource all_gx1("GX1");
  Core::Resource all_gx1_256("GX1_256");
  if (all_gx1.any() || all_gx1_256.any())
    GX::ResAllocatorManager::instance() -> UpdatePgidToSignalId();
  Core::Resource all_pd3x("PD3x");
  if (all_pd3x.any())
    PD::ResAllocatorManager::instance() -> UpdatePgidToSignalId();

  Core::Resource all_hsi2x_tx("HSI2x_TX");
  if (all_hsi2x_tx.any())
    LTXC::HSI::WFCompilerManager::Instance () -> UpdatePgidToSignalId();
}

void SYS_PR_SITE_CHANGE_PHX::Write(IntS const &value)
{
  Core::TesterBus::InstrumentTable const &itable = Core::TesterBus::InstrumentTable::getInstrumentTable();
  bool isAnyBoardX(itable.getLabeledSlots("Xseries").any());
  switch(value) {
  case UTL_SELECTED_SITE_CHANGE: // this will get called at start of test
  case UTL_ACTIVE_SITE_CHANGE:
    UTL_PHXSyncActiveSites();
    break;
  case UTL_LOADED_SITE_CHANGE:   // Adapterboard load must be before LoadedSites load so it's handled there
    if (isAnyBoardX) {
      XS_SystemSupport::UpdateLoadedSites ();
    }
  case UTL_ENABLED_SITE_CHANGE:  // don't care about this, just about active sites
  case UTL_SUSPEND_SITE_CHANGE:
  default:
    break;
  }
}

bool SYS_PR_SYNC_MODEL_TASK_PHX::Validate(UTL_GENERIC_STRUCT const& value) const
{
    UTL_SR_TASK_STRUCT& st(static_cast<UTL_SR_TASK_STRUCT&>(const_cast<UTL_GENERIC_STRUCT&>(value)));
    // perform DMDx specific validation of the sync table
    int syncRefId = st.ObjId1;
    UTLSyncReferenceSupport syncAccess(syncRefId);
    UTL_RESOURCE_MANAGER *pRM = UTL_RESOURCE_MANAGER::instance();
    if (!pRM)
        return false; // Error

    bool isPass(true);

    if (st.Task == UTL_SR_SYNCREF_EXECPREP)
    {
        isPass = SysSyncReference::ValidateSyncTable(syncRefId);
        //
        // validate all rows in the sync table
        for (int row(0), nRows(syncAccess.GetNumSyncRefRows()); row < nRows; ++row)
        {
            if (syncAccess.GetSyncType(row) == UTLSyncReferenceSupport::NoConnectType)
                continue;
            PinML destPins = syncAccess.GetDestinationPins(row);

            // validate that there are valid destination pins
            if (!destPins.Valid())
            {
                UTL_ReportError(UTL_ERR_GENERIC_WARNING,
                                "Invalid Destination Pins", destPins, NO_SITES,
                                "SyncTable", syncAccess.GetSyncTableName(),
                                "SyncRef", syncAccess.GetSyncRefName(row),
                                __FILE__, __LINE__);
                isPass = false;
            }
            else
            {
                // Check SYSTRIGIN to SYSTRIGOUT
                utl_IPinML pinIPinML(UTL_GetInternalPinML(destPins));
                pinIPinML.DisableInvalidPins();
                int numPins = pinIPinML.GetNumPins();
                bool foundDigitalPin = false;

                // validate that the global flag is not enabled
                if (syncAccess.GetGlobalFlag(row))
                {
                    UTL_ReportError(UTL_ERR_GENERIC_WARNING,
                                "Unsupported Global Flag", UTL_VOID, NO_SITES,
                                "SyncTable", syncAccess.GetSyncTableName(),
                                "SyncRef", syncAccess.GetSyncRefName(row),
                                "GlobalFlag", BoolS(true),
                                __FILE__, __LINE__);
                    isPass = false;
                } 

                // validate that a sync group is not used
                if (syncAccess.GetGroupName(row) != " ")
                {
                    UTL_ReportError(UTL_ERR_GENERIC_WARNING,
                                "Unsupported Group ID", UTL_VOID, NO_SITES,
                                "SyncTable", syncAccess.GetSyncTableName(),
                                "SyncRef", syncAccess.GetSyncRefName(row),
                                "GroupID", syncAccess.GetGroupName(row),
                                __FILE__, __LINE__);
                    isPass = false;
                }
                // Check systrigout to systrigin
                if (syncAccess.GetSyncType(row) == UTLSyncReferenceSupport::PinSyncType)
                {
                    UTL::PinML srcPins = syncAccess.GetSourcePins(row);
        
                    if (srcPins.Valid() && destPins.Valid())
                    {
                        const Core::ResourceId &srcRsrcId (UTL_GetInternalPinML(srcPins).GetInternalTesterBusResourceId());
                        const Core::ResourceId &destRsrcId(UTL_GetInternalPinML(destPins).GetInternalTesterBusResourceId());
                        if (srcRsrcId.getMask().any() && destRsrcId.getMask().any() && 
                            Core::Resource("SYSTRIGOUT").isInclusive(srcRsrcId) && 
						Core::Resource("SYSTRIGIN").isInclusive(destRsrcId))
                        {
                            UTL_ReportError(UTL_ERR_GENERIC_WARNING,
                                        "SYSTRIGOUT to SYSTRIGIN only not allowed.", UTL_VOID, NO_SITES,
                                        "SyncTable", syncAccess.GetSyncTableName(),
                                        "SyncRef", syncAccess.GetSyncRefName(row),
                                        "GroupID", syncAccess.GetGroupName(row),
                                        __FILE__, __LINE__);
                            isPass = false;
                        }
                    }
                }
            }
        }
    }
    else if(st.Task == UTL_SR_GET_SRC_LINES)
    {
        isPass = SysSyncReference::ValidateSyncAllocation(st.SyncName, st.Pins, true);
    }
    else if(st.Task == UTL_SR_GET_DEST_LINES)
    {
        isPass = SysSyncReference::ValidateSyncAllocation(st.SyncName, st.Pins, false);
    }

    st.Result = isPass;
    return (isPass);
}

void SYS_PR_SYNC_MODEL_TASK_PHX::Write(UTL_GENERIC_STRUCT const& value)
{
    UTL_SR_TASK_STRUCT& st(static_cast<UTL_SR_TASK_STRUCT&>(const_cast<UTL_GENERIC_STRUCT&>(value)));
    try
    {
        int syncRefId = st.ObjId1;
        int loaderId = st.ObjId2;
        SysSyncReference *const syncRef(SysSyncReferenceMgr::Instance()->GetSyncReference(syncRefId));
        SysSyncReference *const curSyncRef(SysSyncReferenceMgr::Instance()->GetSyncReference(-1));
        GlobalPatternSyncResolver *const patternSyncResolver(GlobalPatternSyncResolver::Instance());
        switch (st.Task)
        {
        case UTL_SR_SYNCREF_EXECPREP:
            st.Result = (syncRef) ? syncRef->execPrep() : false;
            break;
        case UTL_SR_SYNCREF_EXECUTE:
        {
            SysSyncReferenceMgr *const syncRefMgr(SysSyncReferenceMgr::Instance());
            // switch to the requested synctable; returns false if syncRef is already active on another section
            st.Result = syncRefMgr->currentSyncReference(syncRefId >= 0 ? syncRefMgr->GetSyncReference(syncRefId) : NULL);
            break;
        }
        case UTL_SR_GET_SRC_LINES:
            st.Result = curSyncRef ? curSyncRef->getSyncLine(st.SyncName, st.Pins, st.Lines, true) : false;
            break;
        case UTL_SR_GET_DEST_LINES:
            st.Result = curSyncRef ? curSyncRef->getSyncLine(st.SyncName, st.Pins, st.Lines, false) : false;
            break;
        case UTL_SR_GET_BKP_LINES:  // -1 means get current one
            st.Result = curSyncRef ? curSyncRef->getBackplaneSyncLine(st.SyncName, st.Line) : false;
            break;
        case UTL_SR_GET_PATTERN_TRIGGER:
            st.Result = curSyncRef ? curSyncRef->getPatternTriggerAndSyncLines(st.HwTypes, st.SlotId, st.SegmentId, st.InstanceId, st.SyncLinesVal, st.SyncRefs) : false;
            break;
        case UTL_SR_GET_GDT_LINES:  // -1 means get current one
            st.Result = curSyncRef ? curSyncRef->getSyncLineForGDT(st.SyncName, st.Pins, st.Crates, st.Lines) : false;
            break;
        case UTL_SR_GET_PAT_TRIG_GDT_LINE:
            st.Result = curSyncRef ? curSyncRef->getSyncLineForPatternTriggerGDT(st.SyncName, st.Crates, st.Lines) : false;
            break;
        case UTL_SR_SUBMIT_THREAD:
            st.Result = patternSyncResolver->SubmitThreadSyncRefs(syncRefId, loaderId);
            break;
        case UTL_SR_UNSUBMIT_THREAD:
            st.Result = patternSyncResolver->UnsubmitThreadSyncRefs(loaderId);
            break;
        case UTL_SR_CHANGE_THREAD:
            st.Result = patternSyncResolver->ChangeNotifySyncRefs(loaderId);
            break;
        case UTL_SR_CONNECT_PAT:
            // check to make sure that the passed in sync ref matches the current sync ref?
            st.Result = (curSyncRef) ? curSyncRef->ConnectPatternBaseSyncRef(loaderId): false;
            break;
        case UTL_SR_DISCONNECT_PAT:
            if (curSyncRef)
                curSyncRef->DisconnectPatternBasedSyncRef();
            break;
        case UTL_SR_GLOBAL_RESOLVE:
            st.Result = patternSyncResolver->GlobalResolveSyncRefs();
            break;
        case UTL_SR_LINE_ALLOC_REPORT:
            st.Result = (syncRef) ? syncRef->LineAllocationReport() : false;
            break;
        case UTL_SR_PAT_TRIG_REPORT:
            st.Result = patternSyncResolver->PatternTriggerReport(st.OnStartSubFlowName);
            break;
        case UTL_SR_REPORT_RF_TRIGGGER_PINS:
            st.Result = curSyncRef ? curSyncRef->reportRFTriggerPins(st.SyncName,
                                                                     st.Pins,
                                                                     st.SubstitutePins,
                                                                     st.IsSource,
                                                                     st.ContextID,
                                                                     st.TransactionCount): false;
            break;
        case UTL_SR_RESOLVE_RF_TRIGGGERS:
            st.Result = curSyncRef ? curSyncRef->resolveRFTriggerPins(): false;
            break;
        case UTL_SR_REPORT_DELETED_RF_SETUP:
            if (curSyncRef)
               curSyncRef->reportDeletedRFSetup(st.ContextID);
            break;
        default:
            UTL_ReportError(UTL_ERR_INTERNAL, "SYSTEM ERROR: Invalid Sync Reference task number from object interpreters.");
            st.Result = false;
            break;
        }
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(UTL_VOID, NO_SITES,
                                 "Property", this->GetName(), "Task", IntS(st.Task))
}

void SYS_PR_PIN_FILTER_PHX::Write(IntS const &pgid)
{
  Core::TesterBus::InstrumentTable const &itable = Core::TesterBus::InstrumentTable::getInstrumentTable();
  bool isAnyBoardD(itable.getLabeledSlots("DMD").any());
  bool isAnyBoardP(itable.getLabeledSlots("PHX").any());
  bool isAnyBoardX(itable.getLabeledSlots("Xseries").any());
//std::cout << "SYS_PR_PIN_FILTER_DMD::Write PHX" << isAnyBoardD << isAnyBoardP << isAnyBoardX << std::endl;
  if (isAnyBoardD)
  {
    if (pgid < -1) // -1:invalid, >=0:valid, -2:unfilter
      UTL_DMDUnfilterPins();
    else {
      utl_IPinML const pins(UTL_GetInternalPinML(UTL_GetPinMLFromPgid(pgid)));
      UTL_DMDSetFilteredPins(pins);
    }
    }
  if (isAnyBoardX) {
    if (pgid < -1)  // -1:invalid, >=0:valid, -2:unfilter
      XS_SystemSupport::UnsetPinFilter();
    else if (pgid >= 0)
      XS_SystemSupport::SetPinFilter((int)pgid);
  } // if (isAnyBoardX)
}

void SYS_PR_MASTER_CLOCK_PHX::Write(const FloatS &clock_ticks)
{
    long double clock_freq = UTLTestProgSupport::GetActiveMasterClock();
    int64_t ticks = static_cast<int64_t>((double)clock_ticks);
    // call TesterBus to program the DMDx master clock driver
    Core::TesterBusIf().setMasterClockFreq(clock_freq, ticks);
}

void SYS_PR_MASTER_CLOCK_PHX::Read(FloatS &value)
{
    value = Core::TesterBusIf().getMasterClockFreq();
}

void SYS_PR_MASTER_TICKS_PHX::Read(FloatS &value)
{
    value = static_cast<double>(Core::TesterBusIf().getMasterClockTicks());
}

