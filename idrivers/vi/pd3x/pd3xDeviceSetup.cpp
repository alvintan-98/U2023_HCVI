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
#include <cmath>
#include "dev/UTLDeviceSetupSupport.h"
#include "UNO_DeviceSetupEnums.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "UTL_LevelsSupport.h"

#include "UTLConnectionManager.h"
//#include "pd3xDriver.h"
#include <UTLDigitalSupport.h>
#include "dev/UTLLevelsDriverSupport.h"
#include "target_name.h"
#include "XDB/Phoenix/derived/registers/PHX_PD3x.h"
#include "testerbus/resource/InstrTypeRsrcIter.h"
#include "testerbus/manager/TesterBusIf.h"
#include "UTLDriverSupport.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiStatusPoolerSupport.h"
#include "support_lib/pd3x/cal_support/PD3xCalData.h" // PD3x Cal File Handler, aka Instrument CalData Facility
#include "testerbus/resource/SitelessHwResource.h"
#include "testerbus/resource/SiteHelper.h"
#include "testerbus/resource/InstrItemRsrcIter.h"

#include "support_lib/pd3x/runtime_manager/runtimeManager.h"

#include "pd3xDeviceSetup.h"
#include "pd3xDriver.h"
#include <math.h>

using namespace LTXC;
using namespace UTL;
using namespace std;

using namespace LTXC::PD3x;
using namespace LTXC::PHX_PD3x;
using namespace LTXC::PHX_PD3x::SEG1;
using namespace LTXC::PHX_PD3x::SEG1::PD3;
using LTXC::Cosmos::MicroSecDelay;

