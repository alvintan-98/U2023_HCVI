//*****************************************************************************
//
//  Revision Information:
//
//  Date:           18/4/2007
//  Author:         Armen Margaryan
//  Comment:        Multiple changes concerning T3 timeout messages
//                  caused by wrong implementation of pthread condition 
//                  variables under Linux.
//
//  $Revision:      1 $
//  $Date:          01.12.03  14:52 $
//  $Author:        David Melikyan $
//
//*****************************************************************************
//
//  $Workfile:      HSMSDevice.cpp $
//
//-----------------------------------------------------------------------------
//
//  Copyright(c) Credence Systems Armenia, 2003
//
//  Version:        1
//
//  Date:           26/05/03
//
//  Author:         David Melikyan
//
//  Description:    Crossplatform transport level library, which provides 
//                  HOST<->EQUIPMENT interaction via connected TCP/IP sockets.
//                  Communication is implemented by a specific HSMS SECS-II 
//                  protocol. Look at the documentation for more details.
//                  Platforms: Windows 2000, Linux SuSE.
//-----------------------------------------------------------------------------

#include "HSMSDevice.h"
#include <sys/time.h>
#include <stdarg.h>
#include <assert.h>
#include <stdio.h>
#ifdef WIN32

// In Windows 1-st param. in socket(...) should be AF_INET, in Linux PF_INET.
// Actually PF_INET and AF_INET still have the same values in both OS, but who
// knows what can be in future, so we need to define AF_PF_INET, which will be
// AF_INET for Windows and PF_INET for Linux
#define AF_PF_INET AF_INET 

typedef int socklen_t;
/*
#define _CRTDBG_MAP_ALLOC
#include <crtdbg.h>
// this redefinition is done for detecting during debugging 
// possible memory leaks  caused by new in this library
#ifdef DEBUG
#define new new(_NORMAL_BLOCK, THIS_FILE, __LINE__)
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif
*/

#else
#include <signal.h>
#include <sys/socket.h>
#include <netdb.h>
#include <errno.h>
#include <unistd.h>
#define INVALID_SOCKET  (int)(-1)
#define AF_PF_INET PF_INET // in Linux 1-st param. in socket(...) should be PF_INET
extern int errno;
//int CHSMSDevice::m_nClassLoadCounter = 0;

#endif

namespace
{
    pthread_mutex_t g_hTraceAccessMutex;
}
//pthread_mutex_t CHSMSDevice::m_hTraceAccessMutex;
int CHSMSDevice::m_nClassLoadCounter = 0;

//char g_szMsgErr[100];

//#define DIAGOFF
#define STATETRACE
#define TIMETRACE

#ifdef WIN32

///////////////////////////////////////////////////////////////////////////////
//  BOOL APIENTRY DllMain(HANDLE hModule, 
//                       DWORD  ul_reason_for_call, 
//                       LPVOID lpReserved
//                     )
//
//  Description:        Entry point to Windows DLL application, as 
//                      implementation of HSMS driver for Windows.
//
//  Arguments:  IN      HANDLE hModule - Handle to the DLL module.
//                      
//                      DWORD ul_reason_for_call - Specifies a flag indicating
//                      why the DLL entry-point function is being called.
//                      
//                      LPVOID lpReserved - Specifies further aspects of DLL
//                      initialization and cleanup. 
//
//              OUT     N/A
//
//  Return Value:       TRUE
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
BOOL APIENTRY DllMain(HANDLE hModule, 
                       DWORD  ul_reason_for_call, 
                       LPVOID lpReserved
                    )
{
    switch (ul_reason_for_call)
    {
        case DLL_PROCESS_ATTACH:
            if(pthread_mutex_init(&g_hTraceAccessMutex, NULL))
                throw CHSMSDevice::CDataInitException();
            break;
        case DLL_THREAD_ATTACH:
            break;
        case DLL_THREAD_DETACH:
            break;
        case DLL_PROCESS_DETACH:
            pthread_mutex_destroy(&g_hTraceAccessMutex);
            break;
    }
    return TRUE;
}

#endif

///////////////////////////////////////////////////////////////////////////////
//  CHSMSDevice::CHSMSDevice(INIT_DATA_PARAMS idp, CDrvMgr* pDrv) 
//                          : m_initDP(idp), m_pDrv(pDrv)
//
//  Description:        Constructor of CHSMSDevice class
//
//  Arguments:  IN      INIT_DATA_PARAMS idp - data structure necessary for
//                      construction.
//                      
//                      CDrvMgr* pDrv        - the the pointer to CGem parent
//                      class object, which is actually CGem object itself.
//
//              OUT     N/A
//
//  Return Value:       N/A
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
CHSMSDevice::CHSMSDevice(INIT_DATA_PARAMS idp, CDrvMgr* pDrv) : m_initDP(idp),
m_cnTicketInc(4), m_pDrv(pDrv)
{
#ifndef WIN32
    signal(SIGPIPE, SIG_IGN);
#endif

    // initial data range checking
    if(m_initDP.device_type != DEVICE_EQUIPMENT && m_initDP.device_type != DEVICE_HOST)
        throw CDataInitException();

    if(m_initDP.init_data_vector_size < 3 || m_initDP.init_data_buf_size < 256 ||
        m_initDP.T3 < 1 || m_initDP.T3 > 120)
        throw CDataInitException();

    if(m_initDP.device_type == DEVICE_EQUIPMENT)        // DEVICE_EQUIPMENT case
    {
        if(m_initDP.equipment_data.T7 < 1 || m_initDP.equipment_data.T7 > 240)
            throw CDataInitException();
    }
    else if(m_initDP.host_data.CA < 1 || m_initDP.host_data.CA > 30  ||
            m_initDP.host_data.T6 < 1 || m_initDP.host_data.T6 > 240 ||
            m_initDP.host_data.T5 < 1 || m_initDP.host_data.T5 > 240) // DEVICE_HOST case
        throw CDataInitException();

    m_bInit                = FALSE;
    m_bQuit                = FALSE;
    m_bSpoolOn             = FALSE;
    m_bLogToDiagTool       = FALSE;
    m_bHost_TCP_connected  = FALSE;
    m_bLinkDisabled        = FALSE;

    m_phEventNotifySelTM_triggered   = NULL;
    m_phEventNotifySelTM   = NULL;
    m_phEventNotifyLT      = NULL;
            
    m_nCurUsedBufsVirtMem = 0;

    if(m_initDP.device_type == DEVICE_EQUIPMENT)
    {
        m_nTicketOdd =  1;
        m_nTicketEven = 2;
    }
    else
    {
        m_nTicketOdd =  3;
        m_nTicketEven = 4;
    }

//armargary
#ifdef WIN32
    m_hSendEvent = CreateEvent(NULL,FALSE,FALSE,NULL);
#else
    if(pthread_cond_init(&m_hSendEvent, NULL))
    {
        throw CDataInitException();
    }
#endif

    if(sem_init(&m_semaphore_send_init, 0, 0))
    {
        throw CDataInitException();
    }

    if(sem_init(&m_semaphore_read_init, 0, 0))
    {
        throw CDataInitException();
    }


#ifdef WIN32
    m_hWaitConnectEvent = CreateEvent(NULL,FALSE,FALSE,NULL);
#else
    if(pthread_cond_init(&m_hWaitConnectEvent, NULL))
    {
        throw CDataInitException();
    }

    //if(m_nClassLoadCounter++ == 0)
    if(m_nClassLoadCounter == 0)
    {
        if(pthread_mutex_init(&g_hTraceAccessMutex, NULL))
            throw CDataInitException();
    }
#endif

    m_nClassLoadCounter++;
    
    if(pthread_mutex_init(&m_hSendMutex, NULL))
        throw CDataInitException();
    if(pthread_mutex_init(&m_hVectorAccessMutex, NULL))
        throw CDataInitException();
    if(pthread_mutex_init(&m_hDequeAccessMutex, NULL))
        throw CDataInitException();
    if(pthread_mutex_init(&m_hWaitErrorDequeAccessMutex, NULL))
        throw CDataInitException();
    if(pthread_mutex_init(&m_hDequeOperationsMutex, NULL))
        throw CDataInitException();
    if(pthread_mutex_init(&m_hMapPtrsUsedMutex, NULL))
        throw CDataInitException();
    if(pthread_mutex_init(&m_hMapTimerUsedMutex, NULL))
        throw CDataInitException();
    if(pthread_mutex_init(&m_hWaitMutex, NULL))
        throw CDataInitException();

    //amargary
    if(pthread_mutex_init(&m_hMutexLT, NULL))
        throw CDataInitException();

    if(!InitializeDataVector())
    {
        FreeDataVectorBufs();
        throw CDataInitMemoryAllocException();
    }

    if(!StartListeningConnecting())
    {
        FreeDataVectorBufs();
        throw CPortListeningException();
    }
}

///////////////////////////////////////////////////////////////////////////////
//  CHSMSDevice::~CHSMSDevice()
//  Description:        Destructor of CHSMSDevice class
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       N/A
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
CHSMSDevice::~CHSMSDevice()
{
    int* status;
    m_bQuit = TRUE;

    if(m_bInit)
    {
        if(m_phEventNotifySelTM)
        {
#ifdef WIN32
            if(SetEvent(m_phEventNotifySelTM) == FALSE)
                TRACE_MSG(this,"SetEvent error!\n");
#else
            if(pthread_cond_signal(m_phEventNotifySelTM))
                PERROR("Cond signal error");
#endif
            m_phEventNotifySelTM_triggered = NULL;
            m_phEventNotifySelTM = NULL;
        }

        if(m_phEventNotifyLT)
        {
#ifdef WIN32
            SetEvent(m_phEventNotifyLT);
            CloseHandle(m_phEventNotifyLT);
#else
            pthread_cond_signal(m_phEventNotifyLT);

            //amargary
            pthread_join(m_hLTThread, NULL);
            
            pthread_cond_destroy(m_phEventNotifyLT);
            delete m_phEventNotifyLT;

#endif
            m_phEventNotifyLT = NULL;
        }

        SetWaitConnectEvent();
        
        if(m_ControlState.GetState() == NOT_CONNECTED || m_ControlState.GetState() == NOT_SELECTED)
        {
            EmptySendQueue();

//amargary
#ifdef WIN32
            if(SetEvent(m_hSendEvent) == FALSE)
                TRACE_MSG(this,"SetEvent error!\n");
#else

            if(pthread_cond_signal(&m_hSendEvent))
                PERROR("Error in pthread_cond_signal");
#endif

            if(m_ControlState.GetState() == NOT_CONNECTED)
            {
                if(CloseSocket(m_sConnectListen))
                    PERROR("Failed to close the socket m_sConnectListen");
            }
            else
            {
                if(CloseSocket(m_sCurAcceptSocket))
                    PERROR("Failed to close the socket m_sCurAcceptSocket");
            }

            if(m_initDP.device_type == DEVICE_EQUIPMENT)
            {
#ifdef WIN32
                if(pthread_join(m_hReceiveThread, (void**) &status))
                    PERROR("Error joining Receive thread");
#else
                if(pthread_cancel(m_hReceiveThread))
                    PERROR("Error in pthread_cancel");
#endif
            }
            else
            {   
                if(pthread_join(m_hReceiveThread, (void**) &status))
                    PERROR("Error joining Receive thread");
            }

            if(pthread_join(m_hSendThread, (void**) &status))
                PERROR("Error joining Send thread");
        }
        else
        {
            if(m_initDP.device_type == DEVICE_EQUIPMENT)
            {
                SendSeparateReq();
            }
            else //if(m_initDP.device_type == DEVICE_HOST)
            {
                SendDeselectRequest();
            }

#ifdef WIN32
            if(CloseSocket(m_sCurAcceptSocket))
                PERROR("Failed to close the socket m_sCurAcceptSocket");
#endif

            if(pthread_join(m_hSendThread, (void**) &status))
                PERROR("Error joining Send thread");

            if(pthread_join(m_hReceiveThread, (void**) &status))
                PERROR("Error joining Receive thread");

#ifndef WIN32
            if(CloseSocket(m_sCurAcceptSocket))
                PERROR("Failed to close the socket m_sCurAcceptSocket");
#endif
        }
    
#ifdef WIN32
        WSACleanup();
#endif
    }

    FreeTimerMapUsedPtrs();
    FreeMapUsedPtrs();
    FreeDataVectorBufs();

    sem_destroy(&m_semaphore_send_init);
    sem_destroy(&m_semaphore_read_init);

//amargary
#ifdef WIN32
    CloseHandle(m_hSendEvent);
#else
    pthread_cond_destroy(&m_hSendEvent);
#endif

    pthread_mutex_destroy(&m_hSendMutex);
    pthread_mutex_destroy(&m_hVectorAccessMutex);
    pthread_mutex_destroy(&m_hDequeAccessMutex);
    pthread_mutex_destroy(&m_hWaitErrorDequeAccessMutex);
    pthread_mutex_destroy(&m_hDequeOperationsMutex);
    pthread_mutex_destroy(&m_hMapPtrsUsedMutex);
    pthread_mutex_destroy(&m_hMapTimerUsedMutex);
    pthread_mutex_destroy(&m_hWaitMutex);

    //amargary
    pthread_mutex_destroy(&m_hMutexLT);

    if(--m_nClassLoadCounter == 0)
    {
#ifdef WIN32
    //_CrtDumpMemoryLeaks();
#else
//  if(--m_nClassLoadCounter == 0)
        pthread_mutex_destroy(&g_hTraceAccessMutex);
#endif
    }
}

///////////////////////////////////////////////////////////////////////////////
//  BOOL CHSMSDevice::InitializeDataVector()
//
//  Description:        Initializes the m_data_vector, creates the number of
//                      buffers of some size and adds them to m_data_vector
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       TRUE if successed, else FALSE
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
BOOL CHSMSDevice::InitializeDataVector()
{
    for(UINT i = 0; i < m_initDP.init_data_vector_size; i++)
    {
        char* data_ptr = (char*) malloc(m_initDP.init_data_buf_size);

        if(data_ptr == NULL)
            return FALSE;

        m_data_vector.push_back(data_ptr);
        
        m_nCurUsedBufsVirtMem += m_initDP.init_data_buf_size;
    }

    return TRUE;
}

///////////////////////////////////////////////////////////////////////////////
//  void CHSMSDevice::FreeDataVectorBufs()
//
//  Description:        Frees the allocated buffers from m_data_vector
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       N/A
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
void CHSMSDevice::FreeDataVectorBufs()
{
    for(UINT i = 0; i < m_data_vector.size(); i++)
    {
        char* data_buf = m_data_vector[i];
        free(data_buf);
    }
}

