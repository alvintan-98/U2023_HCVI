
// **************************************************************************** 
// File UTL_BurstLoader.cpp
// Located at: 	/vobs/objects/models/model_objects
// Compiled at: /vobs/src/4gl/class/pseq_loader as UTL_BurstLoader.cxx
// ***************************************************************************** 

#include <PatSetup.hxx>
#include <stdio.h>
#include <TIPattern.hxx>
#include <UTLErrorHandler.hxx>
#include <sstream>
#include <Profiler/Region_Timer.hxx>
#undef TC

using namespace std;

int UTL_BurstLoader::m_driverError = 0;
std::set<EVO_TIPattern*> UTL_BurstLoader::m_patternsToLoad; // global tracker of patterns that need loading
int UTL_BurstLoader::m_patternLoadIndex = 0;          // global tracker of pattern load

ostream& operator<< (ostream& out, const vector<int32_t> &vec)
{
    cout << "{";
    for(int32_t item : vec)
        out << hex << item << ", ";
    cout << "}";
    return out;
}
//
// simple class to maintain an id for each loader
class LoaderRegistry
{
private:
    unsigned int nextId;
    map <unsigned int, UTL_BurstLoader*> loaderRegistry;
public:
    LoaderRegistry() : nextId(0) {};
    unsigned int registerLoader (UTL_BurstLoader* loader) {
        loaderRegistry[nextId] = loader;
        return nextId++;
    }
    void unregisterLoader (unsigned int id) {
        map<unsigned int, UTL_BurstLoader*>::iterator registryIter = loaderRegistry.find(id);
        if (registryIter != loaderRegistry.end())
            loaderRegistry.erase (registryIter);
    }
    UTL_BurstLoader* getLoader(unsigned int id) {
        map<unsigned int, UTL_BurstLoader*>::iterator registryIter = loaderRegistry.find(id);
        if (registryIter != loaderRegistry.end())
            return registryIter->second;
        else
            return NULL;
    }
} _loaderRegistry;

// ---------------------------------------------------------------------------

class _UTLStdIDAllocator {

    struct IDInfoT {
        int  ID;
        bool Used;
        bool IsLegacy;
    }; // struct IDInfoT

public:
    _UTLStdIDAllocator() : Allocation(), FreeList() {};
    _UTLStdIDAllocator(const _UTLStdIDAllocator& ot) : Allocation(ot.Allocation), FreeList(ot.FreeList) {};
    ~_UTLStdIDAllocator() {};

    _UTLStdIDAllocator &operator = (const _UTLStdIDAllocator &ot)
    {
        Allocation = ot.Allocation;
        FreeList = ot.FreeList;
        return *this;
    }
    int AllocID(int id = 0);
    bool DeallocID(int id);
private:
    vector<IDInfoT> Allocation;
    vector<int> FreeList;
};

// ---------------------------------------------------------------------------

#include <UTL_ModelInterface.h>

int _UTLStdIDAllocator::
AllocID(int id)
{
    if (id > 0) {       // legacy allocation
        if (id >= Allocation.size())
            Allocation.resize(id + 1);
        IDInfoT &info = Allocation[id];
        info.ID = id;
        info.Used = true;
        info.IsLegacy = true;
        return id;
    }
    if (FreeList.empty()) {
        if (Allocation.size() < 1) {
            IDInfoT temp2;
            temp2.ID = 0;
            temp2.Used = false;
            temp2.IsLegacy = false;
            Allocation.push_back(temp2);
        }
        IDInfoT temp;
        temp.ID = Allocation.size();
        temp.Used = true;
        temp.IsLegacy = false;
        Allocation.push_back(temp);
        return temp.ID;
    }
    int ID = FreeList.back();
    FreeList.pop_back();
    tr_assert(ID < Allocation.size());
    IDInfoT &info = Allocation[ID];
    info.ID = ID;
    info.Used = true;
    info.IsLegacy = false;
    return ID;
}

/* ***************************************************************************** */

bool _UTLStdIDAllocator::
DeallocID(int id)
{
    if ((id > 0) && (id < Allocation.size())) {
        IDInfoT &info = Allocation[id];
        if (info.Used) {
            bool is_legacy = info.IsLegacy;
            info.Used = false;
            info.IsLegacy = false;
            FreeList.push_back(id);
            return is_legacy;
        }
    }
    return false;
}

// ***************************************************************************** 

static _UTLStdIDAllocator _PMIDAllocation;

/* ***************************************************************************** */

/* ******************************************************************** */
/*                          Constructor                                 */
/* ******************************************************************** */
UTL_BurstLoader::
UTL_BurstLoader (EV_PatternBurst *parent) :
m_parentBurst (parent),
m_parentPattern (NULL),
ObjStatus (UNS_loader_status_t (UNS_AllDirty)),
m_loaderId (_loaderRegistry.registerLoader(this)),
m_licenseState(evLicensePass)
{
    if (m_parentBurst)
    {
        m_syncRefsTT.AddTransactionCounter(m_parentBurst->GetSyncRefsTC());
        m_validateLicenseTT.AddTransactionCounter(m_parentBurst->GetPatternsTC());
    }
}

