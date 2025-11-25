// *****************************************************************************
// dps1_vi_device_setup.cpp
// This is the physical driver for the Device Setup support of the DPS1x VI.
// *****************************************************************************

#include <UnisonDriver.h>
#include "dps1.h"
#include "utl_PinML.h"
#include "UNO_DeviceSetupEnums.h"
#include "dev/UTLDriverSupport.h"
#include "dev/UTLDeviceSetupSupport.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/ResourceMemory.h"
#include "config/phx_dps1/DPS1CalData.h"
#include "XDB/Phoenix/derived/registers/PHX_DPS1.h"
#include "UTL_LevelsSupport.h"
#include <cmath>

// #define TIME_DEBUG 1
// #define DEVICE_SETUP_DEBUG 1

#ifdef TIME_DEBUG
#include "Profiler/Region_Timer.hxx"
#endif

using namespace LTXC;
using namespace LTXC::PHX_DPS1::SEG1::HHOG;

namespace {
////////////////////////////////////////////////////////////////////////
//
#define DRVNAME LTXC::DPS1_VI::DRIVER_NAME

    UTL_DELAY_MANAGER *delayMgr(UTL_DELAY_MANAGER::GetDelayManager());


    UTL_PROPERTY_STRUCT_PINML *prForceVSetup;
    UTL_PROPERTY_FLOAT_PM1D *prVForce;
    UTL_PROPERTY_FLOAT_PM1D *prVForceRange;
    UTL_PROPERTY_FLOAT_PM1D *prIClampMin;
    UTL_PROPERTY_FLOAT_PM1D *prIClampMax;

    UTL_PROPERTY_STRUCT_PINML *prForceISetup;
    UTL_PROPERTY_FLOAT_PM1D *prIForce;
    UTL_PROPERTY_FLOAT_PM1D *prIForceRange;
    UTL_PROPERTY_FLOAT_PM1D *prVClampMin;
    UTL_PROPERTY_FLOAT_PM1D *prVClampMax;

    UTL_PROPERTY_STRUCT_PINML *prConnectSetup;
    UTL_PROPERTY_ENUM_PM1D<VI_GATE_STATE> *prGateState;
    UTL_PROPERTY_ENUM_PM1D<VI_CONNECT_PATH> *prConnectPath;
    UTL_PROPERTY_ENUM_PM1D<VI_CONNECT_MODE> *prConnectMode;
    UTL_PROPERTY_ENUM_PM1D<VI_FORCE_TYPE> *prForceType;

    UTL_PROPERTY_STRUCT_PINML *prMeasureSetup;
    UTL_PROPERTY_MANAGER *propMgr;


    #define DPS1_USE_XDB_POWER_FACTORS
    int ERROR_NUM = 10;

    using DPS1_PR_CONNECT_PATH = UTL_PROPERTY_ENUM_PM1D<VI_CONNECT_PATH>;
    using DPS1_PR_GATE_STATE   = UTL_PROPERTY_ENUM_PM1D<VI_GATE_STATE  >;

    const double DPS1_FORCEV_MIN(0.0);
    const double DPS1_FORCEV_MAX_LI(6.0); // low current mode
    const double DPS1_FORCEV_MAX_HI(1.5); // high current mode
    double const DPS1_CLAMPI_SRC_MIN(0); // sw min
    double const DPS1_CLAMPI_SRC_DEF(10.0e-3); // 10mA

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

    utl_HWAttr& GetDps1xHWAttrFilter() {
        static utl_HWAttr hwAttrFilter;

        if (hwAttrFilter.GetNumHWTypes() == 0) {
            std::lock_guard<std::recursive_mutex> lock(GetMtx());
            hwAttrFilter.Add(UTL_RESOURCE_MANAGER::instance()->GetHardwareType(LTXC::UTL_PHX_HWTYPE_DPS1));
            hwAttrFilter.Add(UTL_RESOURCE_MANAGER::instance()->GetHardwareType(LTXC::UTL_PHX_HWTYPE_DPS1_AS_DPS16));
            hwAttrFilter.Add(UTL_RESOURCE_MANAGER::instance()->GetHardwareType(LTXC::UTL_PHX_HWTYPE_DPS1CBIT));
            hwAttrFilter.DisableInvalidPins(); // Filter out NULL PinType
        }

        return hwAttrFilter;
    }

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
        return string(text);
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

    ///////////////////////////////////////////////////////////////////////////////
    // Dps1xLevelsCache

    class Dps1xLevelsCache
    {
    public:
        Dps1xLevelsCache(UTL_PROPERTY_FLOAT_PM1D* PrLevel, int MaxResources, double ** ValueCachePtr, double ** ResolveValueCachePtr) :
            prLevel(PrLevel), taskIndexList(), taskList(), maxResources(MaxResources) {
            valueCachePtr = *ValueCachePtr = new double[maxResources];
            resolveValueCachePtr = *ResolveValueCachePtr = new double[maxResources];
            for (int i(0); i < maxResources; ++i) {
                valueCachePtr[i] = MAXDOUBLE;
                resolveValueCachePtr[i] = MAXDOUBLE;
            }
        }

        virtual ~Dps1xLevelsCache() {
            // these pointers are deleted in Dps1xDeviceSetupCache
            // delete valueCachePtr;
            // delete resolveValueCachePtr
        }

        bool validate(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task) const;
        void updateCache(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task);
        bool updateRtvCache(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task);
        virtual bool validateRtv(const UTL_DeviceSetupTask& task);
        virtual void updateGlobalCache(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task) {
            // If the derive class needs to updathe the Unison property cache, it must implement this function
        }
        virtual void dump(int lvl = 0) const;

        const Core::Resource & getRtvResource() const { return rtvResource; }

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

    private:
        UTL_PROPERTY_FLOAT_PM1D* prLevel;

    protected:
        struct TaskProperty
        {
            uint64_t TransactionCount;
            bool IsRtvTask;
        };

        double* valueCachePtr;
        double* resolveValueCachePtr;
        Core::Resource resource; // need for the dump function
        Core::Resource rtvResource;
        int maxResources;

        std::vector<int> taskIndexList;
        std::vector<int> rtvTaskIndexList;
        std::map<int, TaskProperty> taskList;


        Dps1xLevelsCache(const Dps1xLevelsCache&);            // No copy constructor
        Dps1xLevelsCache& operator=(const Dps1xLevelsCache&); // No assignment operator
    };

    // Dps1xSupplyConnectMode

    class Dps1xSupplyConnectMode
    {
    public:
        Dps1xSupplyConnectMode(int* supplyConnectModeCacheGlobalPtr, int MaxResources)
            :taskIndexList(), taskList(), supplyConnectModeCacheGlobalPtr(supplyConnectModeCacheGlobalPtr), maxResources(MaxResources)
        {
            valueCachePtr = new int[maxResources];
            for (int i(0); i < maxResources; ++i) {
                valueCachePtr[i] = VI_MODE_REMOTE_HIZ;
            }
        }

        virtual ~Dps1xSupplyConnectMode()
        {
            delete []valueCachePtr;
        }

        bool validate(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task) const;
        void updateCache(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task);
        bool validateRtv(const UTL_DeviceSetupTask& task) const;
        void updateGlobalCache(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task);
        void dump(int lvl) const;

        const Core::Resource & getRtvResource() const { return rtvResource; }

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
        VI_CONNECT_MODE convertEnum(DS_SupplyConnectMode mode) const;

    private:
        struct TaskProperty
        {
            uint64_t TransactionCount;
            bool IsRtvTask;
        };

        int* valueCachePtr;
        Core::Resource resource; // need for the dump function
        Core::Resource rtvResource;
        int maxResources;

        std::vector<int> taskIndexList;
        std::vector<int> rtvTaskIndexList;
        std::map<int, TaskProperty> taskList;

        int* supplyConnectModeCacheGlobalPtr;

    private:
        Dps1xSupplyConnectMode(const Dps1xSupplyConnectMode&);            // No copy constructor
        Dps1xSupplyConnectMode& operator=(const Dps1xSupplyConnectMode&); // No assignment operator
    };

    // Dps1xDeviceSetupCache

    struct ExecTaskInfo {
        FloatM1D levelM1D;
        FloatM1D maxExpectedM1D;
        FloatM1D maxAllowedM1D;
        FloatM1D minAllowedM1D;
        VIConnectModeM1D connectModeM1D;
        Core::Resource allowedRsrc;
        Core::Resource maxExpectedRsrc;
        bool isAnyUnresolvedAllowedValue;
        bool isAnyUnresolvedMaxExpectedValue;
    public:
        ExecTaskInfo() {
            levelM1D.Resize(0);
            maxExpectedM1D.Resize(0);
            maxAllowedM1D.Resize(0);
            minAllowedM1D.Resize(0);
            connectModeM1D.Resize(0);
            isAnyUnresolvedAllowedValue = true;
            isAnyUnresolvedMaxExpectedValue = true;
        }
    };
    // std::map<execTaskIdx, ExecTaskInfo> 
    typedef std::map<int, ExecTaskInfo> ExecTaskInfoMap;

    struct AllowedTaskInfo {
        Core::Resource rsrc;
        FloatM1D maxAllowedM1D;
        FloatM1D minAllowedM1D;
    public:
        AllowedTaskInfo() {
            maxAllowedM1D.Resize(0);
            minAllowedM1D.Resize(0);
        }
    };
    // std::map<allowedTaskIdx, AllowedTaskInfo> 
    typedef std::map<int, AllowedTaskInfo> AllowedTaskInfoMap;

    class Dps1xDeviceSetupCache {
    public:
        Dps1xDeviceSetupCache(const uint64_t uId);
        virtual ~Dps1xDeviceSetupCache();

        uint64_t getGlobalTransactionCount() const;
        void setGlobalTransactionCount(uint64_t GlobalTransactionCount);
        void dump(int lvl = 0) const;
        bool validate(const UTL_DeviceSetupStruct& dss);
        bool validateRtv(const UTL_DeviceSetupStruct& dss);
        bool prepUpdate(const UTL_DeviceSetupStruct& dss);
        bool executeUpdate(const UTL_DeviceSetupStruct& dss);
        const ExecTaskInfoMap & getExecTaskInfoMap(const UTL_DeviceSetupStruct& dss, const UTL_DeviceSetupTaskEnum & taskEnum) const;
        const AllowedTaskInfoMap & getAllowedTaskInfoMap(const UTL_DeviceSetupStruct& dss, const UTL_DeviceSetupTaskEnum & taskEnum) const;
        bool isTaskExist(const UTL_DeviceSetupStruct& dss, const UTL_DeviceSetupTaskEnum & taskEnum);
        bool getValidateStatus() { return validateStatus; }
        void getDataPerSerializerLoop(
            const UTL_DeviceSetupStruct& dss,
            const utl_IPinML & iPins,
            const UTL_DeviceSetupTaskEnum & execTaskEnum,
            FloatM1D & execLevelM1D,
            FloatM1D & maxExpectedLevelM1D,
            FloatM1D & maxAllowedLevelM1D,
            FloatM1D & minAllowedLevelM1D,
            bool needRangeFromUnisonCache = false) const;
#ifdef UNUSED_CODE        
        void getDataPerSerializerLoop(
            const UTL_DeviceSetupStruct& dss,
            const utl_IPinML & iPins,
            const UTL_DeviceSetupTaskEnum & execTaskEnum,
            FloatM1D & execLevelM1D,
            FloatM1D & maxExpectedLevel,
            bool needRangeFromUnisonCache = false) const;
#endif

#ifdef DEVICE_SETUP_DEBUG
        void printSupplyConnectMode(const utl_IPinML& iPins, const std::string & desc);
#endif

    void setProperties(int *supplyConnectModeCacheGlobalPtr, int MaxResources);

    private:
        typedef enum {
            initBit               = 0x0000,
            setVoltageBit         = 0x0001,
            changeVoltageBit      = 0x0002,
            maxExpectedVoltageBit = 0x0004,
            maxAllowedCurrentBit  = 0x0008,
            minAllowedCurrentBit  = 0x0010,
            setCurrentBit         = 0x0020, // unused for DPS1x
            changeCurrentBit      = 0x0040, // unused for DPS1x
            maxExpectedCurrentBit = 0x0080, // unused for DPS1x
            maxAllowedVoltageBit  = 0x0100, // unused for DPS1x
            minAllowedVoltageBit  = 0x0200, // unused for DPS1x
            supplyConnectModeBit  = 0x0400,
        } TaskChangeBits;

        uint64_t cacheUniqueID;
        uint64_t cacheGlobalTransactionCount;
        std::map<UTL_DeviceSetupTaskEnum, Dps1xLevelsCache*> valueCaches;
        Dps1xSupplyConnectMode* supplyConnectModePtr;
        bool hasRemoveSupply;
        int maxResources;

        // cache pointer to be used in both Dps1xLevelsCache and Dps1xDeviceSetupCache to improve test time
        // SetVoltage
        double * setVoltageValueCachePtr;
        double * setVoltageResolveValueCachePtr;
        // MaxExpectedVoltage
        double * maxExpectedVoltageValueCachePtr;
        double * maxExpectedVoltageResolveValueCachePtr;
        // MaxAllowedCurrent
        double * maxAllowedCurrentValueCachePtr;
        double * maxAllowedCurrentResolveValueCachePtr;
        // MinAllowedCurrent
        double * minAllowedCurrentValueCachePtr;
        double * minAllowedCurrentResolveValueCachePtr;

        // global caches pointers passed from Dps1xDeviceSetupCacheManager
        int * supplyConnectModeCacheGlobalPtr;

        // use for fast check if these voltage related tasks exist
        Dps1xLevelsCache* setVoltageCachePtr;
        Dps1xLevelsCache* maxExpectedVoltageCachePtr;
        Dps1xLevelsCache* maxAllowedCurrentCachePtr;
        Dps1xLevelsCache* minAllowedCurrentCachePtr;
        // the information (task M1Ds) for the execute tasks
        ExecTaskInfoMap setVoltageInfoMap;
        // the information (task M1Ds) for the allowed tasks
        AllowedTaskInfoMap maxAllowedCurrentInfoMap;
        AllowedTaskInfoMap minAllowedCurrentInfoMap;

        // task change bits
        int taskChangeBits;
        // Keep track of the validate status in this DUT Setup. If validate fails, it will keep validating to produce error
        bool validateStatus;
        // used for returning a UTL_VOID FloatM1D when task does not exist
        FloatM1D defaultFloatM1D;
        // used for returning a UTL_VOID VIConnectModeM1D when task does not exist
        VIConnectModeM1D defaultConnectModeM1D;
        // this is used for returning an empty ExecTaskInfoMap when dss cannot be found
        ExecTaskInfoMap defaultExecTaskInfoMap;
        // this is used for returning an empty AllowedTaskInfoMap when dss cannot be found
        AllowedTaskInfoMap defaultAllowedTaskInfoMap;

    private:
        void initDataM1D(const utl_IPinML& iPins, int execTaskIdx, ExecTaskInfoMap & execTaskInfoMap);
        void initAllowedDataM1D(const utl_IPinML& iPins, int allowedTaskIdx, AllowedTaskInfoMap & allowedTaskInfoMap);
        void updateTaskChangeBits(const UTL_DeviceSetupTaskEnum & taskEnum);
        bool updateDataM1D(
            const PinML& pins, // pass in for report error message
            const utl_IPinML& iPins, // filtered iPins with the DPS1x hardware type
            const std::string & execTaskName, // pass in for report error message
            const int execTaskIdx,
            const TaskChangeBits execTaskChangeBit,
            ExecTaskInfoMap & execTaskInfoMap);
        bool updateAllowedDataM1D(
            const PinML& pins, // pass in for report error message
            const utl_IPinML& iPins, // filtered iPins with the DPS1x hardware type
            const std::string & allowedTaskName, // pass in for report error message
            const int allowedTaskIdx,
            const TaskChangeBits allowedTaskChangeBit,
            AllowedTaskInfoMap & allowedTaskInfoMap);
        const bool validateDataM1D(
            const PinML& pins, // pass in for report error message
            const utl_IPinML& iPins, // filtered iPins with the DPS1x hardware type
            int execTaskIdx,
            ExecTaskInfoMap & execTaskInfoMap,
            TaskChangeBits execTaskChangeBit,
            VI_FORCE_TYPE forceType) const;
        const bool validateAllowedDataM1D(
            const PinML& pins, // pass in for report error message
            const utl_IPinML& iPins, // filtered iPins with the DPS1x hardware type
            int allowedTaskIdx,
            AllowedTaskInfoMap & allowedTaskInfoMap,
            TaskChangeBits allowedTaskChangeBit,
            VI_FORCE_TYPE forceType) const;

