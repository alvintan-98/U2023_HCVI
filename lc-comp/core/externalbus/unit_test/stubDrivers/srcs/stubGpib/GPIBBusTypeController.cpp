/*************************************************************************\
* (c) Copyright 2018 Ltx-Credence Inc, unpublished work.                  *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/

#include "GPIBBusTypeController.h"
#include "GPIBInstanceController.h"
#include "externalbus/BusTypeControllerFact.h"
#include <sstream>

using namespace LTXC;
using namespace LTXC::ExtItf;
namespace {
    const char *_stubGpibControllerStr("stubGpib");
    BusTypeControllerFactory<GPIBBusTypeController> GPIBBusTypeControllerFac(_stubGpibControllerStr);
    const std::string boardName("gpib");
    const int MAX_NI_GPIB_BOARDS(3);
    const int MAX_GPIB_ADDR(31);
    const std::vector<std::string> AllowedTypes { "stubGpib" };
}

const std::vector<std::string> GPIBBusTypeController::getNames() const { return AllowedTypes; }
const int GPIBBusTypeController::minAddress() const { return 0; }
const int GPIBBusTypeController::maxAddress() const { return MAX_GPIB_ADDR; }
bool GPIBBusTypeController::isValidAddress(const int addr) const { return (addr <= maxAddress()) && (addr >= minAddress()); }

GPIBBusTypeController::GPIBBusTypeController()
                     : BusTypeController(_stubGpibControllerStr)
                     , _probeDone(false) {
    probe();
}

GPIBBusTypeController::~GPIBBusTypeController() {
}

void GPIBBusTypeController::findInstances(BusInstanceTable &busInstances) {
    if (!_probeDone) probe();
    busInstances.clear();
    busInstances = _busInstances;
}

bool GPIBBusTypeController::isValid(const std::string &instanceName) {
    return _instanceTable.find(instanceName) != _instanceTable.end();
}

// fixed number of simulated instances
bool GPIBBusTypeController::probe() {
    if (_probeDone) return _busInstances.size() > 0;
    for (unsigned int ndx(0); ndx < MAX_NI_GPIB_BOARDS; ++ndx) {
        addCard(ndx);
    }
    _probeDone = true;
    return _busInstances.size() > 0;
}


void GPIBBusTypeController::addCard(const int boardID) {
    std::stringstream newCardName;
    newCardName << boardName << boardID;
    std::shared_ptr<GPIBInstanceController> instance(new GPIBInstanceController(*this, newCardName.str(), getName(), boardID));
    _instanceTable[newCardName.str()] = instance;
    _busInstances.push_back(instance);


}
