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
#include "vis72_tmu_lb_measureresulthandler.h"
#include "vis72_tmu_lb_hwreader.h"
#include "vis72_tmu_lb_pr_samples.h"
#include "vis72_tmu_lb_pr_trigger.h"
#include "vis72_tmu_lb_pr_measure.h"
#include "vis72_tmu_lb_pr_startstop.h"
#include "vis72_tmu_lb_pr_readfreqcnt.h"
#include "vis72_tmu_lb_pr_readgatetime.h"

namespace VIS72_TMU_LB
{
    extern UTL_PROPERTY_MANAGER* ThePropertyManager;
}

namespace
{
    const double VIS72_TSU_RESOLUTION = VIS72::TMU_LB::DFLT_LSB;
}

using namespace VIS72_TMU_LB;
using namespace LTXC::PHX_VIS72::SEG1::HAWK;

void MeasureResultHandler::HandleRisetime(const int instance, const LTXC::Cosmos::ArrayOfInt& hexvals, double* p_results, double* p_avgvalue, const VIS72_TMU_PR_SAMPLES* PrVis72TmuSamples, 
                                          const VIS72_TMU_PR_TRIGGER_EVENT_DELAY* PrVis72TmuTriggerEventDelay, const VIS72_TMU_PR_INVALID_MEASURE_VALUE* PrVis72TmuMeasureInvalid)
{
    int     i_result = 0;
    signed int    calc_data[2];
    signed int    calc_transition[2];
    int     calc_index = 0;
    bool    valid_result = true;
    double  result;
    int     avg_counter = 0;
    
    const bool do_samples = (NULL != p_results);
    const bool do_average = (NULL != p_avgvalue);
    
    if(do_average)
    {
        *p_avgvalue = 0.0;
    }
    
    // double check on the number of samples the user provided
    // - prevent out of bounds
    // - pad results when needed
    const unsigned int user_samples = PrVis72TmuSamples->GetCache(instance);
    const unsigned int eventdelay   = PrVis72TmuTriggerEventDelay->GetCache(instance);
    const bool isSim = HardwareReader::IsSim();
    
    for (int index = eventdelay; ((index < hexvals.size()) || isSim) && (i_result < user_samples); ++index)
    {
        unsigned int data;
        unsigned int transition;
        
        if(isSim)
        {
            data = 0;
            transition = (0 == calc_index) ? TSU_LB_MEM_CLR : TSU_LB_MEM_CHR;
        }
        else
        {
            data = (hexvals[index] & TSU_LB_MEM_DATA);
            transition = (hexvals[index] & (TSU_LB_MEM_CHR | 
                                                TSU_LB_MEM_CHF | 
                                                TSU_LB_MEM_CLF | 
                                                TSU_LB_MEM_CLR));
        }
        
        switch(transition)
        {
            case TSU_LB_MEM_CHR:
            case TSU_LB_MEM_CLR:
                calc_data[calc_index] = data;
                calc_transition[calc_index] = transition;
                ++calc_index;
                break;
            default:
                valid_result = false;
                ++calc_index;
                break;
        }
        
        if(1 < calc_index)
        {
            // only calculate if we have seen different transitions (ie one of each)
            // all other cases report an invalid result
            if(valid_result && (calc_transition[0] != calc_transition[1]))
            {
                if(TSU_LB_MEM_CLR == calc_transition[0])
                { // Expected behaviour
                    /*
                             o____             o____       
                            /     \           /     \      
                           /       \         /       \     
                          /         \       /         \    
                    _____o           \_____o           \___
                    */
                    result = ((calc_data[1] - calc_data[0]) * VIS72_TSU_RESOLUTION);
                }
                else
                {   // odd case where the signal cause CHR to be triggered before CLR
                    // this means that the signal did not drop through CLF before rising again
                    /*
                             o____          x____           
                            /     \        /     \          
                           /       \______/       \         
                          /                        \       /
                    _____o                          \_____x
                    */
                    result = ((calc_data[0] - calc_data[1]) * VIS72_TSU_RESOLUTION);
                }
                
                if(do_average)
                {
                    *p_avgvalue += result;
                    ++avg_counter;
                }

                if(do_samples)
                {
                    p_results[i_result] = result;
                }
                
                // init again for the next samples
                calc_index = 0;
                valid_result = true;
            }
            else
            {
                // invalid result
                if(do_samples)
                {
                    p_results[i_result] = PrVis72TmuMeasureInvalid->GetCache(instance);
                }
                
                // init again for the next samples
                calc_index = 0;
                valid_result = true;
            }
            
            ++i_result;
        }
    }
    
    // incase less results were returned from the firmware, pad the rest of the array with invalid result values
    if(do_samples && (i_result < user_samples))
    {
        for(int i_pad = i_result; i_pad < user_samples; ++i_pad)
        {
            p_results[i_pad] = PrVis72TmuMeasureInvalid->GetCache(instance);
        }
    }
    
    if(do_average)
    {
        if((1 > hexvals.size()) && !isSim)
        { 
            // no samples, set invalid value
            *p_avgvalue = PrVis72TmuMeasureInvalid->GetCache(instance);
        }
        else if(1 < avg_counter)
        {
            // calculate the actual average value based on the number of valid samples seen
            *p_avgvalue /= avg_counter;
        }
    }
}

