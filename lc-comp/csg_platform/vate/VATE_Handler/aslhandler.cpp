/*-----------------------------------------------------------------------------
FILE: aslhandler.cpp
HISTORY:
11/15/06 agilliga
				-- Update and minimize to keep compatibility, but no functionality.
				   for CURI testing.

02/24/05  jnr  Implementation of handlermanager.exe version 2.0 
			      --configurable latch reset edge
				  --J connector pinout bitmaps
				  --dialog box clean up
				  --code clean up 
				  --remove DOS->NT handler conversion
-----------------------------------------------------------------------------*/


#define CURI_PLATFORM_USE_WINDOWS_H
#include <cmos_curi_platform.h>


#include "asl_headers.h"

#ifdef DEBUG
// #define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


CAslHandler::CAslHandler()
{
	sendToDebugStream("CAslHandler::CAslHandler()", FUNCTION_TRACE);
	m_numSites = 1;
	for(int i=0; i<MAX_SITE_IN_TTL_ASLHANDLER; i++)
	{
		for(short j=0; j<8; j++)
			m_sitePins[i].binningDef.pinNo[j] = 0xFF;
		m_j_conn[i] = 2;
	}
	m_pin_ver = CURRENT_VERSION;
	m_wafer = FALSE;
	// For compatibility with old builds, must have ifdef.
#if (CURRENT_VERSION > 12)
	m_set_lotID = FALSE;
#endif
	m_ping_pong = FALSE;
	m_sync_sot = FALSE;
	m_wait_active_sites = 50;
	T1 = T5 = 0;
	T2 = 6;
	T3 = 1;
	T4 = 4;

#if (CURRENT_VERSION > 11)
#ifdef _OLD_RESET_EDGE_VARIABLE_
	m_reset_edge = LEOT;
#else
	ResetEdge = LEOT;
#endif
#endif

}

CAslHandler::~CAslHandler()
{
	sendToDebugStream("CAslHandler::~CAslHandler()", FUNCTION_TRACE);
}

bool CAslHandler::SetNumSites(unsigned int param_numSites)
{
	sendToDebugStream("bool CAslHandler::SetNumSites(unsigned int param_numSites)", FUNCTION_TRACE);
	if(param_numSites > MAX_SITES_FOR_DATALOG) return false;
	m_numSites = param_numSites;
	return true;
}

bool CAslHandler::GetSotPin(unsigned int param_site, CPinDef & param_pin)
{
	sendToDebugStream("bool CAslHandler::GetSotPin(unsigned int param_site, CPinDef & param_pin)", FUNCTION_TRACE);
	if (param_site >= m_numSites) return false;
	param_pin = m_sitePins[param_site].sot;
	return true;
}

bool CAslHandler::GetSyncSotPin(CPinDef & param_pin)
{
	sendToDebugStream("bool CAslHandler::GetSyncSotPin(CPinDef & param_pin)", FUNCTION_TRACE);
	param_pin = m_syncPin;
	return true;
}


bool CAslHandler::GetEotPin(unsigned int param_site, CPinDef & param_pin)
{
	sendToDebugStream("bool CAslHandler::GetEotPin(unsigned int param_site, CPinDef & param_pin)", FUNCTION_TRACE);
	if (param_site >= m_numSites) return false;
	param_pin = m_sitePins[param_site].eot;
	return true;

}

bool CAslHandler::GetEowPin(unsigned int param_site, CPinDef & param_pin)
{
	sendToDebugStream("bool CAslHandler::GetEowPin(unsigned int param_site, CPinDef & param_pin)", FUNCTION_TRACE);
	if (param_site >= m_numSites) return false;
	param_pin = m_sitePins[param_site].eow;
	return true;

}

bool CAslHandler::GetBinPin(unsigned int param_site, CPinDef & param_pin)
{
	sendToDebugStream("bool CAslHandler::GetBinPin(unsigned int param_site, CPinDef & param_pin)", FUNCTION_TRACE);
	if (param_site >= m_numSites) return false;
	param_pin = m_sitePins[param_site].bin;
	return true;
}

bool CAslHandler::GetRetestPin(unsigned int param_site, CPinDef & param_pin)
{
	sendToDebugStream("bool CAslHandler::GetRetestPin(unsigned int param_site, CPinDef & param_pin)", FUNCTION_TRACE);
	if (param_site >= m_numSites) return false;
	param_pin = m_sitePins[param_site].retest;
	return true;
}

