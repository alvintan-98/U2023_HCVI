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
#include "gpib_wrapper.h"
using namespace LTXC;
using namespace LTXC::ExtItf;
/** @cond DONT_SHOW_ANONYMOUS_NAMESPACE */
namespace {
    Cosmos::PooledString _niGpibControllerStr("GPIB");
    BusTypeControllerFactory<GPIBBusTypeController> GPIBBusTypeControllerFac(_niGpibControllerStr.cString());
    const std::string boardName("gpib");
    const int MAX_NI_GPIB_BOARDS(1);
    const int MAX_GPIB_ADDR(31);
    const std::vector<std::string> AllowedTypes { "GPIB" };

    GpibLoad &load(GpibLoad::getInstance(checkForGpibLibrary()));
}
/** @endcond */

const std::vector<std::string> GPIBBusTypeController::getNames() const { return AllowedTypes; }
const int GPIBBusTypeController::minAddress() const { return 0; }
const int GPIBBusTypeController::maxAddress() const { return MAX_GPIB_ADDR; }
bool GPIBBusTypeController::isValidAddress(const int addr) const { return (addr <= maxAddress()) && (addr >= minAddress()); }


GPIBBusTypeController::GPIBBusTypeController()
            : BusTypeController(_niGpibControllerStr.cString())
            , _probeDone(false) {
    probe();
}

void GPIBBusTypeController::findInstances(BusInstanceTable &busInstances) {
    if (!_probeDone) probe();
    busInstances.clear();
    busInstances = _busInstances;
}

// look for NI GPIB cards
bool GPIBBusTypeController::probe() {
    if (_probeDone) return _busInstances.size() > 0;
    int ibfindRes(-1);
    for (unsigned int ndx(0); ndx < MAX_NI_GPIB_BOARDS; ++ndx) {
        std::string newBoardName = "GPIB" + std::to_string(ndx);
        ibfindRes = ibfind(const_cast<char *>(newBoardName.c_str()));
        if (ibfindRes >= 0) {
            addCard(newBoardName.c_str(), ibfindRes, ndx);
        }
    }
    _probeDone = true;
    return _busInstances.size() > 0;
}


void GPIBBusTypeController::addCard(const char *newBoardName, const int deviceID, const int boardIndex) {
    _instanceNames.push_back(newBoardName);
    std::shared_ptr<GPIBInstanceController> instance(new GPIBInstanceController(*this, _instanceNames.back(), getName(), deviceID, boardIndex));
    _instanceTable[newBoardName] = instance;
    _busInstances.push_back(instance);


}
