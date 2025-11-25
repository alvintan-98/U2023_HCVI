//-----------------------------------------------------------------------------
//
//  Workfile:       main.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        26/2/2006 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    Factory automation host console application demo.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           26/2/2006
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#include "HostAPI.h"
#include <cassert>
#include <iostream>

using namespace cgem;
using namespace amcl::mt;

/**
* Globals.
*/
const int   ERR_OK      = 0;
const int   ERR_EXCEP   = 1;
const int   DEFAULT_CUSTOM_WAIT = 1000;

const char  g_szConfFile[] = "hcfg/hcfg.xml";

amcl::mt::Mutex g_mutQuit;
bool g_bQuit = false;

amcl::mt::Mutex g_mutCustomProc;
amcl::mt::Event g_evtCustomProc;
bool g_bCustomRecv = false;
struct CustomProc
{
    bool m_enabled;
    unsigned int m_S;
    unsigned int m_F;
    SMsg m_msgRecv;
} g_custProc;

/**
* Functions declarations.
*/
void cancelWait();
void prepareWait(unsigned int S, unsigned int F);
bool waitCustom(int uiTimeout = -1);

void sendS1F13(HDrv& drv);
void sendS1F13WOWbit(HDrv& drv);
void sendS6F23(HDrv& drv);
void sendS1F15(HDrv& drv);
void sendS1F151(HDrv& drv);

void processS1F1(const SMsg& msgRecv, CDataItem& diSendData);
void processS1F13(const SMsg& msgRecv, CDataItem& diSendData);
void processS5F1(const SMsg& msgRecv, CDataItem& diSendData);
void processS6F11(const SMsg& msgRecv, CDataItem& diSendData);
bool processPrimary(const SMsg& msgRecv, CDataItem& diSendData);
void afterProcessPrimary(HDrv& drv, const SMsg& msgRecv);
void processAllPrimaries(HDrv& drv);
bool processOfflineAck(HDrv& drv);
bool isCustomProcRequired(const SMsg& msgRecv);

void waitS6F11(HDrv& drv, unsigned int uiCount, unsigned int uiTimeout);

void* fnProcMsg(void* pvParam);

/**
* Functions definitions.
*/
void cancelWait()
{
    MutexLock lockCustomProc(g_mutCustomProc);
    g_custProc.m_S = 0;
    g_custProc.m_F = 0;
    g_custProc.m_enabled = false;
	memset(&g_custProc.m_msgRecv, 0, sizeof(SMsg));
    g_bCustomRecv = false;
}

void prepareWait(unsigned int S, unsigned int F)
{
    MutexLock lockCustomProc(g_mutCustomProc);
    g_custProc.m_S = S;
    g_custProc.m_F = F;
    g_custProc.m_enabled = true;
    g_bCustomRecv = false;
}

bool waitCustom(int iTimeout)
{
    MutexLock lockCustomProc(g_mutCustomProc);
    while (!g_bQuit && !g_bCustomRecv)
    {
        if(iTimeout == -1)
        {
            g_evtCustomProc.wait(g_mutCustomProc);
        }
        else
        {
            g_evtCustomProc.wait(g_mutCustomProc, (unsigned int)iTimeout);
            break;
        }
    }

    return g_bCustomRecv;
}