namespace LTXC
{
namespace PD3x
{
//////////////////////////////////////////////////////////////////////////////
template<typename T>
std::ostream& operator<<(std::ostream &out, const set<T> &value)
{
    out << "set [";
    for (const auto &item : value)
    {
        out << item << ", ";
    }
    out << "]";
    return out;
}


////////////////////////////////////////////////////////////////////////////////
//
template<typename T>
std::ostream& operator<<(std::ostream &out, const vector<T> &value)
{
    out << "vec [";
    for (const auto &item : value)
    {
        out << item << ", ";
    }
    out << "]";
    return out;
}


///////////////////////////////////////////////////////////////////////////////
//
InvalidSetup::InvalidSetup(const char *format, ...)
{
    char text[1024];
    va_list arglist;
    va_start(arglist, format);
    vsnprintf(text, sizeof(text), format, arglist);
    va_end(arglist);
    string::operator=(text);
}

///////////////////////////////////////////////////////////////////////////////
//
PinTypeConstraintsCache* PinTypeConstraintsCache::getInstance()
{
    static PinTypeConstraintsCache *cache = new PinTypeConstraintsCache();
    return cache;
}

double PinTypeConstraintsCache::getMinVoltage(const utl_PinSRec &srec)
{
    int instance = srec.GetInstance();
    if (minVoltage.find(instance) == minVoltage.end()) getPinTypeConstraints(srec);
    return minVoltage[instance];
}
double PinTypeConstraintsCache::getMaxVoltage(const utl_PinSRec &srec)
{
    int instance = srec.GetInstance();
    if (maxVoltage.find(instance) == maxVoltage.end()) getPinTypeConstraints(srec);
    return maxVoltage[instance];
}
double PinTypeConstraintsCache::getMinCurrent(const utl_PinSRec &srec)
{
    int instance = srec.GetInstance();
    if (minCurrent.find(instance) == minCurrent.end()) getPinTypeConstraints(srec);
    return minCurrent[instance];
}
double PinTypeConstraintsCache::getMaxCurrent(const utl_PinSRec &srec)
{
    int instance = srec.GetInstance();
    if (maxCurrent.find(instance) == maxCurrent.end()) getPinTypeConstraints(srec);
    return maxCurrent[instance];
}

void PinTypeConstraintsCache::getPinTypeConstraints(const utl_PinSRec &srec)
{
    int instance = srec.GetInstance();
    maxVoltage[instance] = NAN;
    minVoltage[instance] = NAN;
    maxCurrent[instance] = NAN;
    minCurrent[instance] = NAN;

    FloatS cmin, cmax;
    UTLPinType pinType(UTLPinTypeStruct(srec.GetPinTypeID()).PinTypeObjID);

    pinType.GetUserConstraints(PINTYPE_VOLTAGE, cmin, cmax);
    if (cmax != UTL_VOID) maxVoltage[instance] = +fabs((double) cmax);
    if (cmin != UTL_VOID) minVoltage[instance] = -fabs((double) cmin);

    pinType.GetUserConstraints(PINTYPE_CURRENT, cmin, cmax);
    if (cmax != UTL_VOID) maxCurrent[instance] = +fabs((double) cmax);
    if (cmin != UTL_VOID) minCurrent[instance] = -fabs((double) cmin);
}

PinTypeConstraintsCache::PinTypeConstraintsCache()
{

}


///////////////////////////////////////////////////////////////////////////////
//
double getCache(Cache<double>& cache, int instance)
{
    if (cache.data.size() <= (size_t)instance) cache.data.resize(instance + cache.increment, NAN);
    return cache.data[instance];
}

///////////////////////////////////////////////////////////////////////////////
//
void setCache(Cache<double>& cache, int instance, double value)
{
    if (cache.data.size() <= (size_t)instance) cache.data.resize(instance + cache.increment, NAN);
    cache.data[instance] = value;
}

///////////////////////////////////////////////////////////////////////////////
//
bool getCache(Cache<bool>& cache, int instance)
{
    if (cache.data.size() <= (size_t)instance) cache.data.resize(instance + cache.increment, false);
    return cache.data[instance];
}

///////////////////////////////////////////////////////////////////////////////
//
void setCache(Cache<bool>& cache, int instance, bool value)
{
    if (cache.data.size() <= (size_t)instance) cache.data.resize(instance + cache.increment, false);
    cache.data[instance] = value;
}

///////////////////////////////////////////////////////////////////////////////
//
void setFlag(Cache<int> &cache , int instance, int flag)
{
    if (cache.data.size() <= (size_t)instance) cache.data.resize(instance + cache.increment, 0);
    cache.data[instance] |= 1 << flag;
}

///////////////////////////////////////////////////////////////////////////////
//
bool getFlag(Cache<int> &cache ,int instance, int flag)
{
    if (cache.data.size() <= (size_t)instance) cache.data.resize(instance + cache.increment, 0);
    return cache.data[instance] & (1 << flag);
}
///////////////////////////////////////////////////////////////////////////////
//
#if 1
FloatM1D getFloatM1D(Cache<double> &cache, const utl_IPinML &pins)
{
    FloatM1D value(pins.GetNumPins());

    utl_IPinMLIter pinIter;
    utl_IRWFloatM1DIter valueIter(value, pinIter);

    for (pinIter = pins.Begin(); !pinIter.End(); ++pinIter)
    {
        int instance = pinIter->GetInstance();
        *valueIter = getCache(cache,pinIter->GetInstance());
    }
    return value;
}
#endif
///////////////////////////////////////////////////////////////////////////////
//
void setCache(Cache<double>& cache, const utl_IPinML &pins, const FloatM& value)
{
    for (utl_IPinMLIter pinIter = pins.Begin(); !pinIter.End(); ++pinIter)
    {
        setCache(cache, pinIter->GetInstance(), (double) value[pinIter->GetSite()]);
    }
}

///////////////////////////////////////////////////////////////////////////////
//
void setCache(Cache<bool> &cache, const utl_IPinML &pins, bool value)
{
    for (utl_IPinMLIter pinIter = pins.Begin(); !pinIter.End(); ++pinIter)
    {
        setCache(cache, pinIter->GetInstance(), value);
    }
}

///////////////////////////////////////////////////////////////////////////////
//
void setCache(Cache<double>& cache,  const utl_IPinML &pins, const FloatM& value, Cache<bool> & rtvFlags)
{

    for (utl_IPinMLIter pinIter = pins.Begin(); !pinIter.End(); ++pinIter)
    {
        int instance = pinIter->GetInstance();
        if (getCache(rtvFlags, instance))
        {
            setCache(cache, instance, (double) value[pinIter->GetSite()]);
        }
    }
}


///////////////////////////////////////////////////////////////////////////////
//
void setCache(Cache<double> &cache, const utl_PinSRec &srec, double value)
{
    setCache(cache, srec.GetInstance(), value);
}

///////////////////////////////////////////////////////////////////////////////
//
double getCache(Cache<double> &cache, const utl_PinSRec &srec)
{
    return getCache(cache, srec.GetInstance());
}

////////////////////////////////////////////////////////////////////////////////
//
template<typename Type>
std::ostream& operator<<(std::ostream &out, const Cache<Type> &cache)
{
    out << "[";
    for (const auto &item : cache.data)
    {
        out << item << ", ";
    }
    out << "]";
    return out;
}


////////////////////////////////////////////////////////////////////////////////
//
template<typename Type>
std::ostream& operator<<(std::ostream &out, const LTXC::Core::ResourceMemory<Type>& memory)
{
    out<<endl << "{" <<endl;
    for (auto memIter = memory.iteratePerValue(); !memIter.atEnd(); ++memIter)
    {
        out <<"   " <<memIter.data()<<": [ "<<memIter.getResource()<<" ]"<<endl;
    }
    out << "}"<<endl;
    return out;
}

///////////////////////////////////////////////////////////////////////////////
//
template<typename PROPERTY>
bool validateProperty(PROPERTY *property, const utl_IPinML &pins, const FloatM1D &values)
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
//@formatter:off
                switch (property->GetID())
                {
                    case VI_PR_VFORCE:         throw InvalidSetup("%s: The SetVoltage value %gV for pin \"%s\" is out of constraints [%gV, %gV]", property->GetDriver()->GetDriverName(), value, (const char*) srec.GetPinName(), minValue, maxValue);
                    case VI_PR_VFORCE_RANGE:   throw InvalidSetup("%s: The MaxExpectedVoltage value %gV for pin \"%s\" is out of constraints [%gV, %gV]", property->GetDriver()->GetDriverName(), value, (const char*) srec.GetPinName(), minValue, maxValue);
                    case VI_PR_VCLAMP_MAX:     throw InvalidSetup("%s: The MaxAllowedVoltage value = %gV for pin \"%s\" is out of constraints  [%gV, %gV]", property->GetDriver()->GetDriverName(), value, (const char*) srec.GetPinName(), minValue, maxValue);
                    case VI_PR_VCLAMP_MIN:     throw InvalidSetup("%s: The MinAllowedVoltage value = %gV for pin \"%s\" is out of constraints  [%gV, %gV]", property->GetDriver()->GetDriverName(), value, (const char*) srec.GetPinName(), minValue, maxValue);
                    case VI_PR_IFORCE:         throw InvalidSetup("%s: The SetCurrent value = %gA for pin \"%s\" is out of constraints [%gA, %gA]", property->GetDriver()->GetDriverName(), value, (const char*) srec.GetPinName(), minValue, maxValue);
                    case VI_PR_IFORCE_RANGE:   throw InvalidSetup("%s: The MaxExpectedCurrent value %gV for pin \"%s\" is out of constraints [%gV, %gV]", property->GetDriver()->GetDriverName(), value, (const char*) srec.GetPinName(), minValue, maxValue);
                    case VI_PR_ICLAMP_MAX:     throw InvalidSetup("%s: The MaxAllowedCurrent value = %gA for pin \"%s\" is out of constraints  [%gA, %gA]", property->GetDriver()->GetDriverName(), value, (const char*) srec.GetPinName(), minValue, maxValue);
                    case VI_PR_ICLAMP_MIN:     throw InvalidSetup("%s: The MinAllowedCurrent value = %gA for pin \"%s\" is out of constraints  [%gA, %gA]", property->GetDriver()->GetDriverName(), value, (const char*) srec.GetPinName(), minValue, maxValue);
                    default:                   throw InvalidSetup("%s: The parameter value = %gA for pin \"%s\" is out of \"%s\" constraints  [%gA, %gA]", property->GetDriver()->GetDriverName(), value, (const char*) srec.GetPinName(), (const char*) property->GetName(), minValue, maxValue);
                }
//@formatter:on
}            }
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
                    case VI_PR_ICLAMP_MAX://
                        value = fabs(value);
                    break;
                    case VI_PR_VCLAMP_MIN://
                    case VI_PR_ICLAMP_MIN://
                        value = -fabs(value);
                    break;
                        default:
                    break;
                }

                if (maxValue < value or minValue > value)
                {
                    switch (property->GetID())
                    {
                        //@formatter:off
                        case VI_PR_VFORCE: throw InvalidSetup("%s: The SetVoltage value %gV for pin \"%s\" is out of constraints [%gV, %gV]", property->GetDriver()->GetDriverName(), value, (const char*) srec.GetPinName(), minValue, maxValue);
                        case VI_PR_VFORCE_RANGE: throw InvalidSetup("%s: The MaxExpectedVoltage value %gV for pin \"%s\" is out of constraints [%gV, %gV]", property->GetDriver()->GetDriverName(), value, (const char*) srec.GetPinName(), minValue, maxValue);
                        case VI_PR_VCLAMP_MAX: throw InvalidSetup("%s: The MaxAllowedVoltage value = %gV for pin \"%s\" is out of constraints  [%gV, %gV]", property->GetDriver()->GetDriverName(), value, (const char*) srec.GetPinName(), minValue, maxValue);
                        case VI_PR_VCLAMP_MIN: throw InvalidSetup("%s: The MinAllowedVoltage value = %gV for pin \"%s\" is out of constraints  [%gV, %gV]", property->GetDriver()->GetDriverName(), value, (const char*) srec.GetPinName(), minValue, maxValue);
                        case VI_PR_IFORCE: throw InvalidSetup("%s: The SetCurrent value = %gA for pin \"%s\" is out of constraints [%gA, %gA]", property->GetDriver()->GetDriverName(), value, (const char*) srec.GetPinName(), minValue, maxValue);
                        case VI_PR_IFORCE_RANGE: throw InvalidSetup("%s: The MaxExpectedCurrent value %gA for pin \"%s\" is out of constraints [%gA, %gA]", property->GetDriver()->GetDriverName(), value, (const char*) srec.GetPinName(), minValue, maxValue);
                        case VI_PR_ICLAMP_MAX: throw InvalidSetup("%s: The MaxAllowedCurrent value = %gA for pin \"%s\" is out of constraints  [%gA, %gA]", property->GetDriver()->GetDriverName(), value, (const char*) srec.GetPinName(), minValue, maxValue);
                        case VI_PR_ICLAMP_MIN: throw InvalidSetup("%s: The MinAllowedCurrent value = %gA for pin \"%s\" is out of constraints  [%gA, %gA]", property->GetDriver()->GetDriverName(), value, (const char*) srec.GetPinName(), minValue, maxValue);
                        default: throw InvalidSetup("%s: The parameter value = %g for pin \"%s\" is out of \"%s\" constraints  [%g, %g]", property->GetDriver()->GetDriverName(), value, (const char*) srec.GetPinName(), (const char*) property->GetName(), minValue, maxValue);
                        //@formatter:on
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
            case VI_PR_VFORCE_RANGE:  //
                maxValue = PinTypeConstraintsCache::getInstance()->getMaxVoltage(srec);
                minValue = PinTypeConstraintsCache::getInstance()->getMinVoltage(srec);
            break;
            case VI_PR_IFORCE:  //
            case VI_PR_IFORCE_RANGE:  //
                maxValue = PinTypeConstraintsCache::getInstance()->getMaxCurrent(srec);
                minValue = PinTypeConstraintsCache::getInstance()->getMinCurrent(srec);
            break;
            default:  // we do not check other than above parameters against pin type constrains
                maxValue = NAN;
                minValue = NAN;
            break;
        }

        // Any comparison(s) with NAN is false. If we keep the NANs on the right side of checks: maxValue < value or minValue > value will not trigger error
        // when both or either of them are  not defined.
        if (maxValue < value or minValue > value)
        {
            //@formatter:off
            switch (property->GetID())
            {
                case VI_PR_VFORCE:        throw InvalidSetup("%s: The SetVoltage value %gV for pin \"%s\" is out of PinType constraints [%gV, %gV]", property->GetDriver()->GetDriverName(), value, (const char*) srec.GetPinName(), minValue, maxValue);
                case VI_PR_IFORCE:        throw InvalidSetup("%s: The SetCurrent value = %gA for pin \"%s\" is out of PinType constraints [%gA, %gA]", property->GetDriver()->GetDriverName(), value, (const char*) srec.GetPinName(), minValue, maxValue);
                case VI_PR_VFORCE_RANGE:  throw InvalidSetup("%s: The V Range value %gV for pin \"%s\" is out of PinType constraints [%gV, %gV]", property->GetDriver()->GetDriverName(), value, (const char*) srec.GetPinName(), minValue, maxValue);
                case VI_PR_IFORCE_RANGE:  throw InvalidSetup("%s: The I Range value = %gA for pin \"%s\" is out of PinType constraints [%gA, %gA]", property->GetDriver()->GetDriverName(), value, (const char*) srec.GetPinName(), minValue, maxValue);
                default:
                    break;
            }
                                                //@formatter:on
}        }
    return true;
}

///////////////////////////////////////////////////////////////////////////////
//
VI_DEVICE_SETUP *VI_DEVICE_SETUP::ptr;

