#ifndef HDrvMsg_h_included
#define HDrvMsg_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       HDrvMsg.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        14/12/2004 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    HDrv derived class, which defines SECS messages 
//                  processing.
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

#include "HostAPI.h"

namespace fah
{

class HDrvMsg : public HDrv  
{
public:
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
    HDrvMsg(const HostCfgItem* pHostCfg, const RepStat& rep) 
        throw (FAHErr);
    
    /**
    * Destructor.
    */
    virtual ~HDrvMsg();

protected:

    /**
    * A notification function, called when S6F11 or S6F13 Event report
    * message is received by HSMS Host Driver. 
    *
    * @param    bIsAnnotated true if S6F13 message is received, otherwise
    *           S6F11 message is received.
    *           
    * @param    EventID a SECS_U4, which represents the reported 
    *           Collection Event ID.
    *
    * @param    DataID a SECS_U4, which represents the reported 
    *           Collection Event DataID.
    *
    * @param    rpt reference to CDataItem object, which represents a defined, 
    *           linked, and enabled group of reports to the host upon the
    *           occurrence of an event at equipment.
    *
    * @return   0 if Event report is accepted, >=1 if it is not accepted.
    *           Note, that reserved by SECSII standard error values are 1-63.
    *
    * @throws   FAHErr exception. 
    *           The detailed error description can be retrieved by
    *           using FAHErr::what() member function.
    *           
    *           SECS_error exception if an error occurs while reading
    *           rpt value.
    */
    virtual SECS_B onEventReport(bool bIsAnnotated, SECS_U4 EventID, 
        SECS_U4 DataID, CDataItem& rpt) 
        throw (FAHErr, SECSError::SECS_error) = 0;

    /**
    * A notification function, called when S5F1 Alarm report
    * message is received by HSMS Host Driver. 
    *
    * @param    bIsSet true if alarm is set, otherwise
    *           alarm is cleared.
    *           
    * @param    alcd a SECS_ALCD, which represents the alarm code byte.
    *           bit 8 = 1 means alarm set
    *           bit 8 = 0 means alarm cleared
    *           bit 7-1 is alarm category
    *           0 = Not used
    *           1 = Personal safety
    *           2 = Equipment safety
    *           3 = Parameter control warning
    *           4 = Parameter control error
    *           5 = Irrecoverable error
    *           6 = Equipment status warning
    *           7 = Attention flags
    *           8 = Data integrity
    *           >8 = Other categories
    *           9-63 Reserved
    *
    * @param    alid a SECS_ALID, which represents the reported 
    *           Alarm ID.
    *
    * @param    altx reference to std::string, which represents alarm text. 
    *
    * @return   0 if Alarm report is accepted, >0 if it is not accepted.
    *           Note, that reserved by SECSII standard error values are 1-63.
    *
    * @throws   FAHErr exception. 
    *           The detailed error description can be retrieved by
    *           using FAHErr::what() member function.
    */
    virtual SECS_B onAlarmReport(bool bIsSet, SECS_ALCD alcd, 
        SECS_ALID alid, const std::string& altx) 
        throw (FAHErr) = 0;

    /**
    * A notification function, called when a S9 stream 
    * message is received by HSMS Host Driver. 
    *
    * @param    err an enumerator of S9ErrType, which represents
    *           the type of S9 error message.
    *
    * @throws   FAHErr exception. 
    *           The detailed error description can be retrieved by
    *           using FAHErr::what() member function.
    */
    virtual void onS9Error(S9ErrType err) 
        throw (FAHErr) = 0;

    /**
    * A notification function, called when S10F1 Terminal text
    * message is received by HSMS Host Driver. 
    *
    * @param    TerminalID a SECS_B, which represents the terminal number.
    *           
    * @param    sTerminalMsg a reference to std::string, which represents 
    *           the received terminal text.
    *
    * @return   0 if message is accepted, 1 - message will not be displayed,
    *           2 - terminal not available.
    *           Note, that reserved by SECSII standard error values are 3-63.
    *
    * @throws   FAHErr exception. 
    *           The detailed error description can be retrieved by
    *           using FAHErr::what() member function.
    */
    virtual SECS_B onTerminalText(SECS_B TerminalID, 
        const std::string& sTerminalMsg) 
        throw (FAHErr) = 0;
    
