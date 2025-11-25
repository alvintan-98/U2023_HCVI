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
// Stdf Records used.
// File Attributes Record   (FAR)
// Master Information Record(MIR)   (StiDutListHeader)
// Site Description Record  (SDR)   (StiDutListHeader)
// Master Result Record     (MRR)   (Missing data)
// Part Count Record        (PCR)   (StiSumations, all sites)
// Software Bin Record      (SBR)   (StiSumations, StiBinSetup)
// Hardware Bin Record      (HBR)   (StiSumations, StiBinSetup)
// per dut
// Part Information Record  (PIR)   (StiDutRecord)
// Part Results Record      (PRR)   (StiDutRecord)
// Parametric Test Record   (PTR)   (StiTestRecord/StiTestResult)
// 
//---------------------------------------------------------------------------

#ifndef StdfIO_H
#define StdfIO_H

#include "CoreEntry.h"
#include "DataLogEntry.h"

class StiStdfRecord
{
public:
    virtual unsigned short GetLength (void) const = 0;
    unsigned short GetReadLength(void) const {return m_readLength;}
    unsigned char  GetType      (void) const {return m_type;}
    unsigned char  GetSubType   (void) const {return m_subType;}
    BOOL IsReadSwapEndian       (void) const {return m_readSwapEndian;}
    void SetType      (unsigned char in) {m_type = in;}
    void SetSubType   (unsigned char in) {m_subType = in;}
    void SetReadLength(unsigned short in){m_readLength = in;}
    void SetReadSwapEndian (BOOL in)     {m_readSwapEndian = in;}
	void Serialize (CArchive& ar);
    void SkipToEndOfRecord (CArchive& ar);
protected:
    short       EndianSwapMember (short&  in)   {return (short) EndianSwapMember ((USHORT&) in);}
    USHORT      EndianSwapMember (USHORT& in);
    int         EndianSwapMember (int&    in)   {return (int)   EndianSwapMember ((UINT&) in);}
    float       EndianSwapMember (float&  in)   {return (float) EndianSwapMember ((UINT&) in);}
    CTime       EndianSwapMember (CTime&  in);
    UINT        EndianSwapMember (UINT&   in);
    double      EndianSwapMember (double& in)   {return (double)EndianSwapMember ((ULONGLONG&) in);}
    LONGLONG    EndianSwapMember (LONGLONG& in) {return (LONGLONG) EndianSwapMember ((ULONGLONG&) in);}
    ULONGLONG   EndianSwapMember (ULONGLONG& in);
    virtual void EndianSwap (void) {};
private:
    unsigned char   m_type;
    unsigned char   m_subType;
    unsigned short  m_readLength;
    BOOL            m_readSwapEndian;
};

class StiStdfPIR : public StiStdfRecord
{
public:
    unsigned short GetLength    (void) const {return 2;}
    unsigned char  GetHeadNumber(void) const {return m_headNumber;}
    unsigned char  GetSiteNumber(void) const {return m_siteNumber;}
    void SetHeadNumber (unsigned char in) {m_headNumber = in;}
    void SetSiteNumber (unsigned char in) {m_siteNumber = in;}
    StiStdfPIR ();
	void Serialize(CArchive& ar);
private:
    unsigned char   m_headNumber;
    unsigned char   m_siteNumber;
};

