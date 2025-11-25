//-----------------------------------------------------------------------------
//
//  Workfile:       ARAMSCtrlK3.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        20/1/2006 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    ARAMS controller class for Kalos 3.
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

#include "ARAMSCtrlK3.h"
#include "EquipAPI.h"
#include "CfgEquip.h"

using namespace cgem;

ARAMSCtrlK3::ARAMSCtrlK3(EquipAPI* pDrv)
    : m_pDrv(pDrv)
{

}

ARAMSCtrlK3::~ARAMSCtrlK3()
{

}

ARAMSCtrlK3* ARAMSCtrlK3::getInstance(EquipAPI* pDrv)
{
    ARAMSCtrlK3* pARAMS = new ARAMSCtrlK3(pDrv);
    pARAMS->init(pDrv->getTableMgr());
    return pARAMS;
}

void ARAMSCtrlK3::doneInstance(ARAMSCtrlK3* pARAMS)
{
    if(pARAMS)
    {
        pARAMS->done();
        delete pARAMS;
    }
}

bool ARAMSCtrlK3::onBeforeStateChange(const char* pszPrevState, 
                                      const char* pszCurState)
{
    return true;
}

bool ARAMSCtrlK3::onAfterStateChange(const char* pszPrevState, 
                                     const char* pszCurState)
{
    return true;
}

void ARAMSCtrlK3::setVarValue(const char* pszVarName, 
                              const void* pValue, 
                              SECS_COUNT nCount)
throw (CGEMErr)
{
    m_pDrv->getCfg()->setVarValue(pszVarName, pValue, nCount);
}

SECS_COUNT ARAMSCtrlK3::getVarValue(const char* pszVarName, 
                                    void* pValue) const
throw (CGEMErr)
{
    return m_pDrv->getCfg()->getVarValue(pszVarName, pValue);;
}

void ARAMSCtrlK3::noteEvent(const char* pszCEName)
throw (CGEMErr)
{
    m_pDrv->getCfg()->noteEvent(pszCEName);
}

void ARAMSCtrlK3::noteAlarm(const char* pszALName, bool bOn)
throw (CGEMErr)
{
    m_pDrv->getCfg()->noteAlarm(pszALName, bOn);
}

void ARAMSCtrlK3::getAlarmData(const char* pszALName, VID& nID, 
                               std::string& sAlarmText) 
throw (CGEMErr)
{
    const CfgItemAL* pAL = m_pDrv->getCfg()->getCfgItemAL(pszALName);
    nID = pAL->getID();
    sAlarmText = pAL->getALTX();
}

void ARAMSCtrlK3::onError(const char* pszFrom, const char* pszMsg)
{
    m_pDrv->onError(pszFrom, pszMsg);
}


