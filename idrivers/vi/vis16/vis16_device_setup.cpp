/*************************************************************************\
* (c) Copyright 2022-2023, Cohu Inc.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Cohu.  Unless otherwise agreed to in
*   writing by Cohu, you have no license to use or exploit this
*   program, and all use, disclosure, and/or reproduction is prohibited
*   unless authorized in writing by an officer of Cohu.
*   All Rights Reserved.
\*************************************************************************/

#include <values.h>
#include "UTLDMDHelpers.h" // including UnisonDriver.h
#include "VIS16Type.h"   // including Diamond VIS16 definied
#include "vis16_property.h"
#include <cmath>
#include "dev/UTLDeviceSetupSupport.h"
#include "UNO_DeviceSetupEnums.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "UTL_LevelsSupport.h"
#include <cmath>

//#define TIME_DEBUG
#ifdef TIME_DEBUG
#include "Profiler/Region_Timer.hxx"
#endif

//#define DEVICE_SETUP_DEBUG

using namespace LTXC;

namespace {

#define DRVNAME "VIS16"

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

    UTL_DELAY_MANAGER *delayMgr(UTL_DELAY_MANAGER::GetDelayManager());

    const int ERROR_NUM(10);


    // ---------------------------------------------------------------------------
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
    bool ValidateIClamps(const utl_IPinML &pins, const FloatM1D &range, const FloatM1D &clampsMin, const FloatM1D &clampsMax)
    {
        utl_IPinMLIter pinIter;
        utl_IRFloatM1DIter rangeIter(range, pinIter);
        utl_IRFloatM1DIter clampMaxIter(clampsMax, pinIter);
        utl_IRFloatM1DIter clampMinIter(clampsMin, pinIter);

        for (pinIter = pins.Begin(); !pinIter.End(); ++pinIter)
        {
            const auto &srec = *pinIter;
            double range = *rangeIter;
            double clampMax = abs(*clampMaxIter);
            double clampMin = -abs(*clampMinIter);
            double maxValue = VIS16_PR::getGangMultiplier(srec) * abs(range > 20 ? 100_mA : 300_mA);
            double minValue = -maxValue;

            if (maxValue < clampMax or minValue > clampMax)
            {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, tostr("%s: The MaxAllowedCurrent value = %gA for pin \"%s\" is out of constraints  [%gA, %gA] for the range = %gV", DRVNAME, clampMax, (const char*) srec.GetPinName(), minValue, maxValue, range).c_str());
                return false;
            }
            if (maxValue < clampMin or minValue > clampMin)
            {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, tostr("%s: The MinAllowedCurrent value = %gA for pin \"%s\" is out of constraints  [%gA, %gA] for the range = %gV", DRVNAME, clampMin, (const char*) srec.GetPinName(), minValue, maxValue, range).c_str());
                return false;
            }

            maxValue = PinTypeConstraintsCache::getInstance()->getMaxVoltage(srec);
            minValue = PinTypeConstraintsCache::getInstance()->getMinVoltage(srec);

            // if minValue or maxValue come as +-MAXDOUBLE (invalid value) from PinType constraints because related constraint(s) is not defined there,
            // we assign silent NAN to them. That allows to keep the the following range checking rather simple.
            if (fabs(minValue) == MAXDOUBLE) minValue = NAN;
            if (fabs(maxValue) == MAXDOUBLE) maxValue = NAN;

            // Any comparison(s) with NAN is false. If we keep the NANs on the right side of checks: maxValue < value or minValue > value will not trigger error
            // when both or either of them are  not defined.
            if (maxValue < clampMax or minValue > clampMax)
            {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, tostr("%s: The MaxAllowedCurrent value = %gA for pin \"%s\" is out of PinType constraints  [%gA, %gA]", DRVNAME, clampMax, (const char*) srec.GetPinName(), minValue, maxValue).c_str());
                return false;
            }
            if (maxValue < clampMin or minValue > clampMin)
            {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, tostr("%s: The MinAllowedCurrent value = %gA for pin \"%s\" is out of PinType constraints  [%gA, %gA]", DRVNAME, clampMin, (const char*) srec.GetPinName(), minValue, maxValue).c_str());
                return false;
            }
        }
        return true;
    }

    ///////////////////////////////////////////////////////////////////////////////
    //
    template<typename PROPERTY>
    bool ValidateForceSetup(PROPERTY *property, const utl_IPinML &pins, const FloatM1D &force, const FloatM1D &range, const FloatM1D &clampsMax, const FloatM1D &clampsMin)
    {
        switch (property->GetID())
        {
            case VI_PR_FORCEV_SETUP:
                return ValidateForceSetup(property, pins, force, range) and ValidateIClamps(pins, range, clampsMin, clampsMax);
            case VI_PR_FORCEI_SETUP:
                return ValidateForceSetup(property, pins, force, range) and ValidateLevels(prVClampMin, pins, clampsMin) and ValidateLevels(prVClampMax, pins, clampsMax);
        }
        return true;
    }

    // LevelsCache

    class Vis16LevelsCache
    {
    public:
        Vis16LevelsCache(UTL_PROPERTY_FLOAT_PM1D* PrLevel, int MaxResources, double ** ValueCachePtr, double ** ResolveValueCachePtr) :
            prLevel(PrLevel), taskIndexList(), taskList(), maxResources(MaxResources)
        {
            valueCachePtr = *ValueCachePtr = new double[maxResources];
            resolveValueCachePtr = *ResolveValueCachePtr = new double[maxResources];
            for (int i(0); i < maxResources; ++i) {
                valueCachePtr[i] = MAXDOUBLE;
                resolveValueCachePtr[i] = MAXDOUBLE;
            }
        }
        virtual ~Vis16LevelsCache()
        {
            // these pointers are deleted in Vis16DeviceSetupCache
            //delete valueCachePtr;
            //delete resolveValueCachePtr;
        }

        virtual bool validate(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task) const;
        void updateCache(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task);
        bool updateRtvCache(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task);
        virtual bool validateRtv(const UTL_DeviceSetupTask& task) const;
        virtual void dump(int lvl = 0) const;

        const Core::Resource & getRtvResource() const { return rtvResource; }

        void addTaskProperty(int taskIndex, uint64_t transactionCount, bool rtvFlag)
        {
            taskIndexList.push_back(taskIndex);
            taskList[taskIndex] = {transactionCount, rtvFlag};
            if (rtvFlag)
                rtvTaskIndexList.push_back(taskIndex);
        }

        const std::vector<int>& getTaskIndexList() const { return taskIndexList; }
        const std::vector<int>& getRtvTaskIndexList() const { return rtvTaskIndexList; }
        void setTransactionCount(int taskIndex, uint64_t tc) { taskList[taskIndex].TransactionCount = tc; }
        const uint64_t getTransactionCount(int taskIndex) const 
        {
            auto itr(taskList.find(taskIndex));
            if (itr != taskList.end())
                return itr->second.TransactionCount;

            return -1; 
        }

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

        UTL_PROPERTY_FLOAT_PM1D* prLevel;

        Vis16LevelsCache(const Vis16LevelsCache&);            // No copy constructor
        Vis16LevelsCache& operator=(const Vis16LevelsCache&); // No assignment operator
    };

    // Vis16CurrentLevelCache

    class Vis16CurrentLevelCache : public Vis16LevelsCache
    {
    public:
        Vis16CurrentLevelCache(UTL_PROPERTY_FLOAT_PM1D *PrLevel, int MaxResources, double ** ValueCachePtr, double ** ResolveValueCachePtr) :
            Vis16LevelsCache(PrLevel, MaxResources, ValueCachePtr, ResolveValueCachePtr)
        {
            // Intentionally left blank.
        }
        // re-implement to skip the level property validation since this generic property validation of
        // iforce or iclamps doesn't account for ganging. The iforce/iclamp validation will be done in
        // Vis16DeviceSetupCache::validateDataM1D() or Vis16DeviceSetupCache::validateAllowedDataM1D().
        bool validate(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task) const;
    };

    // Vis16SupplyConnectMode

    class Vis16SupplyConnectMode
    {
    public:
        Vis16SupplyConnectMode(int* SupplyConnectModeCacheGlobalPtr, int MaxResources, int ** ValueCachePtr, int ** ResolveValueCachePtr) :
            taskIndexList(), taskList(), supplyConnectModeCacheGlobalPtr(SupplyConnectModeCacheGlobalPtr), maxResources(MaxResources)
        {
            valueCachePtr = *ValueCachePtr = new int[maxResources];
            resolveValueCachePtr = *ResolveValueCachePtr = new int[maxResources];
            for (int i(0); i < maxResources; ++i) {
                valueCachePtr[i] = VI_MODE_REMOTE_HIZ;
                resolveValueCachePtr[i] = VI_MODE_REMOTE_HIZ;
            }
        }
        virtual ~Vis16SupplyConnectMode()
        {
            // these pointers are deleted in Vis16DeviceSetupCache
            //delete valueCachePtr;
            //delete resolveValueCachePtr;
        }

        bool validate(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task) const;
        void updateCache(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task);
        bool updateRtvCache(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task);
        bool validateRtv(const UTL_DeviceSetupTask& task) const;
        void dump(int lvl = 0) const;
        void updateGlobalCache(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task);

        const Core::Resource & getRtvResource() const { return rtvResource; }

        void addTaskProperty(int taskIndex, uint64_t transactionCount, bool rtvFlag)
        {
            taskIndexList.push_back(taskIndex);
            taskList[taskIndex] = {transactionCount, rtvFlag};
            if (rtvFlag)
                rtvTaskIndexList.push_back(taskIndex);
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
        const VI_CONNECT_MODE convertEnum(const DS_SupplyConnectMode& connectMode) const;
    private:
        struct TaskProperty
        {
            uint64_t TransactionCount;
            bool IsRtvTask;
        };

        int* valueCachePtr;
        int* resolveValueCachePtr;
        Core::Resource resource; // need for the dump function
        Core::Resource rtvResource;
        int maxResources;

        std::vector<int> taskIndexList;
        std::vector<int> rtvTaskIndexList;
        std::map<int, TaskProperty> taskList;

        int* supplyConnectModeCacheGlobalPtr;

        Vis16SupplyConnectMode(const Vis16SupplyConnectMode&);            // No copy constructor
        Vis16SupplyConnectMode& operator=(const Vis16SupplyConnectMode&); // No assignment operator
    };

    // Vis16DeviceSetupCache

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

    class Vis16DeviceSetupCache {
    public:
        Vis16DeviceSetupCache(const uint64_t uId);
        virtual ~Vis16DeviceSetupCache();

        uint64_t getGlobalTransactionCount() const;
        void setGlobalTransactionCount(uint64_t GlobalTransactionCount);
        void dump(int lvl = 0) const;
        bool validate(const UTL_DeviceSetupStruct& dss);
        bool validateRtv(const UTL_DeviceSetupStruct& dss);
        bool prepUpdate(const UTL_DeviceSetupStruct& dss);
        bool executeUpdate(const UTL_DeviceSetupStruct& dss);
        const ExecTaskInfoMap & getExecTaskInfoMap(const UTL_DeviceSetupStruct& dss, const UTL_DeviceSetupTaskEnum & taskEnum) const;
        const AllowedTaskInfoMap & getAllowedTaskInfoMap(const UTL_DeviceSetupStruct& dss, const UTL_DeviceSetupTaskEnum & taskEnum) const;
        bool isTaskExist(const UTL_DeviceSetupStruct& dss, const UTL_DeviceSetupTaskEnum & taskEnum) const;
        bool getValidateStatus() const { return validateStatus; }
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
        void getAllowedDataPerSerializerLoop(
            const UTL_DeviceSetupStruct& dss,
            const utl_IPinML & iPins,
            const UTL_DeviceSetupTaskEnum & execTaskEnum,
            FloatM1D & maxAllowedM1D,
            FloatM1D & minAllowedM1D) const;
        void getConnectModePerSerializerLoop(const UTL_DeviceSetupStruct& dss, const utl_IPinML& iPins, VIConnectModeM1D & connectModeM1D) const;
#ifdef DEVICE_SETUP_DEBUG
        void printSupplyConnectMode(const utl_IPinML& iPins, const std::string & desc) const;
#endif
         
        void setProperties(int *SupplyConnectModeCacheGlobalPtr, int MaxResources);

    private:
        typedef enum {
            initBit               = 0x0000,
            setVoltageBit         = 0x0001,
            maxExpectedVoltageBit = 0x0004,
            maxAllowedCurrentBit  = 0x0008,
            minAllowedCurrentBit  = 0x0010,
            setCurrentBit         = 0x0020,
            maxExpectedCurrentBit = 0x0080,
            maxAllowedVoltageBit  = 0x0100,
            minAllowedVoltageBit  = 0x0200,
            supplyConnectModeBit  = 0x0400
        } TaskChangeBits;

        uint64_t cacheUniqueID;
        uint64_t cacheGlobalTransactionCount;
        std::map<UTL_DeviceSetupTaskEnum, Vis16LevelsCache*> valueCaches;
        bool hasRemoveSupply;
        int maxResources;

        // cache pointer to be used in both Vis16LevelsCache and Vis16DeviceSetupCache to improve test time
        // SetVoltage
        double * setVoltageValueCachePtr;
        double * setVoltageResolveValueCachePtr;
        // MaxExpectedVoltage
        double * maxExpectedVoltageValueCachePtr;
        double * maxExpectedVoltageResolveValueCachePtr;
        // MaxAllowedVoltage
        double * maxAllowedCurrentValueCachePtr;
        double * maxAllowedCurrentResolveValueCachePtr;
        // MinAllowedCurrent
        double * minAllowedCurrentValueCachePtr;
        double * minAllowedCurrentResolveValueCachePtr;
        // SetCurrent
        double * setCurrentValueCachePtr;
        double * setCurrentResolveValueCachePtr;
        // MaxExpectedCurrent
        double * maxExpectedCurrentValueCachePtr;
        double * maxExpectedCurrentResolveValueCachePtr;
        // MaxAllowedVoltage
        double * maxAllowedVoltageValueCachePtr;
        double * maxAllowedVoltageResolveValueCachePtr;
        // MinAllowedVoltage
        double * minAllowedVoltageValueCachePtr;
        double * minAllowedVoltageResolveValueCachePtr;
        // cache pointer to be used in both Vis16SupplyConnectMode and Vis16DeviceSetupCache to improve test time
        int    * supplyConnectModeValueCachePtr;
        int    * supplyConnectModeResolveValueCachePtr;

        // global cache pointer passed from Vis16DeviceSetupCacheManager
        int    * supplyConnectModeCacheGlobalPtr;

        // connect mode
        Vis16SupplyConnectMode* supplyConnectModePtr;
        // use for fast check if these voltage related tasks exist
        Vis16LevelsCache* setVoltageCachePtr;
        Vis16LevelsCache* maxExpectedVoltageCachePtr;
        Vis16LevelsCache* maxAllowedCurrentCachePtr;
        Vis16LevelsCache* minAllowedCurrentCachePtr;
        // use for fast check if these current related tasks exist
        Vis16LevelsCache* setCurrentCachePtr;
        Vis16LevelsCache* maxExpectedCurrentCachePtr;
        Vis16LevelsCache* maxAllowedVoltageCachePtr;
        Vis16LevelsCache* minAllowedVoltageCachePtr;
        // the information (task M1Ds) for the execute tasks
        ExecTaskInfoMap setVoltageInfoMap;
        ExecTaskInfoMap setCurrentInfoMap;

        // the information (task M1Ds) for the allowed tasks
        AllowedTaskInfoMap maxAllowedCurrentInfoMap;
        AllowedTaskInfoMap minAllowedCurrentInfoMap;
        AllowedTaskInfoMap maxAllowedVoltageInfoMap;
        AllowedTaskInfoMap minAllowedVoltageInfoMap;

        // task change bits
        int taskChangeBits;
        // Keep track of the validate status in this Device Setup. If validate fails, it will keep validating to produce error
        bool validateStatus;
        // used for returning a UTL_VOID FloatM1D when task does not exist
        FloatM1D defaultFloatM1D;
        // used for returning a UTL_VOID VIConnectModeM1D when task does not exist
        VIConnectModeM1D defaultConnectModeM1D;
        // this is used for returning an empty ExecTaskInfoMap when dss cannot be found
        ExecTaskInfoMap defaultExecTaskInfoMap;
        // this is used for returning an empty AllowedTaskInfoMap when dss cannot be found
        AllowedTaskInfoMap defaultAllowedTaskInfoMap;

        void initDataM1D(const utl_IPinML& iPins, int execTaskIdx, ExecTaskInfoMap & execTaskInfoMap);
        void initAllowedDataM1D(const utl_IPinML& iPins, int allowedTaskIdx, AllowedTaskInfoMap & allowedTaskInfoMap);
        void updateTaskChangeBits(const UTL_DeviceSetupTaskEnum & taskEnum);
        bool updateDataM1D(
            const PinML& pins, // pass in for report error message
            const utl_IPinML& iPins, // filtered iPins with the Vis16 hardware type
            const std::string & execTaskName, // pass in for report error message
            const int execTaskIdx,
            const TaskChangeBits execTaskChangeBit,
            const VI_FORCE_TYPE forceType,
            ExecTaskInfoMap & execTaskInfoMap);
        bool updateAllowedDataM1D(
            const PinML& pins, // pass in for report error message
            const utl_IPinML& iPins, // filtered iPins with the Vis16 hardware type
            const std::string & execTaskName, // pass in for report error message
            const int allowedTaskIdx,
            const TaskChangeBits allowedTaskChangeBit,
            const VI_FORCE_TYPE forceType,
            AllowedTaskInfoMap & allowedTaskInfoMap);
        const bool validateDataM1D(
            const PinML& pins, // pass in for report error message
            const utl_IPinML& iPins, // filtered iPins with the Vis16 hardware type
            int execTaskIdx,
            ExecTaskInfoMap & execTaskInfoMap,
            TaskChangeBits execTaskChangeBit,
            VI_FORCE_TYPE forceType) const;
        const bool validateAllowedDataM1D(
            const PinML& pins, // pass in for report error message
            const utl_IPinML& iPins, // filtered iPins with the Vis16 hardware type
            int allowedTaskIdx,
            AllowedTaskInfoMap & allowedTaskInfoMap,
            TaskChangeBits allowedTaskChangeBit,
            VI_FORCE_TYPE forceType) const;

        Vis16DeviceSetupCache(const Vis16DeviceSetupCache&);            // No copy constructor
        Vis16DeviceSetupCache& operator=(const Vis16DeviceSetupCache&); // No assignment operator
    };

    // Vis16DeviceSetupCacheManager

    class Vis16DeviceSetupCacheManager
    {
    private:
        std::map<uint64_t, Vis16DeviceSetupCache *> CacheMap;

        Vis16DeviceSetupCacheManager();
        virtual ~Vis16DeviceSetupCacheManager();

    public:
        static Vis16DeviceSetupCacheManager &Reference();

        bool addVis16DeviceSetupCache(const uint64_t uId, Vis16DeviceSetupCache* cachePtr);

        bool validateVis16DeviceSetupCache(const UTL_DeviceSetupStruct& dss);
        bool prepVis16DeviceSetupCache(const UTL_DeviceSetupStruct& dss);
        bool executeVis16DeviceSetupCache(const UTL_DeviceSetupStruct& dss);
        bool clearVis16DeviceSetupCache(const UTL_DeviceSetupStruct& dss);
        const ExecTaskInfoMap & getExecTaskInfoMap(const UTL_DeviceSetupStruct& dss, const UTL_DeviceSetupTaskEnum & taskEnum) const;
        const AllowedTaskInfoMap & getAllowedTaskInfoMap(const UTL_DeviceSetupStruct& dss, const UTL_DeviceSetupTaskEnum & taskEnum) const;
        bool getValidateStatus(const UTL_DeviceSetupStruct& dss) const;
        bool isTaskExist(const UTL_DeviceSetupStruct& dss, const UTL_DeviceSetupTaskEnum & taskEnum) const;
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
        void getAllowedDataPerSerializerLoop(
            const UTL_DeviceSetupStruct& dss,
            const utl_IPinML & iPins,
            const UTL_DeviceSetupTaskEnum & allowedTaskEnum,
            FloatM1D & maxAllowedM1D,
            FloatM1D & minAllowedM1D) const;
        void getConnectModePerSerializerLoop(const UTL_DeviceSetupStruct& dss, const utl_IPinML& iPins, VIConnectModeM1D & connectModeM1D) const;
        void setProperties(int MaxResources);

        // dump DeviceSetup cache object matching uniqueID (=9999 for all)
        void dump(const uint64_t uniqueID, int lvl = 0) const;

    private:
        Vis16DeviceSetupCacheManager(const Vis16DeviceSetupCacheManager&);            // No copy constructor
        Vis16DeviceSetupCacheManager& operator=(const Vis16DeviceSetupCacheManager&); // No assignment operator

        // this is used for returning a UTL_VOID FloatM1D when task does not exist
        FloatM1D defaultFloatM1D;
        // this is used for returning a UTL_VOID VIConnectModeM1D when task does not exist
        VIConnectModeM1D defaultConnectModeM1D;
        // this is used for returning an empty ExecTaskInfoMap when dss cannot be found
        ExecTaskInfoMap defaultExecTaskInfoMap;
        // this is used for returning an empty AllowedTaskInfoMap when dss cannot be found
        AllowedTaskInfoMap defaultAllowedTaskInfoMap;

        int maxResources;
        int    * supplyConnectModeCacheGlobalPtr;

};

    // VIS16_PR_DEVICE_SETUP

    class VIS16_PR_DEVICE_SETUP : public UTL_PROPERTY_STRUCT_PINML
    {
    public:
        VIS16_PR_DEVICE_SETUP(
            VI_PR propertyId,
            UTL_PROPERTY_DESCRIPTION usageFlags);
        void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
        void setProperties(int MaxResources);
        void initCriteria();
    private:
        void executeSetVoltage(Vis16DeviceSetupCacheManager & cacheMgr, const UTL_DeviceSetupStruct & dss);
        void executeSetCurrent(Vis16DeviceSetupCacheManager & cacheMgr, const UTL_DeviceSetupStruct & dss);
        void executeMaxAllowedCurrent(Vis16DeviceSetupCacheManager & cacheMgr, const UTL_DeviceSetupStruct & dss);
        void executeMinAllowedCurrent(Vis16DeviceSetupCacheManager & cacheMgr, const UTL_DeviceSetupStruct & dss);
        void executeMaxAllowedVoltage(Vis16DeviceSetupCacheManager & cacheMgr, const UTL_DeviceSetupStruct & dss);
        void executeMinAllowedVoltage(Vis16DeviceSetupCacheManager & cacheMgr, const UTL_DeviceSetupStruct & dss);

        void executeRemoveSupply(Vis16DeviceSetupCacheManager & cacheMgr, const UTL_DeviceSetupStruct & dss);
        bool isConnectModeChanged(const utl_IPinML& iPins, const VIConnectModeM1D & modeM1D, UTL::VI_CONNECT_MODE prevConnectMode);
        // use for debug property caches
#ifdef DEVICE_SETUP_DEBUG
        void printPropertyCache(const utl_IPinML& iPins, UTL_PROPERTY_ENUM_PM1D<UTL::VI_GATE_STATE> *prop, const std::string & desc) const;
        void printPropertyCache(const utl_IPinML& iPins, UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_PATH> *prop, const std::string & desc) const;
        void printPropertyCache(const utl_IPinML& iPins, UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_MODE> *prop, const std::string & desc) const;
        void printPropertyCache(const utl_IPinML& iPins, UTL_PROPERTY_ENUM_PM1D<UTL::VI_FORCE_TYPE> *prop, const std::string & desc) const;
        void printPropertyCache(const utl_IPinML& iPins, UTL_PROPERTY_FLOAT_PM1D *prop, const std::string & levelName, const std::string & desc) const;
#endif

        enum CRITERIA_ID
        {
            // common criteria
            CRITERIA_ID_PREV_GATE_STATE,
            CRITERIA_ID_PREV_CONNECT_PATH,
            CRITERIA_ID_PREV_FORCE_TYPE,
            CRITERIA_ID_PREV_CONNECT_MODE,
        };
        UTL_SERIALIZE_CRITERIA voltageCriteria;
        UTL_SERIALIZE_CRITERIA currentCriteria;

        enum CRITERIA_ID_CLAMP
        {
            CRITERIA_ID_FORCE_TYPE
        };
        UTL_SERIALIZE_CRITERIA clampCriteria;

        int maxResources;
    };

    static VIS16_PR_DEVICE_SETUP* PrDeviceSetup(NULL);

}; // end of name space