///////////////////////////////////////////////////////////////////////////////
//  void *CHSMSDevice::AcceptConnectReadThread(void *param)
//
//  Description:        This thread is used for receiving messages from 
//                      HOST/EQUIPMENT via connected TCP/IP socket and passing
//                      the received messages to CGem if it's a data message or
//                      to HSMS handler functions if it's a control message
//                      like SELECT or LINKTEST
//
//  Arguments:  IN      void* param - pointer to CHSMSDevice object
//
//              OUT     N/A
//
//  Return Value:       NULL
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
void *CHSMSDevice::AcceptConnectReadThread(void *param)
{
    CHSMSDevice* pHSMSDevice = (CHSMSDevice*) param;
    assert(pHSMSDevice != NULL);
    
    BOOL bQuitRead = FALSE;

    pHSMSDevice->NotifyOfThreadCreation(&pHSMSDevice->m_semaphore_read_init);
    
    while (bQuitRead == FALSE)
    {
        int result;
        pthread_setcancelstate(PTHREAD_CANCEL_ENABLE, NULL);

        if((result = select(pHSMSDevice->m_MaxFD + 1, &pHSMSDevice->m_fd_read,
                    &pHSMSDevice->m_fd_write, &pHSMSDevice->m_fd_except, NULL)) > 0)
        {
            pthread_setcancelstate(PTHREAD_CANCEL_DISABLE, NULL);

            // processing messages for NOT CONNECTED state
            if(pHSMSDevice->m_ControlState.GetState(true) == NOT_CONNECTED)
            {
                if(pHSMSDevice->m_initDP.device_type == DEVICE_HOST)
                {
#ifdef WIN32
					//amargary: 17.01.2006 : host disable/enable link
                    if(pHSMSDevice->m_bLinkDisabled == TRUE)
                    {
                        Sleep(10);
                        continue;
                    }
                    if(FD_ISSET(pHSMSDevice->m_sConnectListen, &pHSMSDevice->m_fd_except))
                    {
                        if(!pHSMSDevice->m_bHost_TCP_connected)
                        {
                            TRACE_MSG(pHSMSDevice,"Waiting T5(%d) seconds before next attempt.\n",
                                        pHSMSDevice->m_initDP.host_data.T5);

                            if(pHSMSDevice->WaitT5()== FALSE)
                                break;

                            TRACE_MSG(pHSMSDevice, "Sending TCP/IP Connect to %s\n", pHSMSDevice->m_szAddrConnected);

                            int ret = connect(pHSMSDevice->m_sConnectListen,
                                            (struct sockaddr*) &pHSMSDevice->m_InternetAddr,
                                            sizeof(pHSMSDevice->m_InternetAddr));

                            if(ret == 0)
                            {
                                // Resetting this value for further use after conn. close
                                pHSMSDevice->m_bHost_TCP_connected = FALSE;
                                pHSMSDevice->m_sCurAcceptSocket = pHSMSDevice->m_sConnectListen;

                                FD_CLR(pHSMSDevice->m_sConnectListen, &pHSMSDevice->m_fd_except);
                                FD_CLR(pHSMSDevice->m_sConnectListen, &pHSMSDevice->m_fd_read);
                                //FD_CLR(pHSMSDevice->m_sConnectListen, &pHSMSDevice->m_fd_write);
                                FD_SET(pHSMSDevice->m_sCurAcceptSocket, &pHSMSDevice->m_fd_read);

                                pHSMSDevice->m_MaxFD = pHSMSDevice->m_sCurAcceptSocket;

                                TRACE_MSG(pHSMSDevice, "CONNECT received. Connection (re)established.\n");
                                pHSMSDevice->m_ControlState.SetState(NOT_SELECTED);
                                TRACE_MSG(pHSMSDevice, "State set to not selected.\n");
                                pHSMSDevice->SendSelectRequest();
                            }
                            else
                            {
                                pHSMSDevice->PERROR("Error: TCP/IP Connect FAILED ");
                                TRACE_MSG(pHSMSDevice, "No connection established to %s\n", pHSMSDevice->m_szAddrConnected);

                                if(pHSMSDevice->m_bQuit)
                                    break;
                            }
                        }
                    }
#endif
                    if(FD_ISSET(pHSMSDevice->m_sConnectListen, &pHSMSDevice->m_fd_write))
                    {
                        if(!pHSMSDevice->m_bHost_TCP_connected)
                        {           
                            TRACE_MSG(pHSMSDevice,"Waiting T5(%d) seconds before next attempt.\n",
                            pHSMSDevice->m_initDP.host_data.T5);

                            if(pHSMSDevice->WaitT5()== FALSE)
                                break;

                            TRACE_MSG(pHSMSDevice, "Sending TCP/IP Connect to %s\n", pHSMSDevice->m_szAddrConnected);

                            int ret = connect(pHSMSDevice->m_sConnectListen,
                                        (struct sockaddr*) &pHSMSDevice->m_InternetAddr,
                                        sizeof(pHSMSDevice->m_InternetAddr));

                            if(ret == 0)
                            {
                                pHSMSDevice->m_bHost_TCP_connected = TRUE;
                            }
                            else
                            {
                                pHSMSDevice->PERROR("Error: TCP/IP Connect FAILED ");
                                TRACE_MSG(pHSMSDevice, "No connection established to %s\n", pHSMSDevice->m_szAddrConnected);

                                if(pHSMSDevice->m_bQuit)
                                    break;
                            }
                        }
                        else
                        {
                            // Resetting this value for further use after conn. close
                            pHSMSDevice->m_bHost_TCP_connected = FALSE;
                            pHSMSDevice->m_sCurAcceptSocket = pHSMSDevice->m_sConnectListen;

                            FD_CLR(pHSMSDevice->m_sConnectListen, &pHSMSDevice->m_fd_read);
                            FD_CLR(pHSMSDevice->m_sConnectListen, &pHSMSDevice->m_fd_write);
                            FD_SET(pHSMSDevice->m_sCurAcceptSocket, &pHSMSDevice->m_fd_read);

                            pHSMSDevice->m_MaxFD = pHSMSDevice->m_sCurAcceptSocket;

                            TRACE_MSG(pHSMSDevice, "CONNECT received. Connection (re)established.\n");
                            pHSMSDevice->m_ControlState.SetState(NOT_SELECTED);
                            TRACE_MSG(pHSMSDevice, "State set to not selected.\n");
                            pHSMSDevice->SendSelectRequest();
                        }
                    }
                }
                // Here processing Equipment messages i.e.
                // when pHSMSDevice->m_initDP.device_type == DEVICE_EQUIPMENT
                else if(FD_ISSET(pHSMSDevice->m_sConnectListen, &pHSMSDevice->m_fd_read))
                {
                    if(pHSMSDevice->m_bQuit)
                        break;

                    // Accepting the incoming connection request
                    socklen_t len = sizeof(pHSMSDevice->m_InternetAddr);
                    pHSMSDevice->m_sCurAcceptSocket = accept(pHSMSDevice->m_sConnectListen,
                                                        (sockaddr*)&pHSMSDevice->m_InternetAddr,
                                                        &len);

                    if (pHSMSDevice->m_sCurAcceptSocket != INVALID_SOCKET)
                    {
                        strcpy(pHSMSDevice->m_szAddrConnected, inet_ntoa(pHSMSDevice->m_InternetAddr.sin_addr));
                        TRACE_MSG(pHSMSDevice, "TCP/IP CONNECTED to %s\n", pHSMSDevice->m_szAddrConnected);

                        FD_CLR(pHSMSDevice->m_sConnectListen, &pHSMSDevice->m_fd_read);
                        FD_SET(pHSMSDevice->m_sCurAcceptSocket, &pHSMSDevice->m_fd_read);

                        pHSMSDevice->m_MaxFD = pHSMSDevice->m_sCurAcceptSocket;

                        if(pHSMSDevice->CloseSocket(pHSMSDevice->m_sConnectListen))
                            pHSMSDevice->PERROR("Failed to close the socket");

                        if(!pHSMSDevice->StartSelectTimerThread())
                            TRACE_MSG(pHSMSDevice, "Failed to start Select timer thread.\n");

                        TRACE_MSG(pHSMSDevice, "Accept passed.\n");

                        TRACE_MSG(pHSMSDevice, "The incoming connection is accepted.\n");
                        pHSMSDevice->m_ControlState.SetState(NOT_SELECTED);
                        TRACE_MSG(pHSMSDevice, "State set to not selected.\n");
                        //continue;
                    }
                    else
                    {
                        pHSMSDevice->PERROR("Error in accept");
                    }
                }
            }
            // Here processing the CONNECTED state messages for both HOST and EQUIPMENT
            else if(FD_ISSET(pHSMSDevice->m_sCurAcceptSocket, &pHSMSDevice->m_fd_read))
            {
                // static data variables, which may contain previously
                // received portions data values
                static BOOL bsWaitingBufferEnd = FALSE;
                static ULONG nsWaitingMsgSize = 0;
                static int nsReceivedBytes = 0;
                static char* psRecBuf = NULL;
                static UINT nsrec_buf_size = 0;
                
                UINT nTotalRecBytes;
                char* rec_buf;
                UINT nbytes_inc;
                UINT rec_buf_size;
                int ret;

                if(bsWaitingBufferEnd)
                {
                    // if data received by portions
                    rec_buf_size = nsrec_buf_size;
                    bsWaitingBufferEnd = FALSE;
                    rec_buf = psRecBuf;
                    nbytes_inc = nsWaitingMsgSize;

                    ret = recv(pHSMSDevice->m_sCurAcceptSocket, 
                                rec_buf + nsReceivedBytes,
                                nbytes_inc, 0);         
                }
                else
                {
                    UINT buf_len = 0;

                    // first getting the size of incoming message(first 4 bytes)
                    int rbytes = recv(pHSMSDevice->m_sCurAcceptSocket,
                                        (char*)&buf_len, 4, MSG_PEEK);

                    if(rbytes <= 0)
                    {
                        if(rbytes == 0)
                            TRACE_MSG(pHSMSDevice, "%d bytes received: FIN segment.\n", rbytes);
                        else
                            TRACE_MSG(pHSMSDevice, "%d bytes received.\n", rbytes);

                        pHSMSDevice->PERROR("Reason");

                        if(pHSMSDevice->m_bQuit == FALSE)
                            pHSMSDevice->DoClosingArrangements();
                        else
                            break;

                        continue;
                    }

                    // converting to little endian
                    nbytes_inc = ntohl(buf_len) + 4;

                    /*
                    if(nbytes_inc > pHSMSDevice->m_initDP.init_data_buf_size)
                    {
                        
                        sprintf(g_szMsgErr, "Error: received %u bytes length message, initial length is %u bytes", nbytes_inc,
                            pHSMSDevice->m_initDP.init_data_buf_size);
                        ::MessageBox(NULL, g_szMsgErr, "HSMS", MB_OK);
                    }
                    */
                    
                    

                    // getting the buffer for receiving data from vector of available memory blocks
                    // if incoming message is bigger, then standard buffers in m_data_vector
                    // then we just reallocating it to the new bigger size
                    rec_buf = pHSMSDevice->GetVectorLastDataItem(nbytes_inc, &rec_buf_size);
                    assert(rec_buf != NULL);
                    ret = recv(pHSMSDevice->m_sCurAcceptSocket, rec_buf, nbytes_inc, 0);
                }

                if (ret <= 0)
                {
                    nsReceivedBytes = 0; // nulling the portions var
                    TRACE_MSG(pHSMSDevice, "Error receiving data.\n");
                    pHSMSDevice->GetVectorItemBack(rec_buf, rec_buf_size);

                    if(pHSMSDevice->m_pDrv)
                        pHSMSDevice->m_pDrv->ErrorNotify(CDrvMgr::SCE);
                }
                else if((UINT)ret < nbytes_inc)
                {
                    // means we are receiving data by portions
                    TRACE_MSG(pHSMSDevice, "Receiving data by portions, %d bytes received.\n", ret);
                    nsrec_buf_size = rec_buf_size;
                    bsWaitingBufferEnd = TRUE;
                    nsWaitingMsgSize = nbytes_inc - ret;
                    nsReceivedBytes += ret;
                    psRecBuf = rec_buf;
                    continue;
                }
                else
                {
                    nTotalRecBytes = nsReceivedBytes + ret;
                    nsReceivedBytes = 0; // nulling the portions var
                    nsrec_buf_size = 0;   // nulling static var used for portions

                    BYTE stream = rec_buf[6] & 0x7F;
                    BYTE function = rec_buf[7];
                    BYTE PType = rec_buf[8];
                    BYTE SType = rec_buf[9];
                    BYTE SelectStatus = rec_buf[7];
                    short device_id, device_idBE;
                    UINT nTicket, nTicketBE;

                    memcpy(&device_idBE, &rec_buf[4], 2); // getting device id
                    // converting to little endian and nulling then R bit
                    device_id = ntohs(device_idBE) & 0x7FFF;

                    memcpy(&nTicketBE, &rec_buf[10], 4); // getting system bytes(ticket)
                    nTicket = ntohl(nTicketBE); // converting to little endian(host long)
                    //pEC->m_nTicket = nTicket; // getting value

                    TRACE_MSG(pHSMSDevice, "HSMS successfully received a message(S%d,F%d) of SIZE=%d with ticket %d.\n",
                            stream, function, nTotalRecBytes/*ret*/, nTicket);

                    // moving taken pointer to map of used pointers
                    pHSMSDevice->AddToMapUsedDataItem(rec_buf, rec_buf_size, nTicket);

                    // PType is 0 for all SECS-II messages
                    if(PType != 0)
                    {
                        pHSMSDevice->SendRejectRequest(nTicket, PNS);
                        continue;
                    }

                    // Here checking the validity of stream and function:
                    // stream[0,13], function[0,63]
					/* amargary, the check will be performed by HSMSDevice control
                    // object
                    if(!pHSMSDevice->CheckForStreamAndFunction(nTicket, stream, function))
                        continue;
					*/

                    switch (SType)
                    {
                        case 0:
                            // Data Message
                            if(device_id == pHSMSDevice->m_initDP.ID) // if device id is valid
                            {
                                if(pHSMSDevice->m_ControlState.GetState() != SELECTED)
                                {
                                    TRACE_MSG(pHSMSDevice, "Error: Entity not selected.\nA data message"
                                        " was received when not in selected state.\n");
                                    pHSMSDevice->SendRejectRequest(nTicket, ENS);
                                    continue;
                                }

                                // if received message is reply, then setting
                                // the corresponding event to end timer thread
                                if((rec_buf[7] & 1) == 0)
                                    pHSMSDevice->KillCorrespWaitTimer(nTicket);

                                // calling CGem receive function here
                                if (pHSMSDevice->m_pDrv)
                                {
                                    bool bDispRet = pHSMSDevice->m_pDrv->Dispatch(rec_buf, rec_buf_size);
                                    if(!bDispRet)
                                    {
                                        pHSMSDevice->ReleaseMapUsedDataItem(nTicket);
                                    }
                                }
                            }
                            else
                            {
                                TRACE_MSG(pHSMSDevice, "Incorrect device ID = %d,"
                                    " correct is  %d.\n",   device_id,pHSMSDevice->m_initDP.ID);
                                pHSMSDevice->SendErrorMessage(nTicket, ERROR_UNKNOWN_DEVICE_ID, FALSE);
                            }

                            break;

                        // Here processing Control Messages

                        case 1: // Select request

                            if(pHSMSDevice->IsSelectRequest(rec_buf))
                            {
                                if(pHSMSDevice->m_phEventNotifySelTM)
                                {
                                    if (NULL != pHSMSDevice->m_phEventNotifySelTM_triggered) *pHSMSDevice->m_phEventNotifySelTM_triggered = true;
#ifdef WIN32
                                    if(SetEvent(pHSMSDevice->m_phEventNotifySelTM) == FALSE)
                                        TRACE_MSG(pHSMSDevice,"SetEvent error!\n");
#else
                                    if(pthread_cond_signal(pHSMSDevice->m_phEventNotifySelTM))
                                        pHSMSDevice->PERROR("Cond signal error");
#endif
                                }
                                else
                                    TRACE_MSG(pHSMSDevice, "Condition variable wasn't initialised!\n");

                                //pHSMSDevice->m_phEventNotifySelTM = NULL;
                                TRACE_MSG(pHSMSDevice, "Received Select.Req Control Message from %s\n", pHSMSDevice->m_szAddrConnected);
                                pHSMSDevice->HandleSelectRequest(rec_buf);
                            }
                            else
                            {
                                TRACE_MSG(pHSMSDevice, "Malformed control message!\n");
                                // closing the socket and corresponding event
                                pHSMSDevice->DoClosingArrangements();
                            }
                            break;
                        case 2: // handling in case of DEVICE_HOST the Select response

                            if(!pHSMSDevice->IsSelectResponse(rec_buf))
                            {
                                TRACE_MSG(pHSMSDevice, "Malformed control message!\n");
                                pHSMSDevice->DoClosingArrangements();
                                continue;
                            }

                            if(pHSMSDevice->KillCorrespWaitTimer(nTicket))
                            {
                                TRACE_MSG(pHSMSDevice, "Received Select.Rsp Control Message from %s\n", pHSMSDevice->m_szAddrConnected);
                                pHSMSDevice->ReleaseMapUsedDataItem(nTicket);

                                switch (SelectStatus)
                                {
                                    case 0:     //NOT_SELECTED:
                                        TRACE_MSG(pHSMSDevice, "Received 'Connection Accepted' Select.Rsp reply from %s\n", pHSMSDevice->m_szAddrConnected);
                                        TRACE_MSG(pHSMSDevice, "- Select Status = 0. HSMS CONNECTED\n");
                                        //TRACE_MSG(pHSMSDevice, "State set to selected.\n");
                                        pHSMSDevice->m_ControlState.SetState(SELECTED);
                                        pHSMSDevice->StartLinktestThread();
                                        break;

                                    case 1:     //ALREADY SELECTED:
                                        pHSMSDevice->TRACE_MSG(pHSMSDevice, "ERROR: Received 'Communication Already Active' Select.Rsp reply from %s\n", pHSMSDevice->m_szAddrConnected);
                                        //pHSMSDevice->DoClosingArrangements();
                                        //if(pHSMSDevice->WaitT5() == FALSE)
                                        //  bQuitRead = TRUE;
                                        break;

                                    case 2:     //CONNECTION NOT READY:
                                        TRACE_MSG(pHSMSDevice, "ERROR: Received 'Cannot Connect Now' Select.Rsp reply from %s\n", pHSMSDevice->m_szAddrConnected);
                                        TRACE_MSG(pHSMSDevice, "- Select Status = 2 HSMS Connect FAILED\n");
                                        pHSMSDevice->DoClosingArrangements();
                                        if(pHSMSDevice->WaitT5() == FALSE)
                                            bQuitRead = TRUE;
                                        break;

                                    case 3:     //CONNECT EXHAUST:
                                        TRACE_MSG(pHSMSDevice, "ERROR: Received 'Already Connected' Select.Rsp reply from %s\n", pHSMSDevice->m_szAddrConnected);
                                        TRACE_MSG(pHSMSDevice, "- Select Status  = 3. HSMS CONNECT FAILED\n", pHSMSDevice->m_szAddrConnected);

                                        pHSMSDevice->DoClosingArrangements();
                                        if(pHSMSDevice->WaitT5() == FALSE)
                                            bQuitRead = TRUE;
                                        break;
                                }
                            }
                            else
                            {
                                // Possible reason: Transaction Not Open.
                                // A response control message was received when there was
                                // no outstanding request message which corresponded to it.
                                TRACE_MSG(pHSMSDevice, "Received Unexpected Select.Rsp Control Message from %s\n", pHSMSDevice->m_szAddrConnected);
                                TRACE_MSG(pHSMSDevice, "Sending Reject.Req Control Message to %s\n", pHSMSDevice->m_szAddrConnected);
                                pHSMSDevice->SendRejectRequest(nTicket, TNO);
                            }
                            break;

                        case 3: // Deselect request
                            if(pHSMSDevice->IsDeselectRequest(rec_buf))
                            {
                                TRACE_MSG(pHSMSDevice, "Received Deselect.Req Control Message from %s\n", pHSMSDevice->m_szAddrConnected);
                                pHSMSDevice->HandleDeselectRequest(rec_buf, rec_buf_size);
                            }
                            else
                            {
                                TRACE_MSG(pHSMSDevice, "Malformed control message!\n");
                                pHSMSDevice->ReleaseMapUsedDataItem(nTicket);
                            }
                            break;
                        case 4: // Deselect response
                            if(pHSMSDevice->KillCorrespWaitTimer(nTicket))
                            {
                                TRACE_MSG(pHSMSDevice, "Received Deselect.Rsp Control Message from %s\n", pHSMSDevice->m_szAddrConnected);
                                // if SelectStatus == 0 then success, else failure
                                TRACE_MSG(pHSMSDevice, "- Deselect Status  = %d\n", SelectStatus);
                                pHSMSDevice->ReleaseMapUsedDataItem(nTicket);
                                bQuitRead = TRUE;
                            }
                            else
                            {
                                // Possible reason: Transaction Not Open.
                                // A response control message was received when there was
                                // no outstanding request message which corresponded to it.
                                TRACE_MSG(pHSMSDevice, "Received Unexpected Deselect.Rsp Control Message from %s\n", pHSMSDevice->m_szAddrConnected);
                                // if SelectStatus == 0 then success, else failure
                                TRACE_MSG(pHSMSDevice, "- Deselect Status  = %d\n", SelectStatus);
                                TRACE_MSG(pHSMSDevice, "Sending Reject.Req Control Message to %s\n", pHSMSDevice->m_szAddrConnected);
                                pHSMSDevice->SendRejectRequest(nTicket, TNO);
                            }

                            //bQuitRead = TRUE;
                            break;

                        case 5: // Linktest request
                            if(pHSMSDevice->IsLinktestRequest(rec_buf))
                            {
                                pHSMSDevice->TRACE_MSG(pHSMSDevice, "Received LinkTest.Req Control Message from %s\n", pHSMSDevice->m_szAddrConnected);
                                pHSMSDevice->HandleLinktestRequest(rec_buf);
                            }
                            else
                            {
                                TRACE_MSG(pHSMSDevice, "Malformed control message!\n");
                                pHSMSDevice->DoClosingArrangements();
                            }
                            break;

                        case 6: // handling in case of DEVICE_HOST the Linktest response
                            if(pHSMSDevice->IsLinktestResponse(rec_buf))
                            {
                                if(pHSMSDevice->KillCorrespWaitTimer(nTicket))
                                {
                                    pHSMSDevice->TRACE_MSG(pHSMSDevice, "Received LinkTest.Rsp Control Message from %s\n", pHSMSDevice->m_szAddrConnected);
                                    pHSMSDevice->ReleaseMapUsedDataItem(nTicket);
                                }
                                else
                                {
                                    // Possible reason: Transaction Not Open.
                                    // A response control message was received when there was
                                    // no outstanding request message which corresponded to it.
                                    pHSMSDevice->TRACE_MSG(pHSMSDevice, "Received Unexpected LinkTest.Rsp Control Message from %s\n", pHSMSDevice->m_szAddrConnected);
                                    TRACE_MSG(pHSMSDevice, "Sending Reject.Req Control Message to %s\n", pHSMSDevice->m_szAddrConnected);
                                    pHSMSDevice->SendRejectRequest(nTicket, TNO);
                                }
                            }
                            else
                            {
                                TRACE_MSG(pHSMSDevice, "Malformed control message!\n");
                                pHSMSDevice->DoClosingArrangements();
                            }

                            break;
                        case 7: // handling REJECT request here
                            TRACE_MSG(pHSMSDevice, "Received Reject.Req Control Message from %s\n", pHSMSDevice->m_szAddrConnected);
                            pHSMSDevice->ExplainRejectReason(rec_buf);
                            pHSMSDevice->DoClosingArrangements();

                            break;
                        case 9: // Separate request
                            if(pHSMSDevice->IsSeparateRequest(rec_buf))
                            {
                                TRACE_MSG(pHSMSDevice, "Received Separate.Req Control Message from %s\n", pHSMSDevice->m_szAddrConnected);

                                if(pHSMSDevice->m_pDrv)
                                    pHSMSDevice->m_pDrv->ErrorNotify(CDrvMgr::SEP);
                            }
                            else
                            {
                                TRACE_MSG(pHSMSDevice, "Malformed control message!\n");
                            }

                            pHSMSDevice->ReleaseMapUsedDataItem(nTicket);
                            if(pHSMSDevice->m_ControlState.GetState() == SELECTED)
                            {
                                pHSMSDevice->DoClosingArrangements();
                            }

                            break;

                        default:
                            TRACE_MSG(pHSMSDevice, "SType = %d, not supported.\n",SType);
                            pHSMSDevice->SendRejectRequest(nTicket, SNS);
                    }
                }
            }
        }
        else// if (result <= 0)
        {
            pHSMSDevice->PERROR("select() error");

            if(pHSMSDevice->m_bQuit)
                break;

#ifdef WIN32
            Sleep(500);
#else
            usleep(500000);
#endif
            //break;
        }
    }

    TRACE_MSG(pHSMSDevice, "Read thread is finished!\n");

    return NULL;
}

///////////////////////////////////////////////////////////////////////////////
//  BOOL CHSMSDevice::StartListeningConnecting()
//
//  Description:        Starts listening the incoming connection from host
//                      (if configured as EQUIPMENT) or connecting to
//                      equipment(if configured as HOST) and creating
//                      2 threads: for receiving and sending
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       TRUE if successed creating socket for 
//                      listening/connecting and so on, else FALSE
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
BOOL CHSMSDevice::StartListeningConnecting()
{
    m_bInit = TRUE;

#ifdef WIN32
    WSADATA wsd;
        
    if(WSAStartup(MAKEWORD(2,2),&wsd))
    {
        TRACE_MSG(this, "Failed to load Winsock.\n");
        return FALSE;
    }
#endif

    if(!AdjustForIncOutCon())
        return FALSE;

    if (pthread_create(&m_hSendThread, 0, SendThread, (void*)this))
    {
        PERROR("pthread_create() failed");
        return FALSE;
    }

    if (pthread_create(&m_hReceiveThread, 0, AcceptConnectReadThread, (void*)this))
    {
        PERROR("pthread_create() failed");
        return FALSE;
    }

    // wait for completing 2 above threads creation
    WaitForThreadsInit();

    return TRUE;
}

