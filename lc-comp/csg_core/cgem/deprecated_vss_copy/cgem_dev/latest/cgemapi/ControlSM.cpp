//-----------------------------------------------------------------------------
//
//  Workfile:       ControlSM.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia 2004
//
//  Version:        1.0
//
//  Date:           11/5/2004
//
//  Author:         Armen Margaryan
//
//  Description:    GEM Control finite state model
//
//-----------------------------------------------------------------------------
//
//  Modification history:

//  Date:           9/3/2005
//  Author:         Armen Margaryan
//  Comment:        Correction in isReceiveAllowed function, S1F2 in offline 
//                  state is allowed.
//
//  Date:           2/12/2004
//  Author:         Armen Margaryan
//  Comment:        Added failToOnline function which is called when
//					S1F2 is not received within T3 or incorrect or equipment
//					itself refuses to go online
//
//  Date:           11/5/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission
//
//-----------------------------------------------------------------------------

#include "EquipDrvMgr.h"
#include "ControlSM.h"
#include "RC2Equip.h"

ControlSM::ControlSM()
{
    m_CurControlState = cgCntlPowerOn;
    m_PrevControlState = cgCntlPowerOn;
}

ControlSM::~ControlSM()
{

}

eCGStateErr ControlSM::init()
throw (CGEMErr)
{
    eCGStateErr ret = cgSE_Unknown;

    eCGControlState state = getInitControlState();

    if (state == cgEquipOffline)
    {
        state = getOfflineSubstate();
    }
    else 
    {
        state = getOnlineSubstate();
    }

    if (state == cgAttemptOnline)
    {
        ret = goOnline();
    }
    else
    {
        ret = switchTo(state);   
    }

    return ret;
}

bool ControlSM::canSwitchTo(eCGControlState State)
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
                m_CurControlState == cgEquipOffline)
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

