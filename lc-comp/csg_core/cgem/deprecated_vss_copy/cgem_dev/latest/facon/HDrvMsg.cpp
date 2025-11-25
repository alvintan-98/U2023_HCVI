//-----------------------------------------------------------------------------
//
//  Workfile:       HDrvMsg.cpp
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

#include "HDrvMsg.h"
#include <sys/timeb.h>
#include <time.h>

using namespace fah;
using namespace SECSError;

HDrvMsg::HDrvMsg(const HostCfgItem* pHostCfg, 
                 const RepStat& rep) throw (FAHErr) : 
HDrv(pHostCfg, rep)
{

}

HDrvMsg::~HDrvMsg()
{

}

bool HDrvMsg::onSECSMsg(ASMsg& msgRecv, 
                        ASMsg& msgSend)
throw (FAHErr)
{
    bool bRet = true;

    try
    {
        //Note: Due to specifics of S1F13, HDrv will not
        //call onSECSMsg() for S1F13, this message will be 
        //processed internally by HDrv and 
        //onCommState() function will be called.

        ASMsg::HDR hdrRecv = msgRecv.getHeader();
        CDataItem* pRecv = msgRecv.getData();
        CDataItem* pSend = msgSend.getData();
    
        bool bReply = (hdrRecv.W != 0);

        if (hdrRecv.S == 1 && hdrRecv.F == 1)
        {
            processS1F1(pRecv, pSend, bReply);
        }
        else if (hdrRecv.S == 1 && hdrRecv.F == 13)
        {
            processS1F13(pRecv, pSend, bReply);
        }
        else if (hdrRecv.S == 2 && hdrRecv.F == 17)
        {
            processS2F17(pRecv, pSend, bReply);
        }
        else if (hdrRecv.S == 5 && hdrRecv.F == 1)
        {
            processS5F1(pRecv, pSend, bReply);
        }
        else if (hdrRecv.S == 6)
        {
            if(hdrRecv.F == 1)
            {
                processS6F1(pRecv, pSend, bReply);
            }
            else if(hdrRecv.F == 11)
            {
                processS6F11(pRecv, pSend, bReply);
            }
            else if(hdrRecv.F == 13)
            {
                processS6F13(pRecv, pSend, bReply);
            }
            else
            {
                bRet = false;
            }
        }
        else if (hdrRecv.S == 7)
        {
            if(hdrRecv.F == 3)
            {
                processS7F3(pRecv, pSend, bReply);
            }
            else if(hdrRecv.F == 5)
            {
                processS7F5(pRecv, pSend, bReply);
            }
        }
        else if (hdrRecv.S == 9)
        {
            if(hdrRecv.F == 1)
            {
                processS9F1(pRecv, pSend, bReply);
            }
            else if(hdrRecv.F == 3)
            {
                processS9F3(pRecv, pSend, bReply);
            }
            else if(hdrRecv.F == 5)
            {
                processS9F5(pRecv, pSend, bReply);
            }
            else if(hdrRecv.F == 7)
            {
                processS9F7(pRecv, pSend, bReply);
            }
            else if(hdrRecv.F == 9)
            {
                processS9F9(pRecv, pSend, bReply);
            }
            else if(hdrRecv.F == 11)
            {
                processS9F11(pRecv, pSend, bReply);
            }
            else if(hdrRecv.F == 13)
            {
                processS9F13(pRecv, pSend, bReply);
            }
            else
            {
                bRet = false;
            }
        }
        else if (hdrRecv.S == 10 && hdrRecv.F == 1)
        {
            processS10F1(pRecv, pSend, bReply);
        }
        else if (hdrRecv.S == 13 && hdrRecv.F == 1)
        {
            processS13F1(pRecv, pSend, bReply);
        }
        else if (hdrRecv.S == 13 && hdrRecv.F == 3)
        {
            processS13F3(pRecv, pSend, bReply);
        }
        else if (hdrRecv.S == 13 && hdrRecv.F == 5)
        {
            processS13F5(pRecv, pSend, bReply);
        }
        else if (hdrRecv.S == 13 && hdrRecv.F == 7)
        {
            processS13F7(pRecv, pSend, bReply);
        }
        else if (hdrRecv.S == 13 && hdrRecv.F == 9)
        {
            processS13F9(pRecv, pSend, bReply);
        }
        else
        {
            bRet = false;
        }
    }
    catch (SECSError::SECS_error& SErr)
    {
        FAHErr err(SErr.ExDescription());
        throw (err);
    }

    return bRet;
}

