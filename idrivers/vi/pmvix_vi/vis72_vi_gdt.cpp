/*************************************************************************\
* (c) Copyright 2012-2014, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
*                                                                         *
* Vis72 VI GDT class                                                      *
* 2014-04-11 NCO                                                          *
\*************************************************************************/

// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.

#include "vis72_vi_gdt.h"
#include "vis72_vi.h"
#include "vi/support/pmvi/idriver/vis72_vi_measure.h"
#include "vi/support/pmvi/idriver/vis72_vi_support.h"  // for support functions

using namespace VIS72_VI;
using namespace LTXC::PHX_VIS72::SEG1::HAWK;

namespace
{
    enum VIS72_VI_GDT_PR
    {
        VIS72_VI_GDT_PR_BOARD_TEMP = VI_GDT_PR_NUMBER + 1,
        VIS72_VI_GDT_PR_AVERAGE_COUNT,
        VIS72_VI_GDT_PR_CBIT_RELAY
    };
    
    static UTL_GDT_PROPERTY* PrGDT_MeasureResult = NULL;
    static bool measure_type_change = false;
    StringS1D measureTypes = UTL_VOID;
}

VIS72_VI_GDT_Instrument::VIS72_VI_GDT_Instrument( int hw_type )
    : UTL_GDT_INSTRUMENT( VI_GDT_NAME, hw_type ),
        PrMeasureType(NULL)
{
}

void VIS72_VI_GDT_Instrument::setProperties(VIS72_VI_MEASURE_TYPE* prMeasureType)
{
    PrMeasureType = prMeasureType;
}

void VIS72_VI_GDT_Instrument::GetProperties(const UTL::PinML& pins)
{
    const int npins = pins.GetNumPins();
    IntM1D alarms(npins);
    alarms = VI.ReadAlarms(pins);

    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
    {
        for (int pIdx = 0; pIdx < npins; pIdx++)
        {
            if (PropertyExists(VI_GDT_PR_ALARM_CLAMP))
            {
                if(VI_ALARM_CLAMP == (alarms[*siter][pIdx] & VI_ALARM_CLAMP))
                {
                    SetPropertyValueBoolS (VI_GDT_PR_ALARM_CLAMP, pIdx, *siter, 1);
                }
                else
                {
                    SetPropertyValueBoolS (VI_GDT_PR_ALARM_CLAMP, pIdx, *siter, 0);
                }
            }

            if (PropertyExists(VI_GDT_PR_ALARM_GATE))
            {
                if(VI_ALARM_GATE == (alarms[*siter][pIdx] & VI_ALARM_GATE))
                {
                    SetPropertyValueBoolS (VI_GDT_PR_ALARM_GATE, pIdx, *siter, 1);
                }
                else
                {
                    SetPropertyValueBoolS (VI_GDT_PR_ALARM_GATE, pIdx, *siter, 0);
                }
            }

            if (PropertyExists(VI_GDT_PR_ALARM_OVER_TEMP))
            {
                if(VI_ALARM_TEMP == (alarms[*siter][pIdx] & VI_ALARM_TEMP))
                {
                    SetPropertyValueBoolS (VI_GDT_PR_ALARM_OVER_TEMP, pIdx, *siter, 1);
                }
                else
                {
                    SetPropertyValueBoolS (VI_GDT_PR_ALARM_OVER_TEMP, pIdx, *siter, 0);
                }
            }
        }
    }

    GetProperties_Connection(pins);
    GetProperties_Force(pins);
    GetProperties_Measure(pins);
    GetProperties_Waveform(pins);
    GetProperties_Trigger(pins);
}

void VIS72_VI_GDT_Instrument::GetProperties_Connection(const UTL::PinML& pins)
{
    const int npins = pins.GetNumPins();

    if (PropertyExists(VI_GDT_PR_CONNECT_MODE_HS))
    {
        VIConnectModeM1D viConnectMode = VI.GetConnectMode(pins);
        SetPropertyValueIntM1D (VI_GDT_PR_CONNECT_MODE_HS, pins, viConnectMode);

        for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
        {
            for (int pIdx = 0; pIdx < npins; pIdx++)
            {
                switch(viConnectMode[*siter][pIdx])
                {
                    case VI_MODE_LOCAL:
                        SetPropertyValueBoolS (VI_GDT_PR_CONNECT_LOCAL_SENSE_RELAY, pIdx, *siter, 1);
                        SetPropertyValueBoolS (VI_GDT_PR_CONNECT_DUT_HIGH_SENSE_RELAY, pIdx, *siter, 0);
                        break;
                    case VI_MODE_REMOTE:
                    case VI_MODE_VM:
                        SetPropertyValueBoolS (VI_GDT_PR_CONNECT_LOCAL_SENSE_RELAY, pIdx, *siter, 0);
                        SetPropertyValueBoolS (VI_GDT_PR_CONNECT_DUT_HIGH_SENSE_RELAY, pIdx, *siter, 0);
                        break;
                    case VI_MODE_THROUGH:
                        SetPropertyValueBoolS (VI_GDT_PR_CONNECT_LOCAL_SENSE_RELAY, pIdx, *siter, 1);
                        SetPropertyValueBoolS (VI_GDT_PR_CONNECT_DUT_HIGH_SENSE_RELAY, pIdx, *siter, 1);
                        break;
                    default:
                        break;
                }
            }
        }
    }

    if (PropertyExists(VI_GDT_PR_CONNECT_MODE_LS))
    {
        VIConnectModeM1D viConnectMode = VI.GetConnectDZMode(pins);
        SetPropertyValueIntM1D (VI_GDT_PR_CONNECT_MODE_LS, pins, viConnectMode);

        for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
        {
            for (int pIdx = 0; pIdx < npins; pIdx++)
            {
                if(VI_MODE_LOCAL == viConnectMode[*siter][pIdx])
                {
                    SetPropertyValueBoolS (VI_GDT_PR_CONNECT_DZ_RELAY, pIdx, *siter, 1);
                }
                else
                {
                    SetPropertyValueBoolS (VI_GDT_PR_CONNECT_DZ_RELAY, pIdx, *siter, 0);
                }
            }
        }
    }

    if (PropertyExists (VI_GDT_PR_GATE_STATE))
    {
        SetPropertyValueIntM1D (VI_GDT_PR_GATE_STATE, pins, VI.GetGateState(pins));
    }

    if (PropertyExists (VI_GDT_PR_COMP_BW_TYPE))
    {
        SetPropertyValueIntM1D (VI_GDT_PR_COMP_BW_TYPE, pins, VI.GetCompensationVType(pins));
    }

    if (PropertyExists (VI_GDT_PR_COMP_BW_CLOAD))
    {
        SetPropertyValueFloatM1D (VI_GDT_PR_COMP_BW_CLOAD, pins, VI.GetCompensationVCload(pins));
    }
    
    if (PropertyExists (VIS72_VI_GDT_PR_CBIT_RELAY))
    {
        utl_IPinML ipins = UTL_GetInternalPinML(pins);
        std::map<int,unsigned int> resultmap;
        VIS72_VI_SUPPORT::ReadDMA(ipins, SWITCH_CONTROL, resultmap);
        
        for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
        {
            for (int pIdx = 0; pIdx < npins; ++pIdx)
            {
                int res_id = ipins.GetPinRec(*siter, pIdx).GetTesterBusResourceItem().getRsrcNum();
                unsigned int hex_val = resultmap[res_id];
                if(SWITCH_CONTROL_CBIT == (SWITCH_CONTROL_CBIT & hex_val))
                {
                    SetPropertyValueBoolS (VIS72_VI_GDT_PR_CBIT_RELAY, pIdx, *siter, 1);
                }
                else
                {
                    SetPropertyValueBoolS (VIS72_VI_GDT_PR_CBIT_RELAY, pIdx, *siter, 0);
                }
            }
        }
    }
}

