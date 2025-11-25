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

#include "StdAfx.h"
#include "DataCore.h"
#include "GDataCore.h"
#include "DataLogEntry.h"
#include "TraceMessage.h"
#include "MultiSite.h"
#include "CExcel.h"
#include "StdfIo.h"

#define TEST_RECORD_OBJECT_VERSION  1
#define DUT_RECORD_OBJECT_VERSION   1
#define DUT_RECORD_KEY              0x1017
//#define DATALOGENTRY_OBJECT_VERSION 4
#define DATALOGENTRY_OBJECT_VERSION 3
// Revision history.
// 1 = original.
// 2 = added site number to Dut Record.
// 3 = added runtime filter to DLog list.
//// 4 = added more run time parametric data.


static UINT CreateStringKey (const char* string)
{
    UINT stringKey = 0;
    while (*string)
        stringKey += *string++;
    return stringKey;
}

StiTesterInfo::StiTesterInfo ()
{
    SetLoginMode(LOGIN_NOT);
    SetMadeWithDebugCode(FALSE);
    SetSystemType (-1);
    SetExecType   (-1);
}

StiTesterInfo::StiTesterInfo (const StiTesterInfo& source)
{
    *this = source;
}

StiTesterInfo& StiTesterInfo::operator = (const StiTesterInfo& source)
{
    SetLoginMode    (source.GetLoginMode());
    SetMadeWithDebugCode (source.GetMadeWithDebugCode());
    SetExecType     (source.GetExecType());
    SetSystemType   (source.GetSystemType());
    SetLoginName    (source.GetLoginName());
    SetComputerName (source.GetComputerName());
    SetRevision     (source.GetRevision());
    return *this;
}

StiTesterInfo::~StiTesterInfo ()
{
}

void StiTesterInfo::Serialize(CArchive& ar)
{
    int spare = 0;
//    int version = DATACORE_VERSION + TEST_PROPERTIES_VERSION;
	if (ar.IsStoring())
	{
//		ar << DATACORE_VERSION + TEST_PROPERTIES_VERSION;
        ar << GetLoginMode();
        ar << GetMadeWithDebugCode();
        ar << GetLoginName();
        ar << GetComputerName();
        ar << GetRevision();
        ar << GetSystemType();
        ar << GetExecType();
        ar << spare;
	}
	else
	{
//        ar >> version;
//        if ((version & 0xFFFF0000) > DATACORE_VERSION || (version & 0x0000FFFF) > TEST_PROPERTIES_VERSION)
//            StiGDataCore::MakeFileError ("Test Properties", DATACORE_VERSION + TEST_PROPERTIES_VERSION, version); 
        ar >> (int&)m_loginMode;
        ar >> m_madeWithDebugCode;
        ar >> m_loginName;
        ar >> m_computerName;
        ar >> m_revision;
        ar >> m_sysType;
        ar >> m_execType;
        ar >> spare;
	}
}

UINT StiTesterInfo::CreateDutRecordKey()
{
    UINT dutRecordKey = 0;
    dutRecordKey += CreateStringKey(m_computerName);
    dutRecordKey += CreateStringKey(m_loginName);
    dutRecordKey += CreateStringKey(m_revision);
    dutRecordKey += m_loginMode;
    dutRecordKey += m_madeWithDebugCode;
    return dutRecordKey;
}

StiTestProgramInfo::StiTestProgramInfo ()
{
    m_type = TEST_TYPE_SIMPLE;
    m_key  = 0;
}

StiTestProgramInfo::StiTestProgramInfo (const StiTestProgramInfo& source)
{
    *this = source;
}

StiTestProgramInfo& StiTestProgramInfo::operator = (const StiTestProgramInfo& source)
{
    SetName         (source.GetName());
    SetRevision     (source.GetRevision());
    SetType         (source.GetType());
    SetKey          (source.GetKey());
    return *this;
}

StiTestProgramInfo::~StiTestProgramInfo ()
{
}

void StiTestProgramInfo::Serialize(CArchive& ar)
{
    int spare = 0;
//    int version = DATACORE_VERSION + TEST_PROPERTIES_VERSION;
	if (ar.IsStoring())
	{
//		ar << DATACORE_VERSION + TEST_PROPERTIES_VERSION;
        ar << GetName();
        ar << GetRevision();
        ar << GetType();
        ar << GetKey();
        ar << spare;
        ar << spare;
        ar << spare;
        ar << spare;
	}
	else
	{
//        ar >> version;
//        if ((version & 0xFFFF0000) > DATACORE_VERSION || (version & 0x0000FFFF) > TEST_PROPERTIES_VERSION)
//            StiGDataCore::MakeFileError ("Test Properties", DATACORE_VERSION + TEST_PROPERTIES_VERSION, version); 
        ar >> m_name;
        ar >> m_revision;
        ar >> (int&)m_type;
        ar >> m_key;
        ar >> spare;
        ar >> spare;
        ar >> spare;
        ar >> spare;
	}
}

UINT StiTestProgramInfo::CreateDutRecordKey()
{
    UINT dutRecordKey = 0;
    dutRecordKey += CreateStringKey(m_name);
    dutRecordKey += CreateStringKey(m_revision);
    dutRecordKey += m_type;
    dutRecordKey += m_key;
    return dutRecordKey;
}

StiDutSumations::StiDutSumations ()
{
    memset (this, 0, sizeof(*this));
}

StiDutSumations::StiDutSumations (const StiDutSumations& source)
{
    *this = source;
}

StiDutSumations& StiDutSumations::operator = (const StiDutSumations& source)
{
    memcpy (this, &source, sizeof (*this));
    return *this;
}

StiDutSumations::~StiDutSumations ()
{
}

void StiDutSumations::SumUp (const StiBinSetup& binSetup, const StiDutRecord& dutRecord)
{
    AddDut();
    int bin = dutRecord.GetBin();
    if (bin == -1)
        AddBinNotSet();
    else if (bin >=0 && bin < MAXSOFTBINS)
        AddBin(bin);
    if (bin >= 0)
        AddPass(binSetup.IsBinGood(bin));
}

StiDutListHeader::StiDutListHeader ()
{
    m_setupTime         = CTime::GetCurrentTime();
    m_startRunTime      = CTime::GetCurrentTime();
    m_finishRunTime     = CTime::GetCurrentTime();
    m_numberOfSites     = 1;
    m_availableSiteMask = 0xFFFFFFFF;
    m_leanLimitList     = FALSE;
}

StiDutListHeader::StiDutListHeader (/*const */StiDutListHeader& source)
{
    *this = source;
}

StiDutListHeader& StiDutListHeader::operator = (/*const */StiDutListHeader& source)
{
    SetLotNumber        (source.GetLotNumber());
    SetSetupTime        (source.GetSetupTime());
    SetStartRunTime     (source.GetStartRunTime());
    SetFinishRunTime    (source.GetFinishRunTime());
    SetNumberOfSites    (source.GetNumberOfSites());
    SetAvailableSiteMask(source.GetAvailableSiteMask());
    SetLeanLimitList    (source.GetLeanLimitList());
    m_dutRecordKey  = source.GetDutRecordKey();
    m_binSetup      = source.m_binSetup;
    m_testerInfo    = source.m_testerInfo;
    m_programInfo   = source.m_programInfo;
    m_limits        = source.m_limits;
    return *this;
}

StiDutListHeader::~StiDutListHeader ()
{
}

void StiDutListHeader::SerializeHeader(CArchive& ar)
{
	if (ar.IsStoring())
	{	// Store
        ar << LIMIT_LIST_KEY;
        ar << DATALOG_FILE_VERSION;
    }
    else
    {   // loading
        int key = 0;
        int version = 0;
        ar >> key;
        ar >> version;
        if (key != LIMIT_LIST_KEY)
            StiGDataCore::MakeFileError ("DLog File", LIMIT_LIST_KEY, key); 
        if (version > DATALOG_FILE_VERSION)
            StiGDataCore::MakeFileError ("DLog File", DATALOG_FILE_VERSION, version); 
    }
    Serialize(ar);
    if (GetLeanLimitList())
    {
        ULONG   recordCount = 0;
    	if (ar.IsStoring())
	    {	// Store
            recordCount = m_limits.GetNumberOfLimits();
	    	ar.WriteCount(recordCount);
            POSITION pos = m_limits.GetHeadPosition();
            for (UINT i = 0 ; i < recordCount ; i++)
            {
                StiLimit& limit = m_limits.GetNextLimit(pos);
                limit.SerializeDLog(ar);
            }
        }
        else
        {
            StiLimit limit;
            recordCount = ar.ReadCount();
            for (UINT i = 0 ; i < recordCount ; i++)
            {
                limit.SerializeDLog(ar);
                m_limits.AddLimit(limit);
            }
        }
    }
}

