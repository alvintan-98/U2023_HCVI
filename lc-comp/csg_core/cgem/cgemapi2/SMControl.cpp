//-----------------------------------------------------------------------------
//
//  Workfile:       SMControl.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        20/6/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    GEM Control finite state model.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           2/5/2007
//  Author:         Armen Margaryan
//  Comment:        Modification in SMControl ctor allowing to switch to 
//                  Attempt online upon SMControl initialization.
//
//  Date:           20/6/2005
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#include "SMControl.h"
#include "EquipAPI.h"
#include "CfgEquip.h"

using namespace cgem;
using namespace amcl::mt;


SMControl::SMControl(EquipAPI* pDrv)
    : m_pDrv(pDrv)
    , m_CurControlState(cgCntlPowerOn)
    , m_PrevControlState(cgCntlPowerOn)
{
    eCGControlState state = getInitControlState();

    eCGStateErr ret;

    if (state == cgAttemptOnline)
    {
	state = cgOnlineRemote;
    }

    ret = switchTo(state);   

    if(ret != cgSE_OK && ret != cgSE_MsgSendErr)
    {
        const char* pszErrDesc = CGStatesDesc::getStateErrDesc(ret);
        throw CGEMErr(pszErrDesc);
    }
}

SMControl::~SMControl(void)
{
}

eCGControlState SMControl::getState()
{
    eCGControlState ret;
    {
        MutexLock lock(m_mutState);
        ret = m_CurControlState;
    }
    return ret;
}

