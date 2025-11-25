//-----------------------------------------------------------------------------
//
//  Workfile:       MsgParam.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia 2004
//
//  Version:        1.0
//
//  Date:           31/3/2004
//
//  Author:         Armen Margaryan
//
//  Description:    MsgParam class keeps information about sent primary SECS
//					messages
//
//-----------------------------------------------------------------------------
//
//  Modification history:
//
//  Date:           31/3/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission
//
//-----------------------------------------------------------------------------

#include "MsgParam.h"

MsgParam::MsgParam(unsigned int uiTicket)
{
    m_uiTicket = uiTicket;
    m_pBuf = NULL;
    m_uiBufferLen = 0;
    m_bIsMsgReceived = false;
    m_bIsTerminate = false;
	m_bIsSignaled = false;
    m_bIsTimeout = false;
	m_semLock.lock();
    m_bIsLocked = true;
}

MsgParam::~MsgParam()
{
    if(m_bIsLocked)
    {
        m_semLock.unlock();
    }
}

WaitErr MsgParam::waitMsgArrival()
{
    WaitErr ret = WaitOK;

	if (!m_semLock.lock())
	{
		return WaitFailed;
	}
	else
	{
		m_semLock.unlock();
        m_bIsLocked = false;
	}
	    
    if(m_bIsTimeout)
    {
        return WaitTimeout;
    }
    
    if (m_bIsTerminate)
    {
        return WaitCanceled;
    }

    return ret;
}

bool MsgParam::signalMsgArrival()
{
	bool bRet = false;
	if (!m_bIsSignaled)
	{
		m_bIsSignaled = true;
		m_bIsMsgReceived = true;
		        
        m_bIsLocked = false;
        
        bRet = m_semLock.unlock();
	}
	return bRet;
}

bool MsgParam::signalTerminate()
{
	bool bRet = false;
	if (!m_bIsSignaled)
	{
		m_bIsSignaled = true;
		m_bIsTerminate = true;
		
        m_bIsLocked = false;

        bRet = m_semLock.unlock();
	}

	return bRet;
}

bool MsgParam::signalTimeout()
{
	bool bRet = false;
	if (!m_bIsSignaled)
	{
		m_bIsSignaled = true;
		m_bIsTimeout = true;
		
        m_bIsLocked = false;

        bRet = m_semLock.unlock();
	}
	return bRet;
}

