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

#include "StdAfx.h"
#include "DataCore.h"
#include "DeviceTestObject.h"
#include "StiException.h"
#include "Registry.h"

using std::string;

#define DEVICE_TEST_OBJECT_VERSION 6
// Revision history.
// 1 = original.
// 2 = added Mode Variables.
// 3 = added DD Channel Maps.
// 4 = added Global Parameters.
// 5 = added Dpc Unit Assignments.
// 6 = added condition string.
#define TEST_PROPERTIES_VERSION 4
// Revision history.
// 1 = original.
// 2 = added DLOG filters.
// 3 = added SuspendOnFail and spares.
// 4 = added dlog optimization mode and more spares.

StiTestProperties::StiTestProperties()
{
    m_diagnosticFlags   = 0xFFFFFFFF;
    m_fastBinning       = FALSE;
    m_streamDLogToDisk  = FALSE;
    m_suppressReleaseWarning = FALSE;
    m_measureDLogs      = TRUE;
    m_promptsEnabled    = TRUE;
    m_suspendOnFail     = FALSE;
    m_testFunctionHeaders = TRUE;
    m_initialBinNumber  = 1;
    m_traceMode         = TRACE_MODE_IMMEDIATE;
    m_traceFilter       = MESSAGE_FILTER_ALL;
    m_dlogMode          = DLOG_MODE_QUEUED;
    m_dlogFilter        = 0xFFFFFFFF;
    m_useBinNumberFilter= FALSE;
    m_useDecimationFilter=FALSE;
    m_decimationCount   = 1;
    m_binNumberFilter   = 0;
    m_useLeanDLogData   = FALSE;
}

//IMPLEMENT_SERIAL (StiDeviceTestObject, CObject, 0x0001)
void StiTestProperties::Serialize(CArchive& ar)
{
    short tempUseDecimation;
    short tempUseBinNumber;
    int   spare = 0;
    int version = DATACORE_VERSION + TEST_PROPERTIES_VERSION;
	if (ar.IsStoring())
	{
		ar << DATACORE_VERSION + TEST_PROPERTIES_VERSION;
        ar << GetDiagnosticFlags();
        ar << GetFastBinning();
        ar << GetStreamDLogToDisk();
        ar << GetPromptsEnabled();
        ar << GetInitialBinNumber();
        ar << GetTraceMode();
        ar << GetTraceFilter();
        ar << GetDLogMode ();
        ar << GetMeasureDLogs();
        ar << GetDLogFilter();
        ar << GetTestFunctionHeaders();
        ar << GetSuspendOnFail();
        tempUseBinNumber = GetUseBinNumberFilter();
        tempUseDecimation = GetUseDecimationFilter();
        ar << tempUseBinNumber;
        ar << tempUseDecimation;
        ar << GetBinNumberFilter();
        ar << GetDecimationCount();
        ar << GetUseLeanDLogData();
        ar << GetSuppressReleaseWarning();
        ar << spare;
        ar << spare;
        ar << spare;
	}
	else
	{
        ar >> version;
        if ((version & 0xFFFF0000) > DATACORE_VERSION || (version & 0x0000FFFF) > TEST_PROPERTIES_VERSION)
            StiGDataCore::MakeFileError ("Test Properties", DATACORE_VERSION + TEST_PROPERTIES_VERSION, version); 
        ar >> m_diagnosticFlags;
        ar >> m_fastBinning;
        ar >> m_streamDLogToDisk;
        ar >> m_promptsEnabled;
        ar >> m_initialBinNumber;
        ar >> (int&)m_traceMode;
        ar >> m_traceFilter;
        ar >> (int&)m_dlogMode;
        ar >> m_measureDLogs;
        ar >> m_dlogFilter;
        ar >> m_testFunctionHeaders;
        if ((version & 0x0000FFFF) < 2)
            m_dlogFilter = 0xFFFFFFFF;
        m_suspendOnFail = FALSE;
        if ((version & 0x0000FFFF) > 2)
        {
            ar >> m_suspendOnFail;
            ar >> tempUseBinNumber;
            ar >> tempUseDecimation;
            SetUseBinNumberFilter(tempUseBinNumber);
            SetUseDecimationFilter(tempUseDecimation);
            ar >> m_binNumberFilter;
            ar >> m_decimationCount;
            if (m_decimationCount == 0)
                m_decimationCount = 1;
        }
        if ((version & 0x0000FFFF) > 3)
        {
            ar >> m_useLeanDLogData;
            ar >> m_suppressReleaseWarning;
            ar >> spare;
            ar >> spare;
            ar >> spare;
        }
	}
}

