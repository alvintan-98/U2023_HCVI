#pragma once

#include "UipcObjectReference.h"
#include <stdint.h>
#include <memory>

namespace LTXC { namespace Uipc {
    // This is the base class for all client and server objects.
    // Basically its just a smart pointer which contains the
    // object reference of the server-side object.

    class Object
    {
        // Only the Comms and LocalServer classes
        // can fill in the object reference.

        friend class Comms;
        friend class LocalServer;

    public:
        Object();
        Object(const Object& obj);
        Object& operator=(const Object& obj);
        virtual ~Object();

        bool operator==(const Object& rhs) const;
        bool operator!=(const Object& rhs) const;
        bool operator<(const Object& rhs) const;
             operator bool() const;

        uint32_t uipcGetObjectId() const;
        uint32_t uipcGetClassId() const;

    protected:
        // If we are in the client, then this is the pointer to the
        // underlying object reference. On the client side there may be
        // multiple objects which share the same object reference. On the
        // server side however, there is only one servant serving the
        // object reference.

        std::shared_ptr<ObjectReference> oref;

        // The crc of "uipcGetInterfaceMethods" string

        static const uint32_t crcUipcGetInterfaceMethods = 0xb3073193U; //??
    };
}}
