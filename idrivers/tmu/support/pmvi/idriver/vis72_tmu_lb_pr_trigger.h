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
#include "dev/UTLDriverSupport.h"
#include "support_lib/include/vis72/vis72_lang.h"

//Forward Declaration
class VIS72_TMU_PR_TRIGGER_TIME_DELAY;
class VIS72_TMU_PR_MEASURE_TYPE;
class VIS72_TMU_PR_SAMPLES;
class VIS72_TMU_PR_TRIGGER_EVENT_DELAY;
class VIS72_TMU_PR_TRIGGER_TYPE;
class VIS72_TMU_PR_TRIGGER_EDGE;
class VIS72_TMU_PR_TRIGGER_SYNC;
class VIS72_TMU_PR_HARDWARE_REC_MODE;
class VIS72_TMU_PR_SYNCREF_LINE_INTRNL;
class VIS72_TMU_PR_START_COMPARATOR;
class VIS72_TMU_PR_START_EDGE;
class VIS72_TMU_PR_STOP_COMPARATOR;


class VIS72_TMU_PR_SYNCREF_LINE_INTRNL: public UTL_PROPERTY_INT_PM1D
{
public:
    VIS72_TMU_PR_SYNCREF_LINE_INTRNL (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
        : UTL_PROPERTY_INT_PM1D(propertyId , usageFlags , maxChannels, 0)
    {
    }
};

class VIS72_TMU_PR_TRIGGER_TYPE: public UTL_PROPERTY_ENUM_PM1D<UTL::TMU_TRIGGER_TYPE>
{
public:
    VIS72_TMU_PR_TRIGGER_TYPE (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
        : UTL_PROPERTY_ENUM_PM1D<UTL::TMU_TRIGGER_TYPE> (propertyId , usageFlags , maxChannels, VIS72::TMU_LB::TRIGGER_TYPE_DFLT)
    {
        AddConstraint( UTL::TMU_TRIGGER_IMMEDIATE );
        AddConstraint( UTL::TMU_TRIGGER_ON_PIN );
        AddConstraint( UTL::TMU_TRIGGER_ON_SYNCREF );
    }
};



class VIS72_TMU_PR_TRIGGER_EDGE: public UTL_PROPERTY_ENUM_PM1D<UTL::TMU_EDGE_TYPE>
{
public:
    VIS72_TMU_PR_TRIGGER_EDGE (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
        : UTL_PROPERTY_ENUM_PM1D<UTL::TMU_EDGE_TYPE> (propertyId , usageFlags , maxChannels, VIS72::TMU_LB::EDGE_TYPE_DFLT)
    {
        AddConstraint( UTL::TMU_RISING_EDGE );
        AddConstraint( UTL::TMU_FALLING_EDGE );
    }
};

class VIS72_TMU_PR_TRIGGER_SYNC: public UTL_PROPERTY_STRING_PM1D
{
public:
    VIS72_TMU_PR_TRIGGER_SYNC (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
        : UTL_PROPERTY_STRING_PM1D (propertyId , usageFlags , maxChannels, VIS72::TMU_LB::TRIGGER_SYNC_DFLT)
    {}
};

class VIS72_TMU_PR_TRIGGER_TIME_DELAY: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    VIS72_TMU_PR_TRIGGER_TIME_DELAY (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
        : UTL_PROPERTY_FLOAT_PM1D (propertyId, usageFlags, maxChannels, VIS72::TMU_LB::TRIGGER_TIME_DELAY_DFLT )
    {}

    virtual void GetConstraints (double& min, double& max) const
    {
        min = VIS72::TMU_LB::TRIGGER_TIME_DELAY_MIN;
        max = VIS72::TMU_LB::TRIGGER_TIME_DELAY_MAX;
    }
};

class VIS72_TMU_PR_TRIGGER_EVENT_DELAY: public UTL_PROPERTY_UNSIGNED_PM1D
{
public:
    VIS72_TMU_PR_TRIGGER_EVENT_DELAY (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
        : UTL_PROPERTY_UNSIGNED_PM1D (propertyId, usageFlags, maxChannels, VIS72::TMU_LB::TRIGGER_EVENT_DELAY_DFLT )
    {}

    virtual void GetConstraints (unsigned int & min, unsigned int & max) const
    {
        min = VIS72::TMU_LB::TRIGGER_EVENT_DELAY_MIN;
        max = VIS72::TMU_LB::TRIGGER_EVENT_DELAY_MAX;
    }
};

class VIS72_TMU_PR_TRIGGER_DELAY_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:
    VIS72_TMU_PR_TRIGGER_DELAY_SETUP (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags);
    virtual bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    virtual void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
    void setPropertiesAndCriteria(VIS72_TMU_PR_TRIGGER_TIME_DELAY* prVis72TmuTriggerTimeDelay, VIS72_TMU_PR_MEASURE_TYPE* prVis72TmuMeasureType, 
                                  VIS72_TMU_PR_SAMPLES* prVis72TmuSamples, VIS72_TMU_PR_TRIGGER_EVENT_DELAY* prVis72TmuTriggerEventDelay);

private:
    void SetupCriteria();
    
