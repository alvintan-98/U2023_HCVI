//
// Copyright (c) 2000 StepTech Inc.
// All Rights Reserved
//
//---------------------------------------------------------------------------
// Data log entry
// 
// A Data Log Entry consists of header information, and list of test records.  
// A data log entry is the log a one DUT.  Each data log entry is indexed by a DUT 
// number, which may have a site extension.
// 
// A data log entry consists of a bin number, which represents the ultimate result 
// of the device test.  The log entry also contains a list of the limit comparisons 
// completed.  Each limit comparison contains the min, max, compared value, and comment.  
// An associated test function number indexes each limit comparison, along with it's own 
// limit comparison number.
// 
// Data log entries can be created directly by the Test Programs engineer, or 
// automatically by the information in the test sequence, mainly the limit lists.  
//---------------------------------------------------------------------------

#ifndef DataLog_H
#define DataLog_H

#define USE_STATE INVALID_FLOAT

#include "CoreEntry.h"
#include "BinSetup.h"
#include "Limit.h"
#include "MultiSite.h"
#include "CExcel.h"
enum DLOG_MODE
{
	DLOG_MODE_OFF=0,
	DLOG_MODE_QUEUED,
	DLOG_MODE_IMMEDIATE,
	DLOG_MODE_HOLD,
};

#define FAIL_STATE       0  // Bit Masks
#define PASS_STATE       1  // Bit Masks
#define HEADER_STATE     2
#define RUN_STATE        3
#define DUT_END_STATE    4

#define EXTENSION_KEY_BIT 16

class DATACORE_API StiTestProgramInfo : public CObject
{
    public:
    const CString& GetName (void) const {return m_name;}
    void SetName (const char*    in) {m_name = in;}
    void SetName (const CString& in) {m_name = in;}
    const CString& GetRevision (void) const {return m_revision;}
    void SetRevision (const char*    in) {m_revision = in;}
    void SetRevision (const CString& in) {m_revision = in;}
    TEST_PROGRAM_TYPE GetType (void) const {return m_type;}
    void SetType (TEST_PROGRAM_TYPE in) {m_type = in;}
    UINT GetKey (void) const {return m_key;}
    void SetKey (UINT in) {m_key = in;}

    StiTestProgramInfo ();
    StiTestProgramInfo (const StiTestProgramInfo&);
    StiTestProgramInfo& operator = (const StiTestProgramInfo&);
    virtual ~StiTestProgramInfo ();

	// Serialization support items
//	DECLARE_SERIAL(StiTestRecord)
	void Serialize(CArchive& ar);

    UINT CreateDutRecordKey (void);
    private:
    CString m_name;
    CString m_revision;
    TEST_PROGRAM_TYPE m_type;
    UINT    m_key;
};
 
class DATACORE_API StiTesterInfo : public CObject
{
    public:
    const CString& GetLoginName (void) const {return m_loginName;}
    void SetLoginName (const char*    in) {m_loginName = in;}
    void SetLoginName (const CString& in) {m_loginName = in;}
    const CString& GetComputerName (void) const {return m_computerName;}
    void SetComputerName (const char*    in) {m_computerName = in;}
    void SetComputerName (const CString& in) {m_computerName = in;}
    const CString& GetRevision (void) const {return m_revision;}
    void SetRevision (const char*    in) {m_revision = in;}
    void SetRevision (const CString& in) {m_revision = in;}
    LOGIN_STATE GetLoginMode (void) const {return m_loginMode;}
    void SetLoginMode (LOGIN_STATE in) {m_loginMode = in;}
    int  GetSystemType        (void) const {return m_sysType;}
    void SetSystemType        (int  in) {m_sysType = in;}
    int  GetExecType          (void) const {return m_execType;}
    void SetExecType          (int  in) {m_execType = in;}
    BOOL GetMadeWithDebugCode (void) const {return m_madeWithDebugCode;}
    void SetMadeWithDebugCode (BOOL in) {m_madeWithDebugCode = in;}

    StiTesterInfo ();
    StiTesterInfo (const StiTesterInfo&);
    StiTesterInfo& operator = (const StiTesterInfo&);
    virtual ~StiTesterInfo ();

	// Serialization support items
//	DECLARE_SERIAL(StiTestRecord)
	void Serialize(CArchive& ar);