void StiDutListHeader::SerializeHeaderOldFormat(CArchive& ar)
{
    int spare = 0;
    StiBinSetup binSetup;
	if (ar.IsStoring())
	{	// Store
        const StiTestProgramInfo& programInfo = GetProgramInfo();
        const StiTesterInfo& testerInfo       = GetTesterInfo();
        binSetup = GetBinSetup();

        ar << DATALOG_FILE_VERSION;
        binSetup.Serialize(ar);
        ar << GetLotNumber();
        ar << GetNumberOfSites();
        ar << testerInfo.GetMadeWithDebugCode();
        ar << testerInfo.GetLoginMode();
        ar << GetStartRunTime();
        ar << GetDutRecordKey();

        CString blank;
        CString loginType;
//        if (m_loginMode > LOGIN_OPERATOR)
//            loginType.LoadString(IDS_LOGINS + testerInfo.GetLoginMode());
        ar << programInfo.GetName();            // Test Program file
        ar << testerInfo.GetComputerName();     // Computer 
        ar << testerInfo.GetLoginName();        // Operator 
        ar << blank;                            // Time and date (uses startTime) 
        ar << programInfo.GetRevision();        // Test Program REV
        ar << testerInfo.GetRevision();         // TestScape REV
        ar << blank;                            // Spare
        ar << blank;                            // Spare
    }
    else
    {   // loading
        BOOL madeWithDebugCode = -1;   // Old file indicator.
        UINT numberOfSites;
        UINT dutRecordKey;
        LOGIN_STATE dataLoginMode;
        CTime   startTime;
        CString yieldHeader[8];
        CString lotNumber;
        int version = 0;
        ar >> version;
        if (version > DATALOG_FILE_VERSION)
            StiGDataCore::MakeFileError ("DLog File", DATALOG_FILE_VERSION, version); 

        binSetup.Serialize(ar);
        ar >> lotNumber;
        ar >> numberOfSites;
        if ((version & 0x0000FFFF) > 1)
        {
            ar >> madeWithDebugCode;
            ar >> (int&)dataLoginMode;
            ar >> startTime;
            ar >> dutRecordKey;
        }
        if ((version & 0x0000FFFF) > 2)
            for (int i = 0 ; i < 8 ; i++)
                ar >> yieldHeader[i];


        SetLotNumber      (lotNumber);
        SetStartRunTime   (startTime);
//        SetAvailableSiteMask(m_availableSiteMask);
        SetNumberOfSites  (numberOfSites);
        SetBinSetup       (binSetup);
        SetDutRecordKey   (dutRecordKey);

        StiTesterInfo& testerInfo = ModTesterInfo();
        testerInfo.SetComputerName  (yieldHeader[1]);
        testerInfo.SetLoginMode     (dataLoginMode);
        testerInfo.SetLoginName     (yieldHeader[2]);
        testerInfo.SetRevision      (yieldHeader[5]);
        testerInfo.SetMadeWithDebugCode(madeWithDebugCode);

        StiTestProgramInfo& testProgramInfo = ModProgramInfo();
        testProgramInfo.SetName     (yieldHeader[0]);
        testProgramInfo.SetRevision (yieldHeader[4]);
//        testProgramInfo.SetType     ();
        testProgramInfo.SetKey      (0);

    }
}

void StiDutListHeader::Serialize(CArchive& ar)
{
    SerializeComm(ar);
}

void StiDutListHeader::SerializeComm(CArchive& ar)
{   // Both communications and persistent file format.
    int spare = 0;
	if (ar.IsStoring())
	{
        ar << m_lotNumber;
        ar << m_setupTime;
        ar << m_startRunTime;
        ar << m_finishRunTime;
        ar << m_numberOfSites;
        ar << m_availableSiteMask;
        ar << m_dutRecordKey;
        ar << m_leanLimitList;
        ar << spare;
        ar << spare;
	}
	else
	{
        ar >> m_lotNumber;
        ar >> m_setupTime;
        ar >> m_startRunTime;
        ar >> m_finishRunTime;
        ar >> m_numberOfSites;
        ar >> m_availableSiteMask;
        ar >> m_dutRecordKey;
        ar >> m_leanLimitList;
        ar >> spare;
        ar >> spare;
	}
    m_binSetup.Serialize(ar);
    m_testerInfo.Serialize(ar);
    m_programInfo.Serialize(ar);
}

UINT StiDutListHeader::CreateDutRecordKey(UINT extensionKey)
{
    m_dutRecordKey = 0;
    m_dutRecordKey += CreateStringKey(m_lotNumber);
    m_dutRecordKey += m_numberOfSites;
    m_dutRecordKey += m_availableSiteMask;
    m_dutRecordKey += m_leanLimitList;
    m_dutRecordKey += m_binSetup.CreateDutRecordKey();
    m_dutRecordKey += m_testerInfo.CreateDutRecordKey();
    m_dutRecordKey += m_programInfo.CreateDutRecordKey();
    m_dutRecordKey += (extensionKey << EXTENSION_KEY_BIT);
    return m_dutRecordKey;
}

void StiDutListHeader::Empty()
{
    m_limits.Empty();
}

StiTestResult::StiTestResult ()
{
    m_limit = NULL;
    m_state = 0;
    m_value = 0.0;
    SetNumber (-1);
    SetTestExecTime(0.0);
}

StiTestResult::StiTestResult (const StiTestResult& source)
{
    *this = source;
}

StiTestResult& StiTestResult::operator = (const StiTestResult& source)
{
    memcpy (this, &source, sizeof (*this));
    return *this;
}

StiTestResult::~StiTestResult ()
{
}

void StiTestResult::SerializeOld(CArchive& ar)
{
	CObject::Serialize(ar);
    int spare = 0;
	if (ar.IsStoring())
	{	// Store
		ar << DATACORE_VERSION + TEST_RECORD_OBJECT_VERSION;
        ar << m_value;
        ar << GetState ();
        ar << GetNumber();
        ar << GetTestExecTime();
        ar << spare;
        ar << spare;
	}
	else
	{	// loading
        int version;
        ar >> version;
        if ((version & 0xFFFF0000) > DATACORE_VERSION || (version & 0x0000FFFF) > TEST_RECORD_OBJECT_VERSION)
            StiGDataCore::MakeFileError ("Test Record", DATACORE_VERSION + TEST_RECORD_OBJECT_VERSION, version); 
        ar >> m_value;
        ar >> m_state;
        ar >> m_number;
        ar >> m_testExecutionTime;
        ar >> spare;
        ar >> spare;
	}
}

void StiTestResult::SerializeComm(CArchive& ar)
{
    Serialize(ar);
}

void StiTestResult::Serialize(CArchive& ar)
{   // Optimized for size.
	CObject::Serialize(ar);
    int spare = 0;
	if (ar.IsStoring())
	{	// Store
		ar << (short) TEST_RECORD_OBJECT_VERSION;
        ar << (short) GetState ();
        ar << GetNumber();
        ar << m_value;
        ar << GetTestExecTime();
	}
	else
	{	// loading
        short version;
        ar >> version;
        if (version > TEST_RECORD_OBJECT_VERSION)
            StiGDataCore::MakeFileError ("Test Record", DATACORE_VERSION + TEST_RECORD_OBJECT_VERSION, version); 
        ar >> (short&) m_state;
        ar >> m_number;
        ar >> m_value;
        ar >> m_testExecutionTime;
	}
}

void StiTestRecord::MakeTraceMessage(const CString& messageText)
{
    if (m_messageList)
    {
        StiTraceMessage message;
        message.SetMessage(messageText);
        message.SetModule("Data Core");
        message.SetObjectId("Test Record");
        message.SetType(MESSAGE_TYPE_INFO);
        m_messageList->AddMessage(message);
    }
}

void StiTestRecord::CheckLimit()
{   // Done in user units - should use base units.
    SetPass(TRUE);
    double minimum = GetLimit().GetMinimum();
    double maximum = GetLimit().GetMaximum();
    if (minimum != INVALID_FLOAT)
        if (GetValue() < minimum)
            SetPass(FALSE);
    if (maximum != INVALID_FLOAT)
        if (GetValue() > maximum)
            SetPass(FALSE);
    if (maximum != INVALID_FLOAT && minimum != INVALID_FLOAT)
        if (minimum > maximum)
        {
            CString message;
            message.Format(StiGDataCore::LoadCString(IDS_TR_ERRORS), minimum, maximum);
            MakeTraceMessage(message);
        }
}

