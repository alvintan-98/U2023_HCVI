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

#include "PHX_VIS72.h"
#include "vis72_tmu_lb_pr_misc.h"
#include "vis72_tmu_lb_pr_measure_setup.h"
#include "vis72_tmu_lb_pr_samples.h"
#include "vis72_tmu_lb_pr_trigger.h"
#include "vis72_tmu_lb_pr_startstop.h"
#include "vis72_tmu_lb_pr_measure.h"

namespace VIS72_TMU_LB
{
    extern UTL_PROPERTY_MANAGER* ThePropertyManager;
}

using namespace VIS72_TMU_LB;
using namespace VIS72::TMU_LB;
using namespace LTXC::PHX_VIS72::SEG1::HAWK;

VIS72_TMU_PR_MEASURE_SETUP::VIS72_TMU_PR_MEASURE_SETUP (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
        : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags), PrVis72TmuSamples(nullptr), PrVis72TmuTriggerEventDelay(nullptr), PrVis72TmuHardwareTSUMode(nullptr), 
        PrVis72TmuStartComparator(nullptr), PrVis72TmuStartEdge(nullptr), PrVis72TmuStopComparator(nullptr), PrVis72TmuStopEdge(nullptr), PrVis72TmuSyncRefLineInternal(nullptr),
        PrVis72TmuMeasureDelayRefPin(nullptr), PrVis72TmuDigitizeMode(nullptr), PrVis72TmuMeasureType(nullptr), PrVis72TmuMeasureDelayRefPgid(nullptr)
{
}

void VIS72_TMU_PR_MEASURE_SETUP::setProperties(VIS72_TMU_PR_SAMPLES* prVis72TmuSamples, VIS72_TMU_PR_TRIGGER_EVENT_DELAY* prVis72TmuTriggerEventDelay, VIS72_TMU_PR_HARDWARE_TSU_LB_MODE* prVis72TmuHardwareTSUMode,
                    VIS72_TMU_PR_START_COMPARATOR* prVis72TmuStartComparator, VIS72_TMU_PR_START_EDGE* prVis72TmuStartEdge, VIS72_TMU_PR_STOP_COMPARATOR* prVis72TmuStopComparator, 
                    VIS72_TMU_PR_STOP_EDGE* prVis72TmuStopEdge, VIS72_TMU_PR_SYNCREF_LINE_INTRNL* prVis72TmuSyncRefLineInternal, VIS72_TMU_PR_MEASUREDELAY_REFPIN* prVis72TmuMeasureDelayRefPin,
                    VIS72_TMU_PR_DIGITIZE_MODE* prVis72TmuDigitizeMode, VIS72_TMU_PR_MEASURE_TYPE* prVis72TmuMeasureType, VIS72_TMU_PR_MEASUREDELAY_REF_PGID* prVis72TmuMeasureDelayRefPgid)
{
    PrVis72TmuSamples = prVis72TmuSamples;
    PrVis72TmuTriggerEventDelay = prVis72TmuTriggerEventDelay;
    PrVis72TmuHardwareTSUMode = prVis72TmuHardwareTSUMode;
    PrVis72TmuStartComparator = prVis72TmuStartComparator;
    PrVis72TmuStartEdge = prVis72TmuStartEdge;
    PrVis72TmuStopComparator = prVis72TmuStopComparator;
    PrVis72TmuStopEdge = prVis72TmuStopEdge;
    PrVis72TmuSyncRefLineInternal = prVis72TmuSyncRefLineInternal;
    PrVis72TmuMeasureDelayRefPin = prVis72TmuMeasureDelayRefPin;
    PrVis72TmuDigitizeMode = prVis72TmuDigitizeMode;
    PrVis72TmuMeasureType = prVis72TmuMeasureType;
    PrVis72TmuMeasureDelayRefPgid = prVis72TmuMeasureDelayRefPgid;
}

