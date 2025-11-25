/*************************************************************************\
* (c) Copyright 2018 Ltx-Credence Inc, unpublished work.                  *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "SerialInstanceController.h"
#include <limits>
#include <sstream>
#include <unistd.h>
#include <algorithm>

#include <fcntl.h>

using namespace LTXC;
using namespace LTXC::ExtItf;
/** @cond DONT_SHOW_ANONYMOUS_NAMESPACE */
namespace {
    struct valueVerify {
        std::string type;
        int64_t min;
        int64_t max;
        int64_t defValue;
        int64_t bitPosition;
        std::string defStr;
        valueVerify(const std::string &vType, const int64_t vMin, const int64_t vMax, const int64_t vDefValue) :
         type(vType), min(vMin), max(vMax), defValue(vDefValue), defStr(""), bitPosition(0) {};
        valueVerify(const std::string &vType, const std::string &vDefStr) :
         type(vType), min(0), max(0), defValue(0), defStr(vDefStr), bitPosition(0) {};
        valueVerify(const std::string &vType, const int64_t vDefValue, int64_t bitPos = 0) :
         type(vType), min(0), max(0), defValue(vDefValue), bitPosition(bitPos), defStr("") {};
    };
    const std::string _termination("Termination");
    const std::string _termination_type("string");
    const std::string _termination_def_str("\n");
    valueVerify termVerify(_termination_type, _termination_def_str);
    
    const std::string _timeout("Timeout");
    const std::string _timeout_type("int");
    const int64_t _timeout_def(5000);
    const int64_t _timeout_min(300);
    const int64_t _timeout_max(500000);
    const std::string _timeout_def_str("5000");
    valueVerify timeoutVerify(_timeout_type, _timeout_min, _timeout_max, _timeout_def);

    std::map<std::string, valueVerify> values =
    {
        {_termination, termVerify},
        {_timeout, timeoutVerify},
    };
    const char LF(0x0A);
    const char CR(0x0D);
    
    configItem terminationItem {_termination, _termination_type, _termination_def_str};
    configItem timeoutItem {_timeout, _timeout_type, _timeout_def_str};

    BusConfigList rs232_configCache {{ terminationItem, timeoutItem }};
    BusConfigList usb_configCache {{ timeoutItem }};

}
/** @endcond */

SerialBusAccess::SerialBusAccess(SerialInstanceController &busInstance, const int fileDescriptor) : BusAccess(busInstance
                                                                                                             , (busInstance.getDevName().compare("RS232") == 0) ? rs232_configCache : usb_configCache)
                                                                                                             , _fileDes(fileDescriptor)
                                                                                                             , m_timeout(_timeout_def)
                                                                                                             , m_initialSettings({0, 0, 0, 0, 0})
{
    drain();
    saveTerminalSettings();

    {
        Cosmos::Mutex::Lock lock(getBusInstance().getMutex());
        getBusInstance().setConfigList(_configCache);
        updateHwConfig(true, true);
    }
}

SerialBusAccess::~SerialBusAccess() {
    if (_fileDes > 0) {
        drain();
        flush(TCIOFLUSH);
        restore();
        close(_fileDes);
    }
}

void SerialBusAccess::saveTerminalSettings() {
    struct termios tmp_termios {0, 0, 0, 0, 0};
    tcgetattr(_fileDes, &m_initialSettings);

		tcgetattr(_fileDes,&tmp_termios);
		tmp_termios.c_cflag = CS8 | CREAD | CLOCAL | HUPCL | CSTOPB;
		tmp_termios.c_lflag = ICANON;
		tmp_termios.c_iflag |= IGNCR;
		cfsetospeed(&tmp_termios,B9600);
		int tcsetstat = tcsetattr(_fileDes, TCSAFLUSH, &tmp_termios);
}

void SerialBusAccess::restore() {
    tcsetattr(_fileDes, TCSAFLUSH, &m_initialSettings);
}

void SerialBusAccess::drain() const {
    tcdrain(_fileDes);
}

int SerialBusAccess::flush(const int flags) const {
    if (_fileDes > 0) return tcflush(_fileDes, flags);
    else {
        std::cout<<"invalid file descriptor in flush"<<std::endl;
        return -1;
    } 
}

bool SerialBusAccess::isValidItem(const configItem &config) {
    std::map<std::string, valueVerify>::const_iterator verifyItr = values.find(config.setting);
    if (verifyItr == values.end()) return false;
    valueVerify thisSetting = verifyItr->second;

    if(thisSetting.type.compare(config.valueType) != 0) return false;

    // both are strings
    if (thisSetting.type.compare("string") == 0) return true;

    // check if type is int
    if (thisSetting.type.compare("int") != 0) return false;
    // int min/max comparison
    int64_t value = std::stoi(config.value);
    if ((value > thisSetting.max) || (value < thisSetting.min)) return false;

    return true;
}

bool SerialBusAccess::isValid(const BusConfigList &config) {
    bool retVal(true);
    if (config.size() != _configCache.size()) retVal = false;
    auto itrEnd(config.cend());
    for (auto itr = config.begin(); retVal && (itr != itrEnd); ++itr) {
        if (!isValidItem(*itr)) retVal = false;
    }
    return retVal;
}

bool SerialBusAccess::writeConfig(const configItem &config, bool verify) {
    int value(-1);

    if (config.valueType.compare("string") == 0) {
        if (config.setting.compare("Termination") == 0) {
            m_termination = config.value;
            return true;
        }
    }
    try {
        value = std::stoi(config.value);
    } catch (...) { std::cout<<"stoi exception in writeConfig"<<std::endl; return false; }

    if (config.setting.compare(_timeout) == 0) {
        m_timeout = value;
        return true; 
    }

    return true;
}
