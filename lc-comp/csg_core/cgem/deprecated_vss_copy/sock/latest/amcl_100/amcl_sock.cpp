//-----------------------------------------------------------------------------
//
//  Workfile:       amcl_sock.cpp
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

#include "amcl_sock.h"
#include "amcl_time.h"

using namespace amcl::sock;
using namespace amcl::mt;
using namespace amcl::sys;

void SockHelper::initLib()
{
    #ifdef WIN32
        WSADATA wsd;
        if(WSAStartup(MAKEWORD(2, 2), &wsd))
        {
            throw SockLibInitErr();
        }   
    #endif  
}

void SockHelper::doneLib()
{
    #ifdef WIN32
        WSACleanup();
    #endif  
}

SOCKET SockHelper::create(int iAddrFamily, int iSocketType, int iProtocol)
{
    SOCKET s = socket(iAddrFamily, iSocketType, iProtocol);
    if(!isValid(s))
    {
        throw SockCreateErr();  
    }

    return s;
}

void SockHelper::close(SOCKET s)
{
    #ifdef WIN32
        closesocket(s);
    #else
        ::close(s);
    #endif  
}

bool SockHelper::isValid(SOCKET s)
{
    #ifdef WIN32
        return (s != SOCKET_ERROR);
    #else
        return (s >= 0);
    #endif  
}

bool SockHelper::isConnected(SOCKET s, fd_set* pfdRD, fd_set* pfdWR, 
                             fd_set* pfdEX)
{
#ifdef WIN32
    WSASetLastError(0);
    if (!FD_ISSET(s, pfdRD) && !FD_ISSET(s, pfdWR))
    {
        return false;
    }
    if (FD_ISSET(s, pfdEX))
    {
        return false;
    }
    return true;
#else
    int err;
    socklen_t len = sizeof(err);
    errno = 0;			

    if(FD_ISSET(s, pfdRD) && FD_ISSET(s, pfdWR))
    {
        return false;
    }

    if(getsockopt(s, SOL_SOCKET, SO_ERROR, &err, &len) < 0)
    {
        return false;
    }
    
    errno = err;		
    return err == 0;    
#endif
}                 

in_addr_t SockHelper::getInetAddrNum(const char* pszInterAddrStr) 
{
    in_addr_t ret = inet_addr(pszInterAddrStr);
    if(ret == INADDR_NONE)
    {
        throw SockAddrErr();
    }
    return ret;
}

void SockHelper::setInetAddr(sockaddr_in& sockAddr, int iAddrFamily, 
                             uint16_t nPort, in_addr_t nAddr)
{
    sockAddr.sin_family = iAddrFamily;
    sockAddr.sin_port = htons(nPort);
    sockAddr.sin_addr.s_addr = htonl(nAddr);
}

void SockHelper::setInetAddr(sockaddr_in& sockAddr, int iAddrFamily, 
                             uint16_t nPort, const char* pszAddr)
{
    //using temp for exception safety
    sockaddr_in tempAddr = {0};
    
    tempAddr.sin_family = iAddrFamily;
    tempAddr.sin_port = htons(nPort);
    tempAddr.sin_addr.s_addr = getInetAddrNum(pszAddr);
    
    sockAddr = tempAddr;
}

void SockHelper::setOpt(SOCKET s, int iLevel, int iOptName, 
                        const char* pOptVal, socklen_t iOptLen)
{
    if(setsockopt(s, iLevel, iOptName, pOptVal, iOptLen))
    {
        throw SockSetOptErr();  
    }
}

void SockHelper::getOpt(SOCKET s, int iLevel, int iOptName, 
                        char* pOptVal, socklen_t* piOptLen)
{
    if(getsockopt(s, iLevel, iOptName, pOptVal, piOptLen))
    {
        throw SockGetOptErr();  
    }
}

int SockHelper::ioctl(SOCKET s, int iCmd, u_long* pArg)
{
    #ifdef WIN32
        return ioctlsocket(s, iCmd, pArg);
    #else
        return ioctl(s, iCmd, pArg);
    #endif  
}

void SockHelper::bind(SOCKET s, const sockaddr* pSockAddr, int iNameLen)
{
    if(::bind(s, pSockAddr, iNameLen))
    {
        throw SockBindErr();
    }
}

void SockHelper::listen(SOCKET s, int iBackLog)
{
    if(::listen(s, iBackLog))
    {
        throw SockListenErr();
    }
}

SOCKET SockHelper::accept(SOCKET s, sockaddr* pSockAddr, socklen_t* pAddrLen)
{
    SOCKET acceptSock = ::accept(s, pSockAddr, pAddrLen);
    
    if(!SockHelper::isValid(acceptSock))
    {
        throw SockAcceptErr();  
    }   

    return acceptSock;
}