bool VIS72_TMU_PR_MEASURE_SETUP::CheckSamples(const utl_IPinML& pins, const UTL_TMU_MEASURE_STRUCT& value, const VIS72_TMU_PR_SAMPLES* PrVis72TmuSamples, 
                                              const VIS72_TMU_PR_TRIGGER_EVENT_DELAY* PrVis72TmuTriggerEventDelay)
{
    unsigned int min_value = VIS72::TMU_LB::MIN_SAMPLES_TSU;
    unsigned int max_value = VIS72::TMU_LB::MAX_SAMPLES_TSU;
    bool check_EventDelay = true;
    
    PrVis72TmuSamples->GetSampleConstraints(value.Type, min_value, max_value);
    switch(value.Type)
    {
        case TMU_MEASURE_FREQUENCY:
        case TMU_MEASURE_PERIOD:
        case TMU_MEASURE_DIGITIZED:
            // TriggerEventDelay not applied to Frequence, Period or Digitize measure
            check_EventDelay = false;
            break;
        case TMU_MEASURE_DUTY_CYCLE:
        case TMU_MEASURE_RISE_TIME:
        case TMU_MEASURE_FALL_TIME:
        case TMU_MEASURE_DELAY:
        case TMU_MEASURE_PULSE_WIDTH:
        default:
            break;
    }
    
    if(value.Samples != UTL_VOID)
    {
        if(!check_EventDelay && (value.Samples.GetDataConfig() == SV_SCALAR_S))
        {
            unsigned int samples = value.Samples.GetScalarValue();
            if ( samples < min_value || samples > max_value)
            {
                std::ostringstream errmsg("");
                errmsg << VIS72_TMU_SUPPORT::GetHardwareTypeName(pins) << ": ";
                errmsg << "Sample count outside allowed range.";
                errmsg << " Measure Type: " << value.Type;
                errmsg << ", Minimum value: " << min_value;
                errmsg << ", Maximum value: " << max_value;
                
                UTL_ReportError(
                    UTL_ERR_PARAMETER_OUT_OF_RANGE,
                    errmsg.str().c_str(),
                    *ThePropertyManager->GetCurrentPins(),
                    NO_SITES,
                    UnsignedS(samples),
                    __FILE__,
                    __LINE__);
                return false;
            }
        }
        else
        {
            utl_IPinMLIter          piter;
            utl_IRUnsignedM1DIter   expIter( value.Samples,    piter );
            for (piter = pins.Begin(); !piter.End(); ++piter)
            {
                if(check_EventDelay)
                {
                    unsigned int EventDelay = PrVis72TmuTriggerEventDelay->GetCache((*piter).GetInstance());            
                    if ( (EventDelay + (*expIter)) < min_value || (EventDelay + (*expIter)) > max_value)
                    {
                        std::ostringstream errmsg("");
                        errmsg << VIS72_TMU_SUPPORT::GetHardwareTypeName(pins) << ": ";
                        errmsg << "Sum of Sample count and TriggerEventDelay outside allowed range.";
                        errmsg << " Measure Type: " << value.Type;
                        errmsg << ", Samples: " << (*expIter);
                        errmsg << ", TriggerEventDelay: " << EventDelay;
                        errmsg << ", Minimum value: " << min_value;
                        errmsg << ", Maximum value: " << max_value;

                        UTL_ReportError(
                            UTL_ERR_PARAMETER_OUT_OF_RANGE,
                            errmsg.str().c_str(),
                            *ThePropertyManager->GetCurrentPins(),
                            NO_SITES,
                            UnsignedS(EventDelay + (*expIter)),
                            __FILE__,
                            __LINE__);
                        return false;
                    }
                }
                else
                {
                    if ( (*expIter) < min_value || (*expIter) > max_value)
                    {
                        std::ostringstream errmsg("");
                        errmsg << VIS72_TMU_SUPPORT::GetHardwareTypeName(pins) << ": ";
                        errmsg << "Sample count outside allowed range.";
                        errmsg << " Measure Type: " << value.Type;
                        errmsg << ", Minimum value: " << min_value;
                        errmsg << ", Maximum value: " << max_value;

                        UTL_ReportError(
                            UTL_ERR_PARAMETER_OUT_OF_RANGE,
                            errmsg.str().c_str(),
                            *ThePropertyManager->GetCurrentPins(),
                            NO_SITES,
                            UnsignedS(*expIter),
                            __FILE__,
                            __LINE__);
                        return false;
                    }
                }
            }
        }
    }
    
    return true;
}

