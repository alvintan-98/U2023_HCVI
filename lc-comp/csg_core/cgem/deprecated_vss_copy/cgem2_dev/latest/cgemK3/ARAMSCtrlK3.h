#ifndef ARAMSCtrlK3_h_included
#define ARAMSCtrlK3_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       ARAMSCtrlK3.h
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

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "ARAMSCtrl.h"

namespace cgem
{

class EquipAPI;

class ARAMSCtrlK3 : public ARAMSCtrl
{
public:
    static ARAMSCtrlK3* getInstance(EquipAPI* pDrv);
    static void doneInstance(ARAMSCtrlK3* pARAMS);

private:
    ARAMSCtrlK3(EquipAPI* pDrv);
	virtual ~ARAMSCtrlK3();

    ARAMSCtrlK3(const ARAMSCtrlK3& other);
    ARAMSCtrlK3& operator = (const ARAMSCtrlK3& other);
    
    virtual bool onBeforeStateChange(const char* pszCurState, 
        const char* pszNewState);

    virtual bool onAfterStateChange(const char* pszPrevState, 
        const char* pszCurState);

    virtual void setVarValue(const char* pszVarName, 
        const void* pValue, SECS_COUNT nCount = 1) throw (CGEMErr);

    virtual SECS_COUNT getVarValue(const char* pszVarName, 
        void* pValue) const throw (CGEMErr);

    virtual void noteEvent(const char* pszCEName) throw (CGEMErr);

    virtual void noteAlarm(const char* pszALName, 
        bool bOn) throw (CGEMErr);

    virtual void getAlarmData(const char* pszALName, 
        VID& nID, std::string& sAlarmText) throw (CGEMErr);

    virtual void onError(const char* pszFrom, 
        const char* pszMsg);

    EquipAPI* m_pDrv;
};

}; //namespace cgem

#endif // #ifndef ARAMSCtrlK3_h_included
