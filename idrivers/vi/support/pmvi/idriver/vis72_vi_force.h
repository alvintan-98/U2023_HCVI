/*************************************************************************\
* (c) Copyright 2012-2014, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
*                                                                         *
* Vis72 VI Physical driver header file (Force properties)                 *
* 2013-11-28 ADo                                                          *
\*************************************************************************/
#pragma once
#include "UnisonDriver.h"

#include "dev/UTLDriverSupport.h"

//lint -esym(1712, VIS72_VI_FORCEV_SETUP)
//lint -esym(1712, VIS72_VI_FORCEI_SETUP)
//lint -esym(1712, VIS72_VI_VFORCE)
//lint -esym(1712, VIS72_VI_VFORCE_RANGE)
//lint -esym(1712, VIS72_VI_IFORCE)
//lint -esym(1712, VIS72_VI_IFORCE_RANGE)
//lint -esym(1712, VIS72_VI_FORCE_TYPE)

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
// Force LSBs
double const PMVIX_FORCEV_LSB(22.5 / 65635.0);
double const PMVIX_FORCEI_LSB(16e-6);

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
// Force Structured properties

//forward declaration
class VIS72_VI_ADMIN;
class VIS72_VI_PR_FORCE_MODE;
class VIS72_VI_ICLAMP_MIN;
class VIS72_VI_ICLAMP_MAX;
class VIS72_VI_PR_NUM_SLAVES;
class VIS72_VI_MEASURE_IRANGE;
class VIS72_VI_VFORCE;
class VIS72_VI_VFORCE_RANGE;
class VIS72_VI_IFORCE;
class VIS72_VI_IFORCE_RANGE;

class VIS72_VI_FORCEV_SETUP : public UTL_PROPERTY_STRUCT_PINML {
public:

    VIS72_VI_FORCEV_SETUP (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels, VIS72_VI_ADMIN* pAdmin);
    virtual bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    virtual void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
    
    void initCriteria();
    
    // These methods are public for access by PrCFM
    bool CheckValues(int instance, double vforce, double user_vrange, int& fmode, double& vrange, double& irange);
    bool ValidateVForceAgainstVRange(const utl_IPinML& pins, double vForce, double vRange, const FloatM1D& vForceM1D = UTL_VOID, const FloatM1D& vRangeM1D = UTL_VOID) const;
    bool ValidateIClamps(const utl_IPinML& pins, const double iClampMin, double iClampMax) const;
    bool SetForceVWithRangeInternal(UTL_SERIALIZER_PHX_ITER& iter, bool clampsValid, bool isSeqRecording , double& settlingTime);
    void setProperties(UTL_PROPERTY* prForceType,
                       VIS72_VI_VFORCE* prVForce,
                       VIS72_VI_VFORCE_RANGE* prVForceRange,
                       VIS72_VI_ICLAMP_MIN* prIClampMin,
                       VIS72_VI_ICLAMP_MAX* prIClampMax,
                       UTL_PROPERTY* prGateState,
                       UTL_PROPERTY* prConnectPath,
                       UTL_PROPERTY* prHSConnectMode,
                       VIS72_VI_PR_FORCE_MODE* prForceMode,
                       VIS72_VI_PR_NUM_SLAVES* prNumSlaves,
                       UTL_PROPERTY* prCompensationVCLoad,
                       UTL_PROPERTY* prCompensationVType,
                       VIS72_VI_MEASURE_IRANGE* prMeasureIRange);
    void setPropertiesAndCriteria(UTL_PROPERTY_ENUM_PM1D<UTL::TMU_MEASURE_MODE>* prVis72TmuMeasureMode);

private:
    UTL_SERIALIZE_CRITERIA CriteriaForceV;  //Criteria object
    UTL_SERIALIZE_CRITERIA CriteriaIClamp;  //Criteria object
    VIS72_VI_ADMIN*        m_pAdmin;        //pointer to admin
    VIS72_VI_ADMIN*        GetAdmin();

