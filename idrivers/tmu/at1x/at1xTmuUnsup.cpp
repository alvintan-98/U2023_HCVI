////////////////////////////////////////////////////////////////////////////////
//  TMU physical driver on Diamondx

#include "at1xTmuUnsup.h"
#include <config/phx_at1x/at1xGlobals.h>
#include <core/testerbus/manager/TesterBusIf.h>

#include <utl_PinML.h>

using namespace std;
using namespace UTL;

using namespace LTXC;
using namespace Core;
using namespace PHX_AT1x;

//*************************************************************

namespace AT1x_TMU
{

////////////////////////////////////////////////////////////////////////////////
//  Unsupported API
////////////////////////////////////////////////////////////////////////////////
#if INCLUDE_UNSUPPORTED_PROPETRIES

////////////////////////////////////////////////////////////////////////////////
//
PR_RANGE_SETUP::PR_RANGE_SETUP() :
        UTL_PROPERTY_STRUCT_PINML(TMU_PR_RANGE_SETUP, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ))
{
    /* Intentionally left blank */
}

bool PR_RANGE_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const  //
{
    UTL_ReportError(UTL_ERR_UNSUPPORTED_API, instrument ": TMU.SetRange() is not supported.");
    return false;
}

void PR_RANGE_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    UTL_ReportError(UTL_ERR_UNSUPPORTED_API, instrument ": TMU.SetRange() is not supported.");
}

////////////////////////////////////////////////////////////////////////////////
//
PR_RANGE_VMAX::PR_RANGE_VMAX(int maxChannels) :
        UTL_PROPERTY_FLOAT_PM1D(TMU_PR_RANGE_VMAX, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), maxChannels, 0)
{
    /* Intentionally left blank */
}

void PR_RANGE_VMAX::Read(const utl_IPinML& pins, FloatM1D& invalue)
{
    UTL_ReportError(UTL_ERR_UNSUPPORTED_API, instrument ": TMU.GetRangeMax()() is not supported.");
}

////////////////////////////////////////////////////////////////////////////////
//
PR_RANGE_VMIN::PR_RANGE_VMIN(int maxChannels) :
        UTL_PROPERTY_FLOAT_PM1D(TMU_PR_RANGE_VMIN, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), maxChannels, 0)
{
}

void PR_RANGE_VMIN::Read(const utl_IPinML& pins, FloatM1D& invalue)
{
    UTL_ReportError(UTL_ERR_UNSUPPORTED_API, instrument ": TMU.GetRangeMin() is not supported.");
}

////////////////////////////////////////////////////////////////////////////////
//
PR_RANGE_IMAX::PR_RANGE_IMAX(int maxChannels) :
        UTL_PROPERTY_FLOAT_PM1D(TMU_PR_RANGE_IMAX, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), maxChannels, 0)
{
    /* Intentionally left blank */
}

void PR_RANGE_IMAX::Read(const utl_IPinML& pins, FloatM1D& invalue)
{
    UTL_ReportError(UTL_ERR_UNSUPPORTED_API, instrument ": TMU.GetRangeMax() is not supported.");
}

////////////////////////////////////////////////////////////////////////////////
//
PR_RANGE_IMIN::PR_RANGE_IMIN(int maxChannels) :
        UTL_PROPERTY_FLOAT_PM1D(TMU_PR_RANGE_IMIN, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), maxChannels, 0)
{
    /* Intentionally left blank */
}

void PR_RANGE_IMIN::Read(const utl_IPinML& pins, FloatM1D& invalue)
{
    UTL_ReportError(UTL_ERR_UNSUPPORTED_API, instrument ": TMU.GetRangeMin() is not supported.");
}

////////////////////////////////////////////////////////////////////////////////
//
PR_LEVEL_STATE::PR_LEVEL_STATE(int maxChannels) :
        UTL_PROPERTY_INT_PM1D((TMU_PR) 0, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxChannels, 0)
{
    /* Intentionally left blank */
}

////////////////////////////////////////////////////////////////////////////////
//
PR_VOH_HYST::PR_VOH_HYST(int maxChannels) :
        UTL_PROPERTY_FLOAT_PM1D(TMU_PR_VOH_HYST, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), maxChannels, 0)
{
    /* Intentionally left blank */
}

void PR_VOH_HYST::Read(const utl_IPinML& pins, FloatM1D& invalue)
{
    UTL_ReportError(UTL_ERR_UNSUPPORTED_API, instrument ": TMU.GetVohHysteresis() is not supported.");
}

