//*****************************************************************************
//
//  Revision Information:
//
//-----------------------------------------------------------------------------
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
//  $Workfile:      GemHost.cpp $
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
//  Description:    implementation of the CGemHost class.
//
//-----------------------------------------------------------------------------

// GemHost.cpp: implementation of the CGemHost class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"

#include "FASIM.h"
#include "MainFrm.h"

#include "GemHost.h"
#include "defs.h"
#include "SMLMsg.h"

#ifdef DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//#pragma warning(disable:4786)
#pragma warning(disable:4251)


//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

unsigned int CGemHost::m_Count = 0;

CGemHost::CGemHost(const char* pszRTConfigPath,
                   CHSMSDevice::INIT_DATA_PARAMS idp)
{
    m_DeviceID = idp.ID;
    m_ID = m_Count;
    m_Count++;
    
    m_EquipInfo.m_bLinkState = false;
    m_EquipInfo.m_Description = "";

    //Set runtime path
    m_strRTConfigPath = pszRTConfigPath;

    fprintf(stdout, "Initializing HSMS driver...\n");
    try 
    {
        m_pDrv = new CHSMSDevice(idp, this);
    }
    catch (CHSMSDevice::CPortListeningException)
    {
        fprintf(stderr, "HSMS driver TCP/IP port %d listening error!\n"
                        "Make sure that another running application "
                        "is not configured for this port\n", idp.Port);
        throw GemHostError::hsmsdriver_error();
    }
    catch (CHSMSDevice::CDataInitMemoryAllocException)
    {
        fprintf(stderr, "HSMS driver memory allocation error!\n");
        throw GemHostError::hsmsdriver_error();
    }
    catch (...)
    {
        fprintf(stderr, "HSMS driver parameters error.\n"
                        "Check %s\\proto.ini file!\n",
                pszRTConfigPath);
        throw GemHostError::hsmsdriver_error();
    }

    //setting m_MsgBufferLen member
    m_MsgBufferLen = idp.init_data_buf_size;
}

CGemHost::~CGemHost()
{

    LIST_THREAD::iterator iter1;
    for(iter1 = m_ThreadsList.begin(); iter1 != m_ThreadsList.end(); iter1++)
    {
        CAThread* pThread = (*iter1);
        DWORD dwResult = pThread->Lock(MAX_THREAD_WAIT_TIME);
        switch (dwResult)
        {
            case WAIT_TIMEOUT:
            {
                pThread->Terminate(7);
            }
            break;
        }
        delete pThread;
    }

    delete m_pDrv;
    
}


//HSMS driver callback functions
bool CGemHost::Dispatch(char* pBuf, unsigned int nBufferSize)
{
    bool bRet = false;
    SECS_BIT  WBit      = CSECSMsg::GetWBit((SECS_POSITION)pBuf);
    SECS_BYTE Stream    = CSECSMsg::GetStream((SECS_POSITION)pBuf);
    SECS_BYTE Function  = CSECSMsg::GetFunction((SECS_POSITION)pBuf);
    SECS_TICKET nTicket = CSECSMsg::GetTicket((SECS_POSITION)pBuf);
    
    char buf[MAX_MSG_LEN];
    bool bIsDispatchable = false;

    if (Function % 2 == 0)
    {
        if (EraseTicket(nTicket))
            bIsDispatchable = true;
    }
    else
    {
        bIsDispatchable = true;
    }
    
    if (bIsDispatchable)
    {
        Text_Type text_type = text_in_s;
        COLORREF rcColour = COLOR_IN_S;
        if (Function % 2 == 0)
        {
            //Message, ticket and message number diagnostic
            sprintf(buf, "<-- S%dF%d (%d)\n", 
                        Stream, Function, nTicket);
        }
        else
        {
            text_type = text_in_p;
            rcColour = COLOR_IN_P;
            //Message, ticket and message number diagnostic
            sprintf(buf, "<-- S%dF%d %s (%d)\n", 
                  Stream, Function, (WBit) ? "W":" ", nTicket);
        }

        CTXTMsgInfo* pCTXTMsgInfo = CreateTXTMsgInfo(buf, text_type, true);
        AddTextToLog(pCTXTMsgInfo, rcColour);

        GemHostPM* pGemPM = new GemHostPM;
        if (pGemPM)
        {   
            //pGemPM will be deleted in called thread
            pGemPM->pBuf = (char*)pBuf;
            pGemPM->pGem = this;
            pGemPM->nBufSize = nBufferSize;

            if (BeginThread((PTHREAD_START)ProcessMsgThread, (void*)pGemPM))
                bRet = true;
        }
    }
    return bRet;
}