UTL_BurstLoader::
UTL_BurstLoader (EV_PatternListRow *parent) :
m_parentBurst (NULL),
m_parentPattern (parent),
ObjStatus (UNS_loader_status_t (UNS_AllDirty)),
m_loaderId (_loaderRegistry.registerLoader(this)),
m_licenseState(evLicensePass)
{
    if (m_parentPattern)
    {
        m_syncRefsTT.AddTransactionCounter(m_parentPattern->GetSyncRefsTC());
        m_validateLicenseTT.AddTransactionCounter(m_parentPattern->GetPatternsTC());
    }
}

/* ******************************************************************** */
/*                          Destructor                                  */
/* ******************************************************************** */
UTL_BurstLoader::
~UTL_BurstLoader ()
{
    _loaderRegistry.unregisterLoader (m_loaderId);
}

//
// Helper funcs that deal with the fact that there are two different types
// of parents to a loader
int UTL_BurstLoader::
GetNumPatterns() const
{
    int rval = -1;
    if (m_parentPattern)
        rval = 1;
    else if (m_parentBurst)
        rval = m_parentBurst->GetNumLoaderRows();
    return rval;
}

const EVO_PatSetup* UTL_BurstLoader::
GetPatSetup() const
{
    const EVO_PatSetup* rval = NULL;
    if (m_parentPattern)
        rval = m_parentPattern->GetPatSetup();
    else if (m_parentBurst)
        rval = m_parentBurst->GetParent();
    return UTL_FaultIfNull (rval, __FILE__, __LINE__);
}

const BaseSymbol *UTL_BurstLoader::
GetObject(int which) const
{
    const BaseSymbol *rval = NULL;
    try
    {
        if (m_parentPattern && which == 0)
            rval = m_parentPattern->Get();
        else if (m_parentBurst)
        {
            int row_idx = m_parentBurst->GetLoaderRowIndex(which);
            if (row_idx >= 0)
                rval = m_parentBurst->GetRowPattern(row_idx); // could throw exception
        }
    }
    catch (...) {
    }
    return rval;
}

bool UTL_BurstLoader::
HasExecuteAction (int which)
{
    bool rval = true;
    try
    {
        if (m_parentBurst)
        {
            int row_idx = m_parentBurst->GetLoaderRowIndex(which);
	    UTL::BURST_ACTION action = m_parentBurst -> GetRowAction(row_idx);
	    if ((action == UTL::ACTION_NOACTION) || (action == UTL::ACTION_REFERENCE))
		rval = false;
        }
    }
    catch (...) {
    }
    return rval;
}

// returns name of the Pattern or Burst in "<[pname|bname]>" format
const char *UTL_BurstLoader::
GetName() const
{
    static string rval;
    rval.clear();
    if (m_parentPattern)
    {
        const EVO_TIPattern *pat = GetPattern(0);
        if (pat) {
            rval = EV_NS(pat->GetName());
        }
    }
    else if (m_parentBurst) {
        rval =  EV_NS(m_parentBurst->GetName());
    }
    return (rval.c_str());
}

// returns name of the Pattern or Burst in "PatSetup: <name> [Pattern|Burst]: <[pname|bname]>" format
const char *UTL_BurstLoader::
GetParentName() const
{
    static string rval;
    rval = "PatternSetup:";
    rval += EV_NS(GetPatSetup()->GetName());
    if (m_parentPattern)
    {
        const EVO_TIPattern *pat = GetPattern(0);
        if (pat)
        {
            rval += " Pattern:";
            rval += EV_NS(pat->GetName());
        }
    }
    else if (m_parentBurst)
    {
        rval += " Burst:";
        rval +=  m_parentBurst->GetName();
    }
    return rval.c_str();
}

EVO_TIPattern *UTL_BurstLoader::
GetPattern (int which)
{
    EVO_TIPattern *rval = NULL;
    BaseSymbol *obj = const_cast<BaseSymbol *>(GetObject(which));
    if (obj && obj->GetType() == EV_TI_PATTERN)
        rval = (EVO_TIPattern*)obj;
    
    return rval; // caller must check for null
}

const EVO_TIPattern *UTL_BurstLoader::
GetPattern (int which) const
{
    const EVO_TIPattern *rval = NULL;
    const BaseSymbol *obj = GetObject(which);
    if (obj && obj->GetType() == EV_TI_PATTERN)
        rval = (const EVO_TIPattern*)obj;
    // this version is part of the external API, so caller has to check for null
    return rval;
}

const EVO_TIPattern *UTL_BurstLoader::
GetFirstPattern () const
{
    return GetPattern(0);
}

/* ***************************************************************************** */

int UTL_BurstLoader::
ValidateLicense ()
{
    return evLicensePass;
}

/* ***************************************************************************** */

UNS_loader_status_t UTL_BurstLoader::
GetStatus ()
{
    return ObjStatus;
}

void UTL_BurstLoader::
SetStatus (UNS_loader_status_t bits)
{
    ObjStatus = (UNS_loader_status_t) (ObjStatus | bits);    
}

void UTL_BurstLoader::
ResetStatus (UNS_loader_status_t bits)
{
    ObjStatus = (UNS_loader_status_t) (ObjStatus & ~bits);
}

unsigned int UTL_BurstLoader::
GetLoaderId() const
{
    return m_loaderId;
}

//
// These APIs track errors coming from the drivers
void UTL_BurstLoader::
SetDriverError(int error)
{
    m_driverError |= (0x1 << error);
}

void UTL_BurstLoader::
ResetDriverError()
{
    m_driverError = 0;
}

