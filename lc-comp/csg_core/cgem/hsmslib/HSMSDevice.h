#ifndef HSMSDevice_h_included
#define HSMSDevice_h_included

//*****************************************************************************
//
//  Revision Information:
//
//  $Revision:      1 $
//  $Date:          01.11.03  15:15 $
//  $Author:        David Melikyan $
//
//*****************************************************************************
//
//  $Workfile:      HSMSDevice.h $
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
//  Description:    Header file for HSMS library.
//-----------------------------------------------------------------------------
#ifdef WIN32

#ifdef HSMSMULTILIB_EXPORTS
#define HSMSMULTILIB_API __declspec(dllexport)
#else
#define HSMSMULTILIB_API __declspec(dllimport)
#endif

#define _WINSOCK2API_
#include <windows.h>
#include <Winsock2.h>


#pragma warning(disable:4786)
#pragma warning(disable:4251)

#endif

#ifndef WIN32
#include <arpa/inet.h>
// dummy define for CHSMSDevice
#define HSMSMULTILIB_API

typedef unsigned int UINT;
typedef unsigned int ULONG;
typedef unsigned char BYTE;
typedef int BOOL;
//typedef unsigned int DWORD;

#endif

#include <pthread.h>
#include <semaphore.h>
#include <vector>
#include <map>
#include <deque>
#include <string.h>
#include <stdlib.h>
#include "ControlState.h"
#include "drvmgr.h"

#ifndef FALSE
#define FALSE    0
#endif

#ifndef TRUE
#define TRUE     1
#endif

class HSMSMULTILIB_API CHSMSDevice {

private:

    struct TIMER_DATA
    {
        pthread_t hThread;
        UINT nTicket;
        bool* pbEventSignalled;
#ifdef WIN32
        HANDLE phEvent;
        HANDLE phMutex;
#else
        pthread_cond_t* phEvent;
        pthread_mutex_t* phMutex;
#endif
    };

    struct DATA_TO_SEND{
        UINT nTicket;
        char* ptr_send_data;
        UINT nBytesSend;
    };

    struct USED_MAP_DATA
    {
        char* pMsg;
        UINT nBufSize;

        USED_MAP_DATA()
        {
            pMsg = NULL;
            nBufSize = 0;
        };
    };

    struct TIMER_MAP_DATA
    {
        char* pMsg;
        UINT nBufSize;
        pthread_t hWaitThr;
        BOOL bIsDetached;
        bool* pbEventSignalled;
#ifdef WIN32
        HANDLE phEvent;
        HANDLE phMutex;
#else
        pthread_cond_t* phEvent;
        pthread_mutex_t* phMutex;
#endif

        TIMER_MAP_DATA()
        {
            pMsg = NULL;
            phEvent = NULL;
            phMutex = NULL;
            nBufSize = 0;
            bIsDetached = FALSE;
            pbEventSignalled = NULL;
        };
    };
    
    typedef std::map<UINT, USED_MAP_DATA> TICKET2DATA;
    typedef std::map<UINT, TIMER_MAP_DATA> TIMERTICKET2DATA;
    
    typedef std::vector<char*> VECTOR_DATA_MESSAGES;
    typedef std::deque<DATA_TO_SEND> DEQUE_DATA_MESSAGES;
    
    enum CONTROL_MESSAGE{
                        CM_NONE_MSG     = 0,
                        
                        CM_SELECT_REQ   = 1<<0,
                        CM_SELECT_RSP   = 1<<1,
                        CM_DESELECT_REQ = 1<<2,
                        CM_DESELECT_RSP = 1<<3,
                        CM_LINKTEST_REQ = 1<<4,
                        CM_LINKTEST_RSP = 1<<5,
                        CM_REJECT_REQ   = 1<<6,
                        CM_SEPARATE_REQ = 1<<7,

                        CM_ANY  = CM_SELECT_REQ|CM_SELECT_RSP|CM_DESELECT_REQ|
                                  CM_DESELECT_RSP|CM_LINKTEST_REQ|CM_LINKTEST_RSP|
                                  CM_REJECT_REQ|CM_SEPARATE_REQ
    };

    enum RejectReason {
                    SNS,        // SType not supported
                    PNS,        // PType not supported
                    TNO,        // Transaction not open
                    ENS         // Entity not selected
    };

