/***************************************************************************
        Copyright (C) Trillium A Division of LTX 1993. All rights reserved.

        Module: Loadboard_TRIL.cxx

 ***************************************************************************/
//
#include "UTL_SerMap.h"
#include "EVO_CTest.hxx"
#include "contextStack.hxx"
#include "cosmlib/autolog/AutoLog.h"
#include "UTL_ModelInterface.h"
#include "tester_struct.h" // ev_ts
#include "utl_PinML.h"     // UTL_GetPintypeType
#include "UnisonConfigGen.h"
#include "UtlDatalogData.h"
#include <vector>
#include <boost/algorithm/string.hpp>
#include <regex>

using namespace std;
using namespace LTXC;
extern bool LtxUnitTestProgram;
static bool UnisonConfigGenEnable = (getenv("UNISON_CONFIG_AUTOGEN") != NULL);
bool Loadboard::unitTestEnableUnisonConfigGen = false; // static class member instantiation


// ***************************************************************************** 

//
// This belongs in an XS specific place
static bool CheckHSPinUsage(const int resource)
{
    evC_PinResourceType pt = UTL_RESOURCE_MANAGER_PORTAL::instance()->GetLegacyResourceType(resource);
    int	          rsrcType  = UTL_RESOURCE_MANAGER_PORTAL::instance()->GetResourceType(resource);
    string	  rsrcTypeName = EV_NS(UTL_RESOURCE_MANAGER_PORTAL::instance()->GetResourceTypeName(rsrcType));

    if ((pt == EVc_NoPinResource) || (rsrcType < 0) || (rsrcTypeName == "(Null)"))
        return (true);

    if ((rsrcTypeName == "HSIO") ||
        (pt == EVc_HighSpeedPin && (rsrcTypeName == "HS" || rsrcTypeName == "FXHS")) ||
        (pt != EVc_HighSpeedPin && (rsrcTypeName != "HS" || rsrcTypeName != "FXHS")))
        return true;

    return (false);
}

static bool IsValidResource (int resource)
{
    return (resource >=0 && resource != EV_NULL_RESOURCE && CheckHSPinUsage(resource));
}

//
// This is a helper class that contains working storage for the ResolveAndLoad function
class RALPin
{
public:
    int32 pin_pgid;                // pin pgid
    std::vector<int32> tpins;      // tester resource per site
    std::vector<std::string> tstr; // string in the loadboard per site, for error messages
    int32 csind;                   // pin type constraint index
    Connection *conn;
    ev_RTLS_pin_type pin_type;

    RALPin() : pin_pgid(-1), tpins(ev_MaxSite + 1, -1), tstr(ev_MaxSite + 1), csind(-1), conn(NULL), pin_type(NULL_PIN) { }
    RALPin(int pin_pgid_arg) : pin_pgid(pin_pgid_arg), tpins(ev_MaxSite + 1), tstr(ev_MaxSite + 1), csind(-1), conn(NULL), pin_type(NULL_PIN) { }
    RALPin(int pin_pgid_arg, int csind_arg, Connection *conn_arg, ev_RTLS_pin_type pin_type_arg) :
       pin_pgid(pin_pgid_arg), tstr(ev_MaxSite + 1), tpins(ev_MaxSite + 1), csind(csind_arg), conn(conn_arg), pin_type(pin_type_arg) { }
};

// moved here from rtls/pins/set_pin_map
// This function fills in TestProg data structures with the results of the adapterboard load
// This is where legacy enVision code looks up the resources.
bool Loadboard::
SetPinMap(ev_SiteNumber site, const std::vector<RALPin>& RALPins)
{
    bool status = TRUE;
    int max_pin = 0;
    for (auto RALPinsIter = RALPins.begin(); RALPinsIter != RALPins.end(); RALPinsIter++) {
        if (RALPinsIter->pin_type == NULL_PIN || RALPinsIter->pin_type == GROUND_PIN) 
            continue;
        if (!IsValidResource(RALPinsIter->tpins[site]))
            continue;
        // SetPinLogP is the pin -> resource lookup stored in TestProg
        EV_CURTP->SetPinLogP(RALPinsIter->pin_pgid, RALPinsIter->tpins[site], site);

        // csindex is used by PinM and PinML to look up constraints
        EV_CURTP->SetCSIndex(RALPinsIter->pin_pgid, RALPinsIter->csind);
        max_pin = std::max(max_pin, RALPinsIter->pin_pgid);
    }        
    //
    // Set flags from ev_RTLS_pin_type_flags based on the pin type
    // This only seems to be used for legacy x-series functionality
    // Not sure if this is still needed.
    for (int ii = 0; ii <= max_pin; ii++) {
        int pin_flag = PT_NULL | PT_NOT_ACTIVE;
        if (EV_CURTP->GetPinLog(ii, site) > EV_NULL_CONFIG) {
            EVO_PTConstraint *ptc = EV_CURTP->GetConstraint(ii);
            if (ptc != NULL)
                pin_flag = ptc -> GetTypeFlag();
        }
        EV_CURTP -> SetPinFlag(ii, pin_flag);
    }
    
    return true;
}
#if defined(PHASE_EXEC_LIB)

//
// Array of pins per pin type
void Loadboard::
UpdatePinTypes(map<int, vector<int> > &pinTypeToPinVectorMap)
{
		// In Unison we just have the drivers add their Cells and don't force them to remove previous cells
		// The drivers will get called to update the MCLs as part of UpdateUnison.
    EV_CURTP->GetPTRanges().Zap();
    EV_CURTP->GetPTOneTime().Zap();

    // Clear pin group for all types
    std::vector<BaseSymbol *> ptVector = EV_GetObjectPtrVector(EV_PIN_TYPE, NULL, TRUE);
    for (auto ptVectorIter = ptVector.begin(); ptVectorIter != ptVector.end(); ptVectorIter++)
    {
        EVO_PinType *pt = static_cast<EVO_PinType*>(*ptVectorIter);
        EV_Pgid ptpgid = pt->GetPGID();
        ptpgid.Clear();
    }
    for (auto pinTypeToPinVectorMapIter = pinTypeToPinVectorMap.begin();
          pinTypeToPinVectorMapIter != pinTypeToPinVectorMap.end();
          pinTypeToPinVectorMapIter++)
    {
        int pt_index = pinTypeToPinVectorMapIter->first;
        vector<int> ptPins = pinTypeToPinVectorMapIter->second;
        EVO_PTConstraint *PTC = EV_CURTP->GetCSDefinition(pt_index);
        if (PTC != NULL)
        {
	    BaseSymbol *BPT = PTC->GetPinType();
            if ((BPT != NULL) && (BPT->GetType() == EV_PIN_TYPE))
            {
	    	EVO_PinType *PT = (EVO_PinType *)BPT;
                PT->UpdatePins(&(ptPins.front()), ptPins.size());
            }
        }
	    }
    // Report Pin types to unison data structures
    // first call is a reset on all existing pin types, second call does the actual report
    for (auto ptVectorIter = ptVector.begin(); ptVectorIter != ptVector.end(); ptVectorIter++)
    {
        EVO_PinType *pt = static_cast<EVO_PinType*>(*ptVectorIter);
        UTL_ReportPinType(pt->GetPGID(), pt->GetPinTypeID(), true);
    }
    for (auto ptVectorIter = ptVector.begin(); ptVectorIter != ptVector.end(); ptVectorIter++)
    {
        EVO_PinType *pt = static_cast<EVO_PinType*>(*ptVectorIter);
        UTL_ReportPinType(pt->GetPGID(), pt->GetPinTypeID());
    }
}

