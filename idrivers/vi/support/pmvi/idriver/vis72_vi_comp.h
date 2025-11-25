/*************************************************************************\
* (c) Copyright 2012-2014, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
*                                                                         *
* Vis72 VI Physical driver header file (Compensation properties)          *
* 2013-11-28 ADo                                                          *
\*************************************************************************/
#pragma once
#include "UnisonDriver.h"

#include "dev/UTLDriverSupport.h"

//lint -esym(1712, VIS72_VI_BANDWIDTHV_SETUP)
//lint -esym(1712, VIS72_VI_DEFAULT_BANDWIDTH)
//lint -esym(1712, VIS72_VI_COMPENSATIONV_CLOAD)
//lint -esym(1712, VIS72_VI_COMPENSATIONV_TYPE)

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
// Compensation Structured properties

class VIS72_VI_ADMIN;
class VIS72_VI_BANDWIDTHV_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:
    VIS72_VI_BANDWIDTHV_SETUP (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels, VIS72_VI_ADMIN* pAdmin);
    virtual bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    virtual void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
    void setPropertiesAndCriteria(UTL_PROPERTY* prForceMode,
                                  UTL_PROPERTY* prNumSlaves,
                                  UTL_PROPERTY* prCompensationVType,
                                  UTL_PROPERTY* prCompensationVCLoad);
private:
    UTL_SERIALIZE_CRITERIA m_Criteria;     //Criteria object
    VIS72_VI_ADMIN*        m_pAdmin;       //pointer to admin
    VIS72_VI_ADMIN*        GetAdmin();
    void initCriteria();
    
    enum CRITERIA_ID_COMPENSATION
    {
        CRITERIA_ID_COMPENSATION_CLOAD,     // Cload value
        CRITERIA_ID_COMPENSATION_TYPE,      // Bandwidth type
        CRITERIA_ID_COMPENSATION_FORCE_MODE,// Id of the output amplifier
        CRITERIA_ID_COMPENSATION_NUM_SLAVES // Number of slaves
    };

    UTL_PROPERTY* PrForceMode;
    UTL_PROPERTY* PrNumSlaves;
    UTL_PROPERTY* PrCompensationVType;
    UTL_PROPERTY* PrCompensationVCLoad;
};

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
// Compensation Individual properties

class VIS72_VI_DEFAULT_BANDWIDTH : public UTL_PROPERTY_INT_PINML
{
public:
    VIS72_VI_DEFAULT_BANDWIDTH (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels, VIS72_VI_ADMIN* pAdmin);
    virtual void Write (const utl_IPinML& pins, const int& value);
    VIS72_VI_ADMIN*        m_pAdmin;            //pointer to admin
    VIS72_VI_ADMIN*        GetAdmin();
    void setPropertiesAndCriteria(UTL_PROPERTY* prForceMode,
                                  UTL_PROPERTY* prNumSlaves,
                                  UTL_PROPERTY* prCompensationVType,
                                  UTL_PROPERTY* prCompensationVCLoad);
private:
    UTL_SERIALIZE_CRITERIA m_Criteria;     //Criteria object
    void initCriteria();
    
    enum CRITERIA_ID_COMPENSATION
    {
        CRITERIA_ID_COMPENSATION_CLOAD,     // Cload value
        CRITERIA_ID_COMPENSATION_TYPE,      // Bandwidth type
        CRITERIA_ID_COMPENSATION_FORCE_MODE,// Id of the output amplifier
        CRITERIA_ID_COMPENSATION_NUM_SLAVES // Number of slaves
    };

    UTL_PROPERTY* PrForceMode;
    UTL_PROPERTY* PrNumSlaves;
    UTL_PROPERTY* PrCompensationVType;
    UTL_PROPERTY* PrCompensationVCLoad;
};

class VIS72_VI_COMPENSATIONV_CLOAD: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    VIS72_VI_COMPENSATIONV_CLOAD (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels);
    virtual void GetConstraints (double& min, double& max) const;
};

class VIS72_VI_COMPENSATIONV_TYPE: public  UTL_PROPERTY_ENUM_PM1D<UTL::VI_COMPENSATION_TYPE>
{
public:
    VIS72_VI_COMPENSATIONV_TYPE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels);
};

