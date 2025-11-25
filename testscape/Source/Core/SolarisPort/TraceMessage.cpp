/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */
//---------------------------------------------------------------------------
// Trace Messages are used by all levels of the OEM system to produce 
// diagnostic and emulation information.
//---------------------------------------------------------------------------

#ifdef WIN32
#error File "SolariPort/TraceMessage.cpp" should be used only under Solaris. Please, check your project settings.
#endif

#include "SystemInit.h"

//This structure should be changed if there are new entries in STI_TRACEDRIVER
static STITRACE DriverTrace[TRACE_COUNT] = 
{
	STITRACE_ALL,
	STITRACE_ALL,
	STITRACE_ERRORS,
	STITRACE_ERRORS,
	STITRACE_ERRORS, //ovi
	STITRACE_ERRORS,
	STITRACE_ERRORS,
	STITRACE_ERRORS,
	STITRACE_ERRORS, //rf
	STITRACE_ERRORS, //rf
	STITRACE_ERRORS, //tdio
	STITRACE_ERRORS, //rf
	STITRACE_ERRORS, //ppvi
	STITRACE_ERRORS, //fcs	
	STITRACE_DEBUG,
	STITRACE_ALL, //inventory
	STITRACE_ERRORS,
	STITRACE_ERRORS,
	STITRACE_ERRORS,
	STITRACE_ERRORS,
	STITRACE_ERRORS,
	STITRACE_ERRORS,
	STITRACE_ERRORS,
	STITRACE_ERRORS,
	STITRACE_ERRORS,
	STITRACE_ERRORS,
	STITRACE_ERRORS,
	STITRACE_ERRORS,
	STITRACE_ERRORS,
	STITRACE_ERRORS,
	STITRACE_ERRORS,
	STITRACE_ERRORS
};

int IsMessageTraced ( STITRACE_DRIVER type, STITRACE_STATUS status )
{
	return (DriverTrace[type] >= (STITRACE) status );
}

const char *TYPE_TEXT [TRACE_COUNT] =
	{
		"Instrument Driver: ",
		"Instrument Driver: ",
		"Step Bus: ",
		"Sba IDriver: ",
		"Ovi IDriver: ",
		"Awg IDriver: ",
		"Digitizer IDriver: ",
		"Dsp IDriver: ",
		"Rf IDriver: ",
		"Ddp IDriver: ",
		"TDIO IDriver: ",
		"HVDP IDriver: ",
		"PPVI IDriver: ",
		"FCS IDriver: ",
		"Diagnostics: ",
		"Power up:",
		"OVI Wrapper:",
		"AWG Wrapper:",
		"DIG Wrapper:",
		"RF Wrapper:",
		"DDP Wrapper:",
		"CX Wrapper:",
		"PPVI Wrapper:",
		"FCS Wrapper:",
		"AwgHR IDriver: ",
		"DigHR IDriver: ",
		"DspHR IDriver: ",
		"AWGHR Wrapper:",
		"DIGHR Wrapper:",
		"AWGHS Wrapper:",
		"DIGHS Wrapper:",
		"HVVI Wrapper:"
	};

void StiTraceForEnvision ( const char * message, STITRACE_DRIVER type, STITRACE_STATUS status )
{

	bool traceok = false;
	char buff[2064];  // 2064 is 16 bytes greater than the largest trace message produced from code in SystemInit.cpp

	if (DriverTrace[type] >= (STITRACE) status )
		traceok=true;

	if ( traceok )
	{
      sprintf ( buff, "StiTraceForEnvision%1d%s%s\n", (int)status, TYPE_TEXT[type], message );
      cx_write_to_tester ( buff );
	}
	return;
}


void EnableTraceMessages (STITRACE_DRIVER driver, STITRACE trace )
{
  DriverTrace[driver]=trace;
}

void DisableTraceMessages (STITRACE_DRIVER driver )
{
    DriverTrace[driver]=STITRACE_NONE;
}


// New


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


//IMPLEMENT_SERIAL (StiTraceMessage, CObject, 0x0001)
void StiTraceMessage::Serialize(CArchive& ar)
{
	/*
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
	*/
}


/// Message List


StiMessageList::StiMessageList ()
{
    SetTransportMode(TRACE_MODE_OFF);
    SetTransportFilter(0);
    SetDisplayFilter(0);
    SetSystem("UNIX"); //TODO: here should be tester name
//    m_notifyCallBack = NULL;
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
//    m_notifyCallBack = source.m_notifyCallBack;
    return *this;
}

StiMessageList::~StiMessageList ()
{
}


//IMPLEMENT_SERIAL (StiMessageList, CObject, 0x0001)
void StiMessageList::Serialize(CArchive& ar)
{
/*	CObject::Serialize(ar);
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
	}*/
//    m_list.Serialize(ar);
}

//???
/*
template <> void AFXAPI SerializeElements <StiTraceMessage> ( CArchive& ar, StiTraceMessage* pLimits, int nCount )
{
    for ( int i = 0; i < nCount; i++, pLimits++ )
        pLimits->Serialize( ar );
}
*/

int  StiMessageList::AddMessage (StiTraceMessage& newMessage)
{
    if (MessageWillBeSent(newMessage.GetType()))
    {
		char buffer[512];
		if (newMessage.GetObjectId()!=NULL)
			sprintf(buffer,"%s: %s\n",newMessage.GetObjectId(),newMessage.GetMessage());
		else
			sprintf(buffer,"%s\n",newMessage.GetMessage());

		cx_write_to_tester(buffer);
	}

    return 0;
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



