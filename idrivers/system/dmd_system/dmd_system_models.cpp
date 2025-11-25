#include "utl_support/UTLDMDHelpers.h" // including UnisonDriver.h
#include "utl_support/UODResMapInterface.h"
#include "UTL_ModelInterface.h"
#include "dmd_system.h"
#include "dev/UTLSyncReference.h"
#include "UTL_CosmosExceptions.h"

bool DMD_ResourceManager_Initialized = false;  // used in dmd_system.cpp
static bool DMD_Adapterboard_Change = false;

static UTL_PROPERTY_DESCRIPTION GetUsageFlags(bool RD, bool WR, bool VL, bool DC, bool CO, bool WCC, bool RND)
{
    int ret = UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_LOCAL_SS;

    if (RD == false)
        ret |= UTL_PROPERTY_WITHOUT_READ;
    if (WR == false)
        ret |= UTL_PROPERTY_WITHOUT_WRITE;
    if (VL == false)
        ret |= UTL_PROPERTY_WITHOUT_VALIDATE;
    if (CO)
    {
        if ((RD != false) || (WR != false))
        {
            std::cout << "error!! with RD = " << RD << ", WR = " << WR << ", CO = " << CO << std::endl;
        }
        ret |= UTL_PROPERTY_CACHE_ONLY;
    }
    else if (DC)
        ret |= UTL_PROPERTY_WITHOUT_CACHE;
    if (WCC)
        ret |= UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS;
    if (RND)
    	UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
						"The Round property method is no longer supported.",
						NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return UTL_PROPERTY_DESCRIPTION(ret);
}

/** This is class to load diamond resource. It fills up the resMap and load it to hardware.
 The caller for this class is from /vobs/objects/models/. 
 In this class, it also provide the service to get diamond SignalID from unison Pgid.
*/
class SYS_PR_ADAPTERBOARD_DMD: public UTL_PROPERTY_STRUCT
{
public:
        SYS_PR_ADAPTERBOARD_DMD();
        virtual ~SYS_PR_ADAPTERBOARD_DMD();
        void Write(const UTL_GENERIC_STRUCT &value);

	bool CheckForDiamondResources(const utl_IPinML &pins) const;
};

SYS_PR_ADAPTERBOARD_DMD::SYS_PR_ADAPTERBOARD_DMD()
:UTL_PROPERTY_STRUCT( UTL::SYSTEM_PR_ADAPTERBOARD, // property id
        (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_LOCAL_SS)
         )            
{
}

SYS_PR_ADAPTERBOARD_DMD::~SYS_PR_ADAPTERBOARD_DMD()
{
	UODResMapInterface::Instance()->clear();
}

bool 
SYS_PR_ADAPTERBOARD_DMD::CheckForDiamondResources(const utl_IPinML &pins) const
{
    UTL_RESOURCE_MANAGER *RM = UTL_RESOURCE_MANAGER::instance();
    int HWTypes[256];				// Diamond has just a few types so this is overkill
    int NHWTypes = 0;
    HWTypes[NHWTypes++] = RM -> GetHardwareType(UTL_DMD_HWTYPE_DD1096_32);
    HWTypes[NHWTypes++] = RM -> GetHardwareType(UTL_DMD_HWTYPE_DD1096_64);
    HWTypes[NHWTypes++] = RM -> GetHardwareType(UTL_DMD_HWTYPE_DIBUCBIT);
    HWTypes[NHWTypes++] = RM -> GetHardwareType(UTL_DMD_HWTYPE_DIBUP5V);
    HWTypes[NHWTypes++] = RM -> GetHardwareType(UTL_DMD_HWTYPE_DIBUN5V);
    HWTypes[NHWTypes++] = RM -> GetHardwareType(UTL_DMD_HWTYPE_DIBUR5V);
    HWTypes[NHWTypes++] = RM -> GetHardwareType(UTL_DMD_HWTYPE_DIBUP12V);
    HWTypes[NHWTypes++] = RM -> GetHardwareType(UTL_DMD_HWTYPE_DIBUF24V);
    HWTypes[NHWTypes++] = RM -> GetHardwareType(UTL_DMD_HWTYPE_DIBUI2C);
    HWTypes[NHWTypes++] = RM -> GetHardwareType(UTL_DMD_HWTYPE_DIBUSPI);
    HWTypes[NHWTypes++] = RM -> GetHardwareType(UTL_DMD_HWTYPE_DIBUCAL);
    HWTypes[NHWTypes++] = RM -> GetHardwareType(UTL_DMD_HWTYPE_DPS16);
    HWTypes[NHWTypes++] = RM -> GetHardwareType(UTL_DMD_HWTYPE_HDVI);
    HWTypes[NHWTypes++] = RM -> GetHardwareType(UTL_DMD_HWTYPE_AWGMW);
    HWTypes[NHWTypes++] = RM -> GetHardwareType(UTL_DMD_HWTYPE_DIGMW);
    HWTypes[NHWTypes++] = RM -> GetHardwareType(UTL_DMD_HWTYPE_VIS16);
    HWTypes[NHWTypes++] = RM -> GetHardwareType(UTL_DMD_HWTYPE_VI1);

			// If any of the adapterboard pins have Diamond resources then we should load the Diamond pin map
    for (utl_IPinMLIter it1 = pins.Begin(); !it1.End(); it1++)
	for (int ii = 0; ii < NHWTypes; ii++)
	    if ((*it1).GetHardwareType() == HWTypes[ii])
		return true;
    return false;
}

