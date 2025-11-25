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
#include "vis72_tmu_lb_pr_readsamples.h"
#include "vis72_tmu_lb_measureresulthandler.h"
#include "vis72_tmu_lb_hwreader.h"
#include "vis72_tmu_lb_pr_measure.h"
#include "vis72_tmu_lb_pr_measure_setup.h"
#include "vis72_tmu_lb_pr_trigger.h"
#include "vis72_tmu_lb_pr_samples.h"
#include "vis72_tmu_lb_pr_misc.h"
#include "vis72_tmu_lb_pr_startstop.h"

namespace VIS72_TMU_LB
{
    extern UTL_PROPERTY_MANAGER* ThePropertyManager;
}

using namespace VIS72_TMU_LB;
using namespace LTXC::PHX_VIS72::SEG1::HAWK;

VIS72_TMU_PR_READ_SAMPLES::VIS72_TMU_PR_READ_SAMPLES (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
    : UTL_PROPERTY_FLOAT_PM2D (propertyId , usageFlags), PrVis72TmuSamples(nullptr), PrVis72TmuMeasureType(nullptr), PrVis72TmuMeasureDelayRefPgid(nullptr), PrVis72TmuSyncRefLineInternal(nullptr),
    PrVis72TmuTimeOutBool(nullptr), PrVis72TmuTriggerEventDelay(nullptr), PrVis72TmuMeasureInvalid(nullptr), PrVis72TmuStartEdge(nullptr), PrVis72TmuStartComparator(nullptr), PrVis72TmuDigitizeMode(nullptr)
{
}

void VIS72_TMU_PR_READ_SAMPLES::setProperties(VIS72_TMU_PR_SAMPLES* prVis72TmuSamples, VIS72_TMU_PR_MEASURE_TYPE* prVis72TmuMeasureType, VIS72_TMU_PR_MEASUREDELAY_REF_PGID* prVis72TmuMeasureDelayRefPgid, 
                       VIS72_TMU_PR_SYNCREF_LINE_INTRNL* prVis72TmuSyncRefLineInternal, VIS72_TMU_PR_TIMEOUT_BOOL* prVis72TmuTimeOutBool, 
                       VIS72_TMU_PR_TRIGGER_EVENT_DELAY* prVis72TmuTriggerEventDelay, VIS72_TMU_PR_INVALID_MEASURE_VALUE* prVis72TmuMeasureInvalid, VIS72_TMU_PR_START_EDGE* prVis72TmuStartEdge,
                       VIS72_TMU_PR_START_COMPARATOR* prVis72TmuStartComparator, VIS72_TMU_PR_DIGITIZE_MODE* prVis72TmuDigitizeMode)
{
    PrVis72TmuSamples = prVis72TmuSamples;
    PrVis72TmuMeasureType = prVis72TmuMeasureType;
    PrVis72TmuMeasureDelayRefPgid = prVis72TmuMeasureDelayRefPgid;
    PrVis72TmuSyncRefLineInternal = prVis72TmuSyncRefLineInternal;
    PrVis72TmuTimeOutBool = prVis72TmuTimeOutBool;
    PrVis72TmuTriggerEventDelay = prVis72TmuTriggerEventDelay;
    PrVis72TmuMeasureInvalid = prVis72TmuMeasureInvalid;
    PrVis72TmuStartEdge = prVis72TmuStartEdge;
    PrVis72TmuStartComparator = prVis72TmuStartComparator;
    PrVis72TmuDigitizeMode = prVis72TmuDigitizeMode;
}

void VIS72_TMU_PR_READ_SAMPLES::Read (const utl_IPinML& pins,   FloatM2D& retValue  )
{
    if(pins.GetNumPins() > retValue.GetSize(0))
    {
        // unreachable: always assign retValue size for NumPins at tmu.cpp
        std::stringstream s;
        s << VIS72_TMU_SUPPORT::GetHardwareTypeName(pins) << ": Results array is not large enough to hold all the results from the pin selection.";
        UTL_ReportError(
                UTL_ERR_GENERIC_CRITICAL,
                s.str().c_str(),
                *ThePropertyManager->GetCurrentPins(),
                NO_SITES,
                IntS(retValue.GetSize(0)),
                __FILE__,
                __LINE__);
        return;
    }
    
    // Resource filters
    // We need to handle TSU and FSU results separately
    LTXC::Core::Resource resources_TSU;
    
    // Space where to store the captured sample count
    std::map<int,unsigned int> resultmap_count;
    std::map<int,unsigned int>::iterator it_resultmap_count;
    
    // Space where to DMA the raw results from the HW:
    std::map<int,LTXC::Cosmos::ArrayOfInt> resultmap;
    
    int results_dim;
    unsigned int max_capture_count = 0;
    unsigned int max_usersample = 0;
    
    utl_IPinMLIter piter;
    for (piter = pins.Begin(); !piter.End(); piter++)
    {
        int instance = (*piter).GetInstance();
        unsigned int samples = PrVis72TmuSamples->GetCache(instance);
        if(samples > max_usersample)
        {
            max_usersample = samples;
        }
        
        resources_TSU |= (*piter).GetTesterBusResourceItem();
        
        if(UTL::TMU_MEASURE_DELAY == PrVis72TmuMeasureType->GetCache(instance))
        {
            int pgid = PrVis72TmuMeasureDelayRefPgid->GetCache(instance);
            utl_PinSRec srec = UTL_GetPinRecFromPgid(pgid, piter->GetSite());
            if(srec.Valid())
            {
                resources_TSU |= srec.GetTesterBusResourceItem();
                int instance_RefPin = PrVis72TmuSyncRefLineInternal->GetCache(instance);
                                                
                unsigned int samples_RefPin = PrVis72TmuSamples->GetCache(instance_RefPin);
                if(samples_RefPin > max_usersample)
                {
                    max_usersample = samples_RefPin;
                }                
            }
            else
            {
                // unreachable: block by VIS72_TMU_PR_MEASURE_SETUP::Validate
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

    // make sure the number of pins and results fit in the result array
    results_dim = retValue.GetSize(1);    
    if(max_usersample > results_dim)
    {
        std::stringstream s;
        s << VIS72_TMU_SUPPORT::GetHardwareTypeName(pins) << ": Results array is not large enough to hold all the samples";
        UTL_ReportError(
                UTL_ERR_GENERIC_CRITICAL,
                s.str().c_str(),
                *ThePropertyManager->GetCurrentPins(),
                NO_SITES,
                IntS(results_dim),
                __FILE__,
                __LINE__);
        return;
    }
    
    // check for busy and clear run status
    HardwareReader::WaitAndClear(resources_TSU, PrVis72TmuTimeOutBool);

    // read the results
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
    for(SiteIter site = ActiveSites.Begin(); !site.End(); ++site)
    {
        FloatS2DRef res_persite = retValue[*site];
        double *start, *stop;
        
        res_persite.GetPointers(start, stop);

        for(utl_IPinMLIter piter = pins.Begin(*site); !piter.End(); ++piter)
        {
            const int instance = (*piter).GetInstance();
            double* p_res;
                        
            p_res = start + (results_dim * (*piter).GetPinIndex());
            
            std::stringstream s;
            switch (PrVis72TmuMeasureType->GetCache(instance))
            {
                case UTL::TMU_MEASURE_RISE_TIME:
                    MeasureResultHandler::HandleRisetime(
                            instance, 
                            resultmap[(*piter).GetTesterBusResourceItem().getRsrcNum()],
                            p_res, 
                            NULL,
                            PrVis72TmuSamples,
                            PrVis72TmuTriggerEventDelay,
                            PrVis72TmuMeasureInvalid);
                    break;
                case UTL::TMU_MEASURE_FALL_TIME:
                    MeasureResultHandler::HandleFalltime(
                            instance, 
                            resultmap[(*piter).GetTesterBusResourceItem().getRsrcNum()],
                            p_res,
                            NULL,
                            PrVis72TmuSamples,
                            PrVis72TmuTriggerEventDelay,
                            PrVis72TmuMeasureInvalid);
                    break;
                case UTL::TMU_MEASURE_FREQUENCY:
                    MeasureResultHandler::HandleFrequency(
                            instance, 
                            resultmap[(*piter).GetTesterBusResourceItem().getRsrcNum()],
                            p_res,
                            NULL,
                            PrVis72TmuSamples,
                            PrVis72TmuMeasureInvalid);
                    break;
                case UTL::TMU_MEASURE_PERIOD:
                    MeasureResultHandler::HandlePeriod(
                            instance, 
                            resultmap[(*piter).GetTesterBusResourceItem().getRsrcNum()],
                            p_res,
                            NULL,
                            PrVis72TmuSamples,
                            PrVis72TmuMeasureInvalid);
                    break;
                case UTL::TMU_MEASURE_FREQUENCY_COUNTER:
                    s << VIS72_TMU_SUPPORT::GetHardwareTypeName(pins) << ": Measure type TMU_MEASURE_FREQUENCY_COUNTER cannot be combined with ReadMeasureSamples";
                    UTL_ReportError(
                        UTL_ERR_INVALID_PARAMETER,
                        s.str().c_str(),
                        *ThePropertyManager->GetCurrentPins(),
                        NO_SITES,
                        TMUMeasureModeS(PrVis72TmuMeasureType->GetCache(instance)),
                        __FILE__,
                        __LINE__);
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
                                p_res,
                                NULL,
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
                            p_res,
                            NULL,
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
                            p_res,
                            NULL,
                            PrVis72TmuSamples,
                            PrVis72TmuTriggerEventDelay,
                            PrVis72TmuMeasureInvalid,
                            PrVis72TmuStartEdge);
                    break;
                case UTL::TMU_MEASURE_DIGITIZED:
                    MeasureResultHandler::HandleDigitize(
                            instance, 
                            resultmap[(*piter).GetTesterBusResourceItem().getRsrcNum()],
                            p_res,
                            NULL,
                            PrVis72TmuSamples,
                            PrVis72TmuDigitizeMode,
                            PrVis72TmuMeasureInvalid);
                    break;
                default:
                    // unreachable: no access from tmu.cpp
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
}
