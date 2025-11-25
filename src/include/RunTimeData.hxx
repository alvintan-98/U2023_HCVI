#ifndef RUNTIMEDATA_HXX
#define RUNTIMEDATA_HXX

#if PHASE_EXEC_LIB || PHASE_TM || PHASE_EXEC_TOOLS

/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1990. All rights reserved.

	Module: EVR_RuntimeData.hxx

	Created: Mark Deome 7-16-91

	Purpose: Class definition for the EVR_RuntimeData object that is used to
		store run-time execution infomation for RTLS and RTUS functions.
		The data stored in this class is transient and non-persistant. The
		data is accumalated during run-time execution to be used at a later
		stage by the RTLS and RTUS functions. It is cleared out after execution.

	History:
      1-31-97  -JFA-  Added support for the Column number used by the Test Methods.
      8-02-99  -vas-  Added retrieval of Test Method parameters. (SPR LTXun05797)

 ***************************************************************************/
#ifndef TR_TYPEDEFS
#include <tr_typedefs.h>
#endif

#ifndef SYMTAB_HXX
#include <symtab.hxx>
#endif

#ifndef NEW_FLOW_HXX
#include <NewFlow.hxx>
#endif

#ifndef SUSPEND_STATE_HXX
#include <SuspendState.hxx>
#endif

#include <Multisite.hxx>
#include <EnvisionExternals.hxx>
#include <stage_dependencies.h>
#include <include/ltx_std.h>
#include <array_typedefs.hxx>
#include <EV_DigitalBase.hxx>
#include <EVO_Msd.hxx>
#include <Segments.hxx>
#include <PatSetup.hxx>

#ifndef TESTER_CONFIG_H
#include <tester_config.h>
#endif

/* ***************************************************************************** */
#define EVr_RT_MAX_DIGITALS 256				/* maximum amount of pattern sequences in one test */
#define EVr_MAX_FLOW_STACK 256
#define EVr_INIT_ALL_SECTION_INFO -2
#define EVr_INIT_PARTIAL_SECTION_INFO -3

class EVO_Axis;
class EVO_SyncReference;
class UTL_FunctionCall;
class UUT_Block;

typedef void (*GenericFunctionCallback)();

class EVR_RuntimeData: public BaseSharedObject {
  public:
    enum HWMS_FlagTypes {
        HWMS_Flag_All = -1,
        HWMS_Flag1 = 0,
        HWMS_Flag2,
        HWMS_Flag3,
        HWMS_FlagCont,
        HWMS_FlagJsri,
        HWMS_Flag_Max
    };
  private:
    /// START UTL: This section contains only UTL specific code
    // this function will be executed at Flow::Walk( EVg_GENERIC_FUNCTION )
    GenericFunctionCallback ActiveGenericFunction;

    UTL_FunctionCall  *functionCall; // active FunctionCall object
    UUT_Block         *testBlock;    // active UUT_Block object

    EVO_Axis          *shmooAxis;    // active Shmoo axis in bypin mode
    /// END UTL

    EVO_FlowNode *flownode;                             /* active flow node using the NewFlow object */
    int NumPatSetups;					/* amount of pattern active PatSetups */
    EV_DigitalBase *digitals[EVr_RT_MAX_DIGITALS];	/* compressed array of active pattern sequences, MSDs, and PatSetups */
    int NumStops;					/* summed total of Stops */
    EV_DigitalBase *LastDigitalArray[EVr_RT_MAX_DIGITALS];     	/* last digital to be executed (indexed by Section Index, for CCTEST, else uses index 0) */
    bool ForceTimingReload;    /* last digital array wil be updated at the end  of test if it is true */

    EV_DigitalBase *DelayedOnExitObj;
    ev_SiteInfo DelayedOnExitSites;

    ev_SiteNumber ActiveSite; /* this field is used exclusively during the
			      execution of a single site test method within a
			      multisite test program. See EVO_Test::Execute for
			      more details. The consumers are within Mid.cxx */
    EVO_SuspendState *suspend; 	/* active suspend state object */
    ev_PackedSiteInfo suspended_sites;   // sites suspended with suspend objects
    ev_PackedSiteInfo allSuspendedSites; // sites suppended with or without suspend objects
    ev_ObjectDataTransport *trans_ptr;

