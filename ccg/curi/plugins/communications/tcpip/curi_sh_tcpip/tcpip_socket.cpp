
#include <cmos_curi_platform.h>
#include <cmos_curi_communications.h>
#include <cmos_PrecisionTimer.h>


#include <memory.h>
#include <sstream>
#include <fcntl.h>
#include <sys/types.h>

#if (defined(WIN32) || defined(_WINDOWS))
#ifndef CURI_PLATFORM_USE_WINDOWS_H
    #include <afxmt.h>
#endif
	#include <conio.h>
    #include <process.h>

    #define READ_SOCKET(s, b, l) 	recv(s, b, l, 0)
    #define CLOSE_SOCKET	closesocket
    #define GET_SOCKET_ERROR(e) { e = (long) WSAGetLastError(); }
//	#define END_THREAD(t) CloseHandle(t)
    #define END_THREAD(t) _endthread()
    #define SOC_SIZE int

#else
    #include <unistd.h>
    #include <signal.h>
    #include <sys/errno.h>
    #include <sys/socket.h>
    #include <netinet/in.h> // For struct sockaddr_in
    #include <arpa/inet.h> // For inet_<> functions.

    #define READ_SOCKET(s, b, l) 	read(s, b, l)
    #define CLOSE_SOCKET	close
    #define GET_SOCKET_ERROR(e) { e = -1; }
    #define END_THREAD(t) pthread_exit(0)
    #define SOC_SIZE socklen_t


#endif
#include "tcpip_socket.h"

using namespace curi::plugins;


void socketPort::common_init(void)
{
#if (defined(WIN32) || defined(_WINDOWS))
    WSAStartup(MAKEWORD(2, 2), &m_wsaData);
#endif

    m_errorCode = 0;
    m_errorStr = "";

    m_socket = (TD_SOCKET) -1;
    m_activeSocket = (TD_SOCKET) -1;


    m_serverMode = false;
    m_localHostOnly = false;
    m_useFQN = false;

    m_allowListen = false;

    m_pingState = false;
    m_pingRunning = false;
    m_pingTime = 100;
    m_pingStr = "QUERY";
    m_port = 8080;
    m_ipAddr = "127.0.0.1";
    m_FQN = "localhost";
    m_termination = "";

    try { // sometimes vectors throw on clear of empty vector.
        m_readBufferVec.clear();
    } catch (...) {
        PRINT_EXCEPTION("socketPort::common_init:m_readBufferVec.clear");
    }
}



socketPort::~socketPort()
{
    stopListener();

    if ((int) m_socket > -1) CLOSE_SOCKET(m_socket);
#if (defined(WIN32) || defined(_WINDOWS))
    WSACleanup();
#endif

    m_dataBlock.release();
    m_threadStartBlock.release();

}


void socketPort::clear(void)
{
    m_mutex.access();

    try {  // Check if this clear causes the data to be deleted correctly
        if (m_readBufferVec.size() != 0) {
            m_dataBlock.access();
            m_readBufferVec.clear();
        }
    } catch (...) {
        PRINT_EXCEPTION("socketPort::clear");
    }

    m_mutex.release();
}


bool socketPort::pop_front(std::string& data)
{ // If CString, must be ascii

    bool ok = true;
    bool bufferResized = false;

    m_mutex.access();
    try {
        if (m_readBufferVec.size() == 0) ok = false;
        else {
            data = m_readBufferVec[0].data(); // data() is always null terminated, so we cannont copy more than the buffer.
            if (data.length() != m_readBufferVec[0].length()) {
                // Not an error, just means there was an ealier null terminaition,
                // multpile lines transmitted at the same time?
                m_errorCode = 1;
                m_errorStr = "WARNING: ASCII data lost during read.";

                // Duplicated following erase call to remind me of
                // lost data. May push the remaining data back on
                // stack later. For now, just discard.
                // bufferResized = true; do resize logic.
            }

            // data now contains the ascii string, take care of terminatations.
            if (m_termination.length() > 0) {
                size_t loc = data.find_first_of(m_termination);
                if (loc != std::string::npos) {
                    std::string remainData = data.substr(loc+m_termination.length());
                    data = data.substr(0, loc);
                    if (remainData.length() > 0) {
                        // bufferResized = true; do resize logic.
                    }
                }
            }
            if (!bufferResized) m_readBufferVec.erase(m_readBufferVec.begin());
        }
    } catch (...) {
        ok = false;
        PRINT_EXCEPTION("socketPort::pop_front(std::string& data)");
    }

    if (m_readBufferVec.size() == 0) m_dataBlock.access();

    m_mutex.release();
    return ok;
}

