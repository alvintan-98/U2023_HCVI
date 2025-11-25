#include "UipcBufferedSocket.h"
#include "UipcException.h"
#include <signal.h>
#include <string.h>
#include <sstream>
#include <algorithm>
#ifdef __linux__
#include <sys/ioctl.h>
#include <netdb.h>
#else
#define NOMINMAX
#include <WinSock2.h>
#include <Ws2tcpip.h>
#endif

using namespace std;
using namespace LTXC::Uipc;


static inline uint32_t xorshift32(uint32_t& x)
{
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;

    return x;
}


BufferedSocket::BufferedSocket()
{
}


BufferedSocket::BufferedSocket(const BufferedSocket& rhs)
    : readBuffer()
    , readHead(readBuffer)
    , readTail(readBuffer)
    , readBufferSize(0)
    , writeBuffer()
    , writeLen(0)
    , writeBufferSize(0)
    , sock(rhs.sock)
{
}


BufferedSocket::BufferedSocket(const IpAddress& ipAddress)
    : readBuffer()
    , readHead(readBuffer)
    , readTail(readBuffer)
    , readBufferSize(0)
    , writeBuffer()
    , writeLen(0)
    , writeBufferSize(0)
{
    RawSocket::initialize();

#ifdef __linux__
    // We don't want sigpipes to occur. Let the read/write calls return errors.

    signal(SIGPIPE, SIG_IGN);
#endif

    // Create the linux socket to the server.

    sock = makeSocketToServer(ipAddress);

    // Set to linger for 60 seconds. Not sure if we need this or not.

    struct linger linger = {1, 60};
    if (setsockopt(sock, SOL_SOCKET, SO_LINGER, (char*)&linger, sizeof(linger)) < 0)
    {
        sock.close();
        throw CommsException("Cannot linger on the socket");
    }
}


BufferedSocket::BufferedSocket(RawSocket sock)
    : readBuffer()
    , readHead(readBuffer)
    , readTail(readBuffer)
    , readBufferSize(0)
    , writeBuffer()
    , writeLen(0)
    , writeBufferSize(0)
    , sock(sock)
{
    RawSocket::initialize();

#ifdef __linux__
    // We don't want sigpipes to occur. Let the read/write calls return errors.

    signal(SIGPIPE, SIG_IGN);
#endif
}


BufferedSocket::~BufferedSocket()
{
    sock.close();
}


void BufferedSocket::shutdown()
{
    sock.shutdown();
}


bool BufferedSocket::isValid() const
{
    return sock.isValid();
}


string BufferedSocket::getHostName()
{
    char      host[NI_MAXHOST];
    sockaddr  socketAddress;
    socklen_t len = sizeof(socketAddress);

    if ((getsockname(sock, &socketAddress, &len) != 0)
        || (getnameinfo(&socketAddress, len, host, NI_MAXHOST, 0, 0, NI_NUMERICHOST) != 0))
        throw CommsException("unknown host");

    return host;
}


//-----------------------------------------------------------------------------
//
// This method has nothing to do with buffer sizes. It is used to set the
// encryption keys but we want to obfuscate the name of the function so its
// not obvious if anybody is looking at the compiled code.
//
// If the encryption key (size) is zero, then encryption is not used.
//
//-----------------------------------------------------------------------------

void BufferedSocket::setBufferSize(int size)
{
    readBufferSize  = size;
    writeBufferSize = size;
}


//-----------------------------------------------------------------------------
//
// Read 'length' amount of data from the socket into address 'address'.
// The read is buffered to improve performance.
//
//-----------------------------------------------------------------------------

void BufferedSocket::read(void* address, size_t length)
{
    uint8_t* dest = reinterpret_cast<uint8_t*>(address);

    // Use any previously pushed back data first

    while (!pushedBack.empty() && (length > 0))
    {
        *(dest++) = pushedBack.front();
        pushedBack.pop();

        --length;
    }

    // Next, if there is anything in the buffer use that
    // before reading the socket for more data.

    if ((length > 0) && (readHead > readTail))
    {
        // How much is in the buffer?

        size_t buffered = readHead - readTail;

        // Limit to how much we need.

        if (length < buffered)
            buffered = length;

        // Copy the data.

        memcpy(dest, readTail, buffered);

        // Decrypt

        if (readBufferSize)
        {
            for (size_t i = 0; i < buffered; ++i)
                dest[i] = dest[i] ^ uint8_t(xorshift32(readBufferSize) & 0xFF);
        }

        // Adjust the buffer pointers to account for what we read.

        length -= buffered;
        dest += buffered;
        readTail += buffered;

        // Reset the pointers if the buffer is now empty.

        if (readTail == readHead)
        {
            readHead = readBuffer;
            readTail = readBuffer;
        }
    }

    // Did we get enough data from the buffer?

    if (length == 0)
        return;

    // If we still need more data, then read it directly from the socket.

    sock.read(dest, length);

    if (readBufferSize)
    {
        for (size_t i = 0; i < length; ++i)
            dest[i] = dest[i] ^ uint8_t(xorshift32(readBufferSize) & 0xFF);
    }

    // If there is any more data still available on the socket,
    // then we might as well read it into the buffer now.

#ifdef __linux__
    int available;
    if (ioctl(sock, FIONREAD, &available) == -1)
        available = 0;
#else
    unsigned long available;
    if (ioctlsocket(sock, FIONREAD, &available) != 0)
        available = 0;
#endif

    if (available > 0)
    {
        // Read as much as we can, but not too much!

        if (available > Capacity)
            available = Capacity;

        sock.read(readBuffer, available);

        // And initialize the pointers because now something is in the buffer.

        readHead = &readBuffer[available];
        readTail = readBuffer;
    }
}


//-----------------------------------------------------------------------------
//
// Return a character back to the buffer.
//
//-----------------------------------------------------------------------------

void BufferedSocket::pushback(uint8_t val)
{
    pushedBack.push(val);
}


//-----------------------------------------------------------------------------
//
// Write 'length' amount of data from address 'source' to the socket.
// The write is buffered to improve performance.
//
//-----------------------------------------------------------------------------

void BufferedSocket::write(const void* address, size_t length)
{
    const uint8_t* source = reinterpret_cast<const uint8_t*>(address);

    // If the buffer is going to overflow, then flush it first

    if (writeLen + length > static_cast<size_t>(Capacity))
        flush();

    // Are we encrypting the traffic?

    if (writeBufferSize == 0)
    {
        // If the write fits in the buffer then store it, otherwise
        // buffering will slow us down so just write it out directly.

        if (length <= static_cast<size_t>(Capacity))
        {
            memcpy(&writeBuffer[writeLen], source, length);
            writeLen += length;
        }
        else
        {
            // If we get here then length > Capacity. We will already
            // have flushed the buffer on entry to this method. So we
            // can just continue on with a direct write.

            const uint8_t* ptr = reinterpret_cast<const uint8_t*>(source);
            sock.write(ptr, length);
        }
    }
    else
    {
        // Encrypted traffic is slow, so don't use it for large transfers!

        while (length > 0)
        {
            if (writeLen == static_cast<size_t>(Capacity))
                flush();

            writeBuffer[writeLen] = *source ^ uint8_t(xorshift32(writeBufferSize) & 0xFF);

            ++writeLen;
            ++source;
            --length;
        }
    }
}


//-----------------------------------------------------------------------------
//
// Flush the contents of the write buffer to the socket.
//
//-----------------------------------------------------------------------------

void BufferedSocket::flush()
{
    sock.write(writeBuffer, writeLen);
    writeLen = 0;
}
