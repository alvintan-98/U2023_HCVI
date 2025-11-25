// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED
//
// Author: Ivy Chow
// Module: TestProg.hxx
// Created: Sept 26, 1990
// Description:
//     This file defines Test Program object data and member functions 
// History:
//     02-01-94  vas  Added EV_TP_NT_CONFIG for tester hardware config update 

#ifndef TESTPROG_HXX
#define TESTPROG_HXX

//    02-01-94  vas  Added EV_TP_NT_CONFIG for tester hardware config update
//    9/06/95 -mpb- Added EVG_ChangeFlags EV_LB_QUESTION and EV_FOCUS_CAL_DIRTY
//                  for focus calibration.
//    9/20/95  jwy Added cal_id allocator
//    09/05/96  VG   LTXtr07587, added EV_TP_NT_WAFERMAP, EV_TP_NT_BINMAP
//    03/10/98  RST  LTXtr04496, Added member function in EV_TestProg to notify
//                   a tool of specific ev_type.
//    04/14/98  RST  LTXtr20467, added EV_TP_NT_PROFILER -- for notifying when
//                   done transferring the profiler.
//    04-21-98  vas  Added capacitance calibration flag (SPR LTXtr05919)
//    04-23-98  vas  Added capacitance calibration adapterboard name (SPR LTXtr05919)
//    08-10-98  jcp  Added GenerateStateNotification pointer so different processes can generate notifications.
//    09-05-98  vas  Added GetLastDlogBits() (SPR LTXun00036)
//    09-17-98  VG   Added profiler stuff LTXun00311
//    02-16-99  RST  Added structure for EVSO description.
//    08-20-99  RST  change exec_fp[xx] to get_execfp( xx ) because of possible
//                   NULL pointer.
//    09-29-99  vas  Added diagnostic test program identification (SPR LTXun06519)
//    10-06-99  vas  Revised diagnostic test program identification (SPR LTXun06519)
//    03-14-00  RST  Adding ev_PgidCacheHolder into TestProg so it only has one
//                   instance of it
//    09-09-02  mem  LTXun23173  When adding a thread a Bad Window error occurs 
//    08/31/06   JT  Rename Decision Table to Limit Table
//    03/08/07  RST  Adding MainBackgroundResults variable to test prog       
//    05/25/07  RST  Adding SessionType variable to test prog, default is CADENCE_SESSION_TYPE

#include <set>
#include <stdio.h>
#include <tr_typedefs.h>
#include <array_typedefs.hxx>
#include <symtab.hxx>
#include <hwoint.hxx>
#include <EVO_PTConstraint.hxx>
#include <IntStack.hxx>
#include <EVO_Trigger.hxx>
#include <PrimitiveArrays.hxx>
#include <Chrptr1dArray.hxx>
#include <EVO_Option.hxx>
#include <TestIdTable.hxx>
#include <expr.hxx>
#include <PatternLabels.hxx>
#include <ev_timer.hxx>
#include <TestId.hxx>
#include <DLMid_internal.hxx>
#include <SharedString.hxx>
#include <ev_enum.hxx>
#include <Calibration.hxx>
#include <MasterCellList.hxx>
#include <EVO_CalId.hxx>
#include <TPA_ChangeFlag.hxx>
#include <exec_io.hxx>
#include <Multisite.hxx>
#include <NewFlow.hxx>
#include <EV_Attr.hxx>
#include <TestProgData.hxx>
#include <evxa/EVX_Types.hxx>
#include <dll_description.hxx>
#include <ev_SiteConfig.hxx>
#include <StatusData.hxx>
#include <ev_PinResourceFlags.hxx>
#include <EVResource.hxx>
#include <EV_Comm.hxx>
#include <MemoryPageDescriptor.hxx>
#include <Segments.hxx>
#include <PinAttr.hxx>
#include <UnitTestInfo.hxx>
#include <UTLObjectAccess.hxx>
#include <EV_BasePeriodSpec.hxx>
#include <WFFormats.hxx>
#include <EVO_AliasMap.hxx>
#include <stack>
#include <../UNO_FormatSet.h>
#include <EV_GlobalExprTable.hxx>

void TR_SwitchTestProgram(int progno = -1);
void TR_DelTestProgram( int progno);
extern void EV_BreakPoint (const char *name);

typedef enum { CADENCE_TP = 0 , CADENCE_VTI }CadenceFileType ;

#define EV_TP_SUCCESS    0
#define EV_TP_FAIL       1
#define EV_TP_CACHE      2
#define EV_TP_BRIDGE     3

#define EV_TP_GLOBAL_REC_NAME		"evTP"
#define EV_TP_UNISON_REC_NAME		"Unison"
#define EV_TP_CONFIG_REC_NAME		"evConfig"
#define EV_TP_RUNTIME_REC_NAME		"evRT"
#define EV_TP_DLOG_FILTER_NAME		"DlogFilter"
#define EV_TP_DLOG_PREFIX_NAME		"Dlog"
#define EV_TP_GLOBAL_DLOG_BIT_POS	31
#define EV_TP_DLOG_JAM_ALL_EXPR		-3
#define EV_TP_DLOG_JAM_USER_EXPR	-2
#define EV_TP_DLOG_JAM_GLOBAL_EXPR	-1

#define EV_RES_SETUP_DEF		0x100
#define EV_RES_CONN_DEF			0x200
#define EV_RES_DISCON_DEF		0x400

class   UTL_BurstLoader;
class	EVO_Pin;
class 	PackagePin;
class   ExternalAccessObject;
class   ExecutionContextSet;
class   SegmentContextSet;
class   EV_TestProg;
class   TranslationPath;
class   TranslationObj;
class   GenerateStateNotification;
class   TestheadConnection;
class   ProgramControl;
class   dcv_DNTTester;
class UTL_ApplLibSearchPath;
class UTL_BreakpointSet;
class UTL_BreakpointCore;
class   UTL_UTestBlockClipboard;

enum EV_RUNMODE
{
    EV_TP_LOAD,
    EV_TP_TEST,
    EV_TP_RETEST
};

enum EV_EXECMODE
{
    EV_EX_SINGLE,	/* Test program execute single run */
    EV_EX_LOOP,		/* Test program execute infinite run */
    EV_EX_LOOPN		/* Test program execute N times */
};

enum EV_FAILMODE
{
    EV_FAIL_STOP,	/* Test program stop when first fail occurred */
    EV_FAIL_CONTINUE	/* Test program continue whenever fail occurred */
};

enum EV_TP_NOTIFY_TY
{
    EV_TP_NT_LOADBOARD,
    EV_TP_NT_FLOW,
    EV_TP_NT_TRIG,
    EV_TP_NT_QDIAG,
    EV_TP_NT_PATLOAD,
    EV_TP_NT_ENDPATLOAD,
    EV_TP_NT_BREAK,
    EV_TP_NT_COUNTER,
    EV_TP_NT_DEBUG_UPDATE,
    EV_TP_NT_STARTCAL,
    EV_TP_NT_ENDCAL,
    EV_TP_NT_RESET,
    EV_TP_NT_START,
    EV_TP_NT_STARTRESOLVE,
    EV_TP_NT_ENDRESOLVE,
    EV_TP_NT_STOP,
    EV_TP_NT_SHOW_STATE,
    EV_TP_NT_TESTID,
    EV_TP_NT_START_CT_LINK,
    EV_TP_NT_END_CT_LINK,
    EV_TP_NT_CONFIG,			/* tester hardware config update is done */
    EV_TP_NT_SERIAL,
    EV_TP_NT_WAFERMAP,   // LTXtr07587 BinMap does not reflect the newly activated BinMap.
    EV_TP_NT_BINMAP,     // LTXtr07587 also.  9-5-96 VG
    EV_TP_NT_PROFILER,   // LTXtr20467 -- for notify when done transferring.
    EV_TP_NT_PATTERNMAP,
    EV_TP_NT_LIMITTABLE,
    EV_TP_NT_STARTLIBCOMPILE,
    EV_TP_NT_ENDLIBCOMPILE,
    EV_TP_NT_STARTSUBFLOWDESTROY,
    EV_TP_NT_ENDSUBFLOWDESTROY,
    EV_TP_NT_STARTPATCOMPILE,
    EV_TP_NT_ENDPATCOMPILE,
    EV_TP_NT_STARTBATCH, // MEM 146032 01-15-2013 - indicate that a bunch of related message may be coming
    EV_TP_NT_ENDBATCH,  // MEM 146032 01-15-2013 - indicate that the end of the related messages have been sent
    EV_TP_NT_DEBUG_LOG
};

//128222 reset event signatures tags for ControlNotifies
enum eResetTags  
{
 eRESET_EVTC_SRT,  // start of evtc_reset
 eRESET_EVTC_END1, // end of block, non-envision session -should never happen 
 eRESET_EVTC_END2, // end of block, already got reset request -should not happen
 eRESET_EVTC_END3, // Got a reset request while the program is not running, executing on_reset flow
 eRESET_EVTC_END4, // end of block, Special Case 0: Execution thread itself requested reset, evtc_exec_dying
 eRESET_EVTC_END5, // end of block, Special Case 1: execution thread is blocked on getting user response from errorTool
 eRESET_EVTC_END6, // end of block, Special Case 2: execution is blocked by dataviewer stdin
 eRESET_EVTC_END7, // end of block, User request reset while the execution thread has terminated or crashed
 eRESET_EVTC_END8, // end of block, execution thread has seen the reset flag and finished reset already, if so, just stop
 eRESET_EVTC_END9, // end of block, execution thread crashed or terminated itself
 eRESET_EVTC_END0, // end of evtc_reset()
 eRESET_FR_SRT,    // start of FinishReset
 eRESET_FR_END,    // end of FinishReset
 eRESET_ASYNC_SRT  // in async_signal_handler, Doing automatic reset when execution crashed
}; 

const char* ev_GetProfilerModeStr( EVX_PROFILER_MODE the_mode );

#define TOTAL_FUNC_KEYS     EVOF_LAST_EVENT + 5  /* 2-16-95 VG */

enum func_key_index
{
    TEST_KEY		   = 0,
    RESET_KEY		   = 1,
    START_ENTRY_KEY	   = 2,
    RESTART_ENTRY_KEY	   = 3,
    LOAD_ENTRY_KEY	   = 4,
    UNLOAD_ENTRY_KEY	   = 5,
    RESET_ENTRY_KEY	   = 6,
    HALT_ENTRY_KEY	   = 7,
    POWERDOWN_ENTRY_KEY	   = 8,
    BEGINLOT_ENTRY_KEY	   = 9 ,
    ENDLOT_ENTRY_KEY	   = 10,
    DEBUG_ENTRY_KEY	   = 11,
    GPIBSRQ_ENTRY_KEY	   = 12,
    INITFLOW_ENTRY_KEY	   = 13,
    AFTERBIN_ENTRY_KEY	   = 14,
    WAFER_START_ENTRY_KEY  = 15,
    WAFER_END_ENTRY_KEY	   = 16,
    BIN_OVERFLOW_ENTRY_KEY = 17,
    USR0_ENTRY_KEY	   = 18,
    USR1_ENTRY_KEY	   = 19,
    USR2_ENTRY_KEY	   = 20,
    USR3_ENTRY_KEY	   = 21,
    USR4_ENTRY_KEY	   = 22,
    USR5_ENTRY_KEY	   = 23,
    USR6_ENTRY_KEY	   = 24,
    USR7_ENTRY_KEY	   = 25,
    USR8_ENTRY_KEY	   = 26,
    USR9_ENTRY_KEY	   = 27
};

enum ot_dialog_boxes  // added 10-5-93 VG
{
   EV_OTD_SUMMARY = 0,
   EV_OTD_COMMENTS ,
   EV_OTD_LOT ,
   EV_OTD_COUNTERS ,
   EV_OTD_PERFORMANCE ,
   EV_OTD_USERMODE ,
   EV_OTD_TRIGGER ,
   EV_OTD_DATALOG ,
   EV_OTD_OUTPUT ,
   EV_OTD_TESTID ,
   EV_OTD_TEST_OPTIONS ,
   EV_OTD_ADAPTERBOARD ,
   EV_OTD_FLOW ,
   EV_OTD_SPARE1 ,
   EV_OTD_SPARE2 ,
   EV_OTD_SPARE3
};

enum EV_DIAG_PROG_MODE
{
    EV_DEVICE_PROG,     	// normal user test program
    EV_CHECKER_PROG,		// Diagnostic checker program
    EV_VER_PROG,		// Verification program
    EV_SUPPORT_DIAG,		// Diagnostic using the normal system software
    EV_DIAG_PROG,       	// Diagnostic program that controls everything
    EV_DIAG_PROG_TWO_CONTEXT,   // Diagnostic program with TPA context for second test head
    UDSBoardUser,
    UDSEngDev,
    UDSHeadlinePresent,         // Unison-UDS is present in the ASCII head line
    EV_MAX_PROG_TYPE
};

const char *ev_EV_DIAG_PROG_MODE_toName (EV_DIAG_PROG_MODE);

enum EV_DomainErrorKey {
    EV_ONLY_ONE_REF_DOMAIN,
    EV_NUM_DOMAIN_LIMIT,
    EV_DOMAIN_PIN_CONFLICT
};

enum EV_SummaryType
{
    PRODUCTION_TYPE,
    ILQA_TYPE,
    COMBINED_TYPE
};

// Following strings define the command name field of FuncKey array
// These strings show up on ot function key setup menu
#define TEST_KEY_STR               "Test"
#define RESET_KEY_STR              "Reset"
#define START_ENTRY_KEY_STR        "Start Entry"
#define RESTART_ENTRY_KEY_STR      "Restart Entry"
#define LOAD_ENTRY_KEY_STR         "Load Entry"
#define UNLOAD_ENTRY_KEY_STR       "Unload Entry"
#define RESET_ENTRY_KEY_STR        "Reset Entry"
#define HALT_ENTRY_KEY_STR         "Halt Entry"
#define POWERDOWN_ENTRY_KEY_STR    "Powerdown Entry"
#define BEGINLOT_ENTRY_KEY_STR     "Beginlot Entry"
#define ENDLOT_ENTRY_KEY_STR       "Endlot Entry"
#define DEBUG_ENTRY_KEY_STR        "Debug Entry"
#define GPIBSRQ_ENTRY_KEY_STR      "GPIB Srq Entry"
#define INITFLOW_ENTRY_KEY_STR     "InitFlow Entry"
#define AFTERBIN_ENTRY_KEY_STR     "AfterBin Entry"
#define WAFER_START_ENTRY_KEY_STR  "WaferStart Entry"
#define WAFER_END_ENTRY_KEY_STR    "WaferEnd Entry"
#define BIN_OVERFLOW_ENTRY_KEY_STR "BinOverflow Entry"
#define USR0_ENTRY_KEY_STR         "User0 Entry"
#define USR1_ENTRY_KEY_STR         "User1 Entry"
#define USR2_ENTRY_KEY_STR         "User2 Entry"
#define USR3_ENTRY_KEY_STR         "User3 Entry"
#define USR4_ENTRY_KEY_STR         "User4 Entry"
#define USR5_ENTRY_KEY_STR         "User5 Entry"
#define USR6_ENTRY_KEY_STR         "User6 Entry"
#define USR7_ENTRY_KEY_STR         "User7 Entry"
#define USR8_ENTRY_KEY_STR         "User8 Entry"
#define USR9_ENTRY_KEY_STR         "User9 Entry"

// Following strings define the keysym field of FuncKeyRec struct
// String names are highly dependent on /usr/include/X11/keysymdef.h
// For a new release of X11, if keysymdef.h is changed,
// ot_func_key.cxx, ot_screen.cxx, ev_funckey.cxx and this file need to be changed too.

#define EV_XK_F1_STR  "F1"
#define EV_XK_F2_STR  "F2"
#define EV_XK_F3_STR  "F3"
#define EV_XK_F4_STR  "F4"
#define EV_XK_F5_STR  "F5"
#define EV_XK_F6_STR  "F6"
#define EV_XK_F7_STR  "F7"
#define EV_XK_F8_STR  "F8"
#define EV_XK_F9_STR  "F9"
#define EV_XK_F10_STR "F10"
#define EV_XK_L1_STR  "L1"
#define EV_XK_L2_STR  "L2"
#define EV_XK_L3_STR  "L3"
#define EV_XK_L4_STR  "L4"
#define EV_XK_L5_STR  "L5"
#define EV_XK_L6_STR  "L6"
#define EV_XK_L7_STR  "L7"
#define EV_XK_L8_STR  "L8"
#define EV_XK_L9_STR  "L9"
#define EV_XK_L10_STR "L10"
#define EV_XK_R1_STR  "R1"
#define EV_XK_R2_STR  "R2"
#define EV_XK_R3_STR  "R3"
#define EV_XK_R4_STR  "R4"
#define EV_XK_R5_STR  "R5"
#define EV_XK_R6_STR  "R6"
#define EV_XK_R7_STR  "R7"
#define EV_XK_R8_STR  "R8"
#define EV_XK_R9_STR  "R9"
#define EV_XK_R10_STR "R10"
#define EV_XK_R11_STR "R11"
#define EV_XK_R12_STR "R12"
#define EV_XK_R13_STR "R13"
#define EV_XK_R14_STR "R14"
#define EV_XK_R15_STR "R15"

const int ev_NoWaferCoord = -32768;	/* This coincides with the value STDF uses. See Bill Kordes (DVO 5/10/94) */

/* ***************************************************************************** */

union EVs_MaskCatPair {
    struct {
    	unsigned int CatNum :	16;
    	unsigned int MaskID :	15;
    	boolean Valid : 	 1;
    } Bits;
    unsigned int Word;

    void Init()				{ Word = 0; }
    void Set(int cat, int mask)		{ Bits.CatNum = cat; Bits.MaskID = mask; Bits.Valid = TRUE; }
};

/* ***************************************************************************** */

enum EVc_ProgramConfigType {
    EVc_PC_AutoCal,		/* Use Autocal or original focus cal model */
    EVc_PC_ResolveAll,		/* Use ResolveAllTiming or original resolve model */
    EVc_PC_LastConfig
};

enum EVc_ProgramConfigState {
    EVc_PC_DefaultState,	/* Field is defaulted to the defined condition */
    EVc_PC_ForcedState		/* Field is forced to the defined condition */
};

enum EVc_ProgramConfigOnOff {
    EVc_PC_Enabled,
    EVc_PC_Disabled
};

class EVc_ProgramConfigList {
    public:
	EVc_ProgramConfigList();
	EVc_ProgramConfigList(const EVc_ProgramConfigList &);
	~EVc_ProgramConfigList();

	EVc_ProgramConfigList &operator = (const EVc_ProgramConfigList &);

