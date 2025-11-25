/*************************************************************************\
* (c) Copyright 2018 Ltx-Credence Inc, unpublished work.                  *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "GPIBInstanceController.h"
#include <iostream>
#include <fstream>
#include <cstring>
#include "valgrind/memcheck.h"

using namespace LTXC;
using namespace LTXC::ExtItf;
/** @cond DONT_SHOW_ANONYMOUS_NAMESPACE */
namespace {
    void reduceSerialString(const std::string &buffer, std::string &newbuf) {
        // delete CRLF at end of buffer
        newbuf = buffer;
        int len = newbuf.length();
        // This part removes /r/n from the response.
        if ((newbuf[len-2] == '\r') && (newbuf[len-1] == '\n')) {
            std::string::size_type crlf_found=newbuf.find_last_of('\r');
            if(crlf_found!=std::string::npos)
                newbuf.erase(crlf_found,1);
            crlf_found=newbuf.find_last_of('\n');
            if(crlf_found!=std::string::npos)
                newbuf.erase(crlf_found,1);
        }
    }

    const unsigned int SRQ_VALID(0x40);
}
/** @endcond */

GPIBDataAccess::GPIBDataAccess(GPIBInstanceController &busInstance, GPIBBusAccess &busAccess, const int devHandle) : DataAccess(busInstance, busAccess)
                                                                      , _boardID(busInstance.getBoardID())
                                                                      , _lastError(0)
                                                                      , _devHandle(devHandle)
                                                                      {}

GPIBDataAccess::~GPIBDataAccess() {}

unsigned int GPIBDataAccess::getError() {
    unsigned int oldError(_lastError);
    _lastError = 0;
    return oldError;
}

// Read from the Bus. Calls devRead to read from device.
const std::string GPIBDataAccess::read(const SemaphoreHelper &semHelper) const {
    std::string retStr(""), trimmedStr("");
    _lastCount = 0;
    bool success(false);
    {
        Cosmos::Mutex::Lock lock(const_cast<Cosmos::Mutex &>(getBusInstance().getMutex()));
        GPIBBusAccess &busAccess(dynamic_cast<GPIBBusAccess &>(const_cast<BusAccess &>(getBusAccess())));
        busAccess.updateHwConfig();
        success = devRead(retStr);
    }
    if (_logEnabled) {
        const std::string &instanceName(getBusInstance().getInstanceName());
        log(success, __FUNCTION__, instanceName, "", "", retStr);
    }
    return retStr;
}

// Read from the device.
bool GPIBDataAccess::devRead(std::string &readStr) const {
    const uint32_t rdBufLen = 2048;
    char l_readBuffer[rdBufLen];
    _lastError = 0;
    memset(l_readBuffer, 0, rdBufLen);

    bool continue_read = false;
    std::string l_readBuffer_str("");
    int ret(0);

    do {
        continue_read = false;
        ret = ibrd(_devHandle, l_readBuffer, rdBufLen-1);
        VALGRIND_MAKE_MEM_DEFINED(l_readBuffer, rdBufLen-1);
        VALGRIND_MAKE_MEM_DEFINED((void*)&ret, sizeof(int));

        // Finished reading and reached end of read. Append null character to end of array.
        if(ret & END) {
            int tcnt = ThreadIbcnt();
            VALGRIND_MAKE_MEM_DEFINED((void*)&tcnt, sizeof(int));
            l_readBuffer[tcnt] = '\0';
            l_readBuffer_str.append(l_readBuffer);
        }
        else {
            // Did not reach end of read yet. Continue reading. Appends readBuffer to return value.
            if(ThreadIbcnt() == (rdBufLen - 1)) {
                continue_read = true;
                l_readBuffer[rdBufLen-1] = '\0';
                l_readBuffer_str.append(l_readBuffer);
            } else if (ThreadIbcnt() != 0) {
            // Done reading. Appends readBuffer to return value.
                l_readBuffer[ThreadIbcnt()] = '\0';
                l_readBuffer_str.append(l_readBuffer);
            }
        }
        _lastCount += ThreadIbcnt();


    } while(continue_read);

    // Finished reading but encountered error.
    if (ret & GPIB_ERR) { 
        _lastError = ThreadIberr();
        return false;
    }
    _lastError = 0;

    reduceSerialString(l_readBuffer_str, readStr);
    return (readStr.size() > 0 ? true : false);
}

bool GPIBDataAccess::write(const std::string& outStr, const SemaphoreHelper &semHelper) {
    bool retVal(true);
    int ret(GPIB_ERR);
    _lastCount = 0;
    _lastError = 0;
    std::string outStrCopy(outStr);
    {
        Cosmos::Mutex::Lock lock(const_cast<Cosmos::Mutex &>(getBusInstance().getMutex()));
        GPIBBusAccess &busAccess(dynamic_cast<GPIBBusAccess &>(const_cast<BusAccess &>(getBusAccess())));
        busAccess.updateHwConfig();
        ret = ibwrt(_devHandle, (void *)outStrCopy.c_str(), outStrCopy.size());
        VALGRIND_MAKE_MEM_DEFINED((void*)outStrCopy.c_str(), outStrCopy.size());
        VALGRIND_MAKE_MEM_DEFINED((void*)&ret, sizeof(int));
    }
    if (_logEnabled) {
        const std::string &instanceName(getBusInstance().getInstanceName());
        std::string debugInfo("\"");
        debugInfo += outStrCopy;
        debugInfo += "\"";
        if (ret & GPIB_ERR) debugInfo += std::to_string(ThreadIberr());
        log((ret & GPIB_ERR) == 0, __FUNCTION__, instanceName, debugInfo);
    }
    _lastCount = outStrCopy.size();
    if (ret & GPIB_ERR) {
        retVal = false;
        _lastError = ThreadIberr();
    } else
        _lastError = 0;
    
    return retVal;
}

int GPIBDataAccess::poll(char rdWrType, bool timeout, const SemaphoreHelper &semHelper) {
    int ret(-1);
    _lastCount = 0;
    _lastError = 0;
    {
        Cosmos::Mutex::Lock lock(const_cast<Cosmos::Mutex &>(getBusInstance().getMutex()));
        getBusAccess().updateHwConfig();
        ret = serialPoll(rdWrType, timeout);
    }
    if (_logEnabled) {
        const std::string &instanceName(getBusInstance().getInstanceName());
        log(ret != -1, __FUNCTION__, instanceName, std::to_string(rdWrType), timeout ? "true" : "false");
    }
    if (ret & GPIB_ERR) {
        _lastError = ThreadIberr();
    } else
        _lastError = 0;
    _lastCount = ThreadIbcnt();
    return ret;
}

int GPIBDataAccess::serialPoll(char type, bool waitForSRQ) {
    int retPoll(0);
    char rsp('\0');


    unsigned int waitFor(0), waitOn(_devHandle);

    if (type == 'r') {
        waitFor = RQS;
    } else if (type == 'w') {
        waitFor = SRQI;
        waitOn = _boardID;
    } else if (type == 'd') { //direct RSP
        waitFor = 0;
    } else { return retPoll; }

    if (waitForSRQ) waitFor |= TIMO;
    unsigned int l_status = ibwait(waitOn, waitFor);
    int temp_ibsta = ThreadIbsta();
    if ((type == 'd') || ((temp_ibsta & waitFor) && ((temp_ibsta & ( TIMO | GPIB_ERR)) == 0))) {
        if ((retPoll = ibrsp(_devHandle, &rsp)) > -1) retPoll = ((unsigned int)rsp) & 0xff;
    }
    return retPoll;
}

void GPIBDataAccess::trigger() const {
}
