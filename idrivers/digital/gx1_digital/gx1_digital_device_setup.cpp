// *****************************************************************************
// gx1_digital_device_setup.cpp
// This is the physical driver for the DeviceSetup support of the gx1 digital.
// *****************************************************************************

#include <UnisonDriver.h>
#include "gx1_digital.h"
#include "gx1_digital_levels.h"
#include "gx1_digital_pin_states.h"
#include "dev/UTLDeviceSetupSupport.h"
#include "cal_support/GXModesCache.h"
#include "gx1_digital_hwaccess.h"
#include "gx_support/GXDigitalSupport.h"
#include "registers/PHX_GX1.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/ResourceMemory.h"
#include "UNO_DeviceSetupEnums.h"

using namespace LTXC;
using namespace LTXC::PHX_GX1::SEG1;
using namespace LTXC::PHX_GX1::SEG1::STG;
using namespace LTXC::PHX_GX1::SEG1::PE;
using namespace std;

namespace { // File private namespace.
    const double V_RES_HALF_LSB(DRH_REF_VAL_LSB / 2);
    const double LEVEL_MIN_HS_LIMIT(LEVEL_MIN_HS - V_RES_HALF_LSB);
    const double LEVEL_MAX_HS_LIMIT(LEVEL_MAX_HS + V_RES_HALF_LSB);
    const double LEVEL_MAX_FE_LIMIT(LEVEL_MAX_FE + V_RES_HALF_LSB); // FastEdge, or SuperSpeed
    GXModesCache *modeCache = NULL;
    utl_HWAttr gxHwAttr;
    int ERROR_NUM = 10;

    class Indent {
        int level;
    public:
        Indent(int lvl) : level(lvl) { /* Intentionally left blank */ }
        friend ostream& operator<<(ostream& os, const Indent& obj) {
            for (int ii = 0; ii < obj.level; ++ii) {
                os << "    ";
            }
            return os;
        }
    };

    UTL_PROPERTY_FLOAT_PM1D* prGx1Rlv;
    UTL_PROPERTY_FLOAT_PM1D* prGx1Vih;
    UTL_PROPERTY_FLOAT_PM1D* prGx1Vil;
    UTL_PROPERTY_FLOAT_PM1D* prGx1Voh;
    UTL_PROPERTY_FLOAT_PM1D* prGx1Vol;
    UTL_PROPERTY_FLOAT_PM1D* prGx1Vref;
    GX1_DRIVESTATE* prGx1DrvState;
    UTL_PROPERTY_MANAGER *propMgr;
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
class Gx1TaskBase
{
public:
    Gx1TaskBase(unsigned int regAddr) : REG_ADDR(regAddr), taskIndexList(), rtvTaskIndexList(), taskList()
    {
        // Intentionally left blank.
    }
    virtual ~Gx1TaskBase() {  /*Intentionally left blank.*/ }

    virtual bool validate(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task) = 0;
    virtual void updateCache(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task) = 0;
    virtual void updateRtvCache(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task) = 0;
    virtual bool validateRtv(const UTL_DeviceSetupTask& task);
    virtual void execute(const UTL_DeviceSetupStruct& dss);
    virtual void dump(int lvl = 0) const;
    virtual void updateUnisonCache(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task)
    {
        // If the property has unsison cache, this mehtod shall be implemented.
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

    Gx1TaskBase(const Gx1TaskBase&);            // No copy constructor
    Gx1TaskBase& operator=(const Gx1TaskBase&); // No assignment operator
};

bool Gx1TaskBase::validateRtv(const UTL_DeviceSetupTask& task)
{
    utl_IPinML iPins(UTL_GetInternalPinML(task.Pins));
    iPins.SetFilter(gxHwAttr);
    // Need to stuff the PropertyManager in context before using it.
    UTL_PROPERTY_MANAGER::StuffContext stuffer(propMgr, task.Pins);

    return validate(iPins, task);
}

void Gx1TaskBase::execute(const UTL_DeviceSetupStruct& /* dss */)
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
        }
    }
    // Update RTV cache values.
    for (auto cacheItr(rtvValueCache.iteratePerValue()); !cacheItr.atEnd(); ++cacheItr) {
        for (Core::SegmentRsrcIter segItr(cacheItr.getResource()); !segItr.atEnd(); ++segItr) {
            reg.setResource((*segItr));
            reg.write(REG_ADDR, cacheItr.data());
        }
    }
}

void Gx1TaskBase::dump(int lvl) const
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

class Gx1LevelsValidator : public UTL_PROPERTY_FLOAT_PM1D
{
public:
    Gx1LevelsValidator(int id) : UTL_PROPERTY_FLOAT_PM1D((DIGITAL_PR)id, UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_READ), 0, 0.0)
    {
        // Intentionally left blank.    
    }

    void GetConstraints (const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const override
    {
        prLevels->GetConstraints(pins, min, max);
    }

    void GetConstraints(double &min, double &max) const override
    {
        prLevels->GetConstraints(min, max);
    }

    void setLevelProperty(UTL_PROPERTY_FLOAT_PM1D* prLevel)
    {
        prLevels = prLevel;
        SetDriver(prLevels->GetDriver());
    }
private:
    UTL_PROPERTY_FLOAT_PM1D* prLevels;
};

class Gx1LevelsTask : public Gx1TaskBase
{
public:
    Gx1LevelsTask(XDB::REG_ADDR_TYPE regAddr, UTL_PROPERTY_FLOAT_PM1D* property) : Gx1TaskBase(regAddr), prLevels(property), prGx1LevelsValidator(property->GetID())
    {
        // Intentionally left blank.
    }

    bool validate(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task) override;
    void updateCache(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task) override;
    void updateRtvCache(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task) override;

protected:
    virtual unsigned short convertValueToHex(const double value) { return GX_DigitalHwAccess().convertVoltToHex(value); }

private:
    UTL_PROPERTY_FLOAT_PM1D* prLevels;
    Gx1LevelsValidator prGx1LevelsValidator;
};

