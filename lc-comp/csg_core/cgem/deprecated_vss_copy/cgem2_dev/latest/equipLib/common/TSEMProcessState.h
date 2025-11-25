#ifndef TSEMProcessState_h_included
#define TSEMProcessState_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       TSEMProcessState.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        6/7/2006 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    TSEM process state machine.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           6/7/2006
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------
#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include <string>

struct cgemCB;
struct cgemPS;

//TSEM process states
enum eTSEMState 
{ 
    POWER_OFF = 64,
    GEM_READY,
    INIT,
    INIT_WITH_ALARMS,
    IDLE,
    IDLE_WITH_ALARMS,
    SETTING_UP,
    READY,
    EXECUTING,
    PAUSING,
    PAUSED,
    CHECKING,
    ALARM_PAUSED,
    STOPPING,
    ABORTING,
    PROCESS_STATE_UNKNOWN
}; 

class TSEMProcessState
{
public:
    explicit TSEMProcessState(const cgemCB* pCB);
    virtual ~TSEMProcessState();
    
    eTSEMState getCurProcessState()
    {
        return m_CurProcessState;
    }
    
    eTSEMState getPrevProcessState()
    {
        return m_PrevProcessState;
    }
    
    eTSEMState getPrevProcessingProcessState()
    {
        return m_PrevProcessingState;
    }

    bool switchTo(eTSEMState newState);
    bool canSwitchTo(eTSEMState newState);

    static const char* getProcessStateDesc(eTSEMState state);
    static const char* getProcessStateEventName(eTSEMState state);

private:

    void fillPS(cgemPS& ps) const;

    eTSEMState m_CurProcessState;
    eTSEMState m_PrevProcessState;
    eTSEMState m_PrevProcessingState;
    const cgemCB* m_pCB;
};

#endif // #ifndef TSEMProcessState_h_included
