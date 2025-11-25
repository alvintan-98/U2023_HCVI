#ifndef EquipDrvMgr_h_included
#define EquipDrvMgr_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       EquipDrvMgr.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia 2004
//
//  Version:        1.0
//
//  Date:           31/5/2004
//
//  Author:         Armen Margaryan
//
//  Description:    EquipDrvMgr class manages HSMS driver configured as 
//					'equipment' and allows to send and receive SECS messages. 
//                  Do not use this class directly in user applications,
//                  use EquipCntl class instead of this class.
//
//-----------------------------------------------------------------------------
//
//  Modification history:
//
//  Date:           19 Feb, 2005
//  Author:         Armen Margaryan
//  Comment:        Multiple SECS II messages interleaving from 
//                  now is forbidden.
//
//  Date:           31/5/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define _WINSOCK2API_

#include "HSMSDevice.h"
#include "secsapi.h"
#include "ASMsg.h"

#include "TypeDef.h"
#include "EquipCfg.h"
#include "Logger.h"
#include "Threads.h"

#include "MsgParam.h"

#include "EstabCommSM.h"
#include "ControlSM.h"
#include "SpoolSM.h"

#define MAX_SIM_THREADS 10
#define GARBAGE_COLL    true

typedef std::map<uint32, MsgParam*, std::less<uint32> > MapTicket;
typedef std::pair<uint32, MsgParam*> PairTicket;

class EquipDrvMgr;

class RC2Equip;

typedef void (*fnPrimaryProcess)(EquipDrvMgr& mgr, ASMsg& msgRecv, 
    ASMsg& msgSend);

typedef void (*fnSecondaryProcess)(EquipDrvMgr& mgr, 
    ASMsg& msgRecv);

class EquipDrvMgr;

struct AsyncProcessMsg
{
   EquipDrvMgr* pDrvMgr;
   fnPrimaryProcess pPrimPFunc;
   fnSecondaryProcess pSecPFunc;
   char* pMsgBuffer;
   uint32 uiMsgBufferSize;
};

struct PrimPFunc
{
    fnPrimaryProcess pFunc;
    bool bIsSync;
};

struct SecPFunc
{
    fnSecondaryProcess pFunc;
    bool bIsSync;
};

typedef std::map<StreamFunc, PrimPFunc, std::less<uint32> > MapPrimPFunc;
typedef std::pair<StreamFunc, PrimPFunc> PairPrimPFunc;

typedef std::map<StreamFunc, SecPFunc, std::less<uint32> > MapSecPFunc;
typedef std::pair<StreamFunc, SecPFunc> PairSecPFunc;

/**
* EquipDrvMgr class manages HSMS driver configured as 
* 'equipment' and allows to send and receive SECS messages.
*/
class EquipDrvMgr : public CDrvMgr
{
public:

    /**
    * Constructor.
    */
	EquipDrvMgr();
   
    /**
    * Destructor.
    */
	virtual ~EquipDrvMgr();
    
    /**
    * Initializes EquipDrvMgr class.
    *
    * @param    sRuntimePath string represents runtime path, relative to which 
    *           EquipCntl will read and store all data files, including
    *           configuration file, NVM files, spool file, process programs
    *
    * @param    sCfgFileName string represents the name of XML 
    *           configuration file.
    *
    * @param    log reference to Logger which allows to output 
    *           info and error messages in special log format.
    *
    * @throws   CGEMErr exception.
    */
    void init(const std::string& sRuntimePath, const std::string& sCfgFileName, 
        const Logger& log) throw (CGEMErr);

    /**
    * Runs HSMS driver, so equipment is able to send and receive SECS
    * messages after HSMS connection to HOST is established.
    *
    * @throws   CGEMErr exception.
    */
    void run() throw (CGEMErr);

    /**
    * Stops the HSMS driver.
    */
    void done();
    
    /**
    * Gets the HSMS driver's current control state.
    *
    * @return   One of the following values:
    *           NOT_CONNECTED, NOT_SELECTED, SELECTED
    */
    STATES getHSMSState();
    