double StiDeviceTestObject::DlogTestTime ()
{
//---------------------------------------------------------------------------
// Measure time from last DlogTestTime call to this one.
// Return time in seconds.
//---------------------------------------------------------------------------
    LARGE_INTEGER timeCount;
    QueryPerformanceCounter(&timeCount);
    ULONGLONG qTimeCount = timeCount.QuadPart;
    LONGLONG duration = qTimeCount - m_dlogPreviousTimeCount;
    m_dlogPreviousTimeCount = qTimeCount;
    double durationTime = (double) duration / (double) m_timeCountFrequency;
    return durationTime;
}

//---------------------------------------------------------------------------
// Test Exec API DLog 
//---------------------------------------------------------------------------
BOOL StiDeviceTestObject::DLogHeader (int testNumber, const char* randomName, const char* comment, SITES site)
{
	// Uses preset pass variable.
    StiLimit limit;
    limit.SetName(randomName);
    limit.SetUnits(U_NULL);
    limit.SetDisplayUnits(U_NULL);
    limit.SetTestNumber(testNumber);
    limit.SetComment(comment);

    StiTestResult testResults;
    StiTestRecord testRecord(limit, testResults);
    if (GetTestProperties().GetMeasureDLogs())
        testRecord.SetTestExecTime(DlogTestTime());
    testRecord.SetMessageList(GetMessageListPtr());
    testRecord.SetNumber(GetNextTestFunctionNumber(limit.GetTestNumber(), site));
    testRecord.SetValue(INVALID_FLOAT);
    testRecord.SetHeader(TRUE);
    testRecord.SetPass(m_passState[0]);
    AddTestRecord (testRecord, site);
    m_passState[0] = TRUE;
    if (GetTestProperties().GetMeasureDLogs())
        DlogTestTime();     // Remove DLog execution time.
    return testRecord.GetPass();
}

void StiDeviceTestObject::DLogEndDut ()
{
	// Identifies when a dut is complete and bining data is valid.
    // Covers active sites.
    StiLimit limit;
    limit.SetUnits(U_NULL);
    limit.SetDisplayUnits(U_NULL);
    limit.SetTestNumber(AUTONUM);

    StiTestResult testResults;
    StiTestRecord testRecord(limit, testResults);
    if (GetTestProperties().GetMeasureDLogs())
        testRecord.SetTestExecTime(DlogTestTime());
    testRecord.SetMessageList(GetMessageListPtr());
    testRecord.SetNumber(GetNextTestFunctionNumber(limit.GetTestNumber(), SITE1));
    testRecord.SetValue(INVALID_FLOAT);
    testRecord.SetEndDut();
    for (int i = 0 ; i < GetNumberOfSites() ; i++)
        AddTestRecord (testRecord, (SITES) i);
    if (GetTestProperties().GetMeasureDLogs())
        DlogTestTime();     // Remove DLog execution time.
}


void StiDeviceTestObject::DLogTestTitle (const char * testName)
{
	char buff[1024];
	snprintf(buff, sizeof(buff), "Test: %s", testName);

	MakeTraceMessage(buff);
}
                                                                                                                                                          
void StiDeviceTestObject::DLogTestTitle (string testName)
{
      DLogTestTitle (testName.c_str());
}
                                                                                                                                                          
void StiDeviceTestObject::DLogTestSubtitle (const char * testName)
{
	char buff[1024];
	snprintf(buff, sizeof(buff), "Subtest: %s", testName);

	MakeTraceMessage(buff);
}

// The unused "verbose" parameter is commented out to prevent compiler warnings
void StiDeviceTestObject::DLogTestMessage(int /*verbose*/, std::string msg)
{
	MakeTraceMessage(msg.c_str());
}


// DLogTestMessage() now takes a format string and "varargs" parameters, like printf.
void StiDeviceTestObject::DLogTestMessage (int /*verbose*/, const char* formatString, ...)
{
    va_list         ap;
	char            buff[1024];

    va_start(ap, formatString);
	vsnprintf(buff, sizeof(buff), formatString, ap);
    va_end(ap);

	MakeTraceMessage(buff);
}

// In Envision:
// DLogInfo() collects a list of strings (one at a time), which will
// be printed after the text "Program Information" in the Dcv Datalog summary.
// A trailing newline "\n" is automatically appended to each string.
//
// In Testscape:
// DLogInfo() prints the string with "Info:" prepended.