bool Gx1LevelsTask::validate(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task)
{
    SV_TYPE the_type = task.Value.GetType();
    SV_CONFIG the_config = task.Value.GetConfig();
    if ((the_type != SV_FLOAT) || ((the_config != SV_SCALAR_S) && (the_config != SV_SCALAR_M))) {
        std::ostringstream stm;
        stm << LTXC::UTL_PHX_DIGITAL_TYPE_GX1 << ": Invalid unison variable type detected. Expected Type: SV_FLOAT, Config: SC_SCALAR_S, SC_SCALAR_M for Task:" << task.CxtInfo << "\n"
            << "Value Type: " <<  the_type << "\n"
            << "Value Config: " <<  the_config << "\n";
        UTL_ReportError(UTL_ERR_TYPE_MISMATCH,
                        stm.str().c_str(),
                        task.Pins,
                        NO_SITES, task.Value, __FILE__, __LINE__);
        return false;
    }

    if (task.TaskEnum == UTL_DeviceSetupTaskEnum::Vil || task.TaskEnum == UTL_DeviceSetupTaskEnum::Vih || task.TaskEnum == UTL_DeviceSetupTaskEnum::Vref) {
        const FloatM& value(static_cast<const FloatM&>(task.Value));
        FloatM1D valueM1D(iPins.GetNumPins(), value);
        prGx1LevelsValidator.setLevelProperty(prLevels);
        if (!prGx1LevelsValidator.Validate(iPins, valueM1D)) {
            return false;
        }

        Core::Resource HVlevel;
        Core::Resource HSlevel;
        Core::Resource FElevel;
        if (value.GetDataConfig() == SV_SCALAR_S) {
            double val = value.GetScalarValue();
            if ( val < LEVEL_MIN_HS_LIMIT || val > LEVEL_MAX_HS_LIMIT )
                HVlevel += iPins.GetFilteredTesterBusResource();
            else if ( val > LEVEL_MAX_FE_LIMIT )
                HSlevel += iPins.GetFilteredTesterBusResource();
            else
                FElevel += iPins.GetFilteredTesterBusResource();
        }
        else {
            utl_IPinMLIter piter;
            utl_IRFloatMIter valueiter (value, piter);
            for (piter = iPins.Begin(); !piter.End(); piter++){
                const Core::ResourceItem & resNum = (*piter).GetTesterBusResourceItem(); 
                if ( *valueiter < LEVEL_MIN_HS_LIMIT || *valueiter > LEVEL_MAX_HS_LIMIT )
                    HVlevel += resNum;
                else if ( *valueiter > LEVEL_MAX_FE_LIMIT )
                    HSlevel += resNum;
                else
                    FElevel += resNum;
            }
        }        
        Cosmos::BitMask PowerModeMaskMSB, PowerModeMaskLSB, LevelsMaskMSB, LevelsMaskLSB;
        GXModesCache::BitMaskPair PowerModeMask (PowerModeMaskMSB, PowerModeMaskLSB);
        GXModesCache::BitMaskPair LevelsMask (LevelsMaskMSB, LevelsMaskLSB);
        modeCache->getSetMasks(PowerModeMask, LevelsMask);
        modeCache->setLevelsModeChange(HVlevel, GX::HighVoltage); //HV mode
        modeCache->setLevelsModeChange(HSlevel, GX::HighSpeed); //HS mode
        modeCache->setLevelsModeChange(FElevel, GX::FastEdge); //Fast Edge or SuperSpeed mode

        return true;
    }
    else {
        FloatM1D value(iPins.GetNumPins(), (static_cast<const FloatM &>(task.Value)));
        return prLevels->Validate(iPins, value);
    }
}

void Gx1LevelsTask::updateCache(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task)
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

void Gx1LevelsTask::updateRtvCache(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task)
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

class Gx1VihTask : public Gx1LevelsTask
{
public:
    Gx1VihTask() : Gx1LevelsTask(DRH_REF, prGx1Vih)
    {
        // Intentionally left blank.
    }

    void updateUnisonCache(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task) override;
};

void Gx1VihTask::updateUnisonCache(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task)
{
    const BasicVar& bVar = task.Value;
    if (bVar.GetDataConfig() & SV_SCALAR_S) {
        const double scalarValue((static_cast<const FloatM &>(bVar)).GetScalarValue());
        modeCache->setLevelValue(iPins.GetFilteredTesterBusResource(), PHX_GX1::GX1CalApplicator::GX1_CAL_TYPE_VIH, scalarValue);
    }
    else {
        const FloatM& value(task.Value.GetFloatM());
        utl_IPinMLIter pinItr;
        utl_IRFloatMIter ivalue(value, pinItr);
        for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
            modeCache->setLevelValue(pinItr->GetTesterBusResourceItem(), PHX_GX1::GX1CalApplicator::GX1_CAL_TYPE_VIH, *ivalue);
        }
    }
}

class Gx1VilTask : public Gx1LevelsTask
{
public:
    Gx1VilTask() : Gx1LevelsTask(DRL_REF, prGx1Vil)
    {
        // Intentionally left blank.
    }

    void updateUnisonCache(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task) override;
};

void Gx1VilTask::updateUnisonCache(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task)
{
    const BasicVar& bVar = task.Value;
    if (bVar.GetDataConfig() & SV_SCALAR_S) {
        const double scalarValue((static_cast<const FloatM &>(bVar)).GetScalarValue());
        modeCache->setLevelValue(iPins.GetFilteredTesterBusResource(), PHX_GX1::GX1CalApplicator::GX1_CAL_TYPE_VIL, scalarValue);
    }
    else {
        const FloatM& value(task.Value.GetFloatM());
        utl_IPinMLIter pinItr;
        utl_IRFloatMIter ivalue(value, pinItr);
        for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
            modeCache->setLevelValue(pinItr->GetTesterBusResourceItem(), PHX_GX1::GX1CalApplicator::GX1_CAL_TYPE_VIL, *ivalue);
        }
    }
}

