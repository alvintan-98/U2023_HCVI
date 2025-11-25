/*************************************************************************\
* (c) Copyright 2018 Ltx-Credence Inc, unpublished work.                  *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "PrologixBusAccess.h"
#include "PrologixInstanceController.h"
#include <dirent.h>
#include <cstring>
#include "externalbus/utils/Utilities.h"

/** @cond DONT_SHOW_ANONYMOUS_NAMESPACE */
namespace {
    bool extraDebugPrologix(false);
    const char LF(0x0A); // \n
    const char CR(0x0D); // \r
    const char ESC(0x1B); // [ESCAPE]
    const char PLUS(0x2B); // +

    void escSpecialChars(const std::string &buffer, std::string &newbuf) {
        newbuf.clear();

        // CR, LF, ESC and PLUS characters have special meaning and
        // must be escaped if present in data
        for (std::string::const_iterator it = buffer.begin(); it != buffer.end(); ++it) {
            if ((*it == CR) || (*it == LF) || (*it == PLUS) || (*it == ESC)) {
                newbuf += ESC;
            }
            newbuf += *it;
        }
    }
    
    void reduceSerialString(const std::string &buffer, std::string &newbuf) {
        // delete CRLF at end of buffer as it was serial termination
        newbuf = buffer;
        // This part removes /r/n from the Serial(USB) response.
        std::string::size_type crlf_found=newbuf.find_last_of('\r');
        if(crlf_found!=std::string::npos)
            newbuf.erase(crlf_found,1);
        crlf_found=newbuf.find_last_of('\n');
        if(crlf_found!=std::string::npos)
            newbuf.erase(crlf_found,1);
    }

    const int SRQ_VALID(0x40);
}
/** @endcond */
using namespace LTXC::ExtItf;
PrologixDataAccess::PrologixDataAccess(PrologixInstanceController &busInstance, PrologixBusAccess &busAccess) : DataAccess(busInstance, busAccess)
                                                                      , _fileDes(busInstance.getFileDes())
                                                                      , _lastError(0)
                                                                      , _name(busInstance.getInstanceName())
                                                                      {}

const std::string PrologixDataAccess::read(const SemaphoreHelper &semHelper) const {
    std::string retStr(""), trimmedStr(""), sendStr("++read");
    bool validHelper(semHelper.isValid());
        Semaphore::Lock semLock(static_cast<PrologixInstanceController &>(const_cast<BusInstanceController &>(getBusInstance())).getSemaphore());
        if (extraDebugPrologix) std::cout<<utilities::getTimeStamp()<<": read got semaphore"<<std::endl;
        PrologixBusAccess &busAccess(static_cast<PrologixBusAccess &>(const_cast<BusAccess &>(getBusAccess())));
        if (!validHelper)busAccess.updateHwConfig(true, false);
        int timeoutValue(busAccess.getReadTmo() + 100);
        std::string readEoi("");
        if (busAccess.getTermString().compare("0") != 0) {
            readEoi += " ";
            readEoi += busAccess.getTermString();
            sendStr += readEoi;
        }
        busAccess.writeSerial(sendStr);
        retStr = busAccess.readSerial(timeoutValue);
    reduceSerialString(retStr, trimmedStr);
    if (extraDebugPrologix)
        std::cout<<utilities::getTimeStamp()<<": read "<<"\""<<trimmedStr<<"\" from address "<<busAccess.getGPIBAddress()<<std::endl;
    if (_logEnabled) {
        log(!retStr.empty(), __FUNCTION__, _name, "", "", trimmedStr);
    }
    if (extraDebugPrologix)
        std::cout<<utilities::getTimeStamp()<<": read releases semaphore"<<std::endl;
    return trimmedStr;
}

