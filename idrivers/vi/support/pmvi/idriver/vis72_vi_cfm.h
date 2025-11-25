/*************************************************************************\
* (c) Copyright 2018-2019, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
*                                                                         *
* Vis72 VI Physical driver header file (Connect-Force_Measure properties) *
* 2018-11-02 tlamson                                                      *
\*************************************************************************/
#pragma once

#include "UnisonDriver.h"
#include "dev/UTLDriverSupport.h"

class VIS72_VI_ADMIN;

//-------------------------------------------------------------------------------
// VIS72_VI_CFM (Connect, Force, Measure)
//-------------------------------------------------------------------------------

//forward delclaration
class VIS72_VI_VFORCE;
class VIS72_VI_IFORCE;
class VIS72_VI_ICLAMP_MIN;
class VIS72_VI_ICLAMP_MAX;
class VIS72_VI_GATE_STATE;
class VIS72_VI_IFORCE_RANGE;
class VIS72_VI_VFORCE_RANGE;
class VIS72_VI_FORCEV_SETUP;
class VIS72_VI_FORCEI_SETUP;
class VIS72_VI_CONNECT_SETUP;
class VIS72_VI_TRIGGER_STATUS;
class VIS72_VI_TRIGGER_STATUS;
class VIS72_VI_MEASURE_MODE;
class VIS72_VI_MEASURE_TYPE;
class VIS72_VI_MEASURE_CLEAR;
class VIS72_VI_MEASURE_DELAY;
class VIS72_VI_MEASURE_SETUP;
class VIS72_VI_MEASURE_IRANGE;
class VIS72_VI_MEASURE_VRANGE;
class VIS72_VI_MEASURE_CONFIG;
class VIS72_VI_MEASURE_SAMPLES;
class VIS72_VI_READ_MEASURE_COUNT;
class VIS72_VI_MEASURE_VRANGE_ADC;
class VIS72_VI_MEASURE_VRANGE_PVM;
class VIS72_VI_MEASURE_SAMPLES_AVGCOUNT;

class VIS72_VI_CFM : public UTL_PROPERTY_STRUCT_PINML
{
 public:
    VIS72_VI_CFM (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, VIS72_VI_ADMIN* pAdmin);

    bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
    void setPropertiesAndCriteria(UTL_PROPERTY_ENUM_PM1D<UTL::TMU_MEASURE_MODE>* prVis72TmuMeasureMode);
    void setProperties(UTL_PROPERTY* prForceType,
                       VIS72_VI_VFORCE* prVForce,
                       VIS72_VI_VFORCE_RANGE* prVForceRange,
                       VIS72_VI_ICLAMP_MIN* prIClampMin,
                       VIS72_VI_ICLAMP_MAX* prIClampMax,
                       VIS72_VI_GATE_STATE* prGateState,
                       UTL_PROPERTY* prConnectPath,
                       UTL_PROPERTY* prHSConnectMode,
                       VIS72_VI_PR_FORCE_MODE* prForceMode,
                       UTL_PROPERTY* prNumSlaves,
                       UTL_PROPERTY* prCompensationVCLoad,
                       UTL_PROPERTY* prCompensationVType,
                       VIS72_VI_MEASURE_IRANGE* prMeasureIRange,
                       VIS72_VI_IFORCE* prIForce,
                       VIS72_VI_IFORCE_RANGE* prIForceRange,
                       UTL_PROPERTY* prGateBackup,
                       UTL_PROPERTY* prLSConnectMode,
                       UTL_PROPERTY* prVIAccuracy,
                       VIS72_VI_MEASURE_VRANGE* prMeasureVRange,
                       VIS72_VI_MEASURE_CONFIG* prMeasureConfig,
                       VIS72_VI_MEASURE_MODE* prMeasureMode,
                       VIS72_VI_MEASURE_SAMPLES* prMeasureSamples,
                       VIS72_VI_MEASURE_DELAY* prMeasureDelay,
                       VIS72_VI_MEASURE_SAMPLES_AVGCOUNT* prMeasureAvgCount,
                       VIS72_VI_TRIGGER_STATUS* prMeasureTrigStatusStart,
                       VIS72_VI_TRIGGER_STATUS* prMeasureTrigStatusStep,
                       VIS72_VI_FORCEV_SETUP* prVForceSetup,
                       VIS72_VI_FORCEI_SETUP* prIForceSetup,
                       VIS72_VI_CONNECT_SETUP* prConnectSetup,
                       VIS72_VI_MEASURE_SETUP* prMeasureSetup,
                       VIS72_VI_MEASURE_TYPE* prMeasureType,
                       VIS72_VI_READ_MEASURE_COUNT* prMeasureCount,
                       VIS72_VI_MEASURE_VRANGE_ADC* prMeasureVRangeADC,
                       VIS72_VI_MEASURE_VRANGE_PVM* prMeasureVRangePVM,
                       VIS72_VI_MEASURE_CLEAR* prMeasureClearSamples);