#endif

inline int
GetTCSegment(int tester_channel)
{
    int quad;
    if ((quad = (tester_channel / (MAX_TESTER_PINS / MAX_QUAD))) >= MAX_QUAD)
	quad = -1;

    return (quad);
}

extern int tr_sw_test_program;		// set to 1 by ART program and is 0 otherwise
extern void UTL_UpdateCachedPinInfo();  // defined in /vobs/objects/datalog/DatalogData.cpp

boolean Loadboard::
Execute__vtl()
{
StackContext stkCtx(this);                          // Push BaseSymbol ptr onto stack

    TR_DEBUG2(GHOST, BIT_0, 0,
              "ENTER Loadboard::Exec(), this = %x, %s", this, Id());
    boolean rval = TRUE;

#if defined(PHASE_EXEC_LIB)
    // Check the dirty flags and call ResolveAndLoad(TRUE) 
    if (((EV_CURTP->TestChangeFlags(EVG_LOADBOARD_SWAP
				      | EVG_PIN_TYPE_CHANGE
				      | EVG_LB_NEEDS_RESOLVE
				      | EVG_LOADED_SITE_CHANGE
                                    | EVG_LOADBOARD_CHANGE)) != 0))
    {

        //
        // Update loaded sites
        int max_num_of_site    = GetMaxSite();

        ev_SiteIterator Iter(&EV_CURTP->GetLoadedSites());
        for (ev_SiteNumber site = Iter.Start(); !Iter.Done(); site = Iter.Next())
            if (site > max_num_of_site)
            {
                EV_CURTP->RemoveOverallLoadedSite(site);	
                EV_CURTP->RemoveOverallSelectedSite(site);
                EV_CURTP->RemoveLoadedSite(site);		// Module sites
                EV_CURTP->RemoveSelectedSite(site);\
            }

        for(int ii=1;ii<=max_num_of_site;ii++){
            EV_CURTP->AddOverallLoadedSite(ii);	
            EV_CURTP->AddOverallSelectedSite(ii);
            EV_CURTP->AddLoadedSite(ii);	     	// Module sites
            EV_CURTP->AddSelectedSite(ii);
        }
        EV_CURTP->SetViewableSites(EV_CURTP->GetLoadedSites());

	    if (ResolveAndLoad(TRUE))
	      {
            // Update the unison sites to match the envision sites
            if (!tr_sw_test_program)
                UTL_UpdateUnisonSites();

            EV_CURTP->SetViewableSites(EV_CURTP->GetLoadedSites());
            EV_CURTP->ResetChangeFlags(EVG_LOADBOARD_SWAP
						| EVG_PIN_TYPE_CHANGE
						| EVG_LB_NEEDS_RESOLVE
						| EVG_LOADED_SITE_CHANGE
						| EVG_LOADBOARD_CHANGE);
                // Tell evxa that loaded sites changed.
            EV_CURTP->EVXStateNotification(EVX_LOADED_SITES_CHANGE);
            UTL_UpdateCachedPinInfo();
	      }
        else
        {
	        // If something doesn't go properly in ResolveAndLoad(),
	        // return FALSE to indicate that.
	        rval = FALSE;
	    }
        //
        // Notify the tools that sites have changed
        EV_CURTP->GlobalUpdate(EV_LOADED_SITE_CHANGE);
        EV_CURTP->GlobalUpdate(EV_DISPLAY_SITE_CHANGE);
        EV_CURTP->Notify(EV_TP_NT_LOADBOARD,0,0);
    }
    TR_DEBUG3(GHOST, BIT_0, 0,
	       "EXIT  Loadboard::Exec() = %s, this = %x, %s",
              BooleanName(rval), this, Id());
#endif
    return (rval);
}

//
// Deprecated, do not use
// This is called by etics via EVe_VerifyPinGroup->EVe_CheckResolveNeeded->Resolve() in load_pin_group.cxx
void Loadboard::
Resolve()
{
    TR_DEBUG2(GHOST, BIT_0, 0,
              "ENTER Loadboard::Resolve(), this = %x, %s", this, Id());
    if ((EV_CURTP->TestChangeFlags(EVG_LB_NEEDS_RESOLVE) != 0) && (EV_CURTP->TestChangeFlags(EVG_LOADBOARD_EXEC) == 0))
    {
        if (ResolveAndLoad(FALSE))
        {
            EV_CURTP->ResetChangeFlags(EVG_LB_NEEDS_RESOLVE);
        }
    }
    TR_DEBUG0(GHOST, BIT_0, 0,
	       "EXIT Loadboard::Resolve()");
}