    /**
    * A notification function, called when S7F3 Process Program Send
    * message is received by HSMS Host Driver. 
    *
    * @param    sPPID a reference to std::string, which represents 
    *           the received Process Program ID.
    *           
    * @param    pPPBody pointer to memory buffer, which contains
    *           the received Process Program body.
    *
    * @param    uiPPBodySize an unsigned integer, which represents
    *           the received Process Program body size.
    *
    * @return   0 = Accepted, 
    *           1 = Permission not granted, 
    *           2 = Length error,
    *           3 = Matrix overflow, 
    *           4 = PPID not found, 
    *           5 = Mode unsupported,
    *           6 = Command will be performed with completion 
    *               signaled later.
    *           >6 = Other error.
    *           Note, that reserved by SECSII standard error values 
    *           are 7-63.
    *
    * @throws   FAHErr exception. 
    *           The detailed error description can be retrieved by
    *           using FAHErr::what() member function.
    */
    virtual SECS_B onPPSend(const std::string& sPPID, 
        const SECS_B* pPPBody, unsigned int uiPPBodySize) 
        throw (FAHErr) = 0;

    /**
    * A notification function, called when S7F5 Process Program Request
    * message is received by HSMS Host Driver. 
    *
    * @param    sPPID a reference to std::string, which represents 
    *           the received Process Program ID.
    *
    * @param    pPPBody pointer to memory buffer, which contains
    *           the Process Program body to be sent.
    *
    * @param    uiPPBodySize an unsigned integer, which represents
    *           the Process Program body size.
    *           
    * @throws   FAHErr exception. 
    *           The detailed error description can be retrieved by
    *           using FAHErr::what() member function.
    */
    virtual void onPPRequest(const std::string& sPPID, 
        SECS_B* pPPBody, unsigned int uiPPBodySize) 
        throw (FAHErr) = 0;

    /**
    * Gets the process program body size.
    *
    * @param    sPPID a reference to std::string, which represents 
    *           the received Process Program ID.
    *
    * @param    the size of given process program body.
    *
    *           
    * @throws   FAHErr exception. 
    *           The detailed error description can be retrieved by
    *           using FAHErr::what() member function.
    */
    virtual unsigned int getPPBodySize(const std::string& sPPID) 
        throw (FAHErr) = 0;

    virtual SECS_B onDSSend(const char* pszDSName)  throw (FAHErr) = 0;

    virtual SECS_B onDSOpen(SECS_U4 uiHandle, const char* pszDSName,
        SECS_U4 uiCkPnt) throw (FAHErr) = 0;

    virtual SECS_B onDSRead(SECS_U4 uiHandle, SECS_U4 uiReadLn,
        SECS_U4& uiCkPnt, SECS_B* pBuf, SECS_U4& uiBufLen) throw (FAHErr) = 0;

    virtual SECS_B onDSClose(SECS_U4 uiHandle) throw (FAHErr) = 0;
    
    virtual onDSReset() throw (FAHErr) = 0;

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
    virtual bool onSECSMsg(ASMsg& msgRecv, ASMsg& msgSend) 
        throw (FAHErr);

    /**
    * Process S1F1 message from equipment.
    *
    * @param    pRecv pointer to CDataItem object, which represents
    *           the received message data.
    *
    * @param    pSend pointer to CDataItem object, which represents
    *           the reply message data (if requested).
    *
    * @param    bReply true if reply is requested, false otherwise
    *
    * @throws   FAHErr exception. 
    *           The detailed error description can be retrieved by
    *           using FAHErr::what() member function.
    *           
    *           SECSError::SECS_error exception if an error occurs 
    *           while reading/writing of CDataItem elements.
    */
    virtual void processS1F1 (CDataItem* pRecv, CDataItem* pSend,
        bool bReply) throw (FAHErr, SECSError::SECS_error);
    
