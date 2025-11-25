//
// Copyright (c) 2000 StepTech Inc.
// All Rights Reserved
//
//---------------------------------------------------------------------------
// Data log Stdf I/O
// 
// The Stdf class is an transient I/O class used to write or read an StiDataLogList
// into or from an STDF file format.
// 
// Data Missing in STDF.
//      program info GetType.
//      tester info GetLoginMode.
//      available site mask ?  
//      test execution time (DLog).
//      limit display max/min. (editor ?)
//      limit units. (editor ?)
//      limit test number
//      limit fail bin
//      limit comment
// 
// Loss of resolution.
//      Dut test time truncated to milli seconds.
//      Test results and limits truncated to floats from doubles.
//---------------------------------------------------------------------------

#include "StdAfx.h"
#include "DataCore.h"
#include "GDataCore.h"
#include "StiException.h"
#include "StdfIo.h"

void StiStdfRecord::Serialize (CArchive& ar)
{
	if (ar.IsStoring())
	{	// Store
        ar << GetLength();
        ar << GetType();
        ar << GetSubType();
    }
    else
    {   // loading
        unsigned short length;
        ar >> length;
        ar >> m_type;
        ar >> m_subType;
    }
}

void StiStdfRecord::SkipToEndOfRecord (CArchive& ar)
{
    USHORT length = GetLength();
    if (length < GetReadLength())
        StiStdf::SkipRecord(ar, GetReadLength() - length);
}

USHORT StiStdfRecord::EndianSwapMember (USHORT& val)
{
    if (IsReadSwapEndian())
    {
        UCHAR low  = (UCHAR) (val >> 8);
        UCHAR high = (UCHAR) val;
        val = (high << 8) | low;
    }
    return val;
}

UINT StiStdfRecord::EndianSwapMember (UINT& val)
{
    if (IsReadSwapEndian())
    {
        USHORT low  = (USHORT) (val >> 16);
        USHORT high = (USHORT) val;
        EndianSwapMember (low);
        EndianSwapMember (high);
        val = (high << 16) | low;
    }
    return val;
}

CTime StiStdfRecord::EndianSwapMember (CTime& val)
{
    if (IsReadSwapEndian())
    {
        __time64_t value = (UINT) val.GetTime();
        USHORT low  = (USHORT) (value >> 16);
        USHORT high = (USHORT) value;
        EndianSwapMember (low);
        EndianSwapMember (high);
        value = (high << 16) | low;
        val = CTime(value);
    }
    return val;
}

ULONGLONG StiStdfRecord::EndianSwapMember (ULONGLONG& val)
{
    if (IsReadSwapEndian())
    {
        UINT low  = (UINT) (val >> 32);
        UINT high = (UINT) val;
        EndianSwapMember (low);
        EndianSwapMember (high);
        val = high;
        val <<= 32;
        val |= low;
    }
    return val;
}

StiStdfFAR::StiStdfFAR()
{
    SetType     (0);
    SetSubType  (10);
    SetCpu      (2);
    SetVersion  (3);
}

void StiStdfFAR::Serialize (CArchive& ar)
{
    StiStdfRecord::Serialize(ar);
	if (ar.IsStoring())
	{	// Store
        ar << GetCpu();
        ar << GetVersion();
    }
    else
    {   // loading
        ar >> m_cpu;
        ar >> m_stdfVersion;
        if (m_stdfVersion < 3 && m_stdfVersion > 4)
        {
            CString errorMessage;
            errorMessage.Format ("Stdf file version %d is not supported.  Only version 4 STDF files are supported.",
                                m_stdfVersion);
            StiFileVersionException x;
            x.SetFileFileVersion (4);
            x.SetProgramFileVersion (4);
            x.SetMessage (errorMessage);
            throw x;
        }
    }
}

StiStdfPIR::StiStdfPIR()
{
    SetType       (5);
    SetSubType    (10);
    SetHeadNumber (1);
    SetSiteNumber (1);
}

void StiStdfPIR::Serialize (CArchive& ar)
{
	if (ar.IsStoring())
	{	// Store
        StiStdfRecord::Serialize(ar);
        ar << GetHeadNumber();
        ar << GetSiteNumber();
    }
    else
    {   // loading
        ar >> m_headNumber;
        ar >> m_siteNumber;
        EndianSwap();
        SkipToEndOfRecord (ar);
    }
}

StiStdfPTRLean::StiStdfPTRLean()
{
    SetType       (15);
    SetSubType    (10);
    SetTestNumber (0);
    SetHeadNumber (1);
    SetSiteNumber (1);
    SetTestFlag   (0);
    SetParmFlag   (0);
    SetResult     (0.0);
}

StiStdfPTRFull::StiStdfPTRFull()
{
    SetOptionalFlag  (0);
    SetResultScale   (0);
    SetLowLimitScale (0);
    SetHighLimitScale(0);
    SetLowLimit      (0.0);
    SetHighLimit     (0.0);
}

void StiStdfPTRLean::EndianSwap ()
{
    EndianSwapMember (m_testNumber);
    EndianSwapMember (m_result);
}

void StiStdfPTRFull::EndianSwap ()
{
    StiStdfPTRLean::EndianSwap();
    EndianSwapMember (m_lowLimit);
    EndianSwapMember (m_highLimit);
}