///////////////////////////////////////////////////////////////////////////////
//
VI_DEVICE_SETUP::VI_DEVICE_SETUP(UTL_DRIVER *driver, int numResources) :
        UTL_PROPERTY_STRUCT_PINML(VI_PR_DEVICE_SETUP, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE)),
        drv(driver)
{
    prConnectSetup = static_cast<UTL_PROPERTY_STRUCT_PINML*>(drv->GetProperty(VI_PR_CONNECT_SETUP));
    prConnectPath = static_cast<UTL_PROPERTY_ENUM_PM1D<VI_CONNECT_PATH>*>(drv->GetProperty(VI_PR_CONNECT_PATH));
    prConnectMode = static_cast<UTL_PROPERTY_ENUM_PM1D<VI_CONNECT_MODE>*>(drv->GetProperty(VI_PR_HS_CONNECT_MODE));
    prGateState = static_cast<UTL_PROPERTY_ENUM_PM1D<VI_GATE_STATE>*>(drv->GetProperty(VI_PR_GATE_STATE));
    prForceType = static_cast<UTL_PROPERTY_ENUM_PM1D<VI_FORCE_TYPE>*>(drv->GetProperty(VI_PR_FORCE_TYPE));

    prForceVSetup = static_cast<UTL_PROPERTY_STRUCT_PINML*>(drv->GetProperty(VI_PR_FORCEV_SETUP));
    prVForce = static_cast<UTL_PROPERTY_FLOAT_PM1D*>(drv->GetProperty(VI_PR_VFORCE));
    prVForceRange = static_cast<UTL_PROPERTY_FLOAT_PM1D*>(drv->GetProperty(VI_PR_VFORCE_RANGE));
    prIClampMin = static_cast<UTL_PROPERTY_FLOAT_PM1D*>(drv->GetProperty(VI_PR_ICLAMP_MIN));
    prIClampMax = static_cast<UTL_PROPERTY_FLOAT_PM1D*>(drv->GetProperty(VI_PR_ICLAMP_MAX));

    prForceISetup = static_cast<UTL_PROPERTY_STRUCT_PINML*>(drv->GetProperty(VI_PR_FORCEI_SETUP));
    prIForce = static_cast<UTL_PROPERTY_FLOAT_PM1D*>(drv->GetProperty(VI_PR_IFORCE));
    prIForceRange = static_cast<UTL_PROPERTY_FLOAT_PM1D*>(drv->GetProperty(VI_PR_IFORCE_RANGE));
    prVClampMin = static_cast<UTL_PROPERTY_FLOAT_PM1D*>(drv->GetProperty(VI_PR_VCLAMP_MIN));
    prVClampMax = static_cast<UTL_PROPERTY_FLOAT_PM1D*>(drv->GetProperty(VI_PR_VCLAMP_MAX));

    prMeasureSetup = static_cast<UTL_PROPERTY_STRUCT_PINML*>(drv->GetProperty(VI_PR_MEASURE_SETUP));

    if (prForceVSetup == 0 or prVForce == 0)
    {
        prForceVSetup = 0;
        prVForce = 0;
        prVForceRange = 0;
        prIClampMin = 0;
        prIClampMax = 0;
        prForceType = 0;
    }

    if (prForceISetup == 0 or prIForce == 0)
    {
        prForceISetup = 0;
        prIForce = 0;
        prIForceRange = 0;
        prVClampMin = 0;
        prVClampMax = 0;
        prForceType = 0;
    }
}

///////////////////////////////////////////////////////////////////////////////
//
VI_DEVICE_SETUP::~VI_DEVICE_SETUP()
{
}

///////////////////////////////////////////////////////////////////////////////
//
void VI_DEVICE_SETUP::Write(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value)
{

    const UTL_DeviceSetupStruct &deviceSetup((const UTL_DeviceSetupStruct&) value);

    try
    {
        //@formatter:off
        switch (deviceSetup.Action)
        {
            case UTL_DeviceSetupTaskAction::PREP:     prepare(deviceSetup);  break;
            case UTL_DeviceSetupTaskAction::EXECUTE:  execute(deviceSetup);  break;
            case UTL_DeviceSetupTaskAction::CLEAR:    remove(deviceSetup);   break;
            case UTL_DeviceSetupTaskAction::DUMP:     dump(deviceSetup);     break;
            default:
                throw InvalidSetup("%s: Unsupported DeviceSetup action %ds", drv->GetDriverName(), (int) (deviceSetup.Action));
            break;
        }
        //@formatter:on
    }
    catch (const InvalidSetup& error)
    {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, (error + "\n" + deviceSetup.Tasks[0].CxtInfo).c_str());
    }
}

///////////////////////////////////////////////////////////////////////////////
//
bool VI_DEVICE_SETUP::validateVForce(const utl_IPinML &pins, const FloatM1D &values)
{
    return validateProperty(prVForce, pins, values);
}

///////////////////////////////////////////////////////////////////////////////
//
bool VI_DEVICE_SETUP::validateIForce(const utl_IPinML &pins, const FloatM1D &values)
{
    return validateProperty(prIForce, pins, values);
}

///////////////////////////////////////////////////////////////////////////////
//
bool VI_DEVICE_SETUP::validateVRange(const utl_IPinML &pins, const FloatM1D &values)
{
    return validateProperty(prVForceRange, pins, values);
}

///////////////////////////////////////////////////////////////////////////////
//
bool VI_DEVICE_SETUP::validateIRange(const utl_IPinML &pins, const FloatM1D &values)
{
    return validateProperty(prIForceRange, pins, values);
}

///////////////////////////////////////////////////////////////////////////////
//
bool VI_DEVICE_SETUP::validateVClampMin(const utl_IPinML &pins, const FloatM1D &values)
{
    return validateProperty(prVClampMin, pins, values);
}

///////////////////////////////////////////////////////////////////////////////
//
bool VI_DEVICE_SETUP::validateIClampMin(const utl_IPinML &pins, const FloatM1D &values)
{
    return validateProperty(prIClampMin, pins, values);
}

///////////////////////////////////////////////////////////////////////////////
//
bool VI_DEVICE_SETUP::validateVClampMax(const utl_IPinML &pins, const FloatM1D &values)
{
    return validateProperty(prVClampMax, pins, values);
}

///////////////////////////////////////////////////////////////////////////////
//
bool VI_DEVICE_SETUP::validateIClampMax(const utl_IPinML &pins, const FloatM1D &values)
{
    return validateProperty(prIClampMax, pins, values);
}



///////////////////////////////////////////////////////////////////////////////
//
bool VI_DEVICE_SETUP::validateVForceSetup(const utl_IPinML &pins, CacheOfDoubles &force, CacheOfDoubles &range)
{
    for (utl_IPinMLIter pinIter = pins.Begin(); !pinIter.End(); ++pinIter)
    {
        int instance = pinIter->GetInstance();
        if (fabs(getCache(force, instance)) > fabs(getCache(range, instance)))
        {
            throw InvalidSetup("%s: The SetVoltage value = %gV for pin \"%s\" is greater than MaxExpectedVoltage value = %gV", prVForce->GetDriver()->GetDriverName(), getCache(force, instance), (const char*) pinIter->GetPinName(), getCache(range, instance));
        }
    }
    return true;
}

///////////////////////////////////////////////////////////////////////////////
//
bool VI_DEVICE_SETUP::validateIForceSetup(const utl_IPinML &pins, CacheOfDoubles &force, CacheOfDoubles &range)
{
    for (utl_IPinMLIter pinIter = pins.Begin(); !pinIter.End(); ++pinIter)
    {
        int instance = pinIter->GetInstance();
        if (fabs(getCache(force, instance)) > fabs(getCache(range, instance)))
        {
            throw InvalidSetup("%s: The SetCurrent value = %gA for pin \"%s\" is greater than MaxExpectedCurrent value = %gA", prIForce->GetDriver()->GetDriverName(), getCache(force, instance), (const char*) pinIter->GetPinName(), getCache(range, instance));
        }
    }
    return true;
}

///////////////////////////////////////////////////////////////////////////////
// Intentionally left blank
void VI_DEVICE_SETUP::promoteVForce(const utl_IPinML &pins,CacheOfDoubles& cache)
{
}

///////////////////////////////////////////////////////////////////////////////
// Intentionally left blank
void VI_DEVICE_SETUP::promoteIForce(const utl_IPinML &pins,CacheOfDoubles& cache)
{
}

///////////////////////////////////////////////////////////////////////////////
// Intentionally left blank
void VI_DEVICE_SETUP::promoteVRange(const utl_IPinML &pins, CacheOfDoubles& cache)
{
}

///////////////////////////////////////////////////////////////////////////////
// Intentionally left blank
void VI_DEVICE_SETUP::promoteIRange(const utl_IPinML &pins, CacheOfDoubles& cache)
{
}

