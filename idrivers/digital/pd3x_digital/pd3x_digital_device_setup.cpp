// *****************************************************************************
// pd3x_digital_device_setup.cpp
// This is the physical driver for the DeviceSetup support of the PD3x digital.
// *****************************************************************************

#include <UnisonDriver.h>
#include "pd3x_digital.h"
#include "pd3x_digital_levels.h"
#include "dev/UTLDeviceSetupSupport.h"
#include "registers/PHX_PD3x.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/ResourceMemory.h"
#include "UNO_DeviceSetupEnums.h"
#include "config/phx_pd3x/PD3xGlobals.h"
#include "waveform_compile/PD_WFCompiler.h"
#include "support_lib/pd_digital/pd_support/PDDigitalSupport.h" 

using namespace LTXC;
using namespace LTXC::PHX_PD3x::SEG1;
using namespace LTXC::PHX_PD3x::SEG1::PD3;

namespace { // File private namespace.
    utl_HWAttr pd3xHwAttr;
    int ERROR_NUM = 10;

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

    // promote IOH or IOL to 10uA if the absolute value of IOH or IOL is less than 10uA
    // Mt. Event hardward issue: some channels may not turn on if the absolute value of ISINK or ISOURCE is less than 10uA
    inline double promoteIValue(double iValue)
    {
        double actualIValue(iValue);
        double const absIValue(fabs(iValue));
        if (absIValue < DEF_CURRENT) {
            if (iValue >= 0.0)
                actualIValue = DEF_CURRENT;
            else
                actualIValue = -DEF_CURRENT;
        }
        return actualIValue; 
    }

    UTL_PROPERTY_FLOAT_PM1D* prPD3xRlv;
    UTL_PROPERTY_FLOAT_PM1D* prPD3xVih;
    UTL_PROPERTY_FLOAT_PM1D* prPD3xVil;
    UTL_PROPERTY_FLOAT_PM1D* prPD3xVoh;
    UTL_PROPERTY_FLOAT_PM1D* prPD3xVol;
    UTL_PROPERTY_FLOAT_PM1D* prPD3xIoh;
    UTL_PROPERTY_FLOAT_PM1D* prPD3xIol;
    UTL_PROPERTY_FLOAT_PM1D* prPD3xVref;
    UTL_PROPERTY_MANAGER *propMgr;

    inline void appendBusyStatus(Core::Register &reg, const std::string &statItem, Core::HwStatus::Condition status, int timeout, int delay = 0)  // additional delay if needed, default to 0us
    {
        Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
        Core::HwStatus::TagPtr settlingTag(reg.getTag(delay));
        if (!Core::TesterBusIf().isSimMode())
            settlingTag->append(Core::HwStatus::Event(reg.getStatusItem(statItem), status), timeout);
        hwc.usDelay() |= settlingTag.get();  // add the PE_BUSY bit to the HwContext::usDelay but don't wait here
    }
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

class PD3xTaskBase
{
public:
    PD3xTaskBase(unsigned int regAddr) : REG_ADDR(regAddr), taskIndexList(), rtvTaskIndexList(), taskList()
    {
        // Intentionally left blank.
    }
    virtual ~PD3xTaskBase() {  /*Intentionally left blank.*/ }

    virtual bool validate(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task) = 0;
    virtual void updateCache(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task) = 0;
    virtual void updateRtvCache(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task) = 0;
    virtual bool validateRtv(const UTL_DeviceSetupTask& task);
    virtual void execute(const UTL_DeviceSetupStruct& dss, std::set<Core::RegisterBus*>& uniqueBuses);
    virtual void dump(int lvl = 0) const;
    virtual void updateUnisonCache(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task)
    {
        // If the property has unison cache, this method shall be implemented.
    }

    void addTaskProperty(int taskIndex, uint64_t transactionCount, bool rtvFlag)
    {
        taskIndexList.push_back(taskIndex);
        taskList[taskIndex] = {transactionCount, rtvFlag};
        if (rtvFlag) {
            rtvTaskIndexList.push_back(taskIndex);
        }
    }

    const std::vector<int>& getTaskIndexList() const { return taskIndexList; }
    const std::vector<int>& getRtvTaskIndexList() const { return rtvTaskIndexList; }
    void setTransactionCount(int taskIndex, uint64_t tc) { taskList[taskIndex].TransactionCount = tc; }
    const uint64_t getTransactionCount(int taskIndex) const 
    {
        auto itr(taskList.find(taskIndex));
        if (itr != taskList.end()) {
            return itr->second.TransactionCount;
        }

        return -1; 
    }

protected:
    struct TaskProperty
    {
        uint64_t TransactionCount;
        bool IsRtvTask;
    };

    const XDB::REG_ADDR_TYPE REG_ADDR;
    Core::ResourceMemory<int> valueCache;
    Core::ResourceMemory<int> rtvValueCache;
    Core::Resource rtvResource;
    std::vector<int> taskIndexList;
    std::vector<int> rtvTaskIndexList;
    std::map<int, TaskProperty> taskList;

    PD3xTaskBase(const PD3xTaskBase&);            // No copy constructor
    PD3xTaskBase& operator=(const PD3xTaskBase&); // No assignment operator
};

bool PD3xTaskBase::validateRtv(const UTL_DeviceSetupTask& task)
{
    utl_IPinML iPins(UTL_GetInternalPinML(task.Pins));
    iPins.SetFilter(pd3xHwAttr);
    // Need to stuff the PropertyManager in context before using it.
    UTL_PROPERTY_MANAGER::StuffContext stuffer(propMgr, task.Pins);

    return validate(iPins, task);
}

void PD3xTaskBase::execute(const UTL_DeviceSetupStruct& /* dss */, std::set<Core::RegisterBus*>& uniqueBuses)
{
    if (REG_ADDR == 0) {
        return;
    }

    Core::Register &reg(Core::TesterBusIf().getThreadInfo().getHWContext().getRegister());
    // Use ResourceMemory object iteratePerValue() to get resources for same values together
    for (auto cacheItr(valueCache.iteratePerValue()); !cacheItr.atEnd(); ++cacheItr) {
        for (Core::SegmentRsrcIter segItr(cacheItr.getResource()); !segItr.atEnd(); ++segItr) {
            reg.setResource((*segItr));
            reg.write(REG_ADDR, cacheItr.data());

	    uniqueBuses.emplace(segItr.currRegisterBus());
        }
    }

    // Update RTV cache values.
    for (auto cacheItr(rtvValueCache.iteratePerValue()); !cacheItr.atEnd(); ++cacheItr) {
        for (Core::SegmentRsrcIter segItr(cacheItr.getResource()); !segItr.atEnd(); ++segItr) {
            reg.setResource((*segItr));
            reg.write(REG_ADDR, cacheItr.data());

	    uniqueBuses.emplace(segItr.currRegisterBus());
        }
    }
}

void PD3xTaskBase::dump(int lvl) const
{
    std::cout << Indent(lvl) << "REG_ADDR: " << REG_ADDR << " (0x" << std::hex << REG_ADDR << std::dec << ")" << std::endl;
    for (auto& task : taskList) {
        std::cout << Indent(lvl) << "Task (index, transaction count, RTV flag): ("
                  << task.first << ",\t" << task.second.TransactionCount << ",\t" << task.second.IsRtvTask << ")\n";
    }
    std::cout << Indent(lvl) << "Cache: empty()=" << valueCache.empty() << std::endl;
    valueCache.print(std::cout);
    std::cout << Indent(lvl) << "RTV Cache: empty()=" << rtvValueCache.empty() << "\n";
    rtvValueCache.print(std::cout);
}

class PD3xLevelsTask : public PD3xTaskBase
{
public:
    PD3xLevelsTask(XDB::REG_ADDR_TYPE regAddr, unsigned int msk, double lsb, UTL_PROPERTY_FLOAT_PM1D* property)
                                                : PD3xTaskBase(regAddr), prLevels(property), regMask(msk), regLsb(lsb), regLsbInv(1/lsb)
    {
        // Intentionally left blank.
    }

