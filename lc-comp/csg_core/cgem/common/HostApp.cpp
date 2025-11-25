//-----------------------------------------------------------------------------
//
//  Workfile:       HostApp.cpp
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
//  Description:    HostApp manages HostCntl objects creation, initialization
//					and destruction
//					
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

#include "HostApp.h"
#include "DefMsg.h"

#include <assert.h>

HostApp::HostApp()
{
    m_sConfigFile = "";
    m_bIsRun = false;
    m_bIsInit = false;
    m_pLog = NULL;
    m_pFailedHostCntl = NULL;
}

HostApp::~HostApp()
{
    if (m_bIsRun)
    {
        done();
    }

    VecHostCntl::iterator iter;
    for (iter = m_vecHostCntl.begin(); iter != m_vecHostCntl.end(); ++iter)
    {
        HostCntl* pHostCntl = (*iter);
        delete pHostCntl;
    }
}

void HostApp::init(const char* pszRuntimePath, const char* pszConfigFile)
{
    if (!m_bIsInit)
    {
		assert(pszRuntimePath);
		assert(pszConfigFile);
		
		m_sRTPath = pszRuntimePath;
        m_sConfigFile = m_sRTPath + "/" + pszConfigFile;

        m_cfg.LoadXML(m_sConfigFile.c_str());

        initHostCntl();
        m_bIsInit = true;
    }
}

void HostApp::run()
{
    if (!m_bIsRun)
    {
        VecHostCntl::iterator iter;
        for (iter = m_vecHostCntl.begin(); iter != m_vecHostCntl.end(); ++iter)
        {
            HostCntl* pHostCntl = NULL;
            try
            {
                pHostCntl = (*iter);
                pHostCntl->run();
                m_pLog->add(Info, pHostCntl->getDescription(), "Controller is started");
            }
            catch(...)
            {
                m_pFailedHostCntl = pHostCntl;
                throw;
            }
        }
        m_bIsRun = true;
    }
}

void HostApp::done()
{
    if (m_bIsRun)
    {
        VecHostCntl::iterator iter;
        for (iter = m_vecHostCntl.begin(); iter != m_vecHostCntl.end(); ++iter)
        {
        
            HostCntl* pHostCntl = (*iter);
            std::string sDesc = pHostCntl->getDescription();
            pHostCntl->done();

            m_pLog->add(Info, sDesc.c_str(), "Controller is stopped");
        }
        m_bIsRun = false;   
    }
}

uint32 HostApp::getHostCntlCount()
{
    return m_vecHostCntl.size();
}


HostCntl* HostApp::getHostCntl(uint32 uiId)
{
    if (uiId < getHostCntlCount())
        return m_vecHostCntl[uiId];
    else
        return NULL;
}

void HostApp::initHostCntl()
{
    uint32 i = 0;
    SysCfgItem* pSysCfg = m_cfg.GetSysCfg();
	
    for (i = 0; i < m_cfg.GetItemsCount(); ++i)
    {
        HostCfgItem* pCfg = m_cfg.GetCfgAt(i);
        HostCntl* pHostCntl = new HostCntl();

        setMsgHandlers(pHostCntl, pSysCfg->getMessageHandlersStatus());
        //setMsgHandlers(pHostCntl, true);
		
        pHostCntl->init(pSysCfg, pCfg, m_pLog);
		
        m_vecHostCntl.push_back(pHostCntl);
		pHostCntl->setHandle(i);
    }
}

