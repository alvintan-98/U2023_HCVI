#ifndef XS_PATTERN_EXEC_H
#define XS_PATTERN_EXEC_H

/***************************************************************************
        Copyright (C) LTX-Credence 2013. All rights reserved.

        Module:  XS_PatternExec.h

        Directory: /vobs/idrivers/support_lib/include/xs

        Purpose: The X-Series Unison physical driver implementation of model properties
                 which support /vobs/src/4gl/class/pattern_exec/DmsdExec.cxx.

 ***************************************************************************/

#include <vector>
#include <stdio.h>

#if !defined(UTL_COMMON_PAT_TYPES_h)
#endif

#include <dev/UTLBurstSupport.h>

#if !defined(XS_SEQUENCE_DATA_H)
#include <XS_SequenceData.h>
#endif

#if !defined(UTL_COMMON_PAT_EXEC_H)
#include <UTL_CommonPatExec.h>
#endif

#if !defined(TESTER_CONFIG_H)
const int  MAX_CPM_BOARDS = 20;		// copied from tester_config.h
#endif

#if !defined (XS_PATTERNLV_H)
#endif

#include <UnisonDriver.h> //for TMResultM

#include "pattern_load.h"

// **********************  utility functions  ****************************
class XS_FX_PatternBurstStruct;
class XS_PatternLV;

struct XS_ThreadSetup;


enum xsFailTypes {
    XS_PATTERN_EXECUTION_PASS,
    XS_PATTERN_EXECUTION_PASS_KAP,
    XS_PATTERN_IN_CONTINUOUS_MODE,
    XS_PATTERN_EXECUTION_TIMEOUT,
    XS_STOP_MICRO_INST_FAIL,
    XS_CONTINUOUS_MODE_FAIL,
    XS_PATTERN_EXECUTION_FAIL,
    XS_PATTERN_EXECUTION_FAIL_KAP,
    XS_PATTERN_EXECUTION_KAP_CONFLICT,
    XS_PATTERN_IN_CONTINUOUS_MODE_CONFLICT
};

enum XS_ExecPhase {
    XS_EXEC_ALL_PHASES = 0,
    XS_EXEC_PHASE_1    = 1,
    XS_EXEC_PHASE_3    = 3,
    XS_EXEC_PHASE_5    = 5,
    XS_EXEC_PHASE_7    = 7
};

enum XS_TS_ExecMode {
    XS_TS_ExecPreload,                          /* Used to generate stored states */
    XS_TS_ExecLastPF,                           /* Repeat the last execution */
    XS_TS_ExecLastFull,                         /* Repeat the last execution and process datalog info */
    XS_TS_ExecPF,                               /* Do execution and return Pass / Fail status */
    XS_TS_ExecFull,                             /* Do execution and process datalog info */
    XS_TS_ExecOnly,                             /* Only do execution - no results */
    XS_TS_ExecOnlyOF,                           /* Only do execution - overide fails */
    XS_TS_DatalogOnly,                          /* Only do datalog - no execution */
    XS_TS_ExecNoPolling,                        /* Start a pattern and return control right away */
    XS_TS_ExecFinish,                           /* Finish a previously started pattern execution */
    XS_TS_ContinuousPF,                         /* Test pattern continue in Pass / Fail mode */
    XS_TS_ContinuousFull,                       /* Test pattern continue in datalog mode */
    XS_TS_ExecFullCONT,                         /* Do MSDI execution, continue at fail, and process datalog */
    XS_TS_ExecFullSOF                           /* Do MSDI execution, stop at fail, and process datalog */
};

enum EVP_dmsd_ExecStatus_t {
    EVP_Dmsd_ExecUpToDate                = 0x0,

