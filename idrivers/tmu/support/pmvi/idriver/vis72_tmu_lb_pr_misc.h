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
class VIS72_TMU_PR_TIMEOUT;

class VIS72_TMU_PR_TEST_STATE: public UTL_PROPERTY_ENUM_PM1D<UTL::TM_RESULT>
{
public:
    VIS72_TMU_PR_TEST_STATE (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
        : UTL_PROPERTY_ENUM_PM1D<UTL::TM_RESULT> (propertyId , usageFlags , maxChannels, VIS72::TMU_LB::TEST_STATE_DFLT )
    {
        AddConstraint( UTL::TM_PASS );
        AddConstraint( UTL::TM_FAIL );
    }
};

class VIS72_TMU_PR_TIMEOUT_BOOL: public UTL_PROPERTY_BOOL_PM1D
{
public:
    VIS72_TMU_PR_TIMEOUT_BOOL (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels);
    virtual void Read (const utl_IPinML& pins, BoolM1D& value);
    bool Read (const LTXC::Core::Resource& resources);
    void setProperties(VIS72_TMU_PR_TIMEOUT* prVis72TmuTimeout);
private:
    VIS72_TMU_PR_TIMEOUT* PrVis72TmuTimeout;    
};

class VIS72_TMU_PR_TIMEOUT : public UTL_PROPERTY_FLOAT_S
{
public:
    VIS72_TMU_PR_TIMEOUT (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
        : UTL_PROPERTY_FLOAT_S (propertyId, usageFlags,  VIS72::TMU_LB::TIMEOUT_DFLT)
    {}

    virtual void GetConstraints (double& min, double& max) const
    {
        min = VIS72::TMU_LB::TIMEOUT_MIN;
        max = VIS72::TMU_LB::TIMEOUT_MAX;
    }
};

class VIS72_TMU_PR_MUX_MODE: public UTL_PROPERTY_ENUM_PM1D<UTL::TMU_MUX_MODE>
{
public:
    VIS72_TMU_PR_MUX_MODE (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
        : UTL_PROPERTY_ENUM_PM1D<UTL::TMU_MUX_MODE> (propertyId , usageFlags , maxChannels, VIS72::TMU_LB::MUX_MODE_DFLT)
    {
        AddConstraint(UTL::TMU_NON_MUXED );
        AddConstraint(UTL::TMU_DUAL_MUXED );
    }
};

class VIS72_TMU_SUPPORT
{
public:
    static void ReportHardwareType(int hwType, const char* hwTypeName);
    static const std::string GetHardwareTypeName(const utl_IPinML& pins);
    static const std::string GetHardwareTypeName(const utl_HWAttr& pinHwAttr);
};