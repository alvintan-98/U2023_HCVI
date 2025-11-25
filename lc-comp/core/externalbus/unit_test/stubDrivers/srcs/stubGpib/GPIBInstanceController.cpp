/*************************************************************************\
* (c) Copyright 2018 Ltx-Credence Inc, unpublished work.                  *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "GPIBInstanceController.h"
#include "core/externalbus/ExternalInstrument.h"
#include "GPIBBusTypeController.h"
#include "GPIBDataAccess.h"
#include "GPIBBusAccess.h"
#include "externalbus/InstrumentIdQuery.h"

#include <sstream>

using namespace LTXC;
using namespace LTXC::ExtItf;
GPIBInstanceController::GPIBInstanceController
                      ( GPIBBusTypeController &busType
                      , const std::string instanceName
                      , const std::string devName
                      , const int boardID)
                      : BusInstanceController(busType, instanceName, devName)
                      , _boardID(boardID)
                      , _inUse(false)
                      , _dataAccesses()
                      , _busAccesses()
                      , _instruments()
                      {}
ExternalInstrument &GPIBInstanceController::findInstr(const BusInfo &busInfo, const InstrumentIdQuery &extId) {
    Cosmos::Mutex::Lock lock(getMutex());
    BusConfigList oldConfig(getConfigList());
    std::unique_ptr<GPIBBusAccess> busAccess(new GPIBBusAccess(*this));
    std::unique_ptr<GPIBDataAccess> dataAccess(new GPIBDataAccess(*this, *busAccess));
    dataAccess->write(extId.getQuery());
    const std::string response(dataAccess->read());
    if (response.find(extId.getExpectedResponse()) != std::string::npos) {
        if (_inUse) {
            return ExternalInstrument::getNullExtInstr();
        }
        _busAccesses.push_back(std::move(busAccess));
        _dataAccesses.push_back(std::move(dataAccess));
        std::unique_ptr<ExternalInstrument> instrument(new ExternalInstrument(extId, response, _instanceName, _boardID, *this, *_dataAccesses.back(), *_busAccesses.back()));
        _instruments.push_back(std::move(instrument));
        _inUse = true;
        return *_instruments.back();
    }
    return ExternalInstrument::getNullExtInstr();
}

GPIBInstanceController::~GPIBInstanceController() {
}
