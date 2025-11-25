////////////////////////////////////////////////////////////////////////////////
//  AT1x_TMU physical driver

#include "at1xTmu.h"
#include "at1xTmuGDT.h"
#include <target_name.h>
#include <core/testerbus/resource/SitelessHwResource.h>
#include <core/testerbus/manager/TesterBusIf.h>
#include <core/testerbus/manager/ThreadInfo.h>
#include <utl_PinML.h>

#include <support_lib/at1x_config_support/cal_applicator/AT1xCalApplicatorMrg.h>
#include <support_lib/at1x/relay_control/at1xRelayControl.h>
#include <vi/at1x/at1xHelper.h>
#include <algorithm>
#include <cmath>

using namespace LTXC;
using namespace Core;
using namespace UTL;
using namespace std;
using namespace LTXC::Cosmos;
using namespace LTXC::PHX_AT1x;
using namespace LTXC::PHX_AT1x::SEG1::CPIN;  // For EVMAP register
using namespace LTXC::PHX_AT1x::SEG1::CHEZ;  // For AT1x registers
using namespace AT1x_RELAY_CONTROL;

////////////////////////////////////////////////////////////////////////////////
//
namespace
{
#define POST_PROCESS_ALL_PINS   0  // 0 - ReadMeasureXXX API will start post processing (if necessary) on last captured pins only. 1 - on all pins passed in ReadMeasureXXX API

////////////////////////////////////////////////////////////////////////////////
//
unsigned int encodeDAC(double dac_value, double dac_lsb)
{
    return (round(dac_value / dac_lsb));
}

// using mask and offset extracts bit field value from 32 bit argument, extends sign for  and multiplies by lsb;
// in compile time the operations  '* ((0x100000000LL >> offset) / ((mask >> offset) + 1))'
// and '/  ((0x100000000LL >> offset) / ((mask >> offset) + 1)) >> offset)'  are substituted by left and right shift by constant.
#define  decodeADC(reg_value, mask, offset, adc_lsb) (((signed int) ((unsigned int)reg_value * ((0x100000000LL >> offset) / ((mask >> offset) + 1))) / ((0x100000000LL >> offset) / ((mask >> offset) + 1)) >> offset) * adc_lsb)

unsigned int maxValue(const UnsignedM1D& invalue, Sites sites = ActiveSites)
{
    unsigned int maxValue = 0;
    int numPins = invalue.GetSize();

    for (SiteIter siteItr = sites.Begin(); !siteItr.End(); ++siteItr)
    {
        SITE siteNo = *siteItr;
        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            maxValue = max(maxValue, invalue[siteNo][pinNo]);
        }
    }
    return maxValue;
}

////////////////////////////////////////////////////////////////////////////////
//
string mkPinListForNonScalarValues(const utl_IPinML& pins, BasicEnumM1D values, uint32_t maxLines = 5)
{
    map<string, set<string>> errorList;

    for (utl_IPinMLIter piter = pins.Begin(); !piter.End(); ++piter)
    {
        SITE siteNo = piter->GetSite();
        StringS pinName = piter->GetPinName();
        uint32_t pinIndex = piter->GetPinIndex();
        errorList[strstr(values[pinIndex][siteNo].GetText(), "::") + 2].insert((string) piter->GetPinName());
    }

    stringstream s;

    uint32_t numLines = min(maxLines, (uint32_t) errorList.size());
    uint32_t lineNo = 1;

    for (map<string, set<string>>::const_iterator it = errorList.begin(); it != errorList.end(); ++it)
    {
        const string& value = it->first;
        const set<string>& pins = it->second;
        size_t numPins = pins.size();
        uint32_t numRemainingPins = numPins;
        s << "  " << value << " is requested for pins: ";

        for (set<string>::const_iterator it = pins.begin(); it != pins.end(); ++it)
        {
            s << *it;
            numRemainingPins -= 1;
            if (numRemainingPins == 1)
            {
                if (numPins == 2) s << " and ";
                else s << ", and ";
            }
            else if (numRemainingPins > 1) s << ", ";
        }
        if (lineNo < numLines) s << ";" << endl;
        if (lineNo == numLines) s << ".";
        lineNo++;
    }

    return s.str();
}

////////////////////////////////////////////////////////////////////////////////
//
string mkPinListForNonScalarValues(const utl_IPinML& pins, FloatM1D values, uint32_t maxLines = 5)
{
    map<double, set<string>> errorList;

    for (utl_IPinMLIter piter = pins.Begin(); !piter.End(); ++piter)
    {
        SITE siteNo = piter->GetSite();
        StringS pinName = piter->GetPinName();
        uint32_t pinIndex = piter->GetPinIndex();
        errorList[values[pinIndex][siteNo]].insert((string) piter->GetPinName());
    }

    stringstream s;

    uint32_t numLines = min(maxLines, (uint32_t) errorList.size());
    uint32_t lineNo = 1;

    for (map<double, set<string>>::const_iterator it = errorList.begin(); it != errorList.end(); ++it)
    {
        const double value = it->first;
        const set<string>& pins = it->second;
        size_t numPins = pins.size();
        uint32_t numRemainingPins = numPins;
        s << "  " << value << " is requested for pins: ";

        for (set<string>::const_iterator it = pins.begin(); it != pins.end(); ++it)
        {
            s << *it;
            numRemainingPins -= 1;
            if (numRemainingPins == 1)
            {
                if (numPins == 2) s << " and ";
                else s << ", and ";
            }
            else if (numRemainingPins > 1) s << ", ";
        }
        if (lineNo < numLines) s << ";" << endl;
        if (lineNo == numLines) s << ".";
        lineNo++;
    }

    return s.str();
}

////////////////////////////////////////////////////////////////////////////////
//
string mkPinListForNonScalarValues(const utl_IPinML& pins, StringM1D values, uint32_t maxLines = 5)
{
    map<string, set<string>> errorList;

    for (utl_IPinMLIter piter = pins.Begin(); !piter.End(); ++piter)
    {
        SITE siteNo = piter->GetSite();
        StringS pinName = piter->GetPinName();
        uint32_t pinIndex = piter->GetPinIndex();
        errorList[(string) values[pinIndex][siteNo]].insert((string) piter->GetPinName());
    }

    stringstream s;

    uint32_t numLines = min(maxLines, (uint32_t) errorList.size());
    uint32_t lineNo = 1;

    for (map<string, set<string>>::const_iterator it = errorList.begin(); it != errorList.end(); ++it)
    {
        const string& value = it->first;
        const set<string>& pins = it->second;
        size_t numPins = pins.size();
        uint32_t numRemainingPins = numPins;
        s << "  " << value << " is requested for pins: ";

        for (set<string>::const_iterator it = pins.begin(); it != pins.end(); ++it)
        {
            s << *it;
            numRemainingPins -= 1;
            if (numRemainingPins == 1)
            {
                if (numPins == 2) s << " and ";
                else s << ", and ";
            }
            else if (numRemainingPins > 1) s << ", ";
        }
        if (lineNo < numLines) s << ";" << endl;
        if (lineNo == numLines) s << ".";
        lineNo++;
    }

    return s.str();
}

}

////////////////////////////////////////////////////////////////////////////////
//
namespace AT1x_TMU
{
UTL_DELAY_MANAGER *delayMgr = UTL_DELAY_MANAGER::GetDelayManager();
UTL_PROPERTY_MANAGER *propMgr;
UTL_DRIVER *driverInstance;

//  AT1x_TMU is a plug-in driver.  It is loaded by our instrument ConfigDriver.
//  This eliminates the "extern C get_<>_driver_instance() method.
Factory::Factory() :
        UTL_DRIVER_MANAGER::PluginFactory<TMU_DRIVER>(DRIVER_NAME)
{
    propMgr = getPropertyManager();
}

Factory::~Factory()
{
    /* Intentionally left blank */
}

Factory myFac;  // Our load-time instantiator.  Replaces the extern C get_driver interface.

////////////////////////////////////////////////////////////////////////////////
//NAN has odd behavior - NAN is not equal to anything, including itself
bool isNan(double x)
{
    return x != x;
}

////////////////////////////////////////////////////////////////////////////////
// TMU EVENTS enumeration. Matched firmware.
enum
{
    CRL = 0,    // Cross rising Vol
    CRM = 1,    // Cross rising Vmid
    CRH = 2,    // Cross rising Voh
    CFL = 3,    // Cross falling Vol
    CFM = 4,    // Cross falling Vmid
    CFH = 5,    // Cross falling Voh
};

////////////////////////////////////////////////////////////////////////////////
// Supported Properties
////////////////////////////////////////////////////////////////////////////////

#if INCLUDE_SUPPORTED_PROPETRIES == 1

////////////////////////////////////////////////////////////////////////////////
// TMU.SetFilter()
PR_FILTER_SETUP::PR_FILTER_SETUP(int maxChannels) :
        UTL_PROPERTY_STRUCT_PINML(TMU_PR_FILTER_SETUP, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY))
{
    /* Intentionally left blank */
}

bool PR_FILTER_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const  //
{
    const UTL_TMU_FILTER_STRUCT& st = (const UTL_TMU_FILTER_STRUCT&) value;

    switch (st.FilterType)
    {
        case TMU_FILTER_BYPASS:
            break;
        case TMU_FILTER_NOISE_REJECT:
            break;

        default:
            std::ostringstream s;
            s << instrument ": " << strstr(st.FilterType.GetText(), "::") + 2 << " is not supported in TMU.SetFilter() API.";
            UTL_ReportError(UTL_ERR_UNSUPPORTED_API, s.str().c_str());
            return false;
    }

    return true;
}

void PR_FILTER_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    const UTL_TMU_FILTER_STRUCT& st = (const UTL_TMU_FILTER_STRUCT&) value;

    utl_IPinMLIter piter;
    utl_IRFloatM1DIter freqItr(st.Frequency, piter);

    for (piter = pins.Begin(); !piter.End(); piter++)
    {
        int instance = (*piter).GetInstance();
        prFilterType->SetCache(instance, st.FilterType);
        prFilterFrequency->SetCache(instance, *freqItr);
        prState->SetCache(instance, PR_STATE::SETUP_CHANGED);
    }
}

////////////////////////////////////////////////////////////////////////////////
//
PR_FILTER_TYPE::PR_FILTER_TYPE(int maxChannels) :
        UTL_PROPERTY_ENUM_PM1D<TMU_FILTER_TYPE>(TMU_PR_FILTER_TYPE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxChannels, TMU_FILTER_BYPASS)
{
    /* Intentionally left blank */
}

PR_FILTER_TYPE * prFilterType;
////////////////////////////////////////////////////////////////////////////////
//
PR_FILTER_FREQUENCY::PR_FILTER_FREQUENCY(int maxChannels) :
        UTL_PROPERTY_FLOAT_PM1D(TMU_PR_FILTER_FREQUENCY, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxChannels, 0.0)
{
    /* Intentionally left blank */
}

PR_FILTER_FREQUENCY * prFilterFrequency;
////////////////////////////////////////////////////////////////////////////////
//
PR_MEASURE_MODE::PR_MEASURE_MODE(int maxChannels) :
        UTL_PROPERTY_ENUM_PM1D<TMU_MEASURE_MODE>(TMU_PR_MEASURE_MODE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ), maxChannels, TMU_MEASURE_SE)
{
    AddConstraint(TMU_MEASURE_SE);
    AddConstraint(TMU_MEASURE_DIFF);
}

PR_MEASURE_MODE * prMeasureMode;

bool PR_MEASURE_MODE::Validate(const utl_IPinML& pins, const EnumM1D<TMU_MEASURE_MODE>& value) const  //
{
    return true;
}

void PR_MEASURE_MODE::Write(const utl_IPinML& pins, const EnumM1D<TMU_MEASURE_MODE>& value)
{
    UTL_ReportError(UTL_ERR_UNSUPPORTED_API, instrument ": TMU.SetMeasureMode() is not supported.");
}

////////////////////////////////////////////////////////////////////////////////
//
PR_STATE::PR_STATE(int maxChannels) :
        UTL_PROPERTY_UNSIGNED_PM1D(0, UTL_PROPERTY_CACHE_ONLY, maxChannels, LEVELS_NONE)
{
    /* Intentionally left blank */
}

PR_STATE *prState;

////////////////////////////////////////////////////////////////////////////////
//
PR_CONNECT_PATH::PR_CONNECT_PATH(int maxChannels) :
        UTL_PROPERTY_ENUM_PM1D<UTL::TMU_CONNECT_PATH>(TMU_PR_CONNECT_PATH, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_READ_ONLY), maxChannels, UTL::TMU_DISCONNECTED)

{
    AddConstraint(TMU_DIRECT_TO_DUT);
    AddConstraint(TMU_DISCONNECTED);
}

void PR_CONNECT_PATH::Read(const utl_IPinML& pins, UTL::EnumM1D<UTL::TMU_CONNECT_PATH>& connectPath)
{
    utl_IPinMLIter piter;
    utl_IRWEnumM1DIter connectPathItr(connectPath, piter);

    for (piter = pins.Begin(); !piter.End(); piter++)
    {
        if (RelayControl::getInstance()->GetCache(piter->GetInstance()) & SUBSYS_TMU) *connectPathItr = TMU_DIRECT_TO_DUT;
        else *connectPathItr = TMU_DISCONNECTED;
    }
}

PR_CONNECT_PATH *prConnectPath;

////////////////////////////////////////////////////////////////////////////////
//
PR_CONNECT_SETUP::PR_CONNECT_SETUP() :
        UTL_PROPERTY_STRUCT_PINML(TMU_PR_CONNECT_SETUP, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY))
{
    /* Intentionally left blank */
}

//------------------------------------------------------------------------------
bool PR_CONNECT_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const  //
{
    bool result = false;
    const UTL_TMU_CONNECT_STRUCT& st = static_cast<const UTL_TMU_CONNECT_STRUCT&>(value);

    switch (st.Task)
    {
        case UTL_TMU_DISCONNECT_TASK:  //
            result = true;
            break;

        case UTL_TMU_CONNECT_TASK:  //
            switch (st.Path)
            {
                case TMU_DIRECT_TO_DUT:
                    result = true;
                    break;

                case TMU_DISCONNECTED:
                    result = true;
                    break;

                default:  //
                {
                    std::ostringstream s;
                    s << instrument ": TMU_CONNECT_PATH = " << strstr(st.Path.GetText(), "::") + 2 << " is not supported in TMU.Connect() API.";
                    UTL_ReportError(UTL_ERR_UNSUPPORTED_API, s.str().c_str());
                }
            }
            break;

        default:  //
        {
            stringstream s;
            s << instrument ": Unsupported API (TMU_PR_CONNECT_SETUP task = " << IntS(st.Task) << ").";
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
        }
            break;
    }
    return result;
}

//------------------------------------------------------------------------------
void PR_CONNECT_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    const UTL_TMU_CONNECT_STRUCT& st = static_cast<const UTL_TMU_CONNECT_STRUCT&>(value);

    switch (st.Task)
    {
        case UTL_TMU_DISCONNECT_TASK:  //
            RelayControl::getInstance()->Disconnect(pins, SUBSYS_TMU, st.InstrToMatrixOnly);
            break;

        case UTL_TMU_CONNECT_TASK:  //
            switch (st.Path)
            {
                case TMU_DIRECT_TO_DUT:
                    RelayControl::getInstance()->Connect(pins, SUBSYS_TMU);
                    break;

                case TMU_DISCONNECTED:
                    RelayControl::getInstance()->Disconnect(pins, SUBSYS_TMU, st.InstrToMatrixOnly);
                    break;
            }
            break;

        default:
            break;
    }
}

//------------------------------------------------------------------------------
PR_CONNECT_SETUP* prConnectSetup;

////////////////////////////////////////////////////////////////////////////////
//
PR_TRIGGER_TIME_DELAY::PR_TRIGGER_TIME_DELAY(int maxChannels) :
        UTL_PROPERTY_FLOAT_PM1D(TMU_PR_TRIGGER_TIME_DELAY, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxChannels, 0.0)
{
    /* Intentionally left blank */
}

void PR_TRIGGER_TIME_DELAY::GetConstraints(double& min, double& max) const  //
{
    min = 0.0;
    max = 20e-3;
}

PR_TRIGGER_TIME_DELAY *prTriggerTimeDelay;

////////////////////////////////////////////////////////////////////////////////
//
PR_TRIGGER_DELAY_SETUP::PR_TRIGGER_DELAY_SETUP():
    UTL_PROPERTY_STRUCT_PINML(TMU_PR_TRIGGER_DELAY_SETUP, UTL_PROPERTY_WRITE_ONLY) 
{
    /* Intentionally left blank */
}

bool PR_TRIGGER_DELAY_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    bool result = true;
    const UTL_TMU_TRIGGER_DELAY_STRUCT& st = (const UTL_TMU_TRIGGER_DELAY_STRUCT&)value;
    utl_IPinMLIter      piter;

    switch (st.Task)
    {
        case UTL_TMU_TIME_DELAY_TASK:
            result = propMgr->ValidateProperty( TMU_PR_TRIGGER_TIME_DELAY, pins, st.TimeDelay );
            break;

        case UTL_TMU_EVENT_DELAY_TASK:
            result = false;
            UTL_ReportError(UTL_ERR_UNSUPPORTED_API, instrument ": TMU.SetTriggerEventDelay() is not supported.");
            break;

        default:  //
        {
            stringstream s;
            s << instrument ": Unsupported API (PR_TRIGGER_DELAY_SETUP task =" << IntS(st.Task) << ").";
            result = false;
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
        }
    }
    return result;
}

void PR_TRIGGER_DELAY_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    const UTL_TMU_TRIGGER_DELAY_STRUCT& st =(const UTL_TMU_TRIGGER_DELAY_STRUCT&) value;
    utl_IPinMLIter     piter;
    utl_IRFloatM1DIter time_iter (st.TimeDelay, piter);
    switch (st.Task)
    {
        case UTL_TMU_TIME_DELAY_TASK:
        {
            for (piter = pins.Begin(); !piter.End(); ++piter)
            {
                int instance = (*piter).GetInstance();
                // trigger time delay is a multiple of 20e-9s
                prTriggerTimeDelay->SetCache(instance, encodeDAC(*time_iter, ITRG_CSR_DELAY_LSB) * ITRG_CSR_DELAY_LSB);
            }
            break;
        }
    }
}

////////////////////////////////////////////////////////////////////////////////
//
PR_TRIGGER_TYPE::PR_TRIGGER_TYPE(int maxChannels) :
        UTL_PROPERTY_ENUM_PM1D<TMU_TRIGGER_TYPE>(TMU_PR_TRIGGER_TYPE, UTL_PROPERTY_CACHE_ONLY, maxChannels, TMU_TRIGGER_IMMEDIATE)
{
    AddConstraint(TMU_TRIGGER_IMMEDIATE);
    AddConstraint(TMU_TRIGGER_ON_SYNCREF);
}

PR_TRIGGER_TYPE *prTriggerType;

////////////////////////////////////////////////////////////////////////////////
//
PR_TRIGGER_SYNC_REF::PR_TRIGGER_SYNC_REF(int maxChannels) :
        UTL_PROPERTY_STRING_PM1D(TMU_PR_TRIGGER_SYNC, UTL_PROPERTY_CACHE_ONLY, maxChannels, "")
{
    /* Intentionally left blank */
}

PR_TRIGGER_SYNC_REF *prTriggerSyncRef;

////////////////////////////////////////////////////////////////////////////////
//
PR_TRIGGER_SYNC_LINE::PR_TRIGGER_SYNC_LINE(int maxChannels) :
        UTL_PROPERTY_INT_PM1D(TMU_PR_TRIGGER_SYNC_LINE, UTL_PROPERTY_CACHE_ONLY, maxChannels, 0)
{
    /* Intentionally left blank */
}

void PR_TRIGGER_SYNC_LINE::GetConstraints(int& min, int& max) const  //
{
    min = 0;
    max = 7;
}

PR_TRIGGER_SYNC_LINE *prTriggerSyncLine;

////////////////////////////////////////////////////////////////////////////////
//
PR_TRIGGER_SETUP::PR_TRIGGER_SETUP() :
        UTL_PROPERTY_STRUCT_PINML(TMU_PR_TRIGGER_SETUP, UTL_PROPERTY_WRITE_ONLY)
{
    /* Intentionally left blank */
}

