//-----------------------------------------------------------------------------
//
//  Workfile:       EquipCntl.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia 2004
//
//  Version:        1.0
//
//  Date:           3/6/2004
//
//  Author:         Armen Margaryan
//
//  Description:    EquipCntl is a wrapper class for EquipDrvMgr class. This 
//                  class should be used to control GEM equipment
//
//-----------------------------------------------------------------------------
//
//  Modification history:
//
//  Date:           3/6/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission
//
//-----------------------------------------------------------------------------

#include "EquipDrvMgr.h"
#include "EquipCntl.h"
#include "Logger.h"
#include "SECSPrmHandlers.h"
#include "SECSSecHandlers.h"

#include "TimeMaterialize.h"

EquipCntl::EquipCntl()
{
    m_pDrvMgr = NULL;
    m_pTM = NULL;
    
    m_bIsRun = false;
    m_bIsInit = false;
    m_bIsDone = false;
}

EquipCntl::~EquipCntl()
{
    done();
}

void EquipCntl::init(const std::string& sRuntimePath,
                     const std::string& sCfgFileName,
                     const Logger& log) 
throw (CGEMErr)
{
    if (!m_bIsInit)
    {
        m_pDrvMgr = new EquipDrvMgr();
        m_pTM = new TimeMaterialize;
        
		try
		{
			m_pDrvMgr->init(sRuntimePath, sCfgFileName, log);

			m_pDrvMgr->addPrimaryHandler(1,  1,   ProcessS1F1,  false);
			m_pDrvMgr->addPrimaryHandler(1,  3,   ProcessS1F3,  false);
			m_pDrvMgr->addPrimaryHandler(1,  11,  ProcessS1F11, false);
			m_pDrvMgr->addPrimaryHandler(1,  13,  ProcessS1F13, false);
			m_pDrvMgr->addPrimaryHandler(1,  15,  ProcessS1F15, false);
			m_pDrvMgr->addPrimaryHandler(1,  17,  ProcessS1F17, false);

			m_pDrvMgr->addPrimaryHandler(2,  13,  ProcessS2F13, false);
			m_pDrvMgr->addPrimaryHandler(2,  15,  ProcessS2F15, false);
			m_pDrvMgr->addPrimaryHandler(2,  17,  ProcessS2F17, false);
			m_pDrvMgr->addPrimaryHandler(2,  23,  ProcessS2F23, false);
			m_pDrvMgr->addPrimaryHandler(2,  25,  ProcessS2F25, false);
			m_pDrvMgr->addPrimaryHandler(2,  29,  ProcessS2F29, false);
			m_pDrvMgr->addPrimaryHandler(2,  31,  ProcessS2F31, false);
			m_pDrvMgr->addPrimaryHandler(2,  33,  ProcessS2F33, false);
			m_pDrvMgr->addPrimaryHandler(2,  35,  ProcessS2F35, false);
			m_pDrvMgr->addPrimaryHandler(2,  37,  ProcessS2F37, false);
			m_pDrvMgr->addPrimaryHandler(2,  41,  ProcessS2F41, false);
			m_pDrvMgr->addPrimaryHandler(2,  43,  ProcessS2F43, false);
			m_pDrvMgr->addPrimaryHandler(2,  45,  ProcessS2F45, false);
			m_pDrvMgr->addPrimaryHandler(2,  47,  ProcessS2F47, false);

			m_pDrvMgr->addPrimaryHandler(5,  3,   ProcessS5F3,  false);
			m_pDrvMgr->addPrimaryHandler(5,  5,   ProcessS5F5,  false);
			m_pDrvMgr->addPrimaryHandler(5,  7,   ProcessS5F7,  false);

			m_pDrvMgr->addPrimaryHandler(6,  15,  ProcessS6F15, false);
			m_pDrvMgr->addPrimaryHandler(6,  17,  ProcessS6F17, false);
			m_pDrvMgr->addPrimaryHandler(6,  19,  ProcessS6F19, false);
			m_pDrvMgr->addPrimaryHandler(6,  21,  ProcessS6F21, false);
			m_pDrvMgr->addPrimaryHandler(6,  23,  ProcessS6F23, false);

			m_pDrvMgr->addPrimaryHandler(7,  1,   ProcessS7F1,  false);
			m_pDrvMgr->addPrimaryHandler(7,  3,   ProcessS7F3,  false);
			m_pDrvMgr->addPrimaryHandler(7,  5,   ProcessS7F5,  false);
			m_pDrvMgr->addPrimaryHandler(7,  17,  ProcessS7F17, false);
			m_pDrvMgr->addPrimaryHandler(7,  19,  ProcessS7F19, false);

			m_pDrvMgr->addPrimaryHandler(10,  3,  ProcessS10F3, false);
			m_pDrvMgr->addPrimaryHandler(10,  5,  ProcessS10F5, false);
            
            m_pDrvMgr->addPrimaryHandler(13,  1,  ProcessS13F1, false);
			m_pDrvMgr->addPrimaryHandler(13,  3,  ProcessS13F3, false);
            m_pDrvMgr->addPrimaryHandler(13,  5,  ProcessS13F5, false);
            m_pDrvMgr->addPrimaryHandler(13,  7,  ProcessS13F7, false);
            m_pDrvMgr->addPrimaryHandler(13,  9,  ProcessS13F9, false);
    
			m_pDrvMgr->addSecondaryHandler(1, 14, ProcessS1F14, true);
			m_pDrvMgr->addSecondaryHandler(5, 2,  ProcessS5F2,  true);
			m_pDrvMgr->addSecondaryHandler(6, 2,  ProcessS6F2,  true);
			m_pDrvMgr->addSecondaryHandler(6, 12, ProcessS6F2,  true);
			m_pDrvMgr->addSecondaryHandler(6, 14, ProcessS6F2,  true);

			m_pDrvMgr->getConfig().setVarMaterialization("GemDateTime", m_pTM);

			m_bIsInit = true;
			m_bIsRun = false;
			m_bIsDone = false;
		}
		catch(CGEMErr& E)
		{
			delete m_pDrvMgr;
			delete m_pTM;
			throw E;
		}
    }
}

