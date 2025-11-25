#pragma once
#include <stdio.h>
#include <vector>
#include <set>

#include <sys/types.h> 
#include <EV_DigitalBase.hxx>
#include "UTLPatternSupport.h"
#include "include/dev/UTL_BaseWrapper.h"
#include <TransactionCounter.h>

// ***************************************************************************** 
// File UTL_BurstLoader.h
// ***************************************************************************** 
enum UNS_loader_status_t {
    UNS_LoaderUpToDate        = 0x0,
    UNS_VectorsDirty          = 0x1,
    UNS_UInstDirty        = 0x2,
    UNS_UInstRefDirty         = 0x4,
    UNS_WFRefDirty        = 0x8,
    UNS_WFRefForceReload      = 0x10,       // used by WFCompiler to force reload of pattern wf info 
    UNS_NeedsEvaluation       = 0x20,
    UNS_NeedsAllocation       = 0x40,
    UNS_NeedsSetupPatternLoad     = 0x80,                 // SetupPatternLoad needs to be performed
    UNS_PatternReloadNeeded       = 0x100,                // Thread::ExecPrep needs to be performed
    UNS_ContainsScanPatterns      = 0x200,                // Temporary flag used during pattern load of scan patterns.
    UNS_SetupPatternLoadHasError  = 0x400,

    //dirty flag for DPRO 3GL+ and DSP Send 3GL+ data reload, also added it into UNS_AllLoadDirty
    UNS_DproDirty                 = 0x800,
    UNS_DspSendDirty              = 0x1000,

    UNS_PatternVerify         = 0x2000,
    UNS_TriggersDirty             = 0x4000,
    UNS_EvaluateHasError  = 0x8000,
    UNS_AllocateHasError  = 0x10000,
    UNS_LabelRefResolveError  = 0x20000,

    UNS_AllDirty          = (UNS_NeedsSetupPatternLoad | UNS_NeedsEvaluation | UNS_NeedsAllocation)

                            // Note: the UNS_LoaderInitializationDirty flags have been purposely left out of the UNS_AllDirty flags
                            //       This is because the AllDirtyFlags have to do with the internal condition of the Loader objects, 
                            //       where the UNS_LoaderInitializationDirty flags are used to determine whether the loader object
                            //       needs to be recreated or not (these flags used to be in the Thread object, they were moved because
                            //       this information needs to be stored per exec mode).
                            //       
};



class EVO_TIPattern;
class EV_PatternListRow;
class BaseSymbol;
class EV_DmsdThread;
class EV_PatternBurst;
class EVO_PatSetup;
class EVO_SyncReference;
class EVO_TIPattern;
/* ***************************************************************************** */

class UTL_BurstLoader
{
public:
private:
    EV_PatternBurst* m_parentBurst;
    EV_PatternListRow* m_parentPattern;
    UNS_loader_status_t ObjStatus;          // loader status flags
    static int m_driverError;
    static std::set<EVO_TIPattern*> m_patternsToLoad; // global tracker of patterns that need loading
    static int m_patternLoadIndex;          // global tracker of pattern load
    unsigned int m_loaderId;
    std::set<std::pair <int, int> >   m_triggerRefs; // set of patternId / syncRefId pairs
    std::vector<std::vector<UTL::StringS> > m_DSPControlRefNames;
    std::vector<std::vector<UTL::PinML> > m_DSPControlRefPins;
    evLicenseState m_licenseState;

    LTXC::TransactionTracker m_syncRefsTT;
    LTXC::TransactionTracker m_validateLicenseTT;

    // Private methods
    UTL_BurstLoader (); // default constructor, invalid
    UTL_BurstLoader (const UTL_BurstLoader &); // copy constructor, invalid

public:
    UTL_BurstLoader (EV_PatternBurst *parent); // loader for a pattern burst
    UTL_BurstLoader (EV_PatternListRow *parent);  // loader for a single pattern
    ~UTL_BurstLoader ();