bool CGemHost::Dispatch(char* pBuf)
{
    return Dispatch(pBuf, m_pDrv->GetInitialDataParams().init_data_buf_size);
}


void CGemHost::ErrorNotify(eHSMSERRORS error, UINT nTicket)
{
    char buf[MAX_MSG_LEN];
    Text_Type text_type;
    if (error == SIC || error == SEP)
    {
        if(m_pDrv->GetState() == SELECTED)
        {
            text_type = text_diagnos;
            sprintf(buf, "HSMS: drop the TCP/IP connection or separate\n");
            CTXTMsgInfo* pCTXTMsgInfo = CreateTXTMsgInfo(buf, text_type, false);
            AddTextToLog(pCTXTMsgInfo, COLOR_ERROR);

            //reset equip info structure
            m_EquipInfo.m_bLinkState = false;
            m_EquipInfo.m_Description = "";
        }
        
    }
    else if (error == REPTO)
    {
        text_type = text_diagnos;
        sprintf(buf, "HSMS error: "
                     "reply timeout exceeds, ticket %d: \n", nTicket);
        CTXTMsgInfo* pCTXTMsgInfo = CreateTXTMsgInfo(buf, text_type, false);
        AddTextToLog(pCTXTMsgInfo, COLOR_ERROR);

        m_pDrv->DropTicket(nTicket);

        char buf[MAX_MSG_LEN];
        sprintf(buf, "Dropping ticket: %d\n",  nTicket);
        pCTXTMsgInfo = CreateTXTMsgInfo(buf, text_type, true);
        AddTextToLog(pCTXTMsgInfo, COLOR_ERROR);
        
        EraseTicket(nTicket);
    }
}

//  private:    ///////////////////////////////////////////////////////////////
//  bool CGemHost::EraseTicket(unsigned int nTicket)
//
//  Description         Erase Ticket number from TICKET_LIST ticket list
//                      if reply timeout is exceeded or even function
//                      is received.
//
//  Arguments:  IN      unsigned int nTicket - 
//                      The numbet of ticket
//
//              OUT     N/A                   
//
//  Return Value:       bool: true if the ticket is removed from list of
//                      tickets and false otherwise
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
bool CGemHost::EraseTicket(unsigned int nTicket)
{
    bool bTicketIsErased = false;
    TICKET_LIST::iterator iter;
    for (iter = m_Tickets.begin(); iter != m_Tickets.end(); iter++)
    {
        if (*iter == nTicket)
        {
            bTicketIsErased = true;
            mutTicket.Lock();
            iter = m_Tickets.erase(iter);
            mutTicket.Unlock();
            break;
        }
    }
    return bTicketIsErased;
}

bool CGemHost::GetMsgBack(char* ptr_send_data, UINT nBytesSend)
{
    //currently do nothing
    bool bRet = true;
    return bRet;
}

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
void  CGemHost::MsgDeliveryNotify(unsigned int nTicket, char Stream,
                                  char Function, const char* msg)
{    
}

void CGemHost::MsgProcessError(eGEMERRORS error,
                               char* pBuf)
{
    char buf[MAX_MSG_LEN];
    switch (error)
    {
    case SYSERROR:
        sprintf(buf, "Error: system error\n");
        break;
    case MSGLENERROR:
        sprintf(buf, "Error: message length error\n");
        break;
    case MSGFORMATERROR:
        sprintf(buf, "Error: message format error\n");
        break;
    case MSGUNKNOWNFUNCTION:
        sprintf(buf, "Error: unrecognized function type\n");
        break;
    default:
        sprintf(buf, "Error: unknown error\n");
        break;
    }
    
    Text_Type text_type = text_diagnos;
    CTXTMsgInfo* pCTXTMsgInfo = CreateTXTMsgInfo(buf, text_type, false);
    AddTextToLog(pCTXTMsgInfo, COLOR_ERROR);
}

