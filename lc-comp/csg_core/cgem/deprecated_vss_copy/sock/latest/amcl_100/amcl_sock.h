#ifndef amcl_sock_h_included
#define amcl_sock_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       amcl_sock.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        5/9/2006 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    BSD Sockets helpers.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           5/9/2006
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "amcl.h"

#ifdef WIN32
    
    //#define _WINSOCK2API_
    //WARNING: DO NOT uncomment the previous line,
    //structures packing problem will arise
    #include <windows.h>
    
    //linking automatically with winsock2 library
    #pragma comment(linker, "/defaultlib:Ws2_32.lib")
#else
    #include <stdlib.h>
    #include <stdio.h>
    #include <unistd.h>
    #include <sys/time.h>
    #include <sys/types.h>
    #include <sys/ioctl.h>
    #include <string.h>
    #include <signal.h>
    #include <sys/socket.h>
    #include <netinet/in.h>
    #include <arpa/inet.h>
#endif

#include <sys/timeb.h>
#include <time.h>
#include <errno.h>
#include <exception>
#include "amcl_threads.h"
#include "amcl_time.h"


#ifndef MAX
#define MAX(a, b) (((a) >= (b))? (a) : (b))
#define MIN(a, b) (((a) <= (b))? (a) : (b))
#endif

#define MAX_BYTES_SEND 256

//-----------------------------------------------------------------------------
//DEFINITIONS
//-----------------------------------------------------------------------------
#ifdef WIN32
    typedef unsigned int    uint32_t;
    typedef unsigned short  uint16_t;
    typedef int             socklen_t;
    typedef unsigned long   in_addr_t;
    
    #define EMSGSIZE        WSAEMSGSIZE
    #define set_errno(e)    SetLastError((e))
    #define AF_PF_INET      AF_INET

#else
    typedef int SOCKET;
    #define set_errno(e)    errno = (e)
    #define AF_PF_INET      PF_INET
#endif

#define WRONG_TICKET        0xFFFFFFFF
#define WRONG_SOCKET        -1

typedef unsigned int        ticket;

namespace amcl
{
namespace sock
{

/**
* Base class for amcl::sockets exceptions.
*/
class SockErr : public std::exception
{
public:

    /**
    * Constructor.
    *
    * @param    pszErrDesc pointer to const string, which 
    *           represents the error description string.
    */
    SockErr(const char* pszErrDesc = "socket unknown error")
        : m_pszErrDesc(pszErrDesc)
    {
    }
    virtual const char* what() const throw()
    {
        return m_pszErrDesc;
    }
private:

    const char* m_pszErrDesc;
    
};

/**
* Sockets library initialization exception.
*/
class SockLibInitErr : public SockErr
{
public:

    /**
    * Constructor.
    *
    * @param    pszErrDesc pointer to const string, which 
    *           represents the error description string.
    */
    SockLibInitErr(const char* pszErrDesc = 
        "sockets library initialization error")
        : SockErr(pszErrDesc)
    {
    }
};

/**
* Sockets close exception.
*/
class SockCloseErr : public SockErr
{
public:

    /**
    * Constructor.
    *
    * @param    pszErrDesc pointer to const string, which 
    *           represents the error description string.
    */
    SockCloseErr(const char* pszErrDesc = "socket close error")
        : SockErr(pszErrDesc)
    {
    }
};

/**
* Socket close exception.
*/
class SockCreateErr : public SockErr
{
public:

    /**
    * Constructor.
    *
    * @param    pszErrDesc pointer to const string, which 
    *           represents the error description string.
    */
    SockCreateErr(const char* pszErrDesc = "socket create error")
        : SockErr(pszErrDesc)
    {
    }
};

/**
* Socket set option exception.
*/
class SockSetOptErr : public SockErr
{
public:

    /**
    * Constructor.
    *
    * @param    pszErrDesc pointer to const string, which 
    *           represents the error description string.
    */
    SockSetOptErr(const char* pszErrDesc = "socket set option error")
        : SockErr(pszErrDesc)
    {
    }
};

/**
* Socket get option exception.
*/
class SockGetOptErr : public SockErr
{
public:

    /**
    * Constructor.
    *
    * @param    pszErrDesc pointer to const string, which 
    *           represents the error description string.
    */
    SockGetOptErr(const char* pszErrDesc = "socket get option error")
        : SockErr(pszErrDesc)
    {
    }
};

/**
* Socket bind exception.
*/
class SockBindErr : public SockErr
{
public:

    /**
    * Constructor.
    *
    * @param    pszErrDesc pointer to const string, which 
    *           represents the error description string.
    */
    SockBindErr(const char* pszErrDesc = "socket bind error")
        : SockErr(pszErrDesc)
    {
    }
};

/**
* Socket listen exception.
*/
class SockListenErr : public SockErr
{
public:

    /**
    * Constructor.
    *
    * @param    pszErrDesc pointer to const string, which 
    *           represents the error description string.
    */
    SockListenErr(const char* pszErrDesc = "socket listen error")
        : SockErr(pszErrDesc)
    {
    }
};

/**
* Socket accept exception.
*/
class SockAcceptErr : public SockErr
{
public:

