/*************************************************************************\
* (c) Copyright 2012-2018, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
*                                                                         *
* Vis72 VI Physical driver header file (Config properties)                *
* 2013-11-28 ADo                                                          *
\*************************************************************************/
#pragma once
#include "UnisonDriver.h"
#include "dev/UTLDriverSupport.h"
#include "vis72_vi_support.h"

//lint -esym(1712, VIS72_VI_CONFIG_SETUP)
//lint -esym(1712, VIS72_VI_CONFIG_V)
//lint -esym(1712, VIS72_VI_CONFIG_I)
//lint -esym(1712, VIS72_VI_CONFIG_MODE)
//lint -esym(1712, VIS72_VI_PR_FORCE_MODE)
//lint -esym(1712, VIS72_VI_PR_NUM_SLAVES)

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
// Configuration Structured properties

//forward declaration
class VIS72_VI_ADMIN;
class VIS72_VI_PR_FORCE_MODE;
class VIS72_VI_FORCE_TYPE;
class VIS72_VI_CONFIG_V;
class VIS72_VI_CONFIG_I;
class VIS72_VI_ICLAMP_MIN;
class VIS72_VI_ICLAMP_MAX;
class VIS72_VI_MEASURE_IRANGE;
class VIS72_VI_IFORCE_RANGE;
class VIS72_VI_IFORCE;
class VIS72_VI_VFORCE;
class VIS72_VI_VFORCE_RANGE;
class VIS72_VI_ACCURACY;
class VIS72_VI_MEASURE_VRANGE;
class VIS72_VI_MEASURE_VRANGE_ADC;
class VIS72_VI_MEASURE_VRANGE_PVM;

class VIS72_VI_CONFIG_SETUP : public UTL_PROPERTY_STRUCT_PINML
{
public:
    VIS72_VI_CONFIG_SETUP( VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels, VIS72_VI_ADMIN* pAdmin);
    virtual bool    Validate( const utl_IPinML& pins,    const  UTL_GENERIC_STRUCT& value ) const;
    virtual void    Write   ( const utl_IPinML& pins,    const  UTL_GENERIC_STRUCT& value);

    void setPropertiesAndCriteria(UTL_PROPERTY_ENUM_PM1D<UTL::TMU_MEASURE_MODE>* prVis72TmuMeasureMode);
    void setProperties(UTL_PROPERTY* prConnectPath,
                       UTL_PROPERTY* prGateState,
                       VIS72_VI_PR_FORCE_MODE* prForceMode,
                       VIS72_VI_FORCE_TYPE* prForceType,
                       UTL_PROPERTY* prNumSlaves,
                       VIS72_VI_CONFIG_V* prConfigV,
                       VIS72_VI_CONFIG_I* prConfigI,
                       UTL_PROPERTY* prCompensationVCLoad,
                       UTL_PROPERTY* prCompensationVType,
                       VIS72_VI_ICLAMP_MIN* prIClampMin,
                       VIS72_VI_ICLAMP_MAX* prIClampMax,
                       VIS72_VI_MEASURE_IRANGE* prMeasureIRange,
                       VIS72_VI_IFORCE_RANGE* prIForceRange,
                       VIS72_VI_IFORCE* prIForce,
                       VIS72_VI_VFORCE* prVForce,
                       VIS72_VI_VFORCE_RANGE* prVForceRange,
                       VIS72_VI_ACCURACY* prVIAccuracy,
                       VIS72_VI_MEASURE_VRANGE* prMeasureVRange,
                       VIS72_VI_MEASURE_VRANGE_ADC* prMeasureVRangeADC,
                       VIS72_VI_MEASURE_VRANGE_PVM* prMeasureVRangePVM);
    
private:
    UTL_SERIALIZE_CRITERIA m_Criteria;          //Criteria object
    UTL_SERIALIZE_CRITERIA m_CriteriaIndep;     //Criteria object
    VIS72_VI_ADMIN*        m_pAdmin;            //pointer to admin
    VIS72_VI_ADMIN*        GetAdmin();
    void initCriteria();

