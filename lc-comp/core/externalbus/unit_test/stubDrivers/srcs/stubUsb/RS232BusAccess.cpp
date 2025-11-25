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
#include <sstream>
#include <algorithm>
#define __STDC_FORMAT_MACROS
#include <inttypes.h>

using namespace LTXC;
using namespace LTXC::ExtItf;
namespace {
    struct valueVerify {
        std::string type;
        int64_t min;
        int64_t max;
        int64_t defValue;
        std::string defStr;
        const std::vector<int64_t> vals;
        valueVerify(const std::string &vType, const int64_t vMin, const int64_t vMax, const int64_t vDefValue) :
         type(vType), min(vMin), max(vMax), defValue(vDefValue), defStr(""), vals() {};
        valueVerify(const std::string &vType, const std::string &vDefStr) :
         type(vType), min(0), max(0), defValue(0), defStr(vDefStr), vals() {};
        valueVerify(const std::string &vType, const std::vector<int64_t> &validVals, const int64_t vDefValue) :
         type(vType), min(0), max(0), defValue(vDefValue), vals(validVals), defStr("") {};
    };
    const std::string _termination("Termination");
    const std::string _termination_type("string");
    const std::string _termination_def_str("");
    valueVerify termVerify(_termination_type, _termination_def_str);
    
    const std::string _baud("BAUD");
    const std::string _baud_type("int");
    const std::vector<int64_t> _baud_validVals { 110, 300, 600, 1200, 2400, 4800, 9600, 19200, 38400, 57600, 115200 };
    const int64_t _baud_def(9600);
    #define DEFAULT_BAUD 9600
    const std::string _baud_def_str("9600");
    valueVerify baudVerify(_baud_type, _baud_validVals, _baud_def);
    
    const std::string _dataSize("DataSize");
    const std::string _dataSize_type("int");
    const int64_t _dataSize_min(5);
    const int64_t _dataSize_max(8);
    const int64_t _dataSize_def(8);
    const std::string _dataSize_def_str("8");
    valueVerify dataSizeVerify(_dataSize_type, _dataSize_min, _dataSize_max, _dataSize_def);

    const std::string _parity("Parity");
    const std::string _parity_type("int");
    const std::vector<int64_t> _parity_validVals { 0, 1, (1 | 2) };
    const int64_t _parity_def(0);
    const std::string _parity_def_str("0");
    valueVerify parityVerify(_parity_type, _parity_validVals, _parity_def);

    const std::string _stopBits("Stop Bits");
    const std::string _stopBits_type("int");
    const std::vector<int64_t> _stopBits_validVals { 0, 3 };
    const int64_t _stopBits_def(0);
    const std::string _stopBits_def_str("0");
    valueVerify stopBitsVerify(_stopBits_type, _stopBits_validVals, _stopBits_def);

    const std::string _rtsCts("RTS CTS");
    const std::string _rtsCts_type("int64_t");
    const std::vector<int64_t> _rtsCts_validVals { 0, 4 };
    const int64_t _rtsCts_def(0);
    const std::string _rtsCts_def_str("0");
    valueVerify rtsCtsVerify(_rtsCts_type, _rtsCts_validVals, _rtsCts_def);

    const std::string _hangUpClear("HUPCL");
    const std::string _hangUpClear_type("int");
    const std::vector<int64_t> _hangUpClear_validVals { 0, 5 };
    const int64_t _hangUpClear_def(0);
    const std::string _hangUpClear_def_str("0");
    valueVerify hangUpClearVerify(_hangUpClear_type, _hangUpClear_validVals, _hangUpClear_def);
    
    const std::string _receiver("CREAD");
    const std::string _receiver_type("int");
    const std::vector<int64_t> _receiver_validVals { 0, 6 };
    const int64_t _receiver_def(6);
    const std::string _receiver_def_str("6");
    valueVerify receiverVerify(_receiver_type, _receiver_validVals, _receiver_def);

    const std::string _canon("ICANON");
    const std::string _canon_type("int");
    const std::vector<int64_t> _canon_validVals { 0, 7 };
    const int64_t _canon_def(7);
    const std::string _canon_def_str("7");
    valueVerify canonVerify(_canon_type, _canon_validVals, _canon_def);

    const std::string _local("CLOCAL");
    const std::string _local_type("int");
    const std::vector<int64_t> _local_validVals { 0, 8 };
    const int64_t _local_def(8);
    const std::string _local_def_str("8");
    valueVerify localVerify(_local_type, _local_validVals, _local_def);

