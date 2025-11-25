// *****************************************************************************
// gx1_ppmu_device_setup.cpp
// This is the physical driver for the DeviceSetup support of the Gx1 PPMU.
// *****************************************************************************

#include "UnisonDriver.h"
#include "UTLDeviceSetupSupport.h"
#include "UTLDriverSupport.h"
#include "gx1_ppmu.h"
#include "config/phx_gx1/GX1Globals.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "UNO_DeviceSetupEnums.h"
#include "UTL_LevelsSupport.h"
#include <cmath>

using namespace LTXC;

class DeviceSetupCache;
class Gx1PpmuSupplyConnectMode;
namespace {

#define DRVNAME LTXC::UTL_PHX_DIGITAL_TYPE_GX1

    UTL_DELAY_MANAGER *delayMgr(UTL_DELAY_MANAGER::GetDelayManager());
    constexpr int ERROR_NUM(10);
    constexpr double MAXDOUBLE(std::numeric_limits<double>::max());
    constexpr double ICLAMP_2uA (30e-6);
    constexpr double ICLAMP_20uA (300e-6);
    constexpr double ICLAMP_200uA (3e-3);
    constexpr double ICLAMP_2mA (15e-3);
    constexpr double ICLAMP_50mA (75e-3);
    constexpr double IRANGE_2uA(2.0e-6);           //  2 uA
    constexpr double IRANGE_20uA(20.0e-6);         // 20 uA
    constexpr double IRANGE_200uA(200.0e-6);        // 200 uA
    constexpr double IRANGE_2mA(2.0e-3);           //  2 mA
    constexpr double IRANGE_50mA(50.0e-3);         //  50 mA
    constexpr double MAX_VCLAMP_POS(5.8);
    constexpr double MIN_VCLAMP_NEG(-1.6);
    constexpr double DEFAULT_VOLTAGE(0.0);

    UTL_PROPERTY_MANAGER* propMgr;
    int MaxResourceNum;
    utl_HWAttr GxPpmuHwAttr;

    Gx1PpmuSupplyConnectMode*                   prSupplyConnectMode;
    UTL_PROPERTY_STRUCT_PINML*                  prForceVSetup;
    UTL_PROPERTY_STRUCT_PINML*                  prForceISetup;
    UTL_PROPERTY_STRUCT_PINML*                  prConnectSetup;
    UTL_PROPERTY_ENUM_PM1D<VI_CONNECT_PATH>*    prConnectPath;
    UTL_PROPERTY_STRUCT_PINML*                  prMeasureSetup;
    UTL_PROPERTY_FLOAT_PM1D*                    prVForceRange;
    UTL_PROPERTY_FLOAT_PM1D*                    prIForceRange;
    UTL_PROPERTY_FLOAT_PM1D*                    prVClampMin;
    UTL_PROPERTY_FLOAT_PM1D*                    prVClampMax;
    UTL_PROPERTY_FLOAT_PM1D*                    prIClampMin;
    UTL_PROPERTY_FLOAT_PM1D*                    prIClampMax;

    enum CRITERIA_ID
    {
        // common criteria
        CRITERIA_ID_PREV_CONNECT_PATH,
        CRITERIA_ID_PREV_FORCE_TYPE,
        CRITERIA_ID_PREV_CONNECT_MODE,
    };
    UTL_SERIALIZE_CRITERIA VoltageCriteria(false);
    UTL_SERIALIZE_CRITERIA CurrentCriteria(false);
    UTL_SERIALIZE_CRITERIA ClampsCriteria(false);

    // multimap <gateState, connectPath, forceType>
    static std::map<std::tuple<bool, bool, bool>, int> PreviousForceStates =
    {
        { std::make_tuple(false, false, false), 1 },
        { std::make_tuple(false, false, true ), 2 },
        { std::make_tuple(false, true,  false), 3 },
        { std::make_tuple(false, true,  true ), 4 },
        { std::make_tuple(true,  false, false), 5 },
        { std::make_tuple(true,  false, true ), 6 },
        { std::make_tuple(true,  true,  false), 7 },
        { std::make_tuple(true,  true,  true ), 8 },
    };
    
    class Indent {
        int level;
    public:
        Indent(int lvl) : level(lvl) { /* Intentionally left blank */ }
        friend std::ostream& operator<<(std::ostream& os, const Indent& obj) {
            for (int ii(0); ii < obj.level; ++ii) {
                os << "    ";
            }
            return os;
        }
    };

    // PinTypeConstraintsCache
    class PinTypeConstraintsCache
    {
    public:
        static PinTypeConstraintsCache* getInstance()
        {
            static PinTypeConstraintsCache *cache = new PinTypeConstraintsCache();
            return cache;
        }

        double getMinVoltage(const utl_PinSRec &srec)
        {
            int instance = srec.GetInstance();
            if (minVoltage.find(instance) == minVoltage.end()) getPinTypeConstraints(srec);
            return minVoltage[instance];
        }
        double getMaxVoltage(const utl_PinSRec &srec)
        {
            int instance = srec.GetInstance();
            if (maxVoltage.find(instance) == maxVoltage.end()) getPinTypeConstraints(srec);
            return maxVoltage[instance];
        }
        double getMinCurrent(const utl_PinSRec &srec)
        {
            int instance = srec.GetInstance();
            if (minCurrent.find(instance) == minCurrent.end()) getPinTypeConstraints(srec);
            return minCurrent[instance];
        }
        double getMaxCurrent(const utl_PinSRec &srec)
        {
            int instance = srec.GetInstance();
            if (maxCurrent.find(instance) == maxCurrent.end()) getPinTypeConstraints(srec);
            return maxCurrent[instance];
        }
    private:
        void getPinTypeConstraints(const utl_PinSRec &srec)
        {
            int instance = srec.GetInstance();
            maxVoltage[instance] = MAXDOUBLE;
            minVoltage[instance] = MAXDOUBLE;
            maxCurrent[instance] = MAXDOUBLE;
            minCurrent[instance] = MAXDOUBLE;

            FloatS cmin, cmax;
            UTLPinType pinType(UTLPinTypeStruct(srec.GetPinTypeID()).PinTypeObjID);

            pinType.GetUserConstraints(PINTYPE_VOLTAGE, cmin, cmax);
            if (cmax != UTL_VOID) maxVoltage[instance] = +fabs((double) cmax);
            if (cmin != UTL_VOID) minVoltage[instance] = -fabs((double) cmin);

            pinType.GetUserConstraints(PINTYPE_CURRENT, cmin, cmax);
            if (cmax != UTL_VOID) maxCurrent[instance] = +fabs((double) cmax);
            if (cmin != UTL_VOID) minCurrent[instance] = -fabs((double) cmin);
        }

        PinTypeConstraintsCache()
        {
        }

        std::map<int, double> minVoltage;
        std::map<int, double> maxVoltage;
        std::map<int, double> minCurrent;
        std::map<int, double> maxCurrent;

        PinTypeConstraintsCache(const PinTypeConstraintsCache&);            // No copy constructor
        PinTypeConstraintsCache& operator=(const PinTypeConstraintsCache&);    // No assignment operator
    };

    ///////////////////////////////////////////////////////////////////////////////
    //
    std::string tostr(const char *format, ...)
    {
        char text[256];
        va_list arglist;
        va_start(arglist, format);
        vsnprintf(text, sizeof(text), format, arglist);
        va_end(arglist);
        return std::string(text);
    }

