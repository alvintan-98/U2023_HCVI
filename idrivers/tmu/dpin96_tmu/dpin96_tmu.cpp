///////////////////////////////////////////////////////
// TMU driver for DPIN96 on Diamond
///////////////////////////////////////////////////////

#include <sstream>
#include <string.h>
#include <chrono>
#include <thread>

#include <target_name.h>
#include <UTLDMDHelpers.h>
#include <support_lib/include/d96/DMD_SyncRefCache.h>
#include <dev/UTLLevelsDriverSupport.h>

#include <core/testerbus/manager/TesterBusIf.h>
#include <core/testerbus/manager/ThreadInfo.h>
#include <XDB/Phoenix/derived/registers/DPIN96.h>

#include "dpin96_tmu.h"

using namespace LTXC;
using namespace Core;
using namespace UTL;
using namespace std;
using namespace LTXC::Cosmos;
using namespace LTXC::PHX_DPIN96::DMD::DPIN96_IC;

namespace DPIN96_TMU_DRIVER
{

///////////////////////////////////////////////////////////////////////////////
//
UTL_DELAY_MANAGER* DelayManager = UTL_DELAY_MANAGER::GetDelayManager();
UTL_DRIVER *driverInstance = NULL;
UTL_PROPERTY_MANAGER *propMgr = NULL;

///////////////////////////////////////////////////////////////////////////////
//
const double TMS_FC_RANGE_MIN = 40.0e-9;
const double TMS_FC_RANGE_MAX = 42.0;
const double TMS_FC_RANGE_RESOLUTION = 10.0e-9;
const double TMS_CLOCK_PERIOD = 2.5e-9;

#define MIN_EXPECTED_FREQ	0.0238
#define MAX_EXPECTED_FREQ	25e+6

///////////////////////////////////////////////////////////////////////////////
//
#define DFLT_PULSE_COUNT    10
#define MIN_GATE_TIME       40e-9
#define MAX_GATE_TIME       42

double calculateGateTime(double pulseCnt, double expectedFreq)
{
    double gateTime;

    if (pulseCnt) gateTime = pulseCnt / expectedFreq;
    else gateTime = DFLT_PULSE_COUNT / expectedFreq;

    if (gateTime < MIN_GATE_TIME) gateTime = ceil( MIN_GATE_TIME * expectedFreq);
    else if (gateTime > MAX_GATE_TIME) gateTime = ceil( MAX_GATE_TIME * expectedFreq);

    return gateTime;
}

///////////////////////////////////////////////////////////////////////////////
//
void measureFrequencyByCount(const utl_PinSRec& srec)
{
    Register& reg(TesterBusIf().getThreadInfo().getHWContext().getRegister());
    reg.setRegisterBus(srec.GetTesterBusResourceItem().getRegisterBus());

    uint32_t instance = srec.GetInstance();
    uint32_t gateTime = static_cast<uint32_t>(ceil((long double) READ_GATE_TIME::ptr->GetCache(instance) / UTLTestProgSupport::GetActivePeriodRatio() / TMS_FC_RANGE_RESOLUTION));

    reg.write(IC_TMU_SEL_A, (reg.read(IC_TMU_SEL_A) & 0x80000000) | START_CHANNEL::ptr->GetCache(instance));
    reg.write(IC_TMU_FC_RANGE, gateTime);
    reg.write(IC_TMU_FC_START, 0xb);

    std::chrono::microseconds timeout(TIMEOUT::ptr->GetCache() ? (uint64_t) (TIMEOUT::ptr->GetCache() * 1e6) : (uint64_t) 86400e6);
    auto start = std::chrono::high_resolution_clock::now();
    auto end = start + timeout;

    do
    {
        std::this_thread::yield();
    } while ((reg.read(IC_TMU_FC_STATUS) & (IC_TMU_FC_STATUS_IC_TMU_FC_STATUS_BUSY | IC_TMU_FC_STATUS_IC_TMU_FC_STATUS_MEASURE)) and std::chrono::high_resolution_clock::now() < end);

    uint32_t tmsStatus = reg.read(IC_TMU_FC_STATUS);

    if (tmsStatus & (IC_TMU_FC_STATUS_IC_TMU_FC_STATUS_BUSY | IC_TMU_FC_STATUS_IC_TMU_FC_STATUS_MEASURE))
    {
        WAIT::ptr->SetCache(instance, true);
    }
    else if (!(tmsStatus & IC_TMU_FC_STATUS_IC_TMU_FC_STATUS_OVERFLOW))
    {
        uint32_t numPulses = reg.read(IC_TMU_FC_VALUE);
        double result = (double) numPulses / READ_GATE_TIME::ptr->GetCache(instance);
        MEASURE_RESULT::ptr->SetCache(instance, result);
        DIGITAL_FREQ_COUNT::ptr->SetCache(instance, numPulses);
    }
}

///////////////////////////////////////////////////////////////////////////////
//
void measureInterval(const utl_PinSRec& srec)
{
    Register& reg(TesterBusIf().getThreadInfo().getHWContext().getRegister());
    reg.setRegisterBus(srec.GetTesterBusResourceItem().getRegisterBus());

    uint32_t instance = srec.GetInstance();

    TMU_EDGE_TYPE startEdge = (TMU_EDGE_TYPE) START_EDGE::ptr->GetCache(instance);
    TMU_EDGE_TYPE stopEdge = (TMU_EDGE_TYPE) STOP_EDGE::ptr->GetCache(instance);

    if (startEdge == TMU_RISING_EDGE) reg.write(IC_TMU_SEL_A, 0x00000000 | START_CHANNEL::ptr->GetCache(instance));
    else reg.write(IC_TMU_SEL_A, 0x80000000 | START_CHANNEL::ptr->GetCache(instance));

    if (stopEdge == TMU_RISING_EDGE) reg.write(IC_TMU_SEL_B, 0x00000000 | STOP_CHANNEL::ptr->GetCache(instance));
    else reg.write(IC_TMU_SEL_B, 0x80000000 | STOP_CHANNEL::ptr->GetCache(instance));

    reg.write(IC_TMU_INTC_START, 0xb);

    std::chrono::microseconds timeout(TIMEOUT::ptr->GetCache() ? (uint64_t) (TIMEOUT::ptr->GetCache() * 1e6) : (uint64_t) 86400e6);
    auto start = std::chrono::high_resolution_clock::now();
    auto end = start + timeout;

    do
    {
        std::this_thread::yield();
    } while ((reg.read(IC_TMU_INTC_STATUS) & (IC_TMU_INTC_STATUS_IC_TMU_INTC_STATUS_BUSY | IC_TMU_INTC_STATUS_IC_TMU_INTC_STATUS_MEASURE)) and std::chrono::high_resolution_clock::now() < end);

    uint32_t tmsStatus = reg.read(IC_TMU_INTC_STATUS);

    if (tmsStatus & (IC_TMU_INTC_STATUS_IC_TMU_INTC_STATUS_BUSY | IC_TMU_INTC_STATUS_IC_TMU_INTC_STATUS_MEASURE))
    {
        WAIT::ptr->SetCache(instance, true);
    }
    else if (!(tmsStatus & IC_TMU_INTC_STATUS_IC_TMU_INTC_STATUS_OVERFLOW))
    {
        double result = reg.read(IC_TMU_INTC_VALUE) * TMS_CLOCK_PERIOD * UTLTestProgSupport::GetActivePeriodRatio();
        MEASURE_RESULT::ptr->SetCache(instance, result);
    }
}

///////////////////////////////////////////////////////////////////////////////
//
START_CHANNEL* START_CHANNEL::ptr;

START_CHANNEL::START_CHANNEL(int maxChannels) :
        UTL_PROPERTY_UNSIGNED_PM1D((TMU_PR) 0, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxChannels, 0)
{
    ptr = this;
}

///////////////////////////////////////////////////////////////////////////////
//
STOP_CHANNEL* STOP_CHANNEL::ptr;

STOP_CHANNEL::STOP_CHANNEL(int maxChannels) :
        UTL_PROPERTY_UNSIGNED_PM1D((TMU_PR) 0, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxChannels, 0)
{
    ptr = this;
}

///////////////////////////////////////////////////////////////////////////////
//
WAIT* WAIT::ptr;

WAIT::WAIT(int maxChannels) :
        UTL_PROPERTY_BOOL_PM1D(TMU_PR_TIMEOUT_BOOL, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY), maxChannels, false)
{
    ptr = this;
}
void WAIT::Read(const utl_IPinML& pins, BoolM1D& value)
{
    return Get(pins, value);
}

