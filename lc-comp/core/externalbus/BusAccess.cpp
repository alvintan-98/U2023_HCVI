/*************************************************************************\
* (c) Copyright 2018 Ltx-Credence Inc, unpublished work.                  *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "BusAccess.h"
#include "BusInstanceController.h"
#include "cosmlib/exception/Exceptions.h"
#include <time.h>
#include <thread>
#include <iostream>
#include <iomanip>
#include "utils/Utilities.h"

using namespace LTXC;
using namespace LTXC::ExtItf;
/** @cond DONT_SHOW_NULL_BUS_ACCESS */
namespace {
//#define DEBUG_EXTERNALBUS
#ifdef DEBUG_EXTERNALBUS
    const int showDebug(1);
#else
    const int showDebug(0);
#endif

    class NullBusAccess : public BusAccess {
    public:
        NullBusAccess() : BusAccess(BusInstanceController::getNullBusInstance()) {}
    private:
        bool writeConfig(const configItem &, bool verify) { return false; }
        bool isValid(const BusConfigList &) { return false; }
    };
    NullBusAccess nullBusAccess;
    
    std::string configListCollator(const BusConfigList &config) {
        std::string collatedList("");
        for (auto itr = config.begin(); itr != config.end(); ++itr) {
            collatedList += (*itr).setting;
            collatedList += (*itr).valueType;
            collatedList += (*itr).value;
        }
        return collatedList;
    }
    
    unsigned int strHash(const std::string &str) {
        unsigned int hash = 5381;
        const char *cstr = str.c_str();
        int c(*cstr);

        while (*cstr++) {
            c = *cstr;
            hash = ((hash << 5) + hash) + c;
        }
        return hash;
    }

}
/** @endcond */
BusAccess &BusAccess::getNullBusAccess() {
    return nullBusAccess;
}

BusAccess::BusAccess( BusInstanceController &busInstance, BusConfigList configList)
                                  : _busInstance(busInstance)
                                  , _configCache(configList) {_configCache.sort(configItemCmp);}


// verifies valid config options, throws exceptions for invalid settings, updates my cache
void BusAccess::setBusConfig(const BusConfigList &busConfig) {
    BusConfigList sortedConfig(busConfig);
    sortedConfig.sort(configItemCmp);
    if (checkConfig(sortedConfig)) return; // no change needed
    if (!isValid(busConfig)) {
        COSMOS_THROW(Cosmos::OutOfBounds, "Invalid configuration setting", "Configuration will be reverted to defaults");
    }
    _configCache = sortedConfig;
}

// updates the h/w and BusInstance (if different)
// verifies each config option is written successfully
// sets the default values if h/w didn't take any setting
bool BusAccess::updateHwConfig(bool force, bool verify) {
    BusConfigList currentConfig(_busInstance.getConfigList()); // don't trust any old settings
    bool retVal(true);
    if (!force && checkConfig(currentConfig)) return true;
    if (!force && (currentConfig.size() != _configCache.size())) {
        retVal = false;
    } else {
        if (showDebug) std::cout<<utilities::getTimeStamp()<<": "<<std::this_thread::get_id()<< " thread: in BusAccess::updateHwConfig writing config updates to hardware"<<std::endl;
        auto eitr(_configCache.end());
        for (auto itr = _configCache.begin(); retVal && (itr != eitr); ++itr) {
            if (showDebug) std::cout<<"about to writeConfig with setting "<<(*itr).setting<<", value "<<(*itr).value<<std::endl;
            retVal = writeConfig(*itr, verify);
        }
    }
    if (retVal)
        _busInstance.setConfigList(_configCache);
    else { // trust nothing, back to defaults
        auto eitr(currentConfig.end());
        for (auto itr = currentConfig.begin(); itr != eitr; ++itr) {
            // don't bother checking defaults work
            if (showDebug)  std::cout<<"about to writeConfig with fallback setting "<<(*itr).setting<<", value "<<(*itr).value<<std::endl;
            writeConfig(*itr);
        }
    }
    return retVal;
}

bool BusAccess::checkConfig(const BusConfigList &otherConf) {
    std::string myCollatedConfig(configListCollator(_configCache));
    std::string otherCollatedConfig(configListCollator(otherConf));
    int myCollatedConfigHash(strHash(myCollatedConfig));
    int otherCollatedConfigHash(strHash(otherCollatedConfig));
    return myCollatedConfigHash == otherCollatedConfigHash;
}

const std::string &BusAccess::getType() const { return _busInstance.getDevName(); }

void BusAccess::drain() const {}

unsigned int BusAccess::threadStatus() const { return 0; }