//
// Flag unison base shared objects dirty after an adapterboard change.
void Loadboard::
FlagBaseObjectsDirty()
{
    if (GetStoredStateStatus())
    {
        // Flag dirty the Entry/Exit Mcl in the Flow objects
        std::vector<BaseSymbol *> obj_list = EV_GetObjectPtrVector(EV_FLOWNODE, NULL, TRUE);
        for(auto obj = obj_list.begin(); obj != obj_list.end(); obj++)
                // Walk through all the flownode objects and mark the stored
                // states dirty.
	    {
            static_cast<EVO_FlowNode *>(*obj)->GetEntryMcl().SetNeedsEval();
            static_cast<EVO_FlowNode *>(*obj)->GetExitMcl().SetNeedsEval();
		// Mark the setup MCL's per column re-evaluate
            static_cast<EVO_FlowNode *>(*obj)->MarkSetupMclNeedsEval();
	    }
	}
    EV_CURTP->ClearSSId(FALSE); /* Reset remaining StoredStates */

    // we checked all these flags before, but this time EVG_PIN_TYPE_CHANGE is left out of the list,
    // so I guess we don't need to redo this stuff for a pin type change.
    if ((EV_CURTP->TestChangeFlags(EVG_LOADBOARD_SWAP
				      | EVG_LB_NEEDS_RESOLVE
				      | EVG_LOADED_SITE_CHANGE
				      | EVG_LOADBOARD_CHANGE)) != 0) /* Back out old adapter board */
     {
        std::vector<BaseSymbol *> obj_list;
        // Call ForceReload on pattern setup
        obj_list = EV_GetObjectPtrVector(EV_PAT_SETUP, NULL, TRUE);
        for(auto obj = obj_list.begin(); obj != obj_list.end(); obj++)
        {
            static_cast<EVO_PatSetup*>(*obj)->ForceReload(TRUE);
            static_cast<EVO_PatSetup*>(*obj)->ForcePatternReload();
        }
	    // Force Synctable to re-resolve all database as active adapter board changed.
        obj_list = EV_GetObjectPtrVector(EV_SYNC_REFERENCE, NULL, TRUE);
        for(auto obj = obj_list.begin(); obj != obj_list.end(); obj++)
        {
            static_cast<EVO_SyncReference *>(*obj)->ForceReload();
        }
	    // Calling ForceReconfig() of EVO_CTest would mark their TestSegment dirty
        obj_list = EV_GetObjectPtrVector(EV_CTEST, NULL, TRUE);
        for(auto obj = obj_list.begin(); obj != obj_list.end(); obj++)
        {
            static_cast<EVO_CTest *>(*obj)->ForceReconfig();
        }
        ev_PG_MarkAllExpr(EVP_PG_DutBoard, FALSE);     /* Mark all expression dependent upon this object */
    }
}

#if defined(PHASE_EXEC_LIB)

set<int> Loadboard::
ValidateMaxInstrSite (const vector<RALPin> &RALPins, set<int> validSites, int maxInstrSite, const string& maxInstrName) const
{
    set<int> rval;
    bool instr_site_violation = false;

    for (auto validSitesIter = validSites.begin(); validSitesIter != validSites.end(); validSitesIter++)
    {
        if (*validSitesIter <= maxInstrSite)
        {
            rval.insert(*validSitesIter);
        }
        else
        {
            instr_site_violation = true;
            ostringstream errMsg;
            errMsg << "Adapterboard " << GetFullName() << ", site " <<  *validSitesIter
                << " is beyond number of sites supported by " << maxInstrName 
                << " (" << maxInstrSite << "). " << endl
                       << "Site will not be loaded. ";
            UTL_ReportError (UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str());
        }
    }
    if (instr_site_violation)
    {
        ostringstream errMsg;
        errMsg << "Sites were removed because they were greater than instruments in the test program can support." << endl
               << "Look into your Error transcript for more details. This error will continue until this is fixed.";
        UTL_ReportError (UTL_ERR_GENERIC_OK_DIALOG, errMsg.str().c_str());
    }
    return rval;
}

