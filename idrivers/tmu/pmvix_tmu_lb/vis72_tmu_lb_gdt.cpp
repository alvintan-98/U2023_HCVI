/*******************************************************************\
* (c) Copyright 2012-2014, LTX-Credence Corporation                *
*   This computer program includes Confidential, Proprietary       *
*   Information and is a trade secret of LTX-Credence.             *
*   LTX-Credence grants you a license to modify, copy, and use the *
*   code for your internal purposes only.  All other use,          *
*   exploitation, disclosure, and/or reproduction is prohibited    *
*   unless authorized in writing by an officer of LTX-Credence.    *
*   All Rights Reserved.                                           *
*   LTX-Credence Corporation provides no warranty and assumes no   *
*   liability for any defects that may be included in this code,   *
*   your use of the code, or the results of your use of this code, *
*   either direct or indirect.  In no event will LTX-Credence be   *
*   liable to you for any loss, claim, or damages arising out of   *
*   or relating in any way to your use of the code.                *
\*******************************************************************/



#include "vis72_tmu_lb_gdt.h"
#include "vis72_tmu_lb.h"
#include "tmu/support/pmvi/idriver/vis72_tmu_lb_hwreader.h"
#include "tmu/support/pmvi/idriver/vis72_tmu_lb_pr_measure.h"

using namespace VIS72_TMU_LB;

VIS72_TMU_GDT_Instrument::VIS72_TMU_GDT_Instrument( int hw_type ) : UTL_GDT_INSTRUMENT( "TMU", hw_type ), PrVis72TmuMeasureType(nullptr), PrVis72TmuPulseCount(nullptr), PrVis72TmuGateTime(nullptr)
{
    PrGDT_START_THRESHOLD = NULL;
    PrGDT_STOP_THRESHOLD = NULL;
    PrGDT_RESULT = NULL;
    PrGDT_SIMVALUE = NULL;
    PrGDT_SIMVALUE_CMP = NULL;
}

void VIS72_TMU_GDT_Instrument::setProperties(VIS72_TMU_PR_MEASURE_TYPE* prVis72TmuMeasureType, UTL_PROPERTY* prVis72TmuPulseCount, UTL_PROPERTY* prVis72TmuGateTime)
{
    PrVis72TmuMeasureType = prVis72TmuMeasureType;
    PrVis72TmuPulseCount = prVis72TmuPulseCount;
    PrVis72TmuGateTime = prVis72TmuGateTime;
}