class Gx1VolTask : public Gx1LevelsTask
{
public:
    Gx1VolTask() : Gx1LevelsTask(CMPL_TH_REF, prGx1Vol)
    {
        // Intentionally left blank.
    }
};

class Gx1VohTask : public Gx1LevelsTask
{
public:
    Gx1VohTask() : Gx1LevelsTask(CMPH_TH_REF, prGx1Voh)
    {
        // Intentionally left blank.
    }
};

class Gx1VrefTask : public Gx1LevelsTask
{
public:
    Gx1VrefTask() : Gx1LevelsTask(VTERM_REF, prGx1Vref)
    {
        // Intentionally left blank.
    }

    void updateUnisonCache(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task) override;
};

void Gx1VrefTask::updateUnisonCache(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task)
{
    const BasicVar& bVar = task.Value;
    if (bVar.GetDataConfig() & SV_SCALAR_S) {
        const double scalarValue((static_cast<const FloatM &>(bVar)).GetScalarValue());
        modeCache->setLevelValue(iPins.GetFilteredTesterBusResource(), PHX_GX1::GX1CalApplicator::GX1_CAL_TYPE_VTT, scalarValue);
    }
    else {
        const FloatM& value(task.Value.GetFloatM());
        utl_IPinMLIter pinItr;
        utl_IRFloatMIter ivalue(value, pinItr);
        for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
            modeCache->setLevelValue(pinItr->GetTesterBusResourceItem(), PHX_GX1::GX1CalApplicator::GX1_CAL_TYPE_VTT, *ivalue);
        }
    }
}

class Gx1RlvTask : public Gx1LevelsTask
{
public:
    Gx1RlvTask() : Gx1LevelsTask(RLOAD_VAL, prGx1Rlv)
    {
        // Intentionally left blank.
    }

    bool validate(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task) override
    {
        // This property is implemented without validate.
        return true;
    }

    void updateUnisonCache(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task) override;
protected:
    unsigned short convertValueToHex(const double rlv) { return GX_DigitalHwAccess().convertRlvToHex(rlv); }
};

void Gx1RlvTask::updateUnisonCache(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task)
{
    const BasicVar& bVar = task.Value;
    utl_IPinMLIter pinItr;
    if (bVar.GetDataConfig() & SV_SCALAR_S) {
        const double scalarValue((static_cast<const FloatM &>(bVar)).GetScalarValue());
        for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
            prGx1Rlv->SetCache(pinItr->GetInstance(), scalarValue);
        }
    }
    else {
        const FloatM& value(task.Value.GetFloatM());
        utl_IRFloatMIter ivalue(value, pinItr);
        for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
            prGx1Rlv->SetCache(pinItr->GetInstance(), *ivalue);
        }
    }
}

template <typename DSEnum>
class Gx1ModeStateTask : public Gx1TaskBase
{
public:
    Gx1ModeStateTask(XDB::REG_ADDR_TYPE regAddr) : Gx1TaskBase(regAddr)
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
void Gx1ModeStateTask<DSEnum>::updateCache(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task)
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
void Gx1ModeStateTask<DSEnum>::updateRtvCache(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task)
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

class Gx1DriveModeTask : public Gx1ModeStateTask<DS_DriveMode>
{
public:
    Gx1DriveModeTask() : Gx1ModeStateTask<DS_DriveMode>(TG_PEFMT)
    {
        // Intentionally left blank.
    }
    bool validate(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task) override;

protected:
    unsigned int get_reg_value(DS_DriveMode drvMode) override;
    // DIGITAL_DRV_MODE convertEnum(DS_DriveMode drvMode);

private:
    // duplicated from gx1_digital_hwaccess.cpp
    static const unsigned int TG_PEFMT_FIOE_PAT = 0x00000000;
    static const unsigned int TG_PEFMT_FIOE_OFF = 0x00004000;
    static const unsigned int TG_PEFMT_FIOE_ON  = 0x00006000;
    static const unsigned int TG_PEFMT_FDAT_PAT = 0x00000000;
    static const unsigned int TG_PEFMT_FDAT_LO  = 0x00000800;
    static const unsigned int TG_PEFMT_FDAT_HI  = 0x00000C00;
};

/* Not using now
DIGITAL_DRV_MODE Gx1DriveModeTask::convertEnum(DS_DriveMode drvMode)
{
    switch (drvMode) {
        case DS_DriveMode::Pattern:
            return DIGITAL_DRV_MODE_PATTERN;
        case DS_DriveMode::Low:
            return DIGITAL_DRV_MODE_LOW;
        case DS_DriveMode::High:
            return DIGITAL_DRV_MODE_HIGH;
        case DS_DriveMode::Off:
            return DIGITAL_DRV_MODE_OFF;
        case DS_DriveMode::On:
            return DIGITAL_DRV_MODE_ON;
        default:
            return DIGITAL_DRV_MODE_PATTERN;
    }
}
*/

bool Gx1DriveModeTask::validate(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task)
{
    const BasicVar& bVar = task.Value;
    if (bVar.GetDataConfig() & SV_SCALAR_S) {
        const DS_DriveMode scalarValue((static_cast<const DSDriveModeM &>(bVar)).GetScalarValue());
        if ((scalarValue != DS_DriveMode::Pattern) && (scalarValue != DS_DriveMode::Low) && (scalarValue != DS_DriveMode::High) && (scalarValue != DS_DriveMode::Off) && (scalarValue != DS_DriveMode::On)) {
            // unreachable: no other DS_DriveMode::<mode> exist
            std::ostringstream stm;
            stm << LTXC::UTL_PHX_DIGITAL_TYPE_GX1 << ": Invalid DeviceSetup DriveMode task value detected in \'" << task.CxtInfo << "\'." << std::endl << "Supported DriveMode task values are: Pattern, Low, High, Off and On.";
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
            if ((value != DS_DriveMode::Pattern) && (value != DS_DriveMode::Low) && (value != DS_DriveMode::High) && (value != DS_DriveMode::Off) && (value != DS_DriveMode::On)) {
                std::ostringstream stm;
                stm << LTXC::UTL_PHX_DIGITAL_TYPE_GX1 << ": Invalid DeviceSetup DriveMode task value detected in \'" << task.CxtInfo << "\'." << std::endl
                    << "Supported DriveMode task values are: Pattern, Low, High, Off and On.";
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, stm.str().c_str(), NO_SITES, bVar, __FILE__, __LINE__);
                return false;
            }
        }
    }
    return true;
}