///////////////////////////////////////////////////////////////////////////////
//  unsigned int CGemHost::GetDeviceID(void)
//
//
///////////////////////////////////////////////////////////////////////////////
unsigned int CGemHost::GetDeviceID(void)
{
    return m_DeviceID;
}

equip_info* CGemHost::GetEquipInfo()
{
    return &m_EquipInfo;
}

///////////////////////////////////////////////////////////////////////////////
//  bool CGemHost::AddTextToLog(const char* pchMsg, COLORREF dwColour)
//
//  Description     Add text to Session Log.
//
//  Arguments:  IN      const char* pchMsg - 
//
//                      COLORREF dwColour - 
//
//
//              OUT     N/A                   
//
//  Return Value:       N/A
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
//bool CGemHost::AddTextToLog(const char* pchMsg, COLORREF dwColour)
bool CGemHost::AddTextToLog(const CTXTMsgInfo* pCTXTMsgInfo, COLORREF dwColour)
{
    bool bRet = true;
    SendMessage(AfxGetApp()->GetMainWnd()->m_hWnd, 
            WM_ADD_TEXT_TO_LOG, dwColour, (LPARAM)pCTXTMsgInfo);//pchMsg);
    return bRet;
}
/////////////////


// private ////////////////////////////////////////////////////////////////////
//  void CGemHost::AddSMLtoLog(CSECSMsg* pSECSMsg,
//                        char* pSMLMessage,
//                        Msg_Direction msg_direction,
//                        bool bIsSuccess,
//                        COLORREF crColour)
//
//          CSECSMsg* pSECSMsg -
//
//          char* pSMLMessage -
//
//          Msg_Direction msg_direction -
//          Indicates the message direction. Possible values:
//               Primary_in     - It is Received Primary message,
//               Secondary_in   - It is Received Secondary message,
//               Primary_out    - It is sent Primary message,
//               Secondary_out  - It is sent Secondary message.
//
//          bool bIsSuccess -
//
//          COLORREF crColour -
////////////////////////////////////////////////////////////////////////////////
void CGemHost::AddSMLToLog(CSMLMsgInfo* pCSMLMsgInfo,COLORREF crColour)
{
    PostMessage(AfxGetApp()->GetMainWnd()->m_hWnd, 
        WM_ADD_SML_TO_LOG, (WPARAM)crColour, (LPARAM)pCSMLMsgInfo);
}

/*
void CGemHost::deleteCSMLMsgInfo(CSMLMsgInfo* pCSMLMsgInfo)
{
    delete pCSMLMsgInfo;
}
*/
   
void CGemHost::PostSendMsg(CSECSMsg& secsMsg)
{
    int nTicket = secsMsg.GetTicket();
    m_pDrv->DropTicket(nTicket);
}


bool CGemHost::ProcessSMLError(char* pSML, SECSError::SML_error& E)
{
    char buf[MAX_MSG_LEN];
    char* pCRr = strchr(pSML,'\r');
    char* pCRn = strchr(pSML,'\n');
    char* pCR = NULL;
    if ( pCRr && pCRn)
        pCR = (pCRr < pCRn)? pCRr :pCRn;
    else
        pCR = (pCRr)? pCRr : pCRn;
    int nLen = (pCR)? (pCR - pSML) : 10;

    sprintf(buf, "--> %.*s ...  %s%s%s", 
                nLen, pSML, E.ExBaseDescription(), E.ExDescription(),
                        E.ExAdditionalDescription());
    COLORREF rcColour = COLOR_ERROR;

    Text_Type text_type = text_out_s;
    CTXTMsgInfo* pCTXTMsgInfo = CreateTXTMsgInfo(buf, text_type, false);
    AddTextToLog(pCTXTMsgInfo, rcColour);

    CTXTMsgInfo* pCTXTMsgInfo2 = CreateTXTMsgInfo(pSML, text_type, false);
    AddTextToLog(pCTXTMsgInfo2, rcColour);

    return false;
}

bool CGemHost::ProcessSECSError(SECSError::SECS_error& E)
{
    const char* pExBaseDescription = E.ExBaseDescription();
    const char* pExDescription = E.ExDescription();
    size_t nLen = strlen(pExBaseDescription) + strlen(pExDescription);
    char* buf = new char[5 + nLen + 1];

    sprintf(buf, "--> %s %s", 
                    E.ExBaseDescription(), E.ExDescription());
    
    COLORREF rcColour = COLOR_ERROR;
    Text_Type text_type = text_out_s;    
    CTXTMsgInfo* pCTXTMsgInfo = CreateTXTMsgInfo(buf, text_type, false);
    AddTextToLog(pCTXTMsgInfo, rcColour);
    delete[] buf;
    return false;
}