void VIS72_TMU_GDT_Instrument::GetProperties (const UTL::PinML& pins)
{
    const int npins = pins.GetNumPins();

    if (PropertyExists(TMU_GDT_PR_MEASURE_TYPE))
    {
        TMUMeasureTypeM1D mType = TMU.GetMeasurementType(pins);
        SetPropertyValueIntM1D (TMU_GDT_PR_MEASURE_TYPE, pins, mType);
        for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
        {
            for (int pIdx = 0; pIdx < npins; pIdx++)
            {
                switch(mType[*siter][pIdx])
                {
                    case TMU_MEASURE_FREQUENCY:
                    {
                        SetPropertyValueBoolS (VIS72_TMU_GDT_PR_REFPIN_RELAY, pIdx, *siter, 0);
                        SetPropertyValueBoolS (VIS72_TMU_GDT_PR_START_RELAY, pIdx, *siter, 1);
                        SetPropertyValueBoolS (VIS72_TMU_GDT_PR_STOP_RELAY, pIdx, *siter, 0);
                        
                        SetPropertyEditable(TMU_GDT_PR_START_DIRECT_COMPARATOR, false);
                        SetPropertyEditable(TMU_GDT_PR_START_EDGE, true);
                        SetPropertyEditable(TMU_GDT_PR_STOP_DIRECT_COMPARATOR, false);
                        SetPropertyEditable(TMU_GDT_PR_STOP_EDGE, false);
                        SetPropertyEditable(TMU_GDT_PR_DIGITIZE_MODE, false);
                        SetPropertyEditable(TMU_GDT_PR_EXPECTED_FREQ, true);
                        SetPropertyEditable(TMU_GDT_PR_START_DIGITAL_PIN, false);
                        SetPropertyEditable(TMU_GDT_PR_SAMPLES, true);
                        SetPropertyEditable(TMU_GDT_PR_MEASURING_PULSE_COUNT, false);
                        SetPropertyEditable(TMU_GDT_PR_TIME_DELAY, false);
                        SetPropertyEditable(TMU_GDT_PR_EVENT_SKIP, false);
                        PrGDT_RESULT->set_unit_string("Hz");
                        PrGDT_SIMVALUE->set_unit_string("Hz");
                        
                        break;
                    }
                    case TMU_MEASURE_PERIOD:
                    {
                        SetPropertyValueBoolS (VIS72_TMU_GDT_PR_REFPIN_RELAY, pIdx, *siter, 0);
                        SetPropertyValueBoolS (VIS72_TMU_GDT_PR_START_RELAY, pIdx, *siter, 1);
                        SetPropertyValueBoolS (VIS72_TMU_GDT_PR_STOP_RELAY, pIdx, *siter, 0);
                        
                        SetPropertyEditable(TMU_GDT_PR_START_DIRECT_COMPARATOR, false);
                        SetPropertyEditable(TMU_GDT_PR_START_EDGE, true);
                        SetPropertyEditable(TMU_GDT_PR_STOP_DIRECT_COMPARATOR, false);
                        SetPropertyEditable(TMU_GDT_PR_STOP_EDGE, false);
                        SetPropertyEditable(TMU_GDT_PR_DIGITIZE_MODE, false);
                        SetPropertyEditable(TMU_GDT_PR_EXPECTED_FREQ, true);
                        SetPropertyEditable(TMU_GDT_PR_START_DIGITAL_PIN, false);
                        SetPropertyEditable(TMU_GDT_PR_SAMPLES, true);
                        SetPropertyEditable(TMU_GDT_PR_MEASURING_PULSE_COUNT, false);
                        SetPropertyEditable(TMU_GDT_PR_TIME_DELAY, false);
                        SetPropertyEditable(TMU_GDT_PR_EVENT_SKIP, false);
                        PrGDT_RESULT->set_unit_string("s");
                        PrGDT_SIMVALUE->set_unit_string("s");
                        
                        break;
                    }
                    case TMU_MEASURE_DELAY:
                    {
                        SetPropertyValueBoolS (VIS72_TMU_GDT_PR_REFPIN_RELAY, pIdx, *siter, 1);
                        SetPropertyValueBoolS (VIS72_TMU_GDT_PR_START_RELAY, pIdx, *siter, 0);
                        SetPropertyValueBoolS (VIS72_TMU_GDT_PR_STOP_RELAY, pIdx, *siter, 1);
                        
                        SetPropertyEditable(TMU_GDT_PR_START_DIRECT_COMPARATOR, true);
                        SetPropertyEditable(TMU_GDT_PR_START_EDGE, true);
                        SetPropertyEditable(TMU_GDT_PR_STOP_DIRECT_COMPARATOR, true);
                        SetPropertyEditable(TMU_GDT_PR_STOP_EDGE, true);
                        SetPropertyEditable(TMU_GDT_PR_DIGITIZE_MODE, false);
                        SetPropertyEditable(TMU_GDT_PR_EXPECTED_FREQ, false);
                        SetPropertyEditable(TMU_GDT_PR_START_DIGITAL_PIN, true);
                        SetPropertyEditable(TMU_GDT_PR_SAMPLES, true);
                        SetPropertyEditable(TMU_GDT_PR_MEASURING_PULSE_COUNT, false);
                        SetPropertyEditable(TMU_GDT_PR_TIME_DELAY, false);
                        SetPropertyEditable(TMU_GDT_PR_EVENT_SKIP, true);
                        PrGDT_RESULT->set_unit_string("s");
                        PrGDT_SIMVALUE->set_unit_string("s");
                        
                        break;
                    }
                    case TMU_MEASURE_RISE_TIME:
                    {
                        SetPropertyValueBoolS (VIS72_TMU_GDT_PR_REFPIN_RELAY, pIdx, *siter, 0);
                        SetPropertyValueBoolS (VIS72_TMU_GDT_PR_START_RELAY, pIdx, *siter, 1);
                        SetPropertyValueBoolS (VIS72_TMU_GDT_PR_STOP_RELAY, pIdx, *siter, 1);

                        SetPropertyEditable(TMU_GDT_PR_START_DIRECT_COMPARATOR, false);
                        SetPropertyEditable(TMU_GDT_PR_START_EDGE, false);
                        SetPropertyEditable(TMU_GDT_PR_STOP_DIRECT_COMPARATOR, false);
                        SetPropertyEditable(TMU_GDT_PR_STOP_EDGE, false);
                        SetPropertyEditable(TMU_GDT_PR_DIGITIZE_MODE, false);
                        SetPropertyEditable(TMU_GDT_PR_EXPECTED_FREQ, false);
                        SetPropertyEditable(TMU_GDT_PR_START_DIGITAL_PIN, false);
                        SetPropertyEditable(TMU_GDT_PR_SAMPLES, true);
                        SetPropertyEditable(TMU_GDT_PR_MEASURING_PULSE_COUNT, false);
                        SetPropertyEditable(TMU_GDT_PR_TIME_DELAY, false);
                        SetPropertyEditable(TMU_GDT_PR_EVENT_SKIP, true);
                        PrGDT_RESULT->set_unit_string("s");
                        PrGDT_SIMVALUE->set_unit_string("s");

                        break;
                    }
                    case TMU_MEASURE_FALL_TIME:
                    {
                        SetPropertyValueBoolS (VIS72_TMU_GDT_PR_REFPIN_RELAY, pIdx, *siter, 0);
                        SetPropertyValueBoolS (VIS72_TMU_GDT_PR_START_RELAY, pIdx, *siter, 1);
                        SetPropertyValueBoolS (VIS72_TMU_GDT_PR_STOP_RELAY, pIdx, *siter, 1);

                        SetPropertyEditable(TMU_GDT_PR_START_DIRECT_COMPARATOR, false);
                        SetPropertyEditable(TMU_GDT_PR_START_EDGE, false);
                        SetPropertyEditable(TMU_GDT_PR_STOP_DIRECT_COMPARATOR, false);
                        SetPropertyEditable(TMU_GDT_PR_STOP_EDGE, false);
                        SetPropertyEditable(TMU_GDT_PR_DIGITIZE_MODE, false);
                        SetPropertyEditable(TMU_GDT_PR_EXPECTED_FREQ, false);
                        SetPropertyEditable(TMU_GDT_PR_START_DIGITAL_PIN, false);
                        SetPropertyEditable(TMU_GDT_PR_SAMPLES, true);
                        SetPropertyEditable(TMU_GDT_PR_MEASURING_PULSE_COUNT, false);
                        SetPropertyEditable(TMU_GDT_PR_TIME_DELAY, false);
                        SetPropertyEditable(TMU_GDT_PR_EVENT_SKIP, true);
                        PrGDT_RESULT->set_unit_string("s");
                        PrGDT_SIMVALUE->set_unit_string("s");

                        break;
                    }
                    case TMU_MEASURE_DUTY_CYCLE:
                    {
                        SetPropertyValueBoolS (VIS72_TMU_GDT_PR_REFPIN_RELAY, pIdx, *siter, 0);
                        SetPropertyValueBoolS (VIS72_TMU_GDT_PR_START_RELAY, pIdx, *siter, 1);
                        SetPropertyValueBoolS (VIS72_TMU_GDT_PR_STOP_RELAY, pIdx, *siter, 1);
                        
                        SetPropertyEditable(TMU_GDT_PR_START_DIRECT_COMPARATOR, false);
                        SetPropertyEditable(TMU_GDT_PR_START_EDGE, true);
                        SetPropertyEditable(TMU_GDT_PR_STOP_DIRECT_COMPARATOR, false);
                        SetPropertyEditable(TMU_GDT_PR_STOP_EDGE, false);
                        SetPropertyEditable(TMU_GDT_PR_DIGITIZE_MODE, false);
                        SetPropertyEditable(TMU_GDT_PR_EXPECTED_FREQ, true);
                        SetPropertyEditable(TMU_GDT_PR_START_DIGITAL_PIN, false);
                        SetPropertyEditable(TMU_GDT_PR_SAMPLES, true);
                        SetPropertyEditable(TMU_GDT_PR_MEASURING_PULSE_COUNT, false);
                        SetPropertyEditable(TMU_GDT_PR_TIME_DELAY, false);
                        SetPropertyEditable(TMU_GDT_PR_EVENT_SKIP, true);
                        PrGDT_RESULT->set_unit_string("");
                        PrGDT_SIMVALUE->set_unit_string("");
                        
                        break;
                    }
                    case TMU_MEASURE_DIGITIZED:
                    {
                        SetPropertyValueBoolS (VIS72_TMU_GDT_PR_REFPIN_RELAY, pIdx, *siter, 0);
                        SetPropertyValueBoolS (VIS72_TMU_GDT_PR_START_RELAY, pIdx, *siter, 1);
                        SetPropertyValueBoolS (VIS72_TMU_GDT_PR_STOP_RELAY, pIdx, *siter, 1);
                        
                        SetPropertyEditable(TMU_GDT_PR_START_DIRECT_COMPARATOR, false);
                        SetPropertyEditable(TMU_GDT_PR_START_EDGE, true);
                        SetPropertyEditable(TMU_GDT_PR_STOP_DIRECT_COMPARATOR, false);
                        SetPropertyEditable(TMU_GDT_PR_STOP_EDGE, false);
                        SetPropertyEditable(TMU_GDT_PR_DIGITIZE_MODE, true);
                        SetPropertyEditable(TMU_GDT_PR_EXPECTED_FREQ, true);
                        SetPropertyEditable(TMU_GDT_PR_START_DIGITAL_PIN, false);
                        SetPropertyEditable(TMU_GDT_PR_SAMPLES, true);
                        SetPropertyEditable(TMU_GDT_PR_MEASURING_PULSE_COUNT, false);
                        SetPropertyEditable(TMU_GDT_PR_TIME_DELAY, false);
                        SetPropertyEditable(TMU_GDT_PR_EVENT_SKIP, false);
                        PrGDT_RESULT->set_unit_string("s");
                        PrGDT_SIMVALUE->set_unit_string("s");
                        
                        break;
                    }
                    case TMU_MEASURE_PULSE_WIDTH:
                    {
                        SetPropertyValueBoolS (VIS72_TMU_GDT_PR_REFPIN_RELAY, pIdx, *siter, 0);
                        SetPropertyValueBoolS (VIS72_TMU_GDT_PR_START_RELAY, pIdx, *siter, 1);
                        SetPropertyValueBoolS (VIS72_TMU_GDT_PR_STOP_RELAY, pIdx, *siter, 1);
                        
                        SetPropertyEditable(TMU_GDT_PR_START_DIRECT_COMPARATOR, true);
                        SetPropertyEditable(TMU_GDT_PR_START_EDGE, true);
                        SetPropertyEditable(TMU_GDT_PR_STOP_DIRECT_COMPARATOR, true);
                        SetPropertyEditable(TMU_GDT_PR_STOP_EDGE, false);
                        SetPropertyEditable(TMU_GDT_PR_DIGITIZE_MODE, false);
                        SetPropertyEditable(TMU_GDT_PR_EXPECTED_FREQ, false);
                        SetPropertyEditable(TMU_GDT_PR_START_DIGITAL_PIN, false);
                        SetPropertyEditable(TMU_GDT_PR_SAMPLES, true);
                        SetPropertyEditable(TMU_GDT_PR_MEASURING_PULSE_COUNT, false);
                        SetPropertyEditable(TMU_GDT_PR_TIME_DELAY, false);
                        SetPropertyEditable(TMU_GDT_PR_EVENT_SKIP, true);
                        PrGDT_RESULT->set_unit_string("s");
                        PrGDT_SIMVALUE->set_unit_string("s");
                        
                        break;
                    }
                    case TMU_MEASURE_FREQUENCY_COUNTER:
                    {
                        SetPropertyValueBoolS (VIS72_TMU_GDT_PR_REFPIN_RELAY, pIdx, *siter, 0);
                        SetPropertyValueBoolS (VIS72_TMU_GDT_PR_START_RELAY, pIdx, *siter, 1);
                        SetPropertyValueBoolS (VIS72_TMU_GDT_PR_STOP_RELAY, pIdx, *siter, 1);
                        
                        SetPropertyEditable(TMU_GDT_PR_START_DIRECT_COMPARATOR, false);
                        SetPropertyEditable(TMU_GDT_PR_START_EDGE, false);
                        SetPropertyEditable(TMU_GDT_PR_STOP_DIRECT_COMPARATOR, false);
                        SetPropertyEditable(TMU_GDT_PR_STOP_EDGE, false);
                        SetPropertyEditable(TMU_GDT_PR_DIGITIZE_MODE, false);
                        SetPropertyEditable(TMU_GDT_PR_EXPECTED_FREQ, true);
                        SetPropertyEditable(TMU_GDT_PR_START_DIGITAL_PIN, false);
                        SetPropertyEditable(TMU_GDT_PR_SAMPLES, false);
                        SetPropertyEditable(TMU_GDT_PR_MEASURING_PULSE_COUNT, true);
                        SetPropertyEditable(TMU_GDT_PR_TIME_DELAY, true);
                        SetPropertyEditable(TMU_GDT_PR_EVENT_SKIP, false);
                        PrGDT_RESULT->set_unit_string("Hz");
                        PrGDT_SIMVALUE->set_unit_string("Hz");
                        
                        break;
                    }
                    default:
                        SetPropertyValueBoolS (VIS72_TMU_GDT_PR_REFPIN_RELAY, pIdx, *siter, 0);
                        SetPropertyValueBoolS (VIS72_TMU_GDT_PR_START_RELAY, pIdx, *siter, 0);
                        SetPropertyValueBoolS (VIS72_TMU_GDT_PR_STOP_RELAY, pIdx, *siter, 0);
                        
                        SetPropertyEditable(TMU_GDT_PR_START_DIRECT_COMPARATOR, false);
                        SetPropertyEditable(TMU_GDT_PR_START_EDGE, false);
                        SetPropertyEditable(TMU_GDT_PR_STOP_DIRECT_COMPARATOR, false);
                        SetPropertyEditable(TMU_GDT_PR_STOP_EDGE, false);
                        SetPropertyEditable(TMU_GDT_PR_DIGITIZE_MODE, false);
                        SetPropertyEditable(TMU_GDT_PR_EXPECTED_FREQ, false);
                        SetPropertyEditable(TMU_GDT_PR_START_DIGITAL_PIN, false);
                        SetPropertyEditable(TMU_GDT_PR_SAMPLES, false);
                        SetPropertyEditable(TMU_GDT_PR_MEASURING_PULSE_COUNT, false);
                        SetPropertyEditable(TMU_GDT_PR_TIME_DELAY, false);
                        SetPropertyEditable(TMU_GDT_PR_EVENT_SKIP, false);
                        PrGDT_RESULT->set_unit_string("s");
                        PrGDT_SIMVALUE->set_unit_string("s");
                        
                        break;
                }
            }
        }
    }

    if (PropertyExists(TMU_GDT_PR_MEASURE_MODE))
    {
        TMUMeasureModeM1D mMode = TMU.GetMeasureMode(pins);
        SetPropertyValueIntM1D (TMU_GDT_PR_MEASURE_MODE, pins, mMode);
        for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
        {
            for (int pIdx = 0; pIdx < npins; pIdx++)
            {
                if(TMU_MEASURE_CURRENT == mMode[*siter][pIdx])
                {
                    SetPropertyValueBoolS (VIS72_TMU_GDT_PR_IRANGE_RELAY, pIdx, *siter, 1);
                    SetPropertyValueBoolS (VIS72_TMU_GDT_PR_VRANGE_RELAY, pIdx, *siter, 0);
                    PrGDT_START_THRESHOLD->set_unit_string("A");
                    PrGDT_STOP_THRESHOLD->set_unit_string("A");
                    PrGDT_SIMVALUE_CMP->set_unit_string("A");
                }
                else
                {
                    SetPropertyValueBoolS (VIS72_TMU_GDT_PR_IRANGE_RELAY, pIdx, *siter, 0);
                    SetPropertyValueBoolS (VIS72_TMU_GDT_PR_VRANGE_RELAY, pIdx, *siter, 1);
                    PrGDT_START_THRESHOLD->set_unit_string("V");
                    PrGDT_STOP_THRESHOLD->set_unit_string("V");
                    PrGDT_SIMVALUE_CMP->set_unit_string("V");
                }
            }
        }
    }

    if (PropertyExists(TMU_GDT_PR_START_DIRECT_COMPARATOR))
    {
        SetPropertyValueIntM1D (TMU_GDT_PR_START_DIRECT_COMPARATOR, pins, TMU.GetStartComparator(pins));
    }

    if (PropertyExists(TMU_GDT_PR_START_EDGE))
    {
        SetPropertyValueIntM1D (TMU_GDT_PR_START_EDGE, pins, TMU.GetStartEdge(pins));
    }

    if (PropertyExists(TMU_GDT_PR_STOP_DIRECT_COMPARATOR))
    {
        SetPropertyValueIntM1D (TMU_GDT_PR_STOP_DIRECT_COMPARATOR, pins, TMU.GetStopComparator(pins));
    }

    if (PropertyExists(TMU_GDT_PR_STOP_EDGE))
    {
        SetPropertyValueIntM1D (TMU_GDT_PR_STOP_EDGE, pins, TMU.GetStopEdge(pins));
    }

    if (PropertyExists(TMU_GDT_PR_START_THRESHOLD) && PropertyExists(TMU_GDT_PR_STOP_THRESHOLD))
    {
        TMUMeasureModeM1D mMode = TMU.GetMeasureMode(pins);
        TMUComparatorM1D cStart = TMU.GetStartComparator(pins);
        TMUComparatorM1D cStop  = TMU.GetStopComparator(pins);

        FloatM1D iol(npins);
        FloatM1D ioh(npins);
        FloatM1D vol(npins);
        FloatM1D voh(npins);

        iol = TMU.GetIol(pins);
        ioh = TMU.GetIoh(pins);
        vol = TMU.GetVol(pins);
        voh = TMU.GetVoh(pins);


        for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
        {
            for (int pIdx = 0; pIdx < npins; pIdx++)
            {
                if(TMU_MEASURE_CURRENT == mMode[*siter][pIdx])
                {
                    if(TMU_CMP_LOW == cStart[*siter][pIdx])
                    {
                        SetPropertyValueFloatS(TMU_GDT_PR_START_THRESHOLD, pIdx, *siter, iol[*siter][pIdx]);
                    }
                    else
                    {
                        SetPropertyValueFloatS(TMU_GDT_PR_START_THRESHOLD, pIdx, *siter, ioh[*siter][pIdx]);
                    }

                    if(TMU_CMP_LOW == cStop[*siter][pIdx])
                    {
                        SetPropertyValueFloatS(TMU_GDT_PR_STOP_THRESHOLD, pIdx, *siter, iol[*siter][pIdx]);
                    }
                    else
                    {
                        SetPropertyValueFloatS(TMU_GDT_PR_STOP_THRESHOLD, pIdx, *siter, ioh[*siter][pIdx]);
                    }
                }
                else
                {
                    if(TMU_CMP_LOW == cStart[*siter][pIdx])
                    {
                        SetPropertyValueFloatS(TMU_GDT_PR_START_THRESHOLD, pIdx, *siter, vol[*siter][pIdx]);
                    }
                    else
                    {
                        SetPropertyValueFloatS(TMU_GDT_PR_START_THRESHOLD, pIdx, *siter, voh[*siter][pIdx]);
                    }

                    if(TMU_CMP_LOW == cStop[*siter][pIdx])
                    {
                        SetPropertyValueFloatS(TMU_GDT_PR_STOP_THRESHOLD, pIdx, *siter, vol[*siter][pIdx]);
                    }
                    else
                    {
                        SetPropertyValueFloatS(TMU_GDT_PR_STOP_THRESHOLD, pIdx, *siter, voh[*siter][pIdx]);
                    }
                }
            }
        }
    }

    if (PropertyExists(TMU_GDT_PR_START_DIGITAL_PIN))
    {
        for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
        {
            for (int pIdx = 0; pIdx < npins; pIdx++)
            {
                SetPropertyValueStringS (
                        TMU_GDT_PR_START_DIGITAL_PIN,
                        pIdx,
                        *siter,
                        TMU.GetMeasureRefPin(pins[pIdx]).GetName());
            }
        }
    }

    if (PropertyExists(TMU_GDT_PR_SAMPLES))
    {
        SetPropertyValueIntM1D (TMU_GDT_PR_SAMPLES, pins, TMU.GetMeasureSamples(pins));
    }
    
    if (PropertyExists(TMU_GDT_PR_DIGITIZE_MODE))
    {
        SetPropertyValueIntM1D (TMU_GDT_PR_DIGITIZE_MODE, pins, TMU.GetDigitizeMode(pins));
    }
    
    if (PropertyExists(VIS72_TMU_GDT_PR_VRANGE))
    {
        FloatM1D vrange(pins.GetNumPins(), 20.0); // Fixed VRange for TMU Voltage mode
        SetPropertyValueFloatM1D(VIS72_TMU_GDT_PR_VRANGE, pins, vrange);
    }
    
    if (PropertyExists(VIS72_TMU_GDT_PR_IRANGE))
    {
        SetPropertyValueFloatM1D(VIS72_TMU_GDT_PR_IRANGE, pins, VI.GetMeasureIRange(pins));
    }
    
    if (PropertyExists(TMU_GDT_PR_PULSE_COUNT) && PropertyExists(TMU_GDT_PR_MEASURING_PULSE_COUNT))
    {
        UnsignedM1D sim_pulse(npins, UTL_VOID);
        UnsignedM1D res_pulse(npins);
        TMU.ReadPulseCount(pins, res_pulse, sim_pulse);
        SetPropertyValueUnsignedM1D (TMU_GDT_PR_PULSE_COUNT, pins, res_pulse);
    }

    if (PropertyExists(TMU_GDT_PR_GATE_TIME))
    {
        FloatM1D sim_gate(npins, UTL_VOID);
        FloatM1D res_gate(npins);
        TMU.ReadGateTime(pins, res_gate, sim_gate);
        SetPropertyValueFloatM1D (TMU_GDT_PR_GATE_TIME, pins, res_gate);
    }

    if (PropertyExists(TMU_GDT_PR_RESOLUTION))
    {
        FloatM1D sim_resolution(npins, UTL_VOID);
        FloatM1D res_resolution(npins);
        TMU.ReadResolution(pins, res_resolution, sim_resolution);
        SetPropertyValueFloatM1D (TMU_GDT_PR_RESOLUTION, pins, res_resolution);
    }
    
    if (PropertyExists(TMU_GDT_PR_TRIGGER_TYPE))
    {
        SetPropertyValueIntM1D (TMU_GDT_PR_TRIGGER_TYPE, pins, TMU.GetTriggerType(pins));
    }
    
    if (PropertyExists(TMU_GDT_PR_SYNC_REF))
    {
        SetPropertyValueStringM1D (TMU_GDT_PR_SYNC_REF, pins, TMU.GetTriggerSyncRef(pins));
    }
    
    if (PropertyExists(TMU_GDT_PR_TIME_DELAY))
    {
        SetPropertyValueFloatM1D (TMU_GDT_PR_TIME_DELAY, pins, TMU.GetTriggerTimeDelay(pins));
    }
    
    if (PropertyExists(TMU_GDT_PR_EVENT_SKIP))
    {
        SetPropertyValueIntM1D (TMU_GDT_PR_EVENT_SKIP, pins, TMU.GetTriggerEventDelay(pins));
    }
}