    ///////////////////////////////////////////////////////////////////////////////
    //
    template<typename PROPERTY>
    bool ValidateLevels(PROPERTY *property, const utl_IPinML &pins, const FloatM1D &values)
    {
        utl_IPinMLIter pinIter;
        utl_IRFloatM1DIter valueIter(values, pinIter);

        double maxValue;
        double minValue;

        if (property->HasConstantConstraints())
        {
            property->GetConstraints(minValue, maxValue);

            for (pinIter = pins.Begin(); !pinIter.End(); ++pinIter)
            {
                const auto &srec = *pinIter;
                double value = *valueIter;

                switch (property->GetID())
                {
                    case VI_PR_VCLAMP_MAX:  //
                    case VI_PR_ICLAMP_MAX:  //
                        value = fabs(value);
                    break;
                    case VI_PR_VCLAMP_MIN:  //
                    case VI_PR_ICLAMP_MIN:  //
                        value = -fabs(value);
                    default:
                        break;
                }

                if (maxValue < value or minValue > value)
                {
                    switch (property->GetID())
                    {
                        case VI_PR_VFORCE:
                            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, tostr("%s: The SetVoltage value %gV for pin \"%s\" is out of constraints [%gV, %gV]", DRVNAME, value, (const char*) srec.GetPinName(), minValue, maxValue).c_str());
                            return false;
                        case VI_PR_VFORCE_RANGE:
                            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, tostr("%s: The MaxExpectedVoltage value %gV for pin \"%s\" is out of constraints [%gV, %gV]", DRVNAME, value, (const char*) srec.GetPinName(), minValue, maxValue).c_str());
                            return false;
                        case VI_PR_VCLAMP_MAX:
                            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, tostr("%s: The MaxAllowedVoltage value = %gV for pin \"%s\" is out of constraints  [%gV, %gV]", DRVNAME, value, (const char*) srec.GetPinName(), minValue, maxValue).c_str());
                            return false;
                        case VI_PR_VCLAMP_MIN:
                            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, tostr("%s: The MinAllowedVoltage value = %gV for pin \"%s\" is out of constraints  [%gV, %gV]", DRVNAME, value, (const char*) srec.GetPinName(), minValue, maxValue).c_str());
                            return false;
                        case VI_PR_IFORCE:
                            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, tostr("%s: The SetCurrent value = %gA for pin \"%s\" is out of constraints [%gA, %gA]", DRVNAME, value, (const char*) srec.GetPinName(), minValue, maxValue).c_str());
                            return false;
                        case VI_PR_IFORCE_RANGE:
                            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, tostr("%s: The MaxExpectedCurrent value %gA for pin \"%s\" is out of constraints [%gA, %gA]", DRVNAME, value, (const char*) srec.GetPinName(), minValue, maxValue).c_str());
                            return false;
                        case VI_PR_ICLAMP_MAX:
                            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, tostr("%s: The MaxAllowedCurrent value = %gA for pin \"%s\" is out of constraints  [%gA, %gA]", DRVNAME, value, (const char*) srec.GetPinName(), minValue, maxValue).c_str());
                            return false;
                        case VI_PR_ICLAMP_MIN:
                            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, tostr("%s: The MinAllowedCurrent value = %gA for pin \"%s\" is out of constraints  [%gA, %gA]", DRVNAME, value, (const char*) srec.GetPinName(), minValue, maxValue).c_str());
                            return false;
                        default:
                            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, tostr("%s: The parameter value = %gA for pin \"%s\" is out of \"%s\" constraints  [%gA, %gA]", DRVNAME, value, (const char*) srec.GetPinName(), (const char*) property->GetName(), minValue, maxValue).c_str());
                        break;
                    }
                }
            }
        }
        else
        {
            FloatM1D minValues(pins.GetNumPins());
            FloatM1D maxValues(pins.GetNumPins());

            property->GetConstraints(pins, minValues, maxValues);

            utl_IRFloatM1DIter minValueIter(minValues, pinIter);
            utl_IRFloatM1DIter maxValueIter(maxValues, pinIter);

            for (pinIter = pins.Begin(); !pinIter.End(); ++pinIter)
            {
                const auto &srec = *pinIter;
                double value = *valueIter;
                double maxValue = *maxValueIter;
                double minValue = *minValueIter;

                switch (property->GetID())
                {
                    case VI_PR_VCLAMP_MAX:  //
                    case VI_PR_ICLAMP_MAX:  //
                        value = fabs(value);
                    break;
                    case VI_PR_VCLAMP_MIN:  //
                    case VI_PR_ICLAMP_MIN:  //
                        value = -fabs(value);
                    default:
                        break;
                }
                if (maxValue < value or minValue > value)
                {

                    switch (property->GetID())
                    {
                        case VI_PR_VFORCE:
                            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, tostr("%s: The SetVoltage value %gV for pin \"%s\" is out of constraints [%gV, %gV]", DRVNAME, value, (const char*) srec.GetPinName(), minValue, maxValue).c_str());
                            return false;
                        case VI_PR_VFORCE_RANGE:
                            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, tostr("%s: The MaxExpectedVoltage value %gV for pin \"%s\" is out of constraints [%gV, %gV]", DRVNAME, value, (const char*) srec.GetPinName(), minValue, maxValue).c_str());
                            return false;
                        case VI_PR_VCLAMP_MAX:
                            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, tostr("%s: The MaxAllowedVoltage value = %gV for pin \"%s\" is out of constraints  [%gV, %gV]", DRVNAME, value, (const char*) srec.GetPinName(), minValue, maxValue).c_str());
                            return false;
                        case VI_PR_VCLAMP_MIN:
                            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, tostr("%s: The MinAllowedVoltage value = %gV for pin \"%s\" is out of constraints  [%gV, %gV]", DRVNAME, value, (const char*) srec.GetPinName(), minValue, maxValue).c_str());
                            return false;
                        case VI_PR_IFORCE:
                            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, tostr("%s: The SetCurrent value = %gA for pin \"%s\" is out of constraints [%gA, %gA]", DRVNAME, value, (const char*) srec.GetPinName(), minValue, maxValue).c_str());
                            return false;
                        case VI_PR_IFORCE_RANGE:
                            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, tostr("%s: The MaxExpectedCurrent value %gA for pin \"%s\" is out of constraints [%gA, %gA]", DRVNAME, value, (const char*) srec.GetPinName(), minValue, maxValue).c_str());
                            return false;
                        case VI_PR_ICLAMP_MAX:
                            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, tostr("%s: The MaxAllowedCurrent value = %gA for pin \"%s\" is out of constraints  [%gA, %gA]", DRVNAME, value, (const char*) srec.GetPinName(), minValue, maxValue).c_str());
                            return false;
                        case VI_PR_ICLAMP_MIN:
                            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, tostr("%s: The MinAllowedCurrent value = %gA for pin \"%s\" is out of constraints  [%gA, %gA]", DRVNAME, value, (const char*) srec.GetPinName(), minValue, maxValue).c_str());
                            return false;
                        default:
                            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, tostr("%s: The parameter value = %gA for pin \"%s\" is out of \"%s\" constraints  [%gA, %gA]", DRVNAME, value, (const char*) srec.GetPinName(), (const char*) property->GetName(), minValue, maxValue).c_str());
                        break;
                    }
                }
            }
        }

        for (pinIter = pins.Begin(); !pinIter.End(); ++pinIter)
        {
            const auto &srec = *pinIter;
            double value = *valueIter;

            double dummyValue;

            switch (property->GetID())
            {
                case VI_PR_VFORCE:  //
                    maxValue = PinTypeConstraintsCache::getInstance()->getMaxVoltage(srec);
                    minValue = PinTypeConstraintsCache::getInstance()->getMinVoltage(srec);
                break;
                case VI_PR_IFORCE:  //
                    maxValue = PinTypeConstraintsCache::getInstance()->getMaxCurrent(srec);
                    minValue = PinTypeConstraintsCache::getInstance()->getMinCurrent(srec);
                break;
                default:  // we do not check other than above parameters against pin type constartaints
                    maxValue = NAN;
                    minValue = NAN;
                break;
            }

            // if minValue or maxValue come as +-MAXDOUBLE (invalid value) from PinType constraints because related constraint(s) is not defined there,
            // we assign silent NAN to them. That allows to keep the the following range checking rather simple.
            if (fabs(minValue) == MAXDOUBLE) minValue = NAN;
            if (fabs(maxValue) == MAXDOUBLE) maxValue = NAN;

            // Any comparison(s) with NAN is false. If we keep the NANs on the right side of checks: maxValue < value or minValue > value will not trigger error
            // when both or either of them are  not defined.
            if (maxValue < value or minValue > value)
            {
                switch (property->GetID())
                {
                    case VI_PR_VFORCE:
                        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, tostr("%s: The SetVoltage value %gV for pin \"%s\" is out of PinType constraints [%gV, %gV]", DRVNAME, value, (const char*) srec.GetPinName(), minValue, maxValue).c_str());
                        return false;
                    case VI_PR_IFORCE:
                        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, tostr("%s: The SetCurrent value = %gA for pin \"%s\" is out of PinType constraints [%gA, %gA]", DRVNAME, value, (const char*) srec.GetPinName(), minValue, maxValue).c_str());
                        return false;
                    default:
                        break;
                }
            }
        }
        return true;
    }

    ///////////////////////////////////////////////////////////////////////////////
    //
    template<typename PROPERTY>
    bool ValidateForceSetup(PROPERTY *property, const utl_IPinML &pins, const FloatM1D &force, const FloatM1D &range)
    {
        utl_IPinMLIter pinIter;
        utl_IRFloatM1DIter forceIter(force, pinIter);
        utl_IRFloatM1DIter rangeIter(range, pinIter);

        for (pinIter = pins.Begin(); !pinIter.End(); ++pinIter)
        {
            const auto &srec = *pinIter;
            if (fabs(*forceIter) > fabs(*rangeIter))
            {
                switch (property->GetID())
                {
                    case VI_PR_FORCEV_SETUP:
                        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, tostr("%s: The SetVoltage value = %gV for pin \"%s\" is greater than MaxExpectedVoltage value = %gV", DRVNAME, *forceIter, (const char*) srec.GetPinName(), *rangeIter).c_str());
                        return false;
                    case VI_PR_FORCEI_SETUP:
                        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, tostr("%s: The SetCurrent value = %gA for pin \"%s\" is greater than MaxExpectedCurrent value = %gA", DRVNAME, *forceIter, (const char*) srec.GetPinName(), *rangeIter).c_str());
                        return false;
                }
            }
        }

        switch (property->GetID())
        {
            case VI_PR_FORCEV_SETUP:
                return ValidateLevels(prVForceRange, pins, range);
            case VI_PR_FORCEI_SETUP:
                return ValidateLevels(prIForceRange, pins, range);
        }
        return false;
    }

    ///////////////////////////////////////////////////////////////////////////////
    //
    template<typename PROPERTY>
    bool ValidateForceSetup(PROPERTY *property, const utl_IPinML &pins, const FloatM1D &force, const FloatM1D &range, const FloatM1D &clampsMax, const FloatM1D &clampsMin)
    {
        switch (property->GetID())
        {
            case VI_PR_FORCEV_SETUP:
                return ValidateForceSetup(property, pins, force, range) and ValidateLevels(prIClampMin, pins, clampsMin) and ValidateLevels(prIClampMax, pins, clampsMax);
            case VI_PR_FORCEI_SETUP:
                return ValidateForceSetup(property, pins, force, range) and ValidateLevels(prVClampMin, pins, clampsMin) and ValidateLevels(prVClampMax, pins, clampsMax);
        }
        return true;
    }

#ifdef UNUSED_CODE
    void updateDataConfig(const utl_IPinML &iPins, FloatM1D &var)
    {
        utl_IPinMLIter pinItr = iPins.Begin();
        utl_IRWFloatM1DIter varItr(var, pinItr);
        double val = *varItr;
        while (!pinItr.End())
        {
            if (val != *varItr) return;
            ++pinItr;
        }
        var = val;
    }
#endif

    double getIRangeFromIClamp(const double iClampValue) {
        double iRange(0.0);
        if (iClampValue <= ICLAMP_2uA)
            iRange = IRANGE_2uA;
        else if (iClampValue <= ICLAMP_20uA)
            iRange = IRANGE_20uA;
        else if (iClampValue <= ICLAMP_200uA)
            iRange = IRANGE_200uA;
        else if (iClampValue <= ICLAMP_2mA)
            iRange = IRANGE_2mA;
        else
            iRange = IRANGE_50mA;
        return iRange;
    }
}

class Gx1PpmuSupplyConnectMode
{
public:
    Gx1PpmuSupplyConnectMode() : taskOfDeviceSetupMap()
    {
        cache = new DS_SupplyConnectMode[MaxResourceNum];
        std::fill(&cache[0], &cache[0] + MaxResourceNum, DS_SupplyConnectMode::Local);
    }

    ~Gx1PpmuSupplyConnectMode()
    {
        delete[] cache;
    }

    bool validateDeviceSetupData(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task) const;
    void setCache(const utl_IPinML& iPins, const DSSupplyConnectModeM& mode);
    VI_CONNECT_MODE getCache(const int instance) const
    {
        return convertEnum(cache[instance]);
    }
    void updateTaskProperty(const uint64_t uniqueId, const int taskId, const uint64_t transactionCount) 
    {
        taskOfDeviceSetupMap[uniqueId][taskId] = transactionCount;
    }
    const std::map<int, uint64_t> getTaskPropertyMap(const uint64_t uniqueId) const 
    {
        auto it(taskOfDeviceSetupMap.find(uniqueId)); 
        if (it != taskOfDeviceSetupMap.end()) {
            return it->second;
        }
        return std::map<int, uint64_t>(); 
    }
    void eraseTaskProperty(const uint64_t uniqueId)
    {
        taskOfDeviceSetupMap.erase(uniqueId);
    }
    
    VI_CONNECT_MODE convertEnum(DS_SupplyConnectMode connectMode) const;

private:
    std::map<uint64_t, std::map<int, uint64_t>> taskOfDeviceSetupMap;
    DS_SupplyConnectMode* cache;
};

void Gx1PpmuSupplyConnectMode::setCache(const utl_IPinML& iPins, const DSSupplyConnectModeM& mode)
{
    utl_IPinMLIter pinItr;
    utl_IREnumMIter iValue(mode, pinItr);
    for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
        cache[pinItr->GetInstance()] = static_cast<DS_SupplyConnectMode>(*iValue);
    }
}

VI_CONNECT_MODE Gx1PpmuSupplyConnectMode::convertEnum(const DS_SupplyConnectMode connectMode) const
{
    switch (connectMode) {
    case DS_SupplyConnectMode::Local:
        return VI_MODE_LOCAL;
        break;
    case DS_SupplyConnectMode::Remote:
        return VI_MODE_REMOTE;
        break;
    default:
        return static_cast<VI_CONNECT_MODE>(-1);
        break;
    }
}

bool Gx1PpmuSupplyConnectMode::validateDeviceSetupData(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task) const
{
    bool isPass(true);
    const BasicVar& bVar(task.Value);
    SV_TYPE theType(bVar.GetType());
    SV_CONFIG theConfig(bVar.GetConfig());
    if ((theType != SV_ENUM) || ((theConfig != SV_SCALAR_S) && (theConfig != SV_SCALAR_M))) {
        std::ostringstream stm;
        stm << LTXC::UTL_PHX_DIGITAL_TYPE_GX1 << ": Invalid unison variable type detected. Expected Type: SV_ENUM, Config: SC_SCALAR_S, SC_SCALAR_M for Task:" << task.CxtInfo << "\n"
            << "Value Type: " <<  theType << "\n"
            << "Value Config: " <<  theConfig << "\n";
        UTL_ReportError(UTL_ERR_TYPE_MISMATCH,
                        stm.str().c_str(),
                        task.Pins,
                        NO_SITES, bVar, __FILE__, __LINE__);
        return false;
    }

    const DSSupplyConnectModeM& value(static_cast<const DSSupplyConnectModeM&>(bVar));

    utl_IPinMLIter pinItr;
    utl_IREnumMIter ivalue(value, pinItr);
    for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
        VI_CONNECT_MODE mode(convertEnum(static_cast<DS_SupplyConnectMode>(*ivalue)));
        if (-1 == mode) {
            std::ostringstream stm;
            stm << LTXC::UTL_PHX_DIGITAL_TYPE_GX1 << ": Invalid DS_SupplyConnectMode task value detected in \'" << task.CxtInfo << "\'.\n"
                << "Supported DS_SupplyConnectMode task values are: Local and Remote.";
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, stm.str().c_str(), NO_SITES, task.Value, __FILE__, __LINE__);
            isPass &= false;
        }
        // The remote connection is only allowed on even pin.(Instance is zero based.)
        const Core::ResourceItem &rItem(pinItr->GetTesterBusResourceItem());
        int chNum = rItem.getInstrRelativeId();
        if ((chNum & 0x1) && (mode == VI_MODE_REMOTE)) {
            std::ostringstream stm;
            stm << LTXC::UTL_PHX_DIGITAL_TYPE_GX1 << ": Odd pins are not allowed to set to Remote mode for Task:" << task.CxtInfo << "\n";
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                            stm.str().c_str(),
                            task.Pins,
                            NO_SITES, propMgr->GetPropertyName(VI_PR_HS_CONNECT_MODE), __FILE__, __LINE__);
            
            isPass &= false;
        }
    }

    return isPass;
}

class Gx1PpmuTaskBase
{
public:
    Gx1PpmuTaskBase() : taskIndexList(), taskList(), valueCachePtr(nullptr)
    {
        valueCachePtr = new double[MaxResourceNum];
        std::fill(&valueCachePtr[0], &valueCachePtr[0] + MaxResourceNum, MAXDOUBLE);
    }
    virtual ~Gx1PpmuTaskBase()
    {
        if (valueCachePtr)
            delete[] valueCachePtr;
    }

    virtual bool validate(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task);
    virtual void updateCache(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task);
    virtual bool updateRtvCache(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task);
    virtual bool validateRtv(const UTL_DeviceSetupTask& task);
    virtual double getCache(const int instance) const { return valueCachePtr[instance]; }

    void addTaskProperty(int taskIndex, uint64_t transactionCount, bool rtvFlag)
    {
        taskIndexList.push_back(taskIndex);
        taskList[taskIndex] = transactionCount;
        if (rtvFlag) {
            rtvTaskIndexList.push_back(taskIndex);
        }
    }