void HDrvMsg::processS1F1(CDataItem* pRecv, 
                            CDataItem* pSend,
                            bool bReply)
throw (FAHErr, SECS_error)

{
    if(bReply)
    {
        pSend->SetFirstValue(SEMI_L, NULL, 0);
    }
}

void HDrvMsg::processS1F13(CDataItem* pRecv, 
                           CDataItem* pSend,
                           bool bReply)
throw (FAHErr, SECS_error)
{
    SECS_COUNT nCount = pRecv->GetFirstValue(SEMI_L, NULL);
    if (pRecv->GetNextCount() <= MAX_MDLN)
    {
        nCount = pRecv->GetNextValue(SEMI_A, m_szMDLN);
        m_szMDLN[nCount] = '\0';
    
        if (pRecv->GetNextCount() <= MAX_SOFTREV)
        {
            nCount = pRecv->GetNextValue(SEMI_A,m_szSOFTREV);
            m_szSOFTREV[nCount] = '\0';

            unsigned char uCommAck = 0;
            
            if (!m_bIsConnected)
            {
                m_bIsConnected = true;
                onCommState(m_bIsConnected);
            }
            
            if(bReply)
            {
                pSend->SetFirstValue(SEMI_L, NULL, 2);
                pSend->SetNextValue(SEMI_B, &uCommAck, 1);
                pSend->SetNextValue(SEMI_L, NULL, 0);
            }
        }
        else
        {
            throw FAHErr("Wrong SOFTREV received");
        }
    }
    else
    {
        throw FAHErr("Wrong MDLN received");
    }
}

void HDrvMsg::processS2F17(CDataItem* pRecv, 
                             CDataItem* pSend,
                             bool bReply)
throw (FAHErr, SECS_error)
{
    //receive message
    //this message has no data items
    
    //send message
    if(bReply)
    {
        struct timeb curTime;
        ftime(&curTime);
        struct tm* localTime = localtime(&curTime.time);

        //16 byte format is used
        char chDate[17];
        sprintf(chDate, "%04d%02d%02d%02d%02d%02d%02d", 
            localTime->tm_year + 1900,
            localTime->tm_mon + 1,
            localTime->tm_mday,
            localTime->tm_hour,
            localTime->tm_min,
            localTime->tm_sec,
            curTime.millitm / 10);

        pSend->SetFirstValue(SEMI_A, &chDate, 16);
    }   
}

void HDrvMsg::processS5F1(CDataItem* pRecv, 
                            CDataItem* pSend,
                            bool bReply)
throw (FAHErr, SECS_error)
{
    //receive message
    pRecv->GetFirstValue(SEMI_L, NULL);
      
    SECS_ALCD alcd;
    pRecv->GetNextValue(SEMI_B, &alcd);

    SECS_ALID alid;
    pRecv->GetNextValue(SEMI_U4, &alid);
   
    char altx[MAX_ALTX + 1];
     
    SECS_COUNT nCount = pRecv->GetNextCount();
    if(nCount > 0 && nCount <= MAX_ALTX)
    {
        nCount = pRecv->GetNextValue(SEMI_A, altx);
        altx[nCount] = '\0';

        bool bSet = (alcd & 0x80) ? true : false;
        SECS_BYTE ACKC5 = onAlarmReport(bSet, alcd, alid, altx);

        //send message
        if(bReply)
        {
            pSend->SetFirstValue(SEMI_B, &ACKC5, 1);
        }
    }
    else
    {
        throw FAHErr("Wrong S5F1 received: incorrect ALTX length");
    }

}

void HDrvMsg::processS6F1(CDataItem* pRecv, 
                            CDataItem* pSend,
                            bool bReply)
throw (FAHErr, SECS_error)
{
    //receive message
    //currently we do not process trace data send message

    //send message
    if(bReply)
    {
        SECS_BYTE ACKC6 = 0;
        pSend->SetFirstValue(SEMI_B, &ACKC6, 1);
    }
}

void HDrvMsg::processS6F11(CDataItem* pRecv,
                             CDataItem* pSend,
                             bool bReply)
