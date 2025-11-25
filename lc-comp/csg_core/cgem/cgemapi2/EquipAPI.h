#ifndef EquipAPI_h_included
#define EquipAPI_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       EquipAPI.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        8/6/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    HSMS equipment API.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           8/6/2005
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "cgemapi2.h"
#include "drvmgr.h"

// ST "standard"
// Addition to support exceptional behavior of the fallawing variables
#define ST_DEVICENAME_EC_VID         5  // "GemDeviceName"
#define ST_DATAID_SV_VID            29  // "GemDataId"
#define ST_PREVIOUSCEID_SV_VID      34  // "GemPreviousCEID"
#define ST_PREVIOUSCOMMAND_SV_VID   35  // "GemPreviousCommand"
#define ST_CLOCK_SV_VID             27  // "GemDateTime"
#define ST_TIME_SV_VID              40  // "GemTime"

class CHSMSDevice;

namespace cgem
{

class   CfgEquip;
class   SMEstabComm;
class   SMControl;
class   SMSpool;
struct  MsgParam;
class   VarMatTime;
class   VarMatSTTime;
class   TableMgr;
class   FileCatalog;

class CGEMAPI2_API EquipAPI : public CDrvMgr
{
//friends
friend class CfgEquip;
friend class SMSpool;
friend class SMControl;
friend class SMEstabComm;

public:
    
    /**
    * Constructor.
    */
    EquipAPI(void);

    /**
    * Destructor.
    */
    virtual ~EquipAPI(void);

    /**
    * Get the pointer to CfgEquip object, used to access the equipment 
    * data collection.
    *
    * @return   pointer to CfgEquip object.
    */
    inline CfgEquip* getCfg() const
    {
        return m_pCfg;
    }

    /**
    * Get the pointer to TableMgr object, used to access the equipment 
    * table services.
    *
    * @return   pointer to TableMgr object.
    */
    inline TableMgr* getTableMgr() const
    {
        return m_pTableMgr;
    }

    /**
    * Whether the diagnostic messages are enabled or not.
    *
    * @return   true if diagnostic messages are enabled, false otherwise.
    */
    inline bool isDiagEnabled() const
    {
        return m_bDiag;
    }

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
    * Sets the initial Communication state (GemInitCommState EC).
    *
    * @param    CommState possible values are cgCommDisabled and
    *           cgCommEnabled.
    */
    eCGStateErr setInitCommState(eCGCommState CommState);

    /**
    * Gets the initial Communication state (GemInitCommState EC).
    *
    * @return   CommState possible values are cgCommDisabled and
    *           cgCommEnabled.
    */
    eCGCommState getInitCommState();
 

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
    * Gets the HSMS driver's current control state.
    *
    * @return   One of the following values:
    *           NOT_CONNECTED = 0, NOT_SELECTED = 1, SELECTED = 2
    */
    int getHSMSState();

    /**
    * Gets the control state. 
    *
    * @return   eCGControlState current control state.
    */
    eCGControlState getControlState();

    /**
    * Sets the init control state. 
    *
    * @return   eCGControlState current control state.
    */
    eCGStateErr setInitControlState(eCGControlState controlState);

    /**
    * Gets the init control state. 
    *
    * @return   eCGControlState current control state.
    */
    eCGControlState getInitControlState();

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
    * A notification function, called when HSMS host driver sends a 
    * diagnostic message to the application.
    *
    * @param    pszFrom pointer to string, which represents the 
    *           error message source.
    *
    * @param    pszMsg pointer to string, which represents the 
    *           diagnostic message.
    */
    virtual void onDiag(const char* pszFrom ,const char* pszMsg) = 0;

    /**
    * A notification function, called when HSMS host driver sends an error
    * message to the application.
    *
    * @param    pszFrom pointer to string, which represents the 
    *           error message source.
    *
    * @param    pszMsg pointer to string, which represents the 
    *           error message.
    */
    virtual void onError(const char* pszFrom, const char* pszMsg) = 0;
    
