/*************************************************************************\
* (c) Copyright 2012-2014, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
*                                                                         *
* Vis72 VI Physical driver header file (Measure properties)               *
* 2013-11-28 ADo                                                          *
\*************************************************************************/
#pragma once
#include "UnisonDriver.h"

#include "dev/UTLDriverSupport.h"
#include "support_lib/include/vis72/vis72.h"

//lint -esym(1712, VIS72_VI_MEASURE_SETUP)
//lint -esym(1712, VIS72_VI_MEASURE_INITIALIZE)
//lint -esym(1712, VIS72_VI_MEASURE_CLEAR)
//lint -esym(1712, VIS72_VI_INVALID_MEASURE_VALUE)
//lint -esym(1712, VIS72_VI_MEASURE_TYPE)
//lint -esym(1712, VIS72_VI_MEASURE_VRANGE)
//lint -esym(1712, VIS72_VI_MEASURE_IRANGE)
//lint -esym(1712, VIS72_VI_MEASURE_MODE)
//lint -esym(1712, VIS72_VI_MEASURE_SAMPLES)
//lint -esym(1712, VIS72_VI_MEASURE_SAMPLES_AVERAGE_COUNT)
//lint -esym(1712, VIS72_VI_MEASURE_DELAY)
//lint -esym(1712, VIS72_VI_MEASURE_FILTER_TYPE)
//lint -esym(1712, VIS72_VI_MEASURE_FILTER_FREQUENCY)
//lint -esym(1712, VIS72_VI_MEASURE_METHOD)
//lint -esym(1712, VIS72_VI_READ_MEASURE_AVERAGE)
//lint -esym(1712, VIS72_VI_READ_MEASURE_SAMPLES)
//lint -esym(1712, VIS72_VI_READ_MEASURE_COUNT)

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
// forward declaration
class VIS72_VI_ADMIN;
class VIS72_VI_FORCE_TYPE;   
class VIS72_VI_PR_FORCE_MODE;
class VIS72_VI_MEASURE_IRANGE;
class VIS72_VI_PR_NUM_SLAVES;
class VIS72_VI_ACCURACY;
class VIS72_VI_IFORCE_RANGE;
class VIS72_VI_VFORCE;
class VIS72_VI_VFORCE_RANGE;        
class VIS72_VI_MEASURE_SAMPLES;        
class VIS72_VI_MEASURE_DELAY;
class VIS72_VI_MEASURE_SAMPLES_AVGCOUNT;
class VIS72_VI_TRIGGER_STATUS;
class VIS72_VI_MEASURE_CONFIG;   
class VIS72_VI_MEASURE_MODE;
class VIS72_VI_MEASURE_VRANGE;
class VIS72_VI_MEASURE_VRANGE_PVM;
class VIS72_VI_MEASURE_VRANGE_ADC;
class VIS72_VI_MEASURE_TYPE;
class VIS72_VI_READ_MEASURE_COUNT;
class VIS72_VI_INVALID_MEASURE_VALUE;
class VIS72_VI_MEASURE_I_BOOL;

// Measure Structured properties
class VIS72_VI_MEASURE_SETUP : public UTL_PROPERTY_STRUCT_PINML
{
public:

    enum e_meas_goal
    {
        GOAL_SINGLE_SAMPLE = 0,
        GOAL_XMORF_SAMPLE = 1,
        GOAL_MULTI_SAMPLE = 2,
        GOAL_TRIGGER = 3
    };

    VIS72_VI_MEASURE_SETUP (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels, VIS72_VI_ADMIN* pAdmin); //add instrument type so can have correct XS_PPMU_ICLAMP_DIFF_MIN values
    virtual bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    virtual void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
    