/**
* Sends S1F13 (Establish communications) and processes reply.
*/
void sendS1F13(HDrv& drv)
{
    try
    {
        //Encode message
        CDataItem diSend;
        diSend.SetFirstValue(SEMI_L, NULL, 0);

        //Create message header
        SMsg msgSend(1, 13, 1, 0, diSend.GetBuffer(), 
            diSend.GetActualLength());

        //Send message
        unsigned int uiTicket = 0;
        eSMsgErr ret = drv.sendSECSMsg(msgSend, uiTicket);
        if (ret != SMSG_OK) 
        {
            std::cerr << "Send failed:" << 
                getSMsgDesc(ret) << std::endl;
            return;
        }

        //Wait for reply
        SMsg msgRecv;
        ret = drv.pollSecondary(uiTicket, msgRecv);
        if (ret != SMSG_OK) 
        {
            std::cerr << "Poll failed:" << 
                getSMsgDesc(ret) << std::endl;

            return;
        }

        //Decode message
        SECS_B COMACK = 0;
        SECS_COUNT nCount = 0;
        char szMDLN[7] = {0};
        char szSOFTREV[7] = {0};

        CDataItem diRecv(msgRecv.m_pBuf, msgRecv.m_BufSize);
        nCount = diRecv.GetFirstValue(SEMI_L, NULL);
        nCount = diRecv.GetNextValue(SEMI_B, &COMACK);
        nCount = diRecv.GetNextValue(SEMI_L);
        nCount = diRecv.GetNextValue(SEMI_A, szMDLN);
        nCount = diRecv.GetNextValue(SEMI_A, szSOFTREV);
            
        std::cout << szMDLN << ":" << szSOFTREV  << 
            " connected." << std::endl;

        //Drop (return back) the primary message
        ret = drv.dropPrimarySent(uiTicket);
        if (ret != SMSG_OK) 
        {
            std::cerr << "Drop primary failed:" << 
                getSMsgDesc(ret) << std::endl;
            return;
        }
        
    }
    catch(SECSError::SECS_error& SErr)
    {
        std::cerr << "SECSII error:" << 
            SErr.ExDescription() << std::endl;
    }
    catch(CGEMErr& GErr)
    {
        std::cerr << "GEM error:" << 
            GErr.what() << std::endl;
    }
    catch(...)
    {
        std::cerr << "Unknown error:" << 
            std::endl;
    }
}

/**
* Sends S1F13 (Establish communications) and do not expect reply.
*/
void sendS1F13WOWbit(HDrv& drv)
{
    try
    {
        //Encode message
        CDataItem diSend;
        diSend.SetFirstValue(SEMI_L, NULL, 0);

        //Create message header
        SMsg msgSend(1, 13, 0, 0, diSend.GetBuffer(), 
            diSend.GetActualLength());

        //Send message
        unsigned int uiTicket = 0;
        eSMsgErr ret = drv.sendSECSMsg(msgSend, uiTicket);
        if (ret != SMSG_OK) 
        {
            std::cerr << "Send failed:" << 
                getSMsgDesc(ret) << std::endl;
            return;
        }

        /*
        //Drop (return back) the primary message
        ret = drv.dropPrimarySent(uiTicket);
        if (ret != SMSG_OK) 
        {
            std::cerr << "Drop primary failed:" << 
                getSMsgDesc(ret) << std::endl;
            return;
        }
        */
    }
    catch(SECSError::SECS_error& SErr)
    {
        std::cerr << "SECSII error:" << 
            SErr.ExDescription() << std::endl;
    }
    catch(CGEMErr& GErr)
    {
        std::cerr << "GEM error:" << 
            GErr.what() << std::endl;
    }
    catch(...)
    {
        std::cerr << "Unknown error:" << 
            std::endl;
    }
}

/**
* Sends S6F23 (Purge/Transmit spool) and processes reply.
*/
void sendS6F23(HDrv& drv)
{
    try
    {
        //Encode message
        SECS_U1 RSDC = 1;// 0 - Transmit, 1 - Purge
        CDataItem diSend;
        diSend.SetFirstValue(SEMI_U1, &RSDC, 1);

        //Create message header
        SMsg msgSend(6, 23, 1, 0, diSend.GetBuffer(), 
            diSend.GetActualLength());

        //Send message
        unsigned int uiTicket = 0;
        eSMsgErr ret = drv.sendSECSMsg(msgSend, uiTicket);
        if (ret != SMSG_OK) 
        {
            std::cerr << "Send failed:" << 
                getSMsgDesc(ret) << std::endl;
            return;
        }

        //Wait for reply
        SMsg msgRecv;
        ret = drv.pollSecondary(uiTicket, msgRecv);
        if (ret != SMSG_OK) 
        {
            std::cerr << "Poll failed:" << 
                getSMsgDesc(ret) << std::endl;
            return;
        }

        
        //Decode message
        SECS_B RSDA = 0;

        CDataItem diRecv(msgRecv.m_pBuf, msgRecv.m_BufSize);
        diRecv.GetFirstValueEx(SEMI_B, &RSDA, 1);

        if(RSDA == 0)
        {
            std::cout << "Spool is purged" << std::endl;
        }
        else if(RSDA == 1)
        {
            std::cout << "Purge spool denied, busy " << std::endl;
        }
        else if(RSDA == 2)
        {
            std::cout << "Purge spool denied, no data"  << std::endl;
        }
             
        //Drop (return back) the primary message
        ret = drv.dropPrimarySent(uiTicket);
        if (ret != SMSG_OK) 
        {
            std::cerr << "Drop primary failed:" << 
                getSMsgDesc(ret) << std::endl;
            return;
        }
        
    }
    catch(SECSError::SECS_error& SErr)
    {
        std::cerr << "SECSII error:" << 
            SErr.ExDescription() << std::endl;
    }
    catch(CGEMErr& GErr)
    {
        std::cerr << "GEM error:" << 
            GErr.what() << std::endl;
    }
    catch(...)
    {
        std::cerr << "Unknown error:" << 
            std::endl;
    }
}