    const std::vector<int>& getTaskIndexList() const { return taskIndexList; }
    const std::vector<int>& getRtvTaskIndexList() const { return rtvTaskIndexList; }
    void setTransactionCount(int taskIndex, uint64_t tc) { taskList[taskIndex] = tc; }
    const uint64_t getTransactionCount(int taskIndex) const 
    {
        auto itr(taskList.find(taskIndex));
        if (itr != taskList.end()) {
            return itr->second;
        }

        return -1; 
    }

protected:
    double* valueCachePtr;
    Core::Resource rtvResource;

    std::vector<int> taskIndexList;
    std::vector<int> rtvTaskIndexList;
    std::map<int, uint64_t> taskList;

    Gx1PpmuTaskBase(const Gx1PpmuTaskBase&);            // No copy constructor
    Gx1PpmuTaskBase& operator=(const Gx1PpmuTaskBase&); // No assignment operator
};

bool Gx1PpmuTaskBase::validate(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task)
{
    const BasicVar& bVar(task.Value);
    SV_TYPE theType(bVar.GetType());
    SV_CONFIG theConfig(bVar.GetConfig());
    if ((theType != SV_FLOAT) || ((theConfig != SV_SCALAR_S) && (theConfig != SV_SCALAR_M))) {
        std::ostringstream stm;
        stm << LTXC::UTL_PHX_DIGITAL_TYPE_GX1 << ": Invalid unison variable type detected. Expected Type: SV_FLOAT, Config: SC_SCALAR_S, SC_SCALAR_M for Task:" << task.CxtInfo << "\n"
            << "Value Type: " <<  theType << "\n"
            << "Value Config: " <<  theConfig << "\n";
        UTL_ReportError(UTL_ERR_TYPE_MISMATCH,
                        stm.str().c_str(),
                        task.Pins,
                        NO_SITES, bVar, __FILE__, __LINE__);
        return false;
    }
    return true;
}

bool Gx1PpmuTaskBase::validateRtv(const UTL_DeviceSetupTask& task)
{
    utl_IPinML iPins(UTL_GetInternalPinML(task.Pins));
    iPins.SetFilter(GxPpmuHwAttr);

    return validate(iPins, task);
}

void Gx1PpmuTaskBase::updateCache(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task)
{
    const BasicVar& bVar(task.Value);
    utl_IPinMLIter pinItr;
    if (bVar.GetDataConfig() & SV_SCALAR_S) {
        const double scalarValue(((static_cast<const FloatM &>(bVar)).GetScalarValue()));
        const Core::Resource &resource(iPins.GetFilteredTesterBusResource());
        for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
            valueCachePtr[pinItr->GetInstance()] = scalarValue;
        }
        if (task.RtvFlag)
            rtvResource += resource;
        else
            rtvResource -= resource;
    } else {
        const FloatM& value(static_cast<const FloatM &>(bVar));
        utl_IRFloatMIter ivalue(value, pinItr);
        for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
            const Core::ResourceItem &resourceItem(pinItr->GetTesterBusResourceItem());
            valueCachePtr[pinItr->GetInstance()] = *ivalue;
            if (task.RtvFlag) {
                rtvResource += resourceItem;
            } else {
                rtvResource -= resourceItem;
            }
        }
    }
}

bool Gx1PpmuTaskBase::updateRtvCache(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task)
{
    bool isCacheUpdated(false);
    utl_IPinMLIter pinItr;
    const FloatM& value(static_cast<const FloatM&>(task.Value));
    utl_IRFloatMIter ivalue(value, pinItr);
    for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
        const LTXC::Core::ResourceItem &rsrcItem(pinItr->GetTesterBusResourceItem());
        if (rtvResource.contains(rsrcItem) == true) {
            valueCachePtr[pinItr->GetInstance()] = *ivalue;
            isCacheUpdated = true;
        }
    }
    return isCacheUpdated;
}

using Gx1PpmuSetVoltageTask         = Gx1PpmuTaskBase;
using Gx1PpmuSetCurrentTask         = Gx1PpmuTaskBase;
using Gx1PpmuMaxExpectedVoltageTask = Gx1PpmuTaskBase;
using Gx1PpmuMaxExpectedCurrentTask = Gx1PpmuTaskBase;
using Gx1PpmuMaxAllowedVoltageTask  = Gx1PpmuTaskBase;
using Gx1PpmuMinAllowedVoltageTask  = Gx1PpmuTaskBase;
using Gx1PpmuMaxAllowedCurrentTask  = Gx1PpmuTaskBase;
using Gx1PpmuMinAllowedCurrentTask  = Gx1PpmuTaskBase;

class ExecTaskBase
{
protected:
    struct TaskDataSet {
        FloatM1D levelM1D;
        FloatM1D maxExpectedM1D;
        FloatM1D maxAllowedM1D;
        FloatM1D minAllowedM1D;
        VIConnectModeM1D connectModeM1D;
        bool isAnyUnresolvedExpected;
        bool isAnyUnresolvedAllowed;

        TaskDataSet() : isAnyUnresolvedExpected(false), isAnyUnresolvedAllowed(false) {}

        TaskDataSet(const int pinNum):
            levelM1D(pinNum),
            maxExpectedM1D(pinNum),
            maxAllowedM1D(pinNum),
            minAllowedM1D(pinNum),
            connectModeM1D(pinNum),
            isAnyUnresolvedExpected(false),
            isAnyUnresolvedAllowed(false)
            {}
    };

    std::map<int, TaskDataSet> taskDataMap;
    UTL_DeviceSetupTaskEnum currentTask;

public:
    ExecTaskBase(const UTL_DeviceSetupTaskEnum taskEnum) : taskDataMap(), currentTask(taskEnum)
    {
        // Intentionally left blank.
    }
    virtual ~ExecTaskBase() { /* Intentioanlly left blank. */ }

    virtual void initPinsAndData(const int taskIndex, const utl_IPinML& iPins);
    virtual bool validateData(const UTL_DeviceSetupStruct& dss, std::string& errorCxtInfo) const;
    virtual void updateData(const UTL_DeviceSetupStruct& dss, const std::map<UTL_DeviceSetupTaskEnum, Gx1PpmuTaskBase*>& taskCacheMap, bool useUnisonCache = false);
    virtual void updateData(const utl_IPinML& iPins, const std::map<UTL_DeviceSetupTaskEnum, Gx1PpmuTaskBase*>& taskCacheMap, TaskDataSet& dataSet, UTL_DeviceSetupTaskAction action,  bool useUnisonCache = false);
    virtual void execute(const UTL_DeviceSetupStruct& dss, const std::map<UTL_DeviceSetupTaskEnum, Gx1PpmuTaskBase*>& taskCacheMap) = 0;
    virtual void dump(int lvl) const;
};

void ExecTaskBase::initPinsAndData(const int taskIndex, const utl_IPinML& iPins)
{
    TaskDataSet& dataSet(taskDataMap[taskIndex]);

    const int numPins(iPins.GetNumPins());
    if (numPins > 0) {
        dataSet.levelM1D.Resize(numPins);
        dataSet.levelM1D = MAXDOUBLE;
        dataSet.maxExpectedM1D.Resize(numPins);
        dataSet.maxExpectedM1D = MAXDOUBLE;
        dataSet.maxAllowedM1D.Resize(numPins);
        dataSet.maxAllowedM1D = MAXDOUBLE;
        dataSet.minAllowedM1D.Resize(numPins);
        dataSet.minAllowedM1D = MAXDOUBLE;
        dataSet.connectModeM1D.Resize(numPins);
        dataSet.connectModeM1D = VI_MODE_REMOTE_HIZ;
    }
}

bool ExecTaskBase::validateData(const UTL_DeviceSetupStruct& dss, std::string& errorCxtInfo) const
{
    bool isDataValid(true);
    for (auto taskDataPair : taskDataMap) {
        const UTL_DeviceSetupTask& task(dss.Tasks[taskDataPair.first]);
        TaskDataSet& dataSet(taskDataPair.second);
        utl_IPinML iPins(UTL_GetInternalPinML(task.Pins));
        iPins.SetFilter(GxPpmuHwAttr);

        // Update the current pins of property manager to prevent pins/data inconsistent issue.
        UTL_PROPERTY_MANAGER::StuffContext stuffer(propMgr, task.Pins);

        if (currentTask == UTL_DeviceSetupTaskEnum::SetVoltage)
        {
            if (task.TaskEnum == UTL_DeviceSetupTaskEnum::MaxAllowedCurrent || task.TaskEnum == UTL_DeviceSetupTaskEnum::MinAllowedCurrent)
            {  // Update IClamps(Measure IRange) task
                isDataValid &= prMeasureSetup->Validate(iPins, UTL_VI_MEASURE_SETUP_STRUCT(UTL_VI_MEASURE_IRANGE_TASK, dataSet.maxAllowedM1D));
            }
            else
            {
                if (!dataSet.maxExpectedM1D.AnyEqual(MAXDOUBLE) and !dataSet.maxAllowedM1D.AnyEqual(MAXDOUBLE))  // The validation of missing MaxExpected task is deferred to run-time.
                    isDataValid &= ValidateForceSetup(prForceVSetup, iPins, dataSet.levelM1D, dataSet.maxExpectedM1D);
            }
        }
        else
        {
            if (task.TaskEnum == UTL_DeviceSetupTaskEnum::MaxAllowedVoltage || task.TaskEnum == UTL_DeviceSetupTaskEnum::MinAllowedVoltage)
            {  // Update VClamps task
                isDataValid &= ValidateLevels(prVClampMax, iPins, dataSet.maxAllowedM1D);
                isDataValid &= ValidateLevels(prVClampMin, iPins, dataSet.minAllowedM1D);
            }
            else
            {
                if (!dataSet.maxExpectedM1D.AnyEqual(MAXDOUBLE) and !dataSet.maxAllowedM1D.AnyEqual(MAXDOUBLE))  // The validation of missing MaxExpected task is deferred to run-time.
                    isDataValid &= ValidateForceSetup(prForceISetup, iPins, dataSet.levelM1D, dataSet.maxExpectedM1D, dataSet.maxAllowedM1D, dataSet.minAllowedM1D);
            }
        }

        if (!isDataValid)
            errorCxtInfo += task.CxtInfo + ", ";
    }
    return isDataValid;
}

void ExecTaskBase::updateData(const UTL_DeviceSetupStruct& dss, const std::map<UTL_DeviceSetupTaskEnum, Gx1PpmuTaskBase*>& taskCacheMap, bool useUnisonCache)
{
    for (auto& taskDataPair : taskDataMap) {        
        utl_IPinML iPins(UTL_GetInternalPinML(dss.Tasks[taskDataPair.first].Pins));
        iPins.SetFilter(GxPpmuHwAttr);
        updateData(iPins, taskCacheMap, taskDataPair.second, dss.Action, useUnisonCache);
    }
}

