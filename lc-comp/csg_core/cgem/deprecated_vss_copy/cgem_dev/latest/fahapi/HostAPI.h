#ifndef HostAPI_h_included
#define HostAPI_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       HostAPI.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        14/12/2004 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    HSMS Host API.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           14/12/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "DefFAH.h"
#include "HostCfgItem.h"
#include "drvmgr.h"
#include "secsapi.h"

class MsgParam;
class CHSMSDevice;
class ThreadMgr;
class Mutex;
class Event;

namespace fah
{

typedef std::map<unsigned int, MsgParam*, std::less<unsigned int> > MapTicket;
typedef std::pair<unsigned int, MsgParam*> PairTicket;

struct DataSet
{
    char m_szDSName[MAX_DSNAME_STR + 1];
    SECS_U4 m_uiCkPnt;
    File* pFile;
};

typedef std::map<unsigned int, DataSet*, std::less<unsigned int> > MapDataSet;
typedef std::pair<unsigned int, DataSet*> PairDataSet;


/**
* Represents the amount of time (in milliseconds) that should be passed
* after successful delivery of Establish Communications 
* Acknowledge(S1,F14) in order to suppose, that communications are 
* established.
*/
const int WAIT_CONN_ESTAB = 100;

/**
* Send SECS/SML message status codes.
*/
enum FAHAPI_API eSMStat
{
    SM_OK,              /**<Message has been sent without an error.*/
    SM_FAIL_TERM,       /**<Message send failed, the HSMS driver is terminating.*/
    SM_ABORTED,         /**<Message has been aborted, F0 received.*/
    SM_FAIL_NC,         /**<Message send failed, no connection with equipment exists.*/
    SM_FAIL_SEC,        /**<Message send failed, can not send a secondary message.*/
    SM_TIMEOUT,         /**<Message send failed, T3 timeout occurred while sending.*/
    SM_ALLOC_ERR,       /**<Message send failed, buffer allocation error.*/
    SM_NO_BUFF,         /**<Message send failed, no more buffers available.*/
    SM_ENC_ERR,         /**<Message send failed, message encoding error.*/
    SM_DEC_ERR,         /**<Message send failed, message decoding error.*/
    SM_UNEXP,           /**<Message send failed, unexpected reply received.*/
    SM_ERR              /**<Message send failed, unknown error*/
};

/**
* Send SECS/SML message status codes.
*/
enum FAHAPI_API eWPMStat
{
    WPM_OK,               /**<Wait for primary message arrival was successful.*/
    WPM_FAIL_THREAD,      /**<Wait for primary message failed, thread creation error.*/
    WPM_FAIL_EVT,         /**<Wait for primary message failed, event creation error.*/
    WPW_FAIL_TERM,        /**<Wait for primary message failed, the HSMS driver is terminating.*/
    WPW_FAIL_TIMEOUT,     /**<Wait for primary message failed, timeout exceeds.*/
    WPM_ERR               /**<Wait for primary message failed, unknown error*/
};

/**
* "Another" SECS II message. Encapsulates SECSApi's CDataItem and 
*  SECS II message header's some useful fields.
*/
class FAHAPI_API ASMsg
{
public: 

    /**
    * ASMsg's SECS II message header some useful fields.
    */
    struct HDR
    {
        /**
        * Constructor.
        */
        HDR():
        S(0), F(0), W(0), T(0)
        {
        }
        
        /**
        * Constructor.
        *
        * @param    S SECS II message stream number.
        *
        * @param    F SECS II message function number.
        *
        * @param    W SECS II message reply flag (for primary messages only).
        *
        * @param    T SECS II message ticket number.
        */
        HDR(unsigned char S,
            unsigned char F,
            unsigned char W,
            unsigned int  T):
        S(S), F(F), W(W), T(T)
        {
        }

        /**
        * SECS II message stream number.
        */
        unsigned char S;

        /**
        * SECS II message function number.
        */
        unsigned char F;

