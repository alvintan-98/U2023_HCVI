/*************************************************************************\
* (c) Copyright 2018 Ltx-Credence Inc, unpublished work.                  *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "GPIBInstanceController.h"
#include "cosmlib/exception/Exceptions.h"
#include <limits>
#include <sstream>
#include <math.h>
#include "valgrind/memcheck.h"

using namespace LTXC;
using namespace LTXC::ExtItf;

/** @cond DONT_SHOW_ANONYMOUS_NAMESPACE */
namespace {
    struct valueVerify {
        std::string type;
        int min;
        int max;
        int defValue;
        valueVerify(const std::string &vType, int vMin, int vMax, int vDefValue) :
         type(vType), min(vMin), max(vMax), defValue(vDefValue) {};
        valueVerify(const std::string &vType, int vDefValue) :
         type(vType), min(0), max(0), defValue(vDefValue) {};
    };
    // IbcPAD changes the primary address of the device
    const std::string _addr("IbcPAD");
    const std::string _addr_type("int");
    const int _addr_min(1);
    const int _addr_max(30);
    const int _addr_def(22);
    const std::string _addr_def_str("22");
    valueVerify addrVerify(_addr_type, _addr_min, _addr_max, _addr_def);
    
    // IbcTMO changes the timeout period of the board
    const std::string _IbcTMO("IbcTMO");
    const std::string _IbcTMO_type("int");
    const int _IbcTMO_min(0);
    const int _IbcTMO_max(17);
    const int _IbcTMO_def(11);
    const std::string _IbcTMO_def_str("11");
    valueVerify IbcTMOVerify(_IbcTMO_type, _IbcTMO_min, _IbcTMO_max, _IbcTMO_def);

    // IbcEOT enables('0') or disables('1') the assertion of the EOI line
    // at the end of write I/O operatations for the baord or device.
    const std::string _IbcEOT("IbcEOT");
    const std::string _IbcEOT_type("int");
    const int _IbcEOT_min(std::numeric_limits<int>::min());
    const int _IbcEOT_max(std::numeric_limits<int>::max());
    const int _IbcEOT_def(1);
    const std::string _IbcEOT_def_str("1");
    valueVerify IbcEOTVerify(_IbcEOT_type, _IbcEOT_min, _IbcEOT_max, _IbcEOT_def);

    // ('0') no unncessary re-addressing is performed between device-level read or write
    // ('1') addressing is always performed before a device-level read or write
    const std::string _IbcREADDR("IbcREADDR");
    const std::string _IbcREADDR_type("int");
    const int _IbcREADDR_min(0);
    const int _IbcREADDR_max(1);
    const int _IbcREADDR_def(0);
    const std::string _IbcREADDR_def_str("0");
    valueVerify IbcREADDRVerify(_IbcREADDR_type, _IbcREADDR_min, _IbcREADDR_max, _IbcREADDR_def);

    // Sets the length of time the driver waits for a serial poll response byte when polling
    const std::string _IbcSPollTime("IbcSPollTime");
    const std::string _IbcSPollTime_type("int");
    const int _IbcSPollTime_min(0);
    const int _IbcSPollTime_max(17);
    const int _IbcSPollTime_def(11);
    const std::string _IbcSPollTime_def_str("11"); // 1 second
    valueVerify IbcSPollTimeVerify(_IbcSPollTime_type, _IbcSPollTime_min, _IbcSPollTime_max, _IbcSPollTime_def);

    // ('0') does not send untalk and unlisten at the end of device-level read and write
    const std::string _IbcUnAddr("IbcUnAddr");
    const std::string _IbcUnAddr_type("int");
    const int _IbcUnAddr_min(std::numeric_limits<int>::min());
    const int _IbcUnAddr_max(std::numeric_limits<int>::max());
    const int _IbcUnAddr_def(0);
    const std::string _IbcUnAddr_def_str("0");
    valueVerify IbcUnAddrVerify(_IbcUnAddr_type, _IbcUnAddr_min, _IbcUnAddr_max, _IbcUnAddr_def);

    // ('0') ignore EOS character during read operations
    // ('1') terminate reads when the EOS character is read
    const std::string _IbcEOSrd("IbcEOSrd");
    const std::string _IbcEOSrd_type("int");
    const int _IbcEOSrd_min(0);
    const int _IbcEOSrd_max(0);
    const int _IbcEOSrd_def(0);
    const std::string _IbcEOSrd_def_str("0");
    valueVerify IbcEOSrdVerify(_IbcEOSrd_type, _IbcEOSrd_min, _IbcEOSrd_max, _IbcEOSrd_def);

    // ('0') do not assert the EOI line when the EOS character is sent during write operations
    // ('1') assert the EOI line when the EOS character is sent during write operations
    const std::string _IbcEOSwrt("IbcEOSwrt");
    const std::string _IbcEOSwrt_type("int");
    const int _IbcEOSwrt_min(0);
    const int _IbcEOSwrt_max(0);
    const int _IbcEOSwrt_def(0);
    const std::string _IbcEOSwrt_def_str("0");
    valueVerify IbcEOSwrtVerify(_IbcEOSwrt_type, _IbcEOSwrt_min, _IbcEOSwrt_max, _IbcEOSwrt_def);