void MeasureResultHandler::HandleFalltime(const int instance, const LTXC::Cosmos::ArrayOfInt& hexvals, double* p_results, double* p_avgvalue, const VIS72_TMU_PR_SAMPLES* PrVis72TmuSamples, 
                                          const VIS72_TMU_PR_TRIGGER_EVENT_DELAY* PrVis72TmuTriggerEventDelay, const VIS72_TMU_PR_INVALID_MEASURE_VALUE* PrVis72TmuMeasureInvalid)
{
    int     i_result = 0;
    signed int    calc_data[2];
    signed int    calc_transition[2];
    int     calc_index = 0;
    bool    valid_result = true;
    double  result;
    int     avg_counter = 0;
    
    const bool do_samples = (NULL != p_results);
    const bool do_average = (NULL != p_avgvalue);
    
    if(do_average)
    {
        *p_avgvalue = 0.0;
    }
    
    // double check on the number of samples the user provided
    // - prevent out of bounds
    // - pad results when needed
    const unsigned int user_samples = PrVis72TmuSamples->GetCache(instance);
    const unsigned int eventdelay   = PrVis72TmuTriggerEventDelay->GetCache(instance);
    const bool isSim = HardwareReader::IsSim();
    
    for (int index = eventdelay; ((index < hexvals.size()) || isSim) && (i_result < user_samples); ++index)
    {
        unsigned int data;
        unsigned int transition;
        
        if(isSim)
        {
            data = 0;
            transition = (0 == calc_index) ? TSU_LB_MEM_CHF : TSU_LB_MEM_CLF;
        }
        else
        {
            data = (hexvals[index] & TSU_LB_MEM_DATA);
            transition = (hexvals[index] & (TSU_LB_MEM_CHR | 
                                                TSU_LB_MEM_CHF | 
                                                TSU_LB_MEM_CLF | 
                                                TSU_LB_MEM_CLR));
        }
        
        switch(transition)
        {
            case TSU_LB_MEM_CHF:
            case TSU_LB_MEM_CLF:
                calc_data[calc_index] = data;
                calc_transition[calc_index] = transition;
                ++calc_index;
                break;
            default:
                valid_result = false;
                ++calc_index;
                break;
        }
        
        if(1 < calc_index)
        {
            // only calculate if we have seen different transitions (ie one of each)
            // all other cases report an invalid result
            if(valid_result && (calc_transition[0] != calc_transition[1]))
            {
                if(TSU_LB_MEM_CHF == calc_transition[0])
                { // Expected behaviour
                    /*
                          ____o             ____o       
                         /     \           /     \      
                        /       \         /       \     
                       /         \       /         \    
                    __/           o_____/           o___
                    */
                    result = ((calc_data[1] - calc_data[0]) * VIS72_TSU_RESOLUTION);
                }
                else
                {   // odd case where the signal cause CLF to be triggered before CHF
                    // this means that the signal did not rise through CHR before rising again
                    /*
                             ____o                            ____x           
                            /     \                          /     \          
                           /       \         _______        /       \         
                          /         \       /       \      /         \       /
                    _____/           o_____/         x____/           \_____/
                    */
                    result = ((calc_data[0] - calc_data[1]) * VIS72_TSU_RESOLUTION);
                }
                
                if(do_average)
                {
                    *p_avgvalue += result;
                    ++avg_counter;
                }

                if(do_samples)
                {
                    p_results[i_result] = result;
                }
                
                // init again for the next samples
                calc_index = 0;
                valid_result = true;
            }
            else
            {
                // invalid result
                if(do_samples)
                {
                    p_results[i_result] = PrVis72TmuMeasureInvalid->GetCache(instance);
                }
                
                // init again for the next samples
                calc_index = 0;
                valid_result = true;
            }
            
            ++i_result;
        }
    }
    
    // incase less results were returned from the firmware, pad the rest of the array with invalid result values
    if(do_samples && (i_result < user_samples))
    {
        for(int i_pad = i_result; i_pad < user_samples; ++i_pad)
        {
            p_results[i_pad] = PrVis72TmuMeasureInvalid->GetCache(instance);
        }
    }
    
    if(do_average)
    {
        if((1 > hexvals.size()) && !isSim)
        { 
            // no samples, set invalid value
            *p_avgvalue = PrVis72TmuMeasureInvalid->GetCache(instance);
        }
        else if(1 < avg_counter)
        {
            // calculate the actual average value based on the number of valid samples seen
            *p_avgvalue /= avg_counter;
        }
    }
}