///////////////////////////////////////////////////////////////////////////////
//  BOOL CHSMSDevice::AdjustForIncOutCon()
//
//  Description:        This function is used to do necessary arrangements for
//                      incoming connection request in case of DEVICE_EQUIPMENT
//                      and to do connecting arrangements if configured as 
//                      DEVICE_HOST
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       TRUE if successed, else FALSE
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
BOOL CHSMSDevice::AdjustForIncOutCon()
{
    FD_ZERO(&m_fd_read);
    FD_ZERO(&m_fd_write);
    FD_ZERO(&m_fd_except);
    memset(&m_InternetAddr, 0, sizeof(m_InternetAddr));

    if(m_initDP.device_type == DEVICE_EQUIPMENT)
    {
        if(!CreateNewListenSocket())
        {
            TRACE_MSG(this, "Failed to create new listen socket.\n");
            return FALSE;
        }

        if(listen(m_sConnectListen, 1) != 0)
        {
            PERROR("Listen error");
            return FALSE;
        }
        else
        {
            TRACE_MSG(this, "TCP Port %d activated\n", m_initDP.Port);
            // setting up environment for accepting incoming connection
            FD_SET(m_sConnectListen, &m_fd_read);
            m_MaxFD = m_sConnectListen;
        }
    }
    else// if(m_initDP.device_type == DEVICE_HOST)
    {
        if(!CreateNewConnectSocket())
        {
            TRACE_MSG(this, "Failed to create new connect socket.\n");
            return FALSE;
        }

        TRACE_MSG(this, "Sending TCP/IP Connect to %s\n", m_szAddrConnected);
        int ret = connect(m_sConnectListen, (struct sockaddr*) &m_InternetAddr,
            sizeof(m_InternetAddr));

        m_bHost_TCP_connected = (ret == 0) ? TRUE : FALSE;
        FD_SET(m_sConnectListen, &m_fd_read);
        //FD_SET(m_sConnectListen, &m_fd_write);

#ifdef WIN32
        if(!m_bHost_TCP_connected)
            FD_SET(m_sConnectListen, &m_fd_except);
        else
            FD_SET(m_sConnectListen, &m_fd_write);
#else
        FD_SET(m_sConnectListen, &m_fd_write);
#endif

        if(ret)
        {
            PERROR("Error: TCP/IP Connect FAILED ");
            TRACE_MSG(this, "No connection established to %s\n", m_szAddrConnected);
        }   

        m_MaxFD = m_sConnectListen;
    }

    return TRUE;
}

///////////////////////////////////////////////////////////////////////////////
//  BOOL CHSMSDevice::CreateNewConnectSocket()
//
//  Description:        Creating connecting socket
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       TRUE if successed creating socket for connecting,
//                      else FALSE
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
BOOL CHSMSDevice::CreateNewConnectSocket()
{
    m_sConnectListen = socket(AF_PF_INET, SOCK_STREAM, 0);

    if(m_sConnectListen == -1)
    {
        PERROR("Failed creating socket");
        return FALSE;
    }

    m_InternetAddr.sin_family = AF_INET;
    m_InternetAddr.sin_port = htons(m_initDP.Port);
    m_InternetAddr.sin_addr.s_addr = inet_addr(m_initDP.host_data.szServerAddr);

    if(m_InternetAddr.sin_addr.s_addr == INADDR_NONE)
    {
        hostent* host = NULL;
        host = gethostbyname(m_initDP.host_data.szServerAddr);
        if(host == NULL)
        {
            TRACE_MSG(this, "Unable to resolve server: %s\n",
                m_initDP.host_data.szServerAddr);
            return FALSE;
        }
        memcpy(&m_InternetAddr.sin_addr, host->h_addr_list[0], host->h_length);
    }

    strcpy(m_szAddrConnected, inet_ntoa(m_InternetAddr.sin_addr));

    return TRUE;
}

///////////////////////////////////////////////////////////////////////////////
//  BOOL CHSMSDevice::CreateNewListenSocket()
//
//  Description:        Creating listening socket
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       TRUE if successed creating socket for listening, else
//                      FALSE
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
BOOL CHSMSDevice::CreateNewListenSocket()
{
    struct sockaddr_in addr;

    m_sConnectListen = socket(AF_PF_INET, SOCK_STREAM, 0);

#ifndef WIN32
    int enable = 1;
    setsockopt(m_sConnectListen, SOL_SOCKET, SO_REUSEADDR, 
    (const char*)(&enable), sizeof(int));
#endif

    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(m_initDP.Port);
    addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(m_sConnectListen, (const sockaddr*) &addr, sizeof(addr)))
    {
        PERROR("Bind failed");
        CloseSocket(m_sConnectListen);
        return FALSE;
    }

    return TRUE;
}

///////////////////////////////////////////////////////////////////////////////
//  void CHSMSDevice::HandleSelectRequest(char *rec_buf)
//
//  Description:        This function handles the SELECT request
//
//  Arguments:  IN      char *rec_buf  - SELECT request message buffer
//
//              OUT     N/A
//
//  Return Value:       N/A
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
void CHSMSDevice::HandleSelectRequest(char *rec_buf)
{
    UINT nBytesSendCtrl, nTicket;

    memcpy(&nTicket, &rec_buf[10], 4);
    //assert(_msize(rec_buf) >= 14);

    BYTE SelectStatus = 2;
    if(m_bLinkDisabled == FALSE)
    {
        switch(m_ControlState.GetState())
        {
            case NOT_CONNECTED:
                break;

            case NOT_SELECTED:
                TRACE_MSG(this, "Sending 'Connection Accepted' Select.Rsp reply to %s\n", m_szAddrConnected);
                SelectStatus = 0;
                break;

            case SELECTED:
                TRACE_MSG(this, "Sending 'Communication Already Active' Select.Rsp reply to %s\n", m_szAddrConnected);
                SelectStatus = 1;
                break;
        }
    }
    else
    {
        TRACE_MSG(this, "Sending 'Cannot Connect Now' Select.Rsp reply to %s\n", m_szAddrConnected);
        SelectStatus = 2; // if link is disabled
    }

    // getting acknowledge data for Select request
    char* pDataSendCtrl  = AcknowledgeSelect(rec_buf, nBytesSendCtrl, SelectStatus);
    TRACE_MSG(this, "Sending Select.Rsp Control Message to %s\n", m_szAddrConnected);
    SendData(pDataSendCtrl, nBytesSendCtrl);
}

///////////////////////////////////////////////////////////////////////////////
//  char* CHSMSDevice::AcknowledgeSelect(char *message, UINT& nBytesSend,
//                                      BYTE SelectStatus)
//
//  Description:        This function forms and returns the SELECT response
//
//  Arguments:  IN      char* message     - SELECT request message buffer
//                      BYTE SelectStatus - actual SELECT status
//
//              OUT     UINT& nBytesSend   - reference, which returns the
//                      number of bytes to send
//
//  Return Value:       see Description
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
char* CHSMSDevice::AcknowledgeSelect(char *message, UINT& nBytesSend, BYTE SelectStatus)
{
    nBytesSend = 14;

    // message length
    int nRevLen = htonl(10);
    memcpy(&message[0], &nRevLen, 4);

    // session ID remains the same as in Select request

    //header byte 2: always 0
    message[6] = 0;

    //header byte 3: Select Status
    message[7] = SelectStatus;

    //PType is 0
    message[8] = 0;

    // SType
    message[9] = 2;

    // system bytes: are already in message buffer

    return message;
}

///////////////////////////////////////////////////////////////////////////////
//  void CHSMSDevice::EmptySendQueue()
//
//  Description:        Empties Send queue
//
//  Arguments:  IN      N/A
//              OUT     N/A
//
//  Return Value:       N/A
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
void CHSMSDevice::EmptySendQueue()
{
    pthread_mutex_lock(&m_hDequeAccessMutex);
    m_send_queue.clear();
    pthread_mutex_unlock(&m_hDequeAccessMutex);
}

///////////////////////////////////////////////////////////////////////////////
//  void CHSMSDevice::SendSeparateReq()
//
//  Description:        Sends SEPARATE request
//
//  Arguments:  IN      N/A
//              OUT     N/A
//
//  Return Value:       N/A
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
void CHSMSDevice::SendSeparateReq()
{
    const int msg_size = 14;
    UINT rec_buf_size;
    
    char* message = GetVectorLastDataItem(msg_size, &rec_buf_size);
    assert(message != NULL);
    memset(message, 0, msg_size);

    // message length
    int nRevLen = htonl(10);
    memcpy(&message[0], &nRevLen, 4);

    // session ID is same for all Control Messages: 0xFFFF
    BYTE session_id[2] = {(BYTE)0xFF,(BYTE)0xFF};
    memcpy(&message[4], &session_id, 2);

    // bytes  6-8 are 0

    // SType: Separate request
    message[9] = 9;

    // system bytes:
    m_nTicketOdd += m_cnTicketInc;
    UINT nTicketBE = htonl(m_nTicketOdd);   // converting to big endian format
    memcpy(&message[10], &nTicketBE, 4);

    // moving taken pointer to map of used pointers
    AddToMapUsedDataItem(message, rec_buf_size/*msg_size*/, m_nTicketOdd);

    // first emptying send queue for immediate sending separate message without any queue waiting
    //EmptySendQueue();

    TRACE_MSG(this, "Sending Separate.req Control Message to %s\n", m_szAddrConnected);

    SendData(message, msg_size);
}

///////////////////////////////////////////////////////////////////////////////
//  char* CHSMSDevice::GetVectorLastDataItem(UINT nbytes_ask, 
//                                          UINT* prec_buf_size)
//
//  Description:        This function pops and returns the last free buffer
//                      from m_data_vector
//
//  Arguments:  IN      UINT nbytes_ask - number of bytes to get
//                      BOOL bInternUse - boolean flag, which indicates,
//                      whether this function is called for internal purposes
//                      or not. TRUE by default.
//              
//              OUT     UINT* prec_buf_size - pointer, which returns the actual
//                      number of bytes received
//
//  Return Value:       see in Description
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
char* CHSMSDevice::GetVectorLastDataItem(UINT nbytes_ask, UINT* prec_buf_size,
                                         BOOL bInternUse)
{
    if(bInternUse == FALSE)
    {
        // if memory allocated for send buffers is too much,
        // then just returning NULL to client
        if(m_nCurUsedBufsVirtMem >= m_initDP.max_buffers_memsize)
            return NULL;
    }

    pthread_mutex_lock(&m_hVectorAccessMutex);

    DataBuffersDiagnostics("Before getting m_data_vector item.");

    // first resetting size of buffer
    if(prec_buf_size)
        *prec_buf_size = 0;

    // if vector is empty, then we just adding the new item for it
    if(m_data_vector.empty())
    {
        TRACE_MSG(this, "Already empty data vector, allocating %d new buffers.\n", 
            m_initDP.init_data_vector_size);

        for(UINT i = 0; i < m_initDP.init_data_vector_size; i++)
        {
            char* data_ptr = (char*) malloc(m_initDP.init_data_buf_size);

            if(data_ptr == NULL)
            {
                pthread_mutex_unlock(&m_hVectorAccessMutex);

                if(m_pDrv)
                    m_pDrv->ErrorNotify(CDrvMgr::BAE);

                throw CDataInitMemoryAllocException();
                return NULL;
            }
            m_data_vector.push_back(data_ptr);
            
            m_nCurUsedBufsVirtMem += m_initDP.init_data_buf_size;
        }
    }

    char* rec_buf = m_data_vector.back();
    UINT rec_buf_size = m_initDP.init_data_buf_size;//_msize(rec_buf);

    // if incoming message is bigger, then standard buffers in m_data_vector
    // then we just reallocating it to the new bigger size
    if(nbytes_ask > rec_buf_size)
    {
        rec_buf_size = nbytes_ask + 10; // 10 additional bytes for any case:)
        TRACE_MSG(this, "Reallocating to the bigger buffer size=%d, for getting message.\n", rec_buf_size);
        
        char* ret_buf = (char*)realloc(rec_buf, rec_buf_size);

        if(ret_buf == NULL)
        {
            pthread_mutex_unlock(&m_hVectorAccessMutex);

            if(m_pDrv)
                m_pDrv->ErrorNotify(CDrvMgr::BAE);

            throw CDataInitMemoryAllocException();
            return NULL;
        }
        m_data_vector[m_data_vector.size() - 1] = ret_buf;
        rec_buf = ret_buf;

        m_nCurUsedBufsVirtMem += rec_buf_size - m_initDP.init_data_buf_size;
    }

    m_data_vector.pop_back();

    // setting the real size of buffer
    if(prec_buf_size)
        *prec_buf_size = rec_buf_size;

    pthread_mutex_unlock(&m_hVectorAccessMutex);
    return rec_buf;
}

///////////////////////////////////////////////////////////////////////////////
//  char* CHSMSDevice::GetNextFreeMsgBuf(UINT* prec_buf_size, UINT nBufAskLen)
//
//  Description:        This function gets and returns the next(last) free 
//                      buffer from m_data_vector
//
//  Arguments:  IN      UINT nBufAskLen - specifies the bytes count which need
//                      to get from vector of free buffers, if 0, then will
//                      get the default buffer from vector.
//
//              OUT     UINT* prec_buf_size - pointer which gets the size of
//                      buffer got from vector of free buffers
//
//  Return Value:       see in Description
//
//  Comments:           Actually this function is used as public alias for
//                      GetVectorLastDataItem(...)
///////////////////////////////////////////////////////////////////////////////
char* CHSMSDevice::GetNextFreeMsgBuf(UINT* prec_buf_size, UINT nBufAskLen)
{
    int nBufGetLen;

    if(nBufAskLen == 0)
        nBufGetLen = m_initDP.init_data_buf_size;
    else
        nBufGetLen = nBufAskLen;

    assert(nBufGetLen > 0);

    return GetVectorLastDataItem(nBufGetLen, prec_buf_size, FALSE);
}

///////////////////////////////////////////////////////////////////////////////
//  void CHSMSDevice::TRACE_MSG(CHSMSDevice* pDevice, const char *fmt, ...)
//
//  Description:        Message TRACE for Debugging
//
//  Arguments:  IN      CHSMSDevice* pDevice - pointer to current CHSMSDevice
//                      class instance.
//
//                      const char *fmt - printf like format for tracing
//                      debugging messages.
//
//              OUT     N/A
//
//  Return Value:       N/A
//
//  Comments:           Code of this function will not be compiled when
//                      TRACEOFF is defined.
//                      If STATETRACE is defined then in any TRACE log current
//                      control state of HSMS driver will be displayed.
//                      As well as if TIMETRACE is defined then current date
//                      and time will be displayed in any TRACE log of HSMS.
///////////////////////////////////////////////////////////////////////////////
void CHSMSDevice::TRACE_MSG(CHSMSDevice* pDevice, const char *fmt, ...)
{
//#ifndef TRACEOFF
#if (((!defined(WIN32)) || (defined(WIN32) && defined(DEBUG))) && !defined(TRACEOFF))
    
    pthread_mutex_lock(&g_hTraceAccessMutex);
    va_list vaList;
    char buf[512];

    buf[0] = 0;
    // supplying for each string the listen port of device as a kind of ID
    if(pDevice)
        sprintf(buf, "%d: ", pDevice->m_initDP.Port);

#ifdef STATETRACE
    char state[32];
    switch(pDevice->m_ControlState.GetState()) {
    case NOT_CONNECTED:
        strcpy(state, "NOT_CONNECTED");
        break;
    case NOT_SELECTED:
        strcpy(state, "NOT_SELECTED");
        break;
    case SELECTED:
        strcpy(state, "SELECTED");
        break;
    }

    sprintf(strchr(buf, 0), "State = %s ", state);
#endif

#ifdef TIMETRACE
    char time[64];
    pDevice->GetCurTime(time);

    sprintf(strchr(buf, 0), "%s ", time);
#endif

    va_start(vaList, fmt);
    vsprintf(strchr(buf, 0), fmt, vaList);
    va_end(vaList);

#ifdef WIN32
    if(pDevice && pDevice->m_bLogToDiagTool)
        pDevice->AddToLogTool(buf, pDevice->m_initDP.Port, "HSMS_Diag");

    OutputDebugString(buf);
#else
    printf(buf);
#endif

    pthread_mutex_unlock(&g_hTraceAccessMutex);
#endif
}

///////////////////////////////////////////////////////////////////////////////
//  void CHSMSDevice::DataBuffersDiagnostics(const char* Message)
//
//  Description:        Data buffers diagnostics function.
//                      Prints to debuging console the sizes of m_data_vector,
//                      m_map_ptrs_used and m_map_timer_used
//
//  Arguments:  IN      char* Message - message of diagnostics
//
//              OUT     N/A
//
//  Return Value:       N/A
//
//  Comments:           Code of this function will not be compiled when
//                      DIAGOFF or TRACEOFF  are defined
///////////////////////////////////////////////////////////////////////////////
void CHSMSDevice::DataBuffersDiagnostics(const char* Message)
{
#if ((!defined(WIN32) || (defined(WIN32) && defined(DEBUG))) \
    &&  (!defined(TRACEOFF) && !defined(DIAGOFF)))

    char data_message[512];
    strcpy(data_message, Message);
    strcat(data_message,"\nSize of m_data_vector is %d,"
        " size of m_map_ptrs_used is %d, size of m_map_timer_used is %d,\n"
        "size of data buffers used memory is %d.\n");

    TRACE_MSG(this, data_message, m_data_vector.size(), m_map_ptrs_used.size(),
            m_map_timer_used.size(), m_nCurUsedBufsVirtMem);

#endif
}

///////////////////////////////////////////////////////////////////////////////
//  void CHSMSDevice::AddToMapUsedDataItem(char *pMsgBuf, UINT nBufSize, 
//                                         UINT nTicket)
//
//  Description:        This method is used for adding used m_data_vector 
//                      buffers to m_map_ptrs_used in order to keep track
//                      the used buffers for further relocating them back to
//                      m_data_vector
//
//  Arguments:  IN      char *pMsgBuf - the corresponding buffer, which gonna
//                      be inserted into map
//
//                      UINT nBufSize - number of bytes allocated in pMsgBuf
//
//                      UINT nTicket  - the ticket which used as a key for
//                      corresponding map entry
//
//              OUT     N/A
//
//  Return Value:       N/A
//
//  Comments:           N/A
///////////////////////////////////////////////////////////////////////////////
void CHSMSDevice::AddToMapUsedDataItem(char *pMsgBuf, UINT nBufSize, UINT nTicket)
{
    USED_MAP_DATA map_data;
    map_data.pMsg = pMsgBuf;
    map_data.nBufSize = nBufSize;

    std::pair <TICKET2DATA::iterator, bool> pret;
    pthread_mutex_lock(&m_hMapPtrsUsedMutex);

    pret = m_map_ptrs_used.insert(TICKET2DATA::value_type(nTicket,map_data));

    pthread_mutex_unlock(&m_hMapPtrsUsedMutex);

    if(pret.second == true)
    {
        TRACE_MSG(this, "Added to map_used ticket %d\n", nTicket);
        DataBuffersDiagnostics("Got buffer from vector to map:");
    }
    else
        TRACE_MSG(this, "Error placing buffer to map. Entry %d already exists in map.\n", nTicket);
}

