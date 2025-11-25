/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */
//---------------------------------------------------------------------------
// Trace Messages are used by all levels of the OEM system to produce 
// diagnostic and emulation information.
//
// **************************************************************************
// *****              They are not used under SOLARIS                   *****
// **************************************************************************
//
//---------------------------------------------------------------------------

#ifndef TRACEMESSAGESOLARIS_H
#define TRACEMESSAGESOLARIS_H

#ifdef WIN32
#error File "SolariPort/TraceMessage.h" should be used only under Solaris. Please, check your include path.
#endif

#include "MSVSDefs.h"
#include "include/memory.h"

typedef enum
{			
    ST_TYPE_WRITE=0,
    ST_TYPE_READ,
    ST_TYPE_WRITEERROR,
    ST_TYPE_READERROR
} STEPBUS_TRACE_TYPE;

// Used for replication of TraceMessages under Solaris
typedef enum
{
  STITRACE_NONE = 0,
  STITRACE_ERRORS,
  STITRACE_DEBUG,
  STITRACE_ALL
} STITRACE;

typedef enum
{
  STITRACE_STATUS_ALWAYS = 0,
  STITRACE_STATUS_ERROR,
  STITRACE_STATUS_DEBUG,
  STITRACE_STATUS_INFO
} STITRACE_STATUS;

//If you are adding values to STITRACE_DRIVER, you should also
// modify following structures in TraceMessage.cpp
// DriverTrace and typetext

typedef enum
{
	STITRACE_DRIVER_ALWAYS = 0,
	STITRACE_DRIVER_GENERAL,
	STITRACE_DRIVER_STEPBUS,
	STITRACE_DRIVER_SBA,
	STITRACE_DRIVER_OVI,
	STITRACE_DRIVER_AWG,
	STITRACE_DRIVER_DIG,
	STITRACE_DRIVER_DSP,
	STITRACE_DRIVER_RF,
	STITRACE_DRIVER_DDP,
	STITRACE_DRIVER_TDIO,
	STITRACE_DRIVER_HVDP,
	STITRACE_DRIVER_PPVI,
	STITRACE_DRIVER_FCS,
	STITRACE_DRIVER_CHECKER,
	STITRACE_INVENTORY,
	STITRACE_WRAPPER_OVI,
	STITRACE_WRAPPER_AWG,
	STITRACE_WRAPPER_DIG,
	STITRACE_WRAPPER_RF,
	STITRACE_WRAPPER_DDP,
	STITRACE_WRAPPER_CX,
	STITRACE_WRAPPER_PPVI,
	STITRACE_WRAPPER_FCS,	
	STITRACE_DRIVER_AWGHR,
	STITRACE_DRIVER_DIGHR,
	STITRACE_DRIVER_DSPHR,
	STITRACE_WRAPPER_AWGHR,
	STITRACE_WRAPPER_DIGHR,
	STITRACE_WRAPPER_AWGHS,
	STITRACE_WRAPPER_DIGHS,
	STITRACE_WRAPPER_HVVI,

	TRACE_COUNT
} STITRACE_DRIVER;

typedef enum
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
	MESSAGE_TYPE_SHADOW

} TRACE_MESSAGE_TYPE;

#ifdef __cplusplus
extern void StiTraceForEnvision ( const char * message, STITRACE_DRIVER type = STITRACE_DRIVER_ALWAYS, STITRACE_STATUS status = STITRACE_STATUS_ALWAYS );
extern int IsMessageTraced ( STITRACE_DRIVER type, STITRACE_STATUS status );
#endif


DRIVER_API void EnableTraceMessages (STITRACE_DRIVER driver, STITRACE trace );
DRIVER_API void DisableTraceMessages (STITRACE_DRIVER driver );



// New TraceMessage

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

typedef enum 
{
	TRACE_MODE_OFF=0,
	TRACE_MODE_QUEUED,
	TRACE_MODE_IMMEDIATE,
	TRACE_MODE_HOLD
} TRACE_MODE;


#ifdef __cplusplus

class CTime
{
public:
	CTime() {};
	CTime( const CTime& timeSrc ) {m_time=timeSrc.m_time;};
	CTime( time_t time ) {m_time=time;};
	static CTime GetCurrentTime( ) {return time(NULL);};
	time_t GetTime() {return m_time;}
	const char * Format( char * /*pFormat*/ ) const {return "";};//TODO!!!
private:
	time_t m_time;
};

class StiTraceMessage : public CObject
{
    public:
    const char * GetMessage (void) const {return m_message;}
    void SetMessage (const char*    in) {strcpy(m_message, in);}
    const char * GetObjectId (void) const {return m_objectId;}
    void SetObjectId (const char*    in) {strcpy (m_objectId, in);}
    const char * GetSystem (void) const {return m_system;}
    void SetSystem (const char*    in) {strcpy(m_system, in);}
    const char * GetModule (void) const {return m_module;}
    void SetModule (const char*    in) {strcpy(m_module, in);}
    const char * GetHelpUrl (void) const {return m_helpUrl;}
    void SetHelpUrl (const char*    in) {strcpy(m_helpUrl, in);}
    const char * GetSourceFileName (void) const {return m_sourceFileName;}
    void SetSourceFileName (const char * in) {strcpy(m_sourceFileName, in);}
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

           char * GetMessageTypeString(void);
	// Serialization support items
//	DECLARE_SERIAL(StiTraceMessage)
	void Serialize(CArchive& ar);

    private:
    CTime   m_timeStamp;
    char m_objectId[512];
    char m_system[512];
    char m_module[512];
	char m_message[1024];
    TRACE_MESSAGE_TYPE m_type;
    int     m_messageId;
    int     m_sourceLineNumber;
    char m_sourceFileName[512];
    char m_helpUrl[512];
};


class StiMessageList : public CObject
{
    public:
    UINT GetTransportFilter (void) const {return m_transportFilter;}
    void SetTransportFilter (UINT in) {m_transportFilter = in;}
    UINT GetDisplayFilter (void) const {return m_displayFilter;}
    void SetDisplayFilter (UINT in) {m_displayFilter = in;}
    TRACE_MODE GetTransportMode (void) const {return m_transportMode;}
    void SetTransportMode (TRACE_MODE in) {m_transportMode = in;}
//    TRACECALLBACK GetNotifyCallBack (void) const {return m_notifyCallBack;}
//    void SetNotifyCallBack (TRACECALLBACK in) {m_notifyCallBack = in;}
    const char * GetSystem (void) const {return m_system;}
    void SetSystem (const char * in) {strcpy(m_system, in);}
/*
    StiTraceMessage& GetMessage (int index)    {return m_list.GetAt(m_list.FindIndex (index));}
    StiTraceMessage& GetMessage (POSITION pos) {return m_list.GetAt(pos);}
 */   int GetNumberOfMessages     (void) const   {return 0;}
    void  Empty                 (void)         {}

    StiMessageList ();
    StiMessageList (const StiMessageList&);
    StiMessageList& operator = (const StiMessageList&);
    virtual ~StiMessageList ();

	// Serialization support items
	void Serialize(CArchive& ar);

    int AddMessage (StiTraceMessage&);
    BOOL MessageWillBeSent (UINT type);

    private:
    UINT m_transportFilter;
    UINT m_displayFilter;
    TRACE_MODE m_transportMode;
//    TRACECALLBACK m_notifyCallBack;
    char m_system[512];
};

#endif


#endif //TRACEMESSAGESOLARIS_H
