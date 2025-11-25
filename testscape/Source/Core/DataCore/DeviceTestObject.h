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
// ·	Data Log
// ·	Pin Map
// ·	Sites
//
// The objects used exclusively by Test Program Sequences are:
// ·	Sequence
// ·	Parameters
// ·	Limits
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

#include "GDataCore.h"
#include "BinSetup.h"
#include "DataLogEntry.h"
#include "Parameter.h"
#include "MultiSite.h"
#include "PinMap.h"
#include "TestFunction.h"
#include "TraceMessage.h"

#ifdef    WIN32
//To allow portability between windows and linux
#undef snprintf
#define snprintf _snprintf
#undef vsnprintf
#define vsnprintf _vsnprintf
#endif /* WIN32 */

typedef void (*CONFIGSAVE_CALLBACK)  (UINT);
#define XTIMERS 3

// PromptBox type selections

#define PB_OK           MB_OK
#define PB_YESNO        MB_YESNO
#define PB_OKCANCEL     MB_OKCANCEL
#define PB_YESNOCANCEL  MB_YESNOCANCEL

// PromptBox return values
#define PBR_OK          IDOK
#define PBR_YES         IDYES
#define PBR_NO          IDNO
#define PBR_CANCEL      IDCANCEL

class DATACORE_API StiTestProperties
{
public:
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
    BOOL GetPromptsEnabled (void) const {return m_promptsEnabled;}
    void SetPromptsEnabled (BOOL in) {m_promptsEnabled = in;}
    BOOL GetSuspendOnFail  (void) const {return m_suspendOnFail;}
    void SetSuspendOnFail  (BOOL in) {m_suspendOnFail = in;}
    BOOL GetTestFunctionHeaders (void) const {return m_testFunctionHeaders;}
    void SetTestFunctionHeaders (BOOL in) {m_testFunctionHeaders = in;}
    int  GetInitialBinNumber (void) const {return m_initialBinNumber;}
    void SetInitialBinNumber (int in) {m_initialBinNumber = in;}
    TRACE_MODE GetTraceMode (void) const {return m_traceMode;}
    void SetTraceMode   (TRACE_MODE in) {m_traceMode = in;}
    UINT GetTraceFilter (void) const {return m_traceFilter;}
    void SetTraceFilter (UINT in) {m_traceFilter = in;}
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

    StiTestProperties ();
//    StiTestProperties (const StiTestProperties&);
//    StiTestProperties& operator = (const StiTestProperties&);
//    ~StiTestProperties ();

	// Serialization support items
//	DECLARE_SERIAL(StiTestProperties)
	void Serialize(CArchive& ar);

private:
    UINT        m_diagnosticFlags;
    BOOL        m_fastBinning;
    BOOL        m_streamDLogToDisk;
    BOOL        m_measureDLogs;
    BOOL        m_promptsEnabled;
    BOOL        m_testFunctionHeaders;
    BOOL        m_suspendOnFail;
    int         m_initialBinNumber;
    TRACE_MODE  m_traceMode;
    UINT        m_traceFilter;
    DLOG_MODE   m_dlogMode;
    UINT        m_dlogFilter;
    BOOL        m_useDecimationFilter;
    UINT        m_decimationCount;
    BOOL        m_useBinNumberFilter;
    UINT        m_binNumberFilter;
    BOOL        m_useLeanDLogData;
    BOOL        m_suppressReleaseWarning;
};

typedef void (*MULTI_SERIAL_FUNCTION)(SITES, int, int);

class DATACORE_API StiDeviceTestObject : public CObject
{
public:
    // Test Applications API DLog
    BOOL DLogHeader (int testNumber, const char* randomName, const char *comment, SITES site);
    void DLogEndDut (void);


	BOOL DLog (int testINumber, const char *testName, const char *comment, int slot, int pin, SITES site = SITE1);
	BOOL DLog (int testINumber, const char *testName, double value, STI_UNITS units, const char * comment, int slot, int pin, SITES site = SITE1);
	BOOL DLog (int testINumber, const char *testName, double value, 
			   double min, double max, STI_UNITS units, const char *comment, int slot, int pin, SITES site = SITE1);

#ifndef   WIN32
	// DLog() Integer version: (Not implemented in Windows)
	BOOL DLog (int testINumber, const char *testName, int value, 
			             int min, int max, STI_UNITS units, const char *comment, int slot, int pin, SITES site = SITE1);
#endif /* WIN32 */