void MeasureResultHandler::HandleDigitize(const int instance, const LTXC::Cosmos::ArrayOfInt& hexvals, double* p_results, double* p_avgvalue, const VIS72_TMU_PR_SAMPLES* PrVis72TmuSamples, 
                                          const VIS72_TMU_PR_DIGITIZE_MODE* PrVis72TmuDigitizeMode, const VIS72_TMU_PR_INVALID_MEASURE_VALUE* PrVis72TmuMeasureInvalid)
{
    int     i_result = 0;
    signed int    calc_data;
    signed int    calc_transition;
    bool    valid_result = true;
    double  result;
    double  prev_result = 0.0;
    double  temp_result = 0.0;
    int     avg_counter = 0;
    
    const bool do_samples = (NULL != p_results);
    const bool do_average = (NULL != p_avgvalue);
    
    if(do_average)
    {
        *p_avgvalue = 0.0;
    }
    
    // double check on the number of samples the user provided
    // - prevent out of bounds
    // - pad results when needed
    const unsigned int user_samples = PrVis72TmuSamples->GetCache(instance);
    const int dig_mode = PrVis72TmuDigitizeMode->GetCache(instance);
    const bool isSim = HardwareReader::IsSim();
    
    for (int index = 0; ((index < hexvals.size()) || isSim) && (i_result < user_samples); ++index)
    {
        unsigned int data;
        unsigned int transition;
        
        if(isSim)
        {
            data = 0;
            transition = TSU_LB_MEM_CHR;
        }
        else
        {
            data = (hexvals[index] & TSU_LB_MEM_DATA);
            transition = (hexvals[index] & (TSU_LB_MEM_CHR | 
                                                TSU_LB_MEM_CHF | 
                                                TSU_LB_MEM_CLF | 
                                                TSU_LB_MEM_CLR));
        }
        
        switch(transition)
        {
            case TSU_LB_MEM_CHR:
            case TSU_LB_MEM_CHF:
                calc_data = data;
                calc_transition = transition;
                valid_result = true;
                break;
            default:
                valid_result = false;
                break;
        }
        
        if(valid_result)
        {
            /*
                     o___o             o___o       
                    /     \           /     \      
                   /       \         /       \     
                  /         \       /         \    
            _____/           \_____/           \___
            */
            
            if(TMU_DIGITIZE_RELATIVE == dig_mode)
            {
                temp_result = (calc_data * VIS72_TSU_RESOLUTION);
                result      = temp_result - prev_result;
                prev_result = temp_result;                
            }
            else
            {
                result = (calc_data * VIS72_TSU_RESOLUTION);
            }

            if(do_average)
            {
                *p_avgvalue += result;
                ++avg_counter;
            }

            if(do_samples)
            {
                p_results[i_result] = result;
            }
        }
        else
        {
            // invalid result
            if(do_samples)
            {
                p_results[i_result] = PrVis72TmuMeasureInvalid->GetCache(instance);
            }
        }
        ++i_result;
    }
    
    // incase less results were returned from the firmware, pad the rest of the array with invalid result values
    if(do_samples && (i_result < user_samples))
    {
        for(int i_pad = i_result; i_pad < user_samples; ++i_pad)
        {
            p_results[i_pad] = PrVis72TmuMeasureInvalid->GetCache(instance);
        }
    }
    
    if(do_average)
    {
        if((1 > hexvals.size()) && !isSim)
        { 
            // no samples, set invalid value
            *p_avgvalue = PrVis72TmuMeasureInvalid->GetCache(instance);
        }
        else if(1 < avg_counter)
        {
            // calculate the actual average value based on the number of valid samples seen
            *p_avgvalue /= avg_counter;
        }
    }
}