//--------------------------
// Vis16LevelsCache
//--------------------------

bool Vis16LevelsCache::validate(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task) const
{
    const BasicVar& bVar(task.Value);
    SV_TYPE theType(bVar.GetType());
    SV_CONFIG theConfig(bVar.GetConfig());
    if ((theType != SV_FLOAT) || ((theConfig != SV_SCALAR_S) && (theConfig != SV_SCALAR_M))) {
        std::ostringstream stm;
        stm << "VIS16: Invalid unison variable type detected. Expected Type: SV_FLOAT, Config: SC_SCALAR_S, SC_SCALAR_M for Task:" << task.CxtInfo << "\n"
            << "Value Type: " <<  theType << "\n"
            << "Value Config: " <<  theConfig << "\n";
        UTL_ReportError(UTL_ERR_TYPE_MISMATCH,
            stm.str().c_str(),
            task.Pins,
            NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return false;
    }

    const FloatM1D value(iPins.GetNumPins(), (theConfig == SV_SCALAR_S) ? FloatM(bVar.GetFloatS()) : bVar.GetFloatM());
    return prLevel->Validate(iPins, value);
}

void Vis16LevelsCache::updateCache(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task)
{
    const BasicVar& bVar(task.Value);
    utl_IPinMLIter pinItr;
    if (bVar.GetDataConfig() & SV_SCALAR_S) {
        const double scalarValue(((static_cast<const FloatM &>(bVar)).GetScalarValue()));
        const Core::Resource &rsrc(iPins.GetFilteredTesterBusResource());
        for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
            const int inst((*pinItr).GetInstance());
            // need to update cache since updateDataM1D is called during prepUpdate.
            // When updateDataM1D is called in execute, the data will be updated again with correct rtv data.
            // The resource and rtvResource will keep track on what cache to use
            valueCachePtr[inst] = scalarValue;
#ifdef DEVICE_SETUP_DEBUG
            std::cout << "Vis16LevelsCache::updateCache: inst=" << inst
                << ", valueCache=" <<  valueCachePtr[inst]
                << std::endl;
#endif
        }
        if (task.RtvFlag) {
            resource -= rsrc;
            rtvResource += rsrc;
        } else {
            resource += rsrc;
            rtvResource -= rsrc;
        }
    } else {
        const FloatM& value(bVar.GetFloatM());
        utl_IRFloatMIter ivalue(value, pinItr);
        for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
            const int inst((*pinItr).GetInstance());
            const Core::ResourceItem &rsrcItem(pinItr->GetTesterBusResourceItem());
            // need to update both caches since updateDataM1D is called during prepUpdate.
            // When updateDataM1D is called in execute, the data will be updated again with correct rtv data.
            // The resource and rtvResource will keep track on what cache to use
            valueCachePtr[inst] = *ivalue;
            if (task.RtvFlag) {
                resource -= rsrcItem;
                rtvResource += rsrcItem;
            } else {
                resource += rsrcItem;
                rtvResource -= rsrcItem;
            }
#ifdef DEVICE_SETUP_DEBUG
            std::cout << "Vis16LevelsCache::updateCache: inst=" << inst
                << ", valueCache=" <<  valueCachePtr[inst]
                << std::endl;
#endif
        }
    }
}

bool Vis16LevelsCache::updateRtvCache(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task)
{
    bool isCacheUpdated(false);
    const BasicVar& bVar(task.Value);
    utl_IPinMLIter pinItr;
    Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
    rsrc &= rtvResource;
    if (rsrc.any()) {
        if (bVar.GetDataConfig() & SV_SCALAR_S) {
            const double scalarValue(((static_cast<const FloatM &>(bVar)).GetScalarValue()));
            isCacheUpdated = true;
            for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
                const int inst((*pinItr).GetInstance());
                const LTXC::Core::ResourceItem &rsrcItem(pinItr->GetTesterBusResourceItem());
                if (rtvResource.contains(rsrcItem) == true) {
                    valueCachePtr[inst] = scalarValue;
#ifdef DEVICE_SETUP_DEBUG
                    std::cout << "Vis16LevelsCache::updateRtvCache: inst=" << inst
                        << ", valueCache=" <<  valueCachePtr[inst]
                        << std::endl;
#endif
                }
            }
        } else {
            const FloatM& value(bVar.GetFloatM());
            utl_IRFloatMIter ivalue(value, pinItr);
            for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
                const int inst((*pinItr).GetInstance());
                const LTXC::Core::ResourceItem &rsrcItem(pinItr->GetTesterBusResourceItem());
                if (rtvResource.contains(rsrcItem) == true) {
                    valueCachePtr[inst] = *ivalue;
                    isCacheUpdated = true;
#ifdef DEVICE_SETUP_DEBUG
                    std::cout << "Vis16LevelsCache::updateRtvCache: inst=" << inst
                        << ", valueCache=" <<  valueCachePtr[inst]
                        << std::endl;
#endif
                }
            }
        }
    }
    return isCacheUpdated;
}

bool Vis16LevelsCache::validateRtv(const UTL_DeviceSetupTask& task) const
{
    utl_IPinML iPins(UTL_GetInternalPinML(task.Pins));
    iPins.SetFilter(VI_VIS16_DRIVER::GetHardwareType());

    return validate(iPins, task);
}

void Vis16LevelsCache::dump(int lvl) const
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

    std::cout << Indent(lvl) << "RTV Cache: empty()=" << (rtvResource.empty() ? "true" : "false") << std::endl;
    std::cout << Indent(lvl) << "valueCache:";
    for (Core::RsrcItemIter itemItr(rtvResource); !itemItr.atEnd(); ++itemItr) {
        const utl_PinSRec & pinRec(utl_PinSRec::Lookup(itemItr.getResourceItem()));
        const int inst(pinRec.GetInstance());
        std::cout << " [" << inst << "]=" << valueCachePtr[inst];
    }
    std::cout << std::endl;
}

bool Vis16CurrentLevelCache::validate(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task) const
{
    const BasicVar& bVar(task.Value);
    SV_TYPE theType(bVar.GetType());
    SV_CONFIG theConfig(bVar.GetConfig());
    if ((theType != SV_FLOAT) || ((theConfig != SV_SCALAR_S) && (theConfig != SV_SCALAR_M))) {
        std::ostringstream stm;
        stm << "VIS16: Invalid unison variable type detected. Expected Type: SV_FLOAT, Config: SC_SCALAR_S, SC_SCALAR_M for Task:" << task.CxtInfo << "\n"
            << "Value Type: " <<  theType << "\n"
            << "Value Config: " <<  theConfig << "\n";
        UTL_ReportError(UTL_ERR_TYPE_MISMATCH,
            stm.str().c_str(),
            task.Pins,
            NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return false;
    }

    return true;
}

//--------------------------
// Vis16SupplyConnectMode
//--------------------------

bool Vis16SupplyConnectMode::validate(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task) const
{
    bool isPass(true);
    const BasicVar& bVar(task.Value);
    SV_TYPE theType(bVar.GetType());
    SV_CONFIG theConfig(bVar.GetConfig());
    if ((theType != SV_ENUM) || ((theConfig != SV_SCALAR_S) && (theConfig != SV_SCALAR_M))) {
        std::ostringstream stm;
        stm << "VIS16: Invalid unison variable type detected. Expected Type: SV_ENUM, Config: SC_SCALAR_S, SC_SCALAR_M for Task:" << task.CxtInfo << "\n"
            << "Value Type: " <<  theType << "\n"
            << "Value Config: " <<  theConfig << "\n";
        UTL_ReportError(UTL_ERR_TYPE_MISMATCH,
            stm.str().c_str(),
            task.Pins,
            NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return false;
    }

    if (bVar.GetDataConfig() & SV_SCALAR_S) {
        const DS_SupplyConnectMode connectMode((DS_SupplyConnectMode)(static_cast<const DSSupplyConnectModeM &>(bVar)).GetScalarValue());
        if (connectMode != DS_SupplyConnectMode::Local && connectMode != DS_SupplyConnectMode::Remote) {
            isPass = false;
            std::ostringstream stm;
            stm << "VIS16: The connect mode in the Device setup task must be either Remote or Local." << "\n"
                << "Unsupported connect mode(" <<  (int)connectMode << ") detected in " << task.CxtInfo << "\n";
            UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                stm.str().c_str(),
                task.Pins,
                NO_SITES, UTL_VOID, __FILE__, __LINE__);
        }
    } else {
        const DSSupplyConnectModeM& value(static_cast<const DSSupplyConnectModeM &>(bVar));
        utl_IPinMLIter pinItr;
        utl_IREnumMIter valueItr(value, pinItr);
        for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
            const DS_SupplyConnectMode connectMode(static_cast<const DS_SupplyConnectMode>(*valueItr));
            if (connectMode != DS_SupplyConnectMode::Local && connectMode != DS_SupplyConnectMode::Remote) {
                isPass = false;
                std::ostringstream stm;
                stm << "VIS16: The connect mode in the Device setup task must be either Remote or Local." << "\n"
                    << "Unsupported connect mode(" <<  (int)connectMode << ") detected in " << task.CxtInfo << "\n";
                UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                    stm.str().c_str(),
                    *pinItr,
                    UTL_VOID, __FILE__, __LINE__);
            }
        }
    }
    return isPass;
}

const VI_CONNECT_MODE Vis16SupplyConnectMode::convertEnum(const DS_SupplyConnectMode& connectMode) const
{
    switch (connectMode) {
        case DS_SupplyConnectMode::Local:
            return VI_MODE_LOCAL;
        case DS_SupplyConnectMode::Remote:
            return VI_MODE_REMOTE;
        default:
            return VI_MODE_REMOTE;
    }
}

void Vis16SupplyConnectMode::updateCache(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task)
{
    const BasicVar& bVar(task.Value);
    utl_IPinMLIter pinItr;
    if (bVar.GetDataConfig() & SV_SCALAR_S) {
        const DS_SupplyConnectMode scalarValue((DS_SupplyConnectMode)(static_cast<const DSSupplyConnectModeM &>(bVar)).GetScalarValue());
        const VI_CONNECT_MODE connectMode(convertEnum(scalarValue));
        const Core::Resource &rsrc(iPins.GetFilteredTesterBusResource());
        for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
            const int inst((*pinItr).GetInstance());
            valueCachePtr[inst] = connectMode;
#ifdef DEVICE_SETUP_DEBUG
            std::cout << "Vis16SupplyConnectMode::updateCache: inst=" << inst
                << ", connectMode=" <<  (valueCachePtr[inst] == VI_MODE_LOCAL ? "Local" : "Remote")
                << std::endl;
#endif
        }
        if (task.RtvFlag) {
            resource -= rsrc;
            rtvResource += rsrc;
        } else {
            resource += rsrc;
            rtvResource -= rsrc;
        }
    } else {
        const DSSupplyConnectModeM& value(static_cast<const DSSupplyConnectModeM &>(bVar));
        utl_IREnumMIter ivalue(value, pinItr);
        for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
            const int inst((*pinItr).GetInstance());
            const Core::ResourceItem &rsrcItem(pinItr->GetTesterBusResourceItem());
            valueCachePtr[inst] = convertEnum(static_cast<const DS_SupplyConnectMode>(*ivalue));
            if (task.RtvFlag) {
                resource -= rsrcItem;
                rtvResource += rsrcItem;
            }
            else {
                resource += rsrcItem;
                rtvResource -= rsrcItem;
            }
#ifdef DEVICE_SETUP_DEBUG
            std::cout << "Vis16SupplyConnectMode::updateCache: inst=" << inst
                << ", connectMode=" <<  (valueCachePtr[inst] == VI_MODE_LOCAL ? "Local" : "Remote")
                << std::endl;
#endif
        }
    }
}

bool Vis16SupplyConnectMode::updateRtvCache(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task)
{
    bool isCacheUpdated(false);
    const BasicVar& bVar(task.Value);
    utl_IPinMLIter pinItr;
    Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
    rsrc &= rtvResource;
    if (rsrc.any()) {
        if (bVar.GetDataConfig() & SV_SCALAR_S) {
            const DS_SupplyConnectMode scalarValue((DS_SupplyConnectMode)(static_cast<const DSSupplyConnectModeM &>(bVar)).GetScalarValue());
            const VI_CONNECT_MODE connectMode(convertEnum(scalarValue));
            for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
                const int inst((*pinItr).GetInstance());
                const LTXC::Core::ResourceItem &rsrcItem(pinItr->GetTesterBusResourceItem());
                if (rtvResource.contains(rsrcItem) == true) {
                    valueCachePtr[inst] = connectMode;
                    isCacheUpdated = true;
#ifdef DEVICE_SETUP_DEBUG
                    std::cout << "Vis16SupplyConnectMode::updateRtvCache: inst=" << inst
                        << ", connectMode=" <<  (valueCachePtr[inst] == VI_MODE_LOCAL ? "Local" : "Remote")
                        << std::endl;
#endif
                }
            }
        } else {
            const DSSupplyConnectModeM& value(static_cast<const DSSupplyConnectModeM &>(bVar));
            utl_IREnumMIter ivalue(value, pinItr);
            for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
                const int inst((*pinItr).GetInstance());
                const LTXC::Core::ResourceItem &rsrcItem(pinItr->GetTesterBusResourceItem());
                if (rtvResource.contains(rsrcItem) == true) {
                    valueCachePtr[inst] = convertEnum(static_cast<const DS_SupplyConnectMode>(*ivalue));
                    isCacheUpdated = true;
#ifdef DEVICE_SETUP_DEBUG
                    std::cout << "Vis16SupplyConnectMode::updateRtvCache: inst=" << inst
                        << ", connectMode=" <<  (valueCachePtr[inst] == VI_MODE_LOCAL ? "Local" : "Remote")
                        << std::endl;
#endif
                }
            }
        }
    }
    return isCacheUpdated;
}

bool Vis16SupplyConnectMode::validateRtv(const UTL_DeviceSetupTask& task) const
{
    utl_IPinML iPins(UTL_GetInternalPinML(task.Pins));
    iPins.SetFilter(VI_VIS16_DRIVER::GetHardwareType());

    return validate(iPins, task);
}

void Vis16SupplyConnectMode::updateGlobalCache(const utl_IPinML& iPins, const UTL_DeviceSetupTask& task)
{
    for (utl_IPinMLIter pinItr(iPins.Begin()); !pinItr.End() ; pinItr++) {
        const int inst((*pinItr).GetInstance());
        supplyConnectModeCacheGlobalPtr[inst] = valueCachePtr[inst];
    }
}

void Vis16SupplyConnectMode::dump(int lvl) const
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

    std::cout << Indent(lvl) << "RTV Cache: empty()=" << (rtvResource.empty() ? "true" : "false") << std::endl;
    std::cout << Indent(lvl) << "valueCache:";
    for (Core::RsrcItemIter itemItr(rtvResource); !itemItr.atEnd(); ++itemItr) {
        const utl_PinSRec & pinRec(utl_PinSRec::Lookup(itemItr.getResourceItem()));
        const int inst(pinRec.GetInstance());
        const VI_CONNECT_MODE connectMode(static_cast<VI_CONNECT_MODE>(valueCachePtr[inst]));
        std::cout << " [" << inst << "]=" << (connectMode == VI_MODE_LOCAL ? "Local" : "Remote");
    }
    std::cout << std::endl;
}

//--------------------------
// Vis16DevicSetupCache
//--------------------------

Vis16DeviceSetupCache::Vis16DeviceSetupCache(const uint64_t uId) :
    cacheUniqueID(uId),
    cacheGlobalTransactionCount(-1),
    supplyConnectModePtr(nullptr),
    hasRemoveSupply(false),
    maxResources(0),
    // SetVoltage
    setVoltageValueCachePtr(nullptr),
    setVoltageResolveValueCachePtr(nullptr),
    // MaxExpectedVoltage
    maxExpectedVoltageValueCachePtr(nullptr),
    maxExpectedVoltageResolveValueCachePtr(nullptr),
    // MaxAllowedCurrent
    maxAllowedCurrentValueCachePtr(nullptr),
    maxAllowedCurrentResolveValueCachePtr(nullptr),
    // MinAllowedCurrent
    minAllowedCurrentValueCachePtr(nullptr),
    minAllowedCurrentResolveValueCachePtr(nullptr),
    // SetCurrent
    setCurrentValueCachePtr(nullptr),
    setCurrentResolveValueCachePtr(nullptr),
    // MaxExpectedCurrent
    maxExpectedCurrentValueCachePtr(nullptr),
    maxExpectedCurrentResolveValueCachePtr(nullptr),
    // MaxAllowedVoltage
    maxAllowedVoltageValueCachePtr(nullptr),
    maxAllowedVoltageResolveValueCachePtr(nullptr),
    // MinAllowedVoltage
    minAllowedVoltageValueCachePtr(nullptr),
    minAllowedVoltageResolveValueCachePtr(nullptr),
    // SupplyConnectMode
    supplyConnectModeValueCachePtr(nullptr),
    supplyConnectModeResolveValueCachePtr(nullptr),
    // SupplyConnectMode global
    supplyConnectModeCacheGlobalPtr(nullptr),

    setVoltageCachePtr(nullptr),
    maxExpectedVoltageCachePtr(nullptr),
    maxAllowedCurrentCachePtr(nullptr),
    minAllowedCurrentCachePtr(nullptr),
    setCurrentCachePtr (nullptr),
    maxExpectedCurrentCachePtr(nullptr),
    maxAllowedVoltageCachePtr(nullptr),
    minAllowedVoltageCachePtr(nullptr),
    taskChangeBits(initBit),
    validateStatus(true),
    defaultFloatM1D(UTL_VOID),
    defaultConnectModeM1D(UTL_VOID)
{
}

Vis16DeviceSetupCache::~Vis16DeviceSetupCache()
{
    for (auto cache : valueCaches) {
        delete cache.second;
    }
    // SetVoltage
    if (setVoltageValueCachePtr)
        delete [] setVoltageValueCachePtr;
    if (setVoltageResolveValueCachePtr)
        delete [] setVoltageResolveValueCachePtr;
    // MaxExpectedVoltage
    if (maxExpectedVoltageValueCachePtr)
        delete [] maxExpectedVoltageValueCachePtr;
    if (maxExpectedVoltageResolveValueCachePtr)
        delete [] maxExpectedVoltageResolveValueCachePtr;
    // MaxAllowedCurrent
    if (maxAllowedCurrentValueCachePtr)
        delete [] maxAllowedCurrentValueCachePtr;
    if (maxAllowedCurrentResolveValueCachePtr)
        delete [] maxAllowedCurrentResolveValueCachePtr;
    // MaxAllowedCurrent
    if (minAllowedCurrentValueCachePtr)
        delete [] minAllowedCurrentValueCachePtr;
    if (minAllowedCurrentResolveValueCachePtr)
        delete [] minAllowedCurrentResolveValueCachePtr;
    // SetCurrent
    if (setCurrentValueCachePtr)
        delete [] setCurrentValueCachePtr;
    if (setCurrentResolveValueCachePtr)
        delete [] setCurrentResolveValueCachePtr;
    // MaxExepectedCurrent
    if (maxExpectedCurrentValueCachePtr)
        delete [] maxExpectedCurrentValueCachePtr;
    if (maxExpectedCurrentResolveValueCachePtr)
        delete [] maxExpectedCurrentResolveValueCachePtr;
    // MaxAllowedVoltage
    if (maxAllowedVoltageValueCachePtr)
        delete [] maxAllowedVoltageValueCachePtr;
    if (maxAllowedVoltageResolveValueCachePtr)
        delete [] maxAllowedVoltageResolveValueCachePtr;
    // MinAllowedVoltage
    if (minAllowedVoltageValueCachePtr)
        delete [] minAllowedVoltageValueCachePtr;
    if (minAllowedVoltageResolveValueCachePtr)
        delete [] minAllowedVoltageResolveValueCachePtr;
    // SupplyConnectMode
    if (supplyConnectModeValueCachePtr)
        delete [] supplyConnectModeValueCachePtr;
    if (supplyConnectModeResolveValueCachePtr)
        delete [] supplyConnectModeResolveValueCachePtr;
    if (supplyConnectModePtr)
        delete supplyConnectModePtr;
}