void VIS72_VI_GDT_Instrument::GetProperties_Force (const UTL::PinML& pins)
{
    const int npins = pins.GetNumPins();

    if(PropertyExists(VI_GDT_PR_FORCE_TYPE) && PropertyExists(VI_GDT_PR_CONNECT_PATH))
    {
        VIForceTypeM1D fType = VI.GetForceType(pins);
        VIConnectPathM1D cPath = VI.GetConnectPath(pins);
        SetPropertyValueIntM1D (VI_GDT_PR_FORCE_TYPE, pins, fType);
        SetPropertyValueIntM1D (VI_GDT_PR_CONNECT_PATH, pins, cPath);

        for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
        {
            for (int pIdx = 0; pIdx < npins; pIdx++)
            {
                if(VI_FORCE_I == fType[*siter][pIdx])
                {
                    SetPropertyValueBoolS (VI_GDT_PR_IFORCE_RELAY, pIdx, *siter, 1);
                    SetPropertyValueBoolS (VI_GDT_PR_VFORCE_RELAY, pIdx, *siter, 0);
                    SetPropertyValueBoolS (VI_GDT_PR_ICLAMP_MAX_RELAY, pIdx, *siter, 0);

                    if(VI_DISCONNECTED == cPath[*siter][pIdx])
                    {
                        SetPropertyValueBoolS (VI_GDT_PR_CONNECT_DUT_FORCE_RELAY, pIdx, *siter, 0);
                    }
                    else
                    {
                        SetPropertyValueBoolS (VI_GDT_PR_CONNECT_DUT_FORCE_RELAY, pIdx, *siter, 1);
                    }
                }
                else
                {
                    SetPropertyValueBoolS (VI_GDT_PR_IFORCE_RELAY, pIdx, *siter, 0);
                    SetPropertyValueBoolS (VI_GDT_PR_VFORCE_RELAY, pIdx, *siter, 1);
                    SetPropertyValueBoolS (VI_GDT_PR_ICLAMP_MAX_RELAY, pIdx, *siter, 1);
                    SetPropertyValueBoolS (VI_GDT_PR_CONNECT_DUT_FORCE_RELAY, pIdx, *siter, 0);
                }

                if(VI_TO_ABUS == cPath[*siter][pIdx])
                {
                    SetPropertyValueBoolS (VI_GDT_PR_CONNECT_ABUS_FORCE_RELAY, pIdx, *siter, 1);
                    SetPropertyValueBoolS (VI_GDT_PR_CONNECT_ABUS_SENSE_RELAY, pIdx, *siter, 1);
                }
                else
                {
                    SetPropertyValueBoolS (VI_GDT_PR_CONNECT_ABUS_FORCE_RELAY, pIdx, *siter, 0);
                    SetPropertyValueBoolS (VI_GDT_PR_CONNECT_ABUS_SENSE_RELAY, pIdx, *siter, 0);
                }
            }
        }
    }

    if(PropertyExists(VI_GDT_PR_VFORCE))
    {
        SetPropertyValueFloatM1D (VI_GDT_PR_VFORCE, pins, VI.GetForceV(pins));
    }

    if(PropertyExists(VI_GDT_PR_VFORCE_RANGE))
    {
        SetPropertyValueFloatM1D (VI_GDT_PR_VFORCE_RANGE, pins, VI.GetForceVRange(pins));
    }

    if(PropertyExists(VI_GDT_PR_IFORCE))
    {
        SetPropertyValueFloatM1D (VI_GDT_PR_IFORCE, pins, VI.GetForceI(pins));
    }

    if(PropertyExists(VI_GDT_PR_IFORCE_RANGE))
    {
        SetPropertyValueFloatM1D (VI_GDT_PR_IFORCE_RANGE, pins, VI.GetForceIRange(pins));
    }

    if(PropertyExists(VI_GDT_PR_ICLAMP_MAX))
    {
        SetPropertyValueFloatM1D (VI_GDT_PR_ICLAMP_MAX, pins, VI.GetClampImax(pins));
    }

    if(PropertyExists(VI_GDT_PR_ICLAMP_MIN))
    {
        SetPropertyValueFloatM1D (VI_GDT_PR_ICLAMP_MIN, pins, VI.GetClampImin(pins));
    }
}

void VIS72_VI_GDT_Instrument::GetProperties_Measure (const UTL::PinML& pins)
{
    const int npins = pins.GetNumPins();
    if (PropertyExists(VI_GDT_PR_LAST_MEASURE_TYPE))
    {
        if (measureTypes == UTL_VOID) {
            measureTypes.Resize( 3 ) ;
            measureTypes[ 0 ] = "VI_MEASURE_UNDEFINED";
            measureTypes[ 1 ] = "VI_MEASURE_I";
            measureTypes[ 2 ] = "VI_MEASURE_V";
        }
        IntM1D  measType = UTL::VI.GetMeasureType( pins );
        for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
        {
            for (int pIdx = 0; pIdx < npins; pIdx++)
            {
                IntS currMeasType = measType[ *siter ][ pIdx ];
                SetPropertyValueStringS (VI_GDT_PR_LAST_MEASURE_TYPE, pIdx, *siter, measureTypes[ currMeasType ] );
            }
        }
    }

    if (PropertyExists(VI_GDT_PR_MEASURE_TYPE))
    {
        VIMeasureTypeM1D mType = VI.GetMeasureType(pins);
        SetPropertyValueIntM1D (VI_GDT_PR_MEASURE_TYPE, pins, mType);

        for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
        {
            for (int pIdx = 0; pIdx < npins; pIdx++)
            {
                if(VI_MEASURE_I == mType[*siter][pIdx])
                {
                    SetPropertyValueBoolS (VI_GDT_PR_MEASURE_IRELAY, pIdx, *siter, 1);
                    SetPropertyValueBoolS (VI_GDT_PR_MEASURE_VRELAY, pIdx, *siter, 0);
                    PrGDT_MeasureResult->set_unit_string("A");
                }
                else
                {
                    SetPropertyValueBoolS (VI_GDT_PR_MEASURE_IRELAY, pIdx, *siter, 0);
                    SetPropertyValueBoolS (VI_GDT_PR_MEASURE_VRELAY, pIdx, *siter, 1);
                    PrGDT_MeasureResult->set_unit_string("V");
                }
                
                if(measure_type_change)
                {
                    FloatM1D zeroval(pins.GetNumPins(), 0.0);
                    SetPropertyValueFloatM1D(VI_GDT_PR_MEASURE_VALUE, pins, zeroval);
                    measure_type_change = false;
                }
            }
        }
    }

    if (PropertyExists(VI_GDT_PR_ACCURACY))
    {
        SetPropertyValueIntM1D (VI_GDT_PR_ACCURACY, pins, VI.GetAccuracy(pins));
    }

    if(PropertyExists(VI_GDT_PR_MEASURE_COUNT))
    {
        UnsignedM1D count(npins);
        VI.ReadMeasureCount(pins, count, 0);
        SetPropertyValueUnsignedM1D (VI_GDT_PR_MEASURE_COUNT, pins, count);
    }

    if (PropertyExists(VIS72_VI_GDT_PR_AVERAGE_COUNT))
    {
        SetPropertyValueUnsignedM1D (VIS72_VI_GDT_PR_AVERAGE_COUNT, pins, VI.GetSamplesAverageCount(pins));
    }

    if (PropertyExists(VI_GDT_PR_MEASURE_SAMPLES))
    {
        SetPropertyValueUnsignedM1D (VI_GDT_PR_MEASURE_SAMPLES, pins, VI.GetMeasureSamples(pins));
    }

    if (PropertyExists(VI_GDT_PR_MEASURE_DELAY))
    {
        SetPropertyValueFloatM1D (VI_GDT_PR_MEASURE_DELAY, pins, VI.GetMeasureDelay(pins));
    }

    if (PropertyExists(VI_GDT_PR_MEASURE_METHOD))
    {
        int val = VI.GetMeasureMethod();
        IntM1D valM1D(npins, val);
        SetPropertyValueIntM1D (VI_GDT_PR_MEASURE_METHOD, pins, valM1D);
    }

    if (PropertyExists(VI_GDT_PR_MEASURE_VRANGE))
    {
        SetPropertyValueFloatM1D (VI_GDT_PR_MEASURE_VRANGE, pins, VI.GetMeasureVRange(pins));
    }

    if (PropertyExists(VI_GDT_PR_MEASURE_IRANGE))
    {
        SetPropertyValueFloatM1D (VI_GDT_PR_MEASURE_IRANGE, pins, VI.GetMeasureIRange(pins));
    }
}