    private:
    protected:
        Dps1xDeviceSetupCache(const Dps1xDeviceSetupCache&);            // No copy constructor
        Dps1xDeviceSetupCache& operator=(const Dps1xDeviceSetupCache&); // No assignment operator
    };

    // Dps1xDeviceSetupCacheManager

    class Dps1xDeviceSetupCacheManager
    {
    private:
        std::map<uint64_t, Dps1xDeviceSetupCache *> CacheMap;

        Dps1xDeviceSetupCacheManager();
        virtual ~Dps1xDeviceSetupCacheManager();

    public:
        static Dps1xDeviceSetupCacheManager &Reference();

        bool addDps1xDeviceSetupCache(const uint64_t uId, Dps1xDeviceSetupCache* cachePtr);


        bool validateDps1xDeviceSetupCache(const UTL_DeviceSetupStruct& dss);
        bool     prepDps1xDeviceSetupCache(const UTL_DeviceSetupStruct& dss);
        bool  executeDps1xDeviceSetupCache(const UTL_DeviceSetupStruct& dss);
        const ExecTaskInfoMap & getExecTaskInfoMap(const UTL_DeviceSetupStruct& dss, const UTL_DeviceSetupTaskEnum & taskEnum) const;
        const AllowedTaskInfoMap & getAllowedTaskInfoMap(const UTL_DeviceSetupStruct& dss, const UTL_DeviceSetupTaskEnum & taskEnum) const;
        bool isTaskExist(const UTL_DeviceSetupStruct& dss, const UTL_DeviceSetupTaskEnum & taskEnum);
        void getDataPerSerializerLoop(
            const UTL_DeviceSetupStruct& dss,
            const utl_IPinML & iPins,
            const UTL_DeviceSetupTaskEnum & execTaskEnum,
            FloatM1D & execLevelM1D,
            FloatM1D & maxExpectedLevelM1D,
            FloatM1D & maxAllowedLevelM1D,
            FloatM1D & minAllowedLevelM1D,
            bool needRangeFromUnisonCache = false) const;
#ifdef UNUSED_CODE
        void getDataPerSerializerLoop(
            const UTL_DeviceSetupStruct& dss,
            const utl_IPinML & iPins,
            const UTL_DeviceSetupTaskEnum & execTaskEnum,
            FloatM1D & execLevelM1D,
            FloatM1D & maxExpectedLevel,
            bool needRangeFromUnisonCache = false) const;
#endif
        bool getValidateStatus(const UTL_DeviceSetupStruct& dss);
        void setProperties(int MaxResources);

        void clear(uint64_t uniqueID);
        void dump(uint64_t uniqueID, int lvl = 0) const;

    private:
        // used for returning a UTL_VOID FloatM1D when task does not exist
        FloatM1D defaultFloatM1D;
        // used for returning a UTL_VOID VIConnectModeM1D when task does not exist
        VIConnectModeM1D defaultConnectModeM1D;
        // this is used for returning an empty ExecTaskInfoMap when dss cannot be found
        ExecTaskInfoMap defaultExecTaskInfoMap;
        // this is used for returning an empty AllowedTaskInfoMap when dss cannot be found
        AllowedTaskInfoMap defaultAllowedTaskInfoMap;

        // global variables to keep up-to-date cached values
        int maxResources;
        int * supplyConnectModeCacheGlobalPtr;

    private:
        Dps1xDeviceSetupCacheManager(const Dps1xDeviceSetupCacheManager&);            // No copy constructor
        Dps1xDeviceSetupCacheManager& operator=(const Dps1xDeviceSetupCacheManager&); // No assignment operator
    };

    // DPS1_PR_DEVICE_SETUP

    class DPS1_PR_DEVICE_SETUP : public UTL_PROPERTY_STRUCT_PINML
    {
    public:
        DPS1_PR_DEVICE_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int MaxResources);

        // bool Validate(const utl_IPinML &iPins, const UTL_GENERIC_STRUCT &value) const override;
        void Write(const utl_IPinML &iPins, const UTL_GENERIC_STRUCT &value) override;

    protected:
        void executeSetVoltage (Dps1xDeviceSetupCacheManager &cacheMgr, const UTL_DeviceSetupStruct & dss);
        void executeRemoveSupply (Dps1xDeviceSetupCacheManager &cacheMgr, const UTL_DeviceSetupStruct & dss);
        void executeCurrentClamp (Dps1xDeviceSetupCacheManager &cacheMgr, const UTL_DeviceSetupStruct & dss);

#ifdef DEVICE_SETUP_DEBUG
        // use for debug property caches
        void printPropertyCache(utl_IPinML iPins, DPS1_PR_GATE_STATE *prop, const std::string & desc) const;
        void printPropertyCache(utl_IPinML iPins, DPS1_PR_CONNECT_PATH *prop, const std::string & desc) const;
        void printPropertyCache(utl_IPinML iPins, UTL_PROPERTY_FLOAT_PM1D *prop, const std::string & levelName, const std::string & desc) const;
#endif

        enum CRITERIA_ID
        {
            // common criteria
            CRITERIA_ID_PREV_GATE_STATE,
            CRITERIA_ID_PREV_CONNECT_PATH,
        };
        UTL_SERIALIZE_CRITERIA voltageCriteria;

        unsigned maxResources;
    };

    static DPS1_PR_DEVICE_SETUP* PrDeviceSetup(NULL);
}

#if DEVICE_SETUP_DEBUG
void DebugPrint(const BasicVar &bVar) {
    SV_TYPE theType(bVar.GetType());
    SV_CONFIG theConfig(bVar.GetConfig());
    SV_CONFIG theDataConfig(bVar.GetDataConfig());

    fprintf(stdout, "[debug] theType: %s, theConfig: %s, theDataConfig: %s\n",
        (theType == SV_ENUM ) ? "SV_ENUM" :
        (theType == SV_FLOAT) ? "SV_FLOAT" :
        (theType == SV_INT  ) ? "SV_INT" : "?",
        (theConfig == SV_SCALAR_S) ? "SV_SCALAR_S" :
        (theConfig == SV_SCALAR_M) ? "SV_SCALAR_M" :
        (theConfig == SV_ARRAY_S1D) ? "SV_ARRAY_S1D" :
        (theConfig == SV_ARRAY_M1D) ? "SV_ARRAY_M1D" :
        (theConfig == SV_ARRAY_S2D) ? "SV_ARRAY_S2D" :
        (theConfig == SV_ARRAY_M2D) ? "SV_ARRAY_M2D" : "?",
        (theDataConfig == SV_SCALAR_S) ? "SV_SCALAR_S" :
        (theDataConfig == SV_SCALAR_M) ? "SV_SCALAR_M" :
        (theDataConfig == SV_ARRAY_S1D) ? "SV_ARRAY_S1D" :
        (theDataConfig == SV_ARRAY_M1D) ? "SV_ARRAY_M1D" :
        (theDataConfig == SV_ARRAY_S2D) ? "SV_ARRAY_S2D" :
        (theDataConfig == SV_ARRAY_M2D) ? "SV_ARRAY_M2D" : "?");
}
const UTL_DeviceSetupTask& DebugGetTask(const std::vector<UTL_DeviceSetupTask> &tasks, unsigned idx)
{
    const UTL_DeviceSetupTask dummy = {
        UTL_DeviceSetupTaskEnum::SetCurrent,
        UTL::UTL_VOID,
        UTL::UTL_VOID,
        false,
        0,
        "<empty cxtinfo>"};
    return (idx < tasks.size()) ? tasks[idx] : tasks[0];
}
#endif

//--------------------------
// Dps1xLevelsCache
//--------------------------

bool Dps1xLevelsCache::validateRtv(const UTL_DeviceSetupTask& task)
{
    utl_IPinML iPins(UTL_GetInternalPinML(task.Pins));
    iPins.SetFilter(GetDps1xHWAttrFilter());

    return validate(iPins, task);
}

void Dps1xLevelsCache::dump(int lvl) const
{
    for (auto& task : taskList) {
        std::cout << Indent(lvl) << "Task (index, transaction count, RTV flag): ("
                  << task.first << ",\t" << task.second.TransactionCount << ",\t" << task.second.IsRtvTask << ")\n";
    }

    std::cout << Indent(lvl) << "Cache: empty()=" << (resource.empty() ? "true" : "false") << std::endl;
    std::cout << Indent(lvl) << "valueCache:";
    for (Core::RsrcItemIter itemItr(resource); !itemItr.atEnd(); ++itemItr) {
        const utl_PinSRec & pinRec(utl_PinSRec::Lookup(itemItr.getResourceItem()));
        const int inst(pinRec.GetInstance());
        std::cout << " [" << inst << "]=" << valueCachePtr[inst];
    }
    std::cout << std::endl;
}

//--------------------------
// Dps1xLevelsCache
//--------------------------

bool Dps1xLevelsCache::validate(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task) const
{
    const BasicVar& bVar(task.Value);
    SV_TYPE theType(bVar.GetType());
    SV_CONFIG theConfig(bVar.GetConfig());

    if ((theType != SV_FLOAT) || ((theConfig != SV_SCALAR_S) && (theConfig != SV_SCALAR_M))) {
        std::ostringstream stm;
        stm << LTXC::DPS1_VI::DRIVER_NAME << ": Invalid variable type detected in '" << task.CxtInfo << "', expected scalar FloatM value.\n";

        UTL_ReportError(UTL_ERR_TYPE_MISMATCH,
                        stm.str().c_str(),
                        task.Pins,
                        NO_SITES, bVar, __FILE__, __LINE__);
        return false;
    }

    const FloatM1D value(iPins.GetNumPins(), static_cast<const FloatM &>(bVar));
    return ValidateLevels(prLevel, iPins, value);
}

void Dps1xLevelsCache::updateCache(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task)
{
    const BasicVar& bVar(task.Value);
    utl_IPinMLIter pinItr;
    SV_TYPE theType(bVar.GetType());
    SV_CONFIG theConfig(bVar.GetConfig());

    if (bVar.GetDataConfig() & SV_SCALAR_S) {
        const double scalarValue(((static_cast<const FloatM &>(bVar)).GetScalarValue()));
        for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
            const int inst((*pinItr).GetInstance());
            valueCachePtr[inst] = scalarValue;
        }
    } else {
        const FloatM& value(bVar.GetFloatM());
        utl_IRFloatMIter ivalue(value, pinItr);
        for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
            const int inst((*pinItr).GetInstance());
            valueCachePtr[inst] = *ivalue;
        }
    }

    const Core::Resource &rsrc(iPins.GetFilteredTesterBusResource());
    if (task.RtvFlag) {
        resource -= rsrc;
        rtvResource += rsrc;
    } else {
        resource += rsrc;
        rtvResource -= rsrc;
    }
}

bool Dps1xLevelsCache::updateRtvCache(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task)
{
    bool isCacheUpdated(false);

    utl_IPinMLIter pinItr;
    const FloatM& value(static_cast<const FloatM &>(task.Value));
    utl_IRFloatMIter ivalue(value, pinItr);
    for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
        const int inst((*pinItr).GetInstance());
        const LTXC::Core::ResourceItem &rsrcItem(pinItr->GetTesterBusResourceItem());
        if (rtvResource.contains(rsrcItem) == true) {
            valueCachePtr[inst] = *ivalue;
            isCacheUpdated = true;
        }
    }
    return isCacheUpdated;
}

//--------------------------
// Dps1xSupplyConnectMode
//--------------------------

bool Dps1xSupplyConnectMode::validate(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task) const
{
    const BasicVar& bVar(task.Value);
    SV_TYPE theType(bVar.GetType());
    SV_CONFIG theConfig(bVar.GetConfig());
    if ((theType != SV_ENUM) || ((theConfig != SV_SCALAR_S) && (theConfig != SV_SCALAR_M))) {
        std::ostringstream stm;
        stm << LTXC::DPS1_VI::DRIVER_NAME << ": Invalid variable type detected in '" << task.CxtInfo << "', expected scalar EnumM<...> value.\n";

        UTL_ReportError(UTL_ERR_TYPE_MISMATCH,
                        stm.str().c_str(),
                        task.Pins,
                        NO_SITES, bVar, __FILE__, __LINE__);
        return false;
    }

    // DPS1x supports DS_SupplyConnectMode::Remote only
    auto chkDSSupplyConnectMode = [&] (DS_SupplyConnectMode ds_value) -> bool {
        if (ds_value != DS_SupplyConnectMode::Remote) {
            std::ostringstream stm;
            stm << LTXC::DPS1_VI::DRIVER_NAME
                << ": Invalid SupplyConnectMode task value detected in '" << task.CxtInfo << "'.\n"
                << "Supported SupplyConnectMode task value are: Remote.";

            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                            stm.str().c_str(),
                            task.Pins,
                            NO_SITES, static_cast<EnumS<DS_SupplyConnectMode> >(ds_value), __FILE__, __LINE__);
            return false;
        }
        return true;
    };

    const DSSupplyConnectModeM& value(static_cast<const DSSupplyConnectModeM&>(bVar));

    utl_IPinMLIter pinItr;
    utl_IREnumMIter ivalue(value, pinItr);
    for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
        if (!chkDSSupplyConnectMode(static_cast<DS_SupplyConnectMode>(*ivalue))) {
            return false;
        }
    }
    return true;
}

void Dps1xSupplyConnectMode::updateCache(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task)
{
    const BasicVar& bVar(task.Value);
    utl_IPinMLIter pinItr;
    if (bVar.GetDataConfig() & SV_SCALAR_S) {
        const VI_CONNECT_MODE scalarValue(convertEnum(static_cast<DS_SupplyConnectMode>((static_cast<const DSSupplyConnectModeM &>(bVar)).GetScalarValue())));
        const Core::Resource &rsrc(iPins.GetFilteredTesterBusResource());
        for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
            const int inst((*pinItr).GetInstance());
            valueCachePtr[inst] = scalarValue;
        }
        if (task.RtvFlag) {
            resource -= rsrc;
            rtvResource += rsrc;
        } else {
            resource += rsrc;
            rtvResource -= rsrc;
        }
    } else {
        // unreachable: DPS1x only support REMOTE mode
        const DSSupplyConnectModeM& value(bVar.GetEnumM());
        utl_IREnumMIter ivalue(value, pinItr);
        for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
            const int inst((*pinItr).GetInstance());
            const Core::ResourceItem &resourceItem(pinItr->GetTesterBusResourceItem());
            valueCachePtr[inst] = convertEnum(static_cast<DS_SupplyConnectMode>(*ivalue));
            resource += resourceItem;
            rtvResource -= resourceItem;
        }
    }
}

bool Dps1xSupplyConnectMode::validateRtv(const UTL_DeviceSetupTask& task) const
{
    utl_IPinML iPins(UTL_GetInternalPinML(task.Pins));
    iPins.SetFilter(GetDps1xHWAttrFilter());

    return validate(iPins, task);
}

void Dps1xSupplyConnectMode::updateGlobalCache(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task)
{
    for (utl_IPinMLIter pinItr(iPins.Begin()); !pinItr.End() ; pinItr++) {
        const int inst((*pinItr).GetInstance());
        supplyConnectModeCacheGlobalPtr[inst] = valueCachePtr[inst];
    }
}

void Dps1xSupplyConnectMode::dump(int lvl) const
{
    for (auto& task : taskList) {
        std::cout << Indent(lvl) << "Task (index, transaction count, RTV flag): ("
            << task.first << ",\t" << task.second.TransactionCount << ",\t" << task.second.IsRtvTask << ")\n";
    }

    std::cout << Indent(lvl) << "Cache: empty()=" << (resource.empty() ? "true" : "false") << std::endl;
    std::cout << Indent(lvl) << "valueCache:";
    for (Core::RsrcItemIter itemItr(resource); !itemItr.atEnd(); ++itemItr) {
        const utl_PinSRec & pinRec(utl_PinSRec::Lookup(itemItr.getResourceItem()));
        const int inst(pinRec.GetInstance());
        const VI_CONNECT_MODE connectMode(static_cast<VI_CONNECT_MODE>(valueCachePtr[inst]));
        std::cout << " [" << inst << "]=" << (connectMode == VI_MODE_LOCAL ? "Local" : "Remote");
    }
    std::cout << std::endl;
}