unsigned int Gx1DriveModeTask::get_reg_value(DS_DriveMode drvMode)
{
    unsigned int TG_PEFMT_val = TG_PEFMT_FIOE_WE | TG_PEFMT_FDAT_WE ;
    switch (drvMode) {
        case DS_DriveMode::Pattern:
            TG_PEFMT_val |= TG_PEFMT_FIOE_PAT | TG_PEFMT_FDAT_PAT;
            break;
        case DS_DriveMode::Low:
            TG_PEFMT_val |= TG_PEFMT_FIOE_ON | TG_PEFMT_FDAT_LO;
            break;
        case DS_DriveMode::High:
            TG_PEFMT_val |= TG_PEFMT_FIOE_ON | TG_PEFMT_FDAT_HI;
            break;
        case DS_DriveMode::On:
            TG_PEFMT_val |= TG_PEFMT_FIOE_WE | TG_PEFMT_FIOE_ON ; // Force Driver On
            break;
        case DS_DriveMode::Off:
            TG_PEFMT_val |= TG_PEFMT_FIOE_WE | TG_PEFMT_FIOE_OFF;  // Force Driver Off
            break;
        default:
            break;
    }
    return TG_PEFMT_val;
}

class Gx1CompareModeTask : public Gx1ModeStateTask<DS_CompareMode>
{
public:
    Gx1CompareModeTask() : Gx1ModeStateTask<DS_CompareMode>(PSR_MODE_STB)
    {
        // Intentionally left blank.
    }

    void updateUnisonCache(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task) override;
    bool validate(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task) override;

protected:
    unsigned int get_reg_value(DS_CompareMode cmpMode) override;
    // DIGITAL_CMP_MODE convertEnum(DS_CompareMode cmpMode);
};

/* Not using now
DIGITAL_CMP_MODE Gx1CompareModeTask::convertEnum(DS_CompareMode cmpMode)
{
    switch (cmpMode) {
        case DS_CompareMode::Pattern:
            return DIGITAL_CMP_MODE_PATTERN;
        case DS_CompareMode::Mask:
            return DIGITAL_CMP_MODE_MASK;
        default:
            return DIGITAL_CMP_MODE_MASK;
    }
}
*/

unsigned int Gx1CompareModeTask::get_reg_value(DS_CompareMode cmpMode)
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

bool Gx1CompareModeTask::validate(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task)
{
    const BasicVar& bVar = task.Value;
    if (bVar.GetDataConfig() & SV_SCALAR_S) {
        const DS_CompareMode scalarValue((static_cast<const DSCompareModeM &>(bVar)).GetScalarValue());
        if ((scalarValue != DS_CompareMode::Pattern) && (scalarValue != DS_CompareMode::Mask)) {
            // unreachable: no other DS_CompareMode::<mode> exist
            std::ostringstream stm;
            stm << LTXC::UTL_PHX_DIGITAL_TYPE_GX1 << ": Invalid DeviceSetup CompareMode task value detected in \'" << task.CxtInfo << "\'." << std::endl << "Supported CompareMode task values are: Pattern and Mask.";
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
                std::ostringstream stm;
                stm << LTXC::UTL_PHX_DIGITAL_TYPE_GX1 << ": Invalid DeviceSetup CompareMode task value detected in \'" << task.CxtInfo << "\'." << std::endl
                    << "Supported CompareMode task values are: Pattern and Mask.";
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, stm.str().c_str(), NO_SITES, bVar, __FILE__, __LINE__);
                return false;
            }
        }
    }
    return true;
}

void Gx1CompareModeTask::updateUnisonCache(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task)
{
    const BasicVar& bVar = task.Value;
    if (bVar.GetDataConfig() & SV_SCALAR_S) {
        const DS_CompareMode scalarValue((static_cast<const DSCompareModeM &>(bVar)).GetScalarValue());
        switch (scalarValue) {
            case DS_CompareMode::Pattern: {
                GX::WFCompilerManager::instance()->UpdateSetCompareMode(iPins.GetFilteredTesterBusResource(), true);
                break;
            }
            case DS_CompareMode::Mask: {
                GX::WFCompilerManager::instance()->UpdateSetCompareMode(iPins.GetFilteredTesterBusResource(), false);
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
                    GX::WFCompilerManager::instance()->UpdateSetCompareMode(pinItr->GetTesterBusResourceItem(), true);
                    break;
                }
                case DS_CompareMode::Mask: {
                    GX::WFCompilerManager::instance()->UpdateSetCompareMode(pinItr->GetTesterBusResourceItem(), false);
                    break;
                }
                default:
                    break;
            }
        }
    }
}

class Gx1LoadModeTask : public Gx1ModeStateTask<DS_LoadMode>
{
public:
    Gx1LoadModeTask() : Gx1ModeStateTask<DS_LoadMode>(TG_MODE_DRV)
    {
        // Intentionally left blank.
    }
    bool validate(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task) override;

protected:
    unsigned int get_reg_value(DS_LoadMode loadMode) override;
    // DIGITAL_LOAD_MODE convertEnum(DS_LoadMode loadMode);
};