bool socketPort::pop_front(char *data, unsigned long& len)
{
    bool ok = true;
    m_mutex.access();
    try {
        if (m_readBufferVec.size() == 0)    ok = false;
        else {
            unsigned long copySize = m_readBufferVec[0].length();
            if (copySize > len) copySize = len; // truncate
            memcpy(data, m_readBufferVec[0].data(), copySize);
            len = copySize; // update
            m_readBufferVec.erase(m_readBufferVec.begin());
        }
    } catch (...) {
        ok = false;
        PRINT_EXCEPTION("socketPort::pop_front(char *data, unsigned long& len)");
    }

    if (m_readBufferVec.size() == 0) m_dataBlock.access();

    m_mutex.release();
    return ok;
}

bool socketPort::pop_wait_front(std::string& reply, unsigned long time_ms)
{
    bool ok = false;
#if 0
    // Sleeping for 10uS slots, bad, will
    // replace with proper blocking later.
    // I cannot use signals as I am not
    // sure what the executable that called
    // this code is doing with these signals
    // in the same process.
    for (int i = 0; i < 500; i++) {
        ok = pop_front(reply);
        if (ok) break;
        else _SLEEP_USEC_(10);
    }
#else
    try {
        if (m_dataBlock.waitForAccess(time_ms)) {
            ok = pop_front(reply);
        } else {

#ifdef DEBUG
            //did not get access to m_dataBlock, means no reply from robot until now, diconnected, jam,..
            std::cout << "ERROR: Did not get reply from robot after " << time_ms << " ms" << std::endl;
            std::cout << "       Please change the Timeout value in curi_conf.xml for this robot!" << std::endl;
            std::cout << "       Try it again now with a timeout of 10 seconds" << std::endl;
#endif

            if (m_dataBlock.waitForAccess(10000)) {
#ifdef DEBUG
                std::cout << "Got m_dataBlock access within timout of " << time_ms << " ms" << std::endl;
#endif
                ok = pop_front(reply);
            } else {
#ifdef DEBUG
                //did not get access to m_dataBlock, means no reply from robot until now, diconnected, jam,..
                std::cout << "ERROR: Did not get reply from robot after 10 seconds." << std::endl;
                std::cout << "       Giving up now!!" << std::endl;
#endif
                ok = false;
            }
        }
    } catch (...) {
        PRINT_EXCEPTION("socketPort::pop_wait_front(std::string& reply, unsigned long time_ms)");
    }
#endif
    return ok;
}

bool socketPort::pop_wait_front(char *data, unsigned long& len, unsigned long time_ms) {
    bool ok = false;
#if 0
    // Sleeping for 10uS slots, bad, will
    // replace with proper blocking later.
    // I cannot use signals as I am not
    // sure what the executable that called
    // this code is doing with these signals
    // in the same process.
    for (int i = 0; i < 500; i++) {
        ok = pop_front(data, len);
        if (ok) break;
        else _SLEEP_USEC_(10);
    }
#else
    try {
        if (m_dataBlock.waitForAccess(time_ms)) {
            ok = pop_front(data, len);
        } else {
#ifdef DEBUG
            //did not get access to m_dataBlock, means no reply from robot until now, diconnected, jam,..
            std::cout << "ERROR: Did not get reply from robot after " << time_ms << " ms" << std::endl;
            std::cout << "       Please change the Timeout value in curi_conf.xml for this robot!" << std::endl;
            std::cout << "       Try it again now with a timeout of 10 seconds" << std::endl;
#endif
            if (m_dataBlock.waitForAccess(10000)) {
                ok = pop_front(data, len);
            } else {
#ifdef DEBUG
                //did not get access to m_dataBlock, means no reply from robot until now, diconnected, jam,..
                std::cout << "ERROR: Did not get reply from robot after 10 seconds." << std::endl;
                std::cout << "       Giving up now!!" << std::endl;
#endif
                ok = false;
            }
        }
    } catch (...) {
        PRINT_EXCEPTION("socketPort::pop_wait_front(char *data, unsigned long& len, unsigned long time_ms)");
    }
#endif
    return ok;
}

bool socketPort::sendData(const std::string& data)
{ // CString, so must be ASCII
    std::string l_outData = data + m_termination;
    return sendData(l_outData.c_str(), (int) l_outData.length());
}

bool socketPort::sendData(const char* data, int dataLen)
{
    if ((int) m_socket < 1) {
        m_errorCode = -1;
        m_errorStr = "No top level socket";
        return false;
    }

    if (m_activeSocket < 1) {
        m_errorCode = -4;
        m_errorStr = "No active socket";
        return false;
    }
    return((   send(m_activeSocket, data, dataLen, 0 ) == dataLen ) ? true : false);
}