bool PR_TRIGGER_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const  //
{
    bool result = true;
    const UTL_TMU_TRIGGER_STRUCT& st = (const UTL_TMU_TRIGGER_STRUCT&) value;

    switch (st.Task)
    {
        case UTL_TMU_TRIGGER_TASK:
            if (st.Type == TMU_TRIGGER_ON_PIN)
            {
                UTL_ReportError(UTL_ERR_UNSUPPORTED_API, instrument ": TMU_TRIGGER_ON_PIN  is not supported.");
                result = false;
            }
            result = result && propMgr->ValidateProperty(TMU_PR_TRIGGER_TYPE, pins, TMUTriggerTypeM1D(pins.GetNumPins(), TMUTriggerTypeM(st.Type)));
            break;

        case UTL_TMU_TRIGGER_ON_SYNC_TASK:
            result = result && propMgr->ValidateProperty(TMU_PR_TRIGGER_SYNC_LINE, pins, st.SyncRefLine);
            break;

        default:  //
        {
            stringstream s;
            s << instrument ": Unsupported API (TMU_PR_TRIGGER_SETUP task = " << IntS(st.Task) << ").";
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
            result = false;
        }
            break;
    }
    return result;
}

////////////////////////////////////////////////////////////////////////////////
//
void PR_TRIGGER_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{

    const UTL_TMU_TRIGGER_STRUCT& st = (const UTL_TMU_TRIGGER_STRUCT&) value;
    utl_IPinMLIter piter;
    utl_IRIntM1DIter syncLineItr(st.SyncRefLine, piter);

    switch (st.Task)
    {
        case UTL_TMU_TRIGGER_TASK:

            for (piter = pins.Begin(); !piter.End(); ++piter)
            {
                int instance = (*piter).GetInstance();
                prTriggerType->SetCache(instance, st.Type);
            }
            break;

        case UTL_TMU_TRIGGER_ON_SYNC_TASK:

            for (piter = pins.Begin(); !piter.End(); piter++)
            {
                int instance = (*piter).GetInstance();
                prTriggerType->SetCache(instance, st.Type);
                prTriggerSyncRef->SetCache(instance, st.SyncRef);
                prTriggerSyncLine->SetCache(instance, *syncLineItr);
            }
            break;
        default:
            break;
    }
}

/******************************************************************************\
| Measure Section                                                              |
|                                                                              |
\******************************************************************************/
////////////////////////////////////////////////////////////////////////////////
//
PR_INVALID_MEASURE_VALUE::PR_INVALID_MEASURE_VALUE(int maxChannels) :
        UTL_PROPERTY_FLOAT_PM1D(TMU_PR_INVALID_MEASURE_VALUE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxChannels, UTL_FAIL_VALUE)
{
    /* Intentionally left blank */
}

PR_INVALID_MEASURE_VALUE *prInvalidMeasureValue;

////////////////////////////////////////////////////////////////////////////////
//
PR_MEASURE_TYPE::PR_MEASURE_TYPE(int maxChannels) :
        UTL_PROPERTY_ENUM_PM1D<TMU_MEASURE_TYPE>(TMU_PR_MEASURE_TYPE, UTL_PROPERTY_CACHE_ONLY, maxChannels, TMU_MEASURE_RISE_TIME)
{
    AddConstraint(TMU_MEASURE_DUTY_CYCLE);
    AddConstraint(TMU_MEASURE_DELAY);
    AddConstraint(TMU_MEASURE_RISE_TIME);
    AddConstraint(TMU_MEASURE_FALL_TIME);
    AddConstraint(TMU_MEASURE_PULSE_WIDTH);
}

PR_MEASURE_TYPE *prMeasureType;

////////////////////////////////////////////////////////////////////////////////
//
PR_READ_STATUS::PR_READ_STATUS(int maxChannels) :
        UTL_PROPERTY_ENUM_PM1D<UTL::TMU_STATUS>(TMU_PR_READ_STATUS, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE), maxChannels, TMU_STATUS_IDLE)
{
    /* Intentionally left blank */
}

void PR_READ_STATUS::Read(const utl_IPinML& pins, TMUStatusM1D& value)
{
    utl_IPinMLIter piter;
    utl_IRWEnumM1DIter viter(value, piter);
    Register& reg(TesterBusIf().getThreadInfo().getHWContext().getRegister());

    for (piter = pins.Begin(); !piter.End(); ++piter)
    {
        reg.setResource(piter->GetTesterBusResourceItem());
        int wfCsrRunStatus = (reg.read(WF_CSR) & WF_CSR_RUN_ST) >> WF_CSR_RUN_ST_OFFSET;

        switch (wfCsrRunStatus)
        {
            case 0:
                *viter = TMU_STATUS_IDLE;
                break;
            case 1:
                *viter = TMU_STATUS_BUSY;
                break;
            case 2:
                *viter = TMU_STATUS_MEASURING;
                break;
            default:
                *viter = TMU_STATUS_IDLE;
                break;
        }
    }
}

////////////////////////////////////////////////////////////////////////////////
//
PR_COMPARATOR::PR_COMPARATOR(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) :
        UTL_PROPERTY_ENUM_PM1D<TMU_COMPARATOR>(propertyId, usageFlags, maxChannels, TMU_CMP_HIGH)
{
    AddConstraint(TMU_CMP_HIGH);
    AddConstraint(TMU_CMP_MID);
    AddConstraint(TMU_CMP_LOW);
    AddConstraint(TMU_CMP_REF_PIN);
    AddConstraint(TMU_CMP_REF_PIN_MASK);
}

////////////////////////////////////////////////////////////////////////////////
//
PR_START_COMPARATOR::PR_START_COMPARATOR(int maxChannels) :
        PR_COMPARATOR(TMU_PR_START_COMPARATOR, UTL_PROPERTY_CACHE_ONLY, maxChannels)
{
    /* Intentionally left blank */
}

PR_START_COMPARATOR *prStartCmp;

////////////////////////////////////////////////////////////////////////////////
//
PR_STOP_COMPARATOR::PR_STOP_COMPARATOR(int maxChannels) :
        PR_COMPARATOR(TMU_PR_STOP_COMPARATOR, UTL_PROPERTY_CACHE_ONLY, maxChannels)
{
    /* Intentionally left blank */
}

PR_STOP_COMPARATOR *prStopCmp;

////////////////////////////////////////////////////////////////////////////////
//
PR_EDGE::PR_EDGE(TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) :
        UTL_PROPERTY_ENUM_PM1D<TMU_EDGE_TYPE>(propertyId, usageFlags, maxChannels, TMU_RISING_EDGE)
{
    AddConstraint(TMU_RISING_EDGE);
    AddConstraint(TMU_FALLING_EDGE);
}

////////////////////////////////////////////////////////////////////////////////
//
PR_START_EDGE::PR_START_EDGE(int maxChannels) :
        PR_EDGE(TMU_PR_START_EDGE, UTL_PROPERTY_CACHE_ONLY, maxChannels)
{
    /* Intentionally left blank */
}

PR_START_EDGE *prStartEdge;

////////////////////////////////////////////////////////////////////////////////
//
PR_STOP_EDGE::PR_STOP_EDGE(int maxChannels) :
        PR_EDGE(TMU_PR_STOP_EDGE, UTL_PROPERTY_CACHE_ONLY, maxChannels)
{
    /* Intentionally left blank */
}

PR_STOP_EDGE *prStopEdge;

////////////////////////////////////////////////////////////////////////////////
//
PR_DELAY_DIRECTION::PR_DELAY_DIRECTION(int maxChannels) :
        UTL_PROPERTY_ENUM_PM1D<TMU_DELAY_DIRECTION>(0, UTL_PROPERTY_CACHE_ONLY, maxChannels, (TMU_DELAY_DIRECTION) -1)
{
    AddConstraint(TMU_DELAY_REF_TO_INPUT);
    AddConstraint(TMU_DELAY_REF_TO_OUTPUT);
}

PR_DELAY_DIRECTION *prDelayDirection;

////////////////////////////////////////////////////////////////////////////////
//
PR_SAMPLES::PR_SAMPLES(int maxChannels) :
        UTL_PROPERTY_UNSIGNED_PM1D(TMU_PR_SAMPLES, UTL_PROPERTY_CACHE_ONLY, maxChannels, 1)
{
    /* Intentionally left blank */
}

void PR_SAMPLES::GetConstraints(unsigned int & min, unsigned int& max) const  //
{
    min = 1;
    max = 15;
}

PR_SAMPLES *prSamples;

////////////////////////////////////////////////////////////////////////////////
//
PR_MEASURED_SAMPLES::PR_MEASURED_SAMPLES(int maxChannels) :
        UTL_PROPERTY_UNSIGNED_PM1D(0, UTL_PROPERTY_CACHE_ONLY, maxChannels, 0)
{
    /* Intentionally left blank */
}

PR_MEASURED_SAMPLES *prMeasuredSamples;

////////////////////////////////////////////////////////////////////////////////
//TMU.ReadReferenceWaveformCount
PR_READ_REFERENCE_WAVEFORM_COUNT::PR_READ_REFERENCE_WAVEFORM_COUNT(int maxChannels) :
        UTL_PROPERTY_UNSIGNED_PM1D(TMU_PR_READ_REFERENCE_WAVEFORM_COUNT, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_THREAD_SAFE), maxChannels, 1)
{
    /* Intentionally left blank */
}

void PR_READ_REFERENCE_WAVEFORM_COUNT::Read(const utl_IPinML& pins, UnsignedM1D& count)
{
    static const bool isSim = Core::TesterBus::TesterItf::isSimMode();
    utl_IPinMLIter piter;
    utl_IRWUnsignedM1DIter countIter(count, piter);

    if (isSim)
    {  // returns expected count
        for (piter = pins.Begin(); !piter.End(); ++piter)
        {
            int instance = piter->GetInstance();
            int mode = prDutWaveformRealResolution->GetCache(instance) / 20; /*20 ns*/
            int count = prMeasureExpectedWaveformCount->GetCache(instance);

            if (mode == 0) *countIter = count * 7;
            else if (mode == 1) *countIter = count * 14;
            else *countIter = count;
        }
    }
    else
    {  // returns real count
        Register& reg = TesterBusIf().getThreadInfo().getHWContext().getRegister();

        for (piter = pins.Begin(); !piter.End(); ++piter)
        {
            int instance = piter->GetInstance();
            int bankNo = piter->GetBoardChannel() / 8 % 2;
            int regValue = 0;

            reg.setRegisterBus(piter->GetTesterBusResourceItem().getRegisterBus());

            if (bankNo == 0) regValue = reg.read(WF_TREF_SAMP_CNT_BANK_A);
            else regValue = reg.read(WF_TREF_SAMP_CNT_BANK_B);

            int count = (regValue & WF_TREF_SAMP_CNT_BANK_A_VAL) >> WF_TREF_SAMP_CNT_BANK_A_VAL_OFFSET;
            int eqSampling = (regValue & WF_TREF_SAMP_CNT_BANK_A_EQ_TIME_SAMPLING) >> WF_TREF_SAMP_CNT_BANK_A_EQ_TIME_SAMPLING_OFFSET;
            int decimation = (regValue & WF_TREF_SAMP_CNT_BANK_A_SKIP_SZ) >> WF_TREF_SAMP_CNT_BANK_A_SKIP_SZ_OFFSET;

            int mode = 0;
            if (eqSampling == 0)
            {
                mode = decimation + 1;
            }

            if (mode == 0) *countIter = count * 7;
            else if (mode == 1) *countIter = count * 14;
            else *countIter = count;
        }
    }
}

PR_READ_REFERENCE_WAVEFORM_COUNT *prReadReferenceWaveformCount;

////////////////////////////////////////////////////////////////////////////////
//
PR_MEASURE_WAVEFORM_COUNT::PR_MEASURE_WAVEFORM_COUNT(int maxChannels) :
        UTL_PROPERTY_UNSIGNED_PM1D(TMU_PR_READ_MEASURE_WAVEFORM_COUNT, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS), maxChannels, 1)
{
    /* Intentionally left blank */
}

void PR_MEASURE_WAVEFORM_COUNT::GetConstraints(unsigned int & min, unsigned int& max) const  //
{
    min = 1;
    max = 8192;
}

void PR_MEASURE_WAVEFORM_COUNT::Read(const utl_IPinML& pins, UnsignedM1D& value)
{
    static const bool isSim = Core::TesterBus::TesterItf::isSimMode();

    if (isSim) prMeasureExpectedWaveformCount->Get(pins, value);
    else prMeasureActualWaveformCount->Read(pins, value);
}

PR_MEASURE_WAVEFORM_COUNT *prMeasureWaveformCount;

////////////////////////////////////////////////////////////////////////////////
//
PR_MEASURE_EXPECTED_WAVEFORM_COUNT::PR_MEASURE_EXPECTED_WAVEFORM_COUNT(int maxChannels) :
        UTL_PROPERTY_UNSIGNED_PM1D(0, UTL_PROPERTY_CACHE_ONLY, maxChannels, 1)
{
    /* Intentionally left blank */
}

PR_MEASURE_EXPECTED_WAVEFORM_COUNT *prMeasureExpectedWaveformCount;

////////////////////////////////////////////////////////////////////////////////
//
PR_MEASURE_ACTUAL_WAVEFORM_COUNT::PR_MEASURE_ACTUAL_WAVEFORM_COUNT(int maxChannels) :
        UTL_PROPERTY_UNSIGNED_PM1D(0, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS), maxChannels, 1)
{
    /* Intentionally left blank */
}

void PR_MEASURE_ACTUAL_WAVEFORM_COUNT::Read(const utl_IPinML& pins, UnsignedM1D& invalue)
{
    utl_IPinMLIter piter;
    utl_IRWUnsignedM1DIter actualCountIter(invalue, piter);

    Register& reg = TesterBusIf().getThreadInfo().getHWContext().getRegister();

    for (piter = pins.Begin(); !piter.End(); ++piter)
    {
        int instance = piter->GetInstance();
        reg.setResource(piter->GetTesterBusResourceItem());

        *actualCountIter = (reg.read(WF_SAMP_CNT) & WF_SAMP_CNT_VAL) >> WF_SAMP_CNT_VAL_OFFSET;
    }
}

PR_MEASURE_ACTUAL_WAVEFORM_COUNT *prMeasureActualWaveformCount;

////////////////////////////////////////////////////////////////////////////////
//
PR_VOH::PR_VOH(int maxChannels) :
        UTL_PROPERTY_FLOAT_PM1D(TMU_PR_VOH, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), maxChannels, 0)
{
    /* Intentionally left blank */
}

void PR_VOH::GetConstraints(double& min, double& max) const  //
{
    min = VMIN;
    max = VMAX;
}

void PR_VOH::Read(const utl_IPinML& pins, FloatM1D& invalue)
{
    UTL_ReportError(UTL_ERR_UNSUPPORTED_API, instrument ": TMU.GetVoh() is not supported.");
}
PR_VOH* prVoh;
////////////////////////////////////////////////////////////////////////////////
//
PR_VOL::PR_VOL(int maxChannels) :
        UTL_PROPERTY_FLOAT_PM1D(TMU_PR_VOL, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), maxChannels, 0)
{
    /* Intentionally left blank */
}

void PR_VOL::GetConstraints(double& min, double& max) const  //
{
    min = VMIN;
    max = VMAX;
}

void PR_VOL::Read(const utl_IPinML& pins, FloatM1D& invalue)
{
    UTL_ReportError(UTL_ERR_UNSUPPORTED_API, instrument ": TMU.GetVol() is not supported.");
}

PR_VOL* prVol;
////////////////////////////////////////////////////////////////////////////////
//
PR_VMID::PR_VMID(int maxChannels) :
        UTL_PROPERTY_FLOAT_PM1D(TMU_PR_VMID, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), maxChannels, 0)
{
    /* Intentionally left blank */
}

void PR_VMID::GetConstraints(double& min, double& max) const  //
{
    min = VMIN;
    max = VMAX;
}

void PR_VMID::Read(const utl_IPinML& pins, FloatM1D& invalue)
{
    UTL_ReportError(UTL_ERR_UNSUPPORTED_API, instrument ": TMU.GetVmid() is not supported.");
}

PR_VMID* prVmid;
////////////////////////////////////////////////////////////////////////////////
//
PR_RISE_VOL_VALUE::PR_RISE_VOL_VALUE(int maxChannels) :
        UTL_PROPERTY_FLOAT_PM1D((TMU_PR) 0, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxChannels, 0)
{
    /* Intentionally left blank */
}

PR_RISE_VOL_VALUE *prRiseVolValue;

////////////////////////////////////////////////////////////////////////////////
//

PR_RISE_VMID_VALUE::PR_RISE_VMID_VALUE(int maxChannels) :
        UTL_PROPERTY_FLOAT_PM1D((TMU_PR) 0, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxChannels, 0)
{
    /* Intentionally left blank */
}

PR_RISE_VMID_VALUE *prRiseVmidValue;

////////////////////////////////////////////////////////////////////////////////
//
PR_RISE_VOH_VALUE::PR_RISE_VOH_VALUE(int maxChannels) :
        UTL_PROPERTY_FLOAT_PM1D((TMU_PR) 0, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxChannels, 0)
{
    /* Intentionally left blank */
}

PR_RISE_VOH_VALUE *prRiseVohValue;

////////////////////////////////////////////////////////////////////////////////
//
PR_FALL_VOL_VALUE::PR_FALL_VOL_VALUE(int maxChannels) :
        UTL_PROPERTY_FLOAT_PM1D((TMU_PR) 0, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxChannels, 0)
{
    /* Intentionally left blank */
}

PR_FALL_VOL_VALUE *prFallVolValue;

////////////////////////////////////////////////////////////////////////////////
PR_FALL_VMID_VALUE::PR_FALL_VMID_VALUE(int maxChannels) :
        UTL_PROPERTY_FLOAT_PM1D((TMU_PR) 0, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxChannels, 0)
{
    /* Intentionally left blank */
}

PR_FALL_VMID_VALUE *prFallVmidValue;
////////////////////////////////////////////////////////////////////////////////
//
PR_FALL_VOH_VALUE::PR_FALL_VOH_VALUE(int maxChannels) :
        UTL_PROPERTY_FLOAT_PM1D((TMU_PR) 0, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxChannels, 0)
{
    /* Intentionally left blank */
}

PR_FALL_VOH_VALUE *prFallVohValue;

////////////////////////////////////////////////////////////////////////////////
//
PR_RISE_VOL_TIME::PR_RISE_VOL_TIME(int maxChannels) :
        UTL_PROPERTY_FLOAT_PM1D((TMU_PR) 0, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxChannels, NAN)
{
    /* Intentionally left blank */
}

PR_RISE_VOL_TIME *prRiseVolTime;

////////////////////////////////////////////////////////////////////////////////
//

PR_RISE_VMID_TIME::PR_RISE_VMID_TIME(int maxChannels) :
        UTL_PROPERTY_FLOAT_PM1D((TMU_PR) 0, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxChannels, NAN)
{
    /* Intentionally left blank */
}

PR_RISE_VMID_TIME *prRiseVmidTime;

////////////////////////////////////////////////////////////////////////////////
//
PR_RISE_VOH_TIME::PR_RISE_VOH_TIME(int maxChannels) :
        UTL_PROPERTY_FLOAT_PM1D((TMU_PR) 0, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxChannels, NAN)
{
    /* Intentionally left blank */
}

PR_RISE_VOH_TIME *prRiseVohTime;

////////////////////////////////////////////////////////////////////////////////
//
PR_FALL_VOL_TIME::PR_FALL_VOL_TIME(int maxChannels) :
        UTL_PROPERTY_FLOAT_PM1D((TMU_PR) 0, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxChannels, NAN)
{
    /* Intentionally left blank */
}

PR_FALL_VOL_TIME *prFallVolTime;

////////////////////////////////////////////////////////////////////////////////
PR_FALL_VMID_TIME::PR_FALL_VMID_TIME(int maxChannels) :
        UTL_PROPERTY_FLOAT_PM1D((TMU_PR) 0, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxChannels, NAN)
{
    /* Intentionally left blank */
}

PR_FALL_VMID_TIME *prFallVmidTime;
////////////////////////////////////////////////////////////////////////////////
//
PR_FALL_VOH_TIME::PR_FALL_VOH_TIME(int maxChannels) :
        UTL_PROPERTY_FLOAT_PM1D((TMU_PR) 0, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxChannels, NAN)
{
    /* Intentionally left blank */
}