    // ('0') use 7 bits for the EOS character comparison
    // ('1') use 8 bits for the EOS character comparison
    const std::string _IbcEOScmp("IbcEOScmp");
    const std::string _IbcEOScmp_type("int");
    const int _IbcEOScmp_min(0);
    const int _IbcEOScmp_max(0);
    const int _IbcEOScmp_def(0);
    const std::string _IbcEOScmp_def_str("0");
    valueVerify IbcEOScmpVerify(_IbcEOScmp_type, _IbcEOScmp_min, _IbcEOScmp_max, _IbcEOScmp_def);

    // Makes byte the new EOS character. 10 is \n (new line character).
    const std::string _IbcEOSchar("IbcEOSchar");
    const std::string _IbcEOSchar_type("int");
    const int _IbcEOSchar_min(0);
    const int _IbcEOSchar_max(255);
    const int _IbcEOSchar_def(10);
    const std::string _IbcEOSchar_def_str("10");
    valueVerify IbcEOScharVerify(_IbcEOSchar_type, _IbcEOSchar_min, _IbcEOSchar_max, _IbcEOSchar_def);

    std::map<std::string, valueVerify> values =
    {
        {_addr, addrVerify},
        {_IbcTMO, IbcTMOVerify},
        {_IbcEOT, IbcEOTVerify},
        {_IbcREADDR, IbcREADDRVerify},
        {_IbcSPollTime, IbcSPollTimeVerify},
        {_IbcUnAddr, IbcUnAddrVerify},
        {_IbcEOSrd, IbcEOSrdVerify},
        {_IbcEOSwrt, IbcEOSwrtVerify},
        {_IbcEOScmp, IbcEOScmpVerify},
        {_IbcEOSchar, IbcEOScharVerify}
    };
    const char LF(0x0A);
    const char CR(0x0D);
    
    configItem addrItem {_addr, _addr_type, _addr_def_str};
    configItem IbcTMOItem {_IbcTMO, _IbcTMO_type, _IbcTMO_def_str}; // 0 to 17, default 11
    configItem IbcEOTItem {_IbcEOT, _IbcEOT_type, _IbcEOT_def_str}; // default to 1(EOI enabled), 0 disables EOT
    configItem IbcREADDRItem {_IbcREADDR, _IbcREADDR_type, _IbcREADDR_def_str}; // default 0 (no readdressing before reads/writes), 1 readdresses device before reads and writes
    configItem IbcSPollTimeItem {_IbcSPollTime, _IbcSPollTime_type, _IbcSPollTime_def_str}; // default to 11, acceptable range is 0 - 17 (no timeout to 1000 seconds)
    configItem IbcUnAddrItem {_IbcUnAddr, _IbcUnAddr_type, _IbcUnAddr_def_str}; // default to not unaddressing (0), non-zero enables unaddressing
    configItem IbcEOSrdItem {_IbcEOSrd, _IbcEOSrd_type, _IbcEOSrd_def_str};
    configItem IbcEOSwrtItem {_IbcEOSwrt, _IbcEOSwrt_type, _IbcEOSwrt_def_str};
    configItem IbcEOScmpItem {_IbcEOScmp, _IbcEOScmp_type, _IbcEOScmp_def_str};
    configItem IbcEOScharItem {_IbcEOSchar, _IbcEOSchar_type, _IbcEOSchar_def_str};
    BusConfigList configCache {{ addrItem, IbcTMOItem, IbcEOTItem, IbcREADDRItem, IbcSPollTimeItem, IbcUnAddrItem/*, IbcEOSrdItem*/, IbcEOSwrtItem, IbcEOScmpItem, IbcEOScharItem }};

    std::map<const std::string, const int> settingToIntMap { {_addr, IbcPAD}
                                                           , {_IbcTMO, IbcTMO}
                                                           , {_IbcEOT, IbcEOT}
                                                           , {_IbcREADDR, IbcREADDR}
                                                           , {_IbcSPollTime, IbcSPollTime}
                                                           , {_IbcUnAddr, IbcUnAddr}
                                                           , {_IbcEOSrd, IbcEOSrd}
                                                           , {_IbcEOSwrt, IbcEOSwrt}
                                                           , {_IbcEOScmp, IbcEOScmp}
                                                           , {_IbcEOSchar, IbcEOSchar}
                                                           };

}
/** @endcond */

GPIBBusAccess::GPIBBusAccess(GPIBInstanceController &busInstance, const int addr, const int boardIndex, const int devHandle) : BusAccess(busInstance, configCache) , _boardID(boardIndex), _devHandle(devHandle)
{
    clearBoard();
    getBusInstance().setConfigList(configCache);
    setGPIBAddress(addr);
    updateHwConfig(true, true);
}

GPIBBusAccess::~GPIBBusAccess() {
}

void GPIBBusAccess::setOnline(bool online) const {
    ibonl(_boardID, online ? 1 : 0);
}

