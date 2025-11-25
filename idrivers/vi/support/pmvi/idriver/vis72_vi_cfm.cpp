/*************************************************************************\
 * (c) Copyright 2018-2019, LTX-Credence Corporation                       *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
 *   writing by LTX-Credence, you have no license to use or exploit this   *
 *   program, and all use, disclosure, and/or reproduction is prohibited   *
 *   unless authorized in writing by an officer of LTX-Credence.           *
 *   All Rights Reserved.                                                  *
 *                                                                         *
 * Vis72 VI Physical driver (Connect-Force-Measure properties)             *
 * 2018-11-02 tlamson                                                      *
\*************************************************************************/

#include "vis72_vi_support.h"
#include <iomanip>
#include "vis72_vi_cfm.h"
#include "vis72_vi_clamp.h"
#include "vis72_vi_force.h"
#include "vis72_vi_connect.h"
#include "vis72_vi_measure.h"
#include "vis72_vi_config.h"

extern UTL_DELAY_MANAGER* delayMgr;
extern UTL_PROPERTY_MANAGER* propMgr;
// #define GET_REGION_TIMES

namespace {

#ifdef GET_REGION_TIMES
    class CFM_RegionTimer
    {
    private:
        LTXC::Cosmos::CpuTickTime StartTime;
        std::string Name;
        int Line;

    public:
        CFM_RegionTimer(const std::string &name, int line=-1) : Name(name), Line(line)
        {}

        ~CFM_RegionTimer()
        {
            std::stringstream ss;
            ss << " " << Name;
            if(Line > 0) ss << " Line " << Line;
            std::cout << "Elapsed time = " << std::fixed << std::setprecision(11) << LTXC::Cosmos::CpuTickTime().time(StartTime)
                      << ss.str() << std::endl;
            std::cout.unsetf(std::ios_base::floatfield);
        }
    };
#endif

};

using namespace VIS72_VI;
using namespace VIS72::VI;

//------------------------------------------------------------------------------
VIS72_VI_CFM::VIS72_VI_CFM (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, VIS72_VI_ADMIN* pAdmin)
    : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags), 
      m_pAdmin(pAdmin),
      Criteria_ForceV(true),
      Criteria_ForceI(true),
      Criteria_Gate(true),
      Criteria_Connect(true),
      Criteria_Disconnect(true),
      Criteria_MVRange(true),
      Criteria_MIRange(true),
      Criteria_MeasureSamples(true),
      Criteria_StartMeas(false), // clear redundancy flag
      PrVForce(nullptr),
      PrIForce(nullptr),
      PrForceType(nullptr),
      PrForceMode(nullptr),
      PrIClampMin(nullptr),
      PrIClampMax(nullptr),
      PrNumSlaves(nullptr),
      PrGateState(nullptr),
      PrGateBackup(nullptr),
      PrVForceRange(nullptr),
      PrIForceRange(nullptr),
      PrConnectPath(nullptr),
      PrVForceSetup(nullptr),
      PrIForceSetup(nullptr),
      PrConnectSetup(nullptr),
      PrHSConnectMode(nullptr),
      PrVIAccuracy(nullptr),
      PrMeasureMode(nullptr),
      PrMeasureType(nullptr),
      PrMeasureCount(nullptr),
      PrMeasureSetup(nullptr),
      PrMeasureDelay(nullptr),
      PrMeasureIRange(nullptr),
      PrLSConnectMode(nullptr),
      PrMeasureVRange(nullptr),
      PrMeasureConfig(nullptr),
      PrMeasureSamples(nullptr),
      PrMeasureAvgCount(nullptr),
      PrMeasureVRangeADC(nullptr),
      PrMeasureVRangePVM(nullptr),
      PrCompensationVType(nullptr),
      PrCompensationVCLoad(nullptr),
      PrMeasureClearSamples(nullptr),
      PrMeasureTrigStatusStep(nullptr),
      PrMeasureTrigStatusStart(nullptr),
      PrVis72TmuMeasureMode(nullptr)
{
}

//------------------------------------------------------------------------------
void VIS72_VI_CFM::setPropertiesAndCriteria(UTL_PROPERTY_ENUM_PM1D<UTL::TMU_MEASURE_MODE>* prVis72TmuMeasureMode)
{
    PrVis72TmuMeasureMode = prVis72TmuMeasureMode;

    initCriteria();
}

//------------------------------------------------------------------------------
void VIS72_VI_CFM::setProperties(UTL_PROPERTY* prForceType,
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
                                 VIS72_VI_MEASURE_CLEAR* prMeasureClearSamples)
{
    PrVForce = prVForce;
    PrIForce = prIForce;
    PrForceType = prForceType;
    PrForceMode = prForceMode;
    PrIClampMin = prIClampMin;
    PrIClampMax = prIClampMax;
    PrNumSlaves = prNumSlaves;
    PrGateState = prGateState;
    PrGateBackup = prGateBackup;
    PrVForceRange = prVForceRange;
    PrIForceRange = prIForceRange;
    PrConnectPath = prConnectPath;
    PrVForceSetup = prVForceSetup;
    PrIForceSetup = prIForceSetup;
    PrConnectSetup = prConnectSetup;
    PrHSConnectMode = prHSConnectMode;
    PrVIAccuracy = prVIAccuracy;
    PrMeasureMode = prMeasureMode;
    PrMeasureType = prMeasureType;
    PrMeasureCount = prMeasureCount;
    PrMeasureSetup = prMeasureSetup;
    PrMeasureDelay = prMeasureDelay;
    PrMeasureIRange = prMeasureIRange;
    PrLSConnectMode = prLSConnectMode;
    PrMeasureVRange = prMeasureVRange;
    PrMeasureConfig = prMeasureConfig;
    PrMeasureSamples = prMeasureSamples;
    PrMeasureAvgCount = prMeasureAvgCount;
    PrMeasureVRangeADC = prMeasureVRangeADC;
    PrMeasureVRangePVM = prMeasureVRangePVM;
    PrCompensationVType = prCompensationVType;
    PrCompensationVCLoad = prCompensationVCLoad;
    PrMeasureClearSamples = prMeasureClearSamples;
    PrMeasureTrigStatusStep = prMeasureTrigStatusStep;
    PrMeasureTrigStatusStart = prMeasureTrigStatusStart;
}