///////////////////////////////////////////////////////////////////////////////
//
void VI_DEVICE_SETUP::promoteVClamp(const utl_IPinML &pins, CacheOfDoubles& clampMin, CacheOfDoubles& clampMax, Cache<int>& flags)
{
    for (utl_IPinMLIter pinIter = pins.Begin(); !pinIter.End(); ++pinIter)
    {
        int instance  = pinIter->GetInstance();

        if (getFlag(flags, instance, MaxAllowedVoltage)) setCache(clampMax, instance,  abs(getCache(clampMax, instance)));
        if (getFlag(flags, instance, MinAllowedVoltage)) setCache(clampMin, instance,  -abs(getCache(clampMin, instance)));
        if (not getFlag(flags, instance, MinAllowedVoltage) and getFlag(flags, instance, MaxAllowedVoltage)) setCache(clampMin, instance, -abs(getCache(clampMax, instance)));
        if (not getFlag(flags, instance, MaxAllowedVoltage) and getFlag(flags, instance, MinAllowedVoltage)) setCache(clampMax, instance,  abs(getCache(clampMin, instance)));
    }
}

///////////////////////////////////////////////////////////////////////////////
//
void VI_DEVICE_SETUP::promoteIClamp(const utl_IPinML &pins, CacheOfDoubles& clampMin, CacheOfDoubles& clampMax, Cache<int>& flags)
{
    for (utl_IPinMLIter pinIter = pins.Begin(); !pinIter.End(); ++pinIter)
    {
        int instance  = pinIter->GetInstance();

        if (not getFlag(flags, instance, MinAllowedCurrent) and getFlag(flags, instance, MaxAllowedCurrent)) setCache(clampMin, instance, -abs(getCache(clampMax, instance)));
        if (not getFlag(flags, instance, MaxAllowedCurrent) and getFlag(flags, instance, MinAllowedCurrent)) setCache(clampMax, instance,  abs(getCache(clampMin, instance)));


        if (getFlag(flags, instance, MinAllowedCurrent) and getFlag(flags, instance, MaxAllowedCurrent))
        {
            double value = max(abs(getCache(clampMin, instance)), abs(getCache(clampMax, instance)));
            setCache(clampMin, instance, -value);
            setCache(clampMax, instance, +value);
        }
    }
}


///////////////////////////////////////////////////////////////////////////////
//
template<typename PROPERTY>
void VI_DEVICE_SETUP::updatePropertyCache(const utl_IPinML &pins, PROPERTY *property, CacheOfDoubles& cache)
{
    for (utl_IPinMLIter pinIter = pins.Begin(); !pinIter.End(); ++pinIter)
    {
        int instance = pinIter->GetInstance();
        property->SetCache(instance, getCache(cache, instance));
    }
}

///////////////////////////////////////////////////////////////////////////////
//
template<typename PROPERTY, typename T>
void VI_DEVICE_SETUP::updatePropertyCache(const utl_IPinML &pins, PROPERTY *property, T value)
{
    for (utl_IPinMLIter pinIter = pins.Begin(); !pinIter.End(); ++pinIter)
    {
        int instance = pinIter->GetInstance();
        property->SetCache(instance, value);
    }
}


void VI_DEVICE_SETUP::setStaticResourses(const utl_IPinML &pins, LTXC::Core::ResourceMemory<double> &memory, CacheOfDoubles &cache, CacheOfBools& rtvFlags)
{
    for (utl_IPinMLIter pinIter = pins.Begin(); !pinIter.End(); ++pinIter)
    {
        int instance = pinIter->GetInstance();
        if (!getCache(rtvFlags,instance))
        {
            const Core::ResourceItem &resourceItem(pinIter->GetTesterBusResourceItem());
            memory.assign(resourceItem, getCache(cache, instance));
        }
    }
}

void VI_DEVICE_SETUP::setStaticResourses(const utl_IPinML &pins, LTXC::Core::ResourceMemory<VI_CONNECT_PATH> &memory, VI_CONNECT_PATH value)
{
    for (utl_IPinMLIter pinIter = pins.Begin(); !pinIter.End(); ++pinIter)
    {
        const Core::ResourceItem &resourceItem(pinIter->GetTesterBusResourceItem());
        memory.assign(pinIter->GetTesterBusResourceItem(), value);
    }
}



void VI_DEVICE_SETUP::setRtvResourses(const utl_IPinML &pins, LTXC::Core::ResourceMemory<double> &memory, CacheOfDoubles &cache, CacheOfBools& rtvFlags)
{
    memory.clear();
    for (utl_IPinMLIter pinIter = pins.Begin(); !pinIter.End(); ++pinIter)
    {
        int instance = pinIter->GetInstance();
        if (getCache(rtvFlags,instance))
        {
            const Core::ResourceItem &resourceItem(pinIter->GetTesterBusResourceItem());
            memory.assign(resourceItem, getCache(cache, instance));
        }
    }
}

