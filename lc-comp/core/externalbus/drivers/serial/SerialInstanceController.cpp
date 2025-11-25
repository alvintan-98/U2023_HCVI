/*************************************************************************\
* (c) Copyright 2018 Ltx-Credence Inc, unpublished work.                  *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "SerialInstanceController.h"
#include "SerialBusTypeController.h"
#include "externalbus/BusInfo.h"
#include "externalbus/InstrumentIdQuery.h"

#include <algorithm>
#include <sstream>

using namespace LTXC;
using namespace LTXC::ExtItf;

SerialInstanceController
            ::SerialInstanceController
            ( SerialBusTypeController &busType
            , const std::string &instanceName
            , const std::string &devName
            , const int fileDescriptor)
            : BusInstanceController(busType, instanceName, devName)
            , _fileDes(fileDescriptor) {}

ExternalInstrument &SerialInstanceController::findInstr(const BusInfo &busInfo, const InstrumentIdQuery &extId) {
    bool isRs232(false);
    if (busInfo.getInterfaces() == "RS232")
      isRs232 = true;
  
    // important: If id in busInfo is -1 the user doesn't care which serial device it is. Otherwise, the id must match the # in /dev/ttyS#

    if (_inUse) return ExternalInstrument::getNullExtInstr();
    if (_instanceName.find(busInfo.getInterfaces()) == std::string::npos)
        return ExternalInstrument::getNullExtInstr();

    Cosmos::Mutex::Lock lock(getMutex());
    BusConfigList oldConfig(getConfigList());
    std::unique_ptr<SerialBusAccess> busAccess(new SerialBusAccess(*this, _fileDes));   
    std::unique_ptr<SerialDataAccess> dataAccess(new SerialDataAccess(*this, *busAccess));
    if (!extId.getQuery().empty()) {
        _busAccesses.push_back(std::move(busAccess));
        _dataAccesses.push_back(std::move(dataAccess));
        return resetAndQueryMeters(*_busAccesses.back(), *_dataAccesses.back(), extId, isRs232);
    }
    _inUse = true;
    _busAccesses.push_back(std::move(busAccess));
    _dataAccesses.push_back(std::move(dataAccess));

    return ExternalInstrument::getNullExtInstr();
}

const std::string SerialInstanceController::getName(const std::string &name) const {
    std::ostringstream instName;
    instName << name << _fileDes;
    return instName.str();
}

ExternalInstrument &SerialInstanceController::resetAndQueryMeters(SerialBusAccess &busAccess, SerialDataAccess &dataAccess, const InstrumentIdQuery &extId, bool isRs232) {
    if (isRs232) {
        if (_instanceName.find("RS232") != std::string::npos) {
            dataAccess.write("\003\n");
            Cosmos::MicroSecDelay::wait(500000);
            dataAccess.write("SYST:REM;\n");
            Cosmos::MicroSecDelay::wait(500000);
            dataAccess.write("*CLS;\n");
            Cosmos::MicroSecDelay::wait(500000);
            dataAccess.write("*RST;\n");
            Cosmos::MicroSecDelay::wait(500000);
        }
    } else {
        if (_instanceName.find("USB") != std::string::npos) {
            dataAccess.write("*CLS\n");
            dataAccess.write("*RST\n");
        }
    }
    std::string idToWrite(extId.getQuery());
    idToWrite += '\n';
    dataAccess.write(idToWrite);
    if (isRs232)
        Cosmos::MicroSecDelay::wait(150000);
    else
        Cosmos::MicroSecDelay::wait(90000);
    std::string response(dataAccess.read(10));

    if (response.find(extId.getExpectedResponse()) != std::string::npos) {
        std::unique_ptr<ExternalInstrument> instrument(new ExternalInstrument(extId, response, getName(response), _fileDes, *this, dataAccess, busAccess));
        _instruments.push_back(std::move(instrument));
        _inUse = true;
        return *_instruments.back();
    } else {
        busAccess.restore();
        return ExternalInstrument::getNullExtInstr();
    }
}
