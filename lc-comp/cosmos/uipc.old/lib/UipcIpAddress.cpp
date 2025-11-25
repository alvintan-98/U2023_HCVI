#include "UipcIpAddress.h"
#include "UipcException.h"
#include "UipcSplit.h"

using namespace std;
using namespace LTXC::Uipc;


IpAddress::IpAddress()
    : port(0)
{
}


IpAddress::IpAddress(const string& host, uint16_t port)
    : host(host)
    , port(port)
{
}


//-----------------------------------------------------------------------------
//
// Extracts an IP address from a string in the form "host:port"
//
//-----------------------------------------------------------------------------

IpAddress::IpAddress(const string& address)
{
    // Either spaces or a colon works for the separator

    vector<string> parts = split(address, ": ");
    if (parts.size() != 2)
        throw CommsException(string("unrecognized address ") + address);

    host = parts[0];
    port = (uint16_t)atoi(parts[1].c_str());
}


bool IpAddress::operator==(const IpAddress& rhs) const
{
    return std::tie(host, port) == std::tie(rhs.host, rhs.port);
}


bool IpAddress::operator<(const IpAddress& rhs) const
{
    return std::tie(host, port) < std::tie(rhs.host, rhs.port);
}
