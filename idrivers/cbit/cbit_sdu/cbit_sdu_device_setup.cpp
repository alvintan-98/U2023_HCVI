// *****************************************************************************
// cbit_sdu_device_setup.cpp
// This is the physical driver for the Device Setup support of the SDU cbit.
// *****************************************************************************

#include "UnisonDriver.h"
#include "dev/UTLDeviceSetupSupport.h"
#include "registers/SDU.h"
#include "phx_sdu/SDUGlobals.h"
#include "cbit_sdu.h"
#include "instrument_generic/generic/Instrument.h"
#include "testerbus/manager/ThreadInfo.h"                  // for ThreadInfo
#include "testerbus/manager/TesterBusIf.h"                 // for TesterBusIf
#include "UTL_OA_Profiler.h"
#include "UNO_DeviceSetupEnums.h"

using namespace LTXC;

namespace {
    utl_HWAttr sduHwAttr;

    class Indent {
        int level;
    public:
        Indent(int lvl) : level(lvl) { /* Intentionally left blank */ }
        friend std::ostream& operator<<(std::ostream& os, const Indent& obj) {
            for (int ii = 0; ii < obj.level; ++ii) {
                os << "    ";
            }
            return os;
        }
    };

    UTL_PROPERTY_BOOL_PM1D* prSduOpenClose;
}

class CBitSduDeviceSetupCache {
public:
    CBitSduDeviceSetupCache(const uint64_t uId) :
        cacheUniqueID(uId), 
        cacheGlobalTransactionCount(-1), 
        taskIndexList(), 
        rtvTaskIndexList(), 
        taskTransactionCountMap(), 
        bitMaskMap(),
        isDataValid(false),
        errorCxtInfo()
    {
        // Intentionally left blank.
    }
    virtual ~CBitSduDeviceSetupCache()
    {
        // Intentionally left blank.
    }

    uint64_t getGlobalTransactionCount() const;
    void setGlobalTransactionCount(uint64_t GlobalTransactionCount);
    void setDataValidStatus(bool status) 
    { 
        isDataValid = status;
        if (status)
            errorCxtInfo = "";
    }
    bool getDataValidStatus() const { return isDataValid; }
    std::string getErrorCxtInfo() const { return errorCxtInfo; }
    virtual void dump(int lvl = 0) const;
    virtual bool prepUpdate(const UTL_DeviceSetupStruct& dss);
    virtual void execute(const UTL_DeviceSetupStruct& dss);

private:
    uint64_t cacheUniqueID;
    uint64_t cacheGlobalTransactionCount;
    std::vector<int> taskIndexList;
    std::vector<int> rtvTaskIndexList;
    std::map<int, uint64_t> taskTransactionCountMap;
    std::map<int, std::map<unsigned, Cosmos::BitMask>> bitMaskMap;
    Core::Resource rtvResource;
    bool isDataValid;
    std::string errorCxtInfo;

    bool prepCaches(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task);
    void updateRtvCache(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task);
    void updateBitMaskCache(const int slot, const int channel, const DS_CBit cbit_data);

    CBitSduDeviceSetupCache(const CBitSduDeviceSetupCache&);            // No copy constructor
    CBitSduDeviceSetupCache& operator=(const CBitSduDeviceSetupCache&); // No assignment operator
};

uint64_t CBitSduDeviceSetupCache::getGlobalTransactionCount() const
{
    return cacheGlobalTransactionCount;
}

void CBitSduDeviceSetupCache::setGlobalTransactionCount(uint64_t GlobalTransactionCount)
{
    cacheGlobalTransactionCount = GlobalTransactionCount;
}