////////////////////////////////////////////////////////////////////////////////
//
PR_VOL_HYST::PR_VOL_HYST(int maxChannels) :
        UTL_PROPERTY_FLOAT_PM1D(TMU_PR_VOL_HYST, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), maxChannels, 0)
{
    /* Intentionally left blank */
}

void PR_VOL_HYST::Read(const utl_IPinML& pins, FloatM1D& invalue)
{
    UTL_ReportError(UTL_ERR_UNSUPPORTED_API, instrument ": TMU.GetVolHysteresis() is not supported.");
}

////////////////////////////////////////////////////////////////////////////////
//
PR_IOH::PR_IOH(int maxChannels) :
        UTL_PROPERTY_FLOAT_PM1D(TMU_PR_IOH, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), maxChannels, 0)
{
    /* Intentionally left blank */
}

void PR_IOH::Read(const utl_IPinML& pins, FloatM1D& invalue)
{
    UTL_ReportError(UTL_ERR_UNSUPPORTED_API, instrument ": TMU.GetIoh() is not supported.");
}

////////////////////////////////////////////////////////////////////////////////
//
PR_IOH_HYST::PR_IOH_HYST(int maxChannels) :
        UTL_PROPERTY_FLOAT_PM1D(TMU_PR_IOH_HYST, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), maxChannels, 0)
{
    /* Intentionally left blank */
}

void PR_IOH_HYST::Read(const utl_IPinML& pins, FloatM1D& invalue)
{
    UTL_ReportError(UTL_ERR_UNSUPPORTED_API, instrument ": TMU.GetIohHysteresis() is not supported.");
}

////////////////////////////////////////////////////////////////////////////////
//
PR_IOL::PR_IOL(int maxChannels) :
        UTL_PROPERTY_FLOAT_PM1D(TMU_PR_IOL, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), maxChannels, 0)
{
    /* Intentionally left blank */
}

void PR_IOL::Read(const utl_IPinML& pins, FloatM1D& invalue)
{
    UTL_ReportError(UTL_ERR_UNSUPPORTED_API, instrument ": TMU.GetIol() is not supported.");
}

////////////////////////////////////////////////////////////////////////////////
//
PR_IOL_HYST::PR_IOL_HYST(int maxChannels) :
        UTL_PROPERTY_FLOAT_PM1D(TMU_PR_IOL_HYST, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), maxChannels, 0)
{
    /* Intentionally left blank */
}

void PR_IOL_HYST::Read(const utl_IPinML& pins, FloatM1D& invalue)
{
    UTL_ReportError(UTL_ERR_UNSUPPORTED_API, instrument ": TMU.GetIolHysteresis() is not supported.");
}

////////////////////////////////////////////////////////////////////////////////
//
PR_VTRIG::PR_VTRIG(int maxChannels) :
        UTL_PROPERTY_FLOAT_PM1D(TMU_PR_VTRIG, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), maxChannels, 0.0)
{
    /* Intentionally left blank */
}

void PR_VTRIG::Read(const utl_IPinML& pins, FloatM1D& invalue)
{
    UTL_ReportError(UTL_ERR_UNSUPPORTED_API, instrument ": TMU.GetVtrig() is not supported.");
}

////////////////////////////////////////////////////////////////////////////////
//
PR_VTRIG_HYST::PR_VTRIG_HYST(int maxChannels) :
        UTL_PROPERTY_FLOAT_PM1D(TMU_PR_VTRIG_HYST, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), maxChannels, 0.0)
{
    /* Intentionally left blank */
}

void PR_VTRIG_HYST::Read(const utl_IPinML& pins, FloatM1D& invalue)
{
    UTL_ReportError(UTL_ERR_UNSUPPORTED_API, instrument ": TMU.GetVtrigHysteresis() is not supported.");
}

////////////////////////////////////////////////////////////////////////////////
//
PR_VLEVELS_SETUP::PR_VLEVELS_SETUP() :
        UTL_PROPERTY_STRUCT_PINML(TMU_PR_VLEVELS_SETUP, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY))
{
    /* Intentionally left blank */
}

