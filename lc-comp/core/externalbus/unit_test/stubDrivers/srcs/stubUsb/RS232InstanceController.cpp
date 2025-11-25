/*************************************************************************\
* (c) Copyright 2018 Ltx-Credence Inc, unpublished work.                  *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "RS232InstanceController.h"
#include "core/externalbus/ExternalInstrument.h"
#include "core/externalbus/unit_test/stubDrivers/srcs/stubUsb/RS232BusAccess.h"
#include "RS232BusTypeController.h"
#include "externalbus/BusInfo.h"
#include "externalbus/InstrumentIdQuery.h"

#include <sstream>

using namespace LTXC;
using namespace LTXC::ExtItf;
RS232InstanceController::RS232InstanceController
                       ( RS232BusTypeController &busType
                       , const std::string &instanceName
                       , const std::string &devName
                       , const int fileDescriptor)
                       : BusInstanceController(busType, instanceName, devName)
                       , _fileDes(fileDescriptor)
                       , _inUse(false)
                       , _busAccesses()
                       , _dataAccesses()
                       , _instruments()
                       {}
ExternalInstrument &RS232InstanceController::findInstr(const BusInfo &busInfo, const InstrumentIdQuery &extId) {
    // important: If id in busInfo is -1 the user doesn't care which serial device it is. Otherwise, the id must match the # in /dev/ttyS#

    Cosmos::Mutex::Lock lock(getMutex());
    BusConfigList oldConfig(getConfigList());
    std::unique_ptr<RS232BusAccess> busAccess(new RS232BusAccess(*this, _fileDes));
    if (busAccess->hasPort(busInfo.getBusId())) {
        std::unique_ptr<RS232DataAccess> dataAccess(new RS232DataAccess(*this, *busAccess));
        dataAccess->write(extId.getQuery());
        const std::string response(dataAccess->read());
        if (response.find(extId.getExpectedResponse()) != std::string::npos) {
            if (_inUse) {
                _busAccesses.push_back(std::move(busAccess));
                _dataAccesses.push_back(std::move(dataAccess));
                return ExternalInstrument::getNullExtInstr();
            }
            std::ostringstream instName;
            instName << response << _fileDes;
            _busAccesses.push_back(std::move(busAccess));
            _dataAccesses.push_back(std::move(dataAccess));
            std::unique_ptr<ExternalInstrument> instrument(new ExternalInstrument(extId, response, instName.str(), _fileDes, *this, *_dataAccesses.back(), *_busAccesses.back()));
            _instruments.push_back(std::move(instrument));
            _inUse = true;
            return *_instruments.back();
        }
    }
    return ExternalInstrument::getNullExtInstr();
}

RS232InstanceController::~RS232InstanceController() {
}
