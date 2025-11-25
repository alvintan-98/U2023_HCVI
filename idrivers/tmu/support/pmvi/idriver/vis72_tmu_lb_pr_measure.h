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
#include "UTLDriverSupport.h"

class VIS72_TMU_PR_INVALID_MEASURE_VALUE: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    VIS72_TMU_PR_INVALID_MEASURE_VALUE (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
            : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxChannels, UTL_FAIL_VALUE)
    {}
};

class VIS72_TMU_PR_DIGITIZE_MODE: public UTL_PROPERTY_ENUM_PM1D<UTL::TMU_DIGITIZE_MODE>
{
public:
    VIS72_TMU_PR_DIGITIZE_MODE (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
        : UTL_PROPERTY_ENUM_PM1D<UTL::TMU_DIGITIZE_MODE> (propertyId , usageFlags , maxChannels, VIS72::TMU_LB::DIGITIZE_MODE_DFLT)
    {
        AddConstraint(UTL::TMU_DIGITIZE_ABSOLUTE);
        AddConstraint(UTL::TMU_DIGITIZE_RELATIVE);
    }
};

class VIS72_TMU_PR_MEASURE_TYPE: public UTL_PROPERTY_ENUM_PM1D<UTL::TMU_MEASURE_TYPE>
{
public:
    VIS72_TMU_PR_MEASURE_TYPE (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
        : UTL_PROPERTY_ENUM_PM1D<UTL::TMU_MEASURE_TYPE> (propertyId , usageFlags , maxChannels, VIS72::TMU_LB::MEASURE_TYPE_DFLT )
    {
        AddConstraint( UTL::TMU_MEASURE_FREQUENCY );
        AddConstraint( UTL::TMU_MEASURE_PERIOD );
        AddConstraint( UTL::TMU_MEASURE_DELAY );
        AddConstraint( UTL::TMU_MEASURE_RISE_TIME );
        AddConstraint( UTL::TMU_MEASURE_FALL_TIME );
        AddConstraint( UTL::TMU_MEASURE_PULSE_WIDTH );
        AddConstraint( UTL::TMU_MEASURE_FREQUENCY_COUNTER );
    }
};

class VIS72_TMU_PR_MEASURE_MODE: public UTL_PROPERTY_ENUM_PM1D<UTL::TMU_MEASURE_MODE>
{
public:
    VIS72_TMU_PR_MEASURE_MODE (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels);
    virtual void Write (const utl_IPinML& pins, const EnumM1D<UTL::TMU_MEASURE_MODE>& value);
private:
    UTL_SERIALIZE_CRITERIA m_Criteria_MeasureMode;
    
    enum CRITERIA_ID_MMODE
    {
        CRITERIA_ID_MEASURE_MODE    //Measure mode
    };
};

class VIS72_TMU_PR_MEASURE_TRIGGER_MODE: public UTL_PROPERTY_ENUM_PM1D<UTL::TMU_TRIGGER_MODE>
{
public:
    VIS72_TMU_PR_MEASURE_TRIGGER_MODE (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
        : UTL_PROPERTY_ENUM_PM1D<UTL::TMU_TRIGGER_MODE> (propertyId , usageFlags , maxChannels, VIS72::TMU_LB::MEASURE_TRIGGER_MODE_DFLT)
    {
        AddConstraint(UTL::TMU_TRIGGER_NOW);
        AddConstraint(UTL::TMU_TRIGGER_START);
    }
};