    // Criteria IDs in the scope of the force voltage setup property class:
    enum CRITERIA_ID
    {
        CRITERIA_ID_FORCE_MODE,   //DPS or PCL
        CRITERIA_ID_NUM_SLAVES,   //Number of slaves
        CRITERIA_ID_NUM_SLAVES_CACHE,   //Number of slaves
        CRITERIA_ID_CLAMP_MIN,
        CRITERIA_ID_CLAMP_MAX,
        CRITERIA_ID_MEASURE_IRANGE,
        CRITERIA_ID_FORCE_VALUE,
        CRITERIA_ID_FORCE_RANGE,
        CRITERIA_ID_GATE_STATE,   // On or off
        CRITERIA_ID_GATE_STATE_CACHE,
        CRITERIA_ID_CONNECT_PATH,
        CRITERIA_ID_CONNECT_PATH_CACHE,
        CRITERIA_ID_HS_CONNECT_MODE,
        CRITERIA_ID_HS_CONNECT_MODE_CACHE,
        CRITERIA_ID_FORCE_TYPE,   // V or I
        CRITERIA_ID_COMPENSATION_CLOAD, // Cload value
        CRITERIA_ID_COMPENSATION_CLOAD_CACHE,
        CRITERIA_ID_COMPENSATION_TYPE,  // Bandwidth type
        CRITERIA_ID_COMPENSATION_TYPE_CACHE,
        CRITERIA_ID_TMU_MMODE,           // TMu measure mode to restore after a range change
        CRITERIA_ID_TMU_MMODE_CACHE,
        // SPR168482 add the following criteria for serializer against cache
        // list of criteria determined by their use as new runtime  value (RTV set by SetXxx) and use of old value (GetXxxOldValue)
        // Do not set RTV for thise criteria to force serializer to check redundancy against cache
        CRITERIA_ID_FORCE_MODE_CACHE,
        CRITERIA_ID_FORCE_VALUE_CACHE,        
        CRITERIA_ID_FORCE_RANGE_CACHE,
        CRITERIA_ID_MEASURE_IRANGE_CACHE,        
        CRITERIA_ID_FORCE_TYPE_CACHE,
        CRITERIA_ID_CLAMP_MIN_CACHE,
        CRITERIA_ID_CLAMP_MAX_CACHE,
    };

    bool ValidateVForceAgainstVRange(const utl_IPinML& pins, const UTL_VI_FORCEV_SETUP_STRUCT& st) const;
    bool ValidateIClamps(const utl_IPinML& pins, const UTL_VI_FORCEV_SETUP_STRUCT& st) const;
    void SetForceVWithRange(const utl_IPinML& pins, const UTL_VI_FORCEV_SETUP_STRUCT& st);
    void SetIClamps(const utl_IPinML& pins, const UTL_VI_FORCEV_SETUP_STRUCT& st);

    UTL_PROPERTY* PrForceType;
    VIS72_VI_VFORCE* PrVForce;
    VIS72_VI_VFORCE_RANGE* PrVForceRange;
    VIS72_VI_ICLAMP_MIN* PrIClampMin;
    VIS72_VI_ICLAMP_MAX* PrIClampMax;
    UTL_PROPERTY* PrGateState;
    UTL_PROPERTY* PrConnectPath;
    UTL_PROPERTY* PrHSConnectMode;
    VIS72_VI_PR_FORCE_MODE* PrForceMode;
    VIS72_VI_PR_NUM_SLAVES* PrNumSlaves;
    UTL_PROPERTY* PrCompensationVCLoad;
    UTL_PROPERTY* PrCompensationVType;
    UTL_PROPERTY_ENUM_PM1D<UTL::TMU_MEASURE_MODE>* PrVis72TmuMeasureMode;
    VIS72_VI_MEASURE_IRANGE* PrMeasureIRange;
};

class VIS72_VI_FORCEI_SETUP : public UTL_PROPERTY_STRUCT_PINML {
public:
    VIS72_VI_FORCEI_SETUP (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels, VIS72_VI_ADMIN* pAdmin);
    virtual bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    virtual void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);

    // These methods are public for access by PrCFM
    bool CheckValues(const utl_IPinMLIter& piter, double iforce, double user_irange, double& new_irange, int& new_forcemode);
    bool ValidateIForceAgainstIRange(const utl_PinSRec& pin, double iForce, double iRange, const FloatM1D& iForceM1D = UTL_VOID, const FloatM1D& iRangeM1D = UTL_VOID) const;
    bool SetForceIWithRangeInternal(UTL_SERIALIZER_PHX_ITER &iter);
    void setPropertiesAndCriteria(UTL_PROPERTY* prForceType,
                                  UTL_PROPERTY* prGateState,
                                  UTL_PROPERTY* prConnectPath,
                                  UTL_PROPERTY* prHSConnectMode,
                                  VIS72_VI_PR_FORCE_MODE* prForceMode,
                                  VIS72_VI_PR_NUM_SLAVES* prNumSlaves,
                                  VIS72_VI_MEASURE_IRANGE* prMeasureIRange,
                                  VIS72_VI_IFORCE* prIForce,
                                  VIS72_VI_IFORCE_RANGE* prIForceRange);

