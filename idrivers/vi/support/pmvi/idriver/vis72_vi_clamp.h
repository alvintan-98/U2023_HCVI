/*************************************************************************\
* (c) Copyright 2012-2014, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
*                                                                         *
* Vis72 VI Physical driver header file (Clamp properties)                 *
* 2013-11-28 ADo                                                          *
\*************************************************************************/
#pragma once
#include "UnisonDriver.h"


//lint -esym(1712, VIS72_VI_ICLAMP_MIN)
//lint -esym(1712, VIS72_VI_ICLAMP_MAX)
//lint -esym(1712, VIS72_VI_VCLAMP_MIN)
//lint -esym(1712, VIS72_VI_VCLAMP_MAX)

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
// Clamp Individual properties

//forward delclaration
class VIS72_VI_PR_NUM_SLAVES;

class VIS72_VI_ICLAMP_MIN: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    VIS72_VI_ICLAMP_MIN (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels); 
    virtual void GetConstraints(const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const;
    virtual void GetConstraints(const utl_PinSRec& pin, double& min, double& max) const;
    void setProperties(VIS72_VI_PR_NUM_SLAVES* prNumSlaves);
private:
    VIS72_VI_PR_NUM_SLAVES* PrNumSlaves;
};

class VIS72_VI_ICLAMP_MAX: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    VIS72_VI_ICLAMP_MAX (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels);
    virtual void GetConstraints(const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const;
    virtual void GetConstraints(const utl_PinSRec& pin, double& min, double& max) const;
    void setProperties(VIS72_VI_PR_NUM_SLAVES* prNumSlaves);
private:
    VIS72_VI_PR_NUM_SLAVES* PrNumSlaves;
};

class VIS72_VI_VCLAMP_MIN: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    VIS72_VI_VCLAMP_MIN (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels); 
    virtual void GetConstraints (double& min, double& max) const;
};

class VIS72_VI_VCLAMP_MAX: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    VIS72_VI_VCLAMP_MAX (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels); 
    virtual void GetConstraints (double& min, double& max) const;
};