    UINT CreateDutRecordKey (void);
    private:
    LOGIN_STATE m_loginMode;
    BOOL    m_madeWithDebugCode;
    int     m_sysType;  // SYS_TYPE from GOemTester
    int     m_execType; // TestScape, TSDebug, Standalone, ...
    CString m_loginName;
    CString m_computerName;
    CString m_revision;
};
class StiDutRecord;
class DATACORE_API StiDutSumations : public CObject
{
    public:
    int  GetDutCount    (void) const {return m_dutCount;}
    void SetDutCount    (int in) {m_dutCount = in;}
    int  GetPassCount   (void) const {return m_dutPassCount;}
    void SetPassCount   (int in) {m_dutPassCount = in;}
    int  GetBinNotSetCount (void) const {return m_binNotSetCount;}
    void SetBinNotsetCount (int in) {m_binNotSetCount = in;}
    int  GetBinCount    (int bin) const {return m_binCount[bin];}
    void SetBinCount    (int bin, int in) {m_binCount[bin] = in;}

    void AddDut     (int count = 1) {m_dutCount += count;}
    void AddPass    (int count = 1) {m_dutPassCount += count;}
    void AddBinNotSet (int count = 1) {m_binNotSetCount += count;}
    void AddBin     (int bin, int count = 1) {m_binCount[bin] += count;}

    StiDutSumations ();
    StiDutSumations (const StiDutSumations&);
    StiDutSumations& operator = (const StiDutSumations&);
    virtual ~StiDutSumations ();
    void SumUp (const StiBinSetup& binSetup, const StiDutRecord& dutRecord);

	// Serialization support items
//	DECLARE_SERIAL(StiTestRecord)
//	void Serialize(CArchive& ar);

    int     m_dutCount;
    int     m_dutPassCount;
    int     m_binNotSetCount;
    int     m_binCount[MAXSOFTBINS];
};
 
class DATACORE_API StiDutListHeader : public CObject
{
    public:
          StiBinSetup& ModBinSetup (void)       {return m_binSetup;}
    const StiBinSetup& GetBinSetup (void) const {return m_binSetup;}
    void  SetBinSetup  (const StiBinSetup& in) {m_binSetup = in;}
          StiTestProgramInfo& ModProgramInfo (void)       {return m_programInfo;}
    const StiTestProgramInfo& GetProgramInfo (void) const {return m_programInfo;}
    void  SetTestProgramInfo  (const StiTestProgramInfo& in) {m_programInfo = in;}
          StiTesterInfo& ModTesterInfo (void)       {return m_testerInfo;}
    const StiTesterInfo& GetTesterInfo (void) const {return m_testerInfo;}
    void  SetTesterInfo  (const StiTesterInfo& in) {m_testerInfo = in;}
          StiDutSumations& ModSumations (void)       {return m_sumations;}
    const StiDutSumations& GetSumations (void) const {return m_sumations;}
    void  SetSumations  (const StiDutSumations& in) {m_sumations = in;}
    const CString& GetLotNumber (void) const {return m_lotNumber;}
    void SetLotNumber (const char*    in) {m_lotNumber = in;}
    void SetLotNumber (const CString& in) {m_lotNumber = in;}
    const CTime& GetSetupTime    (void) const {return m_setupTime;}
    void SetSetupTime    (const CTime& in) {m_setupTime = in;}
    const CTime& GetStartRunTime (void) const {return m_startRunTime;}
    void SetStartRunTime (const CTime& in) {m_startRunTime = in;}
    const CTime& GetFinishRunTime (void) const {return m_finishRunTime;}
    void SetFinishRunTime (const CTime& in) {m_finishRunTime = in;}
    UINT GetNumberOfSites (void) const {return m_numberOfSites;}
    void SetNumberOfSites (UINT in) {m_numberOfSites = in;}
    UINT GetAvailableSiteMask (void) const {return m_availableSiteMask;}
    void SetAvailableSiteMask (UINT in) {m_availableSiteMask = in;}
    void SetDutRecordKey (UINT in) {m_dutRecordKey = in;}
    UINT GetDutRecordKey (void) const {return m_dutRecordKey;}
    void SetLeanLimitList(BOOL in) {m_leanLimitList = in; m_limits.SetLeanLimitList(in);}
    BOOL GetLeanLimitList(void) const {return m_leanLimitList;}
    POSITION AddLimit (StiLimit& limit) {return m_limits.FindOrAddLimit(limit);}
    StiLimit& GetLimit (int index)    {return m_limits.GetLimit(index);}
    StiLimit& GetLimit (POSITION pos) {return m_limits.GetLimit(pos);}
    StiLimitList* GetLimitList ()     {return &m_limits;}