    EVP_Dmsd_StartLabelDirty             = 0x1,
    EVP_Dmsd_SequenceDirty               = 0x2,
    EVP_Dmsd_TriggerLabelDirty           = 0x4,
    EVP_Dmsd_AllocationDirty             = 0x10,
    EVP_Dmsd_KeepAliveSeqDirty           = 0x20, // keep alive sequence table entries dirty
    EVP_Dmsd_KeepAliveTransDirty         = 0x40, // keep alive transition dirty
    EVP_Dmsd_IgnoreLabelDirty            = 0x80,
    EVP_Dmsd_KeepAliveDirty              = (EVP_Dmsd_KeepAliveSeqDirty | EVP_Dmsd_KeepAliveTransDirty),
    EVP_Dmsd_ResolveDirty                =  EVP_Dmsd_StartLabelDirty,
    EVP_Dmsd_LoadDirty                   = (EVP_Dmsd_SequenceDirty | EVP_Dmsd_KeepAliveSeqDirty | EVP_Dmsd_IgnoreLabelDirty | EVP_Dmsd_TriggerLabelDirty),
    EVP_Dmsd_RegSendDirty                = 0x100,
    EVP_Dmsd_RegCapDirty                 = 0x200,
    EVP_Dmsd_RegSendCapDirty             = (EVP_Dmsd_RegSendDirty | EVP_Dmsd_RegCapDirty),
    EVP_Dmsd_AllExecDirty                = (EVP_Dmsd_ResolveDirty | EVP_Dmsd_LoadDirty | EVP_Dmsd_AllocationDirty | EVP_Dmsd_KeepAliveDirty | EVP_Dmsd_RegSendCapDirty),
    EVP_Dmsd_RowNumbersDirty             = 0x8000,
    EVP_Dmsd_SetupPatternExecHasError    = 0x10000,
    EVP_Dmsd_HasEntryLabel               = 0x2000000,

    // The following bits are used by the thread object to determine whether the data in the
    // PatternExec object needs to be recreated. These flags used to be part of the Thread
    // (with different names) but they needed to be per execution mode, so they were moved into
    // the pattern exec object. The names were changed to make it easier to understand which operations
    // they control.
    EVP_Dmsd_NeedsSetupPatternExec    = 0x20000000,
    EVP_Dmsd_NeedsExecPrep            = 0x40000000,
    EVP_Dmsd_ExecInitializationDirty  = (EVP_Dmsd_NeedsSetupPatternExec | EVP_Dmsd_NeedsExecPrep),

    EVP_Dmsd_HasKeepAlivePat          = 0x80000000
};

enum EVP_dmsd_ExecSetupStatus_t {
    EVP_Dmsd_SetupUpToDate               = 0x0,
    EVP_Dmsd_SetupNeedAllocate           = 0x2,
    EVP_Dmsd_SetupTriggerLabelDirty      = 0x4,
    EVP_Dmsd_SetupIgnoreLabelDirty       = 0x8,
    EVP_Dmsd_SetupKeepAliveDirty         = 0x10,
    EVP_Dmsd_SetupSequenceDirty          = (EVP_Dmsd_SetupKeepAliveDirty),
    EVP_Dmsd_SetupExecutionDirty         = (EVP_Dmsd_SetupIgnoreLabelDirty | EVP_Dmsd_SetupTriggerLabelDirty),
    EVP_Dmsd_SetupLoadDirty              = (EVP_Dmsd_SetupSequenceDirty | EVP_Dmsd_SetupExecutionDirty),
    EVP_Dmsd_SetupNew                    = (EVP_Dmsd_SetupNeedAllocate | EVP_Dmsd_SetupLoadDirty)
};

enum EV_MSDIBURST_WAIT_MODE {
    EV_MSDIBURST_WAIT_STOP = 0x01,
    EV_MSDIBURST_WAIT_KA   = 0x02,
    EV_MSDIBURST_WAIT_CONT = 0x04,
    EV_MSDIBURST_WAIT      = (EV_MSDIBURST_WAIT_STOP | EV_MSDIBURST_WAIT_KA | EV_MSDIBURST_WAIT_CONT)
};
struct XS_ExecLabel {
    XS_PatternLV *Pat;                          /* NULL identifies address not valid */
    int Offset;
    int Count;                                  /* -1 identifies count not valid */
    int Pid;                                    /* -1 identifies pid not valid */
};

