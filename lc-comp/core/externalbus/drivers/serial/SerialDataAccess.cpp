/*************************************************************************\
* (c) Copyright 2018 Ltx-Credence Inc, unpublished work.                  *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "SerialInstanceController.h"


#include <unistd.h>
#include <termios.h>
#include <sys/ioctl.h>
#include <errno.h>
#include <dirent.h>
#include <cstring>
#include <limits>
#include <linux/usb/tmc.h>

using namespace LTXC;
using namespace LTXC::ExtItf;
/** @cond DONT_SHOW_ANONYMOUS_NAMESPACE */
namespace {
    const int MAX_BUF_SIZE(4096);
    const int32_t DEFAULT_TIMEOUT(5000);
    const int32_t NO_TIMEOUT(std::numeric_limits<int32_t>::max());
}
#ifndef USBTMC488_IOCTL_READ_STB
#define USBTMC488_IOCTL_READ_STB        _IOR(USBTMC_IOC_NR, 18, unsigned char)
#endif
/** @endcond */

SerialDataAccess::SerialDataAccess(SerialInstanceController &busInstance, SerialBusAccess &busAccess) : DataAccess(busInstance, busAccess)
                                                                      , _fileDes(busInstance.getFileDes())
                                                                      , _lastError(0)
                                                                      {}


const std::string SerialDataAccess::read(const SemaphoreHelper &semHelper) const {
    return const_cast<SerialDataAccess *>(this)->read(-1);
}

// Read from the Bus. Calls devRead to read from device with a timeout. Returns the read string.
std::string SerialDataAccess::read(const int32_t timeout) {
    std::string retStr(""), trimmedStr("");
    bool success(false);
    {
        Cosmos::Mutex::Lock lock(const_cast<Cosmos::Mutex &>(getBusInstance().getMutex()));
        SerialBusAccess &busAccess(dynamic_cast<SerialBusAccess &>(const_cast<BusAccess &>(getBusAccess())));
        busAccess.updateHwConfig();
        success = devRead(retStr, timeout);
    }
    if (_logEnabled) {
        const std::string &instanceName(getBusInstance().getInstanceName());
        log(success, __FUNCTION__, instanceName, "", "", retStr);
    }
    return retStr;
}

// Read from the device. Read when the file descriptor is ready by using pselect. Returns true if read.
bool SerialDataAccess::devRead(std::string &readStr, const int32_t timeout) const {
  
    int32_t thisTimeout = (timeout == -1) ? static_cast<const SerialBusAccess&>(getBusAccess()).getTimeout() : timeout;
    char buffer[MAX_BUF_SIZE] = {0};
    _lastError = 0;
    int numRead(0);
    struct timespec tv;
    tv.tv_sec = thisTimeout / 1000;
    tv.tv_nsec = (thisTimeout % 1000) * 1000000;
    fd_set l_watchFd, l_errFd;
    FD_ZERO(&l_watchFd);
    FD_ZERO(&l_errFd);
    FD_SET(_fileDes, &l_watchFd);
    FD_SET(_fileDes, &l_errFd);
    int selMask(0), stb(0);
    if (ioctl(_fileDes, USBTMC488_IOCTL_READ_STB, &stb) >= 0) { // Centos 7.6
        int ioTmo(thisTimeout);
        while ((stb & 0x10) == 0 && ioTmo-- > 0) {
            Cosmos::MicroSecDelay::wait(1000); // 1ms
            ioctl(_fileDes, USBTMC488_IOCTL_READ_STB, &stb);
        }
        selMask = (stb & 0x10);
    } else {
        selMask = pselect((1+(int)_fileDes), &l_watchFd, NULL, &l_errFd, &tv, NULL);
    }
    if (selMask < 0)
        perror("pselect: ");
    else if ((selMask > 0) && (FD_ISSET(_fileDes, &l_watchFd))) {
        do {
            memset(buffer, 0, MAX_BUF_SIZE);
            numRead = ::read(_fileDes, buffer, MAX_BUF_SIZE);
            readStr = buffer;
        } while ((numRead < 1) && (EINTR == errno));
    }
    _lastError = errno;

    return (readStr.size() > 0 ? true : false);
}

bool SerialDataAccess::write(const std::string& outStr, const SemaphoreHelper &semHelper) {
    bool retVal(false);
    _lastError = 0;
    {
        Cosmos::Mutex::Lock lock(const_cast<Cosmos::Mutex &>(getBusInstance().getMutex()));
        SerialBusAccess &busAccess(dynamic_cast<SerialBusAccess &>(const_cast<BusAccess &>(getBusAccess())));
        busAccess.updateHwConfig();
        std::string newOutStr(outStr);
        retVal = (newOutStr.length() == doWrite(newOutStr.c_str()));
        busAccess.drain();
    }
    _lastError = errno;
    if (_logEnabled) {
        const std::string &instanceName(getBusInstance().getInstanceName());
        log(retVal, __FUNCTION__, instanceName, outStr);
    }
    return retVal;
}

size_t SerialDataAccess::doWrite(const std::string toWrite) {
    return ::write(_fileDes, toWrite.c_str(), toWrite.size());
}

int SerialDataAccess::poll(char rdWrType, bool timeout, const SemaphoreHelper &semHelper) {
    int ret(-1);
    _lastError = 0;
    std::string resp("");
    {
        Cosmos::Mutex::Lock lock(const_cast<Cosmos::Mutex &>(getBusInstance().getMutex()));
        getBusAccess().updateHwConfig();
        ret = devRead(resp, timeout ? NO_TIMEOUT : 0);
    }
    if (_logEnabled) {
        const std::string &instanceName(getBusInstance().getInstanceName());
        log(ret != -1, __FUNCTION__, instanceName, std::to_string(rdWrType), timeout ? "true" : "false");
    }
    _lastError = ret;
    return ret;
}