			/* for run-time software, the EVc_ProgramConfigType
			   enum can be used for the field parameter in the
			   services below. */
			/* Set the value of a field */
	void SetFieldValue(int field, int value);

			/* This should only be called by the system software */
	void ReadDefaults();
    private:
	IntArray List;
};


/* ***************************************************************************** */

struct FuncKeyRec
{
    sm_chrptr command;
    sm_chrptr keysym;
    sm_chrptr key_comment;
    int keycode;
} ;



struct EV_LOTSTATUS
{
	EV_LOT_TEST test;
	EV_LOT_BURN burn;
};

// The EVG_ModeControls enum is used to add mode controls to enVision. If adding a control here you
// will also need to update the EVG_ModeDefs 'C' struct in /vobs/src/4gl/class/symtab/TestProg.cxx.
// The mode controls are stored into the TestProg clause of the eva once they are set. The customer
// can change them from the FlowTool. The default values of the mode controls can be configured
// using /opt/ltx/site/options.cfg in the mode_controls section (delimted by brackets). The state
// of each is viewable from the FlowTool and also editable if the force bit has not been set. Use the 
// CheckModeControl and SetModeControl methods below to control the state of these controls.

enum EVG_ModeControls {	        // default token force token
    EVG_VerifyBin,              // verify_bin    force_verify_bin
    EVG_NoWaferIncrement,       // disable_wafer_increment force_disable_wafer_increment
    EVG_NumModeControls,		// end of array
    // clang++ support: CheckModeControl compares a value of this enum to '32'
    // which would otherwise always return true
    EVG_MAX_MODE_CONTROLS = 32
};

// The EVG_UserControls enum is used to add behavior controls to Unison. If adding a control here you
// will also need to update the EVG_UserDefs 'C' struct in /vobs/src/4gl/class/symtab/TestProg.cxx.
// These controls are not stored with the program. They are sourced from local_options.cfg in the una
// directory at the highest precedence then /opt/ltx/site/options.cfg at the second precedence using
// the user_controls section. The state of each is viewable from FlowTool.
// Use the CheckUserControl method below to test the state of a specified EVG_UserControls enum.

enum EVG_UserControls {			      // default token
    EVG_DisableSingleCPUCheck,		      // disable_single_cpu_check
    EVG_DPIN96EnablePFonTP1,                  // dpin96_enable_pf_on_tp1
    EVG_EnableVi1xVis16PrepareWaveformForce0Fix,  // enable_vi1x_vis16_prepare_waveform_force_0_fix
    EVG_DisableLotStartTimeFix,                   // disable_lot_start_time_fix
    EVG_DisableHdviMeasureIRangeFix,              // disable_hdvi_measure_irange_fix
    EVG_DisablePhasedFixtureCalibration,       // disable phased fixture calibration, this is a temporary control which will be removed in the next major release
    // clang++ support: CheckUserControl compares a value of this enum to '32'
    // which would otherwise always return true
    EVG_MAX_USER_CONTROLS = 64
};

enum EVG_ChangeFlags
{
    EVG_DLOG_CACHE_DIRTY   = 0x1,
    EVG_COMP_CAL_DIRTY     = 0x2,  // diana, 5/2006 reclaim unused EVG_PIN_CHANGE for CTest project
    EVG_PIN_TYPE_CHANGE    = 0x4,
    EVG_LOADBOARD_CHANGE   = 0x8,
    EVG_PWT_CHANGE         = 0x20, // PWT requires update
    EVG_CHECK_LICENSE      = 0x40, // check patterns for licensed features
    EVG_CONFIG_CHANGE      = 0x80,
    EVG_CT_CHANGE          = 0x100,
    EVG_CM_CHANGE          = 0x200,
    EVG_PH_CHANGE          = 0x400,
    EVG_GLOBAL_WID_UTD     = 0x800,	// Flag for controlling whether a EVg_GENERATE_WAVEFORM flow walk should happen.
    EVG_PATTERN_EVALUATED  = 0x1000,
    EVG_HARDWARE_CELL_EXEC = 0x2000,
    EVG_ONLOAD_FLOW_DONE   = 0x4000,
    EVG_USE_ZIPPER_CACHE   = 0x8000,
    EVG_USE_STORED_STATE   = 0x10000,
    EVG_SAVE_TO_CACHE      = 0x20000,
    EVG_LOADBOARD_SWAP     = 0x40000,
    EVG_LOADBOARD_EXEC     = 0x80000,
    EVG_LOADED_SITE_CHANGE = 0x100000,
    EVG_PROGRAM_SHARE      = 0x200000,
    EVG_FLOW_FIRST_EXEC    = 0x400000,
    EVG_FIRST_LB_DONE      = 0x800000,
    EVG_LB_QUESTION        = 0x1000000,
    EVG_FOCUS_CAL_DIRTY    = 0x2000000,
    EVG_CAL_TAB_LOADED     = 0x4000000,
    EVG_FOCUS_CAL_FILE     = 0x8000000,
    EVG_TS_RESOLVE_STAGE1  = 0x20000000,// Flag for controlling whether a EVg_TS_WF_RESOLVE_STAGE1 nested flow walk should happen.
    EVG_LB_NEEDS_RESOLVE   = 0x40000000,// Flag to indicate that the Loadboard has been edited/changed.
    EVG_CADENCE_MOD_CHANGE = 0x80000000, // indicate Cadence Modules have changed, JT 06-30-98
    EVG_LB_CHANGED_AND_NEEDS_RESOLVE = EVG_LOADBOARD_CHANGE | EVG_LB_NEEDS_RESOLVE
};

enum EVG_StatusFlags
{
    EVG_ProgramLoaded = 0x1,
    EVG_ErrorOnProgramLoad = 0x2
};

class ev_SegmentExecModes {
private:
    // Private Members
    EVP_ExecutionMode	GlobalExecMode;
    int32		ActiveVSegmentIndex;
    int32		VSegmentIdArray[ev_MaxSegment];
    EVP_ExecutionMode	VSegmentExecModeArray[ev_MaxSegment];

    // Private Methods
    int			GetVSegmentIndex (int VSegmentId) const;
public:
    // Constructor
    ev_SegmentExecModes (EVP_ExecutionMode mode);
    // Copy Constructor
    ev_SegmentExecModes (const ev_SegmentExecModes &other);
    // Assignement operator
    ev_SegmentExecModes	&operator= (const ev_SegmentExecModes &other);
    void		Zap ();
    int			GetNumSegments () const;                                      // returns the number of valid segments within this SegmentExecModes
    int                 GetVSegmentId (int32 which) const;                            // returns VSegmentIdArray[which] (or -1 when 'which' is invalid
    boolean		SetVSegmentActive (int32 VSegmentId);
    EVP_ExecutionMode	GetGlobalExecMode () const;
    EVP_ExecutionMode	GetActiveExecMode () const;
    int         	GetDataRatioByIndex (int32 which) const;                       // returns VSegmentExecModeArray[which] (or GlobalExecMode when 'which' is invalid
    boolean		operator== (const ev_SegmentExecModes &other) const;
    boolean		operator!= (const ev_SegmentExecModes &other) const;
    void		DebugDump (FILE *fout = stdout, int indent = 0) const;
}; /* class ev_SegmentExecModes */

class PWT_ExecutionContext : private FlatArray {
    friend class EV_TestProg;
public:
    int GetTop () const { return Top; }
private:
    int Top;
    PWT_ExecutionContext (const PWT_ExecutionContext &);		// not implemented (Copy constructor)
    PWT_ExecutionContext &operator= (const PWT_ExecutionContext &);	// not implemented (Assignement operator)
    PWT_ExecutionContext () : FlatArray (BASE_SHARED_SHMINFO, sizeof (ev_SegmentExecModes)) { Top = 0; (void) Push (EVP_ExecuteNormal); }
    int Push (EVP_ExecutionMode value);
    EVP_ExecutionMode Pop ();
    EVP_ExecutionMode Peep () const;
    EVP_ExecutionMode PeepActive () const;
    boolean SetVSegmentActive (int32 VSegmentId);
    const ev_SegmentExecModes &GetSegmentExecModes () const;
}; /* class PWT_ExecutionContext */


//==============================================================================================
// ev_SegmentTriggerRefResolver - This object is to resolve trigger refereneces to 
//  the minimum set of available PECs to be used as trigger sources for given segment.
//==============================================================================================
class ev_SegmentTriggerRefResolver : public BaseSharedObject {
public:
    ev_SegmentTriggerRefResolver (int vsegid);
    ~ev_SegmentTriggerRefResolver ();

    void DebugDump (FILE *fout = stderr, int indent = 0) const;

private:
    int				VSegmentId;		// Virtual segment id of current resolver
    ev_TriggerReferenceSetArray	TriggerRefs;		// ev_TriggerReferenceSet for corresponding RefThread (uses same index as TriggerRefThreads)
    EV_BitField2dArray		VirtualBoardUsageArray;	// BoardsAllocated per Threads (uses same index as TriggerRefThreads)
    IntArray			VirtualBoardIds;	// Stores the virtual board id allocated (indexed by TriggerRefId)
    bool			DirtyFlag;		// Indicates new threads submitted, since last resolve

    ev_SegmentTriggerRefResolver (const ev_SegmentTriggerRefResolver &);		// Not implemented
    ev_SegmentTriggerRefResolver &operator = (const ev_SegmentTriggerRefResolver &);	// Not implmenetedc
};

//==============================================================================================
// ev_GlobalTriggerRefResolver - This object is to resolve trigger refereneces to 
//  the minimum set of available PECs to be used as trigger sources (for each segment).
//==============================================================================================
class ev_GlobalTriggerRefResolver : public BaseSharedObject {
public:
    ev_GlobalTriggerRefResolver ();
    ~ev_GlobalTriggerRefResolver ();
    void SetTriggerRefDirty ();
    void DebugDump (FILE *fout = stderr, int indent = 0) const;

private:
    ev_SegmentTriggerRefResolverArray	SegmentTriggerResolver;
    bool				DirtyFlag;		// TRUE indicates global TriggerRef resolve needed

    ev_GlobalTriggerRefResolver (const ev_GlobalTriggerRefResolver &);			// Not implemented
    ev_GlobalTriggerRefResolver &operator = (const ev_GlobalTriggerRefResolver &);	// Not implemented
};

// // ---------------------------------------------------------------------------

class EV_Int3dArray : public BaseSharedObject
{
public:
    EV_Int3dArray (const ev_ShmDebugInfo &info,
		   int default_value = 0,  // Default value used to initilialize whole array
		   int a_step_size = 1, int a_start_size = 0,
		   int b_step_size = 1, int b_start_size = 0,
		   int c_step_size = 1, int c_start_size = 0);
    ~EV_Int3dArray ();

    Int2dArray &operator[] (int index);
    const Int2dArray &operator[] (int index) const;

    int GetDefault () const { return DefaultValue; }
    int GetSize () const { return ListOf2dArray.GetSize (); }
    int LargestDefined () const { return ListOf2dArray.LargestDefined (); }
    const Int2dArrayPtr *GetArray () const { return ListOf2dArray.GetArray (); }

private:
    Int2dArrayList ListOf2dArray;
    int DefaultValue;
    int step_b;
    int start_b;
    int step_c;
    int start_c;

    EV_Int3dArray (const EV_Int3dArray &other, const ev_ShmDebugInfo &info); // Copy constructor (Not implemented)
    EV_Int3dArray &operator= (const EV_Int3dArray &other); // Assignment operator (Not implemented)
    void PreSize (int a_size, int b_size, int c_size); // Not implemented
    int LongestRow() const; // Not implemented
    void Squeeze (int index); // Delete this index, move everything above it down one. (Not implemented)
    void Skootch (int index); // Move everything above it up one. (Not implemented)
    void Zap (int index); // Not implemeted
    void Zap (); // Not implemeted
};

class EVD_PatDebugCollectInfo : public BaseSharedObject {
    public:
	EVD_PatDebugCollectInfo();
	EVD_PatDebugCollectInfo(const EVD_PatDebugCollectInfo &);
	~EVD_PatDebugCollectInfo();

        int            GetCollectMode () const;
        void           SetCollectMode (int mode);
        void           SetCollectCount (int count);
        int            GetCollectCount () const;
        void           SetCollectLabel (const char* label);
        const char*    GetCollectLabel () const;

    void DebugDump(FILE *fout = stderr, int indent = 0) const;

    private:
       int          CollectMode;
       int          CollectCount;
       sm_chrptr    CollectLabel;
};

//==============================================================================================
// The following structure is used to cache the master clock values reported by the system
// infrastructure representing the capabilities of any variable master clock circuit.
#define UTL_MAX_DIGITAL_CLOCK_TYPES	8
struct UTL_MasterClockValues {
    long double MaximumFrequency;		// Specified default master clock value in Hz
    long double MinimumFrequency;		// Specified minimum supported clock value in Hz
    long double ClockResolution;		// LSB value of the variable master clock in Hz
    long double HalfClockResolution;		// Calculated half LSB used for rounding
    int64	FrequencyTicks;			// Integer number of LSB ticks
    long double	PeriodMaximum;			// One over the specified MaximumFrequency
    long double PeriodMinimum;			// One over the specified MinimumFrequency

    int NumberDigitalTypes;			// number of Digital types reporting in
    int DigitalTypes[UTL_MAX_DIGITAL_CLOCK_TYPES];		// Set of indexes into DigitalTypeLU member
    unsigned int SpanClockTicks[UTL_MAX_DIGITAL_CLOCK_TYPES];	// Specified number of clock ticks that algorithm needs to span
    unsigned int RealClockTicks[UTL_MAX_DIGITAL_CLOCK_TYPES];	// Specified number of clock ticks that hardware can achieve
    unsigned int FastestPeriod[UTL_MAX_DIGITAL_CLOCK_TYPES];	// Fastest period that digital can rationalize in SpanTicks
    long double Maximum24hError[UTL_MAX_DIGITAL_CLOCK_TYPES];	// Specified maximum error after 24 hour pattern burst
    unsigned int HWUsageFlags[UTL_MAX_DIGITAL_CLOCK_TYPES];	// Valid usage per hardware type, period, sync clock, async clock
    unsigned int SpanClock;			// calculated clock ticks to span, GCD of SpanClockTicks
    unsigned int RealClock;			// calculated HW clock ticks, GCD of RealClockTicks 
    unsigned int MinPeriodTicks;                // calculated ticks of the minimum period
    long double MinimumPeriod;			// calculated minimum period for GCD of multiple periods - max of FastestPeriods
    long double MinimumPeriod8;			// one eight of the MinimumPeriod value used for early termination of GCD
    long double Maximum1sError;			// max of Maximum24hError adjusted for 1 second
    long double SpanMultiMax;			// one over SpanClockValue at maximum clock frequency
    long double SpanMultiMin;			// one over SpanClockValue at minimum clock frequency
    int ActiveDigitalTypes;			// Bit field for set of active Digital Types
    unsigned int UsageFlags; 			// Resolved usage flags based on ActiveDigitalTypes
    int HWTypeLU[32];				// Indexed by hardware type index, contains hardware type

    double ActiveMasterClock;			// Cached master clock value
    bool InitActiveMasterClock;			// Insure clock value gets set at least once

    UTL_MasterClockValues();
	// will return true if configured for variable clock usage (I.E. SetMasterClock and SetPeriodResolution have been called)
    bool IsVariableClockUsed() const;
	// Used for the infrastucture to report master clock setup and variance
    void SetMasterClock(long double max, long double min, long double reso);
	// Used for the digital systems to report thier clocking relationship to the master clock. The span field
	// is the value of the Period LSB in relationship to the clock. The real setting is the effective resolution
	// where applicable. The fastest is the number of span ticks to the fastest period value. The error is the
	// maximum error over 24 hours of execution that is acceptable for terminating the algorithm.
    void SetPeriodResolution(int hwtype, unsigned int span, unsigned int real, unsigned int fastest, long double error, int hwtype2 = -1, int hwtype3 = -1, int hwtype4 = -1);
    void SetClockUsage(int hwtype, unsigned int flags);
	// Will setup ActiveDigitalType mapping, this is updated by the PatternSetup upon execution
    void SetActiveDigitalTypes(int types);
	// Will return HWType index based on hardware type
    int GetHWTypeIndex(int hwtype) const;
	// Will return DigitalType location based on DigitalType
    int GetDigitalTypeLocation(int hwtype) const;
	// will return the master clock value in its terms
    long double GetMasterClock(int64 ticks) const;
	// will return the real period given the setup and clock selection
    long double GetRealPeriod(int64 ticks, long double period) const;
	// Algorithm for calculating a clock setting given a gcd (equal to or larger than fastest period)
    int64 CalcClockTicks(long double gcd) const;
	// Algorithm for finding a set of compatible periods and throwing out anything that doesn't fit
    int64 FindMostPeriodsSolved(int num_periods, long double *periods) const;
	// Entry into the interation. Will use the other algoritms as needed
    int64 SolvePeriods(int num_periods, long double *periods) const;
	// Algorithm for calculating a clock setting given a gcd (equal to or larger than fastest period)
    int64 CalcMTDClockTicks(long double gcd) const;
	// Algorithm for finding a set of compatible periods and throwing out anything that doesn't fit
    int64 FindMostMTDPeriodsSolved(int num_periods, long double *periods) const;
	// Entry into the interation. Will use the other algoritms as needed
    int64 SolveMTDPeriods(int num_periods, long double *periods) const;
	// Will cache the last clock value and return true if it changed from the previous value
    bool SetActiveMasterClock(double clock_ticks);
	// Will give back a multiplication ratio representing the Active Master Clock. Value will be 1.0 up to variance value
    long double GetActiveClockPeriodRatio() const;
	// Will give back a multiplication ratio representing the Active Master Clock. Value will be 1.0 down to variance value
    long double GetActiveClockFrequencyRatio() const;
	// GCD function with early bail out based on knowledge of this usage
    long double PeriodGCD(long double f1, long double f2) const;
private:
	// Called to resolve the setups.
    void Resolve();
    int ObtainHWTypeIndex(int hwtype);
};

//==============================================================================================
class UTL_UserDefinedUnit : public BaseSharedObject
{
public:
  UTL_UserDefinedUnit(const char *str, double scale = 1.0);
  UTL_UserDefinedUnit(const UTL_UserDefinedUnit &);
  ~UTL_UserDefinedUnit();

  const char *getUnitStr() const { return _str.GetString(); }
  int         getStrLen() const  { return _len; }
  int         getBaseIndex() const { return _base; }
  double      getScale() const   { return _scale; }

  void DebugDump(FILE *fout = stderr, int indent = 0) const;
  friend class EV_TestProg;
private:
  // disallow implicit methods
  UTL_UserDefinedUnit();
  UTL_UserDefinedUnit &operator=(const UTL_UserDefinedUnit &);