    void SetMessageList (StiMessageList* in) {m_messageList = in;}
    StiMessageList* GetMessageList (void) {return m_messageList;}

    StiDutListHeader ();
    StiDutListHeader (/*const */ StiDutListHeader&);
    StiDutListHeader& operator = (/*const */StiDutListHeader&);
    virtual ~StiDutListHeader ();

	// Serialization support items
//	DECLARE_SERIAL(StiTestRecord)
	void Serialize               (CArchive& ar);    // Communication
	void SerializeComm           (CArchive& ar);    // Communication
    void SerializeHeader         (CArchive& ar);    // Optimized files
    void SerializeHeaderOldFormat(CArchive& ar);    // Old files

    UINT CreateDutRecordKey (UINT extensionKey);
    void MakeTraceMessage (const CString&);
    void Empty (void);
    private:
    StiMessageList*     m_messageList;
    StiTestProgramInfo  m_programInfo;
    StiTesterInfo       m_testerInfo;
    StiBinSetup         m_binSetup;
    StiDutSumations     m_sumations;
    StiLimitList        m_limits;

    CString             m_lotNumber;
    CTime               m_setupTime;
    CTime               m_startRunTime;
    CTime               m_finishRunTime;
    UINT                m_numberOfSites;
    UINT                m_availableSiteMask;
    UINT                m_dutRecordKey;
    BOOL                m_leanLimitList;
};
 
#define TEST_FUNC_BIT       22  // Bits 0-21 are test number, 22-31 are test function number.
#define TEST_FUNC_MASK      0xFFC00000
#define TEST_NUMBER_MASK    0x003FFFFF
class DATACORE_API StiTestResult : public CObject
{
public:
    POSITION GetLimitPos (void) const {return m_limit;}
    void  SetLimitPos (POSITION in) {m_limit = in;}
    double GetValue (void) const {return m_value;}
    void  SetValue  (double in)  {m_value = in;}
    UINT  GetNumber (void) const {return m_number;}
    void  SetNumber (UINT in)    {m_number = in;}
    UINT  GetState  (void) const {return m_state;}
    void  SetState  (UINT in)    {m_state = in;}
    BOOL  GetPass   (void) const {return m_state == PASS_STATE;}
    void  SetPass   (BOOL in);
    BOOL  GetHeader (void) const {return m_state & HEADER_STATE;}
    void  SetHeader (BOOL in);
    BOOL  GetEndDut (void) const {return m_state == DUT_END_STATE;}
    void  SetEndDut (void)       {m_state = DUT_END_STATE;}
    double GetTestExecTime(void) const   {return m_testExecutionTime;}
    void  SetTestExecTime (double in)    {m_testExecutionTime = in;}

    StiTestResult ();
    StiTestResult (const StiTestResult&);
    StiTestResult& operator = (const StiTestResult&);
    virtual ~StiTestResult();

	// Serialization support items
//	DECLARE_SERIAL(StiTestRecord)
    void Serialize(CArchive& ar);
    void SerializeComm(CArchive& ar);
    void SerializeOld(CArchive& ar);
//    void SerializeTextOut(CStdioFile& outFile);
//    void SerializeExcelOut(CExcel * excel, int line, int * pos);
//    void SerializeExcelHeader(CExcel * excel, int * pos);

private:
    POSITION m_limit;
    double   m_value;
    UINT     m_state;
    UINT     m_number;
    double   m_testExecutionTime;
};
 
