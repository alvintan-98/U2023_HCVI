/*************************************************************************\
* (c) Copyright 2018-2018, Cohu Corporation                               *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                All Rights Reserved. *
\*************************************************************************/

#include "tcp_socket.h" // First include to assure can compile standalone.

#include "cosmlib/exception/Exceptions.h"
#include "cosmlib/numeric/EngValue.h"
#include "cosmlib/string_util/EnvAccess.h"
#include "cosmlib/time/MicroSecDelay.h"
#include "cosmlib/time/CpuTickTime.h"

#include <unistd.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/ioctl.h>
#include <netinet/tcp.h>
#include <fcntl.h>
#include <string.h>
#include <iomanip>

using namespace LTXC;
using SCPI::TCP_SOCKET;

namespace {
int verbose(Cosmos::EnvAccess::getInt("TCP_SOCKET_VERBOSE", 0));


void dump(const void* pMem, int nBytes, int uFormat, int uBase)
{
    if (verbose & 0x0001)
    {

        int uOffset;
        int uColumn;
        int nColumns;
        int uLineOffset;

        switch (nBytes)
        {
            case 0:
                nBytes = 0;
                break;
        }

        switch (uFormat)
        {
            default:
                uFormat = 1;
                nColumns = 16;
                break;
            case 1:
                nColumns = 16;
                break;
            case 2:
                nColumns = 8;
                break;
            case 3:
                case 4:
                nColumns = 8;
                break;
            case 8:
                nColumns = 4;
                break;
        }

        for (uOffset = 0; uOffset < nBytes;)
        {
            uLineOffset = uOffset;
            printf("          ");
            printf("%08X", (unsigned int) (uOffset) + uBase);
            printf(":  ");

            for (uColumn = 0; uColumn < nColumns; uColumn++)
            {
                printf(" ");

                if (uOffset < nBytes)
                {
                    switch (uFormat)
                    {
                        case 1:
                            printf("%02X", (unsigned int) *(unsigned char*) ((char*) pMem + uOffset));
                            break;
                        case 2:
                            printf("%04X", (unsigned int) *(unsigned short*) ((char*) pMem + uOffset));
                            break;
                        case 4:
                            printf("%08X", (unsigned int) *(unsigned int*) ((char*) pMem + uOffset));
                            break;
                        case 8:
                            printf("%016llX", (unsigned long long) *(unsigned long long*) ((char*) pMem + uOffset));
                            break;
                    }
                }
                else
                {
                    switch (uFormat)
                    {
                        case 1:
                            printf("  ");
                            break;
                        case 2:
                            printf("    ");
                            break;
                        case 4:
                            printf("        ");
                            break;
                    }
                }

                if (((uColumn + 1) % 2) == 0) printf(" ");
                if (((uColumn + 1) % 4) == 0) printf(" ");
                if (((uColumn + 1) % 8) == 0) printf(" ");

                uOffset += uFormat;
            }
            printf("*");
            for (; uLineOffset < uOffset; uLineOffset++)
            {
                if (uLineOffset < nBytes)
                {
                    int uSymbol = *(unsigned char*) ((char*) pMem + uLineOffset);
                    if (!isprint(uSymbol)) uSymbol = '.';
                    printf("%c", uSymbol);
                }
            }
            printf("*\n");
        }
        printf("\n");
    }
}

}

#define dtext(a)  if  ( verbose & 0x0001) std::cout<<__FILE__ << ":" << __LINE__ <<": "<< a << ": info: "

#define REPORT_ERROR(s) COSMOS_THROW(Cosmos::RuntimeError, std::string(__FUNCTION__) + "() \"" + _hostPort + "\": " + (s) + ".", "" )

///////////////////////////////////////////////////////////////////////////////
//
TCP_SOCKET::TCP_SOCKET():
    std::iostream(&_tcpBuffer), 
    _sockFd(-1), _clientPort(-1), _tcpBuffer(*this)
{
    bzero(_clientIP, sizeof(_clientIP));
}

TCP_SOCKET::~TCP_SOCKET()
{
    // Flush the buffer to make sure everything has been
    // written to the socket before we go away.
    if (_sockFd >= 0) {
        _tcpBuffer.pubsync();
        ::close(_sockFd);
    }
}