struct XS_ThreadSetup {
    struct XS_ExecLabel CpmStart;
    struct XS_ExecLabel DpmStart;
    struct XS_ExecLabel Stop;
    struct XS_ExecLabel IFail;
};



class XS_SequenceData;
class XS_FX_PatternExec;

class XS_FX_PatternBurstExecObject {
private:
    int32		ThreadReloadId;
    int32		DSPPins;
    
    XS_TS_ExecFlags_t	ValidFlags;
    XS_TS_BooleanBits_t BooleanBits;
    int32		IFC;
    XS_FX_PatExec_t	AdjustedExec;
public:
    XS_FX_PatternBurstExecObject ();
    ~XS_FX_PatternBurstExecObject ();
    boolean Valid () const;
    void SetStatus (XS_TS_ExecFlags_t bits);
    XS_TS_ExecFlags_t GetStatus () const;
    XS_TS_BooleanBits_t GetBooleanBits () const;

    void SetDSPPins (int32 pins);
    boolean  HasDspSendStrIncr () const;

    void SetThreadReloadId (int32 threadId);
    int32 GetThreadReloadId () const;
    int32 GetIFC () const;
    void DebugDump (FILE* file = stdout, int indent = 1) const;

    // New Execute method and its support methods
    boolean ExecPrep(int slice_id);
    void StuffAdjustedExec (XS_FX_PatExec_t &, int ignore_count, int stop_count);
};

extern void ev_PatExec_Finish();

class XS_FX_PatternBurstStruct {
private:
    XS_TS_ExecMode		ExecMode;
    int32			SSid;
    double                      Timeout;
    UTL::Sites                  UserSites;   // site data specified by user for wait, ...
    boolean                     SitesValid;
    EV_MSDIBURST_WAIT_MODE      WaitMode;
    boolean                     StoppedFlag[ev_MaxSite + 1];
    boolean			Results[ev_MaxSite + 1];
    boolean			ForceFail;
    boolean			InX2Mode;
    std::map<int, XS_FX_PatternBurstExecObject> ExecObj;
    
public:
    XS_FX_PatternBurstStruct ();
    ~XS_FX_PatternBurstStruct () {}
    
    void SetExecMode (XS_TS_ExecMode exec_mode)		{ ExecMode = exec_mode; }
    void SetSSid (int32 ssid)				{ SSid = ssid; }
    void ForcePatternFail()				{ ForceFail = TRUE; }
    void X2Mode (boolean x2mode)			{ InX2Mode = x2mode; }

    boolean *GetResults()				{ return Results; }
    const boolean *GetResults() const			{ return Results; }
    void ResetResults();
    
    XS_TS_ExecMode GetExecMode () const			{ return ExecMode; }
    XS_FX_PatternBurstExecObject &GetExecObj(const UTLDigitalSlice &slice)		{ return ExecObj[(int)slice]; }
    void SetUserSites (const UTL::Sites &user_sites)	{ UserSites = user_sites; }
    UTL::Sites& GetUserSites ()				{ return UserSites; }
    void SetSitesValid (boolean sites_valid)		{ SitesValid = sites_valid; }
    boolean AreSitesValid ()				{ return SitesValid; }
    void SetTimeout (const double timeout)		{ Timeout = timeout; }
    double GetTimeout ()				{ return Timeout; }
    void SetWaitMode (const EV_MSDIBURST_WAIT_MODE wait_mode)	{ WaitMode = wait_mode; }
    EV_MSDIBURST_WAIT_MODE GetWaitMode ()		{ return WaitMode; }
    void ResetStoppedFlag ();
    boolean* GetStoppedFlag ()				{ return StoppedFlag; }
    int32 GetSSid () const				{ return SSid; }
    boolean ForcedFail()				{ return ForceFail; }
    boolean X2Mode () const				{ return InX2Mode; }

