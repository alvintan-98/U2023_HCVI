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

enum LEVEL_STATE
{
    SL_VOH = 1,
    SL_VOL = 2,
    SL_IOH = 4,
    SL_IOL = 8,
    SL_VOH_CLEAR = ~SL_VOH,
    SL_VOL_CLEAR = ~SL_VOL,
    SL_IOH_CLEAR = ~SL_IOH,
    SL_IOL_CLEAR = ~SL_IOL
};

/**
 * This class is used to track chanegs in the VIS72_TMU_PR_VOH, VIS72_TMU_PR_VOL, VIS72_TMU_PR_IOH and
 * VIS72_TMU_PR_IOL properties. These properties are modified by changing their cache. Only when the driver is about to
 * use one of these properties, VIS72_TMU_PR_LEVEL_STATE is checked to see if there are pedning changes thta must be written
 * to the hardware.
 */
class VIS72_TMU_PR_LEVEL_STATE: public UTL_PROPERTY_INT_PM1D
{
public:
    VIS72_TMU_PR_LEVEL_STATE ( int propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
        : UTL_PROPERTY_INT_PM1D (propertyId, usageFlags, maxChannels, VIS72::TMU_LB::LEVEL_STATE_DFLT )
    {}
};


class VIS72_TMU_PR_VOH: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    VIS72_TMU_PR_VOH (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
        : UTL_PROPERTY_FLOAT_PM1D (propertyId, usageFlags, maxChannels, VIS72::TMU_LB::VOH_DFLT )
    {}


    virtual void GetConstraints (double& min, double& max) const
    {
        min = VIS72::TMU_LB::VOH_MIN;
        max = VIS72::TMU_LB::VOH_MAX;
    }
};

class VIS72_TMU_PR_VOH_HYST: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    VIS72_TMU_PR_VOH_HYST (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
        : UTL_PROPERTY_FLOAT_PM1D (propertyId, usageFlags, maxChannels, VIS72::TMU_LB::VOH_HYST_DFLT )
    {}

    virtual void GetConstraints (double& min, double& max) const
    {
        min = VIS72::TMU_LB::VOH_HYST_MIN;
        max = VIS72::TMU_LB::VOH_HYST_MAX;
    }
};

class VIS72_TMU_PR_VOL: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    VIS72_TMU_PR_VOL (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
        : UTL_PROPERTY_FLOAT_PM1D (propertyId, usageFlags, maxChannels, VIS72::TMU_LB::VOL_DFLT )
    {}


    virtual void GetConstraints (double& min, double& max) const
    {
        min = VIS72::TMU_LB::VOL_MIN;
        max = VIS72::TMU_LB::VOL_MAX;
    }
};

class VIS72_TMU_PR_VOL_HYST: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    VIS72_TMU_PR_VOL_HYST (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
        : UTL_PROPERTY_FLOAT_PM1D (propertyId, usageFlags, maxChannels, VIS72::TMU_LB::VOL_HYST_DFLT )
    {}

    virtual void GetConstraints (double& min, double& max) const
    {
        min = VIS72::TMU_LB::VOL_HYST_MIN;
        max = VIS72::TMU_LB::VOL_HYST_MAX;
    }
};

class VIS72_TMU_PR_IOH: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    VIS72_TMU_PR_IOH (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
        : UTL_PROPERTY_FLOAT_PM1D (propertyId, usageFlags, maxChannels, VIS72::TMU_LB::IOH_DFLT )
    {}


    virtual void GetConstraints (double& min, double& max) const
    {
        min = VIS72::TMU_LB::IOH_MIN;
        max = VIS72::TMU_LB::IOH_MAX;
    }
};

class VIS72_TMU_PR_IOH_HYST: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    VIS72_TMU_PR_IOH_HYST (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
        : UTL_PROPERTY_FLOAT_PM1D (propertyId, usageFlags, maxChannels, VIS72::TMU_LB::IOH_HYST_DFLT )
    {}

    virtual void GetConstraints (double& min, double& max) const
    {
        min = VIS72::TMU_LB::IOH_HYST_MIN;
        max = VIS72::TMU_LB::IOH_HYST_MAX;
    }
};

class VIS72_TMU_PR_IOL: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    VIS72_TMU_PR_IOL (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
        : UTL_PROPERTY_FLOAT_PM1D (propertyId, usageFlags, maxChannels, VIS72::TMU_LB::IOL_DFLT )
    {}


    virtual void GetConstraints (double& min, double& max) const
    {
        min = VIS72::TMU_LB::IOL_MIN;
        max = VIS72::TMU_LB::IOL_MAX;
    }
};

class VIS72_TMU_PR_IOL_HYST: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    VIS72_TMU_PR_IOL_HYST (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
        : UTL_PROPERTY_FLOAT_PM1D (propertyId, usageFlags, maxChannels, VIS72::TMU_LB::IOL_HYST_DFLT )
    {}

    virtual void GetConstraints (double& min, double& max) const
    {
        min = VIS72::TMU_LB::IOL_HYST_MIN;
        max = VIS72::TMU_LB::IOL_HYST_MAX;
    }
};

class VIS72_TMU_PR_VLEVELS_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:
    VIS72_TMU_PR_VLEVELS_SETUP (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags);
    virtual bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    virtual void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
    
