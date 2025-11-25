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
//  Created:        18/2/2006 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    HSMS host API, version 2.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           18/2/2006
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "fahapi2.h"
#include "HostCfg.h"
#include "HostCfgItem.h"
#include "drvmgr.h"
#include "MemPool.h"
#include <iostream>

class CHSMSDevice;

namespace cgem
{

enum eSMsgErr
{
    SMSG_OK             = 0,    /** Status OK*/
    SMSG_NO_CONN        = 1,    /** No connection*/
    SMSG_NO_BUFF        = 2,    /** No buffers available*/
    SMSG_WRONG_TICKET   = 3,    /** Wrong ticket*/
    SMSG_WRONG_BUFFER   = 4,    /** Wrong buffer*/
    SMSG_POLLING        = 5,    /** Polling*/
    SMSG_WAIT_PROCESS   = 6,    /** Wait for processing*/
    SMSG_T3             = 7,    /** T3 timeout occurred*/
    SMSG_ABORTED        = 8,    /** Aborted F0 or S9 received*/
    SMSG_SOCK_ERR       = 9,    /** Socket common error*/
    SMSG_ERR            = 10    /** Status ERROR*/

};

static const char* getSMsgDesc(eSMsgErr stat)
{
    const char* pszRet = NULL;
    switch(stat)
    {
        case SMSG_OK:
            pszRet = "Status OK";
            break;
        
        case SMSG_NO_CONN:
            pszRet = "No connection";
            break;

        case SMSG_NO_BUFF:
            pszRet = "No buffers available";
            break;

        case SMSG_WRONG_TICKET:
            pszRet = "Wrong ticket";
            break;

        case SMSG_WRONG_BUFFER:
            pszRet = "Wrong buffer";
            break;

        case SMSG_POLLING:
            pszRet = "Polling";
            break;

        case SMSG_WAIT_PROCESS:
            pszRet = "Wait for processing";
            break;

        case SMSG_T3:
            pszRet = "T3 timeout";
            break;

        case SMSG_ABORTED:
            pszRet = "Aborted or S9 received";
            break;

        case SMSG_SOCK_ERR:
            pszRet = "Socket common error";
            break;

        default:
            pszRet = "Unknown error";
            break;
    }
    return pszRet;
}

struct FAHAPI2_API SMsg
{
    /**
    * Constructor.
    */
    SMsg()
        : m_S(0)
        , m_F(0)
        , m_W(0)
        , m_T(0)
        , m_pBuf(NULL)
        , m_BufSize(0)
        , m_err(SMSG_OK)
    {
    };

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
    *
    * @param    pBuf pointer to the buffer, which contains the SECS II
    *           message data.
    *
    * @param    uiBufSize the size of buffer, which contains the SECS II
    *           message data.
    */
    SMsg(unsigned int S, 
         unsigned int F,
         unsigned int W,
         unsigned int T,
         unsigned char*  pBuf,
         unsigned int uiBufSize)
        : m_S(S)
        , m_F(F)
        , m_W(W)
        , m_T(T)
        , m_pBuf(pBuf)
        , m_BufSize(uiBufSize)
        , m_err(SMSG_OK)
    {
    };

    /**
    * SECS II message stream number..
    */
    unsigned int m_S;

    /**
    * SECS II message function number.
    */
    unsigned int m_F;
    
    /**
    * SECS II message reply flag (for primary messages only).
    */
    unsigned int m_W;

    /**
    * SECS II message ticket number.
    */
    unsigned int m_T;

    /**
    * Pointer to the SECS II message data buffer.
    */
    unsigned char* m_pBuf;

    /**
    * SECS II message data buffer size.
    */
    unsigned int m_BufSize;

    /**
    * eSMsgErr status code.
    */
    eSMsgErr m_err;
};

class Tracer 
{
public:
    Tracer(amcl::mt::MutexRec& mutTrace, const std::string& sMsg)
        : m_mutTrace(mutTrace)
        , m_sMsg(sMsg)
    {
        amcl::mt::MutexRecLock lock(m_mutTrace);
        std::cout << "++++++++++Enter " << m_sMsg << "\n";
    }

    ~Tracer() throw()
    {
        amcl::mt::MutexRecLock lock(m_mutTrace);
        std::cout << "----------Leave "  << m_sMsg << "\n";
    }
private:
    amcl::mt::MutexRec& m_mutTrace;
    std::string m_sMsg;
};

/**
* HSMS Host device driver class. In order to process SECS II messages and
* receive notifications, a particular implementation should derive
* from this class.
*/
class FAHAPI2_API HDrv : public CDrvMgr
{
public:
 
    /**
    * Constructor.
    */
    HDrv();

    /**
    * Destructor.
    */
    virtual ~HDrv(void);
    
    /**
    * Initializes the HSMS host driver.
    *
    * @param    hostCfg reference to HostCfgItem, which contains
    *           HSMS host driver configuration parameters.
    *
    * @throws   CGEMErr exception. 
    *           The detailed error description can be retrieved by
    *           using CGEMErr::what() member function.
    */
    void init(const HostCfgItem& hostCfg) throw (CGEMErr);

    /**
    * Terminates the HSMS host driver.
    */
    void done();
    
    /**
    * Disables the link to equipment.
    */
    bool disableLink();

    /**
    * Enables the link to equipment.
    */
    bool enableLink();

