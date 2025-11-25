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
#include "vis72_tmu_lb_pr_samples.h"

using namespace LTXC::PHX_VIS72::SEG1::HAWK;

void VIS72_TMU_PR_SAMPLES::GetSampleConstraints(const TMUMeasureTypeS& mType, unsigned int& min_samples, unsigned int& max_samples) const
{
    switch(mType)
    {
        case TMU_MEASURE_FREQUENCY:
        case TMU_MEASURE_PERIOD:
            min_samples = VIS72::TMU_LB::MIN_SAMPLES_FREQ;
            max_samples = VIS72::TMU_LB::MAX_SAMPLES_FREQ;
            break;
        
        case TMU_MEASURE_DUTY_CYCLE:
            min_samples = VIS72::TMU_LB::MIN_SAMPLES_DUTYCYCLE;
            max_samples = VIS72::TMU_LB::MAX_SAMPLES_DUTYCYCLE;
            break;
            
        case TMU_MEASURE_DIGITIZED:
            min_samples = VIS72::TMU_LB::MIN_SAMPLES_DIGITIZE;
            max_samples = VIS72::TMU_LB::MAX_SAMPLES_DIGITIZE;
            break;

        case TMU_MEASURE_RISE_TIME:
        case TMU_MEASURE_FALL_TIME:
            min_samples = VIS72::TMU_LB::MIN_SAMPLES_RISEFALLTIME;
            max_samples = VIS72::TMU_LB::MAX_SAMPLES_RISEFALLTIME;
            break;

        case TMU_MEASURE_DELAY:
            min_samples = VIS72::TMU_LB::MIN_SAMPLES_DELAY;
            max_samples = VIS72::TMU_LB::MAX_SAMPLES_DELAY;
            break;

        case TMU_MEASURE_PULSE_WIDTH:
            min_samples = VIS72::TMU_LB::MIN_SAMPLES_PULSEWIDTH;
            max_samples = VIS72::TMU_LB::MAX_SAMPLES_PULSEWIDTH;
            break;

        default:
            min_samples = VIS72::TMU_LB::MIN_SAMPLES_TSU;
            max_samples = VIS72::TMU_LB::MAX_SAMPLES_TSU;
            break;
    }
}