void CBitSduDeviceSetupCache::updateBitMaskCache(const int slot, const int channel, const DS_CBit cbit_data)
{
    int channelNum(channel);
    bool data;
    switch (cbit_data) {
        case DS_CBit::Open:
        {
            data = false;
            break;
        }
        case DS_CBit::Close:
        {
            data = true;
            break;
        }
        default:
        {
            data = false;
            break;
        }
    }

    if (channelNum < 16) {        
        data ? bitMaskMap[slot][SDU::SEG1::SDU::CBIT000_OUT] += channelNum : bitMaskMap[slot][SDU::SEG1::SDU::CBIT000_OUT] -= channelNum;
    }
    else if (channelNum < 32) {
        channelNum -= 16;
        data ? bitMaskMap[slot][SDU::SEG1::SDU::CBIT016_OUT] += channelNum : bitMaskMap[slot][SDU::SEG1::SDU::CBIT016_OUT] -= channelNum;
    }
    else if (channelNum < 48) {
        channelNum -= 32;
        data ? bitMaskMap[slot][SDU::SEG1::SDU::CBIT032_OUT] += channelNum : bitMaskMap[slot][SDU::SEG1::SDU::CBIT032_OUT] -= channelNum;
    }
    else if (channelNum < 64) {
        channelNum -= 48;
        data ? bitMaskMap[slot][SDU::SEG1::SDU::CBIT048_OUT] += channelNum : bitMaskMap[slot][SDU::SEG1::SDU::CBIT048_OUT] -= channelNum;
    }
    else if (channelNum < 80) {
        channelNum -= 64;
        data ? bitMaskMap[slot][SDU::SEG1::SDU::CBIT064_OUT] += channelNum : bitMaskMap[slot][SDU::SEG1::SDU::CBIT064_OUT] -= channelNum;
    }
    else if (channelNum < 96) {
        channelNum -= 80;
        data ? bitMaskMap[slot][SDU::SEG1::SDU::CBIT080_OUT] += channelNum : bitMaskMap[slot][SDU::SEG1::SDU::CBIT080_OUT] -= channelNum;
    }
    else if (channelNum < 112) {
        channelNum -= 96;
        data ? bitMaskMap[slot][SDU::SEG1::SDU::CBIT096_OUT] += channelNum : bitMaskMap[slot][SDU::SEG1::SDU::CBIT096_OUT] -= channelNum;
    }
    else if (channelNum < 128) {
        channelNum -= 112;
        data ? bitMaskMap[slot][SDU::SEG1::SDU::CBIT112_OUT] += channelNum : bitMaskMap[slot][SDU::SEG1::SDU::CBIT112_OUT] -= channelNum;
    }
    else {
        // cummulate invalid resources for error printout
    }
}

bool CBitSduDeviceSetupCache::prepCaches(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task)
{
    if (task.TaskEnum != UTL_DeviceSetupTaskEnum::CBit) {
        errorCxtInfo += task.CxtInfo + ", ";
        std::ostringstream stm;
        stm << UTL_PHX_HWTYPE_SDUCBIT << ": Invalid Device setup task detected in \'" << errorCxtInfo << "\'.\n";
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                        stm.str().c_str(),
                        task.Pins,
                        NO_SITES, static_cast<EnumS<UTL_DeviceSetupTaskEnum>>(task.TaskEnum), __FILE__, __LINE__);
        return false;
    }
    
    const BasicVar& value(task.Value);
    SV_TYPE the_type = value.GetType();
    SV_CONFIG the_config = value.GetConfig();
    if ((the_type != SV_ENUM) || ((the_config != SV_SCALAR_S) && (the_config != SV_SCALAR_M))) {
        errorCxtInfo += task.CxtInfo + ", ";
        std::ostringstream stm;
        stm << UTL_PHX_HWTYPE_SDUCBIT << ": Invalid unison variable type detected. Expected Type: SV_ENUM, Config: SC_SCALAR_S, SC_SCALAR_M for Task:" << task.CxtInfo << "\n"
            << "Value Type: " <<  the_type << "\n"
            << "Value Config: " <<  the_config << "\n";
        UTL_ReportError(UTL_ERR_TYPE_MISMATCH,
                        stm.str().c_str(),
                        task.Pins,
                        NO_SITES, value, __FILE__, __LINE__);
        return false;
    }

    const DSCBitM& val(static_cast<const DSCBitM&>(value));
    utl_IPinMLIter pinItr;
    utl_IREnumMIter ivalue(val, pinItr);
    for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
        const utl_PinSRec& pinSRec(*pinItr);
        const Core::ResourceItem& rsrcItem(pinSRec.GetTesterBusResourceItem());
        
        task.RtvFlag ? rtvResource += rsrcItem : rtvResource -= rsrcItem;
        const DS_CBit cbit_value(static_cast<const DS_CBit>(*ivalue));
        updateBitMaskCache(pinSRec.GetBoardSlot(), pinSRec.GetBoardChannel(), cbit_value);
    }
    return true;
}

