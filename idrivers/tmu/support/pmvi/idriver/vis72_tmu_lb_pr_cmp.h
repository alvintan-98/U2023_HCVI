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
class VIS72_TMU_PR_MEASURE_MODE;
class VIS72_TMU_PR_TEST_STATE;

class VIS72_TMU_PR_CMP_VSTATE: public UTL_PROPERTY_ENUM_PM1D<UTL::TMU_CMP_STATE>
{
public:
    VIS72_TMU_PR_CMP_VSTATE (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
        : UTL_PROPERTY_ENUM_PM1D<UTL::TMU_CMP_STATE> (propertyId , usageFlags, maxChannels, VIS72::TMU_LB::CMP_VSTATE_DFLT)
    {
        SetupCriteria();
    }

    virtual void Read (const utl_IPinML& pins, TMUCMPStateM1D& invalue);

private:
    void SetupCriteria()
    {
        // do nothing, we use dummy criteria;
    }

    UTL_SERIALIZE_CRITERIA ReadHwCriteria;
};



class VIS72_TMU_PR_CMP_ISTATE: public UTL_PROPERTY_ENUM_PM1D<UTL::TMU_CMP_STATE>
{
public:
    VIS72_TMU_PR_CMP_ISTATE (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
        : UTL_PROPERTY_ENUM_PM1D<UTL::TMU_CMP_STATE> (propertyId , usageFlags, maxChannels, VIS72::TMU_LB::CMP_ISTATE_DFLT )
    {}

    virtual void Read (const utl_IPinML& pins, TMUCMPStateM1D& invalue);

private:
    void SetupCriteria()
    {
        // do nothing, we use dummy criteria;
    }

    UTL_SERIALIZE_CRITERIA ReadHwCriteria;
};



class VIS72_TMU_PR_TEST_CMP_SETUP: public UTL_PROPERTY_STRUCT_PINML
{

public:
    VIS72_TMU_PR_TEST_CMP_SETUP (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags);
    virtual void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
    void setProperties(VIS72_TMU_PR_MEASURE_MODE* prVis72TmuMeasureMode, VIS72_TMU_PR_TEST_STATE* prVis72TmuTestState);

private:
    VIS72_TMU_PR_MEASURE_MODE*           PrVis72TmuMeasureMode;
    VIS72_TMU_PR_TEST_STATE*             PrVis72TmuTestState;
};