///////////////////////////////////////////////////////////////////////////////
//
CONNECT_PATH* CONNECT_PATH::ptr;

CONNECT_PATH::CONNECT_PATH(int maxChannels) :
        UTL_PROPERTY_ENUM_PM1D<TMU_CONNECT_PATH>(TMU_PR_CONNECT_PATH, (UTL_PROPERTY_DESCRIPTION) UTL_PROPERTY_CACHE_ONLY, maxChannels, TMU_DISCONNECTED)
{
    ptr = this;
}

////////////////////////////////////////////////////////////////////////////////
//
CONNECT_SETUP* CONNECT_SETUP::ptr;

CONNECT_SETUP::CONNECT_SETUP(int maxChannels) :
        UTL_PROPERTY_STRUCT_PINML(TMU_PR_CONNECT_SETUP, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY))
{
    ptr = this;
}

bool CONNECT_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    const UTL_TMU_CONNECT_STRUCT& st = static_cast<const UTL_TMU_CONNECT_STRUCT&>(value);

    switch (st.Task)
    {
        case UTL_TMU_DISCONNECT_TASK:
            break;

        case UTL_TMU_CONNECT_TASK:

            switch (st.Path)
            {
                case TMU_DIGITAL_TO_DUT:
                case TMU_DISCONNECTED:
                    break;

                default:
                {
                    std::ostringstream s;
                    s << INSTRUMENT_NAME << ": TMU_CONNECT_PATH = " << strstr(st.Path.GetText(), "::") + 2 << " is not supported in TMU.Connect().";
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
                    return false;
                }
            }

            break;

        default:
        {
            stringstream s;
            s << INSTRUMENT_NAME << ": Unsupported API (TMU_PR_CONNECT_SETUP = " << IntS(st.Task) << ").";
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
            return false;
        }
    }

    return true;
}

void CONNECT_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    const UTL_TMU_CONNECT_STRUCT& st = static_cast<const UTL_TMU_CONNECT_STRUCT&>(value);

    switch (st.Task)
    {
        case UTL_TMU_DISCONNECT_TASK:
            CONNECT_PATH::ptr->SetCache(pins, TMUConnectPathM1D(pins.GetNumPins(), (TMU_CONNECT_PATH) TMU_DISCONNECTED));
            break;

        case UTL_TMU_CONNECT_TASK:
            CONNECT_PATH::ptr->SetCache(pins, TMUConnectPathM1D(pins.GetNumPins(), (TMU_CONNECT_PATH) st.Path));

            break;
    }
}

////////////////////////////////////////////////////////////////////////////////
//
TRIGGER_TYPE* TRIGGER_TYPE::ptr;

TRIGGER_TYPE::TRIGGER_TYPE(int maxChannels) :
        UTL_PROPERTY_ENUM_PM1D<TMU_TRIGGER_TYPE>(TMU_PR_TRIGGER_TYPE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxChannels, TMU_TRIGGER_IMMEDIATE)
{
    ptr = this;
}