set<int> Loadboard::
ValidateSiteResources (const vector<RALPin> &RALPins, set<int> validSites) const
{
    set<int> rval;
        //
        // Figure out which sites have all the hardware required
    for (auto validSitesIter = validSites.begin(); validSitesIter != validSites.end(); validSitesIter++)
    {
        bool siteGood = true;
        bool siteNull = true;
        vector<string> missingPins;
        set<string> missingSlots;
        int myInstance = tr_sp->getInstanceIndex();
        bool isMySite = true; // does this site belong to this instance?
        if (tr_sp->isInstanced() && HasInstances())
        {
            auto instanceSiteLists = GetInstanceMapAsSiteLists();
            if (myInstance >= 0 && GetInstanceCount() > myInstance)
            {
                auto islIter = find(instanceSiteLists[myInstance].begin(), instanceSiteLists[myInstance].end(), *validSitesIter);
                isMySite = (islIter != instanceSiteLists[myInstance].end());
            }
        }
        //
        // Validate that all pins on this site have valid resources
        for (auto RALPinsIter = RALPins.begin(); RALPinsIter != RALPins.end(); RALPinsIter++)
        {
            if (RALPinsIter->pin_type == NULL_PIN || RALPinsIter->pin_type == GROUND_PIN) 
                continue;
            siteNull = false;
            if (!IsValidResource(RALPinsIter->tpins[*validSitesIter]))
            {
                siteGood = false;
                missingPins.push_back(EV_Pgid(RALPinsIter->pin_pgid).GetName());
                string missingSlot = (*RALPinsIter).tstr[*validSitesIter];
                missingSlots.insert(missingSlot.substr(0, missingSlot.find(".")));
            }
        }
        if (siteGood)
        {
            if (!tr_sp->isInstanced() || tr_sp->getInstanceIndex() < 0)
                rval.insert(*validSitesIter);
            else // need more checking
            {
                // check if the site is in our instance, if not throw an ADVISORY and disable as it is not one of my sites
                if (isMySite)
                {
                    rval.insert(*validSitesIter);
                }
                else if (!siteNull)
                {
                    ostringstream errMsg;
                    errMsg << "Instance " << myInstance << ": AdapterBoard " << EV_NS(GetFullName()) << ", Site " << *validSitesIter
                        << " is not in the InstanceMap entry but has Instance hardware."
                        << " Site being disabled on Instance " << myInstance << ".";
                    UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str());
                }
            }
        }
        else
        {
            ostringstream errMsg;
            ostringstream errPrefix;
            // if we are an Instance and find this site on this Instance in the InstanceMap, prepend "Instance #: " to errMsg
            if (tr_sp->isInstanced() && tr_sp->getInstanceIndex() >= 0)
            {
                // somehow instanced, but no map (legacy miu.cfg?)
                if (!HasInstances())
                    continue; // can't determine which instance site belongs to, so skip whole error (legacy)

                if (isMySite)
                    errPrefix << "Instance " << myInstance << ": ";
                else
                    missingPins.clear(); // skip over missing error as this site isn't on this instance
            }
            if (!missingPins.empty())
            {
                errMsg << errPrefix.str() << "Adapterboard " << GetFullName() << " (Site: " << *validSitesIter << ") has missing resources for pins: ";
                int pinCounter = 0;
                for (auto missingPinsIter = missingPins.begin(); missingPinsIter != missingPins.end(); missingPinsIter++)
                {
                    errMsg << ((missingPinsIter != missingPins.begin()) ? ", " : "") << *missingPinsIter;
                    if (++pinCounter > 4) // break the list after 4 pins lest it get too long.
                    {
                        errMsg << "... ";
                        break;
                    }
                }
                std::vector<std::pair<std::string, std::string> > siteRequirements = UnisonConfigGen::Instance()->GetSiteRequirements(*validSitesIter);

                errMsg << "." << endl << "The site requires: " << endl;
                for (auto siteRequirementsIter = siteRequirements.begin(); siteRequirementsIter != siteRequirements.end(); siteRequirementsIter++)
                {
                    // If this slot is in our missing slots list, put an asterisk before it
                    errMsg << ((missingSlots.count(siteRequirementsIter->first)) ? "*" : " ")
                            << setw(8) << right << siteRequirementsIter->first << setw(0) << ", required instruments: " << siteRequirementsIter->second << endl;
                }
                errMsg << endl << "* denotes unmet hardware requirement" << endl;
                UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str()); 
            }
        }
    }
    return rval;
}
#endif
//
// Get the resources assigned to each pin/site
// Validate the adapterboard
// Populate the resource assignments into Unison and enVision pin structures
bool Loadboard::
ResolveAndLoad(bool DisplayErrors)
{
    bool rval = TRUE;
#if defined(PHASE_EXEC_LIB)

    tr_check_shm_sem_c ShmSem(__FILE__, __LINE__);
    vector<RALPin> RALPins;

    TR_DEBUG3(GHOST, BIT_0, 0,
              "ENTER Loadboard::ResolveAndLoad(%s), this = %x, %s", BooleanName(DisplayErrors), this, Id());
    if (EV_CURTP->TestChangeFlags(EVG_LOADBOARD_EXEC))
        return (TRUE);                                    // do not allow ResolveAndLoad to be recursive

    Cosmos::AutoLog::setGlobalTag(Cosmos::PooledString("Loadboard.ResolveAndLoad"));

    EV_CURTP->SetAdapterboardValid(TRUE);
    const char *name;    /* pin name */

    FlagBaseObjectsDirty(); // Mark unison objects dirty for rebuild after adapterboard change

    TR_DEBUG1(GHOST, BIT_1, 0, "\tCheck NumberOfPins = %d", NumberOfPins);
    if (NumberOfPins < 1)
    {
        EV_CURTP->SetAdapterboardValid(TRUE); /* No Pins, so nothing to worry about */
        return (TRUE);
    }

    EV_CURTP->ClearPGID();            // Reset pin_groups
    EV_CURTP->ResetResourceLookup();  // Reset resource lookup (PAR - defunct?)

    map<int, vector<int> > pinTypeToPinVectorMap;

    int NumValidPins = 0;
    ev_ts->DynamicConfig.ClearDps1_Is_Ps(); // PAR - looks like this is only accessed from etics, defunct?

    UTL_RESOURCE_MANAGER_PORTAL *UtlResourceManager = UTL_RESOURCE_MANAGER_PORTAL::instance();

    bool PinTypesValid = true;
    std::set<EVO_PinType *> pinTypeSet;
    SiteSegmentMap.ResetAllSiteSegmentMaps(); // SiteSegmentMap is only used by EVe_TestPatternsEtic
    int max_instr_site = ev_MaxSite; 
    std::set<int> max_instr_site_hwtypes;
    std::string max_instr_site_name("Unison");
    bool forcePinsNull = EV_CURTP->GetForcePinsNull();
    //
    // Pin loop
    for (int jj = 0; jj < NumberOfPins; jj++)
    {
        PackagePin *lp = Pin[jj].dref();
        if (!lp)
            continue;

        const char *pinName = lp->GetPinName();
        if (!pinName || !pinName[0])
            continue; // no pin name, ignore

        EVO_PinType *pt = (!forcePinsNull ? (EVO_PinType *)lp->GetPinTypePtr() : NULL); 
        if (pt)
        pinTypeSet.insert(pt); // add to the list of pin types to be validated

        if (!pt && !forcePinsNull)
        {
            /* warn user about missing pin type */
            ostringstream errMsg;
            errMsg << "No Pin Type associated with device pin " << EV_NS(lp->GetPinName()) 
                   << " on AdapterBoard " << EV_NS(GetFullName()) << ". ";
            UTL_ReportError(UTL_ERR_GENERIC_WARNING, errMsg.str().c_str());
            rval = FALSE;
        }
        
        ev_RTLS_pin_type pin_type = pt ? pt->GetType() : NULL_PIN;

        const EVO_PTConstraint *ptc = pt ? pt->GetConstraint() : NULL;
        int csind = ptc ? ptc->GetElementNum() : -1;

        EVO_Pin *PinObj = lp->GetPinPtr();

        // Lookup resources in the resource manager for each channel defined in the adapterboard
		if ((pin_type != NULL_PIN) && (pin_type != GROUND_PIN))
            (void)lp->ValidateTCInput(FALSE);

        Connection *Conn = lp->GetConnection(0);
        if (!Conn) continue; // should never happen

			int pin_pgid = Conn->GetPgid(); 

        RALPins.push_back(RALPin(pin_pgid, csind, Conn, pin_type));

        if (pin_type != NULL_PIN && pin_type != GROUND_PIN && pin_type != PT_NC)
        {
            // get the per-site resources
            ev_SiteIterator Iter(&EV_CURTP->GetLoadedSites());
            for (ev_SiteNumber site = Iter.Start(); !Iter.Done(); site = Iter.Next())
            {
                // maxsite == 1 and resource is Shared/Relayed duplicate the resource across sites
                int resource = ((Conn->GetMaxTCSite() == 1) && (Conn->GetResource()==RESOURCE_SHARED || Conn->GetResource()==RESOURCE_RELAYED))  ? Conn->GetTC(1) : Conn->GetTC(site);
                RALPins.back().tpins[site] = resource; // store the resource in the local array
                const char *rsrcStr =  ((Conn->GetMaxTCSite() == 1) && (Conn->GetResource()==RESOURCE_SHARED || Conn->GetResource()==RESOURCE_RELAYED)) ? Conn->GetTCStr(1) : Conn->GetTCStr(site);
                RALPins.back().tstr[site] = rsrcStr ? rsrcStr : "";
                //
                // SiteSegmentMap is only used by EVe_TestPatternsEtic, we can trash this once that goes away
                int segment = GetTCSegment(evX_ResourceInstance(resource));
	                            if (segment != -1)
	                                SiteSegmentMap.AddSiteSegment(site, segment);

                TR_DEBUG2(GHOST, BIT_1, 0, "\t\tPin %d - Tester channel = %d", jj, resource);

                if (resource == NO_TESTER_CHANNEL) // this is the error return value for GetTC
                    continue;
                //
                // Make sure the resource supports the pin type
		// Note: Due to a legacy bug, this test was not being properly executed.
                // We cannot restore the check in a point release because it might cause
                // test programs to start producing new error messages. Restoring this check
                // will need to be scheduled for a future release.
                // See SPR 162359
                /*
                if (!UtlResourceManager->SupportPinType(resource, UTL_GetPintypeType(pin_type)))
                {
                    if (DisplayErrors)
                    {
                        ostringstream errMsg;
                        errMsg << "Incorrect instrument resource assignment for pin " << EV_NS(lp->GetPinName())
                           << " on Adapterboard " << EV_NS(GetFullName()) << ", site " << site
                           << ". Resource " << EV_NS(UtlResourceManager->GetResourceName(resource))
                           << " is invalid in conjunction with " <<  EV_NS(evR_get_pin_type(pin_type))
                           << " as pin type.";
                        UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str());

                    }
                    rval = FALSE;
                    break;
                }
                else
		*/
                {
                    // Some boards impose a max site limitation on the system.
                    int max_site = UtlResourceManager->GetMaxSite(resource);
                    if (max_site < max_instr_site)
                    {
                        int hw_type = UtlResourceManager->GetHardwareType(resource);
                                                max_instr_site = max_site;
                        max_instr_site_name = UtlResourceManager->GetHardwareTypeName(hw_type);
                                                max_instr_site_hwtypes.insert(hw_type);
                                            }
                    else if ((max_site < ev_MaxSite) && (max_site == max_instr_site))
                    {
                        int hw_type = UtlResourceManager->GetHardwareType(resource);
                        if (max_instr_site_hwtypes.find(hw_type) == max_instr_site_hwtypes.end())
                        {
                                                    max_instr_site_name += ", ";
                            max_instr_site_name += UtlResourceManager->GetHardwareTypeName(UtlResourceManager->GetHardwareType(resource));
                                                    max_instr_site_hwtypes.insert(hw_type);
                                                }
                                            }
                                        }
                                                /* The following translates psuedo identifiers */
                // This could potentially change an HS pin resource to a NULL resource
                int actual_resource = evX_ActualTesterResource(resource);
                RALPins.back().tpins[site] = actual_resource;
                //
                // Add this pin to the pin list for this pin type
                if (UtlResourceManager->GetLegacyResourceType(resource) != EVc_GroundPin)
                    pinTypeToPinVectorMap[csind].push_back(pin_pgid);
            }
        }
        // PAR - this only matters to EVe_Connect.
        EV_CURTP->SetResourceFlags(pin_pgid, Conn->GetResource());
    }
    //
    // Validate pin types
    for (auto pinTypeSetIter = pinTypeSet.begin(); pinTypeSetIter != pinTypeSet.end(); pinTypeSetIter++)
    {
        EVO_PinType *PT = *pinTypeSetIter;
        if (PT && (PT->Validate() != TRUE))
        {
            PinTypesValid = false;
            rval = FALSE;
        }
    }

    int firstSite = -1;

    //
    // Validate hardware requirements
    if (rval && !RALPins.empty())
    {
        UnisonConfigGen::Instance()->GenerateHWRequirementsMap(this);

        // PAR - what is flmyresource?
        EV_CURTP->SetFLMYResource(EV_NULL_RESOURCE);          // flmyresource
        EV_CURTP->SetFLMYResource(EV_NULL_RESOURCE, true);    // user flmyresource

        ev_SiteInfo& LoadedSites = EV_CURTP->GetLoadedSites();
        ev_SiteIterator Iter(LoadedSites);
        ev_multi_boolean GoodSites = TRUE;
        int FirstUserSite = -1;
        int NumGoodSites = 0;
        vector<int> Sites;
	ev_SiteNumber site = Iter.Start();
        bool instr_site_violation = false;

        // build list of loaded sites, validations will remove sites from the list
        set<int> validSites;
        for (site = Iter.Start(); !Iter.Done(); site = Iter.Next())
            validSites.insert(site);

        // validate that site number to not validate the max value for any instrument type
        validSites = ValidateMaxInstrSite (RALPins, validSites, max_instr_site, max_instr_site_name);

        // validate that sites have valid resources
        validSites = ValidateSiteResources (RALPins, validSites);

        // No valid sites were found. Restore the first site just so they can access the
        // tools, but flag the adapterboard resolve a failure
        if (validSites.empty())
        {
            firstSite = Iter.Start();
            validSites.insert(firstSite);
            rval = FALSE;

            if (!tr_sp->isInstanced() || (tr_sp->getInstanceIndex() < 0)) // don't print errors in IMA mode on the IMA modules
	    {
            ostringstream errMsg;
            errMsg << "The tester hardware is insufficient to load any of the sites in Adapterboard "
               << GetFullName() << "." << endl
               << "Site " << firstSite << " has been loaded but not all pins are valid. " << endl
               << "Program execution will be disabled."
                   << "Please see advisory messages for details.";
            if (UnisonConfigGenEnable || unitTestEnableUnisonConfigGen)
            {
                errMsg << "Would you like to generate a unison config file to load this adapterboard?";
                if (LtxUnitTestProgram || UTL_ReportError(UTL_ERR_GENERIC_YES_NO_DIALOG, errMsg.str().c_str()) == 1)
                {
                    const char *filePathChar = EV_CURTP->GetAioDefaultPath();
                    string filePath = (filePathChar ? filePathChar : ""); // avoid crash on NULL
                    string fileName = filePath + "/unison_config_for_adapterboard_" + EV_NS(GetName());
                    ofstream outfile(fileName);
                    if (outfile.is_open())
                    {
                        UnisonConfigGen::Instance()->UnisonConfigFileGen(outfile);
                        cout << "File " << fileName << " generated." << endl;
                    }
                    else
                        cout << "File " << fileName << " not generated, unknown error." << endl;
                }
            }
            else 
            {
                UTL_ReportError(UTL_ERR_GENERIC_OK_DIALOG, errMsg.str().c_str());
                SetOverrideConfigCheck(TRUE); // used in rtls, might be defunct
            }
        }
	}
        
        // Since validSites is a set, and therefore sorted, the last element is the max
        int max_site = *(validSites.crbegin());
        //
        // Initialize PinFlag, PinLog and CSIndex arrays in TestProg. This will then be
        // filled in by set_pin_map
        EV_CURTP->ResetPinInfo(NumberOfPins, max_site);
        //
        // Iterate over sites and remove the non-valid sites from the loaded sites list
        for (site = Iter.Start(); !Iter.Done(); site = Iter.Next())
        {
            if (validSites.count(site) == 0)
            {
		// For SIMA remove the site from OverallLodedSites and it will cascade thru Loaded and Selected Sites.
		// In SIMA OverallLoadedSites is the same as LoadedSites. 
		// and OverallSelectedSites is the same as SelectedSites.  Serial numbers work on OverallSites.
		// For MIMA OverallLoadedSites will be set by the client once all modules have completed loading 
		// of the test program
		// If in MIMA and we reduce OverallLoaded sites to just what is on this module
		// then when OverallLoadedSites is updated to reflect all modules then when the 
		// OverallLoadedSites has a site added due to other module, that site will cascade 
		// and be added to LoadedSites as well which is wrong.
		// Thus we seperate out SIMA vs MIMA.
                if (tr_sp->isInstanced())
                    EV_CURTP->RemoveLoadedSite(site);
                else
                    EV_CURTP->RemoveOverallLoadedSite(site);
            }
        }
        //
        // Copy loaded sites from the envision site list to the unison site list
    int nwords = 0;
        LoadedSites = EV_CURTP->GetLoadedSites(); // refresh in case it changed
    const unsigned int *bits = LoadedSites.GetAllSiteBits(nwords);
    UTL_UpdateUnisonSites(UTL_LOADED_SITE_CHANGE, bits, nwords);
        //
        // Iterate over valid sites and submit the pins into the TestProg pin cache
        for (auto validSitesIter = validSites.begin(); validSitesIter != validSites.end(); validSitesIter++)
            SetPinMap(*validSitesIter, RALPins);
        //
        // Iterate over pins and submit pin info to Unison data structures
        UTL_ResetPinMap();

        UTLTsrDatabase::GetTSR().Reset(); // clear TSR summary

        for (auto RALPinsIter = RALPins.begin(); RALPinsIter != RALPins.end(); RALPinsIter++)
        {
            int pgid = RALPinsIter->pin_pgid;
            bool badResourceFlag = false;
	    badResourceFlag |= (RALPinsIter->pin_type == NULL_PIN);

            vector<int> resources(LoadedSites.GetMaxSite(), -2);
            ev_SiteIterator Iter(LoadedSites);
            for (ev_SiteNumber site = Iter.Start(); !Iter.Done(); site = Iter.Next())
            {
                int resource = RALPinsIter->tpins[site];
                resources[site-1] = resource;
                badResourceFlag |= !IsValidResource(resource);
            }
            if (IS_PIN(pgid))
            {
                UTL_AddPinToPinMap(EV_Pgid(pgid).GetName(), pgid, &(resources.front()), (badResourceFlag) ? 0 : resources.size());
                if (TR_DEBUG(DEVICE_SUPPORT, BIT_1, 0))
                {
                    cout << "UTL_AddPinToPinMap pin=" <<  EV_Pgid(pgid).GetName() << ", pgid=" << pgid << " resources=";
                    for (auto resourcesIter = resources.begin(); resourcesIter != resources.end(); resourcesIter++)
                        cout << *resourcesIter << ", ";
                    cout << " badResource " << (badResourceFlag ? "true" : "false") << endl;
                }
            }
        }
        UTL_FinishPinMap(this);       // update unison pin map
        UTL_ProcessEvent(UTL_POST_PINMAP_EVENT);
        UpdatePinTypes(pinTypeToPinVectorMap); // Submit pin type information to envision and unison data structures
        UTL_FinishPinMap(this, true); // pin type updates may require a re-evaluation of the pin map

    }
    EV_CURTP->SetChangeFlags(EVG_FOCUS_CAL_DIRTY);

    DoTrigger(EV_TRIG_AFTER); // Notify resolve done

    // if no valid sites in IMA mode, disable LoadedSites
    if (firstSite >= 0 && tr_sp->getInstanceIndex() >= 0)
        EV_CURTP->RemoveLoadedSite(firstSite);

    if ((rval == FALSE) || (PinTypesValid == FALSE))
        EV_CURTP->SetAdapterboardValid(FALSE);
#endif
    return (rval);
}