    bool validate(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task);
    void updateCache(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task);
    void updateRtvCache(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task);

protected:
 
    unsigned int regMask; 
    double regLsb;
    double regLsbInv; // for better performance during runtime as per suggestion from Henk

    virtual unsigned short convertValueToHex(const double value) {
        unsigned int hwVal(static_cast<int>(round( fabs(value) * regLsbInv) ));

        if (value < 0)
            hwVal = ~hwVal + 1;

        hwVal &= regMask;
        return hwVal;
    }

private:
    UTL_PROPERTY_FLOAT_PM1D* prLevels;
};


bool PD3xLevelsTask::validate(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task)
{
    SV_TYPE the_type = task.Value.GetType();
    SV_CONFIG the_config = task.Value.GetConfig();
    if ((the_type != SV_FLOAT) || ((the_config != SV_SCALAR_S) && (the_config != SV_SCALAR_M))) {
        std::ostringstream stm;
        stm << PHX_PD3x::UTL_PHX_HWTYPE_PD3x << ": Invalid unison variable type detected. Expected Type: SV_FLOAT, Config: SC_SCALAR_S, SC_SCALAR_M for Task:" << task.CxtInfo << "\n"
            << "Value Type: " <<  the_type << "\n"
            << "Value Config: " <<  the_config << "\n";
        UTL_ReportError(UTL_ERR_TYPE_MISMATCH,
                        stm.str().c_str(),
                        task.Pins,
                        NO_SITES, task.Value, __FILE__, __LINE__);
        return false;
    }

    FloatM1D value(iPins.GetNumPins(), (static_cast<const FloatM &>(task.Value)));
    return prLevels->Validate(iPins, value);
}

void PD3xLevelsTask::updateCache(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task)
{
    const BasicVar& bVar = task.Value;
    if (bVar.GetDataConfig() & SV_SCALAR_S) {
        const double scalarValue((static_cast<const FloatM &>(bVar)).GetScalarValue());
        const Core::Resource &resource(iPins.GetFilteredTesterBusResource());
        const unsigned short convertedValue(convertValueToHex(scalarValue));

        if (task.RtvFlag) {
            valueCache.clear(resource);
            rtvResource += resource;
        }
        else {
            rtvValueCache.clear(resource);
            valueCache.assign(resource, convertedValue);
            rtvResource -= resource;
        }
    }
    else {
        const FloatM& value(bVar.GetFloatM());
        utl_IPinMLIter pinItr;
        utl_IRFloatMIter ivalue(value, pinItr);
        for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
            const Core::ResourceItem &resourceItem(pinItr->GetTesterBusResourceItem());
            const unsigned short convertedValue(convertValueToHex(*ivalue));

            if (task.RtvFlag) {
                valueCache.clear(resourceItem);
                rtvResource += resourceItem;
            }
            else {
                rtvValueCache.clear(resourceItem);
                valueCache.assign(resourceItem, convertedValue);
                rtvResource -= resourceItem;
            }
        }
    }
}

void PD3xLevelsTask::updateRtvCache(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task)
{
    const BasicVar& bVar = task.Value;
    utl_IPinMLIter pinItr;
    if (bVar.GetDataConfig() & SV_SCALAR_S) {
        Core::Resource resource(iPins.GetFilteredTesterBusResource());
        resource &= rtvResource;
        if (resource.any() == true) {
            const double scalarValue((static_cast<const FloatM &>(bVar)).GetScalarValue());
            const unsigned short convertedValue(convertValueToHex(scalarValue));
            rtvValueCache.assign(resource, convertValueToHex(scalarValue));
        }
    }
    else {
        const FloatM& value(task.Value.GetFloatM());
        utl_IRFloatMIter ivalue(value, pinItr);
        for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
            const LTXC::Core::ResourceItem &rsrcItem = pinItr->GetTesterBusResourceItem();
            if (rtvResource.contains(rsrcItem) == true) {
                rtvValueCache.assign(rsrcItem, convertValueToHex(*ivalue));
            }
        }
    }
}

class PD3xVihTask : public PD3xLevelsTask
{
public:
    PD3xVihTask() : PD3xLevelsTask(CPIN::FPGA_DIAG, 0, 0, prPD3xVih) // Dummy register to write, as there is no DriveMode register on PD3x (Note: Not expected to use this register)
    {
        // Intentionally left blank.
    }

    bool validate(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task) { return true; }
    void updateCache(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task) { }
    void updateRtvCache(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task) { }
 
};

class PD3xVilTask : public PD3xLevelsTask
{
public:
    PD3xVilTask() : PD3xLevelsTask(CPIN::FPGA_DIAG, 0, 0, prPD3xVil) // Dummy register to write, as there is no DriveMode register on PD3x (Note: Not expected to use this register)
    {
        // Intentionally left blank.
    }

    bool validate(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task) { return true; }
    void updateCache(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task) { }
    void updateRtvCache(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task) { }
 
};

class PD3xVohTask : public PD3xLevelsTask
{
public:
    PD3xVohTask() : PD3xLevelsTask(PE_CMP_VOH_REF, PE_CMP_VOH_REF_VAL, PE_CMP_VOH_REF_VAL_LSB, prPD3xVoh) 
    {
        // Intentionally left blank.
    }
 
};

class PD3xVolTask : public PD3xLevelsTask
{
public:
    PD3xVolTask() : PD3xLevelsTask(PE_CMP_VOL_REF, PE_CMP_VOL_REF_VAL, PE_CMP_VOL_REF_VAL_LSB, prPD3xVol) 
    {
        // Intentionally left blank.
    }
 
};

