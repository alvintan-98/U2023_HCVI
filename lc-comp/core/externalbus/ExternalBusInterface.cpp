/*************************************************************************\
* (c) Copyright 2018 Ltx-Credence Inc, unpublished work.                  *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "ExternalBusInterface.h"
#include "ExternalInstrument.h"
#include "BusTypeController.h"
#include "BusInstanceController.h"
#include "BusInfo.h"
#include "BusTypeControllerFact.h"
#include "BusInstrumentInfo.h"

#include "include/UnisonPlugin.h"

#include <memory>
#include <algorithm>

#include <usb.h>

using namespace LTXC;
using namespace LTXC::ExtItf;
/** @cond */
namespace {
    const std::string pluginFamily("EBUS");
}
/** @endcond */
void ExternalBusInterface::initialize(const std::string &path) {
    /* both the NI GPIB and the Serial drivers need usb_init to be called
     * if both call usb_init there is a debug message
     * only call it from here for all plugins
     */
    usb_set_debug(0);
    usb_init();
    usb_find_busses();
    usb_find_devices();

    if (path.empty()) {
        auto allPluginDirs = UTL::Plugin::GetInstrumentConfiguratorPaths(pluginFamily);
        for (auto dir : allPluginDirs) {
            Cosmos::Silo::Manager::loadAllPlugins(dir, true);
        }
    } else
        Cosmos::Silo::Manager::loadAllPlugins(path, true, false);
    Cosmos::Silo &busTypeControllerFactorySilo(BusTypeControllerFactoryItf::getSilo());
    for(Cosmos::Silo::Map::const_iterator itr(busTypeControllerFactorySilo.begin()); itr != busTypeControllerFactorySilo.end(); ++itr) {
        auto busTypeControllerFactory(itr->second);
        if (busTypeControllerFactory == 0) continue;
        BusTypeControllerFactoryItf *busTypeControllerFactItf(static_cast<BusTypeControllerFactoryItf *>(busTypeControllerFactory));
        std::unique_ptr<BusTypeController> controller(static_cast<BusTypeController *>(busTypeControllerFactItf->create()));
        const TypeNames types(controller->getNames());
        for (const auto & name : types)
            _controllerTypeNames.push_back(name);

        if (controller->probe()) {// Required hw and sw drivers exist. Also, as many BusInstances as neccessary have been created
            BusInstanceTable typeSpecificInstances;
            controller->findInstances(typeSpecificInstances);
            if (typeSpecificInstances.size() > 0)
                _availableControllerTypeNames.push_back(controller->getName());
            _instanceTable.insert(_instanceTable.begin(), typeSpecificInstances.begin(), typeSpecificInstances.end()); // slower, all instances of any bus type
        }
        _controllerTypeTable.push_back(std::move(controller));
    }
}

ExternalBusInterface::ExternalBusInterface( const std::string &path)
                                          : _controllerTypeTable()
                                          , _instanceTable()
                                          , _detectedInstruments()
                                          { initialize(path); }

ExternalBusInterface::~ExternalBusInterface() {
}

const BusTypeController &ExternalBusInterface::getController(const std::string &type) {
    auto controllerTypeEItr = _controllerTypeTable.cend();
    for (auto controllerTypeItr = _controllerTypeTable.cbegin(); controllerTypeItr != controllerTypeEItr; ++controllerTypeItr) {
        if ((*controllerTypeItr)->getName().compare(type) == 0) return **controllerTypeItr;
    }
    return BusTypeController::nullBusType();
}
const ControllerNames &ExternalBusInterface::getControllerNames(bool showOnlyAvailable) {
    if (showOnlyAvailable) {
        return _availableControllerTypeNames;
    } else {
        return _controllerTypeNames;
    }
}

ExternalBusInterface& ExternalBusInterface::getInstance(const std::string &path)
{
    static std::unique_ptr<ExternalBusInterface> self(new ExternalBusInterface(path));
    return *self;
}

const ExternalInstrument &ExternalBusInterface::probeInstr(const BusInfo busInfo, const InstrumentIdQuery & extId) {
    const BusInstrumentInfo busInstrument(busInfo, extId);

    if (_detectedInstruments.count(busInstrument) > 0)
        return *_detectedInstruments[busInstrument];


    auto itrEnd(_instanceTable.cend());
    const std::string &allowedTypes(busInfo.getInterfaces());

    for (auto itr = _instanceTable.cbegin(); itr != itrEnd; ++itr) {
        const InstanceNames typeNames((*itr)->getBusType().getNames());
        auto namesItrBegin(typeNames.cbegin());
        auto namesItrEnd(typeNames.cend());
        auto namesFind = std::find(namesItrBegin, namesItrEnd, allowedTypes);
        
        if (namesFind != namesItrEnd) {
            const ExternalInstrument *findResult(&(*itr)->findInstr(busInfo, extId));

            if (findResult->isValid()) {
                _detectedInstruments.insert(std::make_pair(busInstrument, findResult));
                return *findResult;
            }
        }
    }

    return ExternalInstrument::getNullExtInstr();
}