///////////////////////////////////////////////////////////////////////////////
//  BOOL CHSMSDevice::IsSelectRequest(const char *pBuf)
//
//  Description:        Checks whether the received request is SELECT or not
//
//  Arguments:  IN      const char *pBuf    - received buffer to be checked
//
//              OUT     N/A
//
//  Return Value:       BOOL which indicates the checking status 
//
//  Comments:           N/A
///////////////////////////////////////////////////////////////////////////////
BOOL CHSMSDevice::IsSelectRequest(const char *pBuf)
{
    char message[14];
    memset(message, 0, sizeof(message));

    // message length
    int nRevLen = htonl(10);
    memcpy(&message[0], &nRevLen, 4);

    // session(device) ID
    short nID = (short)0xFFFF;
    memcpy(&message[4], &nID, 2);

    //header byte 2: always 0
    //header byte 3: always 0
    //PType is 0

    // SType for SELECT request is 1
    message[9] = 1;

    return (BOOL)!memcmp(&message, pBuf, 10);
}

///////////////////////////////////////////////////////////////////////////////
//  BOOL CHSMSDevice::IsDeselectRequest(const char *pBuf)
//
//  Description:        Checks whether the received request is DESELECT or not
//
//  Arguments:  IN      const char *pBuf    - received buffer to be checked
//
//              OUT     N/A
//
//  Return Value:       BOOL which indicates the checking status 
//
//  Comments:           N/A
///////////////////////////////////////////////////////////////////////////////
BOOL CHSMSDevice::IsDeselectRequest(const char *pBuf)
{
    char message[14];

    memset(message, 0, sizeof(message));

    // message length
    int nRevLen = htonl(10);
    memcpy(&message[0], &nRevLen, 4);

    // session(device) ID
    short nID = (short)0xFFFF;
    memcpy(&message[4], &nID, 2);

    //header byte 2: always 0
    //header byte 3: always 0
    //PType is 0

    // SType for SELECT request is 1
    message[9] = 3;

    return (BOOL)!memcmp(&message, pBuf, 10);
}

///////////////////////////////////////////////////////////////////////////////
//  BOOL CHSMSDevice::SendSECSMessage(char* ptr_send_data, UINT nBytesSend,
//                                    UINT nBufSize, UINT* pTicket, BOOL bSync)
//
//  Description:        External interface for SendData(...)
//
//  Arguments:  IN      see SendData(...)
//
//              OUT     see SendData(...)
//
//  Return Value:       see SendData(...) 
//
//  Comments:           N/A
///////////////////////////////////////////////////////////////////////////////
BOOL CHSMSDevice::SendSECSMessage(char* ptr_send_data, UINT nBytesSend, 
                                UINT nBufSize, UINT* pTicket, BOOL bSync)
{
    return SendData(ptr_send_data, nBytesSend, nBufSize, TRUE, pTicket, bSync);
}

///////////////////////////////////////////////////////////////////////////////
//  BOOL CHSMSDevice::SendData(char* ptr_send_data, UINT nBytesSend, 
//                            UINT nBufSize, BOOL bIsDataMsg,
//                            UINT* pTicket, BOOL bSync)
//
//  Description:        Function for sending data to HOST/EQUIPMNT
//
//  Arguments:  IN      char* ptr_send_data - data to send
//
//                      UINT nBytesSend - number of bytes to send
//
//                      UINT nBufSize - size of allocated buffer which gonna
//                      send
//
//                      BOOL bIsDataMsg - TRUE if is called from 
//                      SendSECSMessage(...), means, DATA message
//
//                      BOOL bSync - TRUE if client needs notification before
//                      placing data message to the send queue, else FALSE
//
//              OUT     UINT* pTicket - pointer to buffer, where the ticket of
//                      message to send is copied if not NULL
//
//  Return Value:       TRUE if successed to place sending data to the queue,
//                      else FALSE
//
//  Comments:           N/A
///////////////////////////////////////////////////////////////////////////////
BOOL CHSMSDevice::SendData(char* ptr_send_data, UINT nBytesSend, UINT nBufSize, 
                           BOOL bIsDataMsg, UINT* pTicket, BOOL bSync)
{
    pthread_mutex_lock(&m_hSendMutex);

    if (bIsDataMsg)
    {
        // only data messages are sent by interface function SendSECSMessage()
        // so SType of such messages should be 0
        ptr_send_data[9] = 0;
    }
    
    BYTE SType = ptr_send_data[9];

    // If spooling is turned on, and HSMS driver is offline, 
    // that is  in not SELECTED state, then then just sending
    // any received data message back for spooling
    // else just returning buffer to data vector
    if(SType == 0 && m_ControlState.GetState() != SELECTED)
    {
        if(m_bSpoolOn && m_pDrv)
        {
            BOOL ret = m_pDrv->GetMsgBack(ptr_send_data, nBufSize);
            pthread_mutex_unlock(&m_hSendMutex);
            return ret;
        }
        else
        {
            GetVectorItemBack(ptr_send_data, nBufSize);
            pthread_mutex_unlock(&m_hSendMutex);
            return FALSE;
        }
    }

//  pthread_mutex_lock(&m_hSendMutex);

    DATA_TO_SEND data_to_send;
    UINT nTicketBE;

    // if data message is primary, which means bit 0 in header byte 3
    // is set to 1, then incrementing the ticket value for sending
    if((SType == 0) && (ptr_send_data[7] & 1))
    {
        //m_nTicket++;
        m_nTicketEven += m_cnTicketInc;
        nTicketBE = htonl(/*m_nTicket*/m_nTicketEven);  // converting to big endian format
        memcpy(&ptr_send_data[10], &nTicketBE, 4);

        // adding buffer to map used data items if primary,
        // here assuming that ptr_send_data is native buffer
        AddToMapUsedDataItem(ptr_send_data, nBufSize/*nBytesSend*/, m_nTicketEven);
    }

    // if going to send the data message
    if(SType == 0)
    {
        // setting the R bit and converting to big endian format
        short ID;

        if(m_initDP.device_type == DEVICE_EQUIPMENT)
            ID = htons(m_initDP.ID | (short) 0x8000);
        else
            ID = htons(m_initDP.ID & (short) 0x7FFF);

        memcpy(&ptr_send_data[4], &ID, 2);  // then copying Device ID before sending
    }

    memcpy(&nTicketBE, &ptr_send_data[10], 4);  // copying system bytes for sending
    data_to_send.nTicket = ntohl(nTicketBE);    // converting to little endian

    if(pTicket)
        *pTicket = data_to_send.nTicket;

    data_to_send.ptr_send_data = ptr_send_data;
    data_to_send.nBytesSend = nBytesSend;

    // When sending primary data message with W bit set
    // then m_pDrv handler is called here
    if(m_pDrv && (SType == 0) && (data_to_send.ptr_send_data[7] & 1) &&
    (data_to_send.ptr_send_data[6] & 0x80))
        m_pDrv->TicketNotify(data_to_send.nTicket, bSync);

    if(m_pDrv && (SType == 0))
        m_pDrv->TicketNotifyEx(data_to_send.ptr_send_data, nBufSize, 
        data_to_send.nBytesSend, data_to_send.nTicket, bSync);

    if(m_ControlState.GetState() == NOT_CONNECTED)
    {
        ReleaseMapUsedDataItem(data_to_send.nTicket);
    }
    else if(m_ControlState.GetState() == NOT_SELECTED)
    {
        if(IsControlMessage(data_to_send.ptr_send_data, 
                        CM_SELECT_REQ | CM_SELECT_RSP))
        {
            pthread_mutex_lock(&m_hDequeAccessMutex);
            m_send_queue.push_back(data_to_send);
            pthread_mutex_unlock(&m_hDequeAccessMutex);
        }
        else
        {
            ReleaseMapUsedDataItem(data_to_send.nTicket);
        }
    }
    else if(m_ControlState.GetState() == SELECTED)
    {
        if(IsControlMessage(data_to_send.ptr_send_data,
                        CM_LINKTEST_REQ | CM_LINKTEST_RSP
                        /*| CM_SEPARATE_REQ | CM_REJECT_REQ*/))
        {
            pthread_mutex_lock(&m_hDequeAccessMutex);
            m_send_queue.push_front(data_to_send);
            pthread_mutex_unlock(&m_hDequeAccessMutex);
        }
        else
        {
            // here Data message, Deselect.req or Deselect.rsp
            pthread_mutex_lock(&m_hDequeAccessMutex);
            m_send_queue.push_back(data_to_send);
            pthread_mutex_unlock(&m_hDequeAccessMutex);
        }
    }

//amargary
#ifdef WIN32
    if(SetEvent(m_hSendEvent) == FALSE)
        TRACE_MSG(this,"Failed to set SendThread condition!\n");
#else
    if(pthread_cond_signal(&m_hSendEvent))
        TRACE_MSG(this, "Failed to set SendThread condition!\n");
#endif

    pthread_mutex_unlock(&m_hSendMutex);

    return TRUE;
}

///////////////////////////////////////////////////////////////////////////////
//  void* CHSMSDevice::SendThread(void* param)
//
//  Description:        Thread which sends all queue messages from queue
//                      to HOST/EQUIPMENT
//
//  Arguments:  IN      void* param - pointer to CHSMSDevice object.
//
//
//              OUT     N/A
//
//  Return Value:       NULL
//
//  Comments:           N/A
///////////////////////////////////////////////////////////////////////////////
void* CHSMSDevice::SendThread(void* param)
{
    CHSMSDevice *pEC = (CHSMSDevice*) param;
    assert(pEC != NULL);

    pEC->NotifyOfThreadCreation(&pEC->m_semaphore_send_init);

    do//while(pEC->m_bQuit == false)
    {
        int ret;

//amargary 
        //pthread_mutex_lock(&pEC->m_hDequeOperationsMutex);

//amargary
#ifdef WIN32
        WaitForSingleObject(pEC->m_hSendEvent, INFINITE);
#else
        pthread_mutex_lock(&pEC->m_hDequeOperationsMutex);
        pthread_cond_wait(&pEC->m_hSendEvent, &pEC->m_hDequeOperationsMutex);
#endif

#ifdef WIN32
        //amargary
        pthread_mutex_lock(&pEC->m_hDequeOperationsMutex);
#endif

        /*
        if(pEC->m_bQuit)
        {
            CHSMSDevice::TRACE_MSG(pEC, "Terminating SendThread\n");
            pthread_mutex_unlock(&pEC->m_hDequeOperationsMutex);
            return 0;
        }
        */

        while(!pEC->m_send_queue.empty()/* && pEC->m_bQuit == false*/)
        {
            pthread_mutex_lock(&pEC->m_hDequeAccessMutex);

            bool processData = true;
            DATA_TO_SEND data_to_send;

            if(!pEC->m_send_queue.empty())
            {
                data_to_send = pEC->m_send_queue.front();
                pEC->m_send_queue.pop_front();
            }
            else
            {
                pthread_mutex_unlock(&pEC->m_hDequeAccessMutex);
                processData= false;
                break;
            }

            char Stream = data_to_send.ptr_send_data[6] & 0x7F;
            char Function = data_to_send.ptr_send_data[7];

            // if ((0 == Stream) && (0 == Function)) processData = false;

            if (processData) {

            pthread_mutex_unlock(&pEC->m_hDequeAccessMutex);

            int bIsPrimary = data_to_send.ptr_send_data[7] & 1;
            int bExpectsReply = data_to_send.ptr_send_data[6] & 0x80;
            char SType = data_to_send.ptr_send_data[9];
            char SelStatus = data_to_send.ptr_send_data[7];
            UINT nTicket = data_to_send.nTicket;

            BOOL bTimerStarted = FALSE;
            BOOL bStartT3Timer = ((SType == 0) && bIsPrimary && bExpectsReply);
            BOOL bStartT6Timer = (SType == 1 || SType == 3 || SType == 5);

            //alarm
            //pEC->m_pDrv->ErrorNotify(CDrvMgr::PNS, nTicket);

            // starting timer thread if the sent data
            // message is primary and expects a reply
            //if((SType == 0) && bIsPrimary && bExpectsReply)
            if(bStartT3Timer)
                bTimerStarted = pEC->StartTimerThread(data_to_send.nTicket, pEC->m_initDP.T3,
                                                    T3_TIMEOUT);

            // Select, Deselect or Linktest request
            //if(SType == 1 || SType == 5)
            if(bStartT6Timer)
                bTimerStarted = pEC->StartTimerThread(data_to_send.nTicket, pEC->m_initDP.host_data.T6,
                                                    T6_TIMEOUT);

            assert(data_to_send.nBytesSend > 0);

            // sending the corresponding data to socket
            ret = send(pEC->m_sCurAcceptSocket, data_to_send.ptr_send_data,
                        data_to_send.nBytesSend, 0);

            if(ret == -1 || ret == 0)
            {
                // Killing timer if some sending error occurred
                if(bTimerStarted)
                    pEC->KillCorrespWaitTimer(nTicket);

                TRACE_MSG(pEC, "HSMS failed to send message(S%d,F%d) of SIZE=%d with ticket %d.\n",
                    Stream, Function, ret, nTicket);

                if(pEC->m_pDrv)
                {
                    TRACE_MSG(pEC, "Notifying of unsent message with ticket %d.\n", nTicket);

                    // Sending notification to client only for unsent data
                    // messages
                    if(SType == 0)
                    {
                        pEC->m_pDrv->ErrorNotify(CDrvMgr::SCE, nTicket);
                    }
                }
            }
            else
            {
                // For all sent Data Messages the notification
                // function is called from m_pDrv
                if(SType == 0)
                {
                    if(pEC->m_pDrv)
                    {
                        const char* pSendData = NULL;

                        // sent buffer is valid only in a case, when sent 
                        // data message has not W bit set. In other words
                        // if it didn't start waiting timer thread
                        if(!bStartT3Timer)
                        {
                            pSendData = data_to_send.ptr_send_data;
                        }

                        pEC->m_pDrv->MsgDeliveryNotify(nTicket, Stream,
                                                    Function, pSendData);
                    }
                }

                TRACE_MSG(pEC, "HSMS successfully sent message(S%d,F%d) of SIZE=%d with ticket %d.\n",
                            Stream, Function, ret, nTicket);
            }

            // moving used pointer item back to data vector if isn't primary data message
            // or don't expect a reply and is not SELECT, DESELECT and LINKTEST request
            if(!bStartT3Timer && !bStartT6Timer)
                pEC->ReleaseMapUsedDataItem(data_to_send.nTicket);

            switch(SType)
            {
                // Select response
                case 2:
                    switch (SelStatus)
                    {
                        case 0:
                            pEC->m_ControlState.SetState(SELECTED, true);
                            //TRACE_MSG(pEC, "- Select status = 0. HSMS CONNECTED\n");
                            //TRACE_MSG(pEC, "State set to SELECTED.\n");
                            break;
                        case 1:
                            //TRACE_MSG(pEC, "Already active.\n");
                            break;
                        case 2:
                            //TRACE_MSG(pEC, "Connection not ready.\n");
                            break;
                    }
                    break;
                // Deselect response
                case 4:
                    pEC->m_ControlState.SetState(NOT_SELECTED);
                    TRACE_MSG(pEC, "State set to NOT SELECTED.\n");
                    break;
                // Separate request
                case 9:
                    pEC->m_ControlState.SetState(NOT_SELECTED);
                    TRACE_MSG(pEC, "State set to NOT SELECTED.\n");
                    break;
            }
          }
        }

        pthread_mutex_unlock(&pEC->m_hDequeOperationsMutex);
    }
    while(pEC->m_bQuit == FALSE);

    TRACE_MSG(pEC, "SendThread is finished!\n");

    return NULL;
}

///////////////////////////////////////////////////////////////////////////////
//  void CHSMSDevice::GetVectorItemBack(char *ptr_data, UINT nbytes)
//
//  Description:        This function gets buffer back to m_data_vector
//
//  Arguments:  IN      char *ptr_data - pointer to buffer to get back
//                      
//                      UINT nbytes - bytes allocated in pointer
//
//              OUT     N/A
//
//  Return Value:       N/A
//
//  Comments:           N/A
///////////////////////////////////////////////////////////////////////////////
void CHSMSDevice::GetVectorItemBack(char *ptr_data, UINT nbytes)
{
    // if size of data vector is more or equal to m_initDP.init_data_vector_size
    // then we just delete the data_ptr
    pthread_mutex_lock(&m_hVectorAccessMutex);

    if(m_data_vector.size() >= m_initDP.init_data_vector_size)
    {
        free(ptr_data);
        m_nCurUsedBufsVirtMem -= nbytes;
    }
    else
    {
        if(nbytes > m_initDP.init_data_buf_size)
        {
            TRACE_MSG(this, "Reallocating to the standard buffer size.\n");
            char* ret_buf = (char*)realloc(ptr_data, m_initDP.init_data_buf_size);

            if(ret_buf == NULL)
                throw CDataInitMemoryAllocException();

            ptr_data = ret_buf;
            
            m_nCurUsedBufsVirtMem -= nbytes - m_initDP.init_data_buf_size;
        }

        // adding the memory block to vector of available memory blocks
        m_data_vector.push_back(ptr_data);
    }

    pthread_mutex_unlock(&m_hVectorAccessMutex);
}

bool CHSMSDevice::isSendQueueEmpty()
{
    return m_send_queue.empty() && 
        m_map_ptrs_used.empty() && 
        m_map_timer_used.empty();
}

///////////////////////////////////////////////////////////////////////////////
//  BOOL CHSMSDevice::DropTicket(UINT nTicket)
//
//  Description:        External interface for ReleaseMapUsedDataItem()
//
//  Arguments:  IN      See the ReleaseMapUsedDataItem()
//
//              OUT     N/A
//
//  Return Value:       See the ReleaseMapUsedDataItem()
//
//  Comments:           N/A
///////////////////////////////////////////////////////////////////////////////
BOOL CHSMSDevice::DropTicket(UINT nTicket)
{
    return ReleaseMapUsedDataItem(nTicket);
}

///////////////////////////////////////////////////////////////////////////////
//  BOOL CHSMSDevice::ReleaseMapUsedDataItem(UINT nTicket))
//
//  Description:        Releases the corresponding item from map and takes it
//                      back to m_data_vector
//
//  Arguments:  IN      UINT nTicket - key for corresponding item in a map of
//                      used data items
//
//              OUT     N/A
//
//  Return Value:       TRUE if successed to release from map, FALSE if didn't
//                      find such key in map
//
//  Comments:           N/A
///////////////////////////////////////////////////////////////////////////////
BOOL CHSMSDevice::ReleaseMapUsedDataItem(UINT nTicket)
{
    TICKET2DATA::iterator pit;
    pthread_mutex_lock(&m_hMapPtrsUsedMutex);

    pit = m_map_ptrs_used.find(nTicket);

    if(pit == m_map_ptrs_used.end())
    {
        pthread_mutex_unlock(&m_hMapPtrsUsedMutex);
        TRACE_MSG(this, "Attempt to release the incorrect pointer from m_map_ptrs_used %d!\n",nTicket);
        return FALSE;
    }
    char* ptr_data = pit->second.pMsg;
    int nbytes = pit->second.nBufSize;

    // relocating native buffer
    GetVectorItemBack(ptr_data, nbytes);

    // removing the corresponding item from map
    m_map_ptrs_used.erase(pit);

    pthread_mutex_unlock(&m_hMapPtrsUsedMutex);

    TRACE_MSG(this, "Dropped ticket %d!\n",nTicket);
    // diagnostics here
    DataBuffersDiagnostics("Inside Release, after getting back buffer:");

    return TRUE;
}

///////////////////////////////////////////////////////////////////////////////
//  void CHSMSDevice::HandleLinktestRequest(char *rec_buf)
//
//  Description:        This function handles the LINKTEST request
//
//  Arguments:  IN      char *rec_buf  - LINKTEST request message buffer
//
//              OUT     N/A
//
//  Return Value:       N/A
//
//  Comments:           N/A
///////////////////////////////////////////////////////////////////////////////
void CHSMSDevice::HandleLinktestRequest(char *rec_buf)
{
    UINT nBytesSendCtrl;//nTicket;
    //memcpy(&nTicket, &rec_buf[10], 4);
    //assert(_msize(rec_buf) >= 14);

    // getting acknowledge data for Linktest request
    char* pDataSendCtrl = AcknowledgeLinktest(rec_buf, nBytesSendCtrl);
    TRACE_MSG(this, "Sending LinkTest.Rsp Control Message to %s\n", m_szAddrConnected);

    SendData(pDataSendCtrl, nBytesSendCtrl);
}