void MeasureResultHandler::HandlePulsewidth(const int instance, const LTXC::Cosmos::ArrayOfInt& hexvals, double* p_results, double* p_avgvalue, const VIS72_TMU_PR_SAMPLES* PrVis72TmuSamples, 
                                            const VIS72_TMU_PR_TRIGGER_EVENT_DELAY* PrVis72TmuTriggerEventDelay, const VIS72_TMU_PR_INVALID_MEASURE_VALUE* PrVis72TmuMeasureInvalid,
                                            const VIS72_TMU_PR_START_EDGE* PrVis72TmuStartEdge, const VIS72_TMU_PR_START_COMPARATOR* PrVis72TmuStartComparator)
{
    int     i_result = 0;
    signed int    calc_data[2];
    signed int    calc_transition[2];
    int     calc_index = 0;
    double  result;
    int     avg_counter = 0;
    
    const bool do_samples = (NULL != p_results);
    const bool do_average = (NULL != p_avgvalue);
    
    if(do_average)
    {
        *p_avgvalue = 0.0;
    }
    
    // double check on the number of samples the user provided
    // - prevent out of bounds
    // - pad results when needed
    const unsigned int user_samples = PrVis72TmuSamples->GetCache(instance);
    const unsigned int eventdelay   = PrVis72TmuTriggerEventDelay->GetCache(instance);
    const bool isSim = HardwareReader::IsSim();
    
    // keep track of the start edge
    unsigned int start_edge;
    if(TMU_RISING_EDGE == PrVis72TmuStartEdge->GetCache(instance))
    {
        if(TMU_CMP_HIGH == PrVis72TmuStartComparator->GetCache(instance))
        {
            // start edge on rising through CPOH
            start_edge = TSU_LB_MEM_CHR;
        }
        else
        {
            // start edge on rising through CPOL
            start_edge = TSU_LB_MEM_CLR;
        }
    }
    else
    {
        if(TMU_CMP_HIGH == PrVis72TmuStartComparator->GetCache(instance))
        {
            // start edge on falling through CPOH
            start_edge = TSU_LB_MODE_CHF;
        }
        else
        {
            // start edge on falling through CPOL
            start_edge = TSU_LB_MODE_CLF;
        }
    }
    
    for (int index = eventdelay; ((index < hexvals.size()) || isSim) && (i_result < user_samples); ++index)
    {
        unsigned int data;
        unsigned int transition;
        
        if(isSim)
        {
            data = 0;
            transition = (0 == calc_index) ? TSU_LB_MEM_CHR : TSU_LB_MODE_CHF;
        }
        else
        {
            data = (hexvals[index] & TSU_LB_MEM_DATA);
            transition = (hexvals[index] & (TSU_LB_MEM_CHR | 
                                                TSU_LB_MEM_CHF | 
                                                TSU_LB_MEM_CLF | 
                                                TSU_LB_MEM_CLR));
        }
        
        calc_data[calc_index] = data;
        calc_transition[calc_index] = transition;
        ++calc_index;
        
        if(1 < calc_index)
        {
            // only calculate if we have seen different transitions (ie one of each)
            // all other cases report an invalid result
            if((calc_transition[0] != calc_transition[1]))
            {
                result = ((calc_data[1] - calc_data[0]) * VIS72_TSU_RESOLUTION);
                
                if(do_average)
                {
                    *p_avgvalue += result;
                    ++avg_counter;
                }

                if(do_samples)
                {
                    p_results[i_result] = result;
                }
                
                // init again for the next samples
                calc_index = 0;
            }
            else
            {
                // invalid result
                if(do_samples)
                {
                    p_results[i_result] = PrVis72TmuMeasureInvalid->GetCache(instance);
                }
                
                // init again for the next samples
                calc_index = 0;
            }
            
            ++i_result;
        }
    }
    
    // incase less results were returned from the firmware, pad the rest of the array with invalid result values
    if(do_samples && (i_result < user_samples))
    {
        for(int i_pad = i_result; i_pad < user_samples; ++i_pad)
        {
            p_results[i_pad] = PrVis72TmuMeasureInvalid->GetCache(instance);
        }
    }
    
    if(do_average)
    {
        if((1 > hexvals.size()) && !isSim)
        { 
            // no samples, set invalid value
            *p_avgvalue = PrVis72TmuMeasureInvalid->GetCache(instance);
        }
        else if(1 < avg_counter)
        {
            // calculate the actual average value based on the number of valid samples seen
            *p_avgvalue /= avg_counter;
        }
    }
}