///////////////////////////////////////////////////////////////////////////////
//
namespace {
    Cosmos::CpuTickTime tag0(0), tag1(0), tag2(0), tag3(0);

    // nonblocking connect: returns -1 on a system call error, 0 on success
    int nonBlockConnect(int fd, struct sockaddr *address, socklen_t len, double  timeout) {
        if (verbose) tag1 = tag2 = tag3 = 0;
        tag0.tag();
        int flags = 0; //set socket nonblocking flag
        if ((flags = fcntl(fd, F_GETFL, 0)) < 0) return -1;
        if (fcntl(fd, F_SETFL, flags | O_NONBLOCK) < 0) return -1;

        //initiate non-blocking connect
        int retVal = ::connect(fd, address, len);
        if ((retVal < 0) && (errno != EINPROGRESS))
            return -1;
        // return == 0, connect succeeded right away
        if (retVal != 0) { // non-zero, We are non-blocking so need to wait for connection to complete without error.
            struct timeval ts;
            ts.tv_sec = (int) timeout;
            ts.tv_usec = (timeout - ts.tv_sec) * 1000000;

            fd_set rset;
            fd_set wset;
            FD_ZERO(&rset);
            FD_SET(fd, &rset);
            wset = rset;
            retVal = select(fd + 1, &rset, &wset, NULL, &ts); //we are waiting for connect to complete now
            if (verbose) tag1.tag();
            if (retVal < 0)
                return -1;
            if (retVal == 0) { //we had a timeout
                errno = ETIMEDOUT;
                return -1;
            }

            int error(0);
            if (FD_ISSET(fd, &rset) || FD_ISSET(fd, &wset)) { //we had a positive return so a descriptor is ready
                socklen_t len = sizeof(error);
                if (getsockopt(fd, SOL_SOCKET, SO_ERROR, &error, &len) < 0) return -1;
            }
            else return -1;
            if (verbose) tag2.tag();

            if (error) { //check if we had a socket error
                errno = error;
                return -1;
            }
        }
        //put socket back in original blocking mode
        if (fcntl(fd, F_SETFL, flags) < 0) return -1;
        if (verbose) tag3.tag();
        return 0;
    }
}

void TCP_SOCKET::open(const std::string& host, int port)
{

    _hostPort = host + ":" + std::to_string(port);

    struct hostent *hostentry = gethostbyname(host.c_str());
    if (hostentry) {
        int fd(socket(AF_INET, SOCK_STREAM, 0));
        if (fd != -1) {
            struct sockaddr_in address;

            address.sin_family = AF_INET;
            address.sin_port = htons(port);
            address.sin_addr = *((struct in_addr *) hostentry->h_addr);
            //address.sin_addr.s_addr = inet_addr(domain.c_str());
            bzero(&(address.sin_zero), 8);
            
            if (nonBlockConnect(fd, (struct sockaddr *) &address, sizeof(struct sockaddr), 1.0) == -1) {
                close(fd);
                REPORT_ERROR(strerror(errno));
            }

            int yes = 1;
            setsockopt(fd, IPPROTO_TCP, TCP_NODELAY, (char *) &yes, sizeof(int));

            // Get my ip address and port
            bzero(&address, sizeof(address));
            socklen_t len = sizeof(address);
            getsockname(fd, (struct sockaddr *) &address, &len);

            inet_ntop(AF_INET, &address.sin_addr, _clientIP, sizeof(_clientIP));
            _clientPort = ntohs(address.sin_port);
            
            // Done with connection. Save as our socketNum
            _sockFd = fd; 
        }
        else REPORT_ERROR(strerror(errno));
    }
    else REPORT_ERROR(hstrerror(h_errno));
}