void StiStdfPTRLean::Serialize (CArchive& ar)
{
	if (ar.IsStoring())
	{	// Store
        StiStdfRecord::Serialize(ar);
        ar << GetTestNumber     ();
        ar << GetHeadNumber     ();
        ar << GetSiteNumber     ();
        ar << GetTestFlag       ();
        ar << GetParmFlag       ();
        ar << GetResult         ();
    }
    else
    {   // loading
        ar >> m_testNumber;
        ar >> m_headNumber;
        ar >> m_siteNumber;
        ar >> m_testFlag;
        ar >> m_parmFlag;
        ar >> m_result;
    }
}

void StiStdfPTRFull::Serialize (CArchive& ar)
{
    StiStdfPTRLean::Serialize(ar);
	if (ar.IsStoring())
	{	// Store
        ar << GetName           ();
        ar << GetAlarm          ();
        ar << GetOptionalFlag   ();
        ar << GetResultScale    ();
        ar << GetLowLimitScale  ();
        ar << GetHighLimitScale ();
        ar << GetLowLimit       ();
        ar << GetHighLimit      ();
        ar << GetUnits          ();
    }
    else
    {   // loading
        ar >> m_name;
        ar >> m_alarm;
        ar >> m_optionalFlag;
        ar >> m_resultExponent;
        ar >> m_lowLimitExponent;
        ar >> m_highLimitExponent;
        ar >> m_lowLimit;
        ar >> m_highLimit;
        ar >> m_units;
        EndianSwap();
        SkipToEndOfRecord(ar);
    }
}

unsigned short StiStdfPTRLean::GetLength() const
{
    unsigned short length = 0;
    length += sizeof(m_testNumber);
    length += sizeof(m_headNumber);
    length += sizeof(m_siteNumber);
    length += sizeof(m_testFlag);
    length += sizeof(m_parmFlag);
    length += sizeof(m_result);
    return length;
}

unsigned short StiStdfPTRFull::GetLength() const
{
    unsigned short length = StiStdfPTRLean::GetLength();
    length += m_name.GetLength()    + 1;
    length += m_alarm.GetLength()   + 1;
    length += sizeof(m_optionalFlag);
    length += sizeof(m_resultExponent);
    length += sizeof(m_lowLimitExponent);
    length += sizeof(m_highLimitExponent);
    length += sizeof(m_lowLimit);
    length += sizeof(m_highLimit);
    length += m_units.GetLength()   + 1;
    return length;
}

StiStdfPRR::StiStdfPRR()
{
    SetType       (5);
    SetSubType    (20);
    SetHeadNumber (1);
    SetSiteNumber (1);
    SetPartInfo   (0);
    SetHardBin    (-1);
    SetSoftBin    (-1);
    SetWaferX     (-1);
    SetWaferY     (-1);
    SetTestTime   (0);
}

void StiStdfPRR::EndianSwap ()
{
    EndianSwapMember (m_numberOfTests);
    EndianSwapMember (m_hardwareBinNumber);
    EndianSwapMember (m_softwareBinNumber);
    EndianSwapMember (m_waferX);
    EndianSwapMember (m_waferY);
    EndianSwapMember (m_testTime);
}

void StiStdfPRR::Serialize (CArchive& ar)
{
	if (ar.IsStoring())
	{	// Store
        StiStdfRecord::Serialize(ar);
        ar << GetHeadNumber();
        ar << GetSiteNumber();
        ar << GetPartInfo  ();
        ar << GetHardBin   ();
        ar << GetSoftBin   ();
        ar << GetWaferX    ();
        ar << GetWaferY    ();
        ar << GetTestTime  ();
    }
    else
    {   // loading
        ar >> m_headNumber;
        ar >> m_siteNumber;
        ar >> m_partInformationFlag;
        ar >> m_hardwareBinNumber;
        ar >> m_softwareBinNumber;
        ar >> m_waferX;
        ar >> m_waferY;
        ar >> m_testTime;
        EndianSwap();
        SkipToEndOfRecord (ar);
    }
}

StiStdfMIR::StiStdfMIR()
{
    SetType     (1);
    SetSubType  (10);
    SetStationNumber   (0);
    SetModeCode        ('P');
    SetRetestCode      (' ');
    SetProtectionCode  (' ');
    SetBurnInTime      (-1);
    SetCommandModeCode (' ');
}

void StiStdfMIR::EndianSwap()
{
    EndianSwapMember (m_setupTime);
    EndianSwapMember (m_startTime);
    EndianSwapMember (m_burnInTime);
}

void StiStdfMIR::Serialize (CArchive& ar)
{
	if (ar.IsStoring())
	{	// Store
        StiStdfRecord::Serialize(ar);
        ar << GetSetupTime();
        ar << GetStartTime();
        ar << GetStationNumber();
        ar << GetModeCode();
        ar << GetRetestCode();
        ar << GetProtectionCode();
        ar << GetBurnInTime();
        ar << GetCommandModeCode();
        ar << GetLotId();
        ar << GetPartType();
        ar << GetNodeName();
        ar << GetTesterType();
        ar << GetJobName();
        ar << GetJobRevision();
        ar << GetSubLotId();
        ar << GetOperatorName();
        ar << GetTestExecType();
        ar << GetTestExecVersion();
    }
    else
    {   // loading
        ar >> m_setupTime;
        ar >> m_startTime;
        ar >> m_stationNumber;
        ar >> m_modeCode;
        ar >> m_retestCode;
        ar >> m_protectionCode;
        ar >> m_burnInTime;
        ar >> m_commandModeCode;
        ar >> m_lotId;
        ar >> m_partType;
        ar >> m_nodeName;
        ar >> m_testerType;
        ar >> m_jobName;
        ar >> m_jobRevision;
        ar >> m_subLotId;
        ar >> m_operatorName; 
        ar >> m_testExecType;
        ar >> m_testExecVersion;
        EndianSwap();
        SkipToEndOfRecord (ar);
    }
}