/**
* Sends S1F15 (Request offline), processes reply and wait for 
* EquipOffline event report.
*/
void sendS1F15(HDrv& drv)
{
    try
    {
        //Encode message
        CDataItem diSend;

        //Create message header
        SMsg msgSend(1, 15, 1, 0, diSend.GetBuffer(), 
            diSend.GetActualLength());

        //we will wait for S6F11 
        prepareWait(6, 11);

        //Send message
        unsigned int uiTicket = 0;
        eSMsgErr ret = drv.sendSECSMsg(msgSend, uiTicket);
        if (ret != SMSG_OK) 
        {
            std::cerr << "Send failed:" << 
                getSMsgDesc(ret) << std::endl;

            //allow common message processing thread to resume 
            //default processing
            cancelWait();
            return;
        }

        //Wait for reply
        SMsg msgRecv;
        ret = drv.pollSecondary(uiTicket, msgRecv);
        if (ret != SMSG_OK) 
        {
            std::cerr << "Poll failed:" << 
                getSMsgDesc(ret) << std::endl;

            //allow common message processing thread to resume 
            //default processing
            cancelWait();
            return;
        }

        //Decode message
        SECS_B OFLACK = 0;

        CDataItem diRecv(msgRecv.m_pBuf, msgRecv.m_BufSize);
        diRecv.GetFirstValueEx(SEMI_B, &OFLACK, 1);
        
        //Drop (return back) the primary message
        ret = drv.dropPrimarySent(uiTicket);
        if (ret != SMSG_OK) 
        {
            std::cerr << "Drop primary failed:" << 
                getSMsgDesc(ret) << std::endl;

            //allow common message processing thread to resume 
            //default processing
            cancelWait();
            return;
        }

        if(OFLACK == 0)
        {
            std::cout << "Offline acknowledge" << std::endl;
            
            if(processOfflineAck(drv))
            {
                std::cout << "Offline CEID received" << std::endl;
            }
        }
        else
        {
            std::cout << "Offline error" << std::endl;
        }

        //allow common message processing thread to resume 
        //default processing
        cancelWait();
    }
    catch(SECSError::SECS_error& SErr)
    {
        std::cerr << "SECSII error:" << 
            SErr.ExDescription() << std::endl;
    }
    catch(CGEMErr& GErr)
    {
        std::cerr << "GEM error:" << 
            GErr.what() << std::endl;
    }
    catch(...)
    {
        std::cerr << "Unknown error:" << 
            std::endl;
    }
}

