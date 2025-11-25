//-----------------------------------------------------------------------------
//
//  Workfile:       TSEMProcessState.cpp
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
#include "TSEMProcessState.h"
#include "libcgemIF.h"
#include <assert.h>

TSEMProcessState::TSEMProcessState(const cgemCB* pCB)
    : m_CurProcessState(POWER_OFF)
    , m_PrevProcessState(PROCESS_STATE_UNKNOWN)
    , m_PrevProcessingState(PROCESS_STATE_UNKNOWN)
    , m_pCB(pCB)
{
}

TSEMProcessState::~TSEMProcessState()
{
}

const char* TSEMProcessState::getProcessStateEventName(eTSEMState state)
{
    const char* stateName[] = {  "GemReady",
                                 "Initializing",
                                 "InitializeAlarm",
                                 "Idle",
                                 "IdleAlarm",
                                 "SettingUp",
                                 "Ready",
                                 "DieTest",
                                 "LotTest",
                                 "Stopping",
                                 "Pausing",
                                 "Paused",
                                 "AlarmPaused",
                                 "Resetting",
                                 "Resuming",
                                 "Checking",
                                 "Aborting",
                                 "Aborted",
                                 "PausedSettingUp"
                                 "None",
                                 "WarningUnknownState"
                               };

    if (state == POWER_OFF)
        return "PowerOff";

#ifdef DEBUG
    assert(state <= PROCESS_STATE_UNKNOWN);
#endif
    // Make safe against unexpected process states
    if(state >= PROCESS_STATE_UNKNOWN)
    {
        state = PROCESS_STATE_UNKNOWN;
    }

    return stateName[state];
}

const char* TSEMProcessState::getProcessStateDesc(eTSEMState state)
{
    const char* stateName[] = {  "GEM_READY",
                                 "INIT",
                                 "INIT_WITH_ALARMS",
                                 "IDLE",
                                 "IDLE_WITH_ALARMS",
                                 "SETTING_UP",
                                 "READY",
                                 "DIE_TEST",
                                 "LOT_TEST",
                                 "STOPPING",
                                 "PAUSING",
                                 "PAUSED",
                                 "ALARM_PAUSED",
                                 "RESETTING",
                                 "RESUMING",
                                 "CHECKING",
                                 "ABORTING",
                                 "ABORTED",
                                 "PAUSED_SETTING_UP",
                                 "NONE",
                                 "UNKNOWN"
                               };

/*
    const char* stateName[] = {  "GEM_READY",
                                 "INITIALIZING",
                                 "INITIALIZE_ALARM",
                                 "IDLE",
                                 "IDLE_ALARM",
                                 "SETTING_UP",
                                 "READY",
                                 "DIE_TEST",
                                 "LOT_TEST",
                                 "STOPPING",
                                 "PAUSING",
                                 "PAUSED",
                                 "ALARM_PAUSED",
                                 "RESETTING",
                                 "NONE",
                                 "UNKNOWN"
                               };
*/

    if (state == POWER_OFF)
        return "PowerOff";

#ifdef DEBUG
    assert(state <= PROCESS_STATE_UNKNOWN);
#endif
    // Make safe against unexpected process states
    if(state >= PROCESS_STATE_UNKNOWN)
    {
        state = PROCESS_STATE_UNKNOWN;
    }

    return stateName[state];
}

bool TSEMProcessState::switchTo(eTSEMState newState)
{
    bool bRet = false;
    if (canSwitchTo(newState))
    {
        cgemPS ps;

        //before PS change
        fillPS(ps);
        m_pCB->m_pfnNotify(m_pCB->m_pvCtx, cgemNotify_PSChange_Before, &ps);

        //perform the PS change
        m_PrevProcessState = m_CurProcessState;
        m_CurProcessState = newState;

        if (m_CurProcessState == SETTING_UP ||
            m_CurProcessState == READY      ||
            m_CurProcessState == DIE_TEST   ||
            m_CurProcessState == LOT_TEST
            )
        {
            m_PrevProcessingState = newState;
        }

        //after PS change
        fillPS(ps);
        m_pCB->m_pfnNotify(m_pCB->m_pvCtx, cgemNotify_PSChange_After, &ps);
        
        bRet = true;
    }

    return bRet;
}


void TSEMProcessState::fillPS(cgemPS& ps) const
{
    ps.m_iCurProcessState = m_CurProcessState;
    ps.m_iPrevProcessState = m_PrevProcessState;
    ps.m_iPrevProcessingState = m_PrevProcessingState;
}