void VIS72_VI_GDT_Instrument::GetProperties_Waveform (const UTL::PinML& pins)
{
    const int npins = pins.GetNumPins();
    
    if(PropertyExists(VI_GDT_PR_WAVEFORM_NAME))
    {
        for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
        {
            for (int pIdx = 0; pIdx < npins; pIdx++)
            {
                LoadEnums(VI_GDT_PR_WAVEFORM_NAME, VI.GetWaveformNames(pins[pIdx]));
            }
        }
    }
}

void VIS72_VI_GDT_Instrument::GetProperties_Trigger (const UTL::PinML& pins)
{
    const int npins = pins.GetNumPins();
    
    if (PropertyExists(VI_GDT_PR_SRC_TRIG_START_STATE))
    {
        ConnectStateM1D state = VI.GetSourceTriggerConnectState(pins, VI_TRIGGER_START);
        for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
        {
            for (int pIdx = 0; pIdx < npins; pIdx++)
            {
                if(CONNECT_ON == state[*siter][pIdx])
                {
                    SetPropertyValueBoolS (VI_GDT_PR_SRC_TRIG_START_STATE, pIdx, *siter, 1);
                }
                else
                {
                    SetPropertyValueBoolS (VI_GDT_PR_SRC_TRIG_START_STATE, pIdx, *siter, 0);
                }
            }
        }
    }

    if (PropertyExists(VI_GDT_PR_SRC_TRIG_STEP_STATE))
    {
        ConnectStateM1D state = VI.GetSourceTriggerConnectState(pins, VI_TRIGGER_STEP);
        for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
        {
            for (int pIdx = 0; pIdx < npins; pIdx++)
            {
                if(CONNECT_ON == state[*siter][pIdx])
                {
                    SetPropertyValueBoolS (VI_GDT_PR_SRC_TRIG_STEP_STATE, pIdx, *siter, 1);
                }
                else
                {
                    SetPropertyValueBoolS (VI_GDT_PR_SRC_TRIG_STEP_STATE, pIdx, *siter, 0);
                }
            }
        }
    }

    if (PropertyExists(VI_GDT_PR_MEAS_TRIG_START_STATE))
    {
        ConnectStateM1D state = VI.GetMeasureTriggerConnectState(pins, VI_TRIGGER_START);
        for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
        {
            for (int pIdx = 0; pIdx < npins; pIdx++)
            {
                if(CONNECT_ON == state[*siter][pIdx])
                {
                    SetPropertyValueBoolS (VI_GDT_PR_MEAS_TRIG_START_STATE, pIdx, *siter, 1);
                }
                else
                {
                    SetPropertyValueBoolS (VI_GDT_PR_MEAS_TRIG_START_STATE, pIdx, *siter, 0);
                }
            }
        }
    }

    if (PropertyExists(VI_GDT_PR_MEAS_TRIG_STEP_STATE))
    {
        ConnectStateM1D state = VI.GetMeasureTriggerConnectState(pins, VI_TRIGGER_STEP);
        for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
        {
            for (int pIdx = 0; pIdx < npins; pIdx++)
            {
                if(CONNECT_ON == state[*siter][pIdx])
                {
                    SetPropertyValueBoolS (VI_GDT_PR_MEAS_TRIG_STEP_STATE, pIdx, *siter, 1);
                }
                else
                {
                    SetPropertyValueBoolS (VI_GDT_PR_MEAS_TRIG_STEP_STATE, pIdx, *siter, 0);
                }
            }
        }
    }

    if (PropertyExists(VI_GDT_PR_SRC_TRIG_START_SYNCREF))
    {
        SetPropertyValueStringM1D (VI_GDT_PR_SRC_TRIG_START_SYNCREF, pins, VI.GetSourceTriggerSyncRef(pins, VI_TRIGGER_START));
    }

    if (PropertyExists(VI_GDT_PR_SRC_TRIG_STEP_SYNCREF))
    {
        SetPropertyValueStringM1D (VI_GDT_PR_SRC_TRIG_STEP_SYNCREF, pins, VI.GetSourceTriggerSyncRef(pins, VI_TRIGGER_STEP));
    }

    if (PropertyExists(VI_GDT_PR_MEAS_TRIG_START_SYNCREF))
    {
        SetPropertyValueStringM1D (VI_GDT_PR_MEAS_TRIG_START_SYNCREF, pins, VI.GetMeasureTriggerSyncRef(pins, VI_TRIGGER_START));
    }

    if (PropertyExists(VI_GDT_PR_MEAS_TRIG_STEP_SYNCREF))
    {
        SetPropertyValueStringM1D (VI_GDT_PR_MEAS_TRIG_STEP_SYNCREF, pins, VI.GetMeasureTriggerSyncRef(pins, VI_TRIGGER_STEP));
    }
}

void VIS72_VI_GDT_Instrument::CheckProperties(const UTL::PinM&  pin)
{
}

void VIS72_VI_GDT_Instrument::ApplyProperties(const UTL::PinM&  pin)
{
    ApplyProperties_Force(pin);
    ApplyProperties_Measure(pin);
    ApplyProperties_Waveform(pin);
    ApplyProperties_Trigger(pin);
    // Do connections last
    ApplyProperties_Connection(pin);
}

void VIS72_VI_GDT_Instrument::ApplyProperties_Connection (const UTL::PinM&  pin)
{
    if (PropertyExists(VI_GDT_PR_CONNECT_MODE_HS) && PropertyExists(VI_GDT_PR_CONNECT_PATH) &&
            (PropertyHasNewValue(VI_GDT_PR_CONNECT_MODE_HS, pin) || PropertyHasNewValue(VI_GDT_PR_CONNECT_PATH, pin)))
    {
        const int cPath = GetPropertyValueIntS(VI_GDT_PR_CONNECT_PATH, pin);
        if(VI_DISCONNECTED == cPath)
        {
            UTL_GDT_SYNTAX1(VI.Disconnect, pin);
        }
        else
        {
            const int cMode = GetPropertyValueIntS(VI_GDT_PR_CONNECT_MODE_HS, pin);
            UTL_GDT_SYNTAX3(VI.Connect, pin, VI_TO_DUT, static_cast<VI_CONNECT_MODE>(cMode));
        }
    }

    if (PropertyExists(VI_GDT_PR_CONNECT_MODE_LS) && PropertyHasNewValue(VI_GDT_PR_CONNECT_MODE_LS, pin))
    {
        const int cMode = GetPropertyValueIntS(VI_GDT_PR_CONNECT_MODE_LS, pin);
        UTL_GDT_SYNTAX2(VI.ConnectDZ, pin, static_cast<VI_CONNECT_MODE>(cMode));
    }

    if (PropertyExists (VI_GDT_PR_GATE_STATE) && PropertyHasNewValue(VI_GDT_PR_GATE_STATE, pin))
    {
        const int gState = GetPropertyValueIntS(VI_GDT_PR_GATE_STATE, pin);
        UTL_GDT_SYNTAX2(VI.Gate, pin, static_cast<VI_GATE_STATE>(gState));
    }

    if (PropertyExists (VI_GDT_PR_COMP_BW_TYPE) && PropertyExists (VI_GDT_PR_COMP_BW_CLOAD) &&
            (PropertyHasNewValue(VI_GDT_PR_COMP_BW_TYPE, pin) || PropertyHasNewValue(VI_GDT_PR_COMP_BW_CLOAD, pin)))
    {
        const int cType = GetPropertyValueIntS(VI_GDT_PR_COMP_BW_TYPE, pin);
        const double cLoad = GetPropertyValueFloatS(VI_GDT_PR_COMP_BW_CLOAD, pin);
        UTL_GDT_SYNTAX3(VI.SetBandwidthV, pin, static_cast<VI_COMPENSATION_TYPE>(cType), cLoad);
    }
}