////////////////////////////////////////////////////////////////////////////////
//
MEASURE_RESULT* MEASURE_RESULT::ptr;

MEASURE_RESULT::MEASURE_RESULT(int maxChannels) :
        UTL_PROPERTY_FLOAT_PM1D((TMU_PR) 0, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxChannels, 0)
{
    ptr = this;
}

////////////////////////////////////////////////////////////////////////////////
//
INVALID_MEASURE_VALUE* INVALID_MEASURE_VALUE::ptr;

INVALID_MEASURE_VALUE::INVALID_MEASURE_VALUE(int maxChannels) :
        UTL_PROPERTY_FLOAT_PM1D(TMU_PR_INVALID_MEASURE_VALUE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY + UTL_PROPERTY_WITHOUT_VALIDATE), maxChannels, UTL_FAIL_VALUE)
{
    ptr = this;
}

////////////////////////////////////////////////////////////////////////////////
//
MEASURE_TYPE* MEASURE_TYPE::ptr;

MEASURE_TYPE::MEASURE_TYPE(int maxChannels) :
        UTL_PROPERTY_ENUM_PM1D<TMU_MEASURE_TYPE>(TMU_PR_MEASURE_TYPE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxChannels, TMU_MEASURE_DELAY)
{
    ptr = this;
}

////////////////////////////////////////////////////////////////////////////////
//
START_EDGE* START_EDGE::ptr;

START_EDGE::START_EDGE(int maxChannels) :
        UTL_PROPERTY_ENUM_PM1D<TMU_EDGE_TYPE>(TMU_PR_START_EDGE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxChannels, TMU_RISING_EDGE)
{
    AddConstraint(TMU_RISING_EDGE);
    AddConstraint(TMU_FALLING_EDGE);
    ptr = this;
}

////////////////////////////////////////////////////////////////////////////////
//
STOP_EDGE* STOP_EDGE::ptr;

STOP_EDGE::STOP_EDGE(int maxChannels) :
        UTL_PROPERTY_ENUM_PM1D<TMU_EDGE_TYPE>(TMU_PR_STOP_EDGE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxChannels, TMU_RISING_EDGE)
{
    AddConstraint(TMU_RISING_EDGE);
    AddConstraint(TMU_FALLING_EDGE);
    ptr = this;
}

////////////////////////////////////////////////////////////////////////////////
//
MEASURE_TRIGGER_MODE* MEASURE_TRIGGER_MODE::ptr;

MEASURE_TRIGGER_MODE::MEASURE_TRIGGER_MODE(int maxChannels) :
        UTL_PROPERTY_ENUM_PM1D<TMU_TRIGGER_MODE>(TMU_PR_MEASURE_TRIGGER_MODE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxChannels, TMU_TRIGGER_NOW)
{
    AddConstraint(TMU_TRIGGER_NOW);
    ptr = this;
}

////////////////////////////////////////////////////////////////////////////////
//
DIGITAL_FREQ_COUNT* DIGITAL_FREQ_COUNT::ptr;

DIGITAL_FREQ_COUNT::DIGITAL_FREQ_COUNT(int maxChannels) :
        UTL_PROPERTY_UNSIGNED_PM1D(TMU_PR_DIGITAL_FREQ_COUNT, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY), maxChannels, 1000)
{
    ptr = this;
}

void DIGITAL_FREQ_COUNT::GetConstraints(unsigned int & min, unsigned int & max) const
{
    min = 0;
    max = 420000000;
}

void DIGITAL_FREQ_COUNT::Read(const utl_IPinML& pins, UnsignedM1D& invalue)
{
    Get(pins, invalue);
}

////////////////////////////////////////////////////////////////////////////////
//
READ_GATE_TIME* READ_GATE_TIME::ptr;

READ_GATE_TIME::READ_GATE_TIME(int maxChannels) :
        UTL_PROPERTY_FLOAT_PM1D(TMU_READ_GATE_TIME, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY), maxChannels, MIN_GATE_TIME)
{
    ptr = this;
}

void READ_GATE_TIME::Read(const utl_IPinML& pins, FloatM1D& invalue)
{
    Get(pins, invalue);
}

////////////////////////////////////////////////////////////////////////////////
//
READ_RESOLUTION* READ_RESOLUTION::ptr;

READ_RESOLUTION::READ_RESOLUTION(int maxChannels) :
        UTL_PROPERTY_FLOAT_PM1D(TMU_PR_READ_RESOLUTION, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY), maxChannels, 0.024)
{
    ptr = this;
}

void READ_RESOLUTION::GetConstraints(double& min, double& max) const
{
    min = 0.024;
    max = 1.0e+8;
}

void READ_RESOLUTION::Read(const utl_IPinML& pins, FloatM1D& invalue)
{
    Get(pins, invalue);
}

////////////////////////////////////////////////////////////////////////////////
//
TIMEOUT* TIMEOUT::ptr;

TIMEOUT::TIMEOUT(int maxChannels) :
        UTL_PROPERTY_FLOAT_S(TMU_PR_TIMEOUT, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITH_CONCURRENT_CACHE), 1)
{
    ptr = this;
}

void TIMEOUT::GetConstraints(double& min, double& max) const
{
    min = 0;
    max = 600;
}

////////////////////////////////////////////////////////////////////////////////
//
TRIGGER_SETUP* TRIGGER_SETUP::ptr;

TRIGGER_SETUP::TRIGGER_SETUP(int maxChannels) :
        UTL_PROPERTY_STRUCT_PINML(TMU_PR_TRIGGER_SETUP, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY))
{
    ptr = this;
}

