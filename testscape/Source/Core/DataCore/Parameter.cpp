/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */
//---------------------------------------------------------------------------
// Parameter
// 
// A Parameter object is used by test programs to perform user controlled logic.
// A Device Test Object contains a set of Parameters.
//---------------------------------------------------------------------------

#include "StdAfx.h"
#include "UnitConvert.h"
#include "DataCore.h"
#include "GDataCore.h"
#include "Parameter.h"
#include "TraceMessage.h"
#include "StringTranslate.h"

#define PARAMETER_OBJECT_VERSION 3
// Revision history.
// 1 = original.
// 2 = added String type.   
// 3 = added Units for floats, and a comment field.

StiParameter::StiParameter ()
{
    SetType         (PARMTYPE_BOOL);
	SetIntValue     (0);
	SetFloatValue   (INVALID_FLOAT);
    SetFloatUnits   (U_NULL);
}

StiParameter::StiParameter (const StiParameter& source)
{
    *this = source;
}

StiParameter& StiParameter::operator = (const StiParameter& source)
{
    SetName       (source.GetName());
    SetType       (source.GetType());
    SetIntValue   (source.GetIntValue());
    SetFloatValue (source.GetFloatValue());
    SetFloatUnits (source.GetFloatUnits());
    SetStringValue(source.GetStringValue());
    SetComment    (source.GetComment());
    return *this;
}

StiParameter::~StiParameter ()
{
}

//IMPLEMENT_SERIAL (StiParameter, CObject, 0x0001)
void StiParameter::Serialize(CArchive& ar)
{
	CObject::Serialize(ar);
	if (ar.IsStoring())
	{	// Store
		ar << DATACORE_VERSION + PARAMETER_OBJECT_VERSION;
        ar << GetName();
        ar << GetType();
        ar << GetIntValue();
        ar << GetFloatValue();
        ar << GetStringValue();
        ar << GetFloatUnits();
        ar << GetComment();
	}
	else
	{	// loading
        int version;
        ar >> version;
        if ((version & 0xFFFF0000) > DATACORE_VERSION || (version & 0x0000FFFF) > PARAMETER_OBJECT_VERSION)
            StiGDataCore::MakeFileError ("Parameter", DATACORE_VERSION + PARAMETER_OBJECT_VERSION, version); 
        ar >> m_name;
        ar >> (int&) m_type;
        ar >> m_intValue;
        ar >> m_floatValue;
        if ((version & 0x0000FFFF) > 1)
            ar >> m_stringValue;
        if ((version & 0x0000FFFF) > 2)
        {
            ar >> (int&) m_floatUnits;
            ar >> m_comment;
        }
	}
}

StiParameterList::StiParameterList ()
{
    m_messageList = NULL;
}

StiParameterList::StiParameterList (const StiParameterList& source)
{
    *this = source;
}

StiParameterList& StiParameterList::operator = (const StiParameterList& source)
{
    SetMessageList(source.m_messageList);
    m_list.RemoveAll();
    POSITION position;
    position = source.m_list.GetHeadPosition();
    while (position)
        m_list.AddTail(StiParameter(source.m_list.GetNext(position)));
    return *this;
}

StiParameterList::~StiParameterList ()
{
}

//IMPLEMENT_SERIAL (StiParameterList, CObject, 0x0001)
void StiParameterList::Serialize(CArchive& ar)
{
	CObject::Serialize(ar);
	if (ar.IsStoring())
	{	// Store
	}
	else
	{	// loading
        m_list.RemoveAll();
	}
    m_list.Serialize(ar);
}

void StiParameterList::SaveAs (const CString& testObjectFileName)
{
//------------------------------------------------------------------------------
// Save a text file for mode variables to be used in UNIX.
//------------------------------------------------------------------------------
    if (GetNumberOfParameters())
    {
        CString parmFileName = testObjectFileName;
        parmFileName = parmFileName.Left(parmFileName.ReverseFind('.') + 1) + "var";
        CStdioFile testFile(parmFileName, 
	    	CFile::modeWrite | CFile::modeCreate | CFile::typeText);
        SerializeTextOut(testFile);
    }
}

void StiParameterList::SerializeTextIn (CStdioFile& inFile)
{
//------------------------------------------------------------------------------
// Save a text file for mode variables to be used in UNIX.
//------------------------------------------------------------------------------
    Empty();
    CString line;
    char typeString[64];
    char name[64];
    char valueString[64];
    PARAMETER_TYPE type;
    inFile.ReadString(line);
    StiStringTranslate pTypes(IDS_MV_TYPES, StiGDataCore::GetHInst());
    while (line[0] != '-')
    {
        StiParameter parm;
		if (sscanf(line," %s %s %s", name, typeString, valueString)!=3)
            return;
        type = (PARAMETER_TYPE) pTypes.StringToEnum(typeString, 4);
        if (type != -1)
        {
            parm.SetName(name);
            parm.SetType(type);
   
            if (parm.GetType() == PARMTYPE_BOOL)     // Uses int
                parm.SetIntValue(atoi(valueString));
            else if (parm.GetType() == PARMTYPE_INT)
                parm.SetIntValue(atoi(valueString));
            else if (parm.GetType() == PARMTYPE_FLOAT)
            {
                double value = INVALID_FLOAT;
                sscanf(valueString, "%lf", &value);
                parm.SetFloatValue(value);
            }
            else if (parm.GetType() == PARMTYPE_STRING)
            {
                line = line.Mid(line.Find('"') + 1);
                line = line.Left(line.Find('"'));
                parm.SetStringValue(line);
            }
            AddParameter(parm);
        }
        inFile.ReadString(line);
    }
}

