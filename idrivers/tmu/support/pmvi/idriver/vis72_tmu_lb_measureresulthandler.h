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

#pragma once
#include "UnisonDriver.h"

//Forward Declaration
class VIS72_TMU_PR_SAMPLES;
class VIS72_TMU_PR_TRIGGER_EVENT_DELAY;
class VIS72_TMU_PR_INVALID_MEASURE_VALUE;
class VIS72_TMU_PR_DIGITIZE_MODE;
class VIS72_TMU_PR_START_EDGE;
class VIS72_TMU_PR_START_COMPARATOR;
class VIS72_TMU_PR_DIGITAL_FREQ_COUNT;
class VIS72_TMU_PR_READ_GATE_TIME;

namespace VIS72_TMU_LB
{
    class MeasureResultHandler
    {
    public:
        static void HandleRisetime(const int instance, const LTXC::Cosmos::ArrayOfInt& hexvals, double* p_results, double* p_avgvalue, const VIS72_TMU_PR_SAMPLES* PrVis72TmuSamples, 
                                   const VIS72_TMU_PR_TRIGGER_EVENT_DELAY* PrVis72TmuTriggerEventDelay, const VIS72_TMU_PR_INVALID_MEASURE_VALUE* PrVis72TmuMeasureInvalid);
        static void HandleFalltime(const int instance, const LTXC::Cosmos::ArrayOfInt& hexvals, double* p_results, double* p_avgvalue, const VIS72_TMU_PR_SAMPLES* PrVis72TmuSamples, 
                                   const VIS72_TMU_PR_TRIGGER_EVENT_DELAY* PrVis72TmuTriggerEventDelay, const VIS72_TMU_PR_INVALID_MEASURE_VALUE* PrVis72TmuMeasureInvalid);
        static void HandleDigitize(const int instance, const LTXC::Cosmos::ArrayOfInt& hexvals, double* p_results, double* p_avgvalue, const VIS72_TMU_PR_SAMPLES* PrVis72TmuSamples, 
                                   const VIS72_TMU_PR_DIGITIZE_MODE* PrVis72TmuDigitizeMode, const VIS72_TMU_PR_INVALID_MEASURE_VALUE* PrVis72TmuMeasureInvalid);
        static void HandlePulsewidth(const int instance, const LTXC::Cosmos::ArrayOfInt& hexvals, double* p_results, double* p_avgvalue, const VIS72_TMU_PR_SAMPLES* PrVis72TmuSamples, 
                                     const VIS72_TMU_PR_TRIGGER_EVENT_DELAY* PrVis72TmuTriggerEventDelay, const VIS72_TMU_PR_INVALID_MEASURE_VALUE* PrVis72TmuMeasureInvalid,
                                     const VIS72_TMU_PR_START_EDGE* PrVis72TmuStartEdge, const VIS72_TMU_PR_START_COMPARATOR* PrVis72TmuStartComparator);
        static void HandleDutyCycle(const int instance, const LTXC::Cosmos::ArrayOfInt& hexvals, double* p_results, double* p_avgvalue, const VIS72_TMU_PR_SAMPLES* PrVis72TmuSamples, 
                                    const VIS72_TMU_PR_TRIGGER_EVENT_DELAY* PrVis72TmuTriggerEventDelay, const VIS72_TMU_PR_INVALID_MEASURE_VALUE* PrVis72TmuMeasureInvalid,
                                    const VIS72_TMU_PR_START_EDGE* PrVis72TmuStartEdge);
        static void HandleFrequency(const int instance, const LTXC::Cosmos::ArrayOfInt& hexvals, double* p_results, double* p_avgvalue, const VIS72_TMU_PR_SAMPLES* PrVis72TmuSamples, 
                                    const VIS72_TMU_PR_INVALID_MEASURE_VALUE* PrVis72TmuMeasureInvalid);
        static void HandleDelay(const int instance, const LTXC::Cosmos::ArrayOfInt& hexvals, const LTXC::Cosmos::ArrayOfInt& hexvals_RefPin, double* p_results, double* p_avgvalue,
                                const VIS72_TMU_PR_SAMPLES* PrVis72TmuSamples, const VIS72_TMU_PR_TRIGGER_EVENT_DELAY* PrVis72TmuTriggerEventDelay, const VIS72_TMU_PR_INVALID_MEASURE_VALUE* PrVis72TmuMeasureInvalid);
        static void HandlePeriod(const int instance, const LTXC::Cosmos::ArrayOfInt& hexvals, double* p_results, double* p_avgvalue, 
                                 const VIS72_TMU_PR_SAMPLES* PrVis72TmuSamples, const VIS72_TMU_PR_INVALID_MEASURE_VALUE* PrVis72TmuMeasureInvalid);
        static void HandleFrequencyByCount(const int instance, unsigned int hexval, double* p_retValue, VIS72_TMU_PR_DIGITAL_FREQ_COUNT* PrVis72TmuPulseCount, 
                                           const VIS72_TMU_PR_READ_GATE_TIME* PrVis72TmuGateTime, const VIS72_TMU_PR_INVALID_MEASURE_VALUE* PrVis72TmuMeasureInvalid);
    };
}