bool socketPort::startSocket(void)
{
    bool ok = true;
    try {


        if ((int) m_socket < 0) {
            try {
                m_socket = socket(AF_INET, SOCK_STREAM, 0);
            } catch (...) {
                ok = false;

                PRINT_EXCEPTION("socketPort::startSocket(void) m_socket = socket(AF_INET, SOCK_STREAM, 0);");
            }
        } else return true; // Socket already started.


        if (!ok || ((int) m_socket < 0)) {
            GET_SOCKET_ERROR(m_errorCode);
            m_errorStr = "ERROR: Failed to create top level socket";
            PRINT_EXCEPTION("socketPort::startSocket Failed to create top level socket");

            return false;
        }

        struct sockaddr_in l_serv_addr;
        memset(&l_serv_addr, 0, sizeof(l_serv_addr));

        l_serv_addr.sin_family = AF_INET;

        if (m_localHostOnly) {
            l_serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
        } else {
            l_serv_addr.sin_addr.s_addr = (m_serverMode ? htonl(INADDR_ANY) : inet_addr(m_ipAddr.c_str()));
        }

        l_serv_addr.sin_port = htons(m_port);

        if (m_serverMode) {
            try {

                if (bind(m_socket, (struct sockaddr *)&l_serv_addr, sizeof(l_serv_addr)) < 0) {
                    m_errorCode = -2;
                    m_errorStr = "Failed to bind to socket";
                    ok = false;
                    PRINT_EXCEPTION("socketPort::startSocket m_serverMode Failed to bind to socket");
                }
            } catch (...) {
                PRINT_EXCEPTION("socketPort::startSocket m_serverMode, catch at bind, Failed to bind to socket");
            }

            if (ok) {
                try {

                    if (listen(m_socket, 5) < 0) {
                        m_errorCode = -3;
                        m_errorStr = "Failed to set listeners on socket";
                        ok = false;
                        PRINT_EXCEPTION("socketPort::startSocket m_serverMode Failed to set listeners on socket");
                    }
                } catch (...) {
                    PRINT_EXCEPTION("socketPort::startSocket m_serverMode, catch at listen, Failed to set listeners on socket");
                }

            }
        } else { // Client mode, so start the connection.
            try {
                if (connect(m_socket, (struct sockaddr *)&l_serv_addr, sizeof(l_serv_addr)) < 0) {
                    m_errorCode = -2;
                    m_errorStr = "Failed to connect client to socket";
                    ok = false;
                    PRINT_EXCEPTION("socketPort::startSocket:client mode:Failed to connect client to socket");
                }
            } catch (...) {
                PRINT_EXCEPTION("socketPort::startSocket m_serverMode, catch at connect,Failed to connect client to socket ");
            }
        }

        if (ok) ok = listenToSocket();

        if (!ok) {
            CLOSE_SOCKET(m_socket);
            m_socket = (TD_SOCKET) -1;
        }

    } catch (...) {
        PRINT_EXCEPTION("socketPort::startSocket fatal, end ");
    }
    return ok;
}

const std::string& socketPort::convTerm(const std::string& term) {
    m_termination = "";
    if (term.size() > 0) {
        size_t i;
        for (i = 0; i < term.size(); i++) {
            if (term[i] == '\\') {
                i++;
                if (i < term.size()) {
                    if ((term[i] == 'r') || (term[i] == 'R')) m_termination += "\r";
                    else if ((term[i] == 'n') || (term[i] == 'N')) m_termination += "\n";
                    else {
                        m_termination += term[i-1]; m_termination += term[i];
                    } // Just pass on the data
                } else m_termination =+ term[i-1]; // somehow got past the end of string, pass last char over.
            } else m_termination += term[i];
        }
    }
    return m_termination;
}



void unblockRead(int signum)
{
    return;
}

THREAD_VOID socketPort::threadListener( void *readerClass )
{
#if (defined(WIN32) || defined(_WINDOWS))
#else
    // Add action for SIGHUP, this is to allow the thread to
    // terminate correctly without displaying "hangup" on screen.
    struct sigaction new_action, old_action;

    new_action.sa_handler = unblockRead;
    sigemptyset (&new_action.sa_mask);
    new_action.sa_flags = 0;

    sigaction (SIGHUP, NULL, &old_action);
    if (old_action.sa_handler != SIG_IGN) sigaction (SIGHUP, &new_action, NULL);

#endif
    socketPort *ptr = (socketPort *) readerClass;
    while ( ptr->m_allowListen && ptr->doListen() ) {
    } // change this to allow cleaner termination
    END_THREAD(ptr->m_listenThread);
}