unsigned short StiStdfMIR::GetLength() const
{
    unsigned short length = 0;
    length += 4;    // sizeof(m_setupTime);
    length += 4;    // sizeof(m_startTime);
    length += sizeof(m_stationNumber);
    length += sizeof(m_modeCode);
    length += sizeof(m_retestCode);
    length += sizeof(m_protectionCode);
    length += sizeof(m_burnInTime);
    length += sizeof(m_commandModeCode);
    length += m_lotId.GetLength()           + 1;
    length += m_partType.GetLength()        + 1;
    length += m_nodeName.GetLength()        + 1;
    length += m_testerType.GetLength()      + 1;
    length += m_jobName.GetLength()         + 1;
    length += m_jobRevision.GetLength()     + 1;
    length += m_subLotId.GetLength()        + 1;
    length += m_operatorName.GetLength()    + 1;
    length += m_testExecType.GetLength()    + 1;
    length += m_testExecVersion.GetLength() + 1;
    return length;
}

StiStdfSDR::StiStdfSDR()
{
    int i;
    SetType     (1);
    SetSubType  (80);
    SetTestHeadNumber  (255);
    SetSiteGroup       (1);
    SetSiteCount       (1);
    for (i = 0 ; i < MAX_TEST_SITES ; i++)
        SetSiteNumber (i, i);
}

void StiStdfSDR::Serialize (CArchive& ar)
{
    int i;
	if (ar.IsStoring())
	{	// Store
        StiStdfRecord::Serialize(ar);
        ar << GetTestHeadNumber();
        ar << GetSiteGroup();
        ar << GetSiteCount();
        for (i = 0 ; i < GetSiteCount() ; i++)
            ar << GetSiteNumber(i);
    }
    else
    {   // loading
        ar >> m_testHeadNumber;
        ar >> m_siteGroup;
        ar >> m_siteCount;
        for (i = 0 ; i < GetSiteCount() ; i++)
            ar >> m_siteNumbers[i];
        EndianSwap();
        SkipToEndOfRecord (ar);
    }
}

unsigned short StiStdfSDR::GetLength() const
{
    unsigned short length = 0;
    length += sizeof(m_testHeadNumber);
    length += sizeof(m_siteGroup);
    length += sizeof(m_siteCount);
    length += m_siteCount * sizeof(m_siteNumbers[0]);
    return length;
}

StiStdfMRR::StiStdfMRR()
{
    SetType     (1);
    SetSubType  (20);
    SetDispositionCode (' ');
}

void StiStdfMRR::EndianSwap()
{
    EndianSwapMember (m_finishTime);
}

void StiStdfMRR::Serialize (CArchive& ar)
{
    CString text;
    
	if (ar.IsStoring())
	{	// Store
        StiStdfRecord::Serialize(ar);
        ar << GetFinishTime         ();
        ar << GetDispositionCode    ();
        ar << GetLotUserDescription ();
        ar << GetLotExecDescription ();
    }
    else
    {   // loading
        ar >> m_finishTime;
        ar >> m_dispositionCode;
        ar >> m_lotUserDescription;
        ar >> m_lotExecDescription;
        EndianSwap();
        SkipToEndOfRecord (ar);
    }
}

unsigned short StiStdfMRR::GetLength() const
{
    unsigned short length = 0;
    length += 4;    //sizeof(m_finishTime);
    length += sizeof(m_dispositionCode);
    length += m_lotUserDescription.GetLength()  + 1;
    length += m_lotExecDescription.GetLength()  + 1;
    return length;
}

StiStdfPCR::StiStdfPCR()
{
    SetType                 (1);
    SetSubType              (30);
    SetTestHeadNumber       (255);
    SetSiteNumber           (1);
    SetPartsTestedCount     (0);
    SetPartsRetestedCount   (-1);
    SetPartsAbortedCount    (-1);
    SetPartsPassedCount     (-1);
    SetPartsFunctionalCount (-1);
}

void StiStdfPCR::EndianSwap()
{
    EndianSwapMember (m_partsTestedCount);
    EndianSwapMember (m_partsRetestedCount);
    EndianSwapMember (m_partsAbortedCount);
    EndianSwapMember (m_partsPassedCount);
    EndianSwapMember (m_partsFunctionalCount);
}

void StiStdfPCR::Serialize (CArchive& ar)
{
	if (ar.IsStoring())
	{	// Store
        StiStdfRecord::Serialize(ar);
        ar << GetTestHeadNumber        ();
        ar << GetSiteNumber            ();
        ar << GetPartsTestedCount      ();
        ar << GetPartsRetestedCount    ();
        ar << GetPartsAbortedCount     ();
        ar << GetPartsPassedCount      ();
        ar << GetPartsFunctionalCount  ();
    }
    else
    {   // loading
        ar >> m_testHeadNumber;
        ar >> m_siteNumber;
        ar >> m_partsTestedCount;
        ar >> m_partsRetestedCount;
        ar >> m_partsAbortedCount;
        ar >> m_partsPassedCount;
        ar >> m_partsFunctionalCount;
        EndianSwap();
        SkipToEndOfRecord (ar);
    }
}

unsigned short StiStdfPCR::GetLength() const
{
    unsigned short length = 0;
    length += sizeof(m_testHeadNumber);
    length += sizeof(m_siteNumber);
    length += sizeof(m_partsTestedCount);
    length += sizeof(m_partsRetestedCount);
    length += sizeof(m_partsAbortedCount);
    length += sizeof(m_partsPassedCount);
    length += sizeof(m_partsFunctionalCount);
    return length;
}