uint64_t Vis16DeviceSetupCache::getGlobalTransactionCount() const
{
    return cacheGlobalTransactionCount;
}

void Vis16DeviceSetupCache::setGlobalTransactionCount(uint64_t GlobalTransactionCount)
{
    cacheGlobalTransactionCount = GlobalTransactionCount;
}

bool Vis16DeviceSetupCache::validate(const UTL_DeviceSetupStruct& dss)
{
    if (getGlobalTransactionCount() == dss.GlobalTransactionCount && validateStatus)
        return true;

    // Iterate over the Tasks and process the ones which are for current driver
    int errCnt(0);
    switch (dss.Action) {
    case UTL_DeviceSetupTaskAction::PREP: {
        taskChangeBits = initBit;
        int setVoltageIdx(0);
        int changeVoltageIdx(0);
        int setCurrentIdx(0);
        int changeCurrentIdx(0);
        int maxAllowedCurrentIdx(0);
        int minAllowedCurrentIdx(0);
        int maxAllowedVoltageIdx(0);
        int minAllowedVoltageIdx(0);

        // validate SupplyConnectMode
        if (supplyConnectModePtr) {
             for (auto& taskIndex : supplyConnectModePtr->getTaskIndexList()) {
                 const uint64_t& transactionCount(supplyConnectModePtr->getTransactionCount(taskIndex));
                 const UTL_DeviceSetupTask& task(dss.Tasks[taskIndex]);
                 if (transactionCount != task.TransactionCount || !validateStatus) {
                     utl_IPinML iPins(UTL_GetInternalPinML(task.Pins));
                     iPins.SetFilter(VI_VIS16_DRIVER::GetHardwareType());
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
                    if (iPinsHwTypes.Contains(VI_VIS16_DRIVER::GetHardwareType())) {
                        iPins.SetFilter(VI_VIS16_DRIVER::GetHardwareType());
                        if (!supplyConnectModePtr)
                            supplyConnectModePtr = new Vis16SupplyConnectMode(
                                supplyConnectModeCacheGlobalPtr, maxResources, &supplyConnectModeValueCachePtr, &supplyConnectModeResolveValueCachePtr);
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
                        iPins.SetFilter(VI_VIS16_DRIVER::GetHardwareType());

                        // Need to stuff the PropertyManager in context before using it.
                        UTL_PROPERTY_MANAGER::StuffContext stuffer(propMgr, task.Pins);
                        const bool isPass(cache.second->validate(iPins, task));
                        errCnt += !isPass;
                        validateStatus &= isPass;
                        if (isPass) {
                            // init exec task data M1D
                            if (task.TaskEnum == UTL_DeviceSetupTaskEnum::SetVoltage)
                                initDataM1D(iPins, setVoltageIdx++, setVoltageInfoMap);
                            else if (task.TaskEnum == UTL_DeviceSetupTaskEnum::SetCurrent)
                                initDataM1D(iPins, setCurrentIdx++, setCurrentInfoMap);
                            // init allowed task data M1D
                            else if (task.TaskEnum == UTL_DeviceSetupTaskEnum::MaxAllowedCurrent)
                                initAllowedDataM1D(iPins, maxAllowedCurrentIdx++, maxAllowedCurrentInfoMap);
                            else if (task.TaskEnum == UTL_DeviceSetupTaskEnum::MinAllowedCurrent)
                                initAllowedDataM1D(iPins, minAllowedCurrentIdx++, minAllowedCurrentInfoMap);
                            else if (task.TaskEnum == UTL_DeviceSetupTaskEnum::MaxAllowedVoltage)
                                initAllowedDataM1D(iPins, maxAllowedVoltageIdx++, maxAllowedVoltageInfoMap);
                            else if (task.TaskEnum == UTL_DeviceSetupTaskEnum::MinAllowedVoltage)
                                initAllowedDataM1D(iPins, minAllowedVoltageIdx++, minAllowedVoltageInfoMap);
                        }
                    }

                    if (errCnt > ERROR_NUM)
                        return false;
                }
            }
            return errCnt == 0;
        }

        // A new Device setup is created.
        int taskIndex(0);
        for (auto it(dss.Tasks.begin()); it != dss.Tasks.end(); ++it, ++taskIndex) {
            if (errCnt > ERROR_NUM)
                return false;
            const UTL_DeviceSetupTask& task(*it);
            utl_IPinML iPins(UTL_GetInternalPinML(task.Pins));
            const utl_HWAttr& iPinsHwTypes(iPins.GetAllTypes());
            if (iPinsHwTypes.Contains(VI_VIS16_DRIVER::GetHardwareType())) {
                Vis16LevelsCache* cacher(nullptr);
                iPins.SetFilter(VI_VIS16_DRIVER::GetHardwareType());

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
                        else if (task.TaskEnum == UTL_DeviceSetupTaskEnum::SetCurrent)
                            initDataM1D(iPins, setCurrentIdx++, setCurrentInfoMap);
                        // init allowed task data M1D
                        else if (task.TaskEnum == UTL_DeviceSetupTaskEnum::MaxAllowedCurrent)
                            initAllowedDataM1D(iPins, maxAllowedCurrentIdx++, maxAllowedCurrentInfoMap);
                        else if (task.TaskEnum == UTL_DeviceSetupTaskEnum::MinAllowedCurrent)
                            initAllowedDataM1D(iPins, minAllowedCurrentIdx++, minAllowedCurrentInfoMap);
                        else if (task.TaskEnum == UTL_DeviceSetupTaskEnum::MaxAllowedVoltage)
                            initAllowedDataM1D(iPins, maxAllowedVoltageIdx++, maxAllowedVoltageInfoMap);
                        else if (task.TaskEnum == UTL_DeviceSetupTaskEnum::MinAllowedVoltage)
                            initAllowedDataM1D(iPins, minAllowedVoltageIdx++, minAllowedVoltageInfoMap);
                    }
                    cacher->addTaskProperty(taskIndex, -1, task.RtvFlag);
                } else {
                    switch (task.TaskEnum) {
                        case UTL_DeviceSetupTaskEnum::SetVoltage: 
                            setVoltageCachePtr = cacher = new Vis16LevelsCache(
                                prVForce, maxResources, &setVoltageValueCachePtr, &setVoltageResolveValueCachePtr);
                            initDataM1D(iPins, setVoltageIdx++, setVoltageInfoMap);
                            break;
                        case UTL_DeviceSetupTaskEnum::MaxExpectedVoltage:
                            maxExpectedVoltageCachePtr = cacher = new Vis16LevelsCache(
                                prVForceRange, maxResources, &maxExpectedVoltageValueCachePtr, &maxExpectedVoltageResolveValueCachePtr);
                            break;
                        case UTL_DeviceSetupTaskEnum::MaxAllowedCurrent:
                            maxAllowedCurrentCachePtr = cacher = new Vis16CurrentLevelCache(
                                prIClampMax, maxResources, &maxAllowedCurrentValueCachePtr, &maxAllowedCurrentResolveValueCachePtr);
                            initAllowedDataM1D(iPins, maxAllowedCurrentIdx++, maxAllowedCurrentInfoMap);
                            break;
                        case UTL_DeviceSetupTaskEnum::MinAllowedCurrent:
                            minAllowedCurrentCachePtr = cacher = new Vis16CurrentLevelCache(
                                prIClampMin, maxResources, &minAllowedCurrentValueCachePtr, &minAllowedCurrentResolveValueCachePtr);
                            initAllowedDataM1D(iPins, minAllowedCurrentIdx++, minAllowedCurrentInfoMap);
                            break;
                        case UTL_DeviceSetupTaskEnum::SetCurrent:
                            setCurrentCachePtr = cacher = new Vis16CurrentLevelCache(
                                prIForce, maxResources, &setCurrentValueCachePtr, &setCurrentResolveValueCachePtr);
                            initDataM1D(iPins, setCurrentIdx++, setCurrentInfoMap);
                            break;
                        case UTL_DeviceSetupTaskEnum::MaxExpectedCurrent:
                            maxExpectedCurrentCachePtr = cacher = new Vis16CurrentLevelCache(
                                prIForceRange, maxResources, &maxExpectedCurrentValueCachePtr, &maxExpectedCurrentResolveValueCachePtr);
                            break;
                        case UTL_DeviceSetupTaskEnum::MaxAllowedVoltage:
                            maxAllowedVoltageCachePtr = cacher = new Vis16LevelsCache(
                                prVClampMax, maxResources, &maxAllowedVoltageValueCachePtr, &maxAllowedVoltageResolveValueCachePtr);
                            initAllowedDataM1D(iPins, maxAllowedVoltageIdx++, maxAllowedVoltageInfoMap);
                            break;
                        case UTL_DeviceSetupTaskEnum::MinAllowedVoltage:
                            minAllowedVoltageCachePtr = cacher = new Vis16LevelsCache(
                                prVClampMin, maxResources, &minAllowedVoltageValueCachePtr, &minAllowedVoltageResolveValueCachePtr);
                            initAllowedDataM1D(iPins, minAllowedVoltageIdx++, minAllowedVoltageInfoMap);
                            break;
                        case UTL_DeviceSetupTaskEnum::SupplyConnectMode:
                            // do nothing here since it is already handled earlier
                            break;
                        case UTL_DeviceSetupTaskEnum::RemoveSupply:
                            hasRemoveSupply = true;
                            break;
                        default: 
                            std::ostringstream stm;
                            stm << "VIS16: " << task.CxtInfo << ": Invalid Device setup task detected.\n"
                                << "Task(" << static_cast<typename std::underlying_type<UTL_DeviceSetupTaskEnum>::type>(task.TaskEnum) << ") is not supported.";
                            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                stm.str().c_str(),
                                task.Pins,
                                NO_SITES, UTL_VOID, __FILE__, __LINE__);
                            validateStatus = false;
                            return false;
                    }

                    if (task.TaskEnum != UTL_DeviceSetupTaskEnum::SupplyConnectMode && task.TaskEnum != UTL_DeviceSetupTaskEnum::RemoveSupply) {
                        // Need to stuff the PropertyManager in context before using it.
                        UTL_PROPERTY_MANAGER::StuffContext stuffer(propMgr, task.Pins);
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

        if (setVoltageCachePtr || setCurrentCachePtr) {
            if (!supplyConnectModeResolveValueCachePtr) {
                supplyConnectModeResolveValueCachePtr = new int[maxResources];
                for (int i(0); i < maxResources; ++i)
                    supplyConnectModeResolveValueCachePtr[i] = VI_MODE_REMOTE_HIZ;
            }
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
            if (setCurrentCachePtr) {
                if (!maxExpectedCurrentResolveValueCachePtr) {
                    maxExpectedCurrentResolveValueCachePtr = new double[maxResources];
                    for (int i(0); i < maxResources; ++i)
                        maxExpectedCurrentResolveValueCachePtr[i] = MAXDOUBLE;
                }
                if (!maxAllowedVoltageResolveValueCachePtr) {
                    maxAllowedVoltageResolveValueCachePtr = new double[maxResources];
                    for (int i(0); i < maxResources; ++i)
                        maxAllowedVoltageResolveValueCachePtr[i] = MAXDOUBLE;
                }
                if (!minAllowedVoltageResolveValueCachePtr) {
                    minAllowedVoltageResolveValueCachePtr = new double[maxResources];
                    for (int i(0); i < maxResources; ++i)
                        minAllowedVoltageResolveValueCachePtr[i] = MAXDOUBLE;
                }
            }
        }
        if (maxAllowedCurrentCachePtr && !minAllowedCurrentCachePtr && !minAllowedCurrentResolveValueCachePtr) {
            minAllowedCurrentResolveValueCachePtr = new double[maxResources];
            for (int i(0); i < maxResources; ++i)
                minAllowedCurrentResolveValueCachePtr[i] = MAXDOUBLE;
        }
        if (minAllowedCurrentCachePtr && !maxAllowedCurrentCachePtr && !maxAllowedCurrentResolveValueCachePtr) {
            maxAllowedCurrentResolveValueCachePtr = new double[maxResources];
            for (int i(0); i < maxResources; ++i)
                maxAllowedCurrentResolveValueCachePtr[i] = MAXDOUBLE;
        }
        if (maxAllowedVoltageCachePtr && !minAllowedVoltageCachePtr && !minAllowedVoltageResolveValueCachePtr) {
            minAllowedVoltageResolveValueCachePtr = new double[maxResources];
            for (int i(0); i < maxResources; ++i)
                minAllowedVoltageResolveValueCachePtr[i] = MAXDOUBLE;
        }
        if (minAllowedVoltageCachePtr && !maxAllowedVoltageCachePtr && !maxAllowedVoltageResolveValueCachePtr) {
            maxAllowedVoltageResolveValueCachePtr = new double[maxResources];
            for (int i(0); i < maxResources; ++i)
                maxAllowedVoltageResolveValueCachePtr[i] = MAXDOUBLE;
        }

        return errCnt == 0;
    }
    case UTL_DeviceSetupTaskAction::EXECUTE:
    case UTL_DeviceSetupTaskAction::CLEAR:
    case UTL_DeviceSetupTaskAction::DUMP:
        return true;
    default:
        std::ostringstream stm;
        stm << ": Invalid Device setup task action detected.\n"
            << "Action(" << static_cast<typename std::underlying_type<UTL_DeviceSetupTaskAction>::type>(dss.Action) << ") is not supported.";
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
            stm.str().c_str(),
            NO_SITES, UTL_VOID, __FILE__, __LINE__);
        validateStatus = false;
        return false;
    }
}

bool Vis16DeviceSetupCache::validateRtv(const UTL_DeviceSetupStruct& dss)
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

bool Vis16DeviceSetupCache::prepUpdate(const UTL_DeviceSetupStruct& dss)
{
#ifdef DEVICE_SETUP_DEBUG
    std::cout << "Vis16DeviceSetupCache::prepUpdate: begin" << std::endl;
#endif
    bool isPass(true);
    const bool isGlobalTranCountChange(getGlobalTransactionCount() != dss.GlobalTransactionCount);
    // Check global transaction count and process only Tasks with updated transaction count
    // If validate fails, need to keep validating and reporting error until user fixes the input correctly.
    if (isGlobalTranCountChange || !validateStatus) {
        // initialize task change bits
        taskChangeBits = initBit;

        if (isGlobalTranCountChange) {
            // update cache for SupplyConnectMode
            if (supplyConnectModePtr) {
                for (int taskIndex : supplyConnectModePtr->getTaskIndexList()) {
                    const UTL_DeviceSetupTask& task(dss.Tasks[taskIndex]);
                    if ((task.TaskEnum == UTL_DeviceSetupTaskEnum::SupplyConnectMode) && (task.TransactionCount != supplyConnectModePtr->getTransactionCount(taskIndex))) {
                        utl_IPinML iPins(UTL_GetInternalPinML(task.Pins));
                        iPins.SetFilter(VI_VIS16_DRIVER::GetHardwareType());
                        supplyConnectModePtr->setTransactionCount(taskIndex, task.TransactionCount);
                        supplyConnectModePtr->updateCache(iPins, task);
                        updateTaskChangeBits(task.TaskEnum);
                        supplyConnectModePtr->updateGlobalCache(iPins, task);
#ifdef DEVICE_SETUP_DEBUG
                        printSupplyConnectMode(iPins, "Vis16DeviceSetupCache::prepUpdate: after calling updateGlobalCache");
#endif
                    }
                }
            }

            // update caches for levels
            for (auto& cache : valueCaches) {
                for (int taskIndex : cache.second->getTaskIndexList()) {
                    const UTL_DeviceSetupTask& task(dss.Tasks[taskIndex]);
                    if (task.TransactionCount != cache.second->getTransactionCount(taskIndex)) {
                        utl_IPinML iPins(UTL_GetInternalPinML(task.Pins));
                        iPins.SetFilter(VI_VIS16_DRIVER::GetHardwareType());
                        cache.second->setTransactionCount(taskIndex, task.TransactionCount);
                        cache.second->updateCache(iPins, task);
                        updateTaskChangeBits(task.TaskEnum);
                    }
                }
            }
        }
        const bool isTaskChange(taskChangeBits != initBit);
        // If validate fails, need to keep validating and reporting error until user fixes the input correctly.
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
                    iPins.SetFilter(VI_VIS16_DRIVER::GetHardwareType());

                    if (task.TaskEnum == UTL_DeviceSetupTaskEnum::SetVoltage) {
                        if (updateDataM1D(task.Pins, iPins, "SetVoltage", setVoltageIdx, setVoltageBit, VI_FORCE_V, setVoltageInfoMap))
                            isPass &= validateDataM1D(task.Pins, iPins, setVoltageIdx, setVoltageInfoMap, setVoltageBit, VI_FORCE_V);
                        else
                            isPass = false;
                        ++setVoltageIdx;
                    }
                    else if (task.TaskEnum == UTL_DeviceSetupTaskEnum::SetCurrent) {
                        if (updateDataM1D(task.Pins, iPins, "SetCurrent", setCurrentIdx, setCurrentBit, VI_FORCE_I, setCurrentInfoMap))
                            isPass &= validateDataM1D(task.Pins, iPins, setCurrentIdx, setCurrentInfoMap, setCurrentBit, VI_FORCE_I);
                        else
                            isPass = false;
                        ++setCurrentIdx;
                    }
                }
            }

            int maxAllowedCurrentIdx(0);
            int minAllowedCurrentIdx(0);
            int maxAllowedVoltageIdx(0);
            int minAllowedVoltageIdx(0);
            for (auto& cache : valueCaches) {
                for (int taskIndex : cache.second->getTaskIndexList()) {
                    const UTL_DeviceSetupTask& task(dss.Tasks[taskIndex]);
                    utl_IPinML iPins(UTL_GetInternalPinML(task.Pins));
                    iPins.SetFilter(VI_VIS16_DRIVER::GetHardwareType());

                    if (task.TaskEnum == UTL_DeviceSetupTaskEnum::MaxAllowedCurrent) {
                        if (updateAllowedDataM1D(task.Pins, iPins, "MaxAllowedCurrent", maxAllowedCurrentIdx, maxAllowedCurrentBit, VI_FORCE_V, maxAllowedCurrentInfoMap))
                            isPass &= validateAllowedDataM1D(task.Pins, iPins, maxAllowedCurrentIdx, maxAllowedCurrentInfoMap, maxAllowedCurrentBit, VI_FORCE_V);
                        else
                            isPass = false;
                        ++maxAllowedCurrentIdx;
                    } else if (task.TaskEnum == UTL_DeviceSetupTaskEnum::MinAllowedCurrent) {
                        if (updateAllowedDataM1D(task.Pins, iPins, "MinAllowedCurrent", minAllowedCurrentIdx, minAllowedCurrentBit, VI_FORCE_V, minAllowedCurrentInfoMap))
                            isPass &= validateAllowedDataM1D(task.Pins, iPins, minAllowedCurrentIdx, minAllowedCurrentInfoMap, minAllowedCurrentBit, VI_FORCE_V);
                        else
                            isPass = false;
                        ++minAllowedCurrentIdx;
                    } else if (task.TaskEnum == UTL_DeviceSetupTaskEnum::MaxAllowedVoltage) {
                        if (updateAllowedDataM1D(task.Pins, iPins, "MaxAllowedVoltage", maxAllowedVoltageIdx, maxAllowedVoltageBit, VI_FORCE_I, maxAllowedVoltageInfoMap))
                            isPass &= validateAllowedDataM1D(task.Pins, iPins, maxAllowedVoltageIdx, maxAllowedVoltageInfoMap, maxAllowedVoltageBit, VI_FORCE_I);
                        else
                            isPass = false;
                        ++maxAllowedVoltageIdx;
                    } else if (task.TaskEnum == UTL_DeviceSetupTaskEnum::MinAllowedVoltage) {
                        if (updateAllowedDataM1D(task.Pins, iPins, "MinAllowedVoltage", minAllowedVoltageIdx, minAllowedVoltageBit, VI_FORCE_I, minAllowedVoltageInfoMap))
                            isPass &= validateAllowedDataM1D(task.Pins, iPins, minAllowedVoltageIdx, minAllowedVoltageInfoMap, minAllowedVoltageBit, VI_FORCE_I);
                        else
                            isPass = false;
                        ++minAllowedVoltageIdx;
                    }
                }
            }
        }

        // update global transaction count
        setGlobalTransactionCount(dss.GlobalTransactionCount);
    }
    validateStatus = isPass;

#ifdef DEVICE_SETUP_DEBUG
    std::cout << "Vis16DeviceSetupCache::prepUpdate: end" << std::endl;
#endif

    return isPass;
}