class PD3xIohTask : public PD3xLevelsTask
{
public:
    PD3xIohTask() : PD3xLevelsTask(PE_ISINK_REF, PE_ISINK_REF_VAL, PE_ISINK_REF_VAL_LSB, prPD3xIoh) 
    {
        // Intentionally left blank.
    }

    unsigned short convertValueToHex(const double val) { 
        return static_cast<unsigned int>(static_cast<int>(round( fabs(promoteIValue(val)) * regLsbInv) ));
    }
};

class PD3xIolTask : public PD3xLevelsTask
{
public:
    PD3xIolTask() : PD3xLevelsTask(PE_ISOURCE_REF, PE_ISOURCE_REF_VAL, PE_ISOURCE_REF_VAL_LSB, prPD3xIol) 
    {
        // Intentionally left blank.
    }

    unsigned short convertValueToHex(const double val) { 
        return static_cast<unsigned int>(static_cast<int>(round( fabs(promoteIValue(val)) * regLsbInv) ));
    } 
};

class PD3xRlvTask : public PD3xLevelsTask
{
public:
    PD3xRlvTask() : PD3xLevelsTask(PE_RLOAD, PE_RLOAD_VAL, PE_RLOAD_VAL_WE, prPD3xRlv) 
    {
        // Intentionally left blank.
    }

private: 

    static const int RESISTOR_LOAD_COUNT = 5;
    struct RlvRes
    {
        double rlv;
        unsigned int res_bits;
    };

    const RlvRes rlv_res[RESISTOR_LOAD_COUNT] = {
        {    50.0,   0x4},    
        {   350.0,   0x3},
        {  3000.0,   0x2},
        { 27000.0,   0x1},
        {252000.0,   0x0},
    };

    unsigned short convertValueToHex(const double value){
        for (int i(0); i < RESISTOR_LOAD_COUNT; ++i) {
            if (value <=  rlv_res[i].rlv + std::numeric_limits<double>::epsilon()) {
                return  (rlv_res[i].res_bits | PE_RLOAD_VAL_WE); // add VAL_WE bit
            }
        }
        return (rlv_res[RESISTOR_LOAD_COUNT-1].res_bits| PE_RLOAD_VAL_WE); // add VAL_WE bit
    }

};

class PD3xVrefTask : public PD3xLevelsTask
{
public:
    PD3xVrefTask() : PD3xLevelsTask(PE_VREF_REF, PE_VREF_REF_VAL, PE_VREF_REF_VAL_LSB, prPD3xVref) 
    {
        // Intentionally left blank.
    }
 
};

template <typename DSEnum>
class PD3xModeStateTask : public PD3xTaskBase
{
public:
    PD3xModeStateTask(XDB::REG_ADDR_TYPE regAddr) : PD3xTaskBase(regAddr)
    {
        // Intentionally left blank.
    }

    virtual bool validate(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task) = 0;
    void updateCache(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task) override;
    void updateRtvCache(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task) override;

protected:
    virtual unsigned int get_reg_value(const DSEnum value) = 0;
};

template <typename DSEnum>
void PD3xModeStateTask<DSEnum>::updateCache(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task)
{
    const BasicVar& bVar = task.Value;
    if (bVar.GetDataConfig() & SV_SCALAR_S) {
        const DSEnum scalarValue((DSEnum)(static_cast<const EnumM<DSEnum> &>(bVar)).GetScalarValue());
        const Core::Resource &resource(iPins.GetFilteredTesterBusResource());
        const unsigned int convertedValue(get_reg_value(scalarValue));

        if (task.RtvFlag) {
            valueCache.clear(resource);
            rtvResource += resource;
        }
        else {
            rtvValueCache.clear(resource);
            valueCache.assign(resource, convertedValue);
            rtvResource -= resource;
        }
    }
    else {
        const EnumM<DSEnum>& value(static_cast<const EnumM<DSEnum> &>(bVar));
        utl_IPinMLIter pinItr;
        utl_IREnumMIter ivalue(value, pinItr);
        for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
            const Core::ResourceItem &resourceItem(pinItr->GetTesterBusResourceItem());
            const unsigned int convertedValue(get_reg_value((DSEnum)*ivalue));

            if (task.RtvFlag) {
                valueCache.clear(resourceItem);
                rtvResource += resourceItem;
            }
            else {
                rtvValueCache.clear(resourceItem);
                valueCache.assign(resourceItem, convertedValue);
                rtvResource -= resourceItem;
            }
        }
    }
}

template <typename DSEnum>
void PD3xModeStateTask<DSEnum>::updateRtvCache(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task)
{
    const BasicVar& bVar = task.Value;
    utl_IPinMLIter pinItr;
    if (bVar.GetDataConfig() & SV_SCALAR_S) {
        Core::Resource resource(iPins.GetFilteredTesterBusResource());
        resource &= rtvResource;
        if (resource.any() == true) {
            const DSEnum scalarValue((DSEnum)(static_cast<const EnumM<DSEnum> &>(bVar)).GetScalarValue());
            const unsigned int convertedValue(get_reg_value(scalarValue));
            rtvValueCache.assign(resource, convertedValue);
        }
    }
    else {
        const EnumM<DSEnum>& value(static_cast<const EnumM<DSEnum> &>(bVar));
        utl_IREnumMIter ivalue(value, pinItr);
        for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
            const LTXC::Core::ResourceItem &rsrcItem = pinItr->GetTesterBusResourceItem();
            if (rtvResource.contains(rsrcItem) == true) {
                rtvValueCache.assign(rsrcItem, get_reg_value((DSEnum)*ivalue));
            }
        }
    }
}
// ---------------------------------------------------------------------------

class PD3xDriveModeTask : public PD3xModeStateTask<DS_DriveMode>
{
public:
    PD3xDriveModeTask() : PD3xModeStateTask<DS_DriveMode>(CPIN::FPGA_DIAG) // Dummy register to write, as there is no DriveMode register on PD3x (Note: Not expected to use this register)
    {
        // Intentionally left blank.
    }
    bool validate(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task) override;

protected:
    unsigned int get_reg_value(DS_DriveMode drvMode) override;
};


