#ifndef HostCntl_h_included
#define HostCntl_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       HostCntl.h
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
//  Description:    HostCntl is a wrapper class for HostDrvMgr class.
//					HostDrvMgr should never be used directly by user 
//					applications.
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

#include "HostCfgItem.h"
#include "SysCfgItem.h"
#include "HostDrvMgr.h"

/**
* This class is a wrapper class for HostDrvMgr class. The main goal
* of this class is to start and stop HSMS driver, send and receive 
* SECS messages.
*/
class HostCntl  
{
public:
    
    /**
    * Constructor
    */
	HostCntl();
    
    /**
    * Destructor
    */
	virtual ~HostCntl();

    /**
	* Initializes an active entity of HSMS link. This should be done once.
	*
	* @param    pSysCfg pointer to object of SysCfgItem class,
    *           represents active entity's system configuration 
    *           parameters
	*
	* @param    pCfg pointer to object of HostCfgItem class, 
    *           represents active entity's configuration parameters
	*
	* @param    pLog pointer to object of Logger class, used to log
    *           active entity's log messages
	*/
    void init(SysCfgItem* pSysCfg, HostCfgItem* pCfg, Logger* pLog);
   
    /**
    * Runs an active entity of HSMS link and begins to establish HSMS link
    * between HSMS passive and active entities. If this operation
    * is passed successfully, and the HSMS link is established, 
    * it becomes possible to send and receive SECS messages to and from 
    * equipment.
    *
    * @throws   CHSMSDevice::CHSMSException if HSMS driver can not
    *           establish a link to HSMS passive entity
    *
    * @throws   SyncError::SyncError if HostCntl is failed to start a 
    *           thread manager, used to send and receive asynchronous 
    *           SECS messages
    */
    void run() throw (CHSMSDevice::CHSMSException, SyncError::SyncError);
    
    /**
    * Terminates the HSMS link to passive entity. It is possible to call 
    * run() function again after done(), which allows to start, stop 
    * and restart the HSMS active entity.
    */
    void done();

    /**
    * Gets configuration data, used for initialization, see init() 
    * function
    * 
    * @return   pointer to object of HostCfgItem class, 
    *           represents active entity's configuration parameters    
    */
    const HostCfgItem* getConfig();
    
    /**
    * Gets TCP/IP address of connected equipment and it's TCP/IP port
    * number
    * 
    * @return    zero terminated string represents TCP/IP address 
    *           and port of connected equipment
    */
    const char* getDescription() const;

    /**
    * Gets HSMS driver configuration data
    * 
    * @return   structure, represents HSMS driver's configuration
    *           parameters
    */
    HSMSParam getHSMSParam() const;

    /**
    * Gets pointer to object of Logger class, used to log all
    * necessary messages
    * 
    * @return   structure, represents HSMS driver's configuration
    *           parameters
    */
    Logger* getLogger() const;
    
    /**
    * Adds a SECS message handler to the map of SECS message
    * handler functions
    *
    * @param    S Stream number of SECS message
    *
    * @param    F Function number of SECS message
    *
    * @param    pFunc pointer to SECS message processing 
    *           function
    *
    * @return   bProcessSync true if a SECS message should
    *           be processed synchronously(blocking), false
    *           otherwise(non-blocking)
    */
    bool addMsgHandler(SECS_BYTE S, SECS_BYTE F, 
        ProcessFunction pFunc, bool bProcessSync = false);

    /**
    * Starts a primary SECS message sender function is separate 
    * thread, so it is not necessary to wait until the response
    * to that message arrives to send another SECS message
    *
    * @param    ThreadFunction primary SECS message sender function
    *           address
    *
    * @param    pvParam pointer to parameter, which should be passed
    *           to the thread function
    *
    * @return   true if thread function is started, false otherwise
    */
    bool runSendAsync(PTH_START ThreadFunction, void* pvParam);
    