void CGemHost::TicketNotify(unsigned int nTicket, int bSynch)
{

}

CAThread* CGemHost::BeginThread(PTHREAD_START pThreadFunction,
                                void* pThreadParam)
{
    CAThread* pThread = NULL;
    try
    {
        //do thread list compression
        m_mThreadProtect.Lock();
        LIST_THREAD::iterator iter;
        for(iter = m_ThreadsList.begin(); iter != m_ThreadsList.end(); iter++)
        {
            CAThread* pThread = (*iter);
            if (pThread->IsFinished())
            {
                delete pThread;
                iter = m_ThreadsList.erase(iter);
            }
        }
        pThread = new CAThread(pThreadFunction, pThreadParam);
        m_ThreadsList.push_back(pThread);
        m_mThreadProtect.Unlock();
    }
    catch(...)
    {
        fprintf(stderr, "Error "
                        "while trying to start the thread in BeginThread!\n");
    }

    return pThread;
}

//  private:    ////////////////////////////////////////////////////////////////
//  unsigned long CGemHost::ProcessMsgThread(void* pvParam)
//
//  Description:        SECS - SML message processing function
//
//  Arguments:  IN      void* pvParam -
//
//              OUT     N/A                   
//
//  Return Value:       N/A
//
//  Comments:           N/A
//
////////////////////////////////////////////////////////////////////////////////
unsigned long CGemHost::ProcessMsgThread(void* pvParam)
{
    GemHostPM* pGemPM = (GemHostPM*)pvParam;
    
    char*  pBuf = pGemPM->pBuf;
    CGemHost*  pGem = pGemPM->pGem;
    unsigned int nBufferSize = pGemPM->nBufSize;

    char MHEAD[10];
    memcpy(MHEAD, pBuf, 10);

    bool bRet = false;

    try
    {
        //creating CSECSMsg object from given pBuf
        CSECSMsg secsMsg((SECS_BYTE*)pBuf, nBufferSize);

        SECS_BYTE S = secsMsg.GetStream();
        SECS_BYTE F = secsMsg.GetFunction();

        if (S == 9)
            bRet = true;
        else
        {
            bRet = pGem->ProcessSECSMsg(secsMsg);
        }
    //    {
    //        pGem->MsgProcessError(CDrvMgr::MSGUNKNOWNFUNCTION, MHEAD);
    //        bRet = true;
    //    }
    }
    catch (SECSError::SECS_size_error& E)
    {
        pGem->MsgProcessError(CDrvMgr::MSGLENERROR, MHEAD);
        pGem->ProcessSECSError(E);
        bRet = true;
    }
    catch (SECSError::illegal_data_item_error& E)
    {
        pGem->MsgProcessError(CDrvMgr::MSGFORMATERROR, MHEAD);
        pGem->ProcessSECSError(E);
        bRet = true;
    }
    catch (SECSError::SECS_error& E)
    {
        CDrvMgr::eGEMERRORS UNKNOWNERROR = (CDrvMgr::eGEMERRORS)5;
        pGem->MsgProcessError(UNKNOWNERROR, MHEAD);
        pGem->ProcessSECSError(E);
        bRet = true;
    }
    catch(...)
    {
        pGem->MsgProcessError(CDrvMgr::SYSERROR, MHEAD);
        bRet = true;
    }

    if (!bRet)
    {
        pGem->MsgProcessError(CDrvMgr::MSGFORMATERROR, MHEAD);
    }

    delete pGemPM;
    return 0;
}