void StiDeviceTestObject::DLogInfo (const char* info)
{
	char buff[1024];
	snprintf(buff, sizeof(buff), "Info: %s", info);

	MakeTraceMessage(buff);
}

void StiDeviceTestObject::DLogFailMessage (int /*slot*/, int /*channel*/, int /*testid*/, const char* name, const char * msg)
{
	char buff[1024];
	if (name && name[0] && msg && msg[0])
	{
		snprintf(buff, sizeof(buff), "Fail %s: %s", name, msg);
	}
	else if (name && name[0])
	{
		snprintf(buff, sizeof(buff), "Fail %s", name);
	}
	else if (msg && msg[0])
	{
		snprintf(buff, sizeof(buff), "Fail %s", msg);
	}
	else
	{
		snprintf(buff, sizeof(buff), "Fail");
	}
	MakeTraceMessage(buff);

} // end StiDeviceTestObject::DLogFailMessage()

void StiDeviceTestObject::DLogPassMessage (int /*slot*/, int /*channel*/, int /*testid*/, const char* name, const char * msg) // SPR_164040
{
	char buff[1024];
	if (name && name[0] && msg && msg[0])
	{
		snprintf(buff, sizeof(buff), "Pass %s: %s", name, msg);
	}
	else if (name && name[0])
	{
		snprintf(buff, sizeof(buff), "Pass %s", name);
	}
	else if (msg && msg[0])
	{
		snprintf(buff, sizeof(buff), "Pass %s", msg);
	}
	else
	{
		snprintf(buff, sizeof(buff), "Pass");
	}
	MakeTraceMessage(buff);

} // end StiDeviceTestObject::DLogPassMessage()

void StiDeviceTestObject::DLogSetChansPerSlot (const int /*channels*/)
{
//    DLogOut (msg);
//    DLog(AUTONUM, msg);
}

BOOL StiDeviceTestObject::DLog (int testINumber, const char * testName, const char * comment, int slot, int pin, SITES site)
{
	char buf[256];
	snprintf(buf, sizeof(buf), "Slot %d Pin: %2d %s", slot, pin, comment);

	return DLogHeader(testINumber, testName, buf, site);
}

BOOL StiDeviceTestObject::DLog (int testINumber, const char * testName, double value, STI_UNITS units, const char * comment, int slot, int pin, SITES site)
{
	char buf[256];
	snprintf(buf, sizeof(buf), "Slot %d Pin: %2d %s", slot, pin, comment);

    StiLimit limit;
    limit.SetName(testName);
    limit.SetUnits(units);
    limit.SetDisplayUnits(units);
    limit.SetTestNumber(testINumber);
    limit.SetComment(buf);
    return DLogInternal(limit, value, site, TRUE);
}

BOOL StiDeviceTestObject::DLog (int testINumber, const char * testName, double value, 
			             double min, double max, STI_UNITS units, const char * comment, int slot, int pin, SITES site)
{
	char buf[256];
	snprintf(buf, sizeof(buf), "Slot %d Pin: %2d %s", slot, pin, comment);

    StiLimit limit;
    limit.SetName(testName);
    limit.SetUnits(units);
    limit.SetDisplayUnits(units);
	limit.SetMaximum(max);
	limit.SetMinimum(min);
    limit.SetTestNumber(testINumber);
    limit.SetComment(comment);
    return DLogInternal(limit, value, site, FALSE);
}

void StiDeviceTestObject::DisqualifyLimitBin (const StiLimit& limit)
{
    int disqualifyBin = limit.GetFailBin() - 1;
    if (disqualifyBin > 0)
        DisqualifyBin(disqualifyBin);
}

BOOL StiDeviceTestObject::DLogInternal (const StiLimit& limit, const MultiSite& value, BOOL usePassState)
{   // Multisite loop
    BOOL allPass = TRUE;
    for (int i = 0 ; i < m_numberOfSites ; i++)\
	{
		SITES site = (SITES)i;
        if (m_pinMapList.DoSite(site))
            allPass &= DLogInternal(limit, value.GetDLogValue(site), site, usePassState); 
	}
    return allPass;
}