    // The following are public for access by PrCFM
    void SetMeasureIRangeInternal(UTL_SERIALIZER_PHX_ITER& iter);
    void SetMeasureVRangeInternal(UTL_SERIALIZER_PHX_ITER& iter, bool valuesFromCache);
    void SetMeasureSamplesInternal(UTL_SERIALIZER_PHX_ITER& iter);
    void StartAtomicMeasureInternal(UTL_SERIALIZER_PHX_ITER& iter, bool valuesFromCache, bool ignore_triggers, bool multisample, unsigned int eventTimerValue, double minMeasureDelayReq, bool needExtraDelay);
    bool CheckValues_SetMeasureIRange(const utl_IPinMLIter& pinItr, bool IsCalledFromMclExecutive, double user_irange, double& new_irange, int& new_forcemode);
    bool Checkvalues_StartAtomicMeasure(const utl_IPinMLIter& pinItr, int meas_type, int& new_meas_conf, double& maxMeasureDelay, int& sample_goal, double &minMeasureDelayReq);
    void setPropertiesAndCriteria(UTL_PROPERTY* prVis72TmuMeasureMode);
    void setProperties(VIS72_VI_FORCE_TYPE*               prForceType,
                       VIS72_VI_PR_FORCE_MODE*            prForceMode,
                       VIS72_VI_MEASURE_IRANGE*           prMeasureIRange,
                       VIS72_VI_PR_NUM_SLAVES*            prNumSlaves,
                       VIS72_VI_ACCURACY*                 prVIAccuracy,
                       VIS72_VI_IFORCE_RANGE*             prIForceRange,
                       VIS72_VI_VFORCE_RANGE*             prVForceRange,
                       VIS72_VI_MEASURE_SAMPLES*          prMeasureSamples,
                       VIS72_VI_MEASURE_DELAY*            prMeasureDelay,
                       VIS72_VI_MEASURE_SAMPLES_AVGCOUNT* prMeasureAvgCount,
                       VIS72_VI_TRIGGER_STATUS*           prMeasureTrigStatusStart,
                       VIS72_VI_TRIGGER_STATUS*           prMeasureTrigStatusStep,
                       VIS72_VI_MEASURE_VRANGE*           prMeasureVRange,
                       VIS72_VI_MEASURE_CONFIG*           prMeasureConfig,
                       VIS72_VI_MEASURE_MODE*             prMeasureMode,
                       VIS72_VI_MEASURE_VRANGE_PVM*       prMeasureVRangePVM,
                       VIS72_VI_MEASURE_VRANGE_ADC*       prMeasureVRangeADC,
                       VIS72_VI_MEASURE_TYPE*             prMeasureType,
                       VIS72_VI_READ_MEASURE_COUNT*       prMeasureCount,
                       VIS72_VI_VFORCE*                   prVForce,
                       VIS72_VI_MEASURE_I_BOOL*           prMeasureIBool,
                       UTL_PROPERTY*                      prIClampMin,
                       UTL_PROPERTY*                      prIClampMax,
                       UTL_PROPERTY*                      prCompensationVCLoad,
                       UTL_PROPERTY*                      prCompensationVType,
                       UTL_PROPERTY*                      prGateState,
                       UTL_PROPERTY*                      prConnectPath,
                       UTL_PROPERTY*                      prHSConnectMode);

private:
    void SetMeasureIRange(const utl_IPinML& pins, const UTL_VI_MEASURE_SETUP_STRUCT& st);
    void SetMeasureVRange(const utl_IPinML& pins, const UTL_VI_MEASURE_SETUP_STRUCT& st);
    void StartAtomicMeasure(const utl_IPinML& pins, const UTL_VI_MEASURE_SETUP_STRUCT& st, bool ignore_triggers);

    void StartMeasureInternal(UTL_SERIALIZER_PHX_ITER& iter, int eventTimerValue, bool set_samples_from_struct, bool set_avg_count_from_struct, double minMeasureDelayReq, bool needExtraDelay);
    void StartMeasure(const utl_IPinML& pins, const UTL_VI_MEASURE_SETUP_STRUCT& st);

    void SetMeasureSamples(const utl_IPinML& pins, const UTL_VI_MEASURE_SETUP_STRUCT& st);
    void SetMeasureDelay(const utl_IPinML& pins, const UTL_VI_MEASURE_SETUP_STRUCT& st);

    void SetSamplesAverageCount(unsigned int userCount, unsigned int& avgCount); 
    void SetSamplesAverageCount(const utl_IPinML& pins, const UTL_VI_MEASURE_SETUP_STRUCT& st);
    
