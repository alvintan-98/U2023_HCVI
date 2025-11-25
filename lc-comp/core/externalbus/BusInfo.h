#pragma once
/*************************************************************************\
* (c) Copyright 2018 Ltx-Credence Inc, unpublished work.                  *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/** @file
    @brief BusInfo
    @ingroup ExternalBus */

#include <string>

namespace LTXC {
    namespace ExtItf {
        /** A BusInfo has an interface type and the bus ID if applicable for that type
            interfaces could be "GPIB" and busID would be the GPIB address (like 5).
            interfaces could also be "Serial" and then busID could represent the device number (like 0 or 1).
         */
        struct BusInfo {
        private:
            /** The type of interface supported by this device.
                Examples would be "GPIB" or "USBGPIB".
            */ 
            std::string interfaces;
            /** The type specific address.
                This is only meaningful along with the interface type.
                Examples would be a GPIB address or a serial file descriptor.
            */
            int busId;
        public:
            /** Creates a BusInfo for an instrument that supports expectedInterfaces
                and with the type-specific busId
                (could be a GPIB address or TCP/IP port for example).
            */
            BusInfo(const std::string expectedInterfaces = "", const int busId = -1)
                    : interfaces(expectedInterfaces)
                    , busId(busId)
                    {}
            /** Returns a reference to the type of interface this instrument works with.
            */
            const std::string &getInterfaces() const { return interfaces; }
            /** Returns the ID (could be GPIB address or /dev entry number depending on device).
            */
            const int getBusId() const { return busId; }
            friend bool operator==(const BusInfo &leftBusInfo, const BusInfo &rightBusInfo);
        };
    }
}

namespace std {
    template<>
    struct hash<LTXC::ExtItf::BusInfo> {
        std::size_t operator()(LTXC::ExtItf::BusInfo const &busInfo) const;
    };
}
