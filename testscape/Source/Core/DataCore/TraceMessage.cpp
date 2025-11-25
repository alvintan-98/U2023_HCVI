/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */
//---------------------------------------------------------------------------
// Trace Messages are used by all levels of the OEM system to produce 
// diagnostic and emulation information.
//---------------------------------------------------------------------------

#include "StdAfx.h"
#include "DataCore.h"
#include "GDataCore.h"
#include "TraceMessage.h"

#define MESSAGE_OBJECT_VERSION 1
#define MESSAGE_LIST_VERSION 1

StiTraceMessage::StiTraceMessage ()
{
    SetType(MESSAGE_TYPE_INFO);
    SetMessageId (0);
    SetSourceLineNumber (0);
    m_timeStamp = CTime::GetCurrentTime();
}

StiTraceMessage::StiTraceMessage (const StiTraceMessage& source)
{
    *this = source;
}

StiTraceMessage& StiTraceMessage::operator = (const StiTraceMessage& source)
{
    SetMessage  (source.GetMessage());
    SetObjectId (source.GetObjectId());
    SetSystem   (source.GetSystem());
    SetModule   (source.GetModule());
    SetHelpUrl  (source.GetHelpUrl());
    SetMessageId(source.GetMessageId());
    SetType     (source.GetType());
    SetTimeStamp(source.GetTimeStamp());
    SetSourceLineNumber(source.GetSourceLineNumber());
    SetSourceFileName(source.GetSourceFileName());
    return *this;
}

StiTraceMessage::~StiTraceMessage ()
{
}

int StiTraceMessage::GetMemSize()
{
//------------------------------------------------------------------------------
// The memory size reflects what would be used in a serialized object.
//------------------------------------------------------------------------------
    int memSize = GetMessage().GetLength();
    memSize += GetHelpUrl().GetLength();
    memSize += GetModule().GetLength();
    memSize += GetObjectId().GetLength();
    memSize += GetSystem().GetLength();
    memSize += GetMessage().GetLength();
    memSize += GetSourceFileName().GetLength();
    return memSize;
}

CString StiTraceMessage::GetMessageTypeString (TRACE_MESSAGE_TYPE type)
{
    return StiGDataCore::LoadCString(IDS_MESSAGETYPES + type);
}

CString StiTraceMessage::GetMessageTypeString ()
{
    return StiGDataCore::LoadCString(IDS_MESSAGETYPES + GetType());
}

void StiTraceMessage::SerializeTextOut(CStdioFile& outFile)
{
	char tmp[512];
	sprintf (tmp, "%-20s%-80s%20s %s\n",
            GetMessageTypeString(),
	  		GetMessage(),
            GetTimeStamp().Format("%m/%d/%y %H:%M:%S"),
            GetObjectId());
	outFile.WriteString(tmp);
}

//IMPLEMENT_SERIAL (StiTraceMessage, CObject, 0x0001)
void StiTraceMessage::Serialize(CArchive& ar)
{
	CObject::Serialize(ar);

	if (ar.IsStoring())
	{	// Store
        ar << DATACORE_VERSION + MESSAGE_OBJECT_VERSION;
        ar << GetTimeStamp();
        ar << GetMessage();
        ar << GetObjectId();
        ar << GetSystem();
        ar << GetModule();
        ar << GetHelpUrl();
        ar << GetMessageId();
        ar << GetType();
        ar << GetSourceLineNumber();
        ar << GetSourceFileName();
	}
	else
	{	// loading
        int version;
        ar >> version;
        if ((version & 0xFFFF0000) > DATACORE_VERSION || (version & 0x0000FFFF) > MESSAGE_OBJECT_VERSION)
            StiGDataCore::MakeFileError ("Trace Message", DATACORE_VERSION + MESSAGE_OBJECT_VERSION, version); 
        ar >> m_timeStamp;
        ar >> m_message;
        ar >> m_objectId;
        ar >> m_system;
        ar >> m_module;
        ar >> m_helpUrl;
        ar >> m_messageId;
        ar >> (int&) m_type;
        ar >> m_sourceLineNumber;
        ar >> m_sourceFileName;
	}
}


