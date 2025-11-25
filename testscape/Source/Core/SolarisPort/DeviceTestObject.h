// SolarisPort/DeviceTestObject.h was originally a copy of ../DataCore/DeviceTestObject.h
// The SolarisPort copy is "in progress" of being converted to a soft-link (to DataCore),
// by first editing the contents until they match, then changing it to a link.
// Lew Mullen 20100315 - The first 545 lines are identical - please keep them that way.
//
// Copyright (c) 2000 StepTech Inc.
// All Rights Reserved
//
//---------------------------------------------------------------------------
// Device Test Object wrapper class
//
// A Device Test Object represents the information used to execute a device 
// test with a test program.  The Device Test Object is a wrapper class for 
// other objects, and it is used to encode the relationships of the other 
// objects to one another.
//
// Several Device Test Object components are used exclusively with 
// Test Program Sequences; both Test Program Sequences and Simple Test Programs 
// use others.
//
// The objects used by all Test Programs are:
// ﾷ	Data Log
// ﾷ	Pin Map
// ﾷ	Sites
//
// The objects used exclusively by Test Program Sequences are:
// ﾷ	Sequence
// ﾷ	Parameters
// ﾷ	Limits
//
// The Device Test Object maintains the "sites" relationship between PinMaps, and DataLog entries.  
// Sites are placeholders for devices that are tested in parallel.  
// Sites can be enabled and disabled.
//
// For Test Program Sequences, the device test object contains a list of test 
// function names (sequence).  For every test function in the sequence, a list of 
// parameter objects, and a list of limit objects exist.  Each function within the 
// sequence can be separately enabled or disabled for execution.
//
// A test functions parameter list is used to pass information through to an 
// instrument driver.  It allows the same test function to be re-used with 
// slightly different conditions.  
//---------------------------------------------------------------------------

#ifndef DeviceTestObject_H
#define DeviceTestObject_H

#include <string>
using std::string;

#include "UnitConvert.h"            // why do we need this?

#ifndef   WIN32 //added for porting to ASLX
#include "ModeVar.h"                // why do we need this?
#include <strings.h>
#endif /* WIN32 */

#include "CoreEntry.h"              // for DATACORE_API

#ifdef    WIN32
// None of these exist in the Envision build
#include "GDataCore.h"              // why do we need this?
#include "BinSetup.h"               // why do we need this?
#include "DataLogEntry.h"           // why do we need this?
#include "Parameter.h"              // why do we need this?
#include "MultiSite.h"              // for SITES
#include "PinMap.h"                 // why do we need this?
#include "TestFunction.h"           // why do we need this?
#endif /* WIN32 */

#include "TraceMessage.h"           // why do we need this?

#if 0 /* obsolete? */
#ifdef __cplusplus
#include "../../IDrivers/Sba/Sba.h" // why do we need this?
#endif /* __cplusplus */
#endif /* obsolete? */

#if 0 /* obsolete? */
typedef void (*MULTI_SERIAL_FUNCTION)(int, int, int);
#endif /* obsolete? */

#if 0 /* obsolete? */
typedef void (*CONFIGSAVE_CALLBACK)  (UINT);
#endif /* obsolete? */

#define XTIMERS 3

#ifndef   WIN32
// For Windows, this is in "MultiSite.h"
// The DCV datalogger ignores the SITES field
typedef enum
{
        SITE1,SITE2,SITE3,SITE4,SITE5,SITE6,SITE7,SITE8,SITE9,SITE10,
        SITE11,SITE12,SITE13,SITE14,SITE15,SITE16,SITE17,SITE18,SITE19,SITE20,
        SITE21,SITE22,SITE23,SITE24,SITE25,SITE26,SITE27,SITE28,SITE29,SITE30,
        SITE31,SITE32,ALL_SITES = -1} SITES;
#endif /* WIN32 */

#if 0 /* obsolete? */
#define MULTISITE_LOOP(FUNC)	FUNC
#endif /* obsolete? */

#define AUTONUM     -2
#define NO_NUM_INCR 0
#define NOLIMIT INVALID_FLOAT

// PromptBox type selections
// do these really need to be different for Windows v.s. Unix?
#ifndef   WIN32
#define PB_OK           0
#define PB_YESNO        1
#define PB_OKCANCEL     2
#define PB_YESNOCANCEL  3
#else  /* WIN32 */
#define PB_OK           MB_OK
#define PB_YESNO        MB_YESNO
#define PB_OKCANCEL     MB_OKCANCEL
#define PB_YESNOCANCEL  MB_YESNOCANCEL
#endif /* WIN32 */