///////////////////////////////////////////////////////////////////////////////
//  bool CGemHost::ProcessSECSMsg(CSECSMsg& secsMsg)
//
//  Description         Received message processing
//
//  Arguments:  IN      CSECSMsg& secsMsg -
//                      Received SECS message as CSECSMsg object.
//
//              OUT     N/A                   
//
//  Return Value:       bool Processing result indicator.
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
bool CGemHost::ProcessSECSMsg(CSECSMsg& secsMsg)
{
    bool bRet = false;
    SECS_BYTE* pBuf = secsMsg.GetHeader();
    char MHEAD[10];
    memcpy(MHEAD, pBuf, 10);

    // Generate Message information and add to log.
    Msg_Direction  msg_type = Primary_in;    
    COLORREF rcColour = COLOR_IN_P;
    if ( secsMsg.GetFunction() %2 == 0 )
    {
        rcColour = COLOR_IN_S;
        msg_type = Secondary_in;
    }

    CSMLMsgInfo* pCSMLMsgInfo = CreateSMLMsgInfo(&secsMsg, msg_type, true);
    AddSMLToLog(pCSMLMsgInfo, rcColour);

    if (secsMsg.GetWBit())
    {
        MSGID msgID = secsMsg.GetMsgId();
        if (msgID)
        {
            MSGID ResponseMsgID = msgID + 1;
            CFASimApp* pFASIMApp = (CFASimApp*)AfxGetApp();
            std::string sResponse = pFASIMApp->m_pHostCfg->GetSMLbyID(ResponseMsgID);
            char* pSMLResponse = (char*)sResponse.c_str();
            bRet = SendResponseSMLMsg(pSMLResponse, secsMsg);
        }
        else
        {
            MsgProcessError(CDrvMgr::MSGUNKNOWNFUNCTION, MHEAD);
            bRet = true;
        }
    }
    else
    {
        PostSendMsg(secsMsg);
        bRet = true;
    }

    return bRet;
}



// Send Reply SML Message
/**
* Send Secondary Message
*
* @param pSML A pointer to the Reply SML message buffer.
*
* @param secsMsg A reference to an CSECSMsg object of the received 
* SECS message.
*/
bool CGemHost::SendResponseSMLMsg(char* pSML, CSECSMsg& secsMsg)
{
    unsigned int nBufferSize = secsMsg.GetBufferMaxLength();
    SECS_BYTE* pMsg = secsMsg.GetBuffer();
    bool bRet = false;
    try
    {
        CSMLMsg aSMLMsg(pSML, pMsg, nBufferSize);

        CSECSMsg* pSECSMsg = aSMLMsg.GetSECSMessage();

        bRet = SendMsg(pSECSMsg);
    }
    catch(SECSError::SML_error& E)
    {
        bRet = ProcessSMLError(pSML,E);
    }
    return bRet;
}

// Send Primary SML Message
/**
* Send Primary SML Message
*
* @param pSML A pointer to the SML message buffer.
*
* @param nTicket A pointer to the message ticket vulue buffer.
*
* @return true if 
*/
bool CGemHost::SendSMLMsg(char* pSML, unsigned int* pTicket)
{
#ifdef HSMS_LINUX 
    unsigned int nBufferSize = 0;
    SECS_BYTE* pMsg = (SECS_BYTE*)m_pDrv->GetNextFreeMsgBuf(&nBufferSize);
#else 
    unsigned int nBufferSize = 
        m_pDrv->GetInitialDataParams().init_data_buf_size;
    SECS_BYTE* pMsg = (SECS_BYTE*)m_pDrv->GetNextFreeMsgBuf();
#endif
    
    CSMLMsg* pSMLMsg = NULL;
    bool bError = false;
    try
    {
        pSMLMsg = new CSMLMsg(pSML, pMsg, nBufferSize);
    }
    catch(SECSError::SML_error& E)
    {
        ProcessSMLError(pSML,E);
        bError = true;
    }
    if (bError)
    {
        m_pDrv->GetVectorItemBack((char*)pMsg, nBufferSize);
        return false;
    }
    
    CSECSMsg* pSECSMsg = pSMLMsg->GetSECSMessage();
    if (pTicket)
    {
        pSECSMsg->SetTicket(*pTicket);
    }
    bool bRet = SendMsg(pSECSMsg, pTicket);
    delete pSMLMsg;
    return bRet;
}