StiMessageList::StiMessageList ()
{
    SetTransportMode(TRACE_MODE_OFF);
    SetTransportFilter(0);
    SetDisplayFilter(0);
    SetSystem(StiGDataCore::GetHostByName());
    m_notifyCallBack = NULL;
}

StiMessageList::StiMessageList (const StiMessageList& source)
{
    *this = source;
}

StiMessageList& StiMessageList::operator = (const StiMessageList& source)
{
    SetTransportMode   (source.GetTransportMode());
    SetTransportFilter (source.GetTransportFilter());
    SetDisplayFilter   (source.GetDisplayFilter());
    m_notifyCallBack = source.m_notifyCallBack;

    m_list.RemoveAll();
    POSITION position;
    position = source.m_list.GetHeadPosition();
    while (position)
        m_list.AddTail(StiTraceMessage(source.m_list.GetNext(position)));
    return *this;
}

StiMessageList::~StiMessageList ()
{
}

void StiMessageList::SerializeTextOut(CStdioFile& outFile)
{
    outFile.WriteString("\n");

    POSITION position = m_list.GetHeadPosition();
    while (position)
        m_list.GetNext(position).SerializeTextOut(outFile);
}

//IMPLEMENT_SERIAL (StiMessageList, CObject, 0x0001)
void StiMessageList::Serialize(CArchive& ar)
{
	CObject::Serialize(ar);
	if (ar.IsStoring())
	{
		ar << DATACORE_VERSION + MESSAGE_LIST_VERSION;
        ar << GetTransportMode();
        ar << GetTransportFilter();
        ar << GetDisplayFilter();
	}
	else
	{
        int version;
        ar >> version;
        if ((version & 0xFFFF0000) > DATACORE_VERSION || (version & 0x0000FFFF) > MESSAGE_LIST_VERSION)
            StiGDataCore::MakeFileError ("Trace Message List", DATACORE_VERSION + MESSAGE_LIST_VERSION, version); 
        ar >> (int&) m_transportMode;
        ar >> m_transportFilter;
        ar >> m_displayFilter;
	}
    m_list.Serialize(ar);
}

template <> void AFXAPI SerializeElements <StiTraceMessage> ( CArchive& ar, StiTraceMessage* pLimits, int nCount )
{
    for ( int i = 0; i < nCount; i++, pLimits++ )
        pLimits->Serialize( ar );
}

int  StiMessageList::GetMemSize(void)
{
//------------------------------------------------------------------------------
// Scans the messages and adds up the total memory size.
// The memory size reflects what would be used in a serialized object.
//------------------------------------------------------------------------------
    int memSize = 0;
    POSITION pos = m_list.GetHeadPosition();
    while (pos)
    {
        StiTraceMessage& msg = m_list.GetNext(pos);
        memSize += sizeof(msg);
        memSize += msg.GetMemSize();
    }
    return memSize;
}

int  StiMessageList::AddMessage (const CString& message)
{
    StiTraceMessage newLimit;
    newLimit.SetMessage (message);

    return AddMessage(newLimit);
}

int  StiMessageList::AddMessage (StiTraceMessage& newMessage)
{
    if (MessageWillBeSent(newMessage.GetType()))
    {
        newMessage.SetSystem(GetSystem());
        m_list.AddTail(newMessage);
    }
    if (GetTransportMode() == TRACE_MODE_IMMEDIATE)
        if (m_notifyCallBack != NULL)
            (*m_notifyCallBack) ();

    return m_list.GetCount();
}

BOOL StiMessageList::MessageWillBeSent (UINT type)
{
    BOOL send = TRUE;

    if (GetTransportMode() != TRACE_MODE_HOLD)
    {
        if (GetTransportMode() == TRACE_MODE_OFF)
            send = FALSE;
        else
        {
            UINT mask = 0x00000001;
            mask <<= type;
            if (! (GetTransportFilter() & mask))
                send = FALSE;
        }
    }

    return send;
}