//-----------------------------------------------------------------------------
//
//  Workfile:       HostCntl.cpp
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
//  Description:    HostCntl is a wrapper class for HostDrvMgr class.
//					HostDrvMgr should never be used directly by user 
//					applications.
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


#include "HostCntl.h"
#include "SMLMsg.h"


HostCntl::HostCntl()
{
    
}

HostCntl::~HostCntl()
{

}

void HostCntl::init(SysCfgItem* pSysCfg, HostCfgItem* pCfg, Logger* pLog)
{
    m_DrvMgr.init(pSysCfg, pCfg, pLog);
}

void HostCntl::run() 
throw (CHSMSDevice::CHSMSException, SyncError::SyncError)
{
    m_DrvMgr.run();
}

void HostCntl::done()
{
    m_DrvMgr.done();
}

const HostCfgItem* HostCntl::getConfig()
{
    return m_DrvMgr.getConfig();
}

const char* HostCntl::getDescription() const
{
    return m_DrvMgr.getDescription();
}

HSMSParam HostCntl::getHSMSParam() const
{
    return m_DrvMgr.getHSMSParam();
}

Logger* HostCntl::getLogger() const
{
    return m_DrvMgr.getLogger();
}

bool HostCntl::addMsgHandler(SECS_BYTE S, SECS_BYTE F,
                             ProcessFunction pFunc, bool bProcessSync)
{
    return m_DrvMgr.addMsgHandler(S, F, pFunc, bProcessSync);
}

bool HostCntl::runSendAsync(PTH_START ThreadFunction, 
                            void* pvParam)
{
    return m_DrvMgr.runSendAsync(ThreadFunction, pvParam);
}

smError HostCntl::sendSECSMsg(const ASMsg& sendMsg, ASMsg& recvMsg)
{
    return m_DrvMgr.sendSECSMsg(sendMsg, recvMsg);
}

smError HostCntl::sendSMLMsg(const std::string& sendMsg, 
                             std::string& recvMsg, ASMsg* recvMsgDI)
{
    return m_DrvMgr.sendSMLMsg(sendMsg, recvMsg, recvMsgDI);
}

bool HostCntl::isConnectionEstablished() const
{
	return m_DrvMgr.isConnectionEstablished();
}

void HostCntl::setHandle(int iHandle)
{
	m_DrvMgr.setHandle(iHandle);
}

int HostCntl::getHandle() const
{
	return m_DrvMgr.getHandle();
}

void HostCntl::setUserData(void* pvData)
{
    m_DrvMgr.setUserData(pvData);
}

void* HostCntl::getUserData()
{
    return m_DrvMgr.getUserData();
}

void HostCntl::setNoteEstabComm(NoteEstabComm* pEstabComm)
{
	m_DrvMgr.setNoteEstabComm(pEstabComm);
}

void HostCntl::setNoteSendRecv(NoteSendRecv* pSendRecv)
{
	m_DrvMgr.setNoteSendRecv(pSendRecv);
}

void HostCntl::setNoteEventReport(NoteEventReport* pEventReport)
{
    m_DrvMgr.setNoteEventReport(pEventReport);
}

void HostCntl::setNoteAlarmReport(NoteAlarmReport* pAlarmReport)
{
    m_DrvMgr.setNoteAlarmReport(pAlarmReport);
}

void HostCntl::setNoteTerminalMsg(NoteTerminalMsg* pTerminalMsg)
{
    m_DrvMgr.setNoteTerminalMsg(pTerminalMsg);
}

void HostCntl::setNoteS9Error(NoteS9Error* pS9Error)
{
    m_DrvMgr.setNoteS9Error(pS9Error);
}

void HostCntl::setNoteUpdateUI(NoteUpdateUI* pUpdateUI)
{
    m_DrvMgr.setNoteUpdateUI(pUpdateUI);
}

NoteUpdateUI* HostCntl::getNoteUpdateUI()
{
    return m_DrvMgr.getNoteUpdateUI();
}