    /**
    * Whether HSMS send queue is empty.
    *
    * @return   true if send queue is empty, false otherwise.
    */
    bool isSendQueueEmpty();
    
    /**
    * Enables the SECS link to host.
    * 
    * @return   eCGStateErr error code, see eCGStateErr for details.
    */
    eCGStateErr enableLink();

    /**
    * Disables the SECS link to host.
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
    * Gets the list of variables id.
    *
    * @param    lstVID reference to list of VID.
    *
    * @param    varType eGemVarType value, represents the type of
    *           variables, which id should be included in the list
    *
    * @param    bPublic true if only public variables id's will be used,
    *           false - all variable ids
    */
    void getVIDList(ListVID& lstVID, eGemVarType varType, bool bPublic = true);

    /**
    * Gets stored in database configuration items count.
    *
    * @return   The number of configuration items stored in 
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
    * @param    pValue pointer to memory block, that contains the variable 
    *           value.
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
    void getCEIDList(ListVID& lstCEID);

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
    * Gets CE configuration item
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
    * @retrun	   
	*
	* @throws   CGEMErr exception.
    */
    int setEvent(VID uiID, bool bSendBlocking = false) throw (CGEMErr);

    /**
    * Sets GEM collection event.
    *
    * @param    sCollEvent reference to string, contains the name of collection event.
	*
	* @retrun	   
    *    
    * @throws   CGEMErr exception.
    */
    int setEvent(const std::string& sCollEvent, bool bSendBlocking = false) throw (CGEMErr);

    /**
    * Gets AL configuration item
    *
    * @param    uiID alarm ID.
    *
    * @return   pointer to ALCfgItem object
    *
    * @throws   CGEMErr exception.
    */
    const ALCfgItem* getALCfgItem(VID uiID) throw (CGEMErr);

    /**
    * Gets AL configuration item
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
    void getALIDList(ListVID& lstALID);

    /**
    * Sets GEM alarm.
    *
    * @param    uiID the id of alarm.
    *    
    * @throws   CGEMErr exception.
    */
    int setAlarm(VID uiID) throw (CGEMErr);

    /**
    * Sets GEM alarm.
    *
    * @param    sAlarmName reference to string, contains the name of alarm.
    *    
    * @throws   CGEMErr exception.
    */
    int setAlarm(const std::string& sAlarmName) throw (CGEMErr);

    /**
    * Clears GEM alarm.
    *
    * @param    uiID the id of alarm.
    *    
    * @throws   CGEMErr exception.
    */
    int clearAlarm(VID uiID) throw (CGEMErr);

    /**
    * Clears GEM alarm.
    *
    * @param    sAlarmName reference to string, contains the name of alarm.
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
    * Uploads a process program to the host
    *
    * @param    pszPPID pointer to zero terminated string, represents
    *           the process program id, that should be uploaded to the host
    *
    * @return   
    *
    * @throws   CGEMErr exception.
    */
	int uploadPPToHost(const char* pszPPID, SECS_B& ACKC7) throw (CGEMErr);
    
    /**
    * Downloads a process program from the host
    *
    * @param    pszPPID pointer to zero terminated string, represents
    *           the process program id, that should be uploaded to the host
    *
    * @return   
    *
    * @throws   CGEMErr exception.
    */
    int downloadPPFromHost(const char* pszPPID, 
		bool& bWriteStatus) throw (CGEMErr);

    /**
    * Sends synchronously a primary SECS message and waits for reply.
    *
    * @param    sendMsg reference to ASMsg structure represents 
    *           primary SECS message needed to be sent
    *
    * @param    recvMsg reference to ASMsg structure represents 
    *           reply secondary SECS message
    *
    * @return   
    */
    int sendSECSMsg(const ASMsg& sendMsg, ASMsg& recvMsg) throw (CGEMErr);

    int sendSECSMsgWOCheck(const ASMsg& sendMsg, ASMsg& recvMsg) throw (CGEMErr);

    /**
    * Sends asynchronously a primary SECS message.
    *
    * @param    sendMsg reference to ASMsg structure represents 
    *           primary SECS message needed to be sent
    *
    * @return   
    */
    int postSECSMsg(const ASMsg& sendMsg) throw (CGEMErr);