bool PR_VLEVELS_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const  //
{
    const UTL_TMU_VLEVELS_STRUCT& st = static_cast<const UTL_TMU_VLEVELS_STRUCT&>(value);
    bool success = false;

    switch (st.Task)
    {
        case UTL_TMU_VOH_TASK:
            UTL_ReportError(UTL_ERR_UNSUPPORTED_API, instrument ": TMU.SetVoh() is not supported.");
            break;
        case UTL_TMU_VOH_HYST_TASK:
            UTL_ReportError(UTL_ERR_UNSUPPORTED_API, instrument ": TMU.SetVoh() is not supported.");
            break;

        case UTL_TMU_VOL_TASK:
            UTL_ReportError(UTL_ERR_UNSUPPORTED_API, instrument ": TMU.SetVol() is not supported.");
            break;

        case UTL_TMU_VOL_HYST_TASK:
            UTL_ReportError(UTL_ERR_UNSUPPORTED_API, instrument ": TMU.SetVol() is not supported.");
            break;

        case UTL_TMU_VOHVOL_TASK:
            UTL_ReportError(UTL_ERR_UNSUPPORTED_API, instrument ": TMU.SetVohVol() is not supported.");
            break;

        case UTL_TMU_VOHVOL_HYST_TASK:
            UTL_ReportError(UTL_ERR_UNSUPPORTED_API, instrument ": TMU.SetVohVol() is not supported.");
            break;

        case UTL_TMU_VTRIG_TASK:
            UTL_ReportError(UTL_ERR_UNSUPPORTED_API, instrument ": TMU.SetVtrig() is not supported.");
            break;
        case UTL_TMU_VTRIG_HYST_TASK:
            UTL_ReportError(UTL_ERR_UNSUPPORTED_API, instrument ": TMU.SetVtrig() is not supported.");
            break;

        default:  //
        {
            stringstream s;
            s << instrument ": Unsupported API (TMU VLEVELS SETUP task =" << IntS(st.Task) << ").";
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
        }
            break;
    }

    return success;
}

void PR_VLEVELS_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    const UTL_TMU_VLEVELS_STRUCT& st = static_cast<const UTL_TMU_VLEVELS_STRUCT&>(value);

    switch (st.Task)
    {
        case UTL_TMU_VOH_TASK:
            break;
        case UTL_TMU_VOL_TASK:
            break;
        case UTL_TMU_VOHVOL_TASK:
            break;
        default:
            break;
    }
}

////////////////////////////////////////////////////////////////////////////////
//
PR_TEST_STATE::PR_TEST_STATE(int maxChannels) :
        UTL_PROPERTY_ENUM_PM1D<TM_RESULT>(TMU_PR_TEST_STATE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxChannels, TM_PASS)
{
}

////////////////////////////////////////////////////////////////////////////////
//
PR_MUX_MODE::PR_MUX_MODE(int maxChannels) :
        UTL_PROPERTY_ENUM_PM1D<TMU_MUX_MODE>(TMU_PR_MUX_MODE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), maxChannels, TMU_NON_MUXED)
{
}

void PR_MUX_MODE::Read(const utl_IPinML& pins, TMUMuxModeM1D& value)
{
    UTL_ReportError(UTL_ERR_UNSUPPORTED_API, instrument ": TMU.GetMuxMode() is not supported.");
}

////////////////////////////////////////////////////////////////////////////////
//
PR_ILEVELS_SETUP::PR_ILEVELS_SETUP() :
        UTL_PROPERTY_STRUCT_PINML(TMU_PR_ILEVELS_SETUP, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY))
{
    /* Intentionally left blank */
}

bool PR_ILEVELS_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const  //
{
    const UTL_TMU_ILEVELS_STRUCT& st = static_cast<const UTL_TMU_ILEVELS_STRUCT&>(value);

    bool success = false;

    switch (st.Task)
    {
        case UTL_TMU_IOH_TASK:
            UTL_ReportError(UTL_ERR_UNSUPPORTED_API, instrument ": TMU.SetIoh() is not supported.");
            break;
        case UTL_TMU_IOL_TASK:
            UTL_ReportError(UTL_ERR_UNSUPPORTED_API, instrument ": TMU.SetIol() is not supported.");
            break;
        case UTL_TMU_IOHIOL_TASK:
            UTL_ReportError(UTL_ERR_UNSUPPORTED_API, instrument ": TMU.SetIohIol() is not supported.");
            break;

        default:  //
        {
            stringstream s;
            s << instrument ": Unsupported API (ILEVELS SETUP task =" << IntS(st.Task) << ").";
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
        }
            break;
    }
    return success;
}