bool UTL_BurstLoader::
DriverError()
{
    return (m_driverError != 0);
}

/* ***************************************************************************** */

void UTL_BurstLoader::
ForcePatternLoad (UNS_loader_status_t stat)
{
    // no need to update the transaction counters here, these changes will call
    // PatSetup's SetAncestorChange function which will propagate the changes back
    SetStatus (stat);
    EVP_PatternLVStatus pat_stat = EVP_PatternLVStatus (0);
    if (stat & UNS_VectorsDirty)
        pat_stat = EVP_PatternLVStatus ((int)pat_stat | (int)EVP_StaleVectors);
    if (stat & UNS_UInstDirty)
        pat_stat = EVP_PatternLVStatus ((int)pat_stat | (int)EVP_StaleUI | EVP_StaleUIRefs);
    if (stat & UNS_WFRefDirty)
        pat_stat = EVP_PatternLVStatus ((int)pat_stat | (int)EVP_StaleWFRefs);
    if (stat & UNS_PatternVerify)
        pat_stat = EVP_PatternLVStatus ((int)pat_stat | (int)EVP_PatternVerify | (int)EVP_InitialLoad);

    int NumPats = GetNumPatterns();
    for (int pat_num = 0; pat_num < NumPats; pat_num++)
    {
        EVO_TIPattern *pat = GetPattern (pat_num);
        if (pat)
            pat-> SetLoaderStatus (pat_stat);
    }
}

/* ******************************************************************** */
/*                          ClearContigPatterns                         */
/*  Purpose: Used to clear blocks of contiguous patterns. Each pattern  */
/*     in a contiguous block has a pointer to the pattern before (From) */
/*     and after (To) it in the block. This routine sets those pointers */
/*     to NULL.                                                         */
/* ******************************************************************** */
void UTL_BurstLoader::
ClearContigPatterns ()
{
    int NumPats = GetNumPatterns();
    for (int ii = 0; ii < NumPats; ii++) 
    {
        EVO_TIPattern *pat = GetPattern (ii);
        if (pat)
        {
            pat -> SetFromPattern ();
            pat -> SetToPattern ();
            pat -> ResetLoaderStatus (EVP_PatternRefed);
        }
    }
}

// Resolve the pattern label references for the burst
void UTL_BurstLoader::
ResolvePatternLabels()
{
    std::vector<EVO_TIPattern*> tipatlist;

    int NumPats = GetNumPatterns();
    for (int ii = 0; ii < NumPats; ii++)
    {
        EVO_TIPattern *pat = GetPattern (ii);
        if (pat)
            tipatlist.push_back(pat);
    }
    if (!tipatlist.empty())
    {
	if(EVO_TIPattern::ResolveRefs(tipatlist, GetParentName(), (m_parentBurst != NULL))) {
	    ResetStatus(UNS_LabelRefResolveError);
	}
	else {
	    SetStatus(UNS_LabelRefResolveError);
	}
    }
}

/* ******************************************************************** */
/*                          Allocate                                    */
/*  Purpose:  allocate the patterns in tester memory.                   */
/* ******************************************************************** */
int UTL_BurstLoader::
Allocate ()
{
    int rval = 0;

    ResetDriverError(); // clear any errors from previous driver calls
    AllocatePIDs();
    NotifyDrivers(UTL_BL_ALLOCATE);
    if (!DriverError()) {
        int NumPats = GetNumPatterns();
        for (int ii = 0; ii < NumPats; ii++)
        {
            EVO_TIPattern *pat = GetPattern (ii);
            if (pat)
                pat -> SetLoaderStatus (EVP_Allocated);  // flag pattern as in use
        }
    }
    else
    {
        rval = -1;
    }
    return rval;
}