StiStdfSBR::StiStdfSBR()
{
    SetType                 (1);
    SetSubType              (50);
    SetTestHeadNumber       (255);
    SetSiteNumber           (1);
    SetBinNumber            (0);
    SetPartsInBin           (0);
    SetPassFail             ('P');
}

void StiStdfSBR::EndianSwap()
{
    EndianSwapMember (m_binNumber);
    EndianSwapMember (m_partsInBin);
}

void StiStdfSBR::Serialize (CArchive& ar)
{
	if (ar.IsStoring())
	{	// Store
        StiStdfRecord::Serialize(ar);
        ar << GetTestHeadNumber        ();
        ar << GetSiteNumber            ();
        ar << GetBinNumber             ();
        ar << GetPartsInBin            ();
        ar << GetPassFail              ();
        ar << GetName                  ();
    }
    else
    {   // loading
        ar >> m_testHeadNumber;
        ar >> m_siteNumber;
        ar >> m_binNumber;
        ar >> m_partsInBin;
        ar >> m_passFail;
        ar >> m_name;
        EndianSwap();
        SkipToEndOfRecord (ar);
    }
}

unsigned short StiStdfSBR::GetLength() const
{
    unsigned short length = 0;
    length += sizeof(m_testHeadNumber);
    length += sizeof(m_siteNumber);
    length += sizeof(m_binNumber);
    length += sizeof(m_partsInBin);
    length += sizeof(m_passFail);
    length += m_name.GetLength() + 1;
    return length;
}

StiStdfHBR::StiStdfHBR()
{
    SetType                 (1);
    SetSubType              (40);
    SetTestHeadNumber       (255);
    SetSiteNumber           (1);
    SetBinNumber            (0);
    SetPartsInBin           (0);
    SetPassFail             ('P');
}

void StiStdfHBR::EndianSwap()
{
    EndianSwapMember (m_binNumber);
    EndianSwapMember (m_partsInBin);
}

void StiStdfHBR::Serialize (CArchive& ar)
{
	if (ar.IsStoring())
	{	// Store
        StiStdfRecord::Serialize(ar);
        ar << GetTestHeadNumber        ();
        ar << GetSiteNumber            ();
        ar << GetBinNumber             ();
        ar << GetPartsInBin            ();
        ar << GetPassFail              ();
        ar << GetName                  ();
    }
    else
    {   // loading
        ar >> m_testHeadNumber;
        ar >> m_siteNumber;
        ar >> m_binNumber;
        ar >> m_partsInBin;
        ar >> m_passFail;
        ar >> m_name;
        EndianSwap();
        SkipToEndOfRecord (ar);
    }
}

unsigned short StiStdfHBR::GetLength() const
{
    unsigned short length = 0;
    length += sizeof(m_testHeadNumber);
    length += sizeof(m_siteNumber);
    length += sizeof(m_binNumber);
    length += sizeof(m_partsInBin);
    length += sizeof(m_passFail);
    length += m_name.GetLength() + 1;
    return length;
}

StiStdf::StiStdf (StiDataLogList& dataLog) 
        : m_dataLog (dataLog)
{
    m_dutCounter = 1;
    m_readRecordLength = 0;
    m_readSwapEndian = FALSE;
}

StiStdf::StiStdf (const StiStdf& source) 
        : m_dataLog (source.m_dataLog)
{
    *this = source;
}

StiStdf& StiStdf::operator = (const StiStdf& source)
{
    return *this;
}

StiStdf::~StiStdf ()
{
}

void StiStdf::Serialize(CArchive& ar)
{
	CObject::Serialize(ar);
    SerializeFAR(ar);
	if (ar.IsStoring())
    {
        SerializeMIR(ar);
        SerializeSDR(ar);
        SerializeSBRsOut(ar);
        SerializeHBRsOut(ar);
        SerializeDutData(ar, m_dataLog.GetCurrentDutHeader().GetLeanLimitList());
        SerializePCR(ar);
        SerializeMRR(ar);
    }
    else
    {
        StiDutListHeader header;
        header.ModBinSetup().SetActiveBins(0);
        m_dataLog.AddDutHeader(header);
        SerializeAllRecordsIn (ar);
    }
}

void StiStdf::SerializeFAR (CArchive& ar)
{
    StiStdfFAR farRecord;
    farRecord.Serialize(ar);
    m_readSwapEndian = (farRecord.GetCpu() == 1);
}

/* Must match enum in GOemTester.h */
static char* t_testerTypes []=
{
    "CX",
    "POKY",
    "RX",
    "EX",
    "DX",
    "SYS_UNKNOWN",    
    "SYS_ANYCX",
    "MX"

};

static char* t_execTypes []=
{
    "TestScape",
    "TSDebug",
    ""
};

int XlateTypeString (const CString& typeString, char** table, int count)
{
    int i;
    int testerType = -1;
    if (typeString.GetLength())
    {
        for (i = 0 ; i < count ; i++)
            if (typeString == table[i])
                testerType = i;
    }
    return testerType;
}