BOOL StiDeviceTestObject::DLogInternal (const StiLimit& limit, double value, SITES site, BOOL usePassState)
{
    StiTestResult testResults;
    StiLimit newLimit = limit;
    StiTestRecord testRecord(newLimit, testResults);
	
    if (GetTestProperties().GetMeasureDLogs())
        testRecord.SetTestExecTime(DlogTestTime());
    testRecord.SetMessageList(GetMessageListPtr());
    testRecord.SetNumber(GetNextTestNumber(newLimit.GetTestNumber(), site));
    testRecord.SetValue(value);
    if (usePassState)
        testRecord.SetPass(m_passState[site]);
    else
        testRecord.CheckLimit();
    DisqualifyPresetBin(testRecord.GetPass(), site);
    AddTestRecord (testRecord, site);
    m_passState[site] = TRUE;
    if (GetTestProperties().GetMeasureDLogs())
        DlogTestTime();     // Remove DLog execution time.
    if (! testRecord.GetPass() && m_testProperties.GetFastBinning())
    {
        m_pinMapList.SetSiteInActive(site);
        if (! m_pinMapList.AnySiteStillActive())
        {
            StiException x;
            throw x;
        }
    }
    return testRecord.GetPass();
}

void StiDeviceTestObject::SetFailed (SITES site)
{
    m_passState[site] = FALSE;  
}

void StiDeviceTestObject::DLogFlush ()
{
//---------------------------------------------------------------------------
// Send whatever the DLog list has over to the GUI.
//---------------------------------------------------------------------------
    if (m_dataLogList)
        if (m_dataLogList->GetNotifyCallBack() != NULL)
            (*m_dataLogList->GetNotifyCallBack()) ();
}

void StiDeviceTestObject::MultiSiteFunction(MULTI_SERIAL_FUNCTION serialFunction, const char* name)
{
//---------------------------------------------------------------------------
// Calls user defined function for each site.
//---------------------------------------------------------------------------
    MULTISITE_LOOP((*serialFunction) (site, pinMap.GetAddress(site), pinMap.GetPin(site)));
}

//---------------------------------------------------------------------------
// Test Exec API Diagnostic 
//---------------------------------------------------------------------------
double StiDeviceTestObject::GetXTime (UINT timer)
{
//---------------------------------------------------------------------------
// Measure time from last GetXTime call to this one.
// Return time in seconds.
//---------------------------------------------------------------------------
    double durationTime = 0.0;
    if (timer < XTIMERS)
    {
        LARGE_INTEGER timeCount;
        QueryPerformanceCounter(&timeCount);
        ULONGLONG qTimeCount = timeCount.QuadPart;
        LONGLONG duration = qTimeCount - m_previousTimeCount[timer];
        m_previousTimeCount[timer] = qTimeCount;
        durationTime = (double) duration / (double) m_timeCountFrequency;
    }
    return durationTime;
}
static char QBbuffer[1024];

const char * StiDeviceTestObject::QuestionBox     (const char * message)
{
	sprintf(QBbuffer,"0");
	return QBbuffer;
}

int  StiDeviceTestObject::PromptBox (const CString& message, UINT style)
{
    int returnCode = PBR_YES;
    if (style == PB_OK || style == PB_OKCANCEL)
        returnCode = PBR_OK;
    if (m_promptsEnabled)
    {   // Send DLog.
        DLogFlush();
        CString title = StiGDataCore::LoadCString(IDS_TESTPROMPT_TITLE);
        returnCode = MessageBox (NULL, message, title, style + MB_ICONQUESTION + MB_DEFBUTTON1 + MB_SYSTEMMODAL);
    }
    return returnCode;
}

void StiDeviceTestObject::EnableTestPrompts (BOOL in)
{
    m_promptsEnabled = in;
}
 
BOOL StiDeviceTestObject::TestPromptsEnabled ()
{
    return m_promptsEnabled;
}
 
void StiDeviceTestObject::TraceMode (TRACE_MODE mode, UINT transportFilter)
{
    if (m_messageList)
    {
        m_messageList->SetTransportMode(mode);
        m_messageList->SetTransportFilter(transportFilter);
    }
}

void StiDeviceTestObject::DLogMode (DLOG_MODE mode, UINT transportFilter)
{
    if (m_dataLogList)
    {
        m_dataLogList->SetTransportMode(mode);
        m_dataLogList->SetTransportFilter(transportFilter);
    }
}

BOOL StiDeviceTestObject::IsEmulating ()
{
    return m_isEmulating;
}

BOOL StiDeviceTestObject::IsHandlerRunning ()
{
    return m_isHandlerRunning;
}

//---------------------------------------------------------------------------
// Test Exec API Binning
//---------------------------------------------------------------------------
int  StiDeviceTestObject::ActiveBins ()
{
    return GetBinSetup().GetActiveBins();
}