    /**
    * Process S1F13 message from equipment.
    *
    * @param    pRecv pointer to CDataItem object, which represents
    *           the received message data.
    *
    * @param    pSend pointer to CDataItem object, which represents
    *           the reply message data (if requested).
    *
    * @param    bReply true if reply is requested, false otherwise
    *
    * @throws   FAHErr exception. 
    *           The detailed error description can be retrieved by
    *           using FAHErr::what() member function.
    *           
    *           SECSError::SECS_error exception if an error occurs 
    *           while reading/writing of CDataItem elements.
    */
    virtual void processS1F13 (CDataItem* pRecv, CDataItem* pSend,
        bool bReply) throw (FAHErr, SECSError::SECS_error);
    
    /**
    * Process S2F17 message from equipment.
    *
    * @param    pRecv pointer to CDataItem object, which represents
    *           the received message data.
    *
    * @param    pSend pointer to CDataItem object, which represents
    *           the reply message data (if requested).
    *
    * @param    bReply true if reply is requested, false otherwise
    *
    * @throws   FAHErr exception. 
    *           The detailed error description can be retrieved by
    *           using FAHErr::what() member function.
    *           
    *           SECSError::SECS_error exception if an error occurs 
    *           while reading/writing of CDataItem elements.
    */
    virtual void processS2F17(CDataItem* pRecv, CDataItem* pSend,
        bool bReply) throw (FAHErr, SECSError::SECS_error);

    /**
    * Process S5F1 message from equipment.
    *
    * @param    pRecv pointer to CDataItem object, which represents
    *           the received message data.
    *
    * @param    pSend pointer to CDataItem object, which represents
    *           the reply message data (if requested).
    *
    * @param    bReply true if reply is requested, false otherwise
    *
    * @throws   FAHErr exception. 
    *           The detailed error description can be retrieved by
    *           using FAHErr::what() member function.
    *           
    *           SECSError::SECS_error exception if an error occurs 
    *           while reading/writing of CDataItem elements.
    */
    virtual void processS5F1(CDataItem* pRecv, CDataItem* pSend,
        bool bReply) throw (FAHErr, SECSError::SECS_error);

    /**
    * Process S6F1 message from equipment.
    *
    * @param    pRecv pointer to CDataItem object, which represents
    *           the received message data.
    *
    * @param    pSend pointer to CDataItem object, which represents
    *           the reply message data (if requested).
    *
    * @param    bReply true if reply is requested, false otherwise
    *
    * @throws   FAHErr exception. 
    *           The detailed error description can be retrieved by
    *           using FAHErr::what() member function.
    *           
    *           SECSError::SECS_error exception if an error occurs 
    *           while reading/writing of CDataItem elements.
    */
    virtual void processS6F1(CDataItem* pRecv, CDataItem* pSend,
        bool bReply) throw (FAHErr, SECSError::SECS_error);

    /**
    * Process S6F11 message from equipment.
    *
    * @param    pRecv pointer to CDataItem object, which represents
    *           the received message data.
    *
    * @param    pSend pointer to CDataItem object, which represents
    *           the reply message data (if requested).
    *
    * @param    bReply true if reply is requested, false otherwise
    *
    * @throws   FAHErr exception. 
    *           The detailed error description can be retrieved by
    *           using FAHErr::what() member function.
    *           
    *           SECSError::SECS_error exception if an error occurs 
    *           while reading/writing of CDataItem elements.
    */
    virtual void processS6F11(CDataItem* pRecv, CDataItem* pSend,
        bool bReply) throw (FAHErr, SECSError::SECS_error);

    /**
    * Process S6F13 message from equipment.
    *
    * @param    pRecv pointer to CDataItem object, which represents
    *           the received message data.
    *
    * @param    pSend pointer to CDataItem object, which represents
    *           the reply message data (if requested).
    *
    * @param    bReply true if reply is requested, false otherwise
    *
    * @throws   FAHErr exception. 
    *           The detailed error description can be retrieved by
    *           using FAHErr::what() member function.
    *           
    *           SECSError::SECS_error exception if an error occurs 
    *           while reading/writing of CDataItem elements.
    */
    virtual void processS6F13(CDataItem* pRecv, CDataItem* pSend,
        bool bReply) throw (FAHErr, SECSError::SECS_error);

