/*
  Description:  This file is the implementation file for the UTL_TimingResolver class
  Created:      06/10/2010 Henk Zantman
  Include:      /vobs/objects/include/UTL_TimingResolver.h
*/

#include <stdio.h>
#include <alloca.h>
#include <cinttypes> //32_to_64_porting

#ifndef UTL_TIMINGRESOLVER_H
#include <UTL_TimingResolver.h>
#endif

#ifndef WFTDATA_HXX
#include <WFTData.hxx>
#endif

#ifndef EVITERATOR_HXX
#include <evIterator.hxx>
#endif

#ifndef RTTS_STUBS_H
#endif

#ifndef PAT_SETUP_HXX
#endif

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

#include <TestProg_Stage3.hxx>
#ifndef TIPATTERN_HXX
#include <TIPattern.hxx>
#endif

#ifndef RTUS_STUBS_HXX
#endif

#ifndef UTLMODELINTERFACE_H
#include <UTL_ModelInterface.h>
#endif

#include <dev/UTLTempPgidCache.h>

#ifndef EVO_ALIASMAP_HXX
#endif
#include <UNO_WaveformTable.h>
#include <PatternGroup.hxx>

#include <Profiler/Region_Timer.hxx>
#include <stdexcept>
#include <sstream>

#undef TC // This #define in our builds screws up boost
#include <boost/assign/list_of.hpp>
using namespace boost::assign;

using namespace Clocking;
using namespace std;

#include <UTLErrorHandler.hxx>

extern const char *ev_GetTSTypeName (EV_TS_Component component); // Defined in /vobs/src/4gl/class/TimeSet/TimeSet.cxx
extern boolean EVW_IsDriveEvent (UTL_StateType state);           // located in Vx6_WFCompilerLTS.cxx
extern boolean EVW_IsCompareEvent (UTL_StateType state);         // located in Vx6_WFCompilerLTS.cxx

static map <int, std::string> clockToNameMap = 
    map_list_of((int)T0, "T0")((int)C0, "C0")((int)C1, "C1")((int)C2, "C2")((int)C3, "C3")(A0, "A0");


// ---------------------------------------------------------------------------
// Class : UTL_TRPins
// ---------------------------------------------------------------------------

UTL_TRPins::
UTL_TRPins(const UTL_TimingResolver *trPtr, const EVO_PatSetup *psPtr) : Parent(trPtr), PatSetup(psPtr), PatSetupPins(),
		SliceInfo(), SliceLU(), SlicePins(), PinExprs(BASE_SHARED_SHMINFO), IsDirty(true), MasterClockMask(0)
{
}

UTL_TRPins::
~UTL_TRPins()
{
}


int UTL_TRPins::
GetNumSlices() const
{
    if (IsDirty)
        Rebuild();
    return SliceInfo.size();
}

int UTL_TRPins::
GetSliceInfo(int slice_index, int &data_ratio) const
{
    if (IsDirty)
        Rebuild();
    if ((slice_index >= 0) && (slice_index < SliceInfo.size())) {
        data_ratio = (SliceInfo[slice_index] >> 16) & 0xFFFF;
        return SliceInfo[slice_index] & 0xFFFF;
    }
    data_ratio = 1;
    return 0;
}

const EV_Pgid UTL_TRPins::
GetSlicePins(int slice_index) const
{
    if (IsDirty)
        Rebuild();
    if ((slice_index >= 0) && (slice_index < SliceInfo.size()))
        return SlicePins[slice_index];
    return EV_Pgid();
}

int UTL_TRPins::
GetSliceIndex(int domain_id, int data_ratio) const
{
    if (IsDirty)
        Rebuild();
    int key = (domain_id & 0xFFFF) | ((data_ratio << 16) & 0xFFFF0000);
    std::map<int, int>::const_iterator it1 = SliceLU.find(key);
    if (it1 != SliceLU.end())
        return it1 -> second;
    return -1;
}

Expr *UTL_TRPins::
GetPinExpression(int pin)
{
    EV_Pgid pgid(pin);
    if (pgid.IsPin()) {
        if (pin >= PinExprs.GetSize())
            (void)PinExprs[pin];
        Expr *ee = PinExprs[pin].dref();
        if (ee == NULL) {
            const char *pin_name = pgid.GetName();
            if ((pin_name != NULL) && (PatSetup != NULL)) {
                const SharedString *ee_SS = EV_CURTP -> GetSharedStringTable ().Submit (EV_PAT_SETUP, pin_name);
                ee = new (BASE_SHARED_SHMINFO) Expr (*PatSetup, ee_SS);
                ee-> SetParentLookupId (EV_INVALID_PMRID); // make sure this does not trip the SetExprChange callback in PatSetup
                ee -> Change(pin_name);
                PinExprs[pin] = *ee;
            }
        }
        return ee;
    }
    return NULL;
}

int UTL_TRPins::
GetMasterClockMask() const
{
    if (IsDirty)
        Rebuild();
    return MasterClockMask;
}

void UTL_TRPins::
Rebuild() const
{
    UTL_TRPins *ptr = (UTL_TRPins *)this;		// this resolves a lazy model within const methods so it needs to upgrade itself.
    ptr -> PatSetupPins.Zap();
    ptr -> SliceInfo.clear();
    ptr -> SliceLU.clear();
    ptr -> SlicePins.clear();
    if ((Parent != NULL) && (PatSetup != NULL)) {
        EVP_PatternGroup *pg = (PatSetup -> GetCpgid()).GetPatternGroup();
        if (pg != NULL) {
            ptr -> PatSetupPins = pg -> GetUserPins();
            int ndomains = pg -> GetNumDomains();
            for (int di = 0; di < ndomains; di++) {
                int domain_id = pg -> GetDomainId(di);
                int num_data_ratio = pg -> GetNumDataRatios(di);
                if (num_data_ratio > 0) {
                    for (int dri = 0; dri < num_data_ratio; dri++) {
                        int data_ratio = pg -> GetDataRatio(di, dri);
                        int key = (domain_id & 0xFFFF) | ((data_ratio << 16) & 0xFFFF0000);
                        int index = SliceInfo.size();
                        ptr -> SliceInfo.push_back(key);
                        ptr -> SliceLU[key] = index;
                        ptr -> SlicePins.push_back(UTL_GetPgidFromPinML(pg -> GetDataRatioPinML(di, data_ratio)));
                    }
                }
            }
	    ptr -> MasterClockMask = 0;
	    UTL::PinML pins = UTL_GetPinMLFromPgid(PatSetupPins);
            if (pins.GetNumPins() > 0) {
		utl_IPinML ipins = UTL_GetInternalPinML(pins);
		utl_HWAttr alltypes = ipins.GetAllTypes();
		alltypes.DisableInvalidPins();		// Remove NULL_PIN type
                std::vector<int> hwtypes;
                alltypes.StuffHWTypes(hwtypes);
                const UTL_MasterClockValues &MC = EV_CURTP -> GetMasterClock();
                for (int ii = 0; ii < hwtypes.size(); ii++) {
		    int loc = MC.GetDigitalTypeLocation(hwtypes[ii]);
		    if (loc >= 0)
			ptr -> MasterClockMask |= (1 << loc);
                }
            }
        }
    }
    ptr -> IsDirty = false;
}

// ---------------------------------------------------------------------------
// Class : EV_Base_TRGroup
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Constrcutor of timing resolver group
//   trPtr - Pointer to parent timing resolver
//   psPtr - Pointer to the pattern setup object
//   tsWFTNameId - WFTNameId for the group
// ---------------------------------------------------------------------------
UTL_TRGroup::
UTL_TRGroup (const UTL_TimingResolver *trPtr, const EVO_PatSetup *psPtr, 
	     const EV_WFTid &wftId, int slice_index) :
//    BaseSharedObject (),
    TimingResolverPtr (trPtr),
    PatSetupPtr (psPtr),
    WftId (wftId),
    GroupId (-1),
    SliceIndex(slice_index),
    DashPeriodHandling (false)
{
    TR_DEBUG0 (TIMING_RESOLVER, BIT_0, 0, "Enter UTL_TRGroup::UTL_TRGroup (...)");
    if (WftId.Valid()) {
        const char *wftname = WftId.GetName();
        if ((wftname != NULL) && (strcmp(wftname, EVs_TS_PERIOD_DASH) == 0))
            SetDashPeriodHandling(true);
    }
    TR_DEBUG0 (TIMING_RESOLVER, BIT_0, 0, "Exit  UTL_TRGroup::UTL_TRGroup (...)");
}

// ---------------------------------------------------------------------------
// Destructor of the class
// ---------------------------------------------------------------------------
UTL_TRGroup::
~UTL_TRGroup ()
{
    TR_DEBUG0 (TIMING_RESOLVER, BIT_0, 0, "Enter UTL_TRGroup::~UTL_TRGroup ()");
    // Unsubmit the requirement from the Period Resolver
    PatSetupPtr.Zap ();
    WftId.Zap ();
    grpPer.Zap();
    GroupId = -1;
    DashPeriodHandling = false;
    TR_DEBUG0 (TIMING_RESOLVER, BIT_0, 0, "Exit  UTL_TRGroup::~UTL_TRGroup ()");
}

// ---------------------------------------------------------------------------
// Returns the parent timing resolver object
// ---------------------------------------------------------------------------
const UTL_TimingResolver *UTL_TRGroup::
GetTimingResolver () const
{
    return (UTL_FaultIfNull(TimingResolverPtr, __FILE__, __LINE__));
}

// ---------------------------------------------------------------------------
// Returns the parent pattern setup object
// ---------------------------------------------------------------------------
EVO_PatSetup *UTL_TRGroup::
GetPatSetup () const
{
    return (UTL_FaultIfNull(PatSetupPtr.dref (), __FILE__, __LINE__));
}


// ---------------------------------------------------------------------------
// Sets the group id of the current group in parent timing resolver
// ---------------------------------------------------------------------------
void UTL_TRGroup::
SetGroupId (int group_id)
{
    GroupId = group_id;
}

// ---------------------------------------------------------------------------
// Returns the group id of the current group in parent timing resolver
// ---------------------------------------------------------------------------
int UTL_TRGroup::
GetGroupId () const
{
    return (GroupId);
}

// ---------------------------------------------------------------------------
// Returns the WFTNameId for the current group
// ---------------------------------------------------------------------------
const EV_WFTNameId UTL_TRGroup::
GetWFTNameId () const
{
    return (WftId.GetWFTNameId());
}

// ---------------------------------------------------------------------------
// Returns the WFTid associated with current group
// ---------------------------------------------------------------------------
const EV_WFTid UTL_TRGroup::
GetWftId () const
{
    return (WftId);
}

// ---------------------------------------------------------------------------
// Returns the pattern requirement information for the current group
// ---------------------------------------------------------------------------
const EVP_PatRefReqTable *UTL_TRGroup::
GetCellIdTable () const
{
    const EVP_PatRefReqTable *patRefReqTablePtr = NULL;
    EV_WFTid wftid = GetWftId ();
    if (wftid.Valid ()) {
	EV_WFTData *data = wftid.GetData ();
	if (data != NULL) {
	    patRefReqTablePtr = &(data -> GetPatRefReqTable ());
	} // if (data != NULL)
    } // if (wftid.Valid ())
    return (patRefReqTablePtr);
}

//
// Get the gcell requirements for this group.
bool UTL_TRGroup::
ResolveGroupPatternRequirements (pinGcellToCompositeCellMap &gcellRequirements, set<int> &gwidRequirements)
{
    const int maxErrors = 5;
    int errorCount = 0;
    // note: the input array is meant to accumulate requirements across multiple
    // calls to the different groups, so do not zap it.
    TR_DEBUG0 (TIMING_RESOLVER, BIT_0, 0, "Enter UTL_TRGroup::ResolveGroupPatternRequirements ()");
    bool resolve_status = true;
    EVO_PatSetup *psPtr = GetPatSetup ();
    EV_Clocking *clocking = psPtr->GetClockingControl();
    int wf_idx = clocking -> GetWaveformIndex (GetWFTNameId());
    const EVP_PatRefReqTable *patRefReqTablePtr = UTL_FaultIfNull(GetCellIdTable (), __FILE__, __LINE__);
    std::set<pair<int,char> > CheckedTimeSetRowAndAlias; // set of tsr/alias combinations that have been tested

    //
    // Loop over the full pattern setup pinlist. This includes static pins and differential odd pins which will have no
    // pattern data.
    EV_Pgid trPgid = psPtr -> GetPatSetupPgid ();
    int new_num_tr_pins = 0;
    int *tr_pin_list = trPgid.GetPinList (new_num_tr_pins);  // List of pins under current timing resolver
    for (int tr_pin_index = 0; tr_pin_index < new_num_tr_pins; tr_pin_index++)
    {
        int tr_pin = tr_pin_list[tr_pin_index];
        EV_Pgid tr_pin_pgid (tr_pin);
        if (tr_pin_pgid.GetPinType() == NULL_PIN) continue;

        /////////////////////////////////////////////
	    // Get the low-speed definition for the pin
        int pmrId = psPtr -> GetPinModesControl() -> FindPinModesRowId (tr_pin);
        const EVM_PinModesRow *pmrPtr = UTL_FaultIfNull (EV_CURTP -> GetPinModesRowObject (pmrId), __FILE__, __LINE__);
        const UNO_AliasMap *aliasMap = psPtr->GetAliasMap(tr_pin);

        //
        // Add to the care pins list for MaskUntestedPins if the low speed compare is not masked.
        if (pmrPtr->GetCompare() != EVPM_CompareMask)
            const_cast<UTL_TimingResolver*>(TimingResolverPtr) -> AddCarePin(tr_pin);

        //
        // Process gcell requirements
        int numPatGcells = patRefReqTablePtr->GetNumGCellIdsUsed(tr_pin);
        if (numPatGcells == 0) // this pin has no pattern data, skip the rest of the loop
            continue;

        const UNO_WaveformTable *wfset = NULL;
        if (GetDashPeriodHandling() == false)
        {
            wfset = clocking-> GetWaveformTablePtr (wf_idx, tr_pin_pgid);
            if (wfset == NULL)
            {
                ostringstream errMsg;
                errMsg << "In PatternSetup " << EV_NS(psPtr -> GetName ()) << " on Pin " << EV_NS(tr_pin_pgid.GetName()) 
                       << ", no Waveform Table exists for WFTRef " << EV_NS(GetWFTNameId().GetName());
                if (++errorCount <= maxErrors)
                    UTL_ReportError (UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str(), NULL, __FILE__, __LINE__);
                resolve_status = false;
                break;
            }
            //
            // Validate the AliasMap for this pin against the waveform set
            if (aliasMap != NULL && wfset->ValidateAgainstAliasMap (tr_pin_pgid, aliasMap) == false)
            {
                // the validation will generate errors, no need to print one here.
                resolve_status = false;
                continue;
            }
        }
        //////////////////////////////////////////////////////////////////
        // Check the pattern for gcell requirements
        int* patGcellsPtr = patRefReqTablePtr->GetGCellIDList (tr_pin);
        set<int> patGcells (patGcellsPtr, patGcellsPtr+numPatGcells);
        //
        // If a gcell is based on a reference alias, and the references are not included
        // in the pattern then we need to compile them, so include them here.
        set<int> addedReferenceGcells;
        for(int gcellId : patGcells)
        {
            EVP_GCellID id (gcellId);
            char alias = id.GetAlias (tr_pin);
            if (alias == -1)
                continue;
	    UTL_FaultIfNull (aliasMap, __FILE__, __LINE__);

            char reference_alias = aliasMap->GetReferenceAlias(alias);
            if (reference_alias != 0)
            {
                int aliasId = aliasMap->AliasToAliasId(reference_alias);
                int num_data = aliasMap->GetNumDataBits(reference_alias);
                for (int data = 0; data < (0x1 << num_data); data++)
                {
                    int partnerAliasId = aliasMap->GetPartnerAliasId(aliasId, data);
                    if (partnerAliasId == -1)
                        continue;
                    EVP_GCellID partnerGcellId (tr_pin, partnerAliasId, GetWFTNameId ());
                    addedReferenceGcells.insert(partnerGcellId);
                }
            }            
        }
        // add any additional cells derived from reference cells into the list.
        for(int gcellId : addedReferenceGcells)
            patGcells.insert(gcellId);

        for(int gcellId : patGcells)
        {
            bool error = false;
            EVP_GCellID id (gcellId);
            if (!id.Valid())
                continue;
            EVP_GCellType gcell_type = id.GetGCellType();
            char alias = id.GetAlias (tr_pin);
            if (alias == -1)
                UTL_ReportError (UTL_ERR_INTERNAL, "Alias not found", NULL, __FILE__, __LINE__); // should not happen

            UNAM_DIR aliasMapDirection = aliasMap->GetAliasDirection(alias);

            //
            // Error check KAP aliases compatible with KAP
            if (gcell_type.IsKeepAlive() == TRUE && (aliasMapDirection != UNAM_DIR_INPUT && aliasMapDirection != UNAM_DIR_MASK))
            {
                error = true;
                ostringstream errMsg;
                errMsg << "Alias '" << alias << "' in alias map '" << EV_NS(aliasMap->GetName()) 
                << "' on Pin '" << EV_NS(tr_pin_pgid.GetName())
                << "' is used in a keep alive pattern and its direction is incompatible with this usage "
                << "in PatternSetup '" << EV_NS(psPtr -> GetName ());
                resolve_status = false;
                if (++errorCount <= maxErrors)
                    UTL_ReportError (UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str(), NULL, __FILE__, __LINE__);

            }
            int wfrowId = EV_INVALID_TSRID;
            if (wfset != NULL)
            {
                const UNO_WaveformRow *row = wfset->FindRow(tr_pin_pgid, alias); // Return matching MainRow / SubRow
                wfrowId = row ? row->GetUid() : EV_INVALID_TSRID;
                //
                // check that a timing definition exists for this alias
                if (wfrowId == EV_INVALID_TSRID)
                {
                    error = true;
                    ostringstream errMsg;
                    errMsg << "Missing timing information for Alias '" << alias << "' for Pin '" << EV_NS(tr_pin_pgid.GetName())
                    << "', PatternSetup '" << EV_NS(psPtr -> GetName ()) << "' in WFTRef '" << EV_NS(GetWFTNameId().GetName()) 
                    << "'";
                    resolve_status = false;
                    if (++errorCount <= maxErrors)
                        UTL_ReportError (UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str(), NULL, __FILE__, __LINE__);
                }
                //
                // Check that we aren't trying to use a dataless alias with a format that
                // requires data. Note that providing an alias with data to a format that does not
                // require data is legal. Providing more data bits than a format requires is legal.
                // If the alias group provides fewer data bits than the format requires, the waveform table
                // will fault.
                if (aliasMapDirection != UNAM_DIR_MASK && CheckedTimeSetRowAndAlias.count(make_pair(wfrowId, alias)) == 0)
                {
                    int data = aliasMap->GetAliasData(alias);
                    UNO_WaveformRow::WS_Component component = 
                        ((aliasMapDirection == UNAM_DIR_OUTPUT) ? UNO_WaveformRow::WSC_CMP : UNO_WaveformRow::WSC_DRV);
                    std::string format_name;
                    int format_data = row ? row->GetNumFormatData (component, format_name) : -1;
                    if (data == -1 && format_data > 0)
                    {
                        error = true;
                        ostringstream errMsg;
                        errMsg  << " In PatternSetup '" << EV_NS(psPtr -> GetName ()) << "', WFTRef '" 
                                << EV_NS(GetWFTNameId().GetName()) << "'"<< ", Alias '" << alias 
                                << "' has no data and is used with format '" << format_name << "' which requires data.";
                        resolve_status = false;
                        if (++errorCount <= maxErrors)
                            UTL_ReportError (UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str(), NULL, __FILE__, __LINE__);
                    }
                    // add this to the set of combinations which have been tested
                    CheckedTimeSetRowAndAlias.insert(make_pair(wfrowId, alias)); 
                }
            }
            //
            // All good, submit this gcell for resolve
            if (!error)
            {
                int aliasId = aliasMap->AliasToAliasId (alias);
                char alias = aliasMap->AliasIdToAlias(aliasId);
                int aliasGroupId = aliasMap->AliasToAliasGroupId(alias);
                UTL_CompositeCell newRec(gcellId, GetGroupId (), aliasId, wfrowId, pmrId, alias, aliasGroupId);
                newRec.SetObjStatus(EV_AR_PatternDefined);
                gcellRequirements[tr_pin].insert (make_pair(gcellId, newRec));
            }
        }
// PAR UDIG TBD - at the moment we are not compiling all aliases. Delete this block
// if that decision stands.
//         //////////////////////////////////////////////////////////////////
//         // Get additional aliases from the alias map
//         int numAliasGroups = aliasMap->GetNumberOfGroups();
//         for (int groupIdx = 0; groupIdx < numAliasGroups; groupIdx++)
//         {
//             int numAliases = aliasMap->GetNumAliases(groupIdx);
//             const char* aliases = aliasMap->GetGroupAliases(groupIdx);
//             for (int aliasIdx = 0; aliasIdx < numAliases; aliasIdx++)
//             {
//                 char alias = aliases[aliasIdx];
//                 //
//                 // If the following checks fail, just skip this alias. No pattern is using it,
//                 // so there is no need for an error message
//                 //
//                 // check that a timing definition exists for this alias
//                 // PAR UDIG TBD - this will be a wftable service
//                 //
//                 // Check for keep alive compatability
//                 //
//                 // All good, submit this gcell for resolve
//                 // Need to create GCellId, its not created as part of Pattern requirements
//                 int aliasId = aliasMap->AliasToAliasId (alias);
//                 EVP_GCellID gcellid (tr_pin, aliasId, GetWFTNameId ());
//                 UTL_CompositeCell newRec(gcellid, GetGroupId (), aliasId, tsrId, pmrId);
//                 newRec.SetObjStatus(EV_AR_Defined);
//                 gcellRequirements[tr_pin].insert (make_pair(gcellid, newRec));
//             }
//         }
        //////////////////////////////////////////////////////////////////
        // Check the pattern for gwid requirements
        const IntArray* patGwids = const_cast<EVP_PatRefReqTable*>(patRefReqTablePtr)->GetGwidList(); // function cannot return NULL
        int numPatGwids = patGwids->GetSize();
        bool error = false;
        for (int gwid_idx = 0; gwid_idx < numPatGwids; gwid_idx++)
        {
            int gwidid = (*patGwids)[gwid_idx];
            if (gwidid == -1) // gwid list includes unused cells, so skip them
                continue;

            EVP_IdGWID gwid(gwidid, EVP_ID_GWID);
            if (!gwid.Valid())
                continue;

            gwidRequirements.insert (gwidid);
        }
    }
    TR_DEBUG1 (TIMING_RESOLVER, BIT_0, 0, "Exit  UTL_TRGroup::ResolveGroup () = %d", resolve_status);
    return(resolve_status);
}

