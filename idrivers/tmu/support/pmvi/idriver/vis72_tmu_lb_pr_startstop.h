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

class VIS72_TMU_PR_START_COMPARATOR: public UTL_PROPERTY_ENUM_PM1D<UTL::TMU_COMPARATOR>
{
public:
    VIS72_TMU_PR_START_COMPARATOR (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
        : UTL_PROPERTY_ENUM_PM1D<UTL::TMU_COMPARATOR> (propertyId , usageFlags , maxChannels, VIS72::TMU_LB::START_COMPARATOR_DFLT)
    {
        AddConstraint(UTL::TMU_CMP_LOW);
        AddConstraint(UTL::TMU_CMP_HIGH);
    }
};

class VIS72_TMU_PR_STOP_COMPARATOR: public UTL_PROPERTY_ENUM_PM1D<UTL::TMU_COMPARATOR>
{
public:
    VIS72_TMU_PR_STOP_COMPARATOR (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
        : UTL_PROPERTY_ENUM_PM1D<UTL::TMU_COMPARATOR> (propertyId , usageFlags , maxChannels, VIS72::TMU_LB::STOP_COMPARATOR_DFLT)
    {
        AddConstraint(UTL::TMU_CMP_LOW);
        AddConstraint(UTL::TMU_CMP_HIGH);
    }
};

class VIS72_TMU_PR_START_EDGE: public UTL_PROPERTY_ENUM_PM1D<UTL::TMU_EDGE_TYPE>
{
public:
    VIS72_TMU_PR_START_EDGE (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
        : UTL_PROPERTY_ENUM_PM1D<UTL::TMU_EDGE_TYPE> (propertyId , usageFlags , maxChannels, VIS72::TMU_LB::START_EDGE_DFLT)
    {
        AddConstraint(UTL::TMU_RISING_EDGE);
        AddConstraint(UTL::TMU_FALLING_EDGE);
    }
};

class VIS72_TMU_PR_STOP_EDGE: public UTL_PROPERTY_ENUM_PM1D<UTL::TMU_EDGE_TYPE>
{
public:
    VIS72_TMU_PR_STOP_EDGE (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
        : UTL_PROPERTY_ENUM_PM1D<UTL::TMU_EDGE_TYPE> (propertyId , usageFlags , maxChannels, VIS72::TMU_LB::STOP_EDGE_DFLT)
    {
        AddConstraint(UTL::TMU_RISING_EDGE);
        AddConstraint(UTL::TMU_FALLING_EDGE);
    }
};