bool TRIGGER_SETUP::TRIGGER_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{

    const UTL_TMU_TRIGGER_STRUCT& st = (const UTL_TMU_TRIGGER_STRUCT&) value;

    switch (st.Task)
    {
        case UTL_TMU_TRIGGER_TASK:
            if (st.Type != TMU_TRIGGER_IMMEDIATE)
            {
                stringstream s;
                s << INSTRUMENT_NAME << ": " << st.Type.GetText() << " is not supported in TMU.SetTrigger().";
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
                return false;
            }
            break;

        case UTL_TMU_TRIGGER_ON_SYNC_TASK:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, INSTRUMENT_NAME ": TMU_TRIGGER_ON_SYNCREF is not supported in TMU.SetTrigger().");
            return false;
        default:
        {
            stringstream s;
            s << INSTRUMENT_NAME << ": Unsupported API (UTL_TMU_TRIG_TASK = " << IntS(st.Task) << ").";
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
            return false;
        }
    }
    return true;
}

void TRIGGER_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    /* intentionally left empty */
}

////////////////////////////////////////////////////////////////////////////////
//
MEASURE_SETUP* MEASURE_SETUP::ptr;

MEASURE_SETUP::MEASURE_SETUP(int maxChannels) :
        UTL_PROPERTY_STRUCT_PINML(TMU_PR_MEASURE_SETUP, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY))
{
}

bool MEASURE_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    const UTL_TMU_MEASURE_STRUCT& st = (const UTL_TMU_MEASURE_STRUCT&) value;

    if (st.Samples != UTL_VOID)
    {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, INSTRUMENT_NAME ": measurements with samples are not supported.");
        return false;
    }

    switch (st.Task)
    {
        case UTL_TMU_ATOMIC_MEASURE_FREQUENCY_TASK:
        case UTL_TMU_MEASURE_FREQUENCY_TASK:
        case UTL_TMU_ATOMIC_MEASURE_PERIOD_TASK:
        case UTL_TMU_MEASURE_PERIOD_TASK:
        {
            utl_IPinMLIter piter;
            utl_IRFloatM1DIter expFrequencyIter(st.ExpectedFreq, piter);
            for (piter = pins.Begin(); !piter.End(); piter++)
            {
                if ((*expFrequencyIter) < MIN_EXPECTED_FREQ || (*expFrequencyIter) > MAX_EXPECTED_FREQ)
                {
                    stringstream s;
                    s << INSTRUMENT_NAME << ": For pin \"" << piter->GetPinName() << "\", SITE_" << piter->GetSite();
                    s << "  parameter ExpectedFrequency = " << *expFrequencyIter << " is out of range min = " << MIN_EXPECTED_FREQ << ", max = " << MAX_EXPECTED_FREQ << endl;
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
                    return false;
                }
            }
            if (st.StartEdge != UTL_VOID && !propMgr->ValidateProperty(TMU_PR_START_EDGE, pins, EnumM1D<TMU_EDGE_TYPE>(pins.GetNumPins(), EnumM<TMU_EDGE_TYPE>(st.StartEdge)))) return false;
        }
            break;

        case UTL_TMU_ATOMIC_MEASURE_DELAY_TASK:
        case UTL_TMU_MEASURE_DELAY_TASK:
            if (!propMgr->ValidateProperty(TMU_PR_START_EDGE, pins, EnumM1D<TMU_EDGE_TYPE>(pins.GetNumPins(), EnumM<TMU_EDGE_TYPE>(st.StartEdge)))) return false;
            if (!propMgr->ValidateProperty(TMU_PR_STOP_EDGE, pins, EnumM1D<TMU_EDGE_TYPE>(pins.GetNumPins(), EnumM<TMU_EDGE_TYPE>(st.StopEdge)))) return false;

            {
                utl_IPinML pinRef = UTL_GetInternalPinML(st.RefPins);

                utl_HWAttr hwAttr;
                hwAttr.Add(TMU_DRIVER::hwTypeDD1096_32);
                hwAttr.Add(TMU_DRIVER::hwTypeDD1096_64);
                hwAttr.DisableInvalidPins();
                pinRef.SetFilter(hwAttr);

                if (pins.GetNumPins() != pinRef.GetNumPins())
                {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, INSTRUMENT_NAME ": Number of pins and reference pins should be the same.");
                    return false;
                }

                utl_IPinMLIter piter;
                utl_IPinMLIter pRefIter;

                for (piter = pins.Begin(), pRefIter = pinRef.Begin(); !(piter.End() || pRefIter.End()); ++piter, ++pRefIter)
                {
                    int instance = piter->GetInstance();
                    if (piter->GetBoardSlot() != pRefIter->GetBoardSlot())
                    {
                        stringstream s;
                        s << INSTRUMENT_NAME << ": For each delay measurement the pin and its reference pin must be on the same slot. ";
                        s << "On SITE_" << piter->GetSite() << " pin \"" << piter->GetPinName() << "\" is on slot " << piter->GetBoardSlot();
                        s << " but its reference pin \"" << pRefIter->GetPinName() << "\" is on slot " << pRefIter->GetBoardSlot() << ".";
                        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
                        return false;
                    }
                }
            }
            break;

        case UTL_TMU_ATOMIC_MEASURE_PULSEWIDTH_TASK:
        case UTL_TMU_MEASURE_PULSEWIDTH_TASK:
            if (!propMgr->ValidateProperty(TMU_PR_START_EDGE, pins, EnumM1D<TMU_EDGE_TYPE>(pins.GetNumPins(), EnumM<TMU_EDGE_TYPE>(st.StartEdge)))) return false;
            break;

        case UTL_TMU_ATOMIC_MEASURE_RISETIME_TASK:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, INSTRUMENT_NAME ": TMU.SetFiseTimeMeasure() is not supported.");
            return false;

        case UTL_TMU_ATOMIC_MEASURE_FALLTIME_TASK:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, INSTRUMENT_NAME ": TMU.SetFallTimeMeasure() is not supported.");
            return false;

        case UTL_TMU_ATOMIC_MEASURE_DUTYCYCLE_TASK:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, INSTRUMENT_NAME ": TMU.SetDutyCycleMeasure() is not supported.");
            return false;

        case UTL_TMU_MEASURE_DUTYCYCLE_TASK:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, INSTRUMENT_NAME ": TMU.MeasureDutyCycle() is not supported.");
            return false;

        case UTL_TMU_MEASURE_RISETIME_TASK:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, INSTRUMENT_NAME ": TMU.MeasureRiseTime() is not supported.");
            return false;

        case UTL_TMU_MEASURE_FALLTIME_TASK:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, INSTRUMENT_NAME ": TMU.MeasureFallTime() is not supported.");
            return false;

        default:
        {
            stringstream s;
            s << INSTRUMENT_NAME << ": Unsupported API (UTL_TMU_MEASURE_TASK = " << IntS(st.Task) << ").";
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
            return false;
        }
    }
    return true;
}