void MeasureResultHandler::HandleDutyCycle(const int instance, const LTXC::Cosmos::ArrayOfInt& hexvals, double* p_results, double* p_avgvalue, const VIS72_TMU_PR_SAMPLES* PrVis72TmuSamples, 
                                           const VIS72_TMU_PR_TRIGGER_EVENT_DELAY* PrVis72TmuTriggerEventDelay, const VIS72_TMU_PR_INVALID_MEASURE_VALUE* PrVis72TmuMeasureInvalid,
                                           const VIS72_TMU_PR_START_EDGE* PrVis72TmuStartEdge)
{
    int     i_result = 0;
    signed int    calc_data[3];
    signed int    calc_transition[3];
    int     calc_index = 0;
    double  result_T;
    double  result_P;
    double  result;
    int     avg_counter = 0;
    
    const bool do_samples = (NULL != p_results);
    const bool do_average = (NULL != p_avgvalue);
    
    if(do_average)
    {
        *p_avgvalue = 0.0;
    }
    
    // double check on the number of samples the user provided
    // - prevent out of bounds
    // - pad results when needed
    const unsigned int user_samples = PrVis72TmuSamples->GetCache(instance);
    const unsigned int eventdelay   = PrVis72TmuTriggerEventDelay->GetCache(instance);
    const bool isSim = HardwareReader::IsSim();
    
    // keep track of the start edge
    unsigned int start_edge = TSU_LB_MEM_CHR;
    if(TMU_FALLING_EDGE == PrVis72TmuStartEdge->GetCache(instance))
    {
        start_edge = TSU_LB_MEM_CHF;
    }
    
    for (int index = eventdelay; ((index < hexvals.size()) || isSim) && (i_result < user_samples); ++index)
    {
        unsigned int data;
        unsigned int transition;
        
        if(isSim)
        {
            data = 0;
            if(1 == calc_index) { transition = TSU_LB_MEM_CHF; }
            else                { transition = TSU_LB_MEM_CHR; }
        }
        else
        {
            data = (hexvals[index] & TSU_LB_MEM_DATA);
            transition = (hexvals[index] & (TSU_LB_MEM_CHR | 
                                                TSU_LB_MEM_CHF | 
                                                TSU_LB_MEM_CLF | 
                                                TSU_LB_MEM_CLR));
        }
        
        calc_data[calc_index] = data;
        calc_transition[calc_index] = transition;
        ++calc_index;
        
        if(2 < calc_index)
        {
            // only calculate if we have seen different transitions (ie one of each)
            // all other cases report an invalid result
            if((calc_transition[0] != calc_transition[1]) &&        // first differs from second
                    (calc_transition[0] == calc_transition[2]))     // first same as third (and thus differs from second)
            {
                result_T = ((calc_data[1] - calc_data[0]) * VIS72_TSU_RESOLUTION);
                result_P = ((calc_data[2] - calc_data[0]) * VIS72_TSU_RESOLUTION);
                if(result_P > result_T)
                {
                    result = result_T / result_P;
                }
                else
                {
                    result = 0.0;
                }
                        
                if(do_average)
                {
                    *p_avgvalue += result;
                    ++avg_counter;
                }

                if(do_samples)
                {
                    p_results[i_result] = result;
                }
            }
            else
            {
                // invalid result
                if(do_samples)
                {
                    p_results[i_result] = PrVis72TmuMeasureInvalid->GetCache(instance);
                }
            }
            
            // init again for the next samples
            // reuse the third sample as the first for the next result
            calc_data[0] = calc_data[2];
            calc_index = 1;
            
            ++i_result;
        }
    }
    
    // incase less results were returned from the firmware, pad the rest of the array with invalid result values
    if(do_samples && (i_result < user_samples))
    {
        for(int i_pad = i_result; i_pad < user_samples; ++i_pad)
        {
            p_results[i_pad] = PrVis72TmuMeasureInvalid->GetCache(instance);
        }
    }
    
    if(do_average)
    {
        if((1 > hexvals.size()) && !isSim)
        { 
            // no samples, set invalid value
            *p_avgvalue = PrVis72TmuMeasureInvalid->GetCache(instance);
        }
        else if(1 < avg_counter)
        {
            // calculate the actual average value based on the number of valid samples seen
            *p_avgvalue /= avg_counter;
        }
    }
}