    bool Checkvalues_StartMeasure(
        const utl_IPinMLIter& pinItr,
        int meas_type, 
        double user_range,
        int samples,
        int user_avg_count,
        double user_delay,
        int& new_meas_conf,
        int& new_avg_count,
        double& new_range,
        double& maxMeasureDelay,
        int& sample_goal,
        double &minMeasureDelayReq);

    void initCriteria();
    
    UTL_SERIALIZE_CRITERIA             m_Criteria_MIRange;
    UTL_SERIALIZE_CRITERIA             m_Criteria_MVRange;
    UTL_SERIALIZE_CRITERIA             m_Criteria_StartMeas;
    UTL_SERIALIZE_CRITERIA             m_Criteria_MeasureSamples;
    VIS72_VI_ADMIN*                    m_pAdmin;            //pointer to admin
    VIS72_VI_ADMIN*                    GetAdmin();
    VIS72_VI_FORCE_TYPE*               PrForceType;
    VIS72_VI_PR_FORCE_MODE*            PrForceMode;
    VIS72_VI_MEASURE_IRANGE*           PrMeasureIRange;
    VIS72_VI_PR_NUM_SLAVES*            PrNumSlaves;
    VIS72_VI_ACCURACY*                 PrVIAccuracy;
    VIS72_VI_IFORCE_RANGE*             PrIForceRange;
    VIS72_VI_VFORCE_RANGE*             PrVForceRange;
    VIS72_VI_MEASURE_SAMPLES*          PrMeasureSamples;
    VIS72_VI_MEASURE_DELAY*            PrMeasureDelay;
    VIS72_VI_MEASURE_SAMPLES_AVGCOUNT* PrMeasureAvgCount;
    VIS72_VI_TRIGGER_STATUS*           PrMeasureTrigStatusStart;
    VIS72_VI_TRIGGER_STATUS*           PrMeasureTrigStatusStep;
    VIS72_VI_MEASURE_VRANGE*           PrMeasureVRange;
    VIS72_VI_MEASURE_CONFIG*           PrMeasureConfig;
    VIS72_VI_MEASURE_MODE*             PrMeasureMode;
    VIS72_VI_MEASURE_VRANGE_PVM*       PrMeasureVRangePVM;
    VIS72_VI_MEASURE_VRANGE_ADC*       PrMeasureVRangeADC;
    VIS72_VI_MEASURE_TYPE*             PrMeasureType;
    VIS72_VI_READ_MEASURE_COUNT*       PrMeasureCount;
    VIS72_VI_VFORCE*                   PrVForce;
    VIS72_VI_MEASURE_I_BOOL*           PrMeasureIBool;
    UTL_PROPERTY*                      PrIClampMin;
    UTL_PROPERTY*                      PrIClampMax;
    UTL_PROPERTY*                      PrCompensationVCLoad;
    UTL_PROPERTY*                      PrCompensationVType;
    UTL_PROPERTY*                      PrVis72TmuMeasureMode;
    UTL_PROPERTY*                      PrGateState;
    UTL_PROPERTY*                      PrConnectPath;
    UTL_PROPERTY*                      PrHSConnectMode;

    // Criteria IDs in the scope of the measure current range:
    enum CRITERIA_ID_MI
    {
        CRITERIA_ID_MI_FORCE_TYPE,      //DPS(V) or PCL(I)
        CRITERIA_ID_MI_FORCE_MODE,      //Force Mode
        CRITERIA_ID_MI_MEASURE_IRANGE,  //Measure IRange
        CRITERIA_ID_MI_MEASURE_IRANGE_CACHE,  //Measure IRange
        CRITERIA_ID_MI_NUM_SLAVES,      //Number of slaves
        CRITERIA_ID_MI_CLAMP_MIN,       //Value of Min Clamp
        CRITERIA_ID_MI_CLAMP_MAX,        //Value of Max Clamp
        CRITERIA_ID_MI_COMP_CLOAD,      //Cload value
        CRITERIA_ID_MI_COMP_TYPE,       //Bandwidth type
        CRITERIA_ID_MI_TMU_MMODE,       // TMU measure mode to restore after a IRange change
        CRITERIA_ID_MI_GATE_STATE,      //Gate (necessary to switch back from low current range without gang to ganged current range)
        CRITERIA_ID_MI_CONNECT_PATH,    //ConnectPath (necessary to switch back from low current range without gang to ganged current range)
        CRITERIA_ID_MI_CONNECT_MODE     //ConnectMode (necessary to switch back from low current range without gang to ganged current range)
    };