    enum TimeoutType {
                    T3_TIMEOUT, // reply timeout
                    T6_TIMEOUT, // control transaction timeout
                    T7_TIMEOUT  // selected timeout
                    //T8_TIMEOUT    // network intercharacter timeout
    };

    enum ErrorType {
    ERROR_UNKNOWN_DEVICE_ID, ERROR_UNKNOWN_STREAM,
    ERROR_UNKNOWN_FUNCTION, ERROR_REPLY_TIMEOUT
    };
    
    struct TIMER_DATA_PARAMS
    {
#ifdef WIN32
        HANDLE phEvent;
        HANDLE phMutex;
#else
        pthread_mutex_t* phMutex;
        pthread_cond_t* phEvent;
#endif
        pthread_t	m_thread;
        int timeout;
        TimeoutType timeout_type;
        CHSMSDevice* pEC;
        UINT nTicket;
        bool* pbEventSignalled;
        
        TIMER_DATA_PARAMS()
        {
            pEC = NULL;
            phMutex = NULL;
            phEvent = NULL;
            nTicket = 0xFFFF;
            pbEventSignalled = NULL;
        };
    };

    struct LINKTEST_DATA_PARAMS
    {
#ifdef WIN32
        HANDLE phEvent;
#else
        pthread_cond_t* phEvent;
#endif

        int send_timeout;
        CHSMSDevice* pEC;

        LINKTEST_DATA_PARAMS()
        {
            pEC = NULL;
            phEvent = NULL;
            send_timeout = 15;
        };
    };

    struct EQUIPMENT_DATA{
        UINT T7;                     // time in seconds which a TCP/IP connection
                                     // can remain in NOT SELECTED state
        EQUIPMENT_DATA()
        {
            T7 = 20;
        };
    };

    struct HOST_DATA{
        UINT CA;                    // Circuit assurance frequency
        UINT T6;                    // Control transaction timeout
        UINT T5;                    // Connect separation timeout
        char szServerAddr[256];     // server address

        HOST_DATA()
        {
            CA = 15;
            T5 = 5;
            T6 = 15;
            // here specifying by default loopback address
            strcpy(szServerAddr, "127.0.0.1");
        };
    };

public:

    struct DOC_LOG_INFO
    {
        /**
         *  Application ID for log tool.
         */
        char doc_type[64];
        /**
         *  Message to log.
         */
        char doc_log[256];
        /**
        *  Device ID.
        */
        unsigned short DeviceID;
    };

/**
*  Enumeration, which used to indicate the current device type.
*/
    enum DEVICE_TYPE {DEVICE_HOST, DEVICE_EQUIPMENT};
    
    struct INIT_DATA_PARAMS
    {
        // common data for both DEVICE_HOST and DEVICE_EQUIPMENT
/**
*  Indicates the current device type: DEVICE_HOST or DEVICE_EQUIPMENT.
*/  
        DEVICE_TYPE device_type;
/**
*  Port to listen or to connect.
*/  
        unsigned short Port;
/**
*  Device ID.
*/
        short ID;
/**
*  Number of initial buffers.
*/
        UINT init_data_vector_size;
/**
*  Size of initial buffers.
*/
        UINT init_data_buf_size;
/**
*  Maximum size of memory which HSMS will allocate for client's send buffers.
*/

        UINT max_buffers_memsize;
/**
*  Reply timeout in seconds.
*/
        UINT T3;
/**
*  This member is valid only for DEVICE_EQUIPMENT.
*<pre><code>struct&nbsp;<b>EQUIPMENT_DATA</b>{
*&nbsp;&nbsp;UINT T7;&nbsp;&nbsp;&nbsp;
*
*&nbsp;&nbsp;EQUIPMENT_DATA()
*&nbsp;&nbsp;{
*&nbsp;&nbsp;&nbsp;&nbsp;T7 = 10;
*&nbsp;&nbsp;}
*};
*
* where T7 - time in seconds, which a TCP/IP connection
* can remain in NOT SELECTED state.
* </code></pre>
*/
        EQUIPMENT_DATA equipment_data;
/**
*  This member is valid only for DEVICE_HOST.
*<pre><code>struct <b>HOST_DATA</b>{
*&nbsp;&nbsp;UINT CA;
*&nbsp;&nbsp;UINT T6;
*&nbsp;&nbsp;UINT T5;
*&nbsp;&nbsp;char szServerAddr[256];
*
*&nbsp;&nbsp;HOST_DATA()
*&nbsp;&nbsp;{
*&nbsp;&nbsp;&nbsp;&nbsp;CA = 15;
*&nbsp;&nbsp;&nbsp;&nbsp;T5 = 5;
*&nbsp;&nbsp;&nbsp;&nbsp;T6 = 15;
*&nbsp;&nbsp;}
*};
*
* CA - Circuit assurance frequency.
* T6 - Control transaction timeout.
* T5 - Connect separation timeout.
* szServerAddr - buffer for server address.
*</code></pre>
*/
        HOST_DATA host_data;