void StiStdf::SerializeMIR (CArchive& ar)
{
    StiStdfMIR mirRecord;
    StiDutListHeader& dutHeader = m_dataLog.GetCurrentDutHeader();

	if (ar.IsStoring())
	{	// Store
        mirRecord.SetSetupTime      (dutHeader.GetSetupTime());
        mirRecord.SetStartTime      (dutHeader.GetStartRunTime());
        mirRecord.SetModeCode       ('P');
        if (dutHeader.GetTesterInfo().GetMadeWithDebugCode())
            mirRecord.SetModeCode   ('D');
        mirRecord.SetLotId          (dutHeader.GetLotNumber());
        mirRecord.SetNodeName       (dutHeader.GetTesterInfo().GetComputerName());
        int type = dutHeader.GetTesterInfo().GetSystemType();
        if (type >= 0)
            mirRecord.SetTesterType (t_testerTypes[type]);
        mirRecord.SetJobName        (dutHeader.GetProgramInfo().GetName());
        mirRecord.SetJobRevision    (dutHeader.GetProgramInfo().GetRevision());
        mirRecord.SetOperatorName   (dutHeader.GetTesterInfo().GetLoginName());
        type = dutHeader.GetTesterInfo().GetExecType();
        if (type >= 0)
            mirRecord.SetTestExecType (t_execTypes[type]);
        mirRecord.SetTestExecVersion(dutHeader.GetTesterInfo().GetRevision());
        mirRecord.Serialize         (ar);
    }
    else
    {   // loading
        mirRecord.SetReadLength(GetReadLength());
        mirRecord.SetReadSwapEndian(IsReadSwapEndian());
        mirRecord.Serialize(ar);
        dutHeader.SetSetupTime(mirRecord.GetSetupTime());
        dutHeader.SetStartRunTime(mirRecord.GetStartTime());
        dutHeader.ModTesterInfo().SetMadeWithDebugCode(mirRecord.GetModeCode() == 'D');
        dutHeader.SetLotNumber(mirRecord.GetLotId());
        dutHeader.ModTesterInfo().SetComputerName(mirRecord.GetNodeName());
        dutHeader.ModTesterInfo().SetSystemType(XlateTypeString(mirRecord.GetTesterType(), t_testerTypes, 5));
        dutHeader.ModProgramInfo().SetName(mirRecord.GetJobName());
        dutHeader.ModProgramInfo().SetRevision(mirRecord.GetJobRevision());
        dutHeader.ModTesterInfo().SetLoginName(mirRecord.GetOperatorName());
        dutHeader.ModTesterInfo().SetExecType(XlateTypeString(mirRecord.GetTestExecType(), t_execTypes, 2));
        dutHeader.ModTesterInfo().SetRevision(mirRecord.GetTestExecVersion());
    }
}

void StiStdf::SerializeSDR (CArchive& ar)
{
    StiStdfSDR sdrRecord;
    StiDutListHeader& dutHeader = m_dataLog.GetCurrentDutHeader();

	if (ar.IsStoring())
	{	// Store
        sdrRecord.SetSiteCount  (dutHeader.GetNumberOfSites());
        sdrRecord.Serialize(ar);
    }
    else
    {   // loading
        sdrRecord.SetReadLength(GetReadLength());
        sdrRecord.SetReadSwapEndian(IsReadSwapEndian());
        sdrRecord.Serialize(ar);
        dutHeader.SetNumberOfSites(sdrRecord.GetSiteCount());
    }
}

void StiStdf::SerializePCR (CArchive& ar)
{
    StiStdfPCR pcrRecord;
    StiDutListHeader& dutHeader = m_dataLog.GetCurrentDutHeader();

	if (ar.IsStoring())
	{	// Store
        pcrRecord.SetPartsTestedCount (dutHeader.GetSumations().GetDutCount());
        pcrRecord.SetPartsPassedCount (dutHeader.GetSumations().GetPassCount());
        pcrRecord.Serialize(ar);
    }
    else
    {   // loading
        pcrRecord.SetReadLength(GetReadLength());
        pcrRecord.SetReadSwapEndian(IsReadSwapEndian());
        pcrRecord.Serialize(ar);
    }
}

void StiStdf::SerializeHBRsOut (CArchive& ar)
{
    StiDutListHeader& dutHeader = m_dataLog.GetCurrentDutHeader();
    const StiBinSetup& binSetup = m_dataLog.GetCurrentDutHeader().GetBinSetup();

    for (UINT i = 0 ; i < binSetup.GetActiveBins() ; i++)
    {
        StiStdfHBR hbrRecord;
    	if (ar.IsStoring())
	    {	// Store
            hbrRecord.SetBinNumber (binSetup.GetHardBin(i));
            hbrRecord.SetPartsInBin(dutHeader.GetSumations().GetBinCount(i));
            hbrRecord.SetPassFail('F');
            if (binSetup.IsBinGood(i))
                hbrRecord.SetPassFail('P');
            hbrRecord.SetName(binSetup.GetBinName(i));
            hbrRecord.Serialize(ar);
        }
        else
        {   // loading
            ASSERT (FALSE);
        }
    }
}

void StiStdf::SerializeHBRIn (CArchive& ar)
{
    StiDutListHeader& dutHeader = m_dataLog.GetCurrentDutHeader();
    StiBinSetup& binSetup = m_dataLog.GetCurrentDutHeader().ModBinSetup();
    StiStdfHBR hbrRecord;
    if (ar.IsStoring())
	{	// Store
        ASSERT (FALSE);
    }
    else
    {   // loading
        hbrRecord.SetReadLength(GetReadLength());
        hbrRecord.SetReadSwapEndian(IsReadSwapEndian());
        hbrRecord.Serialize(ar);
        int binIndex = binSetup.FindBin (hbrRecord.GetName());
        if (binIndex >= 0)
            binSetup.SetHardBin(binIndex, hbrRecord.GetBinNumber());
    }
}