void VIS72_TMU_GDT_Instrument::ApplyProperties (const UTL::PinM&  pin)
{
    if (PropertyExists(TMU_GDT_PR_MEASURE_MODE) && PropertyHasNewValue(TMU_GDT_PR_MEASURE_MODE, pin))
    {
        const int mMode = GetPropertyValueIntS(TMU_GDT_PR_MEASURE_MODE, pin);
        TMU.SetMeasureMode(pin, static_cast<TMU_MEASURE_MODE>(mMode));
    }

    if(
            (PropertyExists(TMU_GDT_PR_MEASURE_TYPE) && PropertyHasNewValue(TMU_GDT_PR_MEASURE_TYPE, pin))                          ||
            (PropertyExists(TMU_GDT_PR_START_DIRECT_COMPARATOR) && PropertyHasNewValue(TMU_GDT_PR_START_DIRECT_COMPARATOR, pin))    ||
            (PropertyExists(TMU_GDT_PR_STOP_DIRECT_COMPARATOR) && PropertyHasNewValue(TMU_GDT_PR_STOP_DIRECT_COMPARATOR, pin))      ||
            (PropertyExists(TMU_GDT_PR_START_EDGE) && PropertyHasNewValue(TMU_GDT_PR_START_EDGE, pin))                              ||
            (PropertyExists(TMU_GDT_PR_STOP_EDGE) && PropertyHasNewValue(TMU_GDT_PR_STOP_EDGE, pin))                                ||
            (PropertyExists(TMU_GDT_PR_DIGITIZE_MODE) && PropertyHasNewValue(TMU_GDT_PR_DIGITIZE_MODE, pin))                        ||
            (PropertyExists(TMU_GDT_PR_EXPECTED_FREQ) && PropertyHasNewValue(TMU_GDT_PR_EXPECTED_FREQ, pin))                        ||
            (PropertyExists(TMU_GDT_PR_START_DIGITAL_PIN) && PropertyHasNewValue(TMU_GDT_PR_START_DIGITAL_PIN, pin))                ||
            (PropertyExists(TMU_GDT_PR_SAMPLES) && PropertyHasNewValue(TMU_GDT_PR_SAMPLES, pin))
      )
    {
        const int mType         = GetPropertyValueIntS(TMU_GDT_PR_MEASURE_TYPE, pin);
        const int cpoStart      = GetPropertyValueIntS(TMU_GDT_PR_START_DIRECT_COMPARATOR, pin);
        const int cpoStop       = GetPropertyValueIntS(TMU_GDT_PR_STOP_DIRECT_COMPARATOR, pin);
        const int edgeStart     = GetPropertyValueIntS(TMU_GDT_PR_START_EDGE, pin);
        const int edgeStop      = GetPropertyValueIntS(TMU_GDT_PR_STOP_EDGE, pin);
        const int dzMode        = GetPropertyValueIntS(TMU_GDT_PR_DIGITIZE_MODE, pin);
        const double expFreq    = GetPropertyValueFloatS(TMU_GDT_PR_EXPECTED_FREQ, pin);
        const StringS refPin    = GetPropertyValueStringS(TMU_GDT_PR_START_DIGITAL_PIN, pin);

        int nSamples            = GetPropertyValueIntS(TMU_GDT_PR_SAMPLES, pin);
        if(0 == nSamples)
        {
            nSamples = 1;
        }
        
        switch(mType)
        {
            case TMU_MEASURE_FREQUENCY:
            {
                TMU.SetFrequencyMeasure(
                        pin,
                        expFreq,
                        static_cast<TMU_EDGE_TYPE>(edgeStart), 
                        nSamples);
                break;
            }
            case TMU_MEASURE_PERIOD:
            {
                TMU.SetPeriodMeasure(
                        pin,
                        expFreq,
                        static_cast<TMU_EDGE_TYPE>(edgeStart),
                        nSamples);
                break;
            }
            case TMU_MEASURE_DELAY:
            {
                TMU.SetDelayMeasure(
                        pin,
                        refPin,
                        static_cast<TMU_EDGE_TYPE>(edgeStart),
                        static_cast<TMU_COMPARATOR>(cpoStart),
                        static_cast<TMU_EDGE_TYPE>(edgeStop),
                        static_cast<TMU_COMPARATOR>(cpoStop),
                        nSamples);
                break;
            }
            case TMU_MEASURE_RISE_TIME:
            {
                TMU.SetRiseTimeMeasure(
                        pin,
                        nSamples);
                break;
            }
            case TMU_MEASURE_FALL_TIME:
            {
                TMU.SetFallTimeMeasure(
                        pin,
                        nSamples);
                break;
            }
            case TMU_MEASURE_DUTY_CYCLE:
            {
                TMU.SetDutyCycleMeasure(
                        pin,
                        expFreq,
                        static_cast<TMU_EDGE_TYPE>(edgeStart),
                        nSamples);
                break;
            }
            case TMU_MEASURE_DIGITIZED:
            {
                TMU.SetDigitizeMeasure(
                        pin,
                        expFreq,
                        nSamples,
                        static_cast<TMU_EDGE_TYPE>(edgeStart),
                        static_cast<TMU_DIGITIZE_MODE>(dzMode));
                break;
            }
            case TMU_MEASURE_PULSE_WIDTH:
            {
                TMU.SetPulseWidthMeasure(
                        pin,
                        static_cast<TMU_EDGE_TYPE>(edgeStart),
                        static_cast<TMU_COMPARATOR>(cpoStart),
                        static_cast<TMU_COMPARATOR>(cpoStop),
                        nSamples);
                break;
            }
            case TMU_MEASURE_FREQUENCY_COUNTER:
            {
                assert(NULL != PrVis72TmuMeasureType);
                assert(NULL != PrVis72TmuPulseCount);
                assert(NULL != PrVis72TmuGateTime);
                
                TMUMeasureTypeM1D mType(1, TMU_MEASURE_FREQUENCY_COUNTER);
                PrVis72TmuMeasureType->SetCache(UTL_GetInternalPinML(pin), mType);
                
                break;
            }
            default:
                break;
        }
    }
    
    if(PropertyExists(TMU_GDT_PR_START_THRESHOLD) && PropertyHasNewValue(TMU_GDT_PR_START_THRESHOLD, pin))
    {
        const double value = GetPropertyValueFloatS(TMU_GDT_PR_START_THRESHOLD, pin);
        const int cmp = GetPropertyValueIntS(TMU_GDT_PR_START_DIRECT_COMPARATOR, pin);
        const int mmode = GetPropertyValueIntS(TMU_GDT_PR_MEASURE_MODE, pin);
        
        if(TMU_MEASURE_VOLTAGE == mmode)
        {
            if(TMU_CMP_LOW == cmp)
            {
                TMU.SetVol(pin, value);
            }
            else
            {
                TMU.SetVoh(pin, value);
            }
        }
        else
        {
            if(TMU_CMP_LOW == cmp)
            {
                TMU.SetIol(pin, value);
            }
            else
            {
                TMU.SetIoh(pin, value);
            }
        }
    }
    
    if (PropertyExists(TMU_GDT_PR_STOP_THRESHOLD) && PropertyHasNewValue(TMU_GDT_PR_STOP_THRESHOLD, pin))
    {
        const double value = GetPropertyValueFloatS(TMU_GDT_PR_STOP_THRESHOLD, pin);
        const int cmp = GetPropertyValueIntS(TMU_GDT_PR_STOP_DIRECT_COMPARATOR, pin);
        const int mmode = GetPropertyValueIntS(TMU_GDT_PR_MEASURE_MODE, pin);
        
        if(TMU_MEASURE_VOLTAGE == mmode)
        {
            if(TMU_CMP_LOW == cmp)
            {
                TMU.SetVol(pin, value);
            }
            else
            {
                TMU.SetVoh(pin, value);
            }
        }
        else
        {
            if(TMU_CMP_LOW == cmp)
            {
                TMU.SetIol(pin, value);
            }
            else
            {
                TMU.SetIoh(pin, value);
            }
        }
    }
    
    if(
            (PropertyExists(TMU_GDT_PR_TRIGGER_TYPE) && PropertyHasNewValue(TMU_GDT_PR_TRIGGER_TYPE, pin)) ||
            (PropertyExists(TMU_GDT_PR_SYNC_REF) && PropertyHasNewValue(TMU_GDT_PR_SYNC_REF, pin)) 
      )
    {
        const int ttype = GetPropertyValueIntS(TMU_GDT_PR_TRIGGER_TYPE, pin);
        const UTL::StringS tpin = GetPropertyValueStringS(TMU_GDT_PR_SYNC_REF, pin);
        TMU.SetTrigger(pin, tpin, static_cast<TMU_TRIGGER_TYPE>(ttype));        
    }
    
    if(PropertyExists(TMU_GDT_PR_TIME_DELAY) && PropertyHasNewValue(TMU_GDT_PR_TIME_DELAY, pin))
    {
        TMU.SetTriggerTimeDelay(pin, GetPropertyValueFloatS(TMU_GDT_PR_TIME_DELAY, pin));
    }
    
    if(PropertyExists(TMU_GDT_PR_EVENT_SKIP) && PropertyHasNewValue(TMU_GDT_PR_EVENT_SKIP, pin))
    {
        TMU.SetTriggerEventDelay(pin, GetPropertyValueIntS(TMU_GDT_PR_EVENT_SKIP, pin));
    }
}