  sm_chrptr _str;   // unit string
  int       _len;   // length of _str
  int       _base;  // index of my base unit
  double    _scale; // value to be multiplied with the parsed value
};

//==============================================================================================
class UTL_InstrumentMode : public BaseSharedObject
{
public:
  typedef std::vector<std::string> StrArray;

  UTL_InstrumentMode(const std::string   &instr,
                     const std::set<int> &hwTypes,
                     const std::string   &field,
                     int                  fieldId,
                     const std::string   &fieldTooltip,
                     const std::string   &defaultVal,
                     const StrArray      &values,
                     const StrArray      &valueTooltips);
  UTL_InstrumentMode(const UTL_InstrumentMode &);
  ~UTL_InstrumentMode();

  const char *GetInstrument() const     { return _instrument.GetString(); }
  const char *GetField() const          { return _field.GetString(); }
  int         GetFieldId() const        { return _fieldId; }
  const char *GetFieldTooltip() const   { return _fieldTooltip.GetString(); }
  const char *GetDefaultVal() const     { return _defaultVal.GetString(); }

  int         GetNumHwTypes() const     { return _hwTypes.LargestDefined() + 1; }
  int         GetNumValOptions() const  { return _valueOptions.LargestDefined() + 1; }
  int         GetNumValTooltips() const { return _valueTooltips.LargestDefined() + 1; }

  int         GetHwType(int index) const;

  const char *GetValOption(int index) const;
  const char *GetValTooltip(int index) const;

  void        GetHwTypes(std::set<int> &hwTypes) const;
  bool        HasHwType(int hwType) const;
  int         FindValOption(const std::string &val) const;

  // return <instrument>:<field>:<value>
  std::string GetFullStr(int valIdx = -1) const; // -1 for default value

  // split <instrument>:<field>:<value> into each field
  static bool ParseFullStr(const char *fullStr, std::string &instrument,
                           std::string &field, std::string &value);

  static const char *GetDelimiter() { return ":"; }

  void DebugDump(FILE *fout, int indent, int idx) const;

private:
  // disallow implicit methods
  UTL_InstrumentMode();
  UTL_InstrumentMode &operator=(const UTL_InstrumentMode &);

  sm_chrptr      _instrument;    // instrument name
  IntArray       _hwTypes;       // hw types
  sm_chrptr      _field;         // field name
  int            _fieldId;       // number to identify field
  sm_chrptr      _fieldTooltip;  // field tooltip
  sm_chrptr      _defaultVal;    // default value
  ShmStringArray _valueOptions;  // list of selections
  ShmStringArray _valueTooltips; // selection tooltips
};

typedef BaseSharedShm1D<UTL_InstrumentMode> UTL_InstrumentModeArray;


//==============================================================================================

class EV_TestProg_Stage2;
EV_TestProg_Stage2* CreateTestProgStage2(const ev_ShmDebugInfo &debugInfo);
class EV_TestProg_Stage3;
EV_TestProg_Stage3* CreateTestProgStage3(const ev_ShmDebugInfo &debugInfo);
			// this function is provided so that a file doesn't have
			// to see the EV_TestProg_Stage2 class definition to
			// call it. 
			// externally referenced function. see
			// EV_TestProg_Stage2 source for implementation. 


class evm_BaseMethod1dArray;

// tasatrya, SPR151526
struct ConfigVariable;
class ConfigVarsSections;

