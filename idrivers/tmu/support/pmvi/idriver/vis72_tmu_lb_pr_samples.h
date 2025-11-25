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

class VIS72_TMU_PR_SAMPLES: public UTL_PROPERTY_UNSIGNED_PM1D
{
public:
    VIS72_TMU_PR_SAMPLES (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
        : UTL_PROPERTY_UNSIGNED_PM1D (propertyId , usageFlags , maxChannels,  VIS72::TMU_LB::SAMPLES_DFLT)
    {
    };
    
    void GetSampleConstraints(const TMUMeasureTypeS& mType, unsigned int& min_samples, unsigned int& max_samples) const;
};

class VIS72_TMU_PR_HARDWARE_SAMPLES: public UTL_PROPERTY_UNSIGNED_PM1D
{
public:
    VIS72_TMU_PR_HARDWARE_SAMPLES (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
        : UTL_PROPERTY_UNSIGNED_PM1D (propertyId , usageFlags , maxChannels,  VIS72::TMU_LB::SAMPLES_HARDWARE_DFLT)
    {
    }
};