/* ******************************************************************** */
/*                          Evaluate                                    */
/*  Purpose:  Evaluate the patterns and check for contiguous block      */
/*    errors. Setup link list for contiguous blocks between patterns.   */
/* ******************************************************************** */
int UTL_BurstLoader::
Evaluate ()
{
    int rval = 0;

    ResolvePatternLabels(); // resolve pattern label references
    // Evaluate TriggerRef information and submit to global resolver (if needed)
    UpdateTriggerRefs (); 
    UpdateDSPControlRefs ();

    // Evaluate is executed unconditionally. It is controlled by a global flag at
    // the walk level.
    double StartTime = ev_GetTime ();
    //
    // Build the contiguous load chains and check for conflicts
    int NumPats = GetNumPatterns();
    for (int ii = 0; ii < NumPats; ii++) {
        EVO_TIPattern *pat = GetPattern(ii);
        if (!pat)
        {
            // Error contig conflict
            ostringstream errMsg;
            errMsg << "Pattern Burst Error: Null pattern found in the burst: " << EV_NS(GetParentName());
            UTL_ReportError (UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str(), NULL, __FILE__, __LINE__); 
            continue;
        }
        if (!HasExecuteAction(ii)) // ignore Bypass and Ref patterns
            continue;
        //
        // build list of patterns which need to be loaded
        if (pat->PatternLoadRequired())
            m_patternsToLoad.insert(pat);

 	pat -> SetLoaderStatus (EVP_PatternRefed); 

        if (ii == (NumPats - 1))   // no need to check the final pattern in the burst for contiguity
            continue;

        //
        // Ask physical drivers if the pattern after this pattern needs to be loaded contiguously.
        // This is currently only true for D96, but may pop up again in some future hardware.
        bool contigPattern =  NotifyDrivers(UTL_BL_QUERY_CONTIG, ii);
        if (!contigPattern)
            continue;
        //
        // Pattern following this one needs to be contiguous. Make sure that we don't already have a relationship
        // between this pattern and some other following pattern or the next pattern and some other previous pattern
        EVO_TIPattern *next_pat = GetPattern(ii+1);
        EVO_TIPattern *next_from_pat = (next_pat ? next_pat->GetFromPattern() : NULL);
        EVO_TIPattern *to_pat = pat->GetToPattern();
        if (next_from_pat != NULL && next_from_pat != pat)
        {
            // Error contig conflict
            ostringstream errMsg;
            errMsg << "Pattern Burst Error: The hardware" 
                << " requires that the pattern following: " << EV_NS(pat->GetName())
                << " needs to be loaded contiguously, but it is followed by pattern: " 
                << EV_NS(next_pat->GetName()) << " in the burst: " << EV_NS(GetParentName())
                << " and the pattern: " << EV_NS(next_from_pat->GetName())
                << " in another burst.";
            UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errMsg.str().c_str(), NULL, __FILE__, __LINE__); 
        }
        else if (to_pat != NULL && to_pat != next_pat)
        {
            // Error contig conflict
             ostringstream errMsg;
             errMsg << "Pattern Burst Error: The hardware"
                 << " requires that the pattern following: " << EV_NS(pat->GetName())
                 << " needs to be loaded contiguously, but it is followed by pattern: " 
                 << EV_NS(next_pat->GetName()) << " in the burst: " << EV_NS(GetParentName())
                 << " and that pattern follows the pattern: " << EV_NS(to_pat->GetName())
                 << " in another burst.";
             UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errMsg.str().c_str(), NULL, __FILE__, __LINE__); 
        }
        else if (next_pat)
        {
            bool pass_contig_test = true;
            // check for duplicate pattern in the contig chain
            for (EVO_TIPattern *contig_pat = pat; contig_pat != NULL; contig_pat = contig_pat->GetFromPattern())
            {
                if (next_pat == contig_pat)
                {
                    // Error contig conflict
                    ostringstream errMsg;
                    errMsg << "Pattern Burst Error: The hardware"
                        << " requires that the pattern: " << EV_NS(next_pat->GetName())
                        << " needs to be loaded contiguously after the patterns which precede it in the pattern burst: " 
                        << EV_NS(GetParentName()) << ", but " << EV_NS(next_pat->GetName())
                        << " is already in the chain of patterns that precede it (possibly in another burst).";
                        UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errMsg.str().c_str(), NULL, __FILE__, __LINE__); 
                     pass_contig_test = false;
                }
            }
            if (pass_contig_test)
            {
                next_pat->SetFromPattern(pat);
                pat->SetToPattern(next_pat);
            }
        }
    }
    ResetDriverError(); // clear any errors from previous driver calls
    NotifyDrivers(UTL_BL_EVALUATE);
    if (DriverError())
        rval = -1;

    EV_CURTP -> CalcPatternLoadTime (StartTime);
    return rval;

}

/* ******************************************************************** */
/*                          ClearOldPatterns                            */
/*  Purpose: Clear abandoned patterns out of tester memory. The         */
/*    methods will mark all used patterns in the flow. Check the symbol */
/*    table for unused patterns and deallocate any tester memory used   */
/*    by them. See BaseSymbol::Execute() for load flow.                   */
/* ******************************************************************** */
static const int uns_MAX_PATTERNS = 32768;

void UTL_BurstLoader::
ClearOldPatterns ()
{
#ifdef PHASE_EXEC_LIB
    if (EV_CURTP -> TestChangeFlags (EVG_PROGRAM_SHARE))
        return;
    BaseSymbol *patts[uns_MAX_PATTERNS];
    int NumOfPatts = EV_GetObjectPtrList (patts, uns_MAX_PATTERNS, EV_TI_PATTERN);
    for (int ii = 0; ii < NumOfPatts; ii++) {
        EVO_TIPattern *pat = (EVO_TIPattern *) patts[ii];
        if ((pat -> GetLoaderStatus () & EVP_PatternRefed) == 0) {  /* non used pattern in memory */
            if (pat -> GetFromPattern () != NULL) {
                pat -> GetFromPattern () -> SetLoaderStatus (EVP_PatternStale | EVP_InitialLoad);
                pat -> SetFromPattern ();   /* insure leftover contig links are killed */
            }
            if (pat -> GetToPattern () != NULL) {
                pat -> GetToPattern () -> SetLoaderStatus (EVP_PatternStale | EVP_InitialLoad);
                pat -> SetToPattern ();
            }
            pat -> SetPmid (EVr_PT_NO_PMID);
            if (pat -> GetLoaderStatus() | EVP_Allocated) {
                int Pid = pat -> GetTIPatternID();
                ResetDriverError(); // clear any errors from previous driver calls
                UTL_BurstLoaderEvent(UTL_BL_DEALLOC_PID, Pid, 0);
                if (!DriverError())
                    pat -> ResetLoaderStatus (EVP_PatternLoaded | EVP_Allocated);
                pat -> SetLoaderStatus (EVP_PatternStale | EVP_InitialLoad);
            }
        }
    }
#endif
}