bool Vis16DeviceSetupCache::executeUpdate(const UTL_DeviceSetupStruct& dss)
{
#ifdef DEVICE_SETUP_DEBUG
    std::cout << "Vis16DeviceSetupCache::executeUpdate: begin" << std::endl;
#endif
    bool isPass(true);
    // initialize task change bits
    taskChangeBits = initBit;

    // update unison rtv cache for supplyConnectModePtr
    if (supplyConnectModePtr) {
        for (int taskIndex : supplyConnectModePtr->getTaskIndexList()) {
            const UTL_DeviceSetupTask& task(dss.Tasks[taskIndex]);
            if (task.TaskEnum == UTL_DeviceSetupTaskEnum::SupplyConnectMode) {
                utl_IPinML iPins(UTL_GetInternalPinML(task.Pins));
                iPins.SetFilter(VI_VIS16_DRIVER::GetHardwareType());
                if (task.RtvFlag) {
                    if (supplyConnectModePtr->updateRtvCache(iPins, task))
                        updateTaskChangeBits(task.TaskEnum);
                }
                supplyConnectModePtr->updateGlobalCache(iPins, task);
#ifdef DEVICE_SETUP_DEBUG
                printSupplyConnectMode(iPins, "Vis16DeviceSetupCache::executeUpdate: after calling updateGlobalCache");
#endif
            }
        }
    }

    // update rtv cache for levels
    for (auto& cache : valueCaches) {
        for (int taskIndex : cache.second->getTaskIndexList()) {
            const UTL_DeviceSetupTask& task(dss.Tasks[taskIndex]);
            utl_IPinML iPins(UTL_GetInternalPinML(task.Pins));
            iPins.SetFilter(VI_VIS16_DRIVER::GetHardwareType());

            if (task.RtvFlag) {
                if (cache.second->updateRtvCache(iPins, task))
                    updateTaskChangeBits(task.TaskEnum);
            }
        }
    }

    const bool isTaskChange(taskChangeBits != initBit);
    // If validate fails, need to keep validating and reporting error until user fixes the input correctly.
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
                iPins.SetFilter(VI_VIS16_DRIVER::GetHardwareType());

                if (task.TaskEnum == UTL_DeviceSetupTaskEnum::SetVoltage) {
                    if (updateDataM1D(task.Pins, iPins, "SetVoltage", setVoltageIdx, setVoltageBit, VI_FORCE_V, setVoltageInfoMap))
                        isPass &= validateDataM1D(task.Pins, iPins, setVoltageIdx, setVoltageInfoMap, setVoltageBit, VI_FORCE_V);
                    else
                        isPass = false;
                    ++setVoltageIdx;
                }
                else if (task.TaskEnum == UTL_DeviceSetupTaskEnum::SetCurrent) {
                    if (updateDataM1D(task.Pins, iPins, "SetCurrent", setCurrentIdx, setCurrentBit, VI_FORCE_I, setCurrentInfoMap))
                        isPass &= validateDataM1D(task.Pins, iPins, setCurrentIdx, setCurrentInfoMap, setCurrentBit, VI_FORCE_I);
                    else
                        isPass = false;
                    ++setCurrentIdx;
                }
            }
        }

        int maxAllowedCurrentIdx(0);
        int minAllowedCurrentIdx(0);
        int maxAllowedVoltageIdx(0);
        int minAllowedVoltageIdx(0);
        for (auto& cache : valueCaches) {
            for (int taskIndex : cache.second->getTaskIndexList()) {
                const UTL_DeviceSetupTask& task(dss.Tasks[taskIndex]);
                utl_IPinML iPins(UTL_GetInternalPinML(task.Pins));
                iPins.SetFilter(VI_VIS16_DRIVER::GetHardwareType());

                if (task.TaskEnum == UTL_DeviceSetupTaskEnum::MaxAllowedCurrent) {
                    if (updateAllowedDataM1D(task.Pins, iPins, "MaxAllowedCurrent", maxAllowedCurrentIdx, maxAllowedCurrentBit, VI_FORCE_V, maxAllowedCurrentInfoMap))
                        isPass &= validateAllowedDataM1D(task.Pins, iPins, maxAllowedCurrentIdx, maxAllowedCurrentInfoMap, maxAllowedCurrentBit, VI_FORCE_V);
                    else
                        isPass = false;
                    ++maxAllowedCurrentIdx;
                } else if (task.TaskEnum == UTL_DeviceSetupTaskEnum::MinAllowedCurrent) {
                    if (updateAllowedDataM1D(task.Pins, iPins, "MinAllowedCurrent", minAllowedCurrentIdx, minAllowedCurrentBit, VI_FORCE_V, minAllowedCurrentInfoMap))
                        isPass &= validateAllowedDataM1D(task.Pins, iPins, minAllowedCurrentIdx, minAllowedCurrentInfoMap, minAllowedCurrentBit, VI_FORCE_V);
                    else
                        isPass = false;
                    ++minAllowedCurrentIdx;
               } else if (task.TaskEnum == UTL_DeviceSetupTaskEnum::MaxAllowedVoltage) {
                    if (updateAllowedDataM1D(task.Pins, iPins, "MaxAllowedVoltage", maxAllowedVoltageIdx, maxAllowedVoltageBit, VI_FORCE_I, maxAllowedVoltageInfoMap))
                        isPass &= validateAllowedDataM1D(task.Pins, iPins, maxAllowedVoltageIdx, maxAllowedVoltageInfoMap, maxAllowedVoltageBit, VI_FORCE_I);
                    else
                        isPass = false;
                    ++maxAllowedVoltageIdx;
               } else if (task.TaskEnum == UTL_DeviceSetupTaskEnum::MinAllowedVoltage) {
                    if (updateAllowedDataM1D(task.Pins, iPins, "MinAllowedVoltage", minAllowedVoltageIdx, minAllowedVoltageBit, VI_FORCE_I, minAllowedVoltageInfoMap))
                        isPass &= validateAllowedDataM1D(task.Pins, iPins, minAllowedVoltageIdx, minAllowedVoltageInfoMap, minAllowedVoltageBit, VI_FORCE_I);
                    else
                        isPass = false;
                    ++minAllowedVoltageIdx;
                }
            }
        }
    }
    validateStatus = isPass;

#ifdef DEVICE_SETUP_DEBUG
    std::cout << "Vis16DeviceSetupCache::executeUpdate: end" << std::endl;
#endif

    return isPass;
}

void Vis16DeviceSetupCache::dump(int lvl) const
{
    std::cout << Indent(lvl) << "Start of Vis16DeviceSetupCache::dump(this=" << this << ", lvl=" << lvl << ")" << std::endl;
    std::cout << Indent(lvl) << "    cacheUniqueID: " << cacheUniqueID << std::hex << " (0x" << cacheUniqueID << ")" << std::dec << std::endl;
    std::cout << Indent(lvl) << "    cacheGlobalTransactionCount: " << cacheGlobalTransactionCount << std::endl;
    std::cout << Indent(lvl) << "    valueCaches: size()=" << valueCaches.size() << "\n";
    int cacheIndex(0);
    for (auto& cache : valueCaches)
    {
        const int lvlForCache(lvl + 1);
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
    std::cout << Indent(lvl) << "End   of Vis16DeviceSetupCache::dump()" << std::endl;
}

const ExecTaskInfoMap & Vis16DeviceSetupCache::getExecTaskInfoMap(const UTL_DeviceSetupStruct& dss, const UTL_DeviceSetupTaskEnum & taskEnum) const
{
    if (dss.UniqueID == cacheUniqueID) {
        if (taskEnum == UTL_DeviceSetupTaskEnum::SetVoltage)
            return setVoltageInfoMap;
        else if (taskEnum == UTL_DeviceSetupTaskEnum::SetCurrent)
            return setCurrentInfoMap;
    }
    return defaultExecTaskInfoMap;
}

const AllowedTaskInfoMap & Vis16DeviceSetupCache::getAllowedTaskInfoMap(const UTL_DeviceSetupStruct& dss, const UTL_DeviceSetupTaskEnum & taskEnum) const
{
    if (dss.UniqueID == cacheUniqueID) {
        if (taskEnum == UTL_DeviceSetupTaskEnum::MaxAllowedCurrent)
            return maxAllowedCurrentInfoMap;
        else if (taskEnum == UTL_DeviceSetupTaskEnum::MinAllowedCurrent)
            return minAllowedCurrentInfoMap;
        else if (taskEnum == UTL_DeviceSetupTaskEnum::MaxAllowedVoltage)
            return maxAllowedVoltageInfoMap;
        else if (taskEnum == UTL_DeviceSetupTaskEnum::MinAllowedVoltage)
            return minAllowedVoltageInfoMap;
    }
    return defaultAllowedTaskInfoMap;
}

bool Vis16DeviceSetupCache::isTaskExist(const UTL_DeviceSetupStruct& dss, const UTL_DeviceSetupTaskEnum & taskEnum) const
{
    if (dss.UniqueID == cacheUniqueID) {
        if (taskEnum == UTL_DeviceSetupTaskEnum::SetVoltage)
            return (setVoltageCachePtr != nullptr);
        else if (taskEnum == UTL_DeviceSetupTaskEnum::MaxAllowedCurrent)
            return (maxAllowedCurrentCachePtr != nullptr);
        else if (taskEnum == UTL_DeviceSetupTaskEnum::MinAllowedCurrent)
            return (minAllowedCurrentCachePtr != nullptr);
        else if (taskEnum == UTL_DeviceSetupTaskEnum::SetCurrent)
            return (setCurrentCachePtr != nullptr);
        else if (taskEnum == UTL_DeviceSetupTaskEnum::MaxAllowedVoltage)
            return (maxAllowedVoltageCachePtr != nullptr);
        else if (taskEnum == UTL_DeviceSetupTaskEnum::MinAllowedVoltage)
            return (minAllowedVoltageCachePtr != nullptr);
        else if (taskEnum == UTL_DeviceSetupTaskEnum::RemoveSupply)
            return hasRemoveSupply;
    }
    return false;
}

void Vis16DeviceSetupCache::getDataPerSerializerLoop(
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
        const bool isSetCurrent(execTaskEnum == UTL_DeviceSetupTaskEnum::SetCurrent);
        const bool isVoltage(execTaskEnum == UTL_DeviceSetupTaskEnum::SetVoltage);
        UTL_PROPERTY_FLOAT_PM1D* prForceRange = isSetVoltage ? prVForceRange : prIForceRange;
        bool isUnisonCache(false);
        // ExecTask
        const double* execLevelResolveValueCachePtr(isSetVoltage ? setVoltageResolveValueCachePtr : setCurrentResolveValueCachePtr);
        // MaxExpectedVoltage/Current
        const double * maxExpectedLevelResolveValueCachePtr(isVoltage ? maxExpectedVoltageResolveValueCachePtr : maxExpectedCurrentResolveValueCachePtr);
        // MaxAllowedCurrent/Voltage
        const double * maxAllowedLevelResolveValueCachePtr(isVoltage ? maxAllowedCurrentResolveValueCachePtr : maxAllowedVoltageResolveValueCachePtr);
        // MinAllowedCurrent/Voltage
        const double * minAllowedLevelResolveValueCachePtr(isVoltage ? minAllowedCurrentResolveValueCachePtr : minAllowedVoltageResolveValueCachePtr);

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

            double & level(*levelItr);
            double & maxExpected(*maxExpectedItr);
            double & maxAllowed(*maxAllowedItr);
            double & minAllowed(*minAllowedItr);

            // level
            level = execLevelResolveValueCachePtr[inst];
            if (firstLevel == MAXDOUBLE)
                firstLevel = level;
            else if (firstLevel != level)
                isLevelScalar = false;


            *maxExpectedItr = maxExpectedLevelResolveValueCachePtr[inst];
            if (*maxExpectedItr == MAXDOUBLE or needRangeFromUnisonCache)
            {
                *maxExpectedItr = prForceRange->GetCache(inst);
            }
            if (firstMaxExpected == MAXDOUBLE) firstMaxExpected = *maxExpectedItr;
            else if (firstMaxExpected != *maxExpectedItr) isMaxExectedScalar = false;

            // max allowed level
            maxAllowed = maxAllowedLevelResolveValueCachePtr[inst];
            if (firstMaxAllowed == MAXDOUBLE)
                firstMaxAllowed = maxAllowed;
            else if (firstMaxAllowed != maxAllowed)
                isMaxAllowedScalar = false;

            // min allowed level
            minAllowed = minAllowedLevelResolveValueCachePtr[inst];
            if (firstMinAllowed == MAXDOUBLE)
                firstMinAllowed = minAllowed;
            else if (firstMinAllowed != minAllowed)
                isMinAllowedScalar = false;

#ifdef DEVICE_SETUP_DEBUG 
            std::cout << "Vis16DeviceSetupCache::getDataPerSerializerLoop: inst=" << inst
                << ", force=" << level
                << ", range=" << maxExpected
                << ", maxClamp=" << maxAllowed
                << ", minClamp=" << minAllowed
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
void Vis16DeviceSetupCache::getDataPerSerializerLoop(
    const UTL_DeviceSetupStruct& dss,
    const utl_IPinML & iPins,
    const UTL_DeviceSetupTaskEnum & execTaskEnum,
    FloatM1D & execLevelM1D,
    FloatM1D & maxExpectedLevelM1D,
    bool needRangeFromUnisonCache) const
{
    if (dss.UniqueID == cacheUniqueID) {
        const bool isSetVoltage(execTaskEnum == UTL_DeviceSetupTaskEnum::SetVoltage);
        const bool isSetCurrent(execTaskEnum == UTL_DeviceSetupTaskEnum::SetCurrent);
        const bool isVoltage(execTaskEnum == UTL_DeviceSetupTaskEnum::SetVoltage);

        UTL_PROPERTY_FLOAT_PM1D* prForceRange =  isSetVoltage ? prVForceRange : prIForceRange;
        bool isUnisonCache(false);
        // ExecTask
        const double* execLevelResolveValueCachePtr(isSetVoltage ? setVoltageResolveValueCachePtr : setCurrentResolveValueCachePtr );
        // MaxExpectedVoltage/Current
        const double * maxExpectedLevelResolveValueCachePtr(isVoltage ? maxExpectedVoltageResolveValueCachePtr : maxExpectedCurrentResolveValueCachePtr);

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
            double & level(*levelItr);
            double & maxExpected(*maxExpectedItr);

            // level
            level = execLevelResolveValueCachePtr[inst];
            if (firstLevel == MAXDOUBLE)
                firstLevel = level;
            else if (firstLevel != level)
                isLevelScalar = false;

            *maxExpectedItr = maxExpectedLevelResolveValueCachePtr[inst];
            if (*maxExpectedItr == MAXDOUBLE or needRangeFromUnisonCache)
            {
                *maxExpectedItr = prForceRange->GetCache(inst);
            }
            if (firstMaxExpected == MAXDOUBLE) firstMaxExpected = *maxExpectedItr;
            else if (firstMaxExpected != *maxExpectedItr) isMaxExectedScalar = false;

#ifdef DEVICE_SETUP_DEBUG 
            std::cout << "Vis16DeviceSetupCache::getDataPerSerializerLoop: inst=" << inst
                << ", force=" << level
                << ", range=" << maxExpected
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

void Vis16DeviceSetupCache::getAllowedDataPerSerializerLoop(
    const UTL_DeviceSetupStruct& dss,
    const utl_IPinML & iPins,
    const UTL_DeviceSetupTaskEnum & allowedTaskEnum,
    FloatM1D & maxAllowedM1D,
    FloatM1D & minAllowedM1D) const
{
    if (dss.UniqueID == cacheUniqueID) {
        const bool isVoltage(allowedTaskEnum == UTL_DeviceSetupTaskEnum::MaxAllowedCurrent || allowedTaskEnum == UTL_DeviceSetupTaskEnum::MinAllowedCurrent);

        // MaxAllowedCurrent/Voltage
        const double * maxAllowedLevelResolveValueCachePtr(isVoltage ? maxAllowedCurrentResolveValueCachePtr : maxAllowedVoltageResolveValueCachePtr);
        // MinAllowedCurrent/Voltage
        const double * minAllowedLevelResolveValueCachePtr(isVoltage ? minAllowedCurrentResolveValueCachePtr : minAllowedVoltageResolveValueCachePtr);

        utl_IPinMLIter pinItr;

        // max allowed level
        double firstMaxAllowed(MAXDOUBLE);
        bool isMaxAllowedScalar(true);
        utl_IRWFloatM1DIter maxAllowedItr(maxAllowedM1D, pinItr);

        // min allowed level
        double firstMinAllowed(MAXDOUBLE);
        bool isMinAllowedScalar(true);
        utl_IRWFloatM1DIter minAllowedItr(minAllowedM1D, pinItr);

        for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
            const int inst((*pinItr).GetInstance());
            double & maxAllowed(*maxAllowedItr);
            double & minAllowed(*minAllowedItr);

            // max allowed level
            maxAllowed = maxAllowedLevelResolveValueCachePtr[inst];
            if (firstMaxAllowed == MAXDOUBLE)
                firstMaxAllowed = maxAllowed;
            else if (firstMaxAllowed != maxAllowed)
                isMaxAllowedScalar = false;

            // min allowed  level
            minAllowed = minAllowedLevelResolveValueCachePtr[inst];
            if (firstMinAllowed == MAXDOUBLE)
                firstMinAllowed = minAllowed;
            else if (firstMinAllowed != minAllowed)
                isMinAllowedScalar = false;

#ifdef DEVICE_SETUP_DEBUG 
            std::cout << "Vis16DeviceSetupCache::getAllowedDataPerSerializerLoop: inst=" << inst
                << ", maxAllowed=" << maxAllowed
                << ", minAllowed=" << minAllowed
                << std::endl;
#endif
        }

        if (isMaxAllowedScalar)
            maxAllowedM1D = firstMaxAllowed;
        if (isMinAllowedScalar)
            minAllowedM1D = firstMinAllowed;
    }
}

void Vis16DeviceSetupCache::getConnectModePerSerializerLoop(const UTL_DeviceSetupStruct& dss, const utl_IPinML& iPins, VIConnectModeM1D & connectModeM1D) const
{
    if (dss.UniqueID == cacheUniqueID) {
        utl_IPinMLIter pinItr;
        VI_CONNECT_MODE firstConnectMode(VI_MODE_REMOTE_HIZ); // initialize to an unsupported connect mode for Vis16
        bool isConnectModeScalar(true);
        utl_IRWEnumM1DIter connectModeItr(connectModeM1D, pinItr);

        for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
            const int inst((*pinItr).GetInstance());
            int & connectMode(*connectModeItr);

            connectMode = supplyConnectModeResolveValueCachePtr[inst];
            if (firstConnectMode == VI_MODE_REMOTE_HIZ)
                firstConnectMode = static_cast<VI_CONNECT_MODE>(connectMode);
            else if (firstConnectMode != connectMode)
                isConnectModeScalar = false;

#ifdef DEVICE_SETUP_DEBUG
            std::cout << "Vis16DeviceSetupCache::getConnectModePerSerializerLoop: inst=" << (*pinItr).GetInstance() 
                << ", connectModeItr=" << (connectMode == VI_MODE_LOCAL ? "Local" : "Remote")
                << std::endl;
#endif
        }

        if (isConnectModeScalar)
            connectModeM1D = firstConnectMode;
    }
}

#ifdef DEVICE_SETUP_DEBUG
void Vis16DeviceSetupCache::printSupplyConnectMode(const utl_IPinML& iPins, const std::string & desc) const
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

void Vis16DeviceSetupCache::setProperties(int *SupplyConnectModeCacheGlobalPtr, int MaxResources)
{
    supplyConnectModeCacheGlobalPtr = SupplyConnectModeCacheGlobalPtr;
    maxResources = MaxResources;
}

void Vis16DeviceSetupCache::initDataM1D(const utl_IPinML& iPins, int execTaskIdx, ExecTaskInfoMap & execTaskInfoMap)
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

void Vis16DeviceSetupCache::initAllowedDataM1D(const utl_IPinML& iPins, int allowedTaskIdx, AllowedTaskInfoMap & allowedTaskInfoMap)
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

void Vis16DeviceSetupCache::updateTaskChangeBits(const UTL_DeviceSetupTaskEnum & taskEnum)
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
    case UTL_DeviceSetupTaskEnum::SetCurrent:
        taskChangeBits |= setCurrentBit;
        break;
    case UTL_DeviceSetupTaskEnum::MaxExpectedCurrent:
        taskChangeBits |= maxExpectedCurrentBit;
        break;
    case UTL_DeviceSetupTaskEnum::MaxAllowedVoltage:
        taskChangeBits |= maxAllowedVoltageBit;
        break;
    case UTL_DeviceSetupTaskEnum::MinAllowedVoltage:
        taskChangeBits |= minAllowedVoltageBit;
        break;
    case UTL_DeviceSetupTaskEnum::SupplyConnectMode:
        taskChangeBits |= supplyConnectModeBit;
        break;
    default:
        break;
    }
}

