#include "UipcCommsManager.h"
//#include "UipcIpAddress.h"
#include <unordered_map>

using namespace std;
using namespace LTXC::Uipc;


//-----------------------------------------------------------------------------
//
// We need a hash function to index by IP addresses
//
//-----------------------------------------------------------------------------

#if GCC_VERSION > 40600 || defined(__clang__)
#define NOEXCEPT() noexcept
#else
#define NOEXCEPT()
#endif


namespace std {
    template <>
    struct hash<IpAddress>
    {
        size_t operator()(const IpAddress& ip) const NOEXCEPT()
        {
            size_t h1 = hash<string> {}(ip.host);
            size_t h2 = hash<unsigned short> {}(ip.port);

            return h1 ^ (h2 << 1);
        }
    };
}


std::shared_ptr<CommsManager> CommsManager::getManager(const IpAddress& ipAddress)
{
    static mutex* mtx      = new mutex;
    static auto*  managers = new unordered_map<IpAddress, weak_ptr<CommsManager>>;

    shared_ptr<CommsManager> ptr;

    // Make sure we have an address to connect to. The address will be empty
    // for example if the containing object was created on the server side.

    if (ipAddress.host.empty() || (ipAddress.port == 0))
        return ptr;

    // Find an existing manager.

    lock_guard<mutex> lock(*mtx);

    ptr = (*managers)[ipAddress].lock();
    if (ptr)
        return ptr;

    // If one doesn't exist, then make a new one.

    ptr                    = make_shared<CommsManager>(ipAddress);
    (*managers)[ipAddress] = ptr;

    return ptr;
}


CommsManager::CommsManager(const IpAddress& ipAddress)
    : ipAddress(ipAddress)
{
}


CommsManager::~CommsManager()
{
}


shared_ptr<Comms> CommsManager::getComms()
{
    // Find an existing Comms object

    lock_guard<mutex> lock(mtx);

    shared_ptr<Comms> ptr = comms[this_thread::get_id()];
    if (ptr)
        return ptr;

    // If one doesn't exist, then make a new one

    ptr                          = make_shared<Comms>(ipAddress);
    comms[this_thread::get_id()] = ptr;

    return ptr;
}