/*-------------------------------------------
	Indent()
  -------------------------------------------*/
inline const char *
Indent (int indent)
{
    return BaseSharedObject::Indent (indent);
};

/* ***************************************************************************** */

void UTL_BurstLoader::
DebugDump (FILE * fout, int indent) const
{
    fprintf (fout, "%s%s()\n", EV_NS(Indent (indent)), __PRETTY_FUNCTION__);
    fprintf (fout, "%sUTL_BurstLoader for %s\n", EV_NS(Indent (indent)), GetParentName());
    fprintf (fout, "%sBurstLoader ID=%d\n", EV_NS(Indent (indent)), m_loaderId);
    fprintf (fout, "%sstatus=0x%x \n", EV_NS(Indent (indent)), ObjStatus);
    fprintf (fout, "%sPatterns: ", EV_NS(Indent (indent)));
    int num_pats = GetNumPatterns();
    for (int ii = 0; ii < num_pats; ii++) 
        fprintf (fout, "%s, ", GetPattern(ii)->GetName());
    fprintf (fout, "\n");
    const_cast<UTL_BurstLoader*>(this)->NotifyDrivers(UTL_BL_DEBUG_DUMP, indent+1);
}

/* ***************************************************************************** */

// find the start of the chain
static EVO_TIPattern *FindContigHead(EVO_TIPattern *pat)
{
    EVO_TIPattern *rval = pat;
    while (rval && rval->GetFromPattern())
        rval = rval->GetFromPattern();
    return rval;
}

//
// ensure that all patterns in the chain have the same pmid
static bool AllContigAllocated(EVO_TIPattern *pat)
{
    bool rval = true;
    EVO_TIPattern *cur = FindContigHead(pat); // get the start of the chain
    if (cur)
    {
        int pmid = cur->GetPmid(); // initial pmid to compare to the rest of the chain

        // loop until we reach the end of the chain, or we encounter a pmid that doesn't match
        while (cur && cur->GetPmid() == pmid)
            cur = cur->GetToPattern();

        // check to see whether we reached the end of the chain or the pmids didn't match
        if (cur && cur->GetPmid() != pmid)
            rval = false;
    }
    return rval;
}

//
// set the pmid on all patterns in the chain
static void SetContigAllocation(EVO_TIPattern *pat, int pmid)
{
    EVO_TIPattern *cur = FindContigHead(pat); // move to start of the chain
    // iterate over the chain, setting the pmid on each link
    while (cur != NULL) {
        int oldPmid = cur->GetPmid();
        if (oldPmid != pmid && oldPmid != EVr_PT_NO_PMID)
        {
            ostringstream errMsg;
            errMsg << __PRETTY_FUNCTION__ << " Went to set pmid of " << pmid << " in pattern " << cur->GetName() << " but a pmid of " << oldPmid << " was already set.";
            UTL_ReportError (UTL_ERR_INTERNAL, errMsg.str().c_str(), NULL, __FILE__, __LINE__);
        }
        cur -> SetPmid(pmid);
        cur = cur -> GetToPattern();
    }
}

//
// Check every pattern for the flagged PMIDs and reset them
static void DeletePmidUsage(std::set<int> Pmids2Delete)
{
    if (Pmids2Delete.empty())
        return;
    BaseSymbol *Pats[uns_MAX_PATTERNS];
    int NPats = EV_GetObjectPtrList (Pats, uns_MAX_PATTERNS, EV_TI_PATTERN);
    if ((Pats != NULL) && (NPats > 0)) {
        for (int pi = 0; pi < NPats; pi++) {
            EVO_TIPattern *pat = (EVO_TIPattern *)Pats[pi];
            if (pat && Pmids2Delete.count(pat -> GetPmid()) > 0)
            {
                const ev_SegmentExecModes dummy(EVP_ExecuteNormal);
                pat -> SetPmid(EVr_PT_NO_PMID);
                pat -> SetForcePatternReload (dummy, TRUE);
            }
        }
    }
}

void UTL_BurstLoader::
AllocatePIDs()
{
    int num_pats = GetNumPatterns();
    int ii = 0;
    std::set<int> Pmids2Delete;
    for (ii = 0; ii < num_pats; ii++) {     // make a pass and look for PMIDs that need deallocation
        EVO_TIPattern *pat = GetPattern(ii);
        if (!pat)
            continue;
        //
        // If pattern is not part of a chain and has a pmid, deallocate the PMID
        if ((pat -> GetFromPattern() == NULL) && (pat -> GetToPattern() == NULL)) {
            int pmid = pat -> GetPmid();
            if (pmid > 0)
                Pmids2Delete.insert (pmid);
        }
        else {
            // if pattern is part of a chain with inconsistent PMIDs, deallocate the PMID
            int pmid = pat -> GetPmid();
            if (pmid > 0) {
                if (AllContigAllocated(pat) == false)
                    Pmids2Delete.insert (pmid);
            }
        }
    }
    DeletePmidUsage(Pmids2Delete); // Check every pattern for the flagged PMIDs and reset them
    for (std::set<int>::iterator Pmids2DeleteIter = Pmids2Delete.begin(); 
          Pmids2DeleteIter != Pmids2Delete.end(); Pmids2DeleteIter++)
    { 
        if (*Pmids2DeleteIter > 0)
        {
            // Notify drivers to deallocate the deleted PMIDs
            _PMIDAllocation.DeallocID(*Pmids2DeleteIter);
            NotifyDrivers(UTL_BL_DEALLOC_PMID, *Pmids2DeleteIter);
        }
    }
    for (ii = 0; ii < num_pats; ii++) {     // make a pass and allocate PMIDs as needed
        EVO_TIPattern *pat = GetPattern(ii);
        if (pat != NULL) {
            if (((pat -> GetFromPattern() != NULL) || (pat -> GetToPattern() != NULL)) && (pat -> GetPmid() < 1)) {
                int pmid = _PMIDAllocation.AllocID();
                SetContigAllocation(pat, pmid);
            }
        }
    }
}