class StiStdfPRR : public StiStdfRecord
{
public:
    unsigned short GetLength        (void) const {return 15;}
    unsigned char  GetHeadNumber    (void) const {return m_headNumber;}
    unsigned char  GetSiteNumber    (void) const {return m_siteNumber;}
             char  GetPartInfo      (void) const {return m_partInformationFlag;}
    unsigned short GetNumberOfTests (void) const {return m_numberOfTests;}
    unsigned short GetHardBin       (void) const {return m_hardwareBinNumber;}
    unsigned short GetSoftBin       (void) const {return m_softwareBinNumber;}
             short GetWaferX        (void) const {return m_waferX;}
             short GetWaferY        (void) const {return m_waferY;}
    unsigned int   GetTestTime      (void) const {return m_testTime;}
    void SetHeadNumber   (unsigned char  in) {m_headNumber = in;}
    void SetSiteNumber   (unsigned char  in) {m_siteNumber = in;}
    void SetPartInfo     (         char  in) {m_partInformationFlag = in;}
    void SetNumberOfTests(unsigned short in) {m_numberOfTests = in;}
    void SetHardBin      (unsigned short in) {m_hardwareBinNumber = in;}
    void SetSoftBin      (unsigned short in) {m_softwareBinNumber = in;}
    void SetWaferX       (         short in) {m_waferX = in;}
    void SetWaferY       (         short in) {m_waferY = in;}
    void SetTestTime     (unsigned int   in) {m_testTime = in;}
    StiStdfPRR ();
	void Serialize(CArchive& ar);
private:
    void EndianSwap (void);
    unsigned char   m_headNumber;
    unsigned char   m_siteNumber;
             char   m_partInformationFlag;
    unsigned short  m_numberOfTests;
    unsigned short  m_hardwareBinNumber;
    unsigned short  m_softwareBinNumber;
             short  m_waferX;
             short  m_waferY;
    unsigned int    m_testTime;
};

class StiStdfPTRLean : public StiStdfRecord
{
public:
    unsigned short GetLength        (void) const;
    unsigned int   GetTestNumber    (void) const {return m_testNumber;}
    unsigned char  GetHeadNumber    (void) const {return m_headNumber;}
    unsigned char  GetSiteNumber    (void) const {return m_siteNumber;}
             char  GetTestFlag      (void) const {return m_testFlag;}
             char  GetParmFlag      (void) const {return m_parmFlag;}
             float GetResult        (void) const {return m_result;}
    void SetTestNumber    (unsigned int   in) {m_testNumber = in;}
    void SetHeadNumber    (unsigned char  in) {m_headNumber = in;}
    void SetSiteNumber    (unsigned char  in) {m_siteNumber = in;}
    void SetTestFlag      (         char  in) {m_testFlag = in;}
    void SetParmFlag      (         char  in) {m_parmFlag = in;}
    void SetResult        (        float  in) {m_result   = in;}
    StiStdfPTRLean ();
	void Serialize(CArchive& ar);
protected:
    void EndianSwap (void);
private:
    unsigned int    m_testNumber;
    unsigned char   m_headNumber;
    unsigned char   m_siteNumber;
             char   m_testFlag;
             char   m_parmFlag;
             float  m_result;
};

class StiStdfPTRFull : public StiStdfPTRLean
{
public:
    unsigned short GetLength        (void) const;
    const CString& GetName          (void) const {return m_name;}
    const CString& GetAlarm         (void) const {return m_alarm;}
             char  GetOptionalFlag  (void) const {return m_optionalFlag;}
             char  GetResultScale   (void) const {return m_resultExponent;}
             char  GetLowLimitScale (void) const {return m_lowLimitExponent;}
             char  GetHighLimitScale(void) const {return m_highLimitExponent;}
             float GetLowLimit      (void) const {return m_lowLimit;}
             float GetHighLimit     (void) const {return m_highLimit;}
    const CString& GetUnits         (void) const {return m_units;}
    void SetName          (const CString& in) {m_name = in;}
    void SetAlarm         (const CString& in) {m_alarm = in;}
    void SetOptionalFlag  (         char  in) {m_optionalFlag = in;}
    void SetResultScale   (         char  in) {m_resultExponent = in;}
    void SetLowLimitScale (         char  in) {m_lowLimitExponent = in;}
    void SetHighLimitScale(         char  in) {m_highLimitExponent = in;}
    void SetLowLimit      (         float in) {m_lowLimit = in;}
    void SetHighLimit     (         float in) {m_highLimit = in;}
    void SetUnits         (const CString& in) {m_units = in;}
    StiStdfPTRFull ();
	void Serialize(CArchive& ar);
private:
    void EndianSwap (void);
    CString         m_name;
    CString         m_alarm;
             char   m_optionalFlag;
             char   m_resultExponent;
             char   m_lowLimitExponent;
             char   m_highLimitExponent;
             float  m_lowLimit;
             float  m_highLimit;
    CString         m_units;
};
class StiStdfFAR : public StiStdfRecord
{
public:
    unsigned short GetLength    (void) const {return 2;}
    unsigned char  GetCpu       (void) const {return m_cpu;}
    unsigned char  GetVersion   (void) const {return m_stdfVersion;}
    void SetCpu     (unsigned char in) {m_cpu = in;}
    void SetVersion (unsigned char in) {m_stdfVersion = in;}
    StiStdfFAR ();
	void Serialize(CArchive& ar);
private:
    unsigned char   m_cpu;
    unsigned char   m_stdfVersion;
};

