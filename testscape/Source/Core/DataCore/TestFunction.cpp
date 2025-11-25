/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */
//---------------------------------------------------------------------------
// Test Function in a Sequence
// 
// A Test Function represents one test function within a sequence of test   
// functions.  A test function groups parameters and limits.
//---------------------------------------------------------------------------

#include "StdAfx.h"
#include "DataCore.h"
#include "GDataCore.h"
#include "TestFunction.h"
#include "TraceMessage.h"
#include "StringTranslate.h"

void StiTestFunction::MakeTraceMessage(const CString& messageText)
{
    if (m_messageList)
    {
        StiTraceMessage message;
        message.SetMessage(messageText);
        message.SetModule("Data Core");
        message.SetObjectId("Test Function");
        message.SetType(MESSAGE_TYPE_ERROR);
        m_messageList->AddMessage(message);
    }
}

StiParameter& StiTestFunction::GetParameter (int index)
{
    if (index >= m_parameters.GetNumberOfParameters())
    {
        CString message;
        message.Format(StiGDataCore::LoadCString(IDS_TF_ERRORS), index, m_parameters.GetNumberOfParameters());
        MakeTraceMessage(message);
        return m_badParameter;
    }

    return m_parameters.GetParameter(index);
}

StiLimit& StiTestFunction::GetLimit (int index)
{
    if (index >= m_limits.GetNumberOfLimits())
    {
        CString message;
        message.Format(StiGDataCore::LoadCString(IDS_TF_ERROR2), index, m_limits.GetNumberOfLimits());
        MakeTraceMessage(message);
        return m_badLimit;
    }

    return m_limits.GetLimit(index);
}

StiTestFunction::StiTestFunction ()
{
    m_badLimit.SetName("Error");
    m_badParameter.SetName("Error");
    m_messageList = NULL;
    m_enabled = TRUE;
    return;
}

StiTestFunction::StiTestFunction (const CString& name)
{
    m_messageList = NULL;
    m_enabled = TRUE;
    SetName (name);
    return;
}

StiTestFunction::StiTestFunction (const StiTestFunction& source)
{
    *this = source;
    return;
}

StiTestFunction& StiTestFunction::operator = (const StiTestFunction& source)
{
    SetName        (source.GetName());
    SetDescription (source.GetDescription());
    SetNotes       (source.GetNotes());
    SetEnabled     (source.GetEnabled());
    SetMessageList (source.m_messageList);
    m_parameters   = source.m_parameters;
    m_limits       = source.m_limits;
    m_badLimit     = source.m_badLimit;
    m_badParameter = source.m_badParameter;
    return *this;
}

#define TEST_FUNCTION_OBJECT_VERSION 2

StiTestFunction::~StiTestFunction ()
{
}

//IMPLEMENT_SERIAL (StiTestFunction, CObject, 0x0001)
void StiTestFunction::Serialize(CArchive& ar)
{
	CObject::Serialize(ar);
	if (ar.IsStoring())
	{	// Store
        ar << DATACORE_VERSION + TEST_FUNCTION_OBJECT_VERSION;
        ar << GetName();
        ar << GetDescription();
        ar << GetNotes();
        ar << GetEnabled();
	}
	else
	{	// loading
        int version;
        ar >> version;
        if ((version & 0xFFFF0000) > DATACORE_VERSION || (version & 0x0000FFFF) > TEST_FUNCTION_OBJECT_VERSION)
            StiGDataCore::MakeFileError ("Test Function", DATACORE_VERSION + TEST_FUNCTION_OBJECT_VERSION, version); 
        ar >> m_name;
        if ((version & 0x0000FFFF) > 1)
        {
            ar >> m_description;
            ar >> m_notes;
        }
        ar >> m_enabled;
	}
    m_parameters.Serialize(ar);
    m_limits.Serialize(ar);
}

StiTestSequence::StiTestSequence ()
{
    m_messageList = NULL;
    m_badLimit.SetName("Error");
    m_badTestFunction.SetName("Error");
    m_badTestFunction.SetEnabled(FALSE);
}

StiTestSequence::StiTestSequence (const StiTestSequence& source)
{
    *this = source;
}

StiTestSequence& StiTestSequence::operator = (const StiTestSequence& source)
{
    SetMessageList(source.m_messageList);
    m_badLimit = source.m_badLimit;
    m_badTestFunction = source.m_badTestFunction;
    m_list.RemoveAll();
    POSITION position;
    position = source.m_list.GetHeadPosition();
    while (position)
        m_list.AddTail(StiTestFunction(source.m_list.GetNext(position)));
    return *this;
}

StiTestSequence::~StiTestSequence ()
{
}

//IMPLEMENT_SERIAL (StiTestSequence, CObject, 0x0001)
void StiTestSequence::Serialize(CArchive& ar)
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
  	if (ar.IsStoring())
	{
	}
	else
	{   // copy messageList pointers to all elements.
        POSITION position;
        position = m_list.GetHeadPosition();
        while (position)
            m_list.GetNext(position).SetMessageList (m_messageList);
	}
}

template <> void AFXAPI SerializeElements <StiTestFunction> ( CArchive& ar, StiTestFunction* pTestFunctions, int nCount )
{
    for ( int i = 0; i < nCount; i++, pTestFunctions++ )
        pTestFunctions->Serialize( ar );
}