bool Vis16DeviceSetupCache::updateDataM1D(
    const PinML& pins, // pass in for report error message
    const utl_IPinML& iPins, // filtered iPins with the Vis16 hardware type
    const std::string & execTaskName, // pass in for report error message
    const int execTaskIdx,
    const TaskChangeBits execTaskChangeBit,
    const VI_FORCE_TYPE forceType,
    ExecTaskInfoMap & execTaskInfoMap)
{
#ifdef DEVICE_SETUP_DEBUG
    std::cout << "Vis16DeviceSetupCache::updateDataM1D: begin" << std::endl;
#endif
    const int helperTaskChangeBits(
        forceType == VI_FORCE_V ? (maxExpectedVoltageBit | maxAllowedCurrentBit | minAllowedCurrentBit) : (maxExpectedCurrentBit | maxAllowedVoltageBit | minAllowedVoltageBit));
    if (taskChangeBits & (execTaskChangeBit | helperTaskChangeBits | supplyConnectModeBit)) {
        ExecTaskInfoMap::iterator execTaskInfoItr(execTaskInfoMap.find(execTaskIdx));
        ExecTaskInfo& execTaskInfo(execTaskInfoItr->second);

        // ExecTask
        const Vis16LevelsCache* execLevelCachePtr(execTaskChangeBit == setVoltageBit ? setVoltageCachePtr : setCurrentCachePtr);
        const double* execLevelValueCachePtr(execTaskChangeBit == setVoltageBit ? setVoltageValueCachePtr : setCurrentValueCachePtr);
        double* execLevelResolveValueCachePtr(execTaskChangeBit == setVoltageBit ? setVoltageResolveValueCachePtr :  setCurrentResolveValueCachePtr);

        const bool isVoltage(forceType == VI_FORCE_V);

        // MaxExpectedVoltage/Current
        Vis16LevelsCache* maxExpectedLevelCachePtr(isVoltage ? maxExpectedVoltageCachePtr : maxExpectedCurrentCachePtr);
        const double * maxExpectedLevelValueCachePtr(isVoltage ? maxExpectedVoltageValueCachePtr : maxExpectedCurrentValueCachePtr);
        double * maxExpectedLevelResolveValueCachePtr(isVoltage ? maxExpectedVoltageResolveValueCachePtr : maxExpectedCurrentResolveValueCachePtr);
        // MaxAllowedCurrent/Voltage
        Vis16LevelsCache* maxAllowedLevelCachePtr(isVoltage ? maxAllowedCurrentCachePtr : maxAllowedVoltageCachePtr);
        const double * maxAllowedLevelValueCachePtr(isVoltage ? maxAllowedCurrentValueCachePtr : maxAllowedVoltageValueCachePtr);
        double * maxAllowedLevelResolveValueCachePtr(isVoltage ? maxAllowedCurrentResolveValueCachePtr : maxAllowedVoltageResolveValueCachePtr);
        // MinAllowedCurrent/Voltage
        Vis16LevelsCache* minAllowedLevelCachePtr(isVoltage ? minAllowedCurrentCachePtr : minAllowedVoltageCachePtr);
        const double * minAllowedLevelValueCachePtr(isVoltage ? minAllowedCurrentValueCachePtr : minAllowedVoltageValueCachePtr);
        double * minAllowedLevelResolveValueCachePtr(isVoltage ? minAllowedCurrentResolveValueCachePtr : minAllowedVoltageResolveValueCachePtr);

        execTaskInfo.maxExpectedRsrc = iPins.GetFilteredTesterBusResource();
        utl_IPinMLIter pinItr;

        // supply connect mode
        VI_CONNECT_MODE firstConnectMode(VI_MODE_REMOTE_HIZ); // initialize to an unsupported connect mode for Vis16
        bool isConnectModeScalar(true);
        utl_IRWEnumM1DIter connectModeItr(execTaskInfo.connectModeM1D, pinItr);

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
        for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
            const int inst((*pinItr).GetInstance());
            const LTXC::Core::ResourceItem &rsrcItem(pinItr->GetTesterBusResourceItem());
            int & connectMode(*connectModeItr);
            double & level(*levelItr);
            double & maxExpected(*maxExpectedItr);
            double & maxAllowed(*maxAllowedItr);
            double & minAllowed(*minAllowedItr);

            // supply connect mode
            if (supplyConnectModePtr)
                connectMode =  supplyConnectModeValueCachePtr[inst];
            if (connectMode == VI_MODE_REMOTE_HIZ) {
                const VI_CONNECT_MODE& cacheData(static_cast<VI_CONNECT_MODE>(supplyConnectModeCacheGlobalPtr[inst]));
                connectMode = (cacheData != VI_MODE_REMOTE_HIZ ? cacheData : VI_MODE_REMOTE);
            }
            // Since ChangeVoltage or ChangeCurrent doesn't use the SupplyConnectMode and this resolved cache is not allocated, skip this update
            if (supplyConnectModeResolveValueCachePtr) 
                supplyConnectModeResolveValueCachePtr[inst] = connectMode; // update resolved cache to be used for getConnectModePerSerializerLoop()
            if (firstConnectMode == VI_MODE_REMOTE_HIZ)
                firstConnectMode = static_cast<VI_CONNECT_MODE>(connectMode);
            else if (firstConnectMode != connectMode)
                isConnectModeScalar = false;

            // level
            // The level value is always provided with the level task per given pin
            if (execLevelCachePtr)
                level = execLevelValueCachePtr[inst];
            execLevelResolveValueCachePtr[inst] = level; // update resolved cache to be used for getDataPerSerializerLoop()
            if (firstLevel == MAXDOUBLE)
                firstLevel = level;
            else if (firstLevel != level)
                isLevelScalar = false;

            // max expected level
            if (maxExpectedLevelCachePtr)
                maxExpected = maxExpectedLevelValueCachePtr[inst];

            if (maxExpected == MAXDOUBLE)
            {
                if (execTaskChangeBit == setVoltageBit) maxExpected = PinTypeConstraintsCache::getInstance()->getMaxVoltage(*pinItr);
                if (execTaskChangeBit == setCurrentBit) maxExpected = PinTypeConstraintsCache::getInstance()->getMaxCurrent(*pinItr);
            }

            maxExpectedLevelResolveValueCachePtr[inst] = maxExpected;
            if (maxExpected == MAXDOUBLE)
            {
                isAnyInvalidMaxExpectedValue = true;
            }

            // get max allowed level
            if (maxAllowedLevelCachePtr)
                maxAllowed = maxAllowedLevelValueCachePtr[inst];
            // get min allowed level
            if (minAllowedLevelCachePtr)
                minAllowed = minAllowedLevelValueCachePtr[inst];

            if (maxAllowed == MAXDOUBLE and minAllowed != MAXDOUBLE) maxAllowed = minAllowed;
            if (maxAllowed != MAXDOUBLE and minAllowed == MAXDOUBLE) minAllowed = maxAllowed;

            if (execTaskChangeBit == setVoltageBit)
            {
                if (maxAllowed == MAXDOUBLE) maxAllowed = PinTypeConstraintsCache::getInstance()->getMaxCurrent(*pinItr);
                if (minAllowed == MAXDOUBLE) minAllowed = PinTypeConstraintsCache::getInstance()->getMinCurrent(*pinItr);

                if (maxAllowed == MAXDOUBLE and minAllowed != MAXDOUBLE) maxAllowed = minAllowed;
                if (maxAllowed != MAXDOUBLE and minAllowed == MAXDOUBLE) minAllowed = maxAllowed;

                if (maxAllowed == MAXDOUBLE and minAllowed == MAXDOUBLE) isAnyInvalidAllowedValue = true;

                if (maxAllowed != MAXDOUBLE) maxAllowed = +fabs(maxAllowed);
                if (minAllowed != MAXDOUBLE) minAllowed = -fabs(minAllowed);
            }

            if (execTaskChangeBit == setCurrentBit)
            {
                if (maxAllowed == MAXDOUBLE) maxAllowed = PinTypeConstraintsCache::getInstance()->getMaxVoltage(*pinItr);
                if (minAllowed == MAXDOUBLE) minAllowed = PinTypeConstraintsCache::getInstance()->getMinVoltage(*pinItr);

                if (maxAllowed == MAXDOUBLE and minAllowed != MAXDOUBLE) maxAllowed = minAllowed;
                if (maxAllowed != MAXDOUBLE and minAllowed == MAXDOUBLE) minAllowed = maxAllowed;

                if (maxAllowed == MAXDOUBLE) isAnyInvalidAllowedValue = true;
                if (minAllowed == MAXDOUBLE) isAnyInvalidAllowedValue = true;

                if (maxAllowed != MAXDOUBLE) maxAllowed = +fabs(maxAllowed);
                if (minAllowed != MAXDOUBLE) minAllowed = -fabs(minAllowed);
            }
            maxAllowedLevelResolveValueCachePtr[inst] = maxAllowed;    // update resolved cache to be used for getDataPerSerializerLoop()
            minAllowedLevelResolveValueCachePtr[inst] = minAllowed;    // update resolved cache to be used for getDataPerSerializerLoop()
            if (maxAllowed != MAXDOUBLE || minAllowed != MAXDOUBLE)  execTaskInfo.allowedRsrc += rsrcItem;

#ifdef DEVICE_SETUP_DEBUG
            std::cout << "Vis16DeviceSetupCache::updateDataM1D: inst=" << inst
                << ", execTaskIdx=" << execTaskIdx
                << ", connectMode=" << (connectMode == VI_MODE_LOCAL ? "Local" : "Remote")
                << ", level=" << (level)
                << ", maxExpected=" << maxExpected
                << ", maxAllowed=" << maxAllowed
                << ", minAllowed=" << minAllowed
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
    std::cout << "Vis16DeviceSetupCache::updateDataM1D: end" << std::endl;
#endif

    return true;
}

bool Vis16DeviceSetupCache::updateAllowedDataM1D(
    const PinML& pins, // pass in for report error message
    const utl_IPinML& iPins, // filtered iPins with the Vis16 hardware type
    const std::string & allowedTaskName, // pass in for report error message
    const int allowedTaskIdx,
    const TaskChangeBits allowedTaskChangeBit,
    const VI_FORCE_TYPE forceType,
    AllowedTaskInfoMap & allowedTaskInfoMap)
{
#ifdef DEVICE_SETUP_DEBUG
    std::cout << "Vis16DeviceSetupCache::updateAllowedDataM1D: begin" << std::endl;
#endif
    const int helperTaskChangeBits(
        forceType == VI_FORCE_V ? (setVoltageBit | maxAllowedCurrentBit | minAllowedCurrentBit) : (setCurrentBit | maxAllowedVoltageBit | minAllowedVoltageBit));
    if (taskChangeBits & helperTaskChangeBits) {
        AllowedTaskInfoMap::iterator allowedTaskInfoItr(allowedTaskInfoMap.find(allowedTaskIdx));
        AllowedTaskInfo& allowedTaskInfo(allowedTaskInfoItr->second);

        const bool isVoltage(forceType == VI_FORCE_V);
        const double* applyLevelResolveValueCachePtr(isVoltage ? setVoltageResolveValueCachePtr : setCurrentResolveValueCachePtr);
        // MaxAllowedCurrent/Voltage
        const Vis16LevelsCache* maxAllowedLevelCachePtr(isVoltage ? maxAllowedCurrentCachePtr : maxAllowedVoltageCachePtr);
        const double * maxAllowedLevelValueCachePtr(isVoltage ? maxAllowedCurrentValueCachePtr : maxAllowedVoltageValueCachePtr);
        double * maxAllowedLevelResolveValueCachePtr(isVoltage ? maxAllowedCurrentResolveValueCachePtr : maxAllowedVoltageResolveValueCachePtr);
        // MinAllowedCurrent/Voltage
        const Vis16LevelsCache* minAllowedLevelCachePtr(isVoltage ? minAllowedCurrentCachePtr : minAllowedVoltageCachePtr);
        const double * minAllowedLevelValueCachePtr(isVoltage ? minAllowedCurrentValueCachePtr : minAllowedVoltageValueCachePtr);
        double * minAllowedLevelResolveValueCachePtr(isVoltage ? minAllowedCurrentResolveValueCachePtr : minAllowedVoltageResolveValueCachePtr);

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

            double & maxAllowed(*maxAllowedItr);
            double & minAllowed(*minAllowedItr);

            const LTXC::Core::ResourceItem &rsrcItem(pinItr->GetTesterBusResourceItem());
            double applyLevel(applyLevelResolveValueCachePtr ? applyLevelResolveValueCachePtr[inst] : MAXDOUBLE);

            maxAllowed = (maxAllowedLevelResolveValueCachePtr ? maxAllowedLevelResolveValueCachePtr[inst] : MAXDOUBLE);
            minAllowed = (minAllowedLevelResolveValueCachePtr ? minAllowedLevelResolveValueCachePtr[inst] : MAXDOUBLE);

            if (maxAllowed == MAXDOUBLE && maxAllowedLevelCachePtr)
                maxAllowed = maxAllowedLevelValueCachePtr[inst];
            if (minAllowed == MAXDOUBLE && minAllowedLevelCachePtr)
                minAllowed = minAllowedLevelValueCachePtr[inst];

            if (allowedTaskChangeBit == maxAllowedCurrentBit || allowedTaskChangeBit == maxAllowedVoltageBit) { // max allowed current or voltage
                if (applyLevel != MAXDOUBLE)
                    allowedTaskInfo.rsrc -= rsrcItem;
            } else { // min allowed current or voltage
                if (applyLevel != MAXDOUBLE || maxAllowed != MAXDOUBLE)
                    allowedTaskInfo.rsrc -= rsrcItem;
            }

            // resolve max allowed level
            if (maxAllowed == MAXDOUBLE && minAllowed != MAXDOUBLE)
                maxAllowed = -minAllowed;
            if (maxAllowed == MAXDOUBLE) {
                const std::string allowedTypeStr(allowedTaskChangeBit == maxAllowedCurrentBit || allowedTaskChangeBit == minAllowedCurrentBit ? "Current" : "Voltage");
                std::ostringstream stm;
                stm << "VIS16: The Max/MinAllowed" << allowedTypeStr  << " must be provided with the allowed task (" << allowedTaskName << ")."<< "\n";
                UTL_ReportError(UTL_ERR_INSUFFICIENT_DATA,
                    stm.str().c_str(),
                    *pinItr,
                    UTL_VOID, __FILE__, __LINE__);
                return false;
            }
            maxAllowedLevelResolveValueCachePtr[inst] = maxAllowed;

            // resolve min allowed level
            if (minAllowed == MAXDOUBLE && maxAllowed != MAXDOUBLE)
                minAllowed = -maxAllowed;
            if (minAllowed == MAXDOUBLE) {
                const std::string allowedTypeStr(allowedTaskChangeBit == maxAllowedCurrentBit || allowedTaskChangeBit == minAllowedCurrentBit ? "Current" : "Voltage");
                std::ostringstream stm;
                stm << "VIS16: The Max/MinAllowed" << allowedTypeStr  << " must be provided with the allowed task (" << allowedTaskName << ")."<< "\n";
                UTL_ReportError(UTL_ERR_INSUFFICIENT_DATA,
                    stm.str().c_str(),
                    *pinItr,
                    UTL_VOID, __FILE__, __LINE__);
                return false;
            }
            minAllowedLevelResolveValueCachePtr[inst] = minAllowed;

            // max allowed level
            if (firstMaxAllowed == MAXDOUBLE)
                firstMaxAllowed = maxAllowed;
            else if (firstMaxAllowed != maxAllowed)
                isMaxAllowedScalar = false;

            // min allowed level
            if (firstMinAllowed == MAXDOUBLE)
                firstMinAllowed = minAllowed;
            else if (firstMinAllowed != minAllowed)
                isMinAllowedScalar = false;

#ifdef DEVICE_SETUP_DEBUG
            std::cout << "Vis16DeviceSetupCache::updateAllowedDataM1D: inst=" << inst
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
    std::cout << "Vis16DeviceSetupCache::updateAllowedDataM1D: end" << std::endl;
#endif

    return true;
}

const bool Vis16DeviceSetupCache::validateDataM1D(
    const PinML& pins, // pass in for report error message and stuff context
    const utl_IPinML& iPins, // filtered iPins with the Vis16 hardware type
    int execTaskIdx,
    ExecTaskInfoMap & execTaskInfoMap,
    TaskChangeBits execTaskChangeBit,
    VI_FORCE_TYPE forceType) const
{
    bool isPass(true);
    const int helperTaskChangeBits(
        forceType == VI_FORCE_V ? (maxExpectedVoltageBit | maxAllowedCurrentBit | minAllowedCurrentBit) : (maxExpectedCurrentBit | maxAllowedVoltageBit | minAllowedVoltageBit));
    // If validate fails, need to keep validating and reporting error until user fixes the input correctly.
    if ((taskChangeBits & (execTaskChangeBit | helperTaskChangeBits)) || !validateStatus) {
        ExecTaskInfoMap::iterator execTaskInfoItr(execTaskInfoMap.find(execTaskIdx));
        const ExecTaskInfo& execTaskInfo(execTaskInfoItr->second);
        if (!execTaskInfo.isAnyUnresolvedAllowedValue and !execTaskInfo.isAnyUnresolvedMaxExpectedValue) {
            const Core::Resource taskRsrc(iPins.GetFilteredTesterBusResource());
            Core::Resource rsrc(taskRsrc);
            rsrc &= execTaskInfo.maxExpectedRsrc;
            const bool needRangeFromUnisonCache(rsrc != taskRsrc);

            if (needRangeFromUnisonCache) { // The validation of missing MaxExpected task is defferred to run-time.
                return isPass;
            }
            // Since PropertyManager not in context
            // Need to stuff the PropertyManager in context before using it.
            UTL_PROPERTY_MANAGER::StuffContext stuffer(propMgr, pins);
            if (forceType == VI_FORCE_V)
            {  // SetVoltage or ChangeVoltage
                if (execTaskInfo.allowedRsrc.any()) isPass &= ValidateForceSetup(prForceVSetup, iPins, execTaskInfo.levelM1D, execTaskInfo.maxExpectedM1D, execTaskInfo.maxAllowedM1D, execTaskInfo.minAllowedM1D);
                else isPass &= ValidateForceSetup(prForceVSetup, iPins, execTaskInfo.levelM1D, execTaskInfo.maxExpectedM1D);
            }
            else
            {  // SetCurrent or ChangeCurrent
                if (execTaskInfo.allowedRsrc.any()) isPass &= ValidateForceSetup(prForceISetup, iPins, execTaskInfo.levelM1D, execTaskInfo.maxExpectedM1D, execTaskInfo.maxAllowedM1D, execTaskInfo.minAllowedM1D);
                else isPass &= ValidateForceSetup(prForceISetup, iPins, execTaskInfo.levelM1D, execTaskInfo.maxExpectedM1D);
            }
        }
    }
    return isPass;
}

const bool Vis16DeviceSetupCache::validateAllowedDataM1D(
    const PinML& pins, // pass in for report error message and stuff context
    const utl_IPinML& iPins, // filtered iPins with the Vis16 hardware type
    int allowedTaskIdx,
    AllowedTaskInfoMap & allowedTaskInfoMap,
    TaskChangeBits allowedTaskChangeBit,
    VI_FORCE_TYPE forceType) const
{
    bool isPass(true);
#if 0
    const int helperTaskChangeBits(
        forceType == VI_FORCE_V ? (setVoltageBit | maxAllowedCurrentBit | minAllowedCurrentBit) : (setCurrentBit | maxAllowedVoltageBit | minAllowedVoltageBit));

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
        if (forceType == VI_FORCE_V)
        {  // Max/Min Allowed Current
            isPass &= ValidateLevels(prIClampMax, iPins, allowedTaskInfo.maxAllowedM1D);
            isPass &= ValidateLevels(prIClampMin, iPins, allowedTaskInfo.minAllowedM1D);
        }
        else
        {  // Max/Min Allowed Voltage
            isPass &= ValidateLevels(prVClampMax, iPins, allowedTaskInfo.maxAllowedM1D);
            isPass &= ValidateLevels(prVClampMin, iPins, allowedTaskInfo.minAllowedM1D);
        }
    }
#endif
    return isPass;
}

//--------------------------
// Vis16DeviceSetupCacheManager
//--------------------------

Vis16DeviceSetupCacheManager::Vis16DeviceSetupCacheManager() :
    CacheMap(),
    maxResources(0),
    supplyConnectModeCacheGlobalPtr(nullptr),
    defaultFloatM1D(UTL_VOID),
    defaultConnectModeM1D(UTL_VOID)
{
}

Vis16DeviceSetupCacheManager::~Vis16DeviceSetupCacheManager()
{
    for (auto it(CacheMap.begin()); it != CacheMap.end(); ++it)
        delete (it->second);
    delete supplyConnectModeCacheGlobalPtr;
}

Vis16DeviceSetupCacheManager &Vis16DeviceSetupCacheManager::Reference()
{
    static Vis16DeviceSetupCacheManager *self(new Vis16DeviceSetupCacheManager); // Compiler assure thread-safe one-time creation.
    return *self;
}

bool Vis16DeviceSetupCacheManager::addVis16DeviceSetupCache(const uint64_t uId, Vis16DeviceSetupCache* cachePtr)
{
    std::map<uint64_t, Vis16DeviceSetupCache *>::iterator it(CacheMap.find(uId));
    if (it != CacheMap.end()) {
        if (it->second == cachePtr)
            return true;  // already there
        delete (it->second); // remove the old cache object
        CacheMap.erase (it);
    }
    CacheMap[uId] = cachePtr;
    return true;
}

bool Vis16DeviceSetupCacheManager::validateVis16DeviceSetupCache(const UTL_DeviceSetupStruct& dss)
{
    std::map<uint64_t, Vis16DeviceSetupCache *>::iterator it(CacheMap.find(dss.UniqueID));
    if (it != CacheMap.end())
        return it->second->validate(dss);

    Vis16DeviceSetupCache* cachePtr(new Vis16DeviceSetupCache(dss.UniqueID));
    cachePtr->setProperties(supplyConnectModeCacheGlobalPtr, maxResources);

    if (!cachePtr->validate(dss)) {
        delete cachePtr;
        return false;
    }

    addVis16DeviceSetupCache(dss.UniqueID, cachePtr);
    return true;
}

bool Vis16DeviceSetupCacheManager::prepVis16DeviceSetupCache(const UTL_DeviceSetupStruct& dss)
{
#ifdef DEVICE_SETUP_DEBUG
    std::cout << "Vis16DeviceSetupCacheManager::prepVis16DeviceSetupCache: begin" << std::endl;
#endif
    std::map<uint64_t, Vis16DeviceSetupCache *>::iterator it(CacheMap.find(dss.UniqueID));
    if (it != CacheMap.end())
        return it->second->prepUpdate(dss); // Need to update an existing Vis16DeviceSetupCache and validate
#ifdef DEVICE_SETUP_DEBUG
    std::cout << "Vis16DeviceSetupCacheManager::prepVis16DeviceSetupCache: end" << std::endl;
#endif
    // unreachable: should has been created when calling validateVis16DeviceSetupCache()
    return false;
}

bool Vis16DeviceSetupCacheManager::executeVis16DeviceSetupCache(const UTL_DeviceSetupStruct& dss)
{
#ifdef DEVICE_SETUP_DEBUG
    std::cout << "Vis16DeviceSetupCacheManager::executeVis16DeviceSetupCache: begin" << std::endl;
#endif
    std::map<uint64_t, Vis16DeviceSetupCache *>::iterator it(CacheMap.find(dss.UniqueID));
    if (it != CacheMap.end()) {
        if (it->second->validateRtv(dss))
        return it->second->executeUpdate(dss);
        else
            return false;
#ifdef DEVICE_SETUP_DEBUG
    std::cout << "Vis16DeviceSetupCacheManager::executeVis16DeviceSetupCache: end" << std::endl;
#endif
    }
    return false;
}

bool Vis16DeviceSetupCacheManager::clearVis16DeviceSetupCache(const UTL_DeviceSetupStruct& dss)
{
    std::map<uint64_t, Vis16DeviceSetupCache *>::iterator it(CacheMap.find(dss.UniqueID));
    if (it != CacheMap.end()) {
        delete (it->second);
        CacheMap.erase(it);
        return true;
    }
    return false;
}

const ExecTaskInfoMap & Vis16DeviceSetupCacheManager::getExecTaskInfoMap(const UTL_DeviceSetupStruct& dss, const UTL_DeviceSetupTaskEnum & taskEnum) const
{
    std::map<uint64_t, Vis16DeviceSetupCache *>::const_iterator it(CacheMap.find(dss.UniqueID));
    if (it != CacheMap.end())
        return it->second->getExecTaskInfoMap(dss, taskEnum);
    return defaultExecTaskInfoMap;
}

const AllowedTaskInfoMap & Vis16DeviceSetupCacheManager::getAllowedTaskInfoMap(const UTL_DeviceSetupStruct& dss, const UTL_DeviceSetupTaskEnum & taskEnum) const
{
    std::map<uint64_t, Vis16DeviceSetupCache *>::const_iterator it(CacheMap.find(dss.UniqueID));
    if (it != CacheMap.end())
        return it->second->getAllowedTaskInfoMap(dss, taskEnum);
    return defaultAllowedTaskInfoMap;
}

bool Vis16DeviceSetupCacheManager::isTaskExist(const UTL_DeviceSetupStruct& dss, const UTL_DeviceSetupTaskEnum & taskEnum) const
{
    std::map<uint64_t, Vis16DeviceSetupCache *>::const_iterator it(CacheMap.find(dss.UniqueID));
    if (it != CacheMap.end())
        return it->second->isTaskExist(dss, taskEnum);
    return false;
}

bool Vis16DeviceSetupCacheManager::getValidateStatus(const UTL_DeviceSetupStruct& dss) const
{
    std::map<uint64_t, Vis16DeviceSetupCache *>::const_iterator it(CacheMap.find(dss.UniqueID));
    if (it != CacheMap.end())
        return it->second->getValidateStatus();
    return false;
}

void Vis16DeviceSetupCacheManager::getDataPerSerializerLoop(
    const UTL_DeviceSetupStruct& dss,
    const utl_IPinML & iPins,
    const UTL_DeviceSetupTaskEnum & execTaskEnum,
    FloatM1D & execLevelM1D,
    FloatM1D & maxExpectedLevelM1D,
    FloatM1D & maxAllowedLevelM1D,
    FloatM1D & minAllowedLevelM1D,
    bool needRangeFromUnisonCache) const
{
#ifdef TIME_DEBUG
     Region_Timer rt ("Vis16DeviceSetupCacheManager::getDataPerSerializerLoop", __FILE__, __LINE__, "M1D");
#endif
    std::map<uint64_t, Vis16DeviceSetupCache *>::const_iterator it(CacheMap.find(dss.UniqueID));
    if (it != CacheMap.end())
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

#ifdef UNUSED_CODE
void Vis16DeviceSetupCacheManager::getDataPerSerializerLoop(
    const UTL_DeviceSetupStruct& dss,
    const utl_IPinML & iPins,
    const UTL_DeviceSetupTaskEnum & execTaskEnum,
    FloatM1D & execLevelM1D,
    FloatM1D & maxExpectedLevelM1D,
    bool needRangeFromUnisonCache) const
{
#ifdef TIME_DEBUG
     Region_Timer rt ("Vis16DeviceSetupCacheManager::getDataPerSerializerLoop", __FILE__, __LINE__, "M1D");
#endif
    std::map<uint64_t, Vis16DeviceSetupCache *>::const_iterator it(CacheMap.find(dss.UniqueID));
    if (it != CacheMap.end())
        it->second->getDataPerSerializerLoop(
            dss,
            iPins,
            execTaskEnum,
            execLevelM1D,
            maxExpectedLevelM1D,
            needRangeFromUnisonCache);
}
#endif


void Vis16DeviceSetupCacheManager::getAllowedDataPerSerializerLoop(
    const UTL_DeviceSetupStruct& dss,
    const utl_IPinML & iPins,
    const UTL_DeviceSetupTaskEnum & allowedTaskEnum,
    FloatM1D & maxAllowedM1D,
    FloatM1D & minAllowedM1D) const
{
#ifdef TIME_DEBUG
     Region_Timer rt ("Vis16DeviceSetupCacheManager::getAllowedDataPerSerializerLoop", __FILE__, __LINE__, "M1D");
#endif
    std::map<uint64_t, Vis16DeviceSetupCache *>::const_iterator it(CacheMap.find(dss.UniqueID));
    if (it != CacheMap.end())
        it->second->getAllowedDataPerSerializerLoop(
            dss,
            iPins,
            allowedTaskEnum,
            maxAllowedM1D,
            minAllowedM1D);
}

void Vis16DeviceSetupCacheManager::getConnectModePerSerializerLoop(const UTL_DeviceSetupStruct& dss, const utl_IPinML& iPins, VIConnectModeM1D & connectModeM1D) const
{
#ifdef TIME_DEBUG
     Region_Timer rt ("Vis16DeviceSetupCacheManager::getConnectModePerSerializerLoop", __FILE__, __LINE__, "M1D");
#endif
    std::map<uint64_t, Vis16DeviceSetupCache *>::const_iterator it(CacheMap.find(dss.UniqueID));
    if (it != CacheMap.end())
        it->second->getConnectModePerSerializerLoop(dss, iPins, connectModeM1D);
}

void Vis16DeviceSetupCacheManager::setProperties(int MaxResources)
{
    maxResources = MaxResources;
    if (supplyConnectModeCacheGlobalPtr == nullptr) {
        supplyConnectModeCacheGlobalPtr = new int[maxResources];
        for (int i(0); i < maxResources; ++i)
            supplyConnectModeCacheGlobalPtr[i] = VI_MODE_REMOTE_HIZ;
    }
}

// dump DeviceSetup cache object matching uniqueID (=9999 for all)
void Vis16DeviceSetupCacheManager::dump(const uint64_t uniqueID, int lvl) const
{
    std::cout << "Start of Vis16DeviceSetupCacheManager::dump(this=" << this << ", lvl=" << lvl << "), size()=" << CacheMap.size() << std::endl;
    if (uniqueID == 9999) {
        int ii(0);
        for (auto it(CacheMap.begin()); it != CacheMap.end(); ++it) {
            std::cout << "[" << ii << "]:" << std::endl;
            ++ii;
            it->second->dump(lvl+1);
        }
    }
    else {
        std::map<uint64_t, Vis16DeviceSetupCache *>::const_iterator it(CacheMap.find(uniqueID));
        if (it != CacheMap.end()) {
            it->second->dump(lvl+1);
        }
        else {
            std::cout << "Error: Vis16DeviceSetupCacheManager::dump() - Vis16DeviceSetupCache with UniqueID: " << uniqueID << " not found." << std::endl;
        }
    }
    std::cout << "End   of Vis16DeviceSetupCacheManager::dump()" << std::endl;
}

//--------------------------
// VIS16_PR_DEVICE_SETUP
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

VIS16_PR_DEVICE_SETUP::VIS16_PR_DEVICE_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
        UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags), maxResources(0)
{
}

void VIS16_PR_DEVICE_SETUP::setProperties(int MaxResources)
{
    maxResources = MaxResources;
    Vis16DeviceSetupCacheManager::Reference().setProperties(maxResources);
}

void VIS16_PR_DEVICE_SETUP::initCriteria()
{
    // SetVoltage or ChangeVoltage criteria
    voltageCriteria.AddInt(CRITERIA_ID_PREV_GATE_STATE,   UTL_CRITERION_SCALAR, prGateState);
    voltageCriteria.AddInt(CRITERIA_ID_PREV_CONNECT_PATH, UTL_CRITERION_SCALAR, prConnectPath);
    voltageCriteria.AddInt(CRITERIA_ID_PREV_FORCE_TYPE,   UTL_CRITERION_SCALAR, prForceType);
    voltageCriteria.AddInt(CRITERIA_ID_PREV_CONNECT_MODE, UTL_CRITERION_SCALAR, prConnectMode);

    // SetCurrent or ChangeCurrent criteria
    currentCriteria.AddInt(CRITERIA_ID_PREV_GATE_STATE,   UTL_CRITERION_SCALAR, prGateState);
    currentCriteria.AddInt(CRITERIA_ID_PREV_CONNECT_PATH, UTL_CRITERION_SCALAR, prConnectPath);
    currentCriteria.AddInt(CRITERIA_ID_PREV_FORCE_TYPE,   UTL_CRITERION_SCALAR, prForceType);
    currentCriteria.AddInt(CRITERIA_ID_PREV_CONNECT_MODE, UTL_CRITERION_SCALAR, prConnectMode);

    // Min/MaxAllowedCurrent or Min/MaxAllowedVoltage criteria
    clampCriteria.AddInt(CRITERIA_ID_FORCE_TYPE, UTL_CRITERION_SCALAR, prForceType);
}

void VIS16_PR_DEVICE_SETUP::Write(const utl_IPinML & /*pins*/, const UTL_GENERIC_STRUCT &value)
{
#ifdef DEVICE_SETUP_DEBUG 
    std::cout << "VIS16_PR_DEVICE_SETUP::Write: begin" << std::endl;
#endif
#ifdef TIME_DEBUG
     Region_Timer rt ("DEVICE_SETUP::Write", __FILE__, __LINE__, "M1D");
#endif
    const UTL_DeviceSetupStruct & dss((const UTL_DeviceSetupStruct &) value);
    Vis16DeviceSetupCacheManager & cacheMgr(Vis16DeviceSetupCacheManager::Reference());
    
    if (dss.Action == UTL_DeviceSetupTaskAction::PREP) cacheMgr.clearVis16DeviceSetupCache(dss);
    
    if (!cacheMgr.validateVis16DeviceSetupCache(dss))
        return;

    switch (dss.Action) {
    case UTL_DeviceSetupTaskAction::PREP:
        cacheMgr.prepVis16DeviceSetupCache(dss);
        break;
    case UTL_DeviceSetupTaskAction::EXECUTE: {
        cacheMgr.executeVis16DeviceSetupCache(dss);

        if (!cacheMgr.getValidateStatus(dss))
            return; // skip execution since a validate error in prep or rtv execute

        if (cacheMgr.isTaskExist(dss, UTL_DeviceSetupTaskEnum::SetVoltage))
            executeSetVoltage(cacheMgr, dss);
        if (cacheMgr.isTaskExist(dss, UTL_DeviceSetupTaskEnum::SetCurrent))
            executeSetCurrent(cacheMgr, dss);
        if (cacheMgr.isTaskExist(dss, UTL_DeviceSetupTaskEnum::MaxAllowedCurrent))
            executeMaxAllowedCurrent(cacheMgr, dss);
        if (cacheMgr.isTaskExist(dss, UTL_DeviceSetupTaskEnum::MinAllowedCurrent))
            executeMinAllowedCurrent(cacheMgr, dss);
        if (cacheMgr.isTaskExist(dss, UTL_DeviceSetupTaskEnum::MaxAllowedVoltage))
            executeMaxAllowedVoltage(cacheMgr, dss);
        if (cacheMgr.isTaskExist(dss, UTL_DeviceSetupTaskEnum::MinAllowedVoltage))
            executeMinAllowedVoltage(cacheMgr, dss);

        if (cacheMgr.isTaskExist(dss, UTL_DeviceSetupTaskEnum::RemoveSupply))
            executeRemoveSupply(cacheMgr, dss);
        break;
    }
    case UTL_DeviceSetupTaskAction::CLEAR:
        cacheMgr.clearVis16DeviceSetupCache(dss);
        break;
    case UTL_DeviceSetupTaskAction::DUMP:
        cacheMgr.dump(dss.UniqueID, 0);
        break;
    default:
        std::cout << "Error: VIS16_PR_DEVICE_SETUP::Write() - Unsupported Action " << (int)(dss.Action) << " detected" << std::endl;
        break;
    }
#ifdef DEVICE_SETUP_DEBUG
    std::cout << "VIS16_PR_DEVICE_SETUP::Write: end" << std::endl;
#endif
}

void VIS16_PR_DEVICE_SETUP::executeSetVoltage(Vis16DeviceSetupCacheManager & cacheMgr, const UTL_DeviceSetupStruct & dss)
{
#ifdef DEVICE_SETUP_DEBUG 
    std::cout << "VIS16_PR_DEVICE_SETUP::executeSetVoltage: begin" << std::endl;
#endif
#ifdef TIME_DEBUG
     Region_Timer rt ("DEVICE_SETUP::executeSetVoltage", __FILE__, __LINE__, "M1D");
#endif
    CSCInstrumentType *instrument(VI_VIS16_DRIVER::GetInstrumentPtr());
    if (instrument == NULL) {
        std::cout << __FILE__ << ": " << __LINE__ << ": " << "Requested a setConnect for an undefined instrument type" << std::endl;
        return;
    }

    const ExecTaskInfoMap & execTaskInfoMap(cacheMgr.getExecTaskInfoMap(dss, UTL_DeviceSetupTaskEnum::SetVoltage));
    if (execTaskInfoMap.empty())
        return;
    int execTaskIdx(0);
    for (auto it(dss.Tasks.begin()); it != dss.Tasks.end(); ++it) {
        const UTL_DeviceSetupTask& task(*it);
        if (task.TaskEnum != UTL_DeviceSetupTaskEnum::SetVoltage)
            continue;
        utl_IPinML execTaskIPins(UTL_GetInternalPinML(task.Pins));
        const utl_HWAttr& iPinsHwTypes(execTaskIPins.GetAllTypes());
        if (!iPinsHwTypes.Contains(VI_VIS16_DRIVER::GetHardwareType())) {
            continue;
        }
        execTaskIPins.SetFilter(VI_VIS16_DRIVER::GetHardwareType());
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

            UTL_SERIALIZER_DMD_ITER iter(serializer, instrument);
            for (iter.Begin(UTL_SERIALIZER_ITER::ALL_GROUPS, false); !iter.End(); ++iter) // false = don't update caches at the end of serializer
            {
#ifdef DEVICE_SETUP_DEBUG
                std::cout << "Serializer loop: begin" << std::endl;
#endif

#ifdef TIME_DEBUG
                Region_Timer rt ("DEVICE_SETUP::execute_inside_serializer", __FILE__, __LINE__, "M1D");
#endif
                const VI_GATE_STATE gateState(static_cast<VI_GATE_STATE>(iter.GetOldIntValue(CRITERIA_ID_PREV_GATE_STATE)));
                const VI_CONNECT_PATH connectPath(static_cast<VI_CONNECT_PATH>(iter.GetOldIntValue(CRITERIA_ID_PREV_CONNECT_PATH)));
                const VI_FORCE_TYPE forceType(static_cast<VI_FORCE_TYPE>(iter.GetOldIntValue(CRITERIA_ID_PREV_FORCE_TYPE)));
                const bool gateStatus(gateState == VI_GATE_ON ? true : false);
                const bool connectStatus(connectPath == VI_TO_DUT ? true : false);
                const bool isForceI(forceType == VI_FORCE_I ? true : false);
                const auto& initialForceState(initialForceStates[std::make_tuple(gateStatus, connectStatus, isForceI)]);

#ifdef DEVICE_SETUP_DEBUG
                std::cout << "gateState=" << (gateState == VI_GATE_ON ? "GateOn" : "GateOff")
                    << ", connectPath=" << (connectPath == VI_TO_DUT ? "Connect" : "Disconnect")
                    << ", forceType=" << (forceType == VI_FORCE_I ? "FI" : "FV")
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
                if (isDataPerSerializer)
                    cacheMgr.getDataPerSerializerLoop(dss, iPins, UTL_DeviceSetupTaskEnum::SetVoltage, forceM1D, rangeM1D, maxClampM1D, minClampM1D, execTaskInfo.isAnyUnresolvedMaxExpectedValue);

                switch (initialForceState)
                {
                    case 1:    //  disconnected
                    case 2:    //  disconnected
                    case 3:    //  gate off
                    case 4:    //  force I
                    case 5:    //  disconnected
                    case 6:    //  disconnected
                    case 8:    //  force I
                        if (execTaskInfo.isAnyUnresolvedAllowedValue)
                        {
                            std::ostringstream s;
                            s << "VIS16: " << task.CxtInfo << ": " << "Unable to determine Current clamps settings when executing SetVoltage. For pins that are not connected or not in force Voltage mode, the Current clamps must be provided with either Min/MaxAllowedCurrent tasks or defined as Min/Max PinCurrent constraints in associated PinType.\n";
                            UTL_ReportError(UTL_ERR_INSUFFICIENT_DATA, s.str().c_str());
                            return;
                        }
                        if (execTaskInfo.isAnyUnresolvedMaxExpectedValue)
                        {
                            std::ostringstream s;
                            s << "VIS16: " << task.CxtInfo << ": " << "Unable to determine Voltage range settings when executing SetVoltage. For pins that are not connected or not in force Voltage mode, the Voltage range must be provided with either MaxExpectedVoltage task or defined as Min/Max PinVoltage constraints in associated PinType.\n";
                            UTL_ReportError(UTL_ERR_INSUFFICIENT_DATA, s.str().c_str());
                            return;
                        }
                    break;
                    default:
                        break;
                }

                bool connectModeChanged = false;

                VIConnectModeM1D modeM1D(numPins);
                if (isDataPerSerializer) cacheMgr.getConnectModePerSerializerLoop(dss, iPins, modeM1D);
                const VI_CONNECT_MODE prevConnectMode(static_cast<VI_CONNECT_MODE>(iter.GetOldIntValue(CRITERIA_ID_PREV_CONNECT_MODE)));


                switch (initialForceState)
                {
                    case 3:                            //
                    case 4:                            //
                    case 7:                            //
                    case 8:                            //
                    {
                        const VI_CONNECT_MODE prevConnectMode(static_cast<VI_CONNECT_MODE>(iter.GetOldIntValue(CRITERIA_ID_PREV_CONNECT_MODE)));
                        if (isDataPerSerializer) connectModeChanged = isConnectModeChanged(iPins, modeM1D, prevConnectMode);
                        else connectModeChanged = isConnectModeChanged(iPins, connectModeM1D, prevConnectMode);

                    }
                    break;

                    default:
                        connectModeChanged = false;
                    break;
                }

                // step 1. Turn the gate off
                switch (initialForceState)
                {
                    case 5:  //
                    case 6:  //
                        prGateState->Write(iPins, VIGateStateM1D(numPins, VI_GATE_OFF_LOZ));
                        delayMgr->WaitForSystem();    // make sure the Force 0V in gate off is settle before connect
                    break;

                    case 7:  //
                    case 8:  //
                        if (connectModeChanged)
                        {
                            prGateState->Write(iPins, VIGateStateM1D(numPins, VI_GATE_OFF_LOZ));
                            delayMgr->WaitForSystem();
                        }
                    break;

                    default:
                        break;
                }

                // step 2. Connect
                switch (initialForceState)
                {
                    case 1:    //
                    case 2:    //
                    case 5:    //
                    case 6:    //
                        if (isDataPerSerializer) prConnectSetup->Write(iPins, UTL_VI_CONNECT_STRUCT(UTL_VI_CONNECT_TASK, VIConnectPathM1D(numPins, VI_TO_DUT), modeM1D, UTL_VOID));
                        else prConnectSetup->Write(iPins, UTL_VI_CONNECT_STRUCT(UTL_VI_CONNECT_TASK, VIConnectPathM1D(numPins, VI_TO_DUT), connectModeM1D, UTL_VOID));

                    break;

                    case 3:    //
                    case 4:    //
                    case 7:    //
                    case 8:    //
                        if (connectModeChanged)
                        {
                            if (isDataPerSerializer) prConnectSetup->Write(iPins, UTL_VI_CONNECT_STRUCT(UTL_VI_CONNECT_TASK, VIConnectPathM1D(numPins, VI_TO_DUT), modeM1D, UTL_VOID));
                            else prConnectSetup->Write(iPins, UTL_VI_CONNECT_STRUCT(UTL_VI_CONNECT_TASK, VIConnectPathM1D(numPins, VI_TO_DUT), connectModeM1D, UTL_VOID));
                        }
                    break;

                    default:
                        break;
                }

                // step 3. Force
                switch (initialForceState)
                {
                    case 1:    //
                    case 2:    //
                    case 3:    //
                    case 4:    //
                    case 5:    //
                    case 6:    //
                    case 8:    //
                        if (execTaskInfo.isAnyUnresolvedAllowedValue or execTaskInfo.isAnyUnresolvedMaxExpectedValue)
                        {
                            if (isDataPerSerializer) ValidateForceSetup(prForceVSetup, iPins, forceM1D, rangeM1D, maxClampM1D, minClampM1D);
                            else ValidateForceSetup(prForceVSetup, iPins, levelM1D, maxExpectedM1D, maxAllowedM1D, minAllowedM1D);
                        }
                        if (isDataPerSerializer) prForceVSetup->Write(iPins, UTL_VI_FORCEV_SETUP_STRUCT(UTL_VI_FORCEV_WITH_CLAMPS_TASK, forceM1D, rangeM1D, maxClampM1D, minClampM1D));
                        else prForceVSetup->Write(iPins, UTL_VI_FORCEV_SETUP_STRUCT(UTL_VI_FORCEV_WITH_CLAMPS_TASK, levelM1D, maxExpectedM1D, maxAllowedM1D, minAllowedM1D));
                    break;

                    case 7:    //
                        if (cacheMgr.isTaskExist(dss, UTL_DeviceSetupTaskEnum::MaxAllowedCurrent) or cacheMgr.isTaskExist(dss, UTL_DeviceSetupTaskEnum::MinAllowedCurrent))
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


                // step 4. Gate on
                switch (initialForceState)
                {
                    case 1:    //
                    case 2:    //
                    case 3:    //
                    case 4:    //
                    case 5:    //
                    case 6:    //
                        prGateState->Write(iPins, VIGateStateM1D(numPins, VI_GATE_ON));
                    break;
                    case 7:    //
                    case 8:    //
                        if (connectModeChanged)
                            prGateState->Write(iPins, VIGateStateM1D(numPins, VI_GATE_ON));
                    break;
                    default:
                        break;
                }

#ifdef DEVICE_SETUP_DEBUG 
                printPropertyCache(iPins, prGateState, "End of serializer");
                printPropertyCache(iPins, prConnectPath, "End of serializer");
                printPropertyCache(iPins, prForceType, "End of serializer");
                printPropertyCache(iPins, prVForce, "vForce", "End of serializer");
                printPropertyCache(iPins, prHsConnectMode, "End of serializer");
                printPropertyCache(iPins, prIClampMax, "iClampMax", "End of serializer");
                printPropertyCache(iPins, prIClampMin, "iClampMin", "End of serializer");
#endif
#ifdef DEVICE_SETUP_DEBUG
                std::cout << "Serializer loop: end" << std::endl;
#endif
            }
        }

#ifdef DEVICE_SETUP_DEBUG 
        printPropertyCache(execTaskIPins, prGateState, "After serializer");
        printPropertyCache(execTaskIPins, prConnectPath, "After serializer");
        printPropertyCache(execTaskIPins, prForceType, "After serializer");
        printPropertyCache(execTaskIPins, prVForce, "vForce", "After serializer");
        printPropertyCache(execTaskIPins, prHsConnectMode, "After serializer");
        printPropertyCache(execTaskIPins, prIClampMax, "iClampMax", "After serializer");
        printPropertyCache(execTaskIPins, prIClampMin, "iClampMin", "After serializer");
#endif
    }
#ifdef DEVICE_SETUP_DEBUG 
    std::cout << "VIS16_PR_DEVICE_SETUP::executeSetVoltage: end" << std::endl;
#endif
}

void VIS16_PR_DEVICE_SETUP::executeSetCurrent(Vis16DeviceSetupCacheManager & cacheMgr, const UTL_DeviceSetupStruct & dss)
{
#ifdef DEVICE_SETUP_DEBUG
    std::cout << "VIS16_PR_DEVICE_SETUP::executeSetCurrent: begin" << std::endl;
#endif
#ifdef TIME_DEBUG
     Region_Timer rt ("DEVICE_SETUP::executeSetCurrent", __FILE__, __LINE__, "M1D");
#endif
    CSCInstrumentType *instrument(VI_VIS16_DRIVER::GetInstrumentPtr());
    if (instrument == NULL) {
        std::cout << __FILE__ << ": " << __LINE__ << ": " << "Requested a setConnect for an undefined instrument type" << std::endl;
        return;
    }

    const ExecTaskInfoMap & execTaskInfoMap(cacheMgr.getExecTaskInfoMap(dss, UTL_DeviceSetupTaskEnum::SetCurrent));
    if (execTaskInfoMap.empty())
        return;
    int execTaskIdx(0);
    for (auto it(dss.Tasks.begin()); it != dss.Tasks.end(); ++it) {
        const UTL_DeviceSetupTask& task(*it);
        if (task.TaskEnum != UTL_DeviceSetupTaskEnum::SetCurrent)
            continue;

        utl_IPinML execTaskIPins(UTL_GetInternalPinML(task.Pins));
        const utl_HWAttr& iPinsHwTypes(execTaskIPins.GetAllTypes());
        if (!iPinsHwTypes.Contains(VI_VIS16_DRIVER::GetHardwareType()))
            continue;
        execTaskIPins.SetFilter(VI_VIS16_DRIVER::GetHardwareType());
        const int execTaskNumPins(execTaskIPins.GetNumPins());
        ExecTaskInfoMap::const_iterator execTaskInfoItr(execTaskInfoMap.find(execTaskIdx++));
        const ExecTaskInfo& execTaskInfo(execTaskInfoItr->second);
        const FloatM1D& levelM1D(execTaskInfo.levelM1D);
        const FloatM1D& maxExpectedM1D(execTaskInfo.maxExpectedM1D);
        const FloatM1D& maxAllowedM1D(execTaskInfo.maxAllowedM1D);
        const FloatM1D& minAllowedM1D(execTaskInfo.minAllowedM1D);
        const VIConnectModeM1D& connectModeM1D(execTaskInfo.connectModeM1D);

        {
#ifdef TIME_DEBUG
            Region_Timer rt ("DEVICE_SETUP::execute_outside_serializer", __FILE__, __LINE__, "M1D");
#endif

            UTL_SERIALIZER serializer(execTaskIPins, currentCriteria);
            serializer.SetRedundancyCheck(false);

            UTL_SERIALIZER_DMD_ITER iter(serializer, instrument);
            for (iter.Begin(UTL_SERIALIZER_ITER::ALL_GROUPS, false); !iter.End(); ++iter) // false = don't update caches at the end of serializer
            {
#ifdef TIME_DEBUG
                Region_Timer rt ("DEVICE_SETUP::execute_inside_serializer", __FILE__, __LINE__, "M1D");
#endif
                const VI_GATE_STATE gateState(static_cast<VI_GATE_STATE>(iter.GetOldIntValue(CRITERIA_ID_PREV_GATE_STATE)));
                const VI_CONNECT_PATH connectPath(static_cast<VI_CONNECT_PATH>(iter.GetOldIntValue(CRITERIA_ID_PREV_CONNECT_PATH)));
                const VI_FORCE_TYPE forceType(static_cast<VI_FORCE_TYPE>(iter.GetOldIntValue(CRITERIA_ID_PREV_FORCE_TYPE)));
                const bool gateStatus(gateState == VI_GATE_ON ? true : false);
                const bool connectStatus(connectPath == VI_TO_DUT ? true : false);
                const bool isForceI(forceType == VI_FORCE_I ? true : false);
                const auto& initialForceState(initialForceStates[std::make_tuple(gateStatus, connectStatus, isForceI)]);

#ifdef DEVICE_SETUP_DEBUG
                std::cout << "gateState=" << (gateState == VI_GATE_ON ? "GateOn" : "GateOff")
                    << ", connectPath=" << (connectPath == VI_TO_DUT ? "Connect" : "Disconnect")
                    << ", forceType=" << (forceType == VI_FORCE_I ? "FI" : "FV")
                    << ", gateStatus=" << gateStatus
                    << ", connectStatus=" << connectStatus
                    << ", isForceI=" << isForceI
                    << ", initialForceState=" << initialForceState
                    << std::endl; 
#endif

                const utl_IPinML& iPins(iter.GetIPinML());
                const int numPins(iPins.GetNumPins());

                // if serializer makes multiple sub groups of pins, get data per serializer
                const bool isDataPerSerializer = (numPins < execTaskNumPins) or execTaskInfo.isAnyUnresolvedMaxExpectedValue;

                FloatM1D forceM1D(numPins);
                FloatM1D rangeM1D(numPins);
                FloatM1D maxClampM1D(numPins);
                FloatM1D minClampM1D(numPins);
                // if serializer makes multiple sub groups of pins, get data per serializer
                if (isDataPerSerializer) {
                    cacheMgr.getDataPerSerializerLoop(dss, iPins, UTL_DeviceSetupTaskEnum::SetCurrent, forceM1D, rangeM1D, maxClampM1D, minClampM1D, execTaskInfo.isAnyUnresolvedMaxExpectedValue);
                }

                switch (initialForceState)
                {
                    case 1:    //  disconnected
                    case 2:    //  disconnected
                    case 3:    //  force V
                    case 4:    //  gate off
                    case 5:    //  disconnected
                    case 6:    //  disconnected
                    case 7:    //  force V
                        if (execTaskInfo.isAnyUnresolvedAllowedValue)
                        {
                            std::ostringstream s;
                            s << "VIS16: " << task.CxtInfo << ": " << "Unable to determine Voltage clamps settings when executing SetCurrent. For pins that are not connected or not in force Current mode, the Voltage clamps must be provided with either Min/MaxAllowedVoltage tasks or defined as Min/Max PinVoltage constraints in associated PinType.\n";
                            UTL_ReportError(UTL_ERR_INSUFFICIENT_DATA, s.str().c_str());
                            return;
                        }
                        if (execTaskInfo.isAnyUnresolvedMaxExpectedValue)
                        {
                            std::ostringstream s;
                            s << "VIS16: " << task.CxtInfo << ": " << "Unable to determine Current range settings when executing SetCurrent. For pins that are not connected or not in force Current mode, the Current range must be provided with either MaxExpectedCurrent task or defined as Min/Max PinCurrent constraints in associated PinType.\n";
                            UTL_ReportError(UTL_ERR_INSUFFICIENT_DATA, s.str().c_str());
                            return;
                        }
                    break;
                    default:
                        break;
                }

                bool connectModeChanged = false;

                VIConnectModeM1D modeM1D(numPins);
                if (isDataPerSerializer) cacheMgr.getConnectModePerSerializerLoop(dss, iPins, modeM1D);


                switch (initialForceState)
                {
                    case 3:                            //
                    case 4:                            //
                    case 7:                            //
                    case 8:                            //
                    {
                        const VI_CONNECT_MODE prevConnectMode(static_cast<VI_CONNECT_MODE>(iter.GetOldIntValue(CRITERIA_ID_PREV_CONNECT_MODE)));
                        if (isDataPerSerializer) connectModeChanged = isConnectModeChanged(iPins, modeM1D, prevConnectMode);
                        else connectModeChanged = isConnectModeChanged(iPins, connectModeM1D, prevConnectMode);

                    }
                    break;

                    default:
                        connectModeChanged = false;
                    break;
                }

                // step 1. Turn the gate off
                switch (initialForceState)
                {
                    case 5:  //
                    case 6:  //
                        prGateState->Write(iPins, VIGateStateM1D(numPins, VI_GATE_OFF_LOZ));
                        delayMgr->WaitForSystem();    // make sure the Force 0V in gate off is settle before connect
                    break;

                    case 7:  //
                    case 8:  //
                        if (connectModeChanged)
                        {
                            prGateState->Write(iPins, VIGateStateM1D(numPins, VI_GATE_OFF_LOZ));
                            delayMgr->WaitForSystem();
                        }
                    break;

                    default:
                        break;
                }

                // step 2. Connect
                switch (initialForceState)
                {
                    case 1:    //
                    case 2:    //
                    case 5:    //
                    case 6:    //
                        if (isDataPerSerializer) prConnectSetup->Write(iPins, UTL_VI_CONNECT_STRUCT(UTL_VI_CONNECT_TASK, VIConnectPathM1D(numPins, VI_TO_DUT), modeM1D, UTL_VOID));
                        else prConnectSetup->Write(iPins, UTL_VI_CONNECT_STRUCT(UTL_VI_CONNECT_TASK, VIConnectPathM1D(numPins, VI_TO_DUT), connectModeM1D, UTL_VOID));

                    break;

                    case 3:    //
                    case 4:    //
                    case 7:    //
                    case 8:    //
                        if (connectModeChanged)
                        {
                            if (isDataPerSerializer) prConnectSetup->Write(iPins, UTL_VI_CONNECT_STRUCT(UTL_VI_CONNECT_TASK, VIConnectPathM1D(numPins, VI_TO_DUT), modeM1D, UTL_VOID));
                            else prConnectSetup->Write(iPins, UTL_VI_CONNECT_STRUCT(UTL_VI_CONNECT_TASK, VIConnectPathM1D(numPins, VI_TO_DUT), connectModeM1D, UTL_VOID));
                        }
                    break;

                    default:
                        break;
                }

                // step 3. Force
                switch (initialForceState)
                {
                    case 1:    //
                    case 2:    //
                    case 3:    //
                    case 4:    //
                    case 5:    //
                    case 6:    //
                    case 7:    //
                        if (execTaskInfo.isAnyUnresolvedAllowedValue or execTaskInfo.isAnyUnresolvedMaxExpectedValue)
                        {
                            if (isDataPerSerializer) ValidateForceSetup(prForceISetup, iPins, forceM1D, rangeM1D, maxClampM1D, minClampM1D);
                            else ValidateForceSetup(prForceISetup, iPins, levelM1D, maxExpectedM1D, maxAllowedM1D, minAllowedM1D);
                        }
                        if (isDataPerSerializer) prForceISetup->Write(iPins, UTL_VI_FORCEI_SETUP_STRUCT(UTL_VI_FORCEI_WITH_CLAMPS_TASK, forceM1D, rangeM1D, maxClampM1D, minClampM1D));
                        else prForceISetup->Write(iPins, UTL_VI_FORCEI_SETUP_STRUCT(UTL_VI_FORCEI_WITH_CLAMPS_TASK, levelM1D, maxExpectedM1D, maxAllowedM1D, minAllowedM1D));
                    break;

                    case 8:    //
                        if (cacheMgr.isTaskExist(dss, UTL_DeviceSetupTaskEnum::MaxAllowedVoltage) or cacheMgr.isTaskExist(dss, UTL_DeviceSetupTaskEnum::MinAllowedVoltage))
                        {
                            if (execTaskInfo.isAnyUnresolvedAllowedValue or execTaskInfo.isAnyUnresolvedMaxExpectedValue)
                            {
                                if (isDataPerSerializer) ValidateForceSetup(prForceISetup, iPins, forceM1D, rangeM1D, maxClampM1D, minClampM1D);
                                else ValidateForceSetup(prForceISetup, iPins, levelM1D, maxExpectedM1D, maxAllowedM1D, minAllowedM1D);
                            }
                            if (isDataPerSerializer) prForceISetup->Write(iPins, UTL_VI_FORCEI_SETUP_STRUCT(UTL_VI_FORCEI_WITH_CLAMPS_TASK, forceM1D, rangeM1D, maxClampM1D, minClampM1D));
                            else prForceISetup->Write(iPins, UTL_VI_FORCEI_SETUP_STRUCT(UTL_VI_FORCEI_WITH_CLAMPS_TASK, levelM1D, maxExpectedM1D, maxAllowedM1D, minAllowedM1D));
                        }
                        else
                        {
                            if (execTaskInfo.isAnyUnresolvedMaxExpectedValue)
                            {
                                if (isDataPerSerializer) ValidateForceSetup(prForceISetup, iPins, forceM1D, rangeM1D);
                                else ValidateForceSetup(prForceISetup, iPins, levelM1D, maxExpectedM1D);
                            }
                            if (isDataPerSerializer) prForceISetup->Write(iPins, UTL_VI_FORCEI_SETUP_STRUCT(UTL_VI_FORCEI_WITH_RANGE_TASK, forceM1D, rangeM1D));
                            else prForceISetup->Write(iPins, UTL_VI_FORCEI_SETUP_STRUCT(UTL_VI_FORCEI_WITH_RANGE_TASK, levelM1D, maxExpectedM1D));
                        }
                    break;

                    default:
                        break;
                }


                // step 4. Gate on
                switch (initialForceState)
                {
                    case 1:    //
                    case 2:    //
                    case 3:    //
                    case 4:    //
                    case 5:    //
                    case 6:    //
                        prGateState->Write(iPins, VIGateStateM1D(numPins, VI_GATE_ON));
                    break;

                    case 7:    //
                    case 8:    //
                        if (connectModeChanged)
                            prGateState->Write(iPins, VIGateStateM1D(numPins, VI_GATE_ON));
                    break;

                    default:
                        break;
                }

#ifdef DEVICE_SETUP_DEBUG
                printPropertyCache(iPins, prGateState, "End of serializer");
                printPropertyCache(iPins, prConnectPath, "End of serializer");
                printPropertyCache(iPins, prIForce, "iForce", "End of serializer");
#endif
            }
        }
#ifdef DEVICE_SETUP_DEBUG 
        printPropertyCache(execTaskIPins, prGateState, "Outside serializer");
        printPropertyCache(execTaskIPins, prConnectPath, "Outside serializer");
        printPropertyCache(execTaskIPins, prIForce, "iForce", "Outside serializer");
#endif
    }
#ifdef DEVICE_SETUP_DEBUG
    std::cout << "VIS16_PR_DEVICE_SETUP::executeSetCurrent: end" << std::endl;
#endif
}

void VIS16_PR_DEVICE_SETUP::executeMaxAllowedCurrent(Vis16DeviceSetupCacheManager & cacheMgr, const UTL_DeviceSetupStruct & dss)
{
#ifdef DEVICE_SETUP_DEBUG 
    std::cout << "VIS16_PR_DEVICE_SETUP::executeMaxAllowedCurrent: begin" << std::endl;
#endif
#ifdef TIME_DEBUG
     Region_Timer rt ("DEVICE_SETUP::executeMaxAllowedCurrent", __FILE__, __LINE__, "M1D");
#endif
    CSCInstrumentType *instrument(VI_VIS16_DRIVER::GetInstrumentPtr());
    if (instrument == NULL) {
        std::cout << __FILE__ << ": " << __LINE__ << ": " << "Requested a setConnect for an undefined instrument type" << std::endl;
        return;
    }

    const AllowedTaskInfoMap & allowedTaskInfoMap(cacheMgr.getAllowedTaskInfoMap(dss, UTL_DeviceSetupTaskEnum::MaxAllowedCurrent));
    if (allowedTaskInfoMap.empty())
        return;
    int allowedTaskIdx(0);
    for (auto it(dss.Tasks.begin()); it != dss.Tasks.end(); ++it) {
        const UTL_DeviceSetupTask& task(*it);
        if (task.TaskEnum != UTL_DeviceSetupTaskEnum::MaxAllowedCurrent)
            continue;
        utl_IPinML allowedTaskIPins(UTL_GetInternalPinML(task.Pins));
        const utl_HWAttr& iPinsHwTypes(allowedTaskIPins.GetAllTypes());
        if (!iPinsHwTypes.Contains(VI_VIS16_DRIVER::GetHardwareType())) {
            continue;
        }
        allowedTaskIPins.SetFilter(VI_VIS16_DRIVER::GetHardwareType());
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

        // Check the previous force type for extended validation.
        UTL_SERIALIZER serializer(allowedTaskIPins, clampCriteria);
        serializer.SetRedundancyCheck(false);

        UTL_SERIALIZER_DMD_ITER iter(serializer, instrument);
        for (iter.Begin(UTL_SERIALIZER_ITER::ALL_GROUPS, false); !iter.End(); ++iter) {
            const VI_FORCE_TYPE forceType(static_cast<VI_FORCE_TYPE>(iter.GetOldIntValue(CRITERIA_ID_FORCE_TYPE)));

            if (forceType == VI_FORCE_I) {
                if (UTL_DRIVER_MANAGER::IsExtendedValidation()) {
                    std::ostringstream stm;
                    stm << "VIS16: The MaxAllowedCurrent are disregarded because the force type is force current.\n"
                        << "Pins: " << UTL_GetPinMLFromPgid(iter.GetIPinML().GetPgid());
                    UTL_ReportExtValidationWarning(stm.str().c_str());
                }
            }
            else {
                const utl_IPinML& iPins(iter.GetIPinML());
                const int numPins(iPins.GetNumPins());
                if (numPins < allowedTaskIPins.GetNumPins()) {
                    FloatM1D maxClampM1D(numPins);
                    FloatM1D minClampM1D(numPins);
                    cacheMgr.getAllowedDataPerSerializerLoop(dss, iPins, UTL_DeviceSetupTaskEnum::MaxAllowedCurrent, maxClampM1D, minClampM1D);
                    if (ValidateLevels(prIClampMax,iPins, maxClampM1D) and ValidateLevels(prIClampMin,iPins, minClampM1D))
                        prForceVSetup->Write(iPins, UTL_VI_FORCEV_SETUP_STRUCT(UTL_VI_SET_ICLAMPS_TASK, UTL_VOID, UTL_VOID, maxClampM1D, minClampM1D));
                    else return;

                }
                else {                    
                    if (ValidateLevels(prIClampMax,iPins, maxAllowedM1D) and ValidateLevels(prIClampMin,iPins, minAllowedM1D))
                        prForceVSetup->Write(allowedTaskIPins, UTL_VI_FORCEV_SETUP_STRUCT(UTL_VI_SET_ICLAMPS_TASK, UTL_VOID, UTL_VOID, maxAllowedM1D, minAllowedM1D));
                    else return;
                }
            }
        }
    }
#ifdef DEVICE_SETUP_DEBUG 
    std::cout << "VIS16_PR_DEVICE_SETUP::executeMaxAllowedCurrent: end" << std::endl;
#endif
}

void VIS16_PR_DEVICE_SETUP::executeMinAllowedCurrent(Vis16DeviceSetupCacheManager & cacheMgr, const UTL_DeviceSetupStruct & dss)
{
#ifdef DEVICE_SETUP_DEBUG 
    std::cout << "VIS16_PR_DEVICE_SETUP::executeMinAllowedCurrent: begin" << std::endl;
#endif
#ifdef TIME_DEBUG
     Region_Timer rt ("DEVICE_SETUP::executeMinAllowedCurrent", __FILE__, __LINE__, "M1D");
#endif
    CSCInstrumentType *instrument(VI_VIS16_DRIVER::GetInstrumentPtr());
    if (instrument == NULL) {
        std::cout << __FILE__ << ": " << __LINE__ << ": " << "Requested a setConnect for an undefined instrument type" << std::endl;
        return;
    }

    const AllowedTaskInfoMap & allowedTaskInfoMap(cacheMgr.getAllowedTaskInfoMap(dss, UTL_DeviceSetupTaskEnum::MinAllowedCurrent));
    if (allowedTaskInfoMap.empty())
        return;
    int allowedTaskIdx(0);
    for (auto it(dss.Tasks.begin()); it != dss.Tasks.end(); ++it) {
        const UTL_DeviceSetupTask& task(*it);
        if (task.TaskEnum != UTL_DeviceSetupTaskEnum::MinAllowedCurrent)
            continue;
        utl_IPinML allowedTaskIPins(UTL_GetInternalPinML(task.Pins));
        const utl_HWAttr& iPinsHwTypes(allowedTaskIPins.GetAllTypes());
        if (!iPinsHwTypes.Contains(VI_VIS16_DRIVER::GetHardwareType())) {
            continue;
        }
        allowedTaskIPins.SetFilter(VI_VIS16_DRIVER::GetHardwareType());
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

        // check to see if we need to execute the MinAllowedCurrent or not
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
        // Check the previous force type for extended validation.
        UTL_SERIALIZER serializer(allowedTaskIPins, clampCriteria);
        serializer.SetRedundancyCheck(false);

        UTL_SERIALIZER_DMD_ITER iter(serializer, instrument);
        for (iter.Begin(UTL_SERIALIZER_ITER::ALL_GROUPS, false); !iter.End(); ++iter) {
            const VI_FORCE_TYPE forceType(static_cast<VI_FORCE_TYPE>(iter.GetOldIntValue(CRITERIA_ID_FORCE_TYPE)));

            if (forceType == VI_FORCE_I) {
                if (UTL_DRIVER_MANAGER::IsExtendedValidation()) {
                    std::ostringstream stm;
                    stm << "VIS16: The MinAllowedCurrent are disregarded because the force type is force current.\n"
                        << "Pins: " << UTL_GetPinMLFromPgid(iter.GetIPinML().GetPgid());
                    UTL_ReportExtValidationWarning(stm.str().c_str());
                }
            }
            else {
                const utl_IPinML& iPins(iter.GetIPinML());
                const int numPins(iPins.GetNumPins());
                if (numPins < allowedTaskIPins.GetNumPins()) {
                    FloatM1D maxClampM1D(numPins);
                    FloatM1D minClampM1D(numPins);
                    cacheMgr.getAllowedDataPerSerializerLoop(dss, iPins, UTL_DeviceSetupTaskEnum::MinAllowedCurrent, maxClampM1D, minClampM1D);
                    prForceVSetup->Write(iPins, UTL_VI_FORCEV_SETUP_STRUCT(UTL_VI_SET_ICLAMPS_TASK, UTL_VOID, UTL_VOID, maxClampM1D, minClampM1D));
                }
                else {                    
                    prForceVSetup->Write(allowedTaskIPins, UTL_VI_FORCEV_SETUP_STRUCT(UTL_VI_SET_ICLAMPS_TASK, UTL_VOID, UTL_VOID, maxAllowedM1D, minAllowedM1D));
                }
            }
        }
    }
#ifdef DEVICE_SETUP_DEBUG 
    std::cout << "VIS16_PR_DEVICE_SETUP::executeMinAllowedCurrent: end" << std::endl;
#endif
}

void VIS16_PR_DEVICE_SETUP::executeMaxAllowedVoltage(Vis16DeviceSetupCacheManager & cacheMgr, const UTL_DeviceSetupStruct & dss)
{
#ifdef DEVICE_SETUP_DEBUG 
    std::cout << "VIS16_PR_DEVICE_SETUP::executeMaxAllowedVoltage: begin" << std::endl;
#endif
#ifdef TIME_DEBUG
     Region_Timer rt ("DEVICE_SETUP::executeMaxAllowedVoltage", __FILE__, __LINE__, "M1D");
#endif
    CSCInstrumentType *instrument(VI_VIS16_DRIVER::GetInstrumentPtr());
    if (instrument == NULL) {
        std::cout << __FILE__ << ": " << __LINE__ << ": " << "Requested a setConnect for an undefined instrument type" << std::endl;
        return;
    }

    const AllowedTaskInfoMap & allowedTaskInfoMap(cacheMgr.getAllowedTaskInfoMap(dss, UTL_DeviceSetupTaskEnum::MaxAllowedVoltage));
    if (allowedTaskInfoMap.empty())
        return;
    int allowedTaskIdx(0);
    for (auto it(dss.Tasks.begin()); it != dss.Tasks.end(); ++it) {
        const UTL_DeviceSetupTask& task(*it);
        if (task.TaskEnum != UTL_DeviceSetupTaskEnum::MaxAllowedVoltage)
            continue;
        utl_IPinML allowedTaskIPins(UTL_GetInternalPinML(task.Pins));
        const utl_HWAttr& iPinsHwTypes(allowedTaskIPins.GetAllTypes());
        if (!iPinsHwTypes.Contains(VI_VIS16_DRIVER::GetHardwareType())) {
            continue;
        }
        allowedTaskIPins.SetFilter(VI_VIS16_DRIVER::GetHardwareType());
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

        // check to see if we need to execute the MaxAllowedVoltage or not
        if (!allowedTaskInfo.rsrc.any())
            return;

        const FloatM1D& maxAllowedM1D(allowedTaskInfo.maxAllowedM1D);
        const FloatM1D& minAllowedM1D(allowedTaskInfo.minAllowedM1D);

#ifdef DEVICE_SETUP_DEBUG
        {
            utl_IPinMLIter pinItr;
            utl_IRFloatM1DIter maxAllowedVoltageItr(maxAllowedM1D, pinItr);
            for (pinItr = allowedTaskIPins.Begin() ; !pinItr.End() ; pinItr++) {
                const int inst((*pinItr).GetInstance());
                const Core::ResourceItem &rsrcItem(pinItr->GetTesterBusResourceItem());
                std::cout << "  inst=" << inst << " chan=" << rsrcItem.getInstrRelativeId() << " maxAllowedVoltage=" << (*maxAllowedVoltageItr) << std::endl;
            }
        }
#endif
#ifdef DEVICE_SETUP_DEBUG
        {
            utl_IPinMLIter pinItr;
            utl_IRFloatM1DIter minAllowedVoltageItr(minAllowedM1D, pinItr);
            for (pinItr = allowedTaskIPins.Begin() ; !pinItr.End() ; pinItr++) {
                const int inst((*pinItr).GetInstance());
                const Core::ResourceItem &rsrcItem(pinItr->GetTesterBusResourceItem());
                std::cout << "  inst=" << inst << " chan=" << rsrcItem.getInstrRelativeId() << " minAllowedVoltage=" << (*minAllowedVoltageItr) << std::endl;
            }
        }
#endif
        // Check the previous force type for extended validation.
        UTL_SERIALIZER serializer(allowedTaskIPins, clampCriteria);
        serializer.SetRedundancyCheck(false);

        UTL_SERIALIZER_DMD_ITER iter(serializer, instrument);
        for (iter.Begin(UTL_SERIALIZER_ITER::ALL_GROUPS, false); !iter.End(); ++iter) {
            const VI_FORCE_TYPE forceType(static_cast<VI_FORCE_TYPE>(iter.GetOldIntValue(CRITERIA_ID_FORCE_TYPE)));

            if (forceType == VI_FORCE_V) {
                if (UTL_DRIVER_MANAGER::IsExtendedValidation()) {
                    std::ostringstream stm;
                    stm << "VIS16: The MaxAllowedVoltage are disregarded because the force type is force voltage.\n"
                        << "Pins: " << UTL_GetPinMLFromPgid(iter.GetIPinML().GetPgid());
                    UTL_ReportExtValidationWarning(stm.str().c_str());
                }
            }
            else {
                const utl_IPinML& iPins(iter.GetIPinML());
                const int numPins(iPins.GetNumPins());
                if (numPins < allowedTaskIPins.GetNumPins()) {
                    FloatM1D maxClampM1D(numPins);
                    FloatM1D minClampM1D(numPins);
                    cacheMgr.getAllowedDataPerSerializerLoop(dss, iPins, UTL_DeviceSetupTaskEnum::MaxAllowedVoltage, maxClampM1D, minClampM1D);
                    prForceISetup->Write(iPins, UTL_VI_FORCEI_SETUP_STRUCT(UTL_VI_SET_VCLAMPS_TASK, UTL_VOID, UTL_VOID, maxClampM1D, minClampM1D));
                }
                else {                    
                    prForceISetup->Write(allowedTaskIPins, UTL_VI_FORCEI_SETUP_STRUCT(UTL_VI_SET_VCLAMPS_TASK, UTL_VOID, UTL_VOID, maxAllowedM1D, minAllowedM1D));
                }
            }
        }
    }

#ifdef DEVICE_SETUP_DEBUG 
    std::cout << "VIS16_PR_DEVICE_SETUP::executeMaxAllowedVoltage: end" << std::endl;
#endif
}

void VIS16_PR_DEVICE_SETUP::executeMinAllowedVoltage(Vis16DeviceSetupCacheManager & cacheMgr, const UTL_DeviceSetupStruct & dss)
{
#ifdef DEVICE_SETUP_DEBUG 
    std::cout << "VIS16_PR_DEVICE_SETUP::executeMinAllowedVoltage: begin" << std::endl;
#endif
#ifdef TIME_DEBUG
     Region_Timer rt ("DEVICE_SETUP::executeMinAllowedVoltage", __FILE__, __LINE__, "M1D");
#endif
    CSCInstrumentType *instrument(VI_VIS16_DRIVER::GetInstrumentPtr());
    if (instrument == NULL) {
        std::cout << __FILE__ << ": " << __LINE__ << ": " << "Requested a setConnect for an undefined instrument type" << std::endl;
        return;
    }

    const AllowedTaskInfoMap & allowedTaskInfoMap(cacheMgr.getAllowedTaskInfoMap(dss, UTL_DeviceSetupTaskEnum::MinAllowedVoltage));
    if (allowedTaskInfoMap.empty())
        return;
    int allowedTaskIdx(0);
    for (auto it(dss.Tasks.begin()); it != dss.Tasks.end(); ++it) {
        const UTL_DeviceSetupTask& task(*it);
        if (task.TaskEnum != UTL_DeviceSetupTaskEnum::MinAllowedVoltage)
            continue;
        utl_IPinML allowedTaskIPins(UTL_GetInternalPinML(task.Pins));
        const utl_HWAttr& iPinsHwTypes(allowedTaskIPins.GetAllTypes());
        if (!iPinsHwTypes.Contains(VI_VIS16_DRIVER::GetHardwareType())) {
            continue;
        }
        allowedTaskIPins.SetFilter(VI_VIS16_DRIVER::GetHardwareType());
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

        // check to see if we need to execute the MinAllowedVoltage or not
        if (!allowedTaskInfo.rsrc.any())
            return;

        const FloatM1D& maxAllowedM1D(allowedTaskInfo.maxAllowedM1D);
        const FloatM1D& minAllowedM1D(allowedTaskInfo.minAllowedM1D);

#ifdef DEVICE_SETUP_DEBUG
        {
            utl_IPinMLIter pinItr;
            utl_IRFloatM1DIter maxAllowedVoltageItr(maxAllowedM1D, pinItr);
            for (pinItr = allowedTaskIPins.Begin() ; !pinItr.End() ; pinItr++) {
                const int inst((*pinItr).GetInstance());
                const Core::ResourceItem &rsrcItem(pinItr->GetTesterBusResourceItem());
                std::cout << "  inst=" << inst << " chan=" << rsrcItem.getInstrRelativeId() << " maxAllowedVoltage=" << (*maxAllowedVoltageItr) << std::endl;
            }
        }
#endif
#ifdef DEVICE_SETUP_DEBUG
        {
            utl_IPinMLIter pinItr;
            utl_IRFloatM1DIter minAllowedVoltageItr(minAllowedM1D, pinItr);
            for (pinItr = allowedTaskIPins.Begin() ; !pinItr.End() ; pinItr++) {
                const int inst((*pinItr).GetInstance());
                const Core::ResourceItem &rsrcItem(pinItr->GetTesterBusResourceItem());
                std::cout << "  inst=" << inst << " chan=" << rsrcItem.getInstrRelativeId() << " minAllowedVoltage=" << (*minAllowedVoltageItr) << std::endl;
            }
        }
#endif
        // Check the previous force type for extended validation.
        UTL_SERIALIZER serializer(allowedTaskIPins, clampCriteria);
        serializer.SetRedundancyCheck(false);

        UTL_SERIALIZER_DMD_ITER iter(serializer, instrument);
        for (iter.Begin(UTL_SERIALIZER_ITER::ALL_GROUPS, false); !iter.End(); ++iter) {
            const VI_FORCE_TYPE forceType(static_cast<VI_FORCE_TYPE>(iter.GetOldIntValue(CRITERIA_ID_FORCE_TYPE)));

            if (forceType == VI_FORCE_V) {
                if (UTL_DRIVER_MANAGER::IsExtendedValidation()) {
                    std::ostringstream stm;
                    stm << "VIS16: The MinAllowedVoltage are disregarded because the force type is force voltage.\n"
                        << "Pins: " << UTL_GetPinMLFromPgid(iter.GetIPinML().GetPgid());
                    UTL_ReportExtValidationWarning(stm.str().c_str());
                }
            }
            else {
                const utl_IPinML& iPins(iter.GetIPinML());
                const int numPins(iPins.GetNumPins());
                if (numPins < allowedTaskIPins.GetNumPins()) {
                    FloatM1D maxClampM1D(numPins);
                    FloatM1D minClampM1D(numPins);
                    cacheMgr.getAllowedDataPerSerializerLoop(dss, iPins, UTL_DeviceSetupTaskEnum::MinAllowedVoltage, maxClampM1D, minClampM1D);
                    prForceISetup->Write(iPins, UTL_VI_FORCEI_SETUP_STRUCT(UTL_VI_SET_VCLAMPS_TASK, UTL_VOID, UTL_VOID, maxClampM1D, minClampM1D));
                }
                else {                    
                    prForceISetup->Write(allowedTaskIPins, UTL_VI_FORCEI_SETUP_STRUCT(UTL_VI_SET_VCLAMPS_TASK, UTL_VOID, UTL_VOID, maxAllowedM1D, minAllowedM1D));
                }
            }
        }
    }
#ifdef DEVICE_SETUP_DEBUG 
    std::cout << "VIS16_PR_DEVICE_SETUP::executeMinAllowedVoltage: end" << std::endl;
#endif
}

void VIS16_PR_DEVICE_SETUP::executeRemoveSupply(Vis16DeviceSetupCacheManager & cacheMgr, const UTL_DeviceSetupStruct & dss)
{
#ifdef DEVICE_SETUP_DEBUG
    std::cout << "VIS16_PR_DEVICE_SETUP::executeRemoveSupply: begin" << std::endl;
#endif
#ifdef TIME_DEBUG
     Region_Timer rt ("DEVICE_SETUP::executeRemoveSupply", __FILE__, __LINE__, "M1D");
#endif

    for (auto it(dss.Tasks.begin()); it != dss.Tasks.end(); ++it) {
        const UTL_DeviceSetupTask& task(*it);
        if (task.TaskEnum == UTL_DeviceSetupTaskEnum::RemoveSupply) {
            utl_IPinML iPins(UTL_GetInternalPinML(task.Pins));
            const utl_HWAttr& iPinsHwTypes(iPins.GetAllTypes());
            if (iPinsHwTypes.Contains(VI_VIS16_DRIVER::GetHardwareType())) {
                iPins.SetFilter(VI_VIS16_DRIVER::GetHardwareType());
                int const numPins(iPins.GetNumPins());
                // force 0V
                FloatM1D forceM1D(numPins, 0.0);
                // use PAS default range since is smaller than VIS default range
                FloatM1D rangeM1D(numPins);
                FloatM1D maxClampM1D(numPins, VIS16_PR::VIS16_MAX_CURRENT);
                FloatM1D minClampM1D(numPins, VIS16_PR::VIS16_MAX_CURRENT);
                prVForceRange->GetScalar(iPins, rangeM1D);
                prForceVSetup->Write(iPins, UTL_VI_FORCEV_SETUP_STRUCT(UTL_VI_FORCEV_WITH_RANGE_TASK,forceM1D, rangeM1D, maxClampM1D, minClampM1D));
                // gate off
                const VIGateStateM1D gateOffM1D(numPins, VI_GATE_OFF_LOZ);
                prGateState->Write(iPins, gateOffM1D);
                // disconnect
                delayMgr->WaitForSystem(); // make sure the Force 0V in gate off is settle before disconnect
                VIConnectPathM1D pathM1D(numPins, VI_DISCONNECTED);
                VIConnectModeM1D modeM1D(numPins, VI_MODE_LOCAL);
                prConnectSetup->Write(iPins, UTL_VI_CONNECT_STRUCT(UTL_VI_DISCONNECT_TASK, pathM1D, modeM1D, UTL_VOID, false));
            }
        }
    }
#ifdef DEVICE_SETUP_DEBUG
    std::cout << "VIS16_PR_DEVICE_SETUP::executeRemoveSupply: end" << std::endl;
#endif
}

bool VIS16_PR_DEVICE_SETUP::isConnectModeChanged(const utl_IPinML& iPins, const VIConnectModeM1D & modeM1D, UTL::VI_CONNECT_MODE prevConnectMode)
{
#ifdef TIME_DEBUG
     Region_Timer rt ("DEVICE_SETUP::isConnectModeChanged", __FILE__, __LINE__, "M1D");
#endif
    bool isDiff(false);
    utl_IPinMLIter pinItr;
    utl_IREnumM1DIter modeItr(modeM1D, pinItr);
    for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr)
    {
        if (*modeItr != prevConnectMode) {
            isDiff = true;
            break;
        }
    }
    return isDiff;
}

