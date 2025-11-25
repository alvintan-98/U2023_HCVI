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

#include "vis72_tmu_lb_pr_misc.h"
#include "vis72_tmu_lb_pr_measure_cnt_setup.h"
#include "vis72_tmu_lb_pr_measure.h"
#include "vis72_tmu_lb_pr_readgatetime.h"
#include "vis72_tmu_lb_pr_readfreqcnt.h"
#include "vis72_tmu_lb_pr_start.h"
#include "PHX_VIS72.h"
#include <math.h>

namespace VIS72_TMU_LB
{
    extern UTL_PROPERTY_MANAGER* ThePropertyManager;
}

using namespace VIS72_TMU_LB;
using namespace VIS72::TMU_LB;
using namespace LTXC::PHX_VIS72::SEG1::HAWK;

VIS72_TMU_PR_MEASURE_COUNT_SETUP::VIS72_TMU_PR_MEASURE_COUNT_SETUP (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
        : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags), PrVis72TmuMeasureType(nullptr), PrVis72TmuGateTime(nullptr), PrVis72TmuPulseCount(nullptr), PrVis72TmuStart(nullptr)
{
}

void VIS72_TMU_PR_MEASURE_COUNT_SETUP::setPropertiesAndCriteria(VIS72_TMU_PR_MEASURE_TYPE* prVis72TmuMeasureType, VIS72_TMU_PR_READ_GATE_TIME* prVis72TmuGateTime, VIS72_TMU_PR_DIGITAL_FREQ_COUNT* prVis72TmuPulseCount,
                    VIS72_TMU_PR_START* prVis72TmuStart)
{
    PrVis72TmuMeasureType = prVis72TmuMeasureType;
    PrVis72TmuGateTime = prVis72TmuGateTime;
    PrVis72TmuPulseCount = prVis72TmuPulseCount;
    PrVis72TmuStart = prVis72TmuStart;
    SetupCriteria();
}

void VIS72_TMU_PR_MEASURE_COUNT_SETUP::SetupCriteria()
{
    assert(NULL != PrVis72TmuMeasureType);
    assert(NULL != PrVis72TmuGateTime);
    
    m_Criteria.AddInt(CRITERIA_ID_FRC_MEASURE_TYPE,UTL_CRITERION_SCALAR,PrVis72TmuMeasureType);
    m_Criteria.AddDouble(CRITERIA_ID_FRC_GATE_TIME,UTL_CRITERION_SCALAR,PrVis72TmuGateTime);
}

bool VIS72_TMU_PR_MEASURE_COUNT_SETUP::ValidateTask(UTL_TMU_MEASURE_FREQUENCY_BY_COUNT_TASK task) const
{
    bool validationResult = false;

    switch(task)
    {
        case UTL_TMU_ASYNC_MEASURE_FREQUENCY_BY_COUNT_TASK:
            validationResult = true;
            break;

        case UTL_TMU_SYNC_MEASURE_FREQUENCY_BY_COUNT_TASK:
            UTL_ReportError(
                    UTL_ERR_INVALID_PARAMETER,
                    "Synchronous measurements are not supported (PMVI TMU MEASURECOUNT SETUP)",
                    NO_SITES, IntS(task), __FILE__, __LINE__);
            validationResult = false;
            break;

        default:
            // unreachable: no access by tmu.cpp
            UTL_ReportError(
                    UTL_ERR_INVALID_PARAMETER,
                    "Unsupported API (PMVI TMU MEASURECOUNT SETUP)",
                    NO_SITES, IntS(task), __FILE__, __LINE__);
            validationResult = false;
            break;
    }

    return validationResult;
}