bool PD3xDriveModeTask::validate(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task)
{
    const BasicVar& bVar = task.Value;
    if (bVar.GetDataConfig() & SV_SCALAR_S) {
        const DS_DriveMode scalarValue((static_cast<const DSDriveModeM &>(bVar)).GetScalarValue());
        if (scalarValue != DS_DriveMode::Off && scalarValue != DS_DriveMode::Pattern) {
            std::ostringstream stm;
            stm << PHX_PD3x::UTL_PHX_HWTYPE_PD3x << ": Invalid DeviceSetup DriveMode task value detected in \'" << task.CxtInfo << "\'." << std::endl << "Supported DriveMode task values are: Off and Pattern.";
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, stm.str().c_str(), NO_SITES, bVar, __FILE__, __LINE__);
            return false;
        }
    }
    else {
        const DSDriveModeM& value(static_cast<const DSDriveModeM &>(bVar));
        utl_IPinMLIter pinItr;
        utl_IREnumMIter ivalue(value, pinItr);
        for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
            const DS_DriveMode value(static_cast<const DS_DriveMode>(*ivalue));
            if (value != DS_DriveMode::Off) {
                std::ostringstream stm;
                stm << PHX_PD3x::UTL_PHX_HWTYPE_PD3x << ": Invalid DeviceSetup DriveMode task value detected in \'" << task.CxtInfo << "\'." << std::endl << "Supported DriveMode task values are: Off and Pattern.";
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, stm.str().c_str(), NO_SITES, bVar, __FILE__, __LINE__);
                return false;
            }
        }
    }
    return true;
}

unsigned int PD3xDriveModeTask::get_reg_value(DS_DriveMode /* drvMode */)
{
    return 0;
}

// ---------------------------------------------------------------------------

class PD3xCompareModeTask : public PD3xModeStateTask<DS_CompareMode>
{
public:
    PD3xCompareModeTask() : PD3xModeStateTask<DS_CompareMode>(PSR_MODE_STB)
    {
        // Intentionally left blank.
    }

    void updateUnisonCache(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task) override;
    bool validate(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task) override;

protected:
    unsigned int get_reg_value(DS_CompareMode cmpMode) override;
};

unsigned int PD3xCompareModeTask::get_reg_value(DS_CompareMode cmpMode)
{
    unsigned int PSR_MODE_STB_val(0);
    switch (cmpMode) {
        case DS_CompareMode::Pattern:
            PSR_MODE_STB_val = PSR_MODE_STB_MASK_WE;
            break;
        case DS_CompareMode::Mask:
            PSR_MODE_STB_val = PSR_MODE_STB_MASK_WE | PSR_MODE_STB_MASK;
            break;
        default:
            break;
    }
    return PSR_MODE_STB_val;
}

bool PD3xCompareModeTask::validate(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task)
{
    const BasicVar& bVar = task.Value;
    if (bVar.GetDataConfig() & SV_SCALAR_S) {
        const DS_CompareMode scalarValue((static_cast<const DSCompareModeM &>(bVar)).GetScalarValue());
        if ((scalarValue != DS_CompareMode::Pattern) && (scalarValue != DS_CompareMode::Mask)) {
            // unreachable: no other DS_CompareMode::<mode> exist
            std::ostringstream stm;
            stm << PHX_PD3x::UTL_PHX_HWTYPE_PD3x << ": Invalid DeviceSetup CompareMode task value detected in \'" << task.CxtInfo << "\'." << std::endl << "Supported CompareMode task values are: Pattern, Mask.";
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, stm.str().c_str(), NO_SITES, bVar, __FILE__, __LINE__);
            return false;
        }
    }
    else {
        const DSCompareModeM& value(static_cast<const DSCompareModeM &>(bVar));
        utl_IPinMLIter pinItr;
        utl_IREnumMIter ivalue(value, pinItr);
        for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
            const DS_CompareMode value(static_cast<const DS_CompareMode>(*ivalue));
            if ((value != DS_CompareMode::Pattern) && (value != DS_CompareMode::Mask)) {
                // unreachable: no other DS_CompareMode::<mode> exist
                std::ostringstream stm;
                stm << PHX_PD3x::UTL_PHX_HWTYPE_PD3x << ": Invalid DeviceSetup CompareMode task value detected in \'" << task.CxtInfo << "\'." << std::endl << "Supported CompareMode task values are: Pattern, Mask.";
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, stm.str().c_str(), NO_SITES, bVar, __FILE__, __LINE__);
                return false;
            }
        }
    }
    return true;
}

void PD3xCompareModeTask::updateUnisonCache(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task)
{
    const BasicVar& bVar = task.Value;
    if (bVar.GetDataConfig() & SV_SCALAR_S) {
        const DS_CompareMode scalarValue((static_cast<const DSCompareModeM &>(bVar)).GetScalarValue());
        switch (scalarValue) {
            case DS_CompareMode::Pattern: {
                PD::WFCompilerManager::instance()->UpdateSetCompareMode(iPins.GetFilteredTesterBusResource(), true);
                break;
            }
            case DS_CompareMode::Mask: {
                PD::WFCompilerManager::instance()->UpdateSetCompareMode(iPins.GetFilteredTesterBusResource(), false);
                break;
            }
            default:
                break;
        }
    }
    else {
        const DSCompareModeM& value(static_cast<const DSCompareModeM &>(bVar));
        utl_IPinMLIter pinItr;
        utl_IREnumMIter valueIter(value, pinItr);
        for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
            const DS_CompareMode value(static_cast<const DS_CompareMode>(*valueIter));
            switch (value) {
                case DS_CompareMode::Pattern: {
                    PD::WFCompilerManager::instance()->UpdateSetCompareMode(pinItr->GetTesterBusResourceItem(), true);
                    break;
                }
                case DS_CompareMode::Mask: {
                    PD::WFCompilerManager::instance()->UpdateSetCompareMode(pinItr->GetTesterBusResourceItem(), false);
                    break;
                }
                default:
                    break;
            }
        }
    }
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// TODO: Need to evaluate whether PE_BUSY is needed for updating PE_DUT_CONNECT (DCL_LOAD) bits
class PD3xLoadModeTask : public PD3xModeStateTask<DS_LoadMode>
{
public:
    PD3xLoadModeTask() : PD3xModeStateTask<DS_LoadMode>(PE_DUT_CONNECT)
    {
        // Intentionally left blank.
    }
    bool validate(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task) override;

protected:
    unsigned int get_reg_value(DS_LoadMode loadMode) override;
};

unsigned int PD3xLoadModeTask::get_reg_value(DS_LoadMode loadMode)
{
    unsigned int PE_DUT_CONNECT_val(0);
    switch (loadMode) {
        case DS_LoadMode::Off:
            PE_DUT_CONNECT_val = PE_DUT_CONNECT_DCL_LOAD_WE | (0 << PE_DUT_CONNECT_DCL_LOAD_OFFSET);
            break;
        case DS_LoadMode::Active:
            PE_DUT_CONNECT_val = PE_DUT_CONNECT_DCL_LOAD_WE | (1 << PE_DUT_CONNECT_DCL_LOAD_OFFSET);
            break;
        case DS_LoadMode::Rload:
            PE_DUT_CONNECT_val = PE_DUT_CONNECT_DCL_LOAD_WE | (2 << PE_DUT_CONNECT_DCL_LOAD_OFFSET);
            break;
        default:
            break;
    }
    return PE_DUT_CONNECT_val;
}