bool PrologixDataAccess::write(const std::string& outStr, const SemaphoreHelper &semHelper) {
    bool retVal(false), validHelper(semHelper.isValid());
    std::string writeValue(outStr);
    writeValue += "\r\n";
    std::string escapedWriteVal("");
    escSpecialChars(writeValue, escapedWriteVal);
    {
        Semaphore::Lock semLock(static_cast<PrologixInstanceController &>(const_cast<BusInstanceController &>(getBusInstance())).getSemaphore());
        if (extraDebugPrologix) std::cout<<utilities::getTimeStamp()<<": write got semaphore"<<std::endl;
        PrologixBusAccess &busAccess(static_cast<PrologixBusAccess &>(getBusAccess()));
        if (!validHelper) busAccess.updateHwConfig(true, false);
        if (extraDebugPrologix) std::cout<<utilities::getTimeStamp()<<": writing "<<"\""<<escapedWriteVal<<"\" to address "<<busAccess.getGPIBAddress()<<std::endl;
        retVal = busAccess.writeSerial(escapedWriteVal);
        if (extraDebugPrologix) std::cout<<utilities::getTimeStamp()<<": write releases semaphore"<<std::endl;
    }
    if (_logEnabled) {
        log(retVal, __FUNCTION__, _name, outStr);
    }
    return retVal;
}

int PrologixDataAccess::poll(char rdWrType, bool timeout, const SemaphoreHelper &semHelper) {
    int ret(-1);
    bool validHelper(semHelper.isValid());
    {
        Semaphore::Lock semLock(static_cast<PrologixInstanceController &>(const_cast<BusInstanceController &>(getBusInstance())).getSemaphore());
        if (extraDebugPrologix) std::cout<<utilities::getTimeStamp()<<": poll got semaphore"<<std::endl;
        const PrologixBusAccess &busAccess(static_cast<const PrologixBusAccess &>(getBusAccess()));
        if (!validHelper) const_cast<PrologixBusAccess &>(busAccess).updateHwConfig(true, false);
        ret = serialPoll(rdWrType, timeout, busAccess);
        if (extraDebugPrologix) std::cout<<utilities::getTimeStamp()<<": poll releases semaphore"<<std::endl;
    }
    if (_logEnabled) {
        log(ret != -1, __FUNCTION__, _name, std::to_string(rdWrType), timeout ? "true" : "false");
    }
    return ret;
}

int PrologixDataAccess::serialPoll(const char type, bool waitForSRQ, const PrologixBusAccess &busAccess) {
    int ret(0);
    int bufferSize(32);
    char buffer[bufferSize];
    int retVal(0);
    memset(buffer, '\0', bufferSize);  // clear the memory before reading into it.
    if (type == 'r') {
        time_t endTime = time(NULL) + 1;
        if (waitForSRQ)
        {
            std::string response("0");
            time_t curTime(0);
            bool done(false);
            unsigned int rsize(0);
            do {
                response.erase();
                busAccess.writeSerial("++srq");
                response = busAccess.readSerial(); // try to flush serial port
                rsize = response.size();
                curTime = time(NULL);
                if ((rsize > 0) && (response[0] == '1') ) {
                    done = true;
                }
            } while ((!done) && (endTime > curTime));
        }
        busAccess.writeSerial("++spoll");
    } else if (type == 'd') {
        std::string response("0");
        busAccess.writeSerial("++spoll");
        response = busAccess.readSerial(busAccess.getSpollTmo());
        if (response.length() != 0) {
            try {
                ret = std::stoi(response);
            } catch (std::exception &e) { std::cout<<"stoi exception : "<<e.what()<<" for response \""<<response<<"\""<<std::endl; }
        }
    }
    return ret;
}

void PrologixDataAccess::trigger() const {
    Semaphore::Lock semLock(static_cast<PrologixInstanceController &>(const_cast<BusInstanceController &>(getBusInstance())).getSemaphore());
    if (extraDebugPrologix) std::cout<<utilities::getTimeStamp()<<": trigger got semaphore"<<std::endl;
    const PrologixBusAccess &busAccess(static_cast<const PrologixBusAccess &>(getBusAccess()));
    std::string triggerString("++trg ");
    const_cast<PrologixBusAccess &>(busAccess).updateHwConfig(true, false);
    const std::string addrStr(std::to_string(busAccess.getGPIBAddress()));
    triggerString += addrStr;
    busAccess.writeSerial(triggerString);
    if (extraDebugPrologix) std::cout<<utilities::getTimeStamp()<<": trigger done with semaphore"<<std::endl;
}