///////////////////////////////////////////////////////////////////////////////
//  char* CHSMSDevice::AcknowledgeLinktest(char *message, UINT& nBytesSend)
//
//  Description:        This function forms and returns the LINKTEST response
//
//  Arguments:  IN      char *message   - LINKTEST request message buffer
//
//              OUT     UINT& nBytesSend - reference, which returns the number
//                      of bytes to send
//
//  Return Value:       see Description
//
//  Comments:           N/A
///////////////////////////////////////////////////////////////////////////////
char* CHSMSDevice::AcknowledgeLinktest(char *message, UINT& nBytesSend)
{
    const int msg_size = 14;
    memset(message,0,msg_size - 4);

    // message length
    int nRevLen = htonl(10);
    memcpy(&message[0], &nRevLen, 4);

    // session ID
    short nID = (short)0xFFFF;
    memcpy(&message[4], &nID, 2);

    // SType
    message[9] = 6;

    // system bytes: are already in message buffer

    nBytesSend  = msg_size;

    return message;
}

///////////////////////////////////////////////////////////////////////////////
//  BOOL CHSMSDevice::IsLinktestRequest(const char *pBuf)
//
//  Description:        Checks whether the received request is LINKTEST or not
//
//  Arguments:  IN      const char *pBuf    - received buffer to be checked
//              OUT     N/A
//
//  Return Value:       BOOL which indicates the checking status
//
//  Comments:           N/A
///////////////////////////////////////////////////////////////////////////////
BOOL CHSMSDevice::IsLinktestRequest(const char *pBuf)
{
    char message[14];

    memset(message, 0, sizeof(message));

    // message length
    int nRevLen = htonl(10);
    memcpy(&message[0], &nRevLen, 4);

    // session(device) ID
    short nID = (short)0xFFFF;
    memcpy(&message[4], &nID, 2);

    //header byte 2: always 0
    //header byte 3: always 0
    //PType is 0

    // SType for LINKTEST request is 5
    message[9] = 5;

    return (BOOL)!memcmp(&message, pBuf, 10);
}

///////////////////////////////////////////////////////////////////////////////
//  void CHSMSDevice::FreeMapUsedPtrs()
//
//  Description:        Releases the m_map_ptrs_used buffers back to 
//                      m_data_vector
//
//  Arguments:  IN      N/A
//              OUT     N/A
//
//  Return Value:       N/A
//
//  Comments:           N/A
///////////////////////////////////////////////////////////////////////////////
void CHSMSDevice::FreeMapUsedPtrs()
{
    if(m_map_ptrs_used.empty())
        return;

    TICKET2DATA::iterator p;

    while((p = m_map_ptrs_used.begin()) !=  m_map_ptrs_used.end())
        ReleaseMapUsedDataItem(p->first);

    pthread_mutex_lock(&m_hMapPtrsUsedMutex);

    // to avoid some weird memory leaks from STL
    if(!m_map_ptrs_used.empty())
        m_map_ptrs_used.clear();

    pthread_mutex_unlock(&m_hMapPtrsUsedMutex);
}

///////////////////////////////////////////////////////////////////////////////
//  void CHSMSDevice::SweepUsedData()
//
//  Description:        Used to free the allocated resources when doing some
//                      closing arrangements.
//
//  Arguments:  IN      N/A
//              OUT     N/A
//
//  Return Value:       N/A
//
//  Comments:           N/A
///////////////////////////////////////////////////////////////////////////////
void CHSMSDevice::SweepUsedData()
{
    // Setting select thread event for terminating itself
    if(m_phEventNotifySelTM)
    {
#ifdef WIN32
        if(SetEvent(m_phEventNotifySelTM) == FALSE)
            TRACE_MSG(this,"SetEvent error!\n");
#else
        if(pthread_cond_signal(m_phEventNotifySelTM))
            PERROR("Cond signal error");
#endif
        m_phEventNotifySelTM_triggered = NULL;
        m_phEventNotifySelTM = NULL;
    }

    // Setting linktest thread event for terminating itself
    if(m_phEventNotifyLT)
    {
#ifdef WIN32
        SetEvent(m_phEventNotifyLT);
        CloseHandle(m_phEventNotifyLT);
#else
        pthread_cond_signal(m_phEventNotifyLT);

        //amargary
        pthread_join(m_hLTThread, NULL);

        pthread_cond_destroy(m_phEventNotifyLT);
        delete m_phEventNotifyLT;
#endif
        m_phEventNotifyLT = NULL;
    }

    WaitQueueErrorNotify();
/*
    pthread_mutex_lock(&m_hDequeAccessMutex);
    m_send_queue.clear();
    pthread_mutex_unlock(&m_hDequeAccessMutex);
*/
    pthread_mutex_lock(&m_hDequeOperationsMutex);
    // releasing all map used pointers
    FreeTimerMapUsedPtrs();
    //FreeMapUsedPtrs();
    pthread_mutex_unlock(&m_hDequeOperationsMutex);
}

///////////////////////////////////////////////////////////////////////////////
//  BOOL CHSMSDevice::DoClosingArrangements()
//
//  Description:        Doing closing arrangements
//
//  Arguments:  IN      N/A
//              OUT     N/A
//
//  Return Value:       Return: TRUE if successed else FALSE
//
//  Comments:           N/A
///////////////////////////////////////////////////////////////////////////////
BOOL CHSMSDevice::DoClosingArrangements()
{
    TRACE_MSG(this, "Entered to DoClosingArrangements().\n");
    TRACE_MSG(this, "Dropping TCP/IP Connection to %s\n", m_szAddrConnected);

//  SweepUsedData();

    if(NOT_CONNECTED == m_ControlState.GetState())
    {
        TRACE_MSG(this, "State already is in NOT_CONNECTED state.\n");
        return FALSE;
    }

    m_ControlState.SetState(NOT_CONNECTED);

    SweepUsedData();

    if(CloseSocket(m_sCurAcceptSocket))
        PERROR("Failed to close the socket m_sCurAcceptSocket");

    //NEED2REVIEW
    // Armen Margaryan, 20/12/2003:
    // The following two lines are added to notify the driver manager
    // class that the driver is in NOT_CONNECTED state.
    // This is needed when the connection to HOST/EQUIPMENT is broken
    if (m_pDrv)
    {
        if(!m_bLinkDisabled)
            m_pDrv->ErrorNotify(CDrvMgr::SIC);
    }

//  m_ControlState.SetState(NOT_CONNECTED);

    TRACE_MSG(this, "State set to NOT_CONNECTED.\n");

#ifdef WIN32
    Sleep(50);
#else
    if(usleep(50000))
        TRACE_MSG(this, "Error in usleep.\n");
#endif

    // in a case of connection loss we are adjusting the environment
    // to listen(connect to) the corresponding port for any incoming(outgoing)
    // connection
    if(!AdjustForIncOutCon())
    {
        TRACE_MSG(this, "Failed to adjust the environment for new connections.\n");
        return FALSE;
    }

    return TRUE;
}

///////////////////////////////////////////////////////////////////////////////
//  BOOL CHSMSDevice::StartSelectTimerThread()
//
//  Description:        Runs the SELECT timer thread
//
//  Arguments:  IN      N/A
//              OUT     N/A
//
//  Return Value:       Return: TRUE if successed else FALSE
//
//  Comments:           N/A
///////////////////////////////////////////////////////////////////////////////
BOOL CHSMSDevice::StartSelectTimerThread()
{
    pthread_t TimerThread;
    TIMER_DATA_PARAMS* tdp = new TIMER_DATA_PARAMS;

#ifdef WIN32        
    tdp->phEvent = CreateEvent(NULL,FALSE,FALSE,NULL);
#else
    tdp->phEvent = new pthread_cond_t;
    // initializing event for timer thread notification
    if(pthread_cond_init(tdp->phEvent, NULL))
    {
        PERROR("Failed to initialize condition variable for Select timer thread");
        delete tdp->phEvent;
        delete tdp;
        return FALSE;
    }

    tdp->phMutex = new pthread_mutex_t;
    if(pthread_mutex_init(tdp->phMutex, NULL))
    {
        PERROR("Failed to initialize mutex for Select timer thread");
        delete tdp->phEvent;
        delete tdp->phMutex;
        delete tdp;
        return FALSE;
    }
#endif

    tdp->timeout = m_initDP.equipment_data.T7;
    tdp->pEC = this;

    // We need to know if it is triggered before we step into the timed wait.
    tdp->pbEventSignalled = new bool(false);

    // set the event before creating the thread.
    m_phEventNotifySelTM_triggered = tdp->pbEventSignalled;
    m_phEventNotifySelTM = tdp->phEvent;

    if (pthread_create(&TimerThread, 0, SelectedTimerThread, (void*)tdp))
    {
        PERROR("pthread_create() failed");
#ifndef WIN32   
        delete tdp->phEvent;
        delete tdp->phMutex;
#endif  
        delete tdp->pbEventSignalled;
        m_phEventNotifySelTM_triggered = NULL;
        m_phEventNotifySelTM = NULL;
        delete tdp;
        return FALSE;
    }

    pthread_detach(TimerThread);
    
    return (BOOL)(tdp->phEvent != NULL);
}

///////////////////////////////////////////////////////////////////////////////
//  void* CHSMSDevice::SelectedTimerThread(void* param)
//
//  Description:        Thread, which is run as a timer for SELECT request,
//                      so if the time is elapsed, the socket disconnection
//                      is initiated by HSMS
//
//  Arguments:  IN      void* param - pointer to TIMER_DATA_PARAMS data
//                      structure
//
//              OUT     N/A
//
//  Return Value:       NULL
//
//  Comments:           N/A
///////////////////////////////////////////////////////////////////////////////
void* CHSMSDevice::SelectedTimerThread(void* param)
{
    TIMER_DATA_PARAMS *pTDP = (CHSMSDevice::TIMER_DATA_PARAMS*) param;
    assert(pTDP->pEC != NULL);
    TRACE_MSG(pTDP->pEC, "- waiting T7(%d) seconds for HSMS connection from Active Entity\n", pTDP->timeout);

#ifdef WIN32

    DWORD rc = 0;
    if (!*pTDP->pbEventSignalled) (DWORD)WaitForSingleObject(pTDP->phEvent, pTDP->timeout * 1000);

    switch (rc)
    {
        case WAIT_OBJECT_0:
            TRACE_MSG(pTDP->pEC, "Successfully ending selected timer thread.\n");
            break;

        case WAIT_TIMEOUT:
            TRACE_MSG(pTDP->pEC, "Selected timer thread timeout.\n");
            TRACE_MSG(pTDP->pEC, "State set to not connected because of T7 timeout.\n");
            pTDP->pEC->DisconnectSocket();

            if(pTDP->pEC->m_pDrv)
                pTDP->pEC->m_pDrv->ErrorNotify(CDrvMgr::T7TO);

            break;
        default:
            pTDP->pEC->PERROR("Unknown error in pthread_cond_timedwait");
            break;
    }
    CloseHandle(pTDP->phEvent);

#else
    pthread_mutex_t hSelectTimerMutex;

    if(pthread_mutex_init(&hSelectTimerMutex, NULL))
    {
        pTDP->pEC->PERROR("Error init mutex");
        return NULL;
    }

    int rc = pthread_mutex_lock(&hSelectTimerMutex);

    if(rc)
    {
        pTDP->pEC->PERROR("Pthread mutex lock");
        return NULL;
    }

    struct timeval now;
    // struct timeb now;           // time when we started waiting
    struct timespec timeout;    // timeout value for the wait function

    gettimeofday(&now, NULL);
    timeout.tv_sec = now.tv_sec + pTDP->timeout;
    timeout.tv_nsec = now.tv_usec * 1000;     // timeval uses microseconds, timespec nanoseconds

    // ftime(&now);
    // timeout.tv_sec = now.time + pTDP->timeout;
    // timeout.tv_nsec = now.millitm * 1000000;  // timeb uses milliseconds, timespec nanoseconds

    if (!*pTDP->pbEventSignalled ) rc = pthread_cond_timedwait(pTDP->phEvent, &hSelectTimerMutex, &timeout);
    else rc = 0; // Triggered already.

    switch (rc)
    {
        case 0:
            TRACE_MSG(pTDP->pEC, "Successfully ending selected timer thread.\n");
            break;

        case ETIMEDOUT:
            TRACE_MSG(pTDP->pEC, "Selected timer thread timeout.\n");
            TRACE_MSG(pTDP->pEC, "State set to not connected because of T7 timeout.\n");
            pTDP->pEC->DisconnectSocket();

            if(pTDP->pEC->m_pDrv)
                pTDP->pEC->m_pDrv->ErrorNotify(CDrvMgr::T7TO);

            break;
        default:
            pTDP->pEC->PERROR("Unknown error in pthread_cond_timedwait");
            break;
    }

    pthread_mutex_unlock(&hSelectTimerMutex);

    pthread_mutex_destroy(&hSelectTimerMutex);
    pthread_cond_destroy(pTDP->phEvent);
    delete pTDP->phEvent;

    pthread_mutex_destroy(pTDP->phMutex);
    delete pTDP->phMutex;

#endif
    delete pTDP->pbEventSignalled;

    pTDP->pEC->m_phEventNotifySelTM_triggered = NULL;
    pTDP->pEC->m_phEventNotifySelTM = NULL;
    delete pTDP;

    return NULL;
}

///////////////////////////////////////////////////////////////////////////////
//  BOOL CHSMSDevice::StartTimerThread(UINT key_ticket, int timeout,
//                                     TimeoutType timeout_type)
//
//  Description:        Starts the timer thread for each primary message sent
//                      to HOST/EQUIPMENT
//
//  Arguments:  IN      UINT key_ticket - key of item in m_map_ptrs_used
//
//                      int timeout - timeout for reply from HOST/EQUIPMENT
//
//                      TimeoutType timeout_type - timeout type
//
//              OUT     N/A
//
//  Return Value:       Return: TRUE if successed else FALSE
//
//  Comments:           N/A
///////////////////////////////////////////////////////////////////////////////
BOOL CHSMSDevice::StartTimerThread(UINT key_ticket, int timeout, TimeoutType timeout_type)
{
    pthread_t hTimerThread;
    std::pair <TIMERTICKET2DATA::iterator, bool > pret;

    TICKET2DATA::iterator pit;
    pthread_mutex_lock(&m_hMapPtrsUsedMutex);

    pit = m_map_ptrs_used.find(key_ticket);

    if(pit == m_map_ptrs_used.end())
    {
        pthread_mutex_unlock(&m_hMapPtrsUsedMutex);

        TRACE_MSG(this, "Failed to find the corresponding key in map!\n");
        return FALSE;
    }

    // creating event for timer thread notification
#ifdef  WIN32
    HANDLE phEventNotifyTM;
    phEventNotifyTM = CreateEvent(NULL,FALSE,FALSE,NULL);

    HANDLE phMutexNotifyTM = NULL;
    bool* pbEventSignalled = NULL;
#else
    pthread_cond_t* phEventNotifyTM;
    phEventNotifyTM = new pthread_cond_t;

    int ret = pthread_cond_init(phEventNotifyTM, NULL);
    if(ret)
    {
        PERROR("Error init timer_map_data condition");
        delete phEventNotifyTM;
        pthread_mutex_unlock(&m_hMapPtrsUsedMutex);
        return FALSE;
    }

    pthread_mutex_t* phMutexNotifyTM = new pthread_mutex_t;
    if(pthread_mutex_init(phMutexNotifyTM, NULL))
    {
        PERROR("Error init timer_map_data mutex");
        delete phMutexNotifyTM;
        delete phEventNotifyTM;
        pthread_mutex_unlock(&m_hMapPtrsUsedMutex);
        return FALSE;
    }

    bool* pbEventSignalled = new bool(false);
#endif

    TIMER_MAP_DATA timer_map_data;
    timer_map_data.pMsg = pit->second.pMsg;
    timer_map_data.nBufSize = pit->second.nBufSize;
    //pit->second.hEvent = hEventNotifyTM;
    timer_map_data.phEvent = phEventNotifyTM;
    timer_map_data.phMutex = phMutexNotifyTM;
    timer_map_data.pbEventSignalled = pbEventSignalled;

    // erasing the corresponding map member
    m_map_ptrs_used.erase(pit);

    pthread_mutex_unlock(&m_hMapPtrsUsedMutex);

    TIMER_DATA_PARAMS* tdp = new TIMER_DATA_PARAMS;
    tdp->nTicket = key_ticket;
    tdp->phEvent = phEventNotifyTM;
    tdp->phMutex = phMutexNotifyTM;
    tdp->pbEventSignalled = pbEventSignalled;
    tdp->timeout = timeout;
    tdp->timeout_type = timeout_type;
    tdp->pEC = this;

    if (pthread_create(&hTimerThread, 0, TimerThread, (void*)tdp))
    {
        PERROR("pthread_create() failed");
#ifdef WIN32
        CloseHandle(phEventNotifyTM);
#else
        pthread_cond_destroy(phEventNotifyTM);
        delete phEventNotifyTM;

        pthread_mutex_destroy(phMutexNotifyTM);
        delete phMutexNotifyTM;

        delete pbEventSignalled;
#endif  
        delete tdp;
        return FALSE;
    }

    //pthread_detach(hTimerThread);

    //CloseHandle(hTimerThread);
    timer_map_data.hWaitThr = hTimerThread; // ??

    pthread_mutex_lock(&m_hMapTimerUsedMutex);

    pret = m_map_timer_used.insert(TIMERTICKET2DATA::value_type(key_ticket,timer_map_data));

    pthread_mutex_unlock(&m_hMapTimerUsedMutex);

    if(pret.second == true)
        TRACE_MSG(this, "Got buffer from map ptrs to timer map.\n");
    else
    {
        TRACE_MSG(this, "Error placing buffer to map. Already exists in timer map.\n");
        // Terminating timer thread and cleaning up if map operation was failed
        pthread_cancel(hTimerThread);

#ifdef WIN32
        CloseHandle(phEventNotifyTM);
#else
        pthread_cond_destroy(phEventNotifyTM);
        delete phEventNotifyTM;

        pthread_mutex_destroy(phMutexNotifyTM);
        delete phMutexNotifyTM;

        delete pbEventSignalled;
#endif
        delete tdp;

        return FALSE;
    }

    return TRUE;
}