///////////////////////////////////////////////////////////////////////////////
//
void VI_DEVICE_SETUP::setVForce(Core::Register &reg, const LTXC::Core::ResourceMemory<double> &memory)
{
    for (auto memIter = memory.iteratePerValue(); !memIter.atEnd(); ++memIter)
    {
        unsigned int value = convertDouble2Int(memIter.data(), PE_FV_REF_VAL_LSB, PE_FV_REF_VAL);
        for (Core::SegmentRsrcIter segIter = memIter.getResource(); !segIter.atEnd(); ++segIter)
        {
            reg.setResource(*segIter);
            reg.write(PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_WE | ((1 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));

            reg.write(PE_FV_REF, value);
            reg.write(PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN_WE | ((1 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
//            reg.write(PE_DUT_CONNECT, PE_DUT_CONNECT_MEASURE_WE | ((1 << PE_DUT_CONNECT_MEASURE_OFFSET) & PE_DUT_CONNECT_MEASURE));
        }
    }
}

///////////////////////////////////////////////////////////////////////////////
//
void VI_DEVICE_SETUP::setIForce(Core::Register &reg, const LTXC::Core::ResourceMemory<double> &memory)
{
    for (auto memIter = memory.iteratePerValue(); !memIter.atEnd(); ++memIter)
    {
        unsigned int value = convertDouble2Int(memIter.data(),   PE_FI_REF_VAL_LSB, PE_FI_REF_VAL);
        for (Core::SegmentRsrcIter segIter = memIter.getResource(); !segIter.atEnd(); ++segIter)
        {
            reg.setResource(*segIter);
            reg.write(PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_WE | ((1 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
            reg.write(PE_FI_REF, value);
            reg.write(PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN_WE | ((2 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
        }
    }
}

///////////////////////////////////////////////////////////////////////////////
//
void VI_DEVICE_SETUP::setVRange(Core::Register &reg, const LTXC::Core::ResourceMemory<double> &memory)
{
}

///////////////////////////////////////////////////////////////////////////////
//
void VI_DEVICE_SETUP::setIRange(Core::Register &reg, const LTXC::Core::ResourceMemory<double> &memory)
{
}
///////////////////////////////////////////////////////////////////////////////
//
void VI_DEVICE_SETUP::setVClamp(Core::Register &reg, const LTXC::Core::ResourceMemory<double> &clampMin, const LTXC::Core::ResourceMemory<double> &clampMax)
{

    for (auto memIter = clampMax.iteratePerValue(); !memIter.atEnd(); ++memIter)
    {
        unsigned int value = convertDouble2Int(memIter.data(), PE_VCH_REF_VAL_LSB, PE_VCH_REF_VAL);
        for (Core::SegmentRsrcIter segIter = memIter.getResource(); !segIter.atEnd(); ++segIter)
        {
            reg.setResource(*segIter);
            reg.write(PE_VCH_REF, value);
        }
    }

    for (auto memIter = clampMin.iteratePerValue(); !memIter.atEnd(); ++memIter)
    {
        unsigned int value = convertDouble2Int(memIter.data(), PE_VCL_REF_VAL_LSB, PE_VCL_REF_VAL);
        for (Core::SegmentRsrcIter segIter = memIter.getResource(); !segIter.atEnd(); ++segIter)
        {
            reg.setResource(*segIter);
            reg.write(PE_VCL_REF, value);
        }
    }
}

///////////////////////////////////////////////////////////////////////////////
//
void VI_DEVICE_SETUP::setIClamp(Core::Register &reg, const LTXC::Core::ResourceMemory<double> &clampMin, const LTXC::Core::ResourceMemory<double> &clampMax)
{
    for (auto memIter = clampMax.iteratePerValue(); !memIter.atEnd(); ++memIter)
    {
        unsigned int value = convertDouble2Int(memIter.data(), PE_ICLAMP_REF_VAL_LSB);
        for (Core::SegmentRsrcIter segIter = memIter.getResource(); !segIter.atEnd(); ++segIter)
        {
            reg.setResource(*segIter);
            reg.write(PE_ICLAMP_REF, value);
        }
    }
}

///////////////////////////////////////////////////////////////////////////////
//

void VI_DEVICE_SETUP::setDisconnected(Core::Register &reg, const LTXC::Core::ResourceMemory<VI_CONNECT_PATH> &memory)
{
    for (auto memIter = memory.iteratePerValue(); !memIter.atEnd(); ++memIter)
    {
        for (Core::SegmentRsrcIter segIter = memIter.getResource(); !segIter.atEnd(); ++segIter)
        {
            reg.setResource(*segIter);
            reg.write(PE_FV_REF, 0);
            reg.write(PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_EN_WE | ((1 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
            reg.write(PE_DUT_CONNECT, PE_DUT_CONNECT_PMU_CONNECT_WE | ((0 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT));
        }
    }
}

///////////////////////////////////////////////////////////////////////////////
//
void VI_DEVICE_SETUP::prepare(const UTL_DeviceSetupStruct &deviceSetup)
{

    auto& setup = Setups[deviceSetup.UniqueID];
    set<int> vForce, iForce, vRange, iRange, vClamps, iClamps;

    try
    {
        for (const auto &task : deviceSetup.Tasks)
        {
            utl_IPinML pins(UTL_GetInternalPinML(task.Pins));
            if (drv->GetHWTypeFilter().Contains(pins.GetHWTypes(0)))
            {
                pins.SetFilter(drv->GetHWTypeFilter());
                int numPins = pins.GetNumPins();

                /////////////////////////////////////////////////////////////////////////////////////////
                // Setting up caches
                switch ((int) task.TaskEnum)
                {
                    //@formatter:off
                    case SetVoltage:         setCache(setup.params.vForce,    pins, static_cast<const FloatM&>(task.Value));  break;
                    case SetCurrent:         setCache(setup.params.iForce,    pins, static_cast<const FloatM&>(task.Value));  break;
                    case MaxExpectedVoltage: setCache(setup.params.vRange,    pins, static_cast<const FloatM&>(task.Value));  break;
                    case MaxExpectedCurrent: setCache(setup.params.iRange,    pins, static_cast<const FloatM&>(task.Value));  break;
                    case MaxAllowedVoltage:  setCache(setup.params.vClampMax, pins, static_cast<const FloatM&>(task.Value));  break;
                    case MaxAllowedCurrent:  setCache(setup.params.iClampMax, pins, static_cast<const FloatM&>(task.Value));  break;
                    case MinAllowedVoltage:  setCache(setup.params.vClampMin, pins, static_cast<const FloatM&>(task.Value));  break;
                    case MinAllowedCurrent:  setCache(setup.params.iClampMin, pins, static_cast<const FloatM&>(task.Value));  break;
                    default: break;
                    //@formatter:on
                }

                /////////////////////////////////////////////////////////////////////////////////////////
                // Setting up rtv bits;
                switch ((int) task.TaskEnum)
                {
                    //@formatter:off
                    case SetVoltage:           setCache(setup.rtv.vForce,    pins, task.RtvFlag);  break;
                    case SetCurrent:           setCache(setup.rtv.iForce,    pins, task.RtvFlag);  break;
                    case MaxExpectedVoltage:   setCache(setup.rtv.vRange,    pins, task.RtvFlag);  break;
                    case MaxExpectedCurrent:   setCache(setup.rtv.iRange,    pins, task.RtvFlag);  break;
                    case MaxAllowedVoltage:    setCache(setup.rtv.vClampMax, pins, task.RtvFlag);  break;
                    case MaxAllowedCurrent:    setCache(setup.rtv.iClampMax, pins, task.RtvFlag);  break;
                    case MinAllowedVoltage:    setCache(setup.rtv.vClampMin, pins, task.RtvFlag);  break;
                    case MinAllowedCurrent:    setCache(setup.rtv.iClampMin, pins, task.RtvFlag);  break;
                    default: break;
                    //@formatter:on
                }

                /////////////////////////////////////////////////////////////////////////////////////////
                // Setting up tasks instances and flags
                for (utl_IPinMLIter pinIter = pins.Begin(); !pinIter.End(); ++pinIter)
                {
                    int instance = pinIter->GetInstance();
                    setFlag(setup.tasks.flags, instance, (int) task.TaskEnum);
                    setup.pinName[instance] = (const char *) pinIter->GetPinName();
                    switch ((int) task.TaskEnum)
                    {
                        //@formatter:off
                        case SetVoltage:         vForce.insert(instance); break;
                        case SetCurrent:         iForce.insert(instance); break;
                        case MaxExpectedVoltage: vRange.insert(instance); break;
                        case MaxExpectedCurrent: iRange.insert(instance); break;
                        case MaxAllowedVoltage:  vClamps.insert(instance); break;
                        case MaxAllowedCurrent:  iClamps.insert(instance); break;
                        case MinAllowedVoltage:  vClamps.insert(instance); break;
                        case MinAllowedCurrent:  iClamps.insert(instance); break;
                        default: break;
                        //@formatter:on
                     }
                }
            }
        }

        for (auto instance:vForce) setup.tasks.vForce.push_back(instance);
        for (auto instance:iForce) setup.tasks.iForce.push_back(instance);
        for (auto instance:vRange) setup.tasks.vRange.push_back(instance);
        for (auto instance:iRange) setup.tasks.iRange.push_back(instance);
        for (auto instance:vClamps) setup.tasks.vClamps.push_back(instance);
        for (auto instance:iClamps) setup.tasks.iClamps.push_back(instance);

        /////////////////////////////////////////////////////////////////////////////////////////
        // Filling missing MaxExpected and MaxAllowed parameters from PinType constraints
        for (const auto &task : deviceSetup.Tasks)
        {
            utl_IPinML pins(UTL_GetInternalPinML(task.Pins));
            if (drv->GetHWTypeFilter().Contains(pins.GetHWTypes(0)))
            {
                pins.SetFilter(drv->GetHWTypeFilter());

                for (utl_IPinMLIter pinIter = pins.Begin(); !pinIter.End(); ++pinIter)
                {
                    int instance = pinIter->GetInstance();

                    switch ((int) task.TaskEnum)
                    {
                        case SetVoltage:
                            if (not getFlag(setup.tasks.flags, instance, MaxExpectedVoltage)) setCache(setup.params.vRange, instance, PinTypeConstraintsCache::getInstance()->getMaxVoltage(*pinIter));
                            if (not getFlag(setup.tasks.flags, instance, MaxAllowedCurrent))  setCache(setup.params.iClampMax, instance, PinTypeConstraintsCache::getInstance()->getMaxCurrent(*pinIter));
                            if (not getFlag(setup.tasks.flags, instance, MinAllowedCurrent))  setCache(setup.params.iClampMin, instance, PinTypeConstraintsCache::getInstance()->getMinCurrent(*pinIter));
                        break;

                        case SetCurrent:
                            if (not getFlag(setup.tasks.flags, instance, MaxExpectedCurrent)) setCache(setup.params.iRange, instance, PinTypeConstraintsCache::getInstance()->getMaxCurrent(*pinIter));
                            if (not getFlag(setup.tasks.flags, instance, MaxAllowedVoltage))  setCache(setup.params.vClampMax, instance, PinTypeConstraintsCache::getInstance()->getMaxVoltage(*pinIter));
                            if (not getFlag(setup.tasks.flags, instance, MinAllowedVoltage))  setCache(setup.params.vClampMin, instance, PinTypeConstraintsCache::getInstance()->getMinVoltage(*pinIter));
                        break;

                        default: break;
                    }
                }
            }
        }

        /////////////////////////////////////////////////////////////////////////////////////////
        // Promoting values
        for (const auto &task : deviceSetup.Tasks)
        {
            utl_IPinML pins(UTL_GetInternalPinML(task.Pins));
            if (drv->GetHWTypeFilter().Contains(pins.GetHWTypes(0)))
            {
                pins.SetFilter(drv->GetHWTypeFilter());

                //@formatter:off
                /////////////////////////////////////////////////////////////////////////////////////////
                // Promoting up  caches
                switch ((int) task.TaskEnum)
                {
                    case SetVoltage:         promoteVForce(pins, setup.params.vForce); promoteVRange(pins, setup.params.vRange); promoteIClamp(pins, setup.params.iClampMin, setup.params.iClampMax, setup.tasks.flags); break;
                    case SetCurrent:         promoteIForce(pins, setup.params.iForce); promoteIRange(pins, setup.params.iRange); promoteVClamp(pins, setup.params.vClampMin, setup.params.vClampMax, setup.tasks.flags); break;

                    case MaxExpectedVoltage: promoteVRange(pins, setup.params.vRange); break;
                    case MaxExpectedCurrent: promoteIRange(pins, setup.params.iRange); break;

                    case MaxAllowedVoltage:  promoteVClamp(pins, setup.params.vClampMin, setup.params.vClampMax, setup.tasks.flags); break;
                    case MaxAllowedCurrent:  promoteIClamp(pins, setup.params.iClampMin, setup.params.iClampMax, setup.tasks.flags); break;
                    case MinAllowedVoltage:  promoteVClamp(pins, setup.params.vClampMin, setup.params.vClampMax, setup.tasks.flags); break;
                    case MinAllowedCurrent:  promoteIClamp(pins, setup.params.iClampMin, setup.params.iClampMax, setup.tasks.flags); break;
                    default: break;
                }
                //@formatter:on
            }
        }

        /////////////////////////////////////////////////////////////////////////////////////////
        //
        for (const auto &task : deviceSetup.Tasks)
        {
            utl_IPinML pins(UTL_GetInternalPinML(task.Pins));
            if (drv->GetHWTypeFilter().Contains(pins.GetHWTypes(0)))
            {
                pins.SetFilter(drv->GetHWTypeFilter());

                /////////////////////////////////////////////////////////////////////////////////////////
                // validation
                switch ((int) task.TaskEnum)
                {
                    //@formatter:off
                    case SetVoltage:
                        validateVForce(pins, getFloatM1D(setup.params.vForce, pins));
                        validateVRange(pins, getFloatM1D(setup.params.vRange, pins));
                        validateVForceSetup(pins, setup.params.vForce, setup.params.vRange);
                        validateIClampMax(pins, getFloatM1D(setup.params.iClampMax, pins));
                        validateIClampMin(pins, getFloatM1D(setup.params.iClampMin, pins));
                    break;
                    case SetCurrent:
                        validateIForce(pins, getFloatM1D(setup.params.iForce, pins)); ;
                        validateIRange(pins, getFloatM1D(setup.params.iRange, pins));
                        validateIForceSetup(pins, setup.params.iForce, setup.params.iRange);
                        validateVClampMax(pins, getFloatM1D(setup.params.vClampMax, pins));  break;
                        validateVClampMin(pins, getFloatM1D(setup.params.vClampMin, pins));  break;
                    break;

                    case MaxExpectedVoltage: break;  // does not come without SetVoltage
                    case MaxExpectedCurrent: break;  // does not come without SetCurrent

                    case MaxAllowedVoltage:  validateVClampMax(pins, getFloatM1D(setup.params.vClampMax, pins));  break;
                    case MaxAllowedCurrent:  validateIClampMax(pins, getFloatM1D(setup.params.iClampMax, pins));  break;
                    case MinAllowedVoltage:  validateVClampMin(pins, getFloatM1D(setup.params.vClampMin, pins));  break;
                    case MinAllowedCurrent:  validateIClampMin(pins, getFloatM1D(setup.params.iClampMax, pins));  break;
                    default: break;
                    //@formatter:on
                }
            }
        }


        for (const auto &task : deviceSetup.Tasks)
        {
            utl_IPinML pins(UTL_GetInternalPinML(task.Pins));
            if (drv->GetHWTypeFilter().Contains(pins.GetHWTypes(0)))
            {
                pins.SetFilter(drv->GetHWTypeFilter());
                /////////////////////////////////////////////////////////////////////////////////////////
                // Setting up not rtv resources;
                switch ((int) task.TaskEnum)
                {
                    //@formatter:off
                    case SetVoltage:         setStaticResourses(pins, setup.staticResources.vForce,  setup.params.vForce, setup.rtv.vForce); break;
                    case SetCurrent:         setStaticResourses(pins, setup.staticResources.iForce,  setup.params.iForce, setup.rtv.iForce); break;

                    case MaxExpectedVoltage: setStaticResourses(pins, setup.staticResources.vRange,  setup.params.vRange, setup.rtv.vRange); break;
                    case MaxExpectedCurrent: setStaticResourses(pins, setup.staticResources.iRange,  setup.params.iRange, setup.rtv.iRange); break;

                    case MaxAllowedVoltage:  setStaticResourses(pins, setup.staticResources.vClampMin,  setup.params.vClampMin, setup.rtv.vClampMin); setStaticResourses(pins, setup.staticResources.vClampMax,  setup.params.vClampMax, setup.rtv.vClampMax);  break;
                    case MaxAllowedCurrent:  setStaticResourses(pins, setup.staticResources.iClampMax,  setup.params.iClampMax, setup.rtv.iClampMax);  break;
                    case MinAllowedVoltage:  setStaticResourses(pins, setup.staticResources.vClampMin,  setup.params.vClampMin, setup.rtv.vClampMin); setStaticResourses(pins, setup.staticResources.vClampMax,  setup.params.vClampMax, setup.rtv.vClampMax);  break;
                    case MinAllowedCurrent:  setStaticResourses(pins, setup.staticResources.iClampMax,  setup.params.iClampMin, setup.rtv.iClampMin);  break;

                    case RemoveSupply:       setStaticResourses(pins, setup.staticResources.connectPath, VI_DISCONNECTED);  break;
                    default: break;
                   //@formatter:on
                }
            }
        }
    }
    catch (const InvalidSetup& error)
    {
        Setups.erase(deviceSetup.UniqueID);
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, (error + "\n" + deviceSetup.Tasks[0].CxtInfo).c_str());
    }
}

/////////////////////////////////////////////////////////////////////////////////////////
//
inline void appendBusyStatus(Core::Register &reg, const std::string &statItem, Core::HwStatus::Condition status, int timeout, int delay = 0)  // additional delay if needed, default to 0us
{
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::HwStatus::TagPtr settlingTag(reg.getTag(delay));
    if (!Core::TesterBusIf().isSimMode())
        settlingTag->append(Core::HwStatus::Event(reg.getStatusItem(statItem), status), timeout);
    hwc.usDelay() |= settlingTag.get();  // add the PE_BUSY bit to the HwContext::usDelay but don't wait here
}

/////////////////////////////////////////////////////////////////////////////////////////
//
void VI_DEVICE_SETUP::execute(const UTL_DeviceSetupStruct &deviceSetup)
{

    if (Setups.find(deviceSetup.UniqueID) == Setups.end())
    {
        throw InvalidSetup("%s: No valid VI device setup with ID %d exists.", drv->GetDriverName(), deviceSetup.UniqueID);
    }
    auto &setup = Setups[deviceSetup.UniqueID];

    /////////////////////////////////////////////////////////////////////////////////////////
    //
    for (int instance: setup.tasks.vForce)
    {
        if (prForceType->GetCache(instance) != VI_FORCE_V or prConnectPath->GetCache(instance) != VI_TO_DUT)
        {
            if (not getFlag(setup.tasks.flags, instance, MaxExpectedVoltage) and std::isnan(getCache(setup.params.vRange, instance)))
                throw InvalidSetup("%s: Unable to determine Voltage range settings when executing SetVoltage. For pins that are not connected or not in force Voltage mode, the Voltage range must be provided with either MaxExpectedVoltage task or defined as Min/Max PinVoltage constraints in associated PinType.\n"
                                    "Pin(s): %s", drv->GetDriverName(), setup.pinName[instance].c_str());

            if ((not getFlag(setup.tasks.flags, instance, MaxAllowedCurrent) and not getFlag(setup.tasks.flags, instance, MinAllowedCurrent)) and std::isnan(getCache(setup.params.iClampMax, instance)))
                throw InvalidSetup("%s: Unable to determine Current clamps settings when executing SetVoltage. For pins that are not connected or not in force Voltage mode, the Current clamps must be provided with either Min/MaxAllowedCurrent tasks or defined as Min/Max PinCurrent constraints in associated PinType.\n"
                                  "Pin(s): %s", drv->GetDriverName(), setup.pinName[instance].c_str());
        }
    }

    for (int instance : setup.tasks.iForce)
    {
        if (prForceType->GetCache(instance) != VI_FORCE_I or prConnectPath->GetCache(instance) != VI_TO_DUT)
        {
            if (not getFlag(setup.tasks.flags, instance, MaxExpectedCurrent) and std::isnan(getCache(setup.params.iRange, instance)))
                throw InvalidSetup("%s: Unable to determine Current range settings when executing SetCurrent. For pins that are not connected or not in force Current mode, the Current range must be provided with either MaxExpectedCurrent task or defined as Min/Max PinCurrent constraints in associated PinType.\n"
                                   "Pin(s): %s", drv->GetDriverName(), setup.pinName[instance].c_str());

            if ((not getFlag(setup.tasks.flags, instance, MaxAllowedVoltage) and not getFlag(setup.tasks.flags, instance, MinAllowedVoltage)) and std::isnan(getCache(setup.params.vClampMax, instance)))
                throw InvalidSetup("%s: Unable to determine Voltage clamps settings when executing SetCurrent. For pins that are not connected or not in force Current mode, the Voltage clamps must be provided with either Min/MaxAllowedVoltage tasks or defined as Min/Max PinVoltage constraints in associated PinType.\n"
                                   "Pin(s): %s", drv->GetDriverName(), setup.pinName[instance].c_str());
        }
    }

    /////////////////////////////////////////////////////////////////////////////////////////
    //
    if (UTL_DRIVER_MANAGER::IsExtendedValidation())
    {
        for (int instance : setup.tasks.iClamps)
        {
            if ((prForceType->GetCache(instance) != VI_FORCE_V) and not getFlag(setup.tasks.flags, instance, SetVoltage))
            { // UTL::SYS.GetProgramFileName().Length() == 0 idf it is EUT enviroment. In that case hard error will be generated to let the message  in ".err" file

                if (UTL::SYS.GetProgramFileName().Length()) UTL_ReportExtValidationWarning(InvalidSetup("%s: The Max/MinAllowedCurrent tasks are disregarded because the force type is not Voltage.\nPin(s): %s",  drv->GetDriverName(), setup.pinName[instance].c_str()).c_str());
                else throw InvalidSetup("%s: The Max/MinAllowedCurrent tasks are disregarded because the force type is not Voltage.\nPin(s): %s", drv->GetDriverName(), setup.pinName[instance].c_str());
            }
        }

        for (int instance : setup.tasks.vClamps)
        {
            if ((prForceType->GetCache(instance) != VI_FORCE_I) and not getFlag(setup.tasks.flags, instance, SetCurrent))
            {
                if (UTL::SYS.GetProgramFileName().Length()) UTL_ReportExtValidationWarning(InvalidSetup("%s: The Max/MinAllowedVoltage tasks are disregarded because the force type is not Current.\nPin(s): %s", drv->GetDriverName(), setup.pinName[instance].c_str()).c_str());
                else  throw InvalidSetup("%s: The Max/MinAllowedVoltage tasks are disregarded because the force type is not Current.\nPin(s): %s", drv->GetDriverName(), setup.pinName[instance].c_str());
            }
        }
    }

    for (const auto &task : deviceSetup.Tasks)
    {
        /////////////////////////////////////////////////////////////////////////////////////////
        // Setting up and validate RTV caches
        if (task.RtvFlag)
        {
            utl_IPinML pins(UTL_GetInternalPinML(task.Pins));
            if (drv->GetHWTypeFilter().Contains(pins.GetHWTypes(0)))
            {
                pins.SetFilter(drv->GetHWTypeFilter());
                int numPins = pins.GetNumPins();

                /////////////////////////////////////////////////////////////////////////////////////////
                // Update
                switch ((int) task.TaskEnum)
                {
                    //@formatter:off
                    case SetVoltage:         setCache(setup.params.vForce, pins, static_cast<const FloatM&>(task.Value), setup.rtv.vForce);  break;
                    case SetCurrent:         setCache(setup.params.iForce, pins, static_cast<const FloatM&>(task.Value), setup.rtv.iForce);  break;
                    case MaxExpectedVoltage: setCache(setup.params.vRange, pins, static_cast<const FloatM&>(task.Value), setup.rtv.vRange);  break;
                    case MaxExpectedCurrent: setCache(setup.params.iRange, pins, static_cast<const FloatM&>(task.Value), setup.rtv.iRange);  break;
                    case MaxAllowedVoltage:  setCache(setup.params.vClampMax, pins, static_cast<const FloatM&>(task.Value), setup.rtv.vClampMax);  break;
                    case MaxAllowedCurrent:  setCache(setup.params.iClampMax, pins, static_cast<const FloatM&>(task.Value), setup.rtv.iClampMax);  break;
                    case MinAllowedVoltage:  setCache(setup.params.vClampMin, pins, static_cast<const FloatM&>(task.Value), setup.rtv.vClampMin);  break;
                    case MinAllowedCurrent:  setCache(setup.params.iClampMin, pins, static_cast<const FloatM&>(task.Value), setup.rtv.iClampMin);  break;
                    default: break;
                    //@formatter:on
                }

                /////////////////////////////////////////////////////////////////////////////////////////
                // Validate
                switch ((int) task.TaskEnum)
                {
                    //@formatter:off
                    case SetVoltage:         validateVForce(pins, FloatM1D(numPins, static_cast<const FloatM&>(task.Value)));  break;
                    case SetCurrent:         validateIForce(pins, FloatM1D(numPins, static_cast<const FloatM&>(task.Value)));  break;
                    case MaxExpectedVoltage: validateVRange(pins, FloatM1D(numPins, static_cast<const FloatM&>(task.Value)));  break;
                    case MaxExpectedCurrent: validateIRange(pins, FloatM1D(numPins, static_cast<const FloatM&>(task.Value)));  break;
                    case MaxAllowedVoltage:  validateVClampMax(pins, FloatM1D(numPins, static_cast<const FloatM&>(task.Value)));  break;
                    case MaxAllowedCurrent:  validateIClampMax(pins, FloatM1D(numPins, static_cast<const FloatM&>(task.Value)));  break;
                    case MinAllowedVoltage:  validateVClampMin(pins, FloatM1D(numPins, static_cast<const FloatM&>(task.Value)));  break;
                    case MinAllowedCurrent:  validateIClampMin(pins, FloatM1D(numPins, static_cast<const FloatM&>(task.Value)));  break;
                    default: break;
                    //@formatter:on
                }
            }
        }
    }

    /////////////////////////////////////////////////////////////////////////////////////////
    //
    for (const auto &task : deviceSetup.Tasks)
    {
        if (task.RtvFlag)
        {
            utl_IPinML pins(UTL_GetInternalPinML(task.Pins));
            if (drv->GetHWTypeFilter().Contains(pins.GetHWTypes(0)))
            {
                pins.SetFilter(drv->GetHWTypeFilter());

                switch ((int) task.TaskEnum)
                {
                    case SetVoltage:
                        promoteVForce(pins, setup.params.vForce);
                        promoteVRange(pins, setup.params.vRange);
                        promoteIClamp(pins, setup.params.iClampMin, setup.params.iClampMax, setup.tasks.flags);
                        validateVForceSetup(pins, setup.params.vForce, setup.params.vRange);
                    break;

                    case SetCurrent:
                        promoteIForce(pins, setup.params.iForce);
                        promoteVClamp(pins, setup.params.vClampMin, setup.params.vClampMax, setup.tasks.flags); break;
                        promoteIRange(pins, setup.params.iRange);
                        validateIForceSetup(pins, setup.params.iForce, setup.params.iRange);
                    break;

                    case MaxExpectedVoltage:  break;   // does not come without SetVoltage
                    case MaxExpectedCurrent:  break;   // does not come without SetCurrent

                    case MaxAllowedVoltage:  promoteVClamp(pins, setup.params.vClampMin, setup.params.vClampMax, setup.tasks.flags); break;
                    case MaxAllowedCurrent:  promoteIClamp(pins, setup.params.iClampMin, setup.params.iClampMax, setup.tasks.flags); break;
                    case MinAllowedVoltage:  promoteVClamp(pins, setup.params.vClampMin, setup.params.vClampMax, setup.tasks.flags); break;
                    case MinAllowedCurrent:  promoteIClamp(pins, setup.params.iClampMin, setup.params.iClampMax, setup.tasks.flags); break;
                    default: break;
                }
            }
        }
    }

    /////////////////////////////////////////////////////////////////////////////////////////
    //
    for (const auto &task : deviceSetup.Tasks)
    {
        if (task.RtvFlag)
        {
            utl_IPinML pins(UTL_GetInternalPinML(task.Pins));
            if (drv->GetHWTypeFilter().Contains(pins.GetHWTypes(0)))
            {
                pins.SetFilter(drv->GetHWTypeFilter());

                /////////////////////////////////////////////////////////////////////////////////////////
                // Set up rtv resources;
                switch ((int) task.TaskEnum)
                {
                    //@formatter:off
                   case SetVoltage:           setRtvResourses(pins, setup.rtvResources.vForce, setup.params.vForce, setup.rtv.vForce);  break;
                   case SetCurrent:           setRtvResourses(pins, setup.rtvResources.iForce, setup.params.iForce, setup.rtv.iForce);  break;
                   case MaxExpectedVoltage:   setRtvResourses(pins, setup.rtvResources.vRange, setup.params.vRange, setup.rtv.vRange);  break;
                   case MaxExpectedCurrent:   setRtvResourses(pins, setup.rtvResources.iRange, setup.params.iRange, setup.rtv.iRange);  break;
                   case MaxAllowedVoltage:    setRtvResourses(pins, setup.rtvResources.vClampMax, setup.params.vClampMax, setup.rtv.vClampMax);  break;
                   case MaxAllowedCurrent:    setRtvResourses(pins, setup.rtvResources.iClampMax, setup.params.iClampMax, setup.rtv.iClampMax);  break;
                   case MinAllowedVoltage:    setRtvResourses(pins, setup.rtvResources.vClampMin, setup.params.vClampMin, setup.rtv.vClampMin);  break;
                   case MinAllowedCurrent:    setRtvResourses(pins, setup.rtvResources.iClampMin, setup.params.iClampMin, setup.rtv.iClampMin);  break;
                   default: break;
                }
                //@formatter:on
            }
        }
    }


    /////////////////////////////////////////////////////////////////////////////////////////
    //
    LTXC::Core::ResourceMemory<double> vClampMin;
    LTXC::Core::ResourceMemory<double> vClampMax;
    LTXC::Core::ResourceMemory<double> iClamps;

    for (const auto &task : deviceSetup.Tasks)
    {
        utl_IPinML pins(UTL_GetInternalPinML(task.Pins));
        if (drv->GetHWTypeFilter().Contains(pins.GetHWTypes(0)))
        {
            pins.SetFilter(drv->GetHWTypeFilter());
            int numPins = pins.GetNumPins();
             /////////////////////////////////////////////////////////////////////////////////////////
             // Setting up UNISON caches
             switch ((int) task.TaskEnum)
             {
                 case SetVoltage:
                     for (utl_IPinMLIter pinIter = pins.Begin(); !pinIter.End(); ++pinIter)
                     {
                         int instance = pinIter->GetInstance();

                         if (getFlag(setup.tasks.flags, instance, MinAllowedCurrent) or getFlag(setup.tasks.flags, instance, MaxAllowedCurrent))
                         {
                             double value = getCache(setup.params.iClampMax, instance);
                             prIClampMax->SetCache(instance,  value);
                             prIClampMin->SetCache(instance,  -value);
                         }
                         else if (prForceType->GetCache(instance) != VI_FORCE_V or prConnectPath->GetCache(instance) != VI_TO_DUT )
                         {
                             double value = getCache(setup.params.iClampMax, instance);
                             prIClampMax->SetCache(instance,  value);
                             prIClampMin->SetCache(instance,  -value);
                             const Core::ResourceItem &resourceItem(pinIter->GetTesterBusResourceItem());
                             iClamps.assign(resourceItem, value);
                         }
                     }
                     updatePropertyCache(pins, prConnectPath, VI_TO_DUT);
                     updatePropertyCache(pins, prGateState, VI_GATE_ON);
                     updatePropertyCache(pins, prForceType, VI_FORCE_V);
                     updatePropertyCache(pins, prVForce, setup.params.vForce);
                 break;

                 case SetCurrent:
                     for (utl_IPinMLIter pinIter = pins.Begin(); !pinIter.End(); ++pinIter)
                     {
                         int instance = pinIter->GetInstance();
                         if (getFlag(setup.tasks.flags, instance, MinAllowedVoltage) or getFlag(setup.tasks.flags, instance, MaxAllowedVoltage))
                         {
                             prVClampMin->SetCache(instance, getCache(setup.params.vClampMin, instance));
                             prVClampMax->SetCache(instance, getCache(setup.params.vClampMax, instance));
                         }
                         else if (prForceType->GetCache(instance) != VI_FORCE_I or prConnectPath->GetCache(instance) != VI_TO_DUT)
                         {
                             prVClampMin->SetCache(instance, getCache(setup.params.vClampMin, instance));
                             prVClampMax->SetCache(instance, getCache(setup.params.vClampMax, instance));
                             const Core::ResourceItem &resourceItem(pinIter->GetTesterBusResourceItem());
                             vClampMin.assign(resourceItem, getCache(setup.params.vClampMin, instance));
                             vClampMax.assign(resourceItem, getCache(setup.params.vClampMax, instance));
                         }
                     }

                     updatePropertyCache(pins, prConnectPath, VI_TO_DUT);
                     updatePropertyCache(pins, prGateState, VI_GATE_ON);
                     updatePropertyCache(pins, prForceType, VI_FORCE_I);
                     updatePropertyCache(pins, prIForce, setup.params.iForce);
                 break;

 #if 0  // Don't need update these unison caches.
                 case MaxExpectedVoltage: prVForceRange->SetCache(pins,vRange.get(pins));  break;
                 case MaxExpectedCurrent: prIForceRange->SetCache(pins,iRange.get(pins));  break;
 #endif

                 case MaxAllowedVoltage:
                     for (utl_IPinMLIter pinIter = pins.Begin(); !pinIter.End(); ++pinIter)
                     {
                         int instance = pinIter->GetInstance();
                         if (not getFlag(setup.tasks.flags, instance, SetCurrent))
                         {
                             if (prForceType->GetCache(instance) == VI_FORCE_I)
                             {
                                 double value =  getCache(setup.params.vClampMax, instance);
                                 prVClampMax->SetCache(instance, value);
                                 const Core::ResourceItem &resourceItem(pinIter->GetTesterBusResourceItem());
                                 vClampMax.assign(resourceItem, value);
                             }
                         }
                     }
                 break;

                 case MaxAllowedCurrent:
                     for (utl_IPinMLIter pinIter = pins.Begin(); !pinIter.End(); ++pinIter)
                     {
                         int instance = pinIter->GetInstance();
                         if (not getFlag(setup.tasks.flags, instance, SetVoltage))
                         {
                             if (prForceType->GetCache(instance) == VI_FORCE_V)
                             {
                                 double value = getCache(setup.params.iClampMax, instance);
                                 prIClampMax->SetCache(instance, value);
                                 prIClampMin->SetCache(instance, -value);

                                 const Core::ResourceItem &resourceItem(pinIter->GetTesterBusResourceItem());
                                 iClamps.assign(resourceItem, value);
                             }
                         }
                     }
                 break;

                 case MinAllowedVoltage:
                     for (utl_IPinMLIter pinIter = pins.Begin(); !pinIter.End(); ++pinIter)
                     {
                         int instance = pinIter->GetInstance();
                         if (not getFlag(setup.tasks.flags, instance, SetCurrent))
                         {
                             if (prForceType->GetCache(instance) == VI_FORCE_I)
                             {
                                 double value =  getCache(setup.params.vClampMin, instance);
                                 prVClampMin->SetCache(instance, value);
                                 const Core::ResourceItem &resourceItem(pinIter->GetTesterBusResourceItem());
                                 vClampMin.assign(resourceItem, value);
                             }
                         }
                     }
                 break;

                 case MinAllowedCurrent:
                     for (utl_IPinMLIter pinIter = pins.Begin(); !pinIter.End(); ++pinIter)
                     {
                        int instance = pinIter->GetInstance();
                        if (not getFlag(setup.tasks.flags, instance, SetVoltage))
                        {
                            if (prForceType->GetCache(instance) == VI_FORCE_V)
                            {
                                double value = getCache(setup.params.iClampMax, instance);
                                prIClampMax->SetCache(instance, value);
                                prIClampMin->SetCache(instance, -value);

                                const Core::ResourceItem &resourceItem(pinIter->GetTesterBusResourceItem());
                                iClamps.assign(resourceItem, value);
                            }
                        }
                     }
                 break;

                 case RemoveSupply:
                     updatePropertyCache(pins, prConnectPath, VI_DISCONNECTED);
#if 0  // COMMENT: Driver does not update prGateState property cache. The property cache always returns GATE_ON value.
                     updatePropertyCache(pins, prGateState, VI_GATE_OFF_LOZ);
#endif
                     updatePropertyCache(pins, prForceType, VI_FORCE_V);
                     updatePropertyCache(pins, prVForce, (double) 0);
                 default:
                 break;
           }
        }
    }


    Core::Register &reg(Core::TesterBusIf().getThreadInfo().getHWContext().getRegister());

    if (!setup.staticResources.vForce.empty())    setVForce(reg, setup.staticResources.vForce);
    if (!setup.staticResources.vRange.empty())    setVRange(reg, setup.staticResources.vRange);
    if (!setup.staticResources.iClampMax.empty()) setIClamp(reg, setup.staticResources.iClampMin,setup.staticResources.iClampMax);
    if (!iClamps.empty()) setIClamp(reg, iClamps, iClamps); // runtime depending on VI state

    if (!setup.staticResources.iForce.empty())    setIForce(reg, setup.staticResources.iForce);
    if (!setup.staticResources.iRange.empty())    setIRange(reg, setup.staticResources.iRange);
    if (!setup.staticResources.vClampMax.empty()) setVClamp(reg, setup.staticResources.vClampMin,setup.staticResources.vClampMax);
    if (!vClampMax.empty() or !vClampMin.empty()) setVClamp(reg, vClampMin, vClampMax);  // runtime depending on VI state

    if (!setup.staticResources.connectPath.empty()) setDisconnected(reg, setup.staticResources.connectPath);

    if (!setup.rtvResources.vForce.empty())    setVForce(reg, setup.rtvResources.vForce);
    if (!setup.rtvResources.vRange.empty())    setVRange(reg, setup.rtvResources.vRange);
    if (!setup.rtvResources.iClampMax.empty()) setIClamp(reg, setup.rtvResources.iClampMin, setup.staticResources.iClampMax);
    if (!setup.rtvResources.iForce.empty())    setIForce(reg, setup.rtvResources.iForce);
    if (!setup.rtvResources.iRange.empty())    setIRange(reg, setup.rtvResources.iRange);
    if (!setup.rtvResources.vClampMax.empty()) setVClamp(reg, setup.rtvResources.vClampMin, setup.staticResources.vClampMax);

    appendBusyStatus(reg, "PE_BUSY", Core::HwStatus::IsClear, 10000);
}

void VI_DEVICE_SETUP::remove(const UTL_DeviceSetupStruct &deviceSetup)
{
    Setups.erase(deviceSetup.UniqueID);
}
void VI_DEVICE_SETUP::dump(const UTL_DeviceSetupStruct &deviceSetup)
{
    throw InvalidSetup("%s: Unsupported DeviceSetup action %d", drv->GetDriverName(), (int) (deviceSetup.Action));
}

}
}