bool PD3xLoadModeTask::validate(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task)
{
    const BasicVar& bVar = task.Value;
    if (bVar.GetDataConfig() & SV_SCALAR_S) {
        const DS_LoadMode scalarValue((static_cast<const DSLoadModeM &>(bVar)).GetScalarValue());
        if ((scalarValue != DS_LoadMode::Off) && (scalarValue != DS_LoadMode::Active) && (scalarValue != DS_LoadMode::Rload)) {
            std::ostringstream stm;
            stm << PHX_PD3x::UTL_PHX_HWTYPE_PD3x << ": Invalid DeviceSetup LoadMode task value detected in \'" << task.CxtInfo << "\'." << std::endl << "Supported LoadMode task values are: Off, Active, Rload.";
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, stm.str().c_str(), NO_SITES, bVar, __FILE__, __LINE__);
            return false;
        }
    }
    else {
        const DSLoadModeM& value(static_cast<const DSLoadModeM &>(bVar));
        utl_IPinMLIter pinItr;
        utl_IREnumMIter ivalue(value, pinItr);
        for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
            const DS_LoadMode value(static_cast<const DS_LoadMode>(*ivalue));
            if ((value != DS_LoadMode::Off) && (value != DS_LoadMode::Active) && (value != DS_LoadMode::Rload)) {
                std::ostringstream stm;
                stm << PHX_PD3x::UTL_PHX_HWTYPE_PD3x << ": Invalid DeviceSetup LoadMode task value detected in \'" << task.CxtInfo << "\'." << std::endl
                    << "Supported LoadMode task values are: Off, Active, Rload.";
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, stm.str().c_str(), NO_SITES, bVar, __FILE__, __LINE__);
                return false;
            }
        }
    }
    return true;
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

class PD3xDriveStateTask : public PD3xModeStateTask<DS_DriveState>
{
public:
    PD3xDriveStateTask() : PD3xModeStateTask<DS_DriveState>(CPIN::FPGA_DIAG) // Dummy register to write, as there is no DriveMode register on PD3x (Note: Not expected to use this register)
    {
        // Intentionally left blank.
    }
    bool validate(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task) override;

protected:
    unsigned int get_reg_value(DS_DriveState drvState) override;
};

bool PD3xDriveStateTask::validate(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task)
{
    const BasicVar& bVar = task.Value;
    if (bVar.GetDataConfig() & SV_SCALAR_S) {
        const DS_DriveState scalarValue((static_cast<const DSDriveStateM &>(bVar)).GetScalarValue());
        if (scalarValue != DS_DriveState::Off) {
            std::ostringstream stm;
            stm << PHX_PD3x::UTL_PHX_HWTYPE_PD3x << ": Invalid DeviceSetup DriveState task value detected in \'" << task.CxtInfo << "\'." << std::endl << "Supported DriveState task values are: Off.";
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, stm.str().c_str(), NO_SITES, bVar, __FILE__, __LINE__);
            return false;
        }
    }
    else {
        const DSDriveStateM& value(static_cast<const DSDriveStateM &>(bVar));
        utl_IPinMLIter pinItr;
        utl_IREnumMIter ivalue(value, pinItr);
        for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
            const DS_DriveState value(static_cast<const DS_DriveState>(*ivalue));
            if (value != DS_DriveState::Off) {
                std::ostringstream stm;
                stm << PHX_PD3x::UTL_PHX_HWTYPE_PD3x << ": Invalid DeviceSetup DriveState task value detected in \'" << task.CxtInfo << "\'." << std::endl
                    << "Supported DriveState task values are: Off.";
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, stm.str().c_str(), NO_SITES, bVar, __FILE__, __LINE__);
                return false;
            }
        }
    }
    return true;


}

unsigned int PD3xDriveStateTask::get_reg_value(DS_DriveState drvState)
{
    return 0;
}

// ---------------------------------------------------------------------------



// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

class PD3xDeviceSetupCache {
public:
    PD3xDeviceSetupCache(const uint64_t uId);
    virtual ~PD3xDeviceSetupCache();

    uint64_t getGlobalTransactionCount() const;
    void setGlobalTransactionCount(uint64_t GlobalTransactionCount);
    void setDataValidStatus(bool status) 
    { 
        isDataValid = status;
        if (status)
            errorCxtInfo = "";
    }
    virtual void dump(int lvl = 0) const;
    virtual bool validate(const UTL_DeviceSetupStruct& dss);
    virtual void prepUpdate(const UTL_DeviceSetupStruct& dss);
    virtual void execute(const UTL_DeviceSetupStruct& dss);

private:
    uint64_t cacheUniqueID;
    uint64_t cacheGlobalTransactionCount;
    std::map<UTL_DeviceSetupTaskEnum, PD3xTaskBase*> taskCaches;
    bool isDataValid;
    bool hwDelayNeeded; 
    std::string errorCxtInfo;

    PD3xDeviceSetupCache(const PD3xDeviceSetupCache&);            // No copy constructor
    PD3xDeviceSetupCache& operator=(const PD3xDeviceSetupCache&); // No assignment operator
};

PD3xDeviceSetupCache::PD3xDeviceSetupCache(const uint64_t uId) :
    cacheUniqueID(uId),
    cacheGlobalTransactionCount(-1),
    isDataValid(false),
    hwDelayNeeded(false),
    errorCxtInfo()
{
    /* Intentionally left blank */
}

PD3xDeviceSetupCache::~PD3xDeviceSetupCache()
{
    for (auto it = taskCaches.begin(); it != taskCaches.end(); ++it) {
        delete (it->second);
    }
}


uint64_t PD3xDeviceSetupCache::getGlobalTransactionCount() const
{
    return cacheGlobalTransactionCount;
}

void PD3xDeviceSetupCache::setGlobalTransactionCount(uint64_t GlobalTransactionCount)
{
    cacheGlobalTransactionCount = GlobalTransactionCount;
}