    /**
    * Process S7F3 message from equipment.
    *
    * @param    pRecv pointer to CDataItem object, which represents
    *           the received message data.
    *
    * @param    pSend pointer to CDataItem object, which represents
    *           the reply message data (if requested).
    *
    * @param    bReply true if reply is requested, false otherwise
    *
    * @throws   FAHErr exception. 
    *           The detailed error description can be retrieved by
    *           using FAHErr::what() member function.
    *           
    *           SECSError::SECS_error exception if an error occurs 
    *           while reading/writing of CDataItem elements.
    */
    virtual void processS7F3(CDataItem* pRecv, CDataItem* pSend,
        bool bReply) throw (FAHErr, SECSError::SECS_error);

    /**
    * Process S7F5 message from equipment.
    *
    * @param    pRecv pointer to CDataItem object, which represents
    *           the received message data.
    *
    * @param    pSend pointer to CDataItem object, which represents
    *           the reply message data (if requested).
    *
    * @param    bReply true if reply is requested, false otherwise
    *
    * @throws   FAHErr exception. 
    *           The detailed error description can be retrieved by
    *           using FAHErr::what() member function.
    *           
    *           SECSError::SECS_error exception if an error occurs 
    *           while reading/writing of CDataItem elements.
    */
    virtual void processS7F5(CDataItem* pRecv, CDataItem* pSend,
        bool bReply) throw (FAHErr, SECSError::SECS_error);

    /**
    * Process S9F1 message from equipment.
    *
    * @param    pRecv pointer to CDataItem object, which represents
    *           the received message data.
    *
    * @param    pSend pointer to CDataItem object, which represents
    *           the reply message data (if requested).
    *
    * @param    bReply true if reply is requested, false otherwise
    *
    * @throws   FAHErr exception. 
    *           The detailed error description can be retrieved by
    *           using FAHErr::what() member function.
    *           
    *           SECSError::SECS_error exception if an error occurs 
    *           while reading/writing of CDataItem elements.
    */
    virtual void processS9F1(CDataItem* pRecv, CDataItem* pSend,
        bool bReply) throw (FAHErr, SECSError::SECS_error);

    /**
    * Process S9F3 message from equipment.
    *
    * @param    pRecv pointer to CDataItem object, which represents
    *           the received message data.
    *
    * @param    pSend pointer to CDataItem object, which represents
    *           the reply message data (if requested).
    *
    * @param    bReply true if reply is requested, false otherwise
    *
    * @throws   FAHErr exception. 
    *           The detailed error description can be retrieved by
    *           using FAHErr::what() member function.
    *           
    *           SECSError::SECS_error exception if an error occurs 
    *           while reading/writing of CDataItem elements.
    */
    virtual void processS9F3(CDataItem* pRecv, CDataItem* pSend,
        bool bReply) throw (FAHErr, SECSError::SECS_error);

    /**
    * Process S9F5 message from equipment.
    *
    * @param    pRecv pointer to CDataItem object, which represents
    *           the received message data.
    *
    * @param    pSend pointer to CDataItem object, which represents
    *           the reply message data (if requested).
    *
    * @param    bReply true if reply is requested, false otherwise
    *
    * @throws   FAHErr exception. 
    *           The detailed error description can be retrieved by
    *           using FAHErr::what() member function.
    *           
    *           SECSError::SECS_error exception if an error occurs 
    *           while reading/writing of CDataItem elements.
    */
    virtual void processS9F5(CDataItem* pRecv, CDataItem* pSend,
        bool bReply) throw (FAHErr, SECSError::SECS_error);