    boolean TSPatternExecExecute (int BurstID, XS_TS_ExecMode PatExecMode, int DLogCount, EVe_TestPatternsResult *Result, unsigned32 IFail = 0, XS_ExecPhase Phase = XS_EXEC_ALL_PHASES) const;
    boolean TSPatternExecWait (int BurstID, XS_TS_ExecMode PatExecMode, int DLogCount, EVe_TestPatternsResult *Result, XS_ExecPhase Phase = XS_EXEC_PHASE_3) const;
    static void FinishTSExecute ()			{ ev_PatExec_Finish (); };

    boolean ExecPrep();

    int GetCPMDivisor ()				{ return InX2Mode ? 2 : 1; }
    int GetDPMDivisor ()				{ return InX2Mode ? 1 : 1; }
};

class XS_FX_SequenceDataTable 
{
public:
    //Constructor
    XS_FX_SequenceDataTable(XS_FX_PatternExec* parent, unsigned int burstId, unsigned int SingleRowExecution);
    
    //Destructor will cleanup the object
    ~XS_FX_SequenceDataTable();

    XS_SequenceData* GetSeqDataPtr(int sliceID);
    
    //Calculate number of Slices for current Burst and add all slices to seqSlices map
    //void AddSlices();
    
    
    //DebugDump will dump the cache objects.
    void DebugDump(FILE* file, int indent);
    
    //Allow access to UTLBurstExecSupport object for current Burst.
    unsigned int m_burstId;
    
    //m_TransactionCount contains a value that identifies the state of the burst.
    //For every execution request of current Burst this value should be compared with value
    //returned by  UTLBurstExecSupport::GetResolveTransactionCount() and if it changed then
    //the cache should be re-evaluated. The old value of TransactionCount should be replaced by new one.
    //The TransactionCount should be initialized by -1 that will cause evaluation of cache at the very first execution of Burst.
    unsigned int m_TransactionCount;
    
    //m_SingleRowExecution value associated with this Sequence Data of Burst
    unsigned int m_SingleRowExecution;
    
    //map of per slice Sequencers. The key of map is a Segment ID
    //For single time domain there will be only one element in this map
    //For multi time domain this map will contain number of elements = number of domains.
    //***************************************
    //***************************************
    typedef std::map<int, XS_SequenceData *> seqSlices; //key is Slice ID 
    //***************************************
    //***************************************
    seqSlices m_SeqSlicesArray;
    
    EVP_dmsd_ExecSetupStatus_t  GetExecSetupStatus () const { return (EVP_dmsd_ExecSetupStatus_t)ExecSetupStatus; }
    void SetExecSetupStatus (EVP_dmsd_ExecSetupStatus_t bit){ ExecSetupStatus = EVP_dmsd_ExecSetupStatus_t (ExecSetupStatus | bit); }
    void ResetExecSetupStatus (EVP_dmsd_ExecSetupStatus_t bit) { ExecSetupStatus = EVP_dmsd_ExecSetupStatus_t (ExecSetupStatus & ~bit); }

    XS_FX_PatExec_t*  GetExecSetup (const UTLDigitalSlice &digSlice);
    friend class XS_FX_PatternExec;

private:
    XS_FX_PatternExec* m_parent;
    int         ExecSetupStatus;
};

class XS_FX_PatternExec
{
public:
    //constructor
    XS_FX_PatternExec(unsigned int burstId);
    
    //Destructor will cleanup the object
    ~XS_FX_PatternExec();
    
    // Standard operations
    
// Evaluate will recalculate Sequencer for the currently active XS_FX_SequenceDataTable
// if there are changes in burst and/or in modifiers of this burst.
// If there is no change then Evaluate will do nothing.
    bool Evaluate();
    
    // Allocate will request necessary space for Sequencer(s) to be loaded to hardware DPM.
    // If nothing is changed from the last execution of burst then Allocate will do nothing.
    bool Allocate();
    
    // ExecPrep will run Evaluate and Allocate using one function (ExecPrep) call.
    //Besides ExecPrep will load Sequencer(s) to hardware if necessary.
    bool ExecPrep();
    