///////////////////////////////////////////////////////////////////////////////
//  void* CHSMSDevice::TimerThread(void* param)
//
//  Description:        Timer thread for primary message sent to HOST/EQUIPMENT
//
//  Arguments:  IN      void* param - pointer to TIMER_DATA_PARAMS data
//                      structure
//
//              OUT     N/A
//
//  Return Value:       NULL
//
//  Comments:           N/A
///////////////////////////////////////////////////////////////////////////////
void* CHSMSDevice::TimerThread(void* param)
{
    TIMER_DATA_PARAMS *pTDP = (TIMER_DATA_PARAMS*) param;
    assert(pTDP->pEC != NULL);

#ifdef WIN32

    DWORD rc = (DWORD)WaitForSingleObject(pTDP->phEvent, pTDP->timeout * 1000);
    switch (rc)
    {
        case WAIT_OBJECT_0:
            pTDP->pEC->ReleaseTimerMapUsedDataItem(pTDP->nTicket);
            TRACE_MSG(pTDP->pEC,"Successfully ending timer thread.\n");
            break;

        case WAIT_TIMEOUT:
            if(pTDP->pEC->m_bQuit == FALSE)
            {
                TRACE_MSG(pTDP->pEC, "Timer thread timeout.\n");
                pTDP->pEC->GenerateTimeoutError(pTDP->nTicket, pTDP->timeout_type);
            }
            else
            {
                TRACE_MSG(pTDP->pEC, "Quitting timer thread.\n");
                // releasing the stored data message from map
                ///if(pTDP->timeout_type == CHSMSDevice::T3_TIMEOUT ||
                ///pTDP->timeout_type == CHSMSDevice::T6_TIMEOUT)
                pTDP->pEC->ReleaseTimerMapUsedDataItem(pTDP->nTicket);
            }
            break;
        default:
            pTDP->pEC->ReleaseTimerMapUsedDataItem(pTDP->nTicket);
            pTDP->pEC->PERROR("Unknown error in pthread_cond_timedwait");
            break;
    }

#else

    /*
    pthread_mutex_t hTimerMutex;

    if(pthread_mutex_init(&hTimerMutex, NULL))
    {
        pTDP->pEC->PERROR("Error init mutex");
        delete pTDP;
        return NULL;
    }
    */

    int rc = pthread_mutex_lock(pTDP->phMutex);
    if(rc)
    {
        pTDP->pEC->PERROR("Pthread mutex lock");
        delete pTDP;
        return NULL;
    }
    // struct timeb now;
    struct timeval now;
    struct timespec timeout;    // timeout value for the wait function

    gettimeofday(&now, NULL);
    timeout.tv_sec = now.tv_sec + pTDP->timeout;
    timeout.tv_nsec = now.tv_usec * 1000;     // timeval uses microseconds, timespec nanoseconds

    // ftime(&now);
    // timeout.tv_sec = now.time + pTDP->timeout;
    // timeout.tv_nsec = now.millitm * 1000000;            // timeb uses milliseconds, timespec nanoseconds

    while(!(*pTDP->pbEventSignalled) && !pTDP->pEC->m_bQuit)
    {
        rc = pthread_cond_timedwait(pTDP->phEvent, pTDP->phMutex, &timeout);
        if(rc == ETIMEDOUT)
        {
            break;
        }
    }
    pthread_mutex_unlock(pTDP->phMutex);

    switch (rc)
    {
        case 0:
            pTDP->pEC->ReleaseTimerMapUsedDataItem(pTDP->nTicket);
            TRACE_MSG(pTDP->pEC,"Successfully ending timer thread.\n");
            break;

        case ETIMEDOUT:
            if(pTDP->pEC->m_bQuit == FALSE)
            {
                TRACE_MSG(pTDP->pEC, "Timer thread timeout.\n");
                pTDP->pEC->GenerateTimeoutError(pTDP->nTicket, pTDP->timeout_type);
            }
            else
            {
                TRACE_MSG(pTDP->pEC, "Quitting timer thread.\n");
                // releasing the stored data message from map
                ///if(pTDP->timeout_type == CHSMSDevice::T3_TIMEOUT ||
                ///pTDP->timeout_type == CHSMSDevice::T6_TIMEOUT)
                pTDP->pEC->ReleaseTimerMapUsedDataItem(pTDP->nTicket);
            }

            break;
        default:
            pTDP->pEC->ReleaseTimerMapUsedDataItem(pTDP->nTicket);
            pTDP->pEC->PERROR("Unknown error in pthread_cond_timedwait");
            break;
    }

#endif

    //pthread_cond_destroy(pTDP->phEvent);
    //delete pTDP->phEvent;
    delete pTDP;

    return NULL;
}

///////////////////////////////////////////////////////////////////////////////
//  void* CHSMSDevice::LinktestThread(void* param)
//
//  Description:        LINKTEST thread, which periodically sends LINKTETS
//                      requests
//
//  Arguments:  IN      void* param - pointer to LINKTEST_DATA_PARAMS data 
//                      structure.
//
//              OUT     N/A
//
//  Return Value:       NULL
//
//  Comments:           N/A
///////////////////////////////////////////////////////////////////////////////
void* CHSMSDevice::LinktestThread(void* param)
{
    LINKTEST_DATA_PARAMS *pltdp = (LINKTEST_DATA_PARAMS*) param;
    assert(pltdp->pEC != NULL);
    assert(pltdp->phEvent != NULL);

    LINKTEST_DATA_PARAMS ltdp = *pltdp;
    delete pltdp;

#ifdef WIN32
    
    DWORD rc;

    do{
        rc = (DWORD)WaitForSingleObject(ltdp.phEvent, ltdp.send_timeout * 1000);

        switch (rc)
        {
            case WAIT_OBJECT_0:
                TRACE_MSG(ltdp.pEC,"Successfully ending linktest thread.\n");
                break;

            case WAIT_TIMEOUT:
                ltdp.pEC->SendLinktestRequest();
                break;

            default:
                TRACE_MSG(ltdp.pEC, "Unknown error in pthread_cond_timedwait\n");
                break;
        }
    } while (rc != WAIT_OBJECT_0);
    
#else
    //amargary
    /*
    pthread_mutex_t hLinkTestMutex;

    if(pthread_mutex_init(&hLinkTestMutex, NULL))
    {
        ltdp.pEC->PERROR("Error init mutex");
        return NULL;
    }
    

    int rc = pthread_mutex_lock(&hLinkTestMutex);

    if(rc)
    {
        ltdp.pEC->PERROR("Pthread mutex lock");
        return NULL;
    }
    */
    int rc = pthread_mutex_lock(&ltdp.pEC->m_hMutexLT);
    if(rc)
    {
        ltdp.pEC->PERROR("Pthread mutex lock");
        return NULL;
    }

    // struct timeb now;           // time when we started waiting
    struct timeval now;
    struct timespec timeout;    // timeout value for the wait function

    do{

        gettimeofday(&now, NULL);
        timeout.tv_sec = now.tv_sec + ltdp.send_timeout;
        timeout.tv_nsec = now.tv_usec * 1000;     // timeval uses microseconds, timespec nanoseconds

        // ftime(&now);
        // timeout.tv_sec = now.time + ltdp.send_timeout;
        // timeout.tv_nsec = now.millitm * 1000000;  // timeb uses milliseconds, timespec nanoseconds

        //amargary
        //rc = pthread_cond_timedwait(ltdp.phEvent, &hLinkTestMutex, &timeout);
        rc = pthread_cond_timedwait(ltdp.phEvent, &ltdp.pEC->m_hMutexLT, &timeout);

        switch (rc)
        {
            case 0:
                TRACE_MSG(ltdp.pEC,"Successfully ending linktest thread.\n");
                //delete ltdp.phEvent;
                break;

            case ETIMEDOUT:
                ltdp.pEC->SendLinktestRequest();
                break;
    
            default:
                ltdp.pEC->PERROR("Unknown error in pthread_cond_timedwait");
                break;
        }

    } while(rc != 0);

    //amargary
    //pthread_mutex_unlock(&hLinkTestMutex);
    pthread_mutex_unlock(&ltdp.pEC->m_hMutexLT);

    //pthread_mutex_destroy(&hLinkTestMutex);

#endif

    return NULL;
}

///////////////////////////////////////////////////////////////////////////////
//  BOOL CHSMSDevice::StartLinktestThread()
//
//  Description:        Starts the LINKTEST timer thread
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       BOOL, which indicates the status of operation
//
//  Comments:           N/A
///////////////////////////////////////////////////////////////////////////////
BOOL CHSMSDevice::StartLinktestThread()
{
#ifdef WIN32
    m_phEventNotifyLT = CreateEvent(NULL,FALSE,FALSE,NULL);;
#else
    m_phEventNotifyLT =  new pthread_cond_t;

    if(pthread_cond_init(m_phEventNotifyLT, NULL))
    {
        PERROR("Error init m_phEventNotifyLT condition");
        return FALSE;
    }
#endif

    LINKTEST_DATA_PARAMS* ltdp = new LINKTEST_DATA_PARAMS;
    ltdp->phEvent = m_phEventNotifyLT;
    ltdp->send_timeout = m_initDP.host_data.CA;
    ltdp->pEC = this;
    //DWORD iThread;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    //pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);
    pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_JOINABLE);

    if (pthread_create(&m_hLTThread, &attr/*0*/, LinktestThread, (void*)ltdp))
    {
        PERROR("linktest pthread_create() failed");
        return FALSE;
    }

    //pthread_detach(m_hLTThread);

    return TRUE;
}

///////////////////////////////////////////////////////////////////////////////
//  BOOL CHSMSDevice::ReleaseTimerMapUsedDataItem(UINT nTicket)
//
//  Description:        Releases the corresponding item from timer map and 
//                      takes it back to m_data_vector
//
//  Arguments:  IN      UINT nTicket - key for corresponding item in timer map
//
//              OUT     N/A
//
//  Return Value:       TRUE if successed to release from map, FALSE if didn't
//                      find such key in map
//
//  Comments:           N/A
///////////////////////////////////////////////////////////////////////////////
BOOL CHSMSDevice::ReleaseTimerMapUsedDataItem(UINT nTicket)
{
    TIMERTICKET2DATA::iterator pit;

    pthread_mutex_lock(&m_hMapTimerUsedMutex);

    pit = m_map_timer_used.find(nTicket);

    if(pit == m_map_timer_used.end())
    {
        pthread_mutex_unlock(&m_hMapTimerUsedMutex);
        TRACE_MSG(this, "Attempt to release the incorrect pointer from m_map_timer_used %d!\n",nTicket);
        return FALSE;
    }
    char* ptr_data = pit->second.pMsg;
    int nBufSize = pit->second.nBufSize;

    //if(pit->second.hEvent)
    //  CloseHandle(pit->second.hEvent);
    if(pit->second.phEvent)
    {
#ifdef WIN32
        CloseHandle(pit->second.phEvent);
#else
        pthread_cond_destroy(pit->second.phEvent);
        delete pit->second.phEvent;
#endif
    }

    if(pit->second.phMutex)
    {
#ifdef WIN32

#else
        pthread_mutex_destroy(pit->second.phMutex);
        delete pit->second.phMutex;
#endif
    }

    if(pit->second.pbEventSignalled)
    {
        delete pit->second.pbEventSignalled;
    }

    // relocating native buffer
    GetVectorItemBack(ptr_data, nBufSize);

    // removing the corresponding item from map
    m_map_timer_used.erase(pit);

    pthread_mutex_unlock(&m_hMapTimerUsedMutex);


    TRACE_MSG(this, "Released primary msg buffer with ticket %d!\n",nTicket);
    // diagnostics here
    DataBuffersDiagnostics("Inside ReleaseTimerMapUsedDataItem, after getting back buffer:");

    return TRUE;
}

///////////////////////////////////////////////////////////////////////////////
//  void CHSMSDevice::DisconnectSocket()
//
//  Description:        Disconnects the socket
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       N/A
//
//  Comments:           Here the disconnect of socket happens implicitly, that
//                      is, this function just sends the SEPARATE request to
//                      other side(HOST/EQUIPMENT), so the reaction of this 
//                      will be disconnection.
///////////////////////////////////////////////////////////////////////////////
void CHSMSDevice::DisconnectSocket()
{
    SendSeparateReq();
}

///////////////////////////////////////////////////////////////////////////////
// char* CHSMSDevice::ComposeErrorMsg(char *old_message, 
//                                    UINT nOldMessageBufBytes, 
//                                    UINT& nNewMessageBufBytes,
//                                    UINT& nBytesSend
//                                    ErrorType error_type)
//
//  Description:        Composes and returns the error message
//
//  Arguments:  IN      char *old_message - pointer to buffer of old(previous)
//                      message, which can be used for sending the error
//                      message if its size is large enough for it
//
//                      UINT nOldMessageBufBytes - old message buffer size
//
//              OUT     UINT& nNewMessageBufBytes - reference new message 
//                      buffer size. Used for further SendData(...) from 
//                      calling function
//
//                      UINT& nBytesSend - reference to number of bytes to send
//
//  Return Value:       See Description
//
//  Comments:           N/A
///////////////////////////////////////////////////////////////////////////////
char* CHSMSDevice::ComposeErrorMsg(char *old_message, UINT nOldMessageBufBytes, 
                                    UINT& nNewMessageBufBytes, UINT& nBytesSend,
                                    ErrorType error_type)
{
    BOOL bGetBackNativeBuf = FALSE;
    char* pSendBuf = old_message;
    char add_bytes[2] = {33, 10}; // 2 additional bytes array
    nBytesSend = 14 + 10 + 2;     // 2 additional bytes added: 33 and 10

    nNewMessageBufBytes = nOldMessageBufBytes;
    // here need to take into account that old_message buffer can be not big enough
    if(nOldMessageBufBytes < nBytesSend)
    {
        pSendBuf = GetVectorLastDataItem(nBytesSend, &nNewMessageBufBytes);
        assert(pSendBuf != NULL);
        bGetBackNativeBuf = TRUE;
    }

    // first need to copy 2 additional bytes to data field
    memcpy(&pSendBuf[14], &add_bytes, 2);

    // then copying old message header to new message data field
    memcpy(&pSendBuf[14 + 2], &old_message[4], 10);

    // message length
    int nRevLen = htonl(nBytesSend - 4);
    memcpy(&pSendBuf[0], &nRevLen, 4);

    // session(device) ID remains the same as in request
    memcpy(&pSendBuf[4], &old_message[4], 2);

    switch(error_type) {

    case ERROR_UNKNOWN_DEVICE_ID:
        pSendBuf[6] = 9; // header byte 2: S9
        pSendBuf[7] = 1; // header byte 3: F1
        break;

    case ERROR_UNKNOWN_STREAM:
        pSendBuf[6] = 9; // header byte 2: S9
        pSendBuf[7] = 3; // header byte 3: F3
        break;

    case ERROR_UNKNOWN_FUNCTION:
        pSendBuf[6] = 9; // header byte 2: S9
        pSendBuf[7] = 5; // header byte 3: F5
        break;

    case ERROR_REPLY_TIMEOUT:
        pSendBuf[6] = 9; // header byte 2: S9
        pSendBuf[7] = 9; // header byte 3: F9
        break;
    }
    
    pSendBuf[8] = 0; // PType is 0
    pSendBuf[9] = 0; // SType for data messages

    // system bytes 10-13 will be set by SendData function
    
    if(bGetBackNativeBuf)
        GetVectorItemBack(old_message, nOldMessageBufBytes); // getting back to vector the message buffer

    return pSendBuf;
}

///////////////////////////////////////////////////////////////////////////////
//  char* CHSMSDevice::ExtractBufferFromTimerMap(UINT nTicket, int& nBufBytes)
//
//  Description:        Extracts and returns the buffer from timer map for some
//                      reasons
//
//  Arguments:  IN      UINT nTicket - key of timer map item to extract
//
//              OUT     int& nBufBytes  - returns the number of bytes in
//                      extracted buffer
//
//  Return Value:       See Description
//
//  Comments:           N/A
///////////////////////////////////////////////////////////////////////////////
char* CHSMSDevice::ExtractBufferFromTimerMap(UINT nTicket, int& nBufBytes)
{
    TIMERTICKET2DATA::iterator pit;
    pthread_mutex_lock(&m_hMapTimerUsedMutex);

    pit = m_map_timer_used.find(nTicket);

    if(pit == m_map_timer_used.end())
    {
        pthread_mutex_unlock(&m_hMapTimerUsedMutex);

        TRACE_MSG(this, "Attempt to access the incorrect pointer from m_map_timer_used!\n");
        return NULL;
    }

    char* ptr_data = pit->second.pMsg;
    nBufBytes = pit->second.nBufSize;
    
    // closing the corresponding timer thread handle
    ///if(pit->second.hWaitThr)
    /// CloseHandle(pit->second.hWaitThr);

    // closing the corresponding event handle
    if(pit->second.phEvent)
    {
#ifdef WIN32
        CloseHandle(pit->second.phEvent);
#else
        pthread_cond_destroy(pit->second.phEvent);
        delete pit->second.phEvent;
#endif
    }

    if(pit->second.phMutex)
    {
#ifdef WIN32
#else
        pthread_mutex_destroy(pit->second.phMutex);
        delete pit->second.phMutex;
#endif
    }

    if(pit->second.pbEventSignalled)
    {
        delete pit->second.pbEventSignalled;
    }

    // removing the corresponding item from map
    m_map_timer_used.erase(pit);

    pthread_mutex_unlock(&m_hMapTimerUsedMutex);

    TRACE_MSG(this, "Extracted timer map member, now its size is %d.\n", m_map_timer_used.size());

    return ptr_data;
}

///////////////////////////////////////////////////////////////////////////////
//  char* CHSMSDevice::ExtractBufferFromMap(UINT nTicket,  int& nBufBytes)
//
//  Description:        Extracts and returns the buffer from map for some
//                      reasons
//
//  Arguments:  IN      UINT nTicket - key of map item to extract
//
//              OUT     int& nBufBytes  - returns the number of bytes in
//                      extracted buffer
//
//  Return Value:       See Description
//
//  Comments:           N/A
///////////////////////////////////////////////////////////////////////////////
char* CHSMSDevice::ExtractBufferFromMap(UINT nTicket,  int& nBufBytes)
{
    TICKET2DATA::iterator pit;

    pthread_mutex_lock(&m_hMapPtrsUsedMutex);

    pit = m_map_ptrs_used.find(nTicket);

    if(pit == m_map_ptrs_used.end())
    {
        pthread_mutex_unlock(&m_hMapPtrsUsedMutex);

        TRACE_MSG(this, "Attempt to access the incorrect pointer from m_map_ptrs_used!\n");
        return NULL;
    }

    char* ptr_data = pit->second.pMsg;
    nBufBytes = pit->second.nBufSize;

    // removing the corresponding item from map
    m_map_ptrs_used.erase(pit);

    pthread_mutex_unlock(&m_hMapPtrsUsedMutex);

    //TRACE_MSG(this, "Extracted map member, now its size is %d.\n",m_map_ptrs_used.size());

    return ptr_data;
}

///////////////////////////////////////////////////////////////////////////////
//  void CHSMSDevice::SendErrorMessage(UINT nTicket, ErrorType error_type,
//                                     BOOL bUseTimerMap)
//
//  Description:        Sends error message
//
//  Arguments:  IN      UINT nTicket - key of "old" buffer in map
//                      
//                      ErrorType error_type - error type to send.
//                      
//                      BOOL bUseTimerMap - boolean indicating, whether to get
//                      the buffer from m_map_timer_used or from 
//                      m_map_ptrs_used
//
//              OUT     N/A
//
//  Return Value:       N/A
//
//  Comments:           N/A
///////////////////////////////////////////////////////////////////////////////
void CHSMSDevice::SendErrorMessage(UINT nTicket, ErrorType error_type, BOOL bUseTimerMap)
{
    UINT nBytesSend;
    // extracting buffer from map used to send an error as primary
    char* old_message = NULL;
    int nOldBufBytes;

    if(bUseTimerMap)
        old_message = ExtractBufferFromTimerMap(nTicket, nOldBufBytes);
    else
        old_message = ExtractBufferFromMap(nTicket, nOldBufBytes);

    if(old_message == NULL)
    {
        TRACE_MSG(this, "Failed to get right buffer from timer map.\n");
        return;
    }
    else
    {
        if(m_initDP.device_type == DEVICE_EQUIPMENT)
        {
            UINT nNewBufBytes;
            char* pMsg = ComposeErrorMsg(old_message, nOldBufBytes, nNewBufBytes, 
                                        nBytesSend, error_type);
            if(pMsg)
            {
                TRACE_MSG(this, "Sending Error message to %s\n", m_szAddrConnected);
                SendData(pMsg, nBytesSend, nNewBufBytes);
            }
            else
                TRACE_MSG(this, "Failed to send the error message\n");
        }
        else
        {
            // just getting back to vector the used message buffer
            GetVectorItemBack(old_message, nOldBufBytes);
        }
    }

    if (m_pDrv)
    {
        CDrvMgr::eHSMSERRORS error_notify(CDrvMgr::UNKID);// default to UNKNOWN ID

        switch(error_type) {
        case ERROR_UNKNOWN_DEVICE_ID:
            error_notify = CDrvMgr::UNKID;
            break;
        case ERROR_UNKNOWN_STREAM:
            error_notify = CDrvMgr::UNKST;
            break;
        case ERROR_UNKNOWN_FUNCTION:
            error_notify = CDrvMgr::UNKFU;
            break;
        case ERROR_REPLY_TIMEOUT:
            error_notify = CDrvMgr::REPTO;
            break;
        }

        m_pDrv->ErrorNotify(error_notify, nTicket);
    }
}