double StiTestRecord::GetDisplayValue (void) const
{
    return StiUnitConvert::ConvertToUser(m_testResults.GetValue(), GetLimit().GetDisplayUnits());
}

double StiTestRecord::GetValue (void) const
{
    return StiUnitConvert::ConvertToUser(m_testResults.GetValue(), GetLimit().GetUnits());
}

void  StiTestRecord::SetValue  (double in) 
{
    m_testResults.SetValue(StiUnitConvert::ConvertToBase(in, GetLimit().GetUnits()));
}

void  StiTestResult::SetPass (BOOL in)
{
    if (in)
        SetState (GetState() | PASS_STATE);
    else
        SetState (GetState() & ~ PASS_STATE);
}

void  StiTestResult::SetHeader (BOOL in)
{
    if (in)
        SetState (GetState() |   HEADER_STATE);
    else
        SetState (GetState() & ~ HEADER_STATE);
}

StiTestRecord::StiTestRecord (StiLimit& limit, StiTestResult& testData) 
              : m_limit (limit) , m_testResults (testData)
{
    m_messageList = NULL;
}

StiTestRecord::StiTestRecord (const StiTestRecord& source) 
              : m_limit (source.m_limit) , m_testResults (source.m_testResults)
{
    *this = source;
}

StiTestRecord& StiTestRecord::operator = (const StiTestRecord& source)
{
    SetLimit        (source.GetLimit());
    SetTestResults  (source.GetTestResults());
    return *this;
}

StiTestRecord::~StiTestRecord ()
{
}

CString StiTestRecord::MakeFloatString(double value)
{
//------------------------------------------------------------------------------
// Create a string from a floating point number.
//------------------------------------------------------------------------------
    return StiLimit::MakeFloatString(value);
}

CString StiTestRecord::MakeValueString(double value, STI_UNITS units)
{
    return StiLimit::MakeValueString(value, units);
}

CString StiTestRecord::GetLongUnitString (STI_UNITS units, BOOL translateFormatUnits)
{
    if (translateFormatUnits || units < U_INT)
        return StiGDataCore::LoadCString(IDS_UOML + units);
    else
        return CString (" ");
}

CString StiTestRecord::GetShortUnitString (STI_UNITS units, BOOL translateFormatUnits)
{
    if (translateFormatUnits || units < U_INT)
        return StiGDataCore::LoadCString(IDS_UOMS + units);
    else
        return CString (" ");
}

CString StiTestRecord::MakeTestNumberString ()
{
    CString numberString;
    UINT testNumber = GetNumber();
    UINT testFunctionNumber = (testNumber & TEST_FUNC_MASK) >> TEST_FUNC_BIT;
    testNumber &= TEST_NUMBER_MASK;
    if (testFunctionNumber && testNumber)
        numberString.Format("%d.%d", testFunctionNumber, testNumber);
    else if (testFunctionNumber)
        numberString.Format("%d", testFunctionNumber);
    else if (testNumber)
        numberString.Format("%d", testNumber);

    return numberString;
}

void StiTestRecord::SerializeTextOut(CStdioFile& outFile)
{
	char tmp[512];
    const StiLimit& limit = GetLimit();
    STI_UNITS units = limit.GetDisplayUnits();
    CString pf = " ";
	if (GetState() == FAIL_STATE)
        pf="F"; 
	if (GetState() == HEADER_STATE)
        pf="S"; 
	sprintf(tmp,"%s\t%-45s\t%15s\t%6s\t%1s\t%15s\t%15s\t%-s\n",
		    MakeTestNumberString(),
            limit.GetName(),
            StiLimit::MakeValueString(GetDisplayValue(), units),
            GetShortUnitString(units),
            pf,
            StiLimit::MakeValueString(limit.GetDisplayMinimum(), units),
            StiLimit::MakeValueString(limit.GetDisplayMaximum(), units),
            limit.GetComment());
	outFile.WriteString(tmp);
}

void StiTestRecord::SerializeExcelOut(CExcel * excel, int line, int *pos)
{
	if ( (*pos) > 210 )
		return;

	char cells[56];
    const StiLimit& limit = GetLimit();
    STI_UNITS units = limit.GetDisplayUnits();
    CString pf = " ";
	if (GetState() == FAIL_STATE)
        pf="F"; 
	if (GetState() == HEADER_STATE)
        pf="S"; 

    UINT testNumber = GetNumber();
    UINT testFunctionNumber = (testNumber & TEST_FUNC_MASK) >> TEST_FUNC_BIT;
    testNumber &= TEST_NUMBER_MASK;

    if (testNumber)
	{
		excel->SetCellsValue (excel->CellRange(cells, *pos, line), LPCTSTR(StiLimit::MakeValueString(GetDisplayValue(), units)));
		// FailFlag somewhere here
		(*pos) ++;
	}
}

void StiTestRecord::SerializeExcelHeader(CExcel * excel, int * pos)
{
	if ( (*pos) > 210 )
		return;

	char tmp[512];
	char cells[56];
    const StiLimit& limit = GetLimit();
    STI_UNITS units = limit.GetDisplayUnits();
    CString pf = " ";
 	if (GetState() == FAIL_STATE)
        pf="F"; 
	if (GetState() == HEADER_STATE)
        pf="S"; 

    UINT testNumber = GetNumber();
    UINT testFunctionNumber = (testNumber & TEST_FUNC_MASK) >> TEST_FUNC_BIT;
    testNumber &= TEST_NUMBER_MASK;

    if (testFunctionNumber)
        sprintf(tmp, "%d", testFunctionNumber);
    else if (testNumber)
        sprintf(tmp, "%d", testNumber);

	sprintf ( tmp, "%s. %s", tmp, limit.GetName() );

	CString unit = GetShortUnitString(units);

	if ( LPCTSTR(unit)[0] != '\0' && LPCTSTR(unit)[0] != ' ')
		sprintf ( tmp, "%s (%s)" , tmp, LPCTSTR(unit) );

	if ( testNumber )
	{
		excel->SetCellsValue (excel->CellRange(cells, *pos, 2), tmp);
		excel->SetCellsValue (excel->CellRange(cells, *pos, 3), LPCTSTR(StiLimit::MakeValueString(limit.GetDisplayMinimum(), units)));
		excel->SetCellsValue (excel->CellRange(cells, *pos, 4), LPCTSTR(StiLimit::MakeValueString(limit.GetDisplayMaximum(), units)));
		(*pos)++;
	}
	else
	{
		excel->SetCellsValue (excel->CellRange(cells, *pos, 1), tmp);
	}
}

//IMPLEMENT_SERIAL (StiTestRecord, CObject, 0x0001)
void StiTestRecord::Serialize(CArchive& ar)
{
    m_testResults.Serialize(ar);
	m_limit.Serialize(ar);
}

//---------------------------------------------------------------------------
// The dut record contains a list of test records.  A test record contains
// the result of one device test.
//---------------------------------------------------------------------------
void StiDutRecord::MakeTraceMessage(const CString& messageText)
{
    if (m_messageList)
    {
        StiTraceMessage message;
        message.SetMessage(messageText);
        message.SetModule("Data Core");
        message.SetObjectId("Dut Record");
        message.SetType(MESSAGE_TYPE_ERROR);
        m_messageList->AddMessage(message);
    }
}

StiTestResult& StiDutRecord::GetTestResult (int index)
{
    if (index >= m_testResults.GetCount())
    {
        CString message;
        message.Format(StiGDataCore::LoadCString(IDS_DL_ERROR2), index, m_testResults.GetCount());
        MakeTraceMessage(message);
        return m_badTestResult;    
    }
    return m_testResults.GetAt(m_testResults.FindIndex (index));
}

StiTestResult& StiDutRecord::GetNextTestResult(POSITION& pos, UINT number)
{
    while (pos)
    {
        StiTestResult& test = m_testResults.GetNext(pos);
        if (test.GetNumber() == number)
            return test;
    }
    return m_badTestResult;
}

StiTestRecord StiDutRecord::GetNextTestRecord(POSITION& pos)
{
    StiTestResult& testResult = m_testResults.GetNext(pos);
    StiTestRecord testRecord(m_limitList->GetLimit(testResult.GetLimitPos()), testResult);
    return testRecord;
}