	// 20090120 No slot # parameter.  Does not honor SetFailed()
	// BOOL DLog (int testINumber, const char *testName, const char *comment = "None", SITES site = SITE1 );

	// 20090120 Removed four DLog() overloads with no slot # parameter
	// for compatibility with the datalogger slot-summary feature
	// BOOL DLog (int testINumber, const char* testName, double value,                                         STI_UNITS units, const char* comment, SITES site = SITE1);
	// BOOL DLog (int testINumber, const char* testName, const MultiSite& value,                               STI_UNITS units, const char* comment);
	// BOOL DLog (int testINumber, const char* testName, double value,           double minVal, double maxVal, STI_UNITS units, const char* comment, SITES site = SITE1);
	// BOOL DLog (int testINumber, const char* testName, const MultiSite& value, double minVal, double maxVal, STI_UNITS units, const char* comment);

	// These DLog overloads don't require slot number, they don't have test
	// ID's either, so by definition they are not OSI compliant, and therefore
	// obsolete.
	// BOOL DLog (const char* limitName, double value, SITES site = SITE1);
	// BOOL DLog (const char* limitName, const MultiSite& value);
	// BOOL DLog (int limitNumber, double value, SITES site = SITE1);
	// BOOL DLog (int limitNumber, const MultiSite& value);
	// BOOL DLog (double value, SITES site = SITE1);
	// BOOL DLog (const MultiSite& value);


	void DLogTestTitle (const char * testName);
	void DLogTestTitle (std::string testName);
	void DLogTestSubtitle (const char * testName);
	void DLogTestMessage (int verbose, std::string msg);
	void DLogTestMessage (int verbose, const char* formatString, ...);
	void DLogInfo (const char * info);
	void DLogFailMessage (int slot, int channel, int testINumber, const char *testName, const char *msg);
	void DLogPassMessage (int slot, int channel, int testINumber, const char *testName, const char *msg);	// SPR_164040
	void DLogSetChansPerSlot (const int channels);

	void SetFailed (SITES site = SITE1);

	BOOL DLogInternal (const StiLimit& limit, const MultiSite& value, BOOL usePassState);
	BOOL DLogInternal (const StiLimit& limit, double value, SITES site, BOOL usePassState);

	void DLogFlush (void);
	void DLogMode (DLOG_MODE mode, UINT filter);

	void MultiSiteFunction (MULTI_SERIAL_FUNCTION function, const char* pinMap);
	void TraceMode 	   (TRACE_MODE mode, UINT filter);

	void DLogSequenceHeader(const StiTestFunction& testFunction, const char* forceFail = NULL);
	void SetDataLogList (StiDataLogList* dataLogList);
	void SetMessageList (StiMessageList* messageList);

	// Test Applications API Diagnostic
	double GetXTime    (UINT timer = 0);

	int  PromptBox     (const CString& message, UINT style = PB_YESNO);
	static const char * QuestionBox     (const char * message);

	void EnableTestPrompts (BOOL in);
	BOOL TestPromptsEnabled (void);

	BOOL IsEmulating   (void);
	BOOL IsHandlerRunning (void);

	void SetEmulating (void) {m_isEmulating = TRUE;}

	void ResetEmulating (void) {m_isEmulating = FALSE;}

	void SetHandlerRunning (BOOL in) {m_isHandlerRunning = in;}

    // Test Applications API Binning
    int  ActiveBins    (void);
    int  GetBin        (SITES site = SITE1);
    void SetBin        (int in, SITES site = SITE1);
    void DisqualifyBin (int in);
    void DisqualifyLimitBin (const StiLimit& limit);
    void DisqualifyPresetBin (BOOL pass, SITES site = SITE1);
    // Test Applications API Mode Variables
    BOOL        ModeVarExists   (const char* name);
    int         GetModeVar      (const char* name);
    double      GetModeVarFloat (const char* name);
    const char* GetModeVarString(const char* name);
	