    /**
    * This function is a callback function called by EquipAPI
    * at the time when communications with host should be established as
    * a result of S1F13W - S1F14 transaction. 
    * 
    *
    * @return   0 if equipment allows to connect to the host, other
    *           value represents an error. By default, 0 is returned.
    */
    virtual SECS_B onCommAck() = 0;

    /**
    * This function is a callback function called by EquipAPI
    * at the time when host requests equipment to go offline/host offline.
    * (S1F15W - S1F16 transaction initiated by host).
    *
    * @return   0 if equipment accepts the offline request, other
    *           value represents an error.
    */
    virtual SECS_B onOfflineAck() = 0;

    /**
    * This function is a callback function called by EquipAPI
    * at the time when host requests equipment to go online.
    * (S1F17W - S1F18 transaction initiated by host).
    *
    * @return   0 - if equipment accepts the go online request, 
    *           1 - if equipment is in offline/equipment offline state
    *               and can not go online,
    *           2 - if equipment is in online/remote or online/local
    *               state and can not go online.
    */
    virtual SECS_B onOnlineAck() = 0;

    /**
    * This function is a callback function called by EquipAPI
    * at the time when host sets a value of some equipment constant. 
    * Note, that this function will be called only for variables
    * which are defined in equipment configuration XML file with
    * EquipNotify flag set to "yes".
    *
    * @param    uiID equipment constant variable ID.
    *
    * @param    diValue value of equipment constant variable 
    *           set by host.
    *
    * @return   0 - accepted
    *           1 - denied, at least one constant does not exist
    *           2 - denied, busy
    *           3 - denied, at least one constant out of range
    *           4-63 - reserved, other equipment specific error
    *
    * @comment  In some cases equipment can forbid to change
    *           the equipment constant value if this change can interfere
    *           with the current processing state, so in these cases
    *           the 2 code should be returned. It is not necessary to
    *           update the variable value, since it will be performed
    *           by EquipAPI itself.
    */
    virtual SECS_B onHostSetECBefore(VID uiID, const CDataItem& diValue) = 0;

    virtual void onHostSetECAfter(VID uiID, const CDataItem& diValue) = 0;
       
    /**
    * This function is a callback function called by EquipAPI
    * when the Control State of equipment is changed.
    *
    * @param    PrevState previous control state of equipment.
    *
    * @param    CurState current(new) control state of equipment.
    *
    * @return   true if equipment accepts the change of control state,
    *           false otherwise.
    */
    virtual bool onControlStateChange(eCGControlState PrevState, 
        eCGControlState CurState) = 0;

    /**
    * This function is a callback function called by EquipAPI
    * when the Link State of equipment is changed.
    *
    * @param    PrevState previous link state of equipment.
    *
    * @param    CurState current(new) link state of equipment.
    */
    virtual void onLinkStateChange(eCGLinkState PrevState, 
        eCGLinkState CurState) = 0;

    /**
    * This function is a callback function called by EquipAPI
    * when the Spool State of equipment is changed.
    *
    * @param    PrevState previous spool state of equipment.
    *
    * @param    CurState current(new) spool state of equipment.
    */
    virtual void onSpoolStateChange(eCGSpoolState PrevState, 
        eCGSpoolState CurState) = 0;
        
    /**
    * Gets the GemMDLN variable value
    *
    * @return   pointer to zero terminated string, represents the 
    *           value of GemMDLN variable value.
    */
    const char* getMDLN() const
    {
        return m_szMDLN;
    }

    /**
    * Gets the GemSoftRev variable value
    *
    * @return   pointer to zero terminated string, represents the 
    *           value of GemSoftRev variable value.
    */
    const char* getSOFTREV() const
    {
        return m_szSOFTREV;
    }

    const char* getHSMSDesc() const
    {
        return m_sDesc.c_str();
    }

    /**
    * Gets the GemPPDir variable value
    *
    * @return   pointer to zero terminated string, represents the 
    *           value of GemPPDir variable value.
    */
    const char* getPPDir();