#ifdef DEVICE_SETUP_DEBUG
void VIS16_PR_DEVICE_SETUP::printPropertyCache(const utl_IPinML& iPins, UTL_PROPERTY_ENUM_PM1D<UTL::VI_GATE_STATE> *prop, const std::string & desc) const
{
    std::cout << "gateState:";
    for (utl_IPinMLIter pinItr(iPins.Begin()); !pinItr.End(); ++pinItr)
    {
        const int inst((*pinItr).GetInstance());
        const VI_GATE_STATE gateState(prop->GetCache(inst));
        std::cout << " inst=" << inst
            << " val=" << (gateState == VI_GATE_ON ? "GateOn" : "GateOff");
    }
    std::cout << ", Desc: " << desc << std::endl << std::endl;
}
#endif

#ifdef DEVICE_SETUP_DEBUG
void VIS16_PR_DEVICE_SETUP::printPropertyCache(const utl_IPinML& iPins, UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_PATH> *prop, const std::string & desc) const
{
    std::cout << "connectPath:";
    for (utl_IPinMLIter pinItr(iPins.Begin()); !pinItr.End(); ++pinItr)
    {
        const int inst((*pinItr).GetInstance());
        const VI_CONNECT_PATH connectPath(prop->GetCache(inst));
        std::cout << " inst=" << inst
            << " val=" << (connectPath == VI_TO_DUT ? "Connect" : "Disconnect");
    }
    std::cout << ", Desc: " << desc << std::endl << std::endl;
}
#endif