// ---------------------------------------------------------------------------
// Resolve of the periods.
//   - Validate the period inputs with the timeset definitions
//   - Copy the period expressions into the object
// ---------------------------------------------------------------------------
bool UTL_TRGroup::
ResolvePeriods ()
{
    // handy lookup table. this is duplicated in Clocking
    static map <int, EV_TS_DataFields> clockToFieldMap = 
        map_list_of(T0, EV_TS_T0)(C0, EV_TS_C0)(C1, EV_TS_C1)(C2, EV_TS_C2)(C3, EV_TS_C3);

    TR_DEBUG0 (TIMING_RESOLVER, BIT_0, 0, "Enter UTL_TRGroup::ResolvePeriods ()");
    bool resolve_status = true;
    EVO_PatSetup *psPtr = GetPatSetup ();
    EVp_DigitalOptions digitalOptions = psPtr -> GetPinModesControl () -> GetDigitalOptions ();
    const EV_Clocking *clockingPtr = psPtr -> GetClockingControl ();
    // we don't need period definitions for the dash period group
    if (GetDashPeriodHandling () == false)
    {
        int wf_idx = clockingPtr -> GetWaveformIndex (GetWFTNameId());
        grpPer.Zap ();
        grpPer.SetObjStatus (EV_AR_Defined);
        for (int clock_idx = 0; clock_idx < Clocking::MaxClock; clock_idx++) // Loop over T0, C0, C1, C2, C3
        {
            // if the period is used, error check for a valid definition
            if ((clock_idx == Clocking::T0) ||                                           // T0 is always used
                (clock_idx == Clocking::C0 && (digitalOptions & EVp_DO_C0SyncClock)) ||  // check sync clocks for usage in the low speed options
                (clock_idx == Clocking::C1 && (digitalOptions & EVp_DO_C1SyncClock)) || 
                (clock_idx == Clocking::C2 && (digitalOptions & EVp_DO_C2SyncClock)) || 
                (clock_idx == Clocking::C3 && (digitalOptions & EVp_DO_C3SyncClock)))
            {
                const char *user_period_string = clockingPtr -> GetClockUserString ((Clock)clock_idx, wf_idx);
                // PAR UDIG TBD - this isn't ready yet
                if (false /*(user_period_string == NULL) || (user_period_string[0] == '\0') */)
                {
                    resolve_status = false;
                    EV_String errorStr;

                    errorStr.sprintf ("Missing %s timing definition for WFTRef '%s', in PatternSetup '%s'.", EV_NS(clockToNameMap[clock_idx].c_str()), EV_NS(GetWFTNameId().GetName()), EV_NS(psPtr -> GetName ()));
		tr_error_handler (ERR_ADVISORY, WFCOMPILER, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errorStr.getString ());
	    } // if ((user_t0_period_string == NULL) || ...)
            }
            const Expr* ee = clockingPtr -> GetClockActualPeriodExpr ((Clock)clock_idx, wf_idx, SliceIndex);
            grpPer.SetPeriod (clock_idx, ee);
        }
        // Copy expression for A0 clock
        const Expr* ee_A0 = clockingPtr -> GetA0ActualPeriodExpr (wf_idx);
        grpPer.SetPeriod (Clocking::A0, ee_A0);
    }
    TR_DEBUG0 (TIMING_RESOLVER, BIT_0, 0, "Exit  UTL_TRGroup::ResolvePeriods (lValidateSyncPeriod)");
    return(resolve_status);
}


// ---------------------------------------------------------------------------
// Set/Reset the DashPeriod special handling flag
// ---------------------------------------------------------------------------
void UTL_TRGroup::
SetDashPeriodHandling (bool dash_period_flag)
{
    DashPeriodHandling = dash_period_flag;
}

// ---------------------------------------------------------------------------
// Get the DashPeriod special handling flag
// ---------------------------------------------------------------------------
bool UTL_TRGroup::
GetDashPeriodHandling () const
{
    return (DashPeriodHandling);
}

// ---------------------------------------------------------------------------
// Get the Data Ratio for the current group
// ---------------------------------------------------------------------------
int UTL_TRGroup::
GetDataRatio () const
{
    return (WftId.GetDataRatio());
}

const UTL_TRGroupPeriod &UTL_TRGroup::
GetGroupPeriod() const
{
    return (grpPer);
}

