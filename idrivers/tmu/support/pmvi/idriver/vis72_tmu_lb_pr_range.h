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

#include "support_lib/include/vis72/vis72.h"

/**
 * This property is a proxy. The actual data comes from the VI driver. That's why this property doesn't use
 * caching (we don't know when the VI driver updates). @see VIS72_TMU_PR_RANGE_VMAX_INTERNAL.
 */
class VIS72_TMU_PR_RANGE_VMAX: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    VIS72_TMU_PR_RANGE_VMAX (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
        : UTL_PROPERTY_FLOAT_PM1D (propertyId, usageFlags, maxChannels, VIS72::TMU_LB::RANGE_VMAX_DFLT)
    {}

    virtual void GetConstraints(double& mini, double& maxi) const;
    virtual void Read(const utl_IPinML& pins, FloatM1D& invalue);
};

/**
 * This property is a proxy. The actual data comes from the VI driver. That's why this property doesn't use
 * caching (we don't know when the VI driver updates). @see VIS72_TMU_PR_RANGE_VMIN_INTERNAL.
 */
class VIS72_TMU_PR_RANGE_VMIN: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    VIS72_TMU_PR_RANGE_VMIN (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
        : UTL_PROPERTY_FLOAT_PM1D (propertyId, usageFlags, maxChannels, -VIS72::TMU_LB::RANGE_VMIN_DFLT )
    {}
    
    virtual void GetConstraints(double& mini, double& maxi) const;
    virtual void Read(const utl_IPinML& pins, FloatM1D& invalue);
};

/**
 * This property is a proxy. The actual data comes from the VI driver. That's why this property doesn't use
 * caching (we don't know when the VI driver updates). @see VIS72_TMU_PR_RANGE_IMAX_INTRNL.
 */
class VIS72_TMU_PR_RANGE_IMAX: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    VIS72_TMU_PR_RANGE_IMAX (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels);
    virtual void GetConstraints(const utl_IPinML& pins, FloatM1D& mini, FloatM1D& maxi) const;
    virtual void Read(const utl_IPinML& pins, FloatM1D& invalue);
    void setProperties(UTL_PROPERTY_FLOAT_PM1D* prVis72ViVForceRange);
private:
    UTL_PROPERTY_FLOAT_PM1D* PrVis72ViVForceRange;    
};

/**
 * This property is a proxy. The actual data comes from the VI driver. That's why this property doesn't use
 * caching (we don't know when the VI driver updates). @see VIS72_TMU_PR_RANGE_IMIN_INTRNL.
 */
class VIS72_TMU_PR_RANGE_IMIN: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    VIS72_TMU_PR_RANGE_IMIN (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels);
    virtual void GetConstraints(const utl_IPinML& pins, FloatM1D& mini, FloatM1D& maxi) const;
    virtual void Read(const utl_IPinML& pins, FloatM1D& invalue);
    void setProperties(UTL_PROPERTY_FLOAT_PM1D* prVis72ViVForceRange);
private:
    UTL_PROPERTY_FLOAT_PM1D* PrVis72ViVForceRange;    
};