void VIS72_TMU_GDT_Instrument::DoOperation(const UTL::PinML& pins, int operationId)
{
    int npins = pins.GetNumPins();
    
    switch (operationId)
    {
        case TMU_GDT_OP_INITIALIZE:
            TMU.Initialize(pins);
            break;
        case TMU_GDT_OP_MEASURE_START:
        {
            IntM1D mmodeM1D(npins);
            mmodeM1D = GetPropertyValueIntM1D(TMU_GDT_PR_MEASURE_TYPE, pins);
            
            if(mmodeM1D.AllNotEqual(TMU_MEASURE_FREQUENCY_COUNTER))
            {          
                TMU.Start(pins);
            }
            else
            {
                UnsignedM1D pulseCount(npins);
                FloatM1D expFreq(npins);
                FloatM1D results(npins);
                FloatM1D simValue(npins);
                
                pulseCount = GetPropertyValueUnsignedM1D(TMU_GDT_PR_MEASURING_PULSE_COUNT, pins);
                expFreq = GetPropertyValueFloatM1D(TMU_GDT_PR_EXPECTED_FREQ, pins);
                simValue = GetPropertyValueFloatM1D(VIS72_TMU_GDT_PR_SIM_VALUE, pins);
                
                TMU.MeasureFrequencyByCount(pins, pulseCount, expFreq, results, simValue);
                SetPropertyValueFloatM1D(TMU_GDT_PR_RESULTS, pins, results);
            }
            
            break;
        }
        case TMU_GDT_OP_MEASURE_READ:
        {
            FloatM1D results(npins);
            FloatM1D simvalues(npins);
            simvalues = GetPropertyValueFloatM1D(VIS72_TMU_GDT_PR_SIM_VALUE, pins);
            
            SetPropertyValueBoolM1D (VIS72_TMU_GDT_PR_LED_TIMEOUT, pins, TMU.Wait(pins));
            
            TMU.ReadMeasureAverage(pins, results, simvalues);
            SetPropertyValueFloatM1D(TMU_GDT_PR_RESULTS, pins, results);
            
            break;
        }
        case VIS72_TMU_GDT_OP_READ_STATE:
        {
            IntM1D mtypeM1D(npins);
            TMUCMPStateM1D simresM1D(npins);
            
            mtypeM1D = GetPropertyValueIntM1D(TMU_GDT_PR_MEASURE_TYPE, pins);
            
            if(HardwareReader::IsSim())
            {
                FloatM1D simvalues(npins);
                FloatM1D valstart(npins);
                FloatM1D valstop(npins);
                simvalues = GetPropertyValueFloatM1D(VIS72_TMU_GDT_PR_SIM_VALUE_CMP, pins);
                valstart = GetPropertyValueFloatM1D(TMU_GDT_PR_START_THRESHOLD, pins);
                valstop = GetPropertyValueFloatM1D(TMU_GDT_PR_STOP_THRESHOLD, pins);
            
                for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
                {
                    for (int pIdx = 0; pIdx < npins; pIdx++)
                    {
                        if(
                                (simvalues[*siter][pIdx] < valstart[*siter][pIdx]) &&
                                (simvalues[*siter][pIdx] < valstop[*siter][pIdx]))
                        {
                            simresM1D[*siter][pIdx] = TMU_CMP_STATE_LOW;
                        }
                        else if(
                                (simvalues[*siter][pIdx] > valstart[*siter][pIdx]) &&
                                (simvalues[*siter][pIdx] > valstop[*siter][pIdx]))
                        {
                            simresM1D[*siter][pIdx] = TMU_CMP_STATE_HIGH;
                        }
                        else
                        {
                            simresM1D[*siter][pIdx] = TMU_CMP_STATE_FLOAT;
                        }
                    }
                }
            }
            
            StringM1D resultM1D(npins);
            for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
            {
                for (int pIdx = 0; pIdx < npins; pIdx++)
                {
                    TMUCMPTypeS ctype(mtypeM1D[*siter][pIdx]);
                    TMUCMPStateM result;
                    
                    if(HardwareReader::IsSim())
                    {
                        TMUCMPStateM simres(simresM1D[*siter][pIdx]);
                        TMU.ReadCompareState(pins[pIdx], ctype, result, simres);
                    }
                    else
                    {
                        TMU.ReadCompareState(pins[pIdx], ctype, result, UTL_VOID);
                    }
                        
                    
                    if(TMU_CMP_STATE_LOW == result[*siter])
                    {
                        resultM1D[*siter][pIdx] = "LOW";
                    }
                    else if(TMU_CMP_STATE_HIGH == result[*siter])
                    {
                        resultM1D[*siter][pIdx] = "HIGH";
                    }
                    else
                    {
                        resultM1D[*siter][pIdx] = "FLOAT";
                    }                        
                }
            }
            SetPropertyValueStringM1D(VIS72_TMU_GDT_PR_READ_CMP_STATE, pins, resultM1D);
            break;
        }
        default:
            break;
    }    
}