class DATACORE_API StiTestRecord : public CObject
{
    public:
          StiLimit& ModLimit (void)       {return m_limit;}
    const StiLimit& GetLimit (void) const {return m_limit;}
    void  SetLimit  (const StiLimit& in) {m_limit = in;}
          StiTestResult& ModTestResults (void) {return m_testResults;}
    const StiTestResult& GetTestResults (void) const {return m_testResults;}
    void  SetTestResults  (const StiTestResult& in) {m_testResults = in;}
    double GetDisplayValue (void) const;
    double GetValue (void) const;
    void  SetValue  (double in);
    UINT  GetNumber (void) const {return m_testResults.GetNumber();}
    void  SetNumber (UINT in)    {m_testResults.SetNumber(in);}
    UINT  GetState  (void) const {return m_testResults.GetState();}
    BOOL  GetPass   (void) const {return m_testResults.GetState() == PASS_STATE;}
    void  SetPass   (BOOL in)    {m_testResults.SetPass(in);}
    BOOL  GetHeader (void) const {return m_testResults.GetState() & HEADER_STATE;}
    void  SetHeader (BOOL in)    {m_testResults.SetHeader(in);}
    BOOL  GetEndDut (void) const {return m_testResults.GetState() == DUT_END_STATE;}
    void  SetEndDut (void)       {m_testResults.SetState(DUT_END_STATE);}
    double GetTestExecTime(void) const   {return m_testResults.GetTestExecTime();}
    void  SetTestExecTime (double in)    {m_testResults.SetTestExecTime(in);}
    void SetMessageList (StiMessageList* in) {m_messageList = in;}
    StiMessageList* GetMessageList (void) {return m_messageList;}

    StiTestRecord (StiLimit& limit, StiTestResult& testData);
    StiTestRecord (const StiTestRecord&);
    StiTestRecord& operator = (const StiTestRecord&);
    virtual ~StiTestRecord ();

    static CString MakeValueString(double value, STI_UNITS units);
    static CString MakeFloatString(double value);
    static CString GetLongUnitString (STI_UNITS units, BOOL translateFormatUnits = FALSE);
    static CString GetShortUnitString(STI_UNITS units, BOOL translateFormatUnits = FALSE);
           CString MakeTestNumberString (void);
	// Serialization support items
//	DECLARE_SERIAL(StiTestRecord)
	void Serialize(CArchive& ar);
    void SerializeTextOut(CStdioFile& outFile);
    void SerializeExcelOut(CExcel * excel, int line, int * pos);
    void SerializeExcelHeader(CExcel * excel, int * pos);

    void CheckLimit(void);
    void MakeTraceMessage (const CString&);
    private:
    StiMessageList* m_messageList;
    StiLimit&       m_limit;
    StiTestResult& m_testResults;
};
 
class StiMessageList;
class DATACORE_API StiDutRecord : public CObject
{
    public:
    POSITION GetTestResultHeadPos (void)         {return m_testResults.GetHeadPosition();}
    StiTestResult& GetNextTestResult (POSITION& pos){return m_testResults.GetNext(pos);}
    StiTestResult& GetNextTestResult (POSITION& pos, UINT number);
    StiTestResult& GetTestResult (int index);
    StiTestResult& GetTestResult (POSITION pos) {return m_testResults.GetAt(pos);}
    StiTestRecord  GetNextTestRecord (POSITION& pos);
    StiTestRecord  GetNextTestRecord (POSITION& pos, UINT number);
    StiTestRecord  GetTestRecord (int index);
    StiTestRecord  GetTestRecord (POSITION pos);
//    const StiLimit& GetLimit      (int test)     {return GetTestRecord(test).GetLimit();}
    double GetTestProgramExecTime (void) const   {return m_testProgramExecutionTime;}
    void  SetTestProgramExecTime  (double in)    {m_testProgramExecutionTime = in;}
    double GetTestProgramWaitTime (void) const   {return m_testProgramWaitTime;}
    void  SetTestProgramWaitTime  (double in)    {m_testProgramWaitTime = in;}
    double GetEndToStartTime      (void) const   {return m_endToStartTime;}
    void  SetEndToStartTime       (double in)    {m_endToStartTime = in;}
    double GetPreviousDLogSendTime(void) const   {return m_previousDLogSendTime;}
    void  SetPreviousDLogSendTime (double in)    {m_previousDLogSendTime = in;}
    int   GetNumberOfTestRecords  (void)         {return m_testResults.GetCount();}
    void  Empty                   (void)         {m_testResults.RemoveAll();}
    UINT  GetNumber               (void) const   {return m_number;}
    void  SetNumber               (UINT in)      {m_number = in;}
    SITES GetSiteNumber           (void) const   {return m_siteNumber;}
    void  SetSiteNumber           (SITES site)   {m_siteNumber = site;}
    UINT  GetHeaderKey            (void) const   {return m_headerKey;}
    void  SetHeaderKey            (UINT in)      {m_headerKey = in;}
    int   GetBin                  (void) const   {return m_softBinNumber;}
    void  SetBin                  (int in)       {m_softBinNumber = in;}
    void  SetNumberOfBins         (int in);
    void  DisqualifyBin           (int in);
    int   CountDutPassStates      (int* failCount, int* passCount, int* skipCount, int* runCount);
    int   GetMemSize              (void);
    void SetLimitList (StiLimitList* in) {m_limitList = in;}
    StiLimitList* GetLimitList(void) {return m_limitList;}
    void SetMessageList (StiMessageList* in) {m_messageList = in;}
    StiMessageList* GetMessageList(void) {return m_messageList;}