// PromptBox return values
#define PBR_OK          4
#define PBR_YES         5
#define PBR_NO          6
#define PBR_CANCEL      7

#if 0  /* StiTestProperties leftover from Testscape */

// StiTestProperties are referenced in Testscape directories,
// (Source/TestEdit, Source/TestExec, Source/TestScape)
// Retained as "#if 0", in case they are needed in ASLX

class DATACORE_API StiTestProperties
{
public:
#if 0 /* are these properties needed? */
    UINT GetDiagnosticFlags(void) const {return m_diagnosticFlags;}
    void SetDiagnosticFlags(UINT in) {m_diagnosticFlags = in;}
    BOOL GetFastBinning    (void) const {return m_fastBinning;}
    void SetFastBinning    (BOOL in) {m_fastBinning = in;}
    BOOL GetStreamDLogToDisk(void) const {return m_streamDLogToDisk;}
    void SetStreamDLogToDisk(BOOL in) {m_streamDLogToDisk = in;}
    BOOL GetSuppressReleaseWarning(void) const {return m_suppressReleaseWarning;}
    void SetSuppressReleaseWarning(BOOL in) {m_suppressReleaseWarning = in;}
    BOOL GetMeasureDLogs   (void) const {return m_measureDLogs;}
    void SetMeasureDLogs   (BOOL in) {m_measureDLogs = in;}
#endif /* are these properties needed? */
    BOOL GetPromptsEnabled (void) const {return m_promptsEnabled;}
    void SetPromptsEnabled (BOOL in) {m_promptsEnabled = in;}
#if 0 /* are these properties needed? */
    BOOL GetSuspendOnFail  (void) const {return m_suspendOnFail;}
    void SetSuspendOnFail  (BOOL in) {m_suspendOnFail = in;}
    BOOL GetTestFunctionHeaders (void) const {return m_testFunctionHeaders;}
    void SetTestFunctionHeaders (BOOL in) {m_testFunctionHeaders = in;}
    int  GetInitialBinNumber (void) const {return m_initialBinNumber;}
    void SetInitialBinNumber (int in) {m_initialBinNumber = in;}
#endif /* are these properties needed? */
    TRACE_MODE GetTraceMode (void) const {return m_traceMode;}
    void SetTraceMode   (TRACE_MODE in) {m_traceMode = in;}
    UINT GetTraceFilter (void) const {return m_traceFilter;}
    void SetTraceFilter (UINT in) {m_traceFilter = in;}
#if 0 /* are these properties needed? */
    DLOG_MODE GetDLogMode (void) const {return m_dlogMode;}
    void SetDLogMode    (DLOG_MODE in) {m_dlogMode = in;}
    UINT GetDLogFilter  (void) const {return m_dlogFilter;}
    void SetDLogFilter  (UINT in) {m_dlogFilter = in;}
    BOOL GetUseDecimationFilter (void) const {return m_useDecimationFilter;}
    void SetUseDecimationFilter (BOOL in)    {m_useDecimationFilter = in;}
    UINT GetDecimationCount     (void) const {return m_decimationCount;}
    void SetDecimationCount     (UINT in)    {m_decimationCount = in;}
    BOOL GetUseBinNumberFilter  (void) const {return m_useBinNumberFilter;}
    void SetUseBinNumberFilter  (BOOL in)    {m_useBinNumberFilter = in;}
    UINT GetBinNumberFilter     (void) const {return m_binNumberFilter;}
    void SetBinNumberFilter     (UINT in)    {m_binNumberFilter = in;}
    BOOL GetUseLeanDLogData     (void) const {return m_useLeanDLogData;}
    void SetUseLeanDLogData     (BOOL in)    {m_useLeanDLogData = in;}
#endif /* are these properties needed? */

    StiTestProperties ();
//    StiTestProperties (const StiTestProperties&);
//    StiTestProperties& operator = (const StiTestProperties&);
//    ~StiTestProperties ();

