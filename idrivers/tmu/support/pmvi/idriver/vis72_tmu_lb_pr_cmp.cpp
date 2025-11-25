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

//#include "vis72_tmu_lb_ext.h"
//#include "vis72_tmu_lb.h"
#include "vis72_tmu_lb_pr_cmp.h"
#include "vis72_tmu_lb_hwreader.h"
#include "vis72_tmu_lb_pr_measure.h"
#include "vis72_tmu_lb_pr_misc.h"
#include "PHX_VIS72.h"

namespace VIS72_TMU_LB
{
    extern UTL_PROPERTY_MANAGER* ThePropertyManager;
}

using namespace VIS72_TMU_LB;
using namespace LTXC::PHX_VIS72::SEG1::HAWK;

//---------------------------------------------------------------------------------------------
// VIS72_TMU_PR_CMP_VSTATE
//---------------------------------------------------------------------------------------------
void VIS72_TMU_PR_CMP_VSTATE::Read(const utl_IPinML& pins, TMUCMPStateM1D& invalue)
{
    HardwareReader::ReadCmpStatus(pins,invalue);
}



//---------------------------------------------------------------------------------------------
// VIS72_TMU_PR_CMP_ISTATE
//---------------------------------------------------------------------------------------------
void VIS72_TMU_PR_CMP_ISTATE::Read(const utl_IPinML& pins, TMUCMPStateM1D& invalue)
{
    HardwareReader::ReadCmpStatus(pins,invalue);
}

//---------------------------------------------------------------------------------------------
// VIS72_TMU_PR_TEST_CMP_SETUP
//---------------------------------------------------------------------------------------------
VIS72_TMU_PR_TEST_CMP_SETUP::VIS72_TMU_PR_TEST_CMP_SETUP (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
        : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags), PrVis72TmuMeasureMode(nullptr), PrVis72TmuTestState(nullptr)
{
}

void VIS72_TMU_PR_TEST_CMP_SETUP::setProperties(VIS72_TMU_PR_MEASURE_MODE* prVis72TmuMeasureMode, VIS72_TMU_PR_TEST_STATE* prVis72TmuTestState)
{
    PrVis72TmuMeasureMode = prVis72TmuMeasureMode;
    PrVis72TmuTestState = prVis72TmuTestState;
}

void VIS72_TMU_PR_TEST_CMP_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    const UTL_TMU_TEST_CMP_STRUCT& st = static_cast<const UTL_TMU_TEST_CMP_STRUCT&>(value);

    TMUMeasureModeM1D meas_mode(pins.GetNumPins());
    TMResultM1D passFail(pins.GetNumPins());
    
    switch (st.Type)
    {
        case UTL::TMU_CMP_VOLTAGE:  meas_mode = UTL::TMU_MEASURE_VOLTAGE;   break;
        case UTL::TMU_CMP_CURRENT:  meas_mode = UTL::TMU_MEASURE_CURRENT;   break;
        default:
            // unreachable: no access from tmu.cpp
            std::stringstream s;
            s << VIS72_TMU_SUPPORT::GetHardwareTypeName(pins) << ": Unsupported Compare Type";
            UTL_ReportError(
                    UTL_ERR_INVALID_PARAMETER, 
                    s.str().c_str(),
                    *ThePropertyManager->GetCurrentPins(),
                    NO_SITES, 
                    st.Type,
                    __FILE__, 
                    __LINE__);
            return;
    }

    PrVis72TmuMeasureMode->Write (pins, meas_mode);             // set the measure mode
    HardwareReader::ReadCmpStatus(pins, st.State,   passFail);  // read and compare the state
    PrVis72TmuTestState->SetCache(pins, passFail);              // store the result
}
