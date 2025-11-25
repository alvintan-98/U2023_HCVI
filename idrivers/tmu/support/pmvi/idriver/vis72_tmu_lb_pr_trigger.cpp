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
#include "vis72_tmu_lb_pr_trigger.h"
#include "vis72_tmu_lb_pr_measure.h"
#include "vis72_tmu_lb_pr_samples.h"
#include "vis72_tmu_lb_pr_startstop.h"
#include "vis72_tmu_lb_pr_misc.h"

namespace VIS72_TMU_LB
{
    extern UTL_PROPERTY_MANAGER* ThePropertyManager;
}

using namespace VIS72_TMU_LB;
using namespace LTXC::PHX_VIS72::SEG1::HAWK;
using namespace VIS72::TMU_LB;

//--------------------------------------------------------------------------------------------
// VIS72_TMU_PR_TRIGGER_DELAY_SETUP
//--------------------------------------------------------------------------------------------
VIS72_TMU_PR_TRIGGER_DELAY_SETUP::VIS72_TMU_PR_TRIGGER_DELAY_SETUP (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
        : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags), PrVis72TmuTriggerTimeDelay(nullptr), PrVis72TmuMeasureType(nullptr), PrVis72TmuSamples(nullptr), PrVis72TmuTriggerEventDelay(nullptr)
{
}

void VIS72_TMU_PR_TRIGGER_DELAY_SETUP::setPropertiesAndCriteria(VIS72_TMU_PR_TRIGGER_TIME_DELAY* prVis72TmuTriggerTimeDelay, VIS72_TMU_PR_MEASURE_TYPE* prVis72TmuMeasureType, 
                                VIS72_TMU_PR_SAMPLES* prVis72TmuSamples, VIS72_TMU_PR_TRIGGER_EVENT_DELAY* prVis72TmuTriggerEventDelay)
{
    PrVis72TmuTriggerTimeDelay = prVis72TmuTriggerTimeDelay;
    PrVis72TmuMeasureType = prVis72TmuMeasureType;
    PrVis72TmuSamples = prVis72TmuSamples;
    PrVis72TmuTriggerEventDelay = prVis72TmuTriggerEventDelay;
    SetupCriteria();
}

bool VIS72_TMU_PR_TRIGGER_DELAY_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    bool validationResult = false;

    const UTL_TMU_TRIGGER_DELAY_STRUCT& st = static_cast<const UTL_TMU_TRIGGER_DELAY_STRUCT&>(value);

    switch(st.Task)
    {
    case UTL_TMU_TIME_DELAY_TASK:
        validationResult = ThePropertyManager->ValidateProperty( TMU_PR_TRIGGER_TIME_DELAY, pins, st.TimeDelay );
        break;

    case UTL_TMU_EVENT_DELAY_TASK:
        validationResult = ThePropertyManager->ValidateProperty( TMU_PR_TRIGGER_EVENT_DELAY, pins, st.EventDelay );
        break;

    default:
        // unreachable: no acess from tmu.cpp
        std::stringstream s;
        s << VIS72_TMU_SUPPORT::GetHardwareTypeName(pins) << ": Unsupported API (PMVI TMU TRIGGERDELAY SETUP)";
        UTL_ReportError( UTL_ERR_INVALID_PARAMETER, s.str().c_str(), NO_SITES, IntS(st.Task), __FILE__, __LINE__);
        break;
    }

    return validationResult;
}

void VIS72_TMU_PR_TRIGGER_DELAY_SETUP::SetupCriteria()
{
    assert(NULL != PrVis72TmuTriggerTimeDelay);

    m_Criteria_TimeDelay.AddDouble(CRITERIA_ID_TIME_DELAY,UTL_CRITERION_SCALAR,PrVis72TmuTriggerTimeDelay);
}

