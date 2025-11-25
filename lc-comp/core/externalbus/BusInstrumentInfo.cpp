/*************************************************************************\
* (c) Copyright 2019 Ltx-Credence Inc, unpublished work.                  *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "BusInstrumentInfo.h"
#include "BusInfo.h"
#include "InstrumentIdQuery.h"

namespace LTXC {
    namespace ExtItf {
        bool operator==(const BusInstrumentInfo &leftBi, const BusInstrumentInfo &rightBi) {
            return (leftBi._busInfo == rightBi._busInfo) && (leftBi._idQ == rightBi._idQ);
        }
    }
}

LTXC::ExtItf::BusInstrumentInfo::BusInstrumentInfo(const BusInfo &bi, const InstrumentIdQuery &idQ) : _busInfo(bi)
                                                                                                    , _idQ(idQ)
                                                                                                    {};

const LTXC::ExtItf::BusInfo &LTXC::ExtItf::BusInstrumentInfo::getBusInfo() const {
    return _busInfo;
}

const LTXC::ExtItf::InstrumentIdQuery &LTXC::ExtItf::BusInstrumentInfo::getInstrIdq() const {
    return _idQ;
}

std::size_t std::hash<const LTXC::ExtItf::BusInstrumentInfo>::operator()(const LTXC::ExtItf::BusInstrumentInfo &busInstrInfo) const {
    std::size_t biHash(std::hash<LTXC::ExtItf::BusInfo>{}(busInstrInfo.getBusInfo()));
    std::size_t idqHash(std::hash<LTXC::ExtItf::InstrumentIdQuery>{}(busInstrInfo.getInstrIdq()));
    return biHash ^ idqHash;
}