void MeasureResultHandler::HandleFrequency(const int instance, const LTXC::Cosmos::ArrayOfInt& hexvals, double* p_results, double* p_avgvalue, const VIS72_TMU_PR_SAMPLES* PrVis72TmuSamples, 
                                           const VIS72_TMU_PR_INVALID_MEASURE_VALUE* PrVis72TmuMeasureInvalid)
{
    int     i_result = 0;
    signed int    calc_data;
    signed int    calc_transition;
    bool    valid_result = true;
    double  result;
    double  prev_result = 0.0;
    double  temp_result = 0.0;
    int     avg_counter = 0;
    
    const bool do_samples = (NULL != p_results);
    const bool do_average = (NULL != p_avgvalue);
    
    if(do_average)
    {
        *p_avgvalue = 0.0;
    }
    
    // double check on the number of samples the user provided
    // - prevent out of bounds
    // - pad results when needed
    const unsigned int user_samples = PrVis72TmuSamples->GetCache(instance);
    const bool isSim = HardwareReader::IsSim();
    
    for (int index = 0; ((index < hexvals.size()) || isSim) && (i_result < user_samples); ++index)
    {
        unsigned int data;
        unsigned int transition;
        
        if(isSim)
        {
            data = 0;
            transition = TSU_LB_MEM_CHR;
        }
        else
        {
            data = (hexvals[index] & TSU_LB_MEM_DATA);
            transition = (hexvals[index] & (TSU_LB_MEM_CHR | 
                                                TSU_LB_MEM_CHF | 
                                                TSU_LB_MEM_CLF | 
                                                TSU_LB_MEM_CLR));
        }
        
        switch(transition)
        {
            case TSU_LB_MEM_CHR:
            case TSU_LB_MEM_CHF:
                calc_data = data;
                calc_transition = transition;
                valid_result = true;
                break;
            default:
                valid_result = false;
                break;
        }
        
        if(valid_result)
        {
            temp_result = (calc_data * VIS72_TSU_RESOLUTION);
            result      = temp_result - prev_result;
            prev_result = temp_result;                

            if(0 < index)
            {
                if(do_average)
                {
                    if(0.0 < result)
                    {
                        *p_avgvalue += (1.0 / result);
                        ++avg_counter;
                    }
                }

                if(do_samples)
                {
                    if(0.0 < result)
                    {
                        p_results[i_result] = (1.0 / result);
                    }
                    else
                    {
                        if(isSim)
                        {
                            p_results[i_result] = 0.0;
                        }
                        else
                        {
                            p_results[i_result] = PrVis72TmuMeasureInvalid->GetCache(instance);
                        }
                    }
                }
                ++i_result;
            }
        }
        else
        {
            // invalid result
            if((do_samples) && (0 < index))
            {
                p_results[i_result] = PrVis72TmuMeasureInvalid->GetCache(instance);
                ++i_result;
            }
        }
    }
    
    // incase less results were returned from the firmware, pad the rest of the array with invalid result values
    if(do_samples && (i_result < user_samples))
    {
        for(int i_pad = i_result; i_pad < user_samples; ++i_pad)
        {
            p_results[i_pad] = PrVis72TmuMeasureInvalid->GetCache(instance);
        }
    }
    
    if(do_average)
    {
        if((1 > hexvals.size()) && !isSim)
        { 
            // no samples, set invalid value
            *p_avgvalue = PrVis72TmuMeasureInvalid->GetCache(instance);
        }
        else if(1 < avg_counter)
        {
            // calculate the actual average value based on the number of valid samples seen
            *p_avgvalue /= avg_counter;
        }
    }
}