    StiDutRecord ();
    StiDutRecord (const StiDutRecord&);
    StiDutRecord& operator = (const StiDutRecord&);
    virtual ~StiDutRecord ();

	// Serialization support items
    void SerializeTextOut       (CStdioFile& outFile);
    void SerializeExcelOut      (CExcel * excel, int * line);
    void SerializeExcelHeader   (CExcel * excel);
    void SerializeOld           (CArchive& ar);
    void SerializeFat           (CArchive& ar);
    void SerializeLean          (CArchive& ar);
	void SerializeComm          (CArchive& ar);     // Communications
	void Serialize              (CArchive& ar);

    void CopyStuff (const StiDutRecord& source);
    void AddTestResult (StiTestResult& newTest) {m_testResults.AddTail (newTest);}
    void MakeTraceMessage (const CString&);
    private:
    CList<StiTestResult, StiTestResult&> m_testResults;
    StiMessageList* m_messageList;
    StiLimitList*   m_limitList;
    // Way to map different binning schemes.
    int     m_softBinNumber;
    int     m_binMask;
    UINT    m_number;
    SITES   m_siteNumber;
    UINT    m_headerKey;
    // preformance parametrics
    double  m_endToStartTime;
    double  m_testProgramExecutionTime;
    double  m_testProgramWaitTime;
    double  m_previousDLogSendTime;
    StiTestResult m_badTestResult;
    StiLimit      m_badLimit;
};
 
typedef void (*DLOGCALLBACK)    (void);
typedef void (*SUSPENDCALLBACK) (void);

class DATACORE_API StiDataLogList : public CObject
{
public:
    POSITION GetCurrentDutPos (SITES site)   {return m_currentDut[site];}
    void SetCurrentDutPos (POSITION in, SITES site) {m_currentDut[site] = in;}
    POSITION GetCurrentHeaderPos (void)   {return m_currentDutHeader;}
    void SetCurrentHeaderPos (POSITION in) {m_currentDutHeader = in;}
    const CString&      GetLotNumber(void);
    const StiBinSetup&  GetBinSetup (void);
    const StiDutSumations& GetSumations (void);

    StiTestRecord GetTestRecord(int index, SITES site);
    POSITION GetDutHeadPos      (void)         {return m_dutRecords.GetHeadPosition();}
    POSITION GetDutHeaderHeadPos(void)         {return m_dutListHeaders.GetHeadPosition();}
    BOOL FilterBinNumbers       (UINT filterMask);
    POSITION FindDut            (UINT number);
    BOOL IsNextDut              (UINT number, SITES site = ALL_SITES);
    BOOL IsPrevDut              (UINT number, SITES site = ALL_SITES);
    UINT GetNextDutNumber       (UINT number, SITES site = ALL_SITES);
    UINT GetPrevDutNumber       (UINT number, SITES site = ALL_SITES);
    BOOL IsNextSession          (UINT key);
    BOOL IsPrevSession          (UINT key);
    UINT GetNextSessionKey      (UINT key);
    UINT GetPrevSessionKey      (UINT key);