    enum CRITERIA_ID_MV
    {
        CRITERIA_ID_MV_ACCURACY,       //Accuracy mode
        CRITERIA_ID_MV_MEASURE_VRANGE, //Measure VRange
        CRITERIA_ID_MV_NUM_SLAVES      //Number of slaves
    };

    enum CRITERIA_ID_STARTM
    {
        CRITERIA_ID_STARTM_CONFIG,      // Measure configuration
        CRITERIA_ID_STARTM_MODE,        // Measure mode
        CRITERIA_ID_STARTM_SAMPLES,     // Number of samples to measure
        CRITERIA_ID_STARTM_DELAY,       // Delay between samples
        CRITERIA_ID_STARTM_AVGCOUNT,    // Measure avg count
        CRITERIA_ID_STARTM_NUM_SLAVES,  // Number of slaves
        CRITERIA_ID_STARTM_TRIG_START,  // Trigger Status Start
        CRITERIA_ID_STARTM_TRIG_STEP,   // Trigger Status Step
    };
    
    enum CRITERIA_ID_MEASURE_SAMPLES
    {
        CRITERIA_ID_MEASURE_SAMPLES_SAMPLES,
        CRITERIA_ID_MEASURE_SAMPLES_NUM_SLAVES  // Number of slaves
    };
    
    enum START_MEAS_TYPE
    {
        START_DPS=0,
        START_PCL,
        START_PVM
    };
    void StartOrEnableMeasurement(START_MEAS_TYPE type, unsigned int samples, CONNECT_STATE triggerStart, CONNECT_STATE triggerStep, LTXC::Core::Register& reg, double minMeasureDelayReq, bool needExtraDelay);
    int GetRegValueAvgCount(int avg_count);
};

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
// Measure Individual properties

class VIS72_VI_MEASURE_INITIALIZE: public UTL_PROPERTY_INT_PINML
{
public:
    VIS72_VI_MEASURE_INITIALIZE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels, VIS72_VI_ADMIN* pAdmin);
    virtual void Write (const utl_IPinML& pins, const int& value);
    
    void setPropertiesAndCriteria(UTL_PROPERTY* prVis72TmuMeasureMode);
    void setProperties(VIS72_VI_PR_FORCE_MODE*            prForceMode,
                       VIS72_VI_PR_NUM_SLAVES*            prNumSlaves,
                       VIS72_VI_FORCE_TYPE*               prForceType,
                       VIS72_VI_MEASURE_IRANGE*           prMeasureIRange,
                       VIS72_VI_INVALID_MEASURE_VALUE*    prInvalidMeasureValue,
                       VIS72_VI_MEASURE_SAMPLES*          prMeasureSamples,
                       VIS72_VI_MEASURE_SAMPLES_AVGCOUNT* prMeasureAvgCount,
                       VIS72_VI_MEASURE_DELAY*            prMeasureDelay,
                       VIS72_VI_MEASURE_VRANGE*           prMeasureVRange,
                       VIS72_VI_MEASURE_VRANGE_PVM*       prMeasureVRangePVM,
                       VIS72_VI_MEASURE_VRANGE_ADC*       prMeasureVRangeADC,
                       VIS72_VI_MEASURE_I_BOOL*           prMeasureIBool,
                       UTL_PROPERTY*                      prCompensationVType,
                       UTL_PROPERTY*                      prCompensationVCLoad);
    
private:
    UTL_SERIALIZE_CRITERIA             m_Criteria;  //Criteria object
    VIS72_VI_ADMIN*                    m_pAdmin;            //pointer to admin
    VIS72_VI_ADMIN*                    GetAdmin();
    VIS72_VI_PR_FORCE_MODE*            PrForceMode;
    VIS72_VI_PR_NUM_SLAVES*            PrNumSlaves;
    VIS72_VI_FORCE_TYPE*               PrForceType;
    VIS72_VI_MEASURE_IRANGE*           PrMeasureIRange;
    VIS72_VI_INVALID_MEASURE_VALUE*    PrInvalidMeasureValue;
    VIS72_VI_MEASURE_SAMPLES*          PrMeasureSamples;
    VIS72_VI_MEASURE_SAMPLES_AVGCOUNT* PrMeasureAvgCount;
    VIS72_VI_MEASURE_DELAY*            PrMeasureDelay;
    VIS72_VI_MEASURE_VRANGE*           PrMeasureVRange;
    VIS72_VI_MEASURE_VRANGE_PVM*       PrMeasureVRangePVM;
    VIS72_VI_MEASURE_VRANGE_ADC*       PrMeasureVRangeADC;
    VIS72_VI_MEASURE_I_BOOL*           PrMeasureIBool;
    UTL_PROPERTY*                      PrCompensationVType;
    UTL_PROPERTY*                      PrCompensationVCLoad;
    UTL_PROPERTY*                      PrVis72TmuMeasureMode;

    // Criteria IDs in the scope of the force voltage setup property class:
    enum CRITERIA_ID
    {
        CRITERIA_ID_FORCE_MODE,
        CRITERIA_ID_NUM_SLAVES,
        CRITERIA_ID_COMPTYPE,
        CRITERIA_ID_CLOAD,
        CRITERIA_ID_FORCE_TYPE,  //DPS(V) or PCL(I)
        CRITERIA_ID_TMU_MMODE
    };

    void initCriteria();
};

class VIS72_VI_MEASURE_CLEAR: public UTL_PROPERTY_INT_PINML
{
public:
    VIS72_VI_MEASURE_CLEAR (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels, VIS72_VI_ADMIN* pAdmin);
    virtual void Write (const utl_IPinML& pins, const int& value);
    void setProperties(VIS72_VI_READ_MEASURE_COUNT* prMeasureCount,
                       VIS72_VI_PR_NUM_SLAVES*      prNumSlaves, 
                       VIS72_VI_MEASURE_I_BOOL*     prMeasureIBool);
private:
    VIS72_VI_ADMIN*              m_pAdmin;            //pointer to admin
    VIS72_VI_ADMIN*              GetAdmin();
    VIS72_VI_READ_MEASURE_COUNT* PrMeasureCount;
    VIS72_VI_PR_NUM_SLAVES*      PrNumSlaves;
    VIS72_VI_MEASURE_I_BOOL*           PrMeasureIBool;

};

class VIS72_VI_INVALID_MEASURE_VALUE: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    VIS72_VI_INVALID_MEASURE_VALUE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels);
    virtual void GetConstraints (double& min, double& max) const;
};

class VIS72_VI_MEASURE_TYPE: public UTL_PROPERTY_ENUM_PM1D<VI_MEASURE_TYPE>
{
public:
    VIS72_VI_MEASURE_TYPE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels);
};

class VIS72_VI_MEASURE_VRANGE: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    VIS72_VI_MEASURE_VRANGE( VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels );
    virtual void GetConstraints(const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const;
    virtual void GetConstraints(const utl_PinSRec& pin, double adcMin, double adcMax, double pvmMin, double pvmMax, double& _min, double& _max) const;
    virtual double GetCache(int instance);
    virtual void SetCache(const int instance, const double value);
    virtual void SetCacheLocal(const int instance, const double value);
    virtual void SetCache(const utl_IPinML& pins, const FloatM1D& values);
    virtual void Read(const utl_IPinML& pins, FloatM1D& values);
    void setProperties(VIS72_VI_MEASURE_VRANGE_ADC* prMeasureVRangeADC,
                       VIS72_VI_MEASURE_VRANGE_PVM* prMeasureVRangePVM,
                       VIS72_VI_ACCURACY* prVIAccuracy);
private:
    VIS72_VI_MEASURE_VRANGE_ADC* PrMeasureVRangeADC;
    VIS72_VI_MEASURE_VRANGE_PVM* PrMeasureVRangePVM;
    VIS72_VI_ACCURACY*           PrVIAccuracy;
};

