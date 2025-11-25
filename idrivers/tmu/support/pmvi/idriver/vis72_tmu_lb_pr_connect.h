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

class VIS72_TMU_PR_CONNECT_PATH: public UTL_PROPERTY_ENUM_PM1D<UTL::TMU_CONNECT_PATH>
{
public:
    VIS72_TMU_PR_CONNECT_PATH (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
        : UTL_PROPERTY_ENUM_PM1D<UTL::TMU_CONNECT_PATH> (propertyId , usageFlags , maxChannels, VIS72::TMU_LB::CONNECT_PATH_DFLT)
    {
        AddConstraint( UTL::TMU_DIRECT_TO_DUT);
    }
};


class VIS72_TMU_PR_CONNECT_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:
    VIS72_TMU_PR_CONNECT_SETUP (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
            : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags)
    {}

    virtual bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    virtual bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;
    virtual void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
private:
    bool ValidateImpl (const utl_HWAttr& pinHwAttr, const UTL_GENERIC_STRUCT& value) const;
};


