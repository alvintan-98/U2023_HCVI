/*************************************************************************\
* (c) Copyright 2018 Ltx-Credence Inc, unpublished work.                  *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "ExternalInstrument.h"
#include "BusAccess.h"
#include "BusInstanceController.h"
#include "DataAccess.h"
#include "InstrumentIdQuery.h"

using namespace LTXC::ExtItf;
/** @cond */
namespace {
    const std::string NullInstrumentName = "nullInstr";
    const std::string NullInstanceName = "nullInstance";
    const std::string NoResponse = "NoResponse";
    class NullExternalInstrument : public ExternalInstrument {
    public:
        NullExternalInstrument(const std::string &name = NullInstrumentName) : ExternalInstrument(InstrumentIdQuery::getNullIdQuery()
                                                                 , name
                                                                 , NullInstanceName
                                                                 , -1
                                                                 , BusInstanceController::getNullBusInstance()
                                                                 , DataAccess::getNullDataAccess()
                                                                 , BusAccess::getNullBusAccess()
                                                                 , NoResponse) {};
        const InstrumentIdQuery& getInstrumentIdQuery() { return getId(); }
    };

    NullExternalInstrument nullExtInstr;
}
/** @endcond */
ExternalInstrument::ExternalInstrument( const InstrumentIdQuery &instrId
                              , const std::string &instrumentName
                              , const std::string &instanceName
                              , int instanceNum
                              , const BusInstanceController &busInstance
                              , DataAccess &dataAccess
                              , BusAccess &busAccess
                              , const std::string &response)
                              : _id(instrId)
                              , _name(instrumentName)
                              , _instanceName(instanceName)
                              , _instanceNum(instanceNum)
                              , _busInstance(busInstance)
                              , _dataAccess(dataAccess)
                              , _busAccess(busAccess)
                              , _response(response)
                              {}

ExternalInstrument::~ExternalInstrument() {
}

ExternalInstrument &ExternalInstrument::getNullExtInstr() {
    return nullExtInstr;
}