#ifdef DEVICE_SETUP_DEBUG
void VIS16_PR_DEVICE_SETUP::printPropertyCache(const utl_IPinML& iPins, UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_MODE> *prop, const std::string & desc) const
{
    std::cout << "connectMode:";
    for (utl_IPinMLIter pinItr(iPins.Begin()); !pinItr.End(); ++pinItr)
    {
        const int inst((*pinItr).GetInstance());
        const VI_CONNECT_MODE connectMode(prop->GetCache(inst));
        std::cout << " inst=" << inst
            << " val=" << (connectMode == VI_MODE_LOCAL ? "Local" : (connectMode == VI_MODE_REMOTE ? "Remote" : (connectMode == VI_MODE_VM ? "VM" : "Through")));
    }
    std::cout << ", Desc: " << desc << std::endl << std::endl;
}
#endif

#ifdef DEVICE_SETUP_DEBUG
void VIS16_PR_DEVICE_SETUP::printPropertyCache(const utl_IPinML& iPins, UTL_PROPERTY_ENUM_PM1D<UTL::VI_FORCE_TYPE> *prop, const std::string & desc) const
{
    std::cout << "forceType:";
    for (utl_IPinMLIter pinItr(iPins.Begin()); !pinItr.End(); ++pinItr)
    {
        const int inst((*pinItr).GetInstance());
        const VI_FORCE_TYPE forceType(prop->GetCache(inst));
        std::cout << " inst=" << inst
            << " val=" << (forceType == VI_FORCE_I ? "FI" : "FV");
    }
    std::cout << ", Desc: " << desc << std::endl << std::endl;
}
#endif