// ---------------------------------------------------------------------------
// Used to dump the object contents under shmem command
// ---------------------------------------------------------------------------
void UTL_TRGroup::
DebugDump (FILE *fout, int indent) const
{
    fprintf (fout, "%sUTL_TRGroup::DebugDump__vtl ()\n", EV_NS(BaseSharedObject::Indent (indent)));
    EVO_PatSetup *psPtr = GetPatSetup ();
    fprintf (fout, "%sEVO_PatSetup = %s\n", EV_NS(BaseSharedObject::Indent (indent + 1)), ((psPtr != NULL) ? psPtr -> GetName () : "NULL"));
    const EV_WFTNameId wft_nameid = GetWFTNameId ();
    fprintf (fout, "%sWftNameId = %d (%s)\n", EV_NS(BaseSharedObject::Indent (indent + 1)), (int)wft_nameid, EV_NS(wft_nameid.GetName ()));
    EV_WFTid wftid = GetWftId ();
    fprintf (fout, "%sWftId = %d\n", EV_NS(BaseSharedObject::Indent (indent + 1)), (int)wftid);
    fprintf (fout, "%sDataRatio = %d\n", EV_NS(BaseSharedObject::Indent (indent + 1)), GetDataRatio());
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Class : UTL_TimingResolver
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Static member(s) of the class
// ---------------------------------------------------------------------------
VInt2dArray UTL_TimingResolver::FormatEdgeTypeArray ((int)EVW_ET_Unknown, 1, 32, 1, 16);

// ---------------------------------------------------------------------------
// Constuctor of timing resolver
//   patSetupPtr - PatSetup object for which this timing resolver is created
// ---------------------------------------------------------------------------
UTL_TimingResolver::
UTL_TimingResolver (const EVO_PatSetup *patSetupPtr) :
//    BaseSharedObject (),
    ParentPatSetup (*patSetupPtr),
    m_groupMaps (),
    m_gcellRequirements (),
    m_gwidRequirements (),
    m_pinToMasterSlaveGroupMap (),
//    GroupArray (BASE_SHARED_SHMINFO, 16),
    TimingResolverStatus (UTL_TRS_INITIAL_STATE),
    m_MclList (),
    m_nextMclHandle (0),
    AllocExprs (BASE_SHARED_SHMINFO, 128),
    TRPins(this, patSetupPtr),
    CarePins(),
    CarePinTransactionCount(0),
    CarePinExpr(AllocLocalExpr(EXPR_PIN, "CarePins")),
    PatSelIdByDomain(),
    PatSelIdBySlice(),
    DirIdByDomain(),
    DirIdBySlice(),
    CheckCombinedIds(true),
    ErrorCounts(),
    BasePeriodIdPTS (TR_NULL_EXPRID),
    BasePeriodIdTPA (TR_NULL_EXPRID),
    exprContextIdPtr(NULL),
    loadedContextId(-1),
    sitesAtLastLoad()
{
    // ExecPrep_Stage1 depends on all of the input transaction counters
    m_ExecPrep_Stage1TT.AddTransactionCounter(patSetupPtr->GetExecPrep_Stage1TC());
    m_ExecPrep_Stage1TT.AddTransactionCounter(patSetupPtr->GetAliasMapTC());
    m_ExecPrep_Stage1TT.AddTransactionCounter(patSetupPtr->GetClockingTC());
    m_ExecPrep_Stage1TT.AddTransactionCounter(patSetupPtr->GetPinModesTC());
    m_ExecPrep_Stage1TT.AddTransactionCounter(patSetupPtr->GetPatternListTC());
    m_ExecPrep_Stage1TT.AddTransactionCounter(patSetupPtr->GetWFTRefsTC());
    m_ExecPrep_Stage1TT.AddTransactionCounter(patSetupPtr->GetPinListTC());
    m_ExecPrep_Stage1TT.AddTransactionCounter(patSetupPtr->GetExecPrep_Stage1TC());

    m_ExecPrep_Stage1bTT.AddTransactionCounter(patSetupPtr->GetAliasMapTC());
    m_ExecPrep_Stage1bTT.AddTransactionCounter(patSetupPtr->GetClockingTC());
    m_ExecPrep_Stage1bTT.AddTransactionCounter(patSetupPtr->GetPinModesTC());
    m_ExecPrep_Stage1bTT.AddTransactionCounter(patSetupPtr->GetPatternListTC());
    m_ExecPrep_Stage1bTT.AddTransactionCounter(patSetupPtr->GetWFTRefsTC());
    m_ExecPrep_Stage1bTT.AddTransactionCounter(patSetupPtr->GetPinListTC());
    m_ExecPrep_Stage1bTT.AddTransactionCounter(patSetupPtr->GetExecPrep_Stage1TC());
    m_ExecPrep_Stage1bTT.AddTransactionCounter(patSetupPtr->GetExecPrep_Stage1bTC());

    m_ExecPrep_Stage2TT.AddTransactionCounter(patSetupPtr->GetAliasMapTC());
    m_ExecPrep_Stage2TT.AddTransactionCounter(patSetupPtr->GetClockingTC());
    m_ExecPrep_Stage2TT.AddTransactionCounter(patSetupPtr->GetPinModesTC());
    m_ExecPrep_Stage2TT.AddTransactionCounter(patSetupPtr->GetPatternListTC());
    m_ExecPrep_Stage2TT.AddTransactionCounter(patSetupPtr->GetWFTRefsTC());
    m_ExecPrep_Stage2TT.AddTransactionCounter(patSetupPtr->GetPinListTC());
    m_ExecPrep_Stage2TT.AddTransactionCounter(patSetupPtr->GetExecPrep_Stage1TC());
    m_ExecPrep_Stage2TT.AddTransactionCounter(patSetupPtr->GetExecPrep_Stage1bTC());    
    m_ExecPrep_Stage2TT.AddTransactionCounter(patSetupPtr->GetExecPrep_Stage2TC());
}

// ---------------------------------------------------------------------------
// Destructor of the class.
// ---------------------------------------------------------------------------
UTL_TimingResolver::
~UTL_TimingResolver ()
{
    //
    // delete groups
    int gr_size = m_groupMaps.size();
    for (int si = 0; si < gr_size; si++)
        for (std::map<int, UTL_TRGroup*>::const_iterator m_groupMapIter = m_groupMaps[si].begin(); m_groupMapIter != m_groupMaps[si].end(); m_groupMapIter++)
            delete m_groupMapIter->second;
    for (map <int, EV_Mcl*>::const_iterator l_MclListIter = m_MclList.begin(); l_MclListIter != m_MclList.end(); ++l_MclListIter) {
        //int mcl_handle = l_MclListIter -> first;
        delete l_MclListIter -> second;
    }
    int num_local_expr = AllocExprs.LargestDefined () + 1;
    for (int local_expr_index = 0; local_expr_index < num_local_expr; local_expr_index++) {
	Expr *ee = AllocExprs[local_expr_index].dref ();
	if (ee != NULL) {
	    delete ee;
	    ee = NULL;
	    AllocExprs.Zap (local_expr_index);
	} // if (ee != NULL)
    } // for (int local_expr_index = 0; ...)
    delete exprContextIdPtr;
    BasePeriodIdPTS = TR_NULL_EXPRID;
    BasePeriodIdTPA = TR_NULL_EXPRID;
    TimingResolverStatus = UTL_TRS_INITIAL_STATE;
    // No need to delete the parent object, only Zap the pointer (should be done last in the destructor)
    ParentPatSetup.Zap ();
}

// ---------------------------------------------------------------------------
// Returns the parent PatSetup object pointer for the current timing resolver
// ---------------------------------------------------------------------------
EVO_PatSetup *UTL_TimingResolver::
GetParentPatSetup () const
{
    return UTL_FaultIfNull(ParentPatSetup.dref (), __FILE__, __LINE__);
}

// ---------------------------------------------------------------------------
// Returns the number of unique groups to resolve.
// Note: There is one group per unique timeset reference.
// ---------------------------------------------------------------------------
int UTL_TimingResolver::
NumGroups (int slice_index) const
{
    if ((slice_index >= 0) && (slice_index < m_groupMaps.size()))
        return m_groupMaps[slice_index].size();
    return 0;
}

// ---------------------------------------------------------------------------
// Returns the group object by index
// ---------------------------------------------------------------------------
const UTL_TRGroup *UTL_TimingResolver::
GetTRGroup (int group_index, int slice_index) const
{
    if ((slice_index >= 0) && (slice_index < m_groupMaps.size()) && (group_index < m_groupMaps[slice_index].size())) {
        std::map<int, UTL_TRGroup*>::const_iterator m_groupMapIter = m_groupMaps[slice_index].begin();
	std::advance(m_groupMapIter, group_index);
        if (m_groupMapIter != m_groupMaps[slice_index].end()) 
            return m_groupMapIter->second;
    }
    return NULL;
}

// ---------------------------------------------------------------------------
// Get the number of CompositeCell for the pin
// ---------------------------------------------------------------------------
int UTL_TimingResolver::
GetNumCompositeCell (int pin) const
{
    int ret = 0;
    pinGcellToCompositeCellVector::const_iterator m_gcellReqIter = m_gcellRequirementsLookup.find(pin);
    if (m_gcellReqIter != m_gcellRequirementsLookup.end())
        ret = m_gcellReqIter->second.size();
    return ret;
}

// ---------------------------------------------------------------------------
// Get the non-const CompositeCell for the pin
// ---------------------------------------------------------------------------
const UTL_CompositeCell &UTL_TimingResolver::
GetCompositeCell (int pin, int alias_rec_index) const
{
    static UTL_CompositeCell err_return(0, 0, 0, 0, 0, 0, 0);
    pinGcellToCompositeCellVector::const_iterator m_gcellReqIter = m_gcellRequirementsLookup.find(pin);
    if (m_gcellReqIter != m_gcellRequirementsLookup.end() && alias_rec_index < m_gcellReqIter->second.size())
        return (m_gcellReqIter->second[alias_rec_index]);

    UTL_ReportError (UTL_ERR_INTERNAL, "UTL_TimingResolver::GetCompositeCell attempted to get a record that does not exist");
    return (err_return);
}

const UTL_CompositeCell *UTL_TimingResolver::
FindCompositeCell (int pin, int gcellid, int &slot) const
{
    pinGcellToCompositeCellMap::const_iterator m_gcellReqIter = m_gcellRequirements.find(pin);
    if (m_gcellReqIter != m_gcellRequirements.end()) {
        gcellToCompositeCellMap::const_iterator pinGcellReqIter = m_gcellReqIter -> second.find(gcellid);
        if (pinGcellReqIter != m_gcellReqIter -> second.end()) {
            slot = std::distance(m_gcellReqIter -> second.begin(), pinGcellReqIter);
            return &(pinGcellReqIter -> second);
	}
    }
    slot = -1;
    return NULL;
}

void UTL_TimingResolver::
GetPatSelIds(int domain_id, std::set<unsigned int> &ids) const
{
    ((UTL_TimingResolver *)this) -> UpdateCombinedIds();
    ids.clear();
    if ((domain_id >= 0) && (domain_id < PatSelIdByDomain.size()))
        ids = PatSelIdByDomain[domain_id];
}

void UTL_TimingResolver::
GetPatSelIds(int domain_id, int data_ratio, std::set<unsigned int> &ids) const
{
    ((UTL_TimingResolver *)this) -> UpdateCombinedIds();
    ids.clear();
    int slice_index = TRPins.GetSliceIndex(domain_id, data_ratio);
    if ((slice_index >= 0) && (slice_index < PatSelIdBySlice.size()))
        ids = PatSelIdBySlice[slice_index];
}

void UTL_TimingResolver::
GetDirIds(int domain_id, std::set<unsigned int> &ids) const
{
    ((UTL_TimingResolver *)this) -> UpdateCombinedIds();
    ids.clear();
    if ((domain_id >= 0) && (domain_id < DirIdByDomain.size()))
        ids = DirIdByDomain[domain_id];
}

void UTL_TimingResolver::
GetDirIds(int domain_id, int data_ratio, std::set<unsigned int> &ids) const
{
    ((UTL_TimingResolver *)this) -> UpdateCombinedIds();
    ids.clear();
    int slice_index = TRPins.GetSliceIndex(domain_id, data_ratio);
    if ((slice_index >= 0) && (slice_index < DirIdBySlice.size()))
        ids = DirIdBySlice[slice_index];
}

void UTL_TimingResolver::
UpdateCombinedIds()
{
    EVO_PatSetup *patSetup = GetParentPatSetup ();
    if (CheckCombinedIds && (patSetup != NULL)) {
		// Clear and resize all the arrays
	PatSelIdByDomain.clear();
	PatSelIdBySlice.clear();
	DirIdByDomain.clear();
	DirIdBySlice.clear();
	int numDomains = patSetup->GetNumDomains();
	PatSelIdByDomain.resize(numDomains);
	DirIdByDomain.resize(numDomains);
	int numSlice = TRPins.GetNumSlices();
	PatSelIdBySlice.resize(numSlice);
	DirIdBySlice.resize(numSlice);
		// rebuild the arrays
	int num_rows = patSetup->GetNumPatternListRows();
        for (int row = 0; row < num_rows; row++) {
	    const BaseSymbol *object = patSetup->GetPatternListRowObject(row);
	    const EVO_TIPattern *TIPat = (object && object->GetType() == EV_TI_PATTERN) ? static_cast<const EVO_TIPattern *>(object) : NULL;
	    if (TIPat != NULL) {
	    	for (int domain = 0; domain < numDomains; domain++) {
		    int domainId = patSetup -> GetDomainId(domain);
		    int numLocalSlice = patSetup -> GetNumDataRatio(domain);
	    	    PatternLV *pat = TIPat -> GetGenericPatternLVI(domain);
		    if (pat != NULL) {
			// Collect the ByDomain Info

                        // Collect the Domain PatSelId Info
                        std::set<unsigned int> domainPatSelIdSupport;
                        pat->GetPatSelIdsByDomain(domainPatSelIdSupport);
                        PatSelIdByDomain[domain].insert(domainPatSelIdSupport.begin(), domainPatSelIdSupport.end());

                        // Collect the Domain DirId Info
                        std::set<unsigned int> domainDirIdSupport;
                        pat->GetDirIdsByDomain(domainDirIdSupport);
                        DirIdByDomain[domain].insert(domainDirIdSupport.begin(), domainDirIdSupport.end());

			// Collect the BySlice Info
			for (int slice = 0; slice < numLocalSlice; slice++) {
			    int dataRatio = patSetup -> GetDataRatio(domain, slice);
			    int sliceIndex = TRPins.GetSliceIndex(domainId, dataRatio);
                            UTLDigitalSlice dig_slice(domainId, dataRatio);

                            // Collect the Slice PatSelId Info
                            std::set<unsigned int> patSelIdSupport;
                            pat->GetPatSelIdsBySlice(dig_slice, patSelIdSupport);
                            PatSelIdBySlice[sliceIndex].insert(patSelIdSupport.begin(), patSelIdSupport.end());

                            // Collect the Slice DirId Info
                            std::set<unsigned int> diridSupport;
                            pat->GetDirIdsBySlice(dig_slice, diridSupport);
                            DirIdBySlice[sliceIndex].insert(diridSupport.begin(), diridSupport.end());
                        } // for (int slice = 0; ...)
                    } // if (pat != NULL)
                } // for (int domain = 0; ...)
            } // if (TIPat != NULL)
        } // for (int row = 0; ...)
	CheckCombinedIds = false;
    } // if (CheckCombinedIds && ...)
} // UTL_TimingResolver::UpdateCombinedIds()

int UTL_TimingResolver::
AllocateMclHandle()
{
    // generate a handle which will be unique across pattern setups
    int handle = (GetParentPatSetup() -> GetDigitalId() << 16) | m_nextMclHandle++;
    EV_Mcl* newMcl = new (BASE_SHARED_SHMINFO) EV_Mcl ();
    EVO_PatSetup *psPtr = GetParentPatSetup ();
    if (newMcl && psPtr) {
        EV_Mcl &psMcl = psPtr -> GetMcl ();
        newMcl->AddParent (psMcl);
        m_MclList[handle] = newMcl;
    }
    else
        UTL_ReportError (UTL_ERR_INTERNAL, "UTL_TimingResolver::AllocateMclHandle Mcl creation failed", 
                         NULL, __FILE__, __LINE__);
    return handle;
}

void UTL_TimingResolver::
DeallocateMclHandle(int mclHandle)
{
    map <int, EV_Mcl*>::iterator m_MclListIter = m_MclList.find(mclHandle);
    if (m_MclListIter != m_MclList.end())
    {
        if (m_MclListIter->second != NULL) {
            EVO_PatSetup *psPtr = GetParentPatSetup();
            if (psPtr != NULL) {
                m_MclListIter->second->DelParent (psPtr->GetMcl());
            }
            delete m_MclListIter->second;
        }
        m_MclList.erase(m_MclListIter);
    }
    else
        UTL_ReportError (UTL_ERR_INTERNAL, "UTL_TimingResolver::DeallocateMclHandle(int mclHandle) handle not found",
                         NULL, __FILE__, __LINE__);
}

void UTL_TimingResolver::
ResetMCL(int mclHandle)
{
    map <int, EV_Mcl*>::iterator m_MclListIter = m_MclList.find(mclHandle);
    if (m_MclListIter != m_MclList.end())
    {
        if (m_MclListIter->second != NULL)
            m_MclListIter->second -> Zap();	// Clear the  MCL
    }
    else
        UTL_ReportError (UTL_ERR_INTERNAL, "UTL_TimingResolver::ResetMCL(int mclHandle) handle not found", 
                         NULL, __FILE__, __LINE__);
}

EV_Mcl*  UTL_TimingResolver::
GetMcl(int mclHandle)
{
    EV_Mcl* rval = NULL;
    map <int, EV_Mcl*>::iterator m_MclListIter = m_MclList.find(mclHandle);
    if (m_MclListIter != m_MclList.end())
        rval = m_MclListIter->second;
    else
        UTL_ReportError (UTL_ERR_INTERNAL, "UTL_TimingResolver::GetMcl handle not found", 
                         NULL, __FILE__, __LINE__);
    return rval;
}


// ---------------------------------------------------------------------------------------
// Used to dump the object contents under shmem command (need to use -u option for shmem)
// ---------------------------------------------------------------------------------------
void UTL_TimingResolver::
DebugDump (FILE *fout, int indent) const
{
    fprintf (fout, "%sUTL_TimingResolver::DebugDump () for %s\n", EV_NS(BaseSharedObject::Indent (indent)), GetParentPatSetup()->GetName());
    fprintf (fout, "%sTimingResolverStatus = 0x%08x\n", EV_NS(BaseSharedObject::Indent (indent + 1)), GetStatusBits ());

    int nslice = TRPins.GetNumSlices();
    for (int si = 0; si < nslice; si++) {
	int data_ratio = 1;
	int domain_id = TRPins.GetSliceInfo(si, data_ratio);
        fprintf (fout, "%sGroups for DomainId %d, DataRatio %d:\n", EV_NS(BaseSharedObject::Indent (indent + 1)), domain_id, data_ratio);
        if (m_groupMaps.size() > si)
            for (std::map<int, UTL_TRGroup*>::const_iterator m_groupMapIter = m_groupMaps[si].begin(); m_groupMapIter != m_groupMaps[si].end(); m_groupMapIter++) {
                fprintf (fout, "%sGroupArray[%d]:\n", EV_NS(BaseSharedObject::Indent (indent + 2)), m_groupMapIter->first);
                m_groupMapIter-> second -> DebugDump (fout, indent + 3);
            }
    }
    fprintf (fout, "%sGcellRequirements:\n", EV_NS(BaseSharedObject::Indent (indent + 1)));
    for (pinGcellToCompositeCellMap::const_iterator m_gcellReqIter = m_gcellRequirements.begin(); m_gcellReqIter != m_gcellRequirements.end(); m_gcellReqIter++)
    {
        fprintf (fout, "%spin %d: { \n", EV_NS(BaseSharedObject::Indent (indent + 1)), m_gcellReqIter->first);
        for (gcellToCompositeCellMap::const_iterator gcellIter = m_gcellReqIter->second.begin(); gcellIter != m_gcellReqIter->second.end(); gcellIter++)
            gcellIter->second.DebugDump (fout, indent+2, m_gcellReqIter->first);
        fprintf (fout, "%s} \n", EV_NS(BaseSharedObject::Indent (indent + 1)));
    }
    //
    // Build a lookup array for each pin for performance in looking up the gcells
    fprintf (fout, "%sComposite cell lookup table:\n", EV_NS(BaseSharedObject::Indent (indent + 1)));
    for(auto const & pinAndCcellVector : m_gcellRequirementsLookup)
    {
        fprintf (fout, "%sCcell lookup list for pin %d=", EV_NS(BaseSharedObject::Indent (indent + 1)), pinAndCcellVector.first );
        for(UTL_CompositeCell ccell : pinAndCcellVector.second)
            fprintf (fout ,"%" __PRI64_PREFIX "x, ", ccell.GetTag()); //32_to_64_porting
    }
    fprintf (fout, "\n");


    fprintf (fout, "%sGwidRequirements:\n%s", 
             EV_NS(BaseSharedObject::Indent (indent + 1)), EV_NS(BaseSharedObject::Indent (indent + 2)));
    for(int gwid : m_gwidRequirements)
        fprintf (fout, "%d, ", gwid);
    fprintf (fout, "\n");
    fprintf (fout, "%sMasterSlaveGroup assignments: (pin,group)\n", EV_NS(BaseSharedObject::Indent (indent + 1)));
    for (map <int, int>::const_iterator m_pinToMasterSlaveGroupMapIter = m_pinToMasterSlaveGroupMap.begin(); 
        m_pinToMasterSlaveGroupMapIter != m_pinToMasterSlaveGroupMap.end(); m_pinToMasterSlaveGroupMapIter++)
    {
        if (m_pinToMasterSlaveGroupMapIter == m_pinToMasterSlaveGroupMap.begin())
            fprintf (fout, "%s", EV_NS(BaseSharedObject::Indent (indent + 1)));
        else
            fprintf (fout, ", ");
        fprintf (fout, "(%d,%d)", m_pinToMasterSlaveGroupMapIter->first, m_pinToMasterSlaveGroupMapIter->second);
    }
    fprintf (fout, "\n");

    int ii = 0;
    fprintf (fout, "%sm_nextMclHandle = %d\n", EV_NS(BaseSharedObject::Indent (indent + 1)), m_nextMclHandle);
    for (map <int, EV_Mcl*>::const_iterator l_MclListIter = m_MclList.begin(); l_MclListIter != m_MclList.end(); ++l_MclListIter, ++ii) {
        int mcl_handle = l_MclListIter -> first;
        EV_Mcl* mcl_ptr = l_MclListIter -> second;
        fprintf (fout, "%s[%2d] mcl_handle = %d (0x%08x), mcl_ptr = %p\n", EV_NS(BaseSharedObject::Indent (indent + 1)), ii, mcl_handle, mcl_handle, mcl_ptr);
        if (mcl_ptr != NULL) {
            mcl_ptr->DebugDump (fout, indent + 2);
        }
    }

    int num_local_expr = AllocExprs.LargestDefined () + 1;
    fprintf (fout, "%sNumAllocExprs = %d\n", EV_NS(BaseSharedObject::Indent (indent + 1)), num_local_expr);
    for (int local_expr_index = 0; local_expr_index < num_local_expr; local_expr_index++) {
	Expr *ee = AllocExprs[local_expr_index].dref ();
	if (ee != NULL) {
	    fprintf (fout, "%sAllocExprs[%d] = (%s)\n", EV_NS(BaseSharedObject::Indent (indent + 2)), local_expr_index, EV_NS(ee -> Id ()));
	}
    }
    fprintf (fout, "%sCurrent loaded context id %d", EV_NS(BaseSharedObject::Indent (indent)), loadedContextId);
    fprintf (fout, "%sSites at last load %s", EV_NS(BaseSharedObject::Indent (indent)), (const char *)sitesAtLastLoad.GetText());
    UTL_TimingResolver *non_const_this = (UTL_TimingResolver *)this;
    non_const_this -> NotifyEvent (UTL_WFC_DEBUG_DUMP, indent, 0); // originally this passed fout, but we can't pass a 64-bit file 
                                                                   // pointer without reworking this interface. 0 will make the dump 
                                                                   // go to stdout in all existing drivers.
}

// ---------------------------------------------------------------------------
// Status Routines
// ---------------------------------------------------------------------------
void UTL_TimingResolver::
ResetStatusBit (UTL_TimingResolverStatus bit)
{
    TimingResolverStatus = (UTL_TimingResolverStatus)(TimingResolverStatus & (~bit));
}

// ---------------------------------------------------------------------------

void UTL_TimingResolver::
SetStatusBit (UTL_TimingResolverStatus bit)
{
    TimingResolverStatus = (UTL_TimingResolverStatus)(TimingResolverStatus | (bit));
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

bool UTL_TimingResolver::
IsStatusBitNotSet (UTL_TimingResolverStatus bit) const
{
    return (((TimingResolverStatus & bit) != bit) ? true : false);
}

// ---------------------------------------------------------------------------

bool UTL_TimingResolver::
IsStatusBitSet (UTL_TimingResolverStatus bit) const
{
    return (((TimingResolverStatus & bit) == bit) ? true : false);
}

// ---------------------------------------------------------------------------

UTL_TimingResolverStatus UTL_TimingResolver::
GetStatusBits () const
{
    return (TimingResolverStatus);
}

// ---------------------------------------------------------------------------
// Prepare the timing resolver for execution
// ---------------------------------------------------------------------------
class ExecPrepError : public std::exception 
{
private:
    std::string m_msg;
public:
    ExecPrepError(EVO_PatSetup *psPtr)
    {
        ostringstream errMsg;
        errMsg << "Timing resolver has error(s) for PatternSetup '" 
               << EV_NS(psPtr ? psPtr -> GetName () : "Unknown") 
               << "'. Hardware will not be loaded. Check the advisory error message(s) for details of the problem.";
        m_msg = errMsg.str();
    }

    virtual ~ExecPrepError() throw () {}
    virtual const char* what() const throw () { return m_msg.c_str(); }
};

bool UTL_TimingResolver::
ExecPrep (bool displayError)
{
    bool exec_prep_status = true;
    try
    {
        TR_DEBUG1 (TIMING_RESOLVER, BIT_0, 0, "Enter UTL_TimingResolver::ExecPrep (displayError = %d)", displayError);
        Region_Timer rt ("UTL_TimingResolver::ExecPrep", __FILE__, __LINE__, 0);

        if (!ExecPrep_Stage2 (false)) // if there are errors we will print them in this function
            throw ExecPrepError(GetParentPatSetup());
    }
    catch (ExecPrepError &e)
    {
        exec_prep_status = false;
        SetStatusBit (UTL_TRS_HAS_ERRORS);

        // Display the error message, since the timing resolver has failed
        if (displayError)
             UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, e.what(), NULL, __FILE__, __LINE__);
    }
    TR_DEBUG2 (TIMING_RESOLVER, BIT_0, 0, "Exit  UTL_TimingResolver::ExecPrep (displayError = %d) = %d", displayError, exec_prep_status);
    return(exec_prep_status);
}

// ---------------------------------------------------------------------------
// Prepare the timing resolver for execution
// ---------------------------------------------------------------------------
bool UTL_TimingResolver::
ExecPrep_Stage1 (bool displayError)
{
    bool exec_prep_status = false;
    try
    {
        TR_DEBUG2 (TIMING_RESOLVER, BIT_0, 0, "Enter UTL_TimingResolver::ExecPrep_Stage1 for PatternSetup %s (displayError = %d)", GetParentPatSetup ()->GetName(), displayError);
        Region_Timer rt ("UTL_TimingResolver::ExecPrep_Stage1", __FILE__, __LINE__, 0);

        //
        // Rebuild the timing resolver data structures if the pat
        // pat setup definitions have changed and we have no previous error
        int data1 = m_ExecPrep_Stage1TT.IsCurrent() ? 0 : 1;
        if (!m_ExecPrep_Stage1TT.IsCurrent() && !m_ExecPrep_Stage1TT.HasError())
        {
            TR_DEBUG3 (PAT_SETUP, BIT_4, 0, "%s %s rebuilding timing resolver structs %s", GetParentPatSetup()->GetName(), __PRETTY_FUNCTION__, "m_ExecPrep_Stage1TT");

            if (!SetupTimingResolver()) 
                throw ExecPrepError(GetParentPatSetup());

            if (!ValidatePins ())
                throw ExecPrepError(GetParentPatSetup());

            if (!ValidatePinModes ())
                throw ExecPrepError(GetParentPatSetup());

            if (!ValidateTimeSets ())
                throw ExecPrepError(GetParentPatSetup());

            if (!ResolveGroups ())
                throw ExecPrepError(GetParentPatSetup());

            if (!ResolvePeriods ())
                throw ExecPrepError(GetParentPatSetup());

            exec_prep_status = true;

        }
        // Cal the drivers if the generic waveform compile did not fail
        if (!m_ExecPrep_Stage1TT.HasError())
        {
            //
            // Call the drivers even if the pattern setup was not dirty
            TR_DEBUG3 (PAT_SETUP, BIT_4, 0, "%s %s notify data1 %d", GetParentPatSetup()->GetName(), __PRETTY_FUNCTION__, data1);        
            if (exprContextIdPtr != NULL) {
                delete exprContextIdPtr;		// This has to be deleted before the drivers are called for Resolve
                exprContextIdPtr = NULL;
            }
            // Reset the error flag (if set), before Notify
            NotifyEvent (UTL_WFC_RESOLVE_EVENT, data1);
            if (IsStatusBitSet (UTL_TRS_EXTERNAL_ERROR))
                throw ExecPrepError(GetParentPatSetup());
        
            m_ExecPrep_Stage1TT.MakeCurrent();
            ResetStatusBit (UTL_TRS_HAS_ERRORS);
        }
    }
    catch (ExecPrepError &e)
    {
        exec_prep_status = false;
        SetStatusBit (UTL_TRS_HAS_ERRORS);
        m_ExecPrep_Stage1TT.FlagError();

        // Display the error message, since the timing resolver has failed
        if (displayError)
            UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, e.what(), NULL, __FILE__, __LINE__);
    }
    TR_DEBUG3 (TIMING_RESOLVER, BIT_0, 0, "Exit  UTL_TimingResolver::ExecPrep_Stage1 for PatternSetup %s (displayError = %d) = %d", EV_NS(GetParentPatSetup()->GetName()), displayError, exec_prep_status);
    return(exec_prep_status);
}