SOCKET SockHelper::initLBSocket()
{
    sockaddr_in addr = {0};
    SockHelper::setInetAddr(addr, AF_INET, 0, INADDR_LOOPBACK);

    SOCKET s = SockHelper::create(AF_PF_INET, SOCK_STREAM, 0);
    
    try
    {
        //set socket options
        int iOptVal = 1;
        SockHelper::setOpt(s, SOL_SOCKET, SO_REUSEADDR, 
            (const char*)(&iOptVal), sizeof(iOptVal));

        SockHelper::bind(s, (const sockaddr*)&addr, sizeof(addr));
        SockHelper::listen(s, 1);
    }
    catch(...)
    {
        SockHelper::close(s);
        throw;
    }

    return s;
}

bool SockHelper::connectLBSocket(SOCKET s)
{
    sockaddr_in addr = {0};
    socklen_t nLen = sizeof(sockaddr_in);
    getsockname(s, (sockaddr*)&addr, &nLen);

    SOCKET sConn = SockHelper::create(AF_PF_INET, SOCK_STREAM, 0);
    return (connect(sConn, (sockaddr*)&addr, nLen) == 0);
}

int SockHelper::sendBuf(SOCKET s, const char* pBuf, int iBufLen, int iFlags)
{
    int iCount = 0;
    int iSendCount;


    while(iCount < iBufLen)
    {
        iSendCount = ::send(s, pBuf + iCount, iBufLen - iCount, iFlags);

        if(iSendCount < 0) 
        {
            //error sending data
            if (errno == EINTR)
            {
                //interrupted by signal, so continue
                continue;
            }
            //other error occurred
            return -1;
        }
        
        iCount += iSendCount;
    }

    return iCount;
}

int SockHelper::readBuf(SOCKET s, char* pBuf, int iBufLen)
{
    int iRecvCount = 0;
    int iCount = iBufLen;
    
    //receive data by portions
    while (iCount > 0)
    {
        iRecvCount = recv(s, pBuf, iCount, 0);
        if (iRecvCount < 0)
        {
            //error receiving data
            if (errno == EINTR)
            {
                //interrupted by signal, so continue
                continue;
            }
            //other error occurred
            return -1;
        }
        if (iRecvCount == 0)
        {
            //EOF
            return iBufLen - iCount;
        }
        //adjust buffer
        pBuf += iRecvCount;
        iCount -= iRecvCount;
    }
    return iBufLen;
};

int SockHelper::readPrefixedBuf(SOCKET s, char* pBuf, int iBufLen)
{
	int iRecvCount = 0;
	
    //get the prefix (4 bytes), which contains the length of following
    //message
	iRecvCount = readBuf(s, pBuf, 4);
	if (iRecvCount != 4)
    {
		return iRecvCount < 0 ? -1 : 0;
    }
    
    int iPrefix = *(int*)pBuf;

    //memcpy(&iPrefix, pBuf, 4);
	iPrefix = (int)ntohl(iPrefix);
	if (iPrefix > iBufLen)
	{
		//no space in buffer to read whole message, we will 
        //use the provided buffer to read the message by portions
        //and then exit with an error code.
		while (iPrefix > 0)
		{
			iRecvCount = readBuf(s, pBuf + 4, iBufLen);
			if (iRecvCount != iBufLen)
            {
				return iRecvCount < 0 ? -1 : 0;
            }
			
            iPrefix -= iBufLen;
			if (iPrefix < iBufLen)
            {
				iBufLen = iPrefix;
            }
		}
		errno = EMSGSIZE;
		return -1;
	}

	//read the message
	iRecvCount = readBuf(s, pBuf + 4, iPrefix);
	
    if (iRecvCount != iPrefix)
    {
		return iRecvCount < 0 ? -1 : 0;
    }
    else
    {
        iRecvCount +=4; //add the length of prefix
    }
	
    return iRecvCount;
}

NetTimerPool::NetTimerPool(size_t nMaxCount)
    : m_nMaxCount(nMaxCount)
{
    m_semLock = new SemaphoreEx((int)m_nMaxCount);
    m_pBuf = new TimerEvt[m_nMaxCount];
    init();
}

NetTimerPool::~NetTimerPool()
{
    delete[] m_pBuf;

    delete m_semLock;
    m_semLock = NULL;

    done();
}

void NetTimerPool::init()
{
    TimerEvt* pTE = NULL;

    //initialize the linked list
    m_pActive = NULL;
    m_pFree = m_pBuf;

    for (pTE = m_pFree; pTE < m_pFree + m_nMaxCount - 1; pTE++)
    {
        pTE->m_pNext = pTE + 1;
    }
    pTE->m_pNext = NULL;

    m_nAllocCount = 0;
}

void NetTimerPool::done()
{
        
}