const char *taskStrings[] = {
    "bool UTL_BurstLoader::NotifyDrivers UTL_BL_CONFIG",                     // Notify parent of your configuration
    "bool UTL_BurstLoader::NotifyDrivers UTL_BL_EVALUATE",                   // Pattern loader Evaluate task
    "bool UTL_BurstLoader::NotifyDrivers UTL_BL_ALLOCATE",                   // Allocate patterns in tester memory
    "bool UTL_BurstLoader::NotifyDrivers UTL_BL_START_PATTERN_LOAD",         // Start pattern load
    "bool UTL_BurstLoader::NotifyDrivers UTL_BL_END_PATTERN_LOAD",           // End pattern load
    "bool UTL_BurstLoader::NotifyDrivers UTL_BL_DEALLOC_PID",                // Deallocate a pattern identifier
    "bool UTL_BurstLoader::NotifyDrivers UTL_BL_DEALLOC_PMID",               // Deallocate a pattern block identifier
    "bool UTL_BurstLoader::NotifyDrivers UTL_BL_DEBUG_DUMP",                 // Debug dump
    "bool UTL_BurstLoader::NotifyDrivers UTL_BL_QUERY_CONTIG",               // Query whether a pattern requires contiguous loading
    "bool UTL_BurstLoader::NotifyDrivers UTL_BL_SUBMIT_PATTERN_INFO",        // Task to submit pattern information
    "bool UTL_BurstLoader::NotifyDrivers UTL_BL_SUBMIT_PATTERN_TYPE_SUMMARY",// Task to submit pattern type summary
    "bool UTL_BurstLoader::NotifyDrivers UTL_BL_SUBMIT_PATTERN_RES_SUMMARY", // Task to submit pattern resource summary
    "bool UTL_BurstLoader::NotifyDrivers UTL_BL_SUBMIT_BURST_TYPE_SUMMARY",  // Task to submit burst type summary
    "bool UTL_BurstLoader::NotifyDrivers UTL_BL_SUBMIT_BURST_RES_SUMMARY",   // Task to submit burst resource summary
    "bool UTL_BurstLoader::NotifyDrivers UTL_BL_SUBMIT_FREE_USAGE_INFO",     // Task to submit free usage information
};
bool UTL_BurstLoader::
NotifyDrivers(int task, int id)
{
    Region_Timer rt (taskStrings[task], __FILE__, __LINE__, 0);
    bool rval = false;
#ifdef PHASE_EXEC_LIB
   rval = UTL_BurstLoaderEvent(task, id, GetLoaderId());
#endif
   return rval;
}

UTL_BurstLoader *UTL_BurstLoader::
GetLoaderByThreadID(unsigned int id)
{
    return _loaderRegistry.getLoader (id);
}

/* ***************************************************************************** */
// Trigger Ref Support
/* ***************************************************************************** */
/* ***************************************************************************** */

std::vector<std::pair <int, int> > UTL_BurstLoader::
GetSyncReferences () const
{
    const_cast<UTL_BurstLoader*>(this)->UpdateTriggerRefs(); // hack! cheating the const flag
    vector<pair <int, int> > rval;
    rval.assign(m_triggerRefs.begin(), m_triggerRefs.end()); // convert set to vector
    return (rval);
}


void UTL_BurstLoader::
UpdateTriggerRefs()
{
    if (m_syncRefsTT.MakeCurrent() == false)
        return; // nothing changed

    set<pair <int, int> > tempTriggerSet;
    //
    // Collect the current TriggerUsage information from all patterns
    int num_pats = GetNumPatterns();
    for (int ii = 0; ii < num_pats; ii++)     // make a pass and look for PMIDs that need deallocation
    {
        EVO_TIPattern *pat = GetPattern (ii);
        if(pat==NULL) continue;
        int numDomains(pat->GetNumDomains());
        for(int domIndx=0; domIndx<numDomains; ++domIndx) {
            PatternLV *genericlv = pat ? pat->GetGenericPatternLVI(domIndx) : NULL;
            int patternId = pat ? pat->GetTIPatternID() : -1;
            const ev_TriggerReferenceSet *PatTriggerSetPtr = (genericlv) ? genericlv->GetMSDITriggerRefs() : NULL;
            if (PatTriggerSetPtr)
            {
                vector<int> currentTriggerSet;
                PatTriggerSetPtr->GetVector(currentTriggerSet);
                for(int syncRefId : currentTriggerSet)
                    tempTriggerSet.insert(make_pair (patternId, syncRefId));
            }
        }
    }
    // Now compare the TempTriggerSet with TriggerSet
    if (m_triggerRefs != tempTriggerSet)
    {
        //  Update TriggerSet with TempTriggerSet
        m_triggerRefs = tempTriggerSet;
        UTL_SyncReference_ChangeNotifyResolver (m_loaderId);
    }
    // Check to see, if we have any trigger reference defined and what type
    if (m_triggerRefs.empty())
        UTL_SyncReference_UnsubmitThread (m_loaderId);
}

