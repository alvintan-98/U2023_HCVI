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
    if (state == POWER_OFF)
        return "PowerOff";
    else if (state == GEM_READY)
        return "GemReady";
    else if (state == INIT)
        return "Init";
    else if (state == INIT_WITH_ALARMS)
        return "InitWithAlarms";
    else if (state == IDLE)
        return "Idle";
    else if (state == IDLE_WITH_ALARMS)
        return "IdleWithAlarms";
    else if (state == SETTING_UP)
        return "SettingUp";
    else if (state == READY)
        return "Ready";
    else if (state == EXECUTING)
        return "Executing";
    else if (state == PAUSING)
        return "Pausing";
    else if (state == PAUSED)
        return "Paused";
    else if (state == CHECKING)
        return "Checking";
    else if (state == ALARM_PAUSED)
        return "AlarmPaused";
    else if (state == ABORTING)
        return "Aborting";
    else if (state == STOPPING)
        return "Stopping";
    else
        return "Unknown";
}

const char* TSEMProcessState::getProcessStateDesc(eTSEMState state)
{
    if (state == POWER_OFF)
        return "POWER_OFF";
    else if (state == GEM_READY)
        return "GEM_READY";
    else if (state == INIT)
        return "INIT";
    else if (state == INIT_WITH_ALARMS)
        return "INIT_WITH_ALARMS";
    else if (state == IDLE)
        return "IDLE";
    else if (state == IDLE_WITH_ALARMS)
        return "IDLE_WITH_ALARMS";
    else if (state == SETTING_UP)
        return "SETTING_UP";
    else if (state == READY)
        return "READY";
    else if (state == EXECUTING)
        return "EXECUTING";
    else if (state == PAUSING)
        return "PAUSING";
    else if (state == PAUSED)
        return "PAUSED";
    else if (state == CHECKING)
        return "CHECKING";
    else if (state == ALARM_PAUSED)
        return "ALARM_PAUSED";
    else if (state == ABORTING)
        return "ABORTING";
    else if (state == STOPPING)
        return "STOPPING";
    else
        return "UNKNOWN";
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
            m_CurProcessState == READY ||
            m_CurProcessState == EXECUTING)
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
            if( m_CurProcessState == GEM_READY ||
                m_CurProcessState == INIT_WITH_ALARMS)
            {
                bRet = true;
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
                m_CurProcessState == SETTING_UP ||
                m_CurProcessState == ABORTING ||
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
                m_CurProcessState == CHECKING)
            {
                bRet = true;
            }
        }
        break;
        case READY:
        {
            if( m_CurProcessState == SETTING_UP ||
                m_CurProcessState == EXECUTING ||
                m_CurProcessState == CHECKING)
            {
                bRet = true;
            }
        }
        break;
        case EXECUTING:
        {
            if( m_CurProcessState == READY ||
                m_CurProcessState == CHECKING)
            {
                bRet = true;
            }
        }
        break;
        case PAUSING:
        {
            if( m_CurProcessState == SETTING_UP ||
                m_CurProcessState == READY ||
                m_CurProcessState == EXECUTING)
            {
                bRet = true;
            }
        }
        break;
        case PAUSED:
        {
            if( m_CurProcessState == PAUSING ||
                m_CurProcessState == CHECKING ||
                m_CurProcessState == ALARM_PAUSED)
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
        case ALARM_PAUSED:
        {
            if( m_CurProcessState == SETTING_UP ||
                m_CurProcessState == READY ||
                m_CurProcessState == EXECUTING ||
                m_CurProcessState == PAUSED ||
                m_CurProcessState == PAUSING ||
                m_CurProcessState == CHECKING)
            {
                bRet = true;
            }
        }
        break;
        case ABORTING:
        {
            if( m_CurProcessState == SETTING_UP ||
                m_CurProcessState == READY ||
                m_CurProcessState == EXECUTING ||
                m_CurProcessState == CHECKING ||
                m_CurProcessState == PAUSING ||
                m_CurProcessState == PAUSED ||
                m_CurProcessState == ALARM_PAUSED ||
                m_CurProcessState == STOPPING)
            {
                bRet = true;
            }
        }
        break;
        case STOPPING:
        {
            if( m_CurProcessState == SETTING_UP ||
                m_CurProcessState == READY ||
                m_CurProcessState == EXECUTING ||
                m_CurProcessState == CHECKING ||
                m_CurProcessState == PAUSING ||
                m_CurProcessState == PAUSED ||
                m_CurProcessState == ALARM_PAUSED)
            {
                bRet = true;
            }
        }
        break;
        
        default:
        break;
    }

    return bRet;
}