bool VIS72_TMU_PR_MEASURE_SETUP::CheckExpectedFrequency(const utl_IPinML& pins, const UTL_TMU_MEASURE_STRUCT& value)
{
    if (value.ExpectedFreq.GetDataConfig() == SV_SCALAR_S)
    {
        double freq = value.ExpectedFreq.GetScalarValue();
        if ( freq < MIN_EXPECTED_FREQ || freq > MAX_EXPECTED_FREQ)
        {
            std::stringstream s;
            s << VIS72_TMU_SUPPORT::GetHardwareTypeName(pins) << ": Expected frequency outside allowed range.";
            UTL_ReportError(
                UTL_ERR_PARAMETER_OUT_OF_RANGE,
                s.str().c_str(),
                *ThePropertyManager->GetCurrentPins(),
                NO_SITES,
                FloatS(freq),
                __FILE__,
                __LINE__);
            return false;
        }
    }
    else
    {
        utl_IPinMLIter          piter;
        utl_IRFloatM1DIter      expIter( value.ExpectedFreq,    piter );
        for (piter = pins.Begin(); !piter.End(); ++piter)
        {
            if ( (*expIter) < MIN_EXPECTED_FREQ || (*expIter) > MAX_EXPECTED_FREQ)
            {
                std::stringstream s;
                s << VIS72_TMU_SUPPORT::GetHardwareTypeName(pins) << ": Expected frequency outside allowed range.";
                UTL_ReportError(
                    UTL_ERR_PARAMETER_OUT_OF_RANGE,
                    s.str().c_str(),
                    *ThePropertyManager->GetCurrentPins(),
                    NO_SITES,
                    FloatS(*expIter),
                    __FILE__,
                    __LINE__);
                return false;
            }
        }
    }

    return true;
}

bool VIS72_TMU_PR_MEASURE_SETUP::CheckStartEdge(const utl_IPinML& pins,const UTL_TMU_MEASURE_STRUCT& value)
{
    if ( value.StartEdge == UTL_VOID )
    {
        return true;
    }

    EnumM1D<UTL::TMU_EDGE_TYPE> edgeTypes(pins.GetNumPins(), EnumM<UTL::TMU_EDGE_TYPE>( value.StartEdge ));
    return ThePropertyManager->ValidateProperty(TMU_PR_START_EDGE,pins,edgeTypes);
}

bool VIS72_TMU_PR_MEASURE_SETUP::CheckStartEdgeAndComparators(const utl_IPinML& pins,const UTL_TMU_MEASURE_STRUCT& value)
{
    EnumM1D<UTL::TMU_EDGE_TYPE> startEdges(pins.GetNumPins(), EnumM<UTL::TMU_EDGE_TYPE>(value.StartEdge ));
    if (ThePropertyManager->ValidateProperty(TMU_PR_START_EDGE, pins,startEdges))
    {
        EnumM1D<UTL::TMU_COMPARATOR> startCmp(pins.GetNumPins(), EnumM<UTL::TMU_COMPARATOR>(value.StartComparator));
        if (ThePropertyManager->ValidateProperty(TMU_PR_START_COMPARATOR, pins,startCmp))
        {
            EnumM1D<UTL::TMU_COMPARATOR> stopCmp(pins.GetNumPins(), EnumM<UTL::TMU_COMPARATOR>(value.StopComparator));
            return ThePropertyManager->ValidateProperty( TMU_PR_STOP_COMPARATOR, pins,stopCmp);
        }
    }

    return false;;
}

