#pragma once

#include "UipcRawSocket.h"
#include <mutex>
#include <queue>


namespace LTXC { namespace Uipc {
    class BufferedSocket
    {
    public:
        BufferedSocket();
        BufferedSocket(const IpAddress& ipAddress);
        BufferedSocket(RawSocket sock);

        BufferedSocket(const BufferedSocket& rhs);
        ~BufferedSocket();

        void read(void* address, size_t length);
        void pushback(uint8_t val);
        void write(const void* address, size_t length);
        void flush();

        bool        isValid() const;
        std::string getHostName();
        void        setBufferSize(int size);
        void        shutdown();

    private:
        // The buffer capacity matches the typical socket buffer size

        static const int Capacity = 16 * 1024;

        uint8_t  readBuffer[Capacity];
        uint8_t* readHead;
        uint8_t* readTail;
        uint32_t readBufferSize;

        uint8_t  writeBuffer[Capacity];
        size_t   writeLen; // The number of bytes already in the buffer
        uint32_t writeBufferSize;

        std::queue<uint8_t> pushedBack;
        RawSocket           sock;
    };
}}