void UTL_BurstLoader::
ResolveSyncRefs (const EVO_SyncReference *syncTablePtr)
{
    UpdateTriggerRefs();
    // If current thread has any TriggerRefs, submit them to resolve
    if (m_triggerRefs.size() != 0 && syncTablePtr)
        UTL_SyncReference_SubmitThread (m_loaderId, syncTablePtr->GetSyncReferenceID());
}


namespace {

// 0 element (UTL_PAT_REF_Invalid) is a reserved entry and 0 is used an illegal prameter 
UTL_ReferenceType types[] = { UTL_PAT_REF_Invalid,  UTL_PAT_REF_DSPSend, UTL_PAT_REF_RegSend, UTL_PAT_REF_Capture };

const int num_types = sizeof(types) / sizeof(types[0]);

int GetDSPControlRefTypeIdx(UTL_ReferenceType type)
{
    int typeIdx = 0; // illegal 
    switch (type)
    {
    case UTL_PAT_REF_DSPSend: typeIdx = 1; break;
    case UTL_PAT_REF_RegSend: typeIdx = 2; break;
    case UTL_PAT_REF_Capture: typeIdx = 3; break;
    default:
        break;
    }
    return typeIdx;
}

}


void
UTL_BurstLoader::UpdateDSPControlRefs()
{
    m_DSPControlRefNames.clear();
    m_DSPControlRefNames.resize(num_types);
    m_DSPControlRefPins.clear();
    m_DSPControlRefPins.resize(num_types);

    int num_pats = GetNumPatterns();
    for (int ii = 0; ii < num_pats; ii++)     // make a pass and look for PMIDs that need deallocation
    {
        EVO_TIPattern *patternPtr = GetPattern(ii);
        if (!patternPtr)
            continue;
        UTLPatternSupport pat(patternPtr->GetTIPatternID());
        UTLDigitalSliceIter dsIter = pat.GetDigitalSliceIter();
        for (dsIter.Begin(); !dsIter.End(); ++dsIter)
        {
            UTLSrcPatVarSupport srcPatVar = pat.GetSourcePatternVar(*dsIter);
            if (!srcPatVar.Valid())
                continue;
            for (int typeIdx = 1; typeIdx < num_types; typeIdx++)
            {
                UTL_ReferenceType type = types[typeIdx];
                // add all the DspControlRefs to the list
                int num_DPS_ctrl_refs = srcPatVar.GetNumPinReferences(type);
                for (int refIdx = 0; refIdx < num_DPS_ctrl_refs; refIdx++)
                {
                    UTL::StringS refName = srcPatVar.GetPinReferenceName(type, refIdx);
		    UTL::PinML pinML = srcPatVar.GetPinReferencePins(type, refIdx);

		    if ((refName != UTL::UTL_VOID) && (pinML.Valid()))
                    {
                        m_DSPControlRefNames[typeIdx].push_back(refName);
                        m_DSPControlRefPins[typeIdx].push_back(pinML);
                    }
                } // for(int refIdx = 0; ..
            }
        } // for (dsIter.Begin(); ...
    } // for (int patIdx = 0; ...
}

const std::vector<UTL::StringS> &UTL_BurstLoader::GetDSPControlRefNames(UTL_ReferenceType type) const
{
    int typeIdx = GetDSPControlRefTypeIdx(type);

    if (typeIdx == 0)
    {
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, "UTL_BurstLoader::GetDSPControlRefNames called with illegal parameter", NULL, __FILE__, __LINE__);
    }
    return m_DSPControlRefNames[typeIdx];
}

const std::vector<UTL::PinML> &UTL_BurstLoader::GetDSPControlRefPins(UTL_ReferenceType type) const
{
    int typeIdx = GetDSPControlRefTypeIdx(type);

    if (typeIdx == 0)
    {
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, "UTL_BurstLoader::GetDSPControlRefPins called with illegal parameter", NULL, __FILE__, __LINE__);
    }
    return m_DSPControlRefPins[typeIdx];
}

bool UTL_BurstLoader::GetHardwareMultisiteFlag () const
{
    bool rval = false;
    if (m_parentPattern)
        rval = m_parentPattern->GetHardwareMultisiteFlag();
    else if (m_parentBurst)
        rval = m_parentBurst->GetHardwareMultisiteFlag();
    return rval;
}


/* ***************************************************************************** */

extern EV_TESTPROGSTATE evT_ProcessTPState (EV_TESTPROGSTATE new_state, EV_TP_NOTIFY_TY nflag, int FOR_DEBUG( which ) );

// APIs migrated from DmsdThread

