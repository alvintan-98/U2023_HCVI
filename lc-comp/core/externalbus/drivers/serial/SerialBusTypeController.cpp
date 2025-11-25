/*************************************************************************\
* (c) Copyright 2018 Ltx-Credence Inc, unpublished work.                  *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "SerialBusTypeController.h"
#include "SerialInstanceController.h"
#include "externalbus/BusTypeControllerFact.h"

#include <dirent.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <linux/usb/tmc.h>
#include <sstream>

using namespace LTXC;
using namespace LTXC::ExtItf;
/** @cond DONT_SHOW_ANONYMOUS_NAMESPACE */
namespace {
    Cosmos::PooledString _RS232ControllerStr("RS232,USB");
    BusTypeControllerFactory<SerialBusTypeController> RS232BusTypeControllerFac(_RS232ControllerStr.cString());
    const std::string _rs232("RS232");
    const std::string _usbTmc("USB-TMC");
    const int MAX_DEV_DIR_LENGTH(256);
    const std::string DEV_TTY_DIR_STR("/dev/ttyS");
    const std::string DEV_USBTMC_DIR_STR("/dev/usbtmc");
    const int MAX_SERIAL_DEVICES(50);
    const std::vector<std::string> AllowedTypes { "RS232","USB"};
}
/** @endcond */
const std::vector<std::string> SerialBusTypeController::getNames() const { return AllowedTypes; }
const int SerialBusTypeController::minAddress() const { return 0; }
const int SerialBusTypeController::maxAddress() const { return MAX_SERIAL_DEVICES; }
bool SerialBusTypeController::isValidAddress(const int addr) const { return (addr <= maxAddress()) && (addr >= minAddress()); }


SerialBusTypeController
            ::SerialBusTypeController()
            : BusTypeController(_RS232ControllerStr.cString())
            , _probeDone(false) {
    probe();

}

SerialBusTypeController::~SerialBusTypeController() {
    for (auto fileDesItr : _usedFileDescriptors)
        close(fileDesItr);
}

void SerialBusTypeController::findInstances(BusInstanceTable &busInstances) {
    if (!_probeDone) probe();
    busInstances.clear();
    busInstances = _busInstances;
}

// look for RS232 ports, add instances for each one
bool SerialBusTypeController::probe() {
    int fileDescriptor(-1);
    if (_probeDone) return _busInstances.size() > 0;
    std::vector<int> serialFileDescriptors, usbTmcFileDescriptors;
    findAllPorts(serialFileDescriptors, usbTmcFileDescriptors);
    for (std::vector<int>::const_iterator serItr = serialFileDescriptors.cbegin(); serItr != serialFileDescriptors.cend(); ++serItr)
        addCard(*serItr, _rs232);
    for (std::vector<int>::const_iterator usbTmcItr = usbTmcFileDescriptors.cbegin(); usbTmcItr != usbTmcFileDescriptors.cend(); ++usbTmcItr)
        addCard(*usbTmcItr, _usbTmc);
    _probeDone = true;
    return _busInstances.size() > 0;
}

void SerialBusTypeController::addCard(const int fileDescriptor, const std::string& type) {
    std::string newPortName(type);
    newPortName += std::to_string(fileDescriptor);
    _instanceNames.push_back(newPortName);
    std::shared_ptr<SerialInstanceController> instance(new SerialInstanceController(*this, _instanceNames.back(), type, fileDescriptor));
    _instanceTable[newPortName] = instance;
    _busInstances.push_back(instance);
}

void SerialBusTypeController::findAllPorts(std::vector<int> &serialFileDescriptors, std::vector<int> &usbTmcFileDescriptors) {
    findAllSerialPorts(serialFileDescriptors);
    findAllUSBTmcSerialPorts(usbTmcFileDescriptors);
}

void SerialBusTypeController::findAllSerialPorts(std::vector<int> &fileDescriptors) {
    bool success(false);
    int currentPort(-1);
    char devFile[MAX_DEV_DIR_LENGTH + 1];
    int fileDes(-1);
    do {
        std::stringstream ss;
        ss << DEV_TTY_DIR_STR;
        ss << ++currentPort;
        fileDes = open(ss.str().c_str(), O_RDWR | O_NOCTTY | O_NDELAY);
        if (fileDes < 0) {
            success = false;
        } else {
            fileDescriptors.push_back(fileDes);
            _usedFileDescriptors.push_back(fileDes);
        }
    } while (success);
}

void SerialBusTypeController::findAllUSBTmcSerialPorts(std::vector<int> &fileDescriptors) {
    char portName[MAX_DEV_DIR_LENGTH + 1];
    int usbFd(-1), port(-1);
    bool success(true);    
    
    // Init USB library and find USB busses
      libusb_context *usbContext; // Use local context to avod issues with other code
    libusb_init(&_usbContext);
    do {
        memset(portName, 0, MAX_DEV_DIR_LENGTH);
        snprintf(portName, MAX_DEV_DIR_LENGTH, "%s%d", DEV_USBTMC_DIR_STR.c_str(), ++port);

        usbFd = open(portName, O_RDWR);
        if (usbFd >= 0) 
        {        
            unsigned char tmcCap(0);
            bool stat = ioctl(usbFd, USBTMC_IOCTL_CLEAR, NULL);
            stat = ioctl(usbFd, USBTMC488_IOCTL_GET_CAPS, &tmcCap); // Works on C76, if return == 1 (fail) then we are on C72, just register them all
            if (stat || (tmcCap & USBTMC488_CAPABILITY_RL1)) // R&S NRP devices don't support this capability
            {
                fileDescriptors.push_back(usbFd);
                _usedFileDescriptors.push_back(usbFd);
            }
            else
                close(usbFd);
        }
        else success = false;
    } while (success);
    libusb_exit(_usbContext);
}
 