/**
* Sends S1F17 (Request online) and processes reply.
*/
void sendS1F17(HDrv& drv)
{
    try
    {
        //Encode message
        CDataItem diSend;

        //Create message header
        SMsg msgSend(1, 17, 1, 0, diSend.GetBuffer(), 
            diSend.GetActualLength());
        
        //Send message
        unsigned int uiTicket = 0;
        eSMsgErr ret = drv.sendSECSMsg(msgSend, uiTicket);
        if (ret != SMSG_OK) 
        {
            std::cerr << "Send failed:" << 
                getSMsgDesc(ret) << std::endl;
            return;
        }

        //Wait for reply
        SMsg msgRecv;
        ret = drv.pollSecondary(uiTicket, msgRecv);
        if (ret != SMSG_OK) 
        {
            std::cerr << "Poll failed:" << 
                getSMsgDesc(ret) << std::endl;
            return;
        }

        //Decode message
        SECS_B ONLACK = 0;

        CDataItem diRecv(msgRecv.m_pBuf, msgRecv.m_BufSize);
        diRecv.GetFirstValueEx(SEMI_B, &ONLACK, 1);

        if(ONLACK == 0)
        {
            std::cout << "Online acknowledge" << std::endl;
        }
        else
        {
            std::cout << "Online error" << std::endl;
        }
        
        //Drop (return back) the primary message
        ret = drv.dropPrimarySent(uiTicket);
        if (ret != SMSG_OK) 
        {
            std::cerr << "Drop primary failed:" << 
                getSMsgDesc(ret) << std::endl;
            return;
        }
    }
    catch(SECSError::SECS_error& SErr)
    {
        std::cerr << "SECSII error:" << 
            SErr.ExDescription() << std::endl;
    }
    catch(CGEMErr& GErr)
    {
        std::cerr << "GEM error:" << 
            GErr.what() << std::endl;
    }
    catch(...)
    {
        std::cerr << "Unknown error:" << 
            std::endl;
    }
}

/**
* Sends unknown S1F151 and processes reply.
*/
void sendS1F151(HDrv& drv)
{
    try
    {
        //Encode message
        CDataItem diSend;
        diSend.SetFirstValue(SEMI_L, NULL, 0);

        //Create message header
        SMsg msgSend(1, 151, 1, 0, diSend.GetBuffer(), 
            diSend.GetActualLength());

        //Send message
        unsigned int uiTicket = 0;
        eSMsgErr ret = drv.sendSECSMsg(msgSend, uiTicket);
        if (ret != SMSG_OK) 
        {
            std::cerr << "Send failed:" << 
                getSMsgDesc(ret) << std::endl;
            return;
        }

        //Wait for reply
        SMsg msgRecv;
        ret = drv.pollSecondary(uiTicket, msgRecv);
        if (ret != SMSG_OK) 
        {
            std::cerr << "Poll failed:" << 
                getSMsgDesc(ret) << std::endl;
            return;
        }

        //Decode message
        CDataItem diRecv(msgRecv.m_pBuf, msgRecv.m_BufSize);

        //Drop (return back) the sent primary message
        ret = drv.dropPrimarySent(uiTicket);
        if (ret != SMSG_OK) 
        {
            std::cerr << "Drop primary sent failed:" << 
                getSMsgDesc(ret) << std::endl;
            return;
        }
        
    }
    catch(SECSError::SECS_error& SErr)
    {
        std::cerr << "SECSII error:" << 
            SErr.ExDescription() << std::endl;
    }
    catch(CGEMErr& GErr)
    {
        std::cerr << "GEM error:" << 
            GErr.what() << std::endl;
    }
    catch(...)
    {
        std::cerr << "Unknown error:" << 
            std::endl;
    }
}

void processS1F1(const SMsg& msgRecv, CDataItem& diSendData)
{
    if(msgRecv.m_W)
    {
        diSendData.SetFirstValue(SEMI_L, NULL, 0);
    }
}

void processS1F13(const SMsg& msgRecv, CDataItem& diSendData)
{
    if(msgRecv.m_W)
    {
        unsigned char uCommAck = 0;

        diSendData.SetFirstValue(SEMI_L, NULL, 2);
        diSendData.SetNextValue(SEMI_B, &uCommAck, 1);
        diSendData.SetNextValue(SEMI_L, NULL, 0);
    }
}

void processS5F1(const SMsg& msgRecv, CDataItem& diSendData)
{
    if(msgRecv.m_W)
    {
        SECS_BYTE ACKC5 = 0;
        diSendData.SetFirstValue(SEMI_B, &ACKC5, 1);
    }
}