bool socketPort::listenToSocket(void) 
{
    m_allowListen = true;

#if (defined(WIN32) || defined(_WINDOWS))
    m_listenThread = (HANDLE) _beginthread((socketPort::threadListener),0,(void*)this); // , 0, lpdwThreadId);
    if ((INT_PTR) m_listenThread < 0)  m_errorCode = -1;
#else
    m_errorCode = pthread_create(&m_listenThread, NULL, 
                                 socketPort::threadListener, (void *)this);
#endif
    if (m_errorCode != 0) {
        m_errorStr = "ERROR: Failed to start socket listen thread.";
        m_allowListen = false;
        return false;
    }
    m_threadStartBlock.access();
    return true;
}
bool socketPort::stopListener(void)
{
#ifdef DEBUG
    std::cout << "socketPort::stopListener m_allowListen,m_pingState, m_port(" << m_allowListen << ", " << m_pingState << ", " << m_port << ")" << std::endl;
#endif

    if (!m_allowListen) return true; // Should already be stopped.

    m_allowListen = false;

#if (defined(WIN32) || defined(_WINDOWS))
#else
    pthread_kill(m_listenThread, SIGHUP); // Use hangup signal as it is basically what we want it to do.
    pthread_join(m_listenThread, NULL);
#endif


    return true;

}

bool socketPort::doListen(void)
{
    if ((int) m_socket < 0) {
        _SLEEP_MSEC_(100);
        m_threadStartBlock.release();
#ifdef DEBUG
        std::cout << "socketPort::doListen m_socket < 0  (" << m_socket << ", " << m_pingState << ", " << m_port << ")" << std::endl;
#endif
        return m_serverMode; // Need check for destructor situation
    }

    m_activeSocket = -1;
    if (m_serverMode) {
        struct sockaddr_in l_sockAddr;
        SOC_SIZE l_sockSize = sizeof(l_sockAddr);
        try {
            m_activeSocket = (int) accept(m_socket, (struct sockaddr *)&l_sockAddr, &l_sockSize);
        } catch (...) {
            PRINT_EXCEPTION("socketPort::doListen:m_activeSocket = (int) accept(m_socket, (struct sockaddr *)&l_sockAddr, &l_sockSize);");
        }

        if (m_activeSocket < 1) {
            m_activeSocket = -1;
            _SLEEP_MSEC_(100);
            m_threadStartBlock.release();
#ifdef DEBUG
            std::cout << "socketPort::doListen m_activeSocket < 1  (" << m_activeSocket << ", " << m_pingState << ", " << m_port << ")" << std::endl;
#endif
            return m_serverMode;
        }
    } else m_activeSocket = m_socket; // We are already connected so just use our main socket.

    m_threadStartBlock.release();
    int len = 0;

    char buffer[2048];

    do {
        len = READ_SOCKET(m_activeSocket, buffer, sizeof(buffer));
        if (len > 0) {
            push_back(buffer, len);
        }
    } while (m_allowListen && (len > 0));

#ifdef DEBUG
    std::cout << "socketPort::doListen before CLOSE_SOCKET" << std::endl;
#endif
    CLOSE_SOCKET(m_activeSocket);
    m_activeSocket = (TD_SOCKET) -1;

    if (!m_serverMode) m_socket = (TD_SOCKET) -1;
    return m_serverMode;
}

bool socketPort::push_back(const char *data, int len)
{
    bool ok = true;
    m_mutex.access();
    try {
        m_readBufferVec.push_back(CBinaryData(data, len));
    } catch (...) {
        ok = false;
        PRINT_EXCEPTION("socketPort::push_back(const char *..:m_readBufferVec.push_back(CBinaryData(data, len));");
    }
    m_dataBlock.release(); // For blocking data calls.
    m_mutex.release();
    return ok;
}


bool socketPort::ListenerPing(const std::string& pingStr, long ms, bool runState)
{

    m_pingState = runState;
    m_pingTime = ms;
    m_pingStr = pingStr;
    if (m_pingRunning == false) {
        m_pingRunning = true;

#if (defined(WIN32) || defined(_WINDOWS))
        m_pingThread = (HANDLE) _beginthread((socketPort::pingThread),0,(void*)this);   // , 0, lpdwThreadId);
        if ((INT_PTR) m_listenThread < 0)  m_errorCode = -1;

#else

        m_errorCode = pthread_create(&m_pingThread, NULL, socketPort::pingThread, (void *)this);
#endif

        if (m_errorCode != 0) {
            m_errorStr = "ERROR: Failed to start socket listen thread.";
            m_allowListen = false;
            m_pingRunning = false;
            return false;
        }
    }

    return true;
}


THREAD_VOID socketPort::pingThread( void *readerClass )
{
    socketPort *ptr = (socketPort *) readerClass;

    bool ok = true;
    std::string reply;
    do {
        if (ptr->m_pingState) {
            if (ok) ok = ptr->sendData(ptr->m_pingStr);
            if (ok) ok = ptr->pop_wait_front(reply);
        }
        _SLEEP_MSEC_(ptr->m_pingTime);

    } while ( ok && (ptr->m_activeSocket != -1));

    ptr->m_pingRunning = false;
    END_THREAD(ptr->m_listenThread);
}