    /**
    * Gets the GemDSDir variable value
    *
    * @return   pointer to zero terminated string, represents the 
    *           value of GemDSDir variable value.
    */
    const char* getDSDir();

    /**
    * Sends a primary SECS II message to the equipment and waits for 
    * reply if it is requested. 
    *
    * @param    msgSend reference to ASMsg, which represents the SECS II
    *           message to be sent.     
    *
    * @param    msgRecv reference to ASMsg, which represents the received 
    *           SECS II message if reply is requested in msgSend.
    *           
    * @return   eSMStat send message status code.
    */
    eSMStat sendSECSMsg(const ASMsg& msgSend, ASMsg& msgRecv);

    /**
    * Sends asynchronously a primary SECS message.
    *
    * @param    msgSend reference to ASMsg structure represents 
    *           primary SECS message needed to be sent
    *
    * @return   eSMStat send message status code.
    */
    eSMStat postSECSMsg(const ASMsg& msgSend);

    virtual void updateEquipLibPPIDList() = 0;

    void setLogVerbosity(eLogVerbosity logVerb)
    {
        m_logVerb = logVerb;
    }

    // ST "standard"
    // Addition to support exceptional behavior of Equipment Constant VID 5 "DeviceName"
    void setTesterName(const std::string& strTesterName) {  m_strTesterName = strTesterName;  }
    const std::string& getTesterName() const {  return m_strTesterName;  }
protected:

    typedef std::map<unsigned int, MsgParam*> MapTicket;
    typedef std::pair<unsigned int, MsgParam*> PairTicket;

    void init(const char* pszCfgFileName, const char* pszEquipLibName,
        const char* pszRTPath);

    void done();

    void logMsgDiag(CSECSMsg* pSECSMsg, bool bIsReceived, 
        const char* pszDescription = NULL);

    void logMsgDiag(const ASMsg::HDR& hdr, bool bIsReceived, 
        const char* pszDescription = NULL);
    
    eSMStat sendSECSMsgWOCheck(const ASMsg& msgSend, 
        ASMsg& msgRecv);
    
    eSMStat postSECSMsgWOCheck(const ASMsg& msgSend);

    eSMStat sendMsg(CSECSMsg& secsMsgSend, bool bSync,
        unsigned int& uiTicket, MsgParam*& pMsgParam);
    
    eSMStat isSendAllowed(const ASMsg& msg);
    
    SECS_BYTE* getSendMsgBuffer(unsigned int& uiMsgBufferSize, 
        unsigned int uiNeededSize = 0);

    bool returnMsgBufferBack(unsigned int uiTicket);
    void returnMsgBufferBack(char* pMsgBuffer, unsigned int uiMsgBufferSize);

    bool putToSpool(const ASMsg& msg);

    bool createMsgParam(ASMsg::HDR hdr, unsigned int uiTicket, 
        bool bSync, MsgParam*& pMsgParam);

    bool sendMsgAndWait(CSECSMsg& secsMsgSend, CSECSMsg*& secsMsgRecv,
        unsigned int& uiTicket, eWMStat& stat);

    virtual eMsgErr onSECSMsgPrmRecv(const ASMsg& msgRecv, 
        ASMsg& msgSend) = 0;

    virtual eMsgErr onSECSMsgSecRecv(const ASMsg& msgRecv) = 0;

    virtual void afterSECSMsgPrmRecv(const ASMsg& msgRecv, 
        ASMsg& msgSend) = 0;

    virtual void initEquipLib(const char* pszEquipLibName, 
        const char* pszRTPath) = 0;

    

#ifdef WIN32
    void addFoundPPtoList(WIN32_FIND_DATA& FileData, 
        std::list<std::string>& lstPP);
#endif

    CfgEquip* m_pCfg;
    VarMatTime* m_pVarMatTime;
    VarMatSTTime* m_pVarMatSTTime;  // ST "standard" addition for "GemTime" SV

    SMEstabComm* m_pSMEstabComm;
    SMControl* m_pSMControl;
    SMSpool* m_pSMSpool;
    TableMgr* m_pTableMgr;

