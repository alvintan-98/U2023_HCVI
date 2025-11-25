/*************************************************************************\
* (c) Copyright 2012-2014, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
*                                                                         *
* Vis72 VI Physical driver header file (Miscellaneous properties)         *
* 2013-11-28 ADo                                                          *
\*************************************************************************/
#pragma once
#include "UnisonDriver.h"


//lint -esym(1712, VIS72_VI_RAILSV_SETUP)
//lint -esym(1712, VIS72_VI_TIMEOUT)
//lint -esym(1712, VIS72_VI_WAIT)
//lint -esym(1712, VIS72_VI_WAIT_FOR_CHARGE)
//lint -esym(1712, VIS72_VI_ALARM_STATUS)
//lint -esym(1712, VIS72_VI_VRAIL_MAX)
//lint -esym(1712, VIS72_VI_VRAIL_MIN)
//lint -esym(1712, VIS72_VI_INITIALIZE)
//lint -esym(1712, VIS72_VI_DUTY_CYCLE_CREDIT)
//lint -esym(1712, VIS72_VI_ACCURACY)

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
// forward declarartion
class VIS72_VI_ADMIN;
class VIS72_VI_PR_NUM_SLAVES;
class VIS72_VI_TIMEOUT;
class VIS72_VI_FORCE_TYPE;
class VIS72_VI_CONNECT_PATH;
class VIS72_VI_GATE_STATE;
class VIS72_VI_TRIGGER_CONNECT;
class VIS72_VI_CONFIG_MODE;
class VIS72_VI_PR_FORCE_MODE;
class VIS72_VI_CONNECT_SETUP;
class VIS72_VI_MODEL_FORCE_TYPE;
class VIS72_VI_MODEL_MEASI_RANGE;
class VIS72_VI_LS_CONNECT_MODE;
class VIS72_VI_SWITCH_MODE;
class VIS72_VI_COMPENSATIONV_TYPE;
class VIS72_VI_COMPENSATIONV_CLOAD;
class VIS72_VI_MEASURE_FILTER_TYPE;
class VIS72_VI_INVALID_MEASURE_VALUE;
class VIS72_VI_VFORCE;
class VIS72_VI_VFORCE_RANGE;        
class VIS72_VI_FORCE_TYPE;    
class VIS72_VI_MEASURE_IRANGE;      
class VIS72_VI_IFORCE;
class VIS72_VI_IFORCE_RANGE;    
class VIS72_VI_MEASURE_CONFIG;     
class VIS72_VI_ICLAMP_MIN;             
class VIS72_VI_ICLAMP_MAX;        
class VIS72_VI_MEASURE_SAMPLES;
class VIS72_VI_MEASURE_SAMPLES_AVGCOUNT;
class VIS72_VI_MEASURE_DELAY;
class VIS72_VI_ACCURACY; 
class VIS72_VI_MEASURE_TYPE;    
class VIS72_VI_MEASURE_VRANGE;
class VIS72_VI_MEASURE_VRANGE_PVM;
class VIS72_VI_MEASURE_VRANGE_ADC;

// Misc Structured properties
class VIS72_VI_RAILSV_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:
    VIS72_VI_RAILSV_SETUP (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels);
    virtual bool Validate ( const utl_IPinML& pins,   const UTL_GENERIC_STRUCT& value ) const;
    virtual void Write    ( const utl_IPinML& pins,     const UTL_GENERIC_STRUCT& value );
};

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
// Misc Individual properties

class VIS72_VI_TIMEOUT : public UTL_PROPERTY_FLOAT_S
{
public:
    VIS72_VI_TIMEOUT (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels);
    virtual void GetConstraints (double& min, double& max) const;
};

class VIS72_VI_WAIT: public UTL_PROPERTY_BOOL_PM1D
{
public:
    VIS72_VI_WAIT (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels);
    virtual void Read (const utl_IPinML& pins, BoolM1D& value);
    void setProperties(VIS72_VI_TIMEOUT* prTimeout)
    {
        PrTimeout = prTimeout;
    };
private:
    VIS72_VI_TIMEOUT* PrTimeout;
};

class VIS72_VI_WAIT_FOR_CHARGE: public UTL_PROPERTY_BOOL_PM1D
{
public:
    VIS72_VI_WAIT_FOR_CHARGE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels);
    virtual void Read (const utl_IPinML& pins, BoolM1D& value);
};