void MEASURE_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    const UTL_TMU_MEASURE_STRUCT& st = (const UTL_TMU_MEASURE_STRUCT&) value;
    utl_IPinMLIter piter;

    TMUEdgeTypeS otherEdge;

    switch (st.Task)
    {
        case UTL_TMU_ATOMIC_MEASURE_FREQUENCY_TASK:
        case UTL_TMU_MEASURE_FREQUENCY_TASK:
            {
                utl_IRFloatM1DIter ExpectedFreqIter(st.ExpectedFreq, piter);

                for (piter = pins.Begin(); !piter.End(); ++piter)
                {
                    int instance = piter->GetInstance();
                    double gateTime = calculateGateTime(8, (*ExpectedFreqIter));  // 10% tolerance does not enough for 1 measurement

                    START_CHANNEL::ptr->SetCache(instance, piter->GetBoardChannel());
                    STOP_CHANNEL::ptr->SetCache(instance, piter->GetBoardChannel());
                    START_EDGE::ptr->SetCache(instance, st.StartEdge);
                    STOP_EDGE::ptr->SetCache(instance, st.StartEdge);
                    READ_GATE_TIME::ptr->SetCache(instance, gateTime);
                    MEASURE_TYPE::ptr->SetCache(instance, TMU_MEASURE_FREQUENCY);
                }
            }

            break;

        case UTL_TMU_ATOMIC_MEASURE_PERIOD_TASK:
        case UTL_TMU_MEASURE_PERIOD_TASK:

            for (piter = pins.Begin(); !piter.End(); piter++)
            {
                int instance = piter->GetInstance();
                START_CHANNEL::ptr->SetCache(instance, piter->GetBoardChannel());
                STOP_CHANNEL::ptr->SetCache(instance, piter->GetBoardChannel());
                START_EDGE::ptr->SetCache(instance, st.StartEdge);
                STOP_EDGE::ptr->SetCache(instance, st.StartEdge);
                MEASURE_TYPE::ptr->SetCache(instance, TMU_MEASURE_PERIOD);

            }

            break;

        case UTL_TMU_MEASURE_DELAY_TASK:
        case UTL_TMU_ATOMIC_MEASURE_DELAY_TASK:
        {
            utl_IPinML pinRef = UTL_GetInternalPinML(st.RefPins);

            utl_HWAttr hwAttr;
            hwAttr.Add(TMU_DRIVER::hwTypeDD1096_32);
            hwAttr.Add(TMU_DRIVER::hwTypeDD1096_64);
            hwAttr.DisableInvalidPins();
            pinRef.SetFilter(hwAttr);

            utl_IPinMLIter pRefIter;

            for (piter = pins.Begin(), pRefIter = pinRef.Begin(); !(piter.End() || pRefIter.End()); ++piter, ++pRefIter)
            {
                int instance = piter->GetInstance();
                START_CHANNEL::ptr->SetCache(instance, pRefIter->GetBoardChannel());
                STOP_CHANNEL::ptr->SetCache(instance, piter->GetBoardChannel());
                START_EDGE::ptr->SetCache(instance, st.StartEdge);
                STOP_EDGE::ptr->SetCache(instance, st.StopEdge);
                MEASURE_TYPE::ptr->SetCache(instance, TMU_MEASURE_DELAY);
            }
        }
            break;

        case UTL_TMU_ATOMIC_MEASURE_PULSEWIDTH_TASK:
        case UTL_TMU_MEASURE_PULSEWIDTH_TASK:

            otherEdge = (st.StartEdge == TMU_RISING_EDGE) ? TMU_FALLING_EDGE : TMU_RISING_EDGE;

            for (piter = pins.Begin(); !piter.End(); piter++)
            {
                int instance = piter->GetInstance();
                START_CHANNEL::ptr->SetCache(instance, piter->GetBoardChannel());
                STOP_CHANNEL::ptr->SetCache(instance, piter->GetBoardChannel());
                START_EDGE::ptr->SetCache(instance, st.StartEdge);
                STOP_EDGE::ptr->SetCache(instance, otherEdge);
                MEASURE_TYPE::ptr->SetCache(instance, TMU_MEASURE_PULSE_WIDTH);

            }

            break;
    }
}

////////////////////////////////////////////////////////////////////////////////
//
START* START::ptr;

START::START(int maxChannels) :
        UTL_PROPERTY_INT_PINML(TMU_PR_START, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_THREAD_SAFE))
{
    ptr = this;
}