PR_FALL_VOH_TIME *prFallVohTime;

////////////////////////////////////////////////////////////////////////////////
//
PR_MEASURE_RESULT::PR_MEASURE_RESULT(int maxChannels) :
        UTL_PROPERTY_FLOAT_PM1D((TMU_PR) 0, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxChannels, 0)
{
    /* Intentionally left blank */
}

PR_MEASURE_RESULT *prMeasureResult;

////////////////////////////////////////////////////////////////////////////////
//
#if 0
void TMU_EVENTS::dump()
{

    printf("%6s%20s%10s\n", "No", "Time", "Event");
    printf("%6s%20s%10s\n", "--", "----", "-----");
    int eventNo = 0;

    for (const_iterator it = begin(); it != end(); it++)
    {
        printf("%6d%20.10g%10d\n", eventNo++, it->first, it->second);
    }
}
#endif

MEASURE_EVENTS::MEASURE_EVENTS()
{
    /* Intentionally left blank */
}

void MEASURE_EVENTS::init(int maxChannels)
{
    resize(maxChannels);
    init();
}

void MEASURE_EVENTS::init()
{
    for (int i = 0; i < size(); i++)
    {
        at(i).clear();
    }
}

MEASURE_EVENTS measureEvents;

////////////////////////////////////////////////////////////////////////////////
//
PR_MEASURE_RATE::PR_MEASURE_RATE(int maxChannels) :
        UTL_PROPERTY_FLOAT_PM1D((TMU_PR) 0, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxChannels, NAN)
{
    /* Intentionally left blank */
}

PR_MEASURE_RATE *prMeasureRate;

////////////////////////////////////////////////////////////////////////////////
//

PR_DUT_WAVEFORM_PERIOD::PR_DUT_WAVEFORM_PERIOD(int maxChannels) :
        UTL_PROPERTY_FLOAT_PM1D((TMU_PR) 0, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxChannels, 0)
{
    /* Intentionally left blank */
}

PR_DUT_WAVEFORM_PERIOD *prDutWaveformPeriod;

////////////////////////////////////////////////////////////////////////////////
//
PR_DUT_WAVEFORM_USER_RESOLUTION::PR_DUT_WAVEFORM_USER_RESOLUTION(int maxChannels) :
        UTL_PROPERTY_FLOAT_PM1D((TMU_PR) 0, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxChannels, 0)
{
    /* Intentionally left blank */
}

PR_DUT_WAVEFORM_USER_RESOLUTION *prDutWaveformUserResolution;

////////////////////////////////////////////////////////////////////////////////
//
PR_DUT_WAVEFORM_REAL_RESOLUTION::PR_DUT_WAVEFORM_REAL_RESOLUTION(int maxChannels) :
        UTL_PROPERTY_UNSIGNED_PM1D((TMU_PR) 0, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxChannels, 0)
{
    /* Intentionally left blank */
}

PR_DUT_WAVEFORM_REAL_RESOLUTION *prDutWaveformRealResolution;

////////////////////////////////////////////////////////////////////////////////
//
PR_DUT_WAVEFORM_TYPE::PR_DUT_WAVEFORM_TYPE(int maxChannels) :
        UTL_PROPERTY_ENUM_PM1D<TMU_WAVEFORM_TYPE>((TMU_PR) 0, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxChannels, TMU_WAVEFORM_REPETITIVE)
{
    /* Intentionally left blank */
}

PR_DUT_WAVEFORM_TYPE* prDutWaveformType;

////////////////////////////////////////////////////////////////////////////////
// TMU.SetupWaveformMeasure
PR_SETUP_WAVEFORM_MEASURE::PR_SETUP_WAVEFORM_MEASURE() :
        UTL_PROPERTY_STRUCT_PINML(TMU_PR_SETUP_WAVEFORM_MEASURE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY))
{
    /* Intentionally left blank */
}

PR_SETUP_WAVEFORM_MEASURE* prSetupWaveformMeasure;

double PR_SETUP_WAVEFORM_MEASURE::CalculateRealResolution(double waveformPeriod, double resolution, TMU_WAVEFORM_TYPE waveformType)
{
    if (waveformType == TMU_WAVEFORM_REPETITIVE && (resolution + 1e-12 < LO_RES)) return HI_RES;
    else return trunc((resolution + 1e-12) / LO_RES) * LO_RES;
}

unsigned int PR_SETUP_WAVEFORM_MEASURE::CalculateCaptureMemorySize(double waveformPeriod, double resolution, TMU_WAVEFORM_TYPE waveformType)
{
    double actualResolution = CalculateRealResolution(waveformPeriod, resolution, waveformType);
    unsigned int memSize = round(waveformPeriod / actualResolution);

    if (waveformType == TMU_WAVEFORM_SINGLE_SHOT)
    {
        if (memSize * actualResolution + 1e-11 < waveformPeriod)
        {
            memSize += 1;  // Niraj request
        }
    }
    return memSize;
}

bool PR_SETUP_WAVEFORM_MEASURE::ValidateLevels(const utl_IPinML& pins, const TMULevelStruct& RiseLevel, const TMULevelStruct& FallLevel) const  //
{

    bool result = true;

    utl_IPinMLIter piter;

    utl_IRFloatM1DIter riseVolIter(RiseLevel.Vol, piter);
    utl_IRFloatM1DIter riseVmidIter(RiseLevel.Vmid, piter);
    utl_IRFloatM1DIter riseVohIter(RiseLevel.Voh, piter);
    utl_IRFloatM1DIter fallVolIter(FallLevel.Vol, piter);
    utl_IRFloatM1DIter fallVmidIter(FallLevel.Vmid, piter);
    utl_IRFloatM1DIter fallVohIter(FallLevel.Voh, piter);

    bool rVolScalar = RiseLevel.Vol.GetDataConfig() == SV_SCALAR_S;
    bool rVmidScalar = RiseLevel.Vmid.GetDataConfig() == SV_SCALAR_S;
    bool rVohScalar = RiseLevel.Voh.GetDataConfig() == SV_SCALAR_S;
    bool fVolScalar = FallLevel.Vol.GetDataConfig() == SV_SCALAR_S;
    bool fVmidScalar = FallLevel.Vmid.GetDataConfig() == SV_SCALAR_S;
    bool fVohScalar = FallLevel.Voh.GetDataConfig() == SV_SCALAR_S;
    bool levelsAreScalar = rVolScalar and rVmidScalar and rVohScalar and fVolScalar and fVmidScalar and fVohScalar;

    for (piter = pins.Begin(); !piter.End(); ++piter)
    {
        stringstream s;
        int instance = piter->GetInstance();

        ////////////////////////////////////////////////////////////////////////
        // Validate level constraints
        if (result && (*riseVolIter < VMIN or *riseVolIter > VMAX))
        {
            s << instrument ": RiseLevel.Vol value (" << *riseVolIter << ") for pin " << piter->GetPinName() << ", site " << piter->GetSite() << ", resource " << piter->GetResourceName() << " is out of pin constraints: min = " << VMIN << ", max = " << VMAX << "." << endl;
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
            result = false;
        }
        if (result && (*riseVmidIter < VMIN or *riseVmidIter > VMAX))
        {
            s << instrument ": RiseLevel.Vmid value (" << *riseVmidIter << ") for pin " << piter->GetPinName() << ", site " << piter->GetSite() << ", resource " << piter->GetResourceName() << " is out of pin constraints: min = " << VMIN << ", max = " << VMAX << "." << endl;
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
            result = false;
        }
        if (result && (*riseVohIter < VMIN or *riseVohIter > VMAX))
        {
            s << instrument ": RiseLevel.Voh value (" << *riseVohIter << ") for pin " << piter->GetPinName() << ", site " << piter->GetSite() << ", resource " << piter->GetResourceName() << " is out of pin constraints: min = " << VMIN << ", max = " << VMAX << "." << endl;
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
            result = false;
        }

        if (result && (*fallVolIter < VMIN or *fallVolIter > VMAX))
        {
            s << instrument ": FallLevel.Vol value (" << *fallVolIter << ") for pin " << piter->GetPinName() << ", site " << piter->GetSite() << ", resource " << piter->GetResourceName() << " is out of pin constraints: min = " << VMIN << ", max = " << VMAX << "." << endl;
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
            result = false;
        }
        if (result && (*fallVmidIter < VMIN or *fallVmidIter > VMAX))
        {
            s << instrument ": FallLevel.Vmid value (" << *fallVmidIter << ") for pin " << piter->GetPinName() << ", site " << piter->GetSite() << ", resource " << piter->GetResourceName() << " is out of pin constraints: min = " << VMIN << ", max = " << VMAX << "." << endl;
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
            result = false;
        }
        if (result && (*fallVohIter < VMIN or *fallVohIter > VMAX))
        {
            s << instrument ": FallLevel.Voh value (" << *fallVohIter << ") for pin " << piter->GetPinName() << ", site " << piter->GetSite() << ", resource " << piter->GetResourceName() << " is out of pin constraints: min = " << VMIN << ", max = " << VMAX << "." << endl;
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
            result = false;
        }

        ////////////////////////////////////////////////////////////////////////
        // Validate levels compatibility
        if (result && (*riseVolIter > *riseVmidIter))
        {
            s << instrument ": RiseLevel.Vol > RiseLevel.Vmid  (" << *riseVolIter << " > " << *riseVmidIter << ") for pin " << piter->GetPinName() << ", site " << piter->GetSite() << ", resource " << piter->GetResourceName() << "." << endl;
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
            result = false;
        }

        if (result && (*riseVolIter > *riseVohIter))
        {
            s << instrument ": RiseLevel.Vol > RiseLevel.Voh  (" << *riseVolIter << " > " << *riseVohIter << ") for pin " << piter->GetPinName() << ", site " << piter->GetSite() << ", resource " << piter->GetResourceName() << "." << endl;
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
            result = false;
        }

        if (result && (*riseVmidIter > *riseVohIter))
        {
            s << instrument ": RiseLevel.Vmid > RiseLevel.Voh  (" << *riseVmidIter << " > " << *riseVohIter << ") for pin " << piter->GetPinName() << ", site " << piter->GetSite() << ", resource " << piter->GetResourceName() << "." << endl;
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
            result = false;
        }

        if (result && (*fallVolIter > *fallVmidIter))
        {
            s << instrument ": FallLevel.Vol > FallLevel.Vmid  (" << *fallVolIter << " > " << *fallVmidIter << ") for pin " << piter->GetPinName() << ", site " << piter->GetSite() << ", resource " << piter->GetResourceName() << "." << endl;
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
            result = false;
        }

        if (result && (*fallVolIter > *fallVohIter))
        {
            s << instrument ": FallLevel.Vol > FallLevel.Voh  (" << *fallVolIter << " > " << *fallVohIter << ") for pin " << piter->GetPinName() << ", site " << piter->GetSite() << ", resource " << piter->GetResourceName() << "." << endl;
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
            result = false;
        }

        if (result && (*fallVmidIter > *fallVohIter))
        {
            s << instrument ": FallLevel.Vmid > FallLevel.Voh  (" << *fallVmidIter << " > " << *fallVohIter << ") for pin " << piter->GetPinName() << ", site " << piter->GetSite() << ", resource " << piter->GetResourceName() << "." << endl;
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
            result = false;
        }

        if (levelsAreScalar) break;
    }
    return result;
}

void PR_SETUP_WAVEFORM_MEASURE::UpdateLevels(const utl_IPinML& pins, const TMULevelStruct& RiseLevel, const TMULevelStruct& FallLevel)
{
    int numPins = pins.GetNumPins();

    utl_IPinMLIter piter;

    utl_IRFloatM1DIter riseVolIter(RiseLevel.Vol, piter);
    utl_IRFloatM1DIter riseVmidIter(RiseLevel.Vmid, piter);
    utl_IRFloatM1DIter riseVohIter(RiseLevel.Voh, piter);
    utl_IRFloatM1DIter fallVolIter(FallLevel.Vol, piter);
    utl_IRFloatM1DIter fallVmidIter(FallLevel.Vmid, piter);
    utl_IRFloatM1DIter fallVohIter(FallLevel.Voh, piter);

    Register& reg = TesterBusIf().getThreadInfo().getHWContext().getRegister();

    bool rVolScalar = RiseLevel.Vol.GetDataConfig() == SV_SCALAR_S;
    bool rVmidScalar = RiseLevel.Vmid.GetDataConfig() == SV_SCALAR_S;
    bool rVohScalar = RiseLevel.Voh.GetDataConfig() == SV_SCALAR_S;
    bool fVolScalar = FallLevel.Vol.GetDataConfig() == SV_SCALAR_S;
    bool fVmidScalar = FallLevel.Vmid.GetDataConfig() == SV_SCALAR_S;
    bool fVohScalar = FallLevel.Voh.GetDataConfig() == SV_SCALAR_S;

    //////////////////////////////////////////////////////////////////////////////////////////
    // any is scalar
    if (rVolScalar or rVmidScalar or rVohScalar or fVolScalar or fVmidScalar or fVohScalar)
    {
        for (Core::SegmentRsrcIter segIter(pins.GetFilteredTesterBusResource()); !segIter.atEnd(); ++segIter)
        {
            reg.setResource(*segIter);
            if (rVolScalar) reg.write(WF_RISE_LEVEL_LOW, WF_RISE_LEVEL_LOW_VAL_WE | ((encodeDAC(RiseLevel.Vol.GetScalarValue(), WF_RISE_LEVEL_LOW_VAL_LSB) << WF_RISE_LEVEL_LOW_VAL_OFFSET) & WF_RISE_LEVEL_LOW_VAL));
            if (rVmidScalar) reg.write(WF_RISE_LEVEL_MID, WF_RISE_LEVEL_MID_VAL_WE | ((encodeDAC(RiseLevel.Vmid.GetScalarValue(), WF_RISE_LEVEL_MID_VAL_LSB) << WF_RISE_LEVEL_MID_VAL_OFFSET) & WF_RISE_LEVEL_MID_VAL));
            if (rVohScalar) reg.write(WF_RISE_LEVEL_HIGH, WF_RISE_LEVEL_HIGH_VAL_WE | ((encodeDAC(RiseLevel.Voh.GetScalarValue(), WF_RISE_LEVEL_HIGH_VAL_LSB) << WF_RISE_LEVEL_HIGH_VAL_OFFSET) & WF_RISE_LEVEL_HIGH_VAL));

            if (fVolScalar) reg.write(WF_FALL_LEVEL_LOW, WF_FALL_LEVEL_LOW_VAL_WE | ((encodeDAC(FallLevel.Vol.GetScalarValue(), WF_FALL_LEVEL_LOW_VAL_LSB) << WF_FALL_LEVEL_LOW_VAL_OFFSET) & WF_FALL_LEVEL_LOW_VAL));
            if (fVmidScalar) reg.write(WF_FALL_LEVEL_MID, WF_FALL_LEVEL_MID_VAL_WE | ((encodeDAC(FallLevel.Vmid.GetScalarValue(), WF_FALL_LEVEL_MID_VAL_LSB) << WF_FALL_LEVEL_MID_VAL_OFFSET) & WF_FALL_LEVEL_MID_VAL));
            if (fVohScalar) reg.write(WF_FALL_LEVEL_HIGH, WF_FALL_LEVEL_HIGH_VAL_WE | ((encodeDAC(FallLevel.Voh.GetScalarValue(), WF_FALL_LEVEL_HIGH_VAL_LSB) << WF_FALL_LEVEL_HIGH_VAL_OFFSET) & WF_FALL_LEVEL_HIGH_VAL));
        }
    }
    //////////////////////////////////////////////////////////////////////////////////////////
    // any is not scalar
    if (not (rVolScalar and rVmidScalar and rVohScalar and fVolScalar and fVmidScalar and fVohScalar))
    {
        for (piter = pins.Begin(); !piter.End(); ++piter)
        {
            reg.setResource(piter->GetTesterBusResourceItem());

            if (!rVolScalar) reg.write(WF_RISE_LEVEL_LOW, WF_RISE_LEVEL_LOW_VAL_WE | ((encodeDAC(*riseVolIter, WF_RISE_LEVEL_LOW_VAL_LSB) << WF_RISE_LEVEL_LOW_VAL_OFFSET) & WF_RISE_LEVEL_LOW_VAL));
            if (!rVmidScalar) reg.write(WF_RISE_LEVEL_MID, WF_RISE_LEVEL_MID_VAL_WE | ((encodeDAC(*riseVmidIter, WF_RISE_LEVEL_MID_VAL_LSB) << WF_RISE_LEVEL_MID_VAL_OFFSET) & WF_RISE_LEVEL_MID_VAL));
            if (!rVohScalar) reg.write(WF_RISE_LEVEL_HIGH, WF_RISE_LEVEL_HIGH_VAL_WE | ((encodeDAC(*riseVohIter, WF_RISE_LEVEL_HIGH_VAL_LSB) << WF_RISE_LEVEL_HIGH_VAL_OFFSET) & WF_RISE_LEVEL_HIGH_VAL));

            if (!fVolScalar) reg.write(WF_FALL_LEVEL_LOW, WF_FALL_LEVEL_LOW_VAL_WE | ((encodeDAC(*fallVolIter, WF_FALL_LEVEL_LOW_VAL_LSB) << WF_FALL_LEVEL_LOW_VAL_OFFSET) & WF_FALL_LEVEL_LOW_VAL));
            if (!fVmidScalar) reg.write(WF_FALL_LEVEL_MID, WF_FALL_LEVEL_MID_VAL_WE | ((encodeDAC(*fallVmidIter, WF_FALL_LEVEL_MID_VAL_LSB) << WF_FALL_LEVEL_MID_VAL_OFFSET) & WF_FALL_LEVEL_MID_VAL));
            if (!fVohScalar) reg.write(WF_FALL_LEVEL_HIGH, WF_FALL_LEVEL_HIGH_VAL_WE | ((encodeDAC(*fallVohIter, WF_FALL_LEVEL_HIGH_VAL_LSB) << WF_FALL_LEVEL_HIGH_VAL_OFFSET) & WF_FALL_LEVEL_HIGH_VAL));
        }
    }

    for (piter = pins.Begin(); !piter.End(); ++piter)
    {
        int instance = piter->GetInstance();

        prRiseVolValue->SetCache(instance, *riseVolIter);
        prRiseVmidValue->SetCache(instance, *riseVmidIter);
        prRiseVohValue->SetCache(instance, *riseVohIter);
        prFallVolValue->SetCache(instance, *fallVolIter);
        prFallVmidValue->SetCache(instance, *fallVmidIter);
        prFallVohValue->SetCache(instance, *fallVohIter);
        prState->SetCache(instance, PR_STATE::SETUP_CHANGED);
    }
}

