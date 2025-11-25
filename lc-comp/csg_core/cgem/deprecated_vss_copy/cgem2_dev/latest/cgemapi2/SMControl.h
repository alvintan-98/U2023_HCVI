#ifndef SMControl_h_included
#define SMControl_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       SMControl.h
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
//  Date:           20/6/2005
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

class CGEMAPI2_API SMControl
{
public:
    
    /**
    * Constructor.
    */
    SMControl(EquipAPI* pDrv) throw (CGEMErr);
    
    /**
    * Destructor.
    */
    virtual ~SMControl(void);

    /**
    * Gets the current control state.
    *
    * @return   eCGControlState current control state
    */
    eCGControlState getState();
    
    
    eCGStateErr init() throw (CGEMErr);

    /**
    * Sets the control state to on-line remote. 
    *
    * @return   eCGStateErr error code, see eCGStateErr for details.
    */
    eCGStateErr goRemote();

    /**
    * Sets the control state to on-line local. 
    *
    * @return   eCGStateErr error code, see eCGStateErr for details.
    */
    eCGStateErr goLocal();

    /**
    * Sets the control state to equipment off-line. 
    *
    * @return   eCGStateErr error code, see eCGStateErr for details.
    */
    eCGStateErr goOffline();

    /**
    * Sets the control state to attempt on-line. 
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
    * Gets the on-line substate (GemOnlineSubstate EC).
    *
    * @return   eCGControlState on-line sub-state.
    *
    * @throws   CGEMErr exception.
    */
    eCGControlState getOnlineSubstate() const throw (CGEMErr);

    /**
    * Sets the the on-line substate (GemOnlineSubstate EC).
    *
    * @param    OnlineSubstate object of type eCGControlState.
    *
    * @throws   CGEMErr exception.
    */
    void setOnlineSubstate(eCGControlState OnlineSubstate) throw (CGEMErr);

    /**
    * Gets the off-line substate (GemOfflineSubstate EC).
    *
    * @return   eCGControlState off-line substate
    *
    * @throws   CGEMErr exception.
    */
    eCGControlState getOfflineSubstate() const throw (CGEMErr);

    /**
    * Sets the the off-line substate (GemOfflineSubstate EC).
    *
    * @param    OfflineSubstate object of type eCGControlState.
    *
    * @throws   CGEMErr exception.
    */
    void setOfflineSubstate(eCGControlState OfflineSubstate) throw (CGEMErr);

    /**
    * Gets the on-line failed substate (GemOnlineFailed EC).
    *
    * @return   eCGControlState on-line failed substate.
    *
    * @throws   CGEMErr exception.
    */
    eCGControlState getOnlineFailedSubstate() const throw(CGEMErr);

    /**
    * Sets the the on-line failed substate (GemOnlineFailed EC).
    *
    * @param    OnlineFailedSubstate object of type eCGControlState.
    *
    * @throws   CGEMErr exception.
    */
    void setOnlineFailedSubstate(eCGControlState OnlineFailedSubstate) 
        throw(CGEMErr);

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

protected:

    bool canSwitchTo(eCGControlState State);
    eCGStateErr switchTo(eCGControlState State);

    eCGStateErr switchToOnline(eCGControlState State);
    eCGStateErr switchToOffline(eCGControlState State);

    eCGStateErr failToOnline();

    amcl::mt::Mutex         m_mutState;
    EquipAPI*           m_pDrv;
    eCGControlState     m_CurControlState;
    eCGControlState     m_PrevControlState;
};

}; //namespace cgem

#endif // #ifndef SMControl_h_included