void VIS72_TMU_PR_TRIGGER_DELAY_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    const UTL_TMU_TRIGGER_DELAY_STRUCT& st = static_cast<const UTL_TMU_TRIGGER_DELAY_STRUCT&>(value);
    utl_IPinMLIter piter;

    switch( st.Task )
    {
    case UTL_TMU_TIME_DELAY_TASK:
    {
        UTL_SERIALIZER serializer (pins, m_Criteria_TimeDelay);
        serializer.SetDouble(CRITERIA_ID_TIME_DELAY, st.TimeDelay);

        // write the delay to hardware
        UTL_SERIALIZER_PHX_ITER iter(serializer);    
        for (iter.Begin();!iter.End();iter++)
        {
            LTXC::Core::Register& reg = iter.GetRegister();
            double time_delay = iter.GetNewDoubleValue(CRITERIA_ID_TIME_DELAY);
            unsigned int hex_val = time_delay / VIS72::TMU_LB::TMU_LB_GATE_DELAY_LSB;
            hex_val &= TMU_LB_GATE_DLY_DLY;
            
            // write the gate delay
            reg.write(TMU_LB_GATE_DLY, hex_val | TMU_LB_GATE_DLY_DLY_WE);
        }
    }
    break;

    case UTL_TMU_EVENT_DELAY_TASK:
        {
            utl_IRUnsignedM1DIter paramiter(st.EventDelay, piter);
            for (piter = pins.Begin() ; !piter.End() ; piter++)
            {
                int instance = (*piter).GetInstance();
                TMUMeasureTypeS mtype = PrVis72TmuMeasureType->GetCache(instance);
                
                switch(mtype)
                {
                    case TMU_MEASURE_DUTY_CYCLE:
                    case TMU_MEASURE_RISE_TIME:
                    case TMU_MEASURE_FALL_TIME:
                    case TMU_MEASURE_DELAY:
                    case TMU_MEASURE_PULSE_WIDTH:
                    {
                        unsigned int samples = PrVis72TmuSamples->GetCache(instance);
                        unsigned int min_value = VIS72::TMU_LB::MIN_SAMPLES_TSU;
                        unsigned int max_value = VIS72::TMU_LB::MAX_SAMPLES_TSU;

                        PrVis72TmuSamples->GetSampleConstraints(mtype, min_value, max_value);

                        if ( (samples + (*paramiter)) < min_value || (samples + (*paramiter)) > max_value)
                        {
                            std::ostringstream errmsg("");
                            errmsg << VIS72_TMU_SUPPORT::GetHardwareTypeName(pins) << ": ";
                            errmsg << "Sum of Sample count and TriggerEventDelay outside allowed range."
                                   << " Measure Type: " << mtype
                                   << ", Samples: " << samples
                                   << ", TriggerEventDelay: " << (*paramiter)
                                   << ", Minimum value: " << min_value
                                   << ", Maximum value: " << max_value;

                            UTL_ReportError(
                                UTL_ERR_PARAMETER_OUT_OF_RANGE,
                                errmsg.str().c_str(),
                                piter->GetPinName(),
                                NO_SITES,
                                UnsignedS(samples + (*paramiter)),
                                __FILE__,
                                __LINE__);
                        }
                        break;
                    }
                    case TMU_MEASURE_FREQUENCY:
                    case TMU_MEASURE_PERIOD:
                    case TMU_MEASURE_DIGITIZED:
                    default:
                        break;                    
                }
                
                PrVis72TmuTriggerEventDelay->SetCache ( instance, *paramiter );
            }
        }
        break;

    default:
        // unreachable: no acess from tmu.cpp
        std::stringstream s;
        s << VIS72_TMU_SUPPORT::GetHardwareTypeName(pins) << ": Unsupported API Task (PMVI_TMU_PR_TRIGGER_DELAY_SETUP)";
        UTL_ReportError(
                UTL_ERR_INVALID_PARAMETER, 
                s.str().c_str(),
                NO_SITES, 
                EnumS<UTL_TMU_TRIGGER_DELAY_TASK>(st.Task),
                __FILE__, __LINE__);
        break;
    }
}

//--------------------------------------------------------------------------------------------
// VIS72_TMU_PR_TRIGGER_SETUP
//--------------------------------------------------------------------------------------------
VIS72_TMU_PR_TRIGGER_SETUP::VIS72_TMU_PR_TRIGGER_SETUP (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
        : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags), PrVis72TmuTriggerType(nullptr), PrVis72TmuTriggerEdge(nullptr), PrVis72TmuTriggerSync(nullptr), PrVis72TmuHardwareRecMode(nullptr),
        PrVis72TmuSyncRefLineInternal(nullptr), PrVis72TmuMeasureType(nullptr), PrVis72TmuStartComparator(nullptr), PrVis72TmuStartEdge(nullptr), PrVis72TmuStopComparator(nullptr)
{
}