int  StiDeviceTestObject::GetBin (SITES site)
{
    return GetDataLog().GetCurrentDut(site).GetBin() + 1; 
}

void StiDeviceTestObject::SetBin (int bin, SITES site) 
{
    if (site == ALL_SITES)
    {
        for (int i = 0 ; i < m_numberOfSites ; i++)
            GetDataLog().GetCurrentDut((SITES)i).SetBin(bin - 1);
    }
    else
	{
	   GetDataLog().GetCurrentDut(site).SetBin(bin - 1);
	}
}

void StiDeviceTestObject::DisqualifyBin (int in)
{
    m_presetBin = in;
}

void StiDeviceTestObject::DisqualifyPresetBin (BOOL pass, SITES site) 
{
    if (! pass && m_presetBin >= 0)
        GetDataLog().GetCurrentDut(site).DisqualifyBin (m_presetBin - 1);
}

//---------------------------------------------------------------------------
// Test Exec API Mode Variables
//---------------------------------------------------------------------------

BOOL StiDeviceTestObject::ModeVarExists(const char* name)
{
    return m_modeVariableList.ParameterExists(name);
}

int StiDeviceTestObject::GetModeVar(const char* name)
{
    const StiParameter& modeVar = m_modeVariableList.GetParameter(name);
    return modeVar.GetIntValue();
}

double StiDeviceTestObject::GetModeVarFloat(const char* name)
{
    const StiParameter& modeVar = m_modeVariableList.GetParameter(name);
    return modeVar.GetFloatValue();
}

const char* StiDeviceTestObject::GetModeVarString(const char* name)
{
    const StiParameter& modeVar = m_modeVariableList.GetParameter(name);
    return modeVar.GetStringValue();
}

//---------------------------------------------------------------------------
// Test Exec API Test Sequence
//---------------------------------------------------------------------------

int StiDeviceTestObject::TestFunctionIndex(const char* name)
{
    return m_sequence.TestFunctionIndex(name);
}

BOOL StiDeviceTestObject::TestFunctionExists(const char* name)
{
    return m_sequence.TestFunctionExists(name);
}

BOOL StiDeviceTestObject::TestFunctionEnabled(const char* name)
{
    return m_sequence.GetTestFunction(name).GetEnabled();
}

void StiDeviceTestObject::DLogSequenceHeader(const StiTestFunction& testFunction, const char* forceFail)
//---------------------------------------------------------------------------
// Automatically DLog test function headers.
//---------------------------------------------------------------------------
{
    if (GetTestProperties().GetTestFunctionHeaders())
    {
        CString comment;
        for (int i = 0 ; i < m_numberOfSites ; i++)\
	    {
    		SITES site = (SITES)i;
            comment = testFunction.GetDescription();
            if (! testFunction.GetEnabled())
                SetFailed();
            else if (forceFail)
            {
                SetFailed();
                comment = forceFail;
            }
            else if (! m_pinMapList.IsSiteActive(site))
            {
                SetFailed();
                comment = "Cancelled by fast binning";
            }
            else if (! m_pinMapList.IsSiteAvailable(site))
            {
                SetFailed();
                comment = "Site unavailable";
            }
            DLogHeader(AUTONUM, testFunction.GetName(), comment, site);
        }
    }
}

//---------------------------------------------------------------------------
// Test Exec API Parameters
//---------------------------------------------------------------------------
BOOL StiDeviceTestObject::GlobalParameterExists(const char* name)
{
    return m_globalParameters.ParameterExists(name);
}

int StiDeviceTestObject::GetGlobalParameter(const char* name)
{
    const StiParameter& parm = m_globalParameters.GetParameter(name);
    return parm.GetIntValue();
}

double StiDeviceTestObject::GetGlobalParameterFloat(const char* name)
{
    const StiParameter& parm = m_globalParameters.GetParameter(name);
    return parm.GetFloatValue();
}

const char* StiDeviceTestObject::GetGlobalParameterString(const char* name)
{
    const StiParameter& parm = m_globalParameters.GetParameter(name);
    return parm.GetStringValue();
}

BOOL StiDeviceTestObject::ParameterExists(const char* name)
{
    BOOL exists = FALSE;
    if (m_currentTest)
        exists = m_sequence.GetTestFunction(m_currentTest).ParameterExists(name);
    return exists;
}