//------------------------------------------------------------------------------
void VIS72_VI_CFM::initCriteria()
{
    Criteria_ForceV.AddInt    ((int)CRITERIA_ID_FORCEV_FORCE_TYPE,          UTL_CRITERION_CONSTANT, PrForceType, (int)VI_FORCE_V);
    Criteria_ForceV.AddInt    ((int)CRITERIA_ID_FORCEV_FORCE_TYPE_CACHE,    UTL_CRITERION_CONSTANT, PrForceType, (int)VI_FORCE_V);
    Criteria_ForceV.AddDouble ((int)CRITERIA_ID_FORCEV_FORCE_VALUE,         UTL_CRITERION_SCALAR,   PrVForce);
    Criteria_ForceV.AddDouble ((int)CRITERIA_ID_FORCEV_FORCE_VALUE_CACHE,   UTL_CRITERION_SCALAR,   PrVForce);
    Criteria_ForceV.AddDouble ((int)CRITERIA_ID_FORCEV_FORCE_RANGE,         UTL_CRITERION_SCALAR,   PrVForceRange);
    Criteria_ForceV.AddDouble ((int)CRITERIA_ID_FORCEV_FORCE_RANGE_CACHE,   UTL_CRITERION_SCALAR,   PrVForceRange);
    Criteria_ForceV.AddDouble ((int)CRITERIA_ID_FORCEV_CLAMP_MIN,           UTL_CRITERION_SCALAR,   PrIClampMin);
    Criteria_ForceV.AddDouble ((int)CRITERIA_ID_FORCEV_CLAMP_MIN_CACHE,     UTL_CRITERION_SCALAR,   PrIClampMin);
    Criteria_ForceV.AddDouble ((int)CRITERIA_ID_FORCEV_CLAMP_MAX,           UTL_CRITERION_SCALAR,   PrIClampMax);
    Criteria_ForceV.AddDouble ((int)CRITERIA_ID_FORCEV_CLAMP_MAX_CACHE,     UTL_CRITERION_SCALAR,   PrIClampMax);
    Criteria_ForceV.AddInt    ((int)CRITERIA_ID_FORCEV_GATE_STATE,          UTL_CRITERION_SCALAR,   PrGateState);
    Criteria_ForceV.AddInt    ((int)CRITERIA_ID_FORCEV_GATE_STATE_CACHE,    UTL_CRITERION_SCALAR,   PrGateState);
    Criteria_ForceV.AddInt    ((int)CRITERIA_ID_FORCEV_CONNECT_PATH,        UTL_CRITERION_SCALAR,   PrConnectPath);
    Criteria_ForceV.AddInt    ((int)CRITERIA_ID_FORCEV_CONNECT_PATH_CACHE,  UTL_CRITERION_SCALAR,   PrConnectPath);
    Criteria_ForceV.AddInt    ((int)CRITERIA_ID_FORCEV_HS_CONNECT_MODE,     UTL_CRITERION_SCALAR,   PrHSConnectMode);
    Criteria_ForceV.AddInt    ((int)CRITERIA_ID_FORCEV_HS_CONNECT_MODE_CACHE, UTL_CRITERION_SCALAR,   PrHSConnectMode);
    Criteria_ForceV.AddInt    ((int)CRITERIA_ID_FORCEV_FORCE_MODE,          UTL_CRITERION_SCALAR,   PrForceMode);
    Criteria_ForceV.AddInt    ((int)CRITERIA_ID_FORCEV_FORCE_MODE_CACHE,    UTL_CRITERION_SCALAR,   PrForceMode);
    Criteria_ForceV.AddInt    ((int)CRITERIA_ID_FORCEV_NUM_SLAVES,          UTL_CRITERION_SCALAR,   PrNumSlaves);
    Criteria_ForceV.AddInt    ((int)CRITERIA_ID_FORCEV_NUM_SLAVES_CACHE,    UTL_CRITERION_SCALAR,   PrNumSlaves);
    Criteria_ForceV.AddDouble ((int)CRITERIA_ID_FORCEV_COMPENSATION_CLOAD,  UTL_CRITERION_SCALAR,   PrCompensationVCLoad);
    Criteria_ForceV.AddDouble ((int)CRITERIA_ID_FORCEV_COMPENSATION_CLOAD_CACHE,  UTL_CRITERION_SCALAR,   PrCompensationVCLoad);
    Criteria_ForceV.AddInt    ((int)CRITERIA_ID_FORCEV_COMPENSATION_TYPE,   UTL_CRITERION_SCALAR,   PrCompensationVType );
    Criteria_ForceV.AddInt    ((int)CRITERIA_ID_FORCEV_COMPENSATION_TYPE_CACHE,   UTL_CRITERION_SCALAR,   PrCompensationVType );
    Criteria_ForceV.AddInt    ((int)CRITERIA_ID_FORCEV_TMU_MMODE,           UTL_CRITERION_SCALAR,   PrVis72TmuMeasureMode );
    Criteria_ForceV.AddInt    ((int)CRITERIA_ID_FORCEV_TMU_MMODE_CACHE,     UTL_CRITERION_SCALAR,   PrVis72TmuMeasureMode );
    Criteria_ForceV.AddDouble ((int)CRITERIA_ID_FORCEV_MEASURE_IRANGE,      UTL_CRITERION_SCALAR,   PrMeasureIRange);
    Criteria_ForceV.AddDouble ((int)CRITERIA_ID_FORCEV_MEASURE_IRANGE_CACHE, UTL_CRITERION_SCALAR,   PrMeasureIRange);

    Criteria_ForceI.AddInt    ((int)CRITERIA_ID_FORCEI_FORCE_TYPE,          UTL_CRITERION_CONSTANT, PrForceType, (int)VI_FORCE_I);
    Criteria_ForceI.AddDouble ((int)CRITERIA_ID_FORCEI_FORCE_VALUE,         UTL_CRITERION_SCALAR,   PrIForce);
    Criteria_ForceI.AddDouble ((int)CRITERIA_ID_FORCEI_FORCE_RANGE,         UTL_CRITERION_SCALAR,   PrIForceRange);
    Criteria_ForceI.AddDouble ((int)CRITERIA_ID_FORCEI_FORCE_RANGE_CACHE,   UTL_CRITERION_SCALAR,   PrIForceRange);
    Criteria_ForceI.AddInt    ((int)CRITERIA_ID_FORCEI_GATE_STATE,          UTL_CRITERION_SCALAR,   PrGateState);
    Criteria_ForceI.AddInt    ((int)CRITERIA_ID_FORCEI_CONNECT_PATH,        UTL_CRITERION_SCALAR,   PrConnectPath);
    Criteria_ForceI.AddInt    ((int)CRITERIA_ID_FORCEI_HS_CONNECT_MODE,     UTL_CRITERION_SCALAR,   PrHSConnectMode);
    Criteria_ForceI.AddInt    ((int)CRITERIA_ID_FORCEI_FORCE_MODE,          UTL_CRITERION_SCALAR,   PrForceMode);
    Criteria_ForceI.AddInt    ((int)CRITERIA_ID_FORCEI_FORCE_MODE_CACHE,    UTL_CRITERION_SCALAR,   PrForceMode);
    Criteria_ForceI.AddInt    ((int)CRITERIA_ID_FORCEI_NUM_SLAVES,          UTL_CRITERION_SCALAR,   PrNumSlaves);

    Criteria_Gate.AddInt      ((int)CRITERIA_ID_GATE_GATE_STATE, UTL_CRITERION_SCALAR, PrGateState);
    Criteria_Gate.AddInt      ((int)CRITERIA_ID_GATE_GATE_STATE_CACHE, UTL_CRITERION_SCALAR, PrGateState);
    Criteria_Gate.AddInt      ((int)CRITERIA_ID_GATE_FORCE_MODE, UTL_CRITERION_SCALAR, PrForceMode);
    Criteria_Gate.AddInt      ((int)CRITERIA_ID_GATE_NUM_SLAVES, UTL_CRITERION_SCALAR, PrNumSlaves);
    Criteria_Gate.AddDouble   ((int)CRITERIA_ID_GATE_FORCE_VALUE, UTL_CRITERION_SCALAR, PrVForce);
    Criteria_Gate.AddInt      ((int)CRITERIA_ID_GATE_HS_CONNECT_MODE, UTL_CRITERION_SCALAR, PrHSConnectMode);
    Criteria_Gate.AddInt      ((int)CRITERIA_ID_GATE_CONNECT_PATH, UTL_CRITERION_SCALAR, PrConnectPath);
    Criteria_Gate.AddDouble   ((int)CRITERIA_ID_GATE_MEASURE_IRANGE, UTL_CRITERION_SCALAR, PrMeasureIRange);

    Criteria_Connect.AddInt    ((int)CRITERIA_ID_CONNECT_CONNECT_PATH,    UTL_CRITERION_SCALAR, PrConnectPath);
    Criteria_Connect.AddInt    ((int)CRITERIA_ID_CONNECT_HS_CONNECT_MODE, UTL_CRITERION_SCALAR, PrHSConnectMode);
    Criteria_Connect.AddInt    ((int)CRITERIA_ID_CONNECT_HS_CONNECT_MODE_CACHE, UTL_CRITERION_SCALAR, PrHSConnectMode);
    Criteria_Connect.AddInt    ((int)CRITERIA_ID_CONNECT_GATE_STATE,      UTL_CRITERION_SCALAR, PrGateState);
    Criteria_Connect.AddInt    ((int)CRITERIA_ID_CONNECT_GATE_STATE_CACHE,      UTL_CRITERION_SCALAR, PrGateState);
    Criteria_Connect.AddInt    ((int)CRITERIA_ID_CONNECT_GATE_BACKUP,     UTL_CRITERION_SCALAR, PrGateBackup);
    Criteria_Connect.AddInt    ((int)CRITERIA_ID_CONNECT_FORCE_MODE,      UTL_CRITERION_SCALAR, PrForceMode);
    Criteria_Connect.AddInt    ((int)CRITERIA_ID_CONNECT_NUM_SLAVES,      UTL_CRITERION_SCALAR, PrNumSlaves);

    Criteria_Disconnect.AddInt ((int)CRITERIA_ID_DISCONNECT_CONNECT_PATH,          UTL_CRITERION_SCALAR, PrConnectPath);
    Criteria_Disconnect.AddInt ((int)CRITERIA_ID_DISCONNECT_HS_CONNECT_MODE,       UTL_CRITERION_SCALAR, PrHSConnectMode);
    Criteria_Disconnect.AddInt ((int)CRITERIA_ID_DISCONNECT_HS_CONNECT_MODE_CACHE, UTL_CRITERION_SCALAR, PrHSConnectMode);
    Criteria_Disconnect.AddInt ((int)CRITERIA_ID_DISCONNECT_LS_CONNECT_MODE,       UTL_CRITERION_SCALAR, PrLSConnectMode);
    Criteria_Disconnect.AddInt ((int)CRITERIA_ID_DISCONNECT_FORCE_MODE,            UTL_CRITERION_SCALAR, PrForceMode);
    Criteria_Disconnect.AddInt ((int)CRITERIA_ID_DISCONNECT_NUM_SLAVES,            UTL_CRITERION_SCALAR, PrNumSlaves);
    Criteria_Disconnect.AddInt ((int)CRITERIA_ID_DISCONNECT_GATE_STATE,            UTL_CRITERION_SCALAR, PrGateState);
    Criteria_Disconnect.AddInt ((int)CRITERIA_ID_DISCONNECT_GATE_STATE_CACHE,      UTL_CRITERION_SCALAR, PrGateState);

    Criteria_MVRange.AddInt   ((int)CRITERIA_ID_MV_ACCURACY,          UTL_CRITERION_SCALAR,   PrVIAccuracy);
    Criteria_MVRange.AddDouble((int)CRITERIA_ID_MV_MEASURE_VRANGE,    UTL_CRITERION_SCALAR,   PrMeasureVRange);
    Criteria_MVRange.AddInt   ((int)CRITERIA_ID_MV_NUM_SLAVES,        UTL_CRITERION_SCALAR,   PrNumSlaves);

    Criteria_MIRange.AddInt   ((int)CRITERIA_ID_MI_FORCE_TYPE,        UTL_CRITERION_SCALAR,   PrForceType);
    Criteria_MIRange.AddInt   ((int)CRITERIA_ID_MI_FORCE_MODE,        UTL_CRITERION_SCALAR,   PrForceMode);
    Criteria_MIRange.AddDouble((int)CRITERIA_ID_MI_MEASURE_IRANGE,    UTL_CRITERION_SCALAR,   PrMeasureIRange);
    Criteria_MIRange.AddDouble((int)CRITERIA_ID_MI_MEASURE_IRANGE_CACHE,    UTL_CRITERION_SCALAR,   PrMeasureIRange);
    Criteria_MIRange.AddInt   ((int)CRITERIA_ID_MI_NUM_SLAVES,        UTL_CRITERION_SCALAR,   PrNumSlaves);
    Criteria_MIRange.AddDouble((int)CRITERIA_ID_MI_CLAMP_MIN,         UTL_CRITERION_SCALAR,   PrIClampMin);
    Criteria_MIRange.AddDouble((int)CRITERIA_ID_MI_CLAMP_MAX,         UTL_CRITERION_SCALAR,   PrIClampMax);
    Criteria_MIRange.AddDouble((int)CRITERIA_ID_MI_COMP_CLOAD,        UTL_CRITERION_SCALAR,   PrCompensationVCLoad);
    Criteria_MIRange.AddInt   ((int)CRITERIA_ID_MI_COMP_TYPE,         UTL_CRITERION_SCALAR,   PrCompensationVType);
    Criteria_MIRange.AddInt   ((int)CRITERIA_ID_MI_TMU_MMODE,               UTL_CRITERION_SCALAR,   PrVis72TmuMeasureMode);
    Criteria_MIRange.AddInt   ((int)CRITERIA_ID_MI_GATE_STATE,        UTL_CRITERION_SCALAR,   PrGateState);
    Criteria_MIRange.AddInt   ((int)CRITERIA_ID_MI_CONNECT_PATH,      UTL_CRITERION_SCALAR,   PrConnectPath);
    Criteria_MIRange.AddInt   ((int)CRITERIA_ID_MI_CONNECT_MODE,      UTL_CRITERION_SCALAR,   PrHSConnectMode);

    Criteria_MeasureSamples.AddUnsigned ((int)CRITERIA_ID_MEASURE_SAMPLES_SAMPLES, UTL_CRITERION_SCALAR, PrMeasureSamples);
    Criteria_MeasureSamples.AddInt      ((int)CRITERIA_ID_MEASURE_SAMPLES_NUM_SLAVES, UTL_CRITERION_SCALAR, PrNumSlaves);

    Criteria_StartMeas.AddInt      ((int)CRITERIA_ID_STARTM_CONFIG,     UTL_CRITERION_SCALAR, PrMeasureConfig);
    Criteria_StartMeas.AddInt      ((int)CRITERIA_ID_STARTM_MODE,       UTL_CRITERION_SCALAR, PrMeasureMode);
    Criteria_StartMeas.AddUnsigned ((int)CRITERIA_ID_STARTM_SAMPLES,    UTL_CRITERION_SCALAR, PrMeasureSamples);
    Criteria_StartMeas.AddDouble   ((int)CRITERIA_ID_STARTM_DELAY,      UTL_CRITERION_SCALAR, PrMeasureDelay);
    Criteria_StartMeas.AddUnsigned ((int)CRITERIA_ID_STARTM_AVGCOUNT,   UTL_CRITERION_SCALAR, PrMeasureAvgCount);
    Criteria_StartMeas.AddInt      ((int)CRITERIA_ID_STARTM_NUM_SLAVES, UTL_CRITERION_SCALAR, PrNumSlaves);
    Criteria_StartMeas.AddInt      ((int)CRITERIA_ID_STARTM_TRIG_START, UTL_CRITERION_SCALAR, PrMeasureTrigStatusStart);
    Criteria_StartMeas.AddInt      ((int)CRITERIA_ID_STARTM_TRIG_STEP,  UTL_CRITERION_SCALAR, PrMeasureTrigStatusStep);
}