class EV_TestProg
			// If you add new fields, or change existing fields,
			// please also update the DebugDump routine. 
  : public BaseSharedObject
{
  friend class ExecutionContextSet;
  friend class SegmentContextSet;
  friend class ev_VSegmentContext;
  friend class EVO_Flow;
  friend class EVO_FlowNode;
  friend class EVO_ThreadPrep;
  friend class dcv_DNTTester;                           // Vx2/Vx3 diagnostic pattern ldr
  friend class DiagPatternLoader;                       // Vx4 diagnostic pattern loader
  friend class EV_TestProg_Stage2;
  friend class EVO_Test;
  friend class EVO_CTest;

  private:

    EV_TestProg_Stage2Ptr	Stage2Ptr;
    EV_TestProg_Stage3Ptr	Stage3Ptr;
			// ****** process id list ************
    IntArray EV_Children;

    EVO_TestProgDataPtr testProgDataPtr;

    // Storage for the version string and first object from the eva file
    sm_chrptr EvaVersionString;
    BaseSymbolPtr FirstObjectInEva;
  
			// ******  Status Window variables ***
  //    sm_chrptr FileName;	// test program's filename
  //    sm_chrptr ObjName;	// test program's obj name
    EV_TESTPROGSTATE State;
    boolean IsAtBreakpoint;
			// test program's state
    EV_EXECMODE ExecMode;
			// execute mode
    EV_FAILMODE FailMode;
			// fail mode
  //    int32 LoopNum;	// a number for LOOPN
  //    Expr CurSiteSerial;    // current site device serial number
  //    int32 NextSerial[ev_MaxSite+1];	// next device serial number
  //    int Head;		// integer so it may support more test heads
    int DoTestFilter;   // a filter to eliminate more than one test command
                        // waiting on the ev_central process socket stream
    class EV_Bin *CurBin;
			// current bin

			// tester type name
    u_int TesterUsage;	// ConfigManager treats this as a u_int
			// time ot is loaded
    EV_TestMode TestMode;
			// tester or simulation

    int NDiagLoops;
    Chrptr1dArray DiagLoopNames;
    EV_DIAG_PROG_MODE DiagProg;
    ev_ObjectDataTransportPtr DiagTrans;
                        // diagnostic test program
    int32 TesterPowerStatus;
                        // Power status of the tester digital crates and test heads

			// *******  Performance  ******************
    boolean DoParamCheck;
			// spec/category selected. 
    EV_TPA_LOAD_FLAG tpa_load_flag;
    boolean skip_pattern_load;		// If TRUE, would not load patterns to tester memory
    boolean force_pattern_reload_flag;	// If TRUE, all patterns have been set to load/reload to tester memory
					// irrespective of dirty system of those Patterns.
					// This is a temp. flag which would be set/used by the OperatorTool and Flow-walk
					// to initiate all pattern's reloading flags, at the end
					// of which this flag would be cleared. (in EV_LIB)
    EVP_OverrideMode force_pattern_reload;

			// *******  Generic Walk Configuration  ***
    ev_GenericWalkServices 	GenericWalk_Service;
    ev_type			GenericWalk_ObjectType;
    ev_GenericWalkExecute	GenericWalk_ExecuteFlags;
    BaseSymbolArray		GenericWalk_ObjectsProcessed;

			// *******  Collect Active Flow Threads Service member  ***
    EVO_TIPatternArray		TIPatternIDs;

    TranslationObjArray		TranslationObjIDs;
  //    PatternLVArray		PatternLVIDs;
    UNO_AliasMapArray           AliasMaps;         // AliasMaps Indexed by ID.



			// *******  Tester Resource Configuration  ***

			// *******  BreakPoint  *******
    Chrptr1dArray BreakStack;
    int BreakStackSize;
    int ExecNestLevel;
    int CadenceExecNestLevel;

			// *******  ExtIntf  ********************
    BaseSymbolPtr ActiveExtIntf;

			// *******  Trigger  ********************
    BaseSymbolPtr ActiveTrigger;
    EV_TriggerSetArray EticTrigger;
    ev_trigger BeforeArray[LAST_ID];
    ev_trigger AfterArray[LAST_ID];
    ev_trigger BeforeObjectTrigger[EV_END_TYPES - EV_BEGIN_TYPES];
    ev_trigger AfterObjectTrigger[EV_END_TYPES - EV_BEGIN_TYPES];
    ev_trigger BeforeEventTrigger[EV_VOLTAGE_PMU_DLOG];
    ev_trigger AfterEventTrigger[EV_VOLTAGE_PMU_DLOG];
    Chrptr1dArray TestIdTrigger;
    EV_FILTER_TYPE BreakFilter;
    EV_TRIG_BIT_FIELD LastDatalogBits;
    EV_FILTER_TYPE TraceFilter;
    EV_FILTER_TYPE FailOverRideFilter;
    unsigned32 GlobalBits;
    
			// *******  Counters, Timers & Expressions   **
    boolean EagerEvaluation;
			// True=Eager, False=Lazy. (applies to tools, not ev_exec)
    FloatArray Timers;
    int32 MaxTimerIndex;
			// above this # is considered an error
    
    IntArray EV_Counters;
    int32 MaxCounterIndex;
			// above this # is considered an error
    
    TransCounter64 expr_persistance[PERSIST_LOT + 1];
			// See comments in expr.hxx. Each element holds a
			// transaction count. The index is different "classes"
			// of persistance, such as end of test object, end of
			// DUT, end of Lot, etc. 
    ExprAttributeType expr_attribute;
			// The present "active" attribute (only one at a time).
			// For support of the ExprTool. 
    ExprPtr last_attr_expr;
			// The expression for which the present "active"
			// attribute was selected. Necessary only for those
			// (like Ancestors and Descendents) which are relative
			// to the expression the tool has selected. This is
			// needed here so that this expression may clears its
			// attributes (and those of its ancestors and
			// descendents) before another one is chosen). 
    ExprEnumArray ExprEnumList;
			// List of all enums known to Expr.
    bool ExprSystemEnumsLoaded;
		    	// Flag to tell us if the system enums are loaded
    int NumberOfExpressions;
			// Counter, incremented on each constructor, and
			// decremented on each destructor. Just a metric to give
			// an idea how extensively expressions are being used. 

    sm_chrptr PrinterTP;

			// *******  Datalog  *********************
    EVO_DLMid1d DlgImmediateFormatArray;
    EVO_DLMid1d DlgBufferedFormatArray;
		// Unison versions
			// Containers
    UTL_DLMethod1D UTLDlogImmediate;
    UTL_DLMethod1D UTLDlogBuffered;
    Chrptr1dArray UTLDlogFormatNames;
    Int2dArray UTLDlogAttributes;
			// Run-time versions, can't change in mid stream
    evm_MethodPtrRecArray UTLDlogImmediateRec;
    evm_MethodPtrRecArray UTLDlogBufferedRec;
			// summary comment information
    int16 BinReport;	// Bin history report
    boolean Power;
    bool EnableFuncDlogPins;
    bool EnableScanDlog;
    bool EnableEnhancedChars;

			// *******  Function Key Map   ***********
    int16 TestKey;
    int16 ResetKey;
    int16 HardResetTime;

			// *******  Test Options       ***********
    EVO_OptionArray TestOptions;

                        // *******  BIFGroup Options   ***********
    bool BIFGroupSerialMode; // Puts user BIFs in serial mode
    bool BIFGroupDebugMode;
    bool BIFTuningMode; // Puts all BIFs in serial mode, clears tuning data
    bool BIFClearTuning;

    bool ForcePinsNull; // Forces Adapterboard resolve to treat all pins as null pins
    bool LoadWithNoBinaries; // To load test program without .un.so and .upf files
    bool NoGUI;              // To load test program without starting GUI tools e.g. DataViewer

    EVX_OPERATION_MODE userMode;

    stgcore::Privacy PrivacyDefault; // Default privacy setting for new top-level objects
    int              HasPrivatePrivacy; // -1: unset, 0: false, 1: true 
    bool             UpdateDerivedPrivacyEnable;
    bool             UserUpdateDerivedPrivacyEnable;
    bool             IsProtectedProgram; // true if loaded program was encrypted
    sm_chrptr        WatermarkFilepath; // path to watermark file, empty if used

    bool debugLogEnabled; // For SureTest "Debug" logging

    // ********* UUT_Block Breakpoint Context ********/
    int BlockBreakpointSection;        // section in which we are checking for breakpoints
    UUT_BlockPtr BlockBreakpointBlock; // block in which we are checking for breakpoint
    int BlockBreakpointRowIndex;       // row of the section where we stopped at a breakpoint
    bool BlockBreakpointIsStopped;     // true if we are stopped at a breakpoint

public:
    bool GetBIFGroupSerialMode() const     { return BIFGroupSerialMode; }
    void SetBIFGroupSerialMode(bool value) { BIFGroupSerialMode = value; }

    void setUserMode(EVX_OPERATION_MODE op_mode);
    EVX_OPERATION_MODE getUserMode();

    // The following API get/set whether BIFs run their tuning runs to determine
    // if they will be ran serially or multithreaded - See SPR151024
    bool GetBIFTuningMode() const       { return BIFTuningMode; }
    void SetBIFTuningMode(bool value) 
    {
        // If tuning mode is turned back on, set the flag to clear tuning
        // This flag (BIFGroupClearTuning) will be cleared by the BIF code
        // after the tuning data is cleared
        if (value && value != BIFTuningMode) 
            BIFClearTuning = true;
        BIFTuningMode = value;
    }
    bool GetBIFGroupDebugMode() const       { return BIFGroupDebugMode; }
    void SetBIFGroupDebugMode (bool value)      { BIFGroupDebugMode = value; }

    // Note: Only the BIF tuning code should use the following two API:
    bool GetBIFClearTuning() const          { return BIFClearTuning; }
    void ClearBIFClearTuning()              { BIFClearTuning = false; }

    bool GetForcePinsNull() const           { return ForcePinsNull; }
    void SetForcePinsNull(bool forcePinsNullArg) { ForcePinsNull = forcePinsNullArg; }

    bool GetLoadWithNoBinaries() const   { return LoadWithNoBinaries; }
    void SetLoadWithNoBinaries(bool set) { LoadWithNoBinaries = set; }

    bool GetNoGUI() const                { return NoGUI; }
    void SetNoGUI(bool set)              { NoGUI = set; }

    stgcore::Privacy GetPrivacyDefault() const { return PrivacyDefault; }
    void SetPrivacyDefault(stgcore::Privacy privacy) { PrivacyDefault = privacy; UpdateDerivedPrivacy(); }

    int  GetHasPrivatePrivacy() const { return HasPrivatePrivacy; }
    void SetHasPrivatePrivacy(int has) { HasPrivatePrivacy = has; }

    void UserEnableDerivedPrivacyUpdate() { UserUpdateDerivedPrivacyEnable = true; }
    void UserDisableDerivedPrivacyUpdate() { UserUpdateDerivedPrivacyEnable = false; }
    bool UserDerivedPrivacyUpdateEnabled() { return UserUpdateDerivedPrivacyEnable; }

    void EnableDerivedPrivacyUpdate() { UpdateDerivedPrivacyEnable = true; }
    void DisableDerivedPrivacyUpdate() { UpdateDerivedPrivacyEnable = false; }
    void UpdateDerivedPrivacy(bool force = false);

    void SetProtectedProgram() { IsProtectedProgram = true; }
    bool GetProtectedProgram() const { return IsProtectedProgram; }

    // Returns the location of the file which contains a legal notice to be displayed
    // in the tools when operating on a protected program. Returns empty string if the program
    // is not protected.
    void SetWatermarkFile(const char* filePath);
    const std::string GetWatermarkFile() const;
    
    // Fur SureTest "Debug" IO Stream enabling/disabling
    void SetDebugLogEnable(bool isEnabled);
    bool GetDebugLogEnable() const;

    void ClearAllBreakpoints();

    // Used to store the context when stopped at a UUT_Block breakpoint
    bool GetBlockBreakpointIsStopped() const;
    bool GetBlockBreakpointContext(int& section, UUT_Block*& block, int& index);
    void SetBlockBreakpointContext(int section, UUT_Block* block, int index);
    void ClearBlockBreakpointContext();

    // Flag display strings dirty for output reference expressions
    void IncrementOutputRefDisplayStringsTransactionCount();
    // Update display strings for output reference expressions
    void UpdateOutputRefDisplayStrings();

private:
    // Track whether we need to update the display strings for
    // output ref expressions
    TransCounter64 OutputRefDisplayStringsTransactionCount;
    TransCounter64 OutputRefDisplayStringsFollower;

			// ************ Needed for the symbol table !!!!
    EVO_SymbolTable SymbolTable;
    int MajorRev;
    int MinorRev;

			// ************ SharedString Table *************
    SharedString2dArray	SharedStringTable;
			// For use by BaseSymbols.
    TransCounter64      SharedStringTransactionCount;
			// Each SharedString updates this transaction counte
			// (along with its own) anytime it changes contents.
			// Thus this indicates when the last time a SharedString
			// was changed. 

    BaseSymbolPtr ActiveLoadboard;
    BaseSymbolPtr ActiveBinMap;
    BaseSymbolPtr ActiveNewFlow;
    BaseSymbolPtr ActiveTest;
    BaseSharedShmP<UUT_Block> ActiveTestBlock;
    BaseSymbolPtr ActiveWaferMap;
    BaseSymbolPtr ActivePatternMap;
    BaseSymbolPtr ActiveLimitTable;

    BaseSymbolPtr DefaultLoadboard;
    BaseSymbolPtr DefaultBinMap;
    BaseSymbolPtr DefaultNewFlow;
    BaseSymbolPtr DefaultWaferMap;
    BaseSymbolPtr DefaultPatternMap;
    BaseSymbolPtr DefaultLimitTable;
    unsigned int ChangeFlags;
    int TestProgNumber;
    EV_RUNMODE RunMode;

    volatile bool CaptureHaltFlag;
    
    unsigned32 ModeControlFlags;
    unsigned32 ModeControlForceFlags;
    int64 UserControlFlags;

    IntStack FreeGroup;
    EV_PinGroupList GroupList;
    IntArray GroupFlags;
    IntArray GroupTransactionCount;
    
    friend EV_PinGroupData *ev_PG_Get_Group_Data (int pgid);
    friend const EV_PinGroupData *ev_PG_Get_Group_Data_Safe (int pgid);
    friend int ev_PG_Allocate (const ev_ShmDebugInfo&, EVO_PinGroupExpr * expr);
    friend void ev_PG_Deallocate (int old_id);
    friend int ev_PG_Number_Of_Groups ();
    friend class ev_SiteInfo;

			// ******** PinType ranges ****************
    EV_Mcl PTRanges;
    EV_Mcl PTOneTime;

			// ******** Pattern Labels (for pattern label
			// expressions) 
    int ActivePatternLabelListIndex;
    EV_PatternLabelDataArray PatternLabelList;

    BaseStatusObjArray PatternPIDs;

			// ******** Global Window Notify *********
			// Allows all tools (that are registered with any
			// BaseSymbol) to be notified together 
    IntPtrArray WindowIDs;	// Identifies all active tools (type of window id is long)
    IntArray my_SocketIDs;	// Identifies all active tools
			// Identifies all active Xless processes
    IntArray UsageCounts;
			// Associated with my_SocketIDs - used for when to
			// set my_SocketIDs to zero (no socket). 

			// *******  ParamCheck   *******
    IntArray PinFlagP;
			// pin type flags for pins
    IntArray PinFlagG;	// pin type flags for groups
    Int2dArray PinLogP;
			// pin map for pins
    IntArray PinLogG;	// group sizes
			// constraint information
    IntArray CSIndexP;
			// Constraint indexes for pins
    IntArray CSIndexG;	// Constraint indexes for groups
    EVO_PTConstraintArray CSDef;

			// array of resource definitions
    Int2dArray ResourceLookup;	// pins by ev_ResourceType
    BaseSymbolArray SetupInfo;	// pointers to setups indexed by pin
    IntArray SetupFlags;	// Info about setups
    EV_PinResourceFlagArray PinResFlagP;	// Resource type flags for pins
    EV_PinResourceFlagArray PinResFlagG;	// Resource type flags for pin groups
    EV_PecResourceFlagArray PecResFlagP;	// pec Resource flags for pins
    EV_PecResourceFlagArray PecResFlagG;	// pec Resource flags for pin groups
    ev_TesterResource FLMYRes;		// User assignment of Per Pin FLMY fail injection pin (actual digital resource, e.g., 64)
    ev_TesterResource UserFLMYRes;	// User assignment of Per Pin FLMY fail injection pin (user defined resource, e.g., HS64)

    IntArray TCLocP;   // Array indexed by tester channel that holds pin and site as shorts.

			// ******* Stored State ************
    IntArray   	StoredStateIdList;
			// list of allocated Id
    unsigned32	StoredStateTotal;
			// Total Number of Stored States Created
    boolean StoredStateEnable;
			// True to create and execute stored states

			// ******* TestId *******************
    ev_TestId TestId;
    boolean EnableTestIdCounters;
    ev_TestIdTable TestIdTable;

			// ******* RunTime info ********************
    EVO_FlowNodePtr ActiveEVOFlowNode;    
			// These pointers give visability to the run-time state 
    EV_DigitalPtr ActiveDigital;

			// ******* Ascii IO ************************
    boolean aio_overlay_files;

    //this is a global flag to indicate if we are using the new 3GL+ dsp receive
    //model to program dpro
    boolean DPROUse3GLPlusModel;

    //this is a global flag to indicate if we are using the new 3GL+ dsp send
    //model to program dsp send
    boolean DspSendUse3GLPlusModel;

  // LTXun25875 JCP Add NextSerialToUse so we don't repeat serial numbers.
  int NextSerialToUse;

    // Used by expressions and several other things to signal system wide changes
    int GenerationCounter;

    // Used by expressions to signal user defined units override system units
    int userUnitCounter;
  
    EV_CommContainerPtr CommContainer; // 88214 9/17/04 VG

   // Use by focus calibration to force updates to driver and lengths file caches
   int DriverCacheVersion;
   int LengthCacheVersion;

    // Use by Triggers to check if they need evaluating
    ev_GlobalTriggerRefResolver GlobalTriggerRefResolver;

			// ******* Concurrent Test support ************************
    // Used to indicate whether Concurrent Test is supported in current system or not
    bool SystemSupportsConcurrentExec;
    // Used to indicate whether current test program has any Concurrent Test or not
    boolean ConcurrentTestUsed;
    // Used to store the current MCL ContextId information (used by Concurrent Test for its TestContextId information)
    int32 MclExecutionContextId;

    // Add support for UTL Diag task
    UDS::UTL_UDSGlobalOptionsPtr   UDSGlobalOptions;
    UDS::UTL_UDSGlobalTaskListPtr  UDSGlobalTaskList;
    UTL_FocusFrequenciesPtr        FocusFrequencyObj;
    UTL_RFDSPRecordListPtr         RFDSPRecordListObj;

    // Add TestBlockClipboard support
    UTL_UTestBlockClipboardPtr     UTestBlockClipboard;
    // Add SerMapClipboard
    UTL_SerMapClipboardPtr         SerMapClipboard;

    UTL_PlotDefaultsPtr PlotDefaults;

    ev_SiteNumber  TempDisplayableSite; 

public:
    UDS::UTL_UDSGlobalOptions *GetUDSGlobalOptions();
    UDS::UTL_UDSGlobalTaskList *GetUDSGlobalTaskList();
    UTL_FocusFrequencies *GetFocusFrequencyObject();
    UTL_RFDSPRecordList *GetRFDSPRecordListObject();

    UTL_UTestBlockClipboard  *GetUTestBlockClipboard();
    UTL_SerMapClipboard *GetSerMapClipboard();

    UTL_PlotDefaults  *GetPlotDefaults();

public:
    static const ev_SegmentExecModes InvalidSegmentExecModes;

    // returns whether current system supports execution of Concurrent Test or not
    void SetSystemSupportsConcurrentExec (bool supportFlag);
    bool GetSystemSupportsConcurrentExec ();
    // returns whether current program has any Concurrent Test usage or not
    boolean HasConcurrentTestUsage () const;
    // Used to set/reset the Concurrent Test usage information
    void SetConcurrentTestUsed (boolean flag);
    void SetMclExecutionContextId (int32 MclContextId);
    int32 GetMclExecutionContextId () const;

   //return dsp receive 3GL+ flag
    boolean DSPReceiveUse3GLPlusModel() const
        {
        return DPROUse3GLPlusModel;
        }
    //set dsp receive 3GL+ flag
    void DSPReceiveUse3GLPlusModel(boolean model)
        {
        DPROUse3GLPlusModel = model;
        }
    
    //return dsp send 3GL+ flag
    boolean GetDspSendUse3GLPlusModel() const
        {
        return DspSendUse3GLPlusModel;
        }
    //set dsp send 3GL+ flag
    void SetDspSendUse3GLPlusModel(boolean model)
        {
        DspSendUse3GLPlusModel = model;
        }
    
    // LTXun25992 - Generations for large system wide changes, used for expressions
    // and some other things
    int GetCurrentGeneration() const {
	    return GenerationCounter;
    }

    int NewGeneration() {
	    return ++GenerationCounter;
    }

    int GetUserUnitCount() const { return userUnitCounter; }

    EV_Comm_Container *GetCommContainer(); // 88214 9/17/04 VG

    int  GetDriverCacheVersion()  { return DriverCacheVersion; }
    void BumpDriverCacheVersion() { DriverCacheVersion++;}     // Forces a remeasure of drivers on next focus cal
    int  GetLengthCacheVersion()  { return LengthCacheVersion;}
    void BumpLengthCacheVersion() { LengthCacheVersion++;}// Forces a remeasure of DUT board lengths on next focus cal
    void CalculateIndexTime();  // Time from EndOfTest to StartOfTest.

 public:
    enum ev_SpecSyntaxMode {USE_SPEC_SYNTAX_LOADED_WITH, ALWAYS_USE_LATEST_SPEC_SYNTAX};
 private:
    ev_SpecSyntaxMode SpecSyntaxMode;
  
			// ******* PGID ************************
    PinArray PinList;	// array of EVO_PIN
    IntStack FreePin;	// Free positions in the PinArray above

    // ********** CalID ************************
    int NextCalID;
    IntStack FreeCalID;

    EVO_FlowNodeShallowArray FlowNodeIDs; 
    EVO_SpecArray SpecTableIDs;
    EVO_MaskArray MaskIDs;
    Int2dArray SpecCxtIDs;		/* Hash table for figuring out Spec / Mask / Category context */
    EV_DigitalArray DigitalIDs;
    LevelsArray LevelsIDs;
    UNO_WaveformTableArray WaveformTableIDs;

    BaseSymbolArray ObjectIDs;

    // ********** Adapterboard Capacitance Calibration ************************
    boolean CapCalValid;        // TRUE = calibration valid
    sm_chrptr CapCalAdapterBD;	// calibrated adapterboard name


    ExprShallowArray DLogFilters;		/* Array of pointers to expressions, to store a filter setting for each defined DLog */	
    ExprPtr DLogGlobalFilter;		/* Global DLog filter expression, for export to users. */
    ExprPtr DLogGlobalFilterRes;	/* Expression to drive datalog trigger system. */
    ReservedWordPtr GlobalRec;		/* Reserved word class to contain global variable expressions. */
    ReservedWordPtr UnisonRec;		/* Reserved word class to contain Unison variable expressions. */
    ReservedWordPtr ConfigRec;		/* Reserved word class to contain config variable expressions. */
    ReservedWordPtr RunTimeRec;		/* Reserved word class to contain run-time variable expressions. */

			// ******* Multisite data ******
    ev_SiteInfo	ViewableSites;	// replaced DisplayableSite with ViewableSites 116394 .MED.
    ev_CascadeSite	OverallLoadedSites;
    ev_CascadeSite	OverallSelectedSites;
    ev_CascadeSite	LoadedSites;
    ev_CascadeSite	SelectedSites;
    ev_CascadeSite	EnabledSites;
    ev_CascadeSite	ActiveSites;

			// ******* Segment data ******
    ev_VSegmentContext  SegmentCxt;             /* a push/pop stack showing the current active/enabled segments(s) */
    FlatArray           SegmentSets;            /* Array of unique segment sets (ev_VSegmentInfo_struct) */
    FlatArray		TestDomainSets;		/* Array of unique ev_TestSectionInfo */

    ev_SegmentConfig	InstalledBoardConfig;	/* Config which identifies all the installed boards in the system */
    ev_SegmentConfig	UnusedBoardConfig;	/* Config which identifies all the unused board in the system for current active AdapterBoard */

			 // ******* Waveform Format object storage ******
    UNO_FormatSetArray WFFormatSetArray;
    int wfsLastId;

	               // ******** EFM PatternTranslation data *****
    int StatusFlags;

    TransCounter64 CalTransactionCount;
    // used to gate transient fields in the calibration object. See
    // Calibration.hxx for more details.


    // pointer to the ExternalAccessObject that is currently being used
    // by the test program. Thi is only used by Ev_exec durring the test
    // program execution (in simulate mode).
    
    ExternalAccessObject* EAO;

    // Array of ev_DataArray pointers for mixed signal data
    ev_DataArrayList DataArray;
    
    PWT_ExecutionContext ExecCxt[ev_MaxSegment];
    TranslationPathPtr translation_path;
    int LastContextSetByPSeq[ev_MaxSegment];
    int ActiveSection;
    int ActivePhase;
    
    unsigned GlobalWFCellId;	// Assign a running number to each WFCell created.
    
    int SetExecutionContext (EVP_ExecutionMode execmode);


    EVP_ExecutionMode UnSetExecutionContext ();

    boolean SetVSegmentActive (int32 VSegmentId);
    EVP_ExecutionMode UnSetFlowNodeExecutionContext ();
    void UpdateDLogFilterRes ();

      /************* EVX_StateNotification Private members *******/
    static GenerateStateNotification * EVXStateNotificationPtr;
    static TestheadConnection        * EVXTestheadConnectionPtr;
    static ProgramControl            * EVXProgramControlPtr;

    // re-integration of profiler into R10 LTXun00311 9-17-98 VG
    int EVProfilerOperationStatus; // And what is mr. profiler doing right now ?
    EVX_PROFILER_MODE EVProfilerOperationMode; // what the profiler is suppose to be doing.
    unsigned EVProfilerTcTpa; // what sections the profiler should act upon
    sm_chrptr EVProfilerName; // what is the name of the profile/wfdatalog object

      // LTXun20573 -- For AutoGenerate mode
    sm_chrptr EVProfilerPath;    // where the result is being saved to
    sm_chrptr EVProfilerFile;
    unsigned EVProfilerPresentation;  // how is the result be presented
    unsigned EVProfilerPrecision;
    sm_chrptr EVProfilerUnit;

    bool EVProfilerEnableStatistics;
    int EVProfilerSampleSize;

    int ArrayIdAllocations;
    int ArrayIdDeallocations;

    int GlobalChangedValueTransactionCount;	// Global transaction count for ChangedValue() method of Expr used by MasterCellList

    EV_BasePeriodSpec BasePeriodSpec;
  
  /*********** Active Process Data *******************************/
  /* Keep Pids of each process that the test program will care
     about.  For now only breakTool is needed since envif needs to 
     know if it needs to start it or kill it.

     These pids need to be set when the process starts and set to
     0 when the process dies.  It's up to the process to manage
     this data.
     */
  int breakToolPid;  // breakToolPid
    // Used by pattern debug tool to store collect info for msd/msdi mode
    EVD_PatDebugCollectInfo PatDebugCollectInfo;
  

  public:
    int msg_key;	// msg key number for ghost process 
    int msgid;
    int ghost_pid;
    int debugger_pid; //process id for gdb debugger 118619
    int output_pid;
    boolean changed;	// a flag to show this obj is edited but
			// not saved to the disk
    int  dataViewer_pid;
			// dataViewer pid
    int  dataViewer_port;
			// dataViewer port number

    FuncKeyRec FuncKey[TOTAL_FUNC_KEYS];

    EV_BaseTSArray MTOPageCache;		/* Stores the PerPin MTO Page run-time info */
	
  
    // LTXun01224 Program control panel, 2-24-00 V.G  Access calls to 
    // start, restart and reset a test program. Returns 0 if it encountered
    // no problems, returns 1 if it couldn't get to the ProgramControl object.
    int start_program( void );
    int restart_program( void );
    int reset_program( void );

    CadenceFileType cadenceFileType;
    sm_chrptr cadenceFilePath;

    // D. Snitily, 8/98:  These ExprTypes are used by the conversion functions
    // declared in expr.hxx to do value conversions, e.g. DbvToVolts, WattsToDbm, etc.
    // Ideally, they would be static member variables of ExprType, but they
    // need shared memory and static construction/destruction is a problem when
    // shared memory is involved.
    const ExprType DbvExprType;
    const ExprType DbmvExprType;
    const ExprType DbuvExprType;
    const ExprType DbmExprType;
    const ExprType RadianExprType;
    
			// only ot creates it and updates it.

    void SetChildPid (int pid);
    void KillChildPid ();
    void ClearChildPid ();
    boolean CheckChildren();
			// return true when any child exists
			// ******  Window Notify  *******
    WindowNotify WN;

    boolean do_notify; // MEM 146032 04-09-2013 flag to indicate if the message should be ignored.
    void SetDoNotify(boolean doit);// MEM 146032 04-09-2013 set the flag
    boolean DoNotify();// MEM 146032 04-09-2013 flag accessor

    void Register ();
    void Register(int16 id, int port);
    void UnRegister ();
    void Notify (int16 p1 = -1, int16 p2 = -1, int16 p3 = -1);
	void Notify (const BaseSymbol* object, int16 p1 = -1, int16 p2 = -1, int16 p3 = -1);
	void CommandNotify(int16 p1, int16 p2 = -1, int16 p3 = -1, int16 p4 = -1);
    void NotifyForeman (ev_action,int p1,int p2, int p3, int16 q1, int16 q2,
                        int16 q3, int16 q4);

    boolean popup_operatorTool_dialog(ot_dialog_boxes = EV_OTD_SUMMARY,
				      int scroll_to = 0 ); // added 10-5-93 VG

			// *******  ParamCheck   ********
    boolean dc_up_to_date;
			// is dynamic config up to date
    boolean tpa_up_to_date;
			// is the tpa_server up to date
    TPA_ChangeFlag TPA_Dirty;
			// dirty system for the Ev_Exec to sync with TPA software
			// the server
    boolean needsParamCheck;
                        // global flag indicating that something is dirty and param check is needed

    void assertTestProgData(EVO_TestProgData *& testProgData);
    EVD_PatDebugCollectInfo *GetPatDebugCollectInfo ();

private:
    ExprShallowArray FixedMarkers;
			// This is an array of ExprPtr. It is used for caching expression objects representing a register.
			// The HwCells are augmented for Delta NT to take either a reg_name or an expression as resource. In 
			// the case of a reg_name, it means that the user wants to take control of the marker assignments. 
			// The reg_name enum is then used as an index into this FixedMarkers array. An expression, if one does
			// not exist already, is created with this reg_name. In the case when an expression is given as
			// a resource to the HwCell, it means that WFCompiler has full control over the marker assignment. 
    EV_WaveformValidate DrWFValidate;
			// This is the interface to the WaveformTable objects describing what the drive hardware can do.
    EV_WaveformValidate CpWFValidate;
			// This is the interface to the WaveformTable objects describing what the compare hardware can do.
    UNO_WaveformRowArray GlobalWaveformRows;
                        // An array of registered WaveformRows. Each WaveformRow registers itself in the testprog object. Each 
                        // WaveformRow will be given a unique id.
    EV_PinModesRowArray GlobalPinModesRows;
                         // An array of registered PinModesRows. Each PinModesRow registers itself in the testprog object. Each 
                         // PinModesRow will be given a unique id.
    BaseSymbolArray GlobalPlotOrMarginObjects; 
                        // This Array holds Plot or Margin Objects. This array is used in Ev_exec crash situation in order to 
  			// restore jammed expressions to original values and to restore tester. These objects are removed once 
  			// the execution is completed.

   private:
      // A list of all the opened Dynamic-Linked Library Files
      EVSODscp_List my_opened_dll;

      // Problem is that sometimes it takes so longgggggggggg to link the
      // dynamic-linked application methods, but nither methodTool nor
      // ObjectProcessor doesn't wait long enough.  Then report errors about
      // the object referencing the method.  So before installing or sending a
      // message to Ev_exec to link the evso, the status will be turned on, 1,
      // and after Ev_exec done linking, the status will be turned off, 0.  If
      // error occurs will linking, the status will be -1.
      // Also, because Ev_exec can install evso one at a time
      int           my_done_link_evso;
      int           limit_scale_level; 
      unsigned int  user_unit_TC;

   public:
      int         total_dll_filename( void ) const;
      int         pos_dll_filename( const char* the_filename ) const;
      int         pos_dll_handle( const void* the_handle ) const;

      int         adding_dll_filename( const char* the_filename );

      // this will modify the save list according to the save given if there is
      // a file in the list.
      int         saved_dll_filename( const char* the_fullname,
                                      int         the_save,
                                      const char* the_path_as_in_eva = 0 );
      int         saved_dll_filename( int         the_dll_position,
                                      int         the_save,
                                      const char* the_path_as_in_eva = 0 );
      int         saved_dll_filename( int         the_dll_position,
                                      BaseSymbol* the_extref = NULL );

      int         removing_dll_filename( int the_dll_position );

      const char* dll_filename( int the_index ) const;
      const char* dll_eva_pathname( int the_index ) const;

      const char* dll_tempname( const char* the_filename ) const
      { return my_opened_dll.dll_tempname( the_filename ); }

      const char* dll_tempname( int the_dll_position ) const
      { return my_opened_dll.dll_tempname( the_dll_position ); }

      bool        dll_using_tempname( const char* the_filename ) const
      { return my_opened_dll.using_tempname( the_filename ); }

      bool        dll_using_tempname( int the_dll_position ) const
      { return my_opened_dll.using_tempname( the_dll_position ); }

      int         is_dll_filename_saved( int the_dll_position ) const;
      BaseSymbol* GetExternalRef_4_dll( int the_index ) const;

      void        updating_installed_method( void );
      const ShmptrNamePool* all_dll_filenames( void ) const;

      EVSODscp_List*         all_opened_dlls( void );
      EVSODescription*       dll_description( const char* the_filename );
      EVSODescription*       dll_description_position( int the_dll_position );

      void installing_evso( int the_status = 0 );
      int  status_installing_evso( void ) const;

      void set_limit_scale_level(int level);   // used by limit structure scaling to determine behavior
      int get_limit_scale_level() const;       // used by limit structure scaling to determine behavior

      unsigned int get_user_unit_tc() const  { return user_unit_TC; }
   private:
      EV_ResultConfig  my_config_result;

      EVc_ProgramConfigList ProgramConfig;

   public:
      int   updating_configuration( SWConfigStatus::CONTROL the_control,
                                    const EV_ConfigInfo*    the_config );
      EV_ConfigInfo*       get_config_result( SWConfigStatus::CONTROL the_control );
      EV_ConfigInfo*       get_config_result( int the_control );
      const EV_ConfigInfo* get_config_result( SWConfigStatus::CONTROL the_control ) const;
      const EV_ConfigInfo* get_config_result( int the_control ) const;

      EV_ConfigInfo*       get_config_fr_eva( int the_control, int the_index  );
      const EV_ConfigInfo* get_config_fr_eva( SWConfigStatus::CONTROL the_control,
                                              int                     the_index ) const;
      const EV_ConfigInfo* get_config_fr_eva( int the_control, int the_index ) const;
public:

    // Bumped up by two each time so that data 0 and data 1 can be assigned a different zipper cell id
    // when submitting to the DNT LTSA manager.
    unsigned GetWFCellId ()                 		{ int old_id = GlobalWFCellId; GlobalWFCellId++; return old_id; }
    unsigned GetNumWFCellIds()                                          { return GlobalWFCellId; }

    EV_WaveformValidate &GetDriveWFValidate()		{ return DrWFValidate; }
    EV_WaveformValidate &GetCompareWFValidate()		{ return CpWFValidate; }

    int RegisterWaveformRowObject (const UNO_WaveformRow *wfRow);
    void UnRegisterWaveformRowObject (const UNO_WaveformRow *wfRow);
    const UNO_WaveformRow *GetWaveformRowObject (int tsrow_id) const;

    int RegisterPinModesRowObject (const EVM_PinModesRow *pmrow);
    void UnRegisterPinModesRowObject (const EVM_PinModesRow *pmrow);
    const EVM_PinModesRow *GetPinModesRowObject (int pmrow_id) const;

    // Methods for registering plot or margin objects into the GlobalPlotOrMarginObjects array, accssing and removing them from the array.
    int GetLargestPlotOrMarginObjectId(); 
    void RegisterGlobalPlotOrMarginObject (const BaseSymbolPtr &plot_or_margin_object); 
    BaseSymbolPtr &GetGlobalPlotOrMarginObject (int id);
    void RemovePlotOrMarginObject(const BaseSymbolPtr &plot_or_margin_object);
    void RemovePlotOrMarginObject(int id);

    void SetDLogFilterExpr (int which, const char *str);	/* which is dlog index number, this is and Expr::Change */
            /* Allow datalogging to be temporarily disabled without notifying anyone */
    const Expr *GetDLogFilterExpr (int which) const;		/* for ExprTool, etc. */
    EV_FILTER_TYPE GetDLogFilterValue (int which) const;	/* To get expression's value */

    static int GetDlogBitConversion (EV_FILTER_TYPE);

    Expr *CreateGlobalExpr (const ev_ShmDebugInfo &debugInfo, const char *Name1 = NULL, const char *Name2 = NULL, const char *Name3 = NULL);

    Expr *CreateUnisonExpr (const ev_ShmDebugInfo &debugInfo, const char *Name1 = NULL, const char *Name2 = NULL, const char *Name3 = NULL);

    Expr *CreateConfigExpr (const ev_ShmDebugInfo &debugInfo, const char *Name1 = NULL, const char *Name2 = NULL, const char *Name3 = NULL);
    Expr *CreateRunTimeExpr (const ev_ShmDebugInfo &debugInfo, const char *Name1 = NULL, const char *Name2 = NULL, const char *Name3 = NULL);

public:

			// *******  Constructor  ********
    EV_TestProg (int progno);
			// constructor without arg
    ~EV_TestProg ();

    EV_TestProg_Stage2*	Stage2() const { return Stage2Ptr.dref(); };
    EV_TestProg_Stage3*	Stage3() const { return Stage3Ptr.dref(); };

    // Stored info for preserving EVA input file
    const char* GetEvaVersionString() const;
    void SetEvaVersionString(const char *str);
    BaseSymbol* GetFirstObjectInEva();
    void SetFirstObjectInEva(BaseSymbol &top);
    void AppendObjectInEva( BaseSymbol* the_object );

			// ********  File Operations  ****

    const char *GetDir ();	// return directory name
    void SetDir (const char *dir);
			// change directory name
    const char *GetProgName ();
			// return program name
    void SetProgName (const char *name);
			// change test prog name
    EV_TESTPROGSTATE GetState ();
    void SetState (EV_TESTPROGSTATE state);
			// For use by OperatorTool only.
    void NotifyState();
			// Obsolete - tools should not use (use the following instead).
    void NotifyState(EV_TESTPROGSTATE state);
    int32 GetCurSerial (ev_SiteNumber site = ev_AllSites);
    void SetCurSerial (int32 no);    // set current serial
    int32 GetNextSerial (ev_SiteNumber site = ev_AllSites);
    void SetNextSerial (int32 no);
    void UpdateSerial();   // called at start of test
    int  GetNextSerialToUse ();
    void SetNextSerialToUse (int num);  
    void IncrementNextSerial(); // called at end of test
    void IncrementCounts ();
    void DecrementCounts ();
    
    EV_RUNMODE GetRunMode();
    void SetRunMode(EV_RUNMODE);
    void SetExec ( EV_EXECMODE mode);
    int32 GetLoopNum ();
    int  GetHead ();
    void SetHead (int testhead);
    int GetDoTestFilter();
    void SetDoTestFilter(int);
    void SetCaptureHalt (bool halt = true) { CaptureHaltFlag = halt; };
    bool GetCaptureHalt () { return CaptureHaltFlag; };

			// *******  Lot Information  ******

    const char *GetDevice ();
    void SetDevice (const char *device);
    int32 GetFirstSerial (ev_SiteNumber site = ev_AllSites);
    void SetFirstSerial (int32 no, ev_SiteNumber site = ev_AllSites);
    const char *GetLotId ();
    void SetLotId (const char *lotid);
    const char *GetLotStartTime ();
    void SetLotStartTime (const char *lotStartTime);
    const char *GetNextLotId ();
    void SetNextLotId (const char *lotid);
    void UpdateLotId();
    const char *GetSublotId ();
    void SetSublotId (const char *sublotid);
    const char *GetNextSublotId ();
    void SetNextSublotId (const char *sublotid);
    const char *GetLotStatusTest ();
    void SetLotStatusTest (const char *);
    struct EV_LOTSTATUS GetLotStatus ();
    void SetLotStatus (struct EV_LOTSTATUS st);
    void SetLotStatusToUnknown();	
    const char *GetLotDesc ();
    void SetLotDesc (const char *d);
    const char *GetProdId ();
    void SetProdId (const char *prodid);
    const char *GetFabId ();
    void SetFabId (const char *fabid);
    const char *GetNextFabId ();
    void SetNextFabId (const char *fabid);
    const char *GetWaferId ();
    void SetWaferId (const char *waferid=NULL);
    const char *GetNextWaferId ();
    void SetNextWaferId (const char *waferid);
    void UpdateWaferId();
    const char *GetPHId ();
    void SetPHId (const char *phid);
    const char *GetNextPHId ();
    void SetNextPHId (const char *phid);
    const char *GetUser ();
    void SetUser (const char *userid);
    const char *GetOpTime ();
    void SetOpTime (const char *optime);
    const char *GetPartText(ev_SiteNumber site = ev_AllSites);
    Expr & GetPartTextExpr();
    void SetPartText (const char *part_text, ev_SiteNumber site = ev_AllSites);
    const char *GetOperator ();
    void SetOperator (const char *op);
    const char *GetCadenceFilePath() const;
    const char *GetShift ();
    void SetShift (const char *shift);
    void SetLotRetest(bool);
    bool GetLotRetest() const;
    void SetLotRetestBins(const std::vector<int> &bins);
    void SetLotRetestBins(const std::vector<std::string> &bins);
    const IntArray &GetLotRetestBinNumbers() const;
    const Chrptr1dArray &GetLotRetestBinNames() const;
    
    void SetOverallWaferCoords(int x, int y, ev_SiteNumber site = 1);
    int  GetOverallWaferXCoord(ev_SiteNumber site = 1);
    int  GetOverallWaferYCoord(ev_SiteNumber site = 1);
    void SetWaferCoords(int x, int y, ev_SiteNumber site = 1);
    int  GetWaferXCoord(ev_SiteNumber site = 1);
    int  GetWaferYCoord(ev_SiteNumber site = 1);
    void StartOfWafer();
    void EndOfWafer();

    void StartOfLot();
    void EndOfLot();
    
			// *******  Tester Status  *************
    const char *GetTsName ();
    void SetTsName (const char *tshost);
    const char *GetTcName ();
    void SetTcName (const char *tchost);
    const char *GetTesterType ();
    void SetTesterType (const char *testertype);
    const char *GetLoadTime ();

    EV_DIAG_PROG_MODE IsDiagProg () const;
    void SetDiagProg (EV_DIAG_PROG_MODE diag_prog);
    boolean IsUserTypeProgram () const;
    bool IsUDSProgram() const;
    bool IsBoardDiagnostic() const;

	/* The concept is that the diagnostics themselves will setup loop information
	   by reporting it to the run-time object which in turn will report it here.
	   Then the BreakpointTool will see if it's a diagnostic breakpoint and if so,
	   present any diag loops available for execution by name. The user can then
	   select a loop to execute and the BreakpointTool will call the StartDiagLoop
	   service to execute the breakpoint. */

    void ClearDiagLoops();
    int AddDiagLoop(const char *name);
    void SetDiagBreakpoint();

    boolean DiagBreakpointValid() const;
    int GetNumDiagLoops() const;
    const char *GetDiagLoopName(int which) const;

    boolean StartDiagLoop(int which);
    boolean StopDiagLoop();

    int32 GetTesterPowerStatus () { return TesterPowerStatus; };
    void SetTesterPowerStatus (int32 status) { TesterPowerStatus = status; };

			// *******  Performance  *******************
    int32 GetParamCheck ();
    void SetParamCheck (int32 d);
    boolean GetCheckSpecsOnFlownode() const;
    void SetCheckSpecsOnFlownode(boolean);

    void SetNeedsParamCheck ();        // global flag indicating that param check is needed
    void ResetNeedsParamCheck ();
    boolean NeedsParamCheck () const;

    boolean GetFaultCheck()const;
    void SetFaultCheck(boolean);
    EV_TPA_LOAD_FLAG GetTpaLoadFlag() { return tpa_load_flag;};
    void SetTpaLoadFlag(EV_TPA_LOAD_FLAG flag) { tpa_load_flag = flag;};

    void SetSkipPatternLoad(boolean);
    boolean GetSkipPatternLoad();

    void SetForcePatternReload(boolean, boolean flow_level_scope = TRUE);
    void UpdateForcePatternReloadStatus(EVP_OverrideMode);
    boolean GetForcePatternReloadFlag();
    EVP_OverrideMode GetForcePatternReload(boolean flow_level_scope = TRUE);

    // *******  Generic Walk Configuration methods  ***
    void GenericWalkSetup (ev_GenericWalkServices service, ev_type obj_type);
    void SetGenericWalkExecuteFlags (ev_GenericWalkExecute flags);
    boolean HasGenericWalkExecuteFlags (ev_GenericWalkExecute flags) const;
    void GenericWalkProcessObject (BaseSymbol *obj);

    // *******  Collect Active Flow Threads Service methods  ***
    int AllocateTIPatternID(const EVO_TIPattern *);
    EVO_TIPattern *GetTIPattern(int id) const;
    void DeallocateTIPatternID(int id);

    int AllocatePatternLVID(const PatternLV *);
    PatternLV *GetPatternLV(int id) const;
    void DeallocatePatternLVID(int id);

    // UDIG: Alias Map Accesser functions.
    int AllocateAliasMapID(const UNO_AliasMap *);
    UNO_AliasMap *GetAliasMap(int id) const;
    void DeallocateAliasMapID(int id);

    int AllocateTranslationObjID(const TranslationObj *);
    TranslationObj *GetTranslationObj(int id) const;

    void SetPatternPid (int pid, BaseStatusObj *pat);
    BaseStatusObj *GetPatternPid (int pid);
    int NumPatternPid () const;

			// ******* Metrics gathering methods ******

    void InitExecuteTime ();
    void CalculateExecuteTime ();
    double evExecuteTime (boolean flag = (boolean)TRUE) const;
			// flag == TRUE then Nth execution, otherwise 1st
			// execution 

    double evIndexTime () const;

    void InitTestProgLoadTime();
    void CalculateTestProgLoadTime();
    double evTestProgLoadTime() const;

    double GetTPCacheLoadTime();
    void SetTPCacheLoadTime(double initload_time);
	
    double evPatternLoadTime() const;
    void CalcPatternLoadTime (double ref_time);
    double evTimingResolveTime() const;

    double evTimingCalibration() const;
    void CalcTimingCalibration(double ref_time);


    unsigned32 SharedMemoryUsage() const;
			// this is in the heap, and maybe for multiple test
			// programs
    unsigned32 VirtualMemoryUsage() const;
			// this is for the operator tool and ghost process

			// *******  ParamCheck   *********
    void SetPinFlag(int32 pgid, int32 value)
    { 
	if (IS_PIN(pgid)) 
	    PinFlagP[pgid] = value; 
	else 
	    PinFlagG[pgid - EV_GROUP_START] = value; 
    }
    int32 GetPinFlag(int32 pgid)
    { 
	if (IS_PIN(pgid)) 
	    return PinFlagP[pgid]; 
	else 
	    return PinFlagG[pgid - EV_GROUP_START]; 
    }
    void ResetPinInfo(int num_pins, int max_site);
    void SetPinLogP(int32 pgid, int32 value, ev_SiteNumber site = 1);
    void SetPinLogG(int32 pgid, int32 value) { if (pgid > EV_GROUP_START) PinLogG[pgid - EV_GROUP_START] = value; }
    int32 GetPinLog(int32 pgid, ev_SiteNumber site = 1)
    { 
	if (IS_PIN(pgid))
        {
            if (pgid >= EV_MAX_POSSIBLE_PINS)
                // Larger than EV_MAX_POSSIBLE_PINS indicates that the value is
                // a tester channel directly, and just needs to have the offset
                // subtracted off.
                return (pgid - EV_MAX_POSSIBLE_PINS);
            else
                return PinLogP[site][pgid];
        }
	else 
	    return PinLogG[pgid - EV_GROUP_START]; 
    }
    void SetCSIndex(int32 pgid, int32 value)
    { 
	if (IS_PIN(pgid)) 
	    CSIndexP[pgid] = value; 
	else 
	    CSIndexG[pgid - EV_GROUP_START] = value; 
    }
    int32 GetCSIndex(int32 pgid)
    { 
	if (IS_PIN(pgid)) 
	    return CSIndexP[pgid]; 
	else if (IS_PGID(pgid))
	    return CSIndexG[pgid - EV_GROUP_START]; 
	else
	    return 0;
    }
    int GetCSIndexSize()	{ return CSIndexG.LargestDefined(); }
    EVO_PTConstraint *GetConstraint(int32 pgid);
//     {
// 	return CSDef[GetCSIndex(pgid)].dref();
//     }
    EVO_PTConstraint *GetCSDefinition(int32 index);
      
    void SetConstraint(int index, EVO_PTConstraint *entry);
       
    int GetCSSize()
    {
	return CSDef.LargestDefined();
    }
    void NullCSDef(int index) ;

    void ResetResourceLookup ();
    void SetResourceFlags (int pin, int bit);
    int GetResourceFlags (int pin);
    void SetPinResourceFlags (int pin, const EV_PinResourceFlags &);
    void SetPecResourceFlags (int pin, const EV_PecResourceFlags &);
    EV_PinResourceFlags &GetPinResourceFlags (int pin);
    EV_PecResourceFlags &GetPecResourceFlags (int pin);
    void SetFLMYResource (ev_TesterResource Res, bool user_flmy_resource = false);
    ev_TesterResource GetFLMYResource (bool user_flmy_resource = false);

    BaseSymbol *GetSetupFunc (const EV_Pgid &pgid);
	
			// *******  Break    ********
    void PushBreakPt (const char *name);
    void PopBreakPt ();
    int GetBreakSize ();
    void ClearBreakStack ();
    Chrptr1dArray *GetBreakStack ();
    int GetExecNestLevel () const	{ return ExecNestLevel; };
    void SetExecNestLevel (int);

    int GetCadenceExecNestLevel () const	{ return CadenceExecNestLevel; };
    void SetCadenceExecNestLevel (int);

    boolean AtBreakPoint() const;
    void SetAtBreakPoint(boolean state, bool fromIdeDebug = false);

			// *******  ExtIntf  ********************
    void SetActiveExtIntf (BaseSymbol * symbol);
    BaseSymbol *GetActiveExtIntf ();

			// *******  Trigger  *******************
    void SetActiveTrigger (BaseSymbol * symbol);
    BaseSymbol *GetActiveTrigger ();

			// still need to implement etic stuff
    const EV_TriggerSet *GetEticTriggerSet(int which);
    void InsertEticTriggerSet(int where, EV_TriggerSet* set);
    void DeleteEticTriggerSet(int which);
    
    void ResetTestIdTriggers();
    EV_TRIG_BIT_FIELD CheckTestIdTrigger(const char *str,EV_TRIG_TYPE type);
    
    void SetLastDlogBits (EV_TRIG_BIT_FIELD bits)	{ LastDatalogBits = bits; };
    EV_TRIG_BIT_FIELD GetLastDlogBits ()	{ return LastDatalogBits; };
    EV_TRIG_BIT_FIELD CheckEventAndReport (int id);
    EV_TRIG_BIT_FIELD CheckEventTrigger(int id);
    EV_TRIG_BIT_FIELD CheckTrigger (statement_id id, EV_TRIG_TYPE trig_type);
    void ResetTrigger ();

			// *******  Object class Triggering *********
    EV_TRIG_BIT_FIELD CheckObjectTrigger (ev_type type, EV_TRIG_TYPE trig_type)
    {
	if (trig_type == EV_TRIG_BEFORE)
	    return EV_TRIG_BIT_FIELD(GlobalBits |
				     BeforeObjectTrigger[type].CheckTrigger ());
	else if (trig_type == EV_TRIG_AFTER)
	    return EV_TRIG_BIT_FIELD(GlobalBits |
				     AfterObjectTrigger[type].CheckTrigger ());
	else
	    return EV_TRIG_BIT_FIELD(GlobalBits);
    }
    void ResetObjectTriggers();
    void SetBreakFilter (EV_FILTER_TYPE bfilter);
    EV_FILTER_TYPE GetBreakFilter ()
    {
	return BreakFilter;
    }
    void SetDlogFilter (EV_FILTER_TYPE dfilter);
    EV_FILTER_TYPE GetDlogFilter ();
    void CheckAndUnjamDlogFilters ();				/* Check to see if any DLogN filter is Jammed, and if so UnJam the same */
    void SetTraceFilter (EV_FILTER_TYPE tfilter);
    EV_FILTER_TYPE GetTraceFilter ()
    {
	return TraceFilter;
    }
    void SetFailOverRideFilter (EV_FILTER_TYPE ofilter);
    EV_FILTER_TYPE GetFailOverRideFilter ()
    {
        return FailOverRideFilter;
    }
    EV_TRIG_BIT_FIELD GetGlobalBits ();
    EV_TRIG_BIT_FIELD GetPureGlobalBits ();	// LTXun16636
    void SetGlobalBits (EV_TRIG_BIT_FIELD bits)
    {
	GlobalBits = bits;
    }
    void SetCounter (int counter, int value);
    int GetCounter (int counter);
    void IncCounter (int counter, int increment);
    void ResetCounters ();
    int GetCounterSize ();
    FILE *GetTrigOutputStream (int io_select)
    {
	return get_execfp(( IO_SOURCE )io_select );
    }
    int32 GetMaxCounterIndex ()
    {
	return MaxCounterIndex;
    }
    void SetMaxCounterIndex (int ii)
    {
	MaxCounterIndex	= ii;
    }
    void SetBeforeFailCount(int numvec, ev_SiteNumber site = ev_AllSites);
    int  GetBeforeFailCount(ev_SiteNumber site = ev_AllSites);
    void SetAfterFailCount(int numvec, ev_SiteNumber site = ev_AllSites);
    int  GetAfterFailCount(ev_SiteNumber site = ev_AllSites);

			// *******  Timers and Expressions  *******
    boolean IsEager()
    {
	return EagerEvaluation;
    }
    void SetEager();
    void ResetEager();
    void StartTimer (int timer_index);
    double ReadTimer (int timer_index);
    int32 GetMaxTimerIndex ()
    {
	return MaxTimerIndex;
    }

    TransCounter64 GetPersistance (ExprPersistanceType persist);
    void StrobePersistance (ExprPersistanceType persist);
			// "Kills" all expression values that have
			// LIMITED_PERSISTANCE of persist. 
    ExprAttributeType GetExprAttribute() const
    {
	return expr_attribute;
    }
    void SetExprAttribute(ExprAttributeType value)
    {
	expr_attribute = value;
    }
    const ExprPtr& GetLastAttributeExpr() const
    {
	return  last_attr_expr;
    }
    void SetLastAttributeExpr(const ExprPtr&expr)
    {
	last_attr_expr = expr;
    }
    void IncNumberOfExpressions()
    {
	NumberOfExpressions++;
    }
    void DecNumberOfExpressions()
    {
	NumberOfExpressions--;
    }
    int GetNumberOfExpressions() const
    {
	return NumberOfExpressions;
    }
    void SetExprSystemEnumsLoaded() {
	ExprSystemEnumsLoaded = true;
    }
    bool IsExprSystemEnumsLoaded() const
    {
	return ExprSystemEnumsLoaded;
    }
    ExprEnumArray& GetExprEnumList()
    {
	return ExprEnumList;
    }


			// *******  Datalog  **********************
    const char *GetDlgHeader ();
    void SetDlgHeader (const char *s);
    const char *GetDlgComment ();
    void SetDlgComment (const char *s);
    EVO_DLMid1d *GetImmediateArray();
    EVO_DLMid1d *GetBufferedArray();
    UTL_DLMethod1D &GetUTLDlogImmediate();
    UTL_DLMethod1D &GetUTLDlogBuffered();
    Chrptr1dArray &GetUTLDlogFormatNames();
    evm_MethodPtrRecArray &GetUTLDlogImmediateRecs();
    evm_MethodPtrRecArray &GetUTLDlogBufferedRecs();
    int GetDlgSamplingSize(int dlog_index = 0);
    void SetDlgSamplingSize(int s, int dlog_index = -1);
    boolean GetExtendedDlog ();
    void SetExtendedDlog (boolean mode);
    boolean GetDlogAllDeviceInfo ();
    void SetDlogAllDeviceInfo (boolean mode);
    boolean GetDlogAllSegmentInfo ();
    void SetDlogAllSegmentInfo (boolean mode);
    boolean GetMulticolumnDlog ();
    void SetMulticolumnDlog (boolean mode);
    boolean GetDlogAllTestDescInfo ();
    void SetDlogAllTestDescInfo (boolean mode);
    void SetCollectTestSummaryInfo (boolean mode);
    boolean GetCollectTestSummaryInfo ();
    void SetUniformDlogUnitsScaling (boolean mode);
    boolean GetUniformDlogUnitsScaling ();
    Expr* GetTestIdFilter(int dlog_index);
    void SetTestIdFilter(int dlog_index, const char* filter);
    Expr* GetFileDestinationExpr(int dlog_index);
    const char* GetFileDestination(int dlog_index);
    void SetFileDestination(int dlog_index, const char* dest);
    Expr* GetDlgFileFreq(int dlog_index);
    void SetDlgFileFreq(int dlog_index, const char* freq);
    int GetDlgFuncFails();
    void SetDlgFuncFails(int f); 
    int GetDlgScanFails();
    void SetDlgScanFails(int f); 
    boolean GetDefaultDlogMode();
    void SetDefaultDlogMode(boolean m);
    int GetDefaultDlogBefore();
    void SetDefaultDlogBefore(int b);
    void SetDlogSetupTime(const char *time);
    bool GetUTLDlogAttribute(int dlog_index, int attr_index);
    void SetUTLDlogAttribute(int dlog_index, int attr_index, bool value);
    bool GetFuncDlogPinsEnable();
    void SetFuncDlogPinsEnable(bool enable);
    bool GetScanDlogEnable();
    void SetScanDlogEnable(bool enable);
    void SetEnableEnhancedChars(bool enable);
    bool GetEnableEnhancedChars();

    Expr *GetDlogType(int dlog_index);
    void  SetDlogType(int dlog_index, const char *type);
    void  SetDlogType(int dlog_index, bool inlineQA);
    bool  IsDlogTypeInlineQA(int dlog_index);

			// *******  Summary  *********************

    boolean GetUpdateFinal (ev_SiteNumber site = ev_AllSites);
    void SetUpdateFinal (boolean b,ev_SiteNumber site = ev_AllSites);
    boolean GetClearPartial (ev_SiteNumber site = ev_AllSites);
    void SetClearPartial (boolean b,ev_SiteNumber site = ev_AllSites);
    boolean GetClearFinal (ev_SiteNumber site = ev_AllSites);
    void SetClearFinal (boolean b,ev_SiteNumber site = ev_AllSites);
    void SummaryNotify ( ev_summary_param1 ); // 105275 bintool doesnt clear counts at summary.  
    boolean GetUpdateBreakout();
    void SetUpdateBreakout(boolean b);
    const char *GetSumHeader ();
    void SetSumHeader (const char *s);
    const char *GetSumComment ();
    void SetSumComment (const char *s);
    EV_SummaryType getSummaryType() { return m_summaryType; }
    void setSummaryType(EV_SummaryType type);

   private:
      EVX_LOT_TYPE_SUMMARY my_lotType;

      EV_SummaryType m_summaryType;

   public:
      EVX_LOT_TYPE_SUMMARY getLotTypeSummary( void ) const;
      bool                 setLotTypeSummary( EVX_LOT_TYPE_SUMMARY the_type );

      const char*          GetLotTypeSummary( void ) const;
      EVX_LOT_TYPE_SUMMARY SetLotTypeSummary( const char* the_type );

      const char*          GetReportSummary( void ) const;
      bool                 SetReportSummary( const char* the_type );

			// *******  Tester Init & Quick Diag  *****
    const char *GetInitHeader ();
    void SetInitHeader (const char *s);
    const char *GetInitComment ();
    void SetInitComment (const char *s);

			// *******  Test Prog Output  ************
    const char *GetTPHeader ();
    void SetTPHeader (const char *s);
    const char *GetTPComment ();
    void SetTPComment (const char *s);
    
			// ******  Function Key Map  ************

			// *******  Options Array  ***************
    EVO_OptionArray *GetOptionArray ()
    {
	return &TestOptions;
    }

			// *********   SharedString Table   ******
    EVO_SymbolTable &GetSymbolTable () { return SymbolTable; }
    SharedString2dArray& GetSharedStringTable() { return SharedStringTable; }
    TransCounter64 GetSharedStringTransactionCount() const
    {
	return SharedStringTransactionCount;
    }
    TransCounter64 SetSharedStringTransactionCount()
			// Should be called only by the SharedString class. 
    {
	return SharedStringTransactionCount = ev_SystemAssignTransactionCount();
    }

    TransCounter64 GetCalTransactionCount() const
    {
        return CalTransactionCount;
    }
    TransCounter64 SetCalTransactionCount()
    {
        return CalTransactionCount = ev_SystemAssignTransactionCount();
    }
			// *******  Test Prog TP  ***************
    void PutRev (int maj, int min)
    {
	tr_assert ((MajorRev == -1) && (MinorRev == -1));
	MajorRev = maj;
	MinorRev = min;
    }

    void SetStatusBits(EVG_StatusFlags flags) { StatusFlags |= flags; }
    void ResetStatusBits(EVG_StatusFlags flags) { StatusFlags &= ~flags; }
    bool TestStatusFlag(EVG_StatusFlags flags) const { return (StatusFlags & flags) != 0; }

    unsigned int GetChangeFlags () { return ChangeFlags; }
    void SetChangeFlags (unsigned int mask) { ChangeFlags |= mask; }
    void ResetChangeFlags (unsigned int mask) { ChangeFlags &= ~mask; }
    unsigned int TestChangeFlags (unsigned int mask)
    {
	return ChangeFlags & mask;
    }

    void ParseAllControls();			// will find and initialize all controls
		// Mode controls, used to control new mode behaviors of the software
    bool CheckModeControl(EVG_ModeControls cont) const
    {
        return GetModeControlValue(cont);
    }
    void ModifyModeControls(unsigned32 defs, unsigned32 force, unsigned32 mask);
				// these services are intended for the user interface
    int GetNumberModeControls() const;		// will return total number of supported controls
    const char *GetModeControlName(int index) const;		// name for mode control row (GUI)
    bool GetModeControlValue(int index) const;			// present state of control **************************************************   delete   ****************************

    // tasatrya, SPR151526
    bool GetConfigVariableValue(const char* SectionName, const char* ConfigVar, char* zsValue); // present value of config variable
    bool GetConfigVariableValue(const char* SectionName, const char* ConfigVar, char* zsValue, int &type);
                                                                                          //
    bool GetConfigVariableForce(const char* SectionName, const char* ConfigVar, bool& bForce); // present force of config variable

    const char* GetConfigVariableHeader(const char* SectionName, const char* ConfigVar);
    int GetNumberOfConfigVariables(const char* SectionName);
    const char* GetConfigVariableName(const char* SectionName, int iNdx);
    int GetConfigVariableType(const char* SectionName, const char* ConfigVar);
    bool GetConfigVariableLocal(const char* SectionName, const char* ConfigVar);

    int GetNumberOfConfigSections();
    const char* GetConfigSectionName(int iNdx);
    const char* GetSectionHeader(int iNdx);

    int SectionExists(const char* szSection);
    int VariableExists(const char* szSection, const char* szVar);


    bool GetModeControlForce(int index) const;			// is the state forced (I.E. fixed)?
    void SetModeControl(int index, bool state);			// if force is false, modify the state
    bool GetModeControlFlags(unsigned32 &defs, unsigned32 &force, unsigned32 &mask);

    // tool support
    const char *GetModeCtrlValue(const char *token, bool &force);
    bool        SetModeCtrlValue(const char *token, bool value);

		// User controls, used to configure enhancements, bug fixes, errors, etc.
    bool CheckUserControl(EVG_UserControls cont) const
    {
	return  ((cont >= 0) && (cont < 64) && (UserControlFlags & ((int64)1 << cont))) ? true : false;
    }
    int GetNumberUserControls() const;		// will return total number of supported controls
    const char *GetUserControlName(int index) const;		// name for user control row (GUI)
    bool GetUserControlValue(int index) const;			// present state of control
    void SetUserControlValue(EVG_UserControls cont, bool state);
    
    // Verify Bin Mode has a global setting, but it can be overridden within a sub-flow. Track the
    // overrides with a stack since we can have nested subflows.
    IntStack VerifyBinModeSubFlowStack;
    void PushVerifyBinMode (bool verify_bin);
    void PopVerifyBinMode();
    bool GetVerifyBinMode();

    int GetProgNumber() { return TestProgNumber; }

    void SetActiveLoadboard (BaseSymbol * symbol);
    bool SetActiveLBNoExec(BaseSymbol *symbol, bool rememberPrevious);
    BaseSymbol *GetActiveLoadboard ();
    void UnSetActiveLoadboard (BaseSymbol * symbol);
			// unset the ActivedLoadboard, if it is the same one
			// pointed to by symbol. 
    void SetDefaultLoadboard (BaseSymbol * symbol);
    BaseSymbol *GetDefaultLoadboard ();
    void ClearActiveLoadboard();
    void ClearDefaultLoadboard();
    void FreezeGdts(); // find and freeze gdts when loadboard changes 123169 VG

    void SetActiveNewFlow (BaseSymbol * symbol);
    BaseSymbol *GetActiveFlow ();
    BaseSymbol *GetActiveNewFlow ();
    void UnSetActiveFlow (BaseSymbol * symbol);
    // unset the ActivedFlow, if it is the same one pointed
    // to by symbol. 
    void SetDefaultNewFlow (BaseSymbol * symbol);
    BaseSymbol *GetDefaultNewFlow ();
    void ClearActiveNewFlow();
    void ClearDefaultNewFlow();

    BaseSymbol *GetActiveBinMap () const;
    void SetActiveBinMap (BaseSymbol *);
    BaseSymbol *GetDefaultBinMap () const;
    void SetDefaultBinMap (BaseSymbol *);
    void ClearActiveBinMap();
    void ClearDefaultBinMap();

    void SetActiveWaferMap (BaseSymbol * symbol);
    BaseSymbol *GetActiveWaferMap () const;
    void SetDefaultWaferMap (BaseSymbol * symbol);
    BaseSymbol *GetDefaultWaferMap () const;
    void ClearActiveWaferMap();
    void ClearDefaultWaferMap();

    void SetActivePatternMap (BaseSymbol * symbol);
    BaseSymbol *GetActivePatternMap () const;

    bool SetActiveLimitTable( BaseSymbol* the_sym );
    BaseSymbol* GetActiveLimitTable( void );
    void SetDefaultLimitTable( BaseSymbol* the_sym );
    BaseSymbol* GetDefaultLimitTable( void );
    void ClearActiveLimitTable();
    void ClearDefaultLimitTable();

    void SetActiveTest (BaseSymbol * symbol);
    BaseSymbol *GetActiveTest () { return ActiveTest.dref(); }
    void UnSetActiveTest(BaseSymbol *test);

    void SetActiveTestBlock (const UUT_Block * symbol);
    const UUT_Block *GetActiveTestBlock () { return ActiveTestBlock.dref(); }
    void UnSetActiveTestBlock();

    EV_PinGroupList *GetGroupList () { return &GroupList; }
    IntArray &GetGroupFlags() { return GroupFlags; }
    IntArray &GetGroupTransactionCount() { return GroupTransactionCount; }
    void SetTotalPass (int num,ev_SiteNumber site = ev_AllSites);
    int GetLastBin ();
    void SetTotalFail (int num,ev_SiteNumber site = ev_AllSites);
     /***** need member function body in TestProg.cxx ****/
    int GetTotalPass (ev_SiteNumber site = ev_AllSites);
    int GetTotalFail (ev_SiteNumber site = ev_AllSites);
     /***** end ******/
    void SetTotalPassFinal (int num,ev_SiteNumber site = ev_AllSites);
    void SetTotalFailFinal (int num,ev_SiteNumber site = ev_AllSites);
     /***** need member function body in TestProg.cxx ****/
    int GetTotalPassFinal (ev_SiteNumber site = ev_AllSites); 
    int GetTotalFailFinal (ev_SiteNumber site = ev_AllSites);
     /***** end ******/

    void BackOutBinResult (int soft_bin, int hard_bin, ev_SiteNumber site,
                           const char *bin_name = NULL);

    EV_Mcl &GetPTRanges () { return PTRanges; }
    EV_Mcl &GetPTOneTime () { return PTOneTime; }

    EVc_ProgramConfigList &GetProgramConfig() { return ProgramConfig; }
    
    void Save (FILE * file = stderr, int indent = 0);

			// ******** Global Window Notify *************
			// Allows all tools (that are registered with any
			// BaseSymbol) to be notified together 
    void GlobalRegister (long WindowID);
    void GlobalRegisterSocket( unsigned the_SocketID );
    void GlobalUnregister (long WindowID);
    void GlobalUnregisterSocket( unsigned the_SocketID );
    void GlobalUpdate (int p1 = (int) EV_GLOBAL_REFRESH,
		       int p2 = -1, int p3 = -1, int p4 = -1);
      void update_window_of_type( ev_type the_type,
                                  int     the_p1 = ( int )EV_GLOBAL_REFRESH,
                                  int     the_p2 = -1,
                                  int     the_p3 = -1,
                                  int     the_p4 = -1 );

			// ******** FlowNode Ids ******************
    int AllocateFlowNodeId (const EVO_FlowNode &fn);
    void DeallocateFlowNodeId (int fid);
    const EVO_FlowNode *GetFlowNode (int fid) const;
    
			// ******** SpecTable Ids ******************
    int AllocateSpecId (const EVO_Spec &spec);
    void DeallocateSpecId (int sid);
    const EVO_Spec *GetSpec (int sid) const;
    int GetNumSpecs () const;

			// ******** Mask Ids ******************
    int AllocateMaskId (const EVO_Mask &mask);
    void DeallocateMaskId (int mid);
    const EVO_Mask *GetMask (int mid) const;

			// ******** Spec Cxt Ids ******************
			// The Spec Cxt Array is indexed by SpecID + 1 and contains an integer that
			// represents the EVs_MaskCatPair union defined above. There is a single
			// integer stored at the beginning of the array that will contain the
			// the calibration ID number.
    int GetSpecCxtID(const VIntArray &cxt);
    boolean StuffSpecCxt(int cid, VIntArray &cxt);
    
			// *********** PSeq and MSD Ids **********************
    int AllocateDigitalId (const EV_DigitalBase &digital);
    void DeallocateDigitalId (int id);
    const EVO_PatSetup *GetPatSetup (int id) const;
    //ev_dig_controller_t GetDigitalType (int id) const;

			// ******** Levels Ids ******************
    int AllocateLevelsId (const BaseSymbol &level);
    void DeallocateLevelsId (int id);
    BaseSymbol *GetLevels (int id) const;
        
			// ******** Calibration Ids ******************
    int	AllocateCalibrationId();
    boolean StandardCalDone() const
    {
        return boolean(NextCalID != EVO_Calibration::StandardCalID);
    }

			// ******** WaveformTable Ids ******************
    int AllocateWaveformTableId(const UNO_WaveformTable&);
    void DeallocateWaveformTableId(int id);
    const UNO_WaveformTable *GetWaveformTable(int id) const;
    int GetNumWaveformTables() const;

                        // ******** Object IDs *******************
    int AllocateObjectId(const BaseSymbol &object);
    void DeallocateObjectId (int id);
    BaseSymbol *GetObject(int id) const;

			// ******** Adapterboard Capacitance Calibration ******************
    void SetCapCalFlag(boolean flag) { CapCalValid = flag; }
    boolean GetCapCalStatus() { return CapCalValid; }

			// ******** Pattern Labels (for pattern label
			// expressions) ** 
    EV_Plid	AllocatePatternLabelIndex(const EV_PatternLabelDataPtr &);
    void	DeallocatePatternLabelIndex(const EV_Plid &id);
    EV_PatternLabelData *GetPatternLabelData(const EV_Plid &id);
			// ******* Stored State Id Methods *************
    boolean ValidSSId(int Id) const
    {
	return ((boolean) (StoredStateIdList[Id] != 0));
    }
    boolean ValidSSId(int Id, unsigned32 tc);
    void ClearSSId(boolean ClearTPA = (boolean)FALSE);
			// clear the stored state ID
    void ClearPGID();	// clear the PGID

    void AddSSId(int Id, const ev_StoredStateId &SSID);
    void DeleteSSId(int Id);

    unsigned32 GetSSCnt() const { return(StoredStateTotal); }
    boolean GetSSFlag() const { return(StoredStateEnable); }
    void SetSSFlag(boolean Flag)
    {
        SharedMemory::lock shmLock;
		// must have this otherwise we get into a weird state
        StoredStateEnable = Flag;
    }


			// ******* TestId ********************
    ev_TestId::DataType	GetMajorIdType();
    ev_TestId::DataType	GetMinorIdType();
    const char*	GetTestId();
    int GetTestIdInt();
    const char* GetMajorId();
    int GetMajorIdInt();
    const char* GetMinorId();
    int GetMinorIdInt();
    void SetMajorId(const char*);
    void SetMajorId(int);
    void SetMinorId(const char*);
    void SetMinorId(int);
    void SetConcatString(const char*);
    const char* GetConcatString();
    void SetMode(ev_TestId::IntegerMode);
    ev_TestId::IntegerMode	GetMode();
    int GetNextMajorIdDefault();
    void FormatNextMajorIdDefault(char* buf, int buflen);  
			// Increments
    int GetMajorIdDefault();
			// No increment
    void SetNextMajorIdDefault(int);
    const char* GetGeneratorString();
    void SetGeneratorString(const char*);
    ev_TestId& GetTestIdObj() { return TestId; }

			// ******* Ascii IO *********************
    void SetAIOFileOverlay(boolean flag) { aio_overlay_files = flag; }
    boolean GetAIOFileOverlay() const { return aio_overlay_files; }
    void SetAioDefaultFile(const char *s);
    const char* GetAioDefaultFile();
    void SetAioDefaultFullFilename( const char* the_fullname ); 
    const char* GetAioDefaultFullFilename( void );
    void SetAioDefaultPath(const char *s);
    const char* GetAioDefaultPath();

			// ******* SpecAscii IO ****************
    ev_SpecSyntaxMode GetSpecSyntaxMode() const { return SpecSyntaxMode; };
    void SetSpecSyntaxMode(ev_SpecSyntaxMode mode) { SpecSyntaxMode = mode; };
  
			// ******* PGID ************************
    int InsertPin(EVO_Pin* pin);
    void DeletePin(int pgid);
    EVO_Pin* GetPin(int pgid);
    const EVO_Pin *GetPinSafe(int pgid) const;
    PackagePin* GetPackagePin(int pgid);


			// ******* RunTime info ******************
    void SetActiveEVOFlowNode(const EVO_FlowNodePtr &fn) { ActiveEVOFlowNode = fn; };    
    void SetActiveMSD(const EVO_MSDPtr &msd);
    void SetActivePatSetup(const EVO_PatSetupPtr &patsetup);
    EVO_FlowNode* GetActiveEVOFlowNode();
    EVO_MSD* GetActiveMSD();
    EVO_PatSetup* GetActivePatSetup();
    EV_DigitalBase* GetActiveDigital() const;
    void SetActiveDigital (const EV_DigitalBase *digital_base);

			// ******* Multisite Interface ******

    ev_SiteNumber	GetDisplayableSite() const;
    void		SetDisplayableSite(ev_SiteNumber);

    ev_SiteInfo&	GetViewableSites();
    void		SetViewableSites(ev_SiteNumber);
    void		SetViewableSites(const ev_SiteInfo &);

    ev_SiteInfo&	GetLoadedSites();
    ev_SiteInfo&	GetSelectedSites();
    ev_SiteInfo&	GetEnabledSites();
    ev_SiteInfo&	GetActiveSites();
    ev_SiteInfo& 	GetOverallLoadedSites();
    ev_SiteInfo&	GetOverallSelectedSites();

    void RemoveSelectedSite (ev_SiteNumber);
    void AddSelectedSite (ev_SiteNumber);
    void RemoveLoadedSite (ev_SiteNumber);
    void AddLoadedSite (ev_SiteNumber);
    void RemoveOverallSelectedSite (ev_SiteNumber);
    void AddOverallSelectedSite (ev_SiteNumber);
    void RemoveOverallLoadedSite (ev_SiteNumber);
    void AddOverallLoadedSite (ev_SiteNumber);

    void DebugDump(FILE *fout,
		   int indent,
		   const char* section);

    //Solve of hiding the base class method with the new compiler workshop 6
    void DebugDump(FILE *fout = stderr, int indent = 0) const
    {
       EV_TestProg * non_const_this = (EV_TestProg *) this;
       non_const_this->DebugDump( fout, indent, NULL ); 
    }


    EVP_ExecutionMode GetExecutionContext ();
    EVP_ExecutionMode GetActiveExecutionContext ();
    const ev_SegmentExecModes& GetSegmentExecModes () const;

			// ********* Segment Stuff **********

    ev_VSegmentInfo       &GetSegmentContext();
    int                    GetTestDomainSetId (ev_TestSectionInfo &NewTestSection, boolean CreateIfNotFound);

    ev_SegmentConfig &GetInstalledBoardConfig ();

			// ********* Concurrent Test Section Stuff **********
    void                   SetActiveSection (int sec);
    int                    GetActiveSection () const;

    void                   SetActivePhase (int phase);

    EV_BasePeriodSpec& GetBasePeriodSpec() { return BasePeriodSpec; }
  
  
			// ********* Format Set object stufff **********
    UNO_WaveformFormat *      GetWaveformFormatObject (int format_id);
    UNO_FormatSet *           GetFormatSetObject (const char *format_set_name);
    UNO_WaveformFormat *      GetWaveformFormatObject (const char *format_set_name, const char *format_name);
    int                       RegisterFormatSetObject (UNO_FormatSet* fmtSetPtr);
    void                      UnregisterFormatSetObject (UNO_FormatSet* fmtSetPtr);
    int                       GetNumWaveformFormats (const char *format_set_name, evWaveformFormatType format_type, VIntArray &ids);

    int                       GetWaveformFormatLastID() { return wfsLastId; }
    void                      IncrWaveformFormatLastID() { wfsLastId++; }

private:
    void               DeleteAllWaveformFormats (void);
    int                SetSegmentContext (int vsegid);
    ev_VSegmentInfo   &UnSetSegmentContext ();

    // Object to be used by ev_VSegmentContext, identifying empty context stack
    ev_VSegmentInfo     Empty_VSegmentInfo;

public:

    void SetExternalAccessObject(ExternalAccessObject* eao) { EAO = eao; }
    void IncrementNextWaferId();  // Added jcp 100796

    // TranslationPath methods, Get and Set, used for pattern translation
    
    TranslationPath* GetTranslationPathObj() { return translation_path.dref(); }
    void SetTranslationPath(TranslationPath* trans_path) { translation_path = trans_path; }

    ev_DataArrayList &GetDataArray () 		{ return DataArray; };


       /********* EVX StateNotification interface  *************/
    GenerateStateNotification * GetStateNotificationPtr(bool displayErr = true);
    void EVXStateNotification(const EVX_PROGRAM_STATE program_state, const char *text_msg);
    void EVXStateNotification(const int array_size, const int site[], const int dnum[], const int sw_bin[], const int hw_bin[], const int pass[], const LWORD dsp_status = 0);
    void EVXStateNotification(const EVX_STATE evx_state);
    
     // re-integration of profiler into R10 LTXun00311 9-17-98 VG
    void set_profiler_status ( int value ){ EVProfilerOperationStatus = value; }
    void set_profiler_mode ( EVX_PROFILER_MODE value ){ EVProfilerOperationMode = value; }
    void set_profiler_tctpa  ( unsigned value ){ EVProfilerTcTpa = value; }
    void set_profiler_name ( const char *name );
    int get_profiler_status() { return EVProfilerOperationStatus; }
    EVX_PROFILER_MODE get_profiler_mode() { return EVProfilerOperationMode; }
    unsigned get_profiler_tctpa() { return EVProfilerTcTpa; }
    const char *get_profiler_name();

      void set_profiler_path( const char* the_path );
      const char* get_profiler_path( void ) const;
      void set_profiler_file( const char* the_file );
      const char* get_profiler_file( void ) const;
      void set_profiler_presentation( unsigned value ) { EVProfilerPresentation = value; }
      unsigned get_profiler_presentation( void ) const { return EVProfilerPresentation; }
      void set_profiler_precision( unsigned value ) { EVProfilerPrecision = value; }
      unsigned get_profiler_precision( void ) const { return EVProfilerPrecision; }
      void set_profiler_unit( const char* the_unit );
      const char* get_profiler_unit( void ) const;

    void set_profiler_enable_statistics(bool enable) { EVProfilerEnableStatistics = enable;}
    bool get_profiler_enable_statistics() const { return EVProfilerEnableStatistics; }
    void set_profiler_sample_size(int sz) { EVProfilerSampleSize = sz; }
    int get_profiler_sample_size() const { return EVProfilerSampleSize; }

    void IncrementArrayIdAllocations() { ArrayIdAllocations++; }
    void IncrementArrayIdDeallocations() { ArrayIdDeallocations++; }
    int GetArrayIdAllocations() { return ArrayIdAllocations; }
    int GetArrayIdDeallocations() { return ArrayIdDeallocations; }
    
  /*******************ProgramControl Interface *******************/
  ProgramControl *GetProgramControlPtr();
      static ProgramControl* programControlInstance( void );

  /*******************Pattern Loading Statenotification************/
  private:
    int TotalPatterns;  
    signed int PatternLoadedSize;
    signed int TotalPatternSize;
    int PatternsLoaded;
    int LastPercentageDisplayed;
    int Resolution; 
  public:
    void RecalcPercentage();
    void SetLastPercentageDisplayed(int value);
  
    int GetTotalPatterns() { return  TotalPatterns; }
    signed int GetPatternLoadedSize() { return PatternLoadedSize ; }
    signed int GetTotalPatternSize() { return TotalPatternSize ; }
    int GetPatternsLoaded() { return PatternsLoaded ; }
    int GetLastPercentageDisplayed() { return LastPercentageDisplayed; } 
    int GetResolution() { return Resolution; }

    void IncrPatternLoadedSize(int pattsize);
    void IncrPatternsLoaded();

  /****************** Process Running Query Interface ***********/
  /* Add to the following enum to check if a process is running.
     Currently only breakTool is here but if the test
     program needs to know about other processes here's where to add 
     them.
     */
  enum ENV_SET_OF_PROCS { /* This is a bit field enum */
    ENV_breakTool       = 1,
    ENV_MAX_PROCESS     = 2
  };

  boolean setEnvProcessRunning(ENV_SET_OF_PROCS procName, int pid);  /* set process up */
  boolean isEnvProcessRunning(ENV_SET_OF_PROCS procName); /* check if process is up */
  boolean set_expr(const char *expr_name, int expr_value, ev_SiteNumber sn=ev_AllSites);
  //The type const char * can be used to jam a string or an expression.
  //The boolean jamExpr is used to determine which.
  //if jamExpr is TRUE then an expression is jammed. 
  //FALSE then a string is jammed.
  boolean set_expr(const char *expr_name, const char *expr_value, boolean jamExpr=FALSE, ev_SiteNumber sn=ev_AllSites );

  /* This is used to get system variables from shmmem for
     cadence and clients.
     expr_name is the name of the expression.
     Returns the value of the expression.
     */
  void get_expr(const char *expr_name, double &value, ev_SiteNumber sn=1);
  void get_expr(const char *expr_name, int &value, ev_SiteNumber sn=1);
  const char *get_expr_string(const char *expr_name, ev_SiteNumber sn=1);
  
  

  
  int GetCurExecutionNo() { return CurExecutionNo; }
  void UpdateCurExecutionNo() { ++CurExecutionNo; }

  void SetTCLocP (int32 tester_channel, int32 pin, int32 site);  // Fills TCLocP with pin and site per tester channel index.
  boolean GetTCLocP ( int32 tester_channel, int32 &pin, int32 &site);  // given tester channel, fill pin and fill site.

  //  Generic fix for when a Bad Window error occurs : LTXun23173 M.Marquez/V.Greene
  int UnregisterAll( long windowid );   

private:
      void SaveDatalogObject( FILE* the_file = stderr, int the_indent = 0 );
      void SaveDatalogObjectHelper( int the_index,  FILE* the_file,
                                    int the_indent, int   the_imm_total,
                                    int the_buf_total );
  int CurExecutionNo;
  
      // This is for holding the PGID created when doing a datalog on fail mode.
      // Because it is needed to be one instance per test program.
      IntArray my_PgidCacheHolder;
      int      my_PinCacheNum;
      boolean  my_PgidCacheInitialized;
  
      void destroy_PgidCacheHolder( void );  // only be called from destructor

      // Indicates if a diagnostic test program is loaded and executed on HEAD 2 (if configured).
      boolean PinMapCxtHD2;
      double  my_eva_revision;

      unsigned int DLogExprJamFlag;

      // BreakId is used for storing the current breakpoint no. This is set by the BreakPointTool and
      // is used to reset the state of test program after execution of certain operations
      // like TesterResourceReport and TimingValidate which change the state of test program intermediately. 
      int BreakId;

      // AdapterboardValid is used to block test execution if the Loadboard::ResolveAndLoad method cannot
      // properly Validate all the PinType's for each pin.
      boolean AdapterboardValid;
    
#ifdef UNUSED_CADENCE
      // This is used to identify if the calls are being made from Cadence or not 
      int InCadence;
#endif // UNUSED_CADENCE

      // diana, 9/2006
      // This new expression table gives us the capability to have expressions whose name
      // name is globally scoped, i.e. they do not have to be scoped to their parent, as
      // in ParentName.ExprName. 
      EV_GlobalExprTable globalExprTable;

   public:
      EV_Pgid ev_GetCachedPgid( void );  // Get PGID for datalog on Fails Mode.
      boolean GetPinMapCxtHD2() { return PinMapCxtHD2; }
  
      //  Used while loading and executing diagnostics on head2. See 
      //  LoadLoadboard () in file Ghost.cxx for details  
      void SetPinMapCxtHD2(boolean hdflag) { PinMapCxtHD2 = hdflag; }
  
      void set_eva_revision( double the_revision )
            { my_eva_revision = the_revision; }
      double get_eva_revision( void ) const { return my_eva_revision; }

      void SetBreakId(int id) { BreakId = id; }
      int GetBreakId() { return BreakId; }
      void IncrementBreakId() { ++BreakId; }
    

      void SetAdapterboardValid(boolean valid) { AdapterboardValid = valid; }
      int GetAdapterboardValid() { return AdapterboardValid; }

      int GetGlobalChangedValueTransactionCount () const;
      void IncGlobalChangedValueTransactionCount ();

    int GetMaxAllocatedCalID();

#ifdef UNUSED_CADENCE
    void IncrementInCadence () { InCadence++; }
    void DecrementInCadence () { if(InCadence >0) InCadence--; }
    void ResetInCadence ()     { InCadence = 0;}
    int GetInCadence () const  { return InCadence;}
#endif // UNUSED_CADENCE

    // Trigger TransactionCount functions
    void SetGlobalTriggerRefDirty ();

private:
    evTestChAttr	SystemTestChAttr;	// Composite attribute of all installed tester channels
    evTestChAttrArray	TestChAttrArray;
    EV_PinAttr2dArray	Pin_PinAttrArray;	// Array to store Pin      PinAttr information
    EV_PinAttr2dArray	PinGroup_PinAttrArray;	// Array to store PinGroup PinAttr information

public:
    // Methods to get/set/update the system level PinAttr information
    void ZapSystemTestChAttr ();
    void ReComputeSystemTestChAttr ();
    void AddSystemTestChAttr (evTestChAttr &TestChAttr);
    // Methods to get/set/update the tester channel PinAttr information
    void SetTesterChannelAttr (int channel, evTestChAttr &TestChAttr);
    void AddTesterChannelAttr (int channel, evTestChAttr &TestChAttr);
    void DelTesterChannelAttr (int channel, evTestChAttr &TestChAttr);
    evTestChAttr *GetTesterChannelAttr (int channel);

    // Methods to get/set/update the Pin/PinGroup PinAttr information
    // Computes the PinAttr for given Pgid for LoadedSites
    void ComputePinAttr (const EV_Pgid &Pgid);
    // Clear the evTestChAttr of given Pin/PinGroup Pgid
    void ZapPinAttr (const EV_Pgid &Pgid);
    // Add the evTestChAttr of given Pin/PinGroup Pgid, Site
    void AddPinAttr (const EV_Pgid &Pgid, const evTestChAttr &pin_attr, ev_SiteNumber site);
    // returns composite evTestChAttr of given Pgid for sites defined in site_info
    evTestChAttr GetPinAttr (const EV_Pgid &Pgid, const ev_SiteInfo &site_info);
    // returns TRUE, if for the given Pgid and site_info it has attribute flag set
    boolean HasPinAttr (const EV_Pgid &Pgid, evAttrFlags flag, const ev_SiteInfo &site_info);
    // returns TRUE, if for the given Pgid and site it has attribute flag set
    boolean HasPinAttr (const EV_Pgid &Pgid, evAttrFlags flag, ev_SiteNumber site = ev_ActiveSites);
    const char* GetConfigRecName() {return EV_TP_CONFIG_REC_NAME;}

 private:
    IntArray IsAttenuatorOn;
 public:
    int32 GetAttenuatorOnFlag(int Channel);

   //---------------------------------------------------------------------------
   // Flags for Background Cadence Execution -- to enable or disable
   private:
      int my_mainBackgroundResults;
   public:
      int  getMainBackgroundResults( void ) const { return my_mainBackgroundResults; }
      void enableMainBackgroundResults( void )    { my_mainBackgroundResults = 1; }
      void disableMainBackgroundResults( void )   { my_mainBackgroundResults = 0; }

   //---------------------------------------------------------------------------
   private:
      bool ShowAllExecTime;
   public:
      bool isShowAllExecTime( void ) const { return ShowAllExecTime; }
      void setShowAllExecTime( bool the_value ) { ShowAllExecTime = the_value; }

	// Method to reset the PWT ExecutionContext stack (called from system_reset driver)
	void ResetPWTExecContext ();
    EV_GlobalExprTable& GetGlobalExprTable() { return globalExprTable; }
  

   //------------------------------------------------------------------------------
   // Flags for indicating which session currently running -- cadence or unison
   private:
      EVX_SESSION_TYPE my_sessionType;
   public:
      EVX_SESSION_TYPE  getSessionType( void ) const   { return my_sessionType; }
      void setSessionType( EVX_SESSION_TYPE the_type ) { my_sessionType = the_type; }

   private:
      UnitTestInfo my_unittest;
   public:
      // return false when one of these conditions is true: no utso, the_symbol
      // isn't an active flow, or the active adapterboard's SyncToConfig isn't
      // true.  Otherwise run the utso and return true.
      bool runUnitTest( BaseSymbol* the_symbol );
      void addUtso( const char* the_fullname );
      bool containsUtso();

   private:
      UTLObjectRefArray my_objectAccess;
      IntArray utl_FreedExpressionIds;
      bool utl_FreedExpressions;

   public:
      // UTL::Expression support
      void UTLFreeExpr(size_t pos) { utl_FreedExpressionIds[utl_FreedExpressionIds.LargestDefined()+1] = pos; utl_FreedExpressions = true; }
      IntArray & getUTLFreedExpressionIds() { return utl_FreedExpressionIds; }
      bool isSetUTLFreedExpressions() const { return utl_FreedExpressions; }
      void clearUTLFreedExpressions() { utl_FreedExpressions = false; }

   public:
      UTLObjectRefArray& getObjectAccess( void ) { return my_objectAccess; }

      void setObjectAccessInitDone( bool the_done ) { my_objectAccess.setProgramLoaded( the_done ); }
      bool ObjectAccessInitDone( void ) const { return my_objectAccess.isLoaded(); }
      bool ObjectAccessDelete( const char* the_name )
         { my_objectAccess.notifyDelete( the_name ); return true; }

      bool ObjectAccessDelete( unsigned the_position )
         { my_objectAccess.notifyDelete( the_position ); return true; }


      bool ObjectAccessRename( unsigned the_position, const char* the_name )
         { return my_objectAccess.modify( the_position, the_name ); }


   private:
      ShmP<UTL_ApplLibSearchPath> my_utlPaths;
      bool                        my_dllLoadedAlready;
      bool                        my_unlLoaded;

   public:
      UTL_ApplLibSearchPath* getSearchPath( void ) { return my_utlPaths.dref(); }
      bool isDefaultDllLoaded( void ) const { return my_dllLoadedAlready; }
      bool loadedDefaultDll( void );
      bool resetSearchPaths( void );
      bool useDefaultSearchPath( void );
      bool updateLoadedPaths( void );
      bool foundInSearchPath(const char *filename) const;
      void addSearchPathLib(const char *filename, unsigned int status);
      void loadLastSearchPath();

      bool isUNLLoaded() const { return my_unlLoaded; }
      void setUNLLoaded()      { my_unlLoaded = true; }

      void setUtlSiteConfig( const char* the_path );
      void addUtlApplLibSearchPath( const char* the_path );

   // UTL Breakpoints
   private:
    // The breakpoint objects need to be pointers so mtplib doesn't need breakpoint.h.
      UTL_BreakpointSetPtr  utl_Breakpoints;
      UTL_BreakpointCorePtr utl_BreakpointCore;

   public:
      UTL_BreakpointSet  *GetBreakpoints() { return utl_Breakpoints.dref(); }
      UTL_BreakpointCore *GetBreakpointCore() { return utl_BreakpointCore.dref(); }
  
   // UTL user defined units added by TestProgram::DefineUnitString()
   private:
      UTL_UserDefinedUnitArray userDefinedUnits;

   public:
      int GetNumUserDefinedUnits() const { return userDefinedUnits.LargestDefined() + 1; }
      UTL_UserDefinedUnit *GetUserDefinedUnit(int index) const;
      UTL_UserDefinedUnit *GetUserDefinedUnit(const char *str) const;
      const char          *AddUserDefinedUnit(const char *str, double scale = 1.0);
      const char          *AddBaseDefinedUnit(const char *str, double scale = 1.0);
      bool                 IsUserDefinedUnit(const char *str);
      bool                 ValidUserUnitChar(char ch) const;
      void                 ResyncUserUnits() const;

   private:
      EVP_INTERFACE_MODE IFMode;			// indicates 3rd party operating versus legacy operating mode
      EVP_INTERFACE_MODE DigitalIFMode;			// indicates 3rd party operating versus legacy operating mode for digital instruments
   public:
      EVP_INTERFACE_MODE GetIFMode() const				{ return IFMode; }
      EVP_INTERFACE_MODE GetDigitalIFMode() const			{ return DigitalIFMode; }
      void SetIFModes(EVP_INTERFACE_MODE mode, EVP_INTERFACE_MODE dig)	{ IFMode = mode; DigitalIFMode = dig; }

  // Arrayof Group Tagname support --> Use for Ide tool
   private:
	  boolean showTagNameUpdated;	 // It has been updated since the tool is up 
	  boolean showTagName;          // show/hide tagname

  // temporary so I can patch the build
  PatternLVArray		PatternLVIDs;

      UTL_MasterClockValues MasterClock;
   public:
      boolean GetShowTagName() { return showTagName; }
	  boolean isShowTagNameUpdated() { return showTagNameUpdated; }
	  void SetShowTagName(boolean show);

      const UTL_MasterClockValues &GetMasterClock() const
      { 
          return MasterClock; 
      }
      void SetMasterClock(long double max, long double min, long double reso)
      { 
          MasterClock.SetMasterClock(max, min, reso); 
      }
      void SetPeriodResolution(int hwtype, unsigned int span, unsigned int real, unsigned int fastest, long double error, int hwtype2 = -1, int hwtype3 = -1, int hwtype4 = -1)
      {
          MasterClock.SetPeriodResolution(hwtype, span, real, fastest, error, hwtype2, hwtype3, hwtype4);
      }
      void SetClockUsage(int hwtype, unsigned int flags)
      {
          MasterClock.SetClockUsage(hwtype, flags);
      }
      bool SetActiveMasterClock(double clock)
      {
          return MasterClock.SetActiveMasterClock(clock);
      }
      void SetActiveDigitalTypes(int types)
      {
          MasterClock.SetActiveDigitalTypes(types);
      }

   // list of object names which had parse errors during test program loading
   private:
      sm_chrptr parseErrorObjects;

   public:
      const char *GetParseErrorObjects() const { return parseErrorObjects.dref(); }
      void        ClearParseErrorObjects()     { parseErrorObjects.free(); }
      void        AddParseErrorObject(const char *name);

   // list of AppLib .un.so files failed to load during test program loading
   private:
      sm_chrptr loadFailedAppLibs;

   public:
      const char *GetLoadFailedAppLibFiles() const { return loadFailedAppLibs.dref(); }
      void        ClearLoadFailedAppLibFiles()     { loadFailedAppLibs.free(); }
      void        AddLoadFailedAppLibFile(const char *file);

   // QA mode
   private:
      EVX_QA_MODE QAMode;
      // Runs left is number of samples left to collect for QA
      // Part count is # of passing devices seen for tracking the interval
      // These can become negative
      int QARunsLeft, QAPartCount;

   public:
      EVX_QA_MODE GetQAMode() const           { return QAMode; }
      void        SetQAMode(EVX_QA_MODE mode) { QAMode = mode; }

      int & GetQARunsLeft()                   { return QARunsLeft; }
      int & GetQAPartCount()                  { return QAPartCount; }
      
      void ResetQACounters()
      {
        QARunsLeft = -1;
        QAPartCount = -1;
      }

   // Sampling
   private:
      bool SamplingEnable;

   public:
      bool GetSamplingEnable() const           { return SamplingEnable; }
      void SetSamplingEnable(bool sampling)  { SamplingEnable = sampling; }

   // Skipping
   private:
      bool SkippingEnable;

   public:
      bool GetSkippingEnable() const           { return SkippingEnable; }
      void SetSkippingEnable(bool skipping)  { SkippingEnable = skipping; }

   // Sampling test number cache
   // Incrementing this causes the test cache to reset on next execution
   private:
      size_t TestNumberCacheTransactionCount;
   public:
      size_t GetTestNumberCacheTransactionCount() { return TestNumberCacheTransactionCount; }
      void BumpTestNumberCacheTransactionCount() { ++TestNumberCacheTransactionCount; }
   // flag is set if the event based format is used in any WaveformTables
   private:
      bool usedEventBasedFormat;

   public:
      bool UsedEventBasedFormat() const { return usedEventBasedFormat; }
      void SetUsedEventBasedFormat()    { usedEventBasedFormat = true; }

   private:
      int runNumber; // SPR144623 -- Global runNumber that is incremented for
                                // optool Start, FlowTool Test, and TestTool Execute

      int instanceRunNumber;    // Instance runNumber that is only incremented if unison is in instancing mode and the program execution came from
                                // the top level miuServer session.
      void IncrementInstanceRunNumber(); // Private function that will just be called inside IncrementRunNumber()

   public:
      int GetRunNumber() const { return runNumber; }
      void IncrementRunNumber();
      int GetInstanceRunNumber() const;

   // Support of the Background checking capability
   private:
      bool voltageEnable;
      bool currentEnable;
   // BSB 150549 11-20-2013 TransientDetect support
   public:
      void SetTransientDetect(const char *ParamName, bool value);
      bool GetTransientDetect(const char *ParamName);

   private:
      bool bypassOnEndSite;

   public:
      void SetBypassOnEndSite(bool bypass) { bypassOnEndSite = bypass; }
      bool GetBypassOnEndSite() const      { return bypassOnEndSite; }


  /////////////////////////////////////////////////////////////////////////////
  // Support for Program Release Association
  private:
      class VersionItem : public BaseSharedObject {
      public:
        sm_chrptr name;
        sm_chrptr rev;
        sm_chrptr path;

        VersionItem(const char* name, const char* rev, const char *path);
        ~VersionItem();
      };

      sm_chrptr QualifiedRelease;
      BaseSharedShm1D<VersionItem> QualifiedAddonVersions;

      sm_chrptr LoadedRelease;
      BaseSharedShm1D<VersionItem> LoadedAddonVersions;

      ShmStringArray ReleasePackages;
      void SaveReleasePackages();

  public:
      void LoadAddonsIntoSharedMemory();

      void SetQualifiedReleaseVersion(const char *version);
      const char *GetQualifiedReleaseVersion() const;
      void ClearQualifiedReleaseVersion();
      void AddQualifiedAddonVersion(const char* name, const char* rev, const char *path);
      int GetNumQualifiedAddonVersions() const;
      const char *GetQualifiedAddonVersionPath(int which) const;
  std::vector<std::string> GetQualifiedAddonVersionPaths();
      const char *GetLoadedReleaseVersion();
      void AddLoadedAddonVersion(const char* name, const char* rev, const char *path);
      int GetNumLoadedAddonVersions() const;
      const char *GetLoadedAddonVersionPath(int which) const;
      std::vector<std::string> GetLoadedAddonVersionPaths();

      // this function sets the loaded release and addons to be qualified and it writes
      // this to the tpra file
      void SetQualifiedAssociations();

      // non TPRA mode: all packages of the active OS
      // TPRA mode    : active OS packages with plugin packages used in TPRA mode only
      std::vector<std::string> GetReleasePackages();

   private:
      UTL_InstrumentModeArray instrModes;

   public:
      int                       GetNumInstrumentModes() const;
      const UTL_InstrumentMode *GetInstrumentMode(int index) const;

      void  AddInstrumentMode(const std::string              &instrName,
                              const std::set<int>            &hwTypes,
                              const std::string              &fieldName,
                              int                             fieldId,
                              const std::string              &fieldTooltip,
                              const std::string              &defaultValue,
                              const std::vector<std::string> &values,
                              const std::vector<std::string> &valueTooltips);

      // fullStr is <instrument>:<field>:<value> and case insensitve
      bool        FindInstrumentMode(const char *fullStr, std::set<int> &hwTypes,
                                     int &fieldId, int &valueIdx) const;
      std::string GetInstrumentModeFullStr(int hwType, int fieldId, int valueIdx);

   private:
      bool ExtendedValidationMode;
      bool DisableAllCompression;

   public:
    void SetExtendedValidationMode( bool mode);
    bool GetExtendedValidationMode() const;
    void SetDisableAllCompression( bool mode );
    bool GetDisableAllCompression() const;

    // tasatrya, SPR151526
    ConfigVariable* GetConfigVarsPtr(const char* SectionName, const char* ConfigVar);
    ConfigVarsSections* GetConfigVarsSections(const char* SectionName);
    ConfigVarsSectionsArray ConfigSectionsArr;
    bool m_bModifiedFlag;
    bool m_bModifiedFlagLocal;

};  /* class EV_TestProg */

