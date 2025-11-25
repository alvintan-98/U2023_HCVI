/*************************************************************************\
* (c) Copyright 2018 Ltx-Credence Inc, unpublished work.                  *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "PrologixBusTypeController.h"
#include "PrologixInstanceController.h"
#include "externalbus/BusTypeControllerFact.h"

#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#include <unistd.h>

#include <iostream>
#include <ostream>
#include <sstream>
using namespace LTXC;
using namespace LTXC::ExtItf;
/** @cond DONT_SHOW_ANONYMOUS_NAMESPACE */
namespace {
    Cosmos::PooledString _prologixControllerStr("USBGPIB");
    BusTypeControllerFactory<PrologixBusTypeController> PrologixBusTypeControllerFac(_prologixControllerStr.cString());
    const std::string separator("_-_");
    const std::string cnt6DeviceDir("/dev/serial/by-id");
    const std::string prologixIdC6("usb-Prologix_Prologix_GPIB-USB_Controller");
    const int MAX_GPIB_ADDR(31);
    const std::vector<std::string> AllowedTypes { "USBGPIB" };

}
/** @endcond */
const std::vector<std::string> PrologixBusTypeController::getNames() const { return AllowedTypes; }
const int PrologixBusTypeController::minAddress() const { return 0; }
const int PrologixBusTypeController::maxAddress() const { return MAX_GPIB_ADDR; }

PrologixBusTypeController::PrologixBusTypeController() : BusTypeController(_prologixControllerStr.cString())
                                                                   , _probeDone(false) {
    probe();  // see if any USB-GPIB adapter is connected
}

PrologixBusTypeController::~PrologixBusTypeController() {
    for (auto fileDesItr : _usedFileDescriptors)
        close(fileDesItr);
}

// Checks to see if address is within the accepted range
bool PrologixBusTypeController::isValidAddress(const int addr) const {
	return (addr >= minAddress()) && (addr <= maxAddress());
}

bool PrologixBusTypeController::probe() {
    if (_probeDone) return _busInstances.size() > 0;
    
    Cosmos::DirectoryTree dTreeC6(cnt6DeviceDir);

    dTreeC6.searchAndFillTree("", "", false);
    std::vector<std::string> files;
    dTreeC6.getFiles(files);
    std::string findStr = prologixIdC6;
    bool found = lookForDevices(files, findStr);
    files.clear();
    return found;
}

int PrologixBusTypeController::startSerialPort(const std::string &port) {
    int result = -1;
    int serialPort(open(port.c_str(), O_RDWR | O_NOCTTY | O_NONBLOCK | O_NDELAY));

    if (serialPort > -1) {
        result = serialPort;
    }
    
    return result;
}

void PrologixBusTypeController::findInstances(BusInstanceTable &busInstances) {
    if (!_probeDone) probe();
    busInstances.clear();
    busInstances = _busInstances;
}

std::string PrologixBusTypeController::getNewInstanceName(int fileDes) {
    std::ostringstream uniqueName;
    uniqueName << getName();
    uniqueName << "_";
    uniqueName << fileDes;
    return uniqueName.str();
}

// Look for an available device and create an Instance if found
bool PrologixBusTypeController::lookForDevices(const std::vector<std::string> &files, const std::string &findStr) {
    bool found(false);
    for (auto fItr(files.begin()); fItr != files.end(); ++fItr) {
        std::string port("/dev/");
        Cosmos::FileUtil::NameParts parts(*fItr);
        std::string devName(parts.fileName().c_str());
        if (devName.find(findStr) == std::string::npos) continue;
        int fileDesNum(-1);
        std::string fullName(*fItr);
        const int bufSize = 256;
        char buf[bufSize];
        int nread = readlink(fullName.c_str(), buf, bufSize);
        if (nread <= 0) continue;
        buf[(nread == bufSize) ? (nread - 1) : nread] = '\0';
        std::string finalPartsStr(buf);
        Cosmos::FileUtil::NameParts finalParts(finalPartsStr);
        port.append(finalParts.fileName());
        if ((fileDesNum = startSerialPort(port)) > -1) {
            //create BusInstance
            std::string newInstanceName(getNewInstanceName(fileDesNum));
            _instanceNames.push_back(newInstanceName);
            std::shared_ptr<PrologixInstanceController> prologixInstance(new PrologixInstanceController(*this, _instanceNames.back(), getName(), fileDesNum, finalParts.fileName()));
            _instanceTable[newInstanceName] = prologixInstance;
            _busInstances.push_back(prologixInstance);
            _usedFileDescriptors.push_back(fileDesNum);
            found = true;
        }
    }
    return found;
}