//------------------------------------------------------------------------------
VIS72_VI_ADMIN* VIS72_VI_CFM::GetAdmin() 
{ 
    return m_pAdmin; 
}

//------------------------------------------------------------------------------
bool VIS72_VI_CFM::SetForceVWithRange(const utl_IPinML& pins, 
                                      const double vForce, 
                                      const double vRange, 
                                      const double iClampMin, 
                                      const double iClampMax)

{
#ifdef GET_REGION_TIMES
    CFM_RegionTimer rt(__PRETTY_FUNCTION__);
#endif
    bool isRedundant(true);
        
    const bool isSeqRecording(false); // sequencer not supported for CFM
    const bool isSim(VIS72_VI_SUPPORT::IsSim());
    double minMeasureDelayReq(0.0);
        
    // Convert the user range to an actual one, because that's what's in the cache:
    utl_IPinMLIter piter = pins.Begin();
    double  newVrange, newIrange;
    int     newFmode;
        
    // Check the first pin only since all pins are the same. CheckValues cannot return false so ignore return value
    PrVForceSetup->CheckValues(piter->GetInstance(), vForce, vRange, newFmode, newVrange, newIrange);
        
    // Create the serializer object by giving it a reference to the criteria
    // and hand it the user values:
    UTL_SERIALIZER_SCALAR serializer (pins, Criteria_ForceV, false); // false = Disallow temp pins groups
            
    serializer.SetDouble(CRITERIA_ID_FORCEV_FORCE_VALUE, vForce);
    serializer.SetDouble(CRITERIA_ID_FORCEV_FORCE_RANGE, newVrange);
    serializer.SetInt   (CRITERIA_ID_FORCEV_FORCE_MODE, newFmode);
    serializer.SetDouble(CRITERIA_ID_FORCEV_MEASURE_IRANGE, newIrange);
    serializer.SetDouble(CRITERIA_ID_FORCEV_CLAMP_MIN, iClampMin);
    serializer.SetDouble(CRITERIA_ID_FORCEV_CLAMP_MAX, iClampMax);
            
    UTL_SERIALIZER_PHX_ITER iter(serializer);

    for (iter.Begin(); !iter.End(); ++iter) {
        isRedundant = false;
        if (!PrVForceSetup->SetForceVWithRangeInternal(iter, true, isSeqRecording, minMeasureDelayReq))
            return false;
    }

    if(!isRedundant) {
        //Check power overload
        VIS72_VI_SUPPORT::CheckPowerOverload(pins, "SetForceV");
    }

    return true;
}