    /**
    * Process S9F7 message from equipment.
    *
    * @param    pRecv pointer to CDataItem object, which represents
    *           the received message data.
    *
    * @param    pSend pointer to CDataItem object, which represents
    *           the reply message data (if requested).
    *
    * @param    bReply true if reply is requested, false otherwise
    *
    * @throws   FAHErr exception. 
    *           The detailed error description can be retrieved by
    *           using FAHErr::what() member function.
    *           
    *           SECSError::SECS_error exception if an error occurs 
    *           while reading/writing of CDataItem elements.
    */
    virtual void processS9F7(CDataItem* pRecv, CDataItem* pSend,
        bool bReply) throw (FAHErr, SECSError::SECS_error);

    /**
    * Process S9F9 message from equipment.
    *
    * @param    pRecv pointer to CDataItem object, which represents
    *           the received message data.
    *
    * @param    pSend pointer to CDataItem object, which represents
    *           the reply message data (if requested).
    *
    * @param    bReply true if reply is requested, false otherwise
    *
    * @throws   FAHErr exception. 
    *           The detailed error description can be retrieved by
    *           using FAHErr::what() member function.
    *           
    *           SECSError::SECS_error exception if an error occurs 
    *           while reading/writing of CDataItem elements.
    */
    virtual void processS9F9(CDataItem* pRecv, CDataItem* pSend,
        bool bReply) throw (FAHErr, SECSError::SECS_error);

    /**
    * Process S9F11 message from equipment.
    *
    * @param    pRecv pointer to CDataItem object, which represents
    *           the received message data.
    *
    * @param    pSend pointer to CDataItem object, which represents
    *           the reply message data (if requested).
    *
    * @param    bReply true if reply is requested, false otherwise
    *
    * @throws   FAHErr exception. 
    *           The detailed error description can be retrieved by
    *           using FAHErr::what() member function.
    *           
    *           SECSError::SECS_error exception if an error occurs 
    *           while reading/writing of CDataItem elements.
    */
    virtual void processS9F11(CDataItem* pRecv, CDataItem* pSend,
        bool bReply) throw (FAHErr, SECSError::SECS_error);

    /**
    * Process S9F13 message from equipment.
    *
    * @param    pRecv pointer to CDataItem object, which represents
    *           the received message data.
    *
    * @param    pSend pointer to CDataItem object, which represents
    *           the reply message data (if requested).
    *
    * @param    bReply true if reply is requested, false otherwise
    *
    * @throws   FAHErr exception. 
    *           The detailed error description can be retrieved by
    *           using FAHErr::what() member function.
    *           
    *           SECSError::SECS_error exception if an error occurs 
    *           while reading/writing of CDataItem elements.
    */
    virtual void processS9F13(CDataItem* pRecv, CDataItem* pSend,
        bool bReply) throw (FAHErr, SECSError::SECS_error);

    /**
    * Process S10F1 message from equipment.
    *
    * @param    pRecv pointer to CDataItem object, which represents
    *           the received message data.
    *
    * @param    pSend pointer to CDataItem object, which represents
    *           the reply message data (if requested).
    *
    * @param    bReply true if reply is requested, false otherwise
    *
    * @throws   FAHErr exception. 
    *           The detailed error description can be retrieved by
    *           using FAHErr::what() member function.
    *           
    *           SECSError::SECS_error exception if an error occurs 
    *           while reading/writing of CDataItem elements.
    */
    virtual void processS10F1(CDataItem* pRecv, CDataItem* pSend,
        bool bReply) throw (FAHErr, SECSError::SECS_error);


    virtual void processS13F1(CDataItem* pRecv, CDataItem* pSend,
        bool bReply) throw (FAHErr, SECSError::SECS_error);

    virtual void processS13F3(CDataItem* pRecv, CDataItem* pSend,
        bool bReply) throw (FAHErr, SECSError::SECS_error);

    virtual void processS13F5(CDataItem* pRecv, CDataItem* pSend,
        bool bReply) throw (FAHErr, SECSError::SECS_error);

    virtual void processS13F7(CDataItem* pRecv, CDataItem* pSend,
        bool bReply) throw (FAHErr, SECSError::SECS_error);

    virtual void processS13F9(CDataItem* pRecv, CDataItem* pSend,
        bool bReply) throw (FAHErr, SECSError::SECS_error);
};

};

#endif // #ifndef HDrvMsg_h_included
