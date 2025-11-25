//-----------------------------------------------------------------------------
//
//  Workfile:       ARAMSCtrlTSEM.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        20/1/2006 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    ARAMS controller class for TSEM compliant equipment.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           20/1/2006
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#include "ARAMSCtrlTSEM.h"
#include "EquipAPI.h"
#include "CfgEquip.h"

using namespace cgem;

ARAMSCtrlTSEM::ARAMSCtrlTSEM(EquipAPI* pDrv)
    : m_pDrv(pDrv)
{

}

ARAMSCtrlTSEM::~ARAMSCtrlTSEM()
{

}

ARAMSCtrlTSEM* ARAMSCtrlTSEM::getInstance(EquipAPI* pDrv)
{
    ARAMSCtrlTSEM* pARAMS = new ARAMSCtrlTSEM(pDrv);
    pARAMS->init(pDrv->getTableMgr());
    return pARAMS;
}

void ARAMSCtrlTSEM::doneInstance(ARAMSCtrlTSEM* pARAMS)
{
    if(pARAMS)
    {
        pARAMS->done();
        delete pARAMS;
    }
}

bool ARAMSCtrlTSEM::onBeforeStateChange(const char* pszPrevState, 
                                      const char* pszCurState)
{
    return true;
}

bool ARAMSCtrlTSEM::onAfterStateChange(const char* pszPrevState, 
                                     const char* pszCurState)
{
    return true;
}

void ARAMSCtrlTSEM::setVarValue(const char* pszVarName, 
                              const void* pValue, 
                              SECS_COUNT nCount)
throw (CGEMErr)
{
    m_pDrv->getCfg()->setVarValue(pszVarName, pValue, nCount);
}

SECS_COUNT ARAMSCtrlTSEM::getVarValue(const char* pszVarName, 
                                    void* pValue) const
throw (CGEMErr)
{
    return m_pDrv->getCfg()->getVarValue(pszVarName, pValue);;
}

void ARAMSCtrlTSEM::noteEvent(const char* pszCEName)
throw (CGEMErr)
{
    m_pDrv->getCfg()->noteEvent(pszCEName);
}

void ARAMSCtrlTSEM::noteAlarm(const char* pszALName, bool bOn)
throw (CGEMErr)
{
    m_pDrv->getCfg()->noteAlarm(pszALName, bOn);
}

void ARAMSCtrlTSEM::getAlarmData(const char* pszALName, VID& nID, 
                               std::string& sAlarmText) 
throw (CGEMErr)
{
    const CfgItemAL* pAL = m_pDrv->getCfg()->getCfgItemAL(pszALName);
    nID = pAL->getID();
    sAlarmText = pAL->getALTX();
}

void ARAMSCtrlTSEM::onError(const char* pszFrom, const char* pszMsg)
{
    m_pDrv->onError(pszFrom, pszMsg);
}