//------------------------------------------------------------------------------
bool VIS72_VI_CFM::SetForceIWithRange(const utl_IPinML& pins, const double user_iforce, const double user_irange)
{ 
#ifdef GET_REGION_TIMES
    CFM_RegionTimer rt(__PRETTY_FUNCTION__);
#endif

    utl_IPinMLIter piter = pins.Begin();
    double new_irange(0.0);
    int new_forcemode(0);
    bool isRedundant(true);

    PrIForceSetup->CheckValues(piter, user_iforce, user_irange, new_irange, new_forcemode); // cannot return false so ignore return value

    UTL_SERIALIZER_SCALAR serializer (pins, Criteria_ForceI, false); // false = Disallow temp pins groups
    serializer.SetDouble(CRITERIA_ID_FORCEI_FORCE_VALUE, user_iforce);
    serializer.SetDouble(CRITERIA_ID_FORCEI_FORCE_RANGE, new_irange);
    serializer.SetInt(CRITERIA_ID_FORCEI_FORCE_MODE, new_forcemode);

    UTL_SERIALIZER_PHX_ITER iter(serializer);
 
    for (iter.Begin(); !iter.End(); ++iter) {
        isRedundant = false;
        if(!PrIForceSetup->SetForceIWithRangeInternal(iter))
            return false;
    }
 
    // make sure the mi range cache for all pins are updated
    for (piter = pins.Begin(); !piter.End(); ++piter) {
        PrMeasureIRange->SetCache(piter->GetInstance(), new_irange);
    }

    if(!isRedundant) {
        //Check power overload
        VIS72_VI_SUPPORT::CheckPowerOverload(pins, "SetForceI");
    }

    return true;
}

