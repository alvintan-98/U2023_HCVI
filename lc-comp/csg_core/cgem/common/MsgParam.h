#ifndef MsgParam_h_included
#define MsgParam_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       MsgParam.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia 2004
//
//  Version:        1.0
//
//  Date:           31/3/2004
//
//  Author:         Armen Margaryan
//
//  Description:    MsgParam class is used to lock the SECS message sender
//                  thread until appropriate secondary SECS message arrives
//
//-----------------------------------------------------------------------------
//
//  Modification history:
//
//  Date:           31/3/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

//#include "TypeDef.h"
#include "Threads.h"

enum WaitErr
{
    WaitOK,
	WaitFailed,
    WaitTimeout,
    WaitCanceled
};

/**
* Class used to lock the SECS message processing
* thread until appropriate secondary SECS message arrives
*/
class MsgParam  
{
public:
	
	/**
	* Constructor
	*
	* @param    uiTicket ticket associated with primary SECS message
    *           which response is awaiting
	*/
	MsgParam(unsigned int uiTicket);
    
    /**
    * Destructor
    */
    virtual ~MsgParam();
    
    /**
    * Gets the ticket, associated with sent primary SECS message
    *
    * @return   unsigned int ticket
    */
    unsigned int getTicket() const 
    {
        return m_uiTicket;
    }
 
    /**
    * Sets(stores) the pointer to the sent primary SECS message buffer
    *
    * @param    pBuf pointer to the sent primary SECS message buffer
    */
    void setMsgBuffer(char* pBuf)
    {
        m_pBuf = pBuf;
    }

    /**
    * Gets the pointer to the sent primary SECS message buffer
    *
    * @return   pointer to the sent primary SECS message buffer
    */
    char* getMsgBuffer() const 
    {
        return m_pBuf;
    }

    /**
    * Sets(stores) the length of the sent primary SECS message buffer
    *
    * @param    uiBufferLen length of the sent primary SECS message buffer
    */
    void setMsgBufferLen(unsigned int uiBufferLen)
    {
        m_uiBufferLen = uiBufferLen;
    }

    /**
    * Gets the length of the sent primary SECS message buffer
    *
    * @return   length of the sent primary SECS message buffer
    */
    unsigned int getMsgBufferLen() const 
    {
        return m_uiBufferLen;
    }
    
    /**
    * Locks the send thread until the secondary SECS message arrives,
    * or timer timeout exceeds or external thread decides to terminate 
    * waiting for secondary SECS message(ex. app termination).
    *
    * @return   WaitErr error code represents a status of wait operation
    */
    WaitErr waitMsgArrival();

    /**
    * Unlocks the send thread with 'timer timeout exceeds' status
    *
    * @return   true if successful, false otherwise
    */
	bool signalTimeout();

    /**
    * Unlocks the send thread when secondary message arrives within timeout
    *
    * @return   true if successful, false otherwise
    */
    bool signalMsgArrival();

    /**
    * Unlocks the send thread with 'wait termination' status
    *
    * @return   true if successful, false otherwise
    */
    bool signalTerminate();
	
private:
    unsigned int m_uiTicket;
    bool m_bIsMsgReceived;
    bool m_bIsTimeout;
    bool m_bIsTerminate;
    bool m_bIsLocked;
    char* m_pBuf;
    unsigned int m_uiBufferLen;
	Semaphore m_semLock;
    Mutex m_mutLock;
	bool m_bIsSignaled;
};

#endif // #ifndef MsgParam_h_included