inline ev_VSegmentInfo &EV_TestProg::GetSegmentContext ()                   { return SegmentCxt.Peep (); }
inline int              EV_TestProg::SetSegmentContext (int vsegid)         { return SegmentCxt.Push (vsegid); }
inline ev_VSegmentInfo &EV_TestProg::UnSetSegmentContext ()                 { return SegmentCxt.Pop (); }


// inlines for the TestProg class. The following are to be used as an interface
// to the Test program array. Under no circumstances should anyone bypass these
// interface routines!!! 

extern EV_TestProg *current_test_program;

int EV_NumOfTestProgs();

void
EV_SetTestProgPtr(int which, EV_TestProg *ptr);

EV_TestProg *
EV_GetTestProgPtr(int which); 
#define EV_CURTP (current_test_program)
			// usage of above macro: EV_CURTP->method(), where
			// method is method on a test program. 

inline boolean
GetAIOFileOverlay()
{
    return EV_CURTP->GetAIOFileOverlay();
}

inline void
SetAIOFileOverlay( boolean flag )
{
    EV_CURTP->SetAIOFileOverlay(flag);
}

inline const char *
GetAIODefaultFile ()
{
    return EV_CURTP->GetAioDefaultFile();
}

inline void
SetAIODefaultFile (const char *file_name)
{
    EV_CURTP->SetAioDefaultFile(file_name);
}