class StiStdfMIR : public StiStdfRecord
{
public:
    unsigned short GetLength            (void) const;
            CTime  GetSetupTime         (void) const {return m_setupTime;}
            CTime  GetStartTime         (void) const {return m_startTime;}
    unsigned char  GetStationNumber     (void) const {return m_stationNumber;}
             char  GetModeCode          (void) const {return m_modeCode;}
             char  GetRetestCode        (void) const {return m_retestCode;}
             char  GetProtectionCode    (void) const {return m_protectionCode;}
    unsigned short GetBurnInTime        (void) const {return m_burnInTime;}
             char  GetCommandModeCode   (void) const {return m_commandModeCode;}
    const CString& GetLotId             (void) const {return m_lotId;}
    const CString& GetPartType          (void) const {return m_partType;}
    const CString& GetNodeName          (void) const {return m_nodeName;}
    const CString& GetTesterType        (void) const {return m_testerType;}
    const CString& GetJobName           (void) const {return m_jobName;}
    const CString& GetJobRevision       (void) const {return m_jobRevision;}
    const CString& GetSubLotId          (void) const {return m_subLotId;}
    const CString& GetOperatorName      (void) const {return m_operatorName;}
    const CString& GetTestExecType      (void) const {return m_testExecType;}
    const CString& GetTestExecVersion   (void) const {return m_testExecVersion;}
    void SetSetupTime       (const CTime&   in) {m_setupTime = in;}
    void SetStartTime       (const CTime&   in) {m_startTime = in;}
    void SetStationNumber   (unsigned char  in) {m_stationNumber = in;}
    void SetModeCode        (         char  in) {m_modeCode = in;}
    void SetRetestCode      (         char  in) {m_retestCode = in;}
    void SetProtectionCode  (         char  in) {m_protectionCode = in;}
    void SetBurnInTime      (unsigned short in) {m_burnInTime = in;}
    void SetCommandModeCode (         char  in) {m_commandModeCode = in;}
    void SetLotId           (const CString& in) {m_lotId = in;}
    void SetPartType        (const CString& in) {m_partType = in;}
    void SetNodeName        (const CString& in) {m_nodeName = in;}
    void SetTesterType      (const CString& in) {m_testerType = in;}
    void SetJobName         (const CString& in) {m_jobName = in;}
    void SetJobRevision     (const CString& in) {m_jobRevision = in;}
    void SetSubLotId        (const CString& in) {m_subLotId = in;}
    void SetOperatorName    (const CString& in) {m_operatorName = in;}
    void SetTestExecType    (const CString& in) {m_testExecType = in;}
    void SetTestExecVersion (const CString& in) {m_testExecVersion = in;}
    StiStdfMIR ();
	void Serialize(CArchive& ar);
private:
    void EndianSwap (void);
    CTime           m_setupTime;
    CTime           m_startTime;
    unsigned char   m_stationNumber;
    char            m_modeCode;
    char            m_retestCode;
    char            m_protectionCode;
    unsigned short  m_burnInTime;
    char            m_commandModeCode;
    CString         m_lotId;
    CString         m_partType;
    CString         m_nodeName;
    CString         m_testerType;
    CString         m_jobName;
    CString         m_jobRevision;
    CString         m_subLotId;
    CString         m_operatorName; 
    CString         m_testExecType;
    CString         m_testExecVersion;
};