bool UTL_TimingResolver::
ExecPrep_Stage1b (bool displayError)
{
    bool exec_prep_status = true;
    try
    {
        TR_DEBUG2 (TIMING_RESOLVER, BIT_0, 0, "Enter UTL_TimingResolver::ExecPrep_Stage1b for PatternSetup %s (displayError = %d)", GetParentPatSetup ()->GetName(), displayError);
        Region_Timer rt ("UTL_TimingResolver::ExecPrep_Stage1b", __FILE__, __LINE__, 0);

        //
        // Rebuild the timing resolver data structures if the pat
        // pat setup definitions have changed and we have no previous error
        int data1 = m_ExecPrep_Stage1bTT.IsCurrent() ? 0 : 1;
	
        // Cal the drivers if the generic waveform compile did not fail
        if (m_ExecPrep_Stage1TT.IsCurrent())
        {
            //
            // Call the drivers even if the pattern setup was not dirty
            TR_DEBUG3 (PAT_SETUP, BIT_4, 0, "%s %s notify data1 %d", GetParentPatSetup()->GetName(), __PRETTY_FUNCTION__, data1);        

            // Reset the error flag (if set), before Notify
            NotifyEvent (UTL_WFC_POST_RESOLVE_EVENT, data1);
            if (IsStatusBitSet (UTL_TRS_EXTERNAL_ERROR))
                throw ExecPrepError(GetParentPatSetup());
        
            m_ExecPrep_Stage1bTT.MakeCurrent();
            ResetStatusBit (UTL_TRS_HAS_ERRORS);
        }
    }
    catch (ExecPrepError &e)
    {
        exec_prep_status = false;
        SetStatusBit (UTL_TRS_HAS_ERRORS);
        m_ExecPrep_Stage1bTT.FlagError();

        // Display the error message, since the timing resolver has failed
        if (displayError)
            UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, e.what(), NULL, __FILE__, __LINE__);
    }
    
    TR_DEBUG3 (TIMING_RESOLVER, BIT_0, 0, "Exit  UTL_TimingResolver::ExecPrep_Stage1b for PatternSetup %s (displayError = %d) = %d", EV_NS(GetParentPatSetup()->GetName()), displayError, exec_prep_status);
    return(exec_prep_status);
}

bool UTL_TimingResolver::
ExecPrep_Stage2 (bool displayError)
{
    bool exec_prep_status = true;
    try
    {
        TR_DEBUG2 (TIMING_RESOLVER, BIT_0, 0, "Enter UTL_TimingResolver::ExecPrep_Stage2 for PatternSetup %s (displayError = %d)", GetParentPatSetup ()->GetName(), displayError);
        Region_Timer rt (__PRETTY_FUNCTION__, __FILE__, __LINE__, 0);

        // if stage 1b didn't fail, then it should be current, so print an error. If stage 1b had an error, then no need to print an error.
        if (!m_ExecPrep_Stage1bTT.IsCurrent() && !m_ExecPrep_Stage1bTT.HasError())
        {
            EV_String errorStr;
            errorStr.sprintf ("Error detected while trying to compile waveforms for PatternSetup '%s'. Timing resolve stage 1b is dirty.", EV_NS(GetParentPatSetup () -> GetName ()));
            UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errorStr.getString (), NULL, __FILE__, __LINE__);
        }
        if (m_ExecPrep_Stage1bTT.IsCurrent())
        {
            EVP_PatternGroup* pg = GetParentPatSetup () -> GetCpgid ().GetPatternGroup();
            if (pg)
                pg->UnlockPerPinRequirements(); // per-pin requirements are only available for stage 2

            int data1 = m_ExecPrep_Stage2TT.IsCurrent() ? 0 : 1;
            TR_DEBUG3 (PAT_SETUP, BIT_4, 0, "%s %s notify data1 %d", GetParentPatSetup()->GetName(), __PRETTY_FUNCTION__, data1);        

            // Reset the error flag (if set), before Notify
            NotifyEvent (UTL_WFC_COMPILE_EVENT, data1);
            if (IsStatusBitSet (UTL_TRS_EXTERNAL_ERROR))
                throw ExecPrepError(GetParentPatSetup());

            MakeReadyInstrumentRows ();
            if (IsStatusBitSet (UTL_TRS_EXTERNAL_ERROR))
                throw ExecPrepError(GetParentPatSetup());

            if (!BuildExprContextId ())
                throw ExecPrepError(GetParentPatSetup());

            m_ExecPrep_Stage2TT.MakeCurrent();
            ResetStatusBit (UTL_TRS_HAS_ERRORS);
        }
    }
    catch (ExecPrepError &e)
    {
        exec_prep_status = false;
        SetStatusBit (UTL_TRS_HAS_ERRORS);
        m_ExecPrep_Stage2TT.FlagError();

        // Display the error message, since the timing resolver has failed
        if (displayError)
            UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, e.what(), NULL, __FILE__, __LINE__);
    }
    EVP_PatternGroup* pg = GetParentPatSetup () -> GetCpgid ().GetPatternGroup();
    if (pg)
        pg->UnlockPerPinRequirements(); // per-pin requirements are only available for stage 2

    TR_DEBUG3 (TIMING_RESOLVER, BIT_0, 0, "Exit  UTL_TimingResolver::ExecPrep_Stage2 for PatternSetup %s (displayError = %d) = %d", EV_NS(GetParentPatSetup()->GetName()), displayError, exec_prep_status);    return exec_prep_status;
}

// ---------------------------------------------------------------------------
// Do the execution of timing resolver (loading of hardware for its setup)
// ---------------------------------------------------------------------------
bool UTL_TimingResolver::
Execute ()
{
    TR_DEBUG0 (TIMING_RESOLVER, BIT_0, 0, "Enter UTL_TimingResolver::Execute ()");
    bool status = true;

    if (!m_ExecPrep_Stage1TT.IsCurrent() || !m_ExecPrep_Stage2TT.IsCurrent())
    {
        EV_String errorStr;
        errorStr.sprintf ("Error detected while trying to load LowSpeed definition for PatternSetup '%s'. Timing has not been resolved.", EV_NS(GetParentPatSetup () -> GetName ()));
        UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errorStr.getString (), NULL, __FILE__, __LINE__);
        status = false;
    }
    // Load the hardware with timing resolver requirements
    if (status == true) {
    	EV_CURTP -> SetActiveDigitalTypes(TRPins.GetMasterClockMask());
	status = Load ();
	if (status == false) {
	    EV_String errorStr;
	    errorStr.sprintf ("Error detected while trying to load LowSpeed definition for PatternSetup '%s'. Hardware will not be loaded. Check the advisory error message(s) for details of the problem.", EV_NS(GetParentPatSetup () -> GetName ()));
        UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errorStr.getString (), NULL, __FILE__, __LINE__);
	} // if (status == false)
    } // if (status == true)

    TR_DEBUG1 (TIMING_RESOLVER, BIT_0, 0, "Exit  UTL_TimingResolver::Execute () = %d", status);
    return (status);
} // UTL_TimingResolver::Execute ()

void UTL_TimingResolver::
AddCarePin(int pin)
{
   CarePins.insert(pin);
}

static std::vector<UTL::PinML> EV_CachedMaskedPins;
static std::vector<int> EV_CachedCarePinTC;

static void Set_EV_CachedMaskedPins(int value)
{
    int sectionNum = 0;
#if defined(PHASE_EXEC_LIB)
    sectionNum = UTLRuntimeSupport::GetActiveSection();
    if ( sectionNum < 0 ) {
       sectionNum = 0;
    }
#endif // #if defined(PHASE_EXEC_LIB)
    if (EV_CachedMaskedPins.size() <= sectionNum) {
        EV_CachedMaskedPins.resize(sectionNum + 1, UTL::UTL_VOID);
    }
    EV_Pgid pgid(value);
    if (pgid.Valid())
        EV_CachedMaskedPins[ sectionNum ] = UTL_GetPinMLFromPgid(value);
    else
        EV_CachedMaskedPins[ sectionNum ] = UTL::UTL_VOID;
}

static int Get_EV_CachedMaskedPins ()
{
    int sectionNum = 0;
#if defined(PHASE_EXEC_LIB)
    sectionNum = UTLRuntimeSupport::GetActiveSection();
    if ( sectionNum < 0 ) {
       sectionNum = 0;
    }
#endif // #if defined(PHASE_EXEC_LIB)
    int ret_value = TR_NULL_GROUP;
    if ((sectionNum < EV_CachedMaskedPins.size()) && EV_CachedMaskedPins[ sectionNum ].Valid()) {
        ret_value = UTL_GetPgidFromPinML(EV_CachedMaskedPins[ sectionNum ]);
    }
    return (ret_value);
}

// ---------------------------------------------------------------------------
// Returns the cached Masked Pins
// ---------------------------------------------------------------------------
int UTL_TimingResolver::
GetMaskUntestedPins () const
{
    Region_Timer rt2 (__PRETTY_FUNCTION__, __FILE__, __LINE__, 0);
    int rval = Get_EV_CachedMaskedPins();

    if (CarePins.empty())
        return TR_NULL_GROUP; // no care pins, return empty Pgid
    //
    // Convert care pins to a vector, it is already sorted
    vector<int> care_pins_sorted(CarePins.begin(), CarePins.end());
    //
    // Get the masked pins into a vector
    int size = 0;
    EV_Pgid mpgid(Get_EV_CachedMaskedPins());
    const int *mpgid_pins = mpgid.Valid() ? mpgid.GetPinList(size) : NULL;

    if (mpgid_pins && size > 0)
    {   // valid EV_CachedMaskPins
        //
        // sort the masked pins
        vector<int> cached_pins_sorted(mpgid_pins, mpgid_pins+size);
        sort(cached_pins_sorted.begin(), cached_pins_sorted.end());
        //
        // size the vector of merged pins appropriately
        int merge_size = min(cached_pins_sorted.size(), care_pins_sorted.size());
        vector<int> merged_pins(merge_size);
        //
        // take an intersection of the two pin vectors
        vector<int>::const_iterator it = set_intersection (cached_pins_sorted.begin(), cached_pins_sorted.end(),
                          care_pins_sorted.begin(), care_pins_sorted.end(),
                          merged_pins.begin());

        merged_pins.resize(it - merged_pins.begin());
        //
        // Get a pgid.
        rval = UTLTempPgidCache::GetInstance()->GetPgid(merged_pins);
    }
    else // EV_CachedMaskPins is invalid, return care pins pgid.
    {
        rval = UTLTempPgidCache::GetInstance()->GetPgid(care_pins_sorted);
    }

#if 0
   EVO_PatSetup *patSetup = GetParentPatSetup();
   Expr *ee = GetLocalExpr(CarePinExpr);
   if ((patSetup != NULL) && (ee != NULL)) {			// both should always be valid or there is a bug in the software
      int psid = patSetup -> GetDigitalId();
      if (psid >= EV_CachedCarePinTC.size())
         EV_CachedCarePinTC.resize(psid+1, -1);
      if (EV_CachedCarePinTC[psid] != CarePinTransactionCount) { 		// rebuild care pin group
         if (!CarePins.empty()) {
            std::string str;
            for (int ii = 0; ii < CarePins.size(); ii++) {
               EV_Pgid pgid(CarePins[ii]);
               if (pgid.IsPin()) {
                   if (str.size() > 0)
                      str += "+";
                   str += pgid.GetName();
               }
            }
            ee -> Change(str.c_str()); 
         }
         EV_CachedCarePinTC[psid] = CarePinTransactionCount;
      }
      EV_Pgid cpgid(ee -> GetPgid());
      if (cpgid.Valid()) {
         EV_Pgid mpgid(Get_EV_CachedMaskedPins());
         if (mpgid.IsPin()) {
            if (mpgid <= cpgid)
               return mpgid;
            return EV_Pgid();
         }
         else if (mpgid.IsGroup()) {
            EV_Pgid tpgid = EV_CURTP -> ev_GetCachedPgid();
            tpgid.Copy(mpgid);
            tpgid *= cpgid;
            return tpgid; 
         }
         else
            return cpgid;
      }
   }
#endif
   return rval;
}

// ---------------------------------------------------------------------------
// Mask the pins which are not under test. Only pins_under_test are enabled.
// ---------------------------------------------------------------------------
bool UTL_TimingResolver::
MaskUntestedPins (int32 pins_under_test)
{
    TR_DEBUG1 (TIMING_RESOLVER, BIT_0, 0, "Enter UTL_TimingResolver::MaskUntestedPins (pins_under_test = %d)", pins_under_test);

    bool status = true;

    if (UTL_CTestValidatePins((int)pins_under_test, "MaskUntestedPins()")) {
        Set_EV_CachedMaskedPins (pins_under_test);
        NotifyEvent (UTL_WFC_TESTPIN_EVENT);
        if (IsStatusBitSet (UTL_TRS_EXTERNAL_ERROR))
            status = false;
    }
    else {
        status = false;
    }

    TR_DEBUG2 (TIMING_RESOLVER, BIT_0, 0, "Exit  UTL_TimingResolver::MaskUntestedPins (pins_under_test = %d) = %d", pins_under_test, status);
    return (status);
}