/* Not using now
DIGITAL_LOAD_MODE Gx1LoadModeTask::convertEnum(DS_LoadMode loadMode)
{
    switch (loadMode) {
        case DS_LoadMode::Off:
            return DIGITAL_LD_MODE_OFF;
        case DS_LoadMode::VTT:
            return DIGITAL_LD_MODE_VTT;
        case DS_LoadMode::Rload:
            return DIGITAL_LD_MODE_RLOAD;
        default:
            return DIGITAL_LD_MODE_OFF;
    }
}
*/

unsigned int Gx1LoadModeTask::get_reg_value(DS_LoadMode loadMode)
{
    unsigned int TG_MODE_DRV_val = TG_MODE_DRV_TERM_RLOAD_WE | TG_MODE_DRV_TERM_VTT_WE;
    switch (loadMode) {
        case DS_LoadMode::VTT:
            TG_MODE_DRV_val |= TG_MODE_DRV_TERM_VTT;
            break;
        case DS_LoadMode::Rload:
            TG_MODE_DRV_val |= TG_MODE_DRV_TERM_RLOAD;
            break;
        default:
            break;
    }
    return TG_MODE_DRV_val;
}

bool Gx1LoadModeTask::validate(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task)
{
    const BasicVar& bVar = task.Value;
    if (bVar.GetDataConfig() & SV_SCALAR_S) {
        const DS_LoadMode scalarValue((static_cast<const DSLoadModeM &>(bVar)).GetScalarValue());
        if ((scalarValue != DS_LoadMode::Off) && (scalarValue != DS_LoadMode::VTT) && (scalarValue != DS_LoadMode::Rload)) {
            // unreachable: no other DS_LoadMode::<mode> exist
            std::ostringstream stm;
            stm << LTXC::UTL_PHX_DIGITAL_TYPE_GX1 << ": Invalid DeviceSetup LoadMode task value detected in \'" << task.CxtInfo << "\'." << std::endl << "Supported LoadMode task values are: Off, VTT and Rload.";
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
            if ((value != DS_LoadMode::Off) && (value != DS_LoadMode::VTT) && (value != DS_LoadMode::Rload)) {
                std::ostringstream stm;
                stm << LTXC::UTL_PHX_DIGITAL_TYPE_GX1 << ": Invalid DeviceSetup LoadMode task value detected in \'" << task.CxtInfo << "\'." << std::endl
                    << "Supported LoadMode task values are: Off, VTT and Rload.";
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, stm.str().c_str(), NO_SITES, bVar, __FILE__, __LINE__);
                return false;
            }
        }
    }
    return true;
}

class Gx1DriveStateTask : public Gx1ModeStateTask<DS_DriveState>
{
public:
    Gx1DriveStateTask() : Gx1ModeStateTask<DS_DriveState>(TG_PEFMT)
    {
        GX1DriveStateStored = prGx1DrvState->getDriveStateStored();
    }
    bool validate(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task) override;
    void updateUnisonCache(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task) override;
protected:
    unsigned int get_reg_value(DS_DriveState drvState) override;
    DIGITAL_DRV_STATE convertEnum(DS_DriveState drvState);
private:
    GX1_DRIVESTATE_STORED* GX1DriveStateStored;
};

DIGITAL_DRV_STATE Gx1DriveStateTask::convertEnum(DS_DriveState drvState)
{
    switch (drvState) {
        case DS_DriveState::Low:
            return DIGITAL_DRV_STATE_LOW;
        case DS_DriveState::High:
            return DIGITAL_DRV_STATE_HIGH;
        case DS_DriveState::Off:
            return DIGITAL_DRV_STATE_OFF;
        default:
            return DIGITAL_DRV_STATE_OFF;
    }
}
unsigned int Gx1DriveStateTask::get_reg_value(DS_DriveState drvState)
{
    unsigned int TG_PEFMT_SIOE_val(0);
    switch(drvState)
    {
        case DS_DriveState::Off:
            //Pin Electronics Formater
            TG_PEFMT_SIOE_val = TG_PEFMT_SIOE_WE | (0 << TG_PEFMT_SIOE_OFFSET); //0: OFF
            break;
        case DS_DriveState::Low:
            //Pin Electronics Formater
            TG_PEFMT_SIOE_val = TG_PEFMT_SIOE_WE | (1 << TG_PEFMT_SIOE_OFFSET) | //1: ON
                TG_PEFMT_SDAT_WE | (0 << TG_PEFMT_SDAT_OFFSET); //0:LOW
            break;
        case DS_DriveState::High:
            //Pin Electronics Formater
            TG_PEFMT_SIOE_val = TG_PEFMT_SIOE_WE | (1 << TG_PEFMT_SIOE_OFFSET) | //1: ON
                TG_PEFMT_SDAT_WE | (1 << TG_PEFMT_SDAT_OFFSET) ; //1: HIGH
            break;
        default:
            break;
    }
    return TG_PEFMT_SIOE_val;
}

bool Gx1DriveStateTask::validate(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task)
{
    const BasicVar& bVar = task.Value;
    if (bVar.GetDataConfig() & SV_SCALAR_S) {
        const DS_DriveState scalarValue((static_cast<const DSDriveStateM &>(bVar)).GetScalarValue());
        if ((scalarValue != DS_DriveState::Off) && (scalarValue != DS_DriveState::Low) && (scalarValue != DS_DriveState::High)) {
            // unreachable: no other DS_DriveState::<state> exist
            std::ostringstream stm;
            stm << LTXC::UTL_PHX_DIGITAL_TYPE_GX1 << ": Invalid DeviceSetup DriveState task value detected in \'" << task.CxtInfo << "\'." << std::endl << "Supported DriveState task values are: Off, Low and High.";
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
            if ((value != DS_DriveState::Off) && (value != DS_DriveState::Low) && (value != DS_DriveState::High)) {
                std::ostringstream stm;
                stm << LTXC::UTL_PHX_DIGITAL_TYPE_GX1 << ": Invalid DeviceSetup DriveState task value detected in \'" << task.CxtInfo << "\'." << std::endl
                    << "Supported DriveState task values are: Off, Low and High.";
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, stm.str().c_str(), NO_SITES, bVar, __FILE__, __LINE__);
                return false;
            }
        }
    }
    return true;
}