VI_CONNECT_MODE Dps1xSupplyConnectMode::convertEnum(DS_SupplyConnectMode mode) const
{
    switch (mode) {
        case UTL::DS_SupplyConnectMode::Local  : break;
        case UTL::DS_SupplyConnectMode::Remote : return VI_MODE_REMOTE;
    }
    return VI_MODE_REMOTE;
}

//--------------------------
// Dps1xDeviceSetupCache
//--------------------------

Dps1xDeviceSetupCache::Dps1xDeviceSetupCache(uint64_t uId) :
    cacheUniqueID(uId),
    cacheGlobalTransactionCount(-1),
    hasRemoveSupply(false),
    maxResources(0),
    supplyConnectModePtr(nullptr),
    setVoltageValueCachePtr               (nullptr),
    setVoltageResolveValueCachePtr        (nullptr),
    maxExpectedVoltageValueCachePtr       (nullptr),
    maxExpectedVoltageResolveValueCachePtr(nullptr),
    maxAllowedCurrentValueCachePtr        (nullptr),
    maxAllowedCurrentResolveValueCachePtr (nullptr),
    minAllowedCurrentValueCachePtr        (nullptr),
    minAllowedCurrentResolveValueCachePtr (nullptr),
    supplyConnectModeCacheGlobalPtr(nullptr),
    setVoltageCachePtr        (nullptr),
    maxExpectedVoltageCachePtr(nullptr),
    maxAllowedCurrentCachePtr (nullptr),
    minAllowedCurrentCachePtr (nullptr),
    taskChangeBits       (initBit),
    validateStatus       (true),
    defaultFloatM1D      (UTL_VOID),
    defaultConnectModeM1D(UTL_VOID)
    {}

Dps1xDeviceSetupCache::~Dps1xDeviceSetupCache()
{
    for (auto cache : valueCaches) {
        delete cache.second;
    }
    delete supplyConnectModePtr;
    delete []setVoltageValueCachePtr;
    delete []setVoltageResolveValueCachePtr;
    delete []maxExpectedVoltageValueCachePtr;
    delete []maxExpectedVoltageResolveValueCachePtr;
    delete []maxAllowedCurrentValueCachePtr;
    delete []maxAllowedCurrentResolveValueCachePtr;
    delete []minAllowedCurrentValueCachePtr;
    delete []minAllowedCurrentResolveValueCachePtr;
}

uint64_t Dps1xDeviceSetupCache::getGlobalTransactionCount() const
{
    return cacheGlobalTransactionCount;
}

void Dps1xDeviceSetupCache::setGlobalTransactionCount(uint64_t GlobalTransactionCount)
{
    cacheGlobalTransactionCount = GlobalTransactionCount;
}

bool Dps1xDeviceSetupCache::validate(const UTL_DeviceSetupStruct& dss)
{
    // it has more than one instances but no changed,
    // no need to update cache values
    if (getGlobalTransactionCount() == dss.GlobalTransactionCount && validateStatus) {
        return true;
    }

    // Iterate over the Tasks and process the ones which are for current driver
    int errCnt(0);
    switch (dss.Action) {
    case UTL_DeviceSetupTaskAction::PREP:
    {
        taskChangeBits = initBit;
        int setVoltageIdx(0);
        int changeVoltageIdx(0);
        int setCurrentIdx(0);
        int changeCurrentIdx(0);
        int maxAllowedCurrentIdx(0);
        int minAllowedCurrentIdx(0);

        // validate SupplyConnectMode
        if (supplyConnectModePtr) {
             for (auto& taskIndex : supplyConnectModePtr->getTaskIndexList()) {
                 const uint64_t& transactionCount(supplyConnectModePtr->getTransactionCount(taskIndex));
                 const UTL_DeviceSetupTask& task(dss.Tasks[taskIndex]);
                 if (transactionCount != task.TransactionCount || !validateStatus) {
                     utl_IPinML iPins(UTL_GetInternalPinML(task.Pins));
                     iPins.SetFilter(GetDps1xHWAttrFilter());
                     const bool isPass(supplyConnectModePtr->validate(iPins, task));
                     errCnt += !isPass;
                     validateStatus &= isPass;
                 }

                 if (errCnt > ERROR_NUM) {
                     return false;
                 }
            }
        } else {
            int taskIndex(0);
            for (auto it(dss.Tasks.begin()); it != dss.Tasks.end(); ++it, ++taskIndex) {
                if (errCnt > ERROR_NUM) {
                    return false;
                }
                const UTL_DeviceSetupTask& task(*it);
                if (task.TaskEnum == UTL_DeviceSetupTaskEnum::SupplyConnectMode) {
                    utl_IPinML iPins(UTL_GetInternalPinML(task.Pins));
                    const utl_HWAttr& iPinsHwTypes(iPins.GetAllTypes());
                    if (iPinsHwTypes.Contains(GetDps1xHWAttrFilter())) {
                        iPins.SetFilter(GetDps1xHWAttrFilter());
                        if (!supplyConnectModePtr) {
                            supplyConnectModePtr = new Dps1xSupplyConnectMode(supplyConnectModeCacheGlobalPtr, maxResources);
                        }
                        const bool isPass(supplyConnectModePtr->validate(iPins, task));
                        errCnt += !isPass;
                        validateStatus &= isPass;
                        supplyConnectModePtr->addTaskProperty(taskIndex, -1, task.RtvFlag);
                    }
                }
            }
        }

        // Some changes are made in some tasks.
        if (!valueCaches.empty()) {
            for (auto& cache : valueCaches) {
                for (auto& taskIndex : cache.second->getTaskIndexList()) {
                    const uint64_t& transactionCount(cache.second->getTransactionCount(taskIndex));
                    const UTL_DeviceSetupTask& task(dss.Tasks[taskIndex]);

                    if (transactionCount != task.TransactionCount || !validateStatus) {
                        utl_IPinML iPins(UTL_GetInternalPinML(task.Pins));
                        iPins.SetFilter(GetDps1xHWAttrFilter());

                        // Need to stuff the PropertyManager in context before using it.
                        UTL_PROPERTY_MANAGER::StuffContext stuffer(propMgr, task.Pins);

                        const bool isPass(cache.second->validate(iPins, task));
                        errCnt += !isPass;
                        validateStatus &= isPass;
                        if (isPass) {
                            // init exec task data M1D
                            if (task.TaskEnum == UTL_DeviceSetupTaskEnum::SetVoltage)
                                initDataM1D(iPins, setVoltageIdx++, setVoltageInfoMap);
                            // init allowed task data M1D
                            else if (task.TaskEnum == UTL_DeviceSetupTaskEnum::MaxAllowedCurrent)
                                initAllowedDataM1D(iPins, maxAllowedCurrentIdx++, maxAllowedCurrentInfoMap);
                            else if (task.TaskEnum == UTL_DeviceSetupTaskEnum::MinAllowedCurrent)
                                initAllowedDataM1D(iPins, minAllowedCurrentIdx++, minAllowedCurrentInfoMap);
                        }
                    }

                    if (errCnt > ERROR_NUM) {
                        return false;
                    }
                }
            }
            return errCnt == 0;
        }

        // A new DUT setup is created.
        int taskIndex(0);
        for (auto it(dss.Tasks.begin()); it != dss.Tasks.end(); ++it, ++taskIndex) {
            if (errCnt > ERROR_NUM) {
                return false;
            }
            const UTL_DeviceSetupTask& task(*it);
            utl_IPinML iPins(UTL_GetInternalPinML(task.Pins));
            const utl_HWAttr& iPinsHwTypes(iPins.GetAllTypes());
            if (iPinsHwTypes.Contains(GetDps1xHWAttrFilter())) {
                Dps1xLevelsCache* cacher(nullptr);
                iPins.SetFilter(GetDps1xHWAttrFilter());

                // validate value for task
                auto itr(valueCaches.find(task.TaskEnum));
                if (itr != valueCaches.end()) {
                    cacher = itr->second;
                    const bool isPass(cacher->validate(iPins, task));
                    errCnt += !isPass;
                    validateStatus &= isPass;
                    if (isPass) {
                        // init exec task data M1D
                        if (task.TaskEnum == UTL_DeviceSetupTaskEnum::SetVoltage)
                            initDataM1D(iPins, setVoltageIdx++, setVoltageInfoMap);
                        // init allowed task data M1D
                        else if (task.TaskEnum == UTL_DeviceSetupTaskEnum::MaxAllowedCurrent)
                            initAllowedDataM1D(iPins, maxAllowedCurrentIdx++, maxAllowedCurrentInfoMap);
                        else if (task.TaskEnum == UTL_DeviceSetupTaskEnum::MinAllowedCurrent)
                            initAllowedDataM1D(iPins, minAllowedCurrentIdx++, minAllowedCurrentInfoMap);
                    }
                    cacher->addTaskProperty(taskIndex, -1, task.RtvFlag);
                }
                else {
                    switch (task.TaskEnum) {
                        case UTL_DeviceSetupTaskEnum::SetVoltage: 
                            setVoltageCachePtr = cacher = new Dps1xLevelsCache(prVForce, maxResources, &setVoltageValueCachePtr, &setVoltageResolveValueCachePtr);
                            initDataM1D(iPins, setVoltageIdx++, setVoltageInfoMap);
                            break;
                        case UTL_DeviceSetupTaskEnum::MaxExpectedVoltage:
                            maxExpectedVoltageCachePtr = cacher = new Dps1xLevelsCache(prVForceRange, maxResources, &maxExpectedVoltageValueCachePtr, &maxExpectedVoltageResolveValueCachePtr);
                            break;
                        case UTL_DeviceSetupTaskEnum::MaxAllowedCurrent:
                            maxAllowedCurrentCachePtr = cacher = new Dps1xLevelsCache(prIClampMax, maxResources, &maxAllowedCurrentValueCachePtr, &maxAllowedCurrentResolveValueCachePtr);
                            initAllowedDataM1D(iPins, maxAllowedCurrentIdx++, maxAllowedCurrentInfoMap);
                            break;
                        case UTL_DeviceSetupTaskEnum::MinAllowedCurrent:
                            minAllowedCurrentCachePtr = cacher = new Dps1xLevelsCache(prIClampMax, maxResources, &minAllowedCurrentValueCachePtr, &minAllowedCurrentResolveValueCachePtr);
                            initAllowedDataM1D(iPins, minAllowedCurrentIdx++, minAllowedCurrentInfoMap);
                            break;
                        case UTL_DeviceSetupTaskEnum::SupplyConnectMode:
                            // do nothing here since it is already handled earlier
                            break;
                        case UTL_DeviceSetupTaskEnum::RemoveSupply:
                            hasRemoveSupply = true;
                            break;
                        default: 
                        {
                            std::ostringstream stm;
                            stm << LTXC::DPS1_VI::DRIVER_NAME << ": Invalid DeviceSetup task detected in '" << task.CxtInfo << "'.\n";

                            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                            stm.str().c_str(),
                                            task.Pins,
                                            NO_SITES, static_cast<EnumS<UTL_DeviceSetupTaskEnum>>(task.TaskEnum), __FILE__, __LINE__);
                            validateStatus = false;
                            return false;
                        }
                    }

                    if ((task.TaskEnum != UTL_DeviceSetupTaskEnum::SupplyConnectMode) && 
                        (task.TaskEnum != UTL_DeviceSetupTaskEnum::RemoveSupply)) {
                        const bool isPass(cacher->validate(iPins, task));
                        errCnt += !isPass;
                        validateStatus &= isPass;
                        cacher->addTaskProperty(taskIndex, -1, task.RtvFlag);
                        valueCaches[task.TaskEnum] = cacher;
                    }
                }
            }
        }

        // To improve test time, make sure the resolved connect mode cache is available when calling
        // getConnectModePerSerializerLoop() or resolved level caches are available when calling getDataPerSerializerLoop()
        if (setVoltageCachePtr) {
            if (!maxExpectedVoltageResolveValueCachePtr) {
                maxExpectedVoltageResolveValueCachePtr = new double[maxResources];
                for (int i(0); i < maxResources; ++i)
                    maxExpectedVoltageResolveValueCachePtr[i] = MAXDOUBLE;
            }
            if (!maxAllowedCurrentResolveValueCachePtr) {
                maxAllowedCurrentResolveValueCachePtr = new double[maxResources];
                for (int i(0); i < maxResources; ++i)
                    maxAllowedCurrentResolveValueCachePtr[i] = MAXDOUBLE;
            }
            if (!minAllowedCurrentResolveValueCachePtr) {
                minAllowedCurrentResolveValueCachePtr = new double[maxResources];
                for (int i(0); i < maxResources; ++i)
                    minAllowedCurrentResolveValueCachePtr[i] = MAXDOUBLE;
            }
        }
        return errCnt == 0;
    }
    case UTL_DeviceSetupTaskAction::EXECUTE:
    case UTL_DeviceSetupTaskAction::CLEAR:
    case UTL_DeviceSetupTaskAction::DUMP:
        return true;
    default:
        std::ostringstream stm;
        stm << LTXC::DPS1_VI::DRIVER_NAME << ": Invalid DeviceSetup task action detected.\n"
            << "Supported Action are: Prep, Exec, Clear and Dump.";
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                        stm.str().c_str(),
                        NO_SITES, static_cast<EnumS<UTL_DeviceSetupTaskAction>>(dss.Action), __FILE__, __LINE__);
        validateStatus = false;
        return false;
    }
}

bool Dps1xDeviceSetupCache::validateRtv(const UTL_DeviceSetupStruct& dss)
{
    int errCnt(0);
    for (const auto& cache : valueCaches) {
        for (int rtvTaskIndex : cache.second->getRtvTaskIndexList()) {
            // Need to stuff the PropertyManager in context before using it.
            UTL_PROPERTY_MANAGER::StuffContext stuffer(propMgr, dss.Tasks[rtvTaskIndex].Pins);
            const bool isPass(cache.second->validateRtv(dss.Tasks[rtvTaskIndex]));
            errCnt += !isPass;
            validateStatus &= isPass;
        }
    }
    if (supplyConnectModePtr) {
        for (int rtvTaskIndex : supplyConnectModePtr->getRtvTaskIndexList()) {
            // Need to stuff the PropertyManager in context before using it.
            UTL_PROPERTY_MANAGER::StuffContext stuffer(propMgr, dss.Tasks[rtvTaskIndex].Pins);
            const bool isPass(supplyConnectModePtr->validateRtv(dss.Tasks[rtvTaskIndex]));
            errCnt += !isPass;
            validateStatus &= isPass;
        }
    }
    return errCnt == 0;
}