#ifdef DEVICE_SETUP_DEBUG
void VIS16_PR_DEVICE_SETUP::printPropertyCache(const utl_IPinML& iPins, UTL_PROPERTY_FLOAT_PM1D *prop, const std::string & levelName, const std::string & desc) const
{
    std::cout << levelName << ":";
    for (utl_IPinMLIter pinItr(iPins.Begin()); !pinItr.End(); ++pinItr)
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

bool VI_VIS16_DRIVER::CapSupport(const std::string& key, const std::string& value)
{
    if (key.compare("devicesetup") == 0) {
        Vis16DeviceSetupCacheManager & cacheMgr(Vis16DeviceSetupCacheManager::Reference());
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

void VI_VIS16_DRIVER::initDeviceSetup(int MaxResources)
{
    prConnectSetup = static_cast<UTL_PROPERTY_STRUCT_PINML*>(GetProperty(VI_PR_CONNECT_SETUP));
    prConnectPath = static_cast<UTL_PROPERTY_ENUM_PM1D<VI_CONNECT_PATH>*>(GetProperty(VI_PR_CONNECT_PATH));
    prConnectMode = static_cast<UTL_PROPERTY_ENUM_PM1D<VI_CONNECT_MODE>*>(GetProperty(VI_PR_HS_CONNECT_MODE));
    prGateState = static_cast<UTL_PROPERTY_ENUM_PM1D<VI_GATE_STATE>*>(GetProperty(VI_PR_GATE_STATE));
    prForceType =  static_cast<UTL_PROPERTY_ENUM_PM1D<VI_FORCE_TYPE>*>(GetProperty(VI_PR_FORCE_TYPE));


    prForceVSetup = static_cast<UTL_PROPERTY_STRUCT_PINML*>(GetProperty(VI_PR_FORCEV_SETUP));
    prVForce = static_cast<UTL_PROPERTY_FLOAT_PM1D*>(GetProperty(VI_PR_VFORCE));
    prVForceRange = static_cast<UTL_PROPERTY_FLOAT_PM1D*>(GetProperty(VI_PR_VFORCE_RANGE));
    prIClampMin = static_cast<UTL_PROPERTY_FLOAT_PM1D*>(GetProperty(VI_PR_ICLAMP_MIN));
    prIClampMax = static_cast<UTL_PROPERTY_FLOAT_PM1D*>(GetProperty(VI_PR_ICLAMP_MAX));

    prForceISetup = static_cast<UTL_PROPERTY_STRUCT_PINML*>(GetProperty(VI_PR_FORCEI_SETUP));
    prIForce = static_cast<UTL_PROPERTY_FLOAT_PM1D*>(GetProperty(VI_PR_IFORCE));
    prIForceRange = static_cast<UTL_PROPERTY_FLOAT_PM1D*>(GetProperty(VI_PR_IFORCE_RANGE));
    prVClampMin = static_cast<UTL_PROPERTY_FLOAT_PM1D*>(GetProperty(VI_PR_VCLAMP_MIN));
    prVClampMax = static_cast<UTL_PROPERTY_FLOAT_PM1D*>(GetProperty(VI_PR_VCLAMP_MAX));

    prMeasureSetup = static_cast<UTL_PROPERTY_STRUCT_PINML*>(GetProperty(VI_PR_MEASURE_SETUP));

    propMgr = GetPropertyManager();

    RegisterProperty(PrDeviceSetup = new VIS16_PR_DEVICE_SETUP(VI_PR_DEVICE_SETUP, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE)));
    PrDeviceSetup->setProperties(MaxResources);
    PrDeviceSetup->initCriteria();
}