    const std::string _ignoreCR("IGNCR");
    const std::string _ignoreCR_type("int");
    const std::vector<int64_t> _ignoreCR_validVals { 0, 9 };
    const int64_t _ignoreCR_def(0);
    const std::string _ignoreCR_def_str("0");
    valueVerify ignoreCRVerify(_ignoreCR_type, _ignoreCR_validVals, _ignoreCR_def);

    std::map<std::string, valueVerify> values =
    {
        {_termination, termVerify},
        {_baud, baudVerify},
        {_dataSize, dataSizeVerify},
        {_parity, parityVerify},
        {_stopBits, stopBitsVerify},
        {_rtsCts, rtsCtsVerify},
        {_hangUpClear, hangUpClearVerify},
        {_receiver, receiverVerify},
        {_canon, canonVerify},
        {_local, localVerify},
        {_ignoreCR, ignoreCRVerify}
    };
    const char LF(0x0A);
    const char CR(0x0D);
    
    configItem terminationItem {_termination, _termination_type, _termination_def_str};
    configItem baudItem {_baud, _baud_type, _baud_def_str};
    configItem dataSizeItem {_dataSize, _dataSize_type, _dataSize_def_str};
    configItem parityItem {_parity, _parity_type, _parity_def_str};
    configItem stopBitsItem {_stopBits, _stopBits_type, _stopBits_def_str};
    configItem rtsCtsVerifyItem {_rtsCts, _rtsCts_type, _rtsCts_def_str};
    configItem hangUpClearVerifyItem {_hangUpClear, _hangUpClear_type, _hangUpClear_def_str};
    configItem receiverVerifyItem {_receiver, _receiver_type, _receiver_def_str};
    configItem canonVerifyItem {_canon, _canon_type, _canon_def_str};
    configItem localVerifyItem {_local, _local_type, _local_def_str};
    configItem ignoreCRVerifyItem {_ignoreCR, _ignoreCR_type, _ignoreCR_def_str};
    BusConfigList configCache {{ terminationItem, baudItem, dataSizeItem, parityItem, stopBitsItem, rtsCtsVerifyItem, hangUpClearVerifyItem, receiverVerifyItem, canonVerifyItem, localVerifyItem, ignoreCRVerifyItem }};

}

RS232BusAccess::RS232BusAccess(RS232InstanceController &busInstance, const int fileDescriptor) : BusAccess(busInstance, configCache), _fileDes(fileDescriptor)
{
    {
        Cosmos::Mutex::Lock lock(getBusInstance().getMutex());
        getBusInstance().setConfigList(configCache);
        updateHwConfig(true, true);
    }
}

bool RS232BusAccess::hasPort(const int port) { 
    return (_fileDes == port) ? true : ((port == -1) ? true : false);
}

bool RS232BusAccess::isValidItem(const configItem &config) {
    std::map<std::string, valueVerify>::const_iterator verifyItr = values.find(config.setting);
    if (verifyItr == values.end()) return false;
    valueVerify thisSetting = verifyItr->second;

    if(thisSetting.type.compare(config.valueType) != 0) return false;
    // could have a vector of valid settings, be a string (no validation applicable), or int with min/max
    // case 1: vector of acceptable values
    if (thisSetting.vals.size() > 0) {
        const int64_t confValue(std::stol(config.value));
        auto valsItr = std::find(thisSetting.vals.cbegin(), thisSetting.vals.cend(), confValue);
        return valsItr != thisSetting.vals.cend();
    }
    
    // case 2: both are strings, no further validation possible
    if (thisSetting.type.compare("string") == 0) return true;

    
    // case 3: int min/max comparison
    int64_t value = std::stoi(config.value);
    if ((value > thisSetting.max) || (value < thisSetting.min)) return false;

    return true;
}

bool RS232BusAccess::isValid(const BusConfigList &config) {
    bool retVal(true);
    if (config.size() != _configCache.size()) retVal = false;
    auto itrEnd(config.cend());
    for (auto itr = config.begin(); retVal && (itr != itrEnd); ++itr) {
        if (!isValidItem(*itr)) retVal = false;
    }
    return retVal;
}

bool RS232BusAccess::writeConfig(const configItem &config, bool verify) {
    bool result(true);
    int verification(-1);
    try {
        int value = std::stoi(config.value);
    } catch (...) { return false; }
   
    return result;
}