        /**
        * SECS II message reply flag (for primary messages only).
        */
        unsigned char W;

        /**
        * SECS II message ticket number.
        */
        unsigned int  T;
    };

    /**
    * Constructor.
    */
    ASMsg(): 
    m_Hdr(0, 0, 0, 0)
    {
    }

    /**
    * Constructor.
    *
    * @param    S SECS II message stream number.
    *
    * @param    F SECS II message function number.
    *
    * @param    W SECS II message reply flag (for primary messages only).
    *
    * @param    T SECS II message ticket number.
    */
    ASMsg(unsigned char S,
        unsigned char F, 
        unsigned char W,
        unsigned int T):
    m_Hdr(S, F, W, T)
    {
    }

    /**
    * Destructor.
    */
    virtual ~ASMsg()
    {
    }
    
    /**
    * Gets the message header information.
    *
    * @return   Reference to HDR structure, which represents the
    *           SECSII message header,
    */
    const HDR& getHeader() const
    {
        return m_Hdr;
    }

    /**
    * Sets the message header information.
    *
    * @param    Reference to HDR structure, which represents the
    *           SECSII message header,
    */
    void setHeader(const HDR& hdr)
    {
        m_Hdr = hdr;
    }
    
    /**
    * Gets the message data.
    *
    * @return   Pointer to CDataItem structure, which represents the
    *           SECSII message data(content),
    */
    CDataItem* getData()
    {
        return &m_data;
    }

private:    

    //ASMsg(const ASMsg& other);
    //ASMsg& operator =(const ASMsg& other);

    HDR m_Hdr;
    CDataItem m_data;
};

class HDrv;
typedef bool (*ProcMsgPtr)(HDrv* pDrv, ASMsg& msgRecv, ASMsg& msgSend) throw (FAHErr);

/**
* HSMS Host device driver class. In order to process SECS II messages and
* receive notifications, a particular implementation should derive
* from this class.
*/
class FAHAPI_API HDrv : public CDrvMgr
{
public:
 
    /**
    * Report statuses.
    */
    struct RepStat
    {
        /**
        * Constructor.
        */
        RepStat():
        m_bSMLReport(0), m_bSECSReport(0), m_bDiagReport(0)
        {

        }

        /**
        * Whether application should receive SECS messages
        * send and receive notification in SML format.
        */
        bool m_bSMLReport;

        /**
        * Whether application should receive SECS messages
        * send and receive notification.
        */
        bool m_bSECSReport;

        /**
        * Whether application should receive HSMS Host driver
        * diagnostic messages.
        */
        bool m_bDiagReport;
    };
    
    struct WaitParam
    {
        Event* pTermEvent;
        HDrv* pHDrv;
        unsigned long ulTimeout;
    };


    /**
    * Constructor.
    *
    * @param    pHostCfg pointer to HostCfgItem, which contains
    *           HSMS HOST driver configuration parameters.
    *
    * @param    rep reference to RepStat structure, which 
    *           represents the various notification flags.
    *
    * @throws   FAHErr exception. 
    *           The detailed error description can be retrieved by
    *           using FAHErr::what() member function.
    */
    HDrv(const HostCfgItem* pHostCfg, const RepStat& rep) throw (FAHErr);

    /**
    * Destructor.
    */
    virtual ~HDrv(void);
    
    /**
    * Disables the link to equipment.
    */
    bool disableLink();

    /**
    * Enables the link to equipment.
    */
    bool enableLink();

    /**
    * Sends a primary SECS II message to the equipment and waits for reply if
    * reply is requested. 
    *
    * @param    msgSend reference to ASMsg, which represents the SECS II
    *           message to be sent.     
    *
    * @param    msgRecv reference to ASMsg, which represents the received 
    *           SECS II message if reply is requested in msgSend.
    *           
    * @return   eSMStat send message status code.
    */
    eSMStat sendSECSMsg(ASMsg& msgSend, ASMsg& msgRecv);