// ---------------------------------------------------------------------------
// Create a composite cell on the fly for debug tool usage. Warning: since this
// is only for debug tool usage, only some of the fields have valid values.
// Don't try to pass this composite cell into the drivers.
// So far this is called only when a dash alias produces an alias/wftref combination
// that isn't otherwise in the pattern.
// ---------------------------------------------------------------------------
UTL_CompositeCell UTL_TimingResolver::
MakeCompositeCell(int pin_pgid, int gcellid) const
{
    EVP_GCellID id (gcellid);
    char alias = id.GetAlias(pin_pgid);
    EV_WFTNameId wftnameid = id.GetWFTNameId(pin_pgid);
    int aliasid = id.GetAliasId(pin_pgid);

    const EVO_PatSetup *psPtr = GetParentPatSetup ();
    const EV_Clocking *clocking = psPtr->GetClockingControl();
    int pmrId = -1;
    int groupid = -1;

    int wf_idx = clocking -> GetWaveformIndex (wftnameid);
    const UNO_WaveformTable *wfset = clocking-> GetWaveformTablePtr (wf_idx, EV_Pgid(pin_pgid));
    const UNO_WaveformRow *row = wfset ? wfset->FindRow(pin_pgid, alias) : NULL; // Return matching MainRow / SubRow
    int timingid = row ? row->GetUid() : EV_INVALID_TSRID;
    int lowspeedid = -1;
    int aliasgroupid = -1;
    return UTL_CompositeCell (gcellid, groupid, aliasid, timingid, lowspeedid, alias, aliasgroupid);
}

// ---------------------------------------------------------------------------
// Virtual method for returning the timing information for each GCell
// ---------------------------------------------------------------------------
bool UTL_TimingResolver::
GetTimingInfoPerGCell (EV_Pgid pin, const VIntArray &pin_gcells, EVw_TimesetArray &pin_timesets) const
{
    int status = true;

    pin_timesets.Zap();

    if ((!pin.Valid()) || (!pin.IsPin()))
        return false; // pin not valid

    int gcells_max_index = pin_gcells.LargestDefined () + 1;
    if (gcells_max_index > 0)
    {
	const UNO_AliasMap *aliasMap = GetParentPatSetup() -> GetAliasMap(pin);
        if (!aliasMap)
            return false;
        pin_timesets.Config(gcells_max_index);

        pinGcellToCompositeCellMap::const_iterator pinGcellMapIter = m_gcellRequirements.find((int)pin);
        if (pinGcellMapIter == m_gcellRequirements.end())
            return false; // pin not found

        const gcellToCompositeCellMap &pinGcellMap = pinGcellMapIter->second;
        for (int gcell_idx = 0; gcell_idx < gcells_max_index; gcell_idx++)
        {
            gcellToCompositeCellMap::const_iterator pinGcellMapIter = pinGcellMap.find(pin_gcells[gcell_idx]);
            if (pinGcellMapIter != pinGcellMap.end())
            {
                const UTL_CompositeCell &ccell = pinGcellMapIter->second;
                status &= ccell.GetTimingInfo (aliasMap, &(pin_timesets.GetData ()[gcell_idx]));
            }
            else // Ccell not found, make it on the fly
            {
                UTL_CompositeCell ccell = MakeCompositeCell(pin, pin_gcells[gcell_idx]);
                status &= ccell.GetTimingInfo (aliasMap, &(pin_timesets.GetData ()[gcell_idx]));
            }
        }
    }
    TR_DEBUG0 (WFCOMPILER, BIT_5, 0, "Exit GetTimingInfoPerGCell__vtl(retval = FALSE)");
    return status;
}


    struct PatternTransition2
    {
        std::string m_patName;
        int m_from;
        int m_to;
        int m_trVec;
        PatternTransition2 (std::string patName, int from, int to, int trVec) :
    m_patName(patName), m_from(from), m_to(to), m_trVec(trVec)
    {
    }
    };
    typedef vector<PatternTransition2> PatternTransitionArray2;
     typedef std::map<int, PatternTransitionArray2 > PatternTransitionTable2;
static PatternTransitionTable2 patternTransitions2;

// -------------------------------------------
//	TimingValidate ()         
// -------------------------------------------
void UTL_TimingResolver::
AddTransition (int pin, string patName, int from, int to, int trVec)
{
    PatternTransition2 trans(patName, from, to, trVec);
    PatternTransitionArray2& transArray = patternTransitions2[pin];
    transArray.push_back (trans);
}

bool UTL_TimingResolver::
GetTransition(int pin, int index, string &patName, int &from, int &to, int &trVec) const
{
    PatternTransitionTable2::const_iterator ptIter = patternTransitions2.find(pin);
    if (ptIter != patternTransitions2.end())
    {
        const PatternTransitionArray2 &ptArray = ptIter->second;
        if (index >= 0 && index < ptArray.size())
        {
            PatternTransition2 tr = ptArray[index];
            patName = tr.m_patName;
            from = tr.m_from;
            to = tr.m_to;
            trVec = tr.m_trVec;
            return true;
        }
    }
    return false;
}

int UTL_TimingResolver::
GetNumTransitions(int pin) const
{
    PatternTransitionTable2::const_iterator ptIter = patternTransitions2.find(pin);
    if (ptIter != patternTransitions2.end())
    {
        return ptIter->second.size();
    }
    else
        return 0;
}


bool UTL_TimingResolver::
TimingValidate(EVW_TValOutputMode /*mode*/, EVC_HeaderType header_type, unsigned int indent) const
{
    EVw_TVPatTransArray PatInfo;        /* Array of patterns and their info */
    bool retval = true;
    UTL_TimingResolver *non_const_this = (UTL_TimingResolver *)this;

    EVO_PatSetup *patSetup = GetParentPatSetup();
    // UDIG, temp.        if (TimingResolverStatus != UTL_TRS_VIRGIN_STATE) {
    // UDIG, temp.            EV_WARNING1( FALSE, "Timing for Pattern Setup object %s is not resolved. Cannot continue Timing Validate.", patSetup->GetName());
    // UDIG, temp.            return false;
    // UDIG, temp.        }
    //
    //
    //  Get the list of patterns from the PatternSetup
    patternTransitions2.clear();
    int num_rows = patSetup->GetNumPatternListRows();
    for (int row = 0; row < num_rows; row++)
    {
        EVO_PatSetup *patSetup = GetParentPatSetup();
        //
        // PAR UDIG TBD - do we need do timing validate per domain or
        // is it ok to just lump them all together?
        int numDomains = patSetup->GetNumDomains();
        for (int domainId = 0; domainId < numDomains; domainId++)
        {
            EV_Pgid ps_pgid = (patSetup) ? patSetup->GetPatSetupPgid() : EV_Pgid();
            if (ps_pgid.Valid())
            {
//                UTL_CachedTVInfo.PreSize(ps_pgid.Largest());
                evPinIterator pin_iter(ps_pgid);
                const BaseSymbol *object = patSetup->GetPatternListRowObject(row);
                const EVO_TIPattern *TIPat = (object && object->GetType() == EV_TI_PATTERN) ? static_cast<const EVO_TIPattern *>(object) : NULL;
                PatternLV *pat = TIPat ? TIPat->GetGenericPatternLVI(domainId) : NULL;
                if (!pat)
                    continue;

                PatInfo.AddPattern(pat);
                pin_iter.Start();
                for (EV_Pgid pin = pin_iter.Next(); !pin_iter.Done(); pin = pin_iter.Next())
                {
                    // add pattern transitions
                    int patIdx = PatInfo.NumPatterns() - 1;
                    int from = 0, to = 0;
                    PatInfo.TranslateGCells(patIdx, pin);
                    EVw_TVPatTrans& tv = PatInfo[patIdx];
                    int ntrans = tv.GetNumTransitions(pin);
                    for (int tr = 0; tr < ntrans; tr++)
                        if (tv.GetTransition(pin, tr, from, to))
                        {
                            string patName = pat->GetName();
                            EVP_GCellID fromGcellId(from, EVP_ID_GCellID);
                            EVP_GCellID toGcellId(to, EVP_ID_GCellID);
                            int trVec = pat->GetTransitionLocation(pin, fromGcellId, toGcellId);
                            non_const_this->AddTransition(pin, patName, from, to, trVec);
                        }
                }
                TR_DEBUG1(TIMING_RESOLVER, BIT_4, FALSE, " Timing Resolver Timing Validate: Adding Pattern %s ",
                          EV_NS(pat->GetName()));
            }
        }
    }
    //
    // Print header
    char buff[1024];
    char tester_type[1024] = "Unknown";
    FILE *fp = stdout;

    if (fp != NULL)
    {
        //
        // Print Program Validate Header
        int show_header = 0;
        if (header_type == EVC_HEADER_ON || header_type == EVC_HEADER_ON_ERROR)
        {
            EVO_FlowNode *curr_flow = EV_CURTP->GetActiveEVOFlowNode();
            if (curr_flow != NULL)
                curr_flow->DisplayProgramValidateHeader(fp, indent);

            sprintf(buff, "Timing Validation Report for Pattern Setup: %s.",
                    EV_NS(patSetup->GetName()));
            fprintf(fp, "\n\n%s%s", EV_NS(BaseSharedObject::Indent(indent)), EV_NS(buff));
            int length = strlen(buff);
            memset(buff, '-', length);
            buff[length] = '\0';
            fprintf(fp, "\n%s%s", EV_NS(BaseSharedObject::Indent(indent)), EV_NS(buff));
            fprintf(fp, "\n\n%s%s\n", EV_NS(BaseSharedObject::Indent(indent)), EV_NS(tr_gettime()));
            show_header = 1;
        }
        non_const_this->NotifyEvent(UTL_WFC_VALIDATE_EVENT, indent, show_header);
        fflush(fp);  // Flush out the output before calling physical driver to display its content
        if (IsStatusBitSet(UTL_TRS_EXTERNAL_ERROR))
            retval = false;
    }
    return (retval);
}

bool UTL_TimingResolver::
GetCompileInfo (const EV_Pgid &pgid_arg) const
{
      FILE *fp = stdout;

      if (!UTL_CTestValidatePins((int)pgid_arg, "GetCompileInfo()")) {
          return false;
      }

      EV_Pgid pgid = pgid_arg;
      EVO_PatSetup *patSetup = GetParentPatSetup();
  
      char buff[1024];
      if (patSetup) {
// UDIG, temp.          if (TimingResolverStatus != UTL_TRS_VIRGIN_STATE) {
// UDIG, temp.              EV_WARNING1( FALSE, "Timing for Pattern Setup object %s is not resolved. Cannot continue Tester Resource Report.", patSetup->GetName());
// UDIG, temp.              return false;
// UDIG, temp.          }
  
          sprintf (buff, "Timing Report for Pattern Setup: %s.",
                   EV_NS(patSetup->GetName()));
  
          if (pgid.Valid() == FALSE)
              pgid = patSetup->GetPatSetupPgid();
      }
      fprintf (fp, "\n\n%s", EV_NS(buff));
      int length = strlen (buff);
      memset (buff, '-', length);
      buff[length] = '\0';
      fprintf (fp, "\n%s", EV_NS(buff));
      fprintf (fp, "\n\n%s\n", EV_NS(tr_gettime ()));
  
      //
      // Print the list of pins requested by the resource report
      evPinIterator pin_iter( pgid );
      pin_iter.Start();
      bool first = true, firstNewLine = false;
      const int MAX_LINE = 100;
      const int pin_indent = 24; // pins start 24 columns in, after "Timing Report for pins: "
      int line_length = pin_indent;
      for( EV_Pgid pin = pin_iter.Next(); !pin_iter.Done(); pin = pin_iter.Next() )
      {
          int pinNameLength = strlen(EV_NS(pin.GetName())) + 2; // add 2 for ", "
          line_length += pinNameLength;
          if (line_length > MAX_LINE)
          {
              fprintf (fp, "\n                        ");
              line_length = pin_indent + pinNameLength;
              firstNewLine = true;
          }
          if (first)
              fprintf (fp, "%s%s", ("\nTiming Report for pins: "), EV_NS(pin.GetName()));
          else if (firstNewLine)
              fprintf (fp, "%s", EV_NS(pin.GetName()));
          else
              fprintf (fp, ", %s", EV_NS(pin.GetName()));
          first = false;
          firstNewLine = false;
      }
      if (first == false)
          fprintf (fp, "\n");
      fflush(fp);  // Flush out the output before calling physical driver to display its content

      UTL_TimingResolver *non_const_this = (UTL_TimingResolver *)this;
      non_const_this -> NotifyEvent (UTL_WFC_REPORT_EVENT, pgid);
      if (IsStatusBitSet (UTL_TRS_EXTERNAL_ERROR))
          return false;

      return true;
}   

//EVP_TValInfoArray UTL_TimingResolver::UTL_CachedTVInfo; // cached transition info for access from the hw driver
bool UTL_TimingResolver::UTL_TVInfoValid = false;       // valid flag for UTL_CachedTVInfo


// ---------------------------------------------------
//  Error count support
// ---------------------------------------------------
int UTL_TimingResolver::
IncrementErrorCount(int hw_type)
{
    std::map<int, int>::iterator it1 = ErrorCounts.find(hw_type);
    if (it1 == ErrorCounts.end())
        ErrorCounts[hw_type] = 1;
    else {
       it1 -> second++;
       return it1 -> second;
    }
    return 1;
}

int UTL_TimingResolver::
GetErrorCount(int hw_type) const
{
    std::map<int, int>::const_iterator it1 = ErrorCounts.find(hw_type);
    if (it1 != ErrorCounts.end())
        return it1 -> second;
    return 0;
}


// ---------------------------------------------------------------------------
// Method to do the Setup of the timing resolver (1st step for resolver)
//   - Validate the pattern inputs with the timeset definitions
// ---------------------------------------------------------------------------
bool UTL_TimingResolver::
SetupTimingResolver ()
{
    TR_DEBUG0 (TIMING_RESOLVER, BIT_0, 0, "Enter UTL_TimingResolver::SetupTimingResolver ()");
    bool setup_status = true;
    const EVO_PatSetup *parentPatSetupPtr = GetParentPatSetup ();
    const EV_Clocking *clocking = parentPatSetupPtr -> GetClockingControl ();
    TRPins.Rebuild();
    int num_slice = TRPins.GetNumSlices();
    std::vector<std::map<int, UTL_TRGroup*> > m_newGroupMaps; // map from WFTNameId to pointer to its group

    m_newGroupMaps.resize(num_slice);

    // Step 1 : Iterate through the WFTIds of the parent PatSetup object and create unique group per WFTId
    int data_ratio = 1;
    for (int si = 0; si < num_slice; si++) {
        int domain_id = TRPins.GetSliceInfo(si, data_ratio);
        vector<EV_WFTid> wftids = parentPatSetupPtr->GetWFTIds(domain_id, data_ratio);
        for (vector<EV_WFTid>::const_iterator wftidsIter = wftids.begin(); wftidsIter != wftids.end(); wftidsIter++) {
            int wftidIdx = (int)(*wftidsIter);
            //EV_WFTNameId nameId = wftidsIter->GetWFTNameId ();
            EV_WFTData *wftdata = wftidsIter->GetData();
            int did = (wftdata != NULL) ? wftdata -> GetSegmentId() : 0;
            int slice_index = TRPins.GetSliceIndex(did, wftidsIter->GetDataRatio());
            if (slice_index < 0) // slice not found
                continue;

            bool found_existing = false;
            if (slice_index < m_groupMaps.size()) {
                std::map<int, UTL_TRGroup*>::iterator m_groupMapIter = m_groupMaps[slice_index].find(wftidIdx);
                if (m_groupMapIter != m_groupMaps[slice_index].end()) {
                    m_newGroupMaps[slice_index].insert (*m_groupMapIter); // add group to the new list
                    m_groupMaps[slice_index].erase(m_groupMapIter); // remove group from the old list
                    found_existing = true;
                }
            }
            if (!found_existing)
            {
                std::map<int, UTL_TRGroup*>::iterator m_newGroupMapIter = m_newGroupMaps[slice_index].find(wftidIdx);
                if (m_newGroupMapIter == m_newGroupMaps[slice_index].end())
                    m_newGroupMaps[slice_index][wftidIdx] = new UTL_TRGroup (this, parentPatSetupPtr, *wftidsIter, slice_index);
            }
        }
    }

    // Step 2 : Exception to normal TimeSet references. Check for reserved WFTNameId "-" usage.
    // NOTE: The following logic has been commented out, since its not correct for data ratio > 1 digital slices
//     if (parentPatSetupPtr -> GetStatus () & EV_PS_PeriodDashUsage) {
//         EV_Cpgid cpgid = parentPatSetupPtr -> GetCpgid ();
//         EV_WFTNameId DashPeriodNameId (EVs_TS_PERIOD_DASH, cpgid);
//         int wftidIdx = -1; // PAR UDIG TBD - what is the proper wftid for the dash alias?
//         EV_WFTid DashWFTid = parentPatSetupPtr -> GetWFTid (DashPeriodNameId);
//         if (DashWFTid.Valid ()) {
//             for (int si = 0; si < num_slice; si++) {
//                 bool found_existing = false;
//                 if (si < m_groupMaps.size()) {
//                     std::map<int, UTL_TRGroup*>::iterator m_groupMapIter = m_groupMaps[si].find(wftidIdx);
//                     if (m_groupMapIter != m_groupMaps[si].end()) {
//                         m_newGroupMaps[si].insert (*m_groupMapIter); // add group to the new list
//                         m_groupMaps[si].erase(m_groupMapIter); // remove group from the old list
//                         found_existing = true;
//                     }
//                 }
//                 if (!found_existing)  // create a new group
//                     m_newGroupMaps[si][wftidIdx] = new UTL_TRGroup (this, parentPatSetupPtr, DashPeriodNameId, si);
//             }
//         } // if (DashWFTid.Valid ())
//     } // if (parentPatSetupPtr -> GetStatus () & EV_PS_PeriodDashUsage)

    // Step 3 : Remove the unused old groups
    int si = 0;
    for (si = 0; si < m_groupMaps.size(); si++) {
        if (m_groupMaps[si].size() > 0) {
            for (std::map<int, UTL_TRGroup*>::const_iterator m_groupMapIter = m_groupMaps[si].begin(); m_groupMapIter != m_groupMaps[si].end(); m_groupMapIter++)
                delete m_groupMapIter->second;
            m_groupMaps[si].clear();
        }
    }
    m_groupMaps.clear();

    // Step 4 : set GroupIds into Groups
    for (si = 0; si < m_newGroupMaps.size(); si++) {
        int index = 0;
        for (std::map<int, UTL_TRGroup*>::iterator m_groupMapIter = m_newGroupMaps[si].begin(); m_groupMapIter != m_newGroupMaps[si].end(); m_groupMapIter++) {
            if (m_groupMapIter -> second != NULL)
                m_groupMapIter -> second -> SetGroupId(index);
            index++;
        }
    }

    // copy the new map into the object
    m_groupMaps = m_newGroupMaps;

    TR_DEBUG1 (TIMING_RESOLVER, BIT_0, 0, "Exit  UTL_TimingResolver::SetupTimingResolver () = %d", setup_status);
    return(setup_status);
}