void VIS72_TMU_PR_MEASURE_COUNT_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    const UTL_TMU_MEASURE_COUNT_STRUCT& st = static_cast<const UTL_TMU_MEASURE_COUNT_STRUCT&>(value);
    
    double gate_time_seg1 = -1;
    double gate_time_seg2 = -1;
    
    IntM1D meas_type(pins.GetNumPins());
    UnsignedM1D pules(pins.GetNumPins());
    FloatM1D gate_time(pins.GetNumPins());
   
    meas_type = TMU_MEASURE_FREQUENCY_COUNTER;
    pules = st.PulseCount;
    
    // calculate the maximum gate time needed to cover all channels
    // this is needed because we only have 1 gate timer per segbus.
    utl_IPinMLIter piter;
    utl_IRWUnsignedM1DIter it_pulses(pules, piter);
    utl_IRFloatM1DIter it_freq(st.Expected, piter);
    for (piter = pins.Begin(); !piter.End(); piter++)
    {
        int channel = (*piter).GetBoardChannel();
        double temp_time;
        
        if(0 >= (*it_freq))
        { // auto setup
            (*it_pulses) = 1000;
            temp_time = 100.0e-3; // 100ms gate time
        }
        else
        {
            if ( 0 == (*it_pulses))
            {
                (*it_pulses) = 1000;
            }
            
            if ( (*it_pulses) / (*it_freq) < VIS72::TMU_LB::READ_GATE_TIME_MIN )
            {
                (*it_pulses) = ( unsigned int ) ceil( VIS72::TMU_LB::READ_GATE_TIME_MIN * (*it_freq) );
            }
            else if ( (*it_pulses) / (*it_freq) > VIS72::TMU_LB::READ_GATE_TIME_MAX )
            {
                (*it_pulses) = ( unsigned int ) ceil( VIS72::TMU_LB::READ_GATE_TIME_MAX * (*it_freq) );
            }
            
            temp_time = ( (*it_pulses) / (*it_freq) );
        }
        
        // update pulse count cache for offline usage
        PrVis72TmuPulseCount->SetCache((*piter).GetInstance(), (*it_pulses));
    
        if(channel <= SEG1_CHANNEL_MAX) 
        {
            if(temp_time > gate_time_seg1)
            {
                gate_time_seg1 = temp_time;
            }
        }
        else if(channel <= SEG2_CHANNEL_MAX)
        {
            if(temp_time > gate_time_seg2)
            {
                gate_time_seg2 = temp_time;
            }
        }
        else
        {
            // unreachable: total channel number is under 72
            std::stringstream s;
            s << VIS72_TMU_SUPPORT::GetHardwareTypeName(pins) << ": Unexpected channel number encounter.";
            UTL_ReportError(
                UTL_ERR_INTERNAL,
                s.str().c_str(),
                *ThePropertyManager->GetCurrentPins(),
                NO_SITES,
                IntS(channel),
                __FILE__,
                __LINE__);
        }
    }
    
    // correct the gate times based on the LSB
    if(0 < gate_time_seg1)
    {
        unsigned int gate1_hex = (gate_time_seg1 / VIS72::TMU_LB::DFLT_LSB) + 0.5;
        gate1_hex &= 0xFFFFFFFF;
        gate_time_seg1 = gate1_hex * VIS72::TMU_LB::DFLT_LSB;
    }
    if(0 < gate_time_seg2)
    {
        unsigned int gate2_hex = (gate_time_seg2 / VIS72::TMU_LB::DFLT_LSB) + 0.5;
        gate2_hex &= 0xFFFFFFFF;
        gate_time_seg2 = gate2_hex * VIS72::TMU_LB::DFLT_LSB;
    }
    
    // now we have the required gate times, 
    // fill the M1D so we can pass it to the serializer
    utl_IRWFloatM1DIter it_gate_time(gate_time, piter);
    for (piter = pins.Begin(); !piter.End(); piter++)
    {
        int channel = (*piter).GetBoardChannel();
        if(channel <= SEG1_CHANNEL_MAX) 
        {
            (*it_gate_time) = gate_time_seg1;
        }
        else if(channel <= SEG2_CHANNEL_MAX)
        {
            (*it_gate_time) = gate_time_seg2;
        }
        else
        {
            // unreachable: total channel number is under 72
            std::stringstream s;
            s << VIS72_TMU_SUPPORT::GetHardwareTypeName(pins) << ": Unexpected channel number encounter.";
            UTL_ReportError(
                UTL_ERR_INTERNAL,
                s.str().c_str(),
                *ThePropertyManager->GetCurrentPins(),
                NO_SITES,
                IntS(channel),
                __FILE__,
                __LINE__);
        }        
    }

    UTL_SERIALIZER serializer (pins, m_Criteria);
    serializer.SetInt(CRITERIA_ID_FRC_MEASURE_TYPE, meas_type);
    serializer.SetDouble(CRITERIA_ID_FRC_GATE_TIME, gate_time);
    
    UTL_SERIALIZER_PHX_ITER iter(serializer);
    for (iter.Begin();!iter.End();iter++)
    {
        LTXC::Core::Register& reg = iter.GetRegister();
        
        // calculate the binary gate time
        double gate_time = iter.GetNewDoubleValue(CRITERIA_ID_FRC_GATE_TIME);
        unsigned int bin_gate_time = 
            ( gate_time / VIS72::TMU_LB::DFLT_LSB) + 0.5;
        bin_gate_time &= 0xFFFFFFFF;
        
        // write edge
        reg.write(TMU_LB_GATE_DLY, 
                (0x1 << TMU_LB_GATE_DLY_CMP_OFFSET) |
                TMU_LB_GATE_DLY_CMP_WE              );
        
        // write the gate time
        reg.write(TMU_LB_FREQ_GATE, bin_gate_time);
    }
    
    // start
    PrVis72TmuStart->Write(pins, 0);
}
