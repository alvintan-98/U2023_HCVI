//
// Copyright (c) 2000 StepTech Inc.
// All Rights Reserved
//
//---------------------------------------------------------------------------
// OEM Tester Flash and EEProm header information.
// Used by boxes and test head boards.
//---------------------------------------------------------------------------
// Version History:
// 20110414 : Switch from memcpy() to strncpy(),
//            to avoid reading past the end of the input string.

#ifndef Flash_H
#define Flash_H

#include "GOemTester.h"
#include "Source/IDrivers/Inventory/InventoryEntry.h"

#define STRINGSIZE  8
#define STAMPSIZE  20
#define VERSIONSIZE 2

#ifdef __cplusplus // Required for Solaris compatibility

class StiHeaderCore
{
public:
    //-------------------- 'get' or 'set' functions--------------
    const char*  GetCompany (void) const {return m_key;}
    void SetCompany (const char* in) {_SetValue (m_key, in, sizeof(m_key)/* STRINGSIZE */);}
    const char*  GetSerialNumber (void) const {return m_serialNumber;}
    void SetSerialNumber (const char* in) {_SetValue (m_serialNumber, in, sizeof(m_serialNumber)/* STRINGSIZE */);}
    const char*  GetSerialAlpha (void) const {return m_serialAlpha;}
    void SetSerialAlpha (const char* in) {_SetValue (m_serialAlpha, in, sizeof(m_serialAlpha)/* VERSIONSIZE */);}	
    const char*  GetPartNumber (void) const {return m_partNumber;}
    void SetPartNumber (const char* in) {_SetValue (m_partNumber, in, sizeof(m_partNumber)/* STRINGSIZE */);}
    const char*  GetBoardVersion (void) const {return m_boardVersion;}
    void SetBoardVersion (const char* in) {_SetValue (m_boardVersion, in, sizeof(m_boardVersion)/* VERSIONSIZE */);}
    const char*  GetBoardRevision (void) const {return m_boardRevision;}
    void SetBoardRevision (const char* in) {_SetValue (m_boardRevision, in, sizeof(m_boardRevision)/* VERSIONSIZE */);}
    const char*  GetTimeStamp (void) const {return m_timeStamp;}
    //spr:161388 - Klocwork (ABV.MEMBER)
    void SetTimeStamp (const char* in) {_SetValue (m_timeStamp, in, sizeof(m_timeStamp)/* STAMPSIZE-VERSIONSIZE */);}
    void Init();
    StiHeaderCore ();
    StiHeaderCore (const StiHeaderCore&);
    StiHeaderCore& operator = (const StiHeaderCore&);
    ~StiHeaderCore ();
    BOOL operator == (const StiHeaderCore&);
    BOOL operator != (const StiHeaderCore&);

	// Serialization support items
//	DECLARE_SERIAL(StiHeaderCore)
	void Serialize(CArchive& ar);
private:
    void _SetValue(char *s, const char *d, size_t n);

    STEPREG m_format;       // for versions of serial EEProm format.
    char    m_key[STRINGSIZE];
    STEPREG m_padding0;     // Provides zero termination.
    char    m_partNumber[STRINGSIZE];
    STEPREG m_padding1;     // Provides zero termination.
    char    m_boardVersion[VERSIONSIZE];
    STEPREG m_padding2;
    char    m_boardRevision[VERSIONSIZE];
    STEPREG m_padding3;
    char    m_serialNumber[STRINGSIZE];
    STEPREG m_padding4; 
    char    m_timeStamp[STAMPSIZE-VERSIONSIZE];
    STEPREG m_padding5;
	//extra alpha character for hf support
    char    m_serialAlpha[VERSIONSIZE];
};

class INVENTORY_API StiFlashHeader
{
    public:										
    //-------------------- 'get' or 'set' functions--------------
    const char*  GetCompany (void) const {return m_core.GetCompany();}
    void SetCompany (const char* in) {m_core.SetCompany (in);}
    const char*  GetSerialNumber (void) const {return m_core.GetSerialNumber();}
    void SetSerialNumber (const char* in) {m_core.SetSerialNumber(in);}
    const char*  GetSerialAlpha (void) const {return m_core.GetSerialAlpha();}
    void SetSerialAlpha (const char* in) {m_core.SetSerialAlpha(in);}
    const char*  GetPartNumber (void) const {return m_core.GetPartNumber();}
    void SetPartNumber (const char* in) {m_core.SetPartNumber(in);}
    const char*  GetBoardVersion (void) const {return m_core.GetBoardVersion();}
    void SetBoardVersion (const char* in) {m_core.SetBoardVersion(in);}
    const char*  GetBoardRevision (void) const {return m_core.GetBoardRevision();}
    void SetBoardRevision (const char* in) {m_core.SetBoardRevision(in);}
    const char*  GetTimeStamp (void) const {return m_core.GetTimeStamp();}
    void SetTimeStamp (const char* in) {m_core.SetTimeStamp(in);}
	int  GetHeaderSize (void) const {return sizeof (m_core) / sizeof (unsigned short);}
    StiFlashHeader ();
    StiFlashHeader (const StiFlashHeader&);
    StiFlashHeader& operator = (const StiFlashHeader&);
    ~StiFlashHeader ();
    void Init();
    BOOL operator == (const StiFlashHeader&);
    BOOL operator != (const StiFlashHeader&);
	void DoEndianTranslation();

	// Serialization support items
//	DECLARE_SERIAL(StiFlastHeader)
	void Serialize(CArchive& ar);
private:
    StiHeaderCore m_core;
    STEPREG m_ioArray[64 - sizeof(StiHeaderCore) / sizeof(unsigned short)];
};

#endif // __cplusplus

#endif