bool START::Validate(const utl_IPinML& pins, const int& value) const
{
    if (DMD_SyncRefCache::Instance().HasPinBasedConnection())
    {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, INSTRUMENT_NAME ": TMU measurements cannot be performed when a pin based trigger is connected.");
        return false;
    }
    return true;
}

void START::Write(const utl_IPinML& pins, const int& value)
{
    for (utl_IPinMLIter piter = pins.Begin(); !piter.End(); ++piter)
    {
        int instance = piter->GetInstance();
        WAIT::ptr->SetCache(instance, false);
        MEASURE_RESULT::ptr->SetCache(instance, INVALID_MEASURE_VALUE::ptr->GetCache(instance));
        TMU_MEASURE_TYPE measType = (TMU_MEASURE_TYPE) MEASURE_TYPE::ptr->GetCache(instance);

        switch (MEASURE_TYPE::ptr->GetCache(piter->GetInstance()))
        {
            case TMU_MEASURE_FREQUENCY_COUNTER:
            case TMU_MEASURE_FREQUENCY:
                DIGITAL_FREQ_COUNT::ptr->SetCache(instance, 0);
                measureFrequencyByCount(*piter);
                break;

            case TMU_MEASURE_DELAY:
            case TMU_MEASURE_PULSE_WIDTH:
            case TMU_MEASURE_PERIOD:
                measureInterval(*piter);
                break;

            default:
                break;
        }
    }
}

////////////////////////////////////////////////////////////////////////////////
//
READ_MEASURE_AVERAGE* READ_MEASURE_AVERAGE::ptr;

READ_MEASURE_AVERAGE::READ_MEASURE_AVERAGE(int maxChannels) :
        UTL_PROPERTY_FLOAT_PM1D(TMU_PR_READ_AVERAGE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY + UTL_PROPERTY_WITHOUT_VALIDATE), maxChannels, 0.0)
{
    ptr = this;
}

void READ_MEASURE_AVERAGE::Read(const utl_IPinML& pins, FloatM1D& invalue)
{
    MEASURE_RESULT::ptr->Get(pins, invalue);
}

///////////////////////////////////////////////////////////////////////////////////////////////////////
// TMU.GetStatus()
READ_STATUS* READ_STATUS::ptr;

READ_STATUS::READ_STATUS(int maxChannels) :
        UTL_PROPERTY_ENUM_PM1D<TMU_STATUS>(TMU_PR_READ_STATUS, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxChannels, TMU_STATUS_IDLE)
{
    ptr = this;
}

void READ_STATUS::Read(const utl_IPinML& pins, TMUStatusM1D& invalue)
{
    Register& reg(TesterBusIf().getThreadInfo().getHWContext().getRegister());
    reg.setRegisterBus(pins.Begin()->GetTesterBusResourceItem().getRegisterBus());

    utl_IPinMLIter piter;
    utl_IRWEnumM1DIter viter(invalue, piter);

    for (piter = pins.Begin(); !piter.End(); ++piter)
    {
        int instance = piter->GetInstance();

        if (MEASURE_TYPE::ptr->GetCache(instance) == TMU_MEASURE_FREQUENCY)
        {
            uint32_t tmsStatus = reg.read(IC_TMU_FC_STATUS);
            /***/if (tmsStatus & IC_TMU_FC_STATUS_IC_TMU_FC_STATUS_MEASURE) (*viter) = TMU_STATUS_MEASURING;
            else if (tmsStatus & IC_TMU_FC_STATUS_IC_TMU_FC_STATUS_BUSY) (*viter) = TMU_STATUS_BUSY;
            else if (tmsStatus & IC_TMU_FC_STATUS_IC_TMU_FC_STATUS_OVERFLOW) (*viter) = TMU_STATUS_OVERFLOW;
            else (*viter) = TMU_STATUS_IDLE;
        }
        else
        {
            uint32_t tmsStatus = reg.read(IC_TMU_INTC_STATUS);
            /***/if (tmsStatus & IC_TMU_INTC_STATUS_IC_TMU_INTC_STATUS_MEASURE) (*viter) = TMU_STATUS_MEASURING;
            else if (tmsStatus & IC_TMU_INTC_STATUS_IC_TMU_INTC_STATUS_BUSY) (*viter) = TMU_STATUS_BUSY;
            else if (tmsStatus & IC_TMU_INTC_STATUS_IC_TMU_INTC_STATUS_OVERFLOW) (*viter) = TMU_STATUS_OVERFLOW;
            else (*viter) = TMU_STATUS_IDLE;
        }
    }
}

///////////////////////////////////////////////////////////////////////////////////////////////////////
//
MEASURE_COUNT_SETUP* MEASURE_COUNT_SETUP::ptr;

MEASURE_COUNT_SETUP::MEASURE_COUNT_SETUP(int maxChannels) :
        UTL_PROPERTY_STRUCT_PINML(TMU_PR_MEASURE_COUNT_SETUP, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_THREAD_SAFE))

{
    ptr = this;
}

bool MEASURE_COUNT_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    const UTL_TMU_MEASURE_COUNT_STRUCT& st = (const UTL_TMU_MEASURE_COUNT_STRUCT&) value;

    switch (st.Task)
    {
        case UTL_TMU_ASYNC_MEASURE_FREQUENCY_BY_COUNT_TASK:
            if (!propMgr->ValidateProperty(TMU_PR_DIGITAL_FREQ_COUNT, pins, st.PulseCount)) return false;
            if (!propMgr->ValidateProperty(TMU_PR_READ_RESOLUTION, pins, st.Expected)) return false;
            break;

        default:
        {
            stringstream s;
            s << INSTRUMENT_NAME << ": Unsupported API (UTL_TMU_MEASURE_FREQUENCY_BY_COUNT_TASK = " << IntS(st.Task) << ").";
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
            return false;
        }

    }
    return true;
}