void VIS72_TMU_PR_TRIGGER_SETUP::setProperties(VIS72_TMU_PR_TRIGGER_TYPE* prVis72TmuTriggerType, VIS72_TMU_PR_TRIGGER_EDGE* prVis72TmuTriggerEdge, VIS72_TMU_PR_TRIGGER_SYNC* prVis72TmuTriggerSync, 
                    VIS72_TMU_PR_HARDWARE_REC_MODE* prVis72TmuHardwareRecMode, VIS72_TMU_PR_SYNCREF_LINE_INTRNL* prVis72TmuSyncRefLineInternal, VIS72_TMU_PR_MEASURE_TYPE* prVis72TmuMeasureType,
                    VIS72_TMU_PR_START_COMPARATOR* prVis72TmuStartComparator, VIS72_TMU_PR_START_EDGE* prVis72TmuStartEdge, VIS72_TMU_PR_STOP_COMPARATOR* prVis72TmuStopComparator)
{
    PrVis72TmuTriggerType = prVis72TmuTriggerType;
    PrVis72TmuTriggerEdge = prVis72TmuTriggerEdge;
    PrVis72TmuTriggerSync = prVis72TmuTriggerSync;
    PrVis72TmuHardwareRecMode = prVis72TmuHardwareRecMode;
    PrVis72TmuSyncRefLineInternal = prVis72TmuSyncRefLineInternal;
    PrVis72TmuMeasureType = prVis72TmuMeasureType;
    PrVis72TmuStartComparator = prVis72TmuStartComparator;
    PrVis72TmuStartEdge = prVis72TmuStartEdge;
    PrVis72TmuStopComparator = prVis72TmuStopComparator;
}

bool VIS72_TMU_PR_TRIGGER_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    const UTL_TMU_TRIGGER_STRUCT& st = static_cast<const UTL_TMU_TRIGGER_STRUCT&>(value);
    switch(st.Task)
    {
    case UTL_TMU_TRIGGER_TASK:
    case UTL_TMU_TRIGGER_ON_SYNC_TASK:
        if (st.Type == TMU_TRIGGER_ON_PIN )
        {
            if (pins.GetNumPins()!=st.TriggerPins.GetNumPins())
            {
                std::stringstream s;
                s << VIS72_TMU_SUPPORT::GetHardwareTypeName(pins) << ": Mismatch between number of  pins and TriggerPins";
                UTL_ReportError(
                    UTL_ERR_INVALID_PARAMETER,
                    s.str().c_str(),
                    *ThePropertyManager->GetCurrentPins(),
                    NO_SITES,
                    IntS(st.TriggerPins.GetNumPins()),
                    __FILE__, 
                    __LINE__);
                return false;
            }
            
            utl_IPinML triggerPins = UTL_GetInternalPinML(st.TriggerPins);
            utl_IPinMLIter piter;
            for (piter = pins.Begin(); !piter.End(); ++piter)
            {
                const utl_PinSRec& pinSRec = *piter;
                SITE pinSite = pinSRec.GetSite();
                int pinIndex = pinSRec.GetPinIndex();
                const utl_PinSRec& triggerPinSRec = triggerPins.GetPinRec(pinSite, pinIndex);

                int channel_p = pinSRec.GetBoardChannel();
                int channel_t = triggerPinSRec.GetBoardChannel();

                // check that the pin and trigger pin are located in the same FPGA
                if(     ((VIS72::TMU_LB::SEG1_CHANNEL_MAX >= channel_p) && (VIS72::TMU_LB::SEG1_CHANNEL_MAX < channel_t))   ||
                        ((VIS72::TMU_LB::SEG1_CHANNEL_MAX < channel_p) && (VIS72::TMU_LB::SEG1_CHANNEL_MAX >= channel_t))   ||
                        (pinSRec.GetBoardSlot() != triggerPinSRec.GetBoardSlot()))
                {
                    std::stringstream s;
                    s << VIS72_TMU_SUPPORT::GetHardwareTypeName(pins) << ": Incorrect channel combination. Channel numbers for the pin and the trigger pin need to be located within the same FPGA (1..40 or 41..72)";
                    UTL_ReportError(
                        UTL_ERR_INVALID_PARAMETER,
                        s.str().c_str(),
                        *ThePropertyManager->GetCurrentPins(),
                        NO_SITES,
                        StringS(triggerPinSRec.GetPinName()),
                        __FILE__,
                        __LINE__);
                    return false;
                }
            }
        }
        return ( ThePropertyManager->ValidateProperty( TMU_PR_TRIGGER_TYPE, pins,
                                TMUTriggerTypeM1D( pins.GetNumPins(), st.Type.GetScalarValue() ) ) );
    default:
        // unreachable: no acess from tmu.cpp
        std::stringstream s;
        s << VIS72_TMU_SUPPORT::GetHardwareTypeName(pins) << ": Unsupported API Task (PMVI_TMU_PR_TRIGGER_SETUP)";
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                s.str().c_str(),
                NO_SITES,
                EnumS<UTL_TMU_TRIG_TASK>(st.Task),
            __FILE__, __LINE__);
      return false;
    }
    return true;
}