    EVO_SyncReference *SyncRefArray[EVr_RT_MAX_DIGITALS];       /* array of active SyncReference */
    ev_SiteInfo RegisteredSyncRefSiteInfo[EVr_RT_MAX_DIGITALS]; // This site info is updated together with SyncRefArray.

    enum AxisArraySize { DEP_AXIS = 30, INDEP_AXIS = 31, MAX_AXES = 32 };
    EVO_Axis *axes[MAX_AXES]; 		/* array of active axis objects */
    int numAxes;
    BaseSymbol *VarianceObj;		/* S/B Plot, Margin, Search if it's characterization */
    int AxisTestResult;
    int ActiveAxis;			/* Which Axis is firing their PostProcess expressions */
    int AxisEvent;			/* Phase of variance execution */
    int MCharOutput;			/* Flag to tell Char and Margin to inhibit their output */
    int FlowExecStack[EVr_MAX_FLOW_STACK];		/* what type of sub flow is presently being executed */
    int NDiagLoops;
    evR_DiagLoopDef DiagLoops[32];
    int ActiveSection;
    int ActiveSectionTest;
    int ActivePhase;
    int NumSectionPatSetups[EVr_RT_MAX_DIGITALS]; /* amount of active PatSetups for (ActiveSection >= 0), indexed by ActiveSection */
    int DigitalIndex[EVr_RT_MAX_DIGITALS];	/* index into digitals for given section (ActiveSection >= 0), indexed by ActiveSection */

    int TestMethodColumn[EVr_RT_MAX_DIGITALS];	/* Column number for PerColumn Test Method for given section, indexed by ActiveSection */
    int ActiveExecEntryIndex[EVr_RT_MAX_DIGITALS];	/* Active exec entry index under Concurent Test for given section, indexed by ActiveSection */
    int NumSectionStops[EVr_RT_MAX_DIGITALS];	/* summed total of Stops for (ActiveSection >= 0), indexed by ActiveSection */		

    unsigned8 CurrentExecMode[EVr_RT_MAX_DIGITALS][ev_MaxSegment + 1];   /* Current status of Exec Mode (enum EVP_ExecutionMode) */
    int KAModeRunCache[EVr_RT_MAX_DIGITALS];    /* Status of Keep Alive Mode Cache running (No = 0, Yes = 1) */
    int BPChangeCache[EVr_RT_MAX_DIGITALS];     /* Base Period Change Cache Status (No = 0, Yes = 1) */
    int HWMS_FlagDiff[HWMS_Flag_Max][EVr_RT_MAX_DIGITALS];  // Flag is set differently on all sites in a hardware multi-site context

    int ConnectedSyncRefLoaderId[EVr_RT_MAX_DIGITALS]; // Burst loader ID passed to UTL_DIGITAL::ConnectSyncRefs 

    // Private methods
    boolean HasValidLastDigital () const;
    ev_digital_base_change_enum GetLastDigitalChangeEnum () const;
    int GetTestMethodColumn () const;	// Use GetTMColumn (), as it was here before

    int LastSpecCxt;
    int LastLowSpeedSpecCxt;

    int TestDomainId;

    // Flag to determine if the test is running, more precisly if we
    // are in between StartOfTest and EndOfTest.
    bool TestInExecution;

    // HSIO SyncLine connection cache per SD
    int HSIO_SD_SyncLine[EV_HSIO_MAX_SD_NUM]; // 0 = invalid, 1..8 = valid sync line

    unsigned int LastBurstCycleCount[ev_MaxSite+1]; 

    // used by concurrent test feature
    bool MeasureWaitTime; // should wait time be measured
    double WaitTime; // The time elasped while CPU waits for something to complete.

  public:
    EVR_RuntimeData();
    ~EVR_RuntimeData();
    EVR_RuntimeData(const EVR_RuntimeData&);
    EVR_RuntimeData& operator=(EVR_RuntimeData&);
    void Zap(boolean init_as_constructor = FALSE);	/* clear out data structure */

    /// START UTL: This section contains only UTL specific code
    void RegisterGenericFunction( GenericFunctionCallback f_ptr ) { ActiveGenericFunction = f_ptr; }
    GenericFunctionCallback GetGenericFunction() { return ActiveGenericFunction; }

    // Register/UnRegister/Get active FunctionCall object
    void RegisterFunctionCall( UTL_FunctionCall *f_ptr ) { functionCall = f_ptr; }
    void UnRegisterFunctionCall( ) { functionCall = NULL; }
    UTL_FunctionCall *GetActiveFunctionCall() const { return functionCall; }
    
