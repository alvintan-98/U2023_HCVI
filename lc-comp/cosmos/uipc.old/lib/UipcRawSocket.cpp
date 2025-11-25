#include "UipcRawSocket.h"
#include "UipcException.h"
#include <errno.h>
#include <sstream>
#include <string.h>
#ifdef __linux__
#include <fcntl.h>
#include <sys/ioctl.h>
#include <sys/socket.h>
#include <netdb.h>
#include <unistd.h>
#else
#include <WinSock2.h>
#include <WS2tcpip.h>
#endif

#include <atomic>

using namespace std;
using namespace LTXC::Uipc;


RawSocket::RawSocket()
{
#ifdef __linux__
    sock = -1;
#else
    sock = INVALID_SOCKET;
#endif
}


#ifdef __linux__
RawSocket::RawSocket(int sock)
    : sock(sock)
#else
RawSocket::RawSocket(SOCKET sock)
    : sock(sock)
#endif
{
}


#ifdef __linux__
RawSocket::operator int() const
#else
RawSocket::operator SOCKET() const
#endif
{
#ifdef __linux__
    std::lock_guard<std::mutex> lock(sockMtx);
#endif
    return sock;
}


//-----------------------------------------------------------------------------
//
// Read 'length' amount of data from the socket into the specified address.
//
// Note - this read is not buffered.
//
//-----------------------------------------------------------------------------

void RawSocket::read(uint8_t* address, size_t length)
{
    // Loop while we still need to read something (more).

    while (length > 0)
    {
#ifdef __linux__
        ssize_t readed;
        readed = ::read(sock, address, length);

        // Where we interrupted?

        if ((readed == -1) && (errno == EINTR))
            continue;
#else
        int readed;
        readed = recv(sock, (char*)address, (int)length, 0);
#endif
        // Has the socket been closed?

        if (readed <= 0)
        {
            stringstream error;

            error << "socket communications error: cannot read";
            error << ", socket " << sock;
            error << ", return " << readed;
#ifdef __linux__
            error << ", errno " << errno;

            char message[1024];
            error << ", " << strerror_r(errno, message, 1024);
#else
            error << ", error " << WSAGetLastError();
#endif

            throw CommsException(error.str());
        }

        // Everything is normal, although the read call may not
        // have read the full length we requested. So figure
        // out how much more (if any) we need to read.

        length -= readed;
        address += readed;
    }
}


//-----------------------------------------------------------------------------
//
// Write 'length' amount of data from address 'source' to the socket.
//
// Note - this write is not buffered.
//
//-----------------------------------------------------------------------------

void RawSocket::write(const void* address, size_t length)
{
    const char* source = reinterpret_cast<const char*>(address);

    while (length > 0)
    {
#ifdef __linux__
        std::lock_guard<std::mutex> lock(sockMtx);
        ssize_t written = ::write(sock, source, length);

        // Where we interrupted?

        if ((written == -1) && (errno == EINTR))
            continue;
#else
        int written = send(sock, source, (int)length, 0);
#endif

        if (written < 0)
        {
            stringstream error;

            error << "socket communications error: cannot write";
            error << ", socket " << sock;
            error << ", return " << written;
#ifdef __linux__
            error << ", errno " << errno;

            char message[1024];
            error << ", " << strerror_r(errno, message, 1024);
#else
            error << ", error " << WSAGetLastError();
#endif

            throw CommsException(error.str());
        }

        length -= written;
        source += written;
    }
}


void RawSocket::shutdown()
{
#ifdef __linux__
    std::lock_guard<std::mutex> lock(sockMtx);
#endif
    if (isValid())
    {
#ifdef __linux__
        (void)::shutdown(sock, SHUT_RDWR);
#else
        (void)::shutdown(sock, SD_BOTH);
#endif
    }
}


void RawSocket::close()
{
#ifdef __linux__
    std::lock_guard<std::mutex> lock(sockMtx);
#endif
    if (isValid())
    {
#ifdef __linux__
        (void)::close(sock);
        sock = -1;
#else
        closesocket(sock);
        sock = INVALID_SOCKET;
#endif
    }
}


bool RawSocket::isValid() const
{
#ifdef __linux__
    return (sock != -1);
#else
    return (sock != INVALID_SOCKET);
#endif
}