    //Execute will just initiate the actual execution of burst by Hardware.
    //bool Execute(XS_TS_ExecMode execMode, XS_FX_PatternBurstStruct* burst);
    bool Execute(XS_TS_ExecMode PatExecMode, double timeout, TMResultM& BurstResult, XS_ExecPhase Phase, bool disable_dlog = false);
    bool Execute(XS_TS_ExecMode PatExecMode, XS_FX_PatternBurstStruct &test_pat_info, XS_ExecPhase Phase, bool disable_dlog = false);

    // Write JSRI Label ID(s) to hardware. 
    void SetJSRI();
    
    //--------------------------
    
    bool Load();
    bool LoadKATransitionVector(const UTLDigitalSlice& digSlice);
    bool LoadSequenceTable(XS_SequenceData *pSeqData, const UTLDigitalSlice& digSlice);
    bool LoadExecutionData(XS_SequenceData *pSeqData, const UTLDigitalSlice& digSlice);
    bool ProcessTriggerAndIFail (XS_SequenceData *pSeqData, const UTLDigitalSlice& digSlice);
    void Set_LC_LCR_Flags (boolean LC_Flag, boolean LCR_Flag, const UTLDigitalSlice& digSlice);
    void StuffAdjustedExec (XS_FX_PatternBurstExecObject &exec_obj, const UTLDigitalSlice &digSlice);

    //DebugDump will dump the cache objects.
    void DebugDump(FILE* file, int indent);
    
    bool AreFxPins(UTL::PinML pins);

    
    XS_ExecutionMode GetExecutionMode(const UTLDigitalSlice& digSlice);
    
    int evP_DmsdProcessPattID (int slice, EVP_ExecutionMode mode, int old_pid, int NumVecs, ev_PT_patt_load_phases phase);
    
    XS_FX_SequenceDataTable* GetActiveSequenceDataTable(); // Changed from private to public for unit test coverage

    XS_ExecPolicy GetExecPolicy(int segid) const;
    int GetStopLocation(int segid, const XSStopType stop_type) const;
    int GetStopPid(int segid, const XSStopType stop_type) const;
    bool IsStopKAUsed() const { return StopKAUsed; }
private:
    //Burst ID attached to current PatExec object. This value is assigned at the PatExec creation time and will not change.
    //Every instance of PatExec will have its unique threadId value. 
    unsigned int m_burstId;
    unsigned int m_loaderId; // id for the associated loader
    //Array of all sequence data instances created for current burst.
    //New element will be created/added to this array for every new SingleRowExecution value.
    typedef std::map<int, XS_FX_SequenceDataTable *> SeqDataTable; //key is SingleRowExecution value
    SeqDataTable m_SeqDataTableArray;
    bool ValidFXPins;			// Set to true if there are any valid FX pins in the burst
    bool KAPSupportUsed;		// ID of KAP associated with this Sequence Data of Burst at last execution.
    bool StopKAUsed;			// Is there a pattern using the STOP_KA instruction
    int KAPId;				// Cached KAP pattern id
    EVP_dmsd_ExecStatus_t execStatus;  	// Status
    //-------------
    int16 NumOfRegSendBd;		// Data members for RegSend DVM 32-bit error check
    int16 RegSendBdArr[MAX_CPM_BOARDS];
    int16 NumOfRegCapBd;		// Data members for RegCap DVM 32-bit error check
    int16 RegCapBdArr[MAX_CPM_BOARDS];
    