void ExecTaskBase::updateData(const utl_IPinML& iPins, const std::map<UTL_DeviceSetupTaskEnum, Gx1PpmuTaskBase*>& taskCacheMap, TaskDataSet& dataSet, UTL_DeviceSetupTaskAction action, bool useUnisonCache)
{
    Gx1PpmuTaskBase *levelCache(nullptr), *maxExpectedLevelCache(nullptr), *maxAllowedValueCache(nullptr), *minAllowedValueCache(nullptr);
    for (auto taskCachePair : taskCacheMap) {
        if (currentTask == taskCachePair.first)
            levelCache = taskCachePair.second;
        if (currentTask == UTL_DeviceSetupTaskEnum::SetVoltage) {
            if (UTL_DeviceSetupTaskEnum::MaxExpectedVoltage == taskCachePair.first)
                maxExpectedLevelCache = taskCachePair.second;
            else if (UTL_DeviceSetupTaskEnum::MaxAllowedCurrent == taskCachePair.first)
                maxAllowedValueCache = taskCachePair.second;
            else if (UTL_DeviceSetupTaskEnum::MinAllowedCurrent == taskCachePair.first)
                minAllowedValueCache = taskCachePair.second;
        }
        else {
            if (UTL_DeviceSetupTaskEnum::MaxExpectedCurrent == taskCachePair.first)
                maxExpectedLevelCache = taskCachePair.second;
            else if (UTL_DeviceSetupTaskEnum::MaxAllowedVoltage == taskCachePair.first)
                maxAllowedValueCache = taskCachePair.second;
            else if (UTL_DeviceSetupTaskEnum::MinAllowedVoltage == taskCachePair.first)
                minAllowedValueCache = taskCachePair.second;
        }
    }

    bool isLevelScalar(true);
    bool isMaxExpectedScalar(true);
    bool isMaxAllowedScalar(true);
    bool isMinAllowedScalar(true);
    bool isConnectedModeScalar(true);
    double firstLevel(MAXDOUBLE);
    double firstMaxExpected(MAXDOUBLE);
    double firstMaxAllowed(MAXDOUBLE);
    double firstMinAllowed(MAXDOUBLE);
    VI_CONNECT_MODE firstConnectMode(VI_MODE_REMOTE_HIZ);
    utl_IPinMLIter pinItr;
    utl_IRWFloatM1DIter maxExpectedItr(dataSet.maxExpectedM1D, pinItr);
    utl_IRWFloatM1DIter levelItr(dataSet.levelM1D, pinItr);
    utl_IRWFloatM1DIter maxAllowedItr(dataSet.maxAllowedM1D, pinItr);
    utl_IRWFloatM1DIter minAllowedItr(dataSet.minAllowedM1D, pinItr);
    utl_IRWEnumM1DIter connectModeItr(dataSet.connectModeM1D, pinItr);
    for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
        const int instance(pinItr->GetInstance());
        *connectModeItr = prSupplyConnectMode->getCache(instance);

        if (levelCache)
            *levelItr = levelCache->getCache(instance);

		double maxExpected = MAXDOUBLE;
        if (maxExpectedLevelCache) maxExpected = maxExpectedLevelCache->getCache(instance);

        if (maxExpected == MAXDOUBLE and action == UTL_DeviceSetupTaskAction::EXECUTE and useUnisonCache)
        {
            if (currentTask == UTL_DeviceSetupTaskEnum::SetVoltage) maxExpected = prVForceRange->GetCache(instance);
            if (currentTask == UTL_DeviceSetupTaskEnum::SetCurrent) maxExpected = prIForceRange->GetCache(instance);
        }

        if (maxExpected == MAXDOUBLE)
        {
            if (currentTask == UTL_DeviceSetupTaskEnum::SetVoltage) maxExpected = PinTypeConstraintsCache::getInstance()->getMaxVoltage(*pinItr);
            if (currentTask == UTL_DeviceSetupTaskEnum::SetCurrent) maxExpected = PinTypeConstraintsCache::getInstance()->getMaxCurrent(*pinItr);
        }

        if (maxExpected == MAXDOUBLE)  dataSet.isAnyUnresolvedExpected = true;
        *maxExpectedItr =  maxExpected;

        double maxAllowed = MAXDOUBLE;
        if (maxAllowedValueCache)  maxAllowed = maxAllowedValueCache->getCache(instance);

        double minAllowed = MAXDOUBLE;
        if (minAllowedValueCache)  minAllowed = minAllowedValueCache->getCache(instance);

        if (maxAllowed == MAXDOUBLE and minAllowed != MAXDOUBLE) maxAllowed = minAllowed;
        if (maxAllowed != MAXDOUBLE and minAllowed == MAXDOUBLE) minAllowed = maxAllowed;

        if (maxAllowed == MAXDOUBLE and minAllowed == MAXDOUBLE and action == UTL_DeviceSetupTaskAction::EXECUTE and useUnisonCache)
        {
            if (currentTask == UTL_DeviceSetupTaskEnum::SetVoltage)
            {
                maxAllowed = prIClampMax->GetCache(instance);
                minAllowed = prIClampMin->GetCache(instance);
            }
            if (currentTask == UTL_DeviceSetupTaskEnum::SetCurrent)
            {
                maxAllowed = prVClampMax->GetCache(instance);
                minAllowed = prVClampMin->GetCache(instance);
            }
        }

        if (maxAllowed == MAXDOUBLE)
        {
            if (currentTask == UTL_DeviceSetupTaskEnum::SetVoltage) maxAllowed = PinTypeConstraintsCache::getInstance()->getMaxCurrent(*pinItr);
            if (currentTask == UTL_DeviceSetupTaskEnum::SetCurrent) maxAllowed = PinTypeConstraintsCache::getInstance()->getMaxVoltage(*pinItr);
        }
        if (minAllowed == MAXDOUBLE)
        {
            if (currentTask == UTL_DeviceSetupTaskEnum::SetVoltage) minAllowed = PinTypeConstraintsCache::getInstance()->getMinCurrent(*pinItr);
            if (currentTask == UTL_DeviceSetupTaskEnum::SetCurrent) minAllowed = PinTypeConstraintsCache::getInstance()->getMinVoltage(*pinItr);
        }

        if (maxAllowed == MAXDOUBLE and maxAllowed == MAXDOUBLE) dataSet.isAnyUnresolvedAllowed = true;
        if (maxAllowed == MAXDOUBLE and minAllowed != MAXDOUBLE) maxAllowed = minAllowed;
        if (maxAllowed != MAXDOUBLE and minAllowed == MAXDOUBLE) minAllowed = maxAllowed;

        if (currentTask == UTL_DeviceSetupTaskEnum::SetCurrent)
        {
            if (maxAllowed != MAXDOUBLE) maxAllowed = +fabs(maxAllowed);
            if (minAllowed != MAXDOUBLE) minAllowed = -fabs(minAllowed);
            if (maxAllowed != MAXDOUBLE) maxAllowed = std::min(MAX_VCLAMP_POS, maxAllowed);
            if (minAllowed != MAXDOUBLE) minAllowed = std::max(MIN_VCLAMP_NEG, minAllowed);
        }

        if (currentTask == UTL_DeviceSetupTaskEnum::SetVoltage)
        {
            if (maxAllowed != MAXDOUBLE) maxAllowed = +getIRangeFromIClamp(fabs(maxAllowed));
            if (minAllowed != MAXDOUBLE) minAllowed = -getIRangeFromIClamp(fabs(minAllowed));
        }

        *minAllowedItr =  minAllowed;
        *maxAllowedItr =  maxAllowed;

        if (firstMaxAllowed == MAXDOUBLE)
            firstMaxAllowed = *maxAllowedItr;
        else if (isMaxAllowedScalar)
            isMaxAllowedScalar = (firstMaxAllowed == *maxAllowedItr);

        if (firstMinAllowed == MAXDOUBLE)
            firstMinAllowed = *minAllowedItr;
        else if (isMinAllowedScalar)
            isMinAllowedScalar = (firstMinAllowed == *minAllowedItr);

        if (firstLevel == MAXDOUBLE)
            firstLevel = *levelItr;
        else if (isLevelScalar)
            isLevelScalar = (firstLevel == *levelItr);

        if (firstMaxExpected == MAXDOUBLE)
            firstMaxExpected = *maxExpectedItr;
        else if (isMaxExpectedScalar)
            isMaxExpectedScalar = (firstMaxExpected == *maxExpectedItr);

        if (firstConnectMode == VI_MODE_REMOTE_HIZ)
            firstConnectMode = static_cast<VI_CONNECT_MODE>(*connectModeItr);
        else if (isConnectedModeScalar)
            isConnectedModeScalar = (firstConnectMode == static_cast<VI_CONNECT_MODE>(*connectModeItr));
    }

    if (isLevelScalar)
        dataSet.levelM1D = firstLevel;
    if (isMaxExpectedScalar)
        dataSet.maxExpectedM1D = firstMaxExpected;
    if (isMaxAllowedScalar)
        dataSet.maxAllowedM1D = firstMaxAllowed;
    if (isMinAllowedScalar)
        dataSet.minAllowedM1D = firstMinAllowed;
    if (isConnectedModeScalar)
        dataSet.connectModeM1D = firstConnectMode;
}


void ExecTaskBase::dump(int lvl) const
{
    for (auto taskDataPair : taskDataMap) {
        auto &dataSet(taskDataPair.second);
        std::cout << Indent(lvl + 1) << "Levels:" << dataSet.levelM1D << "\n";
        std::cout << Indent(lvl + 1) << "Range:" << dataSet.maxExpectedM1D << "\n";
        std::cout << Indent(lvl + 1) << "Clamps(max, min):" << "(" << dataSet.maxAllowedM1D << ",\t" << dataSet.minAllowedM1D << ")\n";
        std::cout << Indent(lvl + 1) << "ConnectMode:" << dataSet.connectModeM1D << "\n";
    }
}

class SetVoltageTask : public ExecTaskBase
{
public:
    SetVoltageTask() : ExecTaskBase(UTL_DeviceSetupTaskEnum::SetVoltage) { /* Intentionally left blank. */ }
    void execute(const UTL_DeviceSetupStruct& dss, const std::map<UTL_DeviceSetupTaskEnum, Gx1PpmuTaskBase*>& taskCacheMap) override;
};

