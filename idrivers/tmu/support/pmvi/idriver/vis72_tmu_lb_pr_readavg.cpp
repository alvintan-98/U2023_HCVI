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
#include "vis72_tmu_lb_pr_readavg.h"
#include "vis72_tmu_lb_measureresulthandler.h"
#include "vis72_tmu_lb_hwreader.h"
#include "vis72_tmu_lb_pr_measure.h"
#include "vis72_tmu_lb_pr_measure_setup.h"
#include "vis72_tmu_lb_pr_samples.h"
#include "vis72_tmu_lb_pr_trigger.h"
#include "vis72_tmu_lb_pr_startstop.h"
#include "vis72_tmu_lb_pr_readfreqcnt.h"
#include "vis72_tmu_lb_pr_readgatetime.h"
#include "vis72_tmu_lb_pr_misc.h"

namespace VIS72_TMU_LB
{
    extern UTL_PROPERTY_MANAGER* ThePropertyManager;
}

using namespace VIS72_TMU_LB;
using namespace LTXC::PHX_VIS72::SEG1::HAWK;
using namespace UTL;

VIS72_TMU_PR_READ_AVERAGE::VIS72_TMU_PR_READ_AVERAGE (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
    : UTL_PROPERTY_FLOAT_PM1D (propertyId , usageFlags, maxChannels, VIS72::TMU_LB::READ_AVERAGE_DFLT ), PrVis72TmuMeasureType(nullptr), PrVis72TmuMeasureDelayRefPgid(nullptr),
    PrVis72TmuSamples(nullptr), PrVis72TmuTriggerEventDelay(nullptr), PrVis72TmuMeasureInvalid(nullptr), PrVis72TmuStartEdge(nullptr), PrVis72TmuStartComparator(nullptr),
    PrVis72TmuDigitizeMode(nullptr), PrVis72TmuPulseCount(nullptr), PrVis72TmuGateTime(nullptr), PrVis72TmuTimeOutBool(nullptr)
{
}

void VIS72_TMU_PR_READ_AVERAGE::setProperties(VIS72_TMU_PR_MEASURE_TYPE* prVis72TmuMeasureType, VIS72_TMU_PR_MEASUREDELAY_REF_PGID* prVis72TmuMeasureDelayRefPgid, VIS72_TMU_PR_SAMPLES* prVis72TmuSamples,
                    VIS72_TMU_PR_TRIGGER_EVENT_DELAY* prVis72TmuTriggerEventDelay, VIS72_TMU_PR_INVALID_MEASURE_VALUE* prVis72TmuMeasureInvalid, VIS72_TMU_PR_START_EDGE* prVis72TmuStartEdge,
                    VIS72_TMU_PR_START_COMPARATOR* prVis72TmuStartComparator, VIS72_TMU_PR_DIGITIZE_MODE* prVis72TmuDigitizeMode, VIS72_TMU_PR_DIGITAL_FREQ_COUNT* prVis72TmuPulseCount,
                    VIS72_TMU_PR_READ_GATE_TIME* prVis72TmuGateTime, VIS72_TMU_PR_TIMEOUT_BOOL* prVis72TmuTimeOutBool)
{
    PrVis72TmuMeasureType = prVis72TmuMeasureType;
    PrVis72TmuMeasureDelayRefPgid = prVis72TmuMeasureDelayRefPgid;
    PrVis72TmuSamples = prVis72TmuSamples;
    PrVis72TmuTriggerEventDelay = prVis72TmuTriggerEventDelay;
    PrVis72TmuMeasureInvalid = prVis72TmuMeasureInvalid;
    PrVis72TmuStartEdge = prVis72TmuStartEdge;
    PrVis72TmuStartComparator = prVis72TmuStartComparator;
    PrVis72TmuDigitizeMode = prVis72TmuDigitizeMode;
    PrVis72TmuPulseCount = prVis72TmuPulseCount;
    PrVis72TmuGateTime = prVis72TmuGateTime;
    PrVis72TmuTimeOutBool = prVis72TmuTimeOutBool;
}

void VIS72_TMU_PR_READ_AVERAGE::Read (const utl_IPinML& pins, FloatM1D& retValue  )
{
    // Resource filters
    // We need to handle TSU and FSU results separately
    LTXC::Core::Resource resources_TSU;
    LTXC::Core::Resource resources_FMU;
    LTXC::Core::Resource resources_ALL;
    
    for(utl_IPinMLIter piter = pins.Begin(); !piter.End(); ++piter)
    {
        const int instance = (*piter).GetInstance();
        if(UTL::TMU_MEASURE_FREQUENCY_COUNTER == PrVis72TmuMeasureType->GetCache(instance))
        {
            resources_FMU |= (*piter).GetTesterBusResourceItem();
        }
        else
        {
            resources_TSU |= (*piter).GetTesterBusResourceItem();
            
            if(UTL::TMU_MEASURE_DELAY == PrVis72TmuMeasureType->GetCache(instance))
            {
                int pgid = PrVis72TmuMeasureDelayRefPgid->GetCache(instance);
                utl_PinSRec srec = UTL_GetPinRecFromPgid(pgid, piter->GetSite());
                if(srec.Valid())
                {
                    resources_TSU |= srec.GetTesterBusResourceItem();
                }
                else
                {
                    std::stringstream s;
                    s << VIS72_TMU_SUPPORT::GetHardwareTypeName(pins) << ": Unknown or invalid RefPin.";
                    UTL_ReportError(
                        UTL_ERR_INVALID_PIN,
                        s.str().c_str(),
                        *ThePropertyManager->GetCurrentPins(),
                        NO_SITES,
                        IntS(pgid),
                        __FILE__,
                        __LINE__);
                }
            }
        }
    }
    
    // check for busy and clear run status
    resources_ALL  = resources_TSU;
    resources_ALL |= resources_FMU;
    HardwareReader::WaitAndClear(resources_ALL, PrVis72TmuTimeOutBool);
        
    // get the results for TSU based measurements
    if(0 < resources_TSU.getNumResourceItems())
    {
        // Space where to store the captured sample count
        std::map<int,unsigned int> resultmap_count;
        std::map<int,unsigned int>::iterator it_resultmap_count;

        // Space where to DMA the raw results from the HW:
        std::map<int,LTXC::Cosmos::ArrayOfInt> resultmap;
        unsigned int max_capture_count = 0;
        
        // read the number of captures
        // we need this number to determine the number of results to read back
        HardwareReader::ReadDMA(resources_TSU, TSU_LB_CAPT_ADDR, resultmap_count);

        // find the max number of captures so we can do 1 big DMA action
        for(it_resultmap_count = resultmap_count.begin(); 
                it_resultmap_count != resultmap_count.end(); ++it_resultmap_count)
        {
            if(it_resultmap_count->second > max_capture_count)
            {
                max_capture_count = it_resultmap_count->second;
            }
        }
        
        HardwareReader::ReadDMA_Hydrant(
            resources_TSU, TSU_LB_MEM, max_capture_count, resultmap);

        // put results into the user variable:
        utl_IPinMLIter piter;
        utl_IRWFloatM1DIter viter(retValue, piter);
        for(piter = pins.Begin(); !piter.End(); ++piter)
        {
            const int instance = (*piter).GetInstance();
            switch (PrVis72TmuMeasureType->GetCache(instance))
            {
                case UTL::TMU_MEASURE_RISE_TIME:
                    MeasureResultHandler::HandleRisetime(
                            instance, 
                            resultmap[(*piter).GetTesterBusResourceItem().getRsrcNum()],
                            NULL,
                            viter,
                            PrVis72TmuSamples,
                            PrVis72TmuTriggerEventDelay,
                            PrVis72TmuMeasureInvalid);
                    break;
                case UTL::TMU_MEASURE_FALL_TIME:
                    MeasureResultHandler::HandleFalltime(
                            instance, 
                            resultmap[(*piter).GetTesterBusResourceItem().getRsrcNum()],
                            NULL,
                            viter,
                            PrVis72TmuSamples,
                            PrVis72TmuTriggerEventDelay,
                            PrVis72TmuMeasureInvalid);
                    break;
                case UTL::TMU_MEASURE_DELAY:
                {
                    int pgid = PrVis72TmuMeasureDelayRefPgid->GetCache(instance);
                    utl_PinSRec srec = UTL_GetPinRecFromPgid(pgid, piter->GetSite());
                    if(srec.Valid())
                    {
                        MeasureResultHandler::HandleDelay(
                                instance, 
                                resultmap[(*piter).GetTesterBusResourceItem().getRsrcNum()],
                                resultmap[srec.GetTesterBusResourceItem().getRsrcNum()],
                                NULL,
                                viter,
                                PrVis72TmuSamples,
                                PrVis72TmuTriggerEventDelay,
                                PrVis72TmuMeasureInvalid);
                    }
                    break;
                }
                case UTL::TMU_MEASURE_PULSE_WIDTH:
                    MeasureResultHandler::HandlePulsewidth(
                            instance, 
                            resultmap[(*piter).GetTesterBusResourceItem().getRsrcNum()],
                            NULL,
                            viter,
                            PrVis72TmuSamples,
                            PrVis72TmuTriggerEventDelay,
                            PrVis72TmuMeasureInvalid,
                            PrVis72TmuStartEdge,
                            PrVis72TmuStartComparator);
                    break;
                case UTL::TMU_MEASURE_DUTY_CYCLE:
                    MeasureResultHandler::HandleDutyCycle(
                            instance, 
                            resultmap[(*piter).GetTesterBusResourceItem().getRsrcNum()],
                            NULL,
                            viter,
                            PrVis72TmuSamples,
                            PrVis72TmuTriggerEventDelay,
                            PrVis72TmuMeasureInvalid,
                            PrVis72TmuStartEdge);
                    break;
                case UTL::TMU_MEASURE_DIGITIZED:
                    MeasureResultHandler::HandleDigitize(
                            instance, 
                            resultmap[(*piter).GetTesterBusResourceItem().getRsrcNum()],
                            NULL,
                            viter,
                            PrVis72TmuSamples,
                            PrVis72TmuDigitizeMode,
                            PrVis72TmuMeasureInvalid);
                    break;
                case UTL::TMU_MEASURE_FREQUENCY:
                    MeasureResultHandler::HandleFrequency(
                            instance, 
                            resultmap[(*piter).GetTesterBusResourceItem().getRsrcNum()],
                            NULL,
                            viter,
                            PrVis72TmuSamples,
                            PrVis72TmuMeasureInvalid);
                    break;
                case UTL::TMU_MEASURE_PERIOD:
                    MeasureResultHandler::HandlePeriod(
                            instance, 
                            resultmap[(*piter).GetTesterBusResourceItem().getRsrcNum()],
                            NULL,
                            viter,
                            PrVis72TmuSamples,
                            PrVis72TmuMeasureInvalid);
                    break;
                case UTL::TMU_MEASURE_FREQUENCY_COUNTER:
                    /* FSU results are handled later */
                    continue;
                default:
                    std::stringstream s;
                    s << VIS72_TMU_SUPPORT::GetHardwareTypeName(pins) << ": Unknown measure type";
                    UTL_ReportError(
                        UTL_ERR_INVALID_PARAMETER,
                        s.str().c_str(),
                        *ThePropertyManager->GetCurrentPins(),
                        NO_SITES,
                        TMUMeasureModeS(PrVis72TmuMeasureType->GetCache(instance)),
                        __FILE__,
                        __LINE__);
            }
        }
    }
    
    // get the results for TSU based measurements
    if(0 < resources_FMU.getNumResourceItems())
    {
        // Space where to store the captured sample count
        std::map<int,unsigned int> resultmap_FSU;
        
        // read the number of captures
        HardwareReader::ReadDMA(resources_FMU, TMU_LB_FREQ_CTR, resultmap_FSU);
       
        utl_IPinMLIter piter;
        utl_IRWFloatM1DIter viter(retValue, piter);
        for(piter = pins.Begin(); !piter.End(); ++piter)
        {
            const int instance = (*piter).GetInstance();
            if(UTL::TMU_MEASURE_FREQUENCY_COUNTER == PrVis72TmuMeasureType->GetCache(instance))
            {
                MeasureResultHandler::HandleFrequencyByCount(
                        instance, 
                        resultmap_FSU[(*piter).GetTesterBusResourceItem().getRsrcNum()], 
                        viter,
                        PrVis72TmuPulseCount,
                        PrVis72TmuGateTime,
                        PrVis72TmuMeasureInvalid);
            }
        }
    }
}
