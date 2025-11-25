/*************************************************************************\
* (c) Copyright 2018 Ltx-Credence Inc, unpublished work.                  *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "RS232InstanceController.h"
#include "core/externalbus/unit_test/stubDrivers/srcs/stubUsb/RS232BusAccess.h"

#include <limits>

namespace {
    const int MAX_BUF_SIZE(4096);
    const int32_t DEFAULT_TIMEOUT(500);
    const int32_t NO_TIMEOUT(std::numeric_limits<int32_t>::max());

    std::string lastWrittenString("");
}


LTXC::ExtItf::RS232DataAccess::RS232DataAccess(RS232InstanceController &busInstance, RS232BusAccess &busAccess) : DataAccess(busInstance, busAccess)
                                                                      , _fileDes(busInstance.getFileDes())
                                                                      {}


const std::string LTXC::ExtItf::RS232DataAccess::read(const SemaphoreHelper &) const {
    return read(-1);
}

const std::string LTXC::ExtItf::RS232DataAccess::read(const int32_t timeout) const {
    std::string retStr("Successful Read");
    bool success(true);
    {
        const LTXC::Cosmos::Mutex::Lock lock(const_cast<LTXC::Cosmos::Mutex &>(getBusInstance().getMutex()));
        RS232BusAccess &busAccess(const_cast<RS232BusAccess &>(dynamic_cast<const RS232BusAccess &>(getBusAccess())));
        busAccess.updateHwConfig();

        if (lastWrittenString.compare("V2") == 0)
            retStr = "anotherTEL";
        else if (lastWrittenString.compare("?IDN*") == 0)
            retStr = "HP Meter";
        else if (lastWrittenString.compare("ID") == 0)
            retStr = "UsbHandler";
        lastWrittenString.clear();
    }
    if (_logEnabled) {
        const std::string &instanceName(getBusInstance().getInstanceName());
        log(success, __FUNCTION__, instanceName, "", "", retStr);
    }
    return retStr;
}

bool LTXC::ExtItf::RS232DataAccess::write(const std::string& outStr, const SemaphoreHelper &) {
    bool retVal(true);
    {
        const LTXC::Cosmos::Mutex::Lock lock(const_cast<LTXC::Cosmos::Mutex &>(getBusInstance().getMutex()));
        RS232BusAccess &busAccess(const_cast<RS232BusAccess &>(dynamic_cast<const RS232BusAccess &>(getBusAccess())));
        busAccess.updateHwConfig();
    }
    if (_logEnabled) {
        const std::string &instanceName(getBusInstance().getInstanceName());
        log(retVal, __FUNCTION__, instanceName, outStr);
    }
    lastWrittenString = outStr;
    return retVal;
}

int LTXC::ExtItf::RS232DataAccess::poll(char rdWrType, bool timeout, const SemaphoreHelper &) {
    int ret(0x4f);
    std::string resp("");
    {
        const LTXC::Cosmos::Mutex::Lock lock(const_cast<LTXC::Cosmos::Mutex &>(getBusInstance().getMutex()));
        RS232BusAccess &busAccess(const_cast<RS232BusAccess &>(dynamic_cast<const RS232BusAccess &>(getBusAccess())));
    }
    if (_logEnabled) {
        const std::string &instanceName(getBusInstance().getInstanceName());
        log(ret != -1, __FUNCTION__, instanceName, std::to_string(rdWrType), timeout ? "true" : "false");
    }
    return ret;
}