bool PD3xDeviceSetupCache::validate(const UTL_DeviceSetupStruct& dss)
{
    // Iterate over the Tasks and process the ones which are for current driver
    int errCnt = 0;
    switch (dss.Action) {
    case UTL_DeviceSetupTaskAction::PREP:
    {        
        if (getGlobalTransactionCount() == dss.GlobalTransactionCount) {
            return true;
        }
        
        // Some changes are made in some tasks.
        if (!taskCaches.empty()) {
            for (auto& taskCache : taskCaches) {
                for (auto& taskIndex : taskCache.second->getTaskIndexList()) {
                    const uint64_t& transactionCount(taskCache.second->getTransactionCount(taskIndex));
                    const UTL_DeviceSetupTask& task(dss.Tasks[taskIndex]);

                    if (transactionCount != task.TransactionCount) {
                        utl_IPinML iPins(UTL_GetInternalPinML(task.Pins));
                        iPins.SetFilter(pd3xHwAttr);
                        // Need to stuff the PropertyManager in context before using it.
                        UTL_PROPERTY_MANAGER::StuffContext stuffer(propMgr, task.Pins);

                        if (!taskCache.second->validate(iPins, task)) {
                            errCnt++;
                            errorCxtInfo += task.CxtInfo + ", ";
                        }
                    }

                    if (errCnt > ERROR_NUM) {
                        return false;
                    }
                }
            }

            return errCnt == 0;
        }

        // A new Devicesetup is created.
        int taskIndex = 0;
        for (auto it = dss.Tasks.begin(); it != dss.Tasks.end(); ++it, ++taskIndex) {
            if (errCnt > ERROR_NUM) {
                return false;
            }
            const UTL_DeviceSetupTask& setupTask = *it;
            utl_IPinML iPins = UTL_GetInternalPinML(setupTask.Pins);
            const utl_HWAttr& iPinsHwTypes = iPins.GetAllTypes();
            if (iPinsHwTypes.Contains(pd3xHwAttr)) {
                PD3xTaskBase* cacher = nullptr;
                iPins.SetFilter(pd3xHwAttr);
                // Need to stuff the PropertyManager in context before using it.
                UTL_PROPERTY_MANAGER::StuffContext stuffer(propMgr, setupTask.Pins);

                // validate value for setupTask
                auto itr(taskCaches.find(setupTask.TaskEnum));
                if (itr != taskCaches.end()) {
                    cacher = itr->second;
                    errCnt += !cacher->validate(iPins, setupTask);
                    cacher->addTaskProperty(taskIndex, -1, setupTask.RtvFlag);
                }
                else {
                    switch (setupTask.TaskEnum) {
                        case UTL_DeviceSetupTaskEnum::Vil:
                            cacher = new PD3xVilTask();
                            hwDelayNeeded = true;
                            break;
                        case UTL_DeviceSetupTaskEnum::Vih:
                            cacher = new PD3xVihTask();
                            hwDelayNeeded = true;
                            break;
                        case UTL_DeviceSetupTaskEnum::Vol:
                            cacher = new PD3xVolTask();
                            hwDelayNeeded = true;
                            break;
                        case UTL_DeviceSetupTaskEnum::Voh:
                            cacher = new PD3xVohTask();
                            hwDelayNeeded = true;
                            break;
                        case UTL_DeviceSetupTaskEnum::Iol:
                            cacher = new PD3xIolTask();
                            hwDelayNeeded = true;
                            break;
                        case UTL_DeviceSetupTaskEnum::Ioh:
                            cacher = new PD3xIohTask();
                            hwDelayNeeded = true;
                            break;
                        case UTL_DeviceSetupTaskEnum::Rlv:
                            cacher = new PD3xRlvTask();
                            hwDelayNeeded = true;
                            break;
                        case UTL_DeviceSetupTaskEnum::Vref:
                            cacher = new PD3xVrefTask();
                            hwDelayNeeded = true;
                            break;
                        case UTL_DeviceSetupTaskEnum::DriveMode:
                            cacher = new PD3xDriveModeTask();
                            break;
                        case UTL_DeviceSetupTaskEnum::LoadMode:
                            cacher = new PD3xLoadModeTask();
                            hwDelayNeeded = true;
                            break;
                        case UTL_DeviceSetupTaskEnum::CompareMode:
                            cacher = new PD3xCompareModeTask();
                            break;
                        case UTL_DeviceSetupTaskEnum::DriveState:
                            cacher = new PD3xDriveStateTask();
                            break;
                            
                        default: 
                            std::ostringstream stm;
                            stm << PHX_PD3x::UTL_PHX_HWTYPE_PD3x << ": Invalid DeviceSetup task detected in \'" << setupTask.CxtInfo << "\'." << std::endl;
                            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, stm.str().c_str(), setupTask.Pins, NO_SITES, static_cast<EnumS<UTL_DeviceSetupTaskEnum>>(setupTask.TaskEnum), __FILE__, __LINE__);
                            return false;
                    }

                    errCnt += !(cacher->validate(iPins, setupTask));
                    cacher->addTaskProperty(taskIndex, -1, setupTask.RtvFlag);
                    taskCaches[setupTask.TaskEnum] = cacher;
                }
            }
        }
        return errCnt == 0;
    }
    case UTL_DeviceSetupTaskAction::EXECUTE:
        for (const auto& taskCache : taskCaches) {
            for (int rtvTaskIndex : taskCache.second->getRtvTaskIndexList()) {
                const UTL_DeviceSetupTask& task(dss.Tasks[rtvTaskIndex]);
                if (!taskCache.second->validateRtv(task)) {
                    errCnt++;
                    errorCxtInfo += task.CxtInfo + ", ";
                }
            }
        }
        
        if (errCnt == 0 && isDataValid)
            return true;
        else {
            std::ostringstream stm;
            stm << PHX_PD3x::UTL_PHX_HWTYPE_PD3x << ": One or more rows of DeviceSetup failed to resolve, therefore the execution is not done.\n"
                << "The rows with failure: " << errorCxtInfo;
            UTL_ReportError(UTL_ERR_INVALID_SETUP,
                            stm.str().c_str(),
                            NO_SITES,
                            UTL_VOID, __FILE__, __LINE__);
            return false;
        }
    case UTL_DeviceSetupTaskAction::CLEAR:
    case UTL_DeviceSetupTaskAction::DUMP:
        return true;
    default:
        std::ostringstream stm;
        stm << PHX_PD3x::UTL_PHX_HWTYPE_PD3x << ": Invalid DeviceSetup task action detected." << std::endl
            << "Supported Action are: Prep, Exec, Clear and Dump.";
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, stm.str().c_str(), NO_SITES, static_cast<EnumS<UTL_DeviceSetupTaskAction>>(dss.Action), __FILE__, __LINE__);
        return false;
    }
}

void PD3xDeviceSetupCache::prepUpdate(const UTL_DeviceSetupStruct& dss)
{
    // Check global transaction count and process only Tasks with updated transaction count
    // std::cout << "getGlobalTransactionCount:" << getGlobalTransactionCount() << "\tdss.GlobalTransactionCount:" << dss.GlobalTransactionCount << "\n";
    if (getGlobalTransactionCount() != dss.GlobalTransactionCount) {
        for (auto& taskCache : taskCaches) {
            for (int taskIndex : taskCache.second->getTaskIndexList()) {
                const UTL_DeviceSetupTask& task(dss.Tasks[taskIndex]);
                if (task.TransactionCount != taskCache.second->getTransactionCount(taskIndex)) {
                    utl_IPinML iPins(UTL_GetInternalPinML(task.Pins));
                    iPins.SetFilter(pd3xHwAttr);
                    // Need to stuff the PropertyManager in context before using it.
                    UTL_PROPERTY_MANAGER::StuffContext stuffer(propMgr, task.Pins);

                    taskCache.second->setTransactionCount(taskIndex, task.TransactionCount);
                    taskCache.second->updateCache(iPins, task);
                }
            }
        }
        // update global transaction count
        setGlobalTransactionCount(dss.GlobalTransactionCount);
    }
}