    //-------------------------------------------------------------------------
    // HSMS interface functions
    //-------------------------------------------------------------------------

    /**
    * Dispatches the incoming SECS message. This function is called by 
    * HSMS driver in case that there is a SECS message in the driver's
    * queue.
    *
    * @param    pBuf pointer to char buffer, contains the raw SECS message.
    *
    * @param    uiBufferSize an unsigned integer, represents the 
    *           size of buffer contains the raw SECS message.
    *
    * @return   true if the message dispatched successfully, false 
    *           otherwise.
    */
    virtual bool Dispatch(char* pBuf, uint32 uiBufferSize);
	
    /**
    * Notifies about errors occured in HSMS driver.
    *
    * @param    error an error code represented by eHSMSERRORS enum.
    *
    * @param    uiTicket - message ticket number for which the error is 
    *           occured, or 0 if error does not concern with 
    *           SECS messages sending.
    */
    virtual void ErrorNotify(eHSMSERRORS error, uint32 uiTicket = 0);
	
    /**
    * Notifies about successful message delivery. The msg parameter
    * has a meaning only if a SECS message sent hasn't W bit set, 
    * otherwise it will be initialized as NULL pointer.
    *
    * @param    uiTicket ticket number of delivered message
    *
    * @param    Stream the stream number of SECS message SnFm
    *
    * @param    Function the function number of SECS message SnFm
    *
    * @param    msg pointer to delivered raw SECS message
    */
    virtual void MsgDeliveryNotify(uint32 uiTicket, char Stream,
		char Function, const char* msg = NULL);
    
    /**
    * Notifies about ticket assigning to the primary SECS message 
    * (with W bit set), which should be sent by HSMS driver. This function
    * is called before actual message is sent.
    *
    * @param    uiTicket ticket number, assigned to the primary
    *           SECS message with W bit set
    *
    * @param    bSync 0, if message is sent asynchronously, other value
    *           if message is sent synchronously(blocking send)
    */
    virtual void TicketNotify(uint32 uiTicket, int bSync);
	    
    /**
    * Notifies HSMS driver about SECS message processing error
    *
    * @param    error an error code represented by eGEMERRORS enum.
    *
    * @param    pBuf pointer to char buffer, contains the raw SECS message.
    */
	virtual void MsgProcessError(eGEMERRORS error, char* pBuf);
	    
    /**
    * Returns back the send messages, when HSMS driver is offline. 
    *
    * @param    pBuf pointer to char buffer, contains the raw SECS message.
    *
    * @param    uiBufferSize an unsigned integer, represents the 
    *           size of buffer contains the raw SECS message.
    *
    * @return   true if returned message processed normally and should 
    *           be removed from HSMS driver's queue, false otherwise.
    */
	virtual bool GetMsgBack(char* pBuf, uint32 uiBufSize);

    //-------------------------------------------------------------------------
    // User callback registrants
    //-------------------------------------------------------------------------

    bool addPrimaryHandler(SECS_BYTE S, SECS_BYTE F, fnPrimaryProcess pFunc, 
                           bool bProcessSync) throw (CGEMErr);

    bool addSecondaryHandler(SECS_BYTE S, SECS_BYTE F, fnSecondaryProcess pFunc, 
                           bool bProcessSync) throw (CGEMErr);

    void regRC2Instance(RC2Equip* pRC2Equip)
    {
        m_pRC2Equip = pRC2Equip;
    }

    //-------------------------------------------------------------------------
    // Utility getter functions
    //-------------------------------------------------------------------------

    /**
    * Gets the reference to EquipCfg object.
    *
    * @return   reference to EquipCfg object.
    */
    EquipCfg& getConfig()
    {
        return m_Cfg;
    }

    /**
    * Gets the reference to EstabCommSM object.
    *
    * @return   reference to EstabCommSM object.
    */
    EstabCommSM& getLinkSM()
    {
        return m_EstabCommSM;
    }