void PR_ILEVELS_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    const UTL_TMU_ILEVELS_STRUCT& st = static_cast<const UTL_TMU_ILEVELS_STRUCT&>(value);

    switch (st.Task)
    {
        case UTL_TMU_IOH_TASK:
            break;
        case UTL_TMU_IOL_TASK:
            break;
        case UTL_TMU_IOHIOL_TASK:
            break;
        default:
            break;
    }
}

////////////////////////////////////////////////////////////////////////////////
//
PR_CMP_VSTATE::PR_CMP_VSTATE(int maxChannels) :
        UTL_PROPERTY_ENUM_PM1D<TMU_CMP_STATE>(TMU_PR_CMP_VSTATE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), maxChannels, TMU_CMP_STATE_LOW)
{
    /* Intentionally left blank */
}

void PR_CMP_VSTATE::Read(const utl_IPinML& pins, TMUCMPStateM1D& invalue)
{
    UTL_ReportError(UTL_ERR_UNSUPPORTED_API, instrument ": TMU.ReadCompareState() is not supported.");
}

////////////////////////////////////////////////////////////////////////////////
//
PR_CMP_ISTATE::PR_CMP_ISTATE(int maxChannels) :
        UTL_PROPERTY_ENUM_PM1D<TMU_CMP_STATE>(TMU_PR_CMP_ISTATE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), maxChannels, TMU_CMP_STATE_LOW)
{
    /* Intentionally left blank */
}

void PR_CMP_ISTATE::Read(const utl_IPinML& pins, TMUCMPStateM1D& invalue)
{
    UTL_ReportError(UTL_ERR_UNSUPPORTED_API, instrument ": TMU.ReadCompareState() is not supported.");
}

////////////////////////////////////////////////////////////////////////////////
//
PR_TEST_CMP_SETUP::PR_TEST_CMP_SETUP() :
        UTL_PROPERTY_STRUCT_PINML(TMU_PR_TEST_CMP_SETUP, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE))
{
    /* Intentionally left blank */
}

void PR_TEST_CMP_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    const UTL_TMU_TEST_CMP_STRUCT& st = static_cast<const UTL_TMU_TEST_CMP_STRUCT&>(value);

    switch (st.Type)
    {
        case TMU_CMP_VOLTAGE:
            UTL_ReportError(UTL_ERR_UNSUPPORTED_API, instrument ": TMU.TestCompareState() is not supported.");
            break;

        case TMU_CMP_CURRENT:
            UTL_ReportError(UTL_ERR_UNSUPPORTED_API, instrument ": TMU.TestCompareState() is not supported.");
            break;

        default:
            break;
    }
}

////////////////////////////////////////////////////////////////////////////////
//
PR_TRIGGER_EDGE::PR_TRIGGER_EDGE(int maxChannels) :
        UTL_PROPERTY_ENUM_PM1D<TMU_EDGE_TYPE>(TMU_PR_TRIGGER_EDGE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), maxChannels, TMU_RISING_EDGE)  //qqq
{
}

void PR_TRIGGER_EDGE::Read(const utl_IPinML& pins, TMUEdgeTypeM1D& invalue)
{
    UTL_ReportError(UTL_ERR_UNSUPPORTED_API, instrument ": TMU.GetTriggerEdge() is not supported.");
}

PR_TRIGGER_EDGE *prTriggerEdge;

////////////////////////////////////////////////////////////////////////////////
//
PR_TRIGGER_EVENT_DELAY::PR_TRIGGER_EVENT_DELAY(int maxChannels) :
        UTL_PROPERTY_UNSIGNED_PM1D(TMU_PR_TRIGGER_EVENT_DELAY, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), maxChannels, 0)
{
    /* Intentionally left blank */
}

void PR_TRIGGER_EVENT_DELAY::Read(const utl_IPinML& pins, UnsignedM1D& invalue)
{
    UTL_ReportError(UTL_ERR_UNSUPPORTED_API, instrument ": TMU.GetTriggerEventDelay() is not supported.");
}

PR_TRIGGER_EVENT_DELAY* prTriggerEventDelay;

////////////////////////////////////////////////////////////////////////////////
//
PR_PRESCALER::PR_PRESCALER(int maxChannels) :
        UTL_PROPERTY_UNSIGNED_PM1D(TMU_PR_PRESCALER, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), maxChannels, 0)
{
    /* Intentionally left blank */
}