bool CBitSduDeviceSetupCache::prepUpdate(const UTL_DeviceSetupStruct& dss)
{
    // Check global transaction count and process only Tasks with updated transaction count
    if (getGlobalTransactionCount() == dss.GlobalTransactionCount) return true;

    bool isDataValid(false);
    if (!taskIndexList.empty()) {
        for (int taskIndex : taskIndexList) {
            const UTL_DeviceSetupTask& task(dss.Tasks[taskIndex]);
            if (task.TransactionCount != taskTransactionCountMap[taskIndex]) {
                utl_IPinML iPins(UTL_GetInternalPinML(task.Pins));
                iPins.SetFilter(sduHwAttr);
                isDataValid = prepCaches(iPins, task);
                taskTransactionCountMap[taskIndex] = task.TransactionCount;
            }            
        }
    }
    else {
        int taskIndex(0);
        for (auto it = dss.Tasks.begin(); it != dss.Tasks.end(); ++it, ++taskIndex) {
            const UTL_DeviceSetupTask& task(*it);
            utl_IPinML iPins(UTL_GetInternalPinML(task.Pins));
            const utl_HWAttr& iPinsHwTypes(iPins.GetAllTypes());
            if (iPinsHwTypes.Contains(sduHwAttr)) {
                iPins.SetFilter(sduHwAttr);
                if (prepCaches(iPins, task)) {                
                    task.RtvFlag ? rtvTaskIndexList.push_back(taskIndex) : taskIndexList.push_back(taskIndex);
                    taskTransactionCountMap[taskIndex] = task.TransactionCount;
                    isDataValid = true;
                }
                else {
                    return false;
                }
            }
        }
    }

    setGlobalTransactionCount(dss.GlobalTransactionCount);
    return isDataValid;
}

