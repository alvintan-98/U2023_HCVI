#ifndef HostApp_h_included
#define HostApp_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       HostApp.h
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
//  Description:    HostApp manages HostCntl objects creation, initialization
//					and destruction
//					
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

#include "TypeDef.h"
#include "HostCfg.h"
#include "HostCntl.h"
#include "Logger.h"

#include <vector>
#include <string>

typedef std::vector<HostCntl*> VecHostCntl;

/**
* Manages HostCntl objects creation, initialization and destruction
*/
class HostApp  
{
public:

    /**
    * Constructor
    */
    HostApp();
    
    /**
    * Destructor
    */
	virtual ~HostApp();
    
    /**
    * Initializes HostCntl objects, each represents an active entity
    * of HSMS link (host part).
	*
	* @param    pszRuntimePath pointer to zero terminated string
    *           represents application runtime full path.
	*
    * @param    pszConfigFile pointer to zero terminated string
    *           represents application configuration file full path.
	*
    * @throws   HostCfg::HostCfgException exception
    */
    void init(const char* pszRuntimePath, 
		const char* pszConfigFile) throw (HostCfg::HostCfgException);

    /**
    * Runs all HostCntl HSMS drivers and begins the establishment of
    * HSMS link between HSMS passive and active entities (host and equipment).
    *
    * @throws   CHSMSDevice::CHSMSException, SyncError::SyncError exceptions
    */
    void run() throw (CHSMSDevice::CHSMSException, SyncError::SyncError);

    /**
    * Terminates the HSMS link between all HSMS passive and 
    * active entities.
    */
    void done();

    /**
    * Gets the pointer to failed to run HostCntl object
    *
    * @return   NULL if no HostCntl failed, 
    *           or pointer to failed HostCntl object.
    */
    HostCntl* getFailedHostCntl()
    {
		return m_pFailedHostCntl;
	}
    
    /**
    * Sets the application logger.
    *
    * @param    pLog pointer to Logger class object.
    */
    void setLogger(Logger* pLog)
    {
		m_pLog = pLog;
	}

    /**
    * Gets the application logger.
    *
    * @param    Pointer to Logger class object.
    */
    Logger* getLogger()
    {
		return m_pLog;
	}

    /**
    * Gets the count of HostCntl objects
    *
    * @return   An unsigned integer represents the count of HostCntl 
    *           HostCntl objects.
    */
    uint32 getHostCntlCount();

    /**
    * Gets the pointer to specified HostCntl object.
    *
    * @param    unsigned integer represents the handle(ID) of 
    *           necessary HostCntl object.
    *
    * @return   NULL if no HostCntl with given ID exists, 
    *           or pointer to necessary HostCntl object.
    */
    HostCntl* getHostCntl(uint32 uiId);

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
    * Registers Alarm reports notification callback 
    * object.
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
    * Registers Stream 9 error notification callback 
    * object.
    *
    * @param    pS9Error pointer to NoteS9Error notification 
    *           callback object.
    */
    void setNoteS9Error(NoteS9Error* pS9Error);

    /**
    * Registers UI update notification callback 
    * object.
    *
    * @param    pUpdateUI pointer to NoteUpdateUI notification 
    *           callback object.
    */
    void setNoteUpdateUI(NoteUpdateUI* pUpdateUI);

	std::string& getRuntimePath()
	{
		return m_sRTPath;	
	}

private:
    bool isRun(){return m_bIsRun;}
    void initHostCntl();
    void setMsgHandlers(HostCntl* pHostCntl, bool bSyncMsgHandlers);
    
    bool m_bIsRun;
    bool m_bIsInit;
    std::string m_sConfigFile;
	std::string m_sRTPath;
    HostCfg m_cfg;
    VecHostCntl m_vecHostCntl;
    Logger* m_pLog;

    HostCntl* m_pFailedHostCntl;
    int m_iFailedID;
};

#endif // #ifndef HostApp_h_included