// ---------------------------------------------------------------------------
// Method to do the Groups Resolve of the timing resolver (2nd step for resolver)
// ---------------------------------------------------------------------------
bool UTL_TimingResolver::
ResolveGroups ()
{
    TR_DEBUG0 (TIMING_RESOLVER, BIT_0, 0, "Enter UTL_TimingResolver::ResolveGroups ()");
    bool resolve_status = true;
    pinGcellToCompositeCellMap newGcellRequirements;
    std::set<int> newGwidRequirements;
    CarePins.clear(); // CarePins will be filled in by ResolveGroupPatternRequirements
    CarePinTransactionCount++;
    int num_slice = TRPins.GetNumSlices();
    for (int si = 0; si < num_slice; si++) {
        for (auto m_groupMapIter = m_groupMaps[si].begin(); m_groupMapIter != m_groupMaps[si].end(); m_groupMapIter++)
            resolve_status &= m_groupMapIter -> second -> ResolveGroupPatternRequirements (newGcellRequirements, newGwidRequirements);
    // if requirements have changed, set dirty bit and save the new requirements
        if (newGcellRequirements != m_gcellRequirements || newGwidRequirements != m_gwidRequirements) {
            m_gcellRequirements = newGcellRequirements;
            //
            // Build a lookup array for each pin for performance in looking up the gcells
            m_gcellRequirementsLookup.clear();
            for(const auto & pinAndGcellMap : m_gcellRequirements)
            {
                for(const auto & gcellAndCompositeCell : pinAndGcellMap.second)
                    m_gcellRequirementsLookup[pinAndGcellMap.first].push_back (gcellAndCompositeCell.second);
            }
            m_gwidRequirements = newGwidRequirements;
            GenerateMasterPinLookups();
        }
    }

    TR_DEBUG1 (TIMING_RESOLVER, BIT_0, 0, "Exit  UTL_TimingResolver::ResolveGroups () = %d", resolve_status);
    return (resolve_status);
}

//
// This function examines the requirements for each pin to determine which can be grouped up for
// master / slave relationships. It generates an ID for each unique combination of pattern requirements
void UTL_TimingResolver::
GenerateMasterPinLookups()
{
    typedef set<int64> PatternRequirements; // the pattern requirements for a pin are expressed as a set of Tags
                                            // generated from the composite cells' GroupId, AliasId, TimingId and 
                                            // LowSpeedId fields. Using a set is handy because it weeds out duplicates
                                            // and sorts the list, but it is somewhat slower than a vector
    //
    // This is a map from the pgid to the pattern requirements for that pin.
    map < int, PatternRequirements > PinToRequirementsMap;
    //
    // First add all gcell requirements to the per pin map
    for (pinGcellToCompositeCellMap::iterator m_gcellRequirementsIter = m_gcellRequirements.begin(); 
          m_gcellRequirementsIter != m_gcellRequirements.end(); m_gcellRequirementsIter++)
    {
        int pin = m_gcellRequirementsIter->first; // the key for this map is the pgid
        gcellToCompositeCellMap &gcellMap = m_gcellRequirementsIter->second; // the value for this map is a map from gcell to ccell
        //
        // generate a tag for each composite cell in the map and add it to the requirements set
        for (gcellToCompositeCellMap::iterator gcellMapIter = gcellMap.begin(); gcellMapIter != gcellMap.end(); gcellMapIter++)
            PinToRequirementsMap[pin].insert (gcellMapIter->second.GetTag());
    }
    //
    // Now that we have a set of requirements for each pin, invert the map and generate a list of
    // pins per unique set of requirements
    map < PatternRequirements, vector<int> > RequirementsToPinVectorMap; // Map from a unique set of requirements to a pin list
    for (map < int, PatternRequirements >::iterator PinToRequirementsMapIter = PinToRequirementsMap.begin();
          PinToRequirementsMapIter != PinToRequirementsMap.end(); PinToRequirementsMapIter++)
    {
        int pin = PinToRequirementsMapIter->first; // the key for this map is the pgid
        PatternRequirements &patternRequirements = PinToRequirementsMapIter->second; // the value is the requirements list
        RequirementsToPinVectorMap[patternRequirements].push_back (pin);
    }
    //
    // Now assign a master/slave group ID to each set of pins with common requirements
    map <int, int > newPinToMasterSlaveGroupMap;
    int msGroupId = 0;
    for (map < PatternRequirements , vector<int> >::iterator RequirementsToPinVectorMapIter = RequirementsToPinVectorMap.begin();
          RequirementsToPinVectorMapIter != RequirementsToPinVectorMap.end(); RequirementsToPinVectorMapIter++, msGroupId++)
    {
        vector<int> &pinVector = RequirementsToPinVectorMapIter->second; // value is the vector of pins with similar requirements
        for (vector<int>::iterator pinIter = pinVector.begin(); pinIter != pinVector.end(); pinIter++)
            newPinToMasterSlaveGroupMap[*pinIter] = msGroupId;
    }
    // submit pin requirements IDs to the namespace
    if (newPinToMasterSlaveGroupMap != m_pinToMasterSlaveGroupMap)
    {
        m_pinToMasterSlaveGroupMap = newPinToMasterSlaveGroupMap;
        int patSetupId = GetParentPatSetup () -> GetDigitalId();
        EVP_PatternGroup* pg = GetParentPatSetup () -> GetCpgid ().GetPatternGroup();
        if (pg)
            pg->SubmitPerPinRequirements (patSetupId, m_pinToMasterSlaveGroupMap);
    }
}

// Verify that for each PinM, the tester channels assigned to the sites of that PinM all
// come from the same digital type family.
bool UTL_TimingResolver::ValidatePins ()
{
    UTL_RESOURCE_MANAGER *res_mngr = UTL_RESOURCE_MANAGER::instance();

    bool rval = true;
    UTL::PinML pins = UTL_GetPinMLFromPgid(GetParentPatSetup()->GetPatSetupPgid ());
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    ipins.DisableInvalidPins(); // remove NullPins from the validation
    //
    // Iterate over pins
    int numPins = ipins.GetNumPins();
    for (int pinIdx = 0; pinIdx < numPins; pinIdx++)
    {
        std::set<int> hwTypes;
        // iterate within the pin (over the sites)
        for (utl_IPinMLIter pinItr = ipins.Begin(pinIdx); !pinItr.End(); ++pinItr)
            hwTypes.insert(pinItr->GetHardwareType());

        // if this pin contains more than one hardware type
        if (hwTypes.size() > 1)
        {
            // verify that all of the hardware types come from the same family (e.g. FX1, FXHS, FXHD are all of the family FX)
            set<string> hwFamilies;
            for (set<int>::iterator hwTypesIter = hwTypes.begin(); hwTypesIter != hwTypes.end(); hwTypesIter++)
                hwFamilies.insert(res_mngr -> GetHardwareTypeFamilyName (*hwTypesIter));

            // the resources for the pin came from more than one family, error.
            if (hwFamilies.size() > 1)
            {
                int pinPgid = ipins.Begin(pinIdx)->GetPgid();
                ostringstream errMsg;
                errMsg << "Resolve error in PatternSetup '" << EV_NS(GetParentPatSetup()->GetName()) << "'.";
                errMsg << " The pin " << EV_NS(EV_Pgid(pinPgid).GetName()) << " has been assigned tester resources of the types: ";
                for (set<string>::iterator hwFamiliesIter = hwFamilies.begin(); hwFamiliesIter != hwFamilies.end(); hwFamiliesIter++)
                    errMsg << ((hwFamiliesIter != hwFamilies.begin()) ? ", " : "") << *hwFamiliesIter;
                errMsg << ". All tester resources for a pin must be of the same type if that pin is used within a pattern.";

                UTL_ReportError (UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str(), NULL, __FILE__, __LINE__);
                rval = false;
            }
        }
    }

    // Validate that the same resource is not used by two different pins 
    std::map<int, std::pair<int, int> > resource_usage;
    for (int pinIdx = 0; pinIdx < numPins; pinIdx++)
    {
        for (utl_IPinMLIter pinItr = ipins.Begin(pinIdx); !pinItr.End(); ++pinItr)
        {
            int res = pinItr->GetResource();
            int site = pinItr->GetSite();
            int pin = pinItr->GetPgid();
            
            auto it1 = resource_usage.find(res);
            std::pair<int, int> pin_site (pin, site);
            if (it1 == resource_usage.end()) {
                resource_usage[res] = pin_site;
            }
            else {
                if (pin != resource_usage[res].first) {
                    EV_String errorStr;
                    errorStr.sprintf ("Resolve error in PatternSetup '%s', pin '%s'. Two different pins utilize the same instrument resource as defined by the Adapterboard object. Both pin %s (site %d) and pin %s (site %d) are assigned to the same instrument resource, named %s. This is not supported by the pattern subsystem.\n",
                                      EV_NS(GetParentPatSetup()->GetName()),
                                      EV_NS(EV_Pgid(pin).GetName()),
                                      EV_NS(EV_Pgid(pin).GetName()),
                                      site,
                                      EV_NS(EV_Pgid(resource_usage[res].first).GetName()),
                                      resource_usage[res].second,
                                      (const char *)pinItr->GetResourceName());
                    UTL_ReportError (UTL_ERR_GENERIC_ADVISORY, errorStr.getString(), NULL, __FILE__, __LINE__);
                    rval = false;
                }
            }
        }
    }

    return rval;
}

// ---------------------------------------------------------------------------
// Method to do the Validation of the Low-Speed PinModes setting for correct usage
// ---------------------------------------------------------------------------
void UTL_TimingResolver::ValidatePinModesResolveError ()
{
    ostringstream errMsg;
    errMsg << "Resolve error(s) in PinModes definition for PatternSetup '" << EV_NS(GetParentPatSetup()->GetName())
           << "'.";
    UTL_ReportError (UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str(), NULL, __FILE__, __LINE__);
}

void UTL_TimingResolver::ValidatePinModesMissingDefinitionError (int pin)
{
    ostringstream errMsg;
    errMsg << "Missing low-speed Pin Modes definition for resolving pin '"
           << EV_NS(EV_Pgid(pin).GetName ()) << "' in PatternSetup '" << EV_NS(GetParentPatSetup()->GetName())
           << "'. All pins used by PatternSetup needs to have their low-speed definition. "
           << "Add the missing low-speed Pin Modes definition for pin '"
           << EV_NS(EV_Pgid(pin).GetName ()) << "'.";
    UTL_ReportError (UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str(), NULL, __FILE__, __LINE__);
};

//
// Generic layer validation of pin modes. Verify that there are no duplicate definitions, that every
// pin has a pin modes definition, and that all of the values in the pin modes object are legal
// choices for their cells.
// 
// The physical drivers will need to validate that the pin mode setting is legal for the specific
// hardware and that mux, differential and clock source are defined appropriately for the hardware.
bool UTL_TimingResolver::
ValidatePinModes ()
{
    bool ls_status = true;
    const EVM_PinModes *pmPtr = GetParentPatSetup ()-> GetPinModesControl();
    // 
    // Check that the pin mode panel resolved without error (i.e. no duplicate definitions)
    if (pmPtr -> GetStatus () & EVPinMode_RESOLVE_ERROR)
    {
        ls_status = false;
        ValidatePinModesResolveError();
    }
    // verify that the cells of the pin modes object have legal values
    if (pmPtr -> ValidatePinModesValues() == false)
    {
        // no need for an error message, the validate prints error messages
        ls_status = false;
    }
    //
    // Check that each pin has a valid pin mode definition
    EV_Pgid ps_pgid = GetParentPatSetup ()-> GetPatSetupPgid ();
    if (ps_pgid.Valid ())
    {
        int pin;
        evPinIterator PGloop (ps_pgid);
        while ((pin = PGloop.Next()) >= 0)
        {
            int start_row_index = 0, start_sub_row_index = 0; // dummy return values that we don't care about
            if (pmPtr -> FindSubRow (pin, start_row_index, start_sub_row_index, TRUE) == NULL)
            {
                ls_status = false;
                ValidatePinModesMissingDefinitionError (pin);
            }
        }
    }

    return(ls_status);
}


// ---------------------------------------------------------------------------
// Method to do the Validation of the High-Speed TimeSets for correct definition
// ---------------------------------------------------------------------------
bool UTL_TimingResolver::
ValidateTimeSets ()
{
    bool hs_status = true;
    const EVO_PatSetup *psPtr = GetParentPatSetup ();


    //
    // Step 1 : Iterate though the AliasMaps and check them for validation errors
    EV_Pgid trPgid = psPtr -> GetPatSetupPgid ();
    int new_num_tr_pins = 0;
    int *tr_pin_list = trPgid.GetPinList (new_num_tr_pins);  // List of pins under current timing resolver
    std::set<const UNO_AliasMap *> aliasMapSet;
    for (int tr_pin_index = 0; tr_pin_index < new_num_tr_pins; tr_pin_index++)
        aliasMapSet.insert(psPtr->GetAliasMap(tr_pin_list[tr_pin_index]));

    for(const UNO_AliasMap *aliasMap : aliasMapSet)
    {
        if (aliasMap && !aliasMap->Validate())
        {
            hs_status = false;
            EV_String errorStr;
            errorStr.sprintf ("Validation error(s) in AliasMap '%s' used for PatternSetup '%s'.", 
                              EV_NS(aliasMap -> GetName ()), EV_NS(psPtr -> GetName ()));
            tr_error_handler (ERR_ADVISORY, WFCOMPILER, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errorStr.getString ());
        }
    }
    //
    // Step 2 : Iterate though the Waveform Tables and check them for resolve errors
    const EV_Clocking *clocking = psPtr -> GetClockingControl ();
    int num_wfrefs = clocking->GetNumWaveformRefs();
    for (int wfref_idx = 0; wfref_idx < num_wfrefs; wfref_idx++)
    {
        int num_wftables = clocking->GetNumWaveformTables(wfref_idx);
        for (int wftable_idx = 0; wftable_idx < num_wftables; wftable_idx++)
        {
            const UNO_WaveformTable *wftbl = clocking->GetWaveformTablePtr(wfref_idx, wftable_idx);
            if (wftbl && wftbl->HasErrors())
            {
                hs_status = false;
                EV_String errorStr;
                errorStr.sprintf ("Resolve error(s) in Waveform Table '%s' used for PatternSetup '%s'.", 
                                  EV_NS(wftbl -> GetName ()), EV_NS(psPtr -> GetName ()));
                tr_error_handler (ERR_ADVISORY, WFCOMPILER, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errorStr.getString ());
            }
        }
    }
    return (hs_status);
}

// ---------------------------------------------------------------------------
// Method to do the Period resolve (submit to PeriodAllocator)
// ---------------------------------------------------------------------------
bool UTL_TimingResolver::
ResolvePeriods ()
{
    TR_DEBUG0 (TIMING_RESOLVER, BIT_0, 0, "Enter UTL_TimingResolver::ResolvePeriods ()");
    bool period_resolve_status = true;

    int num_slice = TRPins.GetNumSlices();
    for (int si = 0; si < num_slice; si++)
        for (std::map<int, UTL_TRGroup*>::const_iterator m_groupMapIter = m_groupMaps[si].begin(); m_groupMapIter != m_groupMaps[si].end(); m_groupMapIter++)
            if (!(m_groupMapIter -> second -> ResolvePeriods()))
		    period_resolve_status = false;
    TR_DEBUG1 (TIMING_RESOLVER, BIT_0, 0, "Exit  UTL_TimingResolver::ResolvePeriods () = %d", period_resolve_status);
    return (period_resolve_status);
}

//
// The exprContextId tracks expressions used by the timing resolver and generates
// an id based on the expressions combined with the spec/mask categories on which
// they depend. Using this id, we can figure out whether any spec/mask changes
// require a timing reload. 
bool UTL_TimingResolver::
BuildExprContextId ()
{
    // wipe out the old table, we are generating a new one from scratch
    if (exprContextIdPtr != NULL)
        delete exprContextIdPtr;
    exprContextIdPtr = new (BASE_SHARED_SHMINFO) UTL_ExprContextID;

    ev_HwCellList temp_HwCellList;
    GetParentPatSetup()->GetSSMcl().ExtractHwCells(temp_HwCellList);
    int num_mcl = temp_HwCellList.NumberOfCells();
    for (int row = 0; row < num_mcl; row++)
    {
        Expr *ee = temp_HwCellList.GetExpr(row);
        if (ee)
        {
            exprContextIdPtr->AddExpr(ee);
        }
    }
    loadedContextId = -1; 
    return true;
}