	// Serialization support items
//	DECLARE_SERIAL(StiTestProperties)
#if 0 /* Is this needed? */
	void Serialize(CArchive& ar);
#endif /* is this needed? */

private:
#if 0 /* are these needed? */
    UINT        m_diagnosticFlags;
    BOOL        m_fastBinning;
    BOOL        m_streamDLogToDisk;
    BOOL        m_measureDLogs;
#endif /* are these needed? */
    BOOL        m_promptsEnabled;
#if 0 /* are these needed? */
    BOOL        m_testFunctionHeaders;
    BOOL        m_suspendOnFail;
    int         m_initialBinNumber;
#endif /* are these needed? */
    TRACE_MODE  m_traceMode;
    UINT        m_traceFilter;
#if 0 /* are these needed? */
    DLOG_MODE   m_dlogMode;
    UINT        m_dlogFilter;
    BOOL        m_useDecimationFilter;
    UINT        m_decimationCount;
    BOOL        m_useBinNumberFilter;
    UINT        m_binNumberFilter;
    BOOL        m_useLeanDLogData;
    BOOL        m_suppressReleaseWarning;
#endif /* are these needed? */
};
#endif /* StiTestProperties leftover from Testscape */

#ifndef WIN32 /* copies from other header files */
// These are cut and paste copies from other header files, 
// which don't belong here.
// Should be deleted, or changed to use the originals
enum DLOG_MODE
{
	DLOG_MODE_OFF=0,
	DLOG_MODE_QUEUED,
	DLOG_MODE_IMMEDIATE,
	DLOG_MODE_HOLD
};

#define FAIL_STATE       0  // Bit Masks
#define PASS_STATE       1  // Bit Masks
#define HEADER_STATE     2
#define RUN_STATE        3

#define XTIMERS 3

#endif        /* copies from other header files */

// STIDEVICE_STATIC is for members or methods which are static in Unix,
// and non-static in Windows.
#ifndef   WIN32
#define STIDEVICE_STATIC	static
#else  /* WIN32 */
#define STIDEVICE_STATIC	/*nothing*/
#endif /* WIN32 */

class DATACORE_API StiDeviceTestObject
#ifdef    WIN32
	: public CObject