int UTL_BurstLoader::
LoadPatterns ()
{
    Region_Timer rt (__PRETTY_FUNCTION__, __FILE__, __LINE__, 0);


    int rval = 0;

    // if the waveform compile failed, just skip this
    if (!GetPatSetup()->ValidWaveformCompile())
        return rval;

    EV_TESTPROGSTATE SaveState = EV_TP_READY;
    int num_pats = GetNumPatterns();
    int ii = 0;
    int first_pattern = (m_patternLoadIndex == 0) ? 1 : 0; // special flag, this is the first pattern to be loaded
    NotifyDrivers(UTL_BL_START_PATTERN_LOAD, first_pattern);
    for (ii = 0; ii < num_pats; ii++) {     // make a pass and look for PMIDs that need deallocation
        EVO_TIPattern *pat = GetPattern(ii);
        if (!pat)
            continue;
        if (pat->PatternLoadRequired())
        {
            FILE *fp = get_execfp(IO_DD, stdout);

            //
            // Load the patterns
            // Display header information for pattern loading.
            if (m_patternLoadIndex == 0)
            {
                if (((tr_sp->execute_mode == EVx_USING_HW) || (TR_DEBUG_PROD(FLOW_SUPPORT, BIT_31, FALSE))) &&
                    (fp != NULL))
                {
                    fprintf(fp, "\nLoading patterns (%s)\n\n", EV_NS(tr_gettime()));
                    fprintf(fp, "  Pattern     Pattern Name\n");
                    fprintf(fp, "------------  ----------------------------\n");
                }
            }

            // generate load message
            int numPatterns =  m_patternsToLoad.size(); // total number of patterns to load
            if (((tr_sp->execute_mode == EVx_USING_HW) || (TR_DEBUG_PROD(FLOW_SUPPORT, BIT_31, FALSE))) &&
                (fp != NULL))
            {
                int numDigits = log10(numPatterns) + 1;     // number of digits in the max pattern number
                int numSpaces = max(8-(2*numDigits), 0);    // number of spaces to pad before the pattern name
                fprintf(fp, "%*d of %*d  %*s%s\n", numDigits, ++m_patternLoadIndex, numDigits, numPatterns, 
                        numSpaces, "", pat->GetName());
            }

            //
            // Footer for pattern loading completion
            if (m_patternLoadIndex == numPatterns)
            {
                if (((tr_sp->execute_mode == EVx_USING_HW) || (TR_DEBUG_PROD(FLOW_SUPPORT, BIT_31, FALSE))) &&
                    (fp != NULL))
                {
                    fprintf(fp, "\nPattern load complete (%s)\n\n", EV_NS(tr_gettime()));
                }
            }
            
        }
        pat->EnableFlexFileSharing();
        pat->LoadPattern();
        EVf_FlexFile* flexfile = pat->GetSharedFlexFile();
        pat->DisableFlexFileSharing();
        if (flexfile != NULL) {
           flexfile->CloseFile();
           delete flexfile;
        }
    }
    NotifyDrivers(UTL_BL_END_PATTERN_LOAD);
    return rval;
}

// ---------------------------------------------------------------------------

int
UTL_BurstLoader::SetupPatternLoad ()
{
    int rval = 0;
    ClearContigPatterns (); // note, this can screw up other bursts, all bursts in 
                            // the namespace need to be evaluated after this is done
    EV_CURTP -> ResetChangeFlags (EVG_PATTERN_EVALUATED);
    m_patternsToLoad.clear(); // global tracker of patterns that need loading
    m_patternLoadIndex = 0;   // global tracker of pattern load
    return rval;
}

bool UTL_BurstLoader::
SubmitPatternInfo ()
{
    NotifyDrivers(UTL_BL_SUBMIT_PATTERN_INFO);
    if (DriverError()) {
        return false;
    }
    return true;
}

bool UTL_BurstLoader::
SubmitSerdesInfo ()
{
    NotifyDrivers(UTL_BL_SUBMIT_SERDES_BURST_INFO);
    if (DriverError()) {
        return false;
    }
    return true;
}


bool UTL_BurstLoader::
SubmitSerdesSummary ()
{
    NotifyDrivers(UTL_BL_SUBMIT_SERDES_BURST_SUMMARY);
    if (DriverError()) {
        return false;
    }
    return true;
}

bool UTL_BurstLoader::
SubmitPatternTypeSummary (int patSetupId)
{
    NotifyDrivers(UTL_BL_SUBMIT_PATTERN_TYPE_SUMMARY, patSetupId);
    if (DriverError()) {
        return false;
    }
    return true;
}

bool UTL_BurstLoader::
SubmitPatternResourceSummary (int patSetupId)
{
    NotifyDrivers(UTL_BL_SUBMIT_PATTERN_RES_SUMMARY, patSetupId);
    if (DriverError()) {
        return false;
    }
    return true;
}

bool UTL_BurstLoader::
SubmitPatternBurstTypeSummary (unsigned int patExecId)
{
    NotifyDrivers(UTL_BL_SUBMIT_BURST_TYPE_SUMMARY, patExecId);
    if (DriverError()) {
        return false;
    }
    return true;
}

bool UTL_BurstLoader::
SubmitPatternBurstResourceSummary (unsigned int patExecId)
{
    NotifyDrivers(UTL_BL_SUBMIT_BURST_RES_SUMMARY, patExecId);
    if (DriverError()) {
        return false;
    }
    return true;
}

bool UTL_BurstLoader::
SubmitPatternFreeInfo ()
{
    NotifyDrivers(UTL_BL_SUBMIT_FREE_USAGE_INFO);
    if (DriverError()) {
        return false;
    }
    return true;
}
