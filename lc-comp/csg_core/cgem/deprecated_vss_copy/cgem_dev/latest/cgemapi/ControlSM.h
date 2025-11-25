#ifndef ControlSM_h_included
#define ControlSM_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       ControlSM.h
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
//
//  Date:           11/5/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "cgemStatesDef.h"
#include "ControlStateChange.h"
#include "GemUtil.h"

/**
* Implements GEM Control finite state model.
*
* <p>When the Control state is changed, the CntlStateChange::notify
* function is called.</p> 
*
* <p>The current Control state is available through GemControlState SV.</p>
*
* <p>The previous Control state is available through GemPreviousControlState DV.</p>
*
* <p>At power-up the GemInitControlState EC is used to initialize the 
* equipment Control state.</p>
*/
class ControlSM : public GemUtil
{
public:

    /**
    * Constructor.
    */
	ControlSM();

    /**
    * Destructor.
    */
	virtual ~ControlSM();

    /**
    * Gets the current control state.
    *
    * @return   eCGControlState current control state
    */
    eCGControlState getState()
    {
        return m_CurControlState;
    }

    eCGStateErr init() throw (CGEMErr);

    /**
    * Sets the control state to online remote. 
    *
    * @return   eCGStateErr error code, see eCGStateErr for details.
    */
    eCGStateErr goRemote();

    /**
    * Sets the control state to online local. 
    *
    * @return   eCGStateErr error code, see eCGStateErr for details.
    */
    eCGStateErr goLocal();

    /**
    * Sets the control state to equipment offline. 
    *
    * @return   eCGStateErr error code, see eCGStateErr for details.
    */
    eCGStateErr goOffline();

    /**
    * Sets the control state to attempt online. 
    *
    * @return   eCGStateErr error code, see eCGStateErr for details.
    */
    eCGStateErr goOnline();
   
    /**
    * Gets the initial Control state (GemInitControlState EC).
    *
    * @return   eCGControlState initial Control state.  
    *
    * @throws   CGEMErr exception.
    */
    eCGControlState getInitControlState() const throw (CGEMErr);

    /**
    * Sets the initial Control state (GemInitControlState EC).
    *
    * @param    InitControlState object of eCGControlState type.
    * 
    * @throws   CGEMErr exception.
    */
    void setInitControlState(eCGControlState InitControlState) throw (CGEMErr);
    
    /**
    * Gets the online substate (GemOnlineSubstate EC).
    *
    * @return   eCGControlState online substate.
    *
    * @throws   CGEMErr exception.
    */
    eCGControlState getOnlineSubstate() const throw (CGEMErr);

    /**
    * Sets the the online substate (GemOnlineSubstate EC).
    *
    * @param    OnlineSubstate object of type eCGControlState.
    *
    * @throws   CGEMErr exception.
    */
    void setOnlineSubstate(eCGControlState OnlineSubstate) throw (CGEMErr);

    /**
    * Gets the offline substate (GemOfflineSubstate EC).
    *
    * @return   eCGControlState offline substate
    *
    * @throws   CGEMErr exception.
    */
    eCGControlState getOfflineSubstate() const throw (CGEMErr);

    /**
    * Sets the the offline substate (GemOfflineSubstate EC).
    *
    * @param    OfflineSubstate object of type eCGControlState.
    *
    * @throws   CGEMErr exception.
    */
    void setOfflineSubstate(eCGControlState OfflineSubstate) throw (CGEMErr);

    /**
    * Gets the online failed substate (GemOnlineFailed EC).
    *
    * @return   eCGControlState online failed substate.
    *
    * @throws   CGEMErr exception.
    */
    eCGControlState getOnlineFailedSubstate() const throw(CGEMErr);

    /**
    * Sets the the online failed substate (GemOnlineFailed EC).
    *
    * @param    OnlineFailedSubstate object of type eCGControlState.
    *
    * @throws   CGEMErr exception.
    */
    void setOnlineFailedSubstate(eCGControlState OnlineFailedSubstate) throw(CGEMErr);
    
    /**
    * Checks if SECS message send is allowed.
    *
    * @param    ucStream an unsigned char represents sending message
    *           stream number.
    *
    * @param    ucFunction an unsigned char represents sending message
    *           function number.
    *
    * @return   true if SECS message send is allowed, false otherwise.
    */
    bool isSendAllowed(unsigned char ucStream, unsigned char ucFunction);

    /**
    * Checks if SECS message receive is allowed.
    *
    * @param    ucStream an unsigned char represents sending message
    *           stream number.
    *
    * @param    ucFunction an unsigned char represents sending message
    *           function number.
    *
    * @return   true if SECS message receive is allowed, false otherwise.
    */
    bool isReceiveAllowed(unsigned char ucStream, 
        unsigned char ucFunction);
    
    eCGStateErr signalS1F15Receive();
    eCGStateErr signalS1F17Receive();

private:

    static int sendGoLocalEvent(void* pvParam, Event* pEvent = NULL);
    static int sendGoRemoteEvent(void* pvParam, Event* pEvent = NULL);
    
    bool canSwitchTo(eCGControlState State);
    eCGStateErr switchTo(eCGControlState State);
    
    eCGStateErr switchToOnline(eCGControlState State);
    eCGStateErr switchToOffline(eCGControlState State);

	eCGStateErr failToOnline();
    
    eCGControlState     m_CurControlState;
    eCGControlState     m_PrevControlState;
};

#endif // #ifndef ControlSM_h_included
