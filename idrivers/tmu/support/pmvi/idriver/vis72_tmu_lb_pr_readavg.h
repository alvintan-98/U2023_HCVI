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

#include "support_lib/include/vis72/vis72_lang.h"

//Forward Declaration
class VIS72_TMU_PR_MEASURE_TYPE;
class VIS72_TMU_PR_MEASUREDELAY_REF_PGID;
class VIS72_TMU_PR_SAMPLES;
class VIS72_TMU_PR_TRIGGER_EVENT_DELAY;
class VIS72_TMU_PR_INVALID_MEASURE_VALUE;
class VIS72_TMU_PR_START_EDGE;
class VIS72_TMU_PR_START_COMPARATOR;
class VIS72_TMU_PR_DIGITIZE_MODE;
class VIS72_TMU_PR_DIGITAL_FREQ_COUNT;
class VIS72_TMU_PR_READ_GATE_TIME;
class VIS72_TMU_PR_TIMEOUT_BOOL;

class VIS72_TMU_PR_READ_AVERAGE: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    VIS72_TMU_PR_READ_AVERAGE (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels);
    virtual void Read (const utl_IPinML& pins, FloatM1D& invalue);
    void setProperties(VIS72_TMU_PR_MEASURE_TYPE* prVis72TmuMeasureType, VIS72_TMU_PR_MEASUREDELAY_REF_PGID* prVis72TmuMeasureDelayRefPgid, VIS72_TMU_PR_SAMPLES* prVis72TmuSamples,
                       VIS72_TMU_PR_TRIGGER_EVENT_DELAY* prVis72TmuTriggerEventDelay, VIS72_TMU_PR_INVALID_MEASURE_VALUE* prVis72TmuMeasureInvalid, VIS72_TMU_PR_START_EDGE* prVis72TmuStartEdge,
                       VIS72_TMU_PR_START_COMPARATOR* prVis72TmuStartComparator, VIS72_TMU_PR_DIGITIZE_MODE* prVis72TmuDigitizeMode, VIS72_TMU_PR_DIGITAL_FREQ_COUNT* prVis72TmuPulseCount,
                       VIS72_TMU_PR_READ_GATE_TIME* prVis72TmuGateTime, VIS72_TMU_PR_TIMEOUT_BOOL* prVis72TmuTimeOutBool);
private:
    VIS72_TMU_PR_MEASURE_TYPE* PrVis72TmuMeasureType;
    VIS72_TMU_PR_MEASUREDELAY_REF_PGID* PrVis72TmuMeasureDelayRefPgid;
    VIS72_TMU_PR_SAMPLES* PrVis72TmuSamples;
    VIS72_TMU_PR_TRIGGER_EVENT_DELAY* PrVis72TmuTriggerEventDelay;
    VIS72_TMU_PR_INVALID_MEASURE_VALUE* PrVis72TmuMeasureInvalid;
    VIS72_TMU_PR_START_EDGE* PrVis72TmuStartEdge;
    VIS72_TMU_PR_START_COMPARATOR* PrVis72TmuStartComparator;
    VIS72_TMU_PR_DIGITIZE_MODE* PrVis72TmuDigitizeMode;
    VIS72_TMU_PR_DIGITAL_FREQ_COUNT* PrVis72TmuPulseCount;
    VIS72_TMU_PR_READ_GATE_TIME* PrVis72TmuGateTime;
    VIS72_TMU_PR_TIMEOUT_BOOL* PrVis72TmuTimeOutBool;
};