void PR_PRESCALER::Read(const utl_IPinML& pins, UnsignedM1D& invalue)
{
    UTL_ReportError(UTL_ERR_UNSUPPORTED_API, instrument ": TMU.GetPrescaler() is not supported.");
}

bool PR_PRESCALER::Validate(const utl_IPinML& pins, const UnsignedM1D& invalue) const  //
{
    UTL_ReportError(UTL_ERR_UNSUPPORTED_API, instrument ": TMU.SetPrescaler() is not supported.");
    return false;
}
void PR_PRESCALER::Write(const utl_IPinML& pins, const UnsignedM1D& invalue)
{
    /* Intentionally left blank */
}

PR_PRESCALER *prPrescaler;

////////////////////////////////////////////////////////////////////////////////
//
PR_DIGITIZE_MODE::PR_DIGITIZE_MODE(int maxChannels) :
        UTL_PROPERTY_ENUM_PM1D<TMU_DIGITIZE_MODE>(TMU_PR_DIGITIZE_MODE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), maxChannels, TMU_DIGITIZE_ABSOLUTE)
{
    /* Intentionally left blank */
}

void PR_DIGITIZE_MODE::Read(const utl_IPinML& pins, TMUDigitizeModeM1D& invalue)
{
    UTL_ReportError(UTL_ERR_UNSUPPORTED_API, instrument ": TMU.GetDigitizeMode() is not supported.");
}

PR_DIGITIZE_MODE *prDigitizeMode;

////////////////////////////////////////////////////////////////////////////////
//
PR_MEASURE_SETUP::PR_MEASURE_SETUP() :
        UTL_PROPERTY_STRUCT_PINML(TMU_PR_MEASURE_SETUP, UTL_PROPERTY_WRITE_ONLY)
{
    /* Intentionally left blank */
}

bool PR_MEASURE_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const  //
{

    bool result = false;

    const UTL_TMU_MEASURE_STRUCT& st = (const UTL_TMU_MEASURE_STRUCT&) value;

    switch (st.Task)
    {
        ////////////////////////////////////////////////////////////////////////
        case UTL_TMU_ATOMIC_MEASURE_RISETIME_TASK:  //
            UTL_ReportError(UTL_ERR_UNSUPPORTED_API, instrument ": TMU.SetRiseTimeMeasure() is not supported.");
            break;

        case UTL_TMU_MEASURE_RISETIME_TASK:  //
            UTL_ReportError(UTL_ERR_UNSUPPORTED_API, instrument ": TMU.MeasureRiseTime() is not supported.");
            break;

        case UTL_TMU_ATOMIC_MEASURE_FALLTIME_TASK:  //
            UTL_ReportError(UTL_ERR_UNSUPPORTED_API, instrument ": TMU.SetFallTimeMeasure() is not supported.");
            break;

        case UTL_TMU_MEASURE_FALLTIME_TASK:  //
            UTL_ReportError(UTL_ERR_UNSUPPORTED_API, instrument ": TMU.MeasureFallTime() is not supported.");
            break;

        case UTL_TMU_MEASURE_PERIOD_TASK:  //
            UTL_ReportError(UTL_ERR_UNSUPPORTED_API, instrument ": TMU.MeasurePeriod() is not supported.");
            break;

        case UTL_TMU_ATOMIC_MEASURE_PERIOD_TASK:  //
            UTL_ReportError(UTL_ERR_UNSUPPORTED_API, instrument ": TMU.SetPeriodMeasure() is not supported.");
            break;

        case UTL_TMU_MEASURE_FREQUENCY_TASK:  //
            UTL_ReportError(UTL_ERR_UNSUPPORTED_API, instrument ": TMU.MeasureFrequency() is not supported.");
            break;

        case UTL_TMU_ATOMIC_MEASURE_FREQUENCY_TASK:  //
            UTL_ReportError(UTL_ERR_UNSUPPORTED_API, instrument ": TMU.SetFrequencyMeasure() is not supported.");
            break;

        case UTL_TMU_ATOMIC_MEASURE_PULSEWIDTH_TASK:  //
            UTL_ReportError(UTL_ERR_UNSUPPORTED_API, instrument ": TMU.SetPulseWidthMeasure() is not supported.");
            break;

        case UTL_TMU_MEASURE_PULSEWIDTH_TASK:  //
            UTL_ReportError(UTL_ERR_UNSUPPORTED_API, instrument ": TMU.MeasurePulseWidth() is not supported.");
            break;

        case UTL_TMU_ATOMIC_MEASURE_DELAY_TASK:  //
            UTL_ReportError(UTL_ERR_UNSUPPORTED_API, instrument ": TMU.SetDelayMeasure() is not supported.");
            break;

        case UTL_TMU_MEASURE_DELAY_TASK:  //
            UTL_ReportError(UTL_ERR_UNSUPPORTED_API, instrument ": TMU.MeasureDelay() is not supported.");
            break;

        case UTL_TMU_MEASURE_DUTYCYCLE_TASK:  //
            UTL_ReportError(UTL_ERR_UNSUPPORTED_API, instrument ": TMU.MeasureDutyCycle() is not supported.");
            break;

        case UTL_TMU_ATOMIC_MEASURE_DUTYCYCLE_TASK:  //
            UTL_ReportError(UTL_ERR_UNSUPPORTED_API, instrument ": TMU.SetDutyCycleMeasure() is not supported.");
            break;

        case UTL_TMU_ATOMIC_MEASURE_DIGITIZE_TASK:  //
            UTL_ReportError(UTL_ERR_UNSUPPORTED_API, instrument ": TMU.SetDigitizeMeasure() is not supported.");
            break;

        case UTL_TMU_MEASURE_DIGITIZE_TASK:  //
            UTL_ReportError(UTL_ERR_UNSUPPORTED_API, instrument ": TMU.MeasureDigitize() is not supported.");
            break;

            ////////////////////////////////////////////////////////////////////
        default:  //
        {
            stringstream s;
            s << instrument ": Unsupported API (PR_MEASURE_SETUP task =" << IntS(st.Task) << ").";
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
        }
            break;
    }

    return result;
}

