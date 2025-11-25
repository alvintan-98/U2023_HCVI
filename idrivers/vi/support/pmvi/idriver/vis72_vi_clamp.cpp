/*************************************************************************\
* (c) Copyright 2012-2014, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
*                                                                         *
* Vis72 VI Physical driver (Clamp properties)                             *
* 2013-11-28 ADo                                                          *
\*************************************************************************/

#include "vis72_vi_clamp.h"
#include "vis72_vi_config.h"
//lint --e{1037}

using namespace VIS72_VI;
///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
// Clamp Individual properties

VIS72_VI_ICLAMP_MIN::VIS72_VI_ICLAMP_MIN (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) 
    : UTL_PROPERTY_FLOAT_PM1D ((int)propertyId , usageFlags , maxChannels, VIS72::VI::MIN_I_FV2 ),
        PrNumSlaves(nullptr)
{
}

void VIS72_VI_ICLAMP_MIN::setProperties(VIS72_VI_PR_NUM_SLAVES* prNumSlaves)
{
    PrNumSlaves = prNumSlaves;
}

void VIS72_VI_ICLAMP_MIN::GetConstraints(const utl_IPinML& pins, FloatM1D& _min, FloatM1D& _max) const
{
    utl_IPinMLIter pinItr;
    utl_IRWFloatM1DIter minItr(_min, pinItr);
    utl_IRWFloatM1DIter maxItr(_max, pinItr);
    for (pinItr = pins.Begin() ; !pinItr.End() ; ++pinItr)
    {
        GetConstraints(*pinItr, *minItr, *maxItr);
    }
}

void VIS72_VI_ICLAMP_MIN::GetConstraints(const utl_PinSRec& pin, double& _min, double& _max) const
{
    // need to adjust max/min to support ganged mode
    unsigned int const gangMultiplier((unsigned int)(PrNumSlaves->GetCache(pin.GetInstance()))+1);
    _min = VIS72::VI::MIN_I_FV * gangMultiplier;
    _max = 0.0;//VIS72::VI::MIN_ICLAMP_SNK * gangMultiplier;
}

VIS72_VI_ICLAMP_MAX::VIS72_VI_ICLAMP_MAX (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) 
        : UTL_PROPERTY_FLOAT_PM1D ((int)propertyId , usageFlags , maxChannels,  VIS72::VI::MAX_I_FV2),
            PrNumSlaves(nullptr)
{
}

void VIS72_VI_ICLAMP_MAX::setProperties(VIS72_VI_PR_NUM_SLAVES* prNumSlaves)
{
    PrNumSlaves = prNumSlaves;
}

void VIS72_VI_ICLAMP_MAX::GetConstraints(const utl_IPinML& pins, FloatM1D& _min, FloatM1D& _max) const
{
    utl_IPinMLIter pinItr;
    utl_IRWFloatM1DIter minItr(_min, pinItr);
    utl_IRWFloatM1DIter maxItr(_max, pinItr);
    for (pinItr = pins.Begin() ; !pinItr.End() ; ++pinItr)
    {
        GetConstraints(*pinItr, *minItr, *maxItr);
    }
}

void VIS72_VI_ICLAMP_MAX::GetConstraints(const utl_PinSRec& pin, double& _min, double& _max) const
{
    // need to adjust max/min to support ganged mode
    unsigned int const gangMultiplier((unsigned int)(PrNumSlaves->GetCache(pin.GetInstance()))+1);
    _min = 0.0;//VIS72::VI::MIN_ICLAMP_SCR * gangMultiplier;
    _max = VIS72::VI::MAX_I_FV * gangMultiplier;
}


VIS72_VI_VCLAMP_MIN::VIS72_VI_VCLAMP_MIN (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) 
    : UTL_PROPERTY_FLOAT_PM1D ((int)propertyId , usageFlags , maxChannels, VIS72::VI::MIN_V_FI )
{
}

void VIS72_VI_VCLAMP_MIN::GetConstraints (double& _min, double& _max) const
{
    _min = VIS72::VI::MIN_V_FI;
    _max = VIS72::VI::MAX_V_FI;
}

VIS72_VI_VCLAMP_MAX::VIS72_VI_VCLAMP_MAX (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) 
        : UTL_PROPERTY_FLOAT_PM1D ((int)propertyId , usageFlags , maxChannels, VIS72::VI::MAX_V_FI)
{
}
  
void VIS72_VI_VCLAMP_MAX::GetConstraints (double& _min, double& _max) const
{
    _min = VIS72::VI::MIN_V_FI;
    _max = VIS72::VI::MAX_V_FI;
}