#if defined(PHASE_EV_LIB)
//
// This is used by TestTool to build unison data structures to handle PinM and PinML
void Loadboard::
UpdateUnison()
{
    ev_SiteInfo& LoadedSites = EV_CURTP->GetLoadedSites();
    int index = 0, nsites = 0;
    ev_SiteNumber site;
    UTL::SITE sites[UTL::MAX_SUPPORTED_SITES - UTL::SITE_1];
    while ((site = LoadedSites.NextSite(index)) != ev_NoSite)
        sites[nsites++] = UTL::SITE(site);
    utl_Sites::SetLoadedSites(sites, nsites);

    int max_site = min(EV_CURTP->GetLoadedSites().GetMaxSite(), GetMaxSite());
    if (max_site > 0)
    {
        UTL_ResetDUTPins();
        ev_SiteIterator Iter(&EV_CURTP->GetLoadedSites());
        vector<EVO_PinType *> ValidPinTypes;
        int ii = 0;
        for (ii = 0; ii < NumberOfPins; ii++)
        {
            PackagePin *pp = Pin[ii].dref();
            if (pp != NULL)
            {
                const char *pinName = pp->GetPinName();
                if (!pinName || !pinName[0])
                    continue; // no pin name, ignore
                EVO_PinType *pt = (EVO_PinType *)pp->GetPinTypePtr();
                bool ValidType = (pt != NULL) ? (pt->GetType() == NULL_PIN) ? false : true : false;
                int num_connections = pp->GetNumConnections();
                for (int cnum = 0; cnum < num_connections; cnum++)
                {
                    Connection *Conn = pp->GetConnection(cnum);
                    if (Conn != NULL)
                    {
                        VIntArray TPins(-2);            // -2 tells the mapping to ignore non loaded sites
                        TPins.PreSize(max_site);
                        for (ev_SiteNumber site = Iter.Start(); !Iter.Done(); site = Iter.Next())
                        {
                            TPins[site - 1] = (Conn->GetMaxTCSite() == 1) ? Conn->GetTC(1) : Conn->GetTC(site);
                            if (TPins[site - 1] < 0)
                                ValidType = false;                      //	convert pin to NULL_PIN
                        }
                        int pgid = Conn->GetPgid();
                        const char *cname = pp->GetPinName(pgid);
						if ((cname != NULL) && (strlen(cname) > 0))
                            UTL_AddDUTPin(cname, pgid, TPins.GetArray(), (ValidType) ? max_site : 0, NULL, 0);
                    }
                }
            }
        }
        UTL_CreateChannelBasedPins();
    }
}
#elif defined(PHASE_EXEC_LIB)
// libev_com refers to this symbol as well so it needs to be defined in libexec
void Loadboard::UpdateUnison() {}
#endif
//==============================================================================
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// This section is used to call ReportDupTCAssignment from EV_LIB to EXEC_LIB
class DupTCInfoTransport : public ev_ObjectDataTransport 
{
   public:
      int result;