void VIS72_VI_GDT_Instrument::ApplyProperties_Force (const UTL::PinM&  pin)
{
    if (    PropertyExists(VI_GDT_PR_FORCE_TYPE)    &&
            PropertyExists(VI_GDT_PR_VFORCE)        &&
            PropertyExists(VI_GDT_PR_VFORCE_RANGE)  &&
            PropertyExists(VI_GDT_PR_ICLAMP_MAX)    &&
            PropertyExists(VI_GDT_PR_ICLAMP_MIN)    &&
            PropertyExists(VI_GDT_PR_IFORCE)        &&
            PropertyExists(VI_GDT_PR_IFORCE_RANGE))
    {
        const int fType = GetPropertyValueIntS(VI_GDT_PR_FORCE_TYPE, pin);

        const bool forceFV      = PropertyHasNewValue(VI_GDT_PR_FORCE_TYPE, pin) && (VI_FORCE_V == fType);
        const bool forceFI      = PropertyHasNewValue(VI_GDT_PR_FORCE_TYPE, pin) && (VI_FORCE_I == fType);
        const bool newFVvalue   = PropertyHasNewValue(VI_GDT_PR_VFORCE, pin);
        const bool newFVrange   = PropertyHasNewValue(VI_GDT_PR_VFORCE_RANGE, pin);
        const bool newICmax     = PropertyHasNewValue(VI_GDT_PR_ICLAMP_MAX, pin);
        const bool newICmin     = PropertyHasNewValue(VI_GDT_PR_ICLAMP_MIN, pin);
        const bool newFIvalue   = PropertyHasNewValue(VI_GDT_PR_IFORCE, pin);
        const bool newFIrange   = PropertyHasNewValue(VI_GDT_PR_IFORCE_RANGE, pin);

        if(forceFV || newFVvalue || newFVrange)
        {
            if(!forceFV && (VI_FORCE_V != fType))
            {
                std::stringstream s;
                utl_IPinML _pin(UTL_GetInternalPinML(PinML(pin)));
                s << VIS72_VI_SUPPORT::GetHardwareTypeName(_pin) << ": [GDT] Please switch Force Type to VI_FORCE_V before changing the ForceV value or range";
                UTL_ReportError(
                        UTL_ERR_INVALID_CONTEXT,
                        s.str().c_str(),
                        pin,
                        NO_SITES,
                        VIForceTypeS(fType),
                        __FILE__,
                        __LINE__);
            }
            else
            {
                double vforce = GetPropertyValueFloatS(VI_GDT_PR_VFORCE, pin);
                double vrange = GetPropertyValueFloatS(VI_GDT_PR_VFORCE_RANGE, pin);

                if(newICmax || newICmin)
                {
                    double icmax = GetPropertyValueFloatS(VI_GDT_PR_ICLAMP_MAX, pin);
                    double icmin = GetPropertyValueFloatS(VI_GDT_PR_ICLAMP_MIN, pin);
                    UTL_GDT_SYNTAX6(VI.Force, pin, VI_FORCE_V, vforce, vrange, icmax, icmin);
                }
                else
                {
                    UTL_GDT_SYNTAX3(VI.ForceV, pin, vforce, vrange);
                }
            }
        }
        else
        {
            if(newICmax || newICmin)
            {
                double icmax = GetPropertyValueFloatS(VI_GDT_PR_ICLAMP_MAX, pin);
                double icmin = GetPropertyValueFloatS(VI_GDT_PR_ICLAMP_MIN, pin);
                UTL_GDT_SYNTAX3(VI.SetClampsI, pin, icmax, icmin);
            }
        }

        if(forceFI || newFIvalue || newFIrange)
        {
            if(!forceFI && (VI_FORCE_I != fType))
            {
                std::stringstream s;
                utl_IPinML _pin(UTL_GetInternalPinML(PinML(pin)));
                s << VIS72_VI_SUPPORT::GetHardwareTypeName(_pin) << ": [GDT] Please switch Force Type to VI_FORCE_I before changing the ForceI value or range";
                UTL_ReportError(
                        UTL_ERR_INVALID_CONTEXT,
                        s.str().c_str(),
                        pin,
                        NO_SITES,
                        VIForceTypeS(fType),
                        __FILE__,
                        __LINE__);
            }
            else
            {
                double iforce = GetPropertyValueFloatS(VI_GDT_PR_IFORCE, pin);
                double irange = GetPropertyValueFloatS(VI_GDT_PR_IFORCE_RANGE, pin);
                UTL_GDT_SYNTAX3(VI.ForceI, pin, iforce, irange);
            }
        }
    }
}

void VIS72_VI_GDT_Instrument::ApplyProperties_Measure (const UTL::PinM&  pin)
{
    if (PropertyExists(VI_GDT_PR_MEASURE_TYPE) && PropertyHasNewValue(VI_GDT_PR_MEASURE_TYPE, pin))
    {
        assert(NULL != PrMeasureType);
        VIMeasureTypeM1D mType(1);
        mType = static_cast<VI_MEASURE_TYPE>(GetPropertyValueIntS(VI_GDT_PR_MEASURE_TYPE, pin));
        // only exception, set the measure type directly in the property since there is no language call to do this otherwise
        PrMeasureType->SetCache(UTL_GetInternalPinML(pin), mType);
        
        measure_type_change = true;
    }

    if (PropertyExists(VI_GDT_PR_ACCURACY) && PropertyHasNewValue(VI_GDT_PR_ACCURACY, pin))
    {
        const int aMode = GetPropertyValueIntS(VI_GDT_PR_ACCURACY, pin);
        UTL_GDT_SYNTAX2(VI.SetAccuracy, pin, static_cast<VI_ACCURACY_MODE>(aMode));
    }

    if (PropertyExists(VI_GDT_PR_MEASURE_IRANGE) && PropertyHasNewValue(VI_GDT_PR_MEASURE_IRANGE, pin))
    {
        const double iRange = GetPropertyValueFloatS(VI_GDT_PR_MEASURE_IRANGE, pin);
        UTL_GDT_SYNTAX2(VI.SetMeasureIRange, pin, iRange);
    }

    if (PropertyExists(VI_GDT_PR_MEASURE_VRANGE) && PropertyHasNewValue(VI_GDT_PR_MEASURE_VRANGE, pin))
    {
        const double vRange = GetPropertyValueFloatS(VI_GDT_PR_MEASURE_VRANGE, pin);
        UTL_GDT_SYNTAX2(VI.SetMeasureVRange, pin, vRange);
    }

    if (PropertyExists(VIS72_VI_GDT_PR_AVERAGE_COUNT) && PropertyHasNewValue(VIS72_VI_GDT_PR_AVERAGE_COUNT, pin))
    {
        const unsigned int avgCount = GetPropertyValueUnsignedS(VIS72_VI_GDT_PR_AVERAGE_COUNT, pin);
        UTL_GDT_SYNTAX2(VI.SetSamplesAverageCount, pin, avgCount);
    }

    if (PropertyExists(VI_GDT_PR_MEASURE_DELAY) && PropertyHasNewValue(VI_GDT_PR_MEASURE_DELAY, pin))
    {
        const double mDelay = GetPropertyValueFloatS(VI_GDT_PR_MEASURE_DELAY, pin);
        UTL_GDT_SYNTAX2(VI.SetMeasureDelay, pin, mDelay);
    }

    if (PropertyExists(VI_GDT_PR_MEASURE_SAMPLES) && PropertyHasNewValue(VI_GDT_PR_MEASURE_SAMPLES, pin))
    {
        const int mSamples = GetPropertyValueUnsignedS(VI_GDT_PR_MEASURE_SAMPLES, pin);
        UTL_GDT_SYNTAX2(VI.SetMeasureSamples, pin, mSamples);
    }

    if (PropertyExists(VI_GDT_PR_MEASURE_METHOD) && PropertyHasNewValue(VI_GDT_PR_MEASURE_METHOD, pin))
    {
        const int mMethod = GetPropertyValueIntS(VI_GDT_PR_MEASURE_METHOD, pin);
        UTL_GDT_SYNTAX1(VI.SetMeasureMethod, static_cast<MEASURE_METHOD>(mMethod));
    }
}