int StiDeviceTestObject::GetParameter(const char* name)
{
    int value = 0;
    if (m_currentTest)
    {
        const StiParameter& parm = m_sequence.GetTestFunction(m_currentTest).GetParameter(name);
        value = parm.GetIntValue();
    }
    return value;
}

double StiDeviceTestObject::GetParameterFloat(const char* name)
{
    double value = INVALID_FLOAT;
    if (m_currentTest)
    {
        const StiParameter& parm = m_sequence.GetTestFunction(m_currentTest).GetParameter(name);
        value = parm.GetFloatValue();
    }
    return value;
}

const char* StiDeviceTestObject::GetParameterString(const char* name)
{
    if (m_currentTest)
    {
        const StiParameter& parm = m_sequence.GetTestFunction(m_currentTest).GetParameter(name);
        return parm.GetStringValue();
    }
    return "";
}

BOOL StiDeviceTestObject::UserParameterExists(const char* name)
{
    return m_userParameters.ParameterExists(name);
}

int StiDeviceTestObject::GetUserParameter(const char* name)
{
    const StiParameter& parm = m_userParameters.GetParameter(name);
    return parm.GetIntValue();
}

double StiDeviceTestObject::GetUserParameterFloat(const char* name)
{
    const StiParameter& parm = m_userParameters.GetParameter(name);
    return parm.GetFloatValue();
}

const char* StiDeviceTestObject::GetUserParameterString(const char* name)
{
    const StiParameter& parm = m_userParameters.GetParameter(name);
    return parm.GetStringValue();
}

void StiDeviceTestObject::SetUserParameter(const char* name, int value)
{
    StiParameter newParm;
    newParm.SetName(name);
    newParm.SetIntValue(value);
    newParm.SetType(PARMTYPE_INT);
    m_userParameters.AddParameter(newParm);
}

void StiDeviceTestObject::SetUserParameter(const char* name, double value)
{
    StiParameter newParm;
    newParm.SetName(name);
    newParm.SetFloatValue(value);
    newParm.SetType(PARMTYPE_FLOAT);
    m_userParameters.AddParameter(newParm);
}

void StiDeviceTestObject::SetUserParameter(const char* name, const char* value)
{
    StiParameter newParm;
    newParm.SetName(name);
    newParm.SetStringValue(value);
    newParm.SetType(PARMTYPE_STRING);
    m_userParameters.AddParameter(newParm);
}

//---------------------------------------------------------------------------
// Test Exec API Data access
//---------------------------------------------------------------------------
int StiDeviceTestObject::GetNextTestFunctionNumber(int testFunctionNumber, SITES site)
{
    if (testFunctionNumber == AUTONUM)
    {
        m_testNumber[site] += 1 << TEST_FUNC_BIT;
        m_testNumber[site] &= TEST_FUNC_MASK; 
    }
    else
    {
        testFunctionNumber = testFunctionNumber << TEST_FUNC_BIT;
        m_testNumber[site] = (m_testNumber[site] & TEST_NUMBER_MASK) + testFunctionNumber;
    }
    return m_testNumber[site];
}

int StiDeviceTestObject::GetNextTestNumber(int testNumber, SITES site)
{
    if (testNumber == AUTONUM)
        m_testNumber[site]++;
    else
        m_testNumber[site] = (m_testNumber[site] & TEST_FUNC_MASK) + testNumber;
    return m_testNumber[site];
}

char* StiDeviceTestObject::GetFilePath (const char* fileName, char* buffer)
{   // Must be setup by user.
    return strcpy(buffer, m_testProgramPath + fileName);
}

char* StiDeviceTestObject::GetSysPath  (const char* fileName, char* buffer)
{   // Must be setup by user.
	return strcpy(buffer, m_systemPath + fileName);
}

const char* StiDeviceTestObject::GetCondition () const
{   // Must be setup by user.
	return m_condition;
}

StiLimit& StiDeviceTestObject::GetLimit (const char* name) 
{
    return m_sequence.GetTestFunction(m_currentTest).GetLimit(name);
}

StiLimit& StiDeviceTestObject::GetLimit (int index) 
{
    return m_sequence.GetTestFunction(m_currentTest).GetLimit(index);
}

StiPinMap& StiDeviceTestObject::GetPinMap (const char* name) 
{
    return m_pinMapList.GetPinMap(name);
}

StiPinMap& StiDeviceTestObject::GetPinMap (int index) 
{
    return m_pinMapList.GetPinMap(index);
}

// Calibration support.
void StiDeviceTestObject::UpdateCalibration (UINT slot) 
{
    if (m_configSaveCallBack != NULL)
        (*m_configSaveCallBack) (slot);
}
// End API