bool CAslHandler::GetBinningDef(unsigned int param_site, CBinningDef & param_binningDef)
{
	sendToDebugStream("bool CAslHandler::GetBinningDef(unsigned int param_site, CBinningDef & param_binningDef)", FUNCTION_TRACE);
	if (param_site >= m_numSites) return false;
	param_binningDef = m_sitePins[param_site].binningDef;
	return true;
}

bool CAslHandler::SetSotPin(unsigned int param_site, CPinDef param_pin)
{
	sendToDebugStream("bool CAslHandler::SetSotPin(unsigned int param_site, CPinDef param_pin)", FUNCTION_TRACE);
	if (param_site >= m_numSites) return false;
	m_sitePins[param_site].sot = param_pin;
	return true;
}

bool CAslHandler::SetSyncSotPin(CPinDef param_pin)
{
	sendToDebugStream("bool CAslHandler::SetSyncSotPin(CPinDef param_pin)", FUNCTION_TRACE);
	m_syncPin = param_pin;
	return true;
}

bool CAslHandler::SetEotPin(unsigned int param_site, CPinDef param_pin)
{
	sendToDebugStream("bool CAslHandler::SetEotPin(unsigned int param_site, CPinDef param_pin)", FUNCTION_TRACE);
	if (param_site >= m_numSites) return false;
	m_sitePins[param_site].eot = param_pin;
	return true;

}

bool CAslHandler::SetEowPin(unsigned int param_site, CPinDef param_pin)
{
	sendToDebugStream("bool CAslHandler::SetEowPin(unsigned int param_site, CPinDef param_pin)", FUNCTION_TRACE);
	if (param_site >= m_numSites) return false;
	m_sitePins[param_site].eow = param_pin;
	return true;

}

bool CAslHandler::SetBinPin(unsigned int param_site, CPinDef param_pin)
{
	sendToDebugStream("bool CAslHandler::SetBinPin(unsigned int param_site, CPinDef param_pin)", FUNCTION_TRACE);
	if (param_site >= m_numSites) return false;
	m_sitePins[param_site].bin = param_pin;
	return true;

}

bool CAslHandler::SetRetestPin(unsigned int param_site, CPinDef param_pin)
{
	sendToDebugStream("bool CAslHandler::SetRetestPin(unsigned int param_site, CPinDef param_pin)", FUNCTION_TRACE);
	if (param_site >= m_numSites) return false;
	m_sitePins[param_site].retest = param_pin;
	return true;

}

bool CAslHandler::SetBinningDef(unsigned int param_site, CBinningDef param_binningDef)
{
	sendToDebugStream("bool CAslHandler::SetBinningDef(unsigned int param_site, CBinningDef param_binningDef)", FUNCTION_TRACE);
	if (param_site >= m_numSites) return false;
	m_sitePins[param_site].binningDef = param_binningDef;
	return true;
}

inline AslArchive& operator<<(AslArchive &ar, CAslHandler::CPinDef &pinDef)
{
	sendToDebugStream("inline AslArchive& operator<<(AslArchive &ar, CAslHandler::CPinDef &pinDef)", FUNCTION_TRACE);
	ar << pinDef.latched;
	ar << pinDef.logic;
	ar << pinDef.pinNo;
	return ar;
}

inline AslArchive& operator>>(AslArchive &ar, CAslHandler::CPinDef &pinDef)
{
	sendToDebugStream("inline AslArchive& operator>>(AslArchive &ar, CAslHandler::CPinDef &pinDef)", FUNCTION_TRACE);
	ar >> pinDef.latched;
	ar >> pinDef.logic;
	ar >> pinDef.pinNo;
	return ar;
}

inline AslArchive& operator<<(AslArchive &ar, CAslHandler::CBinningDef &binningDef)
{
	sendToDebugStream("inline AslArchive& operator<<(AslArchive &ar, CAslHandler::CBinningDef &binningDef)", FUNCTION_TRACE);
	ar << binningDef.type;
	for(int i=0; i<8; i++)
	{
		ar << binningDef.pinNo[i];
	}
	return ar;
}