inline const char* GetAIODefaultFullFilename( void )
{
   return EV_CURTP->GetAioDefaultFullFilename();
}

inline const char *
GetAIODefaultPath ()
{
    return EV_CURTP->GetAioDefaultPath();
}

extern void SetAIODefaultPath (const char *file_name);

inline const char *
GetTestProgFile()
{
    return EV_CURTP->GetDir();
}

inline EV_Plid 
AllocatePatternLabelIndex(const EV_PatternLabelDataPtr &ptr)		
{ 
    return EV_CURTP->AllocatePatternLabelIndex(ptr); 
}

inline void 
DeallocatePatternLabelIndex(EV_Plid & id)	
{ 
    EV_CURTP->DeallocatePatternLabelIndex(id); 
}

inline EV_PatternLabelData *
GetPatternLabelData(EV_Plid &id)	
{ 
    return EV_CURTP->GetPatternLabelData(id); 
}

inline boolean 
ValidStoredStateId(int Id) 
{ 
    return EV_CURTP->ValidSSId(Id); 
}

inline boolean 
ValidStoredStateId(int Id, unsigned32 tc) 
{ 
    return EV_CURTP->ValidSSId(Id, tc); 
}

inline void 
ClearStoredStateId() 
{ 
    EV_CURTP->ClearSSId(); 
}