////////////////////////////////////////////////////////////////////////////////
//
void PR_MEASURE_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    /* Intentionally left blank */
}

////////////////////////////////////////////////////////////////////////////////
//
PR_READ_MIN::PR_READ_MIN(int maxChannels) :
        UTL_PROPERTY_FLOAT_PM1D(TMU_PR_READ_MIN, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), maxChannels, 0)
{
    /* Intentionally left blank */
}
void PR_READ_MIN::Read(const utl_IPinML& pins, FloatM1D& invalue)
{
    UTL_ReportError(UTL_ERR_UNSUPPORTED_API, instrument ": TMU.ReadMeasureStats() is not supported.");
}

////////////////////////////////////////////////////////////////////////////////
//
PR_READ_MAX::PR_READ_MAX(int maxChannels) :
        UTL_PROPERTY_FLOAT_PM1D(TMU_PR_READ_MAX, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), maxChannels, 0)
{
    /* Intentionally left blank */
}
void PR_READ_MAX::Read(const utl_IPinML& pins, FloatM1D& invalue)
{
    UTL_ReportError(UTL_ERR_UNSUPPORTED_API, instrument ": TMU.ReadMeasureStats() is not supported.");
}

////////////////////////////////////////////////////////////////////////////////
//
PR_READ_STDDEV::PR_READ_STDDEV(int maxChannels) :
        UTL_PROPERTY_FLOAT_PM1D(TMU_PR_READ_STDDEV, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), maxChannels, 0)
{
    /* Intentionally left blank */
}
void PR_READ_STDDEV::Read(const utl_IPinML& pins, FloatM1D& invalue)
{
    UTL_ReportError(UTL_ERR_UNSUPPORTED_API, instrument ": TMU.ReadMeasureStats() is not supported.");
}

////////////////////////////////////////////////////////////////////////////////
//
PR_READ_EVENT_COUNT::PR_READ_EVENT_COUNT(int maxChannels) :
        UTL_PROPERTY_UNSIGNED_PM1D(TMU_PR_READ_EVENT_COUNT, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), maxChannels, 0)
{
    /* Intentionally left blank */
}
void PR_READ_EVENT_COUNT::Read(const utl_IPinML& pins, UnsignedM1D& invalue)
{
    UTL_ReportError(UTL_ERR_UNSUPPORTED_API, instrument ": TMU.ReadMeasureStats() is not supported.");
}

////////////////////////////////////////////////////////////////////////////////
//
PR_MEASURE_TRIGGER_MODE::PR_MEASURE_TRIGGER_MODE(int maxChannels) :
        UTL_PROPERTY_ENUM_PM1D<TMU_TRIGGER_MODE>(TMU_PR_MEASURE_TRIGGER_MODE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), maxChannels, TMU_TRIGGER_NOW)
{
    /* Intentionally left blank */
}