#endif /* WIN32 */
{
public:

    // Test Applications API DLog

#if 0 /* obsolete? */
    BOOL DLogHeader (int testNumber, const char* randomName, const char *comment, SITES site);
    void DLogEndDut (void);
#endif /* obsolete? */

#if 0  /* obsolete */
	static void SetFailed (SITES site = SITE1);
#endif /* obsolete */

#if 0 /* obsolete? */
	void DLog (int testINumber);
#endif /* obsolete? */

#if 0 /* obsolete? */
	// DLog(6 parameters) no value, no limits.
	BOOL DLog (int testINumber, const char *testName, const char *comment, int slot, int pin, SITES site = SITE1);
#endif /* obsolete? */

#if 0 /* obsolete? */
	// DLog(8 parameters) a double, with no limits.
	// Replaced by 10-parameter version (below) with both limits = TR_NO_FLOAT.
	BOOL DLog (int testINumber, const char *testName, double value, STI_UNITS units, const char * comment, int slot, int pin, SITES site = SITE1);
#endif /* obsolete? */

	// DLog(10 parameters) Double version, with limits, slot, and channel (site is ignored)
	BOOL DLog (int testINumber, const char *testName, double value, 
			   double min, double max, STI_UNITS units, const char *comment, int slot, int pin, SITES site = SITE1);

#if 0 /* obsolete? */
	// DLog(4 parameters) no value, no limits, no slot/channel.
	// No slot # parameter, 2-4 parameters(ID,name,comment,sites).
	BOOL DLog (int testINumber, const char *testName, const char *comment = "", SITES site = SITE1 );
#endif /* obsolete? */

	// DLog(10 parameters) Integer version, with limits, slot, and channel (site is ignored)
	BOOL DLog (int testINumber, const char *testName, int value,
		int min, int max, STI_UNITS units, const char *comment, int slot, int pin, SITES site = SITE1);

	// "ExternalDlog" = the Envision datalog pointers have been switched to DiagCriteria
	// This is not used in Testscape or VisualATE, which do not switch pointers.
#ifndef   WIN32
private:
	STIDEVICE_STATIC BOOL  m_externalDlog;
public:
	// No dummy functions are needed for Windows, since StiTesterApi does not call them.
	static void EnableExternalDlog (BOOL in);
	static BOOL ExternalDlogEnabled (void);
#endif /* WIN32 */

	// DLogMode() controls the datalog FIFO, when using the Testscape datalogger.
	// Options are OFF, QUEUED, and IMMEDIATE.
	// No effect when ExternalDLog is enabled.
	static void DLogMode (DLOG_MODE mode, UINT filter = 0xFFFFFFFF);

	void EnableFailsOnlyDlog (BOOL in);
	void DLogTestTitle (std::string testName);
	void DLogTestSubtitle (const char * testName);
	// For DLogTestMessage(),
	// verbose:0 means "The DList setting controls whether to print this"
	// verbose:1 means "override the DList setting: always print this message"
	void DLogTestMessage (int verbose, const char* formatString, ...);
	void DLogInfo (const char * info);
	void DLogFailMessage (int slot, int channel, int testINumber, const char *testName, const char *msg);
	void DLogPassMessage (int slot, int channel, int testINumber, const char *testName, const char *msg);	// SPR_164040
	void DLogSetChansPerSlot (const int channels);

	void DLogFlush (void);


private:
	static     FILE *fp;
	static     bool m_consoleOut;
public:

	// SetFile()
	// Redirects ascii datalog output to a FILE*.
	// No effect when using ExternalDlog such as DiagCriteria
	static void SetFile (FILE *file=NULL); 


#ifdef    WIN32
	// MessageList relates to the Testscape GUI,
	// Envision does not use MessageList
	// ASLX?
	void SetMessageList (StiMessageList* messageList);
#endif /* WIN32 */

#ifndef   WIN32 /* private members from Testscape */
// These private members did not exist in Testscape, and are not used in ASLX
private:
	int SetTestNumber (int testnumber);
	char * MakeTestNumberString(int testNumber, char * buf);
	void DLogOut ( const char * out );

private:
	static int  lastNumber;
	static bool m_failed;
	static bool m_dlogOff;
	static BOOL m_failsOnlyDlog;
#endif          /* private members from Testscape */

public:

	double GetXTime    (UINT timer = 0);

#ifndef   WIN32
	STIDEVICE_STATIC int  PromptBox     (const char *message, UINT style = PB_YESNO);
#else  /* WIN32 */
	STIDEVICE_STATIC int  PromptBox     (const CString& message, UINT style = PB_YESNO);
#endif /* WIN32 */

	static const char * QuestionBox     (const char * message);

	STIDEVICE_STATIC void EnableTestPrompts(bool in);

private:	
	STIDEVICE_STATIC bool m_isEmulating;
public:
	STIDEVICE_STATIC bool IsEmulating    (void);
	STIDEVICE_STATIC void SetEmulating   (void);
	STIDEVICE_STATIC void ResetEmulating (void);

#if 0 /* obsolete? */
private:	
	STIDEVICE_STATIC BOOL    m_isHandlerRunning;
public:
	STIDEVICE_STATIC BOOL IsHandlerRunning (void);
	STIDEVICE_STATIC void SetHandlerRunning (BOOL in) {m_isHandlerRunning = in;}
#endif /* obsolete? */

    // Test Applications API Binning
	STIDEVICE_STATIC void SetBin        (int in, SITES site = SITE1);
	STIDEVICE_STATIC void DisqualifyBin (int in);

#if 0 /* obsolete? */
	STIDEVICE_STATIC void DisqualifyLimitBin (const StiLimit& limit);
	STIDEVICE_STATIC void DisqualifyPresetBin (BOOL pass, SITES site = SITE1);
#endif /* obsolete? */

    // Test Applications API Mode Variables
	// For Testscape, and Envision, these are set in the ".var" file
	// For ASLX, these are set by the diagnostic itself

#ifndef   WIN32
private:
	STIDEVICE_STATIC StiModeVariableList m_modeVarList;  
#else  /* WIN32 */
private:
	STIDEVICE_STATIC StiParameterList    m_modeVariableList;
public:
    StiParameter&      GetModeVariable(const char* name);
    StiParameterList&  GetModeVariableList(void) {return m_modeVariableList;}
#endif /* WIN32 */
public:
	STIDEVICE_STATIC bool        ModeVarExists   (const char* name);
	STIDEVICE_STATIC int         GetModeVarInt   (const char* name);
	STIDEVICE_STATIC double      GetModeVarFloat (const char* name);
	STIDEVICE_STATIC const char* GetModeVarString(const char* name);
	STIDEVICE_STATIC void        SetModeVarInt   (const char* name, int value);
	STIDEVICE_STATIC void        SetModeVarFloat (const char* name, double value);
	STIDEVICE_STATIC void        SetModeVarString(const char* name, const char *value);

	// SetModeVarFile - Reads mode variables from a file
	// (used only in NewDSQVerify and expDPCCheckerBW)
#ifndef   WIN32
	static BOOL	SetModeVarFile  (const char* name);
#else  /* WIN32 */
	static BOOL	SetModeVarFile	(const char* name) {return TRUE;};
#endif /* WIN32 */

	// Test Applications API Test Sequence

	
	STIDEVICE_STATIC BOOL TestFunctionEnabled(const char* name);
#ifndef   WIN32
	STIDEVICE_STATIC BOOL	SetSequenceFile  (const char* name);
#else  /* WIN32 */
	STIDEVICE_STATIC int  TestFunctionIndex  (const char* name);
#endif /* WIN32 */

	// Test Applications API Parameters

	// For Envision and ASLX, Global parameters are another name for ModeVar's
	STIDEVICE_STATIC bool        GlobalParameterExists   (const char* name);
	STIDEVICE_STATIC int         GetGlobalParameter      (const char* name);
	STIDEVICE_STATIC double      GetGlobalParameterFloat (const char* name);
	STIDEVICE_STATIC const char* GetGlobalParameterString(const char* name);
	STIDEVICE_STATIC void        SetGlobalParameter      (const char* name, int value);
	STIDEVICE_STATIC void        SetGlobalParameterFloat (const char* name, double value);
	STIDEVICE_STATIC void        SetGlobalParameterString(const char* name, const char *value);

// SysVar's
// In Envision, CheckerLoop() reads SysVar's from /opt/ltx_nic/pwrup/user_config
// Examples: SYS_CONFIG_UILB (not used anymore) and MODULATION_SCHEME (??)
// SysVar's did not exist in Testscape and are not used in ASLX
#ifndef WIN32 /* SysVar's did not exist in Testscape and are not used in ASLX */
private:	
	STIDEVICE_STATIC StiModeVariableList m_sysVarList;  
public:
	STIDEVICE_STATIC bool        SysVarExists   (const char* name);
	STIDEVICE_STATIC const char* GetSysVarString(const char* name);
	STIDEVICE_STATIC bool	     SetSysVarFile  (const char* name);
#endif /* SysVar's are not used in ASLX */

	// Test parameters.
	// For Testscape, Test Parameters are set in the GUI,
	//   and stored in the ".chk" (binary) file
	// For "legacy testscape" diags under For Envision, all "Test Parameters"
	//   were (or should have been) moved to the ".var" file as Modevar's, and
	//   the GetParameter functions became an alternate way to read "ModeVar's",
	// For "legacy testscape" diags under ASLX, VisualATE had a GUI to support these,
	//   but it is not needed since all testscape parameters were already
	//   converted to ModeVar's.
	// Caveat: re-introducing Parameters as a separate category runs the risk
	// of breaking all legacy testscape diags that are Envision-compatible,
	// since there is no way to set Parameters in the Envision ".var" file.
	//
	STIDEVICE_STATIC bool        ParameterExists         (const char* name);
	STIDEVICE_STATIC int         GetParameter            (const char* name);
	STIDEVICE_STATIC const char* GetParameterString      (const char* name);

#if 0 /* obsolete - not used */
	STIDEVICE_STATIC BOOL        UserParameterExists     (const char* name);
	STIDEVICE_STATIC int         GetUserParameter        (const char* name);
	STIDEVICE_STATIC double      GetUserParameterFloat   (const char* name);
	STIDEVICE_STATIC const char* GetUserParameterString  (const char* name);
	STIDEVICE_STATIC void        SetUserParameter        (const char* name, int value);
	STIDEVICE_STATIC void        SetUserParameter        (const char* name, double value);
	STIDEVICE_STATIC void        SetUserParameter        (const char* name, const char* value);
#endif /* obsolete */

	// GetFilePath() builds the full pathname for DCV Pattern files.
	STIDEVICE_STATIC char* GetSysPath  (const char* fileName, char* buffer);

	STIDEVICE_STATIC bool UpdateCalibration(UINT slot);

#if 0 /* obsolete? */
    // Test Applications API Data Access
    StiLimit&   GetLimit    (const char* name);
    StiLimit&   GetLimit    (int index);
    StiPinMap&  GetPinMap   (const char* name);
    StiPinMap&  GetPinMap   (int index);
#endif /* obsolete? */

#if 0 /* obsolete? - What is or was Condition? */
#ifndef   WIN32
	const char* GetCondition (void) const {return "";};
	void SetCondition (const char * /*in*/) {};
#else  /* WIN32 */
private:
    CString m_condition;
public:
    const char* GetCondition (void) const;
    void SetCondition (const CString& in) {m_condition = in;}
#endif /* WIN32 */
#endif /* obsolete? */

private:	
    static char sysPath[512];
	static char filePath[512];
	static char lastTestName[512];
	static StiModeVariableList m_sequenceList;  
	static timeval old_time[4];
	static bool m_promptsEnabled;
};

#endif /* DeviceTestObject_H */
