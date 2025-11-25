//*****************************************************************************
//
//  Revision Information:
//
//  $Revision:      15 $
//  $Date:          30.10.03 19:51 $
//  $Author:        Armen Margaryan $
//
//*****************************************************************************
//
//  $Workfile:      drvmgr.h $
//
//-----------------------------------------------------------------------------
//
//  Copyright(c) Credence Systems Armenia, 2003
//
//  Version:        0.0.0.1
//
//  Date:           05/05/03
//
//  Author:         Armen Margaryan, David Melikyan
//
//  Description:    CDrvMgr class provides a link to HSMS driver.
//                  All implementations, which uses HSMS driver should inherit 
//                  from this class
//
//-----------------------------------------------------------------------------

#ifndef _DRVMGR_H
#define _DRVMGR_H

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CDrvMgr
{
public:
    // enum which defines the possible HSMS occurred errors
    enum eHSMSERRORS{
        SEP,        // SEPARATE REQUEST
        SIC,        // SOCKET IS CLOSED
        SCE,        // SOCKET COMMON ERROR,
        SAE,        // SOCKET ACCEPT ERROR,
        SRE,        // SOCKET READ ERROR,
        SCLE,       // SOCKET CLOSE ERROR,
        BAE,        // BUFFER ALLOCATION ERROR,
        NCE,        // NO CONNECTION ERROR,
        SNS,        // STYPE NOT SUPPORTED
        PNS,        // PTYPE NOT SUPPORTED
        TNO,        // TRANSACTION NOT OPEN
        ENS,        // ENTITY NOT SELECTED
        UNKID,      // UNKNOWN ID
        UNKST,      // UNKNOWN STREAM
        UNKFU,      // UNKNOWN FUNCTION
        REPTO,      // REPLY TIMEOUT
        T7TO        // T7 TIMEOUT
    };

    enum eGEMERRORS
    {
        SYSERROR,       //OPERATING SYSTEM ERROR
        MSGFORMATERROR, //MESSAGE Data Item ERROR
        MSGLENERROR,    //MESSAGE LENGTH ERROR
        MSGUNKNOWNFUNCTION
    };

    virtual ~CDrvMgr() {}

    virtual bool Dispatch(char* pBuf, unsigned int nBufferSize) = 0;

    // This function is an interface, which should be called from HSMS driver every
    // time when some error occurs to notify CGem about its type
    virtual void ErrorNotify(eHSMSERRORS error, unsigned int nTicket = 0) = 0;

    // This function is called from HSMS driver every time, when any Data 
    // message is successfully sent from it, where msg argument will be valid
    // only in a case, when message sent hasn't W bit set, otherwise
    // it will be initialized as NULL pointer
    virtual void MsgDeliveryNotify(unsigned int nTicket, char Stream,
        char Function, const char* msg = NULL) = 0;
    
    // This function is called from HSMS driver every time, when SendSECSMessage
    // function should notify ticket value before actual message is placed to the 
    // driver's send message queue.
    virtual void TicketNotify(unsigned int nTicket, int bSynch) = 0;

    virtual void TicketNotifyEx(char* pBuf, unsigned int nBufSize, 
        unsigned int nBytesSend, unsigned int nTicket, int bSynch) = 0;
    
    // Notify HSMS driver about message processing error
    virtual void MsgProcessError(eGEMERRORS error, char* pBuf) = 0;

    // Returns back to client application send data, when HSMS driver is offline
    virtual bool GetMsgBack(char* ptr_send_data, unsigned int nBufSize) = 0;
};

#endif // _DRVMGR_H