throw (FAHErr, SECS_error)
{
    //receive message

    pRecv->GetNextValue(SEMI_L, NULL);
            
    SECS_U4 DataID;
    pRecv->GetNextValue(SEMI_U4, &DataID);

    SECS_U4 EventID;
    pRecv->GetNextValue(SEMI_U4, &EventID);

    CDataItem diRpt = *pRecv;
    diRpt.DeleteFirstDataItems(3);

    SECS_BYTE ACKC6 = onEventReport(false, EventID, DataID, diRpt);
        
    //send message
    if(bReply)
    {
        pSend->SetFirstValue(SEMI_B, &ACKC6, 1);
    }
}

void HDrvMsg::processS6F13(CDataItem* pRecv,
                             CDataItem* pSend,
                             bool bReply)
throw (FAHErr, SECS_error)
{
    //receive message
    pRecv->GetNextValue(SEMI_L, NULL);
        
    SECS_U4 DataID;
    pRecv->GetNextValue(SEMI_U4, &DataID);

    SECS_U4 EventID;
    pRecv->GetNextValue(SEMI_U4, &EventID);

    CDataItem diRpt = *pRecv;
    diRpt.DeleteFirstDataItems(3);

    SECS_BYTE ACKC6 = onEventReport(true, EventID, DataID, diRpt);
        
    //send message
    if(bReply)
    {
        pSend->SetFirstValue(SEMI_B, &ACKC6, 1);
    }
}

void HDrvMsg::processS7F3(CDataItem* pRecv,
                             CDataItem* pSend,
                             bool bReply)
throw (FAHErr, SECS_error)
{
    //receive message
    pRecv->GetNextValue(SEMI_L, NULL);
    
    //Expecting PPID
    SECS_COUNT nCount = pRecv->GetNextCount();
    if (nCount > 0 && nCount <= MAX_PPID)
    {
        char szPPID[MAX_PPID + 1] = {0};
        pRecv->GetNextValue(SEMI_A, szPPID);

        SECS_B* pPPBody = NULL;

        try
        {
            //Expecting PPBODY
            unsigned int uiPPBodySize = pRecv->GetNextCount();
            eSEMISecsType st = pRecv->GetNextDataType();
            
            pPPBody = new SECS_B[uiPPBodySize];
            
            pRecv->GetNextValue(st, pPPBody);

            SECS_B ACKC7 = onPPSend(szPPID, pPPBody, uiPPBodySize);

            //send message
            if(bReply)
            {
                pSend->SetFirstValue(SEMI_B, &ACKC7, 1);
            }

        }
        catch(...)
        {
            delete pPPBody;
            throw;
        }
    }
    else
    {
        throw FAHErr("Wrong S7F3 received: incorrect PPID length");
    }
}

void HDrvMsg::processS7F5(CDataItem* pRecv,
                             CDataItem* pSend,
                             bool bReply)
throw (FAHErr, SECS_error)
{
    //receive message
    
        //Expecting PPID
    SECS_COUNT nCount = pRecv->GetCount();
    if(nCount > 0 && nCount <= MAX_PPID)
    {
        char szPPID[MAX_PPID + 1] = {0};
        pRecv->GetFirstValue(SEMI_A, szPPID);

        SECS_B* pPPBody = NULL;

        try
        {
            unsigned int uiPPBodySize = getPPBodySize(szPPID);
            pPPBody = new SECS_B[uiPPBodySize];
            onPPRequest(szPPID, pPPBody, uiPPBodySize);
        
            //send message
            if(bReply)
            {
                pSend->SetFirstValue(SEMI_L, NULL, 2);
                pSend->SetNextValue(SEMI_A, szPPID, strlen(szPPID));
                pSend->SetNextValue(SEMI_B, pPPBody, uiPPBodySize);
            }
        }
        catch (FAHErr& err) 
        {
            onError(err.what());
            
            //send message
            if(bReply)
            {
                pSend->SetFirstValue(SEMI_L, NULL, 0);
            }

        }

        delete pPPBody;
    }
    else
    {
        throw FAHErr("Wrong S7F5 received");
    }
}

void HDrvMsg::processS9F1(CDataItem* pRecv, 
                            CDataItem* pSend,
                            bool bReply)
throw (FAHErr, SECS_error)
{
    onS9Error(eUDN);
}

void HDrvMsg::processS9F3(CDataItem* pRecv, 
                            CDataItem* pSend,
                            bool bReply)
throw (FAHErr, SECS_error)
{
    onS9Error(eUSN);
}

void HDrvMsg::processS9F5(CDataItem* pRecv, 
                            CDataItem* pSend,
                            bool bReply)