    unsigned int LevelToReg(double level);
    void WriteVoh       (const utl_IPinML& pins, const FloatM1D& vohLevel);
    void WriteVol       (const utl_IPinML& pins, const FloatM1D& volLevel);
    void WriteVohVol    (const utl_IPinML& pins, const FloatM1D& vohLevel, const FloatM1D& volLevel);
    void setPropertiesAndCriteria(VIS72_TMU_PR_VOH* prVis72TmuVoh, VIS72_TMU_PR_VOL* prVis72TmuVol);

private:
    void SetupCriteria();

    UTL_SERIALIZE_CRITERIA m_CriteriaVLevels_VOH;
    UTL_SERIALIZE_CRITERIA m_CriteriaVLevels_VOL;
    UTL_SERIALIZE_CRITERIA m_CriteriaVLevels_VOLVOH;
    VIS72_TMU_PR_VOH* PrVis72TmuVoh;
    VIS72_TMU_PR_VOL* PrVis72TmuVol;

    enum CRITERIA_ID_VOH
    {
        CRITERIA_ID_VOH_VOH
    };
    enum CRITERIA_ID_VOL
    {
        CRITERIA_ID_VOL_VOL
    };
    enum CRITERIA_ID_VOLVOH
    {
        CRITERIA_ID_VOLVOH_VOL,
        CRITERIA_ID_VOLVOH_VOH
    };

    static bool CheckHysteresis(const utl_IPinML& pins, const UTL_TMU_VLEVELS_STRUCT& value);
};

class VIS72_TMU_PR_ILEVELS_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:
    VIS72_TMU_PR_ILEVELS_SETUP (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags);
    virtual bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    virtual void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
    
    unsigned int LevelToReg(double level, int rangeindex);
    void WriteIoh(const utl_IPinML& pins, const FloatM1D& iohLevel);
    void WriteIol(const utl_IPinML& pins, const FloatM1D& iolLevel);
    void WriteIohIol(const utl_IPinML& pins, const FloatM1D& iohLevel, const FloatM1D& iolLevel);
    void setPropertiesAndCriteria(VIS72_TMU_PR_IOH* prVis72TmuIoh, VIS72_TMU_PR_IOL* prVis72TmuIol);
    void setProperties(UTL_PROPERTY_FLOAT_PM1D* prVis72ViMeasureIRange);

private:
    void SetupCriteria();
    UTL_SERIALIZE_CRITERIA m_CriteriaVLevels_IOH;
    UTL_SERIALIZE_CRITERIA m_CriteriaVLevels_IOL;
    UTL_SERIALIZE_CRITERIA m_CriteriaVLevels_IOLIOH;
    VIS72_TMU_PR_IOH* PrVis72TmuIoh;
    VIS72_TMU_PR_IOL* PrVis72TmuIol;
    UTL_PROPERTY_FLOAT_PM1D* PrVis72ViMeasureIRange;

    enum CRITERIA_ID_IOH
    {
        CRITERIA_ID_IOH_IOH
    };
    enum CRITERIA_ID_IOL
    {
        CRITERIA_ID_IOL_IOL
    };
    enum CRITERIA_ID_IOLIOH
    {
        CRITERIA_ID_IOLIOH_IOL,
        CRITERIA_ID_IOLIOH_IOH
    };
};