void SetVoltageTask::execute(const UTL_DeviceSetupStruct& dss, const std::map<UTL_DeviceSetupTaskEnum, Gx1PpmuTaskBase*>& taskCacheMap)
{
    for (auto& taskDataPair : taskDataMap) {
        const UTL_DeviceSetupTask& task(dss.Tasks[taskDataPair.first]);
        const auto& dataSet(taskDataPair.second);
        utl_IPinML targetIPins(UTL_GetInternalPinML(task.Pins));
        targetIPins.SetFilter(GxPpmuHwAttr);
#ifdef TRACER_ON        
        utl_IPinMLIter pinItr(targetIPins.Begin());
        Core::ResourceItem const &rsrcItem(pinItr->GetTesterBusResourceItem());
        Core::Resource rsrc(rsrcItem);
        Core::RegisterBus &rbus(rsrc.getRegisterBus());
        rbus.tracerMark("SetVoltageTask::execute() begin");
#endif
        if (dataSet.levelM1D.AnyEqual(MAXDOUBLE)) { // Update IClamps task comes alone.
            UTL_SERIALIZER serializer(targetIPins, ClampsCriteria);
            UTL_SERIALIZER_ITER iter(serializer, true);
            for (iter.Begin(UTL_SERIALIZER_ITER::MODE::ALL_GROUPS, false); !iter.End(); ++iter) {
                const VI_FORCE_TYPE forceType(static_cast<VI_FORCE_TYPE>(iter.GetOldIntValue(0)));
                if (VI_FORCE_I == forceType) {
                    if (UTL_DRIVER_MANAGER::IsExtendedValidation()) {
                        std::ostringstream stm;
                        stm << LTXC::UTL_PHX_DIGITAL_TYPE_GX1 << ": The Max/MinAllowedCurrent are disregarded because the force type is force current.\n"
                            << "Pins: " << UTL_GetPinMLFromPgid(iter.GetIPinML().GetPgid());
                        UTL_ReportExtValidationWarning(stm.str().c_str());
                    }
                    continue;
                }
                
                const utl_IPinML& iPins(iter.GetIPinML());
                const int numPins(iPins.GetNumPins());
                const bool isDataPerSerializer(numPins < targetIPins.GetNumPins());

                if (isDataPerSerializer) { 
                    TaskDataSet subDataSet(numPins);
                    updateData(iPins, taskCacheMap, subDataSet, dss.Action, false);
                    prMeasureSetup->Write(iPins, UTL_VI_MEASURE_SETUP_STRUCT(UTL_VI_MEASURE_IRANGE_TASK, subDataSet.maxAllowedM1D));
                }
                else
                    prMeasureSetup->Write(iPins, UTL_VI_MEASURE_SETUP_STRUCT(UTL_VI_MEASURE_IRANGE_TASK, dataSet.maxAllowedM1D));
            }
            continue;
        }
        else if (task.TaskEnum == UTL_DeviceSetupTaskEnum::MaxAllowedCurrent || task.TaskEnum == UTL_DeviceSetupTaskEnum::MinAllowedCurrent) {
            continue;
        }

        UTL_SERIALIZER serializer(targetIPins, VoltageCriteria);
        serializer.SetRedundancyCheck(false);
        UTL_SERIALIZER_ITER iter(serializer, true);
        for (iter.Begin(UTL_SERIALIZER_ITER::MODE::ALL_GROUPS, false); !iter.End(); ++iter) {
            const VI_CONNECT_PATH connectPath(static_cast<VI_CONNECT_PATH>(iter.GetOldIntValue(CRITERIA_ID_PREV_CONNECT_PATH)));
            const VI_FORCE_TYPE forceType(static_cast<VI_FORCE_TYPE>(iter.GetOldIntValue(CRITERIA_ID_PREV_FORCE_TYPE)));
            const bool gateStatus(true);
            const bool connectStatus(connectPath == VI_TO_DUT ? true : false);
            const bool isForceI(forceType == VI_FORCE_I ? true : false);
            const auto& previousForceState(PreviousForceStates[std::make_tuple(gateStatus, connectStatus, isForceI)]);
            const utl_IPinML& iPins(iter.GetIPinML());
            const int numPins(iPins.GetNumPins());
            const bool isDataPerSerializer(numPins < targetIPins.GetNumPins() or dataSet.isAnyUnresolvedExpected or dataSet.isAnyUnresolvedAllowed);

            TaskDataSet subDataSet(numPins);
            if (isDataPerSerializer) {
                updateData(iPins, taskCacheMap, subDataSet, dss.Action, dataSet.isAnyUnresolvedExpected or dataSet.isAnyUnresolvedAllowed);
            }
#if 0
            if (isDataPerSerializer) {
                    _dout << "[debug] isDataPerSerializer: true\n"
                          << "[debug] dataSet.isAnyUnresolvedExpected : " << dataSet.isAnyUnresolvedExpected << "\n"
                          << "[debug] dataSet.isAnyUnresolvedAllowed  : " << dataSet.isAnyUnresolvedAllowed  << "\n"
                          << "[debug] subDataSet.isAnyUnresolvedExpected : " << subDataSet.isAnyUnresolvedExpected << "\n"
                          << "[debug] subDataSet.isAnyUnresolvedAllowed  : " << subDataSet.isAnyUnresolvedAllowed  << "\n"
                          << "[debug] levelM1D      : " << subDataSet.levelM1D << "\n"
                          << "[debug] maxExpectedM1D: " << subDataSet.maxExpectedM1D << "\n"
                          << "[debug] maxAllowedM1D : " << subDataSet.maxAllowedM1D << "\n"
                          << "[debug] minAllowedM1D : " << subDataSet.minAllowedM1D << "\n";
            } else {
                _dout     << "[debug] isDataPerSerializer: false\n"
                          << "[debug] dataSet.isAnyUnresolvedExpected : " << dataSet.isAnyUnresolvedExpected << "\n"
                          << "[debug] dataSet.isAnyUnresolvedAllowed  : " << dataSet.isAnyUnresolvedAllowed  << "\n"
                          << "[debug] levelM1D      : " << dataSet.levelM1D << "\n"
                          << "[debug] maxExpectedM1D: " << dataSet.maxExpectedM1D << "\n"
                          << "[debug] maxAllowedM1D : " << dataSet.maxAllowedM1D << "\n"
                          << "[debug] minAllowedM1D : " << dataSet.minAllowedM1D << "\n";
            }
#endif

            switch (previousForceState)
            {
                case 1:    //  disconnected
                case 2:    //  disconnected
                case 3:    //  gate off
                case 4:    //  force I
                case 5:    //  disconnected
                case 6:    //  disconnected
                case 8:    //  force I
                    if (dataSet.isAnyUnresolvedAllowed)
                    {
                        std::ostringstream s;
                        s << LTXC::UTL_PHX_DIGITAL_TYPE_GX1 << ": " << task.CxtInfo << ": " << "Unable to determine Current clamps settings when executing SetVoltage. For pins that are not connected or not in force Voltage mode, the Current clamps must be provided with either Min/MaxAllowedCurrent tasks or defined as Min/Max PinCurrent constraints in associated PinType.\n";
                        UTL_ReportError(UTL_ERR_INSUFFICIENT_DATA, s.str().c_str());
                        return;
                    }
                    if (dataSet.isAnyUnresolvedExpected)
                    {
                        std::ostringstream s;
                        s << LTXC::UTL_PHX_DIGITAL_TYPE_GX1 << ": " << task.CxtInfo << ": " << "Unable to determine Voltage range settings when executing SetVoltage. For pins that are not connected or not in force Voltage mode, the Voltage range must be provided with either MaxExpectedVoltage task or defined as Min/Max PinVoltage constraints in associated PinType.\n";
                        UTL_ReportError(UTL_ERR_INSUFFICIENT_DATA, s.str().c_str());
                        return;
                    }
                break;
                case 7:  //
                {
                    bool isValidSetup;
                    if (isDataPerSerializer) isValidSetup =  ValidateForceSetup(prForceVSetup, iPins, subDataSet.levelM1D, subDataSet.maxExpectedM1D, subDataSet.maxAllowedM1D, subDataSet.minAllowedM1D);
                    else isValidSetup = ValidateForceSetup(prForceVSetup, iPins, dataSet.levelM1D, dataSet.maxExpectedM1D, dataSet.maxAllowedM1D, dataSet.minAllowedM1D);
                    if (!isValidSetup) return;
                }
                default:
                    break;
            }

            if (isDataPerSerializer) {
                switch (previousForceState) {
                case 1: case 2: case 3: case 4: {
                    // Gx1 has no gate switching support, so the gate state is alwasys on.
                    break;
                }
                case 5: case 6: {
                    // Step 1: Connect On
                    const VIConnectPathM1D pathM1D(numPins, VI_TO_DUT);
                    prConnectSetup->Write(iPins, UTL_VI_CONNECT_STRUCT(UTL_VI_CONNECT_TASK, pathM1D, subDataSet.connectModeM1D, UTL_VOID));

                    // Step 2: Force V
                    prForceVSetup->Write(iPins, UTL_VI_FORCEV_SETUP_STRUCT(UTL_VI_FORCEV_WITH_RANGE_TASK, subDataSet.levelM1D, subDataSet.maxExpectedM1D));
                    break;
                }
                case 7: case 8: {
                    const VI_CONNECT_MODE prevConnectMode(static_cast<VI_CONNECT_MODE>(iter.GetOldIntValue(CRITERIA_ID_PREV_CONNECT_MODE)));
                    if (subDataSet.connectModeM1D == prevConnectMode) {
                        // Step 1: Force V
                        prForceVSetup->Write(iPins, UTL_VI_FORCEV_SETUP_STRUCT(UTL_VI_FORCEV_WITH_RANGE_TASK, subDataSet.levelM1D, subDataSet.maxExpectedM1D));
                    } else {
                        // Step 1: Connect On with different mode
                        const VIConnectPathM1D pathM1D(numPins, VI_TO_DUT);
                        prConnectSetup->Write(iPins, UTL_VI_CONNECT_STRUCT(UTL_VI_CONNECT_TASK, pathM1D, subDataSet.connectModeM1D, UTL_VOID));
                        prForceVSetup->Write(iPins, UTL_VI_FORCEV_SETUP_STRUCT(UTL_VI_FORCEV_WITH_RANGE_TASK, subDataSet.levelM1D, subDataSet.maxExpectedM1D));
                    }
                    break;
                }
                }
            } else {
                switch (previousForceState) {
                case 1: case 2: case 3: case 4: {
                    // Gx1 has no gate switching support, so the gate state is alwasys on.
                    break;
                }
                case 5: case 6: {
                    // Step 1: Connect On
                    const VIConnectPathM1D pathM1D(numPins, VI_TO_DUT);
                    prConnectSetup->Write(iPins, UTL_VI_CONNECT_STRUCT(UTL_VI_CONNECT_TASK, pathM1D, dataSet.connectModeM1D, UTL_VOID));
                    
                    // Step 2: Force V
                    prForceVSetup->Write(iPins, UTL_VI_FORCEV_SETUP_STRUCT(UTL_VI_FORCEV_WITH_RANGE_TASK, dataSet.levelM1D, dataSet.maxExpectedM1D));
                    break;
                }
                case 7: case 8: {
                    const VI_CONNECT_MODE prevConnectMode(static_cast<VI_CONNECT_MODE>(iter.GetOldIntValue(CRITERIA_ID_PREV_CONNECT_MODE)));
                    if (dataSet.connectModeM1D == prevConnectMode) {
                        // Step 1: Force V
                        prForceVSetup->Write(iPins, UTL_VI_FORCEV_SETUP_STRUCT(UTL_VI_FORCEV_WITH_RANGE_TASK, dataSet.levelM1D, dataSet.maxExpectedM1D));
                    } else {
                        // Step 1: Connect On with different mode
                        const VIConnectPathM1D pathM1D(numPins, VI_TO_DUT);
                        prConnectSetup->Write(iPins, UTL_VI_CONNECT_STRUCT(UTL_VI_CONNECT_TASK, pathM1D, dataSet.connectModeM1D, UTL_VOID));
                        prForceVSetup->Write(iPins, UTL_VI_FORCEV_SETUP_STRUCT(UTL_VI_FORCEV_WITH_RANGE_TASK, dataSet.levelM1D, dataSet.maxExpectedM1D));
                    }
                    break;
                }
                }
            }
        }
        prMeasureSetup->Write(targetIPins, UTL_VI_MEASURE_SETUP_STRUCT(UTL_VI_MEASURE_IRANGE_TASK, dataSet.maxAllowedM1D));
#ifdef TRACER_ON
        rbus.tracerMark("SetVoltageTask::execute() end");
#endif
    }
}


class SetCurrentTask : public ExecTaskBase
{
public:
    SetCurrentTask() : ExecTaskBase(UTL_DeviceSetupTaskEnum::SetCurrent) { /* Intentionally left blank. */ }
    void execute(const UTL_DeviceSetupStruct& dss, const std::map<UTL_DeviceSetupTaskEnum, Gx1PpmuTaskBase*>& taskCacheMap) override;
};

