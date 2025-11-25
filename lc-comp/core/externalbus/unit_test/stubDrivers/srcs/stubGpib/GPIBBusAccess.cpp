/*************************************************************************\
* (c) Copyright 2018 Ltx-Credence Inc, unpublished work.                  *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "GPIBBusAccess.h"
#include "GPIBInstanceController.h"
#include <limits>
#include <sstream>

using namespace LTXC;
using namespace LTXC::ExtItf;
namespace {
    struct valueVerify {
        std::string type;
        int min;
        int max;
        int defValue;
        valueVerify(const std::string &vType, int vMin, int vMax, int vDefValue) :
         type(vType), min(vMin), max(vMax), defValue(vDefValue) {}; 
    };
    const std::string _addr("IbcPAD");
    const std::string _addr_type("int");
    const int _addr_min(0);
    const int _addr_max(30);
    const int _addr_def(5);
    const std::string _addr_def_str("5");
    valueVerify addrVerify(_addr_type, _addr_min, _addr_max, _addr_def);
    
    const std::string _IbcSC("IbcSC");
    const std::string _IbcSC_type("int");
    const int _IbcSC_min(std::numeric_limits<int>::min());
    const int _IbcSC_max(std::numeric_limits<int>::max());
    const int _IbcSC_def(1);
    const std::string _IbcSC_def_str("1");
    valueVerify IbcSCVerify(_IbcSC_type, _IbcSC_min, _IbcSC_max, _IbcSC_def);
    
    const std::string _IbcSRE("IbcSRE");
    const std::string _IbcSRE_type("int");
    const int _IbcSRE_min(0);
    const int _IbcSRE_max(1);
    const int _IbcSRE_def(0);
    const std::string _IbcSRE_def_str("0");
    valueVerify IbcSREVerify(_IbcSRE_type, _IbcSRE_min, _IbcSRE_max, _IbcSRE_def);

    const std::string _IbcTMO("IbcTMO");
    const std::string _IbcTMO_type("int");
    const int _IbcTMO_min(0);
    const int _IbcTMO_max(17);
    const int _IbcTMO_def(11);
    const std::string _IbcTMO_def_str("11");
    valueVerify IbcTMOVerify(_IbcTMO_type, _IbcTMO_min, _IbcTMO_max, _IbcTMO_def);

    const std::string _IbcAUTOPOLL("IbcAUTOPOLL");
    const std::string _IbcAUTOPOLL_type("int");
    const int _IbcAUTOPOLL_min(0);
    const int _IbcAUTOPOLL_max(1);
    const int _IbcAUTOPOLL_def(0);
    const std::string _IbcAUTOPOLL_def_str("0");
    valueVerify IbcAUTOPOLLVerify(_IbcAUTOPOLL_type, _IbcAUTOPOLL_min, _IbcAUTOPOLL_max, _IbcAUTOPOLL_def);
    
    const std::string _IbcDMA("IbcDMA");
    const std::string _IbcDMA_type("int");
    const int _IbcDMA_min(std::numeric_limits<int>::min());
    const int _IbcDMA_max(std::numeric_limits<int>::max());
    const int _IbcDMA_def(0);
    const std::string _IbcDMA_def_str("0");
    valueVerify IbcDMAVerify(_IbcDMA_type, _IbcDMA_min, _IbcDMA_max, _IbcDMA_def);

    const std::string _IbcHSCableLength("IbcHSCableLength");
    const std::string _IbcHSCableLength_type("int");
    const int _IbcHSCableLength_min(0);
    const int _IbcHSCableLength_max(15);
    const int _IbcHSCableLength_def(0);
    const std::string _IbcHSCableLength_def_str("0");
    valueVerify IbcHSCableLengthVerify(_IbcHSCableLength_type, _IbcHSCableLength_min, _IbcHSCableLength_max, _IbcHSCableLength_def);

    const std::string _IbcIRQ("IbcIRQ");
    const std::string _IbcIRQ_type("int");
    const int _IbcIRQ_min(std::numeric_limits<int>::min());
    const int _IbcIRQ_max(std::numeric_limits<int>::max());
    const int _IbcIRQ_def(0);
    const std::string _IbcIRQ_def_str("0");
    valueVerify IbcIRQVerify(_IbcIRQ_type, _IbcIRQ_min, _IbcIRQ_max, _IbcIRQ_def);
 
    const std::string _IbcSendLLO("IbcSendLLO");
    const std::string _IbcSendLLO_type("int");
    const int _IbcSendLLO_min(std::numeric_limits<int>::min());
    const int _IbcSendLLO_max(std::numeric_limits<int>::max());
    const int _IbcSendLLO_def(0);
    const std::string _IbcSendLLO_def_str("0");
    valueVerify IbcSendLLOVerify(_IbcSendLLO_type, _IbcSendLLO_min, _IbcSendLLO_max, _IbcSendLLO_def);

    const std::string _IbcTIMING("IbcTIMING");
    const std::string _IbcTIMING_type("int");
    const int _IbcTIMING_min(1);
    const int _IbcTIMING_max(3);
    const int _IbcTIMING_def(1);
    const std::string _IbcTIMING_def_str("1");
    valueVerify IbcTIMINGVerify(_IbcTIMING_type, _IbcTIMING_min, _IbcTIMING_max, _IbcTIMING_def);

    const std::string _IbcEOT("IbcEOT");
    const std::string _IbcEOT_type("int");
    const int _IbcEOT_min(0);
    const int _IbcEOT_max(1);
    const int _IbcEOT_def(1);
    const std::string _IbcEOT_def_str("1");
    valueVerify IbcEOTVerify(_IbcEOT_type, _IbcEOT_min, _IbcEOT_max, _IbcEOT_def);

    const std::string _IbcREADDR("IbcREADDR");
    const std::string _IbcREADDR_type("int");
    const int _IbcREADDR_min(0);
    const int _IbcREADDR_max(1);
    const int _IbcREADDR_def(0);
    const std::string _IbcREADDR_def_str("0");
    valueVerify IbcREADDRVerify(_IbcREADDR_type, _IbcREADDR_min, _IbcREADDR_max, _IbcREADDR_def);

    const std::string _IbcSPollTime("IbcSPollTime");
    const std::string _IbcSPollTime_type("int");
    const int _IbcSPollTime_min(0);
    const int _IbcSPollTime_max(17);
    const int _IbcSPollTime_def(11);
    const std::string _IbcSPollTime_def_str("11");
    valueVerify IbcSPollTimeVerify(_IbcSPollTime_type, _IbcSPollTime_min, _IbcSPollTime_max, _IbcSPollTime_def);

    const std::string _IbcUnAddr("IbcUnAddr");
    const std::string _IbcUnAddr_type("int");
    const int _IbcUnAddr_min(std::numeric_limits<int>::min());
    const int _IbcUnAddr_max(std::numeric_limits<int>::max());
    const int _IbcUnAddr_def(0);
    const std::string _IbcUnAddr_def_str("0");
    valueVerify IbcUnAddrVerify(_IbcUnAddr_type, _IbcUnAddr_min, _IbcUnAddr_max, _IbcUnAddr_def);

    std::map<std::string, valueVerify> values =
    {
        {_addr, addrVerify},
        {_IbcSC, IbcSCVerify},
        {_IbcSRE, IbcSREVerify},
        {_IbcTMO, IbcTMOVerify},
        {_IbcAUTOPOLL, IbcAUTOPOLLVerify},
        {_IbcDMA, IbcDMAVerify},
        {_IbcHSCableLength, IbcHSCableLengthVerify},
        {_IbcIRQ, IbcIRQVerify},
        {_IbcSendLLO, IbcSendLLOVerify},
        {_IbcTIMING, IbcTIMINGVerify},
        {_IbcEOT, IbcEOTVerify},
        {_IbcREADDR, IbcREADDRVerify},
        {_IbcSPollTime, IbcSPollTimeVerify},
        {_IbcUnAddr, IbcUnAddrVerify}
    };
    const char LF(0x0A);
    const char CR(0x0D);
    
    configItem addrItem {_addr, _addr_type, _addr_def_str};
    configItem IbcSCItem {_IbcSC, _IbcSC_type, _IbcSC_def_str}; // 0 for not system controller, otherwise system controller
    configItem IbcSREItem {_IbcSRE, _IbcSRE_type, _IbcSRE_def_str}; // 1 = assert remote enable line, default to 0
    configItem IbcTMOItem {_IbcTMO, _IbcTMO_type, _IbcTMO_def_str}; // 0 to 17, default 11
    configItem IbcAUTOPOLLItem {_IbcAUTOPOLL, _IbcAUTOPOLL_type, _IbcAUTOPOLL_def_str}; // 0 disables, 1 enables auto-polling (default to no auto-polling)
    configItem IbcDMAItem {_IbcDMA, _IbcDMA_type, _IbcDMA_def_str}; // 0 disables, non-zero enables DMA (default disabled)
    configItem IbcHSCableLengthItem {_IbcHSCableLength, _IbcHSCableLength_type, _IbcHSCableLength_def_str}; // 0 - 15, non-zero is number of meters of cable length (default disabled)
    configItem IbcIRQItem {_IbcIRQ, _IbcIRQ_type, _IbcIRQ_def_str}; // 0 disable interrupts(default), non-zero enable interrupts
    configItem IbcSendLLOItem {_IbcSendLLO, _IbcSendLLO_type, _IbcSendLLO_def_str}; // default to not sending LLO (0), send LLO (non-zero)
    configItem IbcTIMINGItem {_IbcTIMING, _IbcTIMING_type, _IbcTIMING_def_str}; // default to 1(normal timing), 2 (high speed) and 3 (super high speed) also available
    configItem IbcEOTItem {_IbcEOT, _IbcEOT_type, _IbcEOT_def_str}; // default to 1(EOI enabled), 0 disables EOT
    configItem IbcREADDRItem {_IbcREADDR, _IbcREADDR_type, _IbcREADDR_def_str}; // default 0 (no readdressing before reads/writes), 1 readdresses device before reads and writes
    configItem IbcSPollTimeItem {_IbcSPollTime, _IbcSPollTime_type, _IbcSPollTime_def_str}; // default to 11, acceptable range is 0 - 17 (no timeout to 1000 seconds)
    configItem IbcUnAddrItem {_IbcUnAddr, _IbcUnAddr_type, _IbcUnAddr_def_str}; // default to not unaddressing (0), non-zero enables unaddressing
    BusConfigList configCache {{ addrItem, IbcSCItem, IbcSREItem, IbcTMOItem, IbcAUTOPOLLItem, IbcDMAItem, IbcHSCableLengthItem, IbcIRQItem, IbcSendLLOItem, IbcTIMINGItem, IbcEOTItem, IbcREADDRItem, IbcSPollTimeItem, IbcUnAddrItem }};

    std::map<const std::string, const int> settingToIntMap { {_addr, 1}
                                                           , {_IbcSC, 2}
                                                           , {_IbcSRE, 3}
                                                           , {_IbcTMO, 4}
                                                           , {_IbcAUTOPOLL, 5}
                                                           , {_IbcDMA, 6}
                                                           , {_IbcHSCableLength, 7}
                                                           , {_IbcIRQ, 8}
                                                           , {_IbcSendLLO, 9}
                                                           , {_IbcTIMING, 10}
                                                           , {_IbcEOT, 11}
                                                           , {_IbcREADDR, 12}
                                                           , {_IbcSPollTime, 13}
                                                           , {_IbcUnAddr, 14}
                                                           };

}

GPIBBusAccess::GPIBBusAccess(GPIBInstanceController &busInstance) : BusAccess(busInstance, configCache) , _boardID(busInstance.getBoardID())
{
    {
        Cosmos::Mutex::Lock lock(getBusInstance().getMutex());
        getBusInstance().setConfigList(configCache);
        updateHwConfig(true, true);
    }
}

bool GPIBBusAccess::isValidItem(const configItem &config) {
    std::map<std::string, valueVerify>::const_iterator verifyItr = values.find(config.setting);
    if (verifyItr == values.end()) return false;
    valueVerify thisSetting = verifyItr->second;
    if(thisSetting.type.compare(config.valueType) != 0) return false;

    int value = std::stoi(config.value);
    if ((value > thisSetting.max) || (value < thisSetting.min)) return false;
    return true;
}

bool GPIBBusAccess::isValid(const BusConfigList &config) {
    bool retVal(true);
    if (config.size() != _configCache.size()) retVal = false;
    auto itrEnd(config.cend());
    for (auto itr = config.begin(); retVal && (itr != itrEnd); ++itr) {
        if (!isValidItem(*itr)) retVal = false;
    }
    return retVal;
}

bool GPIBBusAccess::writeConfig(const configItem &config, bool verify) {
    bool result(false);
    try {
        int value = std::stoi(config.value);
    } catch (...) { return false; }
    int settingNumber(-1);
    auto settingNumberItr(settingToIntMap.find(config.setting));
    if (settingNumberItr == settingToIntMap.end()) return false;

    return true;
}
