#ifndef SMEstabComm_h_included
#define SMEstabComm_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       SMEstabComm.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        19/6/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    GEM Communications finite state model.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           19/6/2005
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "cgemapi2.h"

namespace cgem
{

class EquipAPI;

class CGEMAPI2_API SMEstabComm
{
public:

    /**
    * Constructor.
    */
    SMEstabComm(EquipAPI* pDrv) throw (CGEMErr);

    /**
    * Destructor.
    */
    virtual ~SMEstabComm(void);

    /**
    * Gets the current Link state.
    *
    * @return   eCGLinkState link state.
    */
    eCGLinkState getState()
    {
        return m_CurLinkState;
    }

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
    * @param    nEstabCommDelay value in  0..1800 range (0..1800 seconds).
    */
    void setEstabCommDelay(SECS_U2 nEstabCommDelay) throw (CGEMErr);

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
    * @param    nPollDelay value 0..1800 range (0..1800 seconds).
    */
    void setPollDelay(SECS_U2 nPollDelay) throw (CGEMErr);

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

protected:

    void cleanup();
    void cleanupEstabComm();
    void cleanupS1F1();

    static void* thEstabComm(void* pvParam);
    static void* thPollLink(void* pvParam);

    bool waitForHSMSSelected();
    void waitForCommEstablished();
    void startPollLink();
    bool sendS1F13(SECS_U2 nEstabCommDelay);
    void sendS1F1();
    void pollLink();

    EquipAPI*       m_pDrv;

    eCGLinkState    m_CurLinkState;
    eCGLinkState    m_PrevLinkState;
    
    amcl::mt::Thread*   m_thEstabComm;
    amcl::mt::Thread*   m_thPollThread;
    
    amcl::mt::Event     m_evtEstabComm;
    amcl::mt::Mutex     m_mutEstabComm;
    amcl::mt::Event     m_evtS1F1;
    amcl::mt::Mutex     m_mutS1F1;

    amcl::mt::Mutex     m_mutCleanup;
    
    bool            m_bCommEstablished;
    bool            m_bPollingFinished;
    bool            m_bCommEnabled; 
    bool            m_bExit;
};

}; //namespace cgem

#endif // #ifndef SMEstabComm_h_included