void SetCurrentTask::execute(const UTL_DeviceSetupStruct& dss, const std::map<UTL_DeviceSetupTaskEnum, Gx1PpmuTaskBase*>& taskCacheMap)
{
    for (auto& taskDataPair : taskDataMap) {
        const UTL_DeviceSetupTask& task(dss.Tasks[taskDataPair.first]);
        const TaskDataSet& dataSet(taskDataPair.second);
        utl_IPinML targetIPins(UTL_GetInternalPinML(task.Pins));
        targetIPins.SetFilter(GxPpmuHwAttr);
#ifdef TRACER_ON
        utl_IPinMLIter pinItr(targetIPins.Begin());
        Core::ResourceItem const &rsrcItem(pinItr->GetTesterBusResourceItem());
        Core::Resource rsrc(rsrcItem);
        Core::RegisterBus &rbus(rsrc.getRegisterBus());
        rbus.tracerMark("SetCurrentTask::execute() begin");
#endif        
        UTL_SERIALIZER serializer(targetIPins, CurrentCriteria);
        serializer.SetRedundancyCheck(false);

        UTL_SERIALIZER_ITER iter(serializer, true);
        for (iter.Begin(UTL_SERIALIZER_ITER::ALL_GROUPS, false); !iter.End(); ++iter) // false = don't update caches at the end of serializer
        {
            const VI_CONNECT_PATH connectPath(static_cast<VI_CONNECT_PATH>(iter.GetOldIntValue(CRITERIA_ID_PREV_CONNECT_PATH)));
            const VI_FORCE_TYPE forceType(static_cast<VI_FORCE_TYPE>(iter.GetOldIntValue(CRITERIA_ID_PREV_FORCE_TYPE)));
            const bool gateStatus(true);
            const bool connectStatus(connectPath == VI_TO_DUT ? true : false);
            const bool isForceI(forceType == VI_FORCE_I ? true : false);
            const auto& previousForceState(PreviousForceStates[std::make_tuple(gateStatus, connectStatus, isForceI)]);
            const utl_IPinML& iPins(iter.GetIPinML());
            const int numPins(iPins.GetNumPins());

            // if serializer makes multiple sub groups of pins, get data per serializer
            const bool isDataPerSerializer(numPins < targetIPins.GetNumPins() or dataSet.isAnyUnresolvedExpected or dataSet.isAnyUnresolvedAllowed);

            // if serializer makes multiple sub groups of pins, get data per serializer
            TaskDataSet subDataSet(numPins);
            if (isDataPerSerializer)   updateData(iPins, taskCacheMap, subDataSet, dss.Action,  dataSet.isAnyUnresolvedExpected or dataSet.isAnyUnresolvedAllowed);


#if 0
            if (isDataPerSerializer) {
                    _dout << "[debug] isDataPerSerializer: true\n"
                          << "[debug] dataSet.isAnyUnresolvedExpected : " << dataSet.isAnyUnresolvedExpected << "\n"
                          << "[debug] dataSet.isAnyUnresolvedAllowed  : " << dataSet.isAnyUnresolvedAllowed  << "\n"
                          << "[debug] subDataSet.isAnyUnresolvedExpected : " << subDataSet.isAnyUnresolvedExpected << "\n"
                          << "[debug] subDataSet.isAnyUnresolvedAllowed  : " << subDataSet.isAnyUnresolvedAllowed  << "\n"
                          << "[debug] levelM1D      : " << subDataSet.levelM1D << "\n"
                          << "[debug] maxExpectedM1D: " << subDataSet.maxExpectedM1D << "\n"
                          << "[debug] maxAllowedM1D : " << subDataSet.maxAllowedM1D << "\n"
                          << "[debug] minAllowedM1D : " << subDataSet.minAllowedM1D << "\n";
            } else {
                _dout     << "[debug] isDataPerSerializer: false\n"
                          << "[debug] dataSet.isAnyUnresolvedExpected : " << dataSet.isAnyUnresolvedExpected << "\n"
                          << "[debug] dataSet.isAnyUnresolvedAllowed  : " << dataSet.isAnyUnresolvedAllowed  << "\n"
                          << "[debug] levelM1D      : " << dataSet.levelM1D << "\n"
                          << "[debug] maxExpectedM1D: " << dataSet.maxExpectedM1D << "\n"
                          << "[debug] maxAllowedM1D : " << dataSet.maxAllowedM1D << "\n"
                          << "[debug] minAllowedM1D : " << dataSet.minAllowedM1D << "\n";
            }
#endif

            switch (previousForceState)
            {
                case 1:    //  disconnected
                case 2:    //  disconnected
                case 3:    //  force V
                case 4:    //  gate off
                case 5:    //  disconnected
                case 6:    //  disconnected
                case 7:    //  force V
                    if (dataSet.isAnyUnresolvedAllowed)
                    {
                        std::ostringstream s;
                        s << LTXC::UTL_PHX_DIGITAL_TYPE_GX1 << ": " << task.CxtInfo << ": " << "Unable to determine Voltage clamps settings when executing SetCurrent. For pins that are not connected or not in force Current mode, the Voltage clamps must be provided with either Min/MaxAllowedVoltage tasks or defined as Min/Max PinVoltage constraints in associated PinType.\n";
                        UTL_ReportError(UTL_ERR_INSUFFICIENT_DATA, s.str().c_str());
                        return;
                    }
                    if (dataSet.isAnyUnresolvedExpected)
                    {
                        std::ostringstream s;
                        s << LTXC::UTL_PHX_DIGITAL_TYPE_GX1 << ": " << task.CxtInfo << ": " << "Unable to determine Current range settings when executing SetCurrent. For pins that are not connected or not in force Current mode, the Current range must be provided with either MaxExpectedCurrent task or defined as Min/Max PinCurrent constraints in associated PinType.\n";
                        UTL_ReportError(UTL_ERR_INSUFFICIENT_DATA, s.str().c_str());
                        return;
                    }
                break;
                case 8:  //
                {
                    bool isValidSetup;
                    if (isDataPerSerializer) isValidSetup = ValidateForceSetup(prForceISetup, iPins, subDataSet.levelM1D, subDataSet.maxExpectedM1D, subDataSet.maxAllowedM1D, subDataSet.minAllowedM1D);
                    else isValidSetup = ValidateForceSetup(prForceISetup, iPins, dataSet.levelM1D, dataSet.maxExpectedM1D, dataSet.maxAllowedM1D, dataSet.minAllowedM1D);
                    if (!isValidSetup) return;
                }
                break;
            }

            if (isDataPerSerializer) {

                switch (previousForceState) {
                case 1: case 2: case 3: case 4: {
                    // Gx1 has no gate switching support, so the gate state is alwasys on.
                    break;
                }
                case 5: {
#ifdef TRACER_ON
                    rbus.tracerMark("case 5 isDataPerSerializer ConnectOn, ForceI begin");                
#endif
                    // Step 1: Connect On
                    // Step 2: Force I  
                    VIConnectPathM1D pathM1D(numPins, VI_TO_DUT);
                    prConnectSetup->Write(iPins, UTL_VI_CONNECT_STRUCT(UTL_VI_CONNECT_TASK, pathM1D, subDataSet.connectModeM1D, UTL_VOID));
                    prForceISetup->Write(iPins, UTL_VI_FORCEI_SETUP_STRUCT(UTL_VI_FORCEI_WITH_CLAMPS_TASK, subDataSet.levelM1D, subDataSet.maxExpectedM1D, subDataSet.maxAllowedM1D, subDataSet.minAllowedM1D));
#ifdef TRACER_ON
                    rbus.tracerMark("case 5 isDataPerSerializer ForceI, ConnectOn End");
#endif
                    break;
                 
                }
                case 6: {
#ifdef TRACER_ON
                    rbus.tracerMark("case 6 isDataPerSerializer ForceI, ConnectOn begin");                
#endif
                    // Step 1: Force I  
                    // Step 2: Connect On
                    VIConnectPathM1D pathM1D(numPins, VI_TO_DUT);
                    prForceISetup->Write(iPins, UTL_VI_FORCEI_SETUP_STRUCT(UTL_VI_FORCEI_WITH_CLAMPS_TASK, subDataSet.levelM1D, subDataSet.maxExpectedM1D, subDataSet.maxAllowedM1D, subDataSet.minAllowedM1D));

                    prConnectSetup->Write(iPins, UTL_VI_CONNECT_STRUCT(UTL_VI_CONNECT_TASK, pathM1D, subDataSet.connectModeM1D, UTL_VOID));
#ifdef TRACER_ON
                    rbus.tracerMark("case 6 isDataPerSerializer ForceI, ConnectOn End");
#endif
                    break;
                 
                }                
               case 7: case 8: {
                    const VI_CONNECT_MODE prevConnectMode(static_cast<VI_CONNECT_MODE>(iter.GetOldIntValue(CRITERIA_ID_PREV_CONNECT_MODE)));
                    std::ostringstream stm;
                    if (subDataSet.connectModeM1D == prevConnectMode) {
                        // Step 1: Force I
#ifdef TRACER_ON
                        rbus.tracerMark( "case 7,8 isDataPerSerializer ForceI begin");                                            
#endif
                        prForceISetup->Write(iPins, UTL_VI_FORCEI_SETUP_STRUCT(UTL_VI_FORCEI_WITH_CLAMPS_TASK, subDataSet.levelM1D, subDataSet.maxExpectedM1D, subDataSet.maxAllowedM1D, subDataSet.minAllowedM1D));
#ifdef TRACER_ON
                        rbus.tracerMark("case 7,8 isDataPerSerializer ForceI end");
#endif
                    } else {
                        // Step 1: Connect On
                        // Step 2: Force I 
#ifdef TRACER_ON
                        rbus.tracerMark("case 7,8 isDataPerSerializer ConnectOn ForceI begin");
#endif

                        VIConnectPathM1D pathM1D(numPins, VI_TO_DUT);
                        prConnectSetup->Write(iPins, UTL_VI_CONNECT_STRUCT(UTL_VI_CONNECT_TASK, pathM1D, subDataSet.connectModeM1D, UTL_VOID));
                        prForceISetup->Write(iPins, UTL_VI_FORCEI_SETUP_STRUCT(UTL_VI_FORCEI_WITH_CLAMPS_TASK, subDataSet.levelM1D, subDataSet.maxExpectedM1D, subDataSet.maxAllowedM1D, subDataSet.minAllowedM1D));
#ifdef TRACER_ON
                        rbus.tracerMark("case 7,8 isDataPerSerializer ConnectOn ForceI end");
#endif
                    }
                    break;
                }
                }
            } else {
                switch (previousForceState) {
                case 1: case 2: case 3: case 4: {
                    // Gx1 has no gate switching support, so the gate state is alwasys on.
                    break;
                }
                case 5: {
                    // Step 1: Connect On                
                    // Step 2: Force I  
#ifdef TRACER_ON
                    rbus.tracerMark("case 5 ConnectOn, ForceI begin");                    
#endif
                    VIConnectPathM1D pathM1D(numPins, VI_TO_DUT);
                    prConnectSetup->Write(iPins, UTL_VI_CONNECT_STRUCT(UTL_VI_CONNECT_TASK, pathM1D, dataSet.connectModeM1D, UTL_VOID));
                    prForceISetup->Write(iPins, UTL_VI_FORCEI_SETUP_STRUCT(UTL_VI_FORCEI_WITH_CLAMPS_TASK, dataSet.levelM1D, dataSet.maxExpectedM1D, dataSet.maxAllowedM1D, dataSet.minAllowedM1D));
#ifdef TRACER_ON
                    rbus.tracerMark("case 5 ConnectOn, ForceI end");
#endif
                    break;
                 
                }
                case 6: {
                    // Step 1: Force I  
                    // Step 2: Connect On                
#ifdef TRACER_ON
                    rbus.tracerMark("case 6 ForceI, ConnectOn begin");
#endif
                    VIConnectPathM1D pathM1D(numPins, VI_TO_DUT);
                    prForceISetup->Write(iPins, UTL_VI_FORCEI_SETUP_STRUCT(UTL_VI_FORCEI_WITH_CLAMPS_TASK, dataSet.levelM1D, dataSet.maxExpectedM1D, dataSet.maxAllowedM1D, dataSet.minAllowedM1D));

                    prConnectSetup->Write(iPins, UTL_VI_CONNECT_STRUCT(UTL_VI_CONNECT_TASK, pathM1D, dataSet.connectModeM1D, UTL_VOID));
#ifdef TRACER_ON
                    rbus.tracerMark("case 6 ForceI, ConnectOn  end");
#endif
                    break;
                 
                }                
                case 7: case 8: {
                    const VI_CONNECT_MODE prevConnectMode(static_cast<VI_CONNECT_MODE>(iter.GetOldIntValue(CRITERIA_ID_PREV_CONNECT_MODE)));
                    if (dataSet.connectModeM1D == prevConnectMode) {
                        // Step 1: Force I
#ifdef TRACER_ON
                        rbus.tracerMark("case 7,8 ForceI begin");                    
#endif
                        prForceISetup->Write(iPins, UTL_VI_FORCEI_SETUP_STRUCT(UTL_VI_FORCEI_WITH_CLAMPS_TASK, dataSet.levelM1D, dataSet.maxExpectedM1D, dataSet.maxAllowedM1D, dataSet.minAllowedM1D));
#ifdef TRACER_ON
                        rbus.tracerMark("case 7,8 ForceI end");                        
#endif
                    } else {
                        // Step 1: Connect On
                        // Step 2: Force I
#ifdef TRACER_ON
                        rbus.tracerMark("case 7,8 ConnectOn, ForceI begin");                         
#endif

                        VIConnectPathM1D pathM1D(numPins, VI_TO_DUT);
                        prConnectSetup->Write(iPins, UTL_VI_CONNECT_STRUCT(UTL_VI_CONNECT_TASK, pathM1D, dataSet.connectModeM1D, UTL_VOID));
                        prForceISetup->Write(iPins, UTL_VI_FORCEI_SETUP_STRUCT(UTL_VI_FORCEI_WITH_CLAMPS_TASK, dataSet.levelM1D, dataSet.maxExpectedM1D, dataSet.maxAllowedM1D, dataSet.minAllowedM1D));
#ifdef TRACER_ON
                        rbus.tracerMark("case 7,8 ConnectOn, ForceI end");                                            
#endif
                    }
                    break;
                }
                }
            }
        }
#ifdef TRACER_ON
        rbus.tracerMark("SetCurrentTask::execute() end");
#endif        
    }
}


class MaxMinAllowedVoltageTask : public ExecTaskBase
{
public:
    MaxMinAllowedVoltageTask() : ExecTaskBase(UTL_DeviceSetupTaskEnum::SetCurrent) { /* Intentionally left blank. */ }
    void execute(const UTL_DeviceSetupStruct& dss, const std::map<UTL_DeviceSetupTaskEnum, Gx1PpmuTaskBase*>& taskCacheMap) override;
};

void MaxMinAllowedVoltageTask::execute(const UTL_DeviceSetupStruct& dss, const std::map<UTL_DeviceSetupTaskEnum, Gx1PpmuTaskBase*>& taskCacheMap)
{
    for (auto& taskDataPair : taskDataMap) {
        const UTL_DeviceSetupTask& task(dss.Tasks[taskDataPair.first]);
        const TaskDataSet& dataSet(taskDataPair.second);
        utl_IPinML targetIPins(UTL_GetInternalPinML(task.Pins));
        targetIPins.SetFilter(GxPpmuHwAttr);
#ifdef TRACER_ON
        utl_IPinMLIter pinItr(targetIPins.Begin());
        Core::ResourceItem const &rsrcItem(pinItr->GetTesterBusResourceItem());
        Core::Resource rsrc(rsrcItem);
        Core::RegisterBus &rbus(rsrc.getRegisterBus());
        rbus.tracerMark("MaxMinAllowedVoltageTask::execute() begin");
#endif        
        
        if (dataSet.levelM1D.AnyEqual(MAXDOUBLE)) {
            UTL_SERIALIZER serializer(targetIPins, ClampsCriteria);
            UTL_SERIALIZER_ITER iter(serializer, true);
            for (iter.Begin(UTL_SERIALIZER_ITER::MODE::ALL_GROUPS, false); !iter.End(); ++iter) {
                const VI_FORCE_TYPE forceType(static_cast<VI_FORCE_TYPE>(iter.GetOldIntValue(0)));
                if (VI_FORCE_V == forceType) {
                    if (UTL_DRIVER_MANAGER::IsExtendedValidation()) {
                        std::ostringstream stm;
                        stm << LTXC::UTL_PHX_DIGITAL_TYPE_GX1 << ": The Max/MinAllowedVoltage are disregarded because the force type is force voltage.\n"
                            << "Pins: " << UTL_GetPinMLFromPgid(iter.GetIPinML().GetPgid());
                        UTL_ReportExtValidationWarning(stm.str().c_str());
                    }
                    continue;
                }
                
                const utl_IPinML& iPins(iter.GetIPinML());
                const int numPins(iPins.GetNumPins());

                if (numPins < targetIPins.GetNumPins()) {
                    TaskDataSet subDataSet(numPins);
                    updateData(iPins, taskCacheMap, subDataSet, dss.Action, true);
                    prForceISetup->Write(iPins, UTL_VI_FORCEI_SETUP_STRUCT(UTL_VI_SET_VCLAMPS_TASK, UTL_VOID, UTL_VOID, subDataSet.maxAllowedM1D, subDataSet.minAllowedM1D));
                }
                else
                    prForceISetup->Write(iPins, UTL_VI_FORCEI_SETUP_STRUCT(UTL_VI_SET_VCLAMPS_TASK, UTL_VOID, UTL_VOID, dataSet.maxAllowedM1D, dataSet.minAllowedM1D));
            }
        }
#ifdef TRACER_ON
        rbus.tracerMark("MaxMinAllowedVoltageTask::execute() end");
#endif        
    }
}

