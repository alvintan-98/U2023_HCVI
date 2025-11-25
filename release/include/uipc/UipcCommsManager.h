#pragma once

#include "UipcComms.h"
#include "UipcObject.h"
#include <mutex>
#include <thread>

#ifndef GCC_VERSION
#define GCC_VERSION (__GNUC__ * 10000       \
                     + __GNUC_MINOR__ * 100 \
                     + __GNUC_PATCHLEVEL__)
#endif

// GCC 4.4 does not define std::hash<std::thread::id>, so use std::map instead:
#if GCC_VERSION > 40600 || defined(__clang__)
#include <unordered_map>
#else
#include <map>
#endif

namespace LTXC { namespace Uipc {
    class CommsManager
    {
    public:
        static std::shared_ptr<CommsManager> getManager(const IpAddress& ipAddress);

        CommsManager(const IpAddress& ipAddress);
        ~CommsManager();

        std::shared_ptr<Comms> getComms();

    private:
#if GCC_VERSION > 40600 || defined(__clang__)
        typedef std::unordered_map<std::thread::id, std::shared_ptr<Comms>> comms_map_type;
#else
        typedef std::map<std::thread::id, std::shared_ptr<Comms>> comms_map_type;
#endif

        IpAddress      ipAddress;
        std::mutex     mtx;
        comms_map_type comms;
    };
}}