inline AslArchive& operator>>(AslArchive &ar, CAslHandler::CBinningDef &binningDef)
{
	sendToDebugStream("inline AslArchive& operator>>(AslArchive &ar, CAslHandler::CBinningDef &binningDef)", FUNCTION_TRACE);
	ar >> binningDef.type;
	for(int i=0; i<8; i++)
	{
		ar >> binningDef.pinNo[i];
	}
	return ar;
}

void CAslHandler::Serialize(AslArchive &ar)
{
	sendToDebugStream("void CAslHandler::Serialize(AslArchive &ar)", FUNCTION_TRACE);
	if (ar.IsStoring())
	{
		m_pin_ver = CURRENT_VERSION;
		ar << m_pin_ver;
		ar << m_numSites;
		ar << m_wafer;
		// Double if, one for reading if built on newer system, one for older vate releases.
#if (CURRENT_VERSION > 12) 
		if (m_pin_ver > 12) ar << m_set_lotID;
#endif
		ar << m_ping_pong;
		ar << m_sync_sot;
		ar << m_wait_active_sites;
		ar << T1;
		ar << T2;
		ar << T3;
		ar << T4;
		ar << T5;
		for (int site = 0; site < (int)m_numSites; site ++)
		{
			ar << m_sitePins[site].sot;
			ar << m_sitePins[site].eot;
			ar << m_sitePins[site].eow;
			ar << m_sitePins[site].retest;
			ar << m_sitePins[site].bin;
			ar << m_sitePins[site].binningDef;
			ar << m_j_conn[site];
		}
		ar << m_syncPin;
#if (CURRENT_VERSION > 11)
#ifdef _OLD_RESET_EDGE_VARIABLE_
		ar << m_reset_edge;
#else
		ar << ResetEdge;
#endif
#endif
	}
	else
	{
		ar >> m_pin_ver;
		if(m_pin_ver > 0 && m_pin_ver < 5)
		{	// old version I
			m_numSites = m_pin_ver;
			m_pin_ver = 0;	// later decoding
		}
		else if(m_pin_ver > 100 && m_pin_ver < 105)
		{	// old version II
			m_numSites = m_pin_ver - 100;
			m_pin_ver = 1;	// later decoding
		}
		else
		{
			ar >> m_numSites;
		}
		ar >> m_wafer;
		
#if (CURRENT_VERSION > 12) 
		if (m_pin_ver > 12) ar >> m_set_lotID;
#endif

		if(m_pin_ver >= 10)
			ar >> m_ping_pong;
		else
			m_ping_pong = FALSE;

		if(m_pin_ver >= 11)
		{
			ar >> m_sync_sot;
			ar >> m_wait_active_sites;
		}
		else
		{
			m_sync_sot = FALSE;
			m_wait_active_sites = 50;	// default 50ms
		}
		ar >> T1;
		ar >> T2;
		ar >> T3;
		ar >> T4;
		ar >> T5;
		for (int site = 0; site < (int)m_numSites; site ++)
		{
			ar >> m_sitePins[site].sot;
			ar >> m_sitePins[site].eot;
			ar >> m_sitePins[site].eow;
			ar >> m_sitePins[site].retest;
			ar >> m_sitePins[site].bin;
			ar >> m_sitePins[site].binningDef;
			if(m_pin_ver)
				ar >> m_j_conn[site];
		}
		if(m_pin_ver >= 11)
			ar >> m_syncPin;
				
#if (CURRENT_VERSION > 11)
		if(m_pin_ver >= 12) {
#ifdef _OLD_RESET_EDGE_VARIABLE_
			ar >> m_reset_edge;
#else
			ar >> ResetEdge;
#endif
		}
		else {
#ifdef _OLD_RESET_EDGE_VARIABLE_
			m_reset_edge = LEOT;
#else
			ResetEdge = LEOT;
#endif
		}
#endif

		//add new data here...
	}
}

char * CAslHandler::GetHandlerName()
{
	sendToDebugStream("char * CAslHandler::GetHandlerName()", FUNCTION_TRACE);
	return m_handlerName;
}

void CAslHandler::SetHandlerName(char * p_handlerName)
{
	sendToDebugStream("void CAslHandler::SetHandlerName(char * p_handlerName)", FUNCTION_TRACE);
	memset(m_handlerName, 0, sizeof(m_handlerName));
	strncpy(m_handlerName, p_handlerName, sizeof(m_handlerName));
}