void EquipCntl::run() 
throw (CGEMErr)
{
    if (!m_bIsRun)
    {
        m_pDrvMgr->run();
        m_bIsRun = true;
        m_bIsDone = false;
    }
}

void EquipCntl::done()
{
    if (!m_bIsDone)
    {
        if (m_bIsInit)
        {
            if (m_bIsRun)
            {
                m_pDrvMgr->done();
                m_bIsRun = false;
            }
            
            delete m_pDrvMgr;
            m_pDrvMgr = NULL;
    
            delete m_pTM;
            m_pTM = NULL;
        
            m_bIsInit = false;
        }
        m_bIsDone = true;
    }
}

eCGStateErr EquipCntl::enableLink() 
{
    return m_pDrvMgr->enableLink();
}

eCGStateErr EquipCntl::disableLink() 
{
    return m_pDrvMgr->disableLink();
}

eCGLinkState EquipCntl::getLinkState()
{
    return m_pDrvMgr->getLinkSM().getCurrentState();
}

eCGStateErr EquipCntl::goRemote() 
{
    return m_pDrvMgr->goRemote();
}

eCGStateErr EquipCntl::goLocal() 
{
    return m_pDrvMgr->goLocal();
}

eCGStateErr EquipCntl::goOffline() 
{
    return m_pDrvMgr->goOffline();
}

eCGStateErr EquipCntl::goOnline() 
{
    return m_pDrvMgr->goOnline();
}

eCGControlState EquipCntl::getControlState()
{
    return m_pDrvMgr->getControlSM().getState();
}

void EquipCntl::getVIDList(std::list<VID>& lstVID, 
                eGemVarType varType, bool bPublic)
{
    m_pDrvMgr->getVIDList(lstVID, varType, bPublic);
}

uint32 EquipCntl::getVarCfgItemsCount() const
{
    return m_pDrvMgr->getVarCfgItemsCount();
}

const VarCfgItem* EquipCntl::getVarCfgItem(VID uiID) 
throw (CGEMErr)
{
    return m_pDrvMgr->getVarCfgItem(uiID);
}

const VarCfgItem* EquipCntl::getVarCfgItem(const std::string& sVarName) 
throw (CGEMErr)
{
    return m_pDrvMgr->getVarCfgItem(sVarName);
}

SECS_COUNT EquipCntl::getVarValue(VID uiID, void* pValue) 
throw (CGEMErr)
{
    return m_pDrvMgr->getVarValue(uiID, pValue);
}

SECS_COUNT EquipCntl::getVarValue(const std::string& sVarName, void* pValue) 
throw (CGEMErr)
{
    return m_pDrvMgr->getVarValue(sVarName, pValue);
}

void EquipCntl::setVarValue(VID uiID, const void* pValue, 
    SECS_COUNT nCount) throw (CGEMErr)
{
    m_pDrvMgr->setVarValue(uiID, pValue, nCount);
}

void EquipCntl::setVarValue(const std::string& sVarName, const void* pValue, 
    SECS_COUNT nCount) throw (CGEMErr)
{
    m_pDrvMgr->setVarValue(sVarName, pValue, nCount);
}

