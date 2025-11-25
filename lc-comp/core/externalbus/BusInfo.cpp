/*************************************************************************\
* (c) Copyright 2019 Ltx-Credence Inc, unpublished work.                  *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "BusInfo.h"

namespace LTXC {
    namespace ExtItf {
        bool operator==(const BusInfo &leftBusInfo, const BusInfo &rightBusInfo) {
            return (leftBusInfo.interfaces.compare(rightBusInfo.interfaces) == 0) && (leftBusInfo.busId == rightBusInfo.busId);
        }
    }
}

std::size_t std::hash<LTXC::ExtItf::BusInfo>::operator()(LTXC::ExtItf::BusInfo const &busInfo) const{
    std::size_t hashInterfaces(std::hash<std::string>{}(busInfo.getInterfaces()));
    std::size_t hashBusId(std::hash<int>{}(busInfo.getBusId()));
    return hashInterfaces ^ hashBusId;
}