void StiParameterList::SerializeTextOut (CStdioFile& outFile)
{
//------------------------------------------------------------------------------
// Save a text file for mode variables to be used in UNIX.
//------------------------------------------------------------------------------
    if (GetNumberOfParameters())
    {
        CString line;
        CString type;
        CString fill, fill2;
        POSITION position;
        position = m_list.GetHeadPosition();
        while (position)
        {
            const StiParameter parm = m_list.GetNext(position);
            type = StiGDataCore::LoadCString(IDS_MV_TYPES + parm.GetType());
            fill  = StiGDataCore::LoadCString(IDS_MV_FILL);
            fill2 = StiGDataCore::LoadCString(IDS_MV_FILL);
            int fillLength = 31 - parm.GetName().GetLength();
            if (fillLength >= 0)
                fill = fill.Left(fillLength);

            if (parm.GetType() == PARMTYPE_BOOL)     // Uses int
                line.Format(StiGDataCore::LoadCString(IDS_MV_BOOL),  parm.GetName(), fill, type, parm.GetIntValue());
            else if (parm.GetType() == PARMTYPE_INT)
                line.Format(StiGDataCore::LoadCString(IDS_MV_INT),   parm.GetName(), fill, type, parm.GetIntValue());
            else if (parm.GetType() == PARMTYPE_FLOAT)
                line.Format(StiGDataCore::LoadCString(IDS_MV_FLOAT), parm.GetName(), fill, type, parm.GetFloatValue());
            else if (parm.GetType() == PARMTYPE_STRING)
                line.Format(StiGDataCore::LoadCString(IDS_MV_STRING),parm.GetName(), fill, type, parm.GetStringValue());
            outFile.WriteString(line);
        }
    }
}

template <> void AFXAPI SerializeElements <StiParameter> ( CArchive& ar, StiParameter* pParameters, int nCount )
{
    for ( int i = 0; i < nCount; i++, pParameters++ )
        pParameters->Serialize( ar );
}

int  StiParameterList::AddParameter (const CString& name)
{
    StiParameter newParameter;
    newParameter.SetName (name);

    return AddParameter (newParameter);
}

void StiParameterList::RemoveParameter(int index)
{
    POSITION pos = m_list.FindIndex(index);
    if (pos)
        m_list.RemoveAt(pos);
}

void StiParameterList::SwapParameters (int index1, int index2)
{   // General purpose swap, used to move up/down.
    if (index1 >= 0 && index1 < m_list.GetCount() && 
        index2 >= 0 && index2 < m_list.GetCount())
    {
        POSITION pos1 = m_list.FindIndex(index1);
        POSITION pos2 = m_list.FindIndex(index2);
        if (pos1 && pos2)
        {
            StiParameter temp = m_list.GetAt(pos1);
            m_list.GetAt(pos1) = m_list.GetAt(pos2);
            m_list.GetAt(pos2) = temp;
        }
    }
}

int  StiParameterList::AddParameter (StiParameter& newParm)
{   // Do not allow duplicates.  Modify name if found.
    BOOL found = FALSE;
    POSITION pos = m_list.GetHeadPosition();
    while (pos && ! found)
    {
        StiParameter& parm = m_list.GetNext(pos);
        if (parm.GetName() == newParm.GetName())
        {
            found = TRUE;
            parm = newParm;
        }
    }
    if (! found)
        m_list.AddTail(newParm);
    return m_list.GetCount();
}

BOOL StiParameterList::ParameterExists (const char* name)
{
    POSITION position;
    position = m_list.GetHeadPosition();
    while (position)
        if (m_list.GetNext(position).GetName() == name)
            return TRUE;
    return FALSE;
}

StiParameter& StiParameterList::GetParameter (const char* name)
{
    POSITION position;
    position = m_list.GetHeadPosition();
    while (position)
    {
        if (m_list.GetAt(position).GetName() == name)
            return m_list.GetAt(position);
        m_list.GetNext(position);
    }

    CString message;
    message.Format(StiGDataCore::LoadCString(IDS_PM_ERROR2), name);
    MakeTraceMessage(message);
    return m_badParameter;
}

StiParameter& StiParameterList::GetParameter (int index)
{
    if (index >= m_list.GetCount())
    {
        CString message;
        message.Format(StiGDataCore::LoadCString(IDS_PM_ERRORS), index, m_list.GetCount());
        MakeTraceMessage(message);
        return m_badParameter;
    }
    return m_list.GetAt(m_list.FindIndex (index));
}

void StiParameterList::MakeTraceMessage(const CString& messageText)
{
    if (m_messageList)
    {
        StiTraceMessage message;
        message.SetMessage(messageText);
        message.SetModule("Data Core");
        message.SetObjectId("Parameter List");
        message.SetType(MESSAGE_TYPE_ERROR);
        m_messageList->AddMessage(message);
    }
}