        INIT_DATA_PARAMS()
        {
            device_type            = DEVICE_EQUIPMENT; // by default
            ID                     = 0;
            init_data_vector_size  = 10;
            init_data_buf_size     = 307200;    // 300Kb
            T3                     = 45;
            Port                   = 5000;
            max_buffers_memsize    = 524288000; // 500 Mb
        };
    };

/**
*  Exceptions classes hierarchy base class.
*/
    class CHSMSException{};
/**
*  Data initialization exception class.
*/
    class CDataInitException : public CHSMSException {};
/**
*  Memory allocation exception class.
*/
    class CDataInitMemoryAllocException : public CDataInitException{};
/**
*  Port listening exception class.
*/
    class CPortListeningException : public CDataInitException{};

    bool isSendQueueEmpty();

/**
*  External interface for ReleaseMapUsedDataItem(...). See the
*  ReleaseMapUsedDataItem() for more details.
*/
    BOOL DropTicket(UINT nTicket);
    
/** 
*  This function gets and returns the next(last) free  buffer from m_data_vector.
*  Actually this function is used as public alias for GetVectorLastDataItem(...).
*  Clients can use this function to get the buffer for further sending primary
*  messages to to Host/Equipment. It also can be used for sending secondary
*  messages, when not enough room for sending it in a same received primary message
*  buffer. But in this case RenewTicket() also must be called before sending data.
*  See RenewTicket(...) for more details.
*
*  @param prec_buf_size pointer which gets the size of actual buffer got from vector of 
*  free buffers.
*
*  @param nBufAskLen specifies the bytes count which need to get from vector of free
*  buffers, if 0, then will get the default buffer from vector.
*
*  @return The next(last) free  buffer from m_data_vector.           
*/
    char* GetNextFreeMsgBuf(UINT* prec_buf_size, UINT nBufAskLen = 0);

/**  
*  Message TRACE for Debugging.
*
*  @param pDevice pointer to current CHSMSDevice class instance.
*  Code of this function will not be compiled when TRACEOFF is defined.
*
*  @param fmt printf like format for tracing debugging messages.
*/
    static void TRACE_MSG(CHSMSDevice* pDevice, const char * fmt, ...);

/**
*  @param idp data structure necessary for construction.
*                      
*  @param pDrv pure virtual interface, which provides HSMS->CGem interaction.
*  Implemented in CGem class object.
*
*  @throws CDataInitException throws CDataInitException if input data is not correctly
*  initialized.
*
*  @throws CDataInitMemoryAllocException throws CDataInitMemoryAllocException if memory
*  allocation error occurred.
*
*  @throws CPortListeningException throws CPortListeningException if port listening 
*  error occurred.
*/
    CHSMSDevice(INIT_DATA_PARAMS idp, CDrvMgr* pMgr = NULL);
    virtual ~CHSMSDevice();

/**
*  External interface for SendData(...). Clients use this function for sending messages
*  to Host/Equipment. See SendData(...) for more details.
*/
    BOOL SendSECSMessage(char* ptr_send_data, UINT nBytesSend, UINT nBufSize, 
                        UINT* pTicket = NULL, BOOL bSync = FALSE);

/**
*  This interface function is used to disable link between HOST and EQUIPMENT. Valid
*  to be called only when driver is configured as DEVICE_EQUIPMENT.
*/
    void DisableLink();

/**
*  This interface function is used to enable link between HOST and EQUIPMENT.Valid
*  to be called only when driver is configured as DEVICE_EQUIPMENT.
*/
    void EnableLink();

/**    
*  Logs all TRACE-s to some external application.
*  Currently the log tool is available only for Windows platform.
*
*  @param pMsg message to log.
*
*  @param DeviceID current device ID.
*
*  @param pAppId app ID for log tool.
*/
    static void AddToLogTool(char* pMsg, unsigned short DeviceID, char* pAppId);

/**    
*  This function gets and returns the initial data used for class construction.
*
*  @return Initial data used for class construction.
*/
    INIT_DATA_PARAMS GetInitialDataParams();

/**
*  This function gets buffer back to m_data_vector.
*
*  @param ptr_data pointer to buffer to get back.
*
*  @param nbytes bytes allocated in pointer. 
*/
    void GetVectorItemBack(char* ptr_data, UINT nbytes);

/**
*  Sets spooling ON/OFF.
*                      
*  @param bSpoolOn if TRUE then sets spooling ON, esle OFF.
*/
    void SetSpool(BOOL bSpoolOn);

/**
*  This interface function returns boolean, which indicates, whether the
*  link is disabled or not.
*                      
*  @return TRUE if link is disabled, else FALSE.
*/
    BOOL LinkDisabled();

/**
*  External interface for AddToMapUsedDataItem(...). See AddToMapUsedDataItem()
*  for more details.
*  Used to add new map entry  with some key(ticket) for a buffer got with
*  GetNextFreeMsgBuf(...).
*  The purpose of this function is to add new map entry with new ticket(key)
*  value. Used, when client app. can't use the buffer of received primary
*  message to send the reply(secondary) message, which has already some map
*  entry. So the decision is to DropTicket(...) of message received, then to
*  take new buffer with GetNextFreeMsgBuf(...) and then it's very important 
*  to RenewTicket(...) with current(which is actually the same received ticket)
*  ticket value. And only after that client can call SendSECSMessage(...) to 
*  reply to received message.
*
*  @param pMsgBuf the corresponding buffer, which gonna be inserted into map.
*
*  @param nBufSize number of bytes allocated in pMsgBuf.
*
*  @param nTicket the ticket which used as a key for corresponding map entry.
*/
    void RenewTicket(char *pMsgBuf, UINT nBufSize, UINT nTicket);

/**
*  Interface function used to eliminate the message with nTicket from send
*  queue.
*
*  @param nTicket ticket of message to eliminate from send queue.
*
*  @return BOOL, which indicates operation status.
*/
    BOOL DropQueueItemTicket(UINT nTicket);

/**
*  Turns ON/OFF message logging to some external application.
*
*  @param bSetOn boolean for setting logging ON/OFF.
*/
    void SetDiagLogging(BOOL bSetOn);

/**
*  Gets the current control state of HSMS driver.
*
*  @return one of STATE enum values:
*  NOT_CONNECTED, NOT_SELECTED, SELECTED.
*/
    STATES GetState();

protected:
/**
*  This function returns boolean, which indicates, whether
*  the timer map item with corresponding key(argument)
*  exists and isn't detached(means the corresponding timer
*  thread is still joinable).
*
* @param nTicket key(ticket) value to check for timer map. 
*
* @return BOOL which indicates the checking status.
*/
    BOOL IsValidJoinableTimerMapItem(UINT nTicket);
/**
*  This function removes all unsent messages from m_send_queue to 
*  m_error_wait_queue and then sends notification to client 
*  application for each of those messages.
*/
    void WaitQueueErrorNotify();
/**
*  This function returns boolean, which indicates, whether the
*  specified message is of argument type or not.
*
*  @param pMsg message buffer checking type of the control message. 
*
*  @param type parameter, which specifies the type for checking the message.
*  By default it's set as any control message type.
*
*  @return BOOL which indicates the checking status.
*/
    BOOL IsControlMessage(const char* pMsg, int type = CM_ANY);
/**
*  Gets current date and time for displaying in TRACE log.
*
*  @param pTime buffer for receiving current date and time.
*/
    void GetCurTime(char* pTime = NULL);
/**
*  Explains the received REJECT reason.
*
*  @param msg message received.
*/
    void ExplainRejectReason(char* msg);
/**
*  Socket close wrapper for Windows and Linux.
*
*  @param socket socket to close.
*
*  @return integer value, which indicates the result of operation.
*/
    int CloseSocket(int socket);

/**
*  Waiting function for Send and Read threadsinitialization.
*/
    void WaitForThreadsInit();  
/**
*  Used to signal the initializations of Send or Read threads.
*
*  @param psem pointer to semaphore needs to release. The release of
*  this semaphore would mean that corresponding thread is already initialized.
*/
    void NotifyOfThreadCreation(sem_t *psem);
/**
*  Waiting function for thread initialization.
*
*  @param psem pointer to semaphore, on which it waits. The release of
*  this  semaphore would mean that corresponding thread is already initialized.
*/
    void WaitForThreadInit(sem_t* psem);

/**
*  Sets event/condition for ending wait-connect sequence.
*/
    void SetWaitConnectEvent();

/**
*  Waiting function. Waits for m_hWaitConnectEvent with T5 sec timeout.
*/
    BOOL WaitT5();

/**
*  Checks whether the received response is LINKTEST or not.
*
*  @return BOOL which indicates the checking status.
*/
    BOOL IsLinktestResponse(const char *pBuf);

/**
*  Sets all events in timer threads in order to end up and return the taken
*  buffers.
*/
    void FreeTimerMapUsedPtrs();

/**
*  This function handles DESELECT request.
*
*  @param rec_buf DESELECT request message.
*
*  @param nRecBytes actual size of rec_buf buffer.
*/
    void HandleDeselectRequest(char* rec_buf, int nRecBytes);

/**
*  This function forms and returns DESELECT response.
*
*  @param message DESELECT request message.
*
*  @param nBytesSend reference, which returns number of bytes to send.
*
*  @param DeselectStatus DESELECT status.
*
*  @return DESELECT response message buffer.
*/
    char* AcknowledgeDeselect(char *message, UINT& nBytesSend, BYTE DeselectStatus);

/**
*  This function is used to check the stream and function range, it sends the
*  error message to HOST in a case if one of those values is out of its range.
*
*  @param nTicket ticket of corresponding message.
*
*  @param stream stream.
*
*  @param function function.
*
*  @return TRUE if in valid range, else FALSE.
*/
    BOOL CheckForStreamAndFunction(UINT nTicket, BYTE stream, BYTE function);

/**
*  Empties Send queue.
*/
    void EmptySendQueue();

/**
*  Sends reject request.
*
*  @param nTicket key for locating the buffer in map.
*
*  @param reason reject reason.
*/
    void SendRejectRequest(UINT nTicket, RejectReason reason);

/**
*  Checks whether the received request is SEPARATE or not.
*
*  @param pBuf received buffer to be checked.
*
*  @return BOOL which indicates the checking status.
*/
    BOOL IsSeparateRequest(const char *pBuf);

/**
*  Sets event in timer map to end up timer thread.
*
*  @param nTicket map key of item.
*
*  @return BOOL indicating the status of operation.
*/
    BOOL KillCorrespWaitTimer(UINT nTicket);

/**
*  Generates and sends timeout error message to HOST.
*
*  @param nTicket key of "old" buffer in map.
*                      
*  @param timeout_type timeout type.
*/
    void GenerateTimeoutError(UINT nTicket, TimeoutType timeout_type);

/**
*  Sends error message.
*
*  @param nTicket key of "old" buffer in map.
*
*  @param error_type error type to send.
*
*  @param bUseTimerMap boolean indicating, whether to get  the buffer from
*  m_map_timer_used or from m_map_ptrs_used.
*/
    void SendErrorMessage(UINT nTicket, ErrorType error_type, BOOL bUseTimerMap);

/**
*  Extracts and returns the buffer from map for some reasons.
*
*  @param nTicket key of map item to extract.
*
*  @param nBufBytes returns the number of bytes in extracted buffer.
*
*  @return corresponding buffer from m_map_ptrs_used.
*/
    char* ExtractBufferFromMap(UINT nTicket,  int& nBufBytes);

/**
*  Extracts and returns the buffer from timer map for some reasons.
*
*  @param nTicket key of map item to extract.
*
*  @param nBufBytes returns the number of bytes in extracted buffer.
*
*  @return corresponding buffer from m_map_timer_used.
*/
    char* ExtractBufferFromTimerMap(UINT nTicket, int& nBufBytes );

/**
*  Composes and returns the error message.
*
*  @param old_message pointer to buffer of old(previous) message, which can
*  be used for sending the error message if its size is large enough for it.
*
*  @param nOldMessageBufBytes old message buffer size.
*
*  @param nNewMessageBufBytes returns the new message buffer size. Used for
*  further SendData(...) from caller function.
*
*  @param nBytesSend returns to caller function the number of bytes to send.
*
*  @return Error message buffer.
*/
    char* ComposeErrorMsg(char *old_message, UINT nOldMessageBufBytes,
                        UINT& nNewMessageBufBytes, UINT& nBytesSend, ErrorType error_type);
    
/**
*  Disconnects the socket.
*  Here the disconnect of socket happens implicitly, that is, this function
*  just sends the SEPARATE request to other side(HOST/EQUIPMENT), so the
*  reaction of this will be disconnection.
*/
    void DisconnectSocket();

/**
*  Releases the corresponding item from timer map and takes it back
*  to m_data_vector.
*
*  @param nTicket key for corresponding item in timer map.
*
*  @return TRUE if successed to release from map, FALSE if didn't find such
*  key in map.
*/
    BOOL ReleaseTimerMapUsedDataItem(UINT nTicket);

/**
*  LINKTEST thread, which periodically sends LINKTETS requests.
*
*  @param param pointer to LINKTEST_DATA_PARAMS data structure.
*
*  @return NULL.
*/
    static void* LinktestThread(void* param);

/**
*  Timer thread for primary message sent to HOST/EQUIPMENT.
*
*  @param param pointer to TIMER_DATA_PARAMS data structure.
*
*  @return NULL.
*/
    static void* TimerThread(void* param);

/**
*  Starts the timer thread for each primary message sent to HOST/EQUIPMENT.
*
*  @param key_ticket key of item in m_map_ptrs_used.
*
*  @param timeout timeout for reply from HOST/EQUIPMENT.
*
*  @param timeout_type timeout type.
*
*  @return TRUE if successed else FALSE.
*/
    BOOL StartTimerThread(UINT key_ticket, int timeout, TimeoutType timeout_type);

/**
*  Runs the SELECT timer thread.
*
*  @return TRUE if successed else FALSE.
*/
    BOOL StartSelectTimerThread();

/**
*  Doing closing arrangements.
*
*  @return TRUE if successed else FALSE.
*/
    BOOL DoClosingArrangements();

/**
*  Used to free the allocated resources when doing some closing arrangements.
*/
    void SweepUsedData();

/**
*  Checks whether the received request is LINKTEST or not.
*
*  @param pBuf received buffer to be checked.
*
*  @return BOOL which indicates the checking status.
*/
    BOOL IsLinktestRequest(const char *pBuf);

/**
*  This function handles the LINKTEST request.
*
*  @param rec_buf LINKTEST request message buffer.
*/
    void HandleLinktestRequest(char* rec_buf);

/**
*  Checks whether the received request is SELECT or not.
*
*  @param pBuf received buffer to be checked.
*
*  @return BOOL which indicates the checking status.
*/
    BOOL IsSelectRequest(const char *pBuf);

/**
*  Checks whether the received request is DESELECT or not.
*
*  @param pBuf received buffer to be checked.
*
*  @return BOOL which indicates the checking status.
*/
    BOOL IsDeselectRequest(const char *pBuf);

/**
*  Sends SEPARATE request.
*/
    void SendSeparateReq();

/**
*  Starts listening the incoming connection from host (if configured as
*  EQUIPMENT) or connecting to equipment(if configured as HOST) and creating
*  2 threads: for receiving and sending.
*
*  @return TRUE if successed creating socket for listening/connecting and so
*  on, else FALSE.
*/
    BOOL StartListeningConnecting();

/**
*  This function handles the SELECT request.
*
*  @param rec_buf SELECT request message buffer.
*/
    void HandleSelectRequest(char *rec_buf);
    
/**
*  This function forms and returns the SELECT response.
*
*  @param message SELECT request message buffer.
*
*  @param nBytesSend reference, which returns the number of bytes to send.
*
*  @param SelectStatus actual SELECT status.
*
*  @return SELECT response message buffer.
*/
    char* AcknowledgeSelect(char *message, UINT& nBytesSend, BYTE SelectStatus);

/**
*  This function forms and returns the LINKTEST response.
*
*  @param message LINKTEST request message buffer.
*
*  @param nBytesSend reference, which returns the number of bytes to send.
*
*  @return LINKTEST response message buffer.
*/
    char* AcknowledgeLinktest(char *message, UINT& nBytesSend);

/**
*  Initializes the m_data_vector, creates the number of buffers of some size
*  and adds them to m_data_vector.
*
*  @return TRUE if successed, else FALSE.
*/
    BOOL InitializeDataVector();

/**
*  Frees the allocated buffers from m_data_vector.
*/
    void FreeDataVectorBufs();

/**
*  This function is used to do necessary arrangements for incoming connection
*  request in case of DEVICE_EQUIPMENT and to do connecting arrangements if
*  configured as DEVICE_HOST.
*
*  @return TRUE if successed, else FALSE.
*/
    BOOL AdjustForIncOutCon();
    
/**
*  Creating connecting socket.
*
*  @return TRUE if successed creating socket for connecting, else FALSE.
*/
    BOOL CreateNewConnectSocket();

/**
*  Creating listening socket.
*
*  @return TRUE if successed creating socket for listening, else FALSE.
*/
    BOOL CreateNewListenSocket();

/**
*  This function pops and returns the last free buffer from m_data_vector.
*
*  @param nbytes_ask number of bytes to get.
*
*  @param prec_buf_size pointer, which if not NULL returns the actual number of
*  bytes received.
*
*  @param bInternUse boolean flag, which indicates, whether this function is 
*  called for internal purposes or not. TRUE by default.
*
*  @return last free buffer from m_data_vector.
*/
    char* GetVectorLastDataItem(UINT nbytes_ask, UINT* prec_buf_size = NULL,
        BOOL bInternUse = TRUE);

/**
*  Data buffers diagnostics function. Prints to debuging console the sizes of
*  m_data_vector, m_map_ptrs_used and m_map_timer_used.
*  Code of this function will not be compiled when DIAGOFF or TRACEOFF are defined.
*
*  @param Message message of diagnostics.
*/
    void DataBuffersDiagnostics(const char* Message);

/**
*  This method is used for adding used m_data_vector buffers to
*  m_map_ptrs_used in order to keep track the used buffers for further
*  relocating them back to m_data_vector.
*
*  @param pMsgBuf the corresponding buffer, which gonna be inserted into map.
*
*  @param nBufSize number of bytes allocated in pMsgBuf.
*
*  @param nTicket the ticket which used as a key for corresponding map entry.
*/
    void AddToMapUsedDataItem(char* pMsgBuf, UINT nBufSize, UINT nTicket);

/**
*  Releases the corresponding item from map and takes it back to m_data_vector.
*
*  @param nTicket key for corresponding item in a map of used data items.
*
*  @return TRUE if successed to release item from map, FALSE if didn't find
*  such key in map.
*/
    BOOL ReleaseMapUsedDataItem(UINT nTicket);

/**
*  Releases the m_map_ptrs_used buffers back to m_data_vector.
*/
    void FreeMapUsedPtrs();

/**
*  Function for sending data to HOST/EQUIPMNT.
*
*  @param ptr_send_data data to send.
*
*  @param nBytesSend number of bytes to send.
*
*  @param nBufSize size of allocated buffer which gonna send.
*
*  @param bIsDataMsg TRUE if is called from SendSECSMessage(...), means,
*  DATA message.
*
*  @param pTicket pointer to buffer, where the ticket of message to send is
*  copied if not NULL.
*
*  @param bSync TRUE if client needs notification before placing message to the
*  send queue, else FALSE.
*
*  @return TRUE if successed to place sending data to the  queue, else FALSE.
*/
    BOOL SendData(char* ptr_send_data, UINT nBytesSend, UINT nBufSize = 0, 
                    BOOL bIsDataMsg = FALSE, UINT* pTicket = NULL, BOOL bSync = FALSE);

/**
*  This function is used only for testing purposes for replying to data
*  messages directly from HSMS library.
*
*  @param message data message to acknowledge.
*/
    void AcknowledgeDataMessage(char *message);
    
/**
*  Sends SELECT request.
*/
    void SendSelectRequest();

/**
*  Sends DESELECT request.
*/
    void SendDeselectRequest();

/**
*  Checks whether the received response is SELECT or not.
*
*  @param pBuf message to check.
*
*  @return BOOL, which indicates the checking status.
*/
    BOOL IsSelectResponse(const char *pBuf);

/**
*  Sends LINKTEST request.
*/
    void SendLinktestRequest();

/**
*  Starts the LINKTEST timer thread.
*
* @return BOOL, which indicates the status of operation.
*/
    BOOL StartLinktestThread();

/**
*  Prints the error message for current error
*
*  @param message user supplied message which will be shown with
*  corresponding system error message.
*/
    void PERROR(const char* message);

private:

#ifdef WIN32
    HANDLE m_phEventNotifySelTM;
#else
    pthread_cond_t* m_phEventNotifySelTM;
#endif