void processS6F11(const SMsg& msgRecv, CDataItem& diSendData)
{
    if(msgRecv.m_W)
    {
        SECS_BYTE ACKC6 = 0;
        diSendData.SetFirstValue(SEMI_B, &ACKC6, 1);
    }
}

bool processOfflineAck(HDrv& drv)
{
    bool bRet = false;
   
    if(!waitCustom(10000))
    {
        return false;
    }
   
    //we will wait for CEID 2 - GemEquipOfflie
    //process the message, create the reply data
  
    CDataItem diSendData;
    SMsg msgRecv = g_custProc.m_msgRecv;

    std::cout << "Custom <- S" << msgRecv.m_S << "F" << msgRecv.m_F <<
            "(" << msgRecv.m_T << ")" << "\n";
    
    SECS_COUNT nCount = 0;
    SECS_U4 nDATAID = 0;
    SECS_U4 nCEID = 0;

    //decode the received message
    CDataItem diRecvData(msgRecv.m_pBuf, msgRecv.m_BufSize);
    nCount = diRecvData.GetFirstValue(SEMI_L);
    nCount = diRecvData.GetNextValueEx(SEMI_U4, &nDATAID, 1);
    nCount = diRecvData.GetNextValueEx(SEMI_U4, &nCEID, 1);
    
    if(nCEID == 2)
    {
        //the received message contains expected CEID
        bRet = true;
    }

    //encode the reply
    processS6F11(msgRecv, diSendData);
    
    eSMsgErr ret;

    //the message is processed(known) and reply is requested
    if(msgRecv.m_W)
    {
        //prepare reply message header 
        SMsg msgSend(msgRecv.m_S, msgRecv.m_F + 1, 0, msgRecv.m_T,
            diSendData.GetBuffer(), diSendData.GetActualLength());
        
        //send the reply message header
        unsigned int uiSecTicket = 0;
        ret = drv.sendSECSMsg(msgSend, uiSecTicket);
        if (ret != SMSG_OK) 
        {
            std::cerr << "Send failed:" << getSMsgDesc(ret) << std::endl;
            return false;
        }

        std::cout << "Custom -> S" << msgSend.m_S << "F" << msgSend.m_F <<
            "(" << uiSecTicket << ")" << "\n\n";
    }
    

    //Drop (return back) the received primary message
    ret = drv.dropPrimaryRecv(msgRecv.m_T);
    if (ret != SMSG_OK) 
    {
        std::cerr << "Drop primary recv failed:" 
            << getSMsgDesc(ret) << std::endl;
        return false;
    }

    return bRet;
}

bool waitAndProcessS6F11(HDrv& drv, unsigned int uiTimeout)
{
    if(!waitCustom(uiTimeout))
    {
        return false;
    }

    CDataItem diSendData;
    SMsg msgRecv = g_custProc.m_msgRecv;

    std::cout << "Custom <- S" << msgRecv.m_S << "F" << msgRecv.m_F <<
        "(" << msgRecv.m_T << ")" << "\n";

    SECS_COUNT nCount = 0;
    SECS_U4 nDATAID = 0;
    SECS_U4 nCEID = 0;

    //decode the received message
    CDataItem diRecvData(msgRecv.m_pBuf, msgRecv.m_BufSize);
    nCount = diRecvData.GetFirstValue(SEMI_L);
    nCount = diRecvData.GetNextValueEx(SEMI_U4, &nDATAID, 1);
    nCount = diRecvData.GetNextValueEx(SEMI_U4, &nCEID, 1);

    //encode the reply
    processS6F11(msgRecv, diSendData);

    eSMsgErr ret;

    //the message is processed(known) and reply is requested
    if(msgRecv.m_W)
    {
        //prepare reply message header 
        SMsg msgSend(msgRecv.m_S, msgRecv.m_F + 1, 0, msgRecv.m_T,
            diSendData.GetBuffer(), diSendData.GetActualLength());

        //send the reply message header
        unsigned int uiSecTicket = 0;
        ret = drv.sendSECSMsg(msgSend, uiSecTicket);
        if (ret != SMSG_OK) 
        {
            std::cerr << "Send failed:" << getSMsgDesc(ret) << std::endl;
            return false;
        }

        std::cout << "Custom -> S" << msgSend.m_S << "F" << msgSend.m_F <<
            "(" << uiSecTicket << ")" << "\n\n";
    }


    //Drop (return back) the received primary message
    ret = drv.dropPrimaryRecv(msgRecv.m_T);
    if (ret != SMSG_OK) 
    {
        std::cerr << "Drop primary recv failed:" 
            << getSMsgDesc(ret) << std::endl;
        return false;
    }

    return true;
}