void StiTestSequence::SerializeTextIn (CStdioFile& inFile)
{
//------------------------------------------------------------------------------
// Save a text file for enabled test function and append it to the mode variables.
// To be used in UNIX.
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
        StiTestFunction parm;
		if (sscanf(line," %s %s %s", name, typeString, valueString)!=3)
            return;
        type = (PARAMETER_TYPE) pTypes.StringToEnum(typeString, 4);
        if (type == PARMTYPE_BOOL)
        {
            parm.SetName(name);
            parm.SetEnabled(atoi(valueString));
            AddTestFunction(parm);
        }
        inFile.ReadString(line);
    }
}

void StiTestSequence::SerializeTextOut (CStdioFile& outFile)
{
//------------------------------------------------------------------------------
// Save a text file for enabled test function and append it to the mode variables.
// To be used in UNIX.
//------------------------------------------------------------------------------
    if (GetNumberOfTestFunctions())
    {
        CString line;
        CString type;
        CString fill;
        POSITION position;
        position = m_list.GetHeadPosition();
        while (position)
        {
            const StiTestFunction parm = m_list.GetNext(position);
            type = StiGDataCore::LoadCString(IDS_MV_TYPES + PARMTYPE_BOOL);
            fill = StiGDataCore::LoadCString(IDS_MV_FILL);
            int fillLength = 31 - parm.GetName().GetLength();
            if (fillLength >= 0)
                fill = fill.Left(fillLength);

            line.Format(StiGDataCore::LoadCString(IDS_MV_BOOL), parm.GetName(), fill, type, parm.GetEnabled());
            outFile.WriteString(line);
        }
    }
}

BOOL  StiTestSequence::AddTestFunction (const CString& name)
{
    StiTestFunction newTestFunction;
    newTestFunction.SetName (name);

    return AddTestFunction (newTestFunction);
}

void StiTestSequence::RemoveTestFunction(int index)
{
    POSITION pos = m_list.FindIndex(index);
    if (pos)
        m_list.RemoveAt(pos);
}

void StiTestSequence::SwapTestFunctions (int index1, int index2)
{   // General purpose swap, used to move up/down.
    if (index1 >= 0 && index1 < m_list.GetCount() && 
        index2 >= 0 && index2 < m_list.GetCount())
    {
        POSITION pos1 = m_list.FindIndex(index1);
        POSITION pos2 = m_list.FindIndex(index2);
        if (pos1 && pos2)
        {
            StiTestFunction temp = m_list.GetAt(pos1);
            m_list.GetAt(pos1) = m_list.GetAt(pos2);
            m_list.GetAt(pos2) = temp;
        }
    }
}

StiParameter& StiTestSequence::GetParameter (const CString& name, const CString& parm)  
{
    return GetTestFunction(name).GetParameter(parm);
}

StiParameter& StiTestSequence::GetParameter (int index, int parm)  
{
    return GetTestFunction(index).GetParameter(parm);
}

StiLimit& StiTestSequence::GetLimit (const CString& testName, const CString& limitName)
{
    POSITION position;
    position = m_list.GetHeadPosition();
    while (position)
    {
        if (m_list.GetAt(position).GetName() == testName)
            return m_list.GetAt(position).GetLimit(limitName);
        m_list.GetNext(position);
    }

    CString message;
    message.Format(StiGDataCore::LoadCString(IDS_DTO_ERROR2), testName, limitName);
    MakeTraceMessage(message);
    return m_badLimit;
}

StiLimit& StiTestSequence::GetLimit (int index, int limit) 
{
    return GetTestFunction(index).GetLimit(limit);
}

BOOL  StiTestSequence::AddTestFunction (StiTestFunction& newFunc)
{   // Allow duplicates, indicate it.
    BOOL found = FALSE;
    POSITION pos = m_list.GetHeadPosition();
    while (pos && ! found)
    {
        StiTestFunction& func = m_list.GetNext(pos);
        if (func.GetName() == newFunc.GetName())
            found = TRUE;
    }
    m_list.AddTail(newFunc);
    return found;
}

BOOL StiTestSequence::TestFunctionExists (const char* name)
{
    POSITION position;
    position = m_list.GetHeadPosition();
    while (position)
        if (m_list.GetNext(position).GetName() == name)
            return TRUE;
    return FALSE;
}

int StiTestSequence::TestFunctionIndex (const char* name)
{
    int index = 0;
    POSITION position;
    position = m_list.GetHeadPosition();
    while (position)
    {
        if (m_list.GetNext(position).GetName() == name)
            return index;
        index++;
    }
    CString message;
    message.Format(StiGDataCore::LoadCString(IDS_DTO_ERROR3), name);
    MakeTraceMessage(message);
    return -1;
}

StiTestFunction& StiTestSequence::GetTestFunction (const char* name)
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
    message.Format(StiGDataCore::LoadCString(IDS_DTO_ERROR3), name);
    MakeTraceMessage(message);
    return m_badTestFunction;
}

StiTestFunction& StiTestSequence::GetTestFunction (int index)
{
    if (index >= m_list.GetCount())
    {
        CString message;
        message.Format(StiGDataCore::LoadCString(IDS_DTO_ERRORS), index, m_list.GetCount());
        MakeTraceMessage(message);
        return m_badTestFunction;
    }
    return m_list.GetAt(m_list.FindIndex (index));
}

void StiTestSequence::MakeTraceMessage(const CString& messageText)
{
    if (m_messageList)
    {
        StiTraceMessage message;
        message.SetMessage(messageText);
        message.SetModule("Data Core");
        message.SetObjectId("Test Sequence");
        message.SetType(MESSAGE_TYPE_ERROR);
        m_messageList->AddMessage(message);
    }
}