void PD3xDeviceSetupCache::execute(const UTL_DeviceSetupStruct& dss)
{
    std::set<Core::RegisterBus*> uniqueBuses;

    // Iterate though all unique taskCahces and update HW for each of them
    for (auto& taskCache : taskCaches) {
        // Step 1: Update any RTV values before execute() is called. Also update Unison caches.
        for (int taskIndex : taskCache.second->getTaskIndexList()) {
            const UTL_DeviceSetupTask& task(dss.Tasks[taskIndex]);
            utl_IPinML iPins(UTL_GetInternalPinML(task.Pins));
            iPins.SetFilter(pd3xHwAttr);

            // Step 1a: Update RTV values in cache, before execute() below
            if (task.RtvFlag) {
                taskCache.second->updateRtvCache(iPins, task);
            }
            // Step 1b: Update Unison caches
            taskCache.second->updateUnisonCache(iPins, task);
        }
        // Step 2: Update the HW by calling execute()
        taskCache.second->execute(dss, uniqueBuses);
    }
    
    if (hwDelayNeeded) {
        Core::Register &reg(Core::TesterBusIf().getThreadInfo().getHWContext().getRegister());

        // for each uniqueBuses writes, do getTag("PE_BUSY");
        for (std::set<Core::RegisterBus*>::iterator it = uniqueBuses.begin() ; it != uniqueBuses.end(); ++it) {
         	reg.setRegisterBus(*(*it));
                appendBusyStatus(reg, "PE_BUSY", Core::HwStatus::IsClear, 10000);
        }
    }
}

