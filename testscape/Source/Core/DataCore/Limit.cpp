//
// Copyright (c) 2000 StepTech Inc.
// All Rights Reserved
//
//---------------------------------------------------------------------------
// Test Limit
// 
// Each Test Function in a sequence has a list of limits.  Each entry in the 
// list contains a set of min values, set of max values, unit enumeration, 
// and a comment.  Each limit has a name and index used to access the Limit 
// within the list.
//---------------------------------------------------------------------------

#include "StdAfx.h"
#include "DataCore.h"
#include "GDataCore.h"
#include "TraceMessage.h"
#include "Limit.h"

#define LIMIT_OBJECT_VERSION 2
// Revision history.
// 1 = original.
// 2 = added fail bin number.

double StiLimit::GetMaximum (void) const 
{
    return StiUnitConvert::ConvertToUser(m_maximum, m_units);
}

void StiLimit::SetMaximum (double in) 
{
    m_maximum = StiUnitConvert::ConvertToBase(in, m_units);
}

double StiLimit::GetMinimum (void) const 
{
    return StiUnitConvert::ConvertToUser(m_minimum, m_units);
}

void StiLimit::SetMinimum (double in)
{
    m_minimum = StiUnitConvert::ConvertToBase(in, m_units);
}

void StiLimit::SetUnits (STI_UNITS in) 
{
    STI_UNITS baseUnits = StiUnitConvert::FindBaseFromUserUnits(in);
    m_units = baseUnits;
}

double StiLimit::GetDisplayMaximum (void) const 
{
    STI_UNITS units = m_units;
    if (m_displayUnits != U_NULL)
        units = m_displayUnits;
    return StiUnitConvert::ConvertToUser(m_maximum, units);
}

void StiLimit::SetDisplayMaximum (double in) 
{
    STI_UNITS units = m_units;
    if (m_displayUnits != U_NULL)
        units = m_displayUnits;
    m_maximum = StiUnitConvert::ConvertToBase(in, units);
}

double StiLimit::GetDisplayMinimum (void) const 
{
    STI_UNITS units = m_units;
    if (m_displayUnits != U_NULL)
        units = m_displayUnits;
    return StiUnitConvert::ConvertToUser(m_minimum, units);
}

void StiLimit::SetDisplayMinimum (double in) 
{
    STI_UNITS units = m_units;
    if (m_displayUnits != U_NULL)
        units = m_displayUnits;
    m_minimum = StiUnitConvert::ConvertToBase(in, units);
}

STI_UNITS StiLimit::GetDisplayUnits (void) const 
{
    STI_UNITS units = m_units;
    if (m_displayUnits != U_NULL)
        units = m_displayUnits;
    return units;
}

CString StiLimit::MakeFloatString(double value)
{
//------------------------------------------------------------------------------
// Create a string from a floating point number.
//------------------------------------------------------------------------------
    char buf [128];
    double absValue = value;
    if (absValue < 0.0)
        absValue = - absValue;
    if (value == INVALID_FLOAT || value == OLD_INVALID_FLOAT)
        strcpy (buf, "******");
    else if ((absValue > 1.0e-5 && absValue < 1.0e+6) || value == 0.0)
        sprintf (buf, "%7.6lf", value);
	else
        sprintf (buf, "%7.6le", value);
    return (buf);
}

CString StiLimit::MakeValueString(double value, STI_UNITS units)
{
    CString valueString;
    if (value == INVALID_FLOAT || value == OLD_INVALID_FLOAT)
        valueString = MakeFloatString (value);
    else
    {
        char buf[32];
        CString unitString;
        double epsilon = 0.005;
        if (value < 0)
            epsilon = - 0.005;

        switch (units)
        {
        case U_SEPARATOR:
            valueString = "_____________";
            break;
        case U_INT:
            valueString = "";
            valueString += _itoa((int) (value + epsilon), buf, 10);
            break;
        case U_HEX16:
            sprintf(buf, "0x%04X", (unsigned short)(value + epsilon));
            valueString = buf;
            break;
        case U_HEX32:
            sprintf(buf, "0x%08X", (unsigned int)(value + epsilon));
            valueString = buf;
            break;
        case U_BOOL:
            valueString = "FALSE";
            if (value)
                valueString = "TRUE";
            break;
        case U_OC:
            valueString = "OPENED";
            if (value)
                valueString = "CLOSED";
            break;
        case U_CO:
            valueString = "CLOSED";
            if (value)
                valueString = "OPENED";
            break;
        default:
            valueString = MakeFloatString (value);
            break;
        }
    }
    return valueString;
}