bool VIS72_TMU_PR_MEASURE_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    const UTL_TMU_MEASURE_STRUCT& st = static_cast<const UTL_TMU_MEASURE_STRUCT&>(value);

    if(!CheckSamples(pins, st, PrVis72TmuSamples, PrVis72TmuTriggerEventDelay))
    {
        // Add return false for failure case
        return false;
    }
    
    switch(st.Task)
    {
        case UTL_TMU_ATOMIC_MEASURE_FREQUENCY_TASK:
        case UTL_TMU_MEASURE_FREQUENCY_TASK:
            if (!CheckExpectedFrequency(pins, st) || !CheckStartEdge(pins,st))
            {
                return false;
            }
            break;
        case UTL_TMU_ATOMIC_MEASURE_PERIOD_TASK:
        case UTL_TMU_MEASURE_PERIOD_TASK:
        case UTL_TMU_ATOMIC_MEASURE_DUTYCYCLE_TASK:
        case UTL_TMU_MEASURE_DUTYCYCLE_TASK:
        case UTL_TMU_ATOMIC_MEASURE_DIGITIZE_TASK:
        case UTL_TMU_MEASURE_DIGITIZE_TASK:
            if (!CheckExpectedFrequency(pins, st) || !CheckStartEdge(pins,st))
            {
                return false;
            }
            break;

        case UTL_TMU_ATOMIC_MEASURE_RISETIME_TASK:
        case UTL_TMU_MEASURE_RISETIME_TASK:
        case UTL_TMU_ATOMIC_MEASURE_FALLTIME_TASK:
        case UTL_TMU_MEASURE_FALLTIME_TASK:
            break;

        case UTL_TMU_ATOMIC_MEASURE_DELAY_TASK:
        case UTL_TMU_MEASURE_DELAY_TASK:
            {
                if(pins.GetNumPins() != st.RefPins.GetNumPins())
                {
                    std::stringstream s;
                    s << VIS72_TMU_SUPPORT::GetHardwareTypeName(pins) << ": Number of pins in the pin selection does not match the number of refPins provided";
                    UTL_ReportError(
                            UTL_ERR_INVALID_PARAMETER,
                            s.str().c_str(),
                            *ThePropertyManager->GetCurrentPins(),
                            NO_SITES,
                            st.RefPins,
                            __FILE__,
                            __LINE__);
                    return false;
                }
                if(!st.RefPins.Valid())
                {
                    // unreachable: block by pins.GetNumPins() != st.RefPins.GetNumPins()
                    std::stringstream s;
                    s << VIS72_TMU_SUPPORT::GetHardwareTypeName(pins) << ": Unknown or invalid refPin";
                    UTL_ReportError(
                        UTL_ERR_INVALID_PIN,
                        s.str().c_str(),
                        *ThePropertyManager->GetCurrentPins(),
                        NO_SITES,
                        st.RefPins,
                        __FILE__,
                        __LINE__);
                }
                
                // check for valid combinations
                utl_IPinML refPins;
                refPins     = UTL_GetInternalPinML(st.RefPins);
                
                utl_IPinMLIter piter;
                for (piter = pins.Begin(); !piter.End(); ++piter)
                {
                    const utl_PinSRec& pinSRec = *piter;
                    SITE pinSite = pinSRec.GetSite();
                    int pinIndex = pinSRec.GetPinIndex();
                    const utl_PinSRec& refPinsSRec = refPins.GetPinRec(pinSite, pinIndex);

                    const int pin_sl = pinSRec.GetBoardSlot();
                    const int ref_sl = refPinsSRec.GetBoardSlot();
                    const int pin_sb = pinSRec.GetBoardChannel() / 40;
                    const int ref_sb = refPinsSRec.GetBoardChannel() / 40;

                    if((pin_sl != ref_sl) || (pin_sb != ref_sb))
                    {
                        std::stringstream s;
                        s << VIS72_TMU_SUPPORT::GetHardwareTypeName(pins) << ": The pin and its refpin must be on the same slot and segment";
                        UTL_ReportError(
                          UTL_ERR_INVALID_PARAMETER,
                          s.str().c_str(),
                          pinSRec.GetPinName(),
                          pinSRec.GetSite(),
                          refPinsSRec.GetPinName(),
                          __FILE__,
                          __LINE__);
                    }
                }
                if (!CheckStartEdgeAndComparators(pins,st) || !CheckSamples(pins, st, PrVis72TmuSamples, PrVis72TmuTriggerEventDelay))
                {
                    return false;
                }
            }
            break;
        
        case UTL_TMU_ATOMIC_MEASURE_PULSEWIDTH_TASK:
        case UTL_TMU_MEASURE_PULSEWIDTH_TASK:
            if (!CheckStartEdgeAndComparators(pins,st) || !CheckSamples(pins, st, PrVis72TmuSamples, PrVis72TmuTriggerEventDelay))
            {
                return false;
            }
            break;

        default:
            // unreachable: no access from tmu.cpp
            std::stringstream s;
            s << VIS72_TMU_SUPPORT::GetHardwareTypeName(pins) << ": Unsupported API (PMVI TMU MEASURESETUP)";
            UTL_ReportError(
                    UTL_ERR_INVALID_PARAMETER,
                    s.str().c_str(),
                    NO_SITES,IntS(st.Task),__FILE__, __LINE__);
          return false;
    }

    return true;
}