/**
* waits for S6F11.
*/
void waitS6F11(HDrv& drv, unsigned int uiCount, unsigned int uiTimeout)
{
    try
    {
        for(unsigned int i = 0; i < uiCount; ++i)
        {
            //we will wait for S6F11 
            prepareWait(6, 11);
            
            std::cout << "Wait for S6F11, timeout:" << uiTimeout << " msec.\n\n";

            if(!waitAndProcessS6F11(drv, uiTimeout))
            {
                std::cerr << "Error: S6F11 is not received" << std::endl;
            }
            
            //allow common message processing thread to resume 
            //default processing
            cancelWait();
        }
    }
    catch(SECSError::SECS_error& SErr)
    {
        std::cerr << "SECSII error:" << 
            SErr.ExDescription() << std::endl;
    }
    catch(CGEMErr& GErr)
    {
        std::cerr << "GEM error:" << 
            GErr.what() << std::endl;
    }
    catch(...)
    {
        std::cerr << "Unknown error:" << 
            std::endl;
    }
}


bool processPrimary(const SMsg& msgRecv, CDataItem& diSendData)
{
    bool bRet = true;

    if(msgRecv.m_S == 1)
    {
        if(msgRecv.m_F == 1)
        {
            processS1F1(msgRecv, diSendData);
        }
        else if(msgRecv.m_F == 13)
        {
            processS1F13(msgRecv, diSendData);
        }
        else
        {
            bRet = false;
        }
    }
    else if(msgRecv.m_S == 5)
    {
        if(msgRecv.m_F == 1)
        {
            processS5F1(msgRecv, diSendData);
        }
    }
    else if(msgRecv.m_S == 6)
    {
        if(msgRecv.m_F == 11)
        {
            processS6F11(msgRecv, diSendData);
        }
    }
    else
    {
        bRet = false;
    }

    return bRet;    
}

void afterProcessPrimary(HDrv& drv, const SMsg& msgRecv)
{
    if(msgRecv.m_S == 1 && msgRecv.m_F == 13)
    {
        //sendS6F23(drv);
    }
}

bool isCustomProcRequired(const SMsg& msgRecv)
{
    bool bRet = false;
        
    while(true)
    {
        MutexLock lockCustomProc(g_mutCustomProc);

        if(g_custProc.m_enabled)
        {
            if(msgRecv.m_S == g_custProc.m_S &&
               msgRecv.m_F == g_custProc.m_F)
            {
                g_custProc.m_msgRecv = msgRecv;
                g_bCustomRecv = true;
                g_evtCustomProc.signal();
                bRet = true;
            }
			else
			{
				break;
			}
        }
        else
        {
            break;
        }
        Thread::sleep(10);
    }

    return bRet;
}