bool PR_SETUP_WAVEFORM_MEASURE::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const  //
{

    bool result = true;

    const UTL_TMU_SETUP_WAVEFORM_MEASURE_STRUCT& st = (const UTL_TMU_SETUP_WAVEFORM_MEASURE_STRUCT&) value;

    unsigned int minSamples;
    unsigned int maxSamples;

    switch (st.Task)
    {
        case UTL_TMU_SET_WAVEFORM_MEASURE_TASK:  //
        {
            ////////////////////////////////////////////////////////////////////
            // Validate TMU Measure Mode
            if (st.Mode != TMU_MEASURE_SE && st.Mode != TMU_MEASURE_DIFF)
            {
                stringstream s;
                s << instrument ": TMU_MEASURE_MODE = " << strstr(st.Mode.GetText(), "::") + 2 << " is not supported in TMU.SetupWaveformMeasure() API.";
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
                result = false;
            }

            ////////////////////////////////////////////////////////////////////
            // Validate Number of Samples
            prSamples->GetConstraints(minSamples, maxSamples);

            if (minSamples > st.Samples || st.Samples > maxSamples)
            {
                stringstream s;
                s << instrument << ": Number of samples specified in TMU.SetupWaveformMeasure(..., Samples = " << st.Samples << ") API call is out of range [" << minSamples << ".." << maxSamples << "]." << endl;
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
                result = false;
            }

            ////////////////////////////////////////////////////////////////////
            // Validate level constraints
            result = result && ValidateLevels(pins, st.RiseLevel, st.FallLevel);

            if (result && ((double) st.WaveformResolution >= LO_RES * 128))
            {
                stringstream s;
                s << instrument << ": WaveformResolution must be less than 2.56us. Provided value is " << Cosmos::SecondsValue((double) st.WaveformResolution) << ".";
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
                result = false;
            }

            ////////////////////////////////////////////////////////////////////
            // case TMU_WAVEFORM_REPETITIVE validations
            if (result && st.WaveformType == TMU_WAVEFORM_REPETITIVE)
            {
                // Validate that Master Clock Frequency is 50Mhz  when resolution is 1 ns
                if (((double) st.WaveformResolution + 1e-12 < LO_RES) && fabs(LTXC::Core::TesterBusIf().getMasterClockFreq() - 50e6) > 1e-16)
                {
                    stringstream s;
                    s << instrument << ": To make measurements with requested resolution of " << Cosmos::SecondsValue((double) st.WaveformResolution) << " the Master Clock Frequency must be 50MHz.";
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
                    result = false;
                }

                // Validate that DUT period is multiple of 20 ns
                if (fabs(round((double) st.DUTWaveformPeriod / LO_RES) * LO_RES - (double) st.DUTWaveformPeriod) > 1e-10)
                {
                    stringstream s;
                    s << instrument << ": DUTWaveformPeriod must be multiple of 20ns. Provided value is " << Cosmos::SecondsValue((double) st.DUTWaveformPeriod) << ".";
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
                    result = false;
                }

                // Validate that WaveformResolution is greater or equal 1ns
                if (result && ((double) st.WaveformResolution + 1e-12 < HI_RES))
                {
                    stringstream s;
                    s << instrument << ": Waveform resolution must be >= 1ns. Provided value is " << Cosmos::SecondsValue((double) st.WaveformResolution) << ".";
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
                    result = false;
                }
            }

            ////////////////////////////////////////////////////////////////////
            // case TMU_WAVEFORM_SINGLE_SHOT validations
            if (result && st.WaveformType == TMU_WAVEFORM_SINGLE_SHOT)
            {
                // Validate that WaveformResolution is greater or equal 20ns for WaveformType TMU_WAVEFORM_SINGLE_SHOT
                if (result && ((double) st.WaveformResolution + 1e-12 < LO_RES))
                {
                    stringstream s;
                    s << instrument << ": DUTWaveformPeriod must be >= 20ns for TMU_WAVEFORM_SINGLE_SHOT type measure. Provided value is " << Cosmos::SecondsValue((double) st.WaveformResolution) << ".";
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
                    result = false;
                }
            }

            ////////////////////////////////////////////////////////////////////
            // Validate memory size requirements
            prMeasureWaveformCount->GetConstraints(minSamples, maxSamples);

            int numSamples = CalculateCaptureMemorySize(st.DUTWaveformPeriod, st.WaveformResolution, st.WaveformType);

            if (result && numSamples > maxSamples)
            {
                stringstream s;
                s << instrument << ": The waveform cannot be captured with requested resolution of " << Cosmos::SecondsValue((double) st.WaveformResolution);
                s << ", the memory requirement for " << CalculateCaptureMemorySize(st.DUTWaveformPeriod, st.WaveformResolution, st.WaveformType);
                s << " samples exceeds the capability of instrument (Max: " << maxSamples << "). Try to decrease the waveform resolution or reduce capture duration.";
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
                result = false;
            }

            if (result && numSamples <= 2)
            {
                stringstream s;
                s << instrument << ": The waveform cannot be captured with requested resolution of " << st.WaveformResolution << "s ";
                s << "and DUTWaveformPeriod of " << st.DUTWaveformPeriod;
                if (st.DUTWaveformPeriod != UTL_VOID) s << "s";
                s << ". This combination of parameters renders capture size into invalid value. Try to change the waveform resolution or capture duration.";
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
                result = false;
            }
        }
            break;

        default:  //
        {
            stringstream s;
            s << instrument ": Unsupported API (PR_SETUP_WAVEFORM_MEASURE task = " << IntS(st.Task) << ").";
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
            result = false;
        }
            break;
    }
    return result;
}

void PR_SETUP_WAVEFORM_MEASURE::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    const UTL_TMU_SETUP_WAVEFORM_MEASURE_STRUCT& st = (const UTL_TMU_SETUP_WAVEFORM_MEASURE_STRUCT&) value;

    int numPins = pins.GetNumPins();

    switch (st.Task)
    {
        case UTL_TMU_SET_WAVEFORM_MEASURE_TASK:  //
        {
            UpdateLevels(pins, st.RiseLevel, st.FallLevel);

            int waveformCount = CalculateCaptureMemorySize(st.DUTWaveformPeriod, st.WaveformResolution, st.WaveformType);
            //double realResoulution = CalculateRealResolution(st.DUTWaveformPeriod, st.WaveformResolution, st.WaveformType);
            int realResoulution = (int) round(CalculateRealResolution(st.DUTWaveformPeriod, st.WaveformResolution, st.WaveformType) * 1e9);

            Register& reg(TesterBusIf().getThreadInfo().getHWContext().getRegister());
            for (utl_IPinMLIter piter = pins.Begin(); !piter.End(); ++piter)
            {
                int instance = piter->GetInstance();
                reg.setResource(piter->GetTesterBusResourceItem());
                TMU_MEASURE_MODE measureMode = st.Mode;

                if (measureMode == TMU_MEASURE_DIFF) reg.write(WF_PINS, WF_PINS_DIFFERENTIAL_WE | (1 << WF_PINS_DIFFERENTIAL_OFFSET));
                else if (measureMode == TMU_MEASURE_SE) reg.write(WF_PINS, WF_PINS_DIFFERENTIAL_WE | (0 << WF_PINS_DIFFERENTIAL_OFFSET));

                prSamples->SetCache(instance, st.Samples);
                prMeasureMode->SetCache(instance, st.Mode);
                prDutWaveformPeriod->SetCache(instance, st.DUTWaveformPeriod);
                prDutWaveformUserResolution->SetCache(instance, st.WaveformResolution);
                prDutWaveformRealResolution->SetCache(instance, realResoulution);
                prDutWaveformType->SetCache(instance, st.WaveformType);
                prMeasureExpectedWaveformCount->SetCache(instance, waveformCount);
            }
        }
            break;

        default:
            break;
    }
}

////////////////////////////////////////////////////////////////////////////////
//TMU.ReadReferenceWaveform
PR_READ_REFERENCE_WAVEFORM::PR_READ_REFERENCE_WAVEFORM() :
        UTL_PROPERTY_STRUCT_PINML(TMU_PR_READ_REFERENCE_WAVEFORM, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_THREAD_SAFE))
{
    /* Intentionally left blank */
}

PR_READ_REFERENCE_WAVEFORM* prReadReferenceWafeform;

bool PR_READ_REFERENCE_WAVEFORM::ValidateReadParams(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const  //
{
    const UTL_TMU_READ_REFERENCE_WAVEFORM_STRUCT& st = (const UTL_TMU_READ_REFERENCE_WAVEFORM_STRUCT&) value;

    bool result = true;
    int const waveformArraySize = st.Waveform.GetSize(1);

    UnsignedM1D actualCountM1D(pins.GetNumPins());
    prReadReferenceWaveformCount->Read(pins, actualCountM1D);
    int maxCount = maxValue(actualCountM1D);

    if (pins.GetNumPins() > st.Waveform.GetSize(2) && maxCount)
    {
        stringstream s;
        s << instrument << ": The waveform array size is not large enough to hold all the results from the pin selection. "
          << "Waveform array size = " << st.Waveform.GetSize(2) << ". Capture data size = " << maxCount << ". "
          << "Pins : " << *propMgr->GetCurrentPins() << ".";
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
        result = false;
    }

    if (waveformArraySize < maxCount)
    {
        stringstream s;
        s << instrument << ": The waveform array size insufficient to store the captured data. Waveform array size = " << waveformArraySize << ". Captured data size = " << maxCount << ". Pins:" << *propMgr->GetCurrentPins() << ".";
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
        result = false;
    }

    UnsignedM1D actualSampleRate(pins.GetNumPins(), 0);

    if (!prDutWaveformRealResolution->GetScalar(pins, actualSampleRate))
    {
        stringstream s;
        s << instrument << ": TMU.ReadReferenceWaveform must be called for pins that captured with the same resolution. Pins: " << *propMgr->GetCurrentPins() << ".";
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
        result = false;
    }

    return result;
}

void PR_READ_REFERENCE_WAVEFORM::Read(const utl_IPinML& pins, UTL_GENERIC_STRUCT& value)
{
    static const bool isSim = Core::TesterBus::TesterItf::isSimMode();

    UTL_TMU_READ_REFERENCE_WAVEFORM_STRUCT & st = (UTL_TMU_READ_REFERENCE_WAVEFORM_STRUCT&) value;
    if (!ValidateReadParams(pins, value))
        return;

    BoolM1D timeoutM1D(pins.GetNumPins());
    prTimeoutBool->Read(pins, timeoutM1D);

    int const waveformArraySize = st.Waveform.GetSize(1);
    if (waveformArraySize)
    {
        Register &reg = TesterBusIf().getThreadInfo().getHWContext().getRegister();

        for (Core::SegmentRsrcIter segIter(pins.GetFilteredTesterBusResource()); !segIter.atEnd(); ++segIter)
        {
            utl_IPinML perSegmentPins(pins);
            perSegmentPins.FilterToTesterBusRsrc(*segIter);
            std::vector<int> rawSamples;
            map<int, std::vector<double> > samples;

            reg.setRegisterBus(segIter->getRegisterBus());   // set first resource of the segment

            for (utl_IPinMLIter piter = perSegmentPins.Begin(); !piter.End(); ++piter)
            {
                int instance = piter->GetInstance();
                int bankNo = piter->GetBoardChannel() / 8 % 2;

                if (samples.find(bankNo) == samples.end())
                {
                    int regValue = 0;
                    reg.setRegisterBus(piter->GetTesterBusResourceItem().getRegisterBus());

                    if (bankNo == 0) regValue = reg.read(WF_TREF_SAMP_CNT_BANK_A);
                    else regValue = reg.read(WF_TREF_SAMP_CNT_BANK_B);

                    int numSamples = (regValue & WF_TREF_SAMP_CNT_BANK_A_VAL) >> WF_TREF_SAMP_CNT_BANK_A_VAL_OFFSET;
                    rawSamples.resize(numSamples);

                    int eqSampling = (regValue & WF_TREF_SAMP_CNT_BANK_A_EQ_TIME_SAMPLING) >> WF_TREF_SAMP_CNT_BANK_A_EQ_TIME_SAMPLING_OFFSET;
                    int decimation = (regValue & WF_TREF_SAMP_CNT_BANK_A_SKIP_SZ) >> WF_TREF_SAMP_CNT_BANK_A_SKIP_SZ_OFFSET;

                    int mode = 0;
                    if (eqSampling == 0)
                    {
                        mode = decimation + 1;
                    }

                    if (isSim) mode = prDutWaveformRealResolution->GetCache(instance) / 20; /*20 ns*/

                    if (mode == 0) numSamples *= 7;
                    else if (mode == 1) numSamples *= 14;

                    ArrayOfInt dmaBuffer((int*) rawSamples.data(), rawSamples.size(), false);

                    // loop to recover from dma interrupt
                    long long TryLimit = 3;
                    for (int tryCount(TryLimit); tryCount > 0; ) {
                        try {
                            reg.setRegisterBus(piter->GetTesterBusResourceItem().getRegisterBus());
                            reg.write(WF_TREF_SAMP_MEM_P, WF_TREF_SAMP_MEM_P_ADR_WE | WF_TREF_SAMP_MEM_P_BANK_SELECT_WE | ((bankNo << WF_TREF_SAMP_MEM_P_BANK_SELECT_OFFSET) & WF_TREF_SAMP_MEM_P_BANK_SELECT));
                            reg.dmaRead(WF_TREF_SAMP_MEM, dmaBuffer);
                            tryCount = 0; // Good dma, terminate try loop.
                        }
                        catch (LTXC::Cosmos::DmaInterrupt &err) {
                            if (--tryCount <= 0) {
                                err.prependDetail("DmaInterupt retried "+std::to_string(TryLimit)+" times", true);
                                throw err;
                            }
                        }
                        Cosmos::BaseException::clearException();
                    }
                    

                    samples[bankNo].resize(numSamples);

                    switch (mode)
                    {
                        case 0:
                            for (int i = 0; i < numSamples; i++)
                            {
                                int sweepNo = i % 10;
                                int bitNo = i / 10 % 14;
                                int wordNo = i / 140;
                                int sampleNo = (10 * (bitNo + wordNo * 14) + 7 * sweepNo) % numSamples;
                                samples[bankNo][sampleNo] = (rawSamples[sweepNo * numSamples / 140 + wordNo] >> bitNo) & 1;
                            }

                            st.DataSampleRate = 1e-9 / 7;
                            break;

                        case 1:
                            for (int sampleNo = 0; sampleNo < numSamples; sampleNo++)
                            {
                                samples[bankNo][sampleNo] = (rawSamples[sampleNo / 14] >> (sampleNo % 14)) & 1;
                            }

                            st.DataSampleRate = 20e-9 / 14;
                            break;
                        default:
                            for (int sampleNo = 0; sampleNo < numSamples; sampleNo++)
                            {
                                samples[bankNo][sampleNo] = (rawSamples[sampleNo] >> 13) & 1;
                            }

                            st.DataSampleRate = 20e-9 * mode;
                            break;
                    }
                }
            }

            for (utl_IPinMLIter piter = perSegmentPins.Begin(); !piter.End(); ++piter)
            {
                int instance = piter->GetInstance();
                int pinIndex = piter->GetPinIndex();
                int bankNo = piter->GetBoardChannel() / 8 % 2;
                SITE siteNo = piter->GetSite();
                double* pBuffer = 0;
                double* pEnd = 0;
                st.Waveform[siteNo][pinIndex].GetPointers(pBuffer, pEnd);

                if (!samples[bankNo].empty())
                    memcpy(pBuffer, samples[bankNo].data(), samples[bankNo].size() * sizeof(double));

                double invalidValue = prInvalidMeasureValue->GetCache(instance);
                for (int sampleNo = samples[bankNo].size(); sampleNo < pEnd - pBuffer; sampleNo++)
                {
                    pBuffer[sampleNo] = invalidValue;
                }
            }
        }
    }
}

////////////////////////////////////////////////////////////////////////////////
//TMU.ReadMeasureWaveform
PR_READ_MEASURE_WAVEFORM::PR_READ_MEASURE_WAVEFORM() :
        UTL_PROPERTY_STRUCT_PINML(TMU_PR_READ_MEASURE_WAVEFORM, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_THREAD_SAFE))
{
    /* Intentionally left blank */
}

bool PR_READ_MEASURE_WAVEFORM::ValidateReadParams(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const  //
{
    const UTL_TMU_READ_WAVEFORM_MEASURE_STRUCT& st = (const UTL_TMU_READ_WAVEFORM_MEASURE_STRUCT&) value;

    bool result = true;
    int const waveformArraySize = st.Waveform.GetSize(1);

    UnsignedM1D actualCountM1D(pins.GetNumPins());
    prMeasureWaveformCount->Read(pins, actualCountM1D);
    int maxCount = maxValue(actualCountM1D);

    if (pins.GetNumPins() > st.Waveform.GetSize(2) && maxCount)
    {
        stringstream s;
        s << instrument << ": The waveform array size is not large enough to hold all the results from the pin selection. Pins : " << *propMgr->GetCurrentPins() << ".";
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
        result = false;
    }

    if (waveformArraySize < maxCount)
    {
        stringstream s;
        s << instrument << ": The waveform array size insufficient to store the captured data. Waveform array size = " << waveformArraySize << ". Captured data size = " << maxCount << ". Pins:" << *propMgr->GetCurrentPins() << ".";
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
        result = false;
    }

#if 1
    UnsignedM1D actualSampleRate(pins.GetNumPins(), 0);
    if (!prDutWaveformRealResolution->GetScalar(pins, actualSampleRate))
    {
        stringstream s;
        s << instrument << ": TMU.ReadMeasureWaveform must be called for pins that captured with the same resolution. Pins: " << *propMgr->GetCurrentPins() << ".";
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
        result = false;
    }
#endif
    return result;
}

bool compareSRecsByBoardChannel(const utl_PinSRec* lhs, const utl_PinSRec* rhs)
{
    return lhs->GetBoardChannel() < rhs->GetBoardChannel();
}

void PR_READ_MEASURE_WAVEFORM::Read(const utl_IPinML& pins, UTL_GENERIC_STRUCT& value)
{
    UTL_TMU_READ_WAVEFORM_MEASURE_STRUCT& st = (UTL_TMU_READ_WAVEFORM_MEASURE_STRUCT&) value;
    if (!ValidateReadParams(pins, value))
        return;

    BoolM1D timeoutM1D(pins.GetNumPins());
    prTimeoutBool->Read(pins, timeoutM1D);

    int const waveformArraySize = st.Waveform.GetSize(1);

    if (waveformArraySize)
    {
        vector<const utl_PinSRec*> pmap;

        Register &reg = TesterBusIf().getThreadInfo().getHWContext().getRegister();
        for (Core::SegmentRsrcIter segIter(pins.GetFilteredTesterBusResource()); !segIter.atEnd(); ++segIter)
        {
            utl_IPinML perSegmentPins(pins);
            perSegmentPins.FilterToTesterBusRsrc(*segIter);

            for (utl_IPinMLIter piter = perSegmentPins.Begin(); !piter.End(); ++piter)
            {
                pmap.push_back(piter.operator->());
            }
            sort(pmap.begin(), pmap.end(), compareSRecsByBoardChannel);

            std::vector<int> samples;

            UnsignedM1D actualCountM1D(pins.GetNumPins());
            prMeasureWaveformCount->Read(pins, actualCountM1D);
            int maxCount = maxValue(actualCountM1D);

            samples.resize(maxCount * pmap.size());  // pmap.size() contains number of actual resources
            ArrayOfInt dmaBuffer(samples.data(), samples.size(), false);

            SitelessHwResource sitelessHwResource(segIter->getRegisterBus().getRsrcId());
            reg.setResource(sitelessHwResource);
            reg.write(WF_SAMP_MEM_DMA_CHANS, WF_SAMP_MEM_DMA_CHANS_ENABLE_WE | 0);
            reg.setResource(*segIter);
            reg.write(WF_SAMP_MEM_DMA_CHANS, WF_SAMP_MEM_DMA_CHANS_ENABLE_WE | WF_SAMP_MEM_DMA_CHANS_ENABLE);


            // loop to recover from dma interrupt
            long long TryLimit = 3;
            for (int tryCount(TryLimit); tryCount > 0; ) {
                try {
                    reg.setRegisterBus(segIter->getRegisterBus());   // set first resource of the segment
                    
                    reg.write(WF_SAMP_MEM_DMA_STADR, WF_SAMP_MEM_DMA_STADR_VAL_WE | ((0 << WF_SAMP_MEM_DMA_STADR_VAL_OFFSET) & WF_SAMP_MEM_DMA_STADR_VAL));
                    reg.write(WF_SAMP_MEM_DMA_RDSIZE, WF_SAMP_MEM_DMA_RDSIZE_VAL_WE | ((maxCount << WF_SAMP_MEM_DMA_RDSIZE_VAL_OFFSET) & WF_SAMP_MEM_DMA_RDSIZE_VAL));
                    reg.write(WF_SAMP_MEM_DMA_P, 0);
                    
                    reg.dmaRead(WF_SAMP_MEM_DMA, dmaBuffer);
                    tryCount = 0; // Good dma, terminate try loop.
                }
                catch (LTXC::Cosmos::DmaInterrupt &err) {
                    if (--tryCount <= 0) {
                        err.prependDetail("DmaInterupt retried "+std::to_string(TryLimit)+" times", true);
                        throw err;
                    }
                }
                Cosmos::BaseException::clearException();
            }
            

            for (int pinNo = 0; pinNo < pmap.size(); pinNo++)
            {
                int instance = pmap[pinNo]->GetInstance();
                int pinIndex = pmap[pinNo]->GetPinIndex();
                SITE siteNo = pmap[pinNo]->GetSite();
                bool samplesAreSaturated = false;
                double* pBuffer;
                double* pEnd;

                st.Waveform[siteNo][pinIndex].GetPointers(pBuffer, pEnd);

                reg.setResource(pmap[pinNo]->GetTesterBusResourceItem());
                int actualCount = (reg.read(WF_SAMP_CNT) & WF_SAMP_CNT_VAL) >> WF_SAMP_CNT_VAL_OFFSET;

                const int* perPinSamples = samples.data() + pinNo * maxCount;

                int sampleNo = 0;
                for (; sampleNo < actualCount; sampleNo++)
                {
                    double sample = decodeADC(perPinSamples[sampleNo], WF_SAMP_MEM_DMA_VAL, WF_SAMP_MEM_DMA_VAL_OFFSET, WF_SAMP_MEM_DMA_VAL_LSB);

                    if (perPinSamples[sampleNo] & WF_SAMP_MEM_DMA_UNF_OVF)
                    {
                        samplesAreSaturated = true;
                    }

                    pBuffer[sampleNo] = sample;
                }

                double invalidValue = prInvalidMeasureValue->GetCache(instance);

                for (; sampleNo < waveformArraySize; sampleNo++)
                {
                    pBuffer[sampleNo] = invalidValue;
                }

                st.DataSampleRate = prDutWaveformRealResolution->GetCache(instance) * 1e-9;

                if (samplesAreSaturated)
                {
                    stringstream s;
                    s << "Warning: " << instrument << ": some of waveform samples on pin " << pmap[pinNo]->GetPinName() << " ( site " << siteNo << ", " << pmap[pinNo]->GetResourceName() << ") are saturated." << endl;
                    cout << s.str();
                }
            }
        }
    }
}

////////////////////////////////////////////////////////////////////////////////
// TMU.GetPathDelay
PR_PATH_DELAY::PR_PATH_DELAY() :
        UTL_PROPERTY_STRUCT_PINML(TMU_PR_PATH_DELAY, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE))
{
    /* Intentionally left blank */
}