      DupTCInfoTransport( BaseSymbol* symbol = NULL ) :
	 ev_ObjectDataTransport( EV_LOADBOARD, symbol, CA_DupTCInfo ) {};
      ~DupTCInfoTransport() {};
};


void Loadboard::
#ifdef PHASE_EXEC_LIB
CustomAction__vtl( ev_ObjectDataTransport& obdt )
#else
CustomAction__vtl( ev_ObjectDataTransport& )
#endif
{
#ifdef PHASE_EXEC_LIB
   switch( obdt.GetAction() )
   {
      case CA_DupTCInfo:
      {
	 DupTCInfoTransport &tdata = (DupTCInfoTransport&)obdt;
	 tdata.result = ReportDupTCAssignment();
      }
      break;
      default:
	 EV_ASSERT1( FALSE, "Transport of unknown action ID %d.",
		     obdt.GetAction() );
	 break;
   }
#endif
}

//------------------------------------------------------------------------------

int Loadboard::ReportDupTCAssignment(EVC_HeaderType header_type) const
{
#if defined(PHASE_EXEC_LIB)
   return ReportDupTC(header_type);
#elif defined(PHASE_EV_LIB)
   int return_val = 0;
   EVC_HeaderType dummy_header_type = header_type;

   // Setup transport object and stuff the data to be sent
   DupTCInfoTransport* trans_obj =
      new(BASE_SYMBOL_SHMINFO) DupTCInfoTransport( (BaseSymbol*) this );
   trans_obj->result = 0;

   // Send the request and get the return value
   if( trans_obj->ExecuteSync() == FALSE ) return_val = 0;
   else return_val = trans_obj->result;

   // Delete the object and return the returned value
   delete trans_obj;
   return return_val;
#endif   
}

