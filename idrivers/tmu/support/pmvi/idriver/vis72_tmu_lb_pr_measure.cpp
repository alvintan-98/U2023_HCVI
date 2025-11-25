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

#include "vis72_tmu_lb_pr_measure.h"
#include "vis72_tmu_lb_pr_misc.h"
#include "PHX_VIS72.h"
#include <math.h>

namespace VIS72_TMU_LB
{
    extern UTL_PROPERTY_MANAGER* ThePropertyManager;
}

using namespace VIS72_TMU_LB;
using namespace LTXC::PHX_VIS72::SEG1::HAWK;
using namespace VIS72::VI::AD5560;

// TODO: set default to -1 for now since the VI driver sets it by default to now connected
VIS72_TMU_PR_MEASURE_MODE::VIS72_TMU_PR_MEASURE_MODE (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
        : UTL_PROPERTY_ENUM_PM1D<UTL::TMU_MEASURE_MODE> (propertyId , usageFlags , maxChannels,  VIS72::TMU_LB::MEASURE_MODE_DFLT)
{
    AddConstraint(UTL::TMU_MEASURE_VOLTAGE);
    AddConstraint(UTL::TMU_MEASURE_CURRENT);
    
    m_Criteria_MeasureMode.AddInt(CRITERIA_ID_MEASURE_MODE, UTL_CRITERION_SCALAR, this);
}

void VIS72_TMU_PR_MEASURE_MODE::Write (const utl_IPinML& pins, const EnumM1D<UTL::TMU_MEASURE_MODE>& value)
{
    UTL_SERIALIZER serializer (pins, m_Criteria_MeasureMode);
    serializer.SetInt(CRITERIA_ID_MEASURE_MODE, value);
    UTL_SERIALIZER_PHX_ITER iter(serializer);

    for (iter.Begin(); !iter.End(); ++iter)
    {
        LTXC::Core::Register& HWregister = iter.GetRegister();
        int mmode = iter.GetNewIntValue(CRITERIA_ID_MEASURE_MODE);
        
        switch(mmode)
        {
            case TMU_MEASURE_VOLTAGE:
                HWregister.write(
                        AD5560_DPS_REG1, 
                        AD5560_DPS_REG1_CMP_V | AD5560_DPS_REG1_CMP_WE);
                break;
            case TMU_MEASURE_CURRENT:
                HWregister.write(
                        AD5560_DPS_REG1, 
                        AD5560_DPS_REG1_CMP_I | AD5560_DPS_REG1_CMP_WE);
                break;
            default:
                std::stringstream s;
                s << VIS72_TMU_SUPPORT::GetHardwareTypeName(pins) << ": Unexpected Measure Mode";
                UTL_ReportError(
                    UTL_ERR_INTERNAL,
                    s.str().c_str(),
                    *ThePropertyManager->GetCurrentPins(),
                    NO_SITES,
                    EnumS<TMU_MEASURE_MODE>(mmode),
                    __FILE__,
                    __LINE__);
                break;
        }        
    }
}