class DeviceSetupCache
{
public:
    DeviceSetupCache(const uint64_t uId) : cacheUniqueID(uId), 
                                        cacheGlobalTransactionCount(-1), 
                                        taskIndexList(), 
                                        rtvTaskIndexList(),
                                        taskTcMap(),
                                        valueCaches(),
                                        removeSupplyTaskSet(),
                                        isDataValid(false),
                                        errorCxtInfo()
    {
        // Intentionally left blank.
    }
    virtual ~DeviceSetupCache()
    {
        for (auto cache : valueCaches) {
            delete cache.second;
        }
    }

    uint64_t getUniqueId() const { return cacheUniqueID; }
    uint64_t getGlobalTransactionCount() const { return cacheGlobalTransactionCount; }
    void setGlobalTransactionCount(uint64_t GlobalTransactionCount) { cacheGlobalTransactionCount = GlobalTransactionCount; }
    void setDataValidStatus(bool valid) 
    { 
        isDataValid = valid;
        if (valid)
            errorCxtInfo = "";
    }
    bool getDataValidStatus() const { return isDataValid; }
    std::string getErrorCxtInfo() const { return errorCxtInfo; }
    virtual void dump(int lvl = 0) const;
    virtual bool validateAndPrep(const UTL_DeviceSetupStruct& dss);
    virtual bool validateRtv(const UTL_DeviceSetupStruct& dss);
    virtual void execute(const UTL_DeviceSetupStruct& dss);

private:
    uint64_t cacheUniqueID;
    uint64_t cacheGlobalTransactionCount;
    std::vector<int> taskIndexList;
    std::vector<int> rtvTaskIndexList;
    std::map<int, uint64_t> taskTcMap;
    std::map<UTL_DeviceSetupTaskEnum, Gx1PpmuTaskBase*> valueCaches;

    SetVoltageTask setVoltageTask;
    SetCurrentTask setCurrentTask;
    MaxMinAllowedVoltageTask maxMinAllowedVoltageTask;

    std::set<int> removeSupplyTaskSet;
    bool isDataValid;
    std::string errorCxtInfo;

    DeviceSetupCache(const DeviceSetupCache&);            // No copy
    DeviceSetupCache& operator=(const DeviceSetupCache&); // No assignment
};

bool DeviceSetupCache::validateAndPrep(const UTL_DeviceSetupStruct& dss)
{
    if (getGlobalTransactionCount() == dss.GlobalTransactionCount) {
        return true;
    }

    // Iterate over the Tasks and process the ones which are for current driver
    int errCnt(0);
    // Some changes are made in some tasks.
    auto& supplyConnectModeMap(prSupplyConnectMode->getTaskPropertyMap(dss.UniqueID));
    if (!valueCaches.empty() || !supplyConnectModeMap.empty()) {
        for (auto& propertyMap : supplyConnectModeMap) {
            const UTL_DeviceSetupTask& task(dss.Tasks[propertyMap.first]);

            if (propertyMap.second != task.TransactionCount) {
                utl_IPinML iPins(UTL_GetInternalPinML(task.Pins));
                iPins.SetFilter(GxPpmuHwAttr);
                if (!prSupplyConnectMode->validateDeviceSetupData(iPins, task)) {
                    errCnt++;
                    errorCxtInfo += task.CxtInfo + ", ";
                }

                if (errCnt == 0)
                    prSupplyConnectMode->setCache(iPins, static_cast<const DSSupplyConnectModeM&>(task.Value));
            }

            if (errCnt > ERROR_NUM) {
                return false;
            }
        }

        for (auto& cache : valueCaches) {
            for (auto& taskIndex : cache.second->getTaskIndexList()) {
                const uint64_t& transactionCount(cache.second->getTransactionCount(taskIndex));
                const UTL_DeviceSetupTask& task(dss.Tasks[taskIndex]);

                if (transactionCount != task.TransactionCount) {
                    utl_IPinML iPins(UTL_GetInternalPinML(task.Pins));
                    iPins.SetFilter(GxPpmuHwAttr);
                    if (cache.second->validate(iPins, task)) {
                        cache.second->updateCache(iPins, task);
                        if (task.TaskEnum == UTL_DeviceSetupTaskEnum::SetVoltage || task.TaskEnum == UTL_DeviceSetupTaskEnum::MaxAllowedCurrent || task.TaskEnum == UTL_DeviceSetupTaskEnum::MinAllowedCurrent)
                            setVoltageTask.initPinsAndData(taskIndex, iPins);
                        else if (task.TaskEnum == UTL_DeviceSetupTaskEnum::SetCurrent)
                            setCurrentTask.initPinsAndData(taskIndex, iPins);
                        else if (task.TaskEnum == UTL_DeviceSetupTaskEnum::MaxAllowedVoltage || task.TaskEnum == UTL_DeviceSetupTaskEnum::MinAllowedVoltage)
                            maxMinAllowedVoltageTask.initPinsAndData(taskIndex, iPins);
                        cache.second->setTransactionCount(taskIndex, task.TransactionCount);
                    } else {
                        ++errCnt;
                        errorCxtInfo += task.CxtInfo + ", ";
                    }
                }

                if (errCnt > ERROR_NUM) {
                    return false;
                }
            }
        }
    }
    else {
        // A new Devicesetup is created.
        int taskIndex(0);
        for (auto it(dss.Tasks.begin()); it != dss.Tasks.end(); ++it, ++taskIndex) {
            if (errCnt > ERROR_NUM) {
                return false;
            }
            const UTL_DeviceSetupTask& task(*it);
            utl_IPinML iPins(UTL_GetInternalPinML(task.Pins));
            const utl_HWAttr& iPinsHwTypes(iPins.GetAllTypes());
            if (iPinsHwTypes.Contains(GxPpmuHwAttr)) {
                Gx1PpmuTaskBase* cacher(nullptr);
                iPins.SetFilter(GxPpmuHwAttr);

                // validate value for task
                auto itr(valueCaches.find(task.TaskEnum));
                if (itr != valueCaches.end()) {
                    cacher = itr->second;
                    if (cacher->validate(iPins, task)) {
                        cacher->updateCache(iPins, task);
                        if (task.TaskEnum == UTL_DeviceSetupTaskEnum::SetVoltage || task.TaskEnum == UTL_DeviceSetupTaskEnum::MaxAllowedCurrent || task.TaskEnum == UTL_DeviceSetupTaskEnum::MinAllowedCurrent)
                            setVoltageTask.initPinsAndData(taskIndex, iPins);
                        else if (task.TaskEnum == UTL_DeviceSetupTaskEnum::SetCurrent)
                            setCurrentTask.initPinsAndData(taskIndex, iPins);
                        else if (task.TaskEnum == UTL_DeviceSetupTaskEnum::MaxAllowedVoltage || task.TaskEnum == UTL_DeviceSetupTaskEnum::MinAllowedVoltage)
                            maxMinAllowedVoltageTask.initPinsAndData(taskIndex, iPins);
                        
                        cacher->addTaskProperty(taskIndex, task.TransactionCount, task.RtvFlag);
                    } else {
                        ++errCnt;
                    }
                }
                else {
                    switch (task.TaskEnum) {
                        case UTL_DeviceSetupTaskEnum::SupplyConnectMode:
                            prSupplyConnectMode->updateTaskProperty(dss.UniqueID, taskIndex, -1);
                            errCnt += !prSupplyConnectMode->validateDeviceSetupData(iPins, task);
                            if (errCnt == 0)
                                prSupplyConnectMode->setCache(iPins, static_cast<const DSSupplyConnectModeM&>(task.Value));
                            break;
                        case UTL_DeviceSetupTaskEnum::SetVoltage: 
                            cacher = new Gx1PpmuSetVoltageTask();
                            setVoltageTask.initPinsAndData(taskIndex, iPins);
                            break;
                        case UTL_DeviceSetupTaskEnum::MaxExpectedVoltage:
                            cacher = new Gx1PpmuMaxExpectedVoltageTask();
                            break;
                        case UTL_DeviceSetupTaskEnum::SetCurrent:
                            cacher = new Gx1PpmuSetCurrentTask();
                            setCurrentTask.initPinsAndData(taskIndex, iPins);
                            break;
                        case UTL_DeviceSetupTaskEnum::MaxExpectedCurrent:
                            cacher = new Gx1PpmuMaxExpectedCurrentTask();
                            break;
                        case UTL_DeviceSetupTaskEnum::MaxAllowedVoltage:
                            cacher = new Gx1PpmuMaxAllowedVoltageTask();
                            maxMinAllowedVoltageTask.initPinsAndData(taskIndex, iPins);
                            break;
                        case UTL_DeviceSetupTaskEnum::MinAllowedVoltage:
                            cacher = new Gx1PpmuMinAllowedVoltageTask();
                            maxMinAllowedVoltageTask.initPinsAndData(taskIndex, iPins);
                            break;
                        case UTL_DeviceSetupTaskEnum::RemoveSupply:
                            removeSupplyTaskSet.insert(taskIndex);
                            break;
                        case UTL_DeviceSetupTaskEnum::MaxAllowedCurrent:
                            cacher = new Gx1PpmuMaxAllowedCurrentTask();
                            setVoltageTask.initPinsAndData(taskIndex, iPins);
                            break;
                        case UTL_DeviceSetupTaskEnum::MinAllowedCurrent:
                            cacher = new Gx1PpmuMinAllowedCurrentTask();
                            setVoltageTask.initPinsAndData(taskIndex, iPins);
                            break;
                        default: 
                            std::ostringstream stm;
                            stm << LTXC::UTL_PHX_DIGITAL_TYPE_GX1 << ": Invalid Devicesetup task detected in \'" << task.CxtInfo << "\'.\n";
                            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                            stm.str().c_str(),
                                            task.Pins,
                                            NO_SITES, static_cast<EnumS<UTL_DeviceSetupTaskEnum>>(task.TaskEnum), __FILE__, __LINE__);
                            return false;
                    }

                    if (nullptr != cacher) {
                        errCnt += !(cacher->validate(iPins, task));
                        if (errCnt == 0)
                            cacher->updateCache(iPins, task);
                        cacher->addTaskProperty(taskIndex, task.TransactionCount, task.RtvFlag);
                        valueCaches[task.TaskEnum] = cacher;
                    }
                }
            }
        }
    }

    if (errCnt == 0) {
        setVoltageTask.updateData(dss, valueCaches);
        setCurrentTask.updateData(dss, valueCaches);
        maxMinAllowedVoltageTask.updateData(dss, valueCaches);

        errCnt += !setVoltageTask.validateData(dss, errorCxtInfo);
        errCnt += !setCurrentTask.validateData(dss, errorCxtInfo);
        errCnt += !maxMinAllowedVoltageTask.validateData(dss, errorCxtInfo);
    }

    if (errCnt == 0) {
        setGlobalTransactionCount(dss.GlobalTransactionCount);
    }

    return errCnt == 0;
}

bool DeviceSetupCache::validateRtv(const UTL_DeviceSetupStruct& dss)
{
    int errCnt(0);
    for (const auto& cache : valueCaches) {
        for (int rtvTaskIndex : cache.second->getRtvTaskIndexList()) {
            errCnt += !cache.second->validateRtv(dss.Tasks[rtvTaskIndex]);
        }
    }
    return errCnt == 0;
}