CString StiLimit::GetLongUnitString (STI_UNITS units, BOOL translateFormatUnits)
{
    if (translateFormatUnits || units < U_INT)
        return StiGDataCore::LoadCString(IDS_UOML + units);
    else
        return CString (" ");
}

CString StiLimit::GetShortUnitString (STI_UNITS units, BOOL translateFormatUnits)
{
    if (translateFormatUnits || units < U_INT)
        return StiGDataCore::LoadCString(IDS_UOMS + units);
    else
        return CString (" ");
}

STI_UNITS StiLimit::GetUnitFromShortString (const CString& string)
{
//------------------------------------------------------------------------------
// Search the string table for the desired string.  Does not exceed the last enum
// defined by maxEntries.  
//------------------------------------------------------------------------------
    if (string.GetLength() > 0)
    {
        int i;
        for (i = 0 ; i < 256 ; i++)
            if (string.Compare (StiGDataCore::LoadCString (IDS_UOMS + i)) == 0)
                return (STI_UNITS) i;
        }
    return U_NULL;
}

STI_UNITS StiLimit::GetUnitFromLongString (const CString& string)
{
//------------------------------------------------------------------------------
// Search the string table for the desired string.  Does not exceed the last enum
// defined by maxEntries.  
//------------------------------------------------------------------------------
    if (string.GetLength() > 0)
    {
        int i;
        for (i = 0 ; i < 256 ; i++)
            if (string.Compare (StiGDataCore::LoadCString (IDS_UOML + i)) == 0)
                return (STI_UNITS) i;
    }
    return U_NULL;
}

StiLimit::StiLimit ()
{
    m_units     = U_NULL;
    m_displayUnits = U_NULL;
    m_maximum   = INVALID_FLOAT;
    m_minimum   = INVALID_FLOAT;
    m_failBin   = 0;
    SetTestNumber(AUTONUM);
    m_testRecordKey = -1;
}

StiLimit::StiLimit (const StiLimit& source)
{
    *this = source;
}

StiLimit& StiLimit::operator = (const StiLimit& source)
{
    SetName     (source.GetName());
    m_units     = source.m_units;   // Bypass conversions.
    m_displayUnits = source.m_displayUnits;
    m_maximum   = source.m_maximum;
    m_minimum   = source.m_minimum;
    SetTestNumber(source.GetTestNumber());
    SetFailBin  (source.GetFailBin());
    SetComment  (source.GetComment());
    m_testRecordKey = source.m_testRecordKey;
    return *this;
}

StiLimit::~StiLimit ()
{
}

BOOL StiLimit::operator == (StiLimit& source)
{
    if (GetName()       == source.GetName()         &&
        GetComment()    == source.GetComment()      &&
        GetTestNumber() == source.GetTestNumber()   &&
        GetFailBin()    == source.GetFailBin()      &&
        GetMaximum()    == source.GetMaximum()      &&
        GetMinimum()    == source.GetMinimum()      &&  
        GetUnits()      == source.GetUnits()        &&         
        GetDisplayUnits() == source.GetDisplayUnits())
        return TRUE;
    else
        return FALSE;
}

//IMPLEMENT_SERIAL (StiLimit, CObject, 0x0001)
void StiLimit::Serialize(CArchive& ar)
{   // Device test object.
	CObject::Serialize(ar);
    int spare = 0;
	if (ar.IsStoring())
	{	// Store
        ar << DATACORE_VERSION + LIMIT_OBJECT_VERSION;
        ar << GetName();
        ar << m_maximum;   // Bypass conversions
        ar << m_minimum;
        ar << m_units;
        ar << m_displayUnits;
        ar << GetTestRecordKey();
        ar << spare;
        ar << spare;
        ar << spare;
        ar << GetTestNumber();
        ar << GetComment();
        ar << GetFailBin();
	}
	else
	{	// loading
        int version;
        ar >> version;
        if ((version & 0xFFFF0000) > DATACORE_VERSION || (version & 0x0000FFFF) > LIMIT_OBJECT_VERSION)
            StiGDataCore::MakeFileError ("Limit", DATACORE_VERSION + LIMIT_OBJECT_VERSION, version); 
        ar >> m_name;
        ar >> m_maximum;
        ar >> m_minimum;
        ar >> (int&) m_units;       // STI_UNITS
        ar >> (int&) m_displayUnits;
        ar >> m_testRecordKey;
        ar >> spare;
        ar >> spare;
        ar >> spare;
        ar >> m_testNumber;
        ar >> m_comment;
        if ((version & 0x0000FFFF) > 1)
            ar >> m_failBin;
	}
}