void PR_PATH_DELAY::Read(const utl_IPinML& pins, UTL_GENERIC_STRUCT& value)
{
    UTL_TMU_PATH_DELAY_STRUCT& st = (UTL_TMU_PATH_DELAY_STRUCT&) value;

    utl_IPinMLIter piter;
    utl_IRWFloatM1DIter resultIter(st.RValue, piter);

    AT1xCalApplicatorMrg* mgr = AT1xCalApplicatorMrg::getInstance();

    for (piter = pins.Begin(); !piter.End(); ++piter)
    {
        if (st.Path == "AT1:TIME_REF")
        {
            *resultIter = mgr->getT_tmu2TreP(piter->GetTesterBusResourceItem());
        }
        else if (st.Path == "AT1:SIGNAL")
        {
            *resultIter = mgr->getT_tmu2DUT(piter->GetTesterBusResourceItem());
        }
        else if (st.Path == "AT1:PASS_THROUGH")
        {
            *resultIter = mgr->getT_DUT2digP(piter->GetTesterBusResourceItem());
        }
        else
        {
            *resultIter = UTL_VOID_VALUE;
        }
    }
}

PR_PATH_DELAY* prPathDelay;

////////////////////////////////////////////////////////////////////////////////
// TMU.ReadWaveform...Samples
PR_READ_WAVEFORM_MEASURE_SAMPLES::PR_READ_WAVEFORM_MEASURE_SAMPLES() :
        UTL_PROPERTY_STRUCT_PINML(TMU_PR_READ_SAMPLES_FOR_TYPE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_THREAD_SAFE))
{
    /* Intentionally left blank */
}

void PR_READ_WAVEFORM_MEASURE_SAMPLES::Read(const utl_IPinML& pins, UTL_GENERIC_STRUCT& value)
{
    UTL_TMU_READ_WAVEFORM_MEASURE_SAMPLES_STRUCT& st = (UTL_TMU_READ_WAVEFORM_MEASURE_SAMPLES_STRUCT&) value;

    if (pins.GetNumPins() > st.ResultsM2D.GetSize(2))
    {
        stringstream s;
        s << instrument << ": The waveform array size is not large enough to hold all the results from the pin selection. Pins : " << *propMgr->GetCurrentPins() << ".";
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
        return;
    }

    TMU_DELAY_DIRECTION delayDirection = (TMU_DELAY_DIRECTION) st.DelayDirection;

    if (st.DelayDirection == UTL_VOID) delayDirection = (TMU_DELAY_DIRECTION) -1;

    if (SupportMethods::validateMeasurementParams(pins, st.Task, st.StartEdge, st.StartComparator, st.StopEdge, st.StopComparator, delayDirection, "Samples"))
    {
        int const numResults = st.ResultsM2D.GetSize(1);

        FloatM1D resultsM1D(pins.GetNumPins(), NAN);
        SupportMethods::readMeasurementSamples(pins, resultsM1D, st.ResultsM2D, st.Task, st.StartEdge, st.StartComparator, st.StopEdge, st.StopComparator, delayDirection);
        SupportMethods::updateMeasurementCaches(pins, resultsM1D, st.Task, st.StartEdge, st.StartComparator, st.StopEdge, st.StopComparator, delayDirection);
    }
}

////////////////////////////////////////////////////////////////////////////////
//
void SupportMethods::updatePostProcessResults(const utl_IPinML& pins)
{
    UnsignedM1D state(pins.GetNumPins());
    prState->Get(pins, state);
    bool setupChanged = state.AnyEqual(PR_STATE::SETUP_CHANGED);
    bool measurementInProgress = state.AnyEqual(PR_STATE::MEASUREMENT_IN_PROGRESS);

    if (setupChanged)
    {
        SupportMethods::applyFilterSettings(pins);

        Register& reg = TesterBusIf().getThreadInfo().getHWContext().getRegister();

        for (Core::SegmentRsrcIter segIter(pins.GetFilteredTesterBusResource()); !segIter.atEnd(); ++segIter)
        {
#if POST_PROCESS_ALL_PINS
            SitelessHwResource sitelessHwResource(segIter->getRegisterBus().getRsrcId());
            reg.setResource(sitelessHwResource);
            reg.write(WF_PINS, WF_PINS_ENABLE_WE | 0);
#endif
            reg.setResource(*segIter);
#if POST_PROCESS_ALL_PINS
            reg.write(WF_PINS, WF_PINS_ENABLE_WE | WF_PINS_ENABLE);
#endif
            reg.write(WF_CSR, WF_CSR_POST_PROC_WE | (1 << WF_CSR_POST_PROC_OFFSET));
        }

        BoolM1D timeoutM1D(pins.GetNumPins());
        prTimeoutBool->Read(pins, timeoutM1D);
    }

    if (setupChanged or measurementInProgress)
    {
        const unsigned int hiMask = 0x7FFF0000;
        const unsigned int loMask = 0x00007FFF;
        const unsigned int hiOffset = 16;
        const unsigned int loOffset = 0;

        for (Core::SegmentRsrcIter segIter(pins.GetFilteredTesterBusResource()); !segIter.atEnd(); ++segIter)
        {
            utl_IPinML perSegmentPins(pins);
            perSegmentPins.FilterToTesterBusRsrc(*segIter);

            map<int, std::vector<int>> items;
            int numPins = perSegmentPins.GetNumSRecs();
            Core::DmaAccessBuffer dmaAccess(Core::HWContext::getCurrentThreadHWContext().getRegister(), 192);

            for (utl_IPinMLIter piter = perSegmentPins.Begin(); !piter.End(); ++piter)
            {
                int instance = piter->GetInstance();
                PR_STATE::STATES state = (PR_STATE::STATES) prState->GetCache(instance);

                if (state == PR_STATE::MEASUREMENT_IN_PROGRESS or state == PR_STATE::SETUP_CHANGED)
                {
                    items[instance].resize(192);
                    ArrayOfInt dmaBuffer(items[instance].data(), 192, false);
                    dmaAccess.setResource(piter->GetTesterBusResourceItem());
                    dmaAccess.write(WF_POST_PROC_SRCH_RES_P, 0);
                    dmaAccess.postDmaRead(WF_POST_PROC_SRCH_RES, dmaBuffer);
                }
            }

            dmaAccess.doDma();
            dmaAccess.clear();

            for (utl_IPinMLIter piter = perSegmentPins.Begin(); !piter.End(); ++piter)
            {
                int instance = piter->GetInstance();
                unsigned int* buffer = (unsigned int*) items[instance].data();
                double duration = prDutWaveformPeriod->GetCache(instance);
                unsigned int numWaveformSamples = prMeasureExpectedWaveformCount->GetCache(instance);
                PR_STATE::STATES state = (PR_STATE::STATES) prState->GetCache(instance);

#if POST_PROCESS_ALL_PINS
                TMU_WAVEFORM_TYPE waveformType = prDutWaveformType->GetCache(instance);
#endif

                if (state == PR_STATE::MEASUREMENT_IN_PROGRESS or state == PR_STATE::SETUP_CHANGED)
                {
                    measureEvents[instance].clear();

                    double minTime;

                    for (int eventNo = 0; eventNo < 6; eventNo++)
                    {
                        double level;
                        minTime = NAN;
                        switch (eventNo)
                        {
                            case CRL:
                                level = prRiseVolValue->GetCache(instance);
                                break;
                            case CRM:
                                level = prRiseVmidValue->GetCache(instance);
                                break;
                            case CRH:
                                level = prRiseVohValue->GetCache(instance);
                                break;
                            case CFL:
                                level = prFallVolValue->GetCache(instance);
                                break;
                            case CFM:
                                level = prFallVmidValue->GetCache(instance);
                                break;
                            case CFH:
                                level = prFallVohValue->GetCache(instance);
                                break;
                        }

                        ///////////////////////////////////////////////////////////////
                        double resolution = HI_RES;
                        int EQ_TIME_SAMPLING = (buffer[eventNo * 32] >> 24) & 1;
                        int WF_SAMP_DECIMATION = ((buffer[eventNo * 32] >> 16) & 0x7F);

                        if (!EQ_TIME_SAMPLING) resolution = LO_RES * (WF_SAMP_DECIMATION + 1);

                        for (int sampleNo = 0; sampleNo < 16; sampleNo++)
                        {
                            unsigned int wordAt0 = buffer[eventNo * 32 + sampleNo * 2 + 0];
                            unsigned int wordAt1 = buffer[eventNo * 32 + sampleNo * 2 + 1];
                            signed int no = wordAt0 & 0x3FFF;
#if POST_PROCESS_ALL_PINS
                            if (waveformType == TMU_WAVEFORM_SINGLE_SHOT and no >= numWaveformSamples) break;
#endif
                            no %= numWaveformSamples;

                            double edgeTime = NAN;

                            if (wordAt0 & 0x8000)
                            {
                                double levelBefore = decodeADC(wordAt1, loMask, loOffset, WF_POST_PROC_RES_DATA_LSB);
                                double levelAfter = decodeADC(wordAt1, hiMask, hiOffset, WF_POST_PROC_RES_DATA_LSB);

                                // if NaN is passed as a level in level setup call the result would be NaN as well. We will discard NaN  as a valid result.
                                edgeTime = (no - (levelAfter - level) / (levelAfter - levelBefore)) * resolution;

                                // The measurement algorithms assume that events will be sorted by time and will come in following
                                // order: CRL, CRM, CRF, CFH, CFM, CFL; i.e will have time relationship as follows: Trl < Trm < Trh < Tfh < Tfm <  Tfl.
                                // However if comparators levels are the same that relationship will be broken.
                                // To prevent it from happening we add offsets  dTrl < dTrm < dTrh < dTfh < dTfm <  dTfl, see next 2 lines of code.
                                // The offset are so insignificant that will not affect any results.
                                if (eventNo < 3) edgeTime += eventNo * 1e-11;  // dTrl = 0, dTrm = 1e-11, dTrh = 2e-11
                                else edgeTime += (5 - eventNo) * 1e-11;        // dTfh = 0, dTfm = 1e-11, dTfl = 2e-11

                                if (edgeTime < 0) edgeTime += duration;
                                if (!isNan(edgeTime)) // Discarding NaN result.
                                    measureEvents[instance][edgeTime] = eventNo;

                                if (isNan(minTime)) minTime = edgeTime;
                                else if (minTime > edgeTime) minTime = edgeTime;
                            }
                            else break;
                        }

                        switch (eventNo)
                        {
                            case CRL:
                                prRiseVolTime->SetCache(instance, minTime);
                                break;
                            case CRM:
                                prRiseVmidTime->SetCache(instance, minTime);
                                break;
                            case CRH:
                                prRiseVohTime->SetCache(instance, minTime);
                                break;
                            case CFL:
                                prFallVolTime->SetCache(instance, minTime);
                                break;
                            case CFM:
                                prFallVmidTime->SetCache(instance, minTime);
                                break;
                            case CFH:
                                prFallVohTime->SetCache(instance, minTime);
                                break;
                        }

                    }
                    prState->SetCache(instance, PR_STATE::MEASUREMENT_DONE);
                }
            }
        }
    }
}

////////////////////////////////////////////////////////////////////////////////
//
unsigned int SupportMethods::converToEvent(TMU_EDGE_TYPE edgeType, TMU_COMPARATOR comparator)
{
    unsigned int event = 0;
    if (edgeType == TMU_RISING_EDGE)
    {
        if (comparator == TMU_CMP_LOW) event = CRL;
        else if (comparator == TMU_CMP_MID) event = CRM;
        else event = CRH;
    }
    else
    {
        if (comparator == TMU_CMP_LOW) event = CFL;
        else if (comparator == TMU_CMP_MID) event = CFM;
        else event = CFH;
    }
    return event;
}

///////////////////////////////////////////////////////////////////////////////
//
double SupportMethods::calculateInterval(int instance, double* pBuffer, uint32_t szBuffer, TMU_EDGE_TYPE startEdge, TMU_COMPARATOR startComparator, TMU_EDGE_TYPE stopEdge, TMU_COMPARATOR stopComparator)
{
    unsigned int numSamples = prSamples->GetCache(instance);
    unsigned int event1 = SupportMethods::converToEvent(startEdge, startComparator);
    unsigned int event2 = SupportMethods::converToEvent(stopEdge, stopComparator);
    TMU_EVENTS& events = measureEvents[instance];

    unsigned int sampleNo = 0;
    unsigned int eventNo = 0;

    double average = 0;

    double firstStamp = 0;
    double secondStamp = 0;

    for (TMU_EVENTS::const_iterator it = events.begin(); sampleNo < numSamples && it != events.end();)
    {
        if (eventNo == 0)
        {
            if (it->second == event1)
            {
                eventNo = 1;
                firstStamp = it->first;
            }
            else ++it;
        }
        else if (eventNo == 1)
        {
            if (it->second == event2)
            {
                eventNo = 0;
                secondStamp = it->first;
                double delta = secondStamp - firstStamp;

                if (pBuffer) pBuffer[sampleNo] = delta;
                average += delta;
                sampleNo++;
            }
            ++it;
        }
    }

    if (eventNo != 0)
    {
        if (prDutWaveformType->GetCache(instance) == TMU_WAVEFORM_REPETITIVE)
        {
            switch (event2)
            {
                case CRL:
                    secondStamp = prRiseVolTime->GetCache(instance) + prDutWaveformPeriod->GetCache(instance);
                    break;
                case CRM:
                    secondStamp = prRiseVmidTime->GetCache(instance) + prDutWaveformPeriod->GetCache(instance);
                    break;
                case CRH:
                    secondStamp = prRiseVohTime->GetCache(instance) + prDutWaveformPeriod->GetCache(instance);
                    break;
                case CFL:
                    secondStamp = prFallVolTime->GetCache(instance) + prDutWaveformPeriod->GetCache(instance);
                    break;
                case CFM:
                    secondStamp = prFallVmidTime->GetCache(instance) + prDutWaveformPeriod->GetCache(instance);
                    break;
                case CFH:
                    secondStamp = prFallVohTime->GetCache(instance) + prDutWaveformPeriod->GetCache(instance);
                    break;
            }
            double delta = secondStamp - firstStamp;

            if (!isNan(delta))
            {
                if (pBuffer) pBuffer[sampleNo] = delta;
                average += delta;
                sampleNo++;
            }
        }
    }

    double invalidValue = prInvalidMeasureValue->GetCache(instance);

    prMeasuredSamples->SetCache(instance, sampleNo);
    if (sampleNo == numSamples) average = average / sampleNo;
    else average = invalidValue;

    if (pBuffer)
    {
        for (; sampleNo < szBuffer; sampleNo++)
        {
            pBuffer[sampleNo] = invalidValue;
        }
    }

    return average;
}

///////////////////////////////////////////////////////////////////////////////
//
double SupportMethods::calculateRiseTime(int instance, double* pBuffer, uint32_t szBuffer, TMU_EDGE_TYPE startEdge, TMU_COMPARATOR startComparator, TMU_EDGE_TYPE stopEdge, TMU_COMPARATOR stopComparator)
{
    return calculateInterval(instance, pBuffer, szBuffer, startEdge, startComparator, stopEdge, stopComparator);
}
///////////////////////////////////////////////////////////////////////////////
//
double SupportMethods::calculateFallTime(int instance, double* pBuffer, uint32_t szBuffer, TMU_EDGE_TYPE startEdge, TMU_COMPARATOR startComparator, TMU_EDGE_TYPE stopEdge, TMU_COMPARATOR stopComparator)
{
    return calculateInterval(instance, pBuffer, szBuffer, startEdge, startComparator, stopEdge, stopComparator);
}

///////////////////////////////////////////////////////////////////////////////
//
double SupportMethods::calculatePulseWidth(int instance, double* pBuffer, uint32_t szBuffer, TMU_EDGE_TYPE startEdge, TMU_COMPARATOR startComparator, TMU_EDGE_TYPE stopEdge, TMU_COMPARATOR stopComparator)
{
    return calculateInterval(instance, pBuffer, szBuffer, startEdge, startComparator, stopEdge, stopComparator);
}

///////////////////////////////////////////////////////////////////////////////
//
double SupportMethods::calculateDelay(int instance, double* pBuffer, uint32_t szBuffer, TMU_EDGE_TYPE startEdge, TMU_COMPARATOR startComparator, TMU_EDGE_TYPE stopEdge, TMU_COMPARATOR stopComparator)
{
    unsigned int numSamples = prSamples->GetCache(instance);
    unsigned int event1 = SupportMethods::converToEvent(startEdge, startComparator);
    unsigned int event2 = SupportMethods::converToEvent(stopEdge, stopComparator);
    TMU_EVENTS& events = measureEvents[instance];

    unsigned int sampleNo = 0;
    unsigned int eventNo = 0;

    double average = 0;

    double firstStamp = 0;
    double secondStamp = 0;
    int sign = 1;

    for (TMU_EVENTS::const_iterator it = events.begin(); it != events.end(); ++it)
    {
        if (it->second == event1) break;
        else if (it->second == event2)
        {
            unsigned int temp = event1;
            event1 = event2;
            event2 = temp;
            sign = -1;
            break;
        }
    }

    for (TMU_EVENTS::const_iterator it = events.begin(); sampleNo < numSamples && it != events.end();)
    {
        if (eventNo == 0)
        {
            if (it->second == event1)
            {
                eventNo = 1;
                firstStamp = it->first;
            }
            else ++it;
        }
        else if (eventNo == 1)
        {
            if (it->second == event2)
            {
                eventNo = 0;
                secondStamp = it->first;
                double delta = sign * (secondStamp - firstStamp);

                if (pBuffer) pBuffer[sampleNo] = delta;
                average += delta;
                sampleNo++;
            }
            ++it;
        }
    }

    if (eventNo != 0)
    {
        if (prDutWaveformType->GetCache(instance) == TMU_WAVEFORM_REPETITIVE)
        {
            switch (event2)
            {
                case CRL:
                    secondStamp = prRiseVolTime->GetCache(instance) + prDutWaveformPeriod->GetCache(instance);
                    break;
                case CRM:
                    secondStamp = prRiseVmidTime->GetCache(instance) + prDutWaveformPeriod->GetCache(instance);
                    break;
                case CRH:
                    secondStamp = prRiseVohTime->GetCache(instance) + prDutWaveformPeriod->GetCache(instance);
                    break;
                case CFL:
                    secondStamp = prFallVolTime->GetCache(instance) + prDutWaveformPeriod->GetCache(instance);
                    break;
                case CFM:
                    secondStamp = prFallVmidTime->GetCache(instance) + prDutWaveformPeriod->GetCache(instance);
                    break;
                case CFH:
                    secondStamp = prFallVohTime->GetCache(instance) + prDutWaveformPeriod->GetCache(instance);
                    break;
            }

            double delta = sign * (secondStamp - firstStamp);

            if (!isNan(delta))
            {
                if (pBuffer) pBuffer[sampleNo] = delta;
                average += delta;
                sampleNo++;
            }
        }
    }

    double invalidValue = prInvalidMeasureValue->GetCache(instance);

    prMeasuredSamples->SetCache(instance, sampleNo);
    if (sampleNo == numSamples) average = average / sampleNo;
    else average = invalidValue;

    if (pBuffer)
    {
        for (; sampleNo < szBuffer; sampleNo++)
        {
            pBuffer[sampleNo] = invalidValue;
        }
    }

    return average;
}