void StiStdf::SerializeSBRsOut (CArchive& ar)
{
    StiDutListHeader& dutHeader = m_dataLog.GetCurrentDutHeader();
    const StiBinSetup& binSetup = m_dataLog.GetCurrentDutHeader().GetBinSetup();

    for (UINT i = 0 ; i < binSetup.GetActiveBins() ; i++)
    {
        StiStdfSBR sbrRecord;
    	if (ar.IsStoring())
	    {	// Store
            sbrRecord.SetBinNumber (i + 1);
            sbrRecord.SetPartsInBin(dutHeader.GetSumations().GetBinCount(i));
            sbrRecord.SetPassFail('F');
            if (binSetup.IsBinGood(i))
                sbrRecord.SetPassFail('P');
            sbrRecord.SetName(binSetup.GetBinName(i));
            sbrRecord.Serialize(ar);
        }
        else
        {   // loading
            ASSERT (FALSE);
        }
    }
}

void StiStdf::SerializeSBRIn (CArchive& ar)
{
    StiDutListHeader& dutHeader = m_dataLog.GetCurrentDutHeader();
    StiBinSetup& binSetup = m_dataLog.GetCurrentDutHeader().ModBinSetup();
    StiStdfSBR sbrRecord;
    if (ar.IsStoring())
	{	// Store
        ASSERT (FALSE);
    }
    else
    {   // loading
        sbrRecord.SetReadLength(GetReadLength());
        sbrRecord.SetReadSwapEndian(IsReadSwapEndian());
        sbrRecord.Serialize(ar);
        UINT binIndex = sbrRecord.GetBinNumber() - 1;
        binSetup.SetBinName(binIndex, sbrRecord.GetName());
        binSetup.SetBinGood(binIndex, sbrRecord.GetPassFail() == 'P');
        if (binSetup.GetActiveBins() < (binIndex + 1))
            binSetup.SetActiveBins(binIndex + 1);
    }
}

void StiStdf::SerializeMRR (CArchive& ar)
{
    StiStdfMRR mrrRecord;
    StiDutListHeader& dutHeader = m_dataLog.GetCurrentDutHeader();

	if (ar.IsStoring())
	{	// Store
        mrrRecord.SetFinishTime  (dutHeader.GetFinishRunTime());
        mrrRecord.Serialize(ar);
    }
    else
    {   // loading
        mrrRecord.SetReadLength(GetReadLength());
        mrrRecord.SetReadSwapEndian(IsReadSwapEndian());
        mrrRecord.Serialize(ar);
        dutHeader.SetFinishRunTime(mrrRecord.GetFinishTime());
    }
}

void StiStdf::SerializePIROut (CArchive& ar, StiDutRecord& dutRecord)
{
    StiStdfPIR pirRecord;

	if (ar.IsStoring())
	{	// Store
        pirRecord.SetSiteNumber(dutRecord.GetSiteNumber());
        pirRecord.Serialize(ar);
    }
    else
    {   // loading
        ASSERT(FALSE);
    }
}

void StiStdf::SerializePIRIn (CArchive& ar)
{
    StiStdfPIR pirRecord;

	if (ar.IsStoring())
	{	// Store
        ASSERT(FALSE);
    }
    else
    {   // loading
        pirRecord.SetReadLength(GetReadLength());
        pirRecord.SetReadSwapEndian(IsReadSwapEndian());
        pirRecord.Serialize(ar);
        m_dataLog.CreateNewDut(m_dutCounter++, (SITES) pirRecord.GetSiteNumber());
    }
}

void StiStdf::SerializePTROut (CArchive& ar, UINT site, StiTestRecord& testRecord)
{
    StiStdfPTRFull ptrRecord;

    if (testRecord.GetEndDut())
        return;
	if (ar.IsStoring())
	{	// Store
        ptrRecord.SetTestNumber (testRecord.GetNumber());
        ptrRecord.SetSiteNumber (site);
        unsigned char testFlag = 0;
        if (testRecord.GetHeader())
        {
            if (testRecord.GetState() != RUN_STATE)
                testFlag |= 0x10;
            testFlag |= 0x40;
        }
        else
        {
            if (! testRecord.GetPass())
                testFlag |= 0x80;
            if (testRecord.GetValue() == INVALID_FLOAT)
                testFlag |= 0x02;
        }
        ptrRecord.SetTestFlag   (testFlag);
        ptrRecord.SetResult     ((float) testRecord.GetValue());
        ptrRecord.SetName       (testRecord.GetLimit().GetName());
        unsigned char oFlag = 0;
        if (testRecord.GetLimit().GetMinimum() == INVALID_FLOAT)
            oFlag |= 0x04;
        if (testRecord.GetLimit().GetMaximum() == INVALID_FLOAT)
            oFlag |= 0x08;
        ptrRecord.SetOptionalFlag(oFlag);
        ptrRecord.SetLowLimit   ((float) testRecord.GetLimit().GetMinimum());
        ptrRecord.SetHighLimit  ((float) testRecord.GetLimit().GetMaximum());
        STI_UNITS units = testRecord.GetLimit().GetDisplayUnits();
        if (units != U_NULL)
        {
            CString unitString = StiGDataCore::LoadCString(IDS_UOMS + units);
            ptrRecord.SetUnits(unitString);
        }
        ptrRecord.Serialize     (ar);
    }
    else
    {   // loading
        ASSERT (FALSE);
    }
}