void StiLimit::SerializeOldDLog(CArchive& ar)
{
	CObject::Serialize(ar);
    int spare = 0;
	if (ar.IsStoring())
	{	// Store
        ar << DATACORE_VERSION + LIMIT_OBJECT_VERSION;
        ar << GetName();
        ar << m_maximum;   // Bypass conversions
        ar << m_minimum;
        ar << m_units;
        ar << m_displayUnits;
        ar << GetTestRecordKey();
        ar << spare;
        ar << spare;
        ar << spare;
        ar << GetTestNumber();
        ar << GetComment();
        ar << GetFailBin();
	}
	else
	{	// loading
        int version;
        ar >> version;
        if ((version & 0xFFFF0000) > DATACORE_VERSION || (version & 0x0000FFFF) > LIMIT_OBJECT_VERSION)
            StiGDataCore::MakeFileError ("Limit", DATACORE_VERSION + LIMIT_OBJECT_VERSION, version); 
        ar >> m_name;
        ar >> m_maximum;
        ar >> m_minimum;
        ar >> (int&) m_units;       // STI_UNITS
        ar >> (int&) m_displayUnits;
        ar >> m_testRecordKey;
        ar >> spare;
        ar >> spare;
        ar >> spare;
        ar >> m_testNumber;
        ar >> m_comment;
        if ((version & 0x0000FFFF) > 1)
            ar >> m_failBin;
	}
}

void StiLimit::SerializeDLog(CArchive& ar)
{
	CObject::Serialize(ar);
	if (ar.IsStoring())
	{	// Store
        ar << (short) LIMIT_OBJECT_VERSION;
        ar << GetName();
        ar << GetComment();
        ar << m_maximum;   // Bypass conversions
        ar << m_minimum;
        ar << (short) m_units;
        ar << (short) m_displayUnits;
        ar << GetTestNumber();
        ar << GetTestRecordKey();
	}
	else
	{	// loading
        short version;
        ar >> version;
        if (version > LIMIT_OBJECT_VERSION)
            StiGDataCore::MakeFileError ("Limit", DATACORE_VERSION + LIMIT_OBJECT_VERSION, version); 
        ar >> m_name;
        ar >> m_comment;
        ar >> m_maximum;
        ar >> m_minimum;
        ar >> (short&) m_units;       // STI_UNITS
        ar >> (short&) m_displayUnits;
        ar >> m_testNumber;
        ar >> m_testRecordKey;
	}
}

void StiLimit::SerializeComm(CArchive& ar)
{   // Non-persisent communications format
    SerializeDLog(ar);
}

StiLimitList::StiLimitList ()
{
    m_badLimit.SetName("Error");
    m_messageList = NULL;
    m_lastKnownPosition = NULL;
}

StiLimitList::StiLimitList (const StiLimitList& source)
{
    *this = source;
}

StiLimitList& StiLimitList::operator = (const StiLimitList& source)
{
    SetMessageList(source.m_messageList);
    m_badLimit = source.m_badLimit;
    m_list.RemoveAll();
    POSITION position;
    position = source.m_list.GetHeadPosition();
    while (position)
        m_list.AddTail(StiLimit(source.m_list.GetNext(position)));
    return *this;
}

StiLimitList::~StiLimitList ()
{
}

//IMPLEMENT_SERIAL (StiLimitList, CObject, 0x0001)
void StiLimitList::Serialize(CArchive& ar)
{
	CObject::Serialize(ar);
	if (ar.IsLoading())
    {
        m_list.RemoveAll();
        m_lastKnownPosition = NULL;
    }
    m_list.Serialize(ar);
}

template <> void AFXAPI SerializeElements <StiLimit> ( CArchive& ar, StiLimit* pLimits, int nCount )
{
    for ( int i = 0; i < nCount; i++, pLimits++ )
        pLimits->Serialize( ar );
}