///////////////////////////////////////////////////////////////////////////////
//
void MEASURE_COUNT_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    const UTL_TMU_MEASURE_COUNT_STRUCT& st = (const UTL_TMU_MEASURE_COUNT_STRUCT&) value;

    utl_IPinMLIter piter;
    utl_IRFloatM1DIter expectedFrequencyIter(st.Expected, piter);
    utl_IRUnsignedM1DIter pulseIter(st.PulseCount, piter);

    switch (st.Task)
    {
        case UTL_TMU_ASYNC_MEASURE_FREQUENCY_BY_COUNT_TASK:

            for (piter = pins.Begin(); !piter.End(); ++piter)
            {

                int instance = piter->GetInstance();
                unsigned int pulseCount = (*pulseIter);
                double gateTime = calculateGateTime(pulseCount, (*expectedFrequencyIter));

                DIGITAL_FREQ_COUNT::ptr->SetCache(instance, pulseCount);
                READ_GATE_TIME::ptr->SetCache(instance, gateTime);
                READ_RESOLUTION::ptr->SetCache(instance, 1 / gateTime);

                START_CHANNEL::ptr->SetCache(instance, piter->GetBoardChannel());
                STOP_CHANNEL::ptr->SetCache(instance, piter->GetBoardChannel());

                MEASURE_TYPE::ptr->SetCache(instance, TMU_MEASURE_FREQUENCY_COUNTER);
            }

            if (START::ptr->Validate(pins, 0)) START::ptr->Write(pins, 0);
            break;

        default:
            break;

    }
}

///////////////////////////////////////////////////////////////////////////////
//
INITIALIZE* INITIALIZE::ptr;

INITIALIZE::INITIALIZE(int maxChannels) :
        UTL_PROPERTY_INT_PINML(TMU_PR_INITIALIZE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE))
{
    ptr = this;
}

void INITIALIZE::Write(const utl_IPinML& pins, const int& value)
{
    for (utl_IPinMLIter piter = pins.Begin(); !piter.End(); ++piter)
    {
        int instance = piter->GetInstance();
        MEASURE_TRIGGER_MODE::ptr->InitializeCache(instance);
        MEASURE_RESULT::ptr->InitializeCache(instance);
        INVALID_MEASURE_VALUE::ptr->InitializeCache(instance);

        START_EDGE::ptr->InitializeCache(instance);
        STOP_EDGE::ptr->InitializeCache(instance);
        START_CHANNEL::ptr->InitializeCache(instance);
        STOP_CHANNEL::ptr->InitializeCache(instance);
        MEASURE_TYPE::ptr->InitializeCache(instance);
    }

    TIMEOUT::ptr->SetCache(1.0);
}

///////////////////////////////////////////////////////////////////////////////
//
class DPIN96_TMU_GDT_Instrument: public UTL_TMU_GDT_Instrument
{

public:

    DPIN96_TMU_GDT_Instrument(int hw_type) :
            UTL_TMU_GDT_Instrument(hw_type)
    {
        /* intentionally left empty */
    }

    ~DPIN96_TMU_GDT_Instrument()
    {
        /* intentionally left empty */
    }

    virtual void InitializeSpecific(void);
};

///////////////////////////////////////////////////////////////////////////////
//
void DPIN96_TMU_GDT_Instrument::InitializeSpecific(void)
{
    //  register the GDT panel for the hardware types
    RegisterPanel("dpin96_tmu", TMU_GDT_PANEL_MAIN, new UTL_GDT_PANEL("GDT_DPIN96_TMU_Link", "DPIN96_TMU.xml", "DPIN96_TMU", GetHardwareType()));

    //	register the all possible enum values for this physical GDT INSTRUMENT_NAME

    //	Measure type enums
    LoadEnum(TMU_GDT_PR_MEASURE_TYPE, 0, "TMU_MEASURE_FREQUENCY", TMU_MEASURE_FREQUENCY);
    LoadEnum(TMU_GDT_PR_MEASURE_TYPE, 1, "TMU_MEASURE_PERIOD", TMU_MEASURE_PERIOD);
    LoadEnum(TMU_GDT_PR_MEASURE_TYPE, 2, "TMU_MEASURE_DELAY", TMU_MEASURE_DELAY);
    LoadEnum(TMU_GDT_PR_MEASURE_TYPE, 3, "TMU_MEASURE_PULSE_WIDTH", TMU_MEASURE_PULSE_WIDTH);
    LoadEnum(TMU_GDT_PR_MEASURE_TYPE, 4, "TMU_MEASURE_FREQUENCY_COUNTER", TMU_MEASURE_FREQUENCY_COUNTER);

    //	trigger mode enums
    LoadEnum(TMU_GDT_PR_TRIGGER_MODE, 0, "TMU_TRIGGER_NOW", TMU_TRIGGER_NOW);

    //start edge enums
    LoadEnum(TMU_GDT_PR_START_EDGE, 0, "TMU_RISING_EDGE", TMU_RISING_EDGE);
    LoadEnum(TMU_GDT_PR_START_EDGE, 1, "TMU_FALLING_EDGE", TMU_FALLING_EDGE);

    //stop edge enums
    LoadEnum(TMU_GDT_PR_STOP_EDGE, 0, "TMU_RISING_EDGE", TMU_RISING_EDGE);
    LoadEnum(TMU_GDT_PR_STOP_EDGE, 1, "TMU_FALLING_EDGE", TMU_FALLING_EDGE);
}