void HostApp::setMsgHandlers(HostCntl* pHostCntl, bool bSyncMsgHandlers)
{
    pHostCntl->addMsgHandler(1, 1,  ProcessS1F1,  bSyncMsgHandlers);
    pHostCntl->addMsgHandler(1, 13, ProcessS1F13, bSyncMsgHandlers);
    pHostCntl->addMsgHandler(2, 17, ProcessS2F17, bSyncMsgHandlers);
    pHostCntl->addMsgHandler(5, 1 , ProcessS5F1,  bSyncMsgHandlers);
	pHostCntl->addMsgHandler(6, 1,  ProcessS6F1,  bSyncMsgHandlers);
    pHostCntl->addMsgHandler(6, 3,  ProcessS6F3,  bSyncMsgHandlers);
    pHostCntl->addMsgHandler(6, 9,  ProcessS6F9,  bSyncMsgHandlers);
    pHostCntl->addMsgHandler(6, 11, ProcessS6F11, bSyncMsgHandlers);
    pHostCntl->addMsgHandler(6, 13, ProcessS6F13, bSyncMsgHandlers);
    pHostCntl->addMsgHandler(9, 1,  ProcessS9F1,  bSyncMsgHandlers);
    pHostCntl->addMsgHandler(9, 3,  ProcessS9F3,  bSyncMsgHandlers);
    pHostCntl->addMsgHandler(9, 5,  ProcessS9F5,  bSyncMsgHandlers);
    pHostCntl->addMsgHandler(9, 7,  ProcessS9F7,  bSyncMsgHandlers);
    pHostCntl->addMsgHandler(9, 9,  ProcessS9F9,  bSyncMsgHandlers);
    pHostCntl->addMsgHandler(9, 11, ProcessS9F11, bSyncMsgHandlers);
    pHostCntl->addMsgHandler(9, 13, ProcessS9F13, bSyncMsgHandlers);
    pHostCntl->addMsgHandler(10,1,  ProcessS10F1, bSyncMsgHandlers);
}

void HostApp::setNoteEstabComm(NoteEstabComm* pEstabComm)
{
	VecHostCntl::iterator iter;
    for (iter = m_vecHostCntl.begin(); iter != m_vecHostCntl.end(); ++iter)
    {
        HostCntl* pHostCntl = (*iter);
        pHostCntl->setNoteEstabComm(pEstabComm);
    }
}

void HostApp::setNoteSendRecv(NoteSendRecv* pSendRecv)
{
	VecHostCntl::iterator iter;
    for (iter = m_vecHostCntl.begin(); iter != m_vecHostCntl.end(); ++iter)
    {
        HostCntl* pHostCntl = (*iter);
        pHostCntl->setNoteSendRecv(pSendRecv);
    }
}

void HostApp::setNoteEventReport(NoteEventReport* pEventReport)
{
	VecHostCntl::iterator iter;
    for (iter = m_vecHostCntl.begin(); iter != m_vecHostCntl.end(); ++iter)
    {
        HostCntl* pHostCntl = (*iter);
        pHostCntl->setNoteEventReport(pEventReport);
    }
}

void HostApp::setNoteAlarmReport(NoteAlarmReport* pAlarmReport)
{
	VecHostCntl::iterator iter;
    for (iter = m_vecHostCntl.begin(); iter != m_vecHostCntl.end(); ++iter)
    {
        HostCntl* pHostCntl = (*iter);
        pHostCntl->setNoteAlarmReport(pAlarmReport);
    }
}

void HostApp::setNoteTerminalMsg(NoteTerminalMsg* pTerminalMsg)
{
    VecHostCntl::iterator iter;
    for (iter = m_vecHostCntl.begin(); iter != m_vecHostCntl.end(); ++iter)
    {
        HostCntl* pHostCntl = (*iter);
        pHostCntl->setNoteTerminalMsg(pTerminalMsg);
    }
}

void HostApp::setNoteS9Error(NoteS9Error* pS9Error)
{
    VecHostCntl::iterator iter;
    for (iter = m_vecHostCntl.begin(); iter != m_vecHostCntl.end(); ++iter)
    {
        HostCntl* pHostCntl = (*iter);
        pHostCntl->setNoteS9Error(pS9Error);
    }
}

void HostApp::setNoteUpdateUI(NoteUpdateUI* pUpdateUI)
{
    VecHostCntl::iterator iter;
    for (iter = m_vecHostCntl.begin(); iter != m_vecHostCntl.end(); ++iter)
    {
        HostCntl* pHostCntl = (*iter);
        pHostCntl->setNoteUpdateUI(pUpdateUI);
    }
}