bool Dps1xDeviceSetupCache::prepUpdate(const UTL_DeviceSetupStruct& dss)
{
    bool isPass(true);
    const bool isGlobalTranCountChange(getGlobalTransactionCount() != dss.GlobalTransactionCount);
    // Check global transaction count and process only Tasks with updated transaction count
    if (isGlobalTranCountChange || !validateStatus) {
        // initialize task change bits
        taskChangeBits = initBit;

        if (isGlobalTranCountChange) {
            if (supplyConnectModePtr) {
                for (int taskIndex : supplyConnectModePtr->getTaskIndexList()) {
                    const UTL_DeviceSetupTask& task(dss.Tasks[taskIndex]);
                    if ((task.TaskEnum == UTL_DeviceSetupTaskEnum::SupplyConnectMode) && (task.TransactionCount != supplyConnectModePtr->getTransactionCount(taskIndex))) {
                        utl_IPinML iPins(UTL_GetInternalPinML(task.Pins));

                        iPins.SetFilter(GetDps1xHWAttrFilter());
                        supplyConnectModePtr->setTransactionCount(taskIndex, task.TransactionCount);
                        supplyConnectModePtr->updateCache(iPins, task);
                        updateTaskChangeBits(task.TaskEnum);
                    }
                }
            }

            // update caches for levels
            for (auto& cache : valueCaches) {
                Dps1xLevelsCache *cacher(cache.second); // for debugging
                for (int taskIndex : cache.second->getTaskIndexList()) {
                    const UTL_DeviceSetupTask& task(dss.Tasks[taskIndex]);
                    if (task.TransactionCount != cache.second->getTransactionCount(taskIndex)) {
                        utl_IPinML iPins(UTL_GetInternalPinML(task.Pins));
                        iPins.SetFilter(GetDps1xHWAttrFilter());
                        cache.second->setTransactionCount(taskIndex, task.TransactionCount);
                        cache.second->updateCache(iPins, task);
                        updateTaskChangeBits(task.TaskEnum);
                    }
                }
            }
        }

        const bool isTaskChange(taskChangeBits != initBit);
        if (isTaskChange || !validateStatus) { // at least one task changes or fail validation previously
            int setVoltageIdx(0);
            int changeVoltageIdx(0);
            int setCurrentIdx(0);
            int changeCurrentIdx(0);
            // after all task caches are updated, need to update the data M1D during prop to be used in execute to minimize the test time overhead
            for (auto& cache : valueCaches) {
                for (int taskIndex : cache.second->getTaskIndexList()) {
                    const UTL_DeviceSetupTask& task(dss.Tasks[taskIndex]);
                    utl_IPinML iPins(UTL_GetInternalPinML(task.Pins));
                    iPins.SetFilter(GetDps1xHWAttrFilter());

                    if (task.TaskEnum == UTL_DeviceSetupTaskEnum::SetVoltage) {
                        if (updateDataM1D(task.Pins, iPins, "SetVoltage", setVoltageIdx, setVoltageBit, setVoltageInfoMap)) {
                            isPass &= validateDataM1D(task.Pins, iPins, setVoltageIdx, setVoltageInfoMap, setVoltageBit, VI_FORCE_V);
                        } else {
                            isPass = false;
                        }
                        ++setVoltageIdx;
                    }
                }
            }

            int maxAllowedCurrentIdx(0);
            int minAllowedCurrentIdx(0);
            for (auto& cache : valueCaches) {
                for (int taskIndex : cache.second->getTaskIndexList()) {
                    const UTL_DeviceSetupTask& task(dss.Tasks[taskIndex]);
                    utl_IPinML iPins(UTL_GetInternalPinML(task.Pins));
                    iPins.SetFilter(GetDps1xHWAttrFilter());

                    if (task.TaskEnum == UTL_DeviceSetupTaskEnum::MaxAllowedCurrent) {
                        if (updateAllowedDataM1D(task.Pins, iPins, "MaxAllowedCurrent", maxAllowedCurrentIdx, maxAllowedCurrentBit, maxAllowedCurrentInfoMap)) {
                            isPass &= validateAllowedDataM1D(task.Pins, iPins, maxAllowedCurrentIdx, maxAllowedCurrentInfoMap, maxAllowedCurrentBit, VI_FORCE_V);
                        } else {
                            isPass = false;
                        }
                        ++maxAllowedCurrentIdx;
                    } else if (task.TaskEnum == UTL_DeviceSetupTaskEnum::MinAllowedCurrent) {
                        if (updateAllowedDataM1D(task.Pins, iPins, "MinAllowedCurrent", minAllowedCurrentIdx, minAllowedCurrentBit, minAllowedCurrentInfoMap)) {
                            isPass &= validateAllowedDataM1D(task.Pins, iPins, minAllowedCurrentIdx, minAllowedCurrentInfoMap, minAllowedCurrentBit, VI_FORCE_V);
                        } else {
                            isPass = false;
                        }
                        ++minAllowedCurrentIdx;
                    }
                }
            }
        }

        // update global transaction count
        setGlobalTransactionCount(dss.GlobalTransactionCount);
    }

    validateStatus = isPass;
    return isPass;
}

bool Dps1xDeviceSetupCache::executeUpdate(const UTL_DeviceSetupStruct& dss)
{
    bool isPass(true);
    // initialize task change bits
    taskChangeBits = initBit;

    // update unison rtv cache for supplyConnectModePtr
    // TODO: just verify since DPS1x supports ConnectMode::Remote only
    if (supplyConnectModePtr) {
        for (int taskIndex : supplyConnectModePtr->getTaskIndexList()) {
            const UTL_DeviceSetupTask& task(dss.Tasks[taskIndex]);
            if (task.TaskEnum == UTL_DeviceSetupTaskEnum::SupplyConnectMode) {
                utl_IPinML iPins(UTL_GetInternalPinML(task.Pins));
                iPins.SetFilter(GetDps1xHWAttrFilter());
                if (task.RtvFlag) {
                    if (!supplyConnectModePtr->validateRtv(task))
                        return false;
                    updateTaskChangeBits(task.TaskEnum);
                }
                // TODO: no need since only ConnectMode::Remote is allowed?
                supplyConnectModePtr->updateGlobalCache(iPins, task);
#ifdef DEVICE_SETUP_DEBUG
                printSupplyConnectMode(iPins, "DPS1xDeviceSetupCache::executeUpdate: after calling updateGlobalCache");
#endif
            }
        }
    }

    // update rtv cache for levels
    for (auto& cache : valueCaches) {
        for (int taskIndex : cache.second->getTaskIndexList()) {
            const UTL_DeviceSetupTask& task(dss.Tasks[taskIndex]);
            utl_IPinML iPins(UTL_GetInternalPinML(task.Pins));
            iPins.SetFilter(GetDps1xHWAttrFilter());

            if (task.RtvFlag) {
                if (cache.second->updateRtvCache(iPins, task))
                    updateTaskChangeBits(task.TaskEnum);
            }
            cache.second->updateGlobalCache(iPins, task);
        }
    }

    const bool isTaskChange(taskChangeBits != initBit);
    if (isTaskChange || !validateStatus) { // at least one task changes or fail validation previously
        int setVoltageIdx(0);
        int changeVoltageIdx(0);
        int setCurrentIdx(0);
        int changeCurrentIdx(0);
        // update the FloatM1D in in execute if RTV cache updated
        for (auto& cache : valueCaches) {
            for (int taskIndex : cache.second->getTaskIndexList()) {
                const UTL_DeviceSetupTask& task(dss.Tasks[taskIndex]);
                utl_IPinML iPins(UTL_GetInternalPinML(task.Pins));
                iPins.SetFilter(GetDps1xHWAttrFilter());

                if (task.TaskEnum == UTL_DeviceSetupTaskEnum::SetVoltage) {
                    if (updateDataM1D(task.Pins, iPins, "SetVoltage", setVoltageIdx, setVoltageBit, setVoltageInfoMap)) {
                        isPass &= validateDataM1D(task.Pins, iPins, setVoltageIdx, setVoltageInfoMap, setVoltageBit, VI_FORCE_V);
                    } else {
                        isPass = false;
                    }
                    ++setVoltageIdx;
                }
            }
        }

        int maxAllowedCurrentIdx(0);
        int minAllowedCurrentIdx(0);
        for (auto& cache : valueCaches) {
            for (int taskIndex : cache.second->getTaskIndexList()) {
                const UTL_DeviceSetupTask& task(dss.Tasks[taskIndex]);
                utl_IPinML iPins(UTL_GetInternalPinML(task.Pins));
                iPins.SetFilter(GetDps1xHWAttrFilter());

                if (task.TaskEnum == UTL_DeviceSetupTaskEnum::MaxAllowedCurrent) {
                    if (updateAllowedDataM1D(task.Pins, iPins, "MaxAllowedCurrent", maxAllowedCurrentIdx, maxAllowedCurrentBit, maxAllowedCurrentInfoMap)) {
                        isPass &= validateAllowedDataM1D(task.Pins, iPins, maxAllowedCurrentIdx, maxAllowedCurrentInfoMap, maxAllowedCurrentBit, VI_FORCE_V);
                    } else {
                        isPass = false;
                    }
                    ++maxAllowedCurrentIdx;
                } else if (task.TaskEnum == UTL_DeviceSetupTaskEnum::MinAllowedCurrent) {
                    if (updateAllowedDataM1D(task.Pins, iPins, "MinAllowedCurrent", minAllowedCurrentIdx, minAllowedCurrentBit, minAllowedCurrentInfoMap)) {
                        isPass &= validateAllowedDataM1D(task.Pins, iPins, minAllowedCurrentIdx, minAllowedCurrentInfoMap, minAllowedCurrentBit, VI_FORCE_V);
                    } else {
                        isPass = false;
                    }
                    ++minAllowedCurrentIdx;
                }
            }
        }
    }
    validateStatus = isPass;
    return isPass;
}

void Dps1xDeviceSetupCache::dump(int lvl) const
{
    std::cout << Indent(lvl) << "Start of Dps1xDeviceSetupCache::dump(this=" << this << ", lvl=" << lvl << ")" << std::endl;
    std::cout << Indent(lvl) << "    cacheUniqueID: " << cacheUniqueID << std::hex << " (0x" << cacheUniqueID << ")" << std::dec << std::endl;
    std::cout << Indent(lvl) << "    cacheGlobalTransactionCount: " << cacheGlobalTransactionCount << std::endl;
    std::cout << Indent(lvl) << "    valueCaches: size()=" << valueCaches.size() << "\n";
    int cacheIndex(0);
    for (auto& cache : valueCaches)
    {
        int lvlForCache = lvl + 1;
        const char* taskName(typeid(cache.first).name());
        std::cout << Indent(lvlForCache) << "[" << cacheIndex << "] Task: " << (int)(cache.first) << " (this=" << cache.second << ", lvl=" << lvlForCache << ")\n";
        cache.second->dump(lvlForCache + 1);
        std::cout << Indent(lvlForCache) << "End of " << taskName << "::dump()\n";
        ++cacheIndex;
    }
    if (supplyConnectModePtr) {
        const int lvlForCache(lvl + 1);
        supplyConnectModePtr->dump(lvlForCache + 1);
    }
    std::cout << Indent(lvl) << "End   of Dps1xDeviceSetupCache::dump()" << std::endl;
}

const ExecTaskInfoMap & Dps1xDeviceSetupCache::getExecTaskInfoMap(const UTL_DeviceSetupStruct& dss, const UTL_DeviceSetupTaskEnum & taskEnum) const
{
    return setVoltageInfoMap;
}

const AllowedTaskInfoMap & Dps1xDeviceSetupCache::getAllowedTaskInfoMap(const UTL_DeviceSetupStruct& dss, const UTL_DeviceSetupTaskEnum & taskEnum) const
{
    //DPS16 does not handle clampImin so only MaxAllowedCurrent would be in the map
    //if (taskEnum == UTL_DeviceSetupTaskEnum::MaxAllowedCurrent)
    return maxAllowedCurrentInfoMap;
}

bool Dps1xDeviceSetupCache::isTaskExist(const UTL_DeviceSetupStruct& dss, const UTL_DeviceSetupTaskEnum & taskEnum)
{
    // DPS1 does not handle clampImin so no need MinAllowedCurrent here
    // DPS1 only support REMOTE mode, so no need SupplyConnectMode here
    // MaxExpectedVoltage would be handled in SetVoltage/ChangeVoltage, so no need here

    if (dss.UniqueID == cacheUniqueID) {
        if (taskEnum == UTL_DeviceSetupTaskEnum::SetVoltage) {
            return (setVoltageCachePtr != nullptr);
        }
        else if (taskEnum == UTL_DeviceSetupTaskEnum::MaxAllowedCurrent) {
            return (maxAllowedCurrentCachePtr != nullptr);
        } else if (taskEnum == UTL_DeviceSetupTaskEnum::RemoveSupply) {
            return hasRemoveSupply;
        }
    }
    return false;
}

void Dps1xDeviceSetupCache::getDataPerSerializerLoop(
    const UTL_DeviceSetupStruct& dss,
    const utl_IPinML & iPins,
    const UTL_DeviceSetupTaskEnum & execTaskEnum,
    FloatM1D & execLevelM1D,
    FloatM1D & maxExpectedLevelM1D,
    FloatM1D & maxAllowedLevelM1D,
    FloatM1D & minAllowedLevelM1D,
    bool needRangeFromUnisonCache) const
{
    if (dss.UniqueID == cacheUniqueID) {
        const bool isSetVoltage(execTaskEnum == UTL_DeviceSetupTaskEnum::SetVoltage);
        // ExecTask
        const double* execLevelResolveValueCachePtr(setVoltageResolveValueCachePtr);
        // MaxExpectedVoltage
        const double * maxExpectedLevelResolveValueCachePtr(maxExpectedVoltageResolveValueCachePtr);
        // MaxAllowedCurrent
        const double * maxAllowedLevelResolveValueCachePtr(maxAllowedCurrentResolveValueCachePtr);
        // MinAllowedCurrent
        const double * minAllowedLevelResolveValueCachePtr(minAllowedCurrentResolveValueCachePtr);

        utl_IPinMLIter pinItr;
        // exec level
        double firstLevel(MAXDOUBLE);
        bool   isLevelScalar(true);
        utl_IRWFloatM1DIter levelItr(execLevelM1D, pinItr);
        // max expected level
        double firstMaxExpected(MAXDOUBLE);
        bool isMaxExectedScalar(true);
        utl_IRWFloatM1DIter maxExpectedItr(maxExpectedLevelM1D, pinItr);
        // max allowed level
        double firstMaxAllowed(MAXDOUBLE);
        bool isMaxAllowedScalar(true);
        utl_IRWFloatM1DIter maxAllowedItr(maxAllowedLevelM1D, pinItr);
        // min allowed level
        double firstMinAllowed(MAXDOUBLE);
        bool isMinAllowedScalar(true);
        utl_IRWFloatM1DIter minAllowedItr(minAllowedLevelM1D, pinItr);

        for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
            const int inst((*pinItr).GetInstance());
            // level
            *levelItr = execLevelResolveValueCachePtr[inst];
            if (firstLevel == MAXDOUBLE)
                firstLevel = *levelItr;
            else if (firstLevel != *levelItr)
                isLevelScalar = false;

            *maxExpectedItr = maxExpectedLevelResolveValueCachePtr[inst];
            if (*maxExpectedItr == MAXDOUBLE or needRangeFromUnisonCache)
            {
                *maxExpectedItr = prVForceRange->GetCache(inst);
            }
            if (firstMaxExpected == MAXDOUBLE) firstMaxExpected = *maxExpectedItr;
            else if (firstMaxExpected != *maxExpectedItr) isMaxExectedScalar = false;

            // max allowed level
            *maxAllowedItr = maxAllowedLevelResolveValueCachePtr[inst];
            if (firstMaxAllowed == MAXDOUBLE)
                firstMaxAllowed = *maxAllowedItr;
            else if (firstMaxAllowed != *maxAllowedItr)
                isMaxAllowedScalar = false;

            // min allowed level
            *minAllowedItr = minAllowedLevelResolveValueCachePtr[inst];
            if (firstMinAllowed == MAXDOUBLE)
                firstMinAllowed = *minAllowedItr;
            else if (firstMinAllowed != *minAllowedItr)
                isMinAllowedScalar = false;

#ifdef DEVICE_SETUP_DEBUG
            std::cout << "Dps1xDeviceSetupCache::getDataPerSerializerLoop: inst=" << inst
                << ", force=" << (*levelItr)
                << ", range=" << (*maxExpectedItr)
                << ", maxClamp=" << (*maxAllowedItr)
                << ", minClamp=" << (*minAllowedItr)
                << std::endl;
#endif
        }

        if (isLevelScalar)
            execLevelM1D = firstLevel;
        if (isMaxExectedScalar)
            maxExpectedLevelM1D = firstMaxExpected;
        if (isMaxAllowedScalar)
            maxAllowedLevelM1D = firstMaxAllowed;
        if (isMinAllowedScalar)
            minAllowedLevelM1D = firstMinAllowed;
    }
}