void VIS72_TMU_PR_TRIGGER_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    const UTL_TMU_TRIGGER_STRUCT& st = static_cast<const UTL_TMU_TRIGGER_STRUCT&>(value);

    switch (st.Type)
    {
        case TMU_TRIGGER_IMMEDIATE:
            WriteTypeImmediate(pins,st);
            break;

        case TMU_TRIGGER_ON_SYNCREF:
            WriteTypeOnSyncRef(pins,st);
            break;

        case TMU_TRIGGER_ON_PIN:
            WriteTypeOnPin(pins,st);
            break;

        default:
            // unreachable: no access from tmu.cpp
            std::stringstream s;
            s << VIS72_TMU_SUPPORT::GetHardwareTypeName(pins) << ": Unsupported Trigger Type (PMVI_TMU_PR_TRIGGER_SETUP)";
             UTL_ReportError(
                     UTL_ERR_INVALID_PARAMETER,
                     s.str().c_str(),
                     NO_SITES,
                     st.Type,
                     __FILE__, __LINE__);
            break;
    }
}

void VIS72_TMU_PR_TRIGGER_SETUP::WriteTypeImmediate(const utl_IPinML& pins,const UTL_TMU_TRIGGER_STRUCT& value)
{
    utl_IPinMLIter piter;
    for (piter = pins.Begin(); !piter.End(); piter++)
    {
        int instance = (*piter).GetInstance();
        PrVis72TmuTriggerType->SetCache( instance, TMU_TRIGGER_IMMEDIATE );
        PrVis72TmuTriggerEdge->SetCache( instance, value.Edge );
        PrVis72TmuTriggerSync->SetCache( instance, UTL_VOID); // set the syncref cache to invalid
        PrVis72TmuHardwareRecMode->SetCache(instance, VIS72_TMU_REC_ALL);
    }
}

void VIS72_TMU_PR_TRIGGER_SETUP::WriteTypeOnSyncRef(const utl_IPinML& pins,const UTL_TMU_TRIGGER_STRUCT& value)
{
    utl_IPinMLIter piter;
    utl_IRIntM1DIter viter(value.SyncRefLine, piter);
    for (piter = pins.Begin(); !piter.End(); piter++)
    {
        int instance = (*piter).GetInstance();
        PrVis72TmuTriggerType->SetCache( instance, TMU_TRIGGER_ON_SYNCREF );
        PrVis72TmuTriggerSync->SetCache( instance, value.SyncRef);
        PrVis72TmuSyncRefLineInternal->SetCache( instance, (*viter) );
        PrVis72TmuHardwareRecMode->SetCache(instance, VIS72_TMU_REC_ALL);
    }
}