void
SYS_PR_ADAPTERBOARD_DMD::Write(const UTL_GENERIC_STRUCT &value)
{
	UTLResMapStruct &resMapStruct = (UTLResMapStruct &)value;
	utl_IPinML pinML = resMapStruct.Pins;
	//const std::string&  adaptName = value.AdapterName;
	//Adapterboard adapt(adaptName);
	if (CheckForDiamondResources(pinML)) {
	    UODResMapInterface *resMapIF = UODResMapInterface::Instance();
	    resMapIF->LoadDiamondResource(pinML/*, adapt*/);
	    DMD_ResourceManager_Initialized = true;
	    DMD_Adapterboard_Change = true;
	    SYSTEM_DMD_DRIVER::SyncActiveSites();			// need to setup active sites based off possible change to loaded sites
	}
        else
	    DMD_Adapterboard_Change = false;	            
}

// ***************************************************************************** 

class SYS_PR_SITE_CHANGE_DMD: public UTL_PROPERTY_INT_S
{
public:
        SYS_PR_SITE_CHANGE_DMD();
        virtual ~SYS_PR_SITE_CHANGE_DMD();
        void Write(const IntS &value);
};

SYS_PR_SITE_CHANGE_DMD::SYS_PR_SITE_CHANGE_DMD() : UTL_PROPERTY_INT_S( 
	UTL::SYSTEM_PR_SITE_CHANGE, // property id
        (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_LOCAL_SS),
         0)            
{
}

SYS_PR_SITE_CHANGE_DMD::~SYS_PR_SITE_CHANGE_DMD()
{
}
void
SYS_PR_SITE_CHANGE_DMD::Write(const IntS &value)
{
    switch(value) {
	case UTL_LOADED_SITE_CHANGE:				// Adapterboard load must be before LoadedSites load so it's handled there
	    break;
	case UTL_SELECTED_SITE_CHANGE:				// this will get called at start of test
	    SYSTEM_DMD_DRIVER::SyncActiveSites();
	    break;
	case UTL_ENABLED_SITE_CHANGE:				// don't care about this, just about active sites
	    break;
	case UTL_ACTIVE_SITE_CHANGE:
	    SYSTEM_DMD_DRIVER::SyncActiveSites();
	    break;
	case UTL_SUSPEND_SITE_CHANGE:
	    break;
	default:
	    break;
    }
}

// ***************************************************************************** 
// SyncReference Task property; multiple tasks are performed using this property.
//                              The task performed is controlled by the property
//                              struct 'Task' enumerated value.

class SYS_PR_SYNC_MODEL_TASK_DMD : public UTL_PROPERTY_STRUCT
{
public:
    SYS_PR_SYNC_MODEL_TASK_DMD () : UTL_PROPERTY_STRUCT(
                        UTL::SYSTEM_PR_SYNC_MODEL_TASK, 
                        GetUsageFlags(true, true, true, true, false, true, false)
                        ) 
    {
    }       
    bool Validate(const UTL_GENERIC_STRUCT& value) const;
    void Write(const UTL_GENERIC_STRUCT& value);
};

