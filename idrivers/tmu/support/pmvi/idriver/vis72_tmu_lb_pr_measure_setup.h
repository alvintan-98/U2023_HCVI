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
class VIS72_TMU_PR_SAMPLES;
class VIS72_TMU_PR_TRIGGER_EVENT_DELAY;
class VIS72_TMU_PR_HARDWARE_TSU_LB_MODE;
class VIS72_TMU_PR_START_COMPARATOR;
class VIS72_TMU_PR_START_EDGE;
class VIS72_TMU_PR_STOP_COMPARATOR;
class VIS72_TMU_PR_STOP_EDGE;
class VIS72_TMU_PR_SYNCREF_LINE_INTRNL;
class VIS72_TMU_PR_MEASUREDELAY_REFPIN;
class VIS72_TMU_PR_DIGITIZE_MODE;
class VIS72_TMU_PR_MEASURE_TYPE;
class VIS72_TMU_PR_MEASUREDELAY_REF_PGID;

class VIS72_TMU_PR_MEASURE_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:
    VIS72_TMU_PR_MEASURE_SETUP (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags);
    virtual bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    virtual void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
    void setProperties(VIS72_TMU_PR_SAMPLES* prVis72TmuSamples, VIS72_TMU_PR_TRIGGER_EVENT_DELAY* prVis72TmuTriggerEventDelay, VIS72_TMU_PR_HARDWARE_TSU_LB_MODE* prVis72TmuHardwareTSUMode,
                       VIS72_TMU_PR_START_COMPARATOR* prVis72TmuStartComparator, VIS72_TMU_PR_START_EDGE* prVis72TmuStartEdge, VIS72_TMU_PR_STOP_COMPARATOR* prVis72TmuStopComparator, 
                       VIS72_TMU_PR_STOP_EDGE* prVis72TmuStopEdge, VIS72_TMU_PR_SYNCREF_LINE_INTRNL* prVis72TmuSyncRefLineInternal, VIS72_TMU_PR_MEASUREDELAY_REFPIN* prVis72TmuMeasureDelayRefPin,
                       VIS72_TMU_PR_DIGITIZE_MODE* prVis72TmuDigitizeMode, VIS72_TMU_PR_MEASURE_TYPE* prVis72TmuMeasureType, VIS72_TMU_PR_MEASUREDELAY_REF_PGID* prVis72TmuMeasureDelayRefPgid);

private:
    static bool CheckSamples(const utl_IPinML& pins, const UTL_TMU_MEASURE_STRUCT& value, const VIS72_TMU_PR_SAMPLES* PrVis72TmuSamples, const VIS72_TMU_PR_TRIGGER_EVENT_DELAY* PrVis72TmuTriggerEventDelay);
    static bool CheckExpectedFrequency(const utl_IPinML& pins, const UTL_TMU_MEASURE_STRUCT& value);
    static bool CheckStartEdge(const utl_IPinML& pins,const UTL_TMU_MEASURE_STRUCT& value);
    static bool CheckStartEdgeAndComparators(const utl_IPinML& pins,const UTL_TMU_MEASURE_STRUCT& value);

    void WriteMeasureFrequencyOrPeriod(const utl_IPinML& pins, const UTL_TMU_MEASURE_STRUCT& value);

    void WriteMeasureRiseTime(const utl_IPinML& pins, const UTL_TMU_MEASURE_STRUCT& value);
    void WriteMeasureFallTime(const utl_IPinML& pins, const UTL_TMU_MEASURE_STRUCT& value);

    void WriteMeasurePulseWidth(const utl_IPinML& pins, const UTL_TMU_MEASURE_STRUCT& value);
    void WriteMeasureDelay(const utl_IPinML& pins, const UTL_TMU_MEASURE_STRUCT& value);
    void WriteMeasureDutyCycle(const utl_IPinML& pins, const UTL_TMU_MEASURE_STRUCT& value);
    void WriteMeasureDigitize(const utl_IPinML& pins, const UTL_TMU_MEASURE_STRUCT& value);
    
    VIS72_TMU_PR_SAMPLES*                PrVis72TmuSamples;
    VIS72_TMU_PR_TRIGGER_EVENT_DELAY*    PrVis72TmuTriggerEventDelay;
    VIS72_TMU_PR_HARDWARE_TSU_LB_MODE*   PrVis72TmuHardwareTSUMode;
    VIS72_TMU_PR_START_COMPARATOR*       PrVis72TmuStartComparator;
    VIS72_TMU_PR_START_EDGE*             PrVis72TmuStartEdge;
    VIS72_TMU_PR_STOP_COMPARATOR*        PrVis72TmuStopComparator;
    VIS72_TMU_PR_STOP_EDGE*              PrVis72TmuStopEdge;
    VIS72_TMU_PR_SYNCREF_LINE_INTRNL*    PrVis72TmuSyncRefLineInternal;
    VIS72_TMU_PR_MEASUREDELAY_REFPIN*    PrVis72TmuMeasureDelayRefPin;
    VIS72_TMU_PR_DIGITIZE_MODE*          PrVis72TmuDigitizeMode;
    VIS72_TMU_PR_MEASURE_TYPE*           PrVis72TmuMeasureType;
    VIS72_TMU_PR_MEASUREDELAY_REF_PGID*  PrVis72TmuMeasureDelayRefPgid;
};

class VIS72_TMU_PR_MEASUREDELAY_REF_PGID: public UTL_PROPERTY_INT_PM1D
{
public:
    VIS72_TMU_PR_MEASUREDELAY_REF_PGID (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
        : UTL_PROPERTY_INT_PM1D ((int)propertyId , usageFlags , maxChannels, -2)
    {
    }
};

class VIS72_TMU_PR_MEASUREDELAY_REFPIN: public UTL_PROPERTY_STRING_PM1D
{
public:
    VIS72_TMU_PR_MEASUREDELAY_REFPIN (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
        : UTL_PROPERTY_STRING_PM1D ((int)propertyId , usageFlags , maxChannels, "")
    {
    }
};

class VIS72_TMU_PR_HARDWARE_TSU_LB_MODE: public UTL_PROPERTY_UNSIGNED_PM1D
{
public:
    VIS72_TMU_PR_HARDWARE_TSU_LB_MODE (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
        : UTL_PROPERTY_UNSIGNED_PM1D (propertyId , usageFlags , maxChannels,  VIS72::TMU_LB::TSUMODE_HARDWARE_DFLT)
    {
    }
};