bool CGemHost::SendMsg(CSECSMsg* pSECSMsg, unsigned int* pTicket)
{
    bool bRet = false;
    
    SECS_BYTE S = pSECSMsg->GetStream();
    SECS_BYTE F = pSECSMsg->GetFunction();
    SECS_BIT  W = pSECSMsg->GetWBit();
    unsigned int nTicket = 0;

    CSECSMsg copySECSMsg(pSECSMsg);

#ifdef HSMS_LINUX
    BOOL bIsSent = m_pDrv->SendSECSMessage((char*)pSECSMsg->GetBuffer(), 
                                            pSECSMsg->GetLength(), 
                                            pSECSMsg->GetBufferMaxLength(),
                                            &nTicket);
#else
    BOOL bIsSent = m_pDrv->SendSECSMessage((char*)pSECSMsg->GetBuffer(), 
                                            pSECSMsg->GetLength(), 
                                            &nTicket);
#endif

    bRet = (bIsSent != 0);
    char buf[MAX_MSG_LEN];
    if (bRet)
    {
        if (F % 2 != 0 && W)
            sprintf(buf, "--> S%dF%d %s (%d)\n", S, F, 
                           (W) ? "W":" ", nTicket);
        else
            sprintf(buf, "--> S%dF%d (%d)\n", S, F, nTicket);

        //return the ticket if requested
        if (pTicket)
            *pTicket = nTicket;
    }
    else
    {
        sprintf(buf, "--> S%dF%d unsuccesful\n", S, F, nTicket);
    }

    if (F % 2 != 0 && bIsSent && W)
    {
        //storing tickets only for primary messages with reply bit set
        mutTicket.Lock();
        m_Tickets.push_back(nTicket);
        mutTicket.Unlock();
    }

    Text_Type text_type = text_out_p;
    Msg_Direction  msg_type = Primary_out;
    COLORREF rcColour = COLOR_OUT_P;
                        //    if ( pSECSMsg->GetFunction() %2 == 0 )
    if ( F %2 == 0 )
    {
        rcColour = COLOR_OUT_S;
        msg_type = Secondary_out;
        text_type = text_out_s;
    }
    
    if ( !bRet )
        rcColour = COLOR_UNSUCCESS;
    
    CTXTMsgInfo* pCTXTMsgInfo = CreateTXTMsgInfo(buf, text_type, bRet);
    AddTextToLog(pCTXTMsgInfo, rcColour);

    // Generate Message information and add to log.
    copySECSMsg.SetTicket(nTicket);
    CSMLMsgInfo* pCSMLMsgInfo = CreateSMLMsgInfo(&copySECSMsg, msg_type, bRet);
    AddSMLToLog(pCSMLMsgInfo,rcColour);

    return bRet;
}


///////////////////////////////////////////////////////////////////////////////
//  CSMLMsgInfo* CGemHost::CreateSMLMsgInfo(CSECSMsg* pSECSMsg,
//                      Msg_Direction msg_direction,
//                      bool bIsSuccess)
//
//  Description:        Create CSMLMsgInfo object for SECS Message information 
//                      to add its to log.
//
//  Arguments:  IN      CSECSMsg* pSECSMsg -
//                      An pointer to the existing CSECSMsg object to be got 
//                      information.
//
//                      Msg_Direction msg_direction -
//                      Indicates the message direction. Possible values:
//                      Input          - It is Received message,
//                      Output         - It is Sent message,
//                      Primary_in     - It is Received Primary message,
//                      Secondary_in   - It is Received Secondary message,
//                      Primary_out    - It is sent Primary message,
//                      Secondary_out  - It is sent Secondary message.
//
//                      bool bIsSuccess -
//                      The indicator of the message recipience or sending 
//                      success.
//
//              OUT     N/A                   
//
//  Return Value:       CSMLMsgInfo*: A pointer to the CSMLMsgInfo object
//                      which keeps SECS Message information to add it to log.
//
//  Comments:           Create CSMLMsgInfo object for SECS Message.
//
///////////////////////////////////////////////////////////////////////////////
CSMLMsgInfo* CGemHost::CreateSMLMsgInfo(CSECSMsg* pSECSMsg,
                      Msg_Direction msg_direction,
                      bool bIsSuccess)
{
    CSMLMsgInfo* pCSMLMsgInfo = new CSMLMsgInfo;
    if (!pCSMLMsgInfo)
        return NULL;

    pCSMLMsgInfo->m_dwTicket = pSECSMsg->GetTicket();
    pCSMLMsgInfo->m_bDirection = (BYTE)msg_direction;
    pCSMLMsgInfo->m_hEquipment = m_ID;
    pCSMLMsgInfo->m_ucStream = pSECSMsg->GetStream();
    pCSMLMsgInfo->m_ucFunction = pSECSMsg->GetFunction();
    pCSMLMsgInfo->m_bWFlag = (pSECSMsg->GetWBit() > 0 );
    
    CSMLMsg aSMLMsg(pSECSMsg);
    char* pSMLMessage = aSMLMsg.GetSMLMessage();
    size_t nLength = strlen(pSMLMessage);
    pCSMLMsgInfo->m_pszSMLText = new char[nLength + 1];
    strcpy(pCSMLMsgInfo->m_pszSMLText,pSMLMessage);
    pCSMLMsgInfo->m_pszSMLText[nLength] = '\0';
    
    pCSMLMsgInfo->m_success = bIsSuccess;

    return pCSMLMsgInfo;
}