StiTestRecord StiDutRecord::GetNextTestRecord(POSITION& pos, UINT number)
{
    while (pos)
    {
        StiTestResult& testResult = m_testResults.GetNext(pos);
        if (testResult.GetNumber() == number)
        {
            StiTestRecord testRecord(m_limitList->GetLimit(testResult.GetLimitPos()), testResult);
            return testRecord;
        }
    }
    return StiTestRecord(m_badLimit, m_badTestResult);
}

void StiDutRecord::SetNumberOfBins (int bins)
{	// bins is one relative.
    if (bins > 0 && bins < MAXSOFTBINS)
    {
        int mask = 1;
        m_binMask = 0;
        for (int i = 0 ; i < bins ; i++)
        {
            m_binMask |= mask;
            mask <<= 1;
        }
    }
}

void StiDutRecord::DisqualifyBin (int bin)
{   // bin is zero relative.
    if (bin >= 0 && bin < MAXSOFTBINS)
    {
        int mask = 0x00000001;
        for (int i = 0 ; i < bin ; i++)
            mask <<= 1;
        mask = ~ mask;
        m_binMask &= mask;
        int softBin = 31;
        mask = 0x40000000;  // Avoid sign carry.
		while (! (m_binMask & mask) && softBin)
		{	// Find first (lowest) bin.
			mask >>= 1;
			softBin--;
		}
		while ((m_binMask & mask) && softBin)
		{	// Find first (lowest) disqualified bin.
			mask >>= 1;
			softBin--;
		}
		SetBin (softBin);
    }
}

StiDutRecord::StiDutRecord ()
{
    m_messageList   = NULL;
    m_limitList     = NULL;
    SetBin          (-1);
    SetNumberOfBins (2);
    SetNumber       (-1);
    SetHeaderKey    (0);
    SetSiteNumber   (ALL_SITES);
    SetTestProgramExecTime  (0.0);
    SetTestProgramWaitTime  (0.0);
    SetPreviousDLogSendTime (0.0);
    SetEndToStartTime       (0.0);
}

StiDutRecord::StiDutRecord (const StiDutRecord& source)
{
    *this = source;
}

void StiDutRecord::CopyStuff (const StiDutRecord& source)
{
    SetBin    (source.GetBin());
    SetNumber (source.GetNumber());
    m_binMask = source.m_binMask;
    SetTestProgramExecTime  (source.GetTestProgramExecTime  ());
    SetTestProgramWaitTime  (source.GetTestProgramWaitTime  ());
    SetPreviousDLogSendTime (source.GetPreviousDLogSendTime ());
    SetEndToStartTime       (source.GetEndToStartTime       ());
}

int StiDutRecord::CountDutPassStates (int* failCount, int* passCount, int* skipCount, int* runCount)
{
//------------------------------------------------------------------------------
// Scans the test records of the DUT and counts the passes.  Total record - passes = fails.
//------------------------------------------------------------------------------
    *passCount = 0;
    *failCount = 0;
    *runCount  = 0;
    *skipCount = 0;
    int totalCount = 0;
    POSITION pos = m_testResults.GetHeadPosition();
    while (pos)
    {
        UINT state = m_testResults.GetNext(pos).GetState();
        if (state == PASS_STATE)
            (*passCount)++;
        else if (state == FAIL_STATE)
            (*failCount)++;
        else if (state == RUN_STATE)
            (*runCount)++;
        else if (state == HEADER_STATE)
            (*skipCount)++;
        if (state <= PASS_STATE)
            totalCount++;
    }
    return totalCount;
}

int StiDutRecord::GetMemSize ()
{
//------------------------------------------------------------------------------
// Scans the test records of the DUT and adds up the total memory size.
// The memory size reflects what would be used in a serialized object.
//------------------------------------------------------------------------------
    int memSize = 0;
    POSITION pos = m_testResults.GetHeadPosition();
    while (pos)
    {
        StiTestRecord& testRecord = GetNextTestRecord(pos);
        memSize += sizeof(testRecord);
        memSize += testRecord.GetLimit().GetName().GetLength();
        memSize += testRecord.GetLimit().GetComment().GetLength();
    }
    return memSize;
}

StiDutRecord& StiDutRecord::operator = (const StiDutRecord& source)
{
    SetMessageList  (source.m_messageList);
    SetLimitList    (source.m_limitList);
    SetBin          (source.GetBin());
    SetNumber       (source.GetNumber());
    SetSiteNumber   (source.GetSiteNumber());
    SetHeaderKey    (source.GetHeaderKey());
    m_binMask = source.m_binMask;
    SetTestProgramExecTime  (source.GetTestProgramExecTime  ());
    SetTestProgramWaitTime  (source.GetTestProgramWaitTime  ());
    SetPreviousDLogSendTime (source.GetPreviousDLogSendTime ());
    SetEndToStartTime       (source.GetEndToStartTime       ());
    m_testResults.RemoveAll();
    POSITION position;
    position = source.m_testResults.GetHeadPosition();
    while (position)
        m_testResults.AddTail(StiTestResult(source.m_testResults.GetNext(position)));
    return *this;
}

StiDutRecord::~StiDutRecord ()
{
}

void StiDutRecord::SerializeTextOut(CStdioFile& outFile)
{
	char tmp[512];
    outFile.WriteString("\n");
	sprintf (tmp, "Dut: %d\tExecution Time: %12.4lf ms\n",
	  		GetNumber(),
            GetTestProgramExecTime());
    outFile.WriteString(tmp);

    POSITION position = m_testResults.GetHeadPosition();
    while (position)
    {
        StiTestResult& testResults = m_testResults.GetNext(position);
        StiTestRecord testRecord (m_limitList->GetLimit(testResults.GetLimitPos()), testResults);
        testRecord.SerializeTextOut(outFile);
    }
}

void StiDutRecord::SerializeExcelOut (CExcel * excel, int * line)
{
	char tmp[512];
	char cells[56];
	sprintf (tmp, "%d", GetNumber() );
	excel->SetCellsValue (excel->CellRange (cells, 1, *line), tmp);
	sprintf (tmp, "%12.4lf", GetTestProgramExecTime());
	excel->SetCellsValue (excel->CellRange (cells, 2, *line), tmp);

	int col = 3;

    POSITION position = m_testResults.GetHeadPosition();
    while (position)
    {
        StiTestResult& testResults = m_testResults.GetNext(position);
        StiTestRecord testRecord (m_limitList->GetLimit(testResults.GetLimitPos()), testResults);
        testRecord.SerializeExcelOut(excel, *line, &col);
    }
	(*line) ++;
}

void StiDutRecord::SerializeExcelHeader(CExcel * excel)
{
	int col = 3;

    POSITION position = m_testResults.GetHeadPosition();
    while (position)
    {
        StiTestResult& testResults = m_testResults.GetNext(position);
        StiTestRecord testRecord (m_limitList->GetLimit(testResults.GetLimitPos()), testResults);
	    testRecord.SerializeExcelHeader(excel, &col);
    }
}

void StiDutRecord::SerializeOld(CArchive& ar)
{
	CObject::Serialize(ar);
    ULONG   recordCount = 0;
    int     spare = 0;
	if (ar.IsStoring())
	{
		ar << DATACORE_VERSION + DATALOGENTRY_OBJECT_VERSION;
        ar << GetBin();
        ar << GetNumber();
        ar << m_binMask;
        ar << GetTestProgramExecTime();
        ar << GetTestProgramWaitTime();
        ar << GetSiteNumber();
        ar << GetHeaderKey();
        ar << spare;
        recordCount = m_testResults.GetCount();
		ar.WriteCount(recordCount);
        POSITION pos = m_testResults.GetHeadPosition();
        for (UINT i = 0 ; i < recordCount ; i++)
        {
            StiTestResult& testResult = m_testResults.GetNext(pos);
            StiLimit& limit = m_limitList->GetLimit(testResult.GetLimitPos());
            testResult.SerializeOld(ar);
            limit.SerializeOldDLog(ar);
        }
	}
	else
	{
        StiLimit limit;
        StiTestResult testResult;
        int version;
        ar >> version;
        if ((version & 0xFFFF0000) > DATACORE_VERSION || (version & 0x0000FFFF) > DATALOGENTRY_OBJECT_VERSION)
            StiGDataCore::MakeFileError ("Dut Record", DATACORE_VERSION + DATALOGENTRY_OBJECT_VERSION, version); 
        ar >> m_softBinNumber;
        ar >> m_number;
        ar >> m_binMask;
        ar >> m_testProgramExecutionTime;
        ar >> m_testProgramWaitTime;
        if ((version & 0x0000FFFF) > 1)
        {
            ar >> (int&) m_siteNumber;
            ar >> m_headerKey;
            ar >> spare;
        }
        recordCount = ar.ReadCount();
        for (UINT i = 0 ; i < recordCount ; i++)
        {
            testResult.SetLimitPos(NULL);
            limit.ClearTestRecordKey();
            testResult.SerializeOld(ar);
            limit.SerializeOldDLog(ar);
            limit.SetTestRecordKey(testResult.GetNumber());
            testResult.SetLimitPos(m_limitList->FindOrAddLimit(limit));
            m_testResults.AddTail(testResult);
        }
	}
}