void StiStdf::SerializePTROut (CArchive& ar, UINT site, StiTestResult& testRecord)
{
    StiStdfPTRLean ptrRecord;

    if (testRecord.GetEndDut())
        return;
	if (ar.IsStoring())
	{	// Store
        ptrRecord.SetTestNumber (testRecord.GetNumber());
        ptrRecord.SetSiteNumber (site);
        unsigned char testFlag = 0;
        if (testRecord.GetHeader())
        {
            if (testRecord.GetState() != RUN_STATE)
                testFlag |= 0x10;
            testFlag |= 0x40;
        }
        else
        {
            if (! testRecord.GetPass())
                testFlag |= 0x80;
            if (testRecord.GetValue() == INVALID_FLOAT)
                testFlag |= 0x02;
        }
        ptrRecord.SetTestFlag   (testFlag);
        ptrRecord.SetResult     ((float) testRecord.GetValue());
        ptrRecord.Serialize     (ar);
    }
    else
    {   // loading
        ASSERT (FALSE);
    }
}

void StiStdf::SerializePTRInFull (CArchive& ar)
{
    StiStdfPTRFull ptrRecord;

	if (ar.IsStoring())
	{	// Store
        ASSERT (FALSE);
    }
    else
    {   // loading
        ptrRecord.SetReadLength (GetReadLength());
        ptrRecord.SetReadSwapEndian(IsReadSwapEndian());
        ptrRecord.Serialize     (ar);
        StiTestResult testResult;
        StiLimit limit;
        
        testResult.SetNumber    (ptrRecord.GetTestNumber());
        unsigned char testFlag = ptrRecord.GetTestFlag();
        testResult.SetValue (ptrRecord.GetResult());
        if ((testFlag & 0x02) == 0x02)
            testResult.SetValue (INVALID_FLOAT);
        limit.SetName           (ptrRecord.GetName());
        limit.SetMinimum        (ptrRecord.GetLowLimit());
        limit.SetMaximum        (ptrRecord.GetHighLimit());
        unsigned char oFlag = ptrRecord.GetOptionalFlag();
        if ((oFlag & 0x04) == 0x04)
            limit.SetMinimum(INVALID_FLOAT);                
        if ((oFlag & 0x08) == 0x08)
            limit.SetMaximum(INVALID_FLOAT);
        limit.SetDisplayUnits(limit.GetUnitFromShortString(ptrRecord.GetUnits()));
        limit.SetTestRecordKey(testResult.GetNumber());
        StiTestRecord testRecord(limit, testResult);
        if (testFlag & 0x40)
        {
            testRecord.SetPass((testFlag & 0x10) == 0);
            testResult.SetValue (INVALID_FLOAT);
        }
        else
            testRecord.SetPass((testFlag & 0x80) == 0);
        testRecord.SetHeader((testFlag & 0x40) == 0x40);
        m_dataLog.AddTestRecord (testRecord, (SITES) ptrRecord.GetSiteNumber());
    }
}

void StiStdf::SerializePTRInLean (CArchive& ar)
{
    StiStdfPTRLean ptrRecord;

	if (ar.IsStoring())
	{	// Store
        ASSERT (FALSE);
    }
    else
    {   // loading
        ptrRecord.SetReadSwapEndian(IsReadSwapEndian());
        ptrRecord.Serialize     (ar);
        StiTestResult testResult;
        
        testResult.SetNumber    (ptrRecord.GetTestNumber());
        unsigned char testFlag = ptrRecord.GetTestFlag();
        testResult.SetValue (ptrRecord.GetResult());
        if ((testFlag & 0x02) == 0x02)
            testResult.SetValue (INVALID_FLOAT);
        if (testFlag & 0x40)
        {
            testResult.SetPass((testFlag & 0x10) == 0);
            testResult.SetValue (INVALID_FLOAT);
        }
        else
            testResult.SetPass((testFlag & 0x80) == 0);
        testResult.SetHeader((testFlag & 0x40) == 0x40);
        m_dataLog.GetCurrentDut((SITES) ptrRecord.GetSiteNumber()).AddTestResult(testResult);
//        m_dataLog.AddTestRecord (testResult, (SITES) ptrRecord.GetSiteNumber());
    }
}

void StiStdf::SerializePRROut (CArchive& ar, StiDutRecord& dutRecord)
{
    StiStdfPRR prrRecord;

	if (ar.IsStoring())
	{	// Store
        unsigned int testTimeMs = (unsigned int) (dutRecord.GetTestProgramExecTime() * 1000.0);
        if ((dutRecord.GetTestProgramExecTime() * 1000.0) - testTimeMs >= 0.5)
            testTimeMs++;
        int bin = dutRecord.GetBin();
        prrRecord.SetPartInfo(0);
        prrRecord.SetSiteNumber(dutRecord.GetSiteNumber());
        if (bin == -1)
            prrRecord.SetPartInfo(0x10);
        else if (! m_dataLog.GetBinSetup().IsBinGood(bin))
            prrRecord.SetPartInfo(0x08);
        prrRecord.SetNumberOfTests (dutRecord.GetNumberOfTestRecords());
        prrRecord.SetSoftBin    (bin);
        prrRecord.SetHardBin    (m_dataLog.GetBinSetup().GetHardBin(bin));
        prrRecord.SetTestTime   (testTimeMs);
        prrRecord.Serialize(ar);
    }
    else
    {   // loading
        ASSERT (FALSE);
    }
}

void StiStdf::SerializePRRIn (CArchive& ar)
{
    StiStdfPRR prrRecord;

	if (ar.IsStoring())
	{	// Store
        ASSERT (FALSE);
    }
    else
    {   // loading
        prrRecord.SetReadLength(GetReadLength());
        prrRecord.SetReadSwapEndian(IsReadSwapEndian());
        prrRecord.Serialize(ar);
        StiDutRecord& dutRecord = m_dataLog.GetCurrentDut((SITES)prrRecord.GetSiteNumber());
        dutRecord.SetSiteNumber((SITES) prrRecord.GetSiteNumber());
        dutRecord.SetBin((short) prrRecord.GetSoftBin());
        dutRecord.SetTestProgramExecTime((double) prrRecord.GetTestTime() / 1000.0);
        m_dataLog.GetCurrentDutHeader().ModSumations().SumUp(m_dataLog.GetBinSetup(), dutRecord);
    }
}

