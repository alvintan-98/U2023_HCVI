/*************************************************************************\
* (c) Copyright 2018 Ltx-Credence Inc, unpublished work.                  *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "RS232BusTypeController.h"
#include "RS232InstanceController.h"
#include "externalbus/BusTypeControllerFact.h"

#include <sstream>

using namespace LTXC;
using namespace LTXC::ExtItf;
namespace {
    const char *_RS232ControllerStr("stubUsb");
    BusTypeControllerFactory<RS232BusTypeController> RS232BusTypeControllerFac(_RS232ControllerStr);
    const std::string _rs232("Serial");
    const std::string _usbSerial("USB-Serial");
    const std::string _usbTmc("USB-TMC");
    const std::string USB_SERIAL_DIR("/dev/serial/by-id");
    const int MAX_DEV_DIR_LENGTH(256);
    const std::string DEV_TTY_DIR_STR("/dev/ttyS");
    const std::string DEV_USBTMC_DIR_STR("/dev/usbtmc");
    const std::string USB_SERIAL_ID("USB-Serial_Controller");
    const int MAX_SERIAL_DEVICES(3);
    const std::vector<std::string> AllowedTypes { "stubUsb" };
}

const std::vector<std::string> RS232BusTypeController::getNames() const { return AllowedTypes; }
const int RS232BusTypeController::minAddress() const { return 0; }
const int RS232BusTypeController::maxAddress() const { return MAX_SERIAL_DEVICES; }
bool RS232BusTypeController::isValidAddress(const int addr) const { return (addr <= maxAddress()) && (addr >= minAddress()); }


RS232BusTypeController::RS232BusTypeController()
                      : BusTypeController(_RS232ControllerStr)
                      , _probeDone(false) {
    probe();
}

RS232BusTypeController::~RS232BusTypeController() {
}

void
RS232BusTypeController::findInstances(BusInstanceTable &busInstances)
{
    if (!_probeDone) probe();
    busInstances.clear();
    busInstances = _busInstances;
}

bool RS232BusTypeController::isValid(const std::string &instanceName) {
   return _instanceTable.find(instanceName) != _instanceTable.end();
}

// look for RS232 ports, add instances for each one
bool RS232BusTypeController::probe() {
    int fileDescriptor(-1);
    if (_probeDone) return _busInstances.size() > 0;
    std::vector<int> serialFileDescriptors, usbSerialFileDescriptors, usbTmcFileDescriptors;
    findAllPorts(serialFileDescriptors, usbSerialFileDescriptors, usbTmcFileDescriptors);
    for (std::vector<int>::const_iterator serItr = serialFileDescriptors.cbegin(); serItr != serialFileDescriptors.cend(); ++serItr)
        addCard(*serItr, _rs232);
    for (std::vector<int>::const_iterator usbSerialItr = usbSerialFileDescriptors.cbegin(); usbSerialItr != usbSerialFileDescriptors.cend(); ++usbSerialItr)
        addCard(*usbSerialItr, _usbSerial);
    for (std::vector<int>::const_iterator usbTmcItr = usbTmcFileDescriptors.cbegin(); usbTmcItr != usbTmcFileDescriptors.cend(); ++usbTmcItr)
        addCard(*usbTmcItr, _usbTmc);
    _probeDone = true;
    return _busInstances.size() > 0;
}


void RS232BusTypeController::addCard(const int fileDescriptor, const std::string& type) {
    std::stringstream newPortName;
    newPortName << type << fileDescriptor;
    std::shared_ptr<RS232InstanceController> instance(new RS232InstanceController(*this, newPortName.str(), getName(), fileDescriptor));
    _instanceTable[newPortName.str()] = instance;
    _busInstances.push_back(instance);


}


void RS232BusTypeController::findAllPorts(std::vector<int> &serialFileDescriptors, std::vector<int> &usbSerialFileDescriptors, std::vector<int> &usbTmcFileDescriptors) {
    findAllSerialPorts(serialFileDescriptors);
    findAllUSBSerialPorts(usbSerialFileDescriptors);
    findAllUSBTmcSerialPorts(usbTmcFileDescriptors);
}

void RS232BusTypeController::findAllSerialPorts(std::vector<int> &fileDescriptors) {
    try { fileDescriptors.clear(); } catch (std::exception &e) {};
    fileDescriptors.push_back(5);
    fileDescriptors.push_back(6);
    fileDescriptors.push_back(32);

}

void RS232BusTypeController::findAllUSBSerialPorts(std::vector<int> &fileDescriptors) {
    try { fileDescriptors.clear(); } catch (std::exception &e) {};
    fileDescriptors.push_back(7);
    fileDescriptors.push_back(9);
    fileDescriptors.push_back(34);
}


void RS232BusTypeController::findAllUSBTmcSerialPorts(std::vector<int> &fileDescriptors) {
    try { fileDescriptors.clear(); } catch (std::exception &e) {};
    fileDescriptors.push_back(8);
    fileDescriptors.push_back(10);
    fileDescriptors.push_back(12);
}