    /**
    * Gets the reference to ControlSM object.
    *
    * @return   reference to ControlSM object.
    */
    ControlSM& getControlSM()
    {
        return m_ControlSM;
    }

    /**
    * Gets the reference to SpoolSM object.
    *
    * @return   reference to SpoolSM object.
    */
    SpoolSM& getSpoolSM()
    {
        return m_SpoolSM;
    }

    RC2Equip* getRC2()
    {
        return m_pRC2Equip;
    }

    ThreadMgr* getThreadMgr()
    {
        return m_pThreadMgr;
    }

    Logger* getLog()
    {
        return m_pLog;
    }


    //-------------------------------------------------------------------------
    // Frequently used functions
    //-------------------------------------------------------------------------

    /**
    * Gets the GemMDLN variable value
    *
    * @return   pointer to zero terminated string, represents the 
    *           value of GemMDLN variable value.
    */
    const char* getMDLN();

    /**
    * Gets the GemSoftRev variable value
    *
    * @return   pointer to zero terminated string, represents the 
    *           value of GemSoftRev variable value.
    */
    const char* getSOFTREV();

    /**
    * Gets the GemTime variable value
    *
    * @return   pointer to zero terminated string, represents the 
    *           value of GemTime variable value.
    */
    const char* getTIME();

    /**
    * Gets the GemPPDir variable value
    *
    * @return   pointer to zero terminated string, represents the 
    *           value of GemPPDir variable value.
    */
    const char* getPPDir();

    /**
    * Gets the equipment dependent configuration file name
    *
    * @return   pointer to zero terminated string, represents the 
    *           equipment dependent configuration file name.
    */
    const char* getDeviceConfigFileName();

    void setMessageSendRecvLog(bool bMessageLogOn = true);

    std::string getRTPath(){return m_sRuntimePath;}


private:

    void initCommState() throw (CGEMErr);
    void initControlState() throw (CGEMErr);
    void initSpool() throw (CGEMErr);

    int isSendAllowed(const ASMsg& msg);
    bool sendMsgAndWait(CSECSMsg& secsMsgSend, CSECSMsg*& secsMsgRecv,
        uint32& puiTicket, WaitErr& retWait);

    SECS_BYTE* getSendMsgBuffer(uint32& uiMsgBufferSize, 
        uint32 uiNeededSize = 0);

    void dispatchPrimary(CSECSMsg& msg) throw (CGEMErr);
    void dispatchSecondary(CSECSMsg& msg) throw (CGEMErr);
    
    static int processPrimary(void* pvParam, Event* pEvent = NULL);
    static int processSecondary(void* pvParam, Event* pEvent = NULL);


    bool returnMsgBufferBack(uint32 uiTicket);
	void returnMsgBufferBack(char* pMsgBuffer, uint32 uiMsgBufferSize);

    void logSendReceiveMsg(const ASMsg::Hdr& hdr, bool bIsReceived,
        bool bIsSync, const char* pszDescription = NULL);

    void logMsgError(const ASMsg::Hdr& hdr, const char* pszDescription);

    bool putToSpool(const ASMsg& msg);

    void terminateAllWaitingSends();

	void terminateRun();
    
    std::string m_sRuntimePath;
    Logger* m_pLog;
    ThreadMgr* m_pThreadMgr;

    bool m_bIsInit;
    bool m_bIsRun;
    bool m_bIsDone;

    bool m_bMessageLogOn;

    MapPrimPFunc m_mapPrimPFunc;
    MapSecPFunc m_mapSecPFunc;
    Mutex m_mutPPFunc;

    MapTicket m_mapTicket;
    Mutex m_mutTicket;

    Mutex m_mutSenderLocker;

    std::string m_sDesc;
    int m_iHandle;

    //UTILITY objects
    EquipCfg  m_Cfg;
    EstabCommSM m_EstabCommSM;
    ControlSM m_ControlSM;
    SpoolSM m_SpoolSM;

    CHSMSDevice* m_pDrv;

    RC2Equip* m_pRC2Equip;

    

};

#endif // #ifndef EquipDrvMgr_h_included
