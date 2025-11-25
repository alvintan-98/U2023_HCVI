#ifndef EquipCntl_h_included
#define EquipCntl_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       EquipCntl.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia 2004
//
//  Version:        1.0
//
//  Date:           3/6/2004
//
//  Author:         Armen Margaryan
//
//  Description:    EquipCntl is a wrapper class for EquipDrvMgr class. This 
//                  class should be used to control GEM equipment.
//
//-----------------------------------------------------------------------------
//
//  Modification history:
//
//  Date:           3/6/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifdef WIN32
    #ifdef CGEMAPI_EXPORTS
        #define CGEMAPI_API __declspec(dllexport)
    #else
        #define CGEMAPI_API __declspec(dllimport)
    #endif
#else
    #define CGEMAPI_API
#endif


#include "ASMsg.h"
#include "CGEMErr.h"
#include "cgemStatesDef.h"
#include "VarHelper.h"

//forward declarations.
class RC2Equip;
class EquipDrvMgr;
class Logger;
class LinkStateChange;
class ControlStateChange;
class NoteVarChange;
class TimeMaterialize;
class VarCfgItem;
class ALCfgItem;
class CECfgItem;


/**
* Class, used as an interface to CGEM framework.
*/
class CGEMAPI_API EquipCntl  
{
public:
	/**
	* Constructor.
	*/
	EquipCntl();
	
	/**
	* Destructor.
	*/
	virtual ~EquipCntl();

    /**
    * Initializes EquipCntl class.
    *
    * @param    sRuntimePath string represents runtime path, relative to which 
    *           EquipCntl will read and store all data files, including
    *           configuration file, NVM files, spool file, process programs.
    *
    * @param    sCfgFileName string represents the name of XML 
    *           configuration file.
    *
    * @param    log reference to Logger class, which allows to output 
    *           info and error messages in special log format.
    *
    * @throws   CGEMErr exception.
    */
    void init(const std::string& sRuntimePath, const std::string& sCfgFileName, 
        const Logger& log) throw (CGEMErr);

    /**
    * Runs the equipment controller.
    *
    * @throws   CGEMErr exception.
    */
    void run() throw (CGEMErr);

    /**
    * Stops the equipment controller.
    */
    void done();

    /**
    * Enables the SECS link to the host.
    * 
    * @return   eCGStateErr error code, see eCGStateErr for details.
    */
    eCGStateErr enableLink();

    /**
    * Disables the SECS link to the host.
    *
    * @return   eCGStateErr error code, see eCGStateErr for details.
    */
    eCGStateErr disableLink();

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
    * Gets the control state. 
    *
    * @return   eCGControlState current control state.
    */
    eCGControlState getControlState();

    /**
    * Gets the current link state. 
    *
    * @return   eCGLinkState current link state.
    */
    eCGLinkState getLinkState();

    /**
    * Gets the current spool state. 
    *
    * @return   eCGSpoolState current link state.
    */
    eCGSpoolState getSpoolState();

    /**
    * Gets the list of variables id.
    *
    * @param    lstVID reference to list of VID.
    *
    * @param    varType eGemVarType value, represents the type of
    *           variables, which id should be included in the list.
    *
    * @param    bPublic true if only public variables id's will be used,
    *           false - all variable IDs.
    */
    void getVIDList(std::list<VID>& lstVID, eGemVarType varType, 
		bool bPublic = true);

    /**
    * Gets stored in database configuration items count.
    *
    * @return   The number of configuration items stored in the
    *           database.
    */
    uint32 getVarCfgItemsCount() const;

    /**
    * Gets VarCfgItem configuration item, which represents a GEM variable.
    *
    * @param    uiID variable ID.
    *
    * @return   pointer to VarCfgItem object, represents GEM variable.
    *           NULL pointer, if no variable exist with given ID.
    *
    * @throws   CGEMErr exception.
    */
    const VarCfgItem* getVarCfgItem(VID uiID) throw (CGEMErr);

    /**
    * Gets VarCfgItem configuration item, which represents a GEM variable.
    *
    * @param    sVarName reference to string, contains the name of variable.
    *
    * @return   pointer to VarCfgItem object, represents GEM variable.
    *           NULL pointer, if no variable exist with given ID.
    *
    * @throws   CGEMErr exception.
    */
    const VarCfgItem* getVarCfgItem(const std::string& sVarName) throw (CGEMErr);