void StiDeviceTestObject::SetDataLogList(StiDataLogList* dataLogList)
{
    m_dataLogList = dataLogList;
    if (m_dataLogList)
        m_dataLogList->SetMessageList (m_messageList);
}

void StiDeviceTestObject::SetMessageList(StiMessageList* messageList)
{
    m_messageList = messageList;
    m_globalParameters.SetMessageList   (m_messageList);
    m_pinMapList.SetMessageList         (m_messageList);
    m_modeVariableList.SetMessageList   (m_messageList);
    m_sequence.SetMessageList           (m_messageList);
    if (m_dataLogList)
        m_dataLogList->SetMessageList   (m_messageList);
}

void StiDeviceTestObject::MakeTraceMessage(const CString& messageText)
{
    if (m_messageList)
    {
        StiTraceMessage message;
        message.SetMessage(messageText);
        message.SetModule("Data Core");
        message.SetObjectId("Device Object");
        message.SetType(MESSAGE_TYPE_ERROR);
        m_messageList->AddMessage(message);
    }
}

void StiDeviceTestObject::SetCurrentTest (POSITION pos)
{
    m_currentTest = pos;
    m_limitSequence = 0;
}

int  StiDeviceTestObject::CreateNewDut (int dutNumber, int numberOfSites) 
{
    int dutsCreated = 0;
    if (dutNumber == AUTONUM)
        m_dutNumber++;
    else
        m_dutNumber = dutNumber;
    DlogTestTime(); // Initailize so first DLog works.
    for (int i = 0 ; i < numberOfSites ; i++)
    {
        m_testNumber[i] = 0;
        if (m_dataLogList)
            dutsCreated += m_dataLogList->CreateNewDut(m_dutNumber + i, SITES(i), m_binSetup.GetActiveBins());
    }
    return dutsCreated;
}

void StiDeviceTestObject::Initialize ()
{
    m_dutNumber = 0;
    for (int i = 0 ; i < MAX_TEST_SITES ; i++)
    {
        m_testNumber[i] = 0;
        m_passState [i] = TRUE;
    }
    m_presetBin = -1;
}

StiDeviceTestObject::StiDeviceTestObject ()
{
    m_dlogDiskStream    = NULL;
    m_dataLogList       = NULL;
    m_messageList       = NULL;
//    m_dataLogList->SetMessageList     (m_messageList);
    m_globalParameters.SetMessageList(m_messageList);
    m_pinMapList.SetMessageList      (m_messageList);
    m_modeVariableList.SetMessageList(m_messageList);
    m_sequence.SetMessageList        (m_messageList);
    m_currentTest       = NULL;
    m_limitSequence     = 0;
    m_numberOfSites     = 1;
    m_promptsEnabled    = FALSE;
    m_isEmulating       = FALSE;
    m_isHandlerRunning  = FALSE;
    m_type = TEST_TYPE_SIMPLE;
    m_lotNumber     = '1';
    m_configSaveCallBack = NULL;
    Initialize();
    LARGE_INTEGER timeFrequency;
    QueryPerformanceFrequency(&timeFrequency);
    m_timeCountFrequency = timeFrequency.QuadPart;
    m_dlogPreviousTimeCount = 0;
    for (int i = 0 ; i < XTIMERS ; i++)
        m_previousTimeCount[i] = 0;
}

StiDeviceTestObject::StiDeviceTestObject (const StiDeviceTestObject& source)
{
    *this = source;
}

StiDeviceTestObject& StiDeviceTestObject::operator = (const StiDeviceTestObject& source)
{
    m_sequence          = source.m_sequence;
    m_binSetup          = source.m_binSetup;
    m_pinMapList        = source.m_pinMapList;
    m_testProperties    = source.m_testProperties;

    m_dlogDiskStream    = source.m_dlogDiskStream;// ???
    m_dataLogList       = source.m_dataLogList;   // ???
    m_messageList       = source.m_messageList;   // ???

    m_dutNumber         = source.m_dutNumber;
    m_lotNumber         = source.m_lotNumber;
    m_numberOfSites     = source.m_numberOfSites;
    for (int i = 0 ; i < MAX_TEST_SITES ; i++)
    {
        m_testNumber[i] = source.m_testNumber[i];
        m_passState [i] = source.m_passState [i];
    }
    m_presetBin         = source.m_presetBin;
    m_promptsEnabled    = source.m_promptsEnabled;
    m_isEmulating       = source.m_isEmulating;
    m_isHandlerRunning  = source.m_isHandlerRunning;
    m_type              = source.m_type;
    m_testDllName       = source.m_testDllName;
    return *this;
}