///////////////////////////////////////////////////////////////////////////////
//
int TMU_DRIVER::hwTypeDD1096_32 = 0;
int TMU_DRIVER::hwTypeDD1096_64 = 0;
// TMU_DRIVER class
// driver name is the unique driver directory name
TMU_DRIVER::TMU_DRIVER() :
        UTL_DRIVER("dpin96_tmu", "tmu", BUILD_ID, UTL_DRIVER_TYPE_PHYSICAL)
{
    // Register all supported hardware types:
    // Register same HWtype as in idrivers/digital/dmd
    hwTypeDD1096_32 = RegisterHardwareType(UTL_DMD_HWTYPE_DD1096_32, UTL_DMD_DIGITAL_TYPE_DD1096);
    hwTypeDD1096_64 = RegisterHardwareType(UTL_DMD_HWTYPE_DD1096_64, UTL_DMD_DIGITAL_TYPE_DD1096);
}

///////////////////////////////////////////////////////////////////////////////
//
void TMU_DRIVER::Initialize(UTL_DRIVER_MODE mode)
{
    // determine tester type
    // must be done only after board inventory in UTLDriverManager::bootTP()
    std::string const &testerType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
    if (testerType.empty() || (testerType.compare("PHX") && testerType.compare("DMD"))) return;  // no tester type found (when no user_config)

    LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
    int maxChannels(translator.getMaxPhysicalSlotsPerCage() * MAX_CHANNELS_PER_BOARD_DD1096_32);

    // Register properties

    new MEASURE_RESULT(maxChannels);
    new START_CHANNEL(maxChannels);
    new STOP_CHANNEL(maxChannels);

    RegisterProperty(new CONNECT_PATH(maxChannels));
    RegisterProperty(new CONNECT_SETUP(maxChannels));
    RegisterProperty(new TRIGGER_SETUP(maxChannels));
    RegisterProperty(new MEASURE_SETUP(maxChannels));
    RegisterProperty(new MEASURE_COUNT_SETUP(maxChannels));
    RegisterProperty(new TRIGGER_TYPE(maxChannels));
    RegisterProperty(new READ_MEASURE_AVERAGE(maxChannels));
    RegisterProperty(new INVALID_MEASURE_VALUE(maxChannels));
    RegisterProperty(new MEASURE_TYPE(maxChannels));
    RegisterProperty(new START_EDGE(maxChannels));
    RegisterProperty(new STOP_EDGE(maxChannels));
    RegisterProperty(new READ_STATUS(maxChannels));
    RegisterProperty(new DIGITAL_FREQ_COUNT(maxChannels));
    RegisterProperty(new READ_GATE_TIME(maxChannels));
    RegisterProperty(new READ_RESOLUTION(maxChannels));
    RegisterProperty(new WAIT(maxChannels));
    RegisterProperty(new MEASURE_TRIGGER_MODE(maxChannels));
    RegisterProperty(new START(maxChannels));
    RegisterProperty(new TIMEOUT(maxChannels));
    RegisterProperty(new INITIALIZE(maxChannels));

    //  register the GDT

    RegisterGDTInstrument(new DPIN96_TMU_GDT_Instrument(hwTypeDD1096_32));
    RegisterGDTInstrument(new DPIN96_TMU_GDT_Instrument(hwTypeDD1096_64));
}

///////////////////////////////////////////////////////////////////////////////
//
void TMU_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload)
{
    OkayToUnload = true;
    std::string testerType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
    if (testerType.empty()) testerType = "DMD";  // TODO getSystemConfiguratorName() does not work with all unit tests

    std::string const boardNamePrefix(testerType + '_');
    std::string const boardName32(boardNamePrefix + UTL_DMD_HWTYPE_DD1096_32);
    UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, boardName32.c_str());
    std::string const boardName64(boardNamePrefix + UTL_DMD_HWTYPE_DD1096_64);
    UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, boardName64.c_str());

    if (!testerType.compare("PHX"))
    {
        std::string const boardName32old(boardNamePrefix + "DD1096");  // backward compatibility
        UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, boardName32old.c_str());
    }
}

///////////////////////////////////////////////////////////////////////////////
//
void TMU_DRIVER::init()
{

    MEASURE_TRIGGER_MODE::ptr->InitializeCache();
    MEASURE_RESULT::ptr->InitializeCache();
    INVALID_MEASURE_VALUE::ptr->InitializeCache();

    START_EDGE::ptr->InitializeCache();
    STOP_EDGE::ptr->InitializeCache();
    START_CHANNEL::ptr->InitializeCache();
    STOP_CHANNEL::ptr->InitializeCache();
    MEASURE_TYPE::ptr->InitializeCache();

    GetProperty(TMU_PR_TIMEOUT)->InitializeCache();
}

///////////////////////////////////////////////////////////////////////////////
//
void TMU_DRIVER::ProcessEvent(UTL_DRIVER_EVENT driver_event)
{
    switch (driver_event)
    {
        case UTL_DRIVER_EVENT_PROGRAM_POST_LOAD:
            break;

        case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD:
            break;

        case UTL_DRIVER_EVENT_PROGRAM_PINMAP:
            init();
            break;

        case UTL_DRIVER_EVENT_PROGRAM_START:  // = SOT
        case UTL_DRIVER_EVENT_END_OF_TEST:  // = EOT
            init();
            break;
        case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD:
        case UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD:
        case UTL_DRIVER_EVENT_POWER_CYCLED:  // N/A
        default:
            break;
    }
}

///////////////////////////////////////////////////////////////////////////////
// function name must be get_<unique_driver_directory_name>_driver_instance
extern "C" UTL_DRIVER *get_dpin96_tmu_driver_instance()
{
    if (!driverInstance)
    {
        driverInstance = new TMU_DRIVER();
        propMgr = driverInstance->GetPropertyManager();
    }
    return driverInstance;
}

}
