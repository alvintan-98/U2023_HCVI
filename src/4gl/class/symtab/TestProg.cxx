/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1989. All rights reserved. 

	Module: TestProg.cxx

	Created: Ivy Chow  May 17, 1990

	Purpose: EV_TestProg class methods 

	Bugs:	<if you know any, describe them here>

	Limitations & Side effects: <cautions to the user>

	Coding and Maintenance Information: <notes to however may maintain this>

	History:
 	<Short entry for each revision, initials, date and nature of change> 
	  6-25-93  vas  Added datalog for RTLSs "test_current_ppmu" and
	               "test_voltage_ppmu" 
          6-8-95   JWY  switch adapter-board will redisplay all the sites loaded
          and selected.
          9-20-95  JWY  Added standard cal
          9-10-96   VG  LTXtr07377 BadWindow error happens when setting Break mode on the TestTool
          6-26-97  RHJ  LTXtr05769 Do not allow the TestProgName to be same as any other object from the symbol table.
	bits:
		0-3     BaseSharedObject
		4-7     BaseSymbol
		8-11	Symtab
		12-15	EV_HardBin
		16-19	EV_SoftBin
		20-24	EV_TestProg
//    03/10/98  RST  LTXtr04496, Added member function in EV_TestProg to notify
//                   a tool of specific ev_type.
       4-14-98  vas  Added capacitance cal flag (SPR LTXtr05919)
       4-23-98  vas  Added capacitance cal adapterboard name (SPR LTXtr05919)
       12-03-98 JT   Add ExprObject of type EVO_ExprObject to the constructor of
                     TestProg
//    02-16-99  RST  Added structure for EVSO description.
      09-16-99  vas  Added diagnostic test program identification (SPR LTXun06519)
      10-06-99  vas  Revised diagnostic test program identification (SPR LTXun06519)
      03-14-99  RST  Because of run-away PGID when datalogging Fails Only Mode,
                     the my_PgidCacheHolder is created as a circular buffer of
                     EV_PIN_CACHE_SIZE.  This will create only one instance per
                     test program.
      08-22-00  alam Added code to call stage 2 DebugDump()
      09-09-02  mem  LTXun23173  When adding a thread a Bad Window error occurs 
      08/31/06   JT  Rename Decision Table to Limit Table
       
 ***************************************************************************/
#include <cinttypes> //32_to_64_porting
#include <sstream>
#include <algorithm>
#include <X11/keysym.h>
#include <X11/keysymdef.h>
#include <X11/Xlib.h>
#include <unistd.h>
#include <string.h>
#include <signal.h>
#include <stdio.h>
#include <ctype.h>
#include <pwd.h>
#include <limits.h>
#include <sys/utsname.h>
#include <memory.h>
#include <ev_datalog.hxx>
#include <sys/types.h>
#include <mtplib/mtp_client.hxx>
#include <mtplib/generate_notification.hxx>
#include <evxa/ProgramControl.hxx>
#include <filestuff.h>
#include <EVO_ExprObject.hxx>
#include <EVO_Msd.hxx>
#include <EVO_ExternalRef.hxx>
#include <TriggerRefId.hxx>
#include <PatSetup.hxx>
#include <tr_sw_test.h>
#include <WaferDescriptor.hxx>
#include <WaferStorage.h>
#include "BasicVarInterface.h"

#include <Profiler/Region_Timer.hxx>
#include "UTL_ModelSupport.h"

#include <UTL_BaseMid.h>
#ifndef UTL_UTEST_H
#include <UTL_UTest.h>
#endif
#ifndef UTL_SERMAP_H
#include <UTL_SerMap.h>
#endif
#ifndef UTL_FUNCTIONCALL_H
#include <UTL_FunctionCall.h>
#endif

#ifndef WF_FORMATS_HXX
#endif


#ifndef EVO_GDT_HXX
#include <EVO_GDT.hxx>
#endif

#ifndef UTLMODELINTERFACE_H
#endif

#ifndef UTL_UDSTaskDescription_H
#include <UTL_UDSTaskDescription.h>
#endif

#ifndef UTL_RFFOCUSFREQ_H
#include <UTL_FocusFrequency.h>
#endif

#ifndef UTL_RFDSPREC_H
#include <UTL_RFDSPRecorder.h>
#endif

// LTXun17988 BB - keywords need to be visible to GUI
// these are generated in object_load stage 1
#include <UTL_ApplicationLibrary.h>
#include <UTL_LimitTable.h>
#include <UTL_PlotDefaults.h>
//struct EV_LOTSTATUS LotStatus;
#include "dev/PluginManager.h"
#include "EventsAPI.h"
#include "include/PrivacyEnum.h"
#include "DerivedPrivacy.h"
#include "UnisonVersion.h"
#include "GhostExec.hxx"
#include <boost/filesystem.hpp>

#include "UxiNotify.h"
#if PHASE_EXEC_LIB
#include "uxi/ProgramNotifyPublisher.h"
#endif
extern Display* DisplayP;
extern Window WindowID;
extern int16 sender_id, command_id;
extern int GetEVp_FlowNodeID();
extern bool LtxSoftwareUnitTest;  // true if executing as a unit_test.
extern bool IsProgramRunning();
extern void SetProgramRunning(bool);

#define EV_MAX_COUNTER_INDEX 4096 // LTXun26257 - increased the number to facilitate looping for 1024 or more pins 
#define EV_MAX_TIMER_INDEX   4096

// For the PGID Cache holder when doing a datalog on fails
#define EV_PIN_CACHE_SIZE 512
#define EV_PIN_CACHE_MASK (EV_PIN_CACHE_SIZE - 1)

/* define default file name if there is no testprogram name */
#define NO_TEST_PROG_DEF_FILE "ENVISION_NoName"
char cwd[PATH_MAX];

extern bool LtxUnitTestProgram;

//forward declaration for stage 2 and 3 DebugDumps()
void ev_TestProg2DebugDump (FILE *fout = stderr, unsigned int indent=0, const char* section = NULL);
void ev_TestProg3DebugDump (FILE *fout = stderr, unsigned int indent=0, const char* section = NULL);

// For UTL_UDS Global Task List and Global Options
using namespace UDS;

// 111928 add service function 01/08/07 VG
const char *evTpNotifyStr( EV_TP_NOTIFY_TY xxx )
{
  switch ( xxx)
    {
    case EV_TP_NT_LOADBOARD : return ( "EV_TP_NT_LOADBOARD" );         // 0
    case EV_TP_NT_FLOW : return ( "EV_TP_NT_FLOW" );                   // 1
    case EV_TP_NT_TRIG : return ( "EV_TP_NT_TRIG" );                   // 2
    case EV_TP_NT_QDIAG : return ( "EV_TP_NT_QDIAG" );                 // 3
    case EV_TP_NT_PATLOAD : return ( "EV_TP_NT_PATLOAD" );             // 4
    case EV_TP_NT_ENDPATLOAD : return ( "EV_TP_NT_ENDPATLOAD" );       // 5
    case EV_TP_NT_BREAK : return ( "EV_TP_NT_BREAK" );                 // 6
    case EV_TP_NT_COUNTER : return ( "EV_TP_NT_COUNTER" );             // 7
    case EV_TP_NT_DEBUG_UPDATE : return ( "EV_TP_NT_DEBUG_UPDATE" );   // 8
    case EV_TP_NT_STARTCAL : return ( "EV_TP_NT_STARTCAL" );           // 9
    case EV_TP_NT_ENDCAL : return ( "EV_TP_NT_ENDCAL" );               // 10
    case EV_TP_NT_RESET : return ( "EV_TP_NT_RESET" );                 // 11
    case EV_TP_NT_START : return ( "EV_TP_NT_START" );                 // 12
    case EV_TP_NT_STARTRESOLVE : return ( "EV_TP_NT_STARTRESOLVE" );   // 13
    case EV_TP_NT_ENDRESOLVE : return ( "EV_TP_NT_ENDRESOLVE" );       // 14
    case EV_TP_NT_STOP : return ( "EV_TP_NT_STOP" );                   // 15
    case EV_TP_NT_SHOW_STATE : return ( "EV_TP_NT_SHOW_STATE" );       // 16
    case EV_TP_NT_TESTID : return ( "EV_TP_NT_TESTID" );               // 17
    case EV_TP_NT_START_CT_LINK : return ( "EV_TP_NT_START_CT_LINK" ); // 18
    case EV_TP_NT_END_CT_LINK : return ( "EV_TP_NT_END_CT_LINK" );     // 19
    case EV_TP_NT_CONFIG : return ( "EV_TP_NT_CONFIG" );               // 20
    case EV_TP_NT_SERIAL : return ( "EV_TP_NT_SERIAL" );               // 21
    case EV_TP_NT_WAFERMAP : return ("EV_TP_NT_WAFERMAP" );            // 22
    case EV_TP_NT_BINMAP : return ( "EV_TP_NT_BINMAP" );               // 23    
    case EV_TP_NT_PROFILER : return ( "EV_TP_NT_PROFILER" );           // 24 
    case EV_TP_NT_PATTERNMAP : return ("EV_TP_NT_PATTERNMAP");         // 25
    case EV_TP_NT_LIMITTABLE : return ( "EV_TP_NT_LIMITTABLE");        //26
    case EV_TP_NT_STARTLIBCOMPILE     : return ("EV_TP_NT_STARTLIBCOMPILE");     // 27
    case EV_TP_NT_ENDLIBCOMPILE       : return ("EV_TP_NT_ENDLIBCOMPILE");       // 28
    case EV_TP_NT_STARTSUBFLOWDESTROY : return ("EV_TP_NT_STARTSUBFLOWDESTROY"); // 29
    case EV_TP_NT_ENDSUBFLOWDESTROY   : return ("EV_TP_NT_ENDSUBFLOWDESTROY");   // 30
    case EV_TP_NT_STARTPATCOMPILE : return ("EV_TP_NT_STARTPATCOMPILE");  //32
    case EV_TP_NT_ENDPATCOMPILE :   return ("EV_TP_NT_ENDPATCOMPILE");    //33
    case EV_TP_NT_STARTBATCH          : return ("EV_TP_NT_STARTBATCH"); // 34  MEM 146032 04-15-2013 - indicate that a bunch of related message may be coming
    case EV_TP_NT_ENDBATCH            : return ("EV_TP_NT_ENDBATCH"); //35  MEM 146032 04-15-2013 - indicate that the end of the related messages have been sent
    default : return ( "EV_TP_NT_UNKNOWN" );             
    }
}

const char* ev_GetProfilerModeStr( EVX_PROFILER_MODE the_mode )
{
   switch( the_mode )
   {
      case EVX_PROFILER_AUTOMATIC: return "Automatic";
      case EVX_PROFILER_MANUAL:    return "Manual";
      case EVX_PROFILER_TEST:      return "IndividualTest";
      case EVX_PROFILER_PROGRAM:   return "WholeProgram";
   }
   return "Off";
}

void SetAIODefaultPath (const char *file_name)
{
    EV_CURTP->SetAioDefaultPath(file_name);
}


static void InitializeDatalogEnum ()
{
    char buff[256];
    sprintf (buff, "%s:", EV_NS(EVd_DLOG_EXPR_ENUM_NAME));
    int EnumIndex = ev_EnumCreateType (buff, EV_FILTER_LAST_TYPE, SystemDefined);
    tr_assert (EnumIndex >= 0);
    for (int ii = 0; ii < EV_FILTER_LAST_TYPE; ii++) {
	ev_EnumAddElement (EnumIndex, EV_Name_Trigger_Filter (EV_FILTER_TYPE (ii)), ii);
    }
}

// tasatrya, SPR151526
struct ConfigVariable : public BaseSharedObject
{
public:
    ConfigVariable():
        BaseSharedObject(),
        ConfigName(),
        DefaultToken(),
        charValue()
    {}
    ~ConfigVariable(){}

    IntPtr bLocal;
    SharedString ConfigName;
    SharedString DefaultToken;
    IntPtr ForceToken;
//    IntPtr DefaultVal;
    IntPtr type;
    SharedString charValue;
    IntPtr iValue;
    IntPtr bValue;
};

class ConfigVarsSections : public BaseSharedObject
{
public:
    ConfigVarsSections():
        BaseSharedObject(), 
        ConfigVarsVec(BASE_SHARED_SHMINFO),
        SectionNameShM(),
        SectionHeaderShM()
    {};
    ~ConfigVarsSections(){}

    ConfigVariableArray ConfigVarsVec;

    SharedString SectionNameShM;
    SharedString SectionHeaderShM;
};

/****************  Constructors  *******************/
EV_TestProg::
EV_TestProg(int progno)
  : BaseSharedObject(),
    Stage2Ptr(),
    Stage3Ptr(),
    EV_Children(BASE_SHARED_SHMINFO),
    EvaVersionString(),
    FirstObjectInEva(),
    State(EV_TP_READY),
    IsAtBreakpoint(FALSE),
    ExecMode(EV_EX_SINGLE),
    FailMode(EV_FAIL_STOP),
    DoTestFilter(0),
    CurBin(NULL),
    TesterUsage(1 /* Should be EV_TESTEREXCLUSIVE -DVO 8/12/93 - changed while
		  doing the stage build. Asked Ivy to "fix" this. */),
    TestMode(EV_FirstTestMode),
    DiagProg(EV_DEVICE_PROG),
    NDiagLoops(-1),
    DiagTrans(),
    DiagLoopNames(BASE_SHARED_SHMINFO),
    TesterPowerStatus(1),
    GenerationCounter(0),
    userUnitCounter(0),
    DriverCacheVersion(0),
    LengthCacheVersion(0),
    tpa_load_flag(LOAD_ON_DEMAND),
    skip_pattern_load(FALSE),
    force_pattern_reload_flag(FALSE),
    force_pattern_reload(EVP_NoState),
    GenericWalk_Service (ev_GWS_InvalidService),
    GenericWalk_ObjectType (EV_NOTHING),
    GenericWalk_ExecuteFlags (ev_GWE_NoExecPrep),
    GenericWalk_ObjectsProcessed (BASE_SHARED_SHMINFO, 64),
    TIPatternIDs (BASE_SHARED_SHMINFO),
    TranslationObjIDs (BASE_SHARED_SHMINFO),
    AliasMaps (BASE_SHARED_SHMINFO),
    ActiveExtIntf(),
    BreakStack(BASE_SHARED_SHMINFO),
    TestIdTrigger(BASE_SHARED_SHMINFO), 
    BreakStackSize(-1),
    ActiveTrigger(),
    EticTrigger(BASE_SHARED_SHMINFO),
    BreakFilter(EV_FILTER_OFF),
    TraceFilter ( EV_FILTER_OFF ),
    FailOverRideFilter(EV_FILTER_OFF),
    LastDatalogBits(EV_DO_NOTHING),
    GlobalBits(EV_DO_NOTHING),
    EagerEvaluation(TRUE),
    Timers(BASE_SHARED_SHMINFO),
    MaxTimerIndex(EV_MAX_TIMER_INDEX),
    EV_Counters(BASE_SHARED_SHMINFO), 
    MaxCounterIndex(EV_MAX_COUNTER_INDEX),
    expr_attribute(EXPR_NO_ATTRIBUTE),
    last_attr_expr(),
    ExprEnumList(BASE_SHARED_SHMINFO),
    ExprSystemEnumsLoaded(false),
    NumberOfExpressions(0),
    ActiveWaferMap (),
    ActiveLimitTable(),
    PrinterTP(),
    DlgImmediateFormatArray(BASE_SHARED_SHMINFO),
    DlgBufferedFormatArray(BASE_SHARED_SHMINFO),
    UTLDlogImmediate(BASE_SHARED_SHMINFO),
    UTLDlogBuffered(BASE_SHARED_SHMINFO),
    UTLDlogImmediateRec(BASE_SHARED_SHMINFO),
    UTLDlogBufferedRec(BASE_SHARED_SHMINFO),
    UTLDlogFormatNames(BASE_SHMINFO),
    UTLDlogAttributes(BASE_SHMINFO, -1),
    BinReport(30),
    Power(FALSE),
    TestKey(2),
    ResetKey(1),
    HardResetTime(5),
    TestOptions(BASE_SHARED_SHMINFO),
    BIFGroupSerialMode(false),
    BIFGroupDebugMode(false),
    BIFTuningMode(true),
    BIFClearTuning(false),
    ForcePinsNull(false),
    LoadWithNoBinaries(false),
    PrivacyDefault(stgcore::Privacy::Public),
    HasPrivatePrivacy(-1),
    UpdateDerivedPrivacyEnable(true),
    UserUpdateDerivedPrivacyEnable(true),
    IsProtectedProgram(false),
    SymbolTable(),
    MajorRev(-1),
    MinorRev(-1),
    ActiveLoadboard(),
    ActiveBinMap(),
    ActiveNewFlow(),
    ActiveTest(),
    DefaultLoadboard(),
    DefaultBinMap(),
    DefaultNewFlow(),
    DefaultWaferMap(),
    DefaultPatternMap(),
    DefaultLimitTable(),
    ChangeFlags(EVG_LOADED_SITE_CHANGE),
    ModeControlFlags(0),
    ModeControlForceFlags(0),
    UserControlFlags(0),
    EnableFuncDlogPins(false),
    EnableScanDlog(false),
    EnableEnhancedChars(false),
    TestProgNumber(progno),
    FreeGroup(BASE_SHARED_SHMINFO),
    GroupList(BASE_SHARED_SHMINFO, 128,128),
    GroupFlags(BASE_SHARED_SHMINFO, 0, 32),
    GroupTransactionCount(BASE_SHARED_SHMINFO, 0, 32),
    PTRanges(), 
    PTOneTime(), 
    ActivePatternLabelListIndex(0),
    PatternLabelList(BASE_SHARED_SHMINFO),
    WindowIDs(BASE_SHARED_SHMINFO),
    my_SocketIDs(BASE_SHARED_SHMINFO),
    UsageCounts(BASE_SHARED_SHMINFO),
    PinFlagP(BASE_SHARED_SHMINFO, 0, 64),
    PinFlagG(BASE_SHARED_SHMINFO, 0, 64),
    PinLogP(BASE_SHARED_SHMINFO, EV_NULL_CONFIG, 1),
    PinLogG(BASE_SHARED_SHMINFO, EV_NULL_CONFIG, 64),
    CSIndexP(BASE_SHARED_SHMINFO, -1, 64),
    CSIndexG(BASE_SHARED_SHMINFO),
    CSDef(BASE_SHARED_SHMINFO),
    SetupInfo (BASE_SHARED_SHMINFO, 64),
    SetupFlags (BASE_SHARED_SHMINFO, 0, 64),
    ResourceLookup (BASE_SHARED_SHMINFO, -1, 64, 0, ev_MaxResourceType),
    PinResFlagP (64),
    PinResFlagG (64),
    FLMYRes (EV_NULL_RESOURCE),
    UserFLMYRes (EV_NULL_RESOURCE),
    TCLocP (BASE_SHARED_SHMINFO, EV_NULL_CONFIG, 64),
    StoredStateIdList(BASE_SHARED_SHMINFO),
    StoredStateTotal(0),
    StoredStateEnable(TRUE),
    msg_key(0),
    msgid(-1),
    ghost_pid(0),
    output_pid(0), 
    changed(FALSE),
    dataViewer_pid(-9999),
    dataViewer_port(0),
    MTOPageCache (8),
    WN(BaseSharedObjectPtr::SHMNULL()),
    dc_up_to_date(FALSE),
    tpa_up_to_date(FALSE),
    TPA_Dirty(),
    needsParamCheck(FALSE),
    TestId(),
    EnableTestIdCounters(FALSE),
    TestIdTable(),
    RunMode(EV_TP_LOAD),
    ActiveEVOFlowNode(),    
    ActiveDigital(),
    SharedStringTable(BASE_SHARED_SHMINFO),
    SharedStringTransactionCount(0),
    aio_overlay_files(FALSE),
    DPROUse3GLPlusModel( TRUE ),
    DspSendUse3GLPlusModel(FALSE),
    SpecSyntaxMode(USE_SPEC_SYNTAX_LOADED_WITH),
    PinList(BASE_SHARED_SHMINFO, 64),
    FreePin(BASE_SHARED_SHMINFO),
    NextCalID(0),
    FreeCalID(BASE_SHARED_SHMINFO),
    FlowNodeIDs (BASE_SHARED_SHMINFO),
    SpecTableIDs (BASE_SHARED_SHMINFO),
    MaskIDs (BASE_SHARED_SHMINFO),
    SpecCxtIDs (BASE_SHARED_SHMINFO),
    LevelsIDs (BASE_SHARED_SHMINFO),
    WaveformTableIDs (BASE_SHARED_SHMINFO),
    ObjectIDs (BASE_SHARED_SHMINFO),
    DigitalIDs (BASE_SHARED_SHMINFO),
    PatternPIDs (BASE_SHARED_SHMINFO, 32),
    ViewableSites(ev_SiteNumber(1)),
    OverallLoadedSites(ev_SiteInfo::OLDSite, &LoadedSites , &OverallSelectedSites),
    OverallSelectedSites(ev_SiteInfo::OSLSite, &SelectedSites, NULL, &OverallLoadedSites),
    LoadedSites(ev_SiteInfo::LDSite, &SelectedSites, NULL, &OverallLoadedSites),
    SelectedSites(ev_SiteInfo::SLSite, &EnabledSites, NULL, &LoadedSites, &OverallSelectedSites),
    EnabledSites(ev_SiteInfo::ENSite, &ActiveSites, NULL, &SelectedSites),
    ActiveSites(ev_SiteInfo::ACSite, NULL, NULL, &EnabledSites),
    StatusFlags(0),
    CalTransactionCount(0),
    EAO(NULL),
    DataArray (BASE_SHARED_SHMINFO, 32),
    SegmentCxt(BASE_SHARED_SHMINFO),
    SegmentSets (BASE_SHARED_SHMINFO, sizeof (ev_VSegmentInfo_struct)),
    TestDomainSets (BASE_SHARED_SHMINFO, sizeof (ev_TestSectionInfo)),
    InstalledBoardConfig (),
    UnusedBoardConfig (),
    WFFormatSetArray (BASE_SHARED_SHMINFO, 64),
    wfsLastId(-1),
    Empty_VSegmentInfo (BASE_SHARED_SHMINFO),
    translation_path(),
    GlobalWFCellId (2),
    DrWFValidate(),
    CpWFValidate(),
    DLogFilters (BASE_SHARED_SHMINFO, EV_MAX_DLOG_FUNC),
    DLogGlobalFilter (),
    DLogGlobalFilterRes (),
    GlobalRec (),
    UnisonRec (),
    ConfigRec (),
    RunTimeRec (),
    FixedMarkers (BASE_SHARED_SHMINFO),
    GlobalWaveformRows (BASE_SHARED_SHMINFO, 128),
    GlobalPinModesRows (BASE_SHARED_SHMINFO, 128),
    CapCalValid (FALSE),
    CapCalAdapterBD (),
    GlobalPlotOrMarginObjects(BASE_SHARED_SHMINFO),
    cadenceFileType(CADENCE_TP),
    cadenceFilePath("", BASE_SHARED_SHMINFO),
    DbvExprType("dBV"),
    DbmvExprType("dBmV"),
    DbuvExprType("dBuV"),
    DbmExprType("dBm"),
    RadianExprType("Rad"),
    DoParamCheck(FALSE),
    EVProfilerName("DefaultProfiler", BASE_SHARED_SHMINFO),
    EVProfilerOperationStatus (0),
    EVProfilerOperationMode( EVX_PROFILER_OFF ),
    EVProfilerTcTpa( 0xFFFFFFFF ),
    EVProfilerPath(),
    EVProfilerPresentation( 0x20031A07 ), // Defaults: GENERATE_CSV, DO_INFO, DO_SUMMARY, DO_FUNC, DO_NESTED, DO_LEVEL, DO_NAMES, DO_CALLS, DO_TIMES. See: ProfilerControl.hxx
    EVProfilerPrecision( 0 ),
    EVProfilerUnit( "=", BASE_SHARED_SHMINFO ),
    EVProfilerEnableStatistics(false),
    EVProfilerSampleSize(32),   // default sample size per Todor
    ArrayIdAllocations(0),
    ArrayIdDeallocations(0),
    my_opened_dll(),
    my_done_link_evso( 0 ),
    limit_scale_level(0),
    user_unit_TC(1),
    my_config_result(),
    my_PgidCacheHolder( BASE_SHARED_SHMINFO, -1, EV_PIN_CACHE_SIZE ),
    my_PinCacheNum( 0 ),
    my_PgidCacheInitialized( FALSE ),
    TotalPatterns(0),
    PatternLoadedSize(0),
    TotalPatternSize(0),
    PatternsLoaded(0),
    LastPercentageDisplayed(-1),
    Resolution(5),
    CurExecutionNo(0),
    breakToolPid(0),
    PinMapCxtHD2(FALSE),
    my_eva_revision(0.0),
    DLogExprJamFlag (0),
    BreakId(0),
    ProgramConfig(),
    AdapterboardValid (FALSE),
#ifdef UNUSED_CADENCE
    InCadence(0),
#endif // UNUSED_CADENCE
    GlobalChangedValueTransactionCount (0),
    NextSerialToUse(-1),
    CommContainer(),
    CadenceExecNestLevel(0),
    my_lotType( EVX_LOT_SUMMARY ),
    GlobalTriggerRefResolver (),
    PatDebugCollectInfo (),
    SystemTestChAttr (),
    TestChAttrArray (128, 1024),
    Pin_PinAttrArray (128, 0),
    PinGroup_PinAttrArray (128, 0),
    ActiveSection (0),
    ActivePhase(0),
    ConcurrentTestUsed (FALSE),
    SystemSupportsConcurrentExec (false),
    my_mainBackgroundResults( 1 ),
    my_sessionType( EVX_NO_SESSION_TYPE ),
    my_unittest(),
    my_objectAccess(),
    my_utlPaths( new( BASE_SHARED_SHMINFO )UTL_ApplLibSearchPath ),
    my_dllLoadedAlready( false ),
    my_unlLoaded(false),
    ShowAllExecTime( false ),
    MclExecutionContextId (0),
    IsAttenuatorOn(BASE_SHARED_SHMINFO, 0, 1, MAX_TESTER_PINS),
    IFMode(EVP_NO_INTERFACE_MODE),
    DigitalIFMode(EVP_NO_INTERFACE_MODE),
    utl_Breakpoints(),
    utl_BreakpointCore(),
    utl_FreedExpressionIds(BASE_SHARED_SHMINFO, -1, 1, 10),
    utl_FreedExpressions(false),
    userDefinedUnits(BASE_SHARED_SHMINFO),
    showTagName(FALSE),
    showTagNameUpdated(FALSE),
    UTestBlockClipboard(),
    UDSGlobalOptions(),
    UDSGlobalTaskList(),
    FocusFrequencyObj(),
    PatternLVIDs (BASE_SHARED_SHMINFO),
    PlotDefaults(),
    SerMapClipboard(),
    TempDisplayableSite(ev_NoSite),
    VerifyBinModeSubFlowStack(BASE_SHARED_SHMINFO),
    QAMode(EVX_QA_INLINE),
    QARunsLeft(-1),
    QAPartCount(-1),
    SamplingEnable(true),
    SkippingEnable(true),
    TestNumberCacheTransactionCount(0),
    usedEventBasedFormat(false),
    runNumber(0),
    instanceRunNumber(0),
    voltageEnable(false), // BSB 150549 11-20-2013 TransientDetect support
    currentEnable(false),
    bypassOnEndSite(false),
    instrModes(BASE_SHARED_SHMINFO),
    ExtendedValidationMode(false),
    DisableAllCompression(false),
    do_notify(TRUE), // MEM 146032 02-25-2013 
    QualifiedRelease(),
    QualifiedAddonVersions(BASE_SHARED_SHMINFO),
    LoadedRelease(),
    LoadedAddonVersions(BASE_SHARED_SHMINFO),
    ReleasePackages(BASE_SHARED_SHMINFO),
    ConfigSectionsArr(BASE_SHARED_SHMINFO),
    m_bModifiedFlag(false),
    m_bModifiedFlagLocal(false),
    userMode(EVX_ENGINEERING_MODE),
    WatermarkFilepath(),
    BlockBreakpointIsStopped(false),
    BlockBreakpointBlock(),
    BlockBreakpointRowIndex(-1),
    BlockBreakpointSection(-1),
    debugLogEnabled(false)
{
    tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
    
    // RGS
    //    int rgs = 1; while (rgs);
 
    TR_DEBUG2(TEST_SUPPORT,BIT_20,0,
	      "ENTER EV_TestProg::EV_TestProg(progno = %d), this=%x,%s",
	      progno,Id()); 
    //struct passwd *pw;
    current_test_program = this;
    tr_assert(progno >= 0);

    tr_assert(EV_GetTestProgPtr(progno) == NULL);
    EV_SetTestProgPtr (progno, this);

    //    LotStatus.test = EV_NEW_TEST;
    //    LotStatus.burn = EV_POST_BURN;

    Stage2Ptr = CreateTestProgStage2(BASE_SHARED_SHMINFO);
    Stage3Ptr = CreateTestProgStage3(BASE_SHARED_SHMINFO);

    // Instantiate TestProgData object
    (void)new(BASE_SHARED_SHMINFO) EVO_TestProgData(LoadedSites);
    // Above instance will end up in the symbol table so we don't actually
    // need to store them here.

    EVO_TestProgData *testProgData = NULL;
    assertTestProgData(testProgData);

    //    CurSiteSerial.FixType(EXPR_INTEGER);
    //    CurSiteSerial.Change("0");
    SetUpdateBreakout(FALSE);
    int i = 0;
    for (i = 0; i <LAST_ID; i++)
    {
        BeforeArray[i].SetType(EV_TRIG_BEFORE);
        AfterArray[i].SetType(EV_TRIG_AFTER);
        BeforeArray[i].reset_trigger();
        AfterArray[i].reset_trigger();
    }
    for (i = EV_BEGIN_TYPES; i <EV_END_TYPES; i++)
    {
        BeforeObjectTrigger[i].SetType(EV_TRIG_BEFORE);
        AfterObjectTrigger[i].SetType(EV_TRIG_AFTER);
        BeforeObjectTrigger[i].reset_trigger();
        AfterObjectTrigger[i].reset_trigger();
    }

    for (i = 0; i < EV_VOLTAGE_PMU_DLOG; i++) {
	BeforeEventTrigger[i].SetType(EV_TRIG_BEFORE);
	BeforeEventTrigger[i].reset_trigger();
	AfterEventTrigger[i].SetType(EV_TRIG_AFTER);
	AfterEventTrigger[i].reset_trigger();
    }

				  // make xterm to be default output
//     EV_OutputRec *out = new (EV_OutputRec);
//     out->io_type = EV_IO_TYPE_XTERM;
//     out->flush_type = EV_IO_FLUSH_TEST;
//     out->filename.SetNull();
//     OutputList[0] = *out;
//     TMout[0] = 0;
//     TMerr[0] = 0;
//     SummaryOutput[0] = 0;
//     WaferOutput[0] = 0;
//     CharacterizeOutput[0] = 0;
//     TraceOutput[0] = 0;
//     HardwareToolOutput[0] = 0;
//     DefaultDlogOutput[0] = 0;
//     UserDlogOutput0[0] = 0; 

				  /********  Tester Status  *********************/

{
    struct utsname name;
    if (uname(&name) >= 0) { /* if sucessful */
	SetTcName(name.nodename);
    } else SetTcName("???\0");
}
    testProgData->SetLoadTime(tr_gettime());

     				  /*********  Functional Key  ********************/
    EVResource bad_funky( EV_FLOW );  // get the resource for entry points
    int entry_pt, max_entry = bad_funky.GetNumOfResources ();

    for ( entry_pt=0; entry_pt <= max_entry; entry_pt++ )
    {
        FuncKey[entry_pt].command.strcpy( (char *)bad_funky.GetResourceLabel(entry_pt),
					  BASE_SHARED_SHMINFO);
	FuncKey[entry_pt].keysym.strcpy( (char *)NULL, BASE_SHARED_SHMINFO );
	FuncKey[entry_pt].keycode = 0;
	FuncKey[entry_pt].key_comment.strcpy((char *)NULL, BASE_SHARED_SHMINFO);
    }

    if ( WindowID != 0 ) 
    {
	FuncKey[TEST_KEY].keysym.strcpy(EV_XK_F1_STR, BASE_SHARED_SHMINFO);
	FuncKey[TEST_KEY].keycode = XKeysymToKeycode(DisplayP,XK_F1);
	FuncKey[RESET_KEY].keysym.strcpy(EV_XK_F2_STR, BASE_SHARED_SHMINFO);
	FuncKey[RESET_KEY].keycode = XKeysymToKeycode(DisplayP,XK_F2);
    }

    ReservedWord *global_rec = new(BASE_SHARED_SHMINFO) ReservedWord (EV_TP_GLOBAL_REC_NAME);
    GlobalRec = *global_rec;
    ReservedWord *unison_rec = new(BASE_SHARED_SHMINFO) ReservedWord (EV_TP_UNISON_REC_NAME);
    UnisonRec = *unison_rec;
    ReservedWord *config_rec = new(BASE_SHARED_SHMINFO) ReservedWord (EV_TP_CONFIG_REC_NAME);
    ConfigRec = *config_rec;
    ReservedWord *runtime_rec = new(BASE_SHARED_SHMINFO) ReservedWord (EV_TP_RUNTIME_REC_NAME);
    RunTimeRec = *runtime_rec;

    // diana, 6/9/2010
    // Make reserved word entries in the symbol table only for the ASCII keywords and 
    // ASCII type names. The other resource names that are used in the ASCII are
    // specified in the grammar as IDENTIFIERs and there is no conflict with objects 
    // or other named entities using these same names.
    EVResource evTypeNames(EV_ASCII_TYPE_NAMES);
    int numTN = evTypeNames.GetNumOfResources();
    for (int tn = 0; tn < numTN; tn++) {
      if (!TR_SymbolExists(evTypeNames.GetResourceLabel(tn)))
        new(BASE_SHARED_SHMINFO) ReservedWord (evTypeNames.GetResourceLabel(tn));
    }

    EVResource evKeywords(EV_KEYWORD);
    int numKW = evKeywords.GetNumOfResources();
    for (int kw = 0; kw < numKW; kw++) {
      if (!TR_SymbolExists(evKeywords.GetResourceLabel(kw)))
        new(BASE_SHARED_SHMINFO) ReservedWord (evKeywords.GetResourceLabel(kw));
    }

    EVO_PinType *pt = new(BASE_SHARED_SHMINFO) EVO_PinType(1.0);
				  /* construct hardware constraint PinType */

    msg_key = ev_get_msg_key();
				  /*********  Counters & Timers & Expressions ********************/
    for(int persist = PERSIST_NONE; persist < PERSIST_LAST; persist++ )
	expr_persistance[persist].Reset();
    if (tr_sp -> mode == EV_TestModeReleaseHW)
        SetSSFlag (FALSE);			/* don't use StoredStates on simulator */

    (void)new(BASE_SHARED_SHMINFO) EVO_Calibration(EVO_Calibration::StandardCalObjectName);
    // Both of the above will end up in the symbol table so we don't actually
    // need to store them here.

    InitializeDatalogEnum ();

    /* Make sure this is after EV_DlogBase::InitializeEnum () call */
    Expr *ee = CreateGlobalExpr (BASE_SHARED_SHMINFO,EV_TP_DLOG_FILTER_NAME);
    
    if (ee != NULL) {
    	DLogGlobalFilter = *ee;
	char buff1[256];
	sprintf (buff1, "%s:%s", EV_NS(EVd_DLOG_EXPR_ENUM_NAME), EV_NS(EV_Name_Trigger_Filter (EV_FILTER_OFF)));
	ee -> Change (buff1);
	UpdateDLogFilterRes ();
    }

    // for optool need to register this object so that it got notify when
    // expressions in this object change
    EVO_ExprObject* expr_obj = new(BASE_SHARED_SHMINFO) EVO_ExprObject("ExpressionObject");

    /* By default set virtual segment 0 in the segment context stack. This stack entry
     * is cleared when the "master" fractional_bus / non_fractional_bus is switched to
     * fractional_bus mode by EV_TestProg_Stage2::SetUserSegmentMode()
     */
    SetSegmentContext (0);

    CommContainer = new(BASE_SHARED_SHMINFO) EV_Comm_Container(); // 88214 9-17-04 VG

    ProgramConfig.ReadDefaults();

    PTRanges.AddHwCell(NULL, NULL, (reg_names)GetEVp_FlowNodeID(), -1); // reset SEGEN	
    memset (LastContextSetByPSeq, char (-1), sizeof (LastContextSetByPSeq));

    // Create NullBin
    EVO_Bin *bin = new (BASE_SHMINFO)EVO_Bin(EVO_Bin::NullBinName);
    if (bin) bin->SetEditable(false);

    ParseAllControls();

    // make breakpoint objects and add the OnFail breakpoint.
    extern const char *BreakpointOnFailStr;  // defined in Breakpoint.cpp
    utl_Breakpoints = new(BASE_SHARED_SHMINFO) UTL_BreakpointSet();
    utl_BreakpointCore = new(BASE_SHARED_SHMINFO) UTL_BreakpointCore();
    utl_BreakpointCore->RegisterBreakpoint(BreakpointOnFailStr, false);
    utl_Breakpoints->AddNewBreakpoint(BreakpointOnFailStr, false);
    

    TR_DEBUG1(TEST_SUPPORT, BIT_20, FALSE, "EXIT  EV_TestProg::EV_TestProg(), this=%s",Id());
}

EV_TestProg::
~EV_TestProg()
{
    tr_check_shm_sem_c tp_check(__FILE__,__LINE__);

    TR_DEBUG2(TEST_SUPPORT, BIT_20, FALSE, "ENTER EV_TestProg::~EV_TestProg(), this = %x,%s",
	      this,to_cmd_line());

    // Do this first - destruction of some base symbols access the other TestProg
    // members - this way everything else is still in place when the symbols get
    // destroyed.
    SymbolTable.Destroy();
    
    ev_return_msg_key(msg_key);   // return msg key value to the msg key pool

    if (!PrinterTP.IsNull())
	PrinterTP.free();        // PrinterTP comment information

    /* We don't need to delete these - they are base symbols so they were in the
       SymbolTable and we already deleted everything in the symbol table above...
    if (!ActiveExtIntf.IsNull())
	ActiveExtIntf.free();
    if (!CapCalAdapterBD.IsNull())
	CapCalAdapterBD.free();

    int size = TestOptions.GetSize();
    for (int ii = 0; ii < size; ii++)  {
	EVO_Option *option = TestOptions[ii].dref();
	if (option != NULL)  
            option -> Destruct();
    }

	*/
    
    if (BreakStackSize != -1)  {
	for (int ii = 0; ii < BreakStackSize + 1; ii++ )
	    BreakStack[ii].free();
    }
    for (int aa = 0; aa < TOTAL_FUNC_KEYS; aa++)  {
	FuncKey[aa].command.free();
	if (!FuncKey[aa].keysym.IsNull())
	    FuncKey[aa].keysym.free();
	if (!FuncKey[aa].key_comment.IsNull())
	    FuncKey[aa].key_comment.free();
    }

// 	for (int i = 0; i <= OutputList.LargestDefined(); i++)
// 	{
// 		EV_OutputRec* outrec = OutputList[i].dref();
// 		if (outrec != NULL)
// 			delete outrec;
// 	}


    int size = FixedMarkers.GetSize();
    for (int ii = 0; ii < size; ii++) {
	Expr *expr = FixedMarkers[ii].dref();
	if (expr != NULL)
	    delete expr;
    }

				  /* delete pin group stuff */ 
    size = GroupList.LargestDefined() + 1;
    for (int ii = EV_GROUP_START; ii < EV_GROUP_START + size; ii++) {
/*
EV_PinGroupData *pp = GroupList[ii].dref();
if (pp != NULL)
pp -> Destruct();
*/
	GroupList[ii].SetNull(); 
    }
				  /* delete pin type constraint stuff  */ 
    size = CSDef.LargestDefined() + 1;
    for (int ii = 0; ii < size; ii++) {
/*
EVO_PTConstraint *ptc = CSDef[ii].dref();
if (ptc != NULL)
ptc -> Destruct();
*/
	CSDef[ii].SetNull(); 
    }

    size = PinList.LargestDefined() + 1;
    for (int ii = 0; ii < size; ii++)
	PinList[ii].SetNull(); 

    if (!translation_path.IsNull())
	translation_path.free();
   
    // delete PlotOrMarginObjects Array
    size = GlobalPlotOrMarginObjects.GetSize();
    for (int ii = size -1; ii >=0; ii--)
      GlobalPlotOrMarginObjects.Squeeze(ii);

    if ( !cadenceFilePath.IsNull()) // swat profiler name
	 cadenceFilePath.free();         

    if ( !EVProfilerName.IsNull()) // swat profiler name
	 EVProfilerName.free();     

    if( !EVProfilerPath.IsNull() ) EVProfilerPath.free();
    if( !EVProfilerFile.IsNull() ) EVProfilerFile.free();
    if( !EVProfilerUnit.IsNull() ) EVProfilerUnit.free();
    if( !WatermarkFilepath.IsNull() ) WatermarkFilepath.free();
    destroy_PgidCacheHolder();
    DeleteAllWaveformFormats ();

    CommContainer.free(); // 88214 9/17/04 VG

    my_utlPaths.free();

    // D. Snitily, LTXsj20430: I added all the rest...
    Expr::DestructEnumList();
    SharedStringTable.Destruct();

    // destruct the breakpoints
    utl_Breakpoints.free();
    utl_BreakpointCore.free();

    // destruct the UDSGlobal task and option
    delete UDSGlobalOptions.dref();
    UDSGlobalOptions.SetNull();
    delete UDSGlobalTaskList.dref();
    UDSGlobalTaskList.SetNull();
    delete FocusFrequencyObj.dref();
    FocusFrequencyObj.SetNull();
    delete UTestBlockClipboard.dref();
    UTestBlockClipboard.SetNull();

    delete SerMapClipboard.dref();
    SerMapClipboard.SetNull();

    // delete UTL_PlotDefaults
    delete PlotDefaults.dref();
    PlotDefaults.SetNull();
    
    // delete user defined units
    int numUnits = GetNumUserDefinedUnits();
    for (int idx = 0; idx < numUnits; ++idx)
        delete userDefinedUnits[idx].dref();
    userDefinedUnits.Zap();

    // delete instrument modes
    int numModes = GetNumInstrumentModes();
    for (int idx = 0; idx < numModes; ++idx)
        delete instrModes[idx].dref();
    instrModes.Zap();

    parseErrorObjects.free();
    loadFailedAppLibs.free();

    // tasatrya, SPR151526
    // delete ConfigVars
    ConfigVarsSectionsPtr pConfigVarsSectionsPtr;
    ConfigVarsSections* pCVS;
    for (int i = 0; i < ConfigSectionsArr.LargestDefined() + 1; ++i)
    {
        pConfigVarsSectionsPtr = ConfigSectionsArr[i];
        pCVS = pConfigVarsSectionsPtr.dref();
        if (!pCVS)
        {
            continue;
        }
        for (int j = 0; j != pCVS->ConfigVarsVec.LargestDefined() + 1; ++j)
        {
            ConfigVariable* pCVV = pCVS->ConfigVarsVec[i].dref();
            if (!pCVV)
            {
                continue;
            }
            pCVV->bLocal.free();
            pCVV->ForceToken.free();
//            pCVV->DefaultVal.free();
            pCVV->type.free();
            pCVV->iValue.free();
            pCVV->bValue.free();

            delete pCVV;
        }
        delete pCVS;
    }

    TR_DEBUG2(TEST_SUPPORT, BIT_20, FALSE, "EXIT  EV_TestProg::~EV_TestProg(), this = %x,%s",this,to_cmd_line());
}
// This will look for this WindowId in the WN queue and the WindowIDs array
// and return True if it was found and removed, or return False if it was not 
// in either list.
//  Generic fix for when a Bad Window error occurs : LTXun23173 M.Marquez/V.Greene
int EV_TestProg::UnregisterAll( long windowid ) 
{
    int found_wid = FALSE;			

    // Check the usual suspects...
    if ( WN.AmIRegistered(windowid) ) {

       WN.UnRegister (windowid); // its here, remove it
       found_wid = TRUE;         // record we took action	
    }

    // We're not done yet.
    // Check the GlobalNotify list (previously unchecked...)	
    int size = WindowIDs.LargestDefined() + 1;
    for (int ii = 0; ii < size; ii++ ) {

    	if ( WindowIDs[ii] == windowid ) { // Found it!
    	
    	    WindowIDs[ii] = 0;  // remove it
            found_wid = TRUE;   // record we took action
    	}
    }
    return found_wid;
}
//  END: Generic fix for when a Bad Window error occurs : LTXun23173 M.Marquez/V.Greene

void EV_TestProg::setUserMode(EVX_OPERATION_MODE op_mode) {
    userMode = op_mode;
}

EVX_OPERATION_MODE EV_TestProg::getUserMode() {
    return userMode;
}

void EV_TestProg::SetConstraint(int index, EVO_PTConstraint *entry)
{
  CSDef[index] = *entry;
}

EVO_PTConstraint *EV_TestProg::GetCSDefinition(int32 index)
{
  return CSDef[index].dref();
}

void EV_TestProg::NullCSDef(int index) 
{ 
   CSDef[index].SetNull(); 
} 

void EV_TestProg::
UpdateDerivedPrivacy(bool force)
{
    // don't update the privacy settings when HasPrivatePrivacy has not been determine yet.
    // This happens when this is call during the initial test program load.
    if (force == false && HasPrivatePrivacy == -1)
        return;

    // update the derived privacy settubgs
    if (UpdateDerivedPrivacyEnable == true && UserUpdateDerivedPrivacyEnable == true)
        UTL::CalculateDerivedPrivacy();
}



const char* EV_TestProg::GetEvaVersionString() const
{
  return EvaVersionString.dref();
}

void EV_TestProg::assertTestProgData(EVO_TestProgData *& testProgData)
{
        if (testProgDataPtr.IsNull())
            testProgDataPtr = *(EVO_TestProgData::GetTestProgData());

        testProgData = (EVO_TestProgData *)testProgDataPtr.dref();

        return;
};


void EV_TestProg::SetEvaVersionString(const char *str)
{
  EvaVersionString.strcpy(str, BASE_SHMINFO);
}

BaseSymbol* EV_TestProg::GetFirstObjectInEva()
{
  return FirstObjectInEva.dref();
}

void EV_TestProg::SetFirstObjectInEva(BaseSymbol &top)
{
   TR_DEBUG2( TESTPROG_SUPPORT, BIT_20, 0,
              "EV_TestProg::SetFirstObjectInEva() -- Prev<%x,%s>",
              &top, top.GetFullName() );
  FirstObjectInEva = top;
}

//------------------------------------------------------------------------------
void EV_TestProg::AppendObjectInEva( BaseSymbol* the_object )
{
   TR_DEBUG3( TESTPROG_SUPPORT, BIT_20, 0,
              "Enter EV_TestProg::AppendObjectInEva( the_object<%x,%s,%s> )",
              the_object,
              ( the_object ? EV_NS( ev_GetTypeStr( the_object->GetType() )) : "" ),
              ( the_object ? EV_NS( the_object->GetFullName() ) : "" ));

   if( the_object == NULL ) return;
   if( the_object->GetType() == EV_TI_PATTERN ) return;
   BaseSymbol* prev = NULL;
   for( BaseSymbol* obj = GetFirstObjectInEva(); obj; obj = obj->GetNextEvaObject() )
      prev = obj;

   if( prev == NULL )
      SetFirstObjectInEva( *the_object );
   else
   {
      prev->SetNextEvaObject( the_object );
      the_object->SetPrevEvaObject( prev );
   }
   TR_DEBUG2( TESTPROG_SUPPORT, BIT_20, 0,
              "Exit  EV_TestProg::AppendObjectInEva() -- Prev<%x,%s>",
              prev, ( prev ? EV_NS( prev->GetFullName() ) : "" ));
} // EV_TestProg::AppendObjectInEva */

EVP_ExecutionMode EV_TestProg::
UnSetFlowNodeExecutionContext ()
{
    int active_section = GetActiveSection ();
    if (ExecCxt[active_section].GetTop () == LastContextSetByPSeq[active_section]) {
        LastContextSetByPSeq[active_section] = -1;
        return ExecCxt[active_section].Pop ();
    } else if (LastContextSetByPSeq[active_section] != -1) {
	EV_ASSERT3 (FALSE, "Execution context does not match up upon entering and exiting of a flow node for section %d. Last entry point of flow node was %d, current exit point is %d.",
		    active_section, LastContextSetByPSeq[active_section], ExecCxt[active_section].GetTop ());
    }
    return ExecCxt[active_section].Peep();
}

void EV_TestProg::
SetChildPid (int pid)
{
    tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
    int index = EV_Children.LargestDefined() + 1;
    EV_Children[index] = pid;
}

void EV_TestProg::
KillChildPid () // kill all children when delete or cache load 
{
    int index = EV_Children.LargestDefined() + 1;
    for (int ii = 0; ii < index; ii++) {
	if (EV_Children[ii] != getpid() && EV_Children[ii] > 0) 
	    kill(EV_Children[ii],SIGINT);
	else if (EV_Children[ii] > 0)
        {
            // is this a request, or a dream, Ivy ?  9-11-96VG
	    // fprintf(stderr,"ev_central kill self\n");
        }
    }
}


/* ********************************************************************** */

int EV_TestProg::
GetTestDomainSetId (ev_TestSectionInfo &NewTestSection, boolean CreateIfNotFound)
{
    int return_test_domain_set_id = EVr_INVALID_TEST_SEGCXT_ID;
    int NumTestDomainSets = TestDomainSets.GetSize ();
    // Start at index 1, as TestDomainSetId > 0
    for (int index = 1; index < NumTestDomainSets; index++) {
	ev_TestSectionInfo &CurrentTestSection = (ev_TestSectionInfo &)TestDomainSets[index];
	if (CurrentTestSection == NewTestSection) {
	    return_test_domain_set_id = index;
	    break;	// out of for (int index = 1; ...) loop
	}
    }
    if ((return_test_domain_set_id == EVr_INVALID_TEST_SEGCXT_ID) && (CreateIfNotFound == TRUE)) {
#if defined (PHASE_EXEC_LIB)
	return_test_domain_set_id = TestDomainSets.FindEmpty (1);	// Start at 1
	(ev_TestSectionInfo &)TestDomainSets[return_test_domain_set_id] = NewTestSection;
	// Download the Domain Set to TPA
	int tpa_num = 0, spare2 = 0, spare3 = 0;
        // PAR UDIG TBD - FX specific, needs update
        //	ev_PT_load_bytes_h (tpa_num, EV_TEST_DOMAIN_SET, return_test_domain_set_id, spare2, spare3, (void*)&NewTestSection, sizeof (ev_TestSectionInfo));
#endif
    }
    return (return_test_domain_set_id);
}

/* ********************************************************************** */

ev_SegmentConfig &EV_TestProg::
GetInstalledBoardConfig ()
{
    return (InstalledBoardConfig);
}


/* ********************************************************************** */

void EV_TestProg::
ClearChildPid () // Clear all child pids after load of TPCache file.
{
    tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
    int index = EV_Children.LargestDefined() + 1;
    for (int ii = 0; ii < index; ii++)
	EV_Children[ii] = 0;
}

boolean EV_TestProg::
CheckChildren()       /* return true when any child exist */
{
    /* read only and not spawnning any process at the moment */
    /* no shm checking is needed here */

    int size = EV_Children.LargestDefined() + 1;
    for (int ii = 0; ii < size; ii++)  {
	if (EV_Children[ii] != 0)  {
	    if  (kill(EV_Children[ii],0) == -1)   // child is not there
                EV_Children[ii] = 0;
	    else {
		return TRUE;
	    }
	}
    }
    return FALSE;

}

// MEM 146032 02-25-2013 
void  EV_TestProg::
SetDoNotify(boolean doit) 
{
  do_notify = doit;
}
// MEM 146032 02-25-2013 
boolean EV_TestProg::
DoNotify()
{
  return do_notify;
}

void EV_TestProg::
Register ()
{
//    tr_check_shm_sem_c tp_check(__FILE__,__LINE__);

    WN.Register (WindowID);
    GlobalRegister(WindowID);
}

void EV_TestProg::
UnRegister ()
{
    //   tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
    
    if ( WN.AmIRegistered(WindowID) ) 
        WN.UnRegister (WindowID);
    
    GlobalUnregister (WindowID);
}

void EV_TestProg::
Notify(int16 p1, int16 p2, int16 p3)
{
  if(DoNotify()) // MEM 146032 02-25-2013 
  {
    WN.Notify(EV_TEST_PROG,p1,p2,p3);
}
}
void EV_TestProg::
Notify(const BaseSymbol* object, int16 p1, int16 p2, int16 p3)
{
  if(object && DoNotify()) // MEM 146032 02-25-2013 
  {
    WN.Notify(BaseSharedObjectPtr(*object), EV_TEST_PROG,p1,p2,p3);
  }
}

void EV_TestProg::
CommandNotify(int16 p1, int16 p2, int16 p3, int16 p4)
{
    WN.Notify(p1,p2,p3,p4);
}

void EV_TestProg::
NotifyForeman(ev_action ,int , int , int , int16 , int16 ,
              int16 , int16 )
{
   return;  // do nothing until Foreman is usable.  // jp
/*
    if (tr_sp->execute_mode == EVx_USING_SIM)
        // no need to notify foreman because it's not there in simulate mode
        return;
    
    exec_msg msg;
    msg.mtype = action;
    msg.p1 = p1;
    msg.p2 = p2;
    msg.p3 = p3;
    msg.param1 = q1;
    msg.param2 = q2;
    msg.param3 = q3;
    msg.param4 = q4;
    msg.sender_id = sender_id;
    msg.command_id = command_id;
    msg.tcid = tr_sp->tcid;
    msg.progno = EV_CURTP->GetProgNumber();
    IPC_MSG  message;
    SOCK_IPC* our_sock = MTP_Client::GetSocket(eForeman);
    STS sts;
    if (our_sock != NULL)
    {
        message.write_msg(our_sock, 1, EV_INTERTOOL, 1, 1, sts);
        if (sts.ok() == TRUE)
            // server closed since last try, so try to reconnect
        {
            boolean syncronous_1 = FALSE;
            message.write_data((void*)&msg, sizeof(message));
            message.write_data((void*)&syncronous_1, sizeof(syncronous_1));
            message.close_write(sts);
        }
    }
*/
}

boolean EV_TestProg::popup_operatorTool_dialog ( ot_dialog_boxes which_dialog, int scroll_to ) // added 10-5-93 VG
{
    if ( tr_sp->OperatorToolWinID != 0 )  // see if operatorTool is up ( non-zero )
    {
	WN.SendEvent( tr_sp->OperatorToolWinID, BaseSharedObjectPtr::SHMNULL(), EV_INTERTOOL, (int16)which_dialog, (int16)scroll_to, -1 );
	return TRUE;  // tell whoever cares, we were able to send message
    }
    else
	return FALSE; // tell whoever OperatorTool is not up, no message
}

/****************  File Operations  ******************/
const char *EV_TestProg::
GetDir()
{
  EVO_TestProgData *testProgData = NULL;

  assertTestProgData(testProgData);

  return testProgData->GetFileName();
}

void EV_TestProg::
SetDir(const char *dir)
{
  EVO_TestProgData *testProgData = NULL;

  assertTestProgData(testProgData);

  testProgData->SetFileName(dir);    
}

const char *EV_TestProg::
GetProgName()
{
  EVO_TestProgData *testProgData = NULL;

  assertTestProgData(testProgData);

  return testProgData->GetProgName();
}

void EV_TestProg::
SetProgName(const char *name)
{
  EVO_TestProgData *testProgData = NULL;

  assertTestProgData(testProgData);

  testProgData->SetProgName(name);
}

EV_TESTPROGSTATE EV_TestProg::
GetState()
{
    //tr_check_shm_sem_c tp_check(__FILE__,__LINE__); // COMMENTED OUT 4/27/92 jrw
    return State;
}


// SetState was used in enVision as a way to update to operatorTool.
// Now in enV++ a new state mechanism is implelemted (EVXStateNotification).
// enVision also uses a cache copy of state to determine current state.
// If enVision needs to know the current state then implement 
// new states using SetState.  The EVXStateNotification does not cache
// the state.  If the state is not needed tob e cached then use
// EVXStateNotification directly.
void EV_TestProg::
SetState(EV_TESTPROGSTATE state )
{
    //tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
    State = state;

    //Send EVXStateNotification for the following states
    switch (state) {
    case EV_TP_RUNNING:
      EVXStateNotification(EVX_PROGRAM_RUNNING, "Program Running");
      break;
    case EV_TP_READY:
      EVXStateNotification(EVX_PROGRAM_READY, "Program Ready");
      break;
    case EV_TP_CALIBRATING:
      EVXStateNotification(EVX_PROGRAM_CALIBRATING, "FocusCal");
      break;
    case EV_TP_PATLOADING:
      EVXStateNotification(EVX_PROGRAM_PATLOADING, "Loading Pattern");
      break;
    case EV_TP_RESOLVING:
      EVXStateNotification(EVX_PROGRAM_RESOLVING, "Resolving Timing");
      break;
    case EV_TP_CALFILE_LOAD:
      EVXStateNotification(EVX_PROGRAM_CALFILE_LOAD, "Loading Calfile");
      break;
    case EV_TP_CALFILE_SAVE:
      EVXStateNotification(EVX_PROGRAM_CALFILE_SAVE, "Saving Calfile");
      break;
    case EV_TP_TRANSLATING:
      EVXStateNotification(EVX_PROGRAM_TRANSLATING, "Translating Patterns");
      break;
    case EV_TP_VALIDATING:
      EVXStateNotification(EVX_PROGRAM_VALIDATING, "Program Validation");
      break;
    case EV_TP_CADENCE_BREAK:
	EVXStateNotification(EVX_AT_CADENCE_BREAKPOINT, "");
	break;
    case EV_TP_LIBCOMPILING:
      EVXStateNotification(EVX_PROGRAM_LIBCOMPILING, "Building Libraries");
      break;
    case EV_TP_PATCOMPILING:
      EVXStateNotification(EVX_PROGRAM_PATCOMPILING, "Building Patterns");
      break;
    case EV_TP_BREAK:
    {
        std::string buff;
        int kludge = BreakId;
        if (GetBlockBreakpointIsStopped() == false)
            buff = "At Breakpoint " + std::to_string(kludge);
        else
        {
            if (BreakStack[BreakStackSize].dref() != nullptr)
            {
                std::string breakStackInfo = std::string(BreakStack[BreakStackSize].dref());
                std::stringstream strm(breakStackInfo);
                std::string line;
                while (std::getline(strm, line, '\n'))
                {
                    // The string "Break in" is dependent on UUT_Block::BreakIfEnabled API
                    // where the string is generated and Ghost.cxx::EV_BreakPoint appends it and is placed into BreakStack
                    if (line.find("Break in") != std::string::npos)
                    {
                        buff = line;
                        break;
                    }
                }
            }
            if (buff.empty())
                buff = "At Breakpoint " + std::to_string(kludge);
        }
        EVXStateNotification(EVX_AT_EVX_BREAKPOINT, buff.c_str());
      break;
    } 
    default:
      break;
    }
}

boolean EV_TestProg::
AtBreakPoint() const
{
    return IsAtBreakpoint;
}

void EV_TestProg::
SetAtBreakPoint(boolean state, bool fromIdeDebug)
{
    bool oldState = IsAtBreakpoint;
    IsAtBreakpoint = state;
#if defined (PHASE_EXEC_LIB)
    if (!fromIdeDebug && state != oldState)
    {
        if (state)
            LTXC::RunTime::PluginManager::GetInstance()->ProcessEvent(LTXC::RunTime::PLUGIN_EVENT_PROGRAM_ENTER_BREAKPOINT);
        else
            LTXC::RunTime::PluginManager::GetInstance()->ProcessEvent(LTXC::RunTime::PLUGIN_EVENT_PROGRAM_LEAVE_BREAKPOINT);
    }
#endif
}

void EV_TestProg::
NotifyState()
{
    Notify(EV_TP_NT_SHOW_STATE,0,0);
}

void EV_TestProg::
NotifyState(EV_TESTPROGSTATE state)
{
    if (state != State) {
        SetState(state);
        Notify (EV_TP_NT_SHOW_STATE,state,0);
        NotifyForeman (EV_WINDOW_NOTIFY, EV_TP_NT_SHOW_STATE, state, 0, 0, 0, 0, 0);
    }
}


int32 EV_TestProg::
GetCurSerial(ev_SiteNumber site)
{ 
    EVO_TestProgData *testProgData = NULL;

    assertTestProgData(testProgData);

    return testProgData->GetCurSerial(OverallSelectedSites, site);
}

void EV_TestProg::
SetCurSerial (int32 start)
{
    EVO_TestProgData *testProgData = NULL;

    assertTestProgData(testProgData);

    testProgData->SetCurSerial(start, OverallSelectedSites);

    BaseSymbol *obj_list[8192];
    int NumBins =  EV_GetObjectPtrList (obj_list, 8192, EV_BIN);
    for (int ii = 0; ii < NumBins; ii++) {
        EVO_Bin *BinPtr = (EVO_Bin *) obj_list[ii];
        tr_assert (BinPtr != NULL);
        BinPtr -> ResetLastSerialCount ();
    }
}

int32 EV_TestProg::
GetNextSerial(ev_SiteNumber site)
{
  EVO_TestProgData *testProgData = NULL;

  assertTestProgData(testProgData);

  return testProgData->GetNextSerial(site);
}

void EV_TestProg::
SetNextSerial (int32 start)
{
  WNQueue bogus(__FILE__, __LINE__);
  EVO_TestProgData *testProgData = NULL;

  assertTestProgData(testProgData);

  testProgData->SetNextSerial(start, OverallLoadedSites, OverallSelectedSites);
}

// This function moves NextSerial to CurSiteSerial 
// This only will get called for test and not for retest.
// On retest CurSiteSerial stays the same.
void EV_TestProg::
UpdateSerial()
{
  EVO_TestProgData *testProgData = NULL;

  assertTestProgData(testProgData);

  testProgData->UpdateSerial(OverallSelectedSites);
}

void EV_TestProg::
DecrementCounts ()
{
    EVO_Flow* flow = (EVO_Flow *)GetActiveNewFlow();
    ev_SiteIterator Iter (&OverallSelectedSites);

    EVO_TestProgData *testProgData = NULL;

    assertTestProgData(testProgData);

    for (ev_SiteNumber site = Iter.Start (); Iter.Done () == FALSE; site = Iter.Next ()) {
	const EVO_Bin *SiteBin = NULL;
	if (SelectedSites.IsSiteSet(site)) { // only adjust counts for this modoule.
	    if ((SiteBin = flow -> GetBin (site)) != NULL) {
		boolean PassBin = (SiteBin -> GetBinType () == EVB_PASS) ? TRUE : FALSE;
		if (PassBin) {
		    testProgData->DecrementTotalPass(site);
		    testProgData->DecrementTotalPass(0);	/* Totals of all sites */
		}
		else {
		    testProgData->DecrementTotalFail(site);
		    testProgData->DecrementTotalFail(0);	/* Totals of all sites */
		}
		EVO_Bin *non_const_bin_ptr = (EVO_Bin *) SiteBin;
		non_const_bin_ptr -> DecPerSiteCount (site);
	    }
	}
    }
    // BaseSymbol *obj_list[8192];
    // int NumBins =  EV_GetObjectPtrList (obj_list, 8192, EV_BIN);
    // for (int ii = 0; ii < NumBins; ii++) {
    //EVO_Bin *BinPtr = (EVO_Bin *) obj_list[ii];
    //	tr_assert (BinPtr != NULL);
    //	BinPtr -> DecPerSiteCount ();
    // }
}

void EV_TestProg::
IncrementCounts ()
{
    EVO_Flow* flow = (EVO_Flow *)GetActiveNewFlow();
    ev_SiteIterator Iter (&OverallSelectedSites);
    ev_SiteNumber site;

    EVO_TestProgData *testProgData = NULL;

    assertTestProgData(testProgData);

    /*  If we bin the part then NextSerialNum = CurSerialNum + 1  */
    int max = 0;
    for (site = Iter.Start (); Iter.Done () == FALSE; site = Iter.Next ())
	{
	    int cur_ser = GetCurSerial(site);
	    if (cur_ser > max) 
		max = cur_ser;
	}
    max++;
    NextSerialToUse = max > NextSerialToUse ? max : NextSerialToUse; // LTXun25875
    max = NextSerialToUse;
    


    for (site = Iter.Start (); Iter.Done () == FALSE; site = Iter.Next ()) {
	const EVO_Bin *SiteBin=NULL;
	if (SelectedSites.IsSiteSet(site)) {
	    if (flow != NULL) {
		if ((SiteBin = flow -> GetBin (site)) != NULL) {
		    boolean PassBin = (SiteBin -> GetBinType () == EVB_PASS) ? TRUE : FALSE;
		    if (PassBin) {
			testProgData->IncrementTotalPass(site);
			testProgData->IncrementTotalPass(0);	/* Totals of all sites */
		    }
		    else {
			testProgData->IncrementTotalFail(site);
			testProgData->IncrementTotalFail(0);	/* Totals of all sites */
		    }
		}
	    }
	}
	testProgData->AssignNextSerial(max++, site);
    }
}


void EV_TestProg::
SetNextSerialToUse (int num)
{
  NextSerialToUse = num;
}


int EV_TestProg::
GetNextSerialToUse ()
{
  return NextSerialToUse;
}


// This function is called by Ev_exec after a test is finished, it
// needs to check which site has a good bin
// 2-17-95 .MED.	Updated to increment TotalPass and TotalFail
void EV_TestProg::
IncrementNextSerial() 
{
    int max = 0;
    ev_SiteIterator Iter (&OverallSelectedSites);
    ev_SiteNumber site;

    /*  If we bin the part then NextSerialNum = CurSerialNum + 1  */
    for (site = Iter.Start (); Iter.Done () == FALSE; site = Iter.Next ())
    {
	int cur_ser = GetCurSerial(site);
        if (cur_ser > max) 
	    max = cur_ser;
    }
    max++;
    NextSerialToUse = max > NextSerialToUse ? max : NextSerialToUse; // LTXun25875
    max = NextSerialToUse;

    EVO_Flow* flow = (EVO_Flow *)GetActiveNewFlow();

    EVO_TestProgData *testProgData = NULL;

    assertTestProgData(testProgData);

    for (site = Iter.Start (); Iter.Done () == FALSE; site = Iter.Next ()) {
        /* NewFlow
           1. pass good_sites[ii] to ActiveNewFlow to get Bin object
           2. if not SHMNULL, do following
           3. else ii++
        */
	const EVO_Bin *SiteBin=NULL;
	if (SelectedSites.IsSiteSet(site)) {
	    if (flow != NULL) {
		if ((SiteBin = flow -> GetBin (site)) != NULL) {
		    boolean PassBin = (SiteBin -> GetBinType () == EVB_PASS) ? TRUE : FALSE;
		    if (PassBin) {
			testProgData->IncrementTotalPass(site);
			testProgData->IncrementTotalPass(0);	/* Totals of all sites */
		    }
		    else {
			testProgData->IncrementTotalFail(site);
			testProgData->IncrementTotalFail(0);	/* Totals of all sites */
		    }
		}
	    }
	}
	testProgData->AssignNextSerial(max++, site);
    }
}

void EV_TestProg::
SetExec(EV_EXECMODE mode)
{
//    tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
    ExecMode = mode;
}

int32 EV_TestProg::
GetLoopNum()
{
  EVO_TestProgData *testProgData = NULL;

  assertTestProgData(testProgData);

  return testProgData->GetLoopNum();
}

int EV_TestProg::
GetHead()
{
  //    tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
  EVO_TestProgData *testProgData = NULL;
 
  assertTestProgData(testProgData);
 
  return testProgData->GetHead();
}

void EV_TestProg::
SetHead(int test_head)
{
  //   tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
  EVO_TestProgData *testProgData = NULL;

  assertTestProgData(testProgData);

  testProgData->SetHead(test_head);    
}

int EV_TestProg::
GetDoTestFilter()
{
    return DoTestFilter;
}

void EV_TestProg::
SetDoTestFilter(int num)
{
    DoTestFilter = num;
}

/******************  Lot Information  *****************/
const char * EV_TestProg::
GetDevice()
{
  EVO_TestProgData *testProgData = NULL;

  assertTestProgData(testProgData);

  return testProgData->GetDevice();
}

void EV_TestProg::
SetDevice(const char* dev)
{
  EVO_TestProgData *testProgData = NULL;

  assertTestProgData(testProgData);

  testProgData->SetDevice(dev);

  LTXC::UBI::Events::SendChangedEvent((EVO_TestProgData *)testProgDataPtr.dref());
}


int32 EV_TestProg::
GetFirstSerial(ev_SiteNumber site)
{ 
  EVO_TestProgData *testProgData = NULL;

  assertTestProgData(testProgData);

  return testProgData->GetFirstSerial(site);
}

void EV_TestProg::
SetFirstSerial(int32 s, ev_SiteNumber site)
{
  EVO_TestProgData *testProgData = NULL;

  assertTestProgData(testProgData);

  testProgData->SetFirstSerial(s, site);    
}

const char* EV_TestProg::                
GetLotId()
{
  EVO_TestProgData *testProgData = NULL;

  assertTestProgData(testProgData);

  return testProgData->GetLotId();
}

void  EV_TestProg::     
SetLotId(const char *lotid)
{
  EVO_TestProgData *testProgData = NULL;

  assertTestProgData(testProgData);

  testProgData->SetLotId(lotid);

  EVXStateNotification(EVX_PROGRAM_LOT_ID_CHANGE, lotid);	

  LTXC::UBI::Events::SendChangedEvent((EVO_TestProgData *)testProgDataPtr.dref());
}

const char* EV_TestProg::
GetNextLotId()
{
  EVO_TestProgData *testProgData = NULL;

  assertTestProgData(testProgData);

  return testProgData->GetNextLotId();
} // end GetNextLotId ...

void EV_TestProg::
SetNextLotId(const char *lotid)
{
  EVO_TestProgData *testProgData = NULL;

  assertTestProgData(testProgData);

  testProgData->SetNextLotId(lotid);
} // end SetNextLotId ...

void EV_TestProg::
UpdateLotId()
{
  EVO_TestProgData *testProgData = NULL;

  assertTestProgData(testProgData);

  testProgData->UpdateLotId();
} // end UpdateLotId ...

const char*  EV_TestProg::               
GetSublotId()
{
  EVO_TestProgData *testProgData = NULL;

  assertTestProgData(testProgData);

  return testProgData->GetSublotId();
}

void EV_TestProg::                 
SetSublotId(const char *sublotid)
{
  EVO_TestProgData *testProgData = NULL;

  assertTestProgData(testProgData);

  testProgData->SetSublotId(sublotid);

  EVXStateNotification(EVX_PROGRAM_SUBLOT_ID_CHANGE, sublotid);	

  LTXC::UBI::Events::SendChangedEvent((EVO_TestProgData *)testProgDataPtr.dref());
}

const char*  EV_TestProg::               
GetNextSublotId()
{
  EVO_TestProgData *testProgData = NULL;

  assertTestProgData(testProgData);

  return testProgData->GetNextSublotId();
}

void EV_TestProg::                 
SetNextSublotId(const char *sublotid)
{
  EVO_TestProgData *testProgData = NULL;

  assertTestProgData(testProgData);

  testProgData->SetNextSublotId(sublotid);
}

struct EV_LOTSTATUS EV_TestProg::  
GetLotStatus()
{
  EVO_TestProgData *testProgData = NULL;

  assertTestProgData(testProgData);

  return testProgData->GetLotStatus();
}

void EV_TestProg::                 
SetLotStatus(struct EV_LOTSTATUS st)
{
  EVO_TestProgData *testProgData = NULL;

  assertTestProgData(testProgData);

  testProgData->SetLotStatus(st);
}

const char *EV_TestProg::  
GetLotStatusTest()
{
  EVO_TestProgData *testProgData = NULL;
  assertTestProgData(testProgData);
  return testProgData->GetLotStatusTest();
}

void EV_TestProg::                 
SetLotStatusTest(const char *str)
{
  EVO_TestProgData *testProgData = NULL;
  assertTestProgData(testProgData);
  testProgData->SetLotStatusTest(str);
}

const char* EV_TestProg::                 
GetCadenceFilePath() const
{
   return cadenceFilePath.GetString();
} 

void EV_TestProg::
SetLotStatusToUnknown()
{
    struct EV_LOTSTATUS st;

    st.test = EV_UNKNOWN_TEST;
    st.burn = EV_UNKNOWN_BURN;
    SetLotStatus(st);
}

const char * EV_TestProg::               
GetLotDesc()
{
  EVO_TestProgData *testProgData = NULL;

  assertTestProgData(testProgData);

  return testProgData->GetLotDesc();
}

void EV_TestProg::                 
SetLotDesc(const char * d)
{
  EVO_TestProgData *testProgData = NULL;

  assertTestProgData(testProgData);

  testProgData->SetLotDesc(d);
}

const char* EV_TestProg::                
GetProdId()
{
  EVO_TestProgData *testProgData = NULL;

  assertTestProgData(testProgData);

  return testProgData->GetProdId();
}

void EV_TestProg::                 
SetProdId(const char *prodid)
{
  EVO_TestProgData *testProgData = NULL;

  assertTestProgData(testProgData);

  testProgData->SetProdId(prodid);
}

const char* EV_TestProg::                
GetFabId()
{
  EVO_TestProgData *testProgData = NULL;

  assertTestProgData(testProgData);

  return testProgData->GetFabId();
}

void  EV_TestProg::                 
SetFabId(const char *fabid)
{
  EVO_TestProgData *testProgData = NULL;

  assertTestProgData(testProgData);

  testProgData->SetFabId(fabid);
}

const char* EV_TestProg::                
GetNextFabId()
{
  EVO_TestProgData *testProgData = NULL;

  assertTestProgData(testProgData);

  return testProgData->GetNextFabId();
}

void  EV_TestProg::                 
SetNextFabId(const char *fabid)
{
  EVO_TestProgData *testProgData = NULL;

  assertTestProgData(testProgData);

  testProgData->SetNextFabId(fabid);
}

const char*  EV_TestProg::                
GetWaferId()
{
  EVO_TestProgData *testProgData = NULL;

  assertTestProgData(testProgData);

  return testProgData->GetWaferId();
}

void  EV_TestProg::                 
SetWaferId(const char *waferid)
{
  EVO_TestProgData *testProgData = NULL;

  assertTestProgData(testProgData);

  testProgData->SetWaferId(waferid);
}

const char*  EV_TestProg::                
GetNextWaferId()
{
  EVO_TestProgData *testProgData = NULL;

  assertTestProgData(testProgData);

  return testProgData->GetNextWaferId();
}

void  EV_TestProg::                 
SetNextWaferId(const char *waferid)
{
  EVO_TestProgData *testProgData = NULL;

  assertTestProgData(testProgData);

  testProgData->SetNextWaferId(waferid);
}

void EV_TestProg::
UpdateWaferId()
{
  EVO_TestProgData *testProgData = NULL;

  assertTestProgData(testProgData);

  testProgData->UpdateWaferId();
} // end UpdateWaferId ...

void EV_TestProg::
IncrementNextWaferId()
{
   if (CheckModeControl(EVG_NoWaferIncrement))
       return;

   EVO_TestProgData *testProgData = NULL;

   assertTestProgData(testProgData);


   const char *ANewWaferId = GetNextWaferId();
   if (ANewWaferId == NULL)
     return;

   bool waferIdSet = false;
   char* NewWaferId = strdup( ANewWaferId );
   char *BigWaferId = new char[strlen(NewWaferId)+2];
  
   if (!(NewWaferId == NULL || NewWaferId[0] == '\0'))
   { //waferid has valid string
      int waferidlength = strlen(NewWaferId);
      int currentchar = waferidlength - 1;
      boolean carry_flag = TRUE;
      while ((NewWaferId[currentchar]>='0' && NewWaferId[currentchar]<='9')
         || (NewWaferId[currentchar]>='A' && NewWaferId[currentchar]<='Z')
         || (NewWaferId[currentchar]>='a' && NewWaferId[currentchar]<='z'))
      { //alphanumeric wafer id so increment
         if (carry_flag == TRUE)
         { // increment waferid
            switch (NewWaferId[currentchar])
            {
               case 'Z':
                 NewWaferId[currentchar] = 'A';
                 carry_flag = TRUE;
                 break;
               case 'z':
                 NewWaferId[currentchar] = 'a';
                 carry_flag = TRUE;
                 break;
               case '9':
                 NewWaferId[currentchar] = '0';
                 carry_flag = TRUE;
                 break;
               default:
                 NewWaferId[currentchar] ++;
                 carry_flag = FALSE;
                 break;
            } 
            currentchar --;
         }
         if (carry_flag == FALSE)  // waferid is incremented
            break;  // break while loop
         if (currentchar == -1)  //no more room in string
            break;  // break while loop
      } //alphanumeric wafer id so increment

      if (carry_flag == TRUE && currentchar == -1)
      { // ran out of id string so need to create a bigger buffer.
         BigWaferId[0]=NewWaferId[0];
         if(BigWaferId[0] == '0')
           BigWaferId[0] = '1';
         for (int jj=0; jj<=waferidlength; jj++)
            BigWaferId[jj+1] = NewWaferId[jj];  // includes '\0' character
	 SetNextWaferId(BigWaferId); // store new wafer id
	 waferIdSet = true;
      } // ran out of id string so need to create a bigger buffer.
   } //waferid has valid string
   if (waferIdSet == false) {
       SetNextWaferId(NewWaferId);  // store new wafer id
   }
   delete[] BigWaferId;
   if( NewWaferId ) free( NewWaferId );
} // end IncrementWaferId

const char*  EV_TestProg::                
GetPHId()
{
  EVO_TestProgData *testProgData = NULL;

  assertTestProgData(testProgData);

  return testProgData->GetPHId();
}

void  EV_TestProg::                 
SetPHId(const char *PHid)
{
  EVO_TestProgData *testProgData = NULL;

  assertTestProgData(testProgData);

  testProgData->SetPHId(PHid);
}

const char*  EV_TestProg::                
GetNextPHId()
{
  EVO_TestProgData *testProgData = NULL;

  assertTestProgData(testProgData);

  return testProgData->GetNextPHId();
}

void  EV_TestProg::                 
SetNextPHId(const char *PHid)
{
  EVO_TestProgData *testProgData = NULL;

  assertTestProgData(testProgData);

  testProgData->SetNextPHId(PHid);
}

const char*  EV_TestProg::                
GetUser()
{
  // tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
  EVO_TestProgData *testProgData = NULL;

  assertTestProgData(testProgData);

  return testProgData->GetUser();
}

void  EV_TestProg::                 
SetUser(const char *userid)
{
  // tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
  EVO_TestProgData *testProgData = NULL;

  assertTestProgData(testProgData);

  testProgData->SetUser(userid);
}

const char*  EV_TestProg::                
GetOperator()
{
  //    tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
  EVO_TestProgData *testProgData = NULL;

  assertTestProgData(testProgData);

  return testProgData->GetOperator();
}

void  EV_TestProg::                 
SetOperator(const char *op)
{
  //   tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
  EVO_TestProgData *testProgData = NULL;

  assertTestProgData(testProgData);

  testProgData->SetOperator(op);

  EVXStateNotification(EVX_PROGRAM_OPERATOR_CHANGE, op);	

  LTXC::UBI::Events::SendChangedEvent((EVO_TestProgData *)testProgDataPtr.dref());
}

const char*  EV_TestProg::                
GetOpTime()
{
  //  tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
  EVO_TestProgData *testProgData = NULL;

  assertTestProgData(testProgData);

  return testProgData->GetOpTime();
}

void  EV_TestProg::                 
SetOpTime(const char *optime)
{
  // tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
  EVO_TestProgData *testProgData = NULL;

  assertTestProgData(testProgData);

  testProgData->SetOpTime(optime);
}
const char*  EV_TestProg::                
GetLotStartTime()
{
  //  tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
  EVO_TestProgData *testProgData = NULL;

  assertTestProgData(testProgData);

  return testProgData->GetLotStartTime();
}

void  EV_TestProg::                 
SetLotStartTime(const char *lotStartTime)
{
  // tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
  EVO_TestProgData *testProgData = NULL;

  assertTestProgData(testProgData);

  testProgData->SetLotStartTime(lotStartTime);
}

const char*  EV_TestProg::                
GetPartText(ev_SiteNumber site)
{
  //  tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
  EVO_TestProgData *testProgData = NULL;

  assertTestProgData(testProgData);

  return testProgData->GetPartText(site);
}

Expr & EV_TestProg::                
GetPartTextExpr()
{
  //  tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
  EVO_TestProgData *testProgData = NULL;

  assertTestProgData(testProgData);

  return testProgData->GetPartTextExpr();
}

void  EV_TestProg::                 
SetPartText(const char *part_text, ev_SiteNumber site)
{
  // tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
  EVO_TestProgData *testProgData = NULL;

  assertTestProgData(testProgData);

  testProgData->SetPartText(part_text, site);
}

const char*  EV_TestProg::                
GetShift()
{
  //    tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
  EVO_TestProgData *testProgData = NULL;

  assertTestProgData(testProgData);

  return testProgData->GetShift();
}

void  EV_TestProg::                 
SetShift(const char *shift)
{
    //   tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
    EVO_TestProgData *testProgData = NULL;

    assertTestProgData(testProgData);

    testProgData->SetShift(shift);
}

void EV_TestProg::
SetLotRetest(bool enable)
{
    EVO_TestProgData *testProgData = NULL;
    assertTestProgData(testProgData);
    testProgData->SetLotRetest(enable);
}

bool EV_TestProg::
GetLotRetest() const
{
    EVO_TestProgData *testProgData = NULL;
    ((EV_TestProg *)this) -> assertTestProgData(testProgData);
    return testProgData->GetLotRetest();
}

void EV_TestProg::
SetLotRetestBins(const std::vector<int> &bins)
{
    EVO_TestProgData *testProgData = NULL;
    assertTestProgData(testProgData);
    testProgData->SetLotRetestBins(bins);
}

void EV_TestProg::
SetLotRetestBins(const std::vector<std::string> &bins)
{
    EVO_TestProgData *testProgData = NULL;
    assertTestProgData(testProgData);
    testProgData->SetLotRetestBins(bins);
}

const IntArray &EV_TestProg::
GetLotRetestBinNumbers() const
{
    EVO_TestProgData *testProgData = NULL;
    ((EV_TestProg *)this) -> assertTestProgData(testProgData);
    return testProgData->GetLotRetestBinNumbers();
}

const Chrptr1dArray &EV_TestProg::
GetLotRetestBinNames() const
{
    EVO_TestProgData *testProgData = NULL;
    ((EV_TestProg *)this) -> assertTestProgData(testProgData);
    return testProgData->GetLotRetestBinNames();
}

void EV_TestProg::SetOverallWaferCoords(int x, int y, ev_SiteNumber site)
{
    //   tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
    EVO_TestProgData *testProgData = NULL;
    assertTestProgData(testProgData);
    testProgData->SetXOverallWaferCoord(x,site);
    testProgData->SetYOverallWaferCoord(y,site);
    if (SelectedSites.IsSiteSet(site)) {
      testProgData->SetXWaferCoord(x, site);
      testProgData->SetYWaferCoord(y, site);
    }
};

int  EV_TestProg::GetOverallWaferXCoord(ev_SiteNumber site)
{
    //   tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
    EVO_TestProgData *testProgData = NULL;
    assertTestProgData(testProgData);
    return testProgData->GetXOverallWaferCoord(site);
};

int  EV_TestProg::GetOverallWaferYCoord(ev_SiteNumber site)
{
    //   tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
    EVO_TestProgData *testProgData = NULL;
    assertTestProgData(testProgData);
    return testProgData->GetYOverallWaferCoord(site);
};

void EV_TestProg::SetWaferCoords(int x, int y, ev_SiteNumber site)
{
    //   tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
    EVO_TestProgData *testProgData = NULL;
    assertTestProgData(testProgData);
    testProgData->SetXWaferCoord(x,site);
    testProgData->SetYWaferCoord(y,site);
};

int  EV_TestProg::GetWaferXCoord(ev_SiteNumber site)
{
    //   tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
    EVO_TestProgData *testProgData = NULL;
    assertTestProgData(testProgData);
    return testProgData->GetXWaferCoord(site);
};

int  EV_TestProg::GetWaferYCoord(ev_SiteNumber site)
{
    //   tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
    EVO_TestProgData *testProgData = NULL;
    assertTestProgData(testProgData);
    return testProgData->GetYWaferCoord(site);
};

void EV_TestProg::
StartOfWafer()
{
    CommandNotify(EV_START_OF_WAFER);
    EVO_Flow* active_flow = (EVO_Flow *) GetActiveNewFlow();
#if PHASE_EXEC_LIB 
    if ((active_flow) && (active_flow -> GetEntryPoint (EVOF_START_OF_WAFER) != NULL))
    {
	TR_DEBUG2(TEST_SUPPORT,BIT_20,0,
		  "EV_TestProg::StartOfWafer() flow = 0x%X, ep =0x%X", active_flow, 
		  active_flow -> GetEntryPoint (EVOF_START_OF_WAFER) ); 
        EV_CURTP->GetEnabledSites() = EV_CURTP->GetSelectedSites(); //LTXtr07168 6-20-97 VG
	(void) active_flow -> ExecuteEvent ( EVOF_START_OF_WAFER );
    }

    // If we're running from an SUT/EUT, don't send the notification below
    if (LtxUnitTestProgram)
        return;

    // Generate StartOfWafer notification
    GenerateStateNotification *notify = GetStateNotificationPtr();

    STS sts;
    const char *wafer_id = GetWaferId();
    if(notify != NULL)
        {
        sts.clear();
        notify->waferChange(EVX_WAFER_START, wafer_id, sts);
        if(!sts.ok())
            fprintf(stderr, "ERROR EVXStateNotification waferChange: %s\n", sts.msg());
        }
    else
        fprintf(stderr, "ERROR EVXStateNotification cannot generate EVX_WAFER_START StateNotification.\n"); 
#else
    EV_WARNING0(0,"Invoking EV_TestProg::StartOfWafer(), but not from an EXEC_LIB process!\n"
		"The StartOfWafer entrypoint will not be executed!" );
#endif
};

void EV_TestProg::
EndOfWafer()
{
    CommandNotify(EV_END_OF_WAFER);
    EVO_Flow* active_flow = (EVO_Flow*) GetActiveNewFlow();
#if PHASE_EXEC_LIB 
    if ((active_flow) && (active_flow -> GetEntryPoint (EVOF_END_OF_WAFER) != NULL))
    {
	TR_DEBUG2(TEST_SUPPORT,BIT_20,0,
		  "EV_TestProg::EndOfWafer() flow = 0x%X, ep =0x%X", active_flow, 
		  active_flow -> GetEntryPoint (EVOF_END_OF_WAFER) ); 
        EV_CURTP->GetEnabledSites() = EV_CURTP->GetSelectedSites(); //LTXtr07168 6-20-97 VG
       (void) active_flow -> ExecuteEvent ( EVOF_END_OF_WAFER );
    }

    // If we're running from an SUT/EUT, don't send the notification below
    if (LtxUnitTestProgram)
        return;

    // Generate EndOfWafer notification
    GenerateStateNotification *notify = GetStateNotificationPtr();

    STS sts;
    const char *wafer_id = GetWaferId();
    if(notify != NULL)
        {
        sts.clear();
        notify->waferChange(EVX_WAFER_END, wafer_id, sts);
        if(!sts.ok())
            fprintf(stderr, "ERROR EVXStateNotification waferChange: %s\n", sts.msg());
        }
    else
        fprintf(stderr, "ERROR EVXStateNotification cannot generate EVX_WAFER_END StateNotification.\n"); 

    // Generate XML file
    BaseSymbol *wafermap = GetActiveWaferMap();
    if (wafermap != NULL)
    {
        EVO_WaferDescriptor *waferdescrptr = (EVO_WaferDescriptor*)wafermap;

        Expr* expr = waferdescrptr->GetAutoSaveEnableExpr();
        // hnalband: SPR148569 - getting "product_id" and "lot_id".
        const char* product_id = GetProdId();
        const char* lot_id = GetLotId();
        char buffer[256];
        ReportType curRepType = SOFTWARE_BIN; // Only SOFTWARE_BIN - HARDWARE_BIN and PASS_FAIL TBD

        snprintf(buffer, 256, "%s", expr->GetString() ?: "");
        if (strcasecmp ( buffer, "TRUE" ) == 0)
        {
            SharedMemory::lock shmLock;

            std::string strError;
            sprintf(buffer, waferdescrptr->SaveDestination());
            WaferStorage waferStorage(waferdescrptr, buffer);
            
            // hnalband: SPR148569 - passing two more arguments "product_id", "lot_id".    
            if (!waferStorage.SaveInXml(wafer_id, product_id, lot_id, curRepType, strError))
            {
                fprintf(stderr, "%s\n", strError.c_str());
            }
        }
    }
#else
    EV_WARNING0(0,"Invoking EV_TestProg::EndOfWafer(), but not from an EXEC_LIB process!\n"
		"The EndOfWafer entrypoint will not be executed!");
#endif
};

void EV_TestProg::
StartOfLot()
{
    CommandNotify(EV_START_OF_LOT); // Notify clients of EV_START_OF_LOT event
    EVO_Flow* active_flow = (EVO_Flow *) GetActiveNewFlow();
#if PHASE_EXEC_LIB 
    
    // Reset ILQA counters
    ResetQACounters();

    // reset # of tests executed in dlog
    void UTL_ResetDlogNumTestsExecuted();
    UTL_ResetDlogNumTestsExecuted();

    if ((active_flow) && (active_flow -> GetEntryPoint (EVOF_ON_BEGIN_LOT) != NULL))
    {
	TR_DEBUG2(TEST_SUPPORT,BIT_20,0,
		  "EV_TestProg::StartOfLot() flow = 0x%X, ep =0x%X", active_flow, 
		  active_flow -> GetEntryPoint (EVOF_ON_BEGIN_LOT) ); 
        EV_CURTP->GetEnabledSites() = EV_CURTP->GetSelectedSites(); //LTXtr07168 6-20-97 VG
	(void) active_flow -> ExecuteEvent ( EVOF_ON_BEGIN_LOT );
    }

    // If we're running from an SUT/EUT, don't send the notification below
    if (LtxUnitTestProgram)
        return;

    // Generate StartOfLot notification
    GenerateStateNotification *notify = GetStateNotificationPtr();
    
    STS sts;
    const char *lot_id = GetLotId();
    if(notify != NULL)
        {
        sts.clear();
        notify->lotChange(EVX_LOT_START, lot_id, sts);
        if(!sts.ok())
            fprintf(stderr, "ERROR EVXStateNotification lotChange(): %s\n", sts.msg());
        }
    else
        fprintf(stderr, "ERROR EVXStateNotification cannot generate EVX_LOT_START StateNotification.\n");
  
#else
    EV_WARNING0(0,"Invoking EV_TestProg::StartOfLot(), but not from an EXEC_LIB process!\n"
		"The StartOfLot entrypoint will not be executed!" );
#endif
};

void EV_TestProg::
EndOfLot()
{
    this->ResetQACounters(); // Reset ILQA counters at end of lot
    
    UTL_LimitTable *limitTable = static_cast<UTL_LimitTable *>(EV_CURTP->GetActiveLimitTable());
    if (limitTable) limitTable->ResetCounter();

    CommandNotify(EV_END_OF_LOT); // Notify clients of EV_END_OF_LOT event
    EVO_Flow* active_flow = (EVO_Flow*) GetActiveNewFlow();
#if PHASE_EXEC_LIB 
    if ((active_flow) && (active_flow -> GetEntryPoint (EVOF_ON_END_LOT) != NULL))
    {
	TR_DEBUG2(TEST_SUPPORT,BIT_20,0,
		  "EV_TestProg::EndOfLot() flow = 0x%X, ep =0x%X", active_flow, 
		  active_flow -> GetEntryPoint (EVOF_ON_END_LOT) ); 
        EV_CURTP->GetEnabledSites() = EV_CURTP->GetSelectedSites(); //LTXtr07168 6-20-97 VG
       (void) active_flow -> ExecuteEvent ( EVOF_ON_END_LOT );
    }


    // If we're running from an SUT/EUT, don't send the notification below
    if (LtxUnitTestProgram)
        return;

    // Generate EndOfLot notification
    GenerateStateNotification *notify = GetStateNotificationPtr();
    
    STS sts;
    const char *lot_id = GetLotId();
    if(notify != NULL)
        {
        sts.clear();
        notify->lotChange(EVX_LOT_END, lot_id, sts);
        if(!sts.ok())
            fprintf(stderr, "ERROR EVXStateNotification lotChange(): %s\n", sts.msg());
        }
    else
        fprintf(stderr, "ERROR EVXStateNotification cannot generate EVX_LOT_END StateNotification.\n");
#else
    EV_WARNING0(0,"Invoking EV_TestProg::EndOfLot(), but not from an EXEC_LIB process!\n"
		"The EndOfLot entrypoint will not be executed!");
#endif
};


			      /*******  Tester Status  *************/
const char*  EV_TestProg::                
GetTsName()
{
  //  tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
  EVO_TestProgData *testProgData = NULL;

  assertTestProgData(testProgData);

  return testProgData->GetTsName();
}

void  EV_TestProg::                 
SetTsName(const char *tshost)
{
  // tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
  EVO_TestProgData *testProgData = NULL;

  assertTestProgData(testProgData);

  testProgData->SetTsName(tshost);
}

const char*  EV_TestProg::                
GetTcName()
{
  // tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
  EVO_TestProgData *testProgData = NULL;

  assertTestProgData(testProgData);

  return testProgData->GetTcName();
}

void  EV_TestProg::                 
SetTcName(const char *tchost)
{
//    tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
  EVO_TestProgData *testProgData = NULL;

  assertTestProgData(testProgData);

  testProgData->SetTcName(tchost);
}

const char*  EV_TestProg::                
GetTesterType()
{
  //   tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
  EVO_TestProgData *testProgData = NULL;

  assertTestProgData(testProgData);

  return testProgData->GetTesterType();
}

void  EV_TestProg::                 
SetTesterType(const char* testertype)
{
  //  tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
  EVO_TestProgData *testProgData = NULL;

  assertTestProgData(testProgData);

  testProgData->SetTesterType(testertype);
}

const char*  EV_TestProg::                
GetLoadTime()
{
  // tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
  EVO_TestProgData *testProgData = NULL;

  assertTestProgData(testProgData);

  return testProgData->GetLoadTime();
}

EV_RUNMODE  EV_TestProg::     
GetRunMode()
{
    return RunMode;
}

void  EV_TestProg::     
SetRunMode(EV_RUNMODE m)
{
    RunMode = m;
}

                /*******  Performance  *******************/

int32 EV_TestProg::
GetParamCheck()
{
  //    tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
  if (DoParamCheck)
	return PARAM_FORCE_ON;

  EVO_TestProgData *testProgData = NULL;

  assertTestProgData(testProgData);

  return testProgData->GetParamCheck();
}
void EV_TestProg::
SetParamCheck(int32 d)
{
  //   tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
  EVO_TestProgData *testProgData = NULL;

  assertTestProgData(testProgData);

  testProgData->SetParamCheck(d);
}

// This is a global version of the hwoutofdate flag in BaseStatusObj, it lets us know
// that something, somewhere is out of date and the flow needs to be walked to resolve it.
void EV_TestProg::
SetNeedsParamCheck ()
{
    needsParamCheck = TRUE;
}

void EV_TestProg::
ResetNeedsParamCheck ()
{
    needsParamCheck = FALSE;
}

boolean EV_TestProg::
NeedsParamCheck () const
{
    return needsParamCheck;
}

boolean EV_TestProg::
GetFaultCheck()const
{
  //    tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
  EVO_TestProgData *testProgData = NULL;
  EV_TestProg *non_const_this = (EV_TestProg *)this;

  non_const_this->assertTestProgData(testProgData);

  return testProgData->GetFaultCheck();
}

void EV_TestProg::
SetFaultCheck(boolean state)
{
  //   tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
  EVO_TestProgData *testProgData = NULL;

  assertTestProgData(testProgData);

  testProgData->SetFaultCheck(state);
}

boolean EV_TestProg::
GetCheckSpecsOnFlownode() const
{
   Region_Timer rt( "EV_TestProg::GetCheckSpecsOnFlownode", __FILE__, __LINE__, " " );

    EVO_TestProgData *testProgData = NULL;
    EV_TestProg *non_const_this = (EV_TestProg *)this;

    non_const_this->assertTestProgData(testProgData);

    return testProgData->GetCheckSpecsOnFlownode();
}

void EV_TestProg::
SetCheckSpecsOnFlownode(boolean new_value)
{
    EVO_TestProgData *testProgData = NULL;

    assertTestProgData(testProgData);

    testProgData->SetCheckSpecsOnFlownode(new_value);
}

#define EV_MAX_OBJECT_LIST	1024

void EV_TestProg::
SetForcePatternReload(boolean new_value, boolean flow_level_scope)
{
  if (flow_level_scope == FALSE) {
    // This would be much faster than doing the Walk though all Flow nodes, but
    // Mark Deome thinks, we should not set/reset the force_pattern_reload flags for
    // the patterns which are in Flownodes which are not connected.
    // Set force_pattern_reload at global level for the TestProgram
    BaseSymbol *obj_list[EV_MAX_OBJECT_LIST];
    int NumObjects = EV_GetObjectPtrList(obj_list,
					 EV_MAX_OBJECT_LIST,
				     EV_PAT_SETUP, NULL, TRUE);
    for (int ii = 0; ii < NumObjects; ii++)
    {
	// Calling method of PSeq directly instead of going though the flow-walk.
	((EVO_PatSetup *)obj_list[ii])->SetForcePatternReload(new_value);
    }
  }
  else {
    // Set force_pattern_reload_flag as place holder for FlowWalk to access it,
    // via method GetOverridePatternsFlag(). At the end of the flow walk, this
    // flag will be cleared again.
    force_pattern_reload_flag = new_value;
    EVO_Flow* MainFlow = (EVO_Flow*)EV_CURTP->GetActiveNewFlow();
    if (MainFlow != NULL) {
	MainFlow -> Walk (EVg_CHANGE_PATTERN_RELOAD);
    }
    force_pattern_reload_flag = FALSE;
  }
}

boolean EV_TestProg::
GetForcePatternReloadFlag()
{
    return force_pattern_reload_flag;
}

EVP_OverrideMode EV_TestProg::
GetForcePatternReload(boolean flow_level_scope)
{
  if (flow_level_scope == FALSE) {
    // This would be much faster than doing the Walk though all Flow nodes, but
    // Mark Deome thinks, we should not set/reset the force_pattern_reload flags for
    // the patterns which are in Flownodes which are not connected.
    // Set force_pattern_reload at global level for the TestProgram
    EVP_OverrideMode return_value = EVP_NoState;
    BaseSymbol *obj_list[EV_MAX_OBJECT_LIST];

    int NumObjects = EV_GetObjectPtrList(obj_list,
					 EV_MAX_OBJECT_LIST,
				     EV_PAT_SETUP, NULL, TRUE);
    for (int ii = 0; ii < NumObjects; ii++)
    {
	// Calling method of PSeq directly instead of going though the flow-walk.
	return_value = EVP_OverrideMode(return_value | ((EVO_PatSetup *)obj_list[ii])->GetForcePatternReload());
    }
    return return_value;
  }
  else {
    // Clear the force_pattern_reload before starting the flow_walk. During the flow_walk
    // it would call UpdateForcePatternReloadStatus(...) to update this field.
    force_pattern_reload = EVP_NoState;
    EVO_Flow* MainFlow = (EVO_Flow*)EV_CURTP->GetActiveNewFlow();
    if (MainFlow != NULL) {
	MainFlow -> Walk (EVg_GET_PATTERN_RELOAD);
    }
    // If force_pattern_reload is EVP_NoState, means there exist no Patterns in current TestProg
    // so return EVP_OverrideNotDefined instead.
    if (force_pattern_reload == EVP_NoState)
	force_pattern_reload = EVP_OverrideNotDefined;
    return force_pattern_reload;
  }
}

void EV_TestProg::
UpdateForcePatternReloadStatus(EVP_OverrideMode new_value)
{
    force_pattern_reload = EVP_OverrideMode(force_pattern_reload | new_value);
}

void EV_TestProg::
SetSkipPatternLoad(boolean new_value)
{
    skip_pattern_load = new_value;
}

boolean EV_TestProg::
GetSkipPatternLoad()
{
    return skip_pattern_load;
}

/* ***************************************************************************** */

void EV_TestProg::
GenericWalkSetup (ev_GenericWalkServices service, ev_type obj_type)
{
    GenericWalk_Service = service;
    GenericWalk_ObjectType = obj_type;
    GenericWalk_ExecuteFlags = ev_GWE_NoExecPrep;
    // Clear the GenericWalk object list as part of setup
    GenericWalk_ObjectsProcessed.Zap ();
}

void EV_TestProg::
SetGenericWalkExecuteFlags (ev_GenericWalkExecute flags)
{
    GenericWalk_ExecuteFlags = (ev_GenericWalkExecute)(GenericWalk_ExecuteFlags | flags);
}

boolean EV_TestProg::
HasGenericWalkExecuteFlags (ev_GenericWalkExecute flags) const
{
    return (((GenericWalk_ExecuteFlags & flags) != 0) ? TRUE : FALSE);
}

void EV_TestProg::
GenericWalkProcessObject (BaseSymbol *obj)
{
    if (obj != NULL) {
	boolean lProcessObject = FALSE;
	// Excetion for EV_TEST, which will match all Tests (EV_TEST, EV_ETEST and EV_CTEST)
	ev_type obj_type = obj -> GetType ();
	if ((obj_type == GenericWalk_ObjectType)
        ) {
	    if (HasGenericWalkExecuteFlags (ev_GWE_ProcessUniq) == FALSE) {
		lProcessObject = TRUE;
	    }
	    else {
		// Search whether, we have processed the obj earlier
		int ExistingIndex = GenericWalk_ObjectsProcessed.FindPtr (obj);
		if (ExistingIndex == -1) {
		    lProcessObject = TRUE;
		}
	    }
	}
	// If need to process the object, call the Callback method, else continue GenericWalk
	if (lProcessObject == TRUE) {
	    // Add to the list of objects processed
	    int NewObjIndex = GenericWalk_ObjectsProcessed.FindEmpty ();
	    GenericWalk_ObjectsProcessed[NewObjIndex] = obj;
	    // Call the callback method on the object
	    obj -> GenericWalkCallback (GenericWalk_Service);
	}
	else {
	    // Continue with GenericWalk on the object
	    obj -> GenericWalk ();
	}
    }
}

int EV_TestProg::
AllocateTranslationObjID(const TranslationObj *transl_obj)
{
    if (transl_obj != NULL) {
    	int ret = TranslationObjIDs.LargestDefined() + 1;
	TranslationObjIDs[ret] = *transl_obj;
	return ret;
    }
    return -1;
}

TranslationObj *EV_TestProg::
GetTranslationObj(int id) const
{
    if ((id >= 0) && (id < TranslationObjIDs.GetSize())) {
    	return TranslationObjIDs[id].dref();
    }
    return NULL;
}

/* ***************************************************************************** */

int EV_TestProg::
AllocateTIPatternID(const EVO_TIPattern *thread)
{
    if (thread != NULL) {
    	int ret = TIPatternIDs.LargestDefined() + 1;
	TIPatternIDs[ret] = *thread;
	return ret;
    }
    return -1;
}

EVO_TIPattern *EV_TestProg::
GetTIPattern(int id) const
{
    if ((id >= 0) && (id < TIPatternIDs.GetSize())) {
    	return TIPatternIDs[id].dref();
    }
    return NULL;
}

void EV_TestProg::
DeallocateTIPatternID(int id)
{
    if ((id >= 0) && (id < TIPatternIDs.GetSize())) {
        TIPatternIDs[id] = EVO_TIPatternPtr::SHMNULL();
    }
}


/* ***************************************************************************** */

int EV_TestProg::
AllocatePatternLVID(const PatternLV *patlv)
{
    if (patlv != NULL) {
    	int ret = PatternLVIDs.LargestDefined() + 1;
	PatternLVIDs[ret] = *patlv;
	return ret;
    }
    return -1;
}

PatternLV *EV_TestProg::
GetPatternLV(int id) const
{
    if ((id >= 0) && (id < PatternLVIDs.GetSize())) {
    	return PatternLVIDs[id].dref();
    }
    return NULL;
}

void EV_TestProg::
DeallocatePatternLVID(int id)
{
    if ((id >= 0) && (id < PatternLVIDs.GetSize())) {
        PatternLVIDs[id] = PatternLVPtr::SHMNULL();
    }
}



/* ***************************************************************************** */

void EV_TestProg::
SetPatternPid (int pid, BaseStatusObj *pat)
{
    if ((pid >= 0) && (pat != NULL))
	PatternPIDs[pid] = *pat;
}
BaseStatusObj *EV_TestProg::
GetPatternPid (int pid)
{
    if ((pid >= 0) && (pid < PatternPIDs.GetSize ()))
	return PatternPIDs[pid].dref ();
    return NULL;
}

int EV_TestProg::
NumPatternPid () const
{
    return PatternPIDs.LargestDefined () + 1;
}


/* ***************************************************************************** */

//
//

//
// Allocate and Alias Map ID for the AliasMap object specified
//
int EV_TestProg::AllocateAliasMapID(const UNO_AliasMap *aliasMap)
{
    if (aliasMap != NULL) {
        int aliasMapID = AliasMaps.LargestDefined() + 1;
        AliasMaps[aliasMapID] = *aliasMap;
        return aliasMapID;
    }
    return -1;
}

//
// UDIG: Get an Alias Map by ID.
//
UNO_AliasMap *EV_TestProg::GetAliasMap(int id) const
{
    if ((id >= 0) && (id < AliasMaps.GetSize())) {
        return AliasMaps[id].dref();
    }
    return NULL;
}

//
// Deallocate the specified Alias Map ID.
//
void EV_TestProg::DeallocateAliasMapID(int aliasMapID)
{
    if ((aliasMapID >= 0) && (aliasMapID < AliasMaps.GetSize())) {
        AliasMaps[aliasMapID] = UNO_AliasMapPtr::SHMNULL();
    }
}

/* ***************************************************************************** */

void EV_TestProg::
ResetPinInfo(int num_pins, int max_site)
{
    if ((num_pins > 0) && (max_site > 0)) {
        PinFlagP.PreSize(num_pins);
        CSIndexP.PreSize(num_pins);
        PinLogP.PreSize(max_site + 1, num_pins);
        for (int pin_index = 0; pin_index < num_pins; pin_index++) {
            PinFlagP[pin_index] = 0;
    	    for (int site_index = 0; site_index <= max_site; site_index++)
                PinLogP[site_index][pin_index] = EV_NULL_CONFIG;
            CSIndexP[pin_index] = 0;			// default to hw constraints
        }
    }
}

                /*******  Tester Resource Configuration **/

void EV_TestProg::
SetPinLogP(int32 pgid, int32 value, ev_SiteNumber site)
{
    if (IS_PIN (pgid)) {
        int instance = evX_ResourceInstance(ev_TesterResource(value));
    	PinLogP[site][pgid] = (instance >= 0) ? instance : value;  // load tester channel
        int type = evX_ResourceType (ev_TesterResource(value));
	if (type < ev_MaxResourceType) {
	    EV_PinResourceFlags ResFlags = GetPinResourceFlags(pgid);
            ResFlags.SetBit(type);
    	SetPinResourceFlags (pgid, ResFlags);
        }
		SetTCLocP( evX_ResourceInstance( (ev_TesterResource)value ), pgid, (int32)site);  
    }
}

//------------------------------------------------------------------------------
EVO_PTConstraint* EV_TestProg::GetConstraint( int32 pgid )
{
   int index = GetCSIndex( pgid );
   if(( 0 <= index ) && ( index <= GetCSSize() ))
      return CSDef[ index ].dref();
   return NULL;
}
//------------------------------------------------------------------------------

void EV_TestProg::
ResetResourceLookup ()
{
    ResourceLookup.Zap ();
    SetupInfo.Zap ();
    PinFlagP.Zap ();
    PinFlagG.Zap ();
    CSIndexP.Zap ();
    CSIndexG.Zap ();
    int num = PinLogP.LargestDefined();
    for (int site_index = 0; site_index <= num; site_index++)
	PinLogP[site_index].Zap ();
    PinLogG.Zap ();
    TCLocP.Zap ();
    Pin_PinAttrArray.Zap ();
    PinGroup_PinAttrArray.Zap ();
#if defined(PHASE_EXEC_LIB)
//    tr_pin_map (ev_NoSite, NULL, 0, NULL, 0);	// Send notification to TPA to also reset ResourceLookup
#endif
}


BaseSymbol *EV_TestProg::
GetSetupFunc (const EV_Pgid &pgid)
{
    if (pgid.IsPin ()) {
	int pin = (int) pgid;
        if (pin < SetupInfo.GetSize ())
	    return SetupInfo[pin].dref ();
    }
    return NULL;
}

void EV_TestProg::
SetResourceFlags (int pin, int flags)
{
    if (EV_Pgid (pin).IsPin ()) 
	SetupFlags[pin] = flags;
}

int EV_TestProg::
GetResourceFlags (int pin)
{
    if (EV_Pgid (pin).IsPin ())
	return SetupFlags[pin];
    return 0;
}

void EV_TestProg::
SetPinResourceFlags (int pin, const EV_PinResourceFlags &Res)
{
    EV_Pgid pgid = pin;
    if (pgid.IsPin ())
	PinResFlagP[pin] = Res;
    else if (pgid.IsGroup ())
	PinResFlagG[(pin - EV_GROUP_START)] = Res;
}

void EV_TestProg::
SetPecResourceFlags (int pin, const EV_PecResourceFlags &Res)
{
    EV_Pgid pgid = pin;
    if (pgid.IsPin ())
	PecResFlagP[pin] = Res;
    else if (pgid.IsGroup ())
	PecResFlagG[(pin - EV_GROUP_START)] = Res;
}

static EV_PinResourceFlags ev_NilResourceFlags;
static EV_PecResourceFlags ev_NilPecResourceFlags;

EV_PinResourceFlags &EV_TestProg::
GetPinResourceFlags (int pin)
{
    EV_Pgid pgid = pin;
    if (pgid.IsPin ())
	return PinResFlagP[pin];
    if (pgid.IsGroup ())
	return PinResFlagG[(pin - EV_GROUP_START)];
    return ev_NilResourceFlags;
}

EV_PecResourceFlags &EV_TestProg::
GetPecResourceFlags (int pin)
{
    EV_Pgid pgid = pin;
    if (pgid.IsPin ())
	return PecResFlagP[pin];
    if (pgid.IsGroup ())
	return PecResFlagG[(pin - EV_GROUP_START)];
    return ev_NilPecResourceFlags;
}

void EV_TestProg::
SetFLMYResource (ev_TesterResource Res, bool user_flmy_resource)
{
    if (user_flmy_resource == true) {
	UserFLMYRes = Res;
    } // if (user_flmy_resource == true)
    else {
	FLMYRes = Res;
    } // else part of if (user_flmy_resource == true)
} // EV_TestProg::SetFLMYResource ()

ev_TesterResource EV_TestProg::
GetFLMYResource (bool user_flmy_resource)
{
    ev_TesterResource return_value = (user_flmy_resource == true) ? UserFLMYRes : FLMYRes;
    return (return_value);
} // EV_TestProg::GetFLMYResource ()

                /*******  Comments  ***********************/
const char* EV_TestProg::
GetDlgHeader()
{
  //  tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
  EVO_TestProgData *testProgData = NULL;

  assertTestProgData(testProgData);

  return testProgData->GetDlgHeader();
}

void EV_TestProg::
SetDlgHeader(const char* s)
{
   // tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
  EVO_TestProgData *testProgData = NULL;

  assertTestProgData(testProgData);

  testProgData->SetDlgHeader(s);
}

const char* EV_TestProg::
GetDlgComment()
{
  //  tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
  EVO_TestProgData *testProgData = NULL;

  assertTestProgData(testProgData);

  return testProgData->GetDlgComment();
}

void EV_TestProg::
SetDlgComment(const char* s)
{
  //  tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
  EVO_TestProgData *testProgData = NULL;

  assertTestProgData(testProgData);

  testProgData->SetDlgComment(s);
}

                /*******  Summary  ***********************/

boolean  EV_TestProg::              
GetUpdateFinal(ev_SiteNumber site)
{
    EVO_TestProgData *testProgData = NULL;

    assertTestProgData(testProgData);

    return testProgData->GetUpdateFinal(site);
}

void  EV_TestProg::                 
SetUpdateFinal(boolean b,ev_SiteNumber site)
{
    EVO_TestProgData *testProgData = NULL;

    assertTestProgData(testProgData);

    testProgData->SetUpdateFinal(b, site);
}

boolean  EV_TestProg::              
GetClearPartial(ev_SiteNumber site)
{
    EVO_TestProgData *testProgData = NULL;

    assertTestProgData(testProgData);

    return testProgData->GetClearPartial(site);
}

void  EV_TestProg::                 
SetClearPartial(boolean b, ev_SiteNumber site)
{
    EVO_TestProgData *testProgData = NULL;

    assertTestProgData(testProgData);

    testProgData->SetClearPartial(b, site);
}

void  EV_TestProg::                 
SetClearFinal(boolean b,ev_SiteNumber site)
{
    EVO_TestProgData *testProgData = NULL;

    assertTestProgData(testProgData);

    testProgData->SetClearFinal(b, site);
}

boolean  EV_TestProg::              
GetClearFinal(ev_SiteNumber site)
{
    EVO_TestProgData *testProgData = NULL;

    assertTestProgData(testProgData);

    return testProgData->GetClearFinal(site);
}

void EV_TestProg::                 
SummaryNotify( ev_summary_param1 sum_event ) // 105275
{
  // lets any registered bintools know that there
  // are new bin counts.
  Notify( EXEC_SUMMARY, sum_event, 0);
}

void  EV_TestProg::                 
SetUpdateBreakout(boolean b)
{
    EVO_TestProgData *testProgData = NULL;

    assertTestProgData(testProgData);

    testProgData->SetSummaryBySite(b);
}

boolean  EV_TestProg::              
GetUpdateBreakout()
{
    EVO_TestProgData *testProgData = NULL;

    assertTestProgData(testProgData);

    return testProgData->GetSummaryBySite();
}


const char*  EV_TestProg::                
GetSumHeader()
{
    //   tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
    EVO_TestProgData *testProgData = NULL;

    assertTestProgData(testProgData);

    return testProgData->GetSumHeader();
}

void  EV_TestProg::                 
SetSumHeader(const char *s)
{
    //    tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
    EVO_TestProgData *testProgData = NULL;

    assertTestProgData(testProgData);

    testProgData->SetSumHeader(s);
}

const char*  EV_TestProg::                
GetSumComment()
{
    //   tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
    EVO_TestProgData *testProgData = NULL;

    assertTestProgData(testProgData);

    return testProgData->GetSumComment();
}

void  EV_TestProg::                 
SetSumComment(const char* s)
{
    //  tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
    EVO_TestProgData *testProgData = NULL;

    assertTestProgData(testProgData);

    testProgData->SetSumComment(s);
}


void EV_TestProg::
setSummaryType(EV_SummaryType summaryType)
{
    m_summaryType = summaryType;
}

//------------------------------------------------------------------------------
EVX_LOT_TYPE_SUMMARY EV_TestProg::getLotTypeSummary( void ) const
{
   return my_lotType;
}

bool EV_TestProg::setLotTypeSummary( EVX_LOT_TYPE_SUMMARY the_type )
{
   my_lotType = the_type;
   return true;
}

const char* EV_TestProg::GetLotTypeSummary( void ) const
{
   switch( my_lotType )
   {
      case EVX_SUBLOT_SUMMARY:  return "Sublot";
      case EVX_LOT_SUMMARY:     return "Lot";
   }
   return "";
}

EVX_LOT_TYPE_SUMMARY EV_TestProg::SetLotTypeSummary( const char* the_type )
{
   if( the_type && the_type[0] )
   {
      if( strcmp( the_type, "Sublot" ) == 0 )
         my_lotType = EVX_SUBLOT_SUMMARY;
      else if( strcmp( the_type, "Lot" ) == 0 )
         my_lotType = EVX_LOT_SUMMARY;
   }
   return my_lotType;
}

const char* EV_TestProg::GetReportSummary( void ) const
{
   if((( EV_TestProg* )this )->GetUpdateFinal() ) return "Final";
   return "Partial";
}

bool EV_TestProg::SetReportSummary( const char* the_type )
{
   if(( the_type == NULL ) || ( the_type[0] == '\x0' )) return false;
   if( strcmp( the_type, "Partial" ) == 0 )
   {
      SetUpdateFinal( FALSE );
      SetClearPartial( FALSE );
      SetClearFinal( FALSE );
      return true;
   }

   if( strcmp( the_type, "Final" ) == 0 )
   {
      SetUpdateFinal( TRUE );
      SetClearPartial( TRUE );
      SetClearFinal(( my_lotType == EVX_SUBLOT_SUMMARY )
                    ? FALSE
                    : TRUE );
      return true;
   }
   return false;
}

//------------------------------------------------------------------------------
/*
void EV_TestProg::
PartialSum()
{
 //   tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
}

void EV_TestProg::
FinalSum()
{
  //  tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
}

void EV_TestProg::
ClearPSum()
{
  //  tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
}

void EV_TestProg::
ClearFSum()
{
 //   tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
}

void EV_TestProg::
BinHist(int)
{
  //  tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
}

void EV_TestProg::
ClearHSum()
{
 //   tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
}
*/

                /*******  Tester Init & Quick Diag  ******/
const char* EV_TestProg::
GetInitHeader()
{
  //    tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
  EVO_TestProgData *testProgData = NULL;

  assertTestProgData(testProgData);

  return testProgData->GetInitHeader();
}

void EV_TestProg::
SetInitHeader(const char* s)
{
  //   tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
  EVO_TestProgData *testProgData = NULL;

  assertTestProgData(testProgData);

  testProgData->SetInitHeader(s);    
}

const char* EV_TestProg::
GetInitComment()
{
  //  tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
  EVO_TestProgData *testProgData = NULL;

  assertTestProgData(testProgData);

  return testProgData->GetInitComment();
}

void EV_TestProg::
SetInitComment(const char* s)
{
  // tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
  EVO_TestProgData *testProgData = NULL;

  assertTestProgData(testProgData);

  testProgData->SetInitComment(s);    
}

                /*******  Test Prog Output  **************/
const char * EV_TestProg::
GetTPHeader()
{
    tr_check_shm_sem_c tp_check(__FILE__,__LINE__);

    EVO_TestProgData *testProgData = NULL;

    assertTestProgData(testProgData);

    return testProgData->GetTPHeader();
}

void EV_TestProg::
SetTPHeader(const char* s)
{
    tr_check_shm_sem_c tp_check(__FILE__,__LINE__);

    EVO_TestProgData *testProgData = NULL;

    assertTestProgData(testProgData);

    testProgData->SetTPHeader(s);    
}

const char * EV_TestProg::
GetTPComment()
{
    tr_check_shm_sem_c tp_check(__FILE__,__LINE__);

    EVO_TestProgData *testProgData = NULL;

    assertTestProgData(testProgData);

    return testProgData->GetTPComment();
}

void EV_TestProg::
SetTPComment(const char* s)
{
    // tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
    EVO_TestProgData *testProgData = NULL;

    assertTestProgData(testProgData);

    testProgData->SetTPComment(s);    
}

// IntArray *EV_TestProg::
// GetUDlogIO(int n)
// {
//     switch (n){
//     case 0:
//        return &UserDlogOutput0;
//     case 1:
//        return &UserDlogOutput1;
//     case 2:
//        return &UserDlogOutput2;
//     case 3:
//        return &UserDlogOutput3;
//     case 4:
//        return &UserDlogOutput4;
//     case 5:
//        return &UserDlogOutput5;
//     case 6:
//        return &UserDlogOutput6;
//     case 7:
//        return &UserDlogOutput7;
//     case 8:
//        return &UserDlogOutput8;
//     case 9:
//        return &UserDlogOutput9;
//     case 10:
//        return &UserDlogOutput10;
//     case 11:
//        return &UserDlogOutput11;
//     case 12:
//        return &UserDlogOutput12;
//     case 13:
//        return &UserDlogOutput13;
//     case 14:
//        return &UserDlogOutput14;
//     case 15:
//        return &UserDlogOutput15;
//     case 16:
//        return &UserDlogOutput16;
//     case 17:
//        return &UserDlogOutput17;
//     case 18:
//        return &UserDlogOutput18;
//     case 19:
//        return &UserDlogOutput19;
//     default:
//        return NULL;
//     }
// } 

EVO_DLMid1d *EV_TestProg::
GetImmediateArray()
{
    tr_check_shm_sem_c tp_check(__FILE__,__LINE__);

    return &DlgImmediateFormatArray;
}

EVO_DLMid1d *EV_TestProg::
GetBufferedArray()
{
    tr_check_shm_sem_c tp_check(__FILE__,__LINE__);

    return &DlgBufferedFormatArray;
}

UTL_DLMethod1D &EV_TestProg::
GetUTLDlogImmediate()
{
    tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
    return UTLDlogImmediate;
}

UTL_DLMethod1D &EV_TestProg::
GetUTLDlogBuffered()
{
    tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
    return UTLDlogBuffered;
}

evm_MethodPtrRecArray &EV_TestProg::
GetUTLDlogImmediateRecs()
{
    return UTLDlogImmediateRec;
}

evm_MethodPtrRecArray &EV_TestProg::
GetUTLDlogBufferedRecs()
{
    return UTLDlogBufferedRec;
}

Chrptr1dArray &EV_TestProg::
GetUTLDlogFormatNames()
{
    return UTLDlogFormatNames;
}

bool  EV_TestProg::
GetUTLDlogAttribute(int dlog_index, int attr_index)
{
    bool rval = false;
    // if the value in the array is still at the default (never set by a user), then get the
    // default value for the attribute from the mid data.
    if (UTLDlogAttributes[dlog_index][attr_index] == UTLDlogAttributes.GetDefault())
    {
        // the mid for this index could be in either the immediate or the buffered array
        UTL_DatalogMethod *mid = NULL;
        if (!GetUTLDlogImmediate()[dlog_index].IsNull())
            mid = GetUTLDlogImmediate()[dlog_index].dref();

        if (!GetUTLDlogBuffered()[dlog_index].IsNull())
             mid = GetUTLDlogBuffered()[dlog_index].dref();

        if (mid)
             rval = mid->GetAttributeValue(attr_index);
    }
    else
    {   // this attribute has a user-set value, return it.
        rval = (UTLDlogAttributes[dlog_index][attr_index] == 0) ? false : true;
    }
    return rval;
}

void  EV_TestProg::
SetUTLDlogAttribute(int dlog_index, int attr_index, bool value)
{
    UTLDlogAttributes[dlog_index][attr_index] = ((value) ? 1 : 0);
}


                /*******  Bin Array  ********************/

                /*******  Breakpoint  ***********/
void EV_TestProg::
PushBreakPt(const char *name)
{
  //check if breakTool is running
  tr_check_shm_sem_c tp_check(__FILE__,__LINE__); //make sure it has the semaphore  
  // As of U2023_MIU project, noGUI is set by default
  bool doLegacyBreakTool = IsUDSProgram(); // legacy breakpoint tool for smc+
  if(doLegacyBreakTool && isEnvProcessRunning(ENV_breakTool) == FALSE) {//not running so start it
      //release shared memory sem at the beginning of this scope and get it back at the end
      //note we can not use tr_shm_sem_c here because it is not accesible - yux 06/22/2003
    SharedMemory::reverse_lock reverseShmMutex;
    ProgramControl *program = GetProgramControlPtr();
    if(program != NULL)
      program->startTool(EVX_break,5); //use window id of 5.  This could be anything according to Val.
    else {
      fprintf(stderr, "ERROR EV_TestProg::PushBreakPt unable to get ProgramControl ptr.\n");
      return;
    }
    //wait for breakTool to come up
    double startTime = ev_GetTime();
    double endTime = startTime;
    boolean breakStarted = isEnvProcessRunning(ENV_breakTool);
    while((breakStarted == FALSE) && (endTime < startTime + 120.0)) {
      //wait until breakTool is started or timeout occured
      sleep (1);
      breakStarted = isEnvProcessRunning(ENV_breakTool);
      endTime = ev_GetTime();
    }
    if(breakStarted == FALSE) {//breakTool never started
      fprintf(stderr, "ERROR EV_TestProg::PushBreakPt breakTool did not start\n");
      return;
    }
  }
  

  BreakStackSize++; //increase with the shared memory semaphore at hand
  if (name != NULL) 
    BreakStack[BreakStackSize].strcpy(name, BASE_SHARED_SHMINFO); 
  else
    BreakStack[BreakStackSize].strcpy("NULL breakpoint information provided",
				       BASE_SHARED_SHMINFO); 
  
  if (doLegacyBreakTool)
    Notify(EV_TP_NT_BREAK,TestProgNumber,0); //use number 0 to indicate enter breakpoint
  else
    EV_CURTP->SetState(EV_TP_BREAK);
#if PHASE_EXEC_LIB
    std::string breakPointString(name);
   LTXC::Uxi::ProgramNotifyPublisherSingleton::instance()->atBreakpoint(std::move(breakPointString), -1);
#endif
  //when we get out of this function call, before goes into a server loop to get breakTool command,
  //we'll release the shared memory semaphore so breakTool can come up
}
void atBreakpoint(std::string &&/* Message*/ , int32_t /* Module*/ );
void leaveBreakpoint(int32_t /* Module*/ );

void EV_TestProg::
PopBreakPt()
{
   tr_check_shm_sem_c tp_check(__FILE__,__LINE__); //add shared memory semaphore check
   if (BreakStackSize < 0) return;
   if (BreakStack[BreakStackSize].dref()!= NULL) {
       BreakStack[BreakStackSize].free();
       BreakStackSize--;
       Notify(EV_TP_NT_BREAK,TestProgNumber,1); //use number 1 to indicate exit breakpoint
#if PHASE_EXEC_LIB
       LTXC::Uxi::ProgramNotifyPublisherSingleton::instance()->leaveBreakpoint(-1);
#endif
   }
}

int EV_TestProg::
GetBreakSize()
{
    tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
    
    return BreakStackSize;
}

void EV_TestProg::
ClearBreakStack()
{
    // This call is used in reset the Ghost, can't have the semaphore
    if (BreakStackSize > -1)  {
        for (int ii = BreakStackSize; ii > -1; ii--) {
            if (BreakStack[ii].dref() != NULL)
              BreakStack[ii].free();
        }
        BreakStackSize = -1;
    }
}

Chrptr1dArray *EV_TestProg::
GetBreakStack()
{
//    tr_check_shm_sem_c tp_check(__FILE__,__LINE__);

    return &BreakStack;
}

BaseSymbol *EV_TestProg::
GetActiveExtIntf()
{
    if (ActiveExtIntf.IsNull())
        return NULL;
    return ActiveExtIntf.dref();
}

void EV_TestProg::
SetActiveExtIntf(BaseSymbol *symbol)
{
    tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
    if (symbol != NULL) {
	tr_assert(symbol->GetType() == EV_EXTINTF);
	ActiveExtIntf = *symbol;
    }
	else {
		ActiveExtIntf = NULL; //16.05.2014 Lidia SPR151706
	}
}

BaseSymbol *EV_TestProg::
GetActiveTrigger()
{
    tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
    if (ActiveTrigger.IsNull()) 
        return NULL;
    return ActiveTrigger.dref();
}

const EV_TriggerSet* EV_TestProg::
GetEticTriggerSet(int which)
{
    return EticTrigger[which].dref();
}

void EV_TestProg::
InsertEticTriggerSet(int where, EV_TriggerSet* set)
{
    EticTrigger.Skootch(where);
    EticTrigger[where] = *set; 
}

void EV_TestProg::
DeleteEticTriggerSet(int which)
{
    if ((which >= 0) && (which < EticTrigger.GetSize ())) {
    	delete EticTrigger[which].dref();
    	EticTrigger[which].SetNull(); 
    	EticTrigger.Squeeze(which);
    }
}

EV_TRIG_BIT_FIELD EV_TestProg::
GetGlobalBits ()
{
    SharedMemory::lock shmLock;
    return EV_TRIG_BIT_FIELD (GlobalBits | DLogGlobalFilterRes.dref () -> GetIntValue ());
}
    
EV_TRIG_BIT_FIELD EV_TestProg::
GetPureGlobalBits ()
{
    return EV_TRIG_BIT_FIELD (GlobalBits);
}

EV_TRIG_BIT_FIELD EV_TestProg::
CheckEventAndReport(int id)
{
    if (id >=0 && id < EV_VOLTAGE_PMU_DLOG) {
	LastDatalogBits = EV_TRIG_BIT_FIELD (BeforeEventTrigger[id].CheckTrigger() | AfterEventTrigger[id].CheckTrigger());
        return EV_TRIG_BIT_FIELD (GlobalBits | DLogGlobalFilterRes.dref () -> GetIntValue () | LastDatalogBits);
    }
    return EV_TRIG_BIT_FIELD (0);
}

EV_TRIG_BIT_FIELD EV_TestProg::
CheckEventTrigger(int id)
{
    if (id >=0 && id < EV_VOLTAGE_PMU_DLOG) {
        return EV_TRIG_BIT_FIELD (BeforeEventTrigger[id].CheckTrigger() | AfterEventTrigger[id].CheckTrigger() |
				GlobalBits | DLogGlobalFilterRes.dref () -> GetIntValue ());
    }
    return EV_TRIG_BIT_FIELD (0);
}

EV_TRIG_BIT_FIELD EV_TestProg::
CheckTrigger (statement_id id, EV_TRIG_TYPE trig_type)
{
    int dlog_bits = EV_TRIG_BIT_FIELD (0);
    if (trig_type == EV_TRIG_BEFORE)
	dlog_bits = EV_TRIG_BIT_FIELD(BeforeArray[id].CheckTrigger ());
    else if (trig_type == EV_TRIG_AFTER)
	dlog_bits = EV_TRIG_BIT_FIELD(AfterArray[id].CheckTrigger ());
    return EV_TRIG_BIT_FIELD(GlobalBits | dlog_bits);
}


void EV_TestProg::
ResetTrigger()
{
    tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
    int size = EticTrigger.LargestDefined() + 1; 
    int ii = 0;
    for (ii = 0; ii < size; ii++)
    {
	EV_TriggerSet* ts = EticTrigger[ii].dref();
	ts->GetBefore().reset_trigger();
	ts->GetAfter().reset_trigger();
    }
    for (ii = 0; ii < LAST_ID; ii++)  {
        BeforeArray[ii].reset_trigger();
        AfterArray[ii].reset_trigger();
    }
    for (ii = 0; ii < EV_VOLTAGE_PMU_DLOG; ii++) {
        BeforeEventTrigger[ii].reset_trigger();
        AfterEventTrigger[ii].reset_trigger();
    }

    ResetObjectTriggers();
    ResetTestIdTriggers();

}

void EV_TestProg::
ResetObjectTriggers()
{
    tr_check_shm_sem_c tp_check(__FILE__,__LINE__);

    for (int i = EV_BEGIN_TYPES; i < EV_END_TYPES; i++)  {
        BeforeObjectTrigger[i].reset_trigger();
        AfterObjectTrigger[i].reset_trigger();
    }
}

void EV_TestProg::
ResetTestIdTriggers()
{
    int size = TestIdTrigger.LargestDefined() + 1;
    if (size > -1)  {
        for (int ii = 0; ii < size; ii++)  {
            ev_TestIdData *data = TestIdTable.FindTestId((char *)TestIdTrigger[ii].dref()); 
            if (data == NULL) continue;
            ev_trigger *trig = &(data->GetTrigger(EV_TRIG_BEFORE));     
            trig->reset_trigger();
            trig = &(data->GetTrigger(EV_TRIG_AFTER));
            trig->reset_trigger();
        }
    }
    if (size > -1)  {
        for (int ii = size; ii > -1; ii--) {
            if (TestIdTrigger[ii].dref() != NULL)
              TestIdTrigger[ii].free();
        }
    } 
    GlobalBits &= ~EV_TEST_ID_ON;
}

EV_TRIG_BIT_FIELD  EV_TestProg::
CheckTestIdTrigger(const char *str,EV_TRIG_TYPE type)
{
    ev_TestIdData *data = TestIdTable.FindTestId(str);
    TR_DEBUG4(TEST_ID,BIT_31,0,"EV_TestProg::CheckTestIdTrigger(%s,%d): FindTestId()=%0*x", str, type, int(sizeof(uintptr_t)<<1), data );
    if (data == NULL) return EV_TRIG_BIT_FIELD( GlobalBits);
    else {
        ev_trigger *trig = &(data->GetTrigger(type));
        return EV_TRIG_BIT_FIELD(GlobalBits | trig->CheckTrigger());  
    }
}

void EV_TestProg::
SetBreakFilter(EV_FILTER_TYPE bfilter)
{
    tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
    BreakFilter = bfilter;
    if ((bfilter == EV_FILTER_ON) || ( bfilter == EV_FILTER_FAIL_ONLY))  {
       GlobalBits |= (EV_DO_BREAKPOINT | EV_DO_BREAKPOINT_DURING);
       if (bfilter == EV_FILTER_FAIL_ONLY)
          GlobalBits |= EV_BREAK_FAIL_ONLY;
       else GlobalBits &= ~EV_BREAK_FAIL_ONLY;
    }
    else {
       GlobalBits &= ~(EV_DO_BREAKPOINT | EV_DO_BREAKPOINT_DURING | EV_BREAK_FAIL_ONLY);
    }
    Notify(EV_TP_NT_TRIG,0,0);
    EVXStateNotification(EVX_PROGRAM_BREAK_CHANGE, "Break change");
}

extern int32 SetDlogFilterStage2(EV_FILTER_TYPE,unsigned32);

//Added check for value change before apply change to the expression - yufeng 09/12/2001
void EV_TestProg::
SetDlogFilter(EV_FILTER_TYPE dfilter)
{
    tr_check_shm_sem_c tp_check(__FILE__, __LINE__);
    Expr*              ee = DLogGlobalFilter.dref();
    tr_assert(ee != NULL);
    //compare with old value first before change it
    if ((int)dfilter == ee->GetIntValue())
        return;
    
    if (dfilter < EV_FILTER_LAST_TYPE)
    {
        char buff1[256];
        sprintf(buff1, "%s:%s", EV_NS(EVd_DLOG_EXPR_ENUM_NAME), EV_NS(EV_Name_Trigger_Filter(dfilter)));
        ee->Change(buff1);
        (void)SetDlogFilterStage2(dfilter, 0);
        Notify(EV_TP_NT_TRIG, 0, 0);
        EVXStateNotification(EVX_ENVISION_DLOG_CHANGE, EV_NS(EV_Name_Trigger_Filter(dfilter)));
    }
}

EV_FILTER_TYPE EV_TestProg::
GetDlogFilter ()
{
    Expr *ee = DLogGlobalFilter.dref ();
    tr_assert (ee != NULL);
    return EV_FILTER_TYPE (ee -> GetIntValue ());
}
static void UnJamDLogExpr (Expr *expr, unsigned int &JamFlags, int flag_number)
{
    expr -> UnJam ();
    JamFlags &= ~(0x1 << flag_number);
}

void EV_TestProg::
CheckAndUnjamDlogFilters ()
{
    if (DLogExprJamFlag != 0) {		// only if JamFlag is set, check the expressions
	if (DLogExprJamFlag & (0x1 << EV_TP_GLOBAL_DLOG_BIT_POS)) {
	    Expr *ee = DLogGlobalFilter.dref ();
	    tr_assert (ee != NULL);
	    if (ee -> IsStatusFlagSet (JAMMED)) {
		UnJamDLogExpr (ee, DLogExprJamFlag, EV_TP_GLOBAL_DLOG_BIT_POS);
	    }
	    else {	// reset the flag
		DLogExprJamFlag &= ~(0x1 << EV_TP_GLOBAL_DLOG_BIT_POS);
	    }
	}
  	for (int ii = 0; ii < EV_MAX_DLOG_FUNC; ii++) {
	    if (DLogExprJamFlag & (0x1 << ii)) {
		Expr *ee = DLogFilters[ii].dref ();
		if (ee != NULL) {
		    if (ee -> IsStatusFlagSet (JAMMED)) {
			UnJamDLogExpr (ee, DLogExprJamFlag, ii);
		    }
		    else {	// reset the flag
			DLogExprJamFlag &= ~(0x1 << ii);
		    }
		}
		else {	// reset the flag
		    DLogExprJamFlag &= ~(0x1 << ii);
		}
	    }
	} /* for */
    }
}

void EV_TestProg::
SetTraceFilter(EV_FILTER_TYPE tfilter)
{
    tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
    TraceFilter = tfilter;
    if ((tfilter == EV_FILTER_ON) || ( tfilter == EV_FILTER_FAIL_ONLY))  {
       GlobalBits |= EV_DO_TRACE;
       if (tfilter == EV_FILTER_FAIL_ONLY)
          GlobalBits |= EV_TRACE_FAIL_ONLY;
       else GlobalBits &= ~EV_TRACE_FAIL_ONLY;
    }
    else {
       GlobalBits &= ~(EV_DO_TRACE | EV_TRACE_FAIL_ONLY);
    }
    Notify(EV_TP_NT_TRIG,0,0);
    EVXStateNotification(EVX_PROGRAM_TRACE_CHANGE, "Trace change");
}

void EV_TestProg::
SetFailOverRideFilter(EV_FILTER_TYPE ofilter)
{
    tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
    FailOverRideFilter = ofilter;
    if (ofilter == EV_FILTER_ON)   {
       GlobalBits |= EV_OVERRIDE_FAIL;
    }
    else {
       GlobalBits &= ~EV_OVERRIDE_FAIL;
    }
    Notify(EV_TP_NT_TRIG,0,0);
    EVXStateNotification(EVX_PROGRAM_OVERRIDE_CHANGE, "Override change");
}

Expr *EV_TestProg::
GetTestIdFilter(int dlog_index)
{
  EVO_TestProgData *testProgData;
  assertTestProgData(testProgData);
  
  return testProgData->GetTestIdFilter(dlog_index);
}

void EV_TestProg::
SetTestIdFilter(int dlog_index, const char* filter)
{
  EVO_TestProgData *testProgData;
  assertTestProgData(testProgData);
  
  testProgData->SetTestIdFilter(dlog_index, filter);
}

Expr *EV_TestProg::
GetFileDestinationExpr(int dlog_index)
{
  EVO_TestProgData *testProgData;
  assertTestProgData(testProgData);
  
  return testProgData->GetFileDestinationExpr(dlog_index);
}

const char *EV_TestProg::
GetFileDestination(int dlog_index)
{
  EVO_TestProgData *testProgData;
  assertTestProgData(testProgData);
  
  return testProgData->GetFileDestination(dlog_index);
}

void EV_TestProg::
SetFileDestination(int dlog_index, const char* dest)
{
  EVO_TestProgData *testProgData;
  assertTestProgData(testProgData);
  
  testProgData->SetFileDestination(dlog_index, dest);
}

Expr *EV_TestProg::GetDlogType(int dlog_index)
{
  EVO_TestProgData *testProgData;
  assertTestProgData(testProgData);
  
  return testProgData->GetDlogType(dlog_index);
}

void EV_TestProg::SetDlogType(int dlog_index, const char *type)
{
  EVO_TestProgData *testProgData;
  assertTestProgData(testProgData);
  
  testProgData->SetDlogType(dlog_index, type);
}

void EV_TestProg::SetDlogType(int dlog_index, bool inlineQA)
{
  EVO_TestProgData *testProgData;
  assertTestProgData(testProgData);
  
  testProgData->SetDlogType(dlog_index, inlineQA);
}

bool EV_TestProg::IsDlogTypeInlineQA(int dlog_index)
{
  EVO_TestProgData *testProgData;
  assertTestProgData(testProgData);
  
  return testProgData->IsDlogTypeInlineQA(dlog_index);
}

Expr *EV_TestProg::
GetDlgFileFreq(int dlog_index)
{
  EVO_TestProgData *testProgData;
  assertTestProgData(testProgData);

  return testProgData->GetDlgFileFreq(dlog_index);
}

void EV_TestProg::
SetDlgFileFreq(int dlog_index, const char *freq)
{
  EVO_TestProgData *testProgData;
  assertTestProgData(testProgData);

  testProgData->SetDlgFileFreq(dlog_index, freq);
}

boolean EV_TestProg::
GetMulticolumnDlog()
{
  EVO_TestProgData *testProgData;
  assertTestProgData(testProgData);
  
  return testProgData->GetMulticolumnDlog();
}

void EV_TestProg::
SetMulticolumnDlog (boolean mode)
{
  EVO_TestProgData *testProgData;
  assertTestProgData(testProgData);
  
  testProgData->SetMulticolumnDlog(mode);
}

boolean EV_TestProg::
GetExtendedDlog()
{
  EVO_TestProgData *testProgData;
  assertTestProgData(testProgData);
  
  return testProgData->GetExtendedDlog();
}

void EV_TestProg::
SetExtendedDlog (boolean mode)
{
  EVO_TestProgData *testProgData;
  assertTestProgData(testProgData);
  
  testProgData->SetExtendedDlog(mode);
}

boolean EV_TestProg::
GetDlogAllDeviceInfo()
{
  EVO_TestProgData *testProgData;
  assertTestProgData(testProgData);
  
  return testProgData->GetDlogAllDeviceInfo();
}

void EV_TestProg::
SetDlogAllDeviceInfo (boolean mode)
{
  EVO_TestProgData *testProgData;
  assertTestProgData(testProgData);
  
  testProgData->SetDlogAllDeviceInfo(mode);
}

boolean EV_TestProg::
GetDlogAllSegmentInfo()
{
  EVO_TestProgData *testProgData;
  assertTestProgData(testProgData);
  
  return testProgData->GetDlogAllSegmentInfo();
}

void EV_TestProg::
SetDlogAllSegmentInfo (boolean mode)
{
  EVO_TestProgData *testProgData;
  assertTestProgData(testProgData);
  
  testProgData->SetDlogAllSegmentInfo(mode);
}

boolean EV_TestProg::
GetDlogAllTestDescInfo()
{
  EVO_TestProgData *testProgData;
  assertTestProgData(testProgData);
  
  return testProgData->GetDlogAllTestDescInfo();
}

void EV_TestProg::
SetDlogAllTestDescInfo (boolean mode)
{
  EVO_TestProgData *testProgData;
  assertTestProgData(testProgData);
  
  testProgData->SetDlogAllTestDescInfo(mode);
}

boolean EV_TestProg::
GetCollectTestSummaryInfo()
{
  EVO_TestProgData *testProgData;
  assertTestProgData(testProgData);
  
  return testProgData->GetCollectTestSummaryInfo();
}

void EV_TestProg::
SetCollectTestSummaryInfo (boolean mode)
{
  EVO_TestProgData *testProgData;
  assertTestProgData(testProgData);
  
  testProgData->SetCollectTestSummaryInfo(mode);
}

boolean EV_TestProg::
GetUniformDlogUnitsScaling()
{
  EVO_TestProgData *testProgData;
  assertTestProgData(testProgData);
  
  return testProgData->GetUniformDlogUnitsScaling();
}

void EV_TestProg::
SetUniformDlogUnitsScaling (boolean mode)
{
  EVO_TestProgData *testProgData;
  assertTestProgData(testProgData);
  
  testProgData->SetUniformDlogUnitsScaling(mode);
}

int EV_TestProg:: 
GetDlgSamplingSize(int dlog_index)
{
  //    tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
  EVO_TestProgData *testProgData = NULL;
  assertTestProgData(testProgData);

  return testProgData->GetDlgSamplingSize(dlog_index);
}

void EV_TestProg::
SetDlgSamplingSize(int s, int dlog_index)
{
  //    tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
  EVO_TestProgData *testProgData = NULL;
  assertTestProgData(testProgData);

  testProgData->SetDlgSamplingSize(s, dlog_index);
}

int EV_TestProg::
GetDlgFuncFails()
{
  //    tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
  EVO_TestProgData *testProgData = NULL;

  assertTestProgData(testProgData);

  return testProgData->GetDlgFuncFails();
}

void EV_TestProg::
SetDlgFuncFails(int f)
{
  //    tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
  EVO_TestProgData *testProgData = NULL;

  assertTestProgData(testProgData);

  testProgData->SetDlgFuncFails(f);
}

int EV_TestProg::
GetDlgScanFails()
{
  EVO_TestProgData *testProgData = NULL;

  assertTestProgData(testProgData);

  return testProgData->GetDlgScanFails();
}

void EV_TestProg::
SetDlgScanFails(int f)
{
  EVO_TestProgData *testProgData = NULL;

  assertTestProgData(testProgData);

  testProgData->SetDlgScanFails(f);
}

boolean EV_TestProg::
GetDefaultDlogMode()
{
  EVO_TestProgData *testProgData = NULL;

  assertTestProgData(testProgData);

  return testProgData->GetDefaultDlogMode();
}

void EV_TestProg::
SetDefaultDlogMode(boolean mode)
{
  EVO_TestProgData *testProgData = NULL;

  assertTestProgData(testProgData);

  testProgData->SetDefaultDlogMode(mode);
}

int EV_TestProg::
GetDefaultDlogBefore()
{
  EVO_TestProgData *testProgData = NULL;

  assertTestProgData(testProgData);

  return testProgData->GetDefaultDlogBefore();
}

void EV_TestProg::
SetDefaultDlogBefore(int b)
{
  EVO_TestProgData *testProgData = NULL;

  assertTestProgData(testProgData);

  testProgData->SetDefaultDlogBefore(b);
}

void  EV_TestProg::     
SetDlogSetupTime(const char *time)
{
  EVO_TestProgData *testProgData;

  assertTestProgData(testProgData);

  testProgData->SetDlogSetupTime(time);
}

bool EV_TestProg::     
GetFuncDlogPinsEnable()
{
    return EnableFuncDlogPins;
}

void EV_TestProg::     
SetFuncDlogPinsEnable(bool enable)
{
    EnableFuncDlogPins = enable;
}

bool EV_TestProg::     
GetScanDlogEnable()
{
    return EnableScanDlog;
}

void EV_TestProg::     
SetScanDlogEnable(bool enable)
{
    EnableScanDlog = enable;
}

void EV_TestProg::
SetEnableEnhancedChars(bool enable)
{
    EnableEnhancedChars = enable;
}

bool EV_TestProg::
GetEnableEnhancedChars()
{
    return EnableEnhancedChars;
}

void EV_TestProg::
SetCounter(int counter, int value)
{
    tr_check_shm_sem_c tp_check(__FILE__,__LINE__);

    EV_Counters[counter] = value;
    Notify(EV_TP_NT_COUNTER,0,0);
}
    
int EV_TestProg::
GetCounter(int counter)
{
    tr_check_shm_sem_c tp_check(__FILE__,__LINE__);

    return EV_Counters[counter];
}

void EV_TestProg::
SetBeforeFailCount(int numvec, ev_SiteNumber site)
{
    tr_check_shm_sem_c tp_check(__FILE__,__LINE__);

    if (numvec < 0) return;

    EVO_TestProgData *testProgData = NULL;

    assertTestProgData(testProgData);

    testProgData->SetBeforeFailCount(numvec, site);
}

void EV_TestProg::
SetAfterFailCount(int numvec, ev_SiteNumber site)
{
    tr_check_shm_sem_c tp_check(__FILE__,__LINE__);

    if (numvec < 0)
        return;

    EVO_TestProgData *testProgData = NULL;

    assertTestProgData(testProgData);

    testProgData->SetAfterFailCount(numvec, site);
}
    
int EV_TestProg::
GetBeforeFailCount(ev_SiteNumber site)
{
    tr_check_shm_sem_c tp_check(__FILE__,__LINE__);

    EVO_TestProgData *testProgData = NULL;

    assertTestProgData(testProgData);

    return testProgData->GetBeforeFailCount(site);
}
int EV_TestProg::
GetAfterFailCount(ev_SiteNumber site)
{
    tr_check_shm_sem_c tp_check(__FILE__,__LINE__);

    EVO_TestProgData *testProgData = NULL;

    assertTestProgData(testProgData);

    return testProgData->GetAfterFailCount(site);
}

void EV_TestProg::
IncCounter(int counter,int increment)
{
    tr_check_shm_sem_c tp_check(__FILE__,__LINE__);

    EV_Counters[counter] += increment;
    Notify(EV_TP_NT_COUNTER,0,0);
}
    
void EV_TestProg::
ResetCounters()
{
    tr_check_shm_sem_c tp_check(__FILE__,__LINE__);

    int size = EV_Counters.GetSize();
    for (int ii = 0; ii < size; ii++)
       EV_Counters[ii] = 0;
    Notify(EV_TP_NT_COUNTER,0,0);
}

int EV_TestProg::
GetCounterSize()
{
    tr_check_shm_sem_c tp_check(__FILE__,__LINE__);

    int size = EV_Counters.GetSize();
    return size;
}

				/*******  Expressions     **********/
void EV_TestProg::
SetEager()
{
	boolean do_global_update = boolean(EagerEvaluation == FALSE);
	EagerEvaluation = TRUE;
	if (do_global_update)		/* Call when changing from LAZY to EAGER. */
		GlobalUpdate();
};

void EV_TestProg::
ResetEager()
{
	EagerEvaluation = FALSE;
};

				/*******  Timers          **********/

void EV_TestProg::
StartTimer(int index)
{
    tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
    Timers[index] = ev_GetTime();
}

double EV_TestProg::
ReadTimer(int index)
{
    tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
    return ev_GetTime() - Timers[index];
}

// find and freeze gdts when loadboard changes 123169 VG
void EV_TestProg::FreezeGdts()
{
  tr_check_shm_sem_c CheckSem( __FILE__, __LINE__ );
  BaseSymbol *gdt_list[EV_MAX_OBJECT_LIST];
  int NumObjects = EV_GetObjectPtrList(gdt_list,
				       EV_MAX_OBJECT_LIST,
				       EV_GDT, NULL, TRUE);
  int ii = 0;
  for (ii = 0; ii < NumObjects; ii++)
    {
      ((EVO_GDT *)gdt_list[ii])->Freeze();
    }
} 



                /*******  Test Prog Init  ***************/
bool EV_TestProg::
SetActiveLBNoExec(BaseSymbol *symbol, bool /*rememberPrevious*/)
{
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);

    if ( (void *) symbol == (void *) ActiveLoadboard.dref())
    {
	TR_DEBUG0(TESTPROG_SUPPORT,BIT_2,0,"EV_TestProg:: SetActiveLoadboard() ALREADY THERE");
	return ((TestChangeFlags(EVG_LB_CHANGED_AND_NEEDS_RESOLVE) != 0) && (((Loadboard *)symbol) -> NumOfPins() > 0)) ? TRUE : FALSE;
    }

    if (symbol != NULL)
    {
       EV_ASSERT4(symbol->GetType() == EV_LOADBOARD,
                  "EV_TestProg::SetActiveLoadboard( symbol = 0x%x,%s ) is not "
                  "loadboad, type is [%d,%s]", symbol, symbol->Id(), symbol->GetType(),
                  EV_NS( ev_GetTypeStr( symbol->GetType() )));


	Loadboard *lb = static_cast<Loadboard *>(symbol);
    int iCount = tr_sp->getInstanceCount();
    int lbICount = lb->GetInstanceCount();
    bool instanced = tr_sp->isInstanced();
    if (instanced && (iCount != lbICount))
    {
        ostringstream errMsg;
        errMsg << "InstanceMap mismatch: Currently running " << iCount
            << " Instances. Cannot set Adapterboard " << EV_NS(lb->GetFullName()) << " with " << lbICount
            << " Instances. Changing Adapterboards requires matching number of Instances. Aborting Adapterboard change.";
        UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errMsg.str().c_str());
        return false;
    }

	if (!ActiveLoadboard.IsNull()) {
	    SetChangeFlags (EVG_LOADBOARD_SWAP); /* Tells Ev_exec to reload Groups, SS, Patterns, etc. */
                                          /* JWY 6-08-95, all sites loaded and */
                                          /* selected */
	    
	    // Bump the generation to ensure that expressions get reresolved, and other
	    // updates get done.
	    NewGeneration();

        }

        if (lb)
        {
            ActiveLoadboard = *lb;
        if (DefaultLoadboard.IsNull())  // If the default hasn't been set, set it as well
                DefaultLoadboard = *lb;
	
	int size = lb->NumOfPins();
 
	FreezeGdts(); // find and freeze gdts when loadboard changes 123169 VG

	SetChangeFlags(EVG_LB_CHANGED_AND_NEEDS_RESOLVE);

        //update ActiveLoadBoardName expression
	const char *lbName = lb->GetName();
	set_expr("TestProgData.ActiveLoadBrdName", lbName != NULL?lbName:"NULLLoadBrd");
	if (size == 0)
	    return FALSE;
	return TRUE;
    }
    }
    return FALSE;
}

void EV_TestProg::
SetActiveLoadboard(BaseSymbol *symbol)
{
    bool lb_changed = SetActiveLBNoExec(symbol, false);
#if PHASE_EXEC_LIB
    // sbadalya SPR 165707
    // When program is loading Loadbord sholdn't be executed
    if (lb_changed  &&  EV_CURTP -> ObjectAccessInitDone() && State != EV_TP_LOADING) {
	Loadboard *lb = (Loadboard *)symbol;
        lb -> Execute();	// Under Ev_exec, Resolve the Loadboard eagerly.
    }
#endif
}

BaseSymbol *EV_TestProg::
GetActiveLoadboard()
{
   /*  tr_check_shm_sem_c CheckSem(__FILE__,__LINE__); */
    return ActiveLoadboard.dref();
}

void EV_TestProg::
SetDefaultLoadboard(BaseSymbol *symbol)
{
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);

    if (symbol != NULL)
    {
        SetActiveLoadboard(symbol);
        DefaultLoadboard = *symbol;
    }
}

BaseSymbol *EV_TestProg::
GetDefaultLoadboard()
{
    return DefaultLoadboard.dref();
}

void EV_TestProg::
UnSetActiveLoadboard(BaseSymbol *symbol)
{
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);

    if (ActiveLoadboard.dref() == symbol)
	ActiveLoadboard.SetNull(); 
}

void EV_TestProg::ClearActiveLoadboard()
{
  ActiveLoadboard.SetNull();
}

void EV_TestProg::ClearDefaultLoadboard()
{
  DefaultLoadboard.SetNull();
}

void EV_TestProg::
SetActiveNewFlow(BaseSymbol *symbol)
{
    tr_check_shm_sem_c CheckSem(__FILE__, __LINE__);

    if (symbol != NULL)
    {
	    tr_assert(symbol->GetType() == EV_NEW_FLOW);

        if (ActiveNewFlow.dref() != symbol)
            SetChangeFlags(EVG_PWT_CHANGE); // Flag PWT dirty

	    ActiveNewFlow = *symbol;
            if (DefaultNewFlow.IsNull())  // If the default hasn't been set, set it as well
                DefaultNewFlow = *symbol;
        Notify(EV_TP_NT_FLOW, 0, 0);

            //Set ActiveFlowName expression.
        const char* flowName = ActiveNewFlow->GetName();
        set_expr("TestProgData.ActiveFlowName", flowName != NULL ? flowName : "NULLFlowName");
	}
}

void EV_TestProg::
SetDefaultNewFlow(BaseSymbol *symbol)
{
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
    SetActiveNewFlow(symbol);
    if (symbol != NULL)
        DefaultNewFlow =  *symbol;
}

BaseSymbol *EV_TestProg::
GetActiveBinMap () const
{
    tr_check_shm_sem_c CheckSem (__FILE__,__LINE__);
    return ActiveBinMap.dref ();
}

void EV_TestProg::
SetActiveBinMap (BaseSymbol *symbol)
{
    if (symbol != NULL) {
	ActiveBinMap = *symbol;
        if (DefaultBinMap.IsNull())  // If the default hasn't been set, set it as well
            DefaultBinMap = *symbol;
	((EVO_BinMap *) symbol) -> InstallBinMap ();

        //Set ActiveBinMapName expression.
        const char *binMapName = ActiveBinMap->GetName();
        //set_expr("TestProgData.ActiveBinMapName", binMapName!=NULL?binMapName:"NULLBinMapName");
        set_expr("TestProgData.ActiveBinMapName", binMapName!=NULL?binMapName:"");
    }
    else {
	ActiveBinMap.SetNull(); 
	EVO_Bin::ClearLinkToHWBins ();
    }
    Notify(EV_TP_NT_BINMAP,0,0);  // LTXtr07587, 9-5-96 VG
}

BaseSymbol *EV_TestProg::
GetDefaultBinMap () const
{
    tr_check_shm_sem_c CheckSem (__FILE__,__LINE__);
    return DefaultBinMap.dref ();
}

void EV_TestProg::
SetDefaultBinMap (BaseSymbol *symbol)
{
    tr_check_shm_sem_c CheckSem (__FILE__,__LINE__);
    SetActiveBinMap(symbol);
    if (symbol != NULL)
        DefaultBinMap =  *symbol;
}


void EV_TestProg::ClearActiveBinMap()
{
  ActiveBinMap.SetNull();
}

void EV_TestProg::ClearDefaultBinMap()
{
  DefaultBinMap.SetNull();
}


void EV_TestProg::
SetActiveWaferMap(BaseSymbol *symbol)
{
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);

    if (symbol != NULL) {
	tr_assert(symbol->GetType() == EV_WAFER_DESCRIPTOR);
	ActiveWaferMap = *symbol;
        if (DefaultWaferMap.IsNull())  // If the default hasn't been set, set it as well
            DefaultWaferMap = *symbol;

	//set Active wafer map name expression
	const char *wfName = ActiveWaferMap->GetName();
	set_expr("TestProgData.ActiveWaferMapName", wfName!=NULL?wfName:"NULLWFName");
    }
    Notify(EV_TP_NT_WAFERMAP,0,0); // LTXtr07587, 9-5-96 VG
}

BaseSymbol *EV_TestProg::
GetActiveWaferMap () const
{
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);

    return ActiveWaferMap.dref();
}

void EV_TestProg::
SetDefaultWaferMap(BaseSymbol *symbol)
{
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
    SetActiveWaferMap (symbol);
    if (symbol != NULL)
        DefaultWaferMap =  *symbol;
}

BaseSymbol *EV_TestProg::
GetDefaultWaferMap () const
{
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
    return DefaultWaferMap.dref();
}

void EV_TestProg::ClearActiveWaferMap()
{
  ActiveWaferMap.SetNull();
}

void EV_TestProg::ClearDefaultWaferMap()
{
  DefaultWaferMap.SetNull();
}

void EV_TestProg::
SetActivePatternMap(BaseSymbol *symbol)
{
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);

    if (symbol != NULL) {
	tr_assert(symbol->GetType() == EV_PATTERN_MAP);
	ActivePatternMap = *symbol;
        if (DefaultPatternMap.IsNull())  // If the default hasn't been set, set it as well
            DefaultPatternMap = *symbol;

	//set Active pattern map name expression
	const char *pmName = ActivePatternMap->GetName();
	set_expr("TestProgData.ActivePatternMapName", pmName!=NULL?pmName:"NULLPMName");
    }
    Notify(EV_TP_NT_PATTERNMAP,0,0);
}

BaseSymbol *EV_TestProg::
GetActivePatternMap () const
{
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);

    return ActivePatternMap.dref();
}

bool EV_TestProg::SetActiveLimitTable( BaseSymbol* the_sym )
{
   tr_check_shm_sem_c CheckSem( __FILE__, __LINE__ );

   if (the_sym) {
      if (the_sym->GetType() != EV_LIMIT_TABLE) {
         tr_error_handler( ERR_CONTINUE, LIMIT_TABLE, TR, "ERROR_1_STR", 0,
                           __FILE__, __LINE__, "" );
         return false;
      }

      if (the_sym == ActiveLimitTable.dref()) // same as current
         return true;

      ActiveLimitTable = *the_sym;
      if (DefaultLimitTable.IsNull())  // If the default hasn't been set, set it as well
          DefaultLimitTable = *the_sym;
      const char* name = ActiveLimitTable->GetName();
      set_expr("TestProgData.ActiveLimitTableName", name ? name : "NULLLTName");

      UTL_LimitTable *limit_table = static_cast<UTL_LimitTable *>(the_sym);
      if (limit_table != NULL) {
          // load csv file if defined
          limit_table->LoadCSVFile();

          // Reset the IntervalCounter for this.
          limit_table->ResetCounter();

          // transfer context defined by header
          set_limit_scale_level(limit_table -> GetLimitScaleLevel());

          // throw unsupported features error, if we are in an miu program
          limit_table->CheckAndThrowUnsupportedMIUFeatures();
      }
   }
   else
      ActiveLimitTable.SetNull(); 

   // Reset ILQA counters if active table changes
   ResetQACounters();

   // LTE Bump the cache transaction count so all test number caches
   // on all Test objects are reset next run.
   BumpTestNumberCacheTransactionCount();

   // clear shmem test number caches for evxa
   int max = TR_GetNumOfNames(EV_UTEST, 0, 0, TRUE);
   if (max > 0) {
     BaseSymbol *objects[max];
     int numTests = EV_GetObjectPtrList(objects, max, EV_UTEST, 0, TRUE);
     for (int idx = 0; idx < numTests; ++idx) {
       BaseSymbol *test = objects[idx];
       if (test)
         static_cast<UTL_UTest *>(test)->ClearShmTestNumbers();
     }
   }

   Notify( EV_TP_NT_LIMITTABLE, 0, 0 );
   return true;
}

BaseSymbol* EV_TestProg::GetActiveLimitTable( void )
{
   tr_check_shm_sem_c CheckSem( __FILE__, __LINE__ );
   return ActiveLimitTable.dref();
}


void EV_TestProg::SetDefaultLimitTable( BaseSymbol* symbol)
{
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
    SetActiveLimitTable (symbol);
    if (symbol != NULL)
        DefaultLimitTable =  *symbol;
}

BaseSymbol* EV_TestProg::GetDefaultLimitTable( void )
{
   tr_check_shm_sem_c CheckSem( __FILE__, __LINE__ );
   return DefaultLimitTable.dref();
}

void EV_TestProg::ClearActiveLimitTable()
{
  ActiveLimitTable.SetNull();
  set_limit_scale_level(0);
}

void EV_TestProg::ClearDefaultLimitTable()
{
  DefaultLimitTable.SetNull();
}

BaseSymbol *EV_TestProg::
GetActiveFlow()
{
    return NULL;
}

BaseSymbol *EV_TestProg::
GetActiveNewFlow()
{
    /* tr_check_shm_sem_c CheckSem(__FILE__,__LINE__); */
    return ActiveNewFlow.dref();
}

BaseSymbol *EV_TestProg::
GetDefaultNewFlow()
{
    /* tr_check_shm_sem_c CheckSem(__FILE__,__LINE__); */
    return DefaultNewFlow.dref();
}

void EV_TestProg::
UnSetActiveFlow(BaseSymbol *symbol)
{
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
    if (ActiveNewFlow.dref() == symbol) {
        ActiveNewFlow.SetNull(); 
        Notify(EV_TP_NT_FLOW,0,0);
    }
}

void EV_TestProg::ClearActiveNewFlow()
{
  ActiveNewFlow.SetNull(); 
}


void EV_TestProg::ClearDefaultNewFlow()
{
  DefaultNewFlow.SetNull(); 
}


void EV_TestProg::
SetActiveTest (BaseSymbol * symbol)
{
  tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
  if (symbol != NULL)
    ActiveTest = *symbol;
  else
    ActiveTest.SetNull(); 
}

void EV_TestProg::
UnSetActiveTest(BaseSymbol *symbol)
{
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);

    if (ActiveTest.dref() == symbol)
        ActiveTest.SetNull(); 
}


void EV_TestProg::
SetActiveTestBlock (const UUT_Block * symbol)
{
  tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
  if (symbol != NULL)
    ActiveTestBlock = *symbol;
  else
    ActiveTestBlock.SetNull(); 
}

void EV_TestProg::
UnSetActiveTestBlock()
{
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);

    ActiveTestBlock.SetNull(); 
}


int EV_TestProg::
GetLastBin ()
{
    EVO_TestProgData *testProgData = NULL;

    assertTestProgData(testProgData);

    return testProgData->GetLastBin();
}
void EV_TestProg::
SetTotalPass(int num, ev_SiteNumber site)
{
    EVO_TestProgData *testProgData = NULL;

    assertTestProgData(testProgData);

    testProgData->SetTotalPass(num, site);    
}

void EV_TestProg::
SetTotalFail(int num,ev_SiteNumber site)
{
    EVO_TestProgData *testProgData = NULL;

    assertTestProgData(testProgData);

    testProgData->SetTotalFail(num, site);    
}

int EV_TestProg::
GetTotalPass(ev_SiteNumber site)
{
    EVO_TestProgData *testProgData = NULL;

    assertTestProgData(testProgData);

    return testProgData->GetTotalPass(site);    
}

int EV_TestProg::
GetTotalFail(ev_SiteNumber site)
{
    EVO_TestProgData *testProgData = NULL;

    assertTestProgData(testProgData);

    return testProgData->GetTotalFail(site);    
}

void EV_TestProg::
SetTotalPassFinal(int num,ev_SiteNumber site)
{
    EVO_TestProgData *testProgData = NULL;

    assertTestProgData(testProgData);

    testProgData->SetTotalPassFinal(num, site);    
}

void EV_TestProg::
SetTotalFailFinal(int num,ev_SiteNumber site)
{
    EVO_TestProgData *testProgData = NULL;

    assertTestProgData(testProgData);

    testProgData->SetTotalFailFinal(num, site);    
}

int EV_TestProg::
GetTotalPassFinal(ev_SiteNumber site)
{
    EVO_TestProgData *testProgData = NULL;

    assertTestProgData(testProgData);

    return testProgData->GetTotalPassFinal(site);    
}

int EV_TestProg::
GetTotalFailFinal(ev_SiteNumber site)
{
    EVO_TestProgData *testProgData = NULL;

    assertTestProgData(testProgData);

    return testProgData->GetTotalFailFinal(site);    
}

void EV_TestProg::
BackOutBinResult (int soft_bin, int hard_bin, ev_SiteNumber site, const char *bin_name)
{
    BaseSymbol *obj_list[8192];
    int NumBins =  EV_GetObjectPtrList (obj_list, 8192, EV_BIN);
    int bin_index = -1;
    int soft_bin_index = -1;
    int ii = 0;
    for (ii = 0; ii < NumBins; ii++) {
	EVO_Bin *BinPtr = (EVO_Bin *) obj_list[ii];
	tr_assert (BinPtr != NULL);

        // There can be multiple soft bins with the same number, so we need to check the 
        // bin name as well to make sure we decrement the correct one...
        if ((BinPtr -> GetSoftBinNumber () == soft_bin)
            && (bin_name == NULL || strcmp(bin_name, BinPtr->GetFullName()) == 0)) {
	    if (soft_bin_index < 0) soft_bin_index = ii;
	    if (BinPtr -> GetHWBin () == hard_bin) {
		bin_index = ii;
		break;
	    }
	}
    }
    if (bin_index < 0)
	bin_index = soft_bin_index;
    if (bin_index >= 0) {
	tr_assert (ValidSite (site));
	EVO_Bin *BinPtr = (EVO_Bin *) obj_list[ii];
	tr_assert (BinPtr != NULL);
	BinPtr -> DecPerSiteCount (site);
        boolean PassBin = (BinPtr -> GetBinType () == EVB_PASS) ? TRUE : FALSE;

	EVO_TestProgData *testProgData = NULL;

	assertTestProgData(testProgData);

        if (PassBin) {
	    testProgData->DecrementTotalPass(site);
	    testProgData->DecrementTotalPass(0);	/* Totals of all sites */
        }
        else {
	    testProgData->DecrementTotalFail(site);
	    testProgData->DecrementTotalFail(0);	/* Totals of all sites */
        }
    }
}

			/*********** Global Window Notify *************/

void EV_TestProg::
GlobalRegister(long WindowID_local)
{
    TR_DEBUG4(TESTPROG_SUPPORT,BIT_2,0,"Enter EV_TestProg::GlobalRegister(WindowID=%08x) this=%0*x, %s",
              WindowID_local , int(sizeof(uintptr_t)<<1), this, to_cmd_line());
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
    /* See if it is already in the list. If so, were going to ignore it */
    /* Also look for any empty cells, in case this WindowID is not in
    list and will need to be added. */
    int size = WindowIDs.LargestDefined() + 1;
    int empty_cell = -1;
    int ii = 0;
    for (ii = 0; ii < size; ii++ ) 
    {
        if (WindowID_local == WindowIDs[ii] )  /* already in list */
        {
            TR_DEBUG2(TESTPROG_SUPPORT,BIT_2,0,"Exit EV_TestProg::GlobalRegister(WindowID=%08x) existing at index=%d",
                      WindowID_local , ii  );
            return;
        }
        if (WindowIDs[ii] == 0)
            empty_cell = ii;
    }
    
    /* Get here if WindowID is not already in list, and must be added. */
    int cell_to_use = empty_cell != -1 ? empty_cell : size;
    
    WindowIDs[cell_to_use] = WindowID_local;
    TR_DEBUG2(TESTPROG_SUPPORT,BIT_2,0,"Exit EV_TestProg::GlobalRegister(WindowID=%08x) new index=%d",
              WindowID_local , ii );
}

void EV_TestProg::GlobalRegisterSocket( unsigned the_SocketID )
{
   TR_DEBUG4( TESTPROG_SUPPORT, BIT_2, 0, "Enter EV_TestProg::"
              "GlobalRegisterSocket( the_SocketID = %d ) this = %0*x, %s",
              the_SocketID , int(sizeof(uintptr_t)<<1), this, to_cmd_line() );
   tr_check_shm_sem_c CheckSem( __FILE__,__LINE__ );

   // See if it is already in the list. If so, were going to ignore it.  Also
   // look for any empty cells, in case this WindowID is not in list and will
   // need to be added. 

   int size = my_SocketIDs.LargestDefined() + 1;
   int empty_cell = -1;
   int ii = 0;
   for( ii = 0; ii < size; ii++ ) 
   {
      if( the_SocketID == my_SocketIDs[ ii ] )  // already in list
      {
         UsageCounts[ ii ] = UsageCounts[ ii ] + 1;
         TR_DEBUG3( TESTPROG_SUPPORT, BIT_2, 0, "Exit EV_TestProg::"
                    "GlobalRegisterSocket( the_SocketID= %d ) existing at "
                    "index = %d with usage %d", the_SocketID , ii,
                    UsageCounts[ ii ] );
         return;
      }
      if( my_SocketIDs[ ii ] == 0 ) empty_cell = ii;
   }
    
   // Get here if the_SocketID is not already in list, and must be added.
   int cell_to_use = empty_cell != -1 ? empty_cell : size;
    
   my_SocketIDs[ cell_to_use ] = the_SocketID;
   UsageCounts[ cell_to_use ] = 1;
   TR_DEBUG3( TESTPROG_SUPPORT, BIT_2, 0, "Exit EV_TestProg::"
              "GlobalRegisterSocket( the_SocketID = %d ) new index = %d with"
              " usage %d", the_SocketID, ii, UsageCounts[ ii ] );
} // EV_TestProg::GlobalRegisterSocket */

void EV_TestProg::
GlobalUnregister(long WindowID_local)
{
    TR_DEBUG4(TESTPROG_SUPPORT,BIT_4,0,
              "Enter EV_TestProg::GlobalUnregister(WindowID=%08x) this = %0*x, %s",
              WindowID_local, int(sizeof(uintptr_t)<<1), this, to_cmd_line());
    
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
    // Find in the list, then remove from list. If its not there, its not there! Dont punish the user.
    
    int size = WindowIDs.LargestDefined() + 1;
    for (int ii = 0; ii < size; ii++ )
    {
	if ( WindowID_local == WindowIDs[ii] ) // Found it!
	{
	    WindowIDs[ii] = 0;
	    TR_DEBUG2(TESTPROG_SUPPORT,BIT_4,0,
                      "Exit EV_TestProg::GlobalUnregister(WindowID=%08x) success, index=%d", 
                      WindowID_local, ii );
	    return;
	}
    }
    TR_DEBUG1(TESTPROG_SUPPORT,BIT_4,0,
              "Exit EV_TestProg::GlobalUnregister(WindowID=%08x) is not in the list", WindowID_local );
}

void EV_TestProg::GlobalUnregisterSocket( unsigned the_SocketID )
{
   TR_DEBUG4( TESTPROG_SUPPORT, BIT_4, 0, "Enter EV_TestProg::"
              "GlobalUnregisterSocket( the_SocketID = %d ) this = %0*x, %s",
              the_SocketID, int(sizeof(uintptr_t)<<1), this, to_cmd_line() );
    
   tr_check_shm_sem_c CheckSem( __FILE__,__LINE__ );
   // Find in the list, then remove from list. If its not there, its not there!
   // Dont punish the user.
    
   int size = my_SocketIDs.LargestDefined() + 1;
   for( int ii = 0; ii < size; ii++ )
   {
      if( the_SocketID == my_SocketIDs[ii] ) // Found it!
      {
         TR_DEBUG3( TESTPROG_SUPPORT, BIT_4, 0, "Exit EV_TestProg::"
                    "GlobalUnregisterSocket( the_SocketID = %d) success, "
                    "index = %d with usage %d", the_SocketID, ii,
                    UsageCounts[ ii ] );
         if( UsageCounts[ ii ] > 0 ) UsageCounts[ ii ] = UsageCounts[ ii ] - 1;
         if( UsageCounts[ ii ] == 0 ) my_SocketIDs[ ii ] = 0;
         TR_DEBUG3( TESTPROG_SUPPORT, BIT_4, 0, "Exit EV_TestProg::"
                    "GlobalUnregisterSocket( the_SocketID = %d) after "
                    "unregister: my_socket = %d with usage %d", the_SocketID,
                    my_SocketIDs[ ii ], UsageCounts[ ii ] );
         return;
      }
   }
   TR_DEBUG1( TESTPROG_SUPPORT, BIT_4, 0, "Exit EV_TestProg::"
              "GlobalUnregisterSocket( the_SocketID = %d ) is not in the list",
              the_SocketID );
} //  EV_TestProg::GlobalUnregisterSocket */

void EV_TestProg::
GlobalUpdate(int p1, int p2, int p3, int p4 )
{
    TR_DEBUG7(TESTPROG_SUPPORT,BIT_6,0,
	      "Enter EV_TestProg::GlobalUpdate(%d,%d,%d,%d) this=%0*x, %s",
              p1, p2, p3, p4, int(sizeof(uintptr_t)<<1), this, to_cmd_line() );
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
    int size	= WindowIDs.GetSize();
    int counter	= 0;
    int ii = 0;
    for (ii = 0; ii < size; ii++ )
    {
	TR_DEBUG2(TESTPROG_SUPPORT,BIT_6,0,
		  "In    EV_TestProg::GlobalUpdate() WindowIDs[%d]=%08x",
		  ii, WindowIDs[ii] );
	if (WindowIDs[ii] != 0)
	{
            EV_TestProgPtr temp = *this; // gets rid of a compile warning.
	    WN.SendEvent(WindowIDs[ii], temp, p1, p2, p3, p4);
	    counter++;
	}
    }
    TR_DEBUG9(TESTPROG_SUPPORT,BIT_6,0,
	      "Exit  EV_TestProg::GlobalUpdate(%d,%d,%d,%d) "
	      "this = %0*x, %s sent %d of %d",
              p1, p2, p3, p4, int(sizeof(uintptr_t)<<1), this, to_cmd_line(), counter, size );
    
    TR_DEBUG7( TESTPROG_SUPPORT, BIT_6, 0, "Enter EV_TestProg::"
               "GlobalUpdate( %d, %d, %d, %d ) this = %0*x, %s  [SOCKET]",
               p1, p2, p3, p4, int(sizeof(uintptr_t)<<1), this, to_cmd_line() );
    size = my_SocketIDs.GetSize();
    for( ii = 0, counter = 0; ii < size; ii++ )
       if( my_SocketIDs[ ii ] != 0 )
       {
          EV_TestProgPtr temp = *this;
          WN.SendEvent( my_SocketIDs[ ii ], temp, p1, p2, p3, p4, 1 );
          counter++;
       }
    TR_DEBUG9( TESTPROG_SUPPORT, BIT_6, 0, "Exit EV_TestProg::GlobalUpdate( "
               "%d, %d, %d, %d) this = %0*x, %s sent %d of %d  [SOCKET]",
               p1, p2, p3, p4, int(sizeof(uintptr_t)<<1), this, to_cmd_line(), counter, size );
}

TransCounter64 EV_TestProg::
GetPersistance(ExprPersistanceType persist)
{
    static TransCounter64 InvalidCnt(-1);
    return (((this != NULL)
	     && (persist >= PERSIST_NONE)
	     && (persist < PERSIST_LAST))
	    ? expr_persistance[persist]
	    : InvalidCnt);
}

void EV_TestProg::
StrobePersistance(ExprPersistanceType persist)
{
    if ((this == NULL)
	|| (persist < PERSIST_NONE)
	|| (persist >= PERSIST_LAST))
	return;
    expr_persistance[persist] = ev_SystemAssignTransactionCount();	
}



int EV_TestProg::
AllocateFlowNodeId (const EVO_FlowNode &fn)
{
    EVO_FlowNodePtr temp (fn);
    int ret = FlowNodeIDs.FindPtr (temp);
    if (ret < 1) {
	ret = FlowNodeIDs.FindEmpty (1);
	tr_assert (ret > 0);
	FlowNodeIDs[ret] = temp;
    }
    return ret;
}

void EV_TestProg::
DeallocateFlowNodeId (int fid)
{
    if ((fid > 0) && (fid < FlowNodeIDs.GetSize ()))
	FlowNodeIDs.Zap (fid);
}

int EV_TestProg::
AllocateDigitalId (const EV_DigitalBase &digital)
{
    EV_DigitalPtr temp (digital);
    int ret = DigitalIDs.FindPtr (temp);
    if (ret < 1) {
	ret = DigitalIDs.FindEmpty (1);
	tr_assert (ret > 0);
	DigitalIDs[ret] = temp;
    }
    return ret;
}

void EV_TestProg::
DeallocateDigitalId (int id)
{
    if ((id > 0) && (id < DigitalIDs.GetSize ()))
	DigitalIDs.Zap (id);
}

const EVO_PatSetup *EV_TestProg::
GetPatSetup (int id) const
{
    if ((id > 0) && (id < DigitalIDs.GetSize ()))
	return (const EVO_PatSetup *) DigitalIDs[id].dref () -> GetPatSetup ();
    return NULL;
}

/*ev_dig_controller_t EV_TestProg::
GetDigitalType (int id) const
{
    if ((id > 0) && (id < DigitalIDs.GetSize ()))
	return DigitalIDs[id].dref () -> GetDigControllerType ();

}*/

const EVO_FlowNode *EV_TestProg::
GetFlowNode (int fid) const
{
    if ((fid > 0) && (fid < FlowNodeIDs.GetSize ()))
	return (const EVO_FlowNode *) FlowNodeIDs[fid].dref ();
    return NULL;
}


int EV_TestProg::
AllocateSpecId (const EVO_Spec &spec)
{
    EVO_SpecPtr temp (spec);
    int ret = SpecTableIDs.FindPtr (temp);
    if (ret < 1) {
	ret = SpecTableIDs.FindEmpty (1);
	tr_assert (ret > 0);
	SpecTableIDs[ret] = temp;
    }
    return ret;
}

void EV_TestProg::
DeallocateSpecId (int sid)
{
    if ((sid > 0) && (sid < SpecTableIDs.GetSize ()))
	SpecTableIDs.Zap (sid);
}

const EVO_Spec *EV_TestProg::
GetSpec (int sid) const
{
    if ((sid >= 0) && (sid < SpecTableIDs.GetSize ()))
	return SpecTableIDs[sid].dref ();
    return NULL;
}

int EV_TestProg::
GetNumSpecs () const
{
    return SpecTableIDs.LargestDefined () + 1;
}

int EV_TestProg::
AllocateMaskId (const EVO_Mask &mask)
{
    EVO_MaskPtr temp (mask);
    int ret = MaskIDs.FindPtr (temp);
    if (ret < 1) {
	ret = MaskIDs.FindEmpty (1);
	tr_assert (ret > 0);
	MaskIDs[ret] = temp;
    }
    return ret;
}

void EV_TestProg::
DeallocateMaskId (int mid)
{
    if ((mid > 0) && (mid < MaskIDs.GetSize ()))
	MaskIDs.Zap (mid);
}

const EVO_Mask *EV_TestProg::
GetMask (int mid) const
{
    if ((mid >= 0) && (mid < MaskIDs.GetSize ()))
	return MaskIDs[mid].dref ();
    return NULL;
}

int EV_TestProg::
GetSpecCxtID(const VIntArray &cxt)
{
    int len = cxt.LargestDefined() + 1;
    if (len > 0) {
	const int *comp = cxt.GetArray();
	if (comp != NULL) {
    	    int Num = SpecCxtIDs.LargestDefined() + 1;
	    for (int ii = 1; ii < Num; ii++) {
		int *arr = SpecCxtIDs[ii].GetArray();
		if (arr != NULL) {
		    if ((arr[0] == len) && (memcmp(comp, &(arr[1]), len * sizeof(int)) == 0))
			return ii;
		}
	    }
	    if (Num < 1)
		Num = 1;		/* Initially Num will be zero which is reserved */
	    SpecCxtIDs[Num].PreSize(len);
	    int *arr = SpecCxtIDs[Num].GetArray();
	    if (arr != NULL) {
		arr[0] = len;
		memcpy(&(arr[1]), comp, len * sizeof(int));
		return Num;
	    }
	}
    }
    return 0;
}

boolean EV_TestProg::
StuffSpecCxt(int cid, VIntArray &cxt)
{
    int Num = SpecCxtIDs.LargestDefined() + 1;
    cxt.Zap();
    if ((cid > 0) && (cid < Num)) {
	int *arr = SpecCxtIDs[cid].GetArray();
	if ((arr != NULL) && (arr[0] > 0)) {
	    cxt.PreSize(arr[0] - 1);
	    int *arr2 = cxt.GetArray();
	    if (arr2 != NULL) {
		memcpy(arr2, &(arr[1]), arr[0] * sizeof(int));
		return TRUE;
	    }
	}
    }
    return FALSE;
}

int EV_TestProg::
AllocateLevelsId (const BaseSymbol &level)
{
    LevelsPtr temp (level);
    int ret = LevelsIDs.FindPtr (temp);
    if (ret < 1) {
	ret = LevelsIDs.FindEmpty (1);
	tr_assert (ret > 0);
	LevelsIDs[ret] = temp;
    }
    return ret;
}

void EV_TestProg::
DeallocateLevelsId (int id)
{
    if ((id > 0) && (id < LevelsIDs.GetSize ()))
	LevelsIDs.Zap (id);
}

BaseSymbol *EV_TestProg::
GetLevels (int id) const
{
    if ((id >= 0) && (id < LevelsIDs.GetSize ()))
	return (BaseSymbol *)LevelsIDs[id].dref ();
    return NULL;
}

//--------------------------
int EV_TestProg::AllocateWaveformTableId(const UNO_WaveformTable &wfSet)
{
    UNO_WaveformTablePtr temp(wfSet);
    int ret = WaveformTableIDs.FindPtr(temp);
    if (ret < 1) {
		ret = WaveformTableIDs.FindEmpty(1);
		tr_assert(ret > 0);
		WaveformTableIDs[ret] = wfSet;
    }
    return ret;
}

void EV_TestProg::DeallocateWaveformTableId(int id)
{
    if (id > 0 && id < WaveformTableIDs.GetSize())
		WaveformTableIDs.Zap(id);
}

const UNO_WaveformTable *EV_TestProg::GetWaveformTable(int id) const
{
    return (id > 0 && id < WaveformTableIDs.GetSize() ? WaveformTableIDs[id].dref() : 0);
}

int EV_TestProg::GetNumWaveformTables() const
{
    return WaveformTableIDs.LargestDefined() + 1;
}

//--------------------------

int 
EV_TestProg::AllocateObjectId(const BaseSymbol &object)
{
    BaseSymbolPtr temp (object);
    int ret = ObjectIDs.FindPtr (temp);
    if (ret < 1) {
        ret = ObjectIDs.FindEmpty (1);
        tr_assert (ret > 0);
        ObjectIDs[ret] = temp;
    }
    return ret;
}
void 
EV_TestProg::DeallocateObjectId (int id)
{
    if ((id > 0) && (id < ObjectIDs.GetSize ()))
        ObjectIDs.Zap (id);
}
BaseSymbol *
EV_TestProg::GetObject(int id) const
{
    if ((id >= 0) && (id < ObjectIDs.GetSize ()))
        return (BaseSymbol *)ObjectIDs[id].dref ();
    return NULL;
}

int EV_TestProg::
AllocateCalibrationId()
{
    int cal_id = -1;
    if ((cal_id = FreeCalID.Pop()) == INT_MIN)
        // means that the free cal id stack was empty
    {
        cal_id = NextCalID++;
    }
    return cal_id;
}

EV_Plid EV_TestProg::
AllocatePatternLabelIndex(const EV_PatternLabelDataPtr &ptr)
{
    // Go though the PatternLabelList to find first empty slot from ActivePatternLabelListIndex onwards
    // Note : At present this is set as a running number, so all the Allocate would get unique index
    //        and Deallocated indexes are never used again. (using they was creating problem, since
    //        Plid is cached by PatternExec object)
    do {
	ActivePatternLabelListIndex++;
    } while (!PatternLabelList[ActivePatternLabelListIndex].IsNull());
    PatternLabelList[ActivePatternLabelListIndex] = ptr;
    return *(EV_Plid*)&ActivePatternLabelListIndex;
}

void EV_TestProg::
DeallocatePatternLabelIndex(const EV_Plid &id)
{
    int index = int(id);
    tr_assert(index >= 0);
    PatternLabelList[index].SetNull(); 
}

EV_PatternLabelData *EV_TestProg::
GetPatternLabelData(const EV_Plid &id)
{
    int index = int(id);
    tr_assert(index >= 0);
    return PatternLabelList[index].dref();
}
boolean EV_TestProg::
ValidSSId(int Id, unsigned32 tc)
{
    if (ValidSSId(Id))
	return (ev_StoredStateId::GetTC((unsigned32)(StoredStateIdList[Id])) == tc) ? TRUE : FALSE;
    return FALSE;
}

void EV_TestProg::
#if PHASE_EV_LIB
ClearSSId(boolean FOR_ASSERT( ClearTPA ) )
#else
ClearSSId(boolean ClearTPA)
#endif
{
    TR_DEBUG1(EV_STORED_STATE,BIT_3,0 ,
	      "EV_TestProg::ClearSSId() size = %d",
	      StoredStateIdList.GetSize());

    tr_check_shm_sem_c CheckShm(__FILE__,__LINE__);
#if PHASE_EV_LIB
    tr_assert (ClearTPA == FALSE);
#endif
    for (int cnt = 0; cnt < StoredStateIdList.GetSize(); cnt++)
    {
#if PHASE_EXEC_LIB
	if (ClearTPA)
	{
	    if (ValidSSId (cnt))
	      (ev_StoredStateId((unsigned32)(StoredStateIdList[cnt]))).Delete ();
	}
#endif
	StoredStateIdList.Zap(cnt);
    }
    StoredStateTotal = 0;
    ev_StoredStateId::IncrementTC();
}

void EV_TestProg::
ClearPGID()
{
    TR_DEBUG1(GHOST,BIT_3,0 ,
	      "EV_TestProg::ClearPGID() size = %d",
	      GroupList.LargestDefined());
	tr_check_shm_sem_c CheckShm(__FILE__,__LINE__);

    int cnt = GroupList.LargestDefined();
    EV_PinGroupData *ptr = NULL;
    while(cnt > 0)
    {
	ptr = GroupList[EV_GROUP_START + (cnt--)].dref();
	TR_DEBUG3(GHOST, BIT_3,0, 	
		  "EV_TestProg::ClearPGID() clearing index %d "
		  "pgid = %d IS_PGID=%d", 
		  cnt, ptr->GetPGID(), IS_PGID(ptr->GetPGID()));
	if ((ptr != NULL)
	    && (IS_PGID(ptr->GetPGID())))
			// Not send to Hardware yet
	{
	    ptr->SetStatus(FALSE);
	}
    }
}


/* ***************************************************************************** */

boolean EV_TestProg::
IsUserTypeProgram () const              
{ 
    return ((DiagProg == EV_DEVICE_PROG) ||
//	    (DiagProg == EV_CHECKER_PROG) ||
	    (DiagProg == EV_VER_PROG) ||
	    (DiagProg == EV_SUPPORT_DIAG)); 
}

bool EV_TestProg::IsUDSProgram() const           
{ 
    return (DiagProg == UDSHeadlinePresent ||
            DiagProg == UDSBoardUser       ||
            DiagProg == UDSEngDev);
}

/* We need to distinguish a board diagnostic (cal/check/verify)
 * from an end-user diag application.  (163665)
 * Returns:  TRUE for board diagnostic, FALSE for non-diags or for diag applications.
 */
bool EV_TestProg::IsBoardDiagnostic() const
{
    return (DiagProg == UDSBoardUser);
}

const char *ev_EV_DIAG_PROG_MODE_toName (EV_DIAG_PROG_MODE mode)
{
    switch (mode) {
    	case EV_DEVICE_PROG:		return "DeviceProgram";
    	case EV_CHECKER_PROG:		return "CheckerProgram";
    	case EV_VER_PROG:		return "Verification";
    	case EV_SUPPORT_DIAG:		return "SupportDiagnostic";
        case EV_DIAG_PROG:		return "Diagnostic";
        case EV_DIAG_PROG_TWO_CONTEXT:	return "DualDiagnostic";
        case UDSBoardUser:          	return "UDSBoardUser";
        case UDSEngDev:          	    return "UDSEngDev";
    	case EV_MAX_PROG_TYPE:
	default:
	    break;
    }
    return "Unknown";
}

/* ***************************************************************************** */

void EV_TestProg::
ClearDiagLoops()
{
    tr_sp -> diag_loop_status = 0;
    if (NDiagLoops > 0)
    	NDiagLoops = 0;
}

int EV_TestProg::
AddDiagLoop(const char *name)
{
    if (name != NULL) {
	SetDiagBreakpoint();
	DiagLoopNames[NDiagLoops].strcpy(name, BASE_SHMINFO);
	NDiagLoops++;
	return NDiagLoops - 1;
    }
    return -1;
}

void EV_TestProg::
SetDiagBreakpoint()
{
    if (NDiagLoops < 0)
	NDiagLoops = 0;
}

boolean EV_TestProg::
DiagBreakpointValid() const
{
    return (NDiagLoops >= 0) ? TRUE : FALSE;
}

int EV_TestProg::
GetNumDiagLoops() const
{
    return NDiagLoops;
}

const char *EV_TestProg::
GetDiagLoopName(int which) const
{
    if ((which >= 0) && (which < NDiagLoops))
	return DiagLoopNames[which].dref();
    return "";
}

boolean EV_TestProg::
StartDiagLoop(int which)
{
    if ((which >= 0) && (which < NDiagLoops)) {
	if (StopDiagLoop())
		sleep(1);		/* insure time for processes to complete */
	ev_ObjectDataTransport *tran = DiagTrans.dref();
	if (tran == NULL) {
	    tran = new(BASE_SHMINFO) ev_ObjectDataTransport(EV_RESERVED_WORD, RunTimeRec.dref(), CA_DiagLoop);
	    DiagTrans = *tran;
	}
	tran -> SetArbData(which);
	if (tran -> ExecuteSync()) {
	    for (int ii = 0; ii < 10; ii++) {
		if (tr_sp -> diag_loop_status > 0)
		    return TRUE;
	    }
	}
    }
    return FALSE;
}

boolean EV_TestProg::
StopDiagLoop()
{
    boolean ret = (tr_sp -> diag_loop_status > 0) ? TRUE : FALSE;
    tr_sp -> diag_loop_status = 0;
    return ret;
}

//------------------------------------------------------------------------------
bool EV_TestProg::loadedDefaultDll( void )
{
   if( EV_CURTP->getSessionType() != EVX_UNISON_SESSION_TYPE ) return false;

   SharedMemory::lock shmLock;	
   if( !isDefaultDllLoaded() )
   {
      const char *defaultPath = 0;
      defaultPath = GetAioDefaultPath();
      my_utlPaths->installLibraries(defaultPath);
      my_dllLoadedAlready = true;
   }
   return my_dllLoadedAlready;
}

bool EV_TestProg::resetSearchPaths( void )
{
   SharedMemory::lock shmLock;
   return my_utlPaths->clearSearchPath();
}

bool EV_TestProg::useDefaultSearchPath( void )
{
   return my_utlPaths->generateLoadedPaths( "", true );
}

bool EV_TestProg::updateLoadedPaths( void )
{
   return my_utlPaths->generateLoadedPaths();
}

bool EV_TestProg::foundInSearchPath(const char *filename) const
{
   return (my_utlPaths->getFoundLibIndex(filename, false) >= 0);
}

void EV_TestProg::addSearchPathLib(const char *filename, unsigned int status)
{
   my_utlPaths->addFoundLib(filename, static_cast<SearchPathLibStatus>(status));
}

void EV_TestProg::loadLastSearchPath()
{
   const char *defaultPath = 0;
   {
      SharedMemory::lock shmLock;	
      defaultPath = GetAioDefaultPath();
   }
   my_utlPaths->loadLastSearchPath(defaultPath);
}


/* ***************************************************************************** */

void EV_TestProg::
DebugDump (FILE * fout, int indent, const char *section)
			// Please list all fields of the TestProg object - even
			// if they are dumped elsewhere. Fields are grouped in
			// sections. If you add a new section, also add to the
			// testprog_usage() routine in the shmem program. Please
			// note the indentation scheme. Each section header is
			// indented by one. All the field information is
			// indented by two. If the field information is a list,
			// the header for the list is indented by 2 and the
			// information in the list is indented by 3. 
{
    EVO_TestProgData *testProgData = NULL;

    assertTestProgData(testProgData);
    char *debug_section = strdup(section);

    if (strcmp (section, "all") == 0)
	section	= NULL;
    fprintf (fout, "%sDebugDump of EV_TestProg. this=%0*tx\n",
	     EV_NS(Indent (indent)), int(sizeof(uintptr_t)<<1), (uintptr_t)this);//32_to_64_porting

    int no_dump = ( section ? 0 : 1 );
	int ii;
	if (DumpEnable(fout, section, "Stage2", ""))
	{
	    fprintf (fout, "%sStage2Ptr=%s\n",
		     EV_NS(Indent(indent+2)), EV_NS(Stage2Ptr.to_cmd_line()));
            no_dump = 1;
	}

	if (DumpEnable(fout, section, "children", ""))
	{
	    fprintf (fout, "%sEV_Children (process ids):\n", EV_NS(Indent (indent + 2)));
	    for (ii = 0; ii < EV_Children.GetSize (); ii++)
		fprintf (fout, "%sEV_Children[%3d]=%d\n",
			 EV_NS(Indent (indent + 3)), ii, EV_Children[ii]);
            no_dump = 1;
	}

	if (DumpEnable(fout, section, "status", ""))
	{
	    fprintf (fout, "\n%sStatus Window variables\n", EV_NS(Indent (indent + 1)));
	    
            fprintf (fout, "%sFileName:            %s\n",
		     EV_NS(Indent (indent + 2)), EV_NS(GetDir()));

            fprintf (fout, "%sPathName:            %s\n",
		     EV_NS(Indent (indent + 2)), EV_NS(testProgData->GetPathName()));

            fprintf (fout, "%sProgFileName:        %s\n",
		     EV_NS(Indent (indent + 2)), EV_NS(testProgData->GetProgFileName()));

	    fprintf (fout, "%sObjName:             %s\n",
		     EV_NS(Indent (indent + 2)), EV_NS(GetProgName()));
            fprintf( fout, "%sRevision:            %f\n", EV_NS( Indent( indent + 2 )),
                     my_eva_revision );
	    fprintf (fout, "%sState:               %d\n", EV_NS(Indent (indent + 2)), State);
	    fprintf (fout, "%sRunMode:             %d\n", EV_NS(Indent (indent + 2)), RunMode);
            fprintf (fout, "%sCaptureHaltFlag:     %d\n", EV_NS(Indent (indent + 2)), CaptureHaltFlag);
	    fprintf (fout, "%sFailMode:            %d\n", EV_NS(Indent (indent + 2)), FailMode);
	    fprintf (fout, "%sLoopNum:             %d\n", EV_NS(Indent (indent + 2)), GetLoopNum());
	    fprintf (fout, "%sCurSiteSerial.site1: %d\n", EV_NS(Indent (indent + 2)), GetCurSerial(1));
	    fprintf (fout, "%sHead:                %d\n", EV_NS(Indent (indent + 2)), GetHead());
            fprintf (fout, "%sCurExecutionNo:      %d\n", EV_NS(Indent (indent + 2)), GetCurExecutionNo());
	    fprintf (fout, "%sCurBin not displayed\n", EV_NS(Indent (indent + 2)));
            const char* indStr = EV_NS( Indent( indent + 2 ));
            fprintf (fout, "%sMainBackgroundResult %d\n", indStr, getMainBackgroundResults());
            fprintf (fout, "%sSessionType          %d\n", indStr, getSessionType() );
            fprintf (fout, "%sShowAllExecTime      %d\n", EV_NS(Indent (indent + 2)), isShowAllExecTime());
            fprintf (fout, "%sQAMode:              %d\n", EV_NS(Indent(indent + 2)), QAMode);
            fprintf (fout, "%sSamplingEnable      %d\n", EV_NS(Indent (indent + 2)), GetSamplingEnable());
            fprintf (fout, "%sSkippingEnable      %d\n", EV_NS(Indent (indent + 2)), GetSkippingEnable());
            fprintf (fout, "%sExtendedValidationMode %d\n", EV_NS(Indent (indent + 2)), GetExtendedValidationMode());
            fprintf (fout, "%sDisableAllCompression %d\n", EV_NS(Indent (indent + 2)), GetDisableAllCompression());
            // BSB 150549 11-20-2013 TransientDetect support
            fprintf (fout, "%svoltageEnable         %d\n", EV_NS(Indent (indent + 2)), GetTransientDetect("VoltageEnable"));//32_to_64_porting
            fprintf (fout, "%scurrentEnable         %d\n", EV_NS(Indent (indent + 2)), GetTransientDetect("CurrentEnable"));//32_to_64_porting
            no_dump = 1;
	}

	if (DumpEnable(fout, section, "lot", ""))
	{
	    fprintf (fout, "\n%sLot Information variables\n", EV_NS(Indent (indent + 1)));
	    fprintf (fout, "%sDevice:        \t%s\n", EV_NS(Indent (indent + 2)), EV_NS(GetDevice()));
	    fprintf (fout, "%sFirstSerial[1]:   \t%d\n", EV_NS(Indent (indent + 2)), GetFirstSerial(1));
	    fprintf (fout, "%sNextSerial[1]:   \t%d\n", EV_NS(Indent (indent + 2)), GetNextSerial(1));
	    fprintf (fout, "%sLotStartTime:  \t%s\n", EV_NS(Indent (indent + 2)), GetLotStartTime());
	    fprintf (fout, "%sLotId:         \t%s\n", EV_NS(Indent (indent + 2)), EV_NS(GetLotId()));
	    fprintf (fout, "%sSublotId:      \t%s\n", EV_NS(Indent (indent + 2)), EV_NS(GetSublotId()));
	    fprintf (fout, "%sLotStatus.test=%d, LotStatus.burn=%d\n", EV_NS(Indent (indent + 2)), GetLotStatus().test, GetLotStatus().burn);
	    fprintf (fout, "%sLotDesc:       \t%s\n", EV_NS(Indent (indent + 2)), EV_NS(GetLotDesc()));
	    fprintf (fout, "%sProdId:        \t%s\n", EV_NS(Indent (indent + 2)), EV_NS(GetProdId()));
	    fprintf (fout, "%sFabId:         \t%s\n", EV_NS(Indent (indent + 2)), EV_NS(GetFabId()));
	    fprintf (fout, "%sWaferId:       \t%s\n", EV_NS(Indent (indent + 2)), EV_NS(GetWaferId()));
	    fprintf (fout, "%sPHID:          \t%s\n", EV_NS(Indent (indent + 2)), EV_NS(GetPHId()));
	    fprintf (fout, "%sUser:          \t%s\n", EV_NS(Indent (indent + 2)), EV_NS(GetUser()));
	    fprintf (fout, "%sOperatorTm:    \t=%s\n", EV_NS(Indent (indent + 2)), EV_NS(GetOpTime()));
	    fprintf (fout, "%sOperator:      \t%s\n", EV_NS(Indent (indent + 2)), EV_NS(GetOperator()));
	    fprintf (fout, "%sShift:         \t%s\n", EV_NS(Indent (indent + 2)), EV_NS(GetShift()));
            no_dump = 1;
	}

	if (DumpEnable(fout, section, "controls", ""))
	{
	    fprintf (fout, "\n%sMode Controls\n", EV_NS(Indent (indent + 1)));
	    int num = GetNumberModeControls();
	    for (ii = 0; ii < num; ii++)
		fprintf (fout, "%s%s = %s, force = %s\n", EV_NS(Indent (indent + 2)), EV_NS(GetModeControlName(ii)), 
				GetModeControlValue(ii) ? "true" : "false", GetModeControlForce(ii) ? "true" : "false");
	    fprintf (fout, "\n%sUser Controls\n", EV_NS(Indent (indent + 1)));
	    num = GetNumberUserControls();
	    for (ii = 0; ii < num; ii++)
		fprintf (fout, "%s%s = %s\n", EV_NS(Indent (indent + 2)), EV_NS(GetUserControlName(ii)), 
				GetUserControlValue(ii) ? "true" : "false");
        fprintf (fout, "\n%sPrivacyDefault: %d\n", EV_NS(Indent (indent + 1)), static_cast<int>(PrivacyDefault));
        fprintf (fout, "%sHasPrivatePrivacy: %d\n", EV_NS(Indent (indent + 1)), HasPrivatePrivacy);
        fprintf (fout, "%sIsProtectedProgram: %d\n", EV_NS(Indent (indent + 1)), IsProtectedProgram);

	}
	if (DumpEnable(fout, section, "tester", ""))
	{
	    fprintf (fout, "\n%sTester Status\n", EV_NS(Indent (indent + 1)));
	    fprintf (fout, "%sTsName:       \t%s\n", EV_NS(Indent (indent + 2)), EV_NS(GetTsName()));
	    fprintf (fout, "%sTcName:       \t%s\n", EV_NS(Indent (indent + 2)), EV_NS(GetTcName()));
	    fprintf (fout, "%sTesterType:   \t%s\n", EV_NS(Indent (indent + 2)), EV_NS(GetTesterType()));
	    fprintf (fout, "%sTesterUsage:  \t%d\n", EV_NS(Indent (indent + 2)), TesterUsage);
	    fprintf (fout, "%sLoadTime:     \t=%s\n", EV_NS(Indent (indent + 2)), EV_NS(GetLoadTime()));
	    fprintf (fout, "%sTestMode:     \t=%d\n", EV_NS(Indent (indent + 2)), TestMode);
            no_dump = 1;
	}

	if (DumpEnable(fout, section, "paramcheck", ""))
	{
	    fprintf (fout, "\n%sParamCheck\n", EV_NS(Indent (indent + 1)));
	    fprintf (fout, "%sParamCheck:   \t=%d\n", EV_NS(Indent (indent + 2)), GetParamCheck());
	    fprintf (fout, "%sCheckSpecsOnFlownode:=%s\n", EV_NS(Indent (indent + 2)), EV_NS(BooleanName(GetCheckSpecsOnFlownode())));
	    fprintf (fout, "%stpa_load_flag:\t=%d\n", EV_NS(Indent (indent + 2)), tpa_load_flag);
	    fprintf (fout, "%sForcePatternReloadFlag:\t=%d\n", EV_NS(Indent (indent + 2)), force_pattern_reload_flag);
	    fprintf (fout, "%sForcePatternReload:\t=%d\n", EV_NS(Indent (indent + 2)), force_pattern_reload);
	    fprintf (fout, "%sSkipPatternLoad:\t=%d\n", EV_NS(Indent (indent + 2)), skip_pattern_load);
	    fprintf (fout, "%sGenericWalk_Service:\t=%d\n", EV_NS(Indent (indent + 2)), GenericWalk_Service);
	    fprintf (fout, "%sGenericWalk_ObjectType:\t=%d\n", EV_NS(Indent (indent + 2)), GenericWalk_ObjectType);
	    fprintf (fout, "%sGenericWalk_ExecuteFlags:\t=0x%08x\n", EV_NS(Indent (indent + 2)), GenericWalk_ExecuteFlags);
	    fprintf (fout, "%sGenericWalk_ObjectsProcessed.LargestDefined () + 1:\t=%d\n", EV_NS(Indent (indent + 2)), (GenericWalk_ObjectsProcessed.LargestDefined () + 1));
	    fprintf (fout, "%sdc_up_to_date: \t%s\n", EV_NS(Indent (indent + 2)), EV_NS(BooleanName (dc_up_to_date)));
	    fprintf (fout, "%stpa_up_to_date:\t%s\n", EV_NS(Indent (indent + 2)), EV_NS(BooleanName (tpa_up_to_date)));
	    fprintf (fout, "%sTPA_Dirty:\n", EV_NS(Indent (indent + 2)));
	    TPA_Dirty.DebugDump(fout, indent+2);
            fprintf (fout, "%sneedsParamCheck:\t%s\n",EV_NS(Indent (indent + 2)), EV_NS(BooleanName (needsParamCheck))); 
            no_dump = 1;
        fprintf (fout, "%sForcePinsNullFlag:\t=%s\n", EV_NS(Indent (indent + 2)), (ForcePinsNull ? "T":"F"));
        fprintf (fout, "%sLoadWithNoBinaries:\t=%s\n", EV_NS(Indent (indent + 2)), (LoadWithNoBinaries ? "T":"F"));
        }

	if (DumpEnable(fout, section, "breakstack", ""))
	{
	    fprintf (fout, "%sBreakStack:   \tSize=%d, Stack:\n", EV_NS(Indent (indent + 2)), BreakStackSize);
	    fprintf (fout, "%sBreakId:     \t%d\n", EV_NS(Indent (indent + 2)), BreakId);
	    for (ii = 0; ii < BreakStackSize; ii++)
		fprintf (fout, "%sBreakStack[%3d]:\t%s=%s\n", EV_NS(Indent (indent + 2)), ii, EV_NS(BreakStack[ii].to_cmd_line ()), EV_NS(BreakStack[ii].dref ()));
            no_dump = 1;
	}

        if (DumpEnable(fout, section, "breakpoint", ""))
        {
            fprintf(fout, "%sBreakpointCore:\n", EV_NS(Indent(indent)) );
            GetBreakpointCore()->DebugDump(fout, indent+1);
            fprintf(fout, "%sBreakpoints:\n", EV_NS(Indent(indent)) );
            GetBreakpoints()->DebugDump(fout, indent+1);
            no_dump = 1;
        }

	if (DumpEnable(fout, section, "trigger", ""))
	{
	    fprintf (fout, "\n%sTrigger\n", EV_NS(Indent (indent + 1)));
	    fprintf (fout, "%sEticTriggers:\n", EV_NS(Indent(indent+2)));
	    int num = EticTrigger.LargestDefined() + 1;
	    for (int jj = 0; jj < num; jj++)
	    {
		EV_TriggerSet* ts = EticTrigger[jj].dref(); 
		fprintf (fout, "%s%s, %08x, %08x\n",
			 EV_NS(Indent(indent+3)), EV_NS(ts->GetName()),
			 ts->GetBefore().CheckTrigger(),
			 ts->GetAfter().CheckTrigger()); 
	    }
	    fprintf (fout, "%sActiveTrigger:\t%s=%s\n", EV_NS(Indent (indent + 2)), EV_NS(ActiveTrigger.to_cmd_line ()), EV_NS(ActiveTrigger -> GetFullName ()));
	    fprintf (fout, "%sBeforeArray not displayed\n", EV_NS(Indent (indent + 2)));
	    fprintf (fout, "%sAfterArray not displayed\n", EV_NS(Indent (indent + 2)));
	    fprintf (fout, "%sBeforeObjectTrigger not displayed\n", EV_NS(Indent (indent + 2)));
	    fprintf (fout, "%sAfterObjectTrigger not displayed\n", EV_NS(Indent (indent + 2)));
	    fprintf (fout, "%sBeforeEventTrigger not displayed\n", EV_NS(Indent (indent + 2)));
	    fprintf (fout, "%sAfterEventTrigger not displayed\n", EV_NS(Indent (indent + 2)));
	    fprintf (fout, "%sBreakFilter:  \t=%d\n", EV_NS(Indent (indent + 2)), BreakFilter);
	    fprintf (fout, "%sDatalogFilter:\t=%d\n", EV_NS(Indent (indent + 2)), GetDlogFilter ());
	    fprintf (fout, "%sTraceFilter:  \t=%d\n", EV_NS(Indent (indent + 2)), TraceFilter);
	    fprintf (fout, "%sFailOverRideFilter:  \t=%d\n", EV_NS(Indent (indent + 2)), FailOverRideFilter);
	    fprintf (fout, "%sGlobalBits:   \t=%d (%08x)\n", EV_NS(Indent (indent + 2)), GlobalBits, GlobalBits);
	    fprintf (fout, "%sConcurrentTestUsed:\t=%d\n", EV_NS(Indent (indent + 2)), ConcurrentTestUsed);
	    fprintf (fout, "%sSystemSupportsConcurrentExec:\t=%s\n", EV_NS(Indent (indent + 2)), (SystemSupportsConcurrentExec ? "True" : "False"));
	    GlobalTriggerRefResolver.DebugDump (fout, indent + 2);
        }
	if (DumpEnable(fout, section, "expr", ""))
	{
	    fprintf (fout, "\n%sCounters, Timers and Expressions\n", EV_NS(Indent (indent + 1)));
	    fprintf (fout, "%sEagerEvaluation: \t=%s\n", EV_NS(Indent (indent + 2)), EV_NS(BooleanName (EagerEvaluation)));
	    fprintf (fout, "%sTimers: \thas %d elements. Max limit is %d:\n", EV_NS(Indent (indent + 2)), Timers.LargestDefined () + 1, MaxTimerIndex);
	    for (ii = 0; ii <= Timers.LargestDefined (); ii++)
		fprintf (fout, "%sTimers[%3d]=\t%sS\n", EV_NS(Indent (indent + 3)), ii, EV_NS(feng (Timers[ii],0)));

	    fprintf (fout, "%sCounters: \thas %d elements. Max limit is %d:\n", EV_NS(Indent (indent + 2)), EV_Counters.LargestDefined () + 1, MaxCounterIndex);
	    for (ii = 0; ii <= EV_Counters.LargestDefined (); ii++)
		fprintf (fout, "%sEV_Counters[%3d]=\t%d\n", EV_NS(Indent (indent + 3)), ii, EV_Counters[ii]);

	    fprintf (fout, "%sexpr_persistance array. Contents is transaction # (when they expire)\n", EV_NS(Indent (indent + 2)));
	    for (int persist_index = PERSIST_NONE; persist_index < PERSIST_LAST; persist_index++)
		fprintf (fout, "%sexpr_persistance[%s]=%" __PRI64_PREFIX "d\n", EV_NS(Indent (indent + 3)), EV_NS(Name ((ExprPersistanceType)persist_index)), expr_persistance[persist_index].GetInt64());//32_to_64_porting
	    fprintf (fout, "%sexpr_attribute\t%d\n", EV_NS(Indent (indent + 2)), expr_attribute);
	    fprintf (fout, "%slast_attr_expr\t%s\n", EV_NS(Indent (indent + 2)), last_attr_expr -> Id ());
	    fprintf (fout, "%sExprEnumList not displayed\n", EV_NS(Indent (indent + 2)));
	    fprintf (fout, "%sNumberOfExpressions:\t%d\n", EV_NS(Indent (indent + 2)), NumberOfExpressions);
	    fprintf (fout, "%sGlobalChangedValueTransactionCount:\t%d\n", EV_NS(Indent (indent + 2)), GlobalChangedValueTransactionCount);
	    fprintf (fout, "%sNextSerialToUse:\t%d\n", EV_NS(Indent (indent + 2)), NextSerialToUse);
             no_dump = 1;
	}

	if (DumpEnable(fout, section, "datalog", ""))
	{
	    fprintf (fout, "\n%sDatalog\n", EV_NS(Indent (indent + 1)));
	    fprintf (fout, "%sPrinterTP:    \t%s=%s\n", EV_NS(Indent (indent + 2)), EV_NS(PrinterTP.to_cmd_line ()), EV_NS(PrinterTP.dref ()));
	    fprintf (fout, "%sDlgHeader:    \t%s\n", EV_NS(Indent (indent + 2)), EV_NS(GetDlgHeader()));
	    fprintf (fout, "%sDlgComment:   \t%s\n", EV_NS(Indent (indent + 2)), EV_NS(GetDlgComment()));
	    fprintf (fout, "%sDLogExprJamFlag:\t0x%08X\n", EV_NS(Indent (indent + 2)), DLogExprJamFlag);
	    Expr *ee = DLogGlobalFilter.dref ();
	    fprintf (fout, "%sDLogGlobalFilter:    %s\n", EV_NS(Indent (indent + 2)), EV_NS(ee -> Id ()));
	    ee = DLogGlobalFilterRes.dref ();
	    fprintf (fout, "%sDLogGlobalFilterRes: %s\n", EV_NS(Indent (indent + 2)), EV_NS(ee -> Id ()));
	    int num_exprs = DLogFilters.LargestDefined () + 1;
	    for (int jj = 0; jj < num_exprs; jj++) {
		ee = DLogFilters[jj].dref ();
		if (ee != NULL)
		    fprintf (fout, "%sDlog%-2d Enable: %s\n", EV_NS(Indent (indent + 2)), jj, EV_NS(ee -> Id ()));
	    }
            fprintf (fout, "%sEnableFuncDlogPins:    %s\n", EV_NS(Indent (indent + 2)), (EnableFuncDlogPins ? "True" : "False"));
            fprintf (fout, "%sEnableScanDlog:    %s\n", EV_NS(Indent (indent + 2)), (EnableScanDlog ? "True" : "False"));

	    int largest_defined = 0;
	    if (EV_CURTP->getSessionType() == EVX_UNISON_SESSION_TYPE) {
	    	largest_defined	= UTLDlogImmediate.LargestDefined();
	    	fprintf (fout, "%sUTLDlogImmediate (Largest index is %d):\n", EV_NS(Indent (indent + 2)), largest_defined );
            	int index = 0;
	    	for (index=0; index <= largest_defined; index++) {
		    UTL_DatalogMethod *mid_ptr = UTLDlogImmediate[index].dref();
		    fprintf (fout, "%sUTLDlogImmediate[%d]=%0*tx (%s):\n", EV_NS(Indent (indent + 3)), index, int(sizeof(uintptr_t)<<1), (uintptr_t)mid_ptr, EV_NS(UTLDlogImmediate[index].to_cmd_line()) );//32_to_64_porting
		    if ( mid_ptr != NULL )
		    	mid_ptr -> DebugDump( fout, indent + 4, NULL);
	    	}					/* for index */
	    	largest_defined = UTLDlogBuffered.LargestDefined();
	    	fprintf (fout, "%sUTLDlogBuffered (Largest index is %d):\n", EV_NS(Indent (indent + 2)), largest_defined );
	    	for (index=0; index <= largest_defined; index++) {
		    UTL_DatalogMethod *mid_ptr = UTLDlogBuffered[index].dref();
		    fprintf (fout, "%sUTLDlogBuffered[%d]=%0*tx (%s):\n", EV_NS(Indent (indent + 3)), index, int(sizeof(uintptr_t)<<1), (uintptr_t)mid_ptr, EV_NS(UTLDlogBuffered[index].to_cmd_line()) );//32_to_64_porting
		    if ( mid_ptr != NULL )
		    	mid_ptr -> DebugDump( fout, indent + 4, NULL);
	    	}					/* for index */
	    }
	    else {

	    	fprintf (fout, "%sDlgImmediateFormatArray (Largest index is %d):\n", EV_NS(Indent (indent + 2)), largest_defined );
            	int index = 0;
	    	for (index=0; index <= largest_defined; index++) {
		    EVO_DLMid *mid_ptr = DlgImmediateFormatArray[index].dref();
		    fprintf (fout, "%sDlgImmediateFormatArray[%d]=%0*tx (%s):\n", EV_NS(Indent (indent + 3)), index, int(sizeof(uintptr_t)<<1), (uintptr_t)mid_ptr, EV_NS(DlgImmediateFormatArray[index].to_cmd_line()) );//32_to_64_porting
		    if ( mid_ptr != NULL )
		    	mid_ptr -> DebugDump( fout, indent + 4, NULL);
	    	}					/* for index */
	    	largest_defined = DlgBufferedFormatArray.LargestDefined();
	    	fprintf (fout, "%sDlgBufferedFormatArray (Largest index is %d):\n", EV_NS(Indent (indent + 2)), largest_defined );
	    	for (index=0; index <= largest_defined; index++) {
		    EVO_DLMid *mid_ptr = DlgBufferedFormatArray[index].dref();
		    fprintf (fout, "%sDlgBufferedFormatArray[%d]=%0*tx (%s):\n", EV_NS(Indent (indent + 3)), index, int(sizeof(uintptr_t)<<1), (uintptr_t)mid_ptr, EV_NS(DlgBufferedFormatArray[index].to_cmd_line()) );//32_to_64_porting
		    if ( mid_ptr != NULL )
		    	mid_ptr -> DebugDump( fout, indent + 4, NULL);
	    	}					/* for index */
	    }
            no_dump = 1;
	}

	if (DumpEnable(fout, section, "summary", ""))
	{
	    fprintf (fout, "\n%sSummary\n", EV_NS(Indent (indent + 1)));
		fprintf (fout, "%sSummaryBySite: \t=%s\n", EV_NS(Indent(indent+2)),EV_NS(BooleanName(GetUpdateBreakout())));
// 	    fprintf (fout, "%sUpdateFinal[1]:  \t=%s\n", EV_NS(Indent (indent + 2)), EV_NS(BooleanName (UpdateFinal[1])));
// 	    fprintf (fout, "%sClearPartial[1]: \t=%s\n", EV_NS(Indent (indent + 2)), EV_NS(BooleanName (ClearPartial[1])));
// 	    fprintf (fout, "%sClearFinal[1]:   \t=%s\n", EV_NS(Indent (indent + 2)), EV_NS(BooleanName (ClearFinal[1])));
	    fprintf (fout, "%sSumHeader:    \t%s\n", EV_NS(Indent (indent + 2)), EV_NS(GetSumHeader()));
	    fprintf (fout, "%sSumComment:   \t%s\n", EV_NS(Indent (indent + 2)), EV_NS(GetSumComment()));
	    fprintf (fout, "%sBinReport:    \t=%d\n", EV_NS(Indent (indent + 2)), BinReport);
            no_dump = 1;
	}

	if (DumpEnable(fout, section, "diag", ""))
	{
	    fprintf (fout, "\n%sTester Init and Quick Diag\n", EV_NS(Indent (indent + 1)));
	    fprintf (fout, "%sInitHeader:        \t%s\n", EV_NS(Indent (indent + 2)), EV_NS(GetInitHeader()));
	    fprintf (fout, "%sInitComment:       \t%s\n", EV_NS(Indent (indent + 2)), EV_NS(GetInitComment()));
	    fprintf (fout, "%sPower:             \t=%s\n", EV_NS(Indent (indent + 2)), EV_NS(BooleanName (Power)));
	    fprintf (fout, "%sDriverCacheVersion:\t=%d\n", EV_NS(Indent (indent + 2)), DriverCacheVersion);
	    fprintf (fout, "%sLengthCacheVersion:\t=%d\n", EV_NS(Indent (indent + 2)), LengthCacheVersion);
            no_dump = 1;
	}

	if (DumpEnable(fout, section, "extintf", ""))
	{
	    if (!ActiveExtIntf.IsNull()) {
		fprintf (fout, "%sActiveExtIntf\t%s=%s\n", 
			 EV_NS(Indent (indent + 2)), EV_NS(ActiveExtIntf.to_cmd_line ()), EV_NS(ActiveExtIntf -> GetFullName ()));
		ActiveExtIntf->DebugDump (fout, indent + 3, NULL );
	    }
            no_dump = 1;
	}

	if (DumpEnable(fout, section, "output", ""))
	{
	    fprintf (fout, "\n%sTest Prog Output\n", EV_NS(Indent (indent + 1)));
	    fprintf (fout, "%sTPHeader:     \t%s\n", EV_NS(Indent (indent + 2)), EV_NS(GetTPHeader()));
	    fprintf (fout, "%sTPComment:    \t%s\n", EV_NS(Indent (indent + 2)), EV_NS(GetTPComment()));
// 	    fprintf (fout, "%sOutputList: \n", EV_NS(Indent (indent + 2)));
// 	    for (ii = 0; ii <= OutputList.LargestDefined (); ii++)
// 		fprintf (fout, "%sOutputList[%3d]: io_type=%3d\tfilename=%s\tflush_type=%3d\n", 
// 			 EV_NS(Indent (indent + 3)), ii, OutputList[ii] -> io_type, EV_NS(OutputList[ii] 
// 			 -> GetFileName ()), OutputList[ii]->flush_type);
// 	    fprintf(fout, "%sTMout:  ", EV_NS(Indent (indent + 2)));
// 	    for (ii = 0; ii < TMout.LargestDefined (); ii++)
// 		fprintf (fout, " %d ",TMout[ii]); 
// 	    fprintf(fout,"\n");
// 	    fprintf(fout, "%sTMerr:  ", EV_NS(Indent (indent + 2)));
// 	    for (ii = 0; ii < TMerr.LargestDefined (); ii++)
// 		fprintf (fout, " %d ",TMerr[ii]); 
// 	    fprintf(fout,"\n");
// 	    fprintf(fout, "%sSummaryOutput:  ", EV_NS(Indent (indent + 2)));
// 	    for (ii = 0; ii < SummaryOutput.LargestDefined (); ii++)
// 		fprintf (fout, " %d ",SummaryOutput[ii]); 
// 	    fprintf(fout,"\n");
// 	    fprintf(fout, "%sWaferOutput:  ", EV_NS(Indent (indent + 2)));
// 	    for (ii = 0; ii < WaferOutput.LargestDefined (); ii++)
// 		fprintf (fout, " %d ",WaferOutput[ii]); 
// 	    fprintf(fout,"\n");
// 	    fprintf(fout, "%sCharacterizeOutput:  ", EV_NS(Indent (indent + 2)));
// 	    for (ii = 0; ii < CharacterizeOutput.LargestDefined (); ii++)
// 		fprintf (fout, " %d ",CharacterizeOutput[ii]); 
// 	    fprintf(fout,"\n");
// 	    fprintf(fout, "%sTraceOutput:  ", EV_NS(Indent (indent + 2)));
// 	    for (ii = 0; ii < TraceOutput.LargestDefined (); ii++)
// 		fprintf (fout, " %d ",TraceOutput[ii]); 
// 	    fprintf(fout,"\n");
// 	    fprintf(fout, "%sHardwareToolOutput:  ", EV_NS(Indent (indent + 2)));
// 	    for (ii = 0; ii < HardwareToolOutput.LargestDefined (); ii++)
// 		fprintf (fout, " %d ",HardwareToolOutput[ii]); 
// 	    fprintf(fout,"\n");
// 	    fprintf(fout, "%sDefaultDlogOutput:  ", EV_NS(Indent (indent + 2)));
// 	    for (ii = 0; ii < DefaultDlogOutput.LargestDefined (); ii++)
// 		fprintf (fout, " %d ",DefaultDlogOutput[ii]); 
// 	    fprintf(fout,"\n");
// 	    fprintf(fout, "%sUserDlogOutput0:  ", EV_NS(Indent (indent + 2)));
// 	    for (ii = 0; ii < UserDlogOutput0.LargestDefined (); ii++)
// 		fprintf (fout, " %d ",UserDlogOutput0[ii]); 
// 	    fprintf(fout,"\n");
// 	    fprintf(fout, "%sUserDlogOutput1:  ", EV_NS(Indent (indent + 2)));
// 	    for (ii = 0; ii < UserDlogOutput1.LargestDefined (); ii++)
// 		fprintf (fout, " %d ",UserDlogOutput1[ii]); 
// 	    fprintf(fout,"\n");
// 	    fprintf(fout, "%sUserDlogOutput2:  ", EV_NS(Indent (indent + 2)));
// 	    for (ii = 0; ii < UserDlogOutput2.LargestDefined (); ii++)
// 		fprintf (fout, " %d ",UserDlogOutput2[ii]); 
// 	    fprintf(fout,"\n");
            no_dump = 1;
	}

	if (DumpEnable(fout, section, "funckey", ""))
	{
	    fprintf (fout, "\n%sFunction Key Map\n", EV_NS(Indent (indent + 1)));
	    fprintf (fout, "%sTestKey:      \t%d\n", EV_NS(Indent (indent + 2)), TestKey);
	    fprintf (fout, "%sResetKey:     \t%d\n", EV_NS(Indent (indent + 2)), ResetKey);
	    fprintf (fout, "%sHardResetTime:\t%d\n", EV_NS(Indent (indent + 2)), HardResetTime);
	    fprintf (fout, "%sFuncKey array (size is %d):\n", EV_NS(Indent (indent + 2)), TOTAL_FUNC_KEYS);
	    for (ii = 0; ii < TOTAL_FUNC_KEYS; ii++)
		fprintf (fout, "%sFuncKey[%3d]: command=%s\tkeysym=%s\tkey_comment=%s\tkeycode=%d\n",
			 EV_NS(Indent (indent + 3)), ii, EV_NS(FuncKey[ii].command.dref ()), EV_NS(FuncKey[ii].keysym.dref ()), EV_NS(FuncKey[ii].key_comment.dref ()), FuncKey[ii].keycode);
            no_dump = 1;
	}

	if (DumpEnable(fout, section, "opvars", ""))
	{
	    fprintf (fout, "\n%sOperator Variables\n", EV_NS(Indent (indent + 1)));
	    fprintf (fout, "%sOperatorVariable:\n", EV_NS(Indent (indent + 2)));
	    for (ii = 0; ii <= TestOptions.LargestDefined (); ii++)
	    {
	        EVO_Option *option = TestOptions[ii].dref();
	        if (option != NULL)
		{
		    fprintf (fout, "%sOperatorVariable[%3d]: %s direction=%3d\tmode=%3d\tExpr=%s\n", EV_NS(Indent (indent + 3)), ii, option->GetFullName(), option->GetDirection(), option->GetMode(), EV_NS(option->GetContent()->Id()));
		}
	    }
            no_dump = 1;
	}

        if (DumpEnable(fout, section, "BIFGroup", ""))
         {
            fprintf (fout, "\n%sBIFGroupSerialMode %s\n", EV_NS(Indent (indent + 1)), BIFGroupSerialMode ? "TRUE" : "FALSE");
            fprintf (fout, "\n%sBIFGroupDebugMode %s\n", EV_NS(Indent (indent + 1)), BIFGroupDebugMode ? "TRUE" : "FALSE");
            fprintf (fout, "\n%sBIFTuningMode %s\n", EV_NS(Indent (indent + 1)), BIFTuningMode ? "TRUE" : "FALSE");
            fprintf (fout, "\n%sBIFClearTuning %s\n", EV_NS(Indent (indent + 1)), BIFClearTuning ? "TRUE" : "FALSE");
        fprintf (fout, "%sForcePinsNullFlag:\t=%s\n", EV_NS(Indent (indent + 2)), (ForcePinsNull ? "T":"F"));
        fprintf (fout, "%sLoadWithNoBinaries:\t=%s\n", EV_NS(Indent (indent + 2)), (LoadWithNoBinaries ? "T":"F"));
        }
	if (DumpEnable(fout, section, "bin", ""))
	{
	    fprintf (fout, "\n%sBin Array\n", EV_NS(Indent (indent + 1)));
	    fprintf (fout, "%sHardBin not displayed\n", EV_NS(Indent (indent + 2)));
	    fprintf (fout, "%sSoftBin not displayed\n", EV_NS(Indent (indent + 2)));
	    fprintf (fout, "%sLastBin:      \t%d\n", EV_NS(Indent (indent + 2)), GetLastBin());
	    fprintf (fout, "%sMajorRev:     \t%d\n", EV_NS(Indent (indent + 2)), MajorRev);
	    fprintf (fout, "%sMinorRev:     \t%d\n", EV_NS(Indent (indent + 2)), MinorRev);
	    fprintf (fout, "%sActiveLoadboard\t%s=%s\n", EV_NS(Indent (indent + 2)), EV_NS(ActiveLoadboard.to_cmd_line ()), EV_NS(ActiveLoadboard -> GetFullName ()));
	    fprintf (fout, "%sDefaultLoadboard\t%s=%s\n", EV_NS(Indent (indent + 2)), EV_NS(DefaultLoadboard.to_cmd_line ()), EV_NS(DefaultLoadboard -> GetFullName ()));
            	    fprintf (fout, "%sActiveFlow\t%s=%s\n", EV_NS(Indent (indent + 2)), EV_NS(ActiveNewFlow.to_cmd_line ()), EV_NS(ActiveNewFlow -> GetFullName ()));
                    fprintf (fout, "%sDefaultFlow\t%s=%s\n", EV_NS(Indent (indent + 2)), EV_NS(DefaultNewFlow.to_cmd_line ()), EV_NS(DefaultNewFlow -> GetFullName ()));
	    fprintf (fout, "%sActiveFlowNode\t%s=%s\n", Indent (indent + 2),
                     ActiveEVOFlowNode.to_cmd_line(), 
                     ActiveEVOFlowNode.IsNull() ? "NULL" : ActiveEVOFlowNode->GetFullName());
	    fprintf (fout, "%sActiveTest\t%s=%s\n", EV_NS(Indent (indent + 2)), EV_NS(ActiveTest.to_cmd_line ()), EV_NS(ActiveTest -> GetFullName ()));
	    fprintf (fout, "%sActiveBinMap\t%s=%s\n", EV_NS(Indent (indent + 2)), EV_NS(ActiveBinMap.to_cmd_line ()), EV_NS(ActiveBinMap -> GetFullName ()));
            fprintf (fout, "%sDefaultBinMap\t%s=%s\n", EV_NS(Indent (indent + 2)), EV_NS(DefaultBinMap.to_cmd_line ()), EV_NS(DefaultBinMap -> GetFullName ()));
	    fprintf (fout, "%sActiveWaferMap\t%s=%s\n", EV_NS(Indent (indent + 2)), EV_NS(ActiveWaferMap.to_cmd_line ()), EV_NS(ActiveWaferMap -> GetFullName ()));
            fprintf (fout, "%sDefaultWaferMap\t%s=%s\n", EV_NS(Indent (indent + 2)), EV_NS(DefaultWaferMap.to_cmd_line ()), EV_NS(DefaultWaferMap -> GetFullName ()));
	    fprintf (fout, "%sActivePatternMap\t%s=%s\n", EV_NS(Indent (indent + 2)), EV_NS(ActivePatternMap.to_cmd_line ()), EV_NS(ActivePatternMap -> GetFullName ()));
            fprintf (fout, "%sDefaultPatternMap\t%s=%s\n", EV_NS(Indent (indent + 2)), EV_NS(DefaultPatternMap.to_cmd_line ()), EV_NS(DefaultPatternMap -> GetFullName ()));
	    fprintf (fout, "%sActiveLimitTable\t%s=%s\n", EV_NS( Indent( indent + 2 )), EV_NS( ActiveLimitTable.to_cmd_line() ), EV_NS(ActiveLimitTable->GetFullName() ));
            fprintf (fout, "%sDefaultLimitTable\t%s=%s\n", EV_NS( Indent( indent + 2 )), EV_NS( DefaultLimitTable.to_cmd_line() ), EV_NS(DefaultLimitTable->GetFullName() ));
	    fprintf (fout, "%sChangeFlags:  \t%d (%08x)\n", EV_NS(Indent (indent + 2)), ChangeFlags, ChangeFlags);
	    fprintf (fout, "%sTestProgNumber:\t%d\n", EV_NS(Indent (indent + 2)), TestProgNumber);

	    fprintf (fout, "%sFreeGroup not displayed\n", EV_NS(Indent (indent + 2)));
	    fprintf (fout, "%sGroupList not displayed\n", EV_NS(Indent (indent + 2)));
            no_dump = 1;
	}

	if (DumpEnable(fout, section, "metrics", ""))
	{
	    fprintf (fout, "\n%sMetrics variables\n", EV_NS(Indent (indent + 1)));
	    fprintf (fout, "%sevInitTime:   \t%18.10f=%s\n", EV_NS(Indent (indent + 2)), testProgData->GetevInitTime(), EV_NS(feng (testProgData->GetevInitTime(),0)));
	    fprintf (fout, "%sevFirstExecTime:\t%18.10f=%s\n", EV_NS(Indent (indent + 2)), testProgData->GetevFirstExecTime(), EV_NS(feng (testProgData->GetevFirstExecTime(),0)));
	    fprintf (fout, "%sevExecTime:,  \t%18.10f=%s\n", EV_NS(Indent (indent + 2)), testProgData->GetevExecTime(), EV_NS(feng (testProgData->GetevExecTime(),0)));
	    fprintf (fout, "%sevTPLoadTime: \t%18.10f=%s\n", EV_NS(Indent (indent + 2)), testProgData->GetevTPLoadTime(), EV_NS(feng (testProgData->GetevTPLoadTime(),0)));
            no_dump = 1;
	}

	if (DumpEnable(fout, section, "plid", ""))
	{
	    fprintf (fout, "\n%sPattern Labels\n", EV_NS(Indent (indent + 1)));
	    fprintf (fout, "%sActivePatternLabelListIndex = %d\n", EV_NS(Indent (indent + 2)), ActivePatternLabelListIndex);
	    fprintf (fout, "%sPatternLabelList not displayed\n", EV_NS(Indent (indent + 2)));
            no_dump = 1;
	}

	if (DumpEnable(fout, section, "wn", ""))
	{
	    fprintf (fout, "%sWN:\n", EV_NS(Indent (indent + 2)));
	    WN.DebugDump (fout, indent + 3 );
	    fprintf (fout, "\n%sGlobal Window Notify\n", EV_NS(Indent (indent + 1)));
	    fprintf (fout, "%sWindowIDs: List is %d long. Lists all alleged active tools.\n", EV_NS(Indent (indent + 2)), WindowIDs.GetSize ());
	    for (ii = 0; ii < WindowIDs.GetSize (); ii++)
		fprintf (fout, "%sWindowIDs[%3d]=%08lx\n", EV_NS(Indent (indent + 3)), ii, WindowIDs[ii] );
	    fprintf (fout, "%smy_SocketIDs: List is %d long. Lists all alleged active tools.\n", EV_NS(Indent (indent + 2)), my_SocketIDs.GetSize ());
	    for (ii = 0; ii < my_SocketIDs.GetSize (); ii++)
		fprintf (fout, "%smy_SocketIDs[%3d]=%5d with usage %d\n", EV_NS(Indent (indent + 3)), ii, my_SocketIDs[ii], UsageCounts[ii] );
            no_dump = 1;
	}

	if (DumpEnable(fout, section, "pintype", ""))
	{
	    fprintf (fout, "%sPTRanges:", EV_NS(Indent (indent + 2)));
	    PTRanges.DebugDump( fout, indent+2 );
	    fprintf (fout, "\n%sPTOneTime:", EV_NS(Indent (indent + 2)));
	    PTOneTime.DebugDump( fout, indent+2 );

            no_dump = 1;
	}

	if (DumpEnable(fout, section, "pin", ""))
	{
	    fprintf (fout, "%sPin information:\n", EV_NS(Indent (indent + 1)));
	    int num_pins = PinFlagP.LargestDefined () + 1;
	    EV_TestProg *Ptr = (EV_TestProg *) this;
	    for (ii = 0; ii < num_pins; ii++)
		fprintf (fout, "%sPinFlagP[%3d]=%08x\tPinLogP=%d,%d,%d,%d\tCSIndexP=%08x\n", EV_NS(Indent (indent + 3)),
			ii, Ptr -> PinFlagP[ii], Ptr -> PinLogP[1][ii], Ptr -> PinLogP[2][ii],
			Ptr -> PinLogP[3][ii], Ptr -> PinLogP[4][ii], Ptr -> CSIndexP[ii] );

	    int max_pfg	= PinFlagG.LargestDefined ();
	    int max_plg	= PinLogG.LargestDefined ();
	    int max_csg	= CSIndexG.LargestDefined ();
	    fprintf (fout, "%sGroup information: MaxPinFlagG=%d\tMaxPinLogG=%d\tMaxCSIndexG=%d\n", EV_NS(Indent (indent + 2)),
		     max_pfg, max_plg, max_csg);
	    int max_pin_group = (max_pfg > max_plg) ? max_pfg : max_plg;
	    max_pin_group     = (max_csg > max_pin_group) ? max_csg : max_pin_group;
	    for (ii = 0; ii <= max_pin_group; ii++) {
		fprintf (fout, "%sPinFlagG[%3d]=", EV_NS(Indent (indent + 3)), ii );
		if ( ii <= max_pfg )
		    fprintf (fout, "%08x\t", PinFlagG[ii] );
		else
		    fprintf (fout, "--------\t" );
		if ( ii <= max_plg )
		    fprintf (fout, "PinLogG=%08x\t", PinLogG[ii] );
		else
		    fprintf (fout, "PinLogG=--------\t" );
		if ( ii <= max_csg )
		    fprintf (fout, "CSIndexG=%08x\n", CSIndexG[ii] );
		else
		    fprintf (fout, "CSIndexG=--------\n" );
	    }
	    fprintf (fout, "%sCSDef not displayed\n", EV_NS(Indent (indent + 2)));

	    for (int i = 0; i <= PinList.LargestDefined(); i++)
	    {
		EVO_Pin* pin = PinList[i].dref();
		if (pin != NULL)
		    fprintf(fout, "PinList[%3d] = %s, %tx\n",i,EV_NS(pin->Id()),(uintptr_t)pin);//32_to_64_porting
	    }
            no_dump = 1;

	    fprintf (fout, "%sTester Channel information:\n", EV_NS(Indent (indent + 1)));
	    int num_tc = TCLocP.LargestDefined() + 1;
	    int32 pin_tcloc = 0;
	    int32 site_tcloc = 0;
	    for (ii = 0; ii < num_tc; ii++)
	      if (GetTCLocP(ii, pin_tcloc, site_tcloc) == TRUE)
		fprintf(fout, "%sTester Channel %d: pin=%d, site=%d\n", 
			EV_NS(Indent (indent + 2)), ii, pin_tcloc, site_tcloc);
	    
	    fprintf (fout, "%sAdapterboardValid = %s\n", EV_NS(Indent (indent + 2)), AdapterboardValid ? "TRUE" : "FALSE");
	    fprintf (fout, "%sSystemTestChAttr: ", EV_NS(Indent (indent + 1)));
	    SystemTestChAttr.DebugDump (fout, indent + 2);
	    fprintf (fout, "%sPin_PinAttrArray:\n", EV_NS(Indent (indent + 1)));
	    Pin_PinAttrArray.DebugDump (fout, indent + 2, 0);
	    fprintf (fout, "%sPinGroup_PinAttrArray:\n", EV_NS(Indent (indent + 1)));
	    PinGroup_PinAttrArray.DebugDump (fout, indent + 2, EV_GROUP_START);
	    fprintf (fout, "%sIsAttenuatorOn (only displaying tester channels with Attenauator On):", EV_NS(Indent (indent + 2)));
	    fprintf (fout, "\n%s", EV_NS(Indent (indent + 3)));
	    int attn_on_channel_count = 0;
	    for (int tch = 0; tch < MAX_TESTER_PINS; tch++) {
		if (GetAttenuatorOnFlag (tch)) {
		    if (attn_on_channel_count >= 32) {
			attn_on_channel_count = 0;
			fprintf (fout, "\n%s", EV_NS(Indent (indent + 3)));
		    }
		    if (attn_on_channel_count > 0) {
			fprintf (fout, ", ");
		    }
		    fprintf (fout, "%d", tch);
		    attn_on_channel_count++;
		}
	    }
	    fprintf (fout, "\n");
	    fprintf (fout, "%sFLMYRes: %d, UserFLMYRes: %d\n", EV_NS(Indent (indent + 1)), (int)FLMYRes, (int)UserFLMYRes);
	}

	if (DumpEnable(fout, section, "storedstate", ""))
	{
	    fprintf (fout, "\n%sStored State\n", EV_NS(Indent (indent + 1)));
	    fprintf (fout, "%sStoredStateTotal:\t%d\n", EV_NS(Indent (indent + 2)), StoredStateTotal);
	    fprintf (fout, "%sStoredStateEnable:\t%s\n", EV_NS(Indent (indent + 2)), EV_NS(BooleanName (StoredStateEnable)));
	    fprintf (fout, "%sStoredStateIdList array:\n", EV_NS(Indent (indent + 2)));
	    for (ii = 0; ii < StoredStateIdList.GetSize (); ii++)
		fprintf (fout, "%sStoredStateIdList[%3d]=%d\n", EV_NS(Indent (indent + 3)), ii, StoredStateIdList[ii]);
	    fprintf (fout, "%sMclExecutionContextId:\t=%d\n", EV_NS(Indent (indent + 2)), MclExecutionContextId);
            no_dump = 1;
	}

	if (DumpEnable(fout, section, "testid", ""))
	{
	    fprintf (fout, "\n%sTestId\n", EV_NS(Indent (indent + 1)));
	    fprintf (fout, "%sTestId:\n", EV_NS(Indent (indent + 2)));
	    TestId.DebugDump (fout, indent + 3);
	    fprintf (fout, "%sEnableTestIdCounters=%s:\n", EV_NS(Indent (indent + 2)), EV_NS(BooleanName(EnableTestIdCounters)));
	    fprintf (fout, "%sTestIdTable:\n", EV_NS(Indent (indent + 2)) );
	    TestIdTable.DebugDump (fout, indent + 3 );
            no_dump = 1;
	}

	if (DumpEnable(fout, section, "asciifile", ""))
	{
	    fprintf (fout, "\n%sAscii file information\n", EV_NS(Indent (indent + 1)));
	    fprintf (fout, "%saio_overlay_files:\t%s\n", EV_NS(Indent (indent + 2)), EV_NS(BooleanName (aio_overlay_files)));
	    fprintf (fout, "%saio_default_file:\t%s\n", EV_NS(Indent (indent + 2)), EV_NS(GetAioDefaultFile()));
	    fprintf (fout, "%saio_default_path:\t%s\n", EV_NS(Indent (indent + 2)), EV_NS(GetAioDefaultPath()));
            no_dump = 1;
	}

	if (DumpEnable(fout, section, "public", ""))
	{
	    fprintf (fout, "\n%spublic information\n", EV_NS(Indent (indent + 1)));
	    fprintf (fout, "%smsg_key:       \t%d\n", EV_NS(Indent (indent + 2)), msg_key);
	    fprintf (fout, "%sghost_pid:     \t%d\n", EV_NS(Indent (indent + 2)), ghost_pid);
	    fprintf (fout, "%sdataViewer_pid:\t%d\n", EV_NS(Indent (indent + 2)), dataViewer_pid);
	    fprintf (fout, "%sdataViewer_port:\t%d\n", EV_NS(Indent (indent + 2)), dataViewer_port);
	    fprintf (fout, "%schanged:       \t%s\n", EV_NS(Indent (indent + 2)), EV_NS(BooleanName (changed)));
            fprintf (fout, "%sbreakToolPid:  \t%d\n", EV_NS(Indent (indent + 2)), breakToolPid);
	    PatDebugCollectInfo.DebugDump (fout, indent+2);
	    no_dump = 1;
	}

	if (DumpEnable(fout, section, "sharedstrings", ""))
	{
	    fprintf (fout, "\n%sSharedStringTransactionCount=%" __PRI64_PREFIX "d:\n", EV_NS(Indent (indent + 1)), GetSharedStringTransactionCount().GetInt64());//32_to_64_porting
	    fprintf (fout, "\n%sSharedStringTable:\n", EV_NS(Indent (indent + 1)));
	    GetSharedStringTable().DebugDump(fout, indent+2);
            no_dump = 1;
	}

	if (DumpEnable(fout, section, "multisite", ""))
	{
	    fprintf (fout, "%sOverallLoadedSites:\n", EV_NS(Indent (indent + 1)));
	    OverallLoadedSites.DebugDump( fout, indent+2, NULL );
	    fprintf (fout, "%sOverallSelectedSites:\n", EV_NS(Indent (indent + 1)));
	    OverallSelectedSites.DebugDump( fout, indent+2, NULL );
	    fprintf (fout, "%sLoadedSites:\n", EV_NS(Indent (indent + 1)));
	    LoadedSites.DebugDump( fout, indent+2, NULL );
	    fprintf (fout, "%sSelectedSites:\n", EV_NS(Indent (indent + 1)));
	    SelectedSites.DebugDump( fout, indent+2, NULL );
	    fprintf (fout, "%sEnabledSites:\n", EV_NS(Indent (indent + 1)));
	    EnabledSites.DebugDump( fout, indent+2, NULL );
	    fprintf (fout, "%sActiveSites:\n", EV_NS(Indent (indent + 1)));
	    ActiveSites.DebugDump( fout, indent+2, NULL );
	    fprintf (fout, "%sViewableSites:\n", EV_NS(Indent (indent + 1)));
	    ViewableSites.DebugDump( fout, indent+2, NULL );
            no_dump = 1;
	}

	if (DumpEnable(fout, section, "segments", "")) {

	    /* Segment Context (the stack) debug dump */
	    fprintf (fout, "%sSegment Context:\n", EV_NS(Indent (indent+1)));
	    GetSegmentContext().DebugDump (fout, indent+2);
	    fprintf (fout, "\n");

	    /* Segment Execution Context debug dump */
	    fprintf (fout, "%sSegment Execution Context:\n", EV_NS(Indent (indent+1)));
	    GetSegmentExecModes().DebugDump (fout, indent+2);
	    fprintf (fout, "\n");

	    if (TR_DEBUG(TEST_SUPPORT,BIT_29,FALSE)) {
		fprintf (fout, "%sSegment Context (using iterator):\n", EV_NS(Indent (indent+1)));
		ev_VSegmentIterator iter (EV_CURTP->GetSegmentContext());
		for (int vseg=iter.Start(); !iter.Done(); vseg=iter.Next())
		    fprintf (fout, "%s      vsegid: %d\n", EV_NS(Indent (indent + 2)), vseg);
		fprintf (fout, "\n");
	    }
	    fprintf (fout, "\n");

	    /* Segment Sets debug dump */
	    int num_segment_sets = SegmentSets.GetSize ();
	    fprintf (fout, "%sSegmentSets dump (%d sets)\n", EV_NS(Indent (indent+1)), num_segment_sets);
	    for (int set_index = 1; set_index < num_segment_sets; set_index++) {
		const ev_VSegmentInfo_struct &seg_info_struct = (ev_VSegmentInfo_struct &)SegmentSets[set_index];
		fprintf (fout, "%sSegmentSet[%d]: ", EV_NS(Indent (indent+1)), set_index);
		seg_info_struct.DebugDump (fout, 1);
	    } // for (int set_index=1; ...)
	    fprintf (fout, "\n");

	    /* Test Domain Set debug dump */
	    int NumTestDomainSets = TestDomainSets.GetSize ();
	    // Start at index 1, as TestDomainSetId > 0
	    for (int index = 1; index < NumTestDomainSets; index++) {
		ev_TestSectionInfo &CurrentTestSection = (ev_TestSectionInfo &)TestDomainSets[index];
		fprintf (fout, "%sTestDomainSets[%d]:\n", EV_NS(Indent (indent+1)), index);
		CurrentTestSection.DebugDump (fout, indent+2);
	    }
            no_dump = 1;
	}

	if (DumpEnable(fout, section, "profiler", "")) // LTXun00311
	{
	    fprintf (fout, "%sProfiler Name:%s\n", EV_NS(Indent (indent + 2)), EV_NS (get_profiler_name()));
	    fprintf (fout, "%sProfiler Status:%d\n", EV_NS(Indent (indent + 2)), get_profiler_status());
	    fprintf (fout, "%sProfiler Mode:%s\n", EV_NS(Indent (indent + 2)),
	    ev_GetProfilerModeStr( get_profiler_mode()));
	    fprintf (fout, "%sProfiler TCTPA:%d\n", EV_NS(Indent (indent + 2)), get_profiler_tctpa());
	    fprintf (fout, "%sProfiler Path:%s\n", EV_NS(Indent (indent + 2)), EV_NS(get_profiler_path()));
       fprintf( fout, "%sProfiler File:%s\n", EV_NS(Indent (indent + 2)), EV_NS(get_profiler_file()));
       fprintf( fout, "%sProfiler Precision:%d\n", EV_NS(Indent (indent + 2)), get_profiler_precision());
       fprintf( fout, "%sProfiler Unit:%s\n", EV_NS(Indent (indent + 2)), EV_NS(get_profiler_unit()));
       fprintf( fout, "%sProfiler Stats Enabled:%s\n", EV_NS(Indent (indent + 2)), 
                EVProfilerEnableStatistics ? "true" : "false" );
       fprintf( fout, "%sProfiler Sample Size: %d\n", EV_NS(Indent (indent + 2)),
                EVProfilerSampleSize);
            no_dump = 1;
	}

        if( DumpEnable( fout, section, "DynamicLink", "" ))
        {
           my_opened_dll.DebugDump( fout, indent + 1 );
           no_dump = 1;
        }

        if( DumpEnable( fout, section, "ev_SWConfig", "" ))
        {
           no_dump = 1;
           my_config_result.DebugDump( fout, indent + 1 );
        }

        if( DumpEnable( fout, section, "ObjectAccess", "" ))
        {
           no_dump = 1;
           my_objectAccess.DebugDump( fout, indent + 1 );
        }

        if( DumpEnable( fout, section, "ApplLibrary", "" ))
        {
           fprintf( fout, "%sDefaultDllLoaded: %d\n", EV_NS( Indent( indent + 2 )),
                    my_dllLoadedAlready );
           fprintf(fout, "%sUNLLoaded: %d\n", EV_NS(Indent(indent + 2)), my_unlLoaded);
           my_utlPaths->DebugDump( fout, indent + 1 );
        }

        if (DumpEnable(fout, section, "UserDefinedUnit", "")) {
            int numUnits = GetNumUserDefinedUnits();
            fprintf(fout, "%sUserDefinedUnit: %d\n", EV_NS(Indent(indent + 2)), numUnits);
            for (int idx = 0; idx < numUnits; ++idx) {
                UTL_UserDefinedUnit *unit = GetUserDefinedUnit(idx);
                if (unit)
                    unit->DebugDump(fout, indent + 3);
            }
        }

        if (DumpEnable(fout, section, "InstrumentMode", "")) {
            int numModes = GetNumInstrumentModes();
            fprintf(fout, "%sInstrumentMode: %d\n", EV_NS(Indent(indent + 2)), numModes);
            for (int idx = 0; idx < numModes; ++idx) {
                const UTL_InstrumentMode *mode = GetInstrumentMode(idx);
                if (mode)
                    mode->DebugDump(fout, indent + 3, idx);
            }
        }

        if( DumpEnable( fout, section, "ObjectInEva", "" ))
        {
           no_dump = 1;
           for( BaseSymbol* obj = GetFirstObjectInEva(); obj; obj = obj->GetNextEvaObject() )
           {
              if( obj->GetType() == EV_EXTERNAL_REF )
              {
                 const char*      typestr = EV_NS( ev_GetTypeStr( obj->GetType() ));
                 EVO_ExternalRef* extref  = ( EVO_ExternalRef* )obj;
                 for( int extfile = 0; extfile < extref->total_files(); extfile++ )
                    fprintf( fout, "%s%-20s %s\n", EV_NS( Indent( indent + 1 )),
                             typestr, extref->get_saved_file( extfile ));
              }
              else
              {
                 const char* name = obj->GetName();
                 if( obj->GetType() == EV_TEST_PROG ) name = EV_CURTP->GetProgName();
                 fprintf( fout, "%s%-20s %s\n", EV_NS( Indent( indent + 1 )),
                          EV_NS( ev_GetTypeStr( obj->GetType() )), EV_NS( name ));
              }
           }
        }

        if( DumpEnable( fout, section, "PgidCache", "" ))
        {
           no_dump = 1;
           fprintf( fout, "%sPinCacheNum = %d, my_PgidCacheInitialized = %s\n", EV_NS( Indent( indent + 1 )),
                    my_PinCacheNum, EV_NS((my_PgidCacheInitialized == TRUE) ? "TRUE" : "FALSE") );
           int num = my_PgidCacheHolder.LargestDefined() + 1;
           fprintf( fout, "%sPgidCacheHolder usage = %d\n",
                    EV_NS( Indent( indent + 1 )), num );
           for( int jj = 0; jj < num; jj++ )
              fprintf( fout, "%sPgidCacheHolder[%d] = %d a Pgid? %s\n",
                       EV_NS( Indent( indent + 1 )), jj,
                       my_PgidCacheHolder[jj],
                       BooleanName( IS_PGID( my_PgidCacheHolder[jj] )));
        }

        if( DumpEnable( fout, section, "PatternLoad", "" )) //LTXun052068
        {
            fprintf(fout, "%sTotalPatterns:%d\n",EV_NS(Indent (indent + 2 )), GetTotalPatterns());
            fprintf(fout, "%sPatternLoadedSize:%d\n",EV_NS(Indent (indent + 2 )), GetPatternLoadedSize());
            fprintf(fout, "%sTotalPatternSize:%d\n",EV_NS(Indent (indent + 2 )), GetTotalPatternSize());
            fprintf(fout, "%sPatternsLoaded:%d\n",EV_NS(Indent (indent + 2 )), GetPatternsLoaded());
            fprintf(fout, "%sLastPercentageDisplayed:%d\n",EV_NS(Indent (indent + 2 )), GetLastPercentageDisplayed());
            fprintf(fout, "%sResolution:%d\n",EV_NS(Indent (indent + 2 )), GetResolution());
            for (int id = 0; id < DigitalIDs.GetSize (); ++id) {
                const EVO_PatSetup* patSetupPtr = GetPatSetup (id);
                if (patSetupPtr != NULL) {
                    // Send notification on very first PatSetup object
                    patSetupPtr->NotifyPWTTask(EVO_PatSetup::DumpPatternAllocator);
                    break; // out of for (int id = 0; ...) loop
                }
            }
            no_dump = 1;
        }

	if (DumpEnable(fout, section, "WFFormats", ""))
	{
	    fprintf (fout, "%sDump of WFFormatSetArray:\n", EV_NS(Indent(indent+2)));
            int num_fs = WFFormatSetArray.LargestDefined () + 1;
	    fprintf (fout, "%sWFFormatSetArray.LargestDefined () + 1 = %d\n", EV_NS(Indent(indent+3)), num_fs);
            for (int ii = 1; ii < num_fs; ++ii) {
                fprintf (fout, "%sWFFormatSetArray[%d]:\n", EV_NS(Indent(indent+4)), ii);
                const UNO_FormatSet *FmtSetPtr = WFFormatSetArray[ii].dref();
                if (FmtSetPtr != NULL) {
                    FmtSetPtr->DebugDump(fout, indent+5, section);
                }
            }
            no_dump = 1;
	}

	//need to get to the stage 2 DebugDumps
	ev_TestProg2DebugDump (fout, indent, section); 
	//need to get to the stage 3 DebugDumps
	ev_TestProg3DebugDump (fout, indent, section); 
	
    fprintf (fout, "%sEnd of DebugDump of EV_TestProg. this=%0*tx\n", EV_NS(Indent (indent)), int(sizeof(uintptr_t)<<1), (uintptr_t)this);//32_to_64_porting

    if(( section == 0 ) || ( no_dump == 0 ))
       testProgData->DebugDump(fout, indent, debug_section);

    if( debug_section ) free( debug_section );
}				       /* EV_TestProg::DebugDump() */


ev_TestId::DataType EV_TestProg::
GetMajorIdType ()
{
    return TestId.GetMajorIdType ();
}

ev_TestId::DataType EV_TestProg::
GetMinorIdType ()
{
    return TestId.GetMinorIdType ();
}

const char *EV_TestProg::
GetTestId ()
{
    return TestId.GetTestId ();
}

int EV_TestProg::
GetTestIdInt ()
{
    return TestId.GetTestIdInt ();
}

const char *EV_TestProg::
GetMajorId ()
{
    return TestId.GetMajorId ();
}

int EV_TestProg::
GetMajorIdInt ()
{
    return TestId.GetMajorIdInt ();
}

const char *EV_TestProg::
GetMinorId ()
{
    return TestId.GetMinorId ();
}

int EV_TestProg::
GetMinorIdInt ()
{
    return TestId.GetMinorIdInt ();
}

void EV_TestProg::
SetMajorId (const char *str)
{
    TestId.SetMajorId (str);
}

void EV_TestProg::
SetMajorId (int ii)
{
    TestId.SetMajorId (ii);
}

void EV_TestProg::
SetMinorId (const char *str)
{
    TestId.SetMinorId (str);
}

void EV_TestProg::
SetMinorId (int ii)
{
    TestId.SetMinorId (ii);
}

void EV_TestProg::
SetConcatString (const char *str)
{
    TestId.SetConcatString (str);
    Notify(EV_TP_NT_TESTID,TestProgNumber,0);
}

const char *EV_TestProg::
GetConcatString ()
{
    return TestId.GetConcatString ();
}

void EV_TestProg::
SetMode (ev_TestId::IntegerMode mode)
{
    TestId.SetMode (mode);
    Notify(EV_TP_NT_TESTID,TestProgNumber,0);
}

ev_TestId::IntegerMode EV_TestProg::
GetMode ()
{
    return TestId.GetMode ();
}

int EV_TestProg::
GetNextMajorIdDefault ()
{
    Notify(EV_TP_NT_TESTID,TestProgNumber,0);
    return TestId.GetNextMajorIdDefault ();
}

void EV_TestProg::
FormatNextMajorIdDefault(char* buf, int buflen)
{
    TestId.FormatNextMajorIdDefault(buf, buflen);
}

int EV_TestProg::
GetMajorIdDefault ()
{
    return TestId.GetMajorIdDefault ();
}

void EV_TestProg::
SetNextMajorIdDefault (int value)
{
    TestId.SetNextMajorIdDefault (value);
    Notify(EV_TP_NT_TESTID,TestProgNumber,0);
}

const char *EV_TestProg::
GetGeneratorString ()
{
    return TestId.GetGeneratorString ();
}

void EV_TestProg::
SetGeneratorString (const char *str)
{
    TestId.SetGeneratorString (str);
    Notify(EV_TP_NT_TESTID,TestProgNumber,0);
}


void EV_TestProg::
AddSSId(int Id, const ev_StoredStateId &SSID) 
{
    StoredStateIdList[Id] = (int) SSID;
    StoredStateTotal++;
}

void EV_TestProg::
DeleteSSId(int Id) 
{
    StoredStateIdList.Zap(Id);
    StoredStateTotal--;
}

const char *EV_TestProg::
GetAioDefaultFile()
{
  EVO_TestProgData *testProgData = NULL;

  assertTestProgData(testProgData);

  return testProgData->GetAioDefaultFile();
}

void  EV_TestProg::
SetAioDefaultFile(const char *s)
{
  EVO_TestProgData *testProgData = NULL;

  assertTestProgData(testProgData);

  testProgData->SetAioDefaultFile(s);    
}

//------------------------------------------------------------------------------
void EV_TestProg::SetAioDefaultFullFilename( const char* the_fullname )
{
   SetAioDefaultFile( file_part( the_fullname ));
   SetAioDefaultPath( dir_part( the_fullname ));
} // EV_TestProg::SetAioDefaultFullFilename */

//------------------------------------------------------------------------------
const char* EV_TestProg::GetAioDefaultFullFilename( void )
{
   char buf[2048] = "";
   sprintf( buf, "%s/%s", GetAioDefaultPath(), GetAioDefaultFile() );
   return EV_Buffer::Submit( buf );
} // EV_TestProg::GetAioDefaultFullFilename */

//------------------------------------------------------------------------------
const char *EV_TestProg::
GetAioDefaultPath()
{
  EVO_TestProgData *testProgData = NULL;

  assertTestProgData(testProgData);

  return testProgData->GetAioDefaultPath();
}

void  EV_TestProg::
SetAioDefaultPath(const char *s)
{
  EVO_TestProgData *testProgData = NULL;

  assertTestProgData(testProgData);

  testProgData->SetAioDefaultPath(s);    
}

int EV_TestProg::
InsertPin(EVO_Pin* pin)
{
    tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
    TR_DEBUG2(TEST_SUPPORT,BIT_30,FALSE,
	      "ENTER EV_TestProg::InsertPin(pin = %s), this = %s",
              pin->Id(),Id());

    int where = FreePin.Pop();
    if (where == INT_MIN)
	where = PinList.LargestDefined() + 1;
    PinList[where] = *pin;
    TR_DEBUG1(TEST_SUPPORT,BIT_30,FALSE,
	      "EXIT EV_TestProg::InsertPin(), return pgid %d",where);
    return where;
}

void EV_TestProg::
DeletePin(int pgid)
{
    tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
    TR_DEBUG2(TEST_SUPPORT,BIT_30,FALSE,
	      "ENTER EV_TestProg::DeletePin(pgid = %d), this = %s",
	      pgid, Id());
	
    int size = PinList.LargestDefined() + 1;
    EV_ASSERT2((pgid >= 0) && (pgid < size),
	       "EV_TestProg::DeletePin, Illegal pgid %d. Legal range is 0..%d",
	       pgid,size-1);

    if (!PinList[pgid].IsNull())
    {
	PinList[pgid].SetNull(); 
	FreePin.Push(pgid);
    } 
    TR_DEBUG0(TEST_SUPPORT,BIT_30,FALSE,"EXIT EV_TestProg::DeletePin()");
}

EVO_Pin* EV_TestProg::
GetPin(int pgid)
{
    tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
    TR_DEBUG2(TEST_SUPPORT,BIT_30,FALSE,
	      "EV_TestProg::GetPin(pgid = %d), this = %s",pgid,Id());
    
    if ((pgid >= 0) && (pgid < PinList.GetSize ()))
    	return PinList[pgid].dref();

    return NULL;
}

const EVO_Pin *EV_TestProg::
GetPinSafe(int pgid) const
{
    if ((pgid >= 0) && (pgid < PinList.GetSize()))
	return PinList[pgid].dref();
    return NULL;
}

PackagePin* EV_TestProg::
GetPackagePin(int pgid)
{
    tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
    TR_DEBUG2(TEST_SUPPORT,BIT_30,FALSE,
	      "EV_TestProg::GetPackagePin(pgid = %d), this = %s",pgid,Id());
	
    Loadboard *activeLb = static_cast<Loadboard*>(GetActiveLoadboard());
    if (activeLb && (pgid >= 0) && (pgid < PinList.GetSize ()))
        return activeLb->GetPin(pgid, true);

    TR_DEBUG0(TEST_SUPPORT,BIT_30,FALSE,"EV_TestProg::GetPackagePin(), return NULL");
    return NULL;
}


ev_SiteNumber EV_TestProg::
GetDisplayableSite () const
{
    SharedMemory::lock shmLock;
    EV_TestProg *nc_this = const_cast<EV_TestProg *>(this);
    bool site_found = false;

    // Iterate across Viewable sites and use the first site that is active. 
    ev_SiteIterator Iter(ViewableSites);
    for (ev_SiteNumber site = Iter.Start (); Iter.Done () == FALSE; site = Iter.Next ()) {
	if (nc_this->GetActiveSites().IsSiteSet(site)) {
	    site_found = true;
	    if (site != TempDisplayableSite) {
		nc_this->TempDisplayableSite = site;
#ifdef PHASE_EV_LIB
		nc_this->GlobalUpdate(EV_DISPLAY_SITE_CHANGE);
#endif
	    }
	    break;
	}
    }
    
    // If no site was found then check if TempDisplayableSite is active and valid and use that.
    if ((false == site_found) && (ev_NoSite != TempDisplayableSite)) {
	if (nc_this->GetActiveSites().IsSiteSet(TempDisplayableSite)) {
	    site_found = true;
	}		
    }

    // Last set TempDisplayableSite to the first active site.
    if (false == site_found) {
	ev_SiteIterator Iter2(nc_this->GetActiveSites());
	ev_SiteNumber site =  Iter2.Start();
	if (site != TempDisplayableSite) {
	    nc_this->TempDisplayableSite = site;
#ifdef PHASE_EV_LIB
	    nc_this->GlobalUpdate(EV_DISPLAY_SITE_CHANGE);
#endif	 
	}   
    }
    return TempDisplayableSite;
}


void EV_TestProg::
SetDisplayableSite (ev_SiteNumber site_number)
{
    SetViewableSites(site_number);
}

ev_SiteInfo& EV_TestProg::
GetViewableSites()
{
    return ViewableSites;
}


void EV_TestProg::
SetViewableSites(ev_SiteNumber site)
{
    if (LoadedSites.GetSiteInfo().IsSiteSet(site)) {
	ViewableSites.SetSite(site);
    	GlobalUpdate(EV_DISPLAY_SITE_CHANGE);
    }
}

void EV_TestProg::
SetViewableSites(const ev_SiteInfo &vs)
{
    if (vs != ViewableSites) {
	ViewableSites = (vs & LoadedSites.GetSiteInfo());
#ifdef PHASE_EV_LIB
    	GlobalUpdate(EV_DISPLAY_SITE_CHANGE);
#endif
    }
}

ev_SiteInfo& EV_TestProg::
GetLoadedSites ()
{
    return LoadedSites.GetSiteInfo ();
}

ev_SiteInfo& EV_TestProg::
GetSelectedSites ()
{
    return SelectedSites.GetSiteInfo ();
}

ev_SiteInfo& EV_TestProg::
GetEnabledSites ()
{
    return EnabledSites.GetSiteInfo ();
}

ev_SiteInfo& EV_TestProg::
GetActiveSites ()
{
    return ActiveSites.GetSiteInfo ();
}

ev_SiteInfo& EV_TestProg::
GetOverallSelectedSites ()
{
    return OverallSelectedSites.GetSiteInfo();
}

ev_SiteInfo& EV_TestProg::
GetOverallLoadedSites ()
{
    return OverallLoadedSites.GetSiteInfo();
}

void EV_TestProg::
RemoveSelectedSite (ev_SiteNumber site)
{
    SharedMemory::lock shmLock;
    if (false == tr_sp->InMIMAMode()) {
	RemoveOverallSelectedSite(site);
    }
    else {
	int x = GetExecNestLevel();
	if (x > 1) {
	    EV_WARNING0(0,"Cannot remove selected sites while at a breakpoint.");
	}
	else if (SelectedSites.IsSiteSet (site)) {
	    SelectedSites.GetSiteInfo ().RemoveSite (site);
	}
    }
#ifdef PHASE_EV_LIB
    GlobalUpdate(EV_SELECTED_SITE_CHANGE);
#endif
}

void EV_TestProg::
AddSelectedSite (ev_SiteNumber site)
{
    SharedMemory::lock shmLock;	

    if (false == tr_sp->InMIMAMode()) {
	AddOverallSelectedSite(site);
    }	
    else {
	if (GetExecNestLevel() > 1) {
	    EV_WARNING0(0,"Cannot add selected sites while at a breakpoint.");
	}
	else if (SelectedSites.IsSiteSet (site) == FALSE) {
	    SelectedSites.GetSiteInfo ().AddSite (site);
	}
    }
#ifdef PHASE_EV_LIB
    GlobalUpdate(EV_SELECTED_SITE_CHANGE);
#endif
}

void EV_TestProg::
RemoveLoadedSite (ev_SiteNumber site)
{
    SharedMemory::lock shmLock;	
    if (false == tr_sp->InMIMAMode()) {
	RemoveOverallLoadedSite(site);
    }
    else {
	if (GetExecNestLevel() > 1) {
	    EV_WARNING0(0,"Cannot remove loaded sites while at a breakpoint.");
	}
	else if (LoadedSites.IsSiteSet (site)) {
	    LoadedSites.GetSiteInfo ().RemoveSite (site);
	}
    }
#ifdef PHASE_EV_LIB
    GlobalUpdate(EV_LOADED_SITE_CHANGE);
#endif
}

void EV_TestProg::
AddLoadedSite (ev_SiteNumber site)
{
    SharedMemory::lock shmLock;	
    if (false == tr_sp->InMIMAMode()) {
	AddOverallLoadedSite(site);
    }
    else {
	if (GetExecNestLevel() > 1) {
	    EV_WARNING0(0,"Cannot add loaded sites while at a breakpoint.");
	}
	else if (LoadedSites.IsSiteSet (site) == FALSE) {
	    ev_SiteInfo loaded_site_info(GetLoadedSites());
	    loaded_site_info.AddSite(site);
	    GetLoadedSites().SetSite(loaded_site_info);
	}
    }
#ifdef PHASE_EV_LIB
    GlobalUpdate(EV_LOADED_SITE_CHANGE);
#endif
}

void EV_TestProg::
RemoveOverallSelectedSite (ev_SiteNumber site)
{
    SharedMemory::lock shmLock;	
    int x = GetExecNestLevel();
    if (x > 1) {
	EV_WARNING0(0,"Cannot remove tester selected sites while at a breakpoint.");
    }
    else if (OverallSelectedSites.IsSiteSet (site)) {
	OverallSelectedSites.GetSiteInfo ().RemoveSite (site);
    }
}

void EV_TestProg::
AddOverallSelectedSite (ev_SiteNumber site)
{
    SharedMemory::lock shmLock;	
    if (GetExecNestLevel() > 1) {
	EV_WARNING0(0,"Cannot add tester selected sites while at a breakpoint.");
    }
    else if (OverallSelectedSites.IsSiteSet (site) == FALSE) {
	OverallSelectedSites.GetSiteInfo ().AddSite (site);
    }
}

void EV_TestProg::
RemoveOverallLoadedSite (ev_SiteNumber site)
{
    SharedMemory::lock shmLock;	
    if (GetExecNestLevel() > 1) {
	EV_WARNING0(0,"Cannot remove tester loaded sites while at a breakpoint.");
    }
    else if (OverallLoadedSites.IsSiteSet (site)) {
	OverallLoadedSites.GetSiteInfo ().RemoveSite (site);
    }
}

void EV_TestProg::
AddOverallLoadedSite (ev_SiteNumber site)
{
    SharedMemory::lock shmLock;	
    if (GetExecNestLevel() > 1) {
	EV_WARNING0(0,"Cannot add tester loaded sites while at a breakpoint.");
    }
    else if (OverallLoadedSites.IsSiteSet (site) == FALSE) {
        ev_SiteInfo loaded_site_info(GetOverallLoadedSites());
	loaded_site_info.AddSite(site);
	GetOverallLoadedSites().SetSite(loaded_site_info);
    }
}

void EV_TestProg::
SetExecNestLevel (int nest_level)
{
    if ((ExecNestLevel == 0) && (nest_level == 1)) {
		/* This condition happens only when Ev_exec is reset and
		   brought back up. We need to reset the execution level
		   at this point because Ev_exec may have gone down without
		   making it to the end to reset the ExecCxt stack. */
	for (int sec = 0; sec < ev_MaxSegment; sec++) {
	    int top = ExecCxt[sec].GetTop ();
	    for (int ii = top; ii > 1; ii--)
		ExecCxt[sec].Pop ();
	    LastContextSetByPSeq[sec] = -1;
	}
    }
    ExecNestLevel = nest_level;
}

void EV_TestProg::
SetCadenceExecNestLevel (int nest_level)
{
    CadenceExecNestLevel = nest_level;
}

void EV_TestProg::
SetDLogFilterExpr (int which, const char *str)
{
    if ((which >= 0) && (which < EV_MAX_DLOG_FUNC)) {
	boolean NeedUpdate = FALSE;
	Expr *ee = DLogFilters[which].dref ();
	if ((str != NULL) && (strlen (str) > 0)) {
	    Expr temp;
 	    Expr *FE = DLogGlobalFilter.dref ();
	    if (FE != NULL)
	    	temp.FixType (FE -> GetExprType ());
	    if (temp.Change (str)) {
    	    	if (ee == NULL) {
	    	    char buff[256];
	    	    sprintf (buff, "%s%d", EV_NS(EV_TP_DLOG_PREFIX_NAME), which);
	    	    ee = CreateGlobalExpr (BASE_SHARED_SHMINFO, buff);
	    	    DLogFilters[which] = *ee;
	    	    NeedUpdate = TRUE;
	    	}
	    	ee -> Change (str);
	    }
	}
	else if (ee != NULL) {
	    delete ee;
	    DLogFilters.Zap (which);
	    NeedUpdate = TRUE;
	}
	if (NeedUpdate)
	    UpdateDLogFilterRes ();
    }
}

const Expr *EV_TestProg::
GetDLogFilterExpr (int which) const
{
    if ((which >= 0) && (which < EV_MAX_DLOG_FUNC)) {
	Expr *ee = DLogFilters[which].dref ();
	return ee;
    }
    return NULL;
}

EV_FILTER_TYPE EV_TestProg::
GetDLogFilterValue (int which) const
{
    if ((which >= 0) && (which < EV_MAX_DLOG_FUNC)) {
	Expr *ee = DLogFilters[which].dref ();
	if (ee != NULL) {
	    int IValue = ee -> GetIntValue ();
	    if ((IValue >= 0) && (IValue < EV_FILTER_LAST_TYPE))
	    	return EV_FILTER_TYPE (IValue);
	}
    }
    Expr *ee = DLogGlobalFilter.dref ();
    return (ee != NULL) ? EV_FILTER_TYPE (ee -> GetIntValue ()) : EV_FILTER_OFF;
}

Expr *EV_TestProg::
CreateGlobalExpr (const ev_ShmDebugInfo &debugInfo, const char *Name1,
		  const char *Name2, const char *Name3)
{
    ReservedWord *GRec = GlobalRec.dref ();
    if ((GRec != NULL) && (Name1 != NULL)) {		/* atleast one name... No single named global expressions please */
	const SharedString *s1 = (Name1 != NULL) ? SharedStringTable.Submit (EV_RESERVED_WORD, Name1) : NULL;
	const SharedString *s2 = (Name2 != NULL) ? SharedStringTable.Submit (EV_RESERVED_WORD, Name2) : NULL;
	const SharedString *s3 = (Name3 != NULL) ? SharedStringTable.Submit (EV_RESERVED_WORD, Name3) : NULL;
	Expr *ee = new(debugInfo) Expr (*GRec, s1, s2, s3);
	return ee;
    }
    return new(debugInfo) Expr ();
}

Expr *EV_TestProg::
CreateUnisonExpr (const ev_ShmDebugInfo &debugInfo, const char *Name1,
		  const char *Name2, const char *Name3)
{
    ReservedWord *GRec = UnisonRec.dref ();
    if ((GRec != NULL) && (Name1 != NULL)) {		/* atleast one name... No single named global expressions please */
	const SharedString *s1 = (Name1 != NULL) ? SharedStringTable.Submit (EV_RESERVED_WORD, Name1) : NULL;
	const SharedString *s2 = (Name2 != NULL) ? SharedStringTable.Submit (EV_RESERVED_WORD, Name2) : NULL;
	const SharedString *s3 = (Name3 != NULL) ? SharedStringTable.Submit (EV_RESERVED_WORD, Name3) : NULL;
	Expr *ee = new(debugInfo) Expr (*GRec, s1, s2, s3);
	return ee;
    }
    return new(debugInfo) Expr ();
}

Expr *EV_TestProg::
CreateConfigExpr (const ev_ShmDebugInfo &debugInfo, const char *Name1,
		  const char *Name2, const char *Name3)
{
    ReservedWord *GRec = ConfigRec.dref ();
    if ((GRec != NULL) && (Name1 != NULL)) {		/* atleast one name... No single named global expressions please */
	const SharedString *s1 = (Name1 != NULL) ? SharedStringTable.Submit (EV_RESERVED_WORD, Name1) : NULL;
	const SharedString *s2 = (Name2 != NULL) ? SharedStringTable.Submit (EV_RESERVED_WORD, Name2) : NULL;
	const SharedString *s3 = (Name3 != NULL) ? SharedStringTable.Submit (EV_RESERVED_WORD, Name3) : NULL;
	Expr *ee = new(debugInfo) Expr (*GRec, s1, s2, s3);
	return ee;
    }
    return new(debugInfo) Expr ();
}

Expr *EV_TestProg::
CreateRunTimeExpr (const ev_ShmDebugInfo &debugInfo, const char *Name1,
		   const char *Name2, const char *Name3)
{
    ReservedWord *GRec = RunTimeRec.dref ();
    if ((GRec != NULL) && (Name1 != NULL)) {		/* atleast one name... No single named global expressions please */
	const SharedString *s1 = (Name1 != NULL) ? SharedStringTable.Submit (EV_RESERVED_WORD, Name1) : NULL;
	const SharedString *s2 = (Name2 != NULL) ? SharedStringTable.Submit (EV_RESERVED_WORD, Name2) : NULL;
	const SharedString *s3 = (Name3 != NULL) ? SharedStringTable.Submit (EV_RESERVED_WORD, Name3) : NULL;
	Expr *ee = new(debugInfo) Expr (*GRec, s1, s2, s3);
	return ee;
    }
    return new(debugInfo) Expr ();
}



//------------------------------------------------------------------------------

int EV_TestProg::RegisterWaveformRowObject (const UNO_WaveformRow *wfRow)
{
    if (wfRow == NULL) return -1;

    int index(GlobalWaveformRows.LargestDefined() + 1);
	GlobalWaveformRows[index] = wfRow;
    return index;
}

void EV_TestProg::UnRegisterWaveformRowObject (const UNO_WaveformRow *wfRow)
{
   int ii;
   if ((wfRow != NULL) && (ii = GlobalWaveformRows.FindPtr((UNO_WaveformRow*)wfRow)) != -1)
	   GlobalWaveformRows.Zap(ii);
}
	
const UNO_WaveformRow *EV_TestProg::GetWaveformRowObject (int wfR_id) const
{
    const UNO_WaveformRow *wfRow = NULL;
    if ((wfR_id >= 0) && (wfR_id < GlobalWaveformRows.GetSize()))
		wfRow = GlobalWaveformRows[wfR_id].dref ();

    return (wfRow);
}

//------------------------------------------------------------------------------

int EV_TestProg::
RegisterPinModesRowObject (const EVM_PinModesRow *pmrow)
{
   int index = EV_INVALID_PMRID;
   if (pmrow != NULL) {
       index = GlobalPinModesRows.LargestDefined() + 1;
       GlobalPinModesRows[index] = pmrow;
   }
   return index;
}

//------------------------------------------------------------------------------

void EV_TestProg::
UnRegisterPinModesRowObject (const EVM_PinModesRow *pmrow)
{
   int ii;
   if ((pmrow != NULL) && (ii = GlobalPinModesRows.FindPtr((EVM_PinModesRow *)pmrow)) != -1)
      GlobalPinModesRows.Zap(ii);
}
	
//------------------------------------------------------------------------------

const EVM_PinModesRow *EV_TestProg::
GetPinModesRowObject (int pmrow_id) const
{
    const EVM_PinModesRow *pmrow = NULL;
    if ((pmrow_id >= 0) && (pmrow_id < GlobalPinModesRows.GetSize())) {
	pmrow = GlobalPinModesRows[pmrow_id].dref ();
    }
    return (pmrow);
}

//------------------------------------------------------------------------------

void EV_TestProg::
UpdateDLogFilterRes ()
{
    char buff[4096];
    Expr *ee = DLogGlobalFilter.dref ();
    if (ee != NULL) {
    	sprintf (buff, "evDlogBits(%s", EV_NS(ee -> GetName (0, TRUE)));
  	for (int ii = 0; ii < EV_MAX_DLOG_FUNC; ii++) {
	    ee = DLogFilters[ii].dref ();
	    if (ee != NULL) {
		const char *expr_name = ee -> GetName (0, TRUE);
	 	if (expr_name != NULL) {
		    strcat (buff, ",");
		    strcat (buff, expr_name);
		}
	    }
	}
	strcat (buff, ")");
	ee = DLogGlobalFilterRes.dref ();
	if (ee == NULL) {
	    ee = new(BASE_SHARED_SHMINFO) Expr ();
	    DLogGlobalFilterRes = *ee;
	}
	ee -> Change (buff);
    }
}

struct evT_DlogBitConvertT {
    EV_FILTER_TYPE filter;
    int bits;
};
static struct evT_DlogBitConvertT evT_DlogBitConvert[] = {
    { EV_FILTER_ON,		EV_DO_DLOG | EV_DLOG_ON_ALL },
    { EV_FILTER_FAIL_ONLY,	EV_DO_DLOG | EV_DLOG_FAIL_ONLY | EV_DLOG_NO_ENGR },
    { EV_FILTER_AS_TRIG,	EV_DLOG_DO_TRIG }, // LTXtr15678 6-4-98 VG
    { EV_FILTER_OFF,		EV_DO_NOTHING },
    { EV_FILTER_FAIL_FUNPAT,	EV_DO_DLOG | EV_DLOG_FAIL_ONLY | EV_DLOG_FAIL_FUN_PAT },
    { EV_FILTER_FAIL_FUNWAV,	EV_DO_DLOG | EV_DLOG_FAIL_ONLY | EV_DLOG_FAIL_FUN_WAV },
    { EV_FILTER_LAST_TYPE,	EV_DO_NOTHING }
};

int EV_TestProg::
GetDlogBitConversion (EV_FILTER_TYPE filter)
{
    if ((filter >= 0) && (filter < EV_FILTER_LAST_TYPE)) {
    	EV_ASSERT2 (evT_DlogBitConvert[filter].filter == filter, "Change made to EV_FILTER_TYPE not completed. Expect %d, got %d",
				filter, evT_DlogBitConvert[filter].filter);
    	return evT_DlogBitConvert[filter].bits;
    }
    return EV_DO_NOTHING;
}

//------------------------------------------------------------------------------
// PURPOSE: To notify a tool of the type given.
void EV_TestProg::update_window_of_type( ev_type the_type, int the_p1,
                                         int     the_p2,   int the_p3,
                                         int     the_p4 )
{
   tr_check_shm_sem_c CheckSem( __FILE__, __LINE__ );

   BaseSymbol* object[ 500 ];
   int         num_of_objs = EV_GetObjectPtrList( object, 500, the_type );
   int         done        = 0;

   for( int i = 0; (( i < num_of_objs ) && !done ); i++ )
   {
      if( object[i] )
      {
         int size = WindowIDs.LargestDefined() + 1;
         int j = 0;
         for( j = 0; (( j < size ) && !done ); j++ )
         {
            if( WindowIDs[j] && object[i]->AmIRegistered( WindowIDs[j] ))
            {
               EV_TestProgPtr temp = *this; // gets rid of a compile warning.
               WN.SendEvent( WindowIDs[j], temp, the_p1, the_p2, the_p3, the_p4 );
               done = 1;
            }
         } // for j

         size = my_SocketIDs.LargestDefined() + 1;
         for( j = 0; (( j < size ) && !done ); j++ )
         {
            if( my_SocketIDs[j] && object[i]->IsSocketRegistered( my_SocketIDs[j] ))
            {
               EV_TestProgPtr temp = *this; // gets rid of a compile warning.
               WN.SendEvent( my_SocketIDs[j], temp, the_p1, the_p2, the_p3,
                             the_p4, 1 );
               done = 1;
            }
         } // for j
      } // if object
   } // for i
} // EV_TestProg::update_window_of_type */


//Methods for registering plot or margin objects into the array, accssing and removing them from the array.
int EV_TestProg::GetLargestPlotOrMarginObjectId()
{
    return GlobalPlotOrMarginObjects.LargestDefined();
}

void EV_TestProg::RegisterGlobalPlotOrMarginObject (const BaseSymbolPtr &plot_or_marginobject) 
{
    int current_id = GlobalPlotOrMarginObjects.LargestDefined();
    GlobalPlotOrMarginObjects[current_id + 1] =  plot_or_marginobject;
}

BaseSymbolPtr &EV_TestProg::GetGlobalPlotOrMarginObject (int id)
{
    return GlobalPlotOrMarginObjects[id];
}

void EV_TestProg::RemovePlotOrMarginObject(const BaseSymbolPtr &objptr)
{
    int largest_id = GlobalPlotOrMarginObjects.LargestDefined();
    for (int id = largest_id; id >=0; id--)
    {
	 BaseSymbolPtr &cur_objptr = GlobalPlotOrMarginObjects[id];
	 if(cur_objptr == objptr)
	     GlobalPlotOrMarginObjects.Squeeze(id);
   }
}

void EV_TestProg::RemovePlotOrMarginObject(int id)
{
    GlobalPlotOrMarginObjects.Squeeze(id);
}


GenerateStateNotification * EV_TestProg::GetStateNotificationPtr(bool displayErr)
{
  static SOCK_IPC *nic_sock = NULL;
  LTXService service = eNicif;

  //we can not just trust this static here since there's chance MTP_Client::Disconnect
  //may be called somewhere else and this one will not have knowledge of it so we are
  //using deleted socket - yux 09/12/2003
  if (nic_sock && nic_sock != MTP_Client::Connection(service)) //check deleted or re-created
      {
      //note this does not handle the case where it is deleted and re-created with the address happen
      //to be at the same old address - not sure if that matters
      //recreate the state notification ptr
      nic_sock = NULL;
      delete EVXStateNotificationPtr; //note since nic_sock is not NULL before, that means the destructor of this will not delete the nic_sock object
      EVXStateNotificationPtr = NULL; //this will make it fall into the code below and re-initialize
      }

  if(EVXStateNotificationPtr == NULL) {
    //check if a nicif connection already exists for this process
    STS  sts;
    nic_sock = MTP_Client::GetSocket(service,sts);
    if (!sts.ok()) {
     nic_sock = NULL;
    }


    if(nic_sock == NULL) {
      //no nicif connection
      sts.clear();
      EVXStateNotificationPtr = new GenerateStateNotification(tr_sp->tester_name, tr_sp->test_head+1,sts);
      if(!sts.ok()) {
	 if (displayErr) {
	      fprintf(stderr, "Error GetStateNotificationPtr: %s\n", sts.msg());
         }
	 delete EVXStateNotificationPtr;
         EVXStateNotificationPtr = NULL;
      }
    }
    else {
      //already have nicif connection
      EVXStateNotificationPtr = new GenerateStateNotification(nic_sock,tr_sp->test_head+1,sts);
      if (!sts.ok()) {
	if (displayErr) {
	    fprintf(stderr, "Error GetStateNotificationPtr : %s\n", sts.msg());
        }
	delete EVXStateNotificationPtr;
	EVXStateNotificationPtr = NULL;
      }
    }
  }
  return EVXStateNotificationPtr;  
}


void EV_TestProg::EVXStateNotification(const EVX_PROGRAM_STATE program_state, const char *text_msg)
{
#ifdef PHASE_EXEC_LIB
  stgcore::uxi_impl::SendStateNotifyEvent(program_state);
#endif
  // Added this when trying to unit test LotId accessor during UTL project.
  // There is no other process to notify for unit test.
  if ( (tr_sw_test_program == 1) || LtxUnitTestProgram )  
    return;

  STS sts;
  GenerateStateNotification *notify = GetStateNotificationPtr();

  if(notify != NULL) {
    sts.clear();
    notify->programChange(program_state, text_msg, sts);
    if(!sts.ok())
      fprintf(stderr, "ERROR EVXStateNotification programChange: %s\n", sts.msg());
  }
  else
    fprintf(stderr, "ERROR EVXStateNotification cannot generate StateNotification %d %s\n", program_state, EV_NS(text_msg));
}


void EV_TestProg::EVXStateNotification(const int array_size, const int site[], const int dnum[], const int sw_bin[], const int hw_bin[], const int pass[], const LWORD dsp_status)
{

  if (LtxUnitTestProgram)
    return;
  SetProgramRunning(false);

  if (LtxUnitTestProgram)
    return;
  STS sts;
  GenerateStateNotification *notify = GetStateNotificationPtr();
  
  if(notify != NULL) {
    sts.clear();
    notify->programRunDone(array_size, site, dnum, sw_bin, hw_bin, pass, sts, dsp_status);

    if(!sts.ok())
      fprintf(stderr, "ERROR EVXStateNotification programRunDone: %s\n", sts.msg());
  }
  else
    fprintf(stderr, "ERROR EVXStateNotification cannot generate StateNotification for programRunDone\n.");
}

void EV_TestProg::EVXStateNotification(const EVX_STATE evx_state)
{
    STS sts;
    GenerateStateNotification *notify = GetStateNotificationPtr(!LtxSoftwareUnitTest);
    if (notify == NULL) {
	if (!LtxSoftwareUnitTest)
	    fprintf(stderr, "ERROR EVXStateNotification cannot generate StateNotification for EVX_STATE\n.");
	return;
    }
  
    switch (evx_state) {
    case EVX_SELECTED_SITES_CHANGE:
	{
	    int mmax_site = EV_CURTP->GetOverallLoadedSites().GetMaxSite();
	    if (mmax_site == ev_NoSite)
		mmax_site = 0;
	    int num_words = 0;
	    const unsigned int *mswords = EV_CURTP->GetSelectedSites().GetAllSiteBits(num_words);
	    std::vector<int>MSelectedSiteList;
	    for (int ii=0; ii<num_words; ii++) {
		MSelectedSiteList.push_back(mswords[ii]);
	    }
	    notify->selectedSitesChange(mmax_site, MSelectedSiteList, sts);
	    if(!sts.ok())
		fprintf(stderr, "ERROR EVXStateNotification selectedSitesChange: %s\n", sts.msg());
	}
	break;
    case EVX_LOADED_SITES_CHANGE:
	{
	    int mmax_site = EV_CURTP->GetOverallLoadedSites().GetMaxSite();
	    if (mmax_site == ev_NoSite)
		mmax_site = 0;
	    int num_words = 0;
	    const unsigned int *mswords = EV_CURTP->GetLoadedSites().GetAllSiteBits(num_words);
	    std::vector<int>MLoadedSiteList;
	    for (int ii=0; ii<num_words; ii++) {
		MLoadedSiteList.push_back(mswords[ii]);
	    }
	    notify->loadedSitesChange(mmax_site, MLoadedSiteList, sts);
	    if(!sts.ok())
		fprintf(stderr, "ERROR EVXStateNotification loadedSitesChange: %s\n", sts.msg());
	}
	break;
    default:
	break;
    }
}
void EV_TestProg::set_profiler_name ( const char *name ) 
{
  tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
  EVProfilerName.strcpy(name, BASE_SHARED_SHMINFO);    
}

const char *EV_TestProg::get_profiler_name()
{
  tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
  return ( const char* )EVProfilerName;
}

void EV_TestProg::set_profiler_path( const char* the_path )
{
   tr_check_shm_sem_c tp_check( __FILE__,__LINE__ );
   if( the_path && the_path[0] )
      EVProfilerPath.strcpy( the_path, BASE_SHARED_SHMINFO );
}
const char* EV_TestProg::get_profiler_path( void ) const
{
   tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
   return ( const char* )EVProfilerPath;
}

void EV_TestProg::set_profiler_file( const char* the_file )
{
   tr_check_shm_sem_c tp_check( __FILE__,__LINE__ );
   if( the_file && the_file[0] )
      EVProfilerFile.strcpy( the_file, BASE_SHARED_SHMINFO );
}
const char* EV_TestProg::get_profiler_file( void ) const
{
   tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
   return ( const char* )EVProfilerFile;
}

void EV_TestProg::set_profiler_unit( const char* the_unit )
{
   tr_check_shm_sem_c tp_check( __FILE__,__LINE__ );
   if( the_unit && the_unit[0] )
      EVProfilerUnit.strcpy( the_unit, BASE_SHARED_SHMINFO );
}
const char* EV_TestProg::get_profiler_unit( void ) const
{
   tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
   return ( const char* )EVProfilerUnit;
}

ProgramControl * EV_TestProg::GetProgramControlPtr()
{
   return EV_TestProg::programControlInstance();
}

ProgramControl* EV_TestProg::programControlInstance( void )
{
  if(EVXProgramControlPtr == NULL) {
    if(EVXTestheadConnectionPtr == NULL) {

      EVXTestheadConnectionPtr = new TestheadConnection(tr_sp->tester_name, tr_sp->test_head+1);
      if(EVXTestheadConnectionPtr->getStatus() != EVXA::OK) {
	    fprintf(stderr, "GetProgramControlPtr: Error in TestheadConnection constructor:\n%s\n", EVXTestheadConnectionPtr->getStatusBuffer());
            delete EVXTestheadConnectionPtr;
            EVXTestheadConnectionPtr = NULL;
	    return NULL;
      } 
      
      // create ProgramControl object
      EVXProgramControlPtr  = new ProgramControl(*EVXTestheadConnectionPtr);
    }
  }
  return EVXProgramControlPtr;
}
  
int EV_TestProg::start_program( void ) // LTXun01224, 2-24-00 VG
{  
  ProgramControl *program = GetProgramControlPtr();
  if(program != NULL)
    {
      program->start(EVXA::NO_WAIT);
      return 0;
    }
  return 1;
}

int EV_TestProg::restart_program( void ) // LTXun01224, 2-24-00 VG
{
  ProgramControl *program = GetProgramControlPtr();
  if(program != NULL)
    {
      program->restart(EVXA::NO_WAIT);
      return 0;
    }
  return 1;
}

int EV_TestProg::reset_program( void ) // LTXun01224, 2-24-00 VG
{
  ProgramControl *program = GetProgramControlPtr();
  if(program != NULL)
    {
      program->reset();
      return 0;
    }
  return 1;
}

int is_site_enabled( void )
{
   return ( EV_CURTP->GetEnabledSites() ).NumberOfSites();
} // is_site_enabled */

//******************************************************************************
// RETURNS: total number of opened dll filename.
int EV_TestProg::total_dll_filename( void ) const
{
   return my_opened_dll.total_dll_filename();
} // EV_TestProg::total_dll_filename */

//------------------------------------------------------------------------------
// RETURNS: The position where the filename is added.  If the filename is
//          already added, just modify the my_saved_dll_index array.
// RECEIVE: the_filename -- the name of the file to be added.
int EV_TestProg::adding_dll_filename( const char* the_filename )
{
   TR_DEBUG1( DYNAMIC_LINK_MID, BIT_13, FALSE,
              "EV_TestProg::adding_dll_filename( the_filename = %s )\n",
              EV_NS( the_filename ));

   if(( the_filename == 0 ) || ( the_filename[0] == 0 )) return -1;

   int index =  my_opened_dll.adding_dll_filename( the_filename );
   TR_DEBUG1( DYNAMIC_LINK_MID, BIT_13, FALSE, "  Position in the list: %d",
              index );
   return index;
} // EV_TestProg::adding_dll_filename */

//------------------------------------------------------------------------------
// RETURNS: If fail to turn on/off for save of the dll filename, negative will
//          be returned.  If success, the position of where the file is, will be
//          returned.
//          A non-zero indicates a save of dll filename.
// RECEIVE: the_fullname       -- the name of the file to be searched.
//          the_save           -- integer indicating whether to save or not.
//          the_path_as_in_eva -- the path that shows in .eva (may be an
//                                absolute or a relative)
int EV_TestProg::saved_dll_filename( const char* the_fullname,
                                     int         the_save,
                                     const char* the_path_as_in_eva )
{
   TR_DEBUG3( DYNAMIC_LINK_MID, BIT_13, FALSE,
              "EV_TestProg::saved_dll_filename( the_filename = %s,\n"
              "                                 the_save     = %d,\n"
              "                                 the_path_as  = %s )",
              EV_NS( the_fullname ), the_save, EV_NS( the_path_as_in_eva ));
   return( saved_dll_filename( pos_dll_filename( the_fullname ), the_save,
                               the_path_as_in_eva ));
} // EV_TestProg::saved_dll_filename */

//------------------------------------------------------------------------------
// RETURNS: If fail to turn on/off for save of the dll filename, negative will
//          be returned.  If success, the position of where the file is, will be
//          returned.
//          A non-zero indicates a save of dll filename.
// RECEIVE: the_dll_position   -- the index to be set for the save bit.
//          the_save           -- integer indicating whether to save or not.
//          the_path_as_in_eva -- the path that shows in .eva (may be an
//                                absolute or a relative)
int EV_TestProg::saved_dll_filename( int         the_dll_position,
                                     int         the_save,
                                     const char* the_path_as_in_eva )
{
   return( my_opened_dll.saved_dll_filename( the_dll_position, the_save,
                                             the_path_as_in_eva ));
} // EV_TestProg::saved_dll_filename */

//------------------------------------------------------------------------------
// RETURNS: If fail to turn on/off for save of the dll filename, negative will
//          be returned.  If success, the position of where the file is, will be
//          returned.
//          A non-zero indicates a save of dll filename.
// RECEIVE: the_dll_position   -- the index to be set for the save bit.
//          the_extref         -- the EVO_ExternalRef objects
int EV_TestProg::saved_dll_filename( int         the_dll_position,
                                     BaseSymbol* the_extref )
{
   return( my_opened_dll.saved_dll_filename( the_dll_position, the_extref ));
} // EV_TestProg::saved_dll_filename */

//------------------------------------------------------------------------------
// PURPOSE: To remove the filename given from the list.
// RECEIVE: the_dll_position   -- the index to be removed.
int EV_TestProg::removing_dll_filename( int the_dll_position )
{
   TR_DEBUG1( DYNAMIC_LINK_MID, BIT_13, FALSE,
              "EV_TestProg::removing_dll_filename( the_dll_position = %d )",
              the_dll_position );
   TR_DEBUG1( DYNAMIC_LINK_MID, BIT_13, FALSE, "  Before -- Total files: %d",
              total_dll_filename() );

   my_opened_dll.removing_dll_filename( the_dll_position );

   TR_DEBUG1( DYNAMIC_LINK_MID, BIT_13, FALSE, "  After  -- Total files: %d",
              total_dll_filename() );
   return 1;
} // EV_TestProg::removing_dll_filename */

//------------------------------------------------------------------------------
// RETURNS: the position in the list where the filename is, starting from 0.
// RECEIVE: the_filename -- the name of the file to be search.
int EV_TestProg::pos_dll_filename( const char* the_filename ) const
{
   return( my_opened_dll.pos_dll_filename( the_filename ));
} // EV_TestProg::pos_dll_filename */

//------------------------------------------------------------------------------
// RETURNS: the position in the list where the handle is, starting from 0.
// RECEIVE: the_handle -- the name of the handle to be search.
int EV_TestProg::pos_dll_handle( const void* the_handle ) const
{
   return( my_opened_dll.pos_dll_handle( the_handle ));
} // EV_TestProg::pos_dll_handle */

//------------------------------------------------------------------------------
// RETURNS: to get the name of the file at that position
// RECEIVE: the_index -- the position of the file in the list
const char* EV_TestProg::dll_filename( int the_index ) const
{
   return my_opened_dll.dll_filename( the_index );
} // EV_TestProg::dll_filename */

//------------------------------------------------------------------------------
// RETURNS: the path name in .eva for the filename given
// RECEIVE: the_index -- the position of the file in the list
const char* EV_TestProg::dll_eva_pathname( int the_index ) const
{
   return my_opened_dll.dll_eva_pathname( the_index );
} // EV_TestProg::dll_eva_pathname */

//------------------------------------------------------------------------------
// RETURNS: is the index given to be saved or not?
// RECEIVE: the_index -- the position of the file in the list
int EV_TestProg::is_dll_filename_saved( int the_dll_position ) const
{
   return( my_opened_dll.is_dll_filename_saved( the_dll_position ));
} // EV_TestProg::is_dll_filename_saved */
//------------------------------------------------------------------------------
// RETURNS: the external ref for the dll
BaseSymbol* EV_TestProg::GetExternalRef_4_dll( int the_index ) const
{
   return my_opened_dll.GetExternalRef_4_dll( the_index );
} // EV_TestProg::GetExternalRef_4_dll */

//------------------------------------------------------------------------------
void EV_TestProg::updating_installed_method( void )
{
   my_opened_dll.updating_installed_method();
} // EV_TestProg::updateing_installed_method */

//------------------------------------------------------------------------------
// RETURNS: the array of the dll filename.
const ShmptrNamePool* EV_TestProg::all_dll_filenames( void ) const
{
   return my_opened_dll.all_dll_filenames();
} // EV_TestProg::all_dll_filename */

//------------------------------------------------------------------------------
EVSODscp_List* EV_TestProg::all_opened_dlls( void )
{
   return &my_opened_dll;
} // EV_TestProg::all_opened_dlls */


//------------------------------------------------------------------------------
EVSODescription* EV_TestProg::dll_description( const char* the_filename )
{
   return dll_description_position( pos_dll_filename( the_filename ));
} // EV_TestProg::dll_description */

//------------------------------------------------------------------------------
EVSODescription* EV_TestProg::dll_description_position( int the_dll_position )
{
   return my_opened_dll.get_evso_dscp( the_dll_position );
} // EV_TestProg::dll_description */


//------------------------------------------------------------------------------
void EV_TestProg::installing_evso( int the_status )
{
   my_done_link_evso = the_status;
} // EV_TestProg::installing_evso */

//------------------------------------------------------------------------------
int EV_TestProg::status_installing_evso( void ) const
{
   return my_done_link_evso;
} // EV_TestProg::status_installing_evso */

//------------------------------------------------------------------------------

void EV_TestProg::set_limit_scale_level(int level)
{
    limit_scale_level = level;
}

int EV_TestProg::get_limit_scale_level() const
{
    return limit_scale_level;
}


//------------------------------------------------------------------------------
int EV_TestProg::updating_configuration( SWConfigStatus::CONTROL the_control,
                                         const EV_ConfigInfo*    the_config )
{
   return my_config_result.updating_configuration( the_control, the_config );;
} // EV_TestProg::updating_configuration */

//------------------------------------------------------------------------------
const EV_ConfigInfo* EV_TestProg::get_config_result( SWConfigStatus::CONTROL the_control ) const
{
   return my_config_result.get_config_result( the_control );
} // EV_TestProg::get_config_result */

//------------------------------------------------------------------------------
EV_ConfigInfo* EV_TestProg::get_config_result( SWConfigStatus::CONTROL the_control )
{
   return my_config_result.get_config_result( the_control );
} // EV_TestProg::get_config_result */

//------------------------------------------------------------------------------
EV_ConfigInfo* EV_TestProg::get_config_result( int the_control )
{
   return my_config_result.get_config_result( the_control );
} // EV_TestProg::get_config_result */

//------------------------------------------------------------------------------
const EV_ConfigInfo* EV_TestProg::get_config_result( int the_control ) const
{
   return my_config_result.get_config_result( the_control );
} // EV_TestProg::get_config_result */

//------------------------------------------------------------------------------
EV_ConfigInfo* EV_TestProg::get_config_fr_eva( int the_control, int the_index  )
{
   return my_config_result.get_config_fr_eva( the_control, the_index );
} // EV_TestProg::get_config_fr_eva */

//------------------------------------------------------------------------------
const EV_ConfigInfo* EV_TestProg::get_config_fr_eva( SWConfigStatus::CONTROL the_control,
                                                     int                     the_index ) const
{
   return my_config_result.get_config_fr_eva( the_control, the_index );
} // EV_TestProg::get_config_fr_eva */

//------------------------------------------------------------------------------
const EV_ConfigInfo* EV_TestProg::get_config_fr_eva( int the_control, int the_index ) const
{
   return my_config_result.get_config_fr_eva( the_control, the_index );
} // EV_TestProg::get_config_fr_eva */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
// PURPOSE: to destroy the circular buffer of PGID
void EV_TestProg::destroy_PgidCacheHolder( void )
{
   SharedMemory::lock shmLock;
   int num = my_PgidCacheHolder.LargestDefined() + 1;
   for( int ii = 0; ii < num; ii++ )
      if( IS_PGID( my_PgidCacheHolder[ii] ))
      {
	 // reset the transient flag, before calling destructor
	 ev_PG_ResetFlag( my_PgidCacheHolder[ii], EVP_PG_Transient );
         ev_PG_Deallocate( my_PgidCacheHolder[ii] );
         my_PgidCacheHolder[ii] = -1;
      }
   my_PgidCacheInitialized = FALSE;	// PgidCache is destroyed (not initialized any more)
} // EV_TestProg::destroy_PgidCacheHolder */

//------------------------------------------------------------------------------
EV_Pgid EV_TestProg::ev_GetCachedPgid( void )
{
   // If this is the first call to get CachedPgid, initialized/create all CachedPgids
   if (my_PgidCacheInitialized == FALSE) {
      my_PgidCacheInitialized = TRUE;
      for( int ii = 0; ii < EV_PIN_CACHE_SIZE; ii++ ) {
         my_PgidCacheHolder[ii] = ev_PG_Allocate( BASE_SHMINFO );
	 // set the transient flag, so as it doesnot get destructed by mistake
	 ev_PG_SetFlag( my_PgidCacheHolder[ii], EVP_PG_Transient );

         // diana, 4/2007, update this to fill out the pingroups in the cache all the
         // time (it use to do it based on the env var RUN_AUTO_SQA). Also, it was
         // using MAX_TESTER_PINS which is overkill for most programs and it includes
         // pins that are not part of the adapterboards (the latter is all we need in
         // this context. Since we are doing this all the time now we want to be a
         // bit more conservative and use the actual number of max pins in the
         // program (that means max across all the adapterboards). Using this PinLogP
         // variable at Mark D.'s suggestion.
         EV_Pgid a_pgid( my_PgidCacheHolder[ii] );
         if( ii == 0 ) {
           if (PinLogP.LargestDefined() >= 1) {
             int maxPins = PinLogP[1].LargestDefined() + 1;  // num pins in site 1 entry
             for( int pp = 0; pp < maxPins; pp++ )
               a_pgid += pp;
           }
         }
         else
           a_pgid.Copy( my_PgidCacheHolder[0] );
      }
   }
   my_PinCacheNum &= EV_PIN_CACHE_MASK;
   EV_Pgid temp    = my_PgidCacheHolder[my_PinCacheNum];
   if( temp.Valid() )
      temp.Clear();
   else
   {
      // It should never come here, but just in case
      my_PgidCacheHolder[my_PinCacheNum] = ev_PG_Allocate( BASE_SHMINFO );
      // set the transient flag, so as it doesnot get destructed by mistake
      ev_PG_SetFlag( my_PgidCacheHolder[my_PinCacheNum], EVP_PG_Transient );
      temp = my_PgidCacheHolder[my_PinCacheNum];
   }
   my_PinCacheNum++;
   return temp;
} // EV_TestProg::ev_GetCachedPgid */

/******* Process Running Interface *******************************************/

//-----------------------------------------------------------------------------
//This function checks if the pid for the given proces is not 0.
//If it is not 0 then the process is running.
boolean EV_TestProg::isEnvProcessRunning(ENV_SET_OF_PROCS procName)
{
  int CHECK_PROCESS = 0;
  int PROCESS_IS_TOAST = -1;

  boolean running = FALSE;
  int testPid = 0;

  switch(procName) {
  case ENV_breakTool :
    testPid = breakToolPid;
    break;

  default:
    fprintf(stderr, "ERROR EV_TestProg::isEnvProcessRunning running: unknown process %d\n", procName);
    break;
  }

  //note: evtc normally belongs to user "ltx" while the breakTool belongs to the user,
  //so we can not use kill (2) which result in permission error, we can simply do a
  //ps and search the given pid - yux 06/20/2003
  /*if (testPid > 0)
      {
      const char *CMD = "/bin/ps -ef -o pid | /bin/grep %d | /bin/grep -v grep";
      char check_cmd[255] = "";
      sprintf(check_cmd, CMD, testPid);
      FILE *pf = popen(check_cmd, "r");
      int readPid = 0;
      while (fscanf(pf, "%d\n", &readPid) == 1)
          {
          if (readPid == testPid)
              {
              running = TRUE;
              break;
              }
          }
      pclose(pf);
      }*/
  if((testPid>0) && (kill(testPid, CHECK_PROCESS) != PROCESS_IS_TOAST)) { // is this process alive?
      // process is alive
      running = TRUE;
  }

  return running;
}

//-----------------------------------------------------------------------------
// This function sets the process pid in this object.  This is called by the 
// process to set the pid when the process starts.
boolean EV_TestProg::setEnvProcessRunning(ENV_SET_OF_PROCS procName, int pid)
{
  boolean status = FALSE;

  if(pid < 0)
    return status;

  switch (procName) {
  case ENV_breakTool :
    breakToolPid = pid;
    status = TRUE;
    break;

  default:
    fprintf(stderr, "ERROR EV_TestProg::setEnvProcessRunning: unknown process %d\n", procName);
    break;
  }

  return status;
}


//----------Methods for Loading pattern state notification----------------------

void EV_TestProg::
RecalcPercentage()
{
    if ((EV_CURTP -> TestChangeFlags (EVG_FLOW_FIRST_EXEC)) && (TotalPatternSize > 0)) {
        int curr_per = (int)((100.0 * PatternLoadedSize) / TotalPatternSize);
        int temp_calc = curr_per - (curr_per % Resolution);
        if (temp_calc > LastPercentageDisplayed) {
            /* send message to state notification */
            char state_msg[100];
            EV_CURTP->SetLastPercentageDisplayed(temp_calc);
            EVX_PROGRAM_STATE evx_state;
            if (EV_CURTP->GetTpaLoadFlag() == LOAD_ON_EVA_LOAD) {
                evx_state = EVX_PROGRAM_ON_LOAD_CONT;
            }
            else {      // LOAD_ON_DEMAND
                evx_state = EVX_PROGRAM_ON_DEMAND_CONT;
            }
            // Send notification in format for total Program Load
            sprintf(state_msg, "%d; Loading Patterns %d of %d",
                    (curr_per),
                    (PatternsLoaded + 1),
                    TotalPatterns);
            EVXStateNotification(evx_state, state_msg);
        }
    }
}

void EV_TestProg::
IncrPatternLoadedSize(int pattsize)
{
    PatternLoadedSize += pattsize;
}

void EV_TestProg::
IncrPatternsLoaded()
{
    ++PatternsLoaded;
}

void EV_TestProg::
SetLastPercentageDisplayed(int value)
{
    LastPercentageDisplayed = value;
}

// Notification need to send per 50k vectors of Pattern data
#define NOTIFICATION_BLOCK_SIZE (50 * 1024)

boolean EV_TestProg::
set_expr(const char *expr_name, int expr_value, ev_SiteNumber sn)
{
  if(expr_name == NULL)
    return FALSE;

  SharedMemory::lock shmLock;

  Expr *ee =  BaseSymbol::ExprLookup(expr_name);
  if(ee == NULL)
    return FALSE;

  ee->Jam(expr_value, sn);
  return TRUE;
}

boolean EV_TestProg::
set_expr(const char *expr_name, const char * expr_value, boolean jamExpr, ev_SiteNumber sn)
{
  if(expr_name == NULL)
    return FALSE;

  SharedMemory::lock shmLock;

  Expr *ee =  BaseSymbol::ExprLookup(expr_name);
  if(ee == NULL)
    return FALSE;

  if(jamExpr == FALSE)
    ee->JamString(expr_value, sn);
  else
    ee->Jam(expr_value, sn);

  LTXC::UBI::Events::SendChangedEvent((EVO_TestProgData *)testProgDataPtr.dref());

  return TRUE;
}


#if 0  //  Brune 7/2004 GCC port
boolean EV_TestProg::
set_expr(const char *expr_name, const ev_multi_int32& expr_value, const ev_SiteInfo& sites)
{
  if(expr_name == NULL)
    return FALSE;

  SharedMemory::lock shmLock;

  Expr *ee =  BaseSymbol::ExprLookup(expr_name);
  if(ee == NULL)
    return FALSE;

  ee->Jam(expr_value, sites);
  return TRUE;
}
#endif



/********************* get_expr *****************************/
// get_expr is used to get the jammed value from an expression.  
// This is used by system variables that are only jammed.

const char * EV_TestProg::
get_expr_string(const char *expr_name, ev_SiteNumber sn)
{
  if(expr_name == NULL) 
    return NULL;

  SharedMemory::lock shmLock;

  Expr *ee =  BaseSymbol::ExprLookup(expr_name);
  if (ee == NULL)
    return NULL;

  return ee->GetValue(NATURAL_FORMAT, 0, sn);

}

void EV_TestProg::
get_expr(const char *expr_name, double &value, ev_SiteNumber sn)
{
  if(expr_name == NULL) 
    return;

  SharedMemory::lock shmLock;

  Expr *ee =  BaseSymbol::ExprLookup(expr_name);
  if (ee == NULL)
    return;

  value = ee->GetValue(sn);

}

void EV_TestProg::
get_expr(const char *expr_name, int &value, ev_SiteNumber sn)
{
  if(expr_name == NULL) 
    return;

  SharedMemory::lock shmLock;
 
  Expr *ee =  BaseSymbol::ExprLookup(expr_name);
  if (ee == NULL)
    return;

  value = ee->GetIntValue(sn);

}

void EV_TestProg::
SetTCLocP(int32 tester_channel, int32 pin, int32 site)
{
  if ((tester_channel >= 0) && (tester_channel < EV_MAX_POSSIBLE_TESTER_PINS)) {
      unsigned32 value = ((pin << 16) & 0xFFFF0000);
      value |= (site & 0xFFFF);
      TCLocP[tester_channel] = value;
  }
}


boolean EV_TestProg::
GetTCLocP(int32 tester_channel, int32 &pin, int32 &site)
{
  
  if ((tester_channel >= 0) && (tester_channel < EV_MAX_POSSIBLE_TESTER_PINS)) {
      unsigned32 value = TCLocP[tester_channel];
      if (value != EV_NULL_CONFIG) {
         site = (value & 0xFFFF);
         pin = ((value >> 16) & 0xFFFF);
         return TRUE;
      }
  }
  // didn't find valid values, stuff the variables and return FALSE
  pin = -1;
  site = 0;
  return FALSE;
}

int EV_TestProg::
GetGlobalChangedValueTransactionCount () const
{
    return (GlobalChangedValueTransactionCount);
}


void EV_TestProg::
IncGlobalChangedValueTransactionCount ()
{
    GlobalChangedValueTransactionCount++;
}

int EV_TestProg::
GetMaxAllocatedCalID()
{
    return (NextCalID > 0) ? NextCalID - 1 : 0;
}

EVO_FlowNode *EV_TestProg::
GetActiveEVOFlowNode()
{
    return (ActiveEVOFlowNode.dref ());
}

void EV_TestProg::
SetActiveMSD(const EVO_MSDPtr &msd) 
{ 
    ActiveDigital = msd.dref (); 
};

void EV_TestProg::
SetActivePatSetup(const EVO_PatSetupPtr &patsetup) 
{ 
    ActiveDigital = patsetup.dref ();
};

EVO_MSD *EV_TestProg::
GetActiveMSD()
{
    auto * ptr = ActiveDigital.dref ();
    if (ptr)
        return ptr -> GetMSD();
    return NULL;
}

EVO_PatSetup *EV_TestProg::
GetActivePatSetup()
{
    auto * ptr = ActiveDigital.dref ();
    if (ptr)
        return ptr -> GetPatSetup();
    return NULL;
}

// Return the active digital object pointer
EV_DigitalBase *EV_TestProg::
GetActiveDigital() const
{
    return (ActiveDigital.dref ());
}

void EV_TestProg::
SetActiveDigital (const EV_DigitalBase *digital_base)
{
    if (digital_base)
        ActiveDigital = *digital_base;
    else
        ActiveDigital.SetNull();
}


void EV_TestProg::
SetGlobalTriggerRefDirty ()
{
    GlobalTriggerRefResolver.SetTriggerRefDirty ();
}

// ---------------------------------------------------------------------------


// ---------------------------------------------------------------------------

EVD_PatDebugCollectInfo *EV_TestProg::
GetPatDebugCollectInfo ()
{
    return (&PatDebugCollectInfo);
}

// ---------------------------------------------------------------------------

void EV_TestProg::
ZapSystemTestChAttr ()
{
    SystemTestChAttr.Zap ();
}

// ---------------------------------------------------------------------------

void EV_TestProg::
AddSystemTestChAttr (evTestChAttr &TestChAttr)
{
    SystemTestChAttr += TestChAttr;
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
void EV_TestProg::
SetTesterChannelAttr (int channel, evTestChAttr &TestChAttr)
{
    evTestChAttr *TestChAttrPtr = GetTesterChannelAttr (channel);
    if (TestChAttrPtr != NULL) {
	(*TestChAttrPtr) = TestChAttr;
	// Also update the system level PinAttr information
	//AddSystemTestChAttr (TestChAttr);
    }
}

// ---------------------------------------------------------------------------

void EV_TestProg::
AddTesterChannelAttr (int channel, evTestChAttr &TestChAttr)
{
    evTestChAttr *TestChAttrPtr = GetTesterChannelAttr (channel);
    if (TestChAttrPtr != NULL) {
	(*TestChAttrPtr) += TestChAttr;
	// Also update the system level PinAttr information
	//AddSystemTestChAttr (TestChAttr);
    }
}

// ---------------------------------------------------------------------------

void EV_TestProg::
DelTesterChannelAttr (int channel, evTestChAttr &TestChAttr)
{
    evTestChAttr *TestChAttrPtr = GetTesterChannelAttr (channel);
    if (TestChAttrPtr != NULL) {
	(*TestChAttrPtr) -= TestChAttr;
	// Note: Nothing done to the system level PinAttr information
	//       If needed, traverse though all the channels recompute system level PinAttr information.
    }
}

// ---------------------------------------------------------------------------

evTestChAttr *EV_TestProg::
GetTesterChannelAttr (int channel)
{
    evTestChAttr *TestChAttrPtr = NULL;
    if (channel >= 0) {
	TestChAttrPtr = TestChAttrArray[channel];
    }
    return (TestChAttrPtr);
}

// ---------------------------------------------------------------------------
#ifndef EVITERATOR_HXX
#include <evIterator.hxx>	// for evChannelIterator
#endif

void EV_TestProg::
ComputePinAttr (const EV_Pgid &Pgid)
{
    if (Pgid.Valid ()) {
	// Clear the PinAttr information for given Pgid
	ZapPinAttr (Pgid);
	// Now fill-up the PinAttr for given Pgid (for LoadedSites)
	ev_SiteInfo &loaded_sites = EV_CURTP -> GetLoadedSites ();
	evChannelIterator ChanIter (Pgid, TRUE, &loaded_sites);
	int channel;
	while ((channel = ChanIter.Next()) != TR_NULL_PIN) {
	    evTestChAttr *TestChAttrPtr = GetTesterChannelAttr (channel);
	    if (TestChAttrPtr != NULL) {
		AddPinAttr (Pgid, *TestChAttrPtr, ChanIter.Site ());
	    }
	}
    }
}

// ---------------------------------------------------------------------------

void EV_TestProg::
ZapPinAttr (const EV_Pgid &Pgid)
{
    if (Pgid.IsPin ()) {
	Pin_PinAttrArray.Zap ((int)Pgid);
    }
    else if (Pgid.IsGroup ()) {
	PinGroup_PinAttrArray.Zap (PGID_TO_INDEX ((int)Pgid));
    }
}

// ---------------------------------------------------------------------------

void EV_TestProg::
AddPinAttr (const EV_Pgid &Pgid, const evTestChAttr &pin_attr, ev_SiteNumber site)
{
    if (Pgid.IsPin ()) {
	Pin_PinAttrArray.AddPinAttr ((int)Pgid, pin_attr, site);
    }
    else if (Pgid.IsGroup ()) {
	PinGroup_PinAttrArray.AddPinAttr (PGID_TO_INDEX ((int)Pgid), pin_attr, site);
    }
}

// ---------------------------------------------------------------------------

evTestChAttr EV_TestProg::
GetPinAttr (const EV_Pgid &Pgid, const ev_SiteInfo &site_info)
{
    if (Pgid.IsPin ()) {
	return Pin_PinAttrArray.GetPinAttr ((int)Pgid, site_info);
    }
    else if (Pgid.IsGroup ()) {
	ev_PG_UpdatePinAttr ((int)Pgid);		// To ensure Pgid has its PinAttr updated
	return PinGroup_PinAttrArray.GetPinAttr (PGID_TO_INDEX ((int)Pgid), site_info);
    }
    return evTestChAttr::InvalidTestChAttr;
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

boolean EV_TestProg::
HasPinAttr (const EV_Pgid &Pgid, evAttrFlags flag, const ev_SiteInfo &site_info)
{
    bool return_value = false;
    if (((int)Pgid >= EV_MAX_POSSIBLE_PINS)
                   && ((int)Pgid < (EV_MAX_POSSIBLE_PINS
				    + EV_MAX_POSSIBLE_TESTER_PINS))) {
	int channel = (int)Pgid - EV_MAX_POSSIBLE_PINS;
	evTestChAttr *tchAttrPtr = GetTesterChannelAttr (channel);
	if (tchAttrPtr != NULL) {
	    return_value = tchAttrPtr -> IsAttrFlagSet (flag);
	}
    }
    else if (Pgid.IsPin ()) {
	return_value = Pin_PinAttrArray.HasPinAttr ((int)Pgid, flag, site_info);
    }
    else if (Pgid.IsGroup ()) {
	ev_PG_UpdatePinAttr ((int)Pgid);		// To ensure Pgid has its PinAttr updated
	return_value = PinGroup_PinAttrArray.HasPinAttr (PGID_TO_INDEX ((int)Pgid), flag, site_info);
    }
    return ((return_value == true) ? TRUE : FALSE);
}

// ---------------------------------------------------------------------------

boolean EV_TestProg::
HasPinAttr (const EV_Pgid &Pgid, evAttrFlags flag, ev_SiteNumber site)
{
    if (site == ev_ActiveSites) {
	return HasPinAttr (Pgid, flag, GetActiveSites ());
    }
    bool return_value = false;
    if (((int)Pgid >= EV_MAX_POSSIBLE_PINS)
                   && ((int)Pgid < (EV_MAX_POSSIBLE_PINS
				    + EV_MAX_POSSIBLE_TESTER_PINS))) {
	int channel = (int)Pgid - EV_MAX_POSSIBLE_PINS;
	evTestChAttr *tchAttrPtr = GetTesterChannelAttr (channel);
	if (tchAttrPtr != NULL) {
	    return_value = tchAttrPtr -> IsAttrFlagSet (flag);
	}
    }
    else if (Pgid.IsPin ()) {
	return_value = Pin_PinAttrArray.HasPinAttr ((int)Pgid, flag, site);
    }
    else if (Pgid.IsGroup ()) {
	ev_PG_UpdatePinAttr ((int)Pgid);		// To ensure Pgid has its PinAttr updated
	return_value = PinGroup_PinAttrArray.HasPinAttr (PGID_TO_INDEX ((int)Pgid), flag, site);
    }
    return ((return_value == true) ? TRUE : FALSE);
}

// ---------------------------------------------------------------------------

// Used to set/reset the Concurrent Test execution system support information
void EV_TestProg::
SetSystemSupportsConcurrentExec (bool supportFlag)
{
    SystemSupportsConcurrentExec = supportFlag;
}

// ---------------------------------------------------------------------------

// returns whether current system supports execution of Concurrent Test or not
bool EV_TestProg::
GetSystemSupportsConcurrentExec ()
{
    return (SystemSupportsConcurrentExec);
}

// ---------------------------------------------------------------------------

// returns whether current program has any Concurrent Test usage or not
boolean EV_TestProg::
HasConcurrentTestUsage () const
{
    return (ConcurrentTestUsed);
}

// ---------------------------------------------------------------------------

// Used to set/reset the Concurrent Test usage information
void EV_TestProg::
SetConcurrentTestUsed (boolean flag)
{
    ConcurrentTestUsed = flag;
}

// ---------------------------------------------------------------------------

void EV_TestProg::
SetMclExecutionContextId (int32 MclContextId)
{
    // Hack: At present only 32 MclContextId are supported (as ChildMask stored inside MCL is unsigned32)
    //       If changes are made to support more than 32 MclContextId, MCL as well as following check would need update.
    MclExecutionContextId = MclContextId & 0x1F;
}

// ---------------------------------------------------------------------------

int32 EV_TestProg::
GetMclExecutionContextId () const
{
    return (MclExecutionContextId);
}

// ---------------------------------------------------------------------------

void  EV_TestProg::
SetExtendedValidationMode( bool mode)
{
    ExtendedValidationMode = mode;
}

bool  EV_TestProg::
GetExtendedValidationMode() const
{
    return (ExtendedValidationMode);
}

void EV_TestProg::
SetDisableAllCompression(bool mode)
{
    if (mode != DisableAllCompression) {
        DisableAllCompression = mode;
        BaseSymbol *obj_list[16384];
        int NumObjects = EV_GetObjectPtrList(obj_list, 16384, EV_PAT_SETUP, NULL, TRUE);
	// Mark all PatSetup objects dirty for timing resolve
        for (int ii = 0; ii < NumObjects; ii++)
            ((EVO_PatSetup *)obj_list[ii]) -> ForceReload(true);
    }
}

bool EV_TestProg::
GetDisableAllCompression() const
{
    return DisableAllCompression;
}


/* ***************************************************************************** */
/*                             Class ev_SegmentExecModes                            */
/* ***************************************************************************** */

ev_SegmentExecModes::
ev_SegmentExecModes (EVP_ExecutionMode mode)
{
    Zap ();			// Clear the object
    GlobalExecMode = mode;	// Set the GlobalExecMode
}

/* ***************************************************************************** */

ev_SegmentExecModes::
ev_SegmentExecModes (const ev_SegmentExecModes &other)
{
    (*this) = other;		// Call assignment operator
}

/* ***************************************************************************** */

ev_SegmentExecModes &ev_SegmentExecModes::
operator= (const ev_SegmentExecModes &other)
{
    GlobalExecMode	= other.GlobalExecMode;
    ActiveVSegmentIndex = other.ActiveVSegmentIndex;
    memcpy ((void *)VSegmentIdArray,	   (void *)(other.VSegmentIdArray),	  sizeof (VSegmentIdArray));
    memcpy ((void *)VSegmentExecModeArray, (void *)(other.VSegmentExecModeArray), sizeof (VSegmentExecModeArray));
    return (*this);
}

/* ***************************************************************************** */

int ev_SegmentExecModes::
GetVSegmentIndex (int VSegmentId) const
{
    int return_index = -1;	// Default to not found
    if (VSegmentId != -1) {
	for (int ii = 0; ((ii < ev_MaxSegment) && (VSegmentIdArray[ii] != -1)); ii++) {
	    if (VSegmentIdArray[ii] == VSegmentId) {
		// Found entry for VSegmentId
		return_index = ii;
		break;	// out of the loop
	    }
	}
    }
    return (return_index);
}

/* ***************************************************************************** */

int ev_SegmentExecModes::
GetNumSegments () const
{
    int ii = 0;
    for (ii = 0; ii < ev_MaxSegment; ii++) {
	if (VSegmentIdArray[ii] == -1) {
	    // Found empty location
	    break;
	}
    }
    return (ii);
}

/* ***************************************************************************** */

int ev_SegmentExecModes::
GetVSegmentId (int32 which) const
{
    if ((which >= 0) && (which < ev_MaxSegment))
	return VSegmentIdArray[which];

    return (-1);
}

/* ***************************************************************************** */

void ev_SegmentExecModes::
Zap ()
{
    // Set to Default values
    GlobalExecMode	= EVP_ExecuteNormal;
    ActiveVSegmentIndex = -1;
    for (int ii = 0; ii < ev_MaxSegment; ii++) {
	VSegmentIdArray[ii]	  = -1;
	VSegmentExecModeArray[ii] = EVP_END_EXECUTE_MODE;
    }
}

/* ***************************************************************************** */

boolean ev_SegmentExecModes::
SetVSegmentActive (int32 VSegmentId)
{
    // If VSegemntId is found its index is set, else -1 is set
    ActiveVSegmentIndex = GetVSegmentIndex (VSegmentId);
    return ((ActiveVSegmentIndex != -1) ? TRUE : FALSE);
}

/* ***************************************************************************** */

EVP_ExecutionMode ev_SegmentExecModes::
GetGlobalExecMode () const
{
    return (GlobalExecMode);
}

/* ***************************************************************************** */

EVP_ExecutionMode ev_SegmentExecModes::
GetActiveExecMode () const
{
    EVP_ExecutionMode return_mode = EVP_END_EXECUTE_MODE;
    if (ActiveVSegmentIndex != -1) {
	return_mode = VSegmentExecModeArray[ActiveVSegmentIndex];
    }
    // If invalid mode, return GlobalExecMode
    if (return_mode == EVP_END_EXECUTE_MODE) {
	return_mode = GetGlobalExecMode ();
    }
    return (return_mode);
}


int ev_SegmentExecModes::
GetDataRatioByIndex (int32 which) const
{
    EVP_ExecutionMode return_mode = EVP_END_EXECUTE_MODE;
    if ((which >= 0) && (which < ev_MaxSegment)) {
	if (VSegmentIdArray[which] != -1) {
	    return_mode = VSegmentExecModeArray[which];
	}
	if (return_mode == EVP_END_EXECUTE_MODE) {
	    return_mode = GetGlobalExecMode ();
	}
    }
    return (return_mode);
}


/* ***************************************************************************** */

boolean	ev_SegmentExecModes::
operator== (const ev_SegmentExecModes &other) const
{
    if (this == &other)
	return TRUE;
    boolean lMismatch = FALSE;
    lMismatch |= (GlobalExecMode != other.GlobalExecMode) ? TRUE : FALSE;
    lMismatch |= (ActiveVSegmentIndex != other.ActiveVSegmentIndex) ? TRUE : FALSE;
    for (int ii = 0; ((ii < ev_MaxSegment) && (lMismatch == FALSE)); ii++) {
	lMismatch |= (VSegmentIdArray[ii] != other.VSegmentIdArray[ii]) ? TRUE : FALSE;
	lMismatch |= (VSegmentExecModeArray[ii] != other.VSegmentExecModeArray[ii]) ? TRUE : FALSE;
    }
    return ((lMismatch == TRUE) ? FALSE : TRUE);
}

/* ***************************************************************************** */

boolean ev_SegmentExecModes::
operator!= (const ev_SegmentExecModes &other) const
{
    return (((*this) == other) ? FALSE : TRUE);
}

/* ***************************************************************************** */

void ev_SegmentExecModes::
DebugDump (FILE *fout, int indent) const
{
    fprintf (fout,"%sDebugDump of ev_SegmentExecModes (this = %p) :\n", EV_NS(ev_Indent(indent)), this);
    fprintf (fout,"%sGlobalExecMode = %s, ActiveVSegmentIndex = %d\n", EV_NS(ev_Indent(indent + 1)), EV_NS(EVP_ExecutionModeName(GlobalExecMode)), ActiveVSegmentIndex);
    for (int ii = 0; ii < ev_MaxSegment; ii++) {
	if (VSegmentIdArray[ii] != -1) {
	    fprintf (fout,"%sVSegmentIdArray[%2d] = %d, VSegmentExecModeArray[%d] = %s\n", EV_NS(ev_Indent(indent + 2)), ii, VSegmentIdArray[ii], ii, EV_NS(EVP_ExecutionModeName (VSegmentExecModeArray[ii])));
	}
    }
}

/* ***************************************************************************** */
/*                            Class PWT_ExecutionContext                         */
/* ***************************************************************************** */

int PWT_ExecutionContext::
Push (EVP_ExecutionMode value)
{
    ((ev_SegmentExecModes &)((*this)[Top++])) = ev_SegmentExecModes (value);
    return Top;
}

/* ***************************************************************************** */
/* ***************************************************************************** */

EVP_ExecutionMode PWT_ExecutionContext::
Pop ()
{
    EVP_ExecutionMode ret_exec_mode = EVP_END_EXECUTE_MODE;
    if (Top > 0) {
	ret_exec_mode = ((ev_SegmentExecModes &)((*this)[--Top])).GetGlobalExecMode ();
    }
    return (ret_exec_mode);
}

/* ***************************************************************************** */

EVP_ExecutionMode PWT_ExecutionContext::
Peep () const
{
    EVP_ExecutionMode ret_exec_mode = EVP_END_EXECUTE_MODE;
    if (Top > 0) {
	PWT_ExecutionContext *non_const_this = (PWT_ExecutionContext *) this;
	// Peep() is suppose to return Global ExecMode
	ret_exec_mode = ((const ev_SegmentExecModes &)((*non_const_this)[Top - 1])).GetGlobalExecMode ();
    }
    return (ret_exec_mode);
}

/* ***************************************************************************** */

EVP_ExecutionMode PWT_ExecutionContext::
PeepActive () const
{
    EVP_ExecutionMode ret_exec_mode = EVP_END_EXECUTE_MODE;
    if (Top > 0) {
	PWT_ExecutionContext *non_const_this = (PWT_ExecutionContext *) this;
	// Peep() is suppose to return Global ExecMode
	ret_exec_mode = ((const ev_SegmentExecModes &)((*non_const_this)[Top - 1])).GetActiveExecMode ();
    }
    return (ret_exec_mode);
}

/* ***************************************************************************** */

/* ***************************************************************************** */

boolean PWT_ExecutionContext::
SetVSegmentActive (int32 VSegmentId)
{
    boolean return_status = FALSE;
    if (Top > 0) {
	return_status = ((ev_SegmentExecModes &)((*this)[Top - 1])).SetVSegmentActive (VSegmentId);
    }
    return (return_status);
}


/* ***************************************************************************** */

const ev_SegmentExecModes &PWT_ExecutionContext::
GetSegmentExecModes () const
{
    PWT_ExecutionContext *non_const_this = (PWT_ExecutionContext *) this;
    return ((Top == 0) ? (EV_TestProg::InvalidSegmentExecModes) : (const ev_SegmentExecModes &)((*non_const_this)[Top - 1]));
}

/* ***************************************************************************** */

/* ***************************************************************************** */

void EV_TestProg::
SetActiveSection (int sec)
{
    if ((sec >= 0) && (sec < ev_MaxSegment)) {
	ActiveSection = sec;
    }
    else {
	ActiveSection = 0;
    }
}

/* ***************************************************************************** */

int EV_TestProg::
GetActiveSection () const
{
    return (ActiveSection);
}

/* ***************************************************************************** */

void EV_TestProg::
SetActivePhase(int phase)
{
  ActivePhase = phase;
}

/* ***************************************************************************** */

/* ***************************************************************************** */

UNO_WaveformFormat *EV_TestProg::
GetWaveformFormatObject (int format_id)
{
    UNO_WaveformFormat *return_value = NULL;
    if (format_id >= 0) {
        int num_fs = WFFormatSetArray.LargestDefined () + 1;
        for (int ii = 0; ii < num_fs; ii++) {
            UNO_FormatSet *FmtSetPtr = WFFormatSetArray[ii].dref();
            if (FmtSetPtr != NULL) {
                UNO_WaveformFormat *WaveformFmt = FmtSetPtr -> GetFormatById (format_id);
                if (WaveformFmt != NULL) {
                    return_value = WaveformFmt;
                    break; // out of for loop
                }
            }
        }
    }

    return (return_value);
}


/* ***************************************************************************** */

UNO_FormatSet *EV_TestProg::
GetFormatSetObject (const char *format_set_name)
{
    UNO_FormatSet *return_value = NULL;
    if ((format_set_name != NULL) && (format_set_name[0] != '\0')) {
        int num_fs = WFFormatSetArray.LargestDefined () + 1;
        for (int ii = 0; ii < num_fs; ii++) {
            UNO_FormatSet *FmtSetPtr = WFFormatSetArray[ii].dref();
            if (FmtSetPtr != NULL) {
                const char *FmtSetName = FmtSetPtr -> GetName ();
                if ((FmtSetName != NULL) && (strcmp (FmtSetName, format_set_name) == 0)) {
                    return_value = FmtSetPtr;
                    break; // out of for loop
                }
            }
        }
    }

    return (return_value);
}


/* ***************************************************************************** */

UNO_WaveformFormat *EV_TestProg::
GetWaveformFormatObject (const char *format_set_name, const char *format_name)
{
    UNO_WaveformFormat *return_value = 0;
    UNO_FormatSet* formatSet = GetFormatSetObject(format_set_name);
    if(formatSet != 0)
    {
        return_value = formatSet->GetFormat(format_name);
    }

    return (return_value);
}


/* ***************************************************************************** */

int EV_TestProg::
RegisterFormatSetObject (UNO_FormatSet* fmtSetPtr)
{
    int return_value = -1;
    if (fmtSetPtr != NULL) {
	bool found = false;
        int num_wfformatsets = WFFormatSetArray.LargestDefined () + 1;
        for (return_value = 0; return_value < num_wfformatsets; return_value++) {
            if (WFFormatSetArray[return_value].dref () == fmtSetPtr) {
		found = true;
		break;
	    }
	}
	if (found == false) {
            WFFormatSetArray[return_value] = *fmtSetPtr;
	}
    }
    return (return_value);
}

/* ***************************************************************************** */

void EV_TestProg::
UnregisterFormatSetObject (UNO_FormatSet* fmtSetPtr)
{
    if (fmtSetPtr != NULL) {
        int num_formatsets = WFFormatSetArray.LargestDefined () + 1;
        for (int ii = 0; ii < num_formatsets; ii++) {
            const UNO_FormatSet *WFFmtSetPtr = WFFormatSetArray[ii].dref ();
            if (WFFmtSetPtr == fmtSetPtr) {
                // Simply delete the index, Do not delete the object.
                // It is the callers responsibility to delete the object (if needed).
                // Note: Unregister is also called from the UNO_FormatSet::~UNO_FormatSet ()
                WFFormatSetArray.Squeeze (ii);
                break; // out of for loop
            }
        }
    } // if (fmtSetPtr != NULL)
}


/* ***************************************************************************** */

int EV_TestProg::
GetNumWaveformFormats (const char *format_set_name, evWaveformFormatType format_type, VIntArray &ids)
{
    int return_value = 0;
    
    UNO_FormatSet* formatSet = GetFormatSetObject(format_set_name);
    if(formatSet != 0)
    {
        return_value = formatSet->GetNumFormats (format_type, ids);
    }
    
    return return_value;
}

/* ***************************************************************************** */

void EV_TestProg::
DeleteAllWaveformFormats (void)
{
    int num_wfformatsets = WFFormatSetArray.LargestDefined () + 1;
    for (int ii = 0; ii < num_wfformatsets; ii++) {
        UNO_FormatSet *FmtSetPtr = WFFormatSetArray[ii].dref ();
        delete FmtSetPtr;
    }
}

/* ***************************************************************************** */

void EV_TestProg::
ResetPWTExecContext ()
{
    for (int sec = 0; sec < ev_MaxSegment; sec++) {
	int top = ExecCxt[sec].GetTop ();
	for (int ii = top; ii > 1; ii--) {
	    ExecCxt[sec].Pop ();
	} // for (int ii = top; ...)
	LastContextSetByPSeq[sec] = -1;
    } // for (int sec = 0; ...)
} // EV_TestProg::ResetPWTExecContext ()

/* ***************************************************************************** */
int EV_TestProg::
SetExecutionContext (EVP_ExecutionMode execmode)
{
    int active_section = GetActiveSection ();
    return (ExecCxt[active_section].Push (execmode));
}

/* ***************************************************************************** */

EVP_ExecutionMode EV_TestProg::
UnSetExecutionContext ()
{
    int active_section = GetActiveSection ();
    return (ExecCxt[active_section].Pop ());
}

/* ***************************************************************************** */

boolean EV_TestProg::
SetVSegmentActive (int32 VSegmentId)
{
    int active_section = GetActiveSection ();
    return (ExecCxt[active_section].SetVSegmentActive (VSegmentId));
}

/* ***************************************************************************** */

EVP_ExecutionMode EV_TestProg::
GetExecutionContext ()
{
    int active_section = GetActiveSection ();
    return ExecCxt[active_section].Peep ();
}

/* ***************************************************************************** */

EVP_ExecutionMode EV_TestProg::
GetActiveExecutionContext ()
{
    int active_section = GetActiveSection ();
    return (ExecCxt[active_section].PeepActive ());
}

/* ***************************************************************************** */

const ev_SegmentExecModes& EV_TestProg::
GetSegmentExecModes () const
{
    int active_section = GetActiveSection ();
    return (ExecCxt[active_section].GetSegmentExecModes ());
}

//------------------------------------------------------------------------------
void EV_TestProg::addUtso( const char* the_fullname )
{
   if( !the_fullname || !the_fullname[0] ) return;
   my_unittest.addUtso( the_fullname );
}

bool EV_TestProg::containsUtso() 
{
    return my_unittest.containsUtso();
}

//------------------------------------------------------------------------------
bool EV_TestProg::runUnitTest( BaseSymbol* the_symbol )
{
   return my_unittest.runUnitTest( the_symbol );
}

int EV_TestProg::
GetAttenuatorOnFlag(int channel)
{
    if(channel < MAX_TESTER_PINS)
	return IsAttenuatorOn[channel];
    else
	return 0;
}

// ***************************************************************************** 

// use from the bit 31 down to 0 to avoid conflict with enVision modes
static const int EVG_ModeStart = 31;

 static struct {
    int BitEnum;			// enum value this control represents
    const char *Name;			// name as it will appear in the FlowTool
    const char *DefaultToken;		// name of token for default value in config file
    const char *ForceToken;		// name of force control in config file (or NULL for default only)
    bool DefaultVal;			// default state of control if token is not found in config file
} EVG_ModeDefs[] = {
      { EVG_ModeStart - EVG_VerifyBin,                  // BitEnum
 	"Control Verify Bin",                           // Name
  	"verify_bin",                                   // DefaultToken
  	"force_verify_bin",                             // ForceToken
	false },					// DefaultVal
       { EVG_ModeStart - EVG_NoWaferIncrement,          // BitEnum
        "Disable Wafer Increment",                      // Name
        "disable_wafer_increment",                      // DefaultToken
        "force_disable_wafer_increment",                // ForceToken
        false },
};

const char *EV_TestProg::GetModeCtrlValue(const char *token, bool &force)
{
    force = false;
    bool ret = false;
    for (int idx = 0; idx < EV_DIM(EVG_ModeDefs); ++idx) {
        if (strcmp(token, EVG_ModeDefs[idx].DefaultToken) == 0) {
            ret = GetModeControlValue(idx);
            force = GetModeControlForce(idx);
            break;
        }
    }

    return (ret ? "true" : "false");
}

const char *utl_get_mode_token(int index)
{
    if ((index >= 0) && (index < EV_DIM(EVG_ModeDefs)))
	return EVG_ModeDefs[index].DefaultToken;
    return "";
}

int utl_find_mode_token_index(const char *token)
{
    if (token != NULL) {
        for (int idx = 0; idx < EV_DIM(EVG_ModeDefs); ++idx)
            if (strcmp(token, EVG_ModeDefs[idx].DefaultToken) == 0) 
                return idx;
    }
    return -1;
}

bool EV_TestProg::SetModeCtrlValue(const char *token, bool value)
{
    for (int idx = 0; idx < EV_DIM(EVG_ModeDefs); ++idx) {
        if (strcmp(token, EVG_ModeDefs[idx].DefaultToken) == 0) {
            if (GetModeControlValue(idx) != value) {
                SetModeControl(idx, value);
                return true;
            }
            break;
        }
    }
    return false;
}

int EV_TestProg::
GetNumberModeControls() const
{
   return EV_DIM(EVG_ModeDefs);
}

const char *EV_TestProg::
GetModeControlName(int index) const
{
    if ((index >= 0) && (index < EV_DIM(EVG_ModeDefs)))
	return EVG_ModeDefs[index].Name;
    return "";
}

bool EV_TestProg::
GetModeControlValue(int index) const
{
    if ((index >= 0) && (index < EV_DIM(EVG_ModeDefs)))
	return (ModeControlFlags & (1 << EVG_ModeDefs[index].BitEnum)) ? true : false;
    return false;
}

bool EV_TestProg::
GetModeControlForce(int index) const
{
    if ((index >= 0) && (index < EV_DIM(EVG_ModeDefs)))
	return (ModeControlForceFlags & (1 << EVG_ModeDefs[index].BitEnum)) ? true : false;
    return false;
}

void EV_TestProg::
SetModeControl(int index, bool state)
{
   if ((index >= 0) && (index < EV_DIM(EVG_ModeDefs))) {
	int cont = EVG_ModeDefs[index].BitEnum;
	if ((ModeControlForceFlags & (1 << cont)) == 0) {
            if (state)
                ModeControlFlags |= (1 << cont);
            else
                ModeControlFlags &= ~(1 << cont);
        }
    }
}

void EV_TestProg::
ModifyModeControls(unsigned32 defs, unsigned32 force, unsigned32 mask)
{
    if (mask != 0) {
	for (int ii = 0; ii < 32; ii++) {
	    if (mask & (1 << ii)) {
		if (defs & (1 << ii))
                    ModeControlFlags |= (1 << ii);
            	else
                    ModeControlFlags &= ~(1 << ii);
		if (force & (1 << ii))
                    ModeControlForceFlags |= (1 << ii);
            	else
                    ModeControlForceFlags &= ~(1 << ii);
	    }
	}
    }
    if ((getUserMode() == EVX_ENGINEERING_MODE) && (tr_sw_test_program != 1) && (!LtxUnitTestProgram)) {
        for (int ii = 0; ii < EV_DIM(EVG_ModeDefs); ii++) {
            if ((mask & (1 << EVG_ModeDefs[ii].BitEnum)) == 0) {    // mode not in .una
                char buff[8192];
                sprintf(buff, "New mode \"%s\" added to test program with value set to \"%s\" and force set to \"%s\".\nThis mode setting will be saved into the test program if test program is saved.", EVG_ModeDefs[ii].DefaultToken, 
                        (GetModeControlValue(ii) ? "true" : "false"), (GetModeControlForce(ii) ? "true" : "false"));
                tr_error_handler(ERR_ADVISORY, EV_OBJLOAD, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff);
            }
        }
    }
}

bool EV_TestProg::
GetModeControlFlags(unsigned32 &defs, unsigned32 &force, unsigned32 &mask)
{
    mask = 0;
    for (int ii = 0; ii < EV_DIM(EVG_ModeDefs); ii++)
 	mask |= (1 << EVG_ModeDefs[ii].BitEnum);
    defs = ModeControlFlags & mask;
    force = ModeControlForceFlags & mask;
    return mask != 0;
}

// ***************************************************************************** 

static struct {
    int BitEnum;			// enum value this control represents
    const char *Name;			// name appearing in the FlowTool, if NULL is will be a hidden control
    const char *DefaultToken;		// name of token for default value in config file
    bool DefaultVal;			// default state of control if token is not found in config file
} EVG_UserDefs[] = {
    {
	EVG_DisableSingleCPUCheck,                             // BitEnum
	"Disable Single CPU Error Check",                      // Name
        "disable_single_cpu_check",                            // DefaultToken
         true,                                                 // DefaultValue
    },
    {
        EVG_DPIN96EnablePFonTP1,                              // BitEnum
        "DPin96 Enable PF on TP1",                            // Name
        "dpin96_enable_pf_on_tp1",                            // DefaultToken
        false                                                 // DefaultValue
    },
    {
        EVG_EnableVi1xVis16PrepareWaveformForce0Fix,          // BitEnum
        "Enable VI1x VIS16 PrepareWaveform Force 0 Fix",      // Name
        "enable_vi1x_vis16_prepare_waveform_force_0_fix",     // DefaultToken
        false                                                 // DefaultValue
    },
    {
        EVG_DisableLotStartTimeFix,                           // BitEnum
        "Disable Lot Start Time Fix",                         // Name
        "disable_lot_start_time_fix",                         // DefaultToken
        false                                                 // DefaultValue
    },
    {
        EVG_DisableHdviMeasureIRangeFix,                      // BitEnum
        "Disable HDVI MeasureIRange Fix",                     // Name
        "disable_hdvi_measure_irange_fix",                    // DefaultToken
        false                                                 // DefaultValue
    },
    {
        EVG_DisablePhasedFixtureCalibration,                  // BitEnum
        "Disable Phased Fixture Calibration",                 // Name
        "disable_phased_fixture_calibration",                 // DefaultToken
        false                                                 // DefaultValue
    },
};

int EV_TestProg::
GetNumberUserControls() const
{
    return EV_DIM(EVG_UserDefs);
}

const char *EV_TestProg::
GetUserControlName(int index) const
{
    if ((index >= 0) && (index < EV_DIM(EVG_UserDefs)))
	return EVG_UserDefs[index].Name;
    return "";
}

bool EV_TestProg::
GetUserControlValue(int index) const
{
    if ((index >= 0) && (index < EV_DIM(EVG_UserDefs)))
	return (UserControlFlags & ((int64)1 << EVG_UserDefs[index].BitEnum)) ? true : false;
    return false;
}

void EV_TestProg::
SetUserControlValue(EVG_UserControls cont, bool state)
{
    if ((cont < 0) || (cont >= 64))
    {
        return;
    }


    if (state)
    {
       UserControlFlags |= ((int64)1 << cont);
    }
    else
    {
       UserControlFlags &= ~((int64)1 << cont);
    }
}

//
// This gets called from the subflow. If the program level verify bin mode flag is on and
// the current sub flow does not override the setting, then verify bin mode is in effect
void EV_TestProg::
PushVerifyBinMode (bool verify_bin)
{
    bool verify_bin_mode = GetModeControlValue(EVG_VerifyBin) && verify_bin;
    VerifyBinModeSubFlowStack.Push((verify_bin_mode == true) ? 1 : 0);
}

void EV_TestProg::
PopVerifyBinMode()
{
    VerifyBinModeSubFlowStack.Pop();
}

bool EV_TestProg::
GetVerifyBinMode()
{
    if (VerifyBinModeSubFlowStack.Empty())
        return GetModeControlValue(EVG_VerifyBin);
    else
        return VerifyBinModeSubFlowStack.Top();
}

void EV_TestProg::SetShowTagName(boolean show) 
{
    showTagName = show; 
    showTagNameUpdated = TRUE; 
    // Query all UTest
    int num_entries = TR_GetNumOfNames(EV_UTEST, NULL, NULL, TRUE);
    BaseSymbol** objects = new BaseSymbol*[ num_entries ];
    memset( objects, 0, sizeof( BaseSymbol* ) * num_entries );
    int numObjects = EV_GetObjectPtrList(objects, num_entries, EV_UTEST, NULL, TRUE);
    int idx;
    for (idx = 0; idx < numObjects; idx++) {
      UTL_UTest *utest = (UTL_UTest *)objects[idx];
      if (utest && utest->IsLoaded()) 
         utest->SetShowTagName(show);
    }
    delete []objects;
    // Query all FunctionCall
    num_entries = TR_GetNumOfNames(EV_FUNCTION_CALL, NULL, NULL, TRUE);
    objects = new BaseSymbol*[ num_entries ];
    memset( objects, 0, sizeof( BaseSymbol* ) * num_entries );
    numObjects = EV_GetObjectPtrList(objects, num_entries, EV_FUNCTION_CALL, NULL, TRUE);
    for (idx = 0; idx < numObjects; idx++) {
       UTL_FunctionCall *funcCall = (UTL_FunctionCall *)objects[idx];
       if (funcCall && funcCall->IsLoaded()) 
          funcCall->SetShowTagName(show);
    }
    delete []objects;
}



// ***************************************************************************** 

static bool GetFlag(CfgProfile &cfg, const char *token, bool def)
{
    if (cfg.IsOpen() && (token != NULL))
	return cfg.GetBool(token, def ? TRUE : FALSE);
    return def;
}

static const char *CFG_SITE_FILE_NAME = "/opt/ltx/site/options.cfg";
static const char *MODE_SECTION_NAME = "mode_controls";
static const char *USER_SECTION_NAME = "user_controls";
static const char *CFG_LOCAL_FILE_NAME = "local_options.cfg";

void EV_TestProg::
ParseAllControls()
{
    // tasatrya, SPR151526
    ConfigSectionsArr.Zap();
    int iSectionsNdx = 0;
    int iConfigVarNdx = 0;
    ConfigVarsSections* pCVS = NULL;
    // force mode_controls into the first position
    {
        ConfigVarsSectionsPtr pConfigVarsSectionsPtr = new (BASE_SHARED_SHMINFO)ConfigVarsSections;
        ConfigSectionsArr[iSectionsNdx] = pConfigVarsSectionsPtr;
        pCVS = ConfigSectionsArr[iSectionsNdx].dref();
        pCVS->SectionNameShM.SetString(MODE_SECTION_NAME, BASE_SHARED_SHMINFO);
        pCVS->SectionHeaderShM.SetString(MODE_SECTION_NAME, BASE_SHARED_SHMINFO);
        int nmode_vars = GetNumberModeControls();
        for (int ii = 0; ii < nmode_vars; ++ii)
        {
            ConfigVariablePtr pConfigVariable = new (BASE_SHARED_SHMINFO)ConfigVariable;
            pCVS->ConfigVarsVec[ii] = pConfigVariable;
            ConfigVariable *pCVV = pCVS->ConfigVarsVec[ii].dref();
            pCVV->bLocal.malloc(sizeof(int), BASE_SHARED_SHMINFO);
            int* iLoc = pCVV->bLocal.dref();
            iLoc[0] = 0;
            const char *mode_name = GetModeControlName(ii);
            if (mode_name != NULL)
                pCVV->ConfigName.SetString(mode_name, BASE_SHARED_SHMINFO);
            const char *token_name = utl_get_mode_token(ii);
            if (token_name != NULL)
                pCVV->DefaultToken.SetString(token_name, BASE_SHARED_SHMINFO);
        }
        ++iSectionsNdx;
    }
    for (int l = 0; l < 2; ++l)
    {
        CfgProfile cfg;
        cfg.Verbose(false);
        char buff[4096];
        if (l == 0)
        {
            string path = CfgProfile::getConfigFilePath();
            sprintf(buff, "%s", path.c_str());
        }
        else
        {
            // read local_options.cfg
            const char *aio_path = GetAioDefaultPath();
            if (aio_path != NULL)
                sprintf(buff, "%s/%s", aio_path, CFG_LOCAL_FILE_NAME);
            else
                sprintf(buff, "./%s", CFG_LOCAL_FILE_NAME);
        }
        cfg.Open(buff);
        bool cfg_open = cfg.IsOpen();
        if (!cfg_open)
        {
            continue;
        }

        pCVS = NULL;
        while (true)
        {
            std::string SectionNameBuf;
            std::string strVarName;
            std::string strVar;
            int _type = CONFIG_VARIABLE_TYPE_NO_TYPE;
            int iVarValue;
            bool bVarValue; 
            bool bForce; 
            std::string strVarVal;
            std::string SectionHd;
            if (!cfg.FindVariable(SectionNameBuf, SectionHd, strVarName, strVar, _type, iVarValue, bVarValue, strVarVal, bForce))
            {
                break;
            }

            if (!SectionNameBuf.empty())
            {
                // mode_controls are not supported in local_options.cfg
                if (l == 1 && SectionNameBuf == "mode_controls")
                    continue;

                int iSec = SectionExists(SectionNameBuf.c_str());
                if (iSec == -1)
                {
                    // the section SectionNameBuf does not exist so create a new section and add it to ConfigSectionsArr array
                    ConfigVarsSectionsPtr pConfigVarsSectionsPtr = new (BASE_SHARED_SHMINFO)ConfigVarsSections;

                    ConfigSectionsArr[iSectionsNdx] = pConfigVarsSectionsPtr;
                    pCVS = ConfigSectionsArr[iSectionsNdx].dref();
                    if (!pCVS)
                    {
                        break;
                    }
                    pCVS->SectionNameShM.SetString(SectionNameBuf.c_str(), BASE_SHARED_SHMINFO);
                    pCVS->SectionHeaderShM.SetString(SectionHd.c_str(), BASE_SHARED_SHMINFO);

                    ++iSectionsNdx;
                    iConfigVarNdx = 0;
                }
                else
                {
                    // the section SectionNameBuf already exists so get the appropriate section from the ConfigSectionsArr array
                    pCVS = ConfigSectionsArr[iSec].dref();
                    if (!pCVS)
                    {
                        break;
                    }
                }
            }
            if (iSectionsNdx == 0 || !pCVS)
            {
                break;
            }
            int iVar = VariableExists(pCVS->SectionNameShM.GetString(), strVar.c_str());
            ConfigVariable* pCVV;
            if (iVar == -1)
            {
                // the variable strVar does not exists so create a new ConfigVariable and add it to ConfigVarsVec array
                iConfigVarNdx = pCVS->ConfigVarsVec.LargestDefined() + 1;
                ConfigVariablePtr pConfigVariable = new (BASE_SHARED_SHMINFO)ConfigVariable;
                pCVS->ConfigVarsVec[iConfigVarNdx] = pConfigVariable;
                pCVV = pCVS->ConfigVarsVec[iConfigVarNdx].dref();
                pCVV->bLocal.malloc(sizeof(int), BASE_SHARED_SHMINFO);
                int* iLoc = pCVV->bLocal.dref();
                if (l == 1)
                    iLoc[0] = 1;    //local_options.cfg
                else
                    iLoc[0] = 0;
            }
            else
            {
                // the variable strVar already exists so get the appropriate ConfigVariable from the ConfigVarsVec array
                // in this case the value, type, name of the existing variable will be rewritten
                pCVV = pCVS->ConfigVarsVec[iVar].dref();
            }
            if (!pCVV)
            {
                break;
            }
            if (strVarName[0] != '\0')
            {
                pCVV->ConfigName.SetString(strVarName.c_str(), BASE_SHARED_SHMINFO);
            }
            if (strVar[0] != '\0')
            {
                pCVV->DefaultToken.SetString(strVar.c_str(), BASE_SHARED_SHMINFO);
            }
            pCVV->type.malloc(sizeof(int), BASE_SHARED_SHMINFO);
            int* tp = pCVV->type.dref();
            tp[0] = _type;
            if (tp[0] == CONFIG_VARIABLE_TYPE_STRING)
            {
                pCVV->charValue.SetString(strVarVal.c_str(), BASE_SHARED_SHMINFO);
            }
            else if (tp[0] == CONFIG_VARIABLE_TYPE_INT)
            {
                pCVV->iValue.malloc(sizeof(int), BASE_SHARED_SHMINFO);
                int* iVal = pCVV->iValue.dref();
                iVal[0] = iVarValue;
            }
            else if (tp[0] == CONFIG_VARIABLE_TYPE_BOOL)
            {
                pCVV->bValue.malloc(sizeof(int), BASE_SHARED_SHMINFO);
                int* iVal = pCVV->bValue.dref();
                iVal[0] = (bVarValue == true ? 1 : 0);
            }
            else if (tp[0] == CONFIG_VARIABLE_TYPE_BOOL_FORCE)
            {
                pCVV->ForceToken.malloc(sizeof(int), BASE_SHARED_SHMINFO);
                int* iFor = pCVV->ForceToken.dref();
                iFor[0] = (bForce == true ? 1 : 0);
            }
            ++iConfigVarNdx;
        }
        cfg.Close();
    }


    CfgProfile cfg1;

    cfg1.Verbose(false);
    cfg1.Open(CFG_SITE_FILE_NAME);
    bool cfg_open1 = cfg1.IsOpen();
    if (cfg_open1)
        cfg1.SetSection(MODE_SECTION_NAME);
    // parse mode controls
    int ii = 0;
    for (ii = 0; ii < EV_DIM(EVG_ModeDefs); ii++) {
	tr_assert(EVG_ModeDefs[ii].BitEnum < 32);
	bool flag = GetFlag (cfg1, EVG_ModeDefs[ii].DefaultToken, EVG_ModeDefs[ii].DefaultVal);
	bool force = GetFlag (cfg1, EVG_ModeDefs[ii].ForceToken, false);
	if (flag)
	    ModeControlFlags |= (1 << EVG_ModeDefs[ii].BitEnum);
	else
	    ModeControlFlags &= ~(1 << EVG_ModeDefs[ii].BitEnum);
	if (force)
	    ModeControlForceFlags |= (1 << EVG_ModeDefs[ii].BitEnum);
	else
	    ModeControlForceFlags &= ~(1 << EVG_ModeDefs[ii].BitEnum);
    }
  					// parse user controls

					// see if there is a local version
    CfgProfile lcfg;
    lcfg.Verbose(false);
    const char *aio_path = GetAioDefaultPath();
    char buff[4096];
    if (aio_path != NULL)
	sprintf(buff, "%s/%s", aio_path, CFG_LOCAL_FILE_NAME);
    else
	sprintf(buff, "./%s", CFG_LOCAL_FILE_NAME);
    lcfg.Open(buff);
    int64 local_mask = 0;
    if (lcfg.IsOpen()) {		// if there is, use them over the site file version
	lcfg.SetSection(USER_SECTION_NAME);
	for (ii = 0; ii < EV_DIM(EVG_UserDefs); ii++) {
	    tr_assert(EVG_UserDefs[ii].BitEnum < 64);
	    if (lcfg.GetStr(EVG_UserDefs[ii].DefaultToken, NULL) != NULL) {
		bool flag = lcfg.GetBool(EVG_UserDefs[ii].DefaultToken, EVG_UserDefs[ii].DefaultVal);
		if (flag)
		    UserControlFlags |= ((int64)1 << EVG_UserDefs[ii].BitEnum);
		else
		    UserControlFlags &= ~((int64)1 << EVG_UserDefs[ii].BitEnum);
		local_mask |= ((int64)1 << EVG_UserDefs[ii].BitEnum);
	    }
	}
    }
					// process any remaining control bits from site file
    if (cfg_open1)
        cfg1.SetSection(USER_SECTION_NAME);
    for (ii = 0; ii < EV_DIM(EVG_UserDefs); ii++) {
	if ((local_mask & ((int64)1 << EVG_UserDefs[ii].BitEnum)) == 0) {
	    tr_assert(EVG_UserDefs[ii].BitEnum < 64);
	    bool flag = GetFlag (cfg1, EVG_UserDefs[ii].DefaultToken, EVG_UserDefs[ii].DefaultVal);
	    if (flag)
	    	UserControlFlags |= ((int64)1 << EVG_UserDefs[ii].BitEnum);
	    else
	    	UserControlFlags &= ~((int64)1 << EVG_UserDefs[ii].BitEnum);
	}
    }
    // EVG_DisableSingleCPUCheck should default to true and not come from the config file
    UserControlFlags |= ((int64)1 << EVG_UserDefs[EVG_DisableSingleCPUCheck].BitEnum);
}

// ***************************************************************************** 

EV_DIAG_PROG_MODE EV_TestProg::
IsDiagProg () const
{ 
    return DiagProg; 
}

void EV_TestProg::
SetDiagProg (EV_DIAG_PROG_MODE diag_prog) 
{
    DiagProg = diag_prog;
    if (diag_prog > EV_DEVICE_PROG) {					// diag program, reset the effect of options.cfg
    	for (int ii = 0; ii < EV_DIM(EVG_UserDefs); ii++) {
	    if (EVG_UserDefs[ii].DefaultVal)
		UserControlFlags |= ((int64)1 << EVG_UserDefs[ii].BitEnum);
	    else
	    	UserControlFlags &= ~((int64)1 << EVG_UserDefs[ii].BitEnum);
	}
    }
    if (IsUDSProgram())
        tr_sp->IsUDSProgram(true);
}

/* ***************************************************************************** */
void EV_TestProg::SetWatermarkFile( const char* filePath )
{
   tr_check_shm_sem_c tp_check( __FILE__,__LINE__ );
   if( filePath && filePath[0] )
      WatermarkFilepath.strcpy( filePath, BASE_SHARED_SHMINFO );
}
const std::string EV_TestProg::GetWatermarkFile( void ) const
{
   tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
   return WatermarkFilepath.GetStdString();
}

void EV_TestProg::SetDebugLogEnable(bool isEnabled)
{
    debugLogEnabled = isEnabled;
    Notify(EV_INTERTOOL, EV_TP_NT_DEBUG_LOG);
}

bool EV_TestProg::GetDebugLogEnable() const
{
    return debugLogEnabled;
}

bool EV_TestProg::GetBlockBreakpointIsStopped() const
{
    return BlockBreakpointIsStopped;
}

void EV_TestProg::ClearAllBreakpoints()
{
    {
        int          num_entries = TR_GetNumOfNames(EV_UTEST, NULL, NULL, TRUE);
        BaseSymbol** objects     = new BaseSymbol*[num_entries];
        memset(objects, 0, sizeof(BaseSymbol*) * num_entries);
        int numObjects = EV_GetObjectPtrList(objects, num_entries, EV_UTEST, NULL, TRUE);
        int idx;
        for (idx = 0; idx < numObjects; idx++)
        {
            UTL_UTest* utest = static_cast<UTL_UTest*>(objects[idx]);
            if (!utest)
                continue;

            utest->DisableAllSureTestBreakpoints();
        }
        delete[] objects;
    }
    // Clear legacy breakpoints.  Sends notification
    EV_CURTP->GetBreakpointCore()->DeselectAll();
}

bool EV_TestProg::GetBlockBreakpointContext(int& section, UUT_Block*& block, int& index)
{
    if (BlockBreakpointIsStopped)
    {
        section = BlockBreakpointSection;
        block = BlockBreakpointBlock.dref();
        index = BlockBreakpointRowIndex;
    }
    return BlockBreakpointIsStopped;
}

void EV_TestProg::SetBlockBreakpointContext(int section, UUT_Block* block, int index)
{
    if (!BlockBreakpointIsStopped)
    {
        BlockBreakpointSection = section;
        BlockBreakpointBlock = block;
        BlockBreakpointRowIndex = index;
        BlockBreakpointIsStopped = true;
    }
    else
    {
        UTL_ReportError(UTL_ERR_INTERNAL, "SetBlockBreakpointContext when a breakpoint context was already set.");
    }
}

void EV_TestProg::ClearBlockBreakpointContext()
{
    if (BlockBreakpointIsStopped)
        BlockBreakpointIsStopped = false;
    else
        UTL_ReportError(UTL_ERR_INTERNAL, "ClearBlockBreakpointContext when no breakpoint context was set.");
}

void EV_TestProg::IncrementOutputRefDisplayStringsTransactionCount()
{
    SharedMemory::lock shmLock;
    OutputRefDisplayStringsTransactionCount.Increment();
}

void EV_TestProg::UpdateOutputRefDisplayStrings()
{
    SharedMemory::lock shmLock;
    if (OutputRefDisplayStringsTransactionCount != OutputRefDisplayStringsFollower)
    {
#if defined (PHASE_EXEC_LIB)
        JamDisplayStringsToOutputRefs();
        // Tell tools to update, note this only happens if transaction counter was dirty
        EV_CURTP -> GlobalUpdate (EV_GLOBAL_REFRESH);
        OutputRefDisplayStringsFollower = OutputRefDisplayStringsTransactionCount;
#else
        {
            // EV_Command will reenter this function in utlrt. 
            // Unlock the semaphore so that it can do the job.
            SharedMemory::reverse_lock reverseShmMutex;
            EV_Command(STUFF_OUTPUTREF_STRINGS);
        }
#endif
    }
}

UTL_UDSGlobalOptions *EV_TestProg::GetUDSGlobalOptions()
{
    if (UDSGlobalOptions.dref() == NULL) 
       UDSGlobalOptions = new (BASE_SHARED_SHMINFO)UTL_UDSGlobalOptions();

    return UDSGlobalOptions.dref();
}



UTL_UDSGlobalTaskList *EV_TestProg::GetUDSGlobalTaskList()
{
    if (UDSGlobalTaskList.dref() == NULL) 
       UDSGlobalTaskList = new (BASE_SHARED_SHMINFO)UTL_UDSGlobalTaskList();

    return UDSGlobalTaskList.dref();
}

UTL_FocusFrequencies *EV_TestProg::GetFocusFrequencyObject()
{
    if (FocusFrequencyObj.dref() == NULL)
       FocusFrequencyObj = new (BASE_SHARED_SHMINFO)UTL_FocusFrequencies();

    return FocusFrequencyObj.dref();
}

UTL_RFDSPRecordList *EV_TestProg::GetRFDSPRecordListObject()
{
    if (RFDSPRecordListObj.dref() == NULL)
       RFDSPRecordListObj = new (BASE_SHARED_SHMINFO)UTL_RFDSPRecordList();

    return RFDSPRecordListObj.dref();
}

UTL_UTestBlockClipboard *EV_TestProg::GetUTestBlockClipboard()
{
    if (UTestBlockClipboard.dref() == NULL) 
        UTestBlockClipboard = new (BASE_SHARED_SHMINFO)UTL_UTestBlockClipboard();

    return UTestBlockClipboard.dref();
}



UTL_SerMapClipboard *EV_TestProg::GetSerMapClipboard()
{
    if (SerMapClipboard.dref() == NULL) 
        SerMapClipboard = new (BASE_SHARED_SHMINFO)UTL_SerMapClipboard();

    return SerMapClipboard.dref();
}

UTL_PlotDefaults *EV_TestProg::GetPlotDefaults()
{
    if (PlotDefaults.dref() == NULL) 
        PlotDefaults = new (BASE_SHARED_SHMINFO)UTL_PlotDefaults();

    return PlotDefaults.dref();
}


/* ***************************************************************************** */
extern unsigned int utl_user_unit_scale_tc;
extern std::map<std::string, std::pair<UTL_UserDefinedUnit *, int> > utl_user_unit_cache;  // these are defined in /vobs/src/rtm/globals.cxx

static std::map<std::string, double> utl_eng_scales = { { "a", 1e-18 }, { "f", 1e-15 },  { "p", 1e-12 },  { "n", 1e-9 },  { "u", 1e-6 },  { "m", 1e-3 },  
                                                        { "k", 1e3 },  { "K", 1e3 },  { "M", 1e6 },  { "G", 1e9 },  { "T", 1e12 },  { "P", 1e15 }, { "E", 1e18 } };
    
void EV_TestProg::ResyncUserUnits() const
{
    if (utl_user_unit_scale_tc != user_unit_TC) {
        utl_user_unit_cache.clear();
        int nunits = GetNumUserDefinedUnits();
        if (nunits > 0) {
            for (int ii = 0; ii < nunits; ii++) {
                UTL_UserDefinedUnit *unit = userDefinedUnits[ii].dref();
                if ((unit != NULL) && (unit -> getUnitStr() != NULL) && (*(unit -> getUnitStr()) != '\0'))
                    utl_user_unit_cache[unit -> getUnitStr()] = std::pair<UTL_UserDefinedUnit *, int>(unit, ii);
            }
            for (auto it1 = utl_user_unit_cache.begin(); it1 != utl_user_unit_cache.end(); ++it1) {
                std::string first_char = it1 -> first;
                first_char.erase(1);
                auto it2 = utl_eng_scales.find(first_char);
                if (it2 != utl_eng_scales.end()) {    // means the unit starts with one of the engineering scale characters
                    std::string str = &(it1 -> first.c_str()[1]);
                    if (str.size() > 0) {
                        auto it3 = utl_user_unit_cache.find(str);
                        if ((it3 != utl_user_unit_cache.end()) && (it3 -> second.first != NULL) && (it1 -> second.first != NULL)) {   // potential base unit
                            double base_scale = it3 -> second.first -> getScale();
                            double scaled_base_l = base_scale * it2 -> second * 0.999;
                            double scaled_base_h = base_scale * it2 -> second * 1.001;
                            double my_scale = it1 -> second.first -> getScale();
                            if ((my_scale > scaled_base_l) && (my_scale < scaled_base_h)) {
                                it1 -> second.first -> _base = it3 -> second.second;
                            }
                        }
                    }
                }
            }
        }
        utl_user_unit_scale_tc = user_unit_TC;
    }
}

UTL_UserDefinedUnit *EV_TestProg::GetUserDefinedUnit(int index) const
{
    return (index >= 0 && index < GetNumUserDefinedUnits() ?
            userDefinedUnits[index].dref() : 0);
}

UTL_UserDefinedUnit *EV_TestProg::GetUserDefinedUnit(const char *str) const
{
    if (!str || str[0] == '\0')
        return 0;
    if (utl_user_unit_scale_tc != user_unit_TC)
        ResyncUserUnits();
    auto it1 = utl_user_unit_cache.find(str);
    if (it1 != utl_user_unit_cache.end())
        return it1 -> second.first;
    return 0;
}

const char *EV_TestProg::AddUserDefinedUnit(const char *str, double scale)
{
    // first & last characters should be alphabet
    if (!str || str[0] == '\0' || !(isalpha(str[0]) || (str[0] == '%')) || !isalpha(str[strlen(str) - 1]))
        return "Should start with alphabet character or percent sign and finish with an alphabet character";

    // check if composed of valid characters
    int len = strlen(str);
    for (int idx = 1; idx < len - 1; ++idx) {
        if (!ValidUserUnitChar(str[idx]))
            return "Valid characters are 'a'-'z', 'A'-'Z', '0'-'9', '/', '_', '%'";
    }

    // check if already defined in user units
    UTL_UserDefinedUnit *unit = GetUserDefinedUnit(str);
    if (unit != NULL) {
        if (unit -> getScale() == scale)
            return 0;      // only error if they are redefining a unit scale
        return "Existing user defined unit with different scale";
    }

    // increment user unit counter if systme defined units to reparse expressions
    if (isSystemDefinedUnit(str))
        ++userUnitCounter;

    userDefinedUnits[GetNumUserDefinedUnits()] = new(BASE_SHARED_SHMINFO) UTL_UserDefinedUnit(str, scale);
    user_unit_TC++;   // insure the cache will get rebuilt
    return 0;
}

const char *EV_TestProg::AddBaseDefinedUnit(const char *str, double scale)
{
    const char *err_str = AddUserDefinedUnit(str, scale);
    if (err_str != NULL)
        return err_str;

    if (str[0] != '%') {   // we do not expand scaling units on a percent of unit
        for (auto it1 = utl_eng_scales.begin(); it1 != utl_eng_scales.end(); ++it1) {
            std::string add_unit = it1 -> first;
            add_unit += str;
            err_str = AddUserDefinedUnit(add_unit.c_str(), it1 -> second * scale);
            if (err_str != NULL)
                return err_str;
        }
    }
    return 0;
}

bool EV_TestProg::IsUserDefinedUnit(const char *str)
{
    if (utl_user_unit_scale_tc != user_unit_TC)
        ResyncUserUnits();
    return utl_user_unit_cache.find(str) != utl_user_unit_cache.end() ? true : false;
}

bool EV_TestProg::ValidUserUnitChar(char ch) const
{
  return (isalnum(ch) || ch == '/' || ch == '_' || ch =='%');
}

void EV_TestProg::AddParseErrorObject(const char *name)
{
    const char *names = parseErrorObjects.dref();
    if (names) {
        std::ostringstream strm;
        strm << names << std::endl << name;
        parseErrorObjects.strcpy(strm.str().c_str(), BASE_SHARED_SHMINFO);
    }
    else
        parseErrorObjects.strcpy(name, BASE_SHARED_SHMINFO);
    EV_CURTP->SetStatusBits(EVG_StatusFlags::EVG_ErrorOnProgramLoad);
}

void EV_TestProg::AddLoadFailedAppLibFile(const char *file)
{
    const char *files = loadFailedAppLibs.dref();
    if (files) {
        std::ostringstream strm;
        strm << files << std::endl << file;
        loadFailedAppLibs.strcpy(strm.str().c_str(), BASE_SHARED_SHMINFO);
    }
    else
        loadFailedAppLibs.strcpy(file, BASE_SHARED_SHMINFO);
    EV_CURTP->SetStatusBits(EVG_StatusFlags::EVG_ErrorOnProgramLoad);
}


/////////////////////////////////////////////////////////////////////////////
// Support for Program Release Association
EV_TestProg::VersionItem::VersionItem(const char* n, const char* r, const char *p) 
  : name(n, BASE_SHMINFO), rev(r, BASE_SHMINFO), path(p, BASE_SHMINFO)
{
}

EV_TestProg::VersionItem::~VersionItem()
{
  name.free();
  rev.free();
  path.free();
}

void EV_TestProg::LoadAddonsIntoSharedMemory() 
{
    // FIX_ME_TPRA
}

#include "cosmlib/file/FileUtil.h"
#include <vector>
#include <string>
void EV_TestProg::SetQualifiedReleaseVersion(const char *version)
{
  QualifiedRelease.strcpy(version, BASE_SHMINFO);
}

const char* EV_TestProg::GetQualifiedReleaseVersion() const
{
  return QualifiedRelease.dref();
}

static std::set<std::string> getPackages(const std::string &filename, const std::string &release)
{
  std::set<std::string> packages;

  std::ifstream file(filename);
  if (!file.good())
      return packages;

  // get lines from the generated file which match the release
  std::string line;
  while (std::getline(file, line)) {
     if (line.find(release) == 0)
        packages.insert(line);
  }

  return packages;
}

void EV_TestProg::SaveReleasePackages()
{
  // already saved
  if (ReleasePackages.LargestDefined() >= 0)
    return;

  // create temp file name
  std::string filename = boost::filesystem::unique_path("/tmp/utl%%%%%%%%%%%%").string();

  // execute script to get installed LTXC packages
  std::string cmd = LTXC::Cosmos::FileUtil::getTargetPath()
                    + "/common/scripts/wsConfig -d -v LTXC -f " + filename
                    + " &> /dev/null";
  system(cmd.c_str());

  std::string target = UTL_UNISON_RELEASE;
  if (LtxUnitTestProgram) { // fake data for unit test
      target = "U1709";
      std::ofstream fstrm(filename);
      fstrm << "LTXC:unison-U1709-core-1.0-1.el7.x86_64" << std::endl
            << "LTXC:unison-U1709-diagnostics_base-1.0-1.el7.x86_64" << std::endl
            << "LTXC:unison-U1710-docs-1.0-1.el7.x86_64" << std::endl
            << "LTXC:unison-U1709-plugin-clipon_1.0-1.0-1.el7.x86_64" << std::endl
            << "LTXC:unison-U1709-plugin-diagnostics_1.0-1.0-1.el7.x86_64" << std::endl;
  }

  // build release string to search
  // example line in file: LTXC:unison-U1709-core-1.0-1.el7.x86_64
  std::string release = "LTXC:unison-" + target + "-";

  // get lines from the generated file which match the release
  std::set<std::string> packages = getPackages(filename, release);

  // remove temp file
  unlink(filename.c_str());

  // try /opt/ltx/releases/BuildName/Arch/PackageRevisions if no packages found
  if (packages.empty())
      packages = getPackages(LTXC::Cosmos::FileUtil::getArchPath() + "/PackageRevisions", release);

  // save
  int idx = 0;
  for (auto itr = packages.begin(); itr != packages.end(); ++itr, ++idx)
    ReleasePackages.Submit(idx, itr->c_str());
}

std::vector<std::string> EV_TestProg::GetReleasePackages()
{
  SaveReleasePackages(); // save packages if not done yet

  std::vector<std::string> packages;
  int numPackages = ReleasePackages.LargestDefined() + 1;
  packages.reserve(numPackages);
  for (int idx = 0; idx < numPackages; ++idx)
    packages.push_back(ReleasePackages.Get(idx));

  return packages;
}

void EV_TestProg::ClearQualifiedReleaseVersion()
{
  SaveReleasePackages(); // save initially loaded tpra packages

  QualifiedRelease.free();

  int numAddons = QualifiedAddonVersions.LargestDefined() + 1;
  for (int i = 0; i < numAddons; ++i) {
    VersionItem *item = QualifiedAddonVersions[i].dref();
    delete item;
  }
  QualifiedAddonVersions.Zap();

  // delete the XML file, 
  const char *unaFile = GetAioDefaultFullFilename();
  int len = strlen(unaFile);
  char *newFilename = new char[len + 2];
  strcpy(newFilename, unaFile);
  newFilename[len - 3] = 't';
  newFilename[len - 2] = 'p';
  newFilename[len - 1] = 'r';
  newFilename[len] = 'a';
  newFilename[len + 1] = '\0';

  // this will be 0 if it succeeded, but I'm not sure what to do if it fails
  int deleted = unlink(newFilename);

  delete [] newFilename;
}

void EV_TestProg::AddQualifiedAddonVersion(const char* name, const char* rev, const char* path)
{
  int len = QualifiedAddonVersions.LargestDefined() + 1;
  if (name != NULL && rev != NULL && path != NULL) {
    VersionItem *item = new(BASE_SHMINFO) VersionItem(name, rev, path);
    QualifiedAddonVersions[len] = item;
  }
}

int EV_TestProg::GetNumQualifiedAddonVersions() const
{
  return  QualifiedAddonVersions.LargestDefined() + 1;
}
const char* EV_TestProg::GetQualifiedAddonVersionPath(int which) const
{
  int len = QualifiedAddonVersions.LargestDefined() + 1;
  if (which >= 0 && which < len)
    return QualifiedAddonVersions[which]->path.dref();

  return NULL;
}


std::vector<std::string> EV_TestProg::GetQualifiedAddonVersionPaths()
{
  std::vector<std::string> paths;
  int len = QualifiedAddonVersions.LargestDefined() + 1;
  paths.reserve(len);
  for (int i = 0; i < len; ++i)
    paths.push_back(GetQualifiedAddonVersionPath(i));;

  return paths;
}

const char* EV_TestProg::GetLoadedReleaseVersion()
{
  if (LoadedRelease.IsNull()) {
    std::string rev = LTXC::Cosmos::FileUtil::getTargetName();
    LoadedRelease.strcpy(rev.c_str(), BASE_SHARED_SHMINFO);
  }

  return LoadedRelease.dref();
}

void EV_TestProg::AddLoadedAddonVersion(const char* name, const char* rev, const char* path)
{
  int len = LoadedAddonVersions.LargestDefined() + 1;
  if (name != NULL && rev != NULL && path != NULL) {
    VersionItem *item = new(BASE_SHMINFO) VersionItem(name, rev, path);
    LoadedAddonVersions[len] = item;
  }
}

int EV_TestProg::GetNumLoadedAddonVersions() const
{
  return  LoadedAddonVersions.LargestDefined() + 1;
}
const char* EV_TestProg::GetLoadedAddonVersionPath(int which) const
{
  int len = LoadedAddonVersions.LargestDefined() + 1;
  if (which >= 0 && which < len)
    return LoadedAddonVersions[which]->path.dref();

  return NULL;
}


std::vector<std::string> EV_TestProg::GetLoadedAddonVersionPaths()
{
  std::vector<std::string> paths;
  int len = LoadedAddonVersions.LargestDefined() + 1;
  paths.reserve(len);
  for (int i = 0; i < len; ++i)
    paths.push_back(GetLoadedAddonVersionPath(i));;

  return paths;
}

void EV_TestProg::SetQualifiedAssociations()
{
  // clear what is currently qualified 
  ClearQualifiedReleaseVersion();

  // copy the qualified release name
  QualifiedRelease.strcpy(LoadedRelease, BASE_SHARED_SHMINFO);

  // write the XML file, 
  const char *unaFile = GetAioDefaultFullFilename();
  int len = strlen(unaFile);
  char *newFilename = new char[len + 2];
  strcpy(newFilename, unaFile);
  newFilename[len - 3] = 't';
  newFilename[len - 2] = 'p';
  newFilename[len - 1] = 'r';
  newFilename[len] = 'a';
  newFilename[len + 1] = '\0';

  FILE *tpraFile = fopen(newFilename, "w");
  if (tpraFile == NULL) {
    // need an error -- could not open the file
  }
  else {
    const char *qualRel = QualifiedRelease.dref();
    fprintf(tpraFile, "<ReleaseAssociation>\n");
    fprintf(tpraFile, "\t<QualifiedRelease>\n");
    fprintf(tpraFile, "\t\t<Version>%s</Version>\n", LTXC::Cosmos::FileUtil::getTargetName().c_str());
    fprintf(tpraFile, "\t\t<BuildNumber>%s</BuildNumber>\n", LTXC::Cosmos::FileUtil::getBuildNumber().c_str());
    fprintf(tpraFile, "\t</QualifiedRelease>\n");
    fprintf(tpraFile, "</ReleaseAssociation>\n");

    fclose(tpraFile);
  }

  delete [] newFilename;

}


namespace { // for InstrumentMode support
    const char InstrModeDelimit = *UTL_InstrumentMode::GetDelimiter();
    char toUpper(char a) { return toupper(a); }

    void convertToUpper(std::string &str)
      { std::transform(str.begin(), str.end(), str.begin(), toUpper); }
    
    // case insensitive compare
    bool strCmpI(const char *str, std::string &str2) {
        if (!str)
            return false;

        std::string str1(str);
        if (str1.size() != str2.size())
            return false;

        // convert to upper case and compare
        convertToUpper(str1);
        return (str1 == str2);
    }
}

int EV_TestProg::GetNumInstrumentModes() const
{
    return instrModes.LargestDefined() + 1;
}

const UTL_InstrumentMode *EV_TestProg::GetInstrumentMode(int index) const
{
    return (index >= 0 && index < GetNumInstrumentModes() ? instrModes[index].dref() : 0);
}

void EV_TestProg::AddInstrumentMode(const std::string              &instrName,
                                    const std::set<int>            &hwTypes,
                                    const std::string              &fieldName,
                                    int                             fieldId,
                                    const std::string              &fieldTooltip,
                                    const std::string              &defaultValue,
                                    const std::vector<std::string> &values,
                                    const std::vector<std::string> &valueTooltips)
{
    instrModes[GetNumInstrumentModes()] =
        new(BASE_SHARED_SHMINFO) UTL_InstrumentMode(instrName, hwTypes,
                                            fieldName, fieldId, fieldTooltip,
                                            defaultValue, values, valueTooltips);
}

bool EV_TestProg::FindInstrumentMode(const char *fullStr, std::set<int> &hwTypes,
                                     int &fieldId, int &valueIdx) const
{
    // init return values
    hwTypes.clear();
    fieldId  = -1;
    valueIdx = -1;

    int numModes = GetNumInstrumentModes();
    if (!fullStr || numModes <= 0)
        return false;

    // split fullStr of <instrument>:<field>:<value> into individual fields
    std::string instrument, field, val;
    if (!UTL_InstrumentMode::ParseFullStr(fullStr, instrument, field, val)) // parse error
        return false;

    // convert to upper cases
    convertToUpper(instrument);
    convertToUpper(field);

    // search for a matching instrument mode
    for (int idx = 0; idx < numModes; ++idx) {
        // case insensitive compare of instrument & field
        const UTL_InstrumentMode *instrMode = GetInstrumentMode(idx);
        if (!instrMode || !strCmpI(instrMode->GetInstrument(), instrument)
                       || !strCmpI(instrMode->GetField(), field)) // not matching
            continue;

        fieldId  = instrMode->GetFieldId();
        instrMode->GetHwTypes(hwTypes);
        if (val.empty()) 
            return true;		// They are looking for the field
        // search value
        int valIdx = instrMode->FindValOption(val);
        if (valIdx >= 0) { // found
            valueIdx = valIdx;
            return true;
        }
        return false;
    }

    return false;
}

std::string EV_TestProg::GetInstrumentModeFullStr(int hwType, int fieldId, int valueIdx)
{
    // search for a matching instrument mode
    int numModes = GetNumInstrumentModes();
    for (int idx = 0; idx < numModes; ++idx) {
        const UTL_InstrumentMode *instrMode = GetInstrumentMode(idx);
        if (!instrMode || !instrMode->HasHwType(hwType)
                       || instrMode->GetFieldId() != fieldId) // not matching
            continue;

        // return <instrument>:<field>:<value> if found
        const char *val = instrMode->GetValOption(valueIdx);
        if (val)
            return instrMode->GetFullStr(valueIdx);
    }

    return "";
}


/* ***************************************************************************** */

EVc_ProgramConfigList::
EVc_ProgramConfigList() : List(BASE_SHMINFO, 0, 1, (int)EVc_PC_LastConfig)
{
}

EVc_ProgramConfigList::
EVc_ProgramConfigList(const EVc_ProgramConfigList &other) : List(other.List, BASE_SHMINFO)
{
}

EVc_ProgramConfigList::
~EVc_ProgramConfigList()
{
}

EVc_ProgramConfigList &EVc_ProgramConfigList::
operator = (const EVc_ProgramConfigList &other)
{
    List = other.List;
    return *this;
}


#define EVc_MAX_FIELD_VALUES	8

static struct {
    EVc_ProgramConfigType FType;
    const char *Name;
    int NumVals;
    const char *ValNames[EVc_MAX_FIELD_VALUES];
} evC_PC_FieldSettings[] = {
    { EVc_PC_AutoCal,		"AutoFocusCal", 	2,	{ "Enabled", "Disabled" } },
    { EVc_PC_ResolveAll,	"ResolveAllTiming", 	2,	{ "Enabled", "Disabled" } }
};

#define EVc_FieldValueMask	0x1FFFF


void EVc_ProgramConfigList::
SetFieldValue(int field, int value)
{
    if ((field >= 0) && (field < EVc_PC_LastConfig))
	if ((value >= 0) && (value < evC_PC_FieldSettings[field].NumVals))
	    List[field] = (List[field] & ~EVc_FieldValueMask) | (value & EVc_FieldValueMask);
}

void EVc_ProgramConfigList::
ReadDefaults()
{
    SetFieldValue(EVc_PC_AutoCal, EVc_PC_Disabled);
    SetFieldValue(EVc_PC_ResolveAll, EVc_PC_Disabled);
    if (getenv("ENABLE_AUTOCAL") != NULL)
	SetFieldValue(EVc_PC_AutoCal, EVc_PC_Enabled);
}

EV_Comm_Container *EV_TestProg::GetCommContainer()  // 88214 9/17/04 VG
{
  return CommContainer.dref();
} // 88214 9/17/04 VG

// BSB 150549 11-20-2013 TransientDetect support
void EV_TestProg::SetTransientDetect(const char *ParamName, bool value)
{
    if( strcmp( ParamName, "VoltageEnable" ) == 0 )
    {
        voltageEnable = value;
    }
    else if( strcmp( ParamName, "CurrentEnable" ) == 0 )
    {
        currentEnable = value;
    }
}

// BSB 150549 11-20-2013 TransientDetect support
bool EV_TestProg::GetTransientDetect(const char *ParamName)
{
    if( strcmp( ParamName, "VoltageEnable" ) == 0 )
    {
        return voltageEnable;
    }
    else if( strcmp( ParamName, "CurrentEnable" ) == 0 )
    {
        return currentEnable;
    }

    return false;
}

// tasatrya, SPR151526
ConfigVariable* EV_TestProg::
GetConfigVarsPtr(const char* SectionName, const char* ConfigVar)
{
    int i;
    ConfigVarsSectionsPtr pConfigVarsSectionsPtr;
    ConfigVarsSections* pCVS;
    for (i = 0; i < ConfigSectionsArr.LargestDefined() + 1; ++i)
    {
        pConfigVarsSectionsPtr = ConfigSectionsArr[i];
        pCVS = pConfigVarsSectionsPtr.dref();
        if (strcmp(pCVS->SectionNameShM.GetString(), SectionName) == 0)
        {
            break;
        }
    }
    if (i != ConfigSectionsArr.LargestDefined() + 1)
    {
        for (int j = 0; j != pCVS->ConfigVarsVec.LargestDefined() + 1; ++j)
        {
            ConfigVariable* pCVV = pCVS->ConfigVarsVec[j].dref();
            if (strcmp(pCVV->DefaultToken.GetString(), ConfigVar) == 0)
            {
                return pCVV;
            }
        }
    }
    return NULL;
}

ConfigVarsSections* EV_TestProg::
GetConfigVarsSections(const char* SectionName)
{
    ConfigVarsSectionsPtr pConfigVarsSectionsPtr;
    ConfigVarsSections* pCVS;
    for (int i = 0; i < ConfigSectionsArr.LargestDefined() + 1; ++i)
    {
        pConfigVarsSectionsPtr = ConfigSectionsArr[i];
        pCVS = pConfigVarsSectionsPtr.dref();
        if (strcmp(pCVS->SectionNameShM.GetString(), SectionName) == 0)
        {
            return pCVS;
        }
    }
    return NULL;
}

bool EV_TestProg::
GetConfigVariableValue(const char* SectionName, const char* ConfigVar, char* zsValue)
{
    int type;
    return GetConfigVariableValue(SectionName, ConfigVar, zsValue, type);
}

bool EV_TestProg::
GetConfigVariableValue(const char* SectionName, const char* ConfigVar, char* zsValue, int &type)
{
    ConfigVariable* pCVV = GetConfigVarsPtr(SectionName, ConfigVar);
    if (pCVV)
    {
        bool is_mode = (strcmp(SectionName, MODE_SECTION_NAME) == 0);
        int* pType = pCVV->type.dref();
        type = is_mode ? CONFIG_VARIABLE_TYPE_BOOL : *pType;
        if (type == CONFIG_VARIABLE_TYPE_STRING)
        {
            strcpy(zsValue, pCVV->charValue.GetString());
        }
        else if (type== CONFIG_VARIABLE_TYPE_INT)
        {
            int* pVal = pCVV->iValue.dref();
            int pValV = pVal[0];
            sprintf(zsValue, "%d", pValV);
        }
        else if (type == CONFIG_VARIABLE_TYPE_BOOL)
        {
            bool Val = false;
            if (is_mode)
            {
                int idx = utl_find_mode_token_index(ConfigVar);
                Val = (idx >= 0) ? GetModeControlValue(idx) : false;
            }
            else
            {
                int* pVal = pCVV->bValue.dref();
                Val = (pVal[0] == 0 ? false : true);
            }
            if (Val)
            {
                strcpy(zsValue, "true");
            }
            else
            {
                strcpy(zsValue, "false");
            }
        }
        else if (type == CONFIG_VARIABLE_TYPE_BOOL_FORCE)
        {
            int* pVal = pCVV->ForceToken.dref();
            bool Val = ((pVal == NULL) || (pVal[0] == 0)) ? false : true;
            if (Val)
            {
                strcpy(zsValue, "true");
            }
            else
            {
                strcpy(zsValue, "false");
            }
        }
        return true;
    }
    // invalid variable
    return false;
}

bool EV_TestProg::
GetConfigVariableForce(const char* SectionName, const char* ConfigVar, bool& bForce)
{
    if ((SectionName != NULL) && (strcmp(SectionName, MODE_SECTION_NAME) == 0) && (ConfigVar != NULL))
    {
        int idx = utl_find_mode_token_index(ConfigVar);
        return (idx >= 0) ? GetModeControlForce(idx) : false;
    }
    ConfigVariable* pCVV = GetConfigVarsPtr(SectionName, ConfigVar);
    if (pCVV)
    {
        int* pType = pCVV->type.dref();
        if (pType[0] == CONFIG_VARIABLE_TYPE_BOOL_FORCE)
        {
            bForce = (pCVV->ForceToken.dref()[0] == 0 ? false : true);
            return true;
        }
    }
    // invalid variable
    return false;
}

const char* EV_TestProg::
GetConfigVariableHeader(const char* SectionName, const char* ConfigVar)
{
    ConfigVariable* pCVV = GetConfigVarsPtr(SectionName, ConfigVar);
    if (pCVV)
    {
        return pCVV->ConfigName.GetString();
    }
    // invalid variable
    return NULL;
}

int EV_TestProg::
GetNumberOfConfigVariables(const char* SectionName)
{
    if ((SectionName != NULL) && (strcmp(SectionName, MODE_SECTION_NAME) == 0))
        return GetNumberModeControls();
    ConfigVarsSections* pCVS = GetConfigVarsSections(SectionName);
    if (pCVS)
    {
        return pCVS->ConfigVarsVec.LargestDefined() + 1;
    }
    return 0;
}

const char* EV_TestProg::
GetConfigVariableName(const char* SectionName, int iNdx)
{
    if ((SectionName != NULL) && (strcmp(SectionName, MODE_SECTION_NAME) == 0))
        return utl_get_mode_token(iNdx);
    ConfigVarsSections* pCVS = GetConfigVarsSections(SectionName);
    if (iNdx < pCVS->ConfigVarsVec.LargestDefined() + 1)
    {
        ConfigVariable* pCVV = pCVS->ConfigVarsVec[iNdx].dref();
        return pCVV->DefaultToken.GetString();
    }
    return NULL;
}

int EV_TestProg::
GetConfigVariableType(const char* SectionName, const char* ConfigVar)
{
    if ((SectionName != NULL) && (strcmp(SectionName, MODE_SECTION_NAME) == 0))
        return CONFIG_VARIABLE_TYPE_BOOL;
    ConfigVariable* pCVV = GetConfigVarsPtr(SectionName, ConfigVar);
    if (pCVV)
    {
        int* ptr = pCVV->type.dref();
        return *ptr;
    }
    // invalid variable
    return false;
}

bool EV_TestProg::
GetConfigVariableLocal(const char* SectionName, const char* ConfigVar)
{
    if ((SectionName != NULL) && (strcmp(SectionName, MODE_SECTION_NAME) == 0))
        return false;		// local options.cfg not supported for modes
    ConfigVariable* pCVV = GetConfigVarsPtr(SectionName, ConfigVar);
    if (pCVV)
    {
        int* iLoc = pCVV->bLocal.dref();
        return (iLoc[0] == 0 ? false : true);
    }
    // invalid variable
    return false;
}

int EV_TestProg::
GetNumberOfConfigSections() 
{ 
    return ConfigSectionsArr.LargestDefined() + 1; 
}

const char* EV_TestProg::
GetConfigSectionName(int iNdx)
{
    ConfigVarsSectionsPtr pConfigVarsSectionsPtr;
    ConfigVarsSections* pCVS;
    if (iNdx < ConfigSectionsArr.LargestDefined() + 1)
    {
        pConfigVarsSectionsPtr = ConfigSectionsArr[iNdx];
        pCVS = pConfigVarsSectionsPtr.dref();
        return pCVS->SectionNameShM.GetString();
    }
    return NULL;
}

const char* EV_TestProg::
GetSectionHeader(int iNdx)
{
    ConfigVarsSectionsPtr pConfigVarsSectionsPtr;
    ConfigVarsSections* pCVS;
    if (iNdx < ConfigSectionsArr.LargestDefined() + 1)
    {
        pConfigVarsSectionsPtr = ConfigSectionsArr[iNdx];
        pCVS = pConfigVarsSectionsPtr.dref();
        return pCVS->SectionHeaderShM.GetString();
    }
    return NULL;
}

int EV_TestProg::
SectionExists(const char* szSection)
{
    int iSectionCount = GetNumberOfConfigSections();
    for (int i = 0; i < iSectionCount; ++i)
    {
        if (strcmp(szSection, GetConfigSectionName(i)) == 0)
        {
            return i;
        }
    }
    return -1;
}

int EV_TestProg::
VariableExists(const char* szSection, const char* szVar)
{
    int iConVar = GetNumberOfConfigVariables(szSection);
    for (int i = 0; i < iConVar; ++i)
    {
        if (strcmp(szVar, GetConfigVariableName(szSection, i)) == 0)
        {
            return i;
        }
    }
    return -1;
}

void EV_TestProg::IncrementRunNumber()
{
    runNumber++;
    IncrementInstanceRunNumber();
}

int EV_TestProg::GetInstanceRunNumber() const
{
    return instanceRunNumber;
}

void EV_TestProg::IncrementInstanceRunNumber()
{
    if (tr_sp && tr_sp->instanceExecution)
    {
        ++instanceRunNumber;
    }
}

int EV_NumOfTestProgs()
{
   EV_TestProgArray *tpa = (EV_TestProgArray *)(tr_sp->FourGL.dref());
   return tpa->LargestDefined() + 1;
}
//==============================================================================================
// ev_SegmentTriggerRefResolver - This object is to resolve trigger refereneces to 
//  the minimum set of available PECs to be used as trigger sources for given segment.
//==============================================================================================

//--------------------------------------------------------------------
// Create a ev_SegmentTriggerRefResolver
//--------------------------------------------------------------------
ev_SegmentTriggerRefResolver::
ev_SegmentTriggerRefResolver (int vsegid) :
    BaseSharedObject (),
    VSegmentId (vsegid),
    TriggerRefs (BASE_SHARED_SHMINFO, 16),
    VirtualBoardUsageArray (BASE_SHARED_SHMINFO, 16),
    VirtualBoardIds (BASE_SHARED_SHMINFO, -1),
    DirtyFlag (false)
{
    // No additional code at present
}

//--------------------------------------------------------------------
// Destructor
// - Delete each element of VirtualBoardUsageArray (as they are newed by Submit...)
//--------------------------------------------------------------------
ev_SegmentTriggerRefResolver::
~ev_SegmentTriggerRefResolver ()
{
    int NumVirtualBoardUsages = VirtualBoardUsageArray.LargestDefined () + 1;
    for (int ii = 0; ii < NumVirtualBoardUsages; ii++) {
	EV_BitFieldArray *BFAPtr = VirtualBoardUsageArray[ii].dref ();
	if (BFAPtr != NULL) {
	    delete BFAPtr;
	    VirtualBoardUsageArray.Zap (ii);
	}
    }
}


//--------------------------------------------------------------------
// DebugDump of ev_SegmentTriggerRefResolver
//--------------------------------------------------------------------
void ev_SegmentTriggerRefResolver::
DebugDump (FILE *fout, int indent) const
{
    fprintf (fout, "%sev_SegmentTriggerRefResolver::DebugDump(): VSegmentId=%d, DirtyFlag=%s\n", EV_NS(ev_Indent (indent)), VSegmentId, ((DirtyFlag == true) ? "true" : "false"));
    int num_threads = TriggerRefs.LargestDefined () + 1;
    for (int thread_index = 0; thread_index < num_threads; thread_index++) {
        const char* thread_name;
    }
    fprintf (fout, "%sVirtualBoardIds (Format : [TrigId, TriggerName] = VirtualBoardId):\n", EV_NS(ev_Indent (indent + 1)));
    int num_trigids = VirtualBoardIds.LargestDefined () + 1;
    for (int trigid_index = 0; trigid_index < num_trigids; trigid_index++) {
	if (VirtualBoardIds [trigid_index] != VirtualBoardIds.GetDefault ()) {
	    GlobalTriggerRefId GTRefId (trigid_index);
	    const char *trigid_name = GTRefId.GetTriggerRefName ();
	    fprintf (fout, "%s[%2d, %40s] = %d\n", EV_NS(ev_Indent (indent + 2)), trigid_index, EV_NS(trigid_name), VirtualBoardIds [trigid_index]);
	}
    }
}

//==============================================================================================
// ev_GlobalTriggerRefResolver - This object is to resolve trigger refereneces to 
//  the minimum set of available PECs to be used as trigger sources (for each segment).
//==============================================================================================

//--------------------------------------------------------------------
// Create a ev_GlobalTriggerRefResolver
//--------------------------------------------------------------------
ev_GlobalTriggerRefResolver::
ev_GlobalTriggerRefResolver () :
    BaseSharedObject (),
    SegmentTriggerResolver (BASE_SHARED_SHMINFO, 16),
    DirtyFlag (true)
{
    // No additional code at present
}

//--------------------------------------------------------------------
// Destructor
// - Delete each of the segment trigger resolver objects
//--------------------------------------------------------------------
ev_GlobalTriggerRefResolver::
~ev_GlobalTriggerRefResolver ()
{
    int num_SegmentTriggerResolver = SegmentTriggerResolver.LargestDefined () + 1;
    for (int index = 0; index < num_SegmentTriggerResolver; index++) {
	ev_SegmentTriggerRefResolver *SegTrigResolverPtr = SegmentTriggerResolver[index].dref ();
	if (SegTrigResolverPtr != NULL) {
	    delete SegTrigResolverPtr;
	    SegmentTriggerResolver[index].SetNull ();
	}
    }
}
//--------------------------------------------------------------------
// Marks the global trigger ref resolver dirty for re-resolving.
//--------------------------------------------------------------------
void ev_GlobalTriggerRefResolver::
SetTriggerRefDirty ()
{
    DirtyFlag = true;
}

//--------------------------------------------------------------------
// DebugDump of ev_GlobalTriggerRefResolver
//--------------------------------------------------------------------
void ev_GlobalTriggerRefResolver::
DebugDump (FILE *fout, int indent) const
{
    fprintf (fout, "%sev_GlobalTriggerRefResolver::DebugDump(): DirtyFlag=%s\n", EV_NS(ev_Indent (indent)), ((DirtyFlag == true) ? "true" : "false"));
    int num_SegmentTriggerResolver = SegmentTriggerResolver.LargestDefined () + 1;
    for (int index = 0; index < num_SegmentTriggerResolver; index++) {
	ev_SegmentTriggerRefResolver *SegTrigResolverPtr = SegmentTriggerResolver[index].dref ();
	if (SegTrigResolverPtr != NULL) {
	    SegTrigResolverPtr -> DebugDump (fout, indent + 1);
	}
    }
}

// ---------------------------------------------------------------------------
// Class : EV_Int3dArray
// ---------------------------------------------------------------------------

EV_Int3dArray::
EV_Int3dArray (const ev_ShmDebugInfo &info,
	       int default_value,  // Default value used to initilialize whole array
	       int a_step_size, int a_start_size,
	       int b_step_size, int b_start_size,
	       int c_step_size, int c_start_size) :
    BaseSharedObject (),
    ListOf2dArray (info, a_step_size, a_start_size),
    DefaultValue (default_value),
    step_b (b_step_size),
    start_b (b_start_size),
    step_c (c_step_size),
    start_c (c_start_size)
{
    // Intentioanlly kept blank
} // EV_Int3dArray::EV_Int3dArray

// ---------------------------------------------------------------------------

EV_Int3dArray::
~EV_Int3dArray ()
{
    int size = ListOf2dArray.GetSize ();
    for (int ii = (size - 1); ii >= 0; ii--) {
	Int2dArray *ptr = ListOf2dArray[ii].dref ();
	if (ptr != NULL) {
	    delete ptr;
	    ListOf2dArray[ii].SetNull ();
	} // if (ptr != NULL)
    } // for (int ii = (size - 1); ...)
} // EV_Int3dArray::~EV_Int3dArray

// ---------------------------------------------------------------------------

Int2dArray &EV_Int3dArray::
operator[] (int index)
{
    Int2dArray *ptr = ListOf2dArray[index].dref ();
    if (ptr == NULL) {
	ptr = new (ListOf2dArray.GetDebugInfo ()) Int2dArray (ListOf2dArray.GetDebugInfo (), DefaultValue, step_b, start_b, step_c, start_c);
	ListOf2dArray[index] = *ptr;
    } // if (ptr == NULL)
    return (*ptr);
} // EV_Int3dArray::operator[]

// ---------------------------------------------------------------------------

const Int2dArray &EV_Int3dArray::
operator[] (int index) const
{
    EV_Int3dArray *non_const_this = (EV_Int3dArray *)this;
    return ((*non_const_this)[index]);
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
EVD_PatDebugCollectInfo::
EVD_PatDebugCollectInfo () :
    CollectMode(0),
    CollectCount(1),
    CollectLabel()
{
}

EVD_PatDebugCollectInfo::
EVD_PatDebugCollectInfo (const EVD_PatDebugCollectInfo &other) :
    CollectMode(other.CollectMode),
    CollectCount(other.CollectCount)
{
    const char* other_label = other.GetCollectLabel();
    if (other_label != NULL)
        CollectLabel.strcpy (other_label, BASE_SHARED_SHMINFO);
}

EVD_PatDebugCollectInfo::
~EVD_PatDebugCollectInfo ()
{
    if (GetCollectLabel () != NULL)
	CollectLabel.free ();
}

int EVD_PatDebugCollectInfo::
GetCollectMode () const
{
    return CollectMode;
}

void EVD_PatDebugCollectInfo::
SetCollectMode (int mode)
{
    CollectMode = mode;
}

int EVD_PatDebugCollectInfo::
GetCollectCount () const
{
    return CollectCount;
}

void EVD_PatDebugCollectInfo::
SetCollectCount (int count)
{
    CollectCount = count;
}

const char* EVD_PatDebugCollectInfo::
GetCollectLabel () const
{
    return CollectLabel.dref();
}

void EVD_PatDebugCollectInfo::
SetCollectLabel (const char *label)
{
    if (GetCollectLabel () != NULL) {
	CollectLabel.free ();
    }
    // Set the new label
    if (label != NULL) {
        CollectLabel.strcpy (label, BASE_SHARED_SHMINFO);
    }
    else {
	CollectLabel.SetNull();
    }
}

static const char* CollectTypeName[] =
{
    "CollectFromStart",
    "CollectFromEnd",
    "CollectFromLabel",
    "CollectFromCount"
};

void EVD_PatDebugCollectInfo::
DebugDump(FILE *fout, int indent) const
{
    fprintf (fout, "%sEV_PatDebugCollectInfo::DebugDump():\n", EV_NS(ev_Indent (indent)));

    fprintf (fout, "%sCollectMode[%d]: %s\n", EV_NS(ev_Indent (indent + 1)), CollectMode, EV_NS(CollectTypeName[CollectMode]));
    fprintf (fout, "%sCollectCount: %d\n", EV_NS(ev_Indent (indent + 1)), CollectCount);
    fprintf (fout, "%sCollectLabel: %s\n", EV_NS(ev_Indent (indent + 1)), EV_NS(GetCollectLabel()));

}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

UTL_UserDefinedUnit::UTL_UserDefinedUnit(const char *str, double scale)
        : BaseSharedObject(), _len(0), _base(-1), _scale(scale)
{
  if (str) {
    _str.strcpy(str, BASE_SHARED_SHMINFO);
    _len = strlen(str);
  }
}

UTL_UserDefinedUnit::UTL_UserDefinedUnit(const UTL_UserDefinedUnit &unit)
        : BaseSharedObject(),
          _str(unit._str, BASE_SHARED_SHMINFO),
          _len(unit._len),
          _base(unit._base),
          _scale(unit._scale)
{
}

UTL_UserDefinedUnit::~UTL_UserDefinedUnit()
{
  _str.free();
  _base = -1;
}

void UTL_UserDefinedUnit::DebugDump(FILE *fout, int indent) const
{
  fprintf(fout, "%sUnitStr=%s, StrLen=%d, Base=%d, Scale=%g\n",
          EV_NS(ev_Indent(indent)), EV_NS(getUnitStr()), _len, _base, _scale);
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

UTL_InstrumentMode::UTL_InstrumentMode(const std::string    &instr,
                                       const std::set<int>  &hwTypes,
                                       const std::string    &field,
                                       int                   fieldId,
                                       const std::string    &fieldTooltip,
                                       const std::string    &defaultVal,
                                       const StrArray       &values,
                                       const StrArray       &valueTooltips)
        : _hwTypes(BASE_SHARED_SHMINFO, -1, 1, hwTypes.size()), // default value -1
          _fieldId(fieldId),
          _valueOptions(BASE_SHARED_SHMINFO, 1, values.size()),
          _valueTooltips(BASE_SHARED_SHMINFO, 1, valueTooltips.size())
{
  if (!instr.empty())
    _instrument.strcpy(instr.c_str(), BASE_SHARED_SHMINFO);

  if (!field.empty())
    _field.strcpy(field.c_str(), BASE_SHARED_SHMINFO);

  if (!fieldTooltip.empty())
    _fieldTooltip.strcpy(fieldTooltip.c_str(), BASE_SHARED_SHMINFO);

  if (!defaultVal.empty())
    _defaultVal.strcpy(defaultVal.c_str(), BASE_SHARED_SHMINFO);

  int idx = -1;
  for (std::set<int>::const_iterator itr = hwTypes.begin(); itr != hwTypes.end(); ++itr)
    _hwTypes[++idx] = *itr;

  idx = -1;
  for (StrArray::const_iterator itr = values.begin(); itr != values.end(); ++itr)
    _valueOptions.Submit(++idx, (*itr).c_str());

  idx = -1;
  for (StrArray::const_iterator itr = valueTooltips.begin();
       itr != valueTooltips.end(); ++itr)
    _valueTooltips.Submit(++idx, (*itr).c_str());
}

UTL_InstrumentMode::UTL_InstrumentMode(const UTL_InstrumentMode &rhs)
        : BaseSharedObject(),
          _instrument(rhs._instrument, BASE_SHARED_SHMINFO),
          _hwTypes(rhs._hwTypes, BASE_SHARED_SHMINFO),
          _field(rhs._field, BASE_SHARED_SHMINFO),
          _fieldId(rhs._fieldId),
          _fieldTooltip(rhs._fieldTooltip, BASE_SHARED_SHMINFO),
          _defaultVal(rhs._defaultVal, BASE_SHARED_SHMINFO),
          _valueOptions(rhs._valueOptions, BASE_SHARED_SHMINFO),
          _valueTooltips(rhs._valueTooltips, BASE_SHARED_SHMINFO)
{
}

UTL_InstrumentMode::~UTL_InstrumentMode()
{
  _instrument.free();
  _field.free();
  _fieldTooltip.free();
  _defaultVal.free();
}

int UTL_InstrumentMode::GetHwType(int idx) const
{
  return (idx >= 0 && idx < GetNumHwTypes() ? _hwTypes[idx] : -1);
}

const char *UTL_InstrumentMode::GetValOption(int idx) const
{
  return (idx >= 0 && idx < GetNumValOptions() ? _valueOptions.Get(idx) : 0);
}

const char *UTL_InstrumentMode::GetValTooltip(int idx) const
{
  return (idx >= 0 && idx < GetNumValTooltips() ? _valueTooltips.Get(idx) : 0);
}

void UTL_InstrumentMode::GetHwTypes(std::set<int> &hwTypes) const
{
  int num = GetNumHwTypes();
  for (int idx = 0; idx < num; ++idx)
    hwTypes.insert(_hwTypes[idx]);
}

bool UTL_InstrumentMode::HasHwType(int hwType) const
{
  int num = GetNumHwTypes();
  for (int idx = 0; idx < num; ++idx)
    if (_hwTypes[idx] == hwType)
      return true;

  return false;
}

int UTL_InstrumentMode::FindValOption(const std::string &val) const
{
  // case insensitive search
  std::string valStr(val);
  convertToUpper(valStr); // convert to uppercase
  int         num = GetNumValOptions();
  for (int idx = 0; idx < num; ++idx) {
    if (strCmpI(GetValOption(idx), valStr)) // found val
      return idx;
  }

  return -1;
}

std::string UTL_InstrumentMode::GetFullStr(int valIdx) const
{
    const char *val = (valIdx < 0 ? GetDefaultVal() : GetValOption(valIdx));
    if (!val) // not found
      return "";

    // build <instrument>:<field>:<value> string
    const char        *instr = GetInstrument();
    const char        *field = GetField();
    std::ostringstream strm;
    strm << (instr ? instr : "") << InstrModeDelimit
         << (field ? field : "") << InstrModeDelimit << val;
    return strm.str();
}

bool UTL_InstrumentMode::ParseFullStr(const char  *fullStr,
                                      std::string &instrument,
                                      std::string &field,
                                      std::string &value)
{
  // expects <instrument>:<field>:<value> for fullStr

  if (!fullStr)
    return false;

  std::string str = fullStr;
  size_t end = str.size() - 1;
  if (end < 0)
    return false;
  size_t idx1 = str.find_first_of(InstrModeDelimit);
  if (idx1 == string::npos)  // delimiter not found
    return false;
  instrument = str.substr(0, idx1);

  size_t idx2 = str.find_first_of(InstrModeDelimit, idx1 + 1);
  if (idx2 == string::npos) { // 2nd delimiter not found
    if (end == idx2)
        return false;
    field = str.substr(idx1 + 1, end);
    return true;
  }

  // split the string into individual fields
  field      = str.substr(idx1 + 1, idx2 - idx1 - 1);
  value      = str.substr(idx2 + 1); 

  return true;
}

void UTL_InstrumentMode::DebugDump(FILE *fout, int indent, int idx) const
{
  fprintf(fout, "%sMode[%d]: Instrument=%s, Field=%s, "
          "FieldId=%d, FieldTooltip=%s, DefaultVal=%s:\n",
          EV_NS(ev_Indent(indent)), idx, EV_NS(GetInstrument()), EV_NS(GetField()),
          _fieldId, EV_NS(GetFieldTooltip()), EV_NS(GetDefaultVal()));

  fprintf(fout, "%sHwTypes = ", EV_NS(ev_Indent(indent + 1)));
  int numTypes = GetNumHwTypes();
  for (int idx = 0; idx < numTypes; ++idx) {
    if (idx > 0)
      fprintf(fout, ", ");
    fprintf(fout, "%d", _hwTypes[idx]);
  }

  fprintf(fout, "\n%sValues = ", EV_NS(ev_Indent(indent + 1)));
  int numOptions = GetNumValOptions();
  for (int idx = 0; idx < numOptions; ++idx) {
    if (idx > 0)
      fprintf(fout, ", ");
    fprintf(fout, "%s", EV_NS(_valueOptions.Get(idx)));
  }

  fprintf(fout, "\n%sValueTooltips = ", EV_NS(ev_Indent(indent + 1)));
  int numTooltips = GetNumValTooltips();
  for (int idx = 0; idx < numTooltips; ++idx) {
    if (idx > 0)
      fprintf(fout, ", ");
    fprintf(fout, "%s", EV_NS(_valueTooltips.Get(idx)));
  }
  fprintf(fout, "\n");
}


// ***************************************************************************** 
// Unit test for the UTL_MasterClockValues structure can be found in:
// /vobs/objects/object_access/test_program/unit_test/TestProgramTest.cpp

UTL_MasterClockValues::UTL_MasterClockValues() : 	MaximumFrequency(0.0), MinimumFrequency(0.0), ClockResolution(0.0), HalfClockResolution(0.0),
							FrequencyTicks(0), PeriodMaximum(0.0), PeriodMinimum(0.0), NumberDigitalTypes(0), ActiveDigitalTypes(0),
							SpanClock(0), RealClock(0), MinPeriodTicks(0), MinimumPeriod(0.0), MinimumPeriod8(0.0), Maximum1sError(0.0), 
							SpanMultiMax(0.0), SpanMultiMin(0.0), ActiveMasterClock(0.0), InitActiveMasterClock(true), UsageFlags(UTL_MC_T0Used)
{
    memset(&DigitalTypes, char(-1), sizeof(DigitalTypes));
    memset(&SpanClockTicks, char(0), sizeof(SpanClockTicks));
    memset(&RealClockTicks, char(0), sizeof(RealClockTicks));
    memset(&FastestPeriod, char(0), sizeof(FastestPeriod));
    memset(&Maximum24hError, char(0), sizeof(Maximum24hError));
    memset(&HWTypeLU, char(-1), sizeof(HWTypeLU));
    memset(&HWUsageFlags, char(0), sizeof(HWUsageFlags));
}

bool UTL_MasterClockValues::IsVariableClockUsed() const
{
    return ((PeriodMaximum > 0.0) && (NumberDigitalTypes > 0)) ? true : false;
}

void UTL_MasterClockValues::SetMasterClock(long double max, long double min, long double reso)
{
    MaximumFrequency = max;
    PeriodMaximum = (max > 0.0) ? 1.0 / max : 0.0;
    MinimumFrequency = min;
    PeriodMinimum = (min > 0.0) ? 1.0 / min : 0.0;
    ClockResolution = reso;
    HalfClockResolution = reso / 2.0;
    FrequencyTicks = (int64_t)(((max - min) / reso) + 0.5);
    if (FrequencyTicks < 2)
	FrequencyTicks = 0;
    ActiveMasterClock = 0.0;
    InitActiveMasterClock = true;
    Resolve();
}

void UTL_MasterClockValues::SetPeriodResolution(int hwtype, unsigned int span, unsigned int real, unsigned int fastest, long double error, int hwtype2, int hwtype3, int hwtype4)
{
    int loc = GetDigitalTypeLocation(hwtype);
    if (loc < 0) {
	EV_ASSERT1(NumberDigitalTypes < UTL_MAX_DIGITAL_CLOCK_TYPES, "TestProg::SetPeriodResolution() - Attempt to use more than %d different digital types", UTL_MAX_DIGITAL_CLOCK_TYPES);
  	if (NumberDigitalTypes < UTL_MAX_DIGITAL_CLOCK_TYPES) {
	    loc = NumberDigitalTypes;
	    NumberDigitalTypes++;
	}
    }
    if (loc >= 0) {
        DigitalTypes[loc] = (1 << ObtainHWTypeIndex(hwtype));
	if (hwtype2 >= 0)
            DigitalTypes[loc] |= (1 << ObtainHWTypeIndex(hwtype2));
	if (hwtype3 >= 0)
            DigitalTypes[loc] |= (1 << ObtainHWTypeIndex(hwtype3));
	if (hwtype4 >= 0)
            DigitalTypes[loc] |= (1 << ObtainHWTypeIndex(hwtype4));
        ActiveDigitalTypes |= (1 << loc);
	SpanClockTicks[loc] = span;
	RealClockTicks[loc] = real;
	FastestPeriod[loc] = fastest;
	Maximum24hError[loc] = error;
	Resolve();
    }
}

void UTL_MasterClockValues::SetClockUsage(int hwtype, unsigned int flags)
{
    int loc = GetDigitalTypeLocation(hwtype);
    if (loc < 0) {
	EV_ASSERT1(NumberDigitalTypes < UTL_MAX_DIGITAL_CLOCK_TYPES, "TestProg::SetPeriodResolution() - Attempt to use more than %d different digital types", UTL_MAX_DIGITAL_CLOCK_TYPES);
  	if (NumberDigitalTypes < UTL_MAX_DIGITAL_CLOCK_TYPES) {
	    loc = NumberDigitalTypes;
            DigitalTypes[loc] = (1 << ObtainHWTypeIndex(hwtype));
	    NumberDigitalTypes++;
	}
    }
    if (loc >= 0) {
        HWUsageFlags[loc] = flags;
        Resolve();
    }
}
        
void UTL_MasterClockValues::Resolve()
{
    if (IsVariableClockUsed()) {			// need enough information to resolve
	SpanClock = 0;					// Initialized these to nothing
	RealClock = 0;
        int num_active = 0;
        long double error = 0.0;
        int pick = -1;
	for (int ii = 0; ii < NumberDigitalTypes; ii++) 		// loop through digital types and find one with lowest resolution
	    if (ActiveDigitalTypes & (1 << ii))				// only process active digital types
                if ((pick < 0) || (SpanClockTicks[ii] < SpanClockTicks[pick]))
		    pick = ii;
        if (pick >= 0) {
            SpanClock = SpanClockTicks[pick];
	    RealClock = RealClockTicks[pick];
	    error = Maximum24hError[pick];
            MinPeriodTicks = FastestPeriod[pick];
            num_active = 1;
	for (int ii = 0; ii < NumberDigitalTypes; ii++) {		// loop through digital types and calculate common data
	    	if ((ii != pick) && (ActiveDigitalTypes & (1 << ii))) {		// only process active digital types
		    int ratio = SpanClockTicks[ii] / SpanClock;
                    if (RealClock > SpanClock) {				// see if it needs reduced due to another instrument
		    	int real_clock = RealClockTicks[ii] / ratio;
                    	if (real_clock < RealClock)
			    RealClock = real_clock;
		    }
		    int real_fast_per = FastestPeriod[ii] / ratio;
		    if (real_fast_per > MinPeriodTicks)
			MinPeriodTicks = real_fast_per;
	    	    if (Maximum24hError[ii] > error)
			error = Maximum24hError[ii];			// Max of the error values
		num_active++;
	    }
	}
	}
	if ((num_active > 0) && (SpanClock > 0) && (FrequencyTicks > 0)) {	// If these are not valid, don't bother going forward
	    long double SpanValue = (SpanClock > 0) ? PeriodMaximum / SpanClock : 0.0;
	    SpanMultiMax = SpanClock / PeriodMaximum;			// divide is slower than multiply so do the divide once
	    SpanMultiMin = SpanClock / PeriodMinimum;			// divide is slower than multiply so do the divide once
	    MinimumPeriod = SpanValue * MinPeriodTicks;
	    MinimumPeriod8 = MinimumPeriod / 8.0;
	    Maximum1sError = error / (24 * 60 * 60);			// factor from 24h to 1s
	}
    }
    UsageFlags = UTL_MC_T0Used;
    for (int zz = 0; zz < NumberDigitalTypes; zz++)
        if (ActiveDigitalTypes & (1 << zz))
            UsageFlags |= HWUsageFlags[zz];
}

// ***************************************************************************** 
// This method returns the reall master clock value from the ticks representation. 
long double UTL_MasterClockValues::GetMasterClock(int64 ticks) const
{
    return MaximumFrequency - (ticks * ClockResolution);
}

// ***************************************************************************** 
// This method will calculate the real value of a specified period for a 
// specified clock setting. This is needed for system software to show user 
// effective errors of their periods.
long double UTL_MasterClockValues::GetRealPeriod(int64 ticks, long double period) const
{
    if ((MaximumFrequency == 0.0) || (RealClock == 0))			// not been set yet
	return period;

    long double master_clock_value = MaximumFrequency - (ticks * ClockResolution);
    long double real_lsb = 1.0 / (master_clock_value * RealClock);	// real Period LSB
    long double rnd_val = (period > MinimumPeriod) ? real_lsb * 0.5 : real_lsb * 0.999;		// round versus ceiling
    int64 steps = (int64)((period + rnd_val) / real_lsb);
    long double real_period = real_lsb * steps;
    long double per_diff = real_period - MinimumPeriod;
    if ((per_diff < 0.0) && (per_diff > (real_lsb * -1.0)))  // this will correct for a round down from minimum period but will let a programming error go through so it is caught
        real_period = MinimumPeriod;
    return real_period;
}

// ***************************************************************************** 
// This method will calculate the clock setting that yields the most accurate
// period. Calculating full coherency is nearly impossible due to rounding 
// errors. So the routine has a notion of amount of error after 24 hours of 
// executing the target period. The digital drivers specify the maximum error 
// over 24 hours (typically the digital EPA specification). 
// The function first finds the min and max number of period steps (Period Adder) 
// within the range of the variable master clock. The routine will then iterate 
// between the highest number of period steps to the lowest looking for master 
// clock setting that is within the 24 hour budget. The first one found is 
// returned. For performance reasons the function has a timeout built in at 
// which the setting with the least 24 hour error is returned.
// This routine uses long double variables because the initial systems using 
// this routine have 39 bits of resolution on the master clock. The accumulation 
// of errors can be large without it.
int64 UTL_MasterClockValues::CalcClockTicks(long double gcd) const
{
    if ((IsVariableClockUsed() == false) || (ActiveDigitalTypes == 0))
	return 0;					// Infrastructure does not support variable master clock

    int64 idivh = int64(gcd * SpanMultiMax);		// highest number of period adder steps
    int64 idivl = int64(gcd * SpanMultiMin);		// lowest number of period adder steps
    if ((gcd >= (MinimumPeriod - 1e-15)) && (idivl < MinPeriodTicks))
	idivl = MinPeriodTicks - 1;			// protect against programming a clock value lower than the minimum period of hardware

    int64_t best = 0L;
    long double best_err = 100.0;
    int timeout = 0;
    for (int64 ii = idivh + 1; ii > idivl; ii--) {       	// rounding errors can cause us to miss the first valid setting so we add 1
        long double new_master = ii / (gcd * SpanClock); 		// effective code:	long double new_step = gcd / ii;
									// 			long double new_master = 1.0 / (new_step * SpanClock);
        int64_t ticks = (int64_t)((MaximumFrequency - new_master + HalfClockResolution) / ClockResolution);
        if (ticks >= 0) {                              	// because of addition of one in for loop initialization ticks can be negative
                                                       	// reverse computation to check for error from specified gcd
            long double master_clock_value = MaximumFrequency - (ticks * ClockResolution);
            long double rgcd = ii / (master_clock_value * SpanClock); 	// effective code:	long double rstep = 1.0 / (rfreq * SpanClock);
									// 			long double rgcd = rstep * ii;
            long double rerr = gcd - rgcd;
            if (rerr < 0.0) rerr = rerr * -1.0;        	// fast fabs
            if (rerr < (gcd * Maximum1sError)) 		// true if error is less that 24 hour limit given gcd as period (equal or smaller than fastest period)
                return ticks;
            if (rerr < best_err) {			// find best solution
                best_err = rerr;
                best = ticks;
            }
            if (++timeout > 100)                        // bail due to performance reasons
                return best;
        }
    }
    return best;
}

// ***************************************************************************** 
// This version differs from the non MTD calculation. In this calculation we cannot
// afford to protect against the MinimumPeriod because the gcd is not the lowest
// period value, it is the real gcd of the per Slice periods which can easily be
// lower than the Minimum period. In this case we want to find find a master clock
// value that programs the period gcd instead of the individuals so we can insure
// all Slices are coherent.
int64 UTL_MasterClockValues::CalcMTDClockTicks(long double gcd) const
{
    if ((IsVariableClockUsed() == false) || (ActiveDigitalTypes == 0))
	return 0;					// Infrastructure does not support variable master clock

    static bool DoDebug = false;
    int64 idivh = static_cast<int64>(gcd * SpanMultiMax);		// highest number of period adder steps
    int64 idivl = static_cast<int64>(gcd * SpanMultiMin);		// lowest number of period adder steps

    int64_t best = 0;
    long double best_err = 100.0;
    int timeout = 0;
    for (int64 ii = idivh + 1; ii >= idivl; ii--) {       	// rounding errors can cause us to miss the first and last valid setting so we add 1 to each end
        long double new_master = ii / (gcd * SpanClock); 		// effective code:	long double new_step = gcd / ii;
									// 			long double new_master = 1.0 / (new_step * SpanClock);
        int64_t ticks = static_cast<int64_t>((MaximumFrequency - new_master + HalfClockResolution) / ClockResolution);
        if (ticks < 0)
            ticks = 0;					// insures we try all possible values before giving up
        if (ticks >= FrequencyTicks)
            ticks = FrequencyTicks - 1;			// insures we try all possible values before giving up
                                                       	// reverse computation to check for error from specified gcd
        long double master_clock_value = MaximumFrequency - (ticks * ClockResolution);
        long double rgcd = ii / (master_clock_value * SpanClock); 	// effective code:	long double rstep = 1.0 / (rfreq * SpanClock);
									// 			long double rgcd = rstep * ii;
        long double rerr = gcd - rgcd;
        if (rerr < 0.0) rerr = rerr * -1.0;        	// fast fabs
	if (DoDebug) fprintf(stdout, "        Div %4" __PRI64_PREFIX "d, rerr %20.16Lfps, ticks %" __PRI64_PREFIX "d\n", ii, rerr * 1.0e12, ticks);//32_to_64_porting
        if (rerr < (gcd * Maximum1sError)) { 		// true if error is less that 24 hour limit given gcd as period (equal or smaller than fastest period)
            if (DoDebug) fprintf(stdout, "    MinError: CalcMTDClockTicks(%20.16Lfns) - rerr %20.16Lfps, ticks %" __PRI64_PREFIX "d\n", gcd * 1.0e9, rerr * 1.0e12, ticks);//32_to_64_porting
            return ticks;
        }
        if (rerr < best_err) {			// find best solution
            best_err = rerr;
            best = ticks;
        }
        if (++timeout > 100) {                  // bail due to performance reasons
            if (DoDebug) fprintf(stdout, "    Timeout: CalcMTDClockTicks(%20.16Lfns) - rerr %20.16Lfps, ticks %" __PRI64_PREFIX "d\n", gcd * 1.0e9, best_err * 1.0e12, best);//32_to_64_porting
            return best;
        }
    }
    if (DoDebug) fprintf(stdout, "    AtEnd: CalcMTDClockTicks(%20.16Lfns) - rerr %20.16Lfps, ticks %" __PRI64_PREFIX "d\n", gcd * 1.0e9, best_err * 1.0e12, best);//32_to_64_porting
    return best;
}

// ***************************************************************************** 
// This method will work through a set of periods and find a subset of those 
// periods that result in a GCD greater than or equal to the minimum period 
// defined by the drivers. The way it does it is by comparing the GCD of every 
// set of two periods and finding the lowest period value with the most number 
// of counterpart period GCDs above or equal to the minimum period.  Once that 
// pick has been made the algoritm will start with the pick and attempt to add 
// additional periods and any addition that results in a GCD higher than or 
// equal to the minimum period will be kept. The resulting GCD will be 
// submitted as the answer.
int64 UTL_MasterClockValues::FindMostPeriodsSolved(int num_periods, long double *periods) const
{
    if ((IsVariableClockUsed() == false) || (ActiveDigitalTypes == 0))
	return 0;					// Infrastructure does not support variable master clock
    if ((num_periods < 1) || (periods == NULL))
	return 0;					// Parameter checking
    int ii, zz;
    int pick = -1, ngood = 0;
    std::vector<long double> fperiods(num_periods);
    for (ii = 0; ii < num_periods; ii++) {
        fperiods[ii] = (periods[ii] > 0.0) ? periods[ii] : MinimumPeriod;
        while((fperiods[ii] + 1e-18) < MinimumPeriod)
            fperiods[ii] *= 2.0;
    }
    for (ii = 0; ii < num_periods; ii++) {
        int res_cnt = 1;				// one for this period
        for (zz = 0; zz < num_periods; zz++) {
            if (zz != ii) {
                long double gcd = PeriodGCD(fperiods[ii], fperiods[zz]);
                if (gcd >= MinimumPeriod)
                    res_cnt++;
            }
        }
        if (res_cnt > ngood) {
            pick = ii;
            ngood = res_cnt;
        }
        else if ((res_cnt == ngood) && (fperiods[ii] < fperiods[pick]))
            pick = ii;
    }
    if (pick >= 0) {
        long double gcd = fperiods[pick];
        for (ii = 0; ii < num_periods; ii++) {
            if (ii != pick) {
                long double next_try = PeriodGCD(gcd, fperiods[ii]);	// attempt adding this period
                if ((next_try + 1e-18) >= MinimumPeriod)		// rounding errors can happen
                    gcd = next_try;
            }
        }
        while((gcd + 1e-18) < MinimumPeriod)
            gcd *= 2.0;
        return CalcClockTicks(gcd);			// this routine calculates the clock position
    }
    return 0;						// shouldn't happen but this is defensive programming
}

// ***************************************************************************** 
// This method is a multiple point version of CalcMTDClockTicks(). A period value
// that is foriegn to others in a set can cause the GCD to be too small to compute
// accurately because it intersects the resolution of the Span value. To work around
// this we remove all values that are multiples of others in the set and test the
// remaining set to find the master clock setting the resolves the most number of
// periods in the overall set. Then find the best solution based on the critia below.
int64 UTL_MasterClockValues::FindMostMTDPeriodsSolved(int num_gcds, long double *gcds) const
{
    if ((IsVariableClockUsed() == false) || (ActiveDigitalTypes == 0))
	return 0;					// Infrastructure does not support variable master clock
    if ((num_gcds < 1) || (gcds == NULL))
	return 0;					// Parameter checking
    static bool DoDebug = false;			// This should be left in the false setting
    int ii, zz;

    if (DoDebug) {
        fprintf(stdout, "    FindMostMTDPeriodsSolved(%d", num_gcds);
        for (ii = 0; ii < num_gcds; ii++)
            fprintf(stdout, ",%16.12Lfns", gcds[ii] * 1.0e9);
        fprintf(stdout, ")\n");
    }
	// Reduce the set of gcds to just the prime gcds
    std::vector<long double> prime_gcds;		// minimum set of gcds
    std::vector<int> num_gcds_per;			// number of overall gcds this value represents
    std::vector<int> prime_loc(num_gcds, -1);		// index in prime gcds for this gcd
    for (ii = 0; ii < num_gcds; ii++) {
        if (prime_loc[ii] < 0) {
            long double gcd = gcds[ii];
            int loc = prime_gcds.size();
            prime_loc[ii] = loc;
            int num_gcds = 1;
            for (int zz = ii + 1; zz < num_gcds; zz++) {
                if (prime_loc[zz] < 0) {
                    if (PeriodGCD(gcd, gcds[zz]) == gcd) {
                        prime_loc[zz] = loc;
                        num_gcds++;
                    }
                    if (PeriodGCD(gcd, gcds[zz]) == gcds[zz]) {	// this one is gcd of ref
                        gcd = gcds[zz];
                        prime_loc[zz] = loc;
                        num_gcds++;
                    }
                }
            }
            prime_gcds.push_back(gcd);
            num_gcds_per.push_back(num_gcds); 
            if (DoDebug)
                fprintf(stdout, "        gcd %16.12Lfns represents %d gcds\n", gcd * 1.0e9, num_gcds);
        }
    }
	// collect all the tick values
    std::vector<std::set<int64_t> > tick_steps(prime_gcds.size());
    std::set<int64_t>::iterator it1;
    long double half_span = 1.0 / (SpanMultiMax * 2.0);
    for (ii = 0; ii < prime_gcds.size(); ii++) {
        long double gcd = prime_gcds[ii];
        int64 idivh = static_cast<int64>((gcd * SpanMultiMax) + half_span);	// highest number of period adder steps, half_span does round
        int64 idivl = static_cast<int64>(gcd * SpanMultiMin);		// lowest number of period adder steps
        if (DoDebug) fprintf(stdout, "    Index %2d: DivL %" __PRI64_PREFIX "d, DivH %" __PRI64_PREFIX "d\n", ii, idivl, idivh);
        if ((idivh - idivl) >= 64)
            idivl = idivh - 63;					// performance - too many choices
        int offs = ((idivh - idivl) > 2) ? 0 : 1;
        for (int64 zz = idivh + offs; zz >= idivl; zz--) {
            long double new_master = zz / (gcd * SpanClock); 		// effective code:	long double new_step = gcd / ii;
									// 			long double new_master = 1.0 / (new_step * SpanClock);
            int64_t ticks = static_cast<int64_t>((MaximumFrequency - new_master + HalfClockResolution) / ClockResolution);
            if (ticks < 0)
                ticks = 0;
            if (ticks >= FrequencyTicks)
                ticks = FrequencyTicks - 1;
            tick_steps[ii].insert(ticks);
        }
        if (DoDebug) {
            fprintf(stdout, "        Prime gcd %16.12Lfns has %2zd tick settings: ", gcd * 1.0e9, tick_steps[ii].size());
            bool first = true;
            for (it1 = tick_steps[ii].begin(); it1 != tick_steps[ii].end(); ++it1)
                if (first) {
                    fprintf(stdout, "%" __PRI64_PREFIX "d", *it1);//32_to_64_porting
                    first = false;
                }
                else
                    fprintf(stdout, ",%" __PRI64_PREFIX "d", *it1);//32_to_64_porting
            fprintf(stdout, "\n");
        }
    }
	// see if a common clock tick can be found for each prime
    std::map<int, std::set<int64_t> > num_common;
    std::set<int64_t> ticks_done;
		// sort common usage across primes
    bool ldone1 = false;
    for (ii = 0; ii < prime_gcds.size(); ii++) {
        if (ldone1)
            break;				// early termination
        for (it1 = tick_steps[ii].begin(); it1 != tick_steps[ii].end(); ++it1) {
            if (ticks_done.find(*it1) == ticks_done.end()) {
                int cnt = num_gcds_per[ii];
                for (zz = ii + 1; zz < prime_gcds.size(); zz++)
                    if (tick_steps[zz].find(*it1) != tick_steps[zz].end())
                        cnt += num_gcds_per[zz];
                ticks_done.insert(*it1);
                num_common[num_gcds - cnt].insert(*it1);	// Minimum index is needed to get most common and lowest ticks at beginning of sort
                if (DoDebug)
                    fprintf(stdout, "             ticks %" __PRI64_PREFIX "d has %d common prime gcds\n", *it1, cnt);
                if ((cnt == num_gcds) && (num_common[num_gcds - cnt].size() > 2)) {	// Early termination, number of ticks that resolve all periods is greater than 3
                    ldone1 = true;
                    break;
                }
            }
        }
    }
	// work through the ticks with the most common to find the one with the best resolution for the periods
	// The criteria in order of precedence is:
	// 	1) First setting with maximum error of each individual gcd within 24 hour specification
	// 	2) Setting with minimum error for all gcds
    int64_t best = 0;
    long double best_err = 100.0;
    std::map<int, std::set<int64_t> >::iterator it2;
    for (it2 = num_common.begin(); it2 != num_common.end(); ++it2) {	// since top precedence breaks down to most periods with min error, start with most sharing same ticks
        for (it1 = it2 -> second.begin(); it1 != it2 -> second.end(); ++it1) {
            int64_t ticks = *it1;
            long double master_clock_value = MaximumFrequency - (ticks * ClockResolution);
            long double rstep = 1.0 / (master_clock_value * SpanClock);
            long double half_step = rstep / 2.0;			// used for rounding
            int num_within_24h_spec = 0;
            long double sum_of_errs = 0.0;
            for (ii = 0; ii < num_gcds; ii++) {
                int nsteps = static_cast<int>((gcds[ii] + half_step) / rstep);
                long double rgcd = rstep * nsteps;
                long double rerr = gcds[ii] - rgcd;
                if (rerr < 0.0) rerr = rerr * -1.0;        	// fast fabs due to avoidance of the function call
                if (DoDebug) fprintf(stdout, "        ticks %20" __PRI64_PREFIX "d: num_common %3d, gcd %20.16Lfns, nsteps %10d, rgcd %20.16Lfns, rerr %20.16Lfps\n", ticks, num_gcds - it2 -> first, gcds[ii] * 1.0e9, nsteps, rgcd * 1.0e9, rerr * 1.0e12);//32_to_64_porting
                if (rerr < (gcds[ii] * Maximum1sError)) 	// true if error is less that 24 hour limit given gcd as period (equal or smaller than fastest period)
                    num_within_24h_spec++;
                else
                    sum_of_errs += rerr;
            }
            if (num_within_24h_spec == num_gcds) {
                if (DoDebug)
                    fprintf(stdout, "    Found all within Spec - ticks %" __PRI64_PREFIX "d\n", ticks);
                return ticks;				// First precedence condition
            }
            if (sum_of_errs < best_err) {
                best = ticks;
                best_err = sum_of_errs;
                if (DoDebug)
                    fprintf(stdout, "     NumWithinSpec %2d, SumOfErrs %20.16Lfps, ticks %" __PRI64_PREFIX "d\n", num_within_24h_spec, best_err * 1.0e12, best);
            }
        }
    }
    if (DoDebug)
        fprintf(stdout, "     Final: SumOfErrs %20.16Lfps, ticks %" __PRI64_PREFIX "d\n", best_err * 1.0e12, best);//32_to_64_porting
    return best;
}

// ***************************************************************************** 
// This method takes a set of periods and finds the GCD for the set. If that 
// GCD is less than the tester minimum period a more complex algorithm is called 
// to find the best subset of periods that have a GCD greater than or equal to 
// the minimum period.
int64 UTL_MasterClockValues::SolvePeriods(int num_periods, long double *periods) const
{
    if ((IsVariableClockUsed() == false) || (ActiveDigitalTypes == 0))
	return 0;					// Infrastructure does not support variable master clock

    if ((num_periods > 0) && (periods != NULL)) {	// possible that this will be called with nothing
        long double gcd = periods[0];
        for (int ii = 1; ii < num_periods; ii++)
            gcd = PeriodGCD(gcd, periods[ii]);
        if ((gcd + 1e-18) >= MinimumPeriod)		// rounding errors can happen
            return CalcClockTicks(gcd);			// this routine calculates the clock position
        else if (num_periods == 1) {
            while((gcd + 1e-18) < MinimumPeriod)
                gcd *= 2.0;
            return CalcClockTicks(gcd);
        }
        return FindMostPeriodsSolved(num_periods, periods);
    }
    return 0;                                           // default to fastest master clock
}

// ***************************************************************************** 
// This routine differs from the one above in that it uses the MTD versions of
// the lower level methods.
int64 UTL_MasterClockValues::SolveMTDPeriods(int num_gcds, long double *gcds) const
{
    if ((IsVariableClockUsed() == false) || (ActiveDigitalTypes == 0))
	return 0;					// Infrastructure does not support variable master clock

    if ((num_gcds > 0) && (gcds != NULL)) {	// possible that this will be called with nothing
        if (num_gcds == 1)
            return CalcMTDClockTicks(gcds[0]);
        long double gcd = gcds[0];
        for (int ii = 1; ii < num_gcds; ii++)
            gcd = PeriodGCD(gcd, gcds[ii]);
        long double span_value = 1.0 / SpanMultiMax;	// This should be the smallest value of the LSB for the active digital
        if ((gcd + 1e-18) >= (span_value * 48.0))	// It is safe to use this calculation if gcd is atleast 48 times the LSB
            return CalcMTDClockTicks(gcd);		// this routine calculates the clock position
        return FindMostMTDPeriodsSolved(num_gcds, gcds);
    }
    return 0;                                           // default to fastest master clock
}

// ***************************************************************************** 
// This method is used to cache the currently active master clock setting so
// the software executes only when it changes.
bool UTL_MasterClockValues::SetActiveMasterClock(double clock_ticks)
{
    bool ret = InitActiveMasterClock | (clock_ticks != ActiveMasterClock);
    if (ret == true) {
	ActiveMasterClock = clock_ticks;
	InitActiveMasterClock = false;
    }
    return ret;
}

// ***************************************************************************** 

long double UTL_MasterClockValues::GetActiveClockPeriodRatio() const
{
    if (IsVariableClockUsed()) {
	return MaximumFrequency / (MaximumFrequency - (ActiveMasterClock * ClockResolution));
    }
    return 1.0;
}

long double UTL_MasterClockValues::GetActiveClockFrequencyRatio() const
{
    if (IsVariableClockUsed())
	return (MaximumFrequency - (ActiveMasterClock * ClockResolution)) / MaximumFrequency;
    return 1.0;
}

// ***************************************************************************** 

void UTL_MasterClockValues::SetActiveDigitalTypes(int types)
{
    if (types != ActiveDigitalTypes) {
	ActiveDigitalTypes = types;
	Resolve();
    }   
}

// ***************************************************************************** 

int UTL_MasterClockValues::GetHWTypeIndex(int hwtype) const
{
    for (int ii = 0; ii < (sizeof(HWTypeLU)/sizeof(HWTypeLU[0])); ii++) {
        if (HWTypeLU[ii] < 0)
	    return -1;
	if (HWTypeLU[ii] == hwtype)
	    return ii;
    }
    return -1;
}

// ***************************************************************************** 

int UTL_MasterClockValues::GetDigitalTypeLocation(int hwtype) const
{
    int hwtype_index = GetHWTypeIndex(hwtype);
    if (hwtype_index >= 0) {
	int hwtype_mask = 1 << hwtype_index;
	for (int ii = 0; ii < NumberDigitalTypes; ii++)
	    if (DigitalTypes[ii] & hwtype_mask)
		return ii;
    }
    return -1;
}

// ***************************************************************************** 

int UTL_MasterClockValues::ObtainHWTypeIndex(int hwtype)
{
    if (hwtype >= 0) {
        for (int ii = 0; ii < (sizeof(HWTypeLU)/sizeof(HWTypeLU[0])); ii++) {
            if (HWTypeLU[ii] < 0) {
    	    	HWTypeLU[ii] = hwtype;
    	    	return ii;
	    }
	    if (HWTypeLU[ii] == hwtype)
	    	return ii;
	}
    }
    return -1;
}

// ***************************************************************************** 
// This method does a fast GCD of floating point numbers. This operation is
// typically done on integers. Doing it with floating point numbers can lead
// to accumulated errors. This is why the routine is using long double
// values and removes half the accumulated error at the end. This is not a 
// general GCD routine because it contains early termination based on how it 
// is used.
long double UTL_MasterClockValues::PeriodGCD(long double f1, long double f2) const
{
    long double aa = (f1 < f2) ? f1 : f2;
    long double bb = (f1 < f2) ? f2 : f1;
    if (aa == 0.0)
        return aa;
    while (bb > 1e-22) {			// Want to close to zero but not zero
        long double rem = fmodl(aa, bb);
        aa = bb;
        bb = rem;
        if (aa < MinimumPeriod8)                // early bail for performance reasons
            return aa;
    }
    return aa + (bb / 2.0);
}