void VIS72_VI_GDT_Instrument::ApplyProperties_Waveform (const UTL::PinM&  pin)
{
    if (PropertyExists(VI_GDT_PR_WAVEFORM_NAME) && PropertyHasNewValue(VI_GDT_PR_WAVEFORM_NAME, pin))
    {
        StringS wfName = GetPropertyValueStringS(VI_GDT_PR_WAVEFORM_NAME, pin);
        VI.LoadWaveform(wfName);
        VI.SelectWaveform(wfName, pin);
    }
}

void VIS72_VI_GDT_Instrument::ApplyProperties_Trigger (const UTL::PinM&  pin)
{
    if (PropertyExists(VI_GDT_PR_SRC_TRIG_START_STATE) && PropertyExists(VI_GDT_PR_SRC_TRIG_START_SYNCREF) &&
            (PropertyHasNewValue(VI_GDT_PR_SRC_TRIG_START_STATE, pin) || PropertyHasNewValue(VI_GDT_PR_SRC_TRIG_START_SYNCREF, pin)))
    {
        const bool tSrcState = GetPropertyValueBoolS(VI_GDT_PR_SRC_TRIG_START_STATE, pin);
        const StringS tSrcSynRef = GetPropertyValueStringS(VI_GDT_PR_SRC_TRIG_START_SYNCREF, pin);
        const bool empty_syncref = (1 > tSrcSynRef.Length());
        
        if(tSrcState && PropertyHasNewValue(VI_GDT_PR_SRC_TRIG_START_STATE, pin) && empty_syncref)
        {
            std::stringstream s;
            utl_IPinML _pin(UTL_GetInternalPinML(PinML(pin)));
            s << VIS72_VI_SUPPORT::GetHardwareTypeName(_pin) << ": [GDT] Please enter a valid SyncRef name first.";
            UTL_ReportError(
                        UTL_ERR_INVALID_CONTEXT,
                        s.str().c_str(),
                        pin,
                        NO_SITES,
                        UTL_VOID,
                        __FILE__,
                        __LINE__);
        }
        
        if(!empty_syncref && (tSrcState || PropertyHasNewValue(VI_GDT_PR_SRC_TRIG_START_SYNCREF, pin)))
        {
            UTL_GDT_SYNTAX3(VI.ConnectSourceTrigger, pin, VI_TRIGGER_START, tSrcSynRef);
        }
        else
        {
            UTL_GDT_SYNTAX2(VI.DisconnectSourceTrigger, pin, VI_TRIGGER_START);
        }
    }

    if (PropertyExists(VI_GDT_PR_SRC_TRIG_STEP_STATE) && PropertyExists(VI_GDT_PR_SRC_TRIG_STEP_SYNCREF) &&
            (PropertyHasNewValue(VI_GDT_PR_SRC_TRIG_STEP_STATE, pin) || PropertyHasNewValue(VI_GDT_PR_SRC_TRIG_STEP_SYNCREF, pin)))
    {
        const bool tSrcState = GetPropertyValueBoolS(VI_GDT_PR_SRC_TRIG_STEP_STATE, pin);
        const StringS tSrcSynRef = GetPropertyValueStringS(VI_GDT_PR_SRC_TRIG_STEP_SYNCREF, pin);
        const bool empty_syncref = (1 > tSrcSynRef.Length());
        
        if(tSrcState && PropertyHasNewValue(VI_GDT_PR_SRC_TRIG_STEP_STATE, pin) && empty_syncref)
        {
            std::stringstream s;
            utl_IPinML _pin(UTL_GetInternalPinML(PinML(pin)));
            s << VIS72_VI_SUPPORT::GetHardwareTypeName(_pin) << ": [GDT] Please enter a valid SyncRef name first.";
            UTL_ReportError(
                        UTL_ERR_INVALID_CONTEXT,
                        s.str().c_str(),
                        pin,
                        NO_SITES,
                        UTL_VOID,
                        __FILE__,
                        __LINE__);
        }
        
        if(!empty_syncref && (tSrcState || PropertyHasNewValue(VI_GDT_PR_SRC_TRIG_STEP_SYNCREF, pin)))
        {
            UTL_GDT_SYNTAX3(VI.ConnectSourceTrigger, pin, VI_TRIGGER_STEP, tSrcSynRef);
        }
        else
        {
            UTL_GDT_SYNTAX2(VI.DisconnectSourceTrigger, pin, VI_TRIGGER_STEP);
        }
    }

    if (PropertyExists(VI_GDT_PR_MEAS_TRIG_START_STATE) && PropertyExists(VI_GDT_PR_MEAS_TRIG_START_SYNCREF) &&
            (PropertyHasNewValue(VI_GDT_PR_MEAS_TRIG_START_STATE, pin) || PropertyHasNewValue(VI_GDT_PR_MEAS_TRIG_START_SYNCREF, pin)))
    {
        const bool tMeasState = GetPropertyValueBoolS(VI_GDT_PR_MEAS_TRIG_START_STATE, pin);
        const StringS tMeasSynRef = GetPropertyValueStringS(VI_GDT_PR_MEAS_TRIG_START_SYNCREF, pin);
        const bool empty_syncref = (1 > tMeasSynRef.Length());
        
        if(tMeasState && PropertyHasNewValue(VI_GDT_PR_MEAS_TRIG_START_STATE, pin) && empty_syncref)
        {
            std::stringstream s;
            utl_IPinML _pin(UTL_GetInternalPinML(PinML(pin)));
            s << VIS72_VI_SUPPORT::GetHardwareTypeName(_pin) << ": [GDT] Please enter a valid SyncRef name first.";
            UTL_ReportError(
                        UTL_ERR_INVALID_CONTEXT,
                        s.str().c_str(),
                        pin,
                        NO_SITES,
                        UTL_VOID,
                        __FILE__,
                        __LINE__);
        }
        
        if(!empty_syncref && (tMeasState || PropertyHasNewValue(VI_GDT_PR_MEAS_TRIG_START_SYNCREF, pin)))
        {
            UTL_GDT_SYNTAX3(VI.ConnectMeasureTrigger, pin, VI_TRIGGER_START, tMeasSynRef);
        }
        else
        {
            UTL_GDT_SYNTAX2(VI.DisconnectMeasureTrigger, pin, VI_TRIGGER_START);
        }
    }

    if (PropertyExists(VI_GDT_PR_MEAS_TRIG_STEP_STATE) && PropertyExists(VI_GDT_PR_MEAS_TRIG_STEP_SYNCREF) &&
            (PropertyHasNewValue(VI_GDT_PR_MEAS_TRIG_STEP_STATE, pin) || PropertyHasNewValue(VI_GDT_PR_MEAS_TRIG_STEP_SYNCREF, pin)))
    {
        const bool tMeasState = GetPropertyValueBoolS(VI_GDT_PR_MEAS_TRIG_STEP_STATE, pin);
        const StringS tMeasSynRef = GetPropertyValueStringS(VI_GDT_PR_MEAS_TRIG_STEP_SYNCREF, pin);
        const bool empty_syncref = (1 > tMeasSynRef.Length());
        
        if(tMeasState && PropertyHasNewValue(VI_GDT_PR_MEAS_TRIG_STEP_STATE, pin) && empty_syncref)
        {
            std::stringstream s;
            utl_IPinML _pin(UTL_GetInternalPinML(PinML(pin)));
            s << VIS72_VI_SUPPORT::GetHardwareTypeName(_pin) << ": [GDT] Please enter a valid SyncRef name first.";
            UTL_ReportError(
                        UTL_ERR_INVALID_CONTEXT,
                        s.str().c_str(),
                        pin,
                        NO_SITES,
                        UTL_VOID,
                        __FILE__,
                        __LINE__);
        }
        
        if(!empty_syncref && (tMeasState || PropertyHasNewValue(VI_GDT_PR_MEAS_TRIG_STEP_SYNCREF, pin)))
        {
            UTL_GDT_SYNTAX3(VI.ConnectMeasureTrigger, pin, VI_TRIGGER_STEP, tMeasSynRef);
        }
        else
        {
            UTL_GDT_SYNTAX2(VI.DisconnectMeasureTrigger, pin, VI_TRIGGER_STEP);
        }
    }
}