throw (FAHErr, SECS_error)
{
    onS9Error(eUFN);
}

void HDrvMsg::processS9F7(CDataItem* pRecv, 
                            CDataItem* pSend,
                            bool bReply)
throw (FAHErr, SECS_error)
{
    onS9Error(eIDN);
}

void HDrvMsg::processS9F9(CDataItem* pRecv, 
                            CDataItem* pSend,
                            bool bReply)
throw (FAHErr, SECS_error)
{
    onS9Error(eTTN);
}

void HDrvMsg::processS9F11(CDataItem* pRecv, 
                             CDataItem* pSend,
                             bool bReply)
throw (FAHErr, SECS_error)
{
    onS9Error(eDLN);
}

void HDrvMsg::processS9F13(CDataItem* pRecv, 
                             CDataItem* pSend,
                             bool bReply)
throw (FAHErr, SECS_error)
{
    onS9Error(eCTN);
}

void HDrvMsg::processS10F1(CDataItem* pRecv, 
                             CDataItem* pSend,
                             bool bReply)
throw (FAHErr, SECS_error)
{
    //receive message
    pRecv->GetFirstValue(SEMI_L, NULL);
    
    SECS_B TerminalID;
    pRecv->GetNextValue(SEMI_B, &TerminalID);
    char szText[MAX_TERMINAL_TEXT + 1] = {0};
    
    if (pRecv->GetNextCount() <= MAX_TERMINAL_TEXT)
    {
        pRecv->GetNextValue(SEMI_A, szText);
   
        SECS_BYTE ACKC10 = onTerminalText(TerminalID, szText);

        //send message
        if(bReply)
        {
            pSend->SetFirstValue(SEMI_B, &ACKC10, 1);
        }
    }
    else
    {
        throw FAHErr("Wrong S10F1 received");
    }
}

void HDrvMsg::processS13F1(CDataItem* pRecv, 
                            CDataItem* pSend,
                            bool bReply)
throw (FAHErr, SECS_error)

{
    //received msg:
    //L[1]
    //  <DSNAME>    20, 200 char max

     //reply msg;
    //L[2]
    //  <DSNAME>    20, 200 char max
    //  <ACKC13>    10
    
    SECS_COUNT nCount = pRecv->GetFirstValue(SEMI_L, NULL);
    if (nCount == 1)
    {
        nCount = pRecv->GetNextCount();
        if (nCount <= MAX_DSNAME_STR)
        {
            //the next item is  DSNAME
            char szDSName[MAX_DSNAME_STR + 1];
            SECS_COUNT nDSNameCount = pRecv->GetNextValue(SEMI_A, szDSName);
            szDSName[nDSNameCount] = '\0';

            SECS_B ACKC13 = onDSSend(szDSName);

            if(bReply)
            {
                pSend->SetFirstValue(SEMI_L, NULL, 2);
                pSend->SetNextValue(SEMI_A, szDSName, (SECS_COUNT)strlen(szDSName));
                pSend->SetNextValue(SEMI_B, &ACKC13, 1);
            }
        }
        else
        {
            throw FAHErr("Wrong S10F1 received, DSName has invalid length");
        }
    }
    else
    {
        throw FAHErr("Wrong S10F1 received");
    }
}

void HDrvMsg::processS13F3(CDataItem* pRecv, 
                           CDataItem* pSend,
                           bool bReply)
throw (FAHErr, SECS_error)