    // Register/UnRegister/Get active TestBlock object
    void RegisterTestBlock( UUT_Block *f_ptr ) { testBlock = f_ptr; }
    void UnRegisterTestBlock( ) { testBlock = NULL; }
    UUT_Block *GetActiveTestBlock() const { return testBlock; }

    void      RegisterShmooAxis(EVO_Axis *axis) { shmooAxis = axis; }
    void      UnRegisterShmooAxis()             { shmooAxis = 0; }
    EVO_Axis *GetActiveShmooAxis() const        { return shmooAxis; }
    /// END UTL 

    void StartOfTest();				/* Beginning of test, reset object to clean state */

    void RegisterFlowNode (EVO_FlowNode *fn);
    EVO_FlowNode *GetEVOFlowNode() const	{ return flownode; }    
    
    void SetLastSpecCxt(int scxt)	{ LastSpecCxt = scxt; }
    int GetLastSpecCxt() const		{ return LastSpecCxt; }

    int GetNumPatSetups(int section = -1) const;
    void RegisterPatSetup(EVO_PatSetup *pat_setup);
    void UnregisterPatSetup(EVO_PatSetup *pat_setup);
    EVO_PatSetup *GetPatSetup(int which) const;

    void RegisterSuspendState(EVO_SuspendState* ss);
    EVO_SuspendState* GetSuspendState() const	{ return suspend; }
    
    void RegisterTransportObject(ev_ObjectDataTransport* ptr);
    ev_ObjectDataTransport* GetTransportObject() const	{ return trans_ptr; }

    // Register syncref pointer as well as the active site info
    void RegisterSyncRef (const EVO_SyncReference *srPtr);
    void UnregisterSyncRef (const EVO_SyncReference *srPtr);
    EVO_SyncReference *GetSyncRef () const;
    // Compare the active syncref pointer as well as the active site info
    bool CheckSyncRefContext (const EVO_SyncReference *) const;

    EV_DigitalBase *GetDelayedOnExitObj() const { return DelayedOnExitObj; }

    // LTXun20396 - new stuff for users of the axis post process expr
    void RegisterAxis(EVO_Axis *ax);
    void UnregisterAxis(EVO_Axis *ax);
    int GetNumAxes() const { return numAxes; }
    EVO_Axis* GetAxis(int which) { return (which < numAxes) ? axes[which] : NULL; }
    EVO_Axis* GetDepAxis ()		 { return axes[DEP_AXIS]; }
    EVO_Axis* GetIndepAxis ()		 { return axes[INDEP_AXIS]; }
    void RegisterVarianceObject(BaseSymbol *var) { VarianceObj = var; }
    void UnregisterVariancePointObject() { VarianceObj = NULL; }
    BaseSymbol* GetVariancePointObject() { return VarianceObj; }
    void SetVariancePointResult(int res) { AxisTestResult = res; }
    int GetVariancePointResult() const 	 { return AxisTestResult; }

    void CharStartEvent (BaseSymbol *Obj, EVO_Axis *DepAxis, EVO_Axis *IndepAxis);
    void CharEndEvent (EVO_Axis *DepAxis, EVO_Axis *IndepAxis);
    void SetActiveAxis (EVO_Axis *axis);
    int GetActiveAxis () const		 { return ActiveAxis; }
    void SetCharEvent (int event)	 { AxisEvent = event; }
    int GetCharEvent ()	 		 { return AxisEvent; }

    void SetNumStops(int nstops);
    int GetNumStops();

    void IncMaskCharOutput ()		{ MCharOutput++; }
    void DecMaskCharOutput ()		{ if (MCharOutput > 0) MCharOutput--; };
    int CharOutputMasked () const	{ return MCharOutput; }
			/* Support for TMs */
    
    boolean	VerifyPinGroup (const EV_Pgid &pgid);

    const char *GetTestName ();
    const int   GetTMColumn ();

    EV_Mcl *GetDigitalMcl () const;
    EV_Mcl *GetColumnSetupMcl () const;
    void ExecuteColumnSetup (int column, BaseSymbol *obj);
    void ExecuteBlockSetup (int index, BasePtrArray &objs, bool exit = false);
    
    void SetLastPatSetup (EVO_PatSetup *pat_setup, bool force_timing_reload = false); // Passing NULL, clears the LastDigitalArray

