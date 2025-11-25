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

//Forward Declaration
class VIS72_TMU_PR_HARDWARE_SAMPLES;
class VIS72_TMU_PR_HARDWARE_TSU_LB_MODE;
class VIS72_TMU_PR_HARDWARE_REC_MODE;
class VIS72_TMU_PR_MEASURE_TYPE;
class VIS72_TMU_PR_MEASUREDELAY_REF_PGID;
class VIS72_TMU_PR_SYNCREF_LINE_INTRNL;
class VIS72_TMU_PR_TRIGGER_TYPE;
class VIS72_TMU_PR_MEASURE_MODE;
class VIS72_TMU_PR_SAMPLES;
class VIS72_TMU_PR_TRIGGER_EVENT_DELAY;

class VIS72_TMU_PR_START: public UTL_PROPERTY_INT_PINML
{
public:
    VIS72_TMU_PR_START ( TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags);
    virtual void Write (const utl_IPinML& pins, const int& value);
    void setPropertiesAndCriteria(VIS72_TMU_PR_HARDWARE_SAMPLES* prVis72TmuHardwareSamples, VIS72_TMU_PR_HARDWARE_TSU_LB_MODE* prVis72TmuHardwareTSUMode,
                                  VIS72_TMU_PR_HARDWARE_REC_MODE* prVis72TmuHardwareRecMode, VIS72_TMU_PR_MEASURE_TYPE* prVis72TmuMeasureType, 
                                  VIS72_TMU_PR_MEASUREDELAY_REF_PGID* prVis72TmuMeasureDelayRefPgid, VIS72_TMU_PR_SYNCREF_LINE_INTRNL* prVis72TmuSyncRefLineInternal,
                                  VIS72_TMU_PR_TRIGGER_TYPE* prVis72TmuTriggerType, VIS72_TMU_PR_MEASURE_MODE* prVis72TmuMeasureMode, 
                                  VIS72_TMU_PR_SAMPLES* prVis72TmuSamples, VIS72_TMU_PR_TRIGGER_EVENT_DELAY* prVis72TmuTriggerEventDelay);
    void setProperties(UTL_PROPERTY_ENUM_PM1D<VI_FORCE_TYPE>* prVis72ViForceType, UTL_PROPERTY_ENUM_PM1D<VI_CONNECT_PATH>* prVis72ViConnectPath, 
                       UTL_PROPERTY_ENUM_PM1D<VI_CONNECT_MODE>* prVis72ViConnectMode, UTL_PROPERTY_ENUM_PM1D<VI_GATE_STATE>* prVis72ViGateState);

private:
    void SetupCriteria();

    UTL_SERIALIZE_CRITERIA m_Criteria_HWSetup;

    enum CRITERIA_ID_HWS
    {
        CRITERIA_ID_HWS_MEASURE_TYPE,
        CRITERIA_ID_HWS_SAMPLES,
        CRITERIA_ID_HWS_TSUMODE,
        CRITERIA_ID_HWS_RECMODE
    };

    VIS72_TMU_PR_HARDWARE_SAMPLES*       PrVis72TmuHardwareSamples;
    VIS72_TMU_PR_HARDWARE_TSU_LB_MODE*   PrVis72TmuHardwareTSUMode;
    VIS72_TMU_PR_HARDWARE_REC_MODE*      PrVis72TmuHardwareRecMode;
    VIS72_TMU_PR_MEASURE_TYPE*           PrVis72TmuMeasureType;
    VIS72_TMU_PR_MEASUREDELAY_REF_PGID*  PrVis72TmuMeasureDelayRefPgid;
    VIS72_TMU_PR_SYNCREF_LINE_INTRNL*    PrVis72TmuSyncRefLineInternal;
    VIS72_TMU_PR_TRIGGER_TYPE*           PrVis72TmuTriggerType;
    VIS72_TMU_PR_MEASURE_MODE*           PrVis72TmuMeasureMode;
    VIS72_TMU_PR_SAMPLES*                PrVis72TmuSamples;
    VIS72_TMU_PR_TRIGGER_EVENT_DELAY*    PrVis72TmuTriggerEventDelay;
    UTL_PROPERTY_ENUM_PM1D<VI_FORCE_TYPE>*   PrVis72ViForceType;
    UTL_PROPERTY_ENUM_PM1D<VI_CONNECT_PATH>* PrVis72ViConnectPath;
    UTL_PROPERTY_ENUM_PM1D<VI_CONNECT_MODE>* PrVis72ViConnectMode;
    UTL_PROPERTY_ENUM_PM1D<VI_GATE_STATE>*   PrVis72ViGateState;
};
