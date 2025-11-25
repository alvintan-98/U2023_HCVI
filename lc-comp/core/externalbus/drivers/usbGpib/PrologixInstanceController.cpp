/*************************************************************************\
* (c) Copyright 2018 Ltx-Credence Inc, unpublished work.                  *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "PrologixInstanceController.h"
#include "core/externalbus/ExternalInstrument.h"
#include "core/externalbus/drivers/usbGpib/PrologixBusAccess.h"
#include "PrologixBusTypeController.h"
#include "externalbus/BusInfo.h"
#include "externalbus/InstrumentIdQuery.h"
#include <stdio.h>
#include <sstream>

/** @cond DONT_SHOW_ANONYMOUS_NAMESPACE */
namespace { int _number(0); }
/** @endcond */

using namespace LTXC;
using namespace LTXC::ExtItf;

ExternalInstrument &PrologixInstanceController::findInstr(const BusInfo &busInfo, const InstrumentIdQuery &extId) {
  
    // busInfo gives interface name("USBGPIB" if we are here)  and busId (GPIB address in this case)
    //InstrumentIdQuery gives query string and expected response string
    if (!_sem) _sem = new Semaphore(_semaphoreName);
    Semaphore::Lock semLock(getSemaphore());
    BusConfigList oldConfig(getConfigList());
    std::unique_ptr<PrologixBusAccess> busAccess(new PrologixBusAccess(*this, getNumber()));

    if (busAccess->setGPIBAddress(busInfo.getBusId())) {
        std::unique_ptr<PrologixDataAccess> dataAccess(new PrologixDataAccess(*this, *busAccess));
        if (!extId.getQuery().empty()) dataAccess->write(extId.getQuery());
        std::string response("");
        if (!extId.getQuery().empty()) response = dataAccess->read();
        if (extId.getQuery().empty() || (response.find(extId.getExpectedResponse()) != std::string::npos)) {
            std::ostringstream instName;
            instName << (extId.getQuery().empty() ? "unknown" : response) << _fileDes;
            _busAccesses.push_back(std::move(busAccess));
            _dataAccesses.push_back(std::move(dataAccess));
            std::unique_ptr<ExternalInstrument> instrument(new ExternalInstrument(extId, response, instName.str(), _fileDes, *this, *_dataAccesses.back(), *_busAccesses.back()));
            _instruments.push_back(std::move(instrument));
            return *_instruments.back();
        }
    }
    busAccess->reset();
    return ExternalInstrument::getNullExtInstr();
}

PrologixInstanceController::~PrologixInstanceController() {
    if (_sem) delete _sem;
    _sem = 0;
}

int PrologixInstanceController::getNumber() { return ++_number; }

PrologixInstanceController::PrologixInstanceController( PrologixBusTypeController &busType
                                     , const std::string &instanceName
                                     , const std::string &devName
                                     , int fileDes
                                     , const std::string &fullName)
                                     : BusInstanceController(busType, instanceName, devName)
                                     , _fileDes(fileDes)
                                     , _semaphoreName(fullName)
                                     , _sem(0)
                                     {}