    UNS_loader_status_t GetStatus ();             // loader status
    void SetStatus (UNS_loader_status_t bits);
    void ResetStatus (UNS_loader_status_t bits);
    unsigned int GetLoaderId() const;

private:
    // helper funcs
    const BaseSymbol *GetObject(int which) const;
    bool HasExecuteAction (int which);
    void AllocatePIDs();
    bool NotifyDrivers(int task, int id = -1);
    static void ResetDriverError();
    static bool DriverError();
    EV_DmsdThread *GetParentThread () const;

public:
    // system hooks
    int ValidateLicense ();
    void ForcePatternLoad (UNS_loader_status_t);
    void DebugDump (FILE *fout = stderr, int indent = 0) const;
    int LoadPatterns ();
    void UpdateTriggerRefs();
    void UpdateDSPControlRefs();
    void ResolveSyncRefs(const EVO_SyncReference *syncTablePtr);
    void ResolvePatternLabels(); // Resolve the pattern label references for the burst
    const std::vector<UTL::StringS> &GetDSPControlRefNames(UTL_ReferenceType type) const;
    const std::vector<UTL::PinML> &GetDSPControlRefPins(UTL_ReferenceType type) const;

    // Support for the model interface
    int GetNumPatterns() const;
    EVO_TIPattern *GetPattern(int index);
    const EVO_TIPattern *GetPattern (int which) const;
    const EVO_TIPattern *GetFirstPattern() const; // the the TIPattern object for the first pattern of the burst
    static void SetDriverError(int event);
    int GetBurstLoaderStatus() const;
    const char *GetName() const; // returns name of the Pattern or Burst in "<[pname|bname]>" format
    const char *GetParentName() const; // returns name of the Pattern or Burst in "PatSetup: <name> [Pattern|Burst]: <[pname|bname]>" format
    static UTL_BurstLoader *GetLoaderByThreadID(unsigned int id);
    const EVO_PatSetup* GetPatSetup() const;
    typedef std::pair<int, int> PatSyncRefIdPair;
    std::vector<PatSyncRefIdPair> GetSyncReferences () const; // vector of patId / syncrefId pairs
    bool GetHardwareMultisiteFlag () const;

    // Hooks for loader events
    int SetupPatternLoad();
    int Evaluate ();                // Invokes UTL_BL_CONFIGURE and UTL_BL_EVALUATE
    int Allocate ();                // Invokes UTL_BL_ALLOCATE_PAT and UTL_BL_ALLOCATE_CONTIG
    static void ClearOldPatterns ();    // Invokes UTL_BL_DEALLOCATE_PAT and UTL_BL_DEALLOCATE_CONTIG
    void ClearContigPatterns ();       // Initializes from/to pattern links and resets PatRefed status

    bool SubmitPatternInfo ();                                         // Invokes UTL_BL_SUBMIT_PATTERN_INFO
    bool SubmitSerdesInfo ();                                          // Invokes UTL_BL_SUBMIT_SERDES_BURST_INFO
    bool SubmitSerdesSummary ();                                       // Invokes UTL_BL_SUBMIT_SERDES_BURST_SUMMARY
    bool SubmitPatternTypeSummary (int patSetupId);                    // Invokes UTL_BL_SUBMIT_PATTERN_TYPE_SUMMARY
    bool SubmitPatternResourceSummary (int patSetupId);                // Invokes UTL_BL_SUBMIT_PATTERN_RES_SUMMARY
    bool SubmitPatternBurstTypeSummary (unsigned int burstExecId);     // Invokes UTL_BL_SUBMIT_BURST_TYPE_SUMMARY
    bool SubmitPatternBurstResourceSummary (unsigned int burstExecId); // Invokes UTL_BL_SUBMIT_BURST_RES_SUMMARY
    bool SubmitPatternFreeInfo ();                                     // Invokes UTL_BL_SUBMIT_FREE_USAGE_INFO
};