bool GPIBBusAccess::setGPIBAddress(const int addr) {
    bool retVal(false);
    int configNum(0);
    auto econfigItr(_configCache.end());
    for (auto configItr(_configCache.begin()); !retVal && (configItr != econfigItr); ++configItr) {
        if ((*configItr).setting.compare(_addr) == 0) {
            std::string addrStr("");
            std::ostringstream addrStream;
            addrStream << addr;
            addrStr = addrStream.str();
            configItem newAddrSetting { _addr, _addr_type, addrStr };
            if (isValidItem(newAddrSetting)) {
                (*configItr).value = addrStr;
                retVal = true;
            }
            break;
        }
    }
    return retVal;
}

void GPIBBusAccess::clearBoard() const {
    SendIFC(_boardID);
}

unsigned int GPIBBusAccess::threadStatus() const {
    unsigned int status = ThreadIbsta();
    VALGRIND_MAKE_MEM_DEFINED((void*)&status, sizeof(unsigned int));
    return status;
}

// Checks the validity of a specific config setting
bool GPIBBusAccess::isValidItem(const configItem &config) {
    std::map<std::string, valueVerify>::const_iterator verifyItr = values.find(config.setting);
    if (verifyItr == values.end()) return false;
    valueVerify thisSetting = verifyItr->second;

    if(thisSetting.type.compare(config.valueType) != 0) return false;
    
    if (thisSetting.type.compare("int") == 0) {
        try {
            int value = std::stoi(config.value);
            if ((value > thisSetting.max) || (value < thisSetting.min)) return false;
        } catch (std::exception &e) { std::cout<<e.what()<<": invalid conversion or value \""<<config.value<<"\" for setting \""<<config.setting<<"\""<<std::endl; }
    } else {
        return false;
    }
    return true;
}

// Checks the validity of all config settings
bool GPIBBusAccess::isValid(const BusConfigList &config) {
    bool retVal(true);
    if (config.size() != _configCache.size()) retVal = false;
    auto itrEnd(config.cend());
    for (auto itr = config.begin(); retVal && (itr != itrEnd); ++itr) {
        if (!isValidItem(*itr)) {
            retVal = false;
            std::cout<<"invalid config value for setting "<<(*itr).setting<<": value "<<(*itr).value<<std::endl;
        } 
    }
    return retVal;
}

bool GPIBBusAccess::writeConfig(const configItem &config, bool verify) {
    bool result(false);
    int value(-1), verification(-1);
    int settingNumber(-1);
    auto settingNumberItr(settingToIntMap.find(config.setting));
    if (settingNumberItr == settingToIntMap.end()) return false;
    settingNumber = settingNumberItr->second;
    static bool failSeen(false);
    static bool askFailSeen(false);
    static int errorCount(0);
    unsigned int ibresult(0);
    if (config.valueType.compare("int") == 0) {
        try {
            value = std::stoi(config.value);
        } catch (std::exception &e) {
                          std::cout<<e.what()<<": invalid conversion or value \""<<config.value<<"\" for setting \""<<config.setting<<"\""<<std::endl;
                          return false;
        }
    }
    std::string strSetting = settingNumberItr->first;
    unsigned int ibconfigReturnVal(ibconfig(_devHandle, settingNumber, value)); 
    if (!verify) return true;
    ibresult = ThreadIberr();
    if (!failSeen) { if ((ibconfigReturnVal & GPIB_ERR) && ibresult) {
                         std::cout<<"error "<<ibresult<<" with setting number "<<settingNumber<<" to "<<value<<" "<<strSetting<<" "<<_devHandle<<std::endl;
                         failSeen = true;
                     }
                   }
    unsigned int ibaskRetVal(ibask(_devHandle, settingNumber, &verification));
    ibresult = ThreadIberr();
    if (!askFailSeen && (ibaskRetVal & GPIB_ERR) && ibresult) { askFailSeen = true; std::cout<<"verification error with setting number "<<settingNumber<<" to "<<value<<" for device handle "<<_devHandle<<std::endl; }
    if (verification == value) { result = true; }
    else {
        std::stringstream errorStream;
        errorStream<<"Setting:"<<config.setting<<" did not hold. Configuration will be reverted to defaults";
        COSMOS_THROW(Cosmos::IllegalState, "Configuration setting fault", errorStream.str());
    }
    return result;
}

unsigned int GPIBBusAccess::interfaceClear() const {
    return ibsic(_boardID);
}

int GPIBBusAccess::msToNiTimeIndex(double timeInMs) {
    int timeIndex(0);
    double indexedTimeOut(0.0);
    if (timeInMs == 0.0)
        timeIndex = 0;
    else {
        for (timeIndex=1;timeIndex<17;timeIndex++) {
            indexedTimeOut=pow(10.0,(double)(((timeIndex+1)/2)-6));
            if ((timeIndex%2)==0)
                indexedTimeOut *= 3.0;
            if (indexedTimeOut >= timeInMs)
                break;
        }
    }
    return timeIndex;
}

void GPIBBusAccess::remoteEnable(bool enable) {
    ibconfig(_boardID, IbcSRE, enable ? 1 : 0);
}