bool TSEMProcessState::canSwitchTo(eTSEMState newState)
{
    bool bRet = false;

    //TSEM process states transition table
    switch (newState)
    {
        case POWER_OFF:
        {
            if( m_CurProcessState == 0)
            {
                bRet = true;
            }
        }
        break;
        case GEM_READY:
        {
            if( m_CurProcessState == POWER_OFF ||
                m_CurProcessState == INIT_WITH_ALARMS ||
                m_CurProcessState == IDLE_WITH_ALARMS ||
                m_CurProcessState == IDLE)
            {
                bRet = true;
            }
        }
        break;
        case INIT:
        {
            //if( m_CurProcessState == GEM_READY  ||
            //    m_CurProcessState == INIT_WITH_ALARMS  ||
            //    m_CurProcessState == IDLE_WITH_ALARMS  ||
            //    m_CurProcessState == ALARM_PAUSED ||
            //    m_CurProcessState == PAUSED  ||
            //    m_CurProcessState == IDLE)
            {
                bRet = true;   // Restart Tester can be called anytime
            }
        }
        break;
        case INIT_WITH_ALARMS:
        {
            if( m_CurProcessState == INIT)
            {
                bRet = true;
            }
        }
        break;
        case IDLE:
        {
            if( m_CurProcessState == INIT ||
                m_CurProcessState == IDLE_WITH_ALARMS ||
                m_CurProcessState == SETTING_UP ||   // To swith to IDLE before setting an alarm if loading fails
                m_CurProcessState == STOPPING)
            {
                bRet = true;
            }
        }
        break;
        case IDLE_WITH_ALARMS:
        {
            if( m_CurProcessState == IDLE)
            {
                bRet = true;
            }
        }
        break;
        case SETTING_UP:
        {
            if( m_CurProcessState == IDLE || 
                m_CurProcessState == CHECKING ||
                m_CurProcessState == ALARM_PAUSED ||  // When setting/clearing alarms during loading it switches to and back from ALARM_PAUSED
                m_CurProcessState == IDLE_WITH_ALARMS)
            {
                bRet = true;
            }
        }
        break;
        case READY:
        {
            if( m_CurProcessState == SETTING_UP ||
                m_CurProcessState == ALARM_PAUSED ||  // <-- to restore after alarm
//                m_CurProcessState == RESETTING  ||
                m_CurProcessState == PAUSED  ||
                m_CurProcessState == CHECKING ||
                // m_CurProcessState == DIE_TEST   ||  // Since Tech. Intervention support it should return to PAUSED from DIE_TEST
                m_CurProcessState == LOT_TEST)
            {
                bRet = true;
            }
        }
        break;

        case DIE_TEST:
        {
            // after Technical Intervention implementation switching to DIE_TEST from READY was dropped (along with SINGLE_START command)
            if( // m_CurProcessState == READY ||
                m_CurProcessState == CHECKING ||
                m_CurProcessState == ALARM_PAUSED ||  // <-- to restore after alarm
                m_CurProcessState == PAUSED)   // <-- to support PAUSED -> DIE_TEST on SINGLE_START (ST)
            {
                bRet = true;
            }
        }
        break;
        case LOT_TEST:
        {
            if( m_CurProcessState == READY ||
                m_CurProcessState == RESETTING  ||
                m_CurProcessState == CHECKING  ||
                m_CurProcessState == ALARM_PAUSED)  // <- to restore after alarm.
                // || m_CurProcessState == PAUSED)  
            {
                bRet = true;
            }
        }
        break;
        case PAUSING:
        {
            if( m_CurProcessState == READY 
                || m_CurProcessState == LOT_TEST
                || m_CurProcessState == ALARM_PAUSED
                || m_CurProcessState == PAUSED_SETTING_UP)
            {
                bRet = true;
            }
        }
        break;
        case PAUSED:
        {
            if( m_CurProcessState == PAUSING
                || m_CurProcessState == READY
                || m_CurProcessState == ALARM_PAUSED
                || m_CurProcessState == CHECKING
                || m_CurProcessState == RESETTING
                || m_CurProcessState == DIE_TEST
                || m_CurProcessState == LOT_TEST
                || m_CurProcessState == PAUSED_SETTING_UP)
            {
                bRet = true;
            }
        }
        break;

        case PAUSED_SETTING_UP:
        {
            if( m_CurProcessState == PAUSED
                || m_CurProcessState == ALARM_PAUSED)  
            {
                bRet = true;
            }
        }
        break;

        case ALARM_PAUSED:
        {
            if( m_CurProcessState == PAUSING    ||
                m_CurProcessState == PAUSED     ||
                m_CurProcessState == PAUSED_SETTING_UP     ||
                m_CurProcessState == CHECKING   ||
                m_CurProcessState == SETTING_UP ||
                m_CurProcessState == READY      ||
                m_CurProcessState == STOPPING   ||
                m_CurProcessState == DIE_TEST   ||
                m_CurProcessState == LOT_TEST)
            {
                bRet = true;
            }
        }
        break;
        case STOPPING:
        {
            if( m_CurProcessState == SETTING_UP   ||
                m_CurProcessState == ALARM_PAUSED ||      // <- to restore after alarm.
                m_CurProcessState == CHECKING     ||
                m_CurProcessState == PAUSED       ||
                m_CurProcessState == PAUSED_SETTING_UP     ||
                m_CurProcessState == READY )
            {
                bRet = true;
            }
        }
        break;

        case CHECKING:
        {
            if( m_CurProcessState == PAUSED)
            {
                bRet = true;
            }
        }
        break;

        case RESETTING:
        {
            if( m_CurProcessState == LOT_TEST   ||
                m_CurProcessState == DIE_TEST   ||
                m_CurProcessState == PAUSED     || // HIS is ambiguos about PAUSED, but GW supports it
                m_CurProcessState == ALARM_PAUSED )
            {
                bRet = true;
            }
        }
        
        default:  ;
    }

    return bRet;
}

