#pragma once
/*************************************************************************\
* (c) Copyright 2019 Ltx-Credence Inc, unpublished work.                  *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "BusInfo.h"
#include "InstrumentIdQuery.h"
#include <cstddef>
#include <functional>

namespace LTXC {
    namespace ExtItf {
        class BusInfo;
        class InstrumentIdQuery;

        class BusInstrumentInfo {
        private:
            const BusInfo _busInfo;
            const InstrumentIdQuery _idQ;
        public:
            BusInstrumentInfo(const BusInfo &bi, const InstrumentIdQuery &idQ);

            const BusInfo &getBusInfo() const;

            const InstrumentIdQuery &getInstrIdq() const;

            friend bool operator==(const BusInstrumentInfo &leftBi, const BusInstrumentInfo &rightBi);
        };
    }
}

namespace std {
    template<> struct hash<const LTXC::ExtItf::BusInstrumentInfo> {
        std::size_t operator()(LTXC::ExtItf::BusInstrumentInfo const &) const;
    };
}