void Gx1DriveStateTask::updateUnisonCache(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task)
{
    const BasicVar& bVar = task.Value;
    utl_IPinMLIter pinItr;
    if (bVar.GetDataConfig() & SV_SCALAR_S) {
        const DS_DriveState scalarValue((static_cast<const DSDriveStateM &>(bVar)).GetScalarValue());
        const DIGITAL_DRV_STATE drv_value(convertEnum(scalarValue));
        for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
            GX1DriveStateStored->SetCache(pinItr->GetInstance(), drv_value);
        }
    }
    else {
        const DSDriveStateM& value(static_cast<const DSDriveStateM &>(bVar));
        utl_IREnumMIter ivalue(value, pinItr);
        for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
            const DS_DriveState ds_value(static_cast<const DS_DriveState>(*ivalue));
            const DIGITAL_DRV_STATE drv_value(convertEnum(ds_value));
            GX1DriveStateStored->SetCache(pinItr->GetInstance(), drv_value);
        }
    }
}

// ---------------------------------------------------------------------------



class Gx1IolIohTask : public Gx1TaskBase
{
public:
    Gx1IolIohTask() : Gx1TaskBase(0)
    {
    }

    virtual bool validate(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task) override { return true;}
    virtual void execute(const UTL_DeviceSetupStruct& dss) override {}
    virtual void updateCache(const utl_IPinML&, const UTL_DeviceSetupTask&) override {}
    virtual void updateRtvCache(const utl_IPinML&, const UTL_DeviceSetupTask&) override {}
    virtual void updateUnisonCache(const utl_IPinML&, const UTL_DeviceSetupTask&) override {}
};


// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------


class GxDeviceSetupCache {
public:
    GxDeviceSetupCache(const uint64_t uId);
    virtual ~GxDeviceSetupCache();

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
    std::map<UTL_DeviceSetupTaskEnum, Gx1TaskBase*> taskCaches;
    bool isDataValid;
    std::string errorCxtInfo;

    GxDeviceSetupCache(const GxDeviceSetupCache&);            // No copy constructor
    GxDeviceSetupCache& operator=(const GxDeviceSetupCache&); // No assignment operator
};

GxDeviceSetupCache::GxDeviceSetupCache(const uint64_t uId) :
    cacheUniqueID(uId),
    cacheGlobalTransactionCount(-1),
    isDataValid(false),
    errorCxtInfo()
{
    /* Intentionally left blank */
}

GxDeviceSetupCache::~GxDeviceSetupCache()
{
    for (auto it = taskCaches.begin(); it != taskCaches.end(); ++it) {
        delete (it->second);
    }
}


uint64_t GxDeviceSetupCache::getGlobalTransactionCount() const
{
    return cacheGlobalTransactionCount;
}

void GxDeviceSetupCache::setGlobalTransactionCount(uint64_t GlobalTransactionCount)
{
    cacheGlobalTransactionCount = GlobalTransactionCount;
}

bool GxDeviceSetupCache::validate(const UTL_DeviceSetupStruct& dss)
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
                        iPins.SetFilter(gxHwAttr);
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
            if (iPinsHwTypes.Contains(gxHwAttr)) {
                Gx1TaskBase* cacher = nullptr;
                iPins.SetFilter(gxHwAttr);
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
                            cacher = new Gx1VilTask();
                            break;
                        case UTL_DeviceSetupTaskEnum::Vih:
                            cacher = new Gx1VihTask();
                            break;
                        case UTL_DeviceSetupTaskEnum::Vol:
                            cacher = new Gx1VolTask();
                            break;
                        case UTL_DeviceSetupTaskEnum::Voh:
                            cacher = new Gx1VohTask();
                            break;
                        case UTL_DeviceSetupTaskEnum::Rlv:
                            cacher = new Gx1RlvTask();
                            break;
                        case UTL_DeviceSetupTaskEnum::Vref:
                            cacher = new Gx1VrefTask();
                            break;
                        case UTL_DeviceSetupTaskEnum::DriveMode:
                            cacher = new Gx1DriveModeTask();
                            break;
                        case UTL_DeviceSetupTaskEnum::LoadMode:
                            cacher = new Gx1LoadModeTask();
                            break;
                        case UTL_DeviceSetupTaskEnum::CompareMode:
                            cacher = new Gx1CompareModeTask();
                            break;
                        case UTL_DeviceSetupTaskEnum::DriveState:
                            cacher = new Gx1DriveStateTask();
                            break;
                        case UTL_DeviceSetupTaskEnum::Iol: 
                        case UTL_DeviceSetupTaskEnum::Ioh: 
                             cacher = new Gx1IolIohTask();
                            break;
                        default: 
                            std::ostringstream stm;
                            stm << LTXC::UTL_PHX_DIGITAL_TYPE_GX1 << ": Invalid DeviceSetup task detected in \'" << setupTask.CxtInfo << "\'." << std::endl;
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
            stm << LTXC::UTL_PHX_DIGITAL_TYPE_GX1 << ": One or more rows of DeviceSetup failed to resolve, therefore the execution is not done.\n"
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
        stm << LTXC::UTL_PHX_DIGITAL_TYPE_GX1 << ": Invalid DeviceSetup task action detected." << std::endl
            << "Supported Action are: Prep, Exec, Clear and Dump.";
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, stm.str().c_str(), NO_SITES, static_cast<EnumS<UTL_DeviceSetupTaskAction>>(dss.Action), __FILE__, __LINE__);
        return false;
    }
}