    std::string m_sDesc;
    bool m_bExit;
    bool m_bPrmMsgRecv;
    bool m_bSecMsgRecv;
    bool m_bSchedNotifyParam;

    std::list<CSECSMsg*> m_lstDispPrmMsg;
    std::list<CSECSMsg*> m_lstDispSecMsg;
    std::list<NotifyParam*> m_lstSchedNotifyParam;

    amcl::mt::Mutex m_mutDispMsg;
    amcl::mt::Event m_evtDispMsg;
    amcl::mt::Event m_evtDispPrmMsg;
    amcl::mt::Event m_evtDispSecMsg;
    
    amcl::mt::Thread* m_pthDispPrmMsg;
    amcl::mt::Thread* m_pthDispSecMsg;

    amcl::mt::Mutex m_mutMsgParam;
    amcl::mt::Event m_evtMsgParam;
    
    amcl::mt::Mutex m_mutSchedNotifyParam;
    amcl::mt::Event m_evtSchedNotifyParam;
    amcl::mt::Thread* m_pthSchedNotifyParam;

    /*
    amcl::mt::Mutex m_mutSchedAlarm;
    amcl::mt::Event m_evtSchedAlarm;
    amcl::mt::Thread* m_pthSchedAlarm;
    */

    amcl::mt::Mutex m_mutSenderLocker;
    amcl::mt::Mutex m_mutReceiverLocker;

    MapTicket m_mapTicket;
    amcl::mt::Mutex m_mutTicket;

    bool m_bDiag;
    eLogVerbosity m_logVerb;
    
    FileCatalog* m_pPPCatalog;

    amcl::mt::Mutex m_mutExit;

    // ST "standard"
    // Addition to support exceptional behavior of Equipment Constant VID 5 "DeviceName"
    std::string  m_strTesterName;

private:
    void initCommState();
    void initControlState();
    void initSpool();
    void initCommonVars();

    static void* thDispPrmMsg(void* pvParam);
    static void* thDispSecMsg(void* pvParam);
    static void* thSchedNotifyParam(void* pvParam);
    
    void dispatchPrm();
    void dispatchSec();

    void schedAllNotifyParam();
    
    void waitAndCopyPrm(std::list<CSECSMsg*>& lstMsg);
    void waitAndCopySec(std::list<CSECSMsg*>& lstMsg);
    void waitAndCopyNotifyParam(std::list<NotifyParam*>& lstCEID);
        
    void dispatchMsg(CSECSMsg* pMsg);
    void dispatchMsgPrm(CSECSMsg* pMsg);
    void dispatchMsgSec(CSECSMsg* pMsg);
    void abortMsg(CSECSMsg* pMsg);
    MsgParam* findMsgParam(unsigned int uiTicket);

    void sendS9(eMsgErr err, SECS_BYTE* pErrMsgBuf,
        unsigned int pErrMsgTicket);

    void terminateAllWaitingSends();

    virtual bool Dispatch(char* pMsgBuffer, 
        unsigned int uiMsgBufferSize);

    virtual void ErrorNotify(eHSMSERRORS error, 
        unsigned int uiTicket = 0);

    virtual void MsgDeliveryNotify(unsigned int nTicket, 
        char Stream, char Function, const char* msg = NULL);

    virtual void TicketNotify(unsigned int uiTicket, int iSyn);
    
    virtual void TicketNotifyEx(char* pBuf, unsigned int nBufSize, 
        unsigned int nBytesSend, unsigned int nTicket, int bSynch);

    virtual void MsgProcessError(eGEMERRORS error, 
        char* pBuf);

    virtual bool GetMsgBack(char* ptr_send_data, 
        unsigned int uiBytesSend);

    CHSMSDevice*    m_pHSMS;
    char            m_szMDLN[MAX_MDLN + 1];
    char            m_szSOFTREV[MAX_SOFTREV + 1];
    bool            m_bBlCESend;

    MemPoolFixed<MsgParam> m_poolMsgParam;
};

}; //namespace cgem


#endif // #ifndef EquipAPI_h_included
