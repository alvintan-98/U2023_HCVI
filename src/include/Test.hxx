//
// Copyright (C) Trillium A Division of LTX 1996
//               ALL RIGHTS RESERVED
//
// Author: Michael D. Carney
// Module: Test.hxx
// Created: 
// Description:
//
// History:
//     added ClearPortPtr, ClearPortActionPtr methods 2-19-93 VG
//     8/13/95 -mpb- Added new ev_FocusTiming prototype for DS.


#if (!defined TEST_HXX)
#define TEST_HXX

#include <Mid.hxx>
#include <TMMid.hxx>
#include <TMMid_internal.hxx>
#include <expr.hxx>
#include <symtab.hxx>
#include <MasterCellList.hxx>
#include <Multisite.hxx>
#include <Calibration.hxx>
#include <StatusData.hxx>
#include <evc_RunTime.hxx>
#include <mtplib/mtp_endian.hxx>
#include <byteswap.h>
#include <ObjectArray.hxx>

#include <cstring>

// See #include at the bottom

class EVO_SharedFlowNode;

#define EVT_IS_ETEST(OT)   ((OT) == EV_ETEST)
#define EVT_IS_CTEST(OT)   ((OT) == EV_CTEST)
#define EVT_IS_UTEST(OT)   ((OT) == EV_UTEST)
#define EVT_IS_TEST(OT)    (EVT_IS_ETEST(OT) || EVT_IS_CTEST(OT)|| EVT_IS_UTEST(OT) )

#define EVT_OBJ_IS_ETEST(OBJ)   EVT_IS_ETEST((OBJ)->GetType())
#define EVT_OBJ_IS_CTEST(OBJ)   EVT_IS_CTEST((OBJ)->GetType())
#define EVT_OBJ_IS_UTEST(OBJ)   EVT_IS_UTEST((OBJ)->GetType())
#define EVT_OBJ_IS_TEST(OBJ)    EVT_IS_TEST((OBJ)->GetType())

#define EVT_RESULT_EXPR "Result"
#define EVT_RESULT_DEFAULT_TYPE "tm_rslt:"
#define EVT_RESULT_DEFAULT_VALUE "tm_rslt:NO_TEST"
#define EVT_RESULT_DEFAULT_STRING_VALUE "FALSE"

#define EVT_GLOBAL_RESULT_EXPR "GlobalResult"

#define EVT_PORT_EXPR "Port"
#define EVT_PORT_ACTION "PortAction"
#define EVT_PORT_STAT "PortStat"

#define EVT_EXEC_RESULT "ExecResult"
#define EVT_TEST_EXECUTE_SITE_SERIAL_NAME "ExecuteSitesSerially"
#define EVT_TEST_RESULT_NAME "Result"
#define EVT_TEST_ENABLE_NAME "Enable"
#define EVT_TEST_CONTINUE_ON_FAIL_NAME "ContinueOnFail"

#define EVT_EXEC_ALL_BLOCKS -1

// This class is used for comunication between FlowTool and Ev_exec for
// different type of validations to make.
class ProgramValidateTransport : public ev_ObjectDataTransport {
public:
    EVC_ProgramValidation validate;
    EVC_HeaderType        header_type;
    EVC_AbortMode         abort_mode;
    boolean               result;
    boolean               abort;
    BasePtrArray          objects;
    IntArray              validation_types;

    ProgramValidateTransport(BaseSymbol *symbol);

    ~ProgramValidateTransport() { objects.Zap(); validation_types.Zap(); };

    boolean AlreadyProcessed(EVC_ProgramValidation validation, BaseSymbol *symbol) {
	boolean return_value = FALSE;
	int num_objects = objects.LargestDefined() + 1;
	for (int i = 0; i < num_objects; i++) {
	    if ((validation_types[i] == validation) && ( symbol != NULL ) && (objects[i] == *symbol)) {
  		return_value = TRUE;
		break;
	    }
	}
	return return_value;
    }
    void AddObject(EVC_ProgramValidation validation, BaseSymbol *symbol);
};

class TimingValidateTransport : public ev_ObjectDataTransport {
  public:
	int mode;
	EVC_HeaderType header_type;// PAR - should be EVW_TValOutputMode, but I don't want to include
                                   // that header file in this one.
	boolean result;

	TimingValidateTransport(BaseSymbol *symbol = NULL) :
		ev_ObjectDataTransport(EV_PAT_SEQ, symbol, CA_TimingValidate) { };
        TimingValidateTransport(ev_type type, BaseSymbol *symbol) :
                ev_ObjectDataTransport(type, symbol, CA_TimingValidate) { };
	~TimingValidateTransport() { };
};


class GetCompileInfoTransport : public ev_ObjectDataTransport {
  public:
	EV_Pgid pgid;
	boolean gmap;
	boolean result;

	GetCompileInfoTransport(BaseSymbol *symbol = NULL) :
		ev_ObjectDataTransport(EV_PAT_SEQ, symbol, CA_GetCompileInfo), pgid (), gmap(FALSE), result(TRUE) { };
	GetCompileInfoTransport(ev_type type, BaseSymbol *symbol) :
		ev_ObjectDataTransport(type, symbol, CA_GetCompileInfo), pgid (), gmap(FALSE), result(TRUE) { };
	~GetCompileInfoTransport() { };
};