///////////////////////////////////////////////////////////////////////////////
//
const std::string &TCP_SOCKET::gets(double timeout, bool oneLineOnly)
{

    _lastGetS = ""; // Clear last getS without memory compaction.

    Cosmos::MicroSecDelay tOutDly(timeout * 1e6); // First capture timeout at start of method.
    struct timeval ts;
    fd_set rset;
    FD_ZERO(&rset);
    int trys(1);
    char c(0);
    while (true) {
        int dataAvail(_tcpBuffer.in_avail()); // Do fast check for data.
        if (dataAvail <= 0) {  // Do select / timeout check.
            if (tOutDly.extract(&ts) && (--trys<0))
                break; // Allow 1 more check after timeout time expires.

            FD_SET(_sockFd, &rset);
            dataAvail = select(_sockFd+1, &rset, NULL, NULL, &ts);
            if ((dataAvail < 0) && (errno != EINTR)) {
                REPORT_ERROR(strerror(errno));
                break;
            }
        }
        if (dataAvail > 0) { // Socket has data.
            while (((c = get()) != traits::eof()) && ((c != '\n') || !oneLineOnly))
                _lastGetS.push_back(c); // extract all characters currently available without waiting.
            
            if (oneLineOnly && (c == '\n'))
                break;
        }
    }
    if (oneLineOnly && (c != '\n')) 
        REPORT_ERROR("timed out");


    dtext("Read")<<_clientIP<<":"<<_clientPort<<" <= "<< _hostPort << " : " <<std::endl;
    dump(_lastGetS.c_str(), std::min((int)_lastGetS.size(),256), 1, 0);

    //std::cout<<" TCPsockRead:"<<_lastGetS<<std::endl;
    return _lastGetS;
}

const std::string &TCP_SOCKET::gets_multiple(double timeout)
{
    return gets(timeout, false);
}

int TCP_SOCKET::read(void* buffer, int numBytes, double timeout, bool supressToutExc)
{

    _lastGetS = ""; // Clear last getS without memory compaction.
    if (numBytes <= 0) return 0;

    Cosmos::MicroSecDelay tOutDly(timeout * 1e6); // First capture timeout at start of method.
    char *bptr((char*)buffer);
    int rsize(numBytes);
    struct timeval ts;
    fd_set rset;
    FD_ZERO(&rset);
    int trys(1);
    while (true) {
        int dataAvail(_tcpBuffer.in_avail()); // Do fast check for data.
        if (dataAvail <= 0) {  // Do select / timeout check.
            if (tOutDly.extract(&ts) && (--trys<0))
                break; // Allow 1 more check after timeout time expires.

            FD_SET(_sockFd, &rset);
            dataAvail = select(_sockFd+1, &rset, NULL, NULL, &ts);
            if ((dataAvail < 0) && (errno != EINTR)) {
                REPORT_ERROR(strerror(errno));
                break;
            }
        }
        if (dataAvail > 0) { // Socket has data.
            int len(_readData(bptr,rsize));
            if (len > 0) {
                rsize -= len;
                bptr  += len;
                if (rsize <= 0)
                    break; // Done with all data.
            }
        }
    }
    if ((rsize > 0) && !supressToutExc)
        REPORT_ERROR("timed out");
    numBytes -= rsize;


    dtext("Read")<<_clientIP<<":"<<_clientPort<<" <= "<< _hostPort << " : " << "numBytes = " << numBytes <<std::endl;
    dump(buffer, std::min(numBytes,256),1, 0);

    return numBytes;
}

bool TCP_SOCKET::ignore(int numBytes, double timeout, bool supressToutExc)
{

    if (numBytes <= 0) return true;
    
    Cosmos::MicroSecDelay tOutDly(timeout * 1e6); // First capture timeout at start of method.
    struct timeval ts;
    fd_set rset;
    FD_ZERO(&rset);
    int trys(1);
    int rsize(numBytes);
    while (true > 0) {
        int dataAvail(_tcpBuffer.in_avail()); // Do fast check for data.
        if (dataAvail <= 0) {  // Do select / timeout check.
            if (tOutDly.extract(&ts) && (--trys<0))
                break; // Allow 1 more check after timeout time expires.

            FD_SET(_sockFd, &rset);
            dataAvail = select(_sockFd+1, &rset, NULL, NULL, &ts);
            if ((dataAvail < 0) && (errno != EINTR)) {
                REPORT_ERROR(strerror(errno));
                break;
            }
        }
        if (dataAvail > 0) // extract all characters currently available without waiting.
            for(char c; (rsize > 0) && ((c = get()) != traits::eof()); --rsize);

        if (rsize <= 0) return true; // All data dumped;
    }
    if (!supressToutExc)
        REPORT_ERROR("timed out");
    
    return false; // Done
}