void CBitSduDeviceSetupCache::execute(const UTL_DeviceSetupStruct& dss)
{
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    std::map<int, std::map<unsigned, Cosmos::BitMask>> activedSitesMask;

    auto nonRtvTaskItr(taskIndexList.begin());
    auto rtvTaskItr(rtvTaskIndexList.begin());
    bool isNonRtvTaskEnd(nonRtvTaskItr == taskIndexList.end());
    bool isRtvTaskEnd(rtvTaskItr == rtvTaskIndexList.end());
    do {
        int taskIndex;
        if (!isNonRtvTaskEnd) {
            taskIndex = *nonRtvTaskItr;
            ++nonRtvTaskItr;
            isNonRtvTaskEnd = (nonRtvTaskItr == taskIndexList.end());
        }
        else if (!isRtvTaskEnd) {
            taskIndex = *rtvTaskItr;
            ++rtvTaskItr;
            isRtvTaskEnd = (rtvTaskItr == rtvTaskIndexList.end());
        }
        else {
            break;
        }
        
        const UTL_DeviceSetupTask& task(dss.Tasks[taskIndex]);
        const DSCBitM& value(static_cast<const DSCBitM&>(task.Value));
        utl_IPinML iPins(UTL_GetInternalPinML(task.Pins));
        iPins.SetFilter(sduHwAttr);
        utl_IPinMLIter pinItr(iPins.Begin());
        utl_IREnumMIter iValue(value, pinItr);
        
        while (!pinItr.End()) {
            const utl_PinSRec& pinSRec(*pinItr);
            const int slot(pinSRec.GetBoardSlot());
            int channel(pinSRec.GetBoardChannel());
            
            if ((!task.RtvFlag) || (task.RtvFlag && rtvResource.contains(pinSRec.GetTesterBusResourceItem()))) {
                prSduOpenClose->SetCache(pinSRec.GetInstance(), *iValue);
            }

            if (channel < 16) {
                activedSitesMask[slot][SDU::SEG1::SDU::CBIT000_OUT] += channel;
                if (task.RtvFlag && rtvResource.contains(pinSRec.GetTesterBusResourceItem()))
                    *iValue ? bitMaskMap[slot][SDU::SEG1::SDU::CBIT000_OUT] += channel : bitMaskMap[slot][SDU::SEG1::SDU::CBIT000_OUT] -= channel;
            }
            else if (channel < 32) {
                channel -= 16;
                activedSitesMask[slot][SDU::SEG1::SDU::CBIT016_OUT] += channel;
                if (task.RtvFlag && rtvResource.contains(pinSRec.GetTesterBusResourceItem()))
                    *iValue ? bitMaskMap[slot][SDU::SEG1::SDU::CBIT016_OUT] += channel : bitMaskMap[slot][SDU::SEG1::SDU::CBIT016_OUT] -= channel;
            }
            else if (channel < 48) {
                channel -= 32;
                activedSitesMask[slot][SDU::SEG1::SDU::CBIT032_OUT] += channel;
                if (task.RtvFlag && rtvResource.contains(pinSRec.GetTesterBusResourceItem()))
                    *iValue ? bitMaskMap[slot][SDU::SEG1::SDU::CBIT032_OUT] += channel : bitMaskMap[slot][SDU::SEG1::SDU::CBIT032_OUT] -= channel;
            }
            else if (channel < 64) {
                channel -= 48;
                activedSitesMask[slot][SDU::SEG1::SDU::CBIT048_OUT] += channel;
                if (task.RtvFlag && rtvResource.contains(pinSRec.GetTesterBusResourceItem()))
                    *iValue ? bitMaskMap[slot][SDU::SEG1::SDU::CBIT048_OUT] += channel : bitMaskMap[slot][SDU::SEG1::SDU::CBIT048_OUT] -= channel;
            }
            else if (channel < 80) {
                channel -= 64;
                activedSitesMask[slot][SDU::SEG1::SDU::CBIT064_OUT] += channel;
                if (task.RtvFlag && rtvResource.contains(pinSRec.GetTesterBusResourceItem()))
                    *iValue ? bitMaskMap[slot][SDU::SEG1::SDU::CBIT064_OUT] += channel : bitMaskMap[slot][SDU::SEG1::SDU::CBIT064_OUT] -= channel;
            }
            else if (channel < 96) {
                channel -= 80;
                activedSitesMask[slot][SDU::SEG1::SDU::CBIT080_OUT] += channel;
                if (task.RtvFlag && rtvResource.contains(pinSRec.GetTesterBusResourceItem()))
                    *iValue ? bitMaskMap[slot][SDU::SEG1::SDU::CBIT080_OUT] += channel : bitMaskMap[slot][SDU::SEG1::SDU::CBIT080_OUT] -= channel;
            }
            else if (channel < 112) {
                channel -= 96;
                activedSitesMask[slot][SDU::SEG1::SDU::CBIT096_OUT] += channel;
                if (task.RtvFlag && rtvResource.contains(pinSRec.GetTesterBusResourceItem()))
                    *iValue ? bitMaskMap[slot][SDU::SEG1::SDU::CBIT096_OUT] += channel : bitMaskMap[slot][SDU::SEG1::SDU::CBIT096_OUT] -= channel;
            }
            else if (channel < 128) {
                channel -= 112;
                activedSitesMask[slot][SDU::SEG1::SDU::CBIT112_OUT] += channel;
                if (task.RtvFlag && rtvResource.contains(pinSRec.GetTesterBusResourceItem()))
                    *iValue ? bitMaskMap[slot][SDU::SEG1::SDU::CBIT112_OUT] += channel : bitMaskMap[slot][SDU::SEG1::SDU::CBIT112_OUT] -= channel;
            }
            else {
                // cummulate invalid resources for error printout
            }
            ++pinItr;
        }            
    } while (1);
    
    for (auto slotPair : activedSitesMask) {
        std::ostringstream slotNum;
        slotNum << "Slot" << slotPair.first;
        Core::Resource slotResource(slotNum.str());
        Core::RegisterBus& regBus(slotResource.getInstrument().getRegisterBusByIndex(1));
        reg.setRegisterBus(regBus);
        auto dataBitMask(bitMaskMap[slotPair.first]);
        for (auto bitMaskPair : slotPair.second) {            
            unsigned regValue(dataBitMask[bitMaskPair.first].extract(0) | (bitMaskPair.second.extract(0) << 16));
            reg.write(bitMaskPair.first, regValue);
        }
    }
}