int VIS72_TMU_GDT_Instrument::Initialize ( void )
{
    RegisterProperty (TMU_GDT_PR_MEASURE_TYPE,
        new UTL_GDT_PROPERTY ("MeasureFunction", GDT_PROPERTY_TYPE_ENUM,
                              NULL, true, "TMU Measure Function"));

    RegisterProperty (TMU_GDT_PR_MEASURE_MODE,
        new UTL_GDT_PROPERTY ("TMU Mode", GDT_PROPERTY_TYPE_ENUM,
                              NULL, true, "TMU Measure Mode"));

    RegisterProperty (TMU_GDT_PR_START_DIRECT_COMPARATOR,
        new UTL_GDT_PROPERTY ("StartPathSelCmp", GDT_PROPERTY_TYPE_ENUM,
                              NULL, true, "TMU Start Comparator"));

    RegisterProperty (TMU_GDT_PR_START_EDGE,
        new UTL_GDT_PROPERTY ("StartSlopeSel", GDT_PROPERTY_TYPE_ENUM,
                              NULL, true, "TMU Start Slope"));

    RegisterProperty (TMU_GDT_PR_START_DIGITAL_PIN,
        new UTL_GDT_PROPERTY ("RefPin", GDT_PROPERTY_TYPE_STRING,
                              NULL, true, "TMU Start Reference Pin"));

    RegisterProperty (TMU_GDT_PR_START_THRESHOLD,
        PrGDT_START_THRESHOLD = new UTL_GDT_PROPERTY ("CPO Start", GDT_PROPERTY_TYPE_DOUBLE,
                              "V", true, "TMU Start Level"));

    RegisterProperty (TMU_GDT_PR_STOP_DIRECT_COMPARATOR,
        new UTL_GDT_PROPERTY ("StopPathSelCmp", GDT_PROPERTY_TYPE_ENUM,
                              NULL, true, "TMU Stop Comparator"));

    RegisterProperty (TMU_GDT_PR_STOP_EDGE,
        new UTL_GDT_PROPERTY ("StopSlopeSel", GDT_PROPERTY_TYPE_ENUM,
                              NULL, true, "TMU Stop Slope"));

    RegisterProperty (TMU_GDT_PR_STOP_THRESHOLD,
        PrGDT_STOP_THRESHOLD = new UTL_GDT_PROPERTY ("CPO Stop", GDT_PROPERTY_TYPE_DOUBLE,
                              "V", true, "TMU Stop Level"));

    RegisterProperty (VIS72_TMU_GDT_PR_IRANGE,
        new UTL_GDT_PROPERTY ("Measure Irange", GDT_PROPERTY_TYPE_DOUBLE,
                              "A", false, "VI Current Range"));

    RegisterProperty (VIS72_TMU_GDT_PR_VRANGE,
        new UTL_GDT_PROPERTY ("Measure Vrange", GDT_PROPERTY_TYPE_DOUBLE,
                              "V", false, "VI Voltage Range"));

    RegisterProperty (TMU_GDT_PR_RESULTS,
        PrGDT_RESULT = new UTL_GDT_PROPERTY ("TMUResultStart", GDT_PROPERTY_TYPE_DOUBLE,
                              "s", false, "TMU Result"));
    
    RegisterProperty (VIS72_TMU_GDT_PR_READ_CMP_STATE,
        new UTL_GDT_PROPERTY ("TMUResultCmpState", GDT_PROPERTY_TYPE_STRING,
                              NULL, false, "TMU Read Compare State"));

    RegisterProperty (TMU_GDT_PR_SAMPLES,
        new UTL_GDT_PROPERTY ("numSamples", GDT_PROPERTY_TYPE_INT,
                              NULL, true, "Samples"));
    
    RegisterProperty (TMU_GDT_PR_MEASURING_PULSE_COUNT,
        new UTL_GDT_PROPERTY ("pulseCount", GDT_PROPERTY_TYPE_INT,
                              NULL, true, "FrequencyMeasure Pulse Count"));

    RegisterProperty (TMU_GDT_PR_EXPECTED_FREQ,
        new UTL_GDT_PROPERTY ("expFreq", GDT_PROPERTY_TYPE_DOUBLE,
                              "Hz", true, "Expected frequency"));

    RegisterProperty (TMU_GDT_PR_DIGITIZE_MODE,
        new UTL_GDT_PROPERTY ("digitizeAbsRel", GDT_PROPERTY_TYPE_ENUM,
                              NULL, true, "Digitize Mode"));

    RegisterProperty (TMU_GDT_PR_TIME_DELAY,
        new UTL_GDT_PROPERTY ("TriggerTimeDelay", GDT_PROPERTY_TYPE_DOUBLE,
                              "s", true, "Trigger Time Delay"));

    RegisterProperty (TMU_GDT_PR_EVENT_SKIP,
        new UTL_GDT_PROPERTY ("TriggerEventSkip", GDT_PROPERTY_TYPE_INT,
                              NULL, true, "Trigger Event Skip"));

    RegisterProperty (TMU_GDT_PR_TRIGGER_TYPE,
        new UTL_GDT_PROPERTY ("TriggerType", GDT_PROPERTY_TYPE_ENUM,
                              NULL, true, "Trigger Type"));

    RegisterProperty (TMU_GDT_PR_SYNC_REF,
        new UTL_GDT_PROPERTY ("TriggerSyncRef", GDT_PROPERTY_TYPE_STRING,
                              NULL, true, "Trigger On Pin or SyncRef"));

    RegisterProperty (VIS72_TMU_GDT_PR_IRANGE_RELAY,
        new UTL_GDT_PROPERTY ("IMeasure Relay", GDT_PROPERTY_TYPE_BOOLEAN,
                              NULL, false, "IMeasure Relay"));

    RegisterProperty (VIS72_TMU_GDT_PR_VRANGE_RELAY,
        new UTL_GDT_PROPERTY ("VMeasure Relay", GDT_PROPERTY_TYPE_BOOLEAN,
                              NULL, false, "VMeasure Relay"));

    RegisterProperty (VIS72_TMU_GDT_PR_REFPIN_RELAY,
        new UTL_GDT_PROPERTY ("RefPinRelaySel", GDT_PROPERTY_TYPE_BOOLEAN,
                              NULL, false, "RefPin Select"));

    RegisterProperty (VIS72_TMU_GDT_PR_START_RELAY,
        new UTL_GDT_PROPERTY ("StartRelaySel", GDT_PROPERTY_TYPE_BOOLEAN,
                              NULL, false, "Start Path Select"));

    RegisterProperty (VIS72_TMU_GDT_PR_STOP_RELAY,
        new UTL_GDT_PROPERTY ("StopRelaySel", GDT_PROPERTY_TYPE_BOOLEAN,
                              NULL, false, "Stop Path Select"));
    
    RegisterProperty (TMU_GDT_PR_GATE_TIME,
        new UTL_GDT_PROPERTY ("ReadGateTime", GDT_PROPERTY_TYPE_DOUBLE,
                              "s", false, "FrequencyCounter Read Gate Time"));
    
    RegisterProperty (TMU_GDT_PR_PULSE_COUNT,
        new UTL_GDT_PROPERTY ("ReadPulseCount", GDT_PROPERTY_TYPE_UINT,
                              NULL, false, "FrequencyCounter Read Pulse Count"));
    
    RegisterProperty (TMU_GDT_PR_RESOLUTION,
        new UTL_GDT_PROPERTY ("ReadResolution", GDT_PROPERTY_TYPE_DOUBLE,
                              "Hz", false, "FrequencyCounter Read Resolution"));

    RegisterProperty (VIS72_TMU_GDT_PR_SIM_VALUE,
        PrGDT_SIMVALUE = new UTL_GDT_PROPERTY ("Simulated Value", GDT_PROPERTY_TYPE_DOUBLE,
                              "s", true, "Simulated Value"));
    
    RegisterProperty (VIS72_TMU_GDT_PR_SIM_VALUE_CMP,
        PrGDT_SIMVALUE_CMP = new UTL_GDT_PROPERTY ("Simulated Value Cmp", GDT_PROPERTY_TYPE_DOUBLE,
                              "V", true, "Simulated Value Read CmpState"));
    
    RegisterProperty (VIS72_TMU_GDT_PR_LED_TIMEOUT,
        new UTL_GDT_PROPERTY ("LedTimeout", GDT_PROPERTY_TYPE_BOOLEAN,
                              NULL, false, "Timeout occurred during the last measurement"));
    
    // Operations
    RegisterOperation(TMU_GDT_OP_MEASURE_START,
            new UTL_GDT_OPERATION("Start"));
    
    RegisterOperation(TMU_GDT_OP_MEASURE_READ,
            new UTL_GDT_OPERATION("Read Average"));
    
    RegisterOperation(VIS72_TMU_GDT_OP_READ_STATE,
            new UTL_GDT_OPERATION("Read CmpState"));
    
    RegisterOperation(TMU_GDT_OP_INITIALIZE,
            new UTL_GDT_OPERATION("Initialize"));
    
    InitializeSpecific();
    
    return 0;
}

