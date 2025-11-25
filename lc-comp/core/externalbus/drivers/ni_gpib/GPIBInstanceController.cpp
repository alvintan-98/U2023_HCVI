/*************************************************************************\
* (c) Copyright 2018 Ltx-Credence Inc, unpublished work.                  *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "GPIBInstanceController.h"
#include "GPIBBusTypeController.h"
#include "externalbus/BusInfo.h"
#include "externalbus/InstrumentIdQuery.h"
#include <algorithm>
#include <sstream>
#include "gpib_wrapper.h"

using namespace LTXC;
using namespace LTXC::ExtItf;
GPIBInstanceController ::GPIBInstanceController
            ( GPIBBusTypeController &busType
            , const std::string &instanceName
            , const std::string devName
            , const int boardID
            , const int boardIndex)
            : BusInstanceController(busType, instanceName, devName)
            , _boardID(boardID)
            , _boardIndex(boardIndex)
            , _usedAddresses()
            { }

// Listens for instrument on a given GPIB address
ExternalInstrument &GPIBInstanceController::findInstr(const BusInfo &busInfo, const InstrumentIdQuery &extId) {
    if (!extId.getQuery().empty()) {
        auto itr = _usedAddresses.cbegin();
        auto eItr = _usedAddresses.cend();
        auto found = std::find(itr, eItr, busInfo.getBusId());
        if (found != eItr) {
            return ExternalInstrument::getNullExtInstr();
        }
    } else { ;}
    Addr4882_t wantedAddress[2], foundAddress[2] = { NOADDR, NOADDR };
    wantedAddress[0] = busInfo.getBusId();
    wantedAddress[1] = NOADDR;
    SendIFC(_boardIndex);
    FindLstn(_boardIndex, wantedAddress, foundAddress, 1);
    if (foundAddress[0] != busInfo.getBusId()) {
        return ExternalInstrument::getNullExtInstr();
    } else { ; }
    unsigned int devHandle(ibdev(_boardIndex, busInfo.getBusId(), 0, 11, 1, REOS | XEOS | '\n')); 
    Cosmos::Mutex::Lock lock(getMutex());
    BusConfigList oldConfig(getConfigList());
    std::unique_ptr<GPIBBusAccess> busAccess(new GPIBBusAccess(*this, busInfo.getBusId(), _boardID, devHandle));
    std::unique_ptr<GPIBDataAccess> dataAccess(new GPIBDataAccess(*this, *busAccess, devHandle));
    if (!extId.getQuery().empty()) dataAccess->write(extId.getQuery());
    std::string response("");
    EnableRemote(_boardIndex, wantedAddress);
    if (!extId.getQuery().empty()) response = dataAccess->read();
    if (extId.getQuery().empty() || (response.find(extId.getExpectedResponse()) != std::string::npos)) {
        std::ostringstream instName;
        instName << (extId.getQuery().empty() ? "unknown" : response) << _boardID;
        std::unique_ptr<ExternalInstrument> instrument(new ExternalInstrument(extId, response, instName.str(), _boardID, *this, *dataAccess, *busAccess, extId.getExpectedResponse()));
        _instruments.push_back(std::move(instrument));
        _usedAddresses.push_back(busInfo.getBusId());
        _dataAccesses.push_back(std::move(dataAccess));
        _busAccesses.push_back(std::move(busAccess));

        return *_instruments.back();
    }
    _dataAccesses.push_back(std::move(dataAccess));
    _busAccesses.push_back(std::move(busAccess));
    return ExternalInstrument::getNullExtInstr();
}