void PD3xDeviceSetupCache::dump(int lvl) const
{
    std::cout << Indent(lvl) << "Start of PD3xDeviceSetupCache::dump(this=" << this << ", lvl=" << lvl << ")" << std::endl;
    std::cout << Indent(lvl) << "    cacheUniqueID: " << cacheUniqueID << std::hex << " (0x" << cacheUniqueID << ")" << std::dec << std::endl;
    std::cout << Indent(lvl) << "    cacheGlobalTransactionCount: " << cacheGlobalTransactionCount << std::endl;
    std::cout << Indent(lvl) << "    taskCaches: size()=" << taskCaches.size() << "\n";
    int cacheIndex(0);
    for (auto& taskCache : taskCaches)
    {
        int lvlForCache = lvl + 1;
        std::cout << Indent(lvlForCache) << "[" << cacheIndex << "] Task: " << (int)(taskCache.first) << " (this=" << taskCache.second << ", lvl=" << lvlForCache << ")\n";
        taskCache.second->dump(lvlForCache + 1);
        std::cout << Indent(lvlForCache) << "End of task dump\n";
        ++cacheIndex;
    }
    std::cout << Indent(lvl) << "End   of PD3xDeviceSetupCache::dump()" << std::endl;
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

class PD3xDeviceSetupCacheManager
{
private:
    std::map<uint64_t, PD3xDeviceSetupCache *> CacheMap;

    PD3xDeviceSetupCacheManager();
    virtual ~PD3xDeviceSetupCacheManager();

public:
    static PD3xDeviceSetupCacheManager *getInstance();

    bool addPD3xDeviceSetupCache(const uint64_t uId, PD3xDeviceSetupCache* cachePtr);
    PD3xDeviceSetupCache* getPD3xDeviceSetupCache(uint64_t uId);

    bool validatePD3xDeviceSetupCache(const UTL_DeviceSetupStruct& dss);
    bool prepPD3xDeviceSetupCache(const UTL_DeviceSetupStruct& dss);
    bool executePD3xDeviceSetupCache(const UTL_DeviceSetupStruct& dss);
    bool clearPD3xDeviceSetupCache(const UTL_DeviceSetupStruct& dss);

    void dump(int lvl = 0) const;

private:
    PD3xDeviceSetupCacheManager(const PD3xDeviceSetupCacheManager&);            // No copy constructor
    PD3xDeviceSetupCacheManager& operator=(const PD3xDeviceSetupCacheManager&); // No assignment operator
};

PD3xDeviceSetupCacheManager::PD3xDeviceSetupCacheManager() : CacheMap()
{
    // Intentionally left blank
}

PD3xDeviceSetupCacheManager::~PD3xDeviceSetupCacheManager()
{
    for (auto it = CacheMap.begin(); it != CacheMap.end(); ++it) {
        delete (it->second);
    }
}

PD3xDeviceSetupCacheManager *PD3xDeviceSetupCacheManager::getInstance()
{
    static PD3xDeviceSetupCacheManager *instance = NULL;
    if (instance == NULL) {
        instance = new PD3xDeviceSetupCacheManager();
    }
    return instance;
}

bool PD3xDeviceSetupCacheManager::addPD3xDeviceSetupCache(const uint64_t uId, PD3xDeviceSetupCache* cachePtr)
{
    CacheMap[uId] = cachePtr;
    cachePtr->setDataValidStatus(true);
    return true;
}

PD3xDeviceSetupCache* PD3xDeviceSetupCacheManager::getPD3xDeviceSetupCache(uint64_t uId)
{
    std::map<uint64_t, PD3xDeviceSetupCache *>::iterator it = CacheMap.find(uId);
    if (it != CacheMap.end()) {
        return (it->second);
    }
    return NULL;
}

bool PD3xDeviceSetupCacheManager::validatePD3xDeviceSetupCache(const UTL_DeviceSetupStruct& dss)
{
    std::map<uint64_t, PD3xDeviceSetupCache *>::iterator it = CacheMap.find(dss.UniqueID);
    if (it != CacheMap.end()) {
        bool isDataValid(it->second->validate(dss));
        it->second->setDataValidStatus(isDataValid);
        return isDataValid;
    }

    PD3xDeviceSetupCache* cachePtr = new PD3xDeviceSetupCache(dss.UniqueID);
    if (!cachePtr->validate(dss)) {
        delete cachePtr;
        return false;
    }

    addPD3xDeviceSetupCache(dss.UniqueID, cachePtr);
    return true;
}

bool PD3xDeviceSetupCacheManager::prepPD3xDeviceSetupCache(const UTL_DeviceSetupStruct& dss)
{
    std::map<uint64_t, PD3xDeviceSetupCache *>::iterator it = CacheMap.find(dss.UniqueID);
    if (it != CacheMap.end()) {
        // Need to update an existing PD3xDeviceSetupCache and validate
        it->second->prepUpdate(dss);
        return true;
    }
    return false;
}

bool PD3xDeviceSetupCacheManager::executePD3xDeviceSetupCache(const UTL_DeviceSetupStruct& dss)
{
    std::map<uint64_t, PD3xDeviceSetupCache *>::iterator it = CacheMap.find(dss.UniqueID);
    if (it != CacheMap.end()) {
        it->second->execute(dss);
        return true;
    }
    return false;
}

bool PD3xDeviceSetupCacheManager::clearPD3xDeviceSetupCache(const UTL_DeviceSetupStruct& dss)
{
    std::map<uint64_t, PD3xDeviceSetupCache *>::iterator it = CacheMap.find(dss.UniqueID);
    if (it != CacheMap.end()) {
        delete (it->second);
        CacheMap.erase(it);
        return true;
    }
    return false;
}

void PD3xDeviceSetupCacheManager::dump(int lvl) const
{
    int ii = 0;
    std::cout << "Start of PD3xDeviceSetupCacheManager::dump(this=" << this << ", lvl=" << lvl << "), size()=" << CacheMap.size() << std::endl;
    for (auto it = CacheMap.begin(); it != CacheMap.end(); ++it) {
        std::cout << "[" << ii << "]:" << std::endl;
        ++ii;
        it->second->dump(lvl+1);
    }
    std::cout << "End   of PD3xDeviceSetupCacheManager::dump()" << std::endl;
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// DeviceSetup interpreter.
class PD3x_DEVICESETUP : public UTL_PROPERTY_STRUCT_PINML
{
public:
    PD3x_DEVICESETUP() :
        UTL_PROPERTY_STRUCT_PINML(UTL::DIGITAL_PR_DEVICE_SETUP, UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_GLOBAL_SS))
    {
        // Intentionally left blank
    }
    virtual ~PD3x_DEVICESETUP() { /* Intentionally left blank */ }
    void Write(const utl_IPinML &iPins, const UTL_GENERIC_STRUCT &value) override;
};

void PD3x_DEVICESETUP::Write(const utl_IPinML & /* iPins */,  const UTL_GENERIC_STRUCT &value)
{
    const UTL_DeviceSetupStruct* dssPtr((UTL_DeviceSetupStruct*) &value);
    // std::cout << Indent(0) << "PD3x_DEVICESETUP::Write(Property:DIGITAL_PR_DEVICE_SETUP) called, UniqueID: " << dssPtr->UniqueID << ", Action: " << (int)(dssPtr->Action) << std::endl;
    // std::cout << Indent(1) << "    LoadedSites: " << LoadedSites << std::endl;
    // std::cout << Indent(1) << "    ActiveSites: " << ActiveSites << std::endl;

    PD3xDeviceSetupCacheManager *cacheMgrPtr = PD3xDeviceSetupCacheManager::getInstance();
    if (cacheMgrPtr == NULL) {
        std::cout << "Error: PD3x_DEVICESETUP::Write() - Internal error (cacheMgrPtr == NULL) detected." << std::endl;
        return;
    }

    if (!cacheMgrPtr->validatePD3xDeviceSetupCache(*dssPtr))
        return;

    switch (dssPtr->Action) {
    case UTL_DeviceSetupTaskAction::PREP:
        cacheMgrPtr->prepPD3xDeviceSetupCache(*dssPtr);
        break;
    case UTL_DeviceSetupTaskAction::EXECUTE:
        cacheMgrPtr->executePD3xDeviceSetupCache(*dssPtr);
        break;
    case UTL_DeviceSetupTaskAction::CLEAR:
        cacheMgrPtr->clearPD3xDeviceSetupCache(*dssPtr);
        break;
    case UTL_DeviceSetupTaskAction::DUMP:
        if (dssPtr->UniqueID == 9999) {
            cacheMgrPtr->dump(0);
        }
        else {
            PD3xDeviceSetupCache* cachePtr = cacheMgrPtr->getPD3xDeviceSetupCache(dssPtr->UniqueID);
            if (cachePtr != NULL) {
                cachePtr->dump(0);
            }
            else {
                std::cout << "Error: PD3x_DEVICESETUP::Write(Task: DUMP, UniqueID: " << dssPtr->UniqueID << ") - cache not found" << std::endl;
            }
        }
        break;
    default:
        std::cout << "Error: PD3x_DEVICESETUP::Write() - Unsupported Action " << (int)(dssPtr->Action) << " detected" << std::endl;
        break;
    }
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

bool PD3x_DRIVER::CapSupport(const std::string& key, const std::string& value)
{
    if (key.compare("devicesetup") == 0) {
        PD3xDeviceSetupCacheManager *cacheMgrPtr = PD3xDeviceSetupCacheManager::getInstance();
        if (cacheMgrPtr == NULL) {
            std::cout << "Error: DeviceSetupDump() - Internal error (cacheMgrPtr == NULL) detected." << std::endl;
            return false;
        }
        uint64_t uniqueID = 9999;
        if (value.length() > 0) {
            uniqueID = std::stoull(value.c_str());
        }
        if (uniqueID == 9999) {
            cacheMgrPtr->dump(0);
        }
        else {
            PD3xDeviceSetupCache* cachePtr = cacheMgrPtr->getPD3xDeviceSetupCache(uniqueID);
            if (cachePtr != NULL) {
                cachePtr->dump(0);
            }
            else {
                std::cout << "Error: DeviceSetupDump() - PD3xDeviceSetupCache with UniqueID: " << uniqueID << " not found." << std::endl;
                return false;
            }
        }
        return true;
    }
    return false;
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

void PD3x_DRIVER::InitializeDeviceSetup()
{
    pd3xHwAttr = PD3x_DRIVER::GetPD3xHWAttrFilter();
    propMgr = GetPropertyManager();

    prPD3xRlv = static_cast<UTL_PROPERTY_FLOAT_PM1D*>(GetProperty(DIGITAL_PR_RLV));
    prPD3xVih = static_cast<UTL_PROPERTY_FLOAT_PM1D*>(GetProperty(DIGITAL_PR_VIH));
    prPD3xVil = static_cast<UTL_PROPERTY_FLOAT_PM1D*>(GetProperty(DIGITAL_PR_VIL));
    prPD3xIoh = static_cast<UTL_PROPERTY_FLOAT_PM1D*>(GetProperty(DIGITAL_PR_IOH));
    prPD3xIol = static_cast<UTL_PROPERTY_FLOAT_PM1D*>(GetProperty(DIGITAL_PR_IOL));
    prPD3xVoh = static_cast<UTL_PROPERTY_FLOAT_PM1D*>(GetProperty(DIGITAL_PR_VOH));
    prPD3xVol = static_cast<UTL_PROPERTY_FLOAT_PM1D*>(GetProperty(DIGITAL_PR_VOL));
    prPD3xVref = static_cast<UTL_PROPERTY_FLOAT_PM1D*>(GetProperty(DIGITAL_PR_VREF));
 
    RegisterProperty(new PD3x_DEVICESETUP());
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