 private:
    VIS72_VI_ADMIN* m_pAdmin;
    VIS72_VI_ADMIN* GetAdmin();

    bool WriteGateState(const utl_IPinML& pins, const VI_GATE_STATE gateState);
    void Connect(const utl_IPinML& pins);
    void Disconnect(const utl_IPinML& pins);
    bool SetForceIWithRange(const utl_IPinML& pins, const double iForce, const double iRange);
    bool SetForceVWithRange(const utl_IPinML& pins, const double vForce, const double vRange, const double iClampMin, const double iClampMax);
    bool SetMeasureVRange(const utl_IPinML& pins, const double vRange);
    bool SetMeasureIRange(const utl_IPinML& pins, const double iRange);
    void SetMeasureSamples(const utl_IPinML& pins, const unsigned samples);
    void StartAtomicMeasure(const utl_IPinML& pins, VI_MEASURE_TYPE meas_type);
    void initCriteria();

    enum CRITERIA_ID_FORCEV {
         CRITERIA_ID_FORCEV_FORCE_MODE, // DPS or PCL
         CRITERIA_ID_FORCEV_NUM_SLAVES,
         CRITERIA_ID_FORCEV_NUM_SLAVES_CACHE,
         CRITERIA_ID_FORCEV_CLAMP_MIN,
         CRITERIA_ID_FORCEV_CLAMP_MAX,
         CRITERIA_ID_FORCEV_MEASURE_IRANGE,
         CRITERIA_ID_FORCEV_FORCE_VALUE,
         CRITERIA_ID_FORCEV_FORCE_RANGE,
         CRITERIA_ID_FORCEV_GATE_STATE,
         CRITERIA_ID_FORCEV_GATE_STATE_CACHE,
         CRITERIA_ID_FORCEV_CONNECT_PATH,
         CRITERIA_ID_FORCEV_CONNECT_PATH_CACHE,
         CRITERIA_ID_FORCEV_HS_CONNECT_MODE,
         CRITERIA_ID_FORCEV_HS_CONNECT_MODE_CACHE,
         CRITERIA_ID_FORCEV_FORCE_TYPE, // V or I
         CRITERIA_ID_FORCEV_COMPENSATION_CLOAD,
         CRITERIA_ID_FORCEV_COMPENSATION_CLOAD_CACHE,
         CRITERIA_ID_FORCEV_COMPENSATION_TYPE,
         CRITERIA_ID_FORCEV_COMPENSATION_TYPE_CACHE,
         CRITERIA_ID_FORCEV_TMU_MMODE, // TMu measure mode to restore after a range change
         CRITERIA_ID_FORCEV_TMU_MMODE_CACHE,
         // SPR168482 add the following criteria for serializer against cache
         // list of criteria determined by their use as new runtime  value (RTV set by SetXxx) and use of old value (GetXxxOldValue)
         // Do not set RTV for thise criteria to force serializer to check redundancy against cache
         CRITERIA_ID_FORCEV_FORCE_MODE_CACHE,
         CRITERIA_ID_FORCEV_FORCE_VALUE_CACHE,        
         CRITERIA_ID_FORCEV_FORCE_RANGE_CACHE,
         CRITERIA_ID_FORCEV_MEASURE_IRANGE_CACHE,        
         CRITERIA_ID_FORCEV_FORCE_TYPE_CACHE,
         CRITERIA_ID_FORCEV_CLAMP_MIN_CACHE,
         CRITERIA_ID_FORCEV_CLAMP_MAX_CACHE,
    };