void VIS72_TMU_PR_MEASURE_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    const UTL_TMU_MEASURE_STRUCT& st = static_cast<const UTL_TMU_MEASURE_STRUCT&>(value);
    
    switch(st.Task)
    {
        case UTL_TMU_ATOMIC_MEASURE_FREQUENCY_TASK:
        case UTL_TMU_MEASURE_FREQUENCY_TASK:
        case UTL_TMU_ATOMIC_MEASURE_PERIOD_TASK:
        case UTL_TMU_MEASURE_PERIOD_TASK:
            WriteMeasureFrequencyOrPeriod(pins,st);
            break;

        case UTL_TMU_ATOMIC_MEASURE_RISETIME_TASK:
        case UTL_TMU_MEASURE_RISETIME_TASK:
            WriteMeasureRiseTime(pins,st);
            break;

        case UTL_TMU_ATOMIC_MEASURE_FALLTIME_TASK:
        case UTL_TMU_MEASURE_FALLTIME_TASK:
            WriteMeasureFallTime(pins,st);
            break;

        case UTL_TMU_ATOMIC_MEASURE_PULSEWIDTH_TASK:
        case UTL_TMU_MEASURE_PULSEWIDTH_TASK:
            WriteMeasurePulseWidth(pins, st);
            break;

        case UTL_TMU_ATOMIC_MEASURE_DELAY_TASK:
        case UTL_TMU_MEASURE_DELAY_TASK:
            WriteMeasureDelay(pins,st);
            break;

        case UTL_TMU_ATOMIC_MEASURE_DUTYCYCLE_TASK:
        case UTL_TMU_MEASURE_DUTYCYCLE_TASK:
            WriteMeasureDutyCycle(pins,st);
            break;

        case UTL_TMU_ATOMIC_MEASURE_DIGITIZE_TASK:
        case UTL_TMU_MEASURE_DIGITIZE_TASK:
            WriteMeasureDigitize(pins,st);
            break;

        default:
            // unreachable: no access from tmu.cpp
            std::stringstream s;
            s << VIS72_TMU_SUPPORT::GetHardwareTypeName(pins) << ": Unsupported API (PMVI TMU MEASURESETUP)";
            UTL_ReportError(
                    UTL_ERR_INVALID_PARAMETER,
                    s.str().c_str(),
                    NO_SITES,IntS(st.Task),__FILE__, __LINE__);
        }
}

void VIS72_TMU_PR_MEASURE_SETUP::WriteMeasureFrequencyOrPeriod(const utl_IPinML& pins, const UTL_TMU_MEASURE_STRUCT& value)
{
    int start_edge;
    UnsignedM1D samples(pins.GetNumPins());
    
    if(value.Samples != UTL_VOID)
    {
        samples = value.Samples;
    }
    else
    {
        samples = 1;
    }
    
    if(value.StartEdge != UTL_VOID)
    {
        start_edge  = value.StartEdge;
    }
    else
    {
        start_edge  = TMU_RISING_EDGE;
    }
    
    utl_IPinMLIter piter;
    utl_IRUnsignedM1DIter it_sampels(samples, piter);
    for (piter = pins.Begin(); !piter.End(); ++piter)
    {
        const int instance = (*piter).GetInstance();
        // update measure type
        PrVis72TmuMeasureType->SetCache(instance, value.Type);
        // update user samples
        PrVis72TmuSamples->SetCache(instance, (*it_sampels));
        // update the events that should be enabled on start
        if(TMU_RISING_EDGE == start_edge)
        {
            PrVis72TmuHardwareTSUMode->SetCache(instance, TSU_LB_MODE_CHR);
        }
        else
        {
            PrVis72TmuHardwareTSUMode->SetCache(instance, TSU_LB_MODE_CHF);
        }
        // update the selected edge
        PrVis72TmuStartEdge->SetCache(instance, start_edge);
        // frequency and period are always on high
        PrVis72TmuStartComparator->SetCache(instance, TMU_CMP_HIGH);             
    }
}