// True if the instance map is not empty
bool Loadboard::HasInstances() const 
{
    return (GetInstanceCount() != -1);
}

// Return number of instances defined                                 
int Loadboard::GetInstanceCount() const
{
    return InstanceMap.LargestDefined() + 1;
}                                

// Append a new site range, return the index
int Loadboard::AddSiteRange(int row, std::string const& siteRange)
{
    int num_site_ranges = InstanceMap[row].LargestDefined() + 1;
    InstanceMap.Submit(row, num_site_ranges, siteRange.c_str());
    return num_site_ranges;
}

// Write site range value
void Loadboard::SetSiteRange(int row, int column, std::string const& siteRange)
{
    InstanceMap.Submit(row, column, siteRange.c_str());
}

void  Loadboard::AddInstance(std::string const& siteRange)
{
    SetInstanceSites(GetInstanceCount(), siteRange);
}
void Loadboard::SetInstanceSites(int instanceNumber, std::string const& siteRange)
{
    if (instanceNumber < GetInstanceCount())
    { 
        int num_site_ranges = InstanceMap[instanceNumber].LargestDefined()  + 1;
        for(int i = 0; i < num_site_ranges; ++i)
            InstanceMap.Clear(instanceNumber, i);
    }

    std::vector<std::string> tokens;
    std::stringstream ss(siteRange);
    std::string token;
    int num_site_ranges;
    while (std::getline(ss, token, ',')) 
    {
        boost::trim(token);
        num_site_ranges = InstanceMap[instanceNumber].LargestDefined()  + 1;
        InstanceMap.Submit(instanceNumber, num_site_ranges, token.c_str());
    }
}
void Loadboard::RemoveInstance(int instanceNumber)
{
    InstanceMap.Squeeze(instanceNumber);
}

bool Loadboard::ValidInstance(const std::string &instance) const
{
    std::string temp(instance);
    boost::trim(temp);
    static std::regex pattern(R"(^\s*(\d+(\.\.\d+)?)(\s*,\s*\d+(\.\.\d+)?)*\s*$)");
    return std::regex_match(temp, pattern);
}

// return the instance map as lists of site range strings
std::vector<std::vector<std::string>> Loadboard::GetInstanceMapAsStrings() const
{
    int num_instances = GetInstanceCount();
    std::vector<std::vector<std::string>> rval;
    for (int instanceIdx = 0; instanceIdx < num_instances; ++instanceIdx)
    {
        std::vector<std::string> siteRangesForInstance;
        int num_site_ranges = InstanceMap[instanceIdx].LargestDefined() + 1;
        for (int siteRangeIdx = 0; siteRangeIdx < num_site_ranges; ++siteRangeIdx)
        {
            const char* siteRange = InstanceMap.Get(instanceIdx, siteRangeIdx);
            if (siteRange)
                siteRangesForInstance.push_back(siteRange);
        }
        rval.emplace_back(siteRangesForInstance);
    }
    return rval;
}

namespace
{
vector<int> parseSiteRange(string const& siteRange)
{
    vector<int> rval;
    try
    {
        istringstream siteRangeStream(siteRange);
        string        siteString;
        while (getline(siteRangeStream, siteString, ','))
        {
            size_t dotPos = siteString.find("..");
            if (dotPos != string::npos)
            {
                int start = stoi(siteString.substr(0, dotPos));
                int end   = stoi(siteString.substr(dotPos + 2));
                if (start > end)
                    swap(start, end);
                for (int index = start; index <= end; ++index)
                    rval.push_back(index);
            }
            else
                rval.push_back(stoi(siteString));
        }
    }
    catch (exception& e)
    {
        throw runtime_error("Unable to parse site specifier: " + siteRange);
    }
    return rval;
}
}


