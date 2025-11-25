#pragma once

#include "UipcIpAddress.h"
#include <memory>
#include <mutex>

namespace LTXC { namespace Uipc {
    class RawSocket
    {
    public:
        RawSocket();
#ifdef __linux__
        RawSocket(int sock);
        operator int() const;
        RawSocket(const RawSocket& Other)
            : sock(static_cast<int>(Other))
            , sockMtx()
        {
        }
        RawSocket& operator=(const RawSocket& Other)
        {
            sock = Other;
            return *this;
        }


#else
        RawSocket(uint64_t sock);
                 operator uint64_t() const;
#endif

        void     read(uint8_t* address, size_t length);
        void     write(const void* address, size_t length);
        void     shutdown();
        void     close();
        bool     isValid() const;
        void     enableKeepAlive();
        uint16_t getPort() const;

        static void initialize();

    private:
#ifdef __linux__
        int                sock;
        mutable std::mutex sockMtx;
#else
        uint64_t sock;
#endif
    };

    // Function to create a raw Linux socket to a server.

    RawSocket makeSocketToServer(const IpAddress& ipAddress);
    RawSocket makeServerSocket();

    // Useful support function

    std::string getHostname();
}}