    UTL_SERIALIZE_CRITERIA m_Criteria_TimeDelay;

    enum CRITERIA_ID_HWS
    {
        CRITERIA_ID_TIME_DELAY
    };

    VIS72_TMU_PR_TRIGGER_TIME_DELAY* PrVis72TmuTriggerTimeDelay;
    VIS72_TMU_PR_MEASURE_TYPE* PrVis72TmuMeasureType;
    VIS72_TMU_PR_SAMPLES* PrVis72TmuSamples;
    VIS72_TMU_PR_TRIGGER_EVENT_DELAY* PrVis72TmuTriggerEventDelay;
};

class VIS72_TMU_PR_TRIGGER_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:
    VIS72_TMU_PR_TRIGGER_SETUP (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags);
    virtual bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    virtual void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
    void setProperties(VIS72_TMU_PR_TRIGGER_TYPE* prVis72TmuTriggerType, VIS72_TMU_PR_TRIGGER_EDGE* prVis72TmuTriggerEdge, VIS72_TMU_PR_TRIGGER_SYNC* prVis72TmuTriggerSync, 
                       VIS72_TMU_PR_HARDWARE_REC_MODE* prVis72TmuHardwareRecMode, VIS72_TMU_PR_SYNCREF_LINE_INTRNL* prVis72TmuSyncRefLineInternal, VIS72_TMU_PR_MEASURE_TYPE* prVis72TmuMeasureType,
                       VIS72_TMU_PR_START_COMPARATOR* prVis72TmuStartComparator, VIS72_TMU_PR_START_EDGE* prVis72TmuStartEdge, VIS72_TMU_PR_STOP_COMPARATOR* prVis72TmuStopComparator);
private:
    void WriteTypeImmediate(const utl_IPinML& pins,const UTL_TMU_TRIGGER_STRUCT& value);
    void WriteTypeOnSyncRef(const utl_IPinML& pins,const UTL_TMU_TRIGGER_STRUCT& value);
    void WriteTypeOnPin(const utl_IPinML& pins,const UTL_TMU_TRIGGER_STRUCT& value);
    unsigned int GetRecordArm(int instance);

    VIS72_TMU_PR_TRIGGER_TYPE* PrVis72TmuTriggerType;
    VIS72_TMU_PR_TRIGGER_EDGE* PrVis72TmuTriggerEdge;
    VIS72_TMU_PR_TRIGGER_SYNC* PrVis72TmuTriggerSync;
    VIS72_TMU_PR_HARDWARE_REC_MODE* PrVis72TmuHardwareRecMode;
    VIS72_TMU_PR_SYNCREF_LINE_INTRNL* PrVis72TmuSyncRefLineInternal;
    VIS72_TMU_PR_MEASURE_TYPE* PrVis72TmuMeasureType;
    VIS72_TMU_PR_START_COMPARATOR* PrVis72TmuStartComparator;
    VIS72_TMU_PR_START_EDGE* PrVis72TmuStartEdge;
    VIS72_TMU_PR_STOP_COMPARATOR* PrVis72TmuStopComparator;
};

class VIS72_TMU_PR_HARDWARE_REC_MODE: public UTL_PROPERTY_UNSIGNED_PM1D
{
public:
    VIS72_TMU_PR_HARDWARE_REC_MODE (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
        : UTL_PROPERTY_UNSIGNED_PM1D (propertyId , usageFlags , maxChannels,  VIS72::TMU_LB::RECMODE_HARDWARE_DFLT)
    {
    }
};