enum evt_loop_depth
{
    EVT_LOOP_INSIDE = 400,
    EVT_LOOP_MIDDLE,
    EVT_LOOP_OUTSIDE
};


enum evt_object_type
{
    EVT_ON_ENTRY = 500,
    EVT_ON_EXIT,
    EVT_MASK
};
extern const char* getEVTObjectTypeStr( evt_object_type the_type );

enum evG_flow_walk_t
{
	EVg_LOAD_PATTERN,
	EVg_EVALUATE_PATTERN,	  // Flow walk for evaluation of Pattern's in a Thread
	EVg_ALLOCATE_PATTERN,	  // Flow walk for allocation of Pattern's to tester memory (called after Evaluate flow-walk)
	EVg_EVALUATE_PATTERN_EXEC,// Flow walk for evaluation and allocation of PatternExec AutoGen patterns
	EVg_GENERATE_WAVEFORM,	  // Flow walk started by EVO_PSeq::Execute to start waveform compile for all pattern sequences.
	EVg_PATTERN_RESYNC,	  // Used to convey stale patterns to stale pattern sequences.
	EVg_PATTERN_CLEAR,
	EVg_ON_LOAD_EXEC,
	EVg_TS_WF_RESOLVE_STAGE1,  // Place holder actions for tester specific flow walks. These are nexted flow walks within
	EVg_TS_WF_RESOLVE_STAGE2,  // the EVg_GENERATE_WAVEFORM walk. See DNT_WFCompiler.cxx ExecPrep__vtl () for an example.
	EVg_CHANGE_PATTERN_RELOAD, // Flow walk for marking/unmarking all patterns for reloading, initiated from OperatorTool.
	EVg_GET_PATTERN_RELOAD,    // Flow walk for getting all patterns cumulative reloaing status, initiated from OperatorTool.
	EVg_PROGRAM_VALIDATION,    // Flow walk for different types of Program level validation
				   // (e.g., Timing, Levels, Expression, PinType, Levels duplication and Waveform duplication)
	EVg_ON_LOAD_MAKE_READY_TM, // Flow walk for making Test Method ready for excution after OnLoad.
	EVg_GENERATE_CAL_DATABASE, // Flow walk for generating Calibration database per pin/per flow node
	EVg_GENERIC_WALK,	   // Flow walk for general purpose. EV_CURTP -> GenericWalkSetup (...) would have set the flow walk service
	EVg_GENERIC_FUNCTION,	   // Flow walk for general purpose. EV_CURTP -> GenericWalkSetup (...) would have set the flow walk service
                                   // function to be executed is registered in
                                   // the runtime data
	EVg_LICENSE_VALIDATE,	   // Flow walk to validate usage against Price Performance license.
        EVg_TESTER_RESOURCE_REPORT,// Flow walk to gather pattern data and generate Tester Resource Report
    EVg_SUBMIT_PWT_OBJECTS,     // Flow walk to submit flow nodes for PWT Resolve
	EVg_MAX_WALK_INDEX
};


enum ev_test_status_t {
    EVT_TestClean        = 0x00,
    EVT_SegmentOutofDate = 0x01,
    EVT_AllDirty         = (EVT_SegmentOutofDate)
};

struct ev_BlockExecInfo {
    int BlockIndex;
    int PhaseNumber;
    boolean FirstBlock;
    boolean LastBlock;
    boolean LastPhase;
    boolean ForceReset;
    
    void Reset();

    bool FirstPhase() const { return (PhaseNumber == 0  ||  PhaseNumber == 1); }
};

enum PSeqWhatChanged {
    PSEQ_PINS_CHANGED,
    PSEQ_ZIPPER_ROW_CHANGED,    // WFTable or Period has changed
    PSEQ_ZIPPER_TABLE_CHANGED,  // Zipper row has been added or deleted
    PSEQ_INSTR_TABLE_CHANGED,   // instr row is added or deleted
    PSEQ_SYNCREF_TABLE_CHANGED, // sync row is added or deleted
    PSEQ_TIMESET_ROW_CHANGED,   // timeset row value changed
    PSEQ_INSTR_ROW_CHANGED,     // instr row value changed
    PSEQ_SYNCREF_ROW_CHANGED    // sync row value changed
};

enum PSetupWhatChanged {
    PSETUP_TIMESET_TABLE_CHANGED, // timeset row is added or deleted
    PSETUP_INSTR_TABLE_CHANGED,   // instr row is added or deleted
    PSETUP_SYNCREF_TABLE_CHANGED, // sync row is added or deleted
    PSETUP_TIMESET_ROW_CHANGED,   // timeset row value changed
    PSETUP_INSTR_ROW_CHANGED,     // instr row value changed
    PSETUP_SYNCREF_ROW_CHANGED    // sync row value changed
};

enum TableChangeType { RowAdded, RowInserted, RowRemoved };

enum evTestSetupContext {
    EVT_SETUP_NORMAL                    = 0x00,
    EVT_SETUP_SECTION_VALID             = 0x01,
    EVT_SETUP_SKIP_DIGITAL_BASE         = 0x02,
    EVT_SETUP_EXECUTE_DIGITAL_BASE_ONLY = 0x04,
    EVT_SETUP_ONLY_IF_DIRTY             = 0x08
};