void MeasureResultHandler::HandlePeriod(const int instance, const LTXC::Cosmos::ArrayOfInt& hexvals, double* p_results, double* p_avgvalue, 
                                        const VIS72_TMU_PR_SAMPLES* PrVis72TmuSamples, const VIS72_TMU_PR_INVALID_MEASURE_VALUE* PrVis72TmuMeasureInvalid)
{
    int     i_result = 0;
    signed int    calc_data;
    signed int    calc_transition;
    bool    valid_result = true;
    double  result;
    double  prev_result = 0.0;
    double  temp_result = 0.0;
    int     avg_counter = 0;
    
    const bool do_samples = (NULL != p_results);
    const bool do_average = (NULL != p_avgvalue);
    
    if(do_average)
    {
        *p_avgvalue = 0.0;
    }
    
    // double check on the number of samples the user provided
    // - prevent out of bounds
    // - pad results when needed
    const unsigned int user_samples = PrVis72TmuSamples->GetCache(instance);
    const bool isSim = HardwareReader::IsSim();
    
    for (int index = 0; ((index < hexvals.size()) || isSim) && (i_result < user_samples); ++index)
    {
        unsigned int data;
        unsigned int transition;
        
        if(isSim)
        {
            data = 0;
            transition = TSU_LB_MEM_CHR;
        }
        else
        {
            data = (hexvals[index] & TSU_LB_MEM_DATA);
            transition = (hexvals[index] & (TSU_LB_MEM_CHR | 
                                                TSU_LB_MEM_CHF | 
                                                TSU_LB_MEM_CLF | 
                                                TSU_LB_MEM_CLR));
        }
        
        switch(transition)
        {
            case TSU_LB_MEM_CHR:
            case TSU_LB_MEM_CHF:
                calc_data = data;
                calc_transition = transition;
                valid_result = true;
                break;
            default:
                valid_result = false;
                break;
        }
        
        if(valid_result)
        {
            temp_result = (calc_data * VIS72_TSU_RESOLUTION);
            result      = temp_result - prev_result;
            prev_result = temp_result;                

            if(0 < index)
            {
                if(do_average)
                {
                    *p_avgvalue += result;
                    ++avg_counter;
                }

                if(do_samples)
                {
                    p_results[i_result] = result;
                }
                
                ++i_result;
            }
        }
        else
        {
            // invalid result
            if((do_samples) && (0 < index))
            {
                p_results[i_result] = PrVis72TmuMeasureInvalid->GetCache(instance);
                ++i_result;
            }
        }
    }
    
    // incase less results were returned from the firmware, pad the rest of the array with invalid result values
    if(do_samples && (i_result < user_samples))
    {
        for(int i_pad = i_result; i_pad < user_samples; ++i_pad)
        {
            p_results[i_pad] = PrVis72TmuMeasureInvalid->GetCache(instance);
        }
    }
    
    if(do_average)
    {
        if((1 > hexvals.size()) && !isSim)
        { 
            // no samples, set invalid value
            *p_avgvalue = PrVis72TmuMeasureInvalid->GetCache(instance);
        }
        else if(1 < avg_counter)
        {
            // calculate the actual average value based on the number of valid samples seen
            *p_avgvalue /= avg_counter;
        }
    }
}