    enum CRITERIA_ID_FORCEI {
         CRITERIA_ID_FORCEI_FORCE_VALUE,
         CRITERIA_ID_FORCEI_FORCE_RANGE,
         CRITERIA_ID_FORCEI_FORCE_RANGE_CACHE,
         CRITERIA_ID_FORCEI_GATE_STATE,
         CRITERIA_ID_FORCEI_CONNECT_PATH,
         CRITERIA_ID_FORCEI_HS_CONNECT_MODE,
         CRITERIA_ID_FORCEI_FORCE_TYPE, // V or I
         CRITERIA_ID_FORCEI_FORCE_MODE, // DPS or PCL
         CRITERIA_ID_FORCEI_FORCE_MODE_CACHE,
         CRITERIA_ID_FORCEI_NUM_SLAVES
    };

    enum CRITERIA_ID_GATE {
         CRITERIA_ID_GATE_GATE_STATE,
         CRITERIA_ID_GATE_GATE_STATE_CACHE,
         CRITERIA_ID_GATE_FORCE_MODE,
         CRITERIA_ID_GATE_NUM_SLAVES,
         CRITERIA_ID_GATE_FORCE_VALUE,
         CRITERIA_ID_GATE_HS_CONNECT_MODE,
         CRITERIA_ID_GATE_CONNECT_PATH,
         CRITERIA_ID_GATE_MEASURE_IRANGE
    };

    enum CRITERIA_ID_CONNECT {
         CRITERIA_ID_CONNECT_CONNECT_PATH, // VI_TO_DUT or VI_DISCONNECTED
         CRITERIA_ID_CONNECT_HS_CONNECT_MODE, // High Sense connect mode
         CRITERIA_ID_CONNECT_HS_CONNECT_MODE_CACHE,
         CRITERIA_ID_CONNECT_GATE_STATE,
         CRITERIA_ID_CONNECT_GATE_STATE_CACHE,
         CRITERIA_ID_CONNECT_GATE_BACKUP,
         CRITERIA_ID_CONNECT_FORCE_MODE,
         CRITERIA_ID_CONNECT_NUM_SLAVES,
    };

    enum CRITERIA_ID_DISCONNECT {
         CRITERIA_ID_DISCONNECT_CONNECT_PATH, // VI_TO_DUT or VI_DISCONNECTED
         CRITERIA_ID_DISCONNECT_HS_CONNECT_MODE, // High Sense connect mode
         CRITERIA_ID_DISCONNECT_HS_CONNECT_MODE_CACHE,
         CRITERIA_ID_DISCONNECT_LS_CONNECT_MODE, // Low Sense connect mode
         CRITERIA_ID_DISCONNECT_FORCE_MODE,
         CRITERIA_ID_DISCONNECT_NUM_SLAVES,
         CRITERIA_ID_DISCONNECT_GATE_STATE,
         CRITERIA_ID_DISCONNECT_GATE_STATE_CACHE
    };

    enum CRITERIA_ID_MI {
         CRITERIA_ID_MI_FORCE_TYPE, // DPS(V) or PCL(I)
         CRITERIA_ID_MI_FORCE_MODE,
         CRITERIA_ID_MI_MEASURE_IRANGE,
         CRITERIA_ID_MI_MEASURE_IRANGE_CACHE,
         CRITERIA_ID_MI_NUM_SLAVES,
         CRITERIA_ID_MI_CLAMP_MIN,
         CRITERIA_ID_MI_CLAMP_MAX,
         CRITERIA_ID_MI_COMP_CLOAD,
         CRITERIA_ID_MI_COMP_TYPE,
         CRITERIA_ID_MI_TMU_MMODE, // TMU measure mode to restore after a IRange change
         CRITERIA_ID_MI_GATE_STATE,  // Gate (necessary to switch back from low current range without gang to ganged current range)
         CRITERIA_ID_MI_CONNECT_PATH, // ConnectPath (necessary to switch back from low current range without gang to ganged current range)
         CRITERIA_ID_MI_CONNECT_MODE  // ConnectMode (necessary to switch back from low current range without gang to ganged current range)
    };

    enum CRITERIA_ID_MV {
         CRITERIA_ID_MV_ACCURACY,
         CRITERIA_ID_MV_MEASURE_VRANGE,
         CRITERIA_ID_MV_NUM_SLAVES
    };