bool
UTL_TimingResolver::
ContextHasChanged(int cxtId) const
{
    if (cxtId == -1)
        cxtId = GetCurrentFlowNodeContext();
    return (GetParentPatSetup () != ev_RunTime.GetLastPatSetup () || loadedContextId != cxtId); 
}

void
UTL_TimingResolver::
SetLastLoadedContext(int cxtId)
{
    if (cxtId == -1)
        cxtId = GetCurrentFlowNodeContext();
    loadedContextId = cxtId;
}

int
UTL_TimingResolver::
GetLastLoadedContext() const
{
    return loadedContextId;
}

int
UTL_TimingResolver::
GetCurrentFlowNodeContext() const
{
    int rval = -1;

    // get cal object id as modifier
    EVO_FlowNode *fn = ev_RunTime.GetEVOFlowNode ();
    EVO_Calibration *calobj = (fn != NULL) ? fn -> GetCalObj () : NULL;
    int modifier = ((calobj != NULL) && (calobj -> GetType () == EV_CALIBRATION)) ? calobj -> GetLocalCalID () : 0;
    if (exprContextIdPtr != NULL) {
        // set modifier into context id, modifier is 0 if no flow node or no cal object
        exprContextIdPtr-> SetOptionalID(modifier);
        // calculate context id
        rval = exprContextIdPtr->GetContextID();
    }
    return rval;
}

// ---------------------------------------------------------------------------
// Method to generate the MCL for InstrumentRows
// ---------------------------------------------------------------------------
bool UTL_TimingResolver::
MakeReadyInstrumentRows ()
{
    TR_DEBUG0 (TIMING_RESOLVER, BIT_0, 0, "Enter UTL_TimingResolver::MakeReadyInstrumentRows ()");
    bool make_ready_instrument_row_status = false;

    EVO_PatSetup *psPtr = GetParentPatSetup ();
    if (psPtr != NULL) {
        // Send property event for all InstrumentRow consumer to generate their MCL and add it Mcl
        make_ready_instrument_row_status = UTL_ProcessInstrumentRows ((int)(UTLBaseWrapper::TIMING_RESOLVER), (int)(psPtr -> GetDigitalId ()));
        if (make_ready_instrument_row_status == false) {
            SetStatusBit (UTL_TRS_EXTERNAL_ERROR);
        } // if (make_ready_instrument_row_status == false)
    } // if (psPtr != NULL)

    TR_DEBUG1 (TIMING_RESOLVER, BIT_0, 0, "Exit  UTL_TimingResolver::MakeReadyInstrumentRows () = %d", make_ready_instrument_row_status);
    return (make_ready_instrument_row_status);
} // UTL_TimingResolver::MakeReadyInstrumentRows ()

// ---------------------------------------------------------------------------
// Returns the expression for the specified local_expression.
// ---------------------------------------------------------------------------
Expr *UTL_TimingResolver::
GetLocalExpr (int local_expr_id) const
{
    TR_DEBUG1 (TIMING_RESOLVER, BIT_1, 0, "Enter UTL_TimingResolver::GetLocalExpr (local_expr_id = %d)", local_expr_id);
    Expr *local_expr_ptr = NULL;
    if ((local_expr_id >= 0) && (local_expr_id < AllocExprs.GetSize ())) {
	local_expr_ptr = AllocExprs[local_expr_id].dref ();
    }
    TR_DEBUG2 (TIMING_RESOLVER, BIT_1, 0, "Exit  UTL_TimingResolver::GetLocalExpr (local_expr_id = %d) = 0x%08x", local_expr_id, local_expr_ptr);
    return (local_expr_ptr);
}

// ---------------------------------------------------------------------------
// Allocates/creates the local expression of 'type' and returns its local_expr_id.
// ---------------------------------------------------------------------------
int UTL_TimingResolver::
AllocLocalExpr (ExprFundementalType type, const char *ExprName)
{
    TR_DEBUG2 (TIMING_RESOLVER, BIT_1, 0, "Enter UTL_TimingResolver::AllocLocalExpr (type = %d, ExprName = %s)", type, ((ExprName != NULL) ? ExprName : "NULL"));
    int local_expr_id = AllocExprs.FindEmpty (1); // 0 is reserved for TR_NULL_EXPRID
    if (local_expr_id > 0) {
	Expr *ee = NULL;
	EVO_PatSetup *psPtr = GetParentPatSetup ();
	if ((ExprName != NULL) && (psPtr != NULL)) {
	    const SharedString *ee_SS = EV_CURTP -> GetSharedStringTable ().Submit (EV_PAT_SETUP, ExprName);
	    ee = new (BASE_SHARED_SHMINFO) Expr (*psPtr, ee_SS);
	} else {
	    ee = new (BASE_SHARED_SHMINFO) Expr ();
	}
  	ee -> FixType (type);
    ee -> SetParentLookupId (-1); // prevent EVO_PatSetup's SetExprChange function from reacting to changes to this expression
	AllocExprs[local_expr_id] = *ee;
    }
    TR_DEBUG3 (TIMING_RESOLVER, BIT_1, 0, "Exit  UTL_TimingResolver::AllocLocalExpr (type = %d, ExprName = %s) = %d", type, ((ExprName != NULL) ? ExprName : "NULL"), local_expr_id);
    return (local_expr_id);
}

// ---------------------------------------------------------------------------
// Allocates/creates the local expression and returns its local_expr_id.
// ---------------------------------------------------------------------------
int UTL_TimingResolver::
AllocLocalExpr (bool Named, const char *ExprName)
{
    TR_DEBUG2 (TIMING_RESOLVER, BIT_1, 0, "Enter UTL_TimingResolver::AllocLocalExpr (Named = %d, ExprName = %s)", Named, ((ExprName != NULL) ? ExprName : "NULL"));
    int local_expr_id = AllocExprs.FindEmpty (1); // 0 is reserved for TR_NULL_EXPRID
    if (local_expr_id > 0) {
	Expr *ee = NULL;
	EVO_PatSetup *psPtr = GetParentPatSetup ();
	if ((Named == true) && (psPtr != NULL)) {
	    char buff[1024];
	    if (ExprName == NULL) {
		sprintf (buff, "%s_%d", EV_NS(EVw_LocalExprName), local_expr_id);
	    } 
	    else {
		sprintf (buff, "%s", EV_NS(ExprName));
	    }
	    const SharedString *ee_SS = EV_CURTP -> GetSharedStringTable ().Submit (EV_PAT_SETUP, buff);
	    ee = new (BASE_SHARED_SHMINFO) Expr (*psPtr, ee_SS);
	} else {
	    ee = new (BASE_SHARED_SHMINFO) Expr ();
	}
  	ee -> FixType (ExprType("S"));
	AllocExprs[local_expr_id] = *ee;
    }
    TR_DEBUG3 (TIMING_RESOLVER, BIT_1, 0, "Exit  UTL_TimingResolver::AllocLocalExpr (Named = %d, ExprName = %s) = %d", Named, ((ExprName != NULL) ? ExprName : "NULL"), local_expr_id);
    return (local_expr_id);
}

// ---------------------------------------------------------------------------
// Allocates/creates the local expression of type "S", associated with BasePeriod expression
// and returns its local_expr_id.
// ---------------------------------------------------------------------------
int UTL_TimingResolver::
AllocLocalExpr (const Expr *user_expr, bool Named, const char *ExprName)
{
    TR_DEBUG3 (TIMING_RESOLVER, BIT_1, 0, "Enter UTL_TimingResolver::AllocLocalExpr (user_expr = 0x%08x, Named = %d, ExprName = %s)", user_expr, Named, ((ExprName != NULL) ? ExprName : "NULL"));
    int local_expr_id = AllocExprs.FindEmpty (1); // 0 is reserved for TR_NULL_EXPRID
    if (local_expr_id > 0) {
	Expr *ee = NULL;
	Expr *bp_expr = NULL;
	const EVO_PatSetup *psPtr = GetParentPatSetup ();
	if (psPtr != NULL) {
	    EV_Clocking *clockingPtr = (EV_Clocking *) psPtr -> GetClockingControl ();
	    if (clockingPtr != NULL)
		bp_expr = clockingPtr -> ObtainResolvedBasePerExpr ();
	}
	tr_assert (bp_expr != NULL);
	Expr *user_non_const_expr = (Expr *)user_expr;
	if ((Named == true) && (psPtr != NULL)) {
	    char buff[1024];
	    if (ExprName == NULL) {
		sprintf (buff, "%s_%d", EV_NS(EVw_LocalExprName), local_expr_id);
	    }
	    else {
		sprintf (buff, "%s__%s%d", EV_NS(ExprName), EV_NS(EVw_LocalExprName), local_expr_id);
		// replace . with _ in the user's expression name (i.e. TimeSet.Row.Event to TimeSet_Row_Event)
		char *ptr = strchr (buff, '.');
		while (ptr != NULL) {
		    *ptr = '_';
		    ptr = strchr (ptr+1, '.');
		}
	    }
	    const SharedString *ee_SS = EV_CURTP -> GetSharedStringTable ().Submit (EV_PAT_SETUP, buff);
	    ee = new (BASE_SHARED_SHMINFO) Expr (*user_non_const_expr, *bp_expr, *psPtr, ee_SS);
	} else {
	    ee = new (BASE_SHARED_SHMINFO) Expr (*user_non_const_expr, *bp_expr);
	}
  	ee -> FixType (ExprType("S"));
	AllocExprs[local_expr_id] = *ee;
    }
    TR_DEBUG4 (TIMING_RESOLVER, BIT_1, 0, "Exit  UTL_TimingResolver::AllocLocalExpr (user_expr = 0x%08x, Named = %d, ExprName = %s) = %d", user_expr, Named, ((ExprName != NULL) ? ExprName : "NULL"), local_expr_id);
    return (local_expr_id);
}

int UTL_TimingResolver::
AllocLocalExpr (const std::vector<const Expr *> &user_exprs, bool Named, const char *ExprName)
{
    int local_expr_id = AllocExprs.FindEmpty (1); // 0 is reserved for TR_NULL_EXPRID
    if (local_expr_id > 0) {
	Expr *ee = NULL;
	Expr *bp_expr = NULL;
	const EVO_PatSetup *psPtr = GetParentPatSetup ();
	if (psPtr != NULL) {
	    EV_Clocking *clockingPtr = (EV_Clocking *) psPtr -> GetClockingControl ();
	    if (clockingPtr != NULL)
		bp_expr = clockingPtr -> ObtainResolvedBasePerExpr ();
	}
	tr_assert (bp_expr != NULL);
	if ((Named == true) && (psPtr != NULL)) {
	    char buff[1024];
	    if (ExprName == NULL) {
		sprintf (buff, "%s_%d", EV_NS(EVw_LocalExprName), local_expr_id);
	    }
	    else {
		sprintf (buff, "%s__%s%d", EV_NS(ExprName), EV_NS(EVw_LocalExprName), local_expr_id);
		// replace . with _ in the user's expression  name (i.e. TimeSet.Row.Event to TimeSet_Row_Event)
		char *ptr = strchr (buff, '.');
		while (ptr != NULL) {
		    *ptr = '_';
		    ptr = strchr (ptr+1, '.');
		}
	    }
	    const SharedString *ee_SS = EV_CURTP -> GetSharedStringTable ().Submit (EV_PAT_SETUP, buff);
	    ee = new (BASE_SHARED_SHMINFO) Expr (*psPtr, ee_SS);
	} else {
	    ee = new (BASE_SHARED_SHMINFO) Expr ();
	}
  	ee -> FixType (ExprType("S"));
        if (user_exprs.size() > 0) {
            int num = 0;
            std::string str = "SameTimingValues(";
            str += bp_expr -> GetName();
            for (int ii = 0; ii < user_exprs.size(); ii++) {
                const char *name1 = (user_exprs[ii] != NULL) ? user_exprs[ii] -> GetName() : NULL;
                if (name1 != NULL) {
                    str += ",";
                    str += name1;
                    num++;
                }
            }
            str += ")";
            if (num > 0)
                ee -> Change(str.c_str());
        }
	AllocExprs[local_expr_id] = *ee;
    }
    return (local_expr_id);
}

// ---------------------------------------------------------------------------
// Deletes the local expression for the specified local_expr_id.
// ---------------------------------------------------------------------------
void UTL_TimingResolver::
DeleteLocalExpr (int local_expr_id)
{
    TR_DEBUG1 (TIMING_RESOLVER, BIT_1, 0, "Enter UTL_TimingResolver::DeleteLocalExpr (local_expr_id = %d)", local_expr_id);
    if ((local_expr_id >= 0) && (local_expr_id < AllocExprs.GetSize ())) {
	Expr *local_expr_ptr = AllocExprs[local_expr_id].dref ();
	if (local_expr_ptr != NULL) {
	    delete local_expr_ptr;
	    local_expr_ptr = NULL;
	    AllocExprs.Zap (local_expr_id);
	}
    }
    TR_DEBUG1 (TIMING_RESOLVER, BIT_1, 0, "Exit  UTL_TimingResolver::DeleteLocalExpr (local_expr_id = %d)", local_expr_id);
}


// ---------------------------------------------------------------------------
// Return the DomainId and stuff the Data Ratio based on specified slice index
// ---------------------------------------------------------------------------
int UTL_TimingResolver::
GetSliceInfo(int slice_index, int &data_ratio) const
{
    return TRPins.GetSliceInfo(slice_index, data_ratio);
}
    
// ---------------------------------------------------------------------------
// Return the pins for the specified slice index
// ---------------------------------------------------------------------------
const EV_Pgid UTL_TimingResolver::
GetSlicePins(int slice_index) const
{
    return TRPins.GetSlicePins(slice_index);
}

// ---------------------------------------------------------------------------
// Return the slice index based on the DigitalSlice information
// ---------------------------------------------------------------------------
int UTL_TimingResolver::
GetSliceIndex(int domain_id, int data_ratio) const
{
    return TRPins.GetSliceIndex(domain_id, data_ratio);
}

// ---------------------------------------------------------------------------
// Get an expression for a specified pin pgid
// ---------------------------------------------------------------------------
Expr *UTL_TimingResolver::
GetPinExpression(int pin)
{
    return TRPins.GetPinExpression(pin);
}

//// ---------------------------------------------------------------------------
//// Download to tester the various attribute information for all the pins.
//// ---------------------------------------------------------------------------
bool UTL_TimingResolver::
Load ()
{
    TR_DEBUG0 (TIMING_RESOLVER, BIT_0, 0, "Enter UTL_TimingResolver::Load ()");
    bool status = true;
    //
    // allSitesLoaded is true if the currently active sites list is a subset / equal to the sites that 
    // were present when the last load occurred.
    bool allSitesLoaded = ((UTL::ActiveSites | sitesAtLastLoad) == sitesAtLastLoad);
    bool samePatSetup = (GetParentPatSetup () == ev_RunTime.GetLastPatSetup ());
    //
    // If the pattern setup is the same as last loaded and no new sites are enabled
    // this can be a carry event. The driver may not need to do anything.
    UTL_WFC_EXEC_EVENTS event = (samePatSetup && allSitesLoaded) ? UTL_WFC_CARRY_EVENT : UTL_WFC_EXECUTE_EVENT;
    if (event == UTL_WFC_EXECUTE_EVENT)
        Set_EV_CachedMaskedPins(-1);			// Will clear the ActivePins cache
    //
    // Currently no driver needs the current context ID, but it may be useful in the future
    NotifyEvent (event, GetCurrentFlowNodeContext());
    if (IsStatusBitSet (UTL_TRS_EXTERNAL_ERROR))
         status = false;
    //
    // set the sites at last load
    sitesAtLastLoad = UTL::ActiveSites;
    TR_DEBUG1 (TIMING_RESOLVER, BIT_0, 0, "Exit  UTL_TimingResolver::Load = %d", status);
    return (status);
} // UTL_TimingResolver::Load ()

// ---------------------------------------------------------------------------
// Download to tester the pin mode attribute information for all the pins.
// This is generally called to restore the pin modes after they have been
// changed. The initial load of pin modes is handled by the UTL_WFC_EXECUTE event.
// ---------------------------------------------------------------------------
bool UTL_TimingResolver::
LoadPinModes ()
{
    bool status = true;
    NotifyEvent (UTL_WFC_PINMODE_LOAD_EVENT);
    if (IsStatusBitSet (UTL_TRS_EXTERNAL_ERROR))
         status = false;
    return status;
} // UTL_TimingResolver::LoadLowSpeed ()


int UTL_TimingResolver::
GetPinRequirementsId (int pin)
{
    EVP_PatternGroup* pg = GetParentPatSetup () -> GetCpgid ().GetPatternGroup();
    return (pg ? pg->GetPinRequirementsId (pin) : -1);
}

const char* UTL_WFC_EVENT_NAME[] = {
    "void UTL_TimingResolver::NotifyEvent UTL_WFC_RESOLVE_EVENT",
    "void UTL_TimingResolver::NotifyEvent UTL_WFC_POST_RESOLVE_EVENT",
    "void UTL_TimingResolver::NotifyEvent UTL_WFC_COMPILE_EVENT",
    "void UTL_TimingResolver::NotifyEvent UTL_WFC_EXECUTE_EVENT",
    "void UTL_TimingResolver::NotifyEvent UTL_WFC_PINMODE_LOAD_EVENT",
    "void UTL_TimingResolver::NotifyEvent UTL_WFC_CARRY_EVENT",	 
    "void UTL_TimingResolver::NotifyEvent UTL_WFC_TESTPIN_EVENT",
    "void UTL_TimingResolver::NotifyEvent UTL_WFC_REPORT_EVENT",	
    "void UTL_TimingResolver::NotifyEvent UTL_WFC_VALIDATE_EVENT",	
    "void UTL_TimingResolver::NotifyEvent UTL_WFC_DEBUG_DUMP",		
    "void UTL_TimingResolver::NotifyEvent UTL_WFC_INVALID_EVENT"	
};