    /**
    * Gets GEM variable value.
    *
    * @param    uiID variable ID.
    *
    * @param    pValue pointer to memory block, that contains 
    *           the variable value.
    *
    * @return   Actual number of elements in pValue buffer.
    *
    * @throws   CGEMErr exception.
    */
    SECS_COUNT getVarValue(VID uiID, void* pValue) throw (CGEMErr);

    /**
    * Gets GEM variable value.
    *
    * @param    sVarName reference to string, contains the name of variable.
    *
    * @param    pValue pointer to memory block, that contains the variable 
    *           value.
    *
    * @return   Actual number of elements in pValue buffer.
    *
    * @throws   CGEMErr exception.
    */
    SECS_COUNT getVarValue(const std::string& sVarName, 
        void* pValue) throw (CGEMErr);

    /**
    * Sets GEM variable value.
    *
    * @param    uiID variable ID.
    *
    * @param    pValue pointer to memory block, that contains the variable value.
    *
    * @param    nCount number of elements in memory block, that 
    *           contains the variable value.
    *
    * @throws   CGEMErr exception.
    */
    void setVarValue(VID uiID, const void* pValue, 
        SECS_COUNT nCount = 1) throw (CGEMErr);

    /**
    * Sets GEM variable value.
    *
    * @param    sVarName reference to string, contains the name of variable.
    *
    * @param    pValue pointer to memory block, that contains the variable value.
    *
    * @param    nCount number of elements in memory block, that 
    *           contains the variable value.
    *
    * @throws   CGEMErr exception.
    */
    void setVarValue(const std::string& sVarName, const void* pValue, 
        SECS_COUNT nCount = 1) throw (CGEMErr);
    
    /**
    * Gets the list of collection events id.
    *
    * @param    lstCEID reference to list of collection events ID.
    */
    void getCEIDList(std::list<VID>& lstCEID);

    /**
    * Gets CE configuration item.
    *
    * @param    uiID collection event ID.
    *
    * @return   pointer to CECfgItem object.
    *
    * @throws   CGEMErr exception.
    */
    const CECfgItem* getCECfgItem(VID uiID) throw (CGEMErr);

    /**
    * Gets CE configuration item.
    *
    * @param    sCEName reference to string, contains the name of 
    *           collection event.
    *
    * @return   pointer to CECfgItem object.
    *
    * @throws   CGEMErr exception if no collection event 
    *           exist with given name.
    */
    const CECfgItem* getCECfgItem(const std::string& sCEName) throw (CGEMErr);

    /**
    * Sets GEM collection event.
    *
    * @param    uiID the id of collection event.
	*
    * @return   
    *       
    * @throws   CGEMErr exception.
    */
    int setEvent(VID uiID) throw (CGEMErr);

    /**
    * Sets GEM collection event.
    *
    * @param    sCollEvent reference to string, contains the name of collection event.
    *    
	* @return   
    *       
    * @throws   CGEMErr exception.
    */
    int setEvent(const std::string& sCollEvent) throw (CGEMErr);

    /**
    * Gets AL configuration item.
    *
    * @param    uiID alarm ID.
    *
    * @return   pointer to ALCfgItem object
    *
    * @throws   CGEMErr exception.
    */
    const ALCfgItem* getALCfgItem(VID uiID) throw (CGEMErr);

    /**
    * Gets AL configuration item.
    *
    * @param    sALName reference to string, contains the name of alarm.
    *
    * @return   pointer to ALCfgItem object
    */
    const ALCfgItem* getALCfgItem(const std::string& sALName) throw (CGEMErr);

    /**
    * Gets the list of alarm id.
    *
    * @param    lstALID reference to list of alarm ID.
    */
    void getALIDList(std::list<VID>& lstALID);

    /**
    * Sets GEM alarm.
    *
    * @param    uiID the id of alarm.
    *    
	* @return   
    *       
    * @throws   CGEMErr exception.
    */
    int setAlarm(VID uiID) throw (CGEMErr);
    
    /**
    * Sets GEM alarm.
    *
    * @param    sAlarmName reference to string, contains the name of alarm.
    *    
	* @return   
    *       
    * @throws   CGEMErr exception.
    */
    int setAlarm(const std::string& sAlarmName) throw (CGEMErr);
    
    /**
    * Clears GEM alarm.
    *
    * @param    uiID the id of alarm.
    *    
	* @return   
    *       
    * @throws   CGEMErr exception.
    */
    int clearAlarm(VID uiID) throw (CGEMErr);
    
    /**
    * Clears GEM alarm.
    *
    * @param    sAlarmName reference to string, contains the name of alarm.
    * 
	* @return   
    *       
    * @throws   CGEMErr exception.
    */
    int clearAlarm(const std::string& sAlarmName) throw (CGEMErr);
    
