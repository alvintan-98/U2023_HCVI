#pragma once

#include "UipcIpAddress.h"

namespace LTXC { namespace Uipc {
    // An ObjectReference is a network-wide unique identifier for a
    // specific object served by a specific server. The IP address, port
    // and objectId fields are required to communicate with the object.

    struct ObjectReference
    {
    public:
        ObjectReference();

        bool operator==(const ObjectReference& rhs) const;
        bool operator!=(const ObjectReference& rhs) const;
        bool operator<(const ObjectReference& rhs) const;

        // The IP address is address of the server that is serving the
        // object. The address is empty if the object resides in the same
        // server process because the server may not have a unique IP
        // address and different clients may connect on different IP
        // addresses. Therefore the IP address is only resolved just as the
        // object is sent to the client in the writeObject() method. If we
        // are a client (or a server but the object resides in another
        // server) then ipAddr will contain the valid IP address of the
        // object's server.

        IpAddress ipAddress;
        int32_t   pid;
        uint32_t  classId;
        uint32_t  objectId;
    };
}}