const CECfgItem* EquipCntl::getCECfgItem(VID uiID)
throw (CGEMErr)
{
    return m_pDrvMgr->getCECfgItem(uiID);
}

const CECfgItem* EquipCntl::getCECfgItem(const std::string& sCEName)
throw (CGEMErr)
{
    return m_pDrvMgr->getCECfgItem(sCEName);
}

void EquipCntl::getCEIDList(ListVID& lstCEID) 
{
    m_pDrvMgr->getCEIDList(lstCEID);
}

int EquipCntl::setEvent(VID uiID) 
throw (CGEMErr)
{
    return m_pDrvMgr->setEvent(uiID);
}

int EquipCntl::setEvent(const std::string& sCollEvent) 
throw (CGEMErr)
{
    return m_pDrvMgr->setEvent(sCollEvent);
}

const ALCfgItem* EquipCntl::getALCfgItem(VID uiID)
throw (CGEMErr)
{
    return m_pDrvMgr->getALCfgItem(uiID);
}

const ALCfgItem* EquipCntl::getALCfgItem(const std::string& sALName)
throw (CGEMErr)
{
    return m_pDrvMgr->getALCfgItem(sALName);
}

void EquipCntl::getALIDList(std::list<VID>& lstALID) 
{
    m_pDrvMgr->getALIDList(lstALID);
}


int EquipCntl::setAlarm(VID uiID) 
throw (CGEMErr)
{
    return m_pDrvMgr->setAlarm(uiID);
}

int EquipCntl::setAlarm(const std::string& sAlarmName) 
throw (CGEMErr)
{
    return m_pDrvMgr->setAlarm(sAlarmName);
}

int EquipCntl::clearAlarm(VID uiID) 
throw (CGEMErr)
{
    return m_pDrvMgr->clearAlarm(uiID);
}

int EquipCntl::clearAlarm(const std::string& sAlarmName) 
throw (CGEMErr)
{
    return m_pDrvMgr->clearAlarm(sAlarmName);
}

int EquipCntl::requestTimeFromHost(std::string& sHostDateTime) 
throw (CGEMErr)
{
    return m_pDrvMgr->requestTimeFromHost(sHostDateTime);
}

int EquipCntl::sendTerminalTextMsg(const char* pszMsg, SECS_B TID, SECS_B& ACKC10) 
throw (CGEMErr)
{
    return m_pDrvMgr->sendTerminalTextMsg(pszMsg, TID, ACKC10);
}

int EquipCntl::sendTerminalTextMsgAck() 
throw (CGEMErr)
{
    return m_pDrvMgr->sendTerminalTextMsgAck();
}

int EquipCntl::uploadPPToHost(const char* pszPPID, SECS_B& ACKC7) 
throw (CGEMErr)
{
    return m_pDrvMgr->uploadPPToHost(pszPPID, ACKC7);
}

int EquipCntl::downloadPPFromHost(const char* pszPPID, bool& bWriteStatus) 
throw (CGEMErr)
{
    return m_pDrvMgr->downloadPPFromHost(pszPPID, bWriteStatus);
}

int EquipCntl::sendSECSMsg(const ASMsg& sendMsg, ASMsg& recvMsg) 
throw (CGEMErr)
{
    return m_pDrvMgr->sendSECSMsg(sendMsg, recvMsg);
}

int EquipCntl::postSECSMsg(const ASMsg& sendMsg) 
throw (CGEMErr)
{
    return m_pDrvMgr->postSECSMsg(sendMsg);
}

void EquipCntl::regRC2Instance(RC2Equip* pRC2Equip)
{
    m_pDrvMgr->regRC2Instance(pRC2Equip);
}

const char* EquipCntl::getMDLN()
{
    return m_pDrvMgr->getMDLN();
}

const char* EquipCntl::getSOFTREV()
{
    return m_pDrvMgr->getSOFTREV();
}

const char* EquipCntl::getPPDir() const
{ 
    return m_pDrvMgr->getPPDir(); 
}

const char* EquipCntl::getDeviceConfigFileName() const
{
    return m_pDrvMgr->getDeviceConfigFileName();
}

Logger* EquipCntl::getLog() const
{
    return m_pDrvMgr->getLog(); 
}

RC2Equip* EquipCntl::getRC2() const 
{
    return m_pDrvMgr->getRC2();
}

void EquipCntl::setMessageSendRecvLog(bool bMessageLogOn)
{
    m_pDrvMgr->setMessageSendRecvLog(bMessageLogOn);
}