    XS_PatternLV* GetXS_KAP(const UTLDigitalSlice slice);
    //EVALUATE
    //Evaluate implementation
    bool EvaluateSlices(XS_FX_SequenceDataTable* pSeqDataTable);
    //bool ProcessSequenceTable(XS_FX_SequenceDataTable* pSeqDataTable);    
    bool EvaluateSlice(XS_SequenceData *pSeqData, const UTLDigitalSlice& digSlice);   //ProcessSequenceTable 
    //bool ProcessSequenceTable_OLD(XS_SequenceData *pSeqData, int burstRow, const UTLDigitalSlice& digSlice);    
    //ALLOCATE
    bool AllocateSlices(XS_FX_SequenceDataTable* pSeqDataTable);
    bool AllocateSlice (XS_SequenceData *pSeqData, const UTLDigitalSlice& digSlice);
    //LOAD
    bool LoadSlices(XS_FX_SequenceDataTable* pSeqDataTable);
    bool LoadSlice (XS_SequenceData *seq_data, const UTLDigitalSlice& slice);
    bool CheckKAP(bool need_evaluate);
    void ResolveStop(XS_FX_SequenceDataTable *seq_table, const UTLDigitalSlice& slice);
    //EXECUTE
    bool ExecuteSlices (XS_TS_ExecMode PatExecMode, XS_FX_PatternBurstStruct &test_pat_info, XS_FX_SequenceDataTable* pSeqDataTable);
    bool ExecuteSlice (XS_TS_ExecMode PatExecMode, XS_FX_PatternBurstStruct &test_pat_info, XS_SequenceData *pSeqData, const UTLDigitalSlice& digSlice);
    void UpdateKAP(XS_SequenceData *seq_data, const UTLDigitalSlice& slice);
    // JSRI
    void SetJSRISingle(unsigned int jsriLabelId, std::vector<int> &sites);
    //GetSequenceDataTable() returns corresponding Sequence Data pointer for given SingleRowExecution.
    //If element is not found then new XS_SequenceDataTable will be created , added to SeqDataTable array and its pointer
    //will be returned.  The TransactionCount of newly created object should be initialized by -1 
    //that will cause evaluation of cache for current Sequence Data at the very first execution of Burst using that Sequence Data.
    XS_FX_SequenceDataTable* GetSequenceDataTable(unsigned int SingleRowExecution);
    //The XS_DmsdExecMgr will set this to NULL for all not active Bursts so next time when
    //when non active Burst again become active it will know that the Sequencer(s) should be reloaded
    //to hardware even if Burst and Modifiers didn't change since last execution of this Burst.
    //Also this pointer can be useful (just presumption) to calculate what should be reloaded.
    EVP_dmsd_ExecStatus_t GetExecStatus(){ return execStatus; }
    void SetExecStatus(EVP_dmsd_ExecStatus_t flags){ execStatus = EVP_dmsd_ExecStatus_t (execStatus | flags); }
    void ResetExecStatus (EVP_dmsd_ExecStatus_t bit){ execStatus = EVP_dmsd_ExecStatus_t (execStatus & ~bit); }
    EVP_dmsd_ExecSetupStatus_t  GetExecSetupStatus ();
    void SetExecSetupStatus (EVP_dmsd_ExecSetupStatus_t bit);
    void ResetExecSetupStatus (EVP_dmsd_ExecSetupStatus_t bit);
    XS_FX_PatExec_t*  GetExecSetup (const UTLDigitalSlice& digSlice);
};

//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
// XS_PatternExecMgr
//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

class XS_PatternExecMgr {
public:
    ~XS_PatternExecMgr();

    // returns singleton instance
    static XS_PatternExecMgr * Instance(); 

    // get PatternExec instance for burstId, or create one if necessary
    XS_FX_PatternExec * GetPatternExec(unsigned int burstId);

    XS_FX_PatternExec * GetActivePatternExec() const;
    friend class XS_FX_PatternExec;
private:
    static XS_PatternExecMgr * m_instance;

    typedef std::map<int, XS_FX_PatternExec*> XS_FX_PatternExecArray;
    XS_FX_PatternExecArray m_PatternExecArray;
    std::vector<XS_FX_PatternExec *> ActiveExecs;	// indexed by CCTest segment #

    void SetActiveExec(XS_FX_PatternExec *exec);
    void RemoveExec(int burstId);
    XS_PatternExecMgr();
};

#endif // XS_PATTERN_EXEC_H