#ifdef UNUSED_CODE
void Dps1xDeviceSetupCache::getDataPerSerializerLoop(
    const UTL_DeviceSetupStruct& dss,
    const utl_IPinML & iPins,
    const UTL_DeviceSetupTaskEnum & execTaskEnum,
    FloatM1D & execLevelM1D,
    FloatM1D & maxExpectedLevelM1D,
    bool needRangeFromUnisonCache) const
{
    if (dss.UniqueID == cacheUniqueID) {
        const bool isSetVoltage(execTaskEnum == UTL_DeviceSetupTaskEnum::SetVoltage);
        // ExecTask
        const double* execLevelResolveValueCachePtr(setVoltageResolveValueCachePtr);
        // MaxExpectedVoltage/Current
        const double * maxExpectedLevelResolveValueCachePtr(maxExpectedVoltageResolveValueCachePtr);

        utl_IPinMLIter pinItr;
        // exec level
        double firstLevel(MAXDOUBLE);
        bool   isLevelScalar(true);
        utl_IRWFloatM1DIter levelItr(execLevelM1D, pinItr);
        // max expected level
        double firstMaxExpected(MAXDOUBLE);
        bool isMaxExectedScalar(true);
        utl_IRWFloatM1DIter maxExpectedItr(maxExpectedLevelM1D, pinItr);

        for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
            const int inst((*pinItr).GetInstance());
            // level
            *levelItr = execLevelResolveValueCachePtr[inst];
            if (firstLevel == MAXDOUBLE)
                firstLevel = *levelItr;
            else if (firstLevel != *levelItr)
                isLevelScalar = false;

            *maxExpectedItr = maxExpectedLevelResolveValueCachePtr[inst];
            if (*maxExpectedItr == MAXDOUBLE or needRangeFromUnisonCache)
            {
                *maxExpectedItr = prVForceRange->GetCache(inst);
            }
            if (firstMaxExpected == MAXDOUBLE) firstMaxExpected = *maxExpectedItr;
            else if (firstMaxExpected != *maxExpectedItr) isMaxExectedScalar = false;

#ifdef DEVICE_SETUP_DEBUG
            std::cout << "Dps1xDeviceSetupCache::getDataPerSerializerLoop: inst=" << inst
                << ", force=" << (*levelItr)
                << ", range=" << (*maxExpectedItr)
                << std::endl;
#endif
        }

        if (isLevelScalar)
            execLevelM1D = firstLevel;
        if (isMaxExectedScalar)
            maxExpectedLevelM1D = firstMaxExpected;
    }
}
#endif

#ifdef DEVICE_SETUP_DEBUG
void Dps1xDeviceSetupCache::printSupplyConnectMode(const utl_IPinML& iPins, const std::string & desc)
{
    std::cout << "Desc: " << desc << std::endl;
    for (utl_IPinMLIter pinItr(iPins.Begin()); !pinItr.End(); ++pinItr) {
        const int inst((*pinItr).GetInstance());
        const VI_CONNECT_MODE& connectMode(static_cast<VI_CONNECT_MODE>(supplyConnectModeCacheGlobalPtr[inst]));
        const LTXC::Core::ResourceItem &rsrcItem(pinItr->GetTesterBusResourceItem());
        std::cout << "chan=" << rsrcItem.getInstrRelativeId()
            << " mode=" << (connectMode == VI_MODE_LOCAL ? "Local" : "Remote")
            << std::endl;
    }
}
#endif

void Dps1xDeviceSetupCache::setProperties(int *SupplyConnectModeCacheGlobalPtr, int MaxResources)
{
    supplyConnectModeCacheGlobalPtr = SupplyConnectModeCacheGlobalPtr;
    maxResources = MaxResources;
}

void Dps1xDeviceSetupCache::initDataM1D(const utl_IPinML& iPins, int execTaskIdx, ExecTaskInfoMap & execTaskInfoMap)
{
    ExecTaskInfoMap::iterator execTaskInfoItr(execTaskInfoMap.find(execTaskIdx));
    if (execTaskInfoItr == execTaskInfoMap.end()) {
        std::pair<ExecTaskInfoMap::iterator, bool> pr;
        pr = execTaskInfoMap.insert(ExecTaskInfoMap::value_type(execTaskIdx, ExecTaskInfo()));
        execTaskInfoItr = pr.first;
    }
    ExecTaskInfo& execTaskInfo(execTaskInfoItr->second);

    const int numPins(iPins.GetNumPins());
    if (numPins > 0) {
        execTaskInfo.levelM1D.Resize(numPins);
        execTaskInfo.levelM1D = MAXDOUBLE;
        execTaskInfo.maxExpectedM1D.Resize(numPins);
        execTaskInfo.maxExpectedM1D = MAXDOUBLE;
        execTaskInfo.maxAllowedM1D.Resize(numPins);
        execTaskInfo.maxAllowedM1D = MAXDOUBLE;
        execTaskInfo.minAllowedM1D.Resize(numPins);
        execTaskInfo.minAllowedM1D = MAXDOUBLE;
        execTaskInfo.connectModeM1D.Resize(numPins);
        execTaskInfo.connectModeM1D = VI_MODE_REMOTE_HIZ;
        execTaskInfo.allowedRsrc.clear();
        execTaskInfo.maxExpectedRsrc.clear();
    }
}

void Dps1xDeviceSetupCache::initAllowedDataM1D(const utl_IPinML& iPins, int allowedTaskIdx, AllowedTaskInfoMap & allowedTaskInfoMap)
{
    AllowedTaskInfoMap::iterator allowedTaskInfoItr(allowedTaskInfoMap.find(allowedTaskIdx));
    if (allowedTaskInfoItr == allowedTaskInfoMap.end()) {
        std::pair<AllowedTaskInfoMap::iterator, bool> pr;
        pr = allowedTaskInfoMap.insert(AllowedTaskInfoMap::value_type(allowedTaskIdx, AllowedTaskInfo()));
        allowedTaskInfoItr = pr.first;
    }
    AllowedTaskInfo& allowedTaskInfo(allowedTaskInfoItr->second);

    const int numPins(iPins.GetNumPins());
    if (numPins > 0) {
        allowedTaskInfo.rsrc.clear();
        allowedTaskInfo.maxAllowedM1D.Resize(numPins);
        allowedTaskInfo.maxAllowedM1D = MAXDOUBLE;
        allowedTaskInfo.minAllowedM1D.Resize(numPins);
        allowedTaskInfo.minAllowedM1D = MAXDOUBLE;
    }
}

void Dps1xDeviceSetupCache::updateTaskChangeBits(const UTL_DeviceSetupTaskEnum & taskEnum)
{
    switch (taskEnum) {
    case UTL_DeviceSetupTaskEnum::SetVoltage:
        taskChangeBits |= setVoltageBit;
        break;
    case UTL_DeviceSetupTaskEnum::MaxExpectedVoltage:
        taskChangeBits |= maxExpectedVoltageBit;
        break;
    case UTL_DeviceSetupTaskEnum::MaxAllowedCurrent:
        taskChangeBits |= maxAllowedCurrentBit;
        break;
    case UTL_DeviceSetupTaskEnum::MinAllowedCurrent:
        taskChangeBits |= minAllowedCurrentBit;
        break;
    case UTL_DeviceSetupTaskEnum::SupplyConnectMode:
        taskChangeBits |= supplyConnectModeBit;
        break;
    default:
        break;
    }
}

bool Dps1xDeviceSetupCache::updateDataM1D(const PinML& pins, // pass in for report error message
                                       const utl_IPinML& iPins, // filtered iPins with the DPS1x hardware type
                                       const std::string & execTaskName, // pass in for report error message
                                       const int execTaskIdx,
                                       const TaskChangeBits execTaskChangeBit,
                                       ExecTaskInfoMap & execTaskInfoMap)
{
#ifdef DEVICE_SETUP_DEBUG
    std::cout << "Dps1xDeviceSetupCache::updateDataM1D: begin" << std::endl;
#endif
    const int helperTaskChangeBits(maxExpectedVoltageBit | maxAllowedCurrentBit | minAllowedCurrentBit);
    if (iPins.GetNumPins() > 0 && (taskChangeBits & (execTaskChangeBit | helperTaskChangeBits | supplyConnectModeBit))) {
        ExecTaskInfoMap::iterator execTaskInfoItr(execTaskInfoMap.find(execTaskIdx));
        ExecTaskInfo& execTaskInfo(execTaskInfoItr->second);

        // ExecTask
        const bool isExecChangeTask(execTaskChangeBit == changeVoltageBit);
        const Dps1xLevelsCache *execLevelCachePtr(setVoltageCachePtr);
        const double *execLevelValueCachePtr(setVoltageValueCachePtr);
        double *execLevelResolveValueCachePtr(setVoltageResolveValueCachePtr);

        // MaxExpectedVoltage
        Dps1xLevelsCache* maxExpectedLevelCachePtr(maxExpectedVoltageCachePtr);
        double * maxExpectedValueCachePtr       (maxExpectedVoltageValueCachePtr);
        double * maxExpectedResolveValueCachePtr(maxExpectedVoltageResolveValueCachePtr);
        // MaxAllowedCurrent
        Dps1xLevelsCache* maxAllowedLevelCachePtr(maxAllowedCurrentCachePtr);
        double * maxAllowedValueCachePtr       (maxAllowedCurrentValueCachePtr);
        double * maxAllowedResolveValueCachePtr(maxAllowedCurrentResolveValueCachePtr);
        // MinAllowedCurrent
        Dps1xLevelsCache* minAllowedLevelCachePtr(minAllowedCurrentCachePtr);
        double * minAllowedValueCachePtr       (minAllowedCurrentValueCachePtr);
        double * minAllowedResolveValueCachePtr(minAllowedCurrentResolveValueCachePtr);

        // avoid call getRtvResource() in the loop
        const Core::Resource& supplyConnectModeRtvRsrc(supplyConnectModePtr ? supplyConnectModePtr->getRtvResource() : Core::Resource());
        const Core::Resource& execLevelRtvCacheRsrc(execLevelCachePtr ? execLevelCachePtr->getRtvResource() : Core::Resource());
        const Core::Resource& maxExpectedLevelRtvCacheRsrc(maxExpectedLevelCachePtr ? maxExpectedLevelCachePtr->getRtvResource() : Core::Resource());
        const Core::Resource& maxAllowedLevelRtvCacheRsrc(maxAllowedLevelCachePtr ? maxAllowedLevelCachePtr->getRtvResource() : Core::Resource());
        const Core::Resource& minAllowedLevelRtvCacheRsrc(minAllowedLevelCachePtr ? minAllowedLevelCachePtr->getRtvResource() : Core::Resource());

        utl_IPinMLIter pinItr;
        // supply connect mode
        VI_CONNECT_MODE firstConnectMode(VI_MODE_REMOTE); // fixed to VI_MODE_REMOTE for DPS1x
        bool isConnectModeScalar(true);
        // level (voltage or current
        double firstLevel(MAXDOUBLE);
        bool   isLevelScalar(true);
        utl_IRWFloatM1DIter levelItr(execTaskInfo.levelM1D, pinItr);
        // max expected level
        double firstMaxExpected(MAXDOUBLE);
        bool isMaxExectedScalar(true);
        utl_IRWFloatM1DIter maxExpectedItr(execTaskInfo.maxExpectedM1D, pinItr);
        // max allowed level
        double firstMaxAllowed(MAXDOUBLE);
        bool isMaxAllowedScalar(true);
        utl_IRWFloatM1DIter maxAllowedItr(execTaskInfo.maxAllowedM1D, pinItr);
        // min allowed level
        double firstMinAllowed(MAXDOUBLE);
        bool isMinAllowedScalar(true);
        utl_IRWFloatM1DIter minAllowedItr(execTaskInfo.minAllowedM1D, pinItr);

        bool isAnyInvalidAllowedValue(false);
        bool isAnyInvalidMaxExpectedValue(false);

        execTaskInfo.maxExpectedRsrc = iPins.GetFilteredTesterBusResource();

        for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
            const int inst((*pinItr).GetInstance());
            const LTXC::Core::ResourceItem &rsrcItem(pinItr->GetTesterBusResourceItem());
            double & level(*levelItr);
            double & maxExpected(*maxExpectedItr);
            double & maxAllowed(*maxAllowedItr);
            double & minAllowed(*minAllowedItr);

            // level
            // The level value is always provided with the level task per given pin
            if (execLevelCachePtr) {
                level = execLevelValueCachePtr[inst];
            }
            execLevelResolveValueCachePtr[inst] = level; // update resolved cache to be used for getDataPerSerializerLoop()
            if (firstLevel == MAXDOUBLE)
                firstLevel = level;
            else if (firstLevel != level)
                isLevelScalar = false;

            // max expected level
            if (maxExpectedLevelCachePtr && (taskChangeBits & (maxExpectedVoltageBit | maxExpectedCurrentBit))) {
                maxExpected = maxExpectedValueCachePtr[inst];
            }

            if (*maxExpectedItr == MAXDOUBLE) *maxExpectedItr = PinTypeConstraintsCache::getInstance()->getMaxVoltage(*pinItr);
            maxExpectedResolveValueCachePtr[inst] = *maxExpectedItr;
            if (*maxExpectedItr == MAXDOUBLE)
            {
                isAnyInvalidMaxExpectedValue = true;
            }

            // get max allowed level
            if (maxAllowedLevelCachePtr) {
                *maxAllowedItr = maxAllowedValueCachePtr[inst];
            }
            // get min allowed level
            if (minAllowedLevelCachePtr) {
                *minAllowedItr = minAllowedValueCachePtr[inst];
            }

            if (maxAllowed == MAXDOUBLE and minAllowed != MAXDOUBLE) maxAllowed = minAllowed;
            if (maxAllowed != MAXDOUBLE and minAllowed == MAXDOUBLE) minAllowed = maxAllowed;

            if (execTaskChangeBit == setVoltageBit)
            {
                if (maxAllowed == MAXDOUBLE) maxAllowed = PinTypeConstraintsCache::getInstance()->getMaxCurrent(*pinItr);
                if (minAllowed == MAXDOUBLE) minAllowed = PinTypeConstraintsCache::getInstance()->getMinCurrent(*pinItr);

                if (maxAllowed == MAXDOUBLE and minAllowed != MAXDOUBLE) maxAllowed = minAllowed;
                if (maxAllowed != MAXDOUBLE and minAllowed == MAXDOUBLE) minAllowed = maxAllowed;

                if (maxAllowed == MAXDOUBLE) isAnyInvalidAllowedValue = true;
                if (minAllowed == MAXDOUBLE) isAnyInvalidAllowedValue = true;

                if (maxAllowed != MAXDOUBLE) maxAllowed = +fabs(maxAllowed);
                if (minAllowed != MAXDOUBLE) minAllowed = -fabs(minAllowed);
            }

            maxAllowedResolveValueCachePtr[inst] = maxAllowed;    // update resolved cache to be used for getDataPerSerializerLoop()
            minAllowedResolveValueCachePtr[inst] = minAllowed;    // update resolved cache to be used for getDataPerSerializerLoop()

            if (maxAllowed != MAXDOUBLE || minAllowed != MAXDOUBLE)  execTaskInfo.allowedRsrc += rsrcItem;


#ifdef DEVICE_SETUP_DEBUG
            std::cout << "Dps1xDeviceSetupCache::updateDataM1D: inst=" << inst
                << ", execTaskIdx=" << execTaskIdx
                << ", level=" << (*levelItr)
                << ", maxExpected=" << (*maxExpectedItr)
                << ", maxAllowed=" << (*maxAllowedItr)
                << ", minAllowed=" << (*minAllowedItr)
                << std::endl;
#endif
        }


        execTaskInfo.isAnyUnresolvedAllowedValue = isAnyInvalidAllowedValue;
        execTaskInfo.isAnyUnresolvedMaxExpectedValue = isAnyInvalidMaxExpectedValue;

        if (isConnectModeScalar)
            execTaskInfo.connectModeM1D = firstConnectMode;
        if (isLevelScalar)
            execTaskInfo.levelM1D = firstLevel;
    }
#ifdef DEVICE_SETUP_DEBUG
    std::cout << "Dps1xDeviceSetupCache::updateDataM1D: end" << std::endl;
#endif

    return true;
}