eCGStateErr ControlSM::switchTo(eCGControlState State)
{
    eCGStateErr ret = cgSE_Unknown;

    if (canSwitchTo(State))
    {
        //by default we suppose that equipment accepts the 
        //state change
        bool bNotifyResult = true;

        RC2Equip* pRCEquip = m_pDrvMgr->getRC2();
        if (pRCEquip)
        {
            //notify user application
            bNotifyResult = 
                pRCEquip->noteControlStateChange(m_CurControlState, State);
        }
        if (bNotifyResult)
        {
            //equipment is accepted the state change
            m_PrevControlState = m_CurControlState;   
            m_CurControlState = State;

            try
            {
                m_pDrvMgr->setVarValue("GemControlState", &m_CurControlState);
                
                ret = cgSE_OK; 
            }
            catch (CGEMErr& E)
            {
                m_pDrvMgr->getLog()->add(PrgError, "CTSM", E.what());
                ret = cgSE_VarSetErr;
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

eCGStateErr ControlSM::switchToOnline(eCGControlState State)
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

eCGStateErr ControlSM::switchToOffline(eCGControlState State)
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

void ControlSM::setInitControlState(eCGControlState InitControlState)
throw (CGEMErr)
{
    m_pDrvMgr->setVarValue("GemInitControlState", &InitControlState);
}

eCGControlState ControlSM::getInitControlState() const
throw (CGEMErr)
{
    SECS_U1 ret = 0;
    m_pDrvMgr->getVarValue("GemInitControlState", &ret);

    return (eCGControlState)ret;
}

void ControlSM::setOnlineSubstate(eCGControlState OnlineSubstate)
throw (CGEMErr)
{
    if (OnlineSubstate == cgOnlineLocal ||
        OnlineSubstate == cgOnlineRemote)
    {
        m_pDrvMgr->setVarValue("GemOnlineSubstate", &OnlineSubstate);
    }
    else
    {
        throw CGEMErr("Error while set online substate, the given state is not"\
            " a substate of online super-state");
    }
}

eCGControlState ControlSM::getOnlineSubstate() const 
throw (CGEMErr)
{
    SECS_U1 ret = 0;
    m_pDrvMgr->getVarValue("GemOnlineSubstate", &ret);
    
    return (eCGControlState)ret;
}

void ControlSM::setOfflineSubstate(eCGControlState OfflineSubstate)
throw (CGEMErr)
{
    if (OfflineSubstate == cgEquipOffline ||
        OfflineSubstate == cgAttemptOnline ||
        OfflineSubstate == cgHostOffline)
    {
        m_pDrvMgr->setVarValue("GemOfflineSubstate", &OfflineSubstate);
    }
    else
    {
        throw CGEMErr("Error while set offline substate, the given state is not"\
            " a substate of offline super-state");
    }
}

eCGControlState ControlSM::getOfflineSubstate() const 
throw (CGEMErr)
{
    SECS_U1 ret = 0;
    m_pDrvMgr->getVarValue("GemOfflineSubstate", &ret);
    
    return (eCGControlState)ret;
}

void ControlSM::setOnlineFailedSubstate(eCGControlState OnlineFailedSubstate)
throw (CGEMErr)
{
    if (OnlineFailedSubstate == cgEquipOffline ||
        OnlineFailedSubstate == cgHostOffline)
    {
        m_pDrvMgr->getConfig().setVarValue("GemOnlineFailed", &OnlineFailedSubstate);
    }
    else
    {
        throw CGEMErr("Error while set online failed substate, the given state is not"\
            " a substate of offline super-state(AttemptOnline not allowed)");
    }
}

eCGControlState ControlSM::getOnlineFailedSubstate() const
throw (CGEMErr)
{
    SECS_U1 ret = 0;
    m_pDrvMgr->getVarValue("GemOnlineFailed", &ret);

    return (eCGControlState)ret;
}

eCGStateErr ControlSM::goRemote()
{
    eCGStateErr ret = cgSE_Unknown;

    EquipDrvMgr& mgr = *m_pDrvMgr;
    
    if (m_CurControlState == cgHostOffline)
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
                m_pDrvMgr->getThreadMgr()->BeginThread(Type03, sendGoRemoteEvent, m_pDrvMgr, NULL);
            }
            catch (SyncError::SyncError) 
            {
                m_pDrvMgr->getLog()->add(PrgError, "CTSM", "Error creating GoRemote event thread");
                ret = cgSE_MsgSendErr;
            }
        }
    }
    return ret;
}

eCGStateErr ControlSM::goLocal()
{
    eCGStateErr ret = cgSE_Unknown;
    EquipDrvMgr& mgr = *m_pDrvMgr;

    if (m_CurControlState == cgHostOffline)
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
                m_pDrvMgr->getThreadMgr()->BeginThread(Type03, sendGoLocalEvent, m_pDrvMgr, NULL);
            }
            catch (SyncError::SyncError) 
            {
                m_pDrvMgr->getLog()->add(PrgError, "CTSM", "Error creating GoLocal event thread");
                ret = cgSE_MsgSendErr;
            }
        }
    }
    return ret;
}

int ControlSM::sendGoLocalEvent(void* pvParam, Event* pEvent)
{
    int iRet = 0;

    EquipDrvMgr* pDrvMgr = (EquipDrvMgr*)pvParam;
    assert(pDrvMgr);

    try
    {
        iRet = pDrvMgr->setEvent("GemControlStateLocal");
    }
    catch (CGEMErr& E) 
    {
        pDrvMgr->getLog()->add(PrgError, "CTSM", E.what());
        iRet = cgSE_MsgSendErr;
    }
    
    return  iRet;
}

int ControlSM::sendGoRemoteEvent(void* pvParam, Event* pEvent)
{
    int iRet = 0;

    EquipDrvMgr* pDrvMgr = (EquipDrvMgr*)pvParam;
    assert(pDrvMgr);

    try
    {
        iRet = pDrvMgr->setEvent("GemControlStateRemote");
    }
    catch (CGEMErr& E) 
    {
        pDrvMgr->getLog()->add(PrgError, "CTSM", E.what());
        iRet = cgSE_MsgSendErr;
    }
    
    return  iRet;
}