inline void 
ClearPinGroupId() 
{ 
    EV_CURTP->ClearPGID(); 
}

inline void 
AddValidStoredStateId(int Id, const ev_StoredStateId &SSID) 
{ 
    EV_CURTP->AddSSId(Id, SSID); 
}

inline void 
DelValidStoredStateId(int Id) 
{ 
    EV_CURTP->DeleteSSId(Id); 
}

inline unsigned32 
GetValidStoredStateCnt() 
{ 
    return EV_CURTP->GetSSCnt(); 
}

inline void 
SetStoredStateStatus(boolean flag) 
{ 
    EV_CURTP->SetSSFlag(flag); 
}

inline boolean 
GetStoredStateStatus() 
{ 
    return EV_CURTP->GetSSFlag(); 
}

inline void 
SetOverrideConfigCheck(boolean flag) 
{
    tr_sp->config_ck_override = flag; 
}



class ExecutionContextSet {
    public:
        ExecutionContextSet (EVP_ExecutionMode execmode ) { EV_CURTP -> SetExecutionContext (execmode); }
        ~ExecutionContextSet () { EV_CURTP -> UnSetExecutionContext (); }
};

class SegmentContextSet {
    public:
        SegmentContextSet (int vsegid)               { EV_CURTP -> SetSegmentContext (vsegid); }
       ~SegmentContextSet ()                         { EV_CURTP -> UnSetSegmentContext ();     }
};

// Implementation in /vobs/src/exec/ghost/exec_datalog.cxx
void DeleteDLMethodPtrArray( void );
void InitDLMethodPtrArray( void );

#endif				       /* ifndef TESTPROG_HXX */