    /**
    * Sends a primary SML message to the equipment and waits for reply if
    * reply is requested. 
    *
    * @param    sMsgSend reference to std::string, which represents the SML
    *           message to be sent.     
    *
    * @param    msgRecv reference to to std::string, which represents the  
    *           received SML message if reply is requested in sMsgSend.
    *           
    * @return   eSMStat send message status code.
    */
    eSMStat sendSMLMsg(const std::string& sMsgSend, std::string& sMsgRecv);

    /**
    * Waits for specific primary message arrival. 
    *
    * @param    hdr the primary message header on which the wait is 
    *           performed. Note, that only S and F members of hdr structure are 
    *           used to perform the wait.
    *
    * @param    ulTimeout an unsigned long value used to define the ammount
    *           of time (in milliseconds) during which the wait on message
    *           is performed.
    *
    * @param    msgRecv reference to ASMsg, which represents the received 
    *           primary SECS II message.
    *
    * @param    pTermEvent pointer to Event object used to terminate the 
    *           waitPrimary function execution.
    *           
    * @return   eWPMStat wait primary message status code.
    */
    eWPMStat waitPrimary(const ASMsg::HDR& hdr, unsigned long ulTimeout, 
        ASMsg& msgRecv, Event* pTermEvent) throw (FAHErr);
    
    /**
    * Gets the description of eSMStat send message status code.
    *
    * @param    sendStatus eSMStat send message status code.
    *
    * @return   A pointer to zero terminated string, which represents the
    *           description of given status code.
    */
    static const char* getSendStatusDesc(eSMStat sendStatus);

    /**
    * Gets the description of eWPMStat wait primary message status code.
    *
    * @param    waitStatus eWPMStat wait primary message status code.
    *
    * @return   A pointer to zero terminated string, which represents the
    *           description of given status code.
    */
    static const char* getWaitStatusDesc(eWPMStat waitStatus);

    /**
    * A notification function, called when communication with GEM compliant
    * equipment is established/neglected.
    *
    * @param    bIsConnected true if communication is established, false
    *           if communication is neglected.
    *
    * @throws   FAHErr exception. 
    *           The detailed error description can be retrieved by
    *           using FAHErr::what() member function.
    */
    virtual void onCommState(bool bIsConnected) throw (FAHErr)
    {
        return;        
    }

    /**
    * A notification function, called when S1F13 Establish communications message
    * is received by HSMS Host driver. 
    *
    * @return   0    - Establish Communications request is accepted by host,
    *           1    - Establish Communications request is denied by host, 
    *                  equipment should try again to establish communications.
    *           2-63 - Host specific refuse codes, equipment should try again
    *                  to establish communications.
    *
    * @throws   FAHErr exception. 
    *           The detailed error description can be retrieved by
    *           using FAHErr::what() member function.
    */
    virtual unsigned char onCommAck() throw (FAHErr)
    {
        return 0;
    }
    
    /**
    * A notification function, called when HSMS host driver sends a diagnostic
    * message to the application.
    *
    * @param    sDiagMsg reference to std::string, which represents the 
    *           diagnostic message, sent by HSMS host driver.
    */
    virtual void onDiag(const std::string& sDiagMsg)
    {
        return;
    }

    /**
    * A notification function, called when HSMS host driver sends an error
    * message to the application.
    *
    * @param    sDiagMsg reference to std::string, which represents the 
    *           error message, sent by HSMS host driver.
    */
    virtual void onError(const std::string& sErrorMsg)
    {
        return;
    }

    /**
    * A notification function, called when HSMS host driver sends the SML
    * message send/receive report. Note, that this report can be disabled or
    * enabled by using setSMLReportStatus() member function. The initial state
    * of reporting is set in HDrv ctor.
    *
    * @param    hdr the header of sent/received message.
    *
    * @param    bIsReceived represents the "direction" of message.
    *           true if message is received, false if message is sent.
    *
    * @param    sSMLMsg reference to std::string, which represents the 
    *           SML message.
    */
    virtual void onSMLReport(const ASMsg::HDR& hdr, bool bIsReceived,
        const std::string& sSMLMsg)
    {
        return;
    }

