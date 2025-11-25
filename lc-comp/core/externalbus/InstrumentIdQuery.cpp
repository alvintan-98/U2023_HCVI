/*************************************************************************\
* (c) Copyright 2018 Ltx-Credence Inc, unpublished work.                  *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "InstrumentIdQuery.h"

using namespace LTXC::ExtItf;
/** @cond */
namespace {
    const std::string nullName("NoName");
    const std::string nullResponse("");
    InstrumentIdQuery nullInstrIdQ(nullResponse, nullName);

}
/** @endcond */
namespace LTXC {
    namespace ExtItf {
        bool operator==(const InstrumentIdQuery &leftIdQ, const InstrumentIdQuery &rightIdQ) {
            return (leftIdQ.query.compare(rightIdQ.query) == 0) && (leftIdQ.expectedResponse.compare(rightIdQ.expectedResponse) == 0);
        }
    }
}

InstrumentIdQuery &InstrumentIdQuery::getNullIdQuery() {
    return nullInstrIdQ;
}

std::size_t std::hash<LTXC::ExtItf::InstrumentIdQuery>::operator()(const LTXC::ExtItf::InstrumentIdQuery &idQ) const {
    std::size_t queryHash(std::hash<std::string>{}(idQ.getQuery()));
    std::size_t responseHash(std::hash<std::string>{}(idQ.getExpectedResponse()));
    return queryHash ^ responseHash;
}
