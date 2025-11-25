//*****************************************************************************
//
//  Revision Information:
//
//  ---------------------------------------------------------------------------
//
//  $Revision:      2 $
//  $Date:          25.12.04 12:20 $
//  $Author:        Victor Dallakyan $
//  $Reason:        The functions
//                      CTXTMsgInfo* CreateTXTMsgInfo(char* pTXTMsg);
//                      void        deleteCTXTMsgInfo(CTXTMsgInfo* pCTXTMsgInfo);
//                  are added.$
//  ---------------------------------------------------------------------------
//
//  $Revision:      1 $
//  $Date:          16.02.04 17:17 $
//  $Author:        Victor Dallakyan $
//  $Reason:        Initial Submission $
//
//*****************************************************************************
//
//  $Workfile:      GemHost.h $
//
//-----------------------------------------------------------------------------
//
//  Copyright(c) Credence Systems Armenia, 2004
//
//  Version:        0.0.0.1
//
//  Date:           16/02/04
//
//  Author:         Victor Dallakyan
//
//  Description:    Interface for the CGemHost class.
//
//-----------------------------------------------------------------------------

#if !defined(AFX_GEMHOST_H__83050333_1E3B_4564_8D20_D961D579BB2D__INCLUDED_)
#define AFX_GEMHOST_H__83050333_1E3B_4564_8D20_D961D579BB2D__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

//#pragma warning(disable:4786)

#include "hsmsdevice.h"

#include "threads.h"
#include "secsapi.h"

#include <list>

typedef std::list<unsigned int> TICKET_LIST;
typedef std::list<CAThread*>	LIST_THREAD;

// equipment network information
struct equip_info
{
    std::string             m_IP;
    int             m_Port;
    std::string             m_Description;
    bool            m_bLinkState;
};

namespace GemHostError
{
    class hsmsdriver_error{};
};

class CGemHost : public CDrvMgr  
{
public:
/**
*  Enumeration, which used to indicate message direction type.
*/
    enum Msg_Direction { /*Input = 0,*/ Primary_in = 0, Secondary_in, 
                         /*Output,  */  Primary_out,    Secondary_out };

/**
* Enumeration to represent the text type.
*/
	enum Text_Type { /*text_in = 0,  */ text_in_p = 0,  text_in_s, 
                     /*text_out, */     text_out_p,     text_out_s,
                     text_diagnos };

private:
    CHSMSDevice*        m_pDrv;
    static unsigned int m_Count;
    static CAEvent*		m_TerminateEvent;
    SECS_LENGTH         m_MsgBufferLen;
    unsigned int        m_ID;               //Order Number
    
    unsigned int        m_DeviceID;         //Device ID

    TICKET_LIST         m_Tickets;
    CAMutex				mutTicket;

    LIST_THREAD         m_ThreadsList;
    CAMutex				m_mThreadProtect;

    equip_info          m_EquipInfo;
    CAMutex				m_InfoProtect;

    std::string                 m_strRTConfigPath;  // runtime path

// . . . . .

public:
/**
* CGemHost object constructor.
*
* @param pszRTConfigPath The runtime path.
*
* @param idp data structure necessary for construction CHSMSDevice class.
*/
    CGemHost(const char* pszRTConfigPath, CHSMSDevice::INIT_DATA_PARAMS idp);

/**
* CGemHost object destructor.
*/
    virtual ~CGemHost();

/**
* HSMS driver callback function.
*
* @param pBuf A pointer to the received SECS message buffer..
*
* @param nBufferSize The value of the received SECS message buffer size.
*
* @return true if received SECS message is passed to processing operation.
* Otherwise returned value is false.
*/
    bool        Dispatch(char* pBuf, unsigned int nBufferSize);

/**
* HSMS driver callback function
*
* @param pBuf A pointer to the received SECS message buffer.
*
* @return true if received SECS message is passed to processing operation.
* Otherwise returned value is false.
*/
    bool        Dispatch(char* pBuf);

/**
* Error Notification function
*
* @param error 	HSMS occurred error
*
* @param nTicket SECS message ticket
*/
    void        ErrorNotify(eHSMSERRORS error, UINT nTicket = 0);

/**
* Get message back.
*
* @param ptr_send_data A pointer to the sending data.
*
* @param nBytesSend number of bytes of the sending message.
*
* @return true.
*/
    bool        GetMsgBack(char* ptr_send_data, UINT nBytesSend);

/**
* Message delivery notification
*
* @param nTicket a ticket of message.
*
* @param Stream A message Stream number.
*
* @param Function A message Function number.
*
* @param msg A pointer to the message buffer.
*/
    void        MsgDeliveryNotify(unsigned int nTicket, char Stream,
		                          char Function, const char* msg = NULL);

/**
* Send Primary SML Message
*
* @param pSML A pointer to the SML message buffer.
*
* @param nTicket A pointer to buffer of the message ticket value.
*
* @return true if SML message has been sent successfully.
* Otherwise returned value is false.
*/
    bool        SendSMLMsg(char* pSML, unsigned int* nTicket = NULL);
    
    bool        SendResponseSMLMsg(char* pSML, CSECSMsg& secsMsg);
    bool        SendMsg(CSECSMsg* psecsMsg, unsigned int* pTicket = NULL);
    void        PostSendMsg(CSECSMsg& secsMsg);
    void        MsgProcessError(eGEMERRORS error, char* pBuf);
    
    void        TicketNotify(unsigned int nTicket, int bSynch);

    unsigned int GetDeviceID(void);
    equip_info* GetEquipInfo();

private:
    bool        AddToLog(const char* pchMsg, COLORREF dwColour);
    bool        EraseTicket(unsigned int nTicket);

private:
    CAThread*   BeginThread(PTHREAD_START pThreadFunction, void* pThreadParam);

    static unsigned long    ProcessMsgThread(void* pvParam);

    bool        ProcessSECSMsg(CSECSMsg& secsMsg);
    bool        ProcessSMLError(char* pSML, SECSError::SML_error& E);
    bool        ProcessSECSError(SECSError::SECS_error& E);
    
private:
    bool        AddTextToLog(const CTXTMsgInfo* pCTXTMsgInfo, //const char* pchMsg,
                        COLORREF dwColour = COLOR_DEFAULT);
    void        AddSMLToLog(CSMLMsgInfo* pCSMLMsgInfo,
                        COLORREF crColour = COLOR_DEFAULT);

    CSMLMsgInfo* CreateSMLMsgInfo(CSECSMsg* pSECSMsg,
                      Msg_Direction msg_direction,
                      bool bIsSeccessfully);
    CTXTMsgInfo* CreateTXTMsgInfo(char* pTXTMsg, 
                        Text_Type text_type,
                        bool bIsSuccess);
public:
    void        deleteCSMLMsgInfo(CSMLMsgInfo* pCSMLMsgInfo);

    void        deleteCTXTMsgInfo(CTXTMsgInfo* pCTXTMsgInfo);
};

/** 
* structure, which contains pointer to a character buffer, 
* pointer to CGemHost object and size of the buffer.
*/
struct GemHostPM
{
    char*           pBuf;
    CGemHost*       pGem;
    unsigned int    nBufSize;
};


#endif // !defined(AFX_GEMHOST_H__83050333_1E3B_4564_8D20_D961D579BB2D__INCLUDED_)