private:
    UTL_SERIALIZE_CRITERIA CriteriaForceI;  //Criteria object
    VIS72_VI_ADMIN*        m_pAdmin;        //pointer to admin
    VIS72_VI_ADMIN*        GetAdmin();

    // Criteria IDs in the scope of the force voltage setup property class:
    enum CRITERIA_ID_SETZERO
    {
        CRITERIA_ID_SETZERO_FORCE_RANGE,
        CRITERIA_ID_SETZERO_CONNECT_PATH,
        CRITERIA_ID_SETZERO_FORCE_MODE,   //DPS or PCL
        CRITERIA_ID_SETZERO_NUM_SLAVES,   //Number of slaves
    };
    
    enum CRITERIA_ID
    {
        CRITERIA_ID_FORCE_VALUE,
        CRITERIA_ID_FORCE_RANGE,
        CRITERIA_ID_FORCE_RANGE_CACHE,
        CRITERIA_ID_GATE_STATE,   // On or off
        CRITERIA_ID_CONNECT_PATH,
        CRITERIA_ID_HS_CONNECT_MODE,
        CRITERIA_ID_FORCE_TYPE,   // V or I
        CRITERIA_ID_FORCE_MODE,   //DPS or PCL
        CRITERIA_ID_FORCE_MODE_CACHE,
        CRITERIA_ID_NUM_SLAVES,   //Number of slaves
    };

    bool ValidateIForceAgainstIRange(const utl_IPinML& pins, const UTL_VI_FORCEI_SETUP_STRUCT& st) const;
    void SetForceIWithRange(const utl_IPinML& pins, const UTL_VI_FORCEI_SETUP_STRUCT& st);
    void initCriteria();

    UTL_PROPERTY* PrForceType;
    UTL_PROPERTY* PrGateState;
    UTL_PROPERTY* PrConnectPath;
    UTL_PROPERTY* PrHSConnectMode;
    VIS72_VI_PR_FORCE_MODE* PrForceMode;
    VIS72_VI_PR_NUM_SLAVES* PrNumSlaves;
    VIS72_VI_MEASURE_IRANGE* PrMeasureIRange;
    VIS72_VI_IFORCE* PrIForce;
    VIS72_VI_IFORCE_RANGE* PrIForceRange;
};

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
// Force Individual properties

class VIS72_VI_VFORCE : public UTL_PROPERTY_FLOAT_PM1D {
public:
    VIS72_VI_VFORCE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels);
    virtual void GetConstraints (double& min, double& max) const;
};

class VIS72_VI_VFORCE_RANGE: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    VIS72_VI_VFORCE_RANGE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels);
    virtual void GetConstraints (double& min, double& max) const;
};

class VIS72_VI_IFORCE: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    VIS72_VI_IFORCE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels);
    virtual void GetConstraints(const utl_IPinML& pins, FloatM1D& _min, FloatM1D& _max) const;
    virtual void GetConstraints(const utl_PinSRec& pin, double& min, double& max) const;
    void setProperties(VIS72_VI_PR_NUM_SLAVES* prNumSlaves);
private:
    VIS72_VI_PR_NUM_SLAVES* PrNumSlaves;
};

class VIS72_VI_IFORCE_RANGE: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    VIS72_VI_IFORCE_RANGE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels);
    virtual void GetConstraints (const utl_IPinML& pins, FloatM1D& _min, FloatM1D& _max) const;
    virtual void GetConstraints(const utl_PinSRec& pin, double& min, double& max) const;
    void setProperties(VIS72_VI_PR_NUM_SLAVES* prNumSlaves);
private:
    VIS72_VI_PR_NUM_SLAVES* PrNumSlaves;
};

class VIS72_VI_FORCE_TYPE : public UTL_PROPERTY_ENUM_PM1D<VI_FORCE_TYPE>
{
public:
   VIS72_VI_FORCE_TYPE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels);
};

class VIS72_VI_MODEL_FORCE_TYPE : public UTL_PROPERTY_ENUM_PM1D<VI_FORCE_TYPE>
{
public:
   VIS72_VI_MODEL_FORCE_TYPE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels);
};

class VIS72_VI_MODEL_MEASI_RANGE: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    VIS72_VI_MODEL_MEASI_RANGE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels);
};