void CBitSduDeviceSetupCache::dump(int lvl) const
{
    std::cout << Indent(lvl) << "Start of CBitSduDeviceSetupCache::dump(this=" << this << ", lvl=" << lvl << ")\n";
    std::cout << Indent(lvl) << "    cacheUniqueID: " << cacheUniqueID << std::hex << " (0x" << cacheUniqueID << ")" << std::dec << std::endl;
    std::cout << Indent(lvl) << "    cacheGlobalTransactionCount: " << cacheGlobalTransactionCount << std::endl;
    std::cout << Indent(lvl) << "    Start of bit mask map dump. Data(slot, regAddr, regData)\n";
    for (auto slotPair : bitMaskMap) {
        for (auto bitMaskPair : slotPair.second) {
            std::cout << Indent(lvl + 1) << "(" << slotPair.first << ",\t" << std::hex << bitMaskPair.first << ",\t" << std::hex << bitMaskPair.second.extract(0) << std::dec << ")\n";
        }
    }
    std::cout << Indent(lvl) << "    End of bit mask map dump\n";
    std::cout << Indent(lvl) << "End   of CBitSduDeviceSetupCache::dump()" << std::endl;
}

class CBIT_SDU_DEVICE_SETUP : public UTL_PROPERTY_STRUCT_PINML
{
public:
    CBIT_SDU_DEVICE_SETUP() : UTL_PROPERTY_STRUCT_PINML(UTL::CBIT_PR_DEVICE_SETUP, UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_GLOBAL_SS))
    {
        // Intentionally left blank.
    }

    virtual ~CBIT_SDU_DEVICE_SETUP()
    {
        for (auto it = cacheMap.begin(); it != cacheMap.end(); ++it) {
            delete it->second;
            cacheMap.erase(it);
        }
    }
    void Write(const utl_IPinML &iPins, const UTL_GENERIC_STRUCT &value) override;

    bool DSCapSupport(const std::string& key, const std::string& value) const;
    static CBIT_SDU_DEVICE_SETUP *prSduDeviceSetup;

private:
    std::map<uint64_t, CBitSduDeviceSetupCache*> cacheMap;
};

// Static member initialization
CBIT_SDU_DEVICE_SETUP *CBIT_SDU_DEVICE_SETUP::prSduDeviceSetup = NULL;

