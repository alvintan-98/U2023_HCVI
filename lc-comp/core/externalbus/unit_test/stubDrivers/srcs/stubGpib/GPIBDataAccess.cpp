/*************************************************************************\
* (c) Copyright 2018 Ltx-Credence Inc, unpublished work.                  *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "GPIBDataAccess.h"
#include "GPIBBusAccess.h"
#include "GPIBInstanceController.h"

namespace {
    std::string lastWrittenString;
}

LTXC::ExtItf::GPIBDataAccess::GPIBDataAccess(GPIBInstanceController &busInstance, GPIBBusAccess &busAccess) : DataAccess(busInstance, busAccess)
                                                                      , _boardID(busInstance.getBoardID())
                                                                      {}


const std::string LTXC::ExtItf::GPIBDataAccess::read(const SemaphoreHelper &) const {
    std::string retStr("successful read");
    bool success(true);
    {
        const LTXC::Cosmos::Mutex::Lock lock(const_cast<LTXC::Cosmos::Mutex &>(getBusInstance().getMutex()));
        GPIBBusAccess &busAccess(const_cast<GPIBBusAccess &>(dynamic_cast<const GPIBBusAccess &>(getBusAccess())));
        busAccess.updateHwConfig();

        if (lastWrittenString.compare("?IDN") == 0)
            retStr = "An HP Meter";
        else if (lastWrittenString.compare("?ID*") == 0)
            retStr = "TEL P8";
        else if (lastWrittenString.compare("ID") == 0)
            retStr = "Handler";
        lastWrittenString.clear();
    }
    if (_logEnabled) {
        std::string instanceName(getBusInstance().getInstanceName());
        log(success, __FUNCTION__, instanceName, "", "", retStr);
    }
    return retStr;
}

bool LTXC::ExtItf::GPIBDataAccess::write(const std::string& outStr, const SemaphoreHelper &) {
    {
        const LTXC::Cosmos::Mutex::Lock lock(const_cast<LTXC::Cosmos::Mutex &>(getBusInstance().getMutex()));
        GPIBBusAccess &busAccess(const_cast<GPIBBusAccess &>(dynamic_cast<const GPIBBusAccess &>(getBusAccess())));
        busAccess.updateHwConfig();
        int numReads(5);
        int outStrLen(outStr.length());
        std::string trimmedString(outStr);
        do {
            int min = (outStrLen >= 5) ? 5 : outStrLen;
            std::string thisIterationString = trimmedString.substr(0, min);
            outStrLen -= min;
            trimmedString.erase(0, min);
        } while ((trimmedString.length() > 0) && (numReads-- > 0));
    }
    if (_logEnabled) {
        const std::string instanceName(getBusInstance().getInstanceName());
        log(true, __FUNCTION__, instanceName, outStr);
    }
    lastWrittenString = outStr;
    return true;
}

int LTXC::ExtItf::GPIBDataAccess::poll(char rdWrType, bool timeout, const SemaphoreHelper &) {
    int ret(0x40);
    {
        const LTXC::Cosmos::Mutex::Lock lock(const_cast<LTXC::Cosmos::Mutex &>(getBusInstance().getMutex()));
        GPIBBusAccess &busAccess(const_cast<GPIBBusAccess &>(dynamic_cast<const GPIBBusAccess &>(getBusAccess())));
        ret = 0x4f;
    }
    if (_logEnabled) {
        const std::string &instanceName(getBusInstance().getInstanceName());
        log(ret != -1, __FUNCTION__, instanceName, std::to_string(rdWrType), timeout ? "true" : "false");
    }
    return ret;
}