///////////////////////////////////////////////////////////////////////////////
//  void CHSMSDevice::GenerateTimeoutError(UINT nTicket,
//                                         TimeoutType timeout_type)
//
//  Description:        Generates and sends timeout error message to HOST
//
//  Arguments:  IN      UINT nTicket - key of "old" buffer in map
//                      
//                      TimeoutType timeout_type - timeout type
//
//              OUT     N/A
//
//  Return Value:       N/A
//
//  Comments:           N/A
///////////////////////////////////////////////////////////////////////////////
void CHSMSDevice::GenerateTimeoutError(UINT nTicket, TimeoutType timeout_type)
{
    switch(timeout_type) {

    case T3_TIMEOUT:
        SendErrorMessage(nTicket, ERROR_REPLY_TIMEOUT, TRUE);
        break;
//  case T8_TIMEOUT:
//      break;
    case T6_TIMEOUT:
        ReleaseTimerMapUsedDataItem(nTicket);
        
        if(m_ControlState.GetState() == SELECTED)
        {
            DisconnectSocket();
        }
        else
        {
            DoClosingArrangements();
        }
        
        TRACE_MSG(this, "T6 timeout error.\n");
        break;

    default:
        TRACE_MSG(this, "Unknown error type generated, just releasing the used buffer.\n");
        ReleaseTimerMapUsedDataItem(nTicket);
    }

}

///////////////////////////////////////////////////////////////////////////////
//  BOOL CHSMSDevice::KillCorrespWaitTimer(UINT nTicket)
//
//  Description:        Sets event in timer map to end up timer thread
//
//  Arguments:  IN      UINT nTicket - map key of item
//
//              OUT     N/A
//
//  Return Value:       BOOL indicating the status of operation
//
//  Comments:           N/A
///////////////////////////////////////////////////////////////////////////////
BOOL CHSMSDevice::KillCorrespWaitTimer(UINT nTicket)
{
    TIMERTICKET2DATA::iterator pit;
    pthread_mutex_lock(&m_hMapTimerUsedMutex);

    pit = m_map_timer_used.find(nTicket);

    if(pit == m_map_timer_used.end())
    {
        pthread_mutex_unlock(&m_hMapTimerUsedMutex);

        TRACE_MSG(this, "Attempt to access incorrect pointer from m_map_timer_used!\n");
        return FALSE;
    }

    // First need to detach thread in order thread could free its resources
#ifdef WIN32
    if(pit->second.hWaitThr.p)
#else
    if(pit->second.hWaitThr)
#endif
    {
        pthread_detach(pit->second.hWaitThr);
        pit->second.bIsDetached = TRUE;
    }

    // setting the corresponding event pointer from map
    if(pit->second.phEvent)
    {
#ifdef WIN32
        SetEvent(pit->second.phEvent);
#else
        if(pthread_mutex_lock(pit->second.phMutex))
            PERROR("Error in pthread_mutex_lock");

        *pit->second.pbEventSignalled = true;

        if(pthread_cond_signal(pit->second.phEvent))
            PERROR("Error in pthread_cond_signal");

        pthread_mutex_unlock(pit->second.phMutex);
#endif
    }

    pthread_mutex_unlock(&m_hMapTimerUsedMutex);

    return TRUE;
}

///////////////////////////////////////////////////////////////////////////////
//  BOOL CHSMSDevice::IsSeparateRequest(const char *pBuf)
//
//  Description:        Checks whether the received request is SEPARATE or not
//
//  Arguments:  IN      const char *pBuf    - received buffer to be checked
//
//              OUT     N/A
//
//  Return Value:       BOOL which indicates the checking status
//
//  Comments:           N/A
///////////////////////////////////////////////////////////////////////////////
BOOL CHSMSDevice::IsSeparateRequest(const char *pBuf)
{
    char message[14];

    memset(message, 0, sizeof(message));

    // message length
    int nRevLen = htonl(10);
    memcpy(&message[0], &nRevLen, 4);
    
    // session(device) ID
    short nID = (short)0xFFFF;
    memcpy(&message[4], &nID, 2);

    //header byte 2: always 0
    //header byte 3: always 0
    //PType is 0

    // SType for SEPARATE request is 9
    message[9] = 9;

    return (BOOL)!memcmp(&message, pBuf, 10);
}

///////////////////////////////////////////////////////////////////////////////
//  SendRejectRequest(UINT nTicket, RejectReason reason)
//
//  Description:        Sends reject request
//
//  Arguments:  IN      UINT nTicket - key for locating the buffer in map
//
//                      RejectReason reason - reject reason
//
//              OUT     N/A
//
//  Return Value:       N/A
//
//  Comments:           N/A
///////////////////////////////////////////////////////////////////////////////
void CHSMSDevice::SendRejectRequest(UINT nTicket, RejectReason reason)
{
    // first extracting message buffer from map
    int nOldBufBytes;
    char* msg = ExtractBufferFromMap(nTicket, nOldBufBytes);
    if(msg == NULL)
    {
        TRACE_MSG(this, "Failed to get right buffer from map.\n");
        return;
    }
    UINT nBytesSend = 14;
    assert((UINT)nOldBufBytes >= nBytesSend);
    int nRevLen = htonl(10); // message length
    memcpy(&msg[0], &nRevLen, 4);

    // session ID remains the same as in request

    //header byte 2:
    if (reason == PNS)
        msg[6] = msg[8];
    else
        msg[6] = msg[9];

    CDrvMgr::eHSMSERRORS error_notify(CDrvMgr::UNKID);// default to UNKNOWN ID

    //header byte 3: Reason Code
    switch(reason) {
    case SNS:
        msg[7] = 1;
        error_notify = CDrvMgr::SNS;
        break;
    case PNS:
        msg[7] = 2;
        error_notify = CDrvMgr::PNS;
        break;
    case TNO:
        msg[7] = 3;
        error_notify = CDrvMgr::TNO;
        break;
    case ENS:
        msg[7] = 4;
        error_notify = CDrvMgr::ENS;
        break;
    }

    //PType is 0
    msg[8] = 0;

    // SType
    msg[9] = 7;

    // system bytes: remain the same as in request

    // Need to add to m_map_ptrs_used before sending
    AddToMapUsedDataItem(msg, nOldBufBytes, nTicket);

    TRACE_MSG(this, "Sending Reject.Req Control Message to %s\n", m_szAddrConnected);
    SendData(msg, nBytesSend);
    
    if(m_pDrv)
        m_pDrv->ErrorNotify(error_notify, nTicket);
}

///////////////////////////////////////////////////////////////////////////////
//  BOOL CHSMSDevice::CheckForStreamAndFunction(UINT nTicket, BYTE stream,
//                                              BYTE function)
//
//  Description:        This function is used to check the stream and function
//                      range, it sends the error message to HOST in a case if
//                      one of those values is out of its range
//
//  Arguments:  IN      UINT nTicket   - ticket of corresponding message
//                      
//                      BYTE stream   - stream
//
//                      BYTE function - function
//
//              OUT     N/A
//
//  Return Value:       TRUE if in valid range, else FALSE 
//
//  Comments:           N/A
///////////////////////////////////////////////////////////////////////////////
BOOL CHSMSDevice::CheckForStreamAndFunction(UINT nTicket, BYTE stream, BYTE function)
{
    if(stream > 13)
    {
        SendErrorMessage(nTicket, ERROR_UNKNOWN_STREAM, FALSE);
        return FALSE;
    }

    if(function > 63)
    {
        SendErrorMessage(nTicket, ERROR_UNKNOWN_FUNCTION, FALSE);
        return FALSE;
    }

    return TRUE;
}

///////////////////////////////////////////////////////////////////////////////
//  char* CHSMSDevice::AcknowledgeDeselect(char *message, UINT &nBytesSend,
//                                           BYTE DeselectStatus)
//
//  Description:        This function forms and returns DESELECT response
//
//  Arguments:  IN      char *message - DESELECT request message
//                      
//                      BYTE DeselectStatus - DESELECT status
//
//              OUT     UINT& nBytesSend - reference, which returns number of
//                      bytes to send
//
//  Return Value:       see Description
//
//  Comments:           N/A
///////////////////////////////////////////////////////////////////////////////
char* CHSMSDevice::AcknowledgeDeselect(char *message, UINT &nBytesSend, BYTE DeselectStatus)
{
    nBytesSend = 14;

    // message length
    int nRevLen = htonl(10);
    memcpy(&message[0], &nRevLen, 4);

    // session ID remains the same as in request

    //header byte 2: always 0
    message[6] = 0;

    //header byte 3: Deselect Status
    message[7] = DeselectStatus;

    //PType is 0
    message[8] = 0;

    // SType
    message[9] = 4;

    // system bytes: remains the same as in request

    return message;
}

///////////////////////////////////////////////////////////////////////////////
//  void CHSMSDevice::HandleDeselectRequest(char *rec_buf, int nRecBytes)
//
//  Description:        This function handles DESELECT request
//
//  Arguments:  IN      char* rec_buf - DESELECT request message
//
//                      int nRecBytes - actual size of rec_buf buffer
//
//              OUT     N/A
//
//  Return Value:       N/A
//
//  Comments:           N/A
///////////////////////////////////////////////////////////////////////////////
void CHSMSDevice::HandleDeselectRequest(char* rec_buf, int nRecBytes)
{
    UINT nBytesSendCtrl, nTicket;
    memcpy(&nTicket, &rec_buf[10], 4);
    assert(nRecBytes >= 14);

    BYTE DeselectStatus = 2;

    switch(m_ControlState.GetState())
    {
        case NOT_SELECTED:
            TRACE_MSG(this, "ERROR: Deselect Status = 1\n");
            DeselectStatus = 1;
            break;

        case SELECTED:
            TRACE_MSG(this, "Deselect Status = 0\n");
            DeselectStatus = 0;
            break;

        case NOT_CONNECTED:
            //Deselect can not be received in NOT_CONNECTED state
            break;
    }

    // getting acknowledge data for Deselect request
    char* pDataSendCtrl  = AcknowledgeDeselect(rec_buf, nBytesSendCtrl, DeselectStatus);

    TRACE_MSG(this, "Sending Deselect.Rsp Control Message to %s\n", m_szAddrConnected);
    SendData(pDataSendCtrl, nBytesSendCtrl);
}

///////////////////////////////////////////////////////////////////////////////
//  void CHSMSDevice::FreeTimerMapUsedPtrs()
//
//  Description:        Sets all events in timer threads in order to end up and
//                      return the taken buffers
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       N/A
//
//  Comments:           N/A
///////////////////////////////////////////////////////////////////////////////
void CHSMSDevice::FreeTimerMapUsedPtrs()
{
    if(m_map_timer_used.empty())
        return;

    TIMERTICKET2DATA::iterator p;

    std::vector<TIMER_DATA> tm_data_vec;
    int i, ret;
    int* status;

    pthread_mutex_lock(&m_hMapTimerUsedMutex);

    // if we still have some pended timer threads, then we need to close them
    for(p = m_map_timer_used.begin(); p != m_map_timer_used.end(); p++)
    {
        TIMER_DATA tm_data;
        if(p->second.phEvent)
        {
            tm_data.phEvent =  p->second.phEvent;
            tm_data.phMutex =  p->second.phMutex;
            tm_data.pbEventSignalled =  p->second.pbEventSignalled;
            tm_data.hThread = p->second.hWaitThr;
            tm_data.nTicket = p->first;

            // forming vector of hThread, hEvent, nTicket structs
            tm_data_vec.push_back(tm_data);
        }
    }

    pthread_mutex_unlock(&m_hMapTimerUsedMutex);

    TRACE_MSG(this, "Size of m_map_timer_used before join %d\n", m_map_timer_used.size());
    
    // in this loop just setting the event for each thread
    int nTMVecSize = tm_data_vec.size();

    for(i = 0; i < nTMVecSize; i++)
    {
#ifdef WIN32
        SetEvent(tm_data_vec[i].phEvent);
#else
        ret = pthread_mutex_lock(tm_data_vec[i].phMutex);
        if(ret)
        {
            PERROR("Error in pthread_mutex_lock");
        }

        *tm_data_vec[i].pbEventSignalled = true;

        ret = pthread_cond_signal(tm_data_vec[i].phEvent);
        if(ret)
        {
            PERROR("Error in pthread_cond_signal");
        }

        pthread_mutex_unlock(tm_data_vec[i].phMutex);
#endif

        if(IsValidJoinableTimerMapItem(tm_data_vec[i].nTicket))
        {
            ret = pthread_join(tm_data_vec[i].hThread, (void**) &status);
            if(ret)
            {
                PERROR("Error joining timer thread");
            }
        }
        else
        {
#ifdef WIN32
        Sleep(50);
#else
        if(usleep(50000))
            TRACE_MSG(this, "Error in usleep.\n");
#endif
        }
    }

    // to avoid some weird memory leak messages from STL
    if(!tm_data_vec.empty())
        tm_data_vec.clear();

    TRACE_MSG(this, "Size of m_map_timer_used after join %d\n", m_map_timer_used.size());

    //pthread_mutex_lock(&m_hMapTimerUsedMutex);
    //if(!m_map_timer_used.empty())
    //  m_map_timer_used.clear();
    //pthread_mutex_unlock(&m_hMapTimerUsedMutex);
}

///////////////////////////////////////////////////////////////////////////////
//  void CHSMSDevice::DisableLink()
//
//  Description:        This interface function is used to disable link between
//                      HOST and EQUIPMENT
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       N/A
//
//  Comments:           N/A
///////////////////////////////////////////////////////////////////////////////
void CHSMSDevice::DisableLink()
{
    //amargary: 17.01.2006 : host disable/enable link
    //if(m_bLinkDisabled || m_initDP.device_type == DEVICE_HOST)
    if(m_bLinkDisabled)
    {
        return;
    }
    m_bLinkDisabled = TRUE;

    if(m_ControlState.GetState() == SELECTED)
        DisconnectSocket();
}

///////////////////////////////////////////////////////////////////////////////
//  void CHSMSDevice::EnableLink()
//
//  Description:        This interface function is used to enable link between
//                      HOST and EQUIPMENT
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       N/A
//
//  Comments:           N/A
///////////////////////////////////////////////////////////////////////////////
void CHSMSDevice::EnableLink()
{
    //amargary: 17.01.2006 : host disable/enable link
    //if(m_initDP.device_type == DEVICE_HOST)
        //return;

    m_bLinkDisabled = FALSE;

    //amargary: 17.01.2006 : host disable/enable link
    if(m_initDP.device_type == DEVICE_HOST)
    {
        m_ControlState.SetState(NOT_CONNECTED);
    }
}

///////////////////////////////////////////////////////////////////////////////
//  void CHSMSDevice::SetSpool(BOOL bSpoolOn)
//
//  Description:        Sets spooling ON/OFF
//
//  Arguments:  IN      BOOL bSpoolOn - if TRUE then sets spooling on, esle off
//
//              OUT     N/A
//
//  Return Value:       N/A
//
//  Comments:           N/A
///////////////////////////////////////////////////////////////////////////////
void CHSMSDevice::SetSpool(BOOL bSpoolOn)
{
    m_bSpoolOn = bSpoolOn;
}

///////////////////////////////////////////////////////////////////////////////
//  void CHSMSDevice::RenewTicket(char *pMsgBuf, UINT nBufSize, UINT nTicket)
//
//  Description:        External interface for AddToMapUsedDataItem().
//                      Used to add new map entry with some key(ticket) for a
//                      buffer got with GetNextFreeMsgBuf(...)
//
//  Arguments:  IN      See the AddToMapUsedDataItem()
//
//              OUT     N/A
//
//  Return Value:       N/A
//
//  Comments:           The purpose of this function is to add new map entry
//                      with new ticket(key) value. Used, when client app.
//                      can't use the buffer of received primary message to
//                      send the reply(secondary) message, which has already
//                      some map entry. So the decision is to DropTicket(...)
//                      of message received, then to take new buffer with
//                      GetNextFreeMsgBuf(...) and then it's very important to
//                      RenewTicket(...) with current(which is actually the
//                      same received ticket) ticket value. And only after that
//                      client can call SendSECSMessage(...) to reply to 
//                      received message.
///////////////////////////////////////////////////////////////////////////////
void CHSMSDevice::RenewTicket(char *pMsgBuf, UINT nBufSize, UINT nTicket)
{
    AddToMapUsedDataItem(pMsgBuf, nBufSize, nTicket);
}

///////////////////////////////////////////////////////////////////////////////
//  BOOL CHSMSDevice::DropQueueItemTicket(UINT nTicket)
//
//  Description:        Interface function used to eliminate the message with
//                      nTicket from send queue
//
//  Arguments:  IN      UINT nTicket - ticket of message to eliminate from send
//                      queue
//
//              OUT     N/A
//
//  Return Value:       BOOL, which indicates operation status
//
//  Comments:           N/A
///////////////////////////////////////////////////////////////////////////////
BOOL CHSMSDevice::DropQueueItemTicket(UINT nTicket)
{
    pthread_mutex_lock(&m_hDequeAccessMutex);

    BOOL bRemoved = FALSE;
    DEQUE_DATA_MESSAGES::iterator p;

    for(p = m_send_queue.begin(); p != m_send_queue.end(); p++)
    {
        if(p->nTicket == nTicket)
        {
            ReleaseMapUsedDataItem(nTicket);

            if(m_send_queue.erase(p) != m_send_queue.end())
                bRemoved = TRUE;

            break;
        }
    }

    pthread_mutex_unlock(&m_hDequeAccessMutex);

    if(!bRemoved)
        TRACE_MSG(this, "Attempt to release incorrect queue item from m_send_queue %d!\n",nTicket);

    return bRemoved;
}

///////////////////////////////////////////////////////////////////////////////
//  CHSMSDevice::INIT_DATA_PARAMS CHSMSDevice::GetInitialDataParams()
//
//  Description:        This function returns the initial data used for class
//                      construction
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       see Description
//
//  Comments:           N/A
///////////////////////////////////////////////////////////////////////////////
CHSMSDevice::INIT_DATA_PARAMS CHSMSDevice::GetInitialDataParams()
{
    return m_initDP;
}

///////////////////////////////////////////////////////////////////////////////
//  void CHSMSDevice::AcknowledgeDataMessage(char *message)
//
//  Description:        This function is used only for testing purposes for 
//                      replying to data messages directly from HSMS library
//
//  Arguments:  IN      char *message - data message to acknowledge
//
//              OUT     N/A
//
//  Return Value:       N/A
//
//  Comments:           N/A
///////////////////////////////////////////////////////////////////////////////
void CHSMSDevice::AcknowledgeDataMessage(char *message)
{
    const UINT msg_size = 14;
    char buf_send[msg_size];

    memset(buf_send, 0, sizeof(buf_send));

    // message length
    int nRevLen = htonl(10);
    memcpy(&buf_send[0], &nRevLen, 4);

    // copying device ID
    memcpy(&buf_send[4], &message[4], 2);

    // copying the header byte 2 and setting W bit(bit 7) to 0
    buf_send[6] = message[6] & 0x7F;

    //copying the header byte 3 and adding 1 for making it reply message
    buf_send[7] = message[7] + 1;

    // PType
    //buf_send[8] = 0;

    // SType
    //buf_send[9] = 0;

    // system bytes: should be copied
    memcpy(&buf_send[10], &message[10], 4);

    memcpy(message, buf_send, msg_size);
    SendData(message, msg_size, TRUE);
}

///////////////////////////////////////////////////////////////////////////////
//  void CHSMSDevice::SendSelectRequest()
//
//  Description:        Sends SELECT request
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       N/A
//
//  Comments:           N/A
///////////////////////////////////////////////////////////////////////////////
void CHSMSDevice::SendSelectRequest()
{
    const int msg_size = 14;
    UINT rec_buf_size;

    char* message = GetVectorLastDataItem(14, &rec_buf_size);
    assert(message != NULL);
    memset(message, 0, msg_size);

    // message length
    int nRevLen = htonl(10);
    memcpy(&message[0], &nRevLen, 4);

    // session(device) ID
    short nID = (short)0xFFFF;
    memcpy(&message[4], &nID, 2);

    //header byte 2: always 0
    //header byte 3: always 0
    //PType is 0

    // SType
    message[9] = 1;

    // system bytes:
    m_nTicketOdd += m_cnTicketInc;//m_nTicket++;
    UINT nTicketBE = htonl(/*m_nTicket*/m_nTicketOdd);  // converting to big endian format
    memcpy(&message[10], &nTicketBE, 4);

    // moving taken pointer to map of used pointers
    AddToMapUsedDataItem(message, rec_buf_size/*msg_size*/,m_nTicketOdd);

    TRACE_MSG(this, "Sending Select.Req Control Message to %s\n", m_szAddrConnected);
    SendData(message, msg_size);
}