void VIS72_TMU_GDT_Instrument::InitializeSpecific( void )
{
    //  register the GDT panel for the hardware types
    //
    if (VIS72_TMU_LB_DRIVER::GetHardwareType() != UTL_INVALID_HARDWARE_TYPE) {
        RegisterPanel( VIS72::TMU_LB::PHYSICAL_DRIVERNAME_PMVIx, TMU_GDT_PANEL_MAIN, new UTL_GDT_PANEL( "GDT_VIS72_TMU_Link", "PMVIx_TMU_Channel.xml", "TMU_PMVIx", VIS72_TMU_LB_DRIVER::GetHardwareType() ) );
    }

    //  register the all possible enum values for this physical GDT instrument

    //  Measure type enums
    LoadEnum( TMU_GDT_PR_MEASURE_TYPE,  0,  "FREQUENCY",        TMU_MEASURE_FREQUENCY );
    LoadEnum( TMU_GDT_PR_MEASURE_TYPE,  1,  "DUTY CYCLE",       TMU_MEASURE_DUTY_CYCLE );
    LoadEnum( TMU_GDT_PR_MEASURE_TYPE,  2,  "PERIOD",           TMU_MEASURE_PERIOD );
    LoadEnum( TMU_GDT_PR_MEASURE_TYPE,  3,  "DELAY",            TMU_MEASURE_DELAY );
    LoadEnum( TMU_GDT_PR_MEASURE_TYPE,  4,  "RISE TIME",        TMU_MEASURE_RISE_TIME );
    LoadEnum( TMU_GDT_PR_MEASURE_TYPE,  5,  "FALL TIME",        TMU_MEASURE_FALL_TIME );
    LoadEnum( TMU_GDT_PR_MEASURE_TYPE,  6,  "DIGITIZE",         TMU_MEASURE_DIGITIZED );
    LoadEnum( TMU_GDT_PR_MEASURE_TYPE,  7,  "PULSE WIDTH",      TMU_MEASURE_PULSE_WIDTH );
    LoadEnum( TMU_GDT_PR_MEASURE_TYPE,  8,  "FREQUENCY COUNTER",TMU_MEASURE_FREQUENCY_COUNTER );

    //  Measure mode enums
    LoadEnum( TMU_GDT_PR_MEASURE_MODE,  0,  "VOLTAGE",  TMU_MEASURE_VOLTAGE );
    LoadEnum( TMU_GDT_PR_MEASURE_MODE,  1,  "CURRENT",  TMU_MEASURE_CURRENT );

    //  trigger type enums
    LoadEnum( TMU_GDT_PR_TRIGGER_TYPE,  0,  "TMU_TRIGGER_IMMEDIATE",    TMU_TRIGGER_IMMEDIATE );
    LoadEnum( TMU_GDT_PR_TRIGGER_TYPE,  1,  "TMU_TRIGGER_ON_PIN",       TMU_TRIGGER_ON_PIN );
    LoadEnum( TMU_GDT_PR_TRIGGER_TYPE,  2,  "TMU_TRIGGER_ON_SYNCREF",   TMU_TRIGGER_ON_SYNCREF );

    //start edge enums
    LoadEnum( TMU_GDT_PR_START_EDGE,    0,  "RISE",  TMU_RISING_EDGE );
    LoadEnum( TMU_GDT_PR_START_EDGE,    1,  "FALL", TMU_FALLING_EDGE);

    //start direct comparator enums
    LoadEnum( TMU_GDT_PR_START_DIRECT_COMPARATOR,   0,  "HIGH",  TMU_CMP_HIGH );
    LoadEnum( TMU_GDT_PR_START_DIRECT_COMPARATOR,   1,  "LOW",   TMU_CMP_LOW  );

    //stop edge enums
    LoadEnum( TMU_GDT_PR_STOP_EDGE,     0,  "RISE",  TMU_RISING_EDGE );
    LoadEnum( TMU_GDT_PR_STOP_EDGE,     1,  "FALL", TMU_FALLING_EDGE);

    //stop direct comparator enums
    LoadEnum( TMU_GDT_PR_STOP_DIRECT_COMPARATOR,    0,  "HIGH",  TMU_CMP_HIGH );
    LoadEnum( TMU_GDT_PR_STOP_DIRECT_COMPARATOR,    1,  "LOW",   TMU_CMP_LOW  );

    // digitize
    LoadEnum( TMU_GDT_PR_DIGITIZE_MODE,    0,  "Absolute",  TMU_DIGITIZE_ABSOLUTE );
    LoadEnum( TMU_GDT_PR_DIGITIZE_MODE,    1,  "Relative",  TMU_DIGITIZE_RELATIVE  );

}
