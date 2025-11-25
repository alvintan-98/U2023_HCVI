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

#include "vis72_tmu_lb_pr_range.h"
#include "vis72_tmu_lb_pr_misc.h"

using namespace VIS72::VI;

//-------------------------------------------------------------------------------------------------------
// VIS72_TMU_PR_RANGE_VMAX
//-------------------------------------------------------------------------------------------------------
void VIS72_TMU_PR_RANGE_VMAX::GetConstraints(double& mini, double& maxi) const
{
    mini = 0;
    maxi = MAX_V_FV;
}

/**
 * Call is delegated to VI driver
 * @param pins
 * @param invalue
 */
void VIS72_TMU_PR_RANGE_VMAX::Read(const utl_IPinML& pins, FloatM1D& invalue)
{
//    std::cout << "invalue.GetSize(0):" << invalue.GetSize(0) << " pins.GetNumPins():" << pins.GetNumPins() << std::endl;
    // Check of size of return M1D is not necessary because generic driver creates the right M1D
/*
    if(pins.GetNumPins() > invalue.GetSize(0))
    {
        UTL_ReportError(
                UTL_ERR_GENERIC_CRITICAL,
                "Results array is not large enough to hold all the results from the pin selection.",
                *ThePropertyManager->GetCurrentPins(),
                NO_SITES,
                IntS(invalue.GetSize(0)),
                __FILE__,
                __LINE__);
        return;
    }
*/
    
    utl_IPinMLIter piter;
    utl_IRWFloatM1DIter viter (invalue, piter);
    for (piter = pins.Begin(); !piter.End(); piter++)
    {
        *viter = MAX_V_FV2;
    }
}

//-------------------------------------------------------------------------------------------------------
// VIS72_TMU_PR_RANGE_VMIN
//-------------------------------------------------------------------------------------------------------
void VIS72_TMU_PR_RANGE_VMIN::GetConstraints(double& mini, double& maxi) const
{
    mini = MIN_V_FV;
    maxi = 0;
}

/**
 * Call is delegated to VI driver
 * @param pins
 * @param invalue
 */
void VIS72_TMU_PR_RANGE_VMIN::Read(const utl_IPinML& pins, FloatM1D& invalue)
{
    // Check of size of return M1D is not necessary because generic driver creates the right M1D
/*
    if(pins.GetNumPins() > invalue.GetSize(0))
    {
        UTL_ReportError(
                UTL_ERR_GENERIC_CRITICAL,
                "Results array is not large enough to hold all the results from the pin selection.",
                *ThePropertyManager->GetCurrentPins(),
                NO_SITES,
                IntS(invalue.GetSize(0)),
                __FILE__,
                __LINE__);
        return;
    }
*/
    
    utl_IPinMLIter piter;
    utl_IRWFloatM1DIter viter (invalue, piter);
    for (piter = pins.Begin(); !piter.End(); piter++)
    {
        *viter = MIN_V_FV;
    }
}