    /**
    * Sends synchronously a primary SECS message and waits for reply
    *
    * @param    sendMsg reference to ASMsg structure represents 
    *           primary SECS message needed to be sent
    *
    * @param    recvMsg reference to ASMsg structure represents 
    *           reply secondary SECS message
    *
    * @return   smError primary SECS message send status
    */
    smError sendSECSMsg(const ASMsg& sendMsg, ASMsg& recvMsg);

    /**
    * Sends synchronously a primary SML message and waits for reply
    *
    * @param    sendMsg reference to std::string represents 
    *           primary SML message needed to be sent
    *
    * @param    recvMsg reference to std::string represents 
    *           reply secondary SML message
    *
    * @param    recvMsgDI pointer to structure ASMsg represents
    *           reply secondary SECS message
    *
    * @return   smError primary SML message send status
    */
    smError sendSMLMsg(const std::string& sendMsg, 
        std::string& recvMsg, ASMsg* recvMsgDI = NULL);
    
    /**
    * Gets the status of GEM establish communication a a result
    * of S1F13<->S1F14 transaction
    *
    * @return   true if S1F13<->S1F14 transaction is successfully
    *           done, so the host can send another SML or SECS message 
    *           to equipment
    */
	bool isConnectionEstablished() const;

    /**
    * Sets a handle, that identifies uniquely an instance of HostCntl
    * object  
    *
    * @param    iHandle an integer that identifies uniquely an instance 
    *           of HostCntl object
    */
	void setHandle(int iHandle);

    /**
    * Gets a handle, that identifies uniquely an instance of HostCntl
    * object  
    *
    * @return   an integer that identifies uniquely an instance 
    *           of HostCntl object
    */
	int getHandle() const;
    
    /**
    * Sets a pointer to user defined data, associated with HostCntl 
    * object
    *
    * @param    pvData pointer to user defined data associated  
    *           with HostCntl object
    */
    void setUserData(void* pvData);
    
    /**
    * Gets a pointer to user defined data, associated with HostCntl 
    * object
    *
    * @return   pointer to user defined data associated  
    *           with HostCntl object
    */
    void* getUserData();

	/**
    * Registers Establish Communications notification callback 
    * object.
    *
    * @param    pEstabComm pointer to NoteEstabComm notification 
    *           callback object.
    */
	void setNoteEstabComm(NoteEstabComm* pEstabComm);

    /**
    * Registers SML messages send and receive notification callback 
    * object.
    *
    * @param    pSendRecv pointer to NoteSendRecv notification 
    *           callback object.
    */
	void setNoteSendRecv(NoteSendRecv* pSendRecv);

    /**
    * Registers Event reports notification callback 
    * object.
    *
    * @param    pEventReport pointer to NoteEventReport notification 
    *           callback object.
    */
    void setNoteEventReport(NoteEventReport* pEventReport);

    /**
    * Registers Alarm reports notification callback object.
    *
    * @param    pAlarmReport pointer to NoteAlarmReport notification 
    *           callback object.
    */
    void setNoteAlarmReport(NoteAlarmReport* pAlarmReport);

    /**
    * Registers Terminal message receiving notification callback 
    * object.
    *
    * @param    pTerminalMsg pointer to NoteTerminalMsg notification 
    *           callback object.
    */
    void setNoteTerminalMsg(NoteTerminalMsg* pTerminalMsg);

    /**
    * Registers Stream 9 error notification callback object.
    *
    * @param    pS9Error pointer to NoteS9Error notification 
    *           callback object.
    */
    void setNoteS9Error(NoteS9Error* pS9Error);

    /**
    * Registers UI update notification callback object.
    *
    * @param    pUpdateUI pointer to NoteUpdateUI notification 
    *           callback object.
    */
    void setNoteUpdateUI(NoteUpdateUI* pUpdateUI);

    /**
    * Gets UI update notification callback object.
    *
    * @param    pointer to NoteUpdateUI notification 
    *           callback object.
    */
    NoteUpdateUI* getNoteUpdateUI();

private:
    HostDrvMgr m_DrvMgr;
};

#endif // #ifndef HostCntl_h_included