    bool *m_phEventNotifySelTM_triggered;
    UINT m_nCurUsedBufsVirtMem;
    // remote entity address in Internet standard dotted format: XXX.XXX.XXX.XXX
    char m_szAddrConnected[32];

    BOOL m_bLogToDiagTool;
    BOOL m_bHost_TCP_connected;
    int m_sCurAcceptSocket;
    int m_sConnectListen;
    int m_MaxFD;
    fd_set m_fd_read;
    fd_set m_fd_write;
    fd_set m_fd_except;

/**
*  This thread is used for receiving messages from HOST/EQUIPMENT via
*  connected TCP/IP socket and passing the received messages to CGem if it's
*  a data message or to HSMS handler functions if it's a control message
*  like SELECT or LINKTEST.
*
*  @param param pointer to CHSMSDevice object.
*
*  @return NULL.
*/
    static void* AcceptConnectReadThread(void* param);

/**
*  Thread, which is run as a timer for SELECT request, so if the time is
*  elapsed, the socket disconnection is initiated by HSMS.
*
*  @param param pointer to TIMER_DATA_PARAMS data structure.
*
*  @return NULL.
*/
    static void* SelectedTimerThread(void* param);

/**
*  Thread which sends all queue messages from queue to HOST/EQUIPMENT.
*
*  @param param pointer to CHSMSDevice object.
*
*  @return NULL.
*/
    static void* SendThread(void* param);

#ifdef WIN32
    HANDLE m_phEventNotifyLT;              // Linktest thread event handle
    HANDLE m_hWaitConnectEvent;
#else
    pthread_cond_t*  m_phEventNotifyLT;    // Linktest thread event handle
    pthread_cond_t m_hWaitConnectEvent;
    //  static int m_nClassLoadCounter;
#endif