void processAllPrimaries(HDrv& drv)
{
    //wait until primary message(s) received
    std::list<SMsg*> lstMsg;
    eSMsgErr ret = drv.waitPrimary(lstMsg);
    if (ret != SMSG_OK) 
    {
        std::cerr << "Wait failed:" << getSMsgDesc(ret) << std::endl;
        return;
    }

    //iterate through received primary messages list and process them
    std::list<SMsg*>::iterator iter;
    for (iter = lstMsg.begin(); iter != lstMsg.end(); ++iter)
    {

        //
        if(isCustomProcRequired(*(*iter)))
        {
            //since the custom processing was enabled
            //we need to process the next message from the list
            continue;
        }
        
        //get the primary message from the list
        SMsg& msgRecv = *(*iter);

        std::cout << "<- S" << msgRecv.m_S << "F" << msgRecv.m_F <<
            "(" << msgRecv.m_T << ")" << "\n";

        //process the message, create the reply data
        CDataItem diSendData;
        bool bProcessed = processPrimary(msgRecv, diSendData);

        //the message is processed(known) and reply is requested
        if(bProcessed && msgRecv.m_W)
        {
            //prepare reply message header 
            SMsg msgSend(msgRecv.m_S, msgRecv.m_F + 1, 0, msgRecv.m_T,
                diSendData.GetBuffer(), diSendData.GetActualLength());
            
            //send the reply message header
            unsigned int uiSecTicket = 0;
            ret = drv.sendSECSMsg(msgSend, uiSecTicket);
            if (ret != SMSG_OK) 
            {
                std::cerr << "Send failed:" << getSMsgDesc(ret) << std::endl;
                return;
            }
    
            std::cout << "-> S" << msgSend.m_S << "F" << msgSend.m_F <<
                "(" << uiSecTicket << ")" << "\n\n";
        }

        afterProcessPrimary(drv, msgRecv);

        //Drop (return back) the received primary message
        ret = drv.dropPrimaryRecv(msgRecv.m_T);
        if (ret != SMSG_OK) 
        {
            std::cerr << "Drop primary recv failed:" 
                << getSMsgDesc(ret) << std::endl;
            return;
        }
    }
}

void* fnProcMsg(void* pvParam)
{
    HDrv* pDrv = (HDrv*)pvParam;
    assert(pDrv != NULL);

    try
    {
        while(true)
        {
            {
                //the code below ensures that the process
                //thread is terminated gracefully
                MutexLock lock(g_mutQuit);
                if(g_bQuit)
                {
                    break;
                }
            }
            //process incoming primary messages,
            //Note: this function will block the thread
            //      until some message(s) are received
            processAllPrimaries(*pDrv);
        }
    }
    catch(SECSError::SECS_error& SErr)
    {
        std::cerr << "SECSII error:" << 
            SErr.ExDescription() << std::endl;
    }
    catch(CGEMErr& GErr)
    {
        std::cerr << "GEM error:" << 
            GErr.what() << std::endl;
    }
    catch(...)
    {
        std::cerr << "Unknown error:" << 
            std::endl;
    }
    return NULL;
}

int main(int argc, char* argv[])
{
	int iRet = ERR_OK;
    
    try
    {
        //read drivers configuration.        
        HostCfg hostCfg(g_szConfFile);

        //Create HSMS HOST driver.
        HDrv drv;
        Thread* pthProcMsg = new Thread(fnProcMsg, &drv);
        drv.init(hostCfg.getHostCfgAt(0));
             
        do 
        {
            int ch = getchar();

            if(ch == 'q' || ch == 'Q')
            {
                MutexLock lock(g_mutQuit);
                g_bQuit = true;
                g_evtCustomProc.signal();
            }
            else if(ch == 'c' || ch == 'C')
            {
                sendS1F13(drv);
            }
            else if(ch == 'k' || ch == 'K')
            {
                sendS1F13WOWbit(drv);
            }
            else if(ch == 's' || ch == 'S')
            {
                sendS6F23(drv);
            }
            else if(ch == 'u' || ch == 'U')
            {
                sendS1F151(drv);
            }
            else if(ch == 'f' || ch == 'F')
            {
                sendS1F15(drv);
            }
            else if(ch == 'n' || ch == 'N')
            {
                sendS1F17(drv);
            }
            else if(ch == 'd' || ch == 'D')
            {
                drv.disableLink();
            }
            else if(ch == 'e' || ch == 'E')
            {
                drv.enableLink();
            }
            else if(ch == 'w' || ch == 'W')
            {
                waitS6F11(drv, 10, 10000);
            }
            else
            {
                //other commands processing goes here
            }
        } while (!g_bQuit);

        drv.done();
        delete pthProcMsg;

    }
    catch (CGEMErr& GErr) 
    {
        std::cerr << GErr.what() << std::endl;
        iRet = ERR_EXCEP;
    }
                
    return iRet;
}
