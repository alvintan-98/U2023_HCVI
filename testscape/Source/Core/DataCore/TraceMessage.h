/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */
//---------------------------------------------------------------------------
// Trace Messages are used by all levels of the OEM system to produce 
// diagnostic and emulation information.
//---------------------------------------------------------------------------

#ifndef TraceMessage_H
#define TraceMessage_H

#include "CoreEntry.h"

enum TRACE_MESSAGE_TYPE
{
	MESSAGE_TYPE_STEPBUS=0,
	MESSAGE_TYPE_ERROR,
	MESSAGE_TYPE_WARNING,
	MESSAGE_TYPE_DEBUG,
	MESSAGE_TYPE_INFO,
	MESSAGE_TYPE_FATAL,
	MESSAGE_TYPE_TRACE_IN,
	MESSAGE_TYPE_TRACE_OUT,
	MESSAGE_TYPE_IDRIVER,
	MESSAGE_TYPE_SHADOW,
};

#define MESSAGE_FILTER_STEPBUS   0x00000001
#define MESSAGE_FILTER_ERROR     0x00000002
#define MESSAGE_FILTER_WARNING   0x00000004
#define MESSAGE_FILTER_DEBUG     0x00000008
#define MESSAGE_FILTER_INFO      0x00000010
#define MESSAGE_FILTER_FATAL     0x00000020
#define MESSAGE_FILTER_TRACE_IN  0x00000040
#define MESSAGE_FILTER_TRACE_OUT 0x00000080
#define MESSAGE_FILTER_IDRIVER   0x00000100
#define MESSAGE_FILTER_SHADOW    0x00000200
#define MESSAGE_FILTER_ALL       0xFFFFFFFE

enum TRACE_MODE
{
	TRACE_MODE_OFF=0,
	TRACE_MODE_QUEUED,
	TRACE_MODE_IMMEDIATE,
	TRACE_MODE_HOLD,
};

enum STEPBUS_TRACE_TYPE			// Please, rewise STEPBUS_TRACE_TYPE in SolarisPort/TraceMessage.h
{								// if any changes made here.
    ST_TYPE_WRITE=0,
    ST_TYPE_READ,
    ST_TYPE_WRITEERROR,
    ST_TYPE_READERROR,
};

class DATACORE_API StiTraceMessage : public CObject
{
    public:
    const CString& GetMessage (void) const {return m_message;}
    void SetMessage (const char*    in) {m_message = in;}
    void SetMessage (const CString& in) {m_message = in;}
    const CString& GetObjectId (void) const {return m_objectId;}
    void SetObjectId (const char*    in) {m_objectId = in;}
    void SetObjectId (const CString& in) {m_objectId = in;}
    const CString& GetSystem (void) const {return m_system;}
    void SetSystem (const char*    in) {m_system = in;}
    void SetSystem (const CString& in) {m_system = in;}
    const CString& GetModule (void) const {return m_module;}
    void SetModule (const char*    in) {m_module = in;}
    void SetModule (const CString& in) {m_module = in;}
    const CString& GetHelpUrl (void) const {return m_helpUrl;}
    void SetHelpUrl (const char*    in) {m_helpUrl = in;}
    void SetHelpUrl (const CString& in) {m_helpUrl = in;}
    const CString& GetSourceFileName (void) const {return m_sourceFileName;}
    void SetSourceFileName (const char*    in) {m_sourceFileName = in;}
    void SetSourceFileName (const CString& in) {m_sourceFileName = in;}
    int  GetMessageId (void) const {return m_messageId;}
    void SetMessageId (int in) {m_messageId = in;}
    int  GetSourceLineNumber (void) const {return m_sourceLineNumber;}
    void SetSourceLineNumber (int in) {m_sourceLineNumber = in;}
    TRACE_MESSAGE_TYPE GetType (void) const {return m_type;}
    void SetType (TRACE_MESSAGE_TYPE in) {m_type = in;}
    const CTime& GetTimeStamp (void) const {return m_timeStamp;}
    void SetTimeStamp (const CTime& in) {m_timeStamp = in;}

    StiTraceMessage ();
    StiTraceMessage (const StiTraceMessage&);
    StiTraceMessage& operator = (const StiTraceMessage&);
    virtual ~StiTraceMessage ();

    static CString GetMessageTypeString(TRACE_MESSAGE_TYPE type);
           CString GetMessageTypeString(void);
    int GetMemSize (void);
	// Serialization support items
    void SerializeTextOut(CStdioFile& outFile);
//	DECLARE_SERIAL(StiTraceMessage)
	void Serialize(CArchive& ar);

    private:
    CTime   m_timeStamp;
    CString m_objectId;
    CString m_system;
    CString m_module;
	CString m_message;
    TRACE_MESSAGE_TYPE m_type;
    int     m_messageId;
    int     m_sourceLineNumber;
    CString m_sourceFileName;
    CString m_helpUrl;
};

typedef void (*TRACECALLBACK)  (void);

class DATACORE_API StiMessageList : public CObject
{
    public:
    UINT GetTransportFilter (void) const {return m_transportFilter;}
    void SetTransportFilter (UINT in) {m_transportFilter = in;}
    UINT GetDisplayFilter (void) const {return m_displayFilter;}
    void SetDisplayFilter (UINT in) {m_displayFilter = in;}
    TRACE_MODE GetTransportMode (void) const {return m_transportMode;}
    void SetTransportMode (TRACE_MODE in) {m_transportMode = in;}
    TRACECALLBACK GetNotifyCallBack (void) const {return m_notifyCallBack;}
    void SetNotifyCallBack (TRACECALLBACK in) {m_notifyCallBack = in;}
    const CString& GetSystem (void) const {return m_system;}
    void SetSystem (const CString& in) {m_system = in;}

    StiTraceMessage& GetMessage (int index)    {return m_list.GetAt(m_list.FindIndex (index));}
    StiTraceMessage& GetMessage (POSITION pos) {return m_list.GetAt(pos);}
    int GetNumberOfMessages     (void) const   {return (int)m_list.GetCount();}
    void  Empty                 (void)         {m_list.RemoveAll();}

    StiMessageList ();
    StiMessageList (const StiMessageList&);
    StiMessageList& operator = (const StiMessageList&);
    virtual ~StiMessageList ();

	// Serialization support items
    void SerializeTextOut(CStdioFile& outFile);
//	DECLARE_SERIAL(StiMessageList)
	void Serialize(CArchive& ar);

    int GetMemSize (void);
    int AddMessage (StiTraceMessage&);
    int AddMessage (const CString&);
    BOOL MessageWillBeSent (UINT type);

    private:
    CList<StiTraceMessage, StiTraceMessage&> m_list;
    UINT m_transportFilter;
    UINT m_displayFilter;
    TRACE_MODE m_transportMode;
    TRACECALLBACK m_notifyCallBack;
    CString m_system;
};
 
#endif