    EVO_PatSetup *GetLastPatSetup () const;

    ev_SiteNumber GetActiveSite() const { return ActiveSite; }
    void SetActiveSite(ev_SiteNumber site) { ActiveSite = site; }

    ev_PackedSiteInfo &GetSuspendedSites () { return suspended_sites; }
    ev_PackedSiteInfo &GetAllSuspendedSites() { return allSuspendedSites; }
    void ExecPinSetup(WORD num_pins, WORD* pin_list, WORD* proc_list);
    void ExecPinSetup (const EV_Pgid &, boolean DoConnect = TRUE);

    void ReportFlowExec (evo_flow_entry_point entry = EVOF_NOT_ENTRY_POINT);

    void ReportDiagLoops(evR_DiagLoopDef *defs, int num);

    boolean ExecuteDiagLoop(int which);
    void DiagBreakpoint(const char *str, const evR_DiagLoopDef *defs = NULL, int ndefs = 0);

    void SetActiveSection (int sec);
    int GetActiveSection () const;

    void SetActiveSectionTest(int test) { ActiveSectionTest = test; }
    int GetActiveSectionTest() const    { return ActiveSectionTest; }

    void SetActivePhase (int phase);

    void SetTestMethodColumn (int column);

    void SetActiveExecEntryIndex (int exec_index);
    int GetActiveExecEntryIndex () const;

    boolean HasLastDigitalId (int id) const;

    bool IsCTestTriggerValid (evST_trigger_t trig_type, boolean display_error, const char *forced_resource_name) const;

    void SetCurrentExecMode(EVP_ExecutionMode execmode, int segment_index = 0);
    EVP_ExecutionMode GetCurrentExecMode(int segment_index = 0) const;
    void SetKAModeRunCache(int kamode);
    int  GetKAModeRunCache() const;
    void SetBPChangeCache(int changed);
    int  GetBPChangeCache() const;

    // Methods to handle the RegSend/Cap run-time check
    void  SetRegSendEnable      (intptr_t RegSendHandle, int16 NumBds, int16 *RegSendBdArr, bool *RegSendBitMode);
    void  ClearRegSendEnable    (intptr_t RegSendHandle, int16 NumBds, int16 *RegSendBdArr);
    void  ClearAllRegSendEnable ();
    void  SetRegCapEnable       (intptr_t RegCapHandle,  int16 NumBds, int16 *RegCapBdArr,  bool *RegCapBitMode);
    void  ClearRegCapEnable     (intptr_t RegCapHandle,  int16 NumBds, int16 *RegCapBdArr);
    void  ClearAllRegCapEnable  ();

    // Access methods for TestDomainId cache
    void SetTestDomainId (int test_domain_id);
    int GetTestDomainId () const;

    // Access methods for HWMS flags that track whether all sites carry the same value in a Multisite context
    void SetHWMS_FlagDiff (HWMS_FlagTypes flag, int different);

    // Access method for TestInExecution
    void SetTestInExecution( bool value ) { TestInExecution = value; }
    bool GetTestInExecution() const { return TestInExecution; }



    // Access methods for last burst cycle count
    void SetLastBurstCycleCount(ev_SiteNumber site, unsigned int count);
    unsigned int GetLastBurstCycleCount(ev_SiteNumber site) const;

    // Access methods for wait time
    void EnableMeasureWaitTime(bool enabled);
    bool IsMeasureWaitTimeEnabled() const;
    void AddWaitTime(double time);
    // GetWaitTime() returns accumulated "Wait Time" when "Measure Wait Time" is enabled; It returns 0 otherwise
    double GetWaitTime() const; 
    void ResetWaitTime(); // reset "Wait Time" to 0

    // Access methods for connected SyncRef Burst loader ID
    void SetConnectedSyncRefLoaderId(int);
    int GetConnectedSyncRefLoaderId() const;
};

extern EVR_RuntimeData ev_RunTime;			// global pointer

/* ***************************************************************************** */

class EVR_NestLevel {
    public:
	EVR_NestLevel ();
	~EVR_NestLevel ();