    /**
    * Requests the time from host.
    *
    * @throws   CGEMErr exception.
    */
    int requestTimeFromHost(std::string& sHostDateTime) throw (CGEMErr);
    
    /**
    * Sends terminal text message to the host.
    *
    * @param    pszMsg pointer to zero terminated string, represents
    *           the terminal text message, needed to be sent to the host.
    *
    * @param    TID an unsigned char, represents the number of TERMINAL
    *           on which the message should be sent.
	*
	* @param    
    *
    * @return    
    *
    * @throws   CGEMErr exception.
    */
    int sendTerminalTextMsg(const char* pszMsg, SECS_B TID, 
		SECS_B& ACKC10) throw (CGEMErr);

    /**
    * Sends terminal text message acknowledge to the host.
    *
    * @param    pszMsg pointer to zero terminated string, represents
    *           the terminal text message, needed to be sent to the host.
    *
    * @return   
    *
    * @throws   CGEMErr exception.
    */
    int sendTerminalTextMsgAck() throw (CGEMErr);

    /**
    * Uploads a process program to the host.
    *
    * @param    pszPPID pointer to zero terminated string, represents
    *           the process program id, that should be uploaded to the host.
    *
    * @return   
    *
    * @throws   CGEMErr exception.
    */
    int uploadPPToHost(const char* pszPPID, SECS_B& ACKC7) throw (CGEMErr);

    /**
    * Downloads a process program from the host.
    *
    * @param    pszPPID pointer to zero terminated string, represents
    *           the process program id, that should be uploaded to the host.
    *
    * @return   
    *
    * @throws   CGEMErr exception.
    */
    int downloadPPFromHost(const char* pszPPID, bool& bWriteStatus) throw (CGEMErr);

    /**
    * Sends synchronously a primary SECS message and waits for reply.
    *
    * @param    sendMsg reference to ASMsg structure represents 
    *           primary SECS message needed to be sent.
    *
    * @param    recvMsg reference to ASMsg structure represents 
    *           reply secondary SECS message.
    *
    * @return   
    */
    int sendSECSMsg(const ASMsg& sendMsg, ASMsg& recvMsg) throw (CGEMErr);
    
    /**
    * Sends asynchronously a primary SECS message.
    *
    * @param    sendMsg reference to ASMsg structure represents 
    *           primary SECS message needed to be sent.
    *
    * @return   
    */
    int postSECSMsg(const ASMsg& sendMsg) throw (CGEMErr);
       
    /**
    * Registers an interface class so EquipCntl can process SECS messages
    * depending on equipment.
    *
    * @return   pointer to object of RC2Equip class.
    */
    void regRC2Instance(RC2Equip* pRC2Equip);

    /**
    * Gets the GemMDLN variable value.
    *
    * @return   pointer to zero terminated string, represents the 
    *           value of GemMDLN variable value.
    */
    const char* getMDLN();

    /**
    * Gets the GemSoftRev variable value.
    *
    * @return   pointer to zero terminated string, represents the 
    *           value of GemSoftRev variable value.
    */
    const char* getSOFTREV();

    /**
    * Gets the GemPPDir variable value.
    *
    * @return   pointer to zero terminated string, represents the 
    *           value of GemPPDir variable value.
    */
    const char* getPPDir() const;

    /**
    * Gets the equipment dependent configuration file name.
    *
    * @return   pointer to zero terminated string, represents the 
    *           equipment dependent configuration file name.
    */
    const char* getDeviceConfigFileName() const;

    /**
    * Gets the pointer to Logger class object, which is used to output 
	* user messages to the log.
    *
    * @return   pointer to Logger object.
    */
    Logger* getLog() const;

	/**
    * Gets the pointer to RC2Equip class object, which represents the equipment
	* dependent class.
    *
    * @return   pointer to RC2Equip object.
    */
    RC2Equip* getRC2() const;
	
	/**
    * Sets the boolean flag, which allows to enable/disable the SECS 2 message
	* logging during send and receive of that message.
	*
	* @param    bMessageLogOn true if all sent and received messages should be logged,
	*			false otherwise.
    */
    void setMessageSendRecvLog(bool bMessageLogOn = true);

private:
    EquipDrvMgr* m_pDrvMgr;
    TimeMaterialize* m_pTM;
    bool m_bIsRun;
    bool m_bIsInit;
    bool m_bIsDone;
    
};

#endif // #ifndef EquipCntl_h_included