void StiDutRecord::SerializeFat(CArchive& ar)
{
	CObject::Serialize(ar);
    ULONG   recordCount = 0;
    int     spare = 0;
	if (ar.IsStoring())
	{
		ar << (short) DUT_RECORD_KEY;
		ar << (short) DUT_RECORD_OBJECT_VERSION;
        ar << GetBin();
        ar << GetNumber();
        ar << m_binMask;
        ar << GetTestProgramExecTime();
        ar << GetTestProgramWaitTime();
//        ar << GetPreviousDLogSendTime();  // for version 2 ?
//        ar << GetEndToStartTime();
        ar << GetSiteNumber();
        ar << GetHeaderKey();
        ar << spare;
        recordCount = m_testResults.GetCount();
		ar.WriteCount(recordCount);
        POSITION pos = m_testResults.GetHeadPosition();
        for (UINT i = 0 ; i < recordCount ; i++)
        {
            StiTestResult& testResult = m_testResults.GetNext(pos);
            StiLimit& limit = m_limitList->GetLimit(testResult.GetLimitPos());
            testResult.Serialize(ar);
            limit.SerializeDLog(ar);
        }
	}
	else
	{
        StiLimit limit;
        StiTestResult testResult;
        short version;
        ar >> version;
        if (version != DUT_RECORD_KEY)
            StiGDataCore::MakeFileError ("Dut Record", DUT_RECORD_OBJECT_VERSION, version); 
        ar >> version;
        ar >> m_softBinNumber;
        ar >> m_number;
        ar >> m_binMask;
        ar >> m_testProgramExecutionTime;
        ar >> m_testProgramWaitTime;
//        if (version > 1)
//        {
//            ar >> m_previousDLogSendTime;
//            ar >> m_endToStartTime;
//        }
        ar >> (int&) m_siteNumber;
        ar >> m_headerKey;
        ar >> spare;
        recordCount = ar.ReadCount();
        for (UINT i = 0 ; i < recordCount ; i++)
        {
            testResult.SetLimitPos(NULL);
            limit.ClearTestRecordKey();
            testResult.Serialize(ar);
            limit.SerializeDLog(ar);
            limit.SetTestRecordKey(testResult.GetNumber());
            testResult.SetLimitPos(m_limitList->FindOrAddLimit(limit));
            m_testResults.AddTail(testResult);
        }
	}
}

StiLimitList* g_limitList = NULL;

void StiDutRecord::SerializeLean(CArchive& ar)
{
	CObject::Serialize(ar);
    int     spare = 0;
	if (ar.IsStoring())
	{
		ar << (short) DUT_RECORD_KEY;
		ar << (short) DUT_RECORD_OBJECT_VERSION;
        ar << GetBin();
        ar << GetNumber();
        ar << m_binMask;
        ar << GetTestProgramExecTime();
        ar << GetTestProgramWaitTime();
//        ar << GetPreviousDLogSendTime();  // for version 2 ?
//        ar << GetEndToStartTime();
        ar << GetSiteNumber();
        ar << GetHeaderKey();
        ar << spare;
	}
	else
	{
        short version;
        ar >> version;
        if (version != DUT_RECORD_KEY)
            StiGDataCore::MakeFileError ("Dut Record", DUT_RECORD_OBJECT_VERSION, version); 
        ar >> version;
        ar >> m_softBinNumber;
        ar >> m_number;
        ar >> m_binMask;
        ar >> m_testProgramExecutionTime;
        ar >> m_testProgramWaitTime;
//        if (version > 1)
//        {
//            ar >> m_previousDLogSendTime;
//            ar >> m_endToStartTime;
//        }
        ar >> (int&) m_siteNumber;
        ar >> m_headerKey;
        ar >> spare;
	}
    m_testResults.Serialize(ar);
    if (ar.IsLoading())
    {
        POSITION resultPos = m_testResults.GetHeadPosition();
        POSITION limitPos  = m_limitList->GetHeadPosition();
        while (resultPos)
        {
            StiTestResult& result = m_testResults.GetNext(resultPos);
            limitPos = m_limitList->FindLimit(result.GetNumber());
            result.SetLimitPos(limitPos);
        }
    }
}

void StiDutRecord::Serialize(CArchive& ar)
{
    ASSERT(FALSE);
    SerializeComm(ar);
}

void StiDutRecord::SerializeComm(CArchive& ar)
{   // Communications, non-persistent format.
    ULONG   recordCount = 0;
	CObject::Serialize(ar);
	if (ar.IsStoring())
	{
		ar << (short) DUT_RECORD_KEY;
        ar << GetBin();
        ar << GetNumber();
        ar << m_binMask;
        ar << GetTestProgramExecTime();
        ar << GetTestProgramWaitTime();
//        ar << GetPreviousDLogSendTime();  // for extra diagnostics.
//        ar << GetEndToStartTime();
        ar << GetSiteNumber();
        ar << GetHeaderKey();
        recordCount = m_testResults.GetCount();
		ar.WriteCount(recordCount);
        POSITION pos = m_testResults.GetHeadPosition();
        for (UINT i = 0 ; i < recordCount ; i++)
        {
            StiTestResult& testResult = m_testResults.GetNext(pos);
            StiLimit& limit = m_limitList->GetLimit(testResult.GetLimitPos());
            testResult.SerializeComm(ar);
            limit.SerializeComm(ar);
        }
	}
	else
	{
        short version;
        StiLimit limit;
        StiTestResult testResult;
        ar >> version;
        if (version != DUT_RECORD_KEY)
            StiGDataCore::MakeFileError ("Dut Record", DUT_RECORD_KEY, version); 
        ar >> m_softBinNumber;
        ar >> m_number;
        ar >> m_binMask;
        ar >> m_testProgramExecutionTime;
        ar >> m_testProgramWaitTime;
//        ar >> m_previousDLogSendTime;     // Extra Diagnostics
//        ar >> m_endToStartTime;
        ar >> (int&) m_siteNumber;
        ar >> m_headerKey;
        SetLimitList(g_limitList);
        recordCount = ar.ReadCount();
        for (UINT i = 0 ; i < recordCount ; i++)
        {
            testResult.SetLimitPos(NULL);
            limit.ClearTestRecordKey();
            testResult.SerializeComm(ar);
            limit.SerializeComm(ar);
            testResult.SetLimitPos(m_limitList->FindOrAddLimit(limit));
            m_testResults.AddTail(testResult);
        }
	}
}

template <> void AFXAPI SerializeElements <StiTestResult> ( CArchive& ar, StiTestResult* pTestResults, int nCount )
{
    for ( int i = 0; i < nCount; i++, pTestResults++ )
        pTestResults->Serialize( ar );
}

//---------------------------------------------------------------------------
// The data log list contains a list of dut records.  A dut record contains
// the result of testing one dut.
//---------------------------------------------------------------------------
void StiDataLogList::MakeTraceMessage(const CString& messageText)
{
    if (m_messageList)
    {
        StiTraceMessage message;
        message.SetMessage(messageText);
        message.SetModule("Data Core");
        message.SetObjectId("Data Log List");
        message.SetType(MESSAGE_TYPE_ERROR);
        m_messageList->AddMessage(message);
    }
}

void StiDataLogList::AddTestRecord (StiTestRecord& newTest, SITES site)
{
//    if (GetTransportMode() != DLOG_MODE_OFF)
    if (DLogWillBeSent(newTest))
    {
        StiLimit& limit = newTest.ModLimit();
        StiTestResult& testResult = newTest.ModTestResults();
        if (GetCurrentDutHeader().GetLeanLimitList())
            limit.SetTestRecordKey(testResult.GetNumber());
        POSITION limitPos = GetCurrentDutHeader().AddLimit(limit);
        testResult.SetLimitPos(limitPos);
        GetCurrentDut(site).AddTestResult(testResult);
        if (GetTransportMode() == DLOG_MODE_IMMEDIATE)
            if (m_notifyCallBack != NULL)
            {
                (*m_notifyCallBack) ();
                GetCurrentDut(site).Empty();
            }
        if (m_suspendCallBack)
            if (newTest.GetState() == FAIL_STATE)
                (*m_suspendCallBack) ();
    }
}