bool Dps1xDeviceSetupCache::updateAllowedDataM1D(
    const PinML& pins, // pass in for report error message
    const utl_IPinML& iPins, // filtered iPins with the Dps1x hardware type
    const std::string & allowedTaskName, // pass in for report error message
    const int allowedTaskIdx,
    const TaskChangeBits allowedTaskChangeBit,
    AllowedTaskInfoMap & allowedTaskInfoMap)
{
#ifdef DEVICE_SETUP_DEBUG
    std::cout << "Dps1xDeviceSetupCache::updateAllowedDataM1D: begin" << std::endl;
#endif
    const int helperTaskChangeBits(setVoltageBit | changeVoltageBit | maxAllowedCurrentBit | minAllowedCurrentBit);
    if (taskChangeBits & helperTaskChangeBits) {
        AllowedTaskInfoMap::iterator allowedTaskInfoItr(allowedTaskInfoMap.find(allowedTaskIdx));

        AllowedTaskInfo& allowedTaskInfo(allowedTaskInfoItr->second);

        const double* applyLevelResolveValueCachePtr(setVoltageResolveValueCachePtr);
        // MaxAllowedCurrent/Voltage
        const Dps1xLevelsCache* maxAllowedLevelCachePtr(maxAllowedCurrentCachePtr);
        const double * maxAllowedLevelValueCachePtr  (maxAllowedCurrentValueCachePtr);
        double * maxAllowedLevelResolveValueCachePtr (maxAllowedCurrentResolveValueCachePtr);
        // MinAllowedCurrent/Voltage
        const Dps1xLevelsCache* minAllowedLevelCachePtr(minAllowedCurrentCachePtr);
        const double * minAllowedLevelValueCachePtr  (minAllowedCurrentValueCachePtr);
        double * minAllowedLevelResolveValueCachePtr (minAllowedCurrentResolveValueCachePtr);
        // avoid call getRtvResource() in the loop
        const Core::Resource& maxAllowedLevelRtvCacheRsrc(maxAllowedLevelCachePtr ? maxAllowedLevelCachePtr->getRtvResource() : Core::Resource());
        const Core::Resource& minAllowedLevelRtvCacheRsrc(minAllowedLevelCachePtr ? minAllowedLevelCachePtr->getRtvResource() : Core::Resource());

        allowedTaskInfo.rsrc = iPins.GetFilteredTesterBusResource();
        utl_IPinMLIter pinItr;

        // max allowed level
        double firstMaxAllowed(MAXDOUBLE);
        bool isMaxAllowedScalar(true);
        utl_IRWFloatM1DIter maxAllowedItr(allowedTaskInfo.maxAllowedM1D, pinItr);

        // min allowed level
        double firstMinAllowed(MAXDOUBLE);
        bool isMinAllowedScalar(true);
        utl_IRWFloatM1DIter minAllowedItr(allowedTaskInfo.minAllowedM1D, pinItr);

        for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
            const int inst((*pinItr).GetInstance());
            const LTXC::Core::ResourceItem &rsrcItem(pinItr->GetTesterBusResourceItem());
            double applyLevel(applyLevelResolveValueCachePtr ? applyLevelResolveValueCachePtr[inst] : MAXDOUBLE);
            double maxAllowed(maxAllowedLevelResolveValueCachePtr ? maxAllowedLevelResolveValueCachePtr[inst] : MAXDOUBLE);
            double minAllowed(minAllowedLevelResolveValueCachePtr ? minAllowedLevelResolveValueCachePtr[inst] : MAXDOUBLE);

            if (maxAllowed == MAXDOUBLE && maxAllowedLevelCachePtr) {
                maxAllowed = maxAllowedLevelValueCachePtr[inst];
            }
            if (minAllowed == MAXDOUBLE && minAllowedLevelCachePtr) {
                minAllowed = minAllowedLevelValueCachePtr[inst];
            }

            if (allowedTaskChangeBit == maxAllowedCurrentBit) { // max allowed current

                if (applyLevel != MAXDOUBLE)
                    allowedTaskInfo.rsrc -= rsrcItem;
            } else { // min allowed current

                if (applyLevel != MAXDOUBLE || maxAllowed != MAXDOUBLE)
                    allowedTaskInfo.rsrc -= rsrcItem;
            }

            // resolve max allowed level
            if (maxAllowed == MAXDOUBLE && minAllowed != MAXDOUBLE)
                maxAllowed = 8.0; // default clampImax for DPS1x
            if (maxAllowed == MAXDOUBLE) {
                std::ostringstream stm;
                stm << LTXC::DPS1_VI::DRIVER_NAME << ": The Max/MinAllowedCurrent must be provided with the allowed task (" << allowedTaskName << ")."<< "\n";
                UTL_ReportError(UTL_ERR_INSUFFICIENT_DATA,
                    stm.str().c_str(),
                    *pinItr,
                    UTL_VOID, __FILE__, __LINE__);
                return false;
            }

            // resolve min allowed level
            if (minAllowed == MAXDOUBLE && maxAllowed != MAXDOUBLE)
                minAllowed = 0.0;
            if (minAllowed == MAXDOUBLE) {
                std::ostringstream stm;
                stm << LTXC::DPS1_VI::DRIVER_NAME << ": The Max/MinAllowedCurrent must be provided with the allowed task (" << allowedTaskName << ")."<< "\n";
                UTL_ReportError(UTL_ERR_INSUFFICIENT_DATA,
                    stm.str().c_str(),
                    *pinItr,
                    UTL_VOID, __FILE__, __LINE__);
                return false;
            }

            // max allowed level
            *maxAllowedItr = maxAllowed;
            if (firstMaxAllowed == MAXDOUBLE)
                firstMaxAllowed = maxAllowed;
            else if (firstMaxAllowed != maxAllowed)
                isMaxAllowedScalar = false;

            // min allowed level
            *minAllowedItr = minAllowed;
            if (firstMinAllowed == MAXDOUBLE)
                firstMinAllowed = minAllowed;
            else if (firstMinAllowed != minAllowed)
                isMinAllowedScalar = false;

#ifdef DEVICE_SETUP_DEBUG
            std::cout << "Dps1xDeviceSetupCache::updateAllowedDataM1D: inst=" << inst
                << ", allowedTaskIdx=" << allowedTaskIdx
                << ", applyLevel=" << applyLevel
                << ", changeLevel=" << changeLevel
                << ", maxAllowed=" << maxAllowed
                << ", minAllowed=" << minAllowed
                << std::endl;
#endif
        }

        if (isMaxAllowedScalar)
            allowedTaskInfo.maxAllowedM1D = firstMaxAllowed;
        if (isMinAllowedScalar)
            allowedTaskInfo.minAllowedM1D = firstMinAllowed;
    }

#ifdef DEVICE_SETUP_DEBUG
    std::cout << "Dps1xDeviceSetupCache::updateAllowedDataM1D: end" << std::endl;
#endif

    return true;
}

const bool Dps1xDeviceSetupCache::validateDataM1D(
        const PinML &pins,  // pass in for report error message and stuff context
        const utl_IPinML &iPins,  // filtered iPins with the DPS1x hardware type
        int execTaskIdx,
        ExecTaskInfoMap &execTaskInfoMap,
        TaskChangeBits execTaskChangeBit,
        VI_FORCE_TYPE forceType) const
{
    bool isPass(true);
    const int helperTaskChangeBits(maxExpectedVoltageBit | maxAllowedCurrentBit | minAllowedCurrentBit);
    if (iPins.GetNumPins() > 0 && ((taskChangeBits & (execTaskChangeBit | helperTaskChangeBits)) || !validateStatus))
    {
        ExecTaskInfoMap::iterator execTaskInfoItr(execTaskInfoMap.find(execTaskIdx));
        const ExecTaskInfo &execTaskInfo(execTaskInfoItr->second);
        if (!execTaskInfo.isAnyUnresolvedAllowedValue and !execTaskInfo.isAnyUnresolvedMaxExpectedValue)
        {
            const Core::Resource taskRsrc(iPins.GetFilteredTesterBusResource());
            Core::Resource rsrc(taskRsrc);
            rsrc &= execTaskInfo.maxExpectedRsrc;
            const bool needRangeFromUnisonCache(rsrc != taskRsrc);
            if (needRangeFromUnisonCache)
            {  // The validation of missing MaxExpected task is deferred to run-time.
                return isPass;
            }
            // Since PropertyManager not in context
            // Need to stuff the PropertyManager in context before using it
            UTL_PROPERTY_MANAGER::StuffContext stuffer(propMgr, pins);

            if (execTaskInfo.allowedRsrc.any())
            {
                isPass &= ValidateForceSetup(prForceVSetup, iPins, execTaskInfo.levelM1D, execTaskInfo.maxExpectedM1D, execTaskInfo.maxAllowedM1D, execTaskInfo.minAllowedM1D);
            }
            else
            {
                isPass &= ValidateForceSetup(prForceVSetup, iPins, execTaskInfo.levelM1D, execTaskInfo.maxExpectedM1D);

            }
        }
    }
    return isPass;
}

const bool Dps1xDeviceSetupCache::validateAllowedDataM1D(
    const PinML& pins, // pass in for report error message and stuff context
    const utl_IPinML& iPins, // filtered iPins with the Dps1x hardware type
    int allowedTaskIdx,
    AllowedTaskInfoMap & allowedTaskInfoMap,
    TaskChangeBits allowedTaskChangeBit,
    VI_FORCE_TYPE forceType) const
{
    bool isPass(true);
    const int helperTaskChangeBits(setVoltageBit | changeVoltageBit | maxAllowedCurrentBit);
    // If validate fails, need to keep validating and reporting error until user fixes the input correctly.
    if ((taskChangeBits & helperTaskChangeBits) || !validateStatus) {
        AllowedTaskInfoMap::iterator allowedTaskInfoItr(allowedTaskInfoMap.find(allowedTaskIdx));
        const AllowedTaskInfo& allowedTaskInfo(allowedTaskInfoItr->second);

        // check to see if we need to validate the Max/MinAllowedCurrent/Voltage or not
        if (!allowedTaskInfo.rsrc.any())
            return true;

        // Since PropertyManager not in context 
        // Need to stuff the PropertyManager in context before using it.
        UTL_PROPERTY_MANAGER::StuffContext stuffer(propMgr, pins);
        isPass &= ValidateLevels(prIClampMax, iPins, allowedTaskInfo.minAllowedM1D);
        isPass &= ValidateLevels(prIClampMin, iPins, allowedTaskInfo.minAllowedM1D);
    }
    return isPass;
}

//--------------------------
// Dps1xDeviceSetupCacheManager
//--------------------------

Dps1xDeviceSetupCacheManager::Dps1xDeviceSetupCacheManager() :
    CacheMap(),
    defaultFloatM1D(UTL_VOID),
    defaultConnectModeM1D(UTL_VOID),
    maxResources(0),
    supplyConnectModeCacheGlobalPtr(nullptr)
    {}

Dps1xDeviceSetupCacheManager::~Dps1xDeviceSetupCacheManager()
{
    for (auto it = CacheMap.begin(); it != CacheMap.end(); ++it) {
        delete (it->second);
    }
    delete supplyConnectModeCacheGlobalPtr;
}

Dps1xDeviceSetupCacheManager &Dps1xDeviceSetupCacheManager::Reference()
{
    static Dps1xDeviceSetupCacheManager *self(new Dps1xDeviceSetupCacheManager());
    return *self;
}

bool Dps1xDeviceSetupCacheManager::addDps1xDeviceSetupCache(const uint64_t uId, Dps1xDeviceSetupCache* cachePtr)
{
    CacheMap[uId] = cachePtr;
    return true;
}

bool Dps1xDeviceSetupCacheManager::validateDps1xDeviceSetupCache(const UTL_DeviceSetupStruct& dss)
{
    std::map<uint64_t, Dps1xDeviceSetupCache *>::iterator it(CacheMap.find(dss.UniqueID));
    if (it != CacheMap.end())
        return it->second->validate(dss);

    Dps1xDeviceSetupCache* cachePtr(new Dps1xDeviceSetupCache(dss.UniqueID));
    cachePtr->setProperties(supplyConnectModeCacheGlobalPtr, maxResources);

    if (!cachePtr->validate(dss)) {
        delete cachePtr;
        return false;
    }

    addDps1xDeviceSetupCache(dss.UniqueID, cachePtr);
    return true;
}

bool Dps1xDeviceSetupCacheManager::prepDps1xDeviceSetupCache(const UTL_DeviceSetupStruct& dss)
{
    std::map<uint64_t, Dps1xDeviceSetupCache *>::iterator it = CacheMap.find(dss.UniqueID);
    if (it != CacheMap.end()) {
        return it->second->prepUpdate(dss);
    }
    return false;
}

bool Dps1xDeviceSetupCacheManager::executeDps1xDeviceSetupCache(const UTL_DeviceSetupStruct& dss)
{
    std::map<uint64_t, Dps1xDeviceSetupCache *>::iterator it = CacheMap.find(dss.UniqueID);
    if (it != CacheMap.end()) {
        if (it->second->validateRtv(dss))
            return it->second->executeUpdate(dss);
    }
    return false;
}

const ExecTaskInfoMap & Dps1xDeviceSetupCacheManager::getExecTaskInfoMap(const UTL_DeviceSetupStruct& dss, const UTL_DeviceSetupTaskEnum & taskEnum) const
{
    std::map<uint64_t, Dps1xDeviceSetupCache *>::const_iterator it(CacheMap.find(dss.UniqueID));
    if (it != CacheMap.end())
        return it->second->getExecTaskInfoMap(dss, taskEnum);
    return defaultExecTaskInfoMap;
}

const AllowedTaskInfoMap & Dps1xDeviceSetupCacheManager::getAllowedTaskInfoMap(const UTL_DeviceSetupStruct& dss, const UTL_DeviceSetupTaskEnum & taskEnum) const
{
    std::map<uint64_t, Dps1xDeviceSetupCache *>::const_iterator it(CacheMap.find(dss.UniqueID));
    if (it != CacheMap.end())
        return it->second->getAllowedTaskInfoMap(dss, taskEnum);
    return defaultAllowedTaskInfoMap;
}

bool Dps1xDeviceSetupCacheManager::isTaskExist(const UTL_DeviceSetupStruct& dss, const UTL_DeviceSetupTaskEnum & taskEnum)
{
    std::map<uint64_t, Dps1xDeviceSetupCache *>::iterator it(CacheMap.find(dss.UniqueID));
    if (it != CacheMap.end()) {
        return it->second->isTaskExist(dss, taskEnum);
    }
    return false;
}

bool Dps1xDeviceSetupCacheManager::getValidateStatus(const UTL_DeviceSetupStruct& dss)
{
    std::map<uint64_t, Dps1xDeviceSetupCache *>::iterator it(CacheMap.find(dss.UniqueID));
    if (it != CacheMap.end()) {
        Dps1xDeviceSetupCache *cache(it->second);
        return cache->getValidateStatus();
    }
    return false;
}

void Dps1xDeviceSetupCacheManager::getDataPerSerializerLoop(const UTL_DeviceSetupStruct& dss,
                                                         const utl_IPinML & iPins,
                                                         const UTL_DeviceSetupTaskEnum & execTaskEnum,
                                                         FloatM1D & execLevelM1D,
                                                         FloatM1D & maxExpectedLevelM1D,
                                                         FloatM1D & maxAllowedLevelM1D,
                                                         FloatM1D & minAllowedLevelM1D,
                                                         bool needRangeFromUnisonCache) const
{
#ifdef TIME_DEBUG
     Region_Timer rt ("Dps1xDeviceSetupCacheManager::getDataPerSerializerLoop", __FILE__, __LINE__, "M1D");
#endif
    std::map<uint64_t, Dps1xDeviceSetupCache *>::const_iterator it(CacheMap.find(dss.UniqueID));
    if (it != CacheMap.end()) {
        it->second->getDataPerSerializerLoop(
            dss,
            iPins,
            execTaskEnum,
            execLevelM1D,
            maxExpectedLevelM1D,
            maxAllowedLevelM1D,
            minAllowedLevelM1D,
            needRangeFromUnisonCache);
    }
}