    //amargary
    pthread_mutex_t m_hMutexLT;            // Linktest thread event mutex

    static int m_nClassLoadCounter;
    sem_t m_semaphore_send_init;
    sem_t m_semaphore_read_init;

    pthread_mutex_t m_hWaitMutex;
    pthread_t m_hLTThread;                // Linktest thread handle

    struct sockaddr_in m_InternetAddr;
    BOOL m_bLinkDisabled;
//  static pthread_mutex_t m_hTraceAccessMutex;
    
    pthread_mutex_t m_hSendMutex;
    pthread_mutex_t m_hVectorAccessMutex;
    pthread_mutex_t m_hDequeAccessMutex;
    pthread_mutex_t m_hWaitErrorDequeAccessMutex;

    pthread_mutex_t m_hDequeOperationsMutex;
    pthread_mutex_t m_hMapPtrsUsedMutex;
    pthread_mutex_t m_hMapTimerUsedMutex;

    // Each ticket variable has its own purpose:
    UINT m_nTicketOdd;  // for Control messages
    UINT m_nTicketEven; // for Data messages
    
    pthread_t m_hReceiveThread;
    pthread_t m_hSendThread;
    BOOL m_bQuit;
    
    CControlState m_ControlState;
    VECTOR_DATA_MESSAGES m_data_vector;
    TICKET2DATA m_map_ptrs_used;
    TIMERTICKET2DATA m_map_timer_used;
    
    DEQUE_DATA_MESSAGES m_send_queue;       // queue for messages to send
    DEQUE_DATA_MESSAGES m_error_wait_queue; // queue for all unsent messages

//amargary
#ifdef WIN32
    HANDLE m_hSendEvent; 
#else
    pthread_cond_t m_hSendEvent;
#endif
    int* m_psCurAccept;
    BOOL m_bInit;

    BOOL m_bSpoolOn;
    const INIT_DATA_PARAMS m_initDP;
    const int m_cnTicketInc;
    CDrvMgr* m_pDrv;
};

#endif // #ifndef HSMSDevice_h_included