//-------------------------------------------------------------------------------------------------------
// VIS72_TMU_PR_RANGE_IMAX
//-------------------------------------------------------------------------------------------------------
VIS72_TMU_PR_RANGE_IMAX::VIS72_TMU_PR_RANGE_IMAX (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
    : UTL_PROPERTY_FLOAT_PM1D (propertyId, usageFlags, maxChannels, VIS72::TMU_LB::RANGE_IMAX_DFLT ), PrVis72ViVForceRange(nullptr)
{
}

void VIS72_TMU_PR_RANGE_IMAX::setProperties(UTL_PROPERTY_FLOAT_PM1D* prVis72ViVForceRange)
{
    PrVis72ViVForceRange = prVis72ViVForceRange;
}

void VIS72_TMU_PR_RANGE_IMAX::GetConstraints(const utl_IPinML& pins, FloatM1D& mini, FloatM1D& maxi) const
{
    mini = 0;
    maxi = MAX_I_FV;
}

/**
 * Call is delegated to VI driver
 * @param pins
 * @param invalue
 */
void VIS72_TMU_PR_RANGE_IMAX::Read(const utl_IPinML& pins, FloatM1D& invalue)
{
    // Check of size of return M1D is not necessary because generic driver creates the right M1D
/*
    if(pins.GetNumPins() > invalue.GetSize(0))
    {
        UTL_ReportError(
                UTL_ERR_GENERIC_CRITICAL,
                "Results array is not large enough to hold all the results from the pin selection.",
                *ThePropertyManager->GetCurrentPins(),
                NO_SITES,
                IntS(invalue.GetSize(0)),
                __FILE__,
                __LINE__);
        return;
    }
*/

    utl_IPinMLIter piter;
    utl_IRWFloatM1DIter invalueIter(invalue, piter);
    for (piter = pins.Begin(); !piter.End(); piter++)
    {
        double v = PrVis72ViVForceRange->GetCache(piter->GetInstance());
        if (MAX_V_FV2 == v)
        {
            *invalueIter = MAX_I_FV2;
        }
        else if (MAX_V_FV1 == v)
        {
            *invalueIter = MAX_I_FV1;
        }
        else if (MAX_V_FV0 == v)
        {
            *invalueIter = MAX_I_FV0;
        }
        else
        {
            std::stringstream s;
            s << VIS72_TMU_SUPPORT::GetHardwareTypeName(pins) << ": Unexpected value from VI_PR_VFORCE_RANGE";
            UTL_ReportError(UTL_ERR_INVALID_SETUP, s.str().c_str());
        }
    }
}

//-------------------------------------------------------------------------------------------------------
// VIS72_TMU_PR_RANGE_IMIN
//-------------------------------------------------------------------------------------------------------
VIS72_TMU_PR_RANGE_IMIN::VIS72_TMU_PR_RANGE_IMIN (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
    : UTL_PROPERTY_FLOAT_PM1D (propertyId, usageFlags, maxChannels, - VIS72::TMU_LB::RANGE_IMIN_DFLT ), PrVis72ViVForceRange(nullptr)
{
}

void VIS72_TMU_PR_RANGE_IMIN::setProperties(UTL_PROPERTY_FLOAT_PM1D* prVis72ViVForceRange)
{
    PrVis72ViVForceRange = prVis72ViVForceRange;
}

void VIS72_TMU_PR_RANGE_IMIN::GetConstraints(const utl_IPinML& pins, FloatM1D& mini, FloatM1D& maxi) const
{
    mini = MIN_I_FV;
    maxi = 0;

}

/**
 * Call is delegated to VI driver.
 * @param pins
 * @param invalue
 */
void VIS72_TMU_PR_RANGE_IMIN::Read(const utl_IPinML& pins, FloatM1D& invalue)
{
    // Check of size of return M1D is not necessary because generic driver creates the right M1D
/*
    if(pins.GetNumPins() > invalue.GetSize(0))
    {
        UTL_ReportError(
                UTL_ERR_GENERIC_CRITICAL,
                "Results array is not large enough to hold all the results from the pin selection.",
                *ThePropertyManager->GetCurrentPins(),
                NO_SITES,
                IntS(invalue.GetSize(0)),
                __FILE__,
                __LINE__);
        return;
    }
*/

    utl_IPinMLIter piter;
    utl_IRWFloatM1DIter invalueIter(invalue, piter);
    for (piter = pins.Begin(); !piter.End(); piter++)
    {
        double v = PrVis72ViVForceRange->GetCache(piter->GetInstance());
        if (MAX_V_FV2 == v)
        {
            *invalueIter = MIN_I_FV2;
        }
        else if (MAX_V_FV1 == v)
        {
            *invalueIter = MIN_I_FV;
        }
        else if (MAX_V_FV0 == v)
        {
            *invalueIter = MIN_I_FV;
        }
        else
        {
            std::stringstream s;
            s << VIS72_TMU_SUPPORT::GetHardwareTypeName(pins) << ": Unexpected value from VI_PR_VFORCE_RANGE";
            UTL_ReportError(UTL_ERR_INVALID_SETUP, s.str().c_str());
        }
    }
}
