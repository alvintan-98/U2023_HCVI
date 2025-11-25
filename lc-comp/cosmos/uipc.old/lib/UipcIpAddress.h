#pragma once

#include <string>
#include <tuple>

//-----------------------------------------------------------------------------
//
// A useful utility data structure to describe an Internet-Protocal address
//
//-----------------------------------------------------------------------------

namespace LTXC { namespace Uipc {
    struct IpAddress
    {
        std::string host; // String to support both IPv4 and IPv6
        uint16_t    port;

        IpAddress();
        IpAddress(const std::string& host, uint16_t port);
        IpAddress(const std::string& address);

        bool operator==(const IpAddress& rhs) const;
        bool operator<(const IpAddress& rhs) const;
    };
}}