///////////////////////////////////////////////////////////////////////////////
//
double SupportMethods::calculateDutyCycle(int instance, double* pBuffer, uint32_t szBuffer, TMU_EDGE_TYPE startEdge, TMU_COMPARATOR startComparator, TMU_EDGE_TYPE stopEdge, TMU_COMPARATOR stopComparator)
{
    unsigned int numSamples = prSamples->GetCache(instance);
    unsigned int event1 = SupportMethods::converToEvent(startEdge, startComparator);
    unsigned int event2 = SupportMethods::converToEvent(stopEdge, stopComparator);
    TMU_EVENTS& events = measureEvents[instance];

    unsigned int sampleNo = 0;
    unsigned int eventNo = 0;

    double average = 0;

    double firstStamp = 0;
    double secondStamp = 0;
    double thirdStamp = 0;
    double delta1;
    double delta2;
    double dutyCycle;

    for (TMU_EVENTS::const_iterator it = events.begin(); sampleNo < numSamples && it != events.end();)
    {
        if (eventNo == 0)
        {
            if (it->second == event1)
            {
                eventNo = 1;
                firstStamp = it->first;
            }
            else ++it;
        }
        else if (eventNo == 1)
        {
            if (it->second == event2)
            {
                eventNo = 2;
                secondStamp = it->first;
                delta1 = secondStamp - firstStamp;
            }
            ++it;
        }
        else if (eventNo == 2)
        {
            if (it->second == event1)
            {
                eventNo = 0;
                thirdStamp = it->first;
                delta2 = thirdStamp - firstStamp;
                dutyCycle = (delta1 / delta2) * 100;

                if (pBuffer) pBuffer[sampleNo] = dutyCycle;
                average += dutyCycle;

                firstStamp = thirdStamp;
                sampleNo++;
            }
            else ++it;
        }
    }

    if (prDutWaveformType->GetCache(instance) == TMU_WAVEFORM_REPETITIVE)
    {
        if (eventNo == 1)
        {
            switch (event2)
            {
                case CRL:
                    secondStamp = prRiseVolTime->GetCache(instance) + prDutWaveformPeriod->GetCache(instance);
                    break;
                case CRM:
                    secondStamp = prRiseVmidTime->GetCache(instance) + prDutWaveformPeriod->GetCache(instance);
                    break;
                case CRH:
                    secondStamp = prRiseVohTime->GetCache(instance) + prDutWaveformPeriod->GetCache(instance);
                    break;
                case CFL:
                    secondStamp = prFallVolTime->GetCache(instance) + prDutWaveformPeriod->GetCache(instance);
                    break;
                case CFM:
                    secondStamp = prFallVmidTime->GetCache(instance) + prDutWaveformPeriod->GetCache(instance);
                    break;
                case CFH:
                    secondStamp = prFallVohTime->GetCache(instance) + prDutWaveformPeriod->GetCache(instance);
                    break;
            }
            delta1 = secondStamp - firstStamp;
            if (!isNan(delta1)) eventNo = 2;
        }

        if (eventNo == 2)
        {

            switch (event1)
            {
                case CRL:
                    thirdStamp = prRiseVolTime->GetCache(instance) + prDutWaveformPeriod->GetCache(instance);
                    break;
                case CRM:
                    thirdStamp = prRiseVmidTime->GetCache(instance) + prDutWaveformPeriod->GetCache(instance);
                    break;
                case CRH:
                    thirdStamp = prRiseVohTime->GetCache(instance) + prDutWaveformPeriod->GetCache(instance);
                    break;
                case CFL:
                    thirdStamp = prFallVolTime->GetCache(instance) + prDutWaveformPeriod->GetCache(instance);
                    break;
                case CFM:
                    thirdStamp = prFallVmidTime->GetCache(instance) + prDutWaveformPeriod->GetCache(instance);
                    break;
                case CFH:
                    thirdStamp = prFallVohTime->GetCache(instance) + prDutWaveformPeriod->GetCache(instance);
                    break;
            }
            delta2 = thirdStamp - firstStamp;

            if (!isNan(delta2))
            {
                dutyCycle = (delta1 / delta2) * 100;

                if (pBuffer) pBuffer[sampleNo] = dutyCycle;
                average += dutyCycle;

                firstStamp = thirdStamp;
                sampleNo++;
            }
        }
    }

    double invalidValue = prInvalidMeasureValue->GetCache(instance);

    prMeasuredSamples->SetCache(instance, sampleNo);
    if (sampleNo == numSamples) average = average / sampleNo;
    else average = invalidValue;

    if (pBuffer)
    {
        for (; sampleNo < szBuffer; sampleNo++)
        {
            pBuffer[sampleNo] = invalidValue;
        }
    }

    return average;
}

////////////////////////////////////////////////////////////////////////////////
//
double SupportMethods::calculatePropagationDelay(int instance, double* pBuffer, uint32_t szBuffer, double calFactor, TMU_EDGE_TYPE edge, TMU_COMPARATOR comparator)
{
    unsigned int numSamples = prSamples->GetCache(instance);
    unsigned int event = SupportMethods::converToEvent(edge, comparator);
    TMU_EVENTS& events = measureEvents[instance];

    unsigned int sampleNo = 0;
    double offset = NAN;

    for (TMU_EVENTS::const_iterator it = events.begin(); it != events.end();)
    {
        if (it->second == event)
        {
            offset = it->first + calFactor;
            break;
        }
        ++it;
    }

    prMeasuredSamples->SetCache(instance, 1);

    if (pBuffer)
    {
        double invalidValue = prInvalidMeasureValue->GetCache(instance);

        if (isNan(offset)) pBuffer[0] = invalidValue;
        else pBuffer[0] = offset;

        for (unsigned int sampleNo = 1; sampleNo < szBuffer; sampleNo++)
        {
            pBuffer[sampleNo] = invalidValue;
        }
    }

    return offset;
}

////////////////////////////////////////////////////////////////////////////////
//
void SupportMethods::applyFilterSettings(const utl_IPinML& pins)
{
    uint32_t maxPostProcessSamples = 1;
    std::map<uint32_t, Resource> regValuesToResorceList;

    for (utl_IPinMLIter piter = pins.Begin(); !piter.End(); ++piter)
    {
        int instance = piter->GetInstance();
        TMU_FILTER_TYPE filterType = (TMU_FILTER_TYPE) prFilterType->GetCache(instance);
        double waveformType = prDutWaveformType->GetCache(instance);
        double waveformResolution = prDutWaveformRealResolution->GetCache(instance);
        uint32_t waveformCount = prMeasureExpectedWaveformCount->GetCache(instance);
        uint32_t numLevelDetectSamples = (waveformResolution * 1e-9 < LO_RES) ? 10 : 3;

        if (filterType != TMU_FILTER_BYPASS)
        {
            double filterFrequency = prFilterFrequency->GetCache(instance);
            double numSamples = 1e9 / filterFrequency / waveformResolution;

            if (filterFrequency < 1.0) numSamples = WF_LEVEL_DETECT_SAMP_SZ_VAL;

            numLevelDetectSamples = max((uint32_t) 1, (uint32_t) floor(numSamples));
            numLevelDetectSamples = min((uint32_t) WF_LEVEL_DETECT_SAMP_SZ_VAL, numLevelDetectSamples);
        }

        uint32_t numPostProcessSamples;
        if (waveformType == +TMU_WAVEFORM_SINGLE_SHOT) numPostProcessSamples = waveformCount;
        else numPostProcessSamples = numLevelDetectSamples + waveformCount + 1;
        maxPostProcessSamples = max(maxPostProcessSamples, numPostProcessSamples);

        regValuesToResorceList[numLevelDetectSamples] |= piter->GetTesterBusResourceItem();
    }

    Register& reg = TesterBusIf().getThreadInfo().getHWContext().getRegister();

    for (std::map<uint32_t, Resource>::const_iterator it = regValuesToResorceList.begin(); it != regValuesToResorceList.end(); ++it)
    {
        for (Core::SegmentRsrcIter segIter(it->second); !segIter.atEnd(); ++segIter)
        {
            reg.setResource(*segIter);
            reg.write(WF_LEVEL_DETECT_SAMP_SZ, WF_LEVEL_DETECT_SAMP_SZ_VAL_WE | (((it->first) << WF_LEVEL_DETECT_SAMP_SZ_VAL_OFFSET) & WF_LEVEL_DETECT_SAMP_SZ_VAL));
            reg.write(WF_POST_PROC_SAMP_SZ, WF_POST_PROC_SAMP_SZ_VAL_WE | (((maxPostProcessSamples) << WF_POST_PROC_SAMP_SZ_VAL_OFFSET) & WF_POST_PROC_SAMP_SZ_VAL));
        }
    }
}

////////////////////////////////////////////////////////////////////////////////
//
bool SupportMethods::validateMeasurementParams(const utl_IPinML& pins, UTL_TMU_WAVEFORM_MEASURE_TASK task, TMU_EDGE_TYPE startEdge, TMU_COMPARATOR startComparator, TMU_EDGE_TYPE stopEdge, TMU_COMPARATOR stopComparator, TMU_DELAY_DIRECTION delayDirection, const char* callNameSuffx)
{
    bool result = true;
    int numPins = pins.GetNumPins();

    switch (task)
    {
        case UTL_TMU_READ_DELAY_MEASURE_TASK:
            if (stopComparator == TMU_CMP_REF_PIN)
            {
                stringstream s;
                s << instrument ": The TMU_CMP_REF_PIN stop comparator can not be used as a parameter in TMU.ReadMeasureDelay" << callNameSuffx << "() API call.";
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
                result = false;
            }

            if (stopComparator == TMU_CMP_REF_PIN_MASK)
            {
                stringstream s;
                s << instrument ": The TMU_CMP_REF_PIN_MASK stop comparator can not be used as a parameter in TMU.ReadMeasureDelay" << callNameSuffx << "() API call.";
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
                result = false;
            }

            if (delayDirection == TMU_DELAY_OUTPUT_TO_INPUT)
            {
                stringstream s;
                s << instrument ": The TMU_DELAY_OUTPUT_TO_INPUT delay direction is not supported in TMU.ReadMeasureDelay" << callNameSuffx << "() API call.";
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
                result = false;
            }

            if (delayDirection == TMU_DELAY_OUTPUT_TO_OUTPUT)
            {
                stringstream s;
                s << instrument ": The TMU_DELAY_OUTPUT_TO_OUTPUT delay direction is not supported in TMU.ReadMeasureDelay" << callNameSuffx << "() API call.";
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
                result = false;
            }

            if (delayDirection == TMU_DELAY_INPUT_TO_INPUT)
            {
                stringstream s;
                s << instrument ": The TMU_DELAY_INPUT_TO_INPUT delay direction is not supported in TMU.ReadMeasureDelay" << callNameSuffx << "() API call.";
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
                result = false;
            }

            if (delayDirection == TMU_DELAY_INPUT_TO_OUTPUT)
            {
                stringstream s;
                s << instrument ": The TMU_DELAY_INPUT_TO_OUTPUT delay direction is not supported in TMU.ReadMeasureDelay" << callNameSuffx << "() API call.";
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
                result = false;
            }

            break;

        case UTL_TMU_READ_DUTYCYCLE_MEASURE_TASK:
            if (startComparator == TMU_CMP_REF_PIN || stopComparator == TMU_CMP_REF_PIN)
            {
                stringstream s;
                s << instrument ": The TMU_CMP_REF_PIN comparator can not be used as a parameter in TMU.ReadMeasureDutyCycle" << callNameSuffx << "() API call.";
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
                result = false;
            }

            if (startComparator == TMU_CMP_REF_PIN_MASK || stopComparator == TMU_CMP_REF_PIN_MASK)
            {
                stringstream s;
                s << instrument ": The TMU_CMP_REF_PIN_MASK comparator can not be used as a parameter in TMU.ReadMeasureDutyCycle" << callNameSuffx << "() API call.";
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
                result = false;
            }
            break;

        case UTL_TMU_READ_FALLTIME_MEASURE_TASK:
            if (startComparator == TMU_CMP_REF_PIN || stopComparator == TMU_CMP_REF_PIN)
            {
                stringstream s;
                s << instrument ": The TMU_CMP_REF_PIN comparator can not be used as a parameter in TMU.ReadFallTime" << callNameSuffx << "() API call.";
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
                result = false;
            }

            if (startComparator == TMU_CMP_REF_PIN_MASK || stopComparator == TMU_CMP_REF_PIN_MASK)
            {
                stringstream s;
                s << instrument ": The TMU_CMP_REF_PIN_MASK comparator can not be used as a parameter in TMU.ReadFallTime" << callNameSuffx << "() API call.";
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
                result = false;
            }

            if ((startComparator == TMU_CMP_HIGH) && (stopComparator == TMU_CMP_HIGH))
            {
                stringstream s;
                s << instrument ": The TMU_CMP_HIGH stop comparator can not be used together with the TMU_CMP_HIGH start comparator in TMU.ReadFallTime" << callNameSuffx << "() API call.";
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
                result = false;
            }

            if ((startComparator == TMU_CMP_MID) && (stopComparator == TMU_CMP_HIGH))
            {
                stringstream s;
                s << instrument ": The TMU_CMP_HIGH stop comparator can not be used together with the TMU_CMP_MID start comparator in TMU.ReadFallTime" << callNameSuffx << "() API call.";
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
                result = false;
            }

            if ((startComparator == TMU_CMP_MID) && (stopComparator == TMU_CMP_MID))
            {
                stringstream s;
                s << instrument ": The TMU_CMP_MID stop comparator can not be used together with the TMU_CMP_MID start comparator in TMU.ReadFallTime" << callNameSuffx << "() API call.";
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
                result = false;
            }

            if ((startComparator == TMU_CMP_LOW))
            {
                stringstream s;
                s << instrument ": The TMU_CMP_LOW start comparator can not be used in TMU.ReadFallTime" << callNameSuffx << "() API call.";
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
                result = false;
            }
            break;

        case UTL_TMU_READ_PULSEWIDTH_MEASURE_TASK:
            if (startComparator == TMU_CMP_REF_PIN || stopComparator == TMU_CMP_REF_PIN)
            {
                stringstream s;
                s << instrument ": The TMU_CMP_REF_PIN comparator can not be used as a parameter in TMU.ReadMeasurePulseWidth" << callNameSuffx << "() API call.";
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
                result = false;
            }

            if (startComparator == TMU_CMP_REF_PIN_MASK || stopComparator == TMU_CMP_REF_PIN_MASK)
            {
                stringstream s;
                s << instrument ": The TMU_CMP_REF_PIN_MASK comparator can not be used as a parameter in TMU.ReadMeasurePulseWidth" << callNameSuffx << "() API call.";
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
                result = false;
            }
            break;

        case UTL_TMU_READ_RISETIME_MEASURE_TASK:
            if (startComparator == TMU_CMP_REF_PIN || stopComparator == TMU_CMP_REF_PIN)
            {
                stringstream s;
                s << instrument ": The TMU_CMP_REF_PIN comparator can not be used as a parameter in TMU.ReadRiseTime" << callNameSuffx << "() API call.";
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
                result = false;
            }

            if (startComparator == TMU_CMP_REF_PIN_MASK || stopComparator == TMU_CMP_REF_PIN_MASK)
            {
                stringstream s;
                s << instrument ": The TMU_CMP_REF_PIN_MASK comparator can not be used as a parameter in TMU.ReadRiseTime" << callNameSuffx << "() API call.";
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
                result = false;
            }

            if ((startComparator == TMU_CMP_LOW) && (stopComparator == TMU_CMP_LOW))
            {
                stringstream s;
                s << instrument ": The TMU_CMP_LOW stop comparator can not be used together with the TMU_CMP_LOW start comparator in TMU.ReadRiseTime" << callNameSuffx << "() API call.";
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
                result = false;
            }

            if ((startComparator == TMU_CMP_MID) && (stopComparator == TMU_CMP_LOW))
            {
                stringstream s;
                s << instrument ": The TMU_CMP_LOW stop comparator can not be used together with the TMU_CMP_MID start comparator in TMU.ReadRiseTime" << callNameSuffx << "() API call.";
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
                result = false;
            }

            if ((startComparator == TMU_CMP_MID) && (stopComparator == TMU_CMP_MID))
            {
                stringstream s;
                s << instrument ": The TMU_CMP_MID stop comparator can not be used together with the TMU_CMP_MID start comparator in TMU.ReadRiseTime" << callNameSuffx << "() API call.";
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
                result = false;
            }

            if ((startComparator == TMU_CMP_HIGH))
            {
                stringstream s;
                s << instrument ": The TMU_CMP_HIGH start comparator can not be used in TMU.ReadRiseTime" << callNameSuffx << "() API call.";
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
                result = false;
            }
            break;
        case UTL_TMU_READ_WAVEFORM_MEASURE_TASK:
            break;
        default:
            break;
    }

    result = result && prStartCmp->Validate(pins, TMUComparatorM1D(numPins, (TMU_COMPARATOR) startComparator));
    result = result && prStopCmp->Validate(pins, TMUComparatorM1D(numPins, (TMU_COMPARATOR) stopComparator));
    result = result && prStartEdge->Validate(pins, TMUEdgeTypeM1D(numPins, (TMU_EDGE_TYPE) startEdge));
    result = result && prStopEdge->Validate(pins, TMUEdgeTypeM1D(numPins, (TMU_EDGE_TYPE) stopEdge));

    return result;
}

////////////////////////////////////////////////////////////////////////////////
//
FloatM1D SupportMethods::getTref(const utl_IPinML& pins, TMU_EDGE_TYPE startEdge)
{
    FloatM1D tRef(pins.GetNumPins(), NAN);

    utl_IPinMLIter piter;
    utl_IRWFloatM1DIter tRefIter(tRef, piter);

    for (piter = pins.Begin(); !piter.End(); ++piter)
    {
        int instance = piter->GetInstance();
        double t = NAN;  // Tref Time

        unsigned int wfTrefResultVal = 0;
        Register& reg = TesterBusIf().getThreadInfo().getHWContext().getRegister();
        reg.setResource(piter->GetTesterBusResourceItem());

        if (startEdge == TMU_RISING_EDGE) wfTrefResultVal = reg.read(WF_TREF_L2H_RESULT);
        else if (startEdge == TMU_FALLING_EDGE) wfTrefResultVal = reg.read(WF_TREF_H2L_RESULT);

        if (wfTrefResultVal & WF_TREF_L2H_RESULT_VALID)
        {
            if (wfTrefResultVal & WF_TREF_L2H_RESULT_EQ_TIME_SAMPLING) t = ((wfTrefResultVal & WF_TREF_L2H_RESULT_VAL) >> WF_TREF_L2H_RESULT_VAL_OFFSET) * HI_RES / 7;
            else t = ((wfTrefResultVal & WF_TREF_L2H_RESULT_VAL) >> WF_TREF_L2H_RESULT_VAL_OFFSET) * LO_RES / 14;

            *tRefIter = t;
        }
    }
    return tRef;
}

////////////////////////////////////////////////////////////////////////////////
//
double SupportMethods::calFactor(const utl_PinSRec& pinSrec, TMU_MEASURE_MODE measureMode, TMU_DELAY_DIRECTION delayDirection)
{
    double delay = 0;
    switch (delayDirection)
    {
        case TMU_DELAY_REF_TO_INPUT:
            delay = AT1xCalApplicatorMrg::getInstance()->getT_DUTrcv(pinSrec.GetTesterBusResourceItem(), measureMode == TMU_MEASURE_DIFF);
            break;
        case TMU_DELAY_REF_TO_OUTPUT:
            delay = AT1xCalApplicatorMrg::getInstance()->getT_DUTdrv(pinSrec.GetTesterBusResourceItem(), measureMode == TMU_MEASURE_DIFF);
            break;
        default:
            break;
    }
    return delay;
}