void PR_MEASURE_TRIGGER_MODE::Read(const utl_IPinML& pins, TMUTriggerModeM1D& invalue)
{
    UTL_ReportError(UTL_ERR_UNSUPPORTED_API, instrument ": TMU.GetTriggerMode() is not supported.");
}

PR_MEASURE_TRIGGER_MODE *prMeasureTriggerMode;

////////////////////////////////////////////////////////////////////////////////
//
PR_DIGITAL_FREQ_COUNT::PR_DIGITAL_FREQ_COUNT(int maxChannels) :
        UTL_PROPERTY_UNSIGNED_PM1D(TMU_PR_DIGITAL_FREQ_COUNT, UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), maxChannels, 1000)
{
    /* Intentionally left blank */
}

void PR_DIGITAL_FREQ_COUNT::Read(const utl_IPinML& pins, UnsignedM1D& invalue)
{
    UTL_ReportError(UTL_ERR_UNSUPPORTED_API, instrument ": TMU.ReadPulseCount() is not supported.");
}

PR_DIGITAL_FREQ_COUNT *prPulseCount;

////////////////////////////////////////////////////////////////////////////////
//
PR_READ_GATE_TIME::PR_READ_GATE_TIME(int maxChannels) :
        UTL_PROPERTY_FLOAT_PM1D(TMU_READ_GATE_TIME, UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), maxChannels, 0)
{
    /* Intentionally left blank */
}

void PR_READ_GATE_TIME::Read(const utl_IPinML& pins, FloatM1D& invalue)
{
    UTL_ReportError(UTL_ERR_UNSUPPORTED_API, instrument ": TMU.ReadGateTime() is not supported.");
}

PR_READ_GATE_TIME *prGateTime;

////////////////////////////////////////////////////////////////////////////////
//
PR_READ_RESOLUTION::PR_READ_RESOLUTION(int maxChannels) :
        UTL_PROPERTY_FLOAT_PM1D(TMU_PR_READ_RESOLUTION, UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), maxChannels, 0)
{
    /* Intentionally left blank */
}

void PR_READ_RESOLUTION::Read(const utl_IPinML& pins, FloatM1D& invalue)
{
    UTL_ReportError(UTL_ERR_UNSUPPORTED_API, instrument ": TMU.ReadResolution() is not supported.");
}

PR_READ_RESOLUTION *prResolution;

////////////////////////////////////////////////////////////////////////////////
//
PR_MEASURE_COUNT_SETUP::PR_MEASURE_COUNT_SETUP() :
        UTL_PROPERTY_STRUCT_PINML(TMU_PR_MEASURE_COUNT_SETUP, UTL_PROPERTY_WRITE_ONLY)
{
    /* Intentionally left blank */
}

bool PR_MEASURE_COUNT_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const  //
{

    const UTL_TMU_MEASURE_COUNT_STRUCT& st = (const UTL_TMU_MEASURE_COUNT_STRUCT&) value;

    switch (st.Task)
    {
        case UTL_TMU_ASYNC_MEASURE_FREQUENCY_BY_COUNT_TASK:
            UTL_ReportError(UTL_ERR_UNSUPPORTED_API, instrument ": TMU.MeasureFrequencyByCount() is not supported.");
            break;
        case UTL_TMU_SYNC_MEASURE_FREQUENCY_BY_COUNT_TASK:
            UTL_ReportError(UTL_ERR_UNSUPPORTED_API, instrument ": TMU.MeasureFrequencyByCount() is not supported.");
            break;

        default:  //
        {
            stringstream s;
            s << instrument ": Unsupported API (PR_MEASURE_COUNT_SETUP task =" << IntS(st.Task) << ").";
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
        }
            break;
    }
    return false;
}

void PR_MEASURE_COUNT_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    /* Intentionally left blank */
}

////////////////////////////////////////////////////////////////////////////////
//
PR_READ_MEASURE_AVERAGE::PR_READ_MEASURE_AVERAGE(int maxChannels) :
        UTL_PROPERTY_FLOAT_PM1D(TMU_PR_READ_AVERAGE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY), maxChannels, 0)
{
    /* Intentionally left blank */
}

void PR_READ_MEASURE_AVERAGE::Read(const utl_IPinML& pins, FloatM1D& retValue)
{
    UTL_ReportError(UTL_ERR_UNSUPPORTED_API, instrument ": TMU.ReadMeasureAverage() is not supported.");
}

