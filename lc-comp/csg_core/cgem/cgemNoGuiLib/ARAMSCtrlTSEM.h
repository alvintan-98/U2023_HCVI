#ifndef ARAMSCtrlTSEM_h_included
#define ARAMSCtrlTSEM_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       ARAMSCtrlTSEM.h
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

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "ARAMSCtrl.h"

namespace cgem
{

class EquipAPI;

class ARAMSCtrlTSEM : public ARAMSCtrl
{
public:
    static ARAMSCtrlTSEM* getInstance(EquipAPI* pDrv);
    static void doneInstance(ARAMSCtrlTSEM* pARAMS);

private:
    ARAMSCtrlTSEM(EquipAPI* pDrv);
	virtual ~ARAMSCtrlTSEM();

    ARAMSCtrlTSEM(const ARAMSCtrlTSEM& other);
    ARAMSCtrlTSEM& operator = (const ARAMSCtrlTSEM& other);
    
    virtual bool onBeforeStateChange(const char* pszCurState, 
        const char* pszNewState);

    virtual bool onAfterStateChange(const char* pszPrevState, 
        const char* pszCurState);

    virtual void setVarValue(const char* pszVarName, 
        const void* pValue, SECS_COUNT nCount = 1);

    virtual SECS_COUNT getVarValue(const char* pszVarName, 
        void* pValue) const;

    virtual void noteEvent(const char* pszCEName);

    virtual void noteAlarm(const char* pszALName, 
        bool bOn);

    virtual void getAlarmData(const char* pszALName, 
        VID& nID, std::string& sAlarmText);

    virtual void onError(const char* pszFrom, 
        const char* pszMsg);

    EquipAPI* m_pDrv;
};

}; //namespace cgem

#endif // #ifndef ARAMSCtrlTSEM_h_included