class StiStdfMRR : public StiStdfRecord
{
public:
    unsigned short GetLength             (void) const;
            CTime  GetFinishTime         (void) const {return m_finishTime;}
             char  GetDispositionCode    (void) const {return m_dispositionCode;}
    const CString& GetLotUserDescription (void) const {return m_lotUserDescription;}
    const CString& GetLotExecDescription (void) const {return m_lotExecDescription;}
    void SetFinishTime      (const CTime&   in) {m_finishTime = in;}
    void SetDispositionCode (         char  in) {m_dispositionCode = in;}
    void SetLotUserDescription (const CString& in) {m_lotUserDescription = in;}
    void SetLotExecDescription (const CString& in) {m_lotExecDescription = in;}
    StiStdfMRR ();
	void Serialize(CArchive& ar);
private:
    void EndianSwap (void);
    CTime           m_finishTime;
    char            m_dispositionCode;
    CString         m_lotUserDescription;
    CString         m_lotExecDescription;
};

class StiStdfPCR : public StiStdfRecord
{
public:
    unsigned short GetLength                (void) const;
    unsigned char  GetTestHeadNumber        (void) const {return m_testHeadNumber;}
    unsigned char  GetSiteNumber            (void) const {return m_siteNumber;}
    unsigned int   GetPartsTestedCount      (void) const {return m_partsTestedCount;}
    unsigned int   GetPartsRetestedCount    (void) const {return m_partsRetestedCount;}
    unsigned int   GetPartsAbortedCount     (void) const {return m_partsAbortedCount;}
    unsigned int   GetPartsPassedCount      (void) const {return m_partsPassedCount;}
    unsigned int   GetPartsFunctionalCount  (void) const {return m_partsFunctionalCount;}
    void SetTestHeadNumber        (unsigned char in) {m_testHeadNumber = in;}
    void SetSiteNumber            (unsigned char in) {m_siteNumber = in;}
    void SetPartsTestedCount      (unsigned int  in) {m_partsTestedCount = in;}
    void SetPartsRetestedCount    (unsigned int  in) {m_partsRetestedCount = in;}
    void SetPartsAbortedCount     (unsigned int  in) {m_partsAbortedCount = in;}
    void SetPartsPassedCount      (unsigned int  in) {m_partsPassedCount = in;}
    void SetPartsFunctionalCount  (unsigned int  in) {m_partsFunctionalCount = in;}
    StiStdfPCR ();
	void Serialize(CArchive& ar);
private:
    void EndianSwap (void);
    unsigned char   m_testHeadNumber;
    unsigned char   m_siteNumber;
    unsigned int    m_partsTestedCount;
    unsigned int    m_partsRetestedCount;
    unsigned int    m_partsAbortedCount;
    unsigned int    m_partsPassedCount;
    unsigned int    m_partsFunctionalCount;
};

class StiStdfSDR : public StiStdfRecord
{
public:
    unsigned short GetLength            (void) const;
    unsigned char  GetTestHeadNumber    (void) const {return m_testHeadNumber;}
    unsigned char  GetSiteGroup         (void) const {return m_siteGroup;}
    unsigned char  GetSiteCount         (void) const {return m_siteCount;}
    unsigned char  GetSiteNumber    (int site) const {return m_siteNumbers[site];}
    void SetTestHeadNumber  (unsigned char in) {m_testHeadNumber = in;}
    void SetSiteGroup       (unsigned char in) {m_siteGroup = in;}
    void SetSiteCount       (unsigned char in) {m_siteCount = in;}
    void SetSiteNumber      (int site, unsigned char in) {m_siteNumbers[site] = in;}
    StiStdfSDR ();
	void Serialize(CArchive& ar);
private:
    unsigned char   m_testHeadNumber;
    unsigned char   m_siteGroup;
    unsigned char   m_siteCount;
    unsigned char   m_siteNumbers[MAX_TEST_SITES];
};

class StiStdfSBR : public StiStdfRecord
{
public:
    unsigned short GetLength            (void) const;
    unsigned char  GetTestHeadNumber    (void) const {return m_testHeadNumber;}
    unsigned char  GetSiteNumber        (void) const {return m_siteNumber;}
    unsigned short GetBinNumber         (void) const {return m_binNumber;}
    unsigned int   GetPartsInBin        (void) const {return m_partsInBin;}
             char  GetPassFail          (void) const {return m_passFail;}
    const CString& GetName              (void) const {return m_name;}
    void SetTestHeadNumber  (unsigned char  in) {m_testHeadNumber = in;}
    void SetSiteNumber      (unsigned char  in) {m_siteNumber = in;}
    void SetBinNumber       (unsigned short in) {m_binNumber = in;}
    void SetPartsInBin      (unsigned int   in) {m_partsInBin = in;}
    void SetPassFail        (         char  in) {m_passFail = in;}
    void SetName            (const CString& in) {m_name = in;}
    StiStdfSBR ();
	void Serialize(CArchive& ar);
private:
    void EndianSwap (void);
    unsigned char   m_testHeadNumber;
    unsigned char   m_siteNumber;
    unsigned short  m_binNumber;
    unsigned int    m_partsInBin;
             char   m_passFail;
    CString         m_name;
};