void CBIT_SDU_DEVICE_SETUP::Write(const utl_IPinML& /* iPIns */, const UTL_GENERIC_STRUCT &value)
{
    const UTL_DeviceSetupStruct& dss(static_cast<const UTL_DeviceSetupStruct&>(value));
    switch (dss.Action) {
    case UTL_DeviceSetupTaskAction::PREP:
    {
        auto it(cacheMap.find(dss.UniqueID));
        if (it != cacheMap.end()) {
            it->second->setDataValidStatus(it->second->prepUpdate(dss));
        }
        else {
            CBitSduDeviceSetupCache* cachePtr = new CBitSduDeviceSetupCache(dss.UniqueID);
            if (cachePtr->prepUpdate(dss)) {
                cachePtr->setDataValidStatus(true);
                cacheMap[dss.UniqueID] = cachePtr;
            }
            else {
                delete cachePtr;
            }
        }
        break;
    }
    case UTL_DeviceSetupTaskAction::EXECUTE:
    {
        auto it(cacheMap.find(dss.UniqueID));
        if (it != cacheMap.end()) {
            if(it->second->getDataValidStatus()) {
                it->second->execute(dss);
            }
            else {
                std::ostringstream stm;
                stm << UTL_PHX_HWTYPE_SDUCBIT << ": One or more rows of DeviceSetup failed to resolve, therefore the execution is not done.\n"
                    << "The rows with failure: " << it->second->getErrorCxtInfo();
                UTL_ReportError(UTL_ERR_INVALID_SETUP,
                                stm.str().c_str(),
                                NO_SITES,
                                UTL_VOID, __FILE__, __LINE__);
            }
        }
        break;
    }
    case UTL_DeviceSetupTaskAction::CLEAR:
    {    
        auto it(cacheMap.find(dss.UniqueID));
        if (it != cacheMap.end()) {
            delete (it->second);
            cacheMap.erase(it);
        }
        break;
    }
    case UTL_DeviceSetupTaskAction::DUMP:
        if (dss.UniqueID == 9999) {
            int ii = 0, lvl = 0;
            std::cout << "Start of CBitSduDeviceSetup::dump(this=" << this << ", lvl=" << lvl << "), size()=" << cacheMap.size() << std::endl;
            for (auto it = cacheMap.begin(); it != cacheMap.end(); ++it) {
                std::cout << "[" << ii << "]:\n";
                ++ii;
                it->second->dump(lvl+1);
            }
            std::cout << "End   of CBitSduDeviceSetup::dump()" << std::endl;
        }
        else {
            auto it(cacheMap.find(dss.UniqueID));
            if (it != cacheMap.end()) {
                it->second->dump(0);
            }
            else {
                std::cout << "Error: CBIT_SDU_DEVICE_SETUP::Write(Task: DUMP, UniqueID: " << dss.UniqueID << ") - cache not found.\n";
            }
        }
        break;
    default:
        std::ostringstream stm;
        stm << UTL_PHX_HWTYPE_SDUCBIT << ": Invalid Device setup task action detected.\n"
            << "Action(" << static_cast<typename std::underlying_type<UTL_DeviceSetupTaskAction>::type>(dss.Action) << ") is not supported.";
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                        stm.str().c_str(),
                        NO_SITES, static_cast<EnumS<UTL_DeviceSetupTaskAction>>(dss.Action), __FILE__, __LINE__);
        break;
    }
}

bool CBIT_SDU_DEVICE_SETUP::DSCapSupport(const std::string& key, const std::string& value) const
{
    std::cout << "Start of CBIT_SDU_DEVICE_SETUP::DSCapSupport(key=" << key << ", value=" << value << "), cacheMap.size()=" << cacheMap.size() << std::endl;
    uint64_t uniqueID = 9999;
    int lvl = 0;
    if (value.length() > 0) {
        uniqueID = std::stoull(value.c_str());
    }
    if (uniqueID == 9999) {
        int ii = 0;
        for (auto it = cacheMap.begin(); it != cacheMap.end(); ++it) {
            std::cout << "[" << ii << "]:\n";
            ++ii;
            it->second->dump(lvl+1);
        }
    }
    else {
        auto it(cacheMap.find(uniqueID));
        if (it != cacheMap.end()) {
            it->second->dump(lvl+1);
        }
        else {
            std::cout << "Error: DeviceSetupDump() - CBitSduDeviceSetupCache with UniqueID: " << uniqueID << " not found." << std::endl;
            return false;
        }
    }
    std::cout << "End   of CBIT_SDU_DEVICE_SETUP::DSCapSupport()" << std::endl;
    return true;
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

bool CBIT_SDU_DRIVER::CapSupport(const std::string& key, const std::string& value)
{
    if (key.compare("devicesetup") == 0) {
        if (CBIT_SDU_DEVICE_SETUP::prSduDeviceSetup == NULL) {
            std::cout << "Error: DeviceSetupDump() - Internal error (prSduDeviceSetup == NULL) detected." << std::endl;
            return false;
        }
        return (CBIT_SDU_DEVICE_SETUP::prSduDeviceSetup->DSCapSupport(key, value));
    }
    return false;
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

void CBIT_SDU_DRIVER::InitializeDeviceSetup()
{
    sduHwAttr = hwType;
    prSduOpenClose = static_cast<UTL_PROPERTY_BOOL_PM1D*>(GetProperty(CBIT_PR_OPEN_CLOSE));

    RegisterProperty(CBIT_SDU_DEVICE_SETUP::prSduDeviceSetup = new CBIT_SDU_DEVICE_SETUP());
}
