/*************************************************************************\
* (c) Copyright 2018 Ltx-Credence Inc, unpublished work.                  *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/* abstract base class for AN INSTANCE of all bus controller types. */
#include "BusInstanceController.h"
#include "BusTypeController.h"
#include "ExternalInstrument.h"

using namespace LTXC::ExtItf;
/** @cond */
namespace {
    class NullBusInstanceController : public BusInstanceController {
    public:
        NullBusInstanceController() : BusInstanceController(BusTypeController::nullBusType(), "", "") {}
        ExternalInstrument &findInstr(const BusInfo &, const InstrumentIdQuery &) {
            return ExternalInstrument::getNullExtInstr();
        }
    };

    NullBusInstanceController nullBusInstance;
}
/** @endcond */
BusInstanceController::BusInstanceController( BusTypeController &busType, const std::string instanceName, const std::string devName)
                                 : _busTypeController(busType)
                                 , _instanceName(instanceName)
                                 , _devNameCopy(devName)
                                 , _lastWrittenConfig()
                                 , _debug(false)
                                 , _inUse(false)
                                 {}



BusInstanceController &BusInstanceController::getNullBusInstance() {
    return nullBusInstance;
}



void BusInstanceController::setConfigList(const BusConfigList &newConf) {
    _lastWrittenConfig = newConf;
    _lastWrittenConfig.sort(configItemCmp);
}