void VIS72_TMU_PR_MEASURE_SETUP::WriteMeasureRiseTime(const utl_IPinML& pins, const UTL_TMU_MEASURE_STRUCT& value)
{
    UnsignedM1D samples(pins.GetNumPins());
    
    if(value.Samples != UTL_VOID)
    {
        samples = value.Samples;
    }
    else
    {
        samples = 1;
    }
    
    utl_IPinMLIter piter;
    utl_IRUnsignedM1DIter it_sampels(samples, piter);
    for (piter = pins.Begin(); !piter.End(); ++piter)
    {
        const int instance = (*piter).GetInstance();
        // update measure type
        PrVis72TmuMeasureType->SetCache(instance, value.Type);                   
        // update user samples
        PrVis72TmuSamples->SetCache(instance, (*it_sampels));                   
        // update the events that should be enabled on start
        PrVis72TmuHardwareTSUMode->SetCache(instance, TSU_LB_MODE_CLR | TSU_LB_MODE_CHR);
        // fixed settings for a rise time measure
        PrVis72TmuStartComparator->SetCache(instance, TMU_CMP_LOW);             
        PrVis72TmuStartEdge->SetCache(instance, TMU_RISING_EDGE);
        PrVis72TmuStopComparator->SetCache(instance, TMU_CMP_HIGH);
        PrVis72TmuStopEdge->SetCache(instance, TMU_RISING_EDGE);
    }
}

void VIS72_TMU_PR_MEASURE_SETUP::WriteMeasureFallTime(const utl_IPinML& pins, const UTL_TMU_MEASURE_STRUCT& value)
{
    UnsignedM1D samples(pins.GetNumPins());
    
    if(value.Samples != UTL_VOID)
    {
        samples = value.Samples;
    }
    else
    {
        samples = 1;
    }
    
    utl_IPinMLIter piter;
    utl_IRUnsignedM1DIter it_sampels(samples, piter);
    for (piter = pins.Begin(); !piter.End(); ++piter)
    {
        const int instance = (*piter).GetInstance();
        // update measure type
        PrVis72TmuMeasureType->SetCache(instance, value.Type); 
        // update user samples
        PrVis72TmuSamples->SetCache(instance, (*it_sampels));
        // update the events that should be enabled on start
        PrVis72TmuHardwareTSUMode->SetCache(instance, TSU_LB_MODE_CLF | TSU_LB_MODE_CHF);
        // fixed settings for a fall time measure
        PrVis72TmuStartComparator->SetCache(instance, TMU_CMP_HIGH);
        PrVis72TmuStartEdge->SetCache(instance, TMU_FALLING_EDGE);
        PrVis72TmuStopComparator->SetCache(instance, TMU_CMP_LOW);
        PrVis72TmuStopEdge->SetCache(instance, TMU_FALLING_EDGE);
    }
}

void VIS72_TMU_PR_MEASURE_SETUP::WriteMeasurePulseWidth(const utl_IPinML& pins, const UTL_TMU_MEASURE_STRUCT& value)
{
    UnsignedM1D samples(pins.GetNumPins());
    if(value.Samples != UTL_VOID)
    {
        samples = value.Samples;
    }
    else
    {
        samples = 1;
    }
    
    utl_IPinMLIter piter;
    utl_IRUnsignedM1DIter it_sampels(samples, piter);
    for (piter = pins.Begin(); !piter.End(); ++piter)
    {
        unsigned int tsumode = 0x0;  // transitions to enable
        const int instance = (*piter).GetInstance();
        // update measure type
        PrVis72TmuMeasureType->SetCache(instance, value.Type); 
        // update user samples
        PrVis72TmuSamples->SetCache(instance, (*it_sampels));
        // update the events that should be enabled on start
        if(TMU_RISING_EDGE == value.StartEdge)
        {
            tsumode |= (TMU_CMP_HIGH == value.StartComparator) ? TSU_LB_MODE_CHR : TSU_LB_MODE_CLR;
            tsumode |= (TMU_CMP_HIGH == value.StopComparator)  ? TSU_LB_MODE_CHF : TSU_LB_MODE_CLF;
        }
        else
        {
            tsumode |= (TMU_CMP_HIGH == value.StartComparator) ? TSU_LB_MODE_CHF : TSU_LB_MODE_CLF;
            tsumode |= (TMU_CMP_HIGH == value.StopComparator)  ? TSU_LB_MODE_CHR : TSU_LB_MODE_CLR;
        }
        PrVis72TmuHardwareTSUMode->SetCache(instance, tsumode);
        // store the provided edge and comparator settings
        PrVis72TmuStartComparator->SetCache(instance, value.StartComparator);
        PrVis72TmuStopComparator->SetCache(instance, value.StopComparator);
        PrVis72TmuStartEdge->SetCache(instance, value.StartEdge);
        // invert the stop edge
        if(TMU_RISING_EDGE == value.StartEdge)
        {
            PrVis72TmuStopEdge->SetCache(instance, TMU_FALLING_EDGE);
        }
        else
        {
            PrVis72TmuStopEdge->SetCache(instance, TMU_RISING_EDGE);
        }
    }
}

