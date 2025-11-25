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


enum eTSEMState 
{ 
    POWER_OFF              = 30,
    GEM_READY              =  0,
    INIT                   =  1,
    INIT_WITH_ALARMS       =  2,
    IDLE                   =  3,
    IDLE_WITH_ALARMS       =  4,
    SETTING_UP             =  5,
    READY                  =  6,
    DIE_TEST               =  7,
    LOT_TEST               =  8,
    STOPPING               =  9,
    PAUSING                = 10,
    PAUSED                 = 11,
    ALARM_PAUSED           = 12,
    RESETTING              = 13,
    RESUMING               = 14,
    CHECKING               = 15,
    ABORTING               = 16,
    ABORTED                = 17,
    PAUSED_SETTING_UP      = 18,
    NONE                   = 19,
    PROCESS_STATE_UNKNOWN  = 20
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