void GxDeviceSetupCache::prepUpdate(const UTL_DeviceSetupStruct& dss)
{
    // Check global transaction count and process only Tasks with updated transaction count
    // std::cout << "getGlobalTransactionCount:" << getGlobalTransactionCount() << "\tdss.GlobalTransactionCount:" << dss.GlobalTransactionCount << "\n";
    if (getGlobalTransactionCount() != dss.GlobalTransactionCount) {
        for (auto& taskCache : taskCaches) {
            for (int taskIndex : taskCache.second->getTaskIndexList()) {
                const UTL_DeviceSetupTask& task(dss.Tasks[taskIndex]);
                if (task.TransactionCount != taskCache.second->getTransactionCount(taskIndex)) {
                    utl_IPinML iPins(UTL_GetInternalPinML(task.Pins));
                    iPins.SetFilter(gxHwAttr);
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

void GxDeviceSetupCache::execute(const UTL_DeviceSetupStruct& dss)
{
    // Iterate though all unique taskCahces and update HW for each of them
    for (auto& taskCache : taskCaches) {
        // Step 1: Update any RTV values before execute() is called. Also update Unison caches.
        for (int taskIndex : taskCache.second->getTaskIndexList()) {
            const UTL_DeviceSetupTask& task(dss.Tasks[taskIndex]);
            utl_IPinML iPins(UTL_GetInternalPinML(task.Pins));
            iPins.SetFilter(gxHwAttr);

            // Step 1a: Update RTV values in cache, before execute() below
            if (task.RtvFlag) {
                taskCache.second->updateRtvCache(iPins, task);
            }
            // Step 1b: Update Unison caches
            taskCache.second->updateUnisonCache(iPins, task);
        }
        // Step 2: Update the HW by calling execute()
        taskCache.second->execute(dss);
    }
}

void GxDeviceSetupCache::dump(int lvl) const
{
    std::cout << Indent(lvl) << "Start of GxDeviceSetupCache::dump(this=" << this << ", lvl=" << lvl << ")" << std::endl;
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
    std::cout << Indent(lvl) << "End   of GxDeviceSetupCache::dump()" << std::endl;
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

class GxDeviceSetupCacheManager
{
private:
    std::map<uint64_t, GxDeviceSetupCache *> CacheMap;

    GxDeviceSetupCacheManager();
    virtual ~GxDeviceSetupCacheManager();

public:
    static GxDeviceSetupCacheManager *getInstance();

    bool addGxDeviceSetupCache(const uint64_t uId, GxDeviceSetupCache* cachePtr);
    GxDeviceSetupCache* getGxDeviceSetupCache(uint64_t uId);

    bool validateGxDeviceSetupCache(const UTL_DeviceSetupStruct& dss);
    bool prepGxDeviceSetupCache(const UTL_DeviceSetupStruct& dss);
    bool executeGxDeviceSetupCache(const UTL_DeviceSetupStruct& dss);
    bool clearGxDeviceSetupCache(const UTL_DeviceSetupStruct& dss);

    void dump(int lvl = 0) const;

private:
    GxDeviceSetupCacheManager(const GxDeviceSetupCacheManager&);            // No copy constructor
    GxDeviceSetupCacheManager& operator=(const GxDeviceSetupCacheManager&); // No assignment operator
};

GxDeviceSetupCacheManager::GxDeviceSetupCacheManager() : CacheMap()
{
    // Intentionally left blank
}

GxDeviceSetupCacheManager::~GxDeviceSetupCacheManager()
{
    for (auto it = CacheMap.begin(); it != CacheMap.end(); ++it) {
        delete (it->second);
    }
}

GxDeviceSetupCacheManager *GxDeviceSetupCacheManager::getInstance()
{
    static GxDeviceSetupCacheManager *instance = NULL;
    if (instance == NULL) {
        instance = new GxDeviceSetupCacheManager();
    }
    return instance;
}

bool GxDeviceSetupCacheManager::addGxDeviceSetupCache(const uint64_t uId, GxDeviceSetupCache* cachePtr)
{
    CacheMap[uId] = cachePtr;
    cachePtr->setDataValidStatus(true);
    return true;
}

GxDeviceSetupCache* GxDeviceSetupCacheManager::getGxDeviceSetupCache(uint64_t uId)
{
    std::map<uint64_t, GxDeviceSetupCache *>::iterator it = CacheMap.find(uId);
    if (it != CacheMap.end()) {
        return (it->second);
    }
    return NULL;
}

bool GxDeviceSetupCacheManager::validateGxDeviceSetupCache(const UTL_DeviceSetupStruct& dss)
{
    std::map<uint64_t, GxDeviceSetupCache *>::iterator it = CacheMap.find(dss.UniqueID);
    if (it != CacheMap.end()) {
        bool isDataValid(it->second->validate(dss));
        it->second->setDataValidStatus(isDataValid);
        return isDataValid;
    }

    GxDeviceSetupCache* cachePtr = new GxDeviceSetupCache(dss.UniqueID);
    if (!cachePtr->validate(dss)) {
        delete cachePtr;
        return false;
    }

    addGxDeviceSetupCache(dss.UniqueID, cachePtr);
    return true;
}

bool GxDeviceSetupCacheManager::prepGxDeviceSetupCache(const UTL_DeviceSetupStruct& dss)
{
    std::map<uint64_t, GxDeviceSetupCache *>::iterator it = CacheMap.find(dss.UniqueID);
    if (it != CacheMap.end()) {
        // Need to update an existing GxDeviceSetupCache and validate
        it->second->prepUpdate(dss);
        return true;
    }
    return false;
}

bool GxDeviceSetupCacheManager::executeGxDeviceSetupCache(const UTL_DeviceSetupStruct& dss)
{
    std::map<uint64_t, GxDeviceSetupCache *>::iterator it = CacheMap.find(dss.UniqueID);
    if (it != CacheMap.end()) {
        it->second->execute(dss);
        return true;
    }
    return false;
}

bool GxDeviceSetupCacheManager::clearGxDeviceSetupCache(const UTL_DeviceSetupStruct& dss)
{
    std::map<uint64_t, GxDeviceSetupCache *>::iterator it = CacheMap.find(dss.UniqueID);
    if (it != CacheMap.end()) {
        delete (it->second);
        CacheMap.erase(it);
        return true;
    }
    return false;
}

void GxDeviceSetupCacheManager::dump(int lvl) const
{
    int ii = 0;
    std::cout << "Start of GxDeviceSetupCacheManager::dump(this=" << this << ", lvl=" << lvl << "), size()=" << CacheMap.size() << std::endl;
    for (auto it = CacheMap.begin(); it != CacheMap.end(); ++it) {
        std::cout << "[" << ii << "]:" << std::endl;
        ++ii;
        it->second->dump(lvl+1);
    }
    std::cout << "End   of GxDeviceSetupCacheManager::dump()" << std::endl;
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// Levels interpreter.
class GX1_DEVICESETUP : public UTL_PROPERTY_STRUCT_PINML
{
public:
    GX1_DEVICESETUP() :
        UTL_PROPERTY_STRUCT_PINML(UTL::DIGITAL_PR_DEVICE_SETUP, UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_GLOBAL_SS))
    {
        // Intentionally left blank
    }
    virtual ~GX1_DEVICESETUP() { /* Intentionally left blank */ }
    void Write(const utl_IPinML &iPins, const UTL_GENERIC_STRUCT &value) override;
};

void GX1_DEVICESETUP::Write(const utl_IPinML & /* iPins */,  const UTL_GENERIC_STRUCT &value)
{
    const UTL_DeviceSetupStruct* dssPtr((UTL_DeviceSetupStruct*) &value);
    // std::cout << Indent(0) << "GX1_DEVICESETUP::Write(Property:DIGITAL_PR_DEVICE_SETUP) called, UniqueID: " << dssPtr->UniqueID << ", Action: " << (int)(dssPtr->Action) << std::endl;
    // std::cout << Indent(1) << "    LoadedSites: " << LoadedSites << std::endl;
    // std::cout << Indent(1) << "    ActiveSites: " << ActiveSites << std::endl;

    GxDeviceSetupCacheManager *cacheMgrPtr = GxDeviceSetupCacheManager::getInstance();
    if (cacheMgrPtr == NULL) {
        std::cout << "Error: GX1_DEVICESETUP::Write() - Internal error (cacheMgrPtr == NULL) detected." << std::endl;
        return;
    }

    if (!cacheMgrPtr->validateGxDeviceSetupCache(*dssPtr))
        return;

    switch (dssPtr->Action) {
    case UTL_DeviceSetupTaskAction::PREP:
        cacheMgrPtr->prepGxDeviceSetupCache(*dssPtr);
        break;
    case UTL_DeviceSetupTaskAction::EXECUTE:
        cacheMgrPtr->executeGxDeviceSetupCache(*dssPtr);
        break;
    case UTL_DeviceSetupTaskAction::CLEAR:
        cacheMgrPtr->clearGxDeviceSetupCache(*dssPtr);
        break;
    case UTL_DeviceSetupTaskAction::DUMP:
        if (dssPtr->UniqueID == 9999) {
            cacheMgrPtr->dump(0);
        }
        else {
            GxDeviceSetupCache* cachePtr = cacheMgrPtr->getGxDeviceSetupCache(dssPtr->UniqueID);
            if (cachePtr != NULL) {
                cachePtr->dump(0);
            }
            else {
                std::cout << "Error: GX1_DEVICESETUP::Write(Task: DUMP, UniqueID: " << dssPtr->UniqueID << ") - cache not found" << std::endl;
            }
        }
        break;
    default:
        std::cout << "Error: GX1_DEVICESETUP::Write() - Unsupported Action " << (int)(dssPtr->Action) << " detected" << std::endl;
        break;
    }
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

bool GX1_DRIVER::CapSupport(const std::string& key, const std::string& value)
{
    if (key.compare("devicesetup") == 0) {
        GxDeviceSetupCacheManager *cacheMgrPtr = GxDeviceSetupCacheManager::getInstance();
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
            GxDeviceSetupCache* cachePtr = cacheMgrPtr->getGxDeviceSetupCache(uniqueID);
            if (cachePtr != NULL) {
                cachePtr->dump(0);
            }
            else {
                std::cout << "Error: DeviceSetupDump() - GxDeviceSetupCache with UniqueID: " << uniqueID << " not found." << std::endl;
                return false;
            }
        }
        return true;
    }
    return false;
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

void GX1_DRIVER::InitializeDeviceSetup()
{
    modeCache = GXModesCache::instance();
    gxHwAttr = GX::GXDigitalSupport::GetGXHWAttrFilter();
    propMgr = GetPropertyManager();

    prGx1Rlv = static_cast<UTL_PROPERTY_FLOAT_PM1D*>(GetProperty(DIGITAL_PR_RLV));
    prGx1Vih = static_cast<UTL_PROPERTY_FLOAT_PM1D*>(GetProperty(DIGITAL_PR_VIH));
    prGx1Vil = static_cast<UTL_PROPERTY_FLOAT_PM1D*>(GetProperty(DIGITAL_PR_VIL));
    prGx1Voh = static_cast<UTL_PROPERTY_FLOAT_PM1D*>(GetProperty(DIGITAL_PR_VOH));
    prGx1Vol = static_cast<UTL_PROPERTY_FLOAT_PM1D*>(GetProperty(DIGITAL_PR_VOL));
    prGx1Vref = static_cast<UTL_PROPERTY_FLOAT_PM1D*>(GetProperty(DIGITAL_PR_VREF));
    prGx1DrvState = static_cast<GX1_DRIVESTATE*>(GetProperty(DIGITAL_PR_DRVSTATE));

    RegisterProperty(new GX1_DEVICESETUP());
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