///////////////////////////////////////////////////////////////////////////////
//  void CGemHost::deleteCSMLMsgInfo(CSMLMsgInfo* pCSMLMsgInfo)
//
//  Description:        Deletes CSMLMsgInfo object of SECS Message information.
//
//  Arguments:  IN      N/A
//
//              OUT     CSMLMsgInfo* pCSMLMsgInfo - 
//                      A pointer to the CSMLMsgInfo object which keeps 
//                      SECS Message information.
//
//  Return Value:       N/A
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
void CGemHost::deleteCSMLMsgInfo(CSMLMsgInfo* pCSMLMsgInfo)
{
    delete[] pCSMLMsgInfo->m_pszSMLText;
    delete pCSMLMsgInfo;
}
///////////////////////////////////////////////////////////////////////////////
//  CSMLMsgInfo* CGemHost::CreateTXTMsgInfo(char* pTXTMsg)
//
//  Description:        Create CSMLMsgInfo object for SECS Message information 
//                      to add its to log.
//
//  Arguments:  IN      CSECSMsg* pSECSMsg -
//                      An pointer to the existing CSECSMsg object to be got 
//                      information.
//
//                      Msg_Direction msg_direction -
//                      Indicates the message direction. Possible values:
//                      Input          - It is Received message,
//                      Output         - It is Sent message,
//                      Primary_in     - It is Received Primary message,
//                      Secondary_in   - It is Received Secondary message,
//                      Primary_out    - It is sent Primary message,
//                      Secondary_out  - It is sent Secondary message.
//
//                      bool bIsSuccess -
//                      The indicator of the message recipience or sending 
//                      success.
//
//              OUT     N/A                   
//
//  Return Value:       CSMLMsgInfo*: A pointer to the CSMLMsgInfo object
//                      which keeps SECS Message information to add it to log.
//
//  Comments:           Create CSMLMsgInfo object for SECS Message.
//
///////////////////////////////////////////////////////////////////////////////
CTXTMsgInfo* CGemHost::CreateTXTMsgInfo(char* pTXTMsg, 
                                        Text_Type text_type,
                                        bool bIsSuccess)
{
    CTXTMsgInfo* pCTXTMsgInfo = new CTXTMsgInfo;
    if (!pCTXTMsgInfo)
        return NULL;

    pCTXTMsgInfo->m_hEquipment = m_ID;
    
    pCTXTMsgInfo->m_uchType = (UCHAR)text_type;
    
    size_t nLength = strlen(pTXTMsg);
    pCTXTMsgInfo->m_pszText = new char[nLength + 1];
    strcpy(pCTXTMsgInfo->m_pszText, pTXTMsg);
    pCTXTMsgInfo->m_pszText[nLength] = '\0';
    
    pCTXTMsgInfo->m_success = bIsSuccess;

    return pCTXTMsgInfo;
}

///////////////////////////////////////////////////////////////////////////////
//  void CGemHost::deleteCTXTMsgInfo(CTXTMsgInfo* pCTXTMsgInfo)
//
//  Description:        Deletes CTXTMsgInfo object of SECS Message information.
//
//  Arguments:  IN      N/A
//
//              OUT     CSMLMsgInfo* pCSMLMsgInfo - 
//                      A pointer to the CSMLMsgInfo object which keeps 
//                      SECS Message information.
//
//  Return Value:       N/A
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
void CGemHost::deleteCTXTMsgInfo(CTXTMsgInfo* pCTXTMsgInfo)
{
    delete[] pCTXTMsgInfo->m_pszText;
    delete pCTXTMsgInfo;
}