void VIS72_TMU_PR_TRIGGER_SETUP::WriteTypeOnPin(const utl_IPinML& pins,const UTL_TMU_TRIGGER_STRUCT& value)
{
    utl_IPinML triggerPins = UTL_GetInternalPinML(value.TriggerPins);
    utl_IPinMLIter piter;
    for (piter = pins.Begin(); !piter.End(); ++piter)
    {
        const utl_PinSRec& pinSRec = *piter;
        SITE pinSite = pinSRec.GetSite();
        int pinIndex = pinSRec.GetPinIndex();
        const utl_PinSRec& triggerPinSRec = triggerPins.GetPinRec(pinSite, pinIndex);

        int instance = pinSRec.GetInstance();
        int channel_p = pinSRec.GetBoardChannel();
        int channel_t = triggerPinSRec.GetBoardChannel();
        
        if(channel_p == channel_t)
        {   // SelfTrigger, validate already checked that both channels reside on the same board
            PrVis72TmuHardwareRecMode->SetCache(instance, GetRecordArm(instance));
        }
        else
        {
            PrVis72TmuHardwareRecMode->SetCache(instance, VIS72_TMU_REC_ALL);
        }
        
        if(VIS72::TMU_LB::SEG1_CHANNEL_MAX < channel_t)
        {
            channel_t -= 40;
        }

        PrVis72TmuTriggerType->SetCache( instance, TMU_TRIGGER_ON_PIN );
        PrVis72TmuTriggerEdge->SetCache( instance, value.Edge );
        PrVis72TmuTriggerSync->SetCache( instance, triggerPinSRec.GetPinName());
        PrVis72TmuSyncRefLineInternal->SetCache( instance, channel_t );
    }
}

unsigned int VIS72_TMU_PR_TRIGGER_SETUP::GetRecordArm(int instance)
{
    int edge_trigger = PrVis72TmuTriggerEdge->GetCache(instance);
    int mtype = PrVis72TmuMeasureType->GetCache(instance);
    switch(mtype)
    {
        case TMU_MEASURE_FREQUENCY:
        case TMU_MEASURE_PERIOD:
        case TMU_MEASURE_DIGITIZED:
        case TMU_MEASURE_DUTY_CYCLE:
            // These functions are all CPOH based.
            return ((TMU_RISING_EDGE == edge_trigger) ?
                    VIS72_TMU_REC_RISE_CPOH : VIS72_TMU_REC_FALL_CPOH);
            
        case TMU_MEASURE_FALL_TIME: 
        case TMU_MEASURE_RISE_TIME: 
            // Rise through CPOH will give results for RiseTime measure
            // Fall through CPOL will give results for FallTime measure
            // Selecting the wrong trigger edge will result in a timeout and invalid results
            return ((TMU_RISING_EDGE == edge_trigger) ?
                    VIS72_TMU_REC_RISE_CPOH : VIS72_TMU_REC_FALL_CPOL);
        
        case TMU_MEASURE_PULSE_WIDTH:
        {   // Depending on the settings made the appropriate arm trigger must be selected
            int cmp_start = PrVis72TmuStartComparator->GetCache(instance);
            int edge_start = PrVis72TmuStartEdge->GetCache(instance);
            int cmp_stop = PrVis72TmuStopComparator->GetCache(instance);
            if(TMU_RISING_EDGE == edge_trigger)
            {
                if(TMU_RISING_EDGE == edge_start)
                {
                    return ((TMU_CMP_HIGH == cmp_start) ?
                        VIS72_TMU_REC_RISE_CPOH : VIS72_TMU_REC_RISE_CPOL);
                }
                else //FALLING start edge
                {
                    return ((TMU_CMP_HIGH == cmp_stop) ?
                        VIS72_TMU_REC_RISE_CPOH : VIS72_TMU_REC_RISE_CPOL);
                }
            }
            else // Falling trigger edge
            {
                if(TMU_RISING_EDGE == edge_start)
                {
                    return ((TMU_CMP_HIGH == cmp_stop) ?
                        VIS72_TMU_REC_FALL_CPOH : VIS72_TMU_REC_FALL_CPOL);
                }
                else //FALLING start edge
                {
                    return ((TMU_CMP_HIGH == cmp_start) ?
                        VIS72_TMU_REC_FALL_CPOH : VIS72_TMU_REC_FALL_CPOL);
                }                    
            }
            return VIS72_TMU_REC_ALL;
        }
        case TMU_MEASURE_DELAY: // Measure delay is not valid for a SelfStart
        default:
            return VIS72_TMU_REC_ALL;
    }
}