class VIS72_VI_ALARM_STATUS: public UTL_PROPERTY_STRUCT_PINML
{
public:
    VIS72_VI_ALARM_STATUS (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, VIS72_VI_ADMIN* pAdmin);
    virtual void Read (const utl_IPinML& pins, UTL_GENERIC_STRUCT& value);
    void setProperties(VIS72_VI_FORCE_TYPE* prForceType, 
                       VIS72_VI_CONNECT_PATH* prConnectPath, 
                       VIS72_VI_GATE_STATE* prGateState);
private:
    VIS72_VI_ADMIN*        m_pAdmin;            //pointer to admin
    VIS72_VI_ADMIN*        GetAdmin();
    VIS72_VI_FORCE_TYPE*   PrForceType;
    VIS72_VI_CONNECT_PATH* PrConnectPath;
    VIS72_VI_GATE_STATE*   PrGateState;
};

class VIS72_VI_VRAIL_MAX: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    VIS72_VI_VRAIL_MAX (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels);
};

class VIS72_VI_VRAIL_MIN: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    VIS72_VI_VRAIL_MIN (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels);
};

class VIS72_VI_INITIALIZE: public UTL_PROPERTY_INT_PINML
{
public:
    VIS72_VI_INITIALIZE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels, VIS72_VI_ADMIN* pAdmin);
    virtual void Write (const utl_IPinML& pins, const int& value);
    void setProperties(UTL_PROPERTY_ENUM_PM1D<UTL::TMU_MEASURE_MODE>* prVis72TmuMeasureMode);
    void setProperties(UTL_DRIVER*                         vis72_VIDriver,
                       VIS72_VI_PR_NUM_SLAVES*             prNumSlaves,
                       VIS72_VI_PR_FORCE_MODE*             prForceMode,
                       VIS72_VI_CONNECT_SETUP*             prConnectSetup,
                       VIS72_VI_GATE_STATE*                prGateState,
                       VIS72_VI_TRIGGER_CONNECT*           prTriggerConnect,
                       VIS72_VI_MODEL_FORCE_TYPE*          prModelForceType,
                       VIS72_VI_MODEL_MEASI_RANGE*         prModelMeasureIRange,
                       VIS72_VI_LS_CONNECT_MODE*           prLSConnectMode,
                       VIS72_VI_CONFIG_MODE*               prConfigMode,
                       VIS72_VI_VRAIL_MAX*                 prRailMax,
                       VIS72_VI_VRAIL_MIN*                 prRailMin,
                       VIS72_VI_SWITCH_MODE*               prSwitchMode,
                       VIS72_VI_COMPENSATIONV_TYPE*        prCompensationVType,
                       VIS72_VI_COMPENSATIONV_CLOAD*       prCompensationVCLoad,
                       VIS72_VI_MEASURE_FILTER_TYPE*       prMeasureFilterType,
                       VIS72_VI_INVALID_MEASURE_VALUE*     prInvalidMeasureValue,
                       VIS72_VI_VFORCE*                    prVForce,
                       VIS72_VI_VFORCE_RANGE*              prVForceRange,
                       VIS72_VI_FORCE_TYPE*                prForceType,
                       VIS72_VI_MEASURE_IRANGE*            prMeasureIRange,
                       VIS72_VI_IFORCE*                    prIForce,
                       VIS72_VI_IFORCE_RANGE*              prIForceRange,
                       VIS72_VI_MEASURE_CONFIG*            prMeasureConfig,
                       VIS72_VI_ICLAMP_MIN*                prIClampMin,
                       VIS72_VI_ICLAMP_MAX*                prIClampMax,
                       VIS72_VI_MEASURE_SAMPLES*           prMeasureSamples,
                       VIS72_VI_MEASURE_SAMPLES_AVGCOUNT*  prMeasureAvgCount,
                       VIS72_VI_MEASURE_DELAY*             prMeasureDelay,
                       VIS72_VI_ACCURACY*                  prVIAccuracy,
                       VIS72_VI_MEASURE_TYPE*              prMeasureType,
                       VIS72_VI_MEASURE_VRANGE*            prMeasureVRange,
                       VIS72_VI_MEASURE_VRANGE_PVM*        prMeasureVRangePVM,
                       VIS72_VI_MEASURE_VRANGE_ADC*        prMeasureVRangeADC);