bool SYS_PR_SYNC_MODEL_TASK_DMD::Validate(const UTL_GENERIC_STRUCT& value) const
{
    UTL_SR_TASK_STRUCT& st(static_cast<UTL_SR_TASK_STRUCT&>(const_cast<UTL_GENERIC_STRUCT&>(value)));
    // perform DMD specific validation of the sync table
    int syncRefId = st.ObjId1;
    UTLSyncReferenceSupport syncAccess(syncRefId);

    bool isPass(true);

    UTL_RESOURCE_MANAGER *pRM = UTL_RESOURCE_MANAGER::instance();
    if (!pRM)
        return false; // Error

    if (st.Task == UTL_SR_SYNCREF_EXECPREP)
    {
        isPass = SysSyncReference::ValidateSyncTable(syncRefId);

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
                utl_IPinML pinIPinML(UTL_GetInternalPinML(destPins));
                pinIPinML.DisableInvalidPins();
                int numPins = pinIPinML.GetNumPins();
                bool foundDigitalPin = false;

                for (SiteIter str(LoadedSites.Begin()); !str.End(); ++str)
                {
                    for (int idx(0); idx < numPins; ++idx)
                    {
                        utl_PinSRec pinRec(pinIPinML.GetFilteredPinRec(*str, idx));
                        if (!pinRec.Valid())
                            continue;
                        int pinResource = pinRec.GetResource();
                        int pin_restype = pRM->GetResourceType(pinResource);
                        if (pin_restype == -1)
                            continue;
                        UTL_RESOURCE_DESCRIPTOR	*pRD = pRM->GetDescriptorByResourceType(pin_restype);
                        if ((pRD != NULL) && (pRD->HasPrefix("DP")))
                        {
                            foundDigitalPin = true;
                        }
                    }
                }
                if (foundDigitalPin)
                {
                    try
                    {
                        UTL_ReportError(UTL_ERR_GENERIC_WARNING,
                                        "Digital pins are not supported in the destination field", UTL_VOID, NO_SITES,
                                        "SyncTable", syncAccess.GetSyncTableName(),
                                        "SyncRef", syncAccess.GetSyncRefName(row),
                                        "Destination", destPins,
                                        __FILE__, __LINE__);
                    }
                    catch (LTXC::Exception::ResetExecution& e)
                    {}
                    isPass = false;
                }
            }

            // Should these flags be errors? They are meaningless, but they don't hurt anything
            //
            //// validate that the global flag is not enabled
            if (syncAccess.GetGlobalFlag(row))
            {
                    try
                    {
                UTL_ReportError(UTL_ERR_GENERIC_WARNING,
                                "Unsupported Global Flag", UTL_VOID, NO_SITES,
                                "SyncTable", syncAccess.GetSyncTableName(),
                                "SyncRef", syncAccess.GetSyncRefName(row),
                                "GlobalFlag", BoolS(true),
                                __FILE__, __LINE__);
                    }
                    catch (LTXC::Exception::ResetExecution &e){}
                isPass = false;
            }

            // validate that a sync group is not used
            if (syncAccess.GetGroupName(row) != " ")
            {
                    try
                    {
                UTL_ReportError(UTL_ERR_GENERIC_WARNING,
                                "Unsupported Group ID", UTL_VOID, NO_SITES,
                                "SyncTable", syncAccess.GetSyncTableName(),
                                "SyncRef", syncAccess.GetSyncRefName(row),
                                "GroupID", syncAccess.GetGroupName(row),
                                __FILE__, __LINE__);
                    }
                    catch (LTXC::Exception::ResetExecution &e){}
                isPass = false;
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

void SYS_PR_SYNC_MODEL_TASK_DMD::Write(const UTL_GENERIC_STRUCT& value)
{
    UTL_SR_TASK_STRUCT& st = (UTL_SR_TASK_STRUCT&)value;
    int syncRefId = st.ObjId1;
    int loaderId = st.ObjId2;
    SysSyncReferenceMgr *const syncRefMgr(SysSyncReferenceMgr::Instance());
    SysSyncReference *const syncRef(SysSyncReferenceMgr::Instance()->GetSyncReference(syncRefId));
    SysSyncReference *const curSyncRef(SysSyncReferenceMgr::Instance()->GetSyncReference(-1));
    GlobalPatternSyncResolver *const patternSyncResolver(GlobalPatternSyncResolver::Instance());

    try
    {
        switch (st.Task)
        {

        case UTL_SR_SYNCREF_EXECPREP:
            st.Result = syncRef ? syncRef->execPrep() : false;
            break;
        case UTL_SR_SYNCREF_EXECUTE:
            // switch to the requested synctable; returns false if syncRef is already active on another section
            st.Result = syncRefMgr->currentSyncReference(syncRefId >= 0 ? syncRefMgr->GetSyncReference(syncRefId) : NULL);
            break;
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
            st.Result = (curSyncRef) ? curSyncRef->ConnectPatternBaseSyncRef(loaderId) : false;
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
        case UTL_SR_RESOLVE_RF_TRIGGGERS:
        case UTL_SR_REPORT_DELETED_RF_SETUP:
            st.Result = true;
            break;
        default:
            UTL_ReportError(UTL_ERR_INTERNAL,
                            "SYSTEM ERROR: Invalid Sync Reference task number from object interpreters.");
            st.Result = false;
            break;
        }
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(UTL_VOID, NO_SITES,
                                 "Property", this->GetName(), "Task", IntS(st.Task))
}

// ***************************************************************************** 

class SYS_PR_PIN_FILTER_DMD: public UTL_PROPERTY_INT_S
{
public:
        SYS_PR_PIN_FILTER_DMD();
        virtual ~SYS_PR_PIN_FILTER_DMD();
        void Write(const IntS &value);
};

SYS_PR_PIN_FILTER_DMD::SYS_PR_PIN_FILTER_DMD() : UTL_PROPERTY_INT_S( 
        UTL::SYSTEM_PR_PIN_FILTER, // property id
        (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_LOCAL_SS),
         0)
{ 
}   

SYS_PR_PIN_FILTER_DMD::~SYS_PR_PIN_FILTER_DMD()
{ 
} 
void
SYS_PR_PIN_FILTER_DMD::Write(const IntS &pgid)
{   
  if (pgid < -1) { // -1:invalid, >=0:valid, -2:unfilter
    UTL_DMDUnfilterPins();
  } 
  else {
    utl_IPinML const pins(UTL_GetInternalPinML(UTL_GetPinMLFromPgid(pgid)));
    UTL_DMDSetFilteredPins(pins);
  }
}

// ***************************************************************************** 

static Sites DMD_LastActiveSites;

void SYSTEM_DMD_DRIVER::SyncActiveSites()
{
  if (!DMD_ResourceManager_Initialized)
    return;

  if ((DMD_Adapterboard_Change == false) && (DMD_LastActiveSites == ActiveSites))
    return;

  DMD_Adapterboard_Change = false;
  DMD_LastActiveSites = ActiveSites;

  // Do not store anything in static as sites may change with adapter boards
  UTL_DMDSites dmdSites(false); // no restore of current active sites state
  int nsites;
  const SITE *sites = UTL_SiteInfo::GetLoadedSites(nsites);
  UTL_DMDSites::clearUnisonToDmdSiteMap();
  for (int idx = 0; idx < nsites; ++idx) {
    if (ActiveSites.IsSiteEnabled(sites[idx])) {
       dmdSites.setSiteBit(idx); // DMD sites are consecutive. unison sites do not have to.
       UTL_DMDSites::addUnisonToDmdMapEntry(sites[idx], idx);
    }
  }

  // there will never be sites per thread, thus this single idriver will always handle all loaded sites
  dmdSites.apply(nsites);
}

void SYSTEM_DMD_DRIVER::InitializeModels()
{
    RegisterProperty( new SYS_PR_ADAPTERBOARD_DMD());
    RegisterProperty( new SYS_PR_SITE_CHANGE_DMD());
    RegisterProperty( new SYS_PR_SYNC_MODEL_TASK_DMD());
    RegisterProperty( new SYS_PR_PIN_FILTER_DMD());
    //UTLPattern::RegisterDigitalTypeName("D96");
}