//------------------------------------------------------------------------------
bool VIS72_VI_CFM::WriteGateState(const utl_IPinML& pins, const VI_GATE_STATE gateState)
{
#ifdef GET_REGION_TIMES
    CFM_RegionTimer rt(__PRETTY_FUNCTION__);
#endif

    const bool isSeqRecording(false); // CFM not supported in sequencer
    const bool isSim(VIS72_VI_SUPPORT::IsSim());
    double minMeasureDelayReq(0.0);
    bool isRedundant(true);

    UTL_SERIALIZER_SCALAR serializer(pins, Criteria_Gate, false); // false = Disallow temp pins groups
    serializer.SetInt(CRITERIA_ID_GATE_GATE_STATE, gateState);

    UTL_SERIALIZER_PHX_ITER iter(serializer);

    for (iter.Begin(); !iter.End(); ++iter) {
        isRedundant = false;
        if(!PrGateState->WriteGateStateInternal(iter, isSeqRecording, isSim, minMeasureDelayReq))
            return false;
    }

    if(!isRedundant) {
        //Check power overload
        VIS72_VI_SUPPORT::CheckPowerOverload(pins, "SetGate");
    }

    return true;
}

//------------------------------------------------------------------------------
void VIS72_VI_CFM::Connect(const utl_IPinML& pins)
{
#ifdef GET_REGION_TIMES
    CFM_RegionTimer rt(__PRETTY_FUNCTION__);
#endif

    // User has no control over connect mode VI_MODE_REMOTE or path VI_TO_DUT.
    // If a different connection is desired then make the connection/disconnection via VI APIs 
    // and call DCTEST.Measure with VI_NO_CONNECT
    VI_CONNECT_MODE new_connect_mode(VI_MODE_REMOTE);
    VI_CONNECT_PATH new_connect_path(VI_TO_DUT);

    utl_IPinMLIter piter = pins.Begin();

    int first_gateState;
    int first_backup_gateState;
    bool gateStateChanged(false);
    bool gateBackupStateChanged(false);
    bool isRedundant(true);

    // Cannot return false so ignore return value
    PrConnectSetup->CheckValues_Connect(piter, 
                                        new_connect_mode, 
                                        new_connect_path,
                                        first_gateState,         // PrGateState->GetCache(instance)
                                        first_backup_gateState,  // PrGateState->GetCache(instance)
                                        gateStateChanged,        // always false
                                        gateBackupStateChanged); // always false

    UTL_SERIALIZER_SCALAR serializer(pins, Criteria_Connect, false); // false = Disallow temp pins groups
    serializer.SetInt(CRITERIA_ID_CONNECT_CONNECT_PATH,    new_connect_path);
    serializer.SetInt(CRITERIA_ID_CONNECT_HS_CONNECT_MODE, new_connect_mode);
 
    UTL_SERIALIZER_PHX_ITER iter(serializer);

    for (iter.Begin(); !iter.End(); ++iter) {
        isRedundant = false;
        PrConnectSetup->ConnectInternal(iter);
    }

    if(!isRedundant)
    {
        //Check power overload
        VIS72_VI_SUPPORT::CheckPowerOverload(pins, "Connect");
    }
}

//------------------------------------------------------------------------------
void VIS72_VI_CFM::Disconnect(const utl_IPinML& pins)
{
#ifdef GET_REGION_TIMES
    CFM_RegionTimer rt(__PRETTY_FUNCTION__);
#endif

    utl_IPinMLIter piter = pins.Begin();
    int first_gate_state(VI_GATE_OFF_LOZ);
    bool gateStateChanged(false);
 
    PrConnectSetup->CheckValues_Disconnect(piter->GetInstance(), first_gate_state, gateStateChanged);
     
    //request state of the gate
    VIGateStateM1D gateM1D(pins.GetNumPins(), static_cast<VI_GATE_STATE>(first_gate_state));
 
    // if gate is ON then CheckValues_Disconnect turns gate off automatically
    for (++piter; !piter.End(); ++piter)
    {
        int gate_state(VI_GATE_OFF_LOZ);
        PrConnectSetup->CheckValues_Disconnect(piter->GetInstance(),gate_state, gateStateChanged); // Cannot return false  so ignore return value
    }
     
    // this section could be skipped if we could check redundancy in the above loop
    // need instance based cache dirty check to do that
    {
        // Create the serializer object by giving it a reference to the criteria
        // and hand it the disconnect values:
        UTL_SERIALIZER_SCALAR serializer(pins, Criteria_Disconnect, false); // false = Disallow temp pins groups
 
        VIConnectPathM1D pathM1D(pins.GetNumPins(), VI_DISCONNECTED);
        VIConnectModeM1D hsPathM1D(pins.GetNumPins(), VI_MODE_LOCAL);
 
        serializer.SetInt(CRITERIA_ID_DISCONNECT_CONNECT_PATH, VI_DISCONNECTED);
        serializer.SetInt(CRITERIA_ID_DISCONNECT_HS_CONNECT_MODE, VI_MODE_LOCAL);
        if (gateStateChanged)
        {
            serializer.SetInt(CRITERIA_ID_DISCONNECT_GATE_STATE, VI_GATE_OFF_LOZ);
        }
 
        UTL_SERIALIZER_PHX_ITER iter(serializer);
 
        for (iter.Begin(); !iter.End(); ++iter)
        {
            PrConnectSetup->DisconnectInternal(iter);
        }
    }
}

//------------------------------------------------------------------------------
bool VIS72_VI_CFM::SetMeasureVRange(const utl_IPinML& pins, const double range)
{
#ifdef GET_REGION_TIMES
    CFM_RegionTimer rt(__PRETTY_FUNCTION__);
#endif

    double new_vrange = range;

    // look at the first pin only, all pins have the same range
    utl_IPinMLIter pinItr = pins.Begin();     
    UTL::VI_ACCURACY_MODE acc_mode = VI_ACCURACY_LOW;  // use low accuracy mode for the CFM driver
    if(!VIS72_VI_SUPPORT::PromoteMeasureVoltageRange((VI_ACCURACY_HIGH == acc_mode), range, new_vrange)) 
    {
        std::stringstream s;
        s << VIS72_VI_SUPPORT::GetHardwareTypeName(pins) << ": Measure voltage range outside allowed range.";
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                        s.str().c_str(),
                        *propMgr->GetCurrentPins(),
                        NO_SITES,
                        FloatS(range),
                        __FILE__,
                        __LINE__);
        return false; // unreachable: caught by Validate
    }

    UTL_SERIALIZER_SCALAR serializer (pins, Criteria_MVRange, false); // false = Disallow temp pins groups
    serializer.SetInt(CRITERIA_ID_MV_ACCURACY, acc_mode);
    serializer.SetDouble(CRITERIA_ID_MV_MEASURE_VRANGE, new_vrange);
    UTL_SERIALIZER_PHX_ITER iter(serializer);

    // false - do not update the cache
    for (iter.Begin(UTL_SERIALIZER_ITER::ALL_GROUPS, false); !iter.End(); ++iter) 
    {
        PrMeasureSetup->SetMeasureVRangeInternal(iter, false); // cannot return false so ignore return value
    }

    // manually update cache for all pins for the vrange
    for (utl_IPinMLIter piter = pins.Begin(); !piter.End(); ++piter) {
        PrMeasureVRange->SetCache(piter->GetInstance(), new_vrange);
    }

    return true;
}

//------------------------------------------------------------------------------
bool VIS72_VI_CFM::SetMeasureIRange(const utl_IPinML& pins, const double range)
{
#ifdef GET_REGION_TIMES
    CFM_RegionTimer rt(__PRETTY_FUNCTION__);
#endif

    bool isRedundant(true);
    
    utl_IPinMLIter pinItr = pins.Begin();
    
    double new_irange;
    int new_forcemode;
    
    if(!PrMeasureSetup->CheckValues_SetMeasureIRange(
            pinItr,
            false,    // IsCalledFromMclExecutive is false
            range,
            new_irange,
            new_forcemode))
    {
        return false;
    }

    UTL_SERIALIZER_SCALAR serializer (pins, Criteria_MIRange, false); // false = Disallow temp pins groups
    serializer.SetDouble(CRITERIA_ID_MI_MEASURE_IRANGE, new_irange);
    serializer.SetInt(CRITERIA_ID_MI_FORCE_MODE, new_forcemode);
    UTL_SERIALIZER_PHX_ITER iter(serializer);
    
    for (iter.Begin(); !iter.End(); ++iter) {
        isRedundant = false;
        PrMeasureSetup->SetMeasureIRangeInternal(iter); // Cannot return false so ignore return value
    }

    if(!isRedundant) {
        //Check power overload
        VIS72_VI_SUPPORT::CheckPowerOverload(pins, "SetMeasureIRange");
    }

    return true;
}

//------------------------------------------------------------------------------
void VIS72_VI_CFM::SetMeasureSamples(const utl_IPinML& pins, const unsigned samples)
{
#ifdef GET_REGION_TIMES
    CFM_RegionTimer rt(__PRETTY_FUNCTION__);
#endif

    UTL_SERIALIZER_SCALAR serializer (pins, Criteria_MeasureSamples, false); // false = Disallow temp pins groups

    serializer.SetUnsigned(CRITERIA_ID_MEASURE_SAMPLES_SAMPLES, samples);
    UTL_SERIALIZER_PHX_ITER iter(serializer);

    for (iter.Begin(); !iter.End(); ++iter)
    {
        PrMeasureSetup->SetMeasureSamplesInternal(iter); // cannot return false so ignore return value
    }
}

//------------------------------------------------------------------------------
void VIS72_VI_CFM::StartAtomicMeasure(const utl_IPinML& pins, VI_MEASURE_TYPE meas_type)
{
#ifdef GET_REGION_TIMES
    CFM_RegionTimer rt(__PRETTY_FUNCTION__);
#endif

    // Measure Voltage
    utl_IPinMLIter pinItr = pins.Begin();
    int first_new_meas_conf; 
    double maxMeasureDelay(0.0);
    double minMeasureDelayReq(0.0);
    int sample_goal;
    bool multisample(false);
    bool needExtraDelay(false);
    VI_MEASURE_TYPE prev_meas_type(PrMeasureType->GetCache(pinItr->GetInstance()));    
    if (prev_meas_type != meas_type)
        needExtraDelay = true;

    // Cannot return false so ignore return value
    PrMeasureSetup->Checkvalues_StartAtomicMeasure(pinItr,
                                                   meas_type,
                                                   first_new_meas_conf, 
                                                   maxMeasureDelay,
                                                   sample_goal,
                                                   minMeasureDelayReq);

    if( VIS72_VI_MEASURE_SETUP::GOAL_MULTI_SAMPLE == sample_goal )
    {
        multisample = true; 
    }
    
    unsigned int eventTimerValue(maxMeasureDelay / EVENT_TIMER_LSB);

    // iterate over high and low accuracy
    // need them to be split up so we can configure the pins that need to be reconfigured
    UTL_SERIALIZER_SCALAR serializer (pins, Criteria_StartMeas, false); // false = Disallow temp pins groups
    serializer.SetInt(CRITERIA_ID_STARTM_CONFIG, first_new_meas_conf);
    serializer.SetInt(CRITERIA_ID_STARTM_MODE, VI_MEASURE_AVERAGE);
    serializer.SetInt(CRITERIA_ID_STARTM_AVGCOUNT, 1);

    int icnt = 0;
    UTL_SERIALIZER_PHX_ITER iter(serializer);
    // false -> do not automatically update the cache.
    for (iter.Begin(UTL_SERIALIZER_ITER::ALL_GROUPS, false); !iter.End(); ++iter)
    {
        // false -> valuesFromCache is false, true -> ignore triggers
        PrMeasureSetup->StartAtomicMeasureInternal(iter, false, true, multisample, eventTimerValue, minMeasureDelayReq, needExtraDelay); // cannot return false so ignore return value
    }

    // manually update cache for all pins for:
    // CRITERIA_ID_STARTM_CONFIG, and CRITERIA_ID_STARTM_MODE
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr)
    {
        PrMeasureType->SetCache(pinItr->GetInstance(), meas_type);
        PrMeasureMode->SetCache(pinItr->GetInstance(), VI_MEASURE_AVERAGE);
        PrMeasureConfig->SetCache(pinItr->GetInstance(), first_new_meas_conf);
    }
    
    // update the cache if in offline mode
    if(VIS72_VI_SUPPORT::IsSim())
    {
        for(utl_IPinMLIter piter = pins.Begin(); !piter.End(); ++piter)
        {
            int instance = piter->GetInstance();
            int samples = PrMeasureSamples->GetCache(instance);
            int count = PrMeasureCount->GetCache(instance);
            int avgcount = PrMeasureAvgCount->GetCache(instance);
            int mode = PrMeasureMode->GetCache(instance);
            CONNECT_STATE triggerStep = PrMeasureTrigStatusStep->GetCache(instance);
            CONNECT_STATE triggerStart = PrMeasureTrigStatusStart->GetCache(instance);
            if((VI_MEASURE_AVERAGE == mode) && (1 == avgcount) && (CONNECT_OFF == triggerStep) && (CONNECT_OFF == triggerStart))
            {
                PrMeasureCount->SetCache(instance, count + 1);
            }
            else
            {
                PrMeasureCount->SetCache(instance, count + samples);
            }
        }
    }
    /* CheckPowerOverload is not necessary. We will change register 
     * AD5560_SYS_CTRL.GAIN. But we will change between GAIN_0 and GAIN_2
     * for both settings the MI gain is 20, so there is no parameter changed
     * which influenced the power overload. We will not check because this will 
     * cause a wait for ready.
     */
}