///////////////////////////////////////////////////////////////////////////////
//  void CHSMSDevice::SendDeselectRequest()
//
//  Description:        Sends DESELECT request
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       N/A
//
//  Comments:           N/A
///////////////////////////////////////////////////////////////////////////////
void CHSMSDevice::SendDeselectRequest()
{
    const int msg_size = 14;

    //char message[msg_size];
    UINT rec_buf_size;
    char* message = GetVectorLastDataItem(14, &rec_buf_size);
    assert(message != NULL);
    memset(message, 0, msg_size);

    // message length
    int nRevLen = htonl(10);
    memcpy(&message[0], &nRevLen, 4);

    // session(device) ID
    short nID = (short)0xFFFF;
    memcpy(&message[4], &nID, 2);

    //header byte 2: always 0
    //header byte 3: always 0
    //PType is 0

    // SType
    message[9] = 3;

    // system bytes:
    m_nTicketOdd += m_cnTicketInc;//m_nTicket++;
    UINT nTicketBE = htonl(/*m_nTicket*/m_nTicketOdd);  // converting to big endian format
    memcpy(&message[10], &nTicketBE, 4);

    // moving taken pointer to map of used pointers
    AddToMapUsedDataItem(message, rec_buf_size/*msg_size*/, m_nTicketOdd);

    TRACE_MSG(this, "Sending Deselect.Req Control Message to %s\n", m_szAddrConnected);
    SendData(message, msg_size);
}

///////////////////////////////////////////////////////////////////////////////
//  BOOL CHSMSDevice::IsSelectResponse(const char *pBuf))
//
//  Description:        Checks whether the received response is SELECT or not
//
//  Arguments:  IN      const char* pBuf - message to check
//
//              OUT     N/A
//
//  Return Value:       BOOL, which indicates the checking status 
//
//  Comments:           N/A
///////////////////////////////////////////////////////////////////////////////
BOOL CHSMSDevice::IsSelectResponse(const char *pBuf)
{
    // message length
    int nLen = htonl(10);

    if(!memcmp(&nLen, pBuf, 4) && pBuf[4] == (char)0xFF && pBuf[5] == (char)0xFF &&
                pBuf[6] == 0 && pBuf[8] == 0 && pBuf[9] == 2)
    {
        // Checking SELECT status: should be in a range [0,3]
        if(0 <= pBuf[7]  && pBuf[7] <= 3)
            return TRUE;
    }

    return FALSE;
}

///////////////////////////////////////////////////////////////////////////////
//  void CHSMSDevice::SendLinktestRequest()
//
//  Description:        Sends LINKTEST request
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       N/A
//
//  Comments:           N/A
///////////////////////////////////////////////////////////////////////////////
void CHSMSDevice::SendLinktestRequest()
{
    const int msg_size = 14;
    UINT rec_buf_size;
    char* message = GetVectorLastDataItem(msg_size, &rec_buf_size);
    assert(message != NULL);
    memset(message, 0, msg_size);

    // message length
    int nRevLen = htonl(10);
    memcpy(&message[0], &nRevLen, 4);

    // session(device) ID
    short nID = (short)0xFFFF;
    memcpy(&message[4], &nID, 2);

    //header byte 2: always 0
    //header byte 3 is 0
    //PType is 0

    // SType
    message[9] = 5;

    // system bytes:
    //m_nTicket++;
    m_nTicketOdd += m_cnTicketInc;
    UINT nTicketBE = htonl(/*m_nTicket*/m_nTicketOdd);  // converting to big endian format
    memcpy(&message[10], &nTicketBE, 4);

    // moving taken pointer to map of used pointers
    AddToMapUsedDataItem(message, rec_buf_size/*msg_size*/, m_nTicketOdd);

    TRACE_MSG(this, "Sending LinkTest.Req Control Message to %s\n", m_szAddrConnected);
    SendData(message, msg_size);
}

///////////////////////////////////////////////////////////////////////////////
//  BOOL CHSMSDevice::IsLinktestResponse(const char *pBuf)
//
//  Description:        Checks whether the received response is LINKTEST or not
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       BOOL which indicates the checking status
//
//  Comments:           N/A
///////////////////////////////////////////////////////////////////////////////
BOOL CHSMSDevice::IsLinktestResponse(const char *pBuf)
{
    char message[14];

    memset(message, 0, sizeof(message));

    // message length
    int nRevLen = htonl(10);
    memcpy(&message[0], &nRevLen, 4);

    // session(device) ID
    short nID = (short)0xFFFF;
    memcpy(&message[4], &nID, 2);

    //header byte 2: always 0
    //header byte 3: always 0
    //PType is 0

    // SType for LINKTEST response is 6
    message[9] = 6;

    return (BOOL)!memcmp(&message, pBuf, 10);
}

///////////////////////////////////////////////////////////////////////////////
//  BOOL CHSMSDevice::WaitT5())
//
//  Description:        Waiting function. Waits for m_hWaitConnectEvent with
//                      T5 sec timeout
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       FALSE if event was set(m_bQuit=TRUE) during waiting
//                      else TRUE
//
//  Comments:           N/A
///////////////////////////////////////////////////////////////////////////////
BOOL CHSMSDevice::WaitT5()
{
    BOOL ret = TRUE;

#ifdef WIN32

    DWORD rc = (DWORD)WaitForSingleObject(m_hWaitConnectEvent, m_initDP.host_data.T5 * 1000);

    switch (rc)
    {
        case WAIT_OBJECT_0:
            TRACE_MSG(this, "Exit signal received during WaitT5.\n");
            ret = FALSE;
            break;

        case WAIT_TIMEOUT:
            if(m_bQuit)
                ret = FALSE;
            break;

        default:
            TRACE_MSG(this, "Unknown error in WaitT5 WaitForSingleObject.\n");
            break;
    }

#else

    int rc = pthread_mutex_lock(&m_hWaitMutex);

    if(rc)
    {
        PERROR("Pthread mutex lock");
        return TRUE;
    }

    struct timeval now;           // time when we started waiting
    // struct timeb now;
    struct timespec timeout;        // timeout value for the wait function

    gettimeofday(&now, NULL);
    timeout.tv_sec = now.tv_sec + m_initDP.host_data.T5;
    timeout.tv_nsec = now.tv_usec * 1000;     // timeval uses microseconds, timespec nanoseconds

    // ftime(&now);
    // timeout.tv_sec = now.time + m_initDP.host_data.T5;
    // timeout.tv_nsec = now.millitm * 1000000;    // timeb uses milliseconds, timespec nanoseconds

    rc = pthread_cond_timedwait(&m_hWaitConnectEvent, &m_hWaitMutex, &timeout);
    switch (rc)
    {
        case 0:
            TRACE_MSG(this, "Exit signal received during WaitT5.\n");
            ret = FALSE;
            break;

        case ETIMEDOUT:
            if(m_bQuit)
                ret = FALSE;
            break;
        default:
            PERROR("Unknown error in WaitT5 pthread_cond_timedwait");
            break;
    }

    pthread_mutex_unlock(&m_hWaitMutex);
#endif

    return ret;
}

///////////////////////////////////////////////////////////////////////////////
//  void CHSMSDevice::AddToLogTool(char *pMsg,  unsigned short DeviceID,
//                                  char* pAppId)
//
//  Description:        Logs all TRACE-s to some external application.
//
//  Arguments:  IN      char *pMsg - message to log
//
//                      unsigned short DeviceID - current device ID
//
//                      char* pAppId - app ID for log tool
//
//              OUT     N/A
//
//  Return Value:       N/A
//
//  Comments:           Currently the log tool is available only for Windows
//                      platform
///////////////////////////////////////////////////////////////////////////////
void CHSMSDevice::AddToLogTool(char *pMsg,  unsigned short DeviceID, char* pAppId)
{
#ifdef WIN32
    HWND hwnd;
    DOC_LOG_INFO doc_info;

    if((hwnd = ::FindWindow("GemDiagToolClass",NULL)) 
        && strlen(pMsg) < sizeof(doc_info.doc_log))
    {
        COPYDATASTRUCT data;
        
        doc_info.DeviceID = DeviceID;
        strcpy(doc_info.doc_type, pAppId);
        strcpy(doc_info.doc_log, pMsg);
        
        data.cbData = sizeof(DOC_LOG_INFO);
        data.lpData = &doc_info;

        ::SendMessage(hwnd, WM_COPYDATA, 0, (LPARAM) &data);
    }
#endif
}

///////////////////////////////////////////////////////////////////////////////
//  void CHSMSDevice::SetDiagLogging(BOOL bSetOn)
//
//  Description:        Turns On/Off message logging to some external
//                      application
//
//  Arguments:  IN      BOOL bSetOn - boolean for setting logging ON/OFF
//
//              OUT     N/A
//
//  Return Value:       N/A
//
//  Comments:           N/A
///////////////////////////////////////////////////////////////////////////////
void CHSMSDevice::SetDiagLogging(BOOL bSetOn)
{
    m_bLogToDiagTool = bSetOn;
}

///////////////////////////////////////////////////////////////////////////////
//  BOOL CHSMSDevice::LinkDisabled()
//
//  Description:        This interface function returns boolean, which
//                      indicates, whether the link is disabled or not
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       See Description
//
//  Comments:           N/A
///////////////////////////////////////////////////////////////////////////////
BOOL CHSMSDevice::LinkDisabled()
{
    return m_bLinkDisabled;
}

///////////////////////////////////////////////////////////////////////////////
//  void CHSMSDevice::PERROR(const char* message)
//
//  Description:        Prints the error message for current error
//
//  Arguments:  IN      const char* message - user supplied message which will
//                      be shown with corresponding system error message
//
//              OUT     N/A
//
//  Return Value:       N/A
//
//  Comments:           N/A
///////////////////////////////////////////////////////////////////////////////
void CHSMSDevice::PERROR(const char* message)
{
#ifdef WIN32
    int error = WSAGetLastError();
    LPTSTR  szErrMessage = NULL;

    if(FormatMessage(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM,
        NULL, error, 0, (LPTSTR)&szErrMessage, 0, NULL))
    {
        szErrMessage[lstrlen(szErrMessage) - 2] = '\0'; // remove /r/n
        TRACE_MSG(this, "%s: %s\n",message, szErrMessage);
        LocalFree(szErrMessage);
    }
#else
    
    TRACE_MSG(this, "%s: %s\n", message, strerror(errno));

#endif
}

///////////////////////////////////////////////////////////////////////////////
//  void CHSMSDevice::SetWaitConnectEvent()
//
//  Description:        Sets event/condition for ending wait-connect sequence
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       N/A
//
//  Comments:           N/A
///////////////////////////////////////////////////////////////////////////////
void CHSMSDevice::SetWaitConnectEvent()
{
#ifdef WIN32
    SetEvent(m_hWaitConnectEvent);
    CloseHandle(m_hWaitConnectEvent);
#else
    if(pthread_cond_signal(&m_hWaitConnectEvent))
        PERROR("Error in pthread_cond_signal");
    pthread_cond_destroy(&m_hWaitConnectEvent);
#endif
}

///////////////////////////////////////////////////////////////////////////////
//  void CHSMSDevice::WaitForThreadInit(sem_t* psem)
//
//  Description:        Waiting function for thread initialization
//
//  Arguments:  IN      sem_t *psem - pointer to semaphore, on which it waits.
//                      The release of this  semaphore would mean that
//                      corresponding thread is already initialized
//
//              OUT     N/A
//
//  Return Value:       N/A
//
//  Comments:           N/A
///////////////////////////////////////////////////////////////////////////////
void CHSMSDevice::WaitForThreadInit(sem_t* psem)
{
    if(sem_wait(psem))
        PERROR("Error calling sem_wait.\n");
}

///////////////////////////////////////////////////////////////////////////////
//  void CHSMSDevice::WaitForThreadsInit()
//
//  Description:        Waiting function for Send and Read threads
//                      initialization
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       N/A
//
//  Comments:           N/A
///////////////////////////////////////////////////////////////////////////////
void CHSMSDevice::WaitForThreadsInit()
{
    WaitForThreadInit(&m_semaphore_send_init);
    WaitForThreadInit(&m_semaphore_read_init);
}

///////////////////////////////////////////////////////////////////////////////
//  void CHSMSDevice::NotifyOfThreadCreation(sem_t *psem)
//
//  Description:        Used to signal the initializations of Send or Read
//                      threads
//
//  Arguments:  IN      sem_t *psem - pointer to semaphore needs to release.
//                      The release of this semaphore would mean that
//                      corresponding thread is already initialized.
//
//              OUT     N/A
//
//  Return Value:       N/A
//
//  Comments:           N/A
///////////////////////////////////////////////////////////////////////////////
void CHSMSDevice::NotifyOfThreadCreation(sem_t *psem)
{
    if(sem_post(psem))
        PERROR("Error calling sem_post.\n");
}

///////////////////////////////////////////////////////////////////////////////
//  int CHSMSDevice::CloseSocket(int socket)
//
//  Description:        Socket close wrapper for Windows and Linux
//
//  Arguments:  IN      int socket - socket to close
//
//              OUT     N/A
//
//  Return Value:       integer value, which indicates the result of operation
//
//  Comments:           N/A
///////////////////////////////////////////////////////////////////////////////
int CHSMSDevice::CloseSocket(int socket)
{
    shutdown(socket, 2);

#ifdef WIN32
    return closesocket(socket);
#else
    return close(socket);
#endif
}

///////////////////////////////////////////////////////////////////////////////
//  void CHSMSDevice::ExplainRejectReason(char* msg)
//
//  Description:        Explains the received REJECT reason
//
//  Arguments:  IN      char* msg - message received
//
//              OUT     N/A
//
//  Return Value:       N/A
//
//  Comments:           N/A
///////////////////////////////////////////////////////////////////////////////
void CHSMSDevice::ExplainRejectReason(char* msg)
{
    int reason_code = msg[7]; //header byte 3: Reason Code
    int stream = msg[6];      //header byte 2: SType/PType value

    switch(reason_code) {
    case 1:
        TRACE_MSG(this, "REJECT REASON: SType = %d not supported\n", stream);
        break;
    case 2:
        TRACE_MSG(this, "REJECT REASON: PType = %d not supported\n", stream);
        break;
    case 3:
        TRACE_MSG(this, "REJECT REASON: Transaction not open: SType = %d\n", stream);
        break;
    case 4:
        TRACE_MSG(this, "REJECT REASON: Entity Not Selected for receiving data message: SType = %d\n", stream);
        break;
    }
}

///////////////////////////////////////////////////////////////////////////////
//  void CHSMSDevice::GetCurTime(char *pTime)
//
//  Description:        Gets current date and time for displaying in TRACE log
//
//  Arguments:  IN      N/A
//
//              OUT     char* pTime - buffer for receiving current date and
//                      time
//
//  Return Value:       N/A
//
//  Comments:           N/A
///////////////////////////////////////////////////////////////////////////////
void CHSMSDevice::GetCurTime(char *pTime)
{
    if(pTime)
    {
        time_t ltime;
        time(&ltime);
        strcpy(pTime, ctime(&ltime));
        pTime[strlen(pTime) - 1] = '\0'; // for cleaning /n
    }
}

///////////////////////////////////////////////////////////////////////////////
//  void CHSMSDevice::GetState()
//
//  Description:        Gets the current control state of HSMS driver
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       one of STATE enum values:
//                      NOT_CONNECTED, NOT_SELECTED, SELECTED
//
//  Comments:           N/A
///////////////////////////////////////////////////////////////////////////////
STATES CHSMSDevice::GetState()
{
    return m_ControlState.GetState();
}

///////////////////////////////////////////////////////////////////////////////
//  BOOL CHSMSDevice::IsControlMessage(const char *pMsg, int type)
//
//  Description:        This function returns boolean, which indicates, whether
//                      the specified message is of argument type or not.
//
//  Arguments:  IN      const char *pMsg - message buffer checking type of
//                      the control message.
//
//                      int type - specifies the type for checking the message.
//                      By default it's set as any control message type.
//
//              OUT     N/A
//
//  Return Value:       BOOL which indicates the checking status.
//
//  Comments:           N/A
///////////////////////////////////////////////////////////////////////////////
BOOL CHSMSDevice::IsControlMessage(const char *pMsg, int type)
{
    CONTROL_MESSAGE actual_type = CM_NONE_MSG;

    switch(pMsg[9])
    {
        case 1:
            // Select Request
            if(IsSelectRequest(pMsg))
            {
                actual_type = CM_SELECT_REQ;
            }
            break;
        case 2:
            // Select Response
            if(IsSelectResponse(pMsg))
            {
                actual_type = CM_SELECT_RSP;
            }
            break;
        case 3:
            // Deselect Request
            if(IsDeselectRequest(pMsg))
            {
                actual_type = CM_DESELECT_REQ;
            }
            break;
        case 4:
            // Deselect Response
            actual_type = CM_DESELECT_RSP;
            break;
        case 5:
            // Linktest Request
            if(IsLinktestRequest(pMsg))
            {
                actual_type = CM_LINKTEST_REQ;
            }
            break;
        case 6:
            // Linktest Response
            if(IsLinktestResponse(pMsg))
            {
                actual_type = CM_LINKTEST_RSP;
            }
            break;
        case 7:
            // Reject Request
            if(pMsg[8] == 0)
            {
                actual_type = CM_REJECT_REQ;
            }
            break;
        case 9:
            // Separate Request
            if(IsSeparateRequest(pMsg))
            {
                actual_type = CM_SEPARATE_REQ;
            }
            break;
    }

    return (actual_type & type) ? TRUE : FALSE;
}

///////////////////////////////////////////////////////////////////////////////
//  void CHSMSDevice::WaitQueueErrorNotify()
//
//  Description:        This function removes all unsent messages from
//                      m_send_queue to m_error_wait_queue and then sends
//                      notification to client application for each of those
//                      messages.
//
//  Arguments:  IN      N/A
//
//              OUT     N/A
//
//  Return Value:       N/A
//
//  Comments:           N/A
///////////////////////////////////////////////////////////////////////////////
void CHSMSDevice::WaitQueueErrorNotify()
{
    if(m_send_queue.empty())
        return;

    TRACE_MSG(this,"Clearing queue.\n");

    pthread_mutex_lock(&m_hWaitErrorDequeAccessMutex);
    
    pthread_mutex_lock(&m_hDequeAccessMutex);
    m_error_wait_queue.assign(m_send_queue.begin(),m_send_queue.end());
    m_send_queue.clear();
    pthread_mutex_unlock(&m_hDequeAccessMutex);

    DEQUE_DATA_MESSAGES::iterator p;

    while((p = m_error_wait_queue.begin()) !=  m_error_wait_queue.end())
    {
        if(m_pDrv)
        {
            char SType = p->ptr_send_data[9];
            TRACE_MSG(this,"Notifying of unsent message with ticket %d.\n",p->nTicket);

            // Sending notification to client only for unsent data messages
            if(SType == 0)
            {
                m_pDrv->ErrorNotify(CDrvMgr::SCE, p->nTicket);
            }
        }

        ReleaseMapUsedDataItem(p->nTicket);
        m_error_wait_queue.erase(p);
    }

    pthread_mutex_unlock(&m_hWaitErrorDequeAccessMutex);
}

///////////////////////////////////////////////////////////////////////////////
//  BOOL CHSMSDevice::IsValidJoinableTimerMapItem(UINT nTicket)
//
//  Description:        This function returns boolean, which indicates, whether
//                      the timer map item with corresponding key(argument)
//                      exists and isn't detached(means the corresponding timer
//                      thread is still joinable).
//
//  Arguments:  IN      UINT nTicket - key(ticket) value to check for timer 
//                      map.
//
//              OUT     N/A
//
//  Return Value:       BOOL which indicates the checking status.
//
//  Comments:           N/A
///////////////////////////////////////////////////////////////////////////////
BOOL CHSMSDevice::IsValidJoinableTimerMapItem(UINT nTicket)
{
    TIMERTICKET2DATA::iterator pit;

    pthread_mutex_lock(&m_hMapTimerUsedMutex);

    pit = m_map_timer_used.find(nTicket);

    if(pit == m_map_timer_used.end() || pit->second.bIsDetached)
    {
        pthread_mutex_unlock(&m_hMapTimerUsedMutex);
        return FALSE;
    }

    pthread_mutex_unlock(&m_hMapTimerUsedMutex);
    return TRUE;
}