class UTLBreakpointSet; // forward declaration
struct UTL_BreakpointListEntry; // forward declaration
typedef std::list<UTL_BreakpointListEntry> UTL_BreakpointList; // forward declaration

class EVO_Test
  : public BaseSymbol
{
  public:
    enum UIEvent { SETUP_OBJ_CHANGED = 1000,
                   LOCAL_TEST_MADE, LOCAL_BLOCK_MADE, LOCAL_PORTDEF_MADE };

    void Test(); // used for regression test only!  

    static boolean IsBitSet (unsigned32 status_word, unsigned32 bit)
        { return boolean((status_word & bit) != 0); }
    // defined here so anyone (subclasses, other classes) can use it

    static void SetExprAttributes (Expr &expr,
                                   ExprFundementalType type,
                                   const char *unit = NULL,
                                   boolean isinput = (boolean)TRUE);
    // defined here so anyone (subclasses, other classes) can use it

    static boolean IsTmRslt (ExprPtr ptr) { return IsTmRslt(ptr.dref()); }
    static boolean IsTmRslt (Expr *expr);

    // defined here so anyone (subclasses, other classes) can use it

    static boolean IsSimulator()
        {
            // cache the check once (faster)
            static int sim = -1;
            if (sim < 0)
            {
                // this seems to be the only legitimate way to determine if
                // the tester as a whole (not individual components)
                // is simulated
                const char *ptr = strrchr(EV_NS(tr_sp->tester_name), '_');
                sim = ptr ? (strcmp(ptr, "_sim") == 0) : FALSE;
            }

            return (boolean)sim;
        }
    // defined here so anyone (subclasses, other classes) can use it
                
    EVO_Test* Clone() { SetVPtr(); return Clone__vtl(); }
    EVO_Test* Clone(const EVO_SharedFlowNode *parent) { SetVPtr(); return Clone__vtl(parent); }

    BaseSharedObject *GetActiveFlowNode()  { return ActiveFlowNode; }
    void SetActiveFlowNode (BaseSharedObject *fn) { ActiveFlowNode = fn; }

    int GetNumOfSetupObjects (evt_object_type);

    // returns TRUE if this is the first digital object in list.
    // returns FALSE if already a digital object in list.
    boolean CheckForDigitalObject (evt_object_type otype, ev_type current_type, const char * current_name, int where);

    // SPR 95700 2/3/2004 MEM
    // Insert an null object into the array
    boolean InsertSetupObject(evt_object_type otype, int which);
    // if element[which] is null, it squeezes the array thereby removing
    // the empty space
    boolean SqueezeSetupObject(evt_object_type type, int which);
    
    // Returns a list of ev_types that are valid for the given setup type
    // The list is terminated with EV_NOTHING
    const ev_type* GetSetupObjectTypes(evt_object_type) const;

    bool IsValidSetupObjectType(evt_object_type, ev_type) const;
    boolean PutSetupObject (evt_object_type, const char *name, ev_type, int which);
    boolean PutSetupObject (evt_object_type, BaseSymbol*, int which);
    boolean DelSetupObject (evt_object_type, int which);
    const char *GetSetupObjectName (evt_object_type, int which);
    BaseSymbol *GetSetupObject (evt_object_type, int which);
    bool MoveUpSetupObject  (evt_object_type, int startIdx, int num);
    bool MoveDownSetupObject(evt_object_type, int startIdx, int num);
  
    int ExecMasks(boolean section = FALSE);
    // Sets up specific values for spec sheet parameters by executing the Mask
    // objects in the entry area of the test. Returns number of Mask objects
    // executed.

    int GetSpecCxt(int modifier = 0) const;
    // Will return a unique number for every combination of Spec, Mask, and Category.

    void SetForcePatternReload (boolean reload_flag);
    EVP_OverrideMode GetForcePatternReload();
    // Walk entry/exit objects, and for each pattern sequence, call
    // similar function.

    void SetEntryPoint (evm_BaseTestMethod::TMFunction entrypoint);
    evm_BaseTestMethod::TMFunction GetEntryPoint() { return EntryPoint; }

    Expr *GetResultPtr() { return Result.dref(); }
    const char* GetResultStr();

    int PortLargestDefined() { return PortExpr.LargestDefined(); }
    int GetNumOfPortExprs() { return PortExpr.GetLen(); }
    Expr *AllocPort (int which, bool makeAllLocal = true);
    Expr *GetPortPtr (int which);
    void ClearPortPtr (int which);        // added 2-19-93 VG

    int GetNumOfPortActions() { return PortAction.GetLen(); }
    Expr *AllocPortAction (int which, bool makeAllLocal = true);
    Expr *GetPortActionPtr (int which);
    void ClearPortActionPtr (int which);  // added 2-19-93 VG

    int GetPortStat (int port, ev_SiteNumber site = 1);

    int GetExitedPort (ev_SiteNumber) const;

    void UpdateExitedPorts();
    // updates exit port information for all sites

    boolean GetLoopNotify() { return LoopNotify; }
    void DoLoopNotify();

    EV_Mcl &GetEntryMcl() { return EntryMcl; } 
    EV_Mcl &GetExitMcl() { return ExitMcl; }
    // returns this objects master cell list. used mostly for maintaining the
    // graph of master cell lists. 

    int SetTestCount (int count = -1);
    int GetTestCount() { return TestCount; }
    // returns how many times this test object has been executed since the
    // beginning of the current session.

    boolean ResyncToMid (BaseSymbol *new_mid, boolean &report_errors);
    // Used when the mid that this test object references mid changes in some
    // way. This needs to store away all of the data from the old version of
    // the mid that exist in this object (the argument names, status flags,
    // types, values, return type and value, titles, etc. ), and then match
    // them to the mid's new data. Note that if an argument no longer exists
    // in the new mid, it will be deleted from the test, and a warning given
    // to the user. If arguments change order or type in the new mid, they
    // will be dealt with properly. 


    const char *GetTitle (int which) const
        { SetVPtr(); return GetTitle__vtl(which); }

    const char *GetColTitle (int which) { return GetTitle(which); }
    // Moved from EVO_OldTest because it is somewhat general.
    // It probably should be discontinued later in favor of GetTitle()

    void SetTestDomainId (int test_domain_id);	// Sets the Virtual Test Domain Id expression
    int GetTestDomainId () const;		// Gets the Virtual Test Domain Id
    void SetTestAbortPattern (int abort);	// Sets the Test Abort Pattern expression
    int GetTestAbortPattern () const;		// Gets the Test Abort Pattern value
    void SetSectionDomainId (int32 section_id);	// Sets the Virtual Section Domain Id
    int GetSectionDomainId () const;		// Gets the Virtual Section Domain Id
    void SetProgramSectionId (int id);		// Sets the Test Program Section Id
    int GetProgramSectionId () const;		// Gets the Test Program Section Id

    ev_test_status_t GetTestStatus () const;
    void SetTestStatus (ev_test_status_t stat);
    void ResetTestStatus (ev_test_status_t stat);
    boolean IsTestStatusSet (ev_test_status_t stat) const;

    //
    // Methods that support Concurrent Test
    //
    int NumBlocks() const { SetVPtr(); return NumBlocks__vtl(); }
    int NumPhases(int whichBlock) const 
      { SetVPtr(); return NumPhases__vtl(whichBlock); }
  
    int FindBlock(const char *nm) const;

    const char* GetBlockResultStr(int which, ev_ExprDisplayMode dm = Expr::GetDisplayMode())
    { SetVPtr(); return GetBlockResultStr__vtl(which, dm); }
    Expr *GetBlockResult(int which) const { SetVPtr(); return GetBlockResult__vtl(which); }

    // returns true if the given block is enabled for any site
    bool IsBlockEnabled(int which) 
    { SetVPtr(); return IsBlockEnabled__vtl(which); }

    // note that at this time, ETests don't have this but I want a general API for it
    // at the EVO_Test layer
    bool GetBlockExecSitesSerial(int which) 
    { SetVPtr(); return GetBlockExecSitesSerial__vtl(which); }

    Expr* GetGlobalResultExpr() { return GlobalResult.dref(); }
    const Expr* GetGlobalResultExpr() const { return GlobalResult.dref(); }
    Expr* ChangeGlobalResultExpr(const char *);
    bool GlobalResultIsValid() const;
    bool UsesGlobalResult() const { SetVPtr(); return UsesGlobalResult__vtl(); }
    // accessors for new GlobalResult expression

    bool IsUsedInCTest() const { return (NumCTestAncestors > 0); }

    int GetBasePeriodCategoryIndex();
    void PSetupChanged(PSetupWhatChanged change, const BaseSymbol *obj, int row, int type);
    void MarkTimingSetupDirty ();
    boolean IsTimingSetupDirty ();

#if PHASE_EXEC_LIB || PHASE_EXEC_TOOLS

    boolean ProgramValidate (ProgramValidateTransport *trans_obj);
	boolean GetCompileInfo (GetCompileInfoTransport * trans_obj);
    // Do Levels validation, Timing validation, Levels duplicate checks etc.

    void UnreportEntryObjects(bool unreportSyncTable = true);
    // Walk entry objects and unreport from run-time object

    // Walk entry objects, and for each pattern sequence, if there are
    // calibration levels, generate the calibration database.

    boolean CheckTesterCompatibility (EVP_TesterType tester, EVC_HeaderType header_type,int indent);
    // Check CPM usage, sync clk compatibility, max marker values

    boolean SetExitedPort (ev_SiteNumber);


    boolean SetTestSegmentContext (bool execute = false);	/* Sets     the Test Segment Context */
    boolean ReleaseTestSegmentContext (bool execute = false);	/* Releases the Test Segment Context */
    boolean EnableTestSegmentContext ();			/* Enables  the Test Segment Context */
#endif

    // diana, 6/2007, spr 113346 - move all of the function below out of the if above
    // they all have corresponding virtual functions for which the ifdef is being
    // moved into the function bodies
  
    void ReportEntryObjects(bool reportSyncTable = true);
    // Walk entry objects and report to run-time object

    boolean SetupEntryObjects(evTestSetupContext context = EVT_SETUP_NORMAL);
    void SetupExitObjects(boolean section = FALSE, boolean skip_digital_base = FALSE);
    // Walk entry/exit objects and execute each one that is a Setup Object. Note
    // that this normally needs to happen before the master cell list is sent to
    // the hardware, because it may have side effects on the data in the mcl.

    void ReadyEntryObjects(boolean section = FALSE);
    void RestoreEntryObjects(); // reload the timing and restore any timing exceptions
    boolean NeedReadyEntryObjects();


    void ExecEntryObjects(boolean section = FALSE, boolean skip_digital_base = FALSE);
    void ExecExitObjects(boolean section = FALSE, boolean skip_digital_base = FALSE);
    // Walk entry/exit objects and execute each one that is of type Execute.
    // Note at this time, only MicroFlows are of the Execute type.

    void SubmitPWTObjectsForFlowNode(EVO_FlowNode*);
    void GenerateWaveforms(boolean section = FALSE);
    void GenerateWaveforms_Stage1(boolean section = FALSE);
    void GenerateWaveforms_Stage2(boolean section = FALSE);
    // Walk entry/exit objects, and for each Pattern sequence call
    // ResolveWFTiming_<Stage>(). Note: needs categories, and masks set before
    // called.

    void ClearPatterns(boolean section = FALSE);
    void PatternResync(boolean section = FALSE);
    void LoadPatterns(boolean section = FALSE);
    void EvaluatePatterns(boolean section = FALSE);
    void AllocatePatterns(boolean section = FALSE);
    void EvaluatePatternExecs(boolean section = FALSE);
    // Walk entry/exit objects, and for each pattern sequence, call
    // similar function.

    void ExecParamCheck() { SetVPtr(); ExecParamCheck__vtl(); }
    // evaluates input args and calls ParamCheck entry point in TestMethod 

    void Margin() { SetVPtr(); Margin__vtl(); }
    // Special entry point for execution during margining

    void Plot (evm_MethodPtrRecArray &methods) { SetVPtr(); Plot__vtl (methods); }
    // Special entry point for execution during plotting

    void SetupTestSegmentConfig ();	/* Configs the DomainIds, and conveys it to the TPA */
    void UnSetFlowNodeExecutionContext ();	/* Removes the FlowNode PWT Execution Context */
    void StartSetupTimer (evt_object_type type);
    void StopSetupTimer (evt_object_type type);

    void ExecuteBlock(ev_BlockExecInfo &exec_info, const ev_SiteInfo& active_sites, ev_multi_int32 &cumulative_test_column_result);
    void UpdateResult(const ev_SiteInfo&, const ev_multi_int32 &);
    void InitResults();

    // TestGroup support
    EVO_FlowNode *GetTestGroupFlowNode() const;
    EVO_SharedFlowNode *GetTestGroupSharedFlowNodeParent() const { return SharedFlowNodeParent.dref(); }
    const BaseSymbol   *GetTestGroupExprParent() const;
    void                Init(const EVO_SharedFlowNode *parent);

    // TestGroup inherit support
    bool      IsInherited() const     { return InheritMgr.IsInherited(); }
    EVO_Test *GetInheritsFrom() const { return InheritMgr.GetInheritsFrom(); }
    void      Inherit(EVO_Test *test, bool makeCellMatrix = true);
    void      Disinherit();
    void      MakeLocal();
    bool      IsLocal(evt_object_type type) const;
    bool      IsPortDefinitionLocal() const;
    void      MakeSetupObjectLocal(evt_object_type type);
    void      MakePortDefinitionLocal();
    bool      Inheritable(const EVO_Test *test) const;
    bool      IsGlobalResultLocal() const;
    void      MakeGlobalResultLocal();

    // TestGroup inherits-from-me APIs
    int       NumInheritsFromMe() const          { return InheritMgr.NumInheritsFromMe(); }
    EVO_Test *GetInheritsFromMe(int index) const { return InheritMgr.GetInheritsFromMe(index); }
    void      AddInheritsFromMe(const EVO_Test *test);
    void      RemoveInheritsFromMe(const EVO_Test *test);
 
    // Breakpoint APIs
    UTL_BreakpointSet* GetTestBreakpointSet();
    UTL_BreakpointList GetBreakpointList();  
    bool SetBreakpointList (const UTL_BreakpointList &blist);  
    bool AddNewBreakpoint (const char* bname);
    const char* GetBreakpointState ();  // returns some, none, all    
    bool UpdateTestBreakpointSet(const UTL_BreakpointSet &bpset);

    // for ObjectProcessor
    void DelAllSetupObjects(evt_object_type type);
    void DeleteAllPortDefs();
    void InitPorts();

    // SPR146739: API for calling execute on a TestGroup in FlowTool
    bool DoExecute (EVO_FlowNode *fn)
    { SetVPtr(); return DoExecute__vtl(fn); }

    void          SetLocal(evt_object_type type, bool val);		//Result Expression changes color from black to green and vice versa SPR155340 Lidia  12.11.2014

    const ev_ArrayOfExpr &GetPortExpr() const   { return PortExpr; }
    const ev_ArrayOfExpr &GetPortAction() const { return PortAction; }

    BasePtrArray *GetObjectArray (evt_object_type type)
                      { return GetObjectArray(type, false); }

  protected:

    EVO_Test (const char *n, ev_type type);
    EVO_Test (ev_type type, const EVO_SharedFlowNode *parent = 0);
    EVO_Test (const EVO_Test &test, const EVO_SharedFlowNode *parent = 0);
    // Should not be constructing this class directly, but only via subclasses

    ~EVO_Test();
    // Should not be deconstructing this class directly, but only via subclasses

    virtual void DebugDump__vtl (FILE *file = stderr,
                                 unsigned int indent  = 0,
                                 const char* selector = NULL) const;
    // Virtual interface defined in BaseStatusObj

    virtual boolean ValidForSessionType__vtl(EVX_SESSION_TYPE sessionType);

    // Virtual interface defined in BaseStatusObj
    // defined in /vobs/src/rtm/AIOSaves.cxx (stub),
    // /vobs/src/4gl_tools/ObjectManager/aio_test.cxx (old Object Manager)
    // /vobs/src/4gl_tools/ObjectProcessor/aio_test.cxx (new Object Processor)

      // these 2 are used by SaveAsUnison__vtl
    void SaveExprArg( FILE* the_file, int the_indent, const char* the_name,
                      const Expr* the_ee, int the_index );
    void SaveBaseSymbolArg( FILE* the_file, int the_indent,
                            const char* the_name, BaseSymbol* the_sym,
                            int the_index );

    const SharedString *GetSharedString (const char *str);
    // defined here so subclasses can use it

    Expr *NewArgExpr (ExprFundementalType type,
                      const char *unit       = NULL,
                      boolean isinput        = (boolean)TRUE,
                      const SharedString *s1 = NULL,
                      const SharedString *s2 = NULL,
                      const SharedString *s3 = NULL,
                      const SharedString *s4 = NULL,
                      const SharedString *s5 = NULL);

    boolean FindAndReplaceInList (const BaseStatusObj*, const BaseStatusObj*,
				  evt_object_type otype,
                                  BasePtrArray &list,
				  boolean update_global_mcl = FALSE);

    boolean FindAndReplace (const BaseStatusObj*, const BaseStatusObj*);

    BaseSymbol *CreateObject (const char *name, ev_type type);
    BaseSymbol *CloneObject (BaseSymbol *obj);
    void DeleteObject (BaseSymbol *obj);

    // Changed this to pass in a BaseSymbol so it can be called from both the legacy
    // test objects and the unison test objects. The flow node ultimately does the type
    // checking to make sure the BaseSymbol is one of the allowed mid types
    void FlowNodePutMid (BaseSymbol *mid, int index = 0);

    void PutResultPtr (Expr *expr);
    void ClearResultPtr() { PutResultPtr(NULL); }

    void MarkFNParamCheckDirty() const;

    static const char* GetExprName (const char *basename, int index);
    void CloneExprs (const ev_ArrayOfExpr &src, ev_ArrayOfExpr &dest, const char *basename,
                     const SharedString *s1 = NULL,
                     const SharedString *s2 = NULL,
                     const SharedString *s3 = NULL,
                     const SharedString *s4 = NULL,
                     const SharedString *s5 = NULL);
    void DeleteExprs (ev_ArrayOfExpr &array);

    void DebugDumpObjects (FILE *file,
                           unsigned int indent,
                           const char *name,
                           const BasePtrArray&, int inheritType = 0) const;

    // diana, I moved this to protected because I need to call it from
    // EVO_CTest::SetAncChange__vtl
    // I also added the AddAncestor__vtl and DelAncestor__vtl so they can manage the
    // NumCTestAncestors counter
    virtual void SetAncChange__vtl (BaseStatusObj *obj,
                                    const EVO_Status &status,
                                    EVO_StatusData *);
    virtual void AddAncestor__vtl(const BaseStatusObj *);
    virtual void DelAncestor__vtl(const BaseStatusObj *);

    virtual const ev_type* GetSetupObjectTypes__vtl(evt_object_type) const;
    virtual bool IsValidSetupObjectType__vtl(evt_object_type, ev_type) const;
    virtual boolean PutSetupObject__vtl (evt_object_type, const char *, ev_type, int);
    virtual boolean PutSetupObject__vtl (evt_object_type, BaseSymbol*, int);
    virtual boolean DelSetupObject__vtl (evt_object_type, int);

    virtual void Init__vtl() {}
    virtual void Inherit__vtl(EVO_Test * /*test*/, bool /*makeCellMatrix = true*/) {}
    virtual void Disinherit__vtl() {}

    enum WhatChanged { BLOCK_NAME,
                       BLOCK_INSERTED,
                       BLOCK_DELETED,
                       MASK_CHANGED,
                       PSEQ_CHANGED,
                       PSETUP_CHANGED,
                       PINS_CHANGED,
		       ZIPPER_ROW_CHANGED,
		       ENTRY_OBJECTS_CHANGED,
		       EXIT_OBJECTS_CHANGED,
                       TIMING_TABLE_CHANGED,
                       TIMING_ROW_CHANGED,
		       BREAKPOINTS_CHANGED,
                       BLOCK_EXPR_CHANGED
    };
    void NotifyCTestsOfChange(WhatChanged, int changeData = -1,
                              const BaseSymbol *obj = 0, int type = -1, int row = -1);
  
    virtual stgcore::Privacy GetDerivedPrivacy__vtl() const;

  private:
    virtual void GenericWalk__vtl ();
    // Virtual interface defined in BaseStatusObj

    virtual void SetChange__vtl (const EVO_Status &) {}
    // Virtual interface defined in BaseStatusObj
    // NOTE: This method is required to override BaseStatusObj in order to
    // avoid calling SetAncChange on ancestors (i.e. EVO_FlowNode).

    virtual int ExecMasks__vtl (boolean);

    virtual EVO_Test* Clone__vtl() { return NULL; }
    virtual EVO_Test* Clone__vtl(const EVO_SharedFlowNode *) { return NULL; }
    virtual boolean FindAndReplace__vtl (const BaseStatusObj*, const BaseStatusObj*)
        { return FALSE; }
    virtual boolean ResyncToMid__vtl (BaseSymbol*, boolean&)
        { return TRUE; }
    virtual boolean HasRTVParameters__vtl (int column) const;
    virtual const char *GetTitle__vtl (int) const { return NULL; }
    virtual int reset_store_state__vtl() { return 0; }
    // not defined at this level, only in subclasses

    void CloneSetupObjects (evt_object_type otype);
    void SetupAncestors (BaseSymbol *bb, evt_object_type otype, 
                         bool needsAddAncestor = true);
    void DeleteAncestors (BaseSymbol *bb, evt_object_type otype);

    boolean PutSetupObjectInList ( evt_object_type otype, BaseSymbol *object, int where, BasePtrArray &list, bool notify = true);
    void EnsurePSeqMclIsAfterLevelsMcl (evt_object_type otype, BasePtrArray &list);

    //
    // Virtual methods that support Concurrent Test
    //
    virtual int NumBlocks__vtl() const { return 0; }
    virtual int NumPhases__vtl(int) const { return 0; }

    virtual Expr *GetBlockResult__vtl(int) const { return 0; }
    virtual const char* GetBlockResultStr__vtl(int, 
                                               ev_ExprDisplayMode /*dm =
                                               Expr::GetDisplayMode()*/)
     { return ""; }

    // returns true if the given block is enabled for any site
    virtual bool IsBlockEnabled__vtl(int) { return false; }

    virtual bool GetBlockExecSitesSerial__vtl(int) { return false; }

    virtual bool UsesGlobalResult__vtl() const { return false; }

    virtual int GetBasePeriodCategoryIndex__vtl();

    virtual void SetEntryPoint__vtl (evm_BaseTestMethod::TMFunction entrypoint);
    virtual void MarkTimingSetupDirty__vtl ();
    virtual boolean IsTimingSetupDirty__vtl ();

#if PHASE_EXEC_LIB || PHASE_EXEC_TOOLS

    void ExtractLevelMcl (evt_object_type zz, EV_Mcl& local_mcl, boolean SkipTypeCheck = FALSE, boolean lCreateDummyCalMcl = FALSE);

#endif


    // diana, 6/2007, spr 113346 - move virtual functions below out of the if above
    // and ifdef the function bodies instead

    virtual void ExecParamCheck__vtl() {}
    virtual void Margin__vtl() {}
    virtual void Plot__vtl (evm_MethodPtrRecArray&) {}
    virtual void LogParamError__vtl (const char*, const char*, int) {}
    // not defined at this level, only in subclasses

    virtual void SetupTestSegmentConfig__vtl ();
    virtual void UnSetFlowNodeExecutionContext__vtl ();
    virtual void StartSetupTimer__vtl (evt_object_type);
    virtual void StopSetupTimer__vtl (evt_object_type);
    virtual void ReportEntryObjects__vtl (bool reportSyncTable);
    virtual void ReadyEntryObjects__vtl (boolean);
    virtual void RestoreEntryObjects__vtl (); // reload the timing and restore any timing exceptions
    virtual boolean NeedReadyEntryObjects__vtl ();
    virtual boolean SetupEntryObjects__vtl (evTestSetupContext);
    virtual void SetupExitObjects__vtl (boolean, boolean);
    virtual void ExecEntryObjects__vtl (boolean, boolean);
    virtual void ExecExitObjects__vtl (boolean, boolean);
    virtual void SubmitPWTObjectsForFlowNode__vtl(EVO_FlowNode*);
    virtual void PatternResync__vtl (boolean);
    virtual void ExecuteBlock__vtl(ev_BlockExecInfo&, const ev_SiteInfo&, ev_multi_int32 &);
    virtual void InitResults__vtl();
    virtual boolean EnableTestSegmentContext__vtl ();

    // SPR146739: Virtual side of the API for calling execute on a TestGroup in FlowTool
    virtual bool DoExecute__vtl (EVO_FlowNode * /*fn*/) { return false; }

    // TestGroup inherit support
    void          InheritPortExprs(EVO_Test &from);
    void          DisinheritPortExprs();
    void          UpdatePortExprInheritance();
    void          InheritSetupObject(evt_object_type type);
    void          MakeSetupObjectLocal(evt_object_type type, bool notify);
    BasePtrArray *GetObjectArray(evt_object_type type, bool makeLocal);
    Expr         *CreateGlobalResultExpr();
    void          DeleteGlobalResultExpr();
    void          InheritGlobalResult(EVO_Test &from);
    void          DisinheritGlobalResult();

    // TestGroup inherit propagation support
    bool InsertSetupObj(evt_object_type type, int which, bool makeLocal);
    bool DelSetupObj(evt_object_type type, int which, bool makeLocal);
    bool PutSetupObj(evt_object_type type, BaseSymbol *obj, int which, bool makeLocal);
    bool PutSetupObj(evt_object_type type, int which, BaseSymbol *obj, bool makeLocal);
    bool MoveUpSetupObj(evt_object_type type, int startIdx, int num, bool makeLocal);
    bool MoveDownSetupObj(evt_object_type type, int startIdx, int num, bool makeLocal);

    void NotifyChange(UIEvent event);

    static BaseSharedObject *ActiveFlowNode;
    // Presently active FlowNode in Ghost

    EVO_SharedFlowNodePtr SharedFlowNodeParent;

    BasePtrArray Mask;
    // Array of global spec-masks for the test object
    // - input MASK objects
    // - saved in EVA

    BasePtrArray Entry;
    // Array of global entry objects for the test object
    // - input LEVELS, PAT_SEQ, PIN_STATE, or MICROFLOW objects
    // - saved in EVA

    BasePtrArray Exit;
    // Array of global exit objects for the test object
    // - input LEVELS, PAT_SEQ, PIN_STATE, or MICROFLOW objects
    // - saved in EVA

    evm_BaseTestMethod::TMFunction EntryPoint;
    // The default state of this field set in the constructor is EXECUTE. this
    // entry point is the main entry point for all test methods.  The method
    // SetEntryPoint() will take a type as an argument and set this field. The
    // next time the test methods are executed, the appropriate entrypoint will
    // be executed.

    ExprPtr Result;
    // Result of the test object. Normally it is tm_rslt:

    ExprPtr GlobalResult;
    // This result expression is available only in ETests and in C++ tests whose
    // method's have column support - it gives the user a way to override the default
    // behavior regarding how the column/block result expressions are used to set the 
    // overall test result
  
    ev_ArrayOfExpr PortExpr;
    // Array of port expressions used to determine the exit port for the object
    // - input BOOLEAN expressions
    // - saved in EVA

    ev_ArrayOfExpr PortAction;
    // Array of port actions.  The first port expression that evaluates to TRUE
    // has its corresponding action expression executed.
    // - input expressions
    // - saved in EVA

    ev_ArrayOfExpr PortStat;
    // Count of each time an exit port is taken
    // - output INTEGER expressions

    Expr ExecResultExpr;
    // Indicates which port was the exit port
    // - output INTEGER expression

    boolean LoopNotify;
    // Should the tools be notified on each iteration of the loop.
    // - used to be saved in EVA, but no longer

    EV_Mcl EntryMcl;
    // Master cell list derived from Entry objects

    EV_Mcl ExitMcl;
    // Master cell list derived from Exit objects

    int TestCount;
    // How many times this test object has been executed since the
    // beginning of this session.

    int SectionDomainId;
    // integer containing the domain id of Entry object (0 if global domain)

    int TestDomainId;
    // integer containing the virtual segment/domain id (-1 if global domain)

    // Holds the BreakpointSet for this CCtest.
    UTL_BreakpointSetPtr TestBPSet;
 
    int TestAbortPattern;
    // integer containing the Abort Pattern indicator (0 if no digital setup)

    int ProgramSectionId;
    // integer representing the program section id for the test group

    ev_test_status_t TestStatus;	// Test status enumeration

    int NumCTestAncestors;
    // this is the number of Concurrent Test, i.e. EVO_CTests, that use this test

    UTL_InheritanceMgr<EVO_Test, EVO_TestPtr, EVO_TestArray> InheritMgr;
    bool IsMaskLocal;
    bool IsEntryLocal;
    bool IsExitLocal;
    bool IsGlobalRsltLocal;

    friend class EVO_CTest;	// Since CTest executive needs access to Entry/Exit object array
    friend class UUT_Block; // uses the WhatChanged enum
    friend class EVET_Block; // uses the WhatChanged enum
};



///////////////////////////////////////////////////////////////////////////////
//
// Test Object Context Execution Class
//      This class was originally called EVET_Context and was written for EVO_ETest
//   to provide block execution context not available via the existing API of
//   functions like Execute__vtl and ExecParamCheck_vtl.  This context is now needed
//   for the Unison UTL_UTest. So it was moved here, renamed and generalized to work
//   for both ETest and UTest on 8/19/08 in the UTL Project.
//
///////////////////////////////////////////////////////////////////////////////

#if PHASE_EXEC_LIB || PHASE_EXEC_TOOLS
class EVO_TestContext
{
  public:
    EVO_TestContext (BaseSymbol *parent, int exec_block_index = EVT_EXEC_ALL_BLOCKS,
                     evm_BaseTestMethod::TMFunction entry = evm_BaseTestMethod::EXECUTE);
    ~EVO_TestContext();

  private:
    EVO_Test *test;
    int prev_exec_block_index;
    evm_BaseTestMethod::TMFunction prev_entry;
    evm_BaseTestMethod::EVt_MethodStages prev_stage;
};
#endif




/* ***************************************************************************** */


// Not the best place to put this, but it guarantees everyone who includes
// this file will see the enhanced test object
#include <EVO_ETest.hxx>

#endif