void VIS72_VI_GDT_Instrument::DoOperation(const UTL::PinML& pins, int operationId)
{
    const int npins = pins.GetNumPins();
    switch(operationId)
    {
        case VI_GDT_OP_INITIALIZE:
        {
            VI.Initialize(pins);
            break;
        }
        case VI_GDT_OP_MEASURE_INITIALIZE:
        {
            VI.InitializeMeasure(pins);
            break;
        }
        case VI_GDT_OP_MEASURE_CLEAR:
        {
            VI.ClearMeasurements(pins);
            break;
        }
        case VI_GDT_OP_MEASURE:
        {
            const IntM1D mType = GetPropertyValueIntM1D(VI_GDT_PR_MEASURE_TYPE, pins);
            const FloatM1D simValue = GetPropertyValueFloatM1D(VI_GDT_PR_MEASURE_SIMULATED_VALUE, pins);
            FloatM1D results(npins);

            if(mType.AllNotEqual(VI_MEASURE_V))
            {
                UTL_GDT_SYNTAX3(VI.MeasureIAverage, pins, results, simValue);
            }
            else
            {
                UTL_GDT_SYNTAX3(VI.MeasureVAverage, pins, results, simValue);
            }
            
            if(PropertyExists(VI_GDT_PR_MEASURE_VALUE))
            {
                SetPropertyValueFloatM1D(VI_GDT_PR_MEASURE_VALUE, pins, results);
            }

            break;
        }
        case VI_GDT_OP_MEASURE_START:
        {
            const IntM1D mType = GetPropertyValueIntM1D(VI_GDT_PR_MEASURE_TYPE, pins);

            if(mType.AllNotEqual(VI_MEASURE_V))
            {
                UTL_GDT_SYNTAX3(VI.StartMeasure, pins, VI_MEASURE_I, VI_MEASURE_AVERAGE);
            }
            else
            {
                UTL_GDT_SYNTAX3(VI.StartMeasure, pins, VI_MEASURE_V, VI_MEASURE_AVERAGE);
            }

            break;
        }
        case VI_GDT_OP_MEASURE_READ_AVE:
        {
            const FloatM1D simValue = GetPropertyValueFloatM1D(VI_GDT_PR_MEASURE_SIMULATED_VALUE, pins);
            FloatM1D results(npins);

            VI.ReadMeasureAverage(pins, results, simValue);

            if(PropertyExists(VI_GDT_PR_MEASURE_VALUE))
            {
                SetPropertyValueFloatM1D(VI_GDT_PR_MEASURE_VALUE, pins, results);
            }

            break;
        }
        case VI_GDT_OP_WAVEFORM_START:
        {
            for(PinMLIter piniter = pins.Begin(); !piniter.End(); ++piniter)
            {
                const StringS wfName = GetPropertyValueStringS(VI_GDT_PR_WAVEFORM_NAME, *piniter);
            }
            VI.PrepareWaveform();
            VI.StartWaveform(pins);
            break;
        }
        case VI_GDT_OP_WAVEFORM_STOP:
        {
            VI.StopWaveform(pins);
            break;
        }
        default:
            break;
    }

}