    /**
    * A notification function, called when HSMS host driver sends the SECS II
    * message send/receive report. Note, that this report can be disabled or
    * enabled by using setSECSReportStatus() member function. The initial state
    * of reporting is set in HDrv ctor.
    *
    * @param    hdr the header of sent/received message.
    *
    * @param    bIsReceived represents the "direction" of message.
    *           true if message is received, false if message is sent.
    *
    * @param    sSECSMsg reference to std::string, which represents the 
    *           SECS II message.
    */
    virtual void onSECSReport(const ASMsg::HDR& hdr, bool bIsReceived,
        const std::string& sSECSMsg)
    {
        return;
    }   

    /**
    * A notification function, called when HSMS host driver receives a primary
    * SECS II message from equipment. A particular host application should
    * override this function in order to process the SECS II messages, sent 
    * by equipment.
    *
    * @param    msgRecv reference to received SECS II message.
    *
    * @param    msgSend reference to SECS II message that should be sent back
    *           to the equipment if reply is requested in the msgRecv.
    *
    * @return   true if received message is successfully processed, false
    *           otherwise.
    *
    * @throws   FAHErr exception. 
    *           The detailed error description can be retrieved by
    *           using FAHErr::what() member function.
    */
    virtual bool onSECSMsg(ASMsg& msgRecv, 
        ASMsg& msgSend) throw (FAHErr)
    {
        return false;
    }
    
    /**
    * Gets the connection status.
    *
    * @return   true if equipment is connected and communications 
    *           are established, false otherwise.
    */
    bool isConnected()
    {
        return m_bIsConnected;
    }

    /**
    * Gets the SML report status.
    *
    * @return   true if HSMS host driver should send the report,
    *           false otherwise.
    */
    bool getSMLReportStatus()
    {
        return m_rep.m_bSMLReport;
    }
    
    /**
    * Gets the SECS II report status.
    *
    * @return   true if HSMS host driver should send the report,
    *           false otherwise.
    */
    bool getSECSReportStatus()
    {
        return m_rep.m_bSECSReport;
    }

    /**
    * Gets the diagnostic messages report status.
    *
    * @return   true if HSMS host driver should send the report,
    *           false otherwise.
    */
    bool getDiagReportStatus()
    {
        return m_rep.m_bDiagReport;
    }

    /**
    * Sets the SML report status.
    *
    * @param    bOn true if HSMS host driver should send the report,
    *           false otherwise.
    */
    void setSMLReportStatus(bool bOn)
    {
        m_rep.m_bSMLReport = bOn;
    }

    /**
    * Sets the SECS II report status.
    *
    * @param    bOn true if HSMS host driver should send the report,
    *           false otherwise.
    */
    void setSECSReportStatus(bool bOn)
    {
        m_rep.m_bSECSReport = bOn;
    }

    /**
    * Sets the diagnostic messages report status.
    *
    * @param    bOn true if HSMS host driver should send the report,
    *           false otherwise.
    */
    void setDiagReportStatus(bool bOn)
    {
        m_rep.m_bDiagReport = bOn;
    }

    /**
    * Gets the HSMS host driver's configuration parameters
    *
    * @param    bOn true if HSMS host driver should send the report,
    *           false otherwise.
    */
    const HostCfgItem* getCfg()
    {
        return m_pHostCfg;
    }

    void setProcessFN(ProcMsgPtr pfnProcMsg);
    void unsetProcessFN();
    
protected:

    const HostCfgItem* m_pHostCfg;
    ThreadMgr* m_pThreadMgr;
    const char* m_pszDesc;
    char m_szMDLN[MAX_MDLN + 1];
    char m_szSOFTREV[MAX_SOFTREV + 1];
    bool m_bIsConnected;

private:
 