BOOL StiStdf::IsLimitWritten (int key)
{
    POSITION pos = m_leanKeys.GetHeadPosition();
    while (pos)
        if (m_leanKeys.GetNext(pos) == key)
            return TRUE;
    m_leanKeys.AddTail(key);
    return FALSE;
}

void StiStdf::SerializeTestData (CArchive& ar, StiDutRecord& dutRecord, BOOL leanLimitList)
{
    POSITION pos = dutRecord.GetTestResultHeadPos();
    while (pos)
    {
        if (leanLimitList)
        {
            StiTestResult& testResult = dutRecord.GetNextTestResult(pos);
            if (IsLimitWritten(testResult.GetNumber()))
                SerializePTROut (ar, dutRecord.GetSiteNumber(), testResult);
            else
            {
                StiTestRecord testRecord (dutRecord.GetLimitList()->GetLimit(testResult.GetLimitPos()), testResult);
                SerializePTROut (ar, dutRecord.GetSiteNumber(), testRecord);
            }
        }
        else
        {
            StiTestRecord& testRecord = dutRecord.GetNextTestRecord(pos);
            SerializePTROut (ar, dutRecord.GetSiteNumber(), testRecord);
        }
    }
}

void StiStdf::SerializeDutData (CArchive& ar, BOOL leanLimitList)
{
    POSITION pos = m_dataLog.GetDutHeadPos();
    while (pos)
    {
        StiDutRecord& dutRecord = m_dataLog.GetNextDut(pos);
        SerializePIROut   (ar, dutRecord);
        SerializeTestData (ar, dutRecord, leanLimitList);
        SerializePRROut   (ar, dutRecord);
    }
}

struct StdfRecordType        // Translate back plance EEProms to system types, strings. 
{
    short         isUsed;
    unsigned char type;
    unsigned char subType;
};

static StdfRecordType recReference[] =
{
    1,  0, 10,      // FAR  0
    0,  0, 20,      // ATR  1
    1,  1, 10,      // MIR  2
    1,  1, 20,      // MRR  3
    1,  1, 30,      // PCR  4
    1,  1, 40,      // HBR  5
    1,  1, 50,      // SBR  6
    0,  1, 60,      // PMR  7
    0,  1, 62,      // PGR  8
    0,  1, 63,      // PLR  9
    0,  1, 70,      // RDR  10
    1,  1, 80,      // SDR  11
    0,  2, 10,      // WIR  12
    0,  2, 20,      // WRR  13
    0,  2, 30,      // WCR  14
    1,  5, 10,      // PIR  15
    1,  5, 20,      // PRR  16
    0, 10, 30,      // TSR  17
    1, 15, 10,      // PTR  18
    0, 15, 15,      // MPR  19
    0, 15, 20,      // FTR  20
    0, 20, 10,      // BPS  21
    0, 20, 20,      // EPS  22
    0, 50, 10,      // GDR  23
    0, 50, 30,      // DTR  24
   -1,  0,  0
};

int StiStdf::GetRecordType (unsigned char type, unsigned char subType)
{
    StdfRecordType* rec = recReference;
    int index = 0;
    int count = 0;
    while (rec->isUsed >= 0)
    {
        if (rec->isUsed)
            if (rec->type == type && rec->subType == subType)
                index = count;
        count++;
        rec++;
    }
    return index;
}

USHORT StiStdf::EndianSwap  (USHORT in)
{
    UCHAR low  = (UCHAR) (in >> 8);
    UCHAR high = (UCHAR) in;
    USHORT out = (high << 8) | low;
    return out;
}

void StiStdf::SkipRecord (CArchive& ar, short length)
{
    if (ar.IsStoring())
        ASSERT (FALSE);
    else
    {
        char c;
        for (short i = 0 ; i < length ; i++)
            ar >> c;
    }
}

void StiStdf::SerializeAllRecordsIn (CArchive& ar)
{
    if (ar.IsStoring())
        ASSERT (FALSE);
    else
    {
        short length;
        char type, sub;
        BOOL done = FALSE;
        BOOL lean = FALSE;
        while (! done)
        {
            ar >> length;
            ar >> type;
            ar >> sub;
            int index = GetRecordType (type, sub);
            if (IsReadSwapEndian())
                length = EndianSwap(length);
            m_readRecordLength = length;
            if (index > 0)
            {
                if (index == 2)
                    SerializeMIR(ar);
                if (index == 5)
                    SerializeHBRIn(ar);
                if (index == 6)
                    SerializeSBRIn(ar);
                if (index == 11)
                    SerializeSDR(ar);
                if (index == 15)
                    SerializePIRIn(ar);
                if (index == 18)
                {
                    if (length == 12)
                    {
                        SerializePTRInLean(ar);
                        lean = TRUE;
                    }
                    else
                        SerializePTRInFull(ar);
                }
                if (index == 16)
                    SerializePRRIn(ar);
                if (index == 4)
                    SerializePCR(ar);
                if (index == 3)
                {
                    SerializeMRR(ar);
                    done = TRUE;
                }
            }
            else
                SkipRecord(ar, length);
        }
        m_dataLog.GetCurrentDutHeader().SetLeanLimitList(lean);
    }
}