int  StiLimitList::AddLimit (CString& name, double min, double max)
{
    StiLimit newLimit;
    newLimit.SetName   (name);
    newLimit.SetMinimum(min);
    newLimit.SetMaximum(max);

    return AddLimit(newLimit);
}

int  StiLimitList::AddLimit (StiLimit& newLimit)
{
    m_list.AddTail(newLimit);
    return m_list.GetCount();
}

void StiLimitList::RemoveLimit(int index)
{
    POSITION pos = m_list.FindIndex(index);
    if (pos)
        m_list.RemoveAt(pos);
}

void StiLimitList::SwapLimits (int index1, int index2)
{   // General purpose swap, used to move up/down.
    if (index1 >= 0 && index1 < m_list.GetCount() && 
        index2 >= 0 && index2 < m_list.GetCount())
    {
        POSITION pos1 = m_list.FindIndex(index1);
        POSITION pos2 = m_list.FindIndex(index2);
        if (pos1 && pos2)
        {
            StiLimit temp = m_list.GetAt(pos1);
            m_list.GetAt(pos1) = m_list.GetAt(pos2);
            m_list.GetAt(pos2) = temp;
        }
    }
}

POSITION StiLimitList::FindLimit (UINT key)
{
    ASSERT (key != -1);
//    POSITION position = NULL;
    POSITION position = m_lastKnownPosition;
    if (position)
    {
        if (m_list.GetNext(position).GetTestRecordKey() == key)
            return m_lastKnownPosition;
        if (position)
            if (m_list.GetAt(position).GetTestRecordKey() == key)
            {
                m_lastKnownPosition = position;
                return position;
            }
    }

    position = m_list.GetHeadPosition();
    m_lastKnownPosition = NULL;
    while (position)
    {
        m_lastKnownPosition = position;
        if (m_list.GetNext(position).GetTestRecordKey() == key)
            return m_lastKnownPosition;
    }
    ASSERT (FALSE);
    return m_lastKnownPosition;
}

POSITION StiLimitList::FindOrAddLimit (StiLimit& limit)
{
    if (m_leanLimitList)
    {
        POSITION position = m_lastKnownPosition;
        if (position)
        {
            if (m_list.GetNext(position).GetTestRecordKey() == limit.GetTestRecordKey())
                return m_lastKnownPosition;
            if (position)
                if (m_list.GetAt(position).GetTestRecordKey() == limit.GetTestRecordKey())
                {
                    m_lastKnownPosition = position;
                    return position;
                }
        }

        position = m_list.GetHeadPosition();
        m_lastKnownPosition = NULL;
        while (position)
        {
            m_lastKnownPosition = position;
            if (m_list.GetNext(position).GetTestRecordKey() == limit.GetTestRecordKey())
                return m_lastKnownPosition;
        }
    }
    m_lastKnownPosition = m_list.AddTail(limit);
    return m_lastKnownPosition;
}

StiLimit& StiLimitList::GetLimit (const CString& limitName)
{
    POSITION position = m_list.GetHeadPosition();
    while (position)
    {
        StiLimit& limit = m_list.GetNext(position);
        if (limit.GetName() == limitName)
            return limit;
    }

    CString message;
    message.Format(StiGDataCore::LoadCString(IDS_LL_ERROR2), limitName);
    MakeTraceMessage(message);
    return m_badLimit;
}

StiLimit& StiLimitList::GetLimit (int index)
{
    if (index >= m_list.GetCount())
    {
        CString message;
        message.Format(StiGDataCore::LoadCString(IDS_LL_ERRORS), index, m_list.GetCount());
        MakeTraceMessage(message);
        return m_badLimit;
    }
    return m_list.GetAt(m_list.FindIndex (index));
}

void StiLimitList::Empty()
{
    m_list.RemoveAll();
    m_lastKnownPosition = NULL;
}

void StiLimitList::MakeTraceMessage(const CString& messageText)
{
    if (m_messageList)
    {
        StiTraceMessage message;
        message.SetMessage(messageText);
        message.SetModule("Data Core");
        message.SetObjectId("Limit List");
        message.SetType(MESSAGE_TYPE_ERROR);
        m_messageList->AddMessage(message);
    }
}



BOOL StiLimitList::LimitExists (const char* name)
{
    POSITION position;
    position = m_list.GetHeadPosition();
    while (position)
        if (m_list.GetNext(position).GetName() == name)
            return TRUE;
    return FALSE;
}