//------------------------------------------------------------------------------
bool VIS72_VI_CFM::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    // This is the normal (typical) validation; there is no extended validation.
    const UTL_VI_CFM_STRUCT& st = (const UTL_VI_CFM_STRUCT&)value;

    if (st.Task == UTL_VI_CFM_DISCONNECT_TASK)
        return true; // there is nothing to validate for this task

    //------------------------------------------------------------------
    // Validate UTL_VI_CFM_SETUP_AND_START_TASK
    //------------------------------------------------------------------
#ifdef GET_REGION_TIMES
    CFM_RegionTimer rt("VIS72_VI_CFM::Validate UTL_VI_CFM_SETUP_AND_START_TASK", __LINE__);
#endif
 
    //------------------------------------------------------------------
    // Validate the unsupported values
    //------------------------------------------------------------------

    if ( (VI_FORCE_V != st.ForceType) && (VI_FORCE_I != st.ForceType) ) {
        std::stringstream s;
        s << VIS72_VI_SUPPORT::GetHardwareTypeName(pins) << ": Unsupported Force Type " << st.ForceType;
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
        return false;
    }

    if ( (VI_MEASURE_V != st.MeasType) && (VI_MEASURE_I != st.MeasType) ) {
        std::stringstream s;
        s << VIS72_VI_SUPPORT::GetHardwareTypeName(pins) << ": Unsupported Measure Type " << st.MeasType;
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
        return false;
    }

    switch ( st.ConnectSequence ) {
    case VI_CONNECT_BEFORE :
    case VI_DISCONNECT_AFTER :
    case VI_CONNECT_AND_DISCONNECT :
    case VI_NO_CONNECT :
        break;
    default :
        std::stringstream s;
        s << VIS72_VI_SUPPORT::GetHardwareTypeName(pins) << ": Unsupported Connect Sequence " << st.ConnectSequence;
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
        return false;
    }

    //------------------------------------------------------------------
    // Validate the values that have simple constraints
    //------------------------------------------------------------------

    unsigned int min_uint(0), max_uint(0);
    double min_double(0), max_double(0);

    PrMeasureSamples->GetConstraints(min_uint, max_uint);
    if((st.Samples < min_uint) || (max_uint < st.Samples)) {
        std::stringstream s;
        s << VIS72_VI_SUPPORT::GetHardwareTypeName(pins) << ": Measure Samples (" << st.Samples << ") out of range (" << min_uint << ", " << max_uint << ")";
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, s.str().c_str());
        return false;
    }

    PrMeasureDelay->GetConstraints(min_double, max_double);
    if((st.SettlingTime < min_double) || (max_double < st.SettlingTime)) {
        std::stringstream s;
        s << VIS72_VI_SUPPORT::GetHardwareTypeName(pins) << ": Measure Delay (" << st.SettlingTime << ") out of range (" << min_double << ", " << max_double << ")";
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, s.str().c_str());
        return false;
    }

    if (st.ForceType == VI_FORCE_V) {

        PrVForce->GetConstraints(min_double, max_double);
        if((st.ForceValue < min_double) || (max_double < st.ForceValue)) {
            std::stringstream s;
            s << VIS72_VI_SUPPORT::GetHardwareTypeName(pins) << ": Force V (" << st.ForceValue << ") out of range (" << min_double << ", " << max_double << ")";
            UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, s.str().c_str());
            return false;
        }

        PrVForceRange->GetConstraints(min_double, max_double);
        if((st.ForceRange < min_double) || (max_double < st.ForceRange)) {
            std::stringstream s;
            s << VIS72_VI_SUPPORT::GetHardwareTypeName(pins) << ": Force V Range (" << st.ForceRange << ") out of range (" << min_double << ", " << max_double << ")";
            UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, s.str().c_str());
            return false;
        }
    }

    //------------------------------------------------------------------
    // Validate the values that have per-pin constraints
    //------------------------------------------------------------------

    double adcMin, adcMax;
    double pvmMin, pvmMax;

    if(st.MeasType == VI_MEASURE_V) {
        PrMeasureVRangeADC->GetConstraints(adcMin, adcMax);
        PrMeasureVRangePVM->GetConstraints(pvmMin, pvmMax);
    }

    for (utl_IPinMLIter pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {

        if (st.ForceType == VI_FORCE_V) {
            
            PrIClampMax->GetConstraints(*pinItr, min_double, max_double);
            if((st.ClampMax < min_double) || (max_double < st.ClampMax)) {
                std::stringstream s;
                s << VIS72_VI_SUPPORT::GetHardwareTypeName(pins) << ": I Clamp Max (" << st.ClampMax << ") out of range (" << min_double << ", " << max_double << ")";
                UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, s.str().c_str());
                return false;
            }

            PrIClampMin->GetConstraints(*pinItr, min_double, max_double);
            if((st.ClampMin < min_double) || (max_double < st.ClampMin)) {
                std::stringstream s;
                s << VIS72_VI_SUPPORT::GetHardwareTypeName(pins) << ": I Clamp Min (" << st.ClampMin << ") out of range (" << min_double << ", " << max_double << ")";
                UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, s.str().c_str());
                return false;
            }
        }
        else { // VI_FORCE_I

            PrIForce->GetConstraints(*pinItr, min_double, max_double);
            if((st.ForceValue < min_double) || (max_double < st.ForceValue)) {
                std::stringstream s;
                s << VIS72_VI_SUPPORT::GetHardwareTypeName(pins) << ": Force I (" << st.ForceValue << ") out of range (" << min_double << ", " << max_double << ")";
                UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, s.str().c_str());
                return false;
            }

            PrIForceRange->GetConstraints(*pinItr, min_double, max_double);
            if((st.ForceRange < min_double) || (max_double < st.ForceRange)) {
                std::stringstream s;
                s << VIS72_VI_SUPPORT::GetHardwareTypeName(pins) << ": Force I Range (" << st.ForceRange << ") out of range (" << min_double << ", " << max_double << ")";
                UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, s.str().c_str());
                return false;
            }

            if (!PrIForceSetup->ValidateIForceAgainstIRange(*pinItr, st.ForceValue, st.ForceRange))
                return false;
        }

        if(st.MeasType == VI_MEASURE_V) {

            PrMeasureVRange->GetConstraints(*pinItr, adcMin, adcMax, pvmMin, pvmMax, min_double, max_double);
            if((st.MeasRange < min_double) || (max_double < st.MeasRange)) {
                std::stringstream s;
                s << VIS72_VI_SUPPORT::GetHardwareTypeName(pins) << ": Measure V Range (" << st.MeasRange << ") out of range (" << min_double << ", " << max_double << ")";
                UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, s.str().c_str());
                return false;
            }
        }
        else if(st.ForceType != VI_FORCE_I) {

            // Measure current range ignored when in ForceI mode
            PrMeasureIRange->GetConstraints(*pinItr, st.ForceType, min_double, max_double);
            if((st.MeasRange < min_double) || (max_double < st.MeasRange)) {
                std::stringstream s;
                s << VIS72_VI_SUPPORT::GetHardwareTypeName(pins) << ": Measure I Range (" << st.MeasRange << ") out of range (" << min_double << ", " << max_double << ")";
                UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, s.str().c_str());
                return false;
            }
        }
    }

    //------------------------------------------------------------------
    // Validate the values that have more complicated validation
    //------------------------------------------------------------------

    if (st.ForceType == VI_FORCE_V) {
        if (!PrVForceSetup->ValidateVForceAgainstVRange(pins, st.ForceValue, st.ForceRange))
            return false;

        if (!PrVForceSetup->ValidateIClamps(pins, st.ClampMin, st.ClampMax))
            return false;
    }
    else {
        // VI_FORCE_I
        // From vis72_vi_force.cpp: "silent support VClamps so do not check"
    }

    return true;
}

//------------------------------------------------------------------------------
void VIS72_VI_CFM::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    const UTL_VI_CFM_STRUCT& st = (const UTL_VI_CFM_STRUCT&)value;

    if(st.Task == UTL_VI_CFM_DISCONNECT_TASK) {  
        Disconnect(pins); // Disconnect without hot switching
        return;
    }
    
    //------------------------------------------------------------------
    // UTL_VI_CFM_SETUP_AND_START_TASK
    //------------------------------------------------------------------

    // Check if current (master) pins are in use as slaves.
    if (!GetAdmin()->Gang()->CheckSlaves(pins)) // non-const method can't be in const Validate
        return;

    bool doConnect((VI_CONNECT_BEFORE == st.ConnectSequence) || (VI_CONNECT_AND_DISCONNECT == st.ConnectSequence));

    //-----------------------------------------------------
    // Logic similar to VI.Gate(Pins, VI_GATE_OFF_LOZ);
    //-----------------------------------------------------
    if(doConnect)
        if(!WriteGateState(pins, VI_GATE_OFF_LOZ))
            return;

    //-----------------------------------------------------
    // Logic similar to VI.Force(Pins, ForceType, ForceValue, ForceRange, ClampMaxValue, ClampMinValue);
    //-----------------------------------------------------
    if(st.ForceType == VI_FORCE_V) {
        if(!SetForceVWithRange(pins, st.ForceValue, st.ForceRange, st.ClampMin, st.ClampMax))
            return;
    }
    else { // VI_FORCE_I
        if(!SetForceIWithRange(pins, st.ForceValue, st.ForceRange))
            return;
    }

    //-----------------------------------------------------
    // Logic similar to VI.Measure*Average(Pins, M1DResults, SimulatedValueM) 
    // - just the setup part
    //-----------------------------------------------------

    // Set the measure range.
    if (st.MeasType == VI_MEASURE_V) {
        if(!SetMeasureVRange(pins, st.MeasRange)) // FVMV and FIMV
            return;
    }
    else if(st.ForceType != VI_FORCE_I) {
        if(!SetMeasureIRange(pins, st.MeasRange)) // FVMI only
            return;
    }

    //-----------------------------------------------------
    // Logic similar to  VI.Connect(Pins, VI_TO_DUT, VI_MODE_REMOTE);
    //-----------------------------------------------------
    if(doConnect)
        Connect(pins);

    //-----------------------------------------------------
    // Set the number of samples:
    //-----------------------------------------------------
    SetMeasureSamples(pins, st.Samples);

    //-----------------------------------------------------
    // Clear the measurements
    //-----------------------------------------------------
    {
#ifdef GET_REGION_TIMES
        CFM_RegionTimer rt("PrMeasureClearSamples->Write(pins, value)");
#endif
        int value(0);
        PrMeasureClearSamples->Write(pins, value);
    }

    //-----------------------------------------------------
    // Make certain hot switching will not occur; 
    // e.g. in a scenario where the connect was performed prior to the CFM call
    // but its settling time has not yet expired before we start forcing (GATE_ON)
    //-----------------------------------------------------
    {
#ifdef GET_REGION_TIMES
        CFM_RegionTimer rt("delayMgr->WaitForSystem()");
#endif
        delayMgr->WaitForSystem();
    }

    //-----------------------------------------------------
    // Logic similar to VI.Gate(Pins, VI_GATE_ON);
    //-----------------------------------------------------
    if(!WriteGateState(pins, VI_GATE_ON))
        return;

    //-----------------------------------------------------
    // Wait the user requested amount of time
    //-----------------------------------------------------
    {
#ifdef GET_REGION_TIMES
        CFM_RegionTimer rt("MicroSecDelay::wait(st.SettlingTime*1e6)");
#endif
        LTXC::Cosmos::MicroSecDelay::wait(st.SettlingTime*1e6);
    }

    //-----------------------------------------------------
    // Logic similar to VI.Measure*Average(Pins, M1DResults, SimulatedValueM) 
    // - just Start measure part. 
    //-----------------------------------------------------
    StartAtomicMeasure(pins, st.MeasType);
}