void DeviceSetupCache::execute(const UTL_DeviceSetupStruct& dss)
{
    bool isRtvCacheUpdated(false);
    for (const auto& cache : valueCaches) {
        for (int rtvTaskIndex : cache.second->getRtvTaskIndexList()) {
            const UTL_DeviceSetupTask& task(dss.Tasks[rtvTaskIndex]);

            utl_IPinML iPins(UTL_GetInternalPinML(task.Pins));
            iPins.SetFilter(GxPpmuHwAttr);            
            isRtvCacheUpdated |= cache.second->updateRtvCache(iPins, task);
        }
    }

    if (isRtvCacheUpdated) {
        int errCnt(0);

        setVoltageTask.updateData(dss, valueCaches);
        setCurrentTask.updateData(dss, valueCaches);
        maxMinAllowedVoltageTask.updateData(dss, valueCaches);

        errCnt += !setVoltageTask.validateData(dss, errorCxtInfo);
        errCnt += !setCurrentTask.validateData(dss, errorCxtInfo);
        errCnt += !maxMinAllowedVoltageTask.validateData(dss, errorCxtInfo);

        if (errCnt != 0)
            return;
    }

    if (!removeSupplyTaskSet.empty()) {
        for (auto taskIndex : removeSupplyTaskSet) {
            const UTL_DeviceSetupTask& task(dss.Tasks[taskIndex]);
            utl_IPinML iPins(UTL_GetInternalPinML(task.Pins));
            iPins.SetFilter(GxPpmuHwAttr);
            const int numPins(iPins.GetNumPins());
            utl_IPinMLIter pinItr(iPins.Begin());
#ifdef TRACER_ON
            Core::ResourceItem const &rsrcItem(pinItr->GetTesterBusResourceItem());
            Core::Resource rsrc(rsrcItem);
            Core::RegisterBus &rbus(rsrc.getRegisterBus());
            rbus.tracerMark("DeviceSetupCache::execute() !removeSupplyTaskSet.empty() begin");
#endif
            FloatM1D forceM1D(numPins, DEFAULT_VOLTAGE);
            FloatM1D maxIRangeM1D(numPins, IRANGE_50mA);

            // force 0V
            prForceVSetup->Write(iPins, UTL_VI_FORCEV_SETUP_STRUCT(UTL_VI_FORCEV_TASK, forceM1D, forceM1D));
            // set default clamp
            prMeasureSetup->Write(iPins, UTL_VI_MEASURE_SETUP_STRUCT(UTL_VI_MEASURE_IRANGE_TASK, maxIRangeM1D));
            delayMgr->WaitForSystem(); // make sure the Force 0V is settle before disconnect
            // disconnect
            prConnectSetup->Write(iPins, UTL_VI_CONNECT_STRUCT(UTL_VI_DISCONNECT_TASK));
#ifdef TRACER_ON
            rbus.tracerMark("DeviceSetupCache::execute() !removeSupplyTaskSet.empty() end");            
#endif

        }
    }
    
    setVoltageTask.execute(dss, valueCaches);
    setCurrentTask.execute(dss, valueCaches);
    maxMinAllowedVoltageTask.execute(dss, valueCaches);
}

void DeviceSetupCache::dump(int lvl) const
{
    std::cout << Indent(lvl) << "Start of DeviceSetupCache::dump()" << std::endl;
    std::cout << Indent(lvl) << "    cacheUniqueID: " << cacheUniqueID << std::hex << " (0x" << cacheUniqueID << ")" << std::dec << std::endl;
    std::cout << Indent(lvl) << "    cacheGlobalTransactionCount: " << cacheGlobalTransactionCount << std::endl;
    std::cout << Indent(lvl) << "    valueCaches: size()=" << valueCaches.size() << "\n";
    std::cout << Indent(lvl + 1) << "Start of SetVoltageTask dump\n";
    setVoltageTask.dump(lvl + 1);
    std::cout << Indent(lvl + 1) << "Start of SetCurrentTask dump\n";
    setCurrentTask.dump(lvl + 1);
    std::cout << Indent(lvl) << "End   of DeviceSetupCache::dump()" << std::endl;
}

class Gx1DeviceSetupCacheManager
{
public:
    static Gx1DeviceSetupCacheManager& Reference();

    void validateAndPrep(const UTL_DeviceSetupStruct& dss);
    void execute(const UTL_DeviceSetupStruct& dss);
    void clear(uint64_t uniqueId);
    void dump(uint64_t uniqueId, int lvl) const;

private:
    Gx1DeviceSetupCacheManager() : DeviceSetupCacheMap()
    { /* Intentionally left blank*/ }
    virtual ~Gx1DeviceSetupCacheManager()
    {
        for (auto it(DeviceSetupCacheMap.begin()); it != DeviceSetupCacheMap.end(); ++it) {
            delete it->second;
            DeviceSetupCacheMap.erase(it);
        }
        delete prSupplyConnectMode;
    }

    std::map<uint64_t, DeviceSetupCache*> DeviceSetupCacheMap;
};

Gx1DeviceSetupCacheManager& Gx1DeviceSetupCacheManager::Reference()
{
    static Gx1DeviceSetupCacheManager* self(new Gx1DeviceSetupCacheManager());
    return *self;
}

void Gx1DeviceSetupCacheManager::validateAndPrep(const UTL_DeviceSetupStruct& dss)
{    
    auto it(DeviceSetupCacheMap.find(dss.UniqueID));
    if (it != DeviceSetupCacheMap.end()) {
        bool isDataValid(it->second->validateAndPrep(dss));
        it->second->setDataValidStatus(isDataValid);
    }
    else {
        DeviceSetupCache* cache = new DeviceSetupCache(dss.UniqueID);
        if (cache->validateAndPrep(dss)) {
            cache->setDataValidStatus(true);
            DeviceSetupCacheMap[dss.UniqueID] = cache;
        }
        else {
            delete cache;
        }
    }
}

void Gx1DeviceSetupCacheManager::execute(const UTL_DeviceSetupStruct& dss)
{
    auto it(DeviceSetupCacheMap.find(dss.UniqueID));
    if (it != DeviceSetupCacheMap.end()) {
        bool isDataValid(it->second->getDataValidStatus());
        isDataValid &= it->second->validateRtv(dss);
        
        if (isDataValid)
            it->second->execute(dss);
        else {
            std::ostringstream stm;
            stm << LTXC::UTL_PHX_DIGITAL_TYPE_GX1 << ": One or more rows of DeviceSetup failed to resolve, therefore the execution is not done.\n"
                << "The rows with failure: " << it->second->getErrorCxtInfo();
            UTL_ReportError(UTL_ERR_INVALID_SETUP,
                            stm.str().c_str(),
                            NO_SITES,
                            UTL_VOID, __FILE__, __LINE__);
        }
    }
}

void Gx1DeviceSetupCacheManager::clear(uint64_t uniqueId)
{
    auto it(DeviceSetupCacheMap.find(uniqueId));
    if (it != DeviceSetupCacheMap.end()) {
        delete it->second;
        DeviceSetupCacheMap.erase(it);
    }
    prSupplyConnectMode->eraseTaskProperty(uniqueId);
}

void Gx1DeviceSetupCacheManager::dump(uint64_t uniqueId, int lvl) const
{
    std::cout << "Start of Gx1DeviceSetupCacheManager::dump(this=" << this << ", UniqueID=" << uniqueId << ", lvl=" << lvl << "), size()=" << DeviceSetupCacheMap.size() << std::endl;
    if (uniqueId == 9999) {
        int ii = 0;
        for (auto cachePair : DeviceSetupCacheMap) {
            std::cout << "[" << ii << "]:" << std::endl;
            ++ii;
            cachePair.second->dump(lvl+1);
        }
    }
    else {
        auto it(DeviceSetupCacheMap.find(uniqueId));
        if (it != DeviceSetupCacheMap.end()) {
            it->second->dump(lvl+1);
        }
        else {
            std::cout << "Error: Gx1DeviceSetupCacheManager::dump() - DeviceSetupCache with UniqueID: " << uniqueId << " not found." << std::endl;
        }
    }
    std::cout << "End   of Gx1DeviceSetupCacheManager::dump()" << std::endl;
}

class GX1_PPMU_DEVICESETUP : public UTL_PROPERTY_STRUCT_PINML
{
public:
    GX1_PPMU_DEVICESETUP() : UTL_PROPERTY_STRUCT_PINML(UTL::VI_PR_DEVICE_SETUP, UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_VALIDATE))
    {
        // Intentionally left blank.
    }

    void Write(const utl_IPinML& iPins, const UTL_GENERIC_STRUCT& value) override;
};

void GX1_PPMU_DEVICESETUP::Write(const utl_IPinML& iPins, const UTL_GENERIC_STRUCT& value)
{
    const UTL_DeviceSetupStruct& dss(static_cast<const UTL_DeviceSetupStruct&>(value));
    Gx1DeviceSetupCacheManager& cacheMgr(Gx1DeviceSetupCacheManager::Reference());

    switch (dss.Action)
    {
    case UTL_DeviceSetupTaskAction::PREP:
        cacheMgr.clear(dss.UniqueID);
        cacheMgr.validateAndPrep(dss);
        break;
    case UTL_DeviceSetupTaskAction::EXECUTE:
        cacheMgr.execute(dss);
        break;
    case UTL_DeviceSetupTaskAction::CLEAR:
        cacheMgr.clear(dss.UniqueID);
        break;
    case UTL_DeviceSetupTaskAction::DUMP:
        cacheMgr.dump(dss.UniqueID, 0);
        break;
    default:    
        std::ostringstream stm;
        stm << LTXC::UTL_PHX_DIGITAL_TYPE_GX1 << ": Invalid Devicesetup task action detected.\n"
            << "Supported Action are: Prep, Exec, Clear and Dump.";
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                        stm.str().c_str(),
                        NO_SITES, static_cast<EnumS<UTL_DeviceSetupTaskAction>>(dss.Action), __FILE__, __LINE__);
        break;
    }
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

bool GX1_PPMU_DRIVER::CapSupport(const std::string& key, const std::string& value)
{
    if (key.compare("devicesetup") == 0) {
        Gx1DeviceSetupCacheManager& cacheMgr(Gx1DeviceSetupCacheManager::Reference());
        uint64_t uniqueID = 9999;
        if (value.length() > 0) {
            uniqueID = std::stoull(value.c_str());
        }
        cacheMgr.dump(uniqueID, 0);
        return true;
    }
    return false;
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

void GX1_PPMU_DRIVER::InitializeDeviceSetup()
{
    propMgr = GetPropertyManager();
    MaxResourceNum = LTXC::Core::TesterBusIf().getUserSystemTranslator().getMaxPhysicalSlotsPerCage() * PHX_GX1::MAX_CHANNELS_PER_BOARD;
    GxPpmuHwAttr = GetHWTypeFilter();

    prSupplyConnectMode = new Gx1PpmuSupplyConnectMode();

    prForceVSetup  = static_cast<UTL_PROPERTY_STRUCT_PINML*>(GetProperty(VI_PR_FORCEV_SETUP));
    prForceISetup  = static_cast<UTL_PROPERTY_STRUCT_PINML*>(GetProperty(VI_PR_FORCEI_SETUP));
    prConnectSetup = static_cast<UTL_PROPERTY_STRUCT_PINML*>(GetProperty(VI_PR_CONNECT_SETUP));
    prConnectPath  = static_cast<UTL_PROPERTY_ENUM_PM1D<VI_CONNECT_PATH>*>(GetProperty(VI_PR_CONNECT_PATH));
    prMeasureSetup = static_cast<UTL_PROPERTY_STRUCT_PINML*>(GetProperty(VI_PR_MEASURE_SETUP));
    prVForceRange  = static_cast<UTL_PROPERTY_FLOAT_PM1D*>(GetProperty(VI_PR_VFORCE_RANGE));
    prIForceRange  = static_cast<UTL_PROPERTY_FLOAT_PM1D*>(GetProperty(VI_PR_IFORCE_RANGE));
    prVClampMin    = static_cast<UTL_PROPERTY_FLOAT_PM1D*>(GetProperty(VI_PR_VCLAMP_MIN));
    prVClampMax    = static_cast<UTL_PROPERTY_FLOAT_PM1D*>(GetProperty(VI_PR_VCLAMP_MAX));
    prIClampMin    = static_cast<UTL_PROPERTY_FLOAT_PM1D*>(GetProperty(VI_PR_ICLAMP_MIN));
    prIClampMax    = static_cast<UTL_PROPERTY_FLOAT_PM1D*>(GetProperty(VI_PR_ICLAMP_MAX));


    // SetVoltage or ChangeVoltage criteria
    VoltageCriteria.AddInt(CRITERIA_ID_PREV_CONNECT_PATH, UTL_CRITERION_SCALAR, prConnectPath);
    VoltageCriteria.AddInt(CRITERIA_ID_PREV_FORCE_TYPE,   UTL_CRITERION_SCALAR, GetProperty(VI_PR_FORCE_TYPE));
    VoltageCriteria.AddInt(CRITERIA_ID_PREV_CONNECT_MODE, UTL_CRITERION_SCALAR, GetProperty(VI_PR_HS_CONNECT_MODE));

    // SetCurrent or ChangeCurrent criteria
    CurrentCriteria.AddInt(CRITERIA_ID_PREV_CONNECT_PATH, UTL_CRITERION_SCALAR, prConnectPath);
    CurrentCriteria.AddInt(CRITERIA_ID_PREV_FORCE_TYPE,   UTL_CRITERION_SCALAR, GetProperty(VI_PR_FORCE_TYPE));
    CurrentCriteria.AddInt(CRITERIA_ID_PREV_CONNECT_MODE, UTL_CRITERION_SCALAR, GetProperty(VI_PR_HS_CONNECT_MODE));

    // Max/MinAllowedCurrent/Voltage should only be updated in corresponding force mode.
    ClampsCriteria.AddInt(0,    UTL_CRITERION_SCALAR, GetProperty(VI_PR_FORCE_TYPE));

    RegisterProperty(new GX1_PPMU_DEVICESETUP());
}