eCGStateErr ControlSM::goOnline()
{
    eCGStateErr ret = cgSE_Unknown;

    EquipDrvMgr& mgr = *m_pDrvMgr;    

    ret = switchTo(cgAttemptOnline);
    
    if(ret == cgSE_OK)
    {
        //We are going to send S1F1W
        ASMsg msgSend;
        ASMsg msgRecv;

        msgSend.hdr.S = 1;
        msgSend.hdr.F = 1;
        msgSend.hdr.W = 1;

        int iSendStatus = MSG_SEND_UNKNOWN;
        try
        {
            iSendStatus = mgr.sendSECSMsg(msgSend, msgRecv);   
        }
        catch(CGEMErr& gErr)
        {
            m_pDrvMgr->getLog()->add(PrgError, "CTSM", gErr.what());
        }
        catch(SECSError::SECS_error& sErr)
        {
            m_pDrvMgr->getLog()->add(PrgError, "CTSM", sErr.ExDescription());
        }

        if (iSendStatus == MSG_SEND_OK)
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
				//equipment refuses to go online
				
				m_pDrvMgr->getLog()->add(DiagL05, "CTSM", "Equipment refuses to go online");
				ret = failToOnline();
			}
        }
        else
        {
            //if S1F1W transaction fails, we need to examine 
            //GemOnlineFailed EC

            //m_pDrvMgr->getLog()->add(DiagL02, "CTSM", "Failed to receive S1F2");
            ret = failToOnline();
        }
    }

    return ret;
}

eCGStateErr ControlSM::goOffline()
{
    eCGStateErr ret = cgSE_Unknown;
    EquipDrvMgr& mgr = *m_pDrvMgr;

    ret = switchToOffline(cgEquipOffline);
    
    if(ret == cgSE_OK)
    {
        try
        {
            //for both Host and Equipment offline we signal 
            //this event
            mgr.setEvent("GemEquipOffline");   
		}
        catch (CGEMErr& E) 
        {
            ret = cgSE_MsgSendErr;
            m_pDrvMgr->getLog()->add(PrgError, "CTSM", E.what());
        }
    }

    return ret;
}

eCGStateErr ControlSM::signalS1F15Receive()
{
    //Request Offline

    eCGStateErr ret = cgSE_Unknown;

    if (m_CurControlState == cgOnlineLocal ||
        m_CurControlState == cgOnlineRemote)
    {
        ret = switchToOffline(cgHostOffline);
    }

    return ret;
}

eCGStateErr ControlSM::signalS1F17Receive()
{
    //transit to online
    eCGControlState onlineSubstate = getOnlineSubstate();

    //to remote or local
    return switchToOnline(onlineSubstate);
}

bool ControlSM::isSendAllowed(unsigned char ucStream, 
                              unsigned char ucFunction)
{
    bool bRet = false;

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

bool ControlSM::isReceiveAllowed(unsigned char ucStream, 
                                 unsigned char ucFunction)
{
    bool bRet = false;
    if (m_CurControlState == cgEquipOffline ||
        m_CurControlState == cgHostOffline)
    {
        if (ucStream == 1 && (ucFunction == 2  ||
                              ucFunction == 13 ||
                              ucFunction == 14 ||
                              ucFunction == 17))
        {
            bRet = true;
        }
        
        //this is not in GEM standard, but when we receive
        // the S1F15 - go offline, we need to signal S6F11 event
        //ceGemEquipOffline and the S6F12 will not be received. So we will
        //allow receiveing of S6F12 in offline state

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

eCGStateErr ControlSM::failToOnline()
{
	eCGStateErr ret = cgSE_Unknown;

	eCGControlState onlineFailedSubstate = getOnlineFailedSubstate();
            
	if (onlineFailedSubstate == cgEquipOffline)
	{
		ret = switchTo(cgEquipOffline);
	}
	else
	{
		ret = switchTo(cgHostOffline);
	}

	return ret;
}