bool SMControl::canSwitchTo(eCGControlState State)
{
    bool bRet = false;

    switch(State) 
    {
    case cgCntlPowerOn:
        {
            //we never can switch to this state,
        }
        break;

    case cgEquipOffline:
        {
            if (m_CurControlState == cgCntlPowerOn   ||
                m_CurControlState == cgOnlineLocal   ||
                m_CurControlState == cgOnlineRemote  ||
                m_CurControlState == cgAttemptOnline ||
                m_CurControlState == cgHostOffline)
            {
                bRet = true;
            }
        }
        break;

    case cgAttemptOnline:
        {
            if (m_CurControlState == cgCntlPowerOn   ||
                m_CurControlState == cgEquipOffline  ||
                m_CurControlState == cgHostOffline)
            {
                bRet = true;
            }
        }
        break;

    case cgHostOffline:
        {
            if (m_CurControlState == cgCntlPowerOn   ||
                m_CurControlState == cgOnlineLocal   ||
                m_CurControlState == cgOnlineRemote  ||
                m_CurControlState == cgAttemptOnline)
            {
                bRet = true;
            }
        }
        break;

    case cgOnlineLocal:
        {
            if (m_CurControlState == cgCntlPowerOn   ||
                m_CurControlState == cgHostOffline   ||
                m_CurControlState == cgAttemptOnline ||
                m_CurControlState == cgOnlineRemote)
            {
                bRet = true;
            }
        }
        break;

    case cgOnlineRemote:
        {
            if (m_CurControlState == cgCntlPowerOn   ||
                m_CurControlState == cgHostOffline   ||
                m_CurControlState == cgAttemptOnline ||
                m_CurControlState == cgOnlineLocal)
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

eCGStateErr SMControl::switchTo(eCGControlState State)
{
    eCGStateErr ret;
    if (canSwitchTo(State))
    {
        //notify user application
        if (m_pDrv->onControlStateChange(m_CurControlState, State))
        {
            {
                MutexLock lock(m_mutState);

                try
                {
                    m_pDrv->getCfg()->setVarValue("GemControlState", 
                        &State);

                    ret = cgSE_OK; 
                }
                catch (CGEMErr& GErr)
                {
                    m_pDrv->onError("CTSM", GErr.what());
                    ret = cgSE_VarSetErr;
                }
            }
            if(State == cgHostOffline || State == cgEquipOffline)
            {
                //for both Host and Equipment off-line we signal 
                //this event
                SECS_B ACKC6 = 0;
                m_pDrv->getCfg()->setEvent("GemEquipOffline", ACKC6);
            }
            {
                MutexLock lock(m_mutState);

                //equipment is accepted the state change
                m_PrevControlState = m_CurControlState;   
                m_CurControlState = State;
            }


        }
        else
        {
            ret = cgSE_EquipRefuse;
        }
    }
    else
    {
        ret = cgSE_Rejected;
    }
    return ret;
}

eCGStateErr SMControl::switchToOnline(eCGControlState State)
{
    eCGStateErr ret = cgSE_Unknown;

    if (State == cgOnlineRemote ||
        State == cgOnlineLocal)
    {
        ret = switchTo(State);
    }
    else
    {
        ret = cgSE_Rejected;
    }

    return ret;
}

eCGStateErr SMControl::switchToOffline(eCGControlState State)
{
    eCGStateErr ret = cgSE_Unknown;

    if (State == cgEquipOffline ||
        State == cgHostOffline)
    {
        ret = switchTo(State);
    }
    else
    {
        ret = cgSE_Rejected;
    }

    return ret;
}

void SMControl::setInitControlState(eCGControlState InitControlState)
{
    char valInitCtrlState = 1;  // offline
    if (InitControlState == cgOnlineLocal
        ||  InitControlState == cgOnlineRemote)
    {
        valInitCtrlState = 2;
        setOnlineSubstate(InitControlState);
    }
    else
    {
        setOfflineSubstate(InitControlState);
    }
    m_pDrv->getCfg()->setVarValue("GemInitControlState", &valInitCtrlState);
}

eCGControlState SMControl::getInitControlState() const
{
    SECS_U1 ret = 0;
    m_pDrv->getCfg()->getVarValue("GemInitControlState", &ret);

    if(ret == 2)  // on-line
    {
        return getOnlineSubstate();
    }

    // else if ret is 1 (e.g. off-line
    return getOfflineSubstate();
}

void SMControl::setOnlineSubstate(eCGControlState OnlineSubstate)
{
    if (OnlineSubstate == cgOnlineLocal ||
        OnlineSubstate == cgOnlineRemote)
    {
        m_pDrv->getCfg()->setVarValue("GemOnlineSubstate", 
            &OnlineSubstate);
    }
    else
    {
        throw CGEMErr("Error setting online substate,"
            " the given state is not"
            " a substate of online super state!");
    }
}

eCGControlState SMControl::getOnlineSubstate() const
{
    SECS_U1 ret = 0;
    m_pDrv->getCfg()->getVarValue("GemOnlineSubstate", &ret);

    return (eCGControlState)ret;
}

void SMControl::setOfflineSubstate(eCGControlState OfflineSubstate)
{
    if (OfflineSubstate == cgEquipOffline ||
        OfflineSubstate == cgAttemptOnline ||
        OfflineSubstate == cgHostOffline)
    {
        m_pDrv->getCfg()->setVarValue("GemOfflineSubstate", 
            &OfflineSubstate);
    }
    else
    {
        throw CGEMErr("Error setting offline substate"
            " the given state is not"
            " a substate of offline super state!");
    }
}

eCGControlState SMControl::getOfflineSubstate() const
{
    SECS_U1 ret = 0;
    m_pDrv->getCfg()->getVarValue("GemOfflineSubstate", &ret);

    return (eCGControlState)ret;
}

void SMControl::setOnlineFailedSubstate(eCGControlState OnlineFailedSubstate)
{
    if (OnlineFailedSubstate == cgEquipOffline ||
        OnlineFailedSubstate == cgHostOffline)
    {
        m_pDrv->getCfg()->setVarValue("GemOnlineFailed", 
            &OnlineFailedSubstate);
    }
    else
    {
        throw CGEMErr("Error while set online failed substate,"
            " the given state is not a substate of offline"
            " super state (AttemptOnline not allowed)!");
    }
}

eCGControlState SMControl::getOnlineFailedSubstate() const
{
    SECS_U1 ret = 0;
    m_pDrv->getCfg()->getVarValue("GemOnlineFailed", &ret);

    return (eCGControlState)ret;
}

eCGStateErr SMControl::goRemote()
{
    eCGStateErr ret;
    
    if (getState() == cgHostOffline)
    {
        ret = cgSE_Rejected;
    }
    else
    {
        ret = switchToOnline(cgOnlineRemote);

        if(ret == cgSE_OK)
        {
            try
            {
                m_pDrv->getCfg()->noteEvent("GemControlStateRemote");
            }
            catch (CGEMErr& GErr) 
            {
                m_pDrv->onError("CTSM", GErr.what());
                ret = cgSE_MsgSendErr;
            }
        }
    }
    return ret;
}

eCGStateErr SMControl::goLocal()
{
    eCGStateErr ret;

    if (getState() == cgHostOffline)
    {
        ret = cgSE_Rejected;
    }
    else
    {
        ret = switchToOnline(cgOnlineLocal);

        if(ret == cgSE_OK)
        {
            try
            {
                m_pDrv->getCfg()->noteEvent("GemControlStateLocal");
            }
            catch (CGEMErr& GErr) 
            {
                m_pDrv->onError("CTSM", GErr.what());
                ret = cgSE_MsgSendErr;
            }
        }
    }
    return ret;
}

eCGStateErr SMControl::goOnline()
{
    eCGStateErr ret = switchTo(cgAttemptOnline);

    if(ret == cgSE_OK)
    {
        //We are going to send S1F1W
        ASMsg msgSend(1, 1, 1, 0);
        ASMsg msgRecv;

        eSMStat smStat = SM_ERR;
        try
        {
            smStat = m_pDrv->sendSECSMsg(msgSend, msgRecv);   
        }
        catch(CGEMErr& GErr)
        {
            m_pDrv->onError("CTSM", GErr.what());
        }
        catch(SECSError::SECS_error& MErr)
        {
            m_pDrv->onError("CTSM", MErr.ExDescription());
        }

        if (smStat == SM_OK)
        {
            //if we receive S1F2, we need to examine  
            //GemOnlineSubstate EC
            eCGControlState onlineSubstate = getOnlineSubstate();

            if (onlineSubstate == cgOnlineLocal)
            {
                ret = goLocal();
            }
            else
            {
                ret = goRemote();
            }

            if(ret == cgSE_EquipRefuse)
            {
                //equipment refuses to go on-line
		setOnlineFailedSubstate(cgEquipOffline);
                if(m_pDrv->m_bDiag)
                {
                    m_pDrv->onDiag("CTSM", "Equipment refuses to go on-line");
                }
                failToOnline();
            }
        }
        else
        {
            ret = cgSE_MsgSendErr;

	    setOnlineFailedSubstate(cgHostOffline);
            //if S1F1W transaction fails, we need to examine 
            //GemOnlineFailed EC
            if(m_pDrv->m_bDiag)
            {
                m_pDrv->onDiag("CTSM", "Equipment failed to"
                    " send/receive S1F2");
            }
            failToOnline();
        }
    }

    return ret;
}
/*
eCGStateErr SMControl::goOffline()
{
    eCGStateErr ret = switchToOffline(cgEquipOffline);
    if(ret == cgSE_OK)
    {
        try
        {
            //for both Host and Equipment off-line we signal 
            //this event
            SECS_B ACKC6 = 0;
            m_pDrv->getCfg()->setEvent("GemEquipOffline", ACKC6);

            //30 May, 2006: note event causes "unreturned" 
            //HSMS buffers
            //m_pDrv->getCfg()->noteEvent("GemEquipOffline");   
        }
        catch (CGEMErr& GErr) 
        {
            ret = cgSE_MsgSendErr;
            m_pDrv->onError("CTSM", GErr.what());
        }
    }

    return ret;
}
*/

eCGStateErr SMControl::goOffline()
{
    return switchToOffline(cgEquipOffline);
}

eCGStateErr SMControl::signalS1F15Receive()
{
    //Request Offline
    if (getState() == cgOnlineLocal ||
        getState() == cgOnlineRemote)
    {
        return switchToOffline(cgHostOffline);
    }

    return cgSE_Unknown;
}

eCGStateErr SMControl::signalS1F17Receive()
{
    //transit to on-line
    eCGControlState onlineSubstate = getOnlineSubstate();

    //to remote or local
    return switchToOnline(onlineSubstate);
}

bool SMControl::isSendAllowed(unsigned char ucStream, 
                              unsigned char ucFunction)
{
    bool bRet = false;

    MutexLock lock(m_mutState);
    if (m_CurControlState == cgEquipOffline ||
        m_CurControlState == cgHostOffline)
    {
        if ((ucStream == 1 && ucFunction == 13) ||
            (ucStream == 9))
        {
            bRet = true;
        }
    }
    else if (m_CurControlState == cgAttemptOnline)
    {
        if ((ucStream == 1 && (ucFunction == 1 || ucFunction == 13)) ||
            (ucStream == 9))
        {
            bRet = true;
        }
    }
    else
    {
        bRet = true;
    }

    return bRet;
}

bool SMControl::isReceiveAllowed(unsigned char ucStream, 
                                 unsigned char ucFunction)
{
    bool bRet = false;
    
    MutexLock lock(m_mutState);
    if (m_CurControlState == cgEquipOffline ||
        m_CurControlState == cgHostOffline)
    {
        if (ucStream == 1 && (
            ucFunction == 1  ||
            ucFunction == 2  ||
            ucFunction == 13 ||
            ucFunction == 14 ||
            ucFunction == 17
            ))
        {
            bRet = true;
        }

        //this is not in GEM standard, but when we receive
        // the S1F15 - go off-line, we need to signal S6F11 event
        //ceGemEquipOffline and the S6F12 will not be received. So we will
        //allow receiving of S6F12 in off-line state

        else if (ucStream == 6 && ucFunction == 12)
        {
            bRet = true;
        }

        else
        {
            //return false already
        }
    }
    else if (m_CurControlState == cgAttemptOnline)
    {
        if (ucStream == 1 && (ucFunction == 0  ||
            ucFunction == 2  ||
            ucFunction == 13 ||
            ucFunction == 14 ||
            ucFunction == 17))
        {
            bRet = true;
        }
    }
    else
    {
        bRet = true;
    }

    return bRet;
}

eCGStateErr SMControl::failToOnline()
{
    eCGControlState onlineFailedSubstate = getOnlineFailedSubstate();
    
    if (onlineFailedSubstate == cgEquipOffline)
    {
        return switchTo(cgEquipOffline);
    }
    else
    {
        return switchTo(cgHostOffline);
    }
}