    /**
    * Constructor.
    *
    * @param    pszErrDesc pointer to const string, which 
    *           represents the error description string.
    */
    SockAcceptErr(const char* pszErrDesc = "socket accept error")
        : SockErr(pszErrDesc)
    {
    }
};

/**
* Socket address exception.
*/
class SockAddrErr : public SockErr
{
public:

    /**
    * Constructor.
    *
    * @param    pszErrDesc pointer to const string, which 
    *           represents the error description string.
    */
    SockAddrErr(const char* pszErrDesc = "socket address error")
        : SockErr(pszErrDesc)
    {
    }
};

/**
* Socket send exception.
*/
class SockSendErr : public SockErr
{
public:

    /**
    * Constructor.
    *
    * @param    pszErrDesc pointer to const string, which 
    *           represents the error description string.
    */
    SockSendErr(const char* pszErrDesc = "socket send error")
        : SockErr(pszErrDesc)
    {
    }
};

/**
* NetTimerPool exception.
*/
class NetTimerPoolErr : public SockErr
{
public:

    /**
    * Constructor.
    *
    * @param    pszErrDesc pointer to const string, which 
    *           represents the error description string.
    */
    NetTimerPoolErr(const char* pszErrDesc = "net timer unknown error")
        : SockErr(pszErrDesc)
    {
    }
};

/**
* NetTimerPool timer availability exception.
*/
class NetTimerPoolAvailErr : public SockErr
{
public:

    /**
    * Constructor.
    *
    * @param    pszErrDesc pointer to const string, which 
    *           represents the error description string.
    */
    NetTimerPoolAvailErr(const char* pszErrDesc = "net timer availability error")
        : SockErr(pszErrDesc)
    {
    }
};

/**
* NetTimerPool timer id exception.
*/
class NetTimerPoolIDErr : public SockErr
{
public:

    /**
    * Constructor.
    *
    * @param    pszErrDesc pointer to const string, which 
    *           represents the error description string.
    */
    NetTimerPoolIDErr(const char* pszErrDesc = "net timer id error")
        : SockErr(pszErrDesc)
    {
    }
};

class AMCL_API SockHelper
{
public:
    
    static void initLib();
    static void doneLib();

    static SOCKET create(int iAddrFamily, int iSocketType, int iProtocol);
    static void close(SOCKET s);
    static bool isValid(SOCKET s);
    static bool isConnected(SOCKET s, fd_set* pfdRD, fd_set* pfdWR, 
        fd_set* pfdEX);
    
    static in_addr_t getInetAddrNum(const char* pszInterAddrStr);
    static void setInetAddr(sockaddr_in& sockAddr, int iAddrFamily, 
        uint16_t nPort, in_addr_t nAddr);
    static void setInetAddr(sockaddr_in& sockAddr, int iAddrFamily, 
        uint16_t nPort, const char* pszAddr);

    static void setOpt(SOCKET s, int iLevel, int iOptName, 
        const char* pOptVal, socklen_t iOptLen);
    static void getOpt(SOCKET s, int iLevel, int iOptName, 
        char* pOptVal, socklen_t* piOptLen);

    static int ioctl(SOCKET s, int iCmd, u_long* pArg);

    static void bind(SOCKET s, const sockaddr* pSockAddr, int iNameLen);
    static void listen(SOCKET s, int iBackLog);
    static SOCKET accept(SOCKET s, sockaddr* pSockAddr, socklen_t* pAddrLen);
    
    static SOCKET initLBSocket();
    static bool connectLBSocket(SOCKET s);

    static int sendBuf(SOCKET s, const char* pBuf, int iBufLen, int iFlags);
    static int readBuf(SOCKET s, char* pBuf, int iBufLen);
    static int readPrefixedBuf(SOCKET s, char* pBuf, int iBufLen);

}; //class SockHelper

typedef bool (*FnTimeout)(ticket tk, void*);

struct AMCL_API TimerEvt
{
    TimerEvt* m_pNext;
    timeval   m_TVal;
    FnTimeout m_pfnTimeout;
    void*     m_pArg;
    ticket    m_tk;

}; //struct TimerEvt

class AMCL_API NetTimerPool
{
public:

    NetTimerPool(size_t nMaxCount);
    virtual ~NetTimerPool();
    
    void add(amcl::mt::Mutex& mutex, ticket tk, FnTimeout pfnTimeout, 
        void* pArg, int msec);

    void remove(ticket tk);
    void reset();

    int select(int nMaxFD, fd_set* pfdRD, fd_set* pfdWR, fd_set* pfdEX);
        
    int getAllocatedCount() const;

    bool exists(ticket tk) const;

    void getSemCounters(int& nValue, int& nWaiters) const;
   
private:

    void init();
    void done();

    TimerEvt* getNextAvail();

    TimerEvt* m_pBuf;
    TimerEvt* m_pActive;
    TimerEvt* m_pFree;

    amcl::mt::SemaphoreEx* m_semLock;
    int m_nAllocCount;
    size_t m_nMaxCount;

}; //class NetTimerPool

}; //namespace sock
}; //namespace amcl

#endif // #ifndef amcl_sock_h_included