///////////////////////////////////////////////////////////////////////////////
bool TCP_SOCKET::_sendData(const char *ptr, int len)
{
    /*if (len > 0) {
     std::cout<<" TCPsockSend:";
     std::cout.write(ptr,len);
     std::cout.flush();
     }*/

    if (len != 4096 and len != 0)
    {
        dtext("Write") << _clientIP << ":" << _clientPort << " => " << _hostPort << " : " << "numBytes = " << len << std::endl;
        dump(ptr, std::min(len, 256), 1, 0);
    }

    while (len > 0) { // Assure full buffer is written, accounting for interupt break points.
        int sent(::write(_sockFd, ptr, len));
        if ((sent == -1) && (errno != EINTR)) {
            REPORT_ERROR(strerror(errno)); // Socket is dead
            return false;
        }
        len -= sent;
        ptr += sent;
    }
    return true;
}

int TCP_SOCKET::_readData(char *buf, int reqSize)
{
    int numRd(::recv(_sockFd, buf, reqSize, 0));
    if ((numRd == -1) && (errno != EINTR))
        REPORT_ERROR(strerror(errno)); // Socket is dead
    return numRd;
}

///////////////////////////////////////////////////////////////////////////////
//
TCP_SOCKET::Buffer::Buffer(TCP_SOCKET &p): 
    std::streambuf(), _parent(p)
{
    // Its ok to set the socket handle to invalid. It should be overwritten
    // by a real handle value using the Attach() method, but even if it isn't
    // the INVALID_SOCKET will work "correctly". Any calls to read()/write()
    // using -1 will fail as expected and the relevant calling method will
    // return EOF.

    // Tell our parent (the std::streambuf) about our "get" and "put"
    // buffers. The get buffer extends from the start of the get_buffer
    // to its end (which is pointed to by &_buffer[BUFFER_SIZE]). The
    // current location pointer within the get buffer is also set to
    // the end of the buffer to signify that the buffer is empty.
    // The put buffer is similar, but for some reason the interface
    // does not need to be told the current location within the buffer,
    // it always assumes that it is at the start of the buffer.
    
    setg(_getBuffer, &_getBuffer[BUFFER_SIZE], &_getBuffer[BUFFER_SIZE]);
    setp(_putBuffer, &_putBuffer[BUFFER_SIZE]);
}

TCP_SOCKET::Buffer::~Buffer()
{
}

//-----------------------------------------------------------------------------
// Output write interface: putBuffer is full, write it all to the socket.
int TCP_SOCKET::Buffer::overflow(int c)
{
    if (!_parent._sendData(_putBuffer, BUFFER_SIZE))
        return traits::eof();

    if (c != traits::eof()) {
        // Reset the buffer and insert the character at the start
        // (hence call setp with &put_buffer[1] not &put_buffer[0].

        _putBuffer[0] = c;
        setp(&_putBuffer[1], &_putBuffer[BUFFER_SIZE]);
    }
    return c;
}

// Output flush interface: user called flush or put std::endl in iostream.
int TCP_SOCKET::Buffer::sync()
{
    if (!_parent._sendData(_putBuffer, (pptr() - _putBuffer)))
        return traits::eof();

    // Reset the buffer back to the start.
    setp(_putBuffer, &_putBuffer[BUFFER_SIZE]);
    return 0;
}

//-----------------------------------------------------------------------------
// Input read interface: Reads the available characters. 
int TCP_SOCKET::Buffer::underflow()
{
    int len(_parent._readData(_getBuffer, BUFFER_SIZE));
    if (len <= 0) 
        return traits::eof();

    // Let our parent know how much we read.
    setg(_getBuffer, _getBuffer, &_getBuffer[len]);
    
    // Return the first character read but don't increment the "get" buffer
    // because this routine isn't supposed to consume the character. Its
    // supposed to just leave it in the buffer so it can be read again.
    // This will happen if the user called the IOStreams peek() method.
    
    return (*_getBuffer & 0xff);
}

// Number of bytes available in _getBuffer;
//  Used instead of base-class in_avail since baseclass may call showmanyc.
int TCP_SOCKET::Buffer::inbufAvail() const
{
    return egptr() - gptr();
}

// Determine data available to read without blocking.
std::streamsize TCP_SOCKET::Buffer::showmanyc()
{
    int i = 0;
    ::ioctl(_parent._sockFd, FIONREAD, &i);
    return i;
}

//-----------------------------------------------------------------------------