////////////////////////////////////////////////////////////////////////////////
//
void SupportMethods::updateMeasurementCaches(const utl_IPinML& pins, const FloatM1D& results, UTL_TMU_WAVEFORM_MEASURE_TASK task, TMU_EDGE_TYPE startEdge, TMU_COMPARATOR startComparator, TMU_EDGE_TYPE stopEdge, TMU_COMPARATOR stopComparator, TMU_DELAY_DIRECTION delayDirection)
{
    utl_IPinMLIter piter;

    for (piter = pins.Begin(); !piter.End(); ++piter)
    {
        int instance = piter->GetInstance();

        switch (task)
        {
            case UTL_TMU_READ_DELAY_MEASURE_TASK:
                prMeasureType->SetCache(instance, TMU_MEASURE_DELAY);
                prStartEdge->SetCache(instance, startEdge);
                prStartCmp->SetCache(instance, startComparator);
                prStopEdge->SetCache(instance, stopEdge);
                prStopCmp->SetCache(instance, stopComparator);
                prDelayDirection->SetCache(instance, delayDirection);
                break;

            case UTL_TMU_READ_DUTYCYCLE_MEASURE_TASK:
                prMeasureType->SetCache(instance, TMU_MEASURE_DUTY_CYCLE);
                prStartEdge->SetCache(instance, startEdge);
                prStartCmp->SetCache(instance, startComparator);
                prStopEdge->SetCache(instance, stopEdge);
                prStopCmp->SetCache(instance, stopComparator);
                prDelayDirection->SetCache(instance, -1);
                break;

            case UTL_TMU_READ_FALLTIME_MEASURE_TASK:
                prMeasureType->SetCache(instance, TMU_MEASURE_FALL_TIME);
                prStartEdge->SetCache(instance, TMU_FALLING_EDGE);
                prStartCmp->SetCache(instance, startComparator);
                prStopEdge->SetCache(instance, TMU_FALLING_EDGE);
                prStopCmp->SetCache(instance, stopComparator);
                prDelayDirection->SetCache(instance, -1);
                break;

            case UTL_TMU_READ_PULSEWIDTH_MEASURE_TASK:
                prMeasureType->SetCache(instance, TMU_MEASURE_PULSE_WIDTH);
                prStartEdge->SetCache(instance, startEdge);
                prStartCmp->SetCache(instance, startComparator);

                if (startEdge == TMU_RISING_EDGE) prStopEdge->SetCache(instance, TMU_FALLING_EDGE);
                else prStopEdge->SetCache(instance, TMU_RISING_EDGE);

                prStopCmp->SetCache(instance, stopComparator);
                prDelayDirection->SetCache(instance, -1);

                break;

            case UTL_TMU_READ_RISETIME_MEASURE_TASK:
                prMeasureType->SetCache(instance, TMU_MEASURE_RISE_TIME);
                prStartEdge->SetCache(instance, TMU_RISING_EDGE);
                prStartCmp->SetCache(instance, startComparator);
                prStopEdge->SetCache(instance, TMU_RISING_EDGE);
                prStopCmp->SetCache(instance, stopComparator);
                prDelayDirection->SetCache(instance, -1);
                break;

            case UTL_TMU_READ_WAVEFORM_MEASURE_TASK:
                break;
            default:
                break;
        }
    }
    prMeasureResult->SetCache(pins, results);
}

////////////////////////////////////////////////////////////////////////////////
//
void SupportMethods::readMeasurementAverage(const utl_IPinML& pins, FloatM1D& results, UTL_TMU_WAVEFORM_MEASURE_TASK task, TMU_EDGE_TYPE startEdge, TMU_COMPARATOR startComparator, TMU_EDGE_TYPE stopEdge, TMU_COMPARATOR stopComparator, TMU_DELAY_DIRECTION delayDirection)
{
    int numPins = pins.GetNumPins();
    BoolM1D timeoutM1D(numPins);
    FloatM1D tRef(numPins);

    prTimeoutBool->Read(pins, timeoutM1D);

    updatePostProcessResults(pins);

    if (startComparator == TMU_CMP_REF_PIN)
    {
        tRef = getTref(pins, startEdge);
    }

    utl_IPinMLIter piter;
    utl_IRWFloatM1DIter resultIter(results, piter);
    utl_IRFloatM1DIter tRefIter(tRef, piter);
    utl_IRBoolM1DIter timeoutIter(timeoutM1D, piter);

    for (piter = pins.Begin(); !piter.End(); ++piter)
    {
        int instance = piter->GetInstance();
        SITE siteNo = piter->GetSite();

        double result = NAN;
        double invalidValue = prInvalidMeasureValue->GetCache(instance);

        switch (task)
        {
            case UTL_TMU_READ_DELAY_MEASURE_TASK:

                if (startComparator == TMU_CMP_REF_PIN_MASK)
                {
                    result = calculatePropagationDelay(instance, NULL, 0, calFactor(*piter, (TMU_MEASURE_MODE) prMeasureMode->GetCache(instance), delayDirection), stopEdge, stopComparator);
                }
                else if (startComparator == TMU_CMP_REF_PIN)
                {
                    result = calculatePropagationDelay(instance, NULL, 0, calFactor(*piter, (TMU_MEASURE_MODE) prMeasureMode->GetCache(instance), delayDirection) - *tRefIter, stopEdge, stopComparator);
                }
                else
                {
                    result = calculateDelay(instance, NULL, 0, startEdge, startComparator, stopEdge, stopComparator);
                }

                break;

            case UTL_TMU_READ_DUTYCYCLE_MEASURE_TASK:
                result = calculateDutyCycle(instance, NULL, 0, startEdge, startComparator, stopEdge, stopComparator);
                break;

            case UTL_TMU_READ_FALLTIME_MEASURE_TASK:
                result = calculateFallTime(instance, NULL, 0, TMU_FALLING_EDGE, startComparator, TMU_FALLING_EDGE, stopComparator);
                break;

            case UTL_TMU_READ_PULSEWIDTH_MEASURE_TASK:
                if (startEdge == TMU_RISING_EDGE) result = calculatePulseWidth(instance, NULL, 0, startEdge, startComparator, TMU_FALLING_EDGE, stopComparator);
                else result = calculatePulseWidth(instance, NULL, 0, startEdge, startComparator, TMU_RISING_EDGE, stopComparator);
                break;

            case UTL_TMU_READ_RISETIME_MEASURE_TASK:
                result = calculateRiseTime(instance, NULL, 0, TMU_RISING_EDGE, startComparator, TMU_RISING_EDGE, stopComparator);
                break;

            case UTL_TMU_READ_WAVEFORM_MEASURE_TASK:
                break;
            default:
                break;
        }

        if (isNan(result) || (*timeoutIter))
            result = prInvalidMeasureValue->GetCache(instance);
        *resultIter = result;
    }
}

////////////////////////////////////////////////////////////////////////////////
//
void SupportMethods::readMeasurementSamples(const utl_IPinML& pins, FloatM1D& results, FloatM2D& samples, UTL_TMU_WAVEFORM_MEASURE_TASK task, TMU_EDGE_TYPE startEdge, TMU_COMPARATOR startComparator, TMU_EDGE_TYPE stopEdge, TMU_COMPARATOR stopComparator, TMU_DELAY_DIRECTION delayDirection)
{
    int numPins = pins.GetNumPins();
    BoolM1D timeoutM1D(numPins);
    FloatM1D tRef(numPins);

    prTimeoutBool->Read(pins, timeoutM1D);

    updatePostProcessResults(pins);

    if (startComparator == TMU_CMP_REF_PIN)
    {
        tRef = getTref(pins, startEdge);
    }

    utl_IPinMLIter piter;
    utl_IRWFloatM1DIter resultIter(results, piter);
    utl_IRFloatM1DIter tRefIter(tRef, piter);
    utl_IRBoolM1DIter timeoutIter(timeoutM1D, piter);

    uint32_t szBuffer = samples.GetSize(1);

    for (piter = pins.Begin(); !piter.End(); ++piter)
    {
        int instance = piter->GetInstance();
        int pinIndex = piter->GetPinIndex();
        SITE siteNo = piter->GetSite();

        double* pBuffer;
        double* pEnd;
        samples[(SITE) siteNo][pinIndex].GetPointers(pBuffer, pEnd);

        double result = NAN;
        double invalidValue = prInvalidMeasureValue->GetCache(instance);

        if (*timeoutIter)
        {

            for (uint32_t sampleNo = 0; sampleNo < szBuffer; sampleNo++)
            {
                pBuffer[sampleNo] = invalidValue;
            }
        }
        else
        {
            switch (task)
            {
                case UTL_TMU_READ_DELAY_MEASURE_TASK:

                    if (startComparator == TMU_CMP_REF_PIN_MASK)
                    {
                        result = calculatePropagationDelay(instance, pBuffer, szBuffer, calFactor(*piter, (TMU_MEASURE_MODE) prMeasureMode->GetCache(instance), delayDirection), stopEdge, stopComparator);
                    }
                    else if (startComparator == TMU_CMP_REF_PIN)
                    {
                        result = calculatePropagationDelay(instance, pBuffer, szBuffer, calFactor(*piter, (TMU_MEASURE_MODE) prMeasureMode->GetCache(instance), delayDirection) - *tRefIter, stopEdge, stopComparator);
                    }
                    else
                    {
                        result = calculateDelay(instance, pBuffer, szBuffer, startEdge, startComparator, stopEdge, stopComparator);
                    }
                    break;

                case UTL_TMU_READ_DUTYCYCLE_MEASURE_TASK:
                    result = calculateDutyCycle(instance, pBuffer, szBuffer, startEdge, startComparator, stopEdge, stopComparator);
                    break;

                case UTL_TMU_READ_FALLTIME_MEASURE_TASK:
                    result = calculateFallTime(instance, pBuffer, szBuffer, TMU_FALLING_EDGE, startComparator, TMU_FALLING_EDGE, stopComparator);
                    break;

                case UTL_TMU_READ_PULSEWIDTH_MEASURE_TASK:
                    if (startEdge == TMU_RISING_EDGE) result = calculatePulseWidth(instance, pBuffer, szBuffer, startEdge, startComparator, TMU_FALLING_EDGE, stopComparator);
                    else result = calculatePulseWidth(instance, pBuffer, szBuffer, startEdge, startComparator, TMU_RISING_EDGE, stopComparator);
                    break;

                case UTL_TMU_READ_RISETIME_MEASURE_TASK:
                    result = calculateRiseTime(instance, pBuffer, szBuffer, TMU_RISING_EDGE, startComparator, TMU_RISING_EDGE, stopComparator);
                    break;

                case UTL_TMU_READ_WAVEFORM_MEASURE_TASK:
                    break;
                default:
                    break;
            }
        }

        if (isNan(result) || (*timeoutIter))
        {
            result = prInvalidMeasureValue->GetCache(instance);
        }
        *resultIter = result;
    }
}

////////////////////////////////////////////////////////////////////////////////
//TMU.ReadMeasureWaveform
PR_READ_WAVEFORM_MEASURE_AVERAGE::PR_READ_WAVEFORM_MEASURE_AVERAGE() :
        UTL_PROPERTY_STRUCT_PINML(TMU_PR_READ_AVERAGE_FOR_TYPE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_THREAD_SAFE))
{
    /* Intentionally left blank */
}

void PR_READ_WAVEFORM_MEASURE_AVERAGE::Read(const utl_IPinML& pins, UTL_GENERIC_STRUCT& value)
{
    UTL_TMU_READ_WAVEFORM_MEASURE_AVERAGE_STRUCT& st = (UTL_TMU_READ_WAVEFORM_MEASURE_AVERAGE_STRUCT&) value;

    if (pins.GetNumPins() > st.ResultsM1D.GetSize(0))
    {
        stringstream s;
        s << instrument << ": The waveform array size is not large enough to hold all the results from the pin selection. Pins : " << *propMgr->GetCurrentPins() << ".";
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
        return;
    }

    TMU_DELAY_DIRECTION delayDirection = (TMU_DELAY_DIRECTION) st.DelayDirection;

    if (st.DelayDirection == UTL_VOID) delayDirection = (TMU_DELAY_DIRECTION) -1;

    if (SupportMethods::validateMeasurementParams(pins, st.Task, st.StartEdge, st.StartComparator, st.StopEdge, st.StopComparator, delayDirection, "Average"))
    {

        SupportMethods::readMeasurementAverage(pins, st.ResultsM1D, st.Task, st.StartEdge, st.StartComparator, st.StopEdge, st.StopComparator, delayDirection);
        SupportMethods::updateMeasurementCaches(pins, st.ResultsM1D, st.Task, st.StartEdge, st.StartComparator, st.StopEdge, st.StopComparator, delayDirection);
    }
}

PR_READ_WAVEFORM_MEASURE_AVERAGE *prReadWaveformMeasureAverage;

////////////////////////////////////////////////////////////////////////////////
// TMU.Start()
PR_START::PR_START() :
//         UTL_PROPERTY_INT_PINML(TMU_PR_START, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_CACHE))
        UTL_PROPERTY_INT_PINML(TMU_PR_START, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_CACHE))
{
    /* Intentionally left blank */
}

bool PR_START::Validate(const utl_IPinML& pins, const int& value) const  //
{
    // Extended validation. Check that differential measurement is starting for both pins of pair.
    if (UTL_DRIVER_MANAGER::IsExtendedValidation())
    {
        for (utl_IPinMLIter piter1 = pins.Begin(); !piter1.End(); piter1++)
        {
            int instance = piter1->GetInstance();
            if (prMeasureMode->GetCache(instance) == TMU_MEASURE_DIFF)
            {
                int searchSlot = piter1->GetBoardSlot();
                int searchChannel = piter1->GetBoardChannel() ^ 1;
                int found = false;

                for (utl_IPinMLIter piter2 = pins.Begin(); !piter2.End(); piter2++)
                {
                    if (piter2->GetBoardSlot() == searchSlot && piter2->GetBoardChannel() == searchChannel)
                    {
                        found = true;
                        continue;
                    }
                }

                if (!found)
                {
                    stringstream s;
                    s << instrument << ": TMU.Start(): The differential measurement is requested on pin '" << piter1->GetPinName() << "', SITE_" << piter1->GetSite() << ", Resource '" << piter1->GetResourceName() << "'. ";
                    s << "However the start on other channel of the differential pair is not requested. The result of measurement may be incorrect." << endl;
                    UTL_ReportExtValidationWarning(s.str().c_str());
//                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
                }
            }
        }
    }

// To avoid double/redundant validations and calculations the rest of error conditions will be processed in Write method.
    return true;
}

////////////////////////////////////////////////////////////////////////////////
//
void PR_START::Write(const utl_IPinML& pins, const int& value)
{
    TMUTriggerTypeM1D trigTypeM1D;
    IntM1D trigSyncLineM1D;
    UnsignedM1D realResolutionM1D;
    UnsignedM1D waveformCountM1D;
    TMUWaveformTypeM1D waveformTypeM1D;
    FloatM1D timeDelayM1D(pins.GetNumPins(), 0.0);

    unsigned int wfItrgCsrPRegValue = (ITRG_CSR_P_NUM_WE | ((1 << ITRG_CSR_P_NUM_OFFSET) & ITRG_CSR_P_NUM));  // 1 for WFMS event number
    unsigned int wfItrgCsrRegValue = ((ITRG_CSR_ERRB)  |    // Clear  ERRB bit as part of DLY value programming
                                      (ITRG_CSR_ERRA)  |    // Clear  ERRA bit as part of DLY value programming
                                      (ITRG_CSR_DLYIP) |    // Clear DLYIP bit as part of DLY value programming
                                      (ITRG_CSR_CTR_WE | ((1 << ITRG_CSR_CTRM_OFFSET) & ITRG_CSR_CTRM)));    // CTR mode = count events received when ARMED

    unsigned int wfCsrRegValue = WF_CSR_POST_PROC_WE | (1 << WF_CSR_POST_PROC_OFFSET) | WF_CSR_ARM_WE | WF_CSR_ARM;
    unsigned int evMapRegValue = (EVMAP_PTR_WE | (((0 << EVMAP_OUT_OFFSET) & EVMAP_OUT) |   // 0 for input event to the segment
                                                  ((1 << EVMAP_PTR_OFFSET) & EVMAP_PTR)));  // 1 for WFMS event number
    unsigned int wfPinsRegValue = WF_PINS_ENABLE_WE | WF_PINS_ENABLE;

    if (!prTriggerType->GetScalar(pins, trigTypeM1D))
    {
        stringstream s;
        s << instrument << ": Trigger type must be the same for all measure pins:" << endl << mkPinListForNonScalarValues(pins, trigTypeM1D);
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());

        return;
    }

    switch (trigTypeM1D.GetScalarValue())
    {
        case TMU_TRIGGER_IMMEDIATE:
            wfCsrRegValue |= WF_CSR_SWTRIG;
            wfItrgCsrRegValue |= ITRG_CSR_DLY_WE | ((0 << ITRG_CSR_DLY_OFFSET) & ITRG_CSR_DLY);
            evMapRegValue |= (EVMAP_EV_WE | ((7 << EVMAP_EV_OFFSET) & EVMAP_EV));  // No backplane trigger line (use last line as default)
            break;

        case TMU_TRIGGER_ON_SYNCREF:

            if (!prTriggerSyncLine->GetScalar(pins, trigSyncLineM1D))
            {
                stringstream s;
                StringM1D syncRefM1D;
                prTriggerSyncRef->GetScalar(pins, syncRefM1D);
                s << instrument << ": Trigger SyncRef must be the same for all measure pins:" << endl << mkPinListForNonScalarValues(pins, syncRefM1D);
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
                return;
            }
            if (!prTriggerTimeDelay->GetScalar(pins, timeDelayM1D))
            {
                stringstream s;
                s << instrument << ": Trigger Time Delay must be the same for all measure pins:" << endl << mkPinListForNonScalarValues(pins, timeDelayM1D);
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
                return;
            }
            unsigned int wfItrigDelayValue = encodeDAC(timeDelayM1D.GetScalarValue(), ITRG_CSR_DELAY_LSB);
            wfItrgCsrRegValue |= ITRG_CSR_DLY_WE | ((wfItrigDelayValue << ITRG_CSR_DLY_OFFSET) & ITRG_CSR_DLY);
            evMapRegValue |= (EVMAP_EV_WE | ((trigSyncLineM1D.GetScalarValue() << EVMAP_EV_OFFSET) & EVMAP_EV));  // Backplane trigger line
            break;
    }
    if (!prDutWaveformRealResolution->GetScalar(pins, realResolutionM1D))
    {
        stringstream s;
        s << instrument << ": Waveform Resolution must be the same for all measure pins:" << endl << mkPinListForNonScalarValues(pins, realResolutionM1D * 1e-9);
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
        return;
    }
    if (!prDutWaveformType->GetScalar(pins, waveformTypeM1D))
    {
        stringstream s;
        s << instrument << ": Waveform Type must be the same for all measure pins:" << endl << mkPinListForNonScalarValues(pins, waveformTypeM1D);
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
        return;
    }

    if (!prMeasureExpectedWaveformCount->GetScalar(pins, waveformCountM1D))
    {
        stringstream s;
        FloatM1D periodM1D;
        prDutWaveformPeriod->GetScalar(pins, periodM1D);
        s << instrument << ": Waveform Period must be the same for all measure pins:" << endl << mkPinListForNonScalarValues(pins, periodM1D);
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
        return;
    }

    double realResolution = realResolutionM1D.GetScalarValue() * 1e-9;
    unsigned int waveformCount = waveformCountM1D.GetScalarValue();
    unsigned int waveformType = waveformTypeM1D.GetScalarValue();

    unsigned int wfSampleSzRegValue = 0;
    unsigned int wfSampleSkipSzRegValue = 0;

    if (fabs(realResolution - HI_RES) > 1e-16)
    {
        // 20ns resolution
        unsigned int skipSamples = static_cast<unsigned int>(static_cast<int>(round(realResolution / LO_RES))) - 1;
        wfSampleSzRegValue = WF_SAMP_SZ_VAL_WE | ((waveformCount << WF_SAMP_SZ_VAL_OFFSET) & WF_SAMP_SZ_VAL);
        wfSampleSkipSzRegValue = WF_SAMP_SKIP_SZ_VAL_WE | ((skipSamples << WF_SAMP_SKIP_SZ_VAL_OFFSET) & WF_SAMP_SKIP_SZ_VAL);
        wfCsrRegValue |= WF_CSR_EQ_TIME_SAMPLING_WE | (0 << WF_CSR_EQ_TIME_SAMPLING_OFFSET);
    }
    else
    {
        wfSampleSzRegValue = WF_SAMP_SZ_VAL_WE | (((waveformCount / 20) << WF_SAMP_SZ_VAL_OFFSET) & WF_SAMP_SZ_VAL);
        wfSampleSkipSzRegValue = WF_SAMP_SKIP_SZ_VAL_WE | ((0 << WF_SAMP_SKIP_SZ_VAL_OFFSET) & WF_SAMP_SKIP_SZ_VAL);
        wfCsrRegValue |= WF_CSR_EQ_TIME_SAMPLING_WE | (1 << WF_CSR_EQ_TIME_SAMPLING_OFFSET);
    }

    // Don't change arbitrary the values of WF_POST_PROC_SAMP_SZ and WF_LEVEL_DETECT_SAMP_SZ registers.
    // These values affect fpga post processing algorithm and were carefully chosen in the discussion with Ben Brown, Howard Maassen, and David McConnell.
    unsigned int numPostProcessSamples = (realResolution < LO_RES) ? 10 : 3;

    unsigned int wfPostProcSampSzRegValue;
    if (waveformType == TMU_WAVEFORM_SINGLE_SHOT) wfPostProcSampSzRegValue = WF_POST_PROC_SAMP_SZ_VAL_WE | ((waveformCount << WF_POST_PROC_SAMP_SZ_VAL_OFFSET) & WF_POST_PROC_SAMP_SZ_VAL);
    else wfPostProcSampSzRegValue = WF_POST_PROC_SAMP_SZ_VAL_WE | (((waveformCount + numPostProcessSamples + 1) << WF_POST_PROC_SAMP_SZ_VAL_OFFSET) & WF_POST_PROC_SAMP_SZ_VAL);

    unsigned int wfDetectSampSzRegValue = WF_LEVEL_DETECT_SAMP_SZ_VAL_WE | (((numPostProcessSamples) << WF_LEVEL_DETECT_SAMP_SZ_VAL_OFFSET) & WF_LEVEL_DETECT_SAMP_SZ_VAL);
    Register& reg = TesterBusIf().getThreadInfo().getHWContext().getRegister();

    for (utl_IPinMLIter piter = pins.Begin(); !piter.End(); ++piter)
    {
        int instance = piter->GetInstance();
        prState->SetCache(instance, PR_STATE::MEASUREMENT_IN_PROGRESS);
        prMeasureRate->SetCache(instance, realResolution);
    }

    SupportMethods::applyFilterSettings(pins);

    for (Core::SegmentRsrcIter segIter(pins.GetFilteredTesterBusResource()); !segIter.atEnd(); ++segIter)
    {
        SitelessHwResource sitelessHwResource(segIter->getRegisterBus().getRsrcId());
        reg.setResource(sitelessHwResource);
        reg.write(WF_PINS, WF_PINS_ENABLE_WE | 0);

        reg.setResource(*segIter);
        reg.write(WF_CSR, WF_CSR_ABORT);
        reg.write(WF_SAMP_SZ, wfSampleSzRegValue);
        reg.write(WF_SAMP_SKIP_SZ, wfSampleSkipSzRegValue);
        reg.write(WF_PINS, wfPinsRegValue);
        reg.write(ITRG_CSR_P, wfItrgCsrPRegValue);
        reg.write(ITRG_CSR, wfItrgCsrRegValue);
        reg.write(EVMAP, evMapRegValue);
        reg.write(WF_CSR, wfCsrRegValue);
    }
}