void MeasureResultHandler::HandleDelay(const int instance, const LTXC::Cosmos::ArrayOfInt& hexvals, const LTXC::Cosmos::ArrayOfInt& hexvals_RefPin, double* p_results, double* p_avgvalue,
                                       const VIS72_TMU_PR_SAMPLES* PrVis72TmuSamples, const VIS72_TMU_PR_TRIGGER_EVENT_DELAY* PrVis72TmuTriggerEventDelay, const VIS72_TMU_PR_INVALID_MEASURE_VALUE* PrVis72TmuMeasureInvalid)
{
    int     i_result = 0;
    double  result;
    double  res_pin = 0.0;
    double  res_ref = 0.0;
    int     avg_counter = 0;
    
    const bool do_samples = (NULL != p_results);
    const bool do_average = (NULL != p_avgvalue);
    
    if(do_average)
    {
        *p_avgvalue = 0.0;
    }
    
    // double check on the number of samples the user provided
    // - prevent out of bounds
    // - pad results when needed
    const unsigned int user_samples = PrVis72TmuSamples->GetCache(instance);
    const unsigned int eventdelay   = PrVis72TmuTriggerEventDelay->GetCache(instance);
    const bool isSim = HardwareReader::IsSim();
    
    for (int index = eventdelay; ((index < hexvals.size()) || isSim) && (i_result < user_samples); ++index)
    {
        unsigned int data_pin;
        unsigned int data_ref;
        
        if(isSim)
        {
            data_pin = 0;
            data_ref = 0;
        }
        else
        {
            data_pin    = (hexvals[index] & TSU_LB_MEM_DATA);
            data_ref    = (hexvals_RefPin[index] & TSU_LB_MEM_DATA);
        }
        
        res_pin     = (data_pin * VIS72_TSU_RESOLUTION);
        res_ref     = (data_ref * VIS72_TSU_RESOLUTION);
        result      = res_pin - res_ref; //start is on the ref pin
        
        if(do_average)
        {
            *p_avgvalue += result;
            ++avg_counter;
        }

        if(do_samples)
        {
            p_results[i_result] = result;
        }

        ++i_result;
    }
    
    // incase less results were returned from the firmware, pad the rest of the array with invalid result values
    if(do_samples && (i_result < user_samples))
    {
        for(int i_pad = i_result; i_pad < user_samples; ++i_pad)
        {
            p_results[i_pad] = PrVis72TmuMeasureInvalid->GetCache(instance);
        }
    }
    
    if(do_average)
    {
        if((1 > hexvals.size()) && !isSim)
        { 
            // no samples, set invalid value
            *p_avgvalue = PrVis72TmuMeasureInvalid->GetCache(instance);
        }
        else if(1 < avg_counter)
        {
            // calculate the actual average value based on the number of valid samples seen
            *p_avgvalue /= avg_counter;
        }
    }
}

void MeasureResultHandler::HandleFrequencyByCount(const int instance, unsigned int hexval, double* p_retValue, VIS72_TMU_PR_DIGITAL_FREQ_COUNT* PrVis72TmuPulseCount, const VIS72_TMU_PR_READ_GATE_TIME* PrVis72TmuGateTime,
                                                  const VIS72_TMU_PR_INVALID_MEASURE_VALUE* PrVis72TmuMeasureInvalid)
{
    unsigned int pulsecount;
    if(TMU_LB_FREQ_CTR_OVF == (hexval & TMU_LB_FREQ_CTR_OVF))
    {
        // on an overflow set the result to invalid result
        pulsecount = PrVis72TmuMeasureInvalid->GetCache(instance);
        PrVis72TmuPulseCount->SetCache(instance, pulsecount);
    }
    else
    {
        double gate_time = PrVis72TmuGateTime->GetCache(instance);
        
        if(HardwareReader::IsSim())
        {
            pulsecount = PrVis72TmuPulseCount->GetCache(instance);
        }
        else
        {
            pulsecount = (hexval & TMU_LB_FREQ_CTR_CTR);
        }
        (*p_retValue) = (double)(pulsecount) / gate_time;
        PrVis72TmuPulseCount->SetCache(instance, pulsecount);
    }
}