    /**
    * Sends a SECS II message to the equipment. When sending a primary
    * SECS II message a particular application should use the returned
    * ticket in order to wait for reply by using pollSecondary() function 
    * and then if pollSecondary() indicates that a reply (secondary) 
    * message is received the application should use dropPrimarySent() 
    * function to release the used ticket. When sending a secondary 
    * SECS II message, the ticket will be released automatically.
    *
    * @param    sMsg reference to SMsg object, which represents the SECS II
    *           message to be sent.     
    *
    * @param    uiTicket reference to unsigned int, which represents 
    *           the ticket of sent message.
    *           
    * @return   eSMsgErr status code.
    *
    * @throws   CGEMErr exception. 
    *           The detailed error description can be retrieved by
    *           using CGEMErr::what() member function.
    */
    eSMsgErr sendSECSMsg(const SMsg& sMsg, 
        unsigned int& uiTicket) throw (CGEMErr);
    
    /**
    * Polls the HSMS driver queue to determine whether a reply(secondary)
    * SECS II message is arrived. See sendSECSMsg() message description
    * for more details.
    *
    * @param    uiTicket an unsigned int, which represents 
    *           the ticket of primary message which reply is required.
    *
    * @param    sMsg reference to SMsg object, which represents the 
    *           received SECS II message.     
    *           
    * @return   eSMsgErr status code.
    *
    * @throws   CGEMErr exception. 
    *           The detailed error description can be retrieved by
    *           using CGEMErr::what() member function.
    */
    eSMsgErr pollSecondary(unsigned int uiTicket, 
        SMsg& sMsg) throw (CGEMErr); 

    /**
    * Releases a ticket of primary SECS II message, that has been 
    * sent. See sendSECSMsg() message description for more details.
    *
    * @param    uiTicket an unsigned int, which represents 
    *           the ticket of primary message that has been sent.
    *
    * @return   eSMsgErr status code.
    *
    * @throws   CGEMErr exception. 
    *           The detailed error description can be retrieved by
    *           using CGEMErr::what() member function.
    */
    eSMsgErr dropPrimarySent(unsigned int uiTicket) throw (CGEMErr); 
    
    /**
    * Releases a ticket of primary SECS II message, that has been 
    * received. See waitPrimary() message description for more details.
    *
    * @param    uiTicket an unsigned int, which represents 
    *           the ticket of primary message that has been received.
    *
    * @return   eSMsgErr status code.
    *
    * @throws   CGEMErr exception. 
    *           The detailed error description can be retrieved by
    *           using CGEMErr::what() member function.
    */
    eSMsgErr dropPrimaryRecv(unsigned int uiTicket) throw (CGEMErr); 
    
    /**
    * Waits until primary SECS II message(s) are received. A particular
    * application should create a thread which will receive all primary
    * messages and process them. After the message is successfully processed
    * the application should use dropPrimaryRecv() function to release the 
    * used ticket.
    *
    * @param    lstMsg a list of received primary SECS II messages.
    *
    * @return   eSMsgErr status code.
    *
    * @throws   CGEMErr exception. 
    *           The detailed error description can be retrieved by
    *           using CGEMErr::what() member function.
    */
    eSMsgErr waitPrimary(std::list<SMsg*>& lstMsg);

    virtual void onInfo(const char* pszFrom, const char* pszMsg)
    {
        amcl::mt::MutexRecLock lock(m_mutTrace);
        std::cout << pszFrom << ":" << pszMsg << "\n";
    }
    virtual void onError(const char* pszFrom, const char* pszMsg)
    {
        amcl::mt::MutexRecLock lock(m_mutTrace);
        std::cerr << pszFrom << ":" << pszMsg << "\n";
    }

private:
     
    struct HSMSBuf
    {
         char*          m_pBuf;
         unsigned int   m_uiBufSize;
    };
    typedef std::map<unsigned int, SMsg*> MapTicketSMsg;
    typedef std::map<unsigned int, HSMSBuf*> MapHSMSBuf;

    HDrv(const HDrv& other);
    HDrv& operator =(const HDrv& other);

    void cleanup();

    void checkInit() throw (CGEMErr);
 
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

    bool isSendAllowed(const SMsg& sMsg);

    bool getMsgBuffer(char*& pBuf, unsigned int& uiBufSize, 
        unsigned int uiNeededSize);

    bool returnMsgBuffer(char*& pBuf, unsigned int uiBufSize);

    bool returnMsgBuffer(unsigned int uiTicket);

    eSMsgErr dropPrimary(unsigned int uiTicket) throw (CGEMErr); 

    void fillSMsg(SMsg* pSMsg, const CSECSMsg& msg);

    amcl::mt::MutexRec m_mutTrace;
    amcl::mt::MutexRec m_mutInit;
    
    bool m_bInitialized;
    bool m_bQuit;
    
    CHSMSDevice* m_pHSMS;
    
    MemPoolFixed<SMsg>* m_pPoolSMsgPrm;
    MemPoolFixed<SMsg>* m_pPoolSMsgSec;
    MemPoolFixed<HSMSBuf>* m_pPoolHSMSBuf;

    amcl::mt::MutexRec m_mutTicketPrm;
    std::list<SMsg*> m_lstPrm;

    amcl::mt::MutexRec m_mutTicketSec;
    MapTicketSMsg m_mapTicketSec;

    amcl::mt::MutexRec m_mutHSMSBuf;
    MapHSMSBuf m_mapHSMSBuf;

    amcl::mt::Mutex m_mutDispMsg;
    amcl::mt::Event m_evtDispMsg;
    bool m_bReceived;
    bool m_bLinkDisabled;
};

}; //namespace cgem

#endif // #ifndef HostAPI_h_included