	//UNIX support
	static BOOL	SetModeVarFile	 (const char* name) {return TRUE;};
	static void SetFile (FILE * file=NULL) {}; 
	static void SetConsoleOut (bool console) {}; 
	static void EnableExternalDlog (BOOL in) {};
    static void EnableFailsOnlyDlog (BOOL in) {};
    static BOOL ExternalDlogEnabled (void) {return FALSE;};

	//for now system variables are tied to global variables. 
	BOOL    GetSysVarBool  (const char* name) {return (GetGlobalParameter(name)!=0);};
	int GetSysVarInt   (const char* name) {return GetGlobalParameter(name);};
	double GetSysVarFloat (const char* name) {return GetGlobalParameterFloat(name);};
	BOOL SysVarExists   (const char* name) {return GlobalParameterExists(name);};
	const char* GetSysVarString(const char* name) {return GetGlobalParameterString(name);};
	BOOL	SetSysVarFile  (const char* name) {return TRUE;};



    // Test Applications API Test Sequence
    int         TestFunctionIndex       (const char* name);
    BOOL        TestFunctionExists      (const char* name);
    BOOL        TestFunctionEnabled     (const char* name);
    // Test Applications API Parameters
    BOOL        GlobalParameterExists   (const char* name);
    int         GetGlobalParameter      (const char* name);
    double      GetGlobalParameterFloat (const char* name);
    const char* GetGlobalParameterString(const char* name);
    BOOL        ParameterExists         (const char* name);
    int         GetParameter            (const char* name);
    double      GetParameterFloat       (const char* name);
    const char* GetParameterString      (const char* name);
    BOOL        UserParameterExists     (const char* name);
    int         GetUserParameter        (const char* name);
    double      GetUserParameterFloat   (const char* name);
    const char* GetUserParameterString  (const char* name);
    void        SetUserParameter        (const char* name, int value);
    void        SetUserParameter        (const char* name, double value);
    void        SetUserParameter        (const char* name, const char* value);
    // Test Applications API Data Access
    StiLimit&   GetLimit    (const char* name);
    StiLimit&   GetLimit    (int index);
    StiPinMap&  GetPinMap   (const char* name);
    StiPinMap&  GetPinMap   (int index);
    char* GetFilePath (const char* fileName, char* buffer);
    char* GetSysPath  (const char* fileName, char* buffer);
    const char* GetCondition (void) const;
    // Calibration support.
    void UpdateCalibration (UINT slot);
    // End API
    StiTestFunction& GetTestFunction (const CString& name) {return m_sequence.GetTestFunction(name);}
    StiTestFunction& GetTestFunction (int index)    {return m_sequence.GetTestFunction(index);}
    StiTestFunction& GetTestFunction (POSITION pos) {return m_sequence.GetTestFunction(pos);}
    StiParameter&    GetParamter     (const char* name);
    StiParameter&    GetModeVariable (const char* name);
    StiTestProperties& GetTestProperties (void) {return m_testProperties;}
    StiBinSetup&     GetBinSetup     (void) {return m_binSetup;}
    StiTestSequence& GetSequence     (void) {return m_sequence;}
    const CString& GetLotNumber (void) const {return m_lotNumber;}
    void SetLotNumber (const CString& in) {m_lotNumber = in;}
    const CString& GetTestProgramPath (void) const {return m_testProgramPath;}
    void SetTestProgramPath (const CString& in) {m_testProgramPath = in;}
    const CString& GetSystemPath (void) const {return m_systemPath;}
    void SetSystemPath (const CString& in) {m_systemPath = in;}
    void SetCondition (const CString& in) {m_condition = in;}
    int  GetNumberOfSites (void) {return m_numberOfSites;}
    void SetNumberOfSites (int in) {m_numberOfSites = in; m_pinMapList.SetNumberOfSites(in);}
    int GetNumberOfTestFunctions (void) const {return m_sequence.GetNumberOfTestFunctions();}
    StiParameterList&  GetModeVariableList    (void) {return m_modeVariableList;}
    StiParameterList&  GetGlobalParameterList (void) {return m_globalParameters;}
    StiDpcUnitAssignment& GetDpcUnitAssignment   (void) {return  m_dpcUnitAssignment;}
    StiDpcUnitAssignment* GetDpcUnitAssignmentPtr(void) {return &m_dpcUnitAssignment;}
    StiPinMapList&  GetPinMapList   (void) {return  m_pinMapList;}
    StiPinMapList*  GetPinMapListPtr(void) {return &m_pinMapList;}
    StiDataLogList& GetDLogDiskStream(void){return *m_dlogDiskStream;}
    StiDataLogList& GetDataLog      (void) {return *m_dataLogList;}
    CString CreatePatternInclude    (void) {return m_pinMapList.CreatePatternInclude(m_pinMapList);}
    StiMessageList& GetMessageList  (void) {return *m_messageList;}
    StiMessageList* GetMessageListPtr(void) {return m_messageList;}
    TEST_PROGRAM_TYPE GetType (void) const {return m_type;}
    void SetType (TEST_PROGRAM_TYPE in) {m_type = in;}
    const CString& GetDllName (void) const {return m_testDllName;}
    void SetDllName (const CString& in) {m_testDllName = in;}
    TRACECALLBACK GetNotifyCallBack (void) const;
    void SetConfigSaveCallBack (CONFIGSAVE_CALLBACK in) {m_configSaveCallBack = in;}
    void SetMessageCallBack (TRACECALLBACK in);
    void SetDataLogCallBack (DLOGCALLBACK  in);
    void SetDLogDiskStream  (StiDataLogList* streamList) {m_dlogDiskStream = streamList;}
    void SetCurrentTest (POSITION pos);
    void Initialize (void);