////////////////////////////////////////////////////////////////////////////////
//

PR_TIMEOUT* prTimeout;

PR_TIMEOUT::PR_TIMEOUT() :
        UTL_PROPERTY_FLOAT_S(TMU_PR_TIMEOUT, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), 1.0)
{
    /* Intentionally left blank */
}

void PR_TIMEOUT::GetConstraints(double& min, double& max) const  //
{
    min = 0.0;
    max = 120.0;
}

////////////////////////////////////////////////////////////////////////////////
// This is TMU.Wait call
PR_TIMEOUT_BOOL::PR_TIMEOUT_BOOL(int maxChannels) :
        UTL_PROPERTY_BOOL_PM1D(TMU_PR_TIMEOUT_BOOL, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_THREAD_SAFE), maxChannels, FALSE)
{
    /* Intentionally left blank */
}

void PR_TIMEOUT_BOOL::Read(const utl_IPinML& pins, BoolM1D& value)
{

    Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());

    //we can not rely on prTimeout cache because  TMU_PR_TIMEOUT is  UTL_PROPERTY_TYPE_INTERNAL property
    FloatS timeoutS;
    prTimeout->Get(timeoutS);
    int timeout = timeoutS * 1e6;

    if (UTL_DataSeqManager::getInstance().IsSeqRecording())
    {
        if (timeout > AT1x_HELPER::AT1x_US_TIMEOUT)  // maximum allowed timeout in Data Sequencer is 0.5sec
        {
            std::ostringstream s;
            s << instrument << " Invalid timeout value of " << timeoutS << "S detected during the data sequencer recording." << std::endl
              << "Valid maximum timeout for TMU.SetTimeout() is " << AT1x_HELPER::AT1x_US_TIMEOUT * 1e-6 << "S for the data sequencer." << std::endl;
            UTL_ReportError(UTL_ERR_INVALID_SETUP, s.str().c_str(), UTL_VOID, NO_SITES, "Pin", *propMgr->GetCurrentPins(), __FILE__, __LINE__);
            return;
        }
    }

    for (Core::SegmentRsrcIter segIter(pins.GetFilteredTesterBusResource()); !segIter.atEnd(); ++segIter)
    {
        reg.setResource(segIter.getFirstResourceItem());
        Core::HwStatus::TagPtr tag(reg.getTag(0));
        tag->append(Core::HwStatus::Event(reg.getStatusItem("WFMS_BUSY"), Core::HwStatus::IsClear), timeout);   // wait in us
        hwc.usDelay() |= tag.get();
    }

    hwc.usDelay().wait();       // Wait for measurement done or all segment timeout to expired .

    utl_IPinMLIter piter;
    utl_IRWBoolM1DIter viter(value, piter);

    for (piter = pins.Begin(); !piter.End(); ++piter)
    {
        reg.setResource(piter->GetTesterBusResourceItem());
        *viter = reg.getStatusItem("WFMS_BUSY")->isSet();
    }
}

PR_TIMEOUT_BOOL *prTimeoutBool;

////////////////////////////////////////////////////////////////////////////////
//
PR_CURSOR::PR_CURSOR(int maxChannels) :
        UTL_PROPERTY_INT_PM1D(0, UTL_PROPERTY_CACHE_ONLY, maxChannels, RISE_VOL)
{
    /* Intentionally left blank */
}

PR_CURSOR* prCursor1;
PR_CURSOR* prCursor2;

////////////////////////////////////////////////////////////////////////////////
//
PR_INITIALIZE::PR_INITIALIZE() :
        UTL_PROPERTY_INT_PINML(TMU_PR_INITIALIZE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE))
{
    /* Intentionally left blank */
}
PR_INITIALIZE* prInitialize;

void PR_INITIALIZE::Write(const utl_IPinML& pins, const int& value)
{

    utl_IPinMLIter piter;
    Core::Register &reg(Core::TesterBusIf().getThreadInfo().getHWContext().getRegister());

    for (Core::SegmentRsrcIter segIter(pins.GetFilteredTesterBusResource()); !segIter.atEnd(); ++segIter)
    {
        reg.setResource(*segIter);
        reg.write(WF_CSR, WF_CSR_ABORT);  // abort measurements in progress

//        for (LTXC::Core::RsrcItemIter rsrciter(*segIter); !rsrciter.atEnd(); ++rsrciter)
//        {
//            reg.setResource(*rsrciter);
//        }
    }

    for (piter = pins.Begin(); !piter.End(); piter++)
    {
        int instance = (*piter).GetInstance();

        prTriggerType->SetCache(instance, prTriggerType->GetInitValue());
        prFilterType->SetCache(instance, prFilterType->GetInitValue());
        prFilterFrequency->SetCache(instance, prFilterFrequency->GetInitValue());

        prMeasureExpectedWaveformCount->SetCache(instance, prMeasureExpectedWaveformCount->GetInitValue());
        prDutWaveformPeriod->SetCache(instance, prDutWaveformPeriod->GetInitValue());
        prMeasureExpectedWaveformCount->SetCache(instance, prMeasureExpectedWaveformCount->GetInitValue());
        prInvalidMeasureValue->SetCache(instance, prInvalidMeasureValue->GetInitValue());
        prMeasureType->SetCache(instance, prMeasureType->GetInitValue());
        prStartCmp->SetCache(instance, prStartCmp->GetInitValue());
        prStopCmp->SetCache(instance, prStopCmp->GetInitValue());
        prStartEdge->SetCache(instance, prStartEdge->GetInitValue());
        prStopEdge->SetCache(instance, prStopEdge->GetInitValue());
        prSamples->SetCache(instance, prSamples->GetInitValue());
        prTriggerTimeDelay->SetCache(instance, prTriggerTimeDelay->GetInitValue());

        prRiseVolTime->SetCache(instance, prRiseVolTime->GetInitValue());
        prRiseVmidTime->SetCache(instance, prRiseVmidTime->GetInitValue());
        prRiseVohTime->SetCache(instance, prRiseVohTime->GetInitValue());
        prFallVolTime->SetCache(instance, prFallVolTime->GetInitValue());
        prFallVmidTime->SetCache(instance, prFallVmidTime->GetInitValue());
        prFallVohTime->SetCache(instance, prFallVohTime->GetInitValue());
        prMeasureResult->SetCache(instance, prMeasureResult->GetInitValue());

        measureEvents[instance].clear();
    }

    //we can not rely on prTimeout cache because  TMU_PR_TIMEOUT is  UTL_PROPERTY_TYPE_INTERNAL property
    //prTimeout->SetCache(1.0) -  will not work in every configuration
    propMgr->WriteProperty(TMU_PR_TIMEOUT, FloatS(1.0));
}

#endif

////////////////////////////////////////////////////////////////////////////////
// AT1x_DRIVER class
////////////////////////////////////////////////////////////////////////////////
int TMU_DRIVER::hwType = 0;

TMU_DRIVER::TMU_DRIVER() :
        UTL_DRIVER(DRIVER_NAME, "tmu", BUILD_ID, UTL_DRIVER_TYPE_PHYSICAL)
{
    // Register all supported hardware types:
    hwType = RegisterHardwareType(UTL_PHX_HWTYPE_AT1x);
}

void TMU_DRIVER::Initialize(UTL_DRIVER_MODE mode)
{
    // Determine tester type. Must be done only after board inventory in UTLDriverManager::bootTP()
    if (Core::TesterBusIf().getSystemConfiguratorName().empty())
        return;  // no tester type found (when no user_config)

    int const maxChannels(LTXC::Core::TesterBusIf().getUserSystemTranslator().getMaxPhysicalSlotsPerCage() * MAX_RESOURCES_PER_BOARD);

    /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    // Connect
    prState = new PR_STATE(maxChannels);
    RegisterProperty(prConnectPath = new PR_CONNECT_PATH(maxChannels));
    RegisterProperty(new PR_CONNECT_SETUP());

    RegisterProperty(prPathDelay = new PR_PATH_DELAY());

    ////////////////////////////////////////////////////////////////////////////
    //
    RegisterProperty(prMeasureMode = new PR_MEASURE_MODE(maxChannels));

    ////////////////////////////////////////////////////////////////////////////
    //
    RegisterProperty(new PR_READ_STATUS(maxChannels));

    ////////////////////////////////////////////////////////////////////////////
    // Triggers
    RegisterProperty(prTriggerTimeDelay = new PR_TRIGGER_TIME_DELAY(maxChannels));
    RegisterProperty(new PR_TRIGGER_DELAY_SETUP());
    RegisterProperty(prTriggerType = new PR_TRIGGER_TYPE(maxChannels));
    RegisterProperty(prTriggerSyncRef = new PR_TRIGGER_SYNC_REF(maxChannels));
    RegisterProperty(prTriggerSyncLine = new PR_TRIGGER_SYNC_LINE(maxChannels));
    RegisterProperty(new PR_TRIGGER_SETUP());

    ////////////////////////////////////////////////////////////////////////////
    // Measure
    RegisterProperty(prInvalidMeasureValue = new PR_INVALID_MEASURE_VALUE(maxChannels));
    RegisterProperty(prMeasureType = new PR_MEASURE_TYPE(maxChannels));
    RegisterProperty(prStartCmp = new PR_START_COMPARATOR(maxChannels));
    RegisterProperty(prStopCmp = new PR_STOP_COMPARATOR(maxChannels));
    RegisterProperty(prStartEdge = new PR_START_EDGE(maxChannels));
    RegisterProperty(prStopEdge = new PR_STOP_EDGE(maxChannels));
    prDelayDirection = new PR_DELAY_DIRECTION(maxChannels);
    RegisterProperty(prSamples = new PR_SAMPLES(maxChannels));
    prMeasuredSamples = new PR_MEASURED_SAMPLES(maxChannels);

    RegisterProperty(prReadReferenceWaveformCount = new PR_READ_REFERENCE_WAVEFORM_COUNT(maxChannels));
    RegisterProperty(prMeasureWaveformCount = new PR_MEASURE_WAVEFORM_COUNT(maxChannels));
    prMeasureExpectedWaveformCount = new PR_MEASURE_EXPECTED_WAVEFORM_COUNT(maxChannels);
    prMeasureActualWaveformCount = new PR_MEASURE_ACTUAL_WAVEFORM_COUNT(maxChannels);

    RegisterProperty(prReadReferenceWafeform = new PR_READ_REFERENCE_WAVEFORM());
    RegisterProperty(new PR_READ_MEASURE_WAVEFORM());
    RegisterProperty(prReadWaveformMeasureAverage = new PR_READ_WAVEFORM_MEASURE_AVERAGE());
    RegisterProperty(new PR_READ_WAVEFORM_MEASURE_SAMPLES());

    ////////////////////////////////////////////////////////////////////////////
    // Wait
    RegisterProperty(prTimeoutBool = new PR_TIMEOUT_BOOL(maxChannels));

    ////////////////////////////////////////////////////////////////////////////
    // Misc
    RegisterProperty(prTimeout = new PR_TIMEOUT());
    RegisterProperty(prInitialize = new PR_INITIALIZE());

    ////////////////////////////////////////////////////////////////////////////
    //
    RegisterProperty(prVol = new PR_VOL(maxChannels));
    RegisterProperty(prVoh = new PR_VOH(maxChannels));
    RegisterProperty(prVmid = new PR_VMID(maxChannels));

    prRiseVolValue = new PR_RISE_VOL_VALUE(maxChannels);
    prRiseVmidValue = new PR_RISE_VMID_VALUE(maxChannels);
    prRiseVohValue = new PR_RISE_VOH_VALUE(maxChannels);
    prFallVolValue = new PR_FALL_VOL_VALUE(maxChannels);
    prFallVmidValue = new PR_FALL_VMID_VALUE(maxChannels);
    prFallVohValue = new PR_FALL_VOH_VALUE(maxChannels);

    prRiseVolTime = new PR_RISE_VOL_TIME(maxChannels);
    prRiseVmidTime = new PR_RISE_VMID_TIME(maxChannels);
    prRiseVohTime = new PR_RISE_VOH_TIME(maxChannels);
    prFallVolTime = new PR_FALL_VOL_TIME(maxChannels);
    prFallVmidTime = new PR_FALL_VMID_TIME(maxChannels);
    prFallVohTime = new PR_FALL_VOH_TIME(maxChannels);

    ////////////////////////////////////////////////////////////////////////////
    // Filter
    RegisterProperty(new PR_FILTER_SETUP(maxChannels));
    RegisterProperty(prFilterType = new PR_FILTER_TYPE(maxChannels));
    RegisterProperty(prFilterFrequency = new PR_FILTER_FREQUENCY(maxChannels));

    ////////////////////////////////////////////////////////////////////////////
    //
    prMeasureResult = new PR_MEASURE_RESULT(maxChannels);
    prMeasureRate = new PR_MEASURE_RATE(maxChannels);

    prDutWaveformPeriod = new PR_DUT_WAVEFORM_PERIOD(maxChannels);
    prDutWaveformUserResolution = new PR_DUT_WAVEFORM_USER_RESOLUTION(maxChannels);
    prDutWaveformRealResolution = new PR_DUT_WAVEFORM_REAL_RESOLUTION(maxChannels);
    prDutWaveformType = new PR_DUT_WAVEFORM_TYPE(maxChannels);

    RegisterProperty(prSetupWaveformMeasure = new PR_SETUP_WAVEFORM_MEASURE());
    RegisterProperty(new PR_START());

    prCursor1 = new PR_CURSOR(maxChannels);
    prCursor2 = new PR_CURSOR(maxChannels);

    measureEvents.init(maxChannels);

    ////////////////////////////////////////////////////////////////////////////
    // Frequency By Count
    /**/
#if INCLUDE_UNSUPPORTED_PROPETRIES
    InitializeUnsup(mode);
#endif
    ////////////////////////////////////////////////////////////////////////////
    // GDT
    RegisterGDTInstrument(new TMU_GDT_Instrument(*propMgr, hwType));
}

////////////////////////////////////////////////////////////////////////////////
void TMU_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload)
{
    OkayToUnload = true;
    // BoardIDs is defined in the driver base class.
    UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, UTL_PHX_BOARD_NAME_AT1x);
}

////////////////////////////////////////////////////////////////////////////////
// Disconnects, resets hardware for all AT1x pins, initializes all caches in the current adapter board.
void TMU_DRIVER::init()
{
    Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());

    const Core::Resource allResources(UTL_PHX_HWTYPE_AT1x);

    for (Core::SegmentRsrcIter segIter(allResources); !segIter.atEnd(); ++segIter)
    {
        reg.setResource(*segIter);
        reg.write(SW_DUT_CONNECT, SW_DUT_CONNECT_TMU_WFMS_WE);

        reg.setResource(segIter.getFirstResourceItem());
        reg.write(WF_CSR, WF_CSR_ABORT);
        Core::HwStatus::TagPtr tag(reg.getTag(0));
        tag->append(Core::HwStatus::Event(reg.getStatusItem("SW_BUSY"), Core::HwStatus::IsClear), 500000);
        hwc.usDelay() |= tag.get();
    }

    RelayControl::getInstance()->InitializeAllCache(RelayControl::getInstance()->GetInitValue());

    utl_HWAttr hwAttr;
    hwAttr.Add(hwType);
    hwAttr.DisableInvalidPins();

    utl_IPinML pins = UTL_GetInternalPinML(TestProg.GetActiveAdapterboard().GetPinList());
    pins.SetFilter(hwAttr);

    int value = 0;
    if (prConnectSetup) prConnectSetup->Write(pins, UTL_TMU_CONNECT_STRUCT(UTL_TMU_DISCONNECT_TASK, TMUConnectPathS(TMU_DISCONNECTED)));
    if (prInitialize) prInitialize->Write(pins, value);
}

////////////////////////////////////////////////////////////////////////////////
void TMU_DRIVER::ProcessEvent(UTL_DRIVER_EVENT event)
{
    switch (event)
    {
        case UTL_DRIVER_EVENT_PROGRAM_PINMAP:
            init();
            break;

        case UTL_DRIVER_EVENT_PROGRAM_POST_LOAD:
            break;

        case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD:
            break;

        case UTL_DRIVER_EVENT_PROGRAM_START:  // = SOT
            break;

        case UTL_DRIVER_EVENT_END_OF_TEST:  // = EOT
            /* */// initialize property cache to match the hardware
            break;

        case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD:  // handled by phx_system
            break;

        case UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD:  // N/A
            break;

        case UTL_DRIVER_EVENT_POWER_CYCLED:  // N/A
            break;
        default:
            break;
    }
}

}