#ifdef UNUSED_CODE
void Dps1xDeviceSetupCacheManager::getDataPerSerializerLoop(const UTL_DeviceSetupStruct& dss,
                                                         const utl_IPinML & iPins,
                                                         const UTL_DeviceSetupTaskEnum & execTaskEnum,
                                                         FloatM1D & execLevelM1D,
                                                         FloatM1D & maxExpectedLevelM1D,
                                                         bool needRangeFromUnisonCache) const
{
#ifdef TIME_DEBUG
     Region_Timer rt ("Dps1xDeviceSetupCacheManager::getDataPerSerializerLoop", __FILE__, __LINE__, "M1D");
#endif
    std::map<uint64_t, Dps1xDeviceSetupCache *>::const_iterator it(CacheMap.find(dss.UniqueID));
    if (it != CacheMap.end()) {
        it->second->getDataPerSerializerLoop(
            dss,
            iPins,
            execTaskEnum,
            execLevelM1D,
            maxExpectedLevelM1D,
            needRangeFromUnisonCache);
    }
}
#endif

void Dps1xDeviceSetupCacheManager::setProperties(int MaxResources) {

    maxResources   = MaxResources;
    if (supplyConnectModeCacheGlobalPtr == nullptr) {
        supplyConnectModeCacheGlobalPtr = new int[maxResources];
        for (int i(0); i < maxResources; ++i)
            supplyConnectModeCacheGlobalPtr[i] = VI_MODE_REMOTE_HIZ;
    }
}
void Dps1xDeviceSetupCacheManager::clear(uint64_t uniqueID)
{
    std::map<uint64_t, Dps1xDeviceSetupCache *>::const_iterator it(CacheMap.find(uniqueID));
    if (it != CacheMap.end()) {
        delete it->second;
        CacheMap.erase(it);
    }
}

void Dps1xDeviceSetupCacheManager::dump(uint64_t uniqueID, int lvl) const
{
    std::cout << "Start of Dps1xDeviceSetupCacheManager::dump(this=" << this << ", uniqueID=" << uniqueID << "), size()=" << CacheMap.size() << std::endl;
    // special value to print out containing caches
    if (uniqueID == 9999) {
        int ii = 0;
        for (auto it = CacheMap.begin(); it != CacheMap.end(); ++it) {
            std::cout << "[" << ii << "]:" << std::endl;
            ++ii;
            it->second->dump(lvl+1);
        }
    } else {
        std::map<uint64_t, Dps1xDeviceSetupCache *>::const_iterator it(CacheMap.find(uniqueID));
        if (it != CacheMap.end()) {
            it->second->dump(lvl+1);
        }
        else {
            std::cout << "Error: Dps1xDeviceSetupCacheManager::dump() - Dps1xDeviceSetupCache with UniqueID: " << uniqueID << " not found." << std::endl;
        }
    }
    std::cout << "End   of Dps1xDeviceSetupCacheManager::dump()" << std::endl;
}

//--------------------------
// DPS1_PR_DEVICE_SETUP
//--------------------------

// multimap <gateState, connectPath, forceType>
//std::map<tuple<bool, bool, bool>, int> initialForceStates;
static std::map<std::tuple<bool, bool, bool>, int> initialForceStates =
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

DPS1_PR_DEVICE_SETUP::DPS1_PR_DEVICE_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResources) :
        UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags), maxResources(maxResources)
{
    Dps1xDeviceSetupCacheManager::Reference().setProperties(maxResources);

    // SetVoltage or ChangeVoltage criteria
    voltageCriteria.AddInt(CRITERIA_ID_PREV_GATE_STATE, UTL_CRITERION_SCALAR, prGateState);
    voltageCriteria.AddInt(CRITERIA_ID_PREV_CONNECT_PATH, UTL_CRITERION_SCALAR, prConnectPath);
}

void DPS1_PR_DEVICE_SETUP::Write(const utl_IPinML & /*pins*/, const UTL_GENERIC_STRUCT &value)
{
#ifdef TIME_DEBUG
     Region_Timer rt ("DEVICE_SETUP::Write", __FILE__, __LINE__, "M1D");
#endif
    const UTL_DeviceSetupStruct & dss((const UTL_DeviceSetupStruct &) value);
   
    Dps1xDeviceSetupCacheManager & cacheMgr(Dps1xDeviceSetupCacheManager::Reference());
    
    if (dss.Action == UTL_DeviceSetupTaskAction::PREP) cacheMgr.clear(dss.UniqueID);
    
    if (!cacheMgr.validateDps1xDeviceSetupCache(dss))
        return;

    switch (dss.Action) {
    case UTL_DeviceSetupTaskAction::PREP: {
        cacheMgr.prepDps1xDeviceSetupCache(dss);
        break;
    }
    case UTL_DeviceSetupTaskAction::EXECUTE: {
        cacheMgr.executeDps1xDeviceSetupCache(dss);

        if (!cacheMgr.getValidateStatus(dss))
            return; // skip execution since a validate error in prep or rtv execute
#if DEVICE_SETUP_DEBUG
        fprintf(stdout, "[debug] cacheMgr.getValidateStatus(dss): true\n");
#endif
        if (cacheMgr.isTaskExist(dss, UTL_DeviceSetupTaskEnum::SetVoltage)) {
            executeSetVoltage(cacheMgr, dss);
        }
        if (cacheMgr.isTaskExist(dss, UTL_DeviceSetupTaskEnum::MaxAllowedCurrent))
            executeCurrentClamp(cacheMgr, dss);

        if (cacheMgr.isTaskExist(dss, UTL_DeviceSetupTaskEnum::RemoveSupply)) {
            executeRemoveSupply(cacheMgr, dss);
        }
        break;
    }
    case UTL_DeviceSetupTaskAction::CLEAR:
        cacheMgr.clear(dss.UniqueID);
        break;
    case UTL_DeviceSetupTaskAction::DUMP:
        cacheMgr.dump(dss.UniqueID);
        break;
    default:
        std::ostringstream stm;
        stm << LTXC::DPS1_VI::DRIVER_NAME << ": Invalid DeviceSetup task action detected.\n"
            << "Supported Action are: Prep, Exec, Clear and Dump.";
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                        stm.str().c_str(),
                        NO_SITES, static_cast<EnumS<UTL_DeviceSetupTaskAction>>(dss.Action), __FILE__, __LINE__);
        break;
    }
}

void DPS1_PR_DEVICE_SETUP::executeSetVoltage(Dps1xDeviceSetupCacheManager & cacheMgr, const UTL_DeviceSetupStruct & dss)
{
#ifdef TIME_DEBUG
     Region_Timer rt ("DEVICE_SETUP::executeSetVoltage", __FILE__, __LINE__, "M1D");
#endif
    const ExecTaskInfoMap & execTaskInfoMap(cacheMgr.getExecTaskInfoMap(dss, UTL_DeviceSetupTaskEnum::SetVoltage));

    int execTaskIdx(0);
    for (auto it(dss.Tasks.begin()); it != dss.Tasks.end(); ++it) {
        const UTL_DeviceSetupTask& task(*it);
        if (task.TaskEnum != UTL_DeviceSetupTaskEnum::SetVoltage)
            continue;
        utl_IPinML execTaskIPins(UTL_GetInternalPinML(task.Pins));
        const utl_HWAttr& iPinsHwTypes(execTaskIPins.GetAllTypes());
        if (!iPinsHwTypes.Contains(GetDps1xHWAttrFilter())) {
            continue;
        }
        execTaskIPins.SetFilter(GetDps1xHWAttrFilter());
        const int execTaskNumPins(execTaskIPins.GetNumPins());

#ifdef DEVICE_SETUP_DEBUG
        std::cout << "execTaskIPins: numPins=" << execTaskIPins.GetNumPins() << std::endl;
        for (utl_IPinMLIter pinItr(execTaskIPins.Begin()); !pinItr.End(); ++pinItr) {
            const int inst((*pinItr).GetInstance());
            const LTXC::Core::ResourceItem &rsrcItem(pinItr->GetTesterBusResourceItem());
            std::cout << "chan=" << (rsrcItem.getInstrRelativeId() + 1)
                << ", inst=" << inst
                << std::endl;
        }
#endif

        ExecTaskInfoMap::const_iterator execTaskInfoItr(execTaskInfoMap.find(execTaskIdx++));
        const ExecTaskInfo& execTaskInfo(execTaskInfoItr->second);
        const FloatM1D& levelM1D(execTaskInfo.levelM1D);
        const FloatM1D& maxExpectedM1D(execTaskInfo.maxExpectedM1D);
        const FloatM1D& maxAllowedM1D(execTaskInfo.maxAllowedM1D);
        const FloatM1D& minAllowedM1D(execTaskInfo.minAllowedM1D);
        const VIConnectModeM1D& connectModeM1D(execTaskInfo.connectModeM1D);

#ifdef DEVICE_SETUP_DEBUG
        {
            std::cout << "DEVICE_SETUP::executeSetVoltage: isLevelM1DScalar=" << (levelM1D.GetDataConfig() == SV_SCALAR_S ? "true" : "false") << ", execTaskIdx=" << (execTaskIdx-1) << std::endl;
            utl_IPinMLIter pinItr;
            utl_IRFloatM1DIter levelItr(levelM1D, pinItr);
            for (pinItr = execTaskIPins.Begin() ; !pinItr.End() ; pinItr++) {
                const int inst((*pinItr).GetInstance());
                const Core::ResourceItem &rsrcItem(pinItr->GetTesterBusResourceItem());
                std::cout << "  inst=" << inst << " chan=" << rsrcItem.getInstrRelativeId() << " level=" << (*levelItr) << std::endl;
            }
        }
#endif
#ifdef DEVICE_SETUP_DEBUG 
        {
            std::cout << "DEVICE_SETUP::executeSetVoltage: isConnectModeM1DScalar=" << (connectModeM1D.GetDataConfig() == SV_SCALAR_S ? "true" : "false") << ", execTaskIdx=" << (execTaskIdx-1) << std::endl;
            utl_IPinMLIter pinItr;
            utl_IREnumM1DIter connectModeItr(connectModeM1D, pinItr);
            for (pinItr = execTaskIPins.Begin() ; !pinItr.End() ; pinItr++) {
                const int inst((*pinItr).GetInstance());
                const Core::ResourceItem &rsrcItem(pinItr->GetTesterBusResourceItem());
                std::cout << "  inst=" << inst << " chan=" << rsrcItem.getInstrRelativeId()
                    << " connectMode=" << ((*connectModeItr) == VI_MODE_LOCAL ? "Local" : "Remote") << std::endl;
            }
        }
#endif
        {
#ifdef TIME_DEBUG
            Region_Timer rt ("DEVICE_SETUP::execute_outside_serializer", __FILE__, __LINE__, "M1D");
#endif
            UTL_SERIALIZER serializer(execTaskIPins, voltageCriteria);
            serializer.SetRedundancyCheck(false);

            UTL_SERIALIZER_ITER iter(serializer);
            for (iter.Begin(UTL_SERIALIZER_ITER::ALL_GROUPS, false); !iter.End(); ++iter) // false = don't update caches at the end of serializer
            {
#ifdef TIME_DEBUG
                Region_Timer rt ("DEVICE_SETUP::execute_inside_serializer", __FILE__, __LINE__, "M1D");
#endif
                const VI_GATE_STATE gateState(static_cast<VI_GATE_STATE>(iter.GetOldIntValue(CRITERIA_ID_PREV_GATE_STATE)));
                const VI_CONNECT_PATH connectPath(static_cast<VI_CONNECT_PATH>(iter.GetOldIntValue(CRITERIA_ID_PREV_CONNECT_PATH)));
                const bool gateStatus(gateState == VI_GATE_ON ? true : false);
                const bool connectStatus(connectPath == VI_TO_DUT ? true : false);
                const bool isForceI(false);
                const auto& initialForceState(initialForceStates[std::make_tuple(gateStatus, connectStatus, isForceI)]);

#if 0
                std::cout << "gateState=" << (gateState == VI_GATE_ON ? "GateOn" : "GateOff")
                    << ", connectPath=" << (connectPath == VI_TO_DUT ? "Connect" : "Disconnect")
                    << ", gateStatus=" << gateStatus
                    << ", connectStatus=" << connectStatus
                    << ", isForceI=" << isForceI
                    << ", initialForceState=" << initialForceState
                    << std::endl; 
#endif
                const utl_IPinML& iPins(iter.GetIPinML());
                const int numPins(iPins.GetNumPins());

#ifdef DEVICE_SETUP_DEBUG 
                std::cout << "Serializer iPins: numPins=" << iPins.GetNumPins() << std::endl;
                for (utl_IPinMLIter pinItr(iPins.Begin()); !pinItr.End(); ++pinItr) {
                    const int inst((*pinItr).GetInstance());
                    const LTXC::Core::ResourceItem &rsrcItem(pinItr->GetTesterBusResourceItem());
                    std::cout << "chan=" << (rsrcItem.getInstrRelativeId() + 1)
                        << ", inst=" << inst
                        << std::endl;
                }
#endif

                // if serializer makes multiple sub groups of pins, get data per serializer
                const bool isDataPerSerializer = (numPins < execTaskNumPins) or execTaskInfo.isAnyUnresolvedMaxExpectedValue;

                FloatM1D forceM1D(numPins);
                FloatM1D rangeM1D(numPins);
                FloatM1D maxClampM1D(numPins);
                FloatM1D minClampM1D(numPins);
                if (isDataPerSerializer) {
                    cacheMgr.getDataPerSerializerLoop(dss, iPins, UTL_DeviceSetupTaskEnum::SetVoltage, forceM1D, rangeM1D, maxClampM1D, minClampM1D, execTaskInfo.isAnyUnresolvedMaxExpectedValue);
                }

#ifdef DEVICE_SETUP_DEBUG
                    if (isDataPerSerializer) {
                        std::cout << "[debug] case 1, isDataPerSerializer: true\n"
                                  << "[debug] forceM1D   : " << forceM1D << "\n"
                                  << "[debug] rangeM1D   : " << rangeM1D << "\n"
                                  << "[debug] maxClampM1D: " << maxClampM1D << "\n"
                                  << "[debug] minClampM1D: " << minClampM1D << "\n";
                    } else {
                        std::cout << "[debug] isDataPerSerializer: false\n"
                                  << "[debug] levelM1D      : " << levelM1D << "\n"
                                  << "[debug] maxExpectedM1D: " << maxExpectedM1D << "\n"
                                  << "[debug] maxAllowedM1D : " << maxAllowedM1D << "\n"
                                  << "[debug] minAllowedM1D : " << minAllowedM1D << "\n";
                    }
#endif

                if (connectPath != VI_TO_DUT or gateState != VI_GATE_ON) {
                    if (execTaskInfo.isAnyUnresolvedAllowedValue) {
                        std::ostringstream s;
                        s << LTXC::DPS1_VI::DRIVER_NAME << " " << task.CxtInfo << ": " << "Unable to determine Current clamps settings when executing SetVoltage. For pins that are not connected or not in force Voltage mode, the Current clamps must be provided with either Min/MaxAllowedCurrent tasks or defined as Min/Max PinCurrent constraints in associated PinType.\n";
                        UTL_ReportError(UTL_ERR_INSUFFICIENT_DATA, s.str().c_str());
                        return;
                    }

                    if (execTaskInfo.isAnyUnresolvedMaxExpectedValue) {
                        std::ostringstream s;
                        s << LTXC::DPS1_VI::DRIVER_NAME <<" " <<  task.CxtInfo << ": " << "Unable to determine Voltage range settings when executing SetVoltage. For pins that are not connected or not in force Voltage mode, the Voltage range must be provided with either MaxExpectedVoltage task or defined as Min/Max PinVoltage constraints in associated PinType.\n";
                        UTL_ReportError(UTL_ERR_INSUFFICIENT_DATA, s.str().c_str());
                        return;
                    }
                }

                //////////////////////////////////////////////////////////////////////////
                //
                switch (initialForceState)
                {
                    case 1:
                        prConnectSetup->Write(iPins, UTL_VI_CONNECT_STRUCT(UTL_VI_CONNECT_TASK, VIConnectPathM1D(numPins, VI_TO_DUT), isDataPerSerializer ? VIConnectModeM1D(numPins, VI_MODE_REMOTE) : connectModeM1D, UTL_VOID));

                        if (isDataPerSerializer) prForceVSetup->Write(iPins, UTL_VI_FORCEV_SETUP_STRUCT(UTL_VI_FORCEV_WITH_CLAMPS_TASK, forceM1D, rangeM1D, maxClampM1D, minClampM1D));
                        else prForceVSetup->Write(iPins, UTL_VI_FORCEV_SETUP_STRUCT(UTL_VI_FORCEV_WITH_CLAMPS_TASK, levelM1D, maxExpectedM1D, maxAllowedM1D, minAllowedM1D));

                        prGateState->Write(iPins, VIGateStateM1D(numPins, VI_GATE_ON));

                    break;

                    case 3:
                        if (execTaskInfo.isAnyUnresolvedAllowedValue or execTaskInfo.isAnyUnresolvedMaxExpectedValue)
                        {
                            if (isDataPerSerializer) ValidateForceSetup(prForceVSetup, iPins, forceM1D, rangeM1D, maxClampM1D, minClampM1D);
                            else ValidateForceSetup(prForceVSetup, iPins, levelM1D, maxExpectedM1D, maxAllowedM1D, minAllowedM1D);
                        }
                        if (isDataPerSerializer) prForceVSetup->Write(iPins, UTL_VI_FORCEV_SETUP_STRUCT(UTL_VI_FORCEV_WITH_CLAMPS_TASK, forceM1D, rangeM1D, maxClampM1D, minClampM1D));
                        else prForceVSetup->Write(iPins, UTL_VI_FORCEV_SETUP_STRUCT(UTL_VI_FORCEV_WITH_CLAMPS_TASK, levelM1D, maxExpectedM1D, maxAllowedM1D, minAllowedM1D));
                        prGateState->Write(iPins, VIGateStateM1D(numPins, VI_GATE_ON));

                    break;

                    case 5:
                        prGateState->Write(iPins, VIGateStateM1D(numPins, VI_GATE_OFF_LOZ));
                        UTL_DELAY_MANAGER::GetDelayManager()->WaitForSystem();    // make sure the Force 0V in gate off is settle before connect

                        prConnectSetup->Write(iPins, UTL_VI_CONNECT_STRUCT(UTL_VI_CONNECT_TASK, VIConnectPathM1D(numPins, VI_TO_DUT), isDataPerSerializer ? VIConnectModeM1D(numPins, VI_MODE_REMOTE) : connectModeM1D, UTL_VOID));

                        if (isDataPerSerializer) prForceVSetup->Write(iPins, UTL_VI_FORCEV_SETUP_STRUCT(UTL_VI_FORCEV_WITH_CLAMPS_TASK, forceM1D, rangeM1D, maxClampM1D, minClampM1D));
                        else prForceVSetup->Write(iPins, UTL_VI_FORCEV_SETUP_STRUCT(UTL_VI_FORCEV_WITH_CLAMPS_TASK, levelM1D, maxExpectedM1D, maxAllowedM1D, minAllowedM1D));

                        prGateState->Write(iPins, VIGateStateM1D(numPins, VI_GATE_ON));
                    break;

                    case 7:

                        if (cacheMgr.isTaskExist(dss, UTL_DeviceSetupTaskEnum::MaxAllowedCurrent))
                        {
                            if (execTaskInfo.isAnyUnresolvedAllowedValue or execTaskInfo.isAnyUnresolvedMaxExpectedValue)
                            {
                                if (isDataPerSerializer) ValidateForceSetup(prForceVSetup, iPins, forceM1D, rangeM1D, maxClampM1D, minClampM1D);
                                else ValidateForceSetup(prForceVSetup, iPins, levelM1D, maxExpectedM1D, maxAllowedM1D, minAllowedM1D);
                            }
                            if (isDataPerSerializer) prForceVSetup->Write(iPins, UTL_VI_FORCEV_SETUP_STRUCT(UTL_VI_FORCEV_WITH_CLAMPS_TASK, forceM1D, rangeM1D, maxClampM1D, minClampM1D));
                            else prForceVSetup->Write(iPins, UTL_VI_FORCEV_SETUP_STRUCT(UTL_VI_FORCEV_WITH_CLAMPS_TASK, levelM1D, maxExpectedM1D, maxAllowedM1D, minAllowedM1D));
                        }
                        else
                        {
                            if (execTaskInfo.isAnyUnresolvedMaxExpectedValue)
                            {
                                if (isDataPerSerializer) ValidateForceSetup(prForceVSetup, iPins, forceM1D, rangeM1D);
                                else ValidateForceSetup(prForceVSetup, iPins, levelM1D, maxExpectedM1D);
                            }
                            if (isDataPerSerializer) prForceVSetup->Write(iPins, UTL_VI_FORCEV_SETUP_STRUCT(UTL_VI_FORCEV_WITH_RANGE_TASK, forceM1D, rangeM1D));
                            else prForceVSetup->Write(iPins, UTL_VI_FORCEV_SETUP_STRUCT(UTL_VI_FORCEV_WITH_RANGE_TASK, levelM1D, maxExpectedM1D));
                        }
                    break;

                    default:
                        break;
                }
            }
        }
    }
}