    StiDeviceTestObject ();
    StiDeviceTestObject (const StiDeviceTestObject&);
    StiDeviceTestObject& operator = (const StiDeviceTestObject&);
    virtual ~StiDeviceTestObject ();

	// Serialization support items
//	DECLARE_SERIAL(StiDeviceTestObject)
	void Serialize       (CArchive& ar);
	void SerializeTextIn (CStdioFile& textFile);
	void SerializeTextOut(CStdioFile& textFile);

    int  CreateNewDut    (int dutNumber, int numberOfSites);
    BOOL AddTestFunction (const CString& newTest) {return m_sequence.AddTestFunction (StiTestFunction (newTest));}
    void AddPinMap       (StiPinMap& pinMap)     {m_pinMapList.AddPinMap   (pinMap);}
    void AddPinGroup     (StiPinGroup& pinGroup) {m_pinMapList.AddPinGroup (pinGroup);}
    int  GetNextTestFunctionNumber (int testFunctionNumber, SITES site);
    int  GetNextTestNumber (int testNumber, SITES site);
    void MakeTraceMessage (const CString&);
    void MoveModeVariablesToGlobalParameters(void);

    private:
    void AddTestRecord   (StiTestRecord& newTest, SITES site);
    double DlogTestTime (void);

    // Editable data
    int                 m_numberOfSites;
    StiBinSetup         m_binSetup;
    StiPinMapList       m_pinMapList;
    StiParameterList    m_modeVariableList; // Obsolete
    StiParameterList    m_globalParameters;
    StiParameterList    m_userParameters;
    StiTestSequence     m_sequence;
    StiTestProperties   m_testProperties;
    StiDpcUnitAssignment m_dpcUnitAssignment;

    // Other archived data from test wizard.
    TEST_PROGRAM_TYPE m_type;
    CString m_testDllName;
    CString m_lotNumber;                    // Serialized ??

    // Run time data
    StiDataLogList* m_dlogDiskStream;
    StiDataLogList* m_dataLogList;
    StiMessageList* m_messageList;
    POSITION        m_currentTest;
    int     m_limitSequence;
    int     m_dutNumber;
    int     m_presetBin;                    // For DisqualifyBin.
    int     m_testNumber[MAX_TEST_SITES];
    BOOL    m_passState[MAX_TEST_SITES];    // For direct controlled DLog.
    BOOL    m_isEmulating;
    BOOL    m_isHandlerRunning;
    BOOL    m_promptsEnabled;               // Initialized from properties.
    CONFIGSAVE_CALLBACK m_configSaveCallBack;
    CString m_testProgramPath;
    CString m_systemPath;
    CString m_condition;
    ULONGLONG m_previousTimeCount[XTIMERS];
    ULONGLONG m_dlogPreviousTimeCount;
    LONGLONG m_timeCountFrequency;
};

#endif