class StiStdfHBR : public StiStdfRecord
{
public:
    unsigned short GetLength            (void) const;
    unsigned char  GetTestHeadNumber    (void) const {return m_testHeadNumber;}
    unsigned char  GetSiteNumber        (void) const {return m_siteNumber;}
    unsigned short GetBinNumber         (void) const {return m_binNumber;}
    unsigned int   GetPartsInBin        (void) const {return m_partsInBin;}
             char  GetPassFail          (void) const {return m_passFail;}
    const CString& GetName              (void) const {return m_name;}
    void SetTestHeadNumber  (unsigned char  in) {m_testHeadNumber = in;}
    void SetSiteNumber      (unsigned char  in) {m_siteNumber = in;}
    void SetBinNumber       (unsigned short in) {m_binNumber = in;}
    void SetPartsInBin      (unsigned int   in) {m_partsInBin = in;}
    void SetPassFail        (         char  in) {m_passFail = in;}
    void SetName            (const CString& in) {m_name = in;}
    StiStdfHBR ();
	void Serialize(CArchive& ar);
private:
    void EndianSwap (void);
    unsigned char   m_testHeadNumber;
    unsigned char   m_siteNumber;
    unsigned short  m_binNumber;
    unsigned int    m_partsInBin;
             char   m_passFail;
    CString         m_name;
};

class DATACORE_API StiStdf : public CObject
{
public:
    UINT GetReadLength (void) const {return m_readRecordLength;}
    BOOL IsReadSwapEndian (void) const {return m_readSwapEndian;}
    StiStdf (StiDataLogList& dataLogList);
    StiStdf (const StiStdf&);
    StiStdf& operator = (const StiStdf&);
    virtual ~StiStdf ();
    static void SkipRecord (CArchive& ar, short length);
    
	void Serialize(CArchive& ar);
private:
    BOOL IsLimitWritten     (int key);
    static int  GetRecordType (unsigned char type, unsigned char subType);
    static short        EndianSwap  (short in) {return (short) EndianSwap ((USHORT) in);}
    static USHORT       EndianSwap  (USHORT in);
    void SerializeFAR       (CArchive& ar);
    void SerializeMIR       (CArchive& ar);
    void SerializeSDR       (CArchive& ar);
    void SerializePCR       (CArchive& ar);
    void SerializePIROut    (CArchive& ar, StiDutRecord& dutRecord);
    void SerializePIRIn     (CArchive& ar);
    void SerializePTROut    (CArchive& ar, UINT siteNumber, StiTestRecord& testRecord);
    void SerializePTROut    (CArchive& ar, UINT siteNumber, StiTestResult& testResult);
    void SerializePTRInFull (CArchive& ar);
    void SerializePTRInLean (CArchive& ar);
    void SerializePRROut    (CArchive& ar, StiDutRecord& dutRecord);
    void SerializePRRIn     (CArchive& ar);
    void SerializeTestData  (CArchive& ar, StiDutRecord& dutRecord, BOOL leanLimitList);
    void SerializeDutData   (CArchive& ar, BOOL leanLimitList);
    void SerializeMRR       (CArchive& ar);
    void SerializeHBRsOut   (CArchive& ar);
    void SerializeHBRIn     (CArchive& ar);
    void SerializeSBRsOut   (CArchive& ar);
    void SerializeSBRIn     (CArchive& ar);
    void SerializeAllRecordsIn (CArchive& ar);
    StiDataLogList& m_dataLog;
    unsigned int m_dutCounter;
    unsigned int m_readRecordLength;
    BOOL    m_readSwapEndian;
    CList<int, int> m_leanKeys;
};
 
#endif