    StiDutRecord& GetNextDut    (POSITION& pos){return m_dutRecords.GetNext(pos);}
    StiDutRecord& GetNextDut    (POSITION& pos, UINT number);
    StiDutRecord& GetDutRecord  (int index);
    StiDutRecord& GetDutRecord  (POSITION pos) {return m_dutRecords.GetAt(pos);}
    POSITION FindDutHeader      (UINT dutHeaderKey);
    int GetCurrentHeaderIndex   (void);
    StiDutListHeader& GetDutHeader  (int index);
    StiDutListHeader& GetDutHeader  (POSITION pos) {return m_dutListHeaders.GetAt(pos);}
    StiDutListHeader& GetNextDutHeader (POSITION& pos) {return m_dutListHeaders.GetNext(pos);}
//    const StiLimit& GetLimit    (int test, SITES site) {return GetCurrentDut(site).GetTestRecord(test).GetLimit();}
    int   CountSessionPassStates(int* failCount, int* passCount);
    int   CountSessionDuts      (void);
    int   GetNumberOfDutHeaders (void)         {return m_dutListHeaders.GetCount();}
    int   GetNumberOfDutRecords (void)         {return m_dutRecords.GetCount();}
    int   GetNumberOfTestRecords(SITES site)     {return GetCurrentDut(site).GetNumberOfTestRecords();}
    int   GetNumberOfTestRecords(void);
    int   GetMemSize            (void);
    void  Empty                 (void);
    void  EmptyHeaders          (void);
    void  EmptyTestRecords      (void);
    DLOG_MODE GetTransportMode (void) const {return m_transportMode;}
    void SetTransportMode (DLOG_MODE in) {m_transportMode = in;}
    UINT GetTransportFilter (void) const {return m_transportFilter;}
    void SetTransportFilter (UINT in) {m_transportFilter = in;}
    DLOGCALLBACK    GetNotifyCallBack  (void) const {return m_notifyCallBack;}
    SUSPENDCALLBACK GetSuspendCallBack (void) const {return m_suspendCallBack;}
    void SetNotifyCallBack  (DLOGCALLBACK in)    {m_notifyCallBack  = in;}
    void SetSuspendCallBack (SUSPENDCALLBACK in) {m_suspendCallBack = in;}
    void SetMessageList (StiMessageList* in) {m_messageList = in;}
    StiMessageList* GetMessageList (void) {return m_messageList;}
    static STI_DLOG_FORMAT DetectDlogFormat(CFile& logFile);
    BOOL OpenDataLog    (LPCTSTR fileName);
    BOOL SaveDataLog    (LPCTSTR fileName, STI_DLOG_FORMAT dlogFormat);
    BOOL AppendDataLog  (LPCTSTR fileName, STI_DLOG_FORMAT dlogFormat);
    BOOL SaveDataLog    (LPCTSTR fileName, StiDutListHeader& header, STI_DLOG_FORMAT dlogFormat);

    StiDataLogList ();
    StiDataLogList (const StiDataLogList&);
    StiDataLogList& operator = (const StiDataLogList&);
    virtual ~StiDataLogList ();

	// Serialization support items
    void SerializeTextOut       (CStdioFile& outFile);
    void SerializeExcelOut      (CExcel * excel);
    void SerializeExcelHeader   (CExcel * excel);
	void Serialize              (CArchive& ar);
	void SerializeComm          (CArchive& ar);    // Communication

    void CopyStuff     (StiDataLogList& source, int numberOfSites);
    int  CreateNewDut  (int dutNumber, SITES site, int numberOfBins = 2);
    void AddDutRecord  (StiDutRecord& newDut,   SITES site);
    BOOL AddDutHeader  (StiDutListHeader& newDutHeader, UINT extensionKey = 0);
    void AddTestRecord (StiTestRecord& newTest, SITES site);
    StiDutRecord& GetCurrentDut (SITES site);
    StiDutListHeader& GetCurrentDutHeader (void);
    void SetCurrentDut (int index, SITES site);
    void SetCurrentDutHeader (int index);
    void MakeTraceMessage (const CString&);
private:
    BOOL DLogWillBeSent   (const StiTestRecord& newTest);
    BOOL OpenDataLogNew   (CFile& logFile);
    BOOL OpenDataLogOld   (CFile& logFile);
    BOOL OpenDataLogStdf  (CFile& logFile);
    BOOL SaveDataLogNew   (CFile& logFile, StiDutListHeader& header);
    BOOL SaveDataLogOld   (CFile& logFile, StiDutListHeader& header);
    BOOL SaveDataLogStdf  (CFile& logFile, StiDutListHeader& header);
    BOOL AppendDataLogNew (CFile& logFile);
    BOOL AppendDataLogOld (CFile& logFile);
    BOOL AppendDataLogStdf(CFile& logFile);
    CList<StiDutRecord, StiDutRecord&> m_dutRecords;
    CList<StiDutListHeader, StiDutListHeader&> m_dutListHeaders;
    StiMessageList* m_messageList;
    POSITION m_currentDut[MAX_TEST_SITES];
    POSITION m_currentDutHeader;
    DLOG_MODE m_transportMode;
    UINT      m_transportFilter;
    StiDutRecord m_badDut;
    StiDutListHeader m_badHeader;
    DLOGCALLBACK    m_notifyCallBack;
    SUSPENDCALLBACK m_suspendCallBack;
};
 
#endif