    enum CRITERIA_ID_STARTM {
         CRITERIA_ID_STARTM_CONFIG,
         CRITERIA_ID_STARTM_MODE,
         CRITERIA_ID_STARTM_SAMPLES,
         CRITERIA_ID_STARTM_DELAY,
         CRITERIA_ID_STARTM_AVGCOUNT,
         CRITERIA_ID_STARTM_NUM_SLAVES,
         CRITERIA_ID_STARTM_TRIG_START,
         CRITERIA_ID_STARTM_TRIG_STEP
    };
    
    enum CRITERIA_ID_MEASURE_SAMPLES {
         CRITERIA_ID_MEASURE_SAMPLES_SAMPLES,
         CRITERIA_ID_MEASURE_SAMPLES_NUM_SLAVES
    };

    UTL_SERIALIZE_CRITERIA Criteria_ForceV;         // enum CRITERIA_ID_FORCEV
    UTL_SERIALIZE_CRITERIA Criteria_ForceI;         // enum CRITERIA_ID_FORCEI
    UTL_SERIALIZE_CRITERIA Criteria_Gate;           // enum CRITERIA_ID_GATE
    UTL_SERIALIZE_CRITERIA Criteria_Connect;        // enum CRITERIA_ID_CONNECT
    UTL_SERIALIZE_CRITERIA Criteria_Disconnect;     // enum CRITERIA_ID_DISCONNECT
    UTL_SERIALIZE_CRITERIA Criteria_MVRange;        // enum CRITERIA_ID_MV 
    UTL_SERIALIZE_CRITERIA Criteria_MIRange;        // enum CRITERIA_ID_MI
    UTL_SERIALIZE_CRITERIA Criteria_MeasureSamples; // enum CRITERIA_ID_MEASURE_SAMPLES
    UTL_SERIALIZE_CRITERIA Criteria_StartMeas;      // enum CRITERIA_ID_STARTM

    UTL_PROPERTY* PrForceType;
    UTL_PROPERTY* PrConnectPath;
    UTL_PROPERTY* PrHSConnectMode;
    UTL_PROPERTY* PrNumSlaves;
    UTL_PROPERTY* PrCompensationVCLoad;
    UTL_PROPERTY* PrCompensationVType;
    UTL_PROPERTY* PrGateBackup;
    UTL_PROPERTY* PrLSConnectMode;
    UTL_PROPERTY* PrVIAccuracy;
    VIS72_VI_PR_FORCE_MODE* PrForceMode;
    VIS72_VI_IFORCE* PrIForce;
    VIS72_VI_VFORCE* PrVForce;
    VIS72_VI_ICLAMP_MIN* PrIClampMin;
    VIS72_VI_ICLAMP_MAX* PrIClampMax;
    VIS72_VI_GATE_STATE* PrGateState;
    VIS72_VI_IFORCE_RANGE* PrIForceRange;
    VIS72_VI_VFORCE_RANGE* PrVForceRange;
    VIS72_VI_FORCEV_SETUP* PrVForceSetup;
    VIS72_VI_FORCEI_SETUP* PrIForceSetup;
    VIS72_VI_CONNECT_SETUP* PrConnectSetup;
    VIS72_VI_MEASURE_IRANGE* PrMeasureIRange;
    VIS72_VI_MEASURE_MODE* PrMeasureMode;
    VIS72_VI_MEASURE_TYPE* PrMeasureType;
    VIS72_VI_MEASURE_SETUP* PrMeasureSetup;
    VIS72_VI_MEASURE_DELAY* PrMeasureDelay;
    VIS72_VI_MEASURE_VRANGE* PrMeasureVRange;
    VIS72_VI_MEASURE_CONFIG* PrMeasureConfig;
    VIS72_VI_MEASURE_SAMPLES* PrMeasureSamples;
    VIS72_VI_READ_MEASURE_COUNT* PrMeasureCount;
    VIS72_VI_MEASURE_CLEAR* PrMeasureClearSamples;
    VIS72_VI_MEASURE_VRANGE_ADC* PrMeasureVRangeADC;
    VIS72_VI_MEASURE_VRANGE_PVM* PrMeasureVRangePVM;
    VIS72_VI_TRIGGER_STATUS* PrMeasureTrigStatusStep;
    VIS72_VI_TRIGGER_STATUS* PrMeasureTrigStatusStart;
    VIS72_VI_MEASURE_SAMPLES_AVGCOUNT* PrMeasureAvgCount;
    UTL_PROPERTY_ENUM_PM1D<UTL::TMU_MEASURE_MODE>* PrVis72TmuMeasureMode;
};