BOOL StiDataLogList::DLogWillBeSent (const StiTestRecord& newTest)
{
    BOOL send = TRUE;

    if (GetTransportMode() != DLOG_MODE_HOLD)
    {
        if (GetTransportMode() == DLOG_MODE_OFF)
            send = FALSE;
        else
        {
            UINT mask = 0x00000001;
            mask <<= newTest.GetState();
            if (! (GetTransportFilter() & mask))
                send = FALSE;
        }
    }

    return send;
}

BOOL StiDataLogList::FilterBinNumbers(UINT filterMask)
{
    BOOL filtered = FALSE;
    if (GetNumberOfDutRecords() > 0)
    {
        POSITION pos = GetDutHeadPos();
        while (pos)
        {
            POSITION removePos = pos;
            StiDutRecord& dutRecord = GetNextDut(pos);
            int binNumber = dutRecord.GetBin();
            UINT binMask = 0x0001 << binNumber;
            if (binMask & filterMask)
            {
                m_dutRecords.RemoveAt(removePos);
                filtered = TRUE;
            }
        }
    }
    return filtered;
}

void StiDataLogList::AddDutRecord (StiDutRecord& newDut, SITES site)
{
    newDut.SetMessageList(GetMessageList());
    POSITION pos = m_dutRecords.AddTail (newDut);
    SetCurrentDutPos (pos, site);
}

StiTestRecord StiDataLogList::GetTestRecord(int index, SITES site)
{
    StiTestResult& testResults = GetCurrentDut(site).GetTestResult(index);
    StiTestRecord testRecord (GetCurrentDutHeader().GetLimit(testResults.GetLimitPos()), testResults);
    return testRecord;
}

POSITION StiDataLogList::FindDutHeader (UINT dutHeaderKey)
{
    POSITION pos = m_dutListHeaders.GetHeadPosition();
    while (pos)
    {
        if (m_dutListHeaders.GetAt(pos).GetDutRecordKey() == dutHeaderKey)
            return pos;
        m_dutListHeaders.GetNext(pos);
    }
    return NULL;
}

int StiDataLogList::GetCurrentHeaderIndex ()
{
    int index = 0;
    POSITION pos = m_dutListHeaders.GetHeadPosition();
    while (pos)
    {
        if (pos == m_currentDutHeader)
            return index;
        index++;
        m_dutListHeaders.GetNext(pos);
    }
    return -1;
}

BOOL StiDataLogList::AddDutHeader (StiDutListHeader& newDutHeader, UINT extensionKey)
{
    BOOL newOne = FALSE;
    newDutHeader.SetMessageList(GetMessageList());
    UINT dutRecordKey = newDutHeader.CreateDutRecordKey(extensionKey);
    POSITION pos = FindDutHeader(dutRecordKey);
    if (pos == NULL)
    {
        pos = m_dutListHeaders.AddTail (newDutHeader);
        newOne = TRUE;
    }
    SetCurrentHeaderPos (pos);
    return newOne;
}

int StiDataLogList::CountSessionPassStates (int* failCount, int* passCount)
{
//------------------------------------------------------------------------------
// Scans the dut records of the session and counts the passes.  Total record - passes = fails.
//------------------------------------------------------------------------------
    *passCount = 0;
    *failCount = 0;
    int totalCount = 0;
    int testTotalCount, testPassCount, testFailCount, testSkipCount, testRunCount;

    POSITION pos = m_dutRecords.GetHeadPosition();
    while (pos)
    {
        StiDutRecord& dutRecord = m_dutRecords.GetNext(pos);
        if (dutRecord.GetHeaderKey() == GetCurrentDutHeader().GetDutRecordKey())
        {
            testTotalCount = dutRecord.CountDutPassStates(&testFailCount, &testPassCount, &testSkipCount, &testRunCount);
            if (testTotalCount == testPassCount)
                (*passCount)++;
            else
                (*failCount)++;
            totalCount++;
        }
    }
    return totalCount;
}

int StiDataLogList::CountSessionDuts ()
{
//------------------------------------------------------------------------------
// Scans the dut records of the session and counts.
//------------------------------------------------------------------------------
    int totalCount = 0;
    POSITION pos = m_dutRecords.GetHeadPosition();
    while (pos)
    {
        StiDutRecord& dutRecord = m_dutRecords.GetNext(pos);
        if (dutRecord.GetHeaderKey() == GetCurrentDutHeader().GetDutRecordKey())
            totalCount++;
    }
    return totalCount;
}

int StiDataLogList::CreateNewDut (int dutNumber, SITES site, int numberOfBins)
{
    StiDutRecord newDut;
    newDut.SetNumberOfBins(numberOfBins);
    newDut.SetNumber(dutNumber);
    newDut.SetSiteNumber(site);
    newDut.SetHeaderKey(GetCurrentDutHeader().GetDutRecordKey());
    newDut.SetLimitList(GetCurrentDutHeader().GetLimitList());
    AddDutRecord (newDut, site);
    return m_dutRecords.GetCount();
}

StiDutRecord& StiDataLogList::GetCurrentDut (SITES site)
{
    if (m_currentDut[site])
        return GetDutRecord(m_currentDut[site]);

    CString message = StiGDataCore::LoadCString(IDS_DL_ERRORS);
    MakeTraceMessage(message);
    return m_badDut;
}

StiDutListHeader& StiDataLogList::GetCurrentDutHeader ()
{
    if (m_currentDutHeader)
        return GetDutHeader(m_currentDutHeader);

    CString message = StiGDataCore::LoadCString(IDS_DL_ERRORS);
    MakeTraceMessage(message);
//    ASSERT (FALSE);
    return m_badHeader;
}

const CString& StiDataLogList::GetLotNumber()
{
    return GetCurrentDutHeader().GetLotNumber();
}

const StiBinSetup& StiDataLogList::GetBinSetup()
{
    return GetCurrentDutHeader().GetBinSetup();
}

const StiDutSumations& StiDataLogList::GetSumations()
{
    return GetCurrentDutHeader().GetSumations();
}

BOOL StiDataLogList::IsNextDut (UINT number, SITES site)
{
    POSITION pos = FindDut(number);
    if (pos)
    {
        UINT headerKey = m_dutRecords.GetAt(pos).GetHeaderKey();
        m_dutRecords.GetNext(pos);
        while (pos)
        {
            StiDutRecord& dutRecord = m_dutRecords.GetNext(pos);
            if (dutRecord.GetHeaderKey() == headerKey)
                if (site == ALL_SITES || dutRecord.GetSiteNumber() == site)
                    return TRUE;
        }
    }
    return FALSE;
}

BOOL StiDataLogList::IsPrevDut (UINT number, SITES site)
{
    POSITION pos = FindDut(number);
    if (pos)
    {
        UINT headerKey = m_dutRecords.GetAt(pos).GetHeaderKey();
        m_dutRecords.GetPrev(pos);
        while (pos)
        {
            StiDutRecord& dutRecord = m_dutRecords.GetPrev(pos);
            if (dutRecord.GetHeaderKey() == headerKey)
                if (site == ALL_SITES || dutRecord.GetSiteNumber() == site)
                    return TRUE;
        }
    }
    return FALSE;
}

UINT StiDataLogList::GetNextDutNumber (UINT number, SITES site)
{
    POSITION pos = FindDut(number);
    if (pos)
    {
        UINT headerKey = m_dutRecords.GetAt(pos).GetHeaderKey();
        m_dutRecords.GetNext(pos);
        while (pos)
        {
            StiDutRecord& dutRecord = m_dutRecords.GetNext(pos);
            if (dutRecord.GetHeaderKey() == headerKey)
                if (site == ALL_SITES || dutRecord.GetSiteNumber() == site)
                    return dutRecord.GetNumber();
        }
    }
    return 0;
}

UINT StiDataLogList::GetPrevDutNumber (UINT number, SITES site)
{
    POSITION pos = FindDut(number);
    if (pos)
    {
        UINT headerKey = m_dutRecords.GetAt(pos).GetHeaderKey();
        m_dutRecords.GetPrev(pos);
        while (pos)
        {
            StiDutRecord& dutRecord = m_dutRecords.GetPrev(pos);
            if (dutRecord.GetHeaderKey() == headerKey)
                if (site == ALL_SITES || dutRecord.GetSiteNumber() == site)
                    return dutRecord.GetNumber();
        }
    }
    return 0;
}