void DPS1_PR_DEVICE_SETUP::executeCurrentClamp(Dps1xDeviceSetupCacheManager & cacheMgr, const UTL_DeviceSetupStruct & dss)
{
#ifdef TIME_DEBUG
     Region_Timer rt ("DEVICE_SETUP::executeCurrentClamp", __FILE__, __LINE__, "M1D");
#endif
    const AllowedTaskInfoMap & allowedTaskInfoMap(cacheMgr.getAllowedTaskInfoMap(dss, UTL_DeviceSetupTaskEnum::MaxAllowedCurrent));

    int allowedTaskIdx(0);
    for (auto it(dss.Tasks.begin()); it != dss.Tasks.end(); ++it) {
        const UTL_DeviceSetupTask& task(*it);
        if (task.TaskEnum != UTL_DeviceSetupTaskEnum::MaxAllowedCurrent)
            continue;
        utl_IPinML allowedTaskIPins(UTL_GetInternalPinML(task.Pins));
        const utl_HWAttr& iPinsHwTypes(allowedTaskIPins.GetAllTypes());
        if (!iPinsHwTypes.Contains(GetDps1xHWAttrFilter())) {
            continue;
        }
        allowedTaskIPins.SetFilter(GetDps1xHWAttrFilter());
        const int allowedTaskNumPins(allowedTaskIPins.GetNumPins());
#ifdef DEVICE_SETUP_DEBUG
        std::cout << "allowedTaskIPins: numPins=" << allowedTaskIPins.GetNumPins() << std::endl;
        for (utl_IPinMLIter pinItr(allowedTaskIPins.Begin()); !pinItr.End(); ++pinItr) {
            const int inst((*pinItr).GetInstance());
            const LTXC::Core::ResourceItem &rsrcItem(pinItr->GetTesterBusResourceItem());
            std::cout << "chan=" << (rsrcItem.getInstrRelativeId() + 1)
                << ", inst=" << inst
                << std::endl;
        }
#endif

        AllowedTaskInfoMap::const_iterator allowedTaskInfoItr(allowedTaskInfoMap.find(allowedTaskIdx++));
        const AllowedTaskInfo& allowedTaskInfo(allowedTaskInfoItr->second);

        // check to see if we need to execute the MaxAllowedCurrent or not
        if (!allowedTaskInfo.rsrc.any())
            return;

        const FloatM1D& maxAllowedM1D(allowedTaskInfo.maxAllowedM1D);
        const FloatM1D& minAllowedM1D(allowedTaskInfo.minAllowedM1D);

#ifdef DEVICE_SETUP_DEBUG
        {
            utl_IPinMLIter pinItr;
            utl_IRFloatM1DIter maxAllowedCurrentItr(maxAllowedM1D, pinItr);
            for (pinItr = allowedTaskIPins.Begin() ; !pinItr.End() ; pinItr++) {
                const int inst((*pinItr).GetInstance());
                const Core::ResourceItem &rsrcItem(pinItr->GetTesterBusResourceItem());
                std::cout << "  inst=" << inst << " chan=" << rsrcItem.getInstrRelativeId() << " maxAllowedCurrent=" << (*maxAllowedCurrentItr) << std::endl;
            }
        }
#endif
#ifdef DEVICE_SETUP_DEBUG
        {
            utl_IPinMLIter pinItr;
            utl_IRFloatM1DIter minAllowedCurrentItr(minAllowedM1D, pinItr);
            for (pinItr = allowedTaskIPins.Begin() ; !pinItr.End() ; pinItr++) {
                const int inst((*pinItr).GetInstance());
                const Core::ResourceItem &rsrcItem(pinItr->GetTesterBusResourceItem());
                std::cout << "  inst=" << inst << " chan=" << rsrcItem.getInstrRelativeId() << " minAllowedCurrent=" << (*minAllowedCurrentItr) << std::endl;
            }
        }
#endif
        {
            // use original M1Ds to iminize test time overhead
            prForceVSetup->Write(allowedTaskIPins, UTL_VI_FORCEV_SETUP_STRUCT(UTL_VI_SET_ICLAMPS_TASK,
                UTL_VOID, UTL_VOID, maxAllowedM1D, UTL_VOID));
        }
    }
}

void DPS1_PR_DEVICE_SETUP::executeRemoveSupply(Dps1xDeviceSetupCacheManager & cacheMgr, const UTL_DeviceSetupStruct & dss)
{
#ifdef TIME_DEBUG
     Region_Timer rt ("DEVICE_SETUP::executeRemoveSupply", __FILE__, __LINE__, "M1D");
#endif

    for (auto it(dss.Tasks.begin()); it != dss.Tasks.end(); ++it) {
        const UTL_DeviceSetupTask& task(*it);
        if (task.TaskEnum == UTL_DeviceSetupTaskEnum::RemoveSupply) {
            utl_IPinML iPins(UTL_GetInternalPinML(task.Pins));
            const utl_HWAttr& iPinsHwTypes(iPins.GetAllTypes());
            if (iPinsHwTypes.Contains(GetDps1xHWAttrFilter())) {
                iPins.SetFilter(GetDps1xHWAttrFilter());
                int const numPins(iPins.GetNumPins());
                // force 0V
                FloatM1D forceM1D(numPins, DPS1_FORCEV_MIN);
                // use PAS default range since is smaller than VIS default range
                FloatM1D rangeM1D(numPins, DPS1_FORCEV_MAX_HI);
                FloatM1D maxClampM1D(numPins, DPS1_CLAMPI_SRC_DEF);
                FloatM1D minClampM1D(numPins, DPS1_CLAMPI_SRC_MIN);
                prForceVSetup->Write(iPins, UTL_VI_FORCEV_SETUP_STRUCT(UTL_VI_FORCEV_WITH_CLAMPS_TASK,
                    forceM1D, rangeM1D, maxClampM1D, minClampM1D));
                // gate off
                const VIGateStateM1D gateOffM1D(numPins, VI_GATE_OFF_LOZ);
                prGateState->Write(iPins, gateOffM1D);
                // disconnect
                VIConnectPathM1D pathM1D(numPins, VI_DISCONNECTED);
                VIConnectModeM1D modeM1D(numPins, VI_MODE_REMOTE);
                UTL_DELAY_MANAGER::GetDelayManager()->WaitForSystem(); // make sure the Force 0V in gate off is settle before disconnect
                prConnectSetup->Write(iPins, UTL_VI_CONNECT_STRUCT(UTL_VI_DISCONNECT_TASK, pathM1D, modeM1D, UTL_VOID, false));
            }
        }
    }
}

#ifdef DEVICE_SETUP_DEBUG
void DPS1_PR_DEVICE_SETUP::printPropertyCache(utl_IPinML iPins, DPS1_PR_GATE_STATE *prop, const std::string &desc) const
{
    utl_IPinMLIter pinItr;
    std::cout << "gateState:";
    for (pinItr = iPins.Begin(); !pinItr.End(); pinItr++)
    {
        const int inst((*pinItr).GetInstance());
        const VI_GATE_STATE gateState(prop->GetCache(inst));
        std::cout << " inst=" << inst
            << " val=" << (gateState == VI_GATE_ON ? "GateOn" : "GateOff");
    }
    std::cout << ", Desc: " << desc << std::endl << std::endl;
}

void DPS1_PR_DEVICE_SETUP::printPropertyCache(utl_IPinML iPins, DPS1_PR_CONNECT_PATH *prop, const std::string &desc) const
{
    utl_IPinMLIter pinItr;
    std::cout << "connectPath:";
    for (pinItr = iPins.Begin(); !pinItr.End(); pinItr++)
    {
        const int inst((*pinItr).GetInstance());
        const VI_CONNECT_PATH connectPath(prop->GetCache(inst));
        std::cout << " inst=" << inst
            << " val=" << (connectPath == VI_TO_DUT ? "Connect" : "Disconnect");
    }
    std::cout << ", Desc: " << desc << std::endl << std::endl;
}

void DPS1_PR_DEVICE_SETUP::printPropertyCache(utl_IPinML iPins, UTL_PROPERTY_FLOAT_PM1D *prop, const std::string &levelName, const std::string &desc) const
{
    utl_IPinMLIter pinItr;
    std::cout << levelName << ":";
    for (pinItr = iPins.Begin(); !pinItr.End(); pinItr++)
    {
        const int inst((*pinItr).GetInstance());
        const double level(prop->GetCache(inst));
        std::cout << " inst=" << inst
            << " val=" << level;
    }
    std::cout << ", Desc: " << desc << std::endl << std::endl;
}
#endif

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

bool DPS1_DRIVER::CapSupport(const std::string& key, const std::string& value)
{
    if (key.compare("devicesetup") == 0) {
        Dps1xDeviceSetupCacheManager & cacheMgr(Dps1xDeviceSetupCacheManager::Reference());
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

void DPS1_DRIVER::initDeviceSetup(int MaxResources) {

    prConnectSetup = static_cast<UTL_PROPERTY_STRUCT_PINML*>(GetProperty(VI_PR_CONNECT_SETUP));
    prConnectPath = static_cast<UTL_PROPERTY_ENUM_PM1D<VI_CONNECT_PATH>*>(GetProperty(VI_PR_CONNECT_PATH));
    prConnectMode = static_cast<UTL_PROPERTY_ENUM_PM1D<VI_CONNECT_MODE>*>(GetProperty(VI_PR_HS_CONNECT_MODE));
    prGateState = static_cast<UTL_PROPERTY_ENUM_PM1D<VI_GATE_STATE>*>(GetProperty(VI_PR_GATE_STATE));
    prForceType = static_cast<UTL_PROPERTY_ENUM_PM1D<VI_FORCE_TYPE>*>(GetProperty(VI_PR_FORCE_TYPE));

    prForceVSetup = static_cast<UTL_PROPERTY_STRUCT_PINML*>(GetProperty(VI_PR_FORCEV_SETUP));
    prVForce = static_cast<UTL_PROPERTY_FLOAT_PM1D*>(GetProperty(VI_PR_VFORCE));
    prVForceRange = static_cast<UTL_PROPERTY_FLOAT_PM1D*>(GetProperty(VI_PR_VFORCE_RANGE));
    prIClampMin = static_cast<UTL_PROPERTY_FLOAT_PM1D*>(GetProperty(VI_PR_ICLAMP_MAX));
    prIClampMax = static_cast<UTL_PROPERTY_FLOAT_PM1D*>(GetProperty(VI_PR_ICLAMP_MAX));

    prForceISetup = static_cast<UTL_PROPERTY_STRUCT_PINML*>(GetProperty(VI_PR_FORCEI_SETUP));
    prIForce = static_cast<UTL_PROPERTY_FLOAT_PM1D*>(GetProperty(VI_PR_IFORCE));
    prIForceRange = static_cast<UTL_PROPERTY_FLOAT_PM1D*>(GetProperty(VI_PR_IFORCE_RANGE));
    prVClampMin = static_cast<UTL_PROPERTY_FLOAT_PM1D*>(GetProperty(VI_PR_VCLAMP_MIN));
    prVClampMax = static_cast<UTL_PROPERTY_FLOAT_PM1D*>(GetProperty(VI_PR_VCLAMP_MAX));

    prMeasureSetup = static_cast<UTL_PROPERTY_STRUCT_PINML*>(GetProperty(VI_PR_MEASURE_SETUP));

    propMgr = GetPropertyManager();

    PrDeviceSetup = new DPS1_PR_DEVICE_SETUP(VI_PR_DEVICE_SETUP, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), MaxResources);
    RegisterProperty(PrDeviceSetup);
}