void VIS72_TMU_PR_MEASURE_SETUP::WriteMeasureDelay(const utl_IPinML& pins, const UTL_TMU_MEASURE_STRUCT& value)
{
    UnsignedM1D samples(pins.GetNumPins());
    utl_IPinML refPins;
    
    if(value.Samples != UTL_VOID)
    {
        samples = value.Samples;
    }
    else
    {
        samples = 1;
    }
    
    refPins     = UTL_GetInternalPinML(value.RefPins);

    LTXC::Core::Resource sectionFilter("PHX_PMVIx"); // Default filter is all PMVI pins.
    LTXC::Core::RegisterBus *hwSegment(pins.GetFilteredTesterBusResource().currRegisterBus());
    if (hwSegment)
    {
        sectionFilter &= hwSegment->getRsrcId(); // Scope to given HW section.
    }
    refPins.FilterToTesterBusRsrc(sectionFilter);  // This only shrinks the current selection, it never grows it.
    
    utl_IPinMLIter piter;
    utl_IRUnsignedM1DIter it_sampels(samples, piter);
    utl_IPinMLIter it_refpins = refPins.Begin();
    for (piter = pins.Begin(); !piter.End() && !it_refpins.End(); ++piter, ++it_refpins)
    {
        unsigned int tsumode = 0x0;  // transitions to enable
        const int instance_Pin = (*piter).GetInstance();
        const int instance_RefPin = (*it_refpins).GetInstance();
        
        const int pin_pgid = (*piter).GetPgid();
        const int ref_pgid = (*it_refpins).GetPgid();
        
        // PINS
        // update measure type
        PrVis72TmuMeasureType->SetCache(instance_Pin, value.Type); 
        // update user samples
        PrVis72TmuSamples->SetCache(instance_Pin, (*it_sampels));
        // store the refpin resource instance
        PrVis72TmuSyncRefLineInternal->SetCache(instance_Pin, instance_RefPin);
        // update the events that should be enabled on start
        if(TMU_RISING_EDGE == value.StopEdge)
        {
            tsumode = (TMU_CMP_HIGH == value.StopComparator) ? TSU_LB_MODE_CHR : TSU_LB_MODE_CLR;
        }
        else
        {
            tsumode = (TMU_CMP_HIGH == value.StopComparator) ? TSU_LB_MODE_CHF : TSU_LB_MODE_CLF;
        }
        PrVis72TmuHardwareTSUMode->SetCache(instance_Pin, tsumode);
        // store the provided edge and comparator settings
        PrVis72TmuStartEdge->SetCache(instance_Pin, value.StartEdge);
        PrVis72TmuStartComparator->SetCache(instance_Pin, value.StartComparator);
        PrVis72TmuStopEdge->SetCache(instance_Pin, value.StopEdge);
        PrVis72TmuStopComparator->SetCache(instance_Pin, value.StopComparator);
        // store the refPin resource name
        PrVis72TmuMeasureDelayRefPin->SetCache(instance_Pin, (*it_refpins).GetPinName());
        PrVis72TmuMeasureDelayRefPgid->SetCache(instance_Pin, ref_pgid);
        
        //REFPINS
        // update measure type
        PrVis72TmuMeasureType->SetCache(instance_RefPin, value.Type); 
        // update user samples
        PrVis72TmuSamples->SetCache(instance_RefPin, (*it_sampels));
        // update the events that should be enabled on start
        if(TMU_RISING_EDGE == value.StartEdge)
        {
            tsumode = (TMU_CMP_HIGH == value.StartComparator) ? TSU_LB_MODE_CHR : TSU_LB_MODE_CLR;
        }
        else
        {
            tsumode = (TMU_CMP_HIGH == value.StartComparator) ? TSU_LB_MODE_CHF : TSU_LB_MODE_CLF;
        }
        PrVis72TmuHardwareTSUMode->SetCache(instance_RefPin, tsumode);
        // store the refpin resource instance
        PrVis72TmuSyncRefLineInternal->SetCache(instance_RefPin, instance_Pin);
        // store the provided edge and comparator settings
        PrVis72TmuStartEdge->SetCache(instance_RefPin, value.StartEdge);
        PrVis72TmuStartComparator->SetCache(instance_RefPin, value.StartComparator);
        PrVis72TmuStopEdge->SetCache(instance_RefPin, value.StopEdge);
        PrVis72TmuStopComparator->SetCache(instance_RefPin, value.StopComparator);
        // store the pin resource name
        PrVis72TmuMeasureDelayRefPin->SetCache(instance_RefPin, (*piter).GetPinName());
        PrVis72TmuMeasureDelayRefPgid->SetCache(instance_RefPin, pin_pgid);
    }
}