////////////////////////////////////////////////////////////////////////////////
//
PR_READ_MEASURE_SAMPLES::PR_READ_MEASURE_SAMPLES() :
        PR_READ_MEASURE_SAMPLES::UTL_PROPERTY_FLOAT_PM2D(TMU_PR_READ_SAMPLES, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY))
{
    /* Intentionally left blank */
}

void PR_READ_MEASURE_SAMPLES::Read(const utl_IPinML& pins, FloatM2D& retValue)
{
    UTL_ReportError(UTL_ERR_UNSUPPORTED_API, instrument ": TMU.ReadMeasureSamples() is not supported.");
}

////////////////////////////////////////////////////////////////////////////////
//
void TMU_DRIVER::InitializeUnsup(UTL_DRIVER_MODE mode)
{
    if (TesterBusIf().getSystemConfiguratorName().empty())
        return;  // no tester type found (when no user_config)

    int const maxChannels = TesterBusIf().getUserSystemTranslator().getMaxPhysicalSlotsPerCage() * MAX_RESOURCES_PER_BOARD;

    ////////////////////////////////////////////////////////////////////////////
    // Levels
    RegisterProperty(new PR_RANGE_SETUP());
    RegisterProperty(new PR_RANGE_VMAX(maxChannels));
    RegisterProperty(new PR_RANGE_VMIN(maxChannels));
    RegisterProperty(new PR_RANGE_IMAX(maxChannels));
    RegisterProperty(new PR_RANGE_IMIN(maxChannels));

    RegisterProperty(new PR_VTRIG(maxChannels));
    RegisterProperty(new PR_VTRIG_HYST(maxChannels));

    ////////////////////////////////////////////////////////////////////////////
    // Levels
    RegisterProperty(new PR_IOH(maxChannels));
    RegisterProperty(new PR_IOL(maxChannels));
    RegisterProperty(new PR_VOH_HYST(maxChannels));
    RegisterProperty(new PR_VOL_HYST(maxChannels));

    RegisterProperty(new PR_IOH_HYST(maxChannels));
    RegisterProperty(new PR_IOL_HYST(maxChannels));
    RegisterProperty(new PR_TEST_STATE(maxChannels));
    RegisterProperty(new PR_CMP_VSTATE(maxChannels));
    RegisterProperty(new PR_CMP_ISTATE(maxChannels));

    RegisterProperty(new PR_VLEVELS_SETUP());
    RegisterProperty(new PR_ILEVELS_SETUP());
    RegisterProperty(new PR_TEST_CMP_SETUP());
    ////////////////////////////////////////////////////////////////////////////
    RegisterProperty(new PR_MUX_MODE(maxChannels));

    ////////////////////////////////////////////////////////////////////////////
    // Triggers
    RegisterProperty(prTriggerEdge = new PR_TRIGGER_EDGE(maxChannels));
    RegisterProperty(prTriggerEventDelay = new PR_TRIGGER_EVENT_DELAY(maxChannels));
    RegisterProperty(prPrescaler = new PR_PRESCALER(maxChannels));

    ////////////////////////////////////////////////////////////////////////////
    // Measure
    RegisterProperty(prDigitizeMode = new PR_DIGITIZE_MODE(maxChannels));
    RegisterProperty(new PR_MEASURE_SETUP());

//    RegisterProperty(new PR_READ_MIN(maxChannels));
//    RegisterProperty(new PR_READ_MAX(maxChannels));
//    RegisterProperty(new PR_READ_STDDEV(maxChannels));
//    RegisterProperty(new PR_READ_EVENT_COUNT(maxChannels));

    RegisterProperty(new PR_READ_MEASURE_AVERAGE(maxChannels));
    RegisterProperty(new PR_READ_MEASURE_SAMPLES());

    ////////////////////////////////////////////////////////////////////////////
    // Frequency by Count
    RegisterProperty(prMeasureTriggerMode = new PR_MEASURE_TRIGGER_MODE(maxChannels));
    RegisterProperty(prPulseCount = new PR_DIGITAL_FREQ_COUNT(maxChannels));
    RegisterProperty(prGateTime = new PR_READ_GATE_TIME(maxChannels));
    RegisterProperty(prResolution = new PR_READ_RESOLUTION(maxChannels));
    RegisterProperty(new PR_MEASURE_COUNT_SETUP());
}

#endif
}

