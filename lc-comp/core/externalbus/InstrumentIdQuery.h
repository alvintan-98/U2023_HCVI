#pragma once
/*************************************************************************\
* (c) Copyright 2018 Ltx-Credence Inc, unpublished work.                  *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/** @file
    @brief InstrumentIdQuery
    @ingroup ExternalBus */

#include <string>
namespace LTXC {
    namespace ExtItf {
        /** Container for an identification query string (typically *IDN?)
            and the expected response to it for a given piece of equipment
            (typically the model number of the device). */
        class InstrumentIdQuery {
        public:
            /** Creates an InstrumentIdQuery for an instrument that responds to idCommand with resp. */
            InstrumentIdQuery(const std::string &resp, const std::string &idCommand = "*IDN?")
                             : query(idCommand)
                             , expectedResponse(resp)
                             {}
            /** Returns a reference to the query to be sent to the external equipment. */
            const std::string &getQuery() const { return query; }
            /** Returns the response expected to the identification query
                for the desired external device. */
            const std::string &getExpectedResponse() const { return expectedResponse; }
            /** Empty InstrumentIdQuery for a null instrument. */
            static InstrumentIdQuery &getNullIdQuery();

            friend bool operator==(const InstrumentIdQuery &leftIdQ, const InstrumentIdQuery &rightIdQ);
        private:
            /** InstrumentIdQuery has no assignment operator. */
            InstrumentIdQuery& operator=(const InstrumentIdQuery &) = delete;
            /** Query to be sent to the piece of external equipment. */
            std::string query;
            /** Expected response to the query for the desired piece of equipment. */
            std::string expectedResponse;
        };
    }
}


namespace std {
    template<> struct hash<LTXC::ExtItf::InstrumentIdQuery> {
        std::size_t operator()(LTXC::ExtItf::InstrumentIdQuery const &) const;
    };
}