StiDeviceTestObject::~StiDeviceTestObject ()
{
}

TRACECALLBACK StiDeviceTestObject::GetNotifyCallBack (void) const 
{
    if (m_messageList)
        return m_messageList->GetNotifyCallBack();
    else
        return NULL;
}

void StiDeviceTestObject::SetMessageCallBack (TRACECALLBACK in) 
{
    if (m_messageList)
        m_messageList->SetNotifyCallBack(in);
}

void StiDeviceTestObject::SetDataLogCallBack (DLOGCALLBACK  in) 
{
    if (m_dataLogList)
        m_dataLogList->SetNotifyCallBack(in);
}

void StiDeviceTestObject::AddTestRecord   (StiTestRecord& newTest, SITES site)
{
    if (m_dataLogList)
        m_dataLogList->AddTestRecord (newTest, site);
    if (m_dlogDiskStream)
        m_dlogDiskStream->AddTestRecord(newTest, site);
}

void StiDeviceTestObject::MoveModeVariablesToGlobalParameters()
{   // and old channel maps.
    for (int i = 0 ; i < m_modeVariableList.GetNumberOfParameters() ; i++)
        m_globalParameters.AddParameter(m_modeVariableList.GetParameter(i));
    m_modeVariableList.Empty();
}

void StiDeviceTestObject::SerializeTextIn(CStdioFile& textFile)
{
    CString line;
    textFile.ReadString(line);
    textFile.ReadString(line);
    GetGlobalParameterList().SerializeTextIn(textFile);
    textFile.ReadString(line);
    textFile.ReadString(line);
    GetSequence().SerializeTextIn(textFile);
}

void StiDeviceTestObject::SerializeTextOut(CStdioFile& textFile)
{
    textFile.WriteString("ModeVar label 0\n");
    textFile.WriteString("--\n");
    GetModeVariableList().SerializeTextOut(textFile);
    GetGlobalParameterList().SerializeTextOut(textFile);
    textFile.WriteString("--\n");
    textFile.WriteString("Sequence label 1\n");
    textFile.WriteString("--\n");
    GetSequence().SerializeTextOut(textFile);
}

//IMPLEMENT_SERIAL (StiDeviceTestObject, CObject, 0x0001)
void StiDeviceTestObject::Serialize(CArchive& ar)
{
	CObject::Serialize(ar);
    UINT siteAvailableMask = 0;
    int version = DATACORE_VERSION + DEVICE_TEST_OBJECT_VERSION;
	if (ar.IsStoring())
	{
		ar << DATACORE_VERSION + DEVICE_TEST_OBJECT_VERSION;
        ar << GetType();
        ar << GetNumberOfSites();
        ar << GetDllName();
        ar << GetLotNumber();
        ar << GetPinMapList().GetSiteAvailableMask();
	}
	else
	{
        ar >> version;
        if ((version & 0xFFFF0000) > DATACORE_VERSION || (version & 0x0000FFFF) > DEVICE_TEST_OBJECT_VERSION)
            StiGDataCore::MakeFileError ("Device Test Object", DATACORE_VERSION + DEVICE_TEST_OBJECT_VERSION, version); 
        ar >> (int&)m_type;
        ar >> m_numberOfSites;
        ar >> m_testDllName;
        ar >> m_lotNumber;
        ar >> siteAvailableMask;
        GetPinMapList().SetSiteAvailableMask(siteAvailableMask);
	}
    m_binSetup.Serialize(ar);
    m_pinMapList.Serialize(ar);
    m_pinMapList.SetNumberOfSites(m_numberOfSites);
    m_sequence.Serialize(ar);
    m_testProperties.Serialize(ar);
    if ((version & 0x0000FFFF) > 1)
        m_modeVariableList.Serialize(ar);
    if ((version & 0x0000FFFF) > 2)
        m_pinMapList.SerializePinGroups(ar);
    if ((version & 0x0000FFFF) > 3)
        m_globalParameters.Serialize(ar);
    if ((version & 0x0000FFFF) > 4)
        m_dpcUnitAssignment.Serialize(ar);
    if ((version & 0x0000FFFF) > 5)
    {
	    if (ar.IsStoring())
            ar << m_condition;
        else
            ar >> m_condition;
    }
}