void RawSocket::enableKeepAlive()
{
    // Enable keep-alive on the socket we're serving. If the client goes away
    // cleanly, then the blocking read call that we are waiting on will return
    // with a broken socket error. However, if the client is unexpectedly
    // disconnected or the network between us is broken, then we may not know
    // about it. So keep-alive will eventually ensure that we notice.

    int keepAlive = 1;

    if (setsockopt(sock, SOL_SOCKET, SO_KEEPALIVE, (const char*)&keepAlive, sizeof(keepAlive)) != 0)
        throw CommsException("cannot enable keep-alive on the socket");
}


uint16_t RawSocket::getPort() const
{
    struct sockaddr_in addr;
    socklen_t          addrlen = sizeof(addr);

    if (getsockname(sock, (struct sockaddr*)&addr, &addrlen) == -1)
        throw CommsException("cannot get server socket name");

    return ntohs(addr.sin_port);
}


void RawSocket::initialize()
{
    static atomic_flag initialized = ATOMIC_FLAG_INIT;

    if (initialized.test_and_set() == false)
    {
#ifndef __linux__
        WSADATA wsaData;
        (void)WSAStartup(MAKEWORD(2, 2), &wsaData);
#endif
    }
}


//-----------------------------------------------------------------------------
//
// Creates a socket to a server.
//
//-----------------------------------------------------------------------------

RawSocket LTXC::Uipc::makeSocketToServer(const IpAddress& ipAddress)
{
    // Obtain IP addresses matching the host and port.

    struct addrinfo hints;
    memset(&hints, 0, sizeof(hints));
    hints.ai_family   = AF_UNSPEC; // Allow IPv4 or IPv6.
    hints.ai_socktype = SOCK_STREAM;

    struct addrinfo*  results;
    std::stringstream strm;
    strm << ipAddress.port;
    string portStr = strm.str();

    if (getaddrinfo(ipAddress.host.c_str(), portStr.c_str(), &hints, &results) != 0)
    {
        string message = string("Unrecognized host, address \"") + ipAddress.host + "\", port \"" + portStr + "\"";
        throw CommsException(message);
    }

    // Try each address in turn until we successfully connect.

    struct addrinfo* rp;
    RawSocket        sock;

    for (rp = results; rp != NULL; rp = rp->ai_next)
    {
        sock = socket(rp->ai_family, rp->ai_socktype, rp->ai_protocol);
        if (!sock.isValid())
            continue;

#ifdef __linux__
        fcntl(sock, F_SETFD, FD_CLOEXEC);
#endif

        if (connect(sock, rp->ai_addr, (int)rp->ai_addrlen) != -1)
            break; // Success.

        sock.close();
    }

    freeaddrinfo(results);

    if (rp == NULL)
        throw CommsException("Cannot connect to the host");

    return sock;
}


//-----------------------------------------------------------------------------
//
// Creates a serving socket.
//
//-----------------------------------------------------------------------------

RawSocket LTXC::Uipc::makeServerSocket()
{
    // First, create a socket

    RawSocket sock = socket(AF_INET, SOCK_STREAM, 0);
    if (!sock.isValid())
        throw CommsException("cannot create server socket");

#ifdef __linux__
    fcntl(sock, F_SETFD, FD_CLOEXEC);
#endif

    // Now bind it to an available port

    struct sockaddr_in addr;
#ifdef __linux__
    addr.sin_family = AF_UNSPEC; // Use IPV4 or IPV6
#else
    addr.sin_family = AF_INET; // Windows doesn't accept AF_UNSPEC, so only use IPV4
#endif
    addr.sin_addr.s_addr = INADDR_ANY; // Listen on all interfaces
    addr.sin_port        = 0;          // Any port is ok

    if (::bind(sock, (struct sockaddr*)&addr, sizeof(addr)) == -1)
        throw CommsException("cannot bind server socket");

    // And finally, start listening

    if (listen(sock, SOMAXCONN) == -1)
        throw CommsException("cannot listen on server socket");

    return sock;
}


//-----------------------------------------------------------------------------
//
// Useful utility function.
//
//-----------------------------------------------------------------------------

string LTXC::Uipc::getHostname()
{
    char host[NI_MAXHOST];

    if (gethostname(host, NI_MAXHOST) != 0)
        throw CommsException("cannot get hostname");

    return host;
}