	operator double() const;
    	operator float() const;
    	operator int() const;
	int operator= (int);
    	boolean operator==(int) const;
    	boolean operator!=(int) const;
    	boolean operator>(int) const;
    	boolean operator<(int) const;
    	boolean operator>=(int) const;
    	boolean operator<=(int) const;
    	int operator+(int) const;
    	int operator-(int) const;
    	int operator*(int) const;
    	int operator+=(int);
    	int operator-=(int);
    	int operator*=(int);
    	int operator++();
    	int operator--();
    	int operator++(int);
    	int operator--(int);
    private:
	int nlevel;

	void NTP () const;		/* Notify Test Program */
};
inline EVR_NestLevel::operator double() const		{ return (double) nlevel; };
inline EVR_NestLevel::operator float() const		{ return (float) nlevel; };
inline EVR_NestLevel::operator int() const		{ return nlevel; };
inline boolean EVR_NestLevel::operator==(int xx) const	{ return boolean (nlevel == xx); };
inline boolean EVR_NestLevel::operator!=(int xx) const	{ return boolean (nlevel != xx); };
inline boolean EVR_NestLevel::operator>(int xx) const	{ return boolean (nlevel > xx); };
inline boolean EVR_NestLevel::operator<(int xx) const	{ return boolean (nlevel < xx); };
inline boolean EVR_NestLevel::operator>=(int xx) const	{ return boolean (nlevel >= xx); };
inline boolean EVR_NestLevel::operator<=(int xx) const	{ return boolean (nlevel <= xx); };
inline int EVR_NestLevel::operator+(int xx) const	{ return nlevel + xx; };
inline int EVR_NestLevel::operator-(int xx) const	{ return nlevel - xx; };
inline int EVR_NestLevel::operator*(int xx) const	{ return nlevel * xx; };

extern EVR_NestLevel evR_nest_level;

/* ***************************************************************************** */
class EVR_DebuggerNestLevel {
    public:
	EVR_DebuggerNestLevel ();
	~EVR_DebuggerNestLevel ();

	operator double() const;
    	operator float() const;
    	operator int() const;
	int operator= (int);
    	boolean operator==(int) const;
    	boolean operator!=(int) const;
    	boolean operator>(int) const;
    	boolean operator<(int) const;
    	boolean operator>=(int) const;
    	boolean operator<=(int) const;
    	int operator+(int) const;
    	int operator-(int) const;
    	int operator*(int) const;
    	int operator+=(int);
    	int operator-=(int);
    	int operator*=(int);
    	int operator++();
    	int operator--();
    	int operator++(int);
    	int operator--(int);
    private:
	int nlevel;
	VIntArray CachedTPState;    /* stores the corresponding EV_CURTP State  for each level. */
	void NTP () const;       /* Notify Test Program */
};
inline EVR_DebuggerNestLevel::operator double() const		{ return (double) nlevel; };
inline EVR_DebuggerNestLevel::operator float() const		{ return (float) nlevel; };
inline EVR_DebuggerNestLevel::operator int() const		{ return nlevel; };
inline boolean EVR_DebuggerNestLevel::operator==(int xx) const	{ return boolean (nlevel == xx); };
inline boolean EVR_DebuggerNestLevel::operator!=(int xx) const	{ return boolean (nlevel != xx); };
inline boolean EVR_DebuggerNestLevel::operator>(int xx) const	{ return boolean (nlevel > xx); };
inline boolean EVR_DebuggerNestLevel::operator<(int xx) const	{ return boolean (nlevel < xx); };
inline boolean EVR_DebuggerNestLevel::operator>=(int xx) const	{ return boolean (nlevel >= xx); };
inline boolean EVR_DebuggerNestLevel::operator<=(int xx) const	{ return boolean (nlevel <= xx); };
inline int EVR_DebuggerNestLevel::operator+(int xx) const	{ return nlevel + xx; };
inline int EVR_DebuggerNestLevel::operator-(int xx) const	{ return nlevel - xx; };
inline int EVR_DebuggerNestLevel::operator*(int xx) const	{ return nlevel * xx; };

extern EVR_DebuggerNestLevel evR_debugger_nest_level;
/* ***************************************************************************** */

class ev_TM_LocalContext {
private:
public:
    int Column;

    ev_TM_LocalContext ();
    ~ev_TM_LocalContext ();
};

ev_TM_LocalContext *EVt_TM_LocalContext ();

#endif			/* #if PHASE_EXEC_LIB || PHASE_TM || PHASE_EXEC_TOOLS */
#endif			/* #ifndef RUNTIMEDATA_HXX */