BOOL StiDataLogList::IsNextSession (UINT key)
{
    POSITION pos = FindDutHeader(key);
    if (pos)
    {
        m_dutListHeaders.GetNext(pos);
        if (pos)
            return TRUE;
    }
    return FALSE;
}

BOOL StiDataLogList::IsPrevSession (UINT key)
{
    POSITION pos = FindDutHeader(key);
    if (pos)
    {
        m_dutListHeaders.GetPrev(pos);
        if (pos)
            return TRUE;
    }
    return FALSE;
}

UINT StiDataLogList::GetNextSessionKey (UINT key)
{
    POSITION pos = FindDutHeader(key);
    if (pos)
    {
        m_dutListHeaders.GetNext(pos);
        if (pos)
            return m_dutListHeaders.GetAt(pos).GetDutRecordKey();
    }
    return 0;
}

UINT StiDataLogList::GetPrevSessionKey (UINT key)
{
    POSITION pos = FindDutHeader(key);
    if (pos)
    {
        m_dutListHeaders.GetPrev(pos);
        if (pos)
            return m_dutListHeaders.GetAt(pos).GetDutRecordKey();
    }
    return 0;
}

POSITION StiDataLogList::FindDut (UINT number)
{
    POSITION pos = m_dutRecords.GetHeadPosition();
    while (pos)
    {
        if (m_dutRecords.GetAt(pos).GetNumber() == number)
            return pos;
        m_dutRecords.GetNext(pos);
    }
    return pos;
}

StiDutRecord& StiDataLogList::GetNextDut (POSITION& pos, UINT number)
{
    while (pos)
    {
        StiDutRecord& dut = m_dutRecords.GetNext(pos);
        if (dut.GetNumber() == number)
            return dut;
    }
    return m_badDut;    
}

StiDutRecord& StiDataLogList::GetDutRecord  (int index)
{
    if (index >= m_dutRecords.GetCount())
    {
        CString message;
        message.Format(StiGDataCore::LoadCString(IDS_DL_ERROR3), index, m_dutRecords.GetCount());
        MakeTraceMessage(message);
        return m_badDut;    
    }
    return m_dutRecords.GetAt(m_dutRecords.FindIndex (index));
}

int  StiDataLogList::GetNumberOfTestRecords(void)
{   // Add up test records for all sites.
    int totalTestRecords = 0;
    for (int i = 0 ; i < MAX_TEST_SITES ; i++)
    {
        POSITION pos = GetCurrentDutPos(SITES(i));
        if (pos)
            totalTestRecords += GetDutRecord(pos).GetNumberOfTestRecords();
    }
    return totalTestRecords;
}

int  StiDataLogList::GetMemSize(void)
{
//------------------------------------------------------------------------------
// Scans the dut records of the list and adds up the total memory size.
// The memory size reflects what would be used in a serialized object.
//------------------------------------------------------------------------------
    int memSize = 0;
    POSITION pos = m_dutRecords.GetHeadPosition();
    while (pos)
    {
        StiDutRecord& dut = m_dutRecords.GetNext(pos);
        memSize += sizeof(dut);
        memSize += dut.GetMemSize();
    }
    return memSize;
}

void StiDataLogList::Empty (void)
{
    m_dutRecords.RemoveAll();
    for (int i = 0 ; i < MAX_TEST_SITES ; i++)
        SetCurrentDutPos (NULL, SITES(i));
    if (GetNumberOfDutHeaders())
        GetCurrentDutHeader().Empty();
}

void StiDataLogList::EmptyHeaders (void)
{
    m_dutListHeaders.RemoveAll();
    SetCurrentHeaderPos(NULL);
}

void StiDataLogList::CopyStuff (StiDataLogList& source, int numberOfSites)
{
    for (int i = 0 ; i < numberOfSites ; i++)
    {
        StiDutRecord& dutSite = GetCurrentDut((SITES) i);
        StiDutRecord& sourceDutSite = source.GetCurrentDut((SITES) i);
        dutSite.CopyStuff(sourceDutSite);
    }
}

void StiDataLogList::EmptyTestRecords (void)
{
    for (int i = 0 ; i < MAX_TEST_SITES ; i++)
        if (GetCurrentDutPos((SITES) i))
            GetCurrentDut((SITES) i).Empty();
    GetCurrentDutHeader().Empty();
}

void StiDataLogList::SetCurrentDut (int index, SITES site)
{
    SetCurrentDutPos (NULL, site);    
    if (index < m_dutRecords.GetCount())
        SetCurrentDutPos (m_dutRecords.FindIndex (index), site);
}

void StiDataLogList::SetCurrentDutHeader (int index)
{
    SetCurrentHeaderPos (NULL);
    if (index < m_dutListHeaders.GetCount())
        SetCurrentHeaderPos (m_dutListHeaders.FindIndex(index));
}

StiDataLogList::StiDataLogList ()
{
    m_messageList = NULL;
    for (int i = 0 ; i < MAX_TEST_SITES ; i++)
        SetCurrentDutPos (NULL, (SITES)i);
    SetCurrentHeaderPos(NULL);
    SetTransportMode (DLOG_MODE_QUEUED);
    SetTransportFilter(0);
    m_notifyCallBack  = NULL;
    m_suspendCallBack = NULL;
}

StiDataLogList::StiDataLogList (const StiDataLogList& source)
{
    *this = source;
}

StiDataLogList& StiDataLogList::operator = (const StiDataLogList& source)
{
    SetMessageList(source.m_messageList);
    SetTransportMode (source.GetTransportMode());
    SetTransportFilter (source.GetTransportFilter());
    m_notifyCallBack  = source.m_notifyCallBack;
    m_suspendCallBack = source.m_suspendCallBack;
    m_dutRecords.RemoveAll();
    POSITION position;
    position = source.m_dutRecords.GetHeadPosition();
    while (position)
        m_dutRecords.AddTail(StiDutRecord(source.m_dutRecords.GetNext(position)));
    return *this;
}

StiDataLogList::~StiDataLogList ()
{
}

STI_DLOG_FORMAT StiDataLogList::DetectDlogFormat(CFile& logFile)
{
    int version = 0;
    STI_DLOG_FORMAT dlogFormat = FORMAT_FULL_RECORD;
    logFile.Read(&version, 4);
    if (version == LIMIT_LIST_KEY)
        dlogFormat = FORMAT_LIMIT_LIST;
    else if (version == STDF_KEY || version == STDF_KEY2)
        dlogFormat = FORMAT_STDF;
    logFile.SeekToBegin();
    return dlogFormat;
}

void StiDataLogList::SerializeTextOut(CStdioFile& outFile)
{
    POSITION position = m_dutRecords.GetHeadPosition();
    while (position)
        m_dutRecords.GetNext(position).SerializeTextOut(outFile);
}

void StiDataLogList::SerializeExcelOut(CExcel * excel)
{
    POSITION position = m_dutRecords.GetHeadPosition();

	int line = 5;

    while (position)
        m_dutRecords.GetNext(position).SerializeExcelOut(excel, &line);
}

void StiDataLogList::SerializeExcelHeader(CExcel * excel)
{
    POSITION position = m_dutRecords.GetHeadPosition();
    m_dutRecords.GetNext(position).SerializeExcelHeader(excel);
}

//IMPLEMENT_SERIAL (StiDataLogList, CObject, 0x0001)
void StiDataLogList::Serialize(CArchive& ar)
{
    ASSERT(FALSE);
    SerializeComm(ar);
}

void StiDataLogList::SerializeComm(CArchive& ar)
{   // Used to communicate between the test exec and datalog containers.
	CObject::Serialize(ar);
	if (ar.IsStoring())
	{
		ar << DATACORE_VERSION + DATALOGENTRY_OBJECT_VERSION;
        ar << GetTransportMode  ();
        ar << GetTransportFilter();
	}
	else
	{
        int version;
        ar >> version;
        if ((version & 0xFFFF0000) > DATACORE_VERSION || (version & 0x0000FFFF) > DATALOGENTRY_OBJECT_VERSION)
            StiGDataCore::MakeFileError ("Dut Record List", DATACORE_VERSION + DATALOGENTRY_OBJECT_VERSION, version); 
        ar >> (int&) m_transportMode;
        if ((version & 0x0000FFFF) > 2)
            ar >>  m_transportFilter;
	}
    g_limitList = GetCurrentDutHeader().GetLimitList();
    m_dutRecords.Serialize(ar);
}