void VIS72_TMU_PR_MEASURE_SETUP::WriteMeasureDutyCycle(const utl_IPinML& pins, const UTL_TMU_MEASURE_STRUCT& value)
{
    int start_edge;
    UnsignedM1D samples(pins.GetNumPins());
    
    if(value.Samples != UTL_VOID)
    {
        samples = value.Samples;
    }
    else
    {
        samples = 1;
    }
    
    if(value.StartEdge != UTL_VOID)
    {
        start_edge  = value.StartEdge;
    }
    else
    {
        start_edge  = TMU_RISING_EDGE;
    }
    
    utl_IPinMLIter piter;
    utl_IRUnsignedM1DIter it_sampels(samples, piter);
    for (piter = pins.Begin(); !piter.End(); ++piter)
    {
        const int instance = (*piter).GetInstance();
        // update measure type
        PrVis72TmuMeasureType->SetCache(instance, value.Type); 
        // update user samples
        PrVis72TmuSamples->SetCache(instance, (*it_sampels));
        // update the events that should be enabled on start
        PrVis72TmuHardwareTSUMode->SetCache(instance, TSU_LB_MODE_CHF | TSU_LB_MODE_CHR);
        // fixed settings for a fall time measure
        PrVis72TmuStartComparator->SetCache(instance, TMU_CMP_HIGH);
        // store the provided edge
        PrVis72TmuStartEdge->SetCache(instance, start_edge);
    }
}

void VIS72_TMU_PR_MEASURE_SETUP::WriteMeasureDigitize(const utl_IPinML& pins, const UTL_TMU_MEASURE_STRUCT& value)
{
    int start_edge;
    UnsignedM1D samples(pins.GetNumPins());
    
    if(value.Samples != UTL_VOID)
    {
        samples = value.Samples;
    }
    else
    {
        samples = 1;
    }
    
    if(value.StartEdge != UTL_VOID)
    {
        start_edge  = value.StartEdge;
    }
    else
    {
        start_edge  = TMU_RISING_EDGE;
    }
    
    utl_IPinMLIter piter;
    utl_IRUnsignedM1DIter it_sampels(samples, piter);
    for (piter = pins.Begin(); !piter.End(); ++piter)
    {
        const int instance = (*piter).GetInstance();
        // update measure type
        PrVis72TmuMeasureType->SetCache(instance, value.Type); 
        // update user samples
        PrVis72TmuSamples->SetCache(instance, (*it_sampels));
        // update the events that should be enabled on start
        PrVis72TmuHardwareTSUMode->SetCache(instance, TSU_LB_MODE_CHF | TSU_LB_MODE_CHR);
        // store the provided digitize mode
        PrVis72TmuDigitizeMode->SetCache( instance, value.Mode );
        // store the provided edge
        PrVis72TmuStartEdge->SetCache(instance, start_edge);
    }
}