class VIS72_VI_MEASURE_VRANGE_ADC: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    VIS72_VI_MEASURE_VRANGE_ADC( VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels );
    virtual void GetConstraints (double& min, double& max) const;
};

class VIS72_VI_MEASURE_VRANGE_PVM: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    VIS72_VI_MEASURE_VRANGE_PVM( VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels );
    virtual void GetConstraints (double& min, double& max) const;
};

class VIS72_VI_MEASURE_IRANGE: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    VIS72_VI_MEASURE_IRANGE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels);
    virtual void GetConstraints (int hwtype, double& min, double& max) const;
    virtual void GetConstraints (const utl_IPinML& pins, FloatM1D& _min, FloatM1D& _max) const;
    virtual void GetConstraints(const utl_PinSRec& pin, int ftype, double& _min, double& _max) const;
    void setProperties(VIS72_VI_FORCE_TYPE*    prForceType,
                       VIS72_VI_PR_NUM_SLAVES* prNumSlaves);
private:
    VIS72_VI_FORCE_TYPE*            PrForceType;
    VIS72_VI_PR_NUM_SLAVES*         PrNumSlaves;
};

class VIS72_VI_MEASURE_MODE: public UTL_PROPERTY_ENUM_PM1D<VI_MEASURE_MODE>
{
public:
    VIS72_VI_MEASURE_MODE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels);
};

class VIS72_VI_MEASURE_CONFIG: public UTL_PROPERTY_ENUM_PM1D<VIS72::VI::VIS72_VI_MEASURE_CONF>
{
public:
    VIS72_VI_MEASURE_CONFIG (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels);
};

class VIS72_VI_MEASURE_SAMPLES: public UTL_PROPERTY_UNSIGNED_PM1D
{
public:
    VIS72_VI_MEASURE_SAMPLES (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels);
    virtual void GetConstraints (unsigned int & min, unsigned int& max) const;
};

class VIS72_VI_MEASURE_SAMPLES_AVGCOUNT : public UTL_PROPERTY_UNSIGNED_PM1D
{
public:
    VIS72_VI_MEASURE_SAMPLES_AVGCOUNT(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels);
    virtual void GetConstraints(unsigned int & min, unsigned int& max) const;
};


class VIS72_VI_MEASURE_DELAY: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    VIS72_VI_MEASURE_DELAY (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels);
    virtual void GetConstraints (double& min, double& max) const;
};

class VIS72_VI_MEASURE_FILTER_TYPE: public UTL_PROPERTY_ENUM_PM1D<VI_FILTER_TYPE>
{
public:
    VIS72_VI_MEASURE_FILTER_TYPE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels);
};

class VIS72_VI_MEASURE_FILTER_FREQUENCY: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    VIS72_VI_MEASURE_FILTER_FREQUENCY (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels);
};

class VIS72_VI_MEASURE_METHOD: public UTL_PROPERTY_ENUM_S<MEASURE_METHOD>
{
public:
    VIS72_VI_MEASURE_METHOD (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels);
};

class VIS72_VI_READ_MEASURE_AVERAGE: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    VIS72_VI_READ_MEASURE_AVERAGE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels, VIS72_VI_ADMIN* pAdmin, bool enableDMAImprovement = false);
    virtual void Read (const utl_IPinML& pins,   FloatM1D& retValue  );
    void setProperties(VIS72_VI_READ_MEASURE_COUNT*    prMeasureCount,
                       VIS72_VI_PR_NUM_SLAVES*         prNumSlaves,
                       VIS72_VI_PR_FORCE_MODE*         prForceMode,
                       VIS72_VI_MEASURE_IRANGE*        prMeasureIRange,
                       VIS72_VI_MEASURE_CONFIG*        prMeasureConfig,
                       VIS72_VI_INVALID_MEASURE_VALUE* prInvalidMeasureValue,
                       VIS72_VI_MEASURE_I_BOOL*        prMeasureIBool)
    {
        PrMeasureCount        = prMeasureCount;      
        PrNumSlaves           = prNumSlaves;  
        PrForceMode           = prForceMode;  
        PrMeasureIRange       = prMeasureIRange;      
        PrMeasureConfig       = prMeasureConfig;      
        PrInvalidMeasureValue = prInvalidMeasureValue;
        PrMeasureIBool        = prMeasureIBool;
    };