template <> void AFXAPI SerializeElements <StiDutRecord> ( CArchive& ar, StiDutRecord* pDutRecords, int nCount )
{
    for ( int i = 0; i < nCount; i++, pDutRecords++ )
        pDutRecords->SerializeComm( ar );
}

BOOL StiDataLogList::OpenDataLogNew(CFile& logFile) 
{
//------------------------------------------------------------------------------
// Reload the control with the contents of file.
//------------------------------------------------------------------------------
	    CArchive ar(&logFile, CArchive::load);
        StiDutListHeader header;
        header.SerializeHeader (ar);
        AddDutHeader(header);
        StiDutListHeader& dutHeader = GetCurrentDutHeader();
        BOOL loading = TRUE;
        do
        {
            StiDutRecord dutRecord;
            TRY
            {
                dutRecord.SetLimitList(dutHeader.GetLimitList());
                if (dutHeader.GetLeanLimitList())
                    dutRecord.SerializeLean (ar);
                else
                    dutRecord.SerializeFat (ar);
                dutRecord.SetHeaderKey(dutHeader.GetDutRecordKey());
                AddDutRecord(dutRecord, dutRecord.GetSiteNumber());
                dutHeader.ModSumations().SumUp(dutHeader.GetBinSetup(), dutRecord);
            }
		    CATCH (CArchiveException, x)
		    {
			    loading = FALSE;
		    }
    		END_CATCH
        } while (loading);
        ar.Close();
	return TRUE;
}

BOOL StiDataLogList::OpenDataLogOld(CFile& logFile) 
{
//------------------------------------------------------------------------------
// Reload the control with the contents of old format file, pre release 3.11.
//------------------------------------------------------------------------------
	    CArchive ar(&logFile, CArchive::load);
        StiDutListHeader header;
        header.SerializeHeaderOldFormat (ar);
        AddDutHeader(header);
        StiDutListHeader& dutHeader = GetCurrentDutHeader();
        BOOL loading = TRUE;
        do
        {
            StiDutRecord dutRecord;
            TRY
            {
                dutRecord.SetLimitList(dutHeader.GetLimitList());
                dutRecord.SerializeOld (ar);
                dutRecord.SetHeaderKey(dutHeader.GetDutRecordKey());
                AddDutRecord(dutRecord, dutRecord.GetSiteNumber());
                dutHeader.ModSumations().SumUp(dutHeader.GetBinSetup(), dutRecord);
            }
		    CATCH (CArchiveException, x)
		    {
			    loading = FALSE;
		    }
    		END_CATCH
        } while (loading);
        ar.Close();
	return TRUE;
}

BOOL StiDataLogList::OpenDataLogStdf (CFile& logFile)
{
	CArchive ar(&logFile, CArchive::load);
    StiStdf stdf(*this);
    stdf.Serialize(ar);
    ar.Close();
    return TRUE;
}

BOOL StiDataLogList::OpenDataLog(LPCTSTR fileName)
{
    if (GetFileAttributes(fileName) != 0xFFFFFFFF)
    {
       	CFile logFile(fileName, CFile::modeRead | CFile::typeBinary);
        STI_DLOG_FORMAT format = DetectDlogFormat(logFile);
	    CArchive ar(&logFile, CArchive::load);
        if (format == FORMAT_LIMIT_LIST)
            OpenDataLogNew(logFile);
        else if (format == FORMAT_STDF)
            OpenDataLogStdf(logFile);
        else if (format == FORMAT_FULL_RECORD)
            OpenDataLogOld(logFile);
    }
    return TRUE;
}

BOOL StiDataLogList::SaveDataLogOld(CFile& logFile, StiDutListHeader& header) 
{
//------------------------------------------------------------------------------
// Saves the datalog data to a file in the same format as AppendToFile, only more
// efficiently.
// Look at file with the DLogViewer.
//------------------------------------------------------------------------------
    CArchive ar(&logFile, CArchive::store);
    header.SerializeHeaderOldFormat(ar);
    POSITION dutPos = GetDutHeadPos();
    while (dutPos)
    {
        StiDutRecord& dutRecord = GetNextDut(dutPos);
        if (dutRecord.GetHeaderKey() == header.GetDutRecordKey())
            dutRecord.SerializeOld(ar);
    }
    ar.Close();
	return TRUE;
}

BOOL StiDataLogList::SaveDataLogNew(CFile& logFile, StiDutListHeader& header) 
{
//------------------------------------------------------------------------------
// Saves the datalog data to a file in the same format as AppendToFile, only more
// efficiently.
// Look at file with the DLogViewer.
//------------------------------------------------------------------------------
    CArchive ar(&logFile, CArchive::store);
    header.SerializeHeader(ar);
    POSITION dutPos = GetDutHeadPos();
    while (dutPos)
    {
        StiDutRecord& dutRecord = GetNextDut(dutPos);
        if (dutRecord.GetHeaderKey() == header.GetDutRecordKey())
        {
            if (header.GetLeanLimitList())
                dutRecord.SerializeLean(ar);
            else
                dutRecord.SerializeFat(ar);
        }
    }
    ar.Close();
	return TRUE;
}

BOOL StiDataLogList::SaveDataLogStdf(CFile& logFile, StiDutListHeader& header) 
{
//------------------------------------------------------------------------------
// Saves the datalog data to a STDF file.
//------------------------------------------------------------------------------
    CArchive ar(&logFile, CArchive::store);
    StiStdf stdf(*this);
    stdf.Serialize(ar);
    ar.Close();
	return TRUE;
}

BOOL StiDataLogList::SaveDataLog(LPCTSTR fileName, STI_DLOG_FORMAT dlogFormat)
{   // Single Session
    CFile logFile(fileName, 
		CFile::modeWrite | CFile::modeCreate | CFile::typeBinary);
    if (dlogFormat == FORMAT_LIMIT_LIST)
        SaveDataLogNew (logFile, GetCurrentDutHeader());
    else if (dlogFormat == FORMAT_STDF)
        SaveDataLogStdf (logFile, GetCurrentDutHeader());
    else if (dlogFormat == FORMAT_FULL_RECORD)
        SaveDataLogOld (logFile, GetCurrentDutHeader());
    return TRUE;
}

BOOL StiDataLogList::AppendDataLogOld(CFile& logFile) 
{
//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
    CArchive ar(&logFile, CArchive::store);
    POSITION dutPos = GetDutHeadPos();
    while (dutPos)
    {
        StiDutRecord& dutRecord = GetNextDut(dutPos);
        dutRecord.SerializeOld(ar);
    }
    ar.Close();
	return TRUE;
}

BOOL StiDataLogList::AppendDataLogNew(CFile& logFile) 
{
//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
    CArchive ar(&logFile, CArchive::store);
    POSITION dutPos = GetDutHeadPos();
    while (dutPos)
    {
        StiDutRecord& dutRecord = GetNextDut(dutPos);
        if (GetCurrentDutHeader().GetLeanLimitList())
            dutRecord.SerializeLean(ar);
        else
            dutRecord.SerializeFat(ar);
    }
    ar.Close();
	return TRUE;
}

BOOL StiDataLogList::AppendDataLogStdf(CFile& logFile) 
{
//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
    CArchive ar(&logFile, CArchive::store);
    StiStdf stdf(*this);
//    stdf.Serialize(ar);
    ar.Close();
	return TRUE;
}
BOOL StiDataLogList::AppendDataLog(LPCTSTR fileName, STI_DLOG_FORMAT dlogFormat)
{   // Single Session
    CFile logFile(fileName, 
        CFile::modeWrite | CFile::modeNoTruncate | CFile::typeBinary);
    logFile.SeekToEnd();
    if (dlogFormat == FORMAT_LIMIT_LIST)
        AppendDataLogNew (logFile);
    else if (dlogFormat == FORMAT_STDF)
        AppendDataLogStdf (logFile);
    else if (dlogFormat == FORMAT_FULL_RECORD)
        AppendDataLogOld (logFile);
    return TRUE;
}

BOOL StiDataLogList::SaveDataLog(LPCTSTR fileName, StiDutListHeader& header, STI_DLOG_FORMAT dlogFormat)
{   // Multi Session
    CFile logFile(fileName, 
		CFile::modeWrite | CFile::modeCreate | CFile::typeBinary);
    if (dlogFormat == FORMAT_LIMIT_LIST)
        SaveDataLogNew (logFile, header);
    else if (dlogFormat == FORMAT_STDF)
        SaveDataLogStdf (logFile, header);
    else if (dlogFormat == FORMAT_FULL_RECORD)
        SaveDataLogOld (logFile, header);
    return TRUE;
}