int VIS72_VI_GDT_Instrument::Initialize(void)
{
    // Register properties (controls):

    // connection
    RegisterProperty (VI_GDT_PR_CONNECT_PATH,
        new UTL_GDT_PROPERTY ("Connect Path", GDT_PROPERTY_TYPE_ENUM,
                              NULL, true, "DUT connection path"));

    RegisterProperty (VI_GDT_PR_CONNECT_MODE_HS,
        new UTL_GDT_PROPERTY ("Connect Mode HS", GDT_PROPERTY_TYPE_ENUM,
                              NULL, true, "DUT connection mode"));

    RegisterProperty (VI_GDT_PR_CONNECT_MODE_LS,
        new UTL_GDT_PROPERTY ("Connect Mode LS", GDT_PROPERTY_TYPE_ENUM,
                              NULL, true, "DUT DZ connection mode"));

    RegisterProperty (VI_GDT_PR_GATE_STATE,
        new UTL_GDT_PROPERTY ("Gate State", GDT_PROPERTY_TYPE_ENUM,
                              NULL, true, "On, Off LoZ, or Off HiZ"));

    RegisterProperty (VI_GDT_PR_COMP_BW_TYPE,
        new UTL_GDT_PROPERTY ("Compensation", GDT_PROPERTY_TYPE_ENUM,
                              NULL, true, "Compensation Type"));

    RegisterProperty (VI_GDT_PR_COMP_BW_CLOAD,
        new UTL_GDT_PROPERTY ("Load Capacitance", GDT_PROPERTY_TYPE_DOUBLE,
                              NULL, true, "DUT Load Capacitance"));

    // Force
    RegisterProperty (VI_GDT_PR_FORCE_TYPE,
        new UTL_GDT_PROPERTY ("Force Type", GDT_PROPERTY_TYPE_ENUM,
                              NULL, true, "Voltage or Current Force"));

    RegisterProperty (VI_GDT_PR_VFORCE,
        new UTL_GDT_PROPERTY ("VForce", GDT_PROPERTY_TYPE_DOUBLE,
                              "V", true, "Voltage Force value"));

    RegisterProperty (VI_GDT_PR_VFORCE_RANGE,
        new UTL_GDT_PROPERTY ("VForce Range", GDT_PROPERTY_TYPE_DOUBLE,
                              "V", true, "Voltage Force range"));

    RegisterProperty (VI_GDT_PR_ICLAMP_MAX,
        new UTL_GDT_PROPERTY ("Maximum I Clamp", GDT_PROPERTY_TYPE_DOUBLE,
                              "A", true, "Maximum Current Clamp (FV mode only)"));

    RegisterProperty (VI_GDT_PR_ICLAMP_MIN,
        new UTL_GDT_PROPERTY ("Minimum I Clamp", GDT_PROPERTY_TYPE_DOUBLE,
                              "A", true, "Minimum Current Clamp (FV mode only)"));

    RegisterProperty (VI_GDT_PR_IFORCE,
        new UTL_GDT_PROPERTY ("IForce", GDT_PROPERTY_TYPE_DOUBLE,
                              "A", true, "Current Force value"));

    RegisterProperty (VI_GDT_PR_IFORCE_RANGE,
        new UTL_GDT_PROPERTY ("IForce Range", GDT_PROPERTY_TYPE_DOUBLE,
                              "A", true, "Current Force range"));

    // Measure
    RegisterProperty (VI_GDT_PR_MEASURE_TYPE,
        new UTL_GDT_PROPERTY ("Measure Type", GDT_PROPERTY_TYPE_ENUM,
                              NULL, true, "Type of next measurement"));
    
    RegisterProperty (VI_GDT_PR_LAST_MEASURE_TYPE,
        new UTL_GDT_PROPERTY ("Last Measure Type", GDT_PROPERTY_TYPE_ENUM,
                              NULL, false, "Type of last measurement" ));

    RegisterProperty (VI_GDT_PR_MEASURE_VALUE,
        PrGDT_MeasureResult = 
            new UTL_GDT_PROPERTY ("Measurement", GDT_PROPERTY_TYPE_DOUBLE,
                              "V", false, "Measured value"));

    RegisterProperty (VI_GDT_PR_MEASURE_COUNT,
        new UTL_GDT_PROPERTY ("Measure Count", GDT_PROPERTY_TYPE_UINT,
                              NULL, false, "Number of measured samples in the FIFO"));

    RegisterProperty (VI_GDT_PR_ACCURACY,
        new UTL_GDT_PROPERTY ("Accuracy Mode", GDT_PROPERTY_TYPE_ENUM,
                              NULL, true, "Low Accuracy (ADC) or High Accuracy (PVM)"));

    RegisterProperty (VI_GDT_PR_MEASURE_VRANGE,
        new UTL_GDT_PROPERTY ("Measure Vrange", GDT_PROPERTY_TYPE_DOUBLE,
                              "V", true, "Voltage Measure range"));

    RegisterProperty (VI_GDT_PR_MEASURE_IRANGE,
        new UTL_GDT_PROPERTY ("Measure Irange", GDT_PROPERTY_TYPE_DOUBLE,
                              "A", true, "Current Measure range"));

    RegisterProperty (VIS72_VI_GDT_PR_AVERAGE_COUNT,
        new UTL_GDT_PROPERTY ("Measure Average Count", GDT_PROPERTY_TYPE_UINT,
                              NULL, true, "Measure Average Count"));

    RegisterProperty (VI_GDT_PR_MEASURE_DELAY,
        new UTL_GDT_PROPERTY ("Measure Delay", GDT_PROPERTY_TYPE_DOUBLE,
                              "s", true, "Measure Delay"));

    RegisterProperty (VI_GDT_PR_MEASURE_SAMPLES,
        new UTL_GDT_PROPERTY ("Measure Samples", GDT_PROPERTY_TYPE_UINT,
                              NULL, true, "Measure Samples"));

    RegisterProperty (VI_GDT_PR_MEASURE_METHOD,
        new UTL_GDT_PROPERTY ("Measure Method", GDT_PROPERTY_TYPE_ENUM,
                              NULL, true, "Measure Method"));

    RegisterProperty (VI_GDT_PR_MEASURE_SIMULATED_VALUE,
        new UTL_GDT_PROPERTY ("Simulated Value", GDT_PROPERTY_TYPE_DOUBLE,
                              NULL, true, "Simulated Value"));

    // Trigger
    RegisterProperty (VI_GDT_PR_SRC_TRIG_START_STATE,
        new UTL_GDT_PROPERTY ("Start Source Trig State", GDT_PROPERTY_TYPE_BOOLEAN,
                              NULL, true, "Start Source Trig State"));

    RegisterProperty (VI_GDT_PR_SRC_TRIG_STEP_STATE,
        new UTL_GDT_PROPERTY ("Step Source Trig State", GDT_PROPERTY_TYPE_BOOLEAN,
                              NULL, true, "Step Source Trig State"));

    RegisterProperty (VI_GDT_PR_MEAS_TRIG_START_STATE,
        new UTL_GDT_PROPERTY ("Start Measure Trig State", GDT_PROPERTY_TYPE_BOOLEAN,
                              NULL, true, "Start Measure Trig State"));

    RegisterProperty (VI_GDT_PR_MEAS_TRIG_STEP_STATE,
        new UTL_GDT_PROPERTY ("Step Measure Trig State", GDT_PROPERTY_TYPE_BOOLEAN,
                              NULL, true, "Step Measure Trig State"));

    RegisterProperty (VI_GDT_PR_SRC_TRIG_START_SYNCREF,
        new UTL_GDT_PROPERTY ("Start Source Trig SyncRef", GDT_PROPERTY_TYPE_STRING,
                              NULL, true, "Start Source Trig SyncRef"));

    RegisterProperty (VI_GDT_PR_SRC_TRIG_STEP_SYNCREF,
        new UTL_GDT_PROPERTY ("Step Source Trig SyncRef", GDT_PROPERTY_TYPE_STRING,
                              NULL, true, "Step Source Trig SyncRef"));

    RegisterProperty (VI_GDT_PR_MEAS_TRIG_START_SYNCREF,
        new UTL_GDT_PROPERTY ("Start Measure Trig SyncRef", GDT_PROPERTY_TYPE_STRING,
                              NULL, true, "Start Measure Trig SyncRef"));

    RegisterProperty (VI_GDT_PR_MEAS_TRIG_STEP_SYNCREF,
        new UTL_GDT_PROPERTY ("Step Measure Trig SyncRef", GDT_PROPERTY_TYPE_STRING,
                              NULL, true, "Step Measure Trig SyncRef"));

    // Misc
    RegisterProperty (VI_GDT_PR_WAVEFORM_NAME,
        new UTL_GDT_PROPERTY ("Waveform Name", GDT_PROPERTY_TYPE_ENUM,
                              NULL, true, "Waveform selection"));

    RegisterProperty (VIS72_VI_GDT_PR_BOARD_TEMP,
        new UTL_GDT_PROPERTY ("Board Temperature", GDT_PROPERTY_TYPE_STRING,
                              NULL, false, "Board Temperature"));

    // Alarms
    RegisterProperty (VI_GDT_PR_ALARM_CLAMP,
        new UTL_GDT_PROPERTY ("LedClamp", GDT_PROPERTY_TYPE_BOOLEAN,
                              NULL, false, "Clamp Alarm - IClamp in VF mode or VClamp in IF mode"));

    RegisterProperty (VI_GDT_PR_ALARM_GATE,
        new UTL_GDT_PROPERTY ("LedGate", GDT_PROPERTY_TYPE_BOOLEAN,
                              NULL, false, "Gate Alarm - Gate has been turned off in HiZ mode"));

    RegisterProperty (VI_GDT_PR_ALARM_OVER_TEMP,
        new UTL_GDT_PROPERTY ("LedTemp", GDT_PROPERTY_TYPE_BOOLEAN,
                              NULL, false, "Temperature Alarm - Instrument switched off"));

    // Relays
    RegisterProperty (VI_GDT_PR_CONNECT_DUT_FORCE_RELAY,
        new UTL_GDT_PROPERTY ("Force Relay", GDT_PROPERTY_TYPE_BOOLEAN,
                              NULL, false, "Force Relay (FI mode only)"));

    RegisterProperty (VI_GDT_PR_CONNECT_LOCAL_SENSE_RELAY,
        new UTL_GDT_PROPERTY ("Local Sense", GDT_PROPERTY_TYPE_BOOLEAN,
                              NULL, false, "Local Sense switch"));

    RegisterProperty (VI_GDT_PR_CONNECT_DZ_RELAY,
        new UTL_GDT_PROPERTY ("Local Ground Sense", GDT_PROPERTY_TYPE_BOOLEAN,
                              NULL, false, "Local DGS switch"));

    RegisterProperty (VI_GDT_PR_CONNECT_ABUS_FORCE_RELAY,
        new UTL_GDT_PROPERTY ("Calibration Force", GDT_PROPERTY_TYPE_BOOLEAN,
                              NULL, false, "Calibration Force relay"));

    RegisterProperty (VI_GDT_PR_CONNECT_ABUS_SENSE_RELAY,
        new UTL_GDT_PROPERTY ("Calibration Sense", GDT_PROPERTY_TYPE_BOOLEAN,
                              NULL, false, "Calibration Sense switch"));

    RegisterProperty (VI_GDT_PR_CONNECT_DUT_HIGH_SENSE_RELAY,
        new UTL_GDT_PROPERTY ("LB_relay", GDT_PROPERTY_TYPE_BOOLEAN,
                              NULL, false, "Loopback Relay"));

    RegisterProperty (VIS72_VI_GDT_PR_CBIT_RELAY,
        new UTL_GDT_PROPERTY ("CBIT Relay", GDT_PROPERTY_TYPE_BOOLEAN,
                              NULL, false, "CBIT switch"));

    RegisterProperty (VI_GDT_PR_ICLAMP_MAX_RELAY,
        new UTL_GDT_PROPERTY ("IClamp_Relay", GDT_PROPERTY_TYPE_BOOLEAN,
                              NULL, false, NULL));

    RegisterProperty (VI_GDT_PR_VFORCE_RELAY,
        new UTL_GDT_PROPERTY ("VForce Relay", GDT_PROPERTY_TYPE_BOOLEAN,
                              NULL, false, NULL));

    RegisterProperty (VI_GDT_PR_IFORCE_RELAY,
        new UTL_GDT_PROPERTY ("IForce Relay", GDT_PROPERTY_TYPE_BOOLEAN,
                              NULL, false, NULL));

    RegisterProperty (VI_GDT_PR_MEASURE_VRELAY,
        new UTL_GDT_PROPERTY ("VMeasure Relay", GDT_PROPERTY_TYPE_BOOLEAN,
                              NULL, false, NULL));

    RegisterProperty (VI_GDT_PR_MEASURE_IRELAY,
        new UTL_GDT_PROPERTY ("IMeasure Relay", GDT_PROPERTY_TYPE_BOOLEAN,
                              NULL, false, NULL));

    // Operations
    RegisterOperation(VI_GDT_OP_INITIALIZE,
            new UTL_GDT_OPERATION("Initialize"));

    RegisterOperation(VI_GDT_OP_MEASURE,
            new UTL_GDT_OPERATION("Meas Immed"));

    RegisterOperation(VI_GDT_OP_MEASURE_START,
            new UTL_GDT_OPERATION("Start Meas"));

    RegisterOperation(VI_GDT_OP_MEASURE_CLEAR,
            new UTL_GDT_OPERATION("Clear Samples"));

    RegisterOperation(VI_GDT_OP_MEASURE_INITIALIZE,
            new UTL_GDT_OPERATION("Init Measure"));

    RegisterOperation(VI_GDT_OP_MEASURE_READ_AVE,
            new UTL_GDT_OPERATION("Read Ave"));

    RegisterOperation(VI_GDT_OP_WAVEFORM_START,
            new UTL_GDT_OPERATION("Start"));

    RegisterOperation(VI_GDT_OP_WAVEFORM_STOP,
            new UTL_GDT_OPERATION("Stop"));

    // Call derived classes to load instrument specific enumerations and
    // diagrams:
    InitializeSpecific();
    
    return 0;
}