void NetTimerPool::add(Mutex& mutex, ticket tk, FnTimeout pfnTimeout, 
                       void* pArg, int msec)
{
    m_semLock->lock(mutex);
    ++m_nAllocCount;

    //Get the available timer
    TimerEvt*  pTE = getNextAvail();

    //initialize the timer
    pTE->m_pfnTimeout = pfnTimeout;
    pTE->m_pArg = pArg;

    //get the current time value
    Time::getCurTime(&pTE->m_TVal, NULL);

    pTE->m_TVal.tv_usec += msec * 1000;

    if (pTE->m_TVal.tv_usec > 1000000)
    {
	    pTE->m_TVal.tv_sec += pTE->m_TVal.tv_usec / 1000000;
	    pTE->m_TVal.tv_usec %= 1000000;
    }

    TimerEvt*  pTECur = NULL;
    TimerEvt** ppTEPrev = NULL;
    //find the position to insert the new timer to the active
    //timers list. All timer values before the inserted should be less 
    //or equal the inserted and all values after should be more than 
    //inserted
    for (ppTEPrev = &m_pActive, pTECur = m_pActive;
         pTECur && !timercmp( &pTE->m_TVal, &pTECur->m_TVal, <);
	     ppTEPrev = &pTECur->m_pNext, pTECur = pTECur->m_pNext)
    {
    }

    //insert the new timer at the found position
    *ppTEPrev = pTE;
    pTE->m_pNext = pTECur;
    pTE->m_tk = tk;	
}

void NetTimerPool::remove(ticket tk)
{
    m_semLock->unlock();
    --m_nAllocCount;
    
	TimerEvt* pTECur  = NULL;
    TimerEvt** ppTEPrev = NULL;
	
    //find the timer to remove from actives list
	for (ppTEPrev = &m_pActive, pTECur = m_pActive;
		 pTECur && tk != pTECur->m_tk;
         ppTEPrev = &pTECur->m_pNext, pTECur = pTECur->m_pNext)
	{
    }

    if (pTECur == NULL)
	{
        //no timer with given id exists in the actives list
		throw NetTimerPoolIDErr();
	}
    
    //add the removed timer to the list of free timers
	*ppTEPrev = pTECur->m_pNext;
	pTECur->m_pNext = m_pFree;
	m_pFree = pTECur;
}

void NetTimerPool::reset()
{
    while(m_nAllocCount != 0)
    {
        m_semLock->unlock();
        --m_nAllocCount;
    }

    done();
    init();
}

int NetTimerPool::select(int nMaxFD, fd_set* pfdRD, fd_set* pfdWR, 
                         fd_set* pfdEX)
{
	fd_set fdRDmask;
	fd_set fdWRmask;
	fd_set fdEXmask;
	
    //store fd sets
	if (pfdRD)
    {
		fdRDmask = *pfdRD;
    }
	
    if (pfdWR)
    {
		fdWRmask = *pfdWR;
    }
	
    if (pfdEX)
    {
		fdEXmask = *pfdEX;
    }

    struct timeval tNow;
	struct timeval tVal;

	while(true)
	{
        Time::getCurTime(&tNow, NULL);

		while (m_pActive && !timercmp(&tNow, &m_pActive->m_TVal, <))
		{
            //if there are active timers expired, notify about timeout
			if(!m_pActive->m_pfnTimeout(m_pActive->m_tk, m_pActive->m_pArg))
            {
                return 0;
            }
		}
		
        if (m_pActive)
		{
            //correct the first active timer value according to current
            //time
			tVal.tv_sec = m_pActive->m_TVal.tv_sec - tNow.tv_sec;;
			tVal.tv_usec = m_pActive->m_TVal.tv_usec - tNow.tv_usec;
			if (tVal.tv_usec < 0)
			{
				tVal.tv_usec += 1000000;
				tVal.tv_sec--;
			}
		}
		else if (pfdRD == NULL && pfdWR == NULL && pfdEX == NULL)
        {
			return 0;
        }
		else
        {
            tVal.tv_sec = 0;
            tVal.tv_usec = 10000;
        }
		
        int iRet = ::select(nMaxFD, pfdRD, pfdWR, pfdEX, &tVal);
        
		if (iRet < 0)
        {
			return -1;
        }
		if (iRet > 0)
        {
			return iRet;
        }

        //restore fd sets
        if (pfdRD)
        {
			*pfdRD = fdRDmask;
        }
		if (pfdWR)
        {
			*pfdWR = fdWRmask;
        }
		if (pfdEX)
        {
			*pfdEX = fdEXmask;
        }
	}
}

TimerEvt* NetTimerPool::getNextAvail()
{
    if(!m_pFree)
    {
        throw NetTimerPoolAvailErr();
    }

    TimerEvt* pTECur = m_pFree;
    m_pFree = pTECur->m_pNext;
    
    return pTECur;
}

int NetTimerPool::getAllocatedCount() const
{
    return m_nAllocCount;
}

bool NetTimerPool::exists(ticket tk) const
{
    TimerEvt* pNext = NULL;
    for(pNext = m_pActive; pNext && tk != pNext->m_tk; pNext = pNext->m_pNext)
    {
    }   
    if(pNext)
    {
        return true;
    }
    return false;
}

void NetTimerPool::getSemCounters(int& nValue, int& nWaiters) const
{
    m_semLock->getCounters(nValue, nWaiters);
}