private:
    UTL_SERIALIZE_CRITERIA m_Criteria;
    VIS72_VI_ADMIN*        m_pAdmin;            //pointer to admin
    VIS72_VI_ADMIN*        GetAdmin();
    VIS72_VI_READ_MEASURE_COUNT*    PrMeasureCount;
    VIS72_VI_PR_NUM_SLAVES*         PrNumSlaves;
    VIS72_VI_PR_FORCE_MODE*         PrForceMode;
    VIS72_VI_MEASURE_IRANGE*        PrMeasureIRange;
    VIS72_VI_MEASURE_CONFIG*        PrMeasureConfig;
    VIS72_VI_INVALID_MEASURE_VALUE* PrInvalidMeasureValue; 
    VIS72_VI_MEASURE_I_BOOL*        PrMeasureIBool;
    bool m_EnableDMAImprovement;

    enum CRITERIA_ID_READ
    {
        CRITERIA_ID_ALLWAYS  // number of samples to read back
    };
};

class VIS72_VI_READ_MEASURE_SAMPLES : public UTL_PROPERTY_FLOAT_PM2D
{
public:
    VIS72_VI_READ_MEASURE_SAMPLES(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels, VIS72_VI_ADMIN* pAdmin);
    virtual void Read(const utl_IPinML& pins, FloatM2D& retValue);
    void setProperties(VIS72_VI_READ_MEASURE_COUNT*    prMeasureCount,
                       VIS72_VI_MEASURE_SAMPLES*       prMeasureSamples,
                       VIS72_VI_PR_NUM_SLAVES*         prNumSlaves,
                       VIS72_VI_PR_FORCE_MODE*         prForceMode,
                       VIS72_VI_MEASURE_IRANGE*        prMeasureIRange,
                       VIS72_VI_MEASURE_CONFIG*        prMeasureConfig,
                       VIS72_VI_INVALID_MEASURE_VALUE* prInvalidMeasureValue,
                       VIS72_VI_MEASURE_I_BOOL*        prMeasureIBool)
    {
        PrMeasureCount        = prMeasureCount;      
        PrMeasureSamples      = prMeasureSamples;          
        PrNumSlaves           = prNumSlaves;  
        PrForceMode           = prForceMode;  
        PrMeasureIRange       = prMeasureIRange;      
        PrMeasureConfig       = prMeasureConfig;      
        PrInvalidMeasureValue = prInvalidMeasureValue;
        PrMeasureIBool        = prMeasureIBool;              
    };
private:
    UTL_SERIALIZE_CRITERIA m_Criteria;
    VIS72_VI_ADMIN*        m_pAdmin;            //pointer to admin
    VIS72_VI_ADMIN*        GetAdmin();    
    VIS72_VI_READ_MEASURE_COUNT*    PrMeasureCount;
    VIS72_VI_MEASURE_SAMPLES*       PrMeasureSamples;
    VIS72_VI_PR_NUM_SLAVES*         PrNumSlaves;
    VIS72_VI_PR_FORCE_MODE*         PrForceMode;
    VIS72_VI_MEASURE_IRANGE*        PrMeasureIRange;
    VIS72_VI_MEASURE_CONFIG*        PrMeasureConfig;
    VIS72_VI_INVALID_MEASURE_VALUE* PrInvalidMeasureValue;
    VIS72_VI_MEASURE_I_BOOL*        PrMeasureIBool;

    enum CRITERIA_ID_READ
    {
        CRITERIA_ID_ALLWAYS  // number of samples to read back
    };
};

class VIS72_VI_READ_MEASURE_COUNT: public UTL_PROPERTY_UNSIGNED_PM1D
{
public:
    VIS72_VI_READ_MEASURE_COUNT (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels);
    virtual void Read (const utl_IPinML& pins,  UnsignedM1D& value);
};

class VIS72_VI_MEASURE_I_BOOL : public UTL_PROPERTY_BOOL_S
{
  public:

    // constructor
    VIS72_VI_MEASURE_I_BOOL(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_BOOL_S (propertyId, description, false) 
    {
    }
};
