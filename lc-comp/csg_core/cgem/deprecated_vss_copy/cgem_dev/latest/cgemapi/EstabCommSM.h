#ifndef EstabCommSM_h_included
#define EstabCommSM_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       EstabCommSM.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia 2004
//
//  Version:        1.0
//
//  Date:           7/5/2004
//
//  Author:         Armen Margaryan
//
//  Description:    GEM Communications finite state model
//
//-----------------------------------------------------------------------------
//
//  Modification history:
//
//  Date:           7/5/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission
//
//-----------------------------------------------------------------------------
#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "TypeDef.h"
#include "Threads.h"
#include "cgemStatesDef.h"

#include "GemUtil.h"

#ifndef NULL
    #define NULL 0
#endif  //#ifndef NULL

#define MAX_WAIT_IF_NO_ESTAB 100
#define HSMS_POLLING_TIMEOUT 1000

/**
* Implements GEM Communication finite state model.
*
* When the Communication state is changed, the LinkStateChange::notify
* function is called. The current Communication state is available through 
* GemLinkState SV. At power-up the equipment constant GemInitCommState is
* used to initialize the equipment Communication state.
*/
class EstabCommSM : public GemUtil 
{
public:
    
    /**
    * Constructor.
    */
	EstabCommSM();
    
    /**
    * Destructor.
    */
	virtual ~EstabCommSM();

    /**
    * Terminates the EstabCommSM state machine
    */
    void terminate();

    /**
    * Enables the SECS link to host.
    * 
    * @return   eCGStateErr error code, see eCGStateErr for details.
    */
    eCGStateErr enable();

    /**
    * Disables the HSMS link to host.
    *
    * @return   eCGStateErr error code, see eCGStateErr for details.
    */
    eCGStateErr disable();
       
    /**
    * Gets the current Link state.
    *
    * @return   eCGLinkState link state.
    */
    eCGLinkState getCurrentState();

    /**
    * Sets the initial Communication state (GemInitCommState EC).
    *
    * @param    CommState possible values are cgCommDisabled and
    *           cgCommEnabled.
    */
    void setInitCommState(eCGCommState CommState)throw (CGEMErr);
    
    /**
    * Gets the initial Communication state (GemInitCommState EC).
    *
    * @return   CommState possible values are cgCommDisabled and
    *           cgCommEnabled.
    */
    eCGCommState getInitCommState() const throw (CGEMErr);

    /**
    * Sets the establish communication timer timeout value 
    * (GemEstabCommTimeout EC).
    *
    * @param    uiEstabCommDelay value in  0..1800 range (0..1800 seconds).
    */
    void setEstabCommDelay(SECS_U2 uiEstabCommDelay) throw (CGEMErr);

    /**
    * Gets the establish communication timer timeout value 
    * (GemEstabCommTimeout EC).
    *
    * @return    establish communication timer timeout value.
    */
    SECS_U2 getEstabCommDelay() const throw (CGEMErr);

    /**
    * Sets the poll timeout value (GemPollDelay EC).
    *
    * @param    uiPollDelay value 0..1800 range (0..1800 seconds).
    */
    void setPollDelay(SECS_U2 uiPollDelay) throw (CGEMErr);

    /**
    * Gets the poll timeout value (GemPollDelay EC).
    *
    * @return    poll timeout value (GemPollDelay EC).
    */
    SECS_U2 getPollDelay() const throw (CGEMErr);

    /**
    * Signals the GEM Communication finite state model that
    * the host is disconnected, so the establish communications
    * procedure begin.
    */
    void signalHostDisconnect();

    /**
    * Signals the GEM Communication finite state model that
    * the replies to S1F13W SECS message sent by equipment during
    * establish communications scenario 
    *
    * @param    COMMACK 0 if host accepts S1F13W from equipment
    *           and communications are established, other value
    *           represents error and communications are not established
    */
    void signalEstablishComm(SECS_BYTE COMMACK);

private:
    static int estabCommThread(void* pvParam, Event* pEvent = NULL);
    static int S1F1Thread(void* pvParam, Event* pEvent = NULL);
    void cleanUpEstabCommThread();
    void cleanUpPollThread();
    
    bool EstablishCommunications(Event* pEvent, SECS_U2 uiTimeout);
    void sendS1F1();

    eCGLinkState        m_CurLinkState;
    eCGLinkState        m_PrevLinkState;
       
    bool                m_bIsCommEnabled;
    
    Thread*             m_thEstabComm;
    Thread*             m_thPollThread;
    bool                m_bTimerExpired;
    bool                m_bConnected;
    
    Event               m_evtEstabComm;
    Event               m_evtS1F1;
    bool                m_bExit;

    Semaphore           m_semEstab;
};

#endif // #ifndef EstabCommSM_h_included