{
    //received msg:
    //L[3]
    //  <HANDLE>    3(), 5()
    //  <DSNAME>    20, 200 char max
    //  <CKPNT>     54


    //reply msg;
    //L[5]
    //  <HANDLE>    3(), 5()
    //  <DSNAME>    20, 200 char max
    //  <ACKC13>    10
    //  <RTYPE>     51, will be always 0
    //  <RECLEN>    52, will be always 0

    SECS_COUNT nCount = pRecv->GetFirstValue(SEMI_L, NULL);
    if (nCount == 3)
    {
        //the next item is  HANDLE
        SECS_U4 uiHandle = 0;
        eSEMISecsType HandleType = pRecv->GetNextDataType();
        pRecv->GetNextValue(HandleType, &uiHandle);

        //the next item is  DSNAME
        char szDSName[MAX_DSNAME_STR + 1];
        SECS_COUNT nDSNameCount = pRecv->GetNextValue(SEMI_A, szDSName);
        szDSName[nDSNameCount] = '\0';

        //the next item is  CKPNT
        SECS_U4 uiCkPnt = 0;
        pRecv->GetNextValue(SEMI_U4, &uiCkPnt);


        SECS_B ACKC13 = onDSOpen(uiHandle, szDSName, uiCkPnt);

        if(bReply)
        {
            //the first value is list
            pSend->SetFirstValue(SEMI_L, NULL, 5);
         
            //the next value is HANDLE
            pSend->SetNextValue(HandleType, &uiHandle, 1);

            //the next value is DSNAME
            pSend->SetNextValue(SEMI_A, szDSName, nDSNameCount);

            //the next value is ACKC13
            pSend->SetNextValue(SEMI_B, &ACKC13, 1);

            //the next value is RTYPE
            SECS_U1 RType = 0;
            pSend->SetNextValue(SEMI_U1, &RType, 1);

            //the next value is RECLEN
            SECS_U2 RecLen = 0;
            pSend->SetNextValue(SEMI_U2, &RecLen, 1);
        }
        
    }
    else
    {
        throw FAHErr("Wrong S13F3 received");
    }
}

void HDrvMsg::processS13F5(CDataItem* pRecv, 
                           CDataItem* pSend,
                           bool bReply)
throw (FAHErr, SECS_error)

{
    //received msg:
    //L[2]
    //  <HANDLE>    3(), 5()
    //  <READLN>    3(), 5()


    //reply msg;
    //L[4]
    //  <HANDLE>    3(), 5()
    //  <ACKC13>    10
    //  <CKPNT>     54
    //  L[1]
    //      <FILDAT>

    SECS_COUNT nCount = pRecv->GetFirstValue(SEMI_L, NULL);
    if (nCount == 2)
    {
        //the next item is  HANDLE
        SECS_U4 uiHandle = 0;
        eSEMISecsType HandleType = pRecv->GetNextDataType();
        pRecv->GetNextValue(HandleType, &uiHandle);

        //the next item is  READLN
        SECS_U4 uiReadln = 0;
        eSEMISecsType ReadlnType = pRecv->GetNextDataType();
        pRecv->GetNextValue(ReadlnType, &uiReadln);

        SECS_U4 uiCkPnt = 0;
        SECS_B* pBuf = new SECS_B[uiReadln];
        SECS_U4 uiBufLen = 0;
        SECS_B ACKC13 = onDSRead(uiHandle, uiReadln, uiCkPnt,
            pBuf, uiBufLen);


        if(bReply)
        {
            //the first value is list
            pSend->SetFirstValue(SEMI_L, NULL, 4);
            pSend->SetNextValue(HandleType, &uiHandle, 1);
            pSend->SetNextValue(SEMI_B, &ACKC13, 1);                
            pSend->SetNextValue(SEMI_U4, &uiCkPnt, 1);
            pSend->SetNextValue(SEMI_L, NULL, 1);
            pSend->SetNextValue(SEMI_B, pBuf, uiBufLen); 
        }

        delete[] pBuf;
    }
    else
    {
        throw FAHErr("Wrong S13F5 received");
    }
}

void HDrvMsg::processS13F7(CDataItem* pRecv, 
                           CDataItem* pSend,
                           bool bReply)
throw (FAHErr, SECS_error)

{
    //received msg:
    //L[1]
    //  <HANDLE>    3(), 5()
    

    //reply msg;
    //L[2]
    //  <HANDLE>    3(), 5()
    //  <ACKC13>    10

    SECS_COUNT nCount = pRecv->GetFirstValue(SEMI_L, NULL);
    if (nCount == 1)
    {
        //the next item is  HANDLE
        SECS_U4 uiHandle = 0;
        eSEMISecsType HandleType = pRecv->GetNextDataType();
        pRecv->GetNextValue(HandleType, &uiHandle);

        SECS_B ACKC13 = onDSClose(uiHandle);


        if(bReply)
        {
            //the first value is list
            pSend->SetFirstValue(SEMI_L, NULL, 2);
            pSend->SetNextValue(HandleType, &uiHandle, 1);
            pSend->SetNextValue(SEMI_B, &ACKC13, 1);                
        }
    }
    else
    {
        throw FAHErr("Wrong S13F7 received");
    }
}

void HDrvMsg::processS13F9(CDataItem* pRecv, 
                           CDataItem* pSend,
                           bool bReply)
throw (FAHErr, SECS_error)
{
    onDSReset();
}