void VIS72_VI_GDT_Instrument::InitializeSpecific(void)
{
    //  register the GDT panel for the hardware types
    if (VIS72_VI::VIS72_VI_DRIVER::GetHardwareTypePMVIx() != UTL_INVALID_HARDWARE_TYPE) {
        RegisterPanel( VIS72::VI::PHYSICAL_DRIVERNAME_PMVIx, VI_GDT_PANEL_MAIN, new UTL_GDT_PANEL( "GDT_VIS72_VI_Link", "PMVIx_VI_Channel.xml", "VI_PMVIx", VIS72_VI::VIS72_VI_DRIVER::GetHardwareTypePMVIx() ) );
    }

    //  register the all possible enum values for this physical GDT instrument

    //  Force type enums
    LoadEnum( VI_GDT_PR_FORCE_TYPE,  0,  "VI_FORCE_V",  VI_FORCE_V );
    LoadEnum( VI_GDT_PR_FORCE_TYPE,  1,  "VI_FORCE_I",  VI_FORCE_I );

    //  Measure type enums
    LoadEnum( VI_GDT_PR_MEASURE_TYPE,  0,  "VI_MEASURE_V",  VI_MEASURE_V );
    LoadEnum( VI_GDT_PR_MEASURE_TYPE,  1,  "VI_MEASURE_I",  VI_MEASURE_I );

    //  Accuracy mode enums
    LoadEnum( VI_GDT_PR_ACCURACY,  0,  "Low (ADC)",  VI_ACCURACY_LOW );
    LoadEnum( VI_GDT_PR_ACCURACY,  1,  "High (PVM)",  VI_ACCURACY_HIGH );

    //    connect paths enums
    LoadEnum(VI_GDT_PR_CONNECT_PATH,  0, "VI_DISCONNECTED",  VI_DISCONNECTED);
    LoadEnum(VI_GDT_PR_CONNECT_PATH,  1, "VI_TO_DUT",  VI_TO_DUT);

    //  Connect mode enums
    LoadEnum( VI_GDT_PR_CONNECT_MODE_HS,  0,  "VI_MODE_LOCAL",  VI_MODE_LOCAL );
    LoadEnum( VI_GDT_PR_CONNECT_MODE_HS,  1,  "VI_MODE_REMOTE",  VI_MODE_REMOTE );
    LoadEnum( VI_GDT_PR_CONNECT_MODE_HS,  2,  "VI_MODE_VM",  VI_MODE_VM );
    LoadEnum( VI_GDT_PR_CONNECT_MODE_HS,  3,  "VI_MODE_THROUGH",  VI_MODE_THROUGH );

    //  ConnectDZ mode enums
    LoadEnum( VI_GDT_PR_CONNECT_MODE_LS,  0,  "VI_MODE_LOCAL",  VI_MODE_LOCAL );
    LoadEnum( VI_GDT_PR_CONNECT_MODE_LS,  1,  "VI_MODE_REMOTE",  VI_MODE_REMOTE );

    //  Gate state enums
    LoadEnum( VI_GDT_PR_GATE_STATE,  0,  "VI_GATE_OFF_HIZ",  VI_GATE_OFF_HIZ );
    LoadEnum( VI_GDT_PR_GATE_STATE,  1,  "VI_GATE_OFF_LOZ",  VI_GATE_OFF_LOZ );
    LoadEnum( VI_GDT_PR_GATE_STATE,  2,  "VI_GATE_ON",  VI_GATE_ON );

    //    measure method enums
    LoadEnum(VI_GDT_PR_MEASURE_METHOD, 0, "MEASURE_PARALLEL", MEASURE_PARALLEL);
    LoadEnum(VI_GDT_PR_MEASURE_METHOD, 1, "MEASURE_SERIAL",   MEASURE_SERIAL);

    //    compensation type enums
    LoadEnum(VI_GDT_PR_COMP_BW_TYPE, 0, "VI_COMP_MIN_RISE_TIME",  VI_COMP_MIN_RISE_TIME );
    LoadEnum(VI_GDT_PR_COMP_BW_TYPE, 1, "VI_COMP_MIN_SETTLING_TIME",  VI_COMP_MIN_SETTLING_TIME );
    LoadEnum(VI_GDT_PR_COMP_BW_TYPE, 2, "VI_COMP_MIN_OVERSHOOT",  VI_COMP_MIN_OVERSHOOT );
}
