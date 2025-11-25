/*************************************************************************\
* (c) Copyright 2018-2019, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
*                                                                         *
* Vis16 VI Physical driver header file (Connect-Force_Measure properties) *
* 2019-02-01 dnguyen                                                      *
\*************************************************************************/
#pragma once

#include "UnisonDriver.h"
#include "dev/UTLDriverSupport.h"

//-------------------------------------------------------------------------------
// VIS16_CFM (Connect, Force, Measure)
//-------------------------------------------------------------------------------

class VIS16_CFM : public UTL_PROPERTY_STRUCT_PINML
{
 public:
    VIS16_CFM (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags);

    void InitCriteria();
    bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
    
 private:
    void Connect(const utl_IPinML& pins);
    bool IsScalarConfigI(const utl_IPinML &pins) const;

    bool WriteGateState(const utl_IPinML& pins, const VI_GATE_STATE gateState);
    bool SetForceIWithVClamps(const utl_IPinML& pins, const double iforce, const double irange, const double vClampMin, const double vClampMax);
    bool SetForceVWithIClamps(const utl_IPinML& pins, const double vForce, const double vRange, const double iClampMin, const double iClampMax);
    bool SetMeasureVRange(const utl_IPinML& pins, const double vRange);
    bool SetMeasureIRange(const utl_IPinML& pins, const double iRange);
    void StartAtomicMeasure(const utl_IPinML& pins, VI_MEASURE_TYPE meas_type, const unsigned numSamples);

    enum CRITERIA_ID_CONNECT {
        CRITERIA_ID_CONNECT_PATH,          // new value for path
        CRITERIA_ID_CONNECT_MODE,          // new value for mode
    };

    enum CRITERIA_ID_FORCEV {
        CRITERIA_ID_FORCEV_ICLAMP_MAX,    // new value for Iclamp_max
        CRITERIA_ID_FORCEV_ICLAMP_MIN,    // new value for Iclamp_min
        CRITERIA_ID_FORCEV_IRANGE,        // existing MeasureIrange from cache
        CRITERIA_ID_FORCEV_IRANGE_CACHE,  // old value MeasureIrange
        CRITERIA_ID_FORCEV_VFORCE,        // new value for Vforce
        CRITERIA_ID_FORCEV_VFORCE_CACHE,  // old value for vforce
        CRITERIA_ID_FORCEV_VRANGE,        // new value for Vrange
        CRITERIA_ID_FORCEV_FORCE_TYPE,    // new value for force type
        CRITERIA_ID_FORCEV_ICONFIG        // existing ConfigI from cache
    };
    
    enum CRITERIA_ID_FORCEI {
        CRITERIA_ID_FORCEI_VCLAMP_MAX,    // new value for Vclamp_max
        CRITERIA_ID_FORCEI_VCLAMP_MIN,    // new value for Vclamp_min
        CRITERIA_ID_FORCEI_IFORCE,        // new value for Iforce
        CRITERIA_ID_FORCEI_IFORCE_CACHE,  // old value for Iforce
        CRITERIA_ID_FORCEI_IRANGE,        // new value for Irange
        CRITERIA_ID_FORCEI_ICONFIG,       // existing ConfigI from cache
        CRITERIA_ID_FORCEI_FORCE_TYPE,    // new value for force type
    };

    enum CRITERIA_ID_GATE {
         CRITERIA_ID_GATE_STATE,
    };

    enum CRITERIA_ID_SET_MEAS_RANGE
    {
        CRITERIA_ID_SMR_FORCE_TYPE,
        CRITERIA_ID_SMR_MEAS_TYPE,
        CRITERIA_ID_SMR_MEAS_RANGE,
        CRITERIA_ID_SMR_MEAS_RANGE_CACHE,
        CRITERIA_ID_SMR_CLAMP_VMAX,
        CRITERIA_ID_SMR_CLAMP_VMIN,
        CRITERIA_ID_SMR_CLAMP_IMAX,
        CRITERIA_ID_SMR_CLAMP_IMIN,
        CRITERIA_ID_SMR_FORCE_I,
    };

    enum CRITERIA_ID_STARTM {
        CRITERIA_ID_STARTM_FORCE_TYPE, 
        CRITERIA_ID_STARTM_TRIG_START_STATUS, 
        CRITERIA_ID_STARTM_TRIG_STEP_STATUS, 
        CRITERIA_ID_STARTM_SAMPLAVCOUNT,
        CRITERIA_ID_STARTM_MEAS_TYPE,
        CRITERIA_ID_STARTM_MEAS_MODE,
        CRITERIA_ID_STARTM_MEAS_MODE_CACHE,
        CRITERIA_ID_STARTM_SAMPLES,
        CRITERIA_ID_STARTM_MEAS_RANGE,
        CRITERIA_ID_STARTM_FORCE_RANGE,
    };
    
    UTL_SERIALIZE_CRITERIA Criteria_Connect;        // enum CRITERIA_ID_CONNECT
    UTL_SERIALIZE_CRITERIA Criteria_Disconnect;     // enum CRITERIA_ID_CONNECT
    UTL_SERIALIZE_CRITERIA Criteria_ForceV;         // enum CRITERIA_ID_FORCEV
    UTL_SERIALIZE_CRITERIA Criteria_ClampV;         // enum CRITERIA_ID_FORCEV
    UTL_SERIALIZE_CRITERIA Criteria_ForceI;         // enum CRITERIA_ID_FORCEI
    UTL_SERIALIZE_CRITERIA Criteria_Gate;           // enum CRITERIA_ID_GATE
    UTL_SERIALIZE_CRITERIA Criteria_StartMeasI;     // enum CRITERIA_ID_STARTM
    UTL_SERIALIZE_CRITERIA Criteria_SMVRange;       // enum CRITERIA_ID_SET_MEAS_RANGE
    UTL_SERIALIZE_CRITERIA Criteria_SMIRange;       // enum CRITERIA_ID_SET_MEAS_RANGE
    UTL_SERIALIZE_CRITERIA Criteria_StartMeasV;     // enum CRITERIA_ID_STARTM
};