// ---------------------------------------------------------------------------
// UTL_TimingResolver::NotifyEvent
// ---------------------------------------------------------------------------
void UTL_TimingResolver::
NotifyEvent (UTL_WFC_EXEC_EVENTS event, int data1, int data2)
{
    TR_DEBUG3 (TIMING_RESOLVER, BIT_0, 0, "Enter UTL_TimingResolver::NotifyEvent (%s) data1=%d data2=%d", UTL_WFC_EVENT_NAME[event], data1, data2);
    Region_Timer p (UTL_WFC_EVENT_NAME[event], __FILE__, __LINE__, 0);

    EVO_PatSetup *psPtr = GetParentPatSetup ();
    if ((psPtr != NULL) && (event >= 0) && (event < UTL_WFC_INVALID_EVENT)) {
	ResetStatusBit (UTL_TRS_EXTERNAL_ERROR);
        if (event == UTL_WFC_RESOLVE_EVENT) {
            ErrorCounts.clear();
 	    CheckCombinedIds = true;
        }
	UTL_WaveformCompileEvent(event, psPtr -> GetDigitalId(), data1, data2);
    }
}

  // ---------------------------------------------------------------------------
  // Class : UTL_TRGroupPeriod
  // ---------------------------------------------------------------------------

  UTL_TRGroupPeriod::
  UTL_TRGroupPeriod () :
      PeriodExprs (BASE_SHARED_SHMINFO, 1, 5),
      OptIndex (-1),
      ObjStatus ((int8)EV_AR_Defined)
  {}
  
  UTL_TRGroupPeriod::
  UTL_TRGroupPeriod (const UTL_TRGroupPeriod &other) :
      PeriodExprs (other.PeriodExprs, BASE_SHARED_SHMINFO),
      OptIndex (other.OptIndex),
      ObjStatus (other.ObjStatus)
  {
  }
  
  UTL_TRGroupPeriod::
  ~UTL_TRGroupPeriod ()
  {
      Zap ();
      PeriodExprs.Zap();
  }
  
  UTL_TRGroupPeriod &UTL_TRGroupPeriod::
  operator= (const UTL_TRGroupPeriod &other)
  {
      OptIndex = other.OptIndex;
      ObjStatus = other.ObjStatus;
      PeriodExprs.Zap(); // clear any existing expression pointers
      for (int ii = 0; ii < other.PeriodExprs.LargestDefined()+1; ii++)
          PeriodExprs[ii] = other.PeriodExprs[ii];
      return (*this);
  }
  
  bool UTL_TRGroupPeriod::
  operator== (const UTL_TRGroupPeriod &other) const
  {
      // Do not compare the ObjStatus, OptIndex when comparing two Group Period objects
      return ((*this != other) ? false : true);
  }
  
  bool UTL_TRGroupPeriod::
  operator!= (const UTL_TRGroupPeriod &other) const
  {
      // Do not compare the ObjStatus, OptIndex when comparing two Group Period objects
      for (int ii = 0; ii < other.PeriodExprs.LargestDefined()+1; ii++)
          if (PeriodExprs[ii] != other.PeriodExprs[ii])
              return true;
      return (false);
  }

  Expr *UTL_TRGroupPeriod::GetPeriod (int period) const
  {
      if (period >= T0 && period <= A0)
          return (PeriodExprs[period].dref());
      return NULL;
  }

  
  void UTL_TRGroupPeriod::
  SetPeriod (int period, const Expr *period_expr)
  {
      if (period >= T0 && period <= A0)
      {
          if (period_expr != NULL)
              PeriodExprs[period] = period_expr;
          else
              PeriodExprs[period].Zap();
      }
  }

  
  void UTL_TRGroupPeriod::
  Zap ()
  {
      PeriodExprs.Zap(); // As its the container, do not delete the pointer, simply clear it
      OptIndex = -1;
      ObjStatus = (int8)EV_AR_Empty;
  }
  
  void UTL_TRGroupPeriod::
  SetObjStatus (UTL_CompositeCellStatus flag)
  {
      ObjStatus = (int8)(ObjStatus | flag);
  }
  
  void UTL_TRGroupPeriod::
  DebugDump (FILE *fout, int indent) const
  {
      fprintf (fout, "%sOptIndex = %d, ObjStatus = 0x%08x", EV_NS(BaseSharedObject::Indent(indent)),
               OptIndex, ObjStatus);
      for (int ii = 0; ii <= A0; ii++)
      {
          Expr* ee = GetPeriod(ii);
          fprintf (fout, ", %sExpr = %s", EV_NS(clockToNameMap[ii].c_str()), (ee != NULL) ? (EV_NS(ee -> Id ())) : "NULL");
      }
      fprintf (fout, "\n");
  }
  

  // ---------------------------------------------------------------------------
  // ---------------------------------------------------------------------------

  // ---------------------------------------------------------------------------
  // Class : UTL_CompositeCell
  // ---------------------------------------------------------------------------
  
  UTL_CompositeCell::
  UTL_CompositeCell () :
      GCellId (0),
      GroupId (0),
      AliasId (0),
      TimingId (0),
      LowSpeedId (0),
      Alias(0),
      AliasGroupId(0),
      ObjStatus (0)
  {
  }
  
  UTL_CompositeCell::
  UTL_CompositeCell (int gcellid, int groupid, int aliasid, int timingid, int lowspeedid, char alias, int aliasgroupid) :
      GCellId (gcellid),
      GroupId ((int16)groupid),
      AliasId ((int8)aliasid),
      TimingId (timingid),
      LowSpeedId (lowspeedid),
      Alias(alias),
      AliasGroupId((int16)aliasgroupid),
      ObjStatus ((int16)EV_AR_Defined)
  {
      // Intentionally kept blank
  }
  
  // ---------------------------------------------------------------------------
  
  UTL_CompositeCell::
  UTL_CompositeCell (const UTL_CompositeCell &other) :
      GCellId (other.GCellId),
      GroupId (other.GroupId),
      AliasId (other.AliasId),
      TimingId (other.TimingId),
      LowSpeedId (other.LowSpeedId),
      Alias (other.Alias),
      AliasGroupId (other.AliasGroupId),
      ObjStatus (other.ObjStatus)
  {
      // Intentionally kept blank
  }
  
  // ---------------------------------------------------------------------------
  
  UTL_CompositeCell::
  ~UTL_CompositeCell ()
  {
      // Intentionally kept blank
  }
  
  // ---------------------------------------------------------------------------
  
  UTL_CompositeCell &UTL_CompositeCell::
  operator= (const UTL_CompositeCell &other)
  {
      GCellId = other.GCellId;
      GroupId = other.GroupId;
      AliasId = other.AliasId;
      Alias = other.Alias;
      AliasGroupId = other.AliasGroupId;
      TimingId = other.TimingId;
      LowSpeedId = other.LowSpeedId;
      ObjStatus = other.ObjStatus;
  
      return (*this);
  }
  
  // ---------------------------------------------------------------------------
  
  bool UTL_CompositeCell::
  operator== (const UTL_CompositeCell &other) const
  {
      // Do not compare the ObjStatus when comparing two CompositeCell objects
      return ((*this != other) ? false : true);
  }
  
  // ---------------------------------------------------------------------------
  
  bool UTL_CompositeCell::
  operator!= (const UTL_CompositeCell &other) const
  {
      // Do not compare the ObjStatus when comparing two CompositeCell objects
      return (((GCellId != other.GCellId) ||
  	     (GroupId != other.GroupId) ||
  	     (AliasId != other.AliasId) ||
  	     (Alias != other.Alias) ||
  	     (AliasGroupId != other.AliasGroupId) ||
  	     (TimingId != other.TimingId) ||
  	     (LowSpeedId != other.LowSpeedId)) ? true : false);
  }


  // ---------------------------------------------------------------------------
  
  int UTL_CompositeCell::
  GetGCellId () const
  {
      return (GCellId);
  }
  
  // ---------------------------------------------------------------------------
  
  int UTL_CompositeCell::
  GetGroupId () const
  {
      return ((int)GroupId);
  }
  
  // ---------------------------------------------------------------------------
  
  int UTL_CompositeCell::
  GetAliasId () const
  {
      return ((int)AliasId);
  }
  
  // ---------------------------------------------------------------------------

  int UTL_CompositeCell::
  GetAliasGroupId () const
  {
      return ((int)AliasGroupId);
  }
  
  // ---------------------------------------------------------------------------
  
  const char UTL_CompositeCell::
  GetAlias () const
  {
      return Alias;
  }
  
  // ---------------------------------------------------------------------------
  
  int UTL_CompositeCell::
  GetTimingId () const
  {
      return (TimingId);
  }
  
  // ---------------------------------------------------------------------------
  
  int UTL_CompositeCell::
  GetLowSpeedId () const
  {
      return (LowSpeedId);
  }

  // a unique value to identify this cell
  int64 UTL_CompositeCell::
  GetTag() const 
  {
      return (((int64)GroupId << 48) | ((int64)AliasId << 32) | ((int64)TimingId << 16) | ((int64)LowSpeedId));
  }

int UTL_CompositeCell::
GetWaveformInfo(const UTL_TableWFType wftype, std::vector<std::pair<UTL_StateType, const Expr *> >& events) const
{
    events.clear();
    UNO_WaveformRow::WS_Component component = (wftype == UTL_DriveWFType) ? UNO_WaveformRow::WSC_DRV : UNO_WaveformRow::WSC_CMP;

    const UNO_WaveformRow *wfrow = EV_CURTP->GetWaveformRowObject(GetTimingId());
    if (wfrow)
        wfrow->GetEventExprs(component, events);

    return events.size();
}

const int ALIAS_DATA_PREV = 256;

// map a state type to the corresponding data specific state type based on data.
// returns false if no substitution was made or if there was error making the substitution.
static bool ApplyDataToStateType (UTL_StateType &state, int data, UNAM_DIR direction)
{
    bool rval = true;

    // if the data is data prev, the map the state to UTL_DR_P. This will probably never happen
    // because Capture and PatternDebugTool replace the - alias with gcell ids from the previous
    // cycle before we reach this point
    if (data == ALIAS_DATA_PREV && direction == UNAM_DIR_INPUT && EVW_IsDriveEvent(state))
    {
        state = UTL_DR_P;
        return true;
    }
    // If the event is not data sensitive, nothing to do, return
    if (UTL_IsDataSensitive(state) == false)
        return false;

    // If the event is data sensitive, but data is -1, change the event to UTL_XCARE and return
    if (data == -1) {
        state = UTL_XCARE;
        return false;
    }

    // Based on data, convert the event to corresponding data-less state
    bool data1 = data & 0x1;
    bool data2 = data & 0x2;
    bool data3 = data & 0x4;
    bool data123 = (data1 | data2 | data3);
    bool data1mv = data & 0x100;
    bool data2mv = data & 0x200;
    bool data3mv = data & 0x400;
    bool data123mv = (data1mv | data2mv | data3mv);
    switch (state)
    {
        case UTL_DR_D:         state = data1 ? UTL_DR_H : UTL_DR_L; break;
        case UTL_DR_DNOT:      state = data1 ? UTL_DR_L : UTL_DR_H; break;
        case UTL_DR_D2:        state = data2 ? UTL_DR_H : UTL_DR_L; break;
        case UTL_DR_D2_NOT:    state = data2 ? UTL_DR_L : UTL_DR_H; break;
        case UTL_DR_D3:        state = data3 ? UTL_DR_H : UTL_DR_L; break;
        case UTL_DR_D3_NOT:    state = data3 ? UTL_DR_L : UTL_DR_H; break;
        case UTL_DR_D_IFON:    state = data1 ? UTL_DR_H : UTL_DR_L; break;
        case UTL_DR_DNOT_IFON: state = data1 ? UTL_DR_L : UTL_DR_H; break;

        case UTL_CP_D:         state = data1mv ? (data1 ? UTL_CP_FNOT : UTL_CP_F) : (data1 ? UTL_CP_H : UTL_CP_L); break;
        case UTL_CP_DNOT:      state = data1mv ? (data1 ? UTL_CP_F : UTL_CP_FNOT) : (data1 ? UTL_CP_L : UTL_CP_H); break;
        case UTL_CP_D2:        state = data2mv ? (data2 ? UTL_CP_FNOT : UTL_CP_F) : (data2 ? UTL_CP_H : UTL_CP_L); break;
        case UTL_CP_D2_NOT:    state = data2mv ? (data2 ? UTL_CP_F : UTL_CP_FNOT) : (data2 ? UTL_CP_L : UTL_CP_H); break;
        case UTL_CP_D3:        state = data3mv ? (data3 ? UTL_CP_FNOT : UTL_CP_F) : (data3 ? UTL_CP_H : UTL_CP_L); break;
        case UTL_CP_D3_NOT:    state = data3mv ? (data3 ? UTL_CP_F : UTL_CP_FNOT) : (data3 ? UTL_CP_L : UTL_CP_H); break;
        case UTL_CP_H_IF1:     state = data1 ? UTL_CP_H : UTL_XCARE; break;
        case UTL_CP_L_IF0:     state = data1 ? UTL_XCARE : UTL_CP_L; break;
        case UTL_CP_OPEN_D:    state = data1mv ? (data1 ? UTL_CP_OPEN_FNOT : UTL_CP_OPEN_F) : (data1 ? UTL_CP_OPEN_H : UTL_CP_OPEN_L); break;
        case UTL_CP_OPEN_D2:   state = data2mv ? (data2 ? UTL_CP_OPEN_FNOT : UTL_CP_OPEN_F) : (data2 ? UTL_CP_OPEN_H : UTL_CP_OPEN_L); break;
        case UTL_CP_CLOSE_D:   state = (data123mv) ? ((data123) ? UTL_CP_CLOSE_FNOT : UTL_CP_CLOSE_F) : ((data123) ? UTL_CP_CLOSE_H : UTL_CP_CLOSE_L); break;
        case UTL_ECP_OPEN_D:   state = data1 ? UTL_ECP_OPEN_H : UTL_ECP_OPEN_L; break;
        case UTL_CP_D_HOLD:    state = data1 ? UTL_CP_H_HOLD : UTL_CP_L_HOLD; break;
        default:rval = false; break;
    }
    return rval;
}

bool UTL_CompositeCell::
GetTimingInfo(const UNO_AliasMap *aliasMap, EVw_TimesetData *tsdata) const
{
    bool rval = false;
    if (!aliasMap || !tsdata)
        return (false);

    int data = aliasMap->GetAliasData(Alias);
    UNAM_DIR direction = aliasMap->GetAliasDirection(Alias);

    ev_SiteNumber display_site = EV_CURTP -> GetDisplayableSite ();
    std::vector<std::pair<UTL_StateType, const Expr *> > events;
    typedef std::pair<UTL_StateType, const Expr *> event_type;
    int drv_evt_idx = 0, cmp_evt_idx = 0;
    UTL_StateType entryState = UTL_FIRST_STATE;
    for (int section = UTL_DriveWFType; section <= UTL_CompareWFType; section++)
    {
        if ((section == UTL_DriveWFType && (direction == UNAM_DIR_INPUT || direction == UNAM_DIR_BOTH)) ||
            (section == UTL_CompareWFType && (direction == UNAM_DIR_OUTPUT || direction == UNAM_DIR_BOTH || direction == UNAM_DIR_MASK)))
        {
            GetWaveformInfo((UTL_TableWFType)section, events);
            for(const event_type & event : events)
            {
                UTL_StateType state = event.first;
                const Expr *ee = event.second;
                if (ee == NULL) // an event with no time expression is the entry state
                {
                    entryState = state; // remember the entry state
                    continue;
                }
                ApplyDataToStateType(state, data, direction); // modify the state based on the alias data
                // stuff the event into the appropriate stream.
                if (EVW_IsDriveEvent(state) && ee)
                {
                    double time = ee->GetValue(display_site);
                    // if there is an entry state that implies a drive on event, explicitly add the drive on event
                    if ((state == UTL_DR_L || state == UTL_DR_H) && (entryState == UTL_XCARE || entryState == UTL_DR_OFF))
                    {
                        tsdata->TSDrive[drv_evt_idx].State = UTL_DR_P;
                        tsdata->TSDrive[drv_evt_idx++].Time =  EV_CURTP->Stage3()->TimeToTicks(time);
                    }
                    entryState = UTL_FIRST_STATE; // clear entry state after the first drive edge
                    tsdata->TSDrive[drv_evt_idx].State = state;
                    tsdata->TSDrive[drv_evt_idx++].Time =  EV_CURTP->Stage3()->TimeToTicks(time);
                    if (data == ALIAS_DATA_PREV && state == UTL_DR_P) // if the alias is drive previous, there is only a drive on event
                        break;
                }
                else if (EVW_IsCompareEvent(state) && ee)
                {
                    double time = ee->GetValue(display_site);
                    tsdata->TSCompare[cmp_evt_idx].State = state;
                    tsdata->TSCompare[cmp_evt_idx++].Time =  EV_CURTP->Stage3()->TimeToTicks(time);
                }
            }
        }
    }
    return (true);
}

// ---------------------------------------------------------------------------
  
  void UTL_CompositeCell::
  SetObjStatus (UTL_CompositeCellStatus flag)
  {
      ObjStatus = (int8)(ObjStatus | flag);
  }
  
  // ---------------------------------------------------------------------------
  
  void UTL_CompositeCell::
  DebugDump (FILE *fout, int indent, int pin) const
  {

          fprintf (fout, "%s%s/%c(%d) Group:%8d AliasId:%8d AliasGroupId %8d WavesetRow:%8d PinModeRow:%8d\n", 
                   EV_NS(BaseSharedObject::Indent(indent)), 
                   EV_NS(EVP_GCellID(GCellId).GetWFTRef(pin)), Alias, GCellId,
                   GroupId, AliasId, AliasGroupId, TimingId, LowSpeedId);
  }
  