private:
    UTL_DRIVER*                         VIS72_VIDriver;
    VIS72_VI_ADMIN*                     m_pAdmin;            //pointer to admin
    VIS72_VI_ADMIN*                     GetAdmin();
    VIS72_VI_PR_NUM_SLAVES*             PrNumSlaves;
    VIS72_VI_PR_FORCE_MODE*             PrForceMode;
    VIS72_VI_CONNECT_SETUP*             PrConnectSetup;
    VIS72_VI_GATE_STATE*                PrGateState;
    VIS72_VI_TRIGGER_CONNECT*           PrTriggerConnect;
    VIS72_VI_MODEL_FORCE_TYPE*          PrModelForceType;
    VIS72_VI_MODEL_MEASI_RANGE*         PrModelMeasureIRange;
    VIS72_VI_LS_CONNECT_MODE*           PrLSConnectMode;
    VIS72_VI_CONFIG_MODE*               PrConfigMode;
    VIS72_VI_VRAIL_MAX*                 PrRailMax;
    VIS72_VI_VRAIL_MIN*                 PrRailMin;
    VIS72_VI_SWITCH_MODE*               PrSwitchMode;
    VIS72_VI_COMPENSATIONV_TYPE*        PrCompensationVType;
    VIS72_VI_COMPENSATIONV_CLOAD*       PrCompensationVCLoad;
    VIS72_VI_MEASURE_FILTER_TYPE*       PrMeasureFilterType;
    VIS72_VI_INVALID_MEASURE_VALUE*     PrInvalidMeasureValue;
    VIS72_VI_VFORCE*                    PrVForce;
    VIS72_VI_VFORCE_RANGE*              PrVForceRange;
    VIS72_VI_FORCE_TYPE*                PrForceType;
    VIS72_VI_MEASURE_IRANGE*            PrMeasureIRange;
    VIS72_VI_IFORCE*                    PrIForce;
    VIS72_VI_IFORCE_RANGE*              PrIForceRange;
    VIS72_VI_MEASURE_CONFIG*            PrMeasureConfig;
    VIS72_VI_ICLAMP_MIN*                PrIClampMin;
    VIS72_VI_ICLAMP_MAX*                PrIClampMax;
    VIS72_VI_MEASURE_SAMPLES*           PrMeasureSamples;
    VIS72_VI_MEASURE_SAMPLES_AVGCOUNT*  PrMeasureAvgCount;
    VIS72_VI_MEASURE_DELAY*             PrMeasureDelay;
    VIS72_VI_ACCURACY*                  PrVIAccuracy;
    VIS72_VI_MEASURE_TYPE*              PrMeasureType;
    VIS72_VI_MEASURE_VRANGE*            PrMeasureVRange;
    VIS72_VI_MEASURE_VRANGE_PVM*        PrMeasureVRangePVM;
    VIS72_VI_MEASURE_VRANGE_ADC*        PrMeasureVRangeADC;
    UTL_PROPERTY_ENUM_PM1D<UTL::TMU_MEASURE_MODE>*          PrVis72TmuMeasureMode;
};

class VIS72_VI_DUTY_CYCLE_CREDIT: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    VIS72_VI_DUTY_CYCLE_CREDIT (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels);
    virtual void Read (const utl_IPinML& pins, FloatM1D& value);
};

// Accuracy mode is used to switch between DPS measurement and PVM measurement.
class VIS72_VI_ACCURACY: public UTL_PROPERTY_ENUM_PM1D<UTL::VI_ACCURACY_MODE>
{
public:
    VIS72_VI_ACCURACY (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels);
    virtual void SetCache(const utl_IPinML& pins, const EnumM1D<UTL::VI_ACCURACY_MODE>& value);
    virtual void SetCache(int instance, const UTL::VI_ACCURACY_MODE value);
    void setProperties(VIS72_VI_MEASURE_VRANGE*     prMeasureVRange,
                       VIS72_VI_MEASURE_VRANGE_PVM* prMeasureVRangePVM,
                       VIS72_VI_MEASURE_VRANGE_ADC* prMeasureVRangeADC)
    {
        PrMeasureVRange    = prMeasureVRange;
        PrMeasureVRangePVM = prMeasureVRangePVM;
        PrMeasureVRangeADC = prMeasureVRangeADC;
    };
private:
    VIS72_VI_MEASURE_VRANGE*     PrMeasureVRange;
    VIS72_VI_MEASURE_VRANGE_PVM* PrMeasureVRangePVM;
    VIS72_VI_MEASURE_VRANGE_ADC* PrMeasureVRangeADC;
};

class VIS72_VI_TMU_MEASURE_MODE: public UTL_PROPERTY_INT_PM1D
{
public:
    VIS72_VI_TMU_MEASURE_MODE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels);
};