    enum eDMStat
    {
        D_SYNC,
        D_ASYNC,
        D_UNEXP,
        D_UNKNOWN
    };

    HDrv(const HDrv& other);
    HDrv& operator =(const HDrv& other);

    struct MsgProc
    {
       HDrv* pHDrv;
       char* pMsgBuffer;
       unsigned int uiMsgBufferSize;

       MsgProc()
       {
           pHDrv = NULL; 
           pMsgBuffer = NULL;
           uiMsgBufferSize = 0;
       }
    };

    void lockMutex(Mutex* pMutex) throw (FAHErr);
    void unlockMutex(Mutex* pMutex) throw (FAHErr);
 
    virtual bool Dispatch(char* pMsgBuffer, 
        unsigned int uiMsgBufferSize);

    virtual void ErrorNotify(eHSMSERRORS error, 
        unsigned int uiTicket = 0);

    virtual void MsgDeliveryNotify(unsigned int nTicket, 
        char Stream, char Function, const char* msg = NULL);

    virtual void TicketNotify(unsigned int uiTicket, 
        int iSyn);

    virtual void TicketNotifyEx(char* pBuf, unsigned int nBufSize, 
        unsigned int nBytesSend, unsigned int nTicket, int bSynch);

    virtual void MsgProcessError(eGEMERRORS error, 
        char* pBuf);

    virtual bool GetMsgBack(char* ptr_send_data, 
        unsigned int uiBytesSend);
    
    void logSECSMsg(const ASMsg::HDR& hdr, 
        bool bIsReceived);
    
    void logSECSError(const ASMsg::HDR& hdr, 
        const char* pszDescription = NULL);

    void logError(const std::string& sErrorMsg);

    void logDiag(const std::string& sDiagMsg);

    eDMStat dispSync(const CSECSMsg& msg);
    
    bool processMsg(const CSECSMsg& msg);

    static int processMsgThread(void* pvParam, 
        Event* pEvent = NULL);

    void returnBuffer(unsigned int uiTicket);

    void returnBuffer(char* pMsgBuffer, 
        unsigned int uiMsgBufferSize);

    void terminateWaitingSend(unsigned int uiTicket);
    void terminateAllWaitingSends();
    
    eSMStat isSendAllowed(const ASMsg::HDR& hdr);
    
    /*
    void processS1F13(CDataItem* pMsgRecv, 
        CDataItem* pMsgSend);

    void processS1F14(CDataItem* pMsgRecv);
    */

    void processS9(CDataItem* pMsgRecv);

    eSMStat getSendMsgBuffer(char*& pMsgBuffer, 
        unsigned int& uiMsgBufferSize, 
        unsigned int uiNeededSize = 0);

    eSMStat sendMsgAndWait(CSECSMsg& secsMsgSend, 
        CSECSMsg*& psecsMsgRecv, bool& bIsSent,
        unsigned int& uiTicket);

    eSMStat waitSecondaryMsg(CSECSMsg*& psecsMsgRecv, 
        unsigned int& uiTicket);

    eSMStat fillSecondaryMsg(CSECSMsg*& psecsMsgRecv, 
        ASMsg& msgRecv);

    static int waitPrimaryThread(void* pvParam, 
        Event* pEvent = NULL);

    CHSMSDevice* m_pHSMS;
    Mutex* m_pMutTicket;
    MapTicket m_mapTicket;
    bool m_bQuit;
    unsigned char m_uCommAck;
    
    RepStat m_rep;

    Mutex* m_pMutSenderLocker;
    Mutex* m_pMutReceiverLocker;

    bool m_bWaitCalled;
    ASMsg::HDR m_hdrWait;

    Event* m_pEvtWaitFinish;
    Mutex* m_pMutWait;

    ASMsg m_WaitMsg;

    ProcMsgPtr m_pfnProcMsg;

    bool m_bLinkDisabled;
};

}; //namespace fah
#endif // #ifndef HostAPI_h_included