// return the instance map as lists of sites
std::vector<std::vector<int>> Loadboard::GetInstanceMapAsSiteLists() const
{
    std::vector<std::vector<int>> rval;

    int num_instances = GetInstanceCount();
    for (int instanceIdx = 0; instanceIdx < num_instances; ++ instanceIdx)
    {
        std::vector<int> siteListsForInstance;
        int num_site_ranges = InstanceMap[instanceIdx].LargestDefined() + 1;
        for (int siteRangeIdx = 0; siteRangeIdx < num_site_ranges; ++siteRangeIdx)
        {
            const char* siteRange = InstanceMap.Get(instanceIdx, siteRangeIdx);
            if (siteRange && siteRange[0])
            {
                try
                {
                    auto siteList = parseSiteRange(siteRange);
                    siteListsForInstance.insert(siteListsForInstance.begin(), siteList.begin(), siteList.end());
                }
                catch (std::exception& e)
                {
                    ostringstream errMsg;
                    errMsg << "GetInstanceMapAsSiteLists in loadboard " << GetName() << " error: " << e.what();
                    UTL_ReportError (UTL_ERR_GENERIC_WARNING, errMsg.str().c_str());
                }
            }
        }
        rval.emplace_back(siteListsForInstance);
    }
    return rval;
}

void Loadboard::
SetAncChange__vtl(BaseStatusObj *obj,
                  const EVO_Status& status,
                  EVO_StatusData *data)
{
    if ((status.IsChangeBitSet(EVO_Status::DeletedSubObj)) ||
        (status.IsChangeBitSet(EVO_Status::ChangedSubObj)))
    {
        // When doing a destruct (not overlay), the_obj is the
        // object being deleted.  However, for overlay, the_obj
        // is a_NullSymbol replacing old object.
        const BaseSymbol *oldobj = (const BaseSymbol *)obj;
        const BaseSymbol *newobj = NULL;
        if (data && (data->GetType() == EVO_StatusData::SubObjChange))
        {
            EVO_SubObjChangeData *subobj_data = (EVO_SubObjChangeData *)data;
            oldobj = subobj_data->GetOldSymbol();
            newobj = subobj_data->GetNewSymbol();
        }

        ev_type oldtype = (oldobj ? oldobj->GetType() : EV_NOTHING);
        if (oldtype == EV_NULL_SYMBOL)
            oldtype = ((EVO_NullSymbol *)oldobj)->GetOldType();

        if (oldtype == EV_PIN_TYPE)
        {
            // check each of the PinPackage objects for this pin type and
            // replace the old object with the new one.
            for (int ppindex = 0; ppindex < NumberOfPins; ppindex++)
            {
                // check each PackagePin to see if it uses this pin type
                PackagePin *package_pin = Pin[ppindex].dref();
                if (package_pin && package_pin->GetPinTypePtr() == oldobj)
                    package_pin->PutPinType((BaseSymbol *)newobj);
            }
        }
    } // end if status.IsChangeBitSet
    TR_DEBUG0(DEVICE_SUPPORT, BIT_8, FALSE,   "EXIT Loadboard::SetAncChange__vtl()");
}


//////////////////////////////////////////////////////////////////////
// Debug dump
void Loadboard::
DebugDump__vtl(FILE *file, unsigned int indent, const char *) const
{
    fprintf(file, "%sDebugDump of LoadBoard %s:\n",
            EV_NS(Indent(indent)), EV_NS(GetFullName()));
    BaseSymbol::DebugDump__vtl(file, indent + 2);

    fprintf(file, "%sPin Format:\n", EV_NS(Indent(indent + 1)));
    fprintf(file,
            "%sPin at (x,y)\t= (NAME, TYPE, PPID, TCstr(TC#), SHAPENUMBER)\n",
            EV_NS(Indent(indent + 2)));
    int size = Pin.GetSize();
    int ii = 0;
    for (ii = 0; ii < size; ii++)
    {
        PackagePin *pp = Pin[ii].dref();
        if (pp != NULL)
        {
            fprintf(file,
                    "%sPin at (%d, %d)\t= (%s, %s, %s, %d), Pgid = %d, PackagePinindex = %d\n",
                    EV_NS(Indent(indent + 2)),
                    pp->GetXpos(), pp->GetYpos(), EV_NS(pp->GetPinName()), EV_NS(pp->GetPinType()),
                    EV_NS(pp->GetPPID()), pp->GetShapeNumber(),
                    pp->GetPgid(), pp->GetPackagePinIndex());
            Connection *Conn = pp->GetConnection();
            if (Conn != NULL)
            {
                fprintf(file, "%sConnection %s: pgid = %d, instruments = ",
                        EV_NS(Indent(indent + 3)), EV_NS(Conn->GetName()),
                        Conn->GetPgid());
                int num = Conn->GetNumInstruments();
                for (int idx = 0; idx < num; ++idx)
                {
                    if (idx > 0)
                        fprintf(file, ", ");
                    fprintf(file, "%s (%d)", EV_NS(Conn->GetInstrumentName(idx)),
                            Conn->GetInstrumentType(idx));
                }
                fprintf(file, "\n");

                for (ev_SiteNumber site = 1; site <= MaxSite; site++)
                    fprintf(file, "%sSite %d TC = %s (%d)\n",
                            EV_NS(Indent(indent + 4)), site,
                            EV_NS(Conn->GetTCStr(site)), Conn->GetTC(site));
            }
        }
    }

    fprintf(file, "%sBackground Format: (BACKSTR, int1, int2, ...)\n",
            EV_NS(Indent(indent + 1)));
    size = LoadBack.GetSize();
    for (ii = 0; ii < size; ii++)
    {
        Background *bb = LoadBack[ii].dref();
        if (bb != NULL)
        {
            fprintf(file, "%s(\"%s\"", EV_NS(Indent(indent + 2)), EV_NS(bb->GetString()));
            int size_inner = bb->NumOfBackInts();
            for (int jj = 0; jj < size_inner; jj++)
                fprintf(file, ",%d", bb->GetInt(jj));
            fprintf(file, ")\n");
        }
    }
    size = NumTCCalRow();
    for (ii = 0; ii < size; ii++)
    {
        fprintf(file, "%sTesterCh %3d = %s\n", EV_NS(Indent(indent + 1)), GetTCCalRowChan(ii),
                EV_NS(GetTCCalRow(ii)->Id()));
    }
    ev_SiteIterator Iter(EV_CURTP->GetLoadedSites());
    for (int index = 0; index < NumOfSerMaps(); index++)
    {
        UTL_SerMap *sermap = SerMaps[index].dref();
        if (sermap)
            sermap->DebugDump(file, indent + 1);
    }

    fprintf(file,
            "%sEnd of DebugDump of LoadBoard %s\n",
            EV_NS(Indent(indent)), EV_NS(GetFullName()));
}