    enum CRITERIA_ID_CONFIG_SETUP
    {
        CRITERIA_ID_CONFIG_SETUP_NUM_SLAVES,    // Number of slaves connected
        CRITERIA_ID_CONFIG_SETUP_NUM_SLAVES_CACHE,    // old Number of slaves connected
        CRITERIA_ID_CONFIG_SETUP_CONNECT_PATH,  // VI_TO_DUT or VI_DISCONNECTED
        CRITERIA_ID_CONFIG_SETUP_GATE_STATE,    // Gate state
        CRITERIA_ID_CONFIG_SETUP_FORCE_MODE,    // The used force mode
        CRITERIA_ID_CONFIG_SETUP_FORCE_MODE_CACHE,    // The old used force mode
        CRITERIA_ID_CONFIG_SETUP_COMP_CLOAD,    // Cload value
        CRITERIA_ID_CONFIG_SETUP_COMP_TYPE,     // Bandwidth type
        CRITERIA_ID_CONFIG_SETUP_CONFIG_V,      // new max voltage for channel
        CRITERIA_ID_CONFIG_SETUP_CONFIG_I,      // new max current for channel
        CRITERIA_ID_CONFIG_SETUP_TMU_MMODE,     // restore the TMU comparator after a IRange change
    };
    void WriteConfig ( const utl_IPinML& pins, const UTL_VI_CONFIG_SETUP_STRUCT& st);

    UTL_PROPERTY* PrConnectPath;
    UTL_PROPERTY* PrGateState;
    VIS72_VI_PR_FORCE_MODE* PrForceMode;
    VIS72_VI_FORCE_TYPE* PrForceType;
    UTL_PROPERTY* PrNumSlaves;
    VIS72_VI_CONFIG_V* PrConfigV;
    VIS72_VI_CONFIG_I* PrConfigI;
    UTL_PROPERTY* PrCompensationVCLoad;
    UTL_PROPERTY* PrCompensationVType;
    UTL_PROPERTY_ENUM_PM1D<UTL::TMU_MEASURE_MODE>* PrVis72TmuMeasureMode;
    VIS72_VI_ICLAMP_MIN* PrIClampMin;
    VIS72_VI_ICLAMP_MAX* PrIClampMax;
    VIS72_VI_MEASURE_IRANGE* PrMeasureIRange;
    VIS72_VI_IFORCE_RANGE* PrIForceRange;
    VIS72_VI_IFORCE* PrIForce;
    VIS72_VI_VFORCE* PrVForce;
    VIS72_VI_VFORCE_RANGE* PrVForceRange;
    VIS72_VI_ACCURACY* PrVIAccuracy;
    VIS72_VI_MEASURE_VRANGE* PrMeasureVRange;
    VIS72_VI_MEASURE_VRANGE_ADC* PrMeasureVRangeADC;
    VIS72_VI_MEASURE_VRANGE_PVM* PrMeasureVRangePVM;

public:    
    void WriteIndependent ( const utl_IPinML& pins);
};

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
// Configuration Individual properties

class VIS72_VI_CONFIG_V: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    VIS72_VI_CONFIG_V (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels);
    virtual void GetConstraints (double& min, double& max) const;
};

class VIS72_VI_CONFIG_I: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    VIS72_VI_CONFIG_I (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels);
    virtual void GetConstraints (double& min, double& max) const;
};

class VIS72_VI_CONFIG_MODE : public UTL_PROPERTY_ENUM_PM1D<VI_CONFIG_MODE>
{
public:
    VIS72_VI_CONFIG_MODE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels);
};

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
// Configuration Internal properties

class VIS72_VI_PR_FORCE_MODE: public UTL_PROPERTY_ENUM_PM1D<VIS72_VI::VIS72_VI_FORCE_MODE>
{
public:
    VIS72_VI_PR_FORCE_MODE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels);
};


class VIS72_VI_PR_NUM_SLAVES: public UTL_PROPERTY_INT_PM1D
{
public:
    VIS72_VI_PR_NUM_SLAVES (